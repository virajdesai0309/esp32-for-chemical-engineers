# ESP32 pins: what connects where

**Use this page** whenever you ask "which pin do I use for this?"

## Think of an I/O list

Before wiring a PLC, you make an I/O list: which signals are inputs, which are outputs, which are analog, and which terminal each one lands on. The ESP32 needs the same thing. The difference is that most of its terminals can do several jobs, and **your code decides which**.

| Plant signal | On the ESP32 | Example from the kit |
|---|---|---|
| **DI:** digital input | A pin that reads on or off | Push button, PIR sensor |
| **DO:** digital output | A pin that switches on or off | LED, relay, buzzer |
| **AI:** analog input | A pin that measures a voltage | MQ-2 gas sensor, soil sensor |
| **AO:** analog output | A pin that switches very fast to give an average (PWM) | LED brightness, servo position |
| **Fieldbus** | Two or more pins that carry messages (I2C, SPI) | OLED display, RFID reader |

## The pin map

![ESP32 30-pin board with every pin marked as good, input only, avoid or power](images/esp32-pin-map.svg)

This is for the **original ESP32** on a 30-pin board. An ESP32-S3 or C3 is different. The [setup page](../02-esp32-fundamentals/00-setup/README.md#step-8-read-the-reply) shows how to check your chip.

`D26`, `GPIO 26` and plain `26` all mean the same pin. The board says `D26`, and the code uses `26`.

## Choose a pin in four questions

1. **Does it send or receive?** Anything the ESP32 controls needs an output, so `D34`, `D35`, `VP` and `VN` won't work.
2. **Is the signal analog?** Use `D32` to `D35`, `VP` or `VN`. Other analog pins stop working when Wi-Fi is on.
3. **Is it a display or a reader?** Use its bus pins. For I2C that is `D21` (SDA) and `D22` (SCL).
4. **Anything else?** Pick any free green pin.

## Suggested pins for this kit

These are starting points. Each lesson gives the final choice.

| Device | Type | Pin | Watch out for |
|---|---|---|---|
| Red LED | DO | `D26` | 220 Ω resistor in series |
| Green LED | DO | `D33` | 220 Ω resistor in series |
| Push button | DI | `D27` | Turn on the built-in pull-up in code |
| Buzzer | DO | `D25` | |
| RGB LED module | DO × 3 | `D16`, `D17`, `D18` | Check whether your module has resistors on it |
| OLED display | I2C | `D21` SDA, `D22` SCL | Power from 3.3 V |
| DHT11 temperature and humidity | Digital data | `D4` | Power from 3.3 V |
| MQ-2 gas sensor | AI | `D34` | Its output can reach 5 V. Needs a [voltage divider](../01-basics/06-voltage-divider/README.md). |
| Soil moisture sensor | AI | `D35` | Power from 3.3 V |
| PIR or IR sensor | DI | `VN` (39) | Check that its output is 3.3 V or less |
| Ultrasonic sensor | DO + DI | `D16` TRIG, `D17` ECHO | ECHO is 5 V. Needs a voltage divider. |
| Servo motor | AO (PWM) | `D13` | The pin carries the signal only. Power it from 5 V. |
| Relay module | DO | `D32` | The pin carries the signal only. Low-voltage loads only. |
| RFID reader | SPI | `D18`, `D19`, `D23`, `D5`, plus one free pin for reset | Power from 3.3 V |

Two devices can share a suggestion, such as the RGB LED and the ultrasonic sensor. That is fine in separate projects. In the same project, move one to a free green pin.

## Signal and power are different things

**A pin tells a device what to do. It doesn't power the device.** A PLC output drives the coil of a contactor, not the pump motor. In the same way, an ESP32 pin can light a small LED through a resistor, but it can't run a motor.

| Needs | Take it from |
|---|---|
| On/off or data signal | The `S` pin in that row of the expansion board |
| 3.3 V for a sensor or display | A `V` pin, with the yellow jumper on `3V3` |
| 5 V for a servo, relay or ultrasonic sensor | A `5V` pin in the power block |
| Return path, always | Any `GND` pin. Every device must share the same GND. |

**Keep the yellow jumper on 3V3.** On 5V, every `V` pin beside your signal pins would carry 5 V.

## Five rules that protect your ESP32

1. **3.3 V is the limit on a signal pin.** Treat it as the design pressure.
2. **Unplug before wiring.**
3. **Never run a motor, servo or relay coil from a signal pin.**
4. **One output per pin.** Never join two outputs together.
5. **Put a resistor in series with every LED.**

## Why some pins are marked CARE or NO

| Pins | Reason |
|---|---|
| `D2`, `D5`, `D12`, `D15` | The ESP32 reads them as it starts, to decide how to start. A device holding one at the wrong level can stop it starting or uploading. |
| `D14` | Sends short pulses at start-up. A relay on this pin could click by itself. |
| `TX0`, `RX0` | Used for uploading and the Serial Monitor |
| `EN` | The reset line |
| GPIO 6 to 11 | Used by the memory that holds your program. They aren't on a 30-pin board. |

RFID uses `D5` by choice, because its idle level is the one the ESP32 expects at start-up.

**Check what each output does at power-up,** just as you would for a control valve's fail position.

## Where the analogy breaks down

A PLC terminal is usually fixed as one type, isolated and protected against wiring mistakes. An ESP32 pin has almost no protection. A wrong voltage that would only trip a fuse on a PLC card can destroy the pin, or the whole chip.

## Sources

- [Espressif: GPIO documentation for the ESP32](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/gpio.html)
- [Espressif: an interactive pinout reference](https://developer.espressif.com/blog/2026/08/esp32pin-pinout-reference/)
- [Random Nerd Tutorials: ESP32 pinout reference](https://randomnerdtutorials.com/esp32-pinout-reference-gpios/)

---

[Reference index](README.md) · [02 ESP32 fundamentals](../02-esp32-fundamentals/README.md)
