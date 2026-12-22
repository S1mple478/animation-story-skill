#include "coverage.h"
int mode=0;
V disc=V(-.18,.26,-1).unit();
float sqr4(float x){return sq(sq(x));}
V clouds(V v){
 float y=v.y,dx=(disc-v).dot(disc-v);
 if(mode==2){
  float k=sin(v.x*31+T*.83)+sin(v.x*16+v.y*6+T*.35);
  return mix(V(5,19,56),V(56,215,240),s(-.24,.93,y))*(1+.09*k);
 }
 if(mode==1 && y<-.015){
  float a=v.x*5/(-y+.08),b=v.z*5/(-y+.08)+T*.66;
  float l=noise(a,b)*.67+noise(a*5,b*9)*.36+noise(a*12,b*24)*.21;
  V surf=mix(V(20,91,159),V(30,206,221),.39+.49*l)+V(193,157,120)*s(.34,.52,l);
  return mix(surf,V(232,242,239),s(-.26,.012,y));
 }
 float f=1/(.15+max(.0f,y)),a=1.82*v.x*f+T*.004,b=v.z*1.82*f;
 float q=noise(a,b)+.44*noise(a*2.3,b*2.3)+.18*noise(a*6.5,b*6.5)+.075*noise(a*13,b*13);
 V base=mix(V(244,247,231),V(49,185,243),s(-.036,.32,y));
 base=mix(base,V(22,91,198),s(.26,.78,y));
 float sky=s(.048,.13,q+.135*sinf(26*y+q*4));
 base=mix(base,mix(V(165,200,236),V(255,255,241),s(-.09,.23,q+y*.19)),sky*.93);
 if(mode==0||mode==4){
  float peak=2.25*v.x-.79*v.z;
  for(int i=0;i<3;i++){
   float x=4.7*peak+8*i;
   float h=.054+.045*i+.147*noise(x*.58,13)+.052*noise(x*1.4,3)+.024*noise(x*3.4,4)+.012*noise(x*8,6)+.008*noise(x*41,2);
   if(y<h)return V(60,122,140)+V(40,32,36)*i+V(36,21,1)*noise(x*7,40*y);
  }
 }
 return base+V(60,39,10)/(1+dx*13)+V(152,119,51)/(1+dx*139);
}
vector<V> fire;
void render(int shadowOnlyFrom=-1){
 fill(depth.begin(),depth.end(),99);fill(shadow.begin(),shadow.end(),99);
 for(auto &v:vertices)v.l=light.proj(v.p);
 raster<true>();if(shadowOnlyFrom>=0 && shadowOnlyFrom<int(faces.size()))faces.resize(shadowOnlyFrom);raster<false>();
 for(int y=0,i=0;y<H;y++)for(int x=0;x<W;x++,i++){
  float z=depth[i];V v=cam.f+(cam.r*(x-W*.5f)+cam.u*(H*.5f-y))/cam.foc;
  int c=buffer[i].col;V out;
  if((mode==0||mode==2)&&v.y<-.0001){
    float h=mode==0?-2.064:-.815;
    float hit=(h-cam.o.y)/v.y;
    if(hit>0&&hit<z){z=hit;depth[i]=z;buffer[i].n=Y;c=(mode==0?0x92949d:0x708678)|crust;}
  }
  if(z>98)out=clouds(v.unit());
  else if(c&glow)out=color(c);
  else{
   V p=cam.o+v*z,n=buffer[i].n.unit(),e=v.unit()*-1;
   if(n.dot(e)<0)n=n*-1;
   float nv=sat(n.dot(e)),nl=sat(n.dot(sun)),a=0;
   float dx=z/cam.foc;
   int rr=clamp(int(.16f/dx),4,61);
   if(x>rr&&x<W-rr&&y>rr&&y<H-rr){
    float nx=cam.r.dot(n),ny=-cam.u.dot(n);
    for(int j=0;j<8;j++){
     const float xi[8]={1,-1,0,0,.21,-.21,.21,-.21},yi[8]={0,0,1,-1,.21,-.21,-.21,.21};
     int u=roundf(xi[j]*rr),b=roundf(yi[j]*rr);
     float dz=z-depth[i+u+b*W],d=dx*(abs(u)+abs(b));
     a+=sat((dz*nv+dx*(u*nx+b*ny)-.0012f)/(d+abs(dz)))*sat(1-abs(dz)*3);
    }
   }
   float sh=nl>0?visibility(light.proj(p),nl):0;
   float ao=1-min(.62f,a*.189f);
   V amb=mix(V(.43,.42,.48),V(.59,.667,.82),.5+.5*n.y);
   V lit=amb+V(.83,.681,.47)*(nl*sh)+V(.093,.078,.074)*nv;
   float fres=sq(1-nv);
   V r=n*(2*nv)-e;
   float sp=sqr4(sqr4(sat(n.dot((e+sun).unit()))));
   V base=color(c);
   float u=p.x+p.z*.631f,w=p.y+p.z*.877f;
   if(c&wood){
    if(abs(n.y)>.75)w=p.z;
    float grain=w+.013f*noise(u*2,w*4)+.025f*noise(u*.55,w*3);
    base=base*(1+.34*noise(u*1.6,grain*47)+.15*noise(u*6,grain*147)+.14*noise(u*1.6,w*5));
   }else if(c&crust)base=base*(1+.15*noise(u*5,w*5)+.14*noise(u*27,w*27)+.12*noise(u*134,w*134));
   out=(base*lit+V(36,22,13)*(sp*sh))*ao;
   if(c&metal)out=out*1.1+V(166,139,106)*(sp*sh)+V(48,64,81)*fres;
   if(c&glass)out=mix(out,V(26,93,141),.21+.39*fres)+V(135,169,194)*s(.04,.65,r.y);

   if(mode==2){
    float q=noise(p.x*.91+T*.83,p.z*.9+p.y*.5)+.46*noise(p.x*1.65,p.z*1.75+T*.6);
    out=out*V(.47,1.03,1.17)+V(22,78,80)*(s(.085,.0,abs(q))*nl);
    out=mix(out,V(5,36,71),.98*s(8,42,z));
   }else out=mix(out,V(181,216,241),.8*s(9,66,z));
  }
  float vig=1.037f-.39f*(sq(x/float(W)-.5f)+sq(y/float(H)-.5f));
  rgb[i*3]=shoulder(out.x*vig);rgb[i*3+1]=shoulder(out.y*vig);rgb[i*3+2]=shoulder(out.z*vig);
 }
}
