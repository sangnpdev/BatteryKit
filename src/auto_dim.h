#pragma once
#include <algorithm>
#include <cstdint>
namespace bk {
enum class DimState { Active, WaitingForIdle, FadingOut, Dimmed, FadingIn };
struct AutoDim {
 DimState state=DimState::Active;double alpha=245,from=245,to=245;uint64_t began=0,due=0;int duration=0;
 bool animating()const{return state==DimState::FadingIn||state==DimState::FadingOut;}
 void sample(uint64_t now){if(!animating())return;double t=duration?std::clamp(double(now-began)/duration,0.,1.):1.;double smooth=t*t*(3-2*t);alpha=from+(to-from)*smooth;if(t==1)state=state==DimState::FadingOut?DimState::Dimmed:DimState::Active;}
 void fade(uint64_t now,double target,int ms,bool out){sample(now);from=alpha;to=target;began=now;duration=ms;state=out?DimState::FadingOut:DimState::FadingIn;sample(now);}
 void reset(double normal){alpha=normal;state=DimState::Active;due=0;}
 void wait(uint64_t now,int seconds){due=now+uint64_t(seconds)*1000;if(!animating())state=DimState::WaitingForIdle;}
};
}
