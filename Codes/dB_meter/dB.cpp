#include "dB.h"
#include <math.h>

// =================== CONFIG ====================

static int _micPin   = 25;      // mic pin

static const float ADC_REF = 3.3; // esp reference voltage
static const int ADC_RES = 4095;
static const int SAMPLE_TIME = 200; // ms

// smoothing
static float alpha = 0.25;
static float smoothedDb = 0;
static float smoothedEnergy = 0;

static float lastRawDb = 0;
static float rmsVoltage = 0;

// calibration points 
static float v1 = 0.10, d1 = 30.0;
static float v2 = 0.55, d2 = 40.0;
static float v3 = 0.60, d3 = 50.0;
static float v4 = 1.20, d4 = 85.0;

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

float dB_get() {
  unsigned long startTime = millis(); // measure peak-to-peak signal

  float sumSquares = 0;
  int count = 0;

  while (millis() - startTime < SAMPLE_TIME) {
    static float dcOffset = 2048;  // initial guess

    float raw = analogRead(_micPin);

    // track DC offset slowly
    dcOffset = 0.999 * dcOffset + 0.001 * raw;

    // remove DC
    float sample = raw - dcOffset;

    sumSquares += sample * sample;
    count++;
  }

  float meanSquares = sumSquares / count;
  float rmsADC = sqrt(meanSquares);
  rmsVoltage = (rmsADC * ADC_REF) / ADC_RES;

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

  // convert dB -> linear energy
  float energy = pow(10, db / 10.0);

  static bool initialized = false;

  if (!initialized) {
    smoothedEnergy = energy;
    initialized = true;
  }

  if (energy > smoothedEnergy) {
    // rising sound → smooth
    smoothedEnergy = alpha * energy + (1 - alpha) * smoothedEnergy;
  } else {
    // falling sound → drop faster
    smoothedEnergy = 0.3 * energy + 0.7 * smoothedEnergy;
  }

  // convert back to dB
  smoothedDb = 10 * log10(smoothedEnergy);

  // debug print
  Serial.printf("Vrms:%.3f dB:%.2f Smooth:%.2f\n",
                rmsVoltage, db, smoothedDb);

  return smoothedDb;
}

float getRMS() {
  return rmsVoltage;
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