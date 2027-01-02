# Lesson 4: Dim and mix colours with an RGB LED

**You will learn:** how to set an output anywhere from 0 to 100%, not just on or off.

> **Lesson 3 is on hold** until I have a bare LDR. You don't need it for this lesson.

## Think of a control valve

Your outputs so far have been like a solenoid valve: fully open or fully shut. A control valve can sit at 30% or 75%. This lesson gives your ESP32 that kind of output.

But an ESP32 pin can only switch between 0 V and 3.3 V, so how does it give 30%? **It switches on and off very fast, and changes how long it stays on.** This is called **PWM**, or pulse width modulation.

![PWM at 25, 50, 75 and 100 percent](images/02-pwm-concept.svg)

You may have met this on a plant as **time-proportioned control**. An electric heater at 25% output is fully on for a quarter of each cycle. The vessel is too slow to notice the switching, so it sees the average. Your eye is the slow vessel here.

The percentage of time the pin is on is called the **duty cycle**.

This lesson has two parts:

- **Part 1:** ramp each colour up and down. Needs only the RGB module.
- **Part 2:** build a plant status lamp. Adds a push button and a breadboard.

## Parts for Part 1

| | | |
|:---:|:---:|:---:|
| <img src="../../00-start-here/images/27-rgb-led.jpg" width="240" alt="RGB LED module"> | <img src="../../00-start-here/images/20-esp32-expansion-board.jpg" width="240" alt="ESP32 on its expansion board"> | <img src="../../00-start-here/images/24-jumper-f-f.jpg" width="240" alt="Female-to-female jumper wires"> |
| **RGB LED module (HW-479)** × 1 | **ESP32 on its expansion board** × 1 | **Female-to-female jumper** × 4 |

You also need a USB data cable. The extra parts for Part 2 are listed there.

**Three LEDs in one.** The module holds a red, a green and a blue LED under one clear dome. Each has its own pin, and they share one return, marked `−`. The three tiny black parts marked `151` are 150 Ω resistors, so **you don't need to add any**.

## Wiring for Part 1

**Unplug USB first.** If your button and LED from [Lesson 2](../02-reading-a-button/README.md) are still wired, leave them. They don't affect Part 1, and you will use the button in Part 2.

![RGB module wired to D16, D17, D18 and GND](images/01-wiring-diagram.svg)

| Step | From the expansion board | To the module |
|---|---|---|
| 1. Red | `D16` row, **`S`** pin | `R` |
| 2. Green | `D17` row, **`S`** pin | `G` |
| 3. Blue | `D18` row, **`S`** pin | `B` |
| 4. Return | Any **`G`** pin | `−` |

- **Two meanings of "G".** On the expansion board, `G` means GND. On the module, `G` means green.
- **Columns swap sides.** On this side of the board the order is `G V S`. On the other side it is `S V G`.
- **Modules differ.** Go by the letters printed on yours, not by the order of the pins.

My build, before powering up:

![Four jumpers from the expansion board to the RGB module](images/20-part-1-bench.jpg)

My wire colours match the LED colours, and black is the return. It makes checking much quicker.

## Part 1: ramp each colour up and down

Open [RGBFade.ino](../../90-All%20Sketches%20of%20this%20project/RGBFade/RGBFade.ino).

```cpp
/*
  RGBFade: ramps red, then green, then blue, from 0 to 100% and back.
  Wiring: RGB module R -> D16, G -> D17, B -> D18 (S pins), - -> GND
*/

const int RED_PIN = 16;
const int GREEN_PIN = 17;
const int BLUE_PIN = 18;

// Sets one colour to a brightness from 0 to 100%
void setPercent(int pin, int percent) {
  int value = map(percent, 0, 100, 0, 255);  // scale 0-100% to 0-255
  analogWrite(pin, value);
}

// Ramps one colour up, then down
void ramp(int pin) {
  for (int percent = 0; percent <= 100; percent++) {
    setPercent(pin, percent);
    delay(15);
  }
  for (int percent = 100; percent >= 0; percent--) {
    setPercent(pin, percent);
    delay(15);
  }
}

void setup() {
  // analogWrite sets up the pins, so there is nothing to do here
}

void loop() {
  ramp(RED_PIN);
  ramp(GREEN_PIN);
  ramp(BLUE_PIN);
}
```

| New in this sketch | In plain words | Plant equivalent |
|---|---|---|
| `analogWrite(pin, value)` | Sets the duty cycle, from 0 (off) to 255 (fully on) | Analog output |
| `map(percent, 0, 100, 0, 255)` | Converts one range to another | Scaling 0 to 100% into 4 to 20 mA |
| `void ramp(int pin)` | A named block of steps you can reuse | Function block |
| `for (...)` | Repeats while counting | Ramp, one step at a time |
| `percent++` and `percent--` | Add one, take away one | |

