#include "startup.h"
#include <vector>
namespace bk {
std::wstring executablePath(){std::vector<wchar_t> path(32768);auto n=GetModuleFileNameW(nullptr,path.data(),(DWORD)path.size());return n&&n<path.size()?std::wstring(path.data(),n):std::wstring{};}
std::wstring startupCommand(const std::wstring& path){return std::wstring(1,wchar_t(34))+path+wchar_t(34);}
// Isolate Explorer's optional StartupApproved state. Never write this key.
bool startupBlockedByWindows(){BYTE state[32]{};DWORD bytes=sizeof(state);return RegGetValueW(HKEY_CURRENT_USER,LR"(Software\Microsoft\Windows\CurrentVersion\Explorer\StartupApproved\Run)",L"BatteryKit",RRF_RT_REG_BINARY,nullptr,state,&bytes)==ERROR_SUCCESS&&bytes>=1&&(state[0]==3||state[0]==7);}
bool startupEnabled(const wchar_t* key){DWORD type=0,bytes=0;if(RegGetValueW(HKEY_CURRENT_USER,key,L"BatteryKit",RRF_RT_REG_SZ,&type,nullptr,&bytes)!=ERROR_SUCCESS||bytes<sizeof(wchar_t)||bytes>65536)return false;std::vector<wchar_t> value(bytes/sizeof(wchar_t)+1);if(RegGetValueW(HKEY_CURRENT_USER,key,L"BatteryKit",RRF_RT_REG_SZ,nullptr,value.data(),&bytes)!=ERROR_SUCCESS)return false;return value[0]!=0&&(std::wstring(key)!=RunKey||!startupBlockedByWindows());}
LSTATUS setStartup(bool enabled,const wchar_t* key,const std::wstring& path){if(enabled&&std::wstring(key)==RunKey&&startupBlockedByWindows())return ERROR_ACCESS_DISABLED_BY_POLICY;HKEY handle{};auto result=RegCreateKeyExW(HKEY_CURRENT_USER,key,0,nullptr,0,KEY_SET_VALUE,nullptr,&handle,nullptr);if(result!=ERROR_SUCCESS)return result;if(enabled){if(path.empty()){RegCloseKey(handle);return ERROR_INVALID_PARAMETER;}auto command=startupCommand(path);result=RegSetValueExW(handle,L"BatteryKit",0,REG_SZ,(const BYTE*)command.c_str(),(DWORD)((command.size()+1)*sizeof(wchar_t)));}else{result=RegDeleteValueW(handle,L"BatteryKit");if(result==ERROR_FILE_NOT_FOUND)result=ERROR_SUCCESS;}RegCloseKey(handle);return result;}
}
