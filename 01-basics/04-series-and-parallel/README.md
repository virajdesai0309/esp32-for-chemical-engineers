# Lesson 4: Series and parallel

**You will learn:** how voltage and current split when parts share a circuit.

## Think of equipment in a line, or on a header

| | Series | Parallel |
|---|---|---|
| Process picture | Exchangers one after another | Exchangers fed from the same header |
| Flow / current | Same through each | Splits between branches |
| Pressure drop / voltage | Adds up | Same across each |
| Resistors | R = R1 + R2 | 1/R = 1/R1 + 1/R2 |

Adding a restriction in series reduces flow. Adding a parallel branch *increases* total flow, because you've given it another path.

## Parts

| | | |
|:---:|:---:|:---:|
| <img src="../03-first-led/images/22-part-esp32-expansion-board.jpg" width="240" alt="ESP32 plugged into the expansion board"> | <img src="../03-first-led/images/23-part-breadboard.jpg" width="240" alt="Full-size breadboard"> | <img src="../03-first-led/images/24-part-red-led.jpg" width="240" alt="Red LEDs"> |
| **ESP32 on its expansion board** × 1 | **Breadboard** × 1 | **Red LED** × 2 |
| <img src="../03-first-led/images/25-part-resistor-220.jpg" width="240" alt="Strip of 220 ohm resistors"> | <img src="../03-first-led/images/26-part-jumper-m-f.jpg" width="240" alt="Male-to-female jumper wires"> | <img src="../03-first-led/images/27-part-jumper-m-m.jpg" width="240" alt="Male-to-male jumper wires"> |
| **220 Ω resistor** × 2 | **Male-to-female jumper** × 2 | **Male-to-male jumper** × 4 |

You also need a USB cable for power. The series circuit uses only one resistor and three male-to-male jumpers.

## Before you build

- **Supply:** connect the expansion board as in [Lesson 3](../03-first-led/README.md): `D13` row `V` pin to the + rail, and a `GND` pin to the − rail.
- **Unplug USB before every wiring change.**
- **Simulator and bench use different holes.** The path is the same. Use the simulator tables for Tinkered and the bench tables with the photos.
- **Use one half of the rails.** My board has a gap halfway along the printed rail lines. A gap can mean the rail is split there, so keep every rail connection on the same side of it.
- **Check your row numbers.** On my board the two halves are numbered from opposite ends. The bench tables use the numbers printed beside each half.

## Circuit A: two LEDs in series

One path. The current goes through one LED and then the other.

### In the simulator

![Two LEDs in series](images/01-wiring-series.svg)

| From | To |
|---|---|
| + rail | `j4` |
| 220 Ω resistor | `h4` and `h9` |
| LED 1, long leg then short leg | `g9`, `g11` |
| Jumper | `h11` and `h13` |
| LED 2, long leg then short leg | `g13`, `g15` |
| `j15` | − rail |

### On the bench

![Bench wiring for two LEDs in series](images/03-bench-series.svg)

| Step | From | To |
|---|---|---|
| 1. Feed | + rail | `A11` |
| 2. Resistor | `E11` | `E28` |
| 3. LED 1 | Long leg, row 28 | Short leg, row 29 |
| 4. Link | `B29` | `B35` |
| 5. LED 2 | Long leg, row 35 | Short leg, row 36 |
| 6. Return | `A36` | − rail |

![The series circuit, power off](images/21-bench-series-wiring.jpg)

**Predict:** will both LEDs light?

<details>
<summary>What happens</summary>

They are dim, and with some LEDs they stay dark. Each red LED needs about 2 V for normal brightness, so two in series need about 4 V. The supply has only 3.3 V.

Mine did light, but dimly. An LED starts to open a little below 2 V, so a small current gets through. The pump head is just enough to crack both NRVs open, not to open them fully.

Nothing is broken. The pressure budget doesn't close.

![Both LEDs in series, dimly lit](images/20-bench-series.jpg)

The camera makes them look brighter than they are.

</details>

## Circuit B: two LEDs in parallel

