 // Hair roots are translucent in the lantern glow. Fade the first
 // centimetre into the adjacent skin, then shift to the hair pigment.
 void beard(){
  if(!elder)return;
  auto filament=[&](V b,V c,V d,V f,float width,V pigment,int n,V normal,float wash){
   U start=vert.size();
   wisp(b,c,d,f,width,pigment,n,normal);
   for(int j=0;j<=n;j++){
    float v=float(j)/n;
    float root=wash*sq(1-sm(.0f,.53f,v));
    for(int k=0;k<2;k++){
     auto& col=vert[start+j*2+k].color;
     col=mix(col,tone,root);
    }
   }
  };
  // Let the two halves part softly along the philtrum and brush
  // past the corners of the mouth. Follow the smile on both sides.
  for(float m:{-1.f,1.f}){
   int count=near?232:68;
   for(int i=0;i<count;i++){
    float t=randomf(),r=randomf(),u=jitter();
    float x=.098f+2.284f*t+.063f*u, arch=sin(PI*t);
    float h=lipCurve(m*x*.369f)+1.026f+.511f*r-.484f*t+.17f*arch+.092f*jitter();
    float run=.691f+.346f*randomf()+.396f*arch;
    float fall=.586f+.304f*r+.83f*sm(.56f,1,t)-corner(m)*.149f+.081f*jitter();
    V b=pt(m*x,h,-.034f);
    V c=pt(m*(x+.128f),h-.357f,.258f+.05f*r);
    V d=pt(m*(x+run*.81f),h-.371f-.14f*arch-.367f*sq(t),.486f+.073f*u);
    V f=pt(m*(x+run),h-fall,.374f+.088f*randomf()+.114f*t);
    filament(b,c,d,f,(near?.025f:.061f)*(.64f+.459f*randomf()),strandColour(.068f)+tone*.048f,7,{m*.14f,0,.98f},.51f);
   }
   // Sparse soft whiskers around the jaw, growing into the longer locks.
   if(near)for(int i=0;i<237;i++){
    float t=randomf(),u=randomf(),x=1.722f+3.581f*t;
    float y=-7.681f+1.329f*t+.863f*jitter();
    V b=pt(m*x,y,-.039f);
    V c=pt(m*(x-.094f),y-.32f,.313f);
    V d=pt(m*x*.847f,y-.953f,.668f+.167f*u);
    V f=pt(m*(x*.708f+.129f*jitter()),y-1.584f-.521f*u,.819f+.161f*u);
    filament(b,c,d,f,.016f+.008f*randomf(),strandColour(.119f)+tone*.083f,5,{m*.61f,0,.78f},.59f);
   }
  }
  // Individual silver hairs sit in narrow groups. The root line softens
  // beneath the lower lip and extends into the two sides of the jaw.
  int n=near?1570:355;
  for(int i=0;i<n;i++){
   float u=jitter(),r=randomf(),v=randomf(),w=jitter();
   float x=u*4.409f,m=x>=0?1.f:-1.f;
   float wave=sinf(7.41f*x+.34f*cosf(x*4.26f));
   float y=-7.231f-(1.728f*r+.42f*w)-.49f*sm(.02f,.41f,abs(u))+.898f*sq(u)+.111f*wave;
   float length=(6.56f+.812f*jitter()+.642f*v)*(1-.499f*sq(u))*(.997f+.071f*wave);
   float motion=sinf(T*2.51f+1.2f)+.31f*sinf(T*3.29f);
   float z=9.46f+.969f*v-.574f*r-1.212f*sq(u)+.177f*jitter()-.237f*talk;
   V b=pt(x,y,-.094f);
   V c=pt(x*.957f+.146f*wave,y-.719f,.419f+.344f*r);
   V d=a({x*.814f+.14f*jitter()+.211f*wave,jy(y)-length*.52f,z+1.091f});
   V f=a({x*.363f+.249f*jitter()+.26f*m+.106f*motion+.213f*wave,jy(y)-length,z-.415f+.153f*motion+.238f*sinf(5*x)});
   float silver=.017f+.181f*gauss((abs(u)-.657f)/.093f)+.073f*sm(.7f,1.f,wave);
   filament(b,c,d,f,(near?.027f:.062f)*(.692f+randomf()*.591f),strandColour(silver),near?8:4,{m*.195f,0,.966f},.567f*(1-.613f*r));
  }
 }
 void hair(){
  auto point=[&](float q,float v,float ext){
   float c=cosf(q),s=sinf(q);
   float temple=sm(.34f,.68f,c);
   float edge=-4.42f+5.43f*sm(-1,.18,c)+4.11f*temple+1.31f*sm(.68,.87,c);
   edge+=.41f*sinf(3*q+.3f)*s-.44f*gauss(s/.14f)*sm(0,1,c)+.044f*sinf(23*q)+.049f*sinf(31*q);
   if(!elder&&!kid)edge+=.289f*sin(q*4.3f+.95f)*temple-.323f*gauss((s+.245f)/.183f)*temple;
   edge-=(kid?1.92f:2.803f)*gauss((c-.29f)/.139f);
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
   float q=TAU*(randomf()-.5f);
   float ext=.142f*randomf();
   float shift=.159f*sinf(q)+.027f*jitter()+.209f*cosf(q)+.043f*sin(13*q);
   V b=point(q,-.029f*randomf(),-.174f);
   V c=point(q+shift,.16,.219f+ext);
   V d=point(q+shift*2,.49f,.88f+ext);
   V f=point(q+shift*1.7f,.72f,.43f+ext);
   wisp(b,c,d,f,.023f+.024f*randomf(),strandColour(),6,{sinf(q),.18f,cosf(q)});
  }
  // A lock follows the actual curved forehead, so no part of a thin
  // strand disappears behind the brow when the sitter raises his eyes.
  auto lock=[&](float m,float x0,float y0,float x1,float y1,float curve,float lift,float width,V ink){
   auto path=[&](float u){
    float k=sinf(PI*u),h=mix(y0,y1,u);
    float x=mix(x0,x1,sm(-.097f,1.089f,u))+curve*k+.054f*sin(2*PI*u);
    float z=.146f+lift*(.52f+.48f*k)+.08f*sq(u);
    return pt(m*x,h,z);
   };
   V p;
   U start=vert.size();
   V n=un(a.dir({m*.344f,.08f,.93f}));
   int steps=near?11:5;
   for(int j=0;j<=steps;j++){
    float u=float(j)/steps;
    p=path(u);
    V tang=un(path(u+.006f)-path(u-.006f));
    V side=un(cross(n,tang));
    V face=un(cross(tang,side));
    float r=width*(.98f+.16f*sinf(PI*u))*(1-.981f*sm(.44f,1.f,u));
    for(float sign:{-1.f,1.f}){
     V b=p+side*(sign*r);
     vert.push_back({b,un(face+side*(.428f*sign)),ink*(.87f+.157f*u),{b.x,b.y,b.z,float(HAIR)}});
    }
    if(j){
     ix.insert(ix.end(),{start,start+1,start+2,start+2,start+1,start+3});
     start+=2;
    }
   }
  };
  if(!elder&&!kid){
   // Offset the part and sweep the heavier lock back into the left
   // temple. The few outer wisps lag behind the main strand.
   for(float m:{-1.f,1.f}){
    int count=near?(m<0?87:48):23;
    for(int i=0;i<count;i++){
     float u=jitter(),r=randomf(),q=randomf(),k=r-.51f;
     float x0=(m<0?1.399f:3.536f)+1.06f*r+.17f*u;
     float x1=6.214f+.228f*k+.119f*u;
     float y1=(m<0?2.61f:3.16f)+1.087f*k+.319f*jitter();
     lock(m,x0,7.91f+.243f*u,x1,y1,.216f+.244f*k+.051f*u,.314f+.214f*q,near?.03f:.056f,strandColour(.023f));
    }
    for(int i=0;i<(near?21:7);i++){
     float w=jitter(),r=randomf();
     float sway=(.102f*sinf(T*2.14f+m)+.056f*sinf(T*3.1f))*(1-.71f*r);
     lock(m,3.272f+.376f*w,7.01f,6.506f+.178f*w+sway,1.124f+.813f*r+.342f*w,.361f+.048f*w,.363f+.44f*r,.022f,strandColour());
    }
   }
  }
  if(kid){
   // A soft irregular fringe, longer at the temples. The ends of
   // adjacent bundles overlap instead of forming triangular spikes.
   int count=near?361:131;
   for(int i=0;i<count;i++){
    float r=randomf(),u=jitter(),x=4.76f*jitter();
    float t=abs(x)/4.76f,roll=sinf(x*1.78f-.4f);
    float y=5.087f+.344f*roll+.279f*u-.771f*sq(t)+.231f*sinf(4.768f*x);
    float end=x+.051f*roll-.162f*u;
    float root=x-.731f+.216f*roll;
    lock(1,root,7.68f+.221f*u,end,y,-.291f+.137f*roll,.241f+.24f*r,near?.038f:.071f,strandColour());
   }
  }
  // Soft tapered locks at the temples.
  for(float m:{-1.f,1.f}){
   for(int i=0;i<(near?161:43);i++){
    float k=randomf(),j=jitter();
    float q=m*(1.141f+.25f*k+.039f*j);
    V b=point(q,.34f,.143f);
    V c=point(q+.023f*m,.17f,.23f);
    V d=point(q-.043f*m,.081f,.21f);
    float y=-1.338f-1.757f*k+.374f*j;
    V f=point(q-.058f*m,0,.07f)+a.dir({-.22f*m,y+.79f,.19f});
    wisp(b,c,d,f,near?.032f:.056f,strandColour(elder?.17f:.03f),7,{m*.77f,.02f,.45f});
   }
  }
  if(near&&!elder){
   // Short baby hairs and broken edges in the hairline.
   for(int i=0;i<441;i++){
    float q=jitter()*1.37f;
    float k=sinf(q)*.037f+.029f*cosf(q);
    V b=point(q,-.016f-.039f*randomf(),-.182f);
    V c=point(q+k*.31f,.006f,.113f);
    V d=point(q+k*.86f,.075f,.157f);
    V f=point(q+k,.18f,.031f);
    wisp(b,c,d,f,.017f+.011f*randomf(),strandColour(.03f),4,{sinf(q),.12f,cosf(q)});
   }
  }
  if(elder){
   Material cloth={0x292730,SILK};
   lathe(a,{{5.21,8.11,9.36,-.64},{5.53,8.47,9.97,-.67},{6.3,8.42,9.84,-.66},{11,7.77,8.61,-1.19},{14.7,6.8,7.12,-1.74},{15.23,6.51,6.51,-1.71},{15.6,.1,.09,-1.63}},cloth,76,6,.099f);
   // Satin ribs sewn along the grain, fading into the back of the cap.
   for(int j=-11;j<=11;j++){
    float q=j*.136f;
    auto rib=[&](float u){
     float k=q+.13f*u*u*sinf(q*2.31f);
     float w=8.316f-1.481f*u-.093f*u*u;
     return a({w*sinf(k),7.21f+7.045f*u, -1.021f-.668f*u+(9.674f-1.934f*u-.399f*u*u)*cosf(k)});
    };
    sweep(rib,[](float u){return .077f+.047f*sin(PI*u);},cloth.dim(1.27f+.11f*cosf(1.83f*j)),16,6);
   }
   for(float h:{5.41f,5.69f,6.21f,6.48f,7.56f}){
    float t=sm(6.24f,7.82f,h);
    loop(a.at({0,h,-.65f-.23f*t}),8.52f-.39f*t,9.947f-.45f*t,.085f,h==6.21f?Material{0xc69e64,GOLD}:dark);
   }
   for(float m:{-1.f,1.f}){
    for(int i=0;i<4;i++){
     float X=m*(.69f+1.593f*i),phase=.91f*(i%2);
     auto brim=[&](float u){
      float x=X+1.592f*m*u,y=6.72f+.63f*sinf(PI*u);
      return a({x,y,9.298f-.021f*phase-9.79f*(1-sqrtf(1-sq(x/8.52f)))});
     };
     sweep(brim,[&](float u){return .064f+.017f*sin(PI*u);},{0x99774f,GOLD},12,5);
    }
    arc(a({0,7.18f,9.23f}),a({.74f*m,7.44f,9.18f}),a({.67f*m,7.97f,9.11f}),a({0,8.58f,8.79f}),.093f,{0xb38a56,GOLD},.51);
   }
   ball(a.at({0,6.71,9.16}),{.62,.77,.21},{0x977752,GOLD});
   ball(a.at({0,6.74,9.37}),{.46,.58,.146},{0x5b8d7b,GLAZE});
   for(float m:{-.87f,.87f}){
    patch(29,9,cloth,[&](float u,float v){
     V p=bez({5*m,7,-8},{9.22f*m,4,-9},{9*m,-9,-13},{12*m,-21,-17},u);
     return a(p+V{m*(v-.5f)*2.51f,.11f*v,.3f*sinf(v*5+u*2)+sinf(T*2+u*6)*u});
    });
   }
  }else{
   for(int i=0;i<(kid?2:1);i++){
    Axis b=a.at({kid?float(2*i-1)*5.31f:0.f,kid?11.14f:12.92f,-3.79f},kid?.37f:.06f).scaled(kid?.81f:.97f);
    lathe(b,{{-3.28,1.5,1.6},{-2.3,3.34,3.84},{-1.33,3.75,3.99},{.29,4.07,4.15},{1.94,3.76,3.84},{3.22,2.07,2.57},{3.44,.08,.08}},dark,46,5,.139f);
    for(int j=0;j<(near?133:47);j++){
     float y=-1.93f+5.03f*randomf(),s=j%2?1.f:-1.f;
     float w=3.99f-.34f*sq(y*.71f);
     V z=b({w*s,y+.37f,-.34f});
     wisp(z,b({4.54f*s,y+.62f,5}),b({-4.24f*s,y-.74f,5.71f}),b({-w*s,y+.18f,-.33}),.047f,strandColour(),8);
    }
    for(int j=0;j<3;j++)loop(b.at({0,-1.51f+.32f*j,0},0,.053f*j),3.96,4.23,.219f,{kid?0x762217:0x51382a,SILK});
    if(kid){
     float m=i*2-1;
     V b0=b({3.28f*m,-1.37f,2.02f});
     ball(b.at({3.28f*m,-1.37f,2.02f}),{.56f,.54f,.45f},{0xa63c26,SILK},12);
     for(float j:{0.f,.42f}){
      V end=b0+a.dir({m*(.66f+j+.23f*sin(2*T)),-3.52f-2.7f*j,1.76f});
      arc(b0,b0+a.dir({m*(1.32f+j),.094f,1.21f}),end+a.dir({.38f*m,2,0}),end,.127f,{0x9a3423,SILK},.71f);
      orb(end,{.142,.183,.154},{0xd7914a,GOLD},10);
     }
    }else{
     // A small, chased silver lattice over a half-visible jade comb.
     Material silver{0xccb691,GOLD},jade{0x82baad,GLAZE},blue{0x224543,SILK};
     for(int i=0;i<2;i++){
      float h=.83f*i-1.18f;
      loop(b.at(Y*h),4.12,4.41,.107,silver,50);
     }
     for(float m:{-1.f,1.f}){
      auto knot=b.at({0,-.28,4.13},0,0,.45f*m);
      arc(knot({.26f*m,-.73f,.28f}),knot({1.77f*m,-.29f,.381f}),knot({2.47f*m,1.16f,.48f}),knot({2.85f*m,2.18f,-.49f}),.127f,silver,.42);
      arc(knot({.44f*m,-.46f,.28f}),knot({1.57f*m,.285f,.314f}),knot({1.14f*m,.52f,.461f}),knot({1.62f*m,1.78f,.041f}),.196f,jade,.33);
     }
     ball(b.at({0,.18,4.36}),{.915,1.623,.26},silver,20);
     ball(b.at({0,.18,4.59}),{.696,1.32,.278},blue,20);
     ball(b.at({0,.19,4.75}),{.503,.841,.21},jade,20);
     ball(b.at({0,1.92,4.127}),{.239,.385,.221},silver,12);
     // Matching pin caps and chased silver leaves.
     for(float m:{-1.f,1.f}){
      arc(b({m*.681f,-.487f,4.52f}),b({m*1.31f,-.217f,4.656f}),b({m*1.83f,.168f,4.421f}),b({m*2.632f,.331f,3.916f}),.097f,silver,.429f);
      ball(b.at({m*1.53f,-.058f,4.383f}),{.173f,.186f,.157f},jade,10);
     }
     ball(b.at({-7.11f,-.38f,0}),{.297f,.199f,.203f},silver,10);
     ball(b.at({4.65f,.541f,0}),{.259f,.386f,.382f},silver,12);
     bar(b({-7.11f,-.38f,0}),b({5.27f,.57f,0}),.143f,{0x947348,GOLD});
     ball(b.at({5.27f,.57f,0}),{.79,.37,.45},{0x74917e,GLAZE},20);
    }
   }
  }
 }
