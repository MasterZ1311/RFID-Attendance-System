# Guide: IoT Cloud RFID Attendance System (ESP32)

This guide covers the **Cloud/IoT** version, which connects to Wi-Fi and sends attendance data to a remote server.

## 1. Bill of Materials (BOM)
| Component | Quantity | Role |
| :--- | :--- | :--- |
| **ESP32 Dev Board** | 1 | The "IoT Brain" - handles Wi-Fi connection and logic. |
| **MFRC522 RFID Module** | 1 | The "Sensor" - reads the unique ID from tags/cards. |
| **Active Buzzer** | 1 | The "Indicator" - beeps to confirm the data was sent to the cloud. |
| **RFID Tags/Cards** | 2+ | The "Key" - carried by users. |
| **Power Source** | 1 | USB cable or 5V Battery to power the ESP32. |

## 2. Pin Connection Map
**Note:** ESP32 uses 3.3V logic, which is perfect for the RFID module.

| ESP32 Pin | Component | Component Pin |
| :--- | :--- | :--- |
| **3.3V** | RC522 Reader | **3.3V** |
| **GND** | RC522 Reader | **GND** |
| **GPIO 4 (D4)** | RC522 Reader | **RST** |
| **GPIO 5 (D5)** | RC522 Reader | **SDA (SS)** |
| **GPIO 23 (D23)** | RC522 Reader | **MOSI** |
| **GPIO 19 (D19)** | RC522 Reader | **MISO** |
| **GPIO 18 (D18)** | RC522 Reader | **SCK** |
| **GPIO 15 (D15)** | Buzzer | **Positive (+)** |
| **GND** | Buzzer | **Negative (-)** |

## 3. Setup Instructions
1.  **Hardware Assembly**: Wire the components according to the table above.
2.  **Software Configuration**:
    *   Open `src/iot_esp32/iot_esp32.ino`.
    *   Change `YOUR_WIFI_SSID` and `YOUR_WIFI_PASSWORD` to your actual Wi-Fi details.
    *   Set the `serverName` to your web API or Google Script URL.
3.  **Library Installation**:
    *   Install the `MFRC522` library in Arduino IDE.
    *   (Wi-Fi and HTTP libraries are built into the ESP32 core).
4.  **Upload**:
    *   Select **DOIT ESP32 DEVKIT V1** as your board.
    *   Click **Upload**.

## 4. How to Use
1.  Open the **Serial Monitor** at 115200 baud to see the connection status.
2.  Once connected to Wi-Fi, scan a card.
3.  The ESP32 will read the UID and send an HTTP request to your server.
4.  A successful cloud log will be confirmed by a long beep.

---
[Return to Main README](./README.md)
