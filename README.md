# BatteryKit
Native Windows battery widget, C++20 / Win32 / Direct2D / DirectWrite.

**Status: incomplete engineering build 0.1.0; does not meet the full product Definition of Done.** Bluetooth reads Windows-reported battery properties when supplied. HID discovery is read-only; no vendor battery commands are enabled. No simulated battery values.

Run BatteryKit.exe. Right-click the widget or tray icon for Settings, refresh, position lock, click-through and exit. Settings provides aliases, visibility, light/dark theme, width, footer and refresh interval. Unknown devices are hidden by default; disable this in Settings to inspect them. The tray always remains available to recover click-through.

Build with MSVC and Windows SDK (C++/WinRT included):
```powershell
cmake --preset windows-release
cmake --build --preset windows-release
ctest --preset windows-release
```
This environment used Visual Studio 18 2026. Adjust the preset generator for other Visual Studio installations. No downloaded runtime or third-party library is required. MSVC runtime is linked statically.

Configuration: %LOCALAPPDATA%/BatteryKit/config.json and devices.json. Create portable.flag beside the executable to use data/ instead. Remove that folder and the portable directory to uninstall. No startup registry entries are written.

Diagnostics: BatteryKit.exe --export-diagnostics writes diagnostics.txt to the configuration folder; --list-devices, --diagnostics, --version and --help print to the parent console. Export omits device paths and identifiers but retains device product names.

See docs/ROADMAP.md for outstanding requirements and docs/PERFORMANCE.md for measured results.

Receiver update: 373B:10C9 battery-only HID adapter enabled after local capture; 90% confirmed by user against vendor web driver. Container-based dedup, overlapped timeout/cancellation, capped retry backoff. C30 remains 50%. See docs/ATK_PROTOCOL.md; previous no-HID-query statements describe the initial build and are superseded for this specific receiver.
