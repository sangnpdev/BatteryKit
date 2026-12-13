# CHANGELOG

0.1.0 (2026-12-14): initial buildable native engineering implementation. Windows Bluetooth property discovery, read-only HID metadata, Direct2D widget, tray, basic settings and Unicode aliases, JSON persistence, diagnostics, smoke tests. Full product acceptance remains open.

Discovery fix (2026-12-14): replaced manual Bluetooth protocol AQS with official Classic/LE connected-device selectors. Local diagnostics now returns SOUNDPEATS C30 (battery unavailable). Unknown battery defaults to visible; filtered lists have a distinct empty message. Widget limits HID display to FF02/2 vendor collections to avoid flooding it with keyboard/touchpad interfaces; diagnostics retains all interfaces. This is a UI filter, not a compatibility claim. Nearlink Mouse Dongle metadata observed; receiver battery and peripheral connection remain unsupported. Multiple vendor collections may still appear separately.

Receiver update 2026-12-14: 373B:10C9 live battery query and Container-based dedup. Local capture and vendor comparison confirmed 90%. Parser tests now include captured fixture, charging, invalid/truncated frames, range endpoints, request checksum and cancellation.

Auto Dim: whole-window alpha state machine, hover reversal, widget-only idle timing, drag/menu/Settings suppression, click-through fallback, live validated JSON settings and preview. Added focused state tests and native opacity probe.

## Adaptive widget — 2026-12-14
Completed pill/compact renderer, shared dim/layout animation, fixed-corner anchoring, live layout settings and context display modes. Added migration and animation tests. Existing provider protocols unchanged.

## Immediate hover collapse — 2026-12-14
Adaptive starts collapsed, expands on hover, and immediately collapses on leave. Collapse duration defaults to 150 ms. Auto Dim remains independent with a 60-second deadline. Drag/menu/settings exit rechecks hover; opacity and size share the existing animation timer. Provider implementations unchanged.

## Transparent background — 2026-12-14
Separate 10% #1E1E20 background and 5% border from opaque text/icons/progress and global Auto Dim. Cached premultiplied layered surface; live background opacity setting. Shadow/blur disabled.

## Startup and automatic visibility — 2026-12-14
Added General startup registration and auto hide without connected peripherals. Explicit connection evidence separates unknown receiver state from connected battery-unavailable devices. Added Bluetooth watcher notifications on the existing worker, Registry tests, visibility integration tests and live resource measurements. Verified HID request/parser unchanged.
