const int micPin = 25; // Microphone and amplifier are connected to GPIO 25 (Analog ADC2_CH8) 
const int sampleTime = 50; // Sample window width in ms (50 ms = 20Hz)
float dbOffset = 40.0; 
const float adc_ref = 3.3; // ESP32 voltage
const int adc_res = 4095; // 12-bit resolution

void setup() {
  Serial.begin(9600);
  analogReadResolution(12);     // Set to 12-bit
  pinMode(25,INPUT);
}

void loop() {
  unsigned long startTime = millis();
  float sumSquaredDeviations = 0;
  int sampleCount = 0;

  // 1. Calculate the mean (DC Offset) 
  // If your amp centers at 1.65V, the mean is roughly 2048
  long runningSum = 0;
  while (millis() - startTime < sampleTime) {
    runningSum += analogRead(micPin);
    sampleCount++;
  }
  float mean = runningSum / (float)sampleCount;

  // 2. Calculate RMS
  // We subtract the mean to isolate the AC sound wave
  startTime = millis();
  sampleCount = 0;
  while (millis() - startTime < sampleTime) {
    float signal = analogRead(micPin) - mean; 
    sumSquaredDeviations += (signal * signal);
    sampleCount++;
  }

  float rmsADC = sqrt(sumSquaredDeviations / sampleCount);
  float rmsVoltage = (rmsADC * adc_ref) / adc_res;

  // 3. Convert to dB (Logarithmic)
  // 'offset' is your calibration constant
  float offset = 50.0; 
  float db = 20 * log10(rmsVoltage + 1e-6) + offset; 

  if (db < 0) db = 0; // Floor the noise

  Serial.printf("RMS Volts: %.4f | dB: %.2f\n", rmsVoltage, db);
  delay(100);
}