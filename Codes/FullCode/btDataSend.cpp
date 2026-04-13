#include <btDataSend.h>

BluetoothSerial SerialBT;
float lastSentDb = 0.0;

void sendBtData(float currentdb) {
  if (abs(currentdb - lastSentDb) >= 5.0) {
    SerialBT.print("Decibel level: ");
    SerialBT.println(currentdb);

    lastSentDb = currentdb;
  }
}