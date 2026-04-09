#include <Adafruit_GFX.h>    // Core graphics library
#include <Adafruit_ST7789.h> // Hardware-specific library for ST7789
#include <Fonts/FreeSansBold24pt7b.h>
#include <SPI.h>
#include <BluetoothSerial.h>

// PINS (screen, buzzer)
// 3v3 -> VCC (RED)
// GND -> GND (BLACK)
#define TFT_MOSI 23  // D23 -> SDA (YELLOW)
#define TFT_SCLK 18  // D18 -> SCL (ORANGE)
#define TFT_CS   15  // D15 -> CS (PURPLE)
#define TFT_DC    2  // D2 -> DC (BLUE)
#define TFT_RST   4  // D4 -> RES (GREEN)
#define TFT_BLK  22  // D22 -> BLK (BLACK)

#define buzzer_pin 26 // D26

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run 'make menuconfig' to and enabled it
#endif

#if !defined(CONFIG_BT_SPP_ENABLED)
#error Serial Port Profile for Bluetooth is not available or not enabled. It is only available for the ESP32 chip.
#endif

BluetoothSerial SerialBT;

const int micPin = 25;          // D25

// ADC
const float adc_ref = 3.3;
const int adc_res = 4095;       // 12 bit
const int sampleTime = 100;     // ms 

// DB
float smoothedDb = 0;
float alpha = 0.25;              // smoother

const float db_danger = 85;
const float db_warning = 75;

// calibration points
float v1 = 0.0479; float d1 = 31.0;
float v2 = 0.1240; float d2 = 56.0;
float v3 = 0.3137; float d3 = 67.0;
float v4 = 0.5754; float d4 = 90.0;

// cubic coefficients
float a, b, c, d;

float lastDisplayedDb = -1;
float displayDb = 0;
float lastSentDb = 0.0;

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST); // Init ST7789 library

uint16_t lastBgColor = ST77XX_BLACK;

// SETUP
void setup() {
  Serial.begin(115200);
  SerialBT.begin("JouninKone");
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db); 

  pinMode(micPin, INPUT);
  pinMode(buzzer_pin, OUTPUT);

  calibration();

  tft.init(240, 280);
  tft.setRotation(3);
  tft.fillScreen(ST77XX_BLACK);
}


// LOOP
void loop() {
  float db = measureDb();      // get db
  displayDb += (db - displayDb) * 0.3; // smooth animation (visual only)

  handleBuzzer(db);            // sound if dangerous db level
  showDbTFT(displayDb);               // show on screen
  
  BTdata(db);

  if(SerialBT.available()){
    Serial.write(SerialBT.read());
  }

  delay(50);                   // 20 Hz update
}

void BTdata(float currentdb){
  if (abs(currentdb - lastSentDb) >= 5.0){
    SerialBT.print("Decibel level: ");
    SerialBT.println(currentdb);

    lastSentDb = currentdb;
  }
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

  float safeVoltage = fmax(rmsVoltage, 0.02f);

  float x = log10(safeVoltage);
  float db = a * x * x * x + b * x * x + c * x + d;

  // clamp realistic range
  if (db < 30) db = 30;
  if (db > 100) db = 100;

  smoothedDb = alpha * db + (1 - alpha) * smoothedDb;

  Serial.printf("P2P:%d Vrms:%.3f dB:%.2f Smooth:%.2f\n",
                peakToPeak, rmsVoltage, db, smoothedDb);

  return smoothedDb;
}


// BUZZER
void handleBuzzer(float db) {
  static unsigned long lastBeep = 0;
  static bool state = false;
  unsigned long now = millis();

  if (db >= db_danger) {
    if (now - lastBeep > 200) {
      lastBeep = now;
      state = !state;
      digitalWrite(buzzer_pin, state);
    }
  } else {
    digitalWrite(buzzer_pin, LOW);
    state = false;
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
  uint16_t bg = getBgColor(db);

  // redraw background if color changed
  if (bg != lastBgColor) {
    tft.fillScreen(bg);
    lastBgColor = bg;
    lastDisplayedDb = -100; // force text redraw
  }

  float shownDb = round(db * 10) / 10.0; 
 
  if (abs(db - lastDisplayedDb) < 0.2) return; // update if value changed enough

  lastDisplayedDb = shownDb;

  tft.setFont(&FreeSansBold24pt7b);
  tft.setTextColor(ST77XX_BLACK);
  tft.setTextSize(1);

  String text = String(shownDb, 0) + " dB";

  int16_t x1, y1;
  uint16_t w, h;
  tft.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);

  int x = (tft.width() - w) / 2;
  int y = (tft.height() + h) / 2;

  // clear text area (not full screen)
  tft.fillRect(x - 10, y - h - 10, w + 20, h + 20, bg);

  tft.setCursor(x, y);
  tft.print(text);
}

void calibration() {
  float x1 = log10(v1);
  float x2 = log10(v2);
  float x3 = log10(v3);
  float x4 = log10(v4);

  float x[4] = {x1, x2, x3, x4};
  float y[4] = {d1, d2, d3, d4};

  a = 0; b = 0; c = 0; d = 0;

  for (int i = 0; i < 4; i++) {
    float denom = 1;

    for (int j = 0; j < 4; j++) {
      if (i != j) denom *= (x[i] - x[j]);
    }

    float A = y[i] / denom;

    float sum1 = 0, sum2 = 0, prod = 1;

    for (int j = 0; j < 4; j++) {
      if (i != j) sum1 += x[j];
    }

    for (int j = 0; j < 4; j++) {
      if (i != j) {
        for (int k = j + 1; k < 4; k++) {
          if (k != i) sum2 += x[j] * x[k];
        }
      }
    }

    for (int j = 0; j < 4; j++) {
      if (i != j) prod *= x[j];
    }

    a += A;
    b -= A * sum1;
    c += A * sum2;
    d -= A * prod;
  }
}