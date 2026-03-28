# 🚀 RF Dynamic Speed Limit Control System

**A wireless IoT solution for remote motor speed regulation and safety overriding.**

![Project Status](https://img.shields.io/badge/Status-Functional-success)
![Hardware](https://img.shields.io/badge/Hardware-Arduino%20Uno-blue)
![Communication](https://img.shields.io/badge/Wireless-433MHz%20RF-orange)

The **RF Dynamic Speed Limit Control System** is a dual-unit wireless platform designed to remotely regulate the speed of DC motors, fans, or actuators. Using 433MHz RF technology and the RadioHead library, the system allows a central transmitter to set discrete speed limits (Stop, Slow, Medium, Fast) on a remote receiver unit equipped with an L293D motor driver and a 16x2 LCD dashboard.

## 🌟 Key Features
- **📡 Long-Range Wireless Control**: Reliable 433MHz ASK communication for remote speed overriding.
- **📟 Live Dashboard**: Real-time LCD feedback on the receiver unit showing both PWM values and percentage speed.
- **⚡ 4-Speed Discrete Control**: Instant switching between `STOP (0%)`, `SLOW (33%)`, `MEDIUM (66%)`, and `FAST (100%)`.
- **🛡️ L293D Motor Protection**: Integrated motor driver handling for high-current DC loads with direction control.
- **🔄 Periodic Heartbeat**: Transmitter sends continuous updates to ensure the receiver maintains the correct state even in noisy environments.

## 🛠️ System Components
### Transmitter Unit (TX)
- **Arduino Uno**
- **433MHz RF Transmitter** (RadioHead RH_ASK)
- **4x Push Switches** (Pull-up configuration)

### Receiver Unit (RX)
- **Arduino Uno**
- **433MHz RF Receiver**
- **L293D Motor Driver**
- **16x2 LCD Display** (Parallel mode)
- **DC Motor / Fan**

## 📂 Project Structure
- `Transmitter/`: Firmware for the handheld/control unit.
- `Receiver/`: Firmware for the high-power motor control unit.
- `Docs/`: Detailed technical guide and wiring diagrams.

## 🚀 Setup & Usage
1. **Library Requirement**: Install the `RadioHead` and `LiquidCrystal` libraries in your Arduino IDE.
2. **Flash TX**: Upload the code in `Transmitter/` to your control Arduino.
3. **Flash RX**: Upload the code in `Receiver/` to your motor-driving Arduino.
4. **Operation**: Press the buttons on the Transmitter to see the motor speed update instantly on the Receiver's LCD.

## 📄 License
MIT License - Open for educational and hobbyist use.
