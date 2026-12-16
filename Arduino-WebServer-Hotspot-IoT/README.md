# Arduino Web Server via Laptop Hotspot 📱#
### Control Arduino from your REAL Phone without Internet using Proteus###

##This project runs a web server on Arduino UNO with ENC28J60 Ethernet module.##
You can access the web page from your phone by connecting to a Hotspot created from your PC.

###1. Hardware Requirements###
- **Arduino UNO**
- **ENC28J60 Ethernet Module**
- **LM35 Temperature Sensor**
- **3x LEDs + 220Ω Resistors**
- **Android Phone**

###2. Wiring Diagram###
ENC28J60 to Arduino UNO
| ENC28J60 Pin | Arduino UNO Pin |
| --- | --- |
| SCK | D13 |
| SO / MISO | D12 |
| SI / MOSI | D11 |
| CS | D10 |
| VCC | 3.3V |
| GND | GND |

**Other Components**
- **LM35 VOUT** -> `A0`
- **LED1** -> `D7` with 220Ω
- **LED2** -> `D6` with 220Ω
- **LED3** -> `D5` with 220Ω

###3. Setup Steps###

####Step 1: Start the Hotspot####
1.  Right-click `Run_Hotspot.bat` and select `Run as Administrator`.
2.  The script will list all network adapters on your PC.
3.  Find the adapter name: `Microsoft Hosted Network Virtual Adapter` or `Local Area Connection* X`
4.  **IMPORTANT: Find the Adapter Number**  
    The script starts counting from `0`. 
    Example output:
[0] Ethernet
    [1] Wi-Fi  
    [2] Local Area Connection* 12  <- This is the Hotspot Adapter
    Copy the number of the Hotspot adapter. In this example it is `2`. 
5.  Copy the `IPv4 Address` of that adapter. This will be your `Gateway`.  
    Example: If IPv4 = `192.168.137.1` then Gateway = `192.168.137.1`

####Step 2: Edit Arduino Code `Server.ino`####
Open `Server.ino` in Arduino IDE and change the network settings:
```cpp
byte ip[]      = {192, 168, 137, 100}; // Give Arduino a static IP. Only change last number
byte gateway[] = {192, 168, 137, 1};   // This must be the same as PC Hotspot IPv4 from Step 1
byte subnet[]  = {255, 255, 255, 0};
'''
*Note*: The Arduino IP must be in the same network as the Gateway, but with a different last number.  
Example: Gateway `192.168.137.1` -> Arduino `192.168.137.100`

Compile and Upload the code to Arduino using Arduino IDE.

####Step 3: Set Static IP on Your Phone####
Because DHCP is not running, you must set IP manually:
1.  Connect your phone to the PC Hotspot.
2.  Go to `WiFi Settings > Advanced > IP Settings > Static`
3.  *IP Address*: `192.168.137.50` // Any number except 1 and 100
4.  *Gateway*: `192.168.137.1` // Same as PC IPv4
5.  *DNS*: `192.168.137.1`

####Step 4: Access the Web Page####
1.  Make sure Arduino and ENC28J60 are powered on.
2.  Open browser on your phone.
3.  Type: `http://192.168.137.100`
4.  The web page will show LM35 temperature and LED control.

###4. Important Notes####
- *DHCP is OFF*: All devices must use Static IP.
- *Firewall*: Turn off Windows Firewall or allow the network as "Private".
- *Adapter Number*: Starts counting from `0`.

###5. Troubleshooting####
**Problem**	**Solution**
Cannot open web page	Check that PC, Arduino, and Phone are all on `192.168.137.x` network
Arduino not responding	Check SPI wiring and CS pin = D10
Hotspot not starting	Run `netsh wlan start hostednetwork` manually as Administrator