**Reading the `for` line.** `for (int percent = 0; percent <= 100; percent++)` means: start at 0, carry on while it is 100 or less, and add 1 each time.

**Why 255?** The ESP32 stores this value in 8 bits, which gives 256 steps, from 0 to 255.

### Do it

1. Check the wiring against the table.
2. Connect the **ESP32's own** USB-C socket to the computer.
3. Open the sketch, check the board and port, and upload. It has worked when you see `Hash of data verified` and `Hard resetting via RTS pin...`:

![Upload finished in the Arduino IDE](images/10-upload-done.png)

**The LED is bright.** Don't stare straight into it. Putting white paper over it makes the colours easier to see.

**Predict:** in which order will the colours appear, and how long does one full round take?

<details>
<summary>What happens</summary>

Red, then green, then blue. Each one fades up and down. A ramp up has 101 steps of 15 milliseconds, about 1.5 seconds, so each colour takes about 3 seconds and a full round takes about 9.

</details>

![The module fades through red, green and blue](images/22-rgb-fade.gif)

## Part 2: a plant status lamp

Now mix the colours, and use a push button to move between plant states.

### Extra parts for Part 2

| | | |
|:---:|:---:|:---:|
| <img src="../../00-start-here/images/31-push-buttons.jpg" width="240" alt="Push buttons with four legs"> | <img src="../../01-basics/03-first-led/images/23-part-breadboard.jpg" width="240" alt="Full-size breadboard"> | <img src="../../01-basics/03-first-led/images/26-part-jumper-m-f.jpg" width="240" alt="Male-to-female jumper wires"> |
| **4-leg push button** × 1 | **Breadboard** × 1 | **Male-to-female jumper** × 2 |

You also need 1 × [male-to-male jumper](../../01-basics/03-first-led/images/27-part-jumper-m-m.jpg).

### Wiring for Part 2

**Unplug USB first. Don't move the four RGB wires.** You only add the button. If it is still wired from Lesson 2, it's ready to use, so just check it against this diagram.

![Push button added on D27, with the RGB module wired as in Part 1](images/03-part-2-wiring.svg)

| Step | From | To |
|---|---|---|
| 1. Signal | Expansion board, `D27` row, **`S`** pin | Hole `B30` |
| 2. Push button | Left legs in holes `D28` and `D30` | Right legs opposite, across the centre gap |
| 3. Button return | Hole `B28` | − rail |
| 4. Return | − rail | Expansion board `GND` pin |

**Press this button, not the two tiny ones on the ESP32.** `EN` restarts the program, and `BOOT` is only for uploading.

My build, before powering up:

![Push button on the breadboard and the RGB module, both wired to the expansion board](images/21-part-2-bench.jpg)

Two things differ from the diagram, and neither matters:

- **My button sits a few rows along.** What counts is that each wire shares a row with the correct button leg.
- **My button wires are red and white.** In the diagram they are purple and black. The colour of a wire changes nothing, only where it goes.

### The four states

Each press moves to the next state. Open [StatusLamp.ino](../../90-All%20Sketches%20of%20this%20project/StatusLamp/StatusLamp.ino).

| State | Red | Green | Blue | What you see |
|---|---|---|---|---|
| STOPPED | 0% | 0% | 10% | Dim blue |
| RUNNING | 0% | 60% | 0% | Green |
| WARNING | 100% | 25% | 0% | Amber |
| TRIP | 100% | 0% | 0% | Red |

**There is no amber LED.** You get amber by blending red with a little green, as you would blend two streams to hit a specification.

```cpp
/*
  StatusLamp: each button press moves to the next plant state.
  Wiring: RGB module R -> D16, G -> D17, B -> D18 (S pins), - -> GND
          button between D27 (S pin) and GND
*/

const int RED_PIN = 16;
const int GREEN_PIN = 17;
const int BLUE_PIN = 18;
const int BUTTON_PIN = 27;

int state = 0;            // 0 = stopped, 1 = running, 2 = warning, 3 = trip
bool wasPressed = false;

// Sets one colour to a brightness from 0 to 100%
void setPercent(int pin, int percent) {
  analogWrite(pin, map(percent, 0, 100, 0, 255));
}

// Mixes the three colours
void setColour(int red, int green, int blue) {
  setPercent(RED_PIN, red);
  setPercent(GREEN_PIN, green);
  setPercent(BLUE_PIN, blue);
}

// Shows the present state on the lamp and in the Serial Monitor
void showState() {
  if (state == 0) {
    setColour(0, 0, 10);    // dim blue
    Serial.println("STOPPED");
  } else if (state == 1) {
    setColour(0, 60, 0);    // green
    Serial.println("RUNNING");
  } else if (state == 2) {
    setColour(100, 25, 0);  // amber
    Serial.println("WARNING");
  } else {
    setColour(100, 0, 0);   // red
    Serial.println("TRIP");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  showState();
}

void loop() {
  bool pressed = (digitalRead(BUTTON_PIN) == LOW);

  if (pressed != wasPressed) {  // the button has changed
    delay(50);                  // wait for the contacts to settle
    pressed = (digitalRead(BUTTON_PIN) == LOW);

    if (pressed && !wasPressed) {  // a new press
      state = state + 1;           // next state
      if (state > 3) {
        state = 0;                 // after TRIP, back to STOPPED
      }
      showState();
    }
    wasPressed = pressed;
  }
}
```

