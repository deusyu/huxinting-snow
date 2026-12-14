// Nearshore details, in metres. All surfaces are part of the turning scene.
// The first few caps keep a finer profile for the macro crane over the eaves.
import {snow,timber,dark,stone,iron,gold,mix,rng} from './geometry.js'
const {sin,cos,PI,exp}=Math, tau=PI*2
const shade=(c,q)=>Math.min(255,(c>>16)*q)<<16|Math.min(255,(c>>8&255)*q)<<8|Math.min(255,(c&255)*q)
const lerp=(p,q,s)=>p.map((x,i)=>mix(x,q[i],s))
const glaze=0x505660,soot=0x1c1e25,bark=0x322527

// A continuous sweep along three control points. The cross-section has no
// hard joint at the elbow of a branch, or a sleeve.
function sweep(grid,A,B,C,r,s,c,N=6,M=5,crease=0) {
 const p=(u,v)=>{
  const t=1-v,a=u*tau
  const dx=(B[0]-A[0])*t+(C[0]-B[0])*v,dy=(B[1]-A[1])*t+(C[1]-B[1])*v,dz=(B[2]-A[2])*t+(C[2]-B[2])*v
  const d=Math.hypot(dx,dy)||1,e=Math.hypot(d,dz)||1
  const radius=mix(r,s,v)+crease*(.6+.35*cos(v*7*PI)+.35*sin(9*a+2*v))
  const along=radius*cos(a),across=radius*sin(a)
  return [
   A[0]*t*t+2*B[0]*v*t+C[0]*v*v-along*dy/d-across*dx*dz/(d*e),
   A[1]*t*t+2*B[1]*v*t+C[1]*v*v+along*dx/d-across*dy*dz/(d*e),
   A[2]*t*t+2*B[2]*v*t+C[2]*v*v+across*d/e
  ]
 }
 grid(N,M,p,c)
}
export function tree(g,R,x,y,z,h){
 const {rod,grid,orb}=g,near=z< -3.5&&h>3.7
 const rand=rng((x*4991+z*57+h*7177)|0)
 const tall=h>4
 function run(p,a,l,r,n,bias){
  const slope=(rand()-.5)*.52,drift=(rand()-.5)*.67
  const q=[p[0]+cos(a)*l,p[1]+sin(a)*l,p[2]+drift*l]
  const b=[p[0]+cos(a+slope)*l*.45,p[1]+sin(a+slope)*l*.53,p[2]+(drift*.44+rand()*.16-.08)*l]
  const w=r*(n>.1?.71:.15)
  if(n>=2){
   sweep(grid,p,b,q,r,w,bark,n>4?8:5,n>4?5:3)
   orb(...q,w*1.12,w*1.12,w*1.12,bark,0,n>4?8:4)
  }else rod(p,q,r,w,0x2c2423,4)
  if(n>0&&(Math.abs(cos(a))>.25||n>3)){
   const coat=t=>[t[0],t[1]+r*.92,t[2]+r*.21]
   if(n>=2)sweep(grid,coat(p),coat(b),coat(q),r*.52,r*.39,snow,5,3)
   else rod(coat(p),coat(q),r*.46,r*.31,snow,4)
  }
  if(n===0)return
  const sign=rand()<.5?-1:1
  run(q,a+sign*(.12+rand()*.38)+bias,l*(.63+.23*rand()),w,n-1,bias*.7)
  run(q,a-sign*(.38+rand()*.57),l*(.49+.28*rand()),w*.71,n-1,bias*.38)
  if(n>=3&&n<=5&&rand()>.36)run(b,a+sign*(.4+rand()*.82),l*.51,r*.41,n-2,bias*.51)
 }
 if(near&&x>0){
  // Bent limb over the lake, thin ice on the upper side of each fork.
  const a=[x,y,z],b=[x-.1,y+h*.39,z+.19],c=[x-.32,y+h*.63,z+.36]
  sweep(grid,a,b,c,.166,.085,bark,14,10,.009)
  run(c,.46,1.08,.081,6,-.123)
  run(c,1.77,.99,.061,5,.11)
  run([x-.17,y+2.8,z+.26],.16,1.23,.057,5,-.24)
  run([x-.13,y+2.28,z+.21],1.29,.72,.048,4,.07)
 }else{
  run([x,y,z],1.43+rand()*.43,.397*h,.024*h,near?6:tall?5:4,0)
  run([x,y,z],.915+rand()*.52,.475*h,.012*h,tall?4:3,-.13)
 }
}

function frost(g,x,y,z,length,w,seed){
 const {grid,orb}=g
 grid(10,11,(u,v)=>{
  const a=tau*u,r=w*(1-v)**1.09*(1+.084*sin(v*29+seed)+.12*cos(3*a+v*4))
  return [x+r*cos(a)+.23*w*sin(v*2.1),y-v*length,z+r*sin(a)+.46*w*v]
 },0x95b3c5,-2)
 if(length>.055)orb(x+w*.21,y-length,z+w*.46,w*.12,w*.21,w*.12,0xc4deef,-2,10)
}

