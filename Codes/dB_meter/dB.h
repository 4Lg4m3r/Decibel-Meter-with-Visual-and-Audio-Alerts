#ifndef DB_H
#define DB_H

#include <Arduino.h>

void dB_init(int micPin); // initialize dB system
float dB_get(); // get current dB value
//float dB_getVoltage(); // get current dB value
float dB_getRaw(); // get raw (unsmoothed) dB value
//static float measureRMS();

#endif