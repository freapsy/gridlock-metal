// ============================================================================
//  23. FRONT END
//      The title over a flight through the city, the pause menu with its
//      pages, the options and the count of what the player has been up to.
//      Everything works from the keyboard and with the mouse.
// ============================================================================

struct Tally : gridlock_FrontTotals {
  vec3 last;
  Tally() : gridlock_FrontTotals{} { cashWas = 40; hitT = 9; takenVeh = -1; }
  void step(float dt) {
    static_assert(EV_CRASH == 0 && EV_ENTER == 6 && EV_WRECKED == 10 && EV_WASTED == 14 && EV_BUSTED == 15);
    const Vehicle *car = hero.riding() && hero.veh >= 0 && hero.veh < VEH_MAX ? &cars.v[hero.veh] : nullptr;
    const gridlock_FrontMotion motion{hero.cash, hero.mode, hero.veh, dt, len(flat(hero.p - last)),
      hero.riding() ? len(hero.v) : 0.f, car ? len(car->v) : 0.f, sk8.st == SK_AIR,
      car && (car->contact[0] || car->contact[1] || car->contact[2] || car->contact[3])};
    gridlock_FrontRecord events[256];
    size_t count = 0;
    for (const auto &e : gEvents.last) {
      if (count == 256) std::abort();  // EventBus stores at most 256 records per bank.
      const uint32_t gen = e.type == EV_ENTER && e.who >= 0 && e.who < VEH_MAX ? cars.v[e.who].gen : 0;
      events[count++] = {e.type, e.who, e.by, e.mag, gen};
    }
    bloodCall<grid_front_tally>(this, &motion, events, count);
    last = hero.p;
  }
};

// The first M1 has half the graphics power of an M4: it starts on LOW, everything else on HIGH.
static bool weakChip() {
  char s[64] = {};
  size_t n = sizeof s - 1;
  sysctlbyname("machdep.cpu.brand_string", s, &n, nullptr, 0);
  return !strcmp(s, "Apple M1");
}
struct Front : gridlock_MenuSelection, gridlock_FrontNavigation {
  Front() : gridlock_MenuSelection{}, gridlock_FrontNavigation{} { title = true; tab = GU_FOOT; }
  enum Page { HOME, KEYS, OPTIONS, STATS, CHART, PLACES } page = HOME;
  float t = 0;
  Tally tally;  // asked: QUIT in the middle of a game wants a second press. direct: the map was opened from the game and closes back into it
  bool shake = true, invert = false;
  int gain = 2, sky = 0;
  float startHour = 17.1f;  // options
  vec2 mouse{-1, -1};
  bool moved = false, press = false, click = false;
  float wheel = 0;  // from the window, in canvas units
  static const gridlock_FrontRules &rules() {
    static const auto profile = bloodCall<grid_front_rules>();
    return profile;
  }
  static float gainOf(int i) { return rules().speed[i]; }
  void tick_(float p = 1.6f) { snd.play(SX_CLICK, .30f, 0, p); }
  void point(float x, float y) {
    vec2 q{x * ink.H * ink.pw / std::max(1, ink.ph), y * ink.H};
    if (len(q - mouse) > .3f) {
      mouse = q;
      moved = true;
    }
  }  // x and y as shares of the picture

  // ---- a flight over the city ----
  struct Leg {
    vec3 e0, e1, a0, a1;
    float fov, hour, len;
  };
  int leg = -1;
  float legT = 0;
  vec3 focus{-33, 0, -1};
  static const std::vector<Leg> &legs() {
    static const std::vector<Leg> L = {
        {{-812, 21, 420}, {-742, 33, -150}, {-330, 74, 90}, {-140, 92, -420}, .92f, 18.75f, 13},  // up the Hudson, past the ship and the piers
        {{bwayX(330) + 6, 9, 372}, {bwayX(60), 26, 96}, {bwayX(60) - 2, 32, 60}, {bwayX(-160) - 8, 34, -170}, 1.05f, 21.3f, 12},  // Times Square after dark
        {{-452, 60, -694}, {-905, 80, -728}, {-900, 58, -775}, {-1500, 72, -772}, .95f, 18.95f, 13},                              // the bridge, into the sunset
        {{505, 74, -1290}, {600, 112, -960}, {620, 66, -700}, {700, 84, 100}, .90f, 18.4f, 12},  // the park and the wall of towers behind it
        {{1120, 34, 384}, {700, 11, 381}, {500, 26, 380}, {-300, 34, 376}, .82f, 18.9f, 12}};    // 42nd Street, straight into the sun
    return L;
  }
  // Called once per frame on the title. Cuts happen in the dark, where a moment's wait for the new surroundings does not show.
  View fly(float dt) {
    const auto &L = legs();
    legT += dt;
    if (leg < 0 || legT >= L[leg].len) {
      leg = (leg + 1) % (int)L.size();
      legT = 0;
      const Leg &l = L[leg];
      focus = {(l.e0.x + l.a0.x) * .5f, 0, (l.e0.z + l.a0.z) * .5f};
      gEnv.hour = l.hour;
      W.stream(focus, {0, 0, 0}, true);
    }
    const Leg &l = L[leg];
    float u = legT / l.len, w = u + .06f * sinf(u * TAU);
    View v;
    v.eye = lerp(l.e0, l.e1, w);
    v.at = lerp(l.a0, l.a1, w) + vec3{0, 1.2f * sinf(t * .5f), 0};
    v.fov = l.fov;
    v.roll = .012f * sinf(t * .37f);
    v.fade = sat(legT * 1.5f) * sat((l.len - legT) * 1.8f);
    vec3 d = norm(flat(v.at - v.eye));
    focus = flat(v.eye) + d * std::min(70.f, len(flat(v.at - v.eye)) * .5f);
    gEnv.hour = l.hour;
    return v;
  }
  static bool infantryWar() {  // GRIDLOCK_WAR_CLASSIC=1 brings the tanks and jets back
    const char *classic = getenv("GRIDLOCK_WAR_CLASSIC");
    return !classic || strcmp(classic, "1");
  }
  void leave() {
    fps.clearFlight();
    title = false;
    leg = -1;
    gEnv.hour = startHour;
    W.stream(hero.p, {0, 0, 0}, true);
    if (warAt) war.start(infantryWar());
    if (blockAt) block.start(smallAt);
    smallAt = false;
    warAt = blockAt = false;
    hud.t = hud.playT = 0;
    hud.guideWas = -1;
  }  // from the title into the game

