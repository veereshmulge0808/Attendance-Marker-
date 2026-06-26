# Smart Biometric Lab Attendance & PC Allocation System

This project is an ESP32-based biometric attendance and management system designed for computer laboratories. Using an optical fingerprint sensor, it allows administrators to enroll students, automatically allocate them a random available PC (out of 30), and mark their attendance upon entering the lab.

## 🚀 Features

* **Biometric Enrollment:** Register new students with a unique ID, Name, and USN (University Serial Number).
* **Smart PC Allocation:** Automatically assigns a random, unoccupied PC (from PC-1 to PC-30) to the student during enrollment.
* **Quick Verification/Login:** Scans a fingerprint to verify identity, display the assigned PC, and mark attendance.
* **Targeted Deletion:** Remove specific student records and free up their assigned PC for future users.
* **Database Reset:** Wipe all fingerprint data and reset all PC occupancies with a single command.
* **Interactive Serial Interface:** Easy-to-use menu system operated via the Arduino IDE Serial Monitor.

## 🛠️ Hardware Requirements

* **Microcontroller:** ESP32 Development Board
* **Biometric Sensor:** Optical Fingerprint Sensor (e.g., AS608 / R307)
* **Connectivity:** Jumper wires and breadboard
* **Power:** USB Cable for ESP32

### Pin Connections

| Fingerprint Sensor | ESP32 Pin | Notes |
| :--- | :--- | :--- |
| **VCC** | 3.3V or 5V | *Check your specific sensor's voltage requirements* |
| **GND** | GND | Ground |
| **TX** | GPIO 2 | Connected to ESP32 HardwareSerial RX |
| **RX** | GPIO 4 | Connected to ESP32 HardwareSerial TX |

## 💻 Software Requirements

* **Arduino IDE** (configured for ESP32 boards)
* **Library:** `Adafruit Fingerprint Sensor Library` (Install via Arduino Library Manager)

## ⚙️ How to Run and Use

1.  **Wiring:** Connect the fingerprint sensor to the ESP32 according to the pinout table above.
2.  **Upload:** Compile and upload the provided C++ code to your ESP32.
3.  **Monitor:** Open the **Serial Monitor** in the Arduino IDE. 
    * Set the baud rate to **115200**.
    * Set the line ending to **Newline** or **Both NL & CR**.
4.  **Menu Options:** Upon successful boot, the system will verify the sensor and display the main menu. Type the corresponding letter and press Enter:
    * `E` - **Enroll:** Prompts for an ID (1-127), Name, and USN. Follow the on-screen instructions to place and remove your finger.
    * `V` - **Verify/Login:** Prompts the user to place their finger on the sensor. Displays student details and assigned PC upon success.
    * `D` - **Delete:** Prompts for an ID to remove from the system, freeing up their PC.
    * `X` - **Delete All:** Clears the entire sensor database and resets all variables.

## ⚠️ Known Limitations & Future Scope

* **Volatile Memory:** Currently, the `studentName`, `studentUSN`, and `assignedPC` arrays are stored in the ESP32's RAM. If the ESP32 loses power or resets, the fingerprint templates will remain on the sensor, but the names and PC allocations will be lost.
* **Future Improvements:** * Store student names and USNs in the ESP32's non-volatile storage (SPIFFS, LittleFS, or EEPROM).
    * Integrate Wi-Fi capabilities to send attendance logs directly to a Google Sheet or web database.
    * Add an OLED or LCD display to remove the dependency on the Serial Monitor for the end-user.
