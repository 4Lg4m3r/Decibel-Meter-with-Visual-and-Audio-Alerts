const int micPin = 25;       // Microphone input
const float adc_ref = 3.3;   // ESP32 ADC reference
const int adc_res = 4095;    // 12-bit ADC resolution
float dcBias = 2.5;          // Measured DC bias of your mic

const int sampleTime = 100;  // Sample window in ms
float dbOffset = 58.8;       // Calibration offset
float smoothedDb = 0;
float alpha = 0.1;           // smoothing factor

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
}

void loop() {
  unsigned long startTime = millis();
  int signalMax = 0;
  int signalMin = 4095;

  // -------- SAMPLE WINDOW --------
  while (millis() - startTime < sampleTime) {
    int sample = analogRead(micPin);
    if (sample > signalMax) signalMax = sample;
    if (sample < signalMin) signalMin = sample;
  }

  // -------- PEAK-TO-PEAK --------
  int peakToPeak = signalMax - signalMin;

  // Approximate RMS from peak-to-peak
  float rmsADC = peakToPeak / 2.828; // RMS ≈ P2P / 2.828
  float rmsVoltage = (rmsADC * adc_ref) / adc_res;

  // -------- CONVERT TO dB --------
  float db = 20 * log10(rmsVoltage + 1e-6) + dbOffset;

  if (db < 0) db = 0;

  // -------- SMOOTHING --------
  smoothedDb = alpha * db + (1 - alpha) * smoothedDb;

  Serial.printf("P2P: %d | Vrms: %.4f | dB: %.2f | Smoothed: %.2f\n",
                peakToPeak, rmsVoltage, db, smoothedDb);

  delay(50);
}