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
 // Keep the centres of the eight vowels on the original reading. Short
 // consonants release the jaw only part way, particularly between 更 and 有.
 return key({{55.08,0},{55.20,.245},{55.29,.386},{55.387,.093},{55.50,.459},
   {55.61,.257},{55.79,.785},{55.905,.089},{56.006,.46},{56.09,.146},
   {56.18,.613},{56.29,.325},{56.375,.451},{56.48,.12},{56.56,.049},
   {56.634,.214},{56.709,.133},{56.83,.58},{56.923,.378},{57.06,.052},{57.21,0}});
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
 // The quicker side of the smile starts the movement. Its partner
 // catches up over two or three frames. As the face relaxes, cheek
 // compression outlasts the pull on the lips and the open jaw.
 if(senior){
  // First a glance at the man beside him, then a breath of surprise.
  // The left corner rises first, just as the chest rocks back.
  float lead=hold(54.193,54.565,54.691,55.315);
  float follow=hold(54.307,54.663,54.769,55.452);
  float release=hold(54.695,55.317,55.558,56.434);
  e.smile=.066f+.089f*pulse(53.878,.155)-.042f*pulse(54.164,.123)
       +.435f*lead+.45f*follow+.427f*release+.565f*offer;
  e.skew=-.045f-1.14f*(lead-follow)-.16f*pulse(54.6,.209)
        -.32f*pulse(54.968,.197)-.12f*offer;
  e.arch=-.06f-.6f*pulse(54.096,.21)+.26f*pulse(54.703,.174);
  e.brow=.797f*hold(53.935,54.189,54.287,54.67)+.109f*welcome
        +.238f*pulse(54.972,.19)+.22f*pulse(57.172,.31);
  float gather=hold(54.298,54.705,54.782,55.334);
  e.cheek=.2f*e.smile+.694f*gather+.143f*release+.314f*offer;
  e.squint=.896f*pulse(54.733,.158)+.085f*gather;
  // One sustained laugh. On the return the jaw closes while the
  // cheeks stay high. The second breath barely parts the lips.
  e.open=.227f*pulse(54.206,.163)+.568f*hold(54.366,54.64,54.687,55.006)
        +.195f*pulse(54.967,.161)+.038f*release+.089f*offer;
  e.round=.207f*pulse(54.217,.173);
  e.blink=lids({48.86,53.438,55.647,57.39,63.03,64.41,66.52})
         +hold(54.596,54.734,54.761,54.909);
 }else{
  // He draws in a little air, tries to contain his smile and turns
  // his eyes to his companion while the corners are still releasing.
  float lead=hold(52.772,53.255,53.381,53.793);
  float follow=hold(52.915,53.394,53.511,53.921);
  float aside=hold(53.41,53.913,54.303,55.144);
  float speech=key({{54.61,0},{55.128,.232},{55.482,.279},{55.81,.611},
                    {56.286,.384},{56.603,.497},{56.936,.725},
                    {57.357,.508},{57.781,.669},{59.35,0}});
  e.smile=.048f-.03f*catchAir+.46f*lead+.405f*follow+.494f*aside+speech;
  e.skew=.056f+1.346f*(lead-follow)+.119f*pulse(53.338,.119)
        +.341f*pulse(53.61,.179)-.218f*pulse(55.74,.298)
        +.272f*pulse(56.727,.238)+.117f*offer;
  e.arch=.08f+.68f*pulse(52.617,.242)-.22f*pulse(53.39,.193)
        -.37f*pulse(55.754,.239)+.31f*pulse(56.221,.196);
  // The brow follows the thought through the line, not every vowel.
  e.brow=.895f*hold(52.371,52.695,52.819,53.243)+.188f*welcome
        +.236f*pulse(53.65,.158)+.419f*pulse(55.231,.237)
        +.591f*pulse(55.749,.237)+.317f*pulse(56.182,.211)
        +.334f*pulse(56.799,.23)+.193f*hold(55.077,55.372,57.82,58.394)
        +.269f*pulse(57.615,.321);
  float gather=hold(52.988,53.445,53.514,53.872);
  e.cheek=.207f*e.smile+.632f*gather+.191f*aside
         +.333f*pulse(55.911,.317)+.419f*pulse(57.001,.311)+.311f*offer;
  e.squint=.548f*pulse(53.455,.135)+.139f*pulse(55.953,.178)+.238f*pulse(56.994,.198);
  // The jaw carries through consonants. Retain the original eight
  // articulation beats and their contribution to the tilt of the head.
  float carry=key({{55.066,0},{55.285,.232},{55.515,.31},{55.802,.52},
                   {56.032,.239},{56.22,.413},{56.497,.166},{56.628,.115},
                   {56.851,.393},{57.146,0}});
  e.open=.241f*pulse(52.738,.161)+.403f*hold(53.047,53.337,53.415,53.728)
        +.104f*pulse(54.377,.281)+.142f*pulse(54.982,.125)
        +.668f*talk+.332f*carry+.115f*offer+.091f*pulse(57.641,.182);
  // Rounding anticipates 湖, stays through 中, and relaxes into 焉.
  e.round=.172f*catchAir+.677f*hold(55.012,55.213,55.349,55.666)
         +.269f*pulse(55.534,.104)+.445f*pulse(56.406,.117);
  e.blink=lids({48.291,51.84,54.237,57.196,63.1,65.717,67.05});
 }
 // The farewell is quieter; an intake before the nod, then a soft close.
 float exhale=pulse(senior?64.17:65.55,.239);
 e.smile+=settle*(senior?.315f:.382f)+.115f*nod;
 e.skew+=(senior?-.144f:.185f)*exhale;
 e.brow+=.16f*settle-.085f*nod;
 e.cheek+=.258f*settle+.176f*nod;
 e.open+=.046f*settle+.094f*exhale;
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
 // The free locks trail the head by a few frames. The sign of the
 // first swing is the reverse of the head turn. Damp it on the return.
 float t=senior?54.259f:52.686f;
 float drag=s*(1.02f*pulse(t,.119f)-.512f*pulse(t+.21f,.117f)+.162f*pulse(t+.38f,.13f));
 if(!senior)drag+=-.623f*pulse(53.76,.136)+.25f*pulse(53.96,.146)+.294f*pulse(56.876,.164);
 V lag=head.dir({drag,-.109f*bow,.42f*catchAir-.28f*bow+.26f*laugh+.11f*talk});
 return {body,head,e,offer,breathe,turn,invite,lag};
}
