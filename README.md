# ESP32 Voice & App Controlled 4-Channel Smart Home Relay

Starter firmware, GPIO pinout map, AC isolation safety guidelines, and verified Bill of Materials (BOM) for building a **4-channel ESP32 Wi-Fi smart switchboard** with **physical manual switch fallback** and **state recovery after power cuts**.

- **Full Kit & Bench-Tested Build:** https://aveshtech.in/projects/esp32-voice-app-4ch-smart-home-relay/
- **Kit Options:** Complete DIY Kit (₹3,949) or Fully Assembled & Bench-Tested (+₹899 → ₹4,848)

---

## Features

- Controls 4 independent 230V AC loads (lights, fans, sockets) up to 10A per channel via opto-isolated relays.
- **Zero-lag local Web UI** hosted directly on the ESP32 (`http://<ESP32_IP>/`) + clean REST API (`/toggle?ch=1`) for mobile apps or Home Assistant / MQTT integration.
- **Physical tactile/wall switch fallback:** works even if Wi-Fi goes down, with debounced interrupts.
- **Safe boot pin selection:** avoids ESP32 strapping pins that glitch relays ON during boot.

## Verified Bill of Materials (BOM)

| Qty | Component | Specification |
| :---: | :--- | :--- |
| 1 | ESP32 DevKit v1 | Wi-Fi + BLE dual-core MCU (USB-C) |
| 1 | 4-Channel Opto-Isolated Relay Module | 5V coil, 10A / 250V AC contacts, active-LOW |
| 1 | Hi-Link HLK-PM01 Power Module | Isolated 230V AC to 5V DC (3W) + input fuse |
| 4 | Tactile Override / Wall Switches | Connected to internal `INPUT_PULLUP` pins |
| 1 | Flame-Retardant Terminal Strip & Fuse | DIN / Wall-mount mains isolation |
| 1 | Silicone Hookup Wire Harness | Color-coded signal + mains-rated load leads |

## GPIO Pinout Table (Boot-Safe Mapping)

| Channel | Relay Signal Pin (ESP32) | Manual Switch Pin (Active LOW) | Notes |
| :---: | :---: | :---: | :--- |
| **CH 1** | `GPIO 26` | `GPIO 13` | Safe on boot |
| **CH 2** | `GPIO 27` | `GPIO 14` | Safe on boot |
| **CH 3** | `GPIO 25` | `GPIO 32` | Safe on boot |
| **CH 4** | `GPIO 33` | `GPIO 35` *(add 10kΩ external pull-up)* | Input-only GPIO |

> **Mains Safety Warning:** 230V AC mains can be fatal. Keep AC tracks physically separated from the 3.3V/5V DC side, always use a 5A inline glass fuse + MOV varistor before the Hi-Link HLK-PM01, and never touch the relay PCB while powered. See `docs/pinout-and-ac-safety.md`.

## Quick Start

1. Open `firmware/esp32_4ch_smart_relay.ino` in **Arduino IDE 2.x** (ESP32 board package by Espressif installed).
2. Update `WIFI_SSID` and `WIFI_PASS`.
3. Select **DOIT ESP32 DEVKIT V1**, upload, and open Serial Monitor at `115200` baud to get the local IP address.
4. Open `http://<ESP32_IP>/` on your phone or laptop on the same Wi-Fi network.

## Common College Viva Questions

1. **Why use an opto-isolated relay module instead of driving a relay directly from an ESP32 GPIO?**
   ESP32 GPIOs output 3.3V at max ~20–40mA, whereas a 5V relay coil draws ~70mA and creates inductive kickback spikes. An optocoupler + transistor driver isolates the logic MCU from coil current and mains noise.
2. **Why did we avoid GPIO 12 or GPIO 2 for relay outputs?**
   GPIO 12 sets flash voltage on boot (pulling it HIGH prevents booting), and strapping pins pulse briefly during reset—causing lights to flicker on power restore.

---

## About Avesh Technologies

Built and bench-tested at **Avesh Technologies** (Mohali / Chandigarh, India) — maker workshop & engineering lab crafting 3D shadow projection lamps, custom 3D printed enclosures & decor, and 173+ ESP32, Arduino, ESP8266 & Raspberry Pi IoT hardware kits.

- **Official Store:** https://aveshtech.in
- **173+ IoT & Robotics Projects Hub:** https://aveshtech.in/projects/
- **Custom 3D Printing Quote Engine:** https://aveshtech.in/custom-3d-printing
- **YouTube Demos & Bench Tests:** https://www.youtube.com/@AveshTechnologies
- **LinkedIn:** https://www.linkedin.com/company/aveshtech-in/
- **Instagram:** https://www.instagram.com/aveshtech.in_/
- **Engineering Support:** support@aveshtech.in | WhatsApp: https://wa.me/917988456595
