#include <initguid.h>
#include <devpkey.h>
#include <map>
namespace bk {
// Windows Bluetooth driver battery property, joined only by physical Container ID.
static const DEVPROPKEY BatteryKey={{0x104ea319,0x6ee2,0x4701,{0xbd,0x47,0x8d,0xdb,0xf4,0x25,0xbb,0xe5}},2};
static const DEVPROPKEY BatteryTimeKey={BatteryKey.fmtid,7};
void enrichWindowsBattery(std::vector<Device>& devices){
 auto set=SetupDiGetClassDevsW(nullptr,nullptr,nullptr,DIGCF_PRESENT|DIGCF_ALLCLASSES);
 if(set==INVALID_HANDLE_VALUE)return;
 struct Sample{GUID container;int level;FILETIME time;std::wstring instance;}; std::vector<Sample> samples;
 for(DWORD i=0;;++i){SP_DEVINFO_DATA node{sizeof(node)};if(!SetupDiEnumDeviceInfo(set,i,&node))break;DEVPROPTYPE type;DWORD size;GUID cid{};BYTE level{};FILETIME time{};
 if(!SetupDiGetDevicePropertyW(set,&node,&DEVPKEY_Device_ContainerId,&type,(BYTE*)&cid,sizeof(cid),&size,0)||type!=DEVPROP_TYPE_GUID)continue;
 if(!SetupDiGetDevicePropertyW(set,&node,&BatteryKey,&type,&level,sizeof(level),&size,0)||type!=DEVPROP_TYPE_BYTE||level>100)continue;
 if(!SetupDiGetDevicePropertyW(set,&node,&BatteryTimeKey,&type,(BYTE*)&time,sizeof(time),&size,0)||type!=DEVPROP_TYPE_FILETIME)continue;
 wchar_t instance[1024]{};SetupDiGetDeviceInstanceIdW(set,&node,instance,1024,nullptr);samples.push_back({cid,level,time,instance});}
 SetupDiDestroyDeviceInfoList(set);
 FILETIME now;GetSystemTimeAsFileTime(&now);ULARGE_INTEGER current;current.LowPart=now.dwLowDateTime;current.HighPart=now.dwHighDateTime;
 for(auto&d:devices){if(d.provider!=L"Windows Bluetooth")continue;try{std::wstring address;auto dash=d.id.rfind(L'-');if(dash!=std::wstring::npos){for(auto c:d.id.substr(dash+1))if(iswxdigit(c))address+=towupper(c);}for(auto&sample:samples){std::wstring instance=sample.instance;for(auto&c:instance)c=towupper(c);if(address.size()==12&&instance.find(address)!=std::wstring::npos){ULARGE_INTEGER stamp;stamp.LowPart=sample.time.dwLowDateTime;stamp.HighPart=sample.time.dwHighDateTime;d.battery=sample.level;d.status=current.QuadPart>=stamp.QuadPart&&current.QuadPart-stamp.QuadPart<3600ULL*10000000?L"Connected · Windows battery":L"Stale · Windows cached battery";}}if(d.battery)continue;auto op=DeviceInformation::CreateFromIdAsync(d.id,winrt::single_threaded_vector<winrt::hstring>({L"System.Devices.ContainerId",L"System.Devices.DeviceInstanceId"}));auto end=std::chrono::steady_clock::now()+std::chrono::seconds(2);while(op.Status()==winrt::Windows::Foundation::AsyncStatus::Started&&std::chrono::steady_clock::now()<end)Sleep(10);if(op.Status()!=winrt::Windows::Foundation::AsyncStatus::Completed){op.Cancel();continue;}auto info=op.GetResults();auto props=info.Properties();GUID cid{}; if(props.HasKey(L"System.Devices.ContainerId"))cid=winrt::unbox_value<winrt::guid>(props.Lookup(L"System.Devices.ContainerId")); else {auto instance=props.HasKey(L"System.Devices.DeviceInstanceId")?winrt::unbox_value<winrt::hstring>(props.Lookup(L"System.Devices.DeviceInstanceId")):winrt::hstring(d.id);auto set2=SetupDiCreateDeviceInfoList(nullptr,nullptr);SP_DEVINFO_DATA node{sizeof(node)};DEVPROPTYPE type;DWORD bytes;SP_DEVICE_INTERFACE_DATA iface{sizeof(iface)};if(SetupDiOpenDeviceInterfaceW(set2,d.id.c_str(),0,&iface)){DWORD required=0;SetupDiGetDeviceInterfaceDetailW(set2,&iface,nullptr,0,&required,nullptr);std::vector<BYTE> buf(required);if(required){auto detail=(SP_DEVICE_INTERFACE_DETAIL_DATA_W*)buf.data();detail->cbSize=sizeof(*detail);SetupDiGetDeviceInterfaceDetailW(set2,&iface,detail,required,nullptr,&node);}}else SetupDiOpenDeviceInfoW(set2,instance.c_str(),nullptr,0,&node);if(node.DevInst)SetupDiGetDevicePropertyW(set2,&node,&DEVPKEY_Device_ContainerId,&type,(BYTE*)&cid,sizeof(cid),&bytes,0);SetupDiDestroyDeviceInfoList(set2);}const Sample* best=nullptr;for(auto&s:samples)if((IsEqualGUID(cid,s.container)||[&]{std::wstring id=d.id;std::wstring instance=s.instance;for(auto&c:id)c=towupper(c);for(auto&c:instance)c=towupper(c);auto pos=id.find(L"DEV_");if(pos==std::wstring::npos||id.size()<pos+16)return false;return instance.find(id.substr(pos+4,12))!=std::wstring::npos;}())&&(!best||CompareFileTime(&s.time,&best->time)>0))best=&s;if(!best)continue;ULARGE_INTEGER stamp;stamp.LowPart=best->time.dwLowDateTime;stamp.HighPart=best->time.dwHighDateTime;d.battery=best->level;d.status=current.QuadPart>=stamp.QuadPart&&current.QuadPart-stamp.QuadPart<=3600ULL*10000000?L"Connected · Windows battery":L"Stale · Windows cached battery";}catch(...){}}
}
}






