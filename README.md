# MUX Virtual Device

**Windows desktop application foundation for inspecting Lenovo TB-X505X recovery images.**

This repository is a separate project from `mahfuz0712/muxRecovery`.

## Current status

**Milestone 0.1 — Desktop shell + preliminary image inspection**

Implemented:
- Qt 6 desktop GUI with black/cyan MUX styling.
- Select an `.img` / `.bin` file.
- Preliminary Android boot-image magic detection (`ANDROID!`, `VNDRBOOT`).
- File size reporting in bytes, MB and MiB.
- SHA-256 calculation.
- Explicit inspection-only status.

Not implemented:
- Snapdragon 429 / MSM8937 machine emulation.
- TB-X505X boot chain, bootloader or peripheral emulation.
- Kernel execution.
- Recovery display rendering from a running image.
- Touch, USB, eMMC or SD-card hardware emulation.
- Play/Stop boot functionality.

The **PLAY** button is intentionally disabled. The application does not pretend that parsing an image is equivalent to booting it.

## Target device

The project targets Lenovo Tab M10 HD TB-X505X. Device-specific hardware details and boot requirements must be verified against the exact device tree, kernel sources, DTB and stock firmware before implementing a machine model.

## Build requirements

- Windows 10/11 x64
- C++20 compiler
- Qt 6.5 or newer (MSVC or MinGW Qt kit matching your compiler)
- CMake 3.21+
- Ninja

No Visual Studio IDE is required. A compatible C++ compiler/toolchain is still required.

## Build with CMake + Ninja

Run from a terminal where the chosen Qt kit and compiler are configured:

```bash
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/<kit>"
cmake --build build
```

Replace the Qt path with the actual installed Qt version and kit, for example `mingw_64` or `msvc2022_64`. The compiler must match the selected Qt kit.

Run:

```bash
./build/MUXVirtualDevice.exe
```

## Architecture direction

The intended final application has two separate layers:

1. **Windows GUI:** Qt 6 application for image selection, configuration, logs, virtual-device window and controls.
2. **Execution backend:** a real ARM/Qualcomm-capable emulation solution, or a documented custom machine implementation if no existing backend can model the required TB-X505X hardware.

A backend must only report `BOOTED` after it has actually started the selected image and exposed a running display/console. Static previews and image parsing must remain clearly labelled.

## Safety

- This application does not flash devices.
- It does not modify the selected image.
- It does not execute unknown image contents.
- Do not treat successful image parsing as proof of bootability or hardware compatibility.

## License

Project license to be selected by the maintainer. Any future third-party emulator/backend integration must retain its own license and notices.
