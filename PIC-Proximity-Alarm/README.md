# Smart Proximity Alarm System - PIC16F627A

A parking sensor project using Ultrasonic Sensor SRF04 and PIC16F627A. 
The alarm beep frequency increases as an object gets closer within 30cm.

## 🎯 Features
- **Detection Range**: 0 - 30 cm
- **Variable Alarm**: Buzzer speed increases with proximity
- **Visual Indicator**: 2 LEDs for distance status
- **MCU**: PIC16F627A programmed in C using MPLAB
- **Driver**: BC547 Transistor for Buzzer + 1N4001 for protection

## 🛠️ Components Used
- `PIC16F627A` - Microcontroller
- `SRF04` - Ultrasonic Distance Sensor
- `Buzzer` - Active/Passive Buzzer
- `BC547` - NPN Transistor
- `1N4001` - Diode
- `LEDs x2` - Status Indicators
- `Resistors` - Biasing and current limiting

## 📁 Files in this Repo
| File | Description |
| --- | --- |
| `main.c` | Source Code for MPLAB |
| `Proximity_Alarm.pdsprj` | Proteus 8.13 Project File - Circuit + PCB |
| `images/Schematic.BMP` | Circuit Schematic |
| `images/PCB_3D.png` | 3D View of PCB with Components |
| `images/PCB_Tracks.png` | Top Layer Routing |


## ⚡ How It Works
1.  SRF04 sends ultrasonic pulse and measures echo time
2.  PIC16F627A calculates distance
3.  If distance < 30cm: Buzzer starts beeping
4.  The closer the object, the faster the beep + LEDs turn on

## 💻 How to Run
1.  Open `main.c` in MPLAB and compile
2.  Open `Proximity_Alarm.pdsprj` in Proteus 8.13 to simulate
3.  Load the .HEX file into PIC16F627A in Proteus

## 📸 Project Images

### Circuit Schematic
![Schematic](images/Schematic.png)

### PCB 3D View
![3D](images/PCB_3D.png)

### PCB Top Layer
![PCB](images/PCB_Tracks.png)

---
**Author**: Khalid Hassan
**Created**: Dec 2024  
**Updated**: Dec 2026
**Tools**: MPLAB, Proteus 8.13, PIC16F627A
