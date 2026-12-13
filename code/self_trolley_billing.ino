#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <MFRC522.h>
#include <LedControl.h>

#define RST_PIN 9
#define SS_PIN 10
#define DATA_IN 8
#define CLK 7
#define LOAD 6

MFRC522 mfrc522(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);
LedControl lc = LedControl(DATA_IN, CLK, LOAD, 1);

void setup() {
  Serial.begin(9600);
  lcd.begin();
  lcd.backlight();
  mfrc522.PCD_Init();
  lc.shutdown(0, false);
  lc.setIntensity(0, 8);
  lc.clearDisplay(0);
}

void loop() {
  if (!mfrc522.PICC_IsNewCardPresent()) {
    return;
  }
  if (!mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  String rfidTag = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    rfidTag += String(mfrc522.uid.uidByte[i] < 0x10 ? "0" : "");
    rfidTag += String(mfrc522.uid.uidByte[i], HEX);
  }
  rfidTag.toUpperCase();

  displayItemDetails(rfidTag);
  mfrc522.PICC_HaltA();
}

void displayItemDetails(String rfidTag) {
  String itemName = "Item";
  float itemPrice = 9.99;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Item: " + itemName);
  lcd.setCursor(0, 1);
  lcd.print("Price: $" + String(itemPrice, 2));

  update7SegmentDisplay(itemPrice);
}

void update7SegmentDisplay(float total) {
  int displayValue = (int)(total * 100);
  int digits[4];

  for (int i = 0; i < 4; i++) {
    digits[i] = displayValue % 10;
    displayValue /= 10;
  }

  for (int i = 0; i < 4; i++) {
    lc.setDigit(0, i, digits[3 - i], false);
  }
}