function lotus(g,x,y,side,detail){
 const {grid,orb,rod}=g,n=detail===2?52:detail?25:13
 const z=2.733*side
 const at=(a,r,d)=>[x+cos(a)*r,y+sin(a)*r,z+d*side]
 const ring=(r,w,d,c,N=n,M=detail?6:3)=>grid(N,M,(u,v)=>at(tau*u,r+w*cos(tau*v),d+w*sin(tau*v)),c,-1)
 // There is a real cavity between the raised medallion and the rolled lip.
 grid(n,1,(u,v)=>at(tau*u,.078+.005*v,-.208+.209*v),iron,-1)
 grid(n,2,(u,v)=>at(tau*u,v*.083,.003-.002*v),soot,-1)
 ring(.079,.0047,.001,glaze)
 if(detail)ring(.058,.0018,.003,glaze)
 if(detail)ring(.019,.0026,.004,glaze,detail?26:12)
 if(detail)ring(.072,.0016,.003,0x484e55)
 for(let i=0;i<10;i++){
  const a=i*tau/10+.08
  grid(detail===2?10:detail?4:2,detail===2?10:detail?4:2,(u,v)=>{
   const m=sin(PI*v)**.66,w=.011*(u*2-1)*m
   const q=at(a,.019+.039*v,.002+.0103*m*(sin(PI*u)**.63-.23*exp(-((u-.50)**2)*272)))
   return [q[0]-sin(a)*w,q[1]+cos(a)*w,q[2]]
  },(u,v)=>shade(glaze,.75+.41*sin(PI*v)-.17*exp(-((u-.5)**2)*250)),-1)
 }
 if(detail){
  for(let i=0;i<32;i++)orb(...at(tau*i/32,.065,.004),.0024,.0024,.0025,glaze,-1,detail===2?6:4)
  for(let i=0;i<8;i++)orb(...at(tau*i/8,.011,.004),.0038,.0038,.0052,glaze,-1,10)
 }
 orb(...at(0,0,.006),.007,.007,.006,glaze,-1,detail?10:6)
 // A variable rime edge grows over the projected ceramic.
 const ice=rng(Math.floor((x+6)*1001))
 const rim=(a,w,d)=>at(a,.083+w,.008+d+.001*sin(8*a+x))
 grid(n,detail?10:4,(u,v)=>{
  const a=.044+3.06*u,r=.003+.011*sin(PI*u)**.5+.0014*cos(a*27+x*133)+.00063*sin(63*a)
  return rim(a,r*cos(tau*v),r*sin(tau*v))
 },snow)
 if(detail===2){
  for(let i=0;i<124;i++){
   const a=ice()*2.97+.085,r=.0006+ice()*.00114
   const p=rim(a,.003+ice()*.006,.005+ice()*.005)
   const w=.0012+.0013*ice()
   rod([p[0],p[1],p[2]-side*.007],p,w,r,snow,4)
  }
 }
}

