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
 // The gaze arrives first. The brows linger as one corner starts to
 // turn, then the cheek catches up with the smile as the jaw releases.
 if(senior){
  // He catches the younger man's glance, finds the newcomer and laughs
  // on an exhale. The smaller second breath lands as the palm turns up.
  e.smile=key({{53.64,.08},{53.91,.165},{54.17,.039},{54.33,.22},
               {54.655,.962},{54.808,.84},{54.957,.921},{55.372,.58},
               {56.12,.42},{57.23,.722},{58.72,.34},{59.33,.08}});
  e.skew=-.08f-.63f*pulse(54.415,.187)-.23f*pulse(54.94,.16);
  e.arch=-.06f-.61f*pulse(54.096,.21)+.24f*pulse(54.703,.174);
  e.brow=.81f*hold(53.935,54.189,54.287,54.624)+.14f*welcome
        +.23f*pulse(54.941,.13)+.22f*pulse(57.172,.31);
  e.cheek=.15f*e.smile+.68f*hold(54.395,54.711,54.748,55.192)
         +.19f*pulse(54.965,.094)+.26f*hold(55.07,55.37,55.66,56.62)+.35f*offer;
  e.squint=.99f*pulse(54.739,.118)+.21f*pulse(54.973,.091);
  e.open=.312f*pulse(54.246,.171)+.097f*welcome+.597f*pulse(54.66,.165)
        +.336f*pulse(54.907,.092)+.095f*offer;
  e.round=.253f*pulse(54.221,.189);
  // Only the second guest briefly squeezes his eyes shut. Open them
  // before the second breath so we see him return the invitation.
  e.blink=lids({48.86,53.438,55.647,57.39,63.03,64.41,66.52})
         +hold(54.596,54.734,54.761,54.909);
 }else{
  // Pause with the cup raised. His lips part on the intake of breath,
  // close briefly in recognition, then open into the shared smile.
  e.smile=key({{52.35,.06},{52.698,.021},{52.958,.209},{53.114,.473},{53.34,.961},
               {53.474,.921},{53.785,.56},{54.316,.691},{54.875,.43},
               {55.223,.225},{55.536,.452},{55.852,.74},{56.324,.328},
               {56.58,.597},{56.953,.893},{57.31,.621},{57.734,.827},
               {58.685,.382},{59.4,.06}});
  e.skew=.081f+.611f*pulse(53.068,.214)+.208f*pulse(53.64,.182)
        -.29f*pulse(55.71,.286)+.38f*pulse(56.601,.252);
  e.arch=.08f+.68f*pulse(52.617,.242)-.22f*pulse(53.39,.193)
        -.44f*pulse(55.754,.239)+.39f*pulse(56.221,.183);
  e.brow=.916f*hold(52.371,52.695,52.819,53.219)+.231f*welcome
        +.273f*pulse(53.661,.108)+.471f*pulse(55.229,.216)
        +.683f*pulse(55.738,.177)+.445f*pulse(56.177,.157)+.363f*pulse(56.799,.181)
        +.203f*hold(55.077,55.372,57.82,58.394)+.301f*pulse(57.615,.321);
  e.cheek=.197f*e.smile+.669f*hold(53.054,53.418,53.482,53.807)
         +.238f*hold(53.591,53.801,54.664,55.228)+.366f*pulse(55.895,.245)
         +.501f*pulse(56.983,.274)+.315f*offer;
  e.squint=.506f*pulse(53.433,.12)+.18f*pulse(55.94,.131)+.285f*pulse(56.964,.146);
  e.open=.287f*pulse(52.753,.166)+.07f*welcome+.393f*pulse(53.37,.189)
        +.137f*pulse(54.391,.192)+.193f*pulse(54.969,.106)+talk
        +.127f*offer+.131f*pulse(57.641,.143);
  // Round ahead of 湖 and 中, release fully on 焉. Keep eye contact
  // through the question. His next blink coincides with the offered hand.
  e.round=.208f*catchAir+.768f*hold(55.014,55.196,55.288,55.469)
         +.596f*pulse(55.498,.109)+.541f*pulse(56.392,.126);
  e.blink=lids({48.291,51.84,54.237,57.196,63.1,65.717,67.05});
 }
 // Let the smile return more quietly when they introduce themselves.
 e.smile+=settle*(senior?.35f:.40f)+.15f*nod;
 e.brow+=.16f*settle-.085f*nod;
 e.cheek+=.301f*settle+.16f*nod;
 e.open+=.096f*settle+.073f*nod;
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
