// ============================================================================
//  24. GAME LOOP + WINDOW
// ============================================================================

#include "facade.h"
struct CarPhoto : gridlock_FramePhoto {
  CarPhoto() : gridlock_FramePhoto{} { guides = true; zoom = 1; lens = 1; focal = 50; }
  void preset(const VehS &c, int n) {
    const vec3 nose = qrot(c.q, {1, 0, 0});
    bloodCall<grid_photo_preset>(static_cast<gridlock_FramePhoto *>(this), nose.x, nose.z, n);
  }
  View view(const VehS &c, int id, const Input &in, float dt) {
    const auto &s = VEH[c.kind];
    const vec3 nose = qrot(c.q, {1, 0, 0});
    const float radius = len(s.half);
    const gridlock_PhotoInput raw{nose.x, nose.z, in.mx, in.my, dt, radius, R.W, R.H, front.gain, front.invert};
    const auto optics = bloodCall<grid_photo_frame>(static_cast<gridlock_FramePhoto *>(this),
        &raw, in.down, K_COUNT, in.hit, K_COUNT);
    View v;
    v.at = c.p + qrot(c.q, {0, s.cy, 0}) + vec3{0, lift, 0};
    v.fov = optics.fov;
    vec3 d = yawDir(yaw) * cosf(pitch) + vec3{0, sinf(pitch), 0};
    const float target = optics.target;
    auto room = [&](vec3 dir) { return mcam.parked(v.at, dir, ModeCam::room(v.at, dir, target), id); };
    float dist = room(d);
    // A neighbouring car or wall can be closer than the subject's own roof.
    // Climb until the lens has room again, without changing the saved angle.
    for (float a = std::max(.15f, pitch + .15f); dist < radius + .2f && a < 1.54f; a += .2f) {
      vec3 u = yawDir(yaw) * cosf(a) + vec3{0, sinf(a), 0};
      float r = room(u);
      if (r > dist) d = u, dist = r;
    }
    v.eye = v.at + d * dist;
    v.focus = std::max(.25f, carRay(cars.v[id], v.eye, -d, dist));
    v.dof = optics.dof;
    return v;
  }
  void paint(const VehS &c, GLuint fb, int w, int h) const {
    if (!guides) return;
    ink.begin(fb, w, h);
    auto gold = Ink::C(Ink::CAB), white = Ink::C(Ink::PAPER), film = Ink::C(Ink::NIGHT, .85f);
    const float x = ink.W / 2, y = ink.H - 36;
    ink.box(22, 20, 198, 32, 4, film);
    ink.text(FN_CAPS, 16, 34, 36, gold, fmt("PHOTO   /   %d mm", focal));
    ink.text(FN_CAPS, 14, 208, 36, white, depth ? "SOFT" : "DEEP", 1);
    float tag = ink.width(FN_CAPS, 17, VEH[c.kind].name) + 24;
    ink.box(ink.W - tag - 22, 20, tag, 32, 4, film);
    ink.text(FN_CAPS, 17, ink.W - 34, 36, white, VEH[c.kind].name, 1);
    ink.box(x - 350, y - 19, 700, 38, 5, film);
    ink.text(FN_CAPS, 15, x, y, white,
             gPad ? "RS  Orbit     LS  Zoom     LT RT  Lift     X  Angle     A  Lens     Y  Focus     VIEW  Hide     B  Back"
                  : "MOUSE  Orbit     W S  Zoom     Q E  Lift     C  Angle     SPACE  Lens     R  Focus     TAB  Hide     ESC  Back",
             0);
    ink.flush();
  }
};

#include "delivery.h"
#include "street_flight.h"
void meadowInit(GLuint atlas,GLuint earth,int grade,bool uncapped,int gameSamples);
void meadowRelease();
// Upload the two CC0 dry_ground_rocks layers already used for GRIDLOCK soil.
// Resolve only these resources so the bundle need not contain any city data.
GLuint meadowSoil() {
  GLuint soil=0;
  glGenTextures(1,&soil);
  glBindTexture(GL_TEXTURE_2D_ARRAY,soil);
  const int n=2048;
  glTexImage3D(GL_TEXTURE_2D_ARRAY,0,GL_RGBA8,n,n,2,0,GL_RGBA,GL_UNSIGNED_BYTE,nullptr);
  for(int i=0;i<2;i++) {
    auto name=fmt("fine_%d",54+i);
    CFStringRef file=CFStringCreateWithCString(nullptr,name.c_str(),kCFStringEncodingUTF8);
    auto url=CFBundleCopyResourceURL(CFBundleGetMainBundle(),file,CFSTR("jpg"),nullptr);
    CFRelease(file);
    char path[PATH_MAX];
    auto source=assetPath((name+".jpg").c_str());
    if(url && CFURLGetFileSystemRepresentation(url,true,(UInt8 *)path,sizeof path)) source=path;
    if(url) CFRelease(url);
    if(access(source.c_str(),R_OK)) { fprintf(stderr,"Missing %s\n",source.c_str()); exit(2); }
    auto bytes=jpeg(source,n);
    glTexSubImage3D(GL_TEXTURE_2D_ARRAY,0,0,0,i,n,n,1,GL_RGBA,GL_UNSIGNED_BYTE,bytes.data());
  }
  glGenerateMipmap(GL_TEXTURE_2D_ARRAY);
  return soil;
}

// Save-free, fixed camera path, uncapped presentation only during the plot test.
static const bool cabinBench=getenv("GRIDLOCK_CABIN_BENCH") && getenv("GRIDLOCK_WORLDS") &&
    getenv("GRIDLOCK_RIDE") && *getenv("GRIDLOCK_RIDE")=='/';
