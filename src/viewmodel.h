#pragma once
#include "weapon_detail.h"
// hands and weapons as he sees them himself. Part of the single translation unit gridlock.cpp: order matters, see there.
// ============================================================================
//  HANDS AND WEAPONS IN FIRST PERSON
// ============================================================================
// Two frames are used. The camera's: x forward, y up, z right, the eye in the origin, metres. A weapon's: x along the barrel, y up, z right, the middle of the
// grip in the origin. Everything is put together afresh for every picture from pieces that are modelled once.
struct Viewmodel {
  // ---- hands ----
  // Left hand, wrist in the origin: x along the fingers, y off the back of the hand, z on the thumb side. The right one is its mirror image.
  enum Pose { P_TRIGGER, P_SUPPORT, P_UNDER, P_FIST, P_CLUB, P_KNOB, P_MAG, P_N, P_LEFT = P_N, P_RIGHT, P_CLIP };  // the last three: fitted to the weapon in hand and to its magazine
  static constexpr float BEND[P_N][4][3] = {// index, middle, ring, little finger: the three joints, radians
                                          {{.27f, .98f, .63f}, {1.32f, 1.16f, .62f}, {1.34f, 1.18f, .65f}, {1.30f, 1.20f, .69f}},
                                          {{.88f, .89f, .54f}, {.94f, .98f, .56f}, {.98f, 1.04f, .62f}, {1.12f, 1.12f, .70f}},
                                          {{.92f, 1.02f, .45f}, {.95f, 1.06f, .48f}, {.98f, 1.08f, .48f}, {1.02f, 1.10f, .50f}},
                                          {{1.42f, 1.62f, .85f}, {1.45f, 1.62f, .85f}, {1.48f, 1.62f, .85f}, {1.50f, 1.62f, .85f}},
                                          {{1.05f, 1.35f, .65f}, {1.08f, 1.38f, .65f}, {1.10f, 1.40f, .65f}, {1.14f, 1.40f, .65f}},
                                          {{.50f, .92f, .62f}, {1.02f, 1.30f, .70f}, {1.24f, 1.38f, .72f}, {1.36f, 1.40f, .74f}},
                                          {{.60f, 1.45f, .90f}, {.68f, 1.50f, .90f}, {.76f, 1.55f, .90f}, {.86f, 1.55f, .90f}}};
  // the thumb: out of its ball, two joints
  static constexpr vec3 THUMB[P_N][5] = {{{.012f, -.004f, .020f}, {.028f, -.027f, .036f}, {.044f, -.050f, .042f}, {.066f, -.066f, .040f}, {.088f, -.076f, .035f}},
                                   {{.012f, -.004f, .020f}, {.036f, -.010f, .040f}, {.058f, -.019f, .049f}, {.083f, -.024f, .050f}, {.105f, -.024f, .047f}},
                                   {{.012f, -.004f, .020f}, {.024f, -.016f, .038f}, {.035f, -.035f, .045f}, {.047f, -.056f, .042f}, {.060f, -.072f, .031f}},
                                   {{.012f, -.004f, .020f}, {.034f, -.018f, .034f}, {.056f, -.034f, .034f}, {.074f, -.043f, .018f}, {.084f, -.045f, .001f}},
                                   {{.012f, -.004f, .020f}, {.034f, -.020f, .036f}, {.055f, -.037f, .036f}, {.074f, -.048f, .024f}, {.086f, -.052f, .008f}},
                                   {{.012f, -.004f, .020f}, {.028f, -.006f, .040f}, {.044f, -.010f, .056f}, {.072f, -.020f, .060f}, {.098f, -.036f, .052f}},
                                   {{.012f, -.004f, .020f}, {.026f, -.018f, .038f}, {.042f, -.034f, .050f}, {.066f, -.050f, .058f}, {.090f, -.060f, .056f}}};

