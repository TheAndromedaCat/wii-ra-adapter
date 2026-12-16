# Wii RetroAchievements Library (development)

A standalone Wii homebrew application which runs using the normal Wii homebrew environment. It does not patch the System Menu, IOS, HOME button menu or a custom Wii theme. The channel icon/banner PNGs are design assets, not an installable WAD.

## Visual styling

The graphical game pages borrow RetroAchievements' game-page structure: game title, base-set progress, achievement entries, points and unlock status. Wii-specific changes include rounded focus borders, directional-pad selection and larger achievement cards (three per screen). Colors: main background `#161616`, standard panels `#212121`, alternating cards `#282828`, blue focus and gold points. The branding uses the supplied *current* RA square logo, not AI-generated artwork. Verdana is rasterized from the Windows font installed on the build machine; proprietary Verdana bitmap data is not committed.

## Build on Pulsar

Run in this directory:

    py -3 build_runtime_assets.py
    py -3 create_channel_art.py

Both scripts read `~/Downloads/RetroAchievements_logo_square_color.png` and the installed Windows Verdana fonts, then create the required local assets. The source image is not edited.

In devkitPro MSYS2:

    export DEVKITPRO=/c/devkitPro
    export DEVKITPPC=/c/devkitPro/devkitPPC
    make -j2

Output is `ra-home.dol`. This build compiled successfully on Pulsar and ran in isolated Dolphin with fictional sample data. It has not been tested on Wii hardware.

## Account data

Place exported `games.tsv` and `achievements.tsv` in `sd:/apps/ra-home/` or `usb:/apps/ra-home/`. When no cache exists, the app shows clearly labeled fictional demonstration achievements. Use `export_ra_library.py` on your PC to prepare the account cache. Do not put an API key on Wii storage or in a public repository. The in-game HOME-button overlay and live account sync are separate, unfinished milestones.

## Safety

Do not install a WAD based only on these PNGs. A real Wii Menu forwarder requires proper TPL/BRLYT/BRLAN/banner packaging and isolated NAND verification. No installed System Menu IOS, custom theme, Priiloader or BootMii settings are changed by this project.
## Account export and optional artwork

Use the official RetroAchievements Web API on a PC:

    py -3 export_ra_library.py --user YOUR_RA_USERNAME --artwork

No API key is stored on Wii storage or in source control. Only Wii games
(console 19) are exported. Files include games.tsv, achievements.tsv and
optional big-endian RGB565 images in the assets directory.
Covers are 64x64 and badges 40x40. Missing images use fallback labels.

## Homebrew Channel test package

After building, run:

    py -3 package_homebrew.py

This creates out/RetroAchievements-Wii-HBC-dev.zip with boot.dol,
icon.png and meta.xml under apps/ra-home. Extract onto SD or USB.
This is NOT an installable System Menu channel WAD, and has NOT
been tested on original Wii hardware.

## Tests and builds

    py -3 -m unittest discover -s tests -v

GitHub Actions is configured for offline protocol/export fixtures and an
ESP-IDF 5.4 ESP32-S3 compile check; CI success is not yet verified.