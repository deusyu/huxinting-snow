 // The second visitor keeps a clean upper lip. Side whiskers grow
 // shallower towards the chin so the contour and even a small smile read.
 void beard(){
  // The short, downy hairs break the cheek silhouette in backlight.
  // Work from the same horizontal slices as the animated mandible.
  // Keep their random stream independent of the headdress and long locks.
  U saved=ran;
  if(near&&!kid)for(float m:{-1.f,1.f})for(int i=0;i<156;i++){
   float y=-.82f-7.93f*randomf(),q=.88f+.72f*randomf();
   float length=.066f+.14f*randomf(),angle=.022f*jitter();
   auto down=[&](float t){
    float h=y-length*t,w=q+angle*t;
    Row b=slice(h);
    float x=b.w*sinf(w)*m;
    float r=.081f*t*(2-t)-.027f;
    return a({x+m*r*sinf(w),jy(h),front(b,x,h,cosf(w))+r*cosf(w)});
   };
   wisp(down(0),down(.31),down(.69),down(1),.006f+.005f*randomf(),
        tone*(.51f+.26f*randomf()),3,{m*sinf(q),0,cosf(q)});
  }
  ran=saved;
  if(!elder)return;
  for(float m:{-1.f,1.f})for(int i=0;i<(near?216:59);i++){
   float t=randomf(),k=randomf();
   float y=-1.36f-1.739f*sq(t)+.19f*jitter();
   float q=1.201f-.022f*sq(t)+k*(.26f-.133f*t);
   auto root=[&](float h,float r,float pad){
    Row b=slice(h);
    float x=(b.w+pad)*sinf(r)*m;
    return a({x,jy(h),front(b,b.w*sinf(r)*m,h,cosf(r))+pad*cosf(r)});
   };
   float l=.41f+.083f*jitter()+.38f*sm(.39f,.085f,t);
   V start=root(y,q,-.057f);
   V via=root(y-.27f*l,q-.011f,.113f);
   V tip=root(y-l,q-.017f,.136f);
   V ink=mix(rgb(0x251e1f),tone,.24f+.51f*sq(t)+.061f*jitter());
   wisp(start,via,mix(via,tip,.62f),tip,near?.021f:.042f,ink,4,{m*.74f,-.12f,.61f});
  }
 }

 // Flat, lenticular locks have real volume from every angle. The edges
 // twist with the tangent and taper to fine loose ends. The light fibres
 // follow the lock surface, including the flyaways at the temple.
 void tress(V start,V c,V d,V tip,float width,float depth,float tilt,int fibres){
  auto strip=[&](float u,float q,float lift){
   V pos=bez(start,c,d,tip,u);
   V along=un(mix(mix(c-start,d-c,u),mix(d-c,tip-d,u),u));
   V side=un(cross(along,V{tilt,.14f,.99f}));
   V out=un(cross(side,along));
   float fade=(.43f+.565f*sm(.0f,.23f,u))*(1-.997f*sm(.42f,1,u));
   float angle=q+.24f*sinf(u*PI);
   return a(pos+side*(sinf(angle)*width*fade)+out*(cosf(angle)*(depth+lift)*fade));
  };
  int n=near?20:10;
  U base=vert.size();
  patch(near?12:8,n,dark,[&](float v,float u){return strip(u,TAU*v,0);},true);
  for(U i=base;i<vert.size();i++){
   float u=float((i-base)/(near?13:9))/n;
   vert[i].color=mix(rgb(0x0f1016),rgb(0x26212a),.24f+.61f*sin(PI*u));
  }
  for(int i=0;i<(near?fibres:fibres/4);i++){
   float q=1.68f*jitter(),curvature=.21f*jitter();
   float lift=.039f+.058f*randomf(),r=(near?.023f:.048f)*(.67f+.58f*randomf());
   V col=mix(rgb(0x161821),rgb(0x56423f),.57f*sq(randomf()));
   U at=vert.size();
   for(int j=0;j<=n;j++){
    float u=float(j)/n,v=q+curvature*sinf(PI*u);
    V point=strip(u,v,lift);
    V tangent=un(strip(u+.001f,v,lift)-strip(u-.001f,v,lift));
    V normal=un(strip(u,v,.23f)-strip(u,v,0));
    V side=un(cross(normal,tangent));
    for(float sign:{-1.f,1.f}){
     V z=point+side*(r*sign*(1-.986f*sq(u)));
     vert.push_back({z,un(normal+.47f*side*sign),col*(.78f+.29f*u),{z.x,z.y,z.z,float(HAIR)}});
    }
    if(j){
     ix.insert(ix.end(),{at,at+1,at+2,at+2,at+1,at+3});
     at+=2;
    }
   }
  }
 }
 void hair(){
  auto point=[&](float q,float v,float ext){
   float c=cosf(q),s=sinf(q);
   float temple=sm(.34f,.68f,c);
   float edge=-4.42f+5.43f*sm(-1,.18,c)+4.11f*temple+1.31f*sm(.68,.87,c);
   edge+=.41f*sinf(3*q+.3f)*s-.44f*gauss(s/.14f)*sm(0,1,c)+.044f*sinf(23*q)+.049f*sinf(31*q);
   if(!elder&&!kid){
    edge+=temple*(.378f*gauss((s-.18f)/.18f)-.83f*gauss((s+.419f)/.341f));
    edge-=.23f*gauss((s-.591f)/.211f)*temple;
   }
   edge-=(kid?1.92f:2.803f)*gauss((c-.29f)/.139f);
   float y=mix(edge,11.992f,v);
   Row b=slice(y);
   float pad=.259f+.31f*sm(.0,.4,v)+ext;
   if(!kid&&!elder)pad+=.434f*gauss((v-.403f)/.27f)*sm(.042f,.89f,abs(s));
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
  // Short flyaways interrupt the polished edge of the swept-back hair.
  U saved=ran;
  if(near&&!kid)for(int i=0;i<109;i++){
   float q=2.19f*jitter(), v=.04f+.09f*randomf();
   float bend=.205f*sinf(q)+.093f*jitter(), height=.15f+.28f*randomf();
   V start=point(q,-.035f*randomf(),-.13f);
   V c=point(q+bend*.23f,v*.36f,height);
   V d=point(q+bend*.83f,v,height+.23f);
   V tip=point(q+bend,v*1.67f,.29f+.39f*randomf());
   wisp(start,c,d,tip,.012f+.009f*randomf(),strandColour(),6,{sinf(q),.21f,cosf(q)});
  }
  ran=saved;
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
   // A lifted part slightly to his right, a long sweep on his left.
   // The two loose locks rest clear of the lifted eyebrows.
   float wind=.124f*sinf(T*2.17f)+.049f*sinf(T*3.41f);
   tress({1.34,6.52,7.61},{.24,10.85,8.79},{-7.35,10.05,5.41},{-7.78,3.44,.89},1.19,.91,-.32,24);
   tress({1.26,6.22,7.86},{-.17,8.83,9.56},{-7.12,7.26,6.73},{-7.32,2.03,1.39},1.37,.83,-.28,28);
   tress({1.19,6.56,8.08},{.35,6.25,9.33},{-5.99,5.14,8.67},{-7.23,2.11,3.26},.985,.599,-.36,28);
   tress({1.33,6.39,7.98},{.12,5.44,9.72},{-4.69,5.01,8.97},{-6.23,1.53,6.14},.448,.348,-.36,13);
   tress({1.46,6.51,7.51},{3.16,11.29,7.95},{7.53,7.78,4.69},{7.53,2.65,1.14},1.27,.92,.32,24);
   tress({1.23,6.34,7.94},{2.88,7.36,9.01},{6.37,6.31,7.31},{7.13,.54,3.27},.955,.67,.41,22);
   tress({1.41,6.64,7.93},{2.43,5.84,8.68},{5.73,5.31,8.03},{6.33,1.29,5.89},.429,.375,.37,15);
   tress({-4.97,6.22,5.41},{-7.87,4.47,5.16},{-7.51,2.21,2.84},{-7.12,-1.73,2.41},.804,.557,-.86,17);
   tress({-3.78,5.76,7.73},{-7.23,4.44,6.46},{-7.16,-1.53,4.64},{-6.07f+wind,-4.88,5.31},.564,.42,-.58,18);
   tress({-4.25,5.18,7.94},{-6.91,3.63,6.97},{-6.81,-.75,5.39},{-5.86f+wind*1.27f,-3.61,6.11},.152,.14,-.49,6);
   tress({5.02,5.54,6.27},{6.77,3.11,6.02},{7.33,-.64,3.89},{6.16f+.77f*wind,-3.48,4.96},.399,.332,.54,12);
   tress({5.31,4.37,6.37},{6.88,2.66,5.59},{6.84,.43,4.93},{6.06f+.89f*wind,-1.62,6.44},.138,.127,.58,6);
   tress({.93,6.27,8.31},{-.771,5.13,9.99},{-5.27,5.11,8.49},{-5.77,1.24,6.59},.142,.114,-.43,6);
   // Follow through after the turn, settling back against the temple.
   tress({.53,6.46,8.25},{-2.38,4.28,10.26},{-5.42,4.12,8.46},{-5.72f+wind,.79,6.66},.265,.137,-.43,10);
   tress({.26,6.18,8.41},{-1.78,4.51,10.41},{-5.13,3.87,8.91},{-5.284f+wind,1.018,7.53},.069,.048,-.42,4);
   for(int i=0;i<(near?3:2);i++){
    float k=jitter(),w=jitter();
    lock(-1,-.69f+.18f*k,6.26f+.15f*w,5.74f+.19f*w,1.42f+.34f*k,.892f+.16f*w,.83f+.14f*w,.029f,strandColour());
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
    wisp(b,c,d,f,near?.032f:.056f,strandColour(elder?0.f:.017f),7,{m*.77f,.02f,.45f});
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
   // The folded silk crown slopes towards the brow. Its two crossed
   // panels turn around the temples and are bound by fine bronze piping.
   Material ink{0x191c26,SILK},cloth{0x272734,SILK},bronze{0x987652,GOLD};
   Material satin{0x302f3b,SILK},gold{0xc8a16c,GOLD},stone{0x85b6a3,GLAZE};
   auto cap=[&](float q,float u,float offset=0.f){
    float co=cosf(q),si=sinf(q);
    float r=offset+.08f*sinf(12*q+.7f*u)*sq(u);
    float x=(8.41f-.52f*u-.83f*sq(u)+r)*si;
    float y=5.029f+8.012f*u+(.417f+1.03f*u)*(1-co);
    float z=-.63f-1.46f*u+(9.97f-2.05f*u-1.21f*sq(u)+r)*co;
    return V{x,y,z};
   };
   patch(96,23,ink,[&](float u,float v){return a(cap(TAU*u,v));},true);
   patch(96,9,ink,[&](float u,float v){
    V top=cap(TAU*u,1);
    return a(mix(top,V{0,14.66f,-2.09f},v)+.188f*sinf(PI*v)*Y);
   },true);
   for(float m:{-1.f,1.f}){
    auto fold=[&](float u,float v){
     float w=.021f+.933f*u,offset=.061f+.09f*sin(PI*v);
     float q=m*(.048f+1.956f*u);
     float base=.186f+.534f*sm(0,1,w);
     float crest=.242f+.721f*sm(-.028f,1.057f,w);
     return a(cap(q,mix(base,crest,v),offset));
    };
    patch(48,7,cloth,fold);
    sweep([&](float u){return fold(u,.972f);},[](float u){return .109f+.028f*sin(PI*u);},satin,43,7);
    sweep([&](float u){return fold(u,.065f);},[](float u){return .084f+.011f*sin(PI*u);},ink,43,7);
    for(int j=0;j<4;j++){
     float start=.131f+.304f*j;
     auto seam=[&](float u){
      float t=.207f+u*.782f;
      return a(cap(m*(start+.239f*sq(t)),t,.022f));
     };
     sweep(seam,[](float u){return .068f+.038f*sin(PI*u);},cloth,17,6);
    }
   }
   patch(96,7,cloth,[&](float u,float v){return a(cap(TAU*u,.191f*v,.113f+.028f*sin(PI*v)));},true);
   for(float h:{0.f,.042f,.158f,.191f,1.f}){
    float r=h==1.f?.112f:.082f;
    sweep([&](float u){return a(cap(TAU*u,h,h==1.f?.02f:.128f));},[&](float){return r;},
         h==.158f?bronze:h==1.f?cloth:ink,79,7,Y);
   }
   // A single pale stone is set between two chased ruyi scrolls.
   Axis mount=a.at({0,6.22,9.09},0,-.36f);
   for(float m:{-1.f,1.f}){
    auto wire=[&](V b,V c,V d,V f,float r,Material mat){
     auto mapped=[&](V p){return mount({m*p.x,p.y,p.z-.072f*sq(p.x)});};
     arc(mapped(b),mapped(c),mapped(d),mapped(f),r,mat,.74f);
    };
    wire({.42f,-.59f,.18f},{1.23f,-.28f,.23f},{1.79f,.51f,.12f},{1.28f,.99f,.12f},.112f,gold);
    wire({1.28f,.99f,.12f},{.93f,1.39f,.13f},{.79f,.96f,.15f},{0,1.91f,.07f},.095f,gold);
    wire({1.23f,-.34f,.17f},{2.82f,.71f,.06f},{2.79f,-.93f,.15f},{4.64f,.196f,.01f},.096f,bronze);
    wire({1.57f,-.1f,.18f},{2.09f,.69f,.22f},{2.76f,.59f,.13f},{2.47f,.08f,.19f},.09f,gold);
    ball(mount.at({m*1.125f,.53f,.095f}),{.152f,.207f,.103f},gold,12);
   }
   ball(mount.at({0,.13f,.12f}),{.918f,1.165f,.238f},bronze);
   ball(mount.at({0,.13f,.211f}),{.781f,.996f,.208f},gold);
   ball(mount.at({0,.13f,.293f}),{.639f,.861f,.293f},stone);
   for(float m:{-.87f,.87f}){
    patch(29,9,cloth,[&](float u,float v){
     V p=bez({5*m,7,-8},{9.22f*m,4,-9},{9*m,-9,-13},{12*m,-21,-17},u);
     return a(p+V{m*(v-.5f)*2.51f,.11f*v,.3f*sinf(v*5+u*2)+sinf(T*2+u*6)*u});
    });
   }
  }else{
   for(int i=0;i<(kid?2:1);i++){
    Axis b=a.at({kid?float(2*i-1)*5.31f:0.f,kid?11.14f:13.19f,kid?-3.79f:-3.29f},kid?.37f:.06f).scaled(kid?.81f:.97f);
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
     Material silver{0xd5cdb1,GOLD},jade{0x9acfc4,GLAZE},blue{0x204347,SILK};
     for(float m:{-1.f,1.f}){
      auto petal=[&](float u,float v){
       float width=powf(max(0.f,sinf(PI*u)),.695f)*.59f;
       float x=.79f+1.69f*u+(v-.5f)*width*2;
       float y=-.76f+3.58f*u-.21f*width*(2*v-1);
       return b({x*m,y,4.58f-.106f*sq(x)+.139f*sinf(PI*v)});
      };
      patch(17,6,blue,petal);
      for(float k:{0.f,.501f,1.f}){
       sweep([&](float u){return petal(u,k);},[&](float u){return (k==.501f?.143f:.083f)*(.71f+.371f*sinf(PI*u));},k==.501f?jade:silver,16,6);
      }
      arc(b({m*.84f,-.51f,4.61f}),b({m*3.15f,-.27f,4.15f}),b({m*2.91f,1.31f,3.72f}),b({m*3.98f,1.94f,2.33f}),.158f,silver,.28f);
     }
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
     ball(b.at({0,2.19,4.21}),{.23,.36,.22},silver,12);
     for(float m:{-1.f,1.f})
      arc(b({m*.32f,.05f,4.53f}),b({m*1.89f,2.09f,4.16f}),b({m*.21f,2.34f,4.09f}),b({0,3.51f,3.72f}),.124f,silver,.49f);
     // Matching pin caps and chased silver leaves.
     for(float m:{-1.f,1.f}){
      arc(b({m*.681f,-.487f,4.52f}),b({m*1.31f,-.217f,4.656f}),b({m*1.83f,.168f,4.421f}),b({m*2.632f,.331f,3.916f}),.097f,silver,.429f);
      ball(b.at({m*1.53f,-.058f,4.383f}),{.173f,.186f,.157f},jade,10);
     }
     ball(b.at({-7.11f,-.38f,0}),{.297f,.199f,.203f},silver,10);
     ball(b.at({4.65f,.541f,0}),{.259f,.386f,.382f},silver,12);
     bar(b({-7.11f,-.38f,0}),b({5.27f,.57f,0}),.14f,silver);
     ball(b.at({-5.42f,-.256f,0}),{.699f,.222f,.224f},jade,14);
     ball(b.at({5.27f,.57f,0}),{.79,.37,.45},{0x74917e,GLAZE},20);
    }
   }
  }
 }
