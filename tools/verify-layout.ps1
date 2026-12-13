Add-Type @"
using System;using System.Runtime.InteropServices;
public class LayoutProbe {
 public struct Rect {public int left,top,right,bottom;}
 [DllImport("user32.dll")] public static extern IntPtr FindWindow(string c,string n);
 [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h,out Rect r);
 [DllImport("user32.dll")] public static extern bool GetLayeredWindowAttributes(IntPtr h,out uint k,out byte a,out uint f);
 [DllImport("user32.dll")] public static extern bool SetCursorPos(int x,int y);
 [DllImport("user32.dll")] public static extern IntPtr SendMessage(IntPtr h,uint m,IntPtr w,IntPtr l);
 [DllImport("user32.dll")] public static extern uint GetDpiForWindow(IntPtr h);
}
"@
$h=[LayoutProbe]::FindWindow('BatteryKitWidget','BatteryKit')
function Measure-Widget {
 $r=New-Object LayoutProbe+Rect
 [LayoutProbe]::GetWindowRect($h,[ref]$r)|Out-Null
 [uint32]$k=0;[byte]$a=0;[uint32]$f=0
 [LayoutProbe]::GetLayeredWindowAttributes($h,[ref]$k,[ref]$a,[ref]$f)|Out-Null
 $dpi=[LayoutProbe]::GetDpiForWindow($h)
 [pscustomobject]@{x=$r.left;y=$r.top;width=$r.right-$r.left;height=$r.bottom-$r.top;widthDIP=($r.right-$r.left)*96/$dpi;heightDIP=($r.bottom-$r.top)*96/$dpi;alpha=$a}
}
[LayoutProbe]::SetCursorPos(900,600)|Out-Null
[LayoutProbe]::SendMessage($h,0x2a3,[IntPtr]::Zero,[IntPtr]::Zero)|Out-Null
$expanded=Measure-Widget
Start-Sleep -Seconds 61
$collapsed=Measure-Widget
$p=Get-Process BatteryKit;$p.Refresh();$cpu=$p.TotalProcessorTime.TotalMilliseconds
Start-Sleep -Seconds 5
$p.Refresh();$sample=($p.TotalProcessorTime.TotalMilliseconds-$cpu)/50
[LayoutProbe]::SetCursorPos($collapsed.x+20,$collapsed.y+16)|Out-Null
[LayoutProbe]::SendMessage($h,0x200,[IntPtr]::Zero,[IntPtr]::Zero)|Out-Null
Start-Sleep -Milliseconds 500
$restored=Measure-Widget
$result=[pscustomobject]@{expanded=$expanded;collapsed=$collapsed;restored=$restored;workingSet=$p.WorkingSet64;privateBytes=$p.PrivateMemorySize64;threads=$p.Threads.Count;handles=$p.HandleCount;cpuOneCorePercent=$sample}
$result|ConvertTo-Json -Depth 4|Tee-Object docs/layout-verification.json
if($collapsed.heightDIP -ne 34 -or $expanded.widthDIP -ne 240 -or $restored.height -ne $expanded.height -or $collapsed.alpha -ne 98){throw 'Layout verification failed'}
