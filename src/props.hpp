// Cold celadon, dark gilt bronze and lamp paper. Units are centimetres.
Material pine={0x462a20,WOOD},oak={0x6c4230,WOOD},charred={0x351f1a,WOOD},tin={0x645444,BRONZE},brass={0x917345,GOLD},gilt={0xb18c52,GOLD},celadon={0x86a69b,GLAZE},cream={0xe6cfaa,GLAZE},snow={0xe3ecf2,SNOW};
static Material firedEarth{0x785942,MATTE},ironOxide{0x29251f,BRONZE},aged{0x464337,BRONZE},bareBrass{0x866239,BRONZE};
static Material wineLight{0xcd8a34,15};

static void anchorSurface(size_t first,Axis a){
 for(size_t k=first;k<vert.size();k++){
  auto &v=vert[k];V p=v.p-a.p;v.local=F{dot(p,a.r),dot(p,a.u),dot(p,a.f),v.local.w};
 }
}
// Cubic bowl profile, slightly inverted at the rim. The fingers use this same surface.
float bowlRadius(float y){
 float knots[][3]={{0,2.34,.33},{.2,2.38,-.11},{.68,2.34,.06},{1,2.45,1.37},{2.22,3.96,.99},{4.61,5.41,.29},{5.64,5.61,.11},{5.85,5.591,-.21},{5.95,5.49,-1.75}};
 int i=0;while(i<7&&y>knots[i+1][0])i++;
 auto p=knots[i],q=knots[i+1];
 float dy=q[0]-p[0],u=sat((y-p[0])/dy);
 return mix(p[1],q[1],u*u*(3-2*u))+dy*u*(1-u)*(p[2]*(1-u)-q[2]*u);
}
static float bowlInside(float y){
 float r=5.315f-.021f*sq(y-5.7f)-.082f*sq(max(5.5f-y,0.f))-.0122f*powf(max(5.85f-y,0.f),3);
 return r;
}
void cup(Axis a,float level=.72){
 const bool macro=T>=58.33f&&T<63.25f&&a.p.z>56.f;
 int n=macro?236:101,ny=macro?62:22;
 size_t first=vert.size();
 // Exposed foot, slip pooled in the recess, thrown concentric lips.
 lathe(a,{{.32,.01,.01},{.25,1.61,1.61},{.08,2.08,2.08},{.01,2.26,2.26},{.035,2.34,2.34},{.21,2.349,2.349}},firedEarth,n/2,2);
 size_t outer=vert.size();
 patch(n,ny,celadon,[&](float u,float v){
  float y=.148f+v*5.697f,ang=u*TAU;
  float petal=powf(abs(sinf(ang*9+.16f*sin(y*1.5f))),4);
  float flutes=.09f*sm(1.16,1.73,y)*sm(4.35,3.24,y-.51f*petal)*petal;
  float r=bowlRadius(y)+flutes+.005f*sinf(y*23.f)+.008f*sinf(ang*3.0f+y);
  return a({r*sinf(ang),y,r*cosf(ang)});
 },true);
 for(int j=0;j<=ny;j++)for(int i=0;i<=n;i++){
  float u=float(i)/n,y=.148f+j*5.697f/ny,ang=u*TAU;
  float vein=powf(abs(sinf(ang*9+.16f*sin(y*1.5f))),5);
  auto& q=vert[outer+j*(n+1)+i];
  q.color=mix(rgb(0x589287),rgb(0xc4d7c3),sm(.3,5.9,y)*.87f+.16f*vein);
  // Slip feathered through narrow lotus petals.
  float x=ang*9+.16f*sinf(y*1.5f);
  float stem=gauss((abs(cosf(x))-.84f*sm(1.12,2.3,y)*sm(4.61,3.14,y))*5.2f);
  q.color=q.color*(1.f-.34f*stem*sm(1.37,2.21,y)*sm(4.72,4.41,y));
  q.color=q.color*(1-.168f*gauss((y-1.21f)*6.7f)-.16f*gauss((y-4.42f-.42f*vein)*8.51f)+.037f*sin(5*ang+y));
 }
 Material edge{0xc7c9ac,GLAZE};
 lathe(a,{{5.78,5.593,5.593},{5.918,5.561,5.561},{5.955,5.48,5.48},{5.922,5.37,5.37},{5.82,5.314,5.314}},edge,n,2);
 loop(a.at(Y*5.298f),5.529,5.529,.048,{0x5d8472,GLAZE},n);

 loop(a.at(Y*.28f),2.365,2.365,.049,{0xaab099,GLAZE},n/2);
 size_t inner=vert.size();
 patch(n,macro?26:11,edge,[&](float u,float v){
  float y=5.843f-4.5f*v,r=bowlInside(y);
  return a({r*sinf(TAU*u),y,r*cosf(TAU*u)});
 },true);
 for(size_t k=inner;k<vert.size();k++){
  float h=dot(vert[k].p-a.p,a.u);
  vert[k].color=mix(rgb(0x718b7e),rgb(0xd7d6bb),sm(1.23,5.89,h));
 }
 float fr=bowlInside(1.34);
 lathe(a,{{1.39,fr+.06f,fr+.06f},{1.193,fr-.31f,fr-.31f},{1.13,.018,.018}},{0x829989,GLAZE},n/2,3);
 anchorSurface(first,a);
 if(level<=.002f)return;
 // Free surface stays level under tilt. Contact line follows the wall; a curved
 // meniscus and a short train of ripples appear under the incoming stream.
 float h=1.168f+level*4.186f,r=bowlInside(h),dy=max(0.f,5.764f-h);
 float lean=min(.99f,dy/max(.005f,(abs(a.r.y)+abs(a.f.y))*r));
 float pour=macro?sm(58.62,58.81,T)*sm(59.39,59.08,T):0;
 float waves=macro?.015f*(gauss((T-59.97f)*7)+gauss((T-61.34f)*7)+gauss((T-62.72f)*7)):0;
 size_t liquid=vert.size();
 int nx=macro?112:44,ny2=macro?47:12;
 auto surface=[&](float u,float v){
  V d={sinf(TAU*u),0,cosf(TAU*u)};
  float tilt=(a.r.y*d.x+a.f.y*d.z)*lean/a.u.y;
  float edge=r;
  for(int j=0;j<3;j++)edge=bowlInside(max(1.12f,h-tilt*edge));
  float x=v*(edge+.027f);
  float dist=len(d*x-V{.42f,0,.209f});
  float ripple=pour*(.109f*sinf(dist*6.7f-T*43)*expf(-.79f*dist)-.17f*gauss(dist*2.4f))+.098f*powf(v,29.f);
  ripple+=waves*(.68f*sinf(dist*3.41f-T*21)+.46f*sinf(13*d.x*v-T*19.61f));
  ripple+=.041f*sinf(3.7f*d.x*v+1.11f*d.z*v+T*4.81f)*v;
  ripple+=.009f*sinf(3.35f*d.z*x+T*6.29f)*sinf(3*d.x*x-T*4.26f);
  return a(d*x+Y*max(1.196f,h-x*tilt+ripple));
 };
 patch(nx,ny2,wineLight,surface,true);
 for(int j=0;j<=ny2;j++) for(int i=0;i<=nx;i++){
  float radial=float(j)/ny2,q=TAU*i/nx;
  float transmission=sm(.38f,1.02f,radial);
  float d=.52f+.39f*sinf(q+1.3f)+.08f*sinf(7*q+1.39f*T);
  auto &pt=vert[liquid+j*(nx+1)+i];
  pt.color=mix(rgb(0x8e5728),rgb(0xf5d58f),transmission*d);
  pt.color=pt.color*(1-.33f*gauss((radial-.963f)*41.f));
 }
 // Tiny bubbles collect by capillary action on the inside wall.
 if(macro && level>.52f){
  for(int j=0;j<27;j++){
   float u=.348f+.047f*sinf(5.854f*j)+.271f*(j%3)+.015f*sin(.48f*T);
   float v=.928f+.034f*sinf(3.48f*j);
   float tr=.044f+.051f*sq(sinf(2.23f*j));
   orb(surface(u,v),V{tr,tr*.61f,tr},wineLight,8);
  }
 }
}
static float lanternRadius(float t){
 float y=abs(t);
 return 8.49f-.43f*y*y-2.97f*powf(y,5.1f);
}
void lantern(Axis a){
 float phase=a.p.x<0?.36f:1.32f;
 bool close=T>=67.25f&&a.p.x>0&&a.p.x<100;
 int n=close?156:52;
 // Oil paper fitted to split bamboo, with the ribs just below its surface.
 bar(a(Y*12),a(Y*70),.261,charred);
 size_t start=vert.size();
 int rows=close?99:23;
 patch(n,rows,{0xffba69,LAMP},[&](float u,float v){
  float h=2*v-1,ang=TAU*u;
  float r=lanternRadius(h)-.052f*sq(cosf(ang*6))+.035f*sinf(h*112+ang);
  return a({r*sinf(ang),11.8f*h,r*cosf(ang)});
 },true);
 for(int j=0;j<=rows;j++)for(int i=0;i<=n;i++){
  auto &v=vert[start+j*(n+1)+i];float h=2.f*j/rows-1,ang=TAU*i/n;
  float shade=(.61f+.39f*gauss(h*1.59f))*(1-.15f*powf(abs(cosf(6*ang)),21.f));
  float border=gauss((abs(h)-.797f-.031f*sinf(ang*12))*36)+.46f*gauss((abs(h)-.723f)*30.f);
  shade*=1-.26f*border-.064f*gauss((h+.039f*sinf(ang*3))*93);
  v.color=mix(rgb(0xb94d21),rgb(0xffc878),gauss(1.3f*h))*shade;
 }
 anchorSurface(start,a);
 for(int j=0;j<12;j++){
  Axis b=a.at(O,j*TAU/12);
  sweep([&](float u){float t=2*u-1;return b({0,t*11.81f,lanternRadius(t)-.038f});},[](float){return .098f;},{0x743712,WOOD},close?41:15,5,X);
 }
 for(float d:{-1.f,1.f}){
  auto b=a.at({0,11.49f*d,0},0,d<0?PI:0);
  lathe(b,{{-.23,5.67,5.67},{.14,5.7,5.7},{.32,5.92,5.92},{.61,5.82,5.82},{.82,5.36,5.36},{1.57,5.33,5.33},{1.86,5.56,5.56},{2.14,4.74,4.74},{2.18,.07,.07}},charred,n/2,2);
  loop(b.at(Y*.42f),5.87,5.87,.08,brass,n/2);
  loop(b.at(Y*1.74f),5.5,5.5,.1,brass,n/2);
  for(int j=0;j<21;j++)orb(b(ry({0,1.12,5.32},j*TAU/21)),{.145,.135,.145},brass,7);
 }
 lathe(a,{{-13.5,2.81,2.81},{-14.1,2.53,2.53},{-14.76,1.14,1.14},{-15.4,.41,.41}},brass,27);
 float sway=1.42f*sinf(T*2.13f+phase);
 auto path=[&](float u){return a({sway*u*u,-15.f-8*u,.23f*sinf(2*u)});};
 sweep(path,[](float){return .168f;},{0x873323,SILK},8,6);
 orb(path(.91),{1.01,1.11,1.01},{0x8d5840,GLAZE},16);
 for(float u:{.75f,.81f,1.03f})loop(world.at(path(u)),.64,.64,.128,brass,18);
 for(int i=0;i<(close?81:26);i++){
  float f=TAU*.61803f*i;V v={cosf(f),0,sinf(f)};
  V e=path(1)+V{1.9f*sinf(2.13f*T+phase-.34f),-12.9f+.71f*sinf(5*f),.1};
  arc(path(1)+v*.42f,path(1)+v*.96f-Y*3,e+Y*6+v*1.19f,e+v*(.62f+1.01f*abs(sinf(f*7))),close?.1f:.18f,Material(0x84201b,SILK).dim(.91f+.19f*cosf(2*f)),.41,7,4);
 }
}
// Shaped sheet copper with a fine hammered skin. The base colour follows
// the tempering and soot, and does not change when the camera moves.
static void peen(size_t begin,Axis a,float strength,bool blacken){
 const size_t last=vert.size();
 anchorSurface(begin,a);
 for(size_t i=begin;i<last;i++){
  auto& v=vert[i];
  float x=v.local.x,y=v.local.y,z=v.local.z;
  float w=sinf(6.7f*x+9.7f*z+3.45f*y)*sinf(13.1f*y+1.5f*z+4.8f*x)+.58f*cosf(x*11.06f+13.29f*z-y);
  float f=.5f+.26f*sinf(2.23f*x+3.11f*y+1.01f*z)+.21f*sinf(3.6f*z-2.1f*y+x*1.7f);
  if(blacken) v.color=mix(rgb(0x2a2421),v.color,sm(.1f,6.34f,y+.46f*w));
  v.color=v.color*(.91f+.15f*f+.033f*w);
  v.n=un(v.n+a.dir({f-.4f,w*.57f,.3f*w+f-.46f})*strength);
 }
}
// Cracked charcoal. A red core under each angular clinker shows through
// fissures where the ash crust thins.
static void embers(){
 U previous=seed;seed=719;
 float pop=gauss((T-47.58f)*12);
 orb({0,17.5,0},{13.29,.85,13.29},{0xe5430d,COAL},35);
 for(int j=0;j<72;j++){
  float angle=j*2.3999632f,dist=1.407f*sqrtf(j+.6f);
  float l=1.31f+1.06f*rnd(),size=1.04f+1.18f*rnd();
  V center={dist*sinf(angle),18.55f+.86f*rnd()-.84f*sm(9,14,dist),dist*cosf(angle)};
  auto a=world.at(center,rnd()*PI,.37f*(rnd()-.5f),.67f*(rnd()-.5f));
  float pulse=.85f+.15f*sinf(T*(3.5f+rnd()*4)+angle)+pop*gauss((center.x+4)/3);
  float hue=rnd(),heat=.25f+.7f*rnd(),ash=.31f+.33f*rnd();
  auto core=Material{V{1.1f+.27f*hue,.16f+.29f*hue,.02f+.084f*hue}*pulse,COAL};
  auto angular=[&](float v){return copysignf(powf(abs(v),.56f),v);};
  auto chip=[&](float u,float v){
   float q=TAU*u,p=3.135f*(v-.5f);
   V d={angular(cosf(p)*sinf(q)),angular(sinf(p)),angular(cosf(p)*cosf(q))};
   float r=1+.117f*sinf(q*3+1.5f*p+angle)+.116f*sinf(q*5-2.6f*p-angle)+.09f*cosf(p*5.1f+q);
   return r*d*V{l,size,1.58f};
  };
  patch(10,6,core,[&](float u,float v){return a(chip(u,v)*.858f);},true);
  size_t start=vert.size();
  patch(15,9,{0x181617,COAL},[&](float u,float v){
   float breakoff=.278f*gauss(3.42f*sinf(u*TAU*2.5f+4*v+angle));
   return a(chip(u,v)*(1.038f-breakoff-.17f*gauss(3.6f*sinf(9.f*v-u*TAU*3+angle))));
  },true);
  for(size_t k=start;k<vert.size();k++){
   auto& pt=vert[k]; float h=(pt.p.y-center.y)/size+.06f;
   float crust=sm(-.18f,.82f,h+heat-.3f+.38f*sinf(pt.p.x*9.9f+pt.p.z*13)+.22f*cosf(pt.p.y*13.8f-pt.p.x*7.4f));
   float grey=sm(.65f,1.56f,h)*ash;
   pt.color=mix(core.c*V{.87,.57,.16},rgb(0x130d0b)+rgb(0x624035)*grey,crust);
  }
 }
 seed=previous;
}
static void brazier(){
 // The three splayed feet lift the hot belly above the felt.
 for(int j=0;j<3;j++){
  auto a=world.at(O,TAU*j/3+PI);
  auto f=a.at({0,1.02,9.25});
  lathe(f,{{0,1.58,2,2.22},{.42,1.81,2.26,2.26},{1,1.57,1.84,1.74},{2.38,1.28,1.37,1.26},{4.3,1.93,1.98,1.53},{5.9,2.56,2.82,1.63},{7.4,2.86,2.09,1.36},{8.5,1.53,1.93,.2}},aged,22,3,.086f);
  for(int k=-1;k<=1;k++)arc(f({k*.7f,.23f,4.12}),f({k*.81f,.67f,4.54}),f({k*.78f,.95f,3.52}),f({.73f*k,1.13f,3.04}),.28,ironOxide,.51f,7,5);
  bar(a({0,16,9.7}),a({0,22.2,7.35}),1.02,ironOxide,16);
 }
 size_t start=vert.size();
 lathe(world,{{4.36,.08,.08},{4.35,5.05,5.05},{5.5,9.34,9.34},{7.92,12.84,12.84},{10.7,14.57,14.57},{12.6,14.89,14.89},{14.18,14.13,14.13},{15.26,13.6,13.6},{16.94,13.75,13.75},{17.59,15.3,15.3},{17.82,15.35,15.35},{18,15.12,15.12},{17.91,13.42,13.42},{17.33,12.83,12.83},{15.5,12.21,12.21},{14,.03,.03}},aged,102,3,.017f);
 peen(start,world,.094f,false);
 loop(world.at(Y*17.83f),15.29,15.29,.168,bareBrass,98);
 for(float y:{15.28f,15.58f,16.64f})loop(world.at(Y*y),13.59,13.59,.132,ironOxide,86);
 // A pair of weathered loose ring handles.
 for(float s:{1.f,-1.f}){
  auto a=world.at({0,12.42,0},PI*.5f*s);
  ball(a.at(Z*14.76),{2.31,2.11,1.66},aged,20);
  ball(a.at(Z*15.86),{1.47,1.26,1.12},tin.dim(.86),16);
  loop(a.at({0,-2.91,16.44},0,1.45),3.22,3.37,.39,ironOxide,32);
 }
 // Cast cloud scroll band on the shoulder.
 for(int j=0;j<16;j++){
  if(j==4||j==12)continue;
  Axis a=world.at(O,TAU*j/16);
  float s=j%2?1.f:-1.f;
  sweep([&](float t){
   float w=t*10.48f-1.22f,r=.22f+1.82f*t;
   float u=s*(r*cosf(w)+.81f*t*t*t)/14.8f,y=12.24f+r*sinf(w);
   auto p=ry({0,y,14.865f-.133f*sq(y-12.2f)},u);
   return a(p);
  },[](float t){return .112f+.043f*sinf(t*PI);},tin.dim(.86),36,5);
 }
 embers();
}
// Hollow casting with an actual bore and a flared, rolled lip.
template<class Fn,class Rad> static void spout(Fn path,Rad radius, Material mat,Material edge, V ref){
 V tip=path(1),d=un(tip-path(.994f)),x=un(cross(ref,d)),z=cross(x,d);
 float r=radius(1);
 Axis a={tip,x,d,z};
 sweep(path,radius,mat,40,34,ref);
 sweep([&](float t){return path(.86f+.14f*t);},[&](float t){return radius(.86f+.14f*t)*(.68f+.1f*t);},Material{0x1b100b,MATTE},13,26,ref);
 ball(a.at({0,-r*1.24f,0}),{r*.79f,r*.09f,r*.79f},{0x110906,MATTE},18);
 loop(a,r*.89f,r*.89f,r*.136f,edge,50);
}
static void kettle(){
 Axis b=world.at(Y*22);
 bool macro=T<48.24f;
 int n=macro?182:80;
 size_t start=vert.size();
 lathe(b,{{-.16,.16,.16},{-.09,5.72,5.72},{.22,8.54,8.54},{1.53,10.12,10.12},{4.2,11.14,11.14},{6.79,11.29,11.29},{8.67,10.85,10.85},{10.1,9.5,9.5},{11.34,6.9,6.9},{11.78,6.17,6.17},{12.09,6.29,6.29},{12.18,6.24,6.24},{12.17,5.67,5.67},{11.63,5.54,5.54},{11.33,.06,.06}},{0x806242,BRONZE},n,macro?6:3,.009f);
 peen(start,b,.081f,true);
 loop(b.at(Y*11.99f),6.284,6.284,.129,bareBrass,n);
 // Engraved rings straddling the hammered shoulder.
 for(float y:{8.29f,8.56f})loop(b.at(Y*y),11.006f-(y-8.29f)*.386f,11.006f-(y-8.29f)*.386f,.068f,tin.dim(.74f),n);
 float boil=sm(47,51.65,T)*(1-.72f*sm(52,54,T));
 float jiggle=boil*(.17f+.83f*sq(sinf(22.5f*T)))*(.61f+.33f*sinf(14*T));
 Axis lid=b.at({0,12.11f+jiggle*.22f,0},0,jiggle*.03f*sinf(T*34),jiggle*.043f*sinf(29*T));
 start=vert.size();
 lathe(lid,{{-.37,5.57,5.57},{.075,5.59,5.59},{.19,6.36,6.36},{.39,6.44,6.44},{.53,6.28,6.28},{1.36,4.37,4.37},{1.68,1.93,1.93},{1.72,.055,.055}},bareBrass,n,3,.005f);
 peen(start,lid,.044f,false);
 loop(lid.at(Y*.41f),6.41,6.41,.077f,brass,n);
 loop(lid.at(Y*1.59f),2.94,2.94,.08f,brass,n/2);
 lathe(lid,{{1.58,1.74,1.74},{1.88,1.49,1.49},{1.97,.65,.65},{2.31,.52,.52},{2.54,1.07,1.07},{2.92,1.23,1.23},{3.49,.76,.76},{3.67,.055,.055}},brass,39,3,.084f);
 for(int j=0;j<3;j++) ball(lid.at({2.94f+.39f*j,1.533f+.027f*j,1.28f-.74f*j}),{.128,.071,.128},ironOxide,9);
 // Wrought iron handle with hinge pins through both lugs.
 for(float m:{1.f,-1.f}){
  Axis h=b.at({10.1f*m,9.28f,0},0,0,-m*.58f);
  ball(h,{1.26,2.55,1.31},aged,24);
  loop(h.at({0,1.56,0},0,PI*.5f),1.29,1.29,.36,ironOxide,28);
  float x=m*10.97f;
  bar(b({x,10.59,-1.25}),b({x,10.59,1.25}),.47,brass);
  for(float z:{1.15f,-1.15f}){
   ball(b.at({x,10.59,z}),{.723,.723,.34},brass,22);
   loop(b.at({x,10.59,z},0,PI*.5f),.744,.744,.096f,ironOxide,23);
   ball(b.at({x,10.59,1.29f*z}),{.127,.127,.048},aged,10);
  }
  auto clasp=b.at(O,1.13f*m);
  for(float k:{-1.f,1.f}){
   V q=clasp({k*.63f,9.41,10.283});
   orb(q,{.207,.207,.207},brass,12);
  }
 }
 auto handle=[&](float t){float u=t*PI;return b({10.97f*cosf(u)+.53f*sinf(4*u),10.6f+13.34f*sinf(u),-.78f*sinf(u)});};
 sweep(handle,[](float t){return .47f+.25f*sinf(PI*t);},ironOxide,56,12,Z);
 for(float t:{.335f,.349f,.651f,.665f}){
  V p=handle(t),u=un(handle(t+.001f)-p),r=un(cross(u,Z));
  loop({p,r,u,cross(r,u)},.795,.795,.135f,brass,18);
 }
 // One continuous rattan wrap, twisted along the arc.
 sweep([&](float t){
  float q=.355f+.29f*t,a=TAU*26*t;
  V p=handle(q),u=un(handle(q+.001f)-p),r=un(cross(u,Z));
  return p+.769f*(r*cosf(a)+cross(r,u)*sinf(a));
 },[](float t){return .162f+.013f*sinf(112*t);},oak.dim(.84),macro?312:156,5,Z);
 Axis s=b.at(O,-1.09f);
 auto sp=[&](float u){return s(bez({0,5.45,9.45},{0,5.11,17.76},{0,12.11,15.48},{0,14.13,19.94},u));};
 start=vert.size();
 spout(sp,[](float u){return .982f+2.24f*sq(1-u)+.214f*sm(.85,1,u);},tin,bareBrass,X);
 peen(start,b,.038f,false);
 V at=sp(1);
 lens.steam=F{at.x,at.y,at.z,.49f+.46f*boil};
}
void stove(){
 brazier();
 kettle();
}
static void railing(){
 // Rails and mortised pierced panels form a single closed perimeter in
 // the camera field. Every diagonal terminates against the frame.
 Axis railing=world.at({0,0,-141});
 for(float y:{9.f,17.f,37.f,42.f,46.f}){
  float dep=y==46?12.f:y==9?11.f:6.48f;
  box(railing.at(Y*y),{596,y==9?6.86f:y==46?5.21f:3.12f,dep},y==46?oak.dim(.77):pine);
  bar(railing({-298,y-1.16f,dep*.5f}),railing({298,y-1.16f,dep*.5f}),.49f,charred);
 }
 for(int i=-11;i<=11;i++){
  Axis a=railing.at({i*26.f,0,0});
  box(a.at(Y*25),{3.68,41,7.6},pine.dim(.92f));
  box(a.at({13,27,0},0,0,.667f),{2.39,23.77,4.14},oak.dim(.84f));
  box(a.at({13,27,-.26},0,0,-.667f),{2.39,23.77,4.14},oak.dim(.84f));
  auto center=a.at({13,27,0},0,0,PI*.25);
  box(center,{7.44,7.44,5.21},pine);
  box(center.at({0,0,2.78}),{4.98,4.98,.65},oak);
  ball(a.at({13,27,3.01}),{1.07,1.07,.54},tin,9);
  box(a.at({0,14.77,0}),{6.61,2.16,8.1},pine);
  bar(a({2,40,2.9}),a({24,40,2.9}),.71,oak,6);
  box(a.at({0,172,0},0,.08),{7.3,11,438},charred);
 }
 // Wind-sculpted banks on the outside rail; slight melt over the inner lip.
 auto bank=[](float u,float v){
  float x=598*u-299.f;
  float h=2.98f+.61f*sinf(x*.285f)+.52f*cosf(.087f*x)+.33f*sinf(x*1.343f)+.17f*sinf(x*2.45f);
  return V{x,48.21f+h*sinf(v*PI),-141+cosf(v*PI)*(6.39f+.31f*cosf(x*.53f))};
 };
 patch(349,8,snow,bank);
 U prev=seed; seed=731;
 for(int j=0;j<101;j++){
  V at=bank(rnd(),.041f);
  float h=rnd()*3.9f+.33f;
  arc(at,at-Y*h*.46f,at-Y*h*.84f,at-Y*h,.19f+rnd()*.59f,Material{0x9eb4bd,ICE},.16f,3,5);
 }
 for(int i=0;i<69;i++){
  float x=471*rnd()-235;
  orb({x,.13,-136+rnd()*14},{5.78f+rnd()*15.34f,1.1f+3.96f*rnd(),7.95f+rnd()*13.31f},snow.dim(.74f+rnd()*.13f),12);
 }
 seed=prev;
}
static void beams(){
 box(world.at({0,151,-130}),{596,12.3,16},charred);
 box(world.at({0,141,-123}),{596,6.4,8},pine);
 box(world.at({0,143,-118}),{596,1.36,3},oak);
 for(float s:{-1.f,1.f}){
  for(int j=0;j<2;j++){
   Axis b=world.at({(j?171.f:107.f)*s,0,j?-6.f:-133.f});
   size_t start=vert.size();
   lathe(b,{{1,8.43,8.43},{16,8.23,8.23},{77,7.91,7.91},{149,7.7,7.7},{201,7.55,7.55}},pine,42,6,.037f);
   for(size_t i=start;i<vert.size();i++){
    auto &p=vert[i];
    float q=.72f+.27f*sm(12,63,p.p.y)+.18f*sinf(p.p.x*.79f+p.p.z*7.67f);
    p.color=p.color*q;
   }
   lathe(b,{{-.12,12,12},{3,12,12},{5,10.61,10.61},{9,11.36,11.36},{11,9.34,9.34},{12.11,8.32,8.32}},{0x6a6b64,MATTE},24,3);
   for(float y:{12.8f,128.f,129.41f,136.f,144.f,150.f})loop(b.at(y*Y),y>120?7.88f:8.32f,y>120?7.88f:8.32f,.46f,oak.dim(.86f),32);
   for(int k=0;k<6;k++)box(b.at({0,147.f+k*4.2f,0}),{23.f+k*5,4.23f,22.f+k*5},k%3==0?oak:pine);
   if(j)continue;
   // Bracket and a pierced cloud-tail spandrel. Retain the gap around the lamp.
   for(float side:{-1.f,1.f}){
    Axis c={b({0,0,8}),X*side,Y,Z};
    arc(c({2,98,-5}),c({10,121,0}),c({17,134,1}),c({57,140,1}),3.47,pine,.6f,23,9);
    arc(c({2,98,-2.15f}),c({10,121,2.87}),c({17,134,3.49}),c({57,140,3}),.6,oak,.66f,21,6);
    for(int k=0;k<3;k++){
     float r=5.86f-k*.92f;
     V center={12.f+k*10.f,122.52f+6.59f*k,1.47f};
     sweep([&](float t){
      float a=t*8.78f+.38f*k;
      return c(center+V{cosf(a),sinf(a),.1f}*(r*(.27f+t)));
     },[&](float t){return .73f+t;},oak.dim(.73f),24,6);
    }
    box(c.at({10.75,112,-1}),{11.61,2.1,6.7},charred);
    box(c.at({10.8,114,0}),{8.74,1.81,7.85},pine);
   }
  }
  for(float y:{98.f,99.65f,102.04f}){
   loop(world.at({107.f*s,y,-133}),8.13,8.13,.58f,charred,43);
  }
  // Mount both suspension points under the beam.
  box(world.at({s*43.f,144,-118}),{6,11,23},charred);
  loop(world.at({s*43.f,138,-111},0,PI*.5f),1.62,1.74,.4f,aged,18);
  lantern(world.at({43.f*s,111,-111},0,0,.028f*sinf(T*1.7+s)));
  lantern(world.at({120.f*s,125,-72},0,0,.036f*sinf(T*1.3+s)));
 }
}
static void floorCovering(){
 for(int i=-8;i<=12;i++){
  box(world.at({0,-1.95f,i*18.f}),{540,3.6,17.74},i%2?pine:oak.dim(.76f));
 }
 float pull=sm(56.87,57.67,T);
 auto point=[&](float x,float z){
  float f=g((x-71)/41,(z-72)/33);
  float rise=f*(pull*2.f+5.8f*sinf(PI*pull));
  float ridge=.16f*sinf(.45f*x+.25f*z)+.16f*cosf(x*.18f-z*.16f);
  ridge+=.31f*gauss((z-61.f)*.6f)*sinf(x*.26f)+rise*(.11f*cosf(x*.46f+z*.24f)+.07f*sinf(.73f*x));
  return V{x+12*pull*f,.95f+ridge+rise,z-18.f*f*pull};
 };
 size_t start=vert.size();
 const int width=177,length=118;
 patch(width,length,{0x783830,FELT},[&](float u,float v){return point(221*u-110,137*v-65);});
 for(int i=0;i<=width;i++)for(int j=0;j<=length;j++){
  auto &v=vert[start+(width+1)*j+i];
  float x=221.f*i/width-110,z=137.f*j/length-65;
  float edge=min(110.5f-abs(x-.5f),68.5f-abs(z-3.5f));
  float pattern=sq(sinf((x+z)*.125f)*sinf((x-z)*.125f));
  v.color=mix(rgb(0x46302b),rgb(0x843e30),sm(6.31,8.69,edge))*(.98f+.19f*pattern);
  v.local.x=x;v.local.z=z;
 }
 for(float j:{1.f,-1.f}){
  for(float f:{.33f,2.22f,5.73f,6.65f,9.32f}){
   sweep([&](float t){return point(t*221-110,3.5+j*(68.5f-f))+Y*.13f;},[&](float){return f==5.73f?.41f:.22f;},Material(f==5.73f?0xa4815b:0x915844,FELT),94,5);
   sweep([&](float t){return point(.5f+j*(110.5f-f),137*t-65)+Y*.13f;},[&](float){return f==5.73f?.41f:.22f;},Material(f==5.73f?0xa4815b:0x915844,FELT),69,5);
  }
  for(int i=0;i<147;i++){
   float x=i*1.49f-109;
   V p=point(x,3.5f+68.5f*j);
   arc(p,p+Z*j,p+Z*(2*j),p+V{.74f*sinf(x),-.7f,j*(3.4f+.43f*sinf(1.21f*x))},.15,{0x8e6347,FELT},.56,3,4);
  }
 }
}
void interior(){
 beams();
 railing();
 floorCovering();
}
