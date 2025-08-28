# Smart Railway Gate Control System using ESP32 & RFID

This embedded project uses an ESP32, RFID module, servo motor, LCD, RGB LED, and buzzer to simulate an intelligent railway gate system. It automatically closes and opens the gate based on the detection of train entry and exit using RFID cards.



## Features:

- Detects RFID cards to simulate train arrival (front UID) and departure (back UID)
- Automatically closes the gate when the train arrives and opens it after it leaves
- Displays real-time status on a 16x2 I2C LCD
- RGB LED indicates status: gate open, closed
- Buzzer alerts when the gate is closing
- Uses servo motor to simulate gate movement



## Hardware Requirements:

Components and Description

ESP32 Dev Board (Main controller)
MFRC522 RFID Module (To detect RFID tags)
RFID Tags (To represent train front and back)
16x2 I2C LCD (0x27) (To show system messages)
Servo Motor (To control gate movement)
RGB LED (To indicate status visually)
Buzzer (To provide an audible alert)
Jumper wires, Breadboard, Power supply (Standard connections)



## Libraries Used

- Wire.h – I2C communication for LCD
- LiquidCrystal_I2C.h – I2C LCD display control
- ESP32Servo.h – Servo control on ESP32
- SPI.h – SPI communication for RFID module
- MFRC522.h – RFID card reader control



## How It Works

1. On boot, the system initializes all modules (LCD, RFID, servo, RGB LED, buzzer).
2. The LCD displays "Scan RFID Tag".
3. When an RFID card is detected:
    - If *front UID* is detected (train arriving), the gate closes, and "Train Front In" is displayed.
    - If *back UID* is detected (train leaving), the gate opens, and "Train Back Out" is displayed.
    - If an *unknown card* is scanned, the system shows "Unknown Card".
4. Gate movement is controlled using a servo motor.
5. RGB LED and buzzer give visual and audio feedback.


## RFID Tags (UID Setup)

You can update the RFID tag UIDs in the code:
byte frontUID[4] = {0x57, 0x8D, 0x8B, 0x3F};  // Train front card
byte backUID[4]  = {0xB3, 0x52, 0x0F, 0xD8};  // Train back card