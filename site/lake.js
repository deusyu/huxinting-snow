// 湖心亭看雪 | Lake, shore and boat. Geometry is built in metres, with Y up.
// One moving camera and a shallow reflected pass keep water, lamp-light and
// the interactive orbit in agreement. No photographic plates are needed.
import * as T from './vendor/three.module.js'

const {sin,cos,PI,sqrt,exp}=Math, tau=PI*2
const mix=(a,b,x)=>a+(b-a)*x
const clamp=(x,a=0,b=1)=>Math.max(a,Math.min(b,x))
function ease(a,b,t){let q=clamp((t-a)/(b-a));return q*q*(3-2*q)}
const vec=(...p)=>new T.Vector3(...p)
function rng(seed) {
 return ()=>{let v=seed+=0x6d2b79f5;v=Math.imul(v^v>>>15,v|1);v^=v+Math.imul(v^v>>>7,v|61);return ((v^v>>>14)>>>0)/4294967296}
}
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
 return (texture(grain,p/256.).r+texture(grain,p/112.).r-1.)*.038;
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
float streak(vec2 point,vec2 n,float power) {
 vec2 eye=cameraPosition.xz-point;
 float depth=length(eye);
 vec2 u=eye/max(depth,.01),v=pos.xz-point;
 float side=dot(v,vec2(u.y,-u.x)),z=dot(v,u);
 float width=.09+abs(z)*.019;
 return power*bell((side+n.x*width*1.7)/width)*exp(-abs(z)/(.24*depth+.1))
 *smoothstep(-.1,.2,z)*smoothstep(-.26,.57,n.y+.17);
}
void main(){
 vec2 r=pos.xz,dir=cameraPosition.xz-r;
 float len=length(dir),dip=atan(cameraPosition.y,len);
 vec2 uv=coord.xy/coord.w*.5+.5;
 float rip=fractal(r*vec2(.42,1.6)+vec2(seconds*.18,.21*seconds));
 float chop=noise2(r*vec2(5.,22.)+vec2(.3,seconds*.64+rip*1.8));
 float wave=fractal(r*vec2(1.61,8.)-vec2(seconds*.55,seconds*.38));
 vec2 b=r-hull;
 float wake=abs(b.y+.2*b.x)-.39+.21*b.x;
 float foam=onBoat*bell(wake/(.2+.026*abs(b.x)))*sin(22.*wake+rip*2.+seconds*2.7)*smoothstep(0.,.9,-b.x)*exp(-abs(b.x)*.09);
 vec2 n=vec2(rip*.42+chop*.36,wave*.76+rip*.44+chop*.46+foam*.45);
 float distanceFade=1.-smoothstep(39.,195.,len);
 vec3 image=texture(reflection,uv+n*vec2(.007,.033)*(.33+.67*distanceFade)).rgb;
 vec3 tint=mist-vec3(.31,.32,.303)*(.82+pale*.26)*smoothstep(0.,.55,dip);
 float shimmer=fractal(r*.078+seconds*.014);
 vec3 c=mix(tint,image,mix(.53,.28,smoothstep(.05,.54,dip)));
 c+=.061*shimmer+.042*rip+.03*wave+.056*foam;
 c+=vec3(.095,.114,.12)*smoothstep(.47,1.,wave+chop*.48+foam*.4);
 c+=vec3(1.,.55,.17)*(onBoat*streak(lamp,n,.69)+streak(vec2(12.,-22.),n,.33)+(1.-onBoat)*streak(vec2(-33.,5.),n,.23));
 c*=1.-onBoat*.44*bell(b.x/2.96)*bell((b.y+.2*b.x)/.71);
 c=mix(c,mist,smoothstep(0.,1.,1.-distanceFade)*.87);
 gl_FragColor=vec4(c+paper(),1.);
}`
const vertex=`
attribute vec4 pigment;
varying vec4 ink;
varying vec3 pos,norm;
void main(){
 ink=pigment;
 pos=(modelMatrix*vec4(position,1.)).xyz;
 norm=mat3(modelMatrix)*normal;
 gl_Position=projectionMatrix*viewMatrix*vec4(pos,1.);
}`
const modelFrag=library+`
varying vec4 ink;
varying vec3 pos,norm;
uniform vec3 lightPos;
void main(){
 vec3 n=normalize(norm)*(gl_FrontFacing?1.:-1.);
 float depth=length(cameraPosition-pos);
 vec3 view=(cameraPosition-pos)/depth;
 float key=.62+.37*dot(n,vec3(-.34,.89,.29))+.1*max(0.,dot(view,n));
 float texturePoint=fractal((pos.xy+pos.zy*vec2(.72,.36))*12.);
 float rough=noise2((pos.xy+pos.zy)*171.)*.106+texturePoint*.078;
 vec3 c=ink.rgb*(vec3(.77,.88,1.)*key+rough+.23*pale);
 float fire=.99+.031*sin(seconds*4.7)+.019*sin(9.*seconds);
 vec3 l=lightPos-pos;
 c+=vec3(.92,.41,.107)*fire*(.21+max(dot(n,normalize(l)),0.))/(1.+7.*dot(l,l));
 if(ink.a>0.) c=mix(c,ink.rgb*(.66+.42*max(.0,dot(n,view))+.26*texturePoint+rough)*fire,ink.a);
 float fog=1.-exp(-max(.0,depth-4.)*(.006+wash*.018)*(1.0+.6*exp(-max(pos.y,0.)*.71)));
 float bridgeHaze=(1.-smoothstep(4.,7.,abs(pos.z+55.)))*(.23+.61*smoothstep(21.,48.,abs(pos.x+22.)));
 fog=mix(fog,1.,bridgeHaze);
 c=mix(c,mist,clamp(fog+.014*texturePoint,0.,1.));
 gl_FragColor=vec4(c+paper(),1.);
}`
const snow=0xcbdbe5, timber=0x563934, dark=0x28262c, stone=0x555864, iron=0x383441, gold=0xb48a5c
// Small indexed surfaces. All unmoving trim is combined into one draw per
// landmark. The moving pieces (boat, scull and swinging paper light) are local.
function shape(parent,mat,build){
 const xyz=[],ink=[],ids=[]
 const point=(p,c,e=0)=>{xyz.push(...p);ink.push((c>>16)/255,(c>>8&255)/255,(c&255)/255,e)}
 function grid(n,m,f,c,e=0){
  for(let j=0;j<=m;j++)for(let i=0;i<=n;i++){
   let k=xyz.length/3
   point(f(i/n,j/m),typeof c==='function'?c(i/n,j/m):c,e)
   if(i*j) ids.push(k-n-2,k-n-1,k,k-n-2,k,k-1)
  }
 }
 function rod(A,B,r,s,c,N=8,e=0){
  let a=vec(...A),d=vec(...B).sub(a),w=d.clone().normalize()
  let u=vec(0,Math.abs(w.y)<.95?1:0,1).cross(w).normalize(),v=w.clone().cross(u)
  grid(N,1,(x,y)=>a.clone().addScaledVector(d,y).addScaledVector(u,cos(tau*x)*mix(r,s,y)).addScaledVector(v,sin(tau*x)*mix(r,s,y)).toArray(),c,e)
 }
 function box(x,y,z,w,h,d,c,e=0){
  for(let i=0;i<3;i++)for(let b of [-1,1]){
   let p=[x,y,z],size=[w,h,d],j=(i+1)%3,k=(i+2)%3
   grid(1,1,(u,v)=>{let q=p.slice();q[i]+=b*size[i]/2;q[j]+=(u-.5)*size[j];q[k]+=(v-.5)*size[k];return q},c,e)
  }
 }
 function orb(x,y,z,w,h,d,c,e=0,N=12){
  grid(N,N/2,(u,v)=>[x+w*cos(tau*u)*sin(PI*v),y+h*cos(PI*v),z+d*sin(tau*u)*sin(PI*v)],c,e)
 }
 build({grid,rod,box,orb})
 const geo=new T.BufferGeometry()
 geo.setAttribute('position',new T.Float32BufferAttribute(xyz,3)); geo.setAttribute('pigment',new T.Float32BufferAttribute(ink,4))
 geo.setIndex(ids);geo.computeVertexNormals()
 const mesh=new T.Mesh(geo,mat)
 parent.add(mesh)
 return mesh
}
function tree(g,R,x,y,z,h){
 function branch(x,y,z,dx,dy,dz,r,n){
  const tip=[x+dx,y+dy,z+dz]
  g.rod([x,y,z],tip,r,r*.7,dark,5)
  if(n>0)g.rod([x,y+r*.74,z], [tip[0],tip[1]+r*.66,tip[2]],r*.6,r*.55,snow,5)
  if(n===0)return
  for(let i=0;i<(n>3?2:3);i++){
   const a=R()*tau,d= .377*h*.713**(7-n)*(i?.77:1)
   branch(...tip,dx*.51+cos(a)*d,dy*.43+d*(R()-.23),dz*.51+sin(a)*d*.52,r*(i?.55:.681),n-1)
  }
 }
 branch(x,y,z,-h*.096,h*.37,.1,h*.031,6)
}
function house(g,R){
 const {box,rod,orb,grid}=g
 box(0,.14,0,6,.43,4.85,stone)
 box(0,.38,0,6.2,.1,5,snow)
 box(0,1.63,0,4.7,2.37,3.4,dark)
 for(let side of [-1,1]){
  const z=side*1.74
  for(let i=-2;i<=2;i++) {
   let x=i*.93
   box(x,1.65,z,.82,1.51,.06,0xffac66,1)
   for(let j=-1;j<2;j++)box(x+j*.267,1.65,z+side*.044,.022,1.51,.024,timber)
   for(let j=-2;j<=2;j++){
    let y=1.65+j*.291
    box(x,y,z+side*.044,.82,.018,.021,timber)
    for(let off of [-.133,.133])for(let b of [-1,1]) {
     rod([x+off-b*.128,y,z+side*.053],[x+off,y+.132,z+side*.053],.011,.011,timber,5)
     rod([x+off-b*.128,y,z+side*.053],[x+off,y-.132,z+side*.053],.011,.011,timber,5)
    }
   }
   box(x+.46,1.63,z+.08*side,.1,2.4,.18,timber)
   for(let k of [-1,1])box(x,1.65+.77*k,z+side*.04,.92,.072,.18,timber)
  }
  for(let k=0;k<4;k++)box(0,2.61+.13*k,.03*k*side,5.18+.16*k,.123,3.86+.19*k,k%2?timber:dark)
  for(let x of [-2.8,2.8]){
   rod([x,-.09,z*1.42],[x,.77,z*1.42],.091,.084,timber)
   orb(x,.773,z*1.42,.11,.049,.11,snow)
  }
  const roof=(x,v)=>[x,4.31-1.96*v+.59*v*v+.29*(x/3)**6*v,v*2.65*side]
  grid(40,12,(u,v)=>roof(6.1*(u-.5),v),snow)
  for(let i=-17;i<=17;i++){
   let x=i*.178
   grid(12,16,(u,v)=>{const p=roof(x,v);p[0]+=.068*cos(u*tau);p[1]+=.067*sin(u*tau);return p},snow)
   const [,y,z1]=roof(x,1)
   rod([x,y-.075,z1],[x,y-.075,z1+side*.072],.084,.082,iron,14)
   orb(x,y-.075,z1+side*.075,.075,.075,.016,0x46505c)
   for(let j=0;j<7;j++)orb(x+.046*cos(tau*j/7),y-.075+.045*sin(tau*j/7),z1+side*.087,.014,.018,.007,iron,0,6)
   orb(x,y,z1,.096,.062+R()*.04,.066,snow)
   if(R()<.5)rod([x,y-.137,z1],[x,y-.16-R()*.23,z1],.015,.002,0x85a3b4)
  }
  rod([-3,3.12,side*2.53],[3,3.12,side*2.53],.107,.104,timber,10)
 }
 for(let s of [-1,1]){
  grid(26,1,(u,v)=>[s*2.44,mix(2.88,4.29-3.92*Math.abs(u-.5)+2.36*(u-.5)**2,v),5.27*(u-.5)],timber)
  for(let t of [-1,1]) for(let j=0;j<14;j++){
   const p=u=>[s*3.021,4.31-1.96*u+.59*u*u+.29*u,2.65*t*u]
   rod(p(j/14),p((j+1)/14),.116,.117,iron,12)
   rod(p(j/14).map((q,k)=>k===1?q+.088:q),p((j+1)/14).map((q,k)=>k===1?q+.088:q),.095,.097,snow,12)
  }
  for(let j=-2;j<=2;j++){
   let z=j*.633
   box(s*2.38,1.65,z,.038,1.46,.527,0xec8b48,.87)
   for(let k=-1;k<=1;k++)box(s*2.418,1.65,z+k*.167,.042,1.47,.041,timber)
   for(let k=-3;k<=3;k++)box(s*2.418,1.65+k*.21,z,.046,.029,.63,timber)
   box(s*2.4,1.53,z+.315,.12,2.27,.084,timber)
  }
 }
 for(let i=0;i<3;i++){
  box(0,.32-.14*i,2.68+i*.27,5.12+i*.33,.19,.29,stone)
  box(0,.43-.14*i,2.68+i*.27,5.14+i*.33,.07,.31,snow)
 }
 tree(g,R,3.17,.31,-4.86,5.87)
 tree(g,R,-3.91,.21,-3.88,3.79)
 for(let i=0;i<31;i++){
  const x=-4.5+(i%11)*.91,z=-3.09-.81*(i%3),h=.31+.129*sin(i*120)
  orb(x,.049,z,.901,h,.881,stone,0,10)
  orb(x,h*.74,z,.871,.193,.868,snow,0,10)
 }
}
function island(g,R) {
 const {box,orb,rod,grid}=g
 for(let i=0;i<165;i++){
  let a=tau*R(),r=3.2+R()*1.86,x=r*cos(a),z=r*sin(a),y=.03+.5*R()*(5.3-r)
  orb(x,y*.45,z,.65,y*.66,.56,stone,0,8)
  orb(x,y*.77,z,.64,.29,.55,snow,0,8)
 }
 for(let [x,z,h] of [[-3.25,-.9,3.35],[3.8,-.91,5.3],[2.71,-3.2,3.2]]) tree(g,R,x,.7,z,h)
 for(let i=0;i<4;i++)rod([0,i*.22,0],[0,i*.22+.23,0],3.49-i*.21,3.51-i*.21,i===3?snow:stone,8)
 box(0,.86,0,4.23,.14,4.23,timber)
 for(let j=0;j<8;j++){
  const a=tau*j/8
  const p=(r,y,b=0)=>[r*cos(a+b),y,r*sin(a+b)]
  rod(p(2.35,.8),p(2.35,3.61),.116,.1,timber)
  rod(p(2.35,.87),p(2.35,1.14),.16,.153,stone)
  for(let y of [1.05,1.45,1.51,3.28,3.55]) rod(p(2.36,y),p(2.36,y,PI/4),.066,.066,y===1.51?snow:timber)
  if(j%2===0) {
   const [x,,z]=p(1.88,2.61)
   orb(x,2.61,z,.16,.277,.16,0xffc87c,1)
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
function skiff(g,R) {
 const {rod,grid,orb,box}=g
 const scale=x=>1-.56*(x/3.26)**2,deck=x=>.43+.34*(x/3.26)**2
 for(let s of [-1,1]){
  for(let i=0;i<6;i++) grid(40,2,(u,v)=>{
   let x=(u-.5)*6.51
   return [x,mix(-.144,deck(x),(i+v)/6),s*scale(x)*(.46+.23*(i+v)/6+.009*sin(PI*v))]
  },i%2?0x443233:0x392d2a)
  for(let i=0;i<48;i++){
   let x=i/48*6.51-3.255,dx=6.51/48
   for(let j=0;j<2;j++){
    let p=q=>[q,deck(q)+j*.045,s*scale(q)*.685]
    rod(p(x),p(x+dx),j?.029:.046,j?.029:.046,j?snow:timber,6)
   }
  }
  box(s*3.222,.31,0,.089,.894,.41,timber)
 }
 grid(36,1,(u,v)=>{let x=(u-.5)*6.5;return [x,deck(x)-.11,(v-.5)*scale(x)*1.32]},0x463732)
 for(let x=-2.88;x<3;x+=.45)box(x,deck(x)-.104,0,.07,.033,1.31*scale(x),0x2e2526)
 const hood=(u,v,r)=>[-1.42+u*2.53,.38+1.19*r*sin(PI*v),.635*r*cos(PI*v)]
 grid(42,38,(u,v)=>hood(u,v,1),0x413131)
 for(let i=0;i<98;i++)grid(26,1,(u,v)=>hood(u,(i+v*.6)/98,1.016),0x57463a)
 for(let i=0;i<6;i++)grid(3,42,(u,v)=>hood((i+u*.093)/5.09,v,1.04+.014*sin(u*PI)),dark)
 const accum=Array.from({length:161},()=>R()*.015)
 grid(160,37,(u,v)=>hood(u,.114+v*.763+accum[Math.round(u*160)]+.012*cos(21*u)+.009*sin(73*u),1.058+.018*sin(PI*v)),snow)
 for(let side of [-1,1]){
  const z=side*.153
  rod([-2.355,.95,z],[-2.209,.782,z],.106,.096,dark)
  rod([-2.209,.782,z],[-2.266+.12*side,.484,z],.094,.076,dark)
  orb(-2.193+.12*side,.484,z,.18,.051,.087,iron)
  rod([1.54,.723,z],[1.837,.724,z],.117,.136,dark)
  rod([1.837,.724,z],[1.971,.493,z],.144,.092,dark)
  orb(2.023,.505,z,.16,.052,.093,dark)
 }
 rod([2.91,.602,0],[2.91,2.26,0],.031,.022,timber)
 rod([2.96,2.17,0],[2.29,2.17,0],.024,.013,timber)
 rod([2.91,1.99,0],[2.65,2.17,0],.015,.012,timber)
}
// Arms close around a hand stove and a pivoting scull. Clothing and the
// ferryman's weight turn with the shaft to keep the grip during the stroke.
function crew(g,R,scholar){
 const {grid,rod,orb}=g, h=scholar,c=h?0x392c34:0x1e2835
 const collar=h?.465:.518
 const cloak=(a,v,off=0)=>{
  const folds=.014*sin(18*a+v)+.019*sin(9*a-v*.61)
  const r=.182+.071*sin(1.37*PI*v)+(.087+.053*h)*v+folds*(.4+v)+off
  return [cos(a)*r-.133*v*v,collar+.021-(h?.81:.692)*v+.03*sin(6*a)*v*v,sin(a)*r*1.08]
 }
 grid(112,21,(u,v)=>cloak(tau*u,v),c)
 grid(112,1,(u,v)=>cloak(tau*u,.954+.017*v,.002),0x705043)
 if(!h)for(let i=0;i<271;i++){
  const a=.91+4.46*R(),length=.66+.33*R()
  let last=cloak(a,.083,.017)
  for(let j=1;j<=4;j++){
   const tip=cloak(a,.082+length*j/4,.011+.034*R())
   rod(last,tip,.006,.003,i%3?0x463f32:0x2e2a21,3)
   last=tip
  }
 }
 for(let s of [-1,1]){
  const shoulder=[.03,collar-.047,s*.172]
  const elbow=[.17,h?.17:s>0?.126:.272,s*.264]
  const wrist=h?[.371,.226,s*.143]:s>0?[.441,.218,.3]:[.502,.484,.041]
  const fist=h?[.415,.248,s*.129]:s>0?[.469,.218,.302]:[.545,.49,.061]
  const lerp=(p,q,a)=>p.map((x,k)=>mix(x,q[k],a))
  rod(shoulder,elbow,.113,.099,c,16)
  orb(...elbow,.102,.103,.099,c)
  rod(elbow,wrist,.104,.088,c,16)
  for(let k of [.1,.17,.69,.88,.91])rod(lerp(elbow,wrist,k),lerp(elbow,wrist,k+.042),.091,.096,k===.88?0x68564a:dark,14)
  orb(...fist,.054,.063,.053,0x694335)
  for(let i=-2;i<2;i++){
   const p=[fist[0]+.025,fist[1]+i*.017,fist[2]+s*.017]
   rod(p,[p[0]+.018,p[1]-.009,p[2]-s*.051],.012,.009,0x83503a)
  }
 }
 orb(.004,collar-.021,0,.194,.072,.184,c)
 const y=collar+.134
 const skin=h?0x945637:0x624635
 rod([.024,y-.21,0],[.024,y-.064,0],.086,.093,skin)
 orb(.046,y,.001,.117,.146,.097,skin,0,22)
 orb(.024,y+.041,0,.109,.117,.111,dark,0,20)
 rod([.15,y+.006,0],[.174,y-.048,0],.009,.017,skin)
 orb(.169,y-.047,0,.024,.017,.024,skin)
 for(let s of [-1,1]){
  orb(.034,y-.018,s*.098,.019,.033,.013,skin)
  rod([.063,y+.052,s*.104],[.051,y-.081,s*.086],.019,.014,dark)
  rod([.16,y+.004,s*.017],[.133,y+.017,s*.071],.008,.009,dark)
  rod([.152,y-.012,s*.026],[.142,y-.008,s*.052],.004,.004,dark)
  rod([.159,y-.068,0],[.142,y-.091,s*.061],.012,.008,dark)
 }
 for(let i=0;i<92;i++){
  let a=(R()-.5)*2.76
  rod([.046+.103*cos(a),y-.089,.076*sin(a)],[.12+.029*cos(a),y-.14-.066*R(),.054*sin(a)],.007,.001,dark,4)
 }
 if(h){
  grid(52,6,(u,v)=>[.017-.023*v+(.132-.029*v+.002*sin(40*PI*u))*cos(tau*u),y+.034+.157*v,(.128-.031*v)*sin(tau*u)],dark)
  orb(0,y+.192,0,.107,.023,.098,iron)
  rod([.021,y+.032,0],[.019,y+.046,0],.138,.136,0x4d3c37,38)
  for(let s of [-1,1])rod([-.08,y+.095,s*.077],[-.155,y-.217,s*.141],.023,.024,iron)
  grid(44,10,(u,v)=>{
   const a=.43+5.43*u,r=.208+.059*cos(tau*v)
   return [r*cos(a),collar-.028+.072*sin(tau*v),r*sin(a)]
  },0x392e29)
  for(let i=0;i<480;i++){
   const a=.48+5.32*R(),r=.168+.058*R(),y=collar-.026+.013*sin(a*4)
   rod([.85*r*cos(a),y+.062,.85*r*sin(a)],[1.272*r*cos(a),y+.011-.094*R(),1.248*r*sin(a)],.024,.005,i%3?0x392e29:0x5f4d40,4)
  }
  orb(.417,.214,0,.132,.097,.128,0x745041)
  rod([.417,.251,0],[.417,.278,0],.122,.122,gold,24)
  orb(.417,.277,0,.114,.034,.115,0xff7932,1,20)
  for(let i=-3;i<=3;i++)rod([.417+.024*i,.304,-.073],[.417+.024*i,.304,.073],.005,.005,timber)
 }else{
  const hat=(u,v,d=0)=>[.039+.324*v*cos(u*tau),y+.227-.165*v**.78-.049*v*cos(u*tau)+d,.329*v*sin(u*tau)]
  grid(96,16,(u,v)=>hat(u,v),0x856641)
  grid(96,16,(u,v)=>hat(u,v,.016+.002*sin(tau*u*26)),snow)
  for(let i=0;i<60;i++)rod(hat(i/60,1),hat((i+1)/60,1),.009,.009,timber,6)
  for(let s of [-1,1])rod(hat(s*.23,.55),[.117,y-.131,0],.004,.004,timber)
 }
}
function lamp(g){
 const {grid,rod,orb}=g
 const silk=(u,v,r)=>[r*sin(u*tau),-.187-.676*v,r*cos(u*tau)]
 const width=v=>.147+.084*Math.max(0,sin(v*PI))**.72
 grid(96,48,(u,v)=>silk(u,v,width(v)+.0018*cos(tau*v*24)),0xffc277,1)
 for(let i=0;i<23;i++)grid(1,44,(u,v)=>silk((i+u*.053)/23,v,width(v)+.003),0x9a5428,.75)
 for(let i=0;i<4;i++)for(let side of [0,1]){
  const v=side+(1-2*side)*(.012+.014*i)
  grid(64,1,(u,t)=>silk(u,v+.0037*t,width(v)+.003),timber,.18)
 }
 for(let v of [0,1]){
  const y=-.181-.688*v
  rod([0,y-.024,0],[0,y+.024,0],.155,.155,timber,24)
  orb(0,y,0,.159,.032,.159,dark)
 }
 orb(0,-.163,0,.137,.027,.137,snow)
 rod([0,0,0],[0,-1.028,0],.009,.009,timber)
 orb(0,-.954,0,.032,.046,.032,gold)
 for(let i=0;i<27;i++){
  rod([0,-.977,0],[.041*cos(i*2.4),-1.183+.018*sin(2.1*i),.044*sin(i*2.4)+.021],.0029,.004,i%2?0xb41b16:0x8e1916)
 }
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
const cottageShots=[
 [0,4.41,2.07,9.42,.109,.134,1.54],
 [3.2,2.13,2.44,6.01,.27,.065,1.41],
 [6.5,1.56,2.21,4.82,.21,.041,1.64],
 [10,3.37,1.91,8.72,.124,.098,1.09],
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
function snowfall(parent,R,U){
 let geo=new T.BufferGeometry(), points=new Float32Array(18400*3)
 for(let i=0;i<points.length;i++)points[i]=R()
 geo.setAttribute('position',new T.BufferAttribute(points,3))
 const m=new T.ShaderMaterial({
  transparent:true,depthWrite:false,uniforms:U,
  vertexShader:`
  uniform float seconds,px;
  varying float alpha;
  void main(){
   float seed=position.x,k=fract(seed*439.7);
   float field=mix(6.,32.,step(.29,k));
   vec3 drift=vec3(.226*seconds+.247*sin(1.2*seconds+seed*613.),-(.369+.34*k)*seconds,.11*cos(seed*470.+seconds*1.2));
   vec3 q=mod(position*field+drift-cameraPosition,field)-field*.5;
   vec4 p=viewMatrix*vec4(cameraPosition+q,1.);
   float d=max(.02,-p.z);
   gl_Position=projectionMatrix*p;
   gl_PointSize=clamp(px*(.0032+.014*k)/d,1.,13.);
   alpha=(1.-smoothstep(.33,.5,length(q)/field))*(.44+.76*k)*smoothstep(.06,.54,d);
  }`,
  fragmentShader:`varying float alpha; void main(){gl_FragColor=vec4(.846,.933,1.,alpha*(1.-smoothstep(.02,.48,length(gl_PointCoord-.5))));}`
 })
 let snow=new T.Points(geo,m);snow.frustumCulled=false;snow.renderOrder=3
 parent.add(snow)
 return snow
}
export async function createScene(canvas){
 const R=rng(163212),scene=new T.Scene(),camera=new T.PerspectiveCamera(40,1,.032,780)
 const renderer=new T.WebGLRenderer({canvas,alpha:false,antialias:true,powerPreference:'low-power'})
 renderer.setPixelRatio(1)
 const mirror=new T.WebGLRenderTarget(32,32), reflected=camera.clone()
 const U={grain:{value:noiseMap(R)},ridges:{value:ridges(R)},seconds:{value:0},pale:{value:0},wash:{value:0},
  mist:{value:vec()},hull:{value:new T.Vector2()},lamp:{value:new T.Vector2()},
  lightPos:{value:vec()},reflection:{value:mirror.texture},px:{value:1},onBoat:{value:0}}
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
 const bridge=shape(scene,mat,g=>causeway(g,R))
 bridge.position.set(-22,0,-55)
 const boat=shape(scene,mat,g=>skiff(g,R))
 const light=shape(boat,mat,lamp)
 light.position.set(2.36,2.17,0)
 const rower=shape(boat,mat,g=>crew(g,R,false))
 rower.position.set(-2.355,.94,0)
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
 halo(light,0,-.526,0,2.38,.315)
 halo(pavilion,0,2.51,1.62,13.4,.226)
 halo(pavilion,0,4.92,1.2,8.7,.142)
 for(let i=-2;i<=2;i++)halo(cottage,i,1.62,2,4.53,.156)
 let W=0,H=0
 function render(t,{yaw=0,pitch=0,zoom=1,ambient=t}={}){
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
  const stroke=t*2.34
  rower.rotation.set(.04*cos(stroke),-.09+.116*cos(stroke),-.135+.113*sin(stroke))
  scholar.rotation.z=-.042+.009*cos(ambient*1.36)
  scull.rotation.set(.043*cos(stroke),.157*sin(stroke-.2),.097*sin(stroke))
  light.rotation.z=.05*sin(ambient*2.07)
  light.rotation.x=.036*cos(ambient*2.1)
  const lamp=light.localToWorld(vec(0,-.526,0))
  U.lightPos.value.copy(shore?vec(-33,1.61,7):lamp)
  U.hull.value.set(boat.position.x,boat.position.z);U.lamp.value.set(lamp.x,lamp.z)
  let [lx,ly,r,az,el,lz]=shot(shore?cottageShots:away?returnShots:departShots,t)
  let target=vec(lx,ly,lz)
  const tall=clamp((1.58-a)/1.08)
  if(shore){
   target.x=mix(lx,2.94+(lx-2.94)*.49,tall)
   target.multiplyScalar(1-.81*ease(.33,1.43,Math.abs(Math.sin(yaw*.5))*1.82))
   target.y=ly
   target.add(cottage.position)
  }else{
   target.x*=1-.28*tall*ease(3,17,r)
   target.add(boat.position)
   target.lerp(lamp,1-ease(1.03,2.95,r))
  }
  r*=mix(1,1+.87*tall,ease(1.6,8,r))
  // In portrait, let both travellers enter the frame before approaching the lamp.
  if(!shore)r*=1+1.02*tall*ease(3.5,6.4,r)*(1-ease(9,20,r))
  az+=yaw
  el=clamp(el+pitch,Math.asin(clamp((.34-target.y)/r,-.84,0)),1.45)
  let offset=vec(sin(az)*cos(el),sin(el),cos(az)*cos(el)).multiplyScalar(r)
  camera.position.copy(target).add(offset)
  camera.fov=2*Math.atan(.365/clamp(zoom,.36,4))*180/PI
  camera.aspect=a;camera.updateProjectionMatrix();camera.lookAt(target)
  reflected.copy(camera);reflected.position.y*=-1
  reflected.lookAt(target.x,-target.y,target.z)
  flurries.visible=water.visible=false
  renderer.setRenderTarget(mirror);renderer.render(scene,reflected)
  flurries.visible=water.visible=true
  renderer.setRenderTarget(null);renderer.render(scene,camera)
 }
 function dispose(){
  const materials=new Set()
  scene.traverse(o=>{o.geometry?.dispose();if(o.material)materials.add(o.material)})
  materials.forEach(m=>m.dispose())
  U.grain.value.dispose();U.ridges.value.dispose();mirror.dispose();renderer.dispose()
 }
 return {render,dispose}
}
