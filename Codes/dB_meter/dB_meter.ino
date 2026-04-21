#include "dB.h"
#include "display.h"
#include "buzzer.h"
#include "btDataSend.h"

#define WINDOW_SIZE 100
float dbHistory[WINDOW_SIZE];
int currentIndex = 0;
bool bufferFull = false;

void setup() {
  Serial.begin(115200);

  SerialBT.begin("JouninKone");

  dB_init(25);

  for(int i = 0; i < WINDOW_SIZE; i++) dbHistory[i] = 0;

  initDisplay();
  setupBuzzer();
}

void loop() {
  // get dB value
  float db = dB_get();
  float raw = dB_getRaw();

  dbHistory[currentIndex] = db;
  currentIndex++;

  if(currentIndex >= WINDOW_SIZE){
    currentIndex = 0;
    bufferFull = true;
  }

  int count = IsBufferFull ? WINDOW_SIZE : currentIndex;
  float sum = 0;
  for (int i = 0; i < count; i++){
    sum += dbHistory[i];
  }
  float averageDb = sum / count;

  // outputs
  showDbTFT(averageDb);     // screen
  handleBuzzer(averageDb);  // buzzer
  sendBtData(averagedB);    // bluetooth

  // debug
  Serial.printf("RAW: %.2f | SMOOTH: %.2f\n", dB_getRaw(), db);

  delay(100);
}
