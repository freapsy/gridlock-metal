// ============================================================================
//  18. MISSIONS
//      Twelve jobs that lead into one another, and the machinery they share:
//      the cast, talking scenes, mission cars, computer rivals and races.
// ============================================================================

enum CastId { C_DEX, C_MINA, C_MURRAY, C_LORRAINE, C_MO, C_VIC, C_CHIP, C_LOTT, C_BEA, C_DOT, C_FAY, C_FARE, C_ROLES };
static const char *CAST_NAME[C_ROLES] = {"DEX", "MINA", "MURRAY", "LORRAINE", "MO", "VIC LAZLO", "CHIP", "PRESTON LOTT", "BEA", "DOT", "FAY", "FARE"};
static Look castLook(int who, uint32_t seed = 0) {
  Rng r(100 + who);
  if (who == C_FARE) {
    Rng q(seed);
    return randomLook(q);
  }
  Look l = citizenLook(r);
  l.bag = l.hold = l.hatT = l.beard = l.wear = 0;
  l.phones = l.open = l.stripes = l.skirt = l.capBack = l.glasses = l.fem = false;
  l.longS = true;
  l.belly = 0;
  l.scale = 1;
  l.shoeT = 1;
  l.sole = rgb(0x1c1a18);
  switch (who) {
    case C_MINA:
      l.fem = true;
      l.skin = rgb(0xb07a54);
      l.topT = 1;
      l.top = rgb(0xe8467c);
      l.pants = rgb(0x2a2c38);
      l.baggy = 1.3f;
      l.hatT = 1;
      l.hat = rgb(0xf5b52a);
      l.hairT = 1;
      l.hair = rgb(0x1a1210);
      l.shoeT = 0;
      l.shoe = rgb(0xf0ece0);
      l.sole = rgb(0xe8e0d0);
      l.scale = .95f;
      l.phones = true;
      break;
    case C_MURRAY:
      l.skin = rgb(0xd8a888);
      l.topT = 2;
      l.top = rgb(0x7a5a34);
      l.top2 = rgb(0xd8d0b8);
      l.open = true;
      l.pants = rgb(0x4a4238);
      l.hatT = 2;
      l.hat = rgb(0xf2b21a);
      l.hairT = 8;
      l.hair = rgb(0xb8b4ac);
      l.beard = 3;
      l.belly = .85f;
      l.shoe = rgb(0x2a1c14);
      l.glasses = true;
      break;
    case C_LORRAINE:
      l.fem = true;
      l.skin = rgb(0xe0b494);
      l.topT = 3;
      l.top = rgb(0x8a2a5a);
      l.pants = rgb(0x1c1a20);
      l.hairT = 5;
      l.hair = rgb(0xc8482a);
      l.shoe = rgb(0x18141a);
      l.wear = WR_SCARF;
      l.trim = rgb(0xe8c84a);
      l.glasses = true;
      l.scale = 1.02f;
      break;
    case C_MO:
      l.skin = rgb(0x6a4430);
      l.topT = 6;
      l.top = rgb(0x1a9a8a);
      l.trim = rgb(0xf0f0e8);
      l.pants = rgb(0x2a3a4a);
      l.hairT = 7;
      l.hair = rgb(0x120e0c);
      l.shoeT = 0;
      l.shoe = rgb(0xd8d8d0);
      l.bag = 4;
      l.bagC = rgb(0xe86a1a);
      l.wear = WR_SHORTS | WR_POUCH;
      break;
    case C_VIC:
      l.skin = rgb(0xdcb090);
      l.topT = 3;
      l.top = rgb(0xc8b080);
      l.pants = rgb(0x2c2826);
      l.hatT = 4;
      l.hat = rgb(0x3a2c24);
      l.hairT = 4;
      l.hair = rgb(0xd0ccc4);
      l.beard = 2;
      l.wear = WR_SCARF | WR_CAMERA;
      l.trim = rgb(0xa82a2a);
      l.shoe = rgb(0x3a2418);
      l.glasses = true;
      break;
    case C_CHIP:
      l.skin = rgb(0xe8bc9c);
      l.topT = 2;
      l.top = rgb(0xf5c518);
      l.pants = rgb(0x26282c);
      l.hatT = 7;
      l.hat = rgb(0xf5c518);
      l.wear = WR_VEST | WR_BELT;
      l.shoeT = 2;
      l.shoe = rgb(0xe8b81a);
      l.beard = 1;
      l.bulk = 1.15f;
      break;
    case C_LOTT:
      l.skin = rgb(0xecc4a8);
      l.topT = 4;
      l.top = rgb(0xe8e2d0);
      l.pants = rgb(0xe8e2d0);
      l.hairT = 8;
      l.hair = rgb(0xe8dcc0);
      l.wear = WR_TIE;
      l.trim = rgb(0xf5c518);
      l.shoe = rgb(0xf4f0e4);
      l.belly = .5f;
      break;
    case C_BEA:
    case C_DOT:
    case C_FAY:
      l.fem = true;
      l.skin = rgb(who == C_DOT ? 0x8a5a3c : 0xe8c4a8);
      l.topT = who == C_FAY ? 2 : 3;
      l.top = rgb(who == C_BEA ? 0x5a7ab8 : who == C_DOT ? 0xb84a6a : 0x6a9a5a);
      l.pants = rgb(0x54504a);
      l.hairT = who == C_DOT ? 9 : 5;
      l.hair = rgb(who == C_FAY ? 0xc8b8e0 : 0xe4e0dc);
      l.glasses = true;
      l.scale = .92f;
      l.wear = WR_SCARF;
      l.trim = rgb(0xf0e0c0);
      l.bag = 2;
      l.bagC = rgb(0xd8b0c0);
      l.shoe = rgb(0x6a4a3a);
      break;
    default:
      break;
  }
  return l;
}

// Somebody with a part to play. He keeps a short diary of where he was, so that replays show him there.
struct CastMember {
  struct Past {
    float t;
    vec3 p;
    float yaw, sp, ph;
  };
  bool on = false, vanish = false;
  int who = 0;
  Look look;
  vec3 p, to, home;
  float yaw = 0, face = 0, sp = 0, ph = 0, pace = 1.7f, stuck = 0;
  std::vector<Past> past;
  int tick = 0;
  void put(int w, vec3 at, float y, uint32_t seed = 0) {
    *this = CastMember();
    on = true;
    who = w;
    look = castLook(w, seed);
    p = to = home = onLand(at);
    yaw = face = y;
  }
  void walk(vec3 q, float v = 1.7f, bool gone = false) {
    to = q;
    pace = v;
    vanish = gone;
    stuck = 0;
  }
  bool there() const { return len(flat(to - p)) < .5f; }
  void step(float dt) {
    if (!on) return;
    vec3 w = flat(to - p);
    float d = len(w), want = d > .35f ? pace : 0;
    for (auto &c : cars.v)
      if (c.on && c.mode == VM_SIM && len2(c.p - p) < 64) {
        vec3 l = c.local(p + vec3{0, .8f, 0});
        float s = c.speed();
        if (fabsf(l.z) < c.s().half.z + .7f && l.x * sgn(s) > 0 && fabsf(l.x) < c.s().half.x + .8f + fabsf(s) * .8f && fabsf(s) > 2) {
          w = c.right() * (l.z >= 0 ? 1.f : -1.f);
          want = 4.5f;
          d = 9;
          if (tick % 90 == 0) snd.play(SX_SHOUT, .5f, 0, look.fem ? 1.6f : 1);
        }
      }  // out of the way of cars
    sp = damp(sp, want, 8, dt);
    if (d > .35f) {
      vec3 dir = norm(w), was = p, n;
      face = atan2f(dir.z, dir.x);
      p += dir * (std::min(sp, d * 4) * dt);
      W.collide(p, .27f, .42f, 1.6f, n);
      p.y = W.ground(p.x, p.z, p.y + .45f).y;
      if (len(p - was) < sp * dt * .3f) {
        if ((stuck += dt) > 1.2f) {
          p += vec3{-dir.z, 0, dir.x} * (dt * 2);
        }
        if (stuck > 5) p = onLand(to + vec3{0, .5f, 0});
      }
    } else if (vanish)
      on = false;
    yaw = lerpAng(yaw, face, 1 - expf(-9 * dt));
    ph += sp * dt * TAU / strideOf(std::max(.5f, sp));
    if (tick++ % 6 == 0) {
      if (past.size() > 600) past.erase(past.begin(), past.begin() + 200);
      past.push_back({gTime, p, yaw, sp, ph});
    }
  }
  void draw(MB &b, const Snap &s, const View &v, bool talking) const {
    NpcS n;
    n.id = (int16_t)(900 + who);
    n.p = p;
    n.yaw = yaw;
    n.phase = ph;
    n.speed = sp;
    if (replay.on) {
      if (past.empty() || s.t < past[0].t) return;
      for (size_t i = past.size(); i-- > 0;)
        if (past[i].t <= s.t) {
          const Past &a = past[i], &c = past[std::min(i + 1, past.size() - 1)];
          float k = c.t > a.t ? sat((s.t - a.t) / (c.t - a.t)) : 0;
          n.p = lerp(a.p, c.p, k);
          n.yaw = lerpAng(a.yaw, c.yaw, k);
          n.phase = lerp(a.ph, c.ph, k);
          n.speed = a.sp;
          break;
        }
    } else if (!on)
      return;
    float d = len(n.p - v.eye);
    if (d > 150) return;
    n.talk = talking ? 1.f : 0;
    const Skel sk = npcSkel(n, look, s);
    drawPerson(b, sk, look, lodFor(d));
    fx.feet(sk, d);
  }
};

// Somebody at the wheel of a mission car. Far from the player, where the streets are not loaded, the car glides along its route instead of being simulated, and
// one that is stuck out of sight gets free the same way.
struct Driver : gridlock_MissionDriver {
  Driver() : gridlock_MissionDriver{} { land = true; }
  Pilot ai;
  std::vector<gridlock_DynamicsVec> way;
  static bool loaded(vec3 p) {
    for (auto &t : W.tile)
      if (t->state == Tile::LIVE && t->dist(p) <= 0) return true;
    return false;
  }
  void drive(Vehicle &c, vec3 goal, vec3 goalV, float top, bool rude, float dt) {
    if (!c.wrecked && tick % 20 == 0) land = loaded(c.p) && loaded(c.p + c.fwd() * 12);
    auto point = [](vec3 v) -> gridlock_DynamicsVec { return {v.x, v.y, v.z}; };
    auto native = [](gridlock_DynamicsVec v) -> vec3 { return {v.x, v.y, v.z}; };
    auto route = [&] {
      const auto path = gMap.route(c.p, goal, c.fwd());
      way.clear();
      way.reserve(path.size());
      for (vec3 p : path) way.push_back(point(p));
    };
    auto *state = static_cast<gridlock_MissionDriver *>(this);
    gridlock_MissionDriveInput frame{point(c.p), point(hero.p), point(c.v), point(goal),
                                     c.speed(), c.up().y, c.health, top, dt, c.wrecked, false};
    auto evaluate = [&] {
      const gridlock_DynamicsVec empty{};
      return bloodCall<grid_mission_driver>(state, &frame, way.empty() ? &empty : way.data(), way.size());
    };
    auto motion = evaluate();
    if (motion.wrecked) {
      c.in = VehCtl();
      return;
    }
    c.health = motion.health;
    if (motion.physical) {
      c.mode = VM_SIM;
      c.engine = true;
      c.in = ai.drive(c, goal, goalV, top, rude, dt);
    } else {
      c.mode = VM_PARKED;
      c.in = VehCtl();
      if (motion.route_before) {
        route();
        frame.routed = true;
        motion = evaluate();
      }
      if (!motion.settle) return;
      c.p = native(motion.position);
      c.v = native(motion.velocity);
      c.w = {0, 0, 0};
      if (motion.steering)
        c.q = qlerp(c.q, qbasis(native(motion.direction), {0, 1, 0}), motion.blend);
      if (motion.check_room) {
        float nearest = 1e9f;
        for (const auto &o : cars.v)
          if (o.on && o.id != c.id) nearest = std::min(nearest, len(o.p - c.p));
        if (bloodCall<grid_mission_rejoin>(state, nearest)) {
          c.p.y = W.ground(c.p.x, c.p.z, c.p.y + 1).y + .05f;
          c.mode = VM_SIM;
          ai.reset();
        }
      }
    }
    if (motion.route_after) route();
  }
};

struct Race {
  struct Foe {
    int slot, at = 1, place = 0;
    float top;
    Driver d;
    bool in = false;
  };
  std::vector<vec3> gate;
  std::vector<Foe> foe;
  int at = 1, laps = 1, home = 0, place = 1;
  float t = 0, count = 3.6f, R = 10, liftT = 8;
  bool over = false;
  struct Mark {
    vec3 p, d;
    int at;
  };
  std::vector<Mark> trail;  // where the player drove, every eight meters, and the gate he was heading for
  vec3 g(int i) const { return gate[i % gate.size()]; }
  int last() const { return laps > 1 ? (int)gate.size() * laps : (int)gate.size() - 1; }
  std::vector<gridlock_RaceOpponent> rivals;  // reused across both phases of a race tick
};

struct Def {
  const char *name;
  int who;
  vec3 at;
  float yaw;
  int need[3];
  long pay;
  bool phone;
  const char *call;
};
// ---- the jobs: who gives them, where he stands, what must be done before ----
static const Def DEF[] = {
    {"BLOCK PARTY", C_MINA, {-38, 1, 8.4f}, -PI / 2, {-1, -1, -1}, 100, true, nullptr},
    {"MURRAY'S BIG YELLOW HEART",
     C_MURRAY,
     {-77.2f, 1, 20},
     PI,
     {0, -1, -1},
     400,
     false,
     "Dex, a cabbie named Murray is crying on Tenth Avenue. It is scaring the pigeons. Go see what he wants."},
    {"TENDER LOVING CHROME",
     C_LORRAINE,
     {-78.1f, 1, -27.7f},
     0,
     {1, -1, -1},
     2500,
     true,
     "This is a friend of Murray's. Do not talk. There is a pay phone on Tenth by 48th Street. Be next to it, hon."},
    {"ZOOM ZOOM",
     C_MO,
     {253.5f, 1, 200},
     0,
     {1, -1, -1},
     700,
     false,
     "Yo, Dex? Mo, Zoom Zoom Couriers. Six guys called in sick, and I have four guys. Eighth Avenue and 44th. Bring legs."},
    {"NO PARKING ANY TIME",
     C_MO,
     {429.5f, 1, 126},
     0,
     {3, -1, -1},
     2000,
     false,
     "It's Mo. The Boot Boys clamped my bikes. My BICYCLES, Dex. Meet me in Times Square. We settle this on the road."},
    {"THUNDER AVENUE 3",
     C_VIC,
     {-280.5f, 1, 953.4f},
     0,
     {2, -1, -1},
     3000,
     false,
     "Dex? Vic Lazlo. Director. I saw you drive and I wept. 34th and Eleventh. Bring insurance, or do not mention insurance."},
    {"BUMPER CROP",
     C_LORRAINE,
     {-1646, 41, 161},
     PI,
     {2, -1, -1},
     4000,
     false,
     "Lorraine again, hon. That parking man, Lott, moved in next to my mother in Palisade Heights. Come see. I borrowed a bus."},
    {"THE WEDNESDAY BRIDGE CLUB",
     C_BEA,
     {98.6f, 1, -560},
     PI,
     {6, -1, -1},
     5000,
     false,
     "Hello dear, is this the driver? Three ladies need a lift to the bank and, a little later, very quickly, from it. Ninth and 54th."},
    {"NINE TONS OF QUARTERS",
     C_MURRAY,
     {-77.2f, 1, 20},
     PI,
     {4, 7, -1},
     8000,
     false,
     "Kid, it's Murray. Every quarter from every meter in Manhattan is driving around in ONE van. I need you to sit down before I say the rest."},
    {"CROSSTOWN",
     C_CHIP,
     {1800, 1, -771.6f},
     PI / 2,
     {4, -1, -1},
     5000,
     false,
     "This is Chip. Of the Boot Boys. Rematch. Real cars, First Avenue to the river. Loser writes the other guy's tickets."},
    {"WATER LANDING",
     C_VIC,
     {-480, 1, 21.6f},
     -PI / 2,
     {5, -1, -1},
     6000,
     false,
     "Vic here. The studio wants a bigger ending. I have a sports car, an aircraft carrier, and a permit for a picnic. Pier 86."},
    {"THE LOT",
     C_MINA,
     {-38, 1, 8.4f},
     -PI / 2,
     {8, 9, 10},
     25000,
     false,
     "Dex, it's Mina. Lott has papers. Bulldozers on Monday: our block is a nine-floor garage. Everyone is here. Come home."},
};
static const int DEF_N = sizeof DEF / sizeof *DEF;
// Places the jobs use.
static const vec3 AT_POUND{-184, 1, 121}, AT_MURRAY{-82.6f, 1, 26}, AT_GT{301, 1, -299.3f}, AT_COINS{-174.5f, 1, 124}, AT_OFFICE{1131, 1, -90},
    AT_BINGO{-101.5f, 1, -300}, AT_LIMO{136, 1, 117}, AT_BUS{-1651, 41, 172}, DECK_END{-698, 19, 46}, AT_TURN{-1560, 41, -440}, AT_CLIFF{-1384, 44, -440},
    AT_RIVER{-1250, 3, -440};
// What Murray sells, one thing at a time. It waits at the barricade outside home, and there is another one whenever he comes back without it.
static const struct {
  int kind;
  long price;
  unsigned col;
  const char *line;
} STOCK[] = {
    {VK_SPORTBIKE, 3000, 0x1c5ad8, "Never raced. It says so on the trophy. It's outside your place."},
    {VK_MUSCLE, 7000, 0xe8641a, "It gets nine miles to the gallon. Downhill. It's outside your place."},
    {VK_SPORT, 14000, 0x17181c, "Black, quiet, and the radio only plays the police. It's outside your place."},
    {VK_BUS, 40000, 0xf5b52a, "A bus. You bought a BUS. Kid, I have never been so proud. It's outside your place."},
    {VK_PRELUDE_R, 52000, 0x586e96, "Carbon hood. Real carbon, not the sticker. The kid who built it cried. It's outside your place."},
    {VK_NSX, 68000, HONDA_RED, "All aluminium, engine in the back, and it starts EVERY time. I don't trust it. It's outside your place."},
};
static const int STOCK_N = sizeof STOCK / sizeof *STOCK;
static const vec3 FLEET[] = {{-1676, 41, 128}, {-1692, 41, 128}, {-1708, 41, 128}, {-1676, 41, 157}, {-1692, 41, 157}, {-1716, 41, 143}};
static const std::vector<vec3> RUN_BIKES = {{440, 1, 166},    {440, 1, 330},     {352, 1, 375},     {0, 1, 375},       {-350, 1, 375},
                                            {-434, 1, 260},   {-434, 1, -38},    {-434, 1, -330},   {-499, 22, -600},  {-640, 36, -766},
                                            {-960, 44, -766}, {-1290, 43, -766}, {-1385, 41, -766}, {-1425, 41, -690}, {-1425, 41, -590}};
static const std::vector<vec3> RUN_CARS = {{1804, 1, -763}, {1584, 1, -765}, {1232, 1, -765}, {880, 1, -765}, {792, 1, -646}, {792, 1, -266}, {792, 1, 38},
                                           {792, 1, 330},   {704, 1, 375},   {352, 1, 375},   {0, 1, 375},    {-350, 1, 375}, {-434, 1, 260}, {-434, 1, 86}};

// ---- walk-in interiors: two rooms over the Hudson, reached through marked doors ----
// The rooms are Places::solid shells with their own meshes and props; the doors are
// beacons on the street. Inside: a keeper who sells gear, a dispatcher, a wall board
// that reads out your stats and a radio. Workers are pinned pedestrians.
struct Interiors {
  struct Room {
    vec3 door, p, keeper, board, radio;
    float keeperYaw;
    const char *name, *who;
    bool shop;
  };
  Room rooms[2] = {
      {{-32.f, .18f, 10.25f},
       {-820.f, 60.f, 120.f},
       {-.9f, 0, -3.75f},
       {-4.75f, 0, 1.5f},
       {-.6f, 0, -2.7f},
       PI / 2,
       "SECOND DECK",
       "MOE",
       true},
      {{639.f, .18f, 369.75f},
       {-820.f, 60.f, 260.f},
       {-2.6f, 0, -3.8f},
       {-4.75f, 0, 1.5f},
       {-2.6f, 0, -2.2f},
       PI / 2,
       "DEPOT OFFICE",
       "DISPATCH",
       false},
  };
  GpuMesh shopM, depotM;
  int keeperSlot[2] = {-1, -1};
  int out_ = 0;
  int sayI = 0;
  static const char *const DP[3];

