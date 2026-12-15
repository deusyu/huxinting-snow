// The original narration clock is used throughout. The cut starts at 46.5 s.
// The moving point is the visitor's face, then the hand he offers. A saccade
// changes focus well before the motion of the skull catches up.
struct Performance {
 Axis body, head;
 Acting e;
 float offer, breath, turn, cuff;
 V lag;
};
float wordShape(float t){
 // 湖 中 焉 得 更 有 此 人. Lip opening in the original reading.
 // The narrow /zh/ and /c/ intervals precede the voiced peaks.
 return tween(t,{{55.07,0},{55.203,.213},{55.306,.346},{55.415,.089},
   {55.522,.416},{55.648,.181},{55.788,.767},{55.927,.113},
   {55.995,.46},{56.09,.105},{56.202,.61},{56.304,.264},{56.392,.456},
   {56.506,.113},{56.563,.061},{56.646,.202},{56.722,.128},
   {56.844,.559},{56.923,.378},{57.073,.026},{57.146,0}});
}
// Sample around the requested instant, including when scrubbing backwards.
// The mandible carries momentum over a consonant and trails the lip release.
float speakingJaw(){
 return .12f*wordShape(T+.065f)+.36f*wordShape(T)+
        .34f*wordShape(T-.047f)+.18f*wordShape(T-.099f);
}
Performance playGuest(int id){
 const bool senior=id==1;
 const float s=senior?-1:1;
 const float catchAir=senior?pulse(54.238,.174):pulse(52.728,.187);
 const float laugh=senior?pulse(54.664,.171)+.34f*pulse(54.953,.127):.55f*pulse(53.372,.2);
 // The raised cup arrests the younger man's breath. A short exhalation
 // releases the shoulders while the cheeks are still lifted.
 const float held=senior?hold(54.08,54.24,54.42,54.85):hold(52.32,52.55,52.98,53.52);
 const float breathe=(.76f*sinf((senior?1.72f:2.06f)*T+3.85f*id)+.24f*sinf(3.182f*T+id))
                    *(1-.81f*held)+.72f*catchAir-.53f*laugh;
 const float talk=senior?0:wordShape(T),jaw=senior?0:speakingJaw();
 const float nod=senior?hold(63.93,64.39,64.44,65.01):hold(65.25,65.73,65.87,66.48);
 const float depart=stepAt(66.31,67.58);
 const float offer=senior?hold(55.93,57.28,57.85,59.17):hold(56.37,57.28,58.18,59.43);
 const float seek=senior?stepAt(53.91,54.014):stepAt(52.31,52.414);
 const float turn=senior?stepAt(54.026,54.451):stepAt(52.424,52.881);
 const float chest=senior?stepAt(54.177,54.79):stepAt(52.62,53.26);
 const float check=senior?0:hold(53.484,53.608,54.38,54.521);
 const float halfturn=senior?0:hold(53.582,53.941,54.52,54.99);
 const float welcome=senior?hold(54.23,54.683,55.58,57.63):hold(52.901,53.437,54.65,55.24);
 const float settle=hold(62.9,63.5,66.54,67.9);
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
       -.048f*catchAir-.068f*laugh+.105f*bow+.012f*breathe+.021f*jaw
       +.057f*invite-.057f*pulse(56.235,.186)-.047f*pulse(56.861,.136)
       +(senior?.171f:.029f)*offer+.167f*pulse(57.38,.180)+.258f*nod+.061f*sit+.167f*depart;
 float roll=s*(.02f-.102f*welcome-.036f*catchAir+.135f*halfturn+.09f*invite
                -.074f*offer+.021f*breathe-.061f*settle+.051f*nod+.039f*pulse(57.985,.22));
 // The head turns around the upper cervical joint, not the origin of the eyes.
 V neck=body({0,68.26f+1.63f*id+.207f*breathe+.49f*catchAir-.48f*bow,1.67f});
 Axis head=world.at(neck,yaw,pitch,roll).at({0,6.29f,1.34f});
 Acting e;
 // AU5 lifts the upper lid before the brow. Give the two men different
 // rates of recognition. AU6 (cheek) starts before AU12 (lip corner),
 // outlasts the jaw and holds through the first word.
 if(senior){
  // Confirm the stranger, briefly press the lips, then break into a
  // broad laugh. The left corner changes direction two frames earlier.
  e.lidLift=.63f*hold(53.941,54.101,54.22,54.48);
  e.arch=-.046f-.49f*pulse(54.157,.19)+.21f*pulse(54.692,.192);
  e.brow=.719f*hold(53.987,54.209,54.292,54.588)+.086f*welcome
        +.193f*pulse(54.977,.198)+.22f*pulse(57.172,.31);
  float left=hold(54.275,54.582,54.72,55.281);
  float right=hold(54.359,54.661,54.806,55.408);
  float release=hold(54.804,55.358,55.585,56.676);
  e.smile=.057f+.099f*pulse(53.836,.163)-.047f*catchAir
         +.452f*left+.415f*right+.373f*release+.509f*offer;
  e.skew=-.038f-1.01f*(left-right)-.139f*pulse(54.627,.211)
        -.257f*pulse(54.969,.21)-.105f*offer;
  float gather=hold(54.207,54.644,54.816,55.528);
  e.cheek=.164f*e.smile+.786f*gather+.207f*release+.356f*offer;
  e.squint=.518f*pulse(54.74,.189)+.088f*gather+.102f*pulse(55.157,.231);
  e.blink=lids({48.86,53.438,55.647,57.39,63.03,64.41,66.52})
         +hold(54.624,54.716,54.751,54.892);
  e.open=.186f*pulse(54.176,.118)+.512f*hold(54.369,54.635,54.693,55.004)
        +.156f*pulse(54.973,.143)+.032f*release+.074f*offer;
  e.jaw=.161f*catchAir+.52f*hold(54.322,54.673,54.72,55.126)
        +.087f*pulse(55.004,.14)+.04f*release+.069f*offer;
  e.seal=.718f*pulse(54.316,.068)+.41f*pulse(55.259,.174);
  e.sneer=.191f*catchAir+.402f*gather+.174f*laugh+.133f*offer;
  e.round=.194f*pulse(54.166,.143);
 }else{
  // The eyes settle, then he catches a smile behind closed lips.
  // Let the other corner catch up as he lets the cup fall away.
  e.lidLift=.72f*hold(52.329,52.509,52.682,52.986)+.193f*pulse(55.226,.218);
  float right=hold(52.829,53.212,53.369,53.821);
  float left=hold(52.947,53.36,53.483,53.974);
  float aside=hold(53.463,53.927,54.285,55.137);
  float speech=key({{54.61,0},{55.128,.178},{55.482,.211},{55.81,.552},
                    {56.286,.356},{56.603,.433},{56.936,.658},
                    {57.357,.429},{57.781,.598},{59.35,0}});
  e.smile=.041f-.037f*catchAir+.453f*right+.389f*left+.397f*aside+speech;
  e.skew=.048f+.891f*(right-left)+.116f*pulse(53.342,.155)
        +.241f*pulse(53.626,.197)-.193f*pulse(55.74,.298)
        +.225f*pulse(56.727,.238)+.109f*offer;
  e.arch=.067f+.567f*pulse(52.642,.225)-.28f*pulse(53.386,.201)
        -.327f*pulse(55.754,.239)+.251f*pulse(56.221,.196);
  // A questioning accent on 焉, then a softer lift on 人.
  e.brow=.799f*hold(52.392,52.69,52.792,53.186)+.106f*welcome
        +.206f*pulse(53.63,.168)+.361f*pulse(55.211,.21)
        +.518f*pulse(55.738,.24)+.183f*pulse(56.182,.236)
        +.321f*pulse(56.811,.23)+.177f*hold(55.077,55.372,57.82,58.394)
        +.269f*pulse(57.615,.321);
  float gather=hold(52.729,53.324,53.5,54.144);
  e.cheek=.159f*e.smile+.714f*gather+.181f*aside
         +.196f*hold(54.428,54.824,55.233,55.674)
         +.373f*pulse(55.911,.317)+.421f*pulse(57.001,.311)+.259f*offer;
  e.squint=.429f*pulse(53.387,.187)+.155f*pulse(55.953,.178)+.221f*pulse(56.994,.198);
  e.blink=lids({48.291,51.84,54.237,57.196,63.1,65.717,67.05})
         +.21f*pulse(53.589,.085);
  // The tongue can stop a vowel while the jaw is still open. Avoid
  // closing the lips completely for unvoiced /zh/, /d/ and /c/.
  e.open=.194f*pulse(52.691,.137)+.358f*hold(53.002,53.316,53.401,53.714)
        +.086f*pulse(54.377,.245)+.135f*pulse(54.98,.104)
        +talk+.076f*offer+.091f*pulse(57.641,.182);
  e.jaw=.174f*catchAir+.318f*hold(52.996,53.35,53.437,53.805)
       +.078f*pulse(54.427,.236)+.113f*pulse(55.006,.14)
       +jaw+.082f*offer+.09f*pulse(57.671,.178);
  e.seal=.75f*pulse(52.916,.101)+.71f*pulse(53.901,.208)+.248f*pulse(55.411,.044)
        +.213f*pulse(55.916,.049)+.394f*pulse(56.542,.058)+.553f*pulse(57.117,.091);
  e.sneer=.233f*catchAir+.272f*gather+.18f*laugh+.106f*aside
         +.38f*talk+.177f*speech+.117f*offer;
  e.round=.154f*catchAir+.639f*hold(55.013,55.191,55.375,55.647)
         +.231f*pulse(55.51,.104)+.487f*pulse(56.404,.128);
 }
 // The farewell is quieter; an intake before the nod, then a soft close.
 float exhale=pulse(senior?64.17:65.55,.239);
 e.smile+=settle*(senior?.315f:.382f)+.115f*nod;
 e.skew+=(senior?-.144f:.185f)*exhale;
 e.brow+=.16f*settle-.085f*nod;
 e.cheek+=.258f*settle+.176f*nod;
 e.open+=.046f*settle+.094f*exhale;
 e.jaw+=.043f*settle+.086f*exhale;
 e.sneer+=.122f*settle;
 e.seal+=.441f*nod;
 // Each pair of pupils is driven in head space. During the shared glance,
 // they independently find the other guest, not their mirror in the lens.
 V visitor={-5+12*stepAt(54.64,55.913),112-5*stepAt(55.85,57.14),155-13*stepAt(54.4,56.91)};
 V other={69*s,76,7},bowl={-50,57,18};
 // Blend sight lines at equal depth. Interpolating world positions
 // between the nearby bowl and the distant face snaps the gaze in one frame.
 V eye=head({0,0,8});
 auto direction=[&](V p){return un(p-eye);};
 V aim=mix(direction(senior?other:bowl),direction(visitor),seek);
 aim=mix(aim,direction(other),check);
 aim=mix(aim,direction(senior?V{67,9,57}:V{-27,46,63}),senior?stepAt(55.89,56.06):hold(57.123,57.207,57.418,57.511));
 aim=mix(aim,direction({-4,86,111}),sit);
 aim=mix(aim,direction({-2,119,123}),stepAt(66.26,67.11));
 V eyeRay=un(aim);
 e.gaze=clamp(dot(eyeRay,head.r)*1.114f,-.515f,.515f);
 e.up=clamp(dot(eyeRay,head.u)*.87f,-.218f,.208f);
 // A short second fixation, first at the hat and then at the face.
 float scan=senior?hold(54.112,54.195,54.369,54.479):hold(52.517,52.611,52.783,52.897);
 e.gaze+=s*(.033f*scan-.021f*pulse(senior?54.452:52.876,.075));
 e.up+=.043f*scan-.034f*nod;
 if(!senior){
  e.gaze-=.037f*hold(55.624,55.719,55.974,56.101);
  e.up-=.033f*hold(56.318,56.414,56.672,56.779);
 }
 // The free locks trail the head by a few frames. The sign of the
 // first swing is the reverse of the head turn. Damp it on the return.
 float t=senior?54.259f:52.686f;
 float drag=s*(1.02f*pulse(t,.119f)-.512f*pulse(t+.21f,.117f)+.162f*pulse(t+.38f,.13f));
 if(!senior)drag+=-.623f*pulse(53.76,.136)+.25f*pulse(53.96,.146)+.294f*pulse(56.876,.164);
 V lag=head.dir({drag,-.109f*bow,.42f*catchAir-.28f*bow+.26f*laugh+.11f*talk});
 return {body,head,e,offer,breathe,turn,invite,lag};
}
