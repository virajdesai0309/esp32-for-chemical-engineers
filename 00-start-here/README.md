# 00 Start here

Get your parts checked and your simulator ready before the first lesson.

## 1. Check your parts

The [kit list](kit-list.md) explains what each part does, what it resembles in a plant, and what to watch for.

For the basics you only need:

- ESP32 board and a USB cable that carries data (some cables only charge)
- Breadboard
- Jumper wires
- Resistors: 220 Ω and 10 kΩ
- LEDs
- Push button
- LDR (light sensor)

## 2. Identify your ESP32

Read the text printed on the metal can. Pin numbers differ between versions, so a diagram for one board can be wrong for another.

| Marking contains | You have |
|---|---|
| `ESP32-WROOM-32`, `32D` or `32E` | The original ESP32 |
| `ESP32-S3` | ESP32-S3 |
| `ESP32-C3` | ESP32-C3 |

The basics lessons use only the `3V3` and `GND` pins, so they work on any of these. The labels are printed next to the pins.

## 3. Set up the simulator

Create an account at [tinkered.ai](https://tinkered.ai/) and start an empty project. Build each circuit yourself instead of asking the AI to generate it, at least for the basics. Placing every wire by hand is how the breadboard starts to make sense.

A simulator is your commissioning dry run: mistakes cost nothing there.

## 4. First power-up

1. Leave the ESP32 unwired and in a clear space, not on metal or on its foil bag.
2. Plug in the USB cable. A small power light normally comes on.
3. Touch the board lightly after a minute. Slightly warm is normal. Too hot to touch is not: unplug it.

You don't need to install anything yet. The basics use the ESP32 only as a 3.3 V supply, like a utility header. Software setup comes in [module 02](../02-esp32-fundamentals/README.md).

## Worth buying

**A basic digital multimeter.** It is the pressure gauge of electronics, and it isn't in most starter kits. The simulator can stand in for a while, but fault finding on a real board is much harder without one.

---

Next: [01 Basics](../01-basics/README.md)
