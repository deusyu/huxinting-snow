// 湖心亭看雪 | Lake, shore and boat. Geometry is built in metres, with Y up.
// One moving camera and a shallow reflected pass keep water, lamp-light and
// the interactive orbit in agreement. No photographic plates are needed.
import * as T from './vendor/three.module.js'
import {gathering} from './welcome.js'
import {mooring,onboard,ferryman} from './voyage.js'

import {shape,snow,timber,dark,stone,iron,gold,vec,clamp,mix,ease,rng} from './geometry.js'
import {tree,house,skiff,crew,lamp,ferrymanHead} from './details.js'
const {sin,cos,PI,sqrt,exp}=Math, tau=PI*2
function noiseMap(random){
 let buf=new Uint8Array(256*256)
 for(let i=0;i<buf.length;i++) buf[i]=random()*256
 let m=new T.DataTexture(buf,256,256,T.RedFormat)
 m.magFilter=T.LinearFilter;m.minFilter=T.LinearMipmapLinearFilter;m.wrapS=m.wrapT=T.RepeatWrapping
 m.generateMipmaps=m.needsUpdate=true
 return m
}
// Continuous mountain profiles on a cylinder. Each octave displaces the
// previous one; this keeps long washes and tiny scallops on the same ridge.
function ridges(random){
 const n=4096, data=new Uint8Array(n*4)
 for(let j=0;j<4;j++){
  let row=new Float32Array(n)
  for(let k=4;k<=n;k*=2){
   const samples=Array.from({length:k},()=>random()-.5)
   for(let i=0;i<n;i++){
    let x=i*k/n,a=x|0
    row[i]+=mix(samples[a],samples[(a+1)%k],mix(x-a,ease(0,1,x-a),.48))*(k/20)**(k<20?.38:-.76)
   }
  }
  for(let i=0;i<n;i++) data[i*4+j]=255*clamp(.52+.39*row[i])
 }
 let m=new T.DataTexture(data,n,1)
 m.wrapS=T.RepeatWrapping;m.magFilter=m.minFilter=T.LinearFilter;m.needsUpdate=true
 return m
}
const library=`
uniform float seconds, pale, wash;
uniform vec3 mist;
uniform sampler2D grain;
float noise2(vec2 p){return texture(grain,p/256.).r-.5;}
float fractal(vec2 p){
 mat2 m=mat2(1.49,1.5,-1.5,1.49);
 return noise2(p)+.48*noise2(m*p)+.22*noise2(m*m*p)+.11*noise2(9.8*p);
}
float paper(){
 vec2 p=gl_FragCoord.xy;
 return (texture(grain,p/256.).r+texture(grain,p/112.).r-1.)*.016;
}`
const skyFrag=library+`
uniform sampler2D ridges;
varying vec3 ray;
void main(){
 vec3 d=normalize(ray);
 float a=atan(d.x,-d.z)/6.2831853,y=d.y;
 vec2 p=vec2(a,y)*vec2(77.,14.);
 float cloud=fractal(p-vec2(seconds*.033,0.));
 float veil=fractal(p*vec2(1.8,4.9)+vec2(-seconds*.071,42.));
 float depth=smoothstep(.015,.37,y);
 float dawn=exp(-42.*(a+.045)*(a+.045)-9.*(y-.19)*(y-.19));
 vec3 c=mist-vec3(.245,.215,.176)*depth+.074*cloud+.034*veil+vec3(.097,.067,.038)*dawn;
 vec4 ranges=texture(ridges,vec2(a+.5,.5));
 float ink=fractal(p*4.1+vec2(0.,cloud*1.3));
 for(int i=0;i<4;i++){
   float s=float(i),h=(ranges[i]*.307+.023)*(1.-.256*s),k=h-y;
   float fade=smoothstep(.0,h*.67+.02,y+.029*veil+.017*cloud);
   float edge=smoothstep(-.0016,.0016,k);
   vec3 tint=mist-vec3(.23,.212,.185)-s*.046+ink*.117+.095*veil;
   tint+=.068*exp(-abs(k)*35.);
   c=mix(c,tint,fade*edge*(.33+.12*s)*(1.-wash*.54));
 }
 float hillMist=(1.-smoothstep(.0,.064,abs(y)))*(.87+.33*veil);
 c=mix(c,mist,hillMist);
 gl_FragColor=vec4(c+paper(),1.);
}`
const lakeFrag=library+`
uniform sampler2D reflection;
uniform vec2 hull, lamp;
uniform float onBoat;
varying vec3 pos;
varying vec4 coord;
float bell(float x){return exp(-x*x);}
// A lamp breaks up into glints along the viewer-light axis, as small tilted
// patches of the lake reflect the flame. The broad lobe sits behind the core.
float streak(vec2 point,vec2 n,float power) {
 vec2 eye=cameraPosition.xz-point;
 float depth=length(eye);
 vec2 u=eye/max(depth,.01),v=pos.xz-point;
 float side=dot(v,vec2(u.y,-u.x)),z=dot(v,u);
 float width=.105+.018*abs(z);
 float k=side/width+1.47*n.x;
 float base=exp(-abs(z)/(.205*depth+.3))*smoothstep(-.38,.65,z);
 float fire=.13*bell(k*.56)+bell(k)*(.09+smoothstep(-.25,.69,n.y+.11));
 return power*base*fire;
}
void main(){
 vec2 r=pos.xz,dir=cameraPosition.xz-r;
 float len=length(dir),dip=atan(cameraPosition.y,len);
 vec2 uv=coord.xy/coord.w*.5+.5;
 float distanceFade=1.-smoothstep(39.,195.,len);
 float rip=fractal(r*vec2(.42,1.6)+vec2(seconds*.18,.21*seconds));
 float chop=noise2(r*vec2(5.,22.)+vec2(.3,seconds*.64+rip*1.8));
 float wave=fractal(r*vec2(1.61,8.)-vec2(seconds*.55,seconds*.38));
 // Crossing sets of capillary waves: prefer the one facing the viewer,
 // without rotating either field when the visitor looks out from the bow.
 float crosswind=smoothstep(.22,.86,abs(dir.x)/max(len,.01));
 float surface=noise2(r.yx*vec2(1.95,9.3)-vec2(seconds*.11,seconds*.45));
 wave=mix(wave,surface,crosswind*.91);
 vec2 b=r-hull;
 vec2 f=normalize(lamp-hull+vec2(.0001));
 vec2 keel=vec2(dot(f,b),dot(f,vec2(-b.y,b.x)));
 float wake=abs(keel.y)-.42+.18*keel.x;
 float foam=onBoat*bell(wake/(.25+.042*abs(keel.x)))*sin(22.*wake+rip*1.8+seconds*2.7)*smoothstep(0.,.9,-keel.x)*exp(-abs(keel.x)*.125);
 // Two overlapping rings grow and die where the scull enters the water.
 vec2 fromBlade=keel-vec2(-2.42,-1.82);
 float rings=0.;
 for(int i=0;i<2;i++){
  float phase=fract(.187*seconds+.5*float(i));
  float dist=length(fromBlade+vec2(phase*3.35,.0));
  float x=dist-phase*2.2;
  rings+=bell(x/(.115+.25*phase))*cos(x*34.+rip*.28)*smoothstep(0.,.07,phase)*(1.-smoothstep(.14,.61,phase));
 }
 float disturbed=foam*.39+rings*onBoat*.47;
 vec2 n=vec2(rip*.43+chop*.24,wave*.76+rip*.44+chop*.46+disturbed);
 // Compress ripple displacement towards the horizon. A depth-independent
 // offset used to cut little gaps through the underside of the skiff.
 float rippleScale=mix(.23,1.,smoothstep(.01,.33,dip));
 vec2 offset=n*vec2(.0078,.037)*rippleScale*(.36+.64*distanceFade);
 vec3 image=texture(reflection,clamp(uv+offset,.001,.999)).rgb;
 float fade=smoothstep(.0,.52,dip);
 vec3 tint=mist-vec3(.29,.315,.308)*(.915+pale*.21)*fade;
 float shimmer=fractal(r*.078+seconds*.014);
 vec3 c=mix(tint,image,mix(.61,.28,fade));
 c+=.048*shimmer+.032*rip+.025*wave+.072*disturbed;
 float crest=wave+.65*chop+.83*disturbed;
 c+=vec3(.082,.113,.13)*smoothstep(.40,.91,crest);
 c*=1.-.23*(1.-pale)*smoothstep(.012,.33,dip);
 c+=vec3(1.,.567,.218)*(onBoat*streak(lamp,n,.88)+streak(vec2(12.,-22.),n,.37)+(1.-onBoat)*streak(vec2(-33.,5.),n,.32));
 c*=1.-onBoat*.55*bell(keel.x/3.02)*bell(keel.y/.77);
 c=mix(c,mist,smoothstep(0.,1.,1.-distanceFade)*.87);
 gl_FragColor=vec4(c+paper(),1.);
}`
const vertex=`
attribute vec4 pigment;
varying vec4 ink;
varying vec3 pos,norm,local;
void main(){
 ink=pigment;
 local=position;
 pos=(modelMatrix*vec4(position,1.)).xyz;
 norm=mat3(modelMatrix)*normal;
 gl_Position=projectionMatrix*viewMatrix*vec4(pos,1.);
}`
const modelFrag=library+`
varying vec4 ink;
varying vec3 pos,norm,local;
uniform vec3 lightPos,stovePos;
uniform float onBoat;
uniform vec3 boatman;
// Fade each thread independently at its Nyquist limit.
float silk(float f){return cos(f*6.283185)*(1.-smoothstep(.19,.51,fwidth(f)));}
void main(){
 vec3 n=normalize(norm)*(gl_FrontFacing?1.:-1.);
 float depth=length(cameraPosition-pos);
 vec3 view=(cameraPosition-pos)/max(depth,.001);
 vec3 moon=normalize(vec3(-.52,.74,.421));
 float diffuse=clamp(dot(n,moon),0.,1.);
 float facing=clamp(dot(view,n),0.,1.);
 float rim=pow(1.-facing,3.);
 float nearby=1.-smoothstep(7.,22.,depth);
 // Local coordinates keep snow, grain and fibres attached to the moving props.
 vec2 trace=local.xy+local.zz*vec2(.71,.53);
 float paperNoise=fractal(trace*9.2);
 float grainy=noise2(trace*166.);
 float fire=.986+.026*sin(seconds*4.7)+.017*sin(9.*seconds);
 vec3 l=lightPos-pos;
 float l2=dot(l,l);
 float lampFacing=clamp(dot(n,l)*inversesqrt(max(l2,.0001)),.0,1.);
 vec3 glow=vec3(1.,.518,.216)*fire;
 float wind=clamp((pos.y-.07)*3.,0.,1.);
 vec3 keyColor=mix(vec3(.37,.49,.64),vec3(.81,.921,1.05),.13+.87*diffuse);
 vec3 c=ink.rgb*(keyColor+grainy*.075+paperNoise*.062+.24*pale);
 float highlight=pow(max(.0,dot(n,normalize(moon+view))),18.);
 float frost=smoothstep(.64,.76,ink.b)*smoothstep(.58,.7,ink.r);
 if(ink.a>1.25){
  float ember=.56+.25*sin(1.7*seconds)+.21*sin(2.23*seconds+17.*local.x);
  c=mix(vec3(.72,.166,.03),vec3(1.2,.685,.26),ember+.5*paperNoise+.41*grainy);
 }else if(ink.a>1.15){
  // Transmitted lantern light falls off vertically, revealing the ribs and
  // woven silk against the brightest part of the mantle.
  float edge=length(local.y+.526)/.342;
  float angle=atan(local.z,local.x);
  vec2 fibre=vec2(angle*.202,local.y);
  float threads=silk(fibre.x*317.+.1*grainy)*.029+silk(fibre.y*393.)*.019;
  float pulp=fractal(fibre*vec2(62.,104.))*.14+paperNoise*.082+grainy*.17;
  float band=cos(local.y*223.)*.019+cos(angle*23.)*.015;
  float core=clamp(.146+.784*sqrt(facing)-.59*edge*edge+pulp+threads+band,.0,1.);
  c=mix(vec3(.67,.219,.059),vec3(1.,.978,.747),core);
  c.r+=.26*core;
  c*=.985+.015*fire;
 }else if(ink.a>1.04){
  // Amber mulberry paper is brightest below the centre of each lattice.
  float span=abs(local.z)>1.65?local.x:local.z;
  float x=span-.93*floor(span/.93+.5);
  float y=local.y-1.53;
  float pool=.62*exp(-2.1*x*x-2.7*y*y)+.13*cos(span*2.4);
  float veins=fractal(vec2(span,local.y)*vec2(28.,39.))*.125+grainy*.154;
  c=mix(vec3(.677,.237,.077),vec3(1.13,.759,.39),.285+pool+veins+.083*paperNoise);
  c*=fire*mix(.78,1.,sqrt(facing));
 }else if(ink.a>.0){
  c=mix(c,ink.rgb*(.64+.43*max(.0,dot(n,view))+.16*paperNoise+grainy*.078)*fire,min(ink.a,1.));
 }else{
  // Dark glaze on a tile is mostly diffuse, with a cold, chipped rim.
  if(ink.a<-.4){
   float glint=pow(max(0.,dot(n,normalize(moon+view))),72.);
   float mineral=fractal(trace*112.);
   float chips=.82+min(.2,grainy*.49+.23*mineral);
   if(ink.a< -1.5){
    // Frosted edges, a clear core and thin internal striations.
    float needles=fractal(trace*vec2(670.,18.));
    float shear=clamp(abs(dot(view,n))+.18*needles,0.,1.);
    float sparkle=pow(max(0.,1.-abs(shear-.74)),20.);
    float milk=.27+.24*diffuse+.35*rim+.25*sparkle+.13*needles;
    c=mix(vec3(.053,.154,.212),vec3(.728,.891,.99),milk);
    c+=vec3(.61,.8,.97)*(.28*glint+.32*highlight);
    c+=glow*.12*pow(shear,3.);
   }else{
    c=ink.rgb*(vec3(.414,.568,.672)*(.55+.76*diffuse)+.18*mineral+.111*grainy);
    c+=vec3(.46,.632,.82)*chips*(.185*rim+.42*glint+.219*highlight);
    c+=vec3(.016,.029,.046)*diffuse;
   }
  }else if(frost>.45){
   // Cool diffuse scatter and small crystallites on sheltered snow.
   // Three projections prevent elongated streaks along the snowy rafters.
   vec3 wt=n*n;
   float fluff=dot(wt,vec3(noise2(local.zy*104.),noise2(local.xz*104.),noise2(local.xy*104.)));
   float micro=dot(wt,vec3(noise2(local.zy*411.),noise2(local.xz*411.),noise2(local.xy*411.)));
   vec3 diffuseSnow=mix(vec3(.31,.414,.538),vec3(.815,.88,.931),clamp(.04+.75*diffuse+.12*n.y,.0,1.));
   c=diffuseSnow+.054*paperNoise+.106*fluff+.126*micro+.097*pale+.066*rim;
   float crystals=smoothstep(.38,.48,noise2(trace*813.));
   c+=vec3(.81,.92,1.)*crystals*(.16+.55*highlight);
  }else{
   float fibre=fractal(trace*vec2(4.,58.)+paperNoise*.21);
   float pores=noise2(trace*vec2(14.,741.)+.4*fibre);
   c*=.851+.211*fibre+.096*grainy+.185*pores;
   c+=vec3(.54,.716,.827)*(.042*highlight+.115*rim)*nearby;
   c*=.63+.37*wind;
  }
  // Warm bounce on adjacent skin, wooden uprights, and the snow on the sill.
  float lit=(.093+.98*lampFacing)/(1.+4.11*l2);
  // The hand warmer underlights the scholar's wrists, chin and collar.
  vec3 heater=stovePos-pos;
  float warmth=onBoat*max(0.,.24+dot(n,heater)*inversesqrt(.002+dot(heater,heater)));
  c+=vec3(.43,.128,.041)*warmth/(1.+35.*dot(heater,heater));
  if(onBoat<.5){
   float dy=max(.0,abs(pos.y-1.65)-.72);
   float dx=max(.0,abs(pos.x+33.)-2.32);
   float dz=abs(abs(pos.z-5.)-1.75);
   lit=(.115+.115*max(-n.y,0.))/(1.+5.6*(dx*dx+dy*dy+dz*dz));
  }
  // Warm reflection under the brim, screened outside the helmsman's face.
  vec3 cheek=pos-boatman;
  float underHat=onBoat*(1.-smoothstep(.024,.139,dot(cheek,cheek)));
  c+=vec3(.113,.062,.034)*underHat*(.52+.68*max(0.,facing-.4*n.y));
  // A low light in the pavilion spills out through the bay facing the boat.
  vec3 coals=vec3(12.,1.23,-22.)-pos;
  float d2=dot(coals,coals);
  if(d2<10.){
   float face=max(0.,dot(n,coals)*inversesqrt(.001+d2));
   vec3 warmth=vec3(1.,.425,.15)*fire;
   c+=warmth*(.058+.73*face)/(1.+3.85*d2);
   c+=warmth*.045*(1.-smoothstep(1.8,3.15,length(coals)));
  }
  c+=glow*lit*mix(.925,.54,frost);
 }
 float fog=1.-exp(-max(.0,depth-4.)*(.0065+wash*.018)*(1.0+.6*exp(-max(pos.y,0.)*.71)));
 float bridgeHaze=(1.-smoothstep(4.,7.,abs(pos.z+55.)))*(.23+.61*smoothstep(21.,48.,abs(pos.x+22.)));
 fog=mix(fog,1.,bridgeHaze);
 c=mix(c,mist,clamp(fog+.014*paperNoise,0.,1.));
 gl_FragColor=vec4(c+paper(),1.);
}`
function island(g,R) {
 const {box,orb,rod,grid}=g
 for(let i=0;i<165;i++){
  let a=tau*R(),r=3.2+R()*1.86,x=r*cos(a),z=r*sin(a),y=.03+.5*R()*(5.3-r)
  // Leave a channel to the stone stair. Vary the cap and outcrop
  // together, so the edge of the snow follows the stone below.
  if(x<0&&Math.abs(z*.924+x*.383)<1.03)continue
  const tilt=.17*sin(i*17.27), ry=y*.6+.044,top=y*.47
  const radius=(u,v)=>1+.17*cos(3*u+2*i+v*.3)+.124*cos(5*u-6*i)+.07*cos(9*u+v)
  const rock=(u,v,cap)=>{
   u*=tau
   const h=cap?.33+.67*v:v*1.38-.38
   const s=radius(u,v)*Math.pow(Math.max(0,1-h*h),cap?.41:.26)*(cap?1.016:1)
   return [x+.63*s*sin(u),top+h*ry+s*tilt*cos(u)+(cap?.083+.03*sin(4*u)*s:0),z+.53*s*cos(u)]
  }
  grid(10,4,(u,v)=>rock(u,v,false),i%2?stone:0x454953)
  grid(12,5,(u,v)=>rock(u,v,true),snow)
 }
 for(let [x,z,h] of [[-3.25,-.9,3.35],[3.8,-.91,5.3],[2.71,-3.2,3.2]]) tree(g,R,x,.7,z,h)
 for(let i=0;i<4;i++)rod([0,i*.22,0],[0,i*.22+.23,0],3.49-i*.21,3.51-i*.21,i===3?snow:stone,8)
 box(0,.86,0,4.23,.14,4.23,timber)
 box(0,.936,0,2.74,.012,2.81,0x762e25)
 for(let j=0;j<6;j++){
  const s=2.57+j*.43, y=.84-j*.145
  const stair=(u,v,h)=>[-.92388*(s+v*.46)+.383*(1-2*u),y+h,.383*(s+v*.46)+.92388*(1-2*u)]
  grid(1,1,(u,v)=>stair(u,v,0),stone)
  grid(1,1,(u,v)=>stair(u,1,-.18*v),dark)
  for(let side of [0,1]){
   grid(1,1,(u,v)=>stair(side,v,-.19*u),stone)
   grid(7,5,(u,v)=>stair(side+(1-2*side)*u*(.22+.06*sin(v*5.7+j)),v,.01+.051*sin(PI*u)),snow)
  }
 }
 for(let j=0;j<8;j++){
  const a=tau*j/8
  const p=(r,y,b=0)=>[r*cos(a+b),y,r*sin(a+b)]
  rod(p(2.35,.8),p(2.35,3.61),.116,.1,timber)
  rod(p(2.35,.87),p(2.35,1.14),.16,.153,stone)
  const between=(t,y,r=2.36)=>p(r,y).map((v,i)=>mix(v,p(r,y,PI/4)[i],t))
  for(let k=0;k<6;k++){
   const field=(x,y)=>between((k+x)/6,y)
   rod(field(0,3.06),field(1,3.06),.028,.028,timber,6)
   rod(field(0,3.06),field(0,3.24),.018,.018,dark,6)
   for(let side of [0,1]){
    rod(field(side,3.155),field(.5,3.06),.014,.014,timber,5)
    rod(field(side,3.155),field(.5,3.25),.014,.014,timber,5)
   }
   if(j!==3)rod(field(.5,1.04),field(.5,1.46),.027,.03,timber,6)
  }
  for(let side of [0,1]){
   const end=side?-.27:.27
   rod(between(side,2.65),between(side+end,3.21),.057,.103,timber)
   rod(between(side,2.86),between(side+end,3.21),.054,.06,dark)
   for(let k=0;k<3;k++)rod(between(side,3.06+.082*k),between(side+end*(.57+k*.33),3.06+.082*k),.061,.069,timber)
  }
  for(let k=0;k<9;k++)rod(between(k/9,4.56,1.77),between(k/9,5.02,1.77),.021,.022,timber,5)
  for(let y of (j===3?[3.28,3.55]:[1.05,1.45,1.51,3.28,3.55])) rod(p(2.36,y),p(2.36,y,PI/4),.066,.066,y===1.51?snow:timber)
  if(j%2===0) {
   const [x,,z]=p(1.88,2.61)
   orb(x,2.61,z,.16,.277,.16,0xffc87c,1,16)
   for(let y of [2.341,2.877])rod([x,y-.03,z],[x,y+.03,z],.074,.077,gold)
   rod([x,2.32,z],[x,2.1,z],.014,.028,0x8e3523)
   for(let i=0;i<10;i++){
    const u=i*tau/10
    grid(1,10,(q,t)=>[x+.16*sin(t*PI)*cos(u+q*.057),2.61+.278*cos(t*PI),z+.16*sin(t*PI)*sin(u+q*.057)],0xa86a3a)
   }
   rod(p(1.88,2.88),p(1.88,3.76),.012,.014,timber)
  }
  for(let [r,y,h] of [[3.55,3.46,1.52],[2.69,5.07,1.86]]){
   function tile(u,v,b=0){
    let x=r*(.015+.985*v),dx=mix(1,.7071,u),dz=.7071*u
    return [(dx*cos(a)-dz*sin(a))*x,y+h*(1-v)**2+.47*(2*u-1)**4*v**4+b,(dx*sin(a)+dz*cos(a))*x]
   }
   grid(28,16,(u,v)=>tile(u,v),snow)
   grid(28,1,(u,v)=>tile(u,1,-.16*v),dark)
   grid(28,12,(u,v)=>tile(u,v,-.153),timber)
   for(let k=0;k<12;k++)rod(tile(0,k/12,.06),tile(0,(k+1)/12,.06),.087,.087,dark)
   rod(tile(0,1,.063),tile(0,1.057,.14),.092,.012,dark)
   for(let i=0;i<19;i++){
    let [x,y,z]=tile(i/19,1)
    orb(x,y-.05,z,.082,.076,.082,iron,0,6)
   }
  }
 }
 rod([0,3.94,0],[0,5.35,0],1.74,1.74,timber,8)
 rod([0,4.57,0],[0,4.98,0],1.75,1.75,0xee9c54,8,.89)
 rod([0,6.9,0],[0,7.65,0],.173,.026,gold)
 orb(0,7.14,0,.196,.19,.195,gold)
}
function causeway(g,R){
 const {rod,grid,box}=g
 for(let s of [-1,1]){
  const path=(x,y,z)=>[s*(9.99+x*41),y-1.15*ease(.66,1,x),z-x*x*4.8]
  grid(28,1,(u,v)=>path(u,.8,3.24*(v-.5)),snow)
  for(let q of [-1,1])grid(28,1,(u,v)=>path(u,mix(-.37,.77,v),1.53*q),stone)
  for(let i=0;i<8;i++)tree(g,R,s*(11+R()*35),.72,.36,1.5+R()*2.18)
 }
 const deck=x=>.81+3.41*exp(-.0235*x*x)
 grid(96,1,(u,v)=>[(u-.5)*20,deck((u-.5)*20),v*3.21-1.605],snow)
 for(let s of [-1,1]){
  grid(96,1,(u,v)=>{let x=(u-.5)*20;return [x,mix(sqrt(Math.max(0,12.12-x*x))-.1,deck(x),v),s*1.54]},stone)
  for(let i=-10;i<=10;i++){
   rod([i,deck(i),s*1.46],[i,deck(i)+.47,s*1.46],.069,.068,dark)
   if(i<10)rod([i,deck(i)+.46,s*1.46],[i+1,deck(i+1)+.46,s*1.46],.085,.085,snow)
  }
 }
 grid(48,1,(u,v)=>[3.48*cos(PI*u),3.48*sin(PI*u)-.099,(v-.5)*3.1],dark)
}
// Shape-preserving cubic, flat through extrema. Log radius keeps the apparent
// speed continuous from lantern fibres to the hundred-metre view of the lake.
function shot(keys,t){
 let i=0
 while(i+2<keys.length && t>keys[i+1][0])i++
 const dt=keys[i+1][0]-keys[i][0],u=clamp((t-keys[i][0])/dt),v=1-u
 return keys[0].slice(1).map((_,j)=>{
  let val=k=>j===2?Math.log(keys[k][j+1]):keys[k][j+1]
  function slope(k){
   if(!k||k===keys.length-1)return 0
   const a=(val(k)-val(k-1))/(keys[k][0]-keys[k-1][0])
   const b=(val(k+1)-val(k))/(keys[k+1][0]-keys[k][0])
   return a*b<=0?0:2*a*b/(a+b)
  }
  const x=mix(val(i),val(i+1),u*u*(3-2*u))+u*v*dt*(v*slope(i)-u*slope(i+1))
  return j===2?exp(x):x
 })
}
const coverFrame=[4.41,2.07,9.42,.109,.134,1.54]
const cottageShots=[
 // Start within a handspan of the lotuses. Pass below the eave before
 // focusing on the window; do not cut until the silence after 俱绝.
 [0,2.128,2.908,.418,.248,-.036,2.744],
 [1.56,2.154,2.901,.513,.223,-.058,2.739],
 [3.55,2.294,2.787,1.28,.166,-.153,2.573],
 [5.92,1.968,2.16,3.27,.187,-.073,1.87],
 [8.27,2.36,1.94,5.98,.203,.012,1.77],
 [10.9,3.91,1.89,9.44,.117,.097,1.31],
 [14.99,5.87,1.74,12.04,.035,.127,1.04]
]
const departShots=[
 [15,-1.68,1.18,3.62,.19,.202,0],
 [17.4,-.1,1.01,6.58,.09,.17,0],
 [18.7,1.5,1.18,4.11,.02,.134,0],
 [20.3,2.19,1.49,1.91,-.15,.038,0],
 [22.37,2.36,1.644,.674,-.26,.009,0],
 [23.42,2.36,1.644,1.08,-.191,.012,0],
 [25.26,2.06,1.448,3.23,-.09,.087,0],
 [27.81,1.16,1.02,7.93,.034,.167,0],
 [30.8,3.9,1.96,36,.072,.173,-2.16],
 [33.6,6.22,2.91,60.2,.084,.167,-4.61],
 [37.8,7.03,3.06,68.4,.062,.162,-5.8],
 [41.5,6.81,2.74,53.2,.026,.173,-5.93],
 [44.6,5.89,2.17,32.1,-.041,.189,-5.87],
 [46.5,5.43,2.08,24.3,-.083,.202,-5.94]
]
const returnShots=[
 [69,2.36,1.618,1.93,.03,.093,0],
 [70.2,1.41,1.23,3.66,.064,.166,0],
 [72.5,-.13,1.04,7.09,.106,.193,0],
 [74,-.32,1.3,9,.167,.174,0],
 [77.5,-6.12,2.17,37.7,.146,.148,-3.2],
 [81.4,-11.9,2.82,58.1,.099,.151,-4.02],
 [83.71,-13.3,2.89,61.2,.084,.151,-4.42]
]
// One depth resolve for two close-up effects. World units keep the shadow
// under a tile a few millimetres wide even on a portrait phone.
function makeOptics(renderer){
 const buffer=new T.WebGLRenderTarget(1,1,{
  samples:2,minFilter:T.LinearMipmapLinearFilter,generateMipmaps:true,depthTexture:new T.DepthTexture(1,1,T.UnsignedIntType)
 })
 const U={frame:{value:buffer.texture},zMap:{value:buffer.depthTexture},
  fov:{value:new T.Vector2()},clipRange:{value:new T.Vector2()},pixel:{value:new T.Vector2()},
  focus:{value:1},aperture:{value:0}}
 const mat=new T.ShaderMaterial({
  uniforms:U,depthTest:false,depthWrite:false,
  vertexShader:`varying vec2 st;void main(){st=uv;gl_Position=vec4(position.xy,0.,1.);}`,
  fragmentShader:`
   varying vec2 st;
   uniform sampler2D frame,zMap;
   uniform vec2 fov,clipRange,pixel;
   uniform float focus,aperture;
   float depthAt(vec2 uv){
    float z=texture(zMap,uv).r;
    return clipRange.x*clipRange.y/mix(clipRange.y,clipRange.x,z);
   }
   vec3 eyePoint(vec2 uv,float z){return vec3((uv-.5)*fov,-1.)*z;}
   const mat2 turn=mat2(-.737369,.67549,-.67549,-.737369);
   void main(){
    float z=depthAt(st);
    vec3 p=eyePoint(st,z);
    vec3 normal=cross(dFdx(p),dFdy(p));
    normal*=inversesqrt(max(1.e-17,dot(normal,normal)));
    vec3 c=textureLod(frame,st,0.).rgb;
    // Contact shadows. Sample in a tight spiral with a distance cut-off to
    // avoid tracing a dark outline around silhouettes against the sky.
    if(z<14.){
     float occ=0.;
     float radius=clamp(.026*z,.012,.123);
     vec2 v=vec2(.89,.456);
     for(int i=0;i<10;i++){
      float r=(float(i)+1.)*.095;
      vec2 q=st+v*(radius*r)/(z*fov);
      vec3 d=eyePoint(q,depthAt(q))-p;
      float len=length(d);
      occ+=max(.0,dot(normal,d)/max(len,.0001)-.10)*(1.-smoothstep(radius*.56,radius*1.55,len));
      v=turn*v;
     }
     c*=1.-min(.44,occ*.136)*(1.-smoothstep(7.,14.,z));
    }
    // Thin lens. A near, in-focus silhouette must never bleed into a
    // defocused patch behind it. Keep the whole lake sharp in free view.
    float blur=aperture*smoothstep(.102,.84,abs(1.-focus/z));
    if(blur>.45){
     vec2 v=vec2(.6,.8);
     float level=max(.0,log2(blur*.55));
     vec3 sum=c*c;
     float weights=1.;
     for(int i=0;i<9;i++){
      vec2 q=st+v*pixel*blur*sqrt((float(i)+.5)/9.);
      float dz=depthAt(q);
      float k=smoothstep(.06,.26,abs(1.-focus/dz));
      vec3 tap=textureLod(frame,q,level).rgb;
      sum+=tap*tap*k;
      weights+=k;
      v=turn*v;
     }
     c=mix(c,sqrt(sum/weights),smoothstep(.45,1.22,blur));
    }
    // Gather only warm light. Snow and mist retain their deep blue shadows.
    float scale=log2(1./(540.*pixel.y));
    vec3 aura=textureLod(frame,st,3.27+scale).rgb*.51+textureLod(frame,st,4.28+scale).rgb*.49;
    float warm=smoothstep(.017,.57,aura.r-aura.b)*aura.r;
    c+=vec3(.114,.048,.019)*warm*(1.-.85*c);
    gl_FragColor=vec4(c,1.);
   }`
 })
 const plane=new T.Mesh(new T.PlaneGeometry(2,2),mat)
 plane.frustumCulled=false
 const screen=new T.Camera()
 return {
  draw(scene,camera,target,light){
   const {width:w,height:h}=renderer.domElement
   buffer.setSize(w,h)
   U.pixel.value.set(1/w,1/h)
   U.clipRange.value.set(camera.near,camera.far)
   const m=camera.projectionMatrix.elements
   U.fov.value.set(2/m[0],2/m[5])
   const offset=light ? .215*(1-ease(.07,.59,target.distanceTo(light))) : 0
   const d=camera.position.distanceTo(target)-offset
   U.focus.value=d
   U.aperture.value=(1-camera.userData.freeView)*h*.0115/(1+.29*d)*(1-ease(5,10,d))
   renderer.setRenderTarget(buffer)
   renderer.render(scene,camera)
   renderer.setRenderTarget(null)
   renderer.render(plane,screen)
  },
  dispose(){plane.geometry.dispose();mat.dispose();buffer.dispose()}
 }
}
function snowfall(parent,R,U){
 const geo=new T.BufferGeometry(),points=new Float32Array(18400*3)
 for(let i=0;i<points.length;i++)points[i]=R()
 geo.setAttribute('position',new T.BufferAttribute(points,3))
 const m=new T.ShaderMaterial({
  transparent:true,depthWrite:false,uniforms:U,
  vertexShader:`
  uniform float seconds,px;
  uniform vec3 lightPos;
  varying vec4 tint;
  varying vec2 axis;
  void main(){
   float seed=position.x,k=fract(seed*439.7);
   float field=mix(6.,32.,step(.29,k));
   float a=seconds*(1.1+k*.79)+seed*613.;
   float drift=.17*seconds+.192*sin(a)+.19*cos(.72*seconds+position.y*14.);
   float fall=(.263+.303*k+.15*position.z)*seconds;
   vec3 wind=vec3(drift,-fall+.024*sin(1.93*a),.14*cos(seed*470.+seconds*1.2));
   vec3 q=mod(position*field+wind-cameraPosition,field)-field*.5;
   vec3 at=cameraPosition+q;
   vec4 p=viewMatrix*vec4(at,1.);
   float d=max(.02,-p.z);
   gl_Position=projectionMatrix*p;
   float size=.0024+.012*k+.003*position.z+.007*smoothstep(.91,1.,fract(89.*seed));
   float blur=1.-smoothstep(.14,.99,d);
   gl_PointSize=clamp(px*(size+.008*blur)/d,1.,px*.045);
   float fade=(1.-smoothstep(.33,.5,length(q)/field))*smoothstep(.08,.47,d);
   float light=1./(1.+4.6*dot(lightPos-at,lightPos-at));
   float opacity=fade*(.64+.472*k+.32*position.y)*(.86+.14*sin(a))*(1.-.59*blur);
   tint=vec4(mix(vec3(.847,.943,1.),vec3(1.,.706,.343),light),opacity);
   axis=vec2(.28*cos(a),.077+.42*(1.-blur)*position.z);
  }`,
  fragmentShader:`
   varying vec4 tint;
   varying vec2 axis;
   void main(){
    vec2 p=gl_PointCoord-.5;
    p.x=(p.x+p.y*axis.x)*(1.+axis.y);
    gl_FragColor=vec4(tint.rgb,tint.a*(1.-smoothstep(.057,.49,length(p))));
   }`
 })
 const snow=new T.Points(geo,m);snow.frustumCulled=false;snow.renderOrder=3
 parent.add(snow)
 return snow
}
export async function createScene(canvas){
 const R=rng(163212),scene=new T.Scene(),camera=new T.PerspectiveCamera(40,1,.032,780)
 const renderer=new T.WebGLRenderer({canvas,alpha:false,antialias:false,powerPreference:'low-power'})
 renderer.setPixelRatio(1)
 const optics=makeOptics(renderer)
 const mirror=new T.WebGLRenderTarget(32,32), reflected=camera.clone()
 const U={grain:{value:noiseMap(R)},ridges:{value:ridges(R)},seconds:{value:0},pale:{value:0},wash:{value:0},
  mist:{value:vec()},hull:{value:new T.Vector2()},lamp:{value:new T.Vector2()},
  boatman:{value:vec()},lightPos:{value:vec()},stovePos:{value:vec()},reflection:{value:mirror.texture},px:{value:1},onBoat:{value:0}}
 const mat=new T.ShaderMaterial({vertexShader:vertex,fragmentShader:modelFrag,uniforms:U,side:T.DoubleSide})
 const sky=new T.Mesh(new T.SphereGeometry(480,44,24),new T.ShaderMaterial({
  uniforms:U,depthWrite:false,side:T.BackSide,fragmentShader:skyFrag,
  vertexShader:`varying vec3 ray;void main(){ray=position;gl_Position=projectionMatrix*viewMatrix*vec4(cameraPosition+ray,1.);}`
 }))
 sky.renderOrder=-1;sky.frustumCulled=false;scene.add(sky)
 const water=new T.Mesh(new T.PlaneGeometry(1040,1040),new T.ShaderMaterial({
  uniforms:U,fragmentShader:lakeFrag,
  vertexShader:`varying vec3 pos;varying vec4 coord;
  void main(){
   pos=vec3(position.x,0.,-position.y);
   gl_Position=projectionMatrix*viewMatrix*vec4(pos,1.);
   coord=gl_Position;coord.y*=-1.;
  }`
 }))
 water.frustumCulled=false;scene.add(water)
 const flurries=snowfall(scene,R,U)
 const cottage=shape(scene,mat,g=>house(g,R))
 cottage.position.set(-33,0,5)
 const pavilion=shape(scene,mat,g=>island(g,R))
 pavilion.position.set(12,0,-22)
 // A missing distant figure must never prevent playback of the full room.
 const gatheringReady=gathering(pavilion,mat).catch(e=>console.warn('亭内远景不可用',e))
 const bridge=shape(scene,mat,g=>causeway(g,R))
 bridge.position.set(-22,0,-55)
 const boat=shape(scene,mat,g=>skiff(g,R))
 const light=shape(boat,mat,lamp)
 light.position.set(2.36,2.17,0)
 const rower=shape(boat,mat,g=>crew(g,R,false))
 rower.position.set(-2.355,.94,0)
 const speak=ferryman(shape(rower,mat,ferrymanHead))
 const scholar=shape(boat,mat,g=>crew(g,R,true))
 scholar.position.set(1.55,.72,0)
 const scull=shape(rower,mat,g=>{
  const p=t=>[.545+.076*t,.49+.272*t,.061-.241*t]
  g.rod(p(.56),p(-6.87),.019,.029,timber,12)
  for(let i=0;i<3;i++)g.rod(p(-1.5-i*.08),p(-1.55-i*.08),.028,.028,dark)
  g.grid(28,34,(u,v)=>{
   const [x,y,z]=p(-5.22-1.91*v)
   return [x+.097*sin(tau*u)*sin(PI*v)**.48,y+.021*cos(tau*u),z+.02*cos(tau*u)]
  },0x503934)
 })
 scull.geometry.translate(-.47,-.218,-.302)
 scull.position.set(.47,.218,.302)
 const halo=(parent,x,y,z,size,opacity)=>{
  let sprite=new T.Mesh(new T.PlaneGeometry(1,1),new T.ShaderMaterial({
   uniforms:{size:{value:size},opacity:{value:opacity}},
   transparent:true,depthWrite:false,blending:T.AdditiveBlending,
   vertexShader:`uniform float size;varying vec2 st;void main(){
    st=uv-.5;vec4 p=modelViewMatrix*vec4(0.,0.,0.,1.);
    p.xy+=position.xy*size;
    p.z+=min(-p.z*.56,size*.142);
    gl_Position=projectionMatrix*p;
   }`,
   fragmentShader:`varying vec2 st;uniform float opacity;
   void main(){float r=length(st);gl_FragColor=vec4(1.,.544,.229,opacity*(exp(-82.*r*r)+.32*exp(-16.*r*r)));}`
  }))
  sprite.position.set(x,y,z);sprite.frustumCulled=false;parent.add(sprite)
 }
 halo(light,0,-.526,0,2.38,.159)
 halo(pavilion,-.36,1.28,.19,3.16,.244)
 halo(pavilion,0,2.51,1.62,13.4,.171)
 halo(pavilion,0,4.92,1.2,8.7,.142)
 for(let i=-2;i<=2;i++)halo(cottage,i,1.62,2,4.53,.077)
 let W=0,H=0
 function render(t,{yaw=0,pitch=0,zoom=1,ambient=t,view="film",cover=false}={}){
  const w=canvas.width,h=canvas.height
  if(!w||!h)return
  if(w!==W||h!==H){
   W=w;H=h
   renderer.setSize(w,h,false)
   mirror.setSize(Math.round(w*.53),Math.round(h*.53))
   U.px.value=h
  }
  const a=w/h,shore=t<15,away=t>=69
  const pale=away?.19*(1-ease(70,83,t)):ease(25,32,t)*(1-.53*ease(34,46.5,t))
  const wash=away?0:exp(-(((t-31.62)/2.44)**2))
  U.pale.value=pale;U.wash.value=wash;U.seconds.value=ambient
  U.mist.value.set(.288+.515*pale,.381+.456*pale,.446+.402*pale).addScalar(.103*wash)
  U.onBoat.value=shore?0:1
  cottage.visible=shore
  boat.visible=!shore
  const x=away?18+1.32*(t-69):-6+1.073*(t-35)
  boat.position.set(x,.017*sin(ambient*2.71),away?-6.5+.211*(t-69):-2-.2*x)
  boat.rotation.set(.013*cos(ambient*2.01),away?-.192:.196,.009*sin(ambient*3.1))
  const guest=view==='guest'&&!cover
  if(guest&&!shore)mooring(boat,t)
  const stroke=t*2.34
  rower.rotation.set(.04*cos(stroke),-.09+.116*cos(stroke),-.135+.113*sin(stroke))
  scholar.rotation.z=-.042+.009*cos(ambient*1.36)
  // Both palms must stay in contact with the shaft through the stroke.
  scull.rotation.set(.017*cos(stroke),.034*sin(stroke-.2),.017*sin(stroke))
  speak(t,stroke)
  light.rotation.z=.05*sin(ambient*2.07)
  light.rotation.x=.036*cos(ambient*2.1)
  const lamp=light.localToWorld(vec(0,-.526,0))
  U.lightPos.value.copy(shore?vec(-33,1.61,7):lamp)
  rower.localToWorld(U.boatman.value.set(.15,.625,0))
  scholar.localToWorld(U.stovePos.value.set(.417,.308,0))
  U.hull.value.set(boat.position.x,boat.position.z);U.lamp.value.set(lamp.x,lamp.z)
  let [lx,ly,r,az,el,lz]=cover ? coverFrame : shot(shore?cottageShots:away?returnShots:departShots,t)
  let target=vec(lx,ly,lz)
  const tall=clamp((1.58-a)/1.08)
  if(shore){
   const close=1-ease(1.1,6,r)
   target.x=mix(lx,2.94+(lx-2.94)*.49,tall*(1-close))
   if(close>0){
    const limit=mix(Math.PI,.81,close)
    yaw=clamp(yaw,-limit,limit)
    pitch=clamp(pitch,-.74,.41)
    r*=1+.63*tall*close
   }
   target.multiplyScalar(1-.81*(1-close)*ease(.33,1.43,Math.abs(Math.sin(yaw*.5))*1.82))
   target.y=ly
   target.add(cottage.position)
  }else{
   target.x*=1-.28*tall*ease(3,17,r)
   target.add(boat.position)
   target.lerp(lamp,1-ease(1.03,2.95,r))
   if(!away){
    target.x-=tall*(.46*(1-ease(15,17.36,t))+.31*ease(18.8,20.22,t)*(1-ease(20.35,22.04,t)))
    r*=1+.13*tall*ease(18.8,19.89,t)*(1-ease(20.39,22.15,t))
   }
  }
  r*=mix(1,1+.87*tall,ease(1.6,8,r))
  // In portrait, let both travellers enter the frame before approaching the lamp.
  if(!shore)r*=1+1.11*tall*(1-ease(1.12,3.25,r))
  if(!shore)r*=1+1.02*tall*ease(3.5,6.4,r)*(1-ease(9,20,r))
  az+=yaw
  el=clamp(el+pitch,Math.asin(clamp((.34-target.y)/r,-.84,0)),1.45)
  let offset=vec(sin(az)*cos(el),sin(el),cos(az)*cos(el)).multiplyScalar(r)
  camera.position.copy(target).add(offset)
  camera.fov=2*Math.atan(.365/clamp(zoom,.36,4))*180/PI
  camera.userData.freeView=guest?1:0
  if(guest){
   const lens=onboard(t,boat,a,yaw,pitch,zoom,ambient)
   target.copy(lens.target)
   camera.position.copy(lens.eye)
   camera.fov=lens.fov
  }
  camera.aspect=a;camera.updateProjectionMatrix();camera.lookAt(target)
  reflected.copy(camera);reflected.position.y*=-1
  reflected.lookAt(target.x,-target.y,target.z)
  flurries.visible=water.visible=false
  renderer.setRenderTarget(mirror);renderer.render(scene,reflected)
  flurries.visible=water.visible=true
  optics.draw(scene,camera,target,shore?null:lamp)
 }
 function dispose(){
  const materials=new Set()
  scene.traverse(o=>{o.geometry?.dispose();if(o.material)materials.add(o.material)})
  materials.forEach(m=>m.dispose())
  U.grain.value.dispose();U.ridges.value.dispose();mirror.dispose();optics.dispose();renderer.dispose()
 }
 await gatheringReady
 return {render,dispose}
}
