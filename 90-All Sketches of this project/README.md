# All sketches

Every program (sketch) used in this repo, in one place. Each lesson links to its own sketch here.

| Sketch | What it does | Used in |
|---|---|---|
| [SetupTest](SetupTest/SetupTest.ino) | Sends messages to the Serial Monitor to prove that the setup works. No wiring needed. | [Setup](../02-esp32-fundamentals/00-setup/README.md) |
| [BlinkLED](BlinkLED/BlinkLED.ino) | Switches an LED on `D26` on and off, one second each | [Lesson 1: first program](../02-esp32-fundamentals/01-first-program/README.md) |
| [ButtonLED](ButtonLED/ButtonLED.ino) | Lights the LED while you hold the button on `D27` | [Lesson 2: read a push button](../02-esp32-fundamentals/02-reading-a-button/README.md) |
| [ButtonToggle](ButtonToggle/ButtonToggle.ino) | Press once for on, press again for off | [Lesson 2: read a push button](../02-esp32-fundamentals/02-reading-a-button/README.md) |
| [RGBFade](RGBFade/RGBFade.ino) | Ramps red, green and blue from 0 to 100% and back | [Lesson 4: RGB LED](../02-esp32-fundamentals/04-pwm-rgb-led/README.md) |
| [StatusLamp](StatusLamp/StatusLamp.ino) | Steps through stopped, running, warning and trip colours with the button | [Lesson 4: RGB LED](../02-esp32-fundamentals/04-pwm-rgb-led/README.md) |
| [I2CScan](I2CScan/I2CScan.ino) | Finds the address of any I2C device that is connected | [Lesson 5: OLED display](../02-esp32-fundamentals/05-oled-display/README.md) |
| [HelloOLED](HelloOLED/HelloOLED.ino) | Writes text on the OLED display. Needs the Adafruit SSD1306 library. | [Lesson 5: OLED display](../02-esp32-fundamentals/05-oled-display/README.md) |
| [BagCounter](BagCounter/BagCounter.ino) | Counts 25 kg bags with the button, and shows the total and a bar graph. Needs the Adafruit SSD1306 library. | [Lesson 5: OLED display](../02-esp32-fundamentals/05-oled-display/README.md) |
| [GrumpyClock](GrumpyClock/GrumpyClock.ino) | Blinking eyes that get annoyed and show the time when you press the button. Needs the Adafruit SSD1306 library. | [Fun project 1: the Grumpy Clock](../05-fun-projects/01-grumpy-clock/README.md) |

## To open one

Download or clone the repo, go into the sketch's folder and double-click the `.ino` file. It opens in Arduino IDE.

## To add one

Arduino needs each sketch in a folder with the **same name** as the file:

```
SetupTest/
  SetupTest.ino
```

1. In Arduino IDE, choose **File > Save As** and go to this folder.
2. Type the name only, such as `BlinkLED`. Don't type `.ino`, because the IDE adds it.
3. Use no spaces in the name.
4. Add a row to the table above.

**Libraries are not stored in this repo.** If a sketch needs one, its row says so, and its lesson shows how to install it. If your Arduino IDE creates a `libraries` folder here, leave it. Git ignores it.

**Before sharing a sketch,** take out Wi-Fi names, passwords and keys.

---

[Back to the main page](../README.md)
