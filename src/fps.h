static_assert(WP_FISTS == 0 && WP_BAT == 1 && WP_PISTOL == 2 && WP_SMG == 3 &&
              WP_RIFLE == 4 && WP_SHOTGUN == 5 && WP_MG == 6 && WP_RPG == 7 && WP_N == 8);
#pragma once
// first person on foot: what a weapon needs besides its picture (magazine, reloading, recoil, spread), and the eye. The picture is in viewmodel.h.
// ============================================================================
//  FIRST PERSON
// ============================================================================
// Numbers that are being tried out: GRIDLOCK_TUNE names a file with lines "name value"; it is read again whenever it changes, so a pose or a recoil can be set
// while the game runs. Without the variable every call returns what the code says.
static float tune(const char *name, float v) {
  static const char *file = getenv("GRIDLOCK_TUNE");
  if (!file) return v;
  static std::vector<std::pair<std::string, float>> all;
  static time_t was = 0;
  static float looked = -9;
  if (fabsf(gTime - looked) > .25f) {
    looked = gTime;
    struct stat st;
    if (!stat(file, &st) && st.st_mtime != was) {
      was = st.st_mtime;
      all.clear();
      if (FILE *f = fopen(file, "r")) {
        char n[64];
        float x;
        while (fscanf(f, "%63s %f", n, &x) == 2) all.push_back({n, x});
        fclose(f);
      }
    }
  }
  for (auto &q : all)
    if (q.first == name) return q.second;
  return v;
}

static bool gPad = false;  // a controller is connected: prompts show its buttons, and it shakes
static void rumble(float low, float high, float secs) {
  if (gPad) padRumble(low, high, secs);
}

// The clock of the world. A blow that lands holds it for a few hundredths of a second, a last shot may slow it down.
enum class HitPhase : int { Reset = 0, Wheel = 1, Tail = 2, Phone = 3, Zoom = 4, PadZoom = 5 };
static inline void frameEdges(Input &in, HitPhase phase, int mode = 0) {
    if (bloodCall<grid_frame_edges>(in.hit, K_COUNT, static_cast<int>(phase), mode) < 0)
        std::abort();
}

struct Pace {
  float hold = 0, slow = 0;
  bool film = true;  // the option Slow-motion kills
  float wheel = 0;   // how far the weapon wheel is open: time crawls behind it
  float step(float dt) {
    gridlock_Pace p{hold, slow, wheel};
    float scaled = bloodCall<grid_pace>(&p, dt);
    hold = p.hold;
    slow = p.slow;
    return scaled;
  }
};
static Pace gPace;

// Eight weapons in a circle, number keys clockwise from the top. Held TAB or LB opens it, a short press goes back to the weapon before.
struct Wheel {
  bool down = false, open = false;
  float held = 0;
  int sel = 0, last = WP_FISTS, now = -1;
  vec2 at{0, 0};  // where the mouse or the stick points, y down
  static bool fits(int w) {
    return bloodCall<grid_fits>(w, hero.has, WP_N, hero.mode == PM_CAR);
  }

  void step(Input &in, float dt, const gridlock_MenuScene &scene) {
    gridlock_Wheel w{down, open, held, sel, last, now, at.x, at.y, gPace.wheel};
    gridlock_WheelInput pointer{in.mx, in.my, gPad};
    const auto pulse = bloodCall<grid_wheel_frame>(&w, &scene, hero.weapon, hero.has, WP_N,
                                                   in.down, K_COUNT, in.hit, K_COUNT, &pointer, dt);
    down = w.down;
    open = w.open;
    held = w.held;
    sel = w.selected;
    last = w.previous;
    now = w.current;
    at = {w.x, w.y};
    gPace.wheel = w.fade;
    in.mx = pointer.mx;
    in.my = pointer.my;
    if (pulse.seconds > 0) padRumble(pulse.low, pulse.high, pulse.seconds);
  }
#ifdef GAME_TEST
  // The existing sector test injects a Boolean gate instead of a Game object.
  void step(Input &in, float dt, bool may) {
    gridlock_MenuScene scene{};
    scene.mode = may ? 1 : 0;
    scene.travel = hero.mode;
    step(in, dt, scene);
  }
#endif
};
static Wheel gWheel;

struct Fps {
  bool on = true, bob = true, inside = false;  // inside: the camera has arrived in his head
  int bodycam = 0;  // 0 off, 1 wide lens, 2 with light. First person only.
  int wide = 4;  // options: first person at all, the head's movement, the picture's width (70 degrees and 5 more for each step)

