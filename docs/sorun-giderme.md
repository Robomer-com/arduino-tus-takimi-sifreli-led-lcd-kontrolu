# Sorun Giderme - Tuş Takımı Şifre ile LED + LCD Kontrolü

## LCD ekranda yazı çıkmıyor

- LCD VCC ve GND bağlantılarını kontrol edin.
- SDA bağlantısının A4, SCL bağlantısının A5 pininde olduğundan emin olun.
- LCD arkasındaki kontrast potansiyometresini çevirin.
- `i2c_scanner.ino` kodu ile LCD adresini kontrol edin.
- Kodda `0x27` yerine `0x3F` adresini deneyin.

## Tuş takımı yanlış karakter basıyor

- R1, R2, R3, R4 ve C1, C2, C3, C4 pin sırasını kontrol edin.
- Tuş takımının pin dizilimi modelden modele değişebilir.
- `keypad_test.ino` kodu ile tuşların doğru okunduğunu test edin.

## LED yanmıyor

- LED yönünü kontrol edin.
- Direnç üzerinden D8 pinine bağlandığından emin olun.
- Kısa bacağın GND hattına bağlı olduğunu kontrol edin.
- Şifrenin doğru girildiğinden ve `#` ile onaylandığından emin olun.
