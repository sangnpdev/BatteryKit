# Adaptive widget UI

Hovered compact vertical: 240 DIP wide, 12 DIP padding, 18 DIP line icons, 13 DIP text, 3 DIP progress bars, 12 DIP between 32 DIP rows, 14 DIP corners. Two visible devices measure 240 x 100 DIP. Names are clipped with ellipsis; unknown battery is --%. Existing aliases and visibility apply to both layouts.

Adaptive starts in a horizontal pill. Hover expands it; leaving the current window immediately starts collapse. Auto Dim independently waits 60 seconds outside before reducing opacity. Two devices measure 185 x 34 DIP, with 14 DIP icons, 12 DIP percentages and a small divider. Names, title, footer, connection labels and progress bars are omitted. Normal alpha 245 becomes 98 (40%). Hover restores 240 x 100 and alpha 245 without activating the window.

Size/radius use smoothstep easing (expand 180 ms, collapse 150 ms), opacity fades 150/300 ms. AutoDim and layout share the same UI animation timer; no timer runs continuously after reaching Dimmed. Poll results invalidate data without resetting interaction timing. Rendering uses a premultiplied BGRA DIB, Direct2D DC render target and UpdateLayeredWindow; no new framework or thread.

Settings exposes four display modes, five anchor choices, idle timing/opacity, durations, width, font/icon/corner sizes and display toggles. Classic preserves the old interface. Right-click/tray provides mode, refresh, settings, pin, lock, click-through, visibility and exit. Automatic anchoring selects the nearest horizontal/vertical side of the monitor work area; sizing clamps to work area. Dragging/menu/settings hold the widget open; ending the interaction rechecks the current window bounds and collapses if outside. Auto Dim can be disabled without disabling hover layout. Click-through deliberately stays restored and requires tray interaction; no global hook or polling is installed.

Old schema 1 files load with optional new fields. Initial old-layout defaults migrate to compact width/font and 40% idle alpha; aliases remain untouched. Configuration writes remain atomic and settings edits are debounced.

Verified locally: real 60-second idle, collapse, hover restore, dimensions, alpha, live C30 and receiver readings, and unit tests for interrupted animations. Physical monitor unplug, every DPI scale, sleep/resume and hardware disconnect lifecycle remain manual verification pending. Large device counts are bounded by the screen; scrolling for very large lists remains a limitation. No desktop-parenting implementation was added in this UI change.

## Separate background alpha
Background is #1E1E20 at 10% in both layouts; border is white at 5%. Foreground drawing uses 100% alpha. Auto Dim multiplies the composed window via SourceConstantAlpha independently. Settings backgroundOpacity (1–100, default 10) previews immediately and persists. Shadow/non-client rendering is disabled; no backdrop blur is installed. A cached software Direct2D DC surface is recreated only on resize; paint remains event-driven and no thread/dependency is added.
