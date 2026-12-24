# WLED Ultimate

WLED Ultimate is a custom firmware project that combines the current WLED development line with selected MoonModules/WLED-MM features, with a focus on sound-reactive effects, Particle/PS effects, Ethernet, ESP32-S3/PSRAM and large LED installations.

> Status: early development. Development builds are experimental and should be tested before production use.

## Ultimate Dashboard v3

Open `http://<controller-ip>/ultimate`. Old bookmarks for /ultimate-v1, /ultimate-v2, /ultimate-v2.1 and /ultimate-v3 redirect here. On mobile choose **Mehr** for the full menu. The standard WLED interface remains at /. Local favorites and show settings use their original browser storage keys. Browser automation requires an open tab.

Firmware and flasher use the same pinned upstream revisions. MM uses mdev as of 2026-12-25. The experimental non-MM channel uses the last compatible AudioReactive bridge revision. Update both workflows together when changing a revision.

## Web Flasher

WLED Ultimate includes a browser-based USB installer powered by ESP Web Tools.

Web Flasher URL after GitHub Pages deployment:

- https://xtimdergamerhdx.github.io/WLED-Ultimate/

Currently supported in the Web Flasher:

- **Gledopto Elite 4D-EXMU / GL-C-618WL**
- complete factory image at flash offset `0x0`
- bootloader + WLED Ultimate partition table + OTA data + firmware
- ESP32 / 4 MB / DIO / 40 MHz
- automatic build information in the UI
- HTTPS/Web Serial capability checks

The first WLED Ultimate installation on the GL-C-618WL is a **full flash** because the controller needs the larger WLED Ultimate OTA partition layout. Back up WLED settings and presets first. After the factory installation, normal future updates can use the GL-C-618WL `firmware.bin` through WLED OTA.

The Pages workflow is located at `.github/workflows/deploy-web-flasher.yml`. On the first deployment, configure the repository under **Settings → Pages → Build and deployment → Source → GitHub Actions** if Pages has not already been enabled.

## Build channels

### Ultimate-MM

Functional integration baseline based on `MoonModules/WLED-MM:mdev`. This channel is intended to provide the MM audio/effect stack and Ethernet-capable ESP32 builds immediately while WLED Ultimate integration work continues.

Targets:

- ESP32 4 MB
- ESP32 4 MB + Ethernet
- **Gledopto Elite 4D-EXMU / GL-C-618WL** (dedicated Ethernet + board defaults)
- ESP32 16 MB + Ethernet
- ESP32-S3 8 MB + OPI PSRAM
- ESP32-S3 16 MB + PSRAM/HUB75

Board-specific documentation:

- [`docs/boards/gledopto-gl-c-618wl.md`](docs/boards/gledopto-gl-c-618wl.md)

### Ultimate-17dev

Experimental channel based on `wled/WLED:main`. This repository treats a compatible revision of upstream `main` as the development base toward the next WLED generation rather than labeling it as a stable WLED 17 release.

Targets:

- ESP32 AudioReactive V4
- ESP32 Ethernet AudioReactive V4
- ESP32-S3 8 MB OPI
- ESP32-S3 16 MB OPI

## Ultimate goals

- WLED upstream core
- WLED-MM sound-reactive/audio enhancements
- Particle / PS effects
- Ethernet + Wi-Fi fallback
- ESP32-S3 + PSRAM optimized builds
- dedicated controller profiles
- 1D and 2D effects
- HUB75-capable build variants
- MQTT / Home Assistant
- DDP / E1.31 / Art-Net where supported by the selected upstream
- OTA-friendly release binaries
- automated GitHub Actions builds

## Repository layout

```text
.github/workflows/      CI firmware builds + Web Flasher deployment
config/                 PlatformIO overrides for each build channel
docs/                   architecture, board and porting notes
overlay/                 WLED Ultimate source overlays/patches
scripts/                 sync/merge/validation helpers
webflasher/              browser-based USB installer UI + manifests
```

## Build locally

The CI workflow checks out the selected upstream source and injects the appropriate WLED Ultimate PlatformIO override. That keeps this repository small and makes upstream synchronization auditable.

### Ultimate-MM

```bash
git clone https://github.com/MoonModules/WLED-MM.git --branch mdev source
git -C source checkout 25a6073a61098deee4ed731c726f8e5a53db84bf
cp config/platformio_override.mm.ini source/platformio_override.ini
cp -R overlay/mm/. source/
python3 scripts/apply_mm_ultimate.py source
cd source
pio run -e ultimate_esp32_4mb
```

Gledopto GL-C-618WL:

```bash
pio run -e ultimate_gledopto_gl_c_618wl
```

### Ultimate-17dev

```bash
git clone https://github.com/wled/WLED.git --branch main source
git -C source checkout bb49248a21bbb12afd3ee21aac4905a012a6fbb3
cp config/platformio_override.wled17.ini source/platformio_override.ini
cp -R overlay/wled17/. source/
python3 scripts/apply_wled17_ultimate.py source
cd source
pio run -e ultimate_wled17_esp32_eth
```

## Upstream projects

WLED Ultimate is derived from and tracks:

- WLED: https://github.com/wled/WLED
- WLED-MM: https://github.com/MoonModules/WLED-MM

Both upstream projects are licensed under EUPL-1.2. WLED Ultimate will preserve upstream attribution and licensing for all derived code.

## Safety

Always verify LED voltage, power injection, fuse sizing, grounding and controller pin assignments before connecting large LED installations. Firmware cannot protect against incorrectly sized wiring or power supplies.
