# Resistor colours

| Colour | Digit | Multiplier |
|---|---|---|
| Black | 0 | ×1 |
| Brown | 1 | ×10 |
| Red | 2 | ×100 |
| Orange | 3 | ×1 000 |
| Yellow | 4 | ×10 000 |
| Green | 5 | ×100 000 |
| Blue | 6 | ×1 000 000 |
| Violet | 7 | |
| Grey | 8 | |
| White | 9 | |

Tolerance band: brown ±1%, red ±2%, gold ±5%, silver ±10%.

- **4 bands:** digit, digit, multiplier, tolerance
- **5 bands:** digit, digit, digit, multiplier, tolerance

The tolerance band is usually set slightly apart. Hold the resistor with it on the right.

## Values used in this repo

The tolerance band is left out.

| Value | 4-band | 5-band | Used for |
|---|---|---|---|
| 220 Ω | red, red, brown | red, red, black, black | LEDs |
| 1 kΩ | brown, black, red | brown, black, black, brown | Dividers |
| 2 kΩ | red, black, red | red, black, black, brown | Dividers |
| 10 kΩ | brown, black, orange | brown, black, black, red | Pull-ups, sensor dividers |

Colours can be hard to tell apart on small blue resistors. If you have a multimeter, measure before you use one.
