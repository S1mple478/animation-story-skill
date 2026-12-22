#pragma once
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif
using namespace std;
const float pi=3.141592653589793f;
float T;
float sq(float a){return a*a;}
float sat(float a){return clamp(a,0.f,1.f);}
float mix(float a,float b,float k){return a+(b-a)*k;}
struct V {
 float x,y,z;
 V(float a=0,float b=0,float c=0):x(a),y(b),z(c){}
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator*(float k)const{return {x*k,y*k,z*k};}
 V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
 V operator/(float k)const{return *this*(1/k);}
 float dot(V b)const{return x*b.x+y*b.y+z*b.z;}
 V cross(V b)const{return {y*b.z-z*b.y,z*b.x-x*b.z,x*b.y-y*b.x};}
 float length()const{return sqrtf(dot(*this));}
 V unit()const{return *this/max(.000001f,length());}
};
V X(1,0,0),Y(0,1,0),Z(0,0,1);
V mix(V a,V b,float k){return a+(b-a)*k;}
struct M{
 V o,x,y,z;
 M(V a={},V b=X,V c=Y,V d=Z):o(a),x(b),y(c),z(d){}
 V R(V p)const{return x*p.x+y*p.y+z*p.z;}
 V operator*(V p)const{return o+R(p);}
 M operator*(M b)const{return {*this*b.o,R(b.x),R(b.y),R(b.z)};}
};
M rx(float a){float c=cos(a),s=sin(a);return {{},X,Y*c+Z*s,Z*c-Y*s};}
M ry(float a){float c=cos(a),s=sin(a);return {{},X*c-Z*s,Y,Z*c+X*s};}
M rz(float a){float c=cos(a),s=sin(a);return {{},X*c+Y*s,Y*c-X*s,Z};}
M axis(V p,V y){y=y.unit();V x=y.cross(abs(y.z)>.93?X:Z).unit();return {p,x,y,x.cross(y)};}
M B;struct Push{M b;Push(M a):b(B){B=B*a;}~Push(){B=b;}};
int W,H,L=1536;
struct Camera{
 V o,r,u,f;float foc,hw,hh;bool ortho;
 void set(V pos,V look,float w,float h,float span,bool orth=false,float roll=0){
  o=pos;f=(look-pos).unit();r=f.cross(Y).unit();u=r.cross(f);
  V right=r*cos(roll)+u*sin(roll);u=u*cos(roll)-r*sin(roll);r=right;
  ortho=orth;foc=w*(orth?1:(look-pos).length())/span;hw=w*.5f;hh=h*.5f;
 }
 V proj(V p)const{p=p-o;float z=f.dot(p),k=ortho?foc:foc/max(.01f,z);return {hw+r.dot(p)*k,hh-u.dot(p)*k,z};}
}cam,light;
V sun=V(-.59,.9,.52).unit();
struct Vertex{V p,n,q,l;};
struct Tri{int a,b,c,col;};
vector<Vertex> vertices;vector<Tri> faces;
int point(V p,V n){p=B*p;vertices.push_back({p,B.R(n),cam.proj(p),V()});return vertices.size()-1;}
void tri(int a,int b,int c,int col){faces.push_back({a,b,c,col});}
void quad(int a,int b,int c,int d,int col){tri(a,b,c,col);tri(a,c,d,col);}
const int metal=1<<24,glow=1<<25,wood=1<<26,crust=1<<27;
struct Pix{V n;int col;};
vector<float> depth,shadow;
vector<Pix>buffer;vector<unsigned char>rgb;
template<bool sh> void raster(){
 int w=sh?L:W,h=sh?L:H;
 float *zbuf=sh?shadow.data():depth.data();
 for(auto &t:faces){
  if(sh&&((t.col&glow)||t.col<0))continue;
  auto &va=vertices[t.a],&vb=vertices[t.b],&vc=vertices[t.c];
  V a=sh?va.l:va.q,b=sh?vb.l:vb.q,c=sh?vc.l:vc.q;
  if(min(a.z,min(b.z,c.z))<.04f)continue;
  int x0=max(0,(int)ceilf(min(a.x,min(b.x,c.x)))),x1=min(w-1,(int)floorf(max(a.x,max(b.x,c.x))));
  int y0=max(0,(int)ceilf(min(a.y,min(b.y,c.y)))),y1=min(h-1,(int)floorf(max(a.y,max(b.y,c.y))));
  if(x0>x1||y0>y1)continue;
  V e=b-a,f=c-a;
  float det=e.x*f.y-f.x*e.y;if(abs(det)<1.e-6f)continue;
  float ux=f.y/det,uy=-f.x/det,vx=-e.y/det,vy=e.x/det;
  float d=sh?a.z:1/a.z,db=(sh?b.z:1/b.z)-d,dc=(sh?c.z:1/c.z)-d;
  for(int y=y0;y<=y1;y++){
   float u=(x0-a.x)*ux+(y-a.y)*uy,v=(x0-a.x)*vx+(y-a.y)*vy;
   int id=y*w+x0;
   for(int x=x0;x<=x1;x++,u+=ux,v+=vx,id++){
    if(u<-.00008f||v<-.00008f||u+v>1.00008f)continue;
    float z=d+u*db+v*dc;if(!sh)z=1/z;
    if(z>=zbuf[id])continue;
    zbuf[id]=z;if(!sh){buffer[id].col=t.col;if(!(t.col&glow)||(t.col&(1<<30)))buffer[id].n=va.n*(1-u-v)+vb.n*u+vc.n*v;}
   }
  }
 }
}

