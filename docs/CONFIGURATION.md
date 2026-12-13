# CONFIGURATION

Schema 1 uses Windows Runtime JSON, validated numeric ranges and same-directory atomic replacement. Unknown schemas return defaults. Unicode aliases and visibility stored separately by endpoint identity. Window position saves at drag completion. Corrupt configuration returns defaults; backup, formal migrations and import/export pending.

Auto Dim configuration fields (schema 1, optional/backward compatible): autoDim=true, restoreHover=true, idleSeconds=60 (1..86400), idleOpacity=25 (5..100), fadeInMs=150 and fadeOutMs=400 (0..5000). Missing fields retain defaults. Settings changes apply live and save after a 500ms debounce.

Layout fields (optional schema 1): displayMode 0 adaptive / 1 compact / 2 pill / 3 classic; autoCollapse, animations, showIcons, showNames, showProgress; expandMs 180, collapseMs 150; width 240, fontSize 13, iconSize 18, cornerRadius 14; anchor 0 auto / 1 TL / 2 TR / 3 BL / 4 BR. idleOpacity is now a percentage of normal opacity. Click-through suspends idle transitions.

Hover update: previous collapseMs default 220 migrates to 150. Other configured durations remain available. autoCollapse disables hover collapse when unchecked; autoDim controls opacity only.

backgroundOpacity: integer 1–100, default 10; applies equally to both layouts. Independent of normal window opacity (80–255) and idleOpacity.

General: startWithWindows defaults false (Registry state is authoritative); autoHideNoDevices defaults true. hidden means explicit user hide, never automatic hide. New fields are optional in schema 1.
