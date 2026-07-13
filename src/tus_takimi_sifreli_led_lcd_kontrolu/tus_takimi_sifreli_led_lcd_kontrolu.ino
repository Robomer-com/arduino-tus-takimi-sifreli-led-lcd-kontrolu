/*
  Proje: Tuş Takımı Şifre ile LED Kontrolü + I2C LCD
  Platform: Arduino UNO
  Hazırlayan: Robomer
  Web: https://robomer.com

  Açıklama:
  4x4 membran tuş takımından doğru şifre girildiğinde LED yanar.
  Yanlış şifre girildiğinde LED yanmaz.
  LCD ekranda sistem durumu, şifre girişi ve sonuç mesajları gösterilir.

  Kullanım:
  - Şifreyi girin.
  - # tuşu ile onaylayın.
  - * tuşu ile girişi temizleyin.

  Varsayılan şifre: 1234

  Bağlantılar:
  Keypad R1 -> A0
  Keypad R2 -> A1
  Keypad R3 -> A2
  Keypad R4 -> A3
  Keypad C1 -> D2
  Keypad C2 -> D3
  Keypad C3 -> D4
  Keypad C4 -> D5

  LED uzun bacak -> 1K direnç üzerinden D8
  LED kısa bacak -> GND

  I2C LCD VCC -> 5V
  I2C LCD GND -> GND
  I2C LCD SDA -> A4
  I2C LCD SCL -> A5

  Not:
  LCD ekran çalışmazsa 0x27 yerine 0x3F adresini deneyebilirsiniz.
*/

#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD adresi genellikle 0x27 olur.
// Ekran çalışmazsa 0x3F deneyebilirsiniz.
LiquidCrystal_I2C lcd(0x27, 16, 2);

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {A0, A1, A2, A3};
byte colPins[COLS] = {2, 3, 4, 5};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

const int ledPin = 8;
const String correctPassword = "1234";

String enteredPassword = "";

void setup() {
  Serial.begin(9600);

  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Robomer");
  lcd.setCursor(0, 1);
  lcd.print("Sifre Sistemi");
  delay(2000);

  showReadyScreen();

  Serial.println("Tus Takimi Sifre ile LED Kontrolu + LCD");
  Serial.println("Sifreyi girin ve # ile onaylayin.");
  Serial.println("* tusu girisi temizler.");
}

void loop() {
  char key = keypad.getKey();

  if (key) {
    Serial.print("Basilan tus: ");
    Serial.println(key);

    if (key == '*') {
      enteredPassword = "";
      digitalWrite(ledPin, LOW);

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Giris temiz");
      lcd.setCursor(0, 1);
      lcd.print("Tekrar girin");
      delay(1200);

      showReadyScreen();

      Serial.println("Giris temizlendi.");
    }
    else if (key == '#') {
      checkPassword();
    }
    else {
      if (enteredPassword.length() < 8) {
        enteredPassword += key;
      }

      showPasswordInput();

      Serial.print("Girilen karakter sayisi: ");
      Serial.println(enteredPassword.length());
    }
  }
}

void checkPassword() {
  digitalWrite(ledPin, LOW);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Kontrol");
  lcd.setCursor(0, 1);
  lcd.print("ediliyor...");
  delay(700);

  if (enteredPassword == correctPassword) {
    Serial.println("Dogru sifre. LED yaniyor.");

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Dogru sifre");
    lcd.setCursor(0, 1);
    lcd.print("Giris basarili");

    digitalWrite(ledPin, HIGH);
    delay(3000);
    digitalWrite(ledPin, LOW);
  }
  else {
    Serial.println("Yanlis sifre. LED yanmaz.");

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Yanlis sifre");
    lcd.setCursor(0, 1);
    lcd.print("Giris reddedildi");

    digitalWrite(ledPin, LOW);
    delay(2000);
  }

  enteredPassword = "";
  showReadyScreen();
}

void showReadyScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Sifre giriniz");
  lcd.setCursor(0, 1);
  lcd.print("# onay  * sil");
}

void showPasswordInput() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Sifre:");

  lcd.setCursor(0, 1);

  // Girilen karakterleri gizlemek için yıldız gösteriyoruz.
  for (int i = 0; i < enteredPassword.length(); i++) {
    lcd.print("*");
  }
}
