// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <stdint.h>
#include <memory>
#include "Config.h"

namespace engineering {
class Reactor {
public:
    bool begin(int w,int h);
    void update(uint32_t dt);
    void nextSpeed();
    void toggleAuto();
    void togglePower();
    bool automatic() const { return automatic_; }
    bool powered() const { return powered_; }
    int warp() const { return powered_ ? 1+4*speed_ : 0; }
    uint32_t beats() const { return beats_; }
    int width() const { return w_; }
    int height() const { return h_; }
    size_t memoryBytes() const { return sizeof(*this)+135*240*2; }
    void composeRows(int y,int count,uint16_t* out,bool swap=false) const;
private:
    int w_=0,h_=0,speed_=0,stage_=0;
    uint32_t phase_=0,elapsed_=0,beats_=0;
    bool powered_=true,automatic_=true;
    std::unique_ptr<uint16_t[]> pixels_;
    void draw();
    void box(int x,int y,int w,int h,uint16_t color);
    void label(int x,int y,const char* s,uint16_t c);
};
}
