# MyFirmware — T-Embed CC1101 + PN532 NFC

Custom firmware for LilyGO T-Embed CC1101 [Transparent K230]

---

## HOW TO BUILD AND INSTALL (takes about 10 minutes total)

### STEP 1 — Upload to GitHub (2 minutes)

1. Go to https://github.com and make a free account if you don't have one
2. Click the **+** button (top right) → **New repository**
3. Name it: `myfirmware` — set to **Public** — click **Create repository**
4. Click **uploading an existing file**
5. Drag and drop the ENTIRE contents of this zip into the upload area
   (all files AND the .github folder — make sure you include it)
6. Click **Commit changes**

### STEP 2 — Wait for GitHub to compile it (5 minutes)

1. Click the **Actions** tab on your repo
2. You'll see a workflow called **Build MyFirmware** running (yellow circle)
3. Wait for it to turn green (takes 3-8 minutes)
4. If it turns red — open it, scroll down, copy the error and message me

### STEP 3 — Download your .bin file

1. Once Actions is green, click on the workflow run
2. Scroll down to **Artifacts**
3. Click **MyFirmware-T-Embed-CC1101** to download the zip
4. Unzip it — you'll get **MyFirmware-T-Embed-CC1101.bin**
5. Put that .bin file in the SAME FOLDER as installer.html

### STEP 4 — Flash it to your device

1. Open **installer.html** in **Google Chrome** (must be Chrome or Edge)
2. Plug your T-Embed CC1101 into your PC via USB-C
   **Hold the BOOT button while plugging in**, then release
3. Follow the steps in the installer:
   - Click **Select serial port** → pick your device from the list
   - Read the warnings, tick both checkboxes
   - Click **Install MyFirmware**
4. Watch the progress bar — takes about 2 minutes
5. When done: unplug, insert clean SD card, plug back in

### FIRST BOOT

- Rotate the encoder wheel to scroll through menus
- Press the encoder wheel to select
- Press the side button to go back
- Go to System → Settings to set your WiFi, Discord token, RF frequency

---

## FEATURES INCLUDED

- Wi-Fi: scan, deauth, evil portal, SSH, wardriving, WireGuard VPN
- Sub-GHz RF (CC1101): scan, record, replay, jam, brute force
- NFC/RFID (PN532 I2C): read, write, clone, emulate, Mifare
- Bluetooth BLE: scan, iOS/Android/Windows spam, beacon, HID
- Infrared: receive, send, TV-B-Gone, brute force
- BadUSB: HID keyboard, DuckyScript, mouse
- Comms & Calls: Discord, radio PTT calls, local chat
- FM Radio, GPS, Scripts/JS interpreter
- System: WS2812 LEDs, RTC, OTA updates, deep sleep, settings

---

## HARDWARE

- LilyGO T-Embed CC1101 [Transparent K230]
- PN532 NFC/RFID module (I2C, address 0x24)
- ESP32-S3 LX7 240MHz, 16MB flash, 8MB PSRAM
- ST7789V 170x320 display
- 8x WS2812B RGB LEDs on rotary wheel
- CC1101 Sub-GHz radio

---

## NEED HELP?

If GitHub Actions fails, the most common fix is:
- Make sure you uploaded the `.github` folder (hidden folder inside the zip)
- The workflow file must be at: `.github/workflows/build.yml`
