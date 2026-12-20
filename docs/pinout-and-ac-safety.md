# Wiring & 230V AC Safety Checklist

## Power Architecture
1. **Mains Input (230V AC Live + Neutral):** Route Live (`L`) through a **5A slow-blow fuse** and **10D471K MOV** across `L-N` before feeding the **Hi-Link HLK-PM01**.
2. **5V Rail:** Connect HLK-PM01 `+Vo` and `-Vo` to `VIN`/`5V` and `GND` on the ESP32 and `VCC`/`GND` on the 4-channel relay board. Add a `470uF 16V` electrolytic capacitor + `100nF` ceramic decoupling capacitor across the 5V rail to prevent brownouts when all 4 relays energize together.
3. **Relay Contacts (NO / COM):** Always switch the **Live (Phase)** wire through `COM` -> `NO`, never just the Neutral wire.

## Manual Switch Debouncing
- Switches connect the GPIO pin to `GND`.
- `GPIO 13`, `14`, and `32` use internal `INPUT_PULLUP`.
- `GPIO 35` is an input-only pin without internal pull-up resistors on ESP32—connect a physical `10kΩ` resistor from `GPIO 35` to `3.3V`.
