/*
  I2C Scanner untuk ESP32
  SDA -> GPIO 21
  SCL -> GPIO 22
  Serial Monitor: 115200 baud
*/

#include <Wire.h>

#define SDA_PIN 4
#define SCL_PIN 18

void setup() {
  Serial.begin(115200);
  delay(1000);
  Wire.begin(SDA_PIN, SCL_PIN);
  Serial.println();
  Serial.println("=== I2C Scanner ===");
  Serial.print("SDA = GPIO "); Serial.println(SDA_PIN);
  Serial.print("SCL = GPIO "); Serial.println(SCL_PIN);
}

void loop() {
  int jumlah = 0;
  Serial.println("Memindai alamat 0x01 - 0x7E ...");

  for (byte alamat = 1; alamat < 127; alamat++) {
    Wire.beginTransmission(alamat);
    byte error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("Perangkat DITEMUKAN di alamat 0x");
      if (alamat < 16) Serial.print("0");
      Serial.println(alamat, HEX);
      jumlah++;
    } else if (error == 4) {
      Serial.print("Error tidak dikenal di alamat 0x");
      if (alamat < 16) Serial.print("0");
      Serial.println(alamat, HEX);
    }
  }

  if (jumlah == 0) {
    Serial.println("Tidak ada perangkat I2C ditemukan.");
    Serial.println("Cek: kabel SDA/SCL, VCC, GND, atau layar mungkin bukan I2C.");
  } else {
    Serial.print("Selesai. Total perangkat: ");
    Serial.println(jumlah);
  }
  Serial.println();
  delay(3000);
}