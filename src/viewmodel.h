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
  // The fit cache survives entry to and exit from War Zone. Keep both
  // thumb paths so the first mode to hold the SMG cannot affect the other.
  Fingers fieldSupport{};
  Fingers posed(int p) const {
    if (p == P_LEFT && shown == WP_SMG && gloved()) return fieldSupport;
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
  static void pistolFit(Fit &fit, bool right) {
    const auto start = __builtin_bit_cast(gridlock_HandGrip,fit.g);
    const auto adjusted = bloodCall<grid_pistol_pose>(&start,reinterpret_cast<gridlock_HandShape *>(&fit.f),right);
    fit.g = __builtin_bit_cast(Grip,adjusted);
  }
  static Grip rifleHold(const Grip &g, const gridlock_ContactPlan &p, bool right, vec3 handle={}, float lift=0) {
    const auto rest = __builtin_bit_cast(gridlock_HandGrip,g);
    const auto pinchAt = __builtin_bit_cast(gridlock_DynamicsVec,knob(right));
    const auto at = __builtin_bit_cast(gridlock_DynamicsVec,handle);
    const auto pose = bloodCall<grid_rifle_hold>(&rest,&pinchAt,&p,right,&at,lift);
    return __builtin_bit_cast(Grip,pose);
  }
  static void slug(MB &b, vec3 p, vec3 x) {
    b.st = S(0x9c1f1a, M_PLAIN, .45f);
    b.cyl(p - x * .018f, p + x * .032f, .0092f, .0092f, 14);
    b.st = S(0xc29a51, M_METAL, .24f);
    b.cyl(p - x * .031f, p - x * .018f, .0095f, .0095f, 14);
  }
#ifdef GAME_TEST
  // Probe the same fitted grips and attachment transforms as the mesh.
  struct Presentation {
    mat4 gun{};
    vec3 hand[2]{},mag{};
    bool magazine=false,incoming=false,fired=false;
    const Mesh *mesh=nullptr;
    size_t weaponIndices=0;
  } picture;
#endif
  void hold(MB &b, const Grip &g, int pose, float side, int next = -1, float k = 0, float press = 0) {
#ifdef GAME_TEST
    if(!fitting) picture.hand[side>0]=g.w+g.x*.070f-g.y*.030f;
#endif
    const vec3 w = g.w - g.x * CREASE;
    Fingers f = fingers(pose, next < 0 ? pose : next, k);
    if (press > 0) {
      f.bend[0][0] += .035f*press;
      f.bend[0][1] += .047f*press;
    }
    const gridlock_DynamicsVec at = __builtin_bit_cast(gridlock_DynamicsVec, w);
    const auto bent = bloodCall<grid_grip_elbow>(&at, side, shown == WP_PISTOL);
    const Bodies::Body &body = gBodies.body[gBodies.pick(player.look, Bodies::hash(player.look))];
    Mesh &m = *b.out;
    if (gloved() && !fitting && !body.arm.i.empty()) {
      const Glove &made = glove(body, side > 0);
      const gridlock_HandGrip wrist{at, *Bodies::vec(g.x), *Bodies::vec(g.y)};
      if(!made.point.empty()) return append(m, made.point.size() + 6144, made.order.size() + 32768, [&](gridlock_SkinOut *v, size_t nv, uint32_t *i, size_t ni, uint32_t base) {
        return bloodCall<grid_glove_arm>(made.skin.data(), made.skin.size(), made.point.data(), made.point.size(), made.order.data(), made.order.size(),
                                         Bodies::bones(body), B_N, int(side > 0), &bent, &wrist, shape(f), base, v, nv, i, ni);
      });
    }
    const vec3 sh = __builtin_bit_cast(vec3, bent.shoulder), el = __builtin_bit_cast(vec3, bent.elbow);
    const size_t v0 = m.v.size(), i0 = m.i.size();
    gBodies.arm(m, player.look, player.look.top, side > 0, sh, el, w, {g.x, g.y, cross(g.x, g.y) * (side > 0 ? -1.f : 1.f)}, f.bend, f.thumb);
    const size_t v1 = m.v.size(), i1 = m.i.size();
    if (i1 == i0 || !gloved() || fitting) return;  // the closed end belongs to the infantry only
    append(m, 2048, 6144, [&](gridlock_SkinOut *v, size_t nv, uint32_t *i, size_t ni, uint32_t base) {
      return bloodCall<grid_arm_end>(reinterpret_cast<const gridlock_SkinOut *>(m.v.data() + v0), v1 - v0, m.i.data() + i0, i1 - i0, uint32_t(v0), &bent, &at, base, v, nv, i, ni);
    });
  }
  // ---- gloves and sleeves of the infantry ----
  static bool gloved() { return pitInfantry(); }
  bool fitting = false;  // the left hand is fitted round the bare right one: the fit is kept for every mode
  struct Glove {
    std::vector<gridlock_SkinVertex> skin;
    std::vector<gridlock_GlovePoint> point;
    std::vector<uint32_t> order;
  };
  static const Glove &glove(const Bodies::Body &b, int side) {  // cut once out of the hand's skin
    static Glove made[2];
    static const Bodies::Body *of[2]{};
    Glove &g = made[side];
    if (of[side] == &b) return g;
    of[side] = &b;
    const vec3 back = Bodies::handRest(b, side).y;
    std::vector<uint16_t> tri(b.arm.i.size());
    g.skin.resize(b.arm.v.size());
    const auto cut = bloodCall<grid_sleeve_cut>(Bodies::raw(b.arm.v), b.arm.v.size(), b.arm.i.data(), b.arm.i.size(), Bodies::bones(b) + B_ARM + side * B_SIDE + BO_FARM, Bodies::vec(back), side, false, bloodCall<grid_quarry_glove_hem>(),
                                                g.skin.data(), g.skin.size(), tri.data(), tri.size());
    g.skin.resize(cut.v), tri.resize(cut.i);
    if (tri.empty()) { g.point.clear(); g.order.clear(); return g; }
    for (size_t nv = 65536, ni = 262144;;) {
      g.point.resize(nv), g.order.resize(ni);
      const auto n = bloodCall<grid_glove_cut>(g.skin.data(), g.skin.size(), tri.data(), tri.size(), Bodies::bones(b), B_N, side, g.point.data(), g.point.size(), g.order.data(), g.order.size());
      const bool fits = n.v <= nv && n.i <= ni;
      nv = n.v, ni = n.i;
      if (fits) {
        g.point.resize(nv), g.order.resize(ni);
        return g;
      }
    }
  }
  // Room for what Blood writes behind the mesh, and once more if it says that it needs more.
  template <class F> static void append(Mesh &m, size_t nv, size_t ni, F &&make) {
    const size_t v0 = m.v.size(), i0 = m.i.size();
    for (bool fits = false; !fits;) {
      m.v.resize(v0 + nv), m.i.resize(i0 + ni);
      const gridlock_SkinSize n = make(reinterpret_cast<gridlock_SkinOut *>(m.v.data() + v0), nv, m.i.data() + i0, ni, uint32_t(v0));
      fits = n.v <= nv && n.i <= ni;
      nv = n.v, ni = n.i;
    }
    m.v.resize(v0 + nv), m.i.resize(i0 + ni);
  }

  // ---- movement ----
  int shown = WP_FISTS;
  float load = 0, rackSeen = 9;  // shotgun: the left hand is off the pump; where the pump was in the last picture
  float batReady = 0;
  gridlock_ViewStance stance{};
  float &up = stance.up, &sprint = stance.sprint, &guard = stance.guard, &air = stance.air, &t = stance.clock, &side_ = stance.side;
  gridlock_ViewMotion motion{};
  float stroke=1;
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
  void drawCases(MB &b,const View &view) {
    const vec3 eye=view.eye, forward=norm(view.at-eye);
    const float halfTan=tanf(view.fov*.5f);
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
      if (e.length==.019f && dot(c.p-eye,c.p-eye)<1.f) {
        const mat4 save=b.X;
        const float scale=bloodCall<grid_case_scale>(dot(c.p-eye,forward),halfTan);
        b.X=save*mTrans(c.p)*mScale(scale);
        const vec3 foot=-h, mouth=h;
        const int sides=R.lite?8:14;
        if(!R.lite) {
          b.st=S(0x58320e,M_METAL,.31f,0,.68f);
          b.cyl(foot,mouth,.0042f,.0043f,12);
        }
        b.st=S(0xa56516,M_METAL,.22f,0,.76f);
        b.cyl(foot,foot+axis*.0012f,.00495f,.00495f,sides);
        const vec3 start=foot+axis*(R.lite?.0012f:.0021f);
        b.st=S(0x955410,M_METAL,.19f,0,.72f);
        b.cyl(start,mouth,.0049f,.00476f,sides);
        if(!R.lite) {
          // A narrow burnished facet, lit by the scene like the case wall.
          const vec3 n=norm(projPlane(eye-c.p,axis)), t=cross(n,axis);
          const vec3 edge=norm(n+t*.48f), width=cross(edge,axis)*.00048f;
          const vec3 a=start+edge*.00496f, z=mouth+edge*.00482f;
          b.st=S(0xd99a32,M_METAL,.13f,0,.83f);
          b.quad(a-width,z-width,z+width,a+width);
          b.st=S(0x3c2a15,M_METAL,.36f);
          b.cyl(foot-axis*.0001f,foot,.0022f,.0022f,10);
        }
        b.st=S(0x211405,M_PLAIN,.82f);
        b.cyl(mouth,mouth+axis*.0001f,.00432f,.00432f,sides);
        b.X=save;
        continue;
      }
      b.st=S(0xc29a51,M_METAL,.24f);
      b.cyl(c.p-h,c.p+h,.0049f,.0047f,8);
      b.st=S(0xd0a557,M_METAL,.19f);
      b.cyl(c.p-h,c.p-h+axis*.002f,.00495f,.00495f,8);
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
  void draw(const Snap &s, const View &v, bool play, float dt, bool braceBat = false) {
    R.heldOn = false;
#ifdef GAME_TEST
    picture={};
#endif
    const bool switching=s.mode==PM_FOOT && hero.weapon==WP_SMG && play && shown==hero.weapon &&
                         (mcam.blend<1 || (fps.active() && stroke<1));
    stroke=switching ? bloodCall<grid_cam_hand>(fps.active(),mcam.leavingEye,mcam.blend,stroke,dt) : 1.f;
    const bool transfer=switching && stroke>0;
    if ((!fps.active() && !transfer) || s.mode != PM_FOOT || (switching && !transfer)) {
      up = batReady = 0;
      motion = {};
      shown = hero.weapon;
      return;
    }
    if (gBodies.gun.size() < Bodies::GU_N) return;  // no pictures, no weapons
    const int presented = shown;
    const bool reloading = presented == hero.weapon && fps.reloadT > 0;
    const bool pistol = shown == WP_PISTOL, smg = shown == WP_SMG, rifle = shown == WP_RIFLE, pump = shown == WP_SHOTGUN, mg = shown == WP_MG, rpg = shown == WP_RPG,
               gun = pistol || smg || rifle || pump || mg || rpg;
    // the weapon in hand goes down, the next one comes up
    const bool away = shown != hero.weapon || player.act == Player::A_CLIMB || player.act == Player::A_VAULT || player.act == Player::A_FENCE || !play || !fps.inside;
    const vec3 rt{-sinf(mcam.yaw), 0, cosf(mcam.yaw)}, fw = yawDir(mcam.yaw);
    const gridlock_StanceInput body{dt, dot(s.vel, rt), dot(s.vel, fw), s.vel.y, player.windedT > 0 ? 1.f : smooth(.70f, .10f, hero.stamina),
                                    away, player.act == Player::A_HIT, player.sprinting && fps.reloadT <= 0, bool(s.flags & SNF_GROUND)};
    bloodCall<grid_view_stance>(&stance, &body);
    if (transfer) up=1;
    if (shown != WP_BAT) batReady = 0;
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
    // The holster frame has no visible mesh. Never fit the previous
    // weapon's magazine into the incoming weapon's hand cache.
    if (presented != hero.weapon && up <= 0) {
      shown = hero.weapon;
      batReady = 0;
      return;
    }
    const float rl = cycle.phase;
    const gridlock_PoseInput holding{presented, ads, bob, mcam.stride, fps.wall, rl, cycle.lower, cycle.seat, slide, lever, fps.reloadD,
                                     reloading, fps.dry, bool(fps.bodycam), motion.sway.offset, motion.push.offset, motion.turn.offset};
    const bool changing = reloading && (pistol || smg);
    const auto change = changing ? bloodCall<grid_quarry_change>(&stance,&holding,&cycle) : gridlock_QuarryChange{};
    auto pose = changing ? change.pose : bloodCall<grid_weapon_pose>(&stance, &holding);

    if (transfer) bloodCall<grid_smg_transfer>(&pose,stroke,ads,mcam.leavingEye);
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
      const float back = changing ? change.slide : cycle.back, cock = changing ? change.bolt : cycle.cock, pull = cycle.pull;
      const bool mag = cycle.magazine;
      const vec3 axis = pistol ? norm(vec3{-.247f, -.969f, 0}) : mg ? vec3{0,-1,0} : norm(vec3{.16f, -.98f, 0});
      const vec3 beltOffset{-.10f,-.26f,-.12f};
      const int count = rifle ? std::min(fps.reserve(WP_RIFLE), Fps::cap(WP_RIFLE)-fps.mag[WP_RIFLE]) : 0;
      const auto contacts = bloodCall<grid_fps_contact>(presented,&cycle,reloading,player.throwing(),count);
      const vec3 payload = __builtin_bit_cast(vec3,contacts.payload);
      const vec3 fresh = __builtin_bit_cast(vec3,change.offset);
      const vec3 mo = change.incoming ? fresh : rpg ? payload : axis * cycle.along + beltOffset * cycle.fetch;
#ifdef GAME_TEST
      picture.gun=G;
      picture.mag=xform(G,mo+vec3{.133f,-.103f,0});
      picture.magazine=mag;
      picture.incoming=change.incoming;
      picture.fired=fired;
      picture.mesh=&m;
#endif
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
        if (reloading && mag) {
          for (int k = 0; k < count; k++)
            put_(Bodies::GU_ROUND,G*mTrans(payload+vec3{-.135f,.0245f+.0125f*k,0}));
        }
      } else if (pump) {
        WeaponDetail::place(m, Bodies::GU_PUMP, G, pull);
        put_(Bodies::GU_FOREND, G * mTrans({-.082f * slide, 0, 0}));
      } else if (mg) {
        heavy().receiver(m, G, false, pull, cock);
        if (mag) HeavyKit::emit(m, heavy().mgBox, G * mTrans(mo));
      } else if (rpg) {
        heavy().receiver(m, G, true, pull);
        if (fps.mag[WP_RPG] > 0 || (reloading && mag)) HeavyKit::emit(m, heavy().rocket, G * mTrans(mo));
      } else {
        WeaponDetail::place(m, Bodies::GU_SMG, G, pull);
        put_(Bodies::GU_SBOLT, G * mTrans({-.075f * cock, 0, 0}));
        if (mag) put_(Bodies::GU_SMAG, G * mTrans(mo));
      }
#ifdef GAME_TEST
      picture.weaponIndices=m.i.size();
#endif
      // hands, in the weapon's frame
      // Wrist frames fitted against the actual grip and trigger meshes.
      const Grip right =
        rifle ? grip({-.0798f,.0307f,.033f},{1,-.333f,-.038f},{-.19f,-.009f,.98f}) :
        smg ? grip({-.062f,.004f,.025f},{1,-.18f,.045f},{-.19f,-.056f,.98f}) :
        pump ? grip({-.0625f,-.0019f,.0249f},{1,-.099f,.036f},{-.19f,-.046f,.98f}) :
        mg ? grip({-.0834f,-.0012f,.0189f},{1,-.040f,.124f},{-.19f,-.007f,.98f}) :
        rpg ? grip({-.0778f,.0201f,.0278f},{1,-.172f,.154f},{-.19f,.022f,.98f}) :
        __builtin_bit_cast(Grip,bloodCall<grid_pistol_start>(true));
      // The hands are fitted once, the first time the weapon is held still.
      const bool still = up > .5f && fps.reloadT <= 0 && !lever && !slide && !back && load <= 0 && !player.throwing() && hero.weapon == shown;
      Fit *const own = fit[shown];
      if (still && !own[1].done) {
        own[1] = fitHand(around(m, mInv(G), right.w + right.x * .08f), right, P_TRIGGER, 1, smg ? 0 : 1, false);
        if (!smg && !pistol) {
          // Leave the index free of the grip solver. Closing it around the
          // nearest surface would curl it around the outside of the guard.
          const vec3 bend = pump ? vec3{.27f,1.07f,1.03f} :
                            mg ? vec3{.27f,1.20f,.48f} : rpg ? vec3{.33f,.90f,.93f} : vec3{.33f,.64f,.04f};
          float *finger = own[1].f.bend[0];
          finger[0]=bend.x; finger[1]=bend.y; finger[2]=bend.z;
        }
        if (pistol) {
          pistolFit(own[1],true);
        } else {
          // The stock occupies the space the pistol thumb would wrap through.
          // Rest it along the near side above the index finger.
          vec3 *t = own[1].f.thumb;
          t[2] = t[0] + vec3{.030f, rifle ? -.002f : pump ? .007f : mg ? .021f : .005f, .020f};
          t[1] = (t[0] + t[2]) * .5f;
          t[3] = t[2] + vec3{.030f, -.007f, .013f};
          t[4] = t[3] + vec3{.025f, rifle ? .002f : pump ? -.004f : -.005f, .003f};
        }
      }
      const int closed = own[1].done ? P_RIGHT : P_TRIGGER;
      const size_t firstFinger=m.v.size(), firstCorner=m.i.size();
      const float hand = contacts.hand;
      Grip wrist=own[1].done ? own[1].g : right;
      if (hand>0) wrist=rifleHold(wrist,contacts,true,xform(action,vec3{.1105f,.052f,.036f}),lift);
      hold(b, put(G,wrist),closed,1,hand > 0 ? P_KNOB : -1,contacts.closing,pull*(1-hand));
      const size_t afterFinger=m.v.size();
      // the other hand: on the grip; through a reload it lets go, brings a magazine up from the belt, pushes it home and lets the bolt go
      // Roll the palm under the fore-end, with the thumb alongside the handle.
      const vec3 under{-.083f, -.94f, .390f};
      // The rifle and pump share a thumb path, but the wrist must roll
      // farther around the slimmer stock to seat the heel of the hand.
      const quat cup=qaxis({1,0,0},rifle ? .30f : .20f);
      const vec3 across=qrot(cup,{rifle ? .778f : .578f,.314f,.81f});
      Grip left = pistol ? __builtin_bit_cast(Grip,bloodCall<grid_pistol_start>(false)) :
                   pump ? grip({tune("gl.x",.206f) - .082f * slide, tune("gl.y",-.020f), -.033f}, across, qrot(cup,under)) :
                   rpg ? grip({.1633f,.0237f,-.0256f}, {1,.035f,-.110f}, {-.19f,0,-.98f}) :
                   mg ? grip({.2981f,.0152f,-.0410f}, {.616f,.100f,.81f}, {0,-.94f,.221f}) :
                   smg ? grip({.168f,.010f,-.050f}, {.555f,.145f,.81f}, under) :
                   grip({.188f,-.010f,-.029f}, across, qrot(cup,under));
      if (still && own[1].done && !own[0].done) {
        Mesh bare;
        if (gloved()) {
          bare.v.assign(m.v.begin(), m.v.begin() + firstFinger), bare.i.assign(m.i.begin(), m.i.begin() + firstCorner);
          MB skin(&bare);
          fitting = true;
          hold(skin, put(G,wrist),closed,1,hand > 0 ? P_KNOB : -1,contacts.closing,pull*(1-hand));
          fitting = false;
        }
        own[0] = fitHand(around(gloved() ? bare : m, mInv(G), left.w + left.x * .08f), left, pistol ? P_SUPPORT : rpg ? P_CLUB : P_UNDER, -1, 0, false);
        if (pistol) {
          pistolFit(own[0],false);
        } else {
          const auto start = __builtin_bit_cast(gridlock_HandGrip,own[0].g);
          bloodCall<grid_support_thumb>(presented,&start,reinterpret_cast<gridlock_HandShape *>(&own[0].f),false);
          if (smg) {
            fieldSupport=own[0].f;
            bloodCall<grid_support_thumb>(presented,&start,reinterpret_cast<gridlock_HandShape *>(&fieldSupport),true);
          }
        }
      }
      if (own[0].done) left = own[0].g, left.w.x -= pump ? .082f * slide : 0;
      const int rest = own[0].done ? P_LEFT : pistol ? P_SUPPORT : rpg ? P_CLUB : P_UNDER;
      if (player.throwing())
        toss(put(G, left), rest);
      else if (pump && (reloading || load > 0)) {
        // Shell by shell: down to the belt, up under the receiver, and pushed forward into the tube with the thumb.
        const vec3 at = vec3{.040f,.012f,-.004f} + vec3{.046f,.016f,0}*cycle.along +
                        vec3{-.13f,-.25f,-.09f}*cycle.fetch;
        const Grip feed = pinch(at, {.78f,.52f,.34f}, {-.36f,-.05f,-.93f}, -1);
        if (reloading && mag) slug(b, xform(G, at), xdir(G,norm(vec3{1,.16f,0})));
        const float k = smooth(0,1,load);
        hold(b,put(G,mix(left,feed,k)),rest,-1,P_KNOB,k);
      } else if (rifle && reloading) {
        hold(b,put(G,rifleHold(left,contacts,false)),rest,-1,P_KNOB,contacts.support);
      } else if (rpg && reloading) {
        // Cradle the tapered body, then slide the hand back down the tube.
        // Keep the same grip in projectile space during the entire stroke.
        Fit &round = own[2];
        if (!round.done) {
          const Grip g = __builtin_bit_cast(Grip,bloodCall<grid_round_start>());
          round=fitHand(around(heavy().rocket,mat4{},g.w+g.x*.08f),g,P_UNDER,-1,0,true,true);
        }
        const auto start = __builtin_bit_cast(gridlock_HandGrip,left);
        const auto carry = __builtin_bit_cast(gridlock_HandGrip,round.g);
        const auto reach = bloodCall<grid_round_hold>(&start,&carry,&contacts);
        hold(b,put(G,__builtin_bit_cast(Grip,reach)),rest,-1,P_CLIP,contacts.support);
      } else if (reloading) {
        // Cache a grip in the ammunition part's local frame. Both a new
        // magazine and the MG box follow the same transform as the hand.
        Fit &clip_ = own[2];
        if (!clip_.done) {
          if (mg) {
            const Grip box = grip({.052f,-.095f,-.052f}, {.53f,.12f,.85f}, under);
            clip_=fitHand(around(heavy().mgBox,mat4{},box.w+box.x*.08f),box,P_UNDER,-1,0,true,true);
          } else {
            const vec3 x = norm(projPlane(vec3{.86f,.1f,.50f},-axis)), y = cross(-axis,x);
            const vec3 base = magEnd(pistol ? 0 : 1) - axis*(pistol ? .020f : .045f);
            const Grip g{base-x*.070f+y*.030f,x,y};
            Mesh alone;
            Bodies::place(alone,gBodies.gun[pistol ? Bodies::GU_MAG : Bodies::GU_SMAG],mat4{});
            clip_=fitHand(around(alone,mat4{},g.w+g.x*.08f),g,P_CLUB,-1,0,true);
          }
        }
        Grip taken = clip_.g;
        taken.w += mo;
        const Grip work = pistol ? pinch({.004f-.034f*back,.066f,0},{.20f,.72f,.62f},{-.10f,.62f,-.76f},-1) :
                          pinch(mg ? HeavyKit::latch(cock) : vec3{.235f-.075f*cock,.090f,-.043f},
                                {.80f,.50f,.35f},{.30f,-.10f,-.95f},-1);
        // The small magazines fall free. The support hand takes the MG
        // box off the receiver before bringing the replacement up.
        const float release = pistol ? .805f : mg ? .86f : .84f;
        if (changing) {
          taken.w = clip_.g.w + fresh;
          const Grip grips[] = {left,taken,work};
          const int shapes[] = {rest,P_CLIP,P_KNOB};
          Grip reach = mix(grips[change.start],grips[change.end],change.amount);
          reach.w += __builtin_bit_cast(vec3,change.arc);
          hold(b,put(G,reach),shapes[change.start],-1,shapes[change.end],change.amount);
        } else if (rl < (mg ? .16f : pistol ? .33f : .31f)) {
          Grip target = clip_.g;
          if (!mg) target.w += axis*(pistol ? .130f : .140f) + beltOffset;
          const float k = smooth(mg ? 0 : .035f,mg ? .16f : .294f,rl);
          Grip reach = mix(left,target,k);
          reach.w.z -= .082f*sinf(PI*k);
          hold(b,put(G,reach),rest,-1,P_CLIP,k);
        } else if (rl < .62f) {
          hold(b,put(G,taken),P_CLIP,-1);
        } else if (!fps.dry || rl < release) {
          const float k = smooth(.62f,fps.dry ? (pistol ? .74f : .745f) : .925f,rl);
          Grip reach = mix(taken,fps.dry ? work : left,k);
          reach.w += vec3{.015f,-.042f,-.095f} * sinf(PI*k);
          hold(b,put(G,reach),P_CLIP,-1,fps.dry ? P_KNOB : rest,k);
        } else {
          const float k = smooth(release,.985f,rl);
          Grip reach = mix(work,left,k);
          reach.w.z -= .054f*sinf(PI*k);
          hold(b,put(G,reach),P_KNOB,-1,rest,k);
        }
      } else
        hold(b, put(G, left), rest, -1);
      // Keep the gripping fingers outside the angled grip while the trigger and magazine move.
      // Work only on hand vertices. The support hand is free throughout the reload.
      const mat4 invGun=mInv(G);
      for(size_t i=firstFinger;i<(rifle || own[1].done ? firstFinger : pistol && !reloading ? m.v.size() : afterFinger);++i){
        Vtx &q=m.v[i];
        if(!gloved() && (q.m[0]!=M_PERSON || q.m[2]!=BS_SKIN)) continue;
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
      const auto ocular = rifle && fps.scoped()
          ? bloodCall<grid_quarry_optics>(player.aimW,fps.power) : gridlock_QuarryOptics{0,1,0,1,1};
      fps.muzzle = v.eye + F * mz.x + Up * (mz.y * k) + Rt * (mz.z * k);
      if (fired) {
        // Emit once per discharge. Let light and smoke linger independently
        // of frame rate. The launcher leaves a plume instead of a star.
        static Rng q(91);
        const float size = rpg ? 1.16f : mg ? .91f : pistol ? .57f : pump ? 1.14f : rifle ? 1.05f : .66f;
        const float z = q.r(size-.15f,size+.15f) * lerp(1.f,smg ? .42f : .46f,ads)*ocular.flare;
        auto glow = [&](float x, float side, float r, vec3 c, float a) {
          const vec3 d = Up * (side * sinf(flashA)) + Rt * (side * cosf(flashA));
          fx.add(fps.muzzle + F * (x * z) + d * z, {}, .012f, r * z, r * z, c, a, Fx::FLAME, 0, 0, Fx::MUZZLE_PHASE), fx.later(-.003f);  // it lives for one picture: skip the part in which particles fade in
        };
        glow(.015f, 0, .020f, {15, 12.5f, 8.8f}, .95f);
        const float reach = q.r(.75f, 1.35f) * (pump ? .67f : rifle ? 1.33f : rpg ? .52f : 1.f);
        for (int i = 0; i < 9; i++) {  // the jet out of the bore: narrow, white first, orange where it tears off
          const float u = i / 8.f;
          glow(.02f + .20f * u * reach, q.r(-.011f, .011f) * u, .013f + .017f * sinf(PI * std::min(1.f, u + .2f)), lerp(vec3{12, 8.6f, 4.8f}, vec3{4.2f, 1.35f, .28f}, sqrtf(u)), .80f - .42f * u);
        }
        const float turn = flashA;
        const int tongues = rpg ? 0 : pump ? 5 : mg ? 4 : 3;
        for (int s = 0; s < tongues; s++) {
          flashA = turn + s * TAU / tongues + q.r(-.35f, .35f);
          const float l = q.r(.025f, pump ? .098f : rifle ? .052f : .061f);
          for (int i = 1; i < 12; i++) glow(.012f + l * .45f * i / 11, l * i / 11, .0135f - .0008f * i, vec3{6.5f, 3.4f, 1.1f} * (1 - .06f * i), .46f - .032f * i);
        }
        flashA = turn;
        if(smg && ads>.55f) for(float side:{-1.f,1.f}) {
          const auto jet=bloodCall<grid_smg_jet>(ads,turn,side);
          for(int j=1;j<=6;++j) {
            float t=j/6.f, radius=.015f-.006f*t;
            vec3 tip=fps.muzzle+(F*jet.x+Up*jet.y+Rt*jet.z)*t;
            fx.add(tip,{},.012f,radius,radius,{4.6f,2.1f,.54f},.58f-.29f*t,Fx::FLAME,0,0,Fx::MUZZLE_PHASE);
            fx.later(-.003f);
          }
        }
      }
      const float lightTime = smg ? .035f : pistol ? .029f : mg ? .038f : rpg ? .074f : .052f;
      if (sinceShot < lightTime)
        R.light(fps.muzzle, vec3{1, .66f, .30f} * (tune("flash.light", rpg ? 34.f : pump || rifle ? 28.f : pistol ? 22.f : mg ? 18.f : 13.f) * (1 - sinceShot / lightTime) * bloodCall<grid_quarry_flash>(gEnv.night())), rpg ? 20 : 15);
      if (fired) {
        fx.burst(fps.muzzle + F*.06f, F*1.6f, rpg ? 7 : mg ? 3 : 2, rpg ? .65f : .28f, {.72f,.71f,.69f}, rpg ? .28f : .10f, rpg ? .09f : .033f*ocular.smoke, Fx::VAPOUR, -.3f, .7f);
        fx.add(fps.muzzle+F*.037f,F*.55f+Up*.30f+Rt*.08f,.42f+.18f*fps.hot,.018f,.13f,
               {.79f,.79f,.78f},(.11f+.09f*fps.hot)*ocular.smoke,Fx::VAPOUR,-.38f,1.75f);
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
        const bool brace = braceBat && !player.throwing() && !player.sprinting;
        batReady = sat(batReady + dt*(brace ? 4.8f : -4.1f));
        const auto swing = bloodCall<grid_bat_pose>(smooth(0,1,batReady),
            hitting && player.clip == &CL_BAT ? player.actT : 0.f, player.clipHit, player.actD, sprint);
        const vec3 p = __builtin_bit_cast(vec3,swing.at) + all + drop;
        const mat4 B = mTrans(p) * rot(swing.pitch,swing.yaw,swing.roll);
        static const Mesh wood = HeavyKit::build(7);
        HeavyKit::emit(m,wood,B);
        Fit *own = fit[WP_BAT];
        if (!own[1].done) {
          for(int k=0;k<2;k++){
            float s = k ? 1.f : -1.f;
            // Fit to the round handle first. Roll the whole grip about its
            // axis so the two wrists can approach from opposite sides.
            const Grip g = grip({k ? .04222f : -.05578f,.04714f,.03284f*s},
                                {-.11129f,-1,.17473f*s},{-.04876f,-.13362f,s});
            own[k] = fitHand(around(wood,mat4{},g.w+g.x*.08f),g,P_CLUB,k ? 1 : -1,0,true);
            own[k].g = put(mQuat(qaxis({1,0,0},k ? 1.63f : -1.27f)),own[k].g);
          }
        }
        hold(b,put(B,own[1].g),P_RIGHT,1);
        const Grip freeHand = grip(vec3{.28f,-.31f,-.17f}+all+drop, {.80f,.42f,.30f}, {-.35f,.55f,-.75f});
        if (player.throwing()) toss(freeHand,P_FIST);
        else hold(b,mix(freeHand,put(B,own[0].g),swing.clasp),P_FIST,-1,P_LEFT,swing.clasp);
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
    const unsigned slot=nextBrass++%28;
    if (hero.weapon==WP_SMG || pistol) {
      gridlock_Rng state{r.s};
      const auto a=bloodCall<grid_case_throw>(&state);
      r.s=state.s;
      const vec3 axis=Rt+U*a.tilt-F*.14f;
      brass[slot]=spent(p,vel+Rt*a.right+U*a.up-F*a.back,.019f,qbasis(axis,U),F*a.spin+U*2.f);
      return;
    }
    const vec3 v=vel+Rt*r.r(1.45f,2.1f)+U*r.r(1.25f,1.85f)-F*r.r(.16f,.48f);
    const float length=hero.weapon==WP_SHOTGUN?.058f:hero.weapon==WP_MG?.046f:hero.weapon==WP_RIFLE?.049f:.019f;
    const float whirl=r.r(26,48)*(length>.03f?.55f:1.f);
    brass[slot]=spent(p,v,length,qbasis(F,U),U*-whirl+Rt*r.r(-11,11)+F*r.r(-6,6));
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
      const bool scope=fps.scoped();
      const float r=Y*(scope ? bloodCall<grid_quarry_optics>(ads,fps.power).pupil : lerp(.83f,.91f,smooth(.72f,.99f,ads)));
      const auto &sway = motion.sway.offset;
      const vec2 eyeBox{r*clampf(sway.z*3.2f+.018f*side_,-.13f,.13f),
                        r*clampf(sway.y*3.f+.018f*air,-.13f,.13f)};
      const vec4 black{.006f,.009f,.012f,1}, clear{0,0,0,0}, solid{-1,-1,-1,-1};
      const vec2 ctr{X,Y};
      for(int i=0;i<112;i++) {
        const float u=i*TAU/112, v=(i+1)*TAU/112;
        vec2 l{cosf(u),sinf(u)}, h{cosf(v),sinf(v)};
        if(!scope) ui.quad(ctr+l*r,ctr+h*r,ctr+h*(X+Y),ctr+l*(X+Y),solid,black,black);
        ui.quad(ctr+l*r,ctr+h*r,ctr+eyeBox+h*(r*.76f),ctr+eyeBox+l*(r*.76f),solid,black,clear);
        if(scope) continue;
        float glint=.09f+.29f*std::max(0.f,-l.y*.78f-l.x*.51f);
        vec4 glass{.36f,.56f,.57f,glint};
        ui.quad(ctr+l*r,ctr+h*r,ctr+h*(r*.991f),ctr+l*(r*.991f),solid,glass,glass);
        ui.quad(ctr+l*(r*.98f),ctr+h*(r*.98f),ctr+h*(r*.9f),ctr+l*(r*.9f),solid,glass,clear);
      }
      if(scope) {
        static gridlock_QuarryRim rim[288*13];
        const size_t bands=bloodCall<grid_quarry_rim>(gEnv.night(),eyeBox.x/r,rim,std::size(rim));
        auto at=[&](const auto &p){return ctr+vec2{p.x,p.y}*(r*p.edge);};
        auto tint=[](const auto &p){return vec4{p.red,p.green,p.blue,p.alpha};};
        const size_t count=std::size(rim)/bands;
        for(size_t i=0;i<count;i++) {
          const auto *a=rim+i*bands,*b=rim+((i+1)%count)*bands;
          for(size_t j=1;j<bands;j++)
            ui.quad(at(a[j-1]),at(b[j-1]),at(b[j]),at(a[j]),solid,tint(a[j-1]),tint(a[j]));
        }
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
        if (!scope) for(int i=1;i<=5;i++) {
          float d=i*r*.092f*s, l=i%2 ? 4 : 7;
          ui.line({X+d,Y-l},{X+d,Y+l},1.5f,black);
          ui.line({X-l,Y+d},{X+l,Y+d},1.5f,black);
        }
        ui.line({X+s*r*.53f,Y},{X+s*r,Y},6,black);
      }
      ui.rect(X-1.6f,Y-1.6f,3.2f,3.2f,{1,.14f,.06f,1});
      for(int i=0;i<3 && !rocket && !scope;i++) ui.rect(X+r*.40f+i*15,Y+r*.62f,11,i<=fps.glass?11.f:3.f,black);  // one bar for each step of the glass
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
    impact(X,Y);
  }
  void impact(float X,float Y) const {
    if (fps.hitT < .20f || fps.killT < .46f) {
      const auto cue = bloodCall<grid_impact_cue>(fps.hitT, fps.killT, fps.head);
      const float h=cue.alpha;
      if (h <= 0) return;
      const bool kill=cue.kill;
      const vec4 c=kill ? vec4{1,.045f,.025f,h} : vec4{1,1,1,h};
      // Draw two separated strokes on a confirmed elimination. This stays
      // readable against a red flash or with reduced colour discrimination.
      const float size = clampf(ui.H / 900.f, .84f, 1.65f);
      const float r0=size*cue.radius, r1=r0+size*cue.span;
      for (float sx : {-1.f, 1.f})
        for (float sy : {-1.f, 1.f}) {
          auto stroke=[&](float start,float end,float width) {
            const vec2 p{X + sx * start, Y + sy * start}, q{X + sx * end, Y + sy * end};
            ui.line(p, q, size*(width+1.8f), {0, 0, 0, .83f * h});
            ui.line(p, q, size*width, c);
          };
          stroke(r0,r1,cue.width);
          if(kill) stroke(r1+size*2.7f,r1+size*5.5f,1.8f);
        }
    }
  }
};
static Viewmodel viewmodel;

// The world grip is forward, left, up. shell() takes forward, up, right.
static void shoulderCase(const mat4 &grip) {
  viewmodel.shell(mat4{},xdir(grip,{1,0,0}),xdir(grip,{0,0,1}),xdir(grip,{0,-1,0}),
                  xform(grip,{}),1.f,false,hero.v+xdir(grip,{-.24f,-.87f,.24f}));
}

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
