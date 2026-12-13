#include "core.h"
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <fstream>
#include <sstream>
#include <algorithm>
using namespace winrt::Windows::Data::Json;
namespace bk {
std::optional<int> validBattery(int v){ if(v<0||v>100)return {};return v; }
int batteryBand(std::optional<int> v,int w,int c){return !v?0:*v<=c?3:*v<=w?2:1;}
std::filesystem::path configRoot(){ wchar_t exe[MAX_PATH];GetModuleFileNameW(nullptr,exe,MAX_PATH);auto p=std::filesystem::path(exe).parent_path();if(std::filesystem::exists(p/L"portable.flag"))return p/L"data";wchar_t* env=nullptr;size_t n=0;_wdupenv_s(&env,&n,L"LOCALAPPDATA");p=env?env:L".";free(env);return p/L"BatteryKit";}
void atomicWrite(const std::filesystem::path& p,const std::wstring& value){std::filesystem::create_directories(p.parent_path());auto tmp=p;tmp+=L".tmp";auto s=winrt::to_string(value);{std::ofstream f(tmp,std::ios::binary|std::ios::trunc);f.write(s.data(),s.size());f.flush();if(!f)throw std::runtime_error("Configuration write failed");}if(!MoveFileExW(tmp.c_str(),p.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))throw std::runtime_error("Configuration replace failed");}
JsonObject read(const std::filesystem::path& p){std::ifstream f(p,std::ios::binary);if(!f)return {};std::string s((std::istreambuf_iterator<char>(f)),{});return JsonObject::Parse(winrt::to_hstring(s));}
Config loadConfig(){Config c;try{auto o=read(configRoot()/L"config.json");if(o.GetNamedNumber(L"schema",1)!=1)return c;
#define NUM(k,lo,hi) c.k=std::clamp((int)o.GetNamedNumber(L#k,c.k),lo,hi)
NUM(x,-32000,32000);NUM(y,-32000,32000);NUM(width,180,800);NUM(interval,15,300);NUM(warning,1,100);NUM(critical,0,c.warning);NUM(fontSize,10,28);NUM(opacity,80,255);NUM(idleSeconds,1,86400);NUM(idleOpacity,5,100);NUM(fadeInMs,0,5000);NUM(fadeOutMs,0,5000);NUM(displayMode,0,3);NUM(expandMs,0,5000);NUM(collapseMs,0,5000);NUM(iconSize,10,32);NUM(cornerRadius,0,40);NUM(anchor,0,4);NUM(backgroundOpacity,1,100);
#undef NUM
if(c.collapseMs==220)c.collapseMs=150;
if(!o.HasKey(L"displayMode")){c.width=240;c.fontSize=13;if(!o.HasKey(L"idleOpacity")||c.idleOpacity==25)c.idleOpacity=40;if(c.fadeOutMs==400)c.fadeOutMs=300;}
#define BOOL(k) c.k=o.GetNamedBoolean(L#k,c.k)
BOOL(startWithWindows);BOOL(autoHideNoDevices);BOOL(autoCollapse);BOOL(animations);BOOL(showIcons);BOOL(showProgress);BOOL(showNames);BOOL(autoDim);BOOL(restoreHover);BOOL(top);BOOL(locked);BOOL(clickThrough);BOOL(light);BOOL(showFooter);BOOL(hideUnknown);BOOL(notifications);BOOL(fullscreen);BOOL(hidden);
#undef BOOL
}catch(...){ }return c;}
void saveConfig(const Config& c){JsonObject o;
#define NUM(k) o.SetNamedValue(L#k,JsonValue::CreateNumberValue(c.k))
NUM(schema);NUM(x);NUM(y);NUM(width);NUM(interval);NUM(warning);NUM(critical);NUM(fontSize);NUM(opacity);NUM(idleSeconds);NUM(idleOpacity);NUM(fadeInMs);NUM(fadeOutMs);NUM(displayMode);NUM(expandMs);NUM(collapseMs);NUM(iconSize);NUM(cornerRadius);NUM(anchor);NUM(backgroundOpacity);
#undef NUM
#define BOOL(k) o.SetNamedValue(L#k,JsonValue::CreateBooleanValue(c.k))
BOOL(startWithWindows);BOOL(autoHideNoDevices);BOOL(autoCollapse);BOOL(animations);BOOL(showIcons);BOOL(showProgress);BOOL(showNames);BOOL(autoDim);BOOL(restoreHover);BOOL(top);BOOL(locked);BOOL(clickThrough);BOOL(light);BOOL(showFooter);BOOL(hideUnknown);BOOL(notifications);BOOL(fullscreen);BOOL(hidden);
#undef BOOL
atomicWrite(configRoot()/L"config.json",o.Stringify().c_str());}
Preferences preference(const std::wstring& id){Preferences p;try{auto o=read(configRoot()/L"devices.json");if(o.HasKey(id)){auto d=o.GetNamedObject(id);p.alias=d.GetNamedString(L"alias",L"");p.visible=d.GetNamedBoolean(L"visible",true);p.order=(int)d.GetNamedNumber(L"order",0);}}catch(...){}return p;}
void savePreference(const std::wstring& id,const Preferences& p){JsonObject o;try{o=read(configRoot()/L"devices.json");}catch(...){}JsonObject d;d.SetNamedValue(L"alias",JsonValue::CreateStringValue(p.alias));d.SetNamedValue(L"visible",JsonValue::CreateBooleanValue(p.visible));d.SetNamedValue(L"order",JsonValue::CreateNumberValue(p.order));o.SetNamedValue(id,d);atomicWrite(configRoot()/L"devices.json",o.Stringify().c_str());}
std::wstring diagnostics(const std::vector<Device>& ds){std::wostringstream s;s<<L"BatteryKit 0.1.0 — battery diagnostics; identifiers redacted\n";for(auto& d:ds)s<<d.name<<L" | "<<d.provider<<L" | "<<d.connection<<L" | "<<d.status<<L" | VID/PID "<<std::hex<<d.vid<<L"/"<<d.pid<<L" usage "<<d.usagePage<<L"/"<<d.usage<<std::dec<<L" | connection evidence "<<(d.connected==ConnectionState::Connected?L"confirmed":d.connected==ConnectionState::Disconnected?L"disconnected":L"unknown")<<L" | battery "<<(d.battery?std::to_wstring(*d.battery):L"unavailable")<<L"\n";return s.str();}
}
