 void beard(){
  if(!elder)return;
  int count=near?276:79;
  for(float side:{-1.f,1.f}){
   // Stagger roots from philtrum to mouth corners. Avoid a horizontal edge.
   for(int i=0;i<count;i++){
    float t=randomf(),q=randomf(),x=.127f+2.24f*t+.104f*jitter();
    float h=lipCurve(side*x*.36f)+.969f+.658f*(1-q)-.521f*t+.079f*jitter();
    float w=.888f+.512f*randomf(),l=.62f+.44f*randomf()+.393f;
    float curve=sm(.41f,1.f,t);
    float endX=x+w*1.13f-.072f;
    float endY=h-(.406f+.162f*randomf()+.88f*curve)*l+.093f*jitter()+.30f*corner(side);
    float root=-.032f+randomf()*.084f;
    V b=pt(side*x,h,root);
    V c=pt(side*(x+.04f+w*.06f),h-.39f,.32f+root);
    V d=pt(side*(x+w*.71f),h-.45f-.19f*curve+glee*.08f,.53f-.16f*t+root);
    V f=pt(side*endX,endY,.44f+.16f*randomf()+.14f*curve);
    wisp(b,c,d,f,(near?.029f:.062f)*(.58f+randomf()*.41f)*(1-.26f*t),strandColour(.124f)+tone*(.071f+.103f*q),6);
   }
   // Fine scattered stubble rises from jaw and temples, a little heavier on
   // the older guest. Sparse silvers pick up the cold light from the lake.
   if(near)for(int i=0;i<234;i++){
    float n=randomf();
    float x=1.842f+3.678f*n;
    float y=-7.504f+.889f*n+.584f*jitter();
    V b=pt(side*x,y,-.03f);
    V c=pt(side*(x-.16f),y-.51f,.47f);
    V d=pt(side*x*.85f,y-.7f,.46f);
    V f=pt(side*(x*.76f+.14f*jitter()),y-1.42f+.23f*jitter(),.73f);
    wisp(b,c,d,f,.019f+.012f*randomf(),strandColour(.089f)+tone*.067f,4,{side*.51f,0,.81f});
   }
   if(near)for(int i=0;i<177;i++){
    float t=randomf(),u=randomf();
    float x=2.33f+3.11f*t,y=-7.62f+1.48f*t+1.44f*u;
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
   float x=u*4.28f,side=x>=0?1.f:-1.f;
   float y=-7.11f-(1.862f*r+.541f*jitter())-.488f*sm(.02f,.39f,abs(u))+.16f*sq(u)+.61f*sm(.61f,.99f,abs(u));
   float length=6.751f*(.72f+.439f*v)*(1-.54f*sq(u))*(.993f+.069f*sin(14*x));
   float fall=sin(T*2.51f+1.2f)+.31f*sin(T*3.29f);
   V b=pt(x,y,-.03f-.28f*gauss((r-.07f)/.22f));
   V c=pt(x+.19f*jitter(),y-.42f,.41f+.38f*r);
   float z=9.34f+.97f*v-.56f*r-1.14f*sq(u)+.34f*jitter()-.17f*talk;
   V d=a({x*.87f+.25f*jitter()+.16f*sinf(17*x),jy(y)-length*.49f,z+1.14f});
   V f=a({x*.468f+.341f*jitter()+.139f*side+.111f*fall+.216f*sin(8*x),jy(y)-length,z-.543f+.159f*fall+.203f*sin(5*x)});
   wisp(b,c,d,f,(near?.029f:.062f)*(.64f+randomf()*.67f),strandColour(.067f)+tone*(.099f*(1-r)),near?8:4);
  }
 }
 void hair(){
  auto point=[&](float q,float v,float ext){
   float c=cosf(q),s=sinf(q);
   float temple=sm(.34f,.68f,c);
   float edge=-4.42f+5.43f*sm(-1,.18,c)+4.11f*temple+1.31f*sm(.68,.87,c);
   edge+=.41f*sinf(3*q+.3f)*s-.44f*gauss(s/.14f)*sm(0,1,c)+.067f*sinf(23*q)+.062f*sinf(31*q);
   if(!elder&&!kid)edge+=.289f*sin(q*4.3f+.95f)*temple-.323f*gauss((s+.245f)/.183f)*temple;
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
   float q=TAU*(randomf()-.5f);
   float ext=.142f*randomf();
   float shift=.136f*sinf(q)+.059f*jitter()+.12f*cosf(q);
   V b=point(q,-.029f*randomf(),-.174f);
   V c=point(q+shift,.16,.219f+ext);
   V d=point(q+shift*2,.49f,.88f+ext);
   V f=point(q+shift*1.7f,.72f,.43f+ext);
   wisp(b,c,d,f,.023f+.024f*randomf(),strandColour(),6,{sinf(q),.18f,cosf(q)});
  }
  // Loose strands overlap the hairline at a slant and break the perfect
  // arc of a bound topknot. Curves follow the temple in head coordinates.
  if(!elder){
   for(float m:{-1.f,1.f}){
    for(int j=0;j<(kid?1:3);j++){
     int count=kid?13:j==0?(m<0?49:17):j==1?11:4;
     float w=(kid?.16f:.19f)*(1.03f-.145f*j);
     for(int i=0;i<count;i++){
      float u=jitter(),v=jitter(),depth=randomf();
      float x=(kid?3.63f:2.44f)+.84f*j+w*u+.59f*m;
      float y=7.41f-.24f*j+.31f*v;
      float bend=.109f*sin(T*2.2f+j*.8f+m)+.12f*sin(T*4.1f+j*.57f+m);
      V b=pt(m*x,y,.34f+.22f*depth);
      V c=pt(m*(x+.35f+.166f*v),y-2.12f,.89f+.4f*depth);
      float end=(kid?3.87f:2.655f)-1.024f*j+.432f*m+.247f*v;
      float tx=(kid?5.01f:6.216f)+.174f*j+.124f*u+.076f*m;
      V d=pt(m*(tx-.038f+.151f*v),end+2.04f,1.24f+depth*.538f);
      V f=pt(m*(tx+.107f*u+.44f*bend),end+.101f*u,.339f+depth*.54f);
      wisp(b,c,d,f,(.022f+.013f*depth)*(1-.034f*j),strandColour(),12,{.32f*m,.0f,.97f});
     }
    }
   }
   if(kid)for(int j=0;j<13;j++){
    float x=-4.13f+j*.683f;
    for(int i=0;i<33;i++){
     float u=jitter(),h=4.896f+.366f*sin(j*2.31f)+.35f*u,r=.21f*randomf();
     V b=pt(x+.393f*u-.5f,7.22f,.096f+r);
     V c=pt(x+.386f*u-.66f,6.35f,1.15f+r);
     V d=pt(x+.273f*u,h+.37f,.429f+r);
     V f=pt(x+.183f*u+.19f+.221f*cosf(2.13f*j),h,.069f+r);
     wisp(b,c,d,f,.043f,strandColour(),7);
    }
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
      return a({x,y,9.24f-.04f*phase-9.79f*(1-sqrtf(1-sq(x/8.52f)))});
     };
     sweep(brim,[&](float u){return .049f+.024f*sin(PI*u);},{0xab7f43,GOLD},12,5);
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
     bar(b({-7.11f,-.38f,0}),b({5.27f,.57f,0}),.143f,{0x947348,GOLD});
     ball(b.at({5.27f,.57f,0}),{.79,.37,.45},{0x74917e,GLAZE},20);
    }
   }
  }
 }
