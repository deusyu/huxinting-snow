// A smaller copy of the opening pose of the pavilion, seen through its
// open bay from the lake. The interior scene uses the full performance.
import * as T from './vendor/three.module.js'
export async function gathering(parent,material){
  const res=await fetch(new URL('./welcome.bin.gz', import.meta.url))
  if(!res.ok)throw Error('亭中远景加载失败')
  let bytes=await res.arrayBuffer()
  if(new Uint8Array(bytes)[0]===31){
    const raw=new Blob([bytes]).stream().pipeThrough(new DecompressionStream('gzip'))
    bytes=await new Response(raw).arrayBuffer()
  }
  const [magic,n,length]=new Uint32Array(bytes,0,3)
  if(magic!==0x31465848||bytes.byteLength!==24+n*16+length*4)throw Error('亭中远景版本不匹配')
  const data=new DataView(bytes,24)
  const pos=new Float32Array(n*3), ink=new Float32Array(n*4), norm=new Float32Array(n*3)
  for(let i=0;i<n;i++){
    const k=i*16
    const type=data.getUint8(k+12)
    const occlusion=.55+.45*data.getUint8(k+15)/255
    for(let axis=0;axis<3;axis++){
      pos[i*3+axis]=data.getInt16(k+2*axis,true)*.00015
      norm[i*3+axis]=data.getInt8(k+6+axis)/127
      ink[i*4+axis]=data.getUint8(k+9+axis)/255*occlusion
    }
    ink[i*4+3]=type===10?1.3:0
  }
  const indices=new Uint32Array(bytes,24+n*16,length)
  for(let i=1;i<length;i++)indices[i]+=indices[i-1]
  const g=new T.BufferGeometry()
  g.setAttribute('position',new T.BufferAttribute(pos,3))
  g.setAttribute('normal',new T.BufferAttribute(norm,3))
  g.setAttribute('pigment',new T.BufferAttribute(ink,4))
  g.setIndex(new T.BufferAttribute(indices,1))
  const guests=new T.Mesh(g,material)
  guests.position.set(.04,.942,-.02)
  guests.rotation.y=-Math.PI*3/8
  parent.add(guests)
}
