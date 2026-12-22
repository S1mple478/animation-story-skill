#pragma once
V sky(V dir,int set){
 float v=dir.y,az=atan2f(dir.x,-dir.z);
 V base=mix(set==0?V(255,169,140):set==3?V(255,211,154):V(250,244,224),set==0?V(51,54,124):set==3?V(56,115,186):set==1?V(63,138,217):V(25,173,241),s(-.065,.36,v));
 if(v<.205){
  for(int j=1;j>=0;j--){
   float h=.028+.078*j+.052*site::fb(az*7+4*j,11)+.033*sin(az*9+2*j);
   if(v<h)base=mix(set==0?V(66,52,94):set==3?V(60,103,123):V(82,149,165),base,.17+.32*j+.17*s(0,.09,h-v));
  }
 }
 if(v>.081){
  float a=az*4.41+.023*T+set*3,b=v*6.08;
  float h=site::fb(a,b)+.14*site::fb(a*4.73,b*4.73);
  float k=s(.079,.142,h)*s(.091,.23,v);
  if(set==0)base=mix(base,V(254,174,182),k*.29);
  else base=mix(base,mix(V(236,213,195),V(255,252,229),s(.11,.36,h)),k*.94);
 }
 return base;
}
vector<int> reflectCol;
vector<float> reflectDepth;
// Mirror the scene, then use the reflected pixels only on a visible horizontal receiver.
void mirror(int limit,float plane){
 vector<Tri> world=faces;vector<V> prev;prev.reserve(vertices.size());
 for(auto &v:vertices){
  prev.push_back(v.q);V t=v.p;t.y=2*plane-t.y;v.q=cam.proj(t);
 }
 faces.clear();
 for(int i=0;i<limit;i++){
  auto f=world[i];
  if(min({vertices[f.a].p.y,vertices[f.b].p.y,vertices[f.c].p.y})>plane+.02)faces.push_back(f);
 }
 fill(depth.begin(),depth.end(),99);raster<false>();
 reflectDepth=depth;reflectCol.resize(W*H);
 for(int i=0;i<W*H;i++)reflectCol[i]=buffer[i].col;
 faces.swap(world);int j=0;for(auto&v:vertices)v.q=prev[j++];
}
void finishWorld(int set,int lim,float t){
 float plane=!set?-1.05:0;
 if(set<=1)mirror(lim,plane);
 render(lim);
 V moon=cam.proj({1.58,12,-33});float rad=cam.foc*.148;
 for(int y=0,i=0;y<H;y++)for(int x=0;x<W;x++,i++){
  V v(rgb[3*i],rgb[3*i+1],rgb[3*i+2]);
  V ray=cam.f+(cam.r*(x-W*.5f)+cam.u*(H*.5f-y))/cam.foc;
  if(depth[i]>98){
   v=sky(ray.unit(),set);
   if(set==0){
    float d=hypotf(x-moon.x,y-moon.y)/rad;
    v=mix(v,V(255,212,180),.63*sq(sat(1-d*.47)));
    if(d<=1)v=V(255,246,212)*(1+.057*site::fb(7*x/rad,7*y/rad));
   }
  }else if(!(buffer[i].col&glow)){
   V p=cam.o+ray*depth[i];
   if(set<=1&&abs(p.y-plane)<.007){
    float r=set?.46:3.3;
    int a=clamp(x+int(W*.002*r*noise(p.x*12,p.z*14+T*(set?0:.71))),0,W-1);
    int b=clamp(y+int(W*.005*r*site::fb(p.x*2.3,p.z*9.8+T*(set?0:1.22))),0,H-1);
    int id=a+W*b;
    V f=reflectDepth[id]<98?color(reflectCol[id]):(set?V(248,211,184):V(102,112,165));
    v=mix(v,f,set?.144+.143*sq(1-sat(-ray.y)):.73);
   }
   if(!set){
    float a=sat(1.2-.55*abs(remainderf(p.z+.44,3.56))-.46*abs(abs(p.x)-2.03));
    v=v*V(1.01,.85,.92)+V(9,8,21)+V(60,27,5)*a;
    if(abs(p.y)<.005)v=v+V(25,14,9)*(0.38+noise(p.x*7,p.z*2));
   }else if(set==1){
    v=v*V(1.062,1.013,.956)+V(7,6,9);
    if(abs(p.y)<.007)v=v+V(32,24,17)*powf(sat(1-abs(p.x-p.z*.32+1.2)*.4),2);
   }else if(set==2){
    v=mix(v*1.11,V(176,221,247),.68*s(10,52,depth[i]));
    if((buffer[i].col&0xffffff)==0x00adba){
     V n=buffer[i].n.unit();V r=ray-n*(2*ray.dot(n));
     float rim=sq(1-sat(abs(n.dot(ray.unit()))));
     float streak=expf(-sq((r.y-.29f)*6));
     v=mix(v,V(161,219,250),.14f*sat(r.y)+.32f*rim)+V(58,54,48)*streak;
    }
    if(abs(p.y)<.008&&abs(p.x)<4.65){v=v+V(17,17,15)*noise(p.x*71,p.z*71);if(t>=1.46)v=v*(1-.56*s(.0,.32,1.49-abs(p.x+1.84))*s(.0,.57,2.11-abs(p.z-distanceRoad(t))));}
   }else{
    v=v*V(1.045,1.05,1.077)+V(5,5,10);
    if(buffer[i].col&metal){
     V n=buffer[i].n.unit();float b=.71+.17*sat(.4+n.y)+.09*sin(7*n.x+4*n.z);
     v=v*V(1,.89,.79)*b+V(13,10,6);
    }
    if(p.y>1.28&&(buffer[i].col&0xffffff)==0x272d40){
     float f=powf(1-sat(abs(buffer[i].n.unit().dot(ray.unit()))),2.3f);
     v=v+V(43,56,74)*f;
    }
    if(abs(p.y)<.074)v=v+V(67,60,55)*noise(51*p.x,51*p.z);
    if(p.y<.085){
     float d=min(abs(p.x+1.67f),abs(p.x-2.93f));
     float dz=p.x<.63f?p.z-lead(t):p.z-other(t);
     if(p.x<.63f||t>=1.62)v=v*(1-.55f*s(1.74,.69,d)*s(1.63,-.44,dz)*s(-38,-34,dz));
    }
    v=mix(v,V(247,213,179),.48*s(15,45,depth[i]));
   }
  }
  rgb[3*i]=clamp(v.x,0.f,255.f);rgb[3*i+1]=clamp(v.y,0.f,255.f);rgb[3*i+2]=clamp(v.z,0.f,255.f);
 }
}
// Depth-test a flat drawing by intersecting each camera ray with its vertical plane.
struct Layer{
 Pen&g; V p,n;vector<unsigned> before; int x1,y1,x2,y2;
 Layer(Pen&g,V base,float width,float height):g(g),p(base),n(V(cam.f.x,0,cam.f.z).unit()){
  V q=cam.proj(base),u=cam.proj(base+Y*height);float r=cam.foc*width/min(q.z,u.z);
  x1=clamp(int(min(q.x,u.x)-r),0,W);x2=clamp(int(max(q.x,u.x)+r+1),0,W);
  y1=clamp(int(min(q.y,u.y)-r*.4),0,H);y2=clamp(int(max(q.y,u.y)+r*.4),0,H);
  cairo_surface_flush(g.sf);before.reserve((x2-x1)*(y2-y1));
  for(int y=y1;y<y2;y++)before.insert(before.end(),g.bg.begin()+W*y+x1,g.bg.begin()+W*y+x2);
 }
 ~Layer(){
  int j=0;cairo_surface_flush(g.sf);
  for(int y=y1;y<y2;y++)for(int x=x1;x<x2;x++,j++){
   int i=x+W*y;if(g.bg[i]==before[j])continue;
   V d=cam.f+(cam.r*(x-W*.5f)+cam.u*(H*.5f-y))/cam.foc;
   if(((p-cam.o).dot(n)-d.dot(n)*depth[i])>.08 && cam.o.y+d.y*depth[i]>p.y+.04)g.bg[i]=before[j];
  }
  // Reflect only the visible figure on wet paving. Re-project each ray across
  // the floor plane, preserving occlusion by bamboo and raised stone edges.
  if(T>=3.75f&&T<7.5f){
   V foot=cam.proj(p);
   for(int y=max(0,int(foot.y)+1);y<H;y++)for(int x=x1;x<x2;x++){
    int i=x+y*W;V d=cam.f+(cam.r*(x-W*.5f)+cam.u*(H*.5f-y))/cam.foc;
    if(abs(cam.o.y+d.y*depth[i])>.004)continue;
    V r=cam.o+d*((p-cam.o).dot(n)/d.dot(n));
    if(r.y>=-.012||r.y< -3.3)continue;
    r.y=-r.y;V v=cam.proj(r);
    int xx=int(v.x+.00091*W*noise(r.x*18,r.y*77)),yy=int(v.y);
    if(xx<x1||xx>=x2||yy<y1||yy>=y2||yy>=foot.y)continue;
    int old=before[(yy-y1)*(x2-x1)+xx-x1],ink=g.bg[yy*W+xx];
    if(old==ink)continue;
    float k=.255f-.136f*s(.01,2.85,r.y);
    V c=mix(color(g.bg[i]),color(ink),k);
    g.bg[i]=int(c.x)*65536+int(c.y)*256+int(c.z);
   }
  }
  cairo_surface_mark_dirty(g.sf);
 }
};
void castPlayer(Pen&g,Player&a,V p,float h=1){
 Layer layer(g,p,h*2.38,h*3.5);a.place(g,p,h);
}
