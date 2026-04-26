/*
 * Advanced Smart RFID Attendance System (ESP32)
 * Features:
 * - RFID Scanning (MFRC522)
 * - LCD Display feedback (16x2 I2C)
 * - Buzzer feedback
 * - Offline Logging to SD Card
 * - Accurate timekeeping via RTC (DS3231)
 * - Cloud Synchronization via WiFi
 */

#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <RTClib.h>
#include <SD.h>
#include <WiFi.h>
#include <HTTPClient.h>

// --- Pin Definitions ---
// RFID MFRC522
#define SS_PIN 5
#define RST_PIN 22 // Alternate reset pin for clarity

// Buzzer
#define BUZZER_PIN 2

// SD Card
#define SD_CS_PIN 15

// Wi-Fi Credentials
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
const char* serverName = "http://your-server-url.com/api/attendance";

// Objects
MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2); // Change 0x27 if your LCD address is different
RTC_DS3231 rtc;

void setup() {
  Serial.begin(115200);
  SPI.begin();
  
  // Initialize Buzzer
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  
  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("System Starting");
  
  // Initialize RTC
  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC");
    lcd.setCursor(0, 1);
    lcd.print("RTC Error");
    while (1);
  }
  if (rtc.lostPower()) {
    Serial.println("RTC lost power, setting time!");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  // Initialize SD Card
  if (!SD.begin(SD_CS_PIN)) {
    Serial.println("SD Card initialization failed!");
    lcd.setCursor(0, 1);
    lcd.print("SD Error");
    delay(2000);
  } else {
    Serial.println("SD Card initialized.");
  }

  // Initialize RFID
  rfid.PCD_Init();
  
  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Connecting WiFi");
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  lcd.clear();
  if (WiFi.status() == WL_CONNECTED) {
    lcd.print("WiFi Connected!");
  } else {
    lcd.print("WiFi Failed!");
    lcd.setCursor(0, 1);
    lcd.print("Offline Mode");
  }
  delay(2000);
  
  lcd.clear();
  lcd.print("Ready to Scan");
}

void loop() {
  // Look for new cards
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial())
    return;

  // Read UID
  String tagID = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    tagID += String(rfid.uid.uidByte[i] < 0x10 ? "0" : "");
    tagID += String(rfid.uid.uidByte[i], HEX);
  }
  tagID.toUpperCase();
  
  // Get Timestamp
  DateTime now = rtc.now();
  String timestamp = String(now.year(), DEC) + "-" + String(now.month(), DEC) + "-" + String(now.day(), DEC) + " " + 
                     String(now.hour(), DEC) + ":" + String(now.minute(), DEC) + ":" + String(now.second(), DEC);

  Serial.println("Card Scanned: " + tagID + " at " + timestamp);
  
  // Provide Feedback
  beep(1);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Scanned:");
  lcd.setCursor(0, 1);
  lcd.print(tagID);
  
  // Log locally to SD Card
  logToSD(tagID, timestamp);

  // Upload to Cloud
  if (WiFi.status() == WL_CONNECTED) {
    lcd.clear();
    lcd.print("Syncing...");
    bool success = uploadToCloud(tagID, timestamp);
    lcd.clear();
    if(success) {
      lcd.print("Sync Success!");
      beep(2);
    } else {
      lcd.print("Sync Failed");
      beep(3);
    }
  } else {
    // Offline mode, already logged to SD
    lcd.clear();
    lcd.print("Logged Offline");
  }
  
  delay(2000);
  lcd.clear();
  lcd.print("Ready to Scan");

  // Halt PICC
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}

void beep(int count) {
  for(int i = 0; i < count; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(100);
    digitalWrite(BUZZER_PIN, LOW);
    delay(100);
  }
}

void logToSD(String uid, String time) {
  File logFile = SD.open("/attendance.csv", FILE_APPEND);
  if (logFile) {
    logFile.print(uid);
    logFile.print(",");
    logFile.println(time);
    logFile.close();
    Serial.println("Logged to SD Card");
  } else {
    Serial.println("Failed to open file for appending");
  }
}

bool uploadToCloud(String uid, String time) {
  HTTPClient http;
  String fullUrl = String(serverName) + "?rfid=" + uid + "&time=" + time;
  http.begin(fullUrl);
  int httpResponseCode = http.GET();
  http.end();
  
  if (httpResponseCode > 0) {
    return true;
  }
  return false;
}
