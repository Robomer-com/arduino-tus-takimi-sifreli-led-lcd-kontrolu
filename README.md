# Arduino ile Tuş Takımı Şifreli LED + LCD Kontrolü

Bu projede Arduino UNO, 4x4 membran tuş takımı, I2C 16x2 LCD ekran ve LED kullanılarak basit bir şifre kontrol sistemi yapılır.

Doğru şifre girildiğinde LED yanar ve LCD ekranda başarılı giriş mesajı gösterilir. Yanlış şifre girildiğinde LED yanmaz ve LCD ekranda giriş reddedildi mesajı gösterilir.

---

## Proje Görseli

![Tuş Takımı Şifre ile LED LCD Kontrolü](images/proje-gorseli.jpg)

---

## Bu Projede Ne Öğrenilir?

- 4x4 membran tuş takımı bağlantısı
- `Keypad` kütüphanesi kullanımı
- Arduino ile şifre kontrolü
- I2C LCD ekran kullanımı
- `#` ile şifre onaylama
- `*` ile giriş temizleme
- Doğru / yanlış giriş mantığı
- LED ile görsel uyarı verme

---

## Gerekli Malzemeler

## Gerekli Malzemeler


| Malzeme | Adet | Açıklama | Ürün Linki | Blog Linki |
|---|---:|---|---|---|
| Arduino UNO R3 Klon | 1 | Ana kontrol kartı | [Ürün](https://robomer.com/arduino-uno-r3-klon-usb-kablo-hediyeli-usb-chip-ch340) | [Arduino UNO R3 Klon Nedir?](https://robomer.com/blog/arduino-uno-r3-nedir) |
| 4x4 Membran Tuş Takımı | 1 | Şifre girişi için kullanılır | [Ürün](https://robomer.com/membran-tus-takimi-4x4-16-tuslu) | [4x4 Membran Tuş Takımı Nedir?](https://robomer.com/blog/4x4-membran-tus-takimi-nedir-arduino-ile-keypad-kullanimi) |
| LED | 1 | Doğru kart okutulduğunda yanar | [Ürün](https://robomer.com/5mm-kirmizi-led-10-adet) 
| 1K Direnç | 1 | LED akımını sınırlandırır | [Ürün](https://robomer.com/1-4w-1k-direnc-paketi---10-adet) 
| Breadboard | 1 | Devreyi lehim yapmadan kurmak için kullanılır | [Ürün](https://robomer.com/orta-boy-breadboard-400-pin) 
| Jumper Kablo | Birkaç adet | Arduino, RC522 modül, LED ve breadboard bağlantıları için kullanılır | [Ürün](https://robomer.com/40-adet-erkek-disi-jumper-kablo-20cm) 





| 4x4 Membran Tuş Takımı | 1 | Şifre girişi için kullanılır | [Blog](https://robomer.com/blog/4x4-membran-tus-takimi-nedir-arduino-ile-keypad-kullanimi) |
| I2C 16x2 LCD Ekran | 1 | Sistem mesajlarını gösterir | [Blog](https://robomer.com/blog/i2c-16x2-lcd-ekran-nedir-arduino-ile-i2c-lcd-ekran-kullanimi) |
| LED | 1 | Doğru şifre göstergesi | [Ürün](https://robomer.com/5mm-kirmizi-led-10-adet) |
| 1K Direnç | 1 | LED akımını sınırlandırır | [Ürün](https://robomer.com/1-4w-1k-direnc-paketi---10-adet) |
| Breadboard | 1 | Devre kurulum alanı | [Ürün](https://robomer.com/orta-boy-breadboard-400-pin) |
| Jumper Kablo | Birkaç adet | Bağlantılar için | [Ürün](https://robomer.com/40-adet-erkek-disi-jumper-kablo-20cm) |

---

## Devre Bağlantısı

### 4x4 Tuş Takımı

| Keypad Pini | Arduino UNO |
|---|---|
| R1 | A0 |
| R2 | A1 |
| R3 | A2 |
| R4 | A3 |
| C1 | D2 |
| C2 | D3 |
| C3 | D4 |
| C4 | D5 |

### I2C LCD Ekran

| LCD Pini | Arduino UNO |
|---|---|
| VCC | 5V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

### LED Bağlantısı

| LED | Arduino UNO |
|---|---|
| LED uzun bacak | 1K direnç üzerinden D8 |
| LED kısa bacak | GND |

---

## Devre Şeması

![Tuş Takımı LED LCD Devre Şeması](images/devre-semasi.jpg)

---

## Arduino Kodları

| Dosya | Açıklama |
|---|---|
| `src/tus_takimi_sifreli_led_lcd_kontrolu/tus_takimi_sifreli_led_lcd_kontrolu.ino` | Şifre kontrolü, LCD mesajları ve LED kontrolü ana kodudur. |
| `examples/keypad_test/keypad_test.ino` | Tuş takımındaki tuşların doğru okunduğunu test eder. |
| `examples/i2c_scanner/i2c_scanner.ino` | I2C LCD ekranın adresini bulmak için kullanılır. |

---

## Varsayılan Şifre

Varsayılan şifre:

```text
1234
```

Şifreyi değiştirmek için ana kodda şu satırı düzenleyin:

```cpp
const String correctPassword = "1234";
```

---

## Kullanım

- Şifre rakamlarını tuş takımından girin.
- `#` tuşuna basarak şifreyi onaylayın.
- `*` tuşuna basarak girişi temizleyin.
- Şifre doğruysa LED 3 saniye yanar ve LCD ekranda başarı mesajı görünür.
- Şifre yanlışsa LED yanmaz ve LCD ekranda giriş reddedildi mesajı görünür.

---

## LCD Adresi

Kodda LCD adresi varsayılan olarak `0x27` seçilmiştir.

LCD çalışmazsa şu satırı:

```cpp
LiquidCrystal_I2C lcd(0x27, 16, 2);
```

şu şekilde değiştirmeyi deneyebilirsiniz:

```cpp
LiquidCrystal_I2C lcd(0x3F, 16, 2);
```

Adres bulmak için `examples/i2c_scanner/i2c_scanner.ino` dosyasını kullanabilirsiniz.

---

## Blog ve GitHub

- Blog: [https://robomer.com/blog/arduino-ile-tus-takimi-sifreli-led-ve-lcd-kontrolu](https://robomer.com/blog/arduino-ile-tus-takimi-sifreli-led-lcd-kontrolu)
- GitHub: [https://github.com/Robomer-com/arduino-tus-takimi-sifreli-led-lcd-kontrolu](https://github.com/Robomer-com/arduino-tus-takimi-sifreli-led-lcd-kontrolu)

---

## Robomer

Bu proje Robomer Gelişmiş Başlangıç Seti ile uygulanabilir:

[Robomer Gelişmiş Başlangıç Setini İncele](https://robomer.com/robomer-gelismis-baslangic-seti)