export function house(g,R){
 const {box,rod,orb,grid}=g
 const rand=rng(17487)
 box(0,.14,0,6,.43,4.85,stone)
 box(0,.38,0,6.2,.1,5,snow)
 box(0,1.63,0,4.7,2.37,3.4,dark)
 for(let k=0;k<4;k++)box(0,2.61+.13*k,0,5.18+.16*k,.123,3.86+.19*k,k%2?timber:dark)
 const E=x=>.29*(x/3)**6
 const arch=(x,v)=>4.31-1.96*v+.59*v*v+E(x)*v
 for(let side of [-1,1]){
  const z=side*1.74
  for(let i=-2;i<=2;i++){
   const x=i*.93
   // Timber glazing bars frame little islands of paper. At a distance the
   // seams stay thicker than a pixel as the boat moves away from shore.
   grid(14,17,(u,v)=>[x+.82*(u-.5),.9+1.51*v,z+side*.034],(u,v)=>{
    const glow=.69+.29*sin(v*PI)**.44*sin(u*PI)**.4+.025*cos(u*11+v*5+i)
    return shade(0xffb56b,glow)
   },1.1)
   const z1=z+side*.053
   for(let j=-1;j<2;j++)box(x+j*.267,1.65,z1,.021,1.51,.022,timber)
   for(let j=-2;j<=2;j++){
    const y=1.65+j*.291
    for(let off of [-.133,.133])for(let b of [-1,1])for(let k of [-1,1]){
     const q=x+off
     rod([q-b*.087,y,z1],[q,y+k*.091,z1],.011,.011,timber,5)
     if(k>0)rod([q+b*.087,y,z1],[q+b*.134,y,z1],.01,.01,timber,4)
     if(b>0)rod([q,y+k*.091,z1],[q,y+k*.148,z1],.01,.01,timber,5)
    }
    for(let k of [-1,1]){
     box(x+k*.336,y,z1,.15,.018,.026,timber)
     box(x+k*.36,y+.146,z1,.1,.014,.024,timber)
     box(x+k*.321,y+.075,z1,.016,.15,.022,timber)
     if(j!==2)box(x+k*.321,y+.222,z1,.016,.157,.022,timber)
    }
   }
   for(let k of [-1,1]){
    box(x+k*.427,1.65,z+side*.058,.044,1.53,.092,timber)
    box(x,1.65+.77*k,z+side*.04,.93,.072,.182,timber)
    box(x,1.65+.806*k,z+side*.08,.93,.025,.129,0x8c5331)
    box(x+k*.31,.644,z+.009*side,.029,.32,.038,timber)
   }
   box(x,.655,z,.795,.327,.043,0x3f2e2b)
   for(let k=-1;k<=1;k++) box(x+k*.23,.649,z+.026*side,.028,.291,.02,timber)
   for(let k of [-1,1])box(x,.649+.125*k,z+.028*side,.73,.022,.026,timber)
   box(x,2.44,z+.153*side,1,.11,.21,timber)
   box(x,2.527,z+.135*side,1,.062,.132,0x281e21)
  }
  for(let j=0;j<=5;j++){
   const x=(j-2.5)*.93
   const front=z+.082*side
   rod([x,.44,front],[x,2.58,front],.092,.076,0x54362c,16)
   for(let y of [.47,.56,2.34,2.39,2.5]){
    rod([x,y-.033,front],[x,y,front],.104,.104,y<.6?stone:timber,14)
    rod([x,y,front],[x,y+.016,front],.104,.077,y<.6?stone:0x724536,14)
   }
   box(x,2.562,z+.158*side,.186,.146,.434,timber)
   box(x,2.674,z+.24*side,.33,.109,.453,0x684734)
   for(let b of [-1,1]){
    rod([x,2.4,front],[x+.21*b,2.533,front],.037,.044,0x462c29,8)
    orb(x+.099*b,2.476,front+side*.049,.025,.025,.01,0xb4864c,0,6)
   }
  }
  for(let x of [-2.8,2.8]){
   const p=[x,-.09,z*1.42]
   rod(p,[x,.77,p[2]],.091,.084,timber,12)
   for(let j of [.25,.27,.291,.648,.671])rod([x,j,p[2]],[x,j+.019,p[2]],.099,.099,0x977752,12)
   orb(x,.773,p[2],.11,.059,.11,snow)
  }
  // Curved soffit, dark rafters and front drip channels. The snow is a
  // single unbroken, ribbed surface with a rolled undercut along the edge.
  grid(37,10,(u,v)=>{
   const x=6.08*(u-.5)
   return [x,arch(x,v)-.113,v*2.61*side]
  },bark)
  for(let k=-16;k<=16;k++){
   const x=k*.177
   rod([x,2.805,side*2],[x,2.79+E(x),side*2.54],.052,.074,timber)
   rod([x,2.787+E(x),side*2.52],[x,2.787+E(x),side*2.57],.082,.079,0x312223,14)
   grid(14,1,(u,v)=>[x+.078*v*cos(u*tau),2.787+E(x)+.078*v*sin(u*tau),side*2.57],0x382521)
  }
  const edge=(x,v)=>arch(x,v)+.022+.034*cos(tau*x/.178)+.008*cos(17*x+4*v)+.003*sin(39*x-17*v)
  const wave=x=>.011*cos(9*x)+.007*sin(39*x)+.002*sin(113*x)
  const res=side>0?362:151
  grid(res,12,(u,v)=>{
   const x=6.208*(u-.5)
   return [x,edge(x,v)+.046-.01*v,side*v*(2.67+wave(x))]
  },snow)
  grid(res,side>0?10:5,(u,v)=>{
   const x=6.208*(u-.5),y=edge(x,1)
   const bend=v*PI
   // Keep the lower lip on the dark clay, well behind the petal relief.
   return [x,y+.036*cos(bend)-.022*v,side*(2.67+wave(x)+(.063-.2*wave(x))*sin(bend))]
  },snow)
  for(let i=-17;i<=17;i++){
   const x=i*.178,y=arch(x,1)-.075,detail=side<0?0:Math.abs(i-12)<=1?2:i>=9?1:0
   lotus(g,x,y,side,detail)
   if(i<17){
    grid(detail?13:6,2,(u,v)=>{
     const q=x+.178*u
     return [q,arch(q,1)-.012-.088*sin(u*PI),side*(2.588+.123*v)]
    },0x343742,-1)
    if(side>0&&(rand()>.46||i===12)){
     const len=(i===12?.098:.024+.162*rand())
     frost(g,x+.09,y+.034,side*2.704,len+.044,.008+rand()*.006,i)
     if(detail)frost(g,x+.102,y+.023,side*2.705,len*.57+.041,.0055,i*13)
    }
   }
  }
 }
 rod([-3.06,4.32,0],[3.06,4.32,0],.117,.117,iron,16)
 rod([-3.1,4.392,0],[3.1,4.392,0],.113,.113,snow,16)
 for(let s of [-1,1]){
  grid(26,1,(u,v)=>[s*2.44,mix(2.88,4.29-3.92*Math.abs(u-.5)+2.36*(u-.5)**2,v),5.27*(u-.5)],timber)
  // Continuous edging avoids gaps between the bent bargeboards.
  for(let t of [-1,1]){
   for(let icy of [false,true]){
    const r=icy?.094:.107, c=icy?snow:iron
    const p=(u,v,b=1)=>{
     const a=tau*u
     return [s*(3.021+r*b*cos(a)),arch(3.021,v)+(icy?.081:0)+r*b*sin(a),2.65*t*v]
    }
    grid(16,21,(u,v)=>p(u,v),c)
    grid(16,1,(u,v)=>p(u,1,v),c)
   }
  }
  for(let j=-2;j<=2;j++){
   const z=j*.633
   // The old wooden side posts sat in front of these panes.
   box(s*2.41,1.65,z,.038,1.46,.527,0xbe7540,1.1)
   for(let k=-1;k<=1;k++)box(s*2.45,1.65,z+k*.166,.025,1.47,.028,timber)
   for(let k=-3;k<=3;k++)box(s*2.45,1.65+k*.21,z,.035,.023,.63,timber)
   box(s*2.4,1.53,z+.315,.12,2.27,.084,timber)
  }
 }
 for(let i=0;i<3;i++){
  const w=5.12+i*.33,z=2.68+i*.27
  box(0,.32-.14*i,z,w,.19,.29,stone)
  grid(96,4,(u,v)=>[(u-.5)*(w+.018),.445-.14*i+.009*sin(27*u)+.008*cos(51*u+v),z+.316*(v-.5)],snow)
  grid(96,3,(u,v)=>[(u-.5)*(w+.018),.445-.14*i+.009*sin(27*u)+.008*cos(51*u+1)-.068*v,z+.158+.018*sin(PI*v)+.003*cos(107*u)*v],snow)
  for(let q of [0,1])grid(4,3,(u,v)=>[(q-.5)*(w+.018+.014*sin(PI*v)),.445-.14*i+.009*sin(27*q)+.008*cos(51*q+u)-.068*v,z+.316*(u-.5)],snow)
 }
 tree(g,R,3.17,.31,-4.86,5.87)
 tree(g,R,-3.91,.21,-3.88,3.79)
 for(let i=0;i<31;i++){
  const x=-4.5+(i%11)*.91,z=-3.09-.81*(i%3),h=.31+.129*sin(i*120)
  orb(x,.049,z,.901,h,.881,stone,0,10)
  orb(x,h*.74,z,.871,.193,.868,snow,0,10)
 }
}

