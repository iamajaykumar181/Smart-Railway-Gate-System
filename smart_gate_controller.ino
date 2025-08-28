#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>
#include <SPI.h>
#include <MFRC522.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

// RFID
#define SS_PIN 5
MFRC522 mfrc522(SS_PIN, -1);

// RGB LED + Buzzer
#define RED_LED    25
#define GREEN_LED  26
#define BLUE_LED   27
#define BUZZER     14

// Servo
#define SERVO_PIN  13
Servo gate;

// Your RFID card UIDs
byte frontUID[4] = {0x57, 0x8D, 0x8B, 0x3F};
byte backUID[4]  = {0xB3, 0x52, 0x0F, 0xD8};

bool gateClosed = false;

void setup() {
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  gate.setPeriodHertz(50);
  gate.attach(SERVO_PIN);
  gate.write(0);  // Initially open

  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("System Ready");

  SPI.begin(18, 19, 23, 5);
  mfrc522.PCD_Init();
  delay(2000);
  lcd.clear();
}

void loop() {
  lcd.setCursor(0, 0);
  lcd.print("Scan RFID Tag");

  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  byte* uid = mfrc522.uid.uidByte;
  Serial.print("Card UID: ");
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    Serial.print(uid[i] < 0x10 ? "0" : "");
    Serial.print(uid[i], HEX); Serial.print(" ");
  }
  Serial.println();

  if (compareUID(uid, frontUID)) {
    if (!gateClosed) {
      lcd.clear();
      lcd.print("Train Front In");
      closeGate();
      gateClosed = true;
    }
  } else if (compareUID(uid, backUID)) {
    if (gateClosed) {
      lcd.clear();
      lcd.print("Train Back Out");
      openGate();
      gateClosed = false;
    }
  } else {
    lcd.clear();
    lcd.print("Unknown Card");
  }

  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
  delay(1000);
}

bool compareUID(byte *uid1, byte *uid2) {
  for (byte i = 0; i < 4; i++) {
    if (uid1[i] != uid2[i]) return false;
  }
  return true;
}

void closeGate() {
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(BLUE_LED, HIGH);
  digitalWrite(BUZZER, HIGH);
  lcd.setCursor(0, 1);
  lcd.print("Gate Closing...");
  for (int pos = 0; pos <= 90; pos++) {
    gate.write(pos);
    delay(15);
  }
  digitalWrite(BUZZER, LOW);
}

void openGate() {
  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BLUE_LED, HIGH);
  lcd.setCursor(0, 1);
  lcd.print("Gate Opening...");
  for (int pos = 90; pos >= 0; pos--) {
    gate.write(pos);
    delay(15);
  }
}