  void init() {
    for (int i = 0; i < 2; i++) {
      Room &r = rooms[i];
      auto wall = [&](vec3 c, vec3 h) { Places::solid(r.p + c, h, 0); };
      wall({0, -.12f, 0}, {5.4f, .13f, 4.4f});   // the floor
      wall({0, 3.55f, 0}, {5.4f, .12f, 4.4f});   // the roof
      wall({-5.f, 1.75f, 0}, {.14f, 1.75f, 4.1f});   // back
      wall({5.f, 1.75f, 0}, {.14f,1.75f,1.25f}); // solid exit until E
      wall({5.f, 1.75f, -2.6f}, {.14f, 1.75f, 1.4f});  // front, either side of the door gap
      wall({5.f, 1.75f, 2.6f}, {.14f, 1.75f, 1.4f});
      wall({0, 1.75f, -4.f}, {5.1f, 1.75f, .14f});   // sides
      wall({0, 1.75f, 4.f}, {5.1f, 1.75f, .14f});
      wall({-4.58f,1.16f,-.2f},{.26f,1.16f,3.55f});
      wall({.2f,.96f,3.55f},{3.5f,.96f,.32f});
      if (r.shop) wall({.4f, .45f, -3.2f}, {1.4f, .45f, .3f});  // the counter
      else wall({-2.6f, .4f, -2.9f}, {1.1f, .4f, .5f});         // the dispatch desk
    }
    build();
  }
  void build() {
    Finish wall = S(0x2a2d33, M_PAINT, .8f), outside = S(0x3d4450, M_PAINT, .8f), floorF = S(0x55585c, M_SIDEWALK, .95f),
           wood = S(0x6a4a2c, M_WOOD, .9f), dark = S(0x17181c, M_PLAIN, .5f), glow = S(0xfff4d8, M_GLOW, .5f, .8f),
           deckA = S(0xd8d2c0, M_PAINT, .6f), deckB = S(0x2f8f86, M_PAINT, .6f), deckC = S(0xf5b52a, M_PAINT, .6f),
           mapc = S(0x1f3558, M_PLAIN, .9f), rug = S(0x8a4030, M_CLOTH, .9f);
    for (int i = 0; i < 2; i++) {
      Mesh m;
      MB b(&m);
      RoomRec rec;
      b.rec = &rec;
      b.X = mTrans(rooms[i].p);
      b.st = floorF;
      b.box({0, -.01f, 0}, {5.2f, .02f, 4.2f}, 4);
      b.st = outside;
      b.box({-5.f, 1.75f, 0}, {.16f, 1.8f, 4.15f});  // shell, seen from without
      b.box({5.f, 1.75f, -2.6f}, {.16f, 1.8f, 1.45f});
      b.box({5.f, 1.75f, 2.6f}, {.16f, 1.8f, 1.45f});
      b.box({0, 1.75f, -4.f}, {5.15f, 1.8f, .16f});
      b.box({0, 1.75f, 4.f}, {5.15f, 1.8f, .16f});
      b.box({0, 3.58f, 0}, {5.45f, .14f, 4.45f});
      b.st = wall;
      b.box({-4.9f, 1.75f, 0}, {.08f, 1.75f, 4.05f});  // the inside face of the back wall
      b.st = glow;
      for (float x : {-2.5f, 1.8f}) b.box({x, 3.4f, 0}, {.9f, .03f, .09f});
      if (rooms[i].shop) {
        b.st = wood;
        b.box({.4f, .45f, -3.2f}, {1.4f, .45f, .3f});  // the counter
        b.st = S(0x8a6a3c, M_WOOD, .85f);
        b.box({.4f, .92f, -3.2f}, {1.45f, .04f, .34f});
        b.st = deckA;
        b.box({-.6f, 1.0f, -3.28f}, {.18f, .1f, .02f});  // a deck on the counter
        b.st = dark;
        b.box({-.6f, 1.12f, -3.2f}, {.14f, .05f, .09f});  // the radio
        for (int d = 0; d < 3; d++) {  // decks on the back wall
          b.st = d == 0 ? deckB : d == 1 ? deckC : deckA;
          b.box({-4.72f, 1.3f + d * .5f, -2.2f + d * 1.3f}, {.03f, .22f, .09f});
        }
        b.st = S(0x8a6a3c, M_WOOD, .85f);
        b.box({-4.75f, 1.15f, -1.4f}, {.1f, .05f, 1.6f});  // the shelf they sit on
        b.st = rug;
        b.box({0, .015f, .9f}, {2.2f, .015f, 1.3f});
      } else {
        b.st = wood;
        b.box({-2.6f, .4f, -2.9f}, {1.1f, .4f, .5f});  // the desk
        b.st = dark;
        b.box({-2.6f, .86f, -2.95f}, {.16f, .06f, .1f});  // the radio, and a paper stack
        b.box({-1.9f, .84f, -2.8f}, {.12f, .03f, .16f});
        b.st = mapc;
        b.box({-4.86f, 2.f, -1.f}, {.04f, 1.05f, 1.7f});  // the wall map of the routes
        b.st = glow;
        b.box({-4.8f, 2.3f, -1.4f}, {.02f, .03f, .5f});
        b.box({-4.8f, 1.8f, -.2f}, {.02f, .03f, .4f});
        b.box({-4.8f, 2.f, .9f}, {.02f, .03f, .35f});
      }
      b.st = dark;  // the board both rooms share, for the numbers
      b.box({-4.86f, 2.f, 1.9f}, {.04f, .7f, 1.f});
      b.st = glow;
      b.box({-4.8f, 2.f, 1.9f}, {.02f, .55f, .85f});
      // Merchandising on the walls, leaving a clear path between the door, desk and board.
      auto box=[&](vec3 p,vec3 h,Finish f){b.st=f; b.box(p,h);};
      const Finish rim=S(0x383538,M_METAL,.46f), kraft=S(0xb28b61,M_CLOTH,.87f);
      const Finish accent=i?S(0xe38d2c,M_PAINT,.6f):S(0x239997,M_PAINT,.6f);
      const Finish strip=i?S(0xffcb84,M_GLOW,.5f,.83f):S(0x90ffec,M_GLOW,.5f,.72f);
      box({4.85f,1.72f,0},{.08f,1.77f,1.3f},wall);
      box({4.73f,1.22f,0},{.05f,1.22f,.74f},wood);
      box({4.64f,1.f,.55f},{.04f,.04f,.13f},rim);
      box({4.70f,2.64f,0},{.05f,.08f,.3f},strip);
      for(int side:{-1,1}){
        box({0,1.05f,side*3.82f},{4.85f,1.05f,.038f},i?wall:wood);
        box({0,2.1f,side*3.77f},{4.85f,.075f,.04f},accent);
        box({0,2.19f,side*3.77f},{4.85f,.014f,.04f},strip);
        box({0,.10f,side*3.76f},{4.85f,.10f,.04f},dark);
        box({0,3.29f,side*2.85f},{4.85f,.08f,.1f},rim);
        for(float x:{-3.1f,-1.2f,.7f,2.6f}) {
          box({x,3.14f,side*2.85f},{.085f,.12f,.09f},dark);
          box({x,3.01f,side*2.85f},{.071f,.01f,.077f},glow);
        }
      }
      for(int shelf=0;shelf<5;shelf++){
        float y=.15f+shelf*.43f;
        box({.2f,y,3.51f},{3.50f,.025f,.30f},dark);
        for(int j=0;j<14;j++){
          float x=-2.95f+j*.48f;
          float height=i?.12f+.021f*((j*11+shelf)%4):.084f;
          box({x,y+.025f+height,3.52f},{.208f,height,.245f},i?kraft:(j+shelf)%3?accent:deckA);
          box({x+.04f,y+.026f+height,3.27f},{.065f,.035f,.004f},deckA);
          box({x+.06f,y+.021f+height,3.264f},{.031f,.012f,.002f},dark);
        }
      }
      for(int j=0;j<5;j++) box({-3.23f+j*1.72f,1.03f,3.22f},{.025f,1.03f,.025f},rim);
      box({-4.79f,1.54f,0},{.065f,1.52f,3.78f},i?wall:wood);
      box({-4.66f,2.91f,0},{.065f,.12f,3.78f},accent);
      box({-4.63f,2.76f,0},{.06f,.018f,3.75f},strip);
      box({-4.65f,1.75f,2.32f},{.05f,.67f,1.05f},kraft);
      for(int j=0;j<9;j++){
        vec3 p={-4.58f,1.38f+.36f*(j/3),1.68f+.59f*(j%3)};
        box(p,{.01f,.14f,.22f},j%4?deckA:deckC);
        for(int k=0;k<4;k++)box(p+vec3{.015f,.068f-.032f*k,0},{.004f,.007f,k%2?.13f:.17f},dark);
      }
      if(!i) {
        const unsigned paint[]={0xbd4933,0xf1c233,0x183c50,0x239997,0xd5c5a0};
        for(int j=0;j<11;j++){
          float z=-3.32f+j*.402f;
          for(int row=0;row<2;row++) {
            vec3 c={-4.47f,.83f+row*1.16f,z};
            Finish coat=S(paint[(j+row*3)%5],M_PAINT,.46f);
            box(c,{.024f,.326f,.12f},coat);
            for(float q:{-1.f,1.f}){
              b.st=coat; b.cyl(c+vec3{-.024f,q*.326f,0},c+vec3{.024f,q*.326f,0},.12f,.12f,14);
              box(c+vec3{.03f,q*.22f,0},{.012f,.025f,.09f},rim);
              for(float o:{-1.f,1.f}) {
                b.st=deckA;
                vec3 a=c+vec3{.057f,q*.22f,o*.092f};
                b.cyl(a,a+vec3{0,0,o*.04f},.036f,.036f,10);
              }
            }
            box(c+vec3{.025f,0,0},{.004f,.082f,.11f},j%2?dark:deckC);
          }
        }
      } else {
        box({-4.61f,1.65f,-1.17f},{.055f,.93f,1.9f},mapc);
        for(int j=0;j<18;j++) box({-4.54f,1.65f,-2.9f+j*.2f},{.008f,.84f,j%4?.005f:.014f},deckA);
        for(int j=0;j<11;j++) box({-4.54f,.91f+j*.148f,-1.17f},{.007f,.006f,1.83f},deckB);
        for(int j=0;j<5;j++) box({-4.51f,1.05f+j*.296f,-2.1f+.4f*j},{.025f,.04f,.04f},deckC);
        for(int j=0;j<4;j++) {
          box({j*.81f,1.4f,-3.57f},{.38f,1.4f,.20f},j%2?mapc:rim);
          for(int k=0;k<6;k++)box({j*.81f,2.43f-.06f*k,-3.36f},{.19f,.012f,.01f},dark);
          box({j*.81f+.25f,1.4f,-3.33f},{.025f,.12f,.035f},deckA);
        }
      }
      for (Vtx &v : m.v) v.p = v.p - rooms[i].p;
      const vec3 lo = rooms[i].p + vec3{-4.85f, 0, -3.9f}, hi = rooms[i].p + vec3{4.85f, 3.46f, 3.9f};
      ::rooms.add(lo, hi, hi, hi, std::move(rec));
      (i == 0 ? shopM : depotM).upload(m);
    }
  }
  void staff(int i) {
    Room &r = rooms[i];
    vec3 kp = r.p + r.keeper;
    if (keeperSlot[i] >= 0 && keeperSlot[i] < (int)(sizeof life.npc / sizeof life.npc[0])) {
      Life::Npc &n = life.npc[keeperSlot[i]];
      if (n.on && len(n.p - kp) < .6f) return;
    }
    int j = life.settle(kp, r.keeperYaw, Life::M_STAND, Life::AC_VEND);
    if (j < 0) return;
    keeperSlot[i] = j;
    Life::Npc &n = life.npc[j];
    n.vendor = n.clerk = true;
    n.retail = r.shop;
    n.guts = .6f;
    n.look = roleLook(RL_CLERK, life.r);
    if (n.look.bag == 2 || n.look.bag == 3) n.look.bag = 0;
    n.lk = gWardrobe.put(n.look);
  }
  void tp(vec3 to, float yaw) {
    if (hero.mode == PM_BOARD) {
      sk8.pos = to;
      sk8.vel = {0, 0, 0};
      sk8.st = SK_GROUND;
      sk8.yaw = yaw;
      hero.p = sk8.pos;
      hero.v = sk8.vel;
    } else {
      player.toFoot(to,yaw);
    }
    hero.yaw = yaw;
    cam.init = false;
    mcam.yaw=yaw; mcam.pitch=0; mcam.init=true;
    snd.play(SX_DOOR, .6f);
  }
  void place(int i) {  // the actual move, hidden by the dip to black
    gShopMenu = false;
    if (i < 0) {
      const Room &r = rooms[out_];
      vec3 to = r.door + vec3{0,0,r.shop?-1.35f:1.35f};
      to.y = W.ground(to.x, to.z, to.y + 2).y + .05f;
      tp(to, r.shop?-PI/2:PI/2);
      gInside = -1;
      return;
    }
    const Room &r = rooms[i];
    out_ = i;
    vec3 to = r.p + vec3{3.4f, .05f, 0};
    tp(to, PI);  // facing into the room
    keeperSlot[i]=-1;  // Spawn after Life resets its previous district.
    gInside = i;
  }
  // A hold-up. A gun on anybody who sells something: his hands go up, he empties the till, and under the counter he has long pressed the button.
  gridlock_ShopHold hold{-1, 0, 0.f, -1.f, {}};
  struct Ledger : gridlock_ShopLedger {
    Ledger() : gridlock_ShopLedger{} {}
    void clear() { first = count = 0; deli_until = 0; }
  } robbed;
  bool empty(int id) const {
    return robbed.count && bloodCall<grid_shop_empty>(static_cast<const gridlock_ShopLedger *>(&robbed), id, gTime);
  }
  void holdup() {
    gridlock_ShopVendor vendors[NPC_N];
    size_t count = 0;
    for (int i = 0; i < NPC_N; ++i) {
      const auto &n = life.npc[i];
      if (n.on && n.vendor && n.mode == Life::M_HANDS)
        vendors[count++] = {n.id, len(n.p - hero.p), life.aimedAt(n), n.clerk, n.post};
    }
    if (!count && hold.id < 0 && hold.alarm <= 0) return;
    const auto point = [](vec3 p) -> gridlock_MapPosition { return {p.x, p.y, p.z}; };
    const gridlock_ShopFrame frame{point(hero.p), point(rooms[0].door), point(rooms[1].door), gInside, gTime, DT};
    gridlock_Rng random{life.r.s};
    const auto action = bloodCall<grid_shop_tick>(&hold, static_cast<gridlock_ShopLedger *>(&robbed),
                                                  &random, &frame, vendors, count);
    life.r.s = random.s;
    if (action.report) {
      const auto &p = action.alarm_at;
      police.crime(1.6f, 2, {p.x, p.y, p.z}, true);
      gDash.hint("The silent alarm went off. Police are on the way", 4);
    }
    if (action.started) gDash.hint("The clerk is opening the till", 2);
    if (action.pay) gDash.hint(fmt("Took $%d. Cash bundles left %d", action.pay, action.left), 1.5f);
    if (action.pay) places.pay(action.pay, action.last ? "That was all of it" : nullptr);
  }
  int greeted = -1;  // the open door he has just been told about
  void doors(const gridlock_AccessPlan &a) {
    for (size_t i = 0; i < sizeof OPEN_DOORS / sizeof *OPEN_DOORS; ++i)
      if (a.lights & (1u << i)) beacons.add(OPEN_DOORS[i].p + vec3{0, .05f, 0}, .7f, OPEN_COL, false);
    if (a.welcome) gDash.hint(std::string(OPEN_DOORS[a.greeted].name) + " is open. Walk in", 3);
    greeted = a.greeted;
    for (int i = 0; i < 2; ++i) {
      const auto &r = rooms[i];
      gDash.blip(r.door, OPEN_COL, BI_DOOR, false, r.name);
      if (a.signs & (1u << i)) beacons.add(r.door + vec3{0, .05f, 0}, 1.3f, OPEN_COL, false);
      if (a.prompts & (1u << i)) gDash.hint(std::string("E: into ") + r.name, .2f);
      if (a.enter == i) {
        gKeys.act = false;
        places.dip([this, i] { place(i); });
      }
    }
  }
  void inside(const gridlock_AccessPlan &a, vec3 exitP) {
    const auto &r = rooms[gInside];
    beacons.add(exitP + vec3{0, .05f, 0}, 1.f, 0x8a7a40, false);
    if (a.exit_hint) gDash.hint("E: back to the street", .2f);
    if (a.clerk_hint) gDash.hint(r.shop ? "E: browse the racks" : "E: talk to dispatch", .2f);
    if (a.leave || a.browse || a.dispatch || a.scores || a.toggle || a.challenge) gKeys.act = false;
    if (a.leave) places.dip([this] { place(-1); });
    if (a.browse) {
      gShopMenu = true;
      gShopSel = 0;
    }
    if (a.dispatch) gDash.talk(r.who, DP[sayI++ % 3]);
    if (a.scores) {
      gDash.talk(r.shop ? "SHOP BOARD" : "DEPOT BOARD", fmt("Tricks landed %s. Best combo %s", commas(gTrickTotal).c_str(), commas(sk8.best).c_str()));
      gDash.talk(r.shop ? "SHOP BOARD" : "DEPOT BOARD", fmt("Trick score %s. Cash $%s. Day %d", commas(sk8.score).c_str(), commas(hero.cash).c_str(), (int)gDay + 1));
    }
    if (a.toggle) {
      snd.music = !snd.music;
      gDash.hint(fmt("The radio: %s", snd.music ? "ON" : "OFF"), 2);
    }
    if (a.challenge) {
      std::string cl = std::string("Today: ") + chalName(gChalKind) + (gChalDone ? ". Done - $150 taken" : gChalKind == 1 ? fmt(" (%d/3)", gChalProg) : ". $150 when it is in the bag");
      gDash.talk("CHALLENGE BOARD", cl);
    }
  }
  void step() {
    holdup();
    indoors.step();
    if (gInside == Indoors::ROOM) return;
    static_assert(sizeof OPEN_DOORS / sizeof *OPEN_DOORS <= 32 && PM_FOOT == 0 && PM_BOARD == 1);
    static const auto signs = [] {
      std::vector<gridlock_AccessDoor> list;
      for (const auto &d : OPEN_DOORS) list.push_back({{d.p.x, d.p.y, d.p.z}, d.beacon});
      return list;
    }();
    const auto point = [](vec3 p) -> gridlock_MapPosition { return {p.x, p.y, p.z}; };
    const bool local = gInside == 0 || gInside == 1;
    const auto &r = rooms[local ? gInside : 0];
    const vec3 exitP = r.p + vec3{3.4f, .05f, 0};
    gridlock_AccessVisit visit{};
    visit.now = gTime;
    visit.deli_until = robbed.deli_until;
    visit.player = point(hero.p);
    visit.shop_door = point(rooms[0].door);
    visit.depot_door = point(rooms[1].door);
    visit.room = gInside;
    visit.greeted = greeted;
    visit.mode = hero.mode;
    visit.key = gKeys.act;
    if (local) {
      visit.distance = len(hero.p - r.p);
      visit.staff_distance = len(life.me - r.p);
      visit.shop = r.shop;
      visit.exit = point(exitP);
      visit.keeper = point(r.p + r.keeper);
      visit.board = point(r.p + r.board);
      visit.radio = point(r.p + r.radio);
      visit.challenge = point(r.p + vec3{-4.4f, 0, -1.f});
    }
    auto evaluate = [&] {
      const int slot = local ? keeperSlot[gInside] : -1;
      if (slot >= 0 && slot < NPC_N) {
        const auto &clerk = life.npc[slot];
        visit.staffed = true;
        visit.vendor = clerk.vendor;
        visit.upright = Life::up(clerk);
        visit.hands = clerk.mode == Life::M_HANDS;
        visit.empty = empty(clerk.id);
      }
      return bloodCall<grid_interior_visit>(&visit, signs.data(), signs.size());
    };
    auto action = evaluate();
    if (action.reset) {
      gInside = -1;
      gShopMenu = false;
    }
    if (action.outside) return doors(action);
    if (action.staff) {
      staff(gInside);
      if (keeperSlot[gInside] >= 0) action = evaluate();
    }
    inside(action, exitP);
  }
  void deckVoice(Life::CounterEvent event) {
    const int slot = keeperSlot[0];
    if (gInside == 0 && slot >= 0 && slot < NPC_N && life.npc[slot].retail)
      life.counterTalk(life.npc[slot], event);
  }
  bool keys(const Input &in) {  // the counter menu owns the input while it is up
    if (!gShopMenu) return false;
    if (indoors.keys(in)) return true;
    static_assert(GEAR_N == 5 && K_COUNT == 44);
    const auto choice = bloodCall<grid_shop_keys>(gShopSel, in.hit, K_COUNT);
    if (choice.open && !choice.buy) {
      if (gShopSel != choice.selected) deckVoice(Life::SelectItem);
      else if (life.tick % 30 == 0) deckVoice(Life::Browse);
    }
    gShopSel = choice.selected;
    gShopMenu = choice.open;
    if (choice.buy) buy(gShopSel);
    return true;
  }
  void buy(int i) {
    const auto plan = bloodCall<grid_shop_buy>(i, gGearOwned, gGear[0], gGear[1], gGear[2]);
    if (plan.charge && !places.spend(GEAR[i].price)) return;
    if (plan.charge) deckVoice(Life::Purchase);
    gGearOwned = plan.owned;
    gGear[0] = plan.deck;
    gGear[1] = plan.wheels;
    gGear[2] = plan.tape;
    gearCalc();
    snd.play(SX_CASH, .5f);
    gDash.hint(fmt("%s. %s", GEAR[i].name, GEAR[i].blurb), 2.5f);
  }
  void draw(MB &b, const Snap &s, const View &v) {
    indoors.draw(b);
    for (int i = 0; i < 2; i++) {
      Room &r = rooms[i];
      if (gInside != i && len2(r.p - v.eye) > 12 * 12) continue;
      R.inst(i == 0 ? &shopM : &depotM, mAt(r.p, 0));
    }
  }
};
static Interiors inter;
const char *const Interiors::DP[3] = {
    "Runs pay by distance, damage and the clock. Two clean ones in a row, the fee climbs",
    "Lose the package, lose the fee. Land hard and it dents - ride like the eggs are yours",
    "Any two wheels. The depot vouches for bicycles, BMX and anything that leans",
};

