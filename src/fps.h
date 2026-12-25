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
struct Pace {
  float hold = 0, slow = 0;
  bool film = true;  // the option Slow-motion kills
  float wheel = 0;   // how far the weapon wheel is open: time crawls behind it
  float step(float dt) {
    dt *= lerp(1.f, .2f, wheel);
    if (hold > 0) return hold -= dt, 0;
    if (slow <= 0) return dt;
    slow -= dt;
    return dt * lerp(.28f, 1.f, smooth(.12f, 0, slow));
  }
};
static Pace gPace;

// Eight weapons in a circle, number keys clockwise from the top. Held TAB or LB opens it, a short press goes back to the weapon before.
struct Wheel {
  bool down = false, open = false;
  float held = 0;
  int sel = 0, last = WP_FISTS, now = -1;
  vec2 at{0, 0};  // where the mouse or the stick points, y down
  static bool fits(int w) { return w >= 0 && w < WP_N && hero.has[w] && (hero.mode != PM_CAR || w <= WP_SMG); }
  static int sector(vec2 d) { return ((int)floorf((atan2f(d.y, d.x) + PI * .5f) / (TAU / WP_N) + .5f) + WP_N) % WP_N; }
  void step(Input &in, float dt, bool may) {  // dt: real time
    if (now < 0) now = hero.weapon;
    if (hero.weapon != now) last = now, now = hero.weapon;
    if (!may)
      down = open = false;
    else if (!down && in.hit[K_HELP])
      down = true, held = 0, at = {0, 0}, sel = hero.weapon;
    if (down) {
      if (in.down[K_HELP]) {
        held += dt;
        open = held > .16f;
      } else {
        const int w = open ? sel : last;
        if (w != hero.weapon && fits(w)) in.hit[K_1 + w] = true;
        down = open = false;
      }
    }
    if (open) {
      at = at + vec2{in.mx, in.my} * (1 / 90.f);
      const float l = sqrtf(at.x * at.x + at.y * at.y);
      if (l > 1) at = at * (1 / l);
      if (const int s = sector(at); l > .45f && s != sel) sel = s, rumble(0, .22f, .03f);
      in.mx = in.my = 0;  // the head stays still
    }
    gPace.wheel = clampf(gPace.wheel + (open ? dt : -dt) / .12f, 0, 1);
  }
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
  float turned = 0, power = 6;  // what the mouse wheel did since the last picture; the magnification, on its way to the chosen one
  int glass = 0;
  bool told = false;
  static constexpr float POWER[3] = {6, 12, 24};
  static bool optic(int w) { return w == WP_RIFLE || w == WP_RPG; }  // aimed through a glass
  bool scoped() const { return active() && inside && hero.weapon == WP_RIFLE && hero.mode == PM_FOOT; }
  // Wheel, C or the pad's cross while he looks through it. Takes those presses away from the phone and the camera.
  void zoom(Input &in, float dt, bool aiming, bool pad) {
    if (scoped() && aiming) {
      if (!told) gDash.hint(pad ? "[P] Closer  [C] Wider" : "[C] or mouse wheel: zoom", 4);
      told = true;
      int d = turned > .4f ? 1 : turned < -.4f ? -1 : 0;
      if (pad && in.hit[K_PHONE]) d = 1;
      if (in.hit[K_CAM]) d = pad ? -1 : glass == 2 ? -2 : 1;
      if (pad) in.hit[K_PHONE] = false;
      in.hit[K_CAM] = false;
      const int was = glass;
      glass = std::min(2, std::max(0, glass + d));
      if (glass != was) snd.play(SX_CLICK, .25f, 0, 1.5f), rumble(0, .25f, .03f);
    }
    if (!aiming) told = false;
    turned = 0;
    power = damp(power, POWER[glass], 14, dt);
  }
  bool dry = false;  // the magazine was empty: the slide has to be worked too
  static constexpr int AMMO_MAX = 400;
  static int cap(int w) { return w == WP_RPG ? 1 : w == WP_MG ? 80 : w == WP_SHOTGUN ? 6 : w == WP_RIFLE ? 5 : w == WP_SMG ? 30 : w == WP_PISTOL ? 15 : 0; }
  int reserve(int w) const { return std::max(0, hero.ammo[w] - std::max(0, mag[w])); }
  void tidy() {
    for (int w = WP_PISTOL; w < WP_N; w++) mag[w] = !hero.has[w] ? -1 : std::min({mag[w] < 0 ? cap(w) : mag[w], cap(w), hero.ammo[w]});
  }
  bool reload() {
    const int w = hero.weapon;
    if (w < WP_PISTOL || reloadT > 0 || mag[w] >= cap(w) || reserve(w) <= 0) return false;
    dry = mag[w] <= 0;
    reloadT = reloadD = w == WP_RPG ? 2.35f : w == WP_MG ? 3.10f : w == WP_SHOTGUN ? .62f : (w == WP_RIFLE ? 2.55f : w == WP_SMG ? 2.0f : 1.45f) + (dry ? .35f : 0);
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
  bool refill() {  // every gun he has, magazine and pockets; false: he has none, or nothing is missing
    bool any = false;
    for (int w = WP_PISTOL; w < WP_N; w++) {
      const int top = w == WP_RPG ? 12 : AMMO_MAX;
      if (hero.has[w] && (hero.ammo[w] < top || mag[w] < cap(w))) hero.ammo[w] = top, mag[w] = cap(w), any = true;
    }
    if (hero.nades < Hero::NADES) hero.nades = Hero::NADES, any = true;
    if (any) reloadT = 0, snd.play(SX_RELOAD, .7f);
    return any;
  }
  float reloadU() const { return reloadT > 0 ? 1 - reloadT / reloadD : 0; }  // 0..1 through the movement
  void reloading(float dt) {
    if (reloadT <= 0) return;
    const float a = reloadU();
    reloadT = std::max(0.f, reloadT - dt);
    const float b = reloadT > 0 ? reloadU() : 1;
    auto at = [&](float u) { return a < u && b >= u; };
    if (hero.weapon == WP_SHOTGUN) {
      int &m = mag[WP_SHOTGUN];
      if (at(.66f)) m = std::min({m + 1, cap(WP_SHOTGUN), hero.ammo[WP_SHOTGUN]}), snd.play(SX_CLICK, .62f, 0, .72f + .02f * m);
      if (reloadT <= 0) {
        if (m < cap(WP_SHOTGUN) && reserve(WP_SHOTGUN) > 0) reloadT = reloadD = .54f;
        else if (dry) rack(false);
      }
      return;
    }
    if (at(.16f)) snd.play(SX_CLICK, .45f, 0, .8f);
    if (at(.60f)) {
      mag[hero.weapon] = std::min(cap(hero.weapon), hero.ammo[hero.weapon]);
      snd.play(SX_RELOAD, .6f, 0, hero.weapon == WP_SMG ? .9f : 1.1f);
    }
    if (dry && at(hero.weapon == WP_PISTOL ? .805f : .86f)) snd.play(SX_CLICK, .6f, 0, 1.25f);
  }

  // ---- where he looks and how the weapon throws the view about ----
  // Recoil is part of the direction he looks in, for the picture and for the bullet alike, so the middle of the picture is always where the next one goes.
  float wantP = 0, wantY = 0, kickP = 0, kickY = 0, climb = 0, bloom = 0, wall = 0, hot = 0;
  vec3 dir(float yaw, float pitch) const {
    const float p = clampf(pitch - kickP, -1.5f, 1.5f), y = yaw + kickY;
    return {cosf(p) * cosf(y), -sinf(p), cosf(p) * sinf(y)};
  }
  bool active() const { return on && hero.mode == PM_FOOT && !hero.dead && !hero.busted && !hero.inTank; }
  // The chest lamp follows the arms after a turn, then returns to the
  // sight line. All lag is visual and independent of the aiming ray.
  vec3 beam{};
  vec3 followBeam(vec3 d,float dt,float ads){
    if(dot(beam,d)<.65f) beam=d;
    beam=norm(lerp(beam,d,1-expf(-dt*lerp(18.f,39.f,ads))));
    vec3 side=norm(cross(d,{0,1,0})),up=cross(side,d);
    float kick=restT<.23f?smooth(0,.026f,restT)*(1-smooth(.027f,.22f,restT)):0;
    float force=lastGun==WP_SMG?.046f:lastGun==WP_MG?.072f:lastGun==WP_RPG?.16f:lastGun==WP_RIFLE || lastGun==WP_SHOTGUN?.118f:.091f;
    return norm(beam+(up+side*(impulseSide*.28f))*(kick*force));
  }
  int burstIndex=0, lastGun=-1;
  float restT=1, impulseSide=0;
  unsigned discharge=0;
  static float drift(int shot, bool mg = false) {
    // Repeatable CS-style horizontal spray S-curve over a magazine.
    const float x = (float)(shot % (mg ? 40 : 30));
    return mg ? (.78f * sinf(.31f * x + .20f) + .26f * sinf(.74f * x - .45f))
              : (.66f * sinf(.42f * x + .12f) + .23f * sinf(.87f * x - .38f) + .10f);
  }
  void fired(bool smg, float ads, Rng &r) {
    const bool mg = hero.weapon == WP_MG, rpg = hero.weapon == WP_RPG, autoGun = smg || mg;
    if (lastGun != hero.weapon || restT > (autoGun ? .28f : .48f)) burstIndex = 0;
    lastGun = hero.weapon;
    restT = 0;
    discharge++;
    const int shot = burstIndex++;
    // Deterministic learnable recoil pattern per weapon (CS:GO + Bodycam feel).
    impulseSide = autoGun ? drift(shot, mg) : (hero.weapon == WP_PISTOL ? .35f * sinf(shot * 1.4f) : r.r(-.55f, .55f));
    const float k = lerp(1.f, .68f, ads);
    const float up = (rpg ? .105f
                      : hero.weapon == WP_SHOTGUN ? .072f
                      : hero.weapon == WP_RIFLE ? .057f
                      : mg ? .0185f * (1.22f - .26f * smooth(0.f, 12.f, (float)shot) + .06f * sinf(shot * 1.9f))
                      : smg ? tune("smg.up", .0105f) * (1.17f - .33f * smooth(0.f, 8.f, (float)shot) + .052f * sinf(shot * 2.7f))
                      : tune("pistol.up", .034f) * (1.0f + .06f * std::min(shot, 5))) * k;
    wantP += up;
    wantY += (mg ? .0095f : smg ? tune("smg.side", .0062f) : tune("pistol.side", .0085f)) * k * impulseSide;
    climb += up * (mg ? .26f : smg ? .22f : .08f);  // this much stays and has to be pulled down again
    bloom = std::min(mg ? .026f : smg ? .020f : .016f, bloom + (mg ? .0034f : smg ? .0028f : .0075f));
    hot = std::min(1.f, hot + (mg ? .075f : smg ? .05f : .10f));
    if (hero.weapon == WP_SHOTGUN) rack(true);
  }
  void settle(float dt, bool smg) {
    if(lastGun==WP_RIFLE && hero.weapon==WP_RIFLE && active()){
      if(restT<.26f && restT+dt>=.26f) snd.play(SX_CLICK,.52f,0,.79f);
      if(restT<.59f && restT+dt>=.59f) snd.play(SX_CLICK,.64f,0,1.12f);
    }
    if (rackT < .22f && rackT + dt >= .22f && hero.weapon == WP_SHOTGUN) snd.play(SX_PUMP, .62f, 0, 1);
    rackT = std::min(rackT + dt, 9.f);
    restT=std::min(restT+dt,1.f);
    const bool autoGun = smg || hero.weapon == WP_MG;
    wantP = damp(wantP, 0, autoGun ? 9.5f : 7.5f, dt);
    wantY = damp(wantY, 0, 8.5f, dt);
    kickP = damp(kickP, wantP, 46, dt);
    kickY = damp(kickY, wantY, 46, dt);
    bloom = damp(bloom, 0, autoGun ? 6.5f : 5.5f, dt);
    hot = std::max(0.f, hot - dt * .32f);
  }
  // Half the angle of the cone the bullets fall into; crisp standing first-shot accuracy, clear movement spread.
  float spread(bool smg, float speed, bool ground, bool low, float ads) const {
    if (hero.weapon == WP_RPG) return lerp(.012f, .003f, ads) + (ground ? 0 : .018f);
    if (hero.weapon == WP_RIFLE)
      return lerp(.027f, .00018f, ads) + bloom*.3f + .0014f*std::min(speed,7.f) + (ground ? 0 : .028f);
    if (hero.weapon == WP_SHOTGUN) return lerp(.034f, .024f, ads) + (ground ? 0 : .015f);  // the shot spreads whatever he does
    const bool mg = hero.weapon == WP_MG;
    const float movePenalty = speed > .35f ? .0034f * std::min(speed - .35f, 6.65f) : 0.f;  // CS-style counter-strafe reward
    const float baseHip = mg ? .018f : smg ? .013f : .007f;
    const float hip = (baseHip + movePenalty + (ground ? 0 : .034f)) * (low ? .65f : 1) + bloom;
    const float baseAds = mg ? .0042f : smg ? .0026f : .0006f;
    return lerp(hip, baseAds + movePenalty * .45f + bloom * .30f + (ground ? 0 : .02f), ads);
  }

  // ---- what the last shots did ----
  float hitT = 9, killT = 9;
  bool head = false;
  struct Late {
    int id;
    vec3 p;
    float vol, pitch, t;
  };
  std::vector<Late> late;  // sounds from where a bullet arrived: they have to come back first
  void hit(bool head_, bool dead) {
    hitT = 0;
    head = head_;
    if (dead) {
      if (killT > .05f) snd.play(SX_KILL, .55f, 0, head ? 1.18f : 1.f);
      killT = 0;
    }
  }
  void sound(int id, vec3 p, float vol, float pitch, float away) { late.push_back({id, p, vol, pitch, away / 420 + away / 343}); }
  void step(float dt) {
    if (gBledOut > 0) hit(false, true), gBledOut = 0;
    tidy();
    reloading(dt);
    settle(dt, hero.weapon == WP_SMG);
    hitT += dt;
    killT += dt;
    for (size_t i = 0; i < late.size();)
      if ((late[i].t -= dt) <= 0) {
        noiseAt(late[i].id, late[i].p, late[i].vol, late[i].pitch);
        late[i] = late.back();
        late.pop_back();
      } else
        i++;
  }

  // ---- the eye. rel: from his feet to the eye, set for every picture; muzzle: where the picture shows the end of the barrel, in the world ----
  vec3 rel{0, 1.62f, 0}, muzzle;
  float fovBase() const { return 2 * atanf(tanf((70 + 5 * wide) * PI / 360) * .5625f); }
};
static Fps fps;
