// ============================================================================
//  14. THE PLAYER
//     On foot, in the water, climbing, fighting, getting into and out of
//     things, being knocked over. Owns every mode except skating itself, and
//     every change from one mode to another.
// ============================================================================

static void shoulderCase(const mat4 &grip);

static Look crewOf(const Vehicle &c) {
  if (c.s().cls == VC_CAR) return CarArt::crewLook(c.gen, c.driver);
  VehS o;
  o.gen = c.gen;
  o.kind = (int16_t)c.kind;
  o.driver = (int8_t)c.driver;
  o.col = c.col;
  return driverLook(o);
}  // the person seen at the controls, for when he is pulled out
// A hand closed round the rim of a steering wheel (defined in viewmodel.h, next to the solver). p: a point on the rim's centre line, out: away from the hub,
// up: along the rim towards its top, back: towards the driver, R: the wheel's radius.
static void holdRim(int side, vec3 p, vec3 out, vec3 up, vec3 back, float R, vec3 &wrist, Bodies::Rot &r, float bend[4][3], vec3 thumb[5]);
static void holdBar(int side, vec3 p, vec3 out, vec3 left, vec3 back, vec3 &wrist, Bodies::Rot &r, float bend[4][3], vec3 thumb[5], float R = .0175f);
struct Player {
  // ---- state ----
  gridlock_BalanceCue balance{};
  gridlock_LongHold longHold{};
  gridlock_BlastBrace brace{};
  float blastCue = 0;
  enum Act { A_MOVE, A_AIR, A_LAND, A_ROLL, A_CLIMB, A_VAULT, A_FENCE, A_HIT };
  enum Stage { S_WALK, S_SMASH, S_OPEN, S_PULL, S_IN, S_OUT };
  struct Ledge {
    vec3 edge, n, land;
    float h = 0;
    int car = -1;
    bool over = false, ladder = false, down = false;
  };
  Crossing cx;  // the recorded way over or up, when recorded is set
  bool recorded = false;
  Look look = skaterLook();
  gridlock_FallPrint landing{};
  float fabricDust = 0;
  Skel sk, loc, from;
  float mixT = 1, mixD = 0;
  Rng r{5150};  // sk: this tick's body; loc: the same in the frame of the player; from: what we are blending away from
  Act act = A_MOVE;
  const Clip *clip = nullptr;
  float plantT = 0, nextSpray = 0;
  StrideBend runBend;
  Footing footing;
  gridlock_RecoveryFeet recovery{};
  float low = 0;
  float clock = 0, actT = 0, actD = 0, sinceMode = 0, deckBuf = 0, shake = 0, phase = 0, vy = 0, visY = 0, lean = 0, acc = 0, idleT = 0, footL = 0, footR = 0,
        airT = 0, airTop = 0, windedT = 0, aimW = 0, kick = 0, fireT = 0, holdT = 0, flashT = 0, fadeT = 0, dip = 0, heldT = 0, poleT = 0, poleS = 0;
  vec3 hv, heldP;
  bool ground = true, queued = false, struck = false, sneaking = false, landLeft = false;
  int combo = 0, idleClip = -1, plat = -1;
  uint32_t platGen = 0;
  vec3 platP, slope{0, 1, 0};
  Ledge lg;
  vec3 climb0;
  Ragdoll rag;
  int ignoreCar = -1;
  float ignoreT = 0;
  Stage stage = S_WALK;
  int target = -1;
  float stT = 0, side = 1, wire = 0, sitD = .48f;
  vec3 st0;
  bool jacked = false;
  VehMode oldMode = VM_PARKED;
  struct Alarm {
    int id = -1;
    uint32_t gen = 0;
    float t = 0;
  } alarm;
  int nearVeh = -1;  // nearVeh: something he could get into from here, for the HUD. sitD: how long climbing in takes
  int lockNpc = -1, lockCar = -1;
  vec3 aimDir{1, 0, 0}, aimAt, camEye;
  bool aiming = false, lookBack = false, tankAim = false;
  GpuMesh gun[WP_N], emptyTube, smgFrame, smgBolt;
  struct Rocket {
    bool on = false;
    vec3 p, v;
    float t = 0;
    bool shell = false;  // from a tank
  } rockets[8];
  struct Nade {
    bool on = false, wet = false;
    vec3 p, v;
    float t = 0, spin = 0;
    int bounced = 0, car = -1;  // car: the one it was thrown from
  } nades[6];
  static constexpr float THROW = .66f, LET_GO = .30f, FUSE = 2.4f;  // the movement, when the hand opens, and how long it burns from there
  float throwT = 9;
  bool tossed = true;  // false: the grenade is still in his hand
  bool throwing() const { return throwT < THROW; }
  gridlock_BalancePlayer balanceFrame() const {
    static_assert(PM_FOOT==0 && A_MOVE==0 && WP_FISTS==0);
    return {gTime,hero.yaw,look.scale,hero.mode,act,look.fem,hero.dead,ground};
  }
  // The hand on its way: 0..1 up behind the head, then forward and down.
  static float windUp(float t) { return smooth(0, .19f, t) * (1 - smooth(.21f, LET_GO + .02f, t)); }
  static float swingOut(float t) { return smooth(.21f, LET_GO + .02f, t) * (1 - smooth(.42f, THROW, t)); }
  float turn = 0,
        mouseT = 0;  // aimAt: the point being aimed at; camEye: written by the camera; turn: aiming with the keys alone, left and right turn the camera

  static float axis(const Input &in, Key a, Key b) {
    const float s = a == K_RIGHT ? in.ax : a == K_UP ? in.ay : 0;
    return s != 0 ? s : (in.down[a] ? 1.f : 0) - (in.down[b] ? 1.f : 0);
  }
  vec3 base() const { return hero.p + vec3{0, visY, 0}; }
  Skel world(const Skel &l) const { return moved(l, {0, 0, 0}, 0, base() + slide, hero.yaw); }
  void blend(float d) {
    from = loc;
    mixT = 0;
    mixD = d;
  }
  vec3 slide;  // where the body is still seen, relative to where he is
  void shift(vec3 p) {
    slide += hero.p - p;
    hero.p = p;
  }  // elsewhere at once, but the body is seen to slide there
  void go(Act a, float d = 0, float b = .12f) {
    act = a;
    actT = 0;
    actD = d;
    blend(b);
  }
  void mode(PMode m) {
    recovery = {};
    hero.mode = m;
    sinceMode = 0;
    deckBuf = 0;
  }

  // ---- changing over from one way of getting about to another ----
  void place(vec3 p, float yaw) {
    balance={};
    longHold={};
    hero.p = p;
    hero.p.y = floorAt(p, p.y + .5f);
    hero.v = hv = {0, 0, 0};
    hero.yaw = yaw;
    vy = visY = 0;
    ground = true;
    plat = -1;
    phase = 0;
    footL = footR = 0;
    lean = acc = 0;
    runBend.reset();
  }
  void toFoot(vec3 p, float yaw) {
    mode(PM_FOOT);
    slide = {0, 0, 0};
    hero.veh = -1;
    place(p, yaw);
    act = A_MOVE;
    actT = 0;
    clip = nullptr;
    aiming = false;
    aimW = 0;
    mixD = 0;
    loc = solveBody(moveBody({0, 0, 0}, 0, Move(), look, clock));
    sk = world(loc);
  }
  void leaveBoard() {
    vec3 v = flat(sk8.vel);
    float y = sk8.yaw;
    Skel k = sk8.sk;
    hero.v = v;
    toFoot(sk8.pos, y);
    hv = v;
    loc = moved(k, hero.p, y, {0, 0, 0}, 0);
    blend(.28f);
    snd.play(SX_CATCH, .6f);
  }
  // Straight into the seat; the harness and missions use it.
  void enter(int i) {
    Vehicle &c = cars.v[i];
    if (c.driver > 0) gEvents.push(EV_JACK, c.p, 0, i, 0);
    target = i;
    takeWheel();
    wire = 0;
  }
  void takeWheel() {
    Vehicle &c = cars.v[target];
    c.stolen = true;
    carLeft = driverSide(c.kind) < 0;
    carView = c.fwd();
    c.driver = DR_PLAYER;
    c.mode = VM_SIM;
    c.lane = -1;
    c.locked = false;
    c.in = VehCtl();
    hero.veh = target;
    mode(c.s().cls == VC_CAR ? PM_CAR : PM_BIKE);
    wire = c.engine || c.s().cls == VC_BICYCLE ? 0 : .5f;
    c.engine = c.s().cls != VC_BICYCLE;
    if (wire > 0) snd.play(SX_START, .7f);
    act = A_MOVE;
    aiming = false;
    aimW = 0;
    gEvents.push(EV_ENTER, c.p, jacked, target, 0);
    jacked = false;
    target = -1;
  }
  void exit() {
    if (hero.veh >= 0) beginExit();
  }
  // Knocked off his feet, or off whatever he was riding. v: speed of the body in the world.
  void thrown(vec3 v, vec3 spin = {0, 0, 0}, int skip = -1) {
    if (hero.mode == PM_RAGDOLL && rag.upT < 0) {
      rag.hit(rag.p[J_CHEST], v - rag.vel());
      return;
    }
    if (hero.veh >= 0) {
      Vehicle &c = cars.v[hero.veh];
      c.driver = DR_NONE;
      c.in = VehCtl();
      skip = hero.veh;
      hero.veh = -1;
    }
    if (hero.mode == PM_ENTER) stopEnter();
    if (hero.mode == PM_BOARD) {
      sk = sk8.sk;
      sk8.cb = Combo();
    }
    rag.start(sk, v, spin, skip);
    mode(PM_RAGDOLL);
    aiming = false;
    aimW = 0;
    plat = -1;
    snd.play(SX_THUD, .6f);
    if (len(v) > 5) snd.play(SX_SHOUT, .5f);
  }

  // ---- the world around a standing man ----
  static float floorAt(vec3 p, float yMax) { return std::max(W.ground(p.x, p.z, yMax).y, carsGround(p, yMax, nullptr)); }
  // Room for a man here? Checks walls, vehicles and that the floor is where we think it is.
  static bool roomAt(vec3 p, int skip = -1) {
    vec3 q = p, n;
    if (W.collide(q, .27f, .42f, 1.6f, n) && len(q - p) > .04f) return false;
    for (auto &c : cars.v)
      if (c.id != skip && carNear(c, p, .5f))
        for (float h : {.55f, 1.1f})
          if (carBall(c, p + vec3{0, h, 0}, .24f, n) > 0) return false;
    return waterY(p.x, p.z) < p.y + .3f && terrainY(p.x, p.z) < p.y + .6f;
  }
  // Somewhere to stand near p, trying wider and wider rings.
  static vec3 freeNear(vec3 p, float yMax) {
    for (float R = 0; R < 9; R += .7f)
      for (int k = 0; k < (R > 0 ? 12 : 1); k++) {
        float a = TAU * k / 12;
        vec3 q = p + vec3{cosf(a) * R, 0, sinf(a) * R};
        q.y = floorAt(q, yMax);
        if (roomAt(q) && q.y > p.y - 2.5f) return q;
      }
    p.y = floorAt(p, yMax);
    return p;
  }
  float cast(vec3 o, vec3 d, float best, int *sol, int *car) const {
    *sol = *car = -1;
    best = W.ray(o, d, best, true, sol);
    int c = -1;
    float t = carsRay(o, d, best, &c);
    if (c >= 0) {
      *car = c;
      *sol = -1;
    }
    return t;
  }
  // Looks for the top edge of whatever stands in the way: reach metres ahead, no higher than hi above the feet. Fences have holes for the toes and may be
  // higher.
  static bool fence(int sol) {
    return sol >= 0 && W.sol[sol].thin && std::min(W.sol[sol].hx, W.sol[sol].hz) < .1f && std::max(W.sol[sol].hx, W.sol[sol].hz) > 1;
  }
  bool findLedge(vec3 d, float reach, float hi, Ledge &o) const {
    float t = 1e9f, top = -1e9f;
    int sol = -1, car = -1;
    const float hf = std::max(hi, 3.9f);
    for (float h = .30f; h <= hf + .15f; h += .15f) {
      int s, c;
      float q = cast(hero.p + vec3{0, h, 0}, d, reach, &s, &c);
      if (s < 0 && c < 0) {
        if (t < 1e8f) break;
        continue;
      }
      if (t < 1e8f && q > t + .42f) break;
      if (h > (fence(s) ? hf : hi) + .001f) return false;
      t = q;
      sol = s;
      car = c;
    }
    if (t > 1e8f) return false;
    vec3 e = hero.p + d * (t + .03f);
    if (car >= 0)
      top = carsGround(e, hero.p.y + hi + .05f, nullptr);
    else {
      const Solid &s = W.sol[sol];
      float u, v;
      s.local(e.x, e.z, u, v, .1f);
      top = s.top(clampf(u, -s.hx, s.hx));
    }
    o.h = top - hero.p.y;
    if (o.h < .42f || o.h > (fence(sol) ? hf : hi) + .05f) return false;
    o.car = car;
    o.edge = {e.x, top, e.z};
    o.n = -d;
    vec3 rt{-d.z, 0, d.x};
    float y = std::min(o.h - .06f, 1.f);
    int s0, c0;
    float a = cast(hero.p + vec3{0, y, 0} + rt * .12f, d, reach + .6f, &s0, &c0), b = cast(hero.p + vec3{0, y, 0} - rt * .12f, d, reach + .6f, &s0, &c0);
    if (fabsf(a - b) < .24f) o.n = norm(-d * 1.f - rt * ((a - b) / .24f) * -1.f);  // square on to the wall
    vec3 q = o.edge - o.n * .18f, z;
    q.y = top;
    vec3 q0 = q;
    if (W.collide(q, .2f, .12f, .9f, z) && len(q - q0) > .03f) return false;
    float thick = 1.6f, gy = top;
    for (float s = .08f; s < 1.6f; s += .08f) {
      vec3 p = o.edge - o.n * s;
      float g = floorAt(p, top + .15f);
      if (g < top - .35f) {
        thick = s;
        gy = g;
        break;
      }
    }
    o.over = thick < 1.1f && (thick < .55f || o.h < 1.35f);
    if (o.over) {
      o.land = o.edge - o.n * (thick + .40f);
      gy = floorAt(o.land, top + .1f);
      if (gy < hero.p.y - 5 && waterY(o.land.x, o.land.z) < gy) return false;
      o.land.y = gy;
      if (!roomAt({o.land.x, std::max(gy, top - .9f), o.land.z}) || (car >= 0 && !roomAt(o.land))) {
        if (thick < .5f) return false;
        o.over = false;
      }
    }
    if (!o.over) {
      o.land = o.edge - o.n * .42f;
      o.land.y = floorAt(o.land, top + .15f);
      if (!roomAt(o.land, car) || o.land.y < top - .3f) return false;
    }
    return true;
  }
  void startClimb(const Ledge &l) {
    lg = l;
    climb0 = hero.p;
    static_assert(A_CLIMB == 4 && A_VAULT == 5 && A_FENCE == 6);
    const gridlock_DynamicsVec normal{l.n.x,l.n.y,l.n.z}, velocity{hero.v.x,hero.v.y,hero.v.z};
    const auto plan = bloodCall<grid_climb_start>(&normal, &velocity, l.h, l.over, l.ladder, hero.mode == PM_FOOT);
    hero.yaw = plan.yaw;
    if (l.car >= 0) {
      const Vehicle &c = cars.v[l.car];
      lg.edge = c.local(l.edge);
      lg.land = c.local(l.land);
      climb0 = c.local(climb0);
    }
    vy = 0;
    ground = false;
    plat = -1;
    recorded = plan.recorded;
    float duration = plan.duration;
    if (recorded) {
      const vec3 F = l.n * -1.f;
      cx.over = l.over, cx.left = !cx.left, cx.h = l.h;
      if (!l.over) {  // two steps on, when there is room for them
        vec3 q = l.edge + F * .98f;
        q.y = floorAt(q, l.edge.y + .15f);
        if (fabsf(q.y - l.land.y) < .05f && roomAt(q, l.car)) lg.land = l.car >= 0 ? cars.v[l.car].local(q) : q;
      }
      const vec3 end = l.car >= 0 ? cars.v[l.car].at(lg.land) : lg.land;
      cx.from = cx.frameAt(dot(hero.p - l.edge, F)), cx.to = std::max(cx.from + 10, l.over ? cx.frameAt(dot(end - l.edge, F)) : 34.f);
      cx.to = std::min(cx.to, cx.n() - 1.f);
      duration = (cx.to - cx.from) / plan.frame_rate;
    }
    go(static_cast<Act>(plan.action), duration, plan.blend);
    hv = {plan.velocity.x, plan.velocity.y, plan.velocity.z};
    snd.play(SX_CURB, .3f);
  }
  gridlock_ClimbLadder ladderPlan() const {
    if (hero.mode != PM_FOOT || act != A_MOVE || !ground) return {};
    const gridlock_DynamicsVec at{hero.p.x, hero.p.y, hero.p.z};
    return bloodCall<grid_climb_ladder>(&at, Deli::ladderX, Deli::ladderZ, CURB, Deli::deck, Deli::roof, Deli::front);
  }
  int ladderEnd() const { return ladderPlan().direction; }
  void useLadder(const gridlock_ClimbLadder &ladder) {
    Ledge l;
    l.ladder = true;
    l.down = ladder.direction < 0;
    l.n = {0, 0, 1};
    l.edge = {ladder.edge.x, ladder.edge.y, ladder.edge.z};
    l.land = {ladder.roof.x, ladder.roof.y, ladder.roof.z};
    l.h = ladder.height;
    startClimb(l);
    if (l.down) {
      lg.land = hero.p;
      climb0 = {ladder.foot.x, ladder.foot.y, ladder.foot.z};
    }
    actD = ladder.duration;
    aiming = sprinting = false;
    aimW = holdT = 0;
    hv = hero.v = {};
  }
  // Body pose and movement sample the same path, at their respective clocks.
  gridlock_ClimbPath climbPath(float dt, bool pose) const {
    const auto world = [&](vec3 p) -> gridlock_DynamicsVec {
      if (lg.car >= 0) p = cars.v[lg.car].at(p);
      return {p.x, p.y, p.z};
    };
    const gridlock_ClimbFrame frame{
        world(climb0), world(lg.edge), world(lg.land), {lg.n.x, lg.n.y, lg.n.z},
        lg.h, Deli::front, hero.yaw, actT, actD, cx.from, cx.to, cx.high(),
        act, lg.ladder, lg.down, recorded, cx.over, cx.left};
    const auto take = cx.take();
    return bloodCall<grid_climb_path>(&frame, &take.rows[0][0], take.size(), dt, pose);
  }
  void climbing(float dt) {
    if (lg.car >= 0) {
      const Vehicle &c = cars.v[lg.car];
      if (!c.on || c.up().y < .6f) {
        fall();
        return;
      }
    }
    const auto path = climbPath(dt, false);
    const vec3 p{path.position.x, path.position.y, path.position.z};
    hero.v = (p - hero.p) / dt;
    hero.p = p;
    actT = path.next_time;
    if (path.finished) {
      ground = false;
      vy = 0;
      airTop = hero.p.y;
      float g = floorAt(hero.p, hero.p.y + .3f);
      if (g > hero.p.y - .12f) {
        hero.p.y = g;
        ground = true;
        go(A_MOVE, 0, .14f);
        hv *= path.ground_scale;
      } else {
        go(A_AIR, 0, .16f);
        airT = 0;
        hv *= path.air_scale;
      }
    }
  }

  // ---- moving about on foot ----
  void fall() {
    ground = false;
    airT = 0;
    airTop = hero.p.y;
    plat = -1;
    go(A_AIR, 0, .18f);
  }
  void applyLanding(const gridlock_FootLanding &a) {
    ground = true;
    vy = 0;
    shake = std::max(shake, a.shake);
    if (a.sound > 0) snd.play(SX_LAND, a.sound, 0, .8f);
    if (a.damage > 0) hero.hurt(a.damage);
    if (a.tumble) {
      snd.play(SX_BAIL, .8f);
      thrown(hv * .6f + vec3{0, -1.5f, 0});
      return;
    }
    const Act action = static_cast<Act>(a.action);
    if (action == A_LAND) landLeft = !landLeft;
    if (action == A_MOVE) dip = std::max(dip, a.dip);
    go(action, action == A_ROLL ? CL_ROLL.len() : a.duration, a.blend);
  }
  void landed(float imp) {
    applyLanding(bloodCall<grid_foot_landing>(imp, len(hv)));
  }
  static gridlock_HealthPoint walkPoint(vec3 v) { return {v.x, v.y, v.z}; }
  static vec3 walkVec(gridlock_HealthPoint v) { return {v.x, v.y, v.z}; }
  // Vehicles push him about, and knock him down when they come fast enough. Returns true when he went flying.
  bool meetCars() {
    gridlock_HealthPoint faces[VEH_MAX * 3];
    int count = 0, driver = -1;
    gridlock_WalkImpact strike{};
    vec3 impact;
    for (auto &c : cars.v) {
      if (!carNear(c, hero.p, .6f) || (c.id == ignoreCar && ignoreT > 0) || c.id == plat || c.id == target) continue;
      for (float h : {.32f, .85f, 1.4f}) {
        vec3 at = hero.p + vec3{0, h, 0}, n;
        float d = carBall(c, at, .28f, n);
        if (d <= 0) continue;
        vec3 l = c.local(at);
        if (c.up().y > .8f && c.at({l.x, bodyTop(c.kind, clampf(l.x, -c.s().half.x, c.s().half.x)), l.z}).y < hero.p.y + .42f) continue;
        vec3 f = flat(n);
        if (len(f) < .2f) f = flat(hero.p - c.p);
        f = norm(f);
        vec3 cv = carVel(c, at);
        float close = dot(cv - hero.v, f), own = dot(cv, f);
        // A heavy impact must stop the geometric probes immediately.
        // Later samples would otherwise displace the player before the throw.
        if (close > 3.4f && own > 2.4f) {
          strike = {walkPoint(f), walkPoint(cv), close, own, c.s().cls != VC_CAR, true};
          driver = c.driver;
          impact = at;
          break;
        }
        vec3 q = hero.p + f * std::min(d, .07f), z;
        W.collide(q, .29f, .43f, 1.62f, z);
        hero.p = q;
        faces[count++] = walkPoint(f);
      }
      if (strike.hit) break;
    }
    if (!count && !strike.hit) return false;
    const auto velocity = walkPoint(hv);
    const auto result = bloodCall<grid_walk_traffic>(&velocity, shake, faces, count, &strike);
    hv = walkVec(result.velocity);
    if (!strike.hit) return false;
    hero.hurt(result.damage);
    gEvents.push(EV_PED_HIT, impact, strike.closing, -2, driver);
    shake = result.shake;
    thrown(walkVec(result.launch), walkVec(result.spin));
    snd.play(SX_CRASH, .4f, 0, 1.2f);
    return true;
  }
  void walkOn(float dt) {  // one step of the body through the world: walls, floors, kerbs, drops
    kickCones(hero.p, hv, DR_PLAYER);
    vec3 p0 = hero.p, p = p0 + hv * dt, n;
    if (plat >= 0) {
      Vehicle &c = cars.v[plat];
      if (!c.on || c.gen != platGen || c.up().y < .75f)
        plat = -1;
      else {
        vec3 q = c.at(platP), d = q - hero.p;
        p += flat(d);
        p0.y = hero.p.y = q.y;
      }
    }
    const float step = ground ? .43f : .22f;
    const vec3 want = hv;
    gridlock_HealthPoint normals[2], ledge[9]{};
    int walls = 0;
    for (int i = 0; i < 2; ++i)
      if (W.collide(p, .29f, step, 1.62f, n)) normals[walls++] = walkPoint(n);
    vec3 squeezed = p;
    const bool pinched = !ground && W.collide(squeezed, .2f, step, 1.62f, n);
    gridlock_WalkWalls path{walkPoint(p0), walkPoint(p), walkPoint(want), walkPoint(heldP),
                            walkPoint(squeezed), {}, heldT, poleT, poleS, dt, ground, pinched};
    bloodCall<grid_walk_walls>(&path, normals, walls, ledge, 9);
    hv = walkVec(path.velocity);
    heldP = walkVec(path.held);
    heldT = path.held_time;
    poleT = path.pole_time;
    poleS = path.pole_side;
    if (path.check_poles)
      for (int i : W.list(p, .6f)) {  // held up by a pole: round it on the side with room
        const Solid &o = W.sol[i];
        if (std::max(o.hx, o.hz) > .3f || o.top(0) < p.y + step) continue;
        vec3 c{o.cx, p.y, o.cz}, w = walkVec(path.direction), t{-w.z, 0, w.x}, z;
        if (poleT > 0 && dot(c - p, w) < 0) continue;
        if (poleS)
          t = t * poleS;
        else {
          if (dot(p - c, t) < 0) t = -t;
          if (!roomAt(c + t * (.34f + std::max(o.hx, o.hz)))) t = -t;
          if (poleT > 0) poleS = t.x * -w.z + t.z * w.x;
        }
        vec3 a = norm(p - c), b{-a.z, 0, a.x};
        if (dot(b, t) < 0) b = -b;
        p = p0 + b * (1.9f * dt);
        W.collide(p, .29f, step, 1.62f, z);
        hv = want;
        break;
      }
    if (path.seek_ledge) {
      for (int k = 0; k < 9; ++k) {
        vec3 q = walkVec(ledge[k]);
        q.y = floorAt(q, hero.p.y + .45f);
        if (k < 8 && (q.y < hero.p.y - .05f || !roomAt(q))) continue;
        p.x = q.x;
        p.z = q.z;
        hv = {};
        if (k < 8) {
          hero.p.y = q.y;
          vy = 0;
        }
        break;
      }
    }
    const bool blocked = terrainY(p.x, p.z) > hero.p.y + .7f && terrainFlat(p.x, p.z);
    gridlock_HealthPoint people[NPC_ALL];
    int active = 0;
    for (const auto &q : life.npc)
      if (q.on) people[active++] = walkPoint(q.p);
    gridlock_WalkSpace space{walkPoint(p0), walkPoint(p), walkPoint(hv), MAP_X0, MAP_X1, MAP_Z0, MAP_Z1, blocked};
    bloodCall<grid_walk_space>(&space, people, active);
    p = walkVec(space.position);
    hv = walkVec(space.velocity);
    int who = -1;
    float cg = carsGround(p, hero.p.y + step + .02f, &who);
    Ground g = W.ground(p.x, p.z, hero.p.y + step + .02f);
    gridlock_FootSurface surface{};
    surface.velocity = walkPoint(hv);
    surface.slope = walkPoint(g.n);
    if (who >= 0) surface.deck_velocity = walkPoint(cars.v[who].v);
    if (plat >= 0) surface.previous_velocity = walkPoint(cars.v[plat].v);
    surface.dt = dt;
    surface.y = hero.p.y;
    surface.vertical = vy;
    surface.peak = airTop;
    surface.offset = visY;
    surface.floor_y = g.y;
    surface.deck_y = cg;
    surface.platform = who;
    surface.previous = plat;
    surface.grounded = ground;
    surface.ceiling = !ground && vy > 0 && W.ray(hero.p + vec3{0, 1.4f, 0}, {0, 1, 0}, .25f) < .25f;
    const auto contact = bloodCall<grid_foot_surface>(&surface);
    slope = {surface.slope.x, surface.slope.y, surface.slope.z};
    hv = {surface.velocity.x, surface.velocity.y, surface.velocity.z};
    vy = surface.vertical;
    visY = surface.offset;
    airTop = surface.peak;
    p.y = surface.y;
    hero.v = (p - p0) / dt;
    hero.p = p;
    if (contact.fall) {
      fall();
      return;
    }
    if (surface.platform >= 0) {
      const auto &deck = cars.v[surface.platform];
      platP = deck.local(p);
      if (contact.attach) {
        plat = surface.platform;
        platGen = deck.gen;
      }
    } else if (contact.release)
      plat = -1;
    if (contact.touchdown) applyLanding(contact.landing);
  }
  // Speed and heading from what is asked for. want: direction on the ground, length 0..1; top: speed to reach.
  gridlock_FootStep moveFoot(vec3 want, float dt, gridlock_FootControl c) {
    static_assert(A_MOVE == 0 && A_AIR == 1 && A_LAND == 2 && A_ROLL == 3 && A_HIT == 7);
    const auto point = [](vec3 v) -> gridlock_HealthPoint { return {v.x, v.y, v.z}; };
    c.wish = point(want);
    c.look = point(hero.look);
    c.action = act;
    c.dt = dt;
    c.slope = slope.y;
    c.grounded = ground;
    c.camera_active = fps.active();
    gridlock_FootMotion s{};
    s.velocity = point(hv);
    s.aim = point(aimDir);
    s.yaw = hero.yaw;
    s.plant = plantT;
    s.dip = dip;
    s.elapsed = actT;
    s.stamina = hero.stamina;
    s.winded = windedT;
    s.mouse = mouseT;
    s.turn = turn;
    c.recovering = recovery.active;
    c.vertical = vy;
    c.airborne = airT;
    const auto step = bloodCall<grid_foot_motion>(&s, &c);
    hero.yaw = s.yaw;
    aimDir = {s.aim.x, s.aim.y, s.aim.z};
    plantT = s.plant;
    dip = s.dip;
    if (step.planted) {
      snd.step(W.ground(hero.p.x, hero.p.z, hero.p.y + .1f).surf, step.old_speed, phase, waterY(hero.p.x, hero.p.z) > hero.p.y, sneaking, true);
      fx.dust(hero.p + norm(hv) * .3f, hv * .3f, .10f);
    }
    hv = {s.velocity.x, s.velocity.y, s.velocity.z};
    if (step.steered) {
      runBend.update(dt, step.yaw_rate, step.speed, ground && !step.strafe && act == A_MOVE);
      lean = step.strafe ? damp(lean, 0.f, 12.f, dt) : damp(lean, clampf(runBend.roll(), -.30f, .30f), 14.f, dt);
      acc = damp(acc, clampf((step.speed - step.old_speed) / dt / 22, -1, 1) * (step.strafe ? 0 : 1), 9, dt);
    }
    if (c.steer_only) return step;
    hero.stamina = s.stamina;
    windedT = s.winded;
    mouseT = s.mouse;
    turn = s.turn;
    sneaking = s.sneak;
    sprinting = s.sprint;
    actT = s.elapsed;
    if (step.blend > 0) go(A_MOVE, 0, step.blend);
    return step;
  }
  void steerBody(vec3 want, float top, float dt, bool strafe) {
    gridlock_FootControl c{};
    c.steer_only = true;
    c.strafe = strafe;
    c.top = top;
    moveFoot(want, dt, c);
  }
  vec3 wish(const Input &in) const {
    vec3 c = norm(flat(hero.look)), w = c * axis(in, K_UP, K_DOWN) + vec3{-c.z, 0, c.x} * axis(in, K_RIGHT, K_LEFT);
    float l = len(w);
    return l > 1 ? w / l : w;
  }
  void onFoot(const Input &in, float dt) {
    const bool first = fps.active();
    if (in.hit[K_5]) fps.refill();
    if (in.hit[K_RESET] && gunOut()) {
      if (act != A_HIT) fps.reload();
    } else if (in.hit[K_RESET] && ground && act == A_MOVE && len(hv) < .6f && sinceMode > 1) {
      vec3 p = hero.p;
      float y = hero.yaw;
      if (Skater::sidewalk(p, y)) {
        toFoot(p, y);
        return;
      }
    }  // R: out of a corner he cannot climb out of
    if (in.hit[K_OLLIE]) {
      const auto ladder = ladderPlan();
      if (ladder.direction) {
        useLadder(ladder);
        return;
      }
    }
    nearVeh = canEnter();
    nearCraft = gInside < 0 ? crafts.near_(hero.p) : -1;
    const auto offset = [](vec3 p) -> gridlock_HealthPoint {
      const vec3 d = p - hero.p;
      return {d.x, d.y, d.z};
    };
    const bool both = nearVeh >= 0 && nearCraft >= 0;
    const gridlock_FootChoices choices{
        {hero.look.x, hero.look.y, hero.look.z},
        both ? offset(cars.v[nearVeh].p) : gridlock_HealthPoint{},
        both ? offset(crafts.c[nearCraft].p) : gridlock_HealthPoint{},
        hero.yaw, axis(in, K_UP, K_DOWN), axis(in, K_RIGHT, K_LEFT), sinceMode,
        nearVeh, nearCraft, act, in.hit[K_ENTER]};
    const auto intent = bloodCall<grid_foot_intent>(&choices);
    nearVeh = intent.car;
    nearCraft = intent.craft;
    if (intent.enter_craft) {
      aboardCraft(nearCraft);
      return;
    }
    if (intent.enter_car) {
      beginEnter(nearVeh);
      return;
    }
    if (intent.climb) {
      climbing(dt);
      return;
    }
    const vec3 w{intent.wish.x, intent.wish.y, intent.wish.z};
    arms(in, dt);
    if (hero.mode != PM_FOOT) return;
    gridlock_FootControl control{};
    control.first = first;
    control.duration = actD;
    control.lunge = lungeV;
    control.hold = holdT;
    control.side = choices.side;
    control.aiming = aiming;
    control.gun = gunOut();
    control.locked = lockNpc >= 0 || lockCar >= 0;
    control.mouse_moved = in.mx != 0 || in.my != 0;
    control.turn_key = in.down[K_Q];
    control.sneak_key = in.down[K_X];
    control.sprint_key = in.down[K_MANUAL];
    control.jump_hit = in.hit[K_OLLIE];
    control.jump_down = in.down[K_OLLIE];
    const auto step = moveFoot(w, dt, control);
    const vec3 direction{step.direction.x, step.direction.y, step.direction.z};
    if (step.jump) {
      Ledge l;
      if (findLedge(direction, step.reach, 2.35f, l)) {
        startClimb(l);
        return;
      }
      ground = false;
      airTop = hero.p.y;
      if (plat >= 0) hv += flat(cars.v[plat].v);
      plat = -1;
      go(A_AIR, 0, .10f);
      snd.play(SX_PUSH, .3f, 0, 1.3f);
    }
    vy = step.vertical;
    airT = step.airborne;
    if (step.grab) {
      Ledge l;
      if (findLedge(direction, .62f, 1.95f, l) && l.h > .55f) {
        startClimb(l);
        return;
      }
    }
    const auto flow = nearbyHydrant(hero.p);
    if (flow.pressure > 0) {
      const auto feet = propPoint(hero.p), velocity = propPoint(hv);
      const auto hit = bloodCall<grid_hydrant_foot>(&flow, &feet, &velocity, gTime - nextSpray, ground, plat);
      if (hit.volume > 0) {
        hv = propVec(hit.velocity);
        nextSpray = gTime + hit.delay;
        plantT = std::max(plantT, hit.plant);
        dip = std::max(dip, hit.dip);
        shake = std::max(shake, hit.shake);
        snd.play(SX_SPLASH, hit.volume);
        rumble(hit.volume, .3f, .10f);
      }
    }
    float gait = len(hv);
    crafts.aside(hero.p, .28f);
    walkOn(dt);
    if (hero.mode != PM_FOOT || meetCars()) return;
    const gridlock_FootCycle cycle{
        {hv.x, hv.y, hv.z}, hero.yaw, runBend.shorter, gait, phase, dt, DT, hero.p.y,
        idleT, actT, idleClip >= 0 ? idler().len() : 0.f, holdT, idleClip, act, aiming, sneaking};
    gridlock_Rng random{r.s};
    const auto rhythm = bloodCall<grid_foot_rhythm>(&cycle, &random);
    phase = rhythm.phase;
    if (rhythm.footfall) {
      Ground g = W.ground(hero.p.x, hero.p.z, hero.p.y + .1f);
      const float water = waterY(hero.p.x, hero.p.z);
      const bool wet = water > hero.p.y;
      snd.step(g.surf, gait, phase, wet, sneaking, false);
      if (wet) fx.splash({hero.p.x, waterY(hero.p.x, hero.p.z), hero.p.z}, .4f);
    }
    if (waterY(hero.p.x, hero.p.z) > rhythm.swim_line) {
      swim0();
      return;
    }
    r.s = random.s;
    idleT = rhythm.idle_time;
    actT = rhythm.elapsed;
    idleClip = rhythm.clip;
    if (rhythm.blend) blend(.25f);
  }
  const Clip &idler() const {
    static const Clip *c[] = {&CL_STRETCH, &CL_WATCH, &CL_SHAKE};
    return *c[idleClip];
  }
  gridlock_PlayerStride strideShape(float gait) const {
    const gridlock_HealthPoint v{hv.x, hv.y, hv.z};
    return bloodCall<grid_player_stride>(&v, hero.yaw, aiming, runBend.shorter, gait);
  }
  float across() const { return strideShape(0).across; }
  float cutShort() const { return strideShape(0).shorten; }
  float stepLen(float v) const { return strideShape(v).length; }

  // ---- in the water ----
  bool diving = false;
  float sunk = 0;  // metres below where he floats
  void swim0() {
    const auto entry = bloodCall<grid_swim_entry>(vy);
    diving = false;
    mode(PM_SWIM);
    act = A_MOVE;
    actT = 0;
    float wy = waterY(hero.p.x, hero.p.z);
    if (entry.splash) {
      fx.splash({hero.p.x, wy, hero.p.z}, entry.radius);
      snd.play(SX_SPLASH, entry.volume);
      gEvents.push(EV_SPLASH, hero.p, entry.impact, -1, 0);
    }
    vy = entry.vertical;
    ground = false;
    plat = -1;
    aiming = false;
    aimW = 0;
    blend(.3f);
  }
  void swimming(const Input &in, float dt) {
    if (act == A_CLIMB || act == A_FENCE) {
      climbing(dt);
      if (act != A_CLIMB && act != A_FENCE) mode(PM_FOOT);
      return;
    }
    nearCraft = crafts.near_(hero.p + vec3{0, 1, 0});
    if (in.hit[K_ENTER] && sinceMode > .2f && nearCraft >= 0) {
      aboardCraft(nearCraft);
      return;
    }
    const vec3 w = wish(in);
    const float wy = waterY(hero.p.x, hero.p.z);
    const gridlock_SwimFrame frame{
        {w.x, w.y, w.z}, {hv.x, hv.y, hv.z}, hero.p.y, wy, vy, hero.yaw, hero.look.y,
        hero.stamina, windedT, hero.air, phase, clock, dt, diving, in.down[K_MANUAL],
        in.down[K_X], in.down[K_OLLIE], in.down[K_UP], hero.dead};
    const auto motion = bloodCall<grid_swim_motion>(&frame);
    hero.stamina = motion.stamina;
    windedT = motion.winded;
    sunk = motion.depth;
    if (diving != motion.diving) {
      diving = motion.diving;
      blend(.35f);
    }
    hero.air = motion.air;
    if (motion.damage > 0) hero.hurt(motion.damage);
    if (motion.bubbles)
      fx.burst(sk.j[J_HEAD], {0, .9f, 0}, 5, .35f, {.80f, .92f, 1}, 1.3f, .035f, Fx::VAPOUR, -1.2f, 1.5f);
    hero.yaw = motion.yaw;
    hv = {motion.velocity.x, motion.velocity.y, motion.velocity.z};
    vec3 p = hero.p + hv * dt, n;
    crafts.aside(p, .30f);
    W.collide(p, .30f, .35f, 1.5f, n);
    if (dot(hv, n) < 0) hv -= n * dot(hv, n);
    float ny = waterY(p.x, p.z);
    if (ny < motion.min_water || terrainY(p.x, p.z) > motion.max_land) {
      p = hero.p;
      hv *= motion.bank_drag;
    }
    vy = motion.vertical;
    p.y = std::max(hero.p.y + vy * dt, W.ground(p.x, p.z, hero.p.y + .4f).y);
    hero.v = (p - hero.p) / dt;
    hero.p = p;
    phase = motion.phase;
    actT += dt;
    if (meetCars()) return;
    float g = W.ground(p.x, p.z, p.y + .5f).y;
    const auto surface = bloodCall<grid_swim_surface>(&frame, &motion, p.y, g, inRiver(p.x), WATER_Y, in.hit[K_OLLIE]);
    if (surface.walk) {
      mode(PM_FOOT);
      act = A_MOVE;
      ground = true;
      vy = 0;
      hero.p.y = g;
      blend(.35f);
      return;
    }
    if (surface.spray)
      fx.burst({p.x + cosf(hero.yaw) * .6f, wy, p.z + sinf(hero.yaw) * .6f}, hv * .4f + vec3{0, .8f, 0}, 7, .9f, {.86f, .93f, 1}, .5f, .02f, Fx::DROP, 9.8f,
               .5f);
    if (surface.climb) climbOut({surface.direction.x, surface.direction.y, surface.direction.z});
  }
  // Up a bank, a pier or the river wall. The land's own edge has no solid, so it is found by its height.
  bool climbOut(vec3 d) {
    Ledge l;
    if (findLedge(d, .8f, 2.7f, l) && !l.over) {
      startClimb(l);
      hero.mode = PM_SWIM;
      return true;
    }
    const gridlock_DynamicsVec direction{d.x, d.y, d.z};
    const auto bank = bloodCall<grid_swim_bank>(&direction, hero.p.y);
    for (const auto &ray : bank.directions) {
      const vec3 e{ray.x, ray.y, ray.z};
      for (float s : bank.steps) {
        vec3 q = hero.p + e * s;
        float y = W.ground(q.x, q.z, bank.ceiling).y;
        if (y < bank.min_edge) continue;
        vec3 z = q + e * .45f;
        z.y = floorAt(z, y + .3f);
        l = Ledge();
        l.edge = {q.x, y, q.z};
        if (fabsf(z.y - y) > .4f || !roomAt(z)) {  // a railing on top of the wall: over that as well
          int s1, c1;
          const vec3 f = q - e * .2f;
          float t = cast({f.x, y + .5f, f.z}, e, 1.5f, &s1, &c1);
          if (s1 < 0) break;
          const Solid &g = W.sol[s1];
          float u, v;
          vec3 h = f + e * (t + .03f);
          g.local(h.x, h.z, u, v, .1f);
          float top = g.top(clampf(u, -g.hx, g.hx));
          if (top > y + 1.4f) break;
          for (float b : bank.landings) {
            if (l.over) break;
            z = f + e * (t + b);
            z.y = floorAt(z, y + .3f);
            l.over = fabsf(z.y - y) < .4f && roomAt(z);
          }
          if (!l.over) break;
          l.edge = {h.x, top, h.z};
        }
        l.n = -e;
        l.land = z;
        l.h = l.edge.y - hero.p.y;
        startClimb(l);
        hero.mode = PM_SWIM;
        return true;
      }
    }
    return false;
  }

  // ---- boats, helicopters, aeroplanes ----
  int nearCraft = -1;
  static gridlock_CraftVec pilotVector(vec3 v) { return {v.x, v.y, v.z}; }
  static vec3 pilotPoint(gridlock_CraftVec v) { return {v.x, v.y, v.z}; }
  static void pilotSeat(const Craft &k) {
    const gridlock_PilotFrame frame{
        pilotVector(k.p), {k.q.x, k.q.y, k.q.z}, k.q.w, pilotVector(k.s().seat), k.s().cy};
    const auto pose = bloodCall<grid_pilot_pose>(&frame);
    hero.p = pilotPoint(pose.position);
    hero.yaw = pose.yaw;
  }
  void aboardCraft(int i) {
    Craft &k = crafts.c[i];
    crafts.mine = i;
    crafts.bash = 0;
    mode(PM_CRAFT);
    act = A_MOVE;
    aiming = false;
    aimW = 0;
    plat = -1;
    ground = false;
    pilotSeat(k);
    hero.veh = -1;
    slide = {0, 0, 0};
    visY = 0;
    loc = moved(sk, base(), hero.yaw, {0, 0, 0}, 0);
    blend(.6f);
  }
  void leaveCraft() {
    Craft &k = crafts.c[crafts.mine];
    crafts.mine = -1;
    const float wy = waterY(k.p.x, k.p.z);
    const gridlock_PilotDeparture departure{
        pilotVector(k.v), pilotVector(k.Z()), pilotVector(k.s().seat), k.s().half.z, k.s().cy, k.p.y,
        W.ground(k.p.x, k.p.z, k.p.y).y, wy, k.floats(), k.wreck};
    gridlock_Rng random{r.s};
    gridlock_CraftVec spots[42]{};
    const auto plan = bloodCall<grid_pilot_exit>(&departure, &random, spots, 42);
    r.s = random.s;
    if (plan.thrown) {
      thrown(pilotPoint(plan.launch), pilotPoint(plan.spin));
      return;
    }
    const Skel old = sk;
    auto from_ = [&] { slide = {0, 0, 0}, loc = moved(old, base(), hero.yaw, {0, 0, 0}, 0), blend(.5f); };
    for (const auto &spot : spots) {
      vec3 q = k.at(pilotPoint(spot));
      q.y = floorAt(q, plan.floor_limit);
      if (q.y < plan.floor_min || !roomAt(q)) continue;
      toFoot(q, atan2f(q.z - k.p.z, q.x - k.p.x));
      from_();
      return;
    }
    const vec3 fallback = k.at(pilotPoint(plan.fallback));
    if (!plan.swim) {
      toFoot(freeNear(fallback, plan.fallback_y), hero.yaw);
      return;
    }
    hero.p = fallback;
    hero.p.y = plan.fallback_y;
    vy = plan.vertical;
    hv = {0, 0, 0};
    swim0();
    from_();
  }
  void flying(const Input &in, float dt) {
    static_assert(CK_JETSKI == 0 && CK_BOAT == 1 && CK_HELI == 2 && K_COUNT == 44);
    if (crafts.mine < 0) {
      toFoot(freeNear(hero.p, hero.p.y + 1), hero.yaw);
      return;
    }
    Craft &k = crafts.c[crafts.mine];
    // Impact damage can kill the pilot before the decision to stay aboard.
    if (crafts.bash > 0) hero.hurt(crafts.bash), crafts.bash = 0;
    const gridlock_PilotInput state{
        k.kind, sinceMode, k.wetT, k.hp, k.Y().y, shake, crafts.kick,
        k.in.pitch, k.in.roll, k.in.yaw, in.ax, in.ay, in.gas, in.brake,
        k.on, k.wreck, hero.dead, hero.busted, in.hit[K_ENTER]};
    const auto plan = bloodCall<grid_pilot_step>(&state, in.down, K_COUNT, dt);
    shake = plan.shake;
    if (plan.injury > 0) hero.hurt(plan.injury);
    if (plan.leave) {
      leaveCraft();
      return;
    }
    if (plan.start_pitch > 0) {
      k.on = true;
      snd.play(SX_START, .7f, 0, plan.start_pitch);
    }
    if (plan.boat) craftGun(in, plan.can_aim, dt);
    k.in = {plan.pitch, plan.roll, plan.yaw, plan.lift};
  }
  void follow() {  // after the craft has moved
    const Craft &k = crafts.c[crafts.mine];
    pilotSeat(k);
    hero.v = k.v;
    vy = 0, hv = {0, 0, 0}, visY = 0;
  }
  Skel craftPose(const CraftS &c, vec3 d, float raise, float recoil) const {
    BodyIn b = Crafts::pilot(c, look);
    if (raise > .01f) {
      const BodyIn o = b;
      aimPose(b, d, hero.weapon == WP_SMG, raise, recoil);
      b.haL = o.haL, b.elbL = o.elbL, b.pmL = o.pmL, b.hipR = o.hipR;  // the left hand keeps steering
    }
    return sized(solveBody(b), b.pelvis, look.scale);
  }
  bool correctWindowAim(vec3 muzzle, vec3 forward) {
    const auto target = walkPoint(aimAt), origin = walkPoint(muzzle), axis = walkPoint(forward);
    const auto corrected = walkVec(bloodCall<grid_window_direction>(&target, &origin, &axis));
    if (dot(corrected, corrected) < .5f) return false;
    aimDir = corrected;
    return true;
  }
  void craftGun(const Input &in, bool allowed, float dt) {
    weaponTimers(in, dt, WP_SMG + 1);
    if (in.hit[K_5]) fps.refill();
    // The left hand stays on the wheel. Use the existing vehicle weapon
    // rules with the right hand fixed and no request to switch sides.
    const gridlock_CarAimInput state{
        hero.weapon, aimW, 0, allowed, in.down[K_AIM], lookBack, false,
        hero.has[WP_PISTOL], hero.has[WP_SMG], false, false,
        in.hit[K_RESET], in.hit[K_FIRE], in.down[K_FIRE]};
    gridlock_Trigger trigger{fireT, fps.reloadT, fps.reloadD, fps.dry};
    const auto aim = bloodCall<grid_car_aim>(&state, &trigger, hero.ammo, WP_N, fps.mag, WP_N, dt);
    hero.weapon = aim.weapon;
    fireT = trigger.cooldown;
    fps.reloadT = trigger.loading;
    fps.reloadD = trigger.duration;
    fps.dry = trigger.dry;
    aiming = aim.aiming;
    aimW = aim.weight;
    lockCar = lockNpc = -1;
    if (trigger.click) snd.play(SX_CLICK, .5f);
    if (!aim.track) return;
    aimDir = carView;
    if (!aim.fire) return;
    int who;
    float t = crafts.ray(camEye, aimDir, carsRay(camEye, aimDir, W.ray(camEye, aimDir, W.sight(camEye, aimDir, 100, true), true)), &who, crafts.mine);
    t = peopleRay(camEye, aimDir, t);
    aimAt = camEye + aimDir * t;
    vec3 m;
    for (int i = 0; i < 3; i++) {
      m = xform(aimedGrip(craftPose(crafts.snap(crafts.mine), aimDir, 1, 0), false, aimDir), barrel(hero.weapon));
      if (!correctWindowAim(m, aimDir)) return;
    }
    aimW = 1;
    shoot(&m);
  }

  // ---- fists, bat and guns ----
  float lungeV = 0, stow = 0, stowT = 0;  // stow: the board is under his arm at 0 and on his back at 1
  vec3 chestOf(int i) const {
    const auto &n = life.npc[i];
    if (i < NPC_N && n.rag >= 0) return life.rag[n.rag].p[J_CHEST];
    if (i >= NPC_N && police.a[i - NPC_N].rag >= 0) return police.rag[police.a[i - NPC_N].rag].p[J_CHEST];
    return n.p + vec3{0, n.rag >= 0 ? .25f : 1.15f, 0};
  }
  bool gunOut() const { return hero.weapon >= WP_PISTOL; }
  bool liveTarget(int i) const {
    return life.npc[i].on && (i<NPC_N ? life.npc[i].hp>0 : !police.a[i-NPC_N].out);
  }
  // The person or vehicle nearest to a direction, preferring people. Returns false when there is nobody.
  bool pick(vec3 o, vec3 d, float range, float cone, int &npc, int &car) const {
    const gridlock_PickQuery query{{o.x,o.y,o.z}, {d.x,d.y,d.z}, range, cone};
    gridlock_PickTarget targets[NPC_ALL > VEH_MAX ? NPC_ALL : VEH_MAX];
    int count = 0;
    npc = car = -1;
    for (int i = 0; i < NPC_ALL; ++i) {
      if (!life.npc[i].on || life.npc[i].rag >= 0) continue;
      const vec3 p = chestOf(i);
      targets[count++] = {{p.x,p.y,p.z}, i, 0};
    }
    if (count) {
      npc = bloodCall<grid_pick_score>(&query, targets, count, true);
      bool hidden = false, visible = false;
      for (int i = 0; i < count; ++i) {
        auto &t = targets[i];
        if (t.id < 0) continue;
        if (W.clear(o, {t.point.x, t.point.y, t.point.z})) {
          visible = true;
          continue;
        }
        if (t.id == npc) hidden = true;
        t.id = -1;
      }
      if (hidden) npc = visible ? bloodCall<grid_pick_visible>(targets, count) : -1;
      if (npc >= 0) return true;
    }
    count = 0;
    for (const auto &c : cars.v) {
      if (!c.on || c.id == hero.veh) continue;
      const vec3 p = c.at({0, c.s().cy, 0});
      targets[count++] = {{p.x,p.y,p.z}, c.id, 0};
    }
    if (count) car = bloodCall<grid_pick_score>(&query, targets, count, false);
    return car >= 0;
  }
  vec3 muzzle() const {
    vec3 h = sk.j[J_HAR];
    return h + aimDir * (hero.weapon == WP_RPG ? .78f : hero.weapon == WP_MG ? .72f : hero.weapon == WP_RIFLE ? .80f : hero.weapon == WP_SHOTGUN ? .68f : hero.weapon == WP_SMG ? .46f : .24f) + vec3{0, .08f, 0};
  }

  void weaponTimers(const Input &in, float dt, int count) {
    gridlock_Timers state{hero.weapon, fps.reloadT, fireT, holdT, flashT, kick};
    const auto sounds = bloodCall<grid_weapon_timers>(&state, &in.hit[K_1], count, hero.has, WP_N, fps.active(), dt);
    hero.weapon = state.weapon;
    fps.reloadT = state.reload;
    fireT = state.fire;
    holdT = state.hold;
    flashT = state.flash;
    kick = state.kick;
    for (int i = 0; i < count; ++i)
      if (sounds & (1u << i)) snd.play(i >= WP_PISTOL ? SX_RELOAD : SX_CATCH, .5f);
  }
  void arms(const Input &in, float dt) {
    weaponTimers(in, dt, WP_N);
    const bool free = act == A_MOVE || act == A_AIR, first = fps.active();
    grenadeArm(in, dt, free && !hero.dead && !hero.busted);
    const auto point = [](vec3 p) -> gridlock_HealthPoint { return {p.x, p.y, p.z}; };
    const gridlock_ArmsInput keys{
        hero.weapon, hero.yaw, point(hero.look), point(hv), holdT, aimW, fps.reloadT, fireT,
        free, first, throwing(), in.hit[K_Q], in.down[K_Q], in.down[K_AIM],
        in.hit[K_KICK], in.down[K_KICK], in.hit[K_FIRE], in.down[K_FIRE]};
    const auto plan = bloodCall<grid_arms_plan>(&keys, dt);
    hero.yaw = plan.yaw;
    vec3 eye = hero.p + vec3{0, 1.45f, 0};
    if (plan.pick) {
      int n0 = lockNpc;
      if (!pick(eye, norm(flat(hero.look)), 42, .55f, lockNpc, lockCar)) pick(eye, yawDir(hero.yaw), 42, .2f, lockNpc, lockCar);
      if (lockNpc >= 0 && lockNpc == n0) pick(eye, yawDir(hero.yaw), 42, .55f, lockNpc, lockCar);
    }
    if (!plan.lock || (lockNpc >= 0 && (!life.npc[lockNpc].on || len(chestOf(lockNpc) - eye) > 55)) || (lockCar >= 0 && !cars.v[lockCar].on))
      lockNpc = lockCar = -1;
    if (int a, b; lockNpc >= NPC_N && life.npc[lockNpc].rag >= 0 && pick(eye, aimDir, 42, .55f, a, b) && a >= NPC_N)
      lockNpc = a;  // one policeman down: on to the next
    aiming = plan.aiming;
    if (first || aiming) {
      vec3 at{};
      float barrier = 0, hit = 0;
      bool reticle = false;
      if (first) {
        eye = base() + fps.rel;
        aimDir = hero.look;
        barrier = carsRay(eye, aimDir, W.ray(eye, aimDir, 200, true));
        hit = plan.gun ? peopleRay(eye, aimDir, barrier) : barrier;
      } else if (lockNpc >= 0)
        at = chestOf(lockNpc);
      else if (lockCar >= 0)
        at = cars.v[lockCar].at({0, cars.v[lockCar].s().cy, 0});
      else if (plan.mouse) {
        reticle = true;
        const vec3 start = camEye + hero.look * 2.2f;
        float t = W.ray(start, hero.look, 120);
        int c = -1;
        t = peopleRay(start, hero.look, carsRay(start, hero.look, t, &c));
        at = camEye + hero.look * (t + 2.2f);
      } else {
        int n, c;
        vec3 f = plan.lock ? norm(flat(hero.look)) : yawDir(hero.yaw);
        at = eye + f * 30 - vec3{0, .1f, 0};
        if (plan.fire && pick(eye, f, 30, .91f, n, c))
          at = n >= 0 ? chestOf(n) : cars.v[c].at({0, cars.v[c].s().cy, 0});
        else if (plan.keep_target)
          at = aimAt;
      }
      gridlock_ArmsSight sight{point(at), point(aimDir), fps.wall};
      const auto origin = point(eye);
      bloodCall<grid_arms_sight>(&plan, &sight, &origin, &keys.look, first, reticle, barrier, hit, dt);
      aimAt = {sight.target.x, sight.target.y, sight.target.z};
      aimDir = {sight.direction.x, sight.direction.y, sight.direction.z};
      if (first) fps.wall = sight.wall;
    }
    hero.aim = aimW = plan.weight;
    if (fps.scoped() && aiming && aimW>.72f && !fps.reloadT) {
      float sample=0;
      if (in.hit[K_HORN]) {
        const float reach=bloodCall<grid_quarry_meter>();
        const bool quarry=pitInfantry() && inPit(eye.x,eye.z);
        const float wall=quarry ? W.sight(eye,aimDir,reach,true) : W.ray(eye,aimDir,reach,true);
        sample=peopleRay(eye,aimDir,carsRay(eye,aimDir,wall));
        if (!quarry) {
          // Collect terrain only on the range key edge, never per frame.
          float heights[603];
          const int count=std::clamp(int(ceilf(sample*2)),1,int(std::size(heights))-1);
          for (int i=0;i<=count;++i) {
            const vec3 p=eye+aimDir*(sample*i/count);
            heights[i]=terrainY(p.x,p.z);
          }
          sample=bloodCall<grid_world_range>(heights,size_t(count+1),eye.y,aimDir.y,sample);
        }
      }
      if (bloodCall<grid_quarry_dial>(&fps.dial,true,in.hit[K_HORN],sample,dt)) snd.play(SX_CLICK,.34f,0,1.35f);
    } else if (fps.dial.wait>0 || fps.dial.error>0)
      bloodCall<grid_quarry_dial>(&fps.dial,false,false,0.f,dt);
    if (plan.trigger && readyToFire()) shoot();

    const bool attack = in.hit[K_KICK] || in.hit[K_FIRE];
    if (act != A_HIT && !in.hit[K_HEEL] && (!attack || gunOut())) return;
    const gridlock_ArmsContact contact{
        act, actT, actD, clipHit, ground, queued, struck, clip == &CL_KICK,
        gunOut(), throwing(), attack, in.hit[K_HEEL]};
    const auto next = bloodCall<grid_arms_combo>(&contact);
    queued = next.queued;
    if (next.impact) {
      struck = true;
      blow();
    }
    if (next.swing) {
      queued = false;
      swing(next.kick);
    } else if (next.finish) {
      go(A_MOVE, 0, .18f);
      combo = 0;
    }
  }
  float clipHit = 0;
  void swing(bool leg) {
    static const Clip *const clips[] = {&CL_JAB, &CL_CROSS, &CL_HOOK, &CL_KICK, &CL_BAT};
    int n = lockNpc, c;
    if (n < 0) pick(hero.p + vec3{0, 1.3f, 0}, yawDir(hero.yaw), 2.6f, .1f, n, c);
    const vec3 d = n >= 0 ? life.npc[n].p - hero.p : vec3{};
    const gridlock_HealthPoint offset{d.x, d.y, d.z};
    const auto plan = bloodCall<grid_melee_swing>(&offset, hero.yaw, combo, act == A_HIT, leg, hero.weapon == WP_BAT);
    hero.yaw = plan.yaw;
    lungeV = plan.lunge;
    combo = plan.combo;
    clip = clips[plan.clip];
    clipHit = plan.contact;
    go(A_HIT, clip->len(), .07f);
    struck = false;
    snd.play(SX_SWING, .4f, 0, plan.pitch);
  }
  void blow() {  // A target may have moved or fallen since swing().
    gridlock_MeleeBody people[NPC_ALL];
    int count = 0;
    for (int i = 0; i < NPC_ALL; ++i) {
      const auto &n = life.npc[i];
      if (n.on) people[count++] = {{n.p.x, n.p.y, n.p.z}, i};
    }
    const gridlock_HealthPoint position{hero.p.x, hero.p.y, hero.p.z};
    const auto hit = bloodCall<grid_melee_blow>(&position, hero.yaw, people, count,
                                               clip == &CL_KICK, clip == &CL_BAT, clip == &CL_HOOK);
    if (hit.target >= 0) {
      const int i = hit.target;
      const vec3 at = life.npc[i].rag >= 0 ? chestOf(i) : vec3{hit.point.x, hit.point.y, hit.point.z};
      const bool bat = clip==&CL_BAT;
      if (bat) {
        // The animation selected a target in the arc. A barrier can still
        // lie between them at contact time, especially around a doorway.
        const vec3 origin{hit.origin.x,hit.origin.y,hit.origin.z}, d=at-origin;
        const float reach=len(d);
        if(reach>.08f && W.ray(origin,d/reach,reach,true)<reach-.08f) {
          snd.play(SX_THUD,.4f,0,1.4f);
          gEvents.push(EV_PUNCH,origin,.5f,-1,0);
          return;
        }
      }
      const bool confirm = bat && fps.active() && liveTarget(i);
      life.hit(i, at, {hit.impulse.x, hit.impulse.y, hit.impulse.z}, hit.damage, false, 0, 0, 0, nullptr, true, !bat);
      if (confirm) fps.hit(false,!liveTarget(i));
      gEvents.push(EV_PUNCH, at, hit.force, i, 0);
      gEvents.push(EV_PED_HIT, at, hit.force, i, 0);
      snd.play(SX_PUNCH, .8f, 0, hit.pitch);
      if (hit.thud) snd.play(SX_THUD, .6f, 0, .62f);
      gPace.hold = hit.hold;
      rumble(hit.rumble, .3f, .10f);
      shake = std::max(shake, hit.shake);
      return;
    }
    const vec3 o{hit.origin.x, hit.origin.y, hit.origin.z}, f{hit.forward.x, hit.forward.y, hit.forward.z};
    int c = -1;
    const float t = carsRay(o, f, hit.reach, &c);
    if (hit.boot_y > 0) {
      const auto boot = bootProp(hero.p + vec3{0, hit.boot_y, 0}, f, t);
      if (boot.fixture >= 0 || boot.slot >= 0) {
        gPace.hold = boot.hold;
        rumble(boot.rumble, .3f, .10f);
        shake = std::max(shake, boot.shake);
        return;
      }
    }
    if (c >= 0) {
      const vec3 at = o + f * t;
      cars.hurt(c, at, f, hit.damage, 0);
      snd.play(SX_THUD, .7f, 0, hit.pitch);
      gEvents.push(EV_PUNCH, at, 1, -1, 0);
      shake = std::max(shake, hit.shake);
      return;
    }
    if (W.ray(o, f, hit.reach, true) < hit.reach) {
      snd.play(SX_THUD, .4f, 0, 1.4f);
      gEvents.push(EV_PUNCH, o, .5f, -1, 0);
    }
  }
  // Keep the first intersected body part, including while the get-up clip replaces the ragdoll.
  enum Zone { MISS, CORE, HEAD, LEFT_ARM, RIGHT_ARM, LEFT_LEG, RIGHT_LEG };
#ifdef GAME_TEST
  int hitPerson=-1, hitZone=MISS;
  bool hitStanding=false, hitStaggered=false;
#endif
  const Snap *lastPose=nullptr;
  mutable Skel struckPose;  // how the one the last round met stood or lay
  static float traceBody(const Skel &k,vec3 o,vec3 d,float t,Zone &part) {
    static_assert(MISS == 0 && CORE == 1 && HEAD == 2 && LEFT_ARM == 3 && RIGHT_ARM == 4 && LEFT_LEG == 5 && RIGHT_LEG == 6);
    static_assert(J_PELVIS == 0 && J_CHEST == 1 && J_NECK == 2 && J_HEAD == 3 && J_SHL == 5 && J_SHR == 8);
    static_assert(J_HIPL == 11 && J_HIPR == 14 && J_TOEL == 17 && J_TOER == 18 && J_N == 23);
    const auto pose = __builtin_bit_cast(gridlock_PedSkeleton, k);
    const gridlock_DynamicsVec origin{o.x, o.y, o.z}, direction{d.x, d.y, d.z};
    const auto hit = bloodCall<grid_trace_body>(&pose, &origin, &direction, t);
    if (hit.zone != MISS) part = static_cast<Zone>(hit.zone);
    return hit.distance;
  }
  float traceNpc(int i,vec3 o,vec3 d,float limit,Zone &zone) const {
    const auto person = tracePerson(i);
    return tracePeople(&person, 1, o, d, limit, zone, false);
  }
  float peopleRay(vec3 o, vec3 d, float t) const {
    gridlock_TracePerson people[NPC_ALL];
    int count = 0;
    for (int i = 0; i < NPC_ALL; ++i)
      if (life.npc[i].on) people[count++] = tracePerson(i);
    Zone zone = MISS;
    return tracePeople(people, count, o, d, t, zone, true);
  }
  static gridlock_HealthPoint tracePoint(vec3 p) { return {p.x, p.y, p.z}; }
  gridlock_TracePerson tracePerson(int i) const {
    const auto &n = life.npc[i];
    gridlock_TracePerson row{tracePoint(n.p), {}, i, n.id, -1, bodyOf(i) != nullptr,
                             n.rag >= 0, false, i >= NPC_N};
    if (!row.live && lastPose) {
      const auto &s = lastPose->npc[i];
      row.previous = tracePoint(s.p);
      row.previous_id = s.id;
      row.previous_rag = s.pose == PK_RAGDOLL;
    }
    return row;
  }
  float tracePeople(const gridlock_TracePerson *people, int count, vec3 o, vec3 d, float limit,
                    Zone &zone, bool closest) const {
    gridlock_TraceQuery query{tracePoint(o), tracePoint(d), limit, limit, 0, {}};
    while (query.cursor < static_cast<uint64_t>(count)) {
      const int i = bloodCall<grid_trace_people>(&query, people, count);
      if (i < 0) break;
      const auto &n = life.npc[i];
      auto *r = bodyOf(i);
      const auto retained = [&] {
        auto frame = lastPose->npc[i];
        frame.p = walkVec(query.anchor);
        return personSkel(frame, n.look, *lastPose);
      };
      const Skel k = r ? r->skel(n.look, i < NPC_N ? n.hp : police.a[i - NPC_N].hp) : retained();
      if (closest) zone = MISS;
      query.distance = traceBody(k, o, d, query.limit, zone);
      if (query.distance < query.limit) {
        struckPose = k;
        query.limit = query.distance;
      }
    }
    return closest ? query.limit : query.distance;
  }
  static float personRay(vec3 o, vec3 d, vec3 p, float h) {
    const auto origin = tracePoint(o), direction = tracePoint(d), position = tracePoint(p);
    return bloodCall<grid_person_ray>(&origin, &direction, &position, h);
  }

  bool readyToFire() {
    const int w = hero.weapon;
    gridlock_Trigger state{fireT, fps.reloadT, fps.reloadD, fps.dry};
    const bool ready = bloodCall<grid_trigger>(&state, w, hero.ammo[w], fps.mag[w]);
    fireT = state.cooldown;
    fps.reloadT = state.loading;
    fps.reloadD = state.duration;
    fps.dry = state.dry;
    if (state.rack) fps.rack(false);
    if (state.click) snd.play(SX_CLICK, .5f);
    return ready;
  }
  vec3 carView{1,0,0};
  bool carLeft = true;
  static vec3 barrel(int w) {
    return w == WP_RPG ? vec3{.74f, 0, .082f} : w == WP_MG ? vec3{.65f, 0, .082f} : w == WP_SHOTGUN ? vec3{.62f,0,.079f} : w == WP_RIFLE ? vec3{.93f,0,.084f} : w == WP_SMG ? vec3{.388f,0,.074f} : vec3{.178f,0,.064f};
  }
  static mat4 aimedGrip(const Skel &k, bool left, vec3 x) {
    vec3 hand = k.j[left ? J_HAL : J_HAR];
    vec3 fd = norm(hand - k.j[left ? J_ELL : J_ELR]);
    vec3 palm = norm(k.j[left ? J_PML : J_PMR] - hand);
    vec3 z = norm(projPlane({0,1,0}, x));
    return frame(x, cross(z,x), z, hand + fd * .06f + palm * .028f);
  }
  Skel drivePose(const Vehicle &c, vec3 d, float raise, float recoil) const {
    Skel k = CarArt::sit(carArt.info[c.kind], c.s().seat, c.steer * 3, false,
                          qrot(qconj(c.q),d), raise, c.s().half.z, carLeft, recoil);
    const vec3 dent = c.dent >= 0 ? latticeAt(c.s(),gDents.d[c.dent].d,c.s().seat) : vec3{};
    for (auto &p : k.j) p = c.at(p + dent);
    return k;
  }
  void carGun(const Input &in, Vehicle &c, float dt) {
    weaponTimers(in,dt,WP_SMG+1);
    if (in.hit[K_5]) fps.refill();
    const bool can = !hero.dead && !hero.busted && !c.wrecked && c.up().y>.65f;
    if (c.s().cls == VC_CAR) grenadeArm(in,dt,can,&c);
    const vec3 d = carView;
    gridlock_CarAimInput state{
        hero.weapon, aimW, dot(c.right(),d), can, in.down[K_AIM], lookBack, throwing(),
        hero.has[WP_PISTOL], hero.has[WP_SMG], driverSide(c.kind) < 0, carLeft,
        in.hit[K_RESET], in.hit[K_FIRE], in.down[K_FIRE]};
    gridlock_Trigger trigger{fireT, fps.reloadT, fps.reloadD, fps.dry};
    const auto plan = bloodCall<grid_car_aim>(&state, &trigger, hero.ammo, WP_N, fps.mag, WP_N, dt);
    hero.weapon = plan.weapon;
    fireT = trigger.cooldown;
    fps.reloadT = trigger.loading;
    fps.reloadD = trigger.duration;
    fps.dry = trigger.dry;
    aiming = plan.aiming;
    lockCar = lockNpc = -1;
    if (trigger.rack) fps.rack(false);
    if (trigger.click) snd.play(SX_CLICK, .5f);
    carLeft = plan.left;
    aimW = plan.weight;
    if (!plan.track) return;
    aimDir = d;
    if (!plan.fire) return;
    // Find the visible point under the reticle, then trace a second time from the car.
    // Only the occupied car is excluded. A barrier below the camera can still stop the shot.
    float t=carsRay(camEye,d,W.ray(camEye,d,W.sight(camEye,d,100,true),true),nullptr,c.id);
    t=peopleRay(camEye,d,t);
    aimAt=camEye+d*t;
    // Solve parallax from the posed wrist. Only pay for the extra IK on a shot.
    vec3 m;
    for (int i=0;i<3;i++) {
      const Skel k=drivePose(c,aimDir,1,0);
      m=xform(aimedGrip(k,carLeft,aimDir),barrel(hero.weapon));
      if (!correctWindowAim(m, d)) return;
    }
    // A long barrel must not skip through a wall between shoulder and muzzle.
    const vec3 a=c.at(c.s().seat + vec3{0,.50f,0}), ray=norm(m-a);
    const float reach=len(m-a);
    if (carsRay(a,ray,W.ray(a,ray,reach,true),nullptr,c.id) < reach-.001f) return;
    aimW=1;
    // The first shot goes through his own side window.
    if (c.s().cls==VC_CAR) tearOff(c, carLeft ? VP_GLASS_L : VP_GLASS_RT, c.right()*(carLeft ? -3.f : 3.f));
    shoot(&m);
  }
  void grenadeArm(const Input &in, float dt, bool can, const Vehicle *c = nullptr) {
    static_assert(THROW == .66f && LET_GO == .30f && FUSE == 2.4f);
    if (tossed && throwT == 9.f && !in.hit[K_THROW] && dt >= 0) return;
    gridlock_ThrowState arm{throwT, hero.nades, tossed};
    bloodCall<grid_throw_step>(&arm, can, in.hit[K_THROW], dt);
    throwT = arm.time;
    tossed = arm.tossed;
    hero.nades = arm.stock;
    if (arm.pin) {
      fps.reloadT = 0;
      snd.play(SX_CLICK, .5f, 0, 1.5f);
      if (c) {
        carLeft = driverSide(c->kind) < 0;
        tearOff(cars.v[c->id], carLeft ? VP_GLASS_L : VP_GLASS_RT, c->right() * (carLeft ? -3.f : 3.f));
      }
    } else if (arm.empty) snd.play(SX_CLICK, .5f);
    if (!arm.release) return;
    gridlock_ThrowOrigin origin{};
    if (c) {
      origin.vehicle = true;
      origin.left = carLeft;
      origin.view = flightPoint(carView);
      origin.velocity = flightPoint(c->v);
      origin.right = flightPoint(c->right());
      origin.seat = flightPoint(c->s().seat);
      origin.width = c->s().half.z;
    } else {
      origin.eye = flightPoint(fps.active() ? base() + fps.rel : hero.p + vec3{0, 1.55f, 0});
      origin.view = flightPoint(hero.look);
      origin.velocity = flightPoint(hero.v);
    }
    const auto launch = bloodCall<grid_throw_launch>(&origin);
    vec3 p = flightVec(launch.position);
    if (c) p = c->at(p);
    else {
      const vec3 eye = flightVec(origin.eye), e = flightVec(launch.sight);
      if (carsRay(eye, e, W.ray(eye, e, .6f, true)) < .55f) p = eye;
    }
    for (auto &n : nades)
      if (!n.on) {
        n = Nade();
        n.on = true;
        n.p = p;
        n.v = flightVec(launch.velocity);
        n.t = launch.elapsed;
        n.car = c ? c->id : -1;
        break;
      }
    snd.play(SX_SWING, .5f, 0, .9f);
    rumble(.15f, .5f, .07f);
  }
  static gridlock_HealthPoint flightPoint(vec3 v) { return {v.x, v.y, v.z}; }
  static vec3 flightVec(gridlock_HealthPoint v) { return {v.x, v.y, v.z}; }
  void stepNades(float dt) {
    for (auto &n : nades) {
      if (!n.on) continue;
      gridlock_Projectile s{flightPoint(n.p), flightPoint(n.v), n.t, n.spin, n.bounced, n.car, n.wet};
      const auto path = bloodCall<grid_projectile_flight>(&s, false, dt);
      n.t = s.elapsed;
      if (path.expired) {
        n.on = false;
        if (n.wet) fx.splash(n.p, 2.4f);
        detonate(flightVec(path.destination), .74f);
        continue;
      }
      n.spin = s.spin;
      auto report = [&](const gridlock_BounceCue &cue) {
        if (cue.casing > 0) {
          noiseAt(SX_CASING, n.p, cue.casing, .52f);
          noiseAt(SX_THUD, n.p, cue.thud, 1.9f);
        }
        if (cue.first)
          for (int i = 0; i < NPC_N; ++i)
            if (life.npc[i].on && len(life.npc[i].p - n.p) < 9 && r.chance(.75f)) life.flee(i, n.p, 6);
      };
      if (path.trace) {
        const vec3 d = flightVec(path.direction);
        int sol = -1, car = -1;
        const float wall = W.ray(n.p, d, path.reach, true, &sol);
        const float t = carsRay(n.p, d, wall, &car, path.skip);
        const bool vehicle = car >= 0 && t < path.reach;
        if (vehicle || wall < path.reach) {
          gridlock_GrenadeContact contact{};
          contact.direction = path.direction;
          contact.distance = wall;
          contact.vehicle = vehicle;
          if (vehicle) {
            const Vehicle &c = cars.v[car];
            contact.centre = flightPoint(c.at({0, c.s().cy, 0}));
            contact.speed = flightPoint(c.v);
          } else {
            contact.pane = path.glass && blockPane(sol, n.p + d * wall, flightVec(s.velocity));
            if (contact.pane) contact.thickness = Hamlet::T;
            else contact.normal = flightPoint(face_(n.p, d, wall));
          }
          const auto cue = bloodCall<grid_grenade_contact>(&s, &contact);
          n.p = flightVec(s.position);
          report(cue);
        } else {
          s.position = path.destination;
          n.p = flightVec(path.destination);
        }
      }
      const float w = waterY(n.p.x, n.p.z);
      const bool entering = !n.wet && n.p.y < w && terrainY(n.p.x, n.p.z) < w - .2f;
      if (entering) fx.splash(n.p, .35f, flightVec(s.velocity));
      const Ground g = W.ground(n.p.x, n.p.z, n.p.y + .30f);
      const auto normal = flightPoint(g.n);
      const auto cue = bloodCall<grid_grenade_ground>(&s, g.y, &normal, entering, dt);
      n.p = flightVec(s.position);
      n.v = flightVec(s.velocity);
      n.bounced = s.bounces;
      n.wet = s.wet;
      report(cue);
    }
  }
  static void nadeMesh(MB &b, const mat4 &X) {  // upright, its middle at the origin
    const mat4 keep = b.X;
    b.X = X;
    static const float y[] = {-.031f, -.024f, -.008f, .009f, .021f, .029f}, q[] = {.011f, .0255f, .0315f, .0305f, .0225f, .0125f};
    b.st = S(0x39422c, M_METAL, .58f, 0, .30f);
    for (int i = 0; i < 5; i++) b.cyl({0, y[i], 0}, {0, y[i + 1], 0}, q[i], q[i + 1], 18, i == 0 || i == 4);
    b.st = S(0xb48f2c, M_PLAIN, .6f);  // the yellow band
    b.cyl({0, .0165f, 0}, {0, .0195f, 0}, .0266f, .0243f, 18, false);
    b.st = S(0x8d9094, M_METAL, .34f, 0, .85f);  // fuze and lever
    b.cyl({0, .028f, 0}, {0, .047f, 0}, .0105f, .0092f, 12);
    b.box({.017f, .045f, 0}, {.012f, .0018f, .0055f});
    b.box({.0300f, .022f, 0}, {.0016f, .024f, .0055f});
    b.X = keep;
  }
  // Pieces of a person fly off, each a body of its own in his clothes. v: the push. The rest of him goes on as a ragdoll.
  void tear(int i, uint8_t mask, vec3 v) {
    Ragdoll *g = bodyOf(i);
    const int id = life.npc[i].id;
    if (!fx.bloodOn || !g || id < 0) return;
    const Look &L = i < NPC_N ? life.npc[i].look : police.faces[police.a[i - NPC_N].id & 63];
    const uint8_t had = gBodies.severedMask(id);
    if (had & Bodies::SEV_WAIST) mask &= ~(Bodies::SEV_LEG_L | Bodies::SEV_LEG_R);
    mask &= ~had;
    const Skel s = g->raw();
    for (int k = 0; k < 6; k++) {
      const uint8_t bit = 1 << k;
      if (!(mask & bit)) continue;
      const int n = gLimbs.at++ % LIMBS;
      for (auto &b : debris.b)
        if (b.mesh == DEB_LIMB + n) b.on = false;
      vec3 c, h;
      if (!gBodies.piece(s, L, bit, had | mask, gLimbs.m[n], c, h)) continue;
      gLimbs.fresh[n] = true;
      static const float KG[] = {4.5f, 2.2f, 2.2f, 4.5f, 4.5f, 24.f};
      debris.add(DEB_LIMB + n, c, quat(), {0, 0, 0}, h * .8f, KG[k], g->vel() + v * r.r(.5f, 1.15f) + r.dir() * (.35f * len(v)) + vec3{0, r.r(.8f, 2.6f), 0}, r.dir() * r.r(3, bit == Bodies::SEV_WAIST ? 5.f : 13.f), {1, 1, 1}, -1);
      gBodies.sever(id, bit);
      const vec3 o = s.j[Bodies::jointOf(bit)];
      fx.wound(o, norm(v + vec3{0, .3f, 0}), true);
      fx.wound(o, r.dir(), true);
      fx.stain(o, r.r(.2f, .4f), .9f);
    }
  }
  // A bang takes everything around it to pieces: who stands next to it is torn apart, further off it costs an arm or a leg.
  void burstApart(vec3 at, int by) {
    for (int i = 0; i < NPC_ALL; i++) {
      if (!life.npc[i].on || life.npc[i].id < 0) continue;
      const vec3 cp = chestOf(i), d = cp - at;
      const float l = len(d);
      if (l > 5.6f || (l > 1.2f && W.ray(at + vec3{0, .3f, 0}, norm(d), l, true) < l - .5f)) continue;  // a wall saves him
      const vec3 n = norm(d + vec3{0, .5f, 0});
      life.hit(i, cp, n * (13 - 1.4f * l), l < 4.2f ? 3.f : 1.1f, true, .12f, 1);
      uint8_t m = 0;
      if (l < 2.6f) m = 63;
      else
        for (int k = l < 4.2f ? 3 : 1; k-- > 0;) m |= 1 << r.i(l < 4.2f ? 6 : 5);
      tear(i, m, n * (11 - 1.5f * l));
      fx.wound(cp, n, true);
      fx.stain(cp, .5f, .95f);
    }
    // Static groves are registered as trunk solids. City trees are props.
    const bool shedLeaves=!R.lite && gEnv.season!=2;
    auto scatterLeaves=[&](vec3 base) {
      const vec3 d=base-at;
      const float distance=len(d);
      if (distance>=13) return;
      const auto leaves=bloodCall<grid_blast_leaves>(distance,gEnv.season);
      fx.burst(base+vec3{0,leaves.height,0},norm(flat(d))*leaves.speed,leaves.count,1.55f,
               {leaves.red,leaves.green,.07f},.94f,.065f,Fx::LEAF,1.8f,4.2f);
    };
    if (shedLeaves && gBlock) W.near(at.x,at.z,13,[&](int,const Solid &s) {
      if (s.trunk) scatterLeaves({s.cx,s.ya-3.f,s.cz});
      return false;
    });
    for (size_t i = 0; i < W.props.size(); i++) {  // benches, bins and lamp posts leave their places
      const Prop &q = W.props[i];
      const vec3 d = q.p + vec3{0, .4f, 0} - at;
      const float l = len(d);
      if (shedLeaves && !q.broken && q.kind>=PR_TREE_A && q.kind<=PR_TREE_C) scatterLeaves(q.p);
      if (q.broken || l > 6.5f || PROPS[q.kind].mass <= 0) continue;
      const float v = 15 * (1 - l / 7.5f);
      if (gives(q.kind, v, 1700)) topple((int)i, q.p + vec3{0, .5f, 0}, -norm(d), v, norm(flat(d)) * v, by);
    }
  }
  void detonate(vec3 at, float power = 1, bool portable = false) {  // 1: a rocket
    fx.explode(at, 1.35f * power);
    noiseAt(SX_BOOM, at, 1.2f, r.r(.88f, 1.02f) * (power < 1 ? 1.14f : 1.f));
    gEvents.push(EV_EXPLODE, at, power, -1, 0);  // also triggers breakFront() to breach brick facades
    police.crime(.95f, 3, at, true);
    war.blast(at, power);
    const float reach = 11.5f * power;
    bool contact=false, defeated=false;
    for (auto &c : cars.v) {
      if (!c.on) continue;
      const vec3 d = c.at({0, c.s().cy, 0}) - at;
      const float l = len(d);
      if (l > reach) continue;
      if (c.mode != VM_SIM) c.mode = VM_SIM, c.lane = -1;
      c.idle = 0;
      const float k = 1.f - l / reach;
      const vec3 n = norm(d + vec3{0, l * .32f + .2f, 0});
      const float mScale = std::min(1.f, 1700.f / std::max(400.f, c.s().mass));
      const vec3 scatter=r.dir();
      if (c.s().cls==VC_CAR) {
        const auto delta=__builtin_bit_cast(gridlock_DynamicsVec,d);
        const auto impulse=bloodCall<grid_shell_kick>(&delta,c.s().mass,c.s().half.y,l,reach);
        c.v+=__builtin_bit_cast(vec3,impulse.velocity);
        c.w+=__builtin_bit_cast(vec3,impulse.spin);
      } else {
        c.v += n * (13.5f * k * mScale);
        c.w += cross(vec3{0, 1, 0}, n) * (2.8f * k) + scatter * (1.2f * k);
      }
      cars.hurt(c.id, at + norm(d) * std::min(l, .5f), n, .95f * k, 0);
      if (l < 4.5f * power) cars.explode(c.id, 0, true);
    }
    for (int i = 0; i < NPC_ALL; i++) {
      if (!life.npc[i].on) continue;
      const vec3 cp = chestOf(i), d = cp - at;
      const float l = len(d);
      if (l > reach) continue;
      const float k = 1.f - l / reach;
      const vec3 n = norm(d + vec3{0, .35f * l + .3f, 0});
      const float dmg = l < 7.5f * power ? 2.5f : 1.1f * k;
      if(portable && l>1.2f && W.ray(at+vec3{0,.3f,0},d/l,l,true)<l-.5f) continue;
      const bool confirm = portable && k>0 && liveTarget(i);
      life.hit(i, cp, n * (3.5f + 10.5f * k) + vec3{0, 2.2f * k, 0}, dmg, true, .08f, k);
      if(confirm) {
        contact=true;
        defeated |= !liveTarget(i);
      }
    }  // what comes apart: burstApart, on the event
    // One impact cue per player rocket, independent of NPC iteration order.
    if(contact && fps.active()) fps.hit(false,defeated);
    const float hd = len(hero.p + vec3{0, .8f, 0} - at);
    if (hd < 24.f) shake = std::max(shake, sat(1.f - hd / 24.f));
  }
  void stepRifle(float dt) {
    auto &p=fps.round;
    const auto q=bloodCall<grid_quarry_flight_step>(&p,dt);
    if (q.span>0) bullet(walkVec(q.start),walkVec(q.ray),q.span,p.damage,DR_PLAYER,-1,p.pierce,WP_RIFLE,&p,q.flown);
  }
  void stepRockets(float dt) {
    for (auto &rk : rockets) {
      if (!rk.on) continue;
      if (!rk.shell) war.guide(rk.p, rk.v, dt);
      gridlock_Projectile s{flightPoint(rk.p), flightPoint(rk.v), rk.t, 0, 0, crafts.mine, false};
      const auto path = bloodCall<grid_projectile_flight>(&s, true, dt);
      rk.t = s.elapsed;
      rk.v = flightVec(s.velocity);
      const vec3 d = flightVec(path.direction);
      float hitT = W.ray(rk.p, d, path.reach, true);
      hitT = std::min(hitT, carsRay(rk.p, d, hitT));
      int boat;
      hitT = crafts.ray(rk.p, d, hitT, &boat, path.skip);
      hitT = war.ray(rk.p, d, hitT, &boat);
      for (int i = 0; i < NPC_ALL; ++i) {
        if (!life.npc[i].on) continue;
        Zone z = MISS;
        const float distance = traceNpc(i, rk.p, d, hitT, z);
        if (distance < hitT) hitT = distance;
      }
      const vec3 nextP = flightVec(path.destination);
      const float floorY = std::max(terrainY(nextP.x, nextP.z), waterY(nextP.x, nextP.z));
      const auto heli = flightPoint(police.heli.p);
      const auto impact = bloodCall<grid_rocket_impact>(&s, &path, hitT, floorY, &heli, police.heli.on && !police.heli.down);
      if (impact.hit || war.near(rk.p) || impact.expired) {
        rk.on = false;
        detonate(flightVec(impact.position),1.f,!rk.shell);
        continue;
      }
      rk.p = nextP;
      fx.add(rk.p - d * .22f, -d * 3.f + r.dir() * .4f, .55f, .07f, .34f, {.82f, .80f, .76f}, .34f, Fx::FUME, -.3f, 1.1f, 32.f);
      fx.add(rk.p - d * .16f, -d * 5.f, .05f, .06f, .03f, {6.f, 3.2f, .8f}, .9f, Fx::SPARK, 0);
    }
  }
  void shoot(const vec3 *window = nullptr) {
    const bool smg = hero.weapon == WP_SMG;
    const bool mg = hero.weapon == WP_MG;
    const bool rpg = hero.weapon == WP_RPG;

    const bool rifle = hero.weapon == WP_RIFLE;
    const bool shot = hero.weapon == WP_SHOTGUN;
    const auto discharge = bloodCall<grid_discharge>(hero.weapon, hero.ammo[hero.weapon], fps.mag[hero.weapon]);
    hero.ammo[hero.weapon] = discharge.total;
    fps.mag[hero.weapon] = discharge.loaded;
    fireT = discharge.cooldown;
    holdT = discharge.hold;
    kick = discharge.kick;
    flashT = discharge.flash;
    const bool first = fps.active();
    const vec3 eye = first ? base() + fps.rel : vec3{};
    const vec3 barrel = first ? fps.muzzle : window ? vec3{} : muzzle();
    float length = 0, clearance = 0;
    if (first) {
      const vec3 q = barrel - eye;
      length = len(q);
      if (length >= .05f && length <= 1.5f) {
        const vec3 ray = q / length;
        clearance = carsRay(eye, ray, W.ray(eye, ray, length + .05f, true));
      }
    }
    const gridlock_ShotFrame frame{
        walkPoint(barrel), walkPoint(eye), walkPoint(window ? *window : vec3{}),
        walkPoint(aimAt), walkPoint(aimDir), walkPoint(hv), walkPoint(hero.v),
        length, clearance, aimW, fps.bloom, hero.weapon, first, window != nullptr, ground, sneaking};
    gridlock_Rng random{r.s};
    const auto path = bloodCall<grid_shot_path>(&frame, &random);
    r.s = random.s;
    const vec3 m = walkVec(path.origin), d = walkVec(path.direction);
    if (rpg) {
      snd.play(SX_LAUNCH, .94f);
      fx.burst(m - d * .85f, -d * 5.f, 10, 1.4f, {.72f, .70f, .66f}, .30f, .24f, Fx::FUME, -.25f, .9f);  // backblast
    } else if (mg) {
      snd.play(SX_RIFLE, .92f, 0, r.r(.72f, .79f));
      snd.play(SX_SMG, .45f, 0, r.r(.82f, .90f));
    } else {
      snd.play(shot ? SX_SHOTGUN : rifle ? SX_RIFLE : smg ? SX_SMG : SX_SHOT, rifle || shot ? 1.f : .8f, 0, r.r(.96f, 1.04f));
    }
    if (first){
      // A low ceiling changes the early part of the sound. Long outdoor
      // echoes remain in the six existing wall taps of the sound mixer.
      vec3 ear=base()+fps.rel;
      float roof=W.ray(ear,{0,1,0},5.f,true);
      if(roof<4.8f){
        float enclosed=1-smooth(1.7f,4.8f,roof);
        snd.play(SX_ROOM_HIT,(smg?.17f:mg?.28f:.31f)*enclosed,0,rifle||mg?.78f:1.f);
      }
      fps.fired(smg, aimW, r);
    }
    else if (smg && !window && hero.mode==PM_FOOT && longHold.weapon==WP_SMG && len(Life::lifeVec(longHold.axis))>.5f) {
      const auto x=aimedGrip(sk,false,Life::lifeVec(longHold.axis));
      fx.flash(xform(x,Player::barrel(WP_SMG)),Life::lifeVec(longHold.axis),true);
      shoulderCase(x);
    } else fx.flash(m, d);
    gEvents.push(EV_SHOT, m, rpg ? 2.f : 1.f, -1, 0);
    if (!first) shake = std::max(shake, rpg ? .32f : mg ? .08f : smg ? .078f : .09f);
    rumble(rpg || rifle || shot ? 1.f : mg ? .65f : smg ? .35f : .7f, rpg || rifle ? .9f : mg ? .7f : smg ? .5f : .6f, rpg ? .28f : rifle || shot ? .20f : mg ? .08f : smg ? .05f : .10f);
    if (rpg) {
      for (auto &rk : rockets)
        if (!rk.on) {
          rk = {true, walkVec(path.launch), walkVec(path.velocity), 0.f};
          break;
        }
      return;
    }
    if (shot) {  // nine pellets, evenly over the cone
      pellet = 1;
      nPeppered = 0;
      const float turn = r.r(0, TAU);
      for (int i = 0; i < 9; i++, pellet++) {
        const auto ray = bloodCall<grid_pellet_direction>(&path.direction, &path.cone_side, &path.cone_up,
                                                         path.cone_width, turn, i, r.f());
        bullet(m, walkVec(ray), path.reach, path.damage, 0, -1);
      }
      pellet = 0;
      return;
    }
    if (rifle && !window) {
      fps.round=bloodCall<grid_quarry_launch>(&path,&fps.dial);
      return;
    }
    bullet(m, d, path.reach, path.damage, DR_PLAYER, -1, path.pierces, first && !window ? hero.weapon : WP_FISTS);
  }

  // What a bullet of his finds on a car besides sheet metal: a tyre, or the tank behind the back wheels, which does not take many.
  void softSpot(int i, vec3 at, vec3 d) {
    Vehicle &c = cars.v[i];
    const VehSpec &s = c.s();
    if (s.cls != VC_CAR || c.wrecked) return;
    for (int w = 0; w < 4; w++) {
      const vec3 h = c.at(wheelHub(c.kind, w, .4f, nullptr)) - at;
      if (len(h - d * clampf(dot(h, d), 0, .5f)) < s.wheelR * .95f) {
        police.puncture(i, w);
        return;
      }
    }
    const vec3 l = c.local(at);
    if (l.x > s.axR - s.wheelR * .8f || l.y > s.cy + .12f) return;
    c.health = std::max(0.f, c.health - .28f);
    fx.sparks(at, d * -5.f, 14);
    fx.fire(at, d * -1.f + vec3{0, 1.2f, 0}, .5f, .5f);
    if (c.health <= 0) c.fireT = std::max(c.fireT, 4.6f);
  }

  static VehS carSnap(const Vehicle &c) {  // as much of a car as its driver's pose needs
    VehS o;
    o.p = c.p, o.q = c.q, o.steer = c.steer, o.kind = (int16_t)c.kind, o.dent = (int16_t)c.dent, o.gen = c.gen;
    o.driver = (int8_t)c.driver, o.corpse = (int8_t)c.corpse, o.wound = c.wound;
    return o;
  }
  // The driver is dead. In a car he sinks onto the wheel and it rolls on until something stops it; off two wheels he falls.
  void slay(Vehicle &c, vec3 d, bool alive = false) {  // alive: shot off his motorcycle, but not dead
    const int who = c.driver;
    const Look look_ = crewOf(c);
    if (c.s().cls == VC_CAR) {
      c.corpse = who;
      c.in = VehCtl();
      c.in.steer = c.gen & 1 ? .22f : -.22f;
      if (c.gen & 2) c.stuck = r.r(2.f, 5.f);  // on the horn
      if (c.mode == VM_RAIL) c.mode = VM_SIM;
    } else {
      const Skel k = riderSkel(bikeSnap(c), look_, 0);
      const int i = life.eject(c.p, c.yaw(), look_, &k, c.v + d * 1.5f, c.id, false);
      if (i >= 0) life.npc[i].car = -1, life.npc[i].say = nullptr, life.takeAlong(i, c);
      if (i >= 0 && !alive) life.npc[i].hp = 0;
    }
    c.driver = DR_NONE;
    c.stolen = true;
  }
  void bleedInCars(float dt) {
    for (Vehicle &c : cars.v) {
      if (!c.on || c.bleed <= 0 || c.driver <= 0) continue;
      const auto loss = bloodCall<grid_driver_loss>(c.blood, c.bleed, dt, c.shotAt, gTime);
      c.blood = loss.level;
      if (loss.volume > 0) {
        const vec3 at_ = c.at(c.s().seat + vec3{0, .75f, 0});
        noiseAt(loss.critical ? SX_DYING : SX_MOAN, at_, loss.volume, voiceOf(crewOf(c), c.gen));
      }
      if (!loss.collapsed) continue;
      if (loss.confirm) gBledOut++;
      slay(c, c.fwd());  // he loses consciousness over the wheel, and does not wake again
    }
  }
  // One bullet from anybody's gun. by is a DriverKind (0 the player), self the pedestrian who fired it, or -1. Returns how far it went.
  // Goes past people on the shooter's own side, who know to keep out of the line of fire.
  static bool lastOfThem(int i) {  // the last of at least two gangsters around here
    if (i < NPC_N || police.a[i - NPC_N].role != AR_THUG) return false;
    int fallen = 0;
    for (auto &n : police.a)
      if (n.on && n.role == AR_THUG && len(n.p - hero.p) < 60) {
        if (!n.out && n.hostile) return false;
        fallen += n.out;
      }
    return fallen > 1;
  }
  static Ragdoll *bodyOf(int i) {
    if(i<NPC_N) {
      int id=life.npc[i].rag;
      return id>=0 && id<RAG_N ? &life.rag[id] : nullptr;
    }
    int id=police.a[i-NPC_N].rag;
    return id>=0 && id<RAG_ALL-RAG_N ? &police.rag[id] : nullptr;
  }
  static vec3 face_(vec3 o, vec3 d, float t) {  // the side of the thing a ray has met after t
    // the side it hit: two more feelers next to the first
    const vec3 at = o + d * t, a = norm(cross(d, fabsf(d.y) < .9f ? vec3{0, 1, 0} : vec3{1, 0, 0})), b = cross(a, d);
    auto feel = [&](vec3 q) { return o + q + d * std::min(W.ray(o + q, d, t + .4f, true), t + .4f); };
    vec3 n = norm(cross(feel(a * .03f) - at, feel(b * .03f) - at));
    if (!(len(n) > .5f) || fabsf(dot(n, d)) < .02f) n = d * -1.f;
    if (dot(n, d) > 0) n = n * -1.f;
    return n;
  }
  // A bullet in a wall, the ground or anything else that stands still: dust, chips and splinters of the right kind, a hole, and the sound a moment later.
  void struck_(vec3 o, vec3 d, float t, int sol, bool mine, float flown=0, bool flight=false) {
    const vec3 at = o + d * t;
    const bool water = waterY(at.x, at.z) > at.y - .05f && terrainY(at.x, at.z) < at.y - .2f;
    const int sf = water ? SF_WATER : sol >= 0 ? W.sol[sol].surf : at.y < terrainY(at.x, at.z) + .06f ? SF_ASPHALT : SF_BRICK;
    const auto q=bloodCall<grid_world_impact>(sf,sol>=0,flown+t,pitInfantry(),gSmallBlock.load(),gEnv.wet);
    const vec3 n = q.earth ? terrainN(at.x,at.z) : face_(o,d,t);
    const vec3 out = norm(n + d * -.35f);
    auto dust = [&](vec3 c, int k, float size, float a_) { fx.burst(at + n * .03f, out * 1.3f, k, .7f, c, .40f, size, Fx::VAPOUR, .2f, a_); };
    auto chips = [&](vec3 c, int k) { fx.burst(at + n * .02f, out * 2.4f, k, 1.5f, c, 1, .010f, Fx::DROP, 9.8f, 1); };
    float pitch = r.r(.9f, 1.3f), vol = .26f;
    int snd_ = SX_RICO;
    if (q.on) {
      const vec3 tint=rgb(q.tint);
      const vec3 v=out*q.speed+vec3{0,q.lift,0};
      fx.burst(at+n*q.dust_offset,v*q.dust_speed,q.dust,q.dust_spread,tint,q.dust_life,q.dust_size,Fx::VAPOUR,q.dust_fall,q.life);
      fx.burst(at+n*q.grit_offset,v,q.pieces,q.spread,tint*q.grit_shade,q.grit_life,q.radius,Fx::DROP,q.grit_fall,q.grit_alpha);
      if(q.sparks) fx.burst(at+n*q.spark_offset,n*q.spark_out-d*q.spark_back,q.sparks,q.spark_spread,
                            __builtin_bit_cast(vec3,q.ember),1.f,q.spark_radius,Fx::SPARK,q.spark_gravity,q.spark_life);
      if(q.thud) snd_=SX_THUD,pitch=r.r(q.pitch_low,q.pitch_high);
    } else switch (sf) {
      case SF_METAL:
        fx.sparks(at, n * 3.f + d * -1.5f, 11);
        vol = .34f;
        break;
      case SF_WOOD:
        dust({.42f, .32f, .22f}, 4, .05f, .5f);
        chips({.50f, .35f, .20f}, 7);
        snd_ = SX_THUD, pitch = r.r(1.3f, 1.6f);
        break;
      case SF_GRASS:
      case SF_DIRT:
        dust({.30f, .23f, .15f}, 7, .07f, .7f);
        chips({.16f, .12f, .07f}, 8);
        snd_ = SX_THUD, pitch = r.r(.8f, 1.f);
        break;
      case SF_WATER:
        fx.burst(at + vec3{0, .03f, 0}, {0, 3.4f, 0}, 12, .8f, {.55f, .62f, .68f}, .6f, .016f, Fx::DROP, 9.8f, .8f);
        fx.foam(at, .25f, .5f);
        snd_ = SX_THUD, pitch = r.r(1.5f, 1.8f);
        break;
      case SF_BRICK:
        dust({.50f, .36f, .30f}, 6, .07f, .6f);
        chips({.38f, .17f, .12f}, 7);
        break;
      default:
        dust({.62f, .60f, .56f}, 6, .07f, .6f);
        chips({.45f, .44f, .42f}, 6);
        if (r.f() < .35f) fx.sparks(at, n * 2.f, 3);
    }
    pocks.add(at + n * .004f, n, sf, q.earth);
    if (mine)
      fps.sound(snd_, at, vol, pitch, flown+t,flight);
    else
      noiseAt(snd_, at, vol, pitch);
  }
  // What a rifle bullet has left behind it: how thick the thing at distance t is, or 0 when it stops there. Car doors, wood and thin sheet let it out again.
  static float thick(vec3 o, vec3 d, float t, int sol, int car) {
    const float most = car >= 0 ? 2.4f : .34f;
    if (car < 0 && (sol < 0 || (!W.sol[sol].thin && W.sol[sol].surf != SF_WOOD))) return 0;
    const vec3 e = o + d * (t + most);
    int c = -1;
    const float back = car >= 0 ? carsRay(e, d * -1.f, most, &c) : W.ray(e, d * -1.f, most, true);
    return (car >= 0 && c != car) || back < .02f || back > most - .001f ? 0 : most - back + .02f;
  }
  int pellet = 0, nPeppered = 0, peppered[9];  // which one of a load of shot this is, from 1; 0: a bullet. And whom this load has struck already
  bool firstOf(int who) {  // one load is one event, one sound and one splash for everybody it strikes
    if (!pellet) return true;
    for (int i = 0; i < nPeppered; i++) if (peppered[i] == who) return false;
    if (nPeppered < 9) peppered[nPeppered++] = who;
    return true;
  }
  float bullet(vec3 o, vec3 d, float range, float dmg, int by, int self, bool pierces = false, int fpsWeapon = WP_FISTS,
               gridlock_QuarryRound *flight=nullptr, float flown=0) {
    int sol = -1, car = -1, npc = -1;
    Zone part=MISS;
    float t = W.ray(o, d, range, true, &sol);  // first what it hits, then whether the land is in front of it
    if (const float land = W.sight(o, d, t, true); land < t - (flight?0.f:.01f)) t = land, sol = -1;
    if (by == DR_PLAYER && police.struck(o, d, t, dmg)) {
      if (flight) bloodCall<grid_quarry_stop>(flight,-1.f,false);
      return t;
    }
    int c = -1, boat = -1;
    float u = carsRay(o, d, t, &c, by == DR_PLAYER && hero.mode == PM_CAR ? hero.veh : -1);
    if (c >= 0) {
      t = u;
      car = c;
    }
    t = crafts.ray(o, d, t, &boat, by == DR_PLAYER ? crafts.mine : -1);
    if (boat >= 0) car = -1;
    const int side = self >= NPC_N ? police.a[self - NPC_N].team : 0;
    int iron = -1;
    t = war.ray(o, d, t, &iron);
    if (iron >= 0) car = boat = -1;
    // Whoever is at the controls: through the glass of a car, or in the open on two wheels.
    int crew = -1;
    float through = 1;
    for (auto &v : cars.v) {
      if (!v.on || (v.driver <= 0 && v.corpse < 0)) continue;
      const vec3 e = v.p + vec3{0, .6f, 0} - o;
      const float al = dot(e, d), R = v.s().half.x + 1.f;
      if (al < -R || al > t + R || dot(e, e) - al * al > R * R) continue;
      const bool shell = v.s().cls == VC_CAR;
      if (shell && v.id != car) continue;  // the body of the car is always met first
      Zone hit = MISS;
      const float far_ = shell ? t + 2.4f : t, s = traceBody(shell ? driverSkel(carSnap(v)) : riderSkel(bikeSnap(v), crewOf(v), 0), o, d, far_, hit);
      if (hit == MISS || s >= far_) continue;
      through = shell && v.local(o + d * t).y < v.s().cy + .12f ? .55f : 1.f;
      crew = v.id;
      part = hit;
      t = s;
    }
    for (int i = 0; i < NPC_ALL; i++)
      if (life.npc[i].on && i != self && !(i >= NPC_N && (by == DR_COP || by == DR_GANG) && (side ? police.a[i - NPC_N].team == side : (police.a[i - NPC_N].role == AR_THUG) == (by == DR_GANG)))) {
        Zone hit=MISS;
        float s=traceNpc(i,o,d,t,hit);
        if (s < t) {
          part=hit;
          t = s;
          npc = i;
          car = crew = boat = iron = -1;
        }
      }
    bool me = by != 0 && side != 1 && hero.mode != PM_CAR && personRay(o,d,hero.p, hero.mode == PM_RAGDOLL ? .5f : 1.8f) < t;
    if (me) {
      t = personRay(o,d,hero.p, 1.8f);
      if (t > 1e8f) t = 1;
      const auto frame=balanceFrame();
      hero.hurt(dmg * .3f);
      const auto pose=__builtin_bit_cast(gridlock_PedSkeleton,sk);
      const auto root=Life::pedVec(hero.p), origin=Life::pedVec(o), dir=Life::pedVec(d);
      const auto strike=bloodCall<grid_balance_player_hit>(&balance,&frame,&pose,&root,&origin,&dir,t,dmg,hero.inTank,hero.dead);
      if (strike.launch>0) {
        thrown(hero.v*strike.launch);
        rag.pierce(Life::lifeVec(strike.point),Life::lifeVec(strike.impulse),DT,0,true);
      }
      shake = std::max(shake, .25f);
    }
    if (pitInfantry() && side==2 && !hero.dead) {
      const auto rel=__builtin_bit_cast(gridlock_DynamicsVec,o-camEye);
      const auto ray=__builtin_bit_cast(gridlock_DynamicsVec,d);
      const auto cue=bloodCall<grid_quarry_pass>(&war.incoming,&rel,&ray,t,atan2f(aimDir.z,aimDir.x),me);
      if (cue.volume>0) snd.play(cue.hit?SX_IMPACT:SX_WHOOSH,cue.volume,cue.pan,cue.pitch);
    }
    if (by==DR_PLAYER) {
      // Keep the muzzle exclusion on the first step only.
      const float back=flight ? std::min(flown,1.6f) : 0;
      if (pitInfantry()) war.passingShot(o-d*back,d,t+back,npc);
      else for (int k=0;k<LAW_N;k++) if (NPC_N+k!=npc) police.a[k].nearMiss(o-d*back,d,t+back);
    }
    vec3 at = o + d * t;
    const float distance=flown+t;
    if (flight) {
      if (t>=range) {
        if (gBlock) blockThrough(o,d,range,dmg*bloodCall<grid_shot_retention>(fpsWeapon,distance));
        return range;
      }
      bloodCall<grid_quarry_stop>(flight,-1.f,false);
    }
    float L = std::max(1.f, t);
    if (pellet) dmg = bloodCall<grid_pellet_damage>(dmg, t);
    const float retention = fpsWeapon >= WP_PISTOL ? bloodCall<grid_shot_retention>(fpsWeapon, distance) : 1.f;
    dmg *= retention;
    if (!flight) fx.add(o + d * .6f, d * 260, std::min(L / 260, .3f), .0045f, .003f, {8, 6, 3}, .9f, Fx::SPARK, 0);
    if (me) return t;
    if (iron >= 0) return war.shot(iron, at, d, dmg, by == DR_PLAYER), t;
    if (gBlock) blockThrough(o, d, t, dmg);
    if (gBlock && sol >= 0 && car < 0 && npc < 0 && crew < 0 && boat < 0) blockShot(sol, at, d, dmg);
    if (boat >= 0) {
      crafts.hurt(boat, dmg * .16f);
      if (boat == crafts.mine) hero.hurt(dmg * .05f), shake = std::max(shake, .12f);
      fx.sparks(at, d * -3, 7);
      if (by == DR_PLAYER) fps.hit(false, false);
      fps.sound(SX_RICO, at, .35f, r.r(.9f, 1.2f), by == DR_PLAYER ? t : 0);
      return t;
    }
    if (npc >= 0) {
      const bool down=bodyOf(npc)!=nullptr;
      auto &target = life.npc[npc];
      const bool civilian = npc < NPC_N;
      const vec3 offset = at - target.p;
      float projected = 0;
      if (part == MISS) {
        const vec3 f = yawDir(civilian ? target.yaw : police.a[npc-NPC_N].yaw);
        const vec3 ray = norm(flat(d));
        projected = dot(offset - ray * dot(offset,ray), vec3{-f.z,0,f.x});
      }
      const auto pose = bloodCall<grid_reaction_pose>(part, offset.y, projected, down, civilian);
      const int zone = pose.zone, side = pose.side;
      const bool leg = zone == LEFT_LEG || zone == RIGHT_LEG;
      const bool arm = zone == LEFT_ARM || zone == RIGHT_ARM;
      const bool head = zone == HEAD;
      if (pose.limp > 0) {
        if (civilian) target.legSide = side, target.limp = pose.limp;
        else police.a[npc-NPC_N].limpT = pose.limp;
      }
      if (pose.guard > 0) target.armSide = side, target.guarding = pose.guard;
      // What it does to him depends on where, with what, and what is left of him.
      const float energy = calibre(dmg, pierces, pellet) * retention;
      const Look &build = npc < NPC_N ? target.look : police.a[npc - NPC_N].look;
      float &blood = npc < NPC_N ? target.blood : police.a[npc - NPC_N].blood, &bleeds = npc < NPC_N ? target.bleed : police.a[npc - NPC_N].bleed;
      const float left = npc < NPC_N ? target.hp : police.a[npc - NPC_N].hp;
      if (part == MISS) struckPose = walkSkel(target.p, npc < NPC_N ? target.yaw : police.a[npc - NPC_N].yaw, 0, 0, 0, 0, false, build, target.id);
      Hurt w = woundOf(struckPose, zone, at, d, energy, build, left, blood, r.f(), r.f());
#ifdef GAME_TEST
      if (by==DR_PLAYER) hitPerson=npc, hitZone=zone, hitStanding=!down, hitStaggered=false;
#endif
      if (!civilian) {
        const auto &actor=police.a[npc-NPC_N];
        const auto injury=bloodCall<grid_street_wound>(zone==CORE,actor.role==AR_THUG && !actor.team,
                                                       down,left,energy,w.shock,w.dead,w.down);
        w.dead=injury.dead;
        w.down=injury.down;
      }
      if (npc >= NPC_N && police.a[npc - NPC_N].role == AR_SWAT && zone == CORE && energy < 2) w.bleed = 0, w.shock *= .5f, w.dead = w.down = false;  // the vest holds
      if (npc >= NPC_N && police.a[npc - NPC_N].team && pitInfantry()) {
        const auto q = bloodCall<grid_quarry_wound>(zone == CORE, down, left, energy, w.shock, w.bleed, w.dead, w.down);
        w.shock = q.shock, w.bleed = q.bleed, w.dead = q.dead, w.down = q.down;
      }
      dmg = w.dead ? left + 1 : std::min(w.shock, std::max(0.f, left - (arm || leg ? .2f : .06f)));  // shock alone kills nobody
      if (npc >= NPC_N && w.region >= RG_SHOULDER && w.region <= RG_HAND && r.f() < (w.region >= RG_ELBOW ? .85f : .45f)) police.disarm(npc - NPC_N, d);  // he cannot hold it any more
      Ragdoll::cue = HARM[w.region].manner, Ragdoll::cueJ = w.joint;
      Ragdoll::cueBone = w.all & (1ull << RG_PELVIS | 1ull << RG_HIP | 1ull << RG_THIGH_BONE | 1ull << RG_KNEE | 1ull << RG_SHIN_BONE | 1ull << RG_ANKLE);
      const bool lead = firstOf(npc);
      const gridlock_ShotContact contact{
          walkPoint(d), energy, distance, zone, civilian, !civilian && police.a[npc-NPC_N].role == AR_SWAT,
          down, bool(w.down), bool(w.dead), pellet != 0, lead};
      const auto response = bloodCall<grid_shot_response>(&contact);
      const vec3 dv = walkVec(response.velocity);
      const float shotPush = response.push;
      const float bleedAdd = w.dead ? 0.f : w.bleed;
      if (npc >= NPC_N) bleeds = std::min(.30f, bleeds + bleedAdd);
      auto lives=[&]{ return (npc<NPC_N ? target.hp>0 : !police.a[npc-NPC_N].out); };
      if (by == DR_PLAYER) gMine[(npc < NPC_N ? target.id : police.a[npc - NPC_N].id) & 1023] = gTime;
      const bool was=lives();
      const int reserves=war.left[2];
      life.hit(npc,at,dv,dmg,true,bleedAdd,shotPush,zone,part!=MISS ? &struckPose : nullptr);
      Ragdoll::cue = -1;
      Ragdoll *body=bodyOf(npc);
      const bool headshot = part == HEAD;
      if (lead) fx.wound(at,d,!down && body);
      if (lead && !down && fx.bloodOn) {
        const float wall=W.ray(at,d,3.8f,true);
        int panel=-1;
        const float w=carsRay(at,d,wall,&panel);
        if (panel>=0) {
          const auto &v=cars.v[panel];
          const auto pose=CarQueryCatalog::pose(v);
          const auto hit=Life::pedVec(at+d*w);
          const auto mark=bloodCall<grid_panel_mark>(&pose,CarQueryCatalog::models()+v.kind,
              CarQueryCatalog::lines(),VK_N,&hit,w);
          const auto p=Life::lifeVec(mark.at);
          if(mark.radius>0) fx.splash(p+latticeAt(v.s(),v.d,p),Life::lifeVec(mark.normal),mark.radius,panel,v.kind);
        } else if (w>.05f && w<2.79f && W.sight(at,d,w,true)>w-.05f)
          fx.splash(at+d*w,face_(at,d,w),(pierces || pellet ? .30f : headshot ? .24f : .15f)*(1-.22f*w));
      }
      if (fx.bloodOn) gBodies.shot(life.npc[npc].id, at, d);
      if (fx.bloodOn && ((pellet && t < 3.5f && !gBodies.severedMask(life.npc[npc].id)) || (lead && pierces && distance < 3.0f && !lives()))) {
        const uint8_t bit = headshot ? Bodies::SEV_HEAD : leg ? (side < 0 ? Bodies::SEV_LEG_L : Bodies::SEV_LEG_R) : arm ? (side < 0 ? Bodies::SEV_ARM_L : Bodies::SEV_ARM_R) : 0;
        if (bit) {
          tear(npc, bit, d * (pellet ? 5.5f : 4.f));
          fx.wound(at, d, true);
          fx.wound(at, norm(d + r.dir() * .35f), true);
          fx.stain(at, .34f, .90f);
        }
      }
      if (lead) gEvents.push(EV_PED_HIT, at, 6, npc, by);
      if (headshot && lead) by == DR_PLAYER ? fps.sound(SX_BONE, at, .6f, r.r(.94f, 1.06f), distance,flight!=nullptr) : noiseAt(SX_BONE, at, .5f, 1);
      if (by == DR_PLAYER) {
        const bool killed = was && !lives();
        if (was) fps.hit(head, killed);
        if (pitInfantry() && !civilian)
          bloodCall<grid_quarry_receipt>(&war.incoming.receipt,police.a[npc-NPC_N].team,killed,reserves,war.left[2]);
        if (killed && gPace.film && fps.active() && ((pierces && headshot) || lastOfThem(npc))) gPace.slow = .45f;
        if (lead) fps.sound(SX_IMPACT, at, down ? .42f : .73f, .92f + .12f * fabsf(sinf(gTime * 33)), distance,flight!=nullptr);
      } else
        noiseAt(SX_IMPACT,at,down?.42f:.73f,.92f+.12f*fabsf(sinf(gTime*33)));
    } else if (crew >= 0) {
      Vehicle &v = cars.v[crew];
      const bool shell = v.s().cls == VC_CAR, dead = v.corpse >= 0;
      if (shell) cars.hurt(crew, o + d * u, d, dmg * .05f, by);
      const float energy = calibre(dmg, pierces, pellet) * retention * lerp(.55f, 1.f, through);
      Hurt w = woundOf(shell ? driverSkel(carSnap(v)) : riderSkel(bikeSnap(v), crewOf(v), 0), part == MISS ? CORE : part, at, d, energy, crewOf(v), v.crew, v.blood, r.f(), r.f());
      gridlock_DriverImpact reaction{};
      if (!dead) {
        reaction = bloodCall<grid_driver_impact>(v.crew, v.bleed, v.shotAt, gTime, w.shock, w.bleed,
                                                 w.dead, w.down, v.mode == VM_RAIL, shell, by == DR_PLAYER);
        v.crew = reaction.health;
        v.bleed = reaction.bleed;
        v.wound = (int8_t)w.joint;
        v.shotAt = reaction.shot_at;
        if (reaction.release) v.mode = VM_SIM;
      }
      fx.wound(at, d, false);
      if (reaction.confirm) fps.hit(part == HEAD, reaction.killed);
      if (!dead) {
        gEvents.push(EV_PED_HIT, at, 6, -1, by);
        if (by == DR_PLAYER) police.crime(v.driver == DR_COP ? .6f : .8f, v.driver == DR_COP ? 3 : 2, at, v.driver == DR_COP);
        if (reaction.killed || reaction.eject) slay(v, d, reaction.eject);
      }
      fps.sound(SX_IMPACT, at, .6f, r.r(.9f, 1.05f), by == DR_PLAYER ? t : 0);
    } else if (car >= 0) {
      cars.hurt(car, at, d, dmg * .09f, by);
      if (by == 0) softSpot(car, at, d);
      fx.sparks(at, d * -3, 7);
      if (by == DR_PLAYER) fps.hit(false, false);
      fps.sound(SX_RICO, at, .35f, r.r(.9f, 1.2f), by == DR_PLAYER ? t : 0);
      if (const float q = pierces ? thick(o, d, t, -1, car) : 0; q > 0 && range > t+q) bullet(o + d * (t + q), d, range - t - q, dmg * .55f, by, self);
    } else if (flight || t < range - .1f) {
      auto throughFace=[&](float thickness,bool wood) {
        const float rest=range-t-thickness;
        bloodCall<grid_quarry_stop>(flight,std::max(0.f,-rest),wood);
        if (rest>0) bullet(at+d*thickness,d,rest,flight->damage,by,self,flight->pierce,fpsWeapon,flight,distance+thickness);
      };
      if (const float on = gStruck && sol >= 0 ? gStruck(sol, at, d, dmg) : 0; on > 0) {
        if (flight) throughFace(on,false);
        else if (range - t > on) bullet(at + d * on, d, range - t - on, dmg * .8f, by, self, pierces);
        return t;
      }
      if (sol >= 0 && W.sol[sol].prop >= 0 && W.props[W.sol[sol].prop].kind == PR_HGLASS) topple(W.sol[sol].prop, at, d * -1.f, 3, d * 2.f, by);
      struck_(o, d, t, sol, by == DR_PLAYER,flown,flight!=nullptr);
      if (const float q = pierces ? thick(o, d, t, sol, -1) : 0; q > 0) {
        if (flight) throughFace(q,true);
        else bullet(o + d * (t + q), d, range - t - q, dmg * .7f, by, self);
      }
    }
    return t;
  }

  // ---- getting in and out ----
  vec3 stallP;
  float stallT = 0;
  bool sprinting = false;
  bool swapped = false;  // where he last made headway on his way to a door
  static bool twoWheels(const Vehicle &c) { return c.s().cls != VC_CAR; }
  float homeSide(const Vehicle &c) const { return c.s().door.z < 0 ? -1.f : 1.f; }
  vec3 doorLocal(const Vehicle &c, float sd) const {
    const VehSpec &s = c.s();
    return twoWheels(c) ? vec3{s.seat.x + .05f, 0, sd * (s.half.z * .5f + .42f)} : vec3{s.door.x - .42f, 0, sd * (s.half.z + .34f)};
  }
  vec3 doorSpot(const Vehicle &c, float sd) const {
    vec3 p = c.at(doorLocal(c, sd));
    p.y = floorAt(p, c.p.y + .75f);
    return p;
  }
  int canEnter() const {
    if (gInside >= 0) return -1;
    auto vec = [](vec3 p) -> gridlock_DynamicsVec { return {p.x, p.y, p.z}; };
    gridlock_EntryCandidate nearby[VEH_MAX];
    int count = 0;
    for (const auto &c : cars.v) {
      if (!carNear(c, hero.p, 4)) continue;
      const vec3 l = c.local(hero.p + vec3{0, .5f, 0}), h = c.s().half;
      const vec3 edge = c.at({clampf(l.x, -h.x, h.x), 0, clampf(l.z, -h.z, h.z)});
      nearby[count++] = {vec(l), vec(h), vec(flat(edge - hero.p)), vec(flat(c.p - hero.p)),
                          c.s().cy, c.up().y, len(c.v), c.id, twoWheels(c), c.wrecked, c.driver > 0, c.kind == VK_BUS};
    }
    if (!count) return -1;
    const auto aim = vec(yawDir(hero.yaw) + flat(hero.look) * .5f);
    return bloodCall<grid_entry_choose>(&aim, nearby, count);
  }
  void beginEnter(int i) {
    Vehicle &c = cars.v[i];
    const float h = homeSide(c);
    const vec3 a = doorSpot(c, h), b = doorSpot(c, -h);
    const bool fa = roomAt(a, i), fb = roomAt(b, i);
    const auto start = bloodCall<grid_entry_begin>(h, len(a - hero.p), len(b - hero.p), len(flat(a - hero.p)),
                                                  fa, fb, twoWheels(c), c.driver > 0, c.mode == VM_SIM);
    side = start.side;
    swapped = false;
    target = i;
    stage = (Stage)start.stage;
    stT = 0;
    sitD = start.duration;
    mode(PM_ENTER);
    act = A_MOVE;
    aiming = false;
    aimW = 0;
    blend(.12f);
    if (stage == S_IN) {
      st0 = hero.p;
      snd.play(SX_DOOR, .6f);
    }
    oldMode = c.mode;
    if (start.hold) {
      if (start.brake) c.mode = VM_SIM;
      c.in = VehCtl();
      c.in.brk = start.brake ? 1.f : 0.f;
      c.in.hand = true;
    }
  }
  void stopEnter() {
    if (target >= 0) {
      Vehicle &c = cars.v[target];
      c.door = 0;
      if (bloodCall<grid_entry_restore>(c.driver, oldMode == VM_RAIL, c.lane, (int)stage)) c.mode = oldMode;
    }
    target = -1;
  }
  void giveUp() {
    ignoreCar = target;
    ignoreT = .3f;
    stopEnter();
    mode(PM_FOOT);
    act = A_MOVE;
    ground = true;
    vy = 0;
    blend(.18f);
    float g = floorAt(hero.p, hero.p.y + .5f);
    if (g < hero.p.y - .3f)
      fall();
    else
      hero.p.y = g;
  }
  // Out of the seat over the wheel, the legs trailing. Launched sitting, his feet would swing down to the road and stand him up.
  static Skel headFirst(Skel k, vec3 right) {
    const quat up = qaxis(right, -1.05f), back = qaxis(right, -2.5f);
    const Skel o = k;
    for (int i = 0; i < J_N; i++) {
      const int hip = i == J_KNL || i == J_ANL || i == J_TOEL || i == J_SOL ? J_HIPL : i == J_KNR || i == J_ANR || i == J_TOER || i == J_SOR ? J_HIPR : -1;
      k.j[i] = hip < 0 ? o.j[0] + qrot(up, o.j[i] - o.j[0]) : o.j[0] + qrot(up, o.j[hip] - o.j[0]) + qrot(back, o.j[i] - o.j[hip]);
    }
    return k;
  }
  Skel seated(const Vehicle &c, const Look &look) const {
    VehS o;
    o.p = c.p;
    o.q = c.q;
    o.kind = (int16_t)c.kind;
    o.steer = c.steer;
    o.lean = c.lean;
    o.driver = 0;
    o.spinF = c.spin[0];
    o.spinR = c.spin[2];
    return riderSkel(o, look, 0);
  }
  static PoseKey mirrored(PoseKey k) {
    for (int i = 0; i < 4; i++) std::swap(k.v[KP_LX + i], k.v[KP_RX + i]);
    for (int i = 0; i < 3; i++) std::swap(k.v[KP_AX + i], k.v[KP_BX + i]);
    for (int i : {(int)KP_SIDE, (int)KP_HTW, (int)KP_STW}) k.v[i] = -k.v[i];
    return k;
  }
  void entering(const Input &in, float dt) {
    static_assert(S_WALK == 0 && S_SMASH == 1 && S_OPEN == 2 && S_PULL == 3 && S_IN == 4 && S_OUT == 5);
    enum { Approach, AbortEntry, Stalled, LeaveVehicle, Align, Sit };
    if (target < 0 || !cars.v[target].on || len(cars.v[target].p - hero.p) > 14) {
      target = -1;
      giveUp();
      return;
    }
    Vehicle &c = cars.v[target];
    const bool two = twoWheels(c), occ = c.driver > 0 || c.corpse >= 0;
    const vec3 dl = doorLocal(c, side), sp = doorSpot(c, side), half = c.s().half;
    const bool cancel = in.hit[K_ENTER] || in.hit[K_UP] || in.hit[K_DOWN] || in.hit[K_LEFT] || in.hit[K_RIGHT] || in.hit[K_OLLIE];
    gridlock_EntryFrame frame{};
    frame.stage = (int)stage;
    frame.elapsed = stT;
    frame.dt = dt;
    frame.duration = sitD;
    frame.side = side;
    frame.home = homeSide(c);
    frame.speed = len(c.v);
    frame.two = two;
    frame.occupied = occ;
    frame.locked = c.locked;
    frame.parked = c.mode == VM_PARKED;
    frame.cancel = cancel;
    frame.swapped = swapped;
    vec3 here;
    if (stage == S_WALK) {
      here = c.local(hero.p);
      const auto l = c.local(hero.p + vec3{0, .2f, 0});
      frame.distance = len(flat(c.p - hero.p));
      frame.door_distance = len(flat(sp - hero.p));
      frame.progress = len(here - stallP);
      frame.last_move = stallT;
      frame.x = l.x;
      frame.z = l.z;
      frame.door_x = dl.x;
      frame.door_z = dl.z;
      frame.half_x = half.x;
      frame.half_z = half.z;
    } else if (stage == S_IN && two) frame.up = c.up().y;
    const auto plan = bloodCall<grid_entry_step>(&frame);
    stT = plan.elapsed;
    hero.v = c.v;
    if (plan.action == AbortEntry) {
      giveUp();
      return;
    }
    if (plan.brake) {
      c.in.brk = 1;
      c.in.hand = true;
    }
    if (plan.action == Stalled) {
      stT = 0;
      if (plan.try_other && roomAt(doorSpot(c, -side), target)) {
        swapped = true;
        side = -side;
        return;
      }
      stage = (Stage)plan.stage;
      st0 = hero.p;
      hv = {0, 0, 0};
      sitD = plan.duration;
      snd.play(SX_DOOR, .6f);
      return;
    }
    if (plan.action == Approach) {
      if (plan.mark) {
        stallP = here;
        stallT = stT;
      }
      const vec3 to = {plan.aim_x, 0, plan.aim_z};
      vec3 w = flat(c.at(to) - hero.p);
      const float left = len(w);
      if (left > .01f) w = w / left;
      hv = hv - flat(c.v);
      steerBody(w, plan.speed, dt, false);
      float gait = len(hv);
      hv += flat(c.v);
      ground = true;
      int t0 = target;
      target = -1;
      int keep = ignoreCar;
      ignoreCar = t0;
      ignoreT = plan.ignore;
      walkOn(dt);
      if (hero.mode != PM_ENTER) {
        target = -1;
        return;
      }
      bool hit = meetCars();
      ignoreCar = keep;
      ignoreT = 0;
      if (hit) {
        stopEnterOf(t0);
        return;
      }
      target = t0;
      if (act == A_AIR) {
        act = A_MOVE;
        ground = true;
      }
      phase += gait * dt * TAU / stepLen(gait);
      if (plan.stage != S_WALK) {
        st0 = hero.p;
        hv = {0, 0, 0};
        stT = 0;
        stage = (Stage)plan.stage;
        if (stage == S_OPEN) snd.play(SX_DOOR, .8f);
        blend(plan.blend);
      }
      return;
    }
    if (plan.action == LeaveVehicle) {
      leaving();
      return;
    }
    st0 += c.v * dt;
    if (plan.action == Sit) {
      if (plan.wake) c.mode = VM_SIM;
      if (plan.lift) {
        const vec3 f = norm(flat(c.fwd()));
        c.q = qlerp(c.q, qbasis(f, {0, 1, 0}), plan.upright);
        c.w = {0, 0, 0};
      }
      c.in = VehCtl();
      c.in.hand = true;
      hero.p = lerp(st0, c.p, plan.position);
      hero.yaw = lerpAng(hero.yaw, c.yaw(), plan.turn);
      if (!two) c.door = plan.door;
      if (plan.shut) snd.play(SX_DOOR, .7f, 0, .9f);
      if (plan.finish) takeWheel();
      return;
    }
    vec3 at = st0;
    at.y = hero.p.y;
    const vec3 inward = c.right() * -side;
    hero.p = lerp(at, sp, plan.position);
    hero.p.y = at.y + clampf(hero.p.y - at.y, -6 * dt, 6 * dt);
    hero.yaw = lerpAng(hero.yaw, atan2f(inward.z, inward.x), plan.turn);
    if (plan.cancel_open) {
      giveUp();
      return;
    }
    if (stage == S_OPEN) c.door = plan.door;
    if (plan.glass) {
      snd.play(SX_GLASS, .9f);
      int g = side < 0 ? VP_GLASS_L : VP_GLASS_RT;
      c.broken |= 1u << g;
      vec3 w = c.at({c.s().door.x, c.s().cy + c.s().half.y * .6f, side * c.s().half.z * .9f});
      fx.shards(w, {0, 1, 0}, 26);
      alarm = {target, c.gen, 14};
      gEvents.push(EV_CRASH, w, 2, target, 0);
    }
    if (plan.eject) {
      jacked = true;
      const bool dead = c.corpse >= 0;
      if (dead) c.driver = c.corpse;
      Look who = crewOf(c);
      c.driver = DR_NONE;
      float sd = side;
      auto by = [&](float x) {
        vec3 q = c.at({dl.x - .75f, 0, x * (fabsf(dl.z) + .55f)});
        q.y = floorAt(q, c.p.y + .7f);
        return q;
      };
      if (!two && side != homeSide(c) && roomAt(by(-side), target)) sd = -side;
      vec3 q = by(sd);
      if (!roomAt(q, target)) q = sp;
      vec3 o = c.right() * sd - c.fwd() * .45f;  // pushed out of his own door when somebody climbs in at the other
      gEvents.push(EV_JACK, q, 0, target, 0);
      Skel seat = seated(c, who);
      const int npc = life.eject(q, atan2f(o.z, o.x), who, &seat, c.v + o * (two ? 2.4f : dead ? 1.7f : 2.7f) + vec3{0, dead ? 0.f : .5f, 0}, target, !dead);
      if (dead) {
        c.corpse = -1;
        if (npc >= 0) life.npc[npc].hp = 0, life.npc[npc].car = -1, life.npc[npc].say = nullptr;
        c.crew = c.blood = 1, c.bleed = 0, c.wound = -1;
      } else
        life.takeAlong(npc, c);
      emptyOut(c, -side);
      if (!dead) snd.play(SX_SHOUT, .7f, 0, who.fem ? 1.6f : 1);
    }
    if (plan.stage != stage) {
      stage = (Stage)plan.stage;
      stT = 0;
      st0 = hero.p;
      if (stage == S_OPEN) {
        c.locked = false;
        snd.play(SX_DOOR, .8f);
      }
      blend(plan.blend);
    }
  }
  // Whoever else was on board does not stay for the ride: the fare of a cab, some of the people on a bus.
  void emptyOut(const Vehicle &c, float sd) {
    static const float X[] = {3.6f, 2.7f, -1.6f, -2.6f};
    const bool bus = c.kind == VK_BUS;
    for (int n = bus ? 4 : c.kind == VK_CAB && !(c.lights & VL_TAXI) ? 1 : 0; n-- > 0;) {
      vec3 q = c.at({bus ? X[n] : -.9f, 0, sd * (c.s().half.z + .55f + .3f * (n & 1))});
      q.y = floorAt(q, c.p.y + .7f);
      if (roomAt(q, c.id)) life.stepOut(q, c.yaw() + sd * PI / 2, randomLook(r), 1);
    }
  }
  void stopEnterOf(int i) {
    target = i;
    stopEnter();
  }
  // Which side is clear to step out on: 0 when neither.
  float exitSide(const Vehicle &c, const gridlock_ExitStart &plan) const {
    for (float s : plan.sides) {
      vec3 p = doorSpot(c, s);
      if (roomAt(p, c.id) && fabsf(p.y - c.p.y) < plan.door_height && W.clear(c.at({c.s().seat.x, c.s().cy, 0}), p + vec3{0, .8f, 0})) return s;
    }
    return 0;
  }
  void beginExit() {
    aiming = false;
    aimW = holdT = 0;
    Vehicle &c = cars.v[hero.veh];
    const auto &spec = c.s();
    const gridlock_DynamicsVec half{spec.half.x, spec.half.y, spec.half.z}, velocity{c.v.x, c.v.y, c.v.z};
    const auto plan = bloodCall<grid_exit_begin>(&half, &velocity, homeSide(c), c.up().y, spec.seat.x, spec.cy, twoWheels(c));
    const float s = plan.test_doors ? exitSide(c, plan) : 0;
    if (plan.bail) {
      bailOut(plan, s);
      return;
    }
    int i = hero.veh;
    c.in = VehCtl();
    c.in.hand = true;
    c.in.brk = plan.brake;
    if (s == 0) {  // walls on both sides, or the car is on its roof: out through a window to the nearest free spot
      vec3 best;
      bool ok = false;
      for (const auto &l : plan.windows) {
        vec3 p = c.at({l.x, l.y, l.z});
        p.y = floorAt(p, c.p.y + 1);
        if (roomAt(p) && fabsf(p.y - c.p.y) < plan.window_height) {
          best = p;
          ok = true;
          break;
        }
      }
      if (!ok) {
        best = c.p;
        float t = carsGround(c.p, c.p.y + 5, nullptr);
        if (t > -1e8f && plan.upright) {
          best.y = t;
          ok = roomAt(best, i);
        }
        if (!ok) best = freeNear(c.p, c.p.y + 1.2f);
      }
      Skel k = sk;
      float y = c.yaw();
      c.driver = DR_NONE;
      toFoot(best, y);
      slide = flat(k.j[J_PELVIS] - hero.p);
      loc = moved(k, hero.p + slide, y, {0, 0, 0}, 0);
      blend(.45f);
      ignoreCar = i;
      ignoreT = .6f;
      gEvents.push(EV_EXIT, best, 0, i, 0);
      return;
    }
    side = s;
    target = i;
    stage = S_OUT;
    stT = 0;
    mode(PM_ENTER);
    hero.veh = -1;
    c.driver = DR_NONE;
    hero.yaw = c.yaw();
    if (!twoWheels(c)) snd.play(SX_DOOR, .7f);
    gEvents.push(EV_EXIT, c.p, 0, i, 0);
  }
  void leaving() {
    Vehicle &c = cars.v[target];
    const vec3 sp = doorSpot(c, side), right = c.right();
    const gridlock_ExitFrame frame{{c.p.x, c.p.y, c.p.z}, {sp.x, sp.y, sp.z}, {right.x, right.y, right.z},
                                   {c.v.x, c.v.y, c.v.z}, c.yaw(), side, homeSide(c), stT, twoWheels(c)};
    const auto motion = bloodCall<grid_exit_motion>(&frame);
    if (!frame.two) c.door = motion.door;
    hero.p = {motion.position.x, motion.position.y, motion.position.z};
    hero.yaw = motion.yaw;
    hero.v = c.v;
    c.in.brk = motion.brake;
    if (!motion.finished) return;
    int i = target;
    target = -1;
    closeT = motion.close_time;
    closing = i;
    float y = hero.yaw;
    Skel k = loc;
    toFoot(sp, y);
    loc = k;
    blend(.22f);
    ignoreCar = i;
    ignoreT = .35f;
    hv = flat(c.v);
    if (!roomAt(hero.p, i)) {
      vec3 q = hero.p, n;
      if (!W.collide(q, .29f, .42f, 1.6f, n) || len(q - hero.p) > .3f || !roomAt(q, i)) q = freeNear(hero.p, hero.p.y + .8f);
      shift(q);
    }
  }
  float closeT = 0;
  int closing = -1;
  void bailOut(const gridlock_ExitStart &plan, float s) {
    const int i = hero.veh;
    Vehicle &c = cars.v[i];
    sk = seated(c, look);
    const bool two = twoWheels(c);
    if (s == 0) {
      vec3 d = c.at({plan.roof.x, plan.roof.y, plan.roof.z}) - sk.j[J_PELVIS];
      for (auto &q : sk.j) q += d;
    }
    if (!two) {
      c.door = s * homeSide(c);
      snd.play(SX_DOOR, .8f);
      closing = i;
      closeT = .4f;
    }
    hero.hurt(plan.damage);
    gEvents.push(EV_EXIT, c.p, plan.speed, i, 0);
    const auto vec = [](vec3 p) -> gridlock_DynamicsVec { return {p.x, p.y, p.z}; };
    const auto velocity = vec(c.v), right = vec(c.right()), up = vec(c.up());
    gridlock_Rng state{r.s};
    const auto impulse = bloodCall<grid_exit_impulse>(&state, &velocity, &right, &up, s, plan.speed, two);
    r.s = state.s;
    thrown({impulse.velocity.x, impulse.velocity.y, impulse.velocity.z}, {impulse.spin.x, impulse.spin.y, impulse.spin.z}, i);
  }

  // ---- at the wheel ----
  void driving(const Input &in, float dt) {
    Vehicle &c = cars.v[hero.veh];
    const auto vec = [](vec3 p) -> gridlock_DynamicsVec { return {p.x, p.y, p.z}; };
    gridlock_VehicleIntent intent{};
    intent.speed = c.on ? c.speed() : 0;
    intent.direction = axis(in, K_UP, K_DOWN);
    intent.steering = axis(in, K_RIGHT, K_LEFT);
    intent.gas = in.gas;
    intent.brake = in.brake;
    intent.ignition = wire;
    intent.door = c.on ? c.door : 0;
    intent.dead = hero.dead;
    intent.handbrake = in.down[K_OLLIE];
    intent.horn_down = in.down[K_HORN];
    intent.horn_hit = in.hit[K_HORN];
    intent.police = c.on && c.kind == VK_POLICE;
    const auto velocity = vec(c.on ? c.v : vec3{});
    const auto forward = vec(c.on && in.hit[K_RESET] ? c.fwd() : vec3{});
    const auto step = bloodCall<grid_drive_step>(&intent, &velocity, &forward,
        c.on && in.hit[K_RESET] ? c.up().y : 1.f, c.on, in.hit[K_ENTER], in.hit[K_RESET], sinceMode, dt);
    if (step.lost) {
      toFoot(freeNear(hero.p, hero.p.y + 1), hero.yaw);
      return;
    }
    if (step.leave) {
      exit();
      return;
    }
    const bool two = c.s().cls != VC_CAR;
    const auto flow = nearbyHydrant(c.p);
    if (flow.pressure > 0) {
      const auto centre = vec(c.p), side = vec(c.right());
      const bool broken = ((c.broken | c.loose) & (1u << VP_GLASS_F)) != 0;
      const auto wet = bloodCall<grid_hydrant_glass>(&flow, &centre, &side, c.soakT, !two, broken);
      if (wet.amount > 0) {
        c.soakT = 0;
        c.soakK = wet.amount;
        c.soakZ = wet.side;
        snd.play(SX_SPLASH, wet.amount);
      }
    }
    const auto &command = step.controls;
    wire = command.ignition;
    c.door = command.door;
    VehCtl k;
    k.thr = command.throttle;
    k.brk = command.brake;
    k.steer = command.steer;
    k.hand = command.hand;
    k.jump = command.jump;
    k.horn = command.horn;
    if (command.toggle_siren) c.siren = !c.siren;
    if (command.beep) gEvents.push(EV_HORN, c.p, 1, c.id, 0);
    if (step.upright) {
      c.q = qbasis({step.heading.x, 0, step.heading.z}, {0, 1, 0});
      c.p.y = floorAt(c.p, c.p.y + 1.5f) + .35f;
      c.v = c.w = {0, 0, 0};
    }
    c.in = two ? bikeCtl(in, c) : k;
    if (!two) carGun(in,c,dt);
    hero.p = two ? bikePos(c) : c.p;
    hero.v = c.v;
    hero.yaw = two ? bikeHeading(c) : c.yaw();
    const float surface = waterY(c.p.x,c.p.z);
    if (surface <= c.p.y) return;  // Every sill is above the body origin.
    const auto speed = vec(c.v);
    const auto water = bloodCall<grid_drive_water>(&speed, two, c.p.y, surface, c.s().cy, c.s().half.y);
    if (water.eject)
      thrown({water.impulse.x, water.impulse.y, water.impulse.z});
    else if (water.swim) {
      c.driver = DR_NONE;
      c.in = VehCtl();
      int i = hero.veh;
      hero.veh = -1;
      hero.p = {c.p.x, water.depth_y, c.p.z};
      vy = 0;
      swim0();
      ignoreCar = i;
      ignoreT = water.ignore_time;
    }
  }

  // ---- knocked about ----
  void limp(const Input &in, float dt) {
    rag.slam = 0;
    const float movement=rag.upT<0?0.f:len(wish(in));
    rag.step(bloodCall<grid_player_rise_step>(dt,rag.launched,rag.upT,movement));
    const auto point = [](vec3 p) -> gridlock_HealthPoint { return {p.x, p.y, p.z}; };
    const bool down = rag.upT < 0;
    bool hurry = false;
    if (down && !hero.dead)
      for (int k = K_UP; k <= K_MANUAL; ++k) hurry |= in.hit[k];
    const gridlock_PlayerFall state{
        point(hero.p), point(hero.v), point(rag.p[J_PELVIS]), point(rag.p[J_CHEST]),
        point(down ? rag.vel() : vec3{}), point(rag.foot), hero.yaw, rag.yaw, rag.slam, shake, rag.t,
        rag.upT, movement, rag.upFor(), rag.launched, rag.lies,
        std::max(rag.p[J_ANL].y,rag.p[J_ANR].y), hero.dead, rag.wet, down && rag.settled(), hurry, !down && rag.standing()};
    const float bodyGain=bloodCall<grid_fall_cue>(rag.launched,rag.landed,rag.wet,down ? rag.lies : 0,rag.slam);
    if(bodyGain>0) {
      snd.play(SX_BODY,bodyGain);
      rag.landed=true; rag.landedAt=rag.t;
      const auto v=Life::pedVec(rag.vel());
      const auto dust=bloodCall<grid_fall_puff>(reinterpret_cast<const gridlock_DynamicsVec *>(rag.p),J_SOL,&v,R.lite);
      fx.puff(Life::lifeVec(dust.at),Life::lifeVec(dust.drift),dust.count,1.05f,{.48f,.405f,.32f},.39f,.17f,.38f,.54f);
    }
    const float priorDust=fabricDust;
    fabricDust=bloodCall<grid_fall_dust>(fabricDust,0.f,down ? rag.lies : 0,rag.slam,rag.launched,rag.wet);
    if(fabricDust>priorDust) {
      const auto velocity=Life::pedVec(rag.vel());
      landing=bloodCall<grid_fall_print>(&landing,priorDust,fabricDust,reinterpret_cast<const gridlock_DynamicsVec *>(rag.p),J_N,&velocity);
    }
    const auto plan = bloodCall<grid_player_limp>(&state, dt);
    hero.p = {plan.position.x, plan.position.y, plan.position.z};
    hero.v = {plan.velocity.x, plan.velocity.y, plan.velocity.z};
    rag.slam = plan.slam;
    shake = plan.shake;
    if (plan.damage > 0) {
      hero.hurt(plan.damage);
      snd.play(SX_BAIL, .7f);
    }
    hero.yaw = plan.yaw;
    if (down) {
      if (hero.dead) return;
      if (plan.check_water) {
        const float wy = waterY(hero.p.x, hero.p.z);
        if (wy - W.ground(hero.p.x, hero.p.z, hero.p.y + .5f).y > 1.1f) {
          hero.p.y = wy - 1.3f;
          loc = moved(rag.raw(), hero.p, hero.yaw, {0, 0, 0}, 0);
          vy = 0;
          swim0();
          return;
        }
      }
      if (plan.rise) {
        rag.rise(true);
        hero.yaw = rag.yaw;
        if (!roomAt(rag.foot)) {
          const vec3 safe = freeNear(rag.foot, rag.foot.y + .8f);
          rag.aside_ += flat(safe-rag.foot);
          rag.foot = safe;
        }
      }
    } else if (plan.release) {
      vec3 f = rag.foot;
      float y = rag.yaw;
      Skel k = moved(rag.skel(look), f, y, {0, 0, 0}, 0);
      toFoot(f, y);
      loc = k;
      recovery.active = true;
      blend(.36f);
      if (!roomAt(hero.p)) shift(freeNear(hero.p, hero.p.y + 1));
    }
  }
  // The end of the road: hospital or police station.
  struct Refuge {
    vec3 p;
    float yaw;
    const char *name;
  };
  static const Refuge &refuge(vec3 p, bool law) {
    static const Refuge H[] = {{{-77.6f, .14f, -888}, -PI * .5f, "ST. CLEMENT'S HOSPITAL"},
                               {{1836.5f, .14f, 961}, -PI * .5f, "EAST RIVER HOSPITAL"},
                               {{977.6f, .14f, 345}, -PI * .5f, "MIDTOWN GENERAL"},
                               {{-1549, 40, -180}, 0, "PALISADE HOSPITAL"}},
                        P[] = {{{176, .14f, -541.4f}, 0, "18TH PRECINCT"},
                               {{176, .14f, 902.6f}, 0, "14TH PRECINCT"},
                               {{1408, .14f, -313.4f}, 0, "17TH PRECINCT"},
                               {{-1729, 40, -180}, 0, "PALISADE HEIGHTS POLICE"}};
    const Refuge *t = law ? P : H;
    const gridlock_HealthPoint here{p.x, p.y, p.z};
    gridlock_HealthPoint points[4];
    for (int i = 0; i < 4; ++i) points[i] = {t[i].p.x, t[i].p.y, t[i].p.z};
    return t[bloodCall<grid_player_refuge>(&here, points, 4)];
  }
  float black() const { return fadeT; }  // 0 clear .. 1 black, for the camera
  void ending(float dt) {
    enum { Waiting, Hospital, Precinct, Block, Battlefield };
    const auto state = bloodCall<grid_player_ending>(hero.deadT, dt, hero.dead, hero.busted,
        hero.mode == PM_RAGDOLL, hero.mode == PM_CAR, bool(gBlock), bool(gWar));
    hero.deadT = state.elapsed;
    if (state.launch > 0) thrown(hero.v * state.launch);
    if (state.brake > 0) {
      cars.v[hero.veh].in = VehCtl();
      cars.v[hero.veh].in.brk = state.brake;
    }
    fadeT = state.fade;
    if (state.destination == Waiting) return;
    const Refuge q = state.destination == Block && gSmallBlock ? Refuge{{Hamlet::CX+Hamlet::sample.spawn.x,NJ_Y+.02f,Hamlet::CZ+Hamlet::sample.spawn.z},Hamlet::sample.yaw,""}
                   : state.destination == Block ? Refuge{{Hamlet::CX - 8, NJ_Y + .02f, Hamlet::CZ + 1}, PI, ""}
                    : state.destination == Battlefield ? Refuge{War::on(WarField::CX + 6, WarField::CZ + WarField::BASE - 10), -PI * .5f, ""}
                    : refuge(hero.p, state.destination == Precinct);
    if (hero.veh >= 0) {
      Vehicle &c = cars.v[hero.veh];
      c.driver = DR_NONE;
      c.in = VehCtl();
      c.in.hand = true;
    }
    if (hero.mode == PM_ENTER) stopEnter();
    hero.dead = hero.busted = false;
    fabricDust=0;
    hero.deadT = 0;
    hero.hp = 1;
    hero.armor = 0;
    hero.heat = 0;
    hero.stamina = hero.air = 1;
    static_assert(WP_FISTS == 0);
    const auto restart = bloodCall<grid_player_restart>(hero.cash, apart(), bool(gWar), hero.has, WP_N, hero.ammo, WP_N);
    hero.cash = restart.cash;
    hero.weapon = WP_FISTS;
    hero.equipStarterKit();
    W.stream(q.p, {0, 0, 0}, true);
    if (restart.special) {
      hero.ammo[WP_RPG] = restart.rockets;
      hero.ammo[WP_SMG] = restart.smg;
      hero.ammo[WP_MG] = restart.machine_gun;
      hero.weapon = WP_SMG;
      hero.armor = restart.armor;
    }
    vec3 p = freeNear(q.p, q.p.y + 1.2f);
    toFoot(p, q.yaw);
  }
  void events() {
    static_assert(EV_CRASH == 0 && EV_PUNCH == 4 && EV_JACK == 5 && EV_EXPLODE == 11 && EV_BAIL == 13 && PED_HERO == 1000);
    for (const auto &e : gEvents.last) {
      // Only a relevant event crosses the boundary. An earlier throw may
      // already have detached the player from the vehicle in this event.
      if (e.type == EV_EXPLODE) burstApart(e.p, e.by);
      else if (e.type == EV_PUNCH) {
        if (e.who != PED_HERO) continue;
      } else if (e.type == EV_BAIL || e.type == EV_CRASH || e.type == EV_JACK) {
        if (hero.veh < 0 || e.who != hero.veh) continue;
      } else continue;
      gridlock_PlayerExposure s{};
      s.position = boardPoint(hero.p);
      s.yaw = hero.yaw;
      s.shake = shake;
      s.vehicle = hero.veh;
      s.in_car = hero.mode == PM_CAR;
      s.dead = hero.dead;
      if (e.type == EV_BAIL) {
        s.velocity = boardPoint(gBikes[hero.veh].fling);
        s.over = gBikes[hero.veh].over;
      } else if (e.type == EV_CRASH || e.type == EV_JACK) {
        const auto &c = cars.v[hero.veh];
        s.right = boardPoint(c.right());
        if (e.type == EV_CRASH) {
          s.lite = R.lite;
          s.mass = c.s().mass;
          s.local_x = c.local(e.p).x;
          s.front = boardPoint(c.fwd());
        } else {
          s.centre = boardPoint(c.p);
          s.velocity = boardPoint(c.v);
        }
      }
      const gridlock_BusEvent event{e.type, e.p.x, e.p.y, e.p.z, e.mag, e.who, e.by, 0, 0, 0};
      gridlock_Rng random{r.s};
      const auto a = bloodCall<grid_player_impulse>(&random, &s, &event);
      r.s = random.s;
      shake = a.shake;
      blastCue = std::max(blastCue,a.flinch);
      if (a.hurt) hero.hurt(a.damage);
      if (a.glass) {
        auto &c = cars.v[hero.veh];
        c.broken |= 1u << VP_GLASS_F;
        sk = headFirst(seated(c, look), c.right());
        fx.shards(c.at({c.s().half.x*.3f,c.s().cy+c.s().half.y*.6f,0}),boardVec(a.glass_speed),a.shards,true);
      }
      if (a.thrown) thrown(boardVec(a.launch), boardVec(a.spin));
      if (a.glass) rag.glassFlight=true;
      if (a.bike) rag.over = s.over;
    }
  }
  static gridlock_HealthPoint boardPoint(vec3 p) { return {p.x, p.y, p.z}; }
  static vec3 boardVec(gridlock_HealthPoint p) { return {p.x, p.y, p.z}; }
  void aboard(const Input &in) {
    static_assert(WP_PISTOL == 2 && WP_SMG == 3);
    const gridlock_BoardExitKeys keys{
        boardPoint(sk8.rp[0]), boardPoint(sk8.rq[0]), sinceMode, deckBuf, sk8.fade,
        sk8.st == SK_GROUND, sk8.st == SK_BAIL, in.hit[K_3], in.hit[K_4],
        hero.has[WP_PISTOL], hero.has[WP_SMG], in.hit[K_ENTER], in.hit[K_BOARD]};
    const auto plan = bloodCall<grid_player_board_exit>(&keys);
    if (plan.weapon >= 0) {
      leaveBoard();
      hero.weapon = plan.weapon;
      snd.play(SX_RELOAD, .5f);
      return;
    }
    if (plan.seek) {
      hero.p = sk8.pos;
      const int i = canEnter();
      if (i >= 0) {
        if (plan.fallen) offBail(plan);
        else {
          leaveBoard();
          beginEnter(i);
        }
        return;
      }
    }
    deckBuf = plan.buffer;
    if (plan.step) {
      if (plan.fallen) offBail(plan);
      else leaveBoard();
      return;
    }
    if (!plan.contacts) return;
    for (auto &c : cars.v) {
      if (c.id == sk8.tow || !carNear(c, sk8.pos, .5f)) continue;
      for (float h : {.35f, 1.f}) {
        vec3 at = sk8.pos + vec3{0, h, 0}, n;
        const float d = carBall(c, at, .26f, n);
        if (d <= 0) continue;
        const vec3 cv = carVel(c, at);
        float top = 0, up = 0;
        if (sk8.st == SK_AIR) {
          const vec3 l = c.local(sk8.pos);
          const float half = c.s().half.x;
          top = c.at({clampf(l.x, -half, half), bodyTop(c.kind, clampf(l.x + .3f, -half, half)), l.z}).y;
          up = c.up().y;
        }
        const gridlock_BoardTouch touch{
            boardPoint(sk8.pos), boardPoint(sk8.vel), boardPoint(n), boardPoint(c.p), boardPoint(cv),
            sk8.yaw, d, top, up, SLAM, sk8.st == SK_AIR, sk8.st == SK_GROUND, in.down[K_UP]};
        const auto a = bloodCall<grid_player_board_touch>(&touch);
        sk8.pos = boardVec(a.position);
        if (a.hop) {
          sk8.hop(c, cv);
          break;
        }
        if (a.thrown) {
          hero.hurt(a.damage);
          gEvents.push(EV_PED_HIT, at, a.closing, -2, c.driver);
          snd.play(SX_CRASH, .4f, 0, 1.2f);
          thrown(boardVec(a.velocity), boardVec(a.spin));
          return;
        }
        if (a.bail) {
          sk8.bail(c.s().cls == VC_CAR ? "Hit a car!" : "Hit a bike!");
          return;
        }
        sk8.vel = boardVec(a.velocity);
        sk8.yaw = a.yaw;
      }
      if (sk8.st == SK_AIR) {
        const vec3 l = c.local(sk8.pos);
        if (fabsf(l.x) < c.s().half.x && fabsf(l.z) < c.s().half.z && l.y > bodyTop(c.kind, l.x)) sk8.over = c.kind;
      }
    }
  }
  void offBail(const gridlock_BoardExit &plan) {
    sk = sk8.sk;
    for (int i = J_SOL; i < J_N; i++) sk.j[i] = sk.j[PARENT[i]];
    sk8.cb = Combo();
    rag.start(sk, boardVec(plan.launch));
    rag.t = plan.elapsed;
    mode(PM_RAGDOLL);
  }

  void step(const Input &in, float dt) {
    clock += dt;
    sinceMode += dt;
    if(fabricDust>0) fabricDust=bloodCall<grid_fall_dust>(fabricDust,dt,0,0.f,false,hero.mode==PM_SWIM);
    shake = damp(shake, 0, 5, dt);
    if (hero.bumpKick > 0) {
      shake = std::max(shake, hero.bumpKick);
      hv *= clampf(1.f - hero.bumpKick * 1.6f, .52f, .95f);
      hero.bumpKick = 0;
    }
    if (fps.round.live) stepRifle(dt);
    stepRockets(dt);
    stepNades(dt);
    if (!tossed && hero.mode != PM_FOOT && hero.mode != PM_CAR) tossed = true, throwT = 9, hero.nades++;  // knocked down before it left the hand
    ignoreT = std::max(0.f, ignoreT - dt);
    visY = damp(visY, 0, 15, dt);
    dip = damp(dip, 0, 7, dt);
    low += clampf((sneaking && act == A_MOVE ? .9f : 0) - low, -3.2f * dt, 3.2f * dt);
    footing.update(hero.yaw, act == A_MOVE && ground ? len(hv) : 9, dt);
    slide = damp(slide, {0, 0, 0}, 9, dt);
    fadeT = std::max(0.f, fadeT - dt * 1.4f);
    lookBack = in.down[K_V];
    if (closing >= 0 && (closeT -= dt) < 0) {
      Vehicle &c = cars.v[closing];
      if (hero.veh == closing || target == closing || !c.on || fabsf(c.door) < .01f)
        closing = -1;
      else {
        c.door = sgn(c.door) * std::max(0.f, fabsf(c.door) - dt * 4);
        if (fabsf(c.door) < .02f) {
          c.door = 0;
          snd.play(SX_DOOR, .35f);
        }
      }
    }
    if (alarm.t > 0 && alarm.id >= 0) {
      Vehicle &c = cars.v[alarm.id];
      alarm.t -= dt;
      bool on = fmodf(alarm.t, .8f) < .4f && alarm.t > 0 && c.driver < 0;
      if (c.gen == alarm.gen && c.driver < 0)
        c.lights = on ? VL_LEFT | VL_RIGHT | VL_HORN : 0;
      else
        alarm.id = -1;
    }
    blastCue = 0;
    events();
    static const Input none;
    const bool over = hero.dead || hero.busted;
    const Input &k = over ? none : in;
    if (over) {
      ending(dt);
    }
    if (hero.mode != PM_CRAFT) crafts.mine = -1;
    if (hero.mode != PM_FOOT && hero.mode != PM_SWIM) nearCraft = -1;
    for (auto &b : crafts.booms) detonate(b.p, b.power);
    crafts.booms.clear();
    if (hero.mode != PM_CRAFT) crafts.run(dt, hero.p);
    if (hero.mode == PM_BOARD) {
      nearVeh = -1;
      aboard(k);
      if (hero.mode == PM_BOARD) return;
    }
    if (hero.mode == PM_FOOT && gWar && !hero.inTank && k.hit[K_ENTER] && war.tank[0].on && !war.tank[0].wreck && len(war.tank[0].p - hero.p) < 5.2f)
      hero.inTank = true, aiming = false, aimW = 0, gDash.hint("[W] [S] Drive, [A] [D] turn, [CLICK] fire, [F] get out", 6);
    else if (hero.inTank)
      war.steer(k, dt);
    else if (hero.mode == PM_FOOT)
      onFoot(k, dt);
    else if (hero.mode == PM_SWIM)
      swimming(k, dt);
    else if (hero.mode == PM_ENTER)
      entering(k, dt);
    else if (hero.mode == PM_CRAFT) {
      nearVeh = -1;
      flying(k, dt);
      if (hero.mode == PM_CRAFT) crafts.run(dt, hero.p), follow();
    } else if (hero.riding())
      driving(k, dt);
    else if (hero.mode == PM_RAGDOLL)
      limp(k, dt);
    if (hero.mode != PM_SWIM) diving = false;
    if (!diving || sunk < .20f) hero.air = std::min(1.f, hero.air + dt / 3);
    if (blastCue>0 || brace.strength>0) {
      const bool ready = hero.mode==PM_FOOT && ground && act==A_MOVE && !over && !fps.active() &&
                         !hero.inTank && !throwing() && fps.reloadT<=0 && !balance.zone;
      const bool command = std::any_of(in.hit,in.hit+K_COUNT,[](bool key){return key;}) ||
                           fabsf(in.ax)>.18f || fabsf(in.ay)>.18f ||
                           in.down[K_UP] || in.down[K_DOWN] || in.down[K_LEFT] || in.down[K_RIGHT];
      bloodCall<grid_brace_tick>(&brace,blastCue,dt,ready,command);
    }
    if (hero.mode != PM_BOARD) pose(dt);
  }

  // ---- the picture of him ----
  BodyIn standing(float dt) {  // everything he does on his own two feet, in the world
    const vec3 b = base(), F = yawDir(hero.yaw), U{0, 1, 0};
    const auto stride = strideShape(0);
    Move m;
    m.phase = phase;
    m.speed = stride.speed;
    m.lean = lean;
    m.acc = acc;
    m.bendShort = stride.shorten;
    m.bendGaze = aiming ? 0.f : runBend.gaze();
    m.crouch = std::max(dip, .13f * stride.across) * (1 - low);
    m.low = smooth(0, .9f, low) * .9f;
    footing.to(m, hero.yaw);
    m.dir = stride.direction;
    const float grip = hero.weapon ? 1.f : 0;
    if (act == A_CLIMB || act == A_VAULT || act == A_FENCE) {
      const auto path = climbPath(0, true);
      const float u = path.pull, sc = path.scramble;
      if (recorded) {
        const float f = path.frame;
        BodyIn o = crossBody(cx, f, {path.lip.x, path.lip.y, path.lip.z}, hero.yaw, look);
        const vec3 e = lg.car >= 0 ? cars.v[lg.car].at(lg.edge) : lg.edge, rt = cross(F, U);
        for (int q = 0; q < 2; q++)
          if (const float w = cx.hold(q, f); w > 0)
            reachTo(o, q, e + rt * (q ? .27f : -.27f) + F * .10f + U * .035f, q ? o.elbR : o.elbL, w, F * .02f - U * .07f);
        return o;
      }
      const vec3 e = lg.car >= 0 ? cars.v[lg.car].at(lg.edge) : lg.edge;
      const gridlock_PedFreeClimb f{{b.x,b.y,b.z}, {e.x,e.y,e.z}, hero.yaw, hero.p.y,
                                    u, sc, (int)act, look.fem};
      auto body = __builtin_bit_cast(gridlock_PedTakeBody,BodyIn{});
      bloodCall<grid_ped_free_climb>(&body,&f,CL_CLIMB.k[0].v,(size_t)CL_CLIMB.n*KP_N,
                                    CL_VAULT.k[0].v,(size_t)CL_VAULT.n*KP_N);
      return __builtin_bit_cast(BodyIn,body);
    }
    if (act == A_ROLL) return poseBody(b, hero.yaw, keyAt(CL_ROLL, actT), look);
    if (act == A_LAND) {
      return takeBody({takes::land_, 21}, actT / actD * 20, b, hero.yaw, landLeft, look);
    }
    if (act == A_HIT && clip) {
      const gridlock_PedClipFrame f{{b.x,b.y,b.z},hero.yaw,actT,1.f,look.fem};
      auto body = __builtin_bit_cast(gridlock_PedTakeBody,BodyIn{});
      bloodCall<grid_ped_strike>(&body,&f,clip->k[0].v,(size_t)clip->n*KP_N,clip==&CL_BAT);
      return __builtin_bit_cast(BodyIn,body);
    }
    if (act == A_AIR) {
      const gridlock_PedClipFrame f{{b.x,b.y,b.z},hero.yaw,clock,grip,look.fem};
      auto body = __builtin_bit_cast(gridlock_PedTakeBody,BodyIn{});
      bloodCall<grid_ped_air_pose>(&body,&f,vy);
      BodyIn o = __builtin_bit_cast(BodyIn,body);
      if (aimW > .02f && hero.weapon < WP_SMG) aimPose(o, aimDir, false, aimW, kick);
      return o;
    }
    if (idleClip >= 0 && act == A_MOVE) return clipBody(b,hero.yaw,idler(),actT,look,grip);
    BodyIn o = moveBody(b,hero.yaw,m,look,clock);
    static_assert(WP_FISTS == 0 && WP_BAT == 1 && WP_SMG == 3);
    gridlock_PedStandGround support{{footL,footR}, {}, {}, {slope.x,slope.y,slope.z},
                                    hero.p.y, dt, hero.yaw, (int)hero.weapon, aimW, ground};
    if (ground && plat < 0) {
      auto at = [&](vec3 p) { return W.ground(p.x,p.z,hero.p.y+.36f).y-hero.p.y; };
      // Stride stair and kerb look-ahead (MIT, src/stairs.js), ankle before toe.
      support.ankle[0] = at(o.anL);
      support.toe[0] = at(o.toeL);
      support.ankle[1] = at(o.anR);
      support.toe[1] = at(o.toeR);
    }
    auto body = __builtin_bit_cast(gridlock_PedTakeBody,o);
    bloodCall<grid_ped_stand_ground>(&body,&support);
    o = __builtin_bit_cast(BodyIn,body);
    footL = support.feet[0];
    footR = support.feet[1];
    if (aimW > .02f && hero.weapon < WP_SMG) {
      if (gunOut())
        aimPose(o, aimDir, false, aimW, kick);
      else {
        BodyIn e = clipBody(b,hero.yaw,CL_JAB,0,look,1);
        o.haL = lerp(o.haL, e.haL, aimW);
        o.haR = lerp(o.haR, e.haR, aimW);
        o.pmL = e.pmL;
        o.pmR = e.pmR;
        o.look = norm(aimDir);
      }
    }
    if (fps.reloadT > 0 && hero.weapon == WP_PISTOL && !throwing()) {
      const float u = fps.reloadU(), in_ = smooth(0, .12f, u) * (1 - smooth(.88f, 1, u));
      const vec3 rt = cross(F, U), d = norm(F + U * .45f - rt * .25f), belt = o.pelvis - rt * .17f + F * .07f + U * .03f;
      aimPose(o, d, false, in_, 0);
      const vec3 home = o.haL, well = o.haR + d * .02f - U * .11f - rt * .02f;
      vec3 p = lerp(home, well, smooth(.10f, .24f, u));
      p = lerp(lerp(lerp(p, belt, smooth(.30f, .46f, u)), well, smooth(.56f, .72f, u)), home, smooth(.84f, .96f, u));
      reachTo(o, 0, p, -rt * .7f - U * .6f, in_, U * .08f);
      o.look = norm(lerp(o.look, norm(F - U * .75f), in_ * .8f));
    }
    if (throwing()) {
      const vec3 rt = cross(F, U), wind = o.pelvis + U * .66f - F * .16f - rt * .34f, out = o.pelvis + U * .60f + F * .56f - rt * .04f;
      const float a = windUp(throwT), z = swingOut(throwT);
      reachTo(o, 0, lerp(wind, out, z / std::max(.001f, a + z)), U * -.3f - rt, std::min(1.f, a + z));
    }
    if (hero.busted) {
      BodyIn e = clipBody(b,hero.yaw,CL_HANDSUP,.5f,look,0);
      float w = smooth(0, .4f, hero.deadT);
      o.haL = lerp(o.haL, e.haL, w);
      o.haR = lerp(o.haR, e.haR, w);
      o.elbL = e.elbL;
      o.elbR = e.elbR;
    }
    return o;
  }
  Skel swimmer() const {
    // At a ledge the caller uses standing() instead of the water pose.
    if (act == A_CLIMB || act == A_FENCE) return solveBody(BodyIn{});
    const vec3 p = base();
    const gridlock_PedSwimPose frame{{p.x,p.y,p.z}, {hv.x,hv.y,hv.z}, hero.yaw,
                                     phase, clock, vy, sunk, diving, look.fem};
    gridlock_PedSkeleton pose{};
    bloodCall<grid_ped_swimmer>(&pose, &frame);
    return __builtin_bit_cast(Skel, pose);
  }
  void pose(float dt) {
    const bool canHold = hero.mode == PM_FOOT && !hero.busted && act != A_CLIMB && act != A_VAULT && act != A_FENCE;
    if (!canHold || (hero.weapon > WP_FISTS && hero.weapon < WP_SMG)) longHold = {};
    const bool busy =
        hero.mode != PM_FOOT || act == A_CLIMB || act == A_FENCE || act == A_ROLL || act == A_HIT || hero.weapon >= WP_SMG || hero.busted || aimW > .2f;
    stowT = busy && !(hero.mode == PM_ENTER && stage == S_WALK) ? .8f : stowT - dt;
    stow = damp(stow, stowT > 0 ? 1 : 0, 11, dt);
    if (hero.mode == PM_RAGDOLL) {
      sk = rag.skel(look);
      slide = {0, 0, 0};
      loc = moved(sk, base(), hero.yaw, {0, 0, 0}, 0);
      return;
    }
    if (hero.riding()) {
      sk = seated(cars.v[hero.veh], look);
      slide = {0, 0, 0};
      loc = moved(sk, base(), hero.yaw, {0, 0, 0}, 0);
      stow = 1;
      return;
    }
    Skel t;
    if (hero.mode == PM_ENTER && target >= 0 && stage != S_WALK)
      t = doorway(cars.v[target]);
    else if (hero.mode == PM_CRAFT && crafts.mine >= 0)
      t = craftPose(crafts.snap(crafts.mine), aimDir, smooth(.05f, .95f, aimW), 4 * kick * (1 - kick));
    else if (hero.mode == PM_SWIM && act != A_CLIMB && act != A_FENCE)
      t = sized(swimmer(), base(), look.scale);
    else {
      BodyIn b = standing(dt);
      // The unarmed player has free hands. Preserve every authored clip,
      // weapon constraint, steep-slope reach and recovery pose.
      if (look.hero && !look.fem && hero.mode == PM_FOOT && ground && slope.y >= .72f &&
          act == A_MOVE && idleClip < 0 && !hero.busted && !hero.dead && !throwing() &&
          hero.weapon == WP_FISTS && !aiming && aimW <= .02f && low < .25f) {
        auto body = __builtin_bit_cast(gridlock_PedTakeBody,b);
        gridlock_PedSkeleton pose{};
        bloodCall<grid_player_free_stride>(&pose,&body,gTime,len(hv),hero.yaw);
        auto freePose = __builtin_bit_cast(Skel,pose);
        if (low > 0) freePose = blendSkel(freePose,solveBody(b),smooth(0,.25f,low));
        t = sized(freePose,base(),look.scale);
      } else t = sized(solveBody(b), base(), look.scale);
    }
    Skel l = moved(t, base(), hero.yaw, {0, 0, 0}, 0);
    if (mixT < mixD) {
      mixT += dt;
      l = blendSkel(from, l, smooth(0, 1, mixT / mixD));
    }
    loc = l;
    sk = world(l);
    if (recovery.active) {
      auto pose = __builtin_bit_cast(gridlock_PedSkeleton,sk);
      bloodCall<grid_recovery_stride>(&pose,&recovery,hero.p.y,hero.yaw,sinceMode,phase,len(hv),
                                      ground && act==A_MOVE && plat<0 && !aiming);
      sk = __builtin_bit_cast(Skel,pose);
      loc = moved(sk,base()+slide,hero.yaw,{0,0,0},0);
    }
    if (balance.zone) {
      auto pose=__builtin_bit_cast(gridlock_PedSkeleton,sk);
      const auto frame=balanceFrame();
      const auto velocity=Life::pedVec(hv);
      bloodCall<grid_balance_player_pose>(&pose,&balance,&frame,&velocity,hero.busted,throwing(),slope.y,hero.weapon,aimW);
      sk=__builtin_bit_cast(Skel,pose);
    }
    if (canHold && (hero.weapon >= WP_SMG || longHold.weapon)) {
      const gridlock_LongInput input{hero.weapon,Life::pedVec(yawDir(hero.yaw)),Life::pedVec(aimDir),aimW,kick,
                                     look.scale,len(hv),phase,fps.reloadT > 0 ? fps.reloadU() : 0.f,
                                     throwing(),ground && act == A_MOVE,fps.dry,Life::pedVec(aimAt),
                                     Life::pedVec(fps.active()?base()+fps.rel:hero.p+vec3{0,1.45f,0}),aiming};
      longPose(sk,longHold,input,dt);
    }
    const bool carry = canHold && ground && act==A_MOVE && !fps.active() && !balance.zone &&
                       longHold.weapon==WP_RPG && !throwing();
    if (brace.strength>0 || carry) {
      auto body=__builtin_bit_cast(gridlock_PedSkeleton,sk);
      const auto front=Life::pedVec(yawDir(hero.yaw));
      const float idle=carry ? longHold.draw*(1-aimW)*smooth(.8f,.08f,len(hv)) : 0;
      bloodCall<grid_brace_pose>(&body,&brace,&front,look.scale,clock,idle);
      sk=__builtin_bit_cast(Skel,body);
    }
  }
  Skel doorway(const Vehicle &c) const {
    // The host owns the vehicle geometry, ground probes and seated rider.
    // Blood handles the reach or the full transition via the crouched pose.
    auto vec = [](vec3 p) -> gridlock_DynamicsVec { return {p.x,p.y,p.z}; };
    const VehSpec &s = c.s();
    const gridlock_PedDoorFrame frame{
        vec(c.p), {c.q.x,c.q.y,c.q.z,c.q.w}, vec(s.seat), vec(s.half), vec(doorLocal(c,side)),
        s.door.x, s.cy, c.door, side, hero.yaw, stT, (int)stage};
    BodyIn b = moveBody(hero.p,hero.yaw,Move{},look,clock);
    if (stage == S_SMASH || stage == S_OPEN || stage == S_PULL) {
      auto body = __builtin_bit_cast(gridlock_PedTakeBody,b);
      bloodCall<grid_ped_door_reach>(&body,&frame);
      return sized(solveBody(__builtin_bit_cast(BodyIn,body)),hero.p,look.scale);
    }
    const auto stand = __builtin_bit_cast(gridlock_PedSkeleton,sized(solveBody(b),hero.p,look.scale));
    const float groundY = floorAt(doorSpot(c,side),c.p.y+.75f);
    const gridlock_PedDoorStep step{
        vec(hero.p), vec(st0), c.yaw(), groundY, sitD, look.scale, twoWheels(c), look.fem};
    const auto seat = __builtin_bit_cast(gridlock_PedSkeleton,seated(c,look));
    gridlock_PedSkeleton pose{};
    bloodCall<grid_ped_door_transfer>(&pose,&frame,&step,&stand,&seat,reinterpret_cast<const uint8_t *>(PARENT),J_N);
    return __builtin_bit_cast(Skel,pose);
  }
  // ---- drawing, from the snapshot only ----
  void dropSmgMagazine() const {
    if (longHold.weapon!=WP_SMG || len(Life::lifeVec(longHold.axis))<.5f) return;
    const auto v=Life::pedVec(hero.v);
    const auto part=bloodCall<grid_smg_drop>(&longHold.axis,&v);
    const auto d=Life::lifeVec(longHold.axis);
    const auto x=aimedGrip(sk,false,d);
    debris.add(DEB_SMAG,xform(x,{})+Life::lifeVec(part.offset),qbasis(d,xdir(x,{0,0,1})),Life::lifeVec(part.centre),Life::lifeVec(part.half),
               .28f,Life::lifeVec(part.velocity),Life::lifeVec(part.spin),{1,1,1},-1);
  }
  void makeGuns() {  // x along the barrel, z up, the grip in the origin; the bat lies along z
    gGuns = gun;
    for (int w = WP_BAT; w <= WP_SHOTGUN && gBodies.gun.size() >= Bodies::GU_N; w++) {
      Mesh m;
      Bodies::place(m, gBodies.gun[Bodies::GU_WHOLE + w - WP_BAT], w == WP_BAT ? mQuat(qaxis({0, 1, 0}, -PI / 2)) : mQuat(qaxis({1, 0, 0}, PI / 2)));
      gun[w].upload(m);
    }
    const mat4 up = mQuat(qaxis({1, 0, 0}, PI / 2));
    if (gBodies.gun.size()>=Bodies::GU_N) {
      auto part=[](GpuMesh &out,int id) {
        Mesh m;
        Bodies::place(m,gBodies.gun[id],mat4{});
        out.upload(m);
      };
      part(smgFrame,Bodies::GU_SMG);
      part(smgBolt,Bodies::GU_SBOLT);
      part(smgMagazine,Bodies::GU_SMAG);
    }
    Mesh a, b;
    heavy().receiver(a, up, false), HeavyKit::emit(a, heavy().mgBox, up), gun[WP_MG].upload(a);
    heavy().receiver(b, up, true);
    emptyTube.upload(b);
    HeavyKit::emit(b, heavy().rocket, up);
    gun[WP_RPG].upload(b);  // pickups still include the round
  }
  static bool itemAt(const Skel &k, int item, vec3 aim, mat4 &X) {  // Weapon in low bits. The driver can also use the left hand.
                                                                    // aim: where a gun points, else along the forearm. Police use it too
    int w = item & 15;
    if (w <= 0 || w >= WP_N) return false;
    const bool left = item & ITEM_LEFT;
    vec3 h = k.j[left ? J_HAL : J_HAR], fd = norm(h - k.j[left ? J_ELL : J_ELR]), pm = k.j[left ? J_PML : J_PMR] - h;
    if (len(pm) < .05f) pm = restPalm(fd, cross(norm(k.j[J_CHEST] - k.j[J_PELVIS]), norm(k.j[J_SHR] - k.j[J_SHL])), {0, 1, 0}, 1);
    pm = norm(pm);
    vec3 x = projPlane(fd, pm);
    if (w >= WP_PISTOL && len(aim) > .1f) {
      x = norm(lerp(len(x) > .1f ? norm(x) : fd, norm(aim), sat(len(aim))));
      X = aimedGrip(k,left,x);
    } else {
      if (len(x) < .1f) return false;
      x = norm(x);
      vec3 z = cross(-pm, x);
      X = frame(x, cross(z, x), z, h + x * .075f + pm * .028f);
    }
    return true;
  }
  void drawItem(const Skel &k, int item, vec3 aim = {0, 0, 0}, float load=0, bool dry=false) {
    mat4 X;
    if (!itemAt(k, item, aim, X)) return;
    const int w = item & 15;
    if (!gun[w].n) makeGuns();
    if (w==WP_SMG && load>0 && smgFrame.n) {
      const auto body=__builtin_bit_cast(gridlock_PedSkeleton,k);
      const auto axis=Life::pedVec(aim);
      const auto swap=bloodCall<grid_smg_parts>(&body,&axis,load,dry);
      const mat4 grip=X*mQuat(qaxis({1,0,0},PI/2));
      R.inst(&smgFrame,grip);
      R.inst(&smgBolt,grip*mTrans({-swap.pull,0,0}));
      if (swap.visible) R.inst(&smgMagazine,mTrans(Life::lifeVec(swap.offset))*grip);
    } else R.inst(item & ITEM_EMPTY_TUBE ? &emptyTube : &gun[w], X);
    if (item & ITEM_FLASH) {
      vec3 m = xform(X, barrel(w));
      R.light(m, vec3{1, .72f, .35f} * 2.35f, 2.8f);
    }
  }
  void draw(MB &b, const Snap &s, const View &v, bool enteringEye=false) {
    for (const auto &rk : rockets) {
      if (!rk.on) continue;
      const vec3 d = norm(rk.v);
      b.st = S(0x3a4a2e, M_METAL, .40f, 0, .60f);
      b.cyl(rk.p - d * .18f, rk.p + d * .14f, .026f, .042f, 10);
      b.cyl(rk.p + d * .14f, rk.p + d * .30f, .042f, .008f, 10);
      b.st = S(0xffaa30, M_GLOW, .2f, .9f);
      b.cyl(rk.p - d * .28f, rk.p - d * .16f, .018f, .028f, 8);
      R.light(rk.p - d * .2f, {3.8f, 1.9f, .5f}, 11.f);
    }
    for (const auto &n : nades)
      if (n.on && dot(n.p - v.eye, n.p - v.eye) < 60 * 60) nadeMesh(b, mTrans(n.p) * mQuat(qaxis(norm(vec3{.6f, .2f, .7f}), n.spin)));
    if (!tossed && !(s.mode == PM_FOOT && fps.active() && fps.inside)) {
      const bool l = s.mode != PM_CAR || carLeft;
      const vec3 h = s.sk.j[l ? J_HAL : J_HAR], fd = norm(h - s.sk.j[l ? J_ELL : J_ELR]);
      nadeMesh(b, mTrans(h + fd * .085f) * mQuat(qaxis({0, 0, 1}, .4f)));
    }
    if (s.flags & SNF_HIDE || (hero.inTank && s.mode == PM_FOOT)) return;
    bool hide = false;
    if (hide) return;
    if (fps.active() && s.mode == PM_FOOT && (fps.inside || enteringEye)) {  // seen from his own eyes he is a shadow only
      static Mesh m;
      m.clear();
      MB q(&m);
      // Depth silhouette only. Never submit the full groom to the colour pass.
      q.shadowOnly = true;
      drawPerson(q, s.sk, look, 2);
      R.ghost.upload(m, true);
      R.ghostOn = true;
      return;
    }
    if (len(v.eye - s.sk.j[J_HEAD]) < .45f) {
      // In first-person car/bike cockpit view, hide the driver's head/torso to prevent clipping but draw both 2K forearms & hands gripping the wheel/gun.
      const CraftS *craft = s.mode == PM_CRAFT && s.ride >= 0 ? &s.craft[s.ride] : nullptr;
      if ((s.mode == PM_CAR || s.mode == PM_BIKE || craft) && !gBodies.body.empty()) {
        static const float wheelBend[4][3] = {{1.15f, 1.32f, .88f}, {1.20f, 1.35f, .90f}, {1.22f, 1.35f, .90f}, {1.16f, 1.28f, .85f}};
        static const vec3 wheelThumb[5] = {{.016f, -.006f, .020f}, {.042f, -.018f, .036f}, {.068f, -.024f, .038f}, {.084f, -.022f, .030f}, {.094f, -.016f, .022f}};
        const vec3 cUp = craft ? qrot(craft->q, {0, 1, 0}) : s.veh >= 0 && s.veh_[s.veh].kind >= 0 ? qrot(s.veh_[s.veh].q, {0, 1, 0}) : vec3{0, 1, 0};
        const vec3 cFwd = craft ? qrot(craft->q, {1, 0, 0}) : s.veh >= 0 && s.veh_[s.veh].kind >= 0 ? qrot(s.veh_[s.veh].q, {1, 0, 0}) : vec3{1, 0, 0};
        const vec3 helmW = s.mode == PM_CAR && s.veh >= 0 && s.veh_[s.veh].kind >= 0
                               ? s.veh_[s.veh].p + qrot(s.veh_[s.veh].q, carArt.info[s.veh_[s.veh].kind].helm)
                               : (s.sk.j[J_HAL] + s.sk.j[J_HAR]) * .5f;
        // The eye is further back than his head, so his shoulders come along, below the picture; the elbows hang down, and out by as much as asked.
        auto hang = [&](int side, vec3 wrist, float wide, vec3 &S_, vec3 &E) {
          const float U = .29f, F = .265f, o_ = side ? 1.f : -1.f;
          const vec3 rt = cross(cFwd, cUp);
          S_ = v.eye - cFwd * .10f - cUp * .30f + rt * (.20f * o_);
          vec3 d = wrist - S_;
          if (const float far_ = len(d) - U - F + .01f; far_ > 0) S_ += norm(d) * far_, d = wrist - S_;
          const float l = len(d), k = (U * U - F * F + l * l) / (2 * l);
          const vec3 n = d / l;
          E = S_ + n * k + norm(projPlane(rt * (wide * o_) - cUp * .6f, n)) * sqrtf(std::max(0.f, U * U - k * k));
        };
        const auto controls = craft ? Crafts::handles(*craft) : Crafts::Handles{};
        for (int side = 0; side < 2; side++) {
          const int shI = side ? J_SHR : J_SHL, elI = side ? J_ELR : J_ELL, haI = side ? J_HAR : J_HAL;
          const vec3 sh = s.sk.j[shI], el = s.sk.j[elI], ha = s.sk.j[haI];
          vec3 x = norm(ha - el + cFwd * .18f);
          // Back of the hand points outward from the steering wheel rim and slightly upward toward the driver's eyes.
          vec3 outRim = ha - helmW;
          if (len(outRim) < .05f) outRim = cUp;
          vec3 y = norm(projPlane(norm(outRim) * .72f + cUp * .55f - cFwd * .25f, x));
          if (len(y) < .1f) y = norm(projPlane(cUp, x));
          if (throwing() && s.mode == PM_CAR && (side == 0) == carLeft) x = norm(ha - el), y = norm(projPlane(cUp * .6f - cFwd, x));  // that one is off the wheel
          const vec3 z = cross(x, y) * (side ? -1.f : 1.f);
          const bool off = s.mode != PM_CAR || s.veh < 0 || s.veh_[s.veh].kind < 0 || ((throwing() || aiming) && (side == 0) == carLeft);
          if (const auto *f = off ? nullptr : &carArt.info[s.veh_[s.veh].kind]) {
            const quat q = s.veh_[s.veh].q;
            const vec3 e1 = qrot(q, {sinf(f->helmTilt), cosf(f->helmTilt), 0}), ez = qrot(q, {0, 0, 1}), back = qrot(q, {-cosf(f->helmTilt), sinf(f->helmTilt), 0});
            const float a = atan2f(dot(ha - helmW, ez), dot(ha - helmW, e1)), o = side ? 1.f : -1.f;
            const vec3 out = e1 * cosf(a) + ez * sinf(a), up = (e1 * sinf(a) - ez * cosf(a)) * o;
            vec3 wrist, th[5];
            Bodies::Rot r;
            float bend[4][3];
            holdRim(side, helmW + out * f->helmR, out, up, back, f->helmR, wrist, r, bend, th);
            vec3 S_, E;
            // The forearm goes on where the hand points from, down and a little out; the upper arm from there back to his shoulder, out of the picture.
            const vec3 rt = cross(cFwd, cUp);
            E = wrist - norm(r.x * .30f + cFwd * .30f + cUp * .85f - rt * (.30f * o)) * .265f;
            S_ = E + norm(v.eye - cFwd * .10f - cUp * .34f + rt * (.20f * o) - E) * .29f;
            gBodies.arm(*b.out, look, look.top, side, S_, E, wrist, r, bend, th);
            continue;
          }
          if (craft || (s.mode == PM_BIKE && s.veh >= 0 && s.veh_[s.veh].kind >= 0)) {
            Crafts::Handle g;
            if (craft)
              g = controls.side[side];
            else {
              const VehS &o = s.veh_[s.veh];
              const BikeRig rig(o);
              g.p = rig.grip(side), g.along = norm(rig.grip(0) - rig.grip(1)), g.back = norm(projPlane(qrot(o.q, {-1, 0, 0}), g.along)), g.R = .0175f;
            }
            const vec3 bar = g.p;
            if (len(ha - bar) < .10f) {
              const vec3 left = g.along, back = g.back, out = cross(left, back);
              vec3 wrist, th[5];
              Bodies::Rot r;
              float bend[4][3];
              holdBar(side, bar, out, left, back, wrist, r, bend, th, g.R);
              vec3 S_, E;
              hang(side, wrist, .8f, S_, E);
              gBodies.arm(*b.out, look, look.top, side, S_, E, wrist, r, bend, th);
              continue;
            }
          }
          gBodies.arm(*b.out, look, look.top, side, sh, el, ha - x * .058f, {x, y, z}, wheelBend, wheelThumb);
        }
        drawItem(s.sk, s.item, s.aim);
      }
      return;
    }
    Bodies::Face face{};
    if (look.hero && !look.fem && s.mode == PM_FOOT) {
      const auto e = bloodCall<grid_player_expression>(s.t,len(flat(s.vel)),len(s.aim));
      face.w[Bodies::MO_BLINK] = e.blink;
      face.w[Bodies::MO_ANGER] = e.brow;
      face.w[Bodies::MO_TALK] = e.lips;
      face.glance = e.glance;
      face.lift = e.lift;
      face.breath = e.breath;
      face.effort = e.effort;
      if (s.playerHit.zone) balanceFace(face,s.playerHit,s.t);
      else face.cue=bloodCall<grid_portrait_cue>(s.t,0,0.f,0.f,std::max(e.effort,len(s.aim)),e.glance*450.f);
    }
    face.landing=s.landing;
    face.dust=s.fabricDust;
    face.smgLoad=s.smgLoad;
    face.longAxis=s.longAxis;
    drawPerson(b, s.sk, look, 0, face);
    drawItem(s.sk, s.item, s.mode == PM_FOOT && (s.item & 15) >= WP_SMG ? s.longAxis : s.aim,s.smgLoad,s.smgDry);
    if (s.mode != PM_CAR && s.mode != PM_BIKE && s.mode != PM_SWIM) fx.feet(s.sk, len(s.pos - v.eye));
  }
  // Cross hairs, or brackets round whoever is locked on. Drawn over the finished picture.
  gridlock_SightFrame sight(const View &v, float a = 1) const {
    const auto point = [](vec3 p) -> gridlock_HealthPoint { return {p.x, p.y, p.z}; };
    const gridlock_SightFrame frame{point(v.eye), point(v.at), point(aimAt), v.fov, ui.W, ui.H,
                                    aimW, kick, a, hero.mode, lockNpc, lockCar};
    gridlock_SightRect rectangles[16];
    const auto count = bloodCall<grid_player_sight>(&frame, rectangles, 16);
    for (size_t i = 0; i < count; ++i) {
      const auto &r = rectangles[i];
      ui.rect(r.x, r.y, r.width, r.height, {r.color.r, r.color.g, r.color.b, r.color.a});
    }
    return frame;
  }
  void write(Snap &s) const {
    s.mode = hero.mode;
    s.veh = hero.veh;
    s.shake = shake;
    s.landing=landing;
    s.fabricDust=fabricDust;
    s.playerHit = bloodCall<grid_balance_player_frame>(&balance,s.t,hero.mode,look.fem);
    if (hero.mode == PM_BOARD) {
      s.flags |= SNF_BOARD;
      return;
    }
    s.sk = sk;
    s.pos = hero.mode == PM_FOOT ? base() : hero.p;
    s.vel = hero.v;
    s.up = {0, 1, 0};
    s.heading = hero.yaw;
    s.flags = hero.mode == PM_FOOT && ground ? SNF_GROUND : 0;
    if (hero.mode == PM_RAGDOLL && rag.upT < 0) s.flags |= SNF_BAIL;
    s.item = hero.mode == PM_FOOT && act != A_CLIMB && act != A_VAULT && act != A_FENCE ? hero.weapon | (flashT > 0 ? 16 : 0) : 0;
    s.longAxis = hero.mode == PM_FOOT ? __builtin_bit_cast(vec3,longHold.axis) : vec3{};
    s.smgLoad = hero.mode==PM_FOOT && hero.weapon==WP_SMG && !fps.active() ? fps.reloadU() : 0;
    s.smgDry = fps.dry;
    s.supportGrip = !throwing() && fps.reloadT <= 0 && brace.duck<=0;
    if (hero.mode == PM_FOOT && (hero.weapon >= WP_SMG || longHold.weapon))
      s.item = len(s.longAxis) > .5f ? longHold.weapon | (flashT > 0 ? ITEM_FLASH : 0) : 0;
    s.aim = hero.mode == PM_FOOT && gunOut() ? aimDir * aimW : vec3{0, 0, 0};
    s.boardP = hero.p;
    if (hero.mode == PM_CRAFT && aimW > .25f && gunOut()) s.aim = aimDir, s.item = hero.weapon | (flashT > 0 ? ITEM_FLASH : 0);
    // Keep this discrete in replays, including during a weapon change.
    if ((s.item & 15) == WP_RPG && fps.mag[WP_RPG] <= 0) s.item |= ITEM_EMPTY_TUBE;
    if (hero.mode == PM_CAR && hero.veh >= 0) {
      const Vehicle &c = cars.v[hero.veh];
      if (aimW > .05f && gunOut() && hero.weapon <= WP_SMG) {
        const auto axis = walkPoint(aimDir), up = walkPoint(c.up());
        const auto pose = bloodCall<grid_window_pose>(&axis, &up, aimW, kick, hero.weapon == WP_SMG,
                                                     fps.reloadT > 0 ? fps.reloadU() : 0.f);
        s.aim = walkVec(pose.direction);
        s.sk = drivePose(c, s.aim, pose.raise, pose.pulse);
        if (aimW > .25f) s.item = hero.weapon | (carLeft ? ITEM_LEFT : 0) | (flashT>0 ? ITEM_FLASH : 0);
      } else {
        s.sk = seated(c, look);
        if (throwing()) {  // his arm on the side of the window: up beside the head, then out and away
          const int sh = carLeft ? J_SHL : J_SHR, pm = carLeft ? J_PML : J_PMR;
          const float side = carLeft ? -1.f : 1.f, a = windUp(throwT), z = swingOut(throwT), w = c.s().half.z;
          const vec3 o = c.s().seat, ahead = norm(flat(carView));
          const vec3 wind = c.at({o.x + .22f, o.y + .72f, side * (w - .20f)}), out = c.at({o.x + .34f, o.y + .60f, side * (w + .16f)}) + ahead * .16f;
          vec3 &el = s.sk.j[sh + 1], &ha = s.sk.j[sh + 2];
          const vec3 palm = s.sk.j[pm] - ha;
          ha = lerp(ha, lerp(wind, out, z / std::max(.001f, a + z)), std::min(1.f, a + z));
          el = ik2(s.sk.j[sh], ha, UARM, FARM, c.up() * -.8f + c.right() * (side * .5f));
          s.sk.j[pm] = ha + palm;
        }
      }
    }
    if (hero.mode == PM_BIKE) {
      const Vehicle &c = cars.v[hero.veh];
      s.sk = riderSkel(bikeSnap(c), look, 0);
      s.flags |= bikeFlags(c);
    }
  }
};
static Player player;
// ---- police and gangsters: how they act (what they are is in 53_police.inc) ----
static float pilotRisk(int slot, vec3 &p, vec3 &v) {
  if (slot > NPC_ALL) return -1;
  if (slot == NPC_ALL) {
    if (hero.mode != PM_FOOT && hero.mode != PM_BOARD && hero.mode != PM_RAGDOLL) return 0;
    p = hero.p;
    v = hero.v;
    return .45f;
  }
  const auto &n = life.npc[slot];
  if (!n.on) return 0;
  p = n.p;
  v = n.rag >= 0 ? vec3{0, 0, 0} : n.v;
  return n.rag >= 0 ? .7f : .32f;
}
static vec3 slower(vec3 v, float most) {
  float l = len(v);
  return l > most ? v * (most / l) : v;
}
static vec3 turned(vec3 d, float a) {
  float c = cosf(a), s = sinf(a);
  return {d.x * c - d.z * s, d.y, d.x * s + d.z * c};
}  // about the vertical, positive to the right

// ---- people ----
int Police::person(int role, vec3 p, float yaw, int weapon, int un) {
  for (int k = 0; k < LAW_N; k++)
    if (!a[k].on) {
      Actor n;
      n.on = true;
      n.role = role;
      n.id = 20000 + (++ids % 9000);
      n.p = p;
      n.p.y = W.ground(p.x, p.z, p.y + .8f).y;
      n.yaw = yaw;
      n.dir = yawDir(yaw);
      n.weapon = weapon;
      n.unit = un;
      n.hp = role == AR_SWAT ? 1.1f : .6f;
      n.fire = r.r(.4f, 1.3f);
      n.phase = r.r(0, 6);
      n.job = Actor::HUNT;
      n.hostile = true;
      n.look = roleLook(RL_COP, r);
      if (role == AR_SWAT) {
        n.look.hatT = 7;
        n.look.hat = n.look.top = rgb(0x14161a);
        n.look.pants = rgb(0x181a1f);
        n.look.suit = Bodies::SU_DENIM, n.look.topT = 2, n.look.longS = true, n.look.hairT = 3, n.look.beard = 0;  // nothing under the helmet that could stick out
        n.look.top = rgb(0x1d2025);
        n.look.top2 = rgb(0x0c0d10);
        n.look.wear = WR_BELT;
        n.look.baggy = 1.3f;
        n.look.shoeT = 2;
        n.look.shoe = rgb(0x0e0e10);
        n.look.glasses = true;
        n.look.belly = 0;
      }
      a[k] = n;
      auto &o = life.npc[NPC_N + k];
      o = {};
      o.on = true;
      o.id = n.id;
      o.voiceRole = role == AR_THUG ? 2u : 1u;
      o.hp = n.hp;
      o.p = n.p;
      o.yaw = yaw;
      dress(k, n.look);
      return k;
    }
  return -1;
}
void Police::dress(int k, const Look &l) { a[k].look = life.npc[NPC_N + k].look = faces[a[k].id & 63] = l; }
int Police::thug(vec3 p, float yaw, int weapon, const Look &k, bool hostile, float hp) {
  int i = person(AR_THUG, p, yaw, weapon);
  if (i < 0) return -1;
  dress(i, k);
  a[i].hostile = hostile;
  a[i].job = hostile ? Actor::HUNT : Actor::BEAT;
  a[i].hp = hp;
  return NPC_N + i;
}
void Police::drop(int k) {
  Actor &n = a[k];
  if (n.rag >= 0) ragOf[n.rag] = -1;
  n.on = false;
  n.rag = -1;
  life.npc[NPC_N + k].on = false;
}
void Police::say(Actor &n, const char *s, float t) {
  if (n.sayT > 0) return;
  n.say = s;
  n.sayT = t;
  if (len(n.p - hero.p) < 30) noiseAt(SX_SHOUT, n.p + vec3{0, 1.6f, 0}, .5f, n.look.fem ? 1.5f : r.r(.86f, 1.05f));
}

// Speech uses the same slot and identity as the animated actor. Carry the
// chosen line back before act() mirrors the actor into Life on the next step.
bool Police::actorCue(Actor &n, unsigned cue) {
  if (!cue || !n.on || n.out || n.hp <= 0 || n.blood <= 0) return false;
  auto &o = life.npc[NPC_N + (&n - a)];
  o.voiceRole = n.role == AR_THUG ? 2u : 1u;
  o.p = n.p;
  o.hp = n.hp;
  o.sayT = std::max(0.f, n.sayT);
  if (!life.voiceCue(o, cue)) return false;
  n.say = o.say;
  n.sayT = o.sayT;
  return true;
}
bool Police::officerCue(Actor &n, OfficerEvent event, float damage) {
  if (n.role == AR_THUG || n.team || snd.streetAudio.takes.empty()) return false;
  gridlock_EmergencyOfficer s{};
  s.now = gTime;
  s.hp = n.hp;
  s.distance = len(n.p - hero.p);
  s.speed = len(flat(hero.v));
  s.unseen = unseen;
  s.armed = armed;
  s.speech = n.sayT;
  s.hold = n.hold;
  s.id = n.id;
  s.stars = hero.stars();
  s.event = event;
  s.active = n.on && !n.out && !hero.dead && !hero.busted && (n.rag < 0 || event == HURT);
  s.sees = n.sees;
  s.driver = hero.riding();
  s.gun = hero.weapon >= WP_PISTOL;
  s.helper = aid.officer == n.id;
  s.contact = aid.contact;
  s.responding = n.unit >= 0 && n.unit < UNITS && u[n.unit].task == Squad::ANSWER && n.job == Actor::BEAT;
  s.damage = damage;
  s.colleague = s.witness = 200;
  if (event == OBSERVE && !s.stars && s.active && !s.helper && s.speech <= 0) {
    for (const auto &other : a)
      if (other.on && !other.out && other.role != AR_THUG && &other != &n && other.rag < 0)
        s.colleague = std::min(s.colleague, len(other.p - n.p));
    if (s.responding)
      for (const auto &other : life.folk())
        if (Life::up(other) && !other.puppet && (other.mode == Life::M_GAWK || other.act == Life::AC_COPS))
          s.witness = std::min(s.witness, len(other.p - n.p));
  }
  auto &o = life.npc[NPC_N + (&n - a)];
  return actorCue(n, bloodCall<grid_emergency_officer>(&o.emergency, &s));
}

int Police::held(int k, mat4 &X) const {
  const Actor &n = a[k];
  const Snap *s = player.lastPose;
  memset(X.m, 0, sizeof X.m);
  if (!s || s->npc[NPC_N + k].id != n.id) return -1;
  NpcS was = s->npc[NPC_N + k];
  was.p = n.p;  // he may have walked on within this tick
  vec3 axis;
  const auto &look=faces[n.id & 63];
  const Skel body = was.balance.zone ? personSkel(was,look,*s,&axis) : npcSkel(was,look,*s,&axis);
  return Player::itemAt(body, was.item, axis, X) ? was.item & 15 : -1;
}
void Police::disarm(int k, vec3 push) {
  Actor &n = a[k];
  if (pitInfantry() || n.weapon==WP_PISTOL || n.weapon==WP_SMG) {  // from the last rendered grip
    mat4 X;
    const int shown = held(k, X);
    const gridlock_QuarryHold hold{{X.m[12], X.m[13], X.m[14]}, {X.m[0], X.m[1], X.m[2]}, {X.m[8], X.m[9], X.m[10]},
                                   Life::pedVec(n.p), Life::pedVec(yawDir(n.yaw)), Life::pedVec(n.v), Life::pedVec(push), n.weapon, shown, n.out};
    const auto d = pitInfantry() ? bloodCall<grid_quarry_disarm>(&hold) : bloodCall<grid_street_disarm>(&hold);
    if (d.on)
      debris.b[debris.add(DEB_GUN + n.weapon, Life::lifeVec(d.at), qmul(qbasis(Life::lifeVec(d.barrel), Life::lifeVec(d.up)), qaxis({1, 0, 0}, -PI / 2)),
                          Life::lifeVec(d.off), Life::lifeVec(d.half), d.mass, Life::lifeVec(d.v), Life::lifeVec(d.w), {1, 1, 1}, -1)].round = pitInfantry();
    n.weapon = d.next, n.aim = 0;
    return;
  }
  if (n.weapon == WP_BAT) {
    const vec3 f = yawDir(n.yaw), side{-f.z, 0, f.x}, half{.32f, .03f, .03f};
    debris.add(DEB_GUN + n.weapon, n.p + vec3{0, 1.1f, 0} + f * .35f + side * .2f, qaxis({0, 1, 0}, -n.yaw), {half.x * .6f, 0, 0}, half, 3.f,
               n.v + flat(push) + side * .7f + vec3{0, .8f, 0}, r.dir() * 5.f, {1, 1, 1}, -1);
  }
  if (!n.out) n.weapon = WP_FISTS, n.aim = 0;
}
bool Police::limp(int k) {  // a body of his own to fall with, if one is free
  for (int i = 0; i < RAG_ALL - RAG_N && a[k].rag < 0; i++)
    if (ragOf[i] < 0) a[k].rag = i, ragOf[i] = k;
  return a[k].rag >= 0;
}
// Somebody strikes or shoots one of them. dmg 0..1 of an ordinary man's health.
void Police::hit(int k, vec3 at, vec3 dv, float dmg, bool bullet, int zone, const Skel *observed) {
  Actor &n = a[k];
  if (!n.on) return;
  n.struck = gTime;
  const gridlock_ImpactFrame frame{Life::pedVec(n.p),Life::pedVec(dv),gTime,n.yaw,n.look.scale,
                                   dmg,zone,bullet,n.look.fem,observed!=nullptr,n.rag>=0,
                                   Life::pedVec(at-(observed?observed->j[J_PELVIS]:n.p))};
  const gridlock_ArmedContact contact{Life::pedVec(n.v),n.hp,n.stun,n.downT,n.criedAt,
                                     n.role==AR_SWAT,n.role==AR_THUG,n.hostile,n.out,n.team!=0,n.weapon==WP_PISTOL,n.pitch};
  const auto impact=bloodCall<grid_armed_impact>(&n.balance,&frame,&contact);
#ifdef GAME_TEST
  if (bullet && player.hitPerson==NPC_N+k) player.hitStaggered=impact.staggered;
#endif
  n.hp=impact.hp;
  n.react = 1;
  n.hold = 0;
  n.duck = 0;
  if (impact.hunt) {
    n.hostile = true;
    n.job = Actor::HUNT;
  }
  if (impact.release) disarm(k,Life::lifeVec(impact.disarm));
  if (impact.fell) {
    n.out = true;
    if (n.team) war.fell(n.team);
    disarm(k,Life::lifeVec(impact.disarm));
    if (n.unit >= 0) u[n.unit].t = 0;
    n.unit = -1;
  }
  if (n.out) n.sayT = 0;
  if (impact.cry && !n.out && n.blood > 0) {
    n.criedAt = gTime;
    const auto sound = r.chance(.35f) ? SX_AGONY : SX_HURT;
    if (!officerCue(n, HURT, dmg) && !snd.streetAudio.active(n.id, gTime)) noiseAt(sound, at, .9f, voiceOf(n.look,n.id));
  }
  if (impact.start_fall && limp(k))
    rag[n.rag].start(impact.observed ? *observed : walkSkel(n.p,n.yaw,n.phase,n.sp,0,0,false,n.look,n.id),n.v);
  if (n.rag >= 0) {
    n.balance={};
    Ragdoll &g = rag[n.rag];
    if (g.upT >= 0) g.start(g.skel(n.look), {0, 0, 0});
    bullet ? g.pierce(at, dv, DT, 0, impact.staggered) : g.hit(at, dv);
  } else {
    n.v=Life::lifeVec(impact.velocity);
    n.stun=balanceSpace(n.balance,impact.probe,impact.stun);
    n.downT=impact.down_time;
    n.swing = -1;
  }
}

vec3 Police::outOfCars(vec3 p, float r) {
  for (auto &c : cars.v) {
    if (!c.on || fabsf(c.p.x - p.x) > 7 || fabsf(c.p.z - p.z) > 7 || !carNear(c, p, r)) continue;
    vec3 l = c.local(p), h = c.s().half;
    if (l.y > c.s().cy + h.y || l.y < -1.6f || fabsf(l.x) > h.x + r || fabsf(l.z) > h.z + r) continue;
    float x = h.x + r - fabsf(l.x), z = h.z + r - fabsf(l.z);
    if (x < z)
      l.x += sgn(l.x) * x;
    else
      l.z += sgn(l.z) * z;
    vec3 q = c.at(l);
    p.x = q.x;
    p.z = q.z;
  }
  return p;
}
// Which way to walk to get on in direction d: straight on, or along whatever stands in the way.
vec3 Police::course(Actor &n, vec3 d, float L) {
  vec3 o = n.p + vec3{0, .75f, 0};
  auto open = [&](vec3 w, float l) { return W.ray(o, w, l, true) >= l && carsRay(o, w, l) >= l; };
  if (open(d, L)) {
    n.turn = 0;
    return d;
  }
  const int s0 = n.turn ? n.turn : open(turned(d, .9f), 2.6f) ? 1 : -1;
  for (float g : {.5f, .95f, 1.4f, 1.9f, 2.5f})
    for (int s : {s0, -s0}) {
      if (s != s0 && n.turn) continue;
      vec3 w = turned(d, g * s);
      if (open(w, 1.5f)) {
        n.turn = s;
        return w;
      }
    }
  n.turn = -s0;
  return -d;
}
void Police::go(Actor &n, vec3 to, float sp, float dt, bool face) {
  vec3 e = flat(to - n.p), w{0, 0, 0};
  float l = len(e);
  if (l > .12f && sp > 0 && n.stun <= 0) {
    if ((n.probe -= dt) <= 0) {
      n.probe = .12f;
      n.dir = course(n, e / l, std::min(l, 3.2f));
    }
    w = n.dir * std::min(sp, l * 4);
  }
  if (n.limpT > 0) w = slower(w, 1.45f);
  n.v = lerp(flat(n.v), w, 1 - expf(-7 * dt));
  vec3 step{};
  if (n.balance.travel>0)
    step=Life::lifeVec(bloodCall<grid_balance_stride>(&n.balance,gTime,dt,n.yaw));
  vec3 q = n.p + step + n.v * dt, nn;
  for (int i = 0; i < LAW_N; i++)
    if (a[i].on && !a[i].out && &a[i] != &n) {
      vec3 s = flat(q - a[i].p);
      float m = len(s);
      if (m < .62f && m > .01f) q += s * ((.62f - m) * .12f / m);
    }
  W.collide(q, .3f, .45f, 1.6f, nn);
  q = outOfCars(q, .3f);
  n.v = slower(flat(q - (n.p + step)) / dt, 9);
  q.y = n.p.y;
  float g = W.ground(q.x, q.z, n.p.y + .5f).y;
  q.y = g > n.p.y ? g : std::max(g, n.p.y - 7 * dt);
  n.p = q;
  n.sp = len(n.v);
  n.phase += n.sp * dt * TAU / strideOf(n.sp);
  if (face && n.sp > .3f) n.yaw = lerpAng(n.yaw, atan2f(n.v.z, n.v.x), 1 - expf(-9 * dt));
}

// ---- fighting ----
// Where to aim: at his chest, or at the car he sits in, or at one of its tyres.
vec3 Police::mark(bool tyre) {
  if (hero.veh < 0 || hero.mode != PM_CAR) return hero.p + vec3{0, hero.mode == PM_RAGDOLL ? .3f : hero.mode == PM_BIKE ? 1.0f : 1.15f, 0};
  const Vehicle &c = cars.v[hero.veh];
  return tyre ? c.at(wheelHub(c.kind, 2 + r.i(2), c.susp[2], nullptr)) : c.at({r.r(-.6f, .5f), c.s().cy + .25f, 0});
}
bool Police::lineFree(vec3 o, vec3 to, int self) {
  vec3 d = to - o;
  float L = len(d);
  d = d / std::max(L, .1f);
  if (!W.clear(o, to)) return false;
  for (int i = 0; i < NPC_ALL; i++) {
    const auto &n = life.npc[i];
    if (!n.on || i == self) continue;
    vec3 e = n.p + vec3{0, 1, 0} - o;
    float t = dot(e, d);
    if (t < .3f || t > L - .4f) continue;
    e -= d * t;
    if (e.x * e.x + e.z * e.z < .2f && fabsf(e.y) < 1.1f) return false;
  }
  int c = -1;
  float t = carsRay(o, d, L, &c);
  return t > L - 1.5f || c == hero.veh;
}
void Police::shoot(int k) {
  Actor &n = a[k];
  const bool smg = n.weapon == WP_SMG, tyre = hero.stars() >= 4 && n.role != AR_THUG && r.chance(.35f);
  vec3 to = mark(tyre), f = yawDir(n.yaw), o = eye(n) + f * .62f + vec3{-f.z, 0, f.x} * .14f - vec3{0, .14f, 0};
  if (n.rag >= 0) o = rag[n.rag].p[J_SHR] + norm(to - rag[n.rag].p[J_SHR]) * .62f;
  float d = len(to - o), hv = len(hero.riding() ? hero.v * .5f : hero.v),
        ok = lerp(.42f, .10f, sat((d - 4) / 26)) *
             (hv > 5      ? .5f
              : hv > 2.5f ? .75f
                          : 1) *
             (smg ? .62f : 1) * (n.shots == 0 ? .25f : 1) * (n.rag >= 0 ? .55f : 1) *
             (dot(norm(flat(n.p - hero.p)), norm(flat(hero.look) + vec3{1e-3f, 0, 0})) < .3f ? .5f : 1);  // from behind his back they seldom hit
  n.shots++;
  n.flash = .05f;
  n.kick = 1;
  vec3 e = norm(to - o), sd{-e.z, 0, e.x};
  if (!r.chance(ok)) to += sd * (r.r(.5f, 1.3f) * (r.chance(.5f) ? 1 : -1)) + vec3{0, r.r(-.1f, .7f), 0};
  e = norm(to - o);
  noiseAt(smg ? SX_SMG : SX_SHOT, o, .75f, r.r(.9f, 1.02f));
  fx.flash(o + e * .2f, e);
  gEvents.push(EV_SHOT, o, 1, NPC_N + k, n.role == AR_THUG ? DR_GANG : DR_COP);
  float t = player.bullet(o, e, 70, (smg ? .13f : .22f) * (hero.mode == PM_CAR ? .5f : 1.f), n.role == AR_THUG ? DR_GANG : DR_COP, NPC_N + k);
  if (tyre && hero.veh >= 0)
    for (int w = 0; w < 4; w++)
      if (len(o + e * t - cars.v[hero.veh].at(wheelHub(cars.v[hero.veh].kind, w, .4f, nullptr))) < .5f && r.chance(.3f)) puncture(hero.veh, w);
}
// Fists, a bat or a nightstick: two at a time come close, the others wait around him.
void Police::brawl(int k, vec3 h, float d, float dt) {
  Actor &n = a[k];
  const bool bat = n.weapon != WP_FISTS;
  const gridlock_BrawlFrame frame{dt, d, n.swing, n.fire, n.stun, n.blow, melee, bat, n.role == AR_THUG};
  const auto plan = bloodCall<grid_pursuit_brawl>(&frame);
  n.aim = damp(n.aim, 0, 10, dt);
  vec3 e = norm(flat(h - n.p) + vec3{1e-3f, 0, 0});
  if (n.swing >= 0) {
    n.swing = plan.swing;
    go(n, n.p + e * plan.radius, plan.speed, dt, false);
    // Movement resolves ground height before the contact is applied.
    if (plan.damage > 0 && fabsf(hero.p.y - n.p.y) < 1.1f && !hero.dead && hero.mode != PM_CAR) {
      hero.hurt(plan.damage);
      hurtT = 0;
      player.shake = std::max(player.shake, .16f);
      snd.play(SX_PUNCH, .8f, 0, bat ? .8f : r.r(.95f, 1.1f));
      gEvents.push(EV_PUNCH, h + vec3{0, 1.3f, 0}, 1, PED_HERO, n.role == AR_THUG ? DR_GANG : DR_COP);
      if (bat && r.chance(.22f) && hero.mode == PM_FOOT) player.thrown(e * 3.4f + vec3{0, .8f, 0});
    }
    if (plan.finish) {
      n.swing = -1;
      n.fire = plan.chain && r.chance(.6f) ? .05f : r.r(.55f, 1.5f);
      n.blow = bat ? 4 : n.fire < .1f ? n.blow + 1 : 0;
    }
    return;
  }
  if (plan.reserve) ++melee;
  const vec3 target = plan.chase ? h : h - turned(e, sinf(gTime * .35f + k * 2.4f)) * plan.radius;
  n.yaw = lerpAng(n.yaw, atan2f(e.z, e.x), 1 - expf(-(d < 4 ? 9 : 0) * dt));
  go(n, target, plan.speed, dt, plan.chase);
  n.fire = plan.fire;
  if (plan.start) {
    n.swing = plan.swing;
    n.blow = plan.blow;
    snd.play(SX_SWING, .4f, 0, bat ? .8f : 1.1f);
  }
}
void Police::shootout(int k, vec3 h, float d, float dt) {
  Actor &n = a[k];
  const float R = n.weapon == WP_SMG ? 20.f : 16.f;
  vec3 e = norm(flat(h - n.p) + vec3{1e-3f, 0, 0});
  const bool lostCover = n.cover >= 0 && !n.sheltered();
  const gridlock_PositionFrame state{
      dt, d, R, n.stun, n.duck, n.think, flankT, n.sees, lostCover, n.job == Actor::POST,
      hero.mode == PM_FOOT, flanker < 0, shooters > 0};
  const auto position = bloodCall<grid_pursuit_position>(&state);
  const bool ready = position.ready;
  n.aim = damp(n.aim, position.aim, 9, dt);
  if (lostCover) n.cover = -1;
  bool newFlank = false;
  if (position.try_flank) {
    const float s = k & 1 ? 1.f : -1.f, far_ = position.radius;
    for (float q : {s, -s})
      if (vec3 to = h + turned(e * -1.f, q * 1.75f) * far_; W.clear(to + vec3{0, 1.3f, 0}, h + vec3{0, 1.3f, 0}) && fabsf(W.ground(to.x, to.z, h.y + .6f).y - h.y) < .6f) {
        flanker = k, flankT = 5.5f, n.post = to, n.post.y = W.ground(to.x, to.z, h.y + .6f).y, n.cover = -1, newFlank = true;
        break;
      }
    if (flanker < 0) flankT = 1.5f;  // no way round here
  }
  const bool round = flanker == k;
  if (round && len(flat(n.post - n.p)) < 1.f) flanker = -1, flankT = 7;
  n.duck = newFlank ? position.flank_duck : position.duck;
  n.think = round ? position.flank_think : position.think;
  if (n.think <= 0) {  // behind a car, a step aside, or closer
    n.think = r.r(1.1f, 2.3f);
    n.cover = -1;
    const vec3 m = mark(), tall{0, 1.38f, 0};
    n.post = n.p + e * position.advance;
    auto clearAt = [&](vec3 q) { return lineFree(q + tall + norm(m - q - tall) * .5f, m, NPC_N + k); };
    if (!clearAt(n.post) || r.chance(.6f))
      for (int i = 0; i < 6; i++) {
        vec3 q = n.p + turned(e, ((i + n.id) & 1 ? 1.4f : -1.4f)) * (1.2f + i * .9f) + e * r.r(-1.5f, 1.5f);
        if (len(q - h) > 4 && clearAt(q)) {
          n.post = q;
          break;
        }
      }
    float best = 12;
    if (n.job != Actor::POST)
      for (auto &c : cars.v)
        if (c.on && c.id != hero.veh && c.s().cls == VC_CAR && len(c.v) < .5f && !c.wrecked && len(c.p - n.p) < 14) {
          vec3 w = norm(flat(c.p - h)), q = c.p + w * (fabsf(dot(w, c.fwd())) * c.s().half.x + fabsf(dot(w, c.right())) * c.s().half.z + .55f) +
                                            turned(w, PI / 2) * ((k % 4 - 1.5f) * .95f);
          float g = len(flat(q - n.p)), x = len(flat(q - h));
          const float score = bloodCall<grid_pursuit_cover_score>(g, x, R, best);
          if (score < 0) continue;
          q.y=W.ground(q.x,q.z,n.p.y+.55f).y;
          if (fabsf(n.p.y-q.y)>.54f || !W.clear(n.p+tall,q+tall)) continue;
          // Low ray must hit this vehicle, high ray must be free.
          const vec3 low=q+vec3{0,.74f,0};
          if (carRay(c,low,norm(m-low),4)>=4 || !clearAt(q)) continue;
          bool taken=false;
          for (const Actor &u:a)
            if (&u!=&n && u.on && !u.out && u.cover==c.id && u.coverGen==c.gen && len(u.post-q)<1.25f) taken=true;
          if (taken) continue;
          if (score>=best) continue;
          best=score;
          n.post=q;
          n.cover=c.id;
          n.coverGen=c.gen;
          n.parked=c.p;
        }
  }
  n.footing.update(n.yaw, n.sp, dt);
  const gridlock_EngageFrame frame{
      dt, d, R, len(flat(n.post - n.p)), n.sp, n.aim, n.fire, n.think, n.duck,
      hero.stars(), shooters, n.sees, ready, n.cover >= 0, round, n.job == Actor::POST,
      n.role == AR_SWAT, n.role == AR_THUG, hero.dead || hero.busted || hero.mode == PM_RAGDOLL};
  const auto plan = bloodCall<grid_pursuit_engage>(&frame);
  n.crouch = damp(n.crouch, plan.crouch, 6, dt);
  if (plan.pursue) {
    go(n, n.job == Actor::POST ? n.p : h, plan.speed, dt);
    return;
  }
  n.yaw = lerpAng(n.yaw, atan2f(e.z, e.x), 1 - expf(-10 * dt));
  go(n, n.job == Actor::POST ? n.p : n.post, plan.speed, dt, round);
  vec3 m = mark();
  n.pitch = damp(n.pitch, atan2f(m.y - eye(n).y + .1f, std::max(1.f, d)), 9, dt);
  n.at = m;
  n.fire = plan.fire;
  if (plan.check_line) {
    n.open = lineFree(eye(n) - vec3{0, .24f, 0}, m, NPC_N + k);
    if (!n.open) {
      n.fire = plan.blocked_wait;
      n.think = plan.rethink;
      return;
    }
    shoot(k);
    gridlock_Rng random{r.s};
    const auto cadence = bloodCall<grid_pursuit_after_shot>(&random, n.blow, n.weapon == WP_SMG, n.cover >= 0, n.duck);
    r.s = random.s;
    n.blow = cadence.blow;
    n.fire = cadence.fire;
    n.duck = cadence.duck;
  }
  if (n.fire < 1.0f && n.aim > .5f && n.open) shooters++;
}

// His round: along the pavement, now and then a stop to look about. Never over the road, and never standing in it.
void Police::stroll(Actor &n, float d, float dt) {
  const auto &net = life.net;
  auto off = [&](int i) {
    const auto &q = net.link[i];
    return len(flat(n.p - q.p - q.d * clampf(dot(n.p - q.p, q.d), 0, q.len)));
  };
  if (n.block < 0 || n.block >= (int)net.link.size() || off(n.block) > 9) {
    n.block = net.find(n.p, 40);
    if (n.block < 0) {
      go(n, n.p, 0, dt);
      return;
    }
  }
  const auto *q = &net.link[n.block];
  float s = dot(n.p - q->p, q->d);
  if (s > q->len - 1.2f) {
    int b = q->rev, c = 0;
    for (int o : net.node[q->b].out)
      if (o != q->rev && net.link[o].kind != WalkNet::CROSS && r.i(++c) == 0) b = o;
    n.block = b;
    q = &net.link[b];
    s = std::max(0.f, dot(n.p - q->p, q->d));
  }
  n.beat -= dt;
  if (n.beat < -9) n.beat = off(n.block) < 2.5f && q->kind != WalkNet::CROSS ? r.r(4, 14) : -5;
  go(n, n.beat > 0 ? n.p : q->p + q->d * std::min(q->len, s + 2.5f) + WalkNet::side(q->d) * lerp(q->lo, q->hi, .3f + .4f * ((n.id & 7) / 7.f)), 1.25f, dt);
  if (n.beat > 0 && d < 12) {
    vec3 e = flat(hero.p - n.p);
    n.yaw = lerpAng(n.yaw, atan2f(e.z, e.x), 1 - expf(-3 * dt));
  }
}
gridlock_PursuitPatient Police::patient(const Life::Npc &n) {
  return {Player::walkPoint(n.p), n.id, n.hp, n.bleed, n.limp,
          n.rag >= 0 || n.mode == Life::M_DOWN, n.on && !n.puppet, n.sp};
}
bool Police::assist(Actor &n, float dt) {
  if (!aid.officer || n.id != aid.officer || aid.slot < 0 || aid.slot >= NPC_N) return false;
  auto &civilian = life.npc[aid.slot];
  const auto person = patient(civilian);
  const auto at = Player::walkPoint(n.p);
  const auto plan = bloodCall<grid_pursuit_care>(&aid, &person, &at, n.yaw, dt, W.clear(eye(n), civilian.p + vec3{0, .5f, 0}));
  if (!plan.attend) return false;
  n.yaw = plan.yaw;
  go(n, civilian.p, plan.speed, dt);
  if (plan.finish) {
    civilian.bleed = plan.bleed;
    civilian.limp = plan.limp;
    if (civilian.rag >= 0) life.rag[civilian.rag].bleed = plan.bleed;
  }
  return true;
}
void Police::act(int k, float dt) {
  Actor &n = a[k];
  auto &o = life.npc[NPC_N + k];
  n.t += dt;
  if (n.bleed > 0 && !n.out) {
    n.blood = std::max(0.f, n.blood - n.bleed * dt);
    if (n.bleed < MORTAL) n.bleed = std::max(0.f, n.bleed - (.00008f + .012f * n.bleed) * dt);
    if (n.rag < 0 && n.blood < .62f) hit(k, n.p + vec3{0, 1.15f, 0}, yawDir(n.yaw) * 3.6f + n.v * .3f, 0, true);
    if (n.rag >= 0) rag[n.rag].blood = n.blood, rag[n.rag].bleed = n.bleed, rag[n.rag].tone = std::min(rag[n.rag].tone, smooth(.04f, .38f, n.blood));
    if (n.blood <= 0 || (n.rag >= 0 && n.blood < .40f)) {  // his senses leave him
      gBledOut += gMine[n.id & 1023] > gTime - 180 && gMine[n.id & 1023] > 0;
      hit(k, rag[std::max(0, n.rag)].p[J_PELVIS], {0, -.1f, 0}, n.hp + .01f, false);
    }
  }
  gridlock_PursuitClock timers{n.react, n.stun, n.limpT, n.kick, n.flash, n.sayT, n.downT, false, false, false};
  bloodCall<grid_pursuit_clock>(&timers, dt, n.out, n.team != 0);
  n.react = timers.react;
  n.stun = timers.stun;
  n.limpT = timers.limp;
  n.kick = timers.kick;
  n.flash = timers.flash;
  n.sayT = timers.speech;
  if (timers.silent) n.say = nullptr;
  vec3 h = hero.p;
  float d = len(h - n.p);
  if (n.rag >= 0) {
    Ragdoll &g = rag[n.rag];
    g.step(dt);
    fallEffects(g,n.out);
    life.spurt(g, n.id, dt);
    n.p = g.p[0];
    n.p.y = W.ground(n.p.x, n.p.z, n.p.y + .2f).y;
    n.v = {0, 0, 0};
    n.sp = 0;
    if (n.out) {
      n.downT = timers.down;
      if (timers.expired || (timers.visibility && ::unseen(n.p, 18))) {
        drop(k);
        return;
      }
    } else {
      if (g.upT < 0 && n.bleed < MORTAL && n.blood > .5f && g.settled() && (!g.shot || g.t>g.recoverAt(n.hp) + g.abed())) g.rise(true);
      // Down, but not out: he props the gun up and goes on firing.
      const bool can = g.shot && g.upT < 0 && g.t > g.down() + 1.4f && n.gun() && (n.role == AR_THUG ? n.hostile : hero.heat > 0) && !hero.dead && !hero.busted;
      if (can && (k + tick) % 12 == 0) n.sees = d < 34 && W.clear(n.p + vec3{0, .5f, 0}, h + vec3{0, 1.1f, 0});
      n.aim = damp(n.aim, can && n.sees ? 1.f : 0.f, 5, dt);
      if (can) n.at = mark();
      if (g.shot && !n.sees && g.upT < 0 && g.t > g.down() + 1.4f && !(gBodies.severedMask(n.id) & (Bodies::SEV_ARM_L | Bodies::SEV_ARM_R))) {  // nobody to shoot at: he drags himself off
        const float was = g.crawled;
        if (g.crawl(dt * .6f) && fx.bloodOn && (int)(was * 14) != (int)(g.crawled * 14)) fx.stain(g.p[J_PELVIS] + r.dir() * .04f, r.r(.08f, .14f), .7f);
      }
      if (can && n.sees && n.aim > .85f && (n.fire -= dt) <= 0) {
        n.fire = r.r(.8f, 1.5f);
        const vec3 c = g.p[J_CHEST] + vec3{0, .12f, 0};
        if (lineFree(c, mark(), NPC_N + k)) shoot(k);
      }
      if (g.standing()) {
        n.p = g.foot;
        n.yaw = g.yaw;
        ragOf[n.rag] = -1;
        n.rag = -1;
        n.stun = .2f;
      }
    }
  } else if (n.out) {
    n.downT = timers.down;
    n.sp = 0;
    if (timers.expired || (timers.visibility && ::unseen(n.p, 18))) {
      drop(k);
      return;
    }
  } else if (n.team) {
    soldier(k, dt);
  } else {
    const bool law = n.role != AR_THUG, wantd = law ? hero.heat > 0 : n.hostile;
    const float hv = len(flat(hero.v));
    static_assert(Actor::BEAT == 0 && Actor::HUNT == 1 && Actor::BOARD == 2 && Actor::FLEE == 4);
    if (n.unit >= UNITS) n.unit = -1;
    const bool inVehicle = hero.riding() && hero.veh >= 0 && hero.veh < VEH_MAX;
    n.lost += dt;
    if ((k + tick) % 22 == 0) {
      n.sees = d < (law ? 32.f + 4 * hero.stars() : 60.f) && W.clear(eye(n), h + vec3{0, 1.1f, 0});
      if (n.sees) {
        n.lost = 0;
        bool odd = inVehicle && known != cars.v[hero.veh].gen + 1;
        if (law && wantd && (!odd || d < 14 || unseen < 1)) spotted(hero.v);
      }
    }
    // The existing sight check excludes actors behind walls and the separate war teams.
    if (!law && (k + tick) % 22 == 0 && n.sees && d < 14 && !hero.dead && !hero.busted &&
        n.job != Actor::FLEE && !snd.streetAudio.takes.empty()) {
      gridlock_CrewVisit visit{};
      visit.now = gTime;
      visit.distance = d;
      visit.busy = n.sayT > 0 || n.stun > 0 || n.hp < .22f;
      visit.group_busy = gTime >= crewLast && gTime - crewLast < 5.f;
      visit.hostile = n.hostile;
      visit.looking = hv < 1.f && dot(hero.look, n.p - h) > .94f * d;
      visit.aimed = life.aimedAt(o);
      visit.shots = gTime >= crewShot && gTime - crewShot < .7f;
      visit.boarding = n.job == Actor::BOARD && n.unit >= 0;
      if (inVehicle && n.unit >= 0) {
        const auto &squad = u[n.unit];
        visit.stolen = squad.on && squad.car == hero.veh && squad.gen == cars.v[hero.veh].gen;
      }
      for (const Actor &other : a) {
        if (&other == &n || !other.on || other.team || len(other.p - n.p) > 10) continue;
        if (other.role != AR_THUG) visit.police |= !other.out;
        else if (!other.out) visit.ally = true;
        else if (other.downT < 2.5f && W.clear(eye(n), other.p + vec3{0,.45f,0})) visit.fallen = true;
      }
      if (const auto cue = bloodCall<grid_place_crew>(&n.crewVoice, &visit))
        if (actorCue(n, cue)) crewLast = gTime;
    }
    if (d > 115 && ::unseen(n.p, 30)) {
      drop(k);
      return;
    }
    float along = 0, lateral = 0;
    vec3 side{};
    if (inVehicle && hv > 6 && d < 22) {
      const vec3 f = norm(flat(hero.v)), e = flat(n.p - h);
      side = {-f.z, 0, f.x};
      along = dot(e, f);
      lateral = dot(e, side);
    }
    const gridlock_DutyFrame dutyFrame{dt, d, hv, along, lateral, n.unit >= 0 ? len(flat(n.post - n.p)) : 0.f,
                                      n.beat, n.t, n.job, n.id, inVehicle, n.unit >= 0, law, wantd, hero.dead, hero.busted};
    const auto duty = bloodCall<grid_pursuit_duty>(&dutyFrame);
    n.beat = duty.beat;
    if (duty.dodge != 0) {
      n.probe = 0;
      go(n, n.p + side * duty.dodge, duty.speed, dt);
      n.aim = damp(n.aim, 0, 8, dt);
    } else if (duty.flee) {
      const vec3 bad = n.hostile ? h : n.post;
      go(n, n.p + norm(flat(n.p - bad) + vec3{.01f, 0, 0}) * 8.f, duty.speed, dt);
      if (len(n.p - bad) > 50 && ::unseen(n.p, 30)) {
        drop(k);
        return;
      }
    } else if (duty.board) {
      Squad *m = n.unit >= 0 ? &u[n.unit] : nullptr;
      const Vehicle *c = m && m->on && m->car >= 0 && m->car < VEH_MAX ? &cars.v[m->car] : nullptr;
      n.aim = damp(n.aim, 0, 8, dt);
      n.crouch = damp(n.crouch, 0, 8, dt);
      if (!c || !c->on || c->gen != m->gen || c->wrecked || c->driver == DR_PLAYER) {
        n.unit = -1;
        n.job = law ? Actor::HUNT : Actor::BEAT;
      } else {
        vec3 q = c->s().door;
        if (k & 1) q.z = -q.z;
        q = c->at(q);
        float l = len(flat(q - n.p));
        go(n, q, duty.speed, dt);
        if (l < .7f) {
          m->crew++;
          m->still = 0;
          snd.play(SX_DOOR, .3f);
          drop(k);
          return;
        }
        if (duty.overdue && (l > 60 || ::unseen(n.p, 30))) {
          drop(k);
          return;
        }
      }
    } else if (duty.idle) {  // nothing to do: walk the round, or stand and watch
      n.aim = damp(n.aim, 0, 5, dt);
      n.crouch = damp(n.crouch, 0, 5, dt);
      n.hold = 0;
      n.job = duty.job;
      if (assist(n, dt))
        n.aim = 0;
      else if (duty.return_post)
        go(n, n.post, duty.speed, dt);
      else if (!duty.patrol) {
        go(n, n.p, 0, dt);
        if (duty.watch) {
          vec3 e = flat(h - n.p);
          n.yaw = lerpAng(n.yaw, atan2f(e.z, e.x), 1 - expf(-2 * dt));
        }
      } else
        stroll(n, d, dt);
    } else {
      static_assert(Actor::HUNT == 1 && Actor::BOARD == 2 && Actor::POST == 3 && Actor::FLEE == 4);
      static_assert(PM_CAR == 2 && PM_BIKE == 3 && PM_RAGDOLL == 4);
      static int told = 0;
      const auto point = [](vec3 v) -> gridlock_HealthPoint { return {v.x, v.y, v.z}; };
      gridlock_PursuitFoot s{};
      s.position = point(n.p);
      s.hero = point(h);
      s.velocity = point(hero.v);
      s.last = point(last);
      s.id = n.id;
      s.job = n.job;
      s.mode = hero.mode;
      s.stars = law ? hero.stars() : 0;
      s.told = told;
      s.elapsed = n.t;
      s.dt = dt;
      s.distance = d;
      s.speed = hv;
      s.hp = n.hp;
      s.hero_hp = hero.hp;
      s.armed = armed;
      s.fought = fought;
      s.unseen = unseen;
      s.grip = grip;
      s.aim = n.aim;
      s.hold = n.hold;
      s.stun = n.stun;
      s.speech = n.sayT;
      s.law = law;
      s.gun = n.gun();
      s.sees = n.sees;
      s.squad = n.unit >= 0 && u[n.unit].on;
      s.vehicle = inVehicle;
      if (s.vehicle && law) {
        const Vehicle &c = cars.v[hero.veh];
        vec3 dr = c.s().door;
        dr.z = (c.local(n.p).z < 0 ? -1.f : 1.f) * (fabsf(dr.z) - .25f);
        s.door = point(c.at(dr));
      }
      const auto plan = bloodCall<grid_pursuit_foot>(&s);
      const vec3 target{plan.target.x, plan.target.y, plan.target.z};
      n.job = plan.job;
      n.t = plan.elapsed;
      if (plan.flee) {
        if (!law && actorCue(n, n.gun() ? 53 : 57)) crewLast = gTime;
        else say(n, "I'm outta here!");
      }
      if (plan.search) {
        n.hold = n.crouch = n.pitch = 0;
        n.aim = plan.aim;
        n.at = target;
        go(n, target, plan.speed, dt, plan.face);
      } else if (plan.fire) {
        if (plan.taunt && r.chance(.004f) && !officerCue(n, ORDER)) say(n, law ? (r.chance(.5f) ? "Drop the weapon!" : "Police! Get down!") : "Smoke him!");
        shootout(k, target, d, dt);
      } else if (!plan.arrest) {
        const int weapon = n.weapon;
        if (plan.baton) n.weapon = WP_BAT;
        brawl(k, h, d, dt);
        if (plan.baton) n.weapon = weapon;
      } else {
        n.aim = plan.aim;
        n.crouch = n.pitch = 0;
        n.at = mark();
        go(n, target, plan.speed, dt, plan.face);
        if (plan.turn) {
          vec3 e = flat(h - n.p);
          n.yaw = lerpAng(n.yaw, atan2f(e.z, e.x), 1 - expf(-9 * dt));
        }
        if (plan.warn && !officerCue(n, ORDER)) say(n, s.vehicle ? "Out of the car! Now!" : r.chance(.5f) ? "Freeze! Police!" : "Stop right there!");
        // go() has resolved the ground height. The horizontal gap is from before the step.
        if (fabsf(h.y - n.p.y) < plan.height) {
          n.hold = plan.hold;
          if (plan.hint) {
            ++told;
            gDash.hint("Keep moving or you get cuffed", 1.6f);
          }
          if (plan.bust) {
            officerCue(n, CUFF);
            bust();
          }
        } else
          n.hold = plan.release;
      }
    }
  }
  if ((k + tick) % 22 == 0) officerCue(n, OBSERVE);
  o.voiceRole = n.role == AR_THUG ? 2u : 1u;
  o.hp = n.hp;
  o.p = n.p;
  o.v = n.v;
  o.yaw = n.yaw;
  o.sp = n.sp;
  o.rag = n.rag >= 0 ? RAG_N + n.rag : n.out ? RAG_N : -1;
  o.say = n.say;
  o.sayT = std::max(0.f, n.sayT);
  o.react = n.react;
}
void Police::bust() {
  if (hero.busted || hero.dead) return;
  hero.busted = true;
  hero.deadT = 0;
  gEvents.push(EV_BUSTED, hero.p);
  snd.play(SX_DOOR, .8f, 0, 1.6f);
}

// ---- what the law knows ----
int Police::witness(vec3 p) {  // 0: nobody saw it, 1: passers-by, 2: the police
  if (heli.on && !heli.down && len(heli.p - p) < 90 && W.clear(heli.p, p + vec3{0, 1.2f, 0})) return 2;
  for (auto &n : a)
    if (n.on && !n.out && n.role != AR_THUG && len(n.p - p) < 55 && W.clear(eye(n), p + vec3{0, 1.2f, 0})) return 2;
  for (auto &c : cars.v)
    if (c.on && c.kind == VK_POLICE && c.driver > 0 && len(c.p - p) < 70 && W.clear(c.p + vec3{0, 1.3f, 0}, p + vec3{0, 1.2f, 0})) return 2;
  return life.witness(p, 34) > 0;
}
void Police::crime(float stars, int least, vec3 p, bool certain, uint32_t reportedCar) {
  if (cap <= 0 || off) return;
  const int w = certain ? 2 : witness(p);
  if (w == 0 || hero.dead || hero.busted) return;
  if (w == 1) {
    gridlock_Rng state{r.s};
    const auto at = Player::walkPoint(p);
    call = bloodCall<grid_pursuit_report>(&state, &call, &at, reportedCar ? reportedCar : currentCar(), stars, least);
    r.s = state.s;
    return;
  }  // somebody runs to a phone
  raise(stars, least);
  spotted();
}
void Police::spotted(vec3 observedVelocity) {
  lastVelocity = observedVelocity;
  unseen = 0;
  evade = std::max(0.f, evade - .35f);
  last = hero.p;
  known = currentCar();
}
void Police::clear() {
  hero.heat = shown = 0;
  evade = unseen = 0;
  lastVelocity = {};
  call = {};
  aid = {};
  known = 0;
  armed = fought = 0;
  gDash.search = false;
  for (int i = 0; i < UNITS; i++)
    if (u[i].on && u[i].law && u[i].task != Squad::PATROL) {
      u[i].task = Squad::LEAVE;
      u[i].t = 0;
      u[i].pilot.reset();
      if (cars.v[u[i].car].on) cars.v[u[i].car].siren = false;
    }
  for (auto &n : a)
    if (n.on && n.role != AR_THUG) {
      n.hold = 0;
      if (n.job == Actor::POST) n.job = Actor::HUNT;
    }
}
void Police::hear() {
  static_assert(EV_CRASH == 0 && EV_PED_HIT == 1 && EV_SHOT == 3 && EV_JACK == 5 && EV_ENTER == 6 &&
                EV_WRECKED == 10 && EV_EXPLODE == 11 && DR_PLAYER == 0 && DR_COP == 2 && NPC_N == 72 && LAW_N <= 32);
  const size_t count = gEvents.last.size();
  if (!count) return;
  if (count > 256) std::abort();
  gridlock_PursuitAlert alert{{crimeT[0], crimeT[1], crimeT[2], crimeT[3]}, armed, fought};
  gridlock_PursuitActor actors[LAW_N];
  for (int k = 0; k < LAW_N; ++k) {
    const auto &n = a[k];
    actors[k] = {{n.p.x, n.p.y, n.p.z}, n.struck, n.on, n.role == AR_THUG};
  }
  gridlock_PursuitIncident events[256];
  gridlock_PursuitReaction reactions[256]{};
  size_t i = 0;
  for (const auto &e : gEvents.last) {
    if (e.type == EV_SHOT && e.by == DR_PLAYER && len(e.p - hero.p) < 5) crewShot = gTime;
    auto &row = events[i++];
    row = {{e.type, e.p.x, e.p.y, e.p.z, e.mag, e.who, e.by, e.wallNormal.x, e.wallNormal.y, e.wallNormal.z}};
    if (e.type == EV_PED_HIT && e.who >= 0 && e.who < NPC_N) row.thief = life.npc[e.who].thief;
    if (e.who < 0 || e.who >= VEH_MAX) continue;
    const auto &c = cars.v[e.who];
    row.vehicle = true;
    row.own = c.id == hero.veh;
    row.cruiser = c.kind == VK_POLICE;
    row.driver_cop = c.driver == DR_COP;
    row.siren = c.siren;
    row.stolen = c.stolen;
    if (e.type == EV_CRASH && row.driver_cop) {
      vec3 cv = c.v;
      for (const auto &q : u)
        if (q.on && q.car == c.id) cv = q.was;
      const vec3 d = norm(flat(c.p - hero.p) + vec3{1e-3f, 0, 0});
      row.mine = dot(heroV, d);
      row.his = -dot(cv, d);
    }
  }
  const bool riding = hero.riding();
  if (!bloodCall<grid_pursuit_hear>(&alert, actors, LAW_N, events, count, reactions, count, riding, gTime)) std::abort();
  for (int k = 0; k < 4; ++k) crimeT[k] = alert.cooldown[k];
  armed = alert.armed;
  fought = alert.fought;
  i = 0;
  for (const auto &e : gEvents.last) {
    const auto &r = reactions[i++];
    if (r.actor >= 0) {
      const auto &n = a[r.actor];
      vec3 v = e.by == DR_PLAYER && riding ? hero.v : norm(flat(n.p - e.p) + vec3{.01f, 0, 0}) * e.mag;
      hit(r.actor, n.p + vec3{0, .7f, 0}, norm(flat(v) + vec3{.001f, 0, 0}) * e.mag + vec3{0, .15f * e.mag, 0}, r.damage);
    }
    if (r.first.least && (!r.police_witness || witness(e.p) == 2))
      crime(r.first.stars, r.first.least, e.p, r.first.certain, r.describe_car ? cars.v[e.who].gen + 1 : 0);
    if (r.second.least) crime(r.second.stars, r.second.least, e.p, r.second.certain);
    if (r.blast)
      for (int k = 0; k < LAW_N; ++k)
        if (r.blast & (1u << k)) {
          vec3 d = a[k].p + vec3{0, .9f, 0} - e.p;
          float l = len(d);
          hit(k, a[k].p + vec3{0, .8f, 0}, norm(d) * (12 - l) + vec3{0, 4, 0}, 1.3f - l * .13f);
        }
  }
}
void Police::watch(float dt) {
  static int told = 0;
  const bool inactive = hero.dead || hero.busted;
  bool reported = false;
  if (call.delay > 0) {
    const auto reply = bloodCall<grid_pursuit_receive>(&call, dt, hero.heat, unseen, cap, inactive || off || apart());
    hero.heat = reply.heat;
    reported = reply.locate;
  }
  const int st = inactive ? 0 : hero.stars();
  gridlock_PursuitAlert alert{{crimeT[0], crimeT[1], crimeT[2], crimeT[3]}, armed, fought, talkT, shown, unseen,
                               evade, spawnT, blockT, heliT, quick, told};
  const bool wantedNow = bloodCall<grid_pursuit_alert>(&alert, dt, hero.heat, st, hero.weapon >= WP_PISTOL && player.aiming,
                                                       inactive, reported);
  for (int k = 0; k < 4; k++) crimeT[k] = alert.cooldown[k];
  armed = alert.armed;
  fought = alert.fought;
  talkT = alert.talk;
  if (!wantedNow) {
    if (alert.clear) clear();
    return;
  }
  if (reported) {
    last = Player::walkVec(call.at);
    lastVelocity = {};
    known = call.car;
  } else if (alert.started) {
    last = hero.p;
    known = currentCar();
  }
  unseen = alert.unseen;
  evade = alert.evade;
  quick = alert.quick;
  spawnT = alert.spawn;
  blockT = alert.block;
  heliT = alert.heli;
  shown = alert.shown;
  told = alert.told;
  if (alert.raised) {
    snd.play(SX_STAR, .7f);
    static const char *up[] = {"",
                               "All units, disturbance reported. Officers on foot respond.",
                               "Suspect is running. Send patrol cars.",
                               "Officers need assistance! Set up roadblocks.",
                               "Air support is on the way. Armored units, move in.",
                               "Every available unit. Stop him at any cost."};
    if (alert.radio) gDash.talk("DISPATCH", up[st]);
    if (alert.hint) gDash.hint("Break line of sight. Switch cars unseen or leave the search circle.");
  }
  // out of sight he is looked for in a circle that grows; when he has been gone long enough, or has another car, they give up

  const bool riding = hero.riding() && hero.veh >= 0;
  gridlock_Search s{known, unseen, evade};
  gDash.searchT = evade;
  const bool escaped = bloodCall<grid_search>(&s, st, riding, riding ? cars.v[hero.veh].gen + 1 : 0,
                                               len(flat(hero.p - last)), dt);
  known = s.known;
  unseen = s.unseen;
  evade = s.evade;
  gDash.search = s.searching;
  gDash.searchAt = last;
  gDash.searchR = s.radius;
  if (escaped) {
    if (talkT <= 0) gDash.talk("DISPATCH", "We lost him. All units, resume patrol.");
    talkT = 6;
    clear();
  }
}

// ---- cars ----
int Police::unit(int kind, vec3 p, float yaw, int crew, int task) {
  int i = 0;
  while (i < UNITS && u[i].on) i++;
  if (i == UNITS) return -1;
  if (kind == VK_VAN)
    while (((cars.gens + 1) * 2654435761u) >> 17 & 3) cars.gens++;  // a plain van without a plumber's name on it
  int c = cars.spawn(kind, p, yaw, task == Squad::BLOCK ? VM_PARKED : VM_SIM, kind == VK_POLICE ? vec3{-1, 0, 0} : vec3{.016f, .018f, .024f});
  if (c < 0) return -1;
  Vehicle &v = cars.v[c];
  v.driver = DR_COP;
  v.mission = true;
  v.engine = true;
  v.siren = task != Squad::PATROL;
  if (task != Squad::BLOCK) v.v = v.fwd() * 11;
  for (float &w : v.wv) w = 11 / v.s().wheelR;
  Squad n;
  n.on = true;
  n.car = c;
  n.gen = v.gen;
  n.crew = crew;
  n.task = task;
  n.fire = r.r(1, 3);
  n.weapon = kind == VK_POLICE ? WP_PISTOL : WP_SMG;
  u[i] = n;
  return i;
}
int Police::gang(int kind, vec3 p, float yaw, int crew, int weapon) {
  int i = unit(kind, p, yaw, crew, Squad::CHASE);
  if (i < 0) return -1;
  u[i].law = false;
  u[i].weapon = weapon;
  Vehicle &c = cars.v[u[i].car];
  c.driver = DR_GANG;
  c.siren = false;
  c.col = cars.paintFor(kind);
  return u[i].car;
}
void Police::enlist(int car, int crew) {
  for (auto &q : u)
    if (!q.on) {
      Squad n;
      n.on = true;
      n.law = false;
      n.boots = true;
      n.car = car;
      n.gen = cars.v[car].gen;
      n.crew = crew;
      n.weapon = WP_FISTS;
      n.fire = 9;
      q = n;
      cars.v[car].driver = DR_GANG;
      return;
    }
}
void Police::callOff() {
  for (auto &q : u)
    if (q.on && !q.law) {
      q.on = false;
      Vehicle &c = cars.v[q.car];
      if (c.on && c.gen == q.gen && c.driver == DR_GANG) {
        c.driver = DR_NONE;
        c.in = VehCtl();
        c.in.brk = 1;
      }
    }
  for (auto &n : a)
    if (n.on && n.role == AR_THUG) {
      n.job = Actor::FLEE;
      n.unit = -1;
    }
}
// Makes room in the pool of vehicles: the farthest one nobody would miss goes.
int Police::room() {
  int n = 0, b = -1;
  float bd = 60;
  for (auto &c : cars.v) {
    if (!c.on) {
      n++;
      continue;
    }
    if (c.mission || c.driver == DR_PLAYER || c.id == hero.veh || c.stolen) continue;
    float d = len(c.p - hero.p);
    if (d > bd && ::unseen(c.p, 60)) {
      bd = d;
      b = c.id;
    }
  }
  if (n < 4 && b >= 0) {
    cars.remove(b);
    n++;
  }
  return n;
}
// A place on the road between r0 and r1 metres from the player that he cannot see. side: 1 on the way he is going, -1 behind him and heading the same way, 0
// anywhere.
bool Police::spot(float r0, float r1, int side, vec3 &p, float &yaw) {
  const vec3 o = hero.heat > 0 && unseen > 1.2f ? hero.p + slower(last - hero.p, std::max(20.f, 100 - 14.f * hero.stars()))
                                                : hero.p;  // reinforcements are sent more or less to where he was seen, the fewer stars the more
  static std::vector<int> ln;
  gMap.around(o, r1, ln);
  if (ln.empty()) return false;
  vec3 f = norm(flat(hero.v) + vec3{1e-3f, 0, 0});
  for (int k = 0; k < 24; k++) {
    int l = ln[(size_t)r.i((int)ln.size())];
    const Lane &q = gMap.lane[l];
    if (q.link || q.len < 12) continue;
    vec3 d;
    p = gMap.at(l, r.r(4, q.len - 4), &d);
    vec3 e = p - o;
    float m = len(flat(e));
    if (m < r0 || m > r1 || fabsf(e.y) > 14 || (side > 0 && dot(e, f) < m * .35f) || (side < 0 && (dot(e, f) > m * -.8f || dot(d, f) < .5f)) ||
        cars.nearest(p, 6) >= 0 || !tileReady(p) || !::unseen(p, side < 0 ? 42 : 60))
      continue;
    if (side >= 0 && dot(d, e) > 0 && r.chance(.7f)) {
      const Road &w = gMap.road[q.road];
      if (!w.fwd.empty() && !w.back.empty()) continue;
    }
    yaw = atan2f(d.z, d.x);
    return true;
  }
  return false;
}
bool Police::adopt() {  // a cruiser on its rounds joins in
  for (auto &c : cars.v)
    if (c.on && c.kind == VK_POLICE && c.mode == VM_RAIL && !c.mission && len(c.p - (unseen < 1.2f ? hero.p : last)) < 130) {
      bool mine = false;
      for (auto &q : u) mine |= q.on && q.car == c.id;
      if (mine) continue;
      for (auto &q : u)
        if (!q.on) {
          Squad n;
          n.on = true;
          n.car = c.id;
          n.gen = c.gen;
          n.task = Squad::CHASE;
          n.fire = 2;
          q = n;
          c.mode = VM_SIM;
          c.driver = DR_COP;
          c.mission = true;
          c.siren = true;
          return true;
        }
    }
  return false;
}
void Police::getOut(int i) {
  Squad &m = u[i];
  Vehicle &c = cars.v[m.car];
  int left = 0;
  const Skel seat = driverSkel(Player::carSnap(c));
  for (int k = 0; k < m.crew; k++) {
    vec3 q = c.s().door;
    if (k & 1) q.z = -q.z;
    if (k > 1) q.x = -c.s().half.x - .7f, q.z = k == 2 ? -.4f : .4f;
    const float out = q.z > 0 ? PI / 2 : -PI / 2;
    q = c.at(q);
    int n = person(m.law ? c.kind == VK_POLICE ? AR_COP : AR_SWAT : AR_THUG, q, c.yaw() + out, m.weapon, i);
    if (n < 0) {
      left++;
      continue;
    }
    a[n].probe = 0;
    if (k == 0 && c.wound >= 0) {  // the driver was hit before he got out
      a[n].hp = std::min(a[n].hp, c.crew), a[n].blood = c.blood, a[n].bleed = c.bleed;
      if (c.wound >= J_HIPL && c.wound <= J_HIPR + 2) a[n].limpT = 18;
      if (c.wound >= J_SHL && c.wound <= J_SHR + 2 && r.chance(.5f)) disarm(n, c.fwd());
      gMine[a[n].id & 1023] = c.shotAt;
      if (c.s().cls == VC_CAR && c.kind != VK_BUS && c.kind != VK_TRUCK && limp(n)) {  // he slides out of the door like anybody else who is shot at the wheel
        Ragdoll &g = rag[a[n].rag];
        g.start(seat, c.v, {0, 0, 0}, c.id), g.leave(c.right() * sgn(dot(q - c.p, c.right())), c.p.y, c.wound);
        g.blood = c.blood, g.bleed = c.bleed, g.woundJ = c.wound;
        if (a[n].hp > 0 && a[n].blood > 0 && !officerCue(a[n], HURT, 1.f - c.crew))
          noiseAt(SX_AGONY, seat.j[J_HEAD], .9f, voiceOf(a[n].look, a[n].id));
      }
      c.crew = c.blood = 1, c.bleed = 0, c.wound = -1, c.shotAt = -999;
    }
    if (m.task == Squad::BLOCK) a[n].job = Actor::POST;
    if (!m.law) {
      dress(n, m.boots ? bootLook(r) : thugLook(r, i));
    }
    if (m.task == Squad::CROOK) a[n].hostile = false, a[n].job = Actor::FLEE, a[n].post = c.p, a[n].unit = -1;
    if (m.task == Squad::ANSWER) {
      a[n].hostile = false;
      a[n].job = Actor::BEAT;
      a[n].beat = r.r(16, 27);
      a[n].post = m.to + turned({1.6f, 0, 0}, r.r(-PI, PI));
      if (!k) officerCue(a[n], ARRIVE);
    }
  }
  m.crew = left;
  m.still = 0;
  if (!left) {
    c.driver = DR_NONE;
    c.in = VehCtl();
    c.in.hand = true;
    c.door = .8f;
    noiseAt(SX_DOOR, c.p, .6f);
  }
}
void Police::drive(int i, float dt) {
  Squad &m = u[i];
  Vehicle &c = cars.v[m.car];
  if (!c.on || c.gen != m.gen || c.driver == DR_PLAYER) {
    m.on = false;
    for (auto &n : a)
      if (n.on && n.unit == i) n.unit = -1;
    if (c.on && c.gen == m.gen) c.siren = false;
    return;
  }
  m.t += dt;
  const float d = len(c.p - hero.p), v = len(c.v), hv = len(hero.v);
  const bool car = hero.riding() && hero.veh >= 0 && hero.veh < VEH_MAX;
  static_assert(VP_WHEEL_RR - VP_WHEEL_FL == 3 && VP_WHEEL_RR < 32, "Check vehicle damage bits");
  uint32_t wheels = 0;
  for (int w = VP_WHEEL_FL; w <= VP_WHEEL_RR; w++) wheels += c.broken >> w & 1;
  gridlock_PoliceVehicleInput squadInput{};
  squadInput.health = c.health;
  squadInput.over = m.over;
  squadInput.up_y = c.up().y;
  squadInput.dt = dt;
  squadInput.broken = wheels;
  squadInput.wrecked = c.wrecked;
  squadInput.car = c.kind >= 0 && c.kind < VK_N && c.s().cls == VC_CAR;
  static_assert(Squad::PATROL == 0 && Squad::CHASE == 1 && Squad::BLOCK == 2 && Squad::LEAVE == 3 && Squad::CROOK == 4 && Squad::ANSWER == 5);
  static_assert(Pilot::GO == 0 && Pilot::RAM == 1 && Pilot::BESIDE == 2 && Pilot::AHEAD == 3 && Pilot::BEHIND == 4);
  gridlock_PursuitSquad team{};
  team.phase = i + tick;
  team.crew = m.crew;
  team.foe = m.foe;
  team.driverless = c.driver == DR_NONE;
  team.outside = team.driverless && m.crew > 0 && insiders(i);
  team.siren = c.siren;
  if (m.foe >= 0) {
    team.foe_active = cars.v[m.foe].on;
    team.foe_driving = cars.v[m.foe].driver == DR_GANG;
  }
  const gridlock_PursuitDrive driveState{
      m.task, hero.stars(), m.rank, m.pilot.jams, shooters, dt, d, len(flat(c.p - m.to)), v, hv, unseen, m.t, m.still, m.toT, m.fire,
      m.law, c.kind == VK_POLICE, m.foe >= 0, car, car && known != cars.v[hero.veh].gen + 1,
      m.weapon >= WP_PISTOL, hero.dead || hero.mode == PM_RAGDOLL, m.intercept};
  const auto order = bloodCall<grid_pursuit_squad>(&team, &squadInput, &driveState);
  const auto &plan = order.plan;
  m.over = order.status.over;
  if (order.inspect && (order.far || !tileReady(c.p) || order.retire) && ::unseen(c.p, 60)) {
    for (auto &n : a)
      if (n.on && n.unit == i) n.unit = -1;
    cars.remove(m.car);
    m.on = false;
    return;
  }
  if (order.status.dead) {
    if (plan.exit) getOut(i);
    if (c.wrecked) m.crew = 0;
    for (auto &n : a)
      if (n.on && n.unit == i) n.unit = -1;
    if (c.driver == DR_COP || c.driver == DR_GANG) c.driver = DR_NONE;
    return;
  }
  m.still = plan.still;
  if (order.park) {
    c.in = VehCtl();
    c.in.hand = true;
    return;
  }
  if (order.wait) return;
  if (order.restart) {
    c.driver = m.law ? DR_COP : DR_GANG;
    c.mode = VM_SIM;
    c.engine = true;
    c.door = 0;
    m.pilot.reset();
  }
  if (c.mode == VM_PARKED) c.mode = VM_SIM;
  vec3 goal = hero.p, gv = hero.v;
  m.toT = plan.target_time;
  m.intercept = plan.intercept;
  m.pilot.warp = !plan.intercept;
  m.fire = plan.fire;
  m.pilot.way = plan.way;
  m.pilot.prey = -1;
  c.siren = order.siren;
  // A responding unit must still be ANSWER when getOut() assigns foot patrols.
  if (!plan.depart) m.task = order.task;
  if (plan.leave) m.t = 0;
  if (plan.chase) {
    m.pilot.reset();
    return;
  }
  if (m.task == Squad::PATROL || m.task == Squad::LEAVE) {
    if (plan.renew) {
      vec3 e = turned({1, 0, 0}, r.r(-PI, PI)) * r.r(m.task == Squad::LEAVE ? 260 : 90, 320);
      static std::vector<int> ln;
      gMap.around(hero.p + e, 60, ln);
      if (!ln.empty()) {
        int l = ln[(size_t)r.i((int)ln.size())];
        m.to = gMap.at(l, gMap.lane[l].len * .5f);
      }
    }
    c.in = m.pilot.drive(c, m.to, {0, 0, 0}, plan.top, false, dt);
    if (plan.merge && !insiders(i)) {  // pulls into a lane and becomes one of many again
      c.in = VehCtl();
      c.in.brk = .6f;
      c.siren = c.mission = false;
      if (v < 1 && traffic.adopt(m.car)) {
        m.on = false;
        return;
      }
      c.mission = true;
    }
    return;
  }
  if (m.task == Squad::ANSWER) {  // somebody has rung up: there with the siren, out for a look round, and off again
    if (plan.brake) {
      c.in = VehCtl();
      c.in.brk = 1;
      if (plan.depart) {
        if (plan.exit) getOut(i);
        m.task = order.task;
        m.t = 0;
        m.pilot.reset();
      }
      return;
    }
    c.in = m.pilot.drive(c, m.to, {0, 0, 0}, plan.top, true, dt);
    return;
  }
  if (m.task == Squad::CROOK) {
    if (plan.exit) {
      getOut(i);
      m.on = false;
      c.mission = false;
      traffic.stray.push_back({m.car, m.gen, gTime});
      return;
    }
    if (plan.renew) {
      vec3 e = norm(flat(m.to - c.p) + vec3{.01f, 0, 0}) * 420.f;
      static std::vector<int> ln;
      gMap.around(c.p + e, 90, ln);
      if (!ln.empty()) {
        int l = ln[(size_t)r.i((int)ln.size())];
        m.to = gMap.at(l, gMap.lane[l].len * .5f);
      }
    }
    c.in = m.pilot.drive(c, m.to, {0, 0, 0}, plan.top, true, dt);
    return;
  }
  if (m.foe >= 0) {
    if (order.clear_roll) m.over = 0;
    m.foe = order.foe;
    if (m.foe < 0) return;
    if (plan.brake) {
      c.in = VehCtl();
      c.in.brk = 1;
      return;
    }
    const Vehicle &f = cars.v[m.foe];
    m.pilot.prey = m.foe;
    c.in = m.pilot.drive(c, f.p, f.v, plan.top, true, dt);
    return;
  }

  // Apply the observation after planning. It changes the search on the next tick.
  if (plan.check_sight && W.clear(c.p + vec3{0, 1.3f, 0}, hero.p + vec3{0, 1.1f, 0})) spotted(hero.v);
  if (plan.searching) {
    if (plan.brake) {
      c.in = VehCtl();
      c.in.brk = 1;
      return;
    }
    if (plan.renew) {
      static std::vector<int> ln;
      gMap.around(last, gDash.searchR * .8f, ln);
      m.to = last;
      if (!ln.empty() && plan.sample_lane)
        for (int q = 0; q < 6; q++) {
          int l = ln[(size_t)r.i((int)ln.size())];
          if (gMap.lane[l].link) continue;
          m.to = gMap.at(l, gMap.lane[l].len * r.f());
          break;
        }
    }
    goal = m.to;
    gv = {0, 0, 0};
    if (plan.check_jam && len(flat(c.p - goal)) < 60) m.toT = 0;
  } else if (plan.way != Pilot::GO) {
    m.pilot.prey = hero.veh;
    m.pilot.side = i & 1 ? 1.f : -1.f;
    if (plan.shoot) {
      shooters++;
      const bool tyre = plan.tyre;
      float s = c.local(hero.p).z > 0 ? 1.f : -1.f;
      vec3 o = c.at({.25f, c.s().cy + c.s().half.y * .55f, s * (c.s().half.z + .32f)}), to = mark(tyre);
      m.fire = m.weapon == WP_SMG ? r.r(.12f, .5f) : r.r(1.0f, 2.2f);
      if (r.chance(m.weapon == WP_SMG ? .22f : .12f)) m.fire += 1.8f;
      if (lineFree(o, to, -1)) {
        vec3 e = norm(to - o + r.dir() * .85f);
        fx.flash(o + e * .3f, e);
        noiseAt(m.weapon == WP_SMG ? SX_SMG : SX_SHOT, o, .7f, r.r(.9f, 1));
        gEvents.push(EV_SHOT, o, 1, m.car, m.law ? DR_COP : DR_GANG);
        float t = player.bullet(o, e, 60, m.weapon == WP_SMG ? .055f : .10f, m.law ? DR_COP : DR_GANG, -1);
        if (tyre && car)
          for (int w = 0; w < 4; w++)
            if (len(o + e * t - cars.v[hero.veh].at(wheelHub(cars.v[hero.veh].kind, w, .4f, nullptr))) < .5f && r.chance(.25f)) puncture(hero.veh, w);
      }
    }
  } else {
    if (plan.brake && W.clear(c.p + vec3{0, 1, 0}, hero.p + vec3{0, 1, 0})) {
      c.in = VehCtl();
      c.in.brk = 1;
      c.in.hand = plan.hand;
      if (plan.exit) getOut(i);
      return;
    }
    if (plan.stuck) {
      getOut(i);
      return;
    }
  }
  c.in = m.pilot.drive(c, goal, gv, plan.top, true, dt);
}

// Cruisers across the road where he is heading, barriers in the gaps, a spike strip on the open lane.
// left: metres of road between him and the roadblock. It is built where he cannot see it: round a corner or far down the avenue. The radio tells him, so he can
// turn off, look for the gap or put his foot down.
void Police::barricade(float left) {
  if (room() < 3) return;
  float s;
  int w = streets.nearest(hero.p, s);
  if (w < 0) return;
  const auto &geometry = Pilot::roadGeometry(true);
  const gridlock_DynamicsVec velocity{hero.v.x, hero.v.y, hero.v.z};
  const auto site = bloodCall<grid_dispatch_site>(w, s, left, &velocity,
      streets.routeRoads.data(), streets.routeRoads.size(), streets.routeNodes.data(), streets.routeNodes.size(),
      streets.routeExits.data(), streets.routeExits.size(), geometry.spans.data(), geometry.spans.size(),
      geometry.marks.data(), geometry.marks.size());
  if (site.retry) blockT = .3f;
  if (site.leg < 0) return;
  const int leg = site.leg;
  s = site.along;
  vec3 d;
  vec3 p = streets.at(leg, s, &d);
  d = norm(flat(d));
  const Streets::Way &q = streets.way[leg >> 1];
  if (!tileReady(p) || !::unseen(p, 75) || len(p - hero.p) < 70 || q.hw < 4) return;
  vec3 rt{-d.z, 0, d.x};
  for (float o = site.low + 1; o < q.hw; o += 1.5f)
    if (!::unseen(p + rt * o, 75)) return;  // all of it out of his sight, not only the middle
  // Check the whole site first. A rejected roadblock must never clear half a street.
  const float radius = site.radius;
  for (const auto &c : cars.v)
    if (c.on && len(c.p-p)<radius &&
        (c.mission || c.stolen || c.driver==DR_PLAYER || c.driver==DR_COP || !::unseen(c.p,60))) return;
  for (auto &c : cars.v)
    if (c.on && len(c.p-p)<radius) cars.remove(c.id);
  traffic.sweep(p, radius);
  // One list for vehicle positions (5.5 m steps) followed by barriers
  // (2.7 m steps). Leave room for both endpoints and the fallback unit.
  std::vector<float> positions(size_t(site.width) + 4);
  const auto layout = bloodCall<grid_dispatch_layout>(&site, q.hw, r.chance(.5f), hero.stars(),
      stripT, STRIPS, positions.data(), positions.size());
  int n = 0;
  for (size_t j = 0; j < layout.cars; ++j) {
    const float o = positions[j];
    if (n >= 4) break;
    int i = unit(hero.stars() >= 5 && n == 0 ? VK_VAN : VK_POLICE, p + rt * o + d * (n & 1 ? .8f : -.5f),
                 atan2f(rt.z, rt.x) + r.r(.10f, .26f) * (n & 1 ? 1 : -1) + (r.chance(.5f) ? PI : 0), n < 2 ? 2 : 1, Squad::BLOCK);
    if (i >= 0) {
      n++;
      getOut(i);
    }
  }
  if (!n) return;
  {
    const size_t w = (size_t)(leg >> 1);
    const int far = std::max(1, (int)(len(p - hero.p) / ST_P + .5f));
    static const char *N[] = {"", "one block", "two blocks", "three blocks", "four blocks", "five blocks"};
    gDash.talk("DISPATCH", fmt("Roadblock is up%s%s, %s ahead of him.", w < gMap.road.size() ? " on " : "", w < gMap.road.size() ? gMap.road[w].name : "",
                               N[std::min(far, 5)]));
  }
  for (auto &m : a)
    if (m.on && m.job == Actor::POST && m.t < DT && len(m.p - p) < 14) {
      m.p += d * 2.2f;
      m.p = outOfCars(m.p, .35f);
      m.yaw = atan2f(-d.z, -d.x);
    }
  for (size_t j = layout.cars; j < layout.total; ++j) {
    const float o = positions[j];
    vec3 b = p + rt * o - d * 4.4f;
    debris.add(PR_SAWHORSE, b, qaxis({0, 1, 0}, -atan2f(rt.z, rt.x)), {0, .47f, 0}, {1.3f, .47f, .16f}, 24, {0, 0, 0}, {0, 0, 0}, {1, 1, 1}, -1);
  }
  for (float o : layout.cones)
    debris.add(PR_CONE, p + rt * o - d * 9.f, quat(), {0, .33f, 0}, {.17f, .33f, .17f}, 3, {0, 0, 0}, {0, 0, 0}, {1, 1, 1}, -1);
  // Successful units and their crews have consumed their own draws.
  // Only a narrow strip draws another side, at the same point as before.
  const int k = layout.strip;
  const float offset = layout.narrow && r.chance(.5f) ? layout.positive : layout.negative;
  strip[k].p = p + rt * offset - d * 7.f;
  strip[k].yaw = atan2f(rt.z, rt.x);
  strip[k].half = layout.half;
  stripT[k] = 40;
  blockT = layout.cooldown;
}
// Somebody else is having a bad day: a getaway car with a cruiser behind it goes past.
void Police::crooks() {
  vec3 p;
  float yaw;
  if (room() < 6 || !spot(80, 135, 0, p, yaw)) return;
  vec3 f = yawDir(yaw), b = p - f * 17.f;
  if (cars.nearest(b, 5) >= 0 || !tileReady(b) || !::unseen(b, 60)) return;
  static const int K[] = {VK_MUSCLE, VK_SEDAN, VK_SPORT, VK_VAN};
  int i = unit(K[r.i(4)], p, yaw, 2, Squad::CROOK);
  if (i < 0) return;
  Squad &m = u[i];
  m.law = false;
  Vehicle &c = cars.v[m.car];
  c.siren = false;
  c.driver = DR_GANG;
  c.col = cars.paintFor(c.kind);
  c.v = f * 17.f;
  m.to = hero.p + norm(flat(hero.p - p)) * 260.f;
  m.toT = 40;
  int k = unit(VK_POLICE, b, yaw, 2, Squad::CHASE);
  if (k >= 0) {
    u[k].foe = m.car;
    cars.v[u[k].car].v = f * 17.f;
  }
}
// Somebody has rung up about something that happened at p: a car comes to have a look, the one on patrol nearby or a new one.
void Police::answer(vec3 p) {
  for (auto &q : u)
    if (q.on && q.task == Squad::ANSWER) return;
  answerT = 40;
  int n = -1;
  for (int i = 0; i < UNITS; i++) n = u[i].on && u[i].law && u[i].task == Squad::PATROL ? i : n;
  vec3 q;
  float yaw;
  if (n < 0 && adopt())
    for (int i = 0; i < UNITS; i++)
      if (u[i].on && u[i].task == Squad::CHASE && u[i].foe < 0) n = i;
  if (n < 0 && room() > 3 && spot(80, 150, 0, q, yaw)) n = unit(VK_POLICE, q, yaw, 2, Squad::ANSWER);
  if (n < 0) {
    answerT = 3;
    life.calls.push_back({p, gTime - 5});
    return;
  }
  Squad &m = u[n];
  m.task = Squad::ANSWER;
  m.to = p;
  m.t = m.still = 0;
  m.pilot.reset();
  cars.v[m.car].siren = true;
  float s;
  if (int l = gMap.nearest(p, &s, {0, 0, 0}, false, 40); l >= 0) m.to = gMap.at(l, s);
  gDash.talk("DISPATCH", r.chance(.5f) ? "We have a caller. Nearest car, please respond." : "Caller reports a disturbance. One unit, check it out.");
}
void Police::dispatch(float dt) {
  const int st = hero.stars();
  const bool pending = !life.calls.empty();
  const Life::Call report = pending ? life.calls.back() : Life::Call{};
  gridlock_PursuitShift shift{spawnT, heliT, beatT, crookT, answerT, rankT, unseen, known};
  const bool active = bloodCall<grid_pursuit_shift>(&shift, dt, st, hero.busted, hero.dead, pending,
                                                    gTime - report.t, pending ? len(report.p - last) : 0.f);
  spawnT = shift.spawn;
  heliT = shift.heli;
  beatT = shift.beat;
  crookT = shift.crook;
  answerT = shift.answer;
  rankT = shift.rank;
  if (shift.beat_target > 0) {
    int n = 0;
    for (auto &q : a) n += q.on && !q.out && q.role != AR_THUG && q.unit < 0 && len(q.p - hero.p) < 110;
    if (n < shift.beat_target) {
      vec3 c = hero.p + turned({1, 0, 0}, r.r(-PI, PI)) * r.r(45, 85);
      if (const Block *b = gMap.blockAt(c.x, c.z)) {
        vec3 q{r.chance(.5f) ? b->x0 + 2.4f : b->x1 - 2.4f, CURB, clampf(c.z, b->z0 + 4, b->z1 - 4)};
        if (r.chance(.6f)) q = {clampf(c.x, b->x0 + 4, b->x1 - 4), CURB, r.chance(.5f) ? b->z0 + 2.4f : b->z1 - 2.4f};
        vec3 nn, w = q;
        if (len(q - hero.p) > 28 && tileReady(q) && ::unseen(q, 28) && !W.collide(w, .4f, .4f, 1.6f, nn)) {
          int k = person(AR_COP, q, r.r(-PI, PI), WP_PISTOL);
          if (k >= 0) a[k].job = Actor::BEAT;
        }
      }
    }
  }
  if (shift.roll_crook) {
    crookT = r.r(260, 480);
    if (shift.send_crook) {
      crooks();
      bool ok = false;
      for (auto &q : u) ok |= q.on && q.task == Squad::CROOK;
      if (!ok) crookT = 12;
    }
  }
  if (shift.consume) {
    life.calls.clear();
    if (shift.respond) answer(report.p);
  }
  if (!shift.aid_ready) aid = {};
  if (!active) return;
  if (shift.reorder && shift.aid_ready) {
    gridlock_PursuitPatient people[NPC_N];
    gridlock_PursuitHelper cops[LAW_N];
    for (int i = 0; i < NPC_N; ++i) people[i] = patient(life.npc[i]);
    for (int i = 0; i < LAW_N; ++i) {
      const auto &n = a[i];
      cops[i] = {Player::walkPoint(n.p), n.id, n.on && !n.out && n.rag < 0, n.role == AR_COP,
                 n.job == Actor::BEAT, n.unit >= 0, n.beat, n.stun};
    }
    const auto at = Player::walkPoint(hero.p);
    bloodCall<grid_pursuit_assign_aid>(&aid, &at, people, NPC_N, cops, LAW_N);
  }
  if (shift.reorder) {
    static_assert(UNITS == 14, "Check pursuit ranking capacity");
    gridlock_PursuitRank rows[UNITS]{};
    for (int i = 0; i < UNITS; i++)
      if (u[i].on && u[i].law && u[i].task == Squad::CHASE && u[i].crew > 0 && u[i].foe < 0) {
        const auto &c = cars.v[u[i].car];
        rows[i] = {len(c.p - hero.p), 0, true, len(c.p - last), 0, {c.p.x, c.p.y, c.p.z},
                   u[i].pilot.jams, !c.on || c.gen != u[i].gen || c.wrecked || c.driver != DR_COP};
      }
    if (bloodCall<grid_pursuit_rank>(rows, UNITS, unseen, shift.tip))
      for (int i = 0; i < UNITS; i++)
        if (rows[i].eligible) {
          u[i].rank = rows[i].rank;
          if (rows[i].tip_time > 0) {
            u[i].to = report.p;
            u[i].toT = rows[i].tip_time;
            u[i].intercept = false;
          }
        }
    if (shift.predict) {
      float along = 0;
      const int road = streets.nearest(last, along);
      const auto &geometry = Pilot::roadGeometry(true);
      const gridlock_PursuitBearing bearing{{last.x, last.y, last.z}, {lastVelocity.x, lastVelocity.y, lastVelocity.z},
                                          road, along, unseen, talkT, gMap.road.size()};
      const auto cut = bloodCall<grid_pursuit_intercept>(&bearing, rows, UNITS,
          streets.routeRoads.data(), streets.routeRoads.size(), streets.routeNodes.data(), streets.routeNodes.size(),
          streets.routeExits.data(), streets.routeExits.size(), geometry.spans.data(), geometry.spans.size(),
          geometry.marks.data(), geometry.marks.size());
      if (cut.slot >= 0) {
        auto &car = u[cut.slot];
        car.to = {cut.target.x, cut.target.y, cut.target.z};
        car.toT = cut.duration;
        car.intercept = true;
        car.pilot.reset();
        talkT = cut.talk;
        if (cut.radio) gDash.talk("DISPATCH", fmt("Second unit, cover %s up ahead.", gMap.road[cut.road].name));
      }
    }
  }
  if (st == 0) return;
  int n = 0, big = 0, van = 0;
  for (auto &q : u)
    if (q.on && q.law && q.task == Squad::CHASE) {
      n += q.crew > 0 || insiders((int)(&q - u)) > 0;
      big += cars.v[q.car].kind == VK_SUV;
      van += cars.v[q.car].kind == VK_VAN;
    }
  const float hv = hero.riding() ? len(hero.v) : 0;
  const auto dispatchPlan = bloodCall<grid_pursuit_dispatch>(st, unseen, dt, blockT, spawnT, n, big, van, quick, hv);
  blockT = dispatchPlan.block;
  spawnT = dispatchPlan.spawn;
  if (dispatchPlan.reinforce) {
    vec3 p;
    float yaw;
    if (adopt())
      spawnT = 1.5f;
    else if (room() > 1) {
      const int side = !dispatchPlan.directional ? 0 : quick > 0 && r.chance(.5f) ? -1 : 1;
      if (!spot(side < 0 ? 44 : 75, side < 0 ? 95 : 145, side, p, yaw)) return;
      int k = dispatchPlan.van ? VK_VAN : dispatchPlan.suv ? VK_SUV : VK_POLICE;
      int i = unit(k, p, yaw, dispatchPlan.crew, Squad::CHASE);
      if (i >= 0 && side < 0) {
        Vehicle &c = cars.v[u[i].car];
        c.v = c.fwd() * dispatchPlan.speed;
        for (float &w : c.wv) w = len(c.v) / c.s().wheelR;
      }
      quick--;
      spawnT = dispatchPlan.interval * r.r(.7f, 1.5f);
    }
  }
  if (dispatchPlan.barrier > 0) {
    blockT = .8f;
    for (float left : {dispatchPlan.barrier, 268.f, 330.f})
      if (blockT < 1) barricade(left);
  }
  wings(dt);
  if (st >= (hero.mode == PM_CRAFT ? 3 : 4) && !heli.on && heliT <= 0) {
    heli = Chopper();
    heli.on = true;
    vec3 e = turned({1, 0, 0}, r.r(-PI, PI)) * 190.f;
    heli.p = hero.p + e;
    float s;
    int w = streets.nearest(heli.p, s);
    if (w >= 0) heli.p = streets.at(2 * w, s);
    heli.p.y = hero.p.y + 60;
    heli.beam = heli.via = hero.p;
    gDash.talk("AIR 4", "Air Four on station. We have eyes on him.");
  }
}

// ---- the helicopter ----
// It keeps above the streets, because the houses are taller than it dares to climb, and hangs back about twenty metres with its light on him.
void Police::fly(float dt) {
  Chopper &c = heli;
  c.t += dt;
  c.rotor = fmodf(c.rotor + dt * 31, TAU);
  const float D = len(c.p - hero.p);
  if (c.down) {
    c.v.y -= 7 * dt;
    c.v = damp(c.v, vec3{0, c.v.y, 0}, .5f, dt);
    c.yaw += 5.5f * dt;
    c.p += c.v * dt;
    c.q = qmul(qaxis({0, 1, 0}, -c.yaw), qmul(qaxis({0, 0, 1}, -.35f), qaxis({1, 0, 0}, .3f)));
    if (fmodf(c.t, .05f) < dt) fx.smoke(c.p + vec3{0, 1.6f, 0}, {0, 2, 0}, 1.4f, .9f, 2.2f);
    if (c.p.y < W.ground(c.p.x, c.p.z, c.p.y + 1).y + .8f || W.ray(c.p + vec3{0, 1, 0}, norm(c.v), 2.5f) < 2.5f) {
      fx.explode(c.p, 1.7f,true);
      noiseAt(SX_BOOM, c.p, 1.1f);
      gEvents.push(EV_EXPLODE, c.p, 1, -1, 0);
      c.on = false;
      heliT = 70;
    }
    return;
  }
  if (c.hp <= 0) {
    c.down = true;
    c.t = 0;
    fx.explode(c.p + vec3{0, 1.5f, 0}, .6f,true);
    gDash.talk("AIR 4", "We're hit! Going down, going down!");
    gDash.say("HELICOPTER DOWN", "The city would like a word about the bill.", 0xffb52e, 3);
    return;
  }
  for (const Event &e : gEvents.last)
    if (e.type == EV_EXPLODE && len(e.p - c.p) < 9) c.hp -= 1.4f - .1f * len(e.p - c.p);
  const bool air = crafts.aloft();
  const bool dry = hero.stars() == 4 && c.t > 40, away = hero.stars() < (hero.mode == PM_CRAFT ? 3 : 4) || hero.dead || hero.busted || dry;
  if (dry && c.t - dt <= 40) gDash.talk("AIR 4", "Air Four, low on fuel. Heading back to the pad.");
  if (away && c.t > 3 && (c.p.y > hero.p.y + 150 || (D > 160 && !W.clear(hero.p + vec3{0, 2, 0}, c.p)))) {
    c.on = false;
    heliT = dry ? 70 : 8;
    return;
  }
  const auto point = [](vec3 v) -> gridlock_DynamicsVec { return {v.x, v.y, v.z}; };
  const auto world = [](gridlock_DynamicsVec v) -> vec3 { return {v.x, v.y, v.z}; };
  const vec3 who = unseen < 1.2f ? hero.p : last;
  static float pt = 0, rl = 0;
  gridlock_DispatchSearch state{point(c.p), point(c.v), point(c.beam), c.yaw, pt, rl, c.fire};
  const gridlock_DispatchLook look{point(who), point(hero.p), point(hero.v), c.t, D, air, away};
  if ((c.think -= dt) <= 0) {
    c.think = .4f;
    float s = 0;
    int w = streets.nearest(who, s);
    vec3 d{1, 0, 0}, t = w >= 0 ? streets.at(2 * w, s, &d) : who;
    const bool exposed = w < 0 || inRiver(who.x) || (w < (int)gMap.road.size() && gMap.road[w].kind == RK_BRIDGE);
    const auto road = point(t), tangent = point(d);
    const auto guide = bloodCall<grid_dispatch_guide>(&state, &look, &road, &tangent, w >= 0 ? streets.way[w].len : 0.f, exposed);
    c.via = world(guide.via);
    if (guide.route) {
      static std::vector<int> leg;
      float s0, s1;
      if (streets.find(world(guide.start), world(guide.heading), c.via, leg, s0, s1)) {
        float ahead = guide.ahead, q = s0;
        for (int l : leg) {
          float L = l == leg.back() ? s1 : streets.way[l >> 1].len;
          if (q + ahead < L || l == leg.back()) {
            c.via = streets.at(l, std::min(q + ahead, L));
            break;
          }
          ahead -= L - q;
          q = 0;
        }
      }
    }
    if (guide.sight && W.clear(c.p, hero.p + vec3{0, 1.3f, 0})) spotted(hero.v);
  }
  // Guidance keeps the old location. The light sees a fresh sighting immediately.
  const auto via = point(c.via);
  const float ground = air ? W.ground(c.p.x, c.p.z, 900).y : 0.f;
  const auto flight = bloodCall<grid_dispatch_flight>(&state, &look, &via, ground, unseen, gDash.searchR, hero.stars(),
                                                        hero.dead || hero.busted || hero.mode == PM_RAGDOLL, dt);
  c.p = world(state.position);
  c.v = world(state.speed);
  c.beam = world(state.beam);
  c.yaw = state.yaw;
  pt = state.pitch;
  rl = state.bank;
  c.fire = state.fire;
  c.q = {flight.rotation.x, flight.rotation.y, flight.rotation.z, flight.rotation.w};
  if (flight.shoot) {
    vec3 o = world(flight.origin), to2 = mark(r.chance(.3f)) + r.dir() * r.r(.3f, 1.9f);
    if (W.clear(o, to2)) {
      vec3 k = norm(to2 - o);
      fx.flash(o + k * .4f, k);
      noiseAt(SX_SHOT, c.p, 1, .8f);
      player.bullet(o, k, 100, .2f, DR_COP, -1);
    }
  }
}

bool Police::struck(vec3 o, vec3 d, float range, float dmg) {
  if (!heli.on || heli.down) return false;
  const auto &p = heli.p;
  const auto &q = heli.q;
  const gridlock_WingRay ray{{p.x, p.y, p.z}, {q.x, q.y, q.z, q.w}, {o.x, o.y, o.z}, {d.x, d.y, d.z}, range, dmg, heli.hp};
  const auto hit = bloodCall<grid_wing_impact>(&ray);
  if (!hit.hit) return false;
  const bool tail = hit.tail;
  heli.hp = hit.health;
  const vec3 at{hit.point.x, hit.point.y, hit.point.z};
  fx.sparks(at, d * -2.f, tail ? 14 : 5);
  if (tail) fx.smoke(at, {0, 1, 0}, .8f, .8f, 1.6f);
  fps.hit(tail, heli.hp <= 0);
  noiseAt(SX_RICO, at, .5f, r.r(.9f, 1.2f));
  crime(.2f, 4, hero.p, true);
  return true;
}
// Two aeroplanes come for a man with five stars who has taken to the air. They fly by the same rules as his: they line up behind him, fire while he is in their
// sights, pull away before they ram him and come round again.
void Police::wings(float dt) {
  const bool want = hero.stars() >= 5 && !hero.dead && !hero.busted && crafts.aloft();
  wingT -= dt;
  const auto point = [](vec3 v) -> gridlock_DynamicsVec { return {v.x, v.y, v.z}; };
  const auto world = [](gridlock_DynamicsVec v) -> vec3 { return {v.x, v.y, v.z}; };
  for (int k = 0; k < 2; k++) {
    // The first bullet may disable the other aircraft before its turn.
    Craft &c = crafts.c[CRAFT_COP + k];
    if (c.kind < 0) {
      if (!want || wingT > 0) continue;
      const auto p = point(hero.p), v = point(hero.v);
      const auto launch = bloodCall<grid_wing_launch>(&p, &v, r.r(-.7f, .7f));
      wingT = launch.interval;
      crafts.put(CRAFT_COP + k, CK_PLANE, world(launch.position), launch.yaw, rgb(k ? 0xd8dce0 : 0x14284e));
      c.cop = c.on = true;
      c.v = world(launch.velocity);
      c.rotor = c.thr = launch.power;
      wingSt[k] = 0;
      wingFire[k] = launch.fire;
      gDash.talk("EAGLE 1", k ? "Eagle Two, right behind you." : "Eagle One, airborne. I have him on the nose.");
      continue;
    }
    if (!c.cop || c.wreck || c.hp <= 0) continue;
    const float distance = len(hero.p - c.p);
    const vec3 f = c.X(), nose = c.p + f * 5.f;
    const float clearance = W.sight(nose, norm(c.v + vec3{.01f, 0, 0}), 190, false);
    const bool visible = distance < 320 && W.clear(nose, hero.p);
    const gridlock_WingTrack track{point(hero.p), point(hero.v), point(c.p), point(c.v), point(f),
                                   c.Z().y, distance, clearance, wingSt[k], wingFire[k], gTime, dt, k != 0, want, visible};
    const auto command = bloodCall<grid_wing_control>(&track);
    wingSt[k] = command.avoid;
    wingFire[k] = command.fire;
    c.in = {command.pitch, command.roll, 0, command.lift};
    if (visible) spotted(hero.v);
    if (command.shoot) {
      const vec3 o = c.at({4.2f, 1.2f, 0}), d = norm(world(command.aim) + r.dir() * r.r(.4f, 3.2f) - o);
      fx.flash(o, d), noiseAt(SX_SHOT, o, 1, .65f);
      player.bullet(o, d, 340, .2f, DR_COP, -1);
    }
  }
}

// ---- tyres ----
void Police::puncture(int car, int w) {
  Vehicle &c = cars.v[car];
  if (holesGen[car] != c.gen) {
    holesGen[car] = c.gen;
    holes[car] = 0;
  }
  if (holes[car] >> w & 1) return;
  holes[car] |= 1 << w;
  c.health = std::min(c.health, .97f);
  vec3 p = c.at(wheelHub(c.kind, w, .4f, nullptr));
  noiseAt(SX_BLOWOUT, p, .8f, r.r(.92f, 1.08f));
  fx.burst(p, {0, 1, 0}, 8, 2, {.3f, .3f, .3f}, .5f, .09f, Fx::VAPOUR, .2f, .7f);
  if (car == hero.veh) {
    player.shake = std::max(player.shake, .2f);
    gDash.hint("You have a flat tire");
  }
}
void Police::tyres(float dt) {
  static_assert(STRIPS == 4);
  auto point = [](vec3 p) -> gridlock_DynamicsVec { return {p.x, p.y, p.z}; };
  gridlock_DispatchStrip road[STRIPS]{};
  bool deployed = false;
  for (int i = 0; i < STRIPS; ++i)
    if (strip[i].half > 0) {
      road[i] = {point(strip[i].p), strip[i].yaw, strip[i].half};
      deployed = true;
    }
  if (deployed) {
    // Hub positions and velocities stay fixed while puncture() updates
    // wheel flags and health. Only read hubs near a deployed strip.
    gridlock_DispatchAxles axles[VEH_MAX];
    size_t count = 0;
    for (const auto &c : cars.v) {
      if (!c.on || c.mode != VM_SIM || c.driver == DR_COP) continue;
      uint32_t nearby = 0;
      for (int i = 0; i < STRIPS; ++i) {
        const auto &s = strip[i];
        if (s.half > 0 && fabsf(c.p.x - s.p.x) < 9 && fabsf(c.p.z - s.p.z) < 9 && fabsf(c.p.y - s.p.y) < 1.5f)
          nearby |= 1u << i;
      }
      if (!nearby) continue;
      auto &a = axles[count++];
      a.slot = c.id;
      a.nearby = nearby;
      a.velocity = point(c.v);
      for (int w = 0; w < 4; ++w) a.hub[w] = point(c.at(wheelHub(c.kind, w, .4f, nullptr)));
    }
    if (count) bloodCall<grid_dispatch_strips>(road, STRIPS, axles, count, dt);
    for (int i = 0; i < STRIPS; ++i) {
      auto &s = strip[i];
      if (!(s.half > 0)) continue;
      if ((stripT[i] -= dt) < 0 && ::unseen(s.p, 40)) {
        s.half = 0;
        continue;
      }
      for (size_t j = 0; j < count; ++j) {
        const auto wheels = (axles[j].hits >> (4 * i)) & 15u;
        if (wheels)
          for (int w = 0; w < 4; ++w)
            if (wheels & (1u << w)) puncture(axles[j].slot, w);
      }
    }
  }

  gridlock_DispatchTyres damaged[VEH_MAX];
  size_t count = 0;
  for (const auto &c : cars.v)
    if (c.on && holes[c.id])
      damaged[count++] = {point(c.v), c.in.steer, c.in.thr, c.health, c.id, c.gen, holesGen[c.id], holes[c.id],
                          c.mode == VM_SIM, false, false};
  if (!count) return;
  bloodCall<grid_dispatch_tyres>(damaged, count, gTime, dt);
  for (size_t i = 0; i < count; ++i) {
    const auto &t = damaged[i];
    Vehicle &c = cars.v[t.slot];
    holes[t.slot] = t.holes;
    c.in.steer = t.steer;
    c.in.thr = t.throttle;
    c.v = {t.velocity.x, t.velocity.y, t.velocity.z};
    if (t.sparks)
      for (int w = 0; w < 4; ++w)
        if (t.holes >> w & 1) {
          vec3 p = c.at(wheelHub(c.kind, w, .4f, nullptr));
          p.y = c.p.y + .05f;
          fx.sparks(p, c.v * -.25f + vec3{0, 1, 0}, 2);
        }
    if (t.scrape) noiseAt(SX_SCRAPE_CAR, c.p, .25f, .7f);
  }
}

// ---- every tick ----
void Police::step(float dt) {
  streets.init();
  if (off && hero.heat > 0) clear();  // jobs hand out stars of their own
  tick++;
  if (flanker >= 0 && ((flankT -= dt) <= 0 || !a[flanker].on || a[flanker].out || hero.dead)) flanker = -1, flankT = 7;
  else if (flanker < 0) flankT -= dt;
  shooters = melee = 0;
  hear();
  watch(dt);
  if (!apart()) dispatch(dt);
  for (int i = 0; i < UNITS; i++)
    if (u[i].on) drive(i, dt);
  for (int k = 0; k < LAW_N; k++)
    if (a[k].on) act(k, dt);
  tyres(dt);
  if (heli.on) fly(dt);
  heroV = hero.v;
  for (auto &m : u)
    if (m.on) m.was = cars.v[m.car].v;
  if (hero.hp < hp0 - 1e-4f) hurtT = 0;
  hurtT += dt;
  hp0 = hero.hp;
  if (hurtT > 9 && hero.hp > 0 && hero.hp < .5f && !hero.dead) hp0 = hero.hp = std::min(.5f, hero.hp + .035f * dt);  // he gets his breath back, up to half
  const bool red = fmodf(gTime, .7f) < .35f;
  if (hero.heat > 0) {
    for (auto &m : u)
      if (m.on && m.law && (m.crew > 0 || m.task == Squad::BLOCK) && m.task != Squad::PATROL && len(cars.v[m.car].p - hero.p) < 340)
        gDash.blip(cars.v[m.car].p, red ? 0xff4038 : 0x4a8cff, BI_COP);
    if (heli.on) gDash.blip(heli.p, red ? 0xffffff : 0x4a8cff, BI_COP);
  }
  for (auto &n : a)
    if (n.on && !n.out && (n.role == AR_THUG ? n.hostile : hero.heat > 0 && n.job != Actor::BOARD) && len(n.p - hero.p) < 160)
      gDash.blip(n.p, n.role == AR_THUG ? 0xe03028 : 0x4a8cff, n.role == AR_THUG ? BI_ENEMY : BI_DOT);
}

// ---- pictures ----
void Police::write(Snap &s) const {
  for (int k = 0; k < LAW_N; k++) {
    const Actor &n = a[k];
    NpcS o;
    if (n.on) {
      o.id = (int16_t)n.id;
      if (n.hp>0 && snd.streetAudio.active(n.id,s.t)) o.talk=snd.streetAudio.mouth(s.t);
      o.p = n.p;
      o.yaw = n.yaw;
      o.phase = n.phase;
      o.speed = n.sp;
      o.react = n.react;
      recordBalance(o,n.balance,s.t);
      o.gaze = 0;
      o.raise = smooth(.25f, .85f, n.aim);
      const bool drawn = n.role == AR_THUG ? n.hostile || n.team || !n.gun() : n.aim > .05f || (n.role == AR_SWAT) || (hero.stars() >= 3 && n.job != Actor::BEAT);
      o.item = drawn || n.swing >= 0 ? (int16_t)((n.swing >= 0 && n.blow == 4 ? WP_BAT : n.weapon) | (n.flash > 0 ? 16 : 0)) : (int16_t)0;
      if (n.rag >= 0) {
        o.pose = PK_RAGDOLL;
        o.b = n.hp <= 0;
        o.a = (float)(RAG_N + n.rag);
        s.rag[RAG_N + n.rag].npc = (int16_t)(NPC_N + k);
        Skel &k_ = s.rag[RAG_N + n.rag].k;
        k_ = rag[n.rag].skel(n.look, n.out ? 0.f : n.hp);
        o.item = pitInfantry() ? (int16_t)bloodCall<grid_quarry_carried>(n.weapon, n.out) : (int16_t)0;
        if (!n.out && rag[n.rag].upT < 0 && n.gun() && n.aim > .15f) {  // the arm with the gun comes up out of the heap
          const float w = smooth(.15f, .8f, n.aim), sc = n.look.scale;
          const vec3 to = norm(n.at - k_.j[J_SHR]), was = k_.j[J_HAR];
          vec3 e = lerp(was, k_.j[J_SHR] + to * (.50f * sc) + vec3{0, .04f * n.kick, 0}, w);
          e.y = std::max(e.y, W.ground(e.x, e.z, e.y + .4f).y + .06f);
          k_.j[J_ELR] = ik2(k_.j[J_SHR], e, UARM * sc, FARM * sc, vec3{0, -.6f, 0} + cross(to, vec3{0, 1, 0}) * .8f);
          k_.j[J_HAR] = e;
          k_.j[J_PMR] = lerp(k_.j[J_PMR] - was, cross(to, vec3{0, 1, 0}) * -.08f, w) + e;
          k_.j[J_LOOK] = k_.j[J_HEAD] + norm(lerp(k_.j[J_LOOK] - k_.j[J_HEAD], to * .1f, w * .8f)) * len(k_.j[J_LOOK] - k_.j[J_HEAD]);
          o.item = (int16_t)(n.weapon | (n.flash > 0 ? 16 : 0));
        }
      } else if (n.out) {
        o.pose = PK_FALLEN;
        o.a = n.downT;
        o.item = 0;
      } else if (n.swing >= 0) {
        o.pose = PK_PUNCH;
        o.a = n.swing;
        o.b = (float)n.blow;
      } else if (aid.officer == n.id && aid.knee > 0) {
        // Reuse the two-handed kneeling rig, unarmed and looking down.
        o.pose = PK_AIM;
        o.item = 0;
        o.a = aid.pitch;
        o.cheer = aid.knee;
      } else if (const auto guard=bloodCall<grid_pistol_guard>(&o.balance,n.aim,n.duck,n.shots,n.weapon,n.sees,
                     n.sheltered() && len(n.post-n.p)<=1.1f,n.pitch); guard.active || n.aim>.25f) {
        o.pose = PK_AIM;
        if (guard.active) o.raise=1;
        o.a = guard.active ? guard.pitch : n.weapon >= WP_SMG ? n.pitch : n.pitch - (1 - o.raise) * .9f;
        o.b = n.kick;
        o.cheer = guard.active ? guard.crouch : n.crouch;
        Move turned;
        n.footing.to(turned, n.yaw);
        memcpy(o.foot, turned.foot, sizeof o.foot), memcpy(o.lift, turned.lift, sizeof o.lift);
      } else if (n.job == Actor::FLEE) {
        o.pose = PK_RUN;
        o.b = .5f;
      }
    }
    s.npc[NPC_N + k] = o;
  }
  for (auto &c : cars.v)
    if (c.on && holes[c.id] && holesGen[c.id] == c.gen && !c.wrecked && c.up().y > .8f) {
      VehS &o = s.veh_[c.id];
      float roll = 0, nose = 0;
      for (int w = 0; w < 4; w++)
        if (holes[c.id] >> w & 1) o.p.y -= .018f, roll += w & 1 ? 1 : -1, nose += w < 2 ? -1 : 1;
      const VehSpec &q = c.s();
      o.q = qmul(o.q, qmul(qaxis({1, 0, 0}, roll * .018f / q.track), qaxis({0, 0, 1}, nose * .036f / (q.axF - q.axR))));
    }  // a corner that sits on its rim
  LawS &l = s.law;
  l.heli = heli.on;
  l.p = heli.p;
  l.q = heli.q;
  l.rotor = heli.t * 31;
  l.beam = heli.beam;
  for (int i = 0; i < STRIPS; i++) l.strip[i] = strip[i];
  int n = 0;
  for (auto &m : u)
    if (m.on && m.law && n < 6 && cars.v[m.car].on && cars.v[m.car].gen == m.gen && cars.v[m.car].kind != VK_POLICE) l.armour[n++] = (int16_t)m.car;
}
static void chopperMesh(Mesh &o, Mesh &blades, Mesh &strip) {
  MB m(&o);
  const vec3 navy = rgb(0x16233f), white = rgb(0xdadde2);
  auto ring = [&](float x, float y, float h, float w, vec3 c) { return Ring{{x, y, 0}, {0, h, 0}, {0, 0, w}, c, M_CARPAINT, .28f}; };
  const Ring body[] = {ring(2.75f, 1.02f, .10f, .12f, navy), ring(2.5f, 1.06f, .36f, .42f, navy),   ring(1.9f, 1.18f, .62f, .74f, navy),
                       ring(1.0f, 1.32f, .84f, .94f, navy),  ring(.1f, 1.42f, .95f, 1.0f, navy),    ring(-.9f, 1.5f, .90f, .96f, navy),
                       ring(-1.7f, 1.68f, .62f, .66f, navy), ring(-2.4f, 1.92f, .34f, .32f, white), ring(-3.1f, 1.98f, .29f, .27f, white),
                       ring(-3.3f, 2.0f, .28f, .26f, navy),  ring(-4.6f, 2.1f, .22f, .20f, navy),   ring(-6.4f, 2.28f, .15f, .13f, navy)};
  m.loft(body, 12, 18, true, .82f);
  m.st = S(0x0a0f16, M_CARPAINT, .06f);
  m.ball({1.45f, 1.52f, 0}, {1.12f, .66f, .82f}, 18, 10);
  for (float z : {-1.f, 1.f}) {
    m.quad({.75f, 1.35f, z * 1.012f}, {-.75f, 1.42f, z * 1.02f}, {-.75f, 1.98f, z * .86f}, {.75f, 1.95f, z * .84f});
    m.quad({.75f, 1.95f, z * .84f}, {-.75f, 1.98f, z * .86f}, {-.75f, 1.42f, z * 1.02f}, {.75f, 1.35f, z * 1.012f});
  }
  m.st = S(navy, M_CARPAINT, .3f);
  m.box({-.35f, 2.42f, 0}, {.85f, .24f, .36f});
  m.st = S(0x24272c, M_METAL, .4f, 0, .6f);
  m.cyl({0, 2.5f, 0}, {0, 3.02f, 0}, .10f, .08f, 10);
  m.ball({0, 3.02f, 0}, {.2f, .1f, .2f}, 10, 6);
  m.cyl({-1.0f, 2.45f, .28f}, {-1.6f, 2.5f, .34f}, .12f, .14f, 10);
  m.st = S(0x2a2d33, M_METAL, .45f, 0, .5f);
  for (float z : {-1.08f, 1.08f}) {
    m.tube({{-1.75f, .06f, z}, {1.55f, .06f, z}, {2.0f, .14f, z}, {2.25f, .34f, z}}, .045f, 8);
    for (float x : {-.95f, .85f}) m.cyl({x, .06f, z}, {x, .72f, z * .55f}, .04f, .05f, 8, false);
  }
  m.st = S(navy, M_CARPAINT, .3f);
  m.box({-6.25f, 2.9f, 0}, {.32f, .72f, .035f});
  m.box({-6.05f, 1.86f, 0}, {.22f, .34f, .03f});
  m.box({-5.2f, 2.2f, 0}, {.22f, .025f, 1.05f});
  m.st = S(0x1a1c20, M_METAL, .4f, 0, .5f);
  for (int i = 0; i < 6; i++) {
    float t = i * PI / 3;
    m.box({-6.3f + cosf(t) * .45f, 2.75f + sinf(t) * .45f, .2f}, {.06f + .38f * fabsf(cosf(t)), .06f + .38f * fabsf(sinf(t)), .01f});
  }
  m.st = S(0x15171b, M_METAL, .4f, 0, .5f);
  m.cyl({1.9f, .48f, 0}, {2.15f, .36f, 0}, .17f, .2f, 14);
  m.st = S(0xfff4d8, M_GLOW, .5f, 5);
  m.cyl({2.15f, .36f, 0}, {2.16f, .355f, 0}, .17f, .17f, 14);
  for (float z : {-1.f, 1.f}) {
    m.st = S(0xffffff, M_SIGN, .45f);
    vec3 a{-.35f - .8f * z, 1.02f, z * 1.03f}, b{-.35f + .8f * z, 1.02f, z * 1.03f}, up{0, .36f, -z * .012f};
    m.quadUV(a, b, b + up, a + up, LawSigns::side);
    vec3 c{-4.0f - .5f * z, 2.0f, z * .235f}, d{-4.0f + .5f * z, 2.0f, z * .235f};
    m.quadUV(c, d, d + vec3{0, .24f, 0}, c + vec3{0, .24f, 0}, LawSigns::tail);
  }
  MB r(&blades);
  r.st = S(0x17191d, M_METAL, .5f, 0, .4f);
  for (int i = 0; i < 4; i++) {
    r.X = mQuat(qaxis({0, 1, 0}, i * PI / 2));
    r.box({2.7f, 0, 0}, {2.35f, .018f, .13f});
    r.st = S(i & 1 ? 0xd8b020 : 0x17191d, M_METAL, .5f, 0, .4f);
    r.box({4.95f, 0, 0}, {.12f, .019f, .132f});
    r.st = S(0x17191d, M_METAL, .5f, 0, .4f);
  }
  MB s(&strip);
  s.st = S(0x202226, M_RUBBER, .8f);
  s.box({0, .012f, 0}, {.5f, .012f, .16f});
  s.st = S(0xb8bcc2, M_METAL, .35f, 0, .8f);
  for (int i = 0; i < 16; i++)
    for (float z : {-.09f, .09f}) s.cyl({-.47f + i * .0627f, .02f, z}, {-.47f + i * .0627f, .085f, z}, .004f, .0005f, 5, false);
}
void Police::draw(MB &b, const Snap &s, const View &v) {
  static GpuMesh body, blades, spikes, side[2];
  if (!body.n) {
    Mesh o, r, k;
    chopperMesh(o, r, k);
    body.upload(o);
    blades.upload(r);
    spikes.upload(k);
    for (int van = 0; van < 2; van++) {  // lettering for the armoured trucks, in body axes and fine enough to buckle with the door it is on
      Mesh t;
      MB m(&t);
      m.st = S(0xffffff, M_SIGN, .45f);
      const VehSpec &sp = VEH[van ? VK_VAN : VK_SUV];
      const vec3 c{van ? -1.0f : -.15f, sp.cy + (van ? .22f : -.07f), sp.half.z + (van ? .05f : .02f)}, h{van ? 1.42f : .95f, van ? .345f : .23f, 0};
      const vec4 u = LawSigns::side;
      const int NX = 14, NY = 4;
      for (float z : {-1.f, 1.f})
        for (int i = 0; i < NX; i++)
          for (int j = 0; j < NY; j++) {
            const float a = (float)i / NX, b_ = (float)(i + 1) / NX, d = (float)j / NY, e = (float)(j + 1) / NY;
            auto P = [&](float s_, float t_) { return vec3{c.x + (s_ * 2 - 1) * h.x * z, c.y + (t_ * 2 - .87f) * h.y, c.z * z}; };
            m.quadUV(P(a, d), P(b_, d), P(b_, e), P(a, e), {lerp(u.x, u.z, a), lerp(u.y, u.w, d), lerp(u.x, u.z, b_), lerp(u.y, u.w, e)});
          }
      side[van].upload(t);
    }
  }
  const vec3 f = norm(v.at - v.eye);
  const float night = gEnv.night();
  int crowd = 0;
  for (int i = NPC_N; i < NPC_ALL; i++) crowd += s.npc[i].id >= 0 && len(s.npc[i].p - v.eye) < 22;
  const float coarse = 1 + .12f * std::max(0, crowd - 5);  // a dozen men around him need not all be drawn in full detail
  for (int i = NPC_N; i < NPC_ALL; i++) {
    const NpcS &n = s.npc[i];
    if (n.id < 0) continue;
    vec3 d = n.p + vec3{0, 1, 0} - v.eye;
    float L = len(d);
    const float detail=fps.scoped() && player.aimW>.72f
        ? bloodCall<grid_quarry_lens_distance>(L,dot(d,f),tanf(.5f*v.fov),fps.power) : L;
    if (detail > 130 || (dot(d, f) < -3 && L > 14)) continue;
    const Look &k = faces[n.id & 63];
    vec3 axis;
    Skel q = n.balance.zone ? personSkel(n,k,s,&axis) : npcSkel(n,k,s,&axis);
    gBodies.who = fx.bloodOn ? n.id : -1;
    drawPerson(b, q, k, lodFor(detail * coarse), expressionOf(n,s.t));
    gBodies.who = -1;
    if (const int t = gWar ? a[i - NPC_N].team : a[i - NPC_N].role == AR_SWAT ? 3 : 0; t && detail < 90) war.dress(q, t, n.id, k.scale);
    fx.feet(q, L);
    if (detail < 60) player.drawItem(q, n.item, axis);
  }
  for (auto &t : s.law.strip)
    if (t.half > 0 && len(t.p - v.eye) < 90)
      for (int i = 0, n = std::max(1, (int)(t.half * 2)); i < n; i++)
        R.inst(&spikes, mTrans(t.p + yawDir(t.yaw) * ((i + .5f) - n * .5f)) * mQuat(qaxis({0, 1, 0}, -t.yaw)));
  for (int i : s.law.armour)
    if (i >= 0 && s.veh_[i].kind >= 0 && s.veh_[i].burn < .5f) {  // the armoured trucks: lettering and a light bar bolted on
      const VehS &o = s.veh_[i];
      const VehSpec &sp = VEH[o.kind];
      float D = len(o.p - v.eye);
      if (D > 220) continue;
      mat4 X = mTrans(o.p) * mQuat(o.q);
      const bool van = o.kind == VK_VAN;
      const vec3 *dn = o.dent >= 0 ? gDents.d[o.dent].d : nullptr;
      R.inst(&side[van], X, {1, 1, 1, 0}, dn && D < 90 ? R.defRow(sp.half, sp.cy, dn) : -1);
      const float x = van ? .35f : .0f, top = sp.cy + sp.half.y - (van ? .07f : .05f);
      const vec3 sunk = dn ? latticeAt(sp, dn, {x, sp.cy + sp.half.y, 0}) : vec3{0, 0, 0};
      const float fl = fmodf(s.t * 2.3f + i * .37f, 1.f);
      const bool on = o.lights & VL_SIREN && fmodf(fl * 6, 1.f) < .55f;
      mat4 k = b.X;
      b.X = X * mTrans(sunk) *
            (dn ? mQuat(qbasis(norm(vec3{1, latticeAt(sp, dn, {x + .4f, sp.cy + sp.half.y, 0}).y - sunk.y, 0}),
                               norm(vec3{0, 1, latticeAt(sp, dn, {x, sp.cy + sp.half.y, -.5f}).y - latticeAt(sp, dn, {x, sp.cy + sp.half.y, .5f}).y})))
                : mat4());
      b.st = S(0x16181c, M_METAL, .5f, 0, .3f);
      b.box({x, top + .05f, 0}, {.13f, .045f, .62f});
      for (float z : {-1.f, 1.f}) {
        const bool lit = on && (fl < .5f) == (z < 0);
        b.st = S(z < 0 ? 0xff2418 : 0x2a60ff, lit ? M_GLOW : M_PLAIN, .3f, lit ? 6 : 0);
        b.box({x, top + .12f, z * .36f}, {.11f, .05f, .22f});
      }
      b.X = k;
      if (on && D < 90)
        R.light(o.p + qrot(o.q, vec3{x, top + .4f, fl < .5f ? -.4f : .4f}), (fl < .5f ? vec3{1, .08f, .06f} : vec3{.10f, .22f, 1}) * lerp(1.2f, 5.f, night),
                17);
    }
  if (s.law.heli) {
    const LawS &l = s.law;
    mat4 X = mTrans(l.p) * mQuat(l.q);
    R.inst(&body, X);
    R.inst(&blades, X * mTrans({0, 3.04f, 0}) * mQuat(qaxis({0, 1, 0}, l.rotor)));
    vec3 o = l.p + qrot(l.q, {2.1f, .4f, 0}), d = norm(l.beam - o);
    float day = 1 - night, bl = fmodf(s.t, 1.1f);
    R.light(o, vec3{1, .96f, .86f} * (night * 21 + day * 4), len(l.beam - o) * 1.5f + 12, d, .9925f);
    if (bl < .09f) R.light(l.p + vec3{0, -.2f, 0}, {5, .3f, .2f}, 14);
  }
}
// ---- pose the board and the body from the simulation state ----
// Extra state that only the picture depends on; the physics never reads it.
static struct Rig {
  float vel[P_N] = {};
  vec3 plant, bodyV;
  bool down = false, cycled = false;
  float lastPush = -1, indy = 0, method = 0, twirl = 0;
} rig;
void Skater::animate() {
  const float s = len(vel), sg = (float)stance;
  const bool reg = stance > 0, air = st == SK_AIR;
  const int fr = reg ? P_LX : P_RX, bk = reg ? P_RX : P_LX, fa = reg ? P_ALX : P_ARX, ba = reg ? P_ARX : P_ALX;  // front and back foot and arm in the pose
  const vec3 u = up, F = norm(projPlane(yawDir(boardYaw()), u));
  if (fade < DT * 3.5f) rig = Rig();  // fresh start after a respawn

  // ---- board
  float pit = 0, roll = 0;
  if (air && popped) pit = (flip ? .92f : 1.30f) * pitchV * smooth(-.012f, .05f, airT) - .13f * smooth(.22f, .42f, airT) * smooth(.10f, .30f, tl);
  if (manual) pit = .27f + mBal * .10f;
  if (st == SK_GRIND) pit = gType == 1 ? .26f : gType == 2 ? -.26f : gType == 5 ? .10f : 0;
  pit *= sg;
  roll = st == SK_GROUND ? steer * .13f * sat(s / 3) * sg : st == SK_GRIND ? bal * .20f : 0;
  qv = qlerp(qv, qmul(qmul(qbasis(F, u), qaxis({0, 0, 1}, pit)), qaxis({1, 0, 0}, roll)), 1 - expf(-30 * DT));
  vec3 base = pos + vec3{0, visY, 0};
  if (manual) base += u * sinf(fabsf(pit)) * .215f;
  if (st == SK_GRIND) {
    base -= u * (gType == 0 ? .045f : gType <= 2 ? .045f - sinf(.26f) * .215f : DECK_Y - .020f);
    if (gType == 5) base -= F * (sg * .27f);
  }
  if (air && popped && airT < .3f) {  // the tail snaps off the ground instead of sinking into it
    float low = 0;
    for (float x : {-1.f, 1.f})
      for (vec3 q : {vec3{x * .39f, DECK_Y + .035f, 0}, vec3{x * .215f, 0, 0}}) low = std::min(low, dot(qrot(qv, q), u));
    base += u * std::max(0.f, -low - std::max(0.f, pos.y - W.ground(pos.x, pos.z, pos.y + .22f).y));
  }
  auto ramp = [&](float &x, bool on) {
    x = clampf(x + (on && tl > .19f ? DT : -DT) / .20f, 0, 1);
    return smooth(0, 1, x);
  };
  const float gi = ramp(rig.indy, air && (grab == 1 || grab == 3 || grab == 4)),
              gm = ramp(rig.method, air && (grab == 2 || grab == 5 || grab == 6));
  quat dq = qv;
  vec3 side = qrot(qv, {0, 0, 1});
  if (gi + gm > .001f) {
    dq = qmul(qmul(qv, qaxis({0, 1, 0}, sg * (.30f * gm - .12f * gi))), qmul(qaxis({0, 0, 1}, sg * .16f * gi), qaxis({1, 0, 0}, 1.10f * gm - .24f * gi)));
    base += side * (-.20f * gm) + u * (.10f * gm);
  }
  bpos = base;
  bq = dq;
  float fp = 0, fe = 0;
  if (flip) {  // the board turns under the feet, then waits for them
    fp = sat(flipT / flipDur);
    float a = sat(fp / .86f);
    fe = lerp(a, smooth(0, 1, a), .5f) * flipN;
    rig.twirl = fe = std::max(fe, rig.twirl);
    quat f =
        qmul(qaxis({0, 1, 0}, -TAU * flip->shove * fe * sg), qmul(qaxis({0, 0, 1}, TAU * flip->pitch * fe * sg), qaxis({1, 0, 0}, -TAU * flip->roll * fe)));
    vec3 ctr{0, DECK_Y, 0}, off{0, -.07f * sinf(PI * a), 0};
    if (flip->pitch != 0) {
      ctr = {-.20f * sg, DECK_Y + .02f, 0};
      off = {0, .03f * sinf(PI * a), .17f * smooth(0, .22f, a) * smooth(1, .78f, a)};
    }
    bq = qmul(qv, f);
    bpos = base + qrot(qv, ctr + off) - qrot(bq, ctr);
  } else
    rig.twirl = 0;
  if (boardRev) bq = qmul(bq, qaxis({0, 1, 0}, PI));

  // ---- body targets
  Pose t = restPose();
  float k = 13;
  auto set = [&](int foot, float x, float y, float z, float yaw, float pitch = 0, float rl = 0) {
    t[foot] = x * sg;
    t[foot + 1] = y;
    t[foot + 2] = z;
    t[foot + 3] = yaw * sg;
    t[foot + 4] = pitch;
    t[foot + 5] = rl * sg;
  };
  auto arm = [&](int a, float fwd, float upw, float out) {
    t[a] = fwd * sg;
    t[a + 1] = upw;
    t[a + 2] = out;
  };
  set(fr, .20f, 0, 0, .50f);
  set(bk, -.25f, 0, 0, .06f);
  t[P_TWIST] = .55f * sg;
  t[P_HIPTW] = .12f * sg;
  if (st == SK_GROUND) {
    float v = sat(s / 8), ln = sat(s / 5), c = fabsf(steer) * ln, toe = steer * sg;
    t[P_CROUCH] = .15f + .08f * v + .15f * c + .16f * (1 - n.y);
    t[P_BEND] = .20f + .12f * v + .08f * c + (toe > 0 ? .10f : -.06f) * c;
    t[P_TWIST] += steer * .30f;
    t[P_SHZ] = toe * ln * .035f;
    arm(fa, .17f + .10f * c, -.43f + .24f * c, .12f);
    arm(ba, -.15f - .10f * c, -.44f + .24f * c, .09f);
    if (s < .3f && !charging) {
      float b = sinf(tick * .016f);
      t[P_CROUCH] = .075f + .008f * b;
      t[P_BEND] = .13f;
      t[P_TWIST] = .42f * sg;
      arm(fa, .07f, -.505f + .004f * b, .09f);
      arm(ba, -.06f, -.505f + .004f * b, .08f);
    }
    if (crouch > .02f) {
      float w = smooth(0, .35f, crouch);
      set(fr, lerp(.20f, .09f, w), 0, -.01f, .40f);
      set(bk, lerp(-.25f, -.315f, w), 0, .0f, .02f, -.10f * w);
      t[P_CROUCH] = std::max(t[P_CROUCH], .24f + .50f * crouch);
      t[P_BEND] = .24f + .56f * crouch;
      t[P_TWIST] = lerp(.55f, .32f, w) * sg;
      arm(fa, .20f, lerp(-.43f, -.40f, w), .16f);
      arm(ba, -.26f, lerp(-.44f, -.34f, w), -.02f);
    }
    if (landT < .45f) {
      float a = landAmt * powf(1 - landT / .45f, 1.4f);
      t[P_CROUCH] = std::max(t[P_CROUCH], .22f + .56f * a);
      t[P_BEND] += .42f * a;
      t[fa] += .16f * a * sg;
      t[ba] -= .16f * a * sg;
      t[fa + 1] += .32f * a;
      t[ba + 1] += .30f * a;
      k = 24;
    }
    if (towA > .01f) {
      float w = towA;
      t[P_CROUCH] = lerp(t[P_CROUCH], .46f, w);
      t[P_BEND] = lerp(t[P_BEND], .34f, w);
      t[P_TWIST] = lerp(t[P_TWIST], .95f * sg, w);
      t[P_SHX] = -.10f * w * sg;
      arm(ba, -.34f, lerp(-.40f, -.16f, w), .16f);
    }
    if (manual) {
      set(fr, .18f, 0, 0, .42f);
      set(bk, -.315f, 0, 0, .05f);
      t[P_CROUCH] = .30f;
      t[P_BEND] = .30f;
      t[P_SHX] = -.12f * sg;
      arm(fa, .43f, -.10f + mBal * .22f, .10f);
      arm(ba, -.40f, -.10f - mBal * .22f, .06f);
    }
  }
  if (air) {
    float tuck = popped || vert ? smooth(.03f, .20f, airT) * smooth(.03f, .22f, tl) : .30f * smooth(0, .15f, airT), big = sat((airT + tl - .75f) / .5f);
    t[P_CROUCH] = lerp(.17f, .66f - .06f * big, tuck);
    t[P_BEND] = .20f + .42f * tuck;
    t[P_TWIST] = .42f * sg + clampf(spinV * .09f, -.6f, .6f);
    float in = .10f * sat(fabsf(spinV) / 6);
    arm(fa, .31f - in, lerp(-.30f, -.19f, tuck), .20f);
    arm(ba, -.36f + in, lerp(-.26f, .02f, tuck), .0f);
    k = 19;
    set(fr, .215f, 0, 0, .46f);
    set(bk, -.265f, 0, 0, .05f);
    if (popped && airT < .26f && !flip) {  // pop, drag the side of the front shoe up the grip, level out
      float d = smooth(.02f, .17f, airT);
      set(fr, lerp(.09f, .255f, d), .012f * sinf(PI * d), 0, .34f, -.10f, .62f * sinf(PI * sat(d * .9f + .1f)));
      set(bk, -.315f, 0, 0, .03f, -.50f * smooth(.13f, .03f, airT));
      if (airT < .06f) {
        t[P_CROUCH] = .06f;
        t[P_BEND] = .22f;
        arm(fa, .30f, -.10f, .20f);
        arm(ba, -.32f, -.02f, .10f);
        k = 30;
      } else
        k = 22;
    }
    if (flip) {
      float l = powf(std::max(0.f, sinf(PI * sat(fp / .93f))), .65f), kick = smooth(.02f, .20f, fp) * smooth(.62f, .34f, fp);
      t[P_CROUCH] = .60f;
      t[P_BEND] = .52f;
      float fy = .20f * l, by = .165f * l, fx = .215f, fz = 0, bx = -.265f, bz = 0, fpt = -.12f * l, bpt = -.16f * l, frl = 0;
      if (flip->roll > 0) {
        fz = -.17f * kick;
        fx += .13f * kick;
        fpt -= .45f * kick;
        frl = .35f * kick;
      }
      if (flip->roll < 0) {
        fz = .20f * kick;
        fx += .12f * kick;
        fpt += .38f * kick;
      }
      if (flip->shove > 0) {
        bz = -.17f * kick;
        by += .03f * kick;
        bpt -= .3f * kick;
      }
      if (flip->shove < 0) {
        bz = .12f * kick;
        fx += .05f * kick;
        fy += .05f * l;
      }
      if (flip->pitch != 0) {
        by = .055f * l;
        fy = .30f * l;
        fx = .30f;
        bpt = -.35f * l;
        t[P_CROUCH] = .52f;
      }
      set(fr, fx, fy, fz, .40f, fpt, frl);
      set(bk, bx, by, bz, .05f, bpt);
      float sway = sinf(PI * fp);
      arm(fa, .30f + .06f * sway, -.20f + .05f * sway, .20f);
      arm(ba, -.33f - .05f * sway, -.02f + .10f * sway, -.03f);
      k = 30;
    } else if (catchT < .16f) {
      t[P_CROUCH] = std::min(t[P_CROUCH], .50f);
      k = 30;
    }
    if (gi > .01f) {
      t[P_CROUCH] = lerp(t[P_CROUCH], .88f, gi);
      t[P_BEND] = lerp(t[P_BEND], .95f, gi);
      t[P_TWIST] = lerp(t[P_TWIST], .12f * sg, gi);
      arm(fa, .44f, .22f, .02f);
      k = 18;
    }
    if (gm > .01f) {
      t[P_CROUCH] = lerp(t[P_CROUCH], .70f, gm);
      t[P_BEND] = lerp(t[P_BEND], -.10f, gm);
      t[P_SHZ] = .30f * gm;
      t[P_TWIST] = lerp(t[P_TWIST], .30f * sg, gm);
      arm(ba, -.36f, .32f, .12f);
      k = 18;
    }
    if (tl < .15f && airT > .15f) {
      t[P_CROUCH] = .20f;
      t[P_BEND] = .26f;
      k = 22;
    }
  }
  if (st == SK_GRIND) {
    float w = bal * .34f;
    t[P_CROUCH] = .40f + .26f * crouch;
    t[P_BEND] = .36f + .20f * crouch;
    arm(fa, .40f, -.18f - w * sg, .14f);
    arm(ba, -.42f, -.10f + w * sg, .02f);
    if (gType == 1) {
      t[P_SHX] = -.13f * sg;
      set(bk, -.30f, 0, 0, .05f);
    }
    if (gType == 2) {
      t[P_SHX] = .13f * sg;
      set(fr, .27f, 0, 0, .45f);
    }
    if (gType >= 3) {
      bool ahead = dot(side, vel) > 0;
      t[P_TWIST] = (ahead ? .10f : .85f) * sg;
      t[P_HIPTW] = (ahead ? 0 : .3f) * sg;
      t[P_CROUCH] = .46f + .2f * crouch;
      t[P_BEND] = ahead ? .22f : .40f;
      if (gType == 5) {
        t[P_SHX] = .20f * sg;
        set(fr, .29f, 0, 0, .35f);
        set(bk, -.16f, 0, 0, .05f);
      }
    }
    if (landT < .3f) t[P_CROUCH] = std::max(t[P_CROUCH], .64f * (1 - landT));
  }

  // ---- the pushing or braking foot leaves the board; while it is planted it is pinned to the ground, not to the skater
  bool braking = st == SK_GROUND && brakeT > 0 && s > .2f, pushing = st == SK_GROUND && pushT >= 0;
  auto local = [&](vec3 w) { return qrot(qconj(qv), w - base) - vec3{0, DECK_Y, 0}; };
  float pin = 0;
  vec3 pinP;
  if (pushing) {
    if (rig.lastPush < 0) {
      rig.cycled = false;
      rig.down = false;
    }
    if (pushT < rig.lastPush) {
      rig.cycled = true;
      rig.down = false;
    }
    const float c0 = rig.cycled ? .18f : .25f, c1 = c0 + std::min(.28f, .76f / std::max(s, .5f)), a = pushT;
    float fwd;  // fwd: how far the pushing leg is in front, -1..1
    if (a < c0) {
      float q = smooth(rig.cycled ? 0 : .10f, c0, a);
      fwd = lerp(rig.cycled ? 0.f : -.6f, 1, q);
      set(bk, lerp(-.12f, .36f, q), lerp(-.01f, -DECK_Y, powf(q, 2.5f)), .20f, 1.36f, .16f * q);
      k = 26;
    } else if (a < c1) {
      float q = (a - c0) / (c1 - c0);
      fwd = 1 - 2 * q;
      if (!rig.down) {
        rig.down = true;
        rig.plant = base + qrot(qv, {pose[bk], 0, pose[bk + 2]});
        rig.plant.y = W.ground(rig.plant.x, rig.plant.z, pos.y + .25f).y;
      }
      pin = 1;
      pinP = local(rig.plant);
      set(bk, .3f, 0, .2f, 1.36f, lerp(.10f, 0, sat(q * 4)) - .75f * powf(sat((q - .35f) / .65f), 1.5f));
      k = 26;
    } else {
      if (rig.down) {
        rig.down = false;
        rig.vel[bk] *= .3f;
      }
      float q = smooth(c1, c1 + .14f, a), b = smooth(.56f, .78f, a);
      fwd = lerp(-1, 0, b);
      set(bk, lerp(lerp(-.42f, -.52f, q), -.12f, b), lerp(lerp(-DECK_Y, .05f, q), .0f, b), .20f, 1.30f, lerp(-1.05f, -.25f, b));
      k = 20;
    }
    float dn = smooth(c0 - .08f, c0, a) * smooth(c1 + .12f, c1, a);
    set(fr, .17f, 0, -.01f, 1.12f);
    t[P_CROUCH] = .20f + .10f * dn;
    t[P_BEND] = .44f + .08f * dn;
    t[P_TWIST] = (1.20f + .18f * fwd) * sg;
    t[P_HIPTW] = (1.15f - .14f * fwd) * sg;
    t[P_SHX] = .20f * sg;
    t[P_SHZ] = .065f;
    arm(fa, .10f + .30f * fwd, -.42f + .05f * fabsf(fwd), -.15f);
    arm(ba, .10f - .30f * fwd, -.42f + .05f * fabsf(fwd), .17f);
    rig.lastPush = a;
  } else {
    rig.lastPush = -1;
    rig.down = false;
  }
  if (braking) {
    set(bk, -.10f, -DECK_Y, .215f, 1.25f, .14f);
    set(fr, .17f, 0, -.01f, .95f);
    t[P_CROUCH] = .34f;
    t[P_SHX] = .06f * sg;
    t[P_SHZ] = .07f;
    t[P_BEND] = .24f;
    t[P_TWIST] = 1.0f * sg;
    t[P_HIPTW] = .95f * sg;
    arm(fa, .24f, -.30f, .02f);
    arm(ba, -.22f, -.24f, .26f);
    k = 15;
  }

  // critically damped springs: every joint eases in as well as out
  for (int i = 0; i < P_GRAB; i++) {
    float w = k * (i >= P_ALX ? (pushing ? .80f : 1.25f) : i >= P_LX && (pushing || flip) ? 2.3f : 1.9f);
    if (pin > 0 && (i == bk || i == bk + 1 || i == bk + 2)) {
      float to = i == bk ? pinP.x : i == bk + 1 ? damp(pose[i], pinP.y, 45, DT) : pinP.z;
      rig.vel[i] = (to - pose[i]) / DT;
      pose[i] = to;
      continue;
    }
    rig.vel[i] = (rig.vel[i] + w * w * (t[i] - pose[i]) * DT) / (1 + 2 * w * DT);
    pose[i] += rig.vel[i] * DT;
  }
  pose[P_GRAB] = (gi > gm ? gi : gm > 0 ? -gm : -smooth(.3f, 1, towA)) * sg;
  if (tow < 0) towA = damp(towA, 0, 12, DT);
  for (int q : {(int)P_LX, (int)P_RX}) {
    float z = fabsf(pose[q + 2]), in = smooth(.18f, .12f, z) * smooth(.52f, .44f, fabsf(pose[q]));
    pose[q + 1] = std::max(pose[q + 1], lerp(-DECK_Y, 0, in));
    if (st != SK_GROUND) pose[q + 1] = std::max(pose[q + 1], 0.f);
  }  // a foot steps over the edge of the deck, never through it

  // ---- balance axis: square to the ground along the roll, upright and leaning into the turn across it
  vec3 rt = norm(cross(yawDir(yaw), vec3{0, 1, 0})), fw = fwd(), want;
  if (st == SK_GROUND) {
    vec3 v{0, 1, 0};
    want = norm(v - fw * (dot(v, fw) * .94f * sat(s / 3)) + rt * (steer * .40f * sat(s / 6)));
  } else
    want = st == SK_GRIND ? norm(up + rt * bal * .50f) : vert ? up : norm(up + vec3{0, .8f, 0});
  rig.bodyV = (rig.bodyV + (want - body) * (22.f * 22 * DT)) / (1 + 44 * DT);
  body = norm(body + rig.bodyV * DT);
  vec3 gp = bpos + qrot(dq, {(gi > gm ? -.03f : .05f) * sg, DECK_Y, gi > gm ? .103f : -.103f});
  if (gi + gm < .01f && towA > .01f) gp = towP;
  sk = skaterSkel(pose, base, dq, body, look, gp);
}
// ---- the harbour in motion ---------------------------------------------------
// River traffic, buoys, gulls and the lights of the crossing. Everything here is a function of gTime and gEnv alone, so a replay shows it as it was.
struct Harbor {
  enum { RING, FERRY, TUG, BARGE, SAIL_A, SAIL_B, BUOY_R, BUOY_G, N };
  GpuMesh mesh[N];
  bool built = false;
  using Run = gridlock_HarborRun;
  static_assert(TUG == 2 && BARGE == 3 && SAIL_A == 4 && SAIL_B == 5 && BUOY_R == 6 && BUOY_G == 7);
  void build() {
    built = true;
    for (int i = 0; i < N; i++) {
      Kit k;
      MB m = k.mb();
      if (i == RING) k.tourBoat({0, 0, 0}, 0, 44, 9.5f, 2, 0xf4f4f0, 0x2a7a4a, 16, true);
      if (i == FERRY) k.tourBoat({0, 0, 0}, 0, 32, 9, 2, 0x1f3f8a, 0xf2c21a, 19, true);
      if (i == SAIL_A) k.sailBoat({0, 0, 0}, 0, 11, 3, true);
      if (i == SAIL_B) k.sailBoat({0, 0, 0}, 0, 9, 8, true);
      if (i == TUG) {
        Kit::hull(m, 22, 7.4f, .2f, 1.6f, S(0x7a1f1c, M_METAL, .6f), 0x15161a, 12, .55f, .7f, .85f);
        m.st = S(0x6a4a3a, M_PLAIN, .8f);
        Kit::deckTop(m, 22, 7.4f, -.2f, .55f, .85f, 0, 10);
        m.st = S(0xe8dcc0, M_PLAIN, .5f);
        m.bbox({6, -.2f, -2.2f}, {14, 2.4f, 2.2f}, 4);
        m.bbox({9, 2.4f, -1.8f}, {13.4f, 5.6f, 1.8f}, 4);
        m.st = S(0x24343a, M_METAL, .1f, 0, .9f);
        m.bbox({8.96f, 4.0f, -1.84f}, {13.44f, 5.0f, 1.84f}, 12);
        m.st = S(0x15161a, M_METAL, .6f);
        m.cyl({6.8f, 2.4f, 0}, {6.6f, 6.0f, 0}, .7f, .6f, 14);
        m.st = S(0xf2b01a, M_PLAIN, .5f);
        m.cyl({6.72f, 4.2f, 0}, {6.68f, 4.9f, 0}, .7f, .69f, 14, false);
        m.st = S(0xb8bcbc, M_METAL, .4f);
        m.cyl({11, 5.6f, 0}, {11, 9.4f, 0}, .08f, .04f, 8);
        m.st = S(0x161718, M_RUBBER, .9f);
        for (float z = -2.8f; z < 3; z += 1.4f) m.cyl({21.4f - fabsf(z) * .9f, -.6f, z}, {21.8f - fabsf(z) * .9f, -.6f, z}, .55f, .55f, 12);
      }
      if (i == BARGE) {
        m.st = S(0x5a4038, M_METAL, .85f);
        m.bbox({0, -3, -6}, {52, -.2f, 6});
        m.st = S(0x7a6a4a, M_ROOF, .95f);
        for (float x : {9.f, 21.f, 33.f, 44.f}) m.cyl({x, -.2f, 0}, {x, 3.6f, 0}, 5.6f, .5f, 20);
        m.st = S(0x6a4a40, M_METAL, .85f);
        for (float z : {-5.8f, 5.8f}) m.bbox({0, -.2f, z - .15f}, {52, .7f, z + .15f});
      }
      if (i == BUOY_R || i == BUOY_G) {
        Finish c = S(i == BUOY_R ? 0xb8241c : 0x1f7a44, M_METAL, .5f);
        m.st = c;
        m.cyl({0, -.5f, 0}, {0, .55f, 0}, 1.1f, 1.1f, 18);
        for (int q = 0; q < 4; q++) {
          vec3 d = yawDir(q * PI / 2 + .4f);
          m.cyl(d * .8f + vec3{0, .5f, 0}, d * .22f + vec3{0, 3.1f, 0}, .05f, .05f, 6, false);
          m.quad(d * .5f + vec3{0, 1.7f, 0}, d * .5f + vec3{0, 1.7f, 0}, d * .28f + vec3{0, 2.7f, 0}, d * .28f + vec3{0, 2.7f, 0});
        }
        if (i == BUOY_R)
          m.cyl({0, 1.7f, 0}, {0, 2.7f, 0}, .42f, .06f, 12);
        else
          m.cyl({0, 1.7f, 0}, {0, 2.6f, 0}, .36f, .36f, 12);
        m.cyl({0, 3.0f, 0}, {0, 3.15f, 0}, .3f, .3f, 12);
        m.st = S(0xe8e4d8, M_PLAIN, .4f);
        m.cyl({0, 3.15f, 0}, {0, 3.45f, 0}, .12f, .12f, 10);
      }
      k.edges();
      mesh[i].upload(k.mesh);
    }
  }
  // A lamp seen from anywhere: a small glowing diamond that never shrinks below about a pixel.
  static void bulb(MB &b, vec3 p, vec3 eye, vec3 c, float r, float e) {
    vec3 d = p - eye;
    vec3 s = norm(cross(d, vec3{0, 1, 0})) * r, u = norm(cross(s, d)) * r;
    b.st = S(c, M_GLOW, .5f, e);
    b.quad(p - u, p + s, p + u, p - s);
  }
  void wake(MB &b, vec3 p, float dir, float B, float v) {
    b.st = S(0xa8bcc0, M_PLAIN, .5f);
    float y = WATER_Y + .04f;
    for (float s : {-1.f, 1.f}) {
      vec3 a{p.x + s * B * .42f, y, p.z}, c{p.x + s * (B * .42f + v * 2.2f), y, p.z - dir * v * 6};
      b.quad(a, a + vec3{0, 0, dir * .1f}, c, c + vec3{-s * .5f, 0, 0});
    }
    b.st = S(0x93aab0, M_PLAIN, .5f);
    b.quad({p.x - B * .3f, y, p.z}, {p.x + B * .3f, y, p.z}, {p.x + B * .16f, y, p.z - dir * v * 4}, {p.x - B * .16f, y, p.z - dir * v * 4});
  }
  void gulls(MB &b, vec3 eye) {
    float x = eye.x < -300 ? clampf(eye.x, NJ_SHORE + 30, SHORE_W - 30) : eye.x > 1750 ? SHORE_E + 12.f : 1e9f;
    if (x > 1e8f || eye.y > 90) return;
    int k0 = (int)floorf(eye.z / 80);
    for (int k = k0 - 1; k <= k0 + 2; k++)
      for (int i = 0; i < 4; i++) {
        Rng r(k * 97 + i * 13 + 5);
        r.f();
        float R = r.r(9, 26), w = r.r(.28f, .45f) * (r.chance(.5f) ? 1 : -1), h = r.r(7, 24), a = r.r(0, TAU) + gTime * w;
        vec3 c{x + r.r(-24, 24), h + sinf(gTime * .3f + i) * 1.6f, k * 80 + r.r(0, 80)}, p = c + vec3{cosf(a) * R, 0, sinf(a) * R};
        if (len(p - eye) > 170) continue;
        vec3 f = vec3{-sinf(a), 0, cosf(a)} * sgn(w), s{-f.z, 0, f.x};
        float gl = sinf(gTime * .5f + i * 2 + k), fl = gl > .1f ? sinf(gTime * 9 + i) * .5f : .16f;
        vec3 up{0, 1, 0}, in = s * (.3f * sgn(w)) + up;
        b.st = S(0xf0efe8, M_PLAIN, .7f);
        b.ball(p, {.09f, .08f, .09f}, 7, 5);
        b.quad(p + f * .32f + in * .01f, p - s * .07f, p - f * .34f, p + s * .07f);
        for (float q : {-1.f, 1.f}) {
          vec3 o = norm(s * q + up * fl), t = norm(s * q - up * (.18f + fl * .5f) - f * .35f), e = p + o * .42f;
          b.st = S(0xc4c8ca, M_PLAIN, .7f);
          b.quad(p + f * .13f, p - f * .12f, e - f * .08f, e + f * .15f);
          b.st = S(0xb4b8bc, M_PLAIN, .7f);
          b.quad(e + f * .15f, e - f * .08f, e + t * .5f - f * .02f, e + t * .5f + f * .02f);
        }
      }
  }
  void draw(MB &b, const View &v) {
    if (!built) build();
    static const Run run[] = {{RING, -880, 300, 5.2f, 44, 9.5f},     {FERRY, -960, -500, -7.5f, 32, 9},    {TUG, -930, 700, 2.6f, 22, 7.4f},
                              {RING, -905, -1300, -5.0f, 44, 9.5f}, {SAIL_A, -815, -200, 1.8f, 11, 3.3f}, {SAIL_B, -983, 120, -1.5f, 9, 2.7f},
                              {SAIL_A, -790, 560, -1.7f, 11, 3.3f},  {SAIL_B, -765, -620, 1.6f, 9, 2.7f}, {FERRY, 1985, 200, 6.4f, 32, 9}};
    static const gridlock_HarborFixture lit[] = {{{TOLL_X, NJ_Y + 5.6f, BR_Z - 10}, 0xe8f4ff, 20}, {{TOLL_X, NJ_Y + 5.6f, BR_Z}, 0xe8f4ff, 20}, {{TOLL_X, NJ_Y + 5.6f, BR_Z + 10}, 0xe8f4ff, 20},
               {{NJ_YARD.x, 9, NJ_YARD.z}, 0xffd8a0, 34},        {{-1588, NJ_Y + 9, -346}, 0xfff0d8, 30},     {{-1392, NJ_Y + 5, -560}, 0xffe0b0, 18},
               {{-1696, PIT_Y + 14, 600}, 0xfff4e0, 60}};
    // Kit supplies the same profile that built the bridge. Only the camera,
    // simulation clock and dusk change when a replay moves through this view.
    static const auto cables = [] {
      std::vector<gridlock_DynamicsVec> points;
      for (float s : {-1.f, 1.f})
        for (float x = Kit::CAB_E - 6; x > Kit::CAB_W + 6; x -= 9.6f)
          points.push_back({x, Kit::cableY(x) + .75f, BR_Z + s * Kit::cableZ(x)});
      return points;
    }();
    static const float east = bridgeY(BR_TOWER_E), west = bridgeY(BR_TOWER_W);
    const gridlock_HarborView view{{v.eye.x, v.eye.y, v.eye.z}, gTime, gEnv.night(), WATER_Y,
                                   AIR_RUN, NJ_LOW, AIR_Z0, AIR_Z1, BR_Z, Kit::TOWER_TOP,
                                   {BR_TOWER_E, BR_TOWER_W}, {east, west}};
    gridlock_HarborObject objects[std::size(run) + 14]{};  // barge must be a valid bool on entry
    gridlock_HarborLight lights[std::size(lit) + 4];
    // Three navigation lamps per ship, one per buoy, four runway rows,
    // thresholds, approach lights, tower beacons and the bridge cables.
    static std::vector<gridlock_HarborLamp> lamps(3 * std::size(run) + 14 + 4 * (size_t((AIR_Z1 - AIR_Z0) / 30) + 1)
                                                 + 18 + 8 + 8 + cables.size());
    const auto batch = bloodCall<grid_harbor_draw>(&view, run, std::size(run), cables.data(), cables.size(), lit, std::size(lit),
                                                    objects, std::size(objects), lamps.data(), lamps.size(), lights, std::size(lights));
    const auto point = [](gridlock_DynamicsVec p) -> vec3 { return {p.x, p.y, p.z}; };
    size_t lamp = 0;
    auto glow = [&](size_t end) {
      while (lamp < end) {
        const auto &l = lamps[lamp++];
        bulb(b, point(l.p), v.eye, rgb(l.colour), l.radius, l.energy);
      }
    };
    for (size_t i = 0; i < batch.objects; ++i) {
      const auto &o = objects[i];
      const vec3 p = point(o.p);
      const mat4 base = o.direction ? mAt(p, o.yaw) : mTrans(p);
      R.inst(&mesh[o.mesh], base * mQuat(qaxis(point(o.axis), o.angle)));
      if (o.direction) wake(b, p, o.direction, o.width, o.speed);
      if (o.barge) R.inst(&mesh[BARGE], mAt({p.x, p.y, o.tow}, o.yaw));
      glow(o.lamp_end);
    }
    glow(batch.before_gulls);
    gulls(b, v.eye);
    glow(batch.lamps);
    for (size_t i = 0; i < batch.lights; ++i) {
      const auto &l = lights[i];
      R.light(point(l.p), rgb(l.colour) * l.gain, l.radius, point(l.direction), l.cone);
    }
  }
};
static Harbor harbor;

// Real, stealable vehicles left standing in the lots, yards and stunt spots across the river and along the piers; the traffic system only parks at kerbs.
struct Lots {
  using Spot = gridlock_LotSpot;
  using Held = gridlock_LotHeld;
  std::vector<Spot> spot;
  std::vector<Held> held;
  std::vector<gridlock_LotJob> jobs;
  int tick = 0;
  void init() {
    const float Y = NJ_Y + 2, L = NJ_LOW + 2, q = PI / 2;
    spot = {{VK_SEDAN, -1531.5f, -863.3f, Y, -q, 3},
            {VK_CHOPPER, -1513.5f, -863.3f, Y, -q, 3},
            {VK_VAN, -1451.5f, -796, Y, 0, 0},
            {VK_MUSCLE, -1531.6f, -688, Y, q, 2.75f},
            {VK_COMPACT, -1482.1f, -702, Y, -q, 2.75f},
            {VK_SEDAN, -1700.6f, -849.5f, Y, q, 2.75f},
            {VK_SUV, -1651.1f, -819.5f, Y, -q, 2.75f},
            {VK_COMPACT, -1615.4f, -807.5f, Y, q, 2.75f},
            {VK_SPORT, -1588, 80, Y, 0, 0},
            {VK_MUSCLE, -1588, 86, Y, 0, 0},
            {VK_SPORTBIKE, -1650, 84, Y, q, 2},
            {VK_TRUCK, -1700, 92, Y, q, 4},
            {VK_TRUCK, -1650, 280, Y, 0, 9},
            {VK_BMX, -1578, -340, Y, PI, 1.2f},
            {VK_BMX, -1602, -339, Y, 0, 1.2f},
            {VK_SCOOTER, -1400, -536, Y, 0, 1.4f},
            {VK_MUSCLE, -1540, -440, Y, 0, 0},
            {VK_SPORT, -1806, -440, Y, -q, 0},
            {VK_LIMO, -1238, 612, L, 0, 0},
            {VK_VAN, -1190, 584, L, q, 3.2f},
            {VK_COMPACT, -1284, -286, L, q, 0},
            {VK_SPORTBIKE, -1284, -1012, L, .4f, 0},
            {VK_BMX, -166, -748.4f, 30, PI, 1.4f},
            {VK_BMX, -600, -748.4f, 60, 0, 1.4f},
            {VK_SPORTBIKE, -486, 8, 2.2f, PI, 0},
            {VK_COMPACT, -600, -262, 11, q, 2.8f},
            {VK_SPORT, -540, -262, 11, q, 2.8f},
            {VK_LIMO, -488, 946, 2.2f, 0, 0},
            {VK_SEDAN, -510, 640, 2.2f, q, 2.9f},
            {VK_POLICE, -492, 628, 2.2f, q, 2.9f},
            {VK_SPORTBIKE, -26.5f, -4.9f, 2.2f, .12f, 1.8f},
            {VK_CLASSIC, -24.5f, 3.2f, 2.2f, PI - .16f, 0},
            {VK_BMX, -28.6f, 7.7f, 2.2f, -q, 1.2f}};  // the last three: in sight of where the game begins
    vec3 g = NJ_TRACK[0], f = norm(flat(NJ_TRACK[1] - g)), r{-f.z, 0, f.x};
    for (int i = 0; i < 4; i++) {
      vec3 p = g - f * 7 + r * ((i - 1.5f) * 1.7f);
      spot.push_back({i == 3 ? VK_BMX : i == 2 ? VK_SCOOTER : VK_SPORTBIKE, p.x, p.z, PIT_Y + 4, atan2f(f.z, f.x), 0});
    }
    held.resize(spot.size(), Held{-1, 0, false});
    jobs.resize(spot.size());
    bloodCall<grid_lots_init>(spot.data(), spot.size(), BR_Z);
  }
  // Probe the precomputed stalls in order, against the live garage and world.
  bool place(const Spot &s, vec3 &p) const {
    bool live = false;
    for (auto &t : W.tile) live |= t->state == Tile::LIVE && t->dist({s.tile_x, 0, s.z}) <= 0;
    if (!live) return false;
    vec3 f{s.fx, 0, s.fz};
    float h = VEH[s.kind].half.x;
    for (int k = 0; k < s.count; k++) {
      p = {s.stalls[k], 0, s.z};
      p.y = W.ground(p.x, p.z, s.y).y;
      bool ok = cars.nearest(p + vec3{0, .7f, 0}, .5f) < 0;
      for (float o : {-h, 0.f, h})
        W.near(p.x + f.x * o, p.z + f.z * o, 2, [&](int, const Solid &q) {
          float u, v;
          ok &= !(q.yb > p.y + .35f && q.y0 < p.y + 1.3f && q.local(p.x + f.x * o, p.z + f.z * o, u, v, VEH[s.kind].half.z));
          return !ok;
        });
      if (ok) return true;
    }
    return false;
  }
  void step(vec3 c) {
    if (spot.empty()) init();
    if (tick++ % 30) return;
    gridlock_LotCar fleet[VEH_MAX];
    for (int i = 0; i < VEH_MAX; ++i) {
      const auto &v = cars.v[i];
      fleet[i] = {v.gen, v.driver, v.on, v.mode == VM_PARKED, v.stolen};
    }
    auto run = bloodCall<grid_lots_step>(c.x, c.z, spot.data(), spot.size(), held.data(), held.size(),
                                         fleet, VEH_MAX, jobs.data(), jobs.size());
    for (size_t j = 0; j < run.count; ++j) {
      const auto &job = jobs[j];
      if (job.release >= 0) {
        cars.remove(job.release);
        continue;
      }
      const Spot &s = spot[job.index];
      vec3 p;
      if (run.room <= 0 || !place(s, p)) continue;
      Held &h = held[job.index];
      h.car = cars.spawn(s.kind, p, s.yaw);
      if (h.car >= 0) {
        h.gen = cars.v[h.car].gen;
        --run.room;
      }
    }
  }
};
static Lots lots;