struct Missions {
  enum { TAXI = 20, VIGIL, STREET, CROSS, TRICKS, COURIER };
  int cur = -1, st = 0;
  float t = 0, total = 0;
  bool fresh = false, enter = false;
  uint32_t done = 0;
  int failed = -1;
  float failT = 0, restT = 0;
  bool story = false;
  int calls = 0;
  struct Slot {
    int i = -1;
    uint32_t gen = 0;
  };
  Slot car[12];
  CastMember act[8];
  Race race;
  Driver drv[8];
  float num[8] = {}, nurseHp = 0, tipT = 0, stuckT = 0;
  int nurseV = -1, pull = -1;
  std::vector<int> goons;
  vec3 mark[4];
  int cnt = 0;
  Rng r{2002};
  // a talking scene: the player stands still, the camera cuts between the speakers
  struct Beat {
    int who;
    const char *text;
  };
  std::vector<Beat> scene;
  size_t beat = 0;
  float beatT = 0, beatD = 0;
  int with = 0;
  std::function<void()> after;
  bool own = false, rerun = false, face = false;  // rerun: a second try, which skips the opening scene. face: the camera is about to turn to the next goal
  struct Call {
    float t;
    int who;
    const char *text;
  };
  std::vector<Call> call;
  float ring = 0;
  Look dex;

  void init() { places.init(); inter.init(); }
  // ---- what the scripts are written with ----
  void next(int s = -1) {
    st = s < 0 ? st + 1 : s;
    t = 0;
    enter = true;
  }
  void say(int who, const char *s) { gDash.talk(CAST_NAME[who], s); }
  void phone(int who, const char *s, float in = 0) { call.push_back({in, who, s}); }
  void task(const std::string &s) { gDash.task = s; }
  void goal(vec3 p, const std::string &s, float R = 3, bool light = true) {
    gDash.task = s;
    gDash.goalOn = true;
    gDash.goal = p;
    gDash.blip(p, 0xffd040, BI_GOAL, true);
    if (light) beacons.add(onLand(p), R, 0xffc030);
  }
  static void hint_(const std::string &s, float d = 5) { gDash.hint(s, d); }
  vec3 mine_right() const { return hero.riding() && hero.veh >= 0 ? cars.v[hero.veh].right() : vec3{0, 0, 1}; }
  void noGoal(const std::string &s) {
    gDash.task = s;
    gDash.goalOn = false;
  }
  bool at(vec3 p, float R) const { return near2(p, hero.p, R, 5); }
  bool driving(int kind) const { return hero.riding() && hero.veh >= 0 && cars.v[hero.veh].kind == kind; }
  Vehicle *mine() const { return hero.riding() && hero.veh >= 0 ? &cars.v[hero.veh] : nullptr; }
  Vehicle *veh(int k) const {
    const Slot &s = car[k];
    return s.i >= 0 && cars.v[s.i].on && cars.v[s.i].gen == s.gen ? &cars.v[s.i] : nullptr;
  }
  bool lost(int k) const { return car[k].i >= 0 && !veh(k); }
  bool aboard(int k) const { return hero.riding() && hero.veh >= 0 && veh(k) && hero.veh == car[k].i; }
  // Puts a mission car in its place as soon as the streets there are loaded. Null until then.
  Vehicle *need(int k, int kind, vec3 p, float yaw, vec3 col = {-1, 0, 0}) {
    if (Vehicle *c = veh(k)) return c;
    if (car[k].i >= 0 || len2(flat(p - hero.p)) > 140 * 140 || !Driver::loaded(p)) return nullptr;
    p = onLand(p);
    for (auto &c : cars.v)
      if (c.on && c.id != hero.veh && !c.mission && len(c.p - p) < VEH[kind].half.x + c.s().half.x + .6f) cars.remove(c.id);
    int i = cars.spawn(kind, p, yaw, VM_PARKED, col);
    if (i < 0) {
      int far = -1;
      float fd = 60;
      for (auto &c : cars.v)
        if (c.on && !c.mission && c.id != hero.veh && c.driver != DR_COP) {
          float d = len(c.p - hero.p);
          if (d > fd) {
            fd = d;
            far = c.id;
          }
        }
      cars.remove(far);
      i = cars.spawn(kind, p, yaw, VM_PARKED, col);
    }
    if (i < 0) return nullptr;
    cars.v[i].mission = true;
    car[k] = {i, cars.v[i].gen};
    return &cars.v[i];
  }
  // A car that has to last: it keeps its wheels, and only share f of any damage counts. `last` remembers its health.
  static void tough(Vehicle *c, float f, float &last) {
    if (!c || c->wrecked) return;
    if (last <= 0 || c->health > last) last = c->health;
    c->health = last = last - (last - c->health) * f;
    c->broken &= ~(15u << VP_WHEEL_FL);
    c->loose &= ~(15u << VP_WHEEL_FL);
    for (float &q : c->toe) q = clampf(q, -.05f, .05f);
  }
  // The same for whatever the player drives on a job, so that one bad corner does not cost him the evening.
  void nurse(float f) {
    if (hero.veh != nurseV) {
      nurseV = hero.veh;
      nurseHp = 0;
    }
    tough(mine(), f, nurseHp);
  }
  bool dead(int k) const { return car[k].i >= 0 && (!veh(k) || veh(k)->wrecked || veh(k)->health < .1f); }
  static vec3 nearSpray() {
    vec3 b = SPRAY[0].p;
    for (auto &q : SPRAY)
      if (len2(q.p - hero.p) < len2(b - hero.p)) b = q.p;
    return b;
  }
  // How hard the player ran into mission car k in this tick, m/s. Ramming hurts these more than it hurts the rest of the city.
  float rammed(int k) const {
    float m = 0;
    if (veh(k))
      for (auto &e : gEvents.last)
        if (e.type == EV_CRASH && ((e.who == car[k].i && e.by == DR_PLAYER) || (e.who == hero.veh && len2(flat(e.p - cars.v[car[k].i].p)) < 16)))
          m = std::max(m, e.mag);
    return m;
  }
  void show(int k, unsigned col, int icon, const char *name = nullptr) {
    if (Vehicle *c = veh(k)) gDash.blip(c->p, col, icon, true, name);
  }
  // Mission car k is where he should be: points him back to it when he is not aboard.
  bool atWheel(int k, const char *what) {
    Vehicle *c = veh(k);
    if (!c) return false;
    static_assert(PM_CAR == 2 && PM_BIKE == 3 && PM_ENTER == 7);
    const gridlock_RecoveryFrame frame{
        __builtin_bit_cast(gridlock_TrafficQuaternion, c->q), __builtin_bit_cast(gridlock_DynamicsVec, c->v),
        tipT, stuckT, DT, hero.mode, hero.veh, car[k].i, c->s().cls == VC_CAR};
    const auto plan = bloodCall<grid_mission_recovery>(&frame);
    tipT = plan.tipped;
    if (plan.turn) {
      c->p.y = W.ground(c->p.x, c->p.z, c->p.y + 1).y + .2f;
      c->q = __builtin_bit_cast(quat, plan.rotation);
      c->v = c->w = {0, 0, 0};
      snd.play(SX_THUD, .6f);
    }
    if (!plan.aboard) pull = c->id;
    stuckT = plan.entering;
    if (plan.aboard) return true;
    if (plan.tow) {
      float s;
      int l = gMap.nearest(c->p, &s, {0, 0, 0}, false, 40);
      stuckT = 0;
      if (l >= 0) {
        vec3 d, q = gMap.at(l, s, &d);
        const gridlock_RecoveryLane lane{__builtin_bit_cast(gridlock_DynamicsVec, q), __builtin_bit_cast(gridlock_DynamicsVec, d)};
        gridlock_RecoveryCandidate rows[VEH_MAX];
        int n = 0;
        for (const auto &o : cars.v)
          if (o.on) rows[n++] = {__builtin_bit_cast(gridlock_DynamicsVec, o.p), o.id, o.mission, o.driver == DR_PLAYER};
        const auto tow = bloodCall<grid_mission_tow>(&lane, rows, n);
        for (uint64_t i = 0; i < tow.count; ++i) cars.remove(rows[i].id);
        c->p = __builtin_bit_cast(vec3, tow.position);
        c->q = __builtin_bit_cast(quat, tow.rotation);
        c->v = c->w = {0, 0, 0};
        snd.play(SX_THUD, .5f);
        gDash.hint("Two pigeons and a tourist pull it out onto the road", 3);
      }
    }
    gDash.task = what;
    gDash.goalOn = true;
    gDash.goal = c->p;
    gDash.blip(c->p, 0x4aa8ff, BI_CAR, true);
    beacons.add(c->p, 1.4f, 0x4aa8ff);
    return false;
  }
  void talk(int slot, std::vector<Beat> b, std::function<void()> then = nullptr) {
    if (rerun && st == 0) {
      then();
      face = true;
      return;
    }
    with = slot;
    scene = std::move(b);
    beat = 0;
    beatT = 0;
    beatD = 0;
    after = std::move(then);
    gDash.line.clear();
    gDash.lineT = 0;
  }
  bool talking() const { return !scene.empty(); }
  // Sees the keys before the player does. True while his hands are tied.
  bool keys(const Input &in) {
    if (awake < 0) awake = 0;
    if (in.hit[K_ACT]) gKeys.act = true;
    if (in.hit[K_T]) gKeys.retry = true;
    if (in.hit[K_OK] || in.hit[K_OLLIE] || in.hit[K_ENTER]) gKeys.ok = true;
    if (inter.keys(in)) return true;  // the counter menu owns the input while it is up
    if (talking() || places.busy() || own) return true;
    // F takes the car the job needs, also when something else is parked closer
    if (in.hit[K_ENTER] && player.sinceMode > .2f && reach(pull)) {
      player.beginEnter(pull);
      return true;
    }
    return false;
  }
  bool reach(int i) const {
    if (i < 0 || hero.mode != PM_FOOT) return false;
    const Vehicle &c = cars.v[i];
    vec3 l = c.local(hero.p + vec3{0, .5f, 0}), h = c.s().half;
    return c.on && !c.wrecked && (c.up().y > .35f || c.s().cls != VC_CAR) && len(c.v) < 7 && fabsf(l.x) < h.x + 2 && fabsf(l.z) < h.z + 2 && fabsf(l.y) < 2;
  }  // beside car i, and it can be got into

  // The last good moment of a long job: T goes back to it, in the same car.
  struct Save {
    int m = -1, st = 0, kind = 0, cnt = 0;
    vec3 p, col;
    float yaw = 0, heat = 0, health = 1, num[8] = {};
    int slot = 0;
  } save;
  void keep(int slot = 0) {
    const Vehicle *c = mine();
    if (!c) c = veh(slot);
    if (!c) return;
    save.slot = slot;
    save.health = std::max(.8f, c->health);
    save.m = cur;
    save.st = st;
    save.cnt = cnt;
    save.kind = c->kind;
    save.p = c->p;
    save.col = c->col;
    save.yaw = c->yaw();
    save.heat = hero.heat;
    std::copy(num, num + 8, save.num);
  }
  void resume() {
    st = save.st;
    cnt = save.cnt;
    std::copy(save.num, save.num + 8, num);
    act[0].on = false;
    W.stream(save.p, {0, 0, 0}, true);
    player.toFoot(save.p, save.yaw);
    for (auto &c : cars.v)
      if (c.on && len2(c.p - save.p) < 100) cars.remove(c.id);
    if (Vehicle *c = need(save.slot, save.kind, save.p + vec3{0, .3f, 0}, save.yaw, save.col)) {
      c->health = save.health;
      player.enter(c->id);
    }
    mcam.yaw = cam.yaw = save.yaw;
    hero.heat = save.heat;
  }
  void begin(int m, bool place, bool again = false) {
    if (!place || save.m != m) save.m = -1;
    rerun = again;
    auto go_ = [this, m] {
      cur = m;
      story = true;
      st = 0;
      t = total = 0;
      enter = true;
      cnt = 0;
      failed = -1;
      for (auto &n : num) n = 0;
      for (int i = 1; i < 8; i++) act[i].on = false;
      for (auto &c : car) c = Slot();
      race = Race();
      for (auto &d : drv) d = Driver();
      gDash.clearJob();
      if (DEF[m].phone)
        act[0].on = false;
      else
        act[0].put(DEF[m].who, DEF[m].at, DEF[m].yaw);
    };
    clean();
    if (!place) {
      go_();
      return;
    }
    places.dip([this, m, go_] {
      const Def &d = DEF[m];
      vec3 p = d.at + yawDir(d.yaw) * (d.phone ? .9f : 2.f);
      if (hero.veh >= 0) {
        cars.v[hero.veh].driver = DR_NONE;
        cars.v[hero.veh].in = VehCtl();
      }
      W.stream(p, {0, 0, 0}, true);
      if (m == 0) {
        hero.p = {-33, 0, -1};
        hero.yaw = 0;
        player.toFoot(hero.p, 0);
      } else
        player.toFoot(Player::freeNear(onLand(p), p.y + .5f), wrapPi(d.yaw + PI));
      mcam.yaw = cam.yaw = hero.yaw;
      hero.hp = 1;
      hero.heat = 0;
      go_();
      if (save.m == m) resume();
    });
  }
  int goon(vec3 p, float yaw, float hp = .35f) {
    static Rng q(77);
    int i = police.thug(onLand(p), yaw, WP_FISTS, bootLook(q), false, hp);
    if (i >= 0) goons.push_back(i);
    return i;
  }  // one of Lott's Boot Boys, on guard until roused
  void clean() {
    police.callOff();
    goons.clear();
    for (auto &s : car) {
      if (s.i >= 0 && cars.v[s.i].on && cars.v[s.i].gen == s.gen) {
        Vehicle &c = cars.v[s.i];
        c.mission = false;
        if (c.driver > 0) {
          c.driver = DR_NONE;
          c.in = VehCtl();
          c.in.brk = 1;
        }
        if (len(c.p - hero.p) > 130) cars.remove(s.i);
      }
      s = Slot();
    }
    scene.clear();
    own = false;
    gDash.clearJob();
  }
  // It is done: the credits roll beside whatever he does next (Front::credits), the limousine comes home, and from now on the block pays rent.
  void finale() {
    roll = 0;
    park(VK_LIMO, 0x0c0d10);
    phone(C_LORRAINE, "Checked the river, hon. Your limousine FLOATS. I left it outside your place. It smells like mints and bass.", 24);
    phone(C_MINA, "We own a parking lot now, Dex. A small one. Four spaces. You get the rent every morning. Don't be weird about it.", 34);
  }
  void park(int kind, unsigned col) {
    owns.push_back({kind, col});
    fetch(owns.size() - 1);
  }  // his from now on, and outside home
  void fetch(size_t i) {
    pick = i;
    garage = owns[i].first;
    garageCol = owns[i].second;
    giftGone = false;
    if (gift.i >= 0 && cars.v[gift.i].on && cars.v[gift.i].gen == gift.gen) {
      cars.v[gift.i].mission = false;
      if (gift.i != hero.veh) cars.remove(gift.i);
    }
    gift = Slot();
  }
  void pass(const char *last = nullptr) {
    save.m = -1;
    const Def &d = DEF[cur];
    const auto award = bloodCall<grid_mission_pass>(done, cur, d.pay);
    done = award.flags;
    places.pay(award.pay);
    gDash.say("JOB DONE", std::string(d.name) + (award.first ? "  $" : "  (again)  $") + commas(award.pay), 0xffc020, 5);
    snd.play(SX_PASSED, .75f);
    if (last) say(d.who, last);
    if (award.finale) finale();
    clean();
    cur = -1;
    story = false;
    restT = 6;
  }
  void fail(const std::string &why) {
    int m = cur;
    bool s = story;
    clean();
    cur = -1;
    story = false;
    restT = 5;
    gDash.say(s ? "JOB BUNGLED" : "OVER", why, 0xff5a4a, 4);
    snd.play(SX_FAILED, .65f);
    if (s) {
      failed = m;
      failT = 25;
    }
  }
  // ---- races ----
  // Gates of a street race are pulled onto the lane that leads the right way.
  void raceStart(std::vector<vec3> gates, int laps, float R, bool lanes = true) {
    race = Race();
    race.gate = std::move(gates);
    race.laps = laps;
    race.R = R;
    auto &g = race.gate;
    if (lanes)
      for (size_t i = 0; i < g.size(); i++) {
        float s;
        int l = gMap.nearest(g[i], &s, norm(flat(i ? g[i] - g[i - 1] : g[1] - g[0])), false, 9);
        if (l >= 0) g[i] = gMap.at(l, s) + vec3{0, .5f, 0};
      }
  }
  void raceFoe(int slot, float top) {
    Race::Foe f;
    f.slot = slot;
    f.top = top;
    race.foe.push_back(f);
  }
  // Off his wheels for too long, or they lie in the river: back to the last gate with another set of the same.
  void regate() {
    const Vehicle *o = veh(0);
    num[1] = 0;
    if (!o || places.busy()) return;
    places.dip([this, kind = o->kind, col = o->col, hp = std::max(.5f, o->health)] {
      if (!race.at || race.over || hero.veh >= 0) return;
      race.trail.clear();
      const vec3 p = race.g(race.at - 1), d = flat(race.g(race.at) - p);
      const float yaw = atan2f(d.z, d.x);
      W.stream(p, {0, 0, 0}, true);
      if (veh(0)) cars.remove(car[0].i);
      car[0] = Slot();
      player.toFoot(onLand(p), yaw);
      for (auto &c : cars.v)
        if (c.on && !c.mission && len2(c.p - p) < 100) cars.remove(c.id);
      if (Vehicle *c = need(0, kind, p, yaw, col)) {
        c->health = hp;
        player.enter(c->id);
      }
      mcam.yaw = cam.yaw = yaw;
      gDash.say("LAST GATE", "Somebody fished it out", 0xffc020, 1.6f);
    });
  }
  // 0 on the way, 1 finished; race.place tells how. Rivals wait for a player who falls behind and hurry after one who leads.
  int raceStep(float dt, const char *what) {
    Race &q = race;
    const auto point = [](vec3 p) { return gridlock_MapPosition{p.x, p.y, p.z}; };
    if (q.count <= 0) {
      if (const Vehicle *m = mine())
        if (m->up().y > .9f && (q.trail.empty() || len(flat(m->p - q.trail.back().p)) > 8)) {
          q.trail.push_back({m->p, norm(flat(q.trail.empty() ? m->fwd() : m->p - q.trail.back().p)), q.at});
          if (q.trail.size() > 24) q.trail.erase(q.trail.begin());
        }
    }
    const Race::Mark *mark = q.trail.size() > 18 ? &q.trail[q.trail.size() - 18] : nullptr;
    const vec3 G = q.g(q.at);
    const gridlock_RaceFrame frame{
        point(hero.p), point(G), point(mark ? mark->p : vec3{}), point(mark ? q.g(mark->at) : vec3{}),
        dt, q.R, q.t, q.count, q.liftT, mark ? dot(flat(mark->p - hero.p), yawDir(cam.yaw)) : 0.f,
        q.at, q.last(), q.home, mark ? mark->at : 0, q.over};
    // Keep a valid slice pointer on the solo motocross course.
    auto &rivals = q.rivals;
    rivals.resize(std::max(size_t(1), q.foe.size()));
    for (size_t i = 0; i < q.foe.size(); ++i) {
      const auto &f = q.foe[i];
      const Vehicle *c = veh(f.slot);
      auto &r = rivals[i];
      r = {};
      r.active = c && !c->wrecked && !f.in;
      if (r.active) {
        r.position = point(c->p);
        r.goal = point(q.g(f.at));
        r.top = f.top;
        r.gate = f.at;
        r.place = f.place;
      }
    }
    const auto plan = bloodCall<grid_story_race>(&frame, rivals.data(), q.foe.size());
    if (plan.starting) {
      q.count = plan.countdown;
      own = !plan.go;
      if (Vehicle *m = mine()) {
        m->v = vec3{0, std::min(0.f, m->v.y), 0};
        m->in = VehCtl();
        m->in.hand = true;
      }
      for (int i = 3; i >= 1; i--)
        if (plan.bells & (1u << i)) {
          gDash.say(std::to_string(i), "", 0xffc020, .8f);
          snd.play(SX_BELL, .5f, 0, .8f);
        }
      if (plan.go) {
        gDash.say("GO!", "", 0x7af08a, .9f);
        snd.play(SX_BELL, .8f, 0, 1.4f);
      }
      for (auto &f : q.foe)
        if (Vehicle *c = veh(f.slot)) {
          c->mode = VM_SIM;
          c->driver = DR_RACER;
          c->engine = true;
          c->in = VehCtl();
          c->in.hand = true;
        }
      gDash.task = what;
      return 0;
    }
    q.t = plan.time;
    q.liftT = plan.cooldown;
    q.at = plan.gate;
    q.place = plan.place;
    q.over = plan.finished;
    goal(G, what, q.R * .55f);
    if (frame.gate < frame.last) beacons.add(onLand(q.g(frame.gate + 1)), q.R * .35f, 0x8a7a40, false);
    if (plan.passed) snd.play(SX_CHECKPOINT, .6f);
    bool lifted = false;
    for (size_t i = 0; i < q.foe.size(); ++i) {
      auto &r = rivals[i];
      if (!r.active) continue;
      auto &f = q.foe[i];
      Vehicle *c = veh(f.slot);
      if (c->driver < 0) c->driver = DR_RACER;
      // The preceding driver may have just moved into or out of this spot.
      if (r.lift && mark && !lifted && cars.nearest(mark->p, 7) < 0) {
        c->p = mark->p + vec3{0, .1f, 0};
        c->q = qaxis({0, 1, 0}, -atan2f(mark->d.z, mark->d.x));
        c->v = mark->d * 18;
        c->w = {0, 0, 0};
        f.d = Driver();
        r.gate = mark->at;
        r.goal = frame.marker_goal;
        r.speed = r.lifted_speed;
        q.liftT = plan.after_lift;
        lifted = true;
      }
      const vec3 g = q.g(r.gate), nx = q.g(std::min(r.gate + 1, frame.last));
      f.d.drive(*c, g, norm(flat(nx - g)) * 6, r.speed, true, dt);
      r.position = point(c->p);
      gDash.blip(c->p, 0xff6a3a, BI_ENEMY, true);
    }
    if (!q.foe.empty()) {
      q.home = bloodCall<grid_story_arrivals>(rivals.data(), q.foe.size(), frame.last, q.home, q.R);
      for (size_t i = 0; i < q.foe.size(); ++i) {
        const auto &r = rivals[i];
        if (!r.active) continue;
        auto &f = q.foe[i];
        f.at = r.gate;
        f.in = r.finished;
        f.place = r.place;
      }
      gDash.countName = "PLACE";
      gDash.count = q.place;
      gDash.countMax = (int)q.foe.size() + 1;
    }
    return q.over ? 1 : 0;
  }

