# Lesson 1: Your first program, blink an LED

**You will learn:** how to control something real from code.

## Think of the first output test on a PLC

When you commission a PLC, you force one output on and off and check that the right lamp responds. That one test proves the program, the output and the wiring together. Blinking an LED is the same test.

Until now, the ESP32 only supplied power. From here on, **it makes the decisions**.

## Before you start

- Finish the [setup page](../00-setup/README.md). The test program should have run.
- Look at the [pin guide](../../reference/esp32-pins.md). This lesson uses `D26` because it is free to use as an output and has no special job at start-up.

## Parts

The same parts as [your first LED](../../01-basics/03-first-led/README.md):

- ESP32 on its expansion board, and a USB data cable
- Breadboard
- 1 × red LED
- 1 × 220 Ω resistor (red, red, brown)
- 2 × male-to-female jumpers, 1 × male-to-male jumper

## Wiring

**Unplug USB first.**

![D26 wired through a resistor and LED to GND](images/01-wiring-diagram.svg)

| Step | From | To |
|---|---|---|
| 1. Output, red | Expansion board, `D26` row, **`S`** pin | `E3` |
| 2. Resistor | `A3` | `A20` |
| 3. LED | Long leg `B20` | Short leg `B21` |
| 4. Return jumper, black | `E21` | − rail |
| 5. Return, black | − rail | Expansion board `GND` pin |

**S, not V.** Each row has three pins. `V` is always on, like an unswitched supply. `S` is the signal pin, which your code controls.

![The finished wiring, before the program runs](images/20-bench-off.jpg)

In this photo I used the other half of the breadboard, with the same row numbers. Either half works, as long as the red wire and resistor share one row, the resistor and long leg share the next, and the short leg and return wire share the last.

## Code

The file is [BlinkLED.ino](../../90-All%20Sketches%20of%20this%20project/BlinkLED/BlinkLED.ino), in the All sketches folder.

```cpp
/*
  BlinkLED: turns an LED on and off, one second each.
  Wiring: D26 (S pin) -> 220 ohm resistor -> LED long leg, LED short leg -> GND
*/

const int LED_PIN = 26;  // the LED is connected to D26

void setup() {
  // Runs once at start-up
  pinMode(LED_PIN, OUTPUT);  // make D26 an output
}

void loop() {
  // Runs again and again
  digitalWrite(LED_PIN, HIGH);  // LED on
  delay(1000);                  // wait 1000 milliseconds (1 second)
  digitalWrite(LED_PIN, LOW);   // LED off
  delay(1000);                  // wait 1 second
}
```

| Line | In plain words | Plant equivalent |
|---|---|---|
| `const int LED_PIN = 26;` | Gives pin 26 a name | A tag in the I/O list |
| `pinMode(LED_PIN, OUTPUT);` | Makes the pin an output | Configuring the channel as DO |
| `digitalWrite(LED_PIN, HIGH);` | Pin goes to 3.3 V, LED on | Energise the output |
| `digitalWrite(LED_PIN, LOW);` | Pin goes to 0 V, LED off | De-energise the output |
| `delay(1000);` | Wait 1000 milliseconds | On-delay timer |

Every instruction ends with a semicolon `;`. Capital letters matter: `digitalwrite` won't work.

## Do it

1. Check the wiring against the table.
2. Connect the **ESP32's own** USB-C socket to the computer. Leave the expansion board's USB-C unplugged.
3. Open the sketch in Arduino IDE.
4. Check that the top box shows **ESP32 Dev Module** and your COM port.

**Predict:** how many times will the LED light up in 10 seconds?

5. Click the arrow to upload. Wait for **Done uploading**.

   ![Arduino IDE after a successful upload](images/10-upload-done.png)

<details>
<summary>What happens</summary>

The LED is on for 1 second and off for 1 second, so one full cycle takes 2 seconds. In 10 seconds it lights 5 times.

![The LED switching every second](images/21-blink-1000.gif)

The two small red lights that stay on are power lights, one on the ESP32 and one on the expansion board. Only the LED on the breadboard is controlled by your code.

</details>

## Now change it

Change one thing at a time, then upload again.

| Try this | First `delay` (on) | Second `delay` (off) | Result |
|---|---|---|---|
| **Faster** | `200` | `200` | <img src="images/22-blink-200.gif" width="250" alt="LED blinking quickly"> |
| **Heartbeat** | `100` | `1900` | <img src="images/23-blink-100-1900.gif" width="250" alt="LED giving a short flash every two seconds"> |

The first `delay` sets how long the LED stays on, and the second sets how long it stays off. The heartbeat looks like the "running" lamp on a control panel.

**Then prove it runs alone.** Unplug the computer and plug the same cable into a power bank. The blinking starts again by itself, because the program is stored in the ESP32:

![The LED blinking from a power bank, with no computer](images/24-blink-power-bank.gif)

## If it doesn't work

| What you see | Likely cause |
|---|---|
| LED on all the time, never blinks | The red wire is on `V`, not `S` |
| LED never lights | LED the wrong way round, wrong row, or the black wire isn't on `GND` |
| Upload stops at `Connecting...` | Hold the **BOOT** button until the upload starts |
| Red error text before the upload | A typing mistake. Look for a missing `;` or a wrong capital letter near the line it names. |
| No COM port | Go back to [Step 3 of the setup page](../00-setup/README.md#step-3-connect-the-esp32-and-find-its-port) |

To find out which half is at fault, unplug and move the red wire from `S` to `V`. Plug in again. If the LED now stays lit, the wiring is good and the problem is in the code or the upload.

## Quick check

1. Why does `pinMode` go in `setup()` and not in `loop()`?
2. What happens if you remove the second `delay(1000);`?
3. Could you move this LED to `D34`?

<details>
<summary>Answers</summary>

1. The pin only needs to be configured once, at start-up.
2. The LED looks as if it is always on. It still switches off, but it comes back on within microseconds.
3. No. `D34` is input only, so it can't drive anything.

</details>

## Where the analogy breaks down

A PLC keeps scanning while its timers run. `delay()` doesn't work that way: **the whole program stops and waits**. During that second the ESP32 wouldn't notice a button or an alarm. That is fine for a blinking LED, but not for control. A later lesson shows how to keep time without stopping.

## Where you'd see this in a plant

- **Heartbeat:** a controller switches a bit on and off so that another system knows it is alive. If the bit stops changing, an alarm is raised.
- **Flashing alarm lamps:** flashing for a new alarm, steady once it is acknowledged.

## Lab notes

- **The code worked as written.** I uploaded it unchanged first, then changed only the `delay` values.
- **I checked the timing from my videos.** The LED switched every 1 second, every 0.2 seconds, and then 0.1 seconds on with 1.9 seconds off, which matches the code.
- **It ran without the computer.** On a power bank, the last program uploaded started by itself.

---

Previous: [Setup](../00-setup/README.md) · [Module index](../README.md) · Next: [Lesson 2: read a push button](../02-reading-a-button/README.md)
