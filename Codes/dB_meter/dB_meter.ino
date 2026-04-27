#include "dB.h"
#include "display.h"
#include "buzzer.h"
#include "btDataSend.h"

void setup() {
  Serial.begin(115200);
  
  SerialBT.begin("JouninKone", true);
  SerialBT.setTimeout(10);

  dB_init(25);

  initDisplay();
  setupBuzzer();
}

void loop() {
  // get dB value
  float db = dB_get();
  float raw = dB_getRaw();
  float rmsVoltage = getRMS();

  // outputs
  showDbTFT(db);     // screen
  handleBuzzer(db);  // buzzer
  sendBtData(rmsVoltage,raw,db);    // bluetooth

  // debug
  Serial.printf("RAW: %.2f | SMOOTH: %.2f\n", raw, db);

  delay(100);
}