// A clinker-built hull. The six strakes overlap at the seam; their dark
// bevels and the changing grain catch a thin stripe of reflected light.
export function skiff(g,R) {
 const {rod,grid,orb,box}=g
 const rand=rng(913835)
 const scale=x=>1-.56*(x/3.26)**2,deck=x=>.43+.34*(x/3.26)**2
 const plank=x=>.32+.34*(x/3.26)**2
 for(let s of [-1,1]){
  for(let i=0;i<6;i++){
   const c=[0x231f22,0x322929,0x40302b,0x302529,0x47332f,0x392c29][i]
   grid(36,5,(u,v)=>{
    const x=(u-.5)*6.51,h=(i+v)/6
    return [x,mix(-.144,deck(x),h),s*(scale(x)*(.46+.23*h)+.011*sin(PI*v)+.008*(1-v))]
   },(u,v)=>shade(c,.57+.46*sin(PI*v)**.43+.054*cos(43*u+i*53+v)))
   if(i===2||i===5)for(let j=0;j<=12;j++){
    const x=(j-6)*.515
    orb(x,mix(-.144,deck(x),(i+.51)/6),s*(scale(x)*(.46+.23*(i+.51)/6)+.015),.011,.011,.005,0x604235,-1,6)
   }
  }
  const gunwale=(u,v,w,h)=>{
   const x=(u-.5)*6.53,a=v*tau
   return [x,deck(x)+h+w*sin(a),s*(scale(x)*.684+w*cos(a))]
  }
  grid(62,10,(u,v)=>gunwale(u,v,.045,0),0x553732)
  grid(62,6,(u,v)=>gunwale(u,v,.034,-.066),0x2e2321)
  grid(160,9,(u,v)=>{
   const r=.033+.006*cos(u*51)+.002*cos(u*181)+.002*sin(u*141)
   return gunwale(u,v,r,.043+.005*sin(u*47+s)+.004*cos(u*129))
  },snow)
  // End-grain boards at the bow and stern follow the splay of the planking.
  grid(12,9,(u,v)=>[s*(3.251+.028*sin(PI*u)),mix(-.14,deck(3.25),v),(.414+.21*v)*(u-.5)],0x392c29)
  for(let y of [.682,.76]){
   rod([s*3.256,y,-.305],[s*3.256,y,.305],.042,.042,y>.7?timber:bark,10)
  }
  rod([s*3.256,.804,-.306],[s*3.256,.804,.306],.032,.03,snow,9)
 }
 grid(32,1,(u,v)=>{let x=(u-.5)*6.51;return [x,plank(x)-.012,(v-.5)*scale(x)*1.35]},bark)
 for(let j=0;j<9;j++)grid(32,2,(u,v)=>{
  const x=(u-.5)*6.51
  return [x,plank(x)+.004*sin(PI*v),scale(x)*1.29*((j+.024+.95*v)/9-.5)]
 },shade(0x543931,.85+.17*rand()))
 for(let [x,y] of [[-2.465,.841],[1.52,.618],[2.66,.631]]){
  const w=scale(x)*1.243
  box(x,y,0,.286,.063,w,0x523931)
  for(let s of [-1,1]){
   const z=s*w*.365,b=plank(x)
   box(x,(b+y)/2,z,.139,y-b,.076,0x382a26)
   orb(x,y+.031,z,.014,.005,.014,iron,-1,6)
  }
 }
 // Woven bamboo under a blanket of wind-packed snow. The boundary rolls
 // over the reeds, so that the drifting snow has a profile from both ends.
 const hood=(u,v,r)=>[-1.42+u*2.53,.38+1.19*r*sin(PI*v),.635*r*cos(PI*v)]
 grid(12,42,(u,v)=>hood(u,v,.996),0x261d1b)
 for(let i=0;i<86;i++){
  if(i>16&&i<69)continue
  grid(31,2,(u,v)=>hood(u,(i+v*.78)/86,1.006+.008*sin(v*PI)),i%2?0x503a27:0x61503d)
 }
 for(let i=0;i<47;i++)for(let s of [0,1]){
  grid(1,18,(u,v)=>hood((i+u*.31)/46.33,s+(1-2*s)*.187*v,1.016+.008*cos(v*PI*16+i*PI)),0x392a23)
 }
 const drift=(u,s)=>.118+.023*sin(u*28+2*s)+.011*cos(51*u+s)+.004*sin(116*u)+.0017*cos(277*u)
 const cover=(u,v,r)=>hood(u,mix(drift(u,0),1-drift(u,1),v),r+.004*sin(27*u+v*4)+.003*cos(v*23+u*41))
 grid(128,28,(u,v)=>cover(u,v,1.047+.016*sin(v*PI)),snow)
 for(let s of [0,1]){
  grid(128,7,(u,v)=>cover(u,s+(2*s-1)*.006*sin(PI*v),1.025+.022*cos(PI*v)),snow)
  grid(6,28,(u,v)=>cover(s+(2*s-1)*.004*sin(u*PI),v,1.016+.031*cos(u*PI)+.016*sin(v*PI)*(1-u)),snow)
 }
 for(let i=0;i<=5;i++){
  const u=i/5
  if(i===0||i===5)grid(2,42,(v,t)=>hood(u,t,.992+v*.073),0x453128)
  grid(9,44,(v,t)=>{
   const a=v*tau,r=1.035+.036*sin(PI*t)**.69+.012*cos(a)
   return hood(u+.009*sin(a),t,r)
  },0x2a201e)
  for(let side of [0,1])for(let j=0;j<4;j++)
   grid(7,1,(v,t)=>hood(u+.01*sin(v*tau),side+(1-2*side)*(.039+.003*(j+.8*t)),1.045+.019*cos(v*tau)),0x946f45)
 }
 for(let s of [-1,1]){
  const z=s*.144,x=-2.266+.12*s
  sweep(grid,[-2.355,.95,z],[-2.18,.94,z],[-2.209,.785,z],.106,.096,dark,15,9,.011)
  sweep(grid,[-2.209,.812,z],[-2.22,.711,z],[x,plank(x)+.071,z],.103,.055,dark,15,11,.012)
  sweep(grid,[1.54,.723,z],[1.816,.751,z],[1.837,.716,z],.117,.116,dark,16,9,.009)
  sweep(grid,[1.828,.752,z],[1.934,.72,z],[1.975,.496,z],.119,.071,dark,16,9,.015)
  for(let p of [x+.046,2.027]){
   const h=plank(p)
   orb(p,h+.032,z,.158,.029,.085,0x362e2d,0,16)
   orb(p,h+.071,z,.151,.048,.083,0x191922,0,16)
  }
 }
 // Mooring rope lying against the foot of the covered cabin.
 grid(202,6,(u,v)=>{
  const a=4.2*tau*u,b=v*tau,r=.086+.075*u+.013*sin(b)
  const x=1.184+cos(a)*r
  return [x,plank(x)+.024+.013*cos(b)+.016*u,.391+.71*sin(a)*r]
 },0x96734b)
 const bronze=0xa67941
 rod([2.91,.583,0],[2.91,2.26,0],.031,.022,0x55382b,14)
 for(let y of [.673,1.041,1.47,1.928,2.24]){
  const r=.039-.007*y
  rod([2.91,y-.009,0],[2.91,y+.009,0],r,r,0x73503a,12)
  for(let i of [-1,1])rod([2.91,y+.011*i,0],[2.91,y+.017*i,0],r,r-.004,bronze,12)
 }
 sweep(grid,[2.97,2.16,0],[2.615,2.201,0],[2.29,2.167,0],.025,.013,0x714430,12,9)
 for(let i=-4;i<=4;i++){
  const x=2.91+i*.009
  rod([x,2.168,0],[x+.007,2.168,0],.029,.029,i%2?bronze:0x835a38,12)
  const y=2.16+i*.012
  rod([2.91,y,0],[2.91,y+.01,0],.03,.03,bronze,12)
 }
 orb(2.91,2.257,0,.026,.014,.026,snow)
 rod([2.91,2.112,0],[2.78,2.18,0],.012,.012,bronze)
 rod([2.348,2.17,0],[2.372,2.17,0],.018,.018,bronze)
 for(let i=0;i<18;i++){
  const x=1.16+1.67*rand(),z=(rand()-.5)*.99*scale(x)
  if(x>1.8&&x<2.4&&Math.abs(z)>.251)orb(x,plank(x)+.002,z,.036+.071*rand(),.016,.057,snow,0,8)
 }
}

