#include <RH_ASK.h>
#include <SPI.h> // Required by RadioHead to compile

// RadioHead ASK driver: (speed = 1000 bps, rxPin = D2, txPin = -1 [unused])
RH_ASK rf_driver(1000, 2, -1);

// Must match the exact struct layout on the transmitter
struct __attribute__((packed)) TelemetryPacket {
  uint16_t packetId;
  float temp;
  float humidity;
  float pressure;
  float altitude;
  float gasKOhm;
  float accelX;
  float accelY;
  float accelZ;
  float gyroX;
  float gyroY;
  float gyroZ;
};

TelemetryPacket rxData;

void setup() {
  Serial.begin(115200);

  if (!rf_driver.init()) {
    Serial.println("SRX882 RF init failed!");
    while (1);
  }
}

void loop() {
  uint8_t buf[RH_ASK_MAX_MESSAGE_LEN];
  uint8_t buflen = sizeof(buf);

  if (rf_driver.recv(buf, &buflen)) {
    if (buflen == sizeof(TelemetryPacket)) {
      memcpy(&rxData, buf, sizeof(TelemetryPacket));

      // Formatted with exact labels expected by the web dashboard parser
      Serial.print("Recv #");        Serial.print(rxData.packetId);
      Serial.print(" | Temp: ");     Serial.print(rxData.temp, 2);     Serial.print(" C");
      Serial.print(" | Hum: ");      Serial.print(rxData.humidity, 2); Serial.print(" %");
      Serial.print(" | Pressure: "); Serial.print(rxData.pressure, 2); Serial.print(" hPa");
      Serial.print(" | Altitude: "); Serial.print(rxData.altitude, 2); Serial.print(" m");
      Serial.print(" | Gas: ");      Serial.print(rxData.gasKOhm, 2);  Serial.print(" kOhm");
      Serial.print(" | AccelX: ");   Serial.print(rxData.accelX, 2);   Serial.print(" m/s2");
      Serial.print(" | AccelY: ");   Serial.print(rxData.accelY, 2);   Serial.print(" m/s2");
      Serial.print(" | AccelZ: ");   Serial.print(rxData.accelZ, 2);   Serial.print(" m/s2");
      Serial.print(" | GyroX: ");    Serial.print(rxData.gyroX, 2);    Serial.print(" dps");
      Serial.print(" | GyroY: ");    Serial.print(rxData.gyroY, 2);    Serial.print(" dps");
      Serial.print(" | GyroZ: ");    Serial.print(rxData.gyroZ, 2);    Serial.println(" dps");
    } else {
      Serial.print("[Warning] Size mismatch: got ");
      Serial.println(buflen);
    }
  }
}
