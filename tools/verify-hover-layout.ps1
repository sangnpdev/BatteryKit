Add-Type @"
using System;using System.Runtime.InteropServices;
public class HoverProbe {
 public struct Rect {public int left,top,right,bottom;}
 [DllImport("user32.dll")] public static extern IntPtr FindWindow(string c,string n);
 [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h,out Rect r);
 [DllImport("user32.dll")] public static extern bool SetCursorPos(int x,int y);
 [DllImport("user32.dll")] public static extern IntPtr SendMessage(IntPtr h,uint m,IntPtr w,IntPtr l);
 [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();
 [DllImport("user32.dll")] public static extern bool GetLayeredWindowAttributes(IntPtr h,out uint k,out byte a,out uint f);
}
"@
function Rect { $r=New-Object HoverProbe+Rect;[HoverProbe]::GetWindowRect($script:h,[ref]$r)|Out-Null;return $r }
function Alpha {[uint32]$k=0;[byte]$a=0;[uint32]$f=0;[HoverProbe]::GetLayeredWindowAttributes($script:h,[ref]$k,[ref]$a,[ref]$f)|Out-Null;return $a}
function Enter { $r=Rect;[HoverProbe]::SetCursorPos($r.left+20,$r.top+16)|Out-Null;[HoverProbe]::SendMessage($script:h,0x200,[IntPtr]::Zero,[IntPtr]::Zero)|Out-Null }
function Leave { [HoverProbe]::SetCursorPos(900,600)|Out-Null;[HoverProbe]::SendMessage($script:h,0x2a3,[IntPtr]::Zero,[IntPtr]::Zero)|Out-Null }
function Assert($value,$message){if(!$value){throw $message}}
$exe='D:/Draft/BatteryKit/build/Release/BatteryKit.exe'
[HoverProbe]::SetCursorPos(900,600)|Out-Null
Start-Process $exe
Start-Sleep -Seconds 3
$script:h=[HoverProbe]::FindWindow('BatteryKitWidget','BatteryKit')
$r=Rect;Assert (($r.bottom-$r.top)-eq 34) 'Startup must be collapsed'
$foreground=[HoverProbe]::GetForegroundWindow()
Enter;Start-Sleep -Milliseconds 700
$expanded=Rect;Assert (($expanded.bottom-$expanded.top)-gt 34) 'Hover must expand'
Leave;Start-Sleep -Milliseconds 45
$partial=Rect;Assert (($partial.bottom-$partial.top)-lt ($expanded.bottom-$expanded.top)) 'Collapse must start without delay'
Enter;Start-Sleep -Milliseconds 700
$r=Rect;Assert (($r.bottom-$r.top)-eq ($expanded.bottom-$expanded.top)) 'Mid-collapse hover must restore'
# Holding a drag prevents collapse even when pointer leaves.
[HoverProbe]::SendMessage($h,0x231,[IntPtr]::Zero,[IntPtr]::Zero)|Out-Null
Leave;Start-Sleep -Milliseconds 600
$r=Rect;Assert (($r.bottom-$r.top)-eq ($expanded.bottom-$expanded.top)) 'Drag must hold expanded'
[HoverProbe]::SendMessage($h,0x232,[IntPtr]::Zero,[IntPtr]::Zero)|Out-Null
Start-Sleep -Milliseconds 600
$r=Rect;Assert (($r.bottom-$r.top)-eq 34) 'Drag end outside must collapse'
Assert ([HoverProbe]::GetForegroundWindow()-eq $foreground) 'Hover must not steal foreground'

Start-Sleep -Seconds 61

Enter;Start-Sleep -Milliseconds 700

Leave;Start-Sleep -Milliseconds 600
# Test real executable with AutoDim off in a separate portable configuration.
Get-Process BatteryKit | Stop-Process
$testRoot='D:/Draft/BatteryKit/build/hover-test'
New-Item -ItemType Directory -Force "$testRoot/data"|Out-Null
Copy-Item $exe "$testRoot/BatteryKit.exe" -Force
Set-Content "$testRoot/portable.flag" ''
Set-Content "$testRoot/data/config.json" '{"schema":1,"displayMode":0,"autoDim":false,"collapseMs":150,"width":240,"x":80,"y":80}'
Start-Process "$testRoot/BatteryKit.exe"
Start-Sleep -Seconds 3
$script:h=[HoverProbe]::FindWindow('BatteryKitWidget','BatteryKit')
$r=Rect;Assert (($r.bottom-$r.top)-eq 34) 'Dim disabled startup pill'
Enter;Start-Sleep -Milliseconds 700
$r=Rect;Assert (($r.bottom-$r.top)-gt 34) 'Dim disabled hover expand'
Leave;Start-Sleep -Milliseconds 600
$r=Rect;Assert (($r.bottom-$r.top)-eq 34) 'Dim disabled leave collapse'
Get-Process BatteryKit | Stop-Process
Start-Process $exe
'PASS: startup pill, immediate leave, reversal, drag exception, no foreground change, AutoDim disabled (global alpha requires separate layered-surface validation)'
