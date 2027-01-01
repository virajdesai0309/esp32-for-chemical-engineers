# Lesson 2: Read a push button

**You will learn:** how the ESP32 senses something, makes a decision and acts on it.

## Think of a PLC start button

On a plant, the start button isn't wired to the pump motor. It is wired to a PLC **input**. The PLC reads it, checks its logic, then switches an **output**.

| Step | PLC | This lesson |
|---|---|---|
| Sense | Read the digital input | `digitalRead` on `D27` |
| Decide | Run the logic | `if` ... `else` |
| Act | Switch the digital output | `digitalWrite` on `D26` |

In [Basics Lesson 5](../../01-basics/05-buttons-and-switches/README.md), the button carried the LED's current. Here it only sends a signal, and **the code decides what it means**. You can change what the button does without moving a wire.

## Parts

| | | |
|:---:|:---:|:---:|
| <img src="../../00-start-here/images/31-push-buttons.jpg" width="240" alt="Push buttons with four legs"> | <img src="../../01-basics/03-first-led/images/24-part-red-led.jpg" width="240" alt="Red LEDs"> | <img src="../../01-basics/03-first-led/images/25-part-resistor-220.jpg" width="240" alt="Strip of 220 ohm resistors"> |
| **4-leg push button** × 1 | **Red LED** × 1 | **220 Ω resistor** × 1 |
| <img src="../../01-basics/03-first-led/images/22-part-esp32-expansion-board.jpg" width="240" alt="ESP32 plugged into the expansion board"> | <img src="../../01-basics/03-first-led/images/26-part-jumper-m-f.jpg" width="240" alt="Male-to-female jumper wires"> | <img src="../../01-basics/03-first-led/images/27-part-jumper-m-m.jpg" width="240" alt="Male-to-male jumper wires"> |
| **ESP32 on its expansion board** × 1 | **Male-to-female jumper** × 3 | **Male-to-male jumper** × 2 |

You also need the breadboard and a USB data cable. The button needs no resistor of its own, because the ESP32 has one built in.

## Wiring

**Unplug USB first.** If your LED from [Lesson 1](../01-first-program/README.md) is still wired, leave it and add only steps 1 to 3.

![Button on D27 and LED on D26](images/01-wiring-diagram.svg)

| Step | From | To |
|---|---|---|
| 1. Signal | Expansion board, `D27` row, **`S`** pin | Hole `B30` |
| 2. Push button | Left legs in holes `D28` and `D30` | Right legs opposite, in column G |
| 3. Return | Hole `B28` | − rail |
| 4. Output | Expansion board, `D26` row, **`S`** pin | Hole `E3` |
| 5. Resistor | Hole `A3` | Hole `A20` |
| 6. LED | Long leg, hole `B20` | Short leg, hole `B21` |
| 7. Return | Hole `E21` | − rail |
| 8. Return | − rail | Expansion board `GND` pin |

**Two meanings of "D".** `D26` and `D27` are ESP32 pins. `D28` and `D30` are holes in column D of the breadboard.

**Keep the red wire and the button's wire on `S` pins.** A `V` pin joined to the button would short 3.3 V to GND when you press it.

![The finished wiring, before power](images/20-bench.jpg)

This is my build. It differs from the diagram in two small ways, and both are fine:

- The LED and wires are on the other half of the breadboard, in the same rows.
- The button's return wire is white instead of black. Colours are only a habit that helps you trace wires. The ESP32 can't tell the difference.

## Part 1: LED on while you hold the button

The file is [ButtonLED.ino](../../90-All%20Sketches%20of%20this%20project/ButtonLED/ButtonLED.ino).

```cpp
/*
  ButtonLED: the LED is on while you hold the button.
  Wiring: button between D27 (S pin) and GND
          D26 (S pin) -> 220 ohm resistor -> LED long leg, LED short leg -> GND
*/

const int BUTTON_PIN = 27;  // input
const int LED_PIN = 26;     // output

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);  // input, held HIGH inside the ESP32
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  if (digitalRead(BUTTON_PIN) == LOW) {  // LOW means pressed
    digitalWrite(LED_PIN, HIGH);         // LED on
  } else {
    digitalWrite(LED_PIN, LOW);          // LED off
  }
}
```

| New in this sketch | In plain words | Plant equivalent |
|---|---|---|
| `INPUT_PULLUP` | Makes the pin an input and holds it at 3.3 V | DI channel with its supply |
| `digitalRead(BUTTON_PIN)` | Reads the pin: `HIGH` or `LOW` | Reading the input |
| `==` | "Is it equal to?" | Comparison |
| `if` ... `else` | Do this if true, otherwise do that | Logic step |

**One `=` stores a value. Two `==` compare values.** Mixing them up is one of the most common mistakes in programming.

### Why does pressed read LOW?

Think of a dead leg kept under pressure by a small purge. That purge is the **pull-up**.

| Button | What happens | Pin reads |
|---|---|---|
| Released | The pull-up holds the pin at 3.3 V | `HIGH` |
| Pressed | The button vents the pin to GND | `LOW` |

Without a pull-up, a released button leaves the pin connected to nothing, and it reads randomly.

### Do it

1. Check the wiring against the table.
2. Connect the **ESP32's own** USB-C socket to the computer.
3. Open the sketch, check the board and port, and upload.

   ![Arduino IDE after uploading ButtonLED](images/10-upload-done.png)

