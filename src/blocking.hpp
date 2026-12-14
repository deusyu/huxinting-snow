#include "acting.hpp"
#include "cups.hpp"
void stage(){
 auto set=[](V eye,V aim,float span,float depth=34){look(eye,aim,span,depth,aim);};
 // Establish the same direction of arrival at every cut. Keep the newcomer
 // on the near side of the stove and the seated travellers looking inwards.
 if(T<48.24){
  float p=stepAt(45.93,48.86);
  V aimed=mix(V{-6,30.7,2},V{.7,27,1},p);
  look({-45+36*p,37+17*p,108+32*p},aimed,47+p*33,83,{-13+14*p,34-3*p,8});
 }else if(T<50){
  float p=stepAt(47.4,50.68);
  set({-37+21*p,68+7*p,287},{-2,47,-11},263-17*p,40);
 }else if(T<52.25){
  float p=stepAt(49.31,53.06);
  V eye={-1-18*p,69+9*p,112};
  look(eye,{-1.,45,-21},87-8*p,51,mix(V{2,37,-1},V{0,53,-14},stepAt(50.02,51.27)));
 }else if(T<53.79){
  float p=stepAt(51.98,54.14);
  // Start with the bowl in the lower third. Close in as his eyes leave it.
  V eye={-49+5*p,78+3*p,139-6*p};
  look(eye,{-55-6*p,71+3.15f*p,7},78-13*p,38,{-68,74,8});
 }else if(T<55.08){
  float p=stepAt(53.43,55.32);
  look({45+6*p,83-2*p,137},{58.3f+2*p,77.48f+.52f*p,7},73-5*p,39,{69,78,10});
 }else if(T<57.083){
  float p=stepAt(54.85,57.51);
  look({-49-13*p,87-4*p,149},{-61.8f+2*p,75-6.35f*p,11+9*p},62+28*p,39,{-67,76,12+6*p});
 }else if(T<58.333){
  float approach=stepAt(57.1,58.39);
  float seeHand=stepAt(57.355,57.917);
  look({-7-20*approach,83+6*approach,200-33*approach},
       {-35-4*approach,54+1.55f*approach,28+8*approach},145-17*approach,26,
       mix(V{-61,76,13},V{-24,50,54},seeHand));
  arrival();
 }else if(T<63.25){
  float z=.30f*key({{58.24,0},{59.11,0},{59.48,13},{59.84,0},{60.08,0},{60.69,15},{61.24,0},{61.45,0},{62.12,15},{62.67,0}});
  if(T<60.0)look({-18+9*(T-58.5f),34,140},{-4,19+z*.79f,60+z*.48f},45,76,{0,15+z,62+z*.72f});
  else if(T<61.33)set({-49,70,125},{-1,15+z,61+z*.65f},43,58);
  else set({10,26,146},{-3,15+z,61+z*.61f},39+11*stepAt(62.56,63.42),62);
 }else if(T<67.25){
  float p=stepAt(62.92,67.61);
  if(T<65.08){
   look({25+21*p,91,222},{49,65,1},144+5*p,56,{68,78,9});
  }else{
   look({-29-22*p,94,247},{-56,58,0},141+32*p,61,{-67,76,12});
  }
  traveller();
 }else{
  float p=stepAt(67,69.33);
  set({16-15*p,99,10},{45-9*p,108-9*p,-111},73+34*p,58);
 }
 lens.steam=F{0,0,0,0};
 interior();
 if(T<58.333 || T>=63.25){guest(0);guest(1);boy();}
 stove();
 if(T>=58.333&&T<63.25)wine();
 if(T>=63.25&&T<67.25){
  servingTray();
  for(float k:{-1.f,0.f,1.f})cup(world.at({13*k,9,54+5*abs(k)}),.08);
 }
}
