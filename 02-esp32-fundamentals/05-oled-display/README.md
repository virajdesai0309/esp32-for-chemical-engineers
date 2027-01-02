# Lesson 5: Show a live value on an OLED display

**You will learn:** how to connect a display with two signal wires, add a library, and show a value that changes.

## Think of a local indicator

Until now you needed a computer to see what your ESP32 was doing. A plant operator standing at a tank doesn't have that, so the tank has a local indicator. This lesson gives your ESP32 one.

The display has 128 × 64 dots, and your code decides which dots light up. Sending that down one wire per dot would take over 8000 wires. Instead, it uses **I2C** (say "I-squared-C"), which needs only two.

![The ESP32 and its devices share two wires, and each device has an address](images/02-i2c-concept.svg)

**It works like a fieldbus, or Modbus on a shared cable.** Every device on the pair has its own address. The ESP32 calls an address, and only that device answers.

This lesson has three parts:

- **Part 1:** loop check. Does the display answer?
- **Part 2:** write text on it.
- **Part 3:** build a bag counter that shows the charged weight. Adds a push button and a breadboard.

## Parts for Parts 1 and 2

| | | |
|:---:|:---:|:---:|
| <img src="../../00-start-here/images/29-oled-display.jpg" width="240" alt="0.96 inch OLED display with four pins"> | <img src="../../00-start-here/images/20-esp32-expansion-board.jpg" width="240" alt="ESP32 on its expansion board"> | <img src="../../00-start-here/images/24-jumper-f-f.jpg" width="240" alt="Female-to-female jumper wires"> |
| **OLED display, 0.96 inch** × 1 | **ESP32 on its expansion board** × 1 | **Female-to-female jumper** × 4 |

You also need a USB data cable. The extra parts for Part 3 are listed there.

## Wiring for Parts 1 and 2

**Unplug USB first.** Take off the RGB module from [Lesson 4](../04-pwm-rgb-led/README.md) and reuse its four jumpers. If the push button is still wired, leave it. You will use it in Part 3.

![OLED display wired to D21, D22, a V pin and a G pin](images/01-wiring-diagram.svg)

| Step | From the expansion board | To the display |
|---|---|---|
| 1. Data | `D21` row, **`S`** pin | `SDA` |
| 2. Clock | `D22` row, **`S`** pin | `SCL` |
| 3. Supply | Any **`V`** pin | `VCC` |
| 4. Return | Any **`G`** pin | `GND` |

**Three checks before you plug in:**

- **Read the names printed on your display.** Some displays have `VCC` first and `GND` second. Swapping these two can destroy the display.
- **The yellow jumper on the expansion board is on `3V3`,** so that the `V` pins carry 3.3 V.
- **The metal pins don't touch each other.**

My build, unplugged:

![Four jumpers from the expansion board to the display, seen from above](images/20-wiring-top.jpg)

From the front you can read the names on the display, and see the yellow jumper on `3V3`:

![The display from the front, with GND, VCC, SCL and SDA printed above the screen](images/21-wiring-front.jpg)

The green tab is the pull tab of a clear film that protects the screen. You can leave it on or peel it off.

## Part 1: does the display answer?

On a plant you do a loop check before you trust an instrument. This sketch does the same. It calls every address and prints the ones that answer.

Open [I2CScan.ino](../../90-All%20Sketches%20of%20this%20project/I2CScan/I2CScan.ino).

```cpp
/*
  I2CScan: calls every I2C address and lists the devices that answer.
  Wiring: OLED SDA -> D21 (S pin), SCL -> D22 (S pin),
          VCC -> V pin (3.3 V), GND -> G pin
*/

#include <Wire.h>

const int SDA_PIN = 21;
const int SCL_PIN = 22;

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);
}

void loop() {
  int found = 0;
  Serial.println("Calling all addresses...");

  for (int address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {  // 0 means the device answered
      Serial.print("Device answered at 0x");
      if (address < 16) {
        Serial.print("0");
      }
      Serial.println(address, HEX);
      found = found + 1;
    }
  }

  if (found == 0) {
    Serial.println("Nothing answered. Check the wiring.");
  }
  delay(3000);
}
```