  // ---- what the options do ----
  void apply(float dt) {
    const gridlock_FrontClimate before{t, gEnv.rain, gEnv.wet, gEnv.fog};
    const auto now = bloodCall<grid_front_weather>(&before, gSmallBlock ? 1 : sky, dt);
    t = now.time;
    gEnv.rain = now.rain;
    gEnv.wet = now.wet;
    gEnv.fog = now.fog;
  }
  static int dayPart(float h) { return bloodCall<grid_menu_daypart>(h); }
  void option(int i, int d) {
    float &hour = title ? startHour : gEnv.hour;
    gridlock_OptionValues values{
        gain, sky, quality, fps.wide, fps.bodycam, gEnv.season, leaves, hour,
        snd.music.load(), shake, invert, fx.bloodOn, fps.bob, bool(gHudHC), gPace.film, gEnv.stopped, police.off, hud.cinematic};
    const auto effects = bloodCall<grid_menu_option>(&values, i, d);
    tick_(effects.pitch);
    // Write only the selected destination, especially for the audio thread's atomic flag.
    switch (i) {
      case 0: snd.music = values.music; break;
      case 1: shake = values.shake; break;
      case 2: invert = values.invert; break;
      case 3: gain = values.gain; break;
      case 4: hour = values.hour; break;
      case 5: sky = values.sky; break;
      case 7: fx.bloodOn = values.blood; break;
      case 8: fps.wide = values.wide; break;
      case 9: fps.bob = values.bob; break;
      case 10: fps.bodycam = values.bodycam; break;
      case 11: gEnv.season = values.season; break;
      case 12: leaves = values.leaves; break;
      case 13: gHudHC = values.contrast; break;
      case 14: gPace.film = values.film; break;
      case 15: gEnv.stopped = values.stopped; break;
      case 16: police.off = values.police_off; break;
      case 17: hud.cinematic = values.cinematic; break;
    }
    if (effects.quality) setQuality(values.quality);
    if (effects.density) density();
    if (effects.clear_police) police.clear();
  }
  static const int OPT_N = 18;
  static int row(int i) { return rules().order[i]; }
  static float pitch(float room) { return std::min(32.f, room / OPT_N); }
  int leaves=2;
  void density() { gLeafMul = rules().density[leaves]; }
  int quality = 2;  // low, medium, high, ultra
  void setQuality(int q) { R.setLevel(quality = q); }
  int maxWidth() const { return rules().width[quality]; }
  float sceneScale(int width) const { return std::min(1.f, (float)maxWidth() / width); }
  std::string optValue(int i) const {
    static const char *D[] = {"DAWN", "MORNING", "NOON", "AFTERNOON", "GOLDEN HOUR", "NIGHT", "MIDNIGHT"}, *S[] = {"AS IT COMES", "CLEAR", "RAIN", "FOG"},
                      *G[] = {"SLOW", "EASY", "NORMAL", "QUICK", "FAST"};
    static const char *season[]={"SUMMER","AUTUMN","WINTER","SPRING"}, *fall[]={"OFF","LIGHT","NORMAL","HEAVY"};
    if(i==11) return season[gEnv.season];
    if(i==12) return fall[leaves];
    if (i == 17) return hud.cinematic ? "ON" : "OFF";
    if(i==13) return gHudHC?"ON":"OFF";
    if(i==14) return gPace.film?"ON":"OFF";
    if (i == 15) return gEnv.stopped ? "STANDS STILL" : "RUNS";
    if (i == 16) return police.off ? "OFF" : "ON";
    if (i == 10) return fps.bodycam == 2 ? "ON + LIGHT" : fps.bodycam ? "ON" : "OFF";
    if (i == 9) return fps.bob ? "ON" : "OFF";
    if (i == 8) return fmt("%d", 70 + 5 * fps.wide);
    if (i == 7) return fx.bloodOn?"ON":"OFF";
    if (i == 6) return (const char *[]){"LOW", "MEDIUM", "HIGH", "ULTRA"}[quality];
    return i == 0   ? snd.music ? "ON" : "OFF"
           : i == 1 ? shake ? "ON" : "OFF"
           : i == 2 ? invert ? "ON" : "OFF"
           : i == 3 ? G[gain]
           : i == 4 ? D[dayPart(title ? startHour : gEnv.hour)]
                    : S[sky];
  }

