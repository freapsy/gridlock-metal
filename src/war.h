// The war in the quarry, a mode of its own: two sides of soldiers, a tank each, and now and then an air strike that a rocket can bring down.
// Side 1 is the player's and comes from the south. What needs the player's code is in war_fight.h.
// shortcut: tanks, jets and bombs are not in Snap, so a replay shows them as they are now; put them there if replays of the war matter.
struct War {
  gridlock_QuarryWall wall{};
  gridlock_QuarryFire incoming{};
  gridlock_QuarryDial dial{};
  gridlock_QuarryRound round{};
  int wallTiles = -1;
  void syncWall();
  void fallWall(float dt);
  void passingShot(vec3 origin,vec3 direction,float reach,int hit);
  void drawWall() {
    static GpuMesh pieces[std::extent_v<decltype(wall.pieces)>];
    for (int i=0; i<int(std::size(wall.pieces)); ++i) {
      const auto &p=wall.pieces[i];
      if (p.model<0) continue;
      auto &g=pieces[p.model];
      if (!g.n) {
        Mesh mesh;
        MB m(&mesh);
        NightMesh::put<grid_quarry_cast>(m, 517u+p.model, p.model);
        g.upload(mesh);
      }
      const mat4 X=mTrans({WarField::CX+p.x,PIT_Y+p.y,WarField::CZ+p.z});
      const auto pose=X*mQuat(qmul(qaxis({0,1,0},p.turn),qaxis({1,0,0},p.roll)));
      R.inst(&g, p.wait>0 ? pose : pose*mScale(p.size), vec4{1,1,1,1});
    }
  }
  static const int SIDE = 8, SCORE = 60;  // men on each side at a time; how many each may lose
  static constexpr float RISE = .95f;     // the hull above the ground
  struct Tank {
    bool on = false, wreck = false;
    int team = 1;
    vec3 p, n{0, 1, 0}, aim;
    float yaw = 0, turret = 0, el = 0, hp = 1, sp = 0, goal = 0, stay = 0, fire = 4, kick = 0, t = 0, track = 0, look = 0;
    bool has = false, parked = false;  // parked: he has driven it off its lane, from there it only shoots
  } tank[2];
  struct Jet {
    bool on = false, hit = false;
    int team = 1, bombs = 0;
    vec3 p, v;
    float hp = 1, roll = 0, t = 0, z = 0;
  } jet;
  struct Bomb {
    bool on = false;
    vec3 p, v;
  } bomb[8];
  int left[3] = {0, SCORE, SCORE};
  gridlock_QuarryPoint point{};
  float raid = 22, reserve = 0, overT = -1, smoke = 0;
  Rng r{77123};
  struct Gear {
    bool has[WP_N];
    int ammo[WP_N], mag[WP_N], weapon, nades;
    float armor;
  } gear;
  vec3 home;
  float homeYaw = 0;

  static float ahead(int team) { return team == 1 ? -1.f : 1.f; }  // which way the enemy is, along z
  static vec3 on(float x, float z) { return {x, terrainY(x, z), z}; }
  vec3 base(int team) { return on(WarField::CX + r.r(-60, 60), WarField::CZ - ahead(team) * WarField::BASE + r.r(-6, 6)); }
  static mat4 hullX(const Tank &k) {
    const vec3 u = k.n, f = norm(yawDir(k.yaw) - u * dot(yawDir(k.yaw), u)), s = cross(f, u);
    mat4 m = mTrans(k.p);
    m.m[0] = f.x, m.m[1] = f.y, m.m[2] = f.z, m.m[4] = u.x, m.m[5] = u.y, m.m[6] = u.z, m.m[8] = s.x, m.m[9] = s.y, m.m[10] = s.z;
    return m;
  }
  static mat4 turretX(const Tank &k) { return hullX(k) * mTrans({-.2f, 1.62f, 0}) * mQuat(qaxis({0, 1, 0}, -(k.turret - k.yaw))); }
  static vec3 muzzle(const Tank &k) { return xform(turretX(k) * mTrans({1.2f, .42f, 0}) * mQuat(qaxis({0, 0, 1}, k.el)), {4.75f, 0, 0}); }

