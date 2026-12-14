// The original narration clock is used throughout. The cut starts at 46.5 s.
// The moving point is the visitor's face, then the hand he offers. A saccade
// changes focus well before the motion of the skull catches up.
struct Performance {
 Axis body, head;
 Acting e;
 float offer, breath, turn, cuff;
 V lag;
};
float wordShape(){
 // 湖 中 焉 得 更 有 此 人. Rounded vowels and the jaw have different leads.
 return key({{55.08,.04},{55.20,.25},{55.29,.44},{55.387,.095},{55.50,.48},
   {55.61,.21},{55.79,.80},{55.905,.055},{56.006,.49},{56.09,.07},
   {56.18,.63},{56.29,.29},{56.375,.46},{56.48,.11},{56.56,.045},
   {56.634,.23},{56.709,.10},{56.83,.55},{56.923,.34},{57.06,.03},{57.21,0}});
}
Performance playGuest(int id){
 const bool senior=id==1;
 const float s=senior?-1:1;
 const float breathe=.78f*sinf(2.06f*T+3.85f*id)+.22f*sinf(3.182f*T+id);
 const float talk=senior?0:wordShape();
 const float nod=senior?hold(63.93,64.39,64.44,65.01):hold(65.25,65.73,65.87,66.48);
 const float depart=stepAt(66.31,67.58);
 const float offer=senior?hold(55.93,57.28,57.85,59.17):hold(56.37,57.28,58.18,59.43);
 const float seek=senior?stepAt(53.91,54.014):stepAt(52.31,52.414);
 const float turn=senior?stepAt(54.009,54.414):stepAt(52.438,52.846);
 const float chest=senior?stepAt(54.177,54.79):stepAt(52.62,53.26);
 const float check=senior?0:hold(53.51,53.623,54.40,54.54);
 const float halfturn=senior?0:hold(53.582,53.941,54.52,54.99);
 const float catchAir=senior?pulse(54.23,.145):pulse(52.756,.196);
 const float welcome=senior?hold(54.23,54.683,55.58,57.63):hold(52.901,53.437,54.65,55.24);
 const float grin=senior?(1.04f*welcome+.12f*pulse(53.81,.19)+.72f*offer):
      (.93f*welcome+.763f*hold(54.738,55.108,56.39,57.05)+1.f*hold(56.343,56.91,57.78,58.54));
 const float cheek=senior?hold(54.295,54.632,55.83,57.86):hold(53.033,53.511,54.86,55.4);
 const float settle=hold(62.9,63.5,66.54,67.9);
 const float laugh=senior?pulse(54.648,.146)+.42f*pulse(54.918,.102):.54f*pulse(53.393,.183);
 const float invite=senior?0:hold(55.416,55.894,56.15,56.73);
 const float bow=senior?pulse(54.967,.164):pulse(53.61,.102);
 const float sit=stepAt(61.8,63.17);
 // Keep the hips on the felt. Chest turns last. The second listener moves
 // toward the fire first, rocks away on a silent laugh, then leans to make room.
 float rock=senior?.042f*pulse(54.291,.242)-.042f*pulse(54.673,.149)+.045f*bow:
      -.031f*pulse(52.935,.258)+.042f*pulse(53.438,.344)+.048f*invite;
 float shoulder=s*(1.11f-.482f*chest+.074f*halfturn-.24f*offer+.062f*nod-.039f*invite+.035f*settle);
 float lean=.064f+.011f*breathe+rock+.091f*offer-.042f*hold(57.43,57.96,58.28,58.83)+.145f*nod-.045f*depart;
 float side=s*(.014f-.046f*chest+.034f*halfturn+.061f*offer-.017f*invite);
 Axis body=world.at({-73.f*s,1.23f,-4.f},shoulder,lean,side);
 float yaw=s*((senior?1.135f:1.246f)-(senior?.754f:.979f)*turn+.627f*halfturn
              -.031f*catchAir+.058f*welcome
              -.046f*pulse(senior?54.418f:52.829f,.104f)+.022f*pulse(senior?54.571f:52.973f,.129f)+.128f*offer+.24f*sit
              +.105f*nod+.015f*breathe+.091f*invite+.11f*depart);
 float pitch=(senior?.053f:.215f)-(senior?.178f:.354f)*turn+.146f*halfturn
       -.065f*catchAir-.078f*laugh+.136f*bow+.014f*breathe+.033f*talk
       +.057f*invite-.057f*pulse(56.235,.186)-.047f*pulse(56.861,.136)
       +(senior?.171f:.029f)*offer+.167f*pulse(57.38,.180)+.258f*nod+.061f*sit+.167f*depart;
 float roll=s*(.02f-.102f*welcome-.036f*catchAir+.135f*halfturn+.09f*invite
                -.074f*offer+.021f*breathe-.061f*settle+.051f*nod+.039f*pulse(57.985,.22));
 // The head turns around the upper cervical joint, not the origin of the eyes.
 V neck=body({0,68.26f+1.63f*id+.207f*breathe+.49f*catchAir-.48f*bow,1.67f});
 Axis head=world.at(neck,yaw,pitch,roll).at({0,6.29f,1.34f});
 Acting e;
 e.smile=sat(grin+.14f*laugh+.17f*invite+settle*(senior?.52f:.62f)+.085f*nod+.044f);
 e.skew=senior?-.33f-.54f*pulse(54.42,.24):.18f+.68f*pulse(53.135,.238)+.49f*pulse(56.32,.31);
 e.arch=senior?-.19f-.68f*pulse(54.119,.25):.15f+.75f*pulse(52.71,.264)-.31f*invite;
 e.brow=senior?.81f*pulse(54.15,.212)+.21f*welcome+.209f*bow:
       .99f*pulse(52.738,.247)+.21f*welcome+.50f*pulse(55.266,.186)
       +.74f*pulse(55.783,.154)+.49f*pulse(56.29,.164)+.27f*pulse(56.841,.124);
 e.brow+=.16f*settle-.085f*nod;
 if(!senior)e.brow+=.22f*hold(55.07,55.39,57.91,58.33)+.28f*pulse(57.59,.29);
 e.cheek=min(1.18f,.88f*cheek+.26f*laugh+.4f*offer+.39f*settle+.43f*invite+.27f*e.smile);
 e.squint=senior?.76f*pulse(54.681,.119)+.46f*bow:.48f*pulse(53.46,.163)+.27f*invite+.45f*pulse(56.91,.163);
 e.open=senior?.196f*catchAir+.115f*welcome+.58f*laugh+.084f*bow+.22f*offer:
       .189f*catchAir+.11f*welcome+.59f*laugh+talk+.08f*pulse(56.91,.15)+.277f*offer+.118f*pulse(57.641,.143);
 e.open+=.15f*settle+.078f*nod;
 e.round=senior?.26f*catchAir:.18f*catchAir+.83f*hold(55.086,55.233,55.466,55.68)+.59f*pulse(56.417,.109);
 e.blink=senior?lids({48.86,53.438,55.647,57.39,63.03,64.41,66.52}):
                lids({48.291,51.84,54.237,56.066,57.196,63.1,65.717,67.05});
 // Each pair of pupils is driven in head space. During the shared glance,
 // they independently find the other guest, not their mirror in the lens.
 V visitor={-5+12*stepAt(54.64,55.913),112-5*stepAt(55.85,57.14),155-13*stepAt(54.4,56.91)};
 V other={69*s,76,7},bowl={-50,57,18};
 V aim=mix(senior?other:bowl,visitor,seek);
 aim=mix(aim,other,check);
 aim=mix(aim,senior?V{67,9,57}:V{-27,46,63},senior?stepAt(55.89,56.06):hold(57.123,57.207,57.418,57.511));
 aim=mix(aim,V{-4,86,111},sit);
 aim=mix(aim,V{-2,119,123},stepAt(66.26,67.11));
 V eyeRay=un(aim-head({0,0,8}));
 e.gaze=clamp(dot(eyeRay,head.r)*1.114f,-.515f,.515f);
 e.up=clamp(dot(eyeRay,head.u)*.87f,-.218f,.208f);
 // A short second fixation, first at the hat and then at the face.
 e.gaze+=s*(.038f*pulse(senior?54.14:52.655,.065)-.043f*hold(55.65,55.715,55.92,56.12));
 e.up+=.035f*pulse(senior?54.074:52.473,.106)-.034f*nod;
 // The outer hairs follow the jaw with a little delay. The sign of the
 // first swing is the reverse of the head turn. Damp it on the return.
 float t=senior?54.259f:52.686f;
 float drag=s*(1.02f*pulse(t,.119f)-.512f*pulse(t+.21f,.117f)+.162f*pulse(t+.38f,.13f));
 if(!senior)drag+=-.623f*pulse(53.76,.136)+.25f*pulse(53.96,.146)+.294f*pulse(56.876,.164);
 V lag=head.dir({drag,-.109f*bow,.42f*catchAir-.28f*bow+.26f*laugh+.11f*talk});
 return {body,head,e,offer,breathe,turn,invite,lag};
}