  // ---- handling. Returns what the game should do ----
  enum Act { NOTHING, RESUME };
  struct Spot {
    float x, y, w, h;
    int id;
  };
  std::vector<Spot> spots;  // spots: what the mouse can hit, as drawn last
  gridlock_FrontContext context() const {
    return {title, saves.held.begun(), saves.lost, missions.cur >= 0, bool(gWar), bool(gBlock)};
  }
  std::vector<std::pair<const char *, int>> items(gridlock_FrontList *details = nullptr) const {
    static const char *labels[] = {"RESUME", "MAP", "CONTROLS", "STATS", "OPTIONS", "QUIT", "CONTINUE",
      "NEW GAME", "WAR ZONE", "GO TO", "TEST BLOCK", "CLASSIC", "START PLACE", "LEAVE THE WAR", "LEAVE THE BLOCK",
      "START OVER?", "QUIT AND LOSE IT?", "SAVE AND QUIT?", "SUNNY"};
    const auto c = context();
    const auto list = bloodCall<grid_front_list>(&c, page == HOME, sel, asked);
    std::vector<std::pair<const char *, int>> out;
    out.reserve(list.count);
    for (int i = 0; i < list.count; ++i) out.emplace_back(labels[list.labels[i]], list.ids[i]);
    if (details) *details = list;
    return out;
  }
  // The small print and label codes are decided together, before drawing the column.
  std::string note(int code) const {
    static const char *lines[] = {"", "Finish or drop the job you are on first.", "",
      "The new game takes the place of the saved one.", "The save file cannot be written on this Mac.",
      "The job you are on starts over next time.", "Next time you start at home, with all you have."};
    return code == 2 ? Saves::line(saves.held) : std::string(lines[code]);
  }
  // ---- where to begin ----
  struct Place {
    const char *name, *what;
    vec3 p;
    float yaw;
  };
  static const std::vector<Place> &places_() {
    static const std::vector<Place> P = {{"HELL'S KITCHEN", "Home. Delis, stoops and yellow cabs", {4, .2f, -5.5f}, -PI / 2},
                                         {"TIMES SQUARE", "Neon, crowds and traffic", {452, .2f, 150}, -PI / 2},
                                         {"CENTRAL PARK", "Lawns, trees and the pond", {(PARK_X0 + PARK_X1) * .5f, 2, -960}, -PI / 2},
                                         {"AIRPORT", "Runway, jets, planes and a helicopter", {-1118, NJ_LOW, -132}, PI * .75f},
                                         {"SMALL VILLAGE", "Cedar Ridge: a few houses under the hill", {Ridge::homes[1] + 2, Ridge::top + .1f, Ridge::front + 12}, -PI / 2},
                                         {"COUNTRYSIDE", "Woods above the river", {-1500, NJ_Y, 800}, PI / 2},
                                         {"HARBOR", "Boats, jet skis and helicopters", {-532, .2f, 936}, PI},
                                         {"PICK ON THE MAP", "Anywhere you like", {0, 0, 0}, 0}};
    return P;
  }
  // Puts him down on foot at the nearest free ground. A mark in the water means the bank next to it.
  static void travel(vec3 p, float yaw) {
    if (hero.veh >= 0) {
      Vehicle &c = cars.v[hero.veh];
      c.driver = DR_NONE, c.in = VehCtl(), c.in.hand = true;
    }
    if (hero.mode == PM_ENTER) player.stopEnter();
    p.x = clampf(p.x, MAP_X0 + 20, MAP_X1 - 20), p.z = clampf(p.z, MAP_Z0 + 20, MAP_Z1 - 20);
    auto dry = [](float x, float z) { return terrainY(x, z) > waterY(x, z) + .5f; };
    if (!dry(p.x, p.z)) {
      const vec3 c = p;
      bool found = false;
      for (float R = 6; R < 900 && !found; R += 6)
        for (int k = 0; k < 32 && !found; k++)
          if (const float x = c.x + R * cosf(k * TAU / 32), z = c.z + R * sinf(k * TAU / 32); x > MAP_X0 && x < MAP_X1 && z > MAP_Z0 && z < MAP_Z1 && dry(x, z)) p.x = x + 3 * cosf(k * TAU / 32), p.z = z + 3 * sinf(k * TAU / 32), found = true;
    }
    p.y = terrainY(p.x, p.z);
    W.stream(p, {0, 0, 0}, true);
    vec3 best = p;
    [&] {
      for (float R = 0; R < 90; R += 1.5f)
        for (int k = 0; k < (R > 0 ? 16 : 1); k++) {
          vec3 q{p.x + R * cosf(k * TAU / 16), 0, p.z + R * sinf(k * TAU / 16)}, n;
          if (!dry(q.x, q.z)) continue;
          const float land = terrainY(q.x, q.z);
          q.y = W.ground(q.x, q.z, land + 1.f).y;
          vec3 c = q;
          if (fabsf(q.y - land) > .7f || W.collide(c, .35f, .4f, 1.7f, n) || !W.clear(q + vec3{0, 1, 0}, q + vec3{0, 14, 0})) continue;  // under the open sky
          best = q;
          return;
        }
    }();
    player.toFoot(best, yaw);
    mcam.yaw = yaw, mcam.pitch = 0;
  }
  // From the title the saved game is taken up first. Out of the war the way leads through the city he left.
  Act begin(int place, const vec3 *at = nullptr) {
    if (title && saves.held.begun()) saves.resume();
    war.stop(), block.stop();
    const Place &q = places_()[place];
    travel(at ? *at : q.p, at ? hero.yaw : q.yaw);
    return RESUME;
  }
  bool warAt = false, blockAt = false, smallAt = false, sunny = false;  // what leave() has to see to once the title is gone
  enum Arrival { PAUSE_ENTRY = -1, MAP_MENU = -2, MAP_GAME = -3 };
  void go(int request) {
    static_assert(GU_FOOT == 0);
    const int guide = request == KEYS && !title ? hud.guide(hero.mode, hero.veh) : GU_FOOT;
    const auto arrival = bloodCall<grid_front_enter>(this, this, request, guide, GU_N);
    page = static_cast<Page>(arrival.page);
    if (arrival.hide_help) hud.help = false;
    if (arrival.open_map) {
      chart.choose = false;
      hud.book[Hud::L_MAP].done = true;
      chart.open(hero.p);
      mouse = {-1, -1};
    }
  }
  void openPause() { go(PAUSE_ENTRY); }
  void openMap(bool fromGame) { go(fromGame ? MAP_GAME : MAP_MENU); }
  int over() const {
    for (auto &s : spots)
      if (mouse.x >= s.x && mouse.x < s.x + s.w && mouse.y >= s.y && mouse.y < s.y + s.h) return s.id;
    return -1;
  }
  Act steer(Input &in, float dt) {
    pageT += dt;
    const bool mv = moved, ck = click;
    const float wh = wheel;
    moved = click = false;
    wheel = 0;
    if (in.hit[K_MUSIC]) option(0, 1);
    int at = over();
    if (page == CHART) {
      const auto keys = bloodCall<grid_chart_keys>(in.down, K_COUNT, in.hit, K_COUNT, direct, chart.choose);
      if (keys.leave) {
        tick_(1.3f);
        if (keys.resume) return RESUME;
        go(keys.places ? PLACES : HOME);
        chart.choose = false;
        return NOTHING;
      }
      if (keys.reset) {
        chart.look = {hero.p.x, hero.p.z};
        chart.cur = {ink.W * .5f, ink.H * .5f};
      }
      int s = chart.steer(dt, {keys.mx, keys.my}, keys.zoom, wh, mouse, mv, press, ck, keys.ok);
      if (s) snd.play(SX_CLICK, .5f, 0, s == 1 ? 1.2f : .8f);
      if (s == 3) return chart.choose = false, begin(0, &chart.chosen);
      return NOTHING;
    }
    static_assert(HOME == 0 && KEYS == 1 && OPTIONS == 2 && STATS == 3 && CHART == 4 && PLACES == 5 && OPT_N == 18);
    const auto c = context();
    const gridlock_FrontInput input{page, tab, opt, GU_N, page == PLACES ? (int)places_().size() : 0,
                                    at, mv, ck, mouse.x < valueX, quit};
    const auto choice = bloodCall<grid_front_flow>(this, &c, &input, in.hit, K_COUNT);
    tab = choice.tab;
    opt = choice.opt;
    for (int i = 0; i < choice.ticks; ++i) tick_();
    if (choice.choose) {
      in.down[K_OLLIE] = false;
      snd.play(SX_TAPE, .35f, 0, 1.5f);
    }
    if (choice.map) openMap(false);
    if (choice.restore) saves.resume();
    if (choice.restart) saves.anew();
    if (choice.put) saves.put(false);
    if (choice.stop_war) war.stop();
    if (choice.stop_block) block.stop();
    if (choice.start_war) war.start(infantryWar());
    if (choice.start_block) block.start();
    if (choice.schedule == 8) warAt = title;
    if (choice.schedule == 10 || choice.schedule == 18) {
      blockAt = title;
      smallAt = choice.schedule == 18;
    }
    quit = choice.quit;
    if (choice.begin_place) return begin(opt);
    if (choice.chart) {
      chart.choose = true;
      page = CHART, pageT = 0;
      chart.open(hero.p);
      mouse = {-1, -1};
      return NOTHING;
    }
    if (choice.delta) option(row(opt), choice.delta);
    if (choice.go >= 0) {
      go(static_cast<Page>(choice.go));
      if (choice.go == HOME) tick_(1.3f);
    }
    return choice.resume ? RESUME : NOTHING;
  }
  float valueX = 0;

