#include "core.h"
#include "vxe.h"
#include <iostream>
#include <thread>
int main(){int failures=0,checks=0;auto check=[&](bool b){++checks;if(!b)++failures;};check(!bk::validBattery(-1));check(!bk::validBattery(101));check(bk::validBattery(0)==0);check(bk::validBattery(100)==100);check(bk::batteryBand({},30,15)==0);check(bk::batteryBand(15,30,15)==3);check(bk::batteryBand(16,30,15)==2);check(bk::batteryBand(31,30,15)==1);
// Captured locally from 373B:10C9, matched against vendor web driver.
std::array<unsigned char,17> reply{8,4,0,0,0,2,0x5a,0,0x0f,0xbb,0,0,0,0,0,0,0x23};auto parsed=bk::parseVxe(reply);check(parsed&&parsed->percent==90&&!parsed->charging);auto r=reply;r[7]=1;check(bk::parseVxe(r)->charging);r=reply;r[6]=101;check(!bk::parseVxe(r));r=reply;r[1]=5;check(!bk::parseVxe(r));r=reply;r[8]=r[9]=0;check(!bk::parseVxe(r));check(!bk::parseVxe(std::span(reply).first(9)));r=reply;r[6]=0;check(bk::parseVxe(r)->percent==0);r[6]=100;check(bk::parseVxe(r)->percent==100);auto command=bk::vxeCommand();unsigned sum=0;for(auto b:command)sum+=b;check(sum==0x55);
std::stop_source cancelled;cancelled.request_stop();check(bk::enumerateHid(cancelled.get_token()).empty());std::cout<<checks<<" checks, "<<failures<<" failures\n";return failures?1:0;}
