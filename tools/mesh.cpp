// Portable snapshot of the same performance as the film. This build needs
// neither an Apple GPU nor a copy of the rendered film. Units are centimetres.
#include "stage.hpp"
#include <cstdint>
#include <unordered_map>
#include <cstdlib>

namespace fireside {
struct Cluster {
 V p,n,c;
 unsigned count=0, material=0;
 float key=0, rim=0, ambient=0;
};
vector<Cluster> points;
vector<U> triangles;

void simplify(){
 // The cup handle, beard and irises need different spacing from the robe.
 static const float size[]={
 .39f,.159f,.36f,.68f,.143f,.25f,.26f,.163f,.035f,.37f,.29f,.46f,.64f,.01f,.27f,.21f};
 vector<U> id;
 unordered_map<uint64_t,U> cells;
 for(auto v:vert){
  U m=U(v.local.w);
  if(m>=size_t(sizeof(size)/sizeof(*size)))abort();
  float stride=size[m];
  if(m==HAIR&&v.p.y<63.f)stride=.26f;
  if(m==HAIR&&abs(v.p.x)>40&&v.p.y>82.f)stride=.24f;
  if(m==SKIN&&abs(v.p.x)>40&&v.p.y>82.f)stride=.32f;
  // Keep the six sides of a beam and the blade of a fold independent.
  unsigned sign=(v.n.x>0)*4+(v.n.y>0)*2+(v.n.z>0);
#ifdef LAKE_VIEW
  // From across the water a face spans only a few pixels.
  stride=m==SKIN||m==HAIR ? 2.55f : m==GOLD||m==BRONZE||m==GLAZE ? 2.7f : 4.8f;
  sign=0;
#endif
  uint64_t code=(m<<3)|((m==WOOD||m==BRONZE||m==SILK)?sign:0);
  for(int i=0;i<3;i++){
   auto value=lround(v.p[i]/stride);
   if(value < -32768 || value > 32767)abort();
   code=(code<<16)|uint16_t(value);
  }
  auto it=cells.emplace(code,points.size());
  if(it.second)points.emplace_back();
  U k=it.first->second;
  id.push_back(k);
  auto& b=points[k];
  b.material=m;
  b.p+=v.p;b.n+=v.n;b.c+=v.color;b.count++;
 }
 for(auto& b:points){b.p=b.p/b.count;b.n=un(b.n);b.c=b.c/b.count;}
 for(size_t i=0;i<ix.size();i+=3){
  U a=id[ix[i]],b=id[ix[i+1]],c=id[ix[i+2]];
  if(a!=b&&a!=c&&b!=c)triangles.insert(triangles.end(),{a,b,c});
 }
}
// Single-threaded light bake. Sample a soft practical above the stove, the
// blue skylight and several ambient directions. The viewer can then orbit
// without allocating shadow maps or performing extra scene passes.
void bake(V source,int channel,float weight){
 const int n=1024;
 vector<float> z(n*n,-1e4f);
 vector<V> pixel;
 const bool lamp=channel==0;
 V front=un(source-V{0,51,-3}),right=un(cross(Y,front)),up=cross(front,right);
 for(auto &pt:points){
  V d=pt.p-source;
  float depth=-dot(front,d);
  float scale=lamp?(.225f*n/max(8.f,depth)):n/346.f;
  pixel.push_back({n*.5f+dot(d,right)*scale,n*.5f+dot(d,up)*scale,lamp?1/max(1.f,depth):-depth});
 }
 for(size_t i=0;i<triangles.size();i+=3){
  V a=pixel[triangles[i]],b=pixel[triangles[i+1]],c=pixel[triangles[i+2]];
  if(lamp&&max({a.z,b.z,c.z})>.1f)continue;
  int x0=max(0,int(ceilf(min({a.x,b.x,c.x})))),x1=min(n-1,int(max({a.x,b.x,c.x})));
  int y0=max(0,int(ceilf(min({a.y,b.y,c.y})))),y1=min(n-1,int(max({a.y,b.y,c.y})));
  if(x0>x1||y0>y1)continue;
  b=b-a;c=c-a;
  float det=b.x*c.y-c.x*b.y;
  if(abs(det)<1.e-6f)continue;
  for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
   float l=((x-a.x)*c.y-(y-a.y)*c.x)/det;
   float r=((y-a.y)*b.x-(x-a.x)*b.y)/det;
   if(l>=0&&r>=0&&l+r<=1){
    float& h=z[y*n+x];
    h=max(h,a.z+l*b.z+r*c.z);
   }
  }
 }
 for(size_t i=0;i<points.size();i++){
  auto& pt=points[i]; V p=pixel[i];
  int x=lround(p.x),y=lround(p.y);
  float vis=1;
  if(x>=0&&x<n&&y>=0&&y<n){
   float nearest=z[y*n+x];
   float depth=lamp?(nearest>0?1/p.z-1/nearest:0.f):nearest-p.z;
   vis=1-sm(.24f,.94f,depth);
  }
  if(channel==0)pt.key+=vis*weight;
  if(channel==1)pt.rim+=vis*weight;
  if(channel==2)pt.ambient+=vis*weight;
 }
}
void save(){
 // Little endian. Magic, number of points, number of indices, spout origin.
 const uint32_t header[]={0x31465848,U(points.size()),U(triangles.size())};
 const float steam[]={lens.steam.x,lens.steam.y,lens.steam.z};
 fwrite(header,sizeof(header),1,stdout);fwrite(steam,sizeof(steam),1,stdout);
 for(auto& b:points){
  for(int k=0;k<3;k++){
   if(abs(b.p[k])>400)abort();
   int16_t p=int16_t(lround(b.p[k]*80));
   fwrite(&p,2,1,stdout);
  }
  for(int k=0;k<3;k++)putchar(uint8_t(lround(b.n[k]*127)));
  auto byte=[](float x){putchar(lround(sat(x)*255));};
  for(int k=0;k<3;k++)byte(b.c[k]);
  putchar(b.material);byte(b.key);byte(b.rim);byte(b.ambient);
 }
 // Adjacent triangles nearly always share a vertex. Delta coding saves
 // most of the index payload after compression, with no custom bitstream.
 U last=0;
 for(auto a:triangles){
  U delta=a-last;
  fwrite(&delta,4,1,stdout);
  last=a;
 }
}
}
int main(){
 using namespace fireside;
 seed=13;
#ifdef LAKE_VIEW
 T=46.5f;
#else
 T=1317.f/24;
#endif
 // The two reaction closeups are edited separately in the film. Open the
 // lens here to see both sides of the stove at the same instant.
 look({-16,72,287},{-2,47,-11},255,40,{-2,47,-11});
#ifndef LAKE_VIEW
 interior();
#endif
 guest(0); guest(1); boy(); stove();
 simplify();
 fprintf(stderr,"%zu vertices / %zu triangles -> %zu / %zu\n",vert.size(),ix.size()/3,points.size(),triangles.size()/3);
 for(int j=0;j<6;j++){
  float a=j*2.39996f;
  bake({5+10*cosf(a),111,25+10*sinf(a)},0,1.f/6);
  bake({-295+72*cosf(a),295,-400+72*sinf(a)},1,1.f/6);
  bake({495*cosf(a),114+81.f*j,495*sinf(a)},2,1.f/6);
 }
 save();
 return fflush(stdout)||ferror(stdout);
}
