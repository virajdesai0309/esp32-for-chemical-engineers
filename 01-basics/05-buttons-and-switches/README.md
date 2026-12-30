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

| | | |
|:---:|:---:|:---:|
| <img src="../../00-start-here/images/31-push-buttons.jpg" width="240" alt="Push buttons with four legs"> | <img src="../03-first-led/images/24-part-red-led.jpg" width="240" alt="Red LEDs"> | <img src="../03-first-led/images/25-part-resistor-220.jpg" width="240" alt="Strip of 220 ohm resistors"> |
| **4-leg push button** × 1 | **Red LED** × 1 | **220 Ω resistor** × 1 |
| <img src="../03-first-led/images/22-part-esp32-expansion-board.jpg" width="240" alt="ESP32 plugged into the expansion board"> | <img src="../03-first-led/images/23-part-breadboard.jpg" width="240" alt="Full-size breadboard"> | <img src="../03-first-led/images/27-part-jumper-m-m.jpg" width="240" alt="Male-to-male jumper wires"> |
| **ESP32 on its expansion board** × 1 | **Breadboard** × 1 | **Male-to-male jumper** × 2 |

You also need 2 × [male-to-female jumpers](../03-first-led/images/26-part-jumper-m-f.jpg) for the supply, and a USB cable for power.

If your button came on a small board with three pins, it is a module with extra parts on it. Use a bare 4-leg button here, and keep the module for [module 02](../../02-esp32-fundamentals/README.md).

## Know the 4-leg button

The four legs are really two terminals with two legs each. Straddle the button over the centre gap: the legs facing each other **across the gap** are already joined. Pressing connects one pair to the other.

If the LED is on all the time, the button is probably turned 90°.

## Wiring in the simulator

![Push button controlling an LED](images/01-wiring-diagram.svg)

| From | To |
|---|---|
| ESP32 `3V3` / `GND` | + rail / − rail |
| + rail | `j6` |
| Button | `e6`, `f6`, `e8`, `f8` |
| 220 Ω resistor | `h8` and `h13` |
| LED, long leg then short leg | `g13`, `g15` |
| `j15` | − rail |

## Wiring on the bench

The hole numbers are different, but the path is the same.

![Bench wiring for a push button controlling an LED](images/03-bench-button.svg)

| Step | From | To |
|---|---|---|
| Supply | Expansion board `D13` row `V` pin, and a `GND` pin | + rail and − rail |
| 1. Feed | + rail | `B4` |
| 2. Push button | Left legs `D4` and `D6` | Right legs opposite, in column G |
| 3. Resistor | `B6` | `B23` |
| 4. LED | Long leg `C23` | Short leg `C25` |
| 5. Return | `E25` | − rail |

- **The button is the only link between row 4 and row 6.** The feed goes in on one row and the resistor leaves on the other.
- **Rails:** this build uses the right pair. Keep all four rail connections on the same side of the gap in the printed lines.
- **Row numbers:** use the ones printed next to column A.

![The finished wiring, power off](images/21-bench-wiring.jpg)

## Do it

1. Build the circuit in the simulator and press the button.
2. Unplug USB and build the bench circuit. Press the button down until it sits flat on the breadboard.
3. Trace the path with your finger: + rail → row 4 → button → row 6 → resistor → LED → − rail.
4. Plug in the expansion board's USB-C. **The LED should stay dark.**
5. Hold the button down. The LED lights. Let go and it goes out.

![Button held down and the LED lit](images/20-bench.jpg)

The ESP32 is only a power supply here. The button controls the LED directly, with no program.

You don't need a latching switch for this build. Think about where a plant would use one, then try question 3 below.

<!-- When ready, remove these comment markers:
![Button circuit in Tinkered](images/10-simulation.png)
-->

## If it doesn't work

| What you see | Likely cause |
|---|---|
| LED on all the time | The button is turned 90°, or the feed and the resistor are in the same row |
| LED never lights | The button isn't pushed fully in, the LED is the wrong way round, or a rail has no supply |
| LED flickers while you hold the button | A loose leg or jumper |

To find out whether the button is the problem, unplug and move the feed jumper from `B4` to `A6`. That bypasses the button. Power up: if the LED now lights, the fault is at the button. If it stays dark, the fault is further along. [Lesson 7](../07-fault-finding/README.md) covers fault finding in full.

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

- **No latching switch in my kit,** so I built this with a push button only.
- **It works as a momentary control:** the LED lights only while the button is held down.
- **For the photo,** I held the button down with a pen and ran the board from a power bank.

---

Previous: [Series and parallel](../04-series-and-parallel/README.md) · [Module index](../README.md) · Next: [Voltage divider](../06-voltage-divider/README.md)
