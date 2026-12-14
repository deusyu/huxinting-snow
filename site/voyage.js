// A second seat on the boat. Coordinates are in metres, +X towards its bow.
// All movements can be evaluated at any audio time, including a shared link.
import {vec,ease,clamp,mix} from './geometry.js'

const {cos,sin,atan2,hypot}=Math
const crossing=t=>clamp((t-15)/31.5)
export function mooring(boat,t) {
  // Reach the island without sailing through its rocks. A quadratic bend
  // lets the bow cross the wind as the oarsman checks the final stroke.
  const inbound=t<69
  if(inbound) {
    const u=crossing(t)
    const p=u+.1*u*(1-u)-.006*ease(.963,1,u)
    boat.position.x=-27.46+29.76*p+2.06*p*p
    boat.position.z=2.54-21.8*p-.43*p*p
    boat.rotation.y=atan2(21.8+.86*p,29.76+4.12*p)
  } else {
    const p=clamp((t-69)/14.71)
    boat.position.x=20.83+20.4*p
    boat.position.z=-15.05+10.8*p+1.4*p*p
    boat.rotation.y=-atan2(10.8+2.8*p,20.4)
  }
}

export function onboard(t,boat,aspect,yaw,pitch,zoom,ambient) {
  const shore=t<15, returnTrip=t>=69
  const tall=clamp((1.48-aspect)/1.02)
  let eye, aim
  if(shore){
    const step=ease(.7,13,t)
    eye=vec(-31.1+1.69*step,1.72-.2*step,8.53+.35*step)
    aim=vec(-30.68+4.15*step,1.72-.14*step,6.16-1.58*step)
  } else if(!returnTrip){
    const u=crossing(t), look=ease(24,32.9,t)*(1-ease(33.8,37.8,t))
    const lean=ease(41,46.4,t)
    eye=boat.localToWorld(vec(.76+.22*lean,1.95-.19*lean,.76-.24*tall+.057*cos(5*u)))
    const pavilion=vec(12,2.45+.54*lean,-22)
    const bridge=vec(-22,2.53,-55)
    const v=bridge.sub(eye).normalize(),w=pavilion.sub(eye).normalize()
    const a=w.lerp(v,look).normalize()
    // Begin near the lamp, then turn to the bridge when the narrator names it.
    const pan=-(.11-.1*tall)*(1-ease(18,25,t))+(.089+.036*tall)*(1-look)
    a.applyAxisAngle(vec(0,1,0),pan)
    a.y+=-.05-.046*(1-u)+.13*lean
    aim=eye.clone().addScaledVector(a,12)
  }else{
    const back=ease(69,73.2,t),island=ease(75.7,81.6,t)
    eye=boat.localToWorld(vec(-.96-.21*back,1.68-.21*back,-.88+.13*tall))
    const v=boat.localToWorld(vec(-2.15,1.57,-.09)).sub(eye).normalize()
    const w=vec(12,2.9,-22).sub(eye).normalize()
    aim=eye.clone().addScaledVector(v.lerp(w,.1+.87*island),12)
  }
  const delta=aim.clone().sub(eye)
  const a=atan2(delta.x,delta.z)+yaw
  const e=clamp(atan2(delta.y,hypot(delta.x,delta.z))-pitch,-1.1,1.14)
  const r=delta.length()
  const target=eye.clone().add(vec(r*sin(a)*cos(e),r*sin(e),r*cos(a)*cos(e)))
  return {eye,target,fov:360/Math.PI*Math.atan((.515+tall*.31)/zoom)}
}

// Mouth opening sampled at 30 Hz from the 190–3600 Hz band of the
// narration, starting at 73.4 s. Leave the pause between both clauses.
const whisper='008975443047763345751003667613566366542000000000000000076876766433015774787631000574445567643014444203213233100000'
const syllable=i=>((+whisper[i-1]||0)+2*(+whisper[i]||0)+(+whisper[i+1]||0))/36
export function ferryman(head){
 const pivot=.532,eye=.132,mouth=.069
 head.geometry.translate(0,-pivot,0)
 head.position.set(0,pivot,0)
 const {position:pos,pigment}=head.geometry.attributes,jaw=[],lid=[]
 // Decode the sculpted features once; tags never reach the material.
 const tone=[0,0,0,.28,.49,.84,.31,.41]
 for(let i=0;i<pos.count;i++){
   const x=pos.getX(i),y=pos.getY(i),z=pos.getZ(i)
   const tag=pigment.getW(i)
   if(tag>=3&&tag<=7){
     pigment.setW(i,tone[tag])
     if(tag<=5){
       const t=clamp((Math.abs(z)-.018)/.037)
       const seam=eye-.0013+.00245*t+.0004*Math.sign(z)
       const w=tag===3?1-ease(.004,.012,Math.abs(y-seam)):1
       lid.push([i,x,y,(seam-y)*w,tag===5])
       continue
     }
   }
   const w=ease(.056,.145,x)*(1-ease(.027,.072,Math.abs(z)))
   const line=mouth+.0026*(z/.025)**2-.00077*Math.exp(-((z/.005)**2))
   const hinge=tag===7?1:tag===6?clamp(.5+(line-y)/.0015):1-ease(line-.007,line+.004,y)
   if(w>.001&&hinge>0)jaw.push([i,x,y,w*hinge])
 }
 let last=-1,blink=-1
 return (t,stroke)=>{
   const thought=ease(69.61,72.93,t)*(1-ease(77.09,79.62,t))
   const glance=ease(72.86,73.8,t)-ease(74.48,75.7,t)
   const nod=ease(74.35,74.95,t)-ease(74.95,75.54,t)
   head.rotation.set(.046*glance,.238*thought+.145*glance+.046*Math.cos(stroke),
     .089+.087*thought-.087*nod-.084*Math.sin(stroke))
   const at=(t-73.4)*30, i=Math.floor(at)
   const open=mix(syllable(i),syllable(i+1),at-i)
   const shut=(a)=>ease(a-.079,a,t)-ease(a+.012,a+.126,t)
   const closing=shut(72.69)+shut(75.06)+shut(77.2)+.064*glance
   if(last===open&&closing===blink)return
   if(last!==open)for(const [j,x,y,w] of jaw)pos.setXY(j,x-.0016*w*open,y-.0099*w*open)
   if(closing!==blink)for(const [j,x,y,dy,glint] of lid)pos.setXY(j,x-(glint?.005:0)*closing,y+dy*closing)
   pos.needsUpdate=true;last=open;blink=closing
 }
}
