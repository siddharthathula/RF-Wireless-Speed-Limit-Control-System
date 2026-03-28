/*
 * RF Speed Control - Receiver (RX)
 * Components: Arduino Uno, 433MHz RF Receiver, L293D, DC Fan, 16x2 LCD
 * Library: RadioHead (RH_ASK), LiquidCrystal
 *
 * Wiring:
 * 433MHz RX VCC -> 5V
 * 433MHz RX GND -> GND
 * 433MHz RX DATA -> D11
 *
 * L293D:
 * VCC1 -> 5V
 * VCC2 -> External Battery/Power (for DC Fan)
 * GND -> GND (Common with Arduino)
 * EN1 (Pin 1) -> D6 (PWM)
 * IN1 (Pin 2) -> D2
 * IN2 (Pin 7) -> D3
 * OUT1/OUT2 -> DC Fan
 *
 * LCD 16x2 (Parallel Mode):
 * RS -> D7
 * EN -> D8
 * D4 -> D9
 * D5 -> D10
 * D6 -> D4
 * D7 -> D5
 * VCC/GND -> 5V/GND
 */

#include <LiquidCrystal.h>
#include <RH_ASK.h>
#include <SPI.h>

// RF Setup
RH_ASK driver;

// LCD Setup: rs, en, d4, d5, d6, d7
LiquidCrystal lcd(7, 8, 9, 10, 4, 5);

// Motor Setup
const int motorEN = 6;
const int motorIN1 = 2;
const int motorIN2 = 3;

void setup() {
  Serial.begin(9600);

  // LCD Init
  lcd.begin(16, 2);
  lcd.print("Speed Control");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();

  // RF Init
  if (!driver.init()) {
    Serial.println("RF RX Init Failed");
    lcd.print("RF Init Error");
  }

  // Motor Init
  pinMode(motorEN, OUTPUT);
  pinMode(motorIN1, OUTPUT);
  pinMode(motorIN2, OUTPUT);

  // Set Motor Direction (Forward)
  digitalWrite(motorIN1, HIGH);
  digitalWrite(motorIN2, LOW);
}

void loop() {
  uint8_t buf[1];
  uint8_t buflen = sizeof(buf);

  if (driver.recv(buf, &buflen)) {
    uint8_t speed = buf[0];
    int percent = map(speed, 0, 255, 0, 100);

    // Control Motor
    analogWrite(motorEN, speed);

    // Display on Serial
    Serial.print("Received Speed: ");
    Serial.print(speed);
    Serial.print(" (");
    Serial.print(percent);
    Serial.println("%)");

    // Display on LCD
    lcd.setCursor(0, 0);
    lcd.print("Speed: ");
    lcd.print(percent);
    lcd.print("%   "); // Extra spaces to clear old text

    lcd.setCursor(0, 1);
    lcd.print("PWM: ");
    lcd.print(speed);
    lcd.print("    ");
  }
}
