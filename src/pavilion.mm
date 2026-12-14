// Three people at the pavilion. Dimensions in centimetres; Y up and +Z toward the landing.
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <MetalPerformanceShaders/MetalPerformanceShaders.h>
#include <simd/simd.h>
#include <vector>
#include <cmath>
#include <chrono>
#include <thread>
#include <algorithm>
#include <cstdio>
#include <png.h>
using namespace std;
struct alignas(16) V{
 float x,y,z;
 constexpr V(float x=0,float y=0,float z=0):x(x),y(y),z(z){}
 float& operator[](int k){return (&x)[k];}
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-()const{return {-x,-y,-z};}
 V operator-(V b)const{return *this+(-b);}
 V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
 V operator*(float t)const{return {x*t,y*t,z*t};}
 V operator/(float t)const{return *this*(1/t);}
 V& operator+=(V v){return *this=*this+v;}
 V& operator-=(V v){return *this=*this-v;}
};
V operator*(float t,V v){return v*t;}
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
using F=simd_float4;
using U=unsigned;
constexpr V X={1,0,0},Y={0,1,0},Z={0,0,1},O={0,0,0};
constexpr float PI=3.14159265f,TAU=PI*2;
float sq(float x){return x*x;}
float sat(float v){return clamp(v,0.f,1.f);}
float sm(float a,float b,float t){float f=sat((t-a)/(b-a));return f*f*(3-2*f);}
float gauss(float x){return expf(-x*x);}
float g(float x,float y){return expf(-x*x-y*y);}
template<class T>T mix(T a,T b,float t){return a+(b-a)*t;}
float len(V v){return sqrtf(dot(v,v));}
V un(V a){return a/sqrtf(max(.00000001f,dot(a,a)));}
V cross(V a,V b){return V{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}

V rgb(int c){return V{float(c>>16&255),float(c>>8&255),float(c&255)}/255.f;}
V rx(V p,float a){return V{p.x,p.y*cosf(a)-p.z*sinf(a),p.y*sinf(a)+p.z*cosf(a)};}
V ry(V p,float a){return V{p.x*cosf(a)+p.z*sinf(a),p.y,-p.x*sinf(a)+p.z*cosf(a)};}
V rz(V p,float a){return V{p.x*cosf(a)-p.y*sinf(a),p.x*sinf(a)+p.y*cosf(a),p.z};}
struct Axis{
 V p=O,r=X,u=Y,f=Z;
 V dir(V v)const{return v.x*r+v.y*u+v.z*f;}
 V operator()(V v)const{return p+dir(v);}
 Axis at(V v,float yaw=0,float pitch=0,float roll=0)const{
  auto vec=[&](V unit){return dir(ry(rx(rz(unit,roll),pitch),yaw));};
  return {(*this)(v),vec(X),vec(Y),vec(Z)};
 }
 Axis scaled(float s)const{return {p,r*s,u*s,f*s};}
};
Axis world;
struct Key{float t,v;};
float tween(float t,initializer_list<Key> list){
 auto a=list.begin();if(t<=a->t)return a->v;
 while(a+1!=list.end()){
  if(t<=(a+1)->t)return mix(a->v,(a+1)->v,sm(a->t,(a+1)->t,t));
  a++;
 }
 return a->v;
}
U seed=33;
float rnd(){U t=seed+=0x6D2B79F5;t=(t^(t>>15))*(1|t);t^=t+(t^(t>>7))*(61|t);return (t^(t>>14))*(1./4294967296.);}
struct Vertex{V p,n,color;F local;};
struct Material{
 V c;float m;
 Material(int h,float m=0):c(rgb(h)),m(m){}
 Material(V c,float m=0):c(c),m(m){}
 Material dim(float a)const{return {c*a,m};}
};
enum{MATTE,SKIN,WOOD,SILK,HAIR,GOLD,BRONZE,GLAZE,EYE,LAMP,COAL,SNOW,FELT,GLOW,ICE};
vector<Vertex> vert;
vector<U> ix;
template<class Func>void patch(int nu,int nv,Material m,Func f,bool loop=false){
 U base=vert.size();
 for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++){
  V p=f(float(i)/nu,float(j)/nv);
  vert.push_back({p,O,m.c,F{p.x,p.y,p.z,m.m}});
 }
 for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++){
  U k=base+j*(nu+1)+i;
  V du=vert[k+(i<nu?1:loop?1-nu:0)].p-vert[k+(i>0?-1:loop?nu-1:0)].p;
  V dv=vert[k+(j<nv?nu+1:0)].p-vert[k-(j>0?nu+1:0)].p;
  vert[k].n=un(cross(du,dv));
  if(i<nu&&j<nv){U b=k+nu+1;ix.insert(ix.end(),{k,k+1,b,b,k+1,b+1});}
 }
}
void ball(Axis a,V scale,Material m,int n=20){
 patch(n,n/2,m,[&](float u,float v){float b=(v-.5f)*3.1405f;return a(scale*V{cosf(b)*sinf(TAU*u),sinf(b),cosf(b)*cosf(TAU*u)});},true);
}
void orb(V p,V s,Material m,int n=20){ball(world.at(p),s,m,n);}
template<class P,class R>void sweep(P path,R rad,Material m,int steps=12,int sides=7,V ref=Z){
 vector<Axis> bases;
 for(int i=0;i<=steps;i++){
  float s=float(i)/steps;
  V p=path(s),z=un(path(min(1.f,s+.001f))-path(max(0.f,s-.001f)));
  if(abs(dot(ref,z))>.993)ref=abs(z.y)<.9?Y:X;
  V x=un(cross(ref,z));ref=cross(z,x);
  bases.push_back({p,x,ref,z});
 }
 patch(sides,steps,m,[&](float u,float v){auto a=bases[int(roundf(steps*v))];return a.p+rad(v)*(a.r*cosf(TAU*u)+a.u*sinf(TAU*u));},true);
}
void bar(V a,V b,float r,Material m,int n=10){sweep([&](float s){return mix(a,b,s);},[&](float){return r;},m,1,n);}
V bez(V a,V b,V c,V d,float t){float u=1-t;return (a*u+3*t*b)*u*u+(3*u*c+d*t)*t*t;}
void arc(V a,V b,V c,V d,float r,Material m,float tip=.3,int n=14,int sides=6){
 sweep([&](float s){return bez(a,b,c,d,s);},[&](float s){return r*(1+(tip-1)*s*s);},m,n,sides);
}
void loop(Axis a,float w,float h,float r,Material m,int n=44){
 sweep([&](float s){return a({w*sinf(s*TAU),0,h*cosf(s*TAU)});},[&](float){return r;},m,n,7,Y);
}
void box(Axis a,V w,Material m){
 for(int k=0;k<3;k++)for(int j:{-1,1})
 patch(1,1,m,[&](float u,float v){V p=O;p[k]=j*.5f;p[(k+1)%3]=u-.5f;p[(k+2)%3]=v-.5f;return a(p*w);});
}
struct Knot {float y,w,h,z=0;};
Knot profile(float v,initializer_list<Knot> p){
 int n=p.size();float q=v*(n-1);int i=min(n-2,int(q));float t=q-i;
 auto k=p.begin();auto a=k[max(i-1,0)],b=k[i],c=k[i+1],d=k[min(n-1,i+2)];
 auto f=[&](float Knot::*field){float l=a.*field,h=b.*field,r=c.*field,o=d.*field;return h+t*.5f*((r-l)+t*((2*l-5*h+4*r-o)+t*(3*(h-r)+o-l)));};
 return {f(&Knot::y),f(&Knot::w),f(&Knot::h),f(&Knot::z)};
}
void lathe(Axis a,initializer_list<Knot> p,Material m,int n=32,int steps=3,float folds=0){
 patch(n,(p.size()-1)*steps,m,[&](float u,float v){
  Knot k=profile(v,p);float q=TAU*u;float r=folds*(.6f*sinf(q*9+v*3)+.3f*sinf(18*q-v*5)+.15f*sinf(32*q+v*6));
  return a({(k.w+r)*sinf(q),k.y,(k.h+r)*cosf(q)+k.z});
 },true);
}
struct Lens{V eye,r,u,f;F param,steam,sun;};
Lens lens;float T;
void look(V eye,V aim,float span,float depth,V sharp){
 V f=un(aim-eye),r=un(cross(f,Y)),u=cross(r,f);
 lens={eye,r,u,f,{T,len(aim-eye)/span,dot(sharp-eye,f),depth},{0,0,0,0},{0,0,0,0}};
}
#include "heads.hpp"
#include "props.hpp"
#include "blocking.hpp"
#include "metal.hpp"