  // The first tank or the jet a shot meets: 0, 1 a tank, 2 the jet.
  float ray(vec3 o, vec3 d, float best, int *who) const {
    if (!gWar) return best;
    for (int i = 0; i < 2; i++) {
      if (!tank[i].on || len(cross(tank[i].p + vec3{0, 1.2f, 0} - o, d)) > 5) continue;
      const Tank &k = tank[i];
      auto box = [&](vec3 mid, vec3 h, float yaw) {
        const vec3 a = o - k.p - mid, f = yawDir(yaw), s{-f.z, 0, f.x};
        const float A[3] = {dot(a, f), a.y, dot(a, s)}, D[3] = {dot(d, f), d.y, dot(d, s)}, H[3] = {h.x, h.y, h.z};
        float t0 = 0, t1 = best;
        for (int q = 0; q < 3; q++) {
          if (fabsf(D[q]) < 1e-6f) {
            if (fabsf(A[q]) > H[q]) return;
            continue;
          }
          const float u = (-H[q] - A[q]) / D[q], v = (H[q] - A[q]) / D[q];
          t0 = std::max(t0, std::min(u, v)), t1 = std::min(t1, std::max(u, v));
          if (t0 > t1) return;
        }
        best = t0, *who = i;
      };
      box({0, RISE, 0}, {3.5f, .75f, 1.75f}, k.yaw);
      box({0, 2.05f, 0}, {1.7f, .42f, 1.25f}, k.turret);
    }
    if (jet.on) {
      const float al = dot(jet.p - o, d);
      if (al > 0 && al < best && len(jet.p - o - d * al) < 2.6f) best = al, *who = 2;
    }
    return best;
  }
  // Nobody stands inside a tank.
  vec3 outOf(vec3 p, float rad) const {
    if (gWar)
      for (const Tank &k : tank) {
        const vec3 e = p - k.p, f = yawDir(k.yaw), s{-f.z, 0, f.x};
        const float a = dot(e, f), b = dot(e, s), x = 3.5f + rad - fabsf(a), z = 1.75f + rad - fabsf(b);
        if (!k.on || x <= 0 || z <= 0 || fabsf(e.y) > 2.4f) continue;
        const vec3 q = x < z ? f * (sgn(a) * x) : s * (sgn(b) * z);
        p.x += q.x, p.z += q.z;
      }
    return p;
  }
  // A rocket of the player's that flies roughly towards the jet turns after it: nobody hits an aeroplane by eye.
  void guide(vec3 p, vec3 &v, float dt) const {
    if (!gWar || !jet.on || jet.hit) return;
    const vec3 e = jet.p - p;
    const float sp = std::min(130.f, len(v) + 90 * dt), l = len(e);
    if (l > 420 || dot(norm(v), e / l) < .93f) return;
    const vec3 to = norm(e + jet.v * std::min(2.5f, l / 130));
    v = norm(lerp(norm(v), to, 1 - expf(-7 * dt))) * sp;
  }
  bool near(vec3 p) const { return gWar && jet.on && len(jet.p - p) < 6; }

  void start(bool infantryOnly = true);  // false: the classic war with tanks, jets and wrecks
  void pack(), unpack();
  void stop(bool quit = false);
  void reset();
  void begin(int team, Tank &k);
  void fell(int team, int n = 1);
  void blast(vec3 at, float power);
  void shot(int who, vec3 at, vec3 d, float dmg, bool mine);
  void step(float dt);
  void drive(Tank &k, float dt);
  void fly(float dt);
  bool target(Tank &k);
  void steer(const Input &in, float dt);
  void leave(bool hurt);
  void lie(Tank &k, float dt);
  bool fire(Tank &k, vec3 at);

