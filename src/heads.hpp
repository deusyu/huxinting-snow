// Head space in cm, +Z out of face, Y=0 near the canthi. Shared deformation
// field on the skull and soft tissues keeps lids, lips and beard attached.
struct Acting{
 float smile=0,brow=0,open=0,round=0,blink=0,gaze=0,up=0;
 float cheek=0,skew=0,arch=0,squint=0;
};
struct Face{
#ifdef DYNAMIC_IRIS
 // The portable renderer samples one sitter at a time. Keep its moving
 // skin folds on the same clock as the skinned lids, cheeks and jaw.
 inline static int sitter=0;
 inline static float muscles[4]{};
#endif
 Axis a; int id; Acting e;
 bool kid,elder,near; float talk,glee,vertical,wide,cheek;
 // A unilateral corner pull carries a smaller amount of the malar fat
 // pad with it. Orbicularis is a separate channel, even during speech.
 float raised(float m)const{return cheek+.172f*m*e.skew;}
 float corner(float m)const{return glee+.24f*m*e.skew;}
 float outerBrow(float m)const{return e.brow+.42f*m*e.arch;}
 float archLine(float u,float m)const{
  float brow=outerBrow(m);
  // The child's brow follows a low, soft arc. The adults have distinct
  // lateral peaks and lift the inner third when they recognise the visitor.
  float arch=sin(PI*u);
  if(kid)return 2.16f+.51f*arch-1.79f*u+.33f*brow+.033f*m;
  float tail=sm(.675f,1.026f,u);
  float lift=(elder?.61f:.68f)*brow*(1.04f+.11f*arch-.41f*u);
  // Keep the inside soft while the tapered tail angles out of the orbit.
  float angle=(elder?.493f:.676f)*u+(elder?.19f:.121f)*arch;
  return (elder?1.153f:1.166f)+angle+lift+.031f*m+.241f*cheek*(1-u)+
     .082f*gauss((u-.689f)/.226f)-(elder?.367f:.287f)*tail+.073f*cheek*arch;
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
   {.04,6.59,6.48},{2.88,9.18,3.72},{4.16,9.47,-.82},{5.12,9.33,-3.17},
   {5.76,9.25,-4.76},{6.20,9.36,-6.01},{6.52,9.39,-7.18},{6.74,9.28,-8.39},
   {6.92,9.12,-9.15},{7.08,9.04,-9.69},{7.12,8.97,-10.14},{7.13,8.89,-10.45},
   {7.21,8.88,-10.68},{7.32,8.95,-10.74},{7.39,8.88,-10.66},{7.44,8.71,-10.43},
   {7.48,8.47,-10.13},{7.36,8.16,-9.73},{7.16,7.62,-9.11},{6.74,6.86,-8.24},
   {6.06,5.87,-7.16},{5.02,4.59,-5.78},{3.55,2.87,-4.32},{.04,-.84,-1.11}
  };
  float q=clamp(y+11.f,.001f,22.999f);int i=int(q);float t=q-i;
  auto f=[&](float Row::*v){
   float b=rows[max(0,i-1)].*v,c=rows[i].*v,d=rows[i+1].*v,r=rows[min(i+2,23)].*v;
   return c+.5f*t*((d-b)+t*((2*b-5*c+4*d-r)+t*(3*(c-d)+r-b)));
  };
  float w=f(&Row::w)*wide;
  // Elliptical cap at the mandible. A cubic ending at zero radius
  // puts a visible spike beneath the chin, especially in three-quarter view.
  if(q<1)w+=(sqrtf(q)-q)*(elder?3.83f:3.49f)*sq(1-.37f*q);
  // A tapered mandibular angle and a narrow chin under a broad zygoma.
  // The elder has a longer ramus. The child retains a full cheek pad.
  float jaw=sm(-.77f,-10.7f,y);
  w*=1+(kid?-.067f:elder?-.128f:-.239f)*jaw;
  w+=(kid?.34f:elder?.036f:-.121f)*gauss((y+2.75f)/2.45f);
  w+=(kid?.13f:elder?.163f:-.039f)*gauss((y+7.05f)/1.58f);
  float face=f(&Row::front)-(.275f*talk+(kid?.39f:0))*sm(-5,-9,y);
  if(!kid)face+=.15f*gauss((y+9.43f)/1.59f);
  return {w,face,f(&Row::back)};
 }
 float jy(float y){
  // Rotate about the jaw instead of squashing the chin into a flat end.
  float jaw=(kid?.61f:elder?.501f:.622f)*sm(-5.1f,-9.64f,y);
  return y*(y<0?vertical:1)+jaw-(.802f*talk+.071f*glee)*sm(-5.11f,-8.5f,y);
 }
 float nose(float X,float y){
  float x=abs(X+.013f*sinf(y*.84f));
  float shaft=(elder?.867f:.742f)+.19f*sm(-1.47f,1.8f,y);
  float bridge=(elder?1.626f:1.415f)*g(x/shaft,(y+1.59f)/2.54f)
     +.244f*g(x/1.39f,(y-.38f)/3.4f);
  float flare=.051f*cheek+.032f*talk;
  float tip=(elder?1.209f:1.087f)*g(x/(elder?.968f:.875f),(y+(elder?2.968f:2.855f)+.072f*talk-.036f*cheek)/.794f);
  float wing=(elder?.811f:.676f)*g((x-1.097f-flare)/.51f,(y+3.137f-.086f*cheek)/.551f);
  float col=.524f*g(x/.415f,(y+3.532f)/.42f);
  float rim=.159f*g((x-.841f)/.437f,(y+3.552f-x*.116f)/.176f);
  return (bridge+tip+wing+col-rim)*(kid?.52f:1.f);
 }
 // One pair of moving anchors for the vermilion, dimples and cheek pads.
 float mouthLevel()const{return kid?-5.34f:elder?-5.84f:-5.73f;}
 float spread(float side)const{
  return (kid?1.947f:elder?2.341f:2.178f)+.545f*corner(side)-.754f*e.round-.075f*talk;
 }
 float commissure(float side)const{
  float pull=corner(side)*(1-.74f*e.round);
  return mouthLevel()+(kid?.558f:elder?.761f:.789f)*pull+
         (.1f*e.skew+(elder?-.033f:.031f)*glee)*side-.079f*talk+(kid?.135f:-.039f);
 }
 float depth(float X,float y){
  float x=abs(X),side=X<0?-1:1;
  float c=.10f*g((x-5)/2.74f,(y+2)/3)*side;
  const float lift=raised(side),pull=corner(side),brow=outerBrow(side);
  float cheekY=y+2.451f+.061f*side-.93f*lift;
  // Orbital arch, tear trough, high cheekbone, oblique zygomaticus.
  c+=(kid?.175f:elder?.451f:.383f)*g((x-2.72f)/2.61f,(y-1.95f-.32f*brow)/.99f)
    +.26f*g((x-1.08f)/1.53f,(y-1.44f)/1.32f);
  c-=(kid?.204f:elder?.656f:.519f)*g((x-3.14f)/2.05f,(y-.27f-.04f*side)/1.08f);
  c-=(kid?.22f:.39f)*g((x-5.89f)/1.10f,(y-1.17f)/2.32f);
  c+=((elder?.391f:.28f)+.267f*lift)*g((x-4.27f-.125f*pull)/2.11f,cheekY/1.66f);
  c+=((kid?.331f:.165f)+.289f*lift)*g((x-3.51f-.234f*pull)/1.974f,(cheekY+1.193f)/1.622f);
  float bag=y+1.11f-.294f*lift-.223f*sq(x-3.62f);
  c-=(kid?.015f:elder?.051f:.028f)*g((x-3.36f)/1.74f,bag/.28f);
  c+=(.051f+.074f*lift)*g((x-3.81f)/1.71f,(bag-.39f)/.349f);
  c-=(kid?.013f:elder?.259f:.126f)*g((x-5.43f)/1.31f,(y+4.89f)/1.49f);
  c+=(kid?.11f:elder?.14f:.046f)*g((x-5.07f)/1.83f,(y+6.44f)/1.54f);
  float cx=spread(side),cy=commissure(side);
  float dx=x-cx,dy=y-cy;
  // As the smile broadens the cheek slides up and out from the corner.
  // The fold curls around the lip and softens again before the chin.
  float f=sm(-3.02f,cy-.28f,y);
  float fold=x-mix(1.46f+.07f*lift,cx+.39f,f)-.31f*sinf(PI*f);
  float tension=lift*.57f+.43f*pull;
  float envelope=sm(-2.72f,-3.51f,y)*sm(-1.06f,.43f,dy);
  c-=(kid?.014f:(elder?.033f:.018f)+.053f*tension)*envelope*gauss(fold/.28f);
  c+=(kid?.019f:.042f+.083f*tension)*envelope*gauss((fold-.545f)/.746f);
  c+=nose(X,y);
  // The philtrum shortens above a raised lip. The chin pad rolls
  // beneath the lower lip as the jaw opens.
  c+=.081f*g((x-.38f-.114f*(-y-4.52f))/.199f,(y+4.66f-.143f*glee)/.565f);
  c+=(.297f+.112f*e.round)*g(x/2.136f,(y+5.614f)/1.306f);
  c-=.176f*g(x/1.557f,(y+6.84f+.458f*talk-.126f*glee)/.396f);
  c+=.272f*g(x/2.013f,(y+8.45f)/1.23f);
  c-=(.084f+.15f*pull)*g(dx/.431f,(dy+.006f)/.412f);
  c+=(.034f+.091f*pull)*g((dx-.158f)/.531f,(dy+.46f)/.461f);
  if(!kid){
   c-=(elder?.114f:.081f)*lift*g((dx-.414f+.043f*dy)/.241f,(dy-.064f)/.337f);
   c-=.056f*lift*g((dx-.89f)/.418f,(dy-.36f)/.527f);
   // Creases fan out from the lateral canthus as the cheek bunches up.
   if(x>4.48f&&y<1.16f&&y>-1.94f){
    float u=x-4.48f,l=y-.149f-.054f*side-.17f*lift;
    float extent=sm(0,.47,u)*sm(1.62,.75,u);
    c-=(.003f+.012f*lift)*extent*(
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
  float plane=.28f+.224f*sm(4,-3,y)-.244f*sm(-5,-9,y);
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
  // Keep pigment attached to the skin. Mobile shadows (brows, cheeks,
  // mouth corners) belong to the live expression in the fragment shader.
  float blush=.162f*g((X-4.34f)/2.09f,(y+2.09f)/1.51f)+.108f*g(x/1.42f,(y+2.891f)/.94f);
  V base=mix(tone,rgb(0xd45c57),blush);
  base=mix(base,rgb(0x87524c),.274f*g((X-3.14f)/2.07f,(y-.63f)/1.48f));
  base=mix(base,rgb(0xa35b56),.178f*g((X-3.08f)/1.86f,(y+.81f)/.542f));
  base=mix(base,rgb(0x924644),.13f*g((X-1.49f)/.619f,(y+1.41f)/1.72f));
  float dim=.14f*g(x/1.97f,(y+3.71f)/.39f)+.074f*g(x/2.13f,(y+7.07f)/.46f);
  dim+=.163f*sm(3.8,7.3,y)+.193f*sm(-6.3,-10,y);
  dim+=.088f*g((X-3.17f)/2.18f,(y-1.86f)/.87f);
  dim+=.138f*g((X-1.556f+.32f*sq(y+3.08f))/.199f,(y+3.10f)/.49f);
  dim+=.053f*g(x/.235f,(y+4.43f)/.589f);
  dim-=.038f*g((X-1.13f)/.36f,(y+2.99f)/.263f);
  dim+=.344f*g((X-.787f)/.45f,(y+3.44f-X*.044f)/.162f);
  if(elder){
   float hair=sm(-5.63,-9.12,y)*sm(1.05,4.67,X)+sm(5.6,7.3,X)*sm(2,-1,y);
   base=mix(base,rgb(0x61524e),.199f*hair);
   dim+=.051f*g(x/3.53f,(y+8.94f)/1.54f);
  }
  return base*(1-dim+.003f*sinf(9*x+3*y)+.002f*sinf(x*4-7*y));
 }
 void skull(){
  int nu=near?270:120,nv=near?204:88;U start=vert.size();
  // More azimuth samples on the front for eyelids and narrow nasal creases.
  patch(nu,nv,{tone,SKIN},[&](float u,float v){
   float y=-11+23*v,angle=TAU*u-1.06f*sinf(TAU*u)*.61f,x;
   Row b=slice(y);float ct=cosf(angle);x=b.w*sinf(angle);
   // Advect pigment and fine relief up the cheek with the zygomaticus.
   // Re-evaluate the surface at the displaced point so the smile cannot
   // leave a gap at the lip or push the skin through the lower lid.
   if(ct>.12f && y<1 && y>-9){
    float m=x<0?-1:1;
    float tissue=sm(.12f,.56f,ct)*sm(1,-.93f,y)*sm(-9,-6.36f,y);
    float pad=raised(m)*g((abs(x)-3.91f)/1.89f,(y+3.18f)/2.29f);
    float pull=corner(m)*g((abs(x)-2.62f)/1.43f,(y+5.43f)/1.311f);
    x+=m*tissue*(.12f*pad+.31f*pull);
    y+=tissue*(.406f*pad+.369f*pull);
    b=slice(y);
    ct=sqrtf(max(0.f,1-sq(x/b.w)));
   }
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
   patch(19,8,{0x5a322d,SKIN},[&](float u,float v){
    float k=2*u-1;
    return pt((.798f+.309f*k)*m,-3.437f+.139f*k+.038f*(1-k*k)+sqrtf(max(0.f,1-k*k))*(v-.5f)*.111f,.036f);
   });
  }
 }
 void ear(float m){
  Axis b=a.at({7.03f*m,-1.07f,-.15f},.83f*m,.13f,-.21f*m).scaled(kid?.84f:.915f);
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
  float half=kid?1.82f:elder?1.682f:1.74f,center=kid?3.074f:elder?3.115f:3.086f;
  float y0=(kid?-.498f:.066f)+.026f*m;
  float brow=outerBrow(m),joy=raised(m);
  float pinch=joy+.47f*e.squint;
  float lower=sm(-.023f,-.321f,e.up);
  // The lower lid rises with the apple of the cheek. Relax the outer
  // third of the upper lid for a smile and the inner third on a blink.
  float lift=(1-sat(e.blink))*(kid?1.355f:elder?1.079f:1.149f)*
    clamp(1-.169f*lower-(kid?.18f:elder?.236f:.235f)*pinch-.121f*e.squint+.107f*brow-.017f*m+.037f*e.skew*m,.472f,1.227f);
  float dx=m*clamp(kid?1.06f*e.gaze:1.022f*e.gaze,-.683f,.683f)-.067f;
  float dy=kid?.11f+.813f*e.up:.127f+.041f*joy+clamp(e.up,-.292f,.259f);
  auto x=[&](float p){return m*(center+half*p);};
  auto low=[&](float p){
   float belly=powf(max(.00001f,1-p*p),.889f);
   float tilt=(kid?-.021f:elder?.088f:.137f)+.043f*joy;
   float rim=(kid?.59f:elder?.473f:.491f)-.126f*pinch+.038f*lift-.059f*e.blink-.057f*dy;
   float curl=.21f*pinch*gauss((p-.035f)/.729f)+.076f*gauss((p+.79f)/.217f)-.076f*gauss((p-.36f)/.47f);
   float margin=y0+tilt*p+.038f*joy-.028f*e.squint;
   float open=belly*(curl-rim*(1+.16f*p))-.047f*gauss((p+.929f)/.125f);
   // The same lashes describe a low arc during a quiet blink and an
   // inverted arc when the cheeks push the lids together in a laugh.
   float shut=belly*(-.34f+.623f*sat(joy+.19f*e.squint)-.041f*p);
   return margin+mix(open,shut,sm(.19f,.98f,e.blink));
  };
  auto top=[&](float p){
   float taper=powf(max(.00001f,1-p*p),kid?.739f:.856f);
   float inner=(kid?.076f:.118f)*gauss((p+.799f)/.233f);
   return low(p)+lift*taper*(1.006f-.059f*p+.075f*p*p-inner+.069f*gauss((p-.337f)/.428f));
  };
  auto globe=[&](float p,float y){
   float height=y-y0-.159f;
   return .072f+.302f*(1-p*p)*(.94f+.06f*p)-.136f*height*height;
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
    float r=sqrtf(xx*xx+yy*yy)/(kid?.915f:elder?.692f:.729f);
#ifdef DYNAMIC_IRIS
    // Only R streams with the performance. G and B stay fixed to the eye
    // surface and carry canthus position and height between the two lids.
    vert[i].color={min(1.f,.57f*r),.5f*(p+1),v};
#else
    float grain=sinf(atan2f(yy,xx)*41+sin(57*xx)*.82f);
    V col=mix(rgb(0x764321),rgb(0x2c201e),.51f+.69f*yy+.16f*grain);
    col=mix(rgb(0x0d0f14),col,sm(.46,.54,r)*sm(1.,.81,r));
    V white=mix(rgb(0x995858),rgb(0xe6dbd0),.91f*sm(-1,-.63,p));
    col=mix(col,white,sm(.975,1.036,r));
    col=col*(1.02f-.305f*p*p-.309f*sm(.46,1,v));
    col+=V{.142,.16,.179}*gauss((yy-.178f)/.105f)*gauss((xx+.048f)/.47f);
    col+=V{.106,.09,.078}*gauss((v-.054f)/.054f);
    vert[i].color=col;
#endif
   }
   // The catchlights follow the corneal reflection halfway towards the
   // new target. Fade at either lid instead of sticking to the lash line.
   auto glint=[&](float xoff,float yoff,float radius,int c){
    float p=(.836f*dx+xoff*m)/half,yy=y0+.883f*dy+yoff;
    float r=radius*sm(.008f,radius+.031f,min(yy-low(p),top(p)-yy));
    if(r>.005f)orb(pt(x(p),yy,globe(p,yy)+.028f),V{1,.81,.64}*r,{c,GLOW},10);
   };
   float side=elder?-1.f:1.f;
   glint(.231f*side,.104f,.081f,0xffdeb8);
   glint(-.251f*side,-.117f,.039f,0x92b3cc);
  }
  for(int d:{-1,1}){
   bool up=d>0;
   int n=near?54:22,k=near?16:7;U st=vert.size();
   auto lid=[&](float p,float v,float add=0){
    float y=up?top(p):low(p),shape=powf(max(.0001f,1-p*p),.53f);
    float h=(up?(1.055f-.17f*lift):.863f)+.082f*p;
    float z=globe(p,y)+.023f;
    z=z*sq(1-v)+shape*(.126f*gauss((v-.203f)/.215f)+.066f*gauss((v-.602f)/.231f));
    if(up)z-=shape*(elder?.051f:.047f)*(1-.69f*e.blink)*sm(-.93f,-.16f,p)*gauss((v-.422f-.128f*p)/.096f);
    else z+=shape*((.038f+.042f*joy)*gauss((v-.324f)/.29f)-.019f*gauss((v-.675f)/.166f));
    return pt(x(p),y+d*(shape*h+.031f)*v,z+add);
   };
   patch(n,k,{tone,SKIN},[&](float u,float v){return lid(2*u-1,v);});
   for(U i=st;i<vert.size();i++){
    float v=float((i-st)/(n+1))/k,p=2*float((i-st)%(n+1))/n-1;
    float edge=up?top(p):low(p);
    V base=colour(x(p),edge+v*d*.67f);
    float foldShade=up?(kid?.131f:elder?.267f:.277f)*sm(-.927f,-.21f,p):.071f;
    float shadow=foldShade*gauss((v-.423f-.128f*p)/.093f)+(up?.399f:.09f)*gauss(v/.092f);
    if(!up){
     shadow+=(.06f+.067f*joy)*gauss((v-.696f)/.171f)+.089f*gauss((v-.18f)/.181f);
     base=base*mix(V{.91f,.986f,1.026f},V{1,1,1},sm(.12f,.54f,v));
    }
    vert[i].color=mix(base,rgb(0x9c534b),.41f*sm(-.51f,-.98f,p)*(1-v))*(1.-shadow);
   }
   sweep([&](float u){return lid(u*2-1,0,.013f);},[&](float u){return (.005f+(up?.081f:.006f)*sinf(PI*u)*sm(0,.285f,u)*(.56f+1.14f*u));},up?dark:Material{0x9a6057,SKIN},38,5);
   if(!up){
    // The lower waterline and the small mound of the inner corner are
    // attached to the lid surface, including while the eye is closed.
    sweep([&](float u){return lid(-.77f+1.514f*u,.065f,.028f);},[&](float u){
     return (.005f+.028f*sinf(PI*u))*(.14f+.86f*lift);
    },Material{0xbc7569,SKIN},36,5);
    patch(11,5,{0x995449,SKIN},[&](float u,float v){
     float p=-.984f+.319f*u;
     float rise=(.583f-.518f*u)*v;
     float y=mix(low(p),top(p),rise);
     return pt(x(p),y,globe(p,y)+.024f+.035f*sinf(PI*v)*sinf(PI*u)*lift);
    });
   }
   if(up&&near)for(int i=0;i<41;i++){
    float p=-.72f+i*.041f;
    V l=lid(p,0,.044f);
    wisp(l,l+a.dir({.044f*m,.013f,.08f}),l+a.dir({.118f*m,.052f,.134f}),l+a.dir({m*.163f,.099f+.041f*jitter(),.159f+.047f*jitter()}),.018f,umber.c,3);
   }
  }
  // Curved brow with hundreds of individual, irregular, swept hairs.
  auto browRoot=[&](float u,float w,float z){
   float x=m*((kid?1.21f:.884f)+(kid?4.34f:5.11f)*u);
   float y=archLine(u,m);
   y+=w*((kid?.213f:elder?.381f:.326f)-.079f*u)*sm(1.069f,.618f,u);
   return pt(x,y,z);
  };
  // A feathered base follows the brow instead of being baked into
  // the forehead. Fine hairs break the top edge even at grazing angles.
  U start=vert.size();
  patch(42,8,{0x402b29,SKIN},[&](float u,float v){
   return browRoot(u,1.049f*(v*2-1),.008f+.027f*sinf(PI*v));
  });
  for(U i=start;i<vert.size();++i){
   float t=float((i-start)%43)/42,v=float((i-start)/43)/8;
   float core=sm(.012f,.209f,t)*sm(1.016f,.896f,t)*sm(0,.254f,v)*sm(1,.658f,v);
   V skin=colour(m*(.88f+5.11f*t),archLine(t,m));
   vert[i].color=mix(skin,rgb(kid?0x512b29:0x241c20),core*(kid?.68f:.963f));
  }
  int n=near?(kid?174:358):71;
  for(int i=0;i<n;i++){
   float t=randomf()*.972f-.034f,v=jitter(),l=.043f+randomf()*.154f;
   float base=sm(-.055f,.22f,t);
   if(!kid)t+=.047f*sq(v)*(1-base);
   float u=min(1.03f,t+l*(.68f+.36f*randomf()));
   float k=sm(.0,.38,t);
   float w=v*(.31f+.64f*k)+.81f*(1-k)+.12f*jitter();
   V b=browRoot(t,v,.028f),c=browRoot(mix(t,u,.37f),mix(v,w,.68f),.107f);
   V d=browRoot(mix(t,u,.71f),w+.071f,.117f),f=browRoot(u,w+jitter()*.21f,.067f);
   float rootFade=kid?.305f+.393f*base:.316f+.684f*base;
   wisp(b,c,d,f,(near?.024f:.05f)*rootFade*(1-.37f*t)*(.66f+randomf()*.71f),
        strandColour()+tone*(kid?.123f:.019f+.206f*(1-base)),4);
  }
 }
 // Upper lip rolls off the incisors. The lower lip follows the jaw.
 // The arch is restrained at the corners even in the widest laugh.
 float lipEdge(float p,bool upper){
  float t=abs(p),side=p<0?-1.f:1.f;
  float grin=glee*(1-.77f*e.round);
  float pull=sm(.296f,1.085f,t);
  float bow=-.071f*gauss(t/.174f)+.046f*gauss((t-.298f)/.154f);
  float mid=mouthLevel()+.021f*grin+bow*(1-.554f*grin);
  float seam=mix(mid,commissure(side),pull)+.051f*grin*t*t;
  seam+=.113f*e.skew*p*(1-t*t)-.062f*gauss((t-.956f)/.092f);
  float breadth=powf(max(0.f,1-p*p),.749f+.89f*e.round-.205f*grin);
  float shape=breadth*(1-.496f*sm(.537f,.941f,t));
  float rise=.024f+.158f*talk+.312f*grin*grin;
  float drop=.023f+.979f*talk-.094f*grin*grin;
  // Both edges move towards the faster cheek. Keep a soft central
  // cushion on the lower lip and two small peaks on the upper.
  float pad=upper?.072f*grin*gauss((t-.43f)/.218f):.041f*grin*gauss(t/.281f);
  return seam+shape*((upper?rise:-drop)*(1+.144f*e.skew*p)+pad*talk);
 }
 void mouth(){
  auto span=[&](float p){return spread(p<0?-1:1);};
  auto inset=[&](float p){return (1-.994f*sm(.57f,1.f,abs(p)))*(.045f+.083f*e.round);};
  const int nx=72,ny=14;
  U st=vert.size();
  patch(nx,ny,{0x381716,MATTE},[&](float u,float v){
   float p=2*u-1, y=mix(lipEdge(p,false),lipEdge(p,true),v);
   return pt(p*span(p),y,.021f+inset(p)*(.37f+.27f*sq(2*v-1)));
  });
#ifdef DYNAMIC_IRIS
  for(U i=st;i<vert.size();i++){
   U j=i-st;
   vert[i].color={0,float(j%(nx+1))/nx,float(j/(nx+1))/ny};
  }
#endif
  // Each incisor and canine has a fixed seat in head space. Clip
  // against the moving lips, including the frame of full occlusion.
  // A hidden tooth collapses to a strip to preserve the vertex count.
  const float stations[]={.0f,.793f,1.464f,2.092f,2.621f};
  const int nu=16,nv=7;
  for(float side:{-1.f,1.f})for(int k=0;k<4;k++){
   U start=vert.size();
   patch(nu,nv,{0xd9ccbe,MATTE},[&](float u,float v){
    float s=side<0?1-u:u;
    float x=.024f+side*mix(stations[k],stations[k+1],s)*(elder?1.044f:.997f);
    float p=clamp(x/span(x),-.951f,.951f);
    float crown=1-sq(2*s-1);
    float tip=(k==1?.054f:k==2?.028f:k==3?.103f:0);
    float gum=mouthLevel()-.047f+tip+.029f*x*x+.011f*side
        +(.049f+(k==2?.023f:0))*powf(1-crown,6.f);
    // Invert the soft-tissue jaw offset at the incisal edge.
    float target=jy(gum)+(.802f*talk+.071f*glee)*sm(-5.11f,-8.5f,gum);
    for(int j=0;j<3;j++)gum+=(target-jy(gum))/vertical;
    float hi=lipEdge(p,true),lo=lipEdge(p,false);
    float cut=clamp(gum,lo+.01f*(hi-lo),hi);
    float length=(hi-cut)*sm(.871f,.511f,abs(p))*(1-.904f*e.round)*sm(.092f,.288f,hi-lo);
    float y=hi-length*v;
    float arch=(1-.73f*sq(p))*(.076f+.031f*crown+.014f*sinf(PI*v));
    return pt(span(p)*p,y,.033f+inset(p)*.681f+arch);
   });
#ifdef DYNAMIC_IRIS
   for(U i=start;i<vert.size();i++){
    U j=i-start;
    vert[i].color={1,float(j%(nu+1))/nu,float(j/(nu+1))/nv};
   }
#endif
  }
  for(int s:{-1,1}){
   bool upper=s>0;
   st=vert.size();
   patch(nx,ny,{tone,SKIN},[&](float u,float v){
    float p=2*u-1,t=abs(p),grin=glee*(1-.623f*e.round);
    float arch=.056f+.944f*powf(max(.0001f,1-p*p),.569f);
    float contour=upper?.698f+.131f*gauss((t-.291f)/.17f)-.089f*gauss(p/.17f):
                        .784f-.137f*t+.041f*gauss((t-.37f)/.263f);
    float tissue=arch*(1-.254f*sm(.59f,.978f,t))*(1-.202f*grin+.084f*e.round);
    float y=lipEdge(p,upper)+s*tissue*contour*v;
    float tubercle=upper?.086f*gauss(p/.25f):.052f*gauss((t-.312f)/.264f);
    float volume=(upper?.212f:.301f)+tubercle+.29f*e.round-.06f*grin;
    float roll=upper?.316f-.066f*grin:.294f+.126f*talk;
    float z=volume*gauss((v-roll)/(upper?.386f:.419f))+.114f*sq(1-v);
    z+=.016f*gauss((v-.68f)/.184f)*sm(.83f,.45f,t);
    // Turn the edges into the cheeks instead of ending in a point.
    float x=p*(span(p)+.049f*sinf(PI*v)*sm(.49f,.96f,t));
    float cornerPad=.036f*gauss((t-.901f)/.142f)*gauss((v-.432f)/.28f);
    return pt(x,y,.011f+(tissue*z+cornerPad)*sm(1,.744f,v)*sm(1,.909f,t));
   });
   for(U i=st;i<vert.size();i++){
    U j=i-st;
    float p=2*float(j%(nx+1))/nx-1,v=float(j/(nx+1))/ny;
    V shade=upper?rgb(elder?0x955649:0xa05854):rgb(elder?0xbf8070:0xd18479);
    float fade=max(sm(.263f,.934f,v),sm(.535f,1.02f,abs(p))*.867f);
    V skin=colour(span(p)*p,lipEdge(p,upper)+s*v*.69f);
    vert[i].color=mix(shade,skin,fade)*(1-.079f*sq(p)-.22f*gauss(v/.142f));
   }
  }
 }
#include "coiffure.hpp"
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
   a=a.at(O,0,-.18f*sm(49.61f,50.59f,T)*(1-sm(52.11f,53.14f,T)),0);
   glee=sat(glee+.482f*sm(50.03f,51.31f,T)*(1-sm(52.05f,52.78f,T)));
   cheek=glee;
  }
#ifdef DYNAMIC_IRIS
  sitter=id+1;
  muscles[0]=cheek+.29f*e.squint;
  muscles[1]=glee;
  muscles[2]=talk;
  muscles[3]=e.brow;
#endif
  vertical=kid?.838f:elder?.963f:.942f;
  wide=kid?1.017f:elder?.993f:.981f;
  tone=rgb(kid?0xe5b198:elder?0xce977e:0xe4b39b);
  skull();ear(-1);ear(1);eyes(-1);eyes(1);mouth();beard();hair();
 }
};
