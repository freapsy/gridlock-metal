#pragma once
#include "pier_pixels.h"
// GRIDLOCK_RIDE=1: the real game in its real window plays half a minute by itself (walk, run, aim, fire, reload, rain at night), reports how evenly the
// pictures came and quits. Nothing is saved. GRIDLOCK_RIDE=/some/dir also writes ride.txt there. Included by game.h, before Window.
// GRIDLOCK_HOLD=80: stays in the afternoon and lasts that many seconds, long enough to read the battery's meter meanwhile.
struct TestRide {
  const char *on = getenv("GRIDLOCK_RIDE");
  // Save-free menu smoke test. Use GRIDLOCK_RIDE=/absolute/output and GRIDLOCK_WORLDS=1.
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
    return pier && front.quality >= 2 && pixels && (!strcmp(pixels, "native") || !strcmp(pixels, "4k"));
  }
  float resolution(int w, int h, float adaptive) const {
    if (!fixed()) return front.sceneScale(w) * adaptive;
    return pierSceneScale(w,h,front.quality,pixels);
  }
  const double hold = getenv("GRIDLOCK_HOLD") ? atof(getenv("GRIDLOCK_HOLD")) : 0;
  double t0 = 0, last = 0;
  std::vector<float> gap[2], cpu[2], gpu[2];
  int stage = -1, w = 0, h = 0;
  size_t covered = 0;  // pictures while the window could not be seen: then the game rests and the numbers say nothing
  bool over = false;
  void step(double now, float work, bool seen, int pw, int ph, Input &in, Held &held) {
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
        choose(19);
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
