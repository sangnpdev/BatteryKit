#include "layout.h"
#include "auto_dim.h"
#include <cmath>
#include <iostream>
int main(){int failed=0;auto check=[&](bool v){if(!v)++failed;};
check(bk::wantsPill(0,true,false,false));
check(!bk::wantsPill(0,true,true,false));
check(!bk::wantsPill(0,true,false,true));
check(!bk::wantsPill(0,false,false,false));
check(!bk::wantsPill(1,true,false,false));
check(bk::wantsPill(2,true,true,true));
check(!bk::wantsPill(3,true,false,false));
// Hover layout does not take an AutoDim enabled flag or an idle deadline.
bk::LayoutMotion immediate;immediate.begin(0,true,0);check(immediate.value==0);
immediate.begin(1,false,180);immediate.sample(181);check(immediate.value==1);
immediate.begin(181,true,150);immediate.sample(196);check(immediate.value<1);
immediate.sample(331);check(immediate.value==0&&!immediate.moving);
bk::LayoutMotion m;m.begin(100,true,220);m.sample(210);check(std::abs(m.value-.5)<.001&&m.moving);
double before=m.value;m.begin(210,false,180);check(m.value==before);m.sample(390);check(m.value==1&&!m.moving);
m.begin(400,true,0);check(m.value==0&&!m.moving);m.begin(500,false,180);m.sample(560);before=m.value;m.begin(560,true,220);check(m.value==before);m.sample(780);check(m.value==0&&!m.moving);
bk::AutoDim d;d.reset(200);d.wait(0,60);check(d.due==60000);d.fade(60000,80,300,true);d.sample(60150);check(d.alpha==140);d.fade(60150,200,150,false);d.sample(60300);check(d.alpha==200&&d.state==bk::DimState::Active);
std::cout<<failed<<" layout failures\n";return failed?1:0;}