// Build a face from the planes of brow, cheek, and jaw rather than a sphere.
// The eye and moustache strokes follow the planes when viewed from either side.
function face(g,R,h,collar,skin) {
 const {grid,rod,orb}=g,y=collar+.137,hair=0x211e23
 const profile=[
  [-.142,.087,.019,.011],[-.133,.077,.048,.039],[-.119,.058,.079,.058],
  [-.09,.041,.108,.076],[-.073,.043,.108,.084],[-.048,.041,.112,.094],
  [-.026,.04,.117,.099],[-.011,.041,.112,.1],[.006,.04,.12,.099],
  [.033,.036,.118,.098],[.068,.029,.109,.096],[.099,.028,.093,.074],
  [.128,.027,.04,.034]
 ]
 rod([.001,collar-.044,0],[.018,y-.047,0],.079,.084,shade(skin,.73),17)
 grid(44,profile.length-1,(u,v)=>{
  const [yy,x,rx,rz]=profile[Math.round(v*(profile.length-1))],a=tau*u
  const cheek=.008*exp(-((yy+.03)**2)*1600)*sin(a*2)**2
  return [x+rx*cos(a)+cheek,y+yy,rz*sin(a)]
 },(u,v)=>shade(skin,(.66+.32*v+.115*cos(tau*u))*(Math.round(v*(profile.length-1))===7?.88:1)))
 orb(.012,y+.034,0,.119,.117,.105,hair,0,20)
 // Side-lit bridge, alae and a short shadow under the nose.
 sweep(grid,[.15,y+.013,0],[.155,y-.01,0],[.171,y-.043,0],.007,.014,skin,12,7)
 orb(.171,y-.045,0,.015,.012,.016,shade(skin,1.06),0,12)
 for(let s of [-1,1]){
  orb(.157,y-.048,s*.013,.011,.01,.01,skin)
  orb(.166,y-.055,s*.012,.006,.003,.005,bark,0,6)
  orb(.024,y-.02,s*.097,.018,.03,.012,shade(skin,.97))
  orb(.028,y-.02,s*.107,.011,.019,.005,shade(skin,.68),0,8)
  sweep(grid,[.061,y+.066,s*.095],[.059,y-.008,s*.101],[.051,y-.085,s*.073],.016,.009,hair,7,6)
  sweep(grid,[.159,y+.004,s*.018],[.154,y+.016,s*.044],[.124,y+.01,s*.076],.0047,.0021,hair,7,8,.001)
  // The lit sliver of the eye sits beneath a slightly lowered lid.
  orb(.149,y-.012,s*.039,.005,.0045,.012,0x744732,0,10)
  orb(.154,y-.012,s*.037,.003,.0039,.0051,0x1d1514,0,10)
  sweep(grid,[.153,y-.013,s*.024],[.152,y-.005,s*.041],[.139,y-.011,s*.059],.0019,.0016,soot,6,7)
  sweep(grid,[.151,y-.018,s*.029],[.149,y-.02,s*.045],[.14,y-.018,s*.058],.0011,.0011,shade(skin,.6),5,5)
  orb(.157,y-.011,s*.036,.00075,.001,.0008,0xfeab65,.24,6)
  sweep(grid,[.155,y-.08,0],[.152,y-.081,s*.017],[.143,y-.081,s*.027],.0029,.0019,0x492321,6,5)
  sweep(grid,[.156,y-.066,0],[.161,y-.063,s*.034],[.135,y-.103,s*.051],.006,.003,hair,7,8)
  for(let i=0;i<12;i++){
   const k=R()*.009
   sweep(grid,[.152+k,y-.064-k,s*.006],[.16+k,y-.072,s*.037],[.13+k,y-.105-k,s*.052],.0017,.0004,i===6?0x694f43:hair,3,5)
  }
 }
 if(!h){
  orb(.152,y-.084,0,.0048,.005,.021,0x281a17,0,14)
  sweep(grid,[.147,y-.084,-.022],[.165,y-.091,0],[.147,y-.084,.022],.003,.002,0x995c46,8,10)
 }
 for(let i=0;i<104;i++){
  const a=(R()-.5)*3.2,l=(h?.091:.046)*(.59+.46*R())*(.27+.78*cos(a))
  const z=.075*sin(a),x=.056+.091*cos(a)
  sweep(grid,[x,y-.093,z],[x+.012,y-.131,z*.92],[x-.008,y-.131-l,z*.61],.0058,.0008,i%8?hair:0x59483d,3,3)
 }
}
function cap(g,R,y,h){
 const {grid,rod,orb}=g
 if(h){
  const p=(u,v,w=0)=>{
   const a=tau*u,r=.131-.025*v+.004*sin(a*9)+.004*cos(a*5)+w
   return [.017-.038*v+r*cos(a),y+.043+.147*v+.008*cos(a),r*sin(a)]
  }
  grid(68,7,(u,v)=>p(u,v),0x232431)
  orb(-.021,y+.185,0,.108,.019,.106,0x292838,0,24)
  grid(68,6,(u,v)=>p(u,.128*v,.005+.0023*sin(PI*v)),0x3f3630)
  for(let i=0;i<10;i++)grid(1,7,(u,v)=>p((i+.29+.05*u+.065*v)/10,.122+.87*v,.003),0x3f3540)
  for(let s of [-1,1])grid(5,12,(u,v)=>[-.076-.098*v-.037*sin(v*PI)+.007*cos(tau*u),y+.115-.303*v+.005*sin(PI*u),s*(.083+.045*v+.031*(u-.5)+.013*sin(v*5))],0x28262e)
  orb(.155,y+.057,0,.008,.014,.01,gold,0,8)
 }else{
  const hat=(u,v,d=0)=>[.039+.324*v*cos(u*tau),y+.231-.16*v**.78-.028*v*cos(u*tau)+d,.329*v*sin(u*tau)]
  grid(72,8,(u,v)=>hat(u,v),0x6e5033)
  for(let i=0;i<59;i++)rod(hat(i/59,.17,-.007),hat(i/59,1,-.006),.002,.003,i%3?0x96734c:0x4f3b2b,4)
  for(let r of [.64,.95,1]){
   grid(72,5,(u,v)=>hat(u,r+.018*cos(tau*v),.008*sin(tau*v)),0x604232)
  }
  grid(96,10,(u,v)=>hat(u,v,.017+.002*sin(tau*u*26)*v+.004*cos(tau*3*u+4*v)),snow)
  grid(96,5,(u,v)=>hat(u,1+.012*sin(PI*v),(.017+.002*sin(tau*u*26)+.004*cos(tau*3*u+4))*(1-v)),snow)
  orb(.039,y+.241,0,.023,.015,.023,snow,0,10)
  for(let s of [-1,1])sweep(grid,hat(s*.23,.55),[.063,y-.099,s*.116],[.113,y-.139,0],.004,.004,timber,5,8)
 }
}
// The ferryman can lift his eyes without moving the shaft of the oar.
export function ferrymanHead(g){
 const R=rng(1644)
 face(g,R,false,.518,0x966044)
 cap(g,R,.655,false)
}
// Seated figures turn with the weight of the oar and the rolling hull.
export function crew(g,R,scholar){
 const {grid,rod,orb}=g,h=scholar,c=h?0x392b34:0x253040
 const collar=h?.465:.518,skin=h?0xab6847:0x86563e
 const cloak=(a,v,off=0)=>{
  const folds=.011*sin(18*a+v)+.015*sin(9*a-v*.61)
  const r=.184+.071*sin(1.32*PI*v)+(.098+.044*h)*v+folds*(.4+v)+off
  const lap=Math.max(0,cos(a))**2
  return [cos(a)*r-.114*v*v+.14*h*lap*v*v,collar+.021-(h?.738:.626)*v+.029*sin(6*a)*v*v+.134*lap*v*v,sin(a)*r*1.05]
 }
 grid(96,16,(u,v)=>cloak(tau*u,v),(u,v)=>shade(c,.84+.086*sin(18*tau*u+v)+.19*sin(PI*v)))
 for(let i of [.939,.96])grid(96,1,(u,v)=>cloak(tau*u,i+.011*v,.003),h?0x6c4636:0x4c4340)
 for(let s of [-1,1]){
  grid(3,21,(u,v)=>cloak((.08+.24*u+.89*v)*s,.571*v,.008),shade(c,1.22))
  const shoulder=[.025,collar-.047,s*.173]
  const elbow=[.172,h?.164:s>0?.121:.261,s*.268]
  const wrist=h?[.376,.224,s*.148]:s>0?[.441,.218,.3]:[.502,.484,.041]
  const fist=h?[.415,.248,s*.129]:s>0?[.469,.218,.302]:[.545,.49,.061]
  orb(...shoulder,.105,.092,.107,c,0,14)
  sweep(grid,shoulder,[.033,collar-.16,s*.28],elbow,.11,.102,c,22,16,.012)
  orb(...elbow,.114,.11,.111,c,0,16)
  sweep(grid,elbow,lerp(elbow,wrist,.44),wrist,.105,.069,c,22,16,.012)
  for(let i=0;i<4;i++){
   const k=.72+.07*i
   const r=.101-.004*i
   rod(lerp(elbow,wrist,k),lerp(elbow,wrist,k+.07),r,r-.004,i===1?0x745344:0x342d2d,22)
  }
  rod(lerp(elbow,wrist,1),lerp(elbow,wrist,1.026),.085,.021,soot,22)
  orb(...fist,.045,.049,.041,shade(skin,.79),0,14)
  for(let i=0;i<4;i++){
   const a=(i-1.5)*.019,z=fist[2]+s*.027
   const base=[fist[0]+.012,fist[1]+a,z]
   const next=[base[0]+.038,base[1]-.002,z-s*.021]
   const end=[next[0]-.015,next[1]-.008,next[2]-s*.046]
   sweep(grid,base,[next[0]+.012,next[1],next[2]],end,.012,.009,shade(skin,.92-.042*i),7,7)
   orb(...end,.009,.009,.009,skin,0,6)
  }
  sweep(grid,[fist[0]-.021,fist[1]+.019,fist[2]+s*.014],[fist[0]-.005,fist[1]+.059,fist[2]-s*.015],[fist[0]+.038,fist[1]+.028,fist[2]-.021*s],.018,.014,skin,8,8)
 }
 orb(.004,collar-.019,0,.193,.072,.184,c,0,18)
 if(h){
  face(g,R,h,collar,skin)
  cap(g,R,collar+.137,h)
 }
 // A straw raincoat falls in two skirts over the shoulders. The passenger's
 // fur collar has a short nap with each tuft following the underlying cloth.
 const fur=h?0x372926:0x4b3d2e
 const coat=(a,v,r=0)=>{
  if(h){
   const w=.097+.187*sin(v*PI*.603)+r
   const roll=.038*sin(v*PI)+.008*cos(a*5-v)
   return [w*cos(a),collar+.046-.126*v+roll,w*sin(a)*(1+.091*sin(a)**2)]
  }
  const w=.11+.194*sin(.5*PI*Math.min(1,v*2.6))+r
  return [w*cos(a)-.114*v,collar+.073-v*.68+.013*sin(a*3+v)+.02*sin(a*2)*v,w*sin(a)]
 }
 const span=h?5.08:4.14
 grid(52,14,(u,v)=>coat(PI+span*(u-.5),v),fur)
 if(h)grid(52,3,(u,v)=>coat(PI+span*(u-.5),1+.15*v,-.061*v),0x291e1c)
 for(let i=0;i<(h?880:205);i++){
  const a=PI+span*(R()-.5),w=R()*.024,l=.82+R()*.25
  const col=shade(fur,.73+R()*.52)
  if(h){
   const v=R()*.895,d=.028*sin(6*a+4*v)+.067*(R()-.5)
   const start=coat(a,v),next=coat(a+d,v+.084+.063*R(),w*.32+.003)
   next[1]+=.007*R()
   rod(start,next,.006,.0012,col,3)
  }else{
   let prev=coat(a,.04,w*.5)
   for(let j=1;j<=4;j++){
    const next=coat(a+.018*sin(j),l*j/4,w+.015*R())
    rod(prev,next,.006,.003,col,3)
    prev=next
   }
  }
 }
 if(h){
  // Domed bronze hand warmer with a small pierced cover over the coals.
  const x=.417
  for(let i=0;i<=2;i++){
   const y=.259+.008*i
   rod([x,y,0],[x,y+.004,0],.125,.124,0x805439,32)
  }
  orb(x,.217,0,.134,.094,.127,0x684738,0,22)
  rod([x,.259,0],[x,.275,0],.124,.122,gold,28)
  orb(x,.273,0,.117,.052,.118,0x432c2a,0,24)
  for(let j=0;j<3;j++)for(let i=0;i<6*(1+j);i++){
   const a=tau*i/(6*(1+j)),r=.027+.032*j
   const y=.273+.052*Math.sqrt(1-(r/.117)**2)
   orb(x+r*cos(a),y,r*sin(a),.008,.004,.008,0xff7932,1.3,6)
  }
  for(let i=0;i<12;i++){
   const a=tau*i/12
   sweep(grid,[x+.018*cos(a),.324,.018*sin(a)],[x+.113*cos(a),.311,.113*sin(a)],[x+.115*cos(a),.276,.115*sin(a)],.0016,.0019,0x956239,4,6)
  }
  orb(x,.327,0,.014,.008,.014,0x966534)
 }
}

