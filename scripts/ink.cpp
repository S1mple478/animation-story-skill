// Three low-relief ink rigs. Build with a C++17 compiler. See references/acting.md.
// Read one space-delimited pose per line. Emit 720 x 1200 straight RGBA frames.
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
M ry(float a){float c=cos(a),s=sin(a);return {{},X*c-Z*s,Y,Z*c+X*s};}
M rz(float a){float c=cos(a),s=sin(a);return {{},X*c+Y*s,Y*c-X*s,Z};}
M B;struct Push{M b;Push(M a):b(B){B=B*a;}~Push(){B=b;}};
int W,H,L=850;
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
int point(V p,V n){p=B*p;vertices.push_back({p,B.R(n),cam.proj(p),light.proj(p)});return vertices.size()-1;}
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
  if(sh&&(t.col&glow)&&!(t.col&(1<<29)))continue;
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
    zbuf[id]=z;if(!sh)buffer[id]={va.n*(1-u-v)+vb.n*u+vc.n*v,t.col};
   }
  }
 }
}

int ink=0x1e162b|glow;
void disc(V p,float w,float h,int color,int n=32){
 int k=point(p,Z);
 for(int i=0;i<n;i++){float a=pi*2*i/n;point(p+V(w*cosf(a),h*sinf(a),0),Z);}
 for(int i=0;i<n;i++)tri(k,k+1+i,k+1+(i+1)%n,color);
}
// Orthographic ink surfaces in a shallow relief rig, in head diameters
constexpr int pigment=(1<<30)|glow;
V rgbOf(int c){return V((c>>16)&255,(c>>8)&255,c&255);}
int pigmentPoint(V p,V color){int i=point(p,Z);vertices[i].n=color;return i;}
V bez(V a,V b,V c,float t){return mix(mix(a,b,t),mix(b,c,t),t);}
void ribbon(V a,V u,V v,V b,int color,int segments=24){
 int k=vertices.size();
 for(int i=0;i<=segments;i++){
  float t=i/float(segments);point(bez(a,u,b,t),Z);point(bez(a,v,b,t),Z);
  if(i){int j=k+2*i;quad(j-2,j-1,j+1,j,color|glow);}
 }
}
void panel(vector<V> contour,int color,float z=0){
 V o;for(V p:contour)o=o+p;o=o/contour.size();
 int k=point(o+Z*z,Z);
 for(V p:contour)point(p+Z*z,Z);
 for(int i=0;i<(int)contour.size();i++)tri(k,k+1+i,k+1+(i+1)%contour.size(),color|glow);
}
void oval(V p,float a,float b,int col){disc(p,a,b,col|glow,48);}
void contour(V p,float w,float h,float r,int color){
 vector<V> vs;
 for(int i=0;i<4;i++)for(int j=0;j<=6;j++){
  float t=(i+j/6.f)*pi*.5;
  vs.push_back(p+V((i==0||i==3?w:-w)-r*(i==0||i==3?1:-1)+r*cosf(t),(i<2?h:-h)-r*(i<2?1:-1)+r*sinf(t),0));
 }
 panel(vs,color);
}
void lineInk(V a,V u,V b,float radius,int col=0x21182d,int n=18){
 int k=vertices.size();for(int i=0;i<=n;i++){
  float t=i/float(n);V c=bez(a,u,b,t),tan=mix(u-a,b-u,t);V v=V(-tan.y,tan.x,0).unit()*radius;
  point(c-v,Z);point(c+v,Z);if(i){int j=k+2*i;quad(j-2,j-1,j+1,j,col|glow);}
 }
 oval(a,radius,radius,col);oval(b,radius,radius,col);
}
void form(bool face,bool ted,bool kerwin=false){
 // Asymmetric bottom-right ink spine and gently shaded front
 for(int layer=0;layer<2;layer++){
  int base=vertices.size(),N=100,L=layer?24:1;
  for(int j=0;j<=L;j++)for(int i=0;i<N;i++){
   float a=i*2*pi/N,r=j/(float)L,co=cosf(a),si=sinf(a),x=co*r,y=si*r;
   float h=face?.464f:.49f,w=face?.507f:ted?.478f:.342f;
   float px=face?x*(1+.066f*y-.028f*y*y):r*copysignf(powf(abs(co),.61f),co)*(.99f-.095f*y);
   float py=face?y*(1-.012f*x):r*copysignf(powf(abs(si),.565f),si);
   V p(px*(w-(layer?(face?.035f:.038f):0)),py*(h-(layer?.034f:0)),.002f*layer);
   if(layer)p=p+V(-.012,.013,0);
   V c=rgbOf(0x21162c);
   if(layer){
    if(face){
     float q=sat((r+.16f*x-.19f*y-.724f)*2.45f);
     c=mix(rgbOf(ted?0xfdf9fd:0xe7edf5),rgbOf(ted?0xded5f4:0xd4d0ec),q*q*(3-2*q));
     c=c+V(5,3,1)*sat(y*.92f-.24f*x);
    }else{
     V main=rgbOf(kerwin?0x4168de:ted?0xc7b1f9:0x60d2c8),side=rgbOf(kerwin?0x222b74:ted?0x8376bc:0x267e86);
     c=mix(main,side,powf(sat((px-.15f)*1.19f),1.58f)*.88f+sat(-py-.67f)*.28f)+V(20,12,9)*sq(sat(-px));
    }
   }
   pigmentPoint(p,c);
   if(j){int k=base+(j-1)*N+i,l=base+(j-1)*N+(i+1)%N;quad(k,l,l+N,k+N,pigment);}
  }
 }
}
struct Pose{
 float glance=0,down=0,blink=0,arch=0,open=0,laugh=0,smile=0,tilt=0,lean=0,dip=0,show=0,shrug=0,lift=0,inspect=0,hat=0,question=0;
};
// A swept red fringe built from quadratic contour segments. Triangulate each
// concave lock on horizontal spans so the individual tips stay crisp on turns.
void lockShape(float z,int color,vector<V> path){
 vector<V> poly{path[0]};vector<float> heights;
 for(size_t i=1;i+1<path.size();i+=2){
   V start=poly.back();
   for(int j=1;j<=12;j++)poly.push_back(bez(start,path[i],path[i+1],j/12.f));
 }
 for(V p:poly)heights.push_back(p.y);
 sort(heights.begin(),heights.end());
 for(size_t k=1;k<heights.size();k++){
   float lo=heights[k-1],hi=heights[k];
   if(hi-lo<.0000005f)continue;
   vector<pair<float,float>> edges;
   for(size_t i=0;i<poly.size();i++){
     V a=poly[i],b=poly[(i+1)%poly.size()];
     if(a.y>b.y)swap(a,b);
     if(a.y>lo||b.y<hi)continue;
     auto at=[&](float y){return mix(a.x,b.x,(y-a.y)/(b.y-a.y));};
     edges.emplace_back(at(lo),at(hi));
   }
   sort(edges.begin(),edges.end());
   for(size_t i=1;i<edges.size();i+=2){
     int a=point({edges[i-1].first,lo,z},Z);
     point({edges[i].first,lo,z},Z);point({edges[i].second,hi,z},Z);point({edges[i-1].second,hi,z},Z);
     quad(a,a+1,a+2,a+3,color|glow);
   }
 }
}
void redHair(Pose a){
 float spring=a.hat,shift=.025f*a.glance;
 Push h(M(V(shift,.029f-.024f*a.down,.065f))*rz(-.06f*a.tilt));
 auto lock=[&](float z,int col,vector<V> path){
  for(auto &v:path){
    float t=sat((v.y-.36f)*3.4f);
    v.y+=spring*t*t;v.x+=t*(.058f*a.glance-.34f*spring);
  }
  lockShape(z,col,path);
 };
 lock(0,0x24142a,{{-.476,-.039},{-.571,.087},{-.529,.263},{-.594,.242},{-.644,.247},
    {-.552,.383},{-.403,.439},{-.42,.499},{-.483,.546},{-.359,.591},{-.249,.553},
    {-.103,.718},{.172,.732},{.113,.681},{.088,.616},{.316,.727},{.547,.607},
    {.405,.567},{.381,.499},{.544,.466},{.592,.322},{.557,.34},{.514,.336},
    {.558,.143},{.447,-.061},{.426,.112},{.289,.306},{.184,.22},{-.115,.242},
    {-.036,.285},{.002,.331},{-.146,.251},{-.322,.267},{-.404,.184},{-.421,.026},{-.449,.059},{-.476,-.039}});
 lock(.003,0xac1531,{{-.479,.041},{-.546,.213},{-.467,.32},{-.524,.29},{-.565,.284},
    {-.491,.392},{-.362,.41},{-.372,.486},{-.423,.529},{-.35,.557},{-.236,.512},
    {-.09,.681},{.086,.686},{.056,.633},{.034,.551},{.238,.677},{.449,.607},
    {.363,.569},{.335,.47},{.484,.44},{.536,.366},{.493,.38},{.464,.372},
    {.531,.227},{.456,.049},{.414,.201},{.298,.354},{.19,.27},{-.012,.266},
    {.067,.321},{.084,.412},{-.071,.302},{-.335,.299},{-.411,.215},{-.437,.103},{-.451,.12},{-.479,.041}});
 lock(.006,0xe62a33,{{-.491,.166},{-.471,.319},{-.389,.35},{-.472,.318},{-.546,.292},
    {-.457,.384},{-.32,.423},{-.365,.505},{-.399,.525},{-.317,.535},{-.226,.493},
    {-.088,.666},{.077,.681},{.026,.608},{.023,.532},{.217,.668},{.441,.606},
    {.337,.569},{.335,.47},{.448,.446},{.501,.392},{.442,.422},{.39,.398},
    {.284,.472},{.229,.391},{.119,.307},{.022,.292},{.117,.38},{.124,.456},
    {-.052,.33},{-.337,.314},{-.421,.264},{-.491,.166}});
 lock(.009,0xff503c,{{-.301,.407},{-.147,.64},{.053,.673},{-.037,.633},{-.092,.536},
    {.183,.664},{.401,.61},{.217,.631},{.033,.51},{-.167,.391},{-.301,.407}});
 lock(.011,0xff8a61,{{-.21,.489},{-.137,.612},{-.022,.64},{-.154,.53},{-.21,.489}});
 lock(.012,0xff7956,{{.038,.553},{.178,.639},{.298,.617},{.184,.611},{.038,.553}});
}
void boltShirt(){
 // Cream crew neck, gold lightning patch with a darker hem.
 lineInk({-.196,.373,.011},{0,.156,.011},{.196,.373,.011},.039,ink);
 lineInk({-.18,.368,.014},{0,.18,.014},{.18,.368,.014},.022,0xfff3d9);
 auto bolt=[](float d,float z,int c){
  vector<V> p={{.039,.177},{-.143,-.031},{-.032,-.031},{-.079,-.193},{.14,.042},{.029,.042}};
  int k=point({0,0,z},Z);
  for(V v:p)point(v*d+Z*z,Z);
  for(int i=0;i<6;i++)tri(k,k+1+i,k+1+(i+1)%6,c|glow);
 };
 bolt(1.19,.023,ink);bolt(1,.025,0xffcf39);
 ribbon({-.231,-.397,.014},{0,-.448,.014},{0,-.398,.014},{.231,-.397,.014},0x243581);
}
void expression(Pose a,bool ted,bool kerwin){
 form(true,ted);
 float g=a.glance,q=a.question; float profile=sat((abs(g)-.86f)/.5f);
 Push f(M(V(.236f*g-.012f,(kerwin?-.004f:.015f)-.151f*a.down,.018f),X*(1-.13f*g*g-.32f*profile),Y,Z));
 if(kerwin){
  for(int j:{-1,1})if(profile<.4f||g*j<0){
    oval({.215f*j,-.061f,.003f},.012,.011,0xb56652);
    oval({.260f*j,-.044f,.003f},.011,.010,0xb56652);
    oval({.246f*j,-.085f,.003f},.010,.010,0xb56652);
  }
 }
 float eyes=1-a.blink;
 for(int j:{-1,1}){
  if(profile>.8f && g*j>0) continue;
  float x=.132f*j,by=.165f+.041f*a.arch+.036f*a.open+.008f*a.laugh-j*(.037f*q+.016f),slope=j*.026f*q;
  if(kerwin)by=min(by-.014f,.181f); int dark=0x17121e;
  ribbon({x-.089f,by-slope,0},{x,by+.069f,.001},{x,by-.004f,0},{x+.089f,by+slope,0},dark);
  float y=.019f+.007f*j*q;
  float dy=(.047f+.027f*a.open)*eyes*sat(1-1.75f*a.laugh);
  if(dy>.004)oval({x+g*.017f,y+.016f*a.open,0},.042f+.005f*a.open,dy,0x201621);
  float lid=y+(.036f+.076f*a.open)*eyes-.018f*a.laugh;
  if(a.open<.998f||eyes<.96f)lineInk({x-.078f,lid,.002},{x,lid+.015f+.105f*a.laugh,.002},{x+.078f,lid,.002},.013*(1-.92*a.open*eyes),dark);
 }
 float y=ted?-.173:-.145;
 float sm=a.smile,op=a.open;
 if(ted){
  ribbon({-.18,-.136,.007},{-.098,-.014,.007},{-.105,-.148,.007},{.012,-.104,.007},ink);
  ribbon({.18,-.136,.007},{.098,-.014,.007},{.105,-.148,.007},{-.012,-.104,.007},ink);
  for(int j:{-1,1})ribbon({.148f*j,-.12,.009},{.08f*j,-.045,.009},{.085f*j,-.126,.009},{0,-.1,.009},0xfffbec);
 }
 float w=.068f+.019f*sm+.043f*a.laugh-.035f*op;
 float height=.020f+.028f*sm+.063f*a.laugh;
 ribbon({-w,y,.002},{0,y-.028f*sm+.064f*q,.002},{.02f,y-.027f*sm-2*height+.064f*q,.002},{w,y+.042f*sm-.012f*q,.002},0x180f20);
 if(op>.01)oval({0,y-.005f,.003},.039f*op,.053f*op,0x180f20);
 if(a.laugh>.64f){
  ribbon({-w*.81f,y-.009f,.004},{0,y-.036f,.004},{0,y-.113f,.004},{w*.81f,y+.016f,.004},0xfffaff);
  oval({.008f,y-.076f,.005},.042*a.laugh,.017*a.laugh,0xe74761);
 }
}
void hat(Pose a,bool ted){
 if(!ted){
  Push h(M(V(-.042f+.087f*a.glance,.407f-.041f*a.down+a.hat,.072f))*rz(.051-.33*a.tilt));
  oval({},.331,.056,ink);oval({0,.007,.002},.309,.034,0x563d39);
  auto sides=[](float x,float bottom,float top,float z,int c){panel({{-x,bottom,z},{x,bottom,z},{x*.922f,top,z},{-x*.922f,top,z}},c);};
  sides(.225,-.012,.192,.003,ink);sides(.201,.014,.177,.005,0x573b37);
  oval({0,.188,.004},.208,.031,ink);oval({0,.189,.007},.183,.017,0x382937);
  sides(.192,.017,.070,.009,0xefdec2);sides(.189,.066,.076,.011,0xfff0ca);
  panel({{-.184,.082,0},{-.149,.083,0},{-.144,.169,0},{-.177,.171,0}},0x805951,.012);
 }else{
  Push h(M(V(.045f*a.glance,.329f+.22f*a.hat-.015f*a.down,.064))*rz(-.033-.3*a.tilt));
  oval({},.52,.048,ink);oval({0,.003,.003},.488,.026,0x25684c);
  ribbon({-.528f,.002,.006},{-.386f,-.148f,.006},{-.052f,.125f,.006},{.351f,.006,.006},ink);
  ribbon({-.49f,.003,.009},{-.39f,-.116f,.009},{-.074f,.081f,.009},{.287f,.012,.009},0x4dd58e);
  ribbon({-.441,.003,.011},{-.254,.041,.011},{-.17,-.044,.011},{.191,.014,.011},0x71e4a3);
 }
}
void suit(bool ted,bool kerwin){
 form(false,ted,kerwin);
 if(kerwin){boltShirt();return;}
 if(ted){
  panel({{-.034,-.464,0},{-.101,-.459,0},{-.027,.331,0},{.047,.331,0},{.105,-.462,0}},ink,.012);
  panel({{-.07,-.438,0},{-.012,.317,0},{.027,.314,0},{.073,-.438,0}},0x602f56,.015);
  for(int j:{-1,1}){
   panel({{0,.34,0},{j*.082f,.203,0},{.17f*j,.377,0}},ink,.021);
   panel({{.035f*j,.345,0},{j*.083f,.254,0},{.132f*j,.359,0}},0xfff7ee,.023);
  }
  for(int i=0;i<3;i++){
   Push m(M(V(.155f+.069f*i,.075f+.026f*(i%2),.026))*rz(.24-i*.22));
   contour({},.039,.118,.008,ink);contour({0,0,.002},.023,.1,.006,i==0?0xffca18:i==1?0x2586e4:0xe0364a);
   contour({0,.06,.004},.022,.006,.004,0xffecd4);
  }
  contour({.224,-.091,.036},.159,.106,.023,ink);
  contour({.224,-.091,.039},.134,.084,.016,0xb4a3ee);
 }else{
  for(int j:{-1,1}){
   Push f(M(V(.119f*j,.31f,.035f))*rz(-j*.07));
   for(int k=0;k<2;k++){
    float l=.113f-.02f*k;
    vector<V> ps;
    for(int i=0;i<48;i++){
     float t=pi*i/24,c=cosf(t),s=sinf(t);
     ps.push_back({l*copysignf(powf(abs(c),.64f),c),l*copysignf(powf(abs(s),.623f),s)*(.882f+.223f*c*j),0});
    }panel(ps,k?0xbe123b:ink,k*.004);
   }
   for(int i:{-1,1}){
    oval({.052f*j,.064f*i,.008},.023,.020,0xfff9fa);
    oval({-.023f*j,.042f*i,.008},.021,.018,0xfffafa);
   }
   oval({.029f*j,0,.008},.022,.02,0xfffafb);
  }
  contour({0,.30,.051},.081,.083,.03,ink);
  contour({0,.30,.054},.055,.061,.021,0xae1233);
  contour({-.008,.319,.056},.043,.029,.012,0xde2548);
 }
}
void character(V pos,int role,Pose a){
 bool ted=role==4,kerwin=role==13;
 // Compress the relief against the camera direction. Track the wrist in 3D.
 V look=cam.o-pos;float yaw=atan2f(look.x,look.z)*.88f;
 Push root(M(pos)*ry(yaw));
 float b=.008f*sinf(3.51f*T+(ted?1:0))+a.dip;
 V body={a.lean,1.41f+b,0};
 V head=body+V(a.lean*.69,.833f+.016f*a.open,.118f);
 for(int j:{-1,1}){
  V hip=body+V(.109f*j,-.428f,-.021),foot={j*.138f,.028f,.018f};
  lineInk(hip,mix(hip,foot,.5)+V((.008f+.108f*sat(-b*12))*j,0,0),foot,.027f);
  lineInk(foot,foot+V(.049f*j,0,0),foot+V(.096f*j,-.002,0),.022);
 }
 {Push shirt(M(body)*rz(-.68f*a.lean));suit(ted,kerwin);}
 {Push face(M(head)*rz(a.tilt));expression(a,ted,kerwin);if(kerwin)redHair(a);else hat(a,ted);}
 for(int j:{-1,1}){
  bool active=ted?j==-1:j==1;
  float x=ted?.384f:.269f;
  V shoulder=body+V(x*j,.297,.072);
  V hand=body+V((x-.028f)*j,-.6f,.117);
  V guide=body+V((x+.083f)*j,-.27f,.092);
  if(ted){
   float k=active?a.show:a.shrug;
   hand=mix(hand,body+V(j*(active?.722f:.657f),.296f+.225f*a.shrug,.293f),k);
   guide=mix(guide,body+V(j*.45f,-.166f+.069f*k,.159),k);
  }else if(active){
   float k=a.lift,wind=sin(k*pi);
   if(kerwin){
    float angle=(a.show-.5f)*1.08f;
    V elbow=body+V(.619f,.263f,.199f);
    V wrist=elbow+V(.432f*sinf(angle),.432f*cosf(angle),.059f);
    hand=mix(hand,wrist,k)+V(.20f*wind,-.068f*wind,0);
    guide=mix(guide,elbow*1.85f-(wrist+shoulder)*.425f,k)+V(.151f*wind,-.13f*wind,0);
   }else{
   hand=mix(hand,body+V(.697,.566f,.333),k);
   hand=hand+V(-.21*wind,.56*wind,0);
   guide=mix(guide,body+V(.39f+.272f*sinf(k*pi),-.207f,.202f),k);
   }
   hand=mix(hand,head+V(.082,-.37,.269),a.inspect);
   guide=mix(guide,body+V(.598,-.348,.207),a.inspect);
  }else{
   hand=mix(hand,body+V(-.53,.213,.188),a.open);
   guide=mix(guide,body+V(-.51,-.15,.124),a.open);
   if(kerwin){
    hand=mix(hand,body+V(-.272,-.12,.141),a.shrug);
    guide=mix(guide,body+V(-.715,.057,.123),a.shrug);
   }
  }
  lineInk(shoulder,guide,hand,.028f);
  oval(hand+Z*.007,.059f,.061f,0x21172f);
 }
}