void box(V p,V d,int col){
 V a[3]={X*d.x*.5f,Y*d.y*.5f,Z*d.z*.5f};
 for(int i=0;i<3;i++)for(int s:{-1,1}){V n=a[i].unit()*s,q=p+a[i]*s,u=a[(i+1)%3],v=a[(i+2)%3];int k=point(q-u-v,n);point(q+u-v,n);point(q+u+v,n);point(q-u+v,n);quad(k,k+1,k+2,k+3,col);}
}
struct Ring{float y,r,ny,nr;};
void lathe(V p,V sc,int col,const vector<Ring>&profile,int seg){
 int base=vertices.size();float step=2*pi/seg,c=cos(step),s=sin(step);
 for(auto v:profile){
  float a=1,b=0;
  for(int i=0;i<seg;i++){
   point(p+sc*V(a*v.r,v.y,b*v.r),V(a*v.nr/sc.x,v.ny/sc.y,b*v.nr/sc.z).unit());
   float old=a;a=c*a-s*b;b=s*old+c*b;
  }
 }
 for(int j=1;j<(int)profile.size();j++)for(int i=0;i<seg;i++){int a=base+(j-1)*seg+i,b=base+(j-1)*seg+(i+1)%seg;quad(a,b,b+seg,a+seg,col);}
}
void ell(V p,V d,int col,int n=16){
 vector<Ring>pr;
 for(int i=0;i<=n/2;i++){float a=pi*(2.f*i/n-.5f);pr.push_back({sinf(a),cosf(a),sinf(a),cosf(a)});}
 lathe(p,d,col,pr,n);
}
void ball(V p,float r,int col,int n=12){ell(p,{r,r,r},col,n);}
void tube(V a,V b,float r,float r2,int col,int n=12,bool cap=true){
 float l=(b-a).length();if(l<.0001f)return;Push push(axis(a,b-a));float tilt=(r-r2)/l;
 if(cap)lathe({},{1,1,1},col,{{0,0,-1,0},{0,r,-1,0},{0,r,tilt,1},{l,r2,tilt,1},{l,r2,1,0},{l,0,1,0}},n);
 else lathe({},{1,1,1},col,{{0,r,tilt,1},{l,r2,tilt,1}},n);
}
void rod(V a,V b,float r,int col,int n=10){tube(a,b,r,r,col,n,false);ball(a,r,col,n);ball(b,r,col,n);}
void arc(V a,V m,V b,float r,int col,int n=8){
 V prev=a;ball(a,r,col,8);
 for(int i=1;i<=n;i++){float k=i/(float)n;V p=mix(mix(a,m,k),mix(m,b,k),k);tube(prev,p,r,r,col,8,false);ball(p,r,col,8);prev=p;}
}
void torus(V a,float r,float thin,int col,int n=28){
 vector<Ring> rings;
 for(int i=0;i<=8;i++){float t=i*pi/4;rings.push_back({thin*sinf(t),r+thin*cosf(t),sinf(t),cosf(t)});}
 lathe(a,{1,1,1},col,rings,n);
}
#include <fstream>
#include <array>
#include <random>
constexpr int cloth=1<<28,glass=1<<29,skin=1<<30;
const int ink=0x21182b,brass=0xc48a3d|metal,walnut=0x834224|wood,ivory=0xfff6de;
V color(int c){return {float((c>>16)&255),float((c>>8)&255),float(c&255)};}
float s(float a,float b,float t=T){float k=sat((t-a)/(b-a));return k*k*(3-2*k);}
float pulse(float a,float b,float c,float d){return s(a,b)-s(c,d);}
float tap(float t,float d=.18f){return s(t,t+d*.4)-s(t+d*.4,t+d);}
V bez(V a,V b,V c,float t){return mix(mix(a,b,t),mix(b,c,t),t);}
void beam(V p,V size,int c,float r=.012){
 r=min(r,min({size.x,size.y,size.z})*.47f);
 float d[3]={size.x/2-r,size.y/2-r,size.z/2-r};
 V xyz[]={X,Y,Z};
 for(int i=0;i<3;i++)for(int k:{-1,1}){
  int j=(i+1)%3,l=(i+2)%3;
  int start=vertices.size();
  for(int a:{-2,-1,1,2})for(int b:{-2,-1,1,2}){
   V off=xyz[i]*(k*d[i])+xyz[j]*(copysignf(d[j],a))+xyz[l]*copysignf(d[l],b);
   V n=(xyz[i]*k+xyz[j]*(a/2)+xyz[l]*(b/2)).unit();
   point(p+off+n*r,n);
  }
  for(int a=0;a<3;a++)for(int b=0;b<3;b++){
   int q=start+a*4+b;quad(q,q+1,q+5,q+4,c);}
 }
}
void ribbon3(V a,V b,V c,float w,int co,float taper=.75,int n=16){
 int start=vertices.size();V rail=(b-a).cross(c-b).unit();
 if(rail.length()<.3)rail=axis({},c-a).x;
 for(int j=0;j<=n;j++){
  float t=float(j)/n;
  V v=bez(a,b,c,t),dir=mix(b-a,c-b,t).unit(),u=rail.cross(dir);
  for(int i=0;i<12;i++){
   float ang=i*pi/6;V N=rail*cosf(ang)+u*sinf(ang);
   int k=point(v+N*(w*(1-taper*sq(t*2-1))),N);
   if(j){int h=k+(i==11?-11:1);quad(k-12,k,h,h-12,co);}
  }
 }
}
float table[512*512];
void start(int width){
 W=width;H=W*16/9;vertices.reserve(240000);faces.reserve(350000);
 depth.resize(W*H);shadow.resize(L*L);buffer.resize(W*H);rgb.resize(W*H*3);
 mt19937 gen(787);for(float &v:table)v=float(gen())/4294967296.f-.5f;
}
inline float noise(float x,float y){
 int i=floorf(x),j=floorf(y);x-=i;y-=j;
 int a=i&511,b=(i+1)&511,c=(j&511)*512,d=((j+1)&511)*512;
 return mix(mix(table[c+a],table[c+b],x),mix(table[d+a],table[d+b],x),y);
}
bool street;
namespace coverage {inline float strength=0; inline bool windows=false;}
void initshot(int f,V target,V eye,float span,bool ext=false){
 coverage::windows=false;coverage::strength=0;
 B=M();T=f/60.f;vertices.clear();faces.clear();street=ext;
 cam.set(eye,target,W,H,span);
 sun=(ext?V(-.64,.96,.74):V(-.96,.751,.49)).unit();
 V anchor=ext?target:V(0,1.6,.05);
 light.set(anchor+sun*32,anchor,L,L,ext?15:7.35,true);
}
float visibility(V l,float nl){
 if(l.x<3||l.x>L-4||l.y<3||l.y>L-4)return .96;
 float z=l.z-(street?.013f:.006f)*(1+2.15f*(1-nl)),k=0;
 int a=int(l.x),b=int(l.y);float dx=l.x-a,dy=l.y-b;
 for(int y=-1;y<=2;y++){
  float *p=&shadow[(b+y)*L+a];
  k+=((z<p[-1])*(1-dx)+(z<p[0])+(z<p[1])+(z<p[2])*dx)*(y==-1?1-dy:y==2?dy:1.f);
 }
 return k*.11111f;
}
float shoulder(float x){return x<214?max(0.f,x):255-1681/(x-173);}
V clouds(V v){
 float a=1/(max(.052f,v.y+.057f)),x=v.x*a*4,z=v.z*a*4;
 float u=noise(x,z)+.52*noise(x*2,z*2)+.25*noise(x*4,z*4)+.13*noise(x*8,z*8);
 return mix(mix(V(236,244,248),V(44,138,231),s(-.046,.51,v.y)),V(255,250,239),s(.081,.314,u));
}
#include "coverage.h"
void render(int shadowOnlyFrom=-1){
 fill(depth.begin(),depth.end(),99);fill(shadow.begin(),shadow.end(),99);
 for(auto &v:vertices)v.l=light.proj(v.p);
 raster<true>();if(shadowOnlyFrom>=0 && shadowOnlyFrom<int(faces.size()))faces.resize(shadowOnlyFrom);raster<false>();
 for(int y=0,i=0;y<H;y++)for(int x=0;x<W;x++,i++){
  float z=depth[i];V v=cam.f+(cam.r*(x-W*.5f)+cam.u*(H*.5f-y))/cam.foc;
  int c=buffer[i].col;V out;
  if(z>98)out=clouds(v.unit());
  else if(c&glow)out=color(c);
  else{
   V p=cam.o+v*z,n=buffer[i].n.unit(),e=v.unit()*-1;
   if(n.dot(e)<0)n=n*-1;
   float nv=sat(n.dot(e)),nl=sat(n.dot(sun)),a=0,edge=0;
   float dx=z/cam.foc;
   int rr=clamp(int(.085f/dx),4,46);
   if(x>rr&&x<W-rr&&y>rr&&y<H-rr){
    float nx=cam.r.dot(n),ny=-cam.u.dot(n);
    for(int j=0;j<12;j++){
     const float xi[12]={1,-1,0,0,.32,-.32,.32,-.32,.12,-.12,0,0},yi[12]={0,0,1,-1,.32,-.32,-.32,.32,0,0,.12,-.12};
     int u=roundf(xi[j]*rr),b=roundf(yi[j]*rr);
     float dz=z-depth[i+u+b*W],d=dx*(abs(u)+abs(b));
     a+=sat((dz*nv+dx*(u*nx+b*ny)-.0012f)/(d+abs(dz)))*sat(1-abs(dz)*5);
    }
   }
   bool face=c&skin,met=c&metal;
   float sh=nl>0?visibility(light.proj(p),nl):0;
   if(coverage::windows && !face && (p.y<.05f || p.z<coverage::backWall))
    sh*=coverage::bars(p,coverage::planeZ,coverage::spacing);
   float ao=1-min(.53f,a*.103f);
   float b=.5+.5*n.y;
   V amb=mix(V(.62,.481,.435),V(.66,.773,.96),b);
   if(!street)amb=amb*V(.86,.795,.77);
   V key=V(.59,.489,.33)*(nl*sh);
   float wrap=face?.145f:0;
   V lit=amb+key+V(.89,.894,1.02)*(wrap+.076f*nv);
   if(face)lit=mix(lit,V(.98,.944,1.026),.34f);
   float fres=sq(1-nv);
   V r=n*(2*nv)-e;
   float sp=sat(n.dot((e+sun).unit()));sp*=sp;sp*=sp;sp*=sp;sp*=sp;
   V base=color(c);
   float u=p.x+p.z*.631f,w=p.y+p.z*.877f;
   if(c&wood){
    if(abs(n.y)>.75)w=p.z;
    float grain=w+.019f*noise(u*2,w*4)+.025f*noise(u*.55,w*3);
    float q=noise(u*1.6,grain*47),f=noise(u*6,grain*167);
    base=base*(1+.247f*q+.164f*f+.126f*noise(u*1.6,w*5)+.061f*sinf(grain*251+q*5));
   }else if(c&crust){
    float q=.21*noise(u*5,w*5)+.13*noise(u*27,w*27)+.124*noise(u*134,w*134)+.076*noise(u*356,w*356);
    base=base*(1+q);
   }else if(c&cloth){
    base=base*(1+.073f*noise(287*u,287*w)+.025f*noise(88*u,88*w));
   }
   float spec=sh*sp*(face?6:c&cloth?5:c&wood?29:19);
   out=(base*lit+V(1,.938,.781)*spec)*ao;
   if(met){
    float g=.37+.55*s(-.19,.11,r.y)+.49*s(.42,.72,r.y)+.42*s(.87,.95,abs(r.x))+.64*s(-.46,-.39,r.y)*s(-.19,-.3,r.y);
    out=(base*(g+.212*nl)+V(255,235,191)*(sp*sp*sh)+V(61,65,73)*fres)*ao;
   }else if(c&glass){
    out=mix(base*lit,V(128,181,203),.27+.35f*fres)+V(105,102,88)*s(.062,.6,r.y)+V(57,55,48)*s(.88,.99,sinf(5*r.x+2*r.y));
   }else{
    out=out+V(64,71,96)*(fres*(face?.32:.57)*ao*s(.04,.63,n.y-n.x));
    if(face)out=out*V(1-.16*fres,1-.17*fres,1-.09*fres);
   }
   if(street)out=mix(out,V(174,212,244),s(7,34,z)*.54);
  }
  if(coverage::strength>0)out=coverage::amber(out,coverage::strength);
  float vig=1.034f-.246f*(sq(x/float(W)-.5f)+sq(y/float(H)-.5f));
  rgb[i*3]=shoulder(out.x*vig);rgb[i*3+1]=shoulder(out.y*vig);rgb[i*3+2]=shoulder(out.z*vig);
 }
}
