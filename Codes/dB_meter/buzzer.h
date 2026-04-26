#ifndef BUZZER_H
#define BUZZER_H

#include <Arduino.h>

#define BUZZER_PIN 26

extern const float DB_DANGER;
extern const float DB_WARNING;

void setupBuzzer();
void handleBuzzer(float db);
void music();

#endif