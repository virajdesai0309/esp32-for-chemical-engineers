# Lesson 6: Voltage divider

> **Bench build on hold.** My kit has an LDR *module* (HW-072), which only gives an on/off output. This lesson needs a bare 2-leg LDR and a multimeter, so I'll build it once I have them. You can still read it and run the circuit in the simulator, or go on to [Lesson 7](../07-fault-finding/README.md).

**You will learn:** how two resistors make an in-between voltage. This is how many simple sensors work, and how you protect the ESP32 from 5 V signals.

## Think of two restrictions with a pressure tapping between them

Put two restrictions in series and fit a pressure gauge between them. The gauge reads somewhere between inlet and outlet pressure, depending on which restriction takes more of the drop.

```
3.3 V ──[ R1 ]──┬──[ R2 ]── GND
                │
               Vout

Vout = Vin × R2 / (R1 + R2)
```

- Equal resistors: Vout is half of Vin.
- R1 gets smaller: Vout rises.
- R2 gets smaller: Vout falls.

## Turn it into a sensor

An **LDR** is a resistor whose value falls as light increases. Use it as R1, and Vout follows the light level. You've built a crude transmitter: light in, voltage out.

## Parts

- ESP32, breadboard and jumpers
- 1 × LDR (the bare 2-leg part)
- 1 × 10 kΩ resistor: brown-black-orange (4-band) or brown-black-black-red-brown (5-band)
- A meter: the simulator's, or a real multimeter set to DC volts

## Wiring

![LDR and resistor voltage divider](images/01-wiring-diagram.svg)

| From | To |
|---|---|
| ESP32 `3V3` / `GND` | + rail / − rail |
| + rail | `j4` |
| LDR (either way round) | `h4` and `h9` |
| 10 kΩ resistor | `i9` and `i14` |
| `j14` | − rail |
| Vout | `f9` (measure from here to the − rail) |

## Do it

LDR values vary a lot. These examples show the pattern, not what you'll measure.

| Light | Example LDR value | Calculated Vout |
|---|---|---|
| Bright | 1 kΩ | 3.3 × 10 / (1 + 10) = 3.0 V |
| Room | 10 kΩ | 3.3 × 10 / (10 + 10) = 1.65 V |
| Dim | 50 kΩ | 3.3 × 10 / (50 + 10) = 0.55 V |

Change the light in the simulator, or cover the LDR with your finger on the bench, and watch Vout. No multimeter? Do this one in the simulator. In module 02 the ESP32 will read the voltage for you.

**Predict:** what happens if you swap the LDR and the 10 kΩ resistor?

<details>
<summary>Answer</summary>

It reverses. Vout now falls as light increases, like changing a controller from direct to reverse acting.

</details>

<!-- When ready, remove these comment markers:
![LDR divider in Tinkered](images/10-simulation.png)
![LDR divider on the bench](images/20-bench.jpg)
-->

## The other use: letting down 5 V

ESP32 signal pins must not see 5 V. A divider works as a let-down station for a signal. With R1 = 1 kΩ and R2 = 2 kΩ:

```
Vout = 5 × 2 / (1 + 2) = 3.33 V
```

That is within the [3.6 V tolerance](https://docs.espressif.com/projects/esp-faq/en/latest/hardware-related/hardware-design.html) Espressif gives. We'll use this for the ultrasonic sensor's ECHO pin and for the MQ-2.

## Where the analogy breaks down

A divider is for **signals, not power**. Take real current from Vout and the voltage sags, just as the pressure at your tapping falls if you draw flow from it. To run a motor or a module you need a regulator, which holds its outlet steady the way a pressure control valve does.

## Quick check

1. Vin = 5 V, and both resistors are 10 kΩ. What is Vout?
2. Vout reads 0 V no matter how bright the light is. Name two possible causes.

<details>
<summary>Answers</summary>

1. 2.5 V.
2. The LDR is not connected (open circuit), there is no 3.3 V supply, or Vout is shorted to ground.

</details>

## Where you'd see this in a plant

A thermistor in a small temperature controller is often read this way. A strain-gauge pressure transmitter uses a refined version: two dividers side by side, called a Wheatstone bridge.

## Lab notes

*To be added after the bench build.*

---

Previous: [Buttons and switches](../05-buttons-and-switches/README.md) · [Module index](../README.md) · Next: [Fault finding](../07-fault-finding/README.md)
