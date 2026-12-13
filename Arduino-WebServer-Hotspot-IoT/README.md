# Arduino Web Server via Laptop Hotspot 📱
### Control Arduino from your REAL Phone without Internet using Proteus

This project shows how to test an Arduino + ENC28J60 Web Server on your phone using a Windows Hotspot. No Router needed.

### 1. Hardware Used
- Arduino Uno / ATmega328P
- ENC28J60 Ethernet Module
- 3 LEDs + 220 Ohm Resistors
- LM35 Temperature Sensor

### 2. Circuit Connections
| ENC28J60 | Arduino |
| --- | --- |
| VCC | 5V |
| GND | GND |
| SCK | D13 |
| SO | D12 |
| SI | D11 |
| CS | D10 |
| LED1 | D5 |
| LED2 | D6 |
| LED3 | D7 |
| LM35 OUT | A0 |

### 3. Setup Steps - VERY IMPORTANT

#### Step 1: Create Windows Hotspot with CMD as Admin
1.  Open CMD as Administrator
2.  Run: `netsh wlan set hostednetwork mode=allow ssid=ArduinoIoT key=12345678`
3.  Run: `netsh wlan start hostednetwork`
4.  You will see "Hosted network started"

#### Step 2: Connect Phone to Hotspot
Connect your phone to WiFi `ArduinoIoT` password `12345678`

#### Step 3: Get Hotspot Adapter IP
1.  Run: `ipconfig /all`
2.  Find "Microsoft Hosted Network Virtual Adapter"
3.  Copy "IPv4 Address". Example: `192.168.137.1`
4.  This is your Gateway IP

#### Step 4: Setup Proteus
1.  Open Circuit in Proteus
2.  Double click Arduino -> Set Clock to 16MHz
3.  Double click ENC28J60 -> Set IP: `192.168.137.100`
4.  Set Gateway: `192.168.137.1` from Step 3
5.  Set Subnet: `255.255.255.0`

#### Step 5: Upload Code
1.  Compile the `.ino` file in Arduino IDE
2.  Get the `.hex` file
3.  Load the `.hex` file into Arduino in Proteus
4.  Run Simulation

#### Step 6: Test on Phone
Open Browser on Phone and go to: `http://192.168.137.100`
You should see 3 buttons to control LEDs and see Temperature.

### 4. Code Features
- Toggle 3 LEDs from Web Page
- Read Temperature from LM35
- Mobile Responsive UI
- Library: EtherCard

### 5. Notes
1.  DHCP does NOT work with hostednetwork. You MUST use Static IPs.
2.  If page doesn't load, disable Windows Firewall.
3.  If you use ATmega328P, don't forget 16MHz Crystal.

### Video Demo
[Add YouTube / LinkedIn Video Link Here]

### Author
Made for learning IoT without hardware.