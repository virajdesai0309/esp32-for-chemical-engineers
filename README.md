# esp32-for-chemical-engineers

Learning electronics from zero, one circuit at a time, explained in process engineering language.

I'm a chemical process engineer and a complete beginner in electronics. This repo documents what I learn, as I learn it, so that other chemical engineers can follow along. You don't need any electronics background. If you know what a pump, a control valve and a P&ID are, you already have most of the mental model.

![A pumped process loop next to an electrical loop](01-basics/01-what-is-a-circuit/images/01-process-vs-electrical-loop.svg)

## The idea in one table

| Electronics | Process plant |
|---|---|
| Voltage (V) | Pressure difference |
| Current (I) | Flow rate |
| Resistor | Restriction that causes pressure loss |
| Diode | Non-return valve (NRV) |
| LED | An NRV that lights up when there is forward flow |
| Switch | Isolation valve (but a *closed* switch is an *open* valve) |
| Ground (GND) | Zero-pressure datum and return header |
| ESP32 | A small PLC with Wi-Fi |

The [full analogy table](reference/analogies.md) also says where each comparison stops working.

## Start here

1. Read [SAFETY.md](SAFETY.md). It is short.
2. Go through [00-start-here](00-start-here/README.md) to check your parts and set up the simulator.
3. Do the [basics](01-basics/README.md) in order. Each lesson takes a few minutes to read, plus time to build.

## Lessons

| Module | What it covers | Status |
|---|---|---|
| [00 Start here](00-start-here/README.md) | Parts, tools, simulator, first power-up | Ready |
| [01 Basics](01-basics/README.md) | Circuits, breadboard, LEDs, resistors, buttons, voltage dividers. No code. | Bench builds done for lessons 3 to 5 |
| [02 ESP32 fundamentals](02-esp32-fundamentals/README.md) | Software setup, first program, inputs, outputs, display, Wi-Fi | Setup ready, lessons planned |
| [03 Sensors and actuators](03-sensors-and-actuators/README.md) | Temperature, level, gas, moisture, relay, servo and more | Planned |
| [04 Process projects](04-process-projects/README.md) | Temperature alarm, tank level control, gas alarm, batch permissive, mini DCS | Planned |
| [05 Fun projects](05-fun-projects/README.md) | Builds with no plant purpose at all, starting with a clock that hates being asked the time | First one ready |
| [All sketches](90-All%20Sketches%20of%20this%20project/README.md) | Every program used in the lessons, in one folder | Growing |
| [Reference](reference/README.md) | Analogies, glossary, resistor colours, ISA tags | Ready |

## How each lesson works

Simulate first, then build. Every lesson has a process analogy, a wiring diagram, steps, a prediction to make before you switch on, and a note on where the idea shows up in a real plant.

Circuits are simulated in [Tinkered](https://tinkered.ai/) and then built on a breadboard. The lessons so far need no soldering. A few kit parts come with loose pins, and they are marked in the [kit list](00-start-here/kit-list.md). I will cover those later, once I have a soldering iron.

## Join in

Questions, corrections and photos of your own builds are welcome, especially from fellow beginners. See [CONTRIBUTING.md](CONTRIBUTING.md).

## Licence

[MIT](LICENSE)

> **For learning only.** Nothing here is suitable for controlling or protecting a real plant. See [SAFETY.md](SAFETY.md).
