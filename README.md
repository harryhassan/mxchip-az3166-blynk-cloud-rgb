# MXChip AZ3166 Remote RGB Control via Blynk IoT Cloud (HTTPS)

Cloud-controlled onboard RGB LED sequencer on the **MXChip AZ3166 IoT DevKit** using **Blynk Cloud HTTPS REST API** (`blynk.cloud` with `ISRG Root X1` TLS certificate verification) and **PlatformIO**.

---

## Problem Statement
Configure a **Blynk IoT** dashboard switch (`V0` datastream) and poll its state over **HTTPS** from the MXChip AZ3166:
- When `V0 == 1`, execute a repeating **Red -> Green -> Blue -> White** RGB LED sequence (1 s per color) while printing status to both the onboard OLED and Serial Monitor.
- When `V0 == 0`, turn the RGB LED OFF and display `LED OFF`.

---

## Project Files
- Firmware Source: [`src/main.cpp`](src/main.cpp)
- Bundled Sensor Drivers: [`lib/`](lib/)
- PlatformIO Config: [`platformio.ini`](platformio.ini)

---

## Setup
1. Create a Blynk template with virtual pin `V0` (integer switch `0/1`).
2. Replace `YOUR_BLYNK_TEMPLATE_ID`, `YOUR_BLYNK_AUTH_TOKEN`, `YOUR_WIFI_SSID`, and `YOUR_WIFI_PASSWORD` in [`src/main.cpp`](src/main.cpp).
3. Build and upload with `pio run -t upload`.
