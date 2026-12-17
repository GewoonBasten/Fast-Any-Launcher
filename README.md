# SMS Fast Any% Launcher

Homebrew Channel app for the Super Mario Sunshine Fast Any% category.

- Boots the disc in the drive (JP 1.0, US or PAL). No menu.
- Loads the Fast Any% and Fix Manta Splitting codes from [gct.zint.ch](https://gct.zint.ch) for that version, plus No aggro 3rd Chomplet (from Moonshine).
- Forces 480p, PAL included. Read speed unlock is always off.

## Install

Copy the `apps` folder from the release zip to the root of your SD card, insert the disc and start the launcher from the Homebrew Channel. Needs an original Wii.

## Build

devkitPPC and devkitARM with libogc 2.x (Docker images `devkitpro/devkitppc:20250102` and `devkitpro/devkitarm:20250102`), CMake 3.21+, Python 3 with `pyelftools`.

```
cmake -S launcher -B build -DLAUNCHER_OUTPUT_ZIP=$PWD/build/sms_fastany_launcher.zip
cmake --build build
```

## Credits

Based on the launcher from [Moonshine](https://github.com/panther03/moonshine) (GPLv3), which builds on Nintendont and Better-Nintendont. Codes by the gct.zint.ch authors.
