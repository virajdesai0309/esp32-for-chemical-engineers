# Setup: get your computer talking to the ESP32

**You will learn:** how to install the software, connect the ESP32 and upload your first test program.

> I followed these steps on a Windows laptop in December 2026, and the screenshots are from that run. Later versions may look slightly different.

No coding or electronics experience is needed. Do this once, and every later lesson uses the same setup.

## Think of downloading logic to a PLC

![How code travels from the computer to the ESP32](images/01-upload-path.svg)

You write the logic on an engineering workstation, connect a cable, and download it. The PLC then runs on its own, even with the laptop gone. The ESP32 works the same way.

| Word you'll see | What it means | Plant equivalent |
|---|---|---|
| **IDE** | The program you write and send code with | PLC programming software |
| **Sketch** | One Arduino program | The control logic |
| **Board package** | Teaches the IDE about the ESP32 | Hardware support file for a PLC model |
| **Driver** | Lets Windows talk to the USB chip on the ESP32 board | Driver for a communication card |
| **COM port** | The name Windows gives the connection, such as `COM5` | The channel you select to go online |
| **Verify** | Checks the code for mistakes, without sending it | Compiling the logic |
| **Upload** | Sends the program to the ESP32 | Download to PLC |
| **Serial Monitor** | A window showing messages from the ESP32 | Online diagnostics |

## Arduino IDE or VS Code?

**These lessons use Arduino IDE.** It is made for this job, and most beginner ESP32 guides use it, so help is easy to find.