  // ---- what is on offer while nothing is running ----
  CastMember host[DEF_N];
  uint32_t told = 0;
  float callT = 0, awake = -1, bell = 0, rangT = -9, giftT = 0;
  Slot gift;
  bool giftGone = false;
  int bought = 0, garage = VK_SPORT;
  unsigned garageCol = 0xd8201a;
  std::vector<std::pair<int, unsigned>> owns;
  size_t pick = 0;
  bool pitched = false;
  float roll = -1;
  int dawn = 24;
  std::vector<int> wanted;
  long shift = 0;
  int streak = 0, level = 0;
  bool routePend = false;  // courier: a package is aboard but its route is not set up yet
  int streakBest = 0;  // stats: the best run of on-time courier deliveries
  float best = 0;
  uint32_t beaten = 0, raced = 0;
  std::string where;
  void script(float dt);
  void side(float dt);
  bool offers(float dt);
  void idle(float dt);
  void sideBegin(int kind, int n = 0);
  void quit(const std::string &why) {
    clean();
    cur = -1;
    restT = 2;
    if (!why.empty()) gDash.say(why, shift ? "Earned $" + commas(shift) : "", 0xffc020, 3);
    shift = 0;
    streak = 0;
  }
  vec3 kerb(vec3 c, float r0, float r1);
  void dispatch(float dt);
  void vigil(float dt);
  void street(float dt);
  void cross(float dt);
  void tricks(float dt);
  void yard();
  void step(float dt);
  void sceneStep(float dt) {
    if (scene.empty()) return;
    if (hero.veh >= 0) cars.v[hero.veh].v *= .96f;
    const size_t bytes = beat < scene.size() ? strlen(scene[beat].text) : 0;
    const auto cue = bloodCall<grid_mission_dialogue>(beatT, beatD, dt, gKeys.ok, beat, scene.size(), bytes);
    beatT = cue.elapsed;
    beatD = cue.duration;
    gKeys.ok = false;
    if (cue.clear) {
      gDash.line.clear();
      gDash.lineT = 0;
    }
    if (cue.finished) {
      scene.clear();
      face = true;
      gDash.line.clear();
      if (after) {
        auto f = std::move(after);
        after = nullptr;
        f();
      }
      return;
    }
    if (!cue.advance) return;
    const Beat &b = scene[beat++];
    gDash.talk(CAST_NAME[b.who], b.text, beatD + .1f);
  }
  // After a scene and at the start of a second try he looks down the road he has to take.
  void look(vec3 to) {
    vec3 w = flat(to - hero.p);
    if (len(w) > 60) {
      auto r = gMap.route(hero.p, to);
      float go_ = 24;
      for (size_t i = 1; i < r.size(); i++)
        if ((go_ -= len(r[i] - r[i - 1])) < 0) {
          w = flat(r[i] - hero.p);
          break;
        }
    }
    if (len(w) < 1) return;
    const float y = atan2f(w.z, w.x);
    mcam.yaw = y;
    if (hero.mode == PM_FOOT) hero.yaw = y;
  }
  vec3 headOf(int who, vec3 *f = nullptr) const {
    if (who != C_DEX)
      for (auto &a : act)
        if (a.on && a.who == who) {
          if (f) *f = yawDir(a.yaw);
          return a.p + vec3{0, 1.58f * a.look.scale, 0};
        }
    if (f) *f = yawDir(hero.yaw);
    return game_head();
  }
  static vec3 game_head() {
    return hero.riding() && hero.mode == PM_CAR ? cars.v[hero.veh].at(cars.v[hero.veh].s().seat + vec3{0, .72f, 0})
           : hero.mode == PM_BOARD              ? sk8.sk.j[J_HEAD]
                                                : player.sk.j[J_HEAD];
  }
  // Last word on the camera: talking scenes, the jump camera and the dip to black.
  void film(View &v) const {
    if (!scene.empty() && beat > 0) {
      int who = scene[beat - 1].who;
      vec3 S_ = headOf(who), O = headOf(who == C_DEX ? act[with].who : C_DEX);
      vec3 d = flat(O - S_);
      float D = len(d);
      d = D > .3f ? d / D : yawDir(act[with].yaw);
      vec3 sd{-d.z, 0, d.x};
      int k = (int)beat;
      const Vehicle *in = hero.mode == PM_CAR && hero.veh >= 0 ? &cars.v[hero.veh] : nullptr;
      bool wide = k == 1, over = !wide && !in && k % 3 == 0 && D > 1 && D < 5;
      float push = beatT * .05f;
      vec3 mid = (S_ + O) * .5f, eye, at;
      float fov, best = -1;
      for (float q : {1.f, -1.f}) {
        if (q < 0 && best > .93f) break;
        vec3 e, a;
        float f;
        if (wide) {
          a = mid - vec3{0, .35f, 0};
          e = mid + sd * (q * (3.4f + D * .5f)) + d * .8f + vec3{0, .5f, 0};
          f = .75f;
        } else if (in && who == C_DEX) {
          a = S_;
          e = in->at({in->s().half.x + 1.1f - push, in->s().seat.y + .95f, in->s().seat.z + q * .7f});
          f = .42f;
        } else if (over) {
          a = S_ + sd * (q * -.12f);
          e = O + d * .75f + sd * (q * .55f) + vec3{0, .12f, 0};
          f = .62f;
        } else {
          a = S_ + vec3{0, -.07f, 0} + sd * (q * .13f);
          e = S_ + (d * .86f + sd * (q * .5f)) * (1.55f - push) + vec3{0, .02f, 0};
          f = .60f;
        }
        vec3 w = e - a;
        float L = len(w), T = W.ray(a, w / L, L + .2f, true) / (L + .2f);
        if (T > best) {
          best = T;
          eye = a + w * std::min(1.f, std::max(.3f, T - .03f));
          at = a;
          fov = f;
        }
      }
      float g = W.ground(eye.x, eye.z, eye.y + .5f).y;
      eye.y = std::max(eye.y, g + .3f);
      v = View();
      v.eye = eye;
      v.at = at;
      v.fov = fov;
      v.dof = wide ? 0 : .5f;
      v.focus = len(S_ - eye);
      v.fade *= 1 - places.dark();
      return;
    }
    places.film(v);
  }
  void draw(MB &b, const Snap &s, const View &v) {
    const std::string *w = gDash.line.empty() ? nullptr : &gDash.line.front().who;
    auto cast = [&](const CastMember &a) {
      if (a.on || replay.on) a.draw(b, s, v, w && *w == CAST_NAME[a.who]);
    };
    for (auto &a : act) cast(a);
    for (auto &a : host) cast(a);
    places.draw(b, s, v);
    inter.draw(b, s, v);
  }
};
static Missions missions;
static bool gStory = true;  // gStory: the first call comes by itself
// ---- the twelve jobs, stage by stage ----
// Each case runs every tick while its stage lasts; `fresh` is true on the first one.
void Missions::script(float dt) {
  // How many stars a job may cost, how firmly they hold on to him, and how much of the traffic stays: races, films and errands are left alone, and a chase
  // needs some road.
  static_assert(DEF_N == 12, "Review the Blood mission tables");
  const auto limits = bloodCall<grid_mission_limits>(cur, st, t, num[2], num[4], num[5], hero.p.x);
  if (!limits.valid) return;
  police.cap = limits.cap;
  police.grip = limits.grip;
  traffic.ease = limits.ease;
  const vec3 yellow = rgb(0xf5c518), boot = rgb(0xe0b010);
  nurse(cur == 11 ? .18f : cur == 4 || cur == 9 ? .3f : .45f);
  const auto point = [](vec3 p) { return gridlock_MapPosition{p.x, p.y, p.z}; };
  const auto position = point(hero.p);
  switch (cur) {
    case 0: {  // the permit for the block party
      const auto desk = point(DEF[0].at + yawDir(DEF[0].yaw) * 1.6f);
      const auto permit = bloodCall<grid_story_permit>(st, &position, &desk, giftGone);
      if (permit.rest > 0) {
        say(C_MINA, "Dex? DEX? He just walked off. We'll be here!");
        clean();
        cur = -1;
        story = false;
        restT = permit.rest;
        return;
      }
      const vec3 target{permit.target.x, permit.target.y, permit.target.z};
      if (st == 0) {
        if (fresh) {
          phone(C_MINA, "Dex! Behind you! No, phone. The man from Permits is here with a clipboard.");
          phone(C_MINA, "I left OUR permit by the blue rail. Under a hot dog, I think. Grab it?", 5);
        }
        goal(target, "Pick up the permit by the blue rail", permit.beacon);
        if (permit.advance) {
          snd.play(SX_CATCH, .6f);
          next();
        }
      } else if (st == 1) {
        if (fresh) phone(C_MINA, "Now it needs a stamp. His colleague is up the street, by the other barrier. Run!");
        goal(target, "Get the permit stamped up the street. Hold SHIFT to run", permit.beacon);
        if (permit.advance) {
          snd.play(SX_THUD, .6f);
          next();
        }
      } else {
        if (fresh) phone(C_MINA, "He's tapping his foot, Dex. Big finish!");
        goal(target, "Bring the permit back to Mina", permit.beacon);
        if (permit.finish) {
          phone(C_MINA, "He stamped it again! He stamped my HAND, but it counts!", 1);
          if (permit.mention_car) phone(C_MINA, "Oh, and somebody left a red Vesper at the barricade. Keys in it. I'm not SAYING anything.", 4.5f);
          pass();
        }
      }
      break;
    }

    case 1: {  // steal back a towed cab, lose the police in the spray shop
      const vec3 guard = AT_POUND + vec3{3.4f, 0, 5.5f};
      const Vehicle *cab = veh(0);
      const gridlock_StoryCab job{
          position, point(guard), point(AT_MURRAY), st, t, len(hero.v), hero.heat,
          cab ? len(cab->col - rgb(0xf2b21a)) : 0.f, fresh, aboard(0), num[6] != 0};
      const auto rescue = bloodCall<grid_story_cab>(&job);
      if (st == 0) {
        if (fresh)
          talk(0,
               {{C_MURRAY, "They towed my cab. Thirty-one years, 412 tickets, and I paid almost six of them."},
                {C_DEX, "Where is it?"},
                {C_MURRAY, "Lott Parking, 45th Street. Forty dollars an hour, and the hour is forty minutes."},
                {C_MURRAY, "Her name is Doris. She pulls left. So do I."}},
               [this] { next(); });
        need(0, VK_CAB, AT_POUND, 0, rgb(0xf2b21a));
      } else if (st == 1) {
        need(0, VK_CAB, AT_POUND, 0, rgb(0xf2b21a));
        goal(AT_POUND, "Get Murray's cab out of the Lott lot on 45th St", 2);
        if (rescue.request_guard && goons.empty() && Driver::loaded(guard)) goon(guard, PI / 2);
        if (rescue.alert && !goons.empty()) {
          num[6] = 1;
          police.rouse(goons[0], "Hey! No ticket, no taxi!");
          hint_("[J] punch, or hold [SHIFT] and run for the cab", 6);
        }
        if (Vehicle *c = veh(0)) {
          gDash.goal = c->p;
          if (near2(c->p, hero.p, 7)) gDash.hint("F: get in", .2f);
        }
        if (rescue.advance) next();
      } else if (st == 2) {
        if (rescue.start_chase) {
          keep();
          hero.heat = rescue.heat;
          snd.play(SX_BELL, 1, 0, .7f);
          places.freebie = true;
          say(C_LOTT, "Attention. A customer is leaving WITHOUT VALIDATING. Security!");
          phone(C_MURRAY, "Cops? For a parking lot? OK. My cousin sprays cars on Eleventh Avenue. 'No Questions'. Drive in, it's on me.", 4);
        }
        if (!atWheel(0, "Get back in Doris")) break;
        goal(SPRAY[0].p, "Lose the police: drive into the spray shop on 11th Av", 2.4f);
        if (rescue.advance) next();
      } else if (st == 3) {
        if (fresh) {
          places.freebie = false;
          phone(C_MURRAY, "Now bring her home, kid. Tenth and 47th. I'll be the one weeping.");
        }
        if (!atWheel(0, "Get back in Doris")) break;
        goal(AT_MURRAY, "Bring the cab to Murray on 10th Av", 3);
        if (rescue.deliver) {
          talk(0,
               rescue.repainted ? std::vector<Beat>{{C_MURRAY, "Doris! Baby! You're..."},
                                        {C_MURRAY, "...is she pink?"},
                                        {C_DEX, "It's salmon."},
                                        {C_MURRAY, "Thirty-one years I drive a yellow cab. You know what? I look good next to salmon."}}
                    : std::vector<Beat>{{C_MURRAY, "Doris! Not a scratch! Well, not a NEW scratch."},
                                        {C_DEX, "Watch where you park."},
                                        {C_MURRAY, "I was AT A RED LIGHT."}},
               [this] {
                 phone(C_MURRAY, "Kid, I know a lady in Jersey who pays for driving like that. She'll call.", 3);
                 pass();
               });
          st = 4;
        }
      }
      if (dead(0)) fail("Doris is gone. Murray needs a minute.");
      break;
    }

    case 2:  // a sports car over the bridge without a scratch
      if (st == 0) {
        if (rerun) {
          next();
          break;
        }
        if (fresh) {
          snd.play(SX_BELL, 1);
          own = true;
          for (auto &b : {Beat{C_LORRAINE, "You're the kid who got Murray's cab back. I run an adoption agency. For automobiles."},
                          Beat{C_LORRAINE, "There's a Vesper GT on 51st off Eighth. Its owner talks on the phone at green lights. It deserves better."},
                          Beat{C_LORRAINE, "Over the bridge, down the cliff, export yard. And hon? I check for scratches with a FLASHLIGHT."}})
            say(b.who, b.text);
        }
        need(0, VK_SPORT, AT_GT, 0, rgb(0xd8201a));
        if (gKeys.ok && t > .4f && !gDash.line.empty()) {
          gDash.line.pop_front();
          gDash.lineT = 0;
          gKeys.ok = false;
        }
        if (gDash.line.empty()) {
          own = false;
          next();
        }
      } else if (st == 1) {
        if (fresh) hint_("Any Vesper GT will do. There may be one closer than you think.", 7);
        need(0, VK_SPORT, AT_GT, 0, rgb(0xd8201a));
        goal(AT_GT, "Find a Vesper GT: one is parked on 51st St, near 8th Av", 2);
        if (Vehicle *c = veh(0)) gDash.goal = c->p;
        if (driving(VK_SPORT)) {
          car[1] = {hero.veh, cars.v[hero.veh].gen};
          cars.v[hero.veh].mission = true;
          num[0] = cars.v[hero.veh].health;
          next();
        }
      } else if (st == 2) {
        if (fresh) {
          keep(1);
          phone(C_LORRAINE, "Is that the engine? Oh, it's PURRING. 57th Street, straight up, over the river. Gently.");
        }
        if (dead(1)) {
          fail("That is not a car any more. That is a sculpture.");
          return;
        }
        if (!atWheel(1, "Get back in the Vesper")) break;
        const gridlock_StoryVesper job{position, point(NJ_YARD), len(hero.v), hero.heat, veh(1)->health,
                                      num[0], cnt != 0, num[1] != 0};
        const auto sale = bloodCall<grid_story_vesper>(&job);
        num[0] = sale.worst;
        gDash.meter = sale.shine;
        gDash.meterName = "SHINE";
        if (sale.repair_call) {
          cnt = 1;
          phone(C_LORRAINE, "A fresh coat of paint? You think of everything. What color? No. Surprise me.");
        }
        if (sale.ruined) {
          fail("\"I asked for a car, hon. You brought me an accordion.\"");
          return;
        }
        if (sale.checkpoint) {
          num[1] = 1;
          keep(1);
          phone(C_LORRAINE, "You're in Jersey! Boulevard East, then down the cliff road. The hairpins bite.");
        }
        goal(NJ_YARD, "Deliver the Vesper GT to the export yard in New Jersey, undamaged", 3.4f);
        if (sale.deliver) {
          act[0].put(C_LORRAINE, NJ_YARD + vec3{4.6f, 1, 3.4f}, PI);
          num[2] = sale.shine;
          talk(0,
               sale.spotless ? std::vector<Beat>{{C_LORRAINE, "Come to mama. Look at you. LOOK at you."},
                                                {C_LORRAINE, "Not a mark! Hon, I have nephews who can't bring me a SANDWICH in one piece."},
                                                {C_DEX, "So who gets it?"},
                                                {C_LORRAINE, "A dentist in Rotterdam. Every car on my board is wanted by somebody nice. Bring them any time."}}
                            : std::vector<Beat>{{C_LORRAINE, "Come to mama. What is THIS? And THIS?"},
                                                {C_DEX, "Potholes."},
                                                {C_LORRAINE, "This pothole left a license plate number, hon. It comes out of the cut."},
                                                {C_LORRAINE, "My board by the crane says what else needs a home. Any time."}},
               [this, cut = long(sale.deduction)] {
                 if (cut) hero.cash -= std::min(hero.cash, cut);
                 if (Vehicle *c = veh(1)) {
                   if (hero.veh == c->id) player.exit();
                 }
                 pass();
               });
          next();
        } else if (sale.lose_police)
          gDash.hint("\"Not with THEM behind you!\" Lose the police first", .3f);
      }
      break;

    case 3: {  // envelopes across Midtown by BMX
      if (st == 0) {
        if (fresh)
          talk(0,
               {{C_MO, "Five envelopes, five offices, and a clock. Lawyers, Dex. They smell late."},
                {C_MO, "Take the BMX. It has no gears, no lights, and technically no owner."},
                {C_DEX, "What's in the envelopes?"},
                {C_MO, "Bigger envelopes. GO!"}},
               [this] { next(); });
        need(0, VK_BMX, DEF[3].at + vec3{2.2f, 0, -2.4f}, PI / 2, rgb(0x1a9a4a));
      } else if (st == 1 || st == 2) {
        bool riding = false;
        if (st == 1) {
          need(0, VK_BMX, DEF[3].at + vec3{2.2f, 0, -2.4f}, PI / 2, rgb(0x1a9a4a));
          riding = atWheel(0, "Get on the BMX: press F") || (hero.mode == PM_BIKE && driving(VK_BMX));
        }
        const auto leg = bloodCall<grid_story_envelopes>(&position, st, cnt, num[0], dt, riding);
        if (leg.invalid) {
          fail("The delivery route is incomplete. Ask Mo for a new run.");
          return;
        }
        num[0] = leg.remaining;
        if (st == 1) {
          if (leg.start) next();
          break;
        }
        gDash.timer = leg.timer;
        gDash.countName = "ENVELOPES";
        gDash.count = cnt;
        gDash.countMax = leg.total;
        static const char *who[] = {"To Sixth Avenue: a man who sues pigeons", "To Fifth Avenue: a firm of eleven brothers",
                                    "To Madison Avenue: people who sell weather", "To Park Avenue: somebody's fourth divorce",
                                    "To 57th Street: this envelope is ticking. It is a watch. Probably"};
        goal({leg.target.x, leg.target.y, leg.target.z}, who[cnt], 3);
        if (leg.expired) {
          fail("Late. The lawyers are billing you for the wait.");
          return;
        }
        if (leg.warn) say(C_MO, "Ten seconds! Pedal like it's downhill!");
        if (leg.dropped) {
          cnt = leg.delivered;
          snd.play(SX_TAPE, .8f, 0, 1.5f);
          if (leg.complete) {
            hero.cash += leg.tip;
            phone(C_MO, "All five! With time left! I'm putting your picture on the wall. Do you have a picture?", 1.5f);
            pass();
          } else {
            keep();
            gDash.say(fmt("%d TO GO", leg.total - cnt), "", 0x7af08a, 1.4f);
          }
        }
      }
      break;
    }

    case 4: {  // motorcycles from Times Square to the lookout
      const vec3 &g = RUN_BIKES[0];
      auto grid = [&] {
        static const vec3 c[] = {rgb(0x1a4fd8), rgb(0xf5c518), rgb(0xf5c518), rgb(0xf5c518)};
        for (int i = 0; i < 4; i++) need(i, VK_SPORTBIKE, g + vec3{4.6f - i * 3.f, 0, 0}, PI / 2, c[i]);
      };
      if (st == 0) {
        if (fresh) {
          act[1].put(C_CHIP, DEF[4].at + vec3{1.2f, 0, -1.7f}, PI / 2);
          talk(0,
               {{C_MO, "That's them. The Boot Boys. They'd clamp a baby carriage."},
                {C_CHIP, "We did. It was in a bus stop. Chip. Pleased to boot you."},
                {C_CHIP, "Times Square to the Jersey lookout. You win, the bikes go free. You lose, we clamp your SHOES."},
                {C_DEX, "They're skate shoes. They don't stop anyway."}},
               [this] { next(); });
        }
        grid();
      } else if (st == 1) {
        grid();
        if (atWheel(0, "Get on the blue motorcycle")) {
          raceStart(RUN_BIKES, 1, 12);
          for (int i = 1; i < 4; i++) raceFoe(i, 23.f + i);
          act[1].on = false;
          next();
        }
      } else if (st == 2) {
        if (dead(0)) {
          fail("Your bike is in more places than you are.");
          return;
        }
        const bool on = hero.veh >= 0;
        const auto ride = bloodCall<grid_story_lookout>(dt, num[1], race.count, hero.p.x, on, hero.mode == PM_RAGDOLL, num[2] != 0);
        num[1] = ride.away;
        if (ride.recover) {
          if (ride.reset_gate) regate();
          atWheel(0, "Back on the bike!");
          if (ride.hint) gDash.hint("F: pick the bike up", .2f);
        }
        int e = raceStep(dt, "Race to the lookout in New Jersey");
        if (!on) atWheel(0, "Back on the bike!");
        if (ride.bridge) {
          num[2] = 1;
          say(C_CHIP, "I had the bridge closed for repairs. I own a vest and nine cones. NOBODY asks questions.");
        }
        if (e == 1) {
          if (race.place == 1) {
            phone(C_CHIP, "That was a warm-up. My visor was foggy. My FEELINGS were foggy.", 1.5f);
            phone(C_MO, "The bikes are free! Keep the motorcycle, I don't want to know whose it is.", 6);
            pass();
          } else
            fail(fmt("You came in number %d. Chip is doing a dance.", race.place));
        }
      }
      break;
    }

    case 5: {  // one take, one jump, and the tape as the punchline
      const gridlock_StoryTake take{
          recd.count, recd.oldest(), replay.started, st, cnt, dt, t, hero.p.x, hero.p.y,
          num[0], num[1], num[2], num[4], fresh, st == 1 ? aboard(0) : hero.riding(),
          st == 2 && Places::airborne(), veh(0) && veh(0)->wrecked, replay.on, hero.dead, gDash.line.empty()};
      const auto cut = bloodCall<grid_story_take>(&take);
      if (st == 0) {
        if (fresh)
          talk(0,
               {{C_VIC, "The picture: 'Thunder Avenue 3'. The hero is chased by the MORTGAGE CRISIS. He has one way out."},
                {C_VIC, "Up those boards, over the lot, through the sunset. I have one camera, one ramp and one take."},
                {C_DEX, "What if I miss?"},
                {C_VIC, "Then it's a comedy. ACTION!"}},
               [this] { next(); });
        need(0, VK_SPORTBIKE, {-279, 1, 961}, PI, rgb(0xd8201a));
      } else if (st == 1) {
        if (dead(0)) {
          car[0] = Slot();
        }
        if (!veh(0)) need(0, VK_SPORTBIKE, {-279, 1, 961}, PI, rgb(0xd8201a));
        cnt = cut.attempt;
        gDash.countName = "TAKE";
        gDash.count = cnt;
        gDash.countMax = 5;
        if (atWheel(0, "Get on the red motorcycle")) {
          goal({-300, 2, 961}, "Full throttle up the ramp and over the gap. Do not steer", 2);
          if (cut.launch) next();
          if (cut.hint) hint_("Line up with the boards and hold W all the way to the top");
        }
      } else if (st == 2) {
        if (fresh) say(C_VIC, "Rolling! ROLLING! Look scared! Good!");
        num[0] = cut.airtime;
        num[1] = cut.landed;
        num[2] = cut.mark;
        noGoal("Fly!");
        if (cut.success) {
          next();
          return;
        }
        if (cut.failed) {
          fail("Five takes. Vic is out of film, and patience was never in the budget.");
          return;
        }
        if (cut.retake) {
          static const char *w[] = {"CUT! Beautiful fall. Wrong movie. Again!", "CUT! The sky was in focus and you were not in it!",
                                    "CUT! My mother jumps further, and she's in Boca!", "CUT! Last reel, Dex. LAST reel!"};
          say(C_VIC, w[(cnt - 1) & 3]);
          num[3] = 1;
          next(4);
        }
      } else if (st == 3) {
        if (cut.build_clip) {
          sk8.last = TrickRec();
          sk8.last.valid = true;
          sk8.last.t0 = cut.first;
          sk8.last.t1 = cut.last;
          sk8.last.title = "Thunder Avenue 3, take " + std::to_string(cnt);
          sk8.last.pts = 3000;
          sk8.last.ev = {{cut.jump, 0}, {cut.landing, 3}};
          say(C_VIC, "CUT! PRINT IT! Did we get it? DID WE GET IT? Dex, roll the tape!");
          num[4] = cut.viewed;
        }
        noGoal("Press Z: watch the dailies");
        gDash.hint("Z: play back the stunt", .2f);
        if (cut.watched) next(5);
      } else if (st == 4) {
        noGoal("Back to one");
        if (cut.reset) {
          places.dip([this] {
            if (cur != 5) return;
            if (hero.veh >= 0) cars.v[hero.veh].driver = DR_NONE;
            cars.remove(car[0].i);
            car[0] = Slot();
            vec3 p = onLand({-277, 1, 963});
            W.stream(p, {0, 0, 0}, true);
            player.toFoot(p, PI);
            mcam.yaw = PI;
            hero.hp = std::max(hero.hp, .7f);
            next(1);
          });
          st = 6;
        }
      } else if (st == 5) {
        if (fresh) {
          say(C_VIC, "There! On the tape! You can see my THUMB in the corner of the shot.");
          say(C_DEX, "So we do it again?");
          say(C_VIC, "No, no. The thumb is the most honest performance in the picture. We ship it.");
        }
        noGoal("The dailies are in");
        if (cut.finish) {
          pass();
        }
      }
      break;
    }

    case 6: {  // a bus, and six parking vehicles that had it coming
      const int N = 6;
      if (st == 0) {
        if (fresh)
          talk(0,
               {{C_LORRAINE, "Preston Lott's private fleet, hon. Tow trucks, booters. They towed my mother's WALKER."},
                {C_LORRAINE, "I borrowed you a city bus. Twelve and a half tons. The brakes are more of an opinion."},
                {C_DEX, "And what do I do with it?"},
                {C_LORRAINE, "Parallel park, hon. Sixty miles an hour. Hit them on the SIDE, they fold like laundry."}},
               [this] { next(); });
        need(6, VK_BUS, AT_BUS, PI, rgb(0xeef0f2));
      }
      static const int kind[] = {VK_VAN, VK_TRUCK, VK_VAN, VK_SEDAN, VK_VAN, VK_SEDAN};
      for (int i = 0; i < N; i++) need(i, kind[i], FLEET[i], i < 3 ? PI / 2 : i < 5 ? -PI / 2 : PI, i & 1 ? boot : yellow);
      need(6, VK_BUS, AT_BUS, PI, rgb(0xeef0f2));
      if (st == 1 || st == 2) {
        if (st == 2 && fresh) say(C_LORRAINE, "Go on! Show them what public transport can do!");
        gridlock_StoryFleet run{0, cnt, dt, num[0], hero.heat, t, st == 1, st == 1 && atWheel(6, "Get in the bus (door on the right)")};
        gridlock_StoryTarget targets[N]{};
        gridlock_StoryFleetPlan result{};
        do {
          // A blast can damage a later car. Re-read only the unprocessed suffix.
          if (st == 2) {
            for (int i = run.first; i < N; ++i) {
              Vehicle *c = veh(i);
              const bool destroyed = car[i].i >= 0 && (!c || c->wrecked);
              targets[i] = {c ? c->health : 0.f, c && !destroyed ? rammed(i) : 0.f,
                            c ? c->hitT : 0.f, c ? len(c->p - hero.p) : 0.f, c != nullptr, destroyed, false, false};
            }
          }
          result = bloodCall<grid_story_fleet>(&run, targets, N);
          if (st == 1) {
            if (result.start) {
              num[0] = result.remaining;
              next();
            }
            break;
          }
          if (result.end <= run.first || result.end > N) return;
          for (int i = run.first; i < result.end; ++i) {
            const auto &target = targets[i];
            Vehicle *c = veh(i);
            if (!c || c->wrecked) continue;
            c->health = target.health;
            if (target.explode) {
              cars.explode(c->id, DR_PLAYER);
              continue;
            }
            gDash.blip(c->p, 0xff5a4a, BI_ENEMY, true);
            beacons.add(c->p, 1.2f, 0xff5a4a);
            if (target.flee) {
              c->driver = DR_GANG;
              if (c->mode == VM_PARKED && !drv[i].ghost) c->mode = VM_SIM;
              vec3 away{-1692 + 34 * cosf(t * .2f + i * 2.f), NJ_Y, 145 + 24 * sinf(t * .2f + i * 2.f)};
              drv[i].drive(*c, away, {0, 0, 0}, 8.5f, true, dt);
            }
          }
          run.first = result.end;
        } while (run.first < N);
        if (result.start || st == 1) break;
        gDash.timer = result.timer;
        num[0] = result.remaining;
        const int n = result.total;
        if (result.gained) {
          static const char *w[] = {"\"MY VAN!\" You heard that? That was a man who never paid a meter.", "That's two! Oh, I wish I had popcorn.",
                                    "Three! They're moving! Don't let them get to a parking space!",
                                    "Four! My mother is waving from the window. Wave back, hon.", "One left. Make it count. Make it ACCORDION."};
          if (n <= 5) say(C_LORRAINE, w[n - 1]);
          snd.play(SX_CHEER, .5f);
          hero.heat = result.heat;
        }
        cnt = n;
        gDash.countName = "FLATTENED";
        gDash.count = n;
        gDash.countMax = N;
        noGoal("Wreck Lott's fleet: ram the yellow vehicles");
        if (result.nearest >= 0) {
          gDash.goalOn = true;
          gDash.goal = veh(result.nearest)->p;
        }
        if (Vehicle *b = veh(6)) {
          tough(veh(6), .3f, num[5]);
          if (aboard(6) && b->contact[2] && b->contact[3] && fabsf(b->speed()) < 17) b->v += b->fwd() * (b->in.thr * 3.2f * dt);
          if (!aboard(6)) gDash.blip(b->p, 0x4aa8ff, BI_CAR, true);
        }
        if (result.complete) {
          phone(C_LORRAINE, "Six for six! Mother says thank you. She also says you drive like your grandfather, and she means it romantically.", 1.5f);
          phone(C_LOTT, "This is PRESTON LOTT. I put the LOT in LOTT. You have made a very powerful enemy with very many cones.", 8);
          pass();
        } else if (result.expired)
          fail("The rest got away. They are double-parked in Connecticut by now.");
      }
      break;
    }

    case 7: {  // three ladies, one cash box, two stars
      const vec3 door = AT_OFFICE + vec3{4.4f, .2f, 0};
      const Vehicle *ride = mine();
      const gridlock_StoryCarpool trip{
          position, point(DEF[7].at), point(AT_OFFICE), point(AT_BINGO), st, ride ? ride->s().seats : 0,
          len(hero.v), t, dt, hero.heat, num[0], ride ? ride->health : 0.f,
          ride && ride->kind == VK_BUS, ride && ride->wrecked, fresh, num[2] != 0};
      gridlock_StoryPassenger people[3]{};
      if (st == 2 || st == 5)
        for (int i = 0; i < 3; ++i) people[i] = {point(act[i].p), act[i].on};
      const auto tripPlan = bloodCall<grid_story_carpool>(&trip, people, 3);
      if (st == 0) {
        if (fresh) {
          act[1].put(C_DOT, DEF[7].at + vec3{0, 0, 1.3f}, PI);
          act[2].put(C_FAY, DEF[7].at + vec3{0, 0, -1.3f}, PI);
          talk(0,
               {{C_BEA, "We put a deposit on a card room, dear. Mr. Lott kept it. All eleven years of it."},
                {C_DOT, "So we're making a withdrawal."},
                {C_FAY, "I brought a thermos!"},
                {C_BEA, "Lott's head office, Park Avenue and 48th. Four seats, please. Fay gets the window."}},
               [this] { next(); });
        }
        need(0, VK_SEDAN, {87, 1, -548}, PI / 2, rgb(0xc8b89a));
      } else if (st == 1) {
        need(0, VK_SEDAN, {87, 1, -548}, PI / 2, rgb(0xc8b89a));
        if (!tripPlan.seats) {
          atWheel(0, "Get a car with four seats. Fay's is right there");
          break;
        }
        goal(DEF[7].at + vec3{-11, 0, 0}, "Pull up next to the ladies", 2.4f);
        if (tripPlan.advance) {
          for (int i = 0; i < 3; i++) act[i].walk(hero.p + mine()->right() * 1.6f, 1.5f, true);
          next();
        }
      } else if (st == 2) {
        noGoal("Hold still while they get in");
        for (int i = 0; i < 3; ++i)
          if (tripPlan.boarded & (1u << i)) act[i].on = false;
        if (tripPlan.advance) {
          for (int i = 0; i < 3; i++) act[i].on = false;
          snd.play(SX_DOOR);
          say(C_FAY, "Oh, it smells new! Bea, it smells NEW.");
          say(C_BEA, "Drive normally, dear. Like someone with nothing in particular in mind.");
          next();
        }
      } else if (st == 3) {
        if (fresh) keep();
        if (!tripPlan.seats) {
          noGoal("Get back in a car with four seats");
          atWheel(0, "Get back to the ladies");
          break;
        }
        goal(AT_OFFICE, "Drive the ladies to Lott's office: Park Av and 48th St", 3);
        if (tripPlan.advance) next();
      } else if (st == 4) {
        if (fresh) {
          for (int i = 0; i < 3; i++) {
            act[i].put(C_BEA + i, hero.p + mine_right() * (1.7f + .1f * i) + vec3{0, .5f, (i - 1) * 1.1f}, 0);
            act[i].walk(door + vec3{0, 0, (i - 1) * .9f}, 1.6f, true);
          }
          say(C_BEA, "Two minutes, dear. Keep it running.");
          say(C_DOT, "Fay, leave the thermos.");
          say(C_FAY, "No.");
        }
        noGoal("Wait for the ladies, engine running");
        if (tripPlan.advance) {
          snd.play(SX_BELL, 1, 0, .7f);
          snd.play(SX_BELL, 1, 0, .75f);
          for (int i = 0; i < 3; i++) {
            act[i].put(C_BEA + i, door + vec3{0, .3f, (i - 1) * .9f}, PI);
            act[i].walk(hero.p + vec3{0, 0, (i - 1) * .5f}, 3.2f, true);
          }
          say(C_FAY, "GO GO GO! I've always wanted to say that!");
          next();
        }
      } else if (st == 5) {
        noGoal("They're coming out!");
        for (int i = 0; i < 3; ++i) {
          if (tripPlan.boarded & (1u << i)) {
            act[i].on = false;
            snd.play(SX_DOOR);
          }
        }
        if (tripPlan.advance) {
          for (int i = 0; i < 3; i++) act[i].on = false;
          next();
        }
      } else if (st == 6) {
        if (fresh) {
          keep();
          hero.heat = tripPlan.heat;
          say(C_DOT, "Forty-one thousand. And he had MINTS, Bea. The good ones.");
          say(C_BEA, "Lose the policemen, dear. We tee off at bingo at four.");
        }
        num[0] = tripPlan.outside;
        if (!tripPlan.seats) {
          noGoal("Get the ladies back in a car with four seats");
          if (tripPlan.took_cab) fail("The ladies took a cab. The cab driver retired on the tip.");
          break;
        }
        if (tripPlan.broken) {
          fail("Bea says it was a lovely drive, dear, but cars go on wheels.");
          return;
        }
        if (tripPlan.chase) {
          if (tripPlan.siren) say(C_FAY, "Is that a siren, or is it my ear?");
          if (tripPlan.left) say(C_DOT, "Left! LEFT! ...Your other left, dear.");
          noGoal("Lose the police: hide, or use a spray shop");
          gDash.goalOn = true;
          gDash.goal = nearSpray();
          break;
        }
        if (tripPlan.tea) {
          num[2] = 1;
          say(C_BEA, "There. They always lose interest around tea time, dear.");
        }
        goal(AT_BINGO, "Bring the ladies to bingo on 10th Av and 51st St", 3);
        if (tripPlan.arrive) {
          for (int i = 0; i < 3; i++) act[i].put(C_BEA + i, hero.p + mine_right() * (2.1f + .5f * (i & 1)) + vec3{0, .5f, (i - 1) * 1.3f}, PI);
          talk(0,
               {{C_BEA, "Eleven minutes early. You're a very gentle getaway, dear."},
                {C_DOT, "I only prayed twice."},
                {C_FAY, "Same time next Wednesday?"},
                {C_BEA, "There was a paper in the box. Lott has bought a block on 47th Street. Isn't that yours?"}},
               [this] { pass(); });
          st = 7;
        }
      }
      break;
    }

    case 8: {  // the coin van and its escort
      auto evaluate = [&](const Vehicle &van, float impact) {
        const gridlock_StoryVan state{
            position, point(van.p), point(AT_COINS), st, cnt, t, dt, len(van.p - hero.p),
            van.health, num[1], impact, num[3], hero.heat, len(hero.v), len(van.v), num[4],
            num[2] != 0, van.driver < 0, aboard(0)};
        return bloodCall<grid_story_coins>(&state);
      };
      if (st == 0) {
        if (fresh)
          talk(0,
               {{C_MURRAY, "One van. Every quarter in the borough. It weighs nine tons and it drives like my brother-in-law."},
                {C_MURRAY, "It goes up Eighth and down Seventh, all day, with two Boot Boys in front and behind."},
                {C_DEX, "And we're going to stop it how?"},
                {C_MURRAY, "Rudely."}},
               [this] { next(); });
      } else if (st == 1) {
        vec3 p0{268, CURB, 330};
        if (!veh(0)) {
          goal(p0, "Find the coin van: 8th Av, near 42nd St", 6, false);
          if (len2(flat(p0 - hero.p)) < 125 * 125) {
            keep(5);
            need(0, VK_VAN, p0, -PI / 2, rgb(0x8a9298));
            need(1, VK_SEDAN, p0 + vec3{0, 0, -11}, -PI / 2, yellow);
            need(2, VK_SEDAN, p0 + vec3{0, 0, 11}, -PI / 2, yellow);
          }
        }
        if (veh(0)) {
          for (int i = 0; i < 3; i++)
            if (Vehicle *c = veh(i)) c->driver = DR_GANG;
          cnt = 1;
          num[1] = 1;
          next();
        }
      } else if (st == 2) {
        if (fresh) say(C_CHIP, "Coin One to base. Nine tons of laundry money, rolling. Nobody EVER robs a coin van. Over.");
        Vehicle *c = veh(0);
        if (!c || c->wrecked) {
          fail("Nine tons of quarters, all over the avenue. Every kid in Midtown says thank you.");
          return;
        }
        tough(c, .35f, num[5]);
        const auto chase = evaluate(*c, rammed(0));
        cnt = chase.corner;
        if (chase.hit) {
          c->health = num[5] = chase.health;
          snd.play(SX_CASH, .5f, 0, 1.6f);
        }
        num[1] = chase.worst;
        if (chase.enlist) {
          num[2] = 1;
          for (int i = 1; i < 3; i++)
            if (veh(i) && !veh(i)->wrecked) police.enlist(car[i].i, 2);
          say(C_CHIP, "Base! We're being ROBBED! ...No, I don't want to hold!");
        }
        drv[0].drive(*c, {chase.target.x, chase.target.y, chase.target.z}, {0, 0, 0}, chase.top, chase.hot, dt);
        for (int i = 1; i < 3; i++)
          if (Vehicle *e = veh(i)) {
            gDash.blip(e->p, 0xff6a3a, BI_ENEMY, true);
            if (!e->wrecked && !chase.hot) drv[i].drive(*e, c->p + c->fwd() * (i == 1 ? 13.f : -13.f), {0, 0, 0}, 15, false, dt);
          }
        gDash.meter = chase.meter;
        gDash.meterName = "THE VAN";
        noGoal(chase.hot ? "Keep ramming the coin van until the driver gives up" : "Ram the coin van off the road");
        gDash.goalOn = true;
        gDash.goal = c->p;
        gDash.blip(c->p, 0xffd040, BI_GOAL, true);
        beacons.add(c->p, 1.8f, 0xffc030);
        num[3] = chase.away;
        if (chase.lost) {
          fail("The van went home. It has a home. It has a HAMMOCK.");
          return;
        }
        if (chase.surrender) {
          c->health = num[5] = .75f;
          for (float &q : c->toe) q *= .3f;
          c->in = VehCtl();
          c->in.brk = 1;
          c->driver = DR_NONE;
          c->mode = VM_SIM;
          act[1].put(C_CHIP, c->at({c->s().door.x, .4f, c->s().door.z - .8f}), c->yaw());
          act[1].walk(c->p + c->right() * -30.f + vec3{0, .5f, 0}, 4.4f, true);
          say(C_CHIP, "TAKE it! They pay me seven-fifty an hour! TAKE IT!");
          next();
        }
      } else if (st == 3) {
        Vehicle *c = veh(0);
        if (!c || c->wrecked) {
          fail("Nine tons of quarters, all over the avenue. Every kid in Midtown says thank you.");
          return;
        }
        const auto delivery = evaluate(*c, 0);
        if (delivery.brake) {
          c->in = VehCtl();
          c->in.brk = 1;
          c->in.hand = true;
        }
        for (int i = 1; i < 3; i++)
          if (Vehicle *e = veh(i)) {
            if (!e->wrecked && e->driver == DR_GANG) gDash.blip(e->p, 0xff6a3a, BI_ENEMY, true);
          }
        if (delivery.recall) police.callOff();
        if (!atWheel(0, "Get in the coin van")) break;
        if (delivery.checkpoint) {
          keep();
          num[4] = 1;
          hero.heat = delivery.heat;
          say(C_MURRAY, "It JINGLES! I can hear it from here! My lot, 45th Street. Turn SLOWLY, it's nine tons!");
        }
        gDash.meter = delivery.meter;
        gDash.meterName = "THE VAN";
        if (delivery.hide) {
          noGoal("Lose the police: hide, or use a spray shop");
          gDash.goalOn = true;
          gDash.goal = nearSpray();
          break;
        }
        if (delivery.escaped) {
          num[4] = 2;
          say(C_MURRAY, "You lost them? In THAT? I'm telling my brother-in-law.");
        }
        goal(AT_COINS, "Drive the van to Murray's lot on 45th St", 3);
        if (delivery.deliver) {
          act[0].put(C_MURRAY, AT_COINS + vec3{3.4f, .4f, 3}, PI);
          talk(0,
               {{C_MURRAY, "Three hundred thousand quarters. You know what this is, kid?"},
                {C_DEX, "Seventy-five grand?"},
                {C_MURRAY, "It's a back injury. Here's your share. In bills. I'm not an animal."}},
               [this] { pass(); });
          st = 4;
        }
      }
      break;
    }

    case 9: {  // the crosstown race
      const vec3 &g = RUN_CARS[0];
      gridlock_StoryRacer lineup[4]{};
      auto grid = [&] {
        if (!bloodCall<grid_story_start_grid>(lineup, 4)) return;
        for (int i = 0; i < 4; ++i) {
          const auto &r = lineup[i];
          need(i, r.muscle ? VK_MUSCLE : VK_SPORT, g + vec3{r.x, 0, r.z}, PI, rgb(r.color));
        }
      };
      if (st == 0) {
        if (fresh)
          talk(0,
               {{C_CHIP, "First Avenue to the Hudson. No boots, no booting, no crying."},
                {C_DEX, "Who cried?"},
                {C_CHIP, "It was RAINING. It was raining in my HELMET. Just get in the car."}},
               [this] { next(); });
        grid();
      } else if (st == 1) {
        grid();
        if (atWheel(0, "Get in the blue Vesper GT")) {
          raceStart(RUN_CARS, 1, 12);
          for (int i = 1; i < 4; i++) raceFoe(i, lineup[i].speed);
          act[0].on = false;
          next();
        }
      } else if (st == 2) {
        if (dead(0)) {
          fail("Your car finished the race early. By itself. In pieces.");
          return;
        }
        const bool on = hero.veh >= 0;
        // Same gate recovery window as the bike race, without its bridge line.
        const auto ride = bloodCall<grid_story_lookout>(dt, num[1], race.count, hero.p.x, on, false, true);
        num[1] = ride.away;
        if (ride.reset_gate) regate();
        int e = raceStep(dt, "Race across town to the river");
        if (!on) atWheel(0, "Back in the car!");
        if (e == 1) {
          if (race.place == 1) {
            phone(C_CHIP, "OK. OK! You're faster. You want to know something? I hate parking. I wanted to be a FLORIST.", 1.5f);
            phone(C_CHIP, "Lott's moving the deed to your block in his own limousine. You didn't hear it from a florist.", 7.5f);
            pass();
          } else
            fail(fmt("Number %d. Chip has started a victory newsletter.", race.place));
        }
      }
      break;
    }

    case 10: {  // off the flight deck
      auto evaluate = [&](const Vehicle *c) {
        const gridlock_StoryFlight state{
            position, DECK_END.x, st, t, dt, num[0], len(hero.v), num[2], c ? len(c->v) : 0.f, c ? c->in.thr : 0.f,
            aboard(0), hero.veh >= 0, hero.mode == PM_SWIM, hero.mode == PM_FOOT,
            num[1] != 0, places.busy(), gDash.line.empty(), fresh};
        return bloodCall<grid_story_flight>(&state);
      };
      if (st == 0) {
        if (fresh)
          talk(0,
               {{C_VIC, "Act three! The hero has lost everything. He looks at the river. The river looks back."},
                {C_VIC, "Up the ramp, down the flight deck, off the end, splash. Swim to the ladder. Emotion!"},
                {C_DEX, "Is the car waterproof?"},
                {C_VIC, "Is a TEAR waterproof? ACTION!"}},
               [this] { next(); });
        need(0, VK_SPORT, {-484, 1, 17}, PI, rgb(0xf0641a));
      } else if (st == 1) {
        need(0, VK_SPORT, {-484, 1, 17}, PI, rgb(0xf0641a));
        if (dead(0)) {
          fail("The car died in rehearsal. Vic has dedicated the film to it.");
          return;
        }
        if (atWheel(0, "Get in the orange Vesper GT")) {
          goal({-606, 14, 17}, "Up the ramp to the flight deck. Slowly: it turns left at the top", 2.4f);
          if (evaluate(veh(0)).ramp) next();
        }
      } else if (st == 2) {
        if (fresh) say(C_VIC, "Beautiful! Now WEST! Off the end! Think of your mother!");
        if (dead(0)) {
          fail("The car died in rehearsal. Vic has dedicated the film to it.");
          return;
        }
        const Vehicle *g = need(0, VK_SPORT, {-625, 15.3f, 44}, PI, rgb(0xf0641a));
        const auto flight = evaluate(g);
        num[0] = flight.peak;
        num[1] = flight.turned ? 1.f : 0.f;
        num[2] = flight.stuck;
        if (flight.reset) {
          places.dip([this] {
            if (cur != 10 || !aboard(0)) return;
            const vec3 p{-625, 15.3f, 44};
            player.toFoot(p, PI);
            cars.remove(car[0].i);
            car[0] = Slot();
            if (Vehicle *c = need(0, VK_SPORT, p, PI, rgb(0xf0641a))) player.enter(c->id);
            mcam.yaw = cam.yaw = PI;
            say(C_VIC, "CUT! Back to one! I have a second car. It is my cousin's. Do not tell him.");
          });
        }  // clipped the ramp and wedged in the deck
        if (flight.guide) {
          if (!flight.turned)
            goal({-604, 16, 34}, "Left, between the parked jets", 2.4f);
          else
            goal(DECK_END, "Full speed off the end of the flight deck", 4);
        }
        if (flight.filming) atWheel(0, "Get back in. He's still filming");
        if (flight.wrong_end) {
          fail("Wrong end. That was the parking side of the river.");
          return;
        }
        if (flight.splash) next();
        if (flight.reenter) atWheel(0, "Get back in the car");
      } else if (st == 3) {
        if (fresh) {
          snd.play(SX_CHEER, .8f);
          gDash.say("CUT!", fmt("%.0f mph into the Hudson", num[0] * 2.237f), 0xffc020, 4);
          say(C_VIC, "I'm crying! The whole crew is crying! It's me and a cousin, but STILL!");
          say(C_VIC, "One question. You did take the camera out of the trunk?");
          say(C_DEX, "...What camera?");
        }
        noGoal("The scene is in the can. The can is in the river");
        if (evaluate(nullptr).finish) {
          phone(C_VIC, "The fish are professionals. We'll use the fish footage.", 1);
          pass();
        }
      }
      break;
    }

    case 11: {  // everything at once
      auto evaluate = [&](const Vehicle *limo, const Vehicle *truck) {
        const gridlock_StoryLimo state{
            position, point(AT_LIMO), point(AT_TURN), BR_Z, NJ_TOP, SHORE_W, NJ_SHORE,
            st, dt, t, hero.heat, police.cap, hero.hp, limo ? limo->health : 0.f,
            truck ? truck->p.x : 0.f, truck ? len(truck->p - hero.p) : 0.f, num[1], num[2],
            aboard(0), fresh, hero.mode == PM_SWIM, num[5] != 0, num[3] != 0, truck && !truck->wrecked, num[6] != 0};
        return bloodCall<grid_story_escape>(&state);
      };
      if (st == 0) {
        if (fresh) {
          act[1].put(C_MURRAY, DEF[11].at + vec3{1.4f, 0, .5f}, -PI / 2);
          act[2].put(C_MO, DEF[11].at + vec3{-1.4f, 0, .4f}, -PI / 2);
          act[3].put(C_BEA, DEF[11].at + vec3{2.7f, 0, 1}, -PI / 2);
          talk(0,
               {{C_MINA, "Monday, Dex. Bulldozers. Nine floors of parking where the half pipe is."},
                {C_BEA, "He carries the deed with him, dear. In the limousine. Next to the mints."},
                {C_MURRAY, "The limo's in his private lot on 45th, off Eighth. Every cop in town eats free at his meters."},
                {C_MO, "Lorraine says: get it to her yard, and there's a ramp. Don't ask what's after the ramp."},
                {C_DEX, "What's after the ramp?"},
                {C_MINA, "New Jersey, mostly. GO!"}},
               [this] { next(); });
        }
      } else if (st == 1) {
        need(0, VK_LIMO, AT_LIMO, PI / 2, rgb(0x0c0d10));
        goal(AT_LIMO, "Steal Lott's limousine from the lot on 45th St", 2.4f);
        if (Vehicle *c = veh(0)) gDash.goal = c->p;
        const auto theft = evaluate(veh(0), nullptr);
        if (theft.guards && goons.empty() && Driver::loaded(AT_LIMO)) {
          goon(AT_LIMO + vec3{-3, 0, 4.6f}, PI / 2);
          goon(AT_LIMO + vec3{4, 0, 10}, PI / 2);
        }
        if (theft.alert && !goons.empty()) {
          num[6] = 1;
          police.rouse(goons[0], "It's the skateboard guy! GET him!");
          if (goons.size() > 1) police.rouse(goons[1], "Mr. Lott! He's touching the MINTS!");
        }
        if (theft.advance) next();
      } else if (st >= 2 && st <= 4) {
        Vehicle *c = veh(0);
        if (!c || c->wrecked) {
          fail("The deed is ash. So is the limousine. So are the mints.");
          return;
        }
        tough(c, .5f, num[4]);
        for (int i = 1; i < 4; i++)
          if (Vehicle *e = veh(i))
            if (!e->wrecked)
              if (e->driver == DR_GANG) gDash.blip(e->p, 0xff6a3a, BI_ENEMY, true);
        Vehicle *truck = nullptr;
        if (st == 3) {
          static const vec3 tank{-900, 46, -764}, wall[] = {{-640, 46, -769}, {-643, 46, -763}, {-1180, 46, -769}, {-1184, 46, -758}};
          for (int i = 0; i < 4; i++)
            if (Vehicle *w = need(4 + i, VK_POLICE, wall[i], i & 1 ? 1.9f : 1.2f)) {
              w->siren = true;
              w->lights |= VL_SIREN;
            }
          truck = need(8, VK_TRUCK, tank, PI - .5f, rgb(0xd8d2c0));
        }
        const auto escape = evaluate(c, truck);
        hero.heat = escape.before;
        if (st == 2) {
          if (fresh) {
            keep();
            say(C_LOTT, "MY LIMOUSINE! MY DEED! MY MINTS! Boots! Cops! CONES! EVERYBODY!");
            phone(C_MINA, "Up Tenth, left on 57th, over the bridge. We're all listening on Murray's radio. No pressure.", 5);
            num[0] = 0;
          }
          need(1, VK_MUSCLE, {88, 1, 60}, -PI / 2, yellow);
          need(2, VK_VAN, {80, 1, 74}, -PI / 2, yellow);
          if (escape.hunt) {
            num[5] = 1;
            police.cap = limits.base_cap;
            hero.heat = escape.heat;
          }  // the hunt is on once he is out of the lot, whose only gate they would block
          for (int i = 1; i < 3; i++)
            if (num[5] > 0 && veh(i) && !(cnt >> i & 1)) {
              cnt |= 1 << i;
              police.enlist(car[i].i, 2);
            }
          if (!atWheel(0, "Get back in the limousine")) break;
          goal({-150, 6, -757}, "Get the limousine to the bridge: 57th St and 10th Av", 6);
          if (escape.advance) next();
        } else if (st == 3) {
          if (fresh) {
            keep();
            say(C_LOTT, "He's on the BRIDGE! Close the bridge! What do you mean, we don't OWN the bridge? BUY the bridge!");
          }
          if (truck) {
            if (escape.smoke) {
              num[1] = 1;
              phone(C_MURRAY, "Kid, there's a truck on the bridge and it's SMOKING. Is it supposed to be SMOKING?");
            }
            if (escape.explode) {
              num[1] = 2;
              cars.explode(truck->id);
            }
          }
          if (!atWheel(0, "Get back in the limousine")) break;
          goal({-1400, 42, -757}, "Across the bridge to New Jersey. Nothing stops for red", 6, false);
          if (escape.advance) next();
        } else {  // a dead end with a plywood ramp, a cliff, a road at its foot and then the river
          if (fresh) {
            keep();
            say(C_LORRAINE, "I see you, hon! Left on Palisade Avenue, left on Duer Place. It's a dead end.");
            say(C_DEX, "And THEN what?");
            say(C_LORRAINE, "Then it's a dead end with a RAMP. I built it for a dentist. Do not brake.");
            num[2] = 0;
          }
          if (escape.river) {
            next(5);
            return;
          }
          hero.hp = escape.hp;
          if (escape.need_car && !atWheel(0, "Get back in the limousine")) break;
          num[2] = escape.route;
          if (escape.checkpoint) {
            c->health = escape.health;
            keep();
            say(C_LOTT, "It's a DEAD END! Everybody wait at the corner! He HAS to come back out!");
          }
          if (num[2] == 0)
            goal(AT_TURN, "To Duer Place: go left on Palisade Av", 6);
          else if (num[2] == 1)
            goal(AT_CLIFF, "Floor it! Off the end of Duer Place, into the Hudson", 5);
          else {
            if (escape.river_hint) {
              num[3] = 1;
              say(C_LORRAINE, "Still rolling? Good. The river is the wet thing straight ahead.");
            }
            goal(AT_RIVER, "Across River Road and into the Hudson!", 5);
          }
        }
        if (escape.bounty) say(C_LOTT, "One hundred dollars to whoever boots that car! ...FIVE hundred! ...In VOUCHERS!");
      } else if (st == 5) {
        const auto ending = evaluate(nullptr, nullptr);
        hero.hp = ending.hp;
        hero.heat = ending.heat;
        if (fresh) {
          own = false;
          snd.play(SX_CHEER, 1);
          gDash.say("SPLASH", "Officially, he drowned. Officially, so did the limousine.", 0xffc020, 4);
          say(C_LOTT, "He's gone. The deed is gone. It's all at the bottom of the... what do you mean, a FREEZER BAG?");
        }
        noGoal("Hold your breath");
        if (ending.home) {
          places.dip([this] {
            if (cur != 11) return;
            vec3 p = onLand(DEF[11].at + vec3{0, .5f, -2.2f});
            W.stream(p, {0, 0, 0}, true);
            player.toFoot(p, PI / 2);
            mcam.yaw = PI / 2;
            hero.hp = 1;
            act[0].put(C_MINA, DEF[11].at, -PI / 2);
            act[1].put(C_MURRAY, DEF[11].at + vec3{1.4f, 0, .5f}, -PI / 2);
            act[2].put(C_MO, DEF[11].at + vec3{-1.4f, 0, .4f}, -PI / 2);
            act[3].put(C_BEA, DEF[11].at + vec3{2.7f, 0, 1}, -PI / 2);
            act[4].put(C_LORRAINE, DEF[11].at + vec3{-2.8f, 0, 1}, -PI / 2);
            act[5].put(C_VIC, DEF[11].at + vec3{4, 0, .6f}, -PI / 2);
            act[6].put(C_CHIP, DEF[11].at + vec3{-4.1f, 0, .8f}, -PI / 2);
            talk(0,
                 {{C_MINA, "You're soaked. You smell like the Hudson. Is that..."},
                  {C_DEX, "The deed. In a freezer bag. Lorraine thinks of everything."},
                  {C_LORRAINE, "I ship cars in water, hon."},
                  {C_VIC, "We filmed the whole thing! It has a beginning! I've NEVER had a beginning!"},
                  {C_CHIP, "I brought flowers. It's a new thing I'm trying."},
                  {C_MURRAY, "So who owns the block?"},
                  {C_MINA, "It says here: 'the bearer'. Dex, hold this. Now... who wants to skate?"}},
                 [this] { pass(); });
          });
          st = 6;
        }
      }
      break;
    }
    default:
      break;
  }
}
// ---- work for anybody, any time: cab fares, police work, races, laps, tricks and the export list ----
struct RaceDef {
  const char *name;
  int kind;
  float top;
  int laps;
  long purse;
  float yaw;
  std::vector<vec3> gate;
};  // kind: the vehicle everybody rides
static const RaceDef RACES[] = {
    {"HIGHWAY ROBBERY", VK_MUSCLE, 24, 1, 1500, -PI / 2, {{-434, 1, 720}, {-434, 1, 420}, {-434, 1, 120}, {-434, 1, -110}, {-434, 1, -340}}},
    {"THE THEATER LOOP",
     VK_SPORT,
     22,
     1,
     2500,
     -PI / 2,
     {{264, 1, 116}, {264, 1, -340}, {264, 1, -640}, {352, 1, -756}, {440, 1, -640}, {440, 1, -340}, {440, 1, 38}, {352, 1, 152}}},
    {"PALISADES PLUNGE",
     VK_SPORTBIKE,
     22.5f,
     1,
     2500,
     PI / 2,
     {{-1423, 41, -560}, {-1423, 41, -200}, {-1423, 41, 90}, {-1423, 41, 180}, {-1300, 3, -60}, {-1300, 3, -500}, {-1300, 3, -960}}},
    {"MESSENGERS' BALL",
     VK_BMX,
     9.6f,
     1,
     900,
     PI / 2,
     {{792, 1, -490}, {792, 1, -266}, {792, 1, 38}, {704, 1, 152}, {616, 1, 114}, {616, 1, -190}, {704, 1, -228}, {792, 1, -190}, {792, 1, 38}}},
};
static const int RACE_N = sizeof RACES / sizeof *RACES;
struct TrickDef {
  const char *name;
  vec3 p;
  float r, time;
  long score, pay;
};
static const TrickDef SPOTS[] = {{"THE BLOCK", {-24, 1, 6.6f}, 75, 60, 8000, 400},     {"BRYANT PARK", {600, 1, 392}, 90, 60, 9000, 500},
                                 {"THE BOWL", {527, 1.6f, -1001}, 45, 60, 12000, 700}, {"FIREHOUSE", {-1574, 41, -362}, 40, 60, 15000, 900},
                                 {"RINK SIDE", {776, 1, -196}, 60, 60, 8000, 600},     {"PIER PRESSURE", {-470, 1, 640}, 70, 60, 6000, 500},
                                 {"HOME PLATE", {-1500, 41, 300}, 60, 60, 15000, 800}, {"UPTOWN MARBLE", {1350, 1, -482}, 60, 60, 12000, 800}};
