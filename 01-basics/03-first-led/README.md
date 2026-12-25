# Lesson 3: First LED

**You will learn:** what a diode does, why an LED needs a resistor, and how to size one.

## Think of a non-return valve

A **diode** is an NRV for current. It lets current through one way and blocks it the other way.

Like a spring-loaded NRV, it needs a minimum forward pressure before it opens. That is the **forward voltage**, V<sub>F</sub>. An **LED** is a diode that gives off light when current passes.

| Part | Typical forward voltage |
|---|---|
| Ordinary silicon diode | about 0.7 V |
| Red or yellow LED | about 2 V |
| Blue LED | about 3 V |
| Green LED | 2 to 3 V, depending on type |

Once an LED opens it offers very little resistance. A small rise in voltage causes a large rise in current, and the LED burns out. So we put a resistor in series, the way you'd fit a restriction orifice to cap the flow in a line.

## Size the resistor

The supply gives 3.3 V. The LED takes about 2.0 V. The resistor must drop the rest.

```
Voltage left for the resistor = 3.3 − 2.0 = 1.3 V
Current with 220 Ω            = 1.3 / 220 = 0.0059 A ≈ 6 mA
```

6 mA is bright enough to see clearly, and well below the 20 mA that common 5 mm LEDs are usually rated for.

## Parts

Take these out of the kit:

| | | |
|:---:|:---:|:---:|
| <img src="images/22-part-esp32-expansion-board.jpg" width="240" alt="ESP32 plugged into the expansion board"> | <img src="images/23-part-breadboard.jpg" width="240" alt="Full-size breadboard"> | <img src="images/24-part-red-led.jpg" width="240" alt="Red LEDs"> |
| **ESP32 on its expansion board** × 1 | **Breadboard** × 1 | **Red LED** × 1 |
| <img src="images/25-part-resistor-220.jpg" width="240" alt="Strip of 220 ohm resistors"> | <img src="images/26-part-jumper-m-f.jpg" width="240" alt="Male-to-female jumper wires"> | <img src="images/27-part-jumper-m-m.jpg" width="240" alt="Male-to-male jumper wires"> |
| **220 Ω resistor** × 1 | **Male-to-female jumper** × 2 | **Male-to-male jumper** × 2 |

You also need a USB cable, used only for power, and a computer or power bank to plug it into.

- **Resistor bands:** red-red-brown (4-band) or red-red-black-black-brown (5-band). `220E` written on the strip also means 220 Ω. More in [resistor colours](../../reference/resistor-colours.md).
- **No expansion board?** Use the ESP32's own `3V3` and `GND` pins. The circuit is the same.

## Wiring in the simulator

![LED and resistor on a breadboard](images/01-wiring-diagram.svg)

| From | To |
|---|---|
| ESP32 `3V3` | + rail |
| ESP32 `GND` | − rail |
| + rail | `j5` |
| Resistor | `h5` and `h10` |
| LED long leg (+, anode) | `g10` |
| LED short leg (−, cathode) | `g12` |
| `j12` | − rail |

The long leg is the inlet of the NRV. The flat edge on the LED's rim marks the outlet side.

## Wiring on the bench

This is the same circuit with the expansion board as the 3.3 V supply. The hole numbers are different, but the path is the same.

![Expansion board, resistor and LED wired on a breadboard, with a resistor colour guide](images/first-light-wiring.svg)

| Step | From | To |
|---|---|---|
| 1. Supply, red | Expansion board, `D13` row, `V` pin | + rail |
| 2. Feed jumper, red | + rail | `E3` |
| 3. Resistor | `A3` | `A20` |
| 4. LED | Long leg `B20` | Short leg `B21` |
| 5. Return jumper, black | `E21` | − rail |
| 6. Return, black | − rail | Expansion board `GND` pin |

- **Yellow cap:** leave it on `3V3` and `V`. It sets the voltage of all the `V` pins.
- **Rails:** the diagram uses the left pair and the photos use the right pair. Either works, as long as all four rail connections are on the same pair and the same half of the board.
- **Row numbers:** read the ones printed next to column A. On the board in the photos, the other side counts from the opposite end.

![The finished wiring, before power](images/21-bench-wiring.jpg)

## Do it

1. Build the circuit in the simulator and run it. The LED should light.
2. Unplug USB. Push the ESP32 into the expansion board with `EN` and `D23` lined up with their labels. Check from both sides that **all 30 legs are inside the sockets**.
3. Build the bench circuit from the table above.
4. Trace the path with your finger: V pin → + rail → resistor → LED → − rail → GND.
5. Plug the cable into the **expansion board's** USB-C port, not the ESP32's. Use one supply at a time.

The LED should glow steadily. It won't blink, because no program is controlling it yet.

![The LED lit, running from a power bank](images/20-bench.jpg)

<!-- When ready, remove these comment markers:
![First LED in Tinkered](images/10-simulation.png)
-->

## If the LED stays dark

Unplug before you touch any wire, then check in this order:

1. Is the ESP32 fully seated? Is its small power light on when USB is plugged in?
2. Is the LED the right way round? Long leg towards the supply.
3. Is it the right resistor? Red-red-**red** is 2.2 kΩ and red-red-**yellow** is 220 kΩ.
4. Are the rails split? A gap in the printed line halfway down is the clue.
5. On a power bank, does it light and then go out? Some power banks switch off when the load is this small. Use a computer or phone charger.

[Lesson 7](../07-fault-finding/README.md) covers fault finding in full.

## Experiments

Unplug before each change, and predict the result first.

| Change | Prediction | What happens |
|---|---|---|
| Turn the LED round | | It stays dark. The NRV is installed backwards. At 3.3 V this does no harm. |
| Swap 220 Ω for 1 kΩ | | Dimmer, about 1.3 mA |
| Swap 220 Ω for 10 kΩ | | Very dim, about 0.13 mA |
| Move the resistor to the other side of the LED | | No change. In a series loop the order doesn't matter. |
| Try a blue LED with 220 Ω | | Usually dimmer, because its forward voltage uses up most of the 3.3 V |

Don't try it without the resistor.

## Quick check

1. A red LED takes 2 V from a 5 V supply. What current flows with 220 Ω?
2. Why does moving the resistor to the other side of the LED make no difference?

<details>
<summary>Answers</summary>

1. (5 − 2) / 220 = 13.6 mA.
2. The same current passes through every part of a single loop, so the restriction limits it wherever it sits.

</details>

## Where the analogy breaks down

An NRV's flow is still limited by the piping around it. An LED has almost no built-in limit, which is why the resistor is not optional.

## Where you'd see this in a plant

Panel status lamps are LEDs with built-in current limiting. Diodes also sit across solenoid valve coils to absorb the voltage spike when the coil switches off. It is a surge problem, much like water hammer.

## Lab notes

- **My first attempt stayed dark.** I turned the LED round, checked the resistor bands and went over every wire. All of it was correct.
- **The clue:** the LED lit from the board's `5V` pin but not from `3V3`. So the LED, resistor and breadboard were fine, and the fault was in the supply.
- **The cause:** on my expansion board, the 3.3 V pins are dead unless the ESP32 is plugged in. When I plugged it in, some of its legs missed the sockets, so it still had no power. Once it was fully seated, the LED lit from `3V3`.
- **What I learned:** check the supply before you suspect the equipment. It is like stripping down a pump when the upstream valve was never open.
- It also ran from a power bank.

---

Previous: [The breadboard](../02-breadboard/README.md) · [Module index](../README.md) · Next: [Series and parallel](../04-series-and-parallel/README.md)
