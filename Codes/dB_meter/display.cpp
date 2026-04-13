#include "display.h" 
#include <Adafruit_GFX.h>    // Core graphics library
#include <Adafruit_ST7789.h> // Hardware-specific library for ST7789
#include <Fonts/FreeSansBold24pt7b.h>
#include <SPI.h>
#include "buzzer.h"

// ==================== PINS ====================

#define TFT_MOSI 23  // D23 -> SDA (YELLOW)
#define TFT_SCLK 18  // D18 -> SCL (ORANGE)
#define TFT_CS   15  // D15 -> CS (PURPLE)
#define TFT_DC    2  // D2 -> DC (BLUE)
#define TFT_RST   4  // D4 -> RES (GREEN)
#define TFT_BLK  22  // D22 -> BLK (BLACK)

// ================== CONFIGURATION ==================

extern const float DB_DANGER;
extern const float DB_WARNING;

static float lastDisplayedDb = -100;
static float displayDb = 0;

static uint16_t lastBgColor = ST77XX_BLACK;

static int16_t textX, textY;
static uint16_t textW, textH;

static bool textInitialized = false;

// ================= DISPLAY =================

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

uint16_t getBgColor(float db) {
  if (db >= DB_DANGER) return ST77XX_RED;
  if (db >= DB_WARNING) return ST77XX_YELLOW;
  return ST77XX_GREEN;
}

// ================ INIT =================

void initDisplay() {
  pinMode(TFT_BLK, OUTPUT);
  digitalWrite(TFT_BLK, HIGH);

  tft.init(240, 280);
  tft.setRotation(3);
  tft.fillScreen(ST77XX_BLACK);

  tft.setFont(&FreeSansBold24pt7b);
  tft.setTextColor(ST77XX_BLACK);
  tft.setTextSize(1);

  // prevent flicker
  int16_t x1, y1;
  uint16_t textW, textH;
  tft.getTextBounds("100 dB", 0, 0, &x1, &y1, &textW, &textH);

  textX = (tft.width() - textW) / 2;
  textY = (tft.height() + textH) / 2;

  textInitialized = true;
}


// ================= MAIN FUNCTION =================

void showDbTFT(float db) {
  static float last = -100;

  float shown = round(db);

  if (abs(shown - last) < 1) return;
  last = shown;

  uint16_t bg = getBgColor(shown);

  tft.fillScreen(bg);

  String text = String((int)shown) + " dB";

  int16_t x1, y1;
  uint16_t w, h;

  tft.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);

  int x = (tft.width() - w) / 2;
  int y = (tft.height() + h) / 2;

  tft.setFont(&FreeSansBold24pt7b);
  tft.setTextColor(ST77XX_BLACK);
  // clear text area (not full screen)
  tft.fillRect(x - 10, y - h - 10, w + 20, h + 20, bg);

  tft.setCursor(x, y);
  tft.print(text);
}