static int cabinFrame=-1;
#ifndef GAME_TEST
static inline void observeQuarryTick();
#endif
struct Game {
#ifdef GAME_TEST
  bool deferTicks=false; // isolated test maps install their own spawn before the first tick
#endif
  GLuint plotSoil=0;
  int plotSamples=0;
  void sceneTerrain(){
    const int samples=gSmallBlock && gMetal ? R.samples : 0;
    if(samples==plotSamples) return;
    if(plotSamples) {
      meadowRelease();
      glDeleteTextures(1,&plotSoil);
      plotSoil=0;
    }
    if(samples) {
      plotSoil=meadowSoil();
      meadowInit(R.leaf,plotSoil,3,cabinBench,samples);
      R.meadowOrigin=vec3{Hamlet::CX,NJ_Y,Hamlet::CZ}-Hamlet::worldPoint(Hamlet::sample.shift);
    }
    R.sunnyPlot=samples!=0;
    R.cabinDirty=true;
    plotSamples=samples;
  }
  CarPhoto photo;
  StreetFlight flight;
  enum Mode { TITLE, PLAY, REPLAY, PAUSE } mode = TITLE;
  Input in;
  double acc = 0;
  Snap prev, cur, shown;
  std::function<void()> stage;  // tests put things of their own into the picture
  gridlock_FrameTape tape{};
  Moment clip;
  // show is called between the stages with the share of the work that is done, so that the window can say something meanwhile.
  void init(const std::function<void(float)> &show = [](float) {}) {
    ink.init();
    R.makeNoise();
    show(.1f);
    std::thread bodies([] {
      if (!gBodies.load()) fputs("GRIDLOCK: people.bin is missing\n", stderr), std::_Exit(1);  // nobody could be drawn
    });
    R.init(show);
    bodies.join();
    ui.init();
    show(.55f);
    W.init(show);
    chart.init();
    Kit().puddles();
    deli.build();
    {
      Mesh m;
      MB b(&m);
      buildBoard(b, Kit::tBoard);
      life.boardMesh.upload(m);
    }
#ifdef GAME_TEST
    // The isolated map loads its own tiles before the first tick. Avoid
    // allocating city collider slots that the CPU-only run never uses.
    if (!deferTicks)
#endif
      W.stream({-33, 0, -1}, {0, 0, 0}, true);
    show(.75f);
    cars.init();
    show(.85f);
    bikeArt.init();
    helmetArt.init();
    show(.9f);
    life.init();
    traffic.init();
    police.init();
    missions.init();
    show(.95f);
    snd.prepare();
    sk8.respawn({-33, 0, -1}, 0);
    sk8.fade = 1;
    sk8.animate();
#ifdef GAME_TEST
    if (deferTicks) return;
#endif
    for (int i = 0; i < 4; i++) tick(false);
    prev = cur;
    cam.snapTo(cur);
  }
  // One small thing of every kind in daylight, at night and in the rain, drawn behind the loading picture: the graphics driver finishes a shader when something
  // is first drawn with it, and nobody should meet that pause in the street.
  void warm(GLuint fb, int pw, int ph, float scale, const std::function<void(float)> &show = [](float) {}) {
    const Env sky = gEnv;
    const Puddle at = R.pud.empty() ? Puddle{-33, 0, 1, 1} : R.pud[0];
    View v;
    v.eye = {at.x - 5, 1.6f, at.z};
    v.at = {at.x, 1.4f, at.z};
    static const Mat mat[FM_N] = {M_CLOTH, M_ASPHALT, M_BRICK, M_SHOPWIN, M_GRASS, M_SIGN, M_PANE, M_RIVER, M_CARPAINT, M_PLAIN, M_WOOD, M_PERSON, M_PERSON};
    GpuMesh one[FM_N];
    for (int k = 0; k < 2 * FM_N; k++) {
      const int f = k % FM_N;
      Mesh m;
      MB b(&m);
      b.st = S(0x808080, mat[f]);
      b.quad({at.x, .3f, at.z - 1}, {at.x, .3f, at.z + 1}, {at.x, 2, at.z + 1}, {at.x, 2, at.z - 1});
      if (!one[f].vb) {
        if (f == FM_PIER || f == FM_FIBRE) {
          for (auto &point : m.v) {
            point.m[2] = f == FM_PIER ? 0 : 5;
            point.m[3] = f == FM_PIER ? 204 : 210;
          }
          one[f].upload(m, true);
        } else one[f].upload(m);
      }
      show((k + 1.f) / (2 * FM_N));
      R.resize(std::max(64, (int)(pw * scale)), std::max(64, (int)(ph * scale)));
      gEnv.hour = k < FM_N ? 16 : 21.5f;
      gEnv.rain = gEnv.wet = k < FM_N ? 0 : 1;
      R.insts.clear();
      R.lights.clear();
      R.statics.assign(1, &one[f]);
      R.glassy = R.statics;
      R.fades.assign(1, {&one[f], .25f + k % 4 * .25f, false});
      R.fades.push_back({&one[f], k % 4 * .25f, true});
      R.inst(&one[f], mat4());
      for (R.thin = 1; R.thin < 4; R.thin++) R.inst(&one[f], mat4());
      R.thin = 0;
      R.light(v.at, {1, 1, 1}, 30);
      R.parts.assign(3, PartV());
      R.dyn.upload(m, true);
      R.render(v, v.at, fb, pw, ph);
    }
    ui.begin(pw, ph);
    ui.rect(0, 0, 1, 1, {0, 0, 0, 1});
    ui.flush(fb, pw, ph);
    ink.begin(fb, pw, ph);
    ink.box(0, 0, 1, 1, 0, {0, 0, 0, 1});
    chart.render(Chart::Eye(), 9);
    for (auto &q : one) q.free();
    R.statics.clear();
    R.glassy.clear();
    R.fades.clear();
    R.insts.clear();
    gBodies.eye = v.eye;
    R.parts.clear();
    gEnv = sky;
    for (auto &c : R.cs) c = Renderer::Casc();
    R.roofAt = {1e9f, 0, 0};
    R.lastEye = {1e9f, 0, 0};
    for (bool &q : R.tqOn) q = false;
    R.setLevel(R.grade);  // as if nothing had happened
  }
  // A number that is none spreads to everything it touches. A car or a passer-by who has caught one is gone; the player is put back where he was well a moment
  // ago.
  static bool fine(vec3 p) { return fabsf(p.x) + fabsf(p.y) + fabsf(p.z) < 2e4f; }  // false for NaN as well
  void sane() {
    static vec3 well{-33, 0, -1};
    static int n = 0;
    bool lost = false;
    for (auto &c : cars.v)
      if (c.on && !(fine(c.p) && fine(c.v) && fine(c.w) && fabsf(c.q.x) + fabsf(c.q.y) + fabsf(c.q.z) + fabsf(c.q.w) < 9)) {
        lost |= hero.veh == c.id;
        cars.remove(c.id);
      }
    for (auto &q : life.npc)
      if (q.on && !(fine(q.p) && fine(q.v))) q.on = false;
    if (lost || !(fine(hero.p) && fine(hero.v) && fabsf(hero.yaw) < 1e4f) ||
        (hero.mode == PM_BOARD && !(fine(sk8.pos) && fine(sk8.vel) && fabsf(sk8.yaw) < 1e4f))) {
      player.toFoot(Player::freeNear(well, well.y + 1), 0);
    } else if (++n % 60 == 0 && hero.mode != PM_RAGDOLL)
      well = hero.p;
  }
  // Cars that were the traffic's, a job's, a lot's or a police unit's and are nobody's now. The traffic takes them away once they are out of sight; else every
  // one would stand about for ever in the place of another, and after hours of play the streets are empty.
  void nobodys() {
    static uint32_t had[VEH_MAX];
    static int n = 0;
    if (++n % 120) return;
    static_assert(DR_NONE == -1 && DR_PLAYER == 0 && DR_CIVIL == 1);
    gridlock_CityOwnersCar rows[VEH_MAX];
    for (size_t i = 0; i < std::size(cars.v); ++i) {
      const auto &c = cars.v[i];
      rows[i] = {c.id, c.gen, c.driver, c.on, c.on && traffic.slot[c.id] != 0};
    }

    // One scratch buffer, split into ownership claims and existing stray records.
    static std::vector<gridlock_CityOwnersRef> refs;
    refs.clear();
    refs.reserve(1 + std::size(police.u) + std::size(missions.car) + lots.held.size() + traffic.stray.size());
    refs.push_back({missions.gift.i, missions.gift.gen});
    for (const auto &q : police.u)
      if (q.on) refs.push_back({q.car, q.gen});
    for (const auto &q : missions.car) refs.push_back({q.i, q.gen});
    for (const auto &q : lots.held) refs.push_back({q.car, q.gen});
    const size_t owned = refs.size();
    for (const auto &q : traffic.stray) refs.push_back({q.car, q.gen});

    const gridlock_CityOwnersCtx ctx{hero.veh, player.target, DR_CIVIL};
    static gridlock_CityOwnersAction actions[VEH_MAX]{};
    const auto count = bloodCall<grid_city_owners>(rows, VEH_MAX, refs.data(), owned,
        refs.data() + owned, refs.size() - owned, &ctx, had, VEH_MAX, actions, VEH_MAX);
    // Adoption competes for free drivers, so finish each car in garage order.
    for (size_t k = 0; k < count; ++k) {
      const auto &a = actions[k];
      auto &c = cars.v[a.slot];
      c.mission = false;
      c.driver = a.driver;
      if (a.try_adopt) {
        if (traffic.adopt(a.id, true)) continue;
        c.in = VehCtl();
        c.in.brk = 1;
      }
      if (a.add_stray) traffic.stray.push_back({a.id, a.gen, gTime});
    }
  }
  // One 120 Hz step of the whole world.
  void tick(bool control) {
    Input none;
    if (gWheel.open) frameEdges(in, HitPhase::Wheel);
    Input still;
    if (gWheel.open) {
      still = in;
      for (int q : {K_FIRE, K_AIM, K_KICK, K_HEEL}) still.down[q] = false;
    }
    const Input &k = control && !missions.keys(in) ? gWheel.open ? still : in : none;

    static gridlock_Clock clock{0, 0, 17.1f, 0, 0};
    clock.time = gTime;
    clock.hour = gEnv.hour;
    clock.day = gDay;
    bloodCall<grid_clock>(&clock, gEnv.rate, gEnv.stopped || gSmallBlock, DT);
    gTime = clock.time;
    gEnv.hour = clock.hour;
    gDay = clock.day;
    chalTick();
    gSea = bloodCall<grid_sea>(gSea, gEnv.rain, DT);
    gEvents.flip();
    if (mode == PLAY) for (const Event &e : gEvents.last) {
      if (gBlock && e.type == EV_EXPLODE) block.blast(e.p, e.mag); else breakFront(e);
      if (gBlock && e.type == EV_CRASH && e.who >= 0 && cars.v[e.who].on) {
        Vehicle &c = cars.v[e.who];
        const vec3 d = norm(flat(e.p - c.p));
        if (block.ram(e.p, d, e.mag, c.s().mass)) c.v += d * (e.mag * .45f);  // the wall gave: it goes on through, slower
      }
    }
    gDash.blips.clear();
    hero.look = norm(hero.mode == PM_BOARD ? yawDir(cam.yaw) : fps.active() ? fps.dir(mcam.yaw, mcam.pitch) : yawDir(mcam.yaw) + vec3{0, -sinf(mcam.pitch), 0});
    if (fps.step(DT)) player.dropSmgMagazine();
    viewmodel.animateCases(DT);
    stuntStep(DT);
    player.lastPose=&cur;
    player.step(k, DT);
    player.bleedInCars(DT);
    if (hero.mode == PM_BOARD) {
      sk8.step(k);
      hero.p = sk8.pos;
      hero.v = sk8.vel;
      hero.yaw = sk8.yaw;
      if (sk8.towCan >= 0)
        gDash.hint("[E] Grab the bumper", .25f);
      else if (sk8.tow >= 0 && sk8.towT < 4)
        gDash.hint("[A] [D] Swing, [SPACE] jump, [E] let go", .25f);
    }
    vec3 home = hero.p;
    if (mode == TITLE) hero.p = front.focus;  // on the title the city lives where the camera flies
    if(!gSmallBlock) {
      traffic.step(DT, hero.p);
      lots.step(hero.p);
      if(gBlock) block.drive(DT);
    }
    police.step(DT);
    const vec3 priorPosition=hero.p, priorVelocity=hero.v;
    const uint32_t priorPlate=police.currentCar();
    cars.step(DT);
    player.shake=std::max(player.shake,cars.landingShake);
    life.medicStep(DT, police.aid.patient);
    int h = life.step(DT, hero.p, hero.v, hero.mode == PM_BOARD && sk8.st == SK_BAIL, player.camEye);
    flight.observe(DT,mode==PLAY && !apart());
    flight.before=priorPosition;
    flight.velocity=priorVelocity;
    flight.plate=priorPlate;
    if (h >= 0 && hero.mode == PM_BOARD) {
      sk8.bump(flat(life.npc[h].p - sk8.pos));
    }
    if (mode == TITLE)
      hero.p = home;
    else
      front.tally.step(DT);
    if (!apart()) {
      if (mode==PLAY) deli.step(DT,control);
      missions.step(DT);
      if (mode == PLAY) street.step(DT);
    }
    war.step(DT);
    block.step(DT);
    nobodys();
    sane();
    prev = cur;
    cur = Snap();
    cur.t = gTime;
    cur.hour = gEnv.hour;
    if (hero.mode == PM_BOARD) sk8.write(cur);
    player.write(cur);
    crafts.write(cur);
    cars.write(cur);
    life.write(cur);
    police.write(cur);
    if (mode==PLAY && !apart()) deli.write(cur);
    recd.push(cur);
    fx.step(cur, DT);
  }
  // Hands the audio thread everything that can be heard from the camera at this moment (45h_ears).
  void mix() {
    auto point = [](vec3 v) -> gridlock_FramePoint { return {v.x, v.y, v.z}; };
    const gridlock_FrameSound sound{mode, shown.mode, replay.on, photo.on,
        replay.cur < replay.shots.size() ? replay.shots[replay.cur].speed : 1.f, cam.yaw,
        point(replay.eye), point(replay.at), point(cam.eye), point(mcam.oldEye), point(mcam.oldAt)};
    const auto listener = bloodCall<grid_frame_listener>(&sound);
    ears.title = listener.title;
    ears.hear(shown, {listener.eye.x, listener.eye.y, listener.eye.z},
        {listener.forward.x, listener.forward.y, listener.forward.z},
        listener.replay, listener.muted, listener.speed,
        [](int i) { return voiceOf(life.npc[i].look, life.npc[i].id); });
  }
  float wantRep = 0;
  enum class TapeEvent : int { Stop, Started, Failed };
  void changeTape(TapeEvent event) {
    const auto next = bloodCall<grid_tape_transition>(&tape, mode, static_cast<int>(event),
        gTime, gEnv.hour, gEnv.rain, gEnv.wet, gEnv.fog);
    mode = static_cast<Mode>(next.mode);
    W.hold = next.hold;
    if (next.opened) snd.play(SX_TAPE, .8f);
    if (!next.restore) return;
    replay.on = false;
    gTime = tape.time;
    gEnv.hour = tape.hour;
    gEnv.rain = tape.rain;
    gEnv.wet = tape.wet;
    gEnv.fog = tape.fog;
    for (auto &q : R.rip) q.w = 0;
    fx.step(cur, 1e-4f);
    snd.play(SX_TAPE, .5f, 0, 1.2f);
    acc = 0;
    hud.t = 0;
  }
  void endReplay() { changeTape(TapeEvent::Stop); }
  void startReplay() {
    const auto source = bloodCall<grid_tape_source>(mode, hero.mode, sk8.st == SK_GROUND, sk8.st == SK_BAIL);
    if (!source.available) return;
    const int previous = clip.id;
    bool found = false;
    if (source.select_clip) {
      const Moment *b = moments.best();
      found = b != nullptr;
      clip = b ? *b : moments.ride();
    }
    const gridlock_FrameClip cut{mode, previous, clip.id, found, clip.trick, !clip.beat.empty(),
        clip.rec.t0, clip.beat.empty() ? 0L : clip.beat[0].t, replay.started};
    const auto cue = bloodCall<grid_tape_cue>(&tape, &cut);
    if (!cue.playable) return;
    W.hold = true;
    W.stream(recd.head(cue.first).pos, {0, 0, 0}, true);
    changeTape(replay.start(clip, tape.variant) ? TapeEvent::Started : TapeEvent::Failed);
  }

