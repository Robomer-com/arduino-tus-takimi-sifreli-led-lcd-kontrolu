/*
  Proje: 4x4 Membran Tuş Takımı Test Kodu
  Platform: Arduino UNO
  Hazırlayan: Robomer
*/

#include <Keypad.h>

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

void setup() {
  Serial.begin(9600);
  Serial.println("Keypad test basladi. Bir tusa basin.");
}

void loop() {
  char key = keypad.getKey();

  if (key) {
    Serial.print("Basilan tus: ");
    Serial.println(key);
  }
}
