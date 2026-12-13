# BatteryKit
Native Windows battery widget, C++20 / Win32 / Direct2D / DirectWrite.

**Status: incomplete engineering build 0.1.0; does not meet the full product Definition of Done.** Bluetooth reads Windows-reported battery properties when supplied. A narrowly matched 373B:10C9 NearLink receiver adapter reads battery with a verified status query. Other HID protocols remain unsupported. No simulated battery values.

Run BatteryKit.exe. Right-click the widget or tray icon for Settings, refresh, position lock, click-through and exit. Settings provides aliases, visibility, light/dark theme, width, footer and refresh interval. Devices with unavailable battery remain visible as --%. The tray always remains available to recover click-through.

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

Receiver update: 373B:10C9 battery-only HID adapter enabled after local capture; 90% confirmed by user against vendor web driver. Container-based dedup, overlapped timeout/cancellation, capped retry backoff. C30 reads the live Windows battery property; values change with hardware. See docs/ATK_PROTOCOL.md; previous no-HID-query statements describe the initial build and are superseded for this specific receiver.

Adaptive layout is the default: horizontal pill (34 DIP high) at startup, compact vertical (240 DIP wide) only while hovered. Leaving starts collapse immediately (150 ms); hover expands in 180 ms. Auto Dim independently reduces opacity after 60 seconds outside. Idle alpha is 40% of configured normal alpha. Shared timers animate size, rounded corners and opacity, then stop. Right-click or use the tray for refresh and Settings. Settings offers Adaptive, Always Compact Vertical, Always Horizontal Pill and Classic, anchors and live layout controls. Click-through suspends collapse/dimming; disable it through the tray to restore hover.

Release executable: build/Release/BatteryKit.exe. Portable package: BatteryKit-0.1.0-windows-x64.zip. See docs/UI_DESIGN.md and docs/layout-verification.json for measured layout and resource results.

Background: #1E1E20 at 10% in both layouts with a 5% border. Text/icons/progress use independent opaque drawing. Background opacity previews in Settings; global Auto Dim remains separate. Shadow and blur are disabled.

General Settings: Start with Windows uses the current-user Run key; Auto Hide When No Devices defaults on. Only confirmed connected peripherals are shown, including --% if battery is unavailable. Manual hide persists independently. See docs/GENERAL.md for receiver timeout/backoff and Windows startup limitations.