| New in this sketch | In plain words |
|---|---|
| `#include <Wire.h>` | Loads the code for I2C. It comes with the ESP32 package, so there is nothing to install. |
| `Wire.begin(SDA_PIN, SCL_PIN)` | Starts I2C on these two pins |
| `Wire.beginTransmission(address)` | Calls one address |
| `Wire.endTransmission() == 0` | "Did it answer?" |

### Do it

1. Connect the **ESP32's own** USB-C socket to the computer.
2. Upload the sketch and open the **Serial Monitor** at **115200 baud**.

**Predict:** will the screen light up?

<details>
<summary>What happens</summary>

**The screen stays black, and that's correct.** You have only asked if it's there. The red light shows that the board has power:

![ESP32 powered, with its red light on and the screen black](images/22-powered-screen-black.jpg)

The answer is in the Serial Monitor:

![Serial Monitor showing Device answered at 0x3C](images/11-i2c-scan.png)

`0x3C` is the address. The `0x` means the number is written in hexadecimal, which is common for addresses. In ordinary numbers it is 60.

It repeats every 3 seconds. You should get the same answer each time.

</details>

**Don't go on until something answers.** If nothing does, the fault is in the wiring, not in the later code. If yours answers at `0x3D`, use that in the next two sketches.

## Part 2: write on the screen

### Install the display library

A **library** is code someone else has written and shared, like a vendor's function block. You install it once.

1. In Arduino IDE, click the **Library Manager** icon on the left (the row of books).
2. Search for `Adafruit SSD1306`. SSD1306 is the name of the chip that drives the display.
3. Find **Adafruit SSD1306 by Adafruit** and click **Install**.
4. It asks to install other libraries that it needs. Choose **Install all**.

![Library Manager with Adafruit SSD1306 installed, listed below SSD1305](images/10-library-installed.png)

**Check the last digit.** The list also shows `SSD1305`, which is for a different chip. You want `SSD1306`.

### The sketch

Open [HelloOLED.ino](../../90-All%20Sketches%20of%20this%20project/HelloOLED/HelloOLED.ino).

```cpp
/*
  HelloOLED: writes text on the OLED display.
  Wiring: OLED SDA -> D21 (S pin), SCL -> D22 (S pin),
          VCC -> V pin (3.3 V), GND -> G pin
  Library: Adafruit SSD1306
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const int OLED_ADDRESS = 0x3C;  // from I2CScan

Adafruit_SSD1306 display(128, 64, &Wire);  // 128 dots wide, 64 high

void setup() {
  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);

  display.clearDisplay();               // start with an empty page
  display.setTextColor(SSD1306_WHITE);  // switch these dots on

  display.setTextSize(1);               // small text
  display.setCursor(0, 0);              // top left corner
  display.println("TI-101");

  display.setTextSize(3);               // large text
  display.setCursor(0, 24);             // 24 dots down
  display.println("Hello");

  display.display();                    // send the page to the screen
}

void loop() {
  // the screen holds its picture, so there is nothing to do here
}
```

| New in this sketch | In plain words |
|---|---|
| `Adafruit_SSD1306 display(...)` | Creates the display and names it `display` |
| `display.begin(...)` | Starts it at this address |
| `display.clearDisplay()` | Empties the page |
| `display.setTextSize(3)` | Letters three times the smallest size |
| `display.setCursor(0, 24)` | Where to write: dots from the left, dots from the top |
| `display.println("Hello")` | Writes on the page |
| `display.display()` | **Sends the page to the screen** |

**Nothing shows until `display.display()`.** You write on a page inside the ESP32 first, and then send the whole page. It's like editing a PLC program offline and then downloading it. Forgetting this line is the most common mistake.

### Do it

Upload the sketch. This is what the code should draw:

<img src="images/04-screen-hello.png" width="440" alt="Expected screen: TI-101 in small text and Hello in large text">

And this is mine:

![The real display showing TI-101 and Hello in blue](images/23-hello.jpg)

