# IoT-Water-Refill-Monitoring-System (Version 1.0)

A low-cost IoT-based water monitoring system that detects low water levels in a water container and automatically alerts users through wireless communication, LCD display, buzzer notifications, and Telegram messages.

## Project Overview

The **Smart Water Refill Alert System** continuously monitors water levels using a float switch connected to an ESP32.

When the water level becomes low:

* **ESP32** detects the condition.

* **HC-12** wirelessly transmits the alert.

* **Arduino Nano** receives the alert.

* **16×2 LCD** displays a refill warning.

* **Active Buzzer** generates an audible alarm.

* **Telegram Bot** sends notifications and reminders to the user's mobile phone.

## Features

* ✅ Water Level Detection

* ✅ Wireless HC-12 Communication (433 MHz)

* ✅ 16×2 I2C LCD Alert Display

* ✅ Audible Buzzer Alarm

* ✅ Instant Telegram Notifications

* ✅ Timed Reminder Notifications

* ✅ Automatic Reset After Refill

* ✅ Low Cost & Easy to Build

## System Architecture

**Figure 1:** Overall System Architecture

## Hardware Connection Diagram

**Figure 2:** Detailed Hardware Connections

## System Workflow

**Figure 3:** System Flowchart

## Communication Sequence

**Figure 4:** Communication Flow Between Components

## Components Used

| Component | Quantity | 
| ----- | ----- | 
| ESP32 DevKit V1 | 1 | 
| Arduino Nano | 1 | 
| HC-12 Wireless Module | 2 | 
| Float Switch | 1 | 
| 16×2 I2C LCD | 1 | 
| Active Buzzer | 1 | 
| Breadboard | 1 | 
| Jumper Wires | Multiple | 

## Pin Connections

### ESP32 Side (Transmitter)

#### Float Switch

```
Float Switch Terminal 1 → GPIO4
Float Switch Terminal 2 → GND

```

#### HC-12 Module

```
GPIO18 → HC12 RXD
GPIO19 ← HC12 TXD
3.3V   → HC12 VCC
GND    → HC12 GND

```

**Working UART Configuration:**

```
HC12.begin(9600, SERIAL_8N1, 19, 18);

```

### Arduino Nano Side (Receiver)

#### HC-12 Module

```
D2  ← HC12 TXD
D3  → HC12 RXD
5V  → HC12 VCC
GND → HC12 GND

```

#### 16×2 I2C LCD

```
A4  → SDA
A5  → SCL
5V  → VCC
GND → GND

```

#### Active Buzzer

```
D8  → Positive (+)
GND → Negative (-)

```

## How It Works

### 1. Normal State

When sufficient water is available:

```
LCD Display:
WATER REFILL ALERT SYSTEM  (Scrolling)

```

* LCD scrolls the project title.

* Buzzer remains OFF.

* No Telegram messages are sent.

### 2. Low Water State

When the float switch detects low water:

* **ESP32** transmits `CAN-01,LOW` via HC-12 and triggers a Telegram alert.

* **Arduino Nano** receives `CAN-01,LOW` and updates the display and buzzer.

```
LCD Display:
CAN-01
REFILL WATER

```

```
Buzzer Pattern:
ON  → 3 Seconds
OFF → 1 Second
(Repeats 5 Times)

```

```
Telegram Alert:
WATER LEVEL ALERT!
Device: CAN-01
Status: LOW WATER
Please refill water container.

```

### 3. Reminder Logic

If the water level remains low:

```
Reminder #1    → After 1 Minute
Reminder #2    → After 2 Minutes
Final Reminder → After 3 Minutes

```

After the final reminder, the system waits for a refill without sending additional spam notifications.

### 4. Refill Condition

When the container is refilled:

* **ESP32** detects normal water level and sends `CAN-01,OK`.

* **LCD** returns to `WATER REFILL ALERT SYSTEM` (scrolling).

* All reminder timers reset automatically.

## Software Flow

```
START
  │
  ▼
Read Float Switch
  │
  ├──► [Water Available?] ── YES ──► LCD Scroll ──► Continue Monitoring
  │
  NO
  │
  ▼
Low Water Detected
  │
  ▼
Send HC-12 Alert (CAN-01,LOW)
  │
  ▼
Send Telegram Alert
  │
  ▼
Update LCD & Activate Buzzer (5 Cycles)
  │
  ▼
Send Reminders (1 min → 2 min → 3 min)
  │
  ▼
Wait For Refill ──► Reset System

```

## Testing Performed

| Stage | Status | 
| ----- | ----- | 
| ESP32 Testing | ✅ Passed | 
| HC-12 Communication | ✅ Passed | 
| Buzzer Testing | ✅ Passed | 
| Telegram Testing | ✅ Passed | 
| Float Switch Testing | ✅ Passed | 
| LCD Testing | ✅ Passed | 
| Full Integration | ✅ Passed | 

## Challenges Faced

* ESP32 board package installation issues

* CP2102 USB-to-UART driver configuration

* HC-12 UART pin mapping & baud rate debugging

* Telegram Bot API & Wi-Fi SSL certificate setup

* Float switch debounce and state verification

## Version 1 Achievements

* ✅ Wireless Water Monitoring

* ✅ Telegram Integration

* ✅ HC-12 Long-Range RF Communication

* ✅ LCD Display System

* ✅ Buzzer Alert System

* ✅ Timed Reminder Notification System

* ✅ Complete Working Prototype

## Future Improvements (Version 2)

* Multiple Water Containers Support (`CAN-01`, `CAN-02`, etc.)

* Percentage-Based Water Level Monitoring (Ultrasonic / Capacitive)

* Li-Ion Battery Backup & Deep Sleep Power Saving

* Dedicated Mobile Application

* Cloud Dashboard & Water Consumption Analytics

* MQTT / Home Assistant Integration

## Repository Structure

```
Smart-Water-Refill-Alert-System/
│
├── README.md
│
├── ESP32_Transmitter/
│   └── ESP32_Transmitter.ino
│
├── Nano_Receiver/
│   └── Nano_Receiver.ino
│
├── images/
│   ├── system_architecture.png
│   ├── hardware_connections.png
│   ├── system_workflow.png
│   └── sequence_diagram.png
│
└── docs/
    └── Project_Report_V1.pdf

```

## Conclusion

The **Smart Water Refill Alert System Version 1.0** successfully demonstrates a complete IoT-based refill alert solution. By combining an ESP32, HC-12 wireless communication, Arduino Nano, LCD display, buzzer alerts, and Telegram notifications, the system provides a reliable and scalable water monitoring solution suitable for homes, offices, and educational demonstrations.

## Author

**Jayanth K**

*Version 1.0*