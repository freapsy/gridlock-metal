// The infantry war in pictures and numbers. Included by fps.cpp inside the shots dispatcher.
//   quarry      stills and a burst from a fixed place     quarrytime  the same place, times only
//   quarrywalk  stills and the walk of the benchmark      quarryclip  the walk into the FIFO DIR/frames.rgba
//   quarrymen   both armies from 3 and 12 metres
//   quarryfight a new round played with keys and view, nobody spared: the first enemy, the exchange, the magazine
//   quarryfightclip  the same into the FIFO
//   quarrymill       through both gates under fire, hold the objective
//   quarrypatrol     watch both squads without playing the hero
//   quarryrounds     a measuring aid: the same over twelve rounds, added up to compare rules of the squads
//   quarryclimb      leave the mill, climb the yard stair and engage from above
//   quarrydrop       a soldier shot from close by, standing and kneeling: his weapon falls from the hands that held it
//   quarryeast       both open cuts and the sight line blocked by the spoil tip
// Keep readbacks separate from timing, always exercise full-resolution Metal.
//   quarryrange   flight times, zeroing and two layers of cover
//   quarrysniper  three aimed shots on a controlled crossing, with real input and hit detection
//   quarrysniperclip  the same in motion, via FIFO
//   quarrysprint  hold W + Shift beyond the normal stamina limit
// Exercise the common controls in the actual locations, including a world
// change mid-flight. No war session or artificial loadout in the two plots.
if (only=="sharedcity" || only=="sharedblock" || only=="sharedsunny") {
  quick=true;
  const bool city=only=="sharedcity";
  if (city) {
    calm(); hero.equipStarterKit();
    player.toFoot({4,.14f,-5.5f},0); mcam.yaw=0;
  } else block.start(only=="sharedsunny");
  fps.on=true; mcam.pitch=0; step(60);
  if (gWar || gBlock==city || gSmallBlock!=(only=="sharedsunny")) return 3;
  hero.stamina=0; player.windedT=1;
  hold_(K_UP,true); hold_(K_MANUAL,true); step(12);
  fprintf(stderr,"%s sprint=%d stamina=%.2f\n",only.c_str(),int(player.sprinting),hero.stamina);
  if (!player.sprinting || hero.stamina!=1 || player.windedT>0) return 3;
  hold_(K_UP,false); hold_(K_MANUAL,false);
  press(K_6); step(60); hold_(K_AIM,true); step(45);
  for (int i=0;i<3;i++) {
    if (!fps.scoped() || fps.glass!=i) return 3;
    if (!i) {quick=false; step(6); png(dir+"/"+only+".png"); quick=true;}
    press(K_CAM); step(36);
  }
  mcam.pitch=.35f; step(20); press(K_HORN); step(28);
  fprintf(stderr,"%s zero %.0fm, zoom %.1f\n",only.c_str(),fps.dial.zero,fps.power);
  if (fps.dial.zero<=0 || fps.dial.zero>6) return 3;
  mcam.pitch=-.42f; step(30); hold_(K_FIRE,true); step(2); hold_(K_FIRE,false);
  if (!fps.round.live) return 3;
  if (city) block.start(true); else block.stop();
  if (fps.round.live || fps.dial.zero!=0) return 3;
  fprintf(stderr,"%s shared controls and transition OK\n",only.c_str());
  return 0;
}
if (only=="quarrysprint") {
  quick=true; TestRide::quarryEnter(); step(40);
  war.reserve=1e9f;
  for(int k=0;k<LAW_N;k++) if(police.a[k].on) police.drop(k);
  player.toFoot(War::on(WarField::CX-48,WarField::CZ+73),-PI/2);
  mcam.yaw=-PI/2; mcam.pitch=0; step(30);
  hero.stamina=0; player.windedT=2.5f;
  hold_(K_UP,true); hold_(K_MANUAL,true);
  const float startZ=hero.p.z;
  for(int i=1;i<=1080;i++) {
    step(1);
    if(hero.stamina!=1 || player.windedT>0) return 3;
    if(i%180==0) fprintf(stderr,"Sprint %d s, %.1f m, speed %.2f, stamina %.2f\n",i/60,startZ-hero.p.z,len(player.hv),hero.stamina);
  }
  if(!player.sprinting || startZ-hero.p.z<110) return 3;
  hold_(K_AIM,true); step(30);
  if(player.sprinting) return 3;
  hold_(K_AIM,false); step(30);
  if(!player.sprinting) return 3;
  hold_(K_UP,false); hold_(K_MANUAL,false); step(1);
  return player.sprinting ? 3 : 0;
}
// Fixed collision plates in otherwise empty air. The marks are the game's
// actual decals. The centre of a plate is deliberately on a step boundary.
if (only=="quarryrange") {
  quick=true; TestRide::quarryEnter(); step(40);
  const float cx=WarField::CX, cz=WarField::CZ;
  for (int i=0;i<6;i++) {
    float meters[]={25,50,100,150,200,250};
    const float m=meters[i];
    const vec3 muzzle{cx-16+5.f*i,PIT_Y+55,cz+125};
    Solid s{};
    s.t=SOL_BOX; s.cs=1; s.hx=1; s.hz=.3f; s.cx=muzzle.x; s.cz=muzzle.z-m-s.hz;
    s.surf=SF_METAL; s.y0=muzzle.y-6; s.ya=s.yb=muzzle.y+3;
    W.sol.push_back(s); W.mark.resize(W.sol.size(),0); W.enlist(int(W.sol.size()-1));
    for (bool adjust : {false,true}) {
      gridlock_ShotPath path{};
      path.origin={muzzle.x,muzzle.y,muzzle.z}; path.direction={0,0,-1}; path.pierces=true; path.damage=.6f;
      fps.dial={};
      const float read=W.sight(muzzle,{0,0,-1},bloodCall<grid_quarry_meter>(),true);
      if (fabsf(read-m)>.002f) return 3;
      if (adjust) {
        bloodCall<grid_quarry_dial>(&fps.dial,true,true,read,DT);
        if (!bloodCall<grid_quarry_dial>(&fps.dial,true,false,0.f,.30f)) return 3;
      }
      const auto made=pocks.made;
      fps.round=bloodCall<grid_quarry_launch>(&path,&fps.dial);
      int ticks=0;
      while (fps.round.live && ticks<150) {player.stepRifle(DT);ticks++;}
      const auto &mark=pocks.ring[made%Pocks::MOST];
      const float y=mark.p.y-muzzle.y, expect=adjust?0:.00006f*m*(50.f-m);
      const bool ok=!fps.round.live && pocks.made==made+1 && mark.kind==Pocks::SHEET &&
        fabsf(y-expect)<.002f && fabsf(m/360.f-ticks*DT)<DT+.0002f;
      fprintf(stderr,"%s %3.0fm zero %3.0fm time %.4fs delta %+.4fm marks %ld\n",ok?"ok":"FAIL",m,adjust?m:50.f,ticks*DT,y,pocks.made-made);
      if (!ok) return 3;
    }
  }
  // A thin panel straddles the boundary between two fixed ticks. A
  // second solid plate behind it must only be marked after the exit.
  for(bool thin:{false,true}) {
    const vec3 muzzle{cx+25+(thin?5:0),PIT_Y+55,cz+125};
    for(float m:{29.96f,60.f}) {
      Solid s{};
      s.t=SOL_BOX; s.cs=1; s.hx=1; s.hz=.06f; s.cx=muzzle.x; s.cz=muzzle.z-m-s.hz;
      s.surf=thin && m<40?SF_WOOD:SF_METAL; s.y0=muzzle.y-3; s.ya=s.yb=muzzle.y+3;
      W.sol.push_back(s); W.mark.resize(W.sol.size(),0); W.enlist(int(W.sol.size()-1));
    }
    const auto made=pocks.made;
    gridlock_ShotPath path{};
    path.origin={muzzle.x,muzzle.y,muzzle.z}; path.direction={0,0,-1}; path.pierces=true; path.damage=.6f;
    fps.dial={}; fps.round=bloodCall<grid_quarry_launch>(&path,&fps.dial);
    for(int i=1;i<=26;i++) {
      if(fps.round.live) player.stepRifle(DT);
      if(i==10 && (pocks.made!=made+1 || fps.round.live!=thin)) return 3;
      if(i==18 && pocks.made!=made+1) return 3;
    }
    fprintf(stderr,"cover %s marks %ld, ended %d\n",thin?"wood":"steel",pocks.made-made,!fps.round.live);
    if(fps.round.live || pocks.made!=made+1+int(thin)) return 3;
  }
  fps.round.live=true; war.reset();
  return !fps.round.live && !fps.dial.zero ? 0 : 3;
}
// quarrycut: fire down the lane used in the material comparison and at
// the eastern crest. Probe both directions with normal cover left in place.
if (only=="quarrycut") {
  quick=true; TestRide::quarryEnter(); step(40);
  war.reserve=1e9f;
  for(int k=0;k<LAW_N;k++) if(police.a[k].on) police.drop(k);
  const float cx=WarField::CX, cz=WarField::CZ;
  int tested=0;
  float worst=0;
  for (int i=0;i<3;i++) {
    vec3 o=War::on(cx+5.2f,cz+44)+vec3{0,1.66f,0};
    vec3 d=norm(vec3{.043f*(i-1),-.374f,-1});
    const auto made=pocks.made;
    float t=player.bullet(o,d,90,.22f,DR_PLAYER,-1,false,WP_SMG);
    vec3 p=o+d*t;
    const auto &mark=pocks.ring[made%Pocks::MOST];
    if (t<3 || t>6 || pocks.made!=made+1 || mark.kind!=Pocks::EARTH ||
        fabsf(p.y-terrainY(p.x,p.z))>.001f || len(mark.p-p)>.005f) return 3;
    step(1);
    int grit=0;
    for(const auto& chip:fx.ps) if(chip.kind==Fx::DROP && chip.life>chip.max-.034f &&
         len(chip.p-p)<.3f && chip.p.y>terrainY(chip.p.x,chip.p.z)) ++grit;
    if(!grit) return 3;
    fprintf(stderr,"Ground %d impact %.4fm mark %.4fm grit %d\n", i, p.y-terrainY(p.x,p.z), mark.p.y-terrainY(mark.p.x,mark.p.z),grit);
    step(5);
  }
  for(int i=0;i<81;i++) for(int rev=0;rev<2;rev++) {
    vec3 a=War::on(cx+43,cz-20.f+.20f*i)+vec3{0,1.55f,0};
    vec3 b=War::on(cx+62,cz-20.f+.20f*i)+vec3{0,1.55f,0};
    if(rev) std::swap(a,b);
    const vec3 d=norm(b-a);
    if(W.ray(a,d,len(b-a),true)<len(b-a)) continue;
    const float t=W.sight(a,d,len(b-a),true);
    if(t>=len(b-a)) continue;
    const vec3 hit=a+d*t;
    worst=std::max(worst,fabsf(hit.y-terrainY(hit.x,hit.z)));
    if(W.clear(a,b) || W.sight(a,d,t-.05f,true)<t-.051f) return 3;
    ++tested;
  }
  fprintf(stderr,"East crest %d cuts, worst height error %.6fm\n",tested,worst);
  return tested>=100 && worst<.001f ? 0 : 3;
}
if (only=="quarryeast") {
  quick=true; TestRide::quarryEnter(); step(40); quick=false;
  const float cx=WarField::CX, cz=WarField::CZ;
  auto eye=[&](float x,float z) { return War::on(cx+x,cz+z)+vec3{0,1.55f,0}; };
  const vec3 a=eye(43,-9), b=eye(62,-9);
  const float hit=W.sight(a,norm(b-a),len(b-a),true);
  const float summit=terrainY(cx+53,cz-9)-PIT_Y;
  fprintf(stderr,"summit %.2f sight %.2f / %.2f clear %d\n",summit,hit,len(b-a),W.clear(a,b));
  if(summit<3 || hit<1 || hit>11 || W.clear(a,b) || W.clear(b,a)) return 3;
  for(float x : {43.f,62.f}) {
    float z=-30;
    for(;z<3;z+=.2f) {
      vec3 p=War::on(cx+x,cz+z),n;
      if(W.collide(p,.35f,.4f,1.65f,n) || fabsf(terrainY(p.x,p.z+.2f)-p.y)>.15f) {
        fprintf(stderr,"FAIL lane %.2f at z %.2f\n",x,z); return 3;
      }
    }
  }
  int i=0;
  for(vec3 p : {vec3{34,0,-12},vec3{43,0,-23},vec3{62,0,-28},vec3{53,0,-9}}) {
    const float yaw=i==0 ? 0.f : i==3 ? PI : PI/2;
    player.toFoot(War::on(cx+p.x,cz+p.z),yaw);
    mcam.yaw=yaw; mcam.pitch=i==3?.22f:0;
    step(14); png(dir+fmt("/east%d.png",i++));
  }
  fprintf(stderr,"ok two open paths and a ridge that blocks sight\n");
  return 0;
}
if (only=="quarrypatrol" || only=="quarryrounds") {
  quick=true;
  TestRide::quarryEnter();
  // One round says little, a single hit turns it. quarryrounds adds twelve up.
  const int rounds=only=="quarryrounds" ? 12 : 1;
  int all[3]={}, allShots[3]={}, allYard[3]={}, allLost[3]={}, allBoth=0, allDuel=0, allTurns=0, fought=0;
 for(int round=0;round<rounds;round++) {
  if(round) {
    war.reset();
    const auto s=bloodCall<grid_quarry_start>();
    player.toFoot(War::on(WarField::CX+s.x,WarField::CZ+s.z),s.yaw);
    hero.dead=false, hero.deadT=0, hero.hp=1, hero.armor=1;
  }
  int visits[3]={}, captured[3]={}, duel=0;
  int who[LAW_N]={}, fired[LAW_N]={}, shots[3]={}, yard[3]={}, lost[3]={}, both=0, holder=0, turns=0;
  for(int tick=0;tick<90*60;tick++) {
    step(1);
    const auto &p=war.point;
    if(p.contested) duel++;
    if(p.side>0) {
      visits[p.side]++;
      if((p.side==1 && p.progress>=1) || (p.side==2 && p.progress<=-1)) captured[p.side]++;
    }
    if(const int h=p.progress>=1 ? 1 : p.progress<=-1 ? 2 : holder; h!=holder) holder=h, turns++;
    const bool tell=rounds==1 && tick%600==599;
    if(tell) fprintf(stderr,"%.0fs lane ticks %d/%d held %d/%d contested %d reserves %d/%d\n",
          (tick+1)/60.f,visits[1],visits[2],captured[1],captured[2],duel,war.left[1],war.left[2]);
    bool here[3]={};
    for(int k=0;k<LAW_N;k++) {
      const Actor &n=police.a[k];
      if(!n.on || n.out || !n.team) continue;
      if(who[k]!=n.id) who[k]=n.id, fired[k]=n.shots;
      const float x=n.p.x-WarField::CX, z=n.p.z-WarField::CZ;
      const bool near_=x>11 && x<32 && z>-16 && z<8;  // Mill 02 and its yard
      if(near_ && n.rag<0) here[n.team]=true, yard[n.team]+=z<-6.2f;
      if(near_) shots[n.team]+=n.shots-fired[k];
      fired[k]=n.shots;
      lost[n.team]+=n.spot<0;
    }
    both+=here[1] && here[2];
    if(tell) fprintf(stderr,"  mill and yard: both sides %.1fs, in the yard %.1f/%.1fs, shots from there %d/%d, men without a cover %.1f/%.1fs\n",
          both/60.f,yard[1]/60.f,yard[2]/60.f,shots[1],shots[2],lost[1]/60.f,lost[2]/60.f);
    if(tell) for(const Actor &n:police.a)
      if(n.on && !n.out && n.spot==int(WarField::covers().size())-1)
        fprintf(stderr,"  bay runner %d team %d at %.1f %.1f\n",n.id,n.team,n.p.x-WarField::CX,n.p.z-WarField::CZ);
  }
  for(int t : {1,2}) all[t]+=visits[t], allShots[t]+=shots[t], allYard[t]+=yard[t], allLost[t]+=lost[t];
  allBoth+=both, allDuel+=duel, allTurns+=turns, fought+=shots[1] && shots[2];
  if(rounds>1) {
    fprintf(stderr,"round %d: lane %.1f/%.1fs contested %.1fs captures %d, both near %.1fs, yard %.1f/%.1fs, shots %d/%d, no cover %.1f/%.1fs\n",round+1,
      visits[1]/60.f,visits[2]/60.f,duel/60.f,turns,both/60.f,yard[1]/60.f,yard[2]/60.f,shots[1],shots[2],lost[1]/60.f,lost[2]/60.f);
    if(round+1<rounds) continue;
    fprintf(stderr,"all %d: lane %.1f/%.1fs contested %.1fs captures %d, both near %.1fs, yard %.1f/%.1fs, shots %d/%d, no cover %.1f/%.1fs, rounds with fire from both %d\n",rounds,
      all[1]/60.f,all[2]/60.f,allDuel/60.f,allTurns,allBoth/60.f,allYard[1]/60.f,allYard[2]/60.f,allShots[1],allShots[2],allLost[1]/60.f,allLost[2]/60.f,fought);
    quick=false;
    // The counts are for comparing. These hold in any series: nobody waits without a goal, both sides use the yard, the mill is taken.
    const bool good=allLost[1]+allLost[2]<rounds*60 && allYard[1] && allYard[2] && allTurns>0;
    fprintf(stderr,"%s nobody is left without a cover, both sides fight through the yard for the mill\n",good?"ok":"FAIL");
    return good ? 0 : 3;
  }
  quick=false;
  war.reset();
  bool ok=visits[1] && visits[2] && captured[1]+captured[2]>0 && war.point.progress==0 && !war.point.side;
  fprintf(stderr,"%s both armies enter the bay without the hero and the next round starts neutral\n",ok?"ok":"FAIL");
  return ok ? 0 : 3;
 }
}
if (only=="quarrymen") {
  front.setQuality(3);
  quick=true; TestRide::quarryEnter(); step(20); quick=false;
  war.reserve=1e9f;  // nobody follows
  int man[3]={-1,-1,-1};
  for (int k=0;k<LAW_N;k++) {
    const Actor &n=police.a[k];
    if (!n.on) continue;
    if (!n.out && n.team && man[n.team]<0) man[n.team]=k;
    else police.drop(k);
  }
  if (man[1]<0 || man[2]<0) { fprintf(stderr,"quarrymen: a side is missing\n"); return 2; }
  auto at=[](float x,float z){return War::on(WarField::CX+x,WarField::CZ+z);};
  hero.weapon=WP_FISTS;
  for (int team : {1,2}) for (int far_ : {3,12}) for (const char *pose : {"front","back","aim"}) {
    player.toFoot(at(5.2f,57),-PI/2);
    for (int i=0;i<20;i++) {
      hero.hp=1; mcam.yaw=-PI/2; mcam.pitch=far_==3 ? .20f : .05f;
      gDash.big.clear(); gDash.bigT=0;
      for (int t : {1,2}) {  // the one in front of him, the other well behind
        Actor &n=police.a[man[t]];
        const bool shown=t==team;
        n.p=n.lastAt=at(5.2f,shown ? 57.f-far_ : 85.f); n.v={}; n.sp=0; n.jam=n.aside=n.idle=0;
        n.yaw=shown && !strcmp(pose,"back") ? -PI/2 : PI/2;
        n.weapon=WP_SMG; n.foe=n.spot=-1; n.think=n.fire=9; n.hp=1; n.pitch=0;
        n.aim=shown && !strcmp(pose,"aim"); n.at=n.p+vec3{2,1.4f,20};
      }
      step(1);
    }
    png(dir+fmt("/men-%s-%dm-%s.png",team==1 ? "olive" : "brown",far_,pose));
  }
  return 0;
}
// One man of the other side alone before the player, placed for 40 frames. From then on the game goes on by itself.
auto dropLook=[&](int k) {  // the view alone, as with the mouse
  const vec3 e=npcSkel(player.lastPose->npc[NPC_N+k],police.faces[police.a[k].id&63],*player.lastPose).j[J_HEAD]-player.camEye;
  mcam.yaw=atan2f(e.z,e.x), mcam.pitch=-atan2f(e.y,len(flat(e)));
};
auto dropPlace=[&](int low,int weapon=WP_SMG,bool drawn=true) {
  quick=true; TestRide::quarryEnter(); step(20); quick=!drawn;
  war.reserve=1e9f;
  int k=-1;
  for (int i=0;i<LAW_N;i++) if (police.a[i].on) { if (k<0 && !police.a[i].out && police.a[i].team==2) k=i; else police.drop(i); }
  if (k<0) { fprintf(stderr,"%s: nobody there\n",only.c_str()); return k; }
  Actor &n=police.a[k];
  player.toFoot(War::on(WarField::CX+5,WarField::CZ+33.4f),-PI/2);
  for (int i=0;i<40;i++) {
    gDash.big.clear(); gDash.bigT=0;
    n.p=n.lastAt=War::on(WarField::CX+4.7f,WarField::CZ+29.6f); n.v={}; n.sp=0; n.jam=n.aside=n.idle=0; n.yaw=PI/2;
    n.weapon=weapon; n.foe=n.spot=-1; n.think=n.fire=9; n.hp=1; n.pitch=0;
    n.aim=low ? .3f : 1.f; n.crouch=low; n.duck=low ? 9.f : 0.f; n.at=n.p+vec3{0,1.4f,20};
    dropLook(k); step(1);
  }
  n.fire=1.2f;  // an ordinary pause between two bursts
  const float away=len(n.p-hero.p);
  check("one man placed close by, on his feet",away>2 && away<5 && n.rag<0 && !n.out && !hero.dead,fmt("%.2f m",away));
  return k;
};
if (only=="quarrydrop") {
  front.setQuality(3);
  auto at=[](float x,float z){return War::on(WarField::CX+x,WarField::CZ+z);};
  auto guns=[](){int n=0; for (auto &b : debris.b) n+=b.on && b.mesh>=DEB_GUN && b.mesh<DEB_GUN+WP_N; return n;};
  for (int low : {0,1}) {
    const char *name=low ? "kneel" : "stand";
    const int k=dropPlace(low);
    if (k<0) return 2;
    Actor &n=police.a[k];
    png(dir+fmt("/drop-%s-0-before.png",name));
    const int none=guns();
    int fell=-1, down=-1, drew=0;
    float knee=-1, astray=0;  // knee: as drawn in the picture before the weapon came loose
    float gap=1e9f, turn=1e9f, age=0, old=0;
    vec3 grip{};
    for (int i=0;i<200 || (fell>=0 && i<fell+112);i++) {
      mat4 X;
      const NpcS was=player.lastPose->npc[NPC_N+k];
      if (fell<0) knee=was.pose==PK_AIM ? was.cheer : -1;
      vec3 axis;
      const Skel body=npcSkel(was,police.faces[n.id&63],*player.lastPose,&axis);
      const bool held=!n.out && Player::itemAt(body,was.item,axis,X);
      if (!n.out) dropLook(k);
      hold_(K_FIRE,!n.out && i>4);
      const vec3 base=n.p, fwd=yawDir(n.yaw);
      step(1);
      if (down<0 && n.rag>=0) down=i;
      const vec3 seen=npcSkel(game.shown.npc[NPC_N+k],police.faces[n.id&63],game.shown).j[J_PELVIS];
      astray=std::max(astray,len(seen-n.p));  // as drawn, between two ticks as well
      drew|=!n.out && n.weapon==WP_PISTOL;  // hit in the arm first: then the sidearm falls as well
      if (fell<0 && guns()>none) {
        fell=i;
        for (auto &b : debris.b) if (b.on && b.mesh==DEB_GUN+WP_SMG && held) {
          const vec3 o=b.c-qrot(b.q,b.off);
          grip={X.m[12],X.m[13],X.m[14]}, age=b.t, gap=len(o-grip);
          turn=std::max(acosf(std::clamp(dot(qrot(b.q,{1,0,0}),vec3{X.m[0],X.m[1],X.m[2]}),-1.f,1.f)),
                        acosf(std::clamp(dot(qrot(b.q,{0,0,1}),vec3{X.m[8],X.m[9],X.m[10]}),-1.f,1.f)))*180/PI;
          old=len(base+vec3{0,1.1f,0}+fwd*.35f+vec3{-fwd.z,0,fwd.x}*.2f-grip);
        }
        png(dir+fmt("/drop-%s-1-hit.png",name));
      }
      if (fell>=0 && i==fell+8) png(dir+fmt("/drop-%s-2-falling.png",name));
      if (fell>=0 && i==fell+22) png(dir+fmt("/drop-%s-3-landing.png",name));
      if (fell>=0 && i==fell+110) png(dir+fmt("/drop-%s-4-lying.png",name));
    }
    check(fmt("%s: shot down with the gun of the game",name).c_str(),fell>=0 && n.out && !hero.dead && (low ? knee>.8f : knee>=0 && knee<.2f),fmt("weapon loose in frame %d, body in %d, crouch %.2f",fell,down,knee));
    check(fmt("%s: the weapon starts in the hands that held it",name).c_str(),gap<.05f+2.f*age && turn<4+200*age,
          fmt("%.3f m and %.1f degrees after %.3f s, grip %.2f m up; the old place was %.2f m off",gap,turn,age,grip.y-n.p.y,old));
    check(fmt("%s: the man is drawn where he falls in every frame",name).c_str(),astray<1.6f,fmt("%.2f m at most",astray));
    police.disarm(k,{0,0,0});
    check(fmt("%s: one weapon, also when the dead man is hit again",name).c_str(),guns()==none+1+drew && !n.gun() &&
          std::count_if(std::begin(debris.b),std::end(debris.b),[](auto &b){return b.on && b.mesh==DEB_GUN+WP_SMG;})==1,fmt("%d, sidearm %d",guns()-none,drew));
    for (auto &b : debris.b) if (b.on && b.mesh==DEB_GUN+WP_SMG) {
      const float up=b.c.y-W.ground(b.c.x,b.c.z,b.c.y+.4f).y;
      check(fmt("%s: it lies on the ground by itself",name).c_str(),up>0 && up<.16f && len(b.v)<.3f,fmt("%.2f m up, %.2f m from the body, speed %.2f",up,len(flat(b.c-n.p)),len(b.v)));
    }
  }
  // Real rounds of Player::bullet into the arm that holds the gun, then into the head.
  quick=true;
  auto kind=[](int w){return (int)std::count_if(std::begin(debris.b),std::end(debris.b),[&](auto &b){return b.on && b.mesh==DEB_GUN+w;});};
  auto shoot=[&](int k,int j) {
    const Actor &n=police.a[k];
    const Ragdoll *body=Player::bodyOf(NPC_N+k);
    const Skel s=body ? body->skel(n.look,n.hp) : npcSkel(player.lastPose->npc[NPC_N+k],police.faces[n.id&63],*player.lastPose);
    const bool arm=j==J_HAR;  // the forearm from his right, clear of the trunk
    const vec3 f=yawDir(n.yaw), to=arm ? lerp(s.j[J_ELR],s.j[J_HAR],.6f) : s.j[j], from=to+(body ? vec3{0,1.2f,0} : arm ? vec3{-f.z,0,f.x}*1.2f : f*1.2f);
    player.bullet(from,norm(to-from),3,.2f,DR_PLAYER,-1);
  };
  const char *what[]={"arm and head in one tick","the same, empty hands in the last picture","the pistol seen, then the head"};
  // A hit in the arm disarms by chance. Only if it did not is the scene set again, never for a wrong number of guns.
  for (int how=0;how<3;how++) for (int tries=1;;tries++) {
    const int k=dropPlace(0,how==1 ? WP_FISTS : WP_SMG,false);
    if (k<0) return 2;
    Actor &n=police.a[k];
    n.weapon=WP_SMG;  // how 1: taken up after the last picture
    mat4 grip;
    const int pictured=police.held(k,grip);  // -1: nothing in his hands
    const float t0=gTime;
    int arm=0, head=0;
    for (;arm<12 && !n.out && n.weapon==WP_SMG;arm++) shoot(k,J_HAR);
    const bool drew=!n.out && n.weapon==WP_PISTOL;
    if (kind(WP_SMG)!=(drew || n.out) || kind(WP_PISTOL)) {
      check(what[how],false,fmt("try %d, disarmed %d, out %d, on the ground %d SMG %d pistol",tries,drew,n.out,kind(WP_SMG),kind(WP_PISTOL)));
      break;
    }
    if (!drew && tries<8) { fprintf(stderr,"      %s: try %d, %d rounds, not disarmed, %s; set again\n",what[how],tries,arm,n.out ? "dead" : "alive"); continue; }
    bool seen=false;
    if (how==2) {
      // Alive he fires on, now with what is in his hand. Only his health is held up, he acts by himself.
      float off=1e9f;
      bool lit=false;  // the flash at the very point the shot leaves from
      int up=0;  // frames on his feet: only then must he fire
      for (int i=0;i<900 && up<360 && off>1e8f && !n.out;i++) {
        up+=n.rag<0;
        hero.hp=hero.armor=1; n.hp=std::max(n.hp,.5f); n.bleed=0; n.blood=1;
        mat4 X;
        const int shots=n.shots, shown=police.held(k,X);
        const vec3 muzzle=xform(X,Player::barrel(WP_PISTOL));
        step(1);
        seen|=shown==WP_PISTOL;
        if (n.shots==shots) continue;
        for (auto *l : {&gEvents.last,&gEvents.now}) for (const Event &v : *l)
          if (v.type==EV_SHOT && v.who==NPC_N+k) {
            off=std::min(off,len(v.p-muzzle));
            for (const auto &q : fx.log) lit|=q.what==Fx::A_FLASH && q.a.x==v.p.x && q.a.y==v.p.y && q.a.z==v.p.z;
          }
      }
      check("the pistol fires from the muzzle in his hand",off<.12f,off>1e8f ? fmt("no round, %d frames on his feet, out %d",up,n.out) : fmt("%.3f m off",off));
      check("its flash is where the shot leaves",lit,"");
    }
    const bool still=how==2 || gTime==t0;
    for (;head<12 && !n.out;head++) shoot(k,J_HEAD);
    const int smg=kind(WP_SMG), pistol=kind(WP_PISTOL);
    step(30);
    check(what[how],drew && n.out && still && pictured==(how==1 ? -1 : WP_SMG) && seen==(how==2) && !n.gun() &&
          smg==1 && pistol==(how==2) && kind(WP_SMG)==smg && kind(WP_PISTOL)==pistol,
          fmt("try %d, %d and %d rounds, picture %d, drew %d, on the ground %d SMG %d pistol",tries,arm,head,pictured,drew,smg,pistol));
    break;
  }
  // The guns of the round go with it, those of the world stay, also in a slot that a soldier's gun had before.
  auto ours=[](){return (int)std::count_if(std::begin(debris.b),std::end(debris.b),[](auto &b){return b.on && b.round;});};
  auto foreign=[&]() {return debris.add(DEB_GUN+WP_SMG,at(20,40)+vec3{0,.3f,0},{0,0,0,1},{.144f,0,0},{.24f,.035f,.10f},3,{},{},{1,1,1},-1);};
  int slot=-1, alien=0;
  for (int i=0;i<DEB_N;i++) if (debris.b[i].on && debris.b[i].round) slot=i;
  if (slot>=0) {
    debris.b[slot].on=false;
    int got=-1;
    while (got!=slot && alien<DEB_N) got=foreign(), alien++;
    check("a slot used again is no gun of the round",got==slot && !debris.b[slot].round,fmt("slot %d",slot));
  } else check("a slot used again is no gun of the round",false,"no gun of the round");
  const int before=ours();
  war.reset();
  check("a new round takes the guns of the last and no other",before>0 && !ours() && guns()==alien,fmt("%d of the round, %d others, left %d",before,alien,guns()));
  step(20);
  for (int k=0;k<LAW_N;k++) if (Actor &n=police.a[k]; n.on && !n.out && n.team==2) {
    n.weapon=WP_MG; step(1);
    police.disarm(k,{0,0,0});
    break;
  }
  const int last=ours(), mg=kind(WP_MG);
  war.stop();
  check("leaving the war as well",last==1 && mg==1 && !ours() && guns()==alien,fmt("%d of the round, left %d",last,guns()));
  // The round ends in the very tick of a hit. Police::hear reads it one tick later, by place: it must not strike the next man there.
  {
    const int k=dropPlace(0,WP_SMG,false);
    if (k<0) return 2;
    auto named=[&]() {int n=0; for (auto *l : {&gEvents.last,&gEvents.now}) for (const Event &v : *l) n+=v.type==EV_PED_HIT && v.who==NPC_N+k; return n;};
    shoot(k,J_HEAD);
    const Actor &n=police.a[k];
    const int old=n.id, hits=named();
    const size_t had=gEvents.now.size();
    war.reset();
    const int next=n.id;
    const bool kept=gEvents.now.size()==had;
    const float hp=n.hp;
    step(2);
    check("a hit of the last tick does not strike the next man in his place",hits>0 && kept && n.on && next!=old && n.id==next && n.hp==hp && n.rag<0,
          fmt("%d hits, events kept %d, health %.2f to %.2f, on the ground %d",hits,kept,hp,n.hp,n.rag>=0));
    shoot(k,J_HEAD);
    const int more=named();
    const size_t all=gEvents.now.size();
    war.stop();
    check("nor anybody after the war",more>0 && !named() && gEvents.now.size()==all,fmt("%d hits, left %d",more,named()));
  }
  quick=false;
  return bad ? 2 : 0;
}
const bool eastRun=only=="quarryeastclip" || only=="quarryeastwalk";
const bool climb=eastRun || only=="quarryclimb" || only=="quarryclimbclip" || only=="quarrycourt";
const bool millRun=climb || only=="quarrymill" || only=="quarrymillclip";
if (only=="quarrysniper" || only=="quarrysniperclip" || millRun || only=="quarry" || only=="quarrytime" || only=="quarryclip" || only=="quarrywalk" || only=="quarryfight" || only=="quarryfightclip" || only=="quarryblast" || only=="quarryblastclip" || only=="quarrychangeclip" || only=="quarrypressure" || only=="quarrypressureclip" || only=="quarrydropclip") {
  const bool pressure=only=="quarrypressure" || only=="quarrypressureclip";
  const bool fight=millRun || pressure || only=="quarryfight" || only=="quarryfightclip";
  const bool measure=only=="quarrytime", clip=only=="quarrysniperclip" || only=="quarryclip" || only=="quarryfightclip" || only=="quarryblastclip" || only=="quarrychangeclip" || only=="quarrypressureclip" || only=="quarrymillclip" || only=="quarryclimbclip" || only=="quarryeastclip" || only=="quarrydropclip", walk=clip||only=="quarrywalk", stills=!measure && !clip && !fight;
  // The clip goes to a pipe that somebody already reads. Asked first, so that nothing is simulated in vain and nothing ever waits for good.
  struct Pipe { int fd=-1; ~Pipe() { if (fd>=0) close(fd); } } pipe_;
  if (clip) {
    const std::string name=dir+"/frames.rgba";
    struct stat st;
    if (stat(name.c_str(),&st) || !S_ISFIFO(st.st_mode)) { fprintf(stderr,"%s: %s is no FIFO\n",only.c_str(),name.c_str()); return 4; }
    ::signal(SIGPIPE,SIG_IGN);
    for (const double t0=ms(); (pipe_.fd=open(name.c_str(),O_WRONLY|O_NONBLOCK))<0; usleep(50000))
      if ((errno!=ENXIO && errno!=EINTR) || ms()-t0>5000) { fprintf(stderr,"%s: nobody reads %s\n",only.c_str(),name.c_str()); return 4; }
  }
  auto send=[&](const std::vector<uint8_t> &p) {
    for (size_t n=0;n<p.size();) {
      const ssize_t k=write(pipe_.fd,p.data()+n,p.size()-n);
      if (k>0) { n+=size_t(k); continue; }
      if (k<0 && errno==EINTR) continue;
      if (k<0 && errno!=EAGAIN) return false;
      pollfd q{pipe_.fd,POLLOUT,0};
      const int r=poll(&q,1,10000);
      if (r<0 && errno==EINTR) continue;
      if (r<=0 || (q.revents&(POLLERR|POLLHUP|POLLNVAL))) return false;
    }
    return true;
  };
  // Capture the game's own effects once per simulation tick, independent
  // of the frame-sampling rate. No microphone or desktop audio.
  struct ClipTrack {
    FILE *f=nullptr;
    ~ClipTrack() { if (f) fclose(f); }
    bool tick(bool record=true) {
      if (!f) return true;
      float l[735]{},r[735]{},stereo[1470];
      snd.render(l,r,735);
      if (!record) return true;
      for (int j=0;j<735;j++) stereo[2*j]=l[j],stereo[2*j+1]=r[j];
      return fwrite(stereo,sizeof stereo,1,f)==1;
    }
  } track;
  if (clip && getenv("GRIDLOCK_CLIP_AUDIO")) {
    snd.music=false;
    track.f=fopen((dir+"/effects.f32").c_str(),"wb");
    if (!track.f) return 4;
  }
  front.setQuality(3);
  if(climb) {
    quick=true; TestRide::quarryEnter(); step(40); quick=false;
    TestRide::Duel duel;
    gDash.big.clear(); gDash.bigT=0;
    const float cx=WarField::CX,cz=WarField::CZ;
    if(eastRun) TestRide::eastStart();
    else {
      player.toFoot(War::on(cx+22,cz-3.85f),-PI/2);
      mcam.yaw=-PI/2; mcam.pitch=-.02f;
    }
    step(8);
    std::vector<uint8_t> pixels(clip?size_t(w)*h*4:0);
    int up=0,hits=0,shots=0;
    float high=0,crest=0;
    for(int i=0;i<1200;i++) {
      bool d[K_COUNT]={};
      if(eastRun) d[K_UP]=TestRide::eastKeys(i/60.f);
      else duel.keys(i/60.f,1/60.f,d,false,false,true);
      for (int k : {K_UP,K_LEFT,K_RIGHT,K_AIM,K_FIRE,K_RESET}) hold_(k,d[k]);
      const float y=hero.p.y;
      const auto before=gTime;
      step(1);
      const int ticks=int(lround((gTime-before)/DT));
      if(ticks>2) return 4;
      for(auto *l : {&gEvents.last,&gEvents.now}) if(ticks>(l==&gEvents.last?1:0)) for(const auto &v : *l) {
        if(v.by!=DR_PLAYER || y<PIT_Y+3.1f) continue;
        if(v.type==EV_SHOT) shots++;
        if(v.type==EV_PED_HIT && v.who>=NPC_N && v.who<NPC_N+LAW_N && police.a[v.who-NPC_N].team==2) hits++;
      }
      if(!track.tick()) return 4;
      high=std::max(high,hero.p.y-y);
      crest=std::max(crest,hero.p.y-PIT_Y);
      if(hero.p.y>PIT_Y+3.1f) up++;
      if(i%60==0) fprintf(stderr,"%ds %.2f %.2f %.2f health %.2f\n",i/60,hero.p.x-cx,hero.p.y-PIT_Y,hero.p.z-cz,hero.hp);
      if(!clip && i%120==0) png(dir+fmt("/yard%02d.png",i/60));
      if(clip && i%2==0) {
        glBindFramebuffer(GL_FRAMEBUFFER,fb);
        glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());
        if(!send(pixels)) return 4;
      }
      if(only=="quarrycourt" && i==120) return 0;
    }
    if(eastRun) {
      const bool ok=!hero.dead && crest>3.7f && hero.p.z>cz+3 && hero.p.x<cx+55 && high<.18f;
      fprintf(stderr,"%s crest %.2f end %.2f %.2f rise %.3f\n",ok?"ok":"FAIL",crest,hero.p.x-cx,hero.p.z-cz,high);
      return ok?0:3;
    }
    const float wall=W.sight({cx+26,PIT_Y+.6f,cz-12},{0,0,-1},12,true);
    const float opening=W.sight({cx+26,PIT_Y+1.55f,cz-12},{0,0,-1},12,true);
    const float gate=W.sight({cx+22,PIT_Y+1.55f,cz-12},{0,0,-1},12,true);
    auto sees=[&](float x,float h) {return W.clear({cx+x,PIT_Y+h,cz-12},{cx+x,PIT_Y+h,cz-19.85f});};
    auto rail=[&](float h) {return W.sight({cx+27,PIT_Y+h,cz-18.2f},{0,0,1},2,true);};
    for (float x : {25.60f,27.15f}) {
      vec3 eye{cx+x,PIT_Y+4.78f,cz-18.65f}, far=eye+vec3{0,-.8f,4};
      bool exposed=x>26.52f;
      if(W.clear(eye,far)!=exposed || (W.sight(eye,norm(far-eye),len(far-eye),true)>3.9f)!=exposed) {
        fprintf(stderr,"FAIL gallery intake sight or bullet at %.2f\n",x); return 3;
      }
    }
    if(sees(24.5f,1.55f) || sees(26,.6f) || !sees(26,1.55f) || !sees(22,1.55f) ||
       rail(4.14f)>1 || rail(3.67f)>1 || rail(3.9f)<1.9f) {
      fprintf(stderr,"FAIL Infantry sight lines at wall, gate, window or balcony\n");
      return 3;
    }
    fprintf(stderr,"Gallery %d shots %d hits\n",shots,hits);
    const bool ok=!hero.dead && shots>0 && hits>0 && up>380 && high<.44f && hero.p.y>PIT_Y+3.1f && hero.p.z>cz-19 && hero.p.x<cx+29 &&
                  wall>6 && wall<7.3f && opening>10 && gate>10;
    fprintf(stderr,"%s platform %d frames, biggest rise %.3f, wall / window / gate %.2f %.2f %.2f\n",ok?"ok":"FAIL",up,high,wall,opening,gate);
    return ok?0:3;
  }
  if (only=="quarrydropclip") {  // the two scenes of quarrydrop, 60 frames a second: .6 s before the first round, 2.5 s after he fell
    std::vector<uint8_t> pixels(size_t(w)*h*4);
    for (int low : {0,1}) {
      const int k=dropPlace(low);
      if (k<0 || bad) return 3;
      const Actor &n=police.a[k];
      for (int i=0;i<40;i++) if (!track.tick(false)) return 4;  // nothing of the placing or the scene before is heard
      int fell=-1;
      float knee=-1;
      for (int i=0;i<240 || (fell>=0 && i<fell+151);i++) {
        const NpcS was=player.lastPose->npc[NPC_N+k];
        if (!n.out && n.rag<0) knee=was.pose==PK_AIM ? was.cheer : -1;
        if (!n.out) dropLook(k);
        hold_(K_FIRE,!n.out && i>=36);
        step(1);
        if (fell<0 && n.out) fell=i;
        if (!track.tick()) return 4;
        glBindFramebuffer(GL_FRAMEBUFFER,fb);
        glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());
        if (!send(pixels)) return 4;
      }
      hold_(K_FIRE,false);
      const bool ok=fell>=36 && !hero.dead && (low ? knee>.8f : knee>=0 && knee<.2f);
      fprintf(stderr,"%s  %s: falls in frame %d, crouch %.2f\n",ok?"ok  ":"FAIL",low?"kneel":"stand",fell,knee);
      if (!ok) return 3;
    }
    return 0;
  }
  if (only=="quarrysniper" || only=="quarrysniperclip") {
    quick=true; TestRide::quarryEnter(); step(45);
    war.reserve=1e9f;
    int k=-1;
    for (int i=0;i<LAW_N;i++) if (police.a[i].on) {
      if (k<0 && police.a[i].team==2 && !police.a[i].out) k=i; else police.drop(i);
    }
    if(k<0) return 3;
    Actor &n=police.a[k];
    const auto at=[](float x,float z){return War::on(WarField::CX+x,WarField::CZ+z);};
    vec3 a{},b{};
    float range=0;
    int skip=getenv("GRIDLOCK_SCOPE_LANE")?atoi(getenv("GRIDLOCK_SCOPE_LANE")):0;
    for(float m : {150.f,140.f,130.f,120.f,110.f,100.f}) {
      if(range) break;
      for(float z=65;z<=111 && !range;z+=4) for(int j=0;j<68 && !range;j++) {
        const float x=(j%2?1.f:-1.f)*(j/2*2.f+2);
        auto p=at(x,z), q=at(x,z-m);
        vec3 normal;
        if(W.collide(p,.35f,.4f,1.65f,normal) || W.collide(q,.35f,.4f,1.65f,normal)) continue;
        bool clear=true;
        for(float off:{-4.f,-2.f,0.f,2.f,4.f}) {
          auto r=at(x+off,z-m);
          const auto line=r+vec3{0,.50f,0}-(p+vec3{0,1.4f,0});
          if(W.sight(p+vec3{0,1.4f,0},norm(line),len(line),true)<len(line)-.01f) clear=false;
          if(fabsf(q.y-r.y)>.28f || !W.clear(p+vec3{0,1.4f,0},r+vec3{0,.50f,0}) || W.collide(r,.3f,.3f,1.6f,normal)) clear=false;
        }
        if(clear && skip--<=0) {range=m; a=p; b=q;}
      }
    }
    if(!range) {fprintf(stderr,"no open lane\n");return 3;}
    player.toFoot(a,-PI/2); mcam.yaw=-PI/2; mcam.pitch=0;
    fprintf(stderr,"range %.0f lane %.1f z %.1f to %.1f heights %.2f %.2f\n",range,a.x-WarField::CX,a.z-WarField::CZ,b.z-WarField::CZ,a.y,b.y);
    auto place=[&](float x,float speed) {
      if(n.out || n.rag>=0) return;
      n.p=n.lastAt=at(x-WarField::CX,b.z-WarField::CZ); n.v={speed,0,0}; n.sp=speed;
      n.yaw=speed?(speed>0?0:PI):PI/2; n.foe=n.spot=-1; n.think=n.fire=9; n.crouch=n.duck=n.jam=n.aside=n.idle=0;
      n.aim=0; n.pitch=0; n.at=n.p+vec3{0,1.4f,20};
    };
    game.in.hit[K_6]=true;
    for(int i=0;i<65;i++) {gDash.big.clear();gDash.bigT=0;place(b.x-3.185f,0); step(1);}
    if(hero.weapon!=WP_RIFLE) return 3;
    std::vector<uint8_t> pixels(size_t(w)*h*4);
    if (!track.tick(false)) return 4;
    int fired=0,impact=-1,watched=0;
    const float initialHP=n.hp;
    const int startAmmo=hero.ammo[WP_RIFLE];
    for(int i=0;i<730;i++) {
      const bool moving=i>=318 && i<624;
      const float speed=moving?(i<474?2.45f:-2.45f):0;
      const float x=b.x+(moving?(i-(i<474?396:552))/60.f*speed:(i>=624?-2.94f:-3.185f));
      place(x,speed);
      const float lead=smooth(490,531,float(i))*speed*range/360.f;
      const vec3 e=vec3{x+lead,terrainY(x,b.z)+(.64f+.52f*smooth(240,270,float(i))),b.z}-player.camEye;
      if (i<590) mcam.yaw=atan2f(e.z,e.x),mcam.pitch=-atan2f(e.y,len(flat(e)));
      hold_(K_AIM,i>=42 && i<655);
      hold_(K_FIRE,i==194 || i==396 || i==552);
      if(i==115 || i==272) game.in.hit[K_CAM]=true;
      if(i==296) game.in.hit[K_HORN]=true;
      quick=!clip && i%4!=0;
      const int before=hero.ammo[WP_RIFLE];
      step(1);
      if(before!=hero.ammo[WP_RIFLE]) {
        ++fired;
        fprintf(stderr,"shot %d frame %d x %.3f aim %.3f zero %.1f live %d\n",fired,i,x-b.x,x-b.x+lead,fps.dial.zero,fps.round.live);
        if(!fps.round.live) return 3;
      }
      if(fps.round.live && player.aimW>.72f) ++watched;
      if(impact<0 && (n.hp<initialHP || n.out || n.rag>=0 || fps.hitT<.10f)) {
        impact=i;fprintf(stderr,"contact frame %d hp %.2f down %d\n",i,n.hp,n.out);
      }
      if(!track.tick()) return 4;
      if (clip && i%2==0) {
        glBindFramebuffer(GL_FRAMEBUFFER,fb);
        glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());
        if (!send(pixels)) return 4;
      }
      if(!clip && (i==104 || i==180 || i==312 || i==396 || i==548 || i==584 || i==640))
        png(dir+fmt("/scope%03d.png",i));
    }
    fprintf(stderr,"rifle %d shots %d zero %.1f motion contact %d expected %.1f\n",hero.weapon,fired,fps.dial.zero,impact,552+range/6);
    return watched>range/6*2 && fired==3 && startAmmo-hero.ammo[WP_RIFLE]==3 && fabsf(fps.dial.zero-range)<2 && fabsf(impact-552-range/6)<4 ? 0 : 3;
  }
  if (only=="quarrychangeclip") {
    quick=true; TestRide::quarryEnter(); step(int(TestRide::trial().warm*60));
    quick=false; TestRide::quarryEnter();
    std::vector<uint8_t> pixels(size_t(w)*h*4);
    if (!track.tick(false)) return 4;
    auto filmFrame=[&]() {
      step(1);
      if (!track.tick()) return false;
      glBindFramebuffer(GL_FRAMEBUFFER,fb);
      glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());
      return send(pixels);
    };
    for (int gun : {WP_SMG, WP_PISTOL}) {
      game.in.hit[gun==WP_SMG?K_4:K_3]=true;
      for (int i=0;i<42;i++) if (!filmFrame()) return 4;
      if (hero.weapon!=gun) return 3;
      hero.ammo[gun]=90;
      fps.mag[gun]=1;
      for (int empty : {1,0}) {
        for (int i=0;i<22;i++) {
          hold_(K_FIRE,i==4);
          if (!filmFrame()) return 4;
        }
        if ((fps.mag[gun]==0)!=bool(empty)) return 3;
        const int before=hero.ammo[gun];
        if (fps.reloadT<=0) game.in.hit[K_RESET]=true;
        if (!filmFrame()) return 4;
        int frames=1;
        while (fps.reloadT>0 && frames<210) { if (!filmFrame()) return 4; frames++; }
        fprintf(stderr,"gun %d empty %d frames %d loaded %d ammo %d\n",gun,empty,frames,fps.mag[gun],hero.ammo[gun]);
        if (frames<60 || fps.mag[gun]!=Fps::cap(gun) || hero.ammo[gun]!=before) return 3;
        for (int i=0;i<24;i++) if (!filmFrame()) return 4;
      }
    }
    return 0;
  }
  if (only=="quarryblast" || only=="quarryblastclip") {
    quick=true; TestRide::quarryEnter(); step(int(TestRide::trial().warm*60));
    quick=false; TestRide::quarryEnter();
    std::vector<uint8_t> pixels(clip?size_t(w)*h*4:0);
    auto depth=[](int k) {
      auto q=bloodCall<grid_quarry_panel>(k);
      return W.ray({WarField::CX+q.x,PIT_Y+(q.low+q.high)*.5f,WarField::CZ+q.z+1.5f},{0,0,-1},3,true);
    };
    const int stock=hero.nades;
    // Same column, above the rubble. At shin height a piece can block a ray.
    constexpr int opening=17;
    float before=depth(opening);
    int start=-1,peak=0;
    for (int i=0;i<1200;i++) {
      bool d[K_COUNT]={};
      TestRide::blastKeys(i/60.f,d);
      for (int k:{K_UP,K_THROW}) hold_(k,d[k]);
      step(1);
      if (!track.tick()) return 4;
      if (war.wall.loose && start<0) start=i;
      peak=std::max(peak,war.wall.moving);
      if (i%60==0) fprintf(stderr,"%.1fs pos %.2f %.2f loose %d moving %d stock %d hp %.2f\n",i/60.f,hero.p.x-WarField::CX,hero.p.z-WarField::CZ,war.wall.loose,war.wall.moving,hero.nades,hero.hp);
      if (i<280 && i%10==0) for(auto &n:player.nades) if(n.on) fprintf(stderr,"t=%d grenade %.2f %.2f %.2f\n",i,n.p.x-WarField::CX,n.p.y-PIT_Y,n.p.z-WarField::CZ);
      if(clip && i%2==0) {
        glBindFramebuffer(GL_FRAMEBUFFER,fb);
        glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());
        if(!send(pixels)) return 4;
      } else if(!clip && (i==90 || i==217 || i==246 || i==260 || i==282 || i==327 || i==379 || i==436 || i==551 || i==690 || i==786 || i==1160)) png(dir+fmt("/blast%04d.png",i));
    }
    float after=depth(opening),end=depth(0);
    int debris=0,hits=0,stale=0,restored=0;
    for (int k=0;k<40;++k) {
      const auto &p=war.wall.pieces[k];
      auto q=bloodCall<grid_quarry_footprint>(k,&p);
      if (!p.rest || q.high<=q.low) continue;
      ++debris;
      const vec3 top{WarField::CX+p.x,PIT_Y+q.high,WarField::CZ+p.z};
      int found=0;
      W.near(top.x,top.z,.1f,[&](int,const Solid &s){
        if (s.panel==k+1 && s.cx==top.x && s.cz==top.z && s.ya==top.y) ++found;
        return false;
      });
      if (found==1 && W.ray(top+vec3{0,.08f,0},{0,-1,0},.2f,true)<.1f) ++hits;
    }
    bool ok=before<2 && after>2 && end<2 && stock==hero.nades+1 && peak>0 && !war.wall.moving && start>120 && !hero.dead && hero.p.z-WarField::CZ<31;
    war.reset();
    for (int k=0;k<40;++k) {
      const auto q=bloodCall<grid_quarry_panel>(k);
      W.near(WarField::CX+q.x,WarField::CZ+q.z,.1f,[&](int,const Solid &s){
        if (s.panel==k+1 && s.cx==WarField::CX+q.x && s.cz==WarField::CZ+q.z && s.ya==PIT_Y+q.high) ++restored;
        return false;
      });
    }
    for (int id=0;id<int(W.cell.size());++id) for(int i:W.cell[id]) {
      const auto &s=W.sol[i];
      if (!s.panel) continue;
      const auto r=s.reach();
      if (id%W.GX<W.cx(s.cx-r.x-W.PAD) || id%W.GX>W.cx(s.cx+r.x+W.PAD) ||
          id/W.GX<W.cz(s.cz-r.y-W.PAD) || id/W.GX>W.cz(s.cz+r.y+W.PAD)) ++stale;
    }
    fprintf(stderr,"rubble rays %d/%d, restored %d/40, stale %d\n",hits,debris,restored,stale);
    ok=ok && depth(opening)<2 && !war.wall.loose && debris>0 && hits==debris && restored==40 && !stale;
    fprintf(stderr,"%s breach frame %d, peak %d, ray %.2f -> %.2f, end %.2f, reset %.2f\n",ok?"ok":"FAIL",start,peak,before,after,end,depth(opening));
    return ok?0:3;
  }
  if (fight) {
    // Settles in one round, then a new one begins as from the menu. From there only keys and view: no health, no shot and no enemy is given.
    quick=true; TestRide::quarryEnter(); step(int(TestRide::trial().warm*60));
    quick=false; TestRide::quarryEnter();
    TestRide::Duel duel;
    std::vector<uint8_t> pixels(clip?size_t(w)*h*4:0);
    // shots, contacts: the game's own events of the frame a round left the gun and struck a man. notes: the marker lit up without either, for one who bled to death.
    int fired=0, shots=0, contacts=0, late=0, notes=0, reloads=0, took=0, kills=0, first=-1, answer=-1, pics=0, whole=0, rival=-1, rivalId=-1, rivalHits=0, rivalShots=0;
    int startled=-1,hidden=-1,returned=-1;
    bool was=false;
    float nearest=1e9f, met=0, harm=0;
    std::vector<float> health(LAW_N);
    std::vector<uint8_t> lying(LAW_N);
    auto pic=[&](const char *n) { if (!clip) png(dir+fmt("/fight%d-%s.png",pics++,n)); };
    pic("start");
    float room=1e9f;  // the nearest man before the muzzle as the round begins
    for (const Actor &n : police.a) if (n.on && !n.out && dot(norm(flat(n.p-hero.p)),yawDir(mcam.yaw))>.8f) room=std::min(room,len(flat(n.p-hero.p)));
    int entrance=-1,inside=-1,exitAt=-1,duelAt=-1,secured=-1;
    // Who stands on the lane: the game's own rule, asked for one man at a time. side alone is 0 for a contested lane as well.
    struct Lane {
      int left=-1, empty=-1, alone=0, wrong=0;  // left: the player is out for good. empty: from here on nobody was there, for half a second at least
      bool mine=false;
      float control=0, from=0, to=0;
      std::string who="?";
      void look(int i,bool taken) {
        auto stands=[](vec3 p,int team) {
          gridlock_QuarryPoint q{};
          bloodCall<grid_quarry_presence>(&q,p.x-WarField::CX,p.y-PIT_Y,p.z-WarField::CZ,team);
          return q.blue || q.red;
        };
        const auto &p=war.point;
        mine=!hero.dead && hero.mode==PM_FOOT && stands(hero.p,1);
        int n[3]={0,mine,0};
        std::string now=mine ? " player" : "";
        for (const Actor &q : police.a) if (q.on && q.team && !q.out && q.rag<0 && stands(q.p,q.team)) n[q.team]++, now+=fmt(" %s %d",q.team==1 ? "ally" : "enemy",q.id);
        const bool contested=n[1] && n[2];
        wrong+=p.contested!=contested || p.side!=(contested ? 0 : n[1] ? 1 : n[2] ? 2 : 0);
        if (now!=who) who=now, fprintf(stderr,"%.2fs on the lane:%s, side %d contested %d control %.2f\n",i/60.f,now.empty() ? " nobody" : now.c_str(),p.side,p.contested,p.progress);
        if (mine || !taken) left=-1;
        else if (left<0) left=i;
        const bool fades=left>=0 && !n[1] && !n[2] && !p.side && !p.contested && p.progress>0 && p.progress<control;
        if (empty<0) {
          if (fades && !alone++) from=control;
          if (!fades) alone=0;
          if (alone==30) empty=i-29, to=p.progress;
        }
        control=p.progress;
      }
    } lane;
    bool own=false;  // taken with the player on it
    for (int i=0;i<(millRun ? 2400 : 1200);i++) {
      const float t=i/60.f;
      for (int k=0;k<LAW_N;k++) health[k]=police.a[k].hp, lying[k]=police.a[k].out || police.a[k].rag>=0;
      bool d[K_COUNT]={};
      duel.keys(t,1/60.f,d,pressure,millRun);
      const int see=duel.see;
      const vec3 e=duel.e;
      for (int k : {K_UP,K_AIM,K_FIRE,K_RESET}) hold_(k,d[k]);
      if (see>=0) nearest=std::min(nearest,len(e));
      if (see>=0 && answer<0) {  // in full figure, feet and all, before he fires
        const vec3 shin=police.a[see].p+vec3{0,.4f,0}-player.camEye;
        whole+=police.a[see].crouch<.3f && W.sight(player.camEye,norm(shin),len(shin),true)>=len(shin)-.02f;
      }
      if (see>=0 && first<0) first=i, rival=see, rivalId=police.a[see].id, met=len(e), fprintf(stderr,"%.2fs sees an enemy at %.1f m, crouch %.2f aim %.2f\n",t,met,police.a[see].crouch,police.a[see].aim);
      const int mag=fps.mag[WP_SMG], his=rival<0 ? 0 : police.a[rival].shots;
      const bool busy=fps.reloadT>0;
      const float hp=hero.hp, armour=hero.armor;
      const float mark=fps.hitT, dead=fps.killT;
      const auto before=gTime;
      step(1);
      if (fps.mag[WP_SMG]<mag) fired+=mag-fps.mag[WP_SMG];
      // Slots are reused when reinforcements arrive. A replacement's
      // return fire cannot count as a reply by the first sentry.
      if (rival>=0 && police.a[rival].id!=rivalId) rival=-1;
      if (pressure && rival>=0 && !police.a[rival].out) {
        const auto &m=gMen[rival];
        const auto &n=police.a[rival];
        if (startled<0 && m.rally>0 && !rivalHits && n.hp==health[rival]) startled=i,pic("pressure");
        if (startled>=0 && hidden<0 && !rivalHits && n.crouch>.85f && n.aim<.5f && m.alarm>0) hidden=i,pic("cover");
        if (hidden>=0 && returned<0 && m.alarm<=0 && n.crouch<.4f) returned=i,pic("return");
      }
      // A kill holds the clock for a moment: a frame has two ticks, one or none, and only their events are new.
      const int ticks=int(lround((gTime-before)/DT));
      if (ticks>2) { fprintf(stderr,"%d ticks in one frame: events are lost\n",ticks); return 4; }
      bool struck=false, left_=false;
      for (auto *l : {&gEvents.last,&gEvents.now}) if (ticks>(l==&gEvents.last ? 1 : 0)) for (const Event &v : *l) {
        if (v.by!=DR_PLAYER) continue;
        if (v.type==EV_SHOT) shots++, left_=true;
        if (v.type!=EV_PED_HIT || v.who<NPC_N) continue;
        const int k=v.who-NPC_N;
        const Actor &n=police.a[k];
        const float loss=health[k]-std::max(0.f,n.hp);
        struck=true, contacts++, harm+=loss, late+=lying[k];
        if (k==rival) rivalHits++;
        fprintf(stderr,"%.2fs round %d strikes man %d (side %d) at %.1f m: %.2f of %.2f%s\n",t,shots,k,n.team,len(n.p-player.camEye),loss,health[k],n.out ? ", he falls" : n.rag>=0 ? ", he goes down" : "");
        health[k]=std::max(0.f,n.hp);
        if (contacts==1) pic("hit");
      }
      if (fps.hitT<mark && !struck) notes++, fprintf(stderr,"%.2fs the marker lights up without a round%s\n",t,left_ ? " striking" : "");
      if (fps.killT<dead) kills++;
      if (rival>=0) rivalShots+=std::max(0,police.a[rival].shots-his);
      if (hero.hp+hero.armor<hp+armour-1e-4f && !took++) {
        fprintf(stderr,"%.2fs first hit taken: health %.2f armour %.2f\n",t,hero.hp,hero.armor);
        pic("bearing");
      }
      if (rival>=0 && answer<0 && police.a[rival].shots>his) answer=i, fprintf(stderr,"%.2fs the enemy fires, %.2f s after he was seen\n",t,(i-first)/60.f), pic("exchange");
      if (i==60) {
        pic("wait");
        float head=0; int waits=0;  // as drawn, not as reckoned
        for (int k=0;k<LAW_N;k++) {
          const Actor &n=police.a[k];
          if (!n.on || n.team!=2 || gMen[k].id!=n.id || !gMen[k].waiting) continue;
          waits++, head=std::max(head,npcSkel(game.shown.npc[NPC_N+k],n.look,game.shown).j[J_HEAD].y-n.p.y);
        }
        check("those who lie in wait kneel behind their bags", waits>0 && head<1.25f, fmt("%d, head at %.2f m",waits,head));
      }
      if (first>=0 && i==first+42) pic("contact");
      if (fps.reloadT>0 && !busy) reloads++, fprintf(stderr,"%.2fs changes the magazine at %d\n",t,fps.mag[WP_SMG]);
      if (fps.reloadT>0 && fps.reloadU()>.45f && !was) was=true, pic("reload");
      if (i%60==0) fprintf(stderr,"%.0fs pos %.1f %.1f enemy %s %.1f m mag %d reserve %d health %.2f armour %.2f\n",t,hero.p.x-WarField::CX,hero.p.z-WarField::CZ,see<0?"-":"seen",see<0?0:len(e),fps.mag[WP_SMG],fps.reserve(WP_SMG),hero.hp,hero.armor);
      if (i%240==0) {
        for (const Actor &n : police.a) if (n.on && !n.out && n.team==2) fprintf(stderr,"  %.0f,%.0f%s",n.p.x-WarField::CX,n.p.z-WarField::CZ,n.foe==Actor::HERO ? "!" : n.rag>=0 ? " down" : "");
        fprintf(stderr,"  <- enemies\n");
      }
      if (millRun) {
        const float x=hero.p.x-WarField::CX,z=hero.p.z-WarField::CZ;
        if (entrance<0 && z<4 && z>3 && x>20 && x<24) entrance=i,pic("entered");
        if (entrance>=0 && inside<0 && z< -1 && x>15 && x<27) inside=i,pic("inside");
        if (inside>=0 && exitAt<0 && z< -6.5f && x>20 && x<24) exitAt=i,pic("outside");
        if (duelAt<0 && see>=0 && z<10 && len(e)<15) duelAt=i,pic("encounter");
        if (ticks) lane.look(i,secured>=0);
        if (entrance>=0 && secured<0 && war.point.progress>=1 && war.point.side==1) secured=i,own=lane.mine,pic("secured");
        if (i>=1200 && i%180==0) pic("route");
      }
      const bool record=!millRun || i>=1200;
      if (!track.tick(record)) return 4;
      if (record && clip && i%2==0) {
        glBindFramebuffer(GL_FRAMEBUFFER,fb);
        glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());
        if (!send(pixels)) { fprintf(stderr,"%s: the reader has gone at frame %d\n",only.c_str(),i); return 4; }
      }
      if (hero.dead) { fprintf(stderr,"%.2fs he falls\n",t); break; }
    }
    pic("end");
    if (millRun) {
      check("walked through both mill gates in order",entrance>=0 && inside>entrance && exitAt>inside,
            fmt("frames %d/%d/%d, nearby opponent %d, mark %d",entrance,inside,exitAt,duelAt,duel.run.mark));
    }
    check("nobody before the muzzle at the start", room>12, fmt("nearest %.1f m",room));
    check("an enemy close by within the first seconds", first>=60 && first<300 && met>=8 && met<=12, fmt("%.1f s, %.1f m",first/60.f,met));
    check("he shows himself in full figure before he fires", whole>=30, fmt("%.2f s",whole/60.f));
    check("he fires, but not at once", answer>=0 && answer-first>=60, answer<0 ? "never" : fmt("%.2f s",(answer-first)/60.f));
    check("both have fired and he was struck", rivalShots>0 && rivalHits>0, fmt("%d rounds of his, %d in him",rivalShots,rivalHits));
    check("every round is one shot of the game", shots==fired, fmt("%d events, %d from the magazine",shots,fired));
    check("hits are rounds that did harm", contacts>0 && contacts<=shots && harm>.1f, fmt("%d of %d, harm %.2f, %d killed, %d markers without a round, nearest %.1f m",contacts,shots,harm,kills,notes,nearest));
    check("nobody who lies there is shot at", late==0, fmt("%d",late));
    check("the magazine is changed", reloads>0, fmt("%d",reloads));
    check("he lives", !hero.dead, fmt("health %.2f armour %.2f, hit %d times",hero.hp,hero.armor,took));
    if (pressure) check("near misses make the unwounded soldier lower his weapon, seek cover and return",
                        startled>=0 && hidden>startled && returned>hidden,fmt("frames %d/%d/%d",startled,hidden,returned));
    if (millRun) {
      // Others may rightly hold the lane when the run is over. The battle goes on, he stands where he is, until they have moved on.
      for (int k : {K_UP,K_AIM,K_FIRE,K_RESET}) hold_(k,false);
      quick=true;
      int i=2400;
      for (;i<2400+120*60 && lane.empty<0 && secured>=0 && !hero.dead;i++) {
        const auto before=gTime;
        step(1);
        if (gTime!=before) lane.look(i,true);
      }
      quick=false;
      check("the lane is held by those who stand on it, in every frame",lane.wrong==0,fmt("%d differ",lane.wrong));
      check("met resistance, secured the lane then left it",duelAt>=0 && secured>duelAt && own && exitAt>=0 && lane.left>secured && lane.empty>=lane.left && !hero.dead,
            fmt("opponent %d captured %d by the player %d, he left %d, nobody there from %d, control %.2f to %.2f, watched to %d",duelAt,secured,own,lane.left,lane.empty,lane.from,lane.to,i));
    }
    return bad ? 2 : 0;
  }
  quick=true; TestRide::quarryEnter(); step(20);
  gDash.big.clear(); gDash.bigT=0;
  auto at=[](float x,float z){return War::on(WarField::CX+x,WarField::CZ+z);};
  auto startAt=[&](float x,float z,float yaw,float pitch){
    hero.hp=1; hero.armor=1; player.toFoot(at(x,z),yaw); mcam.yaw=yaw; mcam.pitch=pitch;
  };
  quick=false;
  if(stills) {
    startAt(6,42,-PI/2,.02f); step(20); png(dir+"/pit.png");
    startAt(5.2f,46,-1.43f,.0f); step(18); png(dir+"/works.png");
    startAt(-1,30,-1.21f,.04f); step(18); png(dir+"/shed.png");
    startAt(6,44,-1.39f,.04f); step(18); png(dir+"/spawn.png");
  }
  auto keys=[&](float p) {
    bool d[K_COUNT]={};
    TestRide::quarryKeys(p,d);
    for (int k : {K_UP,K_DOWN,K_LEFT,K_RIGHT,K_AIM,K_FIRE,K_RESET}) hold_(k,d[k]);
  };
  if(walk) {  // from here on as in the window: the same entrance, the same seconds to settle, then only keys
    TestRide::quarryEnter();
    const int warm=int(TestRide::trial().warm*60);
    for (int i=0;i<warm;i++) keys((i-warm)/60.f), step(1);
  } else {
    startAt(6,59,-PI/2,.04f); step(20);
    if(stills) png(dir+"/approach.png");
  }
  std::vector<double> times;
  std::vector<uint8_t> pixels(clip?size_t(w)*h*4:0);
  bool inside=false;
  float leap=0;
  int rounds=0;
  double start=ms();
  for(int i=0;i<1200;i++){
    if(walk) {
      keys(i/60.f);
      if(i%60==0) fprintf(stderr,"%.1fs pos %.1f %.1f mag %d\n",i/60.f,hero.p.x-WarField::CX,hero.p.z-WarField::CZ,fps.mag[WP_SMG]);
      if(!clip&&i%60==0) png(dir+fmt("/walk%02d.png",i/60));
    } else {
      hold_(K_AIM,(i>=205 && i<370)||(i>=700 && i<880));
      hold_(K_FIRE,(i>=236 && i<274)||(i>=731 && i<773));
      hold_(K_RESET,i==399||i==925);
    }
    hero.hp=1;
    const vec3 was=hero.p;
    const int mag=fps.mag[WP_SMG];
    auto last=ms();
    step(1);
    times.push_back(ms()-last);
    if (clip && !track.tick()) return 4;
    leap=std::max(leap,len(flat(hero.p-was)));
    rounds+=std::max(0,mag-fps.mag[WP_SMG]);
    const float x=hero.p.x-WarField::CX, z=hero.p.z-WarField::CZ;
    inside|=x>-4 && x<2 && z>27 && z<35;
    if(clip && i%2==0) {
      glBindFramebuffer(GL_FRAMEBUFFER,fb);
      glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());
      if(!send(pixels)) { fprintf(stderr,"quarryclip: the reader has gone at frame %d\n",i); return 4; }
    }
    if(stills && (i==223||i==241||i==436||i==517)) png(dir+fmt("/action%d.png",i));
  }
  double elapsed=ms()-start,slow=0,span=0;
  for(size_t i=0;i<times.size();i++){ span+=times[i]; if(i>=60) span-=times[i-60]; slow=std::max(span,slow); }
  std::sort(times.begin(),times.end());
  fprintf(stderr,"Preset %d, %d x %d scale %.2f. %.1f FPS median %.2f p95 %.2f p99 %.2f worst %.2f ms slowest 60 frames %.2f ms\n",front.quality,w,h,front.sceneScale(w)*R.scale,1200000/elapsed,times[600],times[1140],times[1188],times.back(),slow);
  if(walk) {
    const float x=hero.p.x-WarField::CX, z=hero.p.z-WarField::CZ;
    check("he walks all the way, never set down elsewhere", leap<.5f, fmt("%.2f m in a frame",leap));
    check("through the bay and out into the sun", inside && hypotf(x-7.8f,z-23.6f)<1.5f, fmt("ends at %.1f %.1f",x,z));
    fprintf(stderr,"%d rounds fired; a burst is held back while an ally stands in the way\n",rounds);
  }
  return bad ? 2 : 0;
}
