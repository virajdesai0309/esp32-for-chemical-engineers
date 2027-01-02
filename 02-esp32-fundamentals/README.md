# 02 ESP32 fundamentals

**Status: setup ready, lessons being built.** In this module the ESP32 stops being a power supply and starts being a controller.

| Folder | Lesson | Parts | Plant equivalent |
|---|---|---|---|
| [`00-setup`](00-setup/README.md) | **Do this first.** Install the software and send a test program | ESP32, USB data cable | Setting up the engineering workstation |
| [`01-first-program`](01-first-program/README.md) | Blink an LED | LED, 220 Ω | First PLC download |
| [`02-reading-a-button`](02-reading-a-button/README.md) | Digital input, built-in pull-up, debounce | Push button, LED, 220 Ω | PLC digital input (DI) |
| `03-analog-input-ldr` (on hold) | Turn a voltage into a number, then into engineering units | LDR, 10 kΩ | Analog input (AI) scaling |
| [`04-pwm-rgb-led`](04-pwm-rgb-led/README.md) | Vary an output from 0 to 100% | RGB LED module, push button | Time-proportioned output |
| [`05-oled-display`](05-oled-display/README.md) | Show a live value | 0.96 inch OLED, push button | Local indicator |
| `06-wifi-and-mqtt` | Send a reading to another device | ESP32 only | Link to SCADA |

## Choosing pins

**Start with the [pin guide](../reference/esp32-pins.md).** It has a colour-coded map, a suggested pin for each device in the kit, and the rules that protect your ESP32.

The short version: for a first project, use `D4`, `D13`, `D16` to `D19`, `D21` to `D23`, `D25` to `D27`, `D32` or `D33`. Use `D32` to `D35` for analog sensors.

---

Previous: [01 Basics](../01-basics/README.md) · Next: [03 Sensors and actuators](../03-sensors-and-actuators/README.md)
