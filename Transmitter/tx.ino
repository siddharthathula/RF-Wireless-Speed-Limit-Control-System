/*
 * RF Speed Control - Transmitter (TX)
 * Components: Arduino Uno, 433MHz RF Transmitter, 4 Push Switches
 * Library: RadioHead (RH_ASK)
 *
 * Wiring:
 * 433MHz TX VCC -> 5V
 * 433MHz TX GND -> GND
 * 433MHz TX DATA -> D12
 *
 * Switches (Connect between pin and GND):
 * Switch 1 (Stop) -> D2
 * Switch 2 (Slow) -> D3
 * Switch 3 (Medium) -> D4
 * Switch 4 (Fast) -> D5
 */

#include <RH_ASK.h>
#include <SPI.h> // Not used but needed for compilation of RadioHead

RH_ASK driver; // Default: 2000bps, TX on D12, RX on D11

// Pin definitions
const int swStop = 2;
const int swSlow = 3;
const int swMid = 4;
const int swFast = 5;

uint8_t currentSpeed = 0;

void setup() {
  Serial.begin(9600);
  if (!driver.init()) {
    Serial.println("RF TX Init Failed");
  }

  // Initialize switches with internal pull-ups
  pinMode(swStop, INPUT_PULLUP);
  pinMode(swSlow, INPUT_PULLUP);
  pinMode(swMid, INPUT_PULLUP);
  pinMode(swFast, INPUT_PULLUP);

  Serial.println("Transmitter Ready (4 Switches)");
}

void loop() {
  bool speedChanged = false;

  // Check each switch (Active LOW due to INPUT_PULLUP)
  if (digitalRead(swStop) == LOW) {
    currentSpeed = 0;
    speedChanged = true;
  } else if (digitalRead(swSlow) == LOW) {
    currentSpeed = 85;
    speedChanged = true;
  } else if (digitalRead(swMid) == LOW) {
    currentSpeed = 170;
    speedChanged = true;
  } else if (digitalRead(swFast) == LOW) {
    currentSpeed = 255;
    speedChanged = true;
  }

  // Only send if a button is pressed to avoid flooding (optional)
  // Or send periodically. For reliability, we send periodically.

  // Send the speed value
  driver.send(&currentSpeed, 1);
  driver.waitPacketSent();

  if (speedChanged) {
    Serial.print("Button Pressed! New Speed: ");
    Serial.println(currentSpeed);
  }

  delay(100); // Small delay for stability
}
