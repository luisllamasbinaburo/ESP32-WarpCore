// Copyright 2026 Luis Llamas. SPDX-License-Identifier: Apache-2.0
// All tunable values live here. The renderer (Reactor.cpp) has no Arduino
// dependency, so the same numbers drive the desktop simulator.
#pragma once
#include <stdint.h>

namespace config {

// ---- Display --------------------------------------------------------------
constexpr uint8_t  Brightness      = 200;   // backlight, 0-255
constexpr uint8_t  Rotation        = 0;     // portrait
constexpr uint8_t  StripRows       = 8;     // rows per DMA strip (two strips are double-buffered)
constexpr uint32_t MinFrameMs      = 25;    // cap at ~40 FPS; slower boards just run slower
constexpr bool     PrintFps        = true;  // report frame time on the serial monitor

// Automatic sequence cycles through warp 1, 5, 9 and 5.
constexpr uint32_t StageMs = 2000;
constexpr bool AutoStart = true;

// ---- Sound (buzzer on the StickC Plus, speaker on the Core2) --------------
constexpr bool    SoundEnabled = true;
constexpr uint8_t SoundVolume  = 56;    // 0-255

}  // namespace config
