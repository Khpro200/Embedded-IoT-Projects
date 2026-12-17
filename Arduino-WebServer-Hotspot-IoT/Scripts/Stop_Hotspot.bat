@echo off
title Stop Arduion Hotspot
color 0A

:: Check for Admin
net session >nul 2>&1
if %errorLevel% neq 0 (
    echo ERROR: Please Run this script as Administrator!
    echo Right Click -^> Run as Administrator
    pause
    exit /b
)

echo Stopping Hotspot....
netsh wlan stop hostednetwork
echo Hotspot Stopped
pause
