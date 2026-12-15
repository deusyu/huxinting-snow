float stepAt(float a,float b){return sm(a,b,T);}
float hold(float a,float b,float c,float d){return stepAt(a,b)*(1-stepAt(c,d));}
float pulse(float c,float r){return gauss((T-c)/r);}
float key(initializer_list<Key> a){return tween(T,a);}
float lids(initializer_list<float> list){
 float r=0;for(float t:list)r=max(r,hold(t-.087,t,t+.017,t+.123));return r;
}
Material jade={0x27535a,SILK},russet={0x653b2f,SILK},mouse={0x624b3b,HAIR},indigo={0x304058,SILK},flax={0xb5a083,SILK},hand={0xc88b6b,SKIN};
namespace weave {
// Folds and local pigment are anchored to the clothing pattern. No screen-space striping.
template<class Func>void wash(int nu,int nv,Func tint){
 auto first=vert.size()-(nu+1)*(nv+1);
 for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++){
  auto &v=vert[first+(nu+1)*j+i];
  v.color=v.color*tint(float(i)/nu,float(j)/nv);
 }
}
float billow(float x){float n=sinf(x);return n-.33f*cosf(2*x+.24f)+.09f*sinf(3*x);}
float crease(float x){return .55f*gauss(.65f*x-1.34f)-gauss(x);}
float settle(float y,float floor){return floor+.5f*(y-floor+sqrtf(.29f+sq(y-floor)));}
// A bent digit is lofted through MCP, PIP, DIP and fingertip landmarks. Fingernails
// follow the dorsal surface. Creases, colour and widths migrate with the knuckles.
template<class Path,class Normal>void digit(Path spine,Normal back,float r,Material skin,bool macro=false){
 auto frame=[&](float t){
  V d=un(spine(min(t+.002f,1.f))-spine(max(t-.002f,0.f)));
  V L=un(cross(d,back(t)));
  return Axis{spine(t),L,cross(L,d),d};
 };
 auto joint=[](float t){return gauss((t-.41f)*17)+.72f*gauss((t-.697f)*18);};
 auto wrinkles=[](float t){
  float a=(t-.414f)*94,b=(t-.69f)*99;
  return gauss(a)+.6f*gauss(a-2.65f)+.66f*gauss(a+2.3f)+.93f*gauss(b)+.64f*gauss(b-2.4f);
 };
 auto surface=[&](float q,float t,float lift=0.f){
  auto f=frame(t);float k=joint(t),a=cosf(q),s=sinf(q);
  float w=r*(.932f-.235f*t+.063f*k+.043f*gauss((t-.88f)*13)+.112f*gauss(t*7));
  float cut=sqrtf(max(.00005f,1-sq(max(0.f,(t-.927f)/.073f))));
  float top=.083f*k*sm(.26,1,a)-.038f*wrinkles(t)*sq(a);
  float pad=.12f*sm(-.13,-1,a)*gauss((t-.82f)*8);
  float flat=1-.09f*sm(.746,.8,t)*sm(.53,1,a);
  return f({s*w*cut*1.01f,a*(w*(.97f+top+pad)*flat*cut+lift),0});
 };
 int nu=macro?32:16,nv=macro?112:31;
 patch(nu,nv,skin,[&](float u,float v){return surface(TAU*u,v);},true);
 wash(nu,nv,[&](float u,float v){
  float wr=wrinkles(v)*sq(cosf(TAU*u));
  float red=.52f*joint(v)+.44f*sm(.72,.97,v);
  return V{1+.06f*red,1-.127f*red,1-.104f*red}*(.97f-.145f*wr-.16f*sm(.18,0,v));
 });
 auto nail=[&](float u,float v,float lift=0.f){
  float l=(u-.5f)*2,offset=.018f*(1-sq(l));
  float t=mix(.752f-offset,.943f+.014f*(1-sq(l)),v);
  return surface(l*(.724f-.191f*sq(2*v-1)),t,(.049f+.085f*sinf(PI*v)*(1-sq(l))+lift)*r);
 };
 int n=macro?15:8;
 patch(n,n,{0xdca68e,SKIN},[&](float u,float v){return nail(u,v);});
 wash(n,n,[&](float u,float v){
  float fade=sm(.85,.94,v),c=sin(u*PI)*.067f+.94f;
  return V{c+.071f*fade,c+.231f*fade,c+.216f*fade}*(.8f+.2f*sm(.01,.21,v));});
 if(macro){
  sweep([&](float u){return nail(u,0,.006);},[&](float s){return r*.023f*(.4f+.55f*sinf(PI*s));},{0x9f634f,SKIN},16,5);
  for(int j=0;j<3;j++)sweep([&](float s){
   float q=1.12f*(2*s-1);
   return surface(q,.412f+j*.022f+.017f*q*q+.0021f*cosf(q*14),.003f);
  },[&](float v){return (.008f+.003f*j)*sinf(PI*v)*r;},{0x8e5343,SKIN},19,5);
 }
}
void knitWrist(V wrist,V out,float size){
 Axis a={wrist,un(cross(out,Y)),out,O};
 a.f=un(cross(a.r,out));
 lathe(a.scaled(size),{{-6,2.68,2.8},{-1.4,2.29,2.39},{0,1.96,2.24},{.87,1.58,1.72},{1.27,1.07,1.04},{1.48,.15,.12}},hand,28,4,.095);
}
}
void sleeve(V from,V elbow,V wrist,Material cloth,float size=1,bool gathered=false){
 using namespace weave;
 size_t start=vert.size();
 bool macro=T>=58.333f&&T<63.25f;
 // Keep the working sleeve tucked above the kettle. Its shorter outer
 // cuff exposes a strip of linen and leaves the fingers free to close.
 V out=un(wrist-elbow); V end=wrist-out*((gathered?10.5f:macro?5.52f:4.f)*size);
 // Transport the cross section along the arm. A pure Frenet frame flips at inflections.
 auto spine=[&](float t){return bez(from,mix(from,elbow,.86f),mix(elbow,end,.07f),end,t);};
 auto tangent=[&](float t){return un(spine(min(1.f,t+.002f))-spine(max(0.f,t-.002f)));};
 V guide=un(cross(tangent(1),Y));
 V guideAt[65];for(int i=64;i>=0;i--){
  V d=tangent(i/64.f);
  guide=un(guide-d*dot(guide,d));guideAt[i]=guide;
 }
 auto axis=[&](float t){
  int i=min(63,int(t*64));V d=tangent(t);
  V h=un(mix(guideAt[i],guideAt[i+1],t*64-i));
  V up=un(cross(h,d));
  return Axis{spine(t),h,d,up};
 };
 float floor=macro?9.12f:1.3f;
 auto surface=[&](float u,float s,float a=0.f,float along=0.f){
  Axis b=axis(max(s,0.f));float q=u*TAU;
  if(s<0) s*=.167f;
  // Taper the padded upper sleeve into the shoulder seam. Preserve the
  // turned cuff and its inner facing at the wrist.
  float arm=(9.88f-2.38f*s+3.32f*sin(s*PI))*
            (1-(macro?0.f:size<.8f?.079f:.127f)*sm(.88f,.34f,s));
  float fold=.65f*billow(6*q+2.8f*s+.56f*sinf(3*q))+.41f*billow(10*q-6*s+.64f*cosf(4*q));
  float crease1=.84f*crease((s-.54f-.102f*cosf(2*q+1.8f))*43)
    +.73f*crease((s-.35f-.09f*sinf(q))*39)+.77f*crease((s-.75f+.109f*cosf(q+.21f))*44);
  float scale=.34f+.75f*sinf(PI*s);
  float r=arm+scale*(fold+crease1+.14f*sinf(21*q-8*s))+.22f*billow(4*q-2*s)+a;
  float drop=(.63f+6.61f*sm(.22,.82,s))*(.95f+.11f*cosf(q*3+2.4f*s));
  if(gathered)drop*=.32f;
  float amt=sm(.27,.9,s);
  if (s<0.f){
   float t=s*PI*(.4998f/.167f);
   return b(V{sinf(q)*r*cosf(t),8.21f*sinf(t),(cosf(q)*(r+.51f*drop)-drop*.68f)*cosf(t)}*size);
  }
  V p=b(V{sinf(q)*r,(.26f*sinf(q*4)+.45f*sinf(q*2+.87f)+along)*amt,cosf(q)*(r+.51f*drop)-drop*.68f}*size);
  p.y=settle(p.y,floor);
  return p;
 };
 int nu=macro?108:64,nv=macro?84:48;
 // Continue the sleeve through the shoulder in a single mesh. The first
 // rows are cut on a curve, so the shoulder rolls into the coat without a seam.
 auto stitch=[&](float v){float row=v*(nv+16)-16;return row<0?row/16.f:row/nv;};
 patch(nu,nv+16,cloth,[&](float u,float v){return surface(u,stitch(v));},true);
 wash(nu,nv+16,[&](float u,float v){
  float t=stitch(v);
  return 1.f-.24f*gauss((t-.855f)*81)-.18f*gauss((t-.95f)*82)-.11f*sm(.26f,0,t);
 });
 // The turned cuff and its lining are closed surfaces, including in extreme close-up.
 Material trim=cloth.dim(.67f);
 patch(nu,16,trim,[&](float u,float v){
  return surface(u,.865f+.135f*v,.255f+.19f*sinf(PI*v)+.13f*billow(4*PI*v));
 },true);
 for(float v:{.871f,.89f,.966f,.985f}){
  sweep([&](float u){return surface(u,v,.272f);},[&](float){return size*(v<.88f?.158f:.074f);},v==.871f?trim:cloth.dim(1.13f),nu,6);
 }
 // Two narrow rows of warm woven thread, stretching with the sleeve.
 for(float h:{.873f,.961f}){
  sweep([&](float u){return surface(u,h,.48f);},[](float){return .087f;},Material{0xb49158,SILK},nu,5);
 }
 patch(nu,12,trim,[&](float u,float v){return surface(u,1,.31f-.62f*(1-cosf(PI*v)),.61f*sinf(v*PI));},true);
 auto b=axis(1);
 patch(nu,10,cloth.dim(.32),[&](float u,float v){
  V in=b({sinf(u*TAU)*3*size,-4.f,cosf(u*TAU)*3*size});
  return mix(surface(u,1,-.92f),in,v);
 },true);
 // Soft linen inner sleeve with a rolled edge.
 Axis lining={wrist-out*((gathered?4.35f:1.23f)*size),b.r,b.u,b.f};
 lathe(lining.scaled(size),{{-6.4,5.1,5.8},{-4,4.82,5.34},{-3.6,4.92,5.77},{-2.1,4.56,5.25},{-.81,4.2,4.99},{.08,4.32,4.78},{.31,4.15,4.56},{.04,3.95,4.4},{-1,3.9,4.1},{-1.8,2.5,2.7}},flax.dim(.88),52,4,.29);
 // A gathered inner facing closes the recess around the wrist. Its
 // inner edge lies beneath the skin even as the forearm rolls.
 if(size<.8f){
  lathe(lining.scaled(size),{{-.44,4.04,4.49},{-.69,3.49,3.81},{-.41,3.29,3.38},
    {-.75,2.91,3.08},{-.81,2.45,2.51},{-1.07,1.64,1.52},{-1.27,.46,.38}},
    flax.dim(.789f),48,4,.134f);
 }
 knitWrist(wrist,out,size);
 anchorSurface(start,b);
}
void offerHand(V wrist,V d,float k,float size=1){
 using namespace weave;
 V w=un(d),x=un(cross(Y,w)),y=cross(w,x);
 Axis a=Axis{wrist,x,y,w}.scaled(size);
 size_t start=vert.size();
 float grip=hold(57.526,57.82,58.35,58.71);
 bool clasp= k>0&&w.y>.2f;
 bool arriving=k<0&&w.z<-.7f;
 float palm=clasp?1.f:-1.f;
 float curl=clasp?.89f*grip:arriving?.52f*grip:.13f;
 float twist=clasp?.32f:arriving?.49f:-.152f*k;
 a=a.at(O,0,0,twist);
 patch(36,18,hand,[&](float u,float v){
  float q=TAU*u,r=2.54f+1.42f*sm(.0,.66,v);float edge=sqrtf(max(.0f,1-sq(max(.0f,(v-.76f)/.24f))));
  float root=.78f+.22f*sm(.0f,.38f,v);
  float back=sm(.5f,1.f,-palm*cosf(q));
  float tendon=.116f*back*sinf(PI*v)*billow(sinf(q)*11.89f);
  V p={r*sin(q)*edge*root,edge*(cosf(q)*(1.38f+.29f*sinf(PI*v)+tendon)-.41f*palm*sq(sinf(q))),9.55f*v-.94f};
  return a(p);
 },true);
 for(int i=0;i<4;i++){
  float p=(i-1.5f)*1.87f,l=7.64f-.69f*sq(i-1.21f);
  auto spine=[&](float t){
   float close=(.13f+curl+.079f*i+.086f*sinf(i*1.8f));
   return a(bez({p,-palm*.21f,6.84f},{p*1.11f,.11f*palm,8.3f+l*.4f},
    {p*1.23f,palm*close*1.42f,l+7.18f},{p*(1.26f-.17f*curl),palm*close*4.2f,7.38f+l-close*2.f},t));
  };
  digit(spine,[&](float){return -a.u*palm;},size*(1.04f-.029f*i),hand);
 }
 auto thumb=[&](float t){return a(bez({2.41f*k,.18f*palm,2.34f},{4.76f*k,1.74f*palm,3.71f},{5.47f*k,2.08f*palm,6.27f},{(5.79f-1.7f*curl)*k,3.45f*palm,8.29f},t));};
 digit(thumb,[&](float){return a.r*k;},1.4f*size,hand);
 ball(a.at({k*2.17f,.33f*palm,3.52f},.35f*k),{1.79f,1.51f,3.47f},hand);
 anchorSurface(start,a);
}
void claspCup(Axis a,float sign,Material skin,float fill=.66){
 using namespace weave;
 cup(a,fill);
 Axis b={a.p,a.r*sign,a.u,a.f};
 bool macro=sign<0;
 size_t start=vert.size();
 // The palm is pinched at the wrist and connected to each metacarpal.
 patch(52,29,skin,[&](float u,float v){
  float q=u*TAU;
  Knot p=profile(v,{{-10.58,2.3,2.27,1.65},{-9.3,2.47,2.63,1.57},{-8.2,2.91,2.92,1.46},{-7.4,3.08,3.13,1.43},{-6.61,2.88,3.02,1.4},{-5.97,2.46,2.78,1.83},{-5.6,1.95,2,2.54},{-5.52,.01,.01,2.57}});
  float h=p.w*sinf(q);
  float tendon=(.08f*gauss((h-1.84f)*2)+.095f*gauss((h-0.46f)*2)+.076f*gauss((h+1.02f)*2))*sm(.05,.6,v);
  return b({p.y,3.29f+h,p.z+(p.h+tendon)*cosf(q)});
 },true);
 float holdT=macro?.11f*sm(.21,.84,abs(a.f.y))+.044f*pulse(61.23f,.29f):.045f;
 for(int i=0;i<4;i++){
  float high=5.53f-1.53f*i+.089f*sinf(i*1.81f);
  float yend[]={5.01,3.47,2.07,.72};
  float R[]={6.34,5.87,4.94,3.68};
  float T0[]={.471,.508,.56,.63},T1[]={1.49,1.68,1.47,1.07};
  float rad[]={.972,.925,.858,.696};
  auto pos=[&](float t){
   float q=mix(T0[i],T1[i]+holdT,t);
   float startR=7.57f-.16f*i;
   float r=mix(startR,R[i],sm(-.05,.82f-.057f*i,t))+.13f*sinf(t*2*PI+.36f);
   return V{-r*cosf(q),mix(high,yend[i],t)-.17f*sinf(PI*t)+holdT*.32f,r*sinf(q)+.12f};
  };
  auto spine=[&](float t){return b(pos(t));};
  digit(spine,[&](float t){auto p=pos(t);return b.dir({p.x,.57f-.33f*i,p.z});},rad[i],skin,macro);
 }
 auto thumb=[&](float t){return b(bez({-7.88f,4.22f,-.21f},{-7.41f,6.54f,-2.36f},{-4.68f,5.99f,-5.57f},{-2.24f,5.17f,-5.92f},t));};
 digit(thumb,[&](float t){return b.dir({-.24f,1,-.68f});},1.21f,skin,macro);
 anchorSurface(start,b);
}
namespace weave {
// The lapels sit on the same elliptic envelope as the padded coat; the upper
// edge turns down into the sash rather than hovering in front of the chest.
V jacket(float angle,float y,int id){
 float q=angle;
 float waist=gauss((y-33)*.18f);
 float shoulder=sm(41,54,y),neck=sm(51.6f,65,y);
 float spread=1.f+.013f*gauss((y-56)*.37f)-.047f*waist;
 float pleat=1.1f*crease((y-38-.55f*sinf(1.8f*q)-7.f*sinf(q))*.83f)+
  .86f*crease((y-41.5f-3*sinf(1.48f*q)+2*sinf(3*q))*.7f)+.74f*crease((y-49.1f+7*sinf(q))*.57f);
 float fold=(.88f*billow(7*q+.14f*y)+.49f*billow(11*q-.08f*y+1.5f*cosf(q*3))+.24f*sinf(19*q+.142f*y)+.12f*sinf(31*q-y*.15f));
 float add=(fold+.77f*pleat)*(1-.68f*waist)*(1-.57f*neck);
 float w=(19.87f+4.94f*shoulder-17.89f*neck)*spread+add;
 float h=(14.22f+.42f*shoulder-7.51f*neck)*spread+add;
 // The page has a narrow rib cage and a higher shoulder slope. Use
 // the same pattern under the lapels, sash and stand collar.
 float cut=(id==2?.229f:id==0?.097f:.059f)*(1-neck);
 return {w*(1-cut)*sinf(q),y,h*(1-.61f*cut)*cosf(q)+1.12f*neck};
}
void collar(Axis b,Material cloth,float sign,int id){
 bool over=sign>0;
 auto drape=[&](float v,float p,float extra=0.f){
  // p increases away from the neckline toward the seam on the upper arm.
  float y=64.31f-33.6f*v+.31f*sinf(v*TAU)-p*.9f;
  float angle=-1.47f*v+.39f+.82f*exp(-11.7f*v)-.24f*sm(.31f,.98f,v);
  float w=(.39f+.35f*gauss(v*5)-.11f*v);
  float q=sign*(angle+p*w);
  float layer=.66f+.29f*sin(PI*v)+(over?.91f:0.f)+.71f*gauss((v-.08f)*9);
  if(!over)layer-=2.97f*sm(.318f,.511f,v);
  float thick=layer*sm(.942f,.809f,v)-.7f*sm(.85f,.99f,v);
  float step=.36f*sm(.21f,.25f,p);
  float round=sm(.93f,.42f,p)*.19f+.093f*billow(4*PI*p+.32f*sinf(v*16.f));
  V raw=jacket(q,y,id);
  float lip=thick+.2f+step+round+.21f*gauss((p-.34f)*17.f)+extra-1.75f*sm(.69f,1,p);
  V pt=raw+V{sinf(q),.12f,cosf(q)}*lip;
  return b(pt);
 };
 Material under=id==0?Material{0xcfbd9f,SILK}:id==1?Material{0xbda887,SILK}:Material{0xb6ada0,SILK};
 patch(60,12,under,[&](float v,float p){return drape(v,p*.34f-.076f,.08f);});
 wash(60,12,[&](float v,float p){return .72f+.28f*sinf(PI*p);});
 patch(60,22,cloth.dim(.76f),[&](float v,float p){return drape(v,.21f+p*.79f,.09);});
 patch(60,15,cloth.dim(.34f),[&](float v,float p){return drape(v,-.076f-.043f*sinf(PI*p),.08f-2.71f*p);});
 Material silkThread{id==0?0xbda776:id==1?0xbf905b:0x687286,SILK};
 auto trim=[&](float p,float r,Material color){
  sweep([&](float u){return drape(.012f+.688f*u,p,.208f);},[&](float u){return r*sm(.0f,.048f,u)*sm(1,.89f,u);},color,58,6);
 };
 trim(.297f,.127f,silkThread);
 trim(.554f,.101f,silkThread.dim(.86f));
 trim(.633f,.064f,silkThread.dim(.71f));
 for(int j=0;j<13;j++){
  float v0=.046f*j+.052f;
  for(float s:{-1.f,1.f})sweep([&](float u){
   return drape(v0+u*.045f,.431f+s*.089f*sin(PI*u),.216f);
  },[&](float u){return .049f+.017f*sin(PI*u);},silkThread.dim(.83f),10,4);
 }
 if(over&&id!=2){
  V at=drape(.26f,.73f,.611f);
  Axis pin={at,b.r,b.u,b.f};
  Material frame{0xc09b5c,GOLD},stone{id?0xa9673c:0x87af9c,GLAZE};
  ball(pin,{1.13f,1.49f,.49f},frame,20);
  ball(pin.at({0,0,.298f}),{.866f,1.18f,.449f},stone,20);
  ball(pin.at({0,-1.59f,0}),{.18f,.37f,.28f},frame,12);
 }
 for(float p:{-.041f,.21f,.257f,.484f}){
  sweep([&](float v){return drape(v,p,.079f);},[&](float){return p==.21f?.144f:.075f;},
   p<0?under.dim(1.03f):p==.21f?cloth.dim(.53f):cloth.dim(.93f),60,6);
 }
}
void mantle(Axis b,int id){
 // Compact underfur and angled individual guard hairs along the grain. The
 // two ends are sewn into the lapels. Hair density does not flicker with pose.
 U save=seed;seed=43+id*113;
 auto curve=[&](float v,float theta){
  float taper=sm(.0f,.085f,min(v,1-v));
  float q=.26f+(TAU-.52f)*v;
  float s=sinf(q),c=cosf(q);
  float run=sm(.35,.953,c);
  float r=5.32f*(.94f+.21f*gauss((c-.61f)*2.f)-.92f*(1-taper));
  float f=r+.27f*sinf(9*q+3*theta)+.22f*billow(6*theta-5*q)+.19f*cosf(17*q-theta)+.12f*sinf(22*theta+29*q);
  return V{(12.83f+f*cosf(theta))*s,62.43f-2.18f*c-11.17f*run+1.13f*sinf(q*3.f)+f*sinf(theta), (10.8f+f*cosf(theta))*c+5.21f*run};
 };
 Material fur=id==0?Material{0x817268,HAIR}:Material{0x63483c,HAIR};
 patch(38,92,fur,[&](float u,float v){return b(curve(v,u*TAU));},true);
 wash(38,92,[&](float u,float v){return .58f+.29f*sinf(TAU*u)+.17f*rnd()+.14f*sinf(76*v+13*u);});
 int count=(id==0&&(T>=52.25&&T<53.79||T>=55.08&&T<57.083)||id==1&&T>=53.79&&T<55.08)?5130:1640;
 for(int j=0;j<count;j++){
  float v=.012f+.976f*rnd(),theta=4.27f*rnd()-1.45f;
  if(v>.41&&v<.59)continue;
  float q=.26f+(TAU-.52f)*v;
  V e={sinf(q),0,cosf(q)};
  float dir=v<.5f?-1.f:1.f;
  V follow=dir*V{cosf(q),0,-sinf(q)};
  V n=cosf(theta)*e+sinf(theta)*Y;
  V root=curve(v,theta);
  float len=(1.27f+.84f*rnd())*(.37f+.63f*sm(0,.078f,min(v,1-v)));
  float fibre=.022f+.033f*rnd();
  V pull=(.08f+.67f*rnd())*follow+(.24f+.35f*rnd())*e+V{.55f*rnd()-.29f,-.55f-.72f*rnd(),.46f*rnd()-.22f};
  V start=root-.42f*n,end=root+len*(pull+.64f*n);
  V left=root+len*(.46f*n+.31f*pull+Y*.14f);
  float tone=(.51f+.86f*rnd())*(.84f+.19f*sinf(theta)+.1f*sinf(76*v+2.3f*theta));
  arc(b(start),b(left),b(mix(left,end,.68f)+Y*(len*.12f)),b(end),fibre,fur.dim(tone),.047f,4,3);
 }
 seed=save;
}
void lowerCoat(Axis b,Material cloth,int id){
 // One heavy outer skirt spans both knees. Its hem settles on the mat
 // independently of torso movement. Fine pleats broaden as they reach the lap.
 auto skirt=[&](float u,float t,float lift=0.f){
  float q=u*TAU,s=sinf(q),c=cosf(q);
  Knot f=profile(t,{{33.5,19.5,14.4,0},{29,22.1,19.2,2},{23.4,29.1,24.4,7},{20.11,33.81,27.9,8.44},{14.2,36.13,30.17,9.2},{5.12,36.25,31.17,9.3},{1.16,39.4,33.13,9.16},{.22,39.8,32.7,9.2}});

  float fold=1.21f*billow(8*q+2*t+1.14f*sinf(3*q+4*t))+.85f*billow(12*q-3*t)+.31f*sin(24*q+6*t)+1.05f*crease((t-.66f-.13f*c-.06f*sinf(6*q))*24);
  float relief=sm(.0,.51,t)*(fold+lift);
  float y=f.y+sm(.11,.4,t)*sm(.841,.5,t)*(2.72f*sq(s)-3.18f*sq(c)+.82f*fold);
  float width=id==2?.755f:id==0?.904f:.944f;
  float depth=id==2?.879f:1.f;
  V p=b({(f.w+relief)*s*width,y,((f.h+relief)*c+f.z)*depth});
  float seat=b.p.y; // the fabric stays on the mat during the bow
  float liftY=b.f.y*(c*f.h+f.z)*depth;
  p.y=settle(p.y-liftY*sm(.04,.69,t),seat);
  return p;
 };
 patch(110,51,cloth,[&](float u,float v){return skirt(u,v);},true);
 wash(110,51,[&](float u,float v){return .82f+.16f*sin(PI*v)-.18f*gauss((v-.93f)*23);});
 patch(110,8,cloth.dim(.63f),[&](float u,float v){return skirt(u,.856f+v*.11f,.17f);},true);
}
void towel(V wrist,float check){
 // A twice-folded linen pad wraps over the carrying handle. Both visible hems
 // drop under their own weight. The fingers close over it as the steam rises.
 Axis b=world.at(wrist+V{-5.42f,.4f,-.06f},-.02f,.05f,-.18f);
 Material cotton={0x9d866b,SILK};
 auto pad=[&](float u,float v,float lift=0.f){
  float x=8.62f*(u-.5f);
  float r=2.01f+(1-check)*.48f+.16f*billow(13*u+1.6f*v)+.15f*cosf(21*u-2*v)+lift;
  float q=PI*(sat(v*1.8f-.4f)-.5f);
  float y=r*cosf(q)-21.f*sq(max(0.f,abs(v-.5f)-.236f))*3.02f;
  float z=r*sinf(q)+.31f*sinf(2*PI*u+v*1.8f)+.38f*(2*v-1);
  return b({x+.34f*cosf(v*11+u),y-.31f*sq(x-.7f)*.13f+.23f*sinf(14*u),z});
 };
 patch(46,36,cotton,pad);
 for(float k:{.015f,.958f})patch(46,5,cotton.dim(.69),[&](float u,float v){return pad(u,k+.026f*v,.073f);});
 for(float u:{.0f,.969f})patch(4,36,cotton.dim(.78f),[&](float q,float v){return pad(u+.031f*q,v,.061f);});
 // One continuous flattened palm rises from the wrist to the index
 // knuckle, following the changing thickness of the linen.
 Material skin{0xd39572,SKIN};
 float ease=1.f-check;
 patch(36,32,skin,[&](float u,float v){
  Knot p=profile(v,{{.39,.43,.42,-.2},{0,1.03,1.02,.07},
   {-.72,1.34,1.07,.77},{-1.58,1.79,1.02,1.67},
   {-2.61,1.98,.95,2.16},{-3.86,2.04,.87,2.54},
   {-4.87,1.86,.79,2.64},{-5.36,1.31,.59,2.67},{-5.61,.02,.02,2.64}});
  float q=-u*TAU,s=sinf(q),c=cosf(q),fan=sm(.11f,.51f,v);
  float z=s*p.w-.37f*fan;
  float ridge=.057f*fan*sm(0,1,p.w)*sm(.1f,.94f,c)*cosf((p.y-.26f*z+.02f)*6.12f);
  float y=p.z+c*p.h+ridge+fan*(.42f*ease-.17f*s*s*sm(0,1,p.w));
  return wrist+V{p.y,y,z};
 },true);
 wash(36,32,[](float u,float v){
  return .94f+.06f*sm(.08f,.43f,v)-.16f*sm(.1f,-.89f,cosf(TAU*u));
 });
 // The thumb opposes the index finger on the far side of the pad.
 auto thumb=[&](float t){
  return bez(wrist+V{-.58f,.74f,-.62f},wrist+V{-1.52f,1.28f,-1.91f},
    wrist+V{-2.96f,1.21f,-3.49f-.49f*ease},pad(.644f,.175f)-Z*.34f,t);
 };
 digit(thumb,[](float t){return V{-.172f,.68f-.53f*t,-1};},.65f,skin);
 for(int i=0;i<4;i++){
  const float starts[]={-4.83f,-3.81f,-2.79f,-1.86f};
  const float heights[]={2.59f,2.52f,2.15f,1.83f};
  const float radii[]={.6f,.614f,.565f,.498f};
  const float reach[]={.845f,.86f,.801f,.732f};
  float x=starts[i],y=heights[i]+.42f*ease,r=radii[i];
  float squeeze=pulse(51.174f+.057f*i,.162f);
  // Each fingertip follows its own fold as the grip relaxes.
  V tip=pad(.502f+.121f*i,reach[i]-.009f*squeeze)+Z*(.61f*r-.043f*squeeze);
  V root=wrist+V{x,y,.85f};
  V mid=wrist+V{x-.33f,y+.21f,2.25f+.061f*i+.39f*ease};
  V end=tip+V{.18f,1.31f-.123f*i,.37f+.07f*squeeze};
  auto p=[&](float t){
   return bez(root,mid,end,tip,t)+Z*(.081f*gauss((t-.42f)/.15f));
  };
  digit(p,[&](float t){return V{.052f*(i-1.5f),.93f-1.18f*t,1.51f*t};},r,skin);
 }
}
}
// Connect a fixed collar to the moving base of the skull. Cross-sections
// twist between the two frames, keeping the nape full during a head turn.
void neckline(Axis b,Axis head,int id,float swallow){
 const float turn=dot(b.r,head.f);
 const V base=b({0,63,1.38f}),occiput=head({0,-3.84f,-.45f});
 constexpr int nu=80,nv=27;
 patch(nu,nv,{id?0xc58d75:0xd8a388,SKIN},[&](float u,float v){
  float q=TAU*u,s=sinf(q),c=cosf(q),twist=sm(.12f,.9f,v);
  V center=mix(base,occiput,v);
  V radial=un(mix(b.dir({s,0,c}),head.dir({s,0,c}),twist));
  // Sternocleidomastoid bands from the sternum to just behind each ear.
  // The band opposite the turn becomes more prominent.
  float angle=abs(q>PI?q-TAU:q);
  float track=angle-(.424f+1.387f*v);
  float band=gauss(track/.187f)-.32f*gauss((track+.268f)/.156f);
  float relief=(.286f-.252f*s*turn)*band;
  // Larynx slides up on a swallow. The submental plane curves forwards
  // where the throat meets the underside of the animated chin.
  relief+=.368f*g(angle/.276f,(v-.423f-.104f*swallow)/.132f);
  relief-=.087f*g(angle/.491f,(v-.318f-.086f*swallow)/.078f);
  float throat=sm(.23f,.718f,v)*sm(1,.81f,v);
  float r=5.54f-.631f*sin(PI*v)+.109f*id+.26f*sq(s)*sm(.51f,.92f,v)
         +.65f*sm(.31f,0,v)+.84f*throat*sm(.27f,1,c);
  // Tuck the upper ring under the skull even on the turn to the cup.
  r-=.86f*sm(.66f,1.f,v);
  return center+radial*(r+relief*sm(.01f,.245f,v));
 },true);
 weave::wash(nu,nv,[](float u,float v){
  float side=sq(sinf(TAU*u));
  float collar=.68f+.32f*sm(.174f,.394f,v);
  float jaw=1-(.36f-.105f*side)*sm(.389f,.716f,v);
  return collar*jaw;
 });
}
void robe(Axis b,Material cloth,int id,Axis head=world,float swallow=0){
 using namespace weave;
 size_t start=vert.size();
 lowerCoat(b,cloth,id);
 patch(80,52,cloth,[&](float u,float v){return b(jacket(TAU*u,29+36*v,id));},true);
 wash(80,52,[](float u,float v){return 1.f-.42f*sm(.52f,.95f,v)-.19f*sm(.18,.0,v);});
 if(id==2){
  Material neck={0xdd9d7b,SKIN};
  lathe(b,{{55,10,9,.3},{58,8.21,7.79,.81},{61,6.38,6.22,1.36},{65,5.52,5.26,1.58},{69,5.34,5.35,1.91},{74,5.71,5.59,2.24f}},neck.dim(.922f),46,6,.1f);
  wash(46,30,[](float u,float v){return 1-.301f*sm(.433f,.942f,v);});
 }else{
#ifdef PAVILION_DETAIL
  // Keep the throat's corrections off the much larger coat and fur mesh.
  joint(b,.029f);
#endif
  neckline(b,head,id,swallow);
#ifdef PAVILION_DETAIL
  joint(b);
#endif
 }
 // Layered stand collar conceals the shoulder to neck join.
 lathe(b,{{57,12.94,11.61,.61},{60,10.76,9.54,.93},{63.41,8.72,8.39,1.14},{65,7.3,7.41,.89},{65.54,6.42,6.33,1.13},{65.33,5.96,5.73,1.31},{63.71,5.28,5.19,1.33}},cloth.dim(.74),66,4,.19);
 collar(b,cloth,-1,id);collar(b,cloth,1,id);
 patch(74,18,cloth.dim(.48f),[&](float u,float v){
  float q=TAU*u;
  float y=31.18f+5.13f*v+.51f*cosf(q*2-.94f)+.32f*sinf(q*3+v);
  return b(jacket(q,y,id)+V{sinf(q),0,cosf(q)}*(1.43f+.29f*billow(13*v+sin(q*3))));},true);
 if(id!=2)mantle(b,id);
 anchorSurface(start,b);
}
#include "performance.hpp"
void guest(int id){
 const bool right=id==1;
 const float s=right?-1:1;
 const auto take=playGuest(id);
 Axis body=take.body,head=take.head;
 float move=take.offer,breath=take.breath,turn=take.turn;
 // Keep the weave centred on the pelvis while the chest rotates.
 size_t hem=vert.size();
 float swallow=pulse(right?54.331f:52.875f,.142f)+.29f*take.e.jaw+.066f*breath;
 robe(body,right?russet:jade,id,head,swallow);
 Axis hips=world.at(body.p,s*1.11f);
 for(size_t i=hem;i<vert.size();++i){
  auto& v=vert[i];
  float a=sm(35,12,v.p.y);
  if(a>0){
   V d=v.p-body.p;
   v.p=mix(v.p,hips({dot(d,body.r),dot(d,body.u),dot(d,body.f)}),a);
   v.p.y=weave::settle(v.p.y,body.p.y);
   v.n=un(mix(v.n,hips.dir({dot(v.n,body.r),dot(v.n,body.u),dot(v.n,body.f)}),a));
  }
 }
 size_t start=vert.size();
 Face{head,id,take.e}.draw();
 anchorSurface(start,head);
 for(size_t i=start;i<vert.size();++i){
  auto& v=vert[i];
  // Only the long free tips move after the skull has stopped.
  if(!right && v.local.w==HAIR && v.local.z>3.9f && abs(v.local.x)>5.66f)
   v.p+=take.lag*(.39f*sm(.25f,-4.85f,v.local.y));
 }
 // Follow the plane of the eyes through the lean.
 if((!right&&((T>=52.25&&T<53.79)||(T>=55.08&&T<57.083)||(T>=65.08&&T<67.25)))||
    (right&&((T>=53.79&&T<55.08)||(T>=63.25&&T<65.08)))){
   V sharp=head({-s*1.26f,0,8.29f});
   lens.param.z=dot(sharp-lens.eye,lens.f);
 }
 float breadth=right?17.96f:17.11f;
 V shoulder=body({-s*breadth,51.9,1.6}),other=body({s*breadth,51.6f,1.3f});
 Material cloth=right?russet:jade;
 V elbow=body({-s*(breadth+4.68f),22.2,12});
 V far=body({s*15,23.2,26});
 if(!right){
  // Abort a sip. The full cup stays level for ten frames; the elbow folds
  // in as he looks to his companion. Only then does the hand start to drop.
  float lift=key({{46,4},{48,1},{50.3,4},{51.73,22},{52.38,35.8},{52.746,35.36},
                  {53.10,32.24},{53.81,19},{54.98,14},{56.93,6},{60,11},{63.18,4},{65,1}});
  float stop=hold(51.04,52.4,52.72,53.69),aside=hold(53.17,53.86,54.3,55.36);
  V at={-53.f-4*turn+2.11f*stop+3*move-2.3f*aside,24+lift+.13f*breath,25+5.76f*turn-5.6f*stop+.61f*aside};
  Axis cupPlace=world.at(at,.033f+.114f*turn,.034f*stop-.018f*move,.016f*breath+.034f*pulse(52.44,.157));
  V wrist=cupPlace({-9.2f,2.87,1.22});
  sleeve(shoulder,elbow+V{0,.53f*lift,-2.8f*stop},wrist,cloth);
  claspCup(cupPlace,1,hand);
  float pull=stepAt(57.682,58.29);
  far+=V{4.6f,13.3f,11.f}*take.cuff;
  V grant=mix(far,V{-27,44+2.7f*pull,48-7*pull},move);
  sleeve(other,body({22,22+14*move,8+6*move}),grant,cloth);
  offerHand(grant,{.36,-.17f+.48f*move,.95f},1);
 }else{
  float tug=stepAt(56.87,57.67);
  float reach=hold(55.94,56.8,57.73,58.9);
  V corner={71.1f+10.71f*tug,5.62f+5.35f*sinf(PI*tug)+tug*2,58.1f-15.3f*tug};
  float palm=pulse(54.77,.287);
  V wrist=mix(body({20,19.3f+13*palm,30+6*palm}),corner,reach);
  sleeve(shoulder,elbow+V{0,-7*reach,18*reach},wrist,cloth);
  offerHand(wrist,{-.171f,-.22f,1},-1);
  sleeve(other,body({-23.8f,22,16}),far,cloth);
  offerHand(far,{-.49,-.13,.92},1);
 }
}
void boy(){
 float check=hold(50.04,51.34,52.16,52.84);
 float lookUp=stepAt(53.42,54.68);
 float delight=hold(54.2,55.91,57.42,59.4);
 float settle=stepAt(58.56,60.);
 float k=sin(T*3.3f)*.02f;
 // Shorter seated trunk, a proportionally larger cranium and a narrow
 // shoulder girdle. Lean in from the hips to reach the kettle.
 Axis body=world.at({-3,1.35,-40.8f},.099f,.18f+check*.112f-lookUp*.139f+.119f*settle+k).scaled(.664f);
 robe(body,indigo,2);
 V hc=body({0,76.31f+delight*.56f+1.86f*check,2});
 Axis head=world.at(hc,.11f+.05f*lookUp-.61f*pulse(53.49,.28),.33f+.18f*check-.401f*lookUp+.246f*settle+k,.085f-.224f*lookUp).scaled(.86);
 Acting e;e.brow=pulse(54.21,.47);e.smile=.68f*delight;e.blink=lids({48.91,51.98,53.78,56.7,61.05,65.88});e.gaze=.11f-.6f*pulse(53.39,.27f)-.41f*pulse(57.328,.493);e.up=-.38f+.67f*lookUp-.5f*settle;
 e.cheek=.73f*e.smile; e.skew=-.32f; e.arch=.27f*check;
 size_t start=vert.size();
 Face{head,2,e}.draw();
 anchorSurface(start,head);
 // The towel stays on the handle. Solve the bent arm in the plane
 // from the shoulder to the grip, with an outward and downward pole.
 V w=mix(V{16.8f,20.7f,-16.1f},V{8.46f,45.31f,-.771f},check);
 V shoulder=body({14.67f,49.35f,1.29f});
 V reach=w-shoulder;
 float distance=sqrtf(dot(reach,reach));
 V dir=reach/distance;
 V pole={.74f+1.76f*sm(.24f,.76f,check),-1.f,-.19f};
 V bend=un(pole-dir*dot(dir,pole));
 float along=(sq(distance)+sq(19.84f)-sq(18.63f))/(2*distance);
 V elbow=shoulder+dir*along+bend*sqrtf(max(0.f,sq(19.84f)-sq(along)));
 sleeve(shoulder,elbow,w,indigo,.54f,true);
 weave::towel(w,check);
 V v=body({-20.1f,25.6f,27.6f});
 sleeve(body({-14.67f,49.14f,1.21f}),body({-22.5f,24.4f,7.3f}),v,indigo,.535f);
 offerHand(v,{-.37f,-.52f,.89f},1,.55f);
}
// Reverse angle. A returned bow and the cuff that identifies the traveller.
void traveller(){
 float bend=.185f*hold(63.25,63.86,64.23,65.04)+.234f*hold(65.6,66.15,66.51,67.43);
 float rise=stepAt(66.44,67.58);
 Axis b=world.at({-5,15*rise,112},PI+.093f+.216f*stepAt(63.46,64.67)-.48f*stepAt(65.13,65.71),.06f+bend);
 lathe(b,{{1,35,28},{14,33,24},{41,28,21},{52,27,20},{63,21,15},{64,5,6}},indigo.dim(.6),66,6,1.44);
 ball(b.at({0,73,2}),{10.38,12.8,10.65},{0x1a1c21,HAIR},34);
 lathe(b.at({0,73,2}),{{-.44,11.48,12.79},{1,12.3,12.33},{14,9.89,10.24},{15,8.65,9.42},{15.9,.13,.16}},indigo.dim(.55),52,3,.08);
 for(int i=0;i<3;i++)loop(b.at({0,74.76f+i*.54f,2}),12.44,12.55,.213f,{0x11121a,SILK},48);
 for(int j=0;j<45;j++){
  float q=j*TAU/45;
  V c=b({19.67f*cosf(q),61,15.81f*sinf(q)});
  orb(c,{5.5f,6.f,5.1f},mouse.dim(.53f+.21f*rnd()),12);
  for(int k=0;k<10;k++){
   V f=b.dir({6*cosf(q),1,6*sinf(q)})+V{rnd()*4-2,rnd()*2,rnd()*4-2};
   arc(c,c+Y*(6+rnd()*2),c+f+Y*(7+rnd()*2),c+f-Y*(rnd()*3),.31f,mouse.dim(.32f+.47f*rnd()),.04f,6,4);
  }
 }
}
void arrival(){
 float meet=stepAt(57.035,57.633),pull=stepAt(57.682,58.29);
 V wrist={-21-1.6f*meet,31+18.1f*meet+2.7f*pull,123-55*meet-7*pull};
 sleeve({-67,20,161},{-42,21,103},wrist,indigo.dim(.63),.99f);
 offerHand(wrist,{-.29,-.041,-1},-1,.97);
}
