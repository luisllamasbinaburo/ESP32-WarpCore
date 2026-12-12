// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <M5Unified.h>
#include "Reactor.h"
namespace engineering {
class ReactorSound {
    bool enabled_=false;
    uint32_t beat_=0;
public:
    void begin() {
        enabled_=config::SoundEnabled && M5.Speaker.isEnabled();
        if (M5.Speaker.isEnabled()) M5.Speaker.setVolume(config::SoundVolume);
    }
    void toggle() { enabled_=!enabled_ && M5.Speaker.isEnabled(); }
    void update(const Reactor& core) {
        if (beat_==core.beats()) return;
        beat_=core.beats();
        if (enabled_ && core.powered()) M5.Speaker.tone(140+core.warp()*12,85,0,true);
    }
};
}