  void menu(float dt) {
    const gridlock_MenuScene scene{
        mode, hero.mode, photo.on, IFone::phone.active(), missions.talking(), places.busy(),
        gShopMenu, hero.dead, hero.busted,
        shown.mode == PM_CAR && shown.veh >= 0 && shown.veh_[shown.veh].kind >= 0};
    const auto entry = bloodCall<grid_menu_entry>(&scene, in.down, K_COUNT, in.hit, K_COUNT);
    if (entry.preset) photo = CarPhoto();
    photo.on = entry.photo;
    if (entry.preset) photo.preset(shown.veh_[shown.veh], 0);
    if (entry.clear) {
      frameEdges(in, HitPhase::Reset);
      in.mx = in.my = 0;
    }
    if (entry.stop) return;

    if (entry.zoom) fps.zoom(in, dt, player.aiming, gPad);
    IFone::phone.frame(in, dt, entry.allow_phone);
    if (IFone::phone.active()) return;
    front.apply(dt);
    if (entry.steer) {
      const bool resume = front.steer(in, dt) == Front::RESUME;
      const auto next = bloodCall<grid_menu_resume>(mode, resume);
      if (next.start) {
        front.leave();
        hero.equipStarterKit();
        acc = DT;
      }
      mode = static_cast<Mode>(next.mode);
      frameEdges(in, HitPhase::Reset);
      return;
    }
    const bool bikeAir = hero.mode == PM_BIKE && hero.veh >= 0 && gBikes[hero.veh].mode != BM_ROLL;
    const auto action = bloodCall<grid_menu_action>(
        mode, hero.mode, hero.dead, hero.busted, sk8.st == SK_GROUND, sk8.charging, bikeAir,
        cam.mode, mcam.mode, fps.on, hud.help, in.down, K_COUNT, in.hit, K_COUNT);
    if (action.map) {
      mode = static_cast<Mode>(action.mode);
      front.openMap(true);
      return;
    }
    if (action.music) snd.button();
    hud.help = action.help;
    fps.on = action.first;
    cam.mode = action.cam;
    mcam.mode = action.mcam;
    mode = static_cast<Mode>(action.mode);
    if (action.finish) {
      endReplay();
      in.down[K_OLLIE] = false;
      frameEdges(in, HitPhase::Reset);
    } else if (action.pause) front.openPause();
    else if (action.replay) startReplay();
    const auto retry = bloodCall<grid_menu_retry>(
        mode, action.request, wantRep, dt, hero.mode, sk8.st == SK_GROUND, sk8.landT);
    wantRep = retry.remaining;
    if (retry.start) startReplay();
  }
  // Advances the replay or the world by dt and returns the camera for this frame. The test harness calls this too.
  View advance(float dt, bool fixed = false) {
    View v;
    const Mode before = mode;
    menu(dt);
    auto route = [&] { return bloodCall<grid_frame_route>(before, mode, photo.on, dt); };
    auto flow = route();
    if (flow.photo) {
      v = photo.view(shown.veh_[shown.veh], shown.veh, in, dt);
      frameEdges(in, HitPhase::Reset);
      in.any = false;
      in.mx = in.my = 0;
      return v;
    }
    if (flow.playback) {
      float sdt = 0;
      if (!replay.step(dt, sdt)) {
        endReplay();
        flow = route();
      } else {
        shown = replay.snap;
        gTime = shown.t;
        gEnv.hour = shown.hour;
        const auto &x = recd.extra((long)replay.t);
        gEnv.rain = x.rain;
        gEnv.wet = x.wet;
        gEnv.fog = x.fog;
        W.stream(shown.pos, {0, 0, 0});
        fx.step(shown, sdt);
        v = replay.view();
      }
    }
    if (flow.world) {
      gWheel.step(in, dt, gridlock_MenuScene{
          mode, hero.mode, photo.on, IFone::phone.active(), missions.talking(), places.busy(),
          gShopMenu, hero.dead, hero.busted, hero.mode == PM_CAR});
      if (flow.look) {
        mcam.look(in.mx, in.my, front.gain, front.invert);
      }

      gridlock_Pace framePace{gPace.hold, gPace.slow, gPace.wheel};
      const auto plan = bloodCall<grid_advance_frame>(&framePace, acc, mode, flow.from_replay, dt, DT, fixed);
      gPace.hold = framePace.hold;
      gPace.slow = framePace.slow;
      acc = plan.steps[0];
      for (int tickIndex = 0; tickIndex < plan.ticks; ++tickIndex) {
        tick(mode == PLAY && !IFone::phone.active());
#ifndef GAME_TEST
        observeQuarryTick();
#endif
        acc = plan.steps[tickIndex + 1];
        frameEdges(in, HitPhase::Reset);
      }
      acc = plan.accumulator;
      mixSnap(shown, prev, cur, plan.blend);
      if (!front.shake) shown.shake = sk8.shake = 0;
      mcam.jolts = front.shake;
      if (mode != flow.mode) flow = route();
      const float cd = flow.camera_dt;
      if (shown.mode == PM_BOARD) {
        v = cam.update(shown, sk8, cd, flow.title);
        mcam.yaw = cam.yaw;
        mcam.init = true;
      } else {
        v = mcam.update(shown, cd);
        cam.yaw = mcam.yaw;
      }
      if (flow.title) v = front.fly(dt);
      if (flow.look) {
        missions.film(v);
        IFone::phone.lens(v,shown);
        saves.step(dt);
      }
    }
    const gridlock_FrameImage image{v.eye.x, v.eye.y, v.eye.z, v.at.x, v.at.y, v.at.z, v.fov,
        v.sat, v.fade, View{}.sat, View{}.fade};
    const auto finish = bloodCall<grid_frame_finish>(mode, gPace.wheel, &image);
    if (finish.reset) {
      cam = ChaseCam();
      mcam = ModeCam();
      cam.snapTo(cur);
      mcam.yaw = cam.yaw;
      v = View();
      v.at = hero.p + vec3{0, 1.2f, 0};
      v.eye = v.at + vec3{-3, 1, 0};
    }
    v.sat = finish.sat;
    v.fade = finish.fade;
    frameEdges(in, HitPhase::Tail, mode);
    in.any = false;
    in.mx = in.my = 0;
    if (finish.stream) W.stream(finish.use_focus ? front.focus : hero.p, hero.v);
    return v;
  }
  void frame(float dt, GLuint fb, int pw, int ph, float scale) {
    dt = std::min(dt, .05f);
    View v = advance(dt);
    mix();
    if(cabinFrame>=0 && gSmallBlock) {
      const vec3 base=Hamlet::origin(Hamlet::HOUSE[Cottage::HOUSE]);
      const float t=std::min(1.f,cabinFrame/480.f);
      if(t<=.5f) {
        v.eye=base+vec3{-1.6f+t*9.f,1.08f,-14.85f+t*18.f};
        v.at=base+vec3{4.68f-t*1.6f,2.4f,0.0f};
      } else {
        const float u=t-.5f;
        v.eye=base+vec3{2.9f+u*12.f,1.08f+.42f*u,-5.85f+.85f*sinf(u*6.28f)};
        v.at=base+vec3{3.88f+u*9.5f,2.4f-1.6f*u,-1.47f};
      }
      v.fov=1.02f;
      if(cabinFrame==481 || cabinFrame==482) {
        v.eye=base+(cabinFrame==481?vec3{7.3f,1.56f,-4.78f}:vec3{8.74f,1.28f,-3.22f});
        v.at=base+vec3{8.118f,cabinFrame==481?1.38f:1.04f,-1.89f};
        v.fov=cabinFrame==481?.81f:.72f;
      }
    }
    if(cabinAngle>=0 && gSmallBlock) {
      float a=cabinAngle*PI*.25f;
      v.at=Hamlet::origin(Hamlet::HOUSE[Cottage::HOUSE])+vec3{5.41f,3.28f,3.44f};
      // Keep the entire footprint in frame. Only the test turntable
      // cuts through nearby branches, the player's lens stays untouched.
      v.eye=v.at+vec3{-sinf(a)*24.f,1.22f,-cosf(a)*24.f};
      if(cabinAngle==3 || cabinAngle>=5) v.inspectionNear=14.75f;
      v.fov=.51f;
      // Developer-only outward views to rebake the cabin glass environment.
      if(getenv("GRIDLOCK_CABIN_PROBE") && getenv("GRIDLOCK_WORLDS")) {
        const vec3 look={-sinf(a),0.f,-cosf(a)};
        v.eye=Hamlet::origin(Hamlet::HOUSE[Cottage::HOUSE])+vec3{5.41f,3.55f,3.44f}+look*7.f;
        v.at=v.eye+look;
        v.inspectionNear=0.f;
        v.fov=PI*.5f;
      }
    }
    draw(v, dt, fb, pw, ph, scale, cabinAngle<0);
  }
  void draw(const View &v, float dt, GLuint fb, int pw, int ph, float scale, bool overlay = true) {
    R.resize(std::max(64, (int)(pw * scale)), std::max(64, (int)(ph * scale)));
    sceneTerrain();
    R.insts.clear();
    gBodies.eye = v.eye;
    R.lights.clear();
    gDetailPixel = 2 * tanf(v.fov * .5f) / R.detailHeight(pw, ph);
    gPixel = 2 * tanf(v.fov * .5f) / std::max(64.f, ph * scale);
    if (R.fr.sunT.x || R.fr.sunT.y) airlight.update(v.eye), rooms.update(v.eye);
    if(R.sunnyPlot) {
      R.statics.clear();
      R.glassy.clear();
      R.fades.clear();
    } else W.draw(v.eye, norm(v.at - v.eye));
    R.quarryLight=pitMode().light;
    R.blockLight=gBlock && !gSmallBlock;
    R.natureWater = gBlock && !gSmallBlock ? Hamlet::natureWater(v.eye,R.grade) : mesh_NatureWater{};
    if(!gSmallBlock) turf.draw(v.eye);
    lanternLights(v.eye);
    if (fps.bodycam==2 && fps.active() && fps.inside && mode==PLAY && shown.mode==PM_FOOT) {
      const vec3 d=norm(v.at-v.eye);
      const vec3 beam=fps.followBeam(d,dt,player.aimW);
      const vec3 source=v.eye+vec3{0,-.078f,0}+norm(cross(d,{0,1,0}))*.052f;
      R.light(source,{4.48f,4.37f,4.14f},15.f,beam,.950f,true);
      R.light(source,{.76f,.72f,.66f},7.5f,beam,.82f,true);
    } else fps.beam={};
    if(fps.active() && fps.inside && mode==PLAY && fps.restT<.069f && fps.lastGun==hero.weapon){
      const vec3 d=norm(v.at-v.eye);
      float hot=1.f-smooth(.008f,.069f,fps.restT);
      float radius=hero.weapon==WP_RPG?8.f:hero.weapon==WP_RIFLE || hero.weapon==WP_SHOTGUN || hero.weapon==WP_MG?5.4f:hero.weapon==WP_SMG?2.9f:3.6f;
      // Reflected light is broad and brief, independent of the narrow lamp.
      R.light(v.eye+d*.24f,vec3{2.1f,1.03f,.42f}*hot,radius);
    }
    static Mesh m;
    m.clear();
    MB b(&m);
    const Snap &s = shown;
    if(mode!=REPLAY) viewmodel.drawCases(b,v);
    Kit::westLive(b, v.eye);
    R.ghostOn = false;
    viewmodel.draw(s, v, mode == PLAY && !IFone::phone.active() && !missions.talking() && !places.busy(), dt, in.down[K_AIM]);
    player.draw(b, s, v, R.heldOn && viewmodel.stroke<1);
    if ((s.flags & SNF_BOARD) && (s.mode == PM_BOARD || (len(s.boardP - v.eye) > .62f && len(v.eye - s.sk.j[J_HEAD]) > .42f)))
      R.inst(&life.boardMesh, mTrans(s.boardP) * mQuat(s.boardQ));
    life.draw(b, s, v);
    police.draw(b, s, v);
    crafts.draw(b, s, v);
    war.draw(b, v);
    block.draw(v);
    pocks.draw(v);
    deli.draw(s,v);
    if (stage) stage();
    drawRiders(b, s, v);
    cars.draw(s, v);
    traffic.drawSignals(b, v.eye);
    harbor.draw(b, v);
    missions.draw(b, s, v);
    R.dyn.upload(m, true);
    fx.emitQuads(v);
    auto &hand = IFone::phone;
    if (hand.active()) {
      R.render(v, s.pos + vec3{0, .8f, 0}, hand.stage.prepare(pw, ph), pw, ph);
      hand.present(fb, pw, ph);
      return;
    }
    View wet = v;
    if (overlay && mode==PLAY && fps.scoped() && player.aimW>.72f)
      wet.optic=bloodCall<grid_quarry_optics>(player.aimW,fps.power);
    wet.under = v.eye.y - waterY(v.eye.x, v.eye.z);
    for (vec4 &q : R.wiper) q = {};
    if (mode == PLAY && s.mode == PM_CAR && s.veh >= 0 && mcam.mode == 3) {
      const Vehicle &c = cars.v[s.veh];
      const vec4 *a = R.wiperAt[c.kind];
      if (c.s().cls == VC_CAR && a[0].y > 0 && !((c.broken | c.loose) >> VP_GLASS_F & 1)) {
        R.wiper[0] = {a[0].x, a[0].y, a[0].z, a[1].z};
        R.wiper[1] = {c.wipe, c.wipe != 0 ? 1.22f + gEnv.rain * .83f : 0, -driverSide(c.kind) * wiperSpan(c.kind), 1};
        R.wiper[2] = {c.soakT, c.soakT < 6 ? c.soakK : 0, c.soakZ, a[0].w};
      }
    }
    R.render(wet, s.pos + vec3{0, .8f, 0}, fb, pw, ph);
    if (overlay && photo.on) photo.paint(s.veh_[s.veh], fb, pw, ph);
    else if (overlay) front.paint(mode == PLAY, mode == REPLAY, s, v, dt, fb, pw, ph);
  }
};
static Game game;