  // ---- arms ----
  // From the wrist back to an elbow that hangs down and out. Too far away for the arm, the shoulder comes along: nobody sees it.
  struct Grip {
    vec3 w, x, y;  // wrist, along the fingers, off the back of the hand
  };
  static Grip grip(vec3 w, vec3 x, vec3 y) {
    x = norm(x);
    return {w, x, norm(projPlane(y, x))};
  }
  static Grip mix(const Grip &a, const Grip &b, float k) { return grip(lerp(a.w, b.w, k), lerp(a.x, b.x, k), lerp(a.y, b.y, k)); }
  static Grip put(const mat4 &X, const Grip &g) { return {xform(X, g.w), xdir(X, g.x), xdir(X, g.y)}; }
  struct Fingers {
    float bend[4][3];
    vec3 thumb[5];
  };
  static const gridlock_HandShape *shape(const Fingers &f) {
    static_assert(sizeof(Fingers) == sizeof(gridlock_HandShape) && std::is_trivially_copyable_v<Fingers>);
    return reinterpret_cast<const gridlock_HandShape *>(&f);
  }
  Fingers fingers(int from, int to, float k) const {
    const Fingers a = posed(from), b = posed(to);
    if (from == to || k <= 0) return a;
    if (k >= 1) return b;
    const Fingers open = posed(P_SUPPORT);
    const auto o = bloodCall<grid_hand_between>(shape(a), shape(b), shape(open), k);
    return __builtin_bit_cast(Fingers, o);
  }
  // ---- a hand fitted to its weapon ----
  struct Fit {
    bool done = false;
    float inside = 0, away = 0;  // the deepest a fitted finger still is in the weapon, and how far the palm is off it, metres
    Grip g;
    Fingers f;
  } fit[WP_N][3];
  Fingers posed(int p) const {
    if (p >= P_N) return fit[shown][p - P_N].f;
    Fingers f;
    memcpy(f.bend, BEND[p], sizeof f.bend);
    for (int i = 0; i < 5; i++) f.thumb[i] = THUMB[p][i];
    return f;
  }
  // g, pose: roughly where the hand goes. first: the first finger that closes (1 leaves the index finger at the trigger); thumb: whether it closes as well.
  static Fit fitHand(const Surface &s, const Grip &g, int pose, int side, int first, bool thumb, bool foreEndGrip = false) {
    using Face = gridlock_PalmFace;
    static_assert(sizeof(Surface::Tri) == sizeof(Face) && offsetof(Surface::Tri, n) == offsetof(Face, n) && std::is_trivially_copyable_v<Surface::Tri>);
    static_assert(sizeof(Grip) == sizeof(gridlock_HandGrip) && sizeof(vec3) == sizeof(gridlock_DynamicsVec));
    Fit o;
    memcpy(o.f.bend, BEND[pose], sizeof o.f.bend);
    for (int i = 0; i < 5; i++) o.f.thumb[i] = THUMB[pose][i];
    const Bodies::Body &b = gBodies.body[gBodies.pick(player.look, Bodies::hash(player.look))];
    float thick[15];
    std::vector<vec3> palm;
    gBodies.flesh(b, side > 0, thick, palm);
    const auto start = __builtin_bit_cast(gridlock_HandGrip, g);
    const gridlock_HandRule rule{(uint64_t)first, side > 0, thumb, foreEndGrip};
    const Face none{};
    const vec3 no{};
    const auto fit = bloodCall<grid_hand_close>(Bodies::bones(b), B_N, thick, 15, reinterpret_cast<const gridlock_DynamicsVec *>(palm.empty() ? &no : palm.data()), palm.size(),
                                                s.tri.empty() ? &none : reinterpret_cast<const Face *>(s.tri.data()), s.tri.size(), &start, &rule,
                                                reinterpret_cast<gridlock_HandShape *>(&o.f));
    o.inside = fit.inside, o.away = fit.away;
    o.g = g, o.g.w = __builtin_bit_cast(vec3, fit.crease), o.done = true;
    return o;
  }
  // Everything in the mesh so far, seen from the weapon.
  static Surface around(const Mesh &m, const mat4 &inv, vec3 mid) {
    Surface s;
    for (size_t i = 0; i + 2 < m.i.size(); i += 3) s.add(xform(inv, m.v[m.i[i]].p), xform(inv, m.v[m.i[i + 1]].p), xform(inv, m.v[m.i[i + 2]].p), mid, .13f);
    return s;
  }
  static constexpr float CREASE = .024f;  // the joint lies deeper than the crease of the skin
  static vec3 knob(bool right, float *gap = nullptr) {
    Fingers f;
    memcpy(f.bend, BEND[P_KNOB], sizeof f.bend);
    for (int i = 0; i < 5; i++) f.thumb[i] = THUMB[P_KNOB][i];
    const auto p = bloodCall<grid_hand_pinch>(Bodies::bones(gBodies.body[gBodies.pick(player.look, Bodies::hash(player.look))]), B_N, right, shape(f));
    if (gap) *gap = p.gap;
    return __builtin_bit_cast(vec3, p.at);
  }
  // The hand that has p between its thumb and index finger: x along the fingers, y off the back of the hand.
  static Grip pinch(vec3 p, vec3 x, vec3 y, float side) {
    Grip g = grip({}, x, y);
    const vec3 c = knob(side > 0);
    g.w = p - g.x * (c.x - CREASE) - g.y * c.y + cross(g.x, g.y) * (c.z * side);
    return g;
  }
  vec3 magEnd(int which) {  // the middle of a magazine's foot, in the weapon's frame: pistol, SMG
    static vec3 at[2];
    static bool have = false;
    if (!have) {
      have = true;
      for (int k = 0; k < 2; k++) {
        std::vector<vec3> p;
        for (auto &v : gBodies.gun[k ? Bodies::GU_SMAG : Bodies::GU_MAG].v) p.push_back(vec3{(float)v.p[0], (float)v.p[1], (float)v.p[2]} / 20000.f);
        float low = 9, n = 0;
        for (vec3 q : p) low = std::min(low, q.y);
        for (vec3 q : p)
          if (q.y < low + .012f) at[k] += q, n++;
        at[k] = at[k] / n;
      }
    }
    return at[which];
  }
  static vec3 clip(float u) {  // where the lowest of the five rounds is on its way from the belt into the rifle
    const float k = smooth(.24f, .44f, u);
    return lerp(vec3{-.02f, -.28f, -.16f}, vec3{.135f, .112f, 0}, k) + vec3{0, .05f, -.05f} * sinf(PI * k) - vec3{0, .085f * smooth(.48f, .58f, u), 0};
  }
  static void slug(MB &b, vec3 p, vec3 x) {
    b.st = S(0x9c1f1a, M_PLAIN, .45f);
    b.cyl(p - x * .018f, p + x * .032f, .0092f, .0092f, 14);
    b.st = S(0xc29a51, M_METAL, .24f);
    b.cyl(p - x * .031f, p - x * .018f, .0095f, .0095f, 14);
  }
  void hold(MB &b, const Grip &g, int pose, float side, int next = -1, float k = 0) {
    const vec3 w = g.w - g.x * CREASE;
    const Fingers f = fingers(pose, next < 0 ? pose : next, k);
    const gridlock_DynamicsVec at = __builtin_bit_cast(gridlock_DynamicsVec, w);
    const auto bent = bloodCall<grid_hand_elbow>(&at, side);
    const vec3 sh = __builtin_bit_cast(vec3, bent.shoulder), el = __builtin_bit_cast(vec3, bent.elbow);
    return gBodies.arm(*b.out, player.look, player.look.top, side > 0, sh, el, w, {g.x, g.y, cross(g.x, g.y) * (side > 0 ? -1.f : 1.f)}, f.bend, f.thumb);
  }

