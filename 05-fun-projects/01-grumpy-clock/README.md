# The Grumpy Clock: blinking eyes that hate being asked the time

**You will make:** a pair of cute eyes that blink and look around. Press the button and they get annoyed, grumble, and tell you the time.

![The eyes blink, get angry when the button is pressed, and show the time](images/03-grumpy-clock.gif)

This animation is drawn from the code. It is not a photo of the real display.

## Think of an operator on night shift

Calm until somebody interrupts. The sketch has three states, and it moves between them like a batch sequence:

| State | What you see | What ends it |
|---|---|---|
| **Calm** | Eyes blink and look around | You press the button |
| **Grumbling** | Angry eyes shake, "UGH! WHAT" | 1.2 seconds pass |
| **Telling the time** | Angry eyes and the time | 5 more seconds pass, then it is calm again |

Press again while it's annoyed, and the grumbling starts over.

## Parts

The same parts as the bag counter in [Lesson 5, Part 3](../../02-esp32-fundamentals/05-oled-display/README.md#part-3-a-bag-counter):

| | | |
|:---:|:---:|:---:|
| <img src="../../00-start-here/images/29-oled-display.jpg" width="240" alt="0.96 inch OLED display with four pins"> | <img src="../../00-start-here/images/20-esp32-expansion-board.jpg" width="240" alt="ESP32 on its expansion board"> | <img src="../../00-start-here/images/31-push-buttons.jpg" width="240" alt="Push buttons with four legs"> |
| **OLED display, 0.96 inch** × 1 | **ESP32 on its expansion board** × 1 | **4-leg push button** × 1 |

You also need a breadboard, 4 female-to-female jumpers, 2 male-to-female jumpers, 1 male-to-male jumper and a USB data cable.

## Wiring

**If your bag counter is still wired, change nothing.** Otherwise, unplug USB first.

![OLED display on D21 and D22, and a push button on D27](images/01-wiring-diagram.svg)

| From the expansion board | To |
|---|---|
| `D21` row, **`S`** pin | OLED `SDA` |
| `D22` row, **`S`** pin | OLED `SCL` |
| Any **`V`** pin | OLED `VCC` |
| Any **`G`** pin | OLED `GND` |
| `D27` row, **`S`** pin | Hole `B30` |
| `GND` pin | − rail, then − rail to hole `B28` |

The button's left legs go in holes `D28` and `D30`, and its right legs opposite, across the centre gap.

**Two checks before you plug in:** the yellow jumper is on `3V3`, and `VCC` and `GND` match the names printed on your display.

## Code

Open [GrumpyClock.ino](../../90-All%20Sketches%20of%20this%20project/GrumpyClock/GrumpyClock.ino). It needs the **Adafruit SSD1306** library, which you installed in [Lesson 5](../../02-esp32-fundamentals/05-oled-display/README.md#install-the-display-library).

### Give it the time

The ESP32 has no battery-backed clock, so it forgets the time when the power goes. Over Wi-Fi, it can ask a time server on the internet.

1. In Arduino IDE, click the **⋯** button at the right of the tabs and choose **New Tab**.
2. Name it `secrets.h`.
3. Paste this in, with your own details:

```cpp
const char* WIFI_NAME = "your Wi-Fi name";
const char* WIFI_PASSWORD = "your password";
```

Git ignores `secrets.h`, so your password stays on your computer. **Don't type it in the main sketch.**

- **Use a 2.4 GHz network.** This ESP32 can't see 5 GHz. A phone hotspot works too, if it is set to 2.4 GHz.
- **Not in India?** Change `UTC_OFFSET_SECONDS`. It's your hours ahead of UTC × 3600, and negative if you are behind.
- **No Wi-Fi?** Skip `secrets.h`. The clock then counts from the moment the sketch was compiled, and shows `APPROX (NO WI-FI)`. Each restart takes it back to that moment.

### The lines that matter

| In the sketch | In plain words |
|---|---|
| `millis()` | Milliseconds since power-up. Every blink and mood is timed with it. |
| `now - annoyedAt >= ANNOYED_MS` | "Has it been annoyed for long enough?" An on-delay timer. |
| `random(2000, 5000)` | Picks a number, so that the blinks aren't regular |
| `configTime(...)` | Asks a time server for the time |
| `fillRoundRect(...)` | Draws the white of an eye |
| `fillTriangle(...)` | Draws the angry eyelid, in black over the white |

**There is no `delay()` in this sketch.** During a `delay()` the ESP32 does nothing else, so it would miss a press in the middle of a blink. Instead, `loop()` runs all the time and checks the clock on each pass, like a PLC scan.

## Do it

Upload the sketch and let it blink for a while. Then press the button.

**Predict:** what happens if you keep the button held down?

<details>
<summary>What happens</summary>

It gets annoyed once, and calms down while you are still holding. The code reacts to the *change* from released to pressed, not to the button being down.

![Four calm frames above, and the angry and time screens below](images/02-screens.png)

</details>

## Now change it

1. **Make it patient:** set `GRUMBLE_MS` to `300`.
2. **Write your own insult:** change `UGH! WHAT`. Nine letters stay centred.
3. **Make it sleepy:** change `BLINK_MS` from `240` to `900`.

## If it doesn't work

| What you see | Likely cause |
|---|---|
| Black screen | Load [I2CScan](../../90-All%20Sketches%20of%20this%20project/I2CScan/I2CScan.ino). If the display answers at another address, change `OLED_ADDRESS`. |
| Eyes work, button doesn't | Check the `D27` **`S`** pin, and the − rail to `GND` |
| `APPROX (NO WI-FI)` stays | Wrong name or password, a 5 GHz network, or a network with a login page |
| Time is wrong by whole or half hours | `UTC_OFFSET_SECONDS` is for another time zone |

## Where the analogy breaks down

An operator stays annoyed. This one forgives you in about six seconds.

## Where you'd see this in a plant

The eyes, never. The rest, everywhere:

- **Clock synchronisation:** a plant's control systems take their time from one master, so that alarm logs from different systems line up.
- **Bad-quality flags:** `APPROX (NO WI-FI)` tells you not to trust the value fully, as a DCS does with a doubtful signal.

## Lab notes

- **The sketch compiles** for ESP32 Dev Module, with esp32 package 4.0.0 and Adafruit SSD1306 2.5.18.
- **Bench photo and notes:** to be added.

---

[Fun projects](../README.md) · [Repo home](../../README.md)
