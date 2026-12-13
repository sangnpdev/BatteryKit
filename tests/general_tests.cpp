#include "core.h"
#include "startup.h"
#include <iostream>
int main(){int failures=0;auto check=[&](bool v){if(!v)++failures;};
check(bk::widgetShouldShow(false,true,1));check(!bk::widgetShouldShow(false,true,0));check(bk::widgetShouldShow(false,false,0));check(!bk::widgetShouldShow(true,false,2));check(!bk::widgetShouldShow(true,true,2));
check(bk::Config{}.autoHideNoDevices&&!bk::Config{}.startWithWindows);
check(bk::Device{}.connected==bk::ConnectionState::Unknown);
auto key=LR"(Software\BatteryKitTest-)"+std::to_wstring(GetCurrentProcessId());
auto path=LR"(C:\Program Files\Battery Kit\BatteryKit.exe)";
check(bk::setStartup(true,key.c_str(),path)==ERROR_SUCCESS);check(bk::startupEnabled(key.c_str()));
wchar_t value[512]{};DWORD bytes=sizeof(value);check(RegGetValueW(HKEY_CURRENT_USER,key.c_str(),L"BatteryKit",RRF_RT_REG_SZ,nullptr,value,&bytes)==ERROR_SUCCESS);check(value==bk::startupCommand(path));check(value[0]==wchar_t(34)&&value[wcslen(value)-1]==wchar_t(34));
check(bk::setStartup(true,key.c_str(),LR"(D:\Moved App\BatteryKit.exe)")==ERROR_SUCCESS);bytes=sizeof(value);RegGetValueW(HKEY_CURRENT_USER,key.c_str(),L"BatteryKit",RRF_RT_REG_SZ,nullptr,value,&bytes);check(value==bk::startupCommand(LR"(D:\Moved App\BatteryKit.exe)"));
check(bk::setStartup(false,key.c_str())==ERROR_SUCCESS);check(!bk::startupEnabled(key.c_str()));check(bk::setStartup(false,key.c_str())==ERROR_SUCCESS);RegDeleteKeyW(HKEY_CURRENT_USER,key.c_str());
std::cout<<failures<<" general failures\n";return failures?1:0;}
