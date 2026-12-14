// Audio time is the only story clock. A separate small clock drives snow at rest.
const $ = id => document.getElementById(id)
const body = document.body, media = $('audio'), stage = $('stage')
const duration = 2009 / 24, clamp = (v,a,b) => Math.max(a,Math.min(v,b))
const clock = t => Math.floor(t / 60) + ':' + String(Math.floor(t % 60)).padStart(2,'0')
const chapters = [
  ['大雪三日',0,0], ['独往湖心亭',15,4], ['湖上影子',22.5,8],
  ['围炉相逢',46.5,16], ['拉余同饮',57.4167,20], ['舟子喃喃',69,24]
]
const verses = await fetch('./verses.json').then(r=>{if(!r.ok) throw Error(r.status); return r.json()})
const query = new URL(location.href).searchParams
let view=query.get('view')==='guest'?'guest':'film'
const startAt=clamp(Number(query.get('t'))||0,0,duration-.05)
let caption=0, track=0, quality=0, target=startAt, lastIndex=-2, lastScene=-1
let playing=false, draggingTime=false, afterSeek=false, version=0, autoHide, toastTimer
let hiddenAt=null, resume=false, playingBeforeDialog=false, manualHide=false, down=false
let ambient=0, tick=0, prev=0, dirty=true, activated=false, autoPixels=1
const reduced=matchMedia('(prefers-reduced-motion: reduce)').matches
const param=(key,min,max,fallback=0)=>{
  const value=Number(query.get(key))
  return query.has(key)&&Number.isFinite(value)?clamp(value,min,max):fallback
}
const cam={yaw:param('yaw',-Math.PI,Math.PI),pitch:param('pitch',-.85,1.23),zoom:param('zoom',.6,3.4,1)}, to={...cam}
const now = () => target!==null ? target : Math.min(media.currentTime,duration)
const isIntro=()=>body.classList.contains('opening')
const chapterAt=t=>chapters.findLastIndex(([,s])=>s<=t)
const sceneAt=t=>t>=46.5&&t<69?'room':'lake'
const stops=[[115,403],[271,327],[378,183],[567,234],[653,331],[478,434]]
const numerals='一二三四五六'
const dialogs=[$('prefs'),$('reader')]
const hasDialog=()=>dialogs.some(d=>d.open)
const scenes={}, tasks={}, failed=new Set()
function icon(id,name,title){
  $(id).querySelector('use').setAttribute('href','#i-'+name)
  $(id).setAttribute('aria-label',title)
}
function notice(text,ms=2250){
  clearTimeout(toastTimer)
  $('notice').textContent=text; $('notice').hidden=false
  toastTimer=setTimeout(()=>$('notice').hidden=true,ms)
}
function wake(){
  clearTimeout(autoHide)
  if(!manualHide)body.classList.remove('quiet')
  if(playing&&!hasDialog()&&!isIntro()&&!draggingTime)
    autoHide=setTimeout(()=>{if(!down&&!hasDialog()) body.classList.add('quiet')},2900)
}
function setView(value,reset=true){
  view=value
  const guest=view==='guest'
  $('lens').setAttribute('aria-pressed',String(guest))
  $('lens').title=(guest?'切回原镜头':'切换到同行视角')+' · V'
  $('lens').querySelector('span').textContent=guest?'原镜头':'同行'
  $('lens').setAttribute('aria-label',guest?'切回原镜头':'切换到同行视角')
  if(reset)center(true)
}
function enter(){
  if(isIntro()){
    body.classList.remove('opening')
    displayLeg(chapterAt(now()))
  }
  manualHide=false; wake()
}
function center(instant=false){
  Object.assign(to,{yaw:0,pitch:0,zoom:1})
  if(instant||reduced) Object.assign(cam,to)
  dirty=true
}
function pause(){
  playing=false; version++; media.pause(); icon('play','play','播放')
  manualHide=false; wake()
}
function setTime(t){
  target=clamp(t,0,duration)
  if(attached===track&&media.readyState>=1){media.currentTime=target;target=null}
  dirty=true
}
media.addEventListener('loadedmetadata',()=>{if(target!==null)setTime(target)})
function play(){
  if(now()>=duration-.03||(target===null&&media.ended)){center(true);setTime(0)}
  enter(); playing=true; icon('play','pause','暂停')
  if(attached!==track){
    ensure(now());wake()
    if(!loading)attachTrack()
    return
  }
  const id=++version
  // Call within the gesture even if a scene has to load (mobile playback policy).
  media.play().then(()=>{if(id===version&&playing)ensure(now())}).catch(e=>{
    if(id===version&&e.name!=='AbortError'){pause();notice('声音未能播放，请再点一次播放。')}
  })
  ensure(now()); wake()
}
function toggle(){if(playing)pause();else play()}
function jump(t,run=playing){
  pause(); enter(); center(true); setTime(t); ensure(t)
  if(run)play()
}
function finish(){
  pause(); icon('play','replay','再听一遍'); dirty=true
}
media.addEventListener('ended',finish)
media.addEventListener('error',()=>{
  if(attached!==track)return
  target=now();attached=-1;pause();notice('声音加载失败，请点击播放重试。',6000)
})
function load(name){
  if(!tasks[name]){
    tasks[name]=(async()=>{
      const m=name==='room'?await import('./interior.js'):await import('./lake.js')
      const canvas=$(name)
      resize(canvas)
      scenes[name]=await m.createScene(canvas)
      dirty=true
    })().catch(e=>failure(name,e))
  }
  return tasks[name]
}
function failure(name,e){
  console.error('Cannot render '+name,e)
  failed.add(name); $(name).hidden=true
  notice('此设备未能载入三维场景，仍可听读全文。请用支持 WebGL 2 的浏览器重试。',9000)
}
let pending=null
function ensure(t){
  const name=sceneAt(t)
  if(scenes[name]||failed.has(name)){
    pending=null; $('waiting').hidden=true; return
  }
  if(playing)media.pause()
  if(pending===name)return
  pending=name; $('waiting').hidden=false
  load(name).then(()=>{
    if(pending!==name)return
    pending=null; $('waiting').hidden=true; dirty=true
    if(playing&&!document.hidden)play()
  })
}
function resize(canvas){
  const dpr=Math.min(devicePixelRatio||1,1.5)
  const limit=quality===1?900:quality===2?1920:1600*autoPixels
  const scale=Math.min(dpr,limit/Math.max(innerWidth,innerHeight))
  const w=Math.max(2,Math.round(innerWidth*scale)),h=Math.max(2,Math.round(innerHeight*scale))
  if(canvas.width!==w||canvas.height!==h){canvas.width=w;canvas.height=h}
}
// Place ink in the empty margin of the shot. Keep bilingual text horizontal.
function placement(t){
  if(caption!==0)return 'bottom'
  if(view==='guest')return t>=46.5&&t<59.25?'above':'bottom'
  if(t<15||t>=46.5&&t<59.25||t>=63.25&&t<69)return 'right'
  if(t>=26.875&&t<42)return 'lake'
  return 'bottom'
}
function progress(t){
  const ci=chapterAt(t)
  if(ci!==lastScene){
    if(lastScene>=0&&sceneAt(chapters[ci][1])!==sceneAt(chapters[lastScene][1]))center(true)
    lastScene=ci; displayLeg(ci)
    for(const mark of $('marks').children)
      mark.classList.toggle('passed',Number(mark.dataset.leg)<=ci)
  }
  const place=placement(t)
  if($('subtitles').dataset.place!==place)$('subtitles').dataset.place=place
  const j=verses.findIndex(v=>v.start<=t&&t<v.end)
  if(lastIndex!==j){
    lastIndex=j
    $('subtitles').hidden=j<0||caption===2
    if(j>=0&&caption!==2&&!reduced&&playing&&!draggingTime)
      $('subtitles').animate([{opacity:.24},{opacity:1}],{duration:220,easing:'ease-out'})
    $('zh').textContent=verses[j]?.zh||''
    $('en').textContent=caption===1?verses[j]?.en||'':''
    for(const b of $('verses').querySelectorAll('[data-i]')) b.classList.toggle('active',Number(b.dataset.i)===j)
  }
  if(!draggingTime)$('time').value=t
  $('rail').style.setProperty('--played',100*t/duration+'%')
  $('now').textContent=clock(t>=duration-.01?84:t)
  $('time').setAttribute('aria-valuetext',clock(t))
}
let slow=0
function draw(stamp){
  if(document.hidden)return
  tick=requestAnimationFrame(draw)
  const dt=stamp-prev, moving=Object.keys(to).some(k=>Math.abs(to[k]-cam[k])>.0002)
  const active=playing||moving||down||draggingTime
  if(!dirty&&hasDialog()){prev=stamp;return}
  if(!dirty&&(dt<(active?1000/30-1:125)||(!active&&reduced)))return
  const t=now(), name=sceneAt(t)
  if(prev&&playing&&quality===0&&dt>63&&dt<200&&autoPixels>.63){
    if(++slow>=20){autoPixels*=.84;slow=0}
  }else slow=Math.max(0,slow-.25)
  if(!reduced&&prev)ambient+=Math.min(dt,180)/1000
  prev=stamp;dirty=false
  if(playing||pending||!tasks[name])ensure(t)
  if(playing&&t>=2&&t<69&&!tasks.room&&!failed.has('lake'))load('room')
  if(playing&&t>46.5&&!tasks.lake)load('lake')
  progress(t)
  for(const k of Object.keys(to))cam[k]=!moving||reduced?to[k]:cam[k]+(to[k]-cam[k])*(1-Math.exp(-dt/55))
  if(failed.has(name)){ $('lake').hidden=$('room').hidden=true;return }
  if(!scenes[name])return
  const canvas=$(name);resize(canvas)
  try{
    scenes[name].render(t,{...cam,view,cover:isIntro(),ambient:reduced?t:ambient})
    if(canvas.hidden||!activated){
      canvas.hidden=false; $(name==='lake'?'room':'lake').hidden=true
      activated=true
    }
  }catch(e){failure(name,e)}
}
document.addEventListener('visibilitychange',()=>{
  if(document.hidden){
    resume=playing;pause();cancelAnimationFrame(tick);hiddenAt=performance.now()
  }else{
    prev=0;dirty=true;cancelAnimationFrame(tick);tick=requestAnimationFrame(draw)
    if(resume&&hiddenAt!==null)play()
    hiddenAt=null;resume=false
  }
})
addEventListener('resize',()=>{dirty=true})
for(const id of ['lake','room']){
  $(id).addEventListener('webglcontextlost',e=>{e.preventDefault();pause();notice('图形资源已释放，请刷新恢复三维画面。',10000)})
}
// The chapter dial and full map share the same six positions in an 800 × 560 drawing.
function displayLeg(index){
  const front=isIntro()
  $('where').textContent=front?'崇祯五年十二月':'第'+numerals[index]+'章'
  $('chapter').textContent=front?'杭州 · 西湖':chapters[index][0]
  const [x,y]=stops[index]
  $('book').style.setProperty('--mx',100*x/800+'%')
  $('book').style.setProperty('--my',100*y/560+'%')
  $('book').setAttribute('aria-label','西湖游踪 · '+$('chapter').textContent)
}
function readerJump(s){
  playingBeforeDialog=false; $('reader').close(); jump(s,true)
}
let selectedLeg=0
const pins=[]
function selectLeg(i){
  selectedLeg=(i+chapters.length)%chapters.length
  const [name,time]=chapters[selectedLeg]
  pins.forEach((pin,n)=>pin.setAttribute('aria-pressed',String(n===selectedLeg)))
  $('number').textContent='第'+numerals[selectedLeg]+'章'
  $('sectionName').textContent=name
  $('mapTime').textContent=clock(time)
  $('readHere').setAttribute('aria-label','从「'+name+'」听起')
  for(const b of $('verses').children)b.hidden=Number(b.dataset.leg)!==selectedLeg
  $('verses').scrollTop=0
  if(!reduced&&$('reader').open)$('verses').animate([{opacity:.2,transform:'translateY(5px)'},{opacity:1,transform:'none'}],{duration:270})
}
for(const [i,[name,time,first]] of chapters.entries()){
  const [x,y]=stops[i]
  const pin=document.createElement('button')
  pin.className='stop'
  pin.style.left=100*x/800+'%';pin.style.top=100*y/560+'%'
  pin.innerHTML='<i></i><span>'+name+'</span>'
  pin.setAttribute('aria-label','第'+numerals[i]+'章 '+name)
  pin.onclick=()=>selectLeg(i)
  $('map').append(pin);pins.push(pin)
  if(i>0){
    const mark=document.createElement('i');mark.style.left=100*time/duration+'%'
    mark.dataset.leg=i;$('marks').append(mark)
  }
  for(let j=first;j<(chapters[i+1]?.[2]??verses.length);j++){
    const b=document.createElement('button');b.textContent=verses[j].zh
    b.dataset.i=j;b.dataset.leg=i
    b.title=clock(verses[j].start)+' · 从这句听起'
    b.onclick=()=>readerJump(verses[j].start);$('verses').append(b)
  }
}
$('readHere').onclick=()=>readerJump(chapters[selectedLeg][1])
$('prevSite').onclick=()=>selectLeg(selectedLeg-1)
$('nextSite').onclick=()=>selectLeg(selectedLeg+1)
$('reader').addEventListener('keydown',e=>{
  if(!['ArrowLeft','ArrowRight'].includes(e.key))return
  e.preventDefault()
  selectLeg(selectedLeg+(e.key==='ArrowRight'?1:-1))
  pins[selectedLeg].focus({preventScroll:true})
})
function openPanel(id){
  playingBeforeDialog=playing; pause()
  if(id==='reader')selectLeg(chapterAt(now()))
  $(id).showModal()
  if(id==='reader')pins[selectedLeg].focus({preventScroll:true})
}
for(const d of dialogs){
  d.querySelector('[data-close]').onclick=()=>d.close()
  d.onclick=e=>{
    if(e.target!==d)return
    const r=d.getBoundingClientRect()
    if(e.clientX<r.left||e.clientX>r.right||e.clientY<r.top||e.clientY>r.bottom)d.close()
  }
  d.addEventListener('close',()=>{if(playingBeforeDialog)play();playingBeforeDialog=false})
}
$('book').onclick=$('browse').onclick=()=>openPanel('reader')
$('settings').onclick=()=>openPanel('prefs')
$('home').onclick=()=>{
  playingBeforeDialog=false; $('prefs').close();pause();setTime(0);setView('film');ensure(0)
  body.classList.add('opening'); displayLeg(0);choose(0);history.replaceState(null,'',location.pathname)
}
const entries=[...document.querySelectorAll('.entrances button')]
let chosen=0
function choose(i){
  chosen=(i+entries.length)%entries.length
  entries.forEach((b,n)=>b.classList.toggle('chosen',n===chosen))
}
entries.forEach((b,i)=>{
  b.onpointerenter=()=>choose(i)
  b.onfocus=()=>choose(i)
})
$('start').onclick=()=>{setView('film');jump(0,true)}
$('meet').onclick=()=>{setView('guest');jump(51.75,true)}
$('lens').onclick=()=>{
  setView(view==='film'?'guest':'film')
  if(isIntro())jump(0,true)
  manualHide=false; wake()
}
$('play').onclick=toggle
$('center').onclick=()=>center()
function mute(){
  media.muted=!media.muted; const label=media.muted?'打开声音':'静音'
  icon('sound',media.muted?'mute':'volume',label);$('sound').title=label+' M';wake()
}
$('sound').onclick=mute
function select(id,i){Array.from($(id).children).filter(e=>e.tagName==='BUTTON').forEach((b,j)=>b.setAttribute('aria-pressed',i===j))}
function subtitle(i){
  caption=i; lastIndex=-2; dirty=true; select('subs',i)
  $('captions').textContent=['中','双','字̸'][i]
  $('captions').title=['原文字幕','中英双语','字幕关闭'][i]+' · C'
}
// Static hosting may ignore byte ranges. Fetch only the selected 2.6 MB
// mix, then let the browser perform seeks against its own blob URL.
const mixes=['./reading.m4a','./lake.m4a']
const tracks=[]
let attached=-1,loading=false,request=0
async function attachTrack(){
  const i=track, id=++request
  loading=true
  const slow=setTimeout(()=>{if(id===request&&playing)notice('正在载入声音…',2500)},700)
  try{
    if(!tracks[i]){
      tracks[i]=fetch(mixes[i]).then(async res=>{
        if(!res.ok)throw Error('Audio HTTP '+res.status)
        const bytes=await res.arrayBuffer()
        if(bytes.byteLength<1000000)throw Error('Incomplete audio')
        return URL.createObjectURL(new Blob([bytes],{type:'audio/mp4'}))
      }).catch(e=>{tracks[i]=null;throw e})
    }
    const url=await tracks[i]
    if(id!==request)return
    media.src=url
    attached=i;loading=false;media.load()
    if(playing&&!document.hidden)play()
  }catch(e){
    if(id!==request)return
    loading=false;pause()
    notice('声音加载失败，请点击播放重试。',6000)
  }finally{clearTimeout(slow)}
}
function switchTrack(i){
  if(i===track)return
  target=now();media.pause();track=i;attached=-1
  select('track',i);attachTrack()
}
for(const [group,fn] of Object.entries({subs:subtitle,track:switchTrack,detail:i=>{
  quality=i;autoPixels=1;select('detail',i);dirty=true
}})){
  select(group,0); $(group).querySelectorAll('button').forEach((b,i)=>b.onclick=()=>fn(i))
}
$('captions').onclick=()=>{subtitle((caption+1)%3);notice(['原文字幕','中英双语','字幕关闭'][caption]);wake()}
$('copy').onclick=async()=>{
  const url=new URL(location.href);url.search='';url.hash='';url.searchParams.set('t',now().toFixed(2))
  if(view==='guest')url.searchParams.set('view','guest')
  const angle=Math.atan2(Math.sin(cam.yaw),Math.cos(cam.yaw))
  for(const [name,v] of Object.entries({...cam,yaw:angle})){
    if(Math.abs(v-(name==='zoom'?1:0))>.0005)url.searchParams.set(name,v.toFixed(3))
  }
  const stamp=clock(now())
  try{await navigator.clipboard.writeText(url.href);notice('已复制 '+stamp+' 的时间和视角')}
  catch{window.prompt('复制此刻的链接',url.href)}
}
if(!document.fullscreenEnabled&&!document.documentElement.webkitRequestFullscreen)$('full').hidden=true
$('full').onclick=async()=>{
  try{
    if(document.fullscreenElement||document.webkitFullscreenElement){
      if(document.exitFullscreen)await document.exitFullscreen();else await document.webkitExitFullscreen()
    }else if(document.documentElement.requestFullscreen)await document.documentElement.requestFullscreen()
    else await document.documentElement.webkitRequestFullscreen()
  }catch{notice('浏览器暂不允许全屏，可以试试浏览器菜单。')}
}
function showTime(t){
  const tip=$('tip'), rail=$('rail')
  tip.textContent=chapters[chapterAt(t)][0]+'　'+clock(t)
  tip.style.left=clamp(t/duration*rail.clientWidth,Math.min(62,rail.clientWidth/2),Math.max(rail.clientWidth/2,rail.clientWidth-62))+'px'
  tip.hidden=false
}
$('time').onpointermove=e=>{
  if(draggingTime)return
  const r=$('rail').getBoundingClientRect()
  showTime(duration*clamp((e.clientX-r.x)/r.width,0,1))
}
$('time').onpointerleave=()=>{if(!draggingTime)$('tip').hidden=true}
function startScrub(){if(!draggingTime){afterSeek=playing; pause();enter();draggingTime=true}}
$('time').onpointerdown=startScrub
$('time').oninput=e=>{startScrub();setTime(+e.target.value);center(true);ensure(now());progress(now());showTime(now())}
function endScrub(){$('tip').hidden=true;if(draggingTime){draggingTime=false;if(afterSeek)play()}}
$('time').onchange=$('time').onpointercancel=$('time').onpointerup=$('time').onblur=endScrub
const fingers=new Map()
let origin=[],pinch=0,oldTap=0,moved=false
const spacing=()=>{const [a,b]=[...fingers.values()];return Math.hypot(a.x-b.x,a.y-b.y)}
stage.onpointerdown=e=>{
  stage.setPointerCapture(e.pointerId);down=true;moved=false;origin=[e.clientX,e.clientY]
  fingers.set(e.pointerId,{x:e.clientX,y:e.clientY});if(fingers.size===2){pinch=spacing();moved=true}
  clearTimeout(autoHide)
}
stage.onpointermove=e=>{
  const pos=fingers.get(e.pointerId)
  if(!pos){if(e.pointerType==='mouse')wake();return}
  const dx=e.clientX-pos.x,dy=e.clientY-pos.y
  pos.x=e.clientX;pos.y=e.clientY
  if(fingers.size>1){
    const dist=spacing();to.zoom=clamp(to.zoom*dist/Math.max(1,pinch),.6,3.4);pinch=dist
  }else{
    if(Math.hypot(pos.x-origin[0],pos.y-origin[1])>5)moved=true
    if(moved){
      to.yaw-=dx*4.6/Math.max(innerWidth,560)/Math.sqrt(to.zoom)
      if(sceneAt(now())==='room')to.yaw=clamp(to.yaw,-.89,.89)
      const inside=sceneAt(now())==='room'
      to.pitch=clamp(to.pitch+dy*2.05/innerHeight/Math.sqrt(to.zoom),inside?-.65:-.85,inside?.90:1.23)
    }
  }
  if(moved)body.classList.add('quiet')
}
stage.onpointercancel=stage.onpointerup=e=>{
  fingers.delete(e.pointerId); if(fingers.size)return
  down=false
  if(!moved&&e.type==='pointerup'){
    const stamp=performance.now()
    if(stamp-oldTap<300){center();manualHide=false;wake();oldTap=0;return}
    oldTap=stamp
    manualHide=!isIntro()&&!body.classList.contains('quiet')
    body.classList.toggle('quiet',manualHide)
  }
  if(!manualHide)wake()
}
stage.onwheel=e=>{e.preventDefault();to.zoom=clamp(to.zoom*Math.exp(-clamp(e.deltaY,-200,200)*.0018),.6,3.4);wake()}
addEventListener('keydown',e=>{
  if(hasDialog()||e.altKey||e.metaKey||e.ctrlKey)return
  if(e.key==='Tab'&&body.classList.contains('quiet')){manualHide=false;wake()}
  if(isIntro()&&['ArrowUp','ArrowDown'].includes(e.key)){
    choose(chosen+(e.key==='ArrowUp'?-1:1))
    entries[chosen].focus({preventScroll:true})
    e.preventDefault();manualHide=false;wake();return
  }
  if(isIntro()&&e.key==='Enter'&&!e.target.closest?.('button')){
    entries[chosen].click();e.preventDefault();return
  }
  if(e.target===$('time')&&['ArrowLeft','ArrowRight'].includes(e.key))return
  switch(e.key.toLowerCase()){
    case ' ':if(isIntro())entries[chosen].click();else toggle();break
    case 'g':openPanel('reader');break
    case 'arrowleft':jump(now()-5);break
    case 'arrowright':jump(now()+5);break
    case 'v':$('lens').click();break
    case 'm':mute();break
    case 'c':$('captions').click();break
    case 'h':manualHide=!body.classList.contains('quiet');body.classList.toggle('quiet',manualHide);break
    case 'escape':manualHide=false;center();break
    default:return
  }
  e.preventDefault();wake()
})
document.addEventListener('focusin',e=>{
  if(e.target.closest?.('.chrome')&&e.target.matches(':focus-visible')){
    manualHide=false;wake()
  }
})
for(const el of document.querySelectorAll('.chrome')) el.addEventListener('pointermove',wake)
setView(view,false)
setTime(startAt)
attachTrack()
if(query.has('t')||view==='guest')enter()
ensure(now())
tick=requestAnimationFrame(draw)
