#include <Adafruit_GFX.h>    // Core graphics library
#include <Adafruit_ST7789.h> // Hardware-specific library for ST7789
#include <Fonts/FreeSansBold24pt7b.h>
#include <SPI.h>

// PINS (screen, buzzer)
// 3v3 -> VCC (RED)
// GND -> GND (BLACK)
#define TFT_MOSI 23  // D23 -> SDA (YELLOW)
#define TFT_SCLK 18  // D18 -> SCL (ORANGE)
#define TFT_CS   15  // D15 -> CS (PURPLE)
#define TFT_DC    2  // D2 -> DC (BLUE)
#define TFT_RST   4  // D4 -> RES (GREEN)

#define buzzer_pin 26 // D26

// MICROPHONE, ADC
const int micPin = 25;          // D25
const float adc_ref = 3.3;
const int adc_res = 4095;       // 12 bit
const int sampleTime = 100;     // ms 
const float dcBias = 2.5;       // mic DC bias

// DB
float dbOffset = 58.8;          // calibration offset
float smoothedDb = 0;
float alpha = 0.1;              // smoothing factor

const float db_danger 85; 
const float db_warning 70;


Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST); // Init ST7789 library


// SETUP
void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  pinMode(micPin, INPUT);
  pinMode(buzzer_pin, OUTPUT);

  tft.init(240, 280);
  tft.setRotation(3);
  tft.fillScreen(ST77XX_BLACK);
}


// LOOP
void loop() {
  float db = measureDb();      // get smoothed db
  handleBuzzer(db);            // sound if dangerous db level
  showDbTFT(db);               // show on screen
  delay(50);                   // 20 Hz update
}


// DB MEASURING
float measureDb() {
  unsigned long startTime = millis();
  int signalMax = 0;
  int signalMin = 4095;

  // sample window
  while (millis() - startTime < sampleTime) {
    int sample = analogRead(micPin);
    if (sample > signalMax) signalMax = sample;
    if (sample < signalMin) signalMin = sample;
  }

  int peakToPeak = signalMax - signalMin;             
  float rmsADC = peakToPeak / 2.828;                  // convert p2p to RMS
  float rmsVoltage = (rmsADC * adc_ref) / adc_res;    // convert RMS to voltage

  float db = 20 * log10(rmsVoltage + 1e-6) + dbOffset;  // convert voltage to dB
  if (db < 0) db = 0;

  smoothedDb = alpha * db + (1 - alpha) * smoothedDb;
  return smoothedDb;
}


// BUZZER
void handleBuzzer(float db) {
  static unsigned long lastBeep = 0;
  static bool buzzerState = false;
  unsigned long currentMillis = millis();

  if (db >= db_danger) {
    if (currentMillis - lastBeep > 200) {
      lastBeep = currentMillis;
      buzzerState = !buzzerState;
      digitalWrite(buzzer_pin, buzzerState);
    }
  } else {
    digitalWrite(buzzer_pin, LOW);
    buzzerState = false;
  }
}


// DISPLAY
// bg colors
uint16_t getBgColor(float db) {
  if (db >= db_danger) return ST77XX_RED;
  if (db >= db_warning) return ST77XX_YELLOW;
  return ST77XX_GREEN;
}

// show db 
void showDbTFT(float db) {
  uint16_t bgColor = getBgColor(db);
  tft.fillScreen(bgColor);

  tft.setFont(&FreeSansBold24pt7b);
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_BLACK);

  String dbText = String(db, 1) + " dB";

  int16_t x1, y1;
  uint16_t w, h;
  tft.getTextBounds(dbText, 0, 0, &x1, &y1, &w, &h);

  int centerX = (tft.width() - w) / 2;
  int centerY = (tft.height() + h) / 2;
  tft.setCursor(centerX, centerY);
  tft.print(dbText);
}