#include "display.h" 
#include <Adafruit_GFX.h>    
#include <Adafruit_ST7789.h> 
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

static int lastShownDb = -999;
static uint16_t lastBgColor = ST77XX_BLACK;

// previous text box 
static int16_t prevX = 0;
static int16_t prevY = 0;
static uint16_t prevW = 0;
static uint16_t prevH = 0;

extern const float DB_DANGER;
extern const float DB_WARNING;

static uint16_t getBgColor(float db) {
  if (db >= DB_DANGER) return ST77XX_RED;
  if (db >= DB_WARNING) return ST77XX_YELLOW;
  return ST77XX_GREEN;
}

// ================= DISPLAY =================

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

// ================ INIT =================

void initDisplay() {
  pinMode(TFT_BLK, OUTPUT);
  digitalWrite(TFT_BLK, HIGH);

  tft.init(240, 280);
  tft.setRotation(3);

  // initial screen clear once only
  tft.fillScreen(ST77XX_BLACK);

  tft.setFont(&FreeSansBold24pt7b);
  tft.setTextColor(ST77XX_BLACK);
}


// ================= MAIN FUNCTION =================

/*void showVoltageTFT(float voltage) {

  String text = String(voltage, 3) + " V";

  int16_t x1, y1;
  uint16_t w, h;

  tft.setFont(&FreeSansBold24pt7b);
  tft.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);

  int x = (tft.width() - w) / 2;
  int y = (tft.height() + h) / 2;

  // clear previous
  tft.fillRect(prevX - 5,
               prevY - prevH - 5,
               prevW + 10,
               prevH + 10,
               ST77XX_BLACK);

  tft.setCursor(x, y);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.print(text);

  prevX = x;
  prevY = y;
  prevW = w;
  prevH = h;
}*/

void showDbTFT(float db) {
  
  int shown = (int)round(db);

  // ignore tiny changes -> prevents flicker
  if (shown == lastShownDb) return;
  lastShownDb = shown;

  uint16_t bg = getBgColor(shown);

  // only redraw full screen if color state changes
  if (bg != lastBgColor) {
    tft.fillScreen(bg);
    lastBgColor = bg;

    // force full redraw of text on color change
    prevW = 0;
  }

  String text = String(shown) + " dB";

  // compute text bounds
  int16_t x1, y1;
  uint16_t w, h;

  tft.setFont(&FreeSansBold24pt7b);
  tft.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);

  int x = (tft.width() - w) / 2;
  int y = (tft.height() + h) / 2;

  // erase previous text only (not full screen)
  if (prevW > 0) {
    tft.fillRect(prevX - 5,
                 prevY - prevH - 5,
                 prevW + 10,
                 prevH + 10,
                 bg);
  }

  // draw new text
  tft.setCursor(x, y);
  tft.setTextColor(ST77XX_BLACK);
  tft.setTextSize(2);
  tft.print(text);

  // store position for next erase
  prevX = x;
  prevY = y;
  prevW = w;
  prevH = h;
}