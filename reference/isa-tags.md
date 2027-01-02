# Instrument tags

Projects label devices in the style of ISA-5.1, the standard behind P&ID tags. The first letter is what is measured. The following letters say what the device does. The number is the loop.

**TT-101** = Temperature Transmitter, loop 101.

| First letter | Measures | | Later letters | Function |
|---|---|---|---|---|
| T | Temperature | | T | Transmitter |
| L | Level | | I | Indicator |
| P | Pressure | | C | Controller |
| F | Flow | | V | Valve |
| A | Analysis, such as gas | | S | Switch |
| H | Hand (operator) | | AH / AL | Alarm high / alarm low |
| W | Weight | | Q (second letter) | Total so far |

| Tag | Reads as | Device in this repo |
|---|---|---|
| TT-101 | Temperature transmitter | Temperature sensor |
| TI-101 | Temperature indicator | OLED display |
| TAH-101 | Temperature alarm, high | Red LED and buzzer |
| LT-201 | Level transmitter | Ultrasonic sensor |
| LIC-201 | Level indicating controller | Control code in the ESP32 |
| LV-201 | Level control valve | Servo |
| AT-301 | Analysis transmitter | MQ-2 |
| AAH-301 | Analysis alarm, high | LED and buzzer |
| HS-401 | Hand switch | Push button |
| WQI-101 | Weight total indicator | OLED display in the bag counter |

Using tags in code makes it readable to a process engineer: `TAH101_SETPOINT` says more than `limit1`.
