#include "core.h"
#include "vxe.h"
#include <setupapi.h>
#include <hidsdi.h>
#include <hidpi.h>
#include <initguid.h>
#include <devpkey.h>
#include <objbase.h>
#include <sstream>
#include <map>
namespace bk {
struct Handle { HANDLE h; ~Handle(){if(h!=INVALID_HANDLE_VALUE&&h)CloseHandle(h);} };
bool transfer(HANDLE h,bool write,std::vector<BYTE>& bytes,DWORD& count,std::stop_token stop,DWORD timeout){
 Handle event{CreateEventW(nullptr,TRUE,FALSE,nullptr)};if(!event.h)return false;OVERLAPPED ov{};ov.hEvent=event.h;BOOL ok=write?WriteFile(h,bytes.data(),(DWORD)bytes.size(),&count,&ov):ReadFile(h,bytes.data(),(DWORD)bytes.size(),&count,&ov);if(ok)return true;if(GetLastError()!=ERROR_IO_PENDING)return false;auto deadline=GetTickCount64()+timeout;while(!stop.stop_requested()&&GetTickCount64()<deadline){auto result=WaitForSingleObject(event.h,10);if(result==WAIT_OBJECT_0)return GetOverlappedResult(h,&ov,&count,FALSE)!=FALSE;if(result==WAIT_FAILED)break;}CancelIoEx(h,&ov);GetOverlappedResult(h,&ov,&count,TRUE);SetLastError(stop.stop_requested()?ERROR_CANCELLED:WAIT_TIMEOUT);return false;
}
std::vector<Device> enumerateReceiver(std::stop_token stop){
 std::vector<Device> result;GUID guid;HidD_GetHidGuid(&guid);auto set=SetupDiGetClassDevsW(&guid,nullptr,nullptr,DIGCF_PRESENT|DIGCF_DEVICEINTERFACE);if(set==INVALID_HANDLE_VALUE)return result;
 struct Retry{unsigned failures=0;ULONGLONG next=0;};static std::map<std::wstring,Retry> retries;std::map<std::wstring,size_t> groups;std::wostringstream log;
 for(DWORD i=0;!stop.stop_requested();++i){SP_DEVICE_INTERFACE_DATA iface{sizeof(iface)};if(!SetupDiEnumDeviceInterfaces(set,nullptr,&guid,i,&iface))break;DWORD size=0;SetupDiGetDeviceInterfaceDetailW(set,&iface,nullptr,0,&size,nullptr);if(!size)continue;std::vector<BYTE> storage(size);auto detail=(SP_DEVICE_INTERFACE_DETAIL_DATA_W*)storage.data();detail->cbSize=sizeof(*detail);SP_DEVINFO_DATA node{sizeof(node)};if(!SetupDiGetDeviceInterfaceDetailW(set,&iface,detail,size,nullptr,&node))continue;Handle meta{CreateFileW(detail->DevicePath,0,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_EXISTING,0,nullptr)};if(meta.h==INVALID_HANDLE_VALUE)continue;HIDD_ATTRIBUTES attr{sizeof(attr)};if(!HidD_GetAttributes(meta.h,&attr)||attr.VendorID!=0x373b||attr.ProductID!=0x10c9)continue;
 wchar_t product[256]{},manufacturer[256]{},instance[1024]{},parent[1024]{};HidD_GetProductString(meta.h,product,sizeof(product));HidD_GetManufacturerString(meta.h,manufacturer,sizeof(manufacturer));SetupDiGetDeviceInstanceIdW(set,&node,instance,1024,nullptr);DEVPROPTYPE type;DWORD needed;GUID container{};SetupDiGetDevicePropertyW(set,&node,&DEVPKEY_Device_ContainerId,&type,(BYTE*)&container,sizeof(container),&needed,0);SetupDiGetDevicePropertyW(set,&node,&DEVPKEY_Device_Parent,&type,(BYTE*)parent,sizeof(parent),&needed,0);wchar_t cid[40]{};StringFromGUID2(container,cid,40);std::wstring key=container!=GUID{}?cid:parent;if(key.empty())key=instance;
 PHIDP_PREPARSED_DATA pp=nullptr;HIDP_CAPS caps{};bool report8=false;std::wstring reportIds;
 if(HidD_GetPreparsedData(meta.h,&pp)){HidP_GetCaps(pp,&caps);for(auto reportType:{HidP_Input,HidP_Output,HidP_Feature}){USHORT n=reportType==HidP_Input?caps.NumberInputValueCaps:reportType==HidP_Output?caps.NumberOutputValueCaps:caps.NumberFeatureValueCaps;std::vector<HIDP_VALUE_CAPS> values(n);if(n&&HidP_GetValueCaps(reportType,values.data(),&n,pp)==HIDP_STATUS_SUCCESS)for(auto&v:values){reportIds+=std::to_wstring(reportType)+L":"+std::to_wstring(v.ReportID)+L" ";if(reportType==HidP_Output&&v.ReportID==8)report8=true;}}USHORT nb=caps.NumberOutputButtonCaps;std::vector<HIDP_BUTTON_CAPS> buttons(nb);if(nb&&HidP_GetButtonCaps(HidP_Output,buttons.data(),&nb,pp)==HIDP_STATUS_SUCCESS)for(auto&b:buttons){reportIds+=L"output-button:"+std::to_wstring(b.ReportID)+L" ";if(b.ReportID==8)report8=true;}HidD_FreePreparsedData(pp);}
 log<<L"Product: "<<product<<L" Manufacturer: "<<manufacturer<<L"\nInstance: "<<instance<<L"\nContainer: "<<cid<<L" Parent: "<<parent<<L"\nPath: "<<detail->DevicePath<<L"\nUsage: "<<std::hex<<caps.UsagePage<<L"/"<<caps.Usage<<std::dec<<L" Input/Output/Feature bytes: "<<caps.InputReportByteLength<<L"/"<<caps.OutputReportByteLength<<L"/"<<caps.FeatureReportByteLength<<L" report IDs (0=input,1=output,2=feature): "<<reportIds<<L"\n";
 if(caps.UsagePage!=0xff02||caps.Usage!=2)continue;
 size_t index;if(auto found=groups.find(key);found!=groups.end())index=found->second;else{index=result.size();groups[key]=index;Device d;d.id=L"receiver:"+key;d.name=product;d.vid=attr.VendorID;d.pid=attr.ProductID;d.usagePage=caps.UsagePage;d.usage=caps.Usage;d.provider=L"VXE USB HID";d.connection=L"USB receiver";d.status=L"No compatible output report";result.push_back(d);}auto&d=result[index];if(d.battery||!report8||caps.OutputReportByteLength!=17||caps.InputReportByteLength<10||caps.InputReportByteLength>1024)continue;
 auto& retry=retries[key];if(GetTickCount64()<retry.next){d.status=L"Battery unavailable · retry backoff";continue;}retry.failures=std::min(retry.failures+1,4u);retry.next=GetTickCount64()+15000ULL*(1ULL<<retry.failures);Handle io{CreateFileW(detail->DevicePath,GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_EXISTING,FILE_FLAG_OVERLAPPED,nullptr)};if(io.h==INVALID_HANDLE_VALUE){d.status=L"HID open error "+std::to_wstring(GetLastError());continue;}
 auto command=vxeCommand();std::vector<BYTE> request(command.begin(),command.end());DWORD count=0;
 if(!transfer(io.h,true,request,count,stop,200)){d.status=L"HID write error "+std::to_wstring(GetLastError());continue;}
 auto deadline=GetTickCount64()+300;d.status=L"No battery reply · asleep/off or timeout";while(!stop.stop_requested()&&GetTickCount64()<deadline){std::vector<BYTE> response(caps.InputReportByteLength);if(!transfer(io.h,false,response,count,stop,50))continue;response.resize(count);if(auto battery=parseVxe(response)){retry={};d.connected=ConnectionState::Connected;d.battery=battery->percent;d.status=battery->charging?L"Charging":L"Connected";log<<L"Verified reply: ";for(auto byte:response)log<<std::hex<<(int)byte<<L" ";log<<std::dec<<L"\n";break;}}
 }for(auto it=retries.begin();it!=retries.end();)if(!groups.contains(it->first))it=retries.erase(it);else ++it;SetupDiDestroyDeviceInfoList(set);try{atomicWrite(configRoot()/L"receiver-local.txt",log.str());}catch(...){}return result;
}
}