Mine is blue. Yours may be white, or yellow at the top and blue below. The colour is fixed by the display, not by the code, even though the code says `SSD1306_WHITE`.

## Part 3: a bag counter

An operator charges 25 kg bags into a reactor. Each press of the button means one more bag. The display shows the total, and a bar graph shows how far the batch has got.

### Extra parts for Part 3

| | | |
|:---:|:---:|:---:|
| <img src="../../00-start-here/images/31-push-buttons.jpg" width="240" alt="Push buttons with four legs"> | <img src="../../00-start-here/images/21-breadboard.jpg" width="240" alt="Full-size breadboard"> | <img src="../../00-start-here/images/23-jumper-m-f.jpg" width="240" alt="Male-to-female jumper wires"> |
| **4-leg push button** × 1 | **Breadboard** × 1 | **Male-to-female jumper** × 2 |

You also need 1 × [male-to-male jumper](../../00-start-here/images/22-jumper-m-m.jpg).

### Wiring for Part 3

**Unplug USB first. Don't move the four OLED wires.** You only add the button. It's the same as in Lesson 4, so if it's still wired, just check it.

![Push button added on D27, with the OLED display wired as before](images/03-part-3-wiring.svg)

| Step | From | To |
|---|---|---|
| 1. Signal | Expansion board, `D27` row, **`S`** pin | Hole `B30` |
| 2. Push button | Left legs in holes `D28` and `D30` | Right legs opposite, across the centre gap |
| 3. Button return | Hole `B28` | − rail |
| 4. Return | − rail | Expansion board `GND` pin |

My build:

![Push button on the breadboard and the display, both wired to the expansion board](images/24-part-3-bench.jpg)

My button is near the end of the breadboard, not at rows 28 and 30. That's fine, because each wire still shares a row with the correct button leg.

### The sketch

Open [BagCounter.ino](../../90-All%20Sketches%20of%20this%20project/BagCounter/BagCounter.ino).

```cpp
/*
  BagCounter: each button press adds one 25 kg bag to the batch total.
  Wiring: OLED SDA -> D21 (S pin), SCL -> D22 (S pin),
          VCC -> V pin (3.3 V), GND -> G pin
          button between D27 (S pin) and GND
  Library: Adafruit SSD1306
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const int OLED_ADDRESS = 0x3C;
const int BUTTON_PIN = 27;
const int BAG_KG = 25;      // weight of one bag
const int BATCH_KG = 200;   // target for the batch

Adafruit_SSD1306 display(128, 64, &Wire);

int totalKg = 0;
bool wasPressed = false;

// Draws the whole page again with the present total
void showTotal() {
  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(0, 0);
  if (totalKg >= BATCH_KG) {
    display.print("WQI-101 BATCH DONE");
  } else {
    display.print("WQI-101 CHARGING");
  }

  display.setTextSize(3);
  display.setCursor(0, 20);
  display.print(totalKg);
  display.print(" kg");

  // Bar graph: an outline, then a filled part that grows
  int barWidth = map(totalKg, 0, BATCH_KG, 0, 128);
  display.drawRect(0, 52, 128, 12, SSD1306_WHITE);
  display.fillRect(0, 52, barWidth, 12, SSD1306_WHITE);

  display.display();
}

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);
  display.setTextColor(SSD1306_WHITE);
  showTotal();
}

void loop() {
  bool pressed = (digitalRead(BUTTON_PIN) == LOW);

  if (pressed != wasPressed) {  // the button has changed
    delay(50);                  // wait for the contacts to settle
    pressed = (digitalRead(BUTTON_PIN) == LOW);

    if (pressed && !wasPressed) {    // a new press
      if (totalKg >= BATCH_KG) {
        totalKg = 0;                 // batch was done, so start again
      } else {
        totalKg = totalKg + BAG_KG;  // one more bag
      }
      showTotal();
    }
    wasPressed = pressed;
  }
}
```

The `loop()` is nearly the same as in Lesson 4. Only the action after each press is new.

