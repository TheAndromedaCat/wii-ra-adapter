# Wii HOME Menu RetroAchievements plan

**Status: browser UI prototype only.** This document does not claim that a game-side HOME button hook or approved hardcore mode exists.

## Codebases

- Adapter: TheAndromedaCat/wii-ra-adapter, from odelot/wii-ra-adapter.
- Wii loader: TheAndromedaCat/WiiFlow_Lite, from odelot/WiiFlow_Lite.
- Wii cIOS: TheAndromedaCat/d2x-cios, from odelot/d2x-cios.
- GameCube loader/kernel: TheAndromedaCat/Nintendont, from odelot/Nintendont.
- Shared WIP branch: feature/wii-home-achievements.

## Implemented

The ESP32 web server now serves an optional Wii-style companion at /home. It uses existing /api/state and /api/settings endpoints, includes achievement categories, title, description, badge, progress, points, and keyboard navigation. The normal dashboard links to it.

The page is a browser interface, not a Wii or Wii U in-game overlay. It does not capture the HOME button or pause games.

## Native integration roadmap

1. WiiFlow should detect known compatible HOME Menu builds and enable an optional game-side PowerPC hook with reliable fallback.
2. The console-side renderer must preserve the original HOME Menu, pause behavior, pointer controls, reset/return controls, and game state.
3. The RA cIOS should continue serving snapshots on Starlet. Any metadata transport must be bounded, versioned, asynchronous where feasible, and separate from frame-critical evaluation.
4. The ESP32 should expose compact achievement metadata and snapshots to the console without stalling frame processing.
5. GameCube games require a separate Nintendont overlay: they do not embed a Wii HOME Menu.
6. Hardcore and leaderboard submissions require official client/compliance review. Existing local experimental toggle is not evidence of authorization.

## Safety and theme compatibility

- Do NOT modify stock IOS, System Menu IOS, System Menu, Priiloader, BootMii, or installed CSM/MYM themes.
- Experimental RA cIOS work is limited to custom slots 248-251 and must NOT be installed without test hardware backup and explicit approval.
- Preserve the ability to disable the overlay per-game and use the original HOME Menu.
- A Wii System Menu theme and a game's embedded HOME Menu are separate. Keep the former unmodified; do not promise automatic theme matching.
- Keep old snapshot packet definitions until coordinated version negotiation across all projects.

## Release gates

Build ESP-IDF adapter firmware, WiiFlow, cIOS and Nintendont. Test original Wii, Wii U vWii, multiple games and controllers, frame budget, pause/resume, adapter disconnection, huge achievement sets, and failure fallback. Do not flash or install untested firmware/IOS.
## Metadata paging transport (new WIP)

A new read-only command 0x0C requests page number (BE16) and one refresh nonce.
The response holds a 6-byte legacy RA header plus a 216-byte, versioned page:
two entries maximum, each with ID, points, unlock state, percent, a bounded
title, and a bounded description. The page flags indicate BUSY or READY.
The core responsible for achievement evaluation builds an immutable snapshot
on demand; the console-facing EXI task only copies cached bytes. List building
is throttled to at most one page per 400 ms, with no network access or client
allocation from the EXI handler. An older firmware rejects this command;
the WiiFlow caller treats unsupported or malformed packets as failures.

This is the groundwork for a paused in-game achievement browser. The firmware
build and real Wii/ESP32 hardware timings still need verification, and no HOME
button hook is shipped.
