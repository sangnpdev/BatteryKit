// Real Win32 window lifecycle with fixture results; production providers stay untouched.
#define wWinMain batteryKitEntryForTest
#include "../src/main.cpp"
#undef wWinMain
#include <iostream>
int main(){winrt::init_apartment(winrt::apartment_type::single_threaded);int failures=0;auto check=[&](bool v){if(!v)++failures;};App state;app=&state;state.config.autoDim=false;state.config.animations=false;D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,&state.factory);DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory),(IUnknown**)&state.write);
WNDCLASSW cls{};cls.hInstance=GetModuleHandleW(nullptr);cls.lpfnWndProc=proc;cls.lpszClassName=L"BatteryKitVisibilityTest";RegisterClassW(&cls);state.window=CreateWindowExW(WS_EX_LAYERED|WS_EX_TOOLWINDOW,cls.lpszClassName,L"Test",WS_POPUP,80,80,185,34,nullptr,nullptr,cls.hInstance,nullptr);
auto foreground=GetForegroundWindow();auto publish=[&](std::vector<bk::Device> devices){state.pending=std::move(devices);SendMessageW(state.window,Results,0,0);};state.updateVisibility();check(!IsWindowVisible(state.window));publish({});check(!IsWindowVisible(state.window));
bk::Device connected;connected.id=L"fixture";connected.name=L"Connected without battery";connected.connected=bk::ConnectionState::Connected;publish({connected});check(IsWindowVisible(state.window));check(state.visible().size()==1&&!state.visible()[0].battery);check(GetForegroundWindow()==foreground);
state.config.hidden=true;state.updateVisibility();publish({connected});check(!IsWindowVisible(state.window));state.config.hidden=false;state.updateVisibility();check(IsWindowVisible(state.window));
bk::Device receiver;receiver.id=L"receiver-fixture";receiver.name=L"Receiver without connection evidence";publish({receiver});check(!IsWindowVisible(state.window));check(state.visible().empty());publish({connected,receiver});check(state.visible().size()==1&&IsWindowVisible(state.window));publish({});check(!IsWindowVisible(state.window));check(!state.layout.moving);
state.config.autoHideNoDevices=false;state.updateVisibility();check(IsWindowVisible(state.window));state.config.hidden=true;state.updateVisibility();check(!IsWindowVisible(state.window));state.config.autoHideNoDevices=true;state.config.hidden=false;publish({connected});check(IsWindowVisible(state.window));RECT r;GetWindowRect(state.window,&r);check(r.bottom-r.top==34);
DestroyWindow(state.window);std::cout<<failures<<" visibility failures\n";return failures?1:0;}
