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
