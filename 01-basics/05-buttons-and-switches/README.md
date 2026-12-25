# Lesson 5: Buttons and switches

**You will learn:** how to control a circuit by hand, and why digital inputs need a pull-up resistor.

## Think of an isolation valve

A switch either passes current or blocks it. Remember the reversed wording: **closed switch = open valve.**

| Part | Behaviour | Plant equivalent |
|---|---|---|
| Push button | Conducts only while pressed | Spring-return button, such as alarm acknowledge |
| Latching switch (not in this kit) | Stays where you leave it | Maintained selector switch |

You'll also see **NO** (normally open) and **NC** (normally closed). "Normal" means the untouched state, as it does for valves and pressure switches.

## Parts

- ESP32, breadboard and jumpers
- 1 × push button with 4 legs
- 1 × red LED
- 1 × 220 Ω resistor

If your button came on a small board with three pins, it is a module with extra parts on it. Use a bare 4-leg button here, and keep the module for [module 02](../../02-esp32-fundamentals/README.md).

## Know the 4-leg button

The four legs are really two terminals with two legs each. Straddle the button over the centre gap as drawn: the legs facing each other **across the gap** are already joined. Pressing connects the left pair to the right pair.

If the LED is on all the time, the button is probably turned 90°.

## Wiring

![Push button controlling an LED](images/01-wiring-diagram.svg)

| From | To |
|---|---|
| ESP32 `3V3` / `GND` | + rail / − rail |
| + rail | `j6` |
| Button | `e6`, `f6`, `e8`, `f8` |
| 220 Ω resistor | `h8` and `h13` |
| LED, long leg then short leg | `g13`, `g15` |
| `j15` | − rail |

Press the button and the LED lights. Release it and the LED goes out.

You don't need a latching switch for this build. Think about where a plant would use one, then try question 3 below.

<!-- When ready, remove these comment markers:
![Button circuit in Tinkered](images/10-simulation.png)
![Button circuit on the bench](images/20-bench.jpg)
-->

## The pull-up resistor

Soon the ESP32 will read the button instead of the LED. That creates a new problem: when the button is open, the input pin is connected to nothing. It is an isolated dead leg with an unknown pressure, and the pin reads randomly. This is called a **floating input**.

![Pull-up resistor with button released and pressed](images/02-pull-up-concept.svg)

A 10 kΩ resistor to 3.3 V fixes it:

- **Released:** the resistor holds the pin at 3.3 V, so it reads HIGH. It is like a small purge that keeps a dead leg pressurised.
- **Pressed:** the button vents the pin to ground, so it reads LOW. Only a small current flows: 3.3 / 10 000 = 0.33 mA.

So **pressed reads LOW**. It feels backwards, but it's very common. Many ESP32 pins have a pull-up built in that you can switch on in code, so you often won't need the external resistor.

## Quick check

1. Why use 10 kΩ for the pull-up and not a plain wire?
2. An emergency stop should be NC. Why?
3. Push button or latching switch: which for "start pump", and which for "hand/auto"?

<details>
<summary>Answers</summary>

1. With a plain wire, pressing the button would connect 3.3 V directly to ground: a short circuit.
2. Current flows while everything is healthy. A cut wire or a loose terminal then looks the same as a pressed button, so the system fails safe.
3. A push button for "start pump", because it is a momentary command. A latching switch for "hand/auto", because the choice has to stay where you leave it.

</details>

## Where you'd see this in a plant

Level, pressure and limit switches are all contacts wired to PLC digital inputs, with the same questions: NO or NC, and what does the input read if the wire breaks?

## Lab notes

*To be added after the bench build.*

---

Previous: [Series and parallel](../04-series-and-parallel/README.md) · [Module index](../README.md) · Next: [Voltage divider](../06-voltage-divider/README.md)
