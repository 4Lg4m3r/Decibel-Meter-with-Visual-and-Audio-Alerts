#include "buzzer.h"

const float DB_DANGER = 85.0;
const float DB_WARNING = 75.0;

void setupBuzzer() {
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, HIGH);
  //digitalWrite(BUZZER_PIN, LOW);
}

void handleBuzzer(float db) {
  static unsigned long lastBeep = 0;
  static bool state = false;
  unsigned long now = millis();

  if (db >= DB_DANGER){
    if (now - lastBeep > 200){
      lastBeep = now;
      state = !state;
      digitalWrite(BUZZER_PIN, state);
    }
  } else {
    digitalWrite(BUZZER_PIN, LOW);
    state = false;
  }
}