  // ---- the magazine ----
  // hero.ammo is everything he has, as before; mag is how much of it is in the weapon. -1: he does not have it yet.
  int mag[WP_N] = {-1, -1, -1, -1, -1, -1, -1, -1};
  float reloadT = 0, reloadD = 1;
  // ---- the telescope of the rifle ----
  gridlock_QuarryDial dial{};
  gridlock_QuarryRound round{};
  void clearFlight() { dial={}; round={}; }
  float turned = 0, power = 6;  // what the mouse wheel did since the last picture; the magnification, on its way to the chosen one
  int glass = 0;
  bool told = false;
  static constexpr float POWER[3] = {6, 12, 24};
  static bool optic(int w) {
    return bloodCall<grid_optic>(w);
  }  // aimed through a glass
  bool scoped() const { return active() && inside && hero.weapon == WP_RIFLE && hero.mode == PM_FOOT; }
  // Wheel, C or the pad's cross while he looks through it. Takes those presses away from the phone and the camera.
  void zoom(Input &in, float dt, bool aiming, bool pad) {
    gridlock_Zoom z{glass, power, told};
    if (!bloodCall<grid_fps_zoom>(&z, scoped(), aiming, pad, in.hit, K_COUNT, turned, dt)) std::abort();
    glass = z.lens;
    power = z.power;
    told = z.told;
    turned = 0;
    if (z.hint) gDash.hint(pad ? "[P] Closer  [C] Wider" : "[C] or mouse wheel: zoom", 4);
    if (z.click) snd.play(SX_CLICK, .25f, 0, 1.5f), rumble(0, .25f, .03f);
  }
  bool dry = false;  // the magazine was empty: the slide has to be worked too
  static constexpr int AMMO_MAX = 400;
  static int cap(int w) {
    return bloodCall<grid_capacity>(w);
  }
  int reserve(int w) const {
    return bloodCall<grid_reserve>(hero.ammo[w], mag[w]);
  }
  void tidy() {
    bloodCall<grid_tidy>(hero.has, WP_N, hero.ammo, WP_N, mag, WP_N);
  }
  bool reload() {
    const int w = hero.weapon;
    const float duration = bloodCall<grid_reload>(w, hero.ammo[w], mag[w], reloadT);
    if (!duration) return false;
    dry = mag[w] <= 0;
    reloadT = reloadD = duration;
    return true;
  }
  // The shotgun is worked by hand after every shot and is loaded shell by shell, so it can be stopped in between.
  float rackT = 9;
  bool rackCase = false;  // an empty case comes out
  void rack(bool case_) { rackT = case_ ? 0 : .12f, rackCase = case_, dry = false; }
  bool stopLoading() {  // true: he can fire at once
    reloadT = 0;
    if (dry) return rack(false), false;
    return true;
  }
  bool refill() {
    bool any = bloodCall<grid_refill>(hero.has, WP_N, hero.ammo, WP_N, mag, WP_N);
    if (hero.nades < Hero::NADES) hero.nades = Hero::NADES, any = true;
    if (any) reloadT = 0, snd.play(SX_RELOAD, .7f);
    return any;
  }
  float reloadU() const {
    return bloodCall<grid_progress>(reloadT, reloadD);
  }  // 0..1 through the movement
  gridlock_Reload loadStep(float dt) {
    if (reloadT <= 0) return {};
    const int w = hero.weapon;
    gridlock_Reload r{reloadT, reloadD, mag[w], dry};
    r.shoulder = hero.mode==PM_FOOT && !active();
    bloodCall<grid_loading>(&r, w, hero.ammo[w], dt);
    reloadT = r.timer;
    reloadD = r.duration;
    mag[w] = r.loaded;
    if (r.rack) rack(false);
    return r;
  }
  void loadSounds(const gridlock_Reload &r) {
    if (r.shell) snd.play(SX_CLICK, .62f, 0, .72f + .02f * r.loaded);
    if (!r.release && !r.insert && !r.slide) return;
    const int w = hero.weapon;
    const float pitch = w == WP_MG ? .71f : w == WP_RPG ? .62f : w == WP_SMG ? .90f : w == WP_RIFLE ? .98f : 1.1f;
    if (w==WP_SMG) {
      if (r.release) snd.play(SX_MAG_OUT,.48f);
      if (r.insert) snd.play(SX_MAG_IN,.63f);
      if (r.slide) snd.play(SX_BOLT,.54f);
      return;
    }
    if (r.release) snd.play(SX_CLICK, .45f, 0, pitch - .1f);
    if (r.insert) snd.play(SX_RELOAD, .6f, 0, pitch);
    if (r.slide) snd.play(SX_CLICK, .6f, 0, w == WP_SMG ? 1.25f : pitch + .22f);
  }

  void reloading(float dt) { loadSounds(loadStep(dt)); }

