# 02 ESP32 fundamentals

**Status: planned.** In this module the ESP32 stops being a power supply and starts being a controller.

| Folder | Lesson | Parts | Plant equivalent |
|---|---|---|---|
| [`00-setup`](00-setup/README.md) | **Do this first.** Install the software and send a test program | ESP32, USB data cable | Setting up the engineering workstation |
| `01-first-program` | Blink an LED | LED, 220 Ω | First PLC download |
| `02-reading-a-button` | Digital input, built-in pull-up, debounce | Push button | PLC digital input (DI) |
| `03-analog-input-ldr` | Turn a voltage into a number, then into engineering units | LDR, 10 kΩ | Analog input (AI) scaling |
| `04-pwm-rgb-led` | Vary an output from 0 to 100% | KY-016 RGB LED | Time-proportioned output |
| `05-oled-display` | Show a live value | 0.96 inch OLED | Local indicator |
| `06-wifi-and-mqtt` | Send a reading to another device | ESP32 only | Link to SCADA |

## Choosing pins

These notes apply to the **original ESP32** (WROOM-32). Other versions differ, so [identify your board](../00-start-here/README.md#2-identify-your-esp32) first.

| Pins | Note |
|---|---|
| GPIO 6–11 | Used by the internal flash memory. Don't connect anything. |
| GPIO 34–39 | Input only, with no built-in pull-up |
| GPIO 0, 2, 5, 12, 15 | Read at start-up to set the boot mode. Avoid them while learning. |
| GPIO 1, 3 | Used by the USB serial link |
| GPIO 32–39 (ADC1) | Use these for analog inputs. The other group, ADC2, can't be relied on while Wi-Fi is running. |

Source: [Espressif GPIO documentation](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/gpio.html).

---

Previous: [01 Basics](../01-basics/README.md) · Next: [03 Sensors and actuators](../03-sensors-and-actuators/README.md)
