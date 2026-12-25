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

- ESP32, breadboard and jumpers from Lesson 3
- 2 × red LED
- 2 × 220 Ω resistor

## Circuit A: two LEDs in series

![Two LEDs in series](images/01-wiring-series.svg)

| From | To |
|---|---|
| + rail | `j4` |
| 220 Ω resistor | `h4` and `h9` |
| LED 1, long leg then short leg | `g9`, `g11` |
| Jumper | `h11` and `h13` |
| LED 2, long leg then short leg | `g13`, `g15` |
| `j15` | − rail |

**Predict:** will both LEDs light?

<details>
<summary>What happens</summary>

They stay dark, or glow very faintly. Each red LED needs about 2 V, so two in series need about 4 V. The supply has only 3.3 V. The pump head is too low to open both NRVs.

Nothing is broken. The pressure budget doesn't close.

</details>

## Circuit B: two LEDs in parallel

![Two LEDs in parallel, each with a resistor](images/02-wiring-parallel.svg)

| From | To |
|---|---|
| + rail | `j3` and `j12` |
| Resistor 1 | `h3` and `h7` |
| LED 1, long leg then short leg | `g7`, `g9` |
| Resistor 2 | `h12` and `h16` |
| LED 2, long leg then short leg | `g16`, `g18` |
| `j9` and `j18` | − rail |

Both light at normal brightness. Each branch sees the full 3.3 V and takes about 6 mA, so the supply delivers about 12 mA in total.

**Now pull out LED 1.** LED 2 stays lit. In a series circuit, removing one part would stop everything.

<!-- When ready, remove these comment markers:
![Series circuit in Tinkered](images/10-simulation-series.png)
![Parallel circuit in Tinkered](images/11-simulation-parallel.png)
![Both circuits on the bench](images/20-bench.jpg)
-->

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

*To be added after the bench build.*

---

Previous: [First LED](../03-first-led/README.md) · [Module index](../README.md) · Next: [Buttons and switches](../05-buttons-and-switches/README.md)