  // ---- where he looks and how the weapon throws the view about ----
  // Recoil is part of the direction he looks in, for the picture and for the bullet alike, so the middle of the picture is always where the next one goes.
  float wantP = 0, wantY = 0, kickP = 0, kickY = 0, climb = 0, bloom = 0, wall = 0, hot = 0;
  vec3 dir(float yaw, float pitch) const {
    // Several simulation ticks may precede the next drawn frame. Preview
    // the same climb that head_step consumes and clears on that frame.
    if (climb != 0 && active()) pitch = clampf(pitch - climb, -1.45f, 1.45f);
    const auto d = bloodCall<grid_fps_direction>(yaw, pitch, kickY, kickP);
    return {d.x, d.y, d.z};
  }
  bool active() const { return on && hero.mode == PM_FOOT && !hero.dead && !hero.busted && !hero.inTank; }
  // The chest lamp follows the arms after a turn, then returns to the
  // sight line. All lag is visual and independent of the aiming ray.
  vec3 beam{};
  vec3 followBeam(vec3 d,float dt,float ads){
    gridlock_FpsVector lamp{beam.x, beam.y, beam.z}, ray{d.x, d.y, d.z};
    const auto v = bloodCall<grid_fps_beam>(&lamp, &ray, dt, ads, restT, lastGun, impulseSide);
    beam = {lamp.x, lamp.y, lamp.z};
    return {v.x, v.y, v.z};
  }
  int burstIndex=0, lastGun=-1;
  float restT=1, impulseSide=0;
  unsigned discharge=0;


  gridlock_Recoil recoilState() const {
    return {wantP, wantY, kickP, kickY, climb, bloom, hot, burstIndex, lastGun, restT, impulseSide, rackT};
  }
  void setRecoil(const gridlock_Recoil &s) {
    wantP = s.want_pitch;
    wantY = s.want_yaw;
    kickP = s.kick_pitch;
    kickY = s.kick_yaw;
    climb = s.climb;
    bloom = s.bloom;
    hot = s.heat;
    burstIndex = s.burst;
    lastGun = s.last;
    restT = s.rest;
    impulseSide = s.side;
    rackT = s.rack_time;
  }
  void fired(bool smg, float ads, Rng &r) {
    const int w = hero.weapon;
    auto s = recoilState();
    const float randomSide = !smg && w != WP_MG && w != WP_PISTOL ? r.r(-.55f, .55f) : 0;
    gridlock_Impulse t{tune("smg.up", .0105f), tune("smg.side", .0062f),
                       tune("pistol.up", .034f), tune("pistol.side", .0085f), randomSide};
    bloodCall<grid_fire>(&s, w, smg, ads, &t);
    setRecoil(s);
    discharge++;
    if (w == WP_SHOTGUN) rack(true);
  }
  void settle(float dt, bool smg) {
    auto s = recoilState();
    const int events = bloodCall<grid_settle>(&s, hero.weapon, smg, active(), dt);
    setRecoil(s);
    cycleSounds(events);
  }
  void cycleSounds(int events) {
    if (events & 1) snd.play(SX_CLICK, .52f, 0, .79f);
    if (events & 2) snd.play(SX_CLICK, .64f, 0, 1.12f);
    if (events & 4) snd.play(SX_PUMP, .62f, 0, 1);
  }
  // Half the angle of the cone the bullets fall into; crisp standing first-shot accuracy, clear movement spread.
  float spread(bool smg, float speed, bool ground, bool low, float ads) const {
    return bloodCall<grid_spread>(hero.weapon, smg, speed, ground, low, ads, bloom);
  }

  // ---- what the last shots did ----
  float hitT = 9, killT = 9;
  bool head = false;
  using Late = gridlock_FpsSound;
  std::vector<Late> late;
  gridlock_FpsMarker marker() const { return {hitT, killT, head, gBledOut}; }
  void applyMarker(const gridlock_FpsMarker &m, float pitch) {
    hitT = m.hit;
    killT = m.kill;
    head = m.head;
    gBledOut = m.bleed;
    if (pitch > 0) snd.play(SX_KILL, .55f, 0, pitch);
  }
  void hit(bool head_, bool dead) {
    auto m = marker();
    const float pitch = bloodCall<grid_fps_hit>(&m, head_, dead);
    applyMarker(m, pitch);
  }
  void sound(int id, vec3 p, float vol, float pitch, float away, bool arrived=false) {
    late.push_back({id, {p.x, p.y, p.z}, vol, pitch, arrived ? bloodCall<grid_quarry_echo>(away) : bloodCall<grid_sound_delay>(away)});
  }
  bool step(float dt) {
    tidy();
    const auto load = loadStep(dt);
    auto m = marker();
    auto s = recoilState();
    const auto events = bloodCall<grid_fps_tick>(&m, &s, hero.weapon, active(), late.data(), late.size(), dt);
    setRecoil(s);
    applyMarker(m, events.kill_pitch);
    loadSounds(load);
    cycleSounds(events.cycling);
    while (late.size() > events.pending) {
      const auto &echo = late.back();
      noiseAt(echo.id, {echo.p.x, echo.p.y, echo.p.z}, echo.vol, echo.pitch);
      late.pop_back();
    }
    return load.shoulder && load.release && hero.weapon==WP_SMG;
  }

  // ---- the eye. rel: from his feet to the eye, set for every picture; muzzle: where the picture shows the end of the barrel, in the world ----
  vec3 rel{0, 1.62f, 0}, muzzle;
  float fovBase() const {
    return bloodCall<grid_fov>(wide);
  }
};
static Fps fps;
