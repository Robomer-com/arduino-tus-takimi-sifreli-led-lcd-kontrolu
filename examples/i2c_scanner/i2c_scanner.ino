/*
  Proje: I2C LCD Adres Tarayıcı
  Platform: Arduino UNO
  Hazırlayan: Robomer

  Açıklama:
  I2C LCD ekranın adresini bulmak için kullanılır.
  Seri Monitör baud rate: 9600
*/

#include <Wire.h>

void setup() {
  Wire.begin();
  Serial.begin(9600);
  Serial.println("I2C cihazlar taraniyor...");
}

void loop() {
  byte error, address;
  int deviceCount = 0;

  for (address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("I2C cihaz bulundu. Adres: 0x");

      if (address < 16) {
        Serial.print("0");
      }

      Serial.println(address, HEX);
      deviceCount++;
    }
  }

  if (deviceCount == 0) {
    Serial.println("I2C cihaz bulunamadi.");
  }

  delay(3000);
}