// ---- what the window needs besides Cocoa, kept apart so that it can be tried without one ----
// Everything that can be held down: key codes 0-127, then shift, control and the two mouse buttons.
enum { SRC_SHIFT = 128, SRC_CTRL, SRC_LEFT, SRC_RIGHT, SRC_N };
static_assert(K_UP == 0, "Blood input index: K_UP");
static_assert(K_DOWN == 1, "Blood input index: K_DOWN");
static_assert(K_LEFT == 2, "Blood input index: K_LEFT");
static_assert(K_RIGHT == 3, "Blood input index: K_RIGHT");
static_assert(K_OLLIE == 4, "Blood input index: K_OLLIE");
static_assert(K_KICK == 5, "Blood input index: K_KICK");
static_assert(K_HEEL == 6, "Blood input index: K_HEEL");
static_assert(K_SHOVE == 7, "Blood input index: K_SHOVE");
static_assert(K_TRE == 8, "Blood input index: K_TRE");
static_assert(K_HARD == 9, "Blood input index: K_HARD");
static_assert(K_IMP == 10, "Blood input index: K_IMP");
static_assert(K_INDY == 11, "Blood input index: K_INDY");
static_assert(K_METHOD == 12, "Blood input index: K_METHOD");
static_assert(K_MANUAL == 13, "Blood input index: K_MANUAL");
static_assert(K_REPLAY == 14, "Blood input index: K_REPLAY");
static_assert(K_CAM == 15, "Blood input index: K_CAM");
static_assert(K_RESET == 16, "Blood input index: K_RESET");
static_assert(K_MUSIC == 17, "Blood input index: K_MUSIC");
static_assert(K_PAUSE == 18, "Blood input index: K_PAUSE");
static_assert(K_FULL == 19, "Blood input index: K_FULL");
static_assert(K_HELP == 20, "Blood input index: K_HELP");
static_assert(K_ENTER == 21, "Blood input index: K_ENTER");
static_assert(K_BOARD == 22, "Blood input index: K_BOARD");
static_assert(K_HORN == 23, "Blood input index: K_HORN");
static_assert(K_ACT == 24, "Blood input index: K_ACT");
static_assert(K_Q == 25, "Blood input index: K_Q");
static_assert(K_X == 26, "Blood input index: K_X");
static_assert(K_V == 27, "Blood input index: K_V");
static_assert(K_T == 28, "Blood input index: K_T");
static_assert(K_1 == 29, "Blood input index: K_1");
static_assert(K_2 == 30, "Blood input index: K_2");
static_assert(K_3 == 31, "Blood input index: K_3");
static_assert(K_4 == 32, "Blood input index: K_4");
static_assert(K_6 == 33, "Blood input index: K_6");
static_assert(K_7 == 34, "Blood input index: K_7");
static_assert(K_8 == 35, "Blood input index: K_8");
static_assert(K_9 == 36, "Blood input index: K_9");
static_assert(K_5 == 37, "Blood input index: K_5");
static_assert(K_OK == 38, "Blood input index: K_OK");
static_assert(K_FIRE == 39, "Blood input index: K_FIRE");
static_assert(K_AIM == 40, "Blood input index: K_AIM");
static_assert(K_PHONE == 41, "Blood input index: K_PHONE");
static_assert(K_THROW == 42, "Blood input index: K_THROW");
static_assert(K_KEYS == 43, "Blood input index: K_KEYS");
static_assert(K_COUNT == 44, "Blood input index: K_COUNT");
static_assert(PB_A == 0, "Blood input index: PB_A");
static_assert(PB_B == 1, "Blood input index: PB_B");
static_assert(PB_X == 2, "Blood input index: PB_X");
static_assert(PB_Y == 3, "Blood input index: PB_Y");
static_assert(PB_LB == 4, "Blood input index: PB_LB");
static_assert(PB_RB == 5, "Blood input index: PB_RB");
static_assert(PB_L3 == 6, "Blood input index: PB_L3");
static_assert(PB_R3 == 7, "Blood input index: PB_R3");
static_assert(PB_UP == 8, "Blood input index: PB_UP");
static_assert(PB_DOWN == 9, "Blood input index: PB_DOWN");
static_assert(PB_LEFT == 10, "Blood input index: PB_LEFT");
static_assert(PB_RIGHT == 11, "Blood input index: PB_RIGHT");
static_assert(PB_VIEW == 12, "Blood input index: PB_VIEW");
static_assert(PB_MENU == 13, "Blood input index: PB_MENU");
static_assert(PB_N == 14, "Blood input index: PB_N");
static_assert(PM_FOOT == 0, "Blood input index: PM_FOOT");
static_assert(PM_BOARD == 1, "Blood input index: PM_BOARD");
static_assert(PM_CAR == 2, "Blood input index: PM_CAR");
static_assert(PM_BIKE == 3, "Blood input index: PM_BIKE");
static_assert(PM_RAGDOLL == 4, "Blood input index: PM_RAGDOLL");
static_assert(PM_SWIM == 5, "Blood input index: PM_SWIM");
static_assert(PM_CRAFT == 6, "Blood input index: PM_CRAFT");
static_assert(PM_ENTER == 7, "Blood input index: PM_ENTER");

