# Karting Traffic Light

Wireless traffic light for a karting track, built with ESP32 and a WS2812B LED matrix. Receives real-time signals from a remote server via WebSocket and displays countdown on a 16x16 RGB LED panel.

<!-- TODO: Add demo GIF here -->
<!-- ![demo](./assets/demo.gif) -->

## Hardware

Self-contained, portable, weatherproof unit:

```
┌───────────────────────────────────────────────────┐
│            Weatherproof Enclosure                 │
│                                                   │
│  ┌───────────────┐        ┌──────────────────┐    │
│  │  Car Battery  │  12V   │  DC-DC Converter │    │
│  │     12V       ├───────►│   12V → 5V       │    │
│  └───────────────┘        └────────┬─────────┘    │
│                                    │ 5V           │
│                       ┌────────────┼──────────┐   │
│                       │            │          │   │
│                       ▼            ▼          ▼   │
│                 ┌──────────┐ ┌──────────┐ ┌─────┐ │
│                 │  ESP32   │ │ WS2812B  │ │ Fan │ │
│                 │          │ │ 16x16    │ │     │ │
│                 │  GPIO3 ──┼─► LED      │ │     │ │
│                 │          │ │ Matrix   │ │     │ │
│                 └──────────┘ └──────────┘ └─────┘ │
│                                                   │
│  ┌─────────────┐                                  │
│  │ Power Button│  Main power ON/OFF               │
│  └─────────────┘                                  │
│                                                   │
└───────────────────────────────────────────────────┘
```

### Components

| Component | Description |
|-----------|-------------|
| Car battery 12V | Powers the whole unit, enables portability on the track |
| DC-DC converter 12V&rarr;5V | Steps down voltage for the controller and LEDs |
| ESP32 (ESP8285) | Microcontroller, connects to WiFi and WebSocket server |
| WS2812B 16x16 matrix | 256 addressable RGB LEDs, displays countdown and signals |
| Cooling fan | Prevents overheating inside the sealed enclosure |
| Power button | Physical ON/OFF switch |

## How It Works

```
┌──────────┐    WebSocket (SSL)    ┌────────────────┐
│  Remote  ├──────────────────────►│  Traffic Light │
│  Server  │   JSON state updates  │  (this device) │
└──────────┘                       └────────────────┘
```

The device connects to WiFi, syncs time via NTP, then opens a secure WebSocket connection to the server. It receives JSON messages with the traffic light state:

- **Red** — displays remaining seconds as a two-digit countdown
- **Green** — checkerboard green pattern (power-efficient)
- **Force red** — red X pattern across the full matrix
- **Disconnected** — shows WiFi or WebSocket status icon

## Software Architecture

```
src/
├── main.cpp              Main loop, orchestrates all modules
├── display/
│   ├── Display.h/cpp     LED matrix rendering, icons, patterns
│   └── config.h          Hardware pin configuration
├── network/
│   ├── WiFiManager.h/cpp WiFi connection & NTP sync
│   ├── WebSocketClient.h/cpp  Secure WebSocket client
│   └── config.h          Network credentials
└── state/
    ├── state.h/cpp       App state, JSON parsing, light logic
```

## Build & Flash

Requires [PlatformIO](https://platformio.org/).

```bash
# Clone the repo
git clone <repo-url>
cd esp32-ws2812-test1

# Copy and edit network config
cp src/network/config.h.example src/network/config.h
# Edit config.h with your WiFi credentials and server URL

# Build and upload
pio run -t upload

# Monitor serial output
pio device monitor -b 115200
```

## Tech Stack

- **Platform:** ESP8266 / ESP8285 (PlatformIO + Arduino framework)
- **LED control:** Adafruit NeoPixel + NeoMatrix + GFX
- **Communication:** WebSocket over SSL/TLS
- **Data format:** JSON (ArduinoJson)
- **Time sync:** NTP (pool.ntp.org)
