// SPDX-License-Identifier: Apache-2.0
#include "Reactor.h"
#include <vector>
#include <cstdio>
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr,"Failed at %d: %s\n",__LINE__,#x); return 1; } } while(0)

int main() {
    for (int w : {135,180}) {
        int h=w==135?240:320;
        engineering::Reactor p,q;
        CHECK(!p.begin(0,0));
        CHECK(p.begin(w,h) && q.begin(w,h));
        CHECK(p.automatic() && p.warp()==1);
        p.update(2000);
        CHECK(p.warp()==5 && p.beats()==2);
        p.update(2000);
        CHECK(p.warp()==9 && p.beats()==6);
        p.update(1050);
        CHECK(p.beats()==9);
        for (int t=0;t<5050;t+=50) q.update(50);
        std::vector<uint16_t> a(w*h),b(w*h),guard(w*h+2,1234);
        p.composeRows(0,h,a.data());
        q.composeRows(0,h,b.data());
        CHECK(a==b);
        for (int y=0;y<h;y+=7)
            p.composeRows(y,h-y<7?h-y:7,guard.data()+1+y*w,true);
        CHECK(guard.front()==1234 && guard.back()==1234);
        for (int i=0;i<w*h;i++) CHECK(guard[i+1]==uint16_t((a[i]<<8)|(a[i]>>8)));
        if (w==135) {
            for (int j=20;j<120;j++) for (int x=0;x<w;x++)
                CHECK(a[j*w+x]==a[(239-j)*w+x]);
        }
        p.update(2950);
        CHECK(p.warp()==1 && p.beats()==16);
        p.nextSpeed();
        CHECK(!p.automatic() && p.warp()==5);
        p.update(4000);
        CHECK(p.beats()==24 && p.warp()==5);
        p.togglePower();
        p.update(8000);
        CHECK(!p.powered() && p.beats()==24 && p.warp()==0);
        p.composeRows(0,h,b.data());
        CHECK(a!=b);
        p.togglePower();
        p.toggleAuto();
        p.update(2000);
        CHECK(p.warp()==9 && p.beats()==28);
    }
}