static_assert(SRC_N == 132 && SRC_SHIFT == 128 && SRC_LEFT == 130);
static_assert(Game::TITLE == 0 && Game::PLAY == 1 && Game::REPLAY == 2 && Game::PAUSE == 3);
struct Held {
  bool on[SRC_N] = {}, typing[SRC_N] = {}, but[K_COUNT] = {};
  void set(int src, bool d, Input &in) {
    const auto event = bloodCall<grid_press>(src, d, IFone::takingKeys(), on, SRC_N, typing, SRC_N,
                                             but, K_COUNT, in.down, K_COUNT, in.hit, K_COUNT);
    in.any |= event.any;
    if (event.phone) IFone::key(event.phone, d);
  }
  void pad(const bool (&want)[K_COUNT], Input &in) {
    bloodCall<grid_pad_keys>(want, K_COUNT, but, K_COUNT, on, SRC_N, in.down, K_COUNT, in.hit, K_COUNT);
  }
  void none(Input &in) {
    IFone::release();
    memset(typing,0,sizeof typing);
    memset(on, 0, sizeof on);
    memset(but, 0, sizeof but);
    in.ax = in.ay = in.gas = in.brake = 0;
    memset(in.down, 0, sizeof in.down);
    frameEdges(in, HitPhase::Reset);
    in.mx = in.my = 0;
  }
};
#include "pad_play.h"
// The time between two pictures as the game should see it, and how often to show one. The clock is read at odd moments, but pictures appear on the beat of the
// screen, so a step close to a whole number of beats becomes one; what was cut off is paid back little by little, so the game never runs fast or slow. A screen
// with more than 90 beats a second gets a picture on every beat only while the work fits with room to spare: an even 60 looks better than a 120 that stumbles.

struct Pacer : gridlock_Display {
  Pacer() : gridlock_Display{} { hz = 60; each = 1; }
  void screen(double h) { bloodCall<grid_screen>(this, h); }
  float step(double t) { return bloodCall<grid_frame_time>(this, t); }
  void cost(float ms) { bloodCall<grid_frame_cost>(this, ms); }
  double wait(double t) { return bloodCall<grid_frame_wait>(this, t); }
  void shown(double a, double b) { bloodCall<grid_shown>(this, a, b); }
};

