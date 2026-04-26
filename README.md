# Smart RFID Attendance System

Welcome to the **Smart RFID Attendance System** project repository. This system is designed to automate attendance tracking using Radio Frequency Identification (RFID) technology.

## 1. Project Overview & Working Principle
This system allows users to "clock in" by tapping an RFID tag against a reader. It eliminates manual paperwork and reduces errors in attendance logging.

### How it Works
1.  **Inductive Coupling**: The RFID Reader (RC522) generates an electromagnetic field.
2.  **Data Transmission**: When a tag enters this field, it powers up and sends its unique ID (UID) to the reader.
3.  **Processing**: The microcontroller (Arduino or ESP32) receives the UID via the SPI protocol.
4.  **Logging**: 
    *   In the **Baseline** version, the system checks the ID against a local list and shows the result on an LCD.
    *   In the **Cloud** version, the system sends the ID to a web server via Wi-Fi for real-time digital logging.

---

## 2. Choose Your Version
We have provided three separate, detailed guides depending on your hardware and requirements:

| Version | Microcontroller | Connectivity | Best For | Guide Link |
| :--- | :--- | :--- | :--- | :--- |
| **Baseline** | Arduino Uno/Nano | Offline | Learning & Local Prototyping | [Baseline Guide](./GUIDE_BASELINE.md) |
| **IoT Cloud** | ESP32 | Wi-Fi | Real-time Remote Monitoring | [IoT Cloud Guide](./GUIDE_IOT_CLOUD.md) |
| **Advanced/Pro** | ESP32 | Wi-Fi + SD Card | Reliable Commercial-Grade Logging with LCD/RTC/Buzzer | [Advanced Guide](./GUIDE_ADVANCED.md) |

---

## 3. Extended Features
Once you have the basic system running, you can expand it with these features (many of which are already implemented in our **Advanced/Pro** version!):
*   **Google Sheets Integration**: Automatically sync your ESP32 data to a live spreadsheet.
*   **Database Backend**: Connect to a MySQL or Firebase database for a professional employee management portal.
*   **Deep Sleep Mode**: Optimize the ESP32 for battery power, allowing it to run for months on a single charge.
*   **Dual-Factor Authentication**: Add a keypad or fingerprint sensor for extra security.

## 4. Technical Constraints
*   **Voltage**: Always power the RFID RC522 module with **3.3V**. 5V will damage it.
*   **Library Requirements**: Ensure you have the `MFRC522` and `LiquidCrystal_I2C` libraries installed in your Arduino IDE.

---
*Created by [Your Name/Organization]*
