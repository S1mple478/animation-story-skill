using cel::P;using cel::Pen;using coverage::Pose;
const int navy=0x162237,steel=0x8296a4|metal,silver=0xb0c2cb|metal,seam=0x43596b|metal,blue=0x123b66|metal,gold=0xffad13,red=0xda2e24;
float prog(float a,float b){return .41*sat((T-a)/(b-a))+.59*s(a,b);}
void span(float a,float b,Pose start,Pose end){
 if(T<a||T>=b)return;float f=prog(a,b);Pose p={mix(start.aim,end.aim,f),mix(start.width,end.width,f),mix(start.range,end.range,f),mix(start.yaw,end.yaw,f),mix(start.high,end.high,f),mix(start.roll,end.roll,f)};
 coverage::take(round(T*60),p,true);
}
float hash0(int i){return table[(1241*i+84947)&262143]+.5;}
void pipe(V a,V b,float r,int c,int n=10){tube(a,b,r,r,c,n,false);}
void ring(V p,float r,float w,int c){Push k(M(p)*rx(pi/2));torus({},r,w,c,32);}
int darkHole=0x150f1d;
void damage(V p,V n,float r,int tint=0){
 Push k(axis(p,n));tube({0,-.022,0},{0,.012,0},1.37*r,1.16*r,tint?0xffffff|glow:0x784333,9);
 tube({0,.012,0},{0,.02,0},r,r,tint?0xff2115|glow:darkHole,10);
}
void wing(int j,bool tail,int hits){
 float d=tail?2.82:7,cz=tail?-4.25:.23;
 float h=tail?.075:.169,sz=tail?.73:1.47;
 auto center=[&](float k){return V(j*k*d,(tail?.29:0)+k*(tail?.1:.39),cz-(tail?.24:.68)*k);};
 auto skin=[&](float k,float t){return center(k)+V(0,h*(1-.49*k)*cos(t),sz*(1-.54*k)*sin(t));};
 for(int i=0;i<22;i++){
  for(int u=0;u<20;u++){
   float a=i*.04545,b=(i+1)*.04545;
   int k=vertices.size();
   for(float x:{a,b})for(float f:{u*pi/10,(u+1)*pi/10}){
    V v=skin(x,f);if(i==21&&x==b)v=center(x)+(v-center(x))*.72;
    point(v,V(-.042*j,cos(f),.12*sin(f)).unit());
   }
   int c=i>=20?(j>0?red:gold):i==19?navy:((i/3+u/3)%2==0?0x98acb8:0x90a4b1)|metal;
   quad(k,k+1,k+3,k+2,c);
   if(i==21){point(center(1),X*j);tri(k+2,k+3,k+4,c);}
   if(i%3==1||i==19)pipe(skin(a,u*pi/10),skin(a,(u+1)*pi/10),.009,seam,5);
  }
 }
 for(float f:{-.93f,.87f})pipe(skin(.08,f),skin(.971,f),.013,seam);
 if(!tail){
  Push mk(axis(center(.73)+Y*.102,V(-.045*j,1,0)));
  for(int q=0;q<3;q++)tube(Y*(.009*q),Y*(.009*q+.008),.56-.16*q,.56-.16*q,q==2?red:q?ivory:blue,32);
 }
 if(hits)for(int i=0;i<(tail?13:49);i++){
   int r=i*4+(j+1)*713+(tail?16:76);
   float k=.155+hash0(r)*.77,f=hash0(r+1)*1.94-.97;
   if(!tail&&k>.205&&k<.44)k+=.243;
   damage(skin(k,f),Y,(tail?.035:.043)+hash0(r+2)*.038,hits==2);
 }
}
void motor(int j,float spin,bool guard,bool wreck){
 Push engine(M(V{2.26*j,.16,.41}));
 {Push body(rx(pi/2));lathe({},{1,1,1},steel,{{-2,.04,-1,0},{-1.68,.36,-.62,1},{-.97,.602,-.21,1},{.25,.63,0,1},{.83,.61,.1,1}},36);}
 for(float z:{-.81f,-.17f,.21f})ring(Z*z,.628,.014,seam);
 tube(Z*.48,Z*1.06,.654,.64,guard?0x109b7b|metal:blue,36);
 tube(Z*.998,Z*1.25,.65,.61,gold,36);
 ring(Z*1.21,.555,.067,gold);
 tube(Z*1.227,Z*1.256,.528,.532,0x111422,40);
 for(int i=0;i<12;i++){
  Push a(rz(i*pi/6));pipe({0,.16,1.26},{0,.49,1.26},.069,seam);pipe({0,.24,1.333},{0,.43,1.333},.019,steel);
  ball({0,.65,.87},.023,silver,8);
 }
 if(guard){
  float lift=1-s(46.44,47.65);
  {Push arm(M(Y*(lift*1.2)));for(int i=-6;i<=6;i++){Push k(rz(i*.1745));beam({0,.657,.164},{.124,.066,1.54},(i%3?0x47746b:0x386862)|metal,.019);for(float z:{-.5f,.8f})ball({0,.692,z},.026,silver,8);}}
 }
 if(wreck&&j<0){
  for(int i=0;i<16;i++)damage(V(hash0(i)*.55-.28,.61,hash0(i+4)*1.31-.51),Y,.09);
  return;
 }
 tube(Z*1.26,Z*1.65,.23,.156,steel,20);
 for(int i=0;i<3;i++){
  Push k(rz(i*pi*2/3+spin+.22*j));
  ell({0,.876,1.479},{.113,.8,.047},navy,14);
  beam({0,1.61,1.48},{.134,.181,.061},gold,.028);
 }
 ell(Z*1.55,{.205,.205,.353},red,24);
}
float radius(float z){return z<-.7?.82+.135*(z+.7):z>2.53?.82-.115*(z-2.53):.82;}
void bomber(int hits,float spin,bool guard=false,bool wreck=false,bool gear=false){
 for(int j:{-1,1}){wing(j,false,hits);wing(j,true,hits);motor(j,spin,guard,wreck);}
 {Push k(rx(pi/2));lathe({},{1,1,1},steel,{{-5.37,.01,-1,0},{-5.12,.214,-.36,1},{-.7,.82,-.1,1},{2.53,.82,.04,1},{3.69,.69,.19,1},{4.04,.51,.8,1},{4.26,.02,1,0}},40);}
 for(int i=0;i<12;i++){float z=-4.9+i*.78;ring(Z*z,radius(z),.011,seam);}
 for(int j:{-1,1}){
  for(int i=0;i<6;i++){
   float z=.83-i*.66,x=j*(radius(z)-.051);
   ell({x,.263,z},{.046,.156,.193},navy);
   ell({x+j*.013,.263,z},{.049,.124,.159},0x1b4053|glass);
  }
 }
 for(float z:{-3.71f,-3.41f})tube(Z*z,Z*(z+.18),radius(z)+.014,radius(z+.18)+.014,z<-3.5?red:ivory,30);
 ell({0,.65,-4.41},{.096,1.14,.773},blue,30);
 ell({0,1.51,-4.41},{.106,.3,.509},gold,26);
 ell({0,1.13,-4.41},{.111,.249,.249},ivory,18);
 ell({0,.486,2.43},{.689,.792,1.288},navy,32);
 ell({0,.52,2.445},{.664,.78,1.237},0x16466a|glass,32);
 for(int i=-1;i<=1;i++){
  float a=.754*i;
  for(int k=-6;k<6;k++){
   auto pos=[&](float b){return V(.666*cos(a)*sin(b),.52+.79*cos(a)*cos(b),2.445+1.24*sin(a));};
   pipe(pos(k*.25),pos((k+1)*.25),.036,seam);
  }
 }
 arc({0,.61,1.19},{0,2,2.47},{0,.61,3.71},.029,seam,15);
 ell(Z*3.754,{.68,.685,.681},blue,32);ring(Z*3.66,.693,.057,gold);ell(Z*4.243,{.444,.427,.288},0x132f42|glass,24);
 for(int j:{-1,1})arc({0,.39,4.258},{j*.07,0,4.775},{0,-.4,4.258},.028,seam);
 pipe({0,.69,.36},{0,1.61,.17},.032,navy);pipe({0,1.6,.17},{0,1.77,-4.39},.009,navy,5);
 if(hits)for(int i=0;i<55;i++){
  float z=-3.08+hash0(22+i*3)*4.34,a=(hash0(23+i*3)-.5)*3.53;
  V n(sin(a),cos(a),0);damage(Z*z+n*radius(z),n,.038+.042*hash0(i+83),hits==2);
 }
 if(gear)for(int j:{-1,1,0}){
  V p(j*2.26,-1.692,j?.47:3.05);
  tube(p,p+Y*1.27,.071,.111,steel);
  {Push k(M(p)*rz(pi/2));torus({},.25,.117,navy);tube(Y*(-.11),Y*.11,.17,.17,steel);}
 }
}