#ifndef GAME_TEST
#include "ride.h"
static inline void observeQuarryTick() {
  if(testRide.fight && testRide.stage==1 && !testRide.over) testRide.tally.observe();
}
// ---- Cocoa, spoken through the Objective-C runtime --------------------------
template <class Ret, class... A>
static Ret msg(id o, const char *s, A... a) {
  return ((Ret(*)(id, SEL, A...))objc_msgSend)(o, sel_registerName(s), a...);
}
static id cls(const char *n) { return (id)objc_getClass(n); }
static id nsstr(const char *s) { return msg<id>(cls("NSString"), "stringWithUTF8String:", s); }
static bool can(id o, const char *s) { return o && msg<signed char>(o, "respondsToSelector:", sel_registerName(s)); }
static CGRect msgRect(id o, const char *s) {
#if defined(__x86_64__)
  CGRect r;
  ((void (*)(CGRect *, id, SEL))objc_msgSend_stret)(&r, o, sel_registerName(s));
  return r;
#else
  return msg<CGRect>(o, s);
#endif
}
static CGRect toBacking(id v, CGRect a) {
#if defined(__x86_64__)
  CGRect r;
  ((void (*)(CGRect *, id, SEL, CGRect))objc_msgSend_stret)(&r, v, sel_registerName("convertRectToBacking:"), a);
  return r;
#else
  return msg<CGRect>(v, "convertRectToBacking:", a);
#endif
}
// What a program in a folder of its own keeps in a file: its name for the menu bar and the Dock, and that it is a game.
__attribute__((used, section("__TEXT,__info_plist"))) static const char INFO[] =
    R"(<?xml version="1.0" encoding="UTF-8"?><plist version="1.0"><dict><key>CFBundleName</key><string>Gridlock '02</string><key>CFBundleDisplayName</key><string>Gridlock '02</string><key>LSApplicationCategoryType</key><string>public.app-category.games</string><key>NSHighResolutionCapable</key><true/></dict></plist>)";
static double now() {
  static mach_timebase_info_data_t tb;
  if (!tb.denom) mach_timebase_info(&tb);
  return (double)mach_absolute_time() * tb.numer / tb.denom * 1e-9;
}


struct Window {
#include "meadow_host.inc"
  id app = nullptr, win = nullptr, view = nullptr, ctx = nullptr;
  Held held;
  Pacer pace;
  bool quit = false, ready = false, fresh = true, grabbed = false, busy = false, menus = true, turning = false;
  int pw = 1, ph = 1;
  float scale = 1, cost_ = 0;
  bool battery = false;
  double asked = 0;
  double hidden = 0, touched = 0;  // fresh: the picture's place on the screen has changed; busy: a picture is being made; turning: on the way to or from full
                                   // screen, when the system may take the keys away for a moment
  // Looking around with the mouse holds the pointer still and hides it. Both calls count, so each is made once.
  void grab(bool on) {
    if (on == grabbed) return;
    grabbed = on;
    CGAssociateMouseAndMouseCursorPosition(!on);
    if (on)
      CGDisplayHideCursor(kCGDirectMainDisplay);
    else
      CGDisplayShowCursor(kCGDirectMainDisplay);
  }
  bool full() const { return msg<unsigned long>(win, "styleMask") & (1UL << 14); }
  bool seen() const { return msg<unsigned long>(win, "occlusionState") & 2; }
  bool inside(CGPoint q, float edge) const {
    const CGSize b = msgRect(view, "bounds").size;
    return q.x >= edge && q.y >= edge && q.x < b.width - edge && q.y < b.height;
  }
  // The player has gone elsewhere: nothing stays pressed, the pointer is free and the street waits.
  void away() {
    if (sunnyActive) { meadowInput={}; grab(false); return; }
    if (testRide.on) return;
    held.none(game.in);
    front.press = false;
    if (turning) return;
    grab(false);
    if (bloodCall<grid_pause_away>(game.mode, ready)) {
      game.mode = Game::PAUSE;
      front.openPause();
    }
  }
  // The gas is W and CMD lies next to the handbrake: a shortcut that would end the game in the middle of it is asked for twice. The mouse, the Dock and a
  // logout are taken at their word.
  bool sure() {
    const id ev = msg<id>(app, "currentEvent");
    if (!ready || (game.mode != Game::PLAY && game.mode != Game::REPLAY) || !ev || msg<unsigned long>(ev, "type") != 10 ||
        now() - msg<double>(ev, "timestamp") > 1)
      return true;
    if (game.mode == Game::REPLAY) game.endReplay();
    away();
    front.sel = (int)front.items().size() - 1;
    front.asked = true;
    return false;
  }
  bool active() const { return msg<signed char>(app, "isActive"); }
  void come() {
    if (can(app, "activateIgnoringOtherApps:")) msg<void>(app, "activateIgnoringOtherApps:", (signed char)1);
  }
  void leave() {
    static bool done = false;
    if (done) return;
    done = true;
    war.stop(true), block.stop(true);
    saves.quit();
    grab(false);
    msg<void>(win, "orderOut:", (id) nullptr);
    snd.stop();
    W.shut();
  }  // may come from the end of main or from the menu, a logout, the Dock