// The lamp swings as one piece. Silk, hoops, and willow splints share the
// lantern's meridian, leaving room for the two brass end ferrules.
export function lamp(g){
 const {grid,rod,orb}=g
 const silk=(u,v,r)=>[r*sin(u*tau),-.187-.676*v,r*cos(u*tau)]
 const width=v=>.147+.084*Math.max(0,sin(v*PI))**.72
 const brass=0x965825,cord=0x8c251b
 const ring=(y,r,w,c,e=0)=>grid(54,4,(u,v)=>[(r+w*cos(tau*v))*sin(tau*u),y+w*sin(tau*v),(r+w*cos(tau*v))*cos(tau*u)],c,e)
 grid(92,48,(u,v)=>silk(u,v,width(v)+.0006*cos(tau*v*24)+.0012*cos(tau*u*23)),0xffc277,1.2)
 for(let i=0;i<23;i++)grid(1,38,(u,v)=>silk((i+(u-.5)*.086)/23,v,width(v)+.004),0x91431c,.74)
 for(let side of [0,1]){
  const sign=1-2*side
  for(let i=0;i<4;i++){
   const v=side+sign*(.018+.014*i)
   ring(-.187-.676*v,width(v)+.0041,i===0?.0028:.00155,i===3?brass:0x77381b,.37)
  }
  const y=-.181-.688*side
  rod([0,y-.022,0],[0,y+.022,0],.155,.155,0x572c1e,48)
  orb(0,y,0,.153,.033,.153,0x45241c,0,22)
  for(let i of [-1,1])ring(y+.016*i,.154,.0057,brass,.11)
  ring(y,.154,.002,0x3c211d)
  for(let i=0;i<16;i++)orb(.156*cos(i*tau/16),y,.156*sin(i*tau/16),.0037,.0042,.0037,0xc08648,.14,6)
 }
 orb(0,-.155,0,.148,.024,.148,snow,0,32)
 // The brass handle arches up to the crook of the bamboo pole.
 grid(8,28,(u,v)=>{
  const a=tau*u,r=.112+.004*cos(a)
  return [r*cos(PI*v),-.15+(.121+.004*cos(a))*sin(PI*v),.004*sin(a)]
 },brass)
 rod([0,.006,0],[0,-.036,0],.005,.005,timber)
 orb(0,-.023,0,.013,.016,.013,brass)
 rod([0,-.88,0],[0,-1.012,0],.006,.007,cord)
 orb(0,-.947,0,.03,.039,.03,0x9d3115,.19,18)
 for(let i of [-1,0,1])ring(-.947+.021*i,i===0?.03:.025,i===0?.0029:.0043,brass,.22)
 orb(0,-.996,0,.017,.017,.017,0xb63218)
 for(let i=0;i<42;i++){
  const x=.026*cos(i*2.4),z=.024*sin(i*2.4)
  sweep(grid,[x*.45,-1,z*.45],[x*.69-.002,-1.086,z*.71+.009],[x-.033,-1.166+.017*sin(2.1*i),z+.029],.0037,.0021,i%3?0xb41b16:0x7b2316,4,4)
 }
 ring(-1.009,.012,.0027,gold)
}
