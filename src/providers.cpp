#include "core.h"
#include <winrt/Windows.Devices.Enumeration.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <setupapi.h>
#include <hidsdi.h>
#include <hidpi.h>
#include <memory>
#include <winrt/Windows.Devices.Bluetooth.h>
using namespace winrt::Windows::Devices::Enumeration;
namespace bk { void enrichWindowsBattery(std::vector<Device>&);
std::vector<Device> enumerateBluetooth(std::stop_token stop){std::vector<Device> out;auto props=winrt::single_threaded_vector<winrt::hstring>({L"System.Devices.Aep.IsConnected",L"System.Devices.Aep.Bluetooth.Le.IsConnectable",L"System.Devices.BatteryLife"});auto selector=winrt::Windows::Devices::Bluetooth::BluetoothDevice::GetDeviceSelectorFromConnectionStatus(winrt::Windows::Devices::Bluetooth::BluetoothConnectionStatus::Connected); auto le=winrt::Windows::Devices::Bluetooth::BluetoothLEDevice::GetDeviceSelectorFromConnectionStatus(winrt::Windows::Devices::Bluetooth::BluetoothConnectionStatus::Connected); auto combined=std::wstring(1,L'(')+selector.c_str()+L") OR ("+le.c_str()+L")"; auto op=DeviceInformation::FindAllAsync(combined,props);auto deadline=std::chrono::steady_clock::now()+std::chrono::seconds(8);while(op.Status()==winrt::Windows::Foundation::AsyncStatus::Started){if(stop.stop_requested()||std::chrono::steady_clock::now()>deadline){op.Cancel();return out;}Sleep(25);}for(auto const& info:op.GetResults()){if(stop.stop_requested())break;auto p=info.Properties();bool connected=true;if(p.HasKey(L"System.Devices.Aep.IsConnected"))connected=winrt::unbox_value_or<bool>(p.Lookup(L"System.Devices.Aep.IsConnected"),false);if(!connected)continue;Device d;d.connected=ConnectionState::Connected;d.id=info.Id();d.name=info.Name();d.provider=L"Windows Bluetooth";d.connection=L"Bluetooth";d.status=L"Battery unavailable";if(p.HasKey(L"System.Devices.BatteryLife")){auto v=p.Lookup(L"System.Devices.BatteryLife");auto pv=v.try_as<winrt::Windows::Foundation::IPropertyValue>();if(pv){using winrt::Windows::Foundation::PropertyType;try{int b=-1;if(pv.Type()==PropertyType::UInt32)b=(int)pv.GetUInt32();else if(pv.Type()==PropertyType::UInt8)b=pv.GetUInt8();else if(pv.Type()==PropertyType::Int32)b=pv.GetInt32();d.battery=validBattery(b);}catch(...){}}}if(d.battery)d.status=L"Connected";out.push_back(std::move(d));}enrichWindowsBattery(out);return out;}
std::vector<Device> enumerateReceiver(std::stop_token); std::vector<Device> enumerateHid(std::stop_token stop){return enumerateReceiver(stop);}
}
#include "windows_battery.inc"

