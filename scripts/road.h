#pragma once
float distanceRoad(float t){return travel::car(t);}
void road(float t){

 // A fixed distant tunnel joins the pavement to the mountain.
 for(int k=0;k<9;k++){
  box({0,-.142,-53-2.*k},{9.3,.26,2.006},0x62667d|crust);
  for(int j:{-1,1})box({j*13.,-.162,-53-2.*k},{16.7,.235,2.006},0x94a445|crust);
 }
 for(int j:{-1,1}){
  ell({j*16.,-1.7,-68.4},{10.65,10.74,8.45},0x72955a|crust,34);
  box({j*6.23,1.33,-57},{2.11,2.7,4},0xcfb681|crust);
  for(int k=0;k<4;k++)box({j*6.24,.36+.67*k,-54.975},{2.15,.085,.12},0x977a54);
 }
 ell({0,-1.34,-75.2},{21.,15.81,9.7},0x648852|crust,40);
 box({0,1.35,-60},{10.7,2.76,1.2},0x43455b|glow);
 for(int k=0;k<24;k++){
  float a=k*pi/24,b=(k+1)*pi/24;
  V v(cos(a),sin(a),0),u(cos(b),sin(b),0),p(0,2.6,-59.12);
  int id=point(p,Z);point(p+v*5.37,Z);point(p+u*5.37,Z);tri(id,id+1,id+2,0x43455b|glow);
  Push q(M(V{0,2.6,-57})*rz((a+b)*.5));
  box({6.24,0,0},{2.12,.963,4},(k%2?0xe5c69a:0xcba67d)|crust);
  box({5.316,0,.45},{.293,.756,3.3},0xffedce);
 }
 for(int j:{-1,1})for(int k=0;k<3;k++)box({j*4.73,2.3,-55.71-1.6*k},{.21,.44,.16},0xffd959|glow);
 // Recessed interior, receding lights and a daylight opening through the far end.
 for(int n=0;n<8;n++){
  float a=powf(.8,n);float z=-59.08+.041*n;
  float bottom=1.4*(1-a);
  int col=n==7?0xffeabd:troupe::dye(0x545a71,1-.058*n);
  box({0,bottom+1.37*a,z},{10.32*a,2.74*a,.015},col|glow);
  for(int k=0;k<24;k++){
   float l=k*pi/24,r=(k+1)*pi/24;V m(0,bottom+2.71*a,z);
   int id=point(m,Z);point(m+V(cos(l),sin(l),0)*5.16*a,Z);point(m+V(cos(r),sin(r),0)*5.16*a,Z);tri(id,id+1,id+2,col|glow);
  }
  for(int j:{-1,1}){
   box({j*3.71*a,bottom+5.1*a,z+.02},{.91*a,.21*a,.015},0xffdb85|glow);
   box({j*4.73*a,bottom+1.99*a,z+.02},{.181*a,.35*a,.015},0xffdc94|glow);
  }
 }
 for(int i=-20;i<=20;i++){
  if(abs(i)<5)continue;
  float h=3.5+6*randomUnit(39*i);V p(2.06*i,0,-53+sin(i*9.1)*5);
  site::clear({p.x-.96f,p.x+.96f},{-4.65f,4.65f},.36,"city to roadway");
  int c=i%2?0x87c5e6:0x72b4dc;box(p+Y*(h*.5),{1.92,h,1.9},c|glow);
  box(p+Y*h,{1.81,.34,1.83},0xa1cfe7|glow);pole(p+Y*h,.042,1.37,0x9d7765);
  for(float y=.48;y<h;y+=.58)for(int j=-1;j<=1;j++)box(p+V(j*.546,y,.96),{.451,.275,.081},(randomUnit(i*77+j+int(y*9))>.4?0xeafafe:0x5086bb)|glow);
 }
 for(int i=-26;i<22;i++){
  float z=i*2;
  box({0,-.13,z},{9.3,.26,2.001},0x646474|crust);
  for(int side:{-1,1})for(int off:{-1,1}){
   float x=side*1.84+off*1.01;
   box({x,.00058,z},{.252,.001,2.001},0x616170|crust);
  }
  box({0,.003,z},{.136,.006,1.04},0xfffbef);
  for(int j:{-1,1}){
   box({4.43*j,.003,z},{.13,.006,2.001},0xffeecc);
   box({6.13*j,-.09,z},{2.96,.162,2.001},0x88c731|crust);
   box({4.73*j,0,z},{.145,.164,1.987},0xe0cba4|crust);
   box({22.5*j,-.16,z},{30,.24,2.001},0xffbf32|crust);
   for(int k=0;k<22;k++){
    int seed=k*13+i*301+j;float x=5.31+1.65*randomUnit(seed);
    V p(j*x,0,z+1.98*randomUnit(seed+1)-.99);
    float h=.138+.27*randomUnit(seed+2);
    tube(p,p+Y*h,.019,.012,0x65942a,4,false);
    int cols[]={0xff537b,0xfff9eb,0xff9c15,0xff7ed2};
    for(int n=0;n<5;n++){
     float a=n*1.256;
     leaf(p+Y*h+V(.055*cos(a),.037*sin(a),.022*sin(a)),V(.051*cos(a),.052*sin(a),0),V(-.046*sin(a),.046*cos(a),.051),cols[k%4]|glow);
    }
    ball(p+Y*h,.034,0xffdf71|glow,6);
   }
  }
 }
 for(int j:{-1,1})for(int i=-5;i<6;i++){
  V p(5.04*j,0,i*8-2);
  site::clear({p.x-.173f,p.x+.173f},{-3.22,-.46},1.35,"road lamp");
  if(i%3==0){
   box(p+V(0,2.79,.091),{.177,.96,.06},0x364e5e);
   for(int u=0;u<3;u++)box(p+V(0,2.55+.237*u,.128),{.144,.108,.024},0xffe6a0|glow);
  }
  pole(p,.078,5.2,0xffbc28);pole(p,.17,.54,0x335467);
  for(float h:{.55f,.86f,1.17f})pole(p+Y*h,.088,.116,0x363044);
  V last=p+Y*5.2;
  for(int n=1;n<=7;n++){float a=n*pi/14;V end=p+V(-j*.66*(1-cos(a)),5.2+.66*sin(a),0);tube(last,end,.083,.083,0xffc03a,9);last=end;}
  beam(p+V(-j*1.08,5.86,0),{.984,.15,.32},0x4a5262,.058);
  beam(p+V(-j*1.08,5.771,0),{.829,.045,.24},0xfff5de|glow);
 }
}
