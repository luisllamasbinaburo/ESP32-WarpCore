// Copyright 2026 Luis Llamas. SPDX-License-Identifier: Apache-2.0
// Warp core renderer with a bitmap alphabet adapted from ESP32-EnterpriseD.
#include "Reactor.h"
#include <new>
#include <algorithm>
#include <stdlib.h>
#include <string.h>

namespace engineering {
constexpr int W=135,H=240;
static_assert(config::StageMs>=250 && config::StageMs<=60000,"Choose a stage of 250 to 60000 ms");
static int sat(int n) { return n<0?0:n>255?255:n; }
static uint16_t rgb(int r,int g,int b) {
    return uint16_t((sat(r)>>3)<<11 | (sat(g)>>2)<<5 | (sat(b)>>3));
}
bool Reactor::begin(int w,int h) {
    if (w<90 || w>270 || h<160 || h>480) return false;
    pixels_.reset(new(std::nothrow) uint16_t[W*H]);
    if (!pixels_) return false;
    w_=w; h_=h;
    phase_=elapsed_=beats_=0;
    stage_=speed_=0;
    powered_=true; automatic_=config::AutoStart;
    draw();
    return true;
}
void Reactor::nextSpeed() {
    automatic_=false;
    speed_=(speed_+1)%3;
}
void Reactor::toggleAuto() {
    automatic_=!automatic_;
    stage_=speed_;
    elapsed_=0;
}
void Reactor::togglePower() {
    powered_=!powered_;
    phase_=elapsed_=0;
}
void Reactor::update(uint32_t dt) {
    // Phase is in thousandths of a pulse. Preserve phase at every speed change.
    if (powered_) {
        dt=std::min(dt,uint32_t(60000));
        while (dt) {
            uint32_t n=automatic_?std::min(dt,config::StageMs-elapsed_):dt;
            phase_+=n*(speed_+1);
            beats_+=phase_/1000;
            phase_%=1000;
            dt-=n;
            if (automatic_) {
                elapsed_+=n;
                if (elapsed_==config::StageMs) {
                    elapsed_=0;
                    stage_=(stage_+1)%4;
                    speed_=stage_==3?1:stage_;
                }
            }
        }
    }
    draw();
}
void Reactor::box(int x,int y,int w,int h,uint16_t c) {
    for (int j=y;j<y+h;j++) for (int i=x;i<x+w;i++)
        if (unsigned(i)<W && unsigned(j)<H) pixels_[j*W+i]=c;
}
void Reactor::label(int x,int y,const char* s,uint16_t c) {
    static const char keys[]="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ-";
    static const uint16_t glyphs[]={
        075557,026227,071747,071717,055711,074717,074757,071111,075757,075717,
        027575,065656,074447,065556,074647,074644,074557,055755,072227,011157,
        055655,044447,057755,057775,075557,075744,075573,075765,074717,072222,
        055557,055552,055775,055255,055222,071247,000700
    };
    for (;*s;s++,x+=4) {
        const char* p=strchr(keys,*s);
        if (!p) continue;
        for (int j=0;j<5;j++) for (int i=0;i<3;i++)
            if (glyphs[p-keys] & (1<<(14-3*j-i))) box(x+i,y+j,1,1,c);
    }
}

// Cylindrical steel with a narrow specular stripe on the left.
static int metal(int x,int radius) {
    int u=x*32/radius;
    return 40+(32-abs(u))*2+std::max(0,142-abs(u+13)*22)
           +std::max(0,65-abs(u-24)*14);
}
static uint16_t steel(int v) { return rgb(v*9/10,v,v+13); }
static uint16_t plasma(int v) {
    return rgb(v*2-267,v*5/4-31,v*2+10);
}

void Reactor::draw() {
    uint16_t amber=rgb(255,174,90), lilac=rgb(181,152,246), peach=rgb(255,210,141);
    uint16_t black=0, pink=rgb(249,125,124);
    // Precalculate the moving light once per axial position.
    int light[112]={};
    int head=89-int(phase_)*70/1000;
    int flash=powered_?std::max(0,185-int(phase_)*3/4):0;
    if (powered_) for (int d=0;d<112;d++) {
        int f=std::max(0,220-abs(d-head)*12);
        light[d]=f*f/220;
    }
    memset(pixels_.get(),0,W*H*sizeof(uint16_t));
    // Both injectors are visible from the same camera at chamber height.
    for (int d=0;d<100;d++) for (int x=-67;x<=67;x++) {
        int a=abs(x),i=x+67;
        int aura=powered_?std::max(0,58-a)*(12+light[d]/2+flash*std::max(0,43-d)/120)/40:0;
        int wall=(a/8)%2?12:19;
        if (a%8==0 || d%32==0) wall=5;
        if (a>=48 && a<=51) wall=44-(a-48)*9;
        if (a==53 || a==64) wall=36;
        uint16_t c=rgb(wall+aura/5,wall+4+aura/2,wall+12+aura);
        // Longitudinal braces with warm maintenance lights.
        if (a>=33 && a<=37) c=steel(30+(37-a)*13+aura/2);
        if (a==35 && d%12<8) c=rgb(21,27,42);
        if (a>=56 && a<=58 && d%32<13) c=d%32<10?amber:pink;
        if (a>=40 && a<=45 && d%26<3) c=steel(65-d%26*20);
        // Paired transverse plasma conduits behind the chamber.
        if (d<12) {
            int v=42+(12-d)*8;
            if (d==5) v+=58;
            c=rgb(v,v*2/5,v/4);
            if (a%13<3) c=steel(a%13==1?v:v/2);
            if (d>=10) c=steel(47);
        }
        // Curved edges of six glass cells on each side.
        if (a<=23 && d>=20) {
            int z=d+(a*a*d)/11000;
            int k=(z-24+11)%11;
            int m=metal(x,23);
            if (k<3 || a>=21 || z>=90) {
                int v=m*(k==0?12:k==1?7:4)/10+light[d]/6;
                c=steel(v);
                if (z>=90 && z<97) c=rgb(v,v*3/4,v/2);
            } else {
                int l=light[std::min(110,z-k+6)];
                int v=powered_?48+(20-a)*2+l*(48-a)/43:14;
                if (k==3 || k==10) v=v*2/3;
                if (x==-12 || x==-11 || x==16) v+=45;
                if (a>18) v/=2;
                c=plasma(v);
            }
        }
        // Bell-shaped end fittings and warm locking bands.
        if (d>=90 && a<=28) {
            int v=metal(x,28);
            c=steel(v*(d==90?11:d<94?4:8)/10);
            if (d==94 || d==95) c=rgb(v+30,v*3/4,v/3);
            if (d>96 && a%7<3) c=steel(v/3);
        }
        if (d>=16 && d<=25 && a<=(d<21?31:28)) {
            int v=metal(x,31);
            c=steel(v*(d==16 || d==22?11:5)/10);
            if (d==19 || d==20) c=rgb(v+35,v*4/5,v/3);
            if (d>=23 && a%8<3) c=steel(v/3);
        }
        // Reaction chamber with a luminous equator and dark window mullions.
        if (d<16 && a<=36) {
            int m=metal(x,36);
            int v=powered_?138+flash+(15-d)*3-a*2+speed_*12:15;
            if (a>=30 || d>=13) c=steel(m*(d==15 || d==13?10:5)/10+flash/6);
            else if (a==7 || a==8 || a==19 || a==20 || a==27)
                c=steel(m/3+flash/3);
            else if (d<2) c=plasma(v+85);
            else c=plasma(v+(d%3==0?15:0));
            if (a>=32 && a<=34 && d<8) c=d<6?amber:black;
        }
        if (powered_) {
            int bloom=light[d]*std::max(0,39-a)/125;
            bloom+=flash*std::max(0,50-a)*std::max(0,36-d)/3200;
            if (bloom) c=rgb((c>>11)*8+bloom/3,((c>>5)&63)*4+bloom,(c&31)*8+2*bloom);
        }
        pixels_[(119-d)*W+i]=c;
        pixels_[(120+d)*W+i]=c;
    }
    // LCARS status strips stay clear of the animated area.
    box(2,2,42,9,amber);
    label(4,4,"NCC-1701-D",black);
    label(48,4,"WARP CORE",peach);
    box(87,2,46,9,lilac); label(89,4,"ENGINEERING",black);
    box(2,13,16,4,pink); box(20,13,93,4,amber); box(115,13,18,4,peach);
    box(2,223,45,14,amber);
    label(7,228,powered_?"ONLINE":"OFFLINE",black);
    box(49,223,47,14,powered_?lilac:pink);
    label(56,228,"WARP",black);
    char number[]={char('0'+warp()),0};
    label(80,228,number,black);
    box(98,223,35,14,peach); label(107,228,automatic_?"AUTO":"MAN",black);
}
void Reactor::composeRows(int y,int count,uint16_t* out,bool swap) const {
    if (!out || y<0 || y>=h_ || count<1 || count>h_-y) return;
    for (int j=y;j<y+count;j++) {
        const uint16_t* row=pixels_.get()+(j*H/h_)*W;
        for (int i=0;i<w_;i++) {
            uint16_t c=row[i*W/w_];
            *out++=swap?uint16_t((c<<8)|(c>>8)):c;
        }
    }
}
}
