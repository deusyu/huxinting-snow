import * as T from './vendor/three.module.js'
const {sin,cos,PI,sqrt,exp}=Math, tau=PI*2
const mix=(a,b,x)=>a+(b-a)*x
const clamp=(x,a=0,b=1)=>Math.max(a,Math.min(b,x))
function ease(a,b,t){let q=clamp((t-a)/(b-a));return q*q*(3-2*q)}
const vec=(...p)=>new T.Vector3(...p)
function rng(seed) {
 return ()=>{let v=seed+=0x6d2b79f5;v=Math.imul(v^v>>>15,v|1);v^=v+Math.imul(v^v>>>7,v|61);return ((v^v>>>14)>>>0)/4294967296}
}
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

export {shape,snow,timber,dark,stone,iron,gold,vec,clamp,mix,ease,rng}