  // ---- movement ----
  int shown = WP_FISTS;
  float load = 0, rackSeen = 9;  // shotgun: the left hand is off the pump; where the pump was in the last picture
  gridlock_ViewStance stance{};
  float &up = stance.up, &sprint = stance.sprint, &guard = stance.guard, &air = stance.air, &t = stance.clock, &side_ = stance.side;
  gridlock_ViewMotion motion{};
  unsigned seenDischarge=0;
  gridlock_SpentCase brass[28]{};
  static gridlock_SpentCase spent(vec3 p, vec3 v, float length, quat q = {0, 0, 0, 1}, vec3 w = {}) {
    return {{p.x,p.y,p.z}, {v.x,v.y,v.z}, {w.x,w.y,w.z}, {q.x,q.y,q.z,q.w}, 0, length, length > .055f ? .0092f : .0049f, 0};
  }
  unsigned nextBrass=0;
  void animateCases(float dt) {
    for (auto &c : brass) if (c.length > 0 && c.age < 3.6f) {
      const auto floor = W.ground(c.p.x, c.p.z, c.p.y + .19f);
      const gridlock_CaseFloor at{floor.y, floor.surf == SF_GRASS || floor.surf == SF_DIRT || floor.surf == SF_WATER, floor.surf == SF_WOOD};
      const int before = c.bounces;
      const float hard = bloodCall<grid_case_step>(&c, &at, dt);
      if (hard > 0 && before < 2)
        snd.at(SX_CASING, __builtin_bit_cast(vec3, c.p), .21f * (at.wood ? .54f : 1.f) * sat(hard / 4.f), (c.length > .03f ? .81f : 1.f) * (.98f + .045f * sinf(c.q.y * 9)));
    }
  }
  void drawCases(MB &b,vec3 eye) const {
    for(const auto &e:brass) if(e.length>0 && e.age<3.6f){
      struct { vec3 p; float length; } c{__builtin_bit_cast(vec3,e.p),e.length};
      if(dot(c.p-eye,c.p-eye)>=100) continue;
      vec3 axis=qrot({e.q.x,e.q.y,e.q.z,e.q.w},{1,0,0});
      vec3 h=axis*(c.length*.5f);
      if(c.length>.055f){  // red plastic with a brass foot
        b.st=S(0x9c1f1a,M_PLAIN,.45f);
        b.cyl(c.p-h,c.p+h,.0092f,.0092f,10);
        b.st=S(0xc29a51,M_METAL,.24f);
        b.cyl(c.p-h,c.p-h+axis*.013f,.0098f,.0098f,10);
        b.st=S(0x201c1a,M_PLAIN,.8f);
        b.cyl(c.p+h,c.p+h+axis*.0004f,.0080f,.0080f,10);
        continue;
      }
      b.st=S(0xc29a51,M_METAL,.24f);
      b.cyl(c.p-h,c.p+h,.0049f,.0047f,8);
      b.st=S(0xe4c680,M_METAL,.23f);
      b.cyl(c.p-h,c.p-h+axis*.002f,.0054f,.0054f,8);
      b.st=S(0x302515,M_PLAIN,.7f);
      b.cyl(c.p+h,c.p+h+axis*.0003f,.0038f,.0038f,8);
    }
  }
  vec2 orbit{0, 0};  // for the pictures of tests/fps.cpp: seen from somewhere else, round to the side and up
  vec3 orbitAt{.38f, -.15f, .08f};
  float orbitZoom = 1;
  float yaw0 = 0, pitch0 = 0, shotSeen = 9, flashA = 0;
  static vec3 trail(float pitchRate, float yawRate) {
    // Limit the target instead of clipping the spring mid-flight.
    return {0, .035f*tanhf(pitchRate*1.3f), -.045f*tanhf(yawRate)};
  }
  static mat4 rot(float pitch, float yaw, float roll) {  // muzzle up, muzzle to the right, top to the right
    return mQuat(qaxis({0, 1, 0}, -yaw)) * mQuat(qaxis({0, 0, 1}, pitch)) * mQuat(qaxis({1, 0, 0}, roll));
  }
  void draw(const Snap &s, const View &v, bool play, float dt) {
    R.heldOn = false;
    if (!fps.active() || s.mode != PM_FOOT) {
      up = 0;
      motion = {};
      shown = hero.weapon;
      return;
    }
    if (gBodies.gun.size() < Bodies::GU_N) return;  // no pictures, no weapons
    const int presented = shown;
    const bool pistol = shown == WP_PISTOL, smg = shown == WP_SMG, rifle = shown == WP_RIFLE, pump = shown == WP_SHOTGUN, mg = shown == WP_MG, rpg = shown == WP_RPG,
               gun = pistol || smg || rifle || pump || mg || rpg;
    // the weapon in hand goes down, the next one comes up
    const bool away = shown != hero.weapon || player.act == Player::A_CLIMB || player.act == Player::A_VAULT || player.act == Player::A_FENCE || !play || !fps.inside;
    const vec3 rt{-sinf(mcam.yaw), 0, cosf(mcam.yaw)}, fw = yawDir(mcam.yaw);
    const gridlock_StanceInput body{dt, dot(s.vel, rt), dot(s.vel, fw), s.vel.y, player.windedT > 0 ? 1.f : smooth(.70f, .10f, hero.stamina),
                                    away, player.act == Player::A_HIT, player.sprinting && fps.reloadT <= 0, bool(s.flags & SNF_GROUND)};
    bloodCall<grid_view_stance>(&stance, &body);
    if (shown != hero.weapon && up <= 0) shown = hero.weapon;
    const float ads = smooth(0, 1, player.aimW) * (gun ? 1 : 0), bob = fps.bob ? mcam.walk_ : mcam.walk_ * .5f;
    vec3 lag{};
    const bool resetSway = dt > 0 && (dt > .15f || up <= dt*3.6f);
    // turning the head: the weapon follows a little late
    if (dt > 0) {
      const float dy = clampf(wrapPi(mcam.yaw - yaw0) / dt, -9, 9), dp = clampf((mcam.pitch - pitch0) / dt, -9, 9);
      yaw0 = mcam.yaw;
      pitch0 = mcam.pitch;
      if (!resetSway) lag = trail(dp,dy);
    }
    // A render-only pass (dt == 0) must not fire the same impulse twice.
    const gridlock_CycleInput timing{
        presented, hero.weapon, fps.lastGun, dt, shotSeen, fps.restT, rackSeen, fps.rackT, load,
        fps.reloadT, fps.reloadD, seenDischarge != fps.discharge, fps.rackCase, fps.dry,
        fps.mag[WP_PISTOL] == 0, player.fireT > 0};
    const auto cycle = bloodCall<grid_weapon_cycle>(&timing);
    const bool fired = cycle.fired;
    const float sinceShot = cycle.age;
    seenDischarge=fps.discharge;
    float rollNoise = 0;
    if (fired) {
      static Rng q(77);
      rollNoise = q.r(-1,1);
      flashA = q.r(0, TAU);
    }
    rackSeen = fps.rackT;
    shotSeen = sinceShot;
    load = cycle.load;
    const float slide = cycle.slide, lever = cycle.lever, lift = cycle.lift, travel = cycle.travel;
    // Short translation into the shoulder, then slower rotation back to rest.
    const gridlock_ViewInput input{{lag.x,lag.y,lag.z},dt,ads,fps.impulseSide,rollNoise,
                                   presented,fired,resetSway,up <= 0 && away};
    bloodCall<grid_view_motion>(&motion, &input);
    const float rl = cycle.phase;
    const gridlock_PoseInput holding{presented, ads, bob, mcam.stride, fps.wall, rl, cycle.lower, cycle.seat, slide, lever, fps.reloadD,
                                     fps.reloadT > 0, fps.dry, bool(fps.bodycam), motion.sway.offset, motion.push.offset, motion.turn.offset};
    const auto pose = bloodCall<grid_weapon_pose>(&stance, &holding);

    static Mesh m;
    m.clear();
    MB b(&m);
    const float raise = pose.raise;
    const vec3 all = __builtin_bit_cast(vec3, pose.body);
    // The left hand lets go, comes up beside the head with the grenade, throws and goes back to where it was.
    auto toss = [&](const Grip &rest, int pose) {
      const float q = player.throwT, w = Player::windUp(q), z = Player::swingOut(q), k = std::min(1.f, w + z), f = z / std::max(.001f, w + z);
      const vec3 at = lerp(vec3{.34f, .020f, -.235f}, vec3{.55f, -.085f - .07f * smooth(.36f, .50f, q), -.05f}, f) + all * .5f;
      const vec3 x = norm(lerp(vec3{-.10f, .97f, .22f}, vec3{.92f, lerp(.42f, -.22f, smooth(.32f, .46f, q)), .14f}, f)), y = norm(lerp(vec3{-.97f, -.12f, -.15f}, vec3{-.30f, .93f, -.12f}, f));
      const Grip g = grip(at - x * .088f + y * .030f, x, y);
      hold(b, mix(rest, g, k), pose, -1, player.tossed ? P_SUPPORT : P_MAG, k);
      if (!player.tossed && k > .15f) Player::nadeMesh(b, mTrans(mix(rest, g, k).w + mix(rest, g, k).x * .088f - mix(rest, g, k).y * .034f) * mQuat(qaxis({0, 0, 1}, .35f - .9f * f)));
    };
    if (gun) {
      const mat4 G = mTrans(__builtin_bit_cast(vec3, pose.at)) * rot(pose.pitch, pose.yaw, pose.roll);
      vec3 pivot{0,.081f,-.001f};
      const mat4 action=mTrans(pivot-vec3{.081f*travel,0,0})*
                        mQuat(qaxis({1,0,0},-1.03f*lift))*mTrans(-pivot);
      // what moves on it
      const float back = cycle.back, cock = cycle.cock, pull = cycle.pull;
      const bool mag = cycle.magazine;
      const vec3 axis = pistol ? norm(vec3{-.247f, -.969f, 0}) : norm(vec3{.16f, -.98f, 0});
      const vec3 mo = axis * cycle.along + vec3{-.10f, -.26f, -.12f} * cycle.fetch;
      auto put_ = [&](int part, const mat4 &X) { WeaponDetail::place(m, part, X); };
      if (pistol) {
        put_(Bodies::GU_FRAME, G), put_(Bodies::GU_SLIDE, G * mTrans({-.034f * back, 0, 0}));
        if (mag) put_(Bodies::GU_MAG, G * mTrans(mo));
        const vec3 ax{-.029f, .0494f, 0}, tr{.0512f, .0400f, 0};
        put_(Bodies::GU_HAMMER, G * mTrans(ax) * mQuat(qaxis({0, 0, 1}, .9f * std::max(back, sinceShot < 9 ? 1.f : 0.f))) * mTrans(-ax));
        put_(Bodies::GU_TRIGGER, G * mTrans(tr) * mQuat(qaxis({0, 0, 1}, -.22f * pull)) * mTrans(-tr));
      } else if (rifle) {
        for (int k : {Bodies::GU_RIFLE, Bodies::GU_SCOPE, Bodies::GU_LENS, Bodies::GU_WRAP}) put_(k, G);
        put_(Bodies::GU_BOLT, G * action), put_(Bodies::GU_COCK, G * mTrans({-.081f * travel, 0, 0}));
        const vec3 tr{.050f, .036f, 0};
        put_(Bodies::GU_RTRIGGER, G * mTrans(tr) * mQuat(qaxis({0, 0, 1}, -.22f * pull)) * mTrans(-tr));
        if (fps.reloadT > 0 && rl > .22f && rl < .62f)
          for (int k = 0; k < 5; k++) put_(Bodies::GU_ROUND, G * mTrans(clip(rl) + vec3{-.135f, .0245f + .0125f * k, 0}));
      } else if (pump) {
        put_(Bodies::GU_PUMP, G), put_(Bodies::GU_FOREND, G * mTrans({-.082f * slide, 0, 0}));
      } else if (mg) {
        HeavyKit::emit(m, heavy().mg, G);
        if (mag) HeavyKit::emit(m, heavy().mgBox, G * mTrans(mo));
      } else if (rpg) {
        HeavyKit::emit(m, heavy().rpg, G);
        if (fps.mag[WP_RPG] > 0 || (fps.reloadT > 0 && rl > .48f)) HeavyKit::emit(m, heavy().rocket, G * mTrans({fps.reloadT > 0 ? (1.f - smooth(.48f, .82f, rl)) * .28f : 0.f, 0, 0}));
      } else {
        put_(Bodies::GU_SMG, G), put_(Bodies::GU_SBOLT, G * mTrans({-.075f * cock, 0, 0}));
        if (mag) put_(Bodies::GU_SMAG, G * mTrans(mo));
      }
      // hands, in the weapon's frame
      const bool supported = smg || pump || rifle;
      const Grip right =
        rifle ? grip({tune("wr.x", -.101f), tune("wr.y", .029f), tune("wr.z", .034f)},
                     {1.f, tune("wr.dy", -.366f), tune("wr.dz", -.043f)}, {tune("wr.yx", -.15f), tune("wr.yy", .043f), .93f}) :
        (smg || pump) ? grip({tune("r.x", -.054f), tune("r.y", -.002f), tune("r.z", .025f)},
                            {1.f, tune("r.dy", -.238f), tune("r.dz", -.042f)}, {tune("r.yx", -.19f), -.056f, .98f}) :
        grip({mg ? tune("mr.x", -.075f) : tune("r.x", pistol ? -.098f : -.056f),
              mg ? tune("mr.y", .000f) : tune("r.y", pistol ? -.007f : .006f), tune("r.z", pistol ? .010f : .025f)},
             {1.f, tune("r.dy", -.132f), tune("r.dz", pistol ? .49f : .084f)}, {tune("r.yx", pistol ? -.48f : -.19f), 0, pistol ? .88f : .98f});
      // The hands are fitted once, the first time the weapon is held still.
      const bool still = up > .5f && fps.reloadT <= 0 && !lever && !slide && !back && load <= 0 && !player.throwing() && hero.weapon == shown;
      Fit *const own = fit[shown];
      if (still && !own[1].done) {
        own[1] = fitHand(around(m, mInv(G), right.w + right.x * .08f), right, P_TRIGGER, 1, supported ? 0 : 1, false);
        if (supported) {
          // The stock occupies the space the pistol thumb would wrap through.
          // Rest it along the near side above the index finger.
          vec3 *t = own[1].f.thumb;
          t[2] = t[0] + vec3{.030f, rifle ? -.002f : pump ? .007f : .005f, .020f};
          t[1] = (t[0] + t[2]) * .5f;
          t[3] = t[2] + vec3{.030f, -.007f, .013f};
          t[4] = t[3] + vec3{.025f, rifle ? .002f : pump ? -.004f : -.005f, .003f};
        }
      }
      if (pistol && own[1].done && own[0].done == false)  // the hand comes round from behind, so the index finger bends inwards to reach the trigger
        own[1].f.bend[0][0] = tune("i.a", .55f), own[1].f.bend[0][1] = tune("i.b", .95f), own[1].f.bend[0][2] = tune("i.c", .45f);
      const int closed = own[1].done ? P_RIGHT : P_TRIGGER;
      const size_t firstFinger=m.v.size();
      const float hand = cycle.hand;
      Grip wrist=own[1].done ? own[1].g : right;
      if(hand>.001f){
        vec3 handle=xform(action,vec3{.1105f,.052f,.036f});
        const quat roll_=qaxis({1,0,0},.1f*lift);
        wrist=mix(wrist,pinch(handle,qrot(roll_,{.80f,.50f,-.35f}),qrot(roll_,{.30f,-.10f,.95f}),1),hand);
        wrist.w.z+=.030f*sinf(PI*hand);
      }
      hold(b, put(G * mTrans({-.0015f * pull, 0, 0}), wrist),closed,1,P_KNOB,smooth(.35f,1.f,hand));
      const size_t afterFinger=m.v.size();
      // the other hand: on the grip; through a reload it lets go, brings a magazine up from the belt, pushes it home and lets the bolt go
      // Keep the near thumb behind the side handle and roll the palm under the fore-end.
      const vec3 across{.578f, .314f, .81f}, under{-.083f, -.94f, .390f};
      Grip left = pistol ? grip({tune("l.x",-.053f), tune("l.y",-.005f), tune("l.z",-.052f)}, {1.f, tune("l.dy",-.20f), tune("l.dz",.11f)}, {.09f, 0, -1}) :
                   pump ? grip({tune("gl.x",.206f) - .082f * slide, tune("gl.y",-.020f), -.050f}, across, under) :
                   rpg ? grip({tune("ql.x", .154f), tune("ql.y", .016f), tune("ql.z", -.025f)}, {1.f, -.132f, -.084f}, {-.19f, 0, -.98f}) :
                   mg ? grip({tune("ml.x", .300f), tune("ml.y", .011f), tune("ml.z", -.046f)}, {.50f, .32f, .81f}, {0, -.94f, .35f}) :
                   grip({smg ? .152f : .188f, rifle ? -.010f : .000f, -.050f}, across, under);
      if (still && own[1].done && !own[0].done) {
        own[0] = fitHand(around(m, mInv(G), left.w + left.x * .08f), left, pistol ? P_SUPPORT : rpg ? P_CLUB : P_UNDER, -1, 0, !pistol, supported);
        if (supported) {
          // Roll the supporting thumb around the fore-end once, in the new hand's local frame.
          vec3 *t = own[0].f.thumb;
          const quat roll = qaxis({1, 0, 0}, pump ? .39f : rifle ? .33f : .24f);
          for (int i = 1; i < 5; ++i) t[i] = t[0] + qrot(roll, t[i] - t[0]);
        }
      }
      if (own[0].done) left = own[0].g, left.w.x -= pump ? .082f * slide : 0;
      const int rest = own[0].done ? P_LEFT : pistol ? P_SUPPORT : rpg ? P_CLUB : P_UNDER;
      if (player.throwing())
        toss(put(G, left), rest);
      else if (pump && load > 0) {
        // Shell by shell: down to the belt, up under the receiver, and pushed forward into the tube with the thumb.
        const float u = fps.reloadT > 0 ? rl : 1, fetch = smooth(0, .24f, u) * (1 - smooth(.24f, .56f, u)), pushed = smooth(.58f, .74f, u);
        const vec3 at = vec3{.040f + .046f * pushed, .012f + .016f * pushed, -.004f} + vec3{-.13f, -.25f, -.09f} * fetch;
        const Grip feed = pinch(at, {.78f, .52f, .34f}, {-.36f, -.05f, -.93f}, -1);
        if (u > .22f && u < .74f) slug(b, xform(G, at), xdir(G, norm(vec3{1, .16f, 0})));
        const float k = smooth(0, 1, load);
        hold(b, put(G, mix(left, feed, k)), rest, -1, P_KNOB, k);
      } else if (rifle && fps.reloadT > 0) {  // to the belt, up over the receiver, the rounds pushed down into it with the thumb, and back
        const float k = smooth(0, .16f, rl) * (1 - smooth(.62f, .82f, rl));
        const Grip feed = pinch(clip(rl) + vec3{0, .045f, 0}, {.62f, -.30f, .72f}, {.25f, .92f, .15f}, -1);
        hold(b, put(G, mix(left, feed, k)), rest, -1, P_KNOB, k);
      } else if (fps.reloadT > 0) {
        const vec3 up_ = -axis, x = norm(projPlane(vec3{.86f, .1f, .50f}, up_)), y = cross(up_, x);
        const vec3 at = magEnd(pistol ? 0 : rifle ? 2 : 1) + mo + up_ * (.022f - .058f * smooth(.47f, .555f, rl));  // the palm ends up under it
        const Grip mags = {at - x * .088f + y * .030f, x, y};
        // He takes the magazine by its lower end: fitted once, to the magazine alone, where it sits in the weapon.
        Fit &clip_ = own[2];
        if (!clip_.done && (pistol || shown == WP_SMG)) {
          Mesh alone;
          Bodies::place(alone, gBodies.gun[pistol ? Bodies::GU_MAG : Bodies::GU_SMAG], mTrans({0, 0, 0}));
          Grip g = mags;
          g.w += up_ * tune(pistol ? "clip.pu" : "clip.su", pistol ? .020f : .045f) - mo - up_ * (.022f - .058f * smooth(.47f, .555f, rl)) + x * tune("clip.x", .018f) + y * tune("clip.y", 0);
          clip_ = fitHand(around(alone, mTrans({0, 0, 0}), g.w + g.x * .08f), g, tune("clip.pose", 0) > .5f ? P_UNDER : P_CLUB, -1, 0, true);
        }
        Grip taken = clip_.done ? clip_.g : mags;
        const int clasp = clip_.done ? P_CLIP : P_MAG;
        if (clip_.done) taken.w += mo;
        const Grip
                   work = pistol ? pinch(vec3{tune("w.x", .004f) - .034f * back, tune("w.y", .066f), 0}, {tune("w.xx",.20f), tune("w.xy",.72f), tune("w.xz",.62f)}, {tune("w.yx",-.10f), tune("w.yy",.62f), tune("w.yz",-.76f)}, -1) :
                                   pinch(vec3{.235f - .075f * cock, .090f, -.043f}, {.80f, .50f, .35f}, {.30f, -.10f, -.95f}, -1);
        const bool rack = fps.dry && !rifle;
        const struct { float t; const Grip &g; int pose; } key[] = {{0, left, rest}, {.03f, left, rest}, {.25f, taken, clasp}, {.47f, taken, clasp}, {.56f, mags, P_MAG}, {.62f, mags, P_MAG}, {rack ? .74f : .68f, rack ? work : mags, rack ? P_KNOB : P_MAG},
                                                                   {rack ? pistol ? .80f : .875f : .70f, rack ? work : mags, rack ? P_KNOB : P_MAG}, {.98f, left, rest}, {1.01f, left, rest}};
        int n = 0;
        while (n < 8 && rl >= key[n + 1].t) n++;
        const float k = smooth(key[n].t, key[n + 1].t, rl);
        Grip l = mix(key[n].g, key[n + 1].g, k);
        if (n == 7) l.w += vec3{-.02f, .02f, -.05f} * sinf(PI * k);  // clear of the slide on the way back
        hold(b, put(G, l), key[n].pose, -1, key[n + 1].pose, k);
      } else
        hold(b, put(G, left), rest, -1);
      // Keep the gripping fingers outside the angled grip while the trigger and magazine move.
      // Work only on hand vertices. The support hand is free throughout the reload.
      const mat4 invGun=mInv(G);
      for(size_t i=firstFinger;i<(rifle || own[1].done ? firstFinger : pistol && !fps.reloadT ? m.v.size() : afterFinger);++i){
        Vtx &q=m.v[i];
        if(q.m[0]!=M_PERSON || q.m[2]!=BS_SKIN) continue;
        vec3 a=xform(invGun,q.p);
        if(a.y<-.062f || a.y>.026f || fabsf(a.z)>.021f) continue;
        float x=a.x-(pistol ? -.006f : -.004f)-a.y*.21f;
        // Rounded cross-section. Ease the final millimetres out along its normal,
        // never across the centre plane, preserving the curve of the fingertips.
        vec2 radial{x-clampf(x,-.009f,.009f),a.z};
        float r=len(radial);
        if(r>.0005f && r<.018f){
          float blend=smooth(-.062f,-.049f,a.y)*smooth(.026f,.014f,a.y);
          float raise=std::min(.004f,(.018f-r)*.79f)*blend/r;
          a.x+=radial.x*raise;
          a.z+=radial.y*raise;
          q.p=xform(G,a);
        }
      }
      // where the barrel ends, moved to where the picture of the town shows that spot
      const vec3 mz = xform(G, rpg ? vec3{.74f, .082f, 0} : mg ? vec3{.65f, .082f, 0} : pump ? vec3{.625f,.079f,0} : rifle ? vec3{.931f, .084f, 0} : pistol ? vec3{.178f, .064f, 0} : vec3{.390f, .074f, 0});
      const float vf = lens(ads), k = tanf(v.fov * .5f) / tanf(vf * .5f);
      const vec3 F = norm(v.at - v.eye), Rt = norm(cross(F, {0, 1, 0})), Up = cross(Rt, F);
      fps.muzzle = v.eye + F * mz.x + Up * (mz.y * k) + Rt * (mz.z * k);
      if (sinceShot < .034f) {
        // burning gas: a white core at the muzzle, orange lobes that thin out ahead of it, never twice the same
        const float z = (rpg ? 2.2f : mg ? 1.35f : pistol ? 1.f : pump ? 1.5f : rifle ? 1.25f : .85f) * lerp(1.f, .55f, ads);
        static Rng q(91);
        auto glow = [&](float x, float side, float r, vec3 c, float a) {
          const vec3 d = Up * (side * sinf(flashA)) + Rt * (side * cosf(flashA));
          fx.add(fps.muzzle + F * (x * z) + d * z, {}, .012f, r * z, r * z, c, a, Fx::FLAME, 0), fx.later(-.003f);  // it lives for one picture: skip the part in which particles fade in
        };
        glow(.015f, 0, .020f, {15, 12.5f, 8.8f}, .95f);
        const float reach = q.r(.75f, 1.35f);
        for (int i = 0; i < 9; i++) {  // the jet out of the bore: narrow, white first, orange where it tears off
          const float u = i / 8.f;
          glow(.02f + .20f * u * reach, q.r(-.011f, .011f) * u, .013f + .017f * sinf(PI * std::min(1.f, u + .2f)), lerp(vec3{12, 8.6f, 4.8f}, vec3{4.2f, 1.35f, .28f}, sqrtf(u)), .80f - .42f * u);
        }
        const float turn = flashA;
        for (int s = 0; s < 5; s++) {  // tongues to the sides, each of another length: a ragged star, not a ball
          flashA = turn + s * TAU / 5 + q.r(-.35f, .35f);
          const float l = q.r(.025f, .095f);
          for (int i = 1; i < 12; i++) glow(.012f + l * .45f * i / 11, l * i / 11, .0135f - .0008f * i, vec3{6.5f, 3.4f, 1.1f} * (1 - .06f * i), .46f - .032f * i);
        }
        flashA = turn;
      }
      if (sinceShot < .06f)  // it lights the whole street corner for a moment and is gone
        R.light(fps.muzzle, vec3{1, .66f, .30f} * (tune("flash.light", rpg ? 34.f : pump || rifle ? 28.f : pistol ? 22.f : mg ? 18.f : 13.f) * (1 - sinceShot / .06f)), rpg ? 20 : 15);
      if (fired) {
        fx.burst(fps.muzzle + F*.06f, F*1.6f, rpg ? 7 : mg ? 3 : 2, rpg ? .65f : .28f, {.72f,.71f,.69f}, rpg ? .28f : .10f, rpg ? .09f : .033f, Fx::VAPOUR, -.3f, .7f);
        fx.add(fps.muzzle+F*.037f,F*.55f+Up*.30f+Rt*.08f,.42f+.18f*fps.hot,.018f,.13f,
               {.79f,.79f,.78f},.11f+.09f*fps.hot,Fx::VAPOUR,-.38f,1.75f);
      }
      if (mg && fps.hot > .45f && fmodf(t * 9.f, 1.f) < dt * 9.f) {  // hot barrel smoke after sustained MG burst
        fx.add(fps.muzzle + F * .02f, Up * .45f + F * .12f, .65f, .022f, .16f, {.74f, .74f, .76f}, .09f * fps.hot, Fx::VAPOUR, -.25f, 1.4f);
      }
      if (cycle.eject) shell(G, F, Up, Rt, v.eye, k, pistol, s.vel);
    } else {  // bare fists, or the bat
      const bool bat = shown == WP_BAT, hitting = player.act == Player::A_HIT;
      const float u = hitting ? sat(player.actT / std::max(.05f, player.actD)) : 0, w = bat ? 1.f : smooth(0, .25f, guard), dn = (1 - w) + raise;
      const vec3 drop = vec3{-.10f, -.24f, 0} * std::min(1.f, dn) + vec3{-.04f, -.05f, 0} * sprint;
      auto jab = [&](float a, float z) { return smooth(0, a, u) * (1 - smooth(a + .04f, z, u)); };
      if (bat) {
        const float wind = smooth(0, .22f, u) * (1 - smooth(.22f, .34f, u)), hit = smooth(.24f, .48f, u) * (1 - smooth(.70f, 1.f, u));
        const vec3 p = vec3{.44f, -.165f, .13f} + all + drop + vec3{-.10f, .10f, .08f} * wind + vec3{.08f, .06f, -.16f} * hit;
        const mat4 B = mTrans(p) * rot(1.02f + .35f * wind - 1.05f * hit - .3f * sprint, -.42f + .75f * wind - 1.15f * hit, .1f);
        Bodies::place(m, gBodies.gun[Bodies::GU_BAT], B);
        Fit &own = fit[WP_BAT][1];
        const Grip club = grip({-.012f, -.078f, .034f}, {.10f, 1, -.12f}, {-.25f, .1f, 1});
        if (!own.done) own = fitHand(around(m, mInv(B), club.w + club.x * .08f), club, P_CLUB, 1, 0, true);
        hold(b, put(B, own.g), P_RIGHT, 1);
        const vec3 lw = vec3{.33f, -.23f, -.15f} + all + drop - vec3{.03f, .02f, 0} * hit;
        const Grip lg = grip(lw, {.80f, .42f, .30f}, {-.35f, .55f, -.75f});
        if (player.throwing()) toss(lg, P_FIST);
        else hold(b, lg, P_FIST, -1);
      } else {
        const bool leg = hitting && player.clip == &CL_KICK;
        const float l_ = hitting && player.clip == &CL_JAB ? jab(.30f, .85f) : 0, r_ = hitting && !leg && player.clip != &CL_JAB ? jab(.36f, .9f) : 0,
                    hook = player.clip == &CL_HOOK ? 1.f : 0.f;
        const vec3 R0 = vec3{.27f, -.135f, .125f} + all + drop, L0 = vec3{.33f, -.120f, -.115f} + all * .9f + drop;
        const vec3 R1{.50f, -.045f, .035f - .05f * hook}, L1{.54f, -.040f, -.030f};
        vec3 pr = lerp(R0, R1, r_), pl = lerp(L0, L1, l_);
        pr.z += .10f * hook * sinf(PI * sat(r_)) * .8f;
        hold(b, grip(pr, lerp(vec3{.80f, .52f, -.22f}, vec3{1, .04f, -.10f - .75f * hook}, r_), lerp(vec3{-.42f, .86f, .36f}, vec3{0, 1, .15f}, r_)), P_FIST, 1);
        const Grip lg = grip(pl, lerp(vec3{.82f, .50f, .20f}, vec3{1, .04f, .08f}, l_), lerp(vec3{-.40f, .86f, -.36f}, vec3{0, 1, -.15f}, l_));
        if (player.throwing()) toss(lg, P_FIST);
        else hold(b, lg, P_FIST, -1);
        if ((w <= .01f && !player.throwing()) || up <= .01f) return;
      }
      fps.muzzle = v.eye;
    }
    if (up <= .01f || ((rifle || rpg) && hero.weapon==shown && player.aimW>.72f)) return;
    if (orbit.x || orbit.y) {
      const mat4 X = mTrans({.36f, 0, 0}) * mQuat(qaxis({0, 0, 1}, orbit.y)) * mQuat(qaxis({0, 1, 0}, orbit.x)) * mTrans(-orbitAt);
      for (Vtx &q : m.v) q.p = xform(X, q.p), q.n = xdir(X, q.n);
    }
    // out into the world: the frame of the camera with its real roll
    const vec3 F = norm(v.at - v.eye);
    vec3 U = v.up;
    if (v.roll != 0) U = qrot(qaxis(F, v.roll), U);
    const vec3 Rt = norm(cross(F, U));
    const mat4 C = frame(F, cross(Rt, F), Rt, {});
    for (Vtx &q : m.v) q.p = xform(C, q.p), q.n = xdir(C, q.n);
    R.held.upload(m, true);
    mat4 P = mPersp(lens(ads) / orbitZoom, (float)R.W / R.H, .02f, 4);
    for (int c = 0; c < 4; c++) P.m[c * 4 + 2] = P.m[c * 4 + 2] * .04f - .955f * P.m[c * 4 + 3];  // all of it lies in the first few hundredths of the depth: in front of the town
    R.heldP = P;
    R.heldOn = true;
  }
  static float lens(float ads) { return lerp(tune("lens", .92f), tune("lens.ads", .74f), ads); }  // the weapon has a view angle of its own, whatever the player chose
  // An empty case, thrown to the right.
  void shell(const mat4 &G, vec3 F, vec3 U, vec3 Rt, vec3 eye, float k, bool pistol, vec3 vel) {
    const vec3 q = xform(G, hero.weapon==WP_SHOTGUN?vec3{.075f,.074f,.030f}:hero.weapon==WP_MG?vec3{.085f,.078f,.036f}:hero.weapon==WP_RIFLE?vec3{0,.088f,.032f}:pistol ? vec3{.030f, .068f, .012f} : vec3{.075f, .074f, .020f}), p = eye + F * q.x + U * (q.y * k) + Rt * (q.z * k);
    static Rng r(5);
    // Extractor on one side, ejector on the other: it leaves lying along the bore and whirls flat.
    const vec3 v=vel+Rt*r.r(1.45f,2.1f)+U*r.r(1.25f,1.85f)-F*r.r(.16f,.48f);
    const float length=hero.weapon==WP_SHOTGUN?.058f:hero.weapon==WP_MG?.046f:hero.weapon==WP_RIFLE?.049f:.019f;
    const float whirl=r.r(26,48)*(length>.03f?.55f:1.f);
    brass[nextBrass++%28]=spent(p,v,length,qbasis(F,U),U*-whirl+Rt*r.r(-11,11)+F*r.r(-6,6));
  }

