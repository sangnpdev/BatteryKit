#pragma once
#include <windows.h>
#include <string>
namespace bk {
inline constexpr auto RunKey=LR"(Software\Microsoft\Windows\CurrentVersion\Run)";
std::wstring executablePath();
std::wstring startupCommand(const std::wstring& path);
bool startupBlockedByWindows();
bool startupEnabled(const wchar_t* key=RunKey);
LSTATUS setStartup(bool enabled,const wchar_t* key=RunKey,const std::wstring& path=executablePath());
}
