// Centimetres in the pavilion. The third guest sees both men without
// cutting across their eyeline. At the toast we keep the drinking POV.
const ease=(a,b,t)=>{const q=Math.max(0,Math.min(1,(t-a)/(b-a)));return q*q*(3-2*q)}
export function seat(t,aspect,view){
  if(view!=='guest'||t<46.5||t>=58.333)return null
  const steps=ease(46.5,51.82,t), bend=ease(52.45,55.76,t), lean=ease(57.02,58.333,t)
  const x=-14+13*steps+6*bend-17*lean
  const y=102-17*steps-4*bend-6*lean
  const z=277-53*steps-23*bend-23*lean
  const w=Math.max(1,aspect/2.09)
  return [x,y,z,-6+6*steps-2*lean,48+9*bend-8*lean,-5+10*bend+14*lean,w*(250-21*steps-7*bend+7*lean)]
}