  // ---- how it looks ----
  static vec4 C(unsigned h, float a = 1) { return Ink::C(h, a); }
  static void foot(const std::vector<KeyRow> &r) {
    float x = 60, y = ink.H - 36;
    for (auto &e : r) {
      x += ink.keys(x, y, e.k, 13) + 8;
      ink.text(FN_BODY, 16, x, y, C(Ink::PAPER), e.d, -1, Hud::ol(1.6f));
      x += ink.width(FN_BODY, 16, e.d) + 22;
    }
  }
  void logo(float x, float y, float z, float in) {  // the name of the game
    Ink::Turn r(ink, x, y, -.045f);
    const float w = ink.width(FN_STEN, z, "GRIDLOCK"), a = sat(in * 2);
    ink.spray(x + w + z * .72f, y - z * .02f, z * 1.30f, C(Ink::STOP, a), .35f);
    ink.spray(x + w + z * 1.5f, y + z * .34f, z * .62f, C(Ink::STOP, .9f * a), .8f);
    ink.brush(x - z * .28f, y - z * .60f, w + z * .62f, z * 1.16f, C(Ink::NIGHT, .88f * a), .58f, .99f * smooth(0, .45f, in));
    Ink::Fx f;
    f.ol = z * .052f;
    f.oc = C(Ink::NIGHT);
    f.drop = z * .055f;
    f.wear = z * .011f;
    f.low = C(0xf08c12);
    ink.text(FN_STEN, z, x, y, C(0xffd23e, smooth(.12f, .5f, in)), "GRIDLOCK", -1, f);
    {
      Ink::Turn q(ink, x + w, y, -.09f, lerp(1.5f, 1, smooth(.4f, .7f, in)));
      Ink::Fx g;
      g.ol = z * .055f;
      g.oc = C(Ink::NIGHT);
      g.drop = z * .05f;
      ink.text(FN_MARK, z * .90f, x + w * 1.03f, y + z * .10f, C(0xffffff, smooth(.4f, .6f, in)), "'02", -1, g);
    }
    float cw = (w + z * .1f) * smooth(.3f, .9f, in);
    ink.checkRow(x - 2, y + z * .60f, std::max(2.f, cw), z * .058f, a);
  }
  void column(float x, float y, float a) {
    Ink::Dim d(ink, a);
    gridlock_FrontList details;
    auto it = items(&details);
    float yy = y;
    const float line = title ? std::min(44.f,(ink.H-y-96.f)/(it.size()-1)) : 50.f;
    const float size = title ? std::min(34.f,line*.85f) : 36.f;
    for (int i = 0; i < (int)it.size(); i++) {
      const std::string small = note(details.notes[i]);
      bool on = i == sel && page == HOME, here = i == sel && page != HOME;
      float w = ink.width(FN_STEN, size, it[i].first), in = smooth(.03f * i, .18f + .03f * i, title ? t - .7f : pageT + (page == HOME ? 0 : 9)),
            xx = x - 36 * (1 - in);
      Ink::Dim q(ink, in);
      if (on) {
        ink.brush(xx - 88, yy - line*.54f, w + 186, line*1.08f, C(Ink::CAB), .13f + i * .17f, .98f);
        ink.text(FN_STEN, size+2, xx, yy, C(Ink::NIGHT), it[i].first);
      } else
        ink.text(FN_STEN, size, xx, yy, C(here ? Ink::CAB : Ink::PAPER, page == HOME || here ? 1 : .55f), it[i].first, -1, Hud::ol(2.6f, Ink::NIGHT, 2));
      if (page == HOME) spots.push_back({x - 26, yy - line*.5f, 260, line, i});
      if (!small.empty()) {
        ink.fit(FN_BODY, 17, xx, yy + 38, C(Ink::PAPER, .92f), small, ink.W - x - 20, -1, Hud::ol(2));
        yy += 26;
      }
      yy += line;
    }
  }
  void header(const char *s, float x, float y) {
    Ink::Turn r(ink, x, y, -.03f);
    float w = ink.width(FN_STEN, 58, s);
    ink.brush(x - 96, y - 43, w + 226, 86, C(Ink::CAB), .37f, .98f * smooth(0, .16f, pageT + .06f));
    ink.text(FN_STEN, 58, x, y, C(Ink::NIGHT), s);
  }
  void draw(const Snap &s, float dt) {
    const float W_ = ink.W, H = ink.H;
    spots.clear();
    if (page == CHART) {
      chart.big(s, dt);
      return;
    }
    if (title) {
      float a = smooth(0, .8f, t);
      ink.side(0, 0, W_ * .62f, H, C(Ink::NIGHT, .66f * a), C(Ink::NIGHT, 0));
      ink.grad(0, H - 150, W_, 150, C(Ink::NIGHT, 0), C(Ink::NIGHT, .7f * a));
    } else {
      ink.box(0, 0, W_, H, 0, C(Ink::NIGHT, .40f));
      ink.side(0, 0, W_ * .75f, H, C(Ink::NIGHT, .72f), C(Ink::NIGHT, 0));
    }
    const float bx = 392, bw = std::min(W_ - bx - 44, 900.f), by = title ? (page == OPTIONS ? 170 : 262) : 160,
                bh = std::min(H - by - 74, page == OPTIONS ? 84 + OPT_N * pitch(H - by - 74 - 84)
                                           : page == STATS ? 404.f
                                           : page == PLACES ? 60.f + 50 * places_().size()
                                                           : 999.f);
    if (title) {
      float z = std::min(142.f, W_ * .105f);
      if (page == HOME) {
        logo(66, 152, z, t * .8f);
        Hud::Fx f = Hud::ol(2);
        f.track = .06f;
        ink.text(FN_CAPS, 19, 70, 152 + z * .60f + 42, C(Ink::PAPER, smooth(.9f, 1.3f, t)), "MIDTOWN MANHATTAN.  ANY SET OF WHEELS.", -1, f);
      } else
        logo(66, 104, z * .72f, 9);
      column(74, page == HOME ? 327 : 270, 1);
    } else {
      header(page == HOME ? "PAUSED" : page == KEYS ? "CONTROLS" : page == STATS ? "STATS" : page == PLACES ? "GO TO" : "OPTIONS", 66, 88);
      column(74, 200, 1);
    }
    if (page == HOME) {
      foot({{"W S", "Choose"}, {"ENTER", "Select"}, title ? KeyRow{"MOUSE", "Works too"} : KeyRow{"ESC", "Back to the street"}});
      if (W_ < 660) return;
      if (!title)
        summary(W_ - 340, 200, 296);
      else {
        Hud::Fx f = Hud::ol(2, 0x101010, 1);
        ink.text(FN_TAPE, 19, W_ - 44, H - 36, C(0xf4f4ee, .8f * smooth(1, 1.5f, t)), "OCT 12 2002", 1, f);
      }
      return;
    }
    Ink::Dim in(ink, smooth(0, .12f, pageT));
    ink.plate(bx, by, bw, bh, .88f, 12);
    const int was = ink.guide;
    if (page == KEYS) ink.guide = tab, keys(bx, by, bw, bh), ink.guide = was;
    if (page == OPTIONS) options(bx, by, bw, pitch(H - by - 74 - 84));
    if (page == STATS) stats(bx, by, bw);
    if (page == PLACES)
      for (int i = 0; i < (int)places_().size(); i++) {
        const Place &q = places_()[i];
        const float y = by + 66 + i * 50;
        if (i == opt) ink.brush(bx + 12, y - 21, bw - 24, 42, C(Ink::CAB), .2f + i * .1f, .98f);
        ink.text(FN_STEN, 25, bx + 34, y, C(i == opt ? Ink::NIGHT : Ink::PAPER), q.name);
        ink.fit(FN_BODY, 17, bx + 290, y, C(i == opt ? Ink::NIGHT : Ink::PAPER, i == opt ? 1 : .75f), q.what, bw - 320);
        spots.push_back({bx + 12, y - 24, bw - 24, 48, 200 + i});
      }
    const float ex = bx + bw - 96;
    ink.text(FN_BODY, 15, ex + 40, by + 24, C(Ink::PAPER, .8f), "Back");
    ink.key(ex, by + 24, "ESC", 11.5f);
    spots.push_back({ex - 8, by + 6, 84, 36, 99});
    if (page == KEYS)
      foot({{"A D", "Other vehicles"}, {"ESC", "Back"}});
    else if (page == PLACES)
      foot({{"W S", "Choose"}, {"ENTER", "Start here"}, {"ESC", "Back"}});
    else if (page == OPTIONS)
      foot({{"W S", "Choose"}, {"A D", "Change"}, {"ESC", "Back"}});
    else
      foot({{"ESC", "Back"}});
  }
  void keys(float x, float y, float w, float h) {
    const KeySheet &k = keySheet(tab);
    float q = x + 22;
    for (int i = 0; i < GU_N; i++) {
      bool on = i == tab;
      ink.box(q, y + 12, 46, 40, 8, C(on ? Ink::CAB : 0x34313b));
      ink.icon(keySheet(i).icon, q + 23, y + 32, 27, C(on ? Ink::NIGHT : Ink::PAPER));
      spots.push_back({q, y + 10, 50, 44, 100 + i});
      q += 52;
    }
    ink.fit(FN_STEN, 25, q + 14, y + 33, C(Ink::PAPER), k.name, x + w - 100 - q);
    ink.checkRow(x + 22, y + 62, w - 44, 3.6f, .85f);
    float z = 16.5f;
    while (z > 11 && Hud::list(tab, 0, 0, w - 50, h - 92, z, false) > h - 92) z -= .5f;
    Hud::list(tab, x + 26, y + 84, w - 50, h - 92, z);
  }
  void options(float x, float y, float w, float dy) {
    static const char *N[OPT_N] = {"Music", "Camera shake", "Invert look", "Mouse speed", "Time of day", "Weather", "Graphics", "Blood effects", "Field of view", "Head bob", "Bodycam (FPS)", "Season", "Leaves & snow", "High contrast HUD", "Slow-motion kills", "Clock", "Police", "Cinematic HUD"};
    static const int I[OPT_N] = {IC_RADIO, IC_TAPE, IC_CHEV, IC_ARROW, IC_SUN, IC_RAIN, IC_STAR, IC_CROSS, IC_TAPE, IC_WALK, IC_TAPE, IC_SUN, IC_RAIN, IC_STAR, IC_TAPE, IC_SUN, IC_STAR, IC_TAPE};
    ink.text(FN_STEN, 25, x + 28, y + 32, C(Ink::CAB), "HOW YOU LIKE IT");
    ink.checkRow(x + 22, y + 56, w - 44, 3.6f, .85f);
    const float vw = 236, vx = x + w - vw - 30;
    valueX = vx + vw * .5f;
    for (int i = 0; i < OPT_N; i++) {
      float yy = y + 78 + dy * .5f + i * dy;
      bool on = i == opt;
      const int o = row(i);
      if (on) ink.box(x + 18, yy - dy * .55f, w - 36, dy * 1.1f, 8, C(0x34313b));
      ink.icon(I[o], x + 46, yy, 23, C(on ? Ink::CAB : Ink::PAPER));
      ink.text(FN_BODY, 21, x + 74, yy, C(Ink::PAPER), N[o]);
      ink.box(vx, yy - dy * .47f, vw, dy * .94f, 6, C(on ? Ink::CAB : 0x24222a));
      ink.text(FN_CAPS, 17, vx + vw * .5f, yy + .5f, C(on ? Ink::NIGHT : Ink::PAPER), optValue(o), 0);
      for (float s : {-1.f, 1.f}) ink.icon(IC_CHEV, vx + vw * .5f + s * (vw * .5f - 15), yy, 12, C(on ? Ink::NIGHT : Ink::DUST), Ink::Fx(), s * PI / 2);
      spots.push_back({x + 18, yy - dy * .5f, w - 36, dy, 200 + i});
    }
  }
  static std::string miles(double m) { return m * 6.2137e-4 < 10 ? fmt("%.2f mi", m * 6.2137e-4) : fmt("%.1f mi", m * 6.2137e-4); }
  std::vector<std::pair<const char *, std::string>> figures() const {
    const Tally &q = tally;
    int sec = (int)q.secs;
    return {{"Time on the street", sec >= 3600 ? fmt("%d:%02d:%02d", sec / 3600, sec / 60 % 60, sec % 60) : fmt("%d:%02d", sec / 60, sec % 60)},
            {"Cash", "$" + commas(hero.cash)},
            {"Money made", "$" + commas(q.earned)},
            {"Best combo", commas(sk8.best)},
            {"Biggest jump", fmt("%.1f s", q.air)},
            {"Top speed", fmt("%.0f mph", q.top)},
            {"Rides taken", fmt("%d", q.stolen)},
            {"Crashes", fmt("%d", q.crashes)},
            {"Wrecks", fmt("%d", q.wrecks)},
            {"Busted", fmt("%d", q.busts)},
            {"Wiped out", fmt("%d", q.wipes)},
            {"Trick score", commas(sk8.score)},
            {"Tricks landed", commas(gTrickTotal)},
            {"Courier streaks", fmt("%d", missions.streakBest)}};
  }
  void summary(float x, float y, float w) {
    auto f = figures();
    const int pick[] = {0, 1, 3, 4, 6, 7};
    float h = 58 + 6 * 29.f;
    ink.plate(x, y - 28, w, h, .80f, 10);
    ink.text(FN_STEN, 20, x + 18, y - 6, C(Ink::CAB), "SO FAR");
    ink.checkRow(x + 16, y + 10, w - 32, 3, .8f);
    for (int i = 0; i < 6; i++) {
      float yy = y + 34 + i * 29;
      ink.text(FN_BODY, 17, x + 18, yy, C(Ink::PAPER), f[pick[i]].first);
      ink.text(FN_STEN, 20, x + w - 18, yy, C(0xffffff), f[pick[i]].second, 1);
    }
    if (!gDash.task.empty()) {
      const int was = ink.guide;
      ink.guide = Hud::guide(hero.mode, hero.veh);  // the keys of what he was doing, not those of the menu
      const auto l = Hud::set(18, gDash.task, w - 60);
      float yy = y - 28 + h + 12, hh = 16 + l.size() * 22.f;
      ink.plate(x, yy, w, hh, .80f, 7);
      ink.stripes(x, yy, 9, hh, 0, 11, C(Ink::CAB), C(Ink::NIGHT));
      for (size_t i = 0; i < l.size(); i++) Hud::lay(l[i], x + 24, yy + 19 + i * 22, 18, C(Ink::PAPER));
      ink.guide = was;
    }
  }
  void stats(float x, float y, float w) {
    auto f = figures();
    ink.text(FN_STEN, 25, x + 28, y + 32, C(Ink::CAB), "THE STORY SO FAR");
    ink.checkRow(x + 22, y + 56, w - 44, 3.6f, .85f);
    float cw = (w - 56) / 2;
    for (size_t i = 0; i < f.size(); i++) {
      float xx = x + 28 + (i % 2) * cw, yy = y + 92 + (i / 2) * 37;
      ink.fit(FN_BODY, 18, xx, yy, C(Ink::PAPER), f[i].first, cw * .56f);
      ink.text(FN_STEN, 24, xx + cw - 26, yy, C(0xffffff), f[i].second, 1);
      ink.box(xx, yy + 17, cw - 26, 1.2f, 0, C(Ink::DUST, .35f));
    }
    float yy = y + 92 + 6 * 37 + 18;
    double all = 1;
    for (double q : tally.way) all += q;
    static const char *N[4] = {"On foot", "On a board", "At the wheel", "On two wheels"};
    static const unsigned K[4] = {0x86c8ff, Ink::GO, Ink::CAB, 0xff7a4a};
    static const int I[4] = {IC_WALK, IC_BOARD, IC_CAR, IC_MOTO};
    float xx = x + 28, bw = w - 56;
    ink.box(xx, yy, bw, 12, 6, C(0x34313b));
    for (int i = 0; i < 4; i++) {
      float q = (float)(tally.way[i] / all) * bw;
      if (q > 1) ink.box(xx, yy, q, 12, 3, C(K[i]));
      xx += q;
    }
    float qw = bw / 4;
    for (int i = 0; i < 4; i++) {
      float px = x + 28 + i * qw;
      ink.icon(I[i], px + 11, yy + 40, 22, C(K[i]));
      ink.fit(FN_BODY, 15, px + 28, yy + 32, C(Ink::PAPER, .85f), N[i], qw - 34);
      ink.text(FN_STEN, 18, px + 28, yy + 50, C(0xffffff), miles(tally.way[i]));
    }
  }

