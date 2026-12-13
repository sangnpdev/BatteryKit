# BLUETOOTH_PROVIDER

Reads System.Devices.BatteryLife if Windows exposes it on connected Bluetooth endpoints. No active Bluetooth connection, pairing or audio profile changes. GATT 180F/2A19 fallback and DeviceWatcher remain unimplemented. SoundPEATS C30 hardware verification pending.

Windows battery fallback: reads driver property {104EA319-6EE2-4701-BD47-8DDBF425BBE5}, PID 2, and timestamp PID 7. Correlates connected Bluetooth endpoint by address or Container ID, never product name. Windows-reported values older than one hour are labeled stale. This is a Windows cache value, not a direct battery query. Local C30 property observed at 50%; VXE Bluetooth cache is dated 2026-09-27 and must not be assigned to the USB receiver. Reference implementation inspected: renanleonel/windows-taskbar-battery src/vxe.rs (MIT); no HID writes enabled by this change.
