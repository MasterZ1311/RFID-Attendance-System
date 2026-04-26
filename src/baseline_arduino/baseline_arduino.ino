/*
 * Project: Baseline RFID Attendance System (Arduino)
 * Version: 1.0
 * 
 * Required Libraries:
 * - SPI (Built-in)
 * - MFRC522
 * - LiquidCrystal_I2C
 */

#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Pins for RFID RC522
#define RST_PIN         9          
#define SS_PIN          10         
// Pin for Buzzer
#define BUZZER_PIN      8

MFRC522 mfrc522(SS_PIN, RST_PIN);  
LiquidCrystal_I2C lcd(0x27, 16, 2); 

// REPLACE with your card's UID (Found using "DumpInfo" example)
byte authorizedUID[4] = {0xDE, 0xAD, 0xBE, 0xEF}; 

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();
  
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  lcd.init();           
  lcd.backlight();
  displayMessage("System Ready", "Scan Card...");
}

void loop() {
  // Look for new cards
  if ( ! mfrc522.PICC_IsNewCardPresent() || ! mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  // Beep on detection
  digitalWrite(BUZZER_PIN, HIGH); delay(100); digitalWrite(BUZZER_PIN, LOW);

  if (checkUID(mfrc522.uid.uidByte, mfrc522.uid.size)) {
    displayMessage("Access Granted", "Welcome!");
    successBeep();
  } else {
    displayMessage("Access Denied", "Unregistered");
    errorBeep();
  }

  delay(3000); // Wait 3 seconds
  displayMessage("System Ready", "Scan Card...");
  
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
}

bool checkUID(byte *uid, byte size) {
  for (byte i = 0; i < 4; i++) {
    if (uid[i] != authorizedUID[i]) return false;
  }
  return true;
}

void displayMessage(const char* l1, const char* l2) {
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print(l1);
  lcd.setCursor(0, 1); lcd.print(l2);
}

void successBeep() {
  digitalWrite(BUZZER_PIN, HIGH); delay(500); digitalWrite(BUZZER_PIN, LOW);
}

void errorBeep() {
  for(int i=0; i<2; i++) {
    digitalWrite(BUZZER_PIN, HIGH); delay(100); digitalWrite(BUZZER_PIN, LOW); delay(100);
  }
}