| New in this sketch | In plain words |
|---|---|
| `int state = 0;` | A number that remembers which state the plant is in |
| `setColour(100, 25, 0)` | Runs the block once with these three values |
| `else if` | Otherwise, check this next |
| `state > 3` | "Is it greater than 3?" |

### Do it

1. Upload the sketch and open the **Serial Monitor** at **115200 baud**.
2. Press the push button on the breadboard several times. Let go between presses.

**Predict:** what comes after TRIP?

<details>
<summary>What happens</summary>

It goes back to STOPPED and starts again. The Serial Monitor prints each state as you reach it.

</details>

![Each press moves the lamp to the next state](images/23-status-lamp.gif)

![Serial Monitor listing the states in order](images/11-serial-monitor.png)

Here are the four states close up:

![Close-ups of STOPPED, RUNNING, WARNING and TRIP](images/24-four-states.jpg)

**Look at WARNING. Is that amber?** In my video it's closer to yellow-green. The code is doing what it was told, but the recipe needs tuning. That is your first job below.

## Now change it

1. **Tune the amber.** In the WARNING line, `setColour(100, 25, 0)`, the `25` is the green. Too much green gives yellow-green, and too little gives red. Try `15`, then `10`, then `5`, and keep the best one. Judge it by eye, because a phone camera shifts the colours.
2. **Mix white.** Try `setColour(100, 100, 100)`. Is it really white? Lower the strongest colour until it is.
3. **Look at 50%.** In RGBFade, does half the duty cycle look half as bright? To most people it looks brighter than that.

That last one has a plant equivalent: **50% open doesn't mean 50% flow** on every control valve. It depends on the valve's characteristic, and your eye has one too.

## If it doesn't work

| What you see | Likely cause |
|---|---|
| Nothing lights | The `−` wire isn't on a `G` pin |
| One colour is missing | That colour's wire is loose, or on the wrong row |
| One colour is always on | Its wire is on a `V` pin |
| Colours in the wrong order | Two wires are swapped. Match the letters. |
| Colours look upside down: bright when they should be dim | Your module shares + instead of −. Not the HW-479 used here. |
| The button does nothing, in Part 2 | Check its wires: `D27` **`S`** pin, and the − rail to GND |
| The lamp always goes back to dim blue, in Part 2 | You are pressing `EN` on the ESP32, which restarts the program |

**Test one colour at a time.** Unplug, then move that colour's wire from `S` to `V` and plug in again. If it lights, the module and wire are good, so check the pin or the code.

## Quick check

1. What duty cycle does `analogWrite(RED_PIN, 127)` give?
2. Could you use `D34` for one of the colours?
3. Why doesn't the LED seem to flicker?

<details>
<summary>Answers</summary>

1. About 50%, because 127 is half of 255.
2. No. `D34` is input only.
3. It switches 1000 times a second, much faster than your eye can follow.

</details>

## Where the analogy breaks down

A real analog output sends a steady 4 to 20 mA. PWM is still only on or off, and **only the average is 50%**. That works for slow things such as eyes, heaters and motors. A fast device would see every pulse. So PWM can't drive a control valve positioner directly.

## Where you'd see this in a plant

- **Electric heaters:** solid-state relays switched by time-proportioned control.
- **Variable speed drives:** they build a motor's supply from fast pulses.
- **Stack lights:** red, amber and green towers that show a machine's state.

## Lab notes

- **I left the four RGB wires alone for Part 2** and only added the button.
- **One full round took 9.1 seconds in my video.** The sum from the code says about 9.
- **The states always came in the same order:** STOPPED, RUNNING, WARNING, TRIP, then STOPPED again. None were skipped or doubled.
- **At 25% green, WARNING looked yellow-green on camera, not amber.** The green LED is strong, so a little goes a long way.

---

Previous: [Lesson 2: read a push button](../02-reading-a-button/README.md) · [Module index](../README.md) · Next: [Lesson 5: OLED display](../05-oled-display/README.md)