  void open() {
    app = msg<id>(cls("NSApplication"), "sharedApplication");
    msg<signed char>(app, "setActivationPolicy:", (long)0);
    msg<void>(cls("NSWindow"), "setAllowsAutomaticWindowTabbing:", (signed char)0);
    menuBar();
    Class dc = objc_allocateClassPair(objc_getClass("NSObject"), "GridlockDelegate", 0);
    auto add = [&](const char *s, IMP f, const char *t) { class_addMethod(dc, sel_registerName(s), f, t); };
    add("windowShouldClose:", (IMP)onClose, "c@:@");
    add("windowDidResignKey:", (IMP)onAway, "v@:@");
    add("applicationDidResignActive:", (IMP)onAway, "v@:@");
    for (const char *s : {"windowDidResize:", "windowDidMove:", "windowDidChangeScreen:", "windowDidChangeBackingProperties:", "windowDidEnterFullScreen:",
                          "windowDidExitFullScreen:", "windowDidFailToEnterFullScreen:", "windowDidFailToExitFullScreen:", "windowDidDeminiaturize:",
                          "applicationDidChangeScreenParameters:"})
      add(s, (IMP)onPlace, "v@:@");
    add("windowWillEnterFullScreen:", (IMP)onTurn, "v@:@");
    add("windowWillExitFullScreen:", (IMP)onTurn, "v@:@");
    add("applicationShouldTerminate:", (IMP)onTerminate, "Q@:@");
    add("applicationSupportsSecureRestorableState:", (IMP)onYes, "c@:@");
    objc_registerClassPair(dc);
    id del = msg<id>((id)dc, "new");
    msg<void>(app, "setDelegate:", del);
    id main = msg<id>(cls("NSScreen"), "mainScreen");
    CGRect scr = main ? msgRect(main, "visibleFrame") : CGRectMake(0, 0, 1280, 800);
    double w = std::min(1440.0, scr.size.width * .92), h = std::min(w * .5625, scr.size.height * .9);
    w = h / .5625;
    win = msg<id>(msg<id>(cls("NSWindow"), "alloc"), "initWithContentRect:styleMask:backing:defer:", CGRectMake(0, 0, w, h), (unsigned long)(1 | 2 | 4 | 8),
                  (unsigned long)2, (signed char)0);
    msg<void>(win, "setTitle:", nsstr("GRIDLOCK Blood"));
    msg<void>(win, "center");
    msg<void>(win, "setReleasedWhenClosed:", (signed char)0);
    msg<void>(win, "setCollectionBehavior:", (unsigned long)(1 << 7));
    msg<void>(win, "setAcceptsMouseMovedEvents:", (signed char)1);
    msg<void>(win, "setContentMinSize:", CGSizeMake(640, 360));
    msg<void>(win, "setColorSpace:", msg<id>(cls("NSColorSpace"), "sRGBColorSpace"));
    msg<void>(win, "setBackgroundColor:", msg<id>(cls("NSColor"), "blackColor"));
    msg<void>(win, "setDelegate:", del);
    view = msg<id>(win, "contentView");
    const char *api = getenv("GRIDLOCK_RENDERER");  // gl: the reference picture, through Apple's OpenGL
    if (!(api && !strcmp(api, "gl"))) gfxOpen(view);
    if (!gMetal) openGl();
    msg<void>(app, "finishLaunching");
    msg<void>(win, "makeKeyAndOrderFront:", (id) nullptr);
    come();
    icon();
    labels();
  }
  void openGl() {
    const uint32_t attr[] = {99 /*profile*/, 0x4100 /*4.1 core*/, 73 /*accelerated*/, 5 /*double buffer*/, 8 /*colour*/, 24, 0};
    id pf = msg<id>(msg<id>(cls("NSOpenGLPixelFormat"), "alloc"), "initWithAttributes:", attr);
    if (!pf) {
      fprintf(stderr, "OpenGL 4.1 is not available on this Mac.\n");
      exit(1);
    }
    ctx = msg<id>(msg<id>(cls("NSOpenGLContext"), "alloc"), "initWithFormat:shareContext:", pf, (id) nullptr);
    msg<void>(view, "setWantsBestResolutionOpenGLSurface:", (signed char)1);
    msg<void>(ctx, "setView:", view);
    msg<void>(ctx, "makeCurrentContext");
    int one = 1;
    msg<void>(ctx, "setValues:forParameter:", &one, (long)222 /*swap interval*/);
  }
  // Keys are taken by their place, so W A S D lie under the same fingers on every keyboard. What is printed on them differs: the system is asked, and the
  // keycaps on the screen say Z Q S D in Paris. Letters the game has no type for stay as they are.
  void flip() {
    if (gMetal)
      gfxPresent();
    else
      msg<void>(ctx, "flushBuffer");
  }
  static void labels(const void *layout = nullptr) {
    typedef CFTypeRef (*Current)();
    typedef CFTypeRef (*Property)(CFTypeRef, CFTypeRef);
    typedef OSStatus (*Translate)(const void *, uint16_t, uint16_t, uint32_t, uint32_t, uint32_t, uint32_t *, unsigned long, unsigned long *, UniChar *);
    static const Current current = (Current)dlsym(RTLD_DEFAULT, "TISCopyCurrentKeyboardLayoutInputSource");
    static const Property property = (Property)dlsym(RTLD_DEFAULT, "TISGetInputSourceProperty");
    static const Translate translate = (Translate)dlsym(RTLD_DEFAULT, "UCKeyTranslate");
    static const uint8_t CODE[] = {0, 11, 8, 2, 14, 3, 5, 4, 34, 38, 40, 37, 46, 45, 31, 35, 12, 15, 1, 17, 32, 9, 13, 7, 16, 6};
    if (!current || !property || !translate) return;
    const CFTypeRef src = layout ? nullptr : current();
    if (src)
      if (const CFTypeRef d = property(src, CFSTR("TISPropertyUnicodeKeyLayoutData"))) layout = CFDataGetBytePtr((CFDataRef)d);
    for (int i = 0; i < 26; i++) {
      uint32_t dead = 0;
      unsigned long n = 0;
      UniChar c[4] = {};
      ink.label[i] = (char)('A' + i);
      if (layout && !translate(layout, CODE[i], 3, 0, 40, 1, &dead, 4, &n, c) && n == 1 && c[0] > 32 && c[0] < 127) ink.label[i] = (char)toupper(c[0]);
    }
    if (src) CFRelease(src);
  }
  // The picture in the Dock: a cab-yellow plate with the name on it.
  void icon() {
    const int N = 512;
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef g = CGBitmapContextCreate(nullptr, N, N, 8, N * 4, cs, kCGImageAlphaPremultipliedLast);
    CGColorSpaceRelease(cs);
    if (!g) return;
    Paint p{g, (float)N, (float)N};
    const CGRect r = CGRectMake(50, 50, 412, 412);
    CGPathRef edge = CGPathCreateWithRoundedRect(r, 92, 92, nullptr);
    CGContextSaveGState(g);
    CGContextSetShadow(g, CGSizeMake(0, -8), 14);
    p.col(rgb(0xfbb51c));
    CGContextAddPath(g, edge);
    CGContextFillPath(g);
    CGContextRestoreGState(g);
    CGContextAddPath(g, edge);
    CGContextClip(g);
    for (int i = 0; i < 18; i++)
      for (int j = 0; j < 2; j++) p.fill((i + j) % 2 ? 0xf7f0de : 0x14131a, 50 + i * 23.f, 92 + j * 23.f, 23.5f, 23.5f);
    p.text("GRID", F_IMPACT, 196, 256, 366, 0x14131a, 344);
    p.text("LOCK", F_IMPACT, 196, 256, 218, 0x14131a, 344);
    p.disc(0xe5361f, 386, 122, 84, 76);
    p.text("'02", F_MARK, 134, 382, 124, 0xffffff, 136, 0, 0x14131a, 13, .12f);
    CGImageRef im = CGBitmapContextCreateImage(g);
    id ns = msg<id>(msg<id>(cls("NSImage"), "alloc"), "initWithCGImage:size:", im, CGSizeMake(N, N));
    msg<void>(app, "setApplicationIconImage:", ns);
    msg<void>(ns, "release");
    CGImageRelease(im);
    CGContextRelease(g);
    CGPathRelease(edge);
  }
  void menuBar() {
    id bar = msg<id>(cls("NSMenu"), "new");
    auto entry = [&](id m, const char *t, const char *act, const char *key, unsigned long mods) {
      id i = msg<id>(msg<id>(cls("NSMenuItem"), "alloc"), "initWithTitle:action:keyEquivalent:", nsstr(t), act ? sel_registerName(act) : (SEL) nullptr,
                     nsstr(key));
      msg<void>(i, "setKeyEquivalentModifierMask:", mods);
      msg<void>(m, "addItem:", i);
      return i;
    };
    auto column = [&](const char *t) {
      id m = msg<id>(msg<id>(cls("NSMenu"), "alloc"), "initWithTitle:", nsstr(t));
      msg<void>(entry(bar, t, nullptr, "", 0), "setSubmenu:", m);
      return m;
    };
    const unsigned long CMD = 1UL << 20, OPT = 1UL << 19;
    auto line = [](id m) { msg<void>(m, "addItem:", msg<id>(cls("NSMenuItem"), "separatorItem")); };
    id m = column("Gridlock '02");
    entry(m, "Hide Gridlock '02", "hide:", "h", CMD);
    entry(m, "Hide Others", "hideOtherApplications:", "h", CMD | OPT);
    entry(m, "Show All", "unhideAllApplications:", "", 0);
    line(m);
    entry(m, "Quit Gridlock '02", "terminate:", "q", CMD);
    m = column("Window");
    entry(m, "Minimize", "performMiniaturize:", "m", CMD);
    entry(m, "Zoom", "performZoom:", "", 0);
    entry(m, "Enter Full Screen", "toggleFullScreen:", "f", CMD);
    line(m);
    entry(m, "Close", "performClose:", "w", CMD);
    msg<void>(app, "setMainMenu:", bar);
  }
  // Hands everything that has happened since the last picture to the game or to the system.
  void pump() {
    const id mode = nsstr("kCFRunLoopDefaultMode");
    while (id ev = msg<id>(app, "nextEventMatchingMask:untilDate:inMode:dequeue:", ~0UL, (id) nullptr, mode, (signed char)1))
      if (!event(ev)) msg<void>(app, "sendEvent:", ev);
  }
  // One event; true when nobody else needs to see it. Types: 1-4 buttons down and up, left and right, 5 6 7 pointer moves, 10 11 key down and up, 12 shift and
  // its friends, 22 wheel.
  bool event(id ev) {
    if (sunnyActive) return meadowEvent(ev);
    const unsigned long ty = msg<unsigned long>(ev, "type"), mods = msg<unsigned long>(ev, "modifierFlags");
    const bool cmd = mods & (1UL << 20);
    touched = now();
    if (!ready) return ty == 10 && !cmd;
    Input &in = game.in;
    if (ty == 10) {
      const int c = msg<unsigned short>(ev, "keyCode");
      const bool again = msg<signed char>(ev, "isARepeat") || (c < SRC_SHIFT && held.on[c]);
      if (cmd && !again) return false;
      if (!again && c < SRC_SHIFT) held.set(c, true, in);
      return true;
    }  // kept from the system, which would beep. A key that is held when CMD goes down is no shortcut
    if (ty == 11) {
      if (const int c = msg<unsigned short>(ev, "keyCode"); c < SRC_SHIFT) held.set(c, false, in);
      return !cmd;
    }
    if (ty == 12) {
      held.set(SRC_SHIFT, mods & (1UL << 17), in);
      held.set(SRC_CTRL, mods & (1UL << 18), in);
      return false;
    }
    const bool move = ty == 5 || ty == 6 || ty == 7 || ty == 27;
    if (!move && ty != 22 && !(ty >= 1 && ty <= 4)) return false;
    if (ty == 2) held.set(SRC_LEFT, false, in);
    if (ty == 4) held.set(SRC_RIGHT, false, in);
    if (move && grabbed) {
      in.mx += (float)msg<double>(ev, "deltaX");
      in.my += (float)msg<double>(ev, "deltaY");
      return false;
    }
    if (msg<id>(ev, "window") != win || !msg<signed char>(app, "isActive")) return false;
    const CGPoint q = msg<CGPoint>(ev, "locationInWindow");
    const CGSize b = msgRect(view, "bounds").size;  // a click that only brings the window back does nothing else
    if (ty == 22 && game.mode == Game::PLAY) fps.turned += (float)msg<double>(ev, "deltaY");
    if (game.mode == Game::TITLE || game.mode == Game::PAUSE) {
      if (ty == 22)
        front.wheel += (float)msg<double>(ev, "deltaY");
      else
        front.point((float)(q.x / b.width), (float)(1 - q.y / b.height));
      if (ty == 1) front.press = inside(q, 0);
      if (ty == 2) {
        front.click = front.press;
        front.press = false;
      }
      return false;
    }  // the menus and the map follow the pointer
    if (ty == 1 && !grabbed) {
      if (game.mode == Game::PLAY && inside(q, full() ? 0 : 6)) grab(true);
    } else if (ty == 1)
      held.set(SRC_LEFT, true, in);
    if (ty == 3 && grabbed) held.set(SRC_RIGHT, true, in);
    return ty <= 4 && grabbed;  // the first click only takes hold of the mouse; the rim is for changing the window's size
  }
  // Follows the size of the window, the sharpness of its screen and the screen's beat.
  void place() {
    const CGRect b = toBacking(view, msgRect(view, "bounds"));
    const int w = std::max(1, (int)b.size.width), h = std::max(1, (int)b.size.height);
    if (!fresh && w == pw && h == ph) return;
    fresh = false;
    pw = w;
    ph = h;
    if (gMetal)
      gfxSize(pw, ph);
    else
      msg<void>(ctx, "update");
    scale = testRide.resolution(pw,ph,1.f);
    id s = msg<id>(win, "screen");
    double hz = 0;
    if (can(s, "maximumFramesPerSecond")) hz = (double)msg<long>(s, "maximumFramesPerSecond");
    if (s && hz < 24) {
      id n = msg<id>(msg<id>(s, "deviceDescription"), "objectForKey:", nsstr("NSScreenNumber"));
      if (CGDisplayModeRef m = n ? CGDisplayCopyDisplayMode(msg<unsigned int>(n, "unsignedIntValue")) : nullptr) {
        hz = CGDisplayModeGetRefreshRate(m);
        CGDisplayModeRelease(m);
      }
    }
    pace.screen(hz);
    R.budget = (float)std::min(13.5, 1000 / pace.hz * (pace.hz > 90 ? 1.62 : .82));
  }
  // On battery the picture may cost less (Renderer::pace), and menus get every other one.
  void thrift(double t) {
    if (t > asked) {
      asked = t + 5;
      CFTypeRef q = IOPSCopyPowerSourcesInfo();
      CFStringRef s = q ? IOPSGetProvidingPowerSourceType(q) : nullptr;
      battery = s && CFEqual(s, CFSTR(kIOPMBatteryPowerKey));
      if (q) CFRelease(q);
    }
    R.frugal = battery;
    pace.easy = battery && menus;
  }
  void show() {
    double t = now();
    const double due = cabinBench && gSmallBlock ? t : t + pace.wait(t);
    if (due > t) {
      glFlush();
      if (t = now(); t < due) usleep((useconds_t)((due - t) * 1e6));
      t = now();
    }
    flip();
    const double end = now();
    pace.shown(t, end);
    static double start = 0;
    static int frames = 0;
    if (R.dozing || !start) {
      start = end;
      frames = 0;
    } else {
      ++frames;
      if (end - start >= 1.) {
        char label[96];
        snprintf(label, sizeof label, "GRIDLOCK Blood  |  %.0f FPS  |  %d x %d  |  %s", frames / (end - start), R.W, R.H, gMetal ? "Metal" : "OpenGL");
        msg<void>(win, "setTitle:", nsstr(label));
        start = end;
        frames = 0;
      }
    }
  }  // the graphics chip gets its work before the wait, so that the picture is finished when its turn comes
  void picture() {
    if (busy) return;
    busy = true;
    id fp = msg<id>(cls("NSAutoreleasePool"), "new");
    const double t0 = now();
    const float dt = pace.step(t0);
    if(front.sunny){
      sunnyFrame(dt);
      msg<void>(fp,"drain");
      busy=false;
      return;
    }
    if(sunnyActive) sunnyEnd();
    place();
    thrift(t0);
    if (PadState p; active()) {
      padRead(p);
      padPlay.step(p, dt, game.in, held);
      if (game.in.any && gPad) touched = t0;
    }
    testRide.step(t0, cost_, seen(), pw, ph, game.in, held);
    R.fixedPixels = testRide.fixed();
    game.frame(dt, 0, pw, ph, testRide.resolution(pw,ph,R.scale));
    cost_ = (float)(now() - t0) * 1000;
    pace.cost(std::max(cost_, R.gpuMs));
    show();
    msg<void>(fp, "drain");
    busy = false;
  }
  void loading(float k) {
    id fp = msg<id>(cls("NSAutoreleasePool"), "new");
    pump();
    static bool on = false;
    if (!on && !(on = active())) come();
    place();
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    front.loading(k, 0, pw, ph);
    flip();
    msg<void>(fp, "drain");
    if (quit) {
      leave();
      exit(0);
    }
  }
  void run() {
    // Holding Option at launch visits West Pier without opening a save.
    if (!testRide.on && !testRide.house && !getenv("GRIDLOCK_PIER_PREVIEW") &&
        (msg<unsigned long>(cls("NSEvent"), "modifierFlags") & (1UL << 19)))
      testRide.pier = true;
    open();
    if (testRide.on || testRide.pier || testRide.house)
      saves.open(""), saves.off = true;
    else {
      Saves::adopt(Saves::folder());
      saves.open(Saves::folder());
    }
    game.init([this](float k) { loading(k); });
    if (testRide.on) {
      const char *q = getenv("GRIDLOCK_RIDE_QUALITY");
      if (q && *q >= '0' && *q <= '3' && !q[1]) front.setQuality(*q - '0');
      fprintf(stderr, "Test ride preset %d, width limit %d\n", front.quality, front.maxWidth());
    }
    // place() can run before saves.open() selects Low on a base M1.
    // Allocate the same targets here as in the first playable frame.
    scale = testRide.resolution(pw, ph, 1.f);
    game.warm(0, pw, ph, scale, [this](float k) { loading(.95f + .05f * k); });
    game.in = Input();
    held.none(game.in);
    ready = true;
    picture();
    if (testRide.on) msg<void>(win, "toggleFullScreen:", (id) nullptr);
    snd.start();
    CFRunLoopTimerRef tick = CFRunLoopTimerCreate(nullptr, 0, 1 / 60., 0, 0, [](CFRunLoopTimerRef, void *w) { ((Window *)w)->picture(); }, &timer);
    CFRunLoopAddTimer(
        CFRunLoopGetMain(), tick,
        CFSTR("NSEventTrackingRunLoopMode"));  // while the window is being resized or a menu is open the system does not come back to the loop below
    while (!quit && !front.quit && !testRide.over) {
      id fp = msg<id>(cls("NSAutoreleasePool"), "new");
      pump();
      const bool m0 = menus;
      menus = !front.sunny && (game.mode == Game::TITLE || game.mode == Game::PAUSE);
      if (menus)
        grab(false);
      else if (m0) {
        front.press = false;
        if (active() && inside(msg<CGPoint>(win, "mouseLocationOutsideOfEventStream"), 0)) grab(true);
      }
      if (menus != m0) labels();  // back in the street the mouse looks around again
      const bool here = active(), see = seen();
      ears.away = front.sunny || !here || (hidden > 0 && now() - hidden > 1);
      if (!here) away();
      R.dozing = !see || (!here && !testRide.on) ||
                 (menus &&
                  now() - touched >
                      15);  // in the background and behind a locked screen there is no sound, and a menu that nobody touches needs no sixty pictures a second
      if (see) {
        hidden = 0;
        if (R.dozing) usleep(40000);
        picture();
      } else {
        const double t = now();
        if (hidden == 0) hidden = t;
        if (t - hidden > 1) away();
        usleep(50000);
        static int n = 0;
        if (++n % 10 == 0) picture();
      }  // nobody can see the window: two pictures a second keep the title in step
      msg<void>(fp, "drain");
    }
    CFRunLoopTimerInvalidate(tick);
    CFRelease(tick);
    leave();
  }
  CFRunLoopTimerContext timer = {0, this, nullptr, nullptr, nullptr};
  static signed char onClose(id, SEL, id);
  static void onAway(id, SEL, id);
  static void onPlace(id, SEL, id);
  static void onTurn(id, SEL, id);
  static unsigned long onTerminate(id, SEL, id);
  static signed char onYes(id, SEL, id) { return 1; }
};
static Window window;
signed char Window::onClose(id, SEL, id) {
  window.quit |= window.sure();
  return 0;
}
void Window::onAway(id, SEL what, id) {
  if (strstr(sel_getName(what), "application")) window.turning = false;
  window.away();
}
void Window::onPlace(id, SEL what, id) {
  window.fresh = true;
  if (strstr(sel_getName(what), "FullScreen")) window.turning = false;
}
void Window::onTurn(id, SEL, id) { window.turning = true; }
unsigned long Window::onTerminate(id, SEL, id) {
  if (!window.sure()) return 0;
  window.leave();
  return 1;
}

int main() {
  id pool = msg<id>(cls("NSAutoreleasePool"), "new");
  window.run();
  msg<void>(pool, "drain");
  return 0;
}
#endif
