# Bağlantı Şeması - Tuş Takımı Şifre ile LED + LCD Kontrolü

## 4x4 Membran Tuş Takımı

| Keypad | Arduino UNO |
|---|---|
| R1 | A0 |
| R2 | A1 |
| R3 | A2 |
| R4 | A3 |
| C1 | D2 |
| C2 | D3 |
| C3 | D4 |
| C4 | D5 |

## I2C LCD Ekran

| LCD | Arduino UNO |
|---|---|
| VCC | 5V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

## LED

| LED | Arduino UNO |
|---|---|
| Uzun bacak | 1K direnç üzerinden D8 |
| Kısa bacak | GND |

## Not

LCD ekranda yazı çıkmazsa kontrast potansiyometresini kontrol edin ve I2C adresini `0x27` / `0x3F` olarak deneyin.
