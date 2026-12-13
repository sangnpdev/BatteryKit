#pragma once
#include <algorithm>
namespace bk {
// Hover controls layout independently of battery refresh and opacity idle time.
inline bool wantsPill(int mode,bool autoCollapse,bool hover,bool held){
 return mode==2||(mode==0&&autoCollapse&&!hover&&!held);
}
struct LayoutMotion {
 double value=1,from=1,to=1; unsigned long long began=0; int duration=0;
 bool moving=false;
 void sample(unsigned long long now){if(!moving)return;double t=duration?std::clamp(double(now-began)/duration,0.,1.):1.;value=from+(to-from)*t*t*(3-2*t);if(t>=1)moving=false;}
 void begin(unsigned long long now,bool pill,int ms){sample(now);from=value;to=pill?0:1;began=now;duration=ms;moving=from!=to;sample(now);}
};
}
