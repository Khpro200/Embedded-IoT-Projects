@echo off
title Arduino IoT Hotspot Setup
color 0A
echo ==========================================
echo    Arduino WebServer Hotspot Setup
echo ==========================================
echo.

:: Check for Admin
net session >nul 2>&1
if %errorLevel% neq 0 (
    echo ERROR: Please Run this script as Administrator!
    echo Right Click -^> Run as Administrator
    pause
    exit /b
)

echo [1/3] Setting up Hotspot: SSID=ArduinoIoT  Password=12345678
netsh wlan set hostednetwork mode=allow ssid=ArduinoIoT key=12345678

echo [2/3] Starting Hotspot...
netsh wlan start hostednetwork

echo.
echo [3/3] Getting Gateway IP...
echo ------------------------------------------
ipconfig/all
echo ------------------------------------------
echo.

echo Hotspot is READY!
echo Connect your phone to: ArduinoIoT  Pass: 12345678
echo.
echo IMPORTANT: Copy the IPv4 Address above and put it as 
echo Gateway in Proteus. Then set Arduino IP to .100
echo.
echo Example: If Gateway is 192.168.137.1
echo Then set ENC28J60 IP to: 192.168.137.100
echo.

pause