  // ---- pictures ----
  GpuMesh hull[2], tower[2], barrel[2], plane[2], shell;
  void init() {
    if (hull[0].n) return;
    for (int s = 0; s < 2; s++) {
      const unsigned paint = s ? 0x8a7a55 : 0x4b5638, dark = s ? 0x6d6044 : 0x384229;
      Mesh a, b, c, d;
      MB m(&a), t(&b), g(&c), j(&d);
      soft(j, [&] { dsJet(j, s ? 0x8a7a55 : 0x59645a, s ? 0xb0a88e : 0x8d979c); }, {-7.4f, -9, -9}, {9, 9, 9}), plane[s].upload(d);
      soft(m, [&] { dsTankHull(m, paint, dark); }, {-3.8f, -.1f, -1.95f}, {3.8f, 1.85f, 1.95f}), soft(t, [&] { dsTankTurret(t, paint, dark); }), soft(g, [&] { dsTankGun(g, paint, dark); });
      hull[s].upload(a), tower[s].upload(b), barrel[s].upload(c);
    }
    Mesh o;
    MB m(&o);
    m.st = S(0x4a5233, M_METAL, .5f, 0, .3f);
    m.cyl({-.7f, 0, 0}, {.5f, 0, 0}, .16f, .16f, 16), m.cyl({.5f, 0, 0}, {.95f, 0, 0}, .16f, .02f, 16);
    for (vec3 h : {vec3{.2f, .012f, .34f}, vec3{.2f, .34f, .012f}}) m.box({-.62f, 0, 0}, h);
    shell.upload(o);
  }
  // Helmet, vest and, for some, a pack on a man who has been drawn.
  void dress(const Skel &k, int team, int id, float size) {
    static GpuMesh kit[2][3][3];  // classic, infantry; team 3: the police squad, in black
    auto &g = kit[pitInfantry()];
    if (!g[0][0].n)
      for (int s = 0; s < 3; s++) {
        const unsigned cloth = s > 1 ? 0x17191d : s ? 0x8a7a55 : 0x424b32, dark = s > 1 ? 0x0c0d10 : s ? 0x5f5138 : 0x272d20;
        Mesh o[3];
        MB a(&o[0]), b(&o[1]), c(&o[2]);
        soft(a, [&] { dsHelmet(a, cloth, dark); }), soft(b, [&] { dsVest(b, cloth, dark); }), soft(c, [&] { dsPack(c, cloth, dark); });
        for (int i = 0; i < 3; i++) g[s][i].upload(o[i]);
      }
    auto frame = [&](vec3 f, vec3 u, vec3 at) {
      f = norm(projPlane(f, u));
      const vec3 r = cross(f, u);
      mat4 X;
      const vec3 c[3] = {f * size, u * size, r * size};
      for (int i = 0; i < 3; i++) X.m[i * 4] = c[i].x, X.m[i * 4 + 1] = c[i].y, X.m[i * 4 + 2] = c[i].z, X.m[i * 4 + 3] = 0;
      X.m[12] = at.x, X.m[13] = at.y, X.m[14] = at.z, X.m[15] = 1;
      return X;
    };
    const vec3 *j = k.j, up = norm(j[J_NECK] - j[J_PELVIS]), right = norm(j[J_SHR] - j[J_SHL]), look = norm(j[J_LOOK] - j[J_HEAD]), hu = norm(projPlane(j[J_HEAD] - j[J_NECK], look));
    const mat4 C = frame(cross(up, right), up, (j[J_SHL] + j[J_SHR]) * .5f - up * (.17f * size)), H = frame(look, hu, j[J_HEAD]);
    const vec4 w{1, 1, 1, 1};
    R.inst(&g[team - 1][0], H, w), R.inst(&g[team - 1][1], C, w);
    if (id % 3 == 0 && team < 3) R.inst(&g[team - 1][2], C, w);
  }
  void draw(MB &b, const View &v) {
    if (!gWar) return;
    if (!pitMode().vehicles) {
      gridlock_QuarryLamp lamps[10];
      const size_t count=bloodCall<grid_quarry_lamps>(gEnv.night(),v.eye.x-WarField::CX,v.eye.y-PIT_Y,v.eye.z-WarField::CZ,lamps,std::size(lamps));
      for(size_t i=0;i<count;++i) {
        const auto &l=lamps[i];
        R.light({WarField::CX+l.x,PIT_Y+l.y,WarField::CZ+l.z},{l.red,l.green,l.blue},l.radius,{0,-1,0},l.cone);
      }
      return drawWall();
    }
    init();
    for (const Tank &k : tank) {
      if (!k.on) continue;
      const vec4 c = k.wreck ? vec4{.07f, .06f, .055f, 1} : vec4{1, 1, 1, 1};
      const mat4 T = turretX(k);
      R.inst(&hull[k.team - 1], hullX(k), c);
      R.inst(&tower[k.team - 1], T, c);
      R.inst(&barrel[k.team - 1], T * mTrans({1.2f - .42f * k.kick, .42f, 0}) * mQuat(qaxis({0, 0, 1}, k.el)), c);
    }
    if (jet.on) {
      const float yaw = atan2f(jet.v.z, jet.v.x), climb = atan2f(jet.v.y, len(flat(jet.v)));
      R.inst(&plane[jet.team - 1], mTrans(jet.p) * mQuat(qmul(qmul(qaxis({0, 1, 0}, -yaw), qaxis({0, 0, 1}, climb)), qaxis({1, 0, 0}, jet.roll))), vec4{1, 1, 1, 1});
    }
    for (const Bomb &q : bomb)
      if (q.on) R.inst(&shell, mTrans(q.p) * mQuat(qmul(qaxis({0, 1, 0}, -atan2f(q.v.z, q.v.x)), qaxis({0, 0, 1}, atan2f(q.v.y, len(flat(q.v)))))));
  }
};
static War war;