Two separate branches between the same two rails. Each has its own feed, resistor, LED and return.

### In the simulator

![Two LEDs in parallel, each with a resistor](images/02-wiring-parallel.svg)

| From | To |
|---|---|
| + rail | `j3` and `j12` |
| Resistor 1 | `h3` and `h7` |
| LED 1, long leg then short leg | `g7`, `g9` |
| Resistor 2 | `h12` and `h16` |
| LED 2, long leg then short leg | `g16`, `g18` |
| `j9` and `j18` | − rail |

### On the bench

![Bench wiring for two LEDs in parallel](images/04-bench-parallel.svg)

**Branch 1, left half of the board**

| Step | From | To |
|---|---|---|
| 1. Feed | + rail | `C11` |
| 2. Resistor | `E11` | `E28` |
| 3. LED 1 | Long leg, row 28 | Short leg, row 29 |
| 4. Return | `C29` | − rail |

**Branch 2, right half of the board.** Use the letters and numbers that start from the far end.

| Step | From | To |
|---|---|---|
| 5. Feed | + rail | `C29` |
| 6. Resistor | `E29` | `E11` |
| 7. LED 2 | Long leg, row 11 | Short leg, row 9 |
| 8. Return | `A9` | − rail |

![The parallel circuit, power off](images/23-bench-parallel-wiring.jpg)

Commission one branch at a time:

1. Build branch 1 and power up. LED 1 should light.
2. Unplug, build branch 2 and power up again. Both should light.

**Predict:** will they be brighter or dimmer than in series?

<details>
<summary>What happens</summary>

Both light at normal brightness. Each branch sees the full 3.3 V and takes about 6 mA, so the supply delivers about 12 mA in total.

![Both LEDs in parallel, brightly lit](images/22-bench-parallel.jpg)

</details>

**Now unplug, pull out LED 1, and power up again.** LED 2 stays lit. In a series circuit, removing one part would stop everything.

<!-- When ready, remove these comment markers:
![Series circuit in Tinkered](images/10-simulation-series.png)
![Parallel circuit in Tinkered](images/11-simulation-parallel.png)
-->

## If it doesn't work

| What you see | Likely cause |
|---|---|
| Parallel: both dark, ESP32 light on | No supply at that part of the rail, or both LEDs the wrong way round |
| Both dark, ESP32 light off | Possible short circuit. **Unplug at once** and look for anything joining + and −. |
| Parallel: only one lit | The fault is in the dark LED's branch. Check its feed, resistor, LED direction and return. |
| Parallel: both dim | They may still be wired in series, or sharing one resistor |
| Series: both dark | One LED may be reversed. If both are correct, your LEDs may need more than 3.3 V between them. |

[Lesson 7](../07-fault-finding/README.md) covers fault finding in full.

## Why each LED gets its own resistor

You could try to share one resistor between two parallel LEDs, but no two LEDs open at exactly the same voltage. The one that opens first takes more of the current. It's the same maldistribution you get between parallel exchangers without balancing valves.

## Quick check

1. What is the resistance of two 220 Ω resistors in series? In parallel?
2. You have ten sensors that each need 3.3 V. Series or parallel?

<details>
<summary>Answers</summary>

1. 440 Ω in series, 110 Ω in parallel.
2. Parallel, so each one sees the full 3.3 V. That is what the breadboard rails are for.

</details>

## Where you'd see this in a plant

Trip contacts are often wired in series so that any one opening stops the pump. The fail-safe choice comes from the same rule: break a series loop anywhere and it all stops.

## Lab notes

- **Series worked first time, but the LEDs were quite dim.** That is the 3.3 V supply being shared between two LEDs.
- **Parallel did not work at first.** I went back over the wiring and got both LEDs lit.
- **In the working build,** each branch has its own feed and return, and every rail connection is on the same half of the rails.
- **Side by side, the difference is clear.** Same supply, same type of LED, but much brighter in parallel.

---

Previous: [First LED](../03-first-led/README.md) · [Module index](../README.md) · Next: [Buttons and switches](../05-buttons-and-switches/README.md)