VS Code can also upload to an ESP32, but it needs extra software first. Microsoft has [retired its own Arduino extension](https://github.com/microsoft/vscode-arduino). If you already know VS Code, see [the note at the end](#already-use-vs-code). Get this page working first.

## What you need

- A Windows computer and an internet connection. The ESP32 download is large.
- The ESP32. It can stay plugged into its expansion board.
- A USB cable that carries **data**. Some cables only charge, and they look the same.

**Using a work laptop?** Installing software and drivers may need your IT department's approval. Check first, or use a personal computer.

**Before you start:** take out any jumper wires between the expansion board and the breadboard. This page needs no wiring.

## Step 1: Install Arduino IDE

1. Go to [arduino.cc/en/software](https://www.arduino.cc/en/software).
2. Download **Arduino IDE** for Windows. If the site asks for a donation, you can choose to just download.
3. Run the file and accept the default options.
4. Open Arduino IDE. The first time, it downloads some extra packages. Let it finish.

![Arduino IDE download page with the Windows option selected](images/10-ide-download.png)

**You may see a "Would you like to install this device software?" popup.** This is normal. The IDE includes USB drivers for several makes of board. If the publisher is **Adafruit Industries** or **Arduino**, you can click **Install**. Leave the "Always trust" box empty. Your ESP32 doesn't use these drivers, so **Don't Install** is fine too. If you don't recognise the name, don't install it.

![Windows asking whether to install the Adafruit driver](images/11-driver-popup.png)

![Arduino IDE the first time it opens](images/12-ide-first-open.png)

**Ready when:** you see a window with `void setup()` and `void loop()` in it.

## Step 2: Add ESP32 support

Arduino IDE doesn't support the ESP32 until you add Espressif's board package. Espressif makes the ESP32.

1. Open **File > Preferences**.
2. Find **Additional boards manager URLs** and paste this in:

   ```
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```

3. Click **OK**.
4. Open **Tools > Board > Boards Manager**.
5. Search for `esp32`.
6. Find **esp32 by Espressif Systems** and click **Install**. Don't pick "Arduino ESP32 Boards", which is for Arduino's own boards.
7. Wait. It can take several minutes.

![Preferences window with the ESP32 address pasted in](images/13-preferences-url.png)

![Boards Manager with esp32 by Espressif Systems highlighted](images/14-boards-manager.png)

When it finishes, the package is marked as installed:

![Boards Manager showing the ESP32 package as installed](images/15-package-installed.png)

**Ready when:** Boards Manager shows the package as installed.

## Step 3: Connect the ESP32 and find its port

There are two USB-C sockets. **Use the one on the ESP32 board itself.** Leave the one on the expansion board unplugged: it is for power only, and you should use one supply at a time.

1. Right-click the Windows **Start** button and open **Device Manager**.
2. Look for **Ports (COM & LPT)**. It may not be there yet.
3. Plug the ESP32 into the computer.
4. Watch what changes, then use this table.

| What you see | What to do |
|---|---|
| A new entry with a COM number, such as `COM5` | Write the number down and go to Step 5 |
| A new entry with a yellow warning sign, often under **Other devices** | Windows has no driver for it yet. **Wait a minute or two**, because Windows may install one by itself. If the warning stays, go to Step 4. |
| Nothing changes | Try another cable first, then another USB socket on the computer |

This is what I saw at first, with no driver:

![Device Manager showing USB Serial with a warning sign](images/16-driver-needed.png)

About a minute later, Windows had installed the driver by itself and the port appeared:

![Device Manager showing USB-SERIAL CH340 on COM5](images/17-com-port.png)

**Ready when:** unplugging the ESP32 makes the COM port disappear, and plugging it in brings it back.

## Step 4: Install a driver, only if you need one

Skip this step if you already have a COM port. I didn't need it.

The ESP32 board has a small USB chip that acts as a translator. Two families are common, and each has its own driver.

| Name in Device Manager, or printed on the chip | Driver, from the chip maker |
|---|---|
| `CP210x` or `CP2102` | [Silicon Labs CP210x driver](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers) |
| `CH340`, `CH341` or `USB2.0-Serial` | [WCH CH341SER driver](https://www.wch-ic.com/downloads/CH341SER_ZIP.html) |

1. Work out which chip you have. If the name doesn't help, read the small chip near the USB socket. A phone camera zoomed in works well.
2. Download the driver from the link above, not from a "driver download" site.
3. Unzip the file.
4. If it contains a setup program, run it. If it only contains a file ending in `.inf`, right-click that file and choose **Install**.
5. Unplug the ESP32, plug it in again, and repeat Step 3.

**Ready when:** a COM port appears.

## Step 5: Select the board and port

1. Open **Tools > Board > esp32** and choose **ESP32 Dev Module**.
2. Open **Tools > Port** and choose your COM number from Step 3.

![Tools menu with ESP32 Dev Module selected](images/18-select-board.png)

![Tools menu with COM5 selected](images/19-select-port.png)

**Ready when:** the box at the top shows **ESP32 Dev Module**, and clicking it shows your COM number.

![Board and port both selected](images/20-board-port-ready.png)

## Step 6: Get to know the screen

| Part | What it does |
|---|---|
| Tick button, top left | **Verify:** checks the code |
| Arrow button, beside it | **Upload:** checks the code, then sends it |
| Large area in the middle | Your code |
| Panel at the bottom | Progress and error messages |
| Magnifying glass, top right | Opens the **Serial Monitor** |

Every sketch has two parts:

| Part | When it runs | Plant equivalent |
|---|---|---|
| `setup()` | Once, each time the ESP32 starts | Start-up sequence |
| `loop()` | Again and again until the power goes off | PLC scan cycle |

Anything after `//` is a note for people. The ESP32 ignores it.

![The IDE window, with an arrow pointing to the Serial Monitor button](images/21-ide-screen.png)

## Step 7: Upload a test program

This sketch lights nothing. It only proves that the whole chain works: computer, cable, driver and ESP32.

1. Open **File > New Sketch** and delete everything in it.
2. Paste in this code. It is also saved in [SetupTest.ino](../../90-All%20Sketches%20of%20this%20project/SetupTest/SetupTest.ino).

```cpp
/*
  SetupTest: proves that the computer, USB cable, driver and ESP32 all work.
  No wiring is needed. Open the Serial Monitor at 115200 baud to see the messages.
*/

void setup() {
  // Runs once, each time the ESP32 starts: like a start-up sequence
  Serial.begin(115200);  // open the message line at 115200 baud
  delay(1000);           // give the Serial Monitor time to connect

  Serial.println();
  Serial.println("Hello from the ESP32");
  Serial.print("Chip model: ");
  Serial.println(ESP.getChipModel());
}

void loop() {
  // Runs again and again: like a PLC scan cycle
  Serial.print("Running for ");
  Serial.print(millis() / 1000);  // millis() = milliseconds since start-up
  Serial.println(" s");
  delay(2000);  // wait 2 seconds
}
```

3. Click the **tick** to verify. The first time is slow, often a few minutes. When it works, the bottom panel shows how much space the sketch uses:

   ![Bottom panel after a successful verify](images/22-verify-done.png)

4. Click the **arrow** to upload.
5. If the bottom panel stays on `Connecting...`, hold the **BOOT** button on the ESP32 until the upload starts, then let go.

![Bottom panel after a successful upload](images/23-upload-done.png)

**Ready when:** you see `100.0%` and then `Hard resetting via RTS pin...`. That last line sounds alarming, but it only means the ESP32 is restarting with your new program.

## Step 8: Read the reply

1. Open the **Serial Monitor** with the magnifying glass.
2. Set the speed to **115200 baud**. Both ends must use the same speed, or you'll see random characters.
3. Press the **EN** button on the ESP32 to restart it. On some boards it is marked **RST**.

You should see something like this:

```
Hello from the ESP32
Chip model: ESP32-D0WD-V3
Running for 1 s
Running for 3 s
```

**Write down your chip model.** If it starts with `ESP32-D0` you have the original ESP32, which these lessons use. If it says `ESP32-S3` or `ESP32-C3`, some pin numbers will be different.

The lines before "Hello", such as `rst:0x1` and `load:0x3fff0040`, are the ESP32's own start-up messages. You can ignore them.

![Serial Monitor showing the greeting and chip model](images/24-serial-monitor.png)

**That's it.** Your computer and ESP32 are talking to each other.

## Step 9: Disconnect safely

The ESP32 is not a USB memory stick, so there is no "eject" step.

1. Check that no upload is running. The bottom panel should have stopped moving.
2. Save your sketch with **File > Save**.
3. Close the Serial Monitor. This isn't essential, but it avoids a "port" error message.
4. Unplug the cable. Hold the plug, not the wire.

**Your program stays in the ESP32.** Plug it into a computer, charger or power bank and it starts again by itself, like a PLC restarting after a power cut.

| Do | Don't |
|---|---|
| Unplug before you add or move any wire | Rewire while the board is powered |
| Wait for an upload to finish | Unplug halfway through an upload |
| Put the board on something dry and non-metallic | Rest it on metal, foil or loose wires while powered |

If the cable does come out during an upload, the ESP32 is very unlikely to be damaged. The program is just incomplete, so plug it in and upload again.

When you reconnect, check **Tools > Port**. The COM number can change if you use a different USB socket.

## If something goes wrong

Work from the supply end, as you would for a loop check.

| What you see | Try this |
|---|---|
| No power light on the ESP32 | Another cable or USB socket. Check that the cable is in the ESP32's own socket. |
| Power light on, but no COM port | A data cable, then the driver in Step 4 |
| `esp32` not found in Boards Manager | Check the address in Step 2. Office networks sometimes block these downloads. |
| **Port** is greyed out | The ESP32 isn't connected, or the driver is missing |
| Port busy or access denied | Close any other program using the port, then unplug and reconnect the ESP32 |
| Upload stops at `Connecting...` | Hold **BOOT** until the upload starts |
| An error about the wrong chip | Choose the board that matches your chip in **Tools > Board** |
| Random characters in the Serial Monitor | Set it to 115200 baud |
| Serial Monitor is empty | Press **EN** once and check the port |

Still stuck? Copy the **first** red line in the bottom panel, not the last. It usually names the real cause.

## Where the analogy breaks down

A plant PLC keeps the project on file, controls who can change it, and is built to fail safely. The ESP32 does none of that. Each upload replaces the last program, and you can't get your sketch back out of the board. **Save every sketch on your computer.**

## Already use VS Code?

The Arduino IDE setup above is all you need. If you prefer VS Code, the **pioarduino** extension supports the current ESP32 package. Follow the [Random Nerd Tutorials guide](https://randomnerdtutorials.com/vs-code-pioarduino-ide-esp32/). It also needs Python, and each project has its own folder and settings file, so there is more to learn at once.

## Setup log

| Item | What I had |
|---|---|
| Arduino IDE | 2.3.11 |
| ESP32 package | 4.0.0, by Espressif Systems |
| USB chip | CH340 |
| Port | COM5 |
| Chip model | ESP32-D0WD-V3 (the original ESP32) |

- **The Adafruit popup made me stop and check.** It is part of the normal installation.
- **I didn't install a driver by hand.** The board first appeared as "USB Serial" with a warning sign, and Windows then set it up by itself.

## Sources

- [Arduino: installing Arduino IDE 2](https://docs.arduino.cc/software/ide-v2/tutorials/getting-started/ide-v2-downloading-and-installing)
- [Espressif: getting started with Arduino on the ESP32](https://developer.espressif.com/blog/2025/10/arduino-get-started/)
- [Espressif: connecting an ESP32 to a computer](https://docs.espressif.com/projects/esp-idf/en/v4.2.1/esp32/get-started/establish-serial-connection.html)

---

Previous: [01 Basics](../../01-basics/README.md) · [Module index](../README.md) · Next: [Pin guide](../../reference/esp32-pins.md), then [Lesson 1: blink an LED](../01-first-program/README.md)