int main(){
#ifdef _WIN32
 _setmode(_fileno(stdout),_O_BINARY);
#endif
 W=720;H=1200;L=8;
 light.set({0,3,4},{},L,L,8,true);
 cam.set({0,1.48,12},{0,1.48,0},W,H,2.04,false);
 string row;
 while(getline(cin,row)){
  if(row.empty()||row[0]=='#')continue;
  istringstream input(row);Pose p;int id;
  if(!(input>>id>>T>>p.glance>>p.down>>p.blink>>p.arch>>p.open>>p.laugh>>p.smile>>p.tilt
       >>p.lean>>p.dip>>p.show>>p.shrug>>p.lift>>p.inspect>>p.hat>>p.question)
       ||(id!=1 && id!=4 && id!=13)){cerr<<"Expected role 01, 04 or 13, seconds and 16 pose channels."<<endl;return 2;}
  string extra;
  if(input>>extra){cerr<<"Extra channel."<<endl;return 2;}
  for(float a:{T,p.glance,p.down,p.blink,p.arch,p.open,p.laugh,p.smile,p.tilt,p.lean,p.dip,p.show,p.shrug,p.lift,p.inspect,p.hat,p.question})
   if(!isfinite(a)||abs(a)>10000)return 2;
  depth.assign(W*H,90);buffer.resize(W*H);vertices.clear();faces.clear();B=M();
  character({},id,p);
  raster<false>();
  rgb.assign(W*H*4,0);
  for(int i=0;i<W*H;i++)if(depth[i]<89){
   auto pix=buffer[i];V color=pix.col&(1<<30)?pix.n:rgbOf(pix.col);
   for(int j=0;j<3;j++)rgb[i*4+j]=clamp(j==0?color.x:j==1?color.y:color.z,0.f,255.f);
   rgb[i*4+3]=255;
  }
  if(fwrite(rgb.data(),1,rgb.size(),stdout)!=rgb.size())return 1;
 }
}
