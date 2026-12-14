// Lacquered tray, low enough for the guests seated on the felt.
static void servingTray(){
 Axis a=world.at({0,9,60});
 Material lacquer{0x50261a,WOOD},rosewood{0x6e3826,WOOD},inlay{0x976437,BRONZE};
 box(a.at({0,-1.19f,0}),{55,2.38,34},lacquer);
 for(float s:{-1.f,1.f}){
  box(a.at({s*26.63f,.26f,0}),{1.65f,1.74f,33.6f},rosewood);
  box(a.at({0,.26f,s*16.31f}),{55,1.74f,1.38f},rosewood);
  for(float y:{-.73f,.63f,1.07f}){
   bar(a({s*26.01f,y,-16}),a({s*26.01f,y,16}),.161f,y<0?charred:oak.dim(.72),9);
   bar(a({-27.47f,y,s*15.72f}),a({27.47f,y,s*15.72f}),.162f,oak.dim(.72),9);
   bar(a({-27.47f,y,s*16.98f}),a({27.47f,y,s*16.98f}),.19f,y<0?lacquer:rosewood,12);
  }
  for(float q:{11.76f,12.05f,14.45f}){
   bar(a({-21.7f,.017f,q*s}),a({21.7f,.017f,q*s}),.044f,inlay,5);
   bar(a({s*(q+9.65f),.017f,-11.8f}),a({s*(q+9.65f),.017f,11.8f}),.044f,inlay,5);
  }
  for(int j=-9;j<=9;j++){
   Axis k=a.at({2.07f*j,.025f,s*13.31f});
   for(float b:{-1.f,1.f}){
    arc(k({-1.12,0,0}),k({-.39f,0,.79f*b}),k({.4,0,.81f*b}),k({1.12,0,0}),.036f,inlay,.91f,6,4);
   }
  }
  for(float k:{1.f,-1.f}){
   Axis l=a.at({22.f*s,-8.f,12.33f*k});
   lathe(l,{{0,2.02,2.02},{.83,2.05,2.05},{1.41,1.46,1.46},{3.62,1.95,1.95},{5.41,2.84,2.84},{5.95,2.35,2.35}},charred,10,2);
  }
 }
 // A broken cup mark and a few stray beads on the lacquer.
 for(int k=0;k<3;k++){
  sweep([&](float t){
   float q=2.0944f*k+.18f+1.853f*t;
   return a({-8.72f+2.293f*sinf(q),.021f,2.48f+2.271f*cosf(q)});
  },[&](float t){return .011f+.055f*sinf(PI*t)*(.81f+.34f*cosf(51.f*t+k));},Material(0x482018,GLAZE),32,5);
 }
 for(int j=0;j<5;j++){
  V p={-6.71f+1.45f*sinf(j*3.7f),.015f,2.41f+2.02f*cosf(j*3.7f)};
  float x=.09f+.064f*(j%3);
  orb(a(p),{x,.39f*x,1.14f*x},wineLight,9);
 }
}
static void pourFromFlask(float level){
 float pour=hold(58.34,58.71,59.016,59.38);
 float recede=stepAt(59.079,59.516);
 V tip={-5.f+4.73f*pour-19.f*recede,24.f+2.4f*(1-pour)+9*recede,60.f-4*recede};
 Axis b=world.at(tip,0,0,-.67f*pour).at({-16,-13.5,0});
 size_t start=vert.size();
 lathe(b,{{0,.033,.033},{.11,3.27,3.27},{.88,3.41,3.41},{2.02,5.33,5.33},{5.43,7.25,7.25},{8.94,6.89,6.89},{11.66,4.3,4.3},{14.09,2.49,2.49},{16.2,2.4,2.4},{16.81,3.24,3.24},{17.24,3.29,3.29},{17.32,1.94,1.94}},tin,93,4,.021);
 peen(start,b,.081f,false);
 for(float y:{.31f,.85f,16.96f})loop(b.at(Y*y),y<1?3.32:3.28,y<1?3.32:3.28,.111,brass,64);
 for(float y:{4.91f,5.26f,5.47f})loop(b.at(Y*y),7.13f+.29f*(y-4.9f),7.13f+.29f*(y-4.9f),.071f,bareBrass,86);
 lathe(b,{{17.12,3.12,3.12},{17.48,3.24,3.24},{18.64,.93,.93},{18.72,.12,.12}},bareBrass,49,3);
 ball(b.at(Y*19.1f),{.72,.77,.72},brass,18);
 auto sp=[&](float u){return bez(b({6,6.79,0}),b({14.23,7.18,0}),b({9.43,14.36,0}),tip,u);};
 start=vert.size();
 spout(sp,[](float u){return .772f+1.72f*sq(1-u)+.19f*sm(.87,1,u);},tin,brass,Z);
 peen(start,b,.046,false);
 arc(b({-3,14,1}),b({-15,18,1}),b({-11,6,1}),b({-4,5,1}),.74,tin,1,25,10);
 V wrist=b({-11.98,9,1});sleeve({-47,42,36},{-42,24,54},wrist,jade);
 ball(b.at({-10,9,1}),{4.4,5,3.46},hand);
 for(int i=0;i<4;i++)arc(b({-12,7.f+1.5f*i,2}),b({-8.4f,7.f+1.5f*i,4.71f}),b({-6.21f,7.f+1.5f*i,3}),b({-6.01f,7.f+1.5f*i,1}),.81,hand);
 // The jet narrows as it accelerates. Its tail reaches the surface after the
 // wrist starts turning back, then a separate bead follows.
 float startV=stepAt(59.013,59.144),endV=stepAt(58.54,58.69);
 if(startV<endV){
  auto stream=[&](float u){
   float v=mix(startV,endV,u),fall=.34f*v+.66f*v*v;
   float y=mix(tip.y-.09f,10.026f+4.16f*level,fall);
   float x=mix(tip.x-.16f,.41f,v)+.74f*sinf(v*PI)+.053f*sinf(27*T-9*v);
   return V{x,y,60+.21f*v+.043f*cosf(22*T-7*v)};
  };
  float r=.12f+.276f*hold(58.535,58.69,58.94,59.154);
  sweep(stream,[&](float u){return r*(1.074f-.33f*u+.054f*sinf(u*18-T*51));},wineLight,30,16,Z);
  orb(stream(0),{r,r*1.13f,r},wineLight,10); orb(stream(1),{r,r*1.51f,r},wineLight,10);
 }
 if(T>59.055&&T<59.214){
  float f=(T-59.055f)/.159f;
  orb(mix(V{-.64f,24.4f,60},V{.141f,13.74f,60},f*f),{.15,.28,.155},wineLight,13);
 }
}
// Each landing cuts to another filled bowl, with the last empty bowl still
// visible behind. Travel beyond the top of frame denotes the off-camera sip.
void wine(){
 float h=key({{58.333,0},{59.074,0},{59.443,29.25},{59.54,29.54},{59.875,0},{60.142,0},{60.617,31.92},{60.821,32.35},{61.25,0},{61.52,0},{61.999,32.17},{62.207,33.09},{62.625,0},{63.2,0}});
 float tilt=key({{59.196,0},{59.46,.48},{59.64,.26},{59.826,0},{60.298,0},{60.82,.6},{61.21,0},{61.74,0},{62.22,.68},{62.57,0}});
 float land=pulse(59.875,.054)+pulse(61.25,.049)+pulse(62.625,.055);
 V c={(.153f+.021f*sinf(T*3.6f))*h,9+h,60+.72f*h};
 Axis glass=world.at(c,.061f,tilt,-.32f*tilt-.017f*land);
 int take=T<60.0f?0:T<61.33f?1:2;
 float level=take==0?key({{58.333,.31},{58.63,.31},{59.123,.91},{59.365,.91},{59.58,0}}):
             take==1?key({{60.0,.87},{60.48,.87},{60.785,0}}):
                     key({{61.33,.82},{61.87,.82},{62.11,0}});
 claspCup(glass,-1,hand,level);
 V handPos=glass({8.41f,2.57f,1.91f});
 sleeve({28,36,107},{33,19+h*.73f,87+.7f*h},handPos,indigo);
 servingTray();
 cup(world.at({-15.f,9,51.f}),take==0?.84f:0.f);
 cup(world.at({12.f,9,50.41f}),take<2?.79f:0.f);
 if(T<59.54)pourFromFlask(level);
 lens.steam=F{c.x,c.y+4.1f,c.z,.073f+level*.21f};
}