  // ---- the end of the story: names, numbers and what is left, rolling past on the right while the game goes on ----
  void credits(float t) {
    struct Row {
      int kind;
      std::string a, b;
    };
    std::vector<Row> l;
    auto big = [&](const char *s) { l.push_back({0, s, ""}); };
    auto row = [&](const std::string &a, const std::string &b) { l.push_back({1, a, b}); };
    auto one = [&](const char *s) { l.push_back({2, s, ""}); };
    auto gap = [&] { l.push_back({3, "", ""}); };
    big("THE BLOCK STAYS");
    one("Four parking spaces. One half pipe.");
    one("No bulldozers.");
    gap();
    big("WITH");
    row("Dex", "as the driver");
    row("Mina", "was right");
    row("Murray", "cried nine times");
    row("Mo", "still short two guys");
    row("Lorraine", "adopted a ferry");
    row("Vic Lazlo", "is editing. Do not call");
    row("Bea, Dot & Fay", "banned from bridge");
    row("Chip", "is learning to push");
    row("Preston Lott", "is looking for a space");
    gap();
    big("THE BILL");
    auto f = figures();
    for (int i : {0, 2, 4, 5, 6, 7, 8, 9, 10, 3}) row(f[i].first, f[i].second);
    gap();
    big("STILL OUT THERE");
    auto left = [&](const char *n, int a, int b) { row(n, a >= b ? "all of them!" : fmt("%d of %d", a, b)); };
    left("Lost tapes", places.tapes, TAPE_N);
    left("Stunt jumps", places.jumps, JUMP_N);
    left("Skate spots", __builtin_popcount(missions.beaten), SPOT_N);
    left("Street races", __builtin_popcount(missions.raced), RACE_N);
    left("Murray's Motors", missions.bought, STOCK_N);
    if (!missions.wanted.empty()) left("Adoption list", LIST_N - (int)missions.wanted.size(), LIST_N);
    gap();
    one("No quarters were harmed.");
    one("Several were spent.");
    gap();
    big("BUILT WITH");
    row("Cars", "vinish.dev, CC BY 4.0");
    gap();
    big("THANK YOU FOR PLAYING");
    one("The city is yours now.");
    one("Somebody has to skate it.");
    const float w = 390, x = ink.W - w - 26, y0 = 168, y1 = ink.H - 250;
    float y = y1 + 20 - t * 40, a = sat(t * .8f), end = y;
    for (auto &r : l) end += r.kind == 0 ? 46 : r.kind == 3 ? 34 : 28;
    a *= sat((end - y0) / 60);
    if (a <= 0) {
      missions.roll = -1;
      return;
    }
    ink.plate(x, y0 - 10, w, y1 - y0 + 20, .62f * a, 9);
    for (auto &r : l) {
      float h = r.kind == 0 ? 46 : r.kind == 3 ? 34 : 28, m = y + h * .5f, k = a * sat((m - y0 - 8) / 34) * sat((y1 - 8 - m) / 34);
      y += h;
      if (k <= .01f || r.kind == 3) continue;
      if (r.kind == 0)
        ink.fit(FN_STEN, 29, x + w * .5f, m, C(Ink::CAB, k), r.a, w - 40, 0);
      else if (r.kind == 2)
        ink.fit(FN_BODY, 18, x + w * .5f, m, C(Ink::PAPER, k), r.a, w - 40, 0);
      else {
        ink.text(FN_BODY, 17, x + 22, m, C(Ink::PAPER, .8f * k), r.a);
        ink.fit(FN_STEN, 18, x + w - 22, m, C(0xffffff, k), r.b, w - 60 - ink.width(FN_BODY, 17, r.a), 1);
      }
    }
  }