  // ---- the cross hairs, drawn over the finished picture ----
  void hairs(const View &v) const {
    const float X = ui.W * .5f, Y = ui.H * .5f, k = ui.H * .5f / tanf(v.fov * .5f), ads = player.aimW;
    const bool gun = hero.weapon >= WP_PISTOL;
    const bool car = hero.mode == PM_CAR;
    const float hidden = car ? (fps.reloadT > 0 ? .7f : 0.f) : std::max({smooth(.25f, .7f, ads), fps.reloadT > 0 ? .75f : 0.f, sat(fps.wall * 1.4f), sprint * .85f, 1 - sat(up * 2)}) * (gun ? 1 : 0), a = 1 - hidden;
    auto bar = [&](float x, float y, float w, float h, float al) {
      ui.rect(x - 1, y - 1, w + 2, h + 2, {0, 0, 0, .38f * al});
      ui.rect(x, y, w, h, {1, 1, 1, .88f * al});
    };
    if (!car && fps.optic(hero.weapon) && ads>.72f) {
      const bool rocket = hero.weapon==WP_RPG;
      // Mask the existing zoomed view. No second camera or render target.
      // A moving shadow inside the ocular lens. Keep the centre on the camera ray.
      const float r=Y*lerp(.83f,.91f,smooth(.72f,.99f,ads));
      const auto &sway = motion.sway.offset;
      const vec2 eyeBox{r*clampf(sway.z*3.2f+.018f*side_,-.13f,.13f),
                        r*clampf(sway.y*3.f+.018f*air,-.13f,.13f)};
      const vec4 black{.006f,.009f,.012f,1}, clear{0,0,0,0}, solid{-1,-1,-1,-1};
      const vec2 ctr{X,Y};
      for(int i=0;i<112;i++) {
        const float u=i*TAU/112, v=(i+1)*TAU/112;
        vec2 l{cosf(u),sinf(u)}, h{cosf(v),sinf(v)};
        ui.quad(ctr+l*r,ctr+h*r,ctr+h*(X+Y),ctr+l*(X+Y),solid,black,black);
        ui.quad(ctr+l*r,ctr+h*r,ctr+eyeBox+h*(r*.76f),ctr+eyeBox+l*(r*.76f),solid,black,clear);
        float glint=.09f+.29f*std::max(0.f,-l.y*.78f-l.x*.51f);
        vec4 glass{.36f,.56f,.57f,glint};
        ui.quad(ctr+l*r,ctr+h*r,ctr+h*(r*.991f),ctr+l*(r*.991f),solid,glass,glass);
        ui.quad(ctr+l*(r*.98f),ctr+h*(r*.98f),ctr+h*(r*.9f),ctr+l*(r*.9f),solid,glass,clear);
      }
      if(rocket) {  // the ladder of a launcher: one rung for each hundred metres, marks to lead by on both sides
        for(int i=0;i<5;i++) {
          const float y=Y+i*r*.105f, w=r*(.34f-.05f*i);
          ui.line({X-w,y},{X+w,y},i?1.6f:2.4f,black);
          for(int j=1;j<=3;j++) for(float s:{-1.f,1.f}) ui.line({X+s*w*j/3,y-(i?4:8)},{X+s*w*j/3,y+(i?4:8)},1.6f,black);
        }
        ui.line({X,Y-r*.10f},{X,Y+r*.52f},1.6f,black);
        for(int i=0;i<18;i++) { const float u=i/18.f, v=(i+1)/18.f; ui.line({X-r*lerp(.72f,.36f,u),Y+r*(.60f-.26f*u*u)},{X-r*lerp(.72f,.36f,v),Y+r*(.60f-.26f*v*v)},1.8f,black); }  // a tank between curve and line gives its distance
        ui.line({X-r*.72f,Y+r*.62f},{X-r*.36f,Y+r*.62f},1.8f,black);
      } else for(float s:{-1.f,1.f}) {
        ui.line({X+s*4,Y},{X+s*r,Y},1.6f,black);
        ui.line({X,Y+s*4},{X,Y+s*r},1.6f,black);
        for(int i=1;i<=5;i++) {
          float d=i*r*.092f*s, l=i%2 ? 4 : 7;
          ui.line({X+d,Y-l},{X+d,Y+l},1.5f,black);
          ui.line({X-l,Y+d},{X+l,Y+d},1.5f,black);
        }
        ui.line({X+s*r*.53f,Y},{X+s*r,Y},6,black);
      }
      ui.rect(X-1.6f,Y-1.6f,3.2f,3.2f,{1,.14f,.06f,1});
      for(int i=0;i<3 && !rocket;i++) ui.rect(X+r*.40f+i*15,Y+r*.62f,11,i<=fps.glass?11.f:3.f,black);  // one bar for each step of the glass
    } else if (a > .02f) {
      if (gun) {
        const float g = car ? 7 + player.kick*8 : 3 + k * fps.spread(hero.weapon == WP_SMG, len(flat(hero.v)), player.ground, player.sneaking, ads), L = 8;
        bar(X - g - L, Y - 1, L, 2, a);
        bar(X + g, Y - 1, L, 2, a);
        bar(X - 1, Y - g - L, 2, L, a);
        bar(X - 1, Y + g, 2, L, a);
      }
      bar(X - 1, Y - 1, 2, 2, a * (gun ? .8f : .6f));
    }
    if (fps.hitT < .20f || fps.killT < .38f) {
      const auto cue = bloodCall<grid_impact_cue>(fps.hitT, fps.killT, fps.head);
      const float h = cue.alpha;
      if (h <= 0) return;
      const bool kill = cue.kill;
      const vec4 c = kill ? vec4{1, .22f, .14f, h} : cue.head ? vec4{1, .78f, .25f, h} : vec4{1, 1, 1, h};
      const float r0 = 6 + 4 * (1 - h), r1 = r0 + (kill ? 10.f : 7.f);
      for (float sx : {-1.f, 1.f})
        for (float sy : {-1.f, 1.f}) {
          const vec2 p{X + sx * r0, Y + sy * r0}, q{X + sx * r1, Y + sy * r1};
          ui.line(p, q, 3.6f, {0, 0, 0, .4f * h});
          ui.line(p, q, 2, c);
        }
    }
  }
};
static Viewmodel viewmodel;

