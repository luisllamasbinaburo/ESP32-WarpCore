# ESP32-WarpCore

A pocket warp core inspired by the main engineering deck of the Enterprise-D. Two blue pulses travel through stacked glass chambers, meet in the centre and light up the surrounding metalwork.

<p align="center"><img src="docs/images/demo.gif" width="275" alt="M5StickC Plus running a blue warp core with two pulses converging on a central chamber"></p>

![ESP32](https://img.shields.io/badge/platform-ESP32-blue)
![M5StickC Plus](https://img.shields.io/badge/device-M5StickC%20Plus-orange)
![Arduino](https://img.shields.io/badge/framework-Arduino-00979D)
![License](https://img.shields.io/badge/license-Apache--2.0-blue)

## Controls

| Gesture | Action |
|---|---|
| Tap A | Select the next warp factor and enter manual mode |
| Tap B | Switch between AUTO and MAN |
| Hold A | Power the simulated core off or on |
| Hold B | Mute or unmute the pulse tone |

The LCARS-style footer shows power, warp factor and mode. AUTO plays an eight-second loop through warp 1, 5, 9 and back to 5. Each setting lasts two seconds. MAN holds the selected speed.

| Warp 1 · 1 pulse/s | Warp 5 · 2 pulses/s | Warp 9 · 3 pulses/s |
|---|---|---|
| ![Warp 1](docs/images/reactor.png) | ![Warp 5](docs/images/warp5.png) | ![Warp 9](docs/images/warp9.png) |

## Rendering

Both columns use the same pulse phase. The renderer computes light intensity by distance from the centre, then mirrors the upper half to form the lower half. At the end of each cycle the central windows brighten and the buzzer plays a short tone. Changing speed preserves the position of the moving pulses.

Curved bands, narrow reflections and a halo around the active cells give the columns their cylindrical shape. The sketch draws everything in C++ into a 135 × 240 RGB565 canvas of 64,800 bytes. Two eight-row DMA strips add 4,320 bytes on the StickC Plus or 5,760 bytes on the Core2.

## Hardware and setup

| Board | Portrait output |
|---|---|
| M5StickC Plus | Native 135 × 240 |
| M5Stack Core2 | 180 × 320 centred on 240 × 320 |

1. Install the M5Stack board package in Arduino IDE and select your board.
2. Install [M5Unified](https://github.com/m5stack/M5Unified) and [M5GFX](https://github.com/m5stack/M5GFX), both version 0.3.1.
3. Open [WarpCore.ino](WarpCore/WarpCore.ino), select the serial port and upload.
4. Open the serial monitor at 115200 baud to check frame timing and memory usage.

To build from a fresh checkout with Git and Arduino CLI, install m5stack:esp32 2.0.8 and run these commands.

~~~sh
git clone --depth 1 -b 0.3.1 https://github.com/m5stack/M5GFX.git build/M5GFX
git clone --depth 1 -b 0.3.1 https://github.com/m5stack/M5Unified.git build/M5Unified
arduino-cli compile --fqbn m5stack:esp32:stickc_plus --library build/M5GFX --library build/M5Unified WarpCore
arduino-cli compile --fqbn m5stack:esp32:core2 --library build/M5GFX --library build/M5Unified WarpCore
~~~

Physical display timing, audio and button behaviour still need testing on a device.

## Configuration

Edit [Config.h](WarpCore/Config.h) and rebuild.

| Setting | Default | Effect |
|---|---|---|
| AutoStart | true | Start in automatic mode |
| StageMs | 2000 | Duration of each automatic speed setting |
| SoundEnabled, SoundVolume | true, 56 | Initial audio state and volume |
| Brightness | 200 | Display backlight |
| MinFrameMs | 25 | Cap refresh at 40 FPS |

## Desktop simulator

The [simulator](tools/simulator/README.md) runs the same renderer as the sketch. With CMake, a C++17 compiler and ImageMagick 7 on PATH, run the following in PowerShell.

~~~powershell
./tools/simulator/make_images.ps1
ctest --test-dir build -C Release --output-on-failure
~~~

~~~text
WarpCore/
├── WarpCore.ino      Buttons, display, DMA and serial diagnostics
├── Config.h          Shared settings
├── Reactor.h / .cpp  Pulse timing, chamber geometry and LCARS display
└── ReactorSound.h    Synchronized device audio
tools/simulator/      Desktop simulator and image export
tests/                CTest checks
docs/images/          Generated GIF and PNGs
~~~

## License

[Apache License 2.0](LICENSE). Based on the display and simulator code from [ESP32-FluxCapacitor](https://github.com/luisllamasbinaburo/ESP32-FluxCapacitor) and the bitmap font from [ESP32-EnterpriseD](https://github.com/luisllamasbinaburo/ESP32-EnterpriseD) by [Luis Llamas](https://www.luisllamas.es).

Unofficial Star Trek fan project. All graphics are generated in code.