static const int SPOT_N = sizeof SPOTS / sizeof *SPOTS;
static const struct {
  int kind;
  const char *what;
} LIST[] = {{VK_SPORT, "a sporty one (Vesper GT)"},
            {VK_LIMO, "a long one (limousine)"},
            {VK_MUSCLE, "a loud one (Bandit 427)"},
            {VK_POLICE, "something with a siren"},
            {VK_CHOPPER, "two wheels, big heart (Night Shift)"},
            {VK_VAN, "a van. any van"},
            {VK_BUS, "a bus (long story)"},
            {VK_TRUCK, "a truck. with a hat"}};
static const int LIST_N = 8;
static const vec3 LAP_AT{-1771, 27, 694};

// A free place to stand on a pavement between r0 and r1 metres away.
vec3 Missions::kerb(vec3 c, float r0, float r1) {
  static std::vector<int> ln;
  gMap.around(c, r1, ln);
  for (int tr = 0; tr < 60 && !ln.empty(); tr++) {
    const Lane &l = gMap.lane[ln[r.i((int)ln.size())]];
    if (l.link || l.len < 40) continue;
    vec3 d, p = gMap.at((int)(&l - &gMap.lane[0]), r.r(14, l.len - 14), &d);
    float D = len(flat(p - c));
    if (D < r0 || D > r1 || p.y > c.y + 25 || !Driver::loaded(p)) continue;
    vec3 sd{-d.z, 0, d.x};
    for (float o = 1.5f; o < 10; o += .5f) {
      vec3 q = p + sd * o;
      float g = W.ground(q.x, q.z, p.y + .5f).y;
      if (g > p.y + .08f && g < p.y + .4f) {
        q += sd * .7f;
        q.y = g;
        if (Player::roomAt(q)) return q;
        break;
      }
    }
  }
  return {0, -1e6f, 0};
}
void Missions::sideBegin(int kind, int n) {
  clean();
  cur = kind;
  story = false;
  st = 0;
  t = total = 0;
  enter = true;
  cnt = n;
  shift = 0;
  streak = 0;
  routePend = false;
  for (auto &q : num) q = 0;
  for (auto &a : act) a.on = false;
  race = Race();
  for (auto &d : drv) d = Driver();
}

