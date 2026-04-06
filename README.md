# Relay4Router ESP32 Project

## Features
- Auto-connect to WiFi using saved credentials (default: GavinAP / YDreams2021).
- If WiFi fails, starts AP 'WemosD1Mini_AP' (no password), stays indefinitely.
- Web UI at http://192.168.4.1 (AP) or device's IP (WiFi).
- Config SSID/Pass, intervals.
- Relay control (GPIO14, HIGH=ON).
- Internet check: gateway port 80 then 8.8.8.8.
- If no internet, retry then relay cycle.

## AP Mode Web Address
Connect to WiFi 'WemosD1Mini_AP', open `http://192.168.4.1`

## Serial Monitor
Open PlatformIO Serial Monitor for logs/IP/RSSI.

## Status Endpoints
- / : Settings + Retry WiFi link in AP.
- /status : WiFi/relay status.
- /retrywifi : Exit AP, retry saved WiFi.
- Save auto-reboots.

## Build/Upload
VSCode PlatformIO toolbar -> Build -> Upload.
