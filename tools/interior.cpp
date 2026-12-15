// Portable offline skinning of the film's parametric meshes. Units: cm.
// Each piece has one animated local space and a small set of signed 8-bit
// corrective shapes. A greedy matrix cross approximation selects those shapes
// directly from the performance. It has no training or library dependencies.
#define DYNAMIC_IRIS
#include "mesh.hpp"
#include <cassert>
#include <array>
using namespace fireside;
void bytes(const void *p,size_t n){if(n&&fwrite(p,1,n,stdout)!=n)abort();}
void scalar(U v){bytes(&v,4);}
void number(float v){bytes(&v,4);}
void vec(V v){number(v.x);number(v.y);number(v.z);}
V inverse(Axis a,V d){
 return V{dot(d,a.r),dot(d,a.u),dot(d,a.f)}/dot(a.r,a.r);
}
struct Shape {
 vector<float> curve;
 vector<signed char> data;
};
struct Piece{
 U n=0,indexCount=0;
 vector<Axis> keys;
 vector<V> pose;
 vector<U> map,ref;
 vector<float> delta;
 vector<Shape> deformations;

 float tol,radius2=0;
 bool eye=false;

 void prepare(size_t frames) {
  n=points.size();indexCount=triangles.size();
  map=id;
  ref.resize(n);
  for(U i=0;i<map.size();i++)ref[map[i]]=i;
  for(auto &b:points)eye|=b.material==EYE;
  delta.reserve(frames*n*3);
  for(auto &b:points){
   pose.push_back(b.p);
  }
 }
 void sample(Axis a){
  keys.push_back(a);
  for(U i=0;i<n;i++){
   auto &v=vert[ref[i]];
   V local=inverse(a,v.p-a.p);
   radius2=max(radius2,dot(local,local));
   V d=local-pose[i];
   delta.insert(delta.end(),{d.x,d.y,d.z});
  }
 }
 void reduce(){
  // Approximate D(frame,xyz vertex) = sum curve(frame) * shape(xyz vertex).
  // Quantize before subtracting so later shapes also compensate rounding.
  size_t rows=keys.size(),cols=n*3;
  if(rows<2)return;
  float worst=0;
  // The oral cavity deforms under the lip margins. Local wrinkles and
  // consonant closures need more modes than the clothing does.
  const int limit=tol<.03f?64:32;
  for(int iteration=0;iteration<=limit;iteration++){
   size_t best=0;
   worst=0;
   for(size_t k=0;k<delta.size();k++){
    float e=fabsf(delta[k]);
    if(e>worst){worst=e;best=k;}
   }
   if(worst<=tol||iteration==limit)break;
   size_t x=best%cols,y=best/cols;
   auto &mode=deformations.emplace_back();
   mode.curve.resize(rows);
   mode.data.resize(cols);
   float sign=delta[best]<0?-1.f:1.f;
   vector<float> shape(cols);
   for(size_t i=0;i<cols;i++){
    int q=lroundf(delta[y*cols+i]*(127.f/worst)*sign);
    mode.data[i]=q;shape[i]=float(q)/127.f;
   }
   for(size_t j=0;j<rows;j++){
    float *v=delta.data()+j*cols;
    float a=mode.curve[j]=v[x];
    for(size_t i=0;i<cols;i++)v[i]-=a*shape[i];
   }
  }
  fprintf(stderr," %u pts, %zu modes, last residual %.3f cm\n",n,deformations.size(),worst);
  vector<float>().swap(delta);
 }
 void write(){
  scalar(n); scalar(indexCount);scalar(deformations.size());scalar(eye);
  // Conservative local sphere over every key, with room for quantization.
  number(sqrtf(radius2)+1.f);
  for(auto &a:keys){vec(a.p);vec(a.r);vec(a.u);vec(a.f);}
  for(auto &d:deformations)bytes(d.curve.data(),d.curve.size()*4);
  // The JS reader lays out the sparse corrective positions as RGBA8 texels.
  for(auto &d:deformations)bytes(d.data.data(),d.data.size());
  // Only the RGB8 deltas break word alignment. Avoid ftell on a pipe.
  for(size_t i=n*deformations.size()*3;i%4;i++)putchar(0);
 }
};
// The four lamp samples leave terraces across a cheek as the actor turns.
// Diffuse visibility over the skin mesh only, keeping the actual geometry,
// lip colour, lashes and other materials sharp. The eye margins are separate
// islands and so never receive light from the opposite lid.
void softenSkinShadows(){
 vector<array<U,3>> skin;
 vector<U> nodes;
 for(U i=0;i<points.size();i++)if(points[i].material==SKIN)nodes.push_back(i);
 if(nodes.empty())return;
 for(size_t i=0;i<triangles.size();i+=3){
  U a=triangles[i],b=triangles[i+1],c=triangles[i+2];
  if(points[a].material==SKIN&&points[b].material==SKIN&&points[c].material==SKIN)
   skin.push_back({a,b,c});
 }
 vector<V> light(points.size()),sum(points.size());
 vector<float> degree(points.size(),0);
 for(auto i:nodes){
  auto &p=points[i];light[i]={p.key,p.rim,p.ambient};
 }
 for(auto t:skin)for(auto i:t)degree[i]+=2;
 for(int it=0;it<14;it++){
  for(auto i:nodes)sum[i]=V{};
  for(auto t:skin){
   auto [a,b,c]=t;
   sum[a]+=light[b]+light[c];sum[b]+=light[c]+light[a];sum[c]+=light[a]+light[b];
  }
  for(auto i:nodes)if(degree[i]>0)light[i]=mix(light[i],sum[i]*(1.f/degree[i]),.7f);
 }
 for(auto i:nodes){
  auto &p=points[i];p.key=light[i].x;p.rim=light[i].y;p.ambient=light[i].z;
 }
}
vector<Vertex> all;
vector<U> ind;
vector<Part> bounds;
template<class Gen>
void generate(float from,float until,float base,vector<float> times,Gen generateFrame,bool lit=true){
 fprintf(stderr,"shot %.3f → %.3f (%zu keys)\n",from,until,times.size());
 auto run=[&](float t){
  vert.clear();ix.clear();parts.clear();
  T=t;seed=13;Face::sitter=0;
  look({-16,72,287},{-2,47,-11},255,40,{-2,47,-11});
  joint(world);generateFrame();
  parts.push_back({U(vert.size()),U(ix.size()),world,0});
  swap(all,vert);swap(ind,ix);swap(bounds,parts);
 };
 run(base);
 vector<Piece> pieces(bounds.size()-1);
 vector<Cluster> combined;
 vector<U> indices;
 auto split=[&](U i){
  auto a=bounds[i],b=bounds[i+1];
  vert.assign(all.begin()+a.at,all.begin()+b.at);
  ix.assign(ind.begin()+a.i,ind.begin()+b.i);
  for(auto &k:ix){k-=a.at;assert(k<vert.size());}
 };
 for(U i=0;i<pieces.size();i++){
  auto &p=pieces[i];
  split(i);
  auto a=bounds[i];
  p.tol=a.tolerance;
  points.clear();triangles.clear();
  simplify(p.tol);
  p.prepare(times.size());
  // Store an unrounded rest vertex for the local shape coordinates. A weld
  // keeps the averaged rest position but follows a single source trajectory.
  for(U j=0;j<p.n;j++)p.pose[j]=inverse(a.a,vert[p.ref[j]].p-a.a.p);
  for(auto k:triangles)indices.push_back(k+combined.size());
  combined.insert(combined.end(),points.begin(),points.end());
 }
 points.swap(combined);triangles.swap(indices);
 // Bake within actors, not across different times in the performance.
 if(lit){
  for(int j=0;j<4;j++){
   float angle=j*2.39996f;
   bake({5+10*cosf(angle),111,25+10*sinf(angle)},0,.25);
   bake({-295+72*cosf(angle),295,-400+72*sinf(angle)},1,.25);
   bake({495*cosf(angle),114+112.f*j,495*sinf(angle)},2,.25);
  }
  softenSkinShadows();
 }else for(auto &p:points){p.key=p.rim=p.ambient=.93;}
 U start=0;
 for(U i=0;i<pieces.size();i++){
  Axis a=bounds[i].a;
  for(U k=0;k<pieces[i].n;k++){
   auto &p=points[start++];
   p.p=inverse(a,p.p-a.p);
   p.n=un(inverse(a,p.n));
  }
 }
 number(from);number(until);scalar(times.size());scalar(pieces.size());
 bytes(times.data(),times.size()*4);
 save();
 // HXI6: track the iris centres in head space. Only six floats per
 // pose are needed, even for a dense lid and eyebrow mesh.
 const auto sitter=Face::sitter;
 scalar(sitter);
 for(auto t:times){
  run(t);
  assert(sitter==Face::sitter);
  if(sitter){
   bytes(Face::muscles,sizeof Face::muscles);
   bytes(Face::iris,sizeof Face::iris);
  }
  assert(bounds.size()==pieces.size()+1);
  for(U j=0;j<pieces.size();j++){
   auto &p=pieces[j];
   split(j);
   if(p.map.size()!=vert.size()){
    fprintf(stderr,"mesh mismatch at %.3f piece %u: %zu vs %zu\n",t,j,p.map.size(),vert.size());
    abort();
   }
   p.sample(bounds[j].a);
  }
 }
 for(auto &p:pieces){p.reduce();p.write();}
 fprintf(stderr,"total %.2f MB\n",ftell(stdout)*1.e-6);
}
vector<float> range(int a,int b,int step=1){
 vector<float> out;
 for(int k=a;k<=b;k+=step)out.push_back(k/24.f);
 return out;
}
int main(){
 scalar(0x36495848);scalar(540);scalar(9);scalar(0);
 for(int f=1116;f<1656;f++){
  T=f/24.f; stage();
  vec(lens.eye);vec(target);number(spanWidth);
 }
 generate(46.5,69,55,range(1116,1655,5),[]{
  interior();
  // Portrait cameras reveal the near fascia and the ridge above the lamp.
  joint(world);
  box(world.at({0,161,-129}),{600,10,24},pine);
  box(world.at({0,154,-6}),{600,14,21},pine);
  box(world.at({0,146,-6}),{600,2,23},oak);
  box(world.at({0,155,80}),{600,14,9},charred);
  box(world.at({0,147,80}),{600,2,11},pine);
  box(world.at({0,181,-141},0,.08),{600,8,443},charred);
 });
 generate(46.5,69,47.8,range(1116,1280,2),[]{stove();});
 vector<float> acting;
 for(int i=1116;i<=1614;i++){
  if(i>=1400&&i<1518)continue;
  if(i<1200&&i%3)continue;
  if(i>=1200&&i<1254&&i%2)continue;
  if(i>=1518&&i%2)continue;
  acting.push_back(i/24.f);
 }
 generate(46.5,69,53.22,acting,[]{guest(0);});
 generate(46.5,69,54.54,acting,[]{guest(1);});
 generate(46.5,69,50.69,acting,[]{boy();});
 generate(57.083,58.333,57.72,range(1370,1399),[]{arrival();});
 generate(58.333,63.25,58.85,range(1400,1517),[]{wine();});
 generate(58.333,59.54,58.77,range(1400,1429),[]{pourFromFlask(key({{58.333,.31},{58.63,.31},{59.123,.91},{59.365,.91},{59.58,0}}));});
 generate(63.25,67.25,64.18,range(1518,1614,2),[]{
  traveller();joint(world);servingTray();
  for(float k:{-1.f,0.f,1.f})cup(world.at({13*k,9,54+5*abs(k)}),.08);
 });
 return fflush(stdout)||ferror(stdout);
}