**Predict:** is the LED on or off before you touch the button?

<details>
<summary>What happens</summary>

The LED is off. It lights while you hold the button and goes off when you let go.

![The LED follows the button](images/21-hold.gif)

It looks the same as Basics Lesson 5, but the button and LED are now separate circuits. The ESP32 is the only link.

</details>

## Part 2: press for on, press again for off

My kit has no latching switch. With code, a push button can behave like one. **Don't change any wiring.** Upload [ButtonToggle.ino](../../90-All%20Sketches%20of%20this%20project/ButtonToggle/ButtonToggle.ino):

```cpp
/*
  ButtonToggle: press once for on, press again for off.
  Wiring: same as ButtonLED.
*/

const int BUTTON_PIN = 27;
const int LED_PIN = 26;

bool ledOn = false;       // remembers whether the LED is on
bool wasPressed = false;  // remembers the button from the last pass

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  bool pressed = (digitalRead(BUTTON_PIN) == LOW);

  if (pressed != wasPressed) {  // the button has changed
    delay(50);                  // wait for the contacts to settle
    pressed = (digitalRead(BUTTON_PIN) == LOW);  // read it again

    if (pressed && !wasPressed) {  // a new press, not a release
      ledOn = !ledOn;              // swap on and off
      digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
      Serial.println(ledOn ? "LED on" : "LED off");
    }
    wasPressed = pressed;
  }
}
```

| New in this sketch | In plain words |
|---|---|
| `bool` | A value that is only `true` or `false` |
| `!` | "Not". `!ledOn` is the opposite of `ledOn`. |
| `!=` | "Is not equal to" |
| `&&` | "And". Both sides must be true. |
| `ledOn ? HIGH : LOW` | If `ledOn` is true use `HIGH`, otherwise use `LOW` |

**The sketch needs a memory.** It compares the button now with the button last time, so it acts once per press and not on every pass.

### Why wait 50 milliseconds?

Metal contacts **bounce**. For a few milliseconds, one press looks like several quick presses. A level switch on a splashing tank surface does the same, and you would add a short time delay to ignore it. In electronics this is called **debouncing**.

### Do it

1. Upload the sketch.
2. Open the **Serial Monitor** and set it to **115200 baud**.
3. Press the button several times, slowly.

**Predict:** what happens if you hold the button down for five seconds?

<details>
<summary>What happens</summary>

The LED changes once, when you first press. Holding does nothing more, and it stays as it is after you let go.

![One press turns the LED on and the next press turns it off](images/22-toggle.gif)

Each press also prints one line:

![Serial Monitor showing LED on and LED off in turn](images/11-serial-monitor.png)

</details>

## Now change it

1. **Remove the debounce:** change `delay(50)` to `delay(0)` and press many times. Does it ever miss or double a press? Some buttons bounce more than others, so yours may still behave.
2. **Reverse the logic:** go back to ButtonLED and swap `HIGH` and `LOW` in the two `digitalWrite` lines. Now the LED is on until you press.

## If it doesn't work

| What you see | Likely cause |
|---|---|
| LED on all the time, in Part 1 | The button is turned 90°, or the signal and return wires are in the same row |
| LED never lights | The button isn't pushed fully in, or its return wire isn't on the − rail. Check the LED by uploading BlinkLED. |
| LED flickers by itself | The signal wire is loose or on the wrong pin, or `INPUT_PULLUP` was typed as `INPUT` |
| Nothing in the Serial Monitor | Wrong speed. Set 115200 baud. |
| One press sometimes counts as two | More bounce than usual. Try `delay(80)`. |

**Split the problem in half.** Unplug, take the blue signal wire out of `B30` and put it in the − rail. Plug in again with ButtonLED loaded. If the LED lights, the code, pin and LED are good, so the fault is at the button.

## Quick check

1. Why does the button need no resistor here?
2. What would happen if the button were on `D34`?
3. A real stop button is usually wired normally closed (NC). Why?

<details>
<summary>Answers</summary>

1. `INPUT_PULLUP` switches on a resistor inside the ESP32.
2. It would read randomly. `D34` can be an input, but it has no built-in pull-up, so you would need to add a 10 kΩ resistor.
3. If a wire breaks, the signal is lost in the same way as pressing stop, so the plant fails safe.

</details>

## Where the analogy breaks down

A PLC input card usually runs on 24 V, filters out bounce and is isolated from the field. An ESP32 input takes 3.3 V at most and does none of that for you. And **never use this circuit for a real stop or safety function.** Those need proper safety-rated equipment.

## Where you'd see this in a plant

- **Alarm acknowledge button:** one press, one action.
- **Start and stop buttons:** the press is momentary, and the controller remembers the state.
- **Level, pressure and limit switches:** they are all on/off inputs read in the same way.

## Lab notes

- **I left the LED circuit from Lesson 1 in place** and added only the button and its two wires.
- **Both sketches worked without changing the code.** The wiring stayed the same and only the program changed, yet the button behaved differently.
- **The Serial Monitor showed "LED on" and "LED off" in turn,** with none doubled or missed in my screenshot.

---

Previous: [Lesson 1: blink an LED](../01-first-program/README.md) · [Module index](../README.md) · Next: [Lesson 4: RGB LED](../04-pwm-rgb-led/README.md)
