const int micPin = 25;
const float adc_ref = 3.3;
const int adc_res = 4095;

const int sampleTime = 100;

// smoothing
float smoothedDb = 0;
float alpha = 0.05;   // smoother

// calibration points
float v1 = 0.0379; float d1 = 31.0;
float v2 = 0.1240; float d2 = 56.0;
float v3 = 0.3137; float d3 = 67.0;
float v4 = 0.5654; float d4 = 90.0;

// cubic coefficients
float a, b, c, d;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db); 
  calibration();
}

void loop() {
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

  // rms
  float rmsADC = peakToPeak / 2.828;
  float rmsVoltage = (rmsADC * adc_ref) / adc_res;

  // noise floor
  float safeVoltage = fmax(rmsVoltage, 0.02f);

  // use 4 p calibration
  float x = log10(safeVoltage);
  float db = a * x * x * x + b * x * x + c * x + d;

  // clamp
  if (db < 30) db = 30;
  if (db > 100) db = 100;

  // smoothing
  smoothedDb = alpha * db + (1 - alpha) * smoothedDb;

  Serial.printf("P2P: %d | Vrms: %.4f | dB: %.2f | Smooth: %.2f\n",
                peakToPeak, rmsVoltage, db, smoothedDb);

  delay(50);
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

    float sum1 = 0;
    float sum2 = 0;
    float prod = 1;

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