# SMS Fast Any% Launcher

A Homebrew Channel app for the Super Mario Sunshine **Fast Any%** category. It is Nintendont with a fixed setup:

- Boots the Sunshine disc in the drive. There is no game menu.
- Detects the version (JP 1.0, US or PAL) and loads the matching **Fast Any%** + **Fix Manta Splitting** codes from [gct.zint.ch](https://gct.zint.ch). No other codes are loaded.
- Forces 480p when a component cable or HDMI adapter is connected. For PAL it also patches the game's own video setup so it really outputs 480p at 60Hz.
- Refuses JP 1.1 discs and other games.

## Install

1. Copy the `apps` folder from the zip to the root of your SD card (or USB drive).
2. Put the Sunshine disc in the Wii, open **SMS Fast Any% Launcher** in the Homebrew Channel.

It needs an original Wii (Wii U can't read GameCube discs). Your normal Nintendont settings in `/nincfg.bin` (memory card emulation, controllers) are reused. Debug and other options that could interfere are switched off. The codes are written next to the app as `fastany_<GAMEID>.gct` on each launch.

## Build

Needs devkitPPC and devkitARM with libogc 2.x (the `devkitpro/devkitppc:20250102` and `devkitpro/devkitarm:20250102` Docker images work), then run `make` in the repository root. Package with `fastany/package.sh`.

## Credits

- Nintendont by FIX94, crediar and contributors (GPLv2). Its original readme is in [README.nintendont.md](README.nintendont.md).
- Fast Any% and Fix Manta Splitting codes from gct.zint.ch (BitPatty/gctGenerator) and their authors.
- PAL 480p approach (progressive check, TV format and VIConfigure patch) as used by Moonshine and Swiss.

## Status

v0.1.0-test1: untested on hardware yet.
