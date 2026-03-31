// Microphone and amplifier are connected to GPIO 25 (Analog ADC2_CH8) 
const int micPin = 25;
const int sampleWindow = 50; // Sample window width in ms (50 ms = 20Hz)
float dbOffset = 40.0; 

void setup() {
  Serial.begin(115200);
}

void loop() {
  unsigned long startMillis = millis();
  float peakToPeak = 0;
  unsigned int signalMax = 0;
  unsigned int signalMin = 4095;

  while (millis() - startMillis < sampleWindow) {
    int sample = analogRead(micPin);
    if (sample < 4095) {
      if (sample > signalMax) signalMax = sample;
      else if (sample < signalMin) signalMin = sample;
    }
  }

  peakToPeak = signalMax - signalMin;

  // Convert the 12-bit peak-to-peak to Volts
  float volts = (peakToPeak * 3.3) / 4095.0;

  // Calculate dB. 
  // If volts is 0 (total silence), log10 will crash, so we check first.
  float dB = 0;
  if (volts > 0.002) { // Tiny threshold to ignore electrical noise
    dB = 20 * log10(volts) + dbOffset;
  }

  Serial.print("V_pp: "); Serial.print(volts);
  Serial.print(" | Estimate dB: "); Serial.println(dB);

  delay(100);
}