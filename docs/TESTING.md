# TESTING

CTest core passed: battery range and threshold assertions plus real read-only HID enumeration smoke test. Physical battery, Bluetooth connection lifecycle, DPI matrix, multi-monitor, graphics loss, long-run leaks and tray lifecycle automation remain pending. No full-product test coverage is claimed.

Auto Dim validation: CTest auto_dim covers transition interpolation/reversal and dim_config covers old JSON defaults, persistence and numeric bounds in an isolated temporary directory. See AUTO_DIM.md and auto-dim-verification.json for native smoke scope. Physical hover/drag/menu/resume and DPI matrix remain manual verification pending.

Adaptive layout: 4/4 CTest suites passed on Release x64. Live 60-second collapse and hover restoration passed; interrupted-collapse restoration was also tested by delivering widget mouse/timer messages. Pixel screenshot inspected for both layouts. Current readings continued to change through normal providers. Multi-monitor, hardware sleep/resume and every DPI scale still require manual verification.
Transparent background build: 4/4 CTest suites pass, including background opacity default and round-trip persistence. Pill screenshot inspected. Hover integration checks pass for startup, immediate collapse, reversal, drag exception and AutoDim disabled. Automated menu navigation did not open Settings, so live Settings visual validation remains manual.

General update adds temporary-Registry integration tests and real Win32 fixture-driven visibility lifecycle tests. Live checks cover connected show, persistent manual hide over device refresh and single-instance launch. Physical reconnect/power/sleep and Windows logon remain pending; see GENERAL.md.
