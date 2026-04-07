#include <Adafruit_GFX.h>    // Core graphics library
#include <Adafruit_ST7789.h> // Hardware-specific library for ST7789
#include <Fonts/FreeSansBold24pt7b.h>
#include <SPI.h>

// DEFINED COLORS
#define PINK 0xFD7E

// Pins
// 3v3 -> VCC (RED)
// GND -> GND (BLACK)
#define TFT_MOSI 23  // D23 -> SDA (YELLOW)
#define TFT_SCLK 18  // D18 -> SCL (ORANGE)
#define TFT_CS   15  // D15 -> CS (PURPLE)
#define TFT_DC    2  // D2 -> DC (BLUE)
#define TFT_RST   4  // D4 -> RES (GREEN)

#define buzzer_pin 26 // D26
#define db_danger 85 
#define db_warning 75

// Init ST7789 library
Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);
 
float db = 65.0;

void setup(void) {
  Serial.begin(9600);  

  tft.init(240, 280);    // Init ST7789 display size
  tft.setRotation(3);
  tft.fillScreen(PINK);

  pinMode(buzzer_pin, OUTPUT);
}


void loop() {
  db = random(40, 100);  // simulate dB (40–100)
  
  showText(db);
  handleBuzzer(db);
  
  delay(1500);
}

uint16_t getBgColor(float db) {
  if (db >= db_danger) return ST77XX_RED;
  if (db >= db_warning) return ST77XX_YELLOW;
  return ST77XX_GREEN;
}

void showText(float db) {
  uint16_t bgColor = getBgColor(db);
  tft.fillScreen(bgColor);

  tft.setTextColor(ST77XX_BLACK);
  tft.setFont(&FreeSansBold24pt7b);
  tft.setTextSize(1);

  String valueText = String(db, 1);

  // text bounds
  int16_t x1, y1;
  uint16_t w, h;
  tft.getTextBounds(valueText, 0, 0, &x1, &y1, &w, &h);

  // center
  int x = (tft.width() - w) / 2;
  int y = (tft.height() + h) / 2 + 5;  // vertical centering

  tft.setCursor(x, y);
  tft.print(valueText);
}


void handleBuzzer(float db) {
  static unsigned long lastBeep = 0;
  static bool buzzerState = false;

  unsigned long currentMillis = millis();

  if (db >= 85) {
    if (currentMillis - lastBeep > 200) {
      lastBeep = currentMillis;
      buzzerState = !buzzerState;
      digitalWrite(buzzer_pin, buzzerState);
    }
  }
  else {
    digitalWrite(buzzer_pin, LOW);
    buzzerState = false;
  }
}

