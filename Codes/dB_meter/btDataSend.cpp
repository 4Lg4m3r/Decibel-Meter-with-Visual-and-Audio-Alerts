#include "btDataSend.h"

BluetoothSerial SerialBT;
float lastSentDb = 0.0;

void sendBtData(float rmsVoltage, float db, float raw) {
  Serial.printf("Vrms: %.3f | Raw: %.2f | Smooth: %.2f\n",
                rmsVoltage, raw, db);

  // keep BT active even if not connected
  if (SerialBT.hasClient()) {
    SerialBT.printf("Vrms: %.3f\n", rmsVoltage);
    SerialBT.printf("dB raw: %.2f\n", raw);
    SerialBT.printf("Smooth: %.2f\n\n", db);
  } else {
    // send dummy data to keep BT stack alive
    SerialBT.println(".");
  }
}