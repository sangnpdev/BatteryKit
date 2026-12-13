# VXE receiver protocol

Physically verified 2026-12-14: Compx Nearlink Mouse Dongle, 373B:10C9. VXE mouse, upstream names family R1 SE/NK. Exact retail model unconfirmed. Only this VID/PID enabled.

Battery endpoint MI_01 COL05, usage FF02/0002, input/output 17/17, feature 0, output report 08. COL04 uses report 13 with 20 bytes and is never queried. Eight total HID collections across MI_00/01/02. Parsed HID capabilities safely read; raw descriptor not retrieved. Local full identity/capabilities: LOCALAPPDATA/BatteryKit/receiver-local.txt (contains identifying paths; do not share without review). Container ID groups collections; parent/instance fallback, never name or VID/PID-only grouping.

Source: https://github.com/renanleonel/windows-taskbar-battery/blob/bff8589c936b13aa6271df7326a10e78929851db/src/vxe.rs MIT, notice packaged. Reviewed actual implementation and captured fixture.

Request: 08 04 00 00 00 00 00 00 00 00 00 00 00 00 00 00 49. Request byte sum = 55 hex. Response validates ID/command, percentage byte6 (0..100), charging byte7 (0/1), nonzero big-endian voltage bytes8/9. Response checksum not enforced because not sufficiently established.

Local capture: 08 04 00 00 00 02 5A 00 0F BB 00 00 00 00 00 00 23. Result 90%, not charging, voltage field 4027mV. User confirmed 90% matches vendor web driver. No Bluetooth cache used.

Shared overlapped handles, 200ms write timeout, 300ms reply deadline, cancellation every 10ms; cancelled operations drained before buffer release. Default 60s polling; failed query backoff 30/60/120/240s. No immediate repeated command. Timeout means asleep/off/unresponsive (ambiguous). No settings, firmware, pairing or feature writes.

Verified: repeated live queries, vendor comparison, one receiver row, C30 still 50%. Pending: physical unplug/replug, power cycle, sleep/wake, charging, long-run polling, pointer latency measurement and official-driver concurrency. Exact model and broad NearLink/ATK compatibility are not claimed.
