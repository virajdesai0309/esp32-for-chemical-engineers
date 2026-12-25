# Lesson 2: The breadboard

**You will learn:** which holes are connected inside a breadboard. Most beginner wiring faults come from this.

## Think of headers and spools

![Which breadboard holes are connected](images/01-breadboard-internals.svg)

Hidden metal strips join some of the holes. Push two legs into the same strip and they are connected, as if you had bolted them onto the same header.

| Area | How it is joined | Process equivalent |
|---|---|---|
| **+ rail** (red line) | Along its length | Supply header |
| **− rail** (blue or black line) | Along its length | Return header |
| **Numbered columns** | Five holes together, a–e or f–j | A short 5-way manifold |
| **Centre gap** | Not joined | A physical break between two manifolds |

So `h5` and `j5` are connected, `h5` and `h6` are not, and `e5` and `f5` are not.

The drawings in this repo show the rail along the top edge only. Most boards have another pair along the bottom, and **the two pairs are not joined to each other.**

## The three classic mistakes

1. **Both legs of a part in the same column.** The current takes the metal strip and bypasses the part, like an open bypass line around your equipment.
2. **Expecting current to cross the gap.** It won't without a wire or a component.
3. **A rail that stops halfway.** On some long boards each rail is split in the middle. A gap in the coloured line is the clue.

## Try it

In the simulator:

1. Place an ESP32 and a breadboard.
2. Wire `3V3` to the + rail and `GND` to the − rail.
3. Put the virtual meter between the two rails. You should read about 3.3 V.
4. Add a wire from the + rail to `j5`. Measure from `h5` to the − rail, then from `h6` to the − rail.

**Predict first:** which of the two reads 3.3 V?

<details>
<summary>Answer</summary>

`h5`, because it shares a strip with `j5`. Column 6 is connected to nothing, so it has no meaningful reading.

</details>

<!-- When ready, remove these comment markers:
![Breadboard power rails in Tinkered](images/10-simulation.png)
![Breadboard power rails on the bench](images/20-bench.jpg)
-->

## On the bench

The ESP32 is wide and covers most of the holes on a standard breadboard. For the basics, leave it **off** the breadboard and run two male-to-female jumpers from its `3V3` and `GND` pins to the rails.

Use red for supply, black for ground, and any other colour for signals. It is your line colour code, and it makes faults much easier to spot.

## Quick check

1. Are `a10` and `e10` connected?
2. Are `e10` and `f10` connected?
3. A resistor has both legs in column 7, at `g7` and `i7`. Does it do anything?

<details>
<summary>Answers</summary>

1. Yes.
2. No. The centre gap separates them.
3. No. The strip bypasses it.

</details>

## Where you'd see this in a plant

Open a junction box and you'll find a terminal strip. Bridged terminals act like the rails, and individual terminals act like the columns.

---

Previous: [What is a circuit?](../01-what-is-a-circuit/README.md) · [Module index](../README.md) · Next: [First LED](../03-first-led/README.md)
