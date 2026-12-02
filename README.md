# iLife V8s Robot Vacuum - Arduino IR Remote Controller

This repository contains the reverse-engineered Infrared (IR) remote control codes and Arduino sketch for controlling the **iLife V8s** robot vacuum cleaner. 

It allows you to replace a lost or broken factory remote control, or integrate the vacuum into a custom DIY smart home / microcontroller setup (Arduino, ESP8266, ESP32).

## 🛠 Hardware Requirements
* **Microcontroller:** Arduino Uno / Nano (or ESP8266 / ESP32)
* **IR Transmitter:** 940nm Infrared LED
* **Driver Circuit:** NPN Transistor (e.g., 2N2222 / BC547) with a current-limiting resistor for better range, or direct connection with a 100Ω–220Ω resistor for short-range testing.

## 📚 Dependencies
* [IRremote](https://github.com/Arduino-IRremote/Arduino-IRremote) library for Arduino

## 📡 Supported Functions
The Arduino sketch covers standard remote control commands for the iLife V8s, including:
* **Clean / Pause** (Start / Stop cleaning)
* **Home / Dock** (Return to charging base)
* **Directional Controls** (Forward, Left, Right, Backward)
* **Cleaning Modes** (Spot, Edge, Classic / Auto "MAX")
* **Max Suction** (Boost vacuum power)

*(Note: You can easily customize the pin definitions and trigger methods inside the `.ino` file to fit your hardware setup.)*

## 🚀 Getting Started
1. Install the **IRremote** library via the Arduino IDE Library Manager.
2. Connect your IR LED circuit to the designated IR output pin defined in the code (commonly **Pin 3** on Arduino Uno/Nano).
3. Open the `.ino` file from this repository in the Arduino IDE.
4. Upload the sketch to your board and point the IR LED toward the iLife V8s receiver.

## 🤝 Contributions
If you have decoded additional commands (such as scheduling or clock sync packets) or tested this with other iLife models (e.g., V80, V5s, A4s), feel free to open an issue or submit a pull request!
