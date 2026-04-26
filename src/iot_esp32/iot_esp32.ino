/*
 * Project: IoT Cloud RFID Attendance System (ESP32)
 * Version: 1.0
 * 
 * Required Libraries:
 * - WiFi (Built-in)
 * - HTTPClient (Built-in)
 * - MFRC522
 */

#include <WiFi.h>
#include <HTTPClient.h>
#include <SPI.h>
#include <MFRC522.h>

// Wi-Fi Config
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// API Endpoint
const char* serverName = "https://your-api-endpoint.com/log";

// Pins
#define RST_PIN         4          
#define SS_PIN          5         
#define BUZZER_PIN      15

MFRC522 mfrc522(SS_PIN, RST_PIN);

void setup() {
  Serial.begin(115200);
  SPI.begin();
  mfrc522.PCD_Init();
  
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) return;

  if ( ! mfrc522.PICC_IsNewCardPresent() || ! mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  // Get UID string
  String uid = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    uid += String(mfrc522.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();

  Serial.println("Card Scanned: " + uid);
  sendData(uid);

  delay(3000);
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
}

void sendData(String uid) {
  HTTPClient http;
  String url = String(serverName) + "?id=" + uid;
  
  http.begin(url);
  int httpCode = http.GET();
  
  if (httpCode > 0) {
    Serial.println("Cloud Log Success: " + String(httpCode));
    digitalWrite(BUZZER_PIN, HIGH); delay(300); digitalWrite(BUZZER_PIN, LOW);
  } else {
    Serial.println("Error on HTTP request");
  }
  http.end();
}
