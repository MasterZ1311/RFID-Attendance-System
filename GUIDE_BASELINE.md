# Guide: Baseline RFID Attendance System (Arduino)

This guide covers the **Baseline** version of the project, which works offline and provides instant visual and audio feedback.

## 1. Bill of Materials (BOM)
| Component | Quantity | Role |
| :--- | :--- | :--- |
| **Arduino Uno** | 1 | The "Brain" - processes the RFID data and controls the LCD. |
| **MFRC522 RFID Module** | 1 | The "Sensor" - reads the unique ID from tags/cards. |
| **16x2 I2C LCD Display** | 1 | The "Screen" - displays "Welcome" or "Access Denied" messages. |
| **Active Buzzer** | 1 | The "Alarm" - emits a beep sound when a card is scanned. |
| **RFID Tags/Cards** | 2+ | The "Key" - carried by the users to mark attendance. |
| **Jumper Wires** | 10+ | The "Wires" - connects all components together. |

## 2. Pin Connection Map
Connect your components exactly as shown in this table.

| Arduino Pin | Component | Component Pin |
| :--- | :--- | :--- |
| **3.3V** | RC522 Reader | **3.3V** |
| **GND** | RC522 Reader | **GND** |
| **D9** | RC522 Reader | **RST** |
| **D10** | RC522 Reader | **SDA (SS)** |
| **D11** | RC522 Reader | **MOSI** |
| **D12** | RC522 Reader | **MISO** |
| **D13** | RC522 Reader | **SCK** |
| **5V** | I2C LCD | **VCC** |
| **GND** | I2C LCD | **GND** |
| **A4** | I2C LCD | **SDA** |
| **A5** | I2C LCD | **SCL** |
| **D8** | Buzzer | **Positive (+)** |
| **GND** | Buzzer | **Negative (-)** |

## 3. Setup Instructions
1.  **Hardware Assembly**: Follow the Pin Connection Map above to wire your components. Use a breadboard for easier connections.
2.  **Library Installation**:
    *   Open Arduino IDE.
    *   Go to **Sketch** -> **Include Library** -> **Manage Libraries**.
    *   Search for and install `MFRC522` by GithubCommunity.
    *   Search for and install `LiquidCrystal I2C` by Frank de Brabander.
3.  **Code Upload**:
    *   Open the source code file: `src/baseline_arduino/baseline_arduino.ino`.
    *   Connect your Arduino to your computer.
    *   Select the correct **Board** and **Port** in the Tools menu.
    *   Click **Upload**.

## 4. How to Use
1.  Once uploaded, the LCD will display "System Ready".
2.  Bring an RFID tag near the reader.
3.  The buzzer will beep.
4.  If the tag's ID matches the code's `authorizedUID`, the LCD will say "Welcome!". Otherwise, it will say "Unregistered".

---
[Return to Main README](./README.md)
