#pragma once
const float laneX=-1.84;
float steer(float t){return .046*sin(t*4.14)+.028*sin(t*3.65);}
float spring(float t){return .0092*sin(t*10.1)+.006*cos(t*15.18);}
void convertible(float t){
 const int enamel=0x00adba,chrome=0xcbd1d7|metal,seat=0xb14d31|cloth,blackrubber=0x222332;
 auto first=vertices.size();float run=distanceRoad(t);
 Push b{M(V{laneX,0,run})};
 for(int i:{-1,1})for(int j:{-1,1}){
  V p(i*1.012,.369,j*1.061);
  tube(p-X*.142,p+X*.142,.366,.366,blackrubber,40);
  for(int k=-3;k<=3;k++)tube(p+X*(k*.04),p+X*(k*.04+.018),.369,.369,0x2b2932,32);
  p=p+X*(i*.145);
  tube(p,p+X*(i*.03),.26,.26,chrome,32);
  tube(p+X*(i*.03),p+X*(i*.036),.221,.221,0x21232b,32);
  tube(p+X*(i*.036),p+X*(i*.057),.086,.086,chrome,18);
  for(int k=0;k<5;k++){
   float u=k*2*pi/5+travel::wheel(run,.369);
   V spoke=travel::spoke(u);
   tube(p+X*(.041*i),p+X*(.041*i)+spoke*.223,.031,.041,chrome,7);
   ball(p+X*(.055*i)+spoke*.063,.013,blackrubber,6);
   if(!k)ball(p+X*(.041*i)+spoke*.247,.021,gold,8);
  }
 }
 Push suspension{M(V{0,spring(t),0})};
 beam({0,.56,.025},{1.813,.51,3.46},enamel,.158);
 beam({0,.884,-1.091},{2.19,.48,1.101},enamel,.191);
 beam({0,.86,1.13},{2.262,.49,1.42},enamel,.204);
 ell({0,1.041,1.088},{.954,.132,.754},enamel,40);
 for(int j:{-1,1}){
  beam({j*1.078,.819,0},{.218,.536,3.32},enamel,.098);
  beam({j*1.188,.976,-.11},{.023,.041,.325},chrome,.01);
  beam({j*1.183,.632,.035},{.036,.039,1.39},0x006874,.012);
  for(int k=0;k<4;k++)beam({j*1.222,.879,.822+k*.089},{.039,.202,.037},0x1c5660,.014);
  beam({j*1.165,.852,0},{.043,.035,3.21},chrome,.015);
  beam({j*.516,.977,-.428},{.811,1.06,.306},seat,.147);
  beam({j*.516,1.491,-.448},{.479,.449,.222},seat,.105);
  for(int k=-2;k<=2;k++)beam({j*.516+k*.132,1.15,-.268},{.102,.544,.056},0xca653d|cloth,.023);
  beam({j*.981,.805,1.21},{.51,.59,1.25},enamel,.191);
  V lens(j*.913,.844,1.807);
  tube(lens,lens+Z*.076,.223,.223,chrome,36);
  tube(lens+Z*.076,lens+Z*.098,.173,.173,0xffdf8b|glow,36);
  tube(lens+Z*.098,lens+Z*.107,.151,.151,0xfff8d9|glow,36);
  for(int k=-3;k<=3;k++)tube(lens+V(k*.034,-.09,.111),lens+V(k*.034,.09,.111),.003,.003,0xffebb0|glow,4);
  lamps.push_back({B*lens+Z*.117,.361,0xffe27a});
  tube({j*1.036,1.021,.456},{j*.979,1.551,.241},.037,.031,chrome,10);
  tube({j*1.041,1.087,.37},{j*1.266,1.236,.372},.04,.027,chrome,10);
  ell({j*1.284,1.239,.391},{.158,.094,.088},enamel,20);
  tube({j*.574,1.099,1.554},{j*.64,1.108,.721},.016,.012,chrome,8);
 }
 tube({-.99,1.551,.241},{.99,1.551,.241},.026,.026,chrome,12);
 beam({0,.671,1.838},{1.349,.485,.116},chrome,.05);
 beam({0,.673,1.89},{1.25,.389,.081},0x262531,.036);
 for(int i=-8;i<=8;i++)beam({.072*i,.675,1.938},{.022,.373,.031},chrome,.01);
 tube({0,.695,1.948},{0,.695,1.993},.105,.105,gold,24);tube({0,.695,1.994},{0,.695,1.999},.078,.078,enamel,24);
 beam({0,.315,1.481},{2.031,.164,.379},0x302e3a,.057);
 for(int j:{-1,1}){
  tube({j*.907,.558,1.812},{j*.907,.558,1.844},.073,.073,chrome,12);
  tube({j*.907,.558,1.844},{j*.907,.558,1.863},.057,.057,0xff9b24|glow,12);
 }
 beam({0,.397,1.868},{2.391,.127,.174},chrome,.061);
 for(int i:{-1,1})beam({i*.816,.403,1.937},{.112,.242,.136},blackrubber,.047);
 site::contained(site::bounds(first),{-3.32f,-.37f},"roadster");
}
void car(Pen&g,float t){
 float d=steer(t);
 V anchor(laneX+.476,0.031+spring(t),distanceRoad(t)-.066);
 cel::Pin pin(anchor,.829);
 double w=pin.unit;
 {
  Layer mask(g,anchor,1.31,3.6);
  g.save(pin.foot.x,pin.foot.y,pin.angle,w,w);
  Player a(68);acting(a,t);a.seated=true;a.p.pose="hip";a.p.mood="smile";
  a.turn=.6*glanceAt(t,1.94,2.85)-.25*glanceAt(t,3.17,3.58);
  a.glance=.72*glanceAt(t,1.82,2.67)-.54*glanceAt(t,3.04,3.45);
  a.lean=d*.11;a.blink=blinkAt(t,2.21)+blinkAt(t,3.25);
  a.tilt=-.126*sin(3.74*t);a.nod+=4.8*sin(pi*ease(2.39,3.37,t));
  a.draw(g);g.end();
 }
 // The rim and hands share one steering transform, between the column and the windshield.
 V pivot(laneX+.476,1.254+spring(t),distanceRoad(t)+.168);
 Layer mask(g,pivot,1.,1.);
 V q=cam.proj(pivot);
 g.save(q.x,q.y,d,w,w);
 for(int j:{-1,1})g.wire({{j*39.,2.},{j*35.,-14}},6,0x201c2b);
 g.oval(0,0,38,38,0x2b2735,6,0x2b2735,.031);
 g.wire({{-36,-7},{0,4},{36,-7}},5,0x4e5256);
 g.wire({{0,4},{0,37}},6,0x413737);
 g.oval(0,0,9,9,0xd4dbdb,3,0x221924);
 for(int j:{-1,1}){g.oval(j*35,-14,7.6,9,0xfff7ec,2.7,0x1c1921);g.wire({{j*33.,-14},{j*38.,-15}},1.17,0xb38e7f);}
 g.end();
}
