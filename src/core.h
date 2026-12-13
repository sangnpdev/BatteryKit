#pragma once
#include <windows.h>
#include <string>
#include <vector>
#include <optional>
#include <filesystem>
#include <chrono>
#include <stop_token>
namespace bk {
enum class ConnectionState { Unknown, Connected, Disconnected };
struct Device { ConnectionState connected=ConnectionState::Unknown; std::wstring id,name,provider,connection,status; std::optional<int> battery; unsigned vid{},pid{},usagePage{},usage{}; };
struct Preferences { std::wstring alias; bool visible=true; int order=0; };
struct Config { int schema=1,x=80,y=80,width=240,interval=60,warning=30,critical=15,fontSize=13,opacity=245,idleSeconds=60,idleOpacity=40,fadeInMs=150,fadeOutMs=300; int displayMode=0,expandMs=180,collapseMs=150,iconSize=18,cornerRadius=14,anchor=0,backgroundOpacity=10; bool autoCollapse=true,animations=true,showIcons=true,showProgress=true,showNames=true; bool startWithWindows=false,autoHideNoDevices=true; bool autoDim=true,restoreHover=true; bool top=true,locked=false,clickThrough=false,light=false,showFooter=true,hideUnknown=false,notifications=true,fullscreen=false,hidden=false; };
inline bool widgetShouldShow(bool manualHidden,bool autoHide,size_t count){return !manualHidden&&(!autoHide||count>0);}
int batteryBand(std::optional<int> level,int warning,int critical);
std::optional<int> validBattery(int level);
std::filesystem::path configRoot();
Config loadConfig();
void saveConfig(const Config&);
Preferences preference(const std::wstring& id);
void savePreference(const std::wstring& id,const Preferences&);
std::vector<Device> enumerateBluetooth(std::stop_token);
std::vector<Device> enumerateHid(std::stop_token);
std::wstring diagnostics(const std::vector<Device>&);
void atomicWrite(const std::filesystem::path&,const std::wstring&);
}
