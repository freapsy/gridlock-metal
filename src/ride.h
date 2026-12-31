#pragma once
#include "pier_pixels.h"
// GRIDLOCK_RIDE=1: the real game in its real window plays half a minute by itself (walk, run, aim, fire, reload, rain at night), reports how evenly the
// pictures came and quits. Nothing is saved. GRIDLOCK_RIDE=/some/dir also writes ride.txt there. Included by game.h, before Window.
// GRIDLOCK_HOLD=80: stays in the afternoon and lasts that many seconds, long enough to read the battery's meter meanwhile.
struct TestRide {
  const char *on = getenv("GRIDLOCK_RIDE");
  // Save-free menu smoke test. Use GRIDLOCK_RIDE=/absolute/output and GRIDLOCK_WORLDS=1.
  const bool quarry = on && *on=='/' && getenv("GRIDLOCK_QUARRY_RIDE");
  const bool worlds = on && *on=='/' && getenv("GRIDLOCK_WORLDS");
  int worldFrame=0, measured=0;
  struct CabinSample { double ms; float cpu,gpu; };
  std::vector<CabinSample> cabinTrace;
  bool pier = getenv("GRIDLOCK_PIER_PREVIEW") && !strcmp(getenv("GRIDLOCK_PIER_PREVIEW"),"1");
  // Optional direct, save-free entrance to the furnished test cottage.
  const bool house = !pier && getenv("GRIDLOCK_HOUSE_PREVIEW") && !strcmp(getenv("GRIDLOCK_HOUSE_PREVIEW"),"1");
  // Normal play, Option launch and benchmarks all follow the same GPU
  // budget. Only explicit Pier capture modes may pin the 3-D resolution.
  const char *pixels = pier ? getenv("GRIDLOCK_PIER_PIXELS") : nullptr;
  bool fixed() const {
    if (quarry) return true;
    return pier && front.quality >= 2 && pixels && (!strcmp(pixels, "native") || !strcmp(pixels, "4k"));
  }
  float resolution(int w, int h, float adaptive) const {
    if (quarry) return front.sceneScale(w);
    if (!fixed()) return front.sceneScale(w) * adaptive;
    return pierSceneScale(w,h,front.quality,pixels);
  }
  const double hold = getenv("GRIDLOCK_HOLD") ? atof(getenv("GRIDLOCK_HOLD")) : 0;
  double t0 = 0, last = 0;
  std::vector<float> gap[2], cpu[2], gpu[2];
  int stage = -1, w = 0, h = 0;
  size_t covered = 0;  // pictures while the window could not be seen: then the game rests and the numbers say nothing
  bool over = false;
  // One entrance and one way for benchmark, stills and recording: the start of the infantry war as the menu gives it, on a dry afternoon that stands still.
  static gridlock_QuarryTrial trial() { return bloodCall<grid_quarry_trial>(getenv("GRIDLOCK_QUARRY_NIGHT")!=nullptr); }
  static void quarryEnter() {
    const auto q = trial();
    war.stop();
    war.start();
    fps.on = true, front.sky = 1;
    gEnv.hour = q.hour, gEnv.rate = 0, gEnv.rain = q.rain, gEnv.wet = q.wet, gEnv.fog = q.fog;
  }
  static void quarryKeys(float p, bool (&d)[K_COUNT]) {  // p: seconds since the walk began, below zero while everything settles
    hero.hp = 1, hero.armor = 1;
    const auto q = bloodCall<grid_quarry_route>(p, hero.p.x - WarField::CX, hero.p.z - WarField::CZ);
    mcam.yaw = q.yaw, mcam.pitch = q.pitch;
    d[K_UP] = q.forward, d[K_DOWN] = q.back, d[K_LEFT] = q.left, d[K_RIGHT] = q.right;
    d[K_AIM] = q.aim, d[K_RESET] = q.reload;
    bool friendly = false;  // one of his own side stands in the line of fire
    const vec3 way = fps.dir(q.yaw, q.pitch);
    const auto point = [](vec3 p) -> gridlock_HealthPoint { return {p.x, p.y, p.z}; };
    if (q.fire) {
      const auto eye = point(player.camEye), dir = point(way);
      const float reach = W.sight(player.camEye, way, q.sight, true);
      for (const auto &n : police.a) {
        if (!n.on || n.out || n.team != 1) continue;
        const auto feet = point(n.p);
        friendly |= bloodCall<grid_quarry_friend>(&eye, &dir, &feet, reach);
      }
    }
    d[K_FIRE] = q.fire && !friendly;
  }
  // The test fight, in the window (GRIDLOCK_QUARRY_RIDE=fight) and in tests/quarry.h alike: Blood decides, here the game is looked up and the keys are set.
  struct Duel {
    gridlock_QuarryRun run = bloodCall<grid_quarry_run>();
    int see = -1;  // the enemy he goes for
    vec3 e{};      // from the eye to what shows of him
    void keys(float t, float dt, bool (&d)[K_COUNT], bool pressure=false, bool mill=false, bool gallery=false) {
      const int foe = see;
      float best = bloodCall<grid_quarry_prey>(0, false, 0.f, false);
      see = -1, e = {};
      for (int k = 0; k < LAW_N; k++) {
        const Actor &n = police.a[k];
        if (!n.on) continue;
        const float score = bloodCall<grid_quarry_prey>(n.team, !n.out && n.rag < 0, len(n.p - player.camEye), k == foe);
        if (score >= best) continue;
        const vec3 to = player.chestOf(NPC_N + k) + vec3{0, bloodCall<grid_quarry_upper>(n.crouch), 0} - player.camEye;
        if (W.sight(player.camEye, norm(to), len(to), true) >= len(to) - .02f) best = score, see = k, e = to;  // as a bullet flies: W.clear looks through low cover
      }
      const vec3 way = fps.dir(mcam.yaw, mcam.pitch);
      const auto point = [](vec3 p) -> gridlock_HealthPoint { return {p.x, p.y, p.z}; };
      const auto eye = point(player.camEye), ray = point(way);
      bool friendly = false;
      for (const Actor &n : police.a)
        if (n.on && !n.out && n.team == 1) {
          const auto feet = point(n.p);
          friendly |= bloodCall<grid_quarry_friend>(&eye, &ray, &feet, see < 0 ? 60.f : len(e));
        }
      const gridlock_QuarryProbe q{t, dt, hero.p.x - WarField::CX, hero.p.z - WarField::CZ, mcam.yaw, mcam.pitch, e.x, e.y, e.z, way.x, way.y, way.z,
                                   fps.mag[WP_SMG], see >= 0, friendly, fps.reloadT > 0};
      const auto o = gallery ? bloodCall<grid_quarry_climb>(&run,&q) :
                     mill ? bloodCall<grid_quarry_push>(&run,&q) :
                     pressure ? bloodCall<grid_quarry_pressure_probe>(&run,&q) : bloodCall<grid_quarry_fight>(&run, &q);
      mcam.yaw = o.yaw, mcam.pitch = o.pitch;
      if (gallery) d[K_LEFT]=o.left, d[K_RIGHT]=o.right;
      d[K_UP] = o.forward, d[K_AIM] = o.aim, d[K_FIRE] = o.fire, d[K_RESET] = o.reload;
    }
  };
  // Sample each simulation tick once. A slow picture can contain more
  // ticks than the two event lists kept by the game.
  struct Tally {
    gridlock_QuarryProof q{};
    double since = 0;
    int lost = 0, sampled = 0;
    float firstAt = 0;
    bool busy = false;
    int struck[LAW_N] = {}, fell[LAW_N] = {};
    void observe() {
      sampled++;
      for (const Event &v : gEvents.now) {
        if (v.type == EV_SHOT && v.by == DR_PLAYER) q.shots++;
        if (v.type == EV_PED_HIT && v.by == DR_PLAYER && v.who >= NPC_N && v.who < NPC_N+LAW_N) {
          const int k = v.who - NPC_N;
          if (police.a[k].team == 2) struck[k] = police.a[k].id, q.hits++;
        }
        if (v.type == EV_SHOT && v.by == DR_GANG && v.who >= NPC_N && v.who < NPC_N+LAW_N && police.a[v.who - NPC_N].team == 2 && police.a[v.who - NPC_N].foe == Actor::HERO) q.answered++;
      }
      // A wounded soldier may fall after the hit tick and later stand up.
      // Count the transition once per identity, never a replacement in that slot.
      for (int k = 0; k < LAW_N; ++k) {
        const auto &n = police.a[k];
        if (n.on && struck[k] == n.id && fell[k] != n.id && (n.out || n.rag >= 0))
          fell[k] = n.id, ++q.falls;
      }
      if (fps.reloadT > 0 && !busy) q.reloads++;
      busy = fps.reloadT > 0;
    }
    void look(const Duel &duel, float t) {
      const int ticks = int(lround((gTime - since) / DT));
      since = gTime;
      lost += ticks != sampled;
      sampled = 0;
      if (q.met <= 0 && duel.see >= 0) q.met = len(duel.e), firstAt = t;
    }
  };
  static void blastKeys(float t,bool (&d)[K_COUNT]) {
    const auto q=bloodCall<grid_quarry_throw>(t,hero.p.x-WarField::CX,hero.p.z-WarField::CZ);
    mcam.yaw=q.yaw; mcam.pitch=q.pitch;
    d[K_THROW]=q.toss; d[K_UP]=q.walk;
  }
  const bool blast = quarry && !strcmp(getenv("GRIDLOCK_QUARRY_RIDE"), "blast");
  bool secured=false;
  const bool mill = quarry && !strcmp(getenv("GRIDLOCK_QUARRY_RIDE"), "mill");
  const bool climb = quarry && !strcmp(getenv("GRIDLOCK_QUARRY_RIDE"), "climb");
  const bool scope = quarry && !strcmp(getenv("GRIDLOCK_QUARRY_RIDE"), "scope");
  int scanShots=0,scanLevels=0,scanDial=0;
  const bool east = quarry && !strcmp(getenv("GRIDLOCK_QUARRY_RIDE"), "east");
  static void eastStart() {
    player.toFoot(War::on(WarField::CX+39,WarField::CZ-9),0);
    mcam.yaw=0; mcam.pitch=-.12f;
  }
  static bool eastKeys(float t) {
    const auto q=bloodCall<grid_quarry_east_run>(t,hero.p.x-WarField::CX,hero.p.z-WarField::CZ);
    mcam.yaw=q.yaw; mcam.pitch=q.pitch;
    return q.forward;
  }
  float climbed=0;
  const bool fight = mill || (quarry && !strcmp(getenv("GRIDLOCK_QUARRY_RIDE"), "fight"));
  Duel duel;
  Tally tally;
  std::vector<uint8_t> facing;  // an enemy was in sight in that picture
  void step(double now, float work, bool seen, int pw, int ph, Input &in, Held &held) {
    if(quarry) {
      w=pw; h=ph;
      // No screen readback or disk IO inside the timed interval.
      if(stage<0) {
        front.leave(); game.mode=Game::PLAY;
        quarryEnter();
        stage=0; last=0;
        return;
      }
      if(!t0) t0=now;
      const double t=now-t0;
      const double p=t-trial().warm;
      const float dt=std::min(.05f,float(now-last));
      if(p>0 && stage==0) {
        stage=1;
        // The round begins again where he stands, so that nobody has gone away or been shot while everything settled.
        if(fight || blast || climb || east || scope) war.start(), tally.since=gTime;
        if(scope) {
          player.toFoot(War::on(WarField::CX-16,WarField::CZ+65),-PI/2);
          scanShots=hero.ammo[WP_RIFLE];
        }
        if(east) eastStart();
        if(climb) {
          player.toFoot(War::on(WarField::CX+22,WarField::CZ-3.85f),-PI/2);
          mcam.yaw=-PI/2; mcam.pitch=-.02f;
        }
      } else if(stage==1) {
        covered+=!seen;
        cabinTrace.push_back({1000.*(now-last),work,R.gpuMs});
        facing.push_back(duel.see>=0);
        if(fight) tally.look(duel,float(p));
        if(mill && war.point.progress>=1 && war.point.side==1 && hero.p.z-WarField::CZ<3.8f) secured=true;
      }
      last=now;
      bool d[K_COUNT]={};
      if(scope && stage==1) {
        const auto q=bloodCall<grid_quarry_scan>(float(p));
        mcam.yaw=q.yaw; mcam.pitch=q.pitch;
        d[K_6]=q.rifle; d[K_CAM]=q.zoom; d[K_HORN]=q.range; d[K_AIM]=q.aim; d[K_FIRE]=q.shoot;
        if(fps.scoped() && player.aimW>.72f) scanLevels|=1<<fps.glass;
        if(fps.dial.zero>0) scanDial=1;
      }
      else if(east && stage==1) {
        climbed=std::max(climbed,hero.p.y-PIT_Y);
        d[K_UP]=eastKeys(float(p));
      }
      else if((climb || fight) && stage==1) duel.keys(float(p),dt,d,false,mill,climb);
      else if(blast) blastKeys(float(p),d);
      else quarryKeys(float(p),d);
      held.pad(d,in);
      if(p>trial().run*(mill?2:1)) {
        FILE *f=fopen((std::string(on)+"/frames.csv").c_str(),"w");
        if(!f) abort();
        fprintf(f,"frame,ms,cpu,gpu,foe\n");
        int i=0;
        for(auto &a:cabinTrace) { fprintf(f,"%d,%.4f,%.4f,%.4f,%d\n",i,a.ms,a.cpu,a.gpu,int(facing[i])); i++; }
        fclose(f);
        if(scope) fprintf(stderr,"Quarry scope %s shots %d zoom mask %d zero %d\n",
          !hero.dead && scanShots-hero.ammo[WP_RIFLE]==4 && scanLevels==7 && scanDial?"ok":"FAIL",scanShots-hero.ammo[WP_RIFLE],scanLevels,scanDial);
        if(blast) fprintf(stderr,"Quarry blast %s: %d loose, %d moving, %d left, health %.2f\n",war.wall.loose && !war.wall.moving && hero.p.z-WarField::CZ<31 && !hero.dead?"ok":"FAIL",war.wall.loose,war.wall.moving,hero.nades,hero.hp);
        const auto &q=tally.q;
        if(east) fprintf(stderr,"Quarry east %s crest %.2f end %.2f %.2f\n",!hero.dead && climbed>3.7f && hero.p.z>WarField::CZ+3 && hero.p.x<WarField::CX+55 ? "ok":"FAIL",climbed,hero.p.x-WarField::CX,hero.p.z-WarField::CZ);
        if(climb) fprintf(stderr,"Quarry climb %s end %.2f %.2f %.2f\n",!hero.dead && hero.p.y>PIT_Y+3.1f && hero.p.z>WarField::CZ-19 && hero.p.x<WarField::CX+29 ? "ok":"FAIL",hero.p.x-WarField::CX,hero.p.y-PIT_Y,hero.p.z-WarField::CZ);
        if(mill) fprintf(stderr,"Quarry mill %s: mark %d end %.2f %.2f held %d\n",secured && !hero.dead && duel.run.mark==8 && hero.p.z-WarField::CZ< -6.5f ? "ok" : "FAIL",duel.run.mark,hero.p.x-WarField::CX,hero.p.z-WarField::CZ,int(secured));
        if(fight) fprintf(stderr,"Quarry fight %s: enemy at %.1f s in %.1f m, %d shots, %d hits, %d fallen, %d shots at him, %d reloads, health %.2f armour %.2f, %d pictures with lost events\n",
          bloodCall<grid_quarry_fought>(&q) && !hero.dead && !tally.lost ? "ok" : "FAIL",tally.firstAt,q.met,q.shots,q.hits,q.falls,q.answered,q.reloads,hero.hp,hero.armor,tally.lost);
        fprintf(stderr,"Quarry render %dx%d in %dx%d grade %d infantry %d samples %d hidden %zu end %.2f %.2f\n",
          R.W,R.H,pw,ph,R.grade,int(pitInfantry()),i,covered,hero.p.x-WarField::CX,hero.p.z-WarField::CZ);
        over=true;  // no picture of the window: its drawable may be gone by now, the stills come from tests/quarry.h
      }
      return;
    }
    if(worlds) {
      w=pw; h=ph;
      held.none(in);
      in=Input();
      auto choose=[&](int id) {
        auto items=front.items();
        front.moved=front.click=false;
        for(int i=0;i<(int)items.size();i++) if(items[i].second==id) {
          front.sel=i;
          in.hit[K_OK]=true;
          return;
        }
        abort();
      };
      // Warm up both views. Keep capture readback and file IO outside the measured frames.
      if(cabinBench && worldFrame==194 && measured<=1080) {
        if(!gSmallBlock || !seen || !R.sunnyPlot || R.grade!=3) abort();
        if(measured>120) cabinTrace.push_back({1000.*(now-last),work,R.gpuMs});
        last=now;
        if(measured==1080) {
          FILE *f=fopen((std::string(on)+"/frames.csv").c_str(),"w");
          if(!f) abort();
          fprintf(f,"frame,ms,cpu,gpu\n");
          int i=0;
          for(auto &a:cabinTrace) fprintf(f,"%d,%.4f,%.4f,%.4f\n",i++,a.ms,a.cpu,a.gpu);
          fclose(f);
          fprintf(stderr,"Cabin %dx%d frames=%d\n",R.W,R.H,i);
          cabinFrame=240;
        } else cabinFrame=std::max(0,measured-120)%480;
        ++measured;
        return;
      }
      if(cabinBench && worldFrame==194 && measured>=1081 && measured<=1083) {
        shot(measured==1081?"porch.ppm":measured==1082?"glass.ppm":"planter.ppm");
        cabinFrame=measured==1081?481:measured==1082?482:-1;
        ++measured;
        return;
      }
      if(++worldFrame==105) {
        shot("menu.ppm");
        for (auto item:front.items()) if (item.second==19) abort();
      }
      if(worldFrame==119) choose(18);
      if(worldFrame==195) {
        int n=0,c=0;
        for(auto &a:life.npc) if(a.on) n++;
        for(auto &a:cars.v) if(a.on && Hamlet::inside(a.p.x,a.p.z)) { c++; if(a.kind!=VK_MUSCLE) abort(); }
        fprintf(stderr,"Sunny plot: block=%d plot=%d field=%d NPC=%d Bandit=%d player %.2f %.2f %.2f\n",
          int(gBlock.load()),int(gSmallBlock.load()),int(R.sunnyPlot),n,c,hero.p.x,hero.p.y,hero.p.z);
        if(!gSmallBlock || !R.sunnyPlot || R.blockLight || c!=1 || n!=1) abort();
        shot("plot.ppm");
        fps.on=true;
        float x=Hamlet::CX-2.8f,z=Hamlet::CZ+1;
        player.toFoot({x,terrainY(x,z)+.02f,z},.87f);
        cam.yaw=mcam.yaw=.87f;
        mcam.pitch=-.06f;
      }
      if(worldFrame==240) {
        shot("walk.ppm");
        const vec3 o=Hamlet::origin(Hamlet::HOUSE[Cottage::HOUSE]);
        player.toFoot(o+vec3{2,.02f,1.8f},.6f);
        cam.yaw=mcam.yaw=.6f;
        mcam.pitch=.08f;
      }
      if(worldFrame==288) {
        shot("cottage.ppm");
        cabinAngle=0;
      }
      if(worldFrame>288 && worldFrame<=336 && (worldFrame-288)%6==0) {
        const char *names[]={"front.ppm","front-right.ppm","right.ppm","rear-right.ppm","rear.ppm","rear-left.ppm","left.ppm","front-left.ppm"};
        shot(names[cabinAngle++]);
      }
      if(worldFrame==336) {
        cabinAngle=-1;
        block.stop();
      }
      if(worldFrame==353) {
        if(R.sunnyPlot || gBlock || gSmallBlock) abort();
        block.start();
      }
      if(worldFrame==388) {
        if(!gBlock || gSmallBlock || !R.blockLight) abort();
        shot("original.ppm");
        fprintf(stderr,"Sunny return and original Test Block OK\n");
        over=true;
      }
      return;
    }
    if (house && stage<0) {
      stage=0;
      front.blockAt=true;
      front.leave();
      game.mode=Game::PLAY;
      const auto visit=bloodCall<grid_cottage_visit>();
      gEnv.hour=visit.hour;
      front.sky=1;
      gEnv.rain=gEnv.wet=gEnv.fog=0;
      const vec3 o=Hamlet::origin(Hamlet::HOUSE[Cottage::HOUSE]);
      player.toFoot(vec3{o.x,NJ_Y,o.z}+Cottage::host(visit.position),visit.yaw);
      fps.on=true;
      cam.yaw=mcam.yaw=visit.yaw;
      mcam.pitch=visit.pitch;
    }
    // Optional playable visit. Both the interactive launcher and the automated
    // window test stream the same pier and use ordinary NPC population.
    if (pier) {
      if (stage<0) {
        stage=0;
        front.leave();
        game.mode=Game::PLAY;
        gEnv.hour=15; gEnv.rate=0; front.sky=1; gEnv.rain=gEnv.wet=0;
        const vec3 at{-471.5f,CURB,-288.f};
        W.stream(at,{0,0,-1},true);
        fps.on=true;
        player.toFoot(at,-PI*.5f);
        cam.yaw=mcam.yaw=-PI*.5f;
        mcam.pitch=0;
      }
      if (!on) return;
    }
    if (!on || over) return;
    if (!t0) t0 = last = now;
    const double t = now - t0;
    w = pw, h = ph;
    const int k = t > 3 && t < (hold > 0 ? hold : 14) ? 0 : hold <= 0 && t > 16 && t < 27 ? 1 : -1;
    covered += k >= 0 && !seen;
    if (k >= 0) gap[k].push_back((float)(now - last) * 1000), cpu[k].push_back(work), gpu[k].push_back(R.gpuMs);
    last = now;
    if (house) {
      if (t>4 && stage==0) {
        if (*on=='/') shot("house.ppm");
        stage=1;
      }
      if (t>8) {
        fprintf(stderr,"House preview: block %d, frames %zu, window %d x %d\n",int(gBlock.load()),gap[0].size(),w,h);
        report();
        over=true;
      }
      return;
    }
    if (pier) {
      if(t>3.5 && stage==0){
        int count=0;
        for(const auto &n:life.npc) if(n.on && n.look.fem && n.look.suit==Bodies::SU_PIER) {
          ++count;
          fprintf(stderr,"Pier visitor %.2f %.2f %.2f, distance %.2f m\n",n.p.x,n.p.y,n.p.z,len(n.p-hero.p));
        }
        fprintf(stderr,"Pier window count %d\n",count);
        if(*on=='/') shot("pier.ppm");
        stage=1;
      }
      if(t>8.) {
        const auto &frames=gap[0];
        const float worst=frames.empty()?0.f:*std::max_element(frames.begin(),frames.end());
        fprintf(stderr,"Pier sample %zu frames, longest %.1f ms, window %d x %d\n",frames.size(),worst,w,h);
        report();
        over=true;
      }
      return;
    }
    bool d[K_COUNT] = {};
    auto once = [&](int s, double at, const std::function<void()> &f) {
      if (stage < s && t >= at && !(hold > 0 && s > 5)) stage = s, f();
    };
    once(0, .3, [&] { front.leave(), hero.equipStarterKit(), game.mode = Game::PLAY; });  // not through the menu: the pointer may lie on "quit"
    once(1, 1, [&] {
      player.toFoot({-60, 0, -1}, 0), mcam.yaw = 0, mcam.pitch = 0;
      gEnv.hour = 15, gEnv.rate = 0, front.sky = 1, hero.ammo[WP_SMG] = 300, hero.ammo[WP_PISTOL] = 99;
    });
    once(2, 1.5, [&] { in.hit[K_4] = true; });
    once(4, 9, [&] { in.hit[K_RESET] = true; });
    once(5, 11.5, [&] { in.hit[K_3] = true; });
    once(6, 14.2, [&] { gEnv.hour = 22, front.sky = 2, gEnv.rain = gEnv.wet = 1, in.hit[K_4] = true, mcam.yaw = 0; });
    once(8, 23, [&] { in.hit[K_RESET] = true; });
    if (*on == '/') once(3, 2.7, [&] { shot("day.ppm"); }), once(7, 15.4, [&] { shot("night.ppm"); });
    if (t > 1.5 && t < std::max(hold, 27.)) {
      d[K_UP] = true;
      d[K_MANUAL] = fmod(t, 6) < 2.5;
      d[K_AIM] = fmod(t, 6) > 4;
      d[K_FIRE] = fmod(t, 6) > 3.2 && fmod(t, 1.) < .6;
      in.mx += 26 * sinf((float)t * 1.3f) * .5f;
    }
    held.pad(d, in);
    if (t > std::max(hold, 27.) + .5) report(), over = true;
  }
  // What the window shows, as it goes to the screen.
  void shot(const char *name) {
    std::vector<unsigned char> px((size_t)w * h * 4);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
    if (FILE *f = fopen((std::string(on) + "/" + name).c_str(), "wb")) {
      fprintf(f, "P6 %d %d 255\n", w, h);
      for (int y = h - 1; y >= 0; y--)
        for (int x = 0; x < w; x++) fwrite(&px[((size_t)y * w + x) * 4], 1, 3, f);
      fclose(f);
    }
  }
  void report() {
    auto q = [](std::vector<float> v, double k) { return v.empty() ? 0.f : (std::sort(v.begin(), v.end()), v[(size_t)(k * (v.size() - 1))]); };
    std::string s;
    for (int k = 0; k < (pier || house ? 1 : 2); k++) {
      float sum = 0;
      for (float g : gap[k]) sum += g;
      s += fmt("%s %s  %d x %d  %.1f FPS  between pictures %.1f / %.1f / %.1f ms  CPU %.1f / %.1f  GPU %.1f / %.1f   (median / 95%% / 99%%)\n", gMetal ? "Metal " : "OpenGL",
               k ? "night rain" : "afternoon ", R.W, R.H, sum > 0 ? 1000 * gap[k].size() / sum : 0, q(gap[k], .5), q(gap[k], .95), q(gap[k], .99), q(cpu[k], .5), q(cpu[k], .95),
               q(gpu[k], .5), q(gpu[k], .95));
    }
    if (covered) s += fmt("NOT VALID: the window was covered during %d pictures\n", (int)covered);
    fputs(s.c_str(), stderr);
    if (*on == '/') Saves::write(on, "ride.txt", s);
  }
};
static TestRide testRide;
