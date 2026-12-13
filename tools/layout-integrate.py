from pathlib import Path
p=Path("src/main.cpp")
s=p.read_text()
fragment=Path("tools/layout-fragment.txt").read_text()
s=s.replace('#include "auto_dim.h"', '#include "auto_dim.h"'+chr(10)+'#include "layout.h"')
a=s.index("void size(){"); b=s.index("void clamp(){",a)
s=s[:a]+fragment+s[b:]
s=s.replace('text(L"Device Batteries",24','if(config.displayMode!=3){compact(w);}else{text(L"Device Batteries",24').replace('if(target->EndDraw()','}if(target->EndDraw()')
p.write_text(s)


