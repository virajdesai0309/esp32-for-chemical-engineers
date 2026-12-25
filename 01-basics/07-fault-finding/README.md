# Lesson 7: Fault finding

**You will learn:** a fixed order for checking a circuit that doesn't work.

## Think of a pump with no flow

You wouldn't start by dismantling the pump. You'd check power, then the valve line-up, then pressure along the line until you find where it disappears. Do the same here.

## Work from the supply towards ground

1. **Anything hot or smelling?** Unplug at once and look for a short.
2. **Is there supply?** Is the ESP32's power light on? Does the + rail read about 3.3 V against the − rail?
3. **Is the line-up right?** Unplug, then compare every hole number with the wiring table, one row at a time.
4. **Is it the right way round?** LED long leg towards the supply.
5. **Is it the right part?** Read the resistor colours again. 220 Ω and 22 kΩ differ by one band.
6. **Is it making contact?** Push in each leg and jumper. Loose contacts are very common.
7. **Follow the voltage.** With power on, keep the black probe on the − rail and move the red probe along the path. The fault is where the reading stops making sense.
8. **Swap one thing at a time.** Try a different jumper, then a different LED.

## Reading the voltages

For the Lesson 3 circuit, measured against the − rail:

| Point | Healthy | If it's wrong |
|---|---|---|
| + rail | about 3.3 V | No supply, or the rail isn't connected |
| `f5`, before the resistor | about 3.3 V | The jumper from the rail is faulty |
| `f10`, between resistor and LED | about 2 V | 3.3 V: the LED is open, reversed, or not grounded. 0 V: the resistor isn't connected, or there's a short to ground. |
| `f12`, after the LED | about 0 V | The connection to the − rail is broken |

The 3.3 V case surprises people. With no flow there is no pressure drop, so the full supply pressure appears right up to the blockage. A blocked line does exactly the same.

## Using a multimeter

| Setting | Process equivalent | How to connect |
|---|---|---|
| DC volts (V⎓) | DP gauge | **Across** the part, power on |
| Continuity (beep) | Checking a line is clear | Across the wire, **power off** |
| Resistance (Ω) | Checking a restriction | Across the part, **power off**, one leg out of the circuit |
| Current (mA) | In-line flow meter | Break the loop and put the meter **in series** |

**Never connect the meter across a supply in current mode.** It behaves like a plain wire and creates a short circuit. Move the probes back to the volts socket when you finish.

## Try it

Ask a friend to put one fault into your Lesson 3 circuit while you look away, or do it yourself in the simulator and come back later. Find it using the list above.

## Where you'd see this in a plant

This is a loop check. The instrument technician works from the power supply to the field device and back, one point at a time, for the same reason.

## Lab notes

*To be added after the bench build.*

---

Previous: [Voltage divider](../06-voltage-divider/README.md) · [Module index](../README.md) · Next: [02 ESP32 fundamentals](../../02-esp32-fundamentals/README.md)
