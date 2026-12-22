#pragma once
// Include after studio.h. All angles are in degrees. Width is measured at aim.
namespace coverage {
inline float planeZ=2.95f,spacing=1.22f,backWall=-3.15f;
inline void interior(float warm=.66f,bool castBars=true,float plane=2.95f,float pitch=1.22f,float wall=-3.15f){
 strength=sat(warm); windows=castBars&&sun.z>.001f&&pitch>.01f;
 planeZ=plane; spacing=pitch; backWall=wall;
}
struct Pose {V aim; float width, range, yaw, high, roll=0;};
inline Pose between(Pose a,Pose b,float t){
 t=sat(t); t=t*t*t*(10+t*(-15+6*t));
 return {mix(a.aim,b.aim,t),a.width+(b.width-a.width)*t,
  a.range+(b.range-a.range)*t,a.yaw+(b.yaw-a.yaw)*t,
  a.high+(b.high-a.high)*t,a.roll+(b.roll-a.roll)*t};
}
inline V eye(Pose p){
 const float rad=.01745329252f;
 float h=clamp(p.high,-89.5f,89.5f)*rad,a=p.yaw*rad;
 return p.aim+V(sinf(a)*cosf(h),sinf(h),cosf(a)*cosf(h))*p.range;
}
inline void take(int frame,Pose p,bool outside=false){
 V pos=eye(p);
 initshot(frame,p.aim,pos,p.width,outside);
 cam.set(pos,p.aim,W,H,p.width,false,.01745329252f*p.roll);
}
inline void daylight(V anchor,float extent=10){
 sun=V(-.82,.87,.61).unit();
 light.set(anchor+sun*32,anchor,L,L,extent,true);
}
// Project window bars on receiver positions using the same light as the shadow map.
// Choose a wall outside the blocking. No camera-dependent or screen-space stripes.
inline float bars(V p,float plane=2.95f,float pitch=1.22f){
 float t=(plane-p.z)/sun.z;
 if(t<=0)return 1;
 V q=p+sun*t;
 float a=fabsf(remainderf(q.x,pitch)),b=fabsf(remainderf(q.y,1.68f));
 return .12f+.88f*s(.035f,.115f,a)*s(.04f,.135f,b);
}
// Feed the following RGB display values in the 0..255 range before highlight rolloff.
inline V amber(V c,float amount=1){
 V warm=c*V(1.089f,.976f,.799f)+V(6,3,2);
 return mix(c,warm,sat(amount));
}
}