// Taxis and couriers share dispatch. Only map queries and visible actions
// need the live world. Blood advances the meter once per simulated tick.
void Missions::dispatch(float dt) {
  static const char *chat[] = {"Take the scenic route. No, the OTHER scenic route.",
                               "Is it always this fast, or am I having a stroke?",
                               "I'm late for my own surprise party.",
                               "You're not Murray. Murray sings.",
                               "My ex lives there. Wait in front. Honk a lot.",
                               "I once met a man who found a parking space on 43rd. He was radiant.",
                               "Do you take buttons?",
                               "Don't talk to me. OK, talk to me.",
                               "I have a parrot in this bag. Don't brake.",
                               "If you hit the pothole on Sixth, I can see my old apartment.",
                               "Follow that... never mind. It turned.",
                               "I'm a critic. Of taxis."};
  const bool parcel = cur == COURIER;
  Vehicle *c = mine();
  const bool usable = c && !c->wrecked && (parcel ? c->s().cls != VC_CAR : c->kind == VK_CAB);
  if (!parcel && usable) nurse(.6f);  // the meter sees the adjusted cab health
  CastMember &a = act[0];
  const gridlock_ShiftFrame frame{cur, st, dt, t, num[7], 0, usable, gKeys.act};
  gridlock_MissionRun run{num[0], num[1], num[2], num[3], streak, streakBest, shift};
  gridlock_ShiftTrip trip{};
  trip.fresh = fresh;
  trip.retry = fmodf(t, 1) < dt;
  trip.pending = routePend;
  trip.down = hero.mode == PM_RAGDOLL || hero.dead;
  trip.speed = len(hero.v);
  trip.health = c ? c->health : 0;
  auto evaluate = [&] {
    const vec3 delta = ((st == 0 && !parcel) ? a.p : mark[0]) - hero.p;
    trip.distance_sq = len2(flat(delta));
    trip.distance = sqrtf(trip.distance_sq);
    trip.height = delta.y;
    trip.actor = a.on;
    return bloodCall<grid_shift_trip>(&run, &frame, &trip);
  };
  auto plan = evaluate();
  num[7] = plan.gate.away;
  if (plan.gate.leave) {
    gKeys.act = false;
    quit("END OF SHIFT");
    return;
  }
  auto commit = [&] {
    num[0] = run.remaining;
    num[1] = run.fee;
    num[2] = run.condition;
    num[3] = run.fallen;
    streak = run.streak;
    streakBest = run.best;
    shift = run.shift;
  };
  if (parcel && st == 1 && !routePend) {
    if (plan.result.damage) {
      static const char *ow[] = {"The package is not a coffee table!", "You delivered that one sideways.", "That crunch was the contents."};
      gDash.say("DISPATCH", ow[r.i(3)], 0xffb04a, 2.5f);
    }
    if (plan.result.expired) {
      commit();
      gDash.say("DISPATCH", "Too late. They gave the job to a rollerblader", 0xffb04a, 3);
      next(2);
      return;
    }
  }
  if (plan.gate.waiting) {
    commit();
    if (parcel) noGoal("You need a bike for this. Any two wheels will do");
    else if (!plan.gate.timeout) noGoal("Get back in a cab, or the shift is over");
    if (plan.gate.timeout) quit(parcel ? "SHIFT DROPPED" : "END OF SHIFT");
    return;
  }
  if (parcel) nurse(.5f);
  else c->lights = st == 0 ? c->lights | VL_TAXI : c->lights & ~VL_TAXI;
  gDash.countName = parcel ? "RUNS" : "FARES";
  gDash.count = streak;
  gDash.countMax = 0;
  if (st == 0) {
    if (!parcel && total < dt * 1.5f) gDash.say("ON DUTY", "Nobody in this town ever tickets a cab", 0xffc020, 3);
    if (plan.search) {
      vec3 p{0, -1e6f, 0};
      if (parcel) p = kerb(hero.p, 35, 110);
      else {
        // One-way streets make the closest passenger by road the best choice.
        float bestWay = 1e9f;
        for (int k = 0; k < 8; ++k) {
          const vec3 q = kerb(hero.p, 45, 125);
          if (q.y < -1e5f) continue;
          float way = 0;
          const auto w = gMap.route(hero.p, q, c->fwd());
          for (size_t i = 1; i < w.size(); ++i) way += len(w[i] - w[i - 1]);
          if (way < bestWay) {
            bestWay = way;
            p = q;
          }
        }
      }
      if (p.y > -1e5f) {
        if (parcel) mark[0] = p;
        a.put(C_FARE, p, 0, r.next());
        a.face = atan2f(hero.p.z - p.z, hero.p.x - p.x);
        if (parcel && fresh) gDash.say("DISPATCH", "Package on the kerb. Ride over, pick it up, keep the rubber side down", 0xffb04a, 3);
      }
      trip.searched = true;
      plan = evaluate();
    }
    if (!a.on) {
      noGoal(parcel ? "Looking for a pickup... keep riding" : "Looking for a fare... keep driving");
      return;
    }
    if (plan.dismiss) {
      a.on = false;
      return;
    }
    if (parcel) goal(mark[0], "Pick up the package. E: end the shift", 2);
    else goal(a.home, "Pick up the fare. E: end the shift", 2);
    if (plan.walk) a.walk(c->at({-.4f, 0, c->local(a.p).z > 0 ? 1.5f : -1.5f}), 2.4f);
    if (plan.collect) {
      a.on = false;
      snd.play(SX_DOOR);
      routePend = parcel;
      next();
    }
    return;
  }
  if (plan.plan_route) {
    // The street graph is fixed once the city has been built.
    static const auto stops = [] {
      std::vector<gridlock_ShiftLane> v;
      v.reserve(gMap.lane.size());
      for (const Lane &l : gMap.lane) {
        const vec3 mid = l.p[l.p.size() / 2];
        v.push_back({mid.x, mid.z, l.len, bool(l.link)});
      }
      return v;
    }();
    gridlock_Rng rng{r.s};
    const int lane = bloodCall<grid_shift_destination>(&rng, parcel, hero.p.x, hero.p.z, stops.data(), stops.size());
    r.s = rng.s;
    if (lane >= 0) {
      const auto &points = gMap.lane[lane].p;
      mark[0] = points[points.size() / 2];
    } else mark[0] = gMap.node[r.i((int)gMap.node.size())].p;
    mark[0].y += .5f;
    where = std::string(gMap.nameAt(mark[0])) + ", " + DS_NAME[districtAt(mark[0])];
    const auto w = gMap.route(hero.p, mark[0], c->fwd());
    for (size_t i = 1; i < w.size(); ++i) trip.route += len(w[i] - w[i - 1]);
    trip.routed = true;
    plan = evaluate();
    routePend = false;
    if (parcel) gDash.say("DISPATCH", "Run it to " + where + ". Undamaged and on time is the whole job", 0xffb04a, 3);
    else gDash.talk("FARE", where + ". " + chat[r.i(12)]);
  }
  commit();
  const auto &fare = plan.result;
  if (parcel) {
    if (st == 1) {
      gDash.timer = fare.timer;
      goal(mark[0], "Deliver to " + where, 3);
      if (fare.delivered) {
        chalRun(streak);
        places.pay(fare.pay, streak > 1 ? fmt("%d runs in a row", streak).c_str() : "Signed, sealed, delivered");
        snd.play(SX_CASH, .5f);
        next(2);
      }
    }
  } else {
    gDash.timer = fare.timer;
    goal(mark[0], "Drive to " + where, 3);
    if (fare.damage) {
      static const char *ow[] = {"HEY! My spine!", "That was a mailbox! With MAIL in it!", "I'm deducting that!"};
      gDash.talk("FARE", ow[r.i(3)]);
    }
    if (fare.expired) {
      gDash.talk("FARE", "I could have WALKED. I'm getting out. Here's nothing.");
      a.put(C_FARE, hero.p + c->right() * 2 + vec3{0, .4f, 0}, c->yaw(), 1);
      a.walk(a.p + c->right() * 14, 1.6f, true);
      next(2);
      return;
    }
    if (fare.delivered) {
      places.pay(fare.pay, streak > 1 ? fmt("%d fares in a row", streak).c_str() : "Keep the change");
      a.put(C_FARE, hero.p + c->right() * 2.1f + vec3{0, .4f, 0}, c->yaw(), r.next());
      a.walk(a.p + c->right() * 16, 1.6f, true);
      snd.play(SX_DOOR);
      next(2);
    }
  }
  if (plan.gate.restart) {
    a.on = false;
    next(0);
  }
}

