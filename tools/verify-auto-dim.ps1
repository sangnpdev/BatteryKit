Add-Type @"
using System;using System.Runtime.InteropServices;
public class DimProbe { public struct Point {public int x,y;} [DllImport("user32.dll")] public static extern bool GetCursorPos(out Point p); [DllImport("user32.dll")] public static extern bool SetCursorPos(int x,int y);
[DllImport("user32.dll")] public static extern bool GetLayeredWindowAttributes(IntPtr h,out uint key,out byte alpha,out uint flags);
[DllImport("user32.dll")] public static extern IntPtr SendMessage(IntPtr h,uint m,IntPtr w,IntPtr l);
}
"@
$p=Get-Process BatteryKit | Select-Object -First 1
$h=$p.MainWindowHandle
function Alpha { [uint32]$k=0;[byte]$a=0;[uint32]$f=0;[DimProbe]::GetLayeredWindowAttributes($h,[ref]$k,[ref]$a,[ref]$f)|Out-Null;return $a }
$saved=New-Object DimProbe+Point;[DimProbe]::GetCursorPos([ref]$saved)|Out-Null;[DimProbe]::SetCursorPos(0,0)|Out-Null; $normal=Alpha
[DimProbe]::SendMessage($h,0x2a3,[IntPtr]::Zero,[IntPtr]::Zero)|Out-Null
Start-Sleep -Seconds 61
$dim=Alpha
$p.Refresh();$before=$p.TotalProcessorTime.TotalMilliseconds
Start-Sleep -Seconds 5
$p.Refresh();$cpu=($p.TotalProcessorTime.TotalMilliseconds-$before)/50
[DimProbe]::SendMessage($h,0x200,[IntPtr]::Zero,[IntPtr]::Zero)|Out-Null
Start-Sleep -Milliseconds 250
$restore=Alpha;[DimProbe]::SetCursorPos($saved.x,$saved.y)|Out-Null
[pscustomobject]@{normalAlpha=$normal;after61Seconds=$dim;afterHover=$restore;dimmedCpuOneCorePercent=$cpu} | ConvertTo-Json | Tee-Object -FilePath docs/auto-dim-verification.json
if($dim -lt 62 -or $dim -gt 64 -or $restore -ne $normal){throw 'Opacity verification failed'}

