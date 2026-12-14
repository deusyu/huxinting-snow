// Head space in cm, +Z out of face, Y=0 near the canthi. Shared deformation
// field on the skull and soft tissues keeps lids, lips and beard attached.
struct Acting{
 float smile=0,brow=0,open=0,round=0,blink=0,gaze=0,up=0;
 float cheek=0,skew=0,arch=0,squint=0;
};
struct Face{
 Axis a; int id; Acting e;
 bool kid,elder,near; float talk,glee,vertical,wide,cheek;
 // A unilateral corner pull carries a smaller amount of the malar fat
 // pad with it. Orbicularis is a separate channel, even during speech.
 float raised(float m)const{return cheek+.103f*m*e.skew;}
 float corner(float m)const{return glee+.16f*m*e.skew;}
 float outerBrow(float m)const{return e.brow+.42f*m*e.arch;}
 float archLine(float u,float m)const{
  float brow=outerBrow(m);
  float peak=(kid?1.64f:elder?1.27f:1.22f)+.61f*brow-.061f*raised(m)+.039f*m;
  float y=peak+.127f*e.brow*(1-u)-.18f*sm(.69f,1,u);
  if(kid)return y+1.01f*sinf(PI*u*.86f)-1.72f*u+.55f*sq(1-u);
  float medial=elder?.128f:.195f+.077f*cheek;
  return y+((elder?.365f:.297f)+.097f*brow)*sinf(PI*u*.85f)+.111f*u+
         medial*sm(.52f,.02f,u)+.039f*m*sinf(7.2f*u+.12f)+.023f*sinf(19.14f*u);
 }
 V tone;
 Material dark={0x17171a,HAIR},umber={0x322725,HAIR};
 U ran;
 float randomf(){ran=ran*1664525u+1013904223u;return (ran>>8)*(1.f/16777216.f);}
 float jitter(){return 2*randomf()-1;}
 V strandColour(float p=0){
  float v=randomf();
  if(v<(elder?.074f:.012f)+p)return rgb(0x655e53)*(.7f+.4f*randomf());
  return mix(rgb(0x121419),rgb(0x4b362c),sq(randomf())*.82f);
 }
 // A tapered strip following the local tangent; slightly curved normals give
 // each strand a dark root and a fine edge. Direction stays fixed to the head.
 void wisp(V b,V c,V d,V f,float r,V tint,int n=6,V normal=Z){
  U i=vert.size();V nn=un(a.dir(normal));V old=c-b;
  for(int j=0;j<=n;j++){
   float s=float(j)/n;
   V pt=bez(b,c,d,f,s);
   V dir=un(mix(mix(c-b,d-c,s),mix(d-c,f-d,s),s));
   if(dot(old,dir)<0)dir=-dir;
   V side=un(cross(nn,dir)),face=un(cross(dir,side));old=dir;
   float width=r*(1.01f-s*s)*(.79f+.32f*sin(PI*s));
   for(float k:{-1.f,1.f}){
    V p=pt+side*(k*width);
    vert.push_back({p,un(face+side*(.57f*k)),tint*(.76f+.33f*s),{p.x,p.y,p.z,float(HAIR)}});
   }
   if(j){ix.insert(ix.end(),{i,i+1,i+2,i+2,i+1,i+3});i+=2;}
  }
 }
 // Catmull-Rom through horizontal slices at 1 cm intervals.
 struct Row {float w,front,back;};
 Row slice(float y){
  static constexpr Row rows[]={
   {.16,7.85,7.71},{3.34,9.11,3.72},{5.01,9.32,-.82},{5.83,9.20,-3.17},
   {6.12,9.29,-4.76},{6.27,9.45,-6.01},{6.43,9.43,-7.18},{6.62,9.24,-8.39},
   {6.87,9.12,-9.15},{7.12,9.04,-9.69},{7.22,8.97,-10.14},{7.16,8.89,-10.45},
   {7.21,8.88,-10.68},{7.32,8.95,-10.74},{7.39,8.88,-10.66},{7.44,8.71,-10.43},
   {7.48,8.47,-10.13},{7.36,8.16,-9.73},{7.16,7.62,-9.11},{6.74,6.86,-8.24},
   {6.06,5.87,-7.16},{5.02,4.59,-5.78},{3.55,2.87,-4.32},{.04,-.84,-1.11}
  };
  float q=clamp(y+11.f,.001f,22.999f);int i=int(q);float t=q-i;
  auto f=[&](float Row::*v){
   float b=rows[max(0,i-1)].*v,c=rows[i].*v,d=rows[i+1].*v,r=rows[min(i+2,23)].*v;
   return c+.5f*t*((d-b)+t*((2*b-5*c+4*d-r)+t*(3*(c-d)+r-b)));
  };
  float w=f(&Row::w)*wide*(1+(kid?.046f:elder?.014f:-.069f)*sm(.2,-6,y));
  float jowl=kid?0.f:(elder?.309f:-.196f)*gauss((y+6.2f)/2.48f);
  float malar=(kid?.11f:.15f+.044f*cheek)*gauss((y+1.82f)/2.22f);
  return {w+jowl+malar,f(&Row::front)-(.34f*talk+(kid?.42f:0))*sm(-5,-9,y),f(&Row::back)};
 }
 float jy(float y){return y*(y<0?vertical:1)-.88f*talk*sm(-5.25,-8.42,y);}
 float nose(float X,float y){
  float x=abs(X+.059f*sinf(y*.84f));
  float bridge=(elder?1.34f:.97f)*g(x/((elder?.88f:.81f)+.17f*sm(-1,1,y)),(y+1.74f)/2.21f);
  bridge+=.31f*g(x/1.22f,(y+.31f)/3.09f);
  float flare=.076f*cheek+.092f*talk;
  float tip=1.21f*g(x/(elder?1.26f:1.05f),(y+(elder?2.91f:2.73f))/1.12f)+.36f*g((x-.42f)/.58f,(y+3.06f)/.79f);
  float wing=(elder?1.08f:.94f)*g((x-1.27f-flare)/.59f,(y+3.21f+.088f*cheek)/.54f);
  float fold=.14f*g((x-1.94f-flare)/.24f,(y+3.36f)/.53f);
  float col=.48f*g(x/.36f,(y+3.74f)/.43f);
  float rim=.32f*g((x-.94f)/.43f,(y+3.63f-x*.047f)/.22f);
  return (bridge+tip+wing+col-fold-rim)*(kid?.64f:1.f);
 }
 float depth(float X,float y){
  float x=abs(X),side=X<0?-1:1;
  float c=.10f*g((x-5)/2.74f,(y+2)/3)*side;
  const float lift=raised(side),pull=corner(side),brow=outerBrow(side);
  float cheekY=y+2.36f+.089f*side-.72f*lift;
  // Orbital arch, tear trough, high cheekbone, oblique zygomaticus.
  c+=.32f*g((x-2.72f)/2.61f,(y-1.95f-.32f*brow)/.91f)
    +.26f*g((x-1.08f)/1.53f,(y-1.44f)/1.32f);
  c-=(elder?.534f:.448f)*g((x-3.14f)/2.05f,(y-.27f-.04f*side)/1.08f);
  c-=.47f*g((x-5.89f)/1.10f,(y-1.17f)/2.32f);
  c+=((elder?.43f:.32f)+.22f*lift)*g((x-4.15f)/2.19f,cheekY/1.78f);
  c+=(.289f+.262f*lift)*g((x-3.54f)/1.75f,(cheekY+1.44f)/1.7f);
  float bag=y+1.11f-.294f*lift-.223f*sq(x-3.62f);
  c-=(kid?.042f:elder?.15f:.091f)*g((x-3.36f)/1.74f,bag/.28f);
  c+=(.061f+.078f*lift)*g((x-3.81f)/1.71f,(bag-.39f)/.349f);
  c-=(kid?.08f:elder?.34f:.19f)*g((x-5.43f)/1.31f,(y+4.89f)/1.49f);
  c+=(elder?.34f:.12f)*g((x-5.07f)/1.83f,(y+6.44f)/1.54f);
  float fold=x-2.31f-.57f*(-y-4.3f)-.48f*pull+.18f*sq((y+4.95f)/1.3f);
  c-=(kid?.045f:(elder?.105f:.067f)+.099f*lift)*g(fold/.32f,(y+4.7f)/1.26f);
  c+=(kid?.024f:.081f+.06f*lift)*g((fold-.59f)/.68f,(y+4.62f)/1.41f);
  c+=nose(X,y);
  // Philtrum, muzzle, mental groove and chin pad.
  c+=.12f*g((x-.37f)/.19f,(y+4.58f)/.53f);
  c+=.37f*g(x/2.33f,(y+5.58f)/1.38f);
  c-=.19f*g(x/1.66f,(y+7.32f)/.45f);
  c+=.34f*g(x/2.36f,(y+8.68f)/1.13f);
  float crease=x-(2.49f+.66f*pull);
  c-=(.17f+.18f*pull)*g(crease/.54f,(y+5.91f-.70f*pull)/.46f);
  if(!kid){
   c-=.18f*lift*g((crease-.92f)/.39f,(y+5.38f-.81f*pull)/.52f);
   // Creases fan out from the lateral canthus as the cheek bunches up.
   if(x>4.48f&&y<1.16f&&y>-1.94f){
    float u=x-4.48f,l=y-.149f-.054f*side-.17f*lift;
    float extent=sm(0,.47,u)*sm(1.62,.75,u);
    c-=(.011f+.016f*lift)*extent*(
      gauss((l-.27f*u+.057f*sin(4*u))/.104f)+
      gauss((l+.13f*u-.04f*sin(5*u))/.086f)+
      gauss((l+.48f*u+.141f*u*u)/.102f));
   }
  }
  return c;
 }
 float front(Row row,float x,float y,float ct){
  float center=(row.front+row.back)*.5f,thick=(row.front-row.back)*.5f;
  // Broad malar plane, gently squared jaw. Blend out at occiput.
  float plane=.31f+.25f*sm(4,-3,y)-.29f*sm(-6,-9,y);
  float z=center+thick*ct;
  if(ct>.001f)z+=plane*thick*ct*(1-ct)*sm(.0f,.49f,ct)+depth(x,y)*sm(.13,.51,ct);
  return z;
 }
 V pt(float x,float y,float add=0){
  Row b=slice(y);float ct=sqrtf(max(.001f,1-sq(x/b.w)));
  return a({x,jy(y),front(b,x,y,ct)+add});
 }
 V colour(float x,float y){
  float X=abs(x);
  float side=x<0?-1.f:1.f;
  float lift=raised(side),brow=outerBrow(side);
  float blush=(.31f+.12f*lift)*g((X-4.42f)/1.93f,(y+2.41f-.53f*lift)/1.63f)+.36f*g(x/1.55f,(y+2.91f)/.94f);
  V base=mix(tone,rgb(0xbd5944),blush);
  float eye=g((X-3.17f)/1.82f,(y-.77f)/1.61f);
  base=mix(base,rgb(0x793d35),.38f*eye);
  base=mix(base,rgb(0x835551),.29f*g((X-3.02f)/1.91f,(y+.92f-.31f*lift)/.53f));
  base=mix(base,rgb(0x884b36),.29f*g((X-1.52f)/.49f,(y+1.41f)/1.59f));
  float dim=.31f*g(x/2.12f,(y+3.84f)/.42f)+.21f*g(x/2.13f,(y+7.25f)/.48f);
  dim+=.16f*sm(3.8,7.3,y)+.19f*sm(-6.2,-10,y);
  dim+=.23f*g((X-3.12f)/2.18f,(y-1.96f-.69f*brow)/.46f);
  dim+=.38f*g((X-1.85f)/.17f,(y+3.12f)/.51f);
  dim+=.49f*g((X-.94f)/.59f,(y+3.58f)/.21f);
  if(!kid){
   float s=x>0?1.f:-1.f;
   float oo=X-4.49f;
   float field=sm(-.1f,.68f,oo)*sm(1.67f,.61f,oo);
   float line=y-.149f-.054f*s-.17f*lift;
   dim+=field*((elder?.146f:.072f)+.15f*lift)*(
    gauss((line-.27f*oo+.057f*sin(4*oo))/.104f)+
    gauss((line+.48f*oo+.141f*oo*oo)/.102f)+
    .89f*gauss((line+.13f*oo-.04f*sin(5*oo))/.086f));
   float bag=y+.69f-.059f*s+.08f*(X-3.19f)-.21f*sq(X-3.16f)-.31f*lift;
   dim+=.122f*g((X-3.16f)/1.49f,bag/.123f);
   dim+=(elder?.18f:.08f)*g((X-3.51f)/1.43f,(bag+.39f)/.11f);
   dim+=.23f*g((x-(elder?4.81f:-3.92f))/.12f,(y+(elder?2.45f:3.15f))/.11f);
   dim+=(elder?.092f:.04f)*g((X-.61f-.16f*y)/.16f,(y-2.21f)/.85f);
   dim+=(elder?.107f:.056f)*lift*g((X-2.33f-.57f*(-y-4.3f)-.48f*corner(side)+.18f*sq((y+4.95f)/1.3f))/.22f,(y+4.7f)/1.31f);
   float hair=sm(-4.7,-7.9,y)*sm(1,4,X)+sm(5.5,7.3,X)*sm(2,-1,y);
   base=mix(base,rgb(0x5d5650),.41f*hair);
   dim+=.42f*g((X-1.03f)/1.5f,(y+4.97f+X*.16f-.26f*glee)/.73f);
   dim+=.51f*g(x/(elder?3.64f:2.54f),(y+8.94f)/1.54f);
   for(int i=0;i<3;i++){
    float line=y-3.21f-i*.60f-.34f*brow-.138f*sinf(x*1.64f+i)-.055f*sinf(4*x+.87f*i);
    dim+=((elder?.092f:.035f)+.051f*brow)*gauss(x/3.86f)*
      (gauss(line/.095f)-.38f*gauss((line-.105f)/.087f));
   }
   if(y>-.4f&&y<4.31f){
    float u=(X-.91f)/4.91f,center=archLine(u,s);
    float h=(elder?.375f:.34f)-.128f*u;
    float root=gauss((y-center)/h)*sm(-.05f,.21f,u)*sm(1.06f,.72f,u);
    base=mix(base,rgb(0x3d2724),.54f*root);
   }
  }
  float fleck=sin(19.37f*x+7.315f*y+.62f*sin(9.21f*x-19.71f*y))
              *sin(14.613f*y-4.77f*x)*sin(8.517f*x+3.972f*y);
  dim+=(kid?.036f:.076f)*fleck;
  dim+=(elder?.18f:.094f)*sm(.53f,.92f,fleck)*gauss((X-4.12f)/2.14f)*gauss((y+2.03f)/1.37f);
  return base*(1-dim+.012f*sinf(9*x+3*y)+.009f*sinf(x*4-7*y));
 }
 void skull(){
  int nu=near?270:120,nv=near?204:88;U start=vert.size();
  // More azimuth samples on the front for eyelids and narrow nasal creases.
  patch(nu,nv,{tone,SKIN},[&](float u,float v){
   float y=-11+23*v,angle=TAU*u-1.06f*sinf(TAU*u)*.61f,x;
   Row b=slice(y);float ct=cosf(angle);x=b.w*sinf(angle);
   return a({x,jy(y),front(b,x,y,ct)});
  },true);
  for(U n=start;n<vert.size();n++){
   V q=vert[n].p-a.p;
   float x=dot(q,a.r)/dot(a.r,a.r);
   float y=-11+23*float((n-start)/(nu+1))/nv;
   vert[n].color=colour(x,y);
  }
  // Well recessed oval apertures following the underside of each ala.
  for(float m:{-1.f,1.f}){
   patch(19,8,{0x3f251e,SKIN},[&](float u,float v){
    float k=2*u-1;
    return pt((.961f+.44f*k)*m,-3.57f+.142f*k+sqrtf(max(0.f,1-k*k))*(v-.5f)*.199f,.021f);
   });
  }
 }
 void ear(float m){
  Axis b=a.at({7.19f*m,-1.07f,-.15f},.83f*m,.13f,-.21f*m).scaled(kid?.85f:1);
  V skin=mix(tone,rgb(0xaa5042),.52f);
  auto edge=[&](float q,float r,float add=0.f){
   float y=3.06f*r*cosf(q);
   float x=r*(1.28f+.069f*y+.071f*sinf(3*q+.71f))*sinf(q)-.115f*cosf(2*q)*r;
   float z=.22f+.71f*gauss((r-.84f)/.17f)*sm(-2.8f,-1.1f,y)+.47f*gauss((y+2.31f)/.74f)+.31f*gauss((r-.43f-.08f*sinf(3*q))/.16f);
   return b({m*x,y,z+add});
  };
  U n=vert.size();
  patch(42,18,{skin,SKIN},[&](float u,float v){return edge(u*TAU,v);},true);
  for(;n<vert.size();n++){V d=vert[n].p-b.p;vert[n].color=skin*(.47f+.5f*dot(d,b.f));}
  ball(b.at({0,-.04f,-.08f}),{1.21,2.94,.65},{skin*.72f,SKIN},24);
  ball(b.at({-.71f*m,-.49f,.57f}),{.39,.47,.23},{skin,SKIN},18);
  arc(b({-.14f*m,-1.39f,.72f}),b({.54f*m,-.51f,.72f}),b({.92f*m,.42f,.71f}),b({-.31f*m,1.54f,.67f}),.193f,{skin,SKIN},.53);
 }
 void eyes(float m){
  float half=kid?1.51f:elder?1.49f:1.44f,center=kid?3.29f:elder?3.16f:3.07f;
  float y0=(kid?-.48f:.135f)+.036f*m;
  float brow=outerBrow(m),joy=raised(m);
  float pinch=joy+.63f*e.squint;
  float lift=(1-sat(e.blink))*(kid?.87f:elder?.818f:.903f)*
    clamp(1-(elder?.36f:.317f)*pinch+brow*.218f-.024f*m,.30f,1.25f);
  float dx=m*clamp(kid?.82f*e.gaze:e.gaze,-.708f,.708f)-.034f;
  float dy=kid?.012f+.33f*e.up:.075f+clamp(e.up,-.34f,.315f);
  auto x=[&](float p){return m*(center+half*p);};
  auto low=[&](float p){
   float belly=powf(max(.00001f,1-p*p),.84f);
   float tilt=(kid?-.105f:elder?-.046f:.082f)+.081f*joy;
   float rim=.279f-.139f*pinch+lift*.048f-.078f*e.blink-.108f*dy;
   float curl=.099f*pinch*gauss((p-.14f)/.82f)-.037f*gauss((p+.63f)/.35f);
   // With a full laugh the top lid travels farther than the lower one.
   // Keep the dark centre of the eye visible through a narrow aperture.
   float sink=.085f*e.squint+.074f*sm(.73f,1.76f,pinch);
   return y0+tilt*p+.027f*joy-sink+belly*(curl-rim*(1+.23f*p));
  };
  auto top=[&](float p){return low(p)+lift*powf(max(.00001f,1-p*p),.82f)*(.97f-.111f*p+.187f*p*p);};
  auto globe=[&](float p,float y){
   float height=y-y0-.12f;
   return .077f+.47f*(1-p*p)*(.94f+.06f*p)-.19f*height*height;
  };
  if(lift>.025f){
   int nu=near?88:36,nv=near?26:12;
   U start=vert.size();
   patch(nu,nv,{0xb59984,EYE},[&](float s,float v){
    float p=2*s-1,y=mix(low(p),top(p),v);
    return pt(x(p),y,globe(p,y));
   });
   for(U i=start;i<vert.size();i++){
    float p=2*float((i-start)%(nu+1))/nu-1,v=float((i-start)/(nu+1))/nv;
    float y=mix(low(p),top(p),v),xx=half*p-dx,yy=y-y0-dy;
    xx*=1+.156f*sq(dx); // foreshortening as the iris approaches a canthus
    float r=sqrtf(xx*xx+yy*yy)/(kid?.667f:.586f);
    float grain=sinf(atan2f(yy,xx)*41+sin(57*xx)*.82f);
    V col=mix(rgb(0x764321),rgb(0x2c201e),.51f+.69f*yy+.16f*grain);
    col=mix(rgb(0x0d0f14),col,sm(.46,.54,r)*sm(1.,.81,r));
    V white=mix(rgb(0x995858),rgb(0xc7b9ac),.91f*sm(-1,-.63,p));
    col=mix(col,white,sm(.975,1.036,r));
    col=col*(.966f-.44f*p*p-.48f*sm(.32,1,v));
    col+=V{.142,.16,.179}*gauss((yy-.178f)/.105f)*gauss((xx+.048f)/.47f);
    col+=V{.106,.09,.078}*gauss((v-.054f)/.054f);
    vert[i].color=col;
   }
   // The catchlights follow the corneal reflection halfway towards the
   // new target. Fade at either lid instead of sticking to the lash line.
   auto glint=[&](float xoff,float yoff,float radius,int c){
    float p=(.61f*dx+xoff*m)/half,yy=y0+.71f*dy+yoff;
    float r=radius*sm(.008f,radius+.031f,min(yy-low(p),top(p)-yy));
    if(r>.005f)orb(pt(x(p),yy,globe(p,yy)+.028f),V{1,.81,.64}*r,{c,GLOW},10);
   };
   float side=elder?-1.f:1.f;
   glint(.157f*side,.152f,.067f,0xc9b494);
   glint(-.23f*side,-.035f,.035f,0x626f80);
  }
  for(int d:{-1,1}){
   bool up=d>0;
   int n=near?54:22,k=near?16:7;U st=vert.size();
   auto lid=[&](float p,float v,float add=0){
    float y=up?top(p):low(p),shape=powf(max(.0001f,1-p*p),.53f);
    float h=(up?(1.02f-.25f*lift):.765f)+.081f*p;
    float z=globe(p,y)+.023f;
    z=z*sq(1-v)+shape*(.085f*gauss((v-.26f)/.22f)+.047f*gauss((v-.71f)/.26f));
    if(!up)z+=shape*((.032f+.019f*joy)*gauss((v-.27f)/.17f)-.014f*gauss((v-.59f)/.14f));
    return pt(x(p),y+d*(shape*h+.031f)*v,z+add);
   };
   patch(n,k,{tone,SKIN},[&](float u,float v){return lid(2*u-1,v);});
   for(U i=st;i<vert.size();i++){
    float v=float((i-st)/(n+1))/k,p=2*float((i-st)%(n+1))/n-1;
    float edge=up?top(p):low(p);
    V base=colour(x(p),edge+v*d*.67f);
    float shadow=(up?(kid?.204f:elder?.31f:.247f):.068f)*gauss((v-.43f)/.114f)+(up?.48f:.108f)*gauss(v/.085f);
    if(!up){
     shadow+=(.047f+.05f*joy)*gauss((v-.57f)/.11f)+.157f*gauss((v-.18f)/.19f);
     base=base*mix(V{.91f,.986f,1.026f},V{1,1,1},sm(.12f,.54f,v));
    }
    vert[i].color=base*(1.-shadow);
   }
   sweep([&](float u){return lid(u*2-1,0,.013f);},[&](float u){return (.009f+(up?.036f:.009f)*sinf(PI*u));},up?dark:Material{0x604039,MATTE},38,5);
   if(up&&near)for(int i=0;i<41;i++){
    float p=-.72f+i*.041f;
    V l=lid(p,0,.044f);
    wisp(l,l+a.dir({.044f*m,.013f,.08f}),l+a.dir({.072f*m,.038f,.12f}),l+a.dir({m*.10f,.065f+.029f*jitter(),.13f+.042f*jitter()}),.014f,umber.c,3);
   }
  }
  // Curved brow with hundreds of individual, irregular, swept hairs.
  auto browRoot=[&](float u,float w,float z){
   float x=m*((kid?1.51f:.91f)+(kid?3.92f:4.91f)*u);
   float y=archLine(u,m);
   y+=w*((kid?.29f:elder?.403f:.353f)-.089f*u)*sm(1.19f,.66f,u);
   return pt(x,y,z);
  };
  int n=near?(kid?131:219):71;
  for(int i=0;i<n;i++){
   float t=randomf()*.972f-.034f,v=jitter(),l=.043f+randomf()*.154f;
   float base=sm(-.055f,.22f,t);
   if(!kid)t+=.047f*sq(v)*(1-base);
   float u=min(1.03f,t+l*(.68f+.36f*randomf()));
   float k=sm(.0,.38,t);
   float w=v*(.31f+.64f*k)+.81f*(1-k)+.12f*jitter();
   V b=browRoot(t,v,.028f),c=browRoot(mix(t,u,.37f),mix(v,w,.68f),.107f);
   V d=browRoot(mix(t,u,.71f),w+.071f,.117f),f=browRoot(u,w+jitter()*.21f,.067f);
   float rootFade=kid?1.f:.51f+.49f*base;
   wisp(b,c,d,f,(near?.026f:.05f)*rootFade*(1-.37f*t)*(.66f+randomf()*.71f),
        strandColour()+tone*(kid?.24f:.044f+.25f*(1-base)),4);
  }
 }
 float lipCurve(float p){
  float bow=.037f*gauss(p/.15f)-.044f*gauss((abs(p)-.33f)/.21f);
  float z=abs(p);
  float pull=(elder?.825f:.765f)*glee*(1-.45f*e.round);
  float asym=(elder?-.045f:.04f)*glee+.335f*e.skew;
  float press=glee*(elder?.081f:.068f)*gauss((z-.816f)/.16f);
  return -5.89f+.116f*glee+pull*(.32f*p*p+.68f*sm(.24f,1,z))
    -.107f*z*z+(.018f+asym)*p*z+bow*(1-.42f*glee)+press;
 }
 void mouth(){
  float width=(kid?2.06f:elder?2.48f:2.36f)+.66f*glee-.84f*e.round;
  float gap=.016f+1.22f*talk+.054f*glee;
  auto edge=[&](float p,float v){
   float shape=powf(max(.00001f,1-p*p),.98f+.73f*e.round-.18f*glee);
   float lip=lipCurve(p);
   return lip+shape*gap*(v-.635f)*(.989f+.228f*e.skew*p-.072f*glee*gauss((abs(p)-.71f)/.14f));
  };
  auto cavity=[&](float u,float v,float extra=0){
   float p=2*u-1;
   return pt(width*p,edge(p,v),.039f+.21f*e.round+extra);
  };
  patch(56,10,{0x381716,MATTE},[&](float u,float v){return cavity(u,v);});
  for(U i=vert.size()-57*11;i<vert.size();i++){
   U k=i+57*11-vert.size();float p=float(k%57)/28-1,v=float(k/57)/10;
   vert[i].color+=V{.198,.119,.108}*g(p/.56f,(v-.21f)/.144f)*sm(.36,1,gap);
  }
  if(gap>.046f){
   U start=vert.size();
   // Expose the incisal edge gradually; the upper teeth do not follow the jaw.
   float show=sm(.048f,.365f,gap)*(1-.54f*e.round);
   float band=show*min(.52f,(.179f+.15f*glee+.115f*talk)/gap);
   patch(76,6,{0xc9b49e,MATTE},[&](float u,float v){
    float p=u*2-1;
    float fluting=powf(.5f+.5f*cosf(TAU*(p*2.82f+.27f*p*p*p)),8);
    float length=band*(1-.51f*p*p-.084f*fluting)*sm(1,.84f,abs(p));
    return cavity(.102f+.796f*u,1-length*v,.041f-.014f*fluting);
   });
   for(U i=start;i<vert.size();i++){
    float p=float((i-start)%77)/38-1,v=float((i-start)/77)/6;
    float fluting=powf(.5f+.5f*cosf(TAU*(p*2.82f+.27f*p*p*p)),8);
    vert[i].color=vert[i].color*(.903f-.46f*p*p-.18f*sq(1-v)-.128f*fluting)*(.4f+.6f*show);
   }
  }
  for(int s:{-1,1}){
   bool upper=s>0;
   U st=vert.size();
   patch(56,10,{tone,SKIN},[&](float u,float v){
    float p=2*u-1,r=abs(p);
    float shape=powf(max(.001f,1-p*p),.73f);
    float h=(upper?.387f+.066f*gauss((r-.34f)/.19f)-.108f*gauss(p/.16f):.52f-.074f*r)*(1-.22f*glee);
    float y=edge(p,float(upper))+s*shape*h*v;
    float z=.044f+(.138f+.32f*e.round+(upper?.087f:.116f)*sin(PI*v))*shape*(1-v*v);
    return pt(width*p,y,z);
   });
   for(U i=st;i<vert.size();i++){
    float u=2*float((i-st)%57)/56-1,v=float((i-st)/57)/10;
    V c=upper?rgb(0x944e3f):rgb(0xad6352);
    vert[i].color=mix(c,colour(width*u,lipCurve(u)),sm(.21,.98,v))*(1-.16f*sq(u)-.144f*gauss(v/.21f));
   }
  }
 }
 void beard(){
  if(kid)return;
  int count=near?294:77;
  for(float side:{-1.f,1.f}){
   // Stagger roots from philtrum to mouth corners. Avoid a horizontal edge.
   for(int i=0;i<count;i++){
    float t=randomf(),q=randomf(),x=.04f+2.31f*t;
    float h=-4.28f-.58f*q-.52f*t+.34f*corner(side)*t;
    float w=.61f+.65f*randomf(),l=.62f+.44f*randomf()+(elder?.44f:.13f);
    float curve=sm(.41f,1.f,t);
    float endX=x+w*(elder?1.07f:1.06f)-.067f;
    float endY=h-(.45f+.17f*randomf()+.79f*curve)*l+.093f*jitter()+.30f*corner(side);
    float root=.016f+randomf()*.13f;
    V b=pt(side*x,h,root);
    V c=pt(side*(x+.04f+w*.06f),h-.39f,.32f+root);
    V d=pt(side*(x+w*.71f),h-.45f-.19f*curve+glee*.08f,.53f-.16f*t+root);
    V f=pt(side*endX,endY,.44f+.16f*randomf()+.14f*curve);
    wisp(b,c,d,f,(near?.029f:.062f)*(.78f+randomf()*.44f)*(1-.16f*t),strandColour(),6);
   }
   // Fine scattered stubble rises from jaw and temples, a little heavier on
   // the older guest. Sparse silvers pick up the cold light from the lake.
   if(near&&elder)for(int i=0;i<234;i++){
    float n=randomf();
    float x=2.73f+2.88f*n;
    float y=-7.49f+.84f*n+.61f*jitter();
    V b=pt(side*x,y,-.03f);
    V c=pt(side*(x-.16f),y-.51f,.47f);
    V d=pt(side*x*.85f,y-.7f,.46f);
    V f=pt(side*(x*.76f+.14f*jitter()),y-1.42f+.23f*jitter(),.73f);
    wisp(b,c,d,f,.022f+.013f*randomf(),strandColour(.09f),4,{side*.51f,0,.81f});
   }
   if(near)for(int i=0;i<(elder?296:104);i++){
    float t=randomf(),u=randomf();
    float x=3.1f+2.45f*t,y=-7.62f+1.78f*t+1.91f*u;
    V b=pt(x*side,y);
    V f=pt(side*(x+.09f*jitter()),y-.07f-.22f*randomf(),.119f);
    wisp(b,mix(b,f,.26f),mix(b,f,.61f),f,.013f,strandColour()*.78f+tone*.24f,2,{side*.62f,0,.75});
   }
  }
  // A wedge of longer tapered hairs and small clumps. There is no solid
  // goatee core that can catch a smooth, plastic highlight.
  int n=near?1570:355;
  for(int i=0;i<n;i++){
   float u=jitter(),r=randomf(),v=randomf();
   float x=u*(elder?4.66f:3.41f),side=x>=0?1.f:-1.f;
   float y=-7.46f-(1.82f*r+.61f*jitter())-.68f*sm(.02f,.39f,abs(u))+.16f*sq(u)+.61f*sm(.61f,.99f,abs(u));
   float length=(elder?7.54f:4.48f)*(.65f+.59f*v)*(1-.54f*sq(u))*(.993f+.069f*sin(14*x));
   float fall=sin(T*2.51f+1.2f)+.31f*sin(T*3.29f);
   V b=pt(x,y,-.03f-.28f*gauss((r-.07f)/.22f));
   V c=pt(x+.19f*jitter(),y-.42f,.41f+.38f*r);
   float z=9.34f+.97f*v-.56f*r-1.14f*sq(u)+.34f*jitter()-.17f*talk;
   V d=a({x*.87f+.25f*jitter()+.16f*sinf(17*x),jy(y)-length*.49f,z+1.14f});
   V f=a({x*(elder?.55f:.58f)+.49f*jitter()+.139f*side+.111f*fall+.216f*sin(8*x),jy(y)-length,z-.51f+.236f*fall+.203f*sin(5*x)});
   wisp(b,c,d,f,(near?.029f:.062f)*(.64f+randomf()*.67f),strandColour(elder?.093f:.014f),near?8:4);
  }
 }
 void hair(){
  auto point=[&](float q,float v,float ext){
   float c=cosf(q),s=sinf(q);
   float temple=sm(.34f,.68f,c);
   float edge=-4.42f+5.43f*sm(-1,.18,c)+4.11f*temple+1.31f*sm(.68,.87,c);
   edge+=.41f*sinf(3*q+.3f)*s-.44f*gauss(s/.14f)*sm(0,1,c)+.067f*sinf(23*q)+.062f*sinf(31*q);
   edge-=3.31f*gauss((c-.29f)/.107f);
   float y=mix(edge,11.992f,v);
   Row b=slice(y);
   float pad=.259f+.31f*sm(.0,.4,v)+ext;
   // Tuck the older guest's hair under the crown and keep the brim clear.
   if(elder)pad-=1.08f*sm(4.66f,5.49f,y);
   return a({(b.w+pad)*s,jy(y)+(.53f+ext)*v,front(b,b.w*s,y,c)+pad*c});
  };
  ball(a.at({0,11.84f,-.93f}),{2.73f,.75f,2.81f},dark,28);
  patch(144,37,dark,[&](float u,float v){return point(u*TAU,v,0);},true);
  int n=near?837:201;
  for(int i=0;i<n;i++){
   float q=TAU*randomf();
   float ext=.142f*randomf();
   float shift=.078f*sinf(q)+.023f*jitter();
   V b=point(q,-.029f*randomf(),-.174f);
   V c=point(q+shift,.16,.219f+ext);
   V d=point(q+shift*2,.49f,.88f+ext);
   V f=point(q+shift*1.7f,.72f,.43f+ext);
   wisp(b,c,d,f,.023f+.024f*randomf(),strandColour(),6,{sinf(q),.18f,cosf(q)});
  }
  // Soft tapered locks at the temples.
  for(float m:{-1.f,1.f}){
   for(int i=0;i<(near?161:43);i++){
    float k=randomf(),j=jitter();
    float q=m*(1.141f+.25f*k+.039f*j);
    V b=point(q,.34f,.143f);
    V c=point(q+.023f*m,.17f,.23f);
    V d=point(q-.043f*m,.081f,.21f);
    float y=-1.49f-1.97f*k+.43f*j;
    V f=point(q-.058f*m,0,.07f)+a.dir({-.22f*m,y+.79f,.19f});
    wisp(b,c,d,f,near?.032f:.056f,strandColour(elder?.17f:.03f),7,{m*.77f,.02f,.45f});
   }
  }
  if(near&&!elder){
   // Short baby hairs and broken edges in the hairline.
   for(int i=0;i<441;i++){
    float q=jitter()*1.57f;
    float k=sinf(q)*.047f;
    V b=point(q,-.009f-.021f*randomf(),-.145f);
    V c=point(q+k*.31f,.006f,.113f);
    V d=point(q+k*.86f,.075f,.157f);
    V f=point(q+k,.18f,.031f);
    wisp(b,c,d,f,.017f+.011f*randomf(),strandColour(.03f),4,{sinf(q),.12f,cosf(q)});
   }
  }
  if(elder){
   Material cloth={0x232632,SILK};
   lathe(a,{{5.21,8.11,9.36,-.64},{5.53,8.47,9.97,-.67},{6.3,8.42,9.84,-.66},{11,7.77,8.61,-1.19},{14.7,6.8,7.12,-1.74},{15.23,6.51,6.51,-1.71},{15.6,.1,.09,-1.63}},cloth,76,6,.099f);
   for(float h:{5.41f,5.69f,6.21f,6.48f,7.56f}){
    float t=sm(6.24f,7.82f,h);
    loop(a.at({0,h,-.65f-.23f*t}),8.52f-.39f*t,9.947f-.45f*t,.085f,h==6.21f?Material{0x835d32,GOLD}:dark);
   }
   ball(a.at({0,6.71,9.16}),{.62,.77,.21},{0x977752,GOLD});
   ball(a.at({0,6.74,9.37}),{.46,.58,.146},{0x557464,GLAZE});
   for(float m:{-.87f,.87f}){
    patch(29,9,cloth,[&](float u,float v){
     V p=bez({5*m,7,-8},{9.22f*m,4,-9},{9*m,-9,-13},{12*m,-21,-17},u);
     return a(p+V{m*(v-.5f)*2.51f,.11f*v,.3f*sinf(v*5+u*2)+sinf(T*2+u*6)*u});
    });
   }
  }else{
   for(int i=0;i<(kid?2:1);i++){
    Axis b=a.at({kid?float(2*i-1)*5.45f:0.f,kid?11.31f:12.92f,-3.79f},.37f).scaled(kid?.81f:.97f);
    lathe(b,{{-3.28,1.5,1.6},{-2.3,3.34,3.84},{-1.33,3.75,3.99},{.29,4.07,4.15},{1.94,3.76,3.84},{3.22,2.07,2.57},{3.44,.08,.08}},dark,46,5,.139f);
    for(int j=0;j<(near?133:47);j++){
     float y=-1.93f+5.03f*randomf(),s=j%2?1.f:-1.f;
     float w=3.99f-.34f*sq(y*.71f);
     V z=b({w*s,y+.37f,-.34f});
     wisp(z,b({4.54f*s,y+.62f,5}),b({-4.24f*s,y-.74f,5.71f}),b({-w*s,y+.18f,-.33}),.047f,strandColour(),8);
    }
    for(int j=0;j<3;j++)loop(b.at({0,-1.51f+.32f*j,0},0,.053f*j),3.96,4.23,.219f,{kid?0x762217:0x51382a,SILK});
    if(!kid){
     bar(b({-7.11f,-.38f,0}),b({5.27f,.57f,0}),.143f,{0x947348,GOLD});
     ball(b.at({5.27f,.57f,0}),{.79,.37,.45},{0x74917e,GLAZE},20);
    }
   }
  }
 }
 void draw(){
  V rel=a.p-lens.eye;float f=dot(rel,lens.f),s=lens.param.y/max(1.f,f);
  float r=dot(rel,lens.r)*s,u=dot(rel,lens.u)*s;
  if(f<0||abs(r)>.5f+19*s||abs(u)>.282f+24*s)return;
  kid=id==2;elder=id==1;
  near=kid ? (T>=50&&T<52.25f) : (T>=52.25f&&T<58.333f) || (T>=63.25f&&T<67.25f);
#ifdef PAVILION_DETAIL
  near=true;
#endif
  ran=71329u+id*3271u;
  talk=sat(e.open);glee=clamp(e.smile,-.14f,1.14f);
  cheek=clamp(e.cheek,0.f,1.2f);
  if(kid){
   a=a.at(O,0,-.081f*sm(49.61f,50.59f,T)*(1-sm(52.11f,53.14f,T)),0);
   glee=sat(glee+.16f*sm(50.03f,51.31f,T)*(1-sm(52.05f,52.78f,T)));
   cheek=glee;
  }
  vertical=kid?.869f:elder?1.013f:.983f;
  wide=kid?1.028f:elder?1.042f:1.002f;
  tone=rgb(kid?0xda9774:elder?0xae7357:0xc48868);
  skull();ear(-1);ear(1);eyes(-1);eyes(1);mouth();beard();hair();
 }
};
