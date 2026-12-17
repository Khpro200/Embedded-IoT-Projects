# Arduino Web Server via Laptop Hotspot 
### Control Arduino from your REAL Phone without Internet using Proteus

This project runs a web server on an **Arduino UNO** with an **ENC28J60 Ethernet module**.  
You can access the web page from your phone by connecting to a hotspot created from your PC ”without needing an internet connection.

---

## 1. Hardware Requirements

* **Arduino UNO**
* **ENC28J60 Ethernet Module**
* **LM35 Temperature Sensor**
* **3x LEDs** + **220Î© Resistors**
* **Android Phone**

---

## 2. Wiring Diagram

![Schematc](Image/Schematic.jpg)

### ENC28J60 to Arduino UNO

| ENC28J60 Pin | Arduino UNO Pin |
| :--- | :--- |
| **SCK** | `D13` |
| **SO / MISO** | `D12` |
| **SI / MOSI** | `D11` |
| **CS** | `D10` |
| **VCC** | `3.3V` |
| **GND** | `GND` |


### Other Components

* **LM35 VOUT** -> `A0`
* **LED1** -> `D7` (with `220Î©` resistor)
* **LED2** -> `D6` (with `220Î©` resistor)
* **LED3** -> `D5` (with `220Î©` resistor)

---

## 3. Setup Steps

### Step 1: Start the Hotspot

1. Right-click `Run_Hotspot.bat` and select **Run as Administrator**.
2. The script will list all network adapters on your PC.
3. Look for the adapter name: `Microsoft Hosted Network Virtual Adapter` or `Local Area Connection* X`.
4. **IMPORTANT â€” Find the Adapter Number:**  
   The script starts counting from `0`.  
   Example output:
   ```text
   Ethernet
       -
       -
   Wi-Fi
       -
       -
   Local Area Connection* 12  <- This is the Hotspot Adapter
       -
       -
   ```
   Copy the number of the hotspot adapter (in this example, it is `2`).
5. Copy the **IPv4 Address** of that adapter. This will be your **Gateway**.  
   *Example:* If `IPv4 = 192.168.137.17`, then `Gateway = 192.168.137.1`.

### Step 2: Edit Arduino Code (`Server.ino`)

Open `Server.ino` in the Arduino IDE and update the network settings:

```cpp
//Network sittings
static byte mymac[] = {0xDE,0xAD,0xBE,0xEF,0xFE,0xED};
static byte myip[]  = {169,254,132,100}; //Static IP for Arduino (change only the last octet)
static byte gwip[]  = {169,254,132,1};   //Must match the PC Hotspot IPv4 from Step 1
```

> **Note:** The Arduino IP must be on the same subnet as the Gateway, with a unique last number.  
> *Example:* Gateway `192.168.137.1` -> Arduino `192.168.137.100`.

Compile and upload the sketch to the Arduino using the Arduino IDE (or load the compiled `.hex` file into Proteus if simulating).

### Step 3: Set Static IP on Your Phone

Since DHCP is not running, configure the IP manually on your phone:

1. Connect your phone to the PC Hotspot.
2. Go to **Wi-Fi Settings > Advanced > IP Settings > Static**.
3. **IP Address:** `192.168.137.50` *(any unused address on the subnet except `.1` and `.100`)*
4. **Gateway:** `192.168.137.1` *(same as PC IPv4)*
5. **DNS:** `192.168.137.1`

### Step 4: Access the Web Page

1. Ensure the Arduino and ENC28J60 (or Proteus simulation) are powered and running.
2. Open the browser on your phone.
3. Navigate to: `http://192.168.137.100`
4. The web interface will display the LM35 temperature reading and provide controls for the LEDs.

---

## 4. Important Notes

* **DHCP is OFF:** Every device on the network must use a static IP address.
* **Firewall:** Temporarily disable Windows Firewall or set the network profile to **Private** so packets aren't blocked.
* **Adapter Indexing:** Adapter numbering starts from `0`.

---

## 5. Troubleshooting

| Problem | Solution |
| :--- | :--- |
| **Cannot open web page** | Verify that the PC, Arduino/Proteus, and phone are all on the `192.168.137.x` subnet. |
| **Arduino not responding** | Check SPI connections (`SCK`, `MISO`, `MOSI`, `CS`) and confirm `CS` is set to `D10`. |
| **Hotspot not starting** | Run `netsh wlan start hostednetwork` manually in Command Prompt as Administrator. |
