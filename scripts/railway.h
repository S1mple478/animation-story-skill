#pragma once
float lead(float t){return travel::rail(t);}
float other(float t){return travel::express(t);}

void trainWheel(float z,int side,float roll,int c,float r=.55){
 float x=side*site::gauge;
 V p(x,.19+r,z);
 auto slice=[&](float d,float len,float radius,int col){
  tube(p+X*(side*d),p+X*(side*(d+len)),radius,radius,col,28);};
 slice(-.1,.19,r,0x34313a|metal);slice(.09,.021,r*.94,0xacb9cd|metal);slice(.111,.01,r*.87,c);slice(.121,.01,r*.77,0x202337);
 int spokes=r>.5?7:6;
 for(int h=0;h<spokes;h++){
  float a=h*2*pi/spokes+travel::wheel(roll,r);
  V q=p+X*(side*.141);
  tube(q,q+travel::spoke(a)*(.84*r),.032,.024,c,6);
 }
 slice(.125,.048,r*.241,gold);slice(.173,.02,r*.114,0x373139);
}
void engine(V p,float ride,bool rival){
 Push o{M(p)};int blue=rival?0xc32131:0x1672b4,trim=rival?0x1c3861:0xd53323,iron=0x272d40;
 beam({0,1.25,-2.44},{2.82,.22,5.39},trim,.054);
 beam({0,1.38,-2.44},{2.9,.06,5.44},gold,.025);
 box({0,.88,-2.5},{1.89,.61,4.94},iron);
 for(int side:{-1,1}){
  for(int j=0;j<4;j++)trainWheel(-.32-1.28*j,side,ride,blue);
  V crank(side*1.38,.74+.29*cos(ride/.55),-.32+.29*sin(ride/.55));
  beam(crank-Z*1.92,{.095,.115,3.95},0xada79b|metal);
  for(int k=0;k<4;k++)tube(crank-Z*(1.28*k)-X*(side*.13),crank-Z*(1.28*k)+X*(side*.07),.077,.077,gold,10);
 }
 V c(0,2.43,0);
 tube(c-Z*3.54,c,1.015,1.015,blue,56);
 for(float z:{.06f,.54f,1.2f,2.73f,3.23f})tube(c-Z*z,c-Z*(z+.071),1.04,1.04,gold,56);
 tube(c-Z*.56,c+Z*.06,1.027,1.027,iron,56);
 auto disc=[&](V v,float r,float thick,int hue){tube(v,v+Z*thick,r,r,hue,48);};
 for(int j:{-1,1}){
  tube({j*.73,3.164,-.37},{j*.73,3.164,-3.22},.037,.037,gold,9);
  for(int i=0;i<6;i++)ball({j*.73,3.16,-.46-i*.54},.052,gold,8);
 }
 disc(c+Z*.06,1.018,.036,gold);disc(c+Z*.096,.981,.036,0x273045);disc(c+Z*.132,.878,.064,0x1a202c);
 {Push a(M(c+Z*.196)*rx(pi/2));torus({},.844,.025,0x505665|metal,52);}
 for(int i=0;i<14;i++){
  float a=i*2*pi/14;ball(c+V(.772*cos(a),.772*sin(a),.2),.023,0x8c8e96|metal,8);
 }
 for(int k=0;k<26;k++){float a=k*pi/13;ball(c+V(.931*cos(a),.931*sin(a),.141),.029,0xd19b52|metal,8);}
 for(int j:{-1,1}){
  for(float dy:{-.39f,.37f})beam(c+V(j*.73,dy,.224),{.275,.071,.051},0x45475a);
  beam({j*1.22,1.005,.15},{.344,.52,.59},iron,.082);
  disc({j*1.22,1.02,.41},.183,.046,gold);
  for(int k=1;k<=4;k++)pole({j*1.18,1.4,-k*.73},.038,1.21,gold);
  tube({j*1.18,2.61,-.73},{j*1.18,2.61,-3.56},.044,.044,gold);
  for(int k=0;k<11;k++)ball({j*1.42,1.266,-k*.44},.035,gold,6);
 }
 disc(c+Z*.188,.285,.038,gold);disc(c+Z*.226,.253,.011,0x8e1d23);
 // Brass number plate, made of raised strokes.
 float d=rival?.04:0;V a=c+Z*.253;
 if(!rival){tube(a+V(-.077,.075,0),a+Y*.132,.024,.024,gold,8);tube(a+Y*.132,a-Y*.134,.031,.031,gold,8);}
 else{tube(a+V(-.1,.118,0),a+V(.089,.118,0),.025,.025,gold,8);tube(a+V(.089,.118,0),a+V(-.071,-.123,0),.027,.027,gold,8);}
 tube(a+V(-.09,-.13,0),a+V(.09,-.13,0),.022,.022,gold,8);
 V lamp(0,3.721,-.05);
 beam(lamp-Z*.068,{.724,.681,.622},blue,.065);
 beam(lamp+Y*.35-Z*.068,{.81,.072,.72},gold,.032);
 disc(lamp+Z*.249,.302,.063,gold);disc(lamp+Z*.313,.258,.022,0xffd26a|glow);
 disc(lamp+Z*.336,.217,.012,0xfffbd6|glow);lamps.push_back({p+lamp+Z*.354,.84,0xffc14d});
 for(int k=-7;k<=7;k++){
  float z=1.37-.096*abs(k);
  tube({k*.177,1.16,.272},{k*.192,.275,z},.054,.047,k%2?trim:iron,7);
  if(k<7)tube({k*.192,.275,z},{(k+1)*.192,.275,1.37-.096*abs(k+1)},.062,.062,gold,8);
 }
 pole({0,3.37,-2.51},.406,.64,gold);ell({0,4.01,-2.51},{.405,.32,.405},gold);
 pole({0,3.32,-1.23},.292,1.04,iron);tube({0,4.36,-1.23},{0,4.78,-1.23},.292,.442,iron);
 for(float y:{3.52f,4.28f,4.76f})pole({0,y,-1.23},y<4.7?.328:.484,.084,gold);
 beam({0,2.82,-4.29},{2.94,2.88,1.865},blue,.042);beam({0,4.31,-4.29},{3.251,.18,2.31},iron,.067);
 beam({0,4.211,-4.29},{3.206,.052,2.25},gold);
 for(int j:{-1,1}){
  box({j*1.036,3.589,-3.34},{.687,.96,.05},gold);box({j*1.036,3.59,-3.303},{.557,.84,.042},0xffcd75|glow);
  box({j*1.476,3.412,-4.29},{.05,1.125,1.32},gold);box({j*1.515,3.41,-4.29},{.041,1.,1.193},0xffcf8b|glow);
  box({j*1.544,3.41,-4.29},{.052,1.,.056},iron);
 }
 for(int i=0;i<5;i++){
  float z=-8.26-i*5.77;
  box({0,1.01,z},{2.84,.32,5.32},iron);box({0,2.36,z},{2.77,2.38,5.22},(i%2?0x834330:0xcc5327)|wood);
  for(int k=-2;k<=2;k++)box({0,3.71,z+1.02*k},{2.9,.045,.057},0x5e606a|metal);
  for(int j:{-1,1}){
   box({j*1.475,2.26,z},{.057,2.1,1.75},0x862d19|wood);
   for(int h:{-1,1})box({j*1.501,2.3,z+h*.86},{.042,2.19,.08},iron);
   box({j*1.53,2.28,z},{.034,.082,1.46},gold);
  }
  box({0,3.61,z},{2.98,.16,5.31},iron);box({0,.82,z+2.831},{.42,.25,.73},iron);
  for(int j:{-1,1}){
   for(int k=-5;k<=5;k++)box({j*1.421,2.36,z+k*.49},{.084,2.36,.108},0x693227);
   for(int k:{-1,1})trainWheel(z+1.82*k,j,ride,iron,.37);
  }
 }
}
void rail(float t){
 using namespace site;

 bool station=t<1.62;
 clear(train(0),train(1),.75,"parallel trains");
 if(station)clear(train(0),{.47,4.1},.4,"platform edge");
 for(int k=-33;k<23;k++){
  float z=k*1.6;
  if(!station&&k%5==0){
   for(int side:{-1,1}){
    V m(.63+side*4.74,-.041,z);
    pole(m,.072,1.087,0x61534b|wood);
    box(m+Y*1.046,{.249,.403,.121},0xf4dfb3);
    box(m+Y*1.075,{.261,.111,.14},0xd2481b);
   }
  }
  for(int m=-9;m<=9;m++)box({m*4.,-.132,z},{4.001,.18,1.601},0x806b5b|crust);
  for(int j=0;j<(station?1:2);j++){
   float x=tracks[j];
   for(int u=0;u<2;u++)box({x,.013,z+.8*u},{3.26,.115,.316},0x724934|wood);
   for(int side:{-1,1}){
    float xx=x+side*gauge;
    box({xx,.126,z},{.091,.11,1.602},0x696b75);
    box({xx,.168,z},{.147,.044,1.602},0x9da1aa|metal);
    if(z>-18)for(int u=0;u<2;u++)box({xx,.082,z+.8*u},{.33,.05,.21},0x383339);
   }
  }
  for(int i=0;i<(z<-13?50:196);i++){
   int v=k*1023+i*9;float x=-5.9+randomUnit(v)*13.4;
   float h=.052+.044*randomUnit(v+4),d=z+randomUnit(v+1)*1.6-.8;
   if(abs(abs(x-tracks[0])-gauge)<.24||abs(abs(x-tracks[1])-gauge)<.24)continue;
   if(abs(remainderf(d,.8))<.27)continue;
   ell({x,-.038,d},{h*1.23,h,h*.91},troupe::dye(0x968879,.47+.88*randomUnit(v+3)),6);
  }
 }
 for(int k=-18;k<=12;k++)for(int j:{0,1}){
  float z=k*2.95;
  float x=tracks[j]+(j?1:-1)*(4.37+1.18*randomUnit(233*k+j));
  float h=4.4+4*randomUnit(19*k+j),r=1.11+.26*randomUnit(179*k+j);
  for(int u=0;u<2;u++)clear({x-r*1.17f,x+r*1.17f},train(u),.82,"pine crown");
  auto first=vertices.size();fir({x,-.05,z},h,r,k*21+j);
  fir({x+(j?4.4:-4.4),-.05,z+.91},h*1.33,1.75,k*11+j);
  auto trees=bounds(first);
  for(int u=0;u<2;u++){
   clear(trees,train(u),.82,"actual branches to train");
   treeGap=min(treeGap,gap(trees,train(u)));
  }
 }
 if(station){
  auto d=vertices.size();
  for(int k=-12;k<=5;k++){
   box({2.285,.126,k},{3.63,.34,.991},0xb17d54|wood);
   box({.62,.302,k},{.16,.012,.995},0xffce5d);
  }
  lanternPost({3.66,.297,-1.8});lanternPost({.91,.297,-5.1});
  deckGap=min(deckGap,gap(bounds(d),train(0)));
  clear(bounds(d),train(0),.4,"platform and posts");
 }
 auto startTrain=vertices.size();
 engine({tracks[0],0,lead(t)},lead(t),false);
 contained(bounds(startTrain),train(0),"lead train");
 if(!station){
  startTrain=vertices.size();
  engine({tracks[1],0,other(t)},other(t),true);
  contained(bounds(startTrain),train(1),"second train");
 }
}
