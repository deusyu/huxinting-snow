#include <metal_stdlib>
using namespace metal;
struct Vertex {float3 p,n,c; float4 loc;};
struct Shot {float3 eye,r,u,f; float4 param,steam,sun;};
struct V {float4 pos [[position]]; float3 p,n,c; float4 loc;};
constant float2 frame=float2(1920,1080);
constant float3 fire=float3(1.,.461,.158);
float bell(float x){return exp(-x*x);}
float h(float2 p){
 float3 v=fract(float3(p.xyx)*float3(.1031,.103,.0973));v+=dot(v,v.yzx+33.33);return fract((v.x+v.y)*v.z);
}
float noise(float2 p){
 float2 b=floor(p),f=fract(p);f=f*f*(3.-2.*f);
 return mix(mix(h(b),h(b+float2(1,0)),f.x),mix(h(b+float2(0,1)),h(b+1.),f.x),f.y);
}
float cloud(float2 p){float x=noise(p);p=float2(1.47*p.x+1.7*p.y,1.7*p.x-1.47*p.y);return x+.46*noise(p+24)+.22*noise(2.1*p+55)+.099*noise(p*4.2);}
vertex V vs(uint i [[vertex_id]], const device Vertex* data [[buffer(0)]],constant Shot& a [[buffer(1)]]){
 Vertex b=data[i];float3 q=b.p-a.eye;
 float d=dot(q,a.f);
 V o;o.pos=float4(dot(q,a.r)*2.*a.param.y,dot(q,a.u)*3.55555556*a.param.y,d-1.5,d);
 o.p=b.p;o.n=b.n;o.c=b.c;o.loc=b.loc;return o;
}
float flick(float t){return .99+.047*sin(t*13.1)+.072*sin(t*5.9)+.032*sin(t*26.+.2);}
// Colour in this pass is scene linear. Distances throughout the set are cm.
// One warm paper source, the lake through the eaves, fire low on the faces.
constant float3 practical=float3(5.,111.,25.);
constant float3 moon=float3(-.75,.61,-1.);
constant float3 paper=float3(1.,.655,.354);
constant float3 winter=float3(.32,.58,.87);
constant float3 coal=float3(1.,.314,.084);
float4 lampCoords(float3 P,int j){
 float3 f=j==0?normalize(float3(0.,53.,-3.)-practical):-normalize(moon);
 float3 r=normalize(cross(f,float3(0,1,0))),u=cross(r,f);
 float3 q=P-(j==0?practical:float3(0.,52.,-10.)-f*390.);
 float z=dot(q,f);
 float2 xy=float2(dot(q,r),dot(q,u));
 return j==0?float4(xy*.438,z-6.,z):float4(xy/161.,z/800.,1.);
}
vertex float4 umbra(uint i [[vertex_id]],const device Vertex* data [[buffer(0)]],constant int& light [[buffer(1)]]){
 return lampCoords(data[i].p,light);
}
constexpr sampler shadeLook(coord::normalized,filter::linear,address::clamp_to_edge,compare_func::less_equal);
constexpr sampler pointLook(coord::normalized,filter::nearest,address::clamp_to_edge);
float vis(depth2d<float> map,float3 p,float3 n,int j,float cosine){
 float4 h=lampCoords(p+n*(.09+.15*(1.-cosine)),j);
 float3 uvz=h.xyz/h.w;
 if(h.w<6.&&j==0)return 1.;
 if(any(abs(uvz.xy)>.999))return 1.;
 float2 uv=uvz.xy*float2(.5,-.5)+.5;
 float bias=j==0? .000045+.000035*(1.-cosine):.00025;
 float sm=0.,k=0.;
 for(int i=0;i<8;i++){
  float b=map.sample(pointLook,uv+float2(cos(float(i)*2.40),sin(float(i)*2.40))*(.0018+.00078*i));
  if(b<uvz.z-bias){
   sm+=j==0?max(0.,h.w-6./max(1.e-5,1.-b)):(uvz.z-b)*800.;k+=1.;
  }
 }
 float d=sm/max(1.,k);
 float rad=clamp(j==0? .219/h.w*(12.5*d/max(15.,h.w-d)):.00136*d,.00081,.015);
 float v=0.;
 for(int i=0;i<20;i++){
  float2 a=float2(cos(float(i)*2.4),sin(float(i)*2.4))*sqrt((i+.5)/20.);
  v+=map.sample_compare(shadeLook,uv+rad*a,uvz.z-bias-rad*length(a)*(1.-cosine)*(j==0?.12:.24));
 }
 return mix(v/20.,1.,smoothstep(.82,.996,max(abs(uvz.x),abs(uvz.y))));
}
float glint(float3 n,float3 h,float r){
 float ndh=saturate(dot(n,h));
 float a=r*r;
 float denom=max(.0001,ndh*ndh*(a-1.)+1.);
 return min(180.,a/(denom*denom));
}
float hash3(float3 p){p=fract(p*float3(.1031,.103,.0973));p+=dot(p,p.yzx+33.33);return fract((p.x+p.y)*p.z);}
float fb(float2 p){return cloud(p)-.885;}
float2 cord(float3 p){return float2(p.x+.479*p.y-.357*p.z,.738*p.y+.746*p.z-.193*p.x);}
fragment float4 fs(V o [[stage_in]],constant Shot& a [[buffer(1)]],depth2d<float> keyShadow [[texture(0)]],depth2d<float> rimShadow [[texture(1)]]){
 float t=a.param.x;float3 P=o.p;
 float dep=dot(P-a.eye,a.f);
 int m=int(o.loc.w+.1);
 float3 N=normalize(o.n+float3(.000001)),E=normalize(a.eye-P);if(dot(N,E)<0)N=-N;
 float3 p=o.loc.xyz;
 float2 uv=cord(p);
 float3 albedo=pow(max(o.c,float3(.0003)),float3(2.06));
 float detail=1.-smoothstep(.04,.3,length(fwidth(uv)));
 float grain=noise(uv*9.)-.5;
 float rough=.52,shine=.011;
 float3 patina=1.;
 float3 jitter=float3(grain,noise(uv*8.+7.)-.5,noise(uv*12.+2.52)-.5);
 float sparks=flick(t);
 if(m==2){
  float2 wood=abs(N.y)>.6?p.xz:p.xy;
  if(abs(N.x)>.65)wood=p.zy;
  if(abs(P.y-75.)<75.&&length(P.xz)>95.&&abs(N.y)<.65)wood=wood.yx;
  float k=fb(wood*float2(.056,.91)+noise(wood*.088)*1.13);
  float fibres=fb(wood*float2(.17,6.32)+.39*k);
  albedo*=.93+.47*k+.24*fibres+.15*grain+.11*cos(15.*k);
  N=normalize(N+.085*jitter+float3(.025,.052,.014)*fibres);
  rough=.29+.11*k;shine=.018;
 }else if(m==1){
  float freck=fb(uv*1.42);
  float pore=fb(uv*13.83);
  float map=fb(uv*.54);
  float poreEdge=fb(uv*6.2);
  albedo*=float3(.848,.935,1.047)*(.974+.133*freck+.153*detail*pore+.085*poreEdge);
  albedo*=1.-.098*detail*bell((pore-.348)*11.)*smoothstep(.12,.51,map);
  albedo*=1.+map*float3(.033,.086,.095);
  albedo*=1.-.22*smoothstep(.43,.75,freck)*smoothstep(.18,.7,pore);
  N=normalize(N+(.073*detail+.017)*jitter);
  rough=.443-.138*map;shine=.009;
 }else if(m==3||m==12){
  float w=fb(uv*.43);
  float2 f=uv*float2(33.,39.)+1.37*w;
  float2 weave=sin(f+.43*sin(f.yx));
  float yarn=.75*weave.x+.86*weave.y;
  albedo*=1.+.214*w+grain*.24+(.11*detail)*yarn+.073*fb(uv*float2(.3,7.));
  N=normalize(N+jitter*.185+.05*detail*float3(weave.x,weave.y,yarn));
  rough=.66;shine=m==3?.007:.004;
 }else if(m==4){
  albedo*=.89+.46*grain;
  rough=.385;shine=.0045;N=normalize(N+.22*jitter);
 }else if(m==5||m==6){
  float pat=fb(uv*.783),k=fb(uv*3.36);
  float dents=fb(uv*.31);
  float scratch=noise(float2(p.y*31.+pat*.43,(p.x+p.z)*.58))-.5;
  float ox=smoothstep(.075,.76,pat+.34*k+.46*grain+.42*dents);
  albedo*=m==5?1.15:.87;
  albedo*=.94+.59*pat+.21*grain+.42*dents+.29*scratch;
  albedo=mix(albedo,float3(.056,.078,.059),.55*ox);
  rough=clamp((m==5?.21:.3)+.074*pat+.092*k+.129*ox+.1*scratch,.104,.61);
  shine=m==5?.242:.186;
  patina=mix(float3(1.,.715,.439),float3(.46,.582,.53),ox);
  N=normalize(N+.117*jitter+.09*float3(pat,k,dents)+float3(0,.072,0)*scratch);
 }else if(m==7||m==15){
  float pat=fb(uv*2.11),l=fb(uv*.67+.17*pat);
  if(m==7){
   albedo*=.975+.114*l+.068*pat+.07*grain;
   albedo*=1.-.54*smoothstep(.49,.68,pat+.6*grain)*smoothstep(.06,.45,l);
   albedo*=.89+.13*saturate(N.y);
   N=normalize(N+.015*jitter+float3(.01*pat,.02*l,.008*grain));
  }else N=normalize(N+.028*float3(fb(uv*2.+t*4.),0,fb(uv*.5-t*5.)));
  rough=m==7?.112:.074;shine=m==7?.065:.11;
 }else if(m==8){shine=.008;rough=.18;}
 float3 radK=practical-P;
 float3 radB=float3(0.,21.,4.)-P;
 float3 L=normalize(radK),A=normalize(radB),R=normalize(moon);
 float ndv=saturate(dot(N,E)),ndk=dot(N,L),ndr=dot(N,R),ndb=dot(N,A);
 float facing=1.-ndv;
 float3 ray=reflect(-E,N);
 float K=1.27/(.58+dot(radK,radK)*.000064);
 float B=1.08*sparks/(.37+dot(radB,radB)*.00022);
 float kc=vis(keyShadow,P,N,0,saturate(ndk));
 float rc=vis(rimShadow,P,N,1,saturate(ndr));
 // A soft bounce from the cashmere and coals. Screen-right edge is darker.
 float3 hemi=mix(float3(.032,.021,.014),float3(.078,.124,.19),.51+.47*N.y);
 float3 soft=hemi*float3(.93,.97,1.044);
 float g=pow(facing,4.);
 float3 back=1.56*winter;
 float3 side=normalize(float3(.91,.48,-.63));
 float ndo=dot(N,side);
 float3 diff=paper*K*(.138+.862*kc)*saturate(ndk+.07)+coal*B*saturate(ndb+.09)*.425;
 diff+=back*(.11+.89*rc)*saturate(ndr)+float3(.182,.155,.117)*saturate(ndo);
 diff+=float3(.035,.044,.068)*saturate(-ndk);
 float3 spec=paper*K*(.09+.91*kc)*glint(N,normalize(L+E),rough)*saturate(ndk);
 spec+=back*(.22+.78*rc)*glint(N,normalize(R+E),rough)*saturate(ndr);
 spec+=coal*B*glint(N,normalize(A+E),rough*1.26)*saturate(ndb);
 spec+=float3(.66,.46,.29)*glint(N,normalize(side+E),rough*.8)*saturate(ndo);
 if(m==1){
   // broad diffusion and warm transmission along the shadow terminator
   soft+=float3(.136,.061,.031)*K*bell(ndk*2.16)*(.32+.68*kc);
   soft+=float3(.114,.028,.012)*B*bell(ndb*1.74);
   // Snow through the opening returns blue light from the landing.
   float frost = saturate(dot(N,normalize(float3(sign(P.x)*.78,.43,.62))));
   soft+=float3(.025,.051,.089)*frost*(1.-saturate(ndk));
   soft+=.32*float3(.36,.081,.019)*bell((ndk+.63)*2.6)*facing;
 }
 float3 col=albedo*(soft+diff)+shine*spec*patina*(.58+.96*facing);
 if(m==3||m==4||m==12){
  float fuzz=pow(facing,2.65)*(.53+grain*.47);
  col+=fuzz*(.11*paper*K*kc*saturate(ndk+.26)+.134*back*rc*saturate(ndr+.32)+.077*coal*B*saturate(ndb+.1));
 }
 if(m==5||m==6||m==7||m==15){
  // Reflection from the broad lake opening and vertical mullions.
  float3 d=ray;
  float2 q=float2(atan2(d.x,d.z),d.y);
  float strip=smoothstep(-.29,-.16,q.y)*(1.-smoothstep(.31,.47,q.y));
  strip*=.41+.59*smoothstep(.22,.46,abs(sin(7*q.x)));
  float3 refl=winter*strip*(.66-.46*d.z)+.36*paper*bell((d.y-.52)*8.);
  float amber=bell((d.y-.21)*6.)*pow(abs(sin(3.3*q.x+.48)),18.);
  refl+=paper*amber*2.7+coal*bell((d.y+.71)*7.)*B*.24;
  col+=patina*refl*(.019+.14*shine+.42*g)*saturate(.7+.5*N.y);
  if(m==15){
   float2 pr=P.xz+float2(.27,-.4)*P.y+ray.xz*4.71;
   float lightStrip=bell((fract(pr.x*.312+.072*pr.y)-.5)*10.);
   float spread=bell((fract(pr.y*.074)-.5)*3.);
   float glimmer=pow(saturate(dot(normalize(ray),normalize(float3(.09,.33,-1.)))),12.);
   col=col*.126+.067*refl+float3(.045,.026,.011)+paper*(.055+.42*glimmer)*lightStrip*spread;
   col+=paper*glimmer*bell((dot(N,ray)-.233)*31.)*.27;
   col+=.046*spec;
  }
 }
 if(m==5||m==6){
   float r=length(P.xz);
   col*=.61;
   if(P.y<36.)col+=coal*sparks*(.11*bell((P.y-19.5)/3.5)+.49*bell((P.y-22.5)/2.85)*saturate(-N.y))*smoothstep(5.,12.,r);
 }
 // Cool north sky grazes flyaway hairs. The reverse edge catches the
 // practical behind the guests. Both extend just over the waxy skin edges.
 if(m==1||m==3||m==4||m==12){
  float3 gl=normalize(float3(-1.35,.44,-.64));
  float3 amber=normalize(float3(.96,.46,-1.0));
  float k=pow(facing,m==4?1.42:2.44);
  float d=max(0.,dot(gl,N)),r=max(0.,dot(amber,N));
  float3 sil=winter*d*d*rc*1.16+paper*r*r*1.23;
  col+=sil*(.028+.321*k)*(m==3?.58:m==1?.48:1.)*smoothstep(17.,79.,P.y);
  if(m==1)col+=pow(facing,3.)*float3(.11,.029,.007)*saturate(ndk+.19);
  if(m==1||m==4){
   float hairline=m==1?.094:.15;
   col+=hairline*sil*pow(facing,2.)*(1.+.41*grain);
  }
 }
 if(m==8){
   // Each cornea already has a pair of shaped, lid-clipped reflections.
   // Do not reflect the entire luminous paper a second time over a pupil.
   col=albedo*(float3(.277,.273,.274)+.116*diff)+.00081*min(spec,float3(3.4));
 }
 if(m==9)col=albedo*(.86+.36*grain+2.62*abs(dot(E,N)))*(.8+.2*sparks);
 if(m==10)col=albedo*float3(1.42,2.81,2.59)*(.83+4.2*smoothstep(.26,1.42,cloud(uv*.8+t*.49)))*sparks;
 if(m==13)col=albedo*2.45;
 if(m==11)col=albedo*(.20+.16*saturate(N.y)+grain*.061)*float3(.56,.83,1.);
 if(m==12||P.y<1.6){
  float ao=1.-.67*bell(length(P.xz)/26.);
  ao*=1.-.86*bell((abs(P.x)-72.)/31.)*bell(P.z/37.);
  ao*=1.-.73*bell(P.x/23.)*bell((P.z+47.)/26.);
  col*=ao;
 }
 if(m==2&&abs(P.y-9.)<.43&&abs(P.z-60.)<17.)col*=1.-.73*bell(length(P.xz-float2(0,60))/5.);
 col=mix(col,float3(.048,.077,.097),.13*smoothstep(145.,505.,dep));
 return float4(clamp(col,0.,12.),dep-a.param.z);
}
// Before the lens, place fog, falling snow, and the translucent vapour over
// the kettle. The background is at optical infinity, not on the railing.
float2 project(float3 p,constant Shot&a){
 float3 v=p-a.eye;return frame*.5+float2(dot(v,a.r),-dot(v,a.u))*a.param.y*1920./max(.1,dot(v,a.f));
}
constexpr sampler samp(coord::pixel,address::clamp_to_edge,filter::linear);
float2 spiral(float2 v){return float2(-.73737*v.x-.67549*v.y,.67549*v.x-.73737*v.y);}
float3 wintry(float3 dir,float t){
 float x=atan2(dir.x,-dir.z),y=-dir.y;
 float2 uv=float2(x,y);
 float mist=fb(uv*float2(6.,20.)+float2(t*.024,7.8));
 float3 sky=mix(float3(.023,.043,.069),float3(.148,.223,.26),saturate(.55+y*2.6+.26*mist));
 for(int j=0;j<4;j++){
   float hi=fb(float2(3.83*x+4.7*j,8.73*j))*.178-.176+.069*j;
   sky=mix(sky,float3(.013,.044,.069)+mist*.017,smoothstep(hi-.014,hi+.017,y)*(.34+.094*j));
 }
 float water=.056;
 float fog=bell((y-.044-mist*.035)*12.);
 float r=fb(uv*float2(9,172)+float2(0,t*.69));
 sky=mix(sky,float3(.029,.069,.093)+.047*r,smoothstep(water-.008,water+.008,y));
 sky+=fog*float3(.042,.056,.065);
 return sky;
}
float drift(float2 uv,float t,float layer){
 float2 cell=uv*float2(12.3+layer*1.7,13.6+layer*2.69);
 cell+=float2(.33*t+.17*sin(t*1.7+layer),-(.84+.11*layer)*t)+23.67*layer;
 float2 s=floor(cell);float r=h(s+9.76);
 float2 centre=.22+.56*float2(h(s+8.),h(s+.67));
 centre.x+=.096*sin(t*2.55+2.6*r);
 float2 p=fract(cell)-centre;
 p.y*=.86;
 return (.34+.66*r)*bell(length(p)/(.011+.012*r+.002*layer));
}
kernel void develop(texture2d<float> lit [[texture(0)]],texture2d<float,access::write> neg [[texture(4)]],constant Shot&a [[buffer(0)]],uint2 id [[thread_position_in_grid]]){
 float2 xy=float2(id)+.5;
 float t=a.param.x,w=1920.*a.param.y;
 float4 c=lit.read(id);
 float z=c.a+a.param.z;
 float3 col=c.rgb;
 float2 ray=(xy-frame*.5)/w;float3 dir=a.f+a.r*ray.x-a.u*ray.y;
 float2 uv=float2(atan2(dir.x,-dir.z),-dir.y);
 if(z>1490.){
  col=wintry(dir,t);
 }else{
  float phi=h(float2(id%1024u))*6.283185;
  float2 v=float2(cos(phi),sin(phi));
  float ao=0.;
  for(int i=0;i<15;i++){
   v=spiral(v);float u=(i+.5)/15.;
   float r=.11+4.2*u*u;
   float2 offset=v*max(1.,r*w/z);
   float z1=c.a-lit.sample(samp,xy+offset).a;
   float z2=c.a-lit.sample(samp,xy-offset).a;
   // A pair of opposite samples cancels the surface slope.
   float occ1=z1*rsqrt(z1*z1+r*r);
   float occ2=z2*rsqrt(z2*z2+r*r);
   float sum=max(0.,occ1+occ2-.082);
   ao+=sum*(1.-smoothstep(.88+2.1*r,4.+6.8*r,min(abs(z1),abs(z2))));
  }
  col*=exp(-min(1.63,ao*.13));
 }
 float3 P=dir*z+a.eye;
 if(P.z < -79.){
  float snow=0.;
  for(int j=0;j<4;j++)snow+=drift(uv,t,j);
  col+=float3(.49,.584,.69)*snow*.22*smoothstep(85.,430.,-P.z);
 }
 // Resolved layers of rising eddies. Lid, steam and flames have independent clocks.
 float3 origin=a.steam.xyz;
 float distance=dot(origin-a.eye,a.f);
 float2 u=(xy-project(origin,a))*distance/w;u.y*=-1.;
 if(u.y>0.&&u.y<76.&&z>distance-2.1&&a.steam.w>.001){
  float y=u.y;
  float gust=sin(y*.157-t*2.84)+.62*sin(y*.325-t*5.3+.26*sin(t));
  float2 st=float2(u.x-.087*y*gust-.214*y*sin(.584*t+1.1),y);
  float width=1.24+y*.164;
  float plume=0.;
  for(int j=0;j<3;j++){
   float2 v=st*float2(.147,.072)+float2(j*5.37,-1.72*t);
   v+=float2(fb(v*1.3+j+t*.2),fb(v*1.54-t*.23))*1.124;
   float f=fb(v+fb(2.04*v)*.5);
   plume+=bell((st.x+(1.-j)*width*.67+f*width)/width)*smoothstep(-.43,.52,f)*(.47+.082*j);
  }
  float haze=plume*smoothstep(0.,2.3,y)*exp(-y*.044)*smoothstep(-2.,1.2,z-distance);
  col=mix(col,mix(float3(.97,.7,.38),float3(.62,.73,.78),saturate(y*.050)),a.steam.w*haze);
 }
 neg.write(float4(col,z),id);
}
kernel void focus(texture2d<float> neg [[texture(4)]],texture2d<float,access::write> sharp [[texture(1)]],constant Shot&a [[buffer(0)]],uint2 id [[thread_position_in_grid]]){
 float2 xy=float2(id)+.5;
 float4 c=neg.read(id);
 float z=c.a;
 float coc=a.param.w*(1.-a.param.z/max(9.,z));
 float amt=clamp(abs(coc),.62,24.);
 float phi=h(float2(id%1024u))*6.283185;
 float2 v=float2(cos(phi),sin(phi));
 float3 col=c.rgb;float count=1.;
 int samples=amt<2.?8:amt<9.?32:68;
 for(int i=0;i<samples;i++){
  v=spiral(v);
  float u=(i+.5)/float(samples);
  float4 x=neg.sample(samp,xy+v*sqrt(u)*amt);
  float blur2=abs(a.param.w*(1.-a.param.z/max(9.,x.a)));
  float wt=1.-smoothstep(1.,max(2.,z*.055),z-x.a)*(1.-smoothstep(.2*amt,.89*amt,blur2));
  col+=x.rgb*wt;count+=wt;
 }
 // Let defocused foreground colour spill over sharp edges, using the
 // neighbour's own circle of confusion, so the silhouette isn't razor-cut.
 float3 nearCol=0.;float nearCount=0.;
 for(int i=0;i<24;i++){
   v=spiral(v);
   float radius=21.*(i+.93)/24.;
   float4 n=neg.sample(samp,xy+v*radius);
   float blur=max(-a.param.w*(1.-a.param.z/max(9.,n.a)),0.);
   float w=smoothstep(radius-.35,radius+.35,blur)*smoothstep(2.,7.,z-n.a);
   nearCol+=w*n.rgb;nearCount+=w;
 }
 col=mix(col/count,nearCol/max(nearCount,.01),min(.87,nearCount*.054));
 // Light outside the winter pavilion catches individual flakes. Each
 // plane has independent drift and a world offset under the moving lens.
 if(z>42.){
   float3 dir=a.f+(a.r*(xy.x-960.)-a.u*(xy.y-540.))/(1920.*a.param.y);
   float s=0.;
   for(int j=0;j<4;j++){
    float dis=j==0?75.:j==1?192.:j==2?320.:382.;
    float3 point=dir*dis+a.eye;
    float2 st=float2(point.x+.41*point.z,-point.y+.28*point.z)/420.;
    float f=drift(st,a.param.x*.86+j*19.,j);
    s+=f*smoothstep(dis-7.,dis+13.,z)*(j==0?.072:.171);
   }
   col+=float3(.81,.897,1.)*s*.74;
 }
 sharp.write(float4(col,1.),id);
}
float3 film(float3 x){
 float3 d=x*(2.13*x+.115)/(x*(2.21*x+.59)+.192);
 return pow(max(.0,d),float3(.465));
}
kernel void printShot(texture2d<float> img [[texture(1)]],texture2d<float> glow [[texture(2)]],texture2d<float> broad [[texture(3)]],constant Shot&a [[buffer(0)]],device uchar4* out [[buffer(1)]],uint2 id [[thread_position_in_grid]]){
 float2 p=(float2(id)+.5)/frame-.5;
 float3 c=img.read(id).rgb;
 float3 g=glow.read(id).rgb,b=broad.read(id).rgb;
 // In portraits keep the lantern halo, but exclude diffuse skin from
 // the source of the effect. Otherwise the iris on the lit side goes milky.
 float halo=.076+.924*smoothstep(.46,1.08,max(b.r,g.r*.84));
 c+=(max(g-.52,0.)*.174+max(b-.27,0.)*.175)*halo;
 c+=b*(.008+.024*halo);
 // Optical halation outside the lamp and in the red core of the fire
 c+=float3(.175,.069,.019)*halo*max(0.,b.r-b.b*1.76-.107);
 c+=float3(.051,.088,.094)*smoothstep(.06,.43,b.b-b.r)*b.b;
 c*=.773-.83*dot(p,p);
 float lum=dot(c,float3(.25,.64,.11));
 c=mix(c,float3(lum),.091);
 c=film(c*float3(1.,1.016,1.06));
 c+=float3(.012,.022,.034)*(1.-c)*(1.-c);
 c+=.025*(h(float2(id%1024u)+fract(a.param.x)*86.)-.5);
 out[id.y*1920u+id.x]=uchar4(uchar3(255.*saturate(c)+.5),255);
}
