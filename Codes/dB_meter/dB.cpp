#include "dB.h"
#include <math.h>

// =================== CONFIG ====================

static int _micPin   = 25;      // mic pin

static const float ADC_REF = 3.3; // esp reference voltage
static const int ADC_RES = 4095;
static const int SAMPLE_TIME = 100; // ms

// smoothing
static float alpha = 0.25;
static float smoothedDb = 0;

static float lastRawDb = 0;


// calibration points 
static float v1 = 0.15, d1 = 30.0;
static float v2 = 0.50, d2 = 45.0;
static float v3 = 0.60, d3 = 60.0;
static float v4 = 0.80, d4 = 80.0;

// polynomial coefficients
static float a, b, c, d; // dB = a*x³ + b*x² + c*x + d


// ================ INTERNAL FUNCTIONS =================

static void calibration();

// =================== INIT =====================

void dB_init(int micPin) {
  _micPin = micPin;

  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  calibration(); 
}


// =================== MAIN FUNCTION ======================

/*float dB_getVoltage() {
  return measureRMS();
}
*/
float dB_get() {
  //float rmsVoltage = measureRMS();
  unsigned long startTime = millis(); // measure peak-to-peak signal

  int signalMax = 0;
  int signalMin = 4095;

  while (millis() - startTime < SAMPLE_TIME) {
    int sample = analogRead(_micPin);
    if (sample > signalMax) signalMax = sample;
    if (sample < signalMin) signalMin = sample;
  }

  int peakToPeak = signalMax - signalMin;

  
  // convert to RMS 
  float rmsADC = peakToPeak / 2.828; // approx RMS
  float rmsVoltage = (rmsADC * ADC_REF) / ADC_RES;


  // prevent log(0)
  float safeVoltage = fmax(rmsVoltage, 0.001f);

  // convert to dB using calibration 
  float x  = log10(safeVoltage);
  float db = a*x*x*x + b*x*x + c*x + d;

  // store RAW before smoothing
  lastRawDb = db;

  // clamp realistic range
  if (db < 30)  db = 30;
  if (db > 100) db = 100;

  // smooth output
  smoothedDb = alpha * db + (1 - alpha) * smoothedDb;

  // debug print
  Serial.printf("P2P:%d Vrms:%.3f dB:%.2f Smooth:%.2f\n",
                peakToPeak, rmsVoltage, db, smoothedDb);

  return smoothedDb;
}


float dB_getRaw() {
  return lastRawDb;
}

// =================== CALIBRATION ====================

// generates cubic polynomial from 4 points
static void calibration() {
  float x[4] = {
    log10(v1),
    log10(v2),
    log10(v3),
    log10(v4)
  };

  float y[4] = { d1, d2, d3, d4 };

  a = b = c = d = 0;

  // lagrange interpolation -> cubic polynomial
  for (int i = 0; i < 4; i++) {

    float denom = 1;
    for (int j = 0; j < 4; j++) {
      if (i != j) denom *= (x[i] - x[j]);
    }

    float A = y[i] / denom;

    float sum1 = 0;
    float sum2 = 0;
    float prod = 1;

    // Σ xj
    for (int j = 0; j < 4; j++) {
      if (i != j) sum1 += x[j];
    }

    // Σ xj * xk
    for (int j = 0; j < 4; j++) {
      if (i != j) {
        for (int k = j + 1; k < 4; k++) {
          if (k != i) sum2 += x[j] * x[k];
        }
      }
    }

    // Π xj
    for (int j = 0; j < 4; j++) {
      if (i != j) prod *= x[j];
    }

    a += A;
    b -= A * sum1;
    c += A * sum2;
    d -= A * prod;
  }
}