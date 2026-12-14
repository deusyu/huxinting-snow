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
 float raised(float m)const{return cheek+.103f*m*e.skew;}
 float corner(float m)const{return glee+.16f*m*e.skew;}
 float outerBrow(float m)const{return e.brow+.42f*m*e.arch;}
 float archLine(float u,float m)const{
  float brow=outerBrow(m);
  // The child's brow follows a low, soft arc. The adults have distinct
  // lateral peaks and lift the inner third when they recognise the visitor.
  float arch=sin(PI*u);
  if(kid)return 1.958f+.547f*arch-1.821f*u+.204f*brow+.04f*m;
  float slope=elder?.154f:.449f;
  float lift=(elder?.55f:.623f)*brow*(.87f+.29f*arch-.156f*u);
  float peak=(elder?1.326f:1.158f)+slope*u+lift+.02f*m;
  float bend=(elder?.216f:.139f)*expf(-sq((u-.72f)/.22f));
  return peak+.19f*arch+bend-.176f*sm(.723f,1.048f,u)+.063f*cheek*arch;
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
   {.06,7.75,7.66},{3.15,9.135,3.78},{4.47,9.32,-.82},{5.38,9.20,-3.17},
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
  float w=f(&Row::w)*wide;
  // A tapered mandibular angle and a narrow chin under a broad zygoma.
  // The elder has a longer ramus. The child retains a full cheek pad.
  float jaw=sm(-1,-10.6f,y);
  w*=1+(kid?-.113f:elder?-.139f:-.277f)*jaw;
  w+=(kid?.39f:elder?.076f:.033f)*gauss((y+2.51f)/2.26f);
  w+=(kid?.031f:elder?-.097f:-.136f)*gauss((y+7.54f)/1.51f);
  float face=f(&Row::front)-(.29f*talk+(kid?.38f:0))*sm(-5,-9,y);
  if(!kid)face+=.16f*gauss((y+9.11f)/1.19f);
  return {w,face,f(&Row::back)};
 }
 float jy(float y){
  // Preserve space for the philtrum and shorten the younger sitter's chin.
  float jaw=kid?.244f:elder?.116f:.872f;
  return y*(y<0?vertical:1)+jaw*sm(-6.52f,-11.81f,y)+.207f*sq(sat(-10.f-y))-.88f*talk*sm(-5.25,-8.42,y);
 }
 float nose(float X,float y){
  float x=abs(X+.024f*sinf(y*.84f));
  float bridge=(elder?1.336f:1.39f)*g(x/((elder?.924f:.758f)+.183f*sm(-1,1,y)),(y+1.55f)/2.49f);
  bridge+=.307f*g(x/1.265f,(y-.138f)/3.4f);
  float flare=.042f*cheek+.044f*talk;
  float tip=(elder?1.242f:1.138f)*g(x/(elder?1.075f:.937f),(y+(elder?2.92f:2.862f))/.939f)
            +.26f*g((x-.381f)/.501f,(y+3.173f)/.504f);
  float wing=(elder?.982f:.866f)*g((x-1.21f-flare)/.495f,(y+3.224f-.075f*cheek)/.529f);
  float fold=.18f*g((x-1.785f+.61f*sq(y+3.18f)-flare)/.166f,(y+3.287f)/.566f);
  float col=.595f*g(x/.381f,(y+3.718f)/.501f);
  float rim=.261f*g((x-.935f)/.466f,(y+3.653f-x*.13f)/.197f);
  return (bridge+tip+wing+col-fold-rim)*(kid?.591f:1.f);
 }
 float depth(float X,float y){
  float x=abs(X),side=X<0?-1:1;
  float c=.10f*g((x-5)/2.74f,(y+2)/3)*side;
  const float lift=raised(side),pull=corner(side),brow=outerBrow(side);
  float cheekY=y+2.451f+.061f*side-.93f*lift;
  // Orbital arch, tear trough, high cheekbone, oblique zygomaticus.
  c+=(kid?.172f:.421f)*g((x-2.72f)/2.61f,(y-1.95f-.32f*brow)/.99f)
    +.26f*g((x-1.08f)/1.53f,(y-1.44f)/1.32f);
  c-=(kid?.204f:elder?.733f:.638f)*g((x-3.14f)/2.05f,(y-.27f-.04f*side)/1.08f);
  c-=(kid?.22f:.39f)*g((x-5.89f)/1.10f,(y-1.17f)/2.32f);
  c+=((elder?.444f:.312f)+.193f*lift)*g((x-4.27f-.125f*pull)/2.11f,cheekY/1.66f);
  c+=((kid?.331f:.164f)+.323f*lift)*g((x-3.51f-.234f*pull)/1.974f,(cheekY+1.193f)/1.622f);
  float bag=y+1.11f-.294f*lift-.223f*sq(x-3.62f);
  c-=(kid?.015f:elder?.078f:.041f)*g((x-3.36f)/1.74f,bag/.28f);
  c+=(.061f+.078f*lift)*g((x-3.81f)/1.71f,(bag-.39f)/.349f);
  c-=(kid?.013f:elder?.307f:.312f)*g((x-5.43f)/1.31f,(y+4.89f)/1.49f);
  c+=(kid?.11f:elder?.14f:.046f)*g((x-5.07f)/1.83f,(y+6.44f)/1.54f);
  float fold=x-2.303f-.699f*(-y-4.27f)-.393f*pull+.216f*sq((y+4.81f)/1.28f);
  c-=(kid?.015f:(elder?.059f:.019f)+.053f*lift)*g(fold/.232f,(y+4.639f)/1.36f);
  c+=(kid?.024f:.082f+.067f*lift)*g((fold-.612f)/.726f,(y+4.42f)/1.64f);
  c+=nose(X,y);
  // Philtrum, muzzle, mental groove and chin pad.
  c+=.098f*g((x-.378f-.099f*(-y-4.536f))/.143f,(y+4.661f)/.581f);
  c+=.351f*g(x/2.136f,(y+5.614f)/1.306f);
  c-=.144f*g(x/1.641f,(y+7.114f+.331f*talk)/.48f);
  c+=.311f*g(x/2.026f,(y+8.573f)/1.23f);
  float crease=x-((elder?2.493f:2.226f)+.498f*pull);
  float dimple=crease-.622f+.199f*lift;
  if(!kid)c-=(elder?.106f:.117f)*lift*g(dimple/.288f,(y+5.916f-.946f*pull)/.322f);
  c-=(.102f+.167f*pull)*g(crease/.49f,(y+5.915f-.801f*pull)/.455f);
  if(!kid){
   c-=.057f*lift*g((crease-.92f)/.39f,(y+5.38f-.81f*pull)/.52f);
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
  float blush=(.184f+.066f*lift)*g((X-4.42f)/1.93f,(y+2.41f-.53f*lift)/1.63f)+.193f*g(x/1.55f,(y+2.91f)/.94f);
  V base=mix(tone,rgb(0xd65d50),blush);
  float eye=g((X-3.17f)/1.82f,(y-.77f)/1.61f);
  base=mix(base,rgb(0x793d35),.356f*eye);
  base=mix(base,rgb(0x835551),.199f*g((X-3.02f)/1.91f,(y+.92f-.31f*lift)/.53f));
  base=mix(base,rgb(0x915249),.17f*g((X-1.52f)/.49f,(y+1.41f)/1.59f));
  float dim=.208f*g(x/2.12f,(y+3.84f)/.42f)+.158f*g(x/2.13f,(y+7.16f)/.46f);
  dim+=.16f*sm(3.8,7.3,y)+.26f*sm(-6.2,-10,y);
  dim+=.23f*g((X-3.12f)/2.18f,(y-1.96f-.69f*brow)/.46f);
  dim+=.24f*g((X-1.711f+.44f*sq(y+3.107f))/.162f,(y+3.18f)/.48f);
  dim+=.16f*g((X-1.13f)/.583f,(y+3.66f-.071f*lift)/.207f);
  dim+=.084f*g(x/.215f,(y+4.62f)/.69f);
  dim-=.074f*g((X-1.24f)/.34f,(y+3.025f)/.257f);
  dim+=.35f*g((X-.86f)/.48f,(y+3.51f)/.165f);
  if(!kid){
   float s=x>0?1.f:-1.f;
   float oo=X-4.49f;
   float field=sm(-.1f,.68f,oo)*sm(1.67f,.61f,oo);
   float line=y-.149f-.054f*s-.17f*lift;
   dim+=field*((elder?.099f:.026f)+.071f*lift)*(
    gauss((line-.27f*oo+.057f*sin(4*oo))/.104f)+
    gauss((line+.48f*oo+.141f*oo*oo)/.102f)+
    .89f*gauss((line+.13f*oo-.04f*sin(5*oo))/.086f));
   float bag=y+.69f-.059f*s+.08f*(X-3.19f)-.21f*sq(X-3.16f)-.31f*lift;
   dim+=.064f*g((X-3.16f)/1.49f,bag/.123f);
   // Soft falloff outside the commissure and the hollow below the lower lip.
   dim+=.129f*g((X-(elder?2.55f:2.321f)-.469f*glee)/.327f,(y+6.024f-.526f*glee)/.315f);
   dim+=.129f*g(x/1.43f,(y+6.825f+.349f*talk-.115f*glee)/.217f);
   dim-=.037f*g(x/1.021f,(y+8.43f)/.97f);
   dim+=(elder?.085f:.032f)*g((X-3.51f)/1.43f,(bag+.39f)/.11f);
   if(!elder)dim+=.52f*g((x+4.17f)/.092f,(y+1.32f)/.092f);
   dim+=(elder?.092f:.04f)*g((X-.61f-.16f*y)/.16f,(y-2.21f)/.85f);
   dim+=(elder?.062f:.025f)*lift*g((X-2.33f-.57f*(-y-4.3f)-.48f*corner(side)+.18f*sq((y+4.95f)/1.3f))/.22f,(y+4.7f)/1.31f);
   if(elder){
    float hair=sm(-5.15,-8.7,y)*sm(1.3,4.2,X)+sm(5.6,7.3,X)*sm(2,-1,y);
    base=mix(base,rgb(0x61524e),.27f*hair);
    dim+=.18f*g((X-1.03f)/1.5f,(y+4.97f+X*.16f-.26f*glee)/.73f);
    dim+=.275f*g(x/3.53f,(y+8.94f)/1.54f);
    for(int i=0;i<2;i++){
     float yy=y-3.26f-i*.61f-.28f*brow-.08f*sinf(x*1.53f+i);
     dim+=(.052f+.022f*brow)*gauss(x/3.86f)*gauss(yy/.103f);
    }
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
  dim+=(kid?.013f:elder?.037f:.024f)*fleck;
  dim+=(elder?.057f:.026f)*sm(.53f,.92f,fleck)*gauss((X-4.12f)/2.14f)*gauss((y+2.03f)/1.37f);
  return base*(1-dim+.004f*sinf(9*x+3*y)+.003f*sinf(x*4-7*y));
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
   patch(19,8,{0x5a322d,SKIN},[&](float u,float v){
    float k=2*u-1;
    return pt((.902f+.373f*k)*m,-3.539f+.104f*k+.038f*(1-k*k)+sqrtf(max(0.f,1-k*k))*(v-.5f)*.139f,.049f);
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
  float half=kid?1.616f:elder?1.624f:1.652f,center=kid?3.046f:elder?3.073f:3.003f;
  float y0=(kid?-.513f:.114f)+.026f*m;
  float brow=outerBrow(m),joy=raised(m);
  float pinch=joy+.406f*e.squint;
  float lift=(1-sat(e.blink))*(kid?1.136f:elder?.972f:1.047f)*
    clamp(1-(kid?.197f:elder?.33f:.318f)*pinch+.115f*brow-.021f*m+.026f*e.skew*m,.515f,1.182f);
  float dx=m*clamp(kid?.86f*e.gaze:e.gaze,-.661f,.661f)-.065f;
  float dy=kid?.042f+.593f*e.up:.061f+clamp(e.up,-.292f,.259f);
  auto x=[&](float p){return m*(center+half*p);};
  auto low=[&](float p){
   float belly=powf(max(.00001f,1-p*p),.796f);
   float tilt=(kid?-.159f:elder?.019f:.108f)+.035f*joy;
   float rim=(kid?.489f:.433f)-.137f*pinch+lift*.045f-.097f*e.blink-.051f*dy;
   float curl=.085f*pinch*gauss((p-.076f)/.544f)+.097f*gauss((p+.78f)/.187f)-.062f*gauss((p-.374f)/.375f);
   return y0+tilt*p+.052f*joy-.041f*e.squint+belly*(curl-rim*(1+.059f*p))-.057f*gauss((p+.953f)/.095f);
  };
  auto top=[&](float p){
   float taper=powf(max(.00001f,1-p*p),kid?.704f:.86f);
   float inner=(kid?.103f:.199f)*gauss((p+.796f)/.198f);
   return low(p)+lift*taper*(.985f-.095f*p+.11f*p*p-inner+.092f*gauss((p-.41f)/.373f));
  };
  auto globe=[&](float p,float y){
   float height=y-y0-.12f;
   return .063f+.312f*(1-p*p)*(.94f+.06f*p)-.167f*height*height;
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
    float r=sqrtf(xx*xx+yy*yy)/(kid?.773f:elder?.614f:.649f);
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
    float p=(.61f*dx+xoff*m)/half,yy=y0+.71f*dy+yoff;
    float r=radius*sm(.008f,radius+.031f,min(yy-low(p),top(p)-yy));
    if(r>.005f)orb(pt(x(p),yy,globe(p,yy)+.028f),V{1,.81,.64}*r,{c,GLOW},10);
   };
   float side=elder?-1.f:1.f;
   glint(.174f*side,.109f,.082f,0xffe6bf);
   glint(-.244f*side,-.102f,.043f,0x92b3cc);
  }
  for(int d:{-1,1}){
   bool up=d>0;
   int n=near?54:22,k=near?16:7;U st=vert.size();
   auto lid=[&](float p,float v,float add=0){
    float y=up?top(p):low(p),shape=powf(max(.0001f,1-p*p),.53f);
    float h=(up?(1.055f-.17f*lift):.863f)+.082f*p;
    float z=globe(p,y)+.023f;
    z=z*sq(1-v)+shape*(.121f*gauss((v-.233f)/.22f)+.058f*gauss((v-.72f)/.237f));
    if(up)z-=shape*(elder?.076f:.042f)*sm(-.93f,-.16f,p)*gauss((v-.422f-.128f*p)/.096f);
    else z+=shape*((.035f+.063f*joy)*gauss((v-.315f)/.22f)-.027f*gauss((v-.713f)/.101f));
    return pt(x(p),y+d*(shape*h+.031f)*v,z+add);
   };
   patch(n,k,{tone,SKIN},[&](float u,float v){return lid(2*u-1,v);});
   for(U i=st;i<vert.size();i++){
    float v=float((i-st)/(n+1))/k,p=2*float((i-st)%(n+1))/n-1;
    float edge=up?top(p):low(p);
    V base=colour(x(p),edge+v*d*.67f);
    float foldShade=up?(kid?.114f:elder?.306f:.217f)*sm(-.927f,-.21f,p):.071f;
    float shadow=foldShade*gauss((v-.423f-.128f*p)/.093f)+(up?.399f:.09f)*gauss(v/.092f);
    if(!up){
     shadow+=(.047f+.082f*joy)*gauss((v-.703f)/.137f)+.108f*gauss((v-.225f)/.174f);
     base=base*mix(V{.91f,.986f,1.026f},V{1,1,1},sm(.12f,.54f,v));
    }
    vert[i].color=mix(base,rgb(0x9c534b),.41f*sm(-.51f,-.98f,p)*(1-v))*(1.-shadow);
   }
   sweep([&](float u){return lid(u*2-1,0,.013f);},[&](float u){return (.004f+(up?.038f:.006f)*sinf(PI*u)*sm(0,.235f,u));},up?umber:Material{0x965f50,MATTE},38,5);
   if(!up){
    // The lower waterline and the small mound of the inner corner are
    // attached to the lid surface, including while the eye is closed.
    sweep([&](float u){return lid(-.77f+1.514f*u,.065f,.028f);},[&](float u){
     return (.004f+.024f*sinf(PI*u))*(.14f+.86f*lift);
    },Material{0xc48e78,SKIN},36,5);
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
    wisp(l,l+a.dir({.044f*m,.013f,.08f}),l+a.dir({.072f*m,.038f,.12f}),l+a.dir({m*.10f,.065f+.029f*jitter(),.13f+.042f*jitter()}),.014f,umber.c,3);
   }
  }
  // Curved brow with hundreds of individual, irregular, swept hairs.
  auto browRoot=[&](float u,float w,float z){
   float x=m*((kid?1.28f:.966f)+(kid?4.12f:5.231f)*u);
   float y=archLine(u,m);
   y+=w*((kid?.244f:elder?.341f:.292f)-.082f*u)*sm(1.19f,.66f,u);
   return pt(x,y,z);
  };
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
        strandColour()+tone*(kid?.186f:.047f+.292f*(1-base)),4);
  }
 }
 float lipCurve(float p){
  float bow=-.033f*gauss(p/.166f)+.031f*gauss((abs(p)-.286f)/.191f);
  float z=abs(p);
  float pull=(elder?.495f:.452f)*glee*(1-.45f*e.round);
  float asym=(elder?-.05f:.046f)*glee+(kid?.043f:.132f)*e.skew;
  float press=glee*(elder?.068f:.081f)*gauss((z-.758f)/.167f)-.049f*gauss((z-.951f)/.103f);
  return (kid?-5.591f:elder?-5.941f:-5.936f)+.12f*glee+pull*(.534f*p*p+.466f*sm(.328f,1,z))
    -(kid?-.18f:.079f)*z*z+(.011f+asym)*p*z+bow*(1-.416f*glee)+press;
 }
 void mouth(){
  float width=(kid?1.944f:elder?2.372f:2.166f)+.411f*glee-.737f*e.round-.11f*talk;
  float gap=(kid?.072f:.042f)+1.105f*talk+.046f*glee;
  auto edge=[&](float p,float v){
   float shape=powf(max(.00001f,1-p*p),.942f+.78f*e.round-.126f*glee);
   shape*=1.-.38f*sm(.69f,.971f,abs(p));
   float lip=lipCurve(p);
   return lip+shape*gap*(v-.613f)*(.992f+.169f*e.skew*p-.057f*glee*gauss((abs(p)-.721f)/.19f));
  };
  auto cavity=[&](float u,float v,float extra=0){
   float p=2*u-1;
   return pt(width*p,edge(p,v),.039f+.21f*e.round+extra);
  };
  patch(56,10,{0x381716,MATTE},[&](float u,float v){return cavity(u,v);});
  for(U i=vert.size()-57*11;i<vert.size();i++){
   U k=i+57*11-vert.size();float p=float(k%57)/28-1,v=float(k/57)/10;
#ifdef DYNAMIC_IRIS
   // Reserve the matte colour channels for material and UV in this patch.
   vert[i].color={0,(p+1)*.5f,v};
#else
   vert[i].color+=V{.198,.119,.108}*g(p/.56f,(v-.21f)/.144f)*sm(.36,1,gap);
#endif
  }
  if(gap>.046f){
   U start=vert.size();
   // Expose the incisal edge gradually; the upper teeth do not follow the jaw.
   float show=sm(.116f,.449f,gap)*(1-.62f*e.round);
   float band=show*min(.753f,(.191f+.141f*glee+.148f*talk)/gap);
   patch(76,6,{0xe1d2c5,MATTE},[&](float u,float v){
    float p=u*2-1;
    float fluting=powf(.5f+.5f*cosf(TAU*(p*2.82f+.27f*p*p*p)),8);
    float length=band*(1.-.224f*p*p-.101f*fluting-.089f*sm(.28f,.386f,abs(p)))*sm(1,.875f,abs(p));
    return cavity(.071f+.858f*u,1-length*v,.072f-.024f*fluting);
   });
   for(U i=start;i<vert.size();i++){
    float p=float((i-start)%77)/38-1,v=float((i-start)/77)/6;
#ifdef DYNAMIC_IRIS
    vert[i].color={1,(1+p)*.5f,v};
#else
    float fluting=powf(.5f+.5f*cosf(TAU*(p*2.82f+.27f*p*p*p)),8);
    vert[i].color=vert[i].color*(1.009f-.349f*p*p-.157f*sq(1-v)-.081f*fluting)*(.4f+.6f*show);
#endif
   }
  }
  for(int s:{-1,1}){
   bool upper=s>0;
   U st=vert.size();
   patch(56,10,{tone,SKIN},[&](float u,float v){
    float p=2*u-1,r=abs(p);
    float shape=powf(max(.001f,1-p*p),.837f);
    float fade=1-.6f*sm(.63f,.99f,r);
    float h=(upper?.589f+.134f*gauss((r-.292f)/.199f)-.106f*gauss(p/.17f):.742f-.238f*r)*(1-.14f*glee);
    float y=edge(p,float(upper))+s*shape*h*v*fade;
    float z=.019f+(.176f+.278f*e.round+(upper?.164f:.198f)*sin(PI*v))*shape*sq(1-v*v)*fade;
    return pt(width*p,y,z);
   });
   for(U i=st;i<vert.size();i++){
    float u=2*float((i-st)%57)/56-1,v=float((i-st)/57)/10;
    V c=upper?rgb(0xa25f53):rgb(0xc67568);
    float fade=max(sm(.21f,.974f,v),sm(.619f,1,abs(u))*.682f);
    vert[i].color=mix(c,colour(width*u,lipCurve(u)),fade)*(1-.128f*sq(u)-.163f*gauss(v/.184f));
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
   glee=sat(glee+.174f*sm(50.03f,51.31f,T)*(1-sm(52.05f,52.78f,T)));
   cheek=glee;
  }
#ifdef DYNAMIC_IRIS
  sitter=id+1;
  muscles[0]=cheek+.29f*e.squint;
  muscles[1]=glee;
  muscles[2]=talk;
  muscles[3]=e.brow;
#endif
  vertical=kid?.846f:elder?.99f:.951f;
  wide=kid?1.019f:elder?1.003f:.987f;
  tone=rgb(kid?0xe2ad90:elder?0xc1886c:0xdeab8a);
  skull();ear(-1);ear(1);eyes(-1);eyes(1);mouth();beard();hair();
 }
};