  // The picture that stands while the city is being put up; k: how much of it is done. The name is where the title will have it.
  void loading(float k, GLuint fb, int pw, int ph) {
    Renderer::tex(TU_NOISE, GL_TEXTURE_2D, R.noise);
    ink.begin(fb, pw, ph);
    const float z = std::min(142.f, ink.W * .105f);
    ink.box(0, 0, ink.W, ink.H, 0, C(0x14131a), C(0x2a2430));
    ink.box(0, ink.H - 86, ink.W, 86, 0, C(0x0d0c11));
    logo(66, 152, z, 1);
    Hud::Fx f;
    f.track = .06f;
    ink.text(FN_CAPS, 19, 70, ink.H - 112, C(Ink::PAPER),
             k < .55f   ? "MIXING PAINT"
             : k < .76f ? "POURING ASPHALT"
             : k < .92f ? "WAXING CARS"
                        : "WAKING EVERYBODY UP",
             -1, f);
    const int n = 24;
    const float w = (ink.W - 140) / n;
    for (int i = 0; i < n; i++) {
      const float a = sat(k * n - i);
      ink.box(70 + i * w, ink.H - 50, w * .56f, 14, 2, C(Ink::CAB, .16f + .84f * a));
    }
    ink.flush();  // the dashes of a road
  }