// Rim and bar share the hand fitter and cache their local joint pose.
// The rim radius is keyed in millimetres, the bar radius in tenths of one.
static void holdControl(bool bar, int side, vec3 p, vec3 out, vec3 along, vec3 back, float R,
                        vec3 &wrist, Bodies::Rot &r, float bend[4][3], vec3 thumb[5]) {
  auto vec = [](gridlock_DynamicsVec v) -> vec3 { return {v.x, v.y, v.z}; };
  auto point = [](vec3 v) -> gridlock_DynamicsVec { return {v.x, v.y, v.z}; };
  static std::map<int, Viewmodel::Fit> known[2];
  const int key = (int)lroundf(R * (bar ? 10000 : 1000)) * 2 + side;
  Viewmodel::Fit &f = known[bar][key];
  if (!f.done) {
    gridlock_DynamicsVec samples[33 * 13];
    const auto guide = bloodCall<grid_hand_grip_guide>(R, bar, side != 0,
        bar ? 1.f : tune("rim.out", .70f), bar ? tune("bar.tip", -.35f) : tune("rim.back", .70f),
        bar ? tune("bar.in", .066f) : tune("rim.in", .062f), samples, 33 * 13);
    Surface surface;
    const unsigned stride = guide.columns + 1;
    for (unsigned i = 0; i < guide.rows; ++i)
      for (unsigned j = 0; j < guide.columns; ++j) {
        const auto *v = samples + i * stride + j;
        surface.add(vec(v[0]), vec(v[stride]), vec(v[stride + 1]), {}, .16f);
        surface.add(vec(v[0]), vec(v[stride + 1]), vec(v[1]), {}, .16f);
      }
    const auto &g = guide.start;
    f = Viewmodel::fitHand(surface, {vec(g.crease), vec(g.fingers), vec(g.palm)}, Viewmodel::P_CLUB, guide.fit_side, 0, true);
  }
  const gridlock_GripFrame frame{point(p), point(out), point(along), point(back)};
  const gridlock_GripLocal local{point(f.g.w), point(f.g.x), point(f.g.y)};
  const auto pose = bloodCall<grid_hand_grip_pose>(&frame, &local, side != 0, Viewmodel::CREASE);
  wrist = vec(pose.wrist);
  r = {vec(pose.fingers), vec(pose.palm), vec(pose.thumb)};
  memcpy(bend, f.f.bend, sizeof f.f.bend);
  for (int i = 0; i < 5; i++) thumb[i] = f.f.thumb[i];
}
static void holdRim(int side, vec3 p, vec3 out, vec3 up, vec3 back, float R, vec3 &wrist, Bodies::Rot &r, float bend[4][3], vec3 thumb[5]) {
  holdControl(false, side, p, out, up, back, R, wrist, r, bend, thumb);
}
static void holdBar(int side, vec3 p, vec3 out, vec3 left, vec3 back, vec3 &wrist, Bodies::Rot &r, float bend[4][3], vec3 thumb[5], float R) {
  holdControl(true, side, p, out, left, back, R, wrist, r, bend, thumb);
}
