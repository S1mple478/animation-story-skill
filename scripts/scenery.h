#pragma once
// Static geometry uses world coordinates. Moving vehicles and cameras share a forward axis.
// Reserve the entire width of the rolling stock, including steps and couplings.
namespace site{
const float gauge=1.12f, halfCab=1.64f, tracks[2]={-1.67f,2.93f};
struct Zone {float lo,hi;};
float gap(Zone a, Zone b){return max(a.lo-b.hi,b.lo-a.hi);}
bool testing=false;
float minGap=1e4f,treeGap=1e4f,deckGap=1e4f;
Zone bounds(size_t start){
 Zone b{1e6f,-1e6f};for(size_t k=start;k<vertices.size();k++){
  b.lo=min(b.lo,vertices[k].p.x);b.hi=max(b.hi,vertices[k].p.x);
 }
 return b;
}
void contained(Zone obj,Zone allowed,const char* name){
 if(obj.lo<allowed.lo||obj.hi>allowed.hi){
  cerr<<name<<" exceeds reserved path at frame "<<lround(T*60)<<": "<<obj.lo<<" to "<<obj.hi<<endl;
  exit(4);
 }
}
void clear(Zone a,Zone b,float limit,const char* desc){
 float g=gap(a,b);minGap=min(minGap,g);
 if(!(g>=limit)){cerr<<"Clearance failure "<<desc<<" at frame "<<lround(T*60)<<" gap "<<g<<endl;exit(3);}
}
Zone train(int j){return {tracks[j]-halfCab,tracks[j]+halfCab};}
float hash(int x){
 unsigned k=unsigned(x)*0x812ee375u+131u;k^=k>>16;k*=0x7feb352d;k^=k>>15;
 return (k&0xffffff)/16777216.f;
}
float smoothNoise(float x,float y){
 float u=floorf(x),v=floorf(y);return noise(u+s(0,1,x-u),v+s(0,1,y-v));
}
float fb(float u,float v){
 return smoothNoise(u,v)+.47*smoothNoise(2.12*u,2.12*v)+.22*smoothNoise(4.37*u,4.37*v)+.11*noise(9.15*u,9.15*v)+.057*noise(18*u,18*v);
}
}
static float randomUnit(int x){return site::hash(x);}
void leaf(V q,V u,V v,int c){
 V n=u.cross(v).unit();if(n.y<0)n=n*-1;
 int h=point(q-u,n);point(q+v,n);point(q+u,n);point(q-v,n);quad(h,h+1,h+2,h+3,c);
}
void tree(V p,bool rose,float size=1){
 // Planted with the entire crown outside the closest rail, wall and roof.
 Push a{M(p,X*size,Y*size,Z*size)};
 int bark=0x673738|wood;
 V trunk(.18,2.32,-.1);
 tube({},trunk,.266,.17,bark,10);
 for(int j=0;j<13;j++){
  float th=2.4*j+.23*p.x,rad=1.3+.58*sin(j*3.91);
  V dir(cos(th),0,sin(th));
  V tip=trunk+dir*rad+Y*(2.9-.7*rad+.47*cos(j*7.1));
  V branch=mix(trunk,tip,.48)+dir*.33-Y*.22;
  tube(trunk,branch,.12,.084,bark,7);tube(branch,tip,.084,.024,bark,6);
  for(int k=0;k<9;k++){
   int seed=k*1957+j*117+int(321*p.x);
   V cluster=tip+V(randomUnit(seed)*1.65-.825,randomUnit(seed+1)*1.41-.705,randomUnit(seed+2)*1.46-.73);
   tube(tip-Y*.61,cluster,.042,.005,bark,5);
   for(int i=0;i<111;i++){
    int ix=seed+i*713;
    float h=randomUnit(ix+4)*2-1,b=randomUnit(ix+5)*6.283,r=sqrt(1-h*h);
    V normal(cos(b)*r,h,sin(b)*r);V q=cluster+normal*(.38+.19*randomUnit(ix+6));
    float gain=.67+.28*randomUnit(ix+9)+.32*sat(.54+.65*normal.dot(sun))+.12*(cluster.y-4);
    int c=rose?(k%2?0xff94ad:0xf4719c):((j+k)%4?0xf5601c:0xffb920);
    int hue=troupe::dye(c,gain);
    float f=.066+.065*randomUnit(ix+3),theta=randomUnit(ix+7)*pi;
    V u=V(cos(theta),sin(theta),.37)*f;
    V v=V(-sin(theta),cos(theta),.063)*(.64*f);
    if(i<62){u=u*1.42;v=v*1.4;}
    leaf(q,u,v,hue|glow);
   }
  }
 }
}
void fir(V p,float h,float r,int seed){
 // Each spire consists of overlapping drooping boughs with broken edges.
 Push b{M(p)};
 tube({},Y*h,.157,.027,0x704839|wood,7);
 for(int level=0;level<11;level++){
  float t=level/11.f,y=h*(.2+.77*t),w=r*(1-t);
  int col=level%2?0x28524d:0x244847;
  tube(Y*y,Y*min(h,y+.25f*h),w*.64,.018,col,9);
  for(int i=0;i<13;i++){
   float a=i*2.4+level*.91+seed*.81;
   V d(cos(a),0,sin(a)),u(-d.z,0,d.x);
   float span=w*(.74+.24*randomUnit(seed+level*39+i));
   V center=Y*(y+.15*h*(1-.45*t)),tip=d*span+Y*(y-.071*h*randomUnit(i*113+seed+level));
   for(int j=-1;j<=1;j++){
    V q=tip+u*(j*span*.17);
    V n=(d+Y*.64).unit();
    int a=point(center,n);point(q,n);point(mix(q,center,.53)+u*(w*.24),n);
    tri(a,a+1,a+2,troupe::dye(col,.76+.62*randomUnit(i*21+j+level*127+seed)));
   }
  }
 }
}
void lake(){
 for(int i=-9;i<=9;i++)for(int j=-17;j<6;j++)box({i*5.,-1.1,j*3.},{5.001,.1,3.001},0x6d90af|glass);
 for(int i=-12;i<8;i++)for(int j:{-1,1}){
  pole({j*1.88,-1.05,i*1.78-.44},.141,1.03,0x632d29|wood);
 }
 for(int j:{-1,1})for(float z:{-4.5f,-12.5f}){
  float x=j*6.7;
  ell({x,-1.47,z},{2.78,1.01,3.1},0x573d46|crust,16);
  site::clear({x-3.4f,x+3.4f},{-2.45,2.45},.65,"bridge canopy");
  auto first=vertices.size();tree({x,-.55,z},true);
  site::clear(site::bounds(first),{-2.45,2.45},.45,"bridge tree to rails");
 }
}
void cortile(){
 box({0,-.28,-3},{39,.34,31},0x67433b);
 for(int j=-14;j<=7;j++)for(int i=-9;i<=9;i++){
  int seed=(i+48)*71+j;int c=troupe::dye(0xc69b86,.94+.12*randomUnit(seed));
  beam({1.25*i+.625*(j%2),-.068,.89*j},{1.235,.136,.874},c|crust,.025);
 }
 // Detached pagoda behind the smithy. The two roofs have separate footprints.
 {Push pag{M(V{-2.04,0,-15.3})};
  for(int k=0;k<4;k++){
   float w=3.55-.41*k;box({0,1.49+k*3,0},{w*1.37,3,2.72},red);
   for(int j=-2;j<=2;j++){
    V v(j*w*.24,1.49+3*k,1.38);
    box(v,{.18*w,1.38,.1},0x542a37);box(v+Z*.06,{.143*w,1.17,.04},0xfde0aa|glow);
    for(float h:{-.45f,0.f,.45f})box(v+V(0,h,.09),{w*.15,.044,.04},black);
    box(v+Z*.09,{.045,1.17,.07},black);
   }
   roof({0,3+k*3.,0},w);
  }
  pole({0,12,0},.068,2.13,gold);
  for(int k=0;k<7;k++)pole({0,12.91+.132*k,0},.246-.018*k,.072,gold);
 }
 for(int j:{-1,1}){
  auto first=vertices.size();tree({j*5.38,0,-3.17},false,.862);
  for(size_t k=first;k<vertices.size();k++){
   V v=vertices[k].p;
   if(abs(v.x)<4.29&&v.z<-5.17&&v.y>3.11&&v.y<4.85){cerr<<"Courtyard canopy near eaves "<<v.x<<" "<<v.z<<endl;exit(5);}
  }
  tree({j*8.68,0,-10.5},false,1.2);
 }
 box({0,1.66,-8.75},{7.7,3.32,2.67},0xe9ae6f|crust);roof({0,3.34,-8.75},4.18);
 for(int i=-3;i<=3;i++){
  V v(i*1.04,0,-7.36);box(v+Y*1.6,{.148,3.3,.21},0xad4530|wood);
  pole(v,.17,.36,0x665255|crust);
  if(i==3)continue;
  v=v+X*.52;
  box(v+Y*1.46,{.885,2.94,.094},0x6f3430|wood);
  box(v+V(0,1.97,.063),{.794,1.56,.051},0xffd695|glow);
  for(int j=-2;j<=2;j++)box(v+V(.15*j,1.97,.115),{.038,1.61,.06},0x592d2a);
  for(int k=0;k<6;k++)box(v+V(0,1.21+.298*k,.112),{.81,.041,.07},0x592d2a);
  box(v+V(0,.59,.1),{.71,.8,.077},0x914538|wood);
 }
 for(int j:{-1,1})lanternPost({3.07*j,0,-5.81});
 for(int i=0;i<180;i++){
  float x=randomUnit(i*163)*11-5.5,z=randomUnit(i*163+1)*11-7;
  if(abs(x)<1.43&&abs(z)<.48)continue;
  Push q(M(V{x,.009,z})*ry(6.28*randomUnit(i*163+2)));
  int col=i%3?0xf09a26:0xca3d17;
  for(int k=-2;k<=2;k++){
   float a=k*.76;V u(sin(a),0,cos(a)),v(-u.z,0,u.x);
   leaf(u*.037,u*.056,v*.024,col);
  }
 }
}
void bamboo(float t){
 // Integrate the center of a rotating cylinder. Keep its lowest point above the tile.
 float dt=max(0.f,t-1.876f),a=min(dt,.84f),theta=.5*pi*s(.01,.825,dt);
 float floorY=.725*cos(theta)+.157*sin(theta);
 V base(.815,0,-.38);
 for(int j=0;j<2;j++){
  V p=base;
  if(j){
   float y=max(floorY,2.178f+1.77f*a-5.64f*a*a);
   y+=.092*sin(pi*s(.774,.974,dt));
   p=base+V(1.51*a+.052*s(.84,1,dt),y,-.14*a);
  }else p=p+Y*.725;
  Push q(M(p)*rz(j?-theta:0)*M(Y*(-.725)));
  pole({},.15,1.45,0x79a235);
  for(int i=0;i<31;i++){
   float ang=i*.20268;V v(.149*cos(ang),0,.149*sin(ang));
   tube(v,v+Y*1.45,.003,.003,i%3?0x688c21:0xb4c95b,4,false);
  }
  for(float h:{.08f,.53f,.99f,1.37f}){
   pole(Y*h,.157,.034,0x526b22);pole(Y*(h+.024),.157,.016,0xdabe69);
  }
  pole(Y*1.45,.149,.0015,0xf3da92);pole(Y*1.452,.107,.001,0x514422);
 }
}
