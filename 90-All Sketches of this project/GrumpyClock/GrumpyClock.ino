/*
  GrumpyClock: cute blinking eyes. Press the button and they get annoyed
  and tell you the time.
  Wiring: same as BagCounter (Lesson 5, Part 3)
          OLED SDA -> D21 (S pin), SCL -> D22 (S pin),
          VCC -> V pin (3.3 V), GND -> G pin
          button between D27 (S pin) and GND
  Library: Adafruit SSD1306
*/

#include <WiFi.h>
#include <time.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---------- Wi-Fi ----------
// Put your Wi-Fi name and password in a tab called secrets.h, which Git
// ignores. Without that tab the sketch still runs, with an approximate time.
#if __has_include("secrets.h")
#include "secrets.h"
#else
const char* WIFI_NAME = "";
const char* WIFI_PASSWORD = "";
#endif

const long UTC_OFFSET_SECONDS = 19800;  // India is UTC + 5:30 = 19800 seconds

const int OLED_ADDRESS = 0x3C;
const int BUTTON_PIN = 27;

const unsigned long BLINK_MS = 240;     // one blink, closing and opening
const unsigned long GRUMBLE_MS = 1200;  // angry shake before the time appears
const unsigned long ANNOYED_MS = 6200;  // total time it stays annoyed

Adafruit_SSD1306 display(128, 64, &Wire, -1, 400000UL);

bool annoyed = false;
unsigned long annoyedAt = 0;    // when the button was pressed
unsigned long blinkAt = 2000;   // when the next blink starts
unsigned long lookAt = 3000;    // when the eyes next move
int lookX = 0;                  // where the pupils look
int lookY = 0;
bool askedForTime = false;

// ---------- Clock ----------

// True once the internet has given us the real time
bool clockIsSet() {
  return time(nullptr) > 1700000000;
}

// Seconds since midnight
long secondsToday() {
  if (clockIsSet()) {
    return (time(nullptr) + UTC_OFFSET_SECONDS) % 86400;
  }
  // No internet time: start from when the sketch was compiled ("hh:mm:ss")
  const char* t = __TIME__;
  long h = (t[0] - '0') * 10 + (t[1] - '0');
  long m = (t[3] - '0') * 10 + (t[4] - '0');
  long s = (t[6] - '0') * 10 + (t[7] - '0');
  return (h * 3600 + m * 60 + s + millis() / 1000) % 86400;
}

// When Wi-Fi connects, ask a time server for the time (once)
void checkWiFi() {
  if (!askedForTime && WiFi.status() == WL_CONNECTED) {
    configTime(0, 0, "pool.ntp.org", "time.google.com");
    askedForTime = true;
  }
}

// ---------- Drawing ----------

// One happy eye. open = 100 is wide open, 0 is shut
void drawCuteEye(int cx, int cy, int open) {
  int h = 44 * open / 100;
  if (h < 12) {  // nearly shut: just a line
    display.fillRoundRect(cx - 19, cy - 2, 38, 5, 2, SSD1306_WHITE);
    return;
  }
  display.fillRoundRect(cx - 19, cy - h / 2, 38, h, min(14, h / 2), SSD1306_WHITE);

  int pupil = min(11, h / 2 - 3);
  int px = cx + lookX;
  int py = cy + lookY * open / 100;
  display.fillCircle(px, py, pupil, SSD1306_BLACK);
  if (pupil > 7) {  // the sparkle is what makes it cute
    display.fillCircle(px - 4, py - 4, 3, SSD1306_WHITE);
    display.fillCircle(px + 4, py + 4, 1, SSD1306_WHITE);
  }
}

// One annoyed eye. side = -1 for the left eye, 1 for the right eye
void drawAnnoyedEye(int cx, int top, int h, int side) {
  display.fillRoundRect(cx - 19, top, 38, h, 8, SSD1306_WHITE);
  display.fillCircle(cx - side * 5, top + h * 6 / 10, h / 5, SSD1306_BLACK);

  // Slanted eyelid: a black triangle, low at the nose side
  int nose = cx - side * 20;
  int ear = cx + side * 20;
  display.fillTriangle(nose, top - 1, ear, top - 1, nose, top + h / 2, SSD1306_BLACK);
}

void drawCuteFace(unsigned long now) {
  // Look somewhere new every few seconds
  if (now >= lookAt) {
    lookX = random(-6, 7);
    lookY = random(-5, 6);
    lookAt = now + random(1200, 3500);
  }

  // Blink: 100 -> 0 -> 100
  int open = 100;
  if (now >= blinkAt) {
    unsigned long t = now - blinkAt;
    if (t < BLINK_MS) {
      open = abs((int)(t * 200 / BLINK_MS) - 100);
    } else if (random(4) == 0) {
      blinkAt = now + 100;  // sometimes a quick double blink
    } else {
      blinkAt = now + random(2000, 5000);
    }
  }

  drawCuteEye(36, 32, open);
  drawCuteEye(92, 32, open);
}

void drawGrumble(unsigned long t) {
  int shake = (t / 60) % 2 ? 3 : -3;
  drawAnnoyedEye(36 + shake, 4, 38, -1);
  drawAnnoyedEye(92 + shake, 4, 38, 1);
  display.setTextSize(1);
  display.setCursor(37, 54);  // 9 letters, centred
  display.print("UGH! WHAT");
}

void drawTime() {
  drawAnnoyedEye(36, 0, 24, -1);
  drawAnnoyedEye(92, 0, 24, 1);

  long s = secondsToday();
  int hour24 = s / 3600;
  int minute = (s / 60) % 60;
  int hour12 = hour24 % 12;
  if (hour12 == 0) hour12 = 12;

  char text[8];
  snprintf(text, sizeof(text), "%d:%02d", hour12, minute);

  int width = strlen(text) * 18;    // size 3 letters are 18 dots wide
  int left = (128 - width - 12) / 2;
  display.setTextSize(3);
  display.setCursor(left, 29);
  display.print(text);
  display.setTextSize(1);
  display.setCursor(left + width, 43);
  display.print(hour24 < 12 ? "AM" : "PM");

  if (clockIsSet()) {
    display.setCursor(22, 56);      // 14 letters, centred
    display.print("NOW GO TO WORK");
  } else {
    display.setCursor(13, 56);      // 17 letters, centred
    display.print("APPROX (NO WI-FI)");
  }
}

// ---------- Button ----------

// True once for each press. Ignores contact bounce without using delay()
bool buttonPressed(unsigned long now) {
  static bool wasPressed = false;
  static unsigned long changedAt = 0;

  bool pressed = (digitalRead(BUTTON_PIN) == LOW);
  if (pressed != wasPressed && now - changedAt > 50) {
    wasPressed = pressed;
    changedAt = now;
    return pressed;
  }
  return false;
}

// ---------- Main program ----------

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("Display did not start");
  }
  display.setTextColor(SSD1306_WHITE);

  if (strlen(WIFI_NAME) > 0) {
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_NAME, WIFI_PASSWORD);  // connects in the background
  }
}

void loop() {
  unsigned long now = millis();
  checkWiFi();

  if (buttonPressed(now)) {
    annoyed = true;
    annoyedAt = now;  // press again and it gets annoyed all over again
  }
  if (annoyed && now - annoyedAt >= ANNOYED_MS) {
    annoyed = false;  // it has calmed down
    blinkAt = now + 500;
  }

  display.clearDisplay();
  if (!annoyed) {
    drawCuteFace(now);
  } else if (now - annoyedAt < GRUMBLE_MS) {
    drawGrumble(now - annoyedAt);
  } else {
    drawTime();
  }
  display.display();
}
