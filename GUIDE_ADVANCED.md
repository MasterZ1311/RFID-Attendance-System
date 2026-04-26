# Advanced RFID Attendance System Guide

This guide walks you through building an **Advanced, Professional-Grade** attendance system using an ESP32. We will integrate multiple hardware enhancements into a single, comprehensive system rather than keeping them isolated.

## Included Enhancements
1. **ESP32 Microcontroller**: Serves as the core, providing processing and Wi-Fi capabilities.
2. **I2C LCD Display (16x2 or 20x4)**: Provides visual feedback to the user without needing to look at a serial monitor.
3. **Buzzer**: Gives audible confirmation (e.g., one beep for scanned, two for sync success, three for error).
4. **DS3231 RTC Module**: Keeps accurate, reliable time even if the system loses power or Wi-Fi.
5. **MicroSD Card Module**: Stores attendance logs locally in a CSV file as a robust offline backup.
6. **Wi-Fi & Cloud Sync**: Uploads the offline-saved timestamps and IDs directly to a web server or Google Sheets.

---

## 1. Hardware Requirements & Wiring

| Component | ESP32 Pin | Details / Notes |
| :--- | :--- | :--- |
| **RFID (MFRC522)** | | |
| SDA (SS) | GPIO 5 | |
| SCK | GPIO 18 | standard VSPI |
| MOSI | GPIO 23 | standard VSPI |
| MISO | GPIO 19 | standard VSPI |
| RST | GPIO 22 | |
| 3.3V / GND | 3.3V / GND | **Strictly 3.3V!** |
| | | |
| **I2C LCD Display** | | |
| SDA | GPIO 21 | Default I2C SDA |
| SCL | GPIO 22 | Default I2C SCL |
| VCC / GND | 5V / GND | LCD typically requires 5V |
| | | |
| **RTC (DS3231)** | | |
| SDA | GPIO 21 | Shared I2C Bus |
| SCL | GPIO 22 | Shared I2C Bus |
| VCC / GND | 3.3V / GND | |
| | | |
| **SD Card Module** | | |
| CS | GPIO 15 | |
| SCK | GPIO 18 | Shared VSPI Bus |
| MOSI | GPIO 23 | Shared VSPI Bus |
| MISO | GPIO 19 | Shared VSPI Bus |
| VCC / GND | 5V or 3.3V / GND | Check your specific SD module voltage |
| | | |
| **Active Buzzer** | | |
| Positive (+) | GPIO 2 | Digital Output |
| Negative (-) | GND | |

*(Note: The ESP32 supports multiple SPI devices on the same bus by using different CS (Chip Select) pins. We use GPIO 5 for the RFID and GPIO 15 for the SD Card. Both I2C devices also share the same SDA/SCL pins natively).*

---

## 2. Required Libraries

Install these libraries via the Arduino IDE Library Manager:
*   `MFRC522` by GithubCommunity
*   `LiquidCrystal I2C` by Frank de Brabander
*   `RTClib` by Adafruit
*   `SD` (Built-in to ESP32 core)
*   `WiFi` / `HTTPClient` (Built-in to ESP32 core)

---

## 3. The Source Code

The unified code can be found in `src/advanced_esp32/advanced_esp32.ino`. 

**Key Configuration Steps:**
1. Open the file in the Arduino IDE.
2. Update the Wi-Fi credentials (`ssid` and `password`).
3. Update the `serverName` with your backend endpoint or Google Apps Script URL.
4. Ensure the I2C address for your LCD is correct (usually `0x27` or `0x3F`).

---

## 4. How the System Works Together

1. **Initialization**: The system connects to the LCD, verifies the RTC is ticking, mounts the SD card, initializes the RFID, and connects to Wi-Fi.
2. **Waiting State**: The LCD prompts "Ready to Scan".
3. **Scan Event**: When an RFID tag is placed, the MFRC522 reads the UID.
4. **Timestamping**: The system queries the DS3231 RTC for the exact date and time.
5. **Local Backup**: The UID and timestamp are appended to `attendance.csv` on the SD card.
6. **Cloud Sync**: 
   * If Wi-Fi is connected, it attempts to push the data to the server via an HTTP GET request.
   * If successful, the buzzer double-beeps and the LCD shows success.
   * If offline, it alerts "Logged Offline" and single-beeps, knowing the data is safely on the SD card for later retrieval.
