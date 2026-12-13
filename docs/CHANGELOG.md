# CHANGELOG

0.1.0 (2026-12-14): initial buildable native engineering implementation. Windows Bluetooth property discovery, read-only HID metadata, Direct2D widget, tray, basic settings and Unicode aliases, JSON persistence, diagnostics, smoke tests. Full product acceptance remains open.

Discovery fix (2026-12-14): replaced manual Bluetooth protocol AQS with official Classic/LE connected-device selectors. Local diagnostics now returns SOUNDPEATS C30 (battery unavailable). Unknown battery defaults to visible; filtered lists have a distinct empty message. Widget limits HID display to FF02/2 vendor collections to avoid flooding it with keyboard/touchpad interfaces; diagnostics retains all interfaces. This is a UI filter, not a compatibility claim. Nearlink Mouse Dongle metadata observed; receiver battery and peripheral connection remain unsupported. Multiple vendor collections may still appear separately.

Receiver update 2026-12-14: 373B:10C9 live battery query and Container-based dedup. Local capture and vendor comparison confirmed 90%. Parser tests now include captured fixture, charging, invalid/truncated frames, range endpoints, request checksum and cancellation.