| New in this sketch | In plain words |
|---|---|
| `totalKg = totalKg + BAG_KG` | Adds one bag to the running total |
| `totalKg >= BATCH_KG` | "Is the total at or above the target?" |
| `map(totalKg, 0, BATCH_KG, 0, 128)` | Scales 0 to 200 kg into 0 to 128 dots, like ranging an indicator |
| `display.drawRect(...)` | Draws an empty box: left, top, width, height |
| `display.fillRect(...)` | Draws a solid box |

`WQI-101` is an instrument tag: **W**eight, **Q** for total, **I**ndicator. See the [tag guide](../../reference/isa-tags.md).

### Do it

Upload the sketch and press the button on the breadboard. Let go between presses.

**Predict:** how many presses fill the batch, and what does the next press do?

<details>
<summary>What happens</summary>

The batch is 200 kg and a bag is 25 kg, so 8 presses fill it. The 9th press starts a new batch from 0. This is what the code should draw:

![Expected screens at the start, after 5 presses and after 8 presses](images/05-screen-counter.png)

Here it is on the bench:

![The total climbs from 0 to 200 kg in steps of 25, shows BATCH DONE, then returns to 0](images/25-bag-counter.gif)

</details>

## Now change it

1. **Change the recipe:** set `BAG_KG` to `20` and `BATCH_KG` to `500`. How many presses now?
2. **Break it on purpose:** put `//` in front of `display.display();` in `showTotal()` and upload. Press the button. The ESP32 is still counting, so why don't you see it?
3. **Count bags as well:** add the number of bags to the top line. Hint: it's `totalKg / BAG_KG`.

## If it doesn't work

| What you see | Likely cause |
|---|---|
| I2CScan: nothing answers | `SDA` and `SCL` are swapped, a wire is loose, or `VCC` and `GND` are on the wrong pins |
| I2CScan prints nothing at all | Wrong speed. Set 115200 baud. |
| `Adafruit_SSD1306.h: No such file or directory` | The library isn't installed, or you installed `SSD1305` by mistake. Go back to Part 2. |
| I2CScan finds it, but the screen stays black | The address in the sketch is different from the one you found, or `display.display()` is missing |
| Speckles, or the picture is shifted sideways | Your display may use a different chip, the SH1106, which needs another library |
| The display or ESP32 gets hot | **Unplug at once.** Check `VCC` and `GND`. |
| The button does nothing, in Part 3 | Check its wires: `D27` **`S`** pin, and the − rail to `GND` |

**Work from the wire up.** Load I2CScan again. If the display answers, the wiring is good and the fault is in the library or the code.

## Quick check

1. Why can a display with 8192 dots work on two signal wires?
2. You add a pressure sensor to the same two wires. What must be different about it?
3. Your code changes `totalKg` but the screen doesn't change. Which line would you look for?

<details>
<summary>Answers</summary>

1. The dots are sent one after another as a message, not all at once.
2. Its address. Two devices can't share one.
3. `display.display()`.

</details>

## Where the analogy breaks down

- **I2C is for short distances.** A fieldbus runs for hundreds of metres across a plant. I2C is meant for wires of a few centimetres, up to about half a metre.
- **The total is lost when the power goes.** A real totaliser remembers it. Unplug yours and it starts from 0.
- **A frozen display looks healthy.** If the program stops, the screen keeps showing the last value. Plant displays often have a blinking dot or a clock to prove that the value is live.

## Where you'd see this in a plant

- **Field transmitters:** the small display under the glass.
- **Batch and flow totalisers:** total so far against the target.
- **Weighing scales and bagging machines:** count, weight and target.

## Lab notes

- **The display answered at `0x3C` on every scan.**
- **The screen stayed black in Part 1, even with the power light on.** It lit up only when HelloOLED sent it a page.
- **All three sketches worked on my board.**
- **The counter didn't miss or double a press.** It went up in 25 kg steps to 200 kg, showed BATCH DONE, and the 9th press took it back to 0.

---

Previous: [Lesson 4: RGB LED](../04-pwm-rgb-led/README.md) · [Module index](../README.md)
