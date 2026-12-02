# Hardware Modification: Repurposing an iRobot Roomba Remote PCB

Instead of building a custom enclosure and button matrix from scratch, this project repurposes the ergonomic shell, silicone keypad, and built-in IR driver circuit of a donor **iRobot Roomba** remote control.

## 1. Stripping the Original Electronics

* **Remove the Factory MCU:** Desolder and remove the original **SOP-14** microcontroller (7 pins per side) from the PCB. Its exposed solder pads serve as convenient anchor points for wiring the ESP32.
* **Clear Power & Auxiliary SMD Components:** Remove the original SMD components near the battery input terminals and across the board—leaving **only** the output driver section (the transistor and resistors driving the 940nm IR LED and the green status LED).
* **Cut Unused Power Traces:** Isolate the original battery power traces where necessary so they do not interfere with the ESP32 power supply.

## 2. Reusing the IR & Status LED Driver

* On the top-right side of the removed SOP-14 footprint (**Pin 14**, closest to the top LEDs), the original PCB trace connects directly to the base/input of the onboard transistor driver.
* Solder **GPIO 10** from the ESP32 directly to this **Pin 14 solder pad**. Driving this single pin with a 38 kHz PWM signal triggers both the **IR emitter** and the **green indicator LED** simultaneously.

## 3. Splitting Dual Rocker Buttons into 4 Independent Keys

* The donor Roomba remote features two dual-sided rocker buttons (each side originally bridged to perform the same function).
* **Trace Cuts:** Carefully cut the copper traces connecting the two halves of both dual buttons, turning those 2 rocker switches into **4 completely independent tactile buttons**.
* Combined with the remaining buttons on the board, this provides **8 separate button inputs**.

## 4. Wiring Ground (`GND`) & Button Lines

* Bridge the common button return pads together with jumper wires to establish a shared **`GND`** bus across all 8 buttons.
* Run thin insulated wires from the individual signal pads of each of the 8 buttons directly to **GPIO 0 through GPIO 7** on the ESP32 (configured with internal `INPUT_PULLUP` resistors in software).
