#pragma once
// Front bumpers point down +Z. Integrate velocity once, then use the same
// position for the body, wheel roll, driver, lights, shadows and camera target.
namespace travel{
constexpr float carStart=88.f/60, railCut=98.f/60;
inline float car(float t){
 float a=max(0.f,t-carStart);
 return a*(8.7f+.375f*a);
}
inline float rail(float t){
 float a=t-railCut;
 return a*(6.25f+.477f*a);
}
inline float express(float t){return rail(t)-4.92f+1.54f*(t-railCut);}
inline float wheel(float meters,float r){return meters/r;}
inline V spoke(float a){return V(0,cosf(a),sinf(a));}
inline int checks=0;
inline void test(float now,float prev,float r,int count){
 float meters=now-prev, angle=wheel(now,r)-wheel(prev,r);
 // At the bottom of the wheel, tread motion cancels forward motion.
 float slip=meters+r*spoke(pi).y*angle;
 if(!(meters>0 && angle>0 && angle*count<pi && abs(slip)<.00002)){
  cerr<<"Wheel travel or temporal sampling failure at frame "<<lround(T*60)<<endl;exit(8);
 }
 checks++;
}
}
