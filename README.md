# Line Follower Robot  
**Arduino Nano | 3-Channel IR Sensor (TCRT5000) | L298N Motor Driver**  
_Erovoutika 4th Robolution Regional (CAR) Entry_

---

## Overview  
This project is a **line follower robot** designed for the **Erovoutika 4th Robolution Regional (CAR)**. It uses a **3-channel IR sensor** to detect the path, an **L298N motor driver** for motor control, and an **Arduino Nano** as the brain of the robot.  

The robot is designed to detect black lines on a white track (or vice versa), making real-time decisions to stay on course using **3-variable Karnaugh Mapping**.  

---

## Components  
- **Arduino Nano** – microcontroller unit  
- **L298N Motor Driver** – dual H-bridge driver for DC motors  
- **3-Channel IR Sensor (TCRT5000)** – left, center, right line detection  
- **2x DC Motors + Wheels** – drive system  
- **Robot Chassis** – 3d-printed structural frame  
- **Battery Pack** – power source 

---

## How It Works  
1. The **IR sensors** detect contrast between black (line) and white (background).  
2. Depending on which sensor is triggered:  
   - **Center = Forward**  
   - **Left = Turn Left**  
   - **Right = Turn Right**  
3. The **Arduino Nano** processes these signals and sends control commands to the **L298N motor driver**, which drives the motors accordingly.  

---

## Setup Instructions  
1. Assemble the hardware and connect components:  
   - Sensors → Arduino Nano digital pins  
   - Arduino → L298N Motor Driver inputs  
   - L298N → Motors + Power Supply
```cpp
// Pin assignments
const int l = 2, c = 3, r = 4;  // left, center, right
const int ena = 11, in1 = 10, in2 = 9;  // left motor
const int in3 = 8, in4 = 7, enb = 6;  // right motor
```
2. Open the Arduino IDE 2.3.6.  
3. Copy the code from the section below.
5. Select **Arduino Nano** as the board, then upload the code.
6. If uploading issues occur, go to **Tools > Processor** and select **ATmega328P (Old Bootloader)**.
7. 7. Place the robot on the track and test (electric tape works).  
