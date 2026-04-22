#include "btDataSend.h"

BluetoothSerial SerialBT;
float lastSentDb = 0.0;

void sendBtData(float rmsVoltage, float db, float raw) {
  SerialBT.print("Vrms: ");
  SerialBT.println(rmsVoltage);
  SerialBT.print("dB raw: ");
  SerialBT.println(raw);
  SerialBT.print("Smooth: ");
  SerialBT.println(db);
}