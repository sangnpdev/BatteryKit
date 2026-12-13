# Auto Dim and adaptive layout

Idle is widget interaction time, not system inactivity. Default 60 seconds, 40% relative alpha, fade out 300 ms / in 150 ms. Hover suppresses dim, leaving restarts the deadline. Dragging, settings and context menu restore and suspend; battery refresh does not reset. Preview runs briefly and restores. Click-through pauses both idle collapse and dim so the tray remains the recovery method.

Adaptive layout responds directly to hover independently of Auto Dim enabled state and idle deadlines. Both reuse UI animation timer 72. Enter expands in 180 ms; leaving immediately collapses in 150 ms. Startup is collapsed. UI timers 71 (one-shot idle), 72 (15 ms only while animating), 73 (preview) perform no device I/O. See UI_DESIGN.md for configuration and measured verification. Hardware sleep/resume remains manual verification pending.

## Separate background alpha
Background is #1E1E20 at 10% in both layouts; border is white at 5%. Foreground drawing uses 100% alpha. Auto Dim multiplies the composed window via SourceConstantAlpha independently. Settings backgroundOpacity (1–100, default 10) previews immediately and persists. Shadow/non-client rendering is disabled; no backdrop blur is installed. A cached software Direct2D DC surface is recreated only on resize; paint remains event-driven and no thread/dependency is added.