void Missions::vigil(float dt) {
  static const char *who[] = {"A man who microwaves fish at the office",
                              "The guy who sold the bridge. Twice",
                              "A dentist in Rotterdam's worst enemy",
                              "A pickpocket with very cold hands",
                              "Somebody who talks during movies",
                              "A squeegee man who used soup",
                              "An usher gone bad",
                              "The Upper East Side Umbrella Thief"};
  Vehicle *c = mine();
  const gridlock_ShiftFrame frame{cur, st, dt, t, num[7], 0, c && c->kind == VK_POLICE && !c->wrecked, gKeys.act};
  Vehicle *target = st == 1 ? veh(0) : nullptr;
  const auto window = bloodCall<grid_patrol_window>(&frame, level, num[0], fresh, target != nullptr);
  const auto &gate = window.gate;
  num[7] = gate.away;
  if (gate.leave || gate.timeout) {
    if (gate.leave) gKeys.act = false;
    quit("BADGE RETURNED");
    return;
  }
  if (gate.waiting) {
    noGoal("Get back in a police car, or hand in the badge");
    return;
  }
  if (window.dispatch) {
    level = window.level;
    if (window.reset_slot) car[0] = Slot();
    if (window.attempts) {
      // As in dispatch(), these lanes belong to the immutable city graph.
      static const auto lanes = [] {
        std::vector<gridlock_PatrolLane> table;
        table.reserve(gMap.lane.size());
        for (const auto &l : gMap.lane) {
          vec3 d, p{};
          if (l.p.size() > 1) p = gMap.at((int)table.size(), l.len * .5f, &d);
          else if (!l.p.empty()) p = l.p[0];
          table.push_back({{p.x, p.y, p.z}, l.len, bool(l.link)});
        }
        return table;
      }();
      static std::vector<int> ln;
      gMap.around(hero.p, 170, ln);
      const gridlock_DynamicsVec playerPos{hero.p.x, hero.p.y, hero.p.z};
      static std::vector<gridlock_PatrolCandidate> choices;
      choices.resize(window.attempts);
      int left = window.attempts;
      while (left && !ln.empty()) {
        gridlock_Rng random{r.s};
        int count = bloodCall<grid_patrol_search>(&random, &playerPos, ln.data(), ln.size(),
                                                  lanes.data(), lanes.size(), choices.data(), left);
        // Occupied lanes consume just the lane draws. Only a failed need()
        // changes the remaining sequence and requires another batch.
        left = 0;
        r.s = random.s;
        for (int k = 0; k < count; ++k) {
          const auto &pick = choices[k];
          vec3 d, p = gMap.at(pick.lane, gMap.lane[pick.lane].len * .5f, &d);
          if (cars.nearest(p, 6) >= 0) continue;
          r.s = pick.after_kind;
          Vehicle *q = need(0, pick.kind, p + vec3{0, .5f, 0}, atan2f(d.z, d.x));
          if (!q) {
            left = pick.left;
            break;
          }
          q->driver = DR_GANG;
          q->mode = VM_SIM;
          q->engine = true;
          num[0] = window.duration;
          drv[0] = Driver();
          r.s = pick.after_line;
          gDash.talk("DISPATCH", std::string(who[pick.line]) + ", " + gMap.nameAt(p) + ". Stop the car.");
          next();
          break;
        }
      }
    }
    noGoal("Dispatch is typing with two fingers...");
  } else if (window.chase) {
    Vehicle *q = target;
    gDash.countName = "ARRESTS";
    gDash.count = streak;
    gDash.countMax = 0;
    if (!q) {
      num[0] = window.remaining;
      gDash.timer = std::max(0.f, num[0]);
      next(window.next_stage);
      return;
    }
    nurse(.5f);
    vec3 fw = flat(q->p - hero.p);
    const gridlock_MissionChase chase{
        shift, streak, level, num[0], q->health, rammed(0), len(q->v), len(fw), dt,
        len(q->p - c->p) < q->s().half.x + c->s().half.x + 1.2f, q->wrecked};
    static const auto nodes = [] {
      std::vector<gridlock_DynamicsVec> table;
      table.reserve(gMap.node.size());
      for (const auto &n : gMap.node) table.push_back({n.p.x, n.p.y, n.p.z});
      return table;
    }();
    const gridlock_PatrolTrail trail{{hero.p.x, hero.p.y, hero.p.z}, {q->p.x, q->p.y, q->p.z},
                                     {mark[0].x, mark[0].y, mark[0].z}, t};
    gridlock_Rng random{r.s};
    const auto pursuit = bloodCall<grid_patrol_pursuit>(&chase, &trail, nodes.data(), nodes.size(), &random);
    r.s = random.s;
    const auto &arrest = pursuit.arrest;
    num[0] = arrest.remaining;
    gDash.timer = std::max(0.f, num[0]);
    q->health = arrest.health;
    streak = arrest.streak;
    level = arrest.level;
    shift = arrest.shift;
    if (arrest.stopped) {
      places.pay(arrest.pay, fmt("Suspect %d stopped", streak).c_str());
      q->in = VehCtl();
      q->in.brk = 1;
      q->driver = DR_NONE;
      q->mission = false;
      hero.heat = 0;
      next(pursuit.next_stage);
      return;
    }
    if (pursuit.waypoint >= 0) mark[0] = gMap.node[pursuit.waypoint].p;
    drv[0].drive(*q, mark[0], {0, 0, 0}, arrest.top, true, dt);
    goal(q->p, "Ram the suspect's car, or box it in. E: hand in the badge", 1.5f);
    gDash.meter = arrest.meter;
    gDash.meterName = "SUSPECT";
    if (arrest.escaped) {
      gDash.talk("DISPATCH", "Lost him. He just called in to say thanks.");
      q->mission = false;
      next(pursuit.next_stage);
    }
  } else if (window.next_stage >= 0)
    next(window.next_stage);
}

