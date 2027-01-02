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
