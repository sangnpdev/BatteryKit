Add-Type @"
using System;using System.Runtime.InteropServices;
public class GeneralProbe {
 [DllImport("user32.dll")] public static extern IntPtr FindWindow(string cls,string name);
 [DllImport("user32.dll")] public static extern bool IsWindowVisible(IntPtr h);
 [DllImport("user32.dll")] public static extern IntPtr SendMessage(IntPtr h,uint m,IntPtr w,IntPtr l);
}
"@
$exe='D:/Draft/BatteryKit/build/Release/BatteryKit.exe'
$configPath=Join-Path $env:LOCALAPPDATA 'BatteryKit/config.json'
$original=[IO.File]::ReadAllBytes($configPath)
try {
 Start-Process $exe
 Start-Sleep -Seconds 5
 $h=[GeneralProbe]::FindWindow('BatteryKitWidget','BatteryKit')
 if(-not [GeneralProbe]::IsWindowVisible($h)){throw 'Live devices did not show widget'}
 function Sample($state){$p=Get-Process BatteryKit|Select-Object -First 1;$p.Refresh();$before=$p.TotalProcessorTime.TotalMilliseconds;$time=[Diagnostics.Stopwatch]::StartNew();Start-Sleep -Seconds 10;$p.Refresh();[pscustomobject]@{state=$state;workingSetBytes=$p.WorkingSet64;privateBytes=$p.PrivateMemorySize64;handles=$p.HandleCount;threads=$p.Threads.Count;cpuOneCorePercent=100*($p.TotalProcessorTime.TotalMilliseconds-$before)/$time.Elapsed.TotalMilliseconds}}
 $shown=Sample 'visible live providers'
 [GeneralProbe]::SendMessage($h,0x10,[IntPtr]::Zero,[IntPtr]::Zero)|Out-Null
 if([GeneralProbe]::IsWindowVisible($h)){throw 'Manual hide failed'}
 [GeneralProbe]::SendMessage($h,0x219,[IntPtr]::Zero,[IntPtr]::Zero)|Out-Null
 Start-Sleep -Seconds 3
 if([GeneralProbe]::IsWindowVisible($h)){throw 'Refresh undid manual hide'}
 $hidden=Sample 'hidden manually (same timer shutdown path as auto hide)'
 Start-Process $exe
 Start-Sleep -Seconds 1
 if(@(Get-Process BatteryKit).Count -ne 1){throw 'Single instance failed'}
 @($shown,$hidden)|ConvertTo-Json|Tee-Object docs/general-performance.json
 'PASS: live connected show, manual hide preserved over discovery, repeated launch single instance'
} finally {
 Get-Process BatteryKit -ErrorAction SilentlyContinue | Stop-Process
 [IO.File]::WriteAllBytes($configPath,$original)
 Start-Process $exe
}
