#include <Adafruit_GFX.h>    // Core graphics library
#include <Adafruit_ST7789.h> // Hardware-specific library for ST7789
#include <Fonts/FreeSans24pt7b.h>
#include <Fonts/FreeMonoBold24pt7b.h>
#include <SPI.h>

// COLORS
#define PINK 0xFD7E

// Pins
// 3v3 -> VCC (RED)
// GND -> GND (BLACK)
#define TFT_MOSI 23  // D23 -> SDA (YELLOW)
#define TFT_SCLK 18  // D18 -> SCL (ORANGE)
#define TFT_CS   15  // D15 -> CS (PURPLE)
#define TFT_DC    2  // D2 -> DC (BLUE)
#define TFT_RST   4  // D4 -> RES (GREEN)

// Init ST7789 library
Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);
 
float p = 3.1415926;

// --------------- SETUP ---------------
void setup(void) {
  Serial.begin(9600);
    
  tft.init(240, 280);    // Init ST7789 display size
  tft.setRotation(3);
  tft.fillScreen(PINK);
}

// --------------- LOOP --------------- 
void loop() {
  showTextDemo();
  delay(2000000);

  /*
  showLinesDemo();
  delay(2000);

  showShapesDemo();
  delay(2000);
  
  */
}

// --------------- MODULES ---------------
// --- TEXT ---
void showTextDemo() {
  tft.setTextWrap(true);
  tft.fillScreen(PINK);
  

  tft.setCursor(20,165);
  tft.setTextColor(ST77XX_BLACK);
  tft.setFont(&FreeMonoBold24pt7b);
  tft.setTextSize(4);
  tft.println("69");

  /*
  tft.setTextColor(ST77XX_BLACK);
  tft.setTextSize(3);
  tft.println("ST7789");

  tft.setTextSize(1);
  tft.setTextColor(ST77XX_WHITE);
  tft.print("Pi: ");
  tft.println(p, 4);
  */
}

// --- LINES ---
void showLinesDemo() {
  tft.fillScreen(ST77XX_BLACK);

  for (int x = 0; x < tft.width(); x += 10) {
    tft.drawLine(0, 0, x, tft.height(), ST77XX_YELLOW);
  }
}

// --- SHAPES ---
void showShapesDemo() {
  tft.fillScreen(ST77XX_BLACK);

  // rectangle
  tft.drawRect(20, 20, 100, 60, ST77XX_GREEN);

  // filled circle
  tft.fillCircle(180, 80, 40, ST77XX_BLUE);

  // triangle
  tft.drawTriangle(60, 150, 20, 200, 100, 200, ST77XX_RED);
}