// In the dark while the grid lines up the traffic is laid out anew (last), as thin as a race wants it.
void Missions::street(float dt) {
  const RaceDef &d = RACES[cnt];
  vec3 f = yawDir(d.yaw), s{-f.z, 0, f.x};
  if (st == 0) {
    if (num[1] > 0 || places.busy()) return;
    num[1] = 1;
    places.dip([this, &d, f, s] {
      if (cur != STREET) return;
      for (int i = 1; i < 4; i++) {
        static const unsigned c[] = {0xf5c518, 0x1a9a4a, 0xd8201a};
        vec3 p = d.gate[0] + s * ((i & 1) ? 3.f : 0.f) - f * (VEH[d.kind].half.x * 2 + 1.2f) * (float)(i / 2);
        need(i, d.kind, p, d.yaw, rgb(c[i - 1]));
      }
      if (Vehicle *c = mine()) {
        vec3 p = onLand(d.gate[0]);
        c->p = p;
        c->q = qaxis({0, 1, 0}, -d.yaw);
        c->v = c->w = {0, 0, 0};
        mcam.yaw = d.yaw;
      }
      traffic.last.x += 1e6f;
      raceStart(d.gate, d.laps, 12);
      for (int i = 1; i < 4; i++) raceFoe(i, d.top + i * .5f);
      next();
    });
    return;
  }
  const gridlock_ShiftFrame frame{cur, st, dt, t, num[0], race.count, mine() != nullptr, false};
  const auto gate = bloodCall<grid_shift_gate>(&frame);
  num[0] = gate.away;
  if (gate.waiting) {
    if (gate.timeout) {
      fail("You need something to drive to win a race. It's in the rules.");
      return;
    }
    noGoal("Get back in the race!");
    return;
  }
  nurse(.4f);
  if (raceStep(dt, d.name)) {
    const auto award = bloodCall<grid_mission_street>(raced, cnt, d.purse, race.place);
    if (award.won) {
      raced = award.flags;
      const long p = award.pay;
      places.pay(p);
      gDash.say("FIRST PLACE", std::string(d.name) + "  $" + commas(p) + fmt("  in %d:%02d", (int)race.t / 60, (int)race.t % 60), 0xffc020, 4);
      snd.play(SX_CHEER, .8f);
      quit("");
    } else
      fail(race.place == 2 ? "Number 2. Second place is just the first loser with nicer hair."
                           : fmt("Number %d. They gave your trophy to a traffic cone.", race.place));
  }
}

void Missions::cross(float dt) {
  if (fresh) {
    raceStart(NJ_TRACK, 1, 11, false);
    race.gate.push_back(NJ_TRACK[0]);
    race.count = 0;
  }
  Vehicle *c = mine();
  const gridlock_ShiftFrame frame{cur, st, dt, t, num[0], race.count, c && c->s().cls != VC_CAR, false};
  const auto gate = bloodCall<grid_shift_gate>(&frame);
  num[0] = gate.away;
  if (gate.waiting) {
    if (gate.timeout) {
      fail("The track is for things with two wheels.");
      return;
    }
    noGoal("Back on the bike!");
    race.t += dt;
    return;
  }
  int e = raceStep(dt, "One lap of the pit. Follow the gates");
  gDash.timer = race.t;
  gDash.countName = "GATE";
  gDash.count = race.at - 1;
  gDash.countMax = race.last();
  if (e) {
    const auto lap = bloodCall<grid_mission_cross>(race.t, best);
    static const char *const medals[] = {"GOLD", "SILVER", "BRONZE", "FINISHED"};
    best = lap.best;
    places.pay(lap.pay);
    gDash.say(fmt("%s  %.2f", medals[lap.medal], race.t),
              lap.record ? "Best lap so far. $" + commas(lap.pay) : fmt("Your best is %.2f", best), 0xffc020, 4.5f);
    snd.play(SX_CHEER, .7f);
    quit("");
  }
}

void Missions::tricks(float dt) {
  const TrickDef &d = SPOTS[cnt];
  if (fresh) {
    num[0] = d.time;
    num[1] = (float)sk8.score;
    gDash.say(d.name, fmt("%s points in %.0f seconds", commas(d.score).c_str(), d.time), 0xff8ad0, 2.5f);
    sk8.recent.clear();
  }
  const gridlock_MissionSpot spot{sk8.score, d.score, d.pay, num[1], num[0], dt,
                                  len(flat(hero.p - d.p)), d.r, beaten, cnt, SPOT_N, sk8.cb.on};
  const auto result = bloodCall<grid_mission_tricks>(&spot);
  num[0] = result.remaining;
  const long got = result.points;
  gDash.timer = std::max(0.f, num[0]);
  gDash.countName = "POINTS";
  gDash.count = (int)got;
  gDash.countMax = (int)d.score;
  noGoal("Skate or ride: bank the points before the time is up");
  beacons.add(onLand(d.p), .6f, 0xff8ad0, false);
  if (result.won) {
    beaten = result.flags;
    places.pay(result.fee);
    gDash.say("SPOT CLEARED", fmt("%s  %d/%d  $%s", d.name, result.cleared, SPOT_N, commas(result.fee).c_str()), 0xff8ad0, 4);
    if (result.bonus) places.pay(result.bonus, "Every spot in two states");
    snd.play(SX_CHEER, .8f);
    quit("");
  } else if (result.outside)
    fail("You rolled off the spot.");
  else if (result.shortfall)
    fail(fmt("%s points short. The pigeons gave you a four.", commas(d.score - got).c_str()));
  else if (result.overtime)
    fail("Time!");
}

// Lorraine takes any car that is on her list, whenever it rolls into the yellow bay.
void Missions::yard() {
  if (len2(flat(hero.p - NJ_YARD)) > 100 * 100) return;
  if (!(done >> 2 & 1)) return;
  if (wanted.empty())
    for (int i = 0; i < LIST_N; i++) wanted.push_back(LIST[i].kind);
  if (hero.veh < 0 && near2(onLand(WANTED.p), hero.p, 3)) {
    std::string l;
    for (auto &q : LIST)
      if (std::find(wanted.begin(), wanted.end(), q.kind) != wanted.end()) l += (l.empty() ? "" : ", ") + std::string(q.what);
    gDash.hint("Still wanted: " + l, .3f);
  }
  Vehicle *c = mine();
  if (!c) return;
  gridlock_Rng random{r.s};
  const gridlock_YardCar car{c->kind, c->s().value, c->health, len(c->v),
                             len2(flat(hero.p - NJ_YARD)), fabsf(hero.p.y - NJ_YARD.y), hero.heat};
  const auto sale = bloodCall<grid_yard_sale>(&car, wanted.data(), wanted.size(), &random);
  if (sale.index < 0) return;
  beacons.add(onLand(NJ_YARD), 3, 0x4aa8ff);
  gDash.hint("Lorraine wants this one. Park it in the yellow bay", .3f);
  if (sale.refused) gDash.hint("\"Not with THEM behind you, hon!\"", .3f);
  if (sale.line < 0) return;
  const long p = sale.price;
  const int left = sale.remaining;
  wanted.erase(wanted.begin() + sale.index);
  int i = c->id;
  player.exit();
  places.dip([i] {
    if (hero.veh != i) cars.remove(i);
  });
  places.pay(p);
  gDash.say("ADOPTED", fmt("$%s. %d left on the list", commas(p).c_str(), left), 0x4aa8ff, 4);
  static const char *w[] = {"He'll go to a good home, hon. A dentist.", "Look at those headlights. Like a puppy.",
                            "Did it cry when you started it? They do that.", "I'll tell it you said goodbye."};
  r.s = random.s;
  say(C_LORRAINE, w[sale.line]);
  if (sale.bonus) {
    places.pay(sale.bonus, "The whole list. Lorraine is crying on a forklift");
    wanted.clear();
  }
}

void Missions::side(float dt) {
  static_assert(TAXI == 20 && VIGIL == 21 && STREET == 22 && CROSS == 23 && COURIER == 25);
  switch (cur) {
    case TAXI:
    case COURIER:
      dispatch(dt);
      break;
    case VIGIL:
      vigil(dt);
      break;
    case STREET:
      street(dt);
      break;
    case CROSS:
      cross(dt);
      break;
    case TRICKS:
      tricks(dt);
      break;
    default:
      break;
  }
}

// Nothing is running: people who have work stand about, phones ring, and whatever he sits in may be worth a living.
bool Missions::offers(float dt) {
  static_assert(DEF_N <= 32);
  gridlock_MissionListing jobs[DEF_N]{};
  vec3 ground[DEF_N]{};
  for (int m = 0; m < DEF_N; m++) {
    const Def &d = DEF[m];
    auto &j = jobs[m];
    j.need0 = d.need[0];
    j.need1 = d.need[1];
    j.need2 = d.need[2];
    j.phone = d.phone;
    // Keep tile scans and ground queries local to announced, unfinished jobs.
    if ((done >> m & 1) || (m && !(told >> m & 1))) continue;
    j.distance = len(flat(d.at - hero.p));
    j.distant = j.distance > 150;
    if (j.distant || !Driver::loaded(d.at)) continue;
    j.loaded = true;
    ground[m] = onLand(d.at);
    const vec3 spot = d.phone ? ground[m] : ground[m] + yawDir(d.yaw) * 1.5f;
    j.spot_sq = len2(flat(spot - hero.p));
    j.height = fabsf(spot.y - hero.p.y);
  }
  const gridlock_MissionVisit visit{
      done, told, cur, dt, callT, restT, bell, awake, len(hero.v), hero.heat, gDash.line.empty(), gStory,
      hero.mode == PM_FOOT, hero.mode == PM_BOARD && sk8.st == SK_GROUND, hero.riding(), hero.veh >= 0, gKeys.act};
  const auto plan = bloodCall<grid_mission_invitations>(&visit, jobs, DEF_N);
  told = plan.told;
  callT = plan.call_wait;
  bell = plan.bell;
  gKeys.act = plan.act;
  for (int m = 0; m < DEF_N; m++) {
    const uint32_t bit = 1u << m;
    const Def &d = DEF[m];
    if (plan.hide & bit) host[m].on = false;
    if (plan.caller == m) phone(m == 1 ? C_MINA : d.who, d.call);
    if (plan.blip & bit) gDash.blip(d.at, 0xffd040, BI_MISSION, true, d.name);
    if (!(plan.show & bit)) continue;
    if (d.phone) {
      beacons.add(ground[m], .9f, 0xffc030);
      if (plan.ring & bit) noiseAt(SX_PHONE, ground[m] + vec3{0, 1.4f, 0}, .7f);
    } else {
      if (!host[m].on) host[m].put(d.who, d.at, d.yaw);
      host[m].step(dt);
      vec3 w = hero.p - host[m].p;
      if (plan.face & bit) host[m].face = atan2f(w.z, w.x);
      beacons.add(host[m].p + yawDir(d.yaw) * 1.5f, .9f, 0xffc030);
    }
    if (plan.hint_phone & bit) gDash.hint("E: answer the phone", .2f);
    if (plan.hint_police & bit) gDash.hint("\"Lose the police first. I'm a respectable criminal.\"", .3f);
    if (plan.start == m) {
      begin(m, false);
      return false;
    }
  }
  return plan.automatic;
}
void Missions::idle(float dt) {
  const bool automatic = offers(dt);
  if (cur >= 0) return;
  if (automatic) {
    told |= 1;
    begin(0, false);
    return;
  }
  yard();
  // Collect nearby ground once and preserve the original marker order.
  static_assert(TAXI == 20 && VIGIL == 21 && STREET == 22 && CROSS == 23 && TRICKS == 24 && COURIER == 25);
  static_assert(VK_CAB == 0 && VK_POLICE == 7 && VK_SPORTBIKE == 17 && VK_CHOPPER == 18 && VK_BMX == 20);
  constexpr int BUY = 0, N = RACE_N + SPOT_N + 3;
  static_assert(N <= 32);
  struct Marker {
    vec3 p, ground;
    unsigned color;
    int icon, index;
    const char *name;
    bool nearby;
  } marker[N];
  gridlock_SideSite sites[N];
  int count = 0;
  auto add = [&](int job, int index, vec3 p, unsigned color, int icon, const char *name, int need = -1) {
    const float d = len2(flat(p - hero.p));
    const bool near = d <= 110 * 110;
    const vec3 ground = near ? onLand(p) : p;
    marker[count] = {p, ground, color, icon, index, name, near};
    sites[count++] = {job, need, d, fabsf(ground.y - hero.p.y), need >= 0 && quickCar(need)};
  };
  if (done & 2) {
    for (int i = 0; i < RACE_N; ++i)
      add(STREET, i, RACES[i].gate[0], 0xff6a3a, BI_JOB, RACES[i].name, RACES[i].kind);
    if (bought < STOCK_N) add(BUY, bought, MOTORS.p, 0xf5c22a, BI_CAR, MOTORS.name);
  }
  add(CROSS, 0, LAP_AT, 0xff8a4a, BI_JOB, "THE PIT");
  for (int i = 0; i < SPOT_N; ++i) add(TRICKS, i, SPOTS[i].p, 0xff8ad0, BI_SKATE, SPOTS[i].name);
  add(COURIER, 0, {616, 1, 360}, 0xffb04a, BI_JOB, "COURIER DEPOT");

  const Vehicle *c = mine();
  const gridlock_SideVisit visit{hero.cash, STOCK[0].price, bought, c ? c->kind : -1,
                                  restT, callT, giftT, dt, pitched, gDash.line.empty(), hero.veh < 0,
                                  c && quickCar(c->kind), c && c->s().cls != VC_CAR, c && c->wrecked, gKeys.act};
  const auto plan = bloodCall<grid_side_offers>(&visit, sites, count);
  for (int i = 0; i < count; ++i) {
    const Marker &m = marker[i];
    const int job = sites[i].job;
    if (job == BUY && plan.call_wait > 0) {
      pitched = true;
      callT = plan.call_wait;
      phone(C_MURRAY, "Kid! You have money! I can hear it! I sell cars now, one at a time. Tenth and 47th, look for the yellow sign.");
    }
    gDash.blip(m.p, m.color, m.icon, false, m.name);
    if (m.nearby) beacons.add(m.ground, 1, m.color, false);
    const uint32_t bit = 1u << i;
    if (!(plan.hint & bit)) continue;
    if (plan.blocked & bit) {
      std::string need;
      switch (job) {
        case STREET: need = std::string("bring a ") + VEH[sites[i].required].name; break;
        case BUY: need = "leave that outside. It lowers the tone"; break;
        case CROSS: need = "bring anything with two wheels"; break;
        case TRICKS: need = "bring a BMX"; break;
        case COURIER: need = "bring a bike, a BMX or any two wheels"; break;
      }
      gDash.hint(std::string(m.name) + ": " + need, .2f);
      continue;
    }
    std::string what;
    switch (job) {
      case STREET: what = std::string(m.name) + ", purse $" + commas(RACES[m.index].purse); break;
      case BUY: what = fmt("buy the %s, $%s", VEH[STOCK[m.index].kind].name, commas(STOCK[m.index].price).c_str()); break;
      case CROSS: what = best > 0 ? fmt("one lap (best %.2f)", best) : "one lap against the clock"; break;
      case TRICKS: what = fmt("%s, %s points", m.name, commas(SPOTS[m.index].score).c_str()); break;
      case COURIER: what = "take a courier run: the longer the trip, the bigger the fee. Bring anything on two wheels"; break;
    }
    gDash.hint("E: " + what, .2f);
    if (i != plan.selected) continue;
    gKeys.act = false;
    if (job != BUY) {
      sideBegin(job, m.index);
      return;
    }
    const auto &q = STOCK[m.index];
    if (places.spend(q.price)) {
      park(q.kind, q.col);
      bought++;
      gDash.say("SOLD", fmt("One %s. No refunds", VEH[q.kind].name), 0xf5c22a, 3);
      say(C_MURRAY, q.line);
      return;
    }
  }
  giftT = plan.gift;
  if (plan.remind) gDash.hint(plan.shift == TAXI ? "E: start a taxi shift" : "E: answer police calls", .2f);
  if (plan.start_shift) {
    gKeys.act = false;
    sideBegin(plan.shift);
    if (cur == VIGIL) level = 0;
  }
}

void Missions::step(float dt) {
  beacons.list.clear();
  if (awake >= 0) awake += dt;
  restT = std::max(0.f, restT - dt);
  callT = std::max(0.f, callT - dt);
  places.step(dt);
  sceneStep(dt);
  inter.step();  // street doors and the rooms: they work during jobs too
  // Plan after dialogue callbacks. They can finish a job or add a new call.
  static_assert(DEF_N == 12 && TAXI == 20 && VIGIL == 21 && STREET == 22);
  const gridlock_MissionFrame frame{
      gStylePay, gDash.line.size(), cur, done, dawn, (int)gEnv.hour,
      dt, gTime, rangT, call.empty() ? 0.f : call.front().t, roll, failT,
      !call.empty(), hero.dead, hero.busted, gKeys.retry, save.m == failed, hero.mode == PM_BOARD};

  static const vec3 at_{74.5f, 1, -3.4f};
  Vehicle *g = !giftGone && gift.i >= 0 && cars.v[gift.i].on && cars.v[gift.i].gen == gift.gen ? &cars.v[gift.i] : nullptr;
  const Vehicle *driven = giftGone ? nullptr : mine();
  const gridlock_MissionGarage parking{
      owns.size(), pick, garageCol, giftGone ? 0.f : len(flat(at_ - hero.p)), g ? len(g->p - at_) : 0.f,
      giftGone, gift.i >= 0, g != nullptr, g && g->driver >= 0, driven && driven->kind == garage, hero.mode == PM_FOOT, gKeys.act};
  const auto plan = bloodCall<grid_mission_flow>(&frame, &parking);

  if (!call.empty()) call.front().t = plan.delay;
  if (plan.speak) {
    if (plan.pager) snd.play(SX_PAGER, .5f);
    rangT = gTime;
    gDash.talk(CAST_NAME[call.front().who], call.front().text);
    call.erase(call.begin());
  }
  const auto &parked = plan.garage;
  giftGone = parked.gone;
  if (parked.release && g) g->mission = false;
  if (parked.forget) gift = Slot();
  if (parked.spawn && Driver::loaded(at_)) {
    const bool big = garage == VK_BUS || garage == VK_LIMO;
    for (auto &c : cars.v)
      if (c.on && c.driver < 0 && c.id != hero.veh && !c.mission && len(c.p - at_) < VEH[garage].half.x + 2.5f) cars.remove(c.id);
    int i = cars.spawn(garage, onLand(at_), big ? PI / 2 : -.35f, VM_PARKED, rgb(garageCol));
    if (i >= 0) {
      cars.v[i].mission = true;
      gift = {i, cars.v[i].gen};
    }
  }
  // Spawning can fail. Don't offer a swap or consume E without a slot.
  if (parked.offer_swap && gift.i >= 0) {
    gDash.hint(fmt("E: swap it for your %s", VEH[owns[parked.next_index].first].name), .2f);
    if (parked.swap) {
      gKeys.act = false;
      snd.play(SX_DOOR);
      fetch(parked.next_index);
    }
  }
  if (parked.mark && g)
    gDash.blip(g->p, parked.marker_color, BI_CAR, false, !owns.empty() ? "Your ride" : "Somebody's Vesper GT");

  roll = plan.credits;
  if (plan.rent) places.pay(plan.rent, "Rent. Four parking spaces, honest work");
  dawn = plan.dawn;
  if (plan.interrupted)
    fail(hero.dead ? "You got flattened. Clean the sidewalk later." : "You got arrested. The trial took four minutes.");
  if (plan.offer_retry) {
    failT = plan.retry_time;
    gDash.hint(plan.checkpoint ? "T: try again from the last stop" : "T: try again", .2f);
    if (plan.restart) begin(failed, true, true);
  }
  police.cap = plan.cap;
  police.grip = 1;
  traffic.ease = plan.traffic;
  fresh = enter;
  enter = false;
  pull = -1;
  if (plan.reward_style) {
    hero.cash += plan.style_cash;
    gDash.say("STYLE", fmt("+$%s", commas(plan.style_cash).c_str()), 0x7ae0ff, 2.2f);
    snd.play(SX_CASH, .4f);
  }
  if (plan.consume_style) gStylePay = 0;
  if (plan.clear_job) gDash.clearJob();
  if (plan.story)
    script(dt);
  else if (plan.side)
    side(dt);
  else
    idle(dt);
  if (police.cap <= 0 && hero.heat > 0) police.clear();
  if (face && gDash.goalOn && !talking()) {
    face = false;
    look(gDash.goal);
  }
  if (!enter) t += dt;
  total += dt;
  for (auto &a : act) a.step(dt);
  // The street gets only an unused action edge after shops, doors and jobs.
  life.social(gKeys.act, awake < 0 || cur >= 0 || talking() || !gDash.line.empty() || places.busy() || own ||
                          gWheel.open || player.stage != Player::S_WALK || player.act != Player::A_MOVE);
  gKeys = Keys();
}
