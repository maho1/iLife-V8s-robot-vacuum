# iLife V8s Robot Vacuum - ESP32 IR Remote Controller

This repository contains the reverse-engineered raw Infrared (IR) remote control timings and Arduino/ESP32 sketch for controlling the **iLife V8s** robot vacuum cleaner.

Unlike generic implementations that rely on external IR libraries, this sketch generates a **hardware 38 kHz PWM signal** directly via the ESP32 `ledc` peripheral and features a **Light Sleep** power-saving mode, making it ideal for a battery-powered DIY physical remote control.

## 🛠 Hardware & Pinout

* **Microcontroller:** ESP32 (e.g., ESP32-C3 / ESP32 DevKit)
* **IR Transmitter:** 940nm Infrared LED + status green LED driven via an NPN transistor
* **Buttons:** 8x tactile push buttons connected between the designated GPIO pins and `GND` (uses internal `INPUT_PULLUP` resistors)

### GPIO Mapping

| Pin | Function | Behavior / Notes |
| :--- | :--- | :--- |
| **GPIO 10** | IR LED Output | Connects to the existing IR/LED transistor driver stage (38 kHz hardware PWM) |
| **GPIO 0** | Forward (*Napred*) | Holdable (continuous repeat while held) |
| **GPIO 1** | Left (*Levo*) | Holdable (continuous repeat while held) |
| **GPIO 2** | Right (*Desno*) | Holdable (continuous repeat while held) |
| **GPIO 3** | Start / Pause | Single press + **Wake-up trigger from Light Sleep** |
| **GPIO 4** | Home / Dock | Single press (returns vacuum to charging base) |
| **GPIO 5** | MIN / MAX | Single press (toggles suction power & water drip rate) |
| **GPIO 6** | Spot Mode | Single press (spiral spot cleaning) |
| **GPIO 7** | Edge Mode (*Ivice*) | Single press (wall/edge cleaning) |

> **Hardware Build Note:** This prototype was built inside a repurposed **iRobot Roomba** remote control shell by modifying its original PCB. Full details on the board modifications and trace cuts are available in [HARDWARE_MOD.md](HARDWARE_MOD.md).

## ⚡ Key Features

* **Zero External Dependencies:** Uses native ESP32 `ledcAttach` / `ledcWrite` hardware PWM at 38 kHz with a 50% duty cycle—no `IRremote` library required.
* **Accurate Raw Timings:** Transmits 19-pulse raw microsecond arrays (4550 µs header + 4400 µs space, followed by 600/550 µs and 600/1650 µs bit bursts).
* **Battery Saving (Light Sleep):** Automatically enters `esp_light_sleep` after **10 seconds** of inactivity. Pressing the **Start / Pause** button (`GPIO 3`) instantly wakes the microcontroller.
* **Holdable Directional Controls:** Holding Forward, Left, or Right continuously transmits movement commands, while mode buttons include software debouncing and double-packet confirmation.

## 🚀 Getting Started

1. Open [ilife_v8s_remote.ino](ilife_v8s_remote.ino) in the **Arduino IDE** (with the ESP32 board package installed).
2. Wire your ESP32 to the modified PCB (or standalone buttons and IR driver circuit) according to the GPIO table above.
3. Select your ESP32 board and port, then click **Upload**.
4. Upon power-up, the green status LED will blink briefly for 200 ms to confirm the transmitter is ready.
