#ifndef BTDATASEND_H
#define BTDATASEND_H
 
#include <BluetoothSerial.h>

//external declaration of needed variable and Bluetooth object
extern BluetoothSerial SerialBT;
extern float lastSentDb;

void sendBtData(float rmsVoltage, float raw, float db);

#endif