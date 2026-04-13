#include "dB.h"
#include "display.h"
#include "buzzer.h"
#include "btDataSend.h"

void setup() {
  Serial.begin(115200);

  SerialBT.begin("JouninKone");

  dB_init(25);

  initDisplay();
  setupBuzzer();
}

void loop() {

  // get dB value
  float db = dB_get();
  float raw = dB_getRaw();

  // outputs
  showDbTFT(db);     // screen
  handleBuzzer(db);  // buzzer
  sendBtData(db);    // bluetooth

  // debug
  Serial.printf("RAW: %.2f | SMOOTH: %.2f\n", dB_getRaw(), db);

  delay(100);
}
