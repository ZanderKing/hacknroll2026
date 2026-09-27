# Assisted Living IoT Hub

Hack&Roll 2026 project — a hardware-based accessibility device that lets someone order household essentials with a single physical button, without navigating a smartphone or leaving home.

## The Problem

For many people with mobility or dexterity challenges, ordering everyday items online means fighting through complex mobile UIs. The Assisted Living IoT Hub removes that barrier: each pre-assigned button maps to a household essential (milk, bread, hygiene products, etc.). Press it and the order is placed.

## How It Works

1. **Input (Arduino Nano):** A 4x4 keypad and 16x2 LCD provide a simple physical interface.
2. **Transport (ESP8266):** The Nano forwards the selected key over serial; the ESP8266 connects to Wi-Fi and POSTs the request as JSON.
3. **Backend (Node.js):** An Express + Socket.IO server receives the request, logs it, and pushes it live to a web dashboard.
4. **Fulfilment:** The request maps to a product order, triggering direct-to-door delivery.

## Hardware

| Component | Role |
|-----------|------|
| Arduino Nano | Keypad + LCD interface, serial bridge |
| Espressif ESP8266 | Wi-Fi connectivity, HTTP client |
| 4x4 matrix keypad | Item selection |
| 16x2 LCD | User feedback |

## Software

- `Nano.ino` — keypad/LCD firmware and serial output.
- `ESP.ino` — ESP8266 Wi-Fi + HTTP JSON client.
- `server.js` — Express/Socket.IO backend that receives and broadcasts orders.
- `index.html` — live dashboard showing incoming requests.

## Setup

1. In `ESP.ino`, set `ssid`, `password`, and `serverUrl` for your network/server.
2. Flash `Nano.ino` to the Arduino Nano and `ESP.ino` to the ESP8266.
3. Install and run the backend:

   ```bash
   npm install
   npm start
   ```

4. Open `index.html` (or the served dashboard) to watch requests arrive.

## Built With

- **Hardware:** ESP8266, Arduino Nano
- **Connectivity:** Wi-Fi
- **Backend:** Node.js, Express, Socket.IO
