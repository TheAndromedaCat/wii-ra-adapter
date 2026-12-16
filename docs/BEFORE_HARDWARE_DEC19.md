# Wii RetroAchievements: pre-hardware and arrival checklist
Date: Wednesday, December 16, 2026. Hardware expected Saturday, December 19.

## Current stages 1-6
1. Wii Library: built graphical homebrew with RA branding, account summaries,
   enlarged achievement rows, optional SD/USB cover and badge images.
2. Account sync: PC-side Wii-only official API exporter, local progress cache,
   artwork download/convert, and fixture tests. No real account verified.
3. Channel: correct Homebrew Channel icon and development ZIP. Native Wii
   System Menu WAD remains unfinished; do NOT install an untested WAD.
4. Game-side Wii HOME button: NOT implemented. WiiFlow's loader HOME
   screen is separate. Need SDK compatibility research, game-side PowerPC
   injection, pause/resume, menu coexistence and fallback.
5. GameCube HOME-like overlay: NOT implemented. Requires separate Nintendont
   controller/hook integration and timing/memory budget tests.
6. ESP32/cIOS: versioned bounded achievement page protocol exists; ESP-IDF
   firmware compile, flash, USB timings, cIOS integration tests remain pending.

## Saturday hardware
- ESP32-S3 DevKitC1 N8R8 (advertised 8MB flash and 8MB PSRAM).
- Portable 500GB USB 3.0 HDD and dual USB-A Y power/data cable.
- Original Wii has two USB ports: one is needed for HDD data and one for
  the ESP32 USB adapter. Both Y-cable male plugs in the Wii leave no port
  for the ESP32. First test HDD single-port power; if inadequate, use
  an independently powered solution designed to avoid USB power backfeed.
  A random powered USB hub or wall-charger/Y cable is not automatically safe.
  An SD-based game setup is a fallback if needed.
- Check actual board flash/PSRAM before any firmware flashing.
- Test adapter connection, Wi-Fi, game hashing, cache, page handling, real
  unlocks, HDD power stability, controller input and per-game compatibility.
- Preserve existing Wii theme, System Menu IOS, Priiloader and BootMii.
- Use isolated Dolphin NAND before any experimental forwarder/WAD install.

No firmware has been flashed and no Wii IOS/System Menu has been changed.