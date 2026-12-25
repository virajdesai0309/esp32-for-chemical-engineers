# Lesson 1: What is a circuit?

**You will learn:** what voltage, current and resistance are, and how one equation ties them together. Nothing to build yet.

## Think of a pumped loop

![A pumped process loop next to an electrical loop](images/01-process-vs-electrical-loop.svg)

A pump raises the pressure. Liquid flows through a valve and a restriction, loses that pressure, and returns to the suction tank. An electrical circuit does the same thing with charge instead of liquid.

| Process | Electrical | Unit |
|---|---|---|
| Pressure difference, ΔP | Voltage, V | volt (V) |
| Flow rate, Q | Current, I | ampere (A). We mostly use mA. |
| Resistance to flow | Resistance, R | ohm (Ω) |

Two points follow directly:

- **Voltage is always a difference.** "3.3 V" means 3.3 V above ground, just as gauge pressure is measured against atmosphere. Ground (GND) is our zero.
- **Current is the same all the way round a single loop.** The resistor does not use up current, just as a restriction does not use up liquid. What gets used is the pressure.

## Ohm's law

```
V = I × R        I = V / R        R = V / I
```

More pressure gives more flow. More resistance gives less.

**Example:** 3.3 V across a 220 Ω resistor.

```
I = 3.3 / 220 = 0.015 A = 15 mA
```

## Where the analogy breaks down

- **Most plant flow is not linear.** In turbulent flow, ΔP rises with Q². Ohm's law is linear, so a resistor behaves like *laminar* flow, not like an orifice plate in a turbulent line.
- **A cut pipe spills. A cut wire doesn't.** Break the loop anywhere and current stops everywhere.
- **"Open" and "closed" swap meaning.** A *closed* switch lets current through. A *closed* valve stops flow. This catches every process engineer at least once.

## Short circuit

Connect supply straight to ground with a bare wire and R is almost zero, so I becomes very large. It is a pump discharging into a wide-open line with nothing to limit it, and the wire or supply heats up. **Every circuit needs something that limits current.**

## Quick check

1. You double the resistance and keep the voltage the same. What happens to the current?
2. What current flows with 3.3 V across 1 kΩ?
3. A switch is open. Is current flowing?

<details>
<summary>Answers</summary>

1. It halves.
2. 3.3 / 1000 = 0.0033 A = 3.3 mA.
3. No. An open switch is like a closed valve.

</details>

## Where you'd see this in a plant

A 4–20 mA loop uses the "same current everywhere in a loop" rule. The transmitter sets the current, so the control room reads the same value even though the long cable adds resistance and drops some voltage.

---

[Module index](../README.md) · Next: [The breadboard](../02-breadboard/README.md)