  // ---- everything flat, once per frame ----
  void paint(bool play, bool tape, const Snap &s, const View &v, float dt, GLuint fb, int pw, int ph) {
    ink.begin(fb, pw, ph);
    if (play) {
      ui.begin(pw, ph);
      if (fps.active() || (hero.mode == PM_CAR && player.aiming))
        viewmodel.hairs(v);
      else {
        const auto sight=player.sight(v);
        if (hero.mode==PM_FOOT && hero.weapon>=WP_PISTOL && (fps.hitT<.20f || fps.killT<.46f)) {
          const auto p=bloodCall<grid_sight_point>(&sight);
          if (p.depth>=.3f) viewmodel.impact(p.x,p.y);
        }
      }
      ui.flush(fb, pw, ph);
      hud.live(sk8, s, v, dt);
      hud.wheel(smooth(0, 1, gPace.wheel));
      if (hud.cinematic) hud.take(20,ink.H-164,132,150);
      else hud.take(20, ink.H - 206, 184, 206);
      Ink::Dim d(ink, (hero.dead || hero.busted ? sat(1 - hero.deadT * 2.5f) : 1.f) * (1 - hud.sceneA));
      if(gInside<0 && !gSmallBlock && pitMode().radar) {
        if (hud.cinematic) {
          Ink::Dim quiet(ink,.86f);
          chart.radar(s,v,dt,86,ink.H-96,54,ink.dim,true);
        } else chart.radar(s,v,dt,112,ink.H-112,84,ink.dim);
      }
    }
    if (play && places.dark() > 0) ink.box(0, 0, ink.W, ink.H, 0, Ink::C(0x000000, places.dark()));
    if (play && missions.roll > 5 && !missions.talking()) credits(missions.roll - 5);
    if (play) {
      saves.mark();
      hud.ending();
    }
    if (tape) hud.tape(replay, dt);
    if (!play && !tape) draw(s, dt);
    ink.flush();
  }
};
static Front front;
// ---- between the running game and the file ------------------------------------
// take() reads everything SaveData knows out of the modules, apply() puts it back: he stands outside home, healthy and unknown to the police, and the phone is
// about to ring. What a job was in the middle of is not kept.
void Saves::keep(SaveData &d) const {
  d.music = snd.music;
  d.shake = front.shake;
  d.invert = front.invert;
  d.gain = front.gain;
  d.sky = front.sky;
  d.season=gEnv.season; d.leaves=front.leaves; d.hudhc=gHudHC; d.cinematic=hud.cinematic;
  const gridlock_LiveSettings live{
      front.quality, fps.bodycam, gPace.film, gEnv.stopped, police.off, fps.on, fps.bob};
  const auto saved = grid_settings_keep(&live);
  if (blood_last_trap_code() != 0) {
    d.graphics = front.quality;
    d.slowmo = gPace.film;
    d.clock = !gEnv.stopped;
    d.cops = !police.off;
    d.mute = ears.mute;
    d.view[0] = cam.mode;
    d.view[1] = mcam.mode;
    d.eye[0] = fps.on;
    d.eye[1] = fps.wide;
    d.eye[2] = int(fps.bob) | (fps.bodycam << 1);  // older files hold 0 or 1
    return;
  }
  d.graphics = saved.graphics;
  d.slowmo = saved.slowmo;
  d.clock = saved.clock;
  d.cops = saved.cops;
  d.mute = ears.mute;
  d.view[0] = cam.mode;
  d.view[1] = mcam.mode;
  d.eye[0] = saved.first;
  d.eye[1] = fps.wide;
  d.eye[2] = saved.flags;
}
void Saves::options() const {
  const SaveData &d = held;
  snd.music = d.music;
  front.shake = d.shake;
  front.invert = d.invert;
  front.gain = d.gain;
  front.sky = d.sky;
  gEnv.season=d.season; front.leaves=d.leaves; front.density(); gHudHC=d.hudhc; hud.cinematic=d.cinematic;
  const gridlock_StoredSettings saved{d.graphics, d.slowmo, d.clock, d.cops, d.eye[0], d.eye[2]};
  const bool weakQuality = d.graphics < 0 && weakChip();
  const auto live = grid_settings_load(&saved, weakQuality);
  if (blood_last_trap_code() != 0) {
    front.setQuality(d.graphics < 0 ? weakQuality ? 0 : 2 : d.graphics);
    gPace.film = d.slowmo;
    gEnv.stopped = !d.clock;
    police.off = !d.cops;
    ears.mute = d.mute;
    cam.mode = d.view[0];
    mcam.mode = d.view[1];
    fps.on = d.eye[0];
    fps.wide = d.eye[1];
    fps.bob = d.eye[2] & 1;
    fps.bodycam = d.eye[2] >= 0 && d.eye[2] <= 5 ? (d.eye[2] >> 1) : 0;
    front.startHour = d.hour;
    hud.seeded = false;
    return;
  }
  front.setQuality(live.quality);
  gPace.film = live.film;
  gEnv.stopped = live.stopped;
  police.off = live.police_off;
  ears.mute = d.mute;
  cam.mode = d.view[0];
  mcam.mode = d.view[1];
  fps.on = live.first;
  fps.wide = d.eye[1];
  fps.bob = live.bob;
  fps.bodycam = live.bodycam;
  front.startHour = d.hour;
  hud.seeded = false;
}
void Saves::anew() {
  const float selectedHour = grid_settings_new_hour(front.startHour, held.hour, SaveData().hour);
  if (blood_last_trap_code() != 0) {
    if (front.startHour == held.hour) front.startHour = SaveData().hour;
    start(false);
    return;
  }
  front.startHour = selectedHour;
  start(false);
}
std::array<long, 10> Saves::marks() const {
  long w = 0;
  for (int k : missions.wanted) w |= 1L << k;
  return {(long)missions.done,
          missions.bought,
          (long)missions.owns.size(),
          (long)missions.beaten,
          (long)missions.raced,
          (long)(missions.best * 100),
          w,
          places.tapes,
          places.jumps,
          places.spent};
}
SaveData Saves::take() const {
  SaveData d;
  keep(d);
  const Missions &M = missions;
  const Tally &q = front.tally;
  d.jobs = M.done;
  d.cash = hero.cash;
  d.weapon = hero.weapon;
  d.nades = hero.nades;
  d.armor = hero.armor;
  d.guns = 0;
  for (int i = 0; i < WP_N; i++) {
    d.guns |= (uint64_t)hero.has[i] << i;
    d.ammo[i] = hero.ammo[i];
    d.mag[i] = fps.mag[i];
  }
  d.rides = M.owns;
  d.pick = (int)M.pick;
  d.bought = M.bought;
  d.gone = M.giftGone;
  d.asked = M.pitched;
  for (int k : M.wanted) d.list |= 1ull << k;
  d.races = M.raced;
  d.spots = M.beaten;
  d.lap = M.best;
  for (int i = 0; i < TAPE_N; i++) d.tapes |= (uint64_t)places.tape[i] << i;
  for (int i = 0; i < JUMP_N; i++) d.jumps |= (uint64_t)places.jump[i] << i;
  d.score = sk8.score;
  d.combo = sk8.best;
  d.skated = sk8.spots;
  d.hour = replay.on && hour >= 0 ? hour : gEnv.hour;
  d.secs = q.secs;
  std::copy(q.way, q.way + 4, d.way);
  d.earned = q.earned;
  d.stolen = q.stolen;
  d.crashes = q.crashes;
  d.wrecks = q.wrecks;
  d.busts = q.busts;
  d.wipes = q.wipes;
  d.air = q.air;
  d.top = q.top;
  for (int i = 0; i < Hud::L_N; i++) {
    d.known |= (uint64_t)hud.book[i].done << i;
    d.told[i] = hud.book[i].told;
  }
  d.coach[0] = hud.hint;
  d.coach[1] = (int)hud.did;
  d.coach[2] = (int)std::min(99.f, hud.prompts);
  d.tricks = gTrickTotal;
  d.streakBest = M.streakBest;
  d.days = gDay;
  d.chalDay = gChalDay;
  d.chalKind = gChalKind;
  d.chalProg = gChalProg;
  d.chalDone = gChalDone;
  d.gear[0] = gGear[0];
  d.gear[1] = gGear[1];
  d.gear[2] = gGear[2];
  d.gearOwned = gGearOwned;
  d.pinned = gDash.pinOn;
  d.pin[0] = gDash.pin.x;
  d.pin[1] = gDash.pin.z;
  d.mend();
  return d;
}
void Saves::apply(const SaveData &d) {
  W.restore({}); // Building damage is local to this run.
  gBodies.clearSevers();
  Missions &M = missions;
  if (hero.mode == PM_ENTER) player.stopEnter();
  if (hero.veh >= 0) {
    cars.v[hero.veh].driver = DR_NONE;
    cars.v[hero.veh].in = VehCtl();
  }
  M.clean();
  M.cur = -1;
  M.story = M.rerun = M.face = M.fresh = M.enter = false;
  M.after = nullptr;
  M.failed = M.save.m = -1;
  M.failT = M.restT = 0;
  M.call.clear();
  M.callT = 2.5f;
  M.awake = 0;
  M.roll = -1;
  M.dawn = 24;
  for (auto &a : M.act) a.on = false;
  for (auto &a : M.host) a.on = false;
  M.race = Race();
  M.done = M.told = (uint32_t)d.jobs;
  M.bought = d.bought;
  M.pitched = d.asked;
  M.raced = (uint32_t)d.races;
  M.beaten = (uint32_t)d.spots;
  M.best = d.lap;
  M.wanted.clear();
  for (auto &q : LIST)
    if (d.list >> q.kind & 1) M.wanted.push_back(q.kind);
  if (M.gift.i >= 0 && cars.v[M.gift.i].on && cars.v[M.gift.i].gen == M.gift.gen) cars.remove(M.gift.i);
  M.gift = Missions::Slot();
  M.owns = d.rides;
  M.pick = d.rides.empty() ? 0 : (size_t)d.pick;
  M.garage = d.rides.empty() ? (int)VK_SPORT : d.rides[M.pick].first;
  M.garageCol = d.rides.empty() ? 0xd8201a : d.rides[M.pick].second;
  M.giftGone = d.gone && d.rides.empty();
  places.tapes = places.jumps = places.rage = 0;
  for (int i = 0; i < TAPE_N; i++) places.tapes += places.tape[i] = d.tapes >> i & 1;
  for (int i = 0; i < JUMP_N; i++) places.jumps += places.jump[i] = d.jumps >> i & 1;
  for (float &b : places.back) b = 0;
  places.coins.clear();
  places.spray = places.fly = -1;
  places.dipT = places.landT = -1;
  places.dipDo = nullptr;
  places.freebie = places.camOn = places.wasUp = false;
  places.rageT = 0;
  places.rageSum = 0;
  police.clear();
  hero.dead = hero.busted = false;
  hero.deadT = hero.heat = hero.aim = 0;
  hero.hp = hero.stamina = 1;
  hero.cash = d.cash;
  hero.armor = d.armor;
  hero.weapon = d.weapon;
  hero.nades = d.nades;
  for (int i = 0; i < WP_N; i++) {
    hero.has[i] = d.guns >> i & 1;
    hero.ammo[i] = d.ammo[i];
    fps.mag[i] = d.mag[i];
  }
  sk8.cb = Combo();
  sk8.score = d.score;
  sk8.best = d.combo;
  sk8.spots = d.skated;
  sk8.recent.clear();
  gTrickTotal = d.tricks;
  M.streakBest = d.streakBest;
  gDay = d.days;
  gChalDay = d.chalDay;
  gChalKind = d.chalKind;
  gChalProg = d.chalProg;
  gChalDone = d.chalDone;
  gGear[0] = d.gear[0];
  gGear[1] = d.gear[1];
  gGear[2] = d.gear[2];
  gGearOwned = d.gearOwned;
  gearCalc();
  gInside = -1;
  gShopMenu = false;
  gEnv.hour = d.hour;
  Tally &q = front.tally;
  q = Tally();
  q.secs = d.secs;
  std::copy(d.way, d.way + 4, q.way);
  q.earned = d.earned;
  q.cashWas = d.cash;
  q.stolen = d.stolen;
  q.crashes = d.crashes;
  q.wrecks = d.wrecks;
  q.busts = d.busts;
  q.wipes = d.wipes;
  q.air = d.air;
  q.top = d.top;
  gDash.big.clear();
  gDash.line.clear();
  gDash.bigT = gDash.lineT = gDash.tipT = 0;
  gDash.pinOn = d.pinned;
  gDash.pin = {d.pin[0], 0, d.pin[1]};
  for (int i = 0; i < Hud::L_N; i++) {
    hud.book[i].done = d.known >> i & 1;
    hud.book[i].told = d.told[i];
    hud.book[i].at = -999;
  }
  hud.lesson = -1;
  hud.hint = d.coach[0];
  hud.did = (unsigned)d.coach[1];
  hud.prompts = d.coach[2];
  hud.hintT = hud.hintDone = 0;
  hud.cash = hud.cashFrom = (double)d.cash;
  hud.gain = 0;
  hud.shown = (double)d.score;
  hud.weapWas = d.weapon;
  hud.starsWas = 0;
  hud.seeded = false;
  const vec3 p = SAFE.p + yawDir(SAFE.yaw) * 2.6f;
  W.stream(p, {0, 0, 0}, true);
  player.fadeT = 0;
  player.toFoot(Player::freeNear(onLand(p), p.y + .5f), 0);
  mcam.yaw = cam.yaw = hero.yaw;
}
