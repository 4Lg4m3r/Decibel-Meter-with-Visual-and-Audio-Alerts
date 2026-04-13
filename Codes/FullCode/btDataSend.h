#ifndef BLUETOOTH_MANAGER_H
#define BLUETOOTH_MANAGER_H
 
#include <BluetoothSerial.h>

//external declaration of needed variable and Bluetooth objet.
extern BluetoothSerial SerialBT;
extern float lastSentDb;

void sendBtData(float currentdb);

#endif