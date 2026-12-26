// Boats, helicopters and aeroplanes. One rigid body each, moved by accelerations (forces per kilogram): water under four corners of a hull, a rotor that holds the
// machine level, or the air over a wing. The body frame is x forward, y up, z to the right; p is the centre of gravity, spec.cy above the lowest point.
struct CraftSpec {
  const char *name;
  float cy;
  vec3 half, seat, eye;  // half: hull or cabin, seat: his hips, eye: seen from the cockpit; seat and eye from the lowest point
  float reach;           // how far the camera stands off
};
static const CraftSpec CRAFT[CK_N] = {
    {"JET SKI", .45f, {1.55f, .50f, .56f}, {-.35f, 1.02f, 0}, {-.22f, 1.68f, 0}, 4.6f},
    {"SPEEDBOAT", .60f, {3.5f, .65f, 1.2f}, {-.55f, 1.18f, .34f}, {-.58f, 1.90f, .34f}, 8.5f},
    {"HELICOPTER", 1.45f, {2.4f, 1.1f, 1.0f}, {1.12f, .98f, .42f}, {1.02f, 1.74f, .42f}, 12.f},
    {"PROPELLER PLANE", 1.35f, {2.6f, .95f, .65f}, {.02f, 1.02f, -.27f}, {-.16f, 1.76f, -.27f}, 12.f},
    {"FIGHTER JET", 1.90f, {6.4f, .95f, .90f}, {3.70f, 1.85f, 0}, {3.78f, 2.74f, 0}, 17.f},
};
struct CraftCtl {
  float pitch = 0, roll = 0, yaw = 0, lift = 0;  // nose down, right, right, up or gas
};
struct Craft {
  int kind = -1;
  vec3 p, v, w, home;
  quat q;
  float yaw0 = 0, rotor = 0, spin = 0, hp = 1, wetT = 0, away = 0, dieT = 0, thr = 0, noise = 0, still = 0;
  int touch = 0;  // points on the ground in the last step
  bool on = false, wreck = false, cop = false;  // cop: flown by Police::wings
  vec3 tint{1, 1, 1};
  CraftCtl in;
  const CraftSpec &s() const { return CRAFT[kind]; }
  vec3 X() const { return qrot(q, {1, 0, 0}); }
  vec3 Y() const { return qrot(q, {0, 1, 0}); }
  vec3 Z() const { return qrot(q, {0, 0, 1}); }
  vec3 at(vec3 l) const { return p + qrot(q, l - vec3{0, s().cy, 0}); }
  vec3 local(vec3 w_) const { return qrot(qconj(q), w_ - p) + vec3{0, s().cy, 0}; }
  float heading() const {
    const vec3 f = X();
    return atan2f(f.z, f.x);
  }
  bool floats() const { return kind == CK_JETSKI || kind == CK_BOAT; }
};

// ---- how they are built ------------------------------------------------------
struct CraftArt {
  GpuMesh body[CK_N], glass[CK_N], fan[2], tail, disc[2], prop, blur;
  struct Sec {
    float x, lo, hi, w;
  };  // one section of a fuselage: from lo to hi, w wide to either side
  static Sec cut(const std::vector<Sec> &s, float x) {  // sections run from the nose back
    size_t i = 1;
    while (i + 1 < s.size() && s[i].x > x) i++;
    const Sec &a = s[i - 1], &b = s[i], &p = s[i > 1 ? i - 2 : 0], &n = s[std::min(i + 1, s.size() - 1)];
    const float t = sat((a.x - x) / std::max(1e-4f, a.x - b.x)), h = a.x - b.x;
    auto c = [&](float pa, float A, float B, float nb) {
      const float m0 = (B - pa) / std::max(1e-3f, p.x - b.x) * h, m1 = (nb - A) / std::max(1e-3f, a.x - n.x) * h, t2 = t * t, t3 = t2 * t;
      return (2 * t3 - 3 * t2 + 1) * A + (t3 - 2 * t2 + t) * (i > 1 ? m0 : B - A) + (3 * t2 - 2 * t3) * B + (t3 - t2) * (i + 1 < s.size() ? m1 : B - A);
    };
    return {x, c(p.lo, a.lo, b.lo, n.lo), c(p.hi, a.hi, b.hi, n.hi), std::max(.004f, c(p.w, a.w, b.w, n.w))};
  }
  static vec3 skin(const std::vector<Sec> &s, float x, float a, float pw) {  // a: 0 right, a quarter turn is up
    const Sec c = cut(s, x);
    const float m = (c.lo + c.hi) * .5f, h = (c.hi - c.lo) * .5f, cs = cosf(a), sn = sinf(a);
    return {x, m + h * sgn(sn) * powf(fabsf(sn), pw), c.w * sgn(cs) * powf(fabsf(cs), pw)};
  }
  // A fuselage of cells. what(x, angle in degrees 0..360): 0 paint, 1 glass, 2 second colour, 3 trim
  static void hull(MB &m, MB &g, const std::vector<Sec> &s, int nx, int na, float pw, const Finish *f, const std::function<int(float, float)> &what) {
    const float x0 = s.front().x, x1 = s.back().x;
    auto P = [&](int i, int j) { return skin(s, lerp(x0, x1, (float)i / nx), TAU * j / na, pw); };
    auto N = [&](int i, int j) {
      const float x = lerp(x0, x1, (float)i / nx), a = TAU * j / na;
      const vec3 dx = skin(s, std::max(x1, x - .02f), a, pw) - skin(s, std::min(x0, x + .02f), a, pw), da = skin(s, x, a + .03f, pw) - skin(s, x, a - .03f, pw);
      vec3 n = norm(cross(dx, da));
      const Sec c = cut(s, x);
      return dot(n, P(i, j) - vec3{x, (c.lo + c.hi) * .5f, 0}) < 0 ? -n : n;
    };
    for (int i = 0; i < nx; i++)
      for (int j = 0; j < na; j++) {
        const int k = what(lerp(x0, x1, (i + .5f) / nx), 360.f * (j + .5f) / na);
        MB &o = k == 1 ? g : m;
        if (k == 1) {  // dark rubber round the edge of a window
          for (int e = 0; e < 4; e++) {
            const int di = e == 0 ? -1 : e == 1 ? 1 : 0, dj = e == 2 ? -1 : e == 3 ? 1 : 0;
            if (what(lerp(x0, x1, (i + di + .5f) / nx), fmodf(360.f * (j + dj + .5f) / na + 360, 360.f)) == 1) continue;
            const vec3 a = P(i + (e == 1), j + (e == 3)), b = P(e < 2 ? i + (e == 1) : i + 1, e < 2 ? j + 1 : j + (e == 3));
            m.st = f[3];
            m.cyl(a, b, .014f, .014f, 5, false);
          }
        }
        o.st = f[k];
        const uint32_t b = (uint32_t)o.out->v.size();
        for (int c = 0; c < 4; c++) o.vert(P(i + (c & 1), j + (c >> 1)), N(i + (c & 1), j + (c >> 1)), {(float)(c & 1), (float)(c >> 1)});
        o.tri(b, b + 1, b + 3), o.tri(b, b + 3, b + 2);
      }
  }
  // Something flat with a rounded nose and a thin back: a wing, a fin, a blade. From a to b, chord along c (towards the back), thickness t of the chord.
  static void wing(MB &m, vec3 a, vec3 b, vec3 c0, vec3 c1, float t, int nu = 6, int na = 18) {
    const vec3 sp = norm(b - a), up = norm(cross(c0, sp));
    auto P = [&](float u, float v) {
      const float x = .5f - .5f * cosf(v * TAU), y = 5 * t * (.2969f * sqrtf(x) - .126f * x - .3516f * x * x + .2843f * x * x * x - .1036f * x * x * x * x);
      const vec3 c = lerp(c0, c1, u);
      return lerp(a, b, u) + c * x + up * (y * len(c) * (v < .5f ? 1.f : -1.f) + len(c) * .02f * sinf(x * PI));
    };
    for (int i = 0; i < nu; i++)
      for (int j = 0; j < na; j++) {
        const uint32_t q = (uint32_t)m.out->v.size();
        for (int k = 0; k < 4; k++) {
          const float u = (float)(i + (k & 1)) / nu, v = (float)(j + (k >> 1)) / na, e = .012f;
          vec3 n = norm(cross(b - a, P(u, std::min(1.f, v + e)) - P(u, std::max(0.f, v - e))));
          if (dot(n, up) * (v < .5f ? 1.f : -1.f) < -.02f) n = -n;
          m.vert(P(u, v), n, {u, v});
        }
        m.tri(q, q + 1, q + 3), m.tri(q, q + 3, q + 2);
      }
    for (int e = 0; e < 2; e++) {
      const uint32_t q = (uint32_t)m.out->v.size();
      for (int j = 0; j <= na; j++) m.vert(P((float)e, (float)j / na), e ? sp : -sp, {0, 0});
      for (int j = 1; j + 1 < na; j++) m.tri(q, q + j, q + j + 1);
    }
  }
  static void seat(MB &m, vec3 h, Finish cloth) {  // h: where the hips go
    m.st = cloth;
    m.bbox({h.x - .22f, h.y - .22f, h.z - .22f}, {h.x + .27f, h.y - .05f, h.z + .22f});
    const mat4 k = m.X;
    m.X = k * mTrans(h + vec3{-.24f, .24f, 0}) * mQuat(qaxis({0, 0, 1}, .16f));
    m.box({0, 0, 0}, {.06f, .36f, .21f});
    m.box({.01f, .45f, 0}, {.045f, .09f, .12f});
    m.X = k;
  }
  static void wheel(MB &m, vec3 c, float r, float w) {
    m.st = S(0x17181a, M_RUBBER, .9f);
    m.cyl({c.x, c.y, c.z - w}, {c.x, c.y, c.z + w}, r, r, 20);
    m.st = S(0xb9bdc2, M_METAL, .35f, 0, .7f);
    m.cyl({c.x, c.y, c.z - w - .006f}, {c.x, c.y, c.z + w + .006f}, r * .5f, r * .5f, 14);
  }
  void heli() {
    Mesh o, p;
    MB m(&o), g(&p);
    const Finish f[4] = {S(0xffffff, M_CARPAINT, .16f), S(0x39474c, M_PANE, .04f, 0, .24f), S(0xe9ebec, M_CARPAINT, .18f), S(0x101214, M_RUBBER, .6f)};
    const std::vector<Sec> s = {{2.72f, .82f, 1.00f, .05f}, {2.52f, .60f, 1.26f, .44f},   {2.05f, .47f, 1.66f, .78f},   {1.35f, .42f, 2.06f, .98f},  {.50f, .42f, 2.24f, 1.05f},
                                {-.50f, .43f, 2.26f, 1.05f}, {-1.30f, .58f, 2.22f, .92f}, {-2.10f, 1.06f, 2.16f, .60f}, {-2.90f, 1.46f, 2.10f, .33f}, {-4.60f, 1.64f, 2.10f, .21f},
                                {-6.60f, 1.82f, 2.13f, .135f}, {-7.05f, 1.92f, 2.08f, .03f}};
    hull(m, g, s, 110, 40, .80f, f, [](float x, float a) {
      const float b = a > 180 ? 540 - a : 180 - a, side = a < 90 || a > 270 ? (a > 270 ? a - 360 : a) : 180 - a;  // side: degrees up from the waist, both sides alike
      (void)b;
      if (x < 2.36f && x > 1.12f && side > 9 && fabsf(a - 90) > 4) return 1;                                       // windscreen, a post down the middle
      if (x < 2.44f && x > 1.70f && side < -18 && side > -54) return 1;                                           // the chin windows, to see the ground
      if (x < 1.00f && x > -.18f && side > 2 && side < 52) return 1;                                              // doors
      if (x < -.34f && x > -1.12f && side > 6 && side < 48) return 1;
      if (x < -2.2f) return side > -20 ? 0 : 2;
      return side < -8 ? 2 : 0;
    });
    // doors, hinges, handles
    m.st = f[3];
    for (float z : {-1.f, 1.f}) {
      for (float x : {1.06f, -.26f}) {
        vec3 q = skin(s, x, z > 0 ? -.9f : PI + .9f, .8f);
        for (int i = 1; i <= 12; i++) {
          const float a = lerp(-.9f, .95f, i / 12.f);
          const vec3 n = skin(s, x, z > 0 ? a : PI - a, .8f);
          m.cyl(q, n, .007f, .007f, 4, false);
          q = n;
        }
      }
      m.box({-.12f, 1.12f, z * 1.055f}, {.07f, .014f, .012f});
    }
    // engine housing, mast, exhaust
    m.st = f[0];
    const Ring cowl[] = {{{1.05f, 2.20f, 0}, {0, .05f, 0}, {0, 0, .18f}, {1, 1, 1}, M_CARPAINT, .18f}, {{.70f, 2.32f, 0}, {0, .22f, 0}, {0, 0, .36f}, {1, 1, 1}, M_CARPAINT, .18f},
                         {{-.3f, 2.38f, 0}, {0, .32f, 0}, {0, 0, .46f}, {1, 1, 1}, M_CARPAINT, .18f}, {{-1.4f, 2.32f, 0}, {0, .28f, 0}, {0, 0, .40f}, {1, 1, 1}, M_CARPAINT, .18f},
                         {{-2.3f, 2.12f, 0}, {0, .10f, 0}, {0, 0, .20f}, {1, 1, 1}, M_CARPAINT, .18f}};
    m.loft(cowl, 5, 24, true, .85f);
    m.st = S(0x17191b, M_METAL, .7f);
    for (float z : {-1.f, 1.f}) {
      for (int i = 0; i < 5; i++) m.box({.28f - i * .10f, 2.44f, z * .42f}, {.032f, .085f, .035f});
      m.cyl({-1.55f, 2.38f, z * .22f}, {-2.15f, 2.52f, z * .34f}, .12f, .14f, 14);
    }
    m.st = S(0x2b2e32, M_METAL, .4f, 0, .7f);
    m.cyl({0, 2.62f, 0}, {0, 3.18f, 0}, .10f, .075f, 14);
    m.cyl({0, 2.86f, 0}, {0, 2.92f, 0}, .24f, .24f, 18);
    for (int i = 0; i < 4; i++) {
      const vec3 d = yawDir(i * PI / 2 + .4f);
      m.cyl(d * .21f + vec3{0, 2.9f, 0}, d * .17f + vec3{0, 3.12f, 0}, .014f, .014f, 6, false);
    }
    // tail
    m.st = f[0];
    wing(m, {-6.35f, 1.92f, 0}, {-7.10f, 3.25f, 0}, {-.95f, 0, 0}, {-.62f, 0, 0}, .13f);
    wing(m, {-6.45f, 1.95f, 0}, {-6.95f, 1.28f, 0}, {-.80f, 0, 0}, {-.42f, 0, 0}, .13f);
    for (float z : {-1.f, 1.f}) {
      wing(m, {-5.20f, 1.95f, 0}, {-5.28f, 1.95f, z * 1.25f}, {-.62f, 0, 0}, {-.46f, 0, 0}, .12f);
      wing(m, {-5.12f, 1.72f, z * 1.25f}, {-5.24f, 2.32f, z * 1.25f}, {-.60f, 0, 0}, {-.44f, 0, 0}, .10f);
    }
    m.st = S(0x2b2e32, M_METAL, .45f, 0, .6f);
    m.cyl({-6.98f, 2.62f, 0}, {-6.98f, 2.62f, .30f}, .06f, .05f, 10);
    m.tube({{-6.9f, 1.4f, 0}, {-7.25f, 1.14f, 0}, {-7.5f, 1.16f, 0}}, .018f, 6);
    // skids
    for (float z : {-1.f, 1.f}) {
      m.tube({{-1.75f, .05f, z * 1.16f}, {1.75f, .05f, z * 1.16f}, {2.15f, .13f, z * 1.16f}, {2.38f, .34f, z * 1.16f}}, .048f, 10);
      for (float x : {-.95f, 1.05f}) m.tube({{x, .06f, z * 1.16f}, {x, .30f, z * 1.02f}, {x, .50f, z * .62f}}, .036f, 8);
      m.box({.95f, .12f, z * 1.16f}, {.34f, .012f, .09f});
    }
    // inside
    m.st = S(0x25272a, M_PLAIN, .9f);
    m.bbox({-1.2f, .56f, -.86f}, {1.75f, .62f, .86f});
    m.bbox({-1.22f, .62f, -.84f}, {-1.14f, 2.0f, .84f});
    m.bbox({-1.1f, 2.10f, -.70f}, {.7f, 2.15f, .70f});
    const Finish cloth = S(0x3a3f46, M_CLOTH, .9f);
    for (float z : {-.42f, .42f}) seat(m, {1.12f, .98f, z}, cloth);
    m.st = cloth;
    m.bbox({-1.08f, .62f, -.8f}, {-.55f, .98f, .8f});
    m.bbox({-1.12f, .98f, -.8f}, {-.95f, 1.62f, .8f});
    m.st = S(0x16181a, M_PLAIN, .8f);
    m.bbox({1.72f, .62f, -.16f}, {2.12f, 1.05f, .16f});
    m.bbox({1.84f, 1.05f, -.62f}, {2.08f, 1.34f, .62f});
    m.bbox({1.76f, 1.34f, -.64f}, {2.12f, 1.37f, .64f});
    for (int i = 0; i < 7; i++) {
      const float z = -.39f + i * .13f, y = i & 1 ? 1.15f : 1.24f;
      m.st = S(0xd8dadc, M_GLOW, .4f, .35f);
      m.cyl({1.838f, y, z}, {1.832f, y, z}, .046f, .046f, 18);
      m.st = S(0x090a0b, M_PLAIN, .4f);
      m.cyl({1.834f, y, z}, {1.828f, y, z}, .041f, .041f, 18);
      m.st = S(0xffa040, M_GLOW, .4f, 1);
      const float a = i * 1.3f;
      m.cyl({1.826f, y, z}, {1.826f, y + .034f * cosf(a), z + .034f * sinf(a)}, .003f, .002f, 4);
    }
    m.st = S(0x7fc4ff, M_GLOW, .3f, .5f);
    m.box({1.836f, 1.19f, 0}, {.003f, .075f, .06f});
    m.st = S(0x2b2e32, M_METAL, .5f);
    for (float z : {-.42f, .42f}) {
      m.tube({{1.62f, .62f, z}, {1.58f, .95f, z}, {1.50f, 1.26f, z}}, .015f, 7);
      m.tube({{.95f, .70f, z - .29f}, {1.32f, 1.02f, z - .29f}}, .017f, 7);
      for (float y : {-.09f, .09f}) m.box({1.98f, .74f, z + y}, {.02f, .06f, .035f});
      m.st = S(0x101112, M_GRIP, .8f);
      m.cyl({1.51f, 1.22f, z}, {1.485f, 1.34f, z}, .021f, .023f, 10);
      m.cyl({1.26f, .97f, z - .29f}, {1.38f, 1.07f, z - .29f}, .022f, .022f, 10);
      m.st = S(0x2b2e32, M_METAL, .5f);
    }
    // lamps
    m.st = S(0xfff3dc, M_GLOW, .3f, 3);
    m.cyl({2.30f, .56f, 0}, {2.36f, .535f, 0}, .09f, .09f, 16);
    body[CK_HELI].upload(o), glass[CK_HELI].upload(p);
    for (int k = 0; k < 2; k++) {  // 0 standing or turning slowly, 1 at speed: hub only, the blades are a veil
      Mesh q;
      MB r(&q);
      r.st = S(0x2b2e32, M_METAL, .45f, 0, .6f);
      r.cyl({0, -.06f, 0}, {0, .08f, 0}, .17f, .13f, 18);
      for (int i = 0; i < 4; i++) {
        r.X = mQuat(qaxis({0, 1, 0}, i * PI / 2));
        r.st = S(0x2b2e32, M_METAL, .45f, 0, .6f);
        r.box({.38f, 0, 0}, {.26f, .035f, .055f});
        r.st = S(0x1a1c1f, M_PLAIN, .55f);
        wing(r, {.62f, .02f, -.05f}, {5.05f, -.10f * (1 - k), -.05f}, {0, 0, .30f}, {0, 0, .28f}, .10f, 8, 10);
        r.st = S(0xe2b21e, M_PLAIN, .5f);
        wing(r, {5.05f, -.10f * (1 - k), -.05f}, {5.30f, -.11f * (1 - k), -.04f}, {0, 0, .28f}, {0, 0, .22f}, .10f, 1, 10);
      }
      fan[k].upload(q);
    }
    Mesh t;
    MB r(&t);
    r.st = S(0x1a1c1f, M_PLAIN, .55f);
    for (int i = 0; i < 2; i++) r.box({0, (i ? 1 : -1) * .47f, 0}, {.075f, .44f, .012f});
    r.st = S(0xc8342a, M_PLAIN, .55f);
    for (int i = 0; i < 2; i++) r.box({0, (i ? 1 : -1) * .84f, 0}, {.076f, .07f, .013f});
    r.st = S(0x2b2e32, M_METAL, .45f, 0, .6f);
    r.cyl({0, 0, -.04f}, {0, 0, .05f}, .07f, .06f, 12);
    tail.upload(t);
    for (int k = 0; k < 2; k++) {  // what the eye makes of blades at full speed
      Mesh d;
      MB v(&d);
      v.st = S(0x1c1e20, M_PANE, .8f, 0, .05f);
      const float R = k ? .92f : 5.3f;
      const int n = k ? 28 : 64;
      for (int i = 0; i < n; i++) {
        const float a = TAU * i / n, b = TAU * (i + 1) / n;
        auto P = [&](float q, float r_) { return k ? vec3{cosf(q) * r_, sinf(q) * r_, 0} : vec3{cosf(q) * r_, 0, sinf(q) * r_}; };
        v.quad(P(a, R * .14f), P(b, R * .14f), P(b, R), P(a, R));
      }
      disc[k].upload(d);
    }
  }
  void plane() {
    Mesh o, p;
    MB m(&o), g(&p);
    const Finish f[4] = {S(0xf0f1f0, M_CARPAINT, .20f), S(0x39474c, M_PANE, .04f, 0, .22f), S(0xffffff, M_CARPAINT, .20f), S(0x101214, M_RUBBER, .6f)};
    const std::vector<Sec> s = {{2.32f, .86f, 1.32f, .26f}, {2.14f, .72f, 1.42f, .42f}, {1.50f, .60f, 1.52f, .54f}, {.98f, .56f, 1.62f, .58f},  {.46f, .54f, 2.12f, .61f}, {-.20f, .54f, 2.26f, .62f},
                                {-1.10f, .62f, 2.22f, .58f}, {-1.90f, .82f, 1.98f, .46f}, {-3.40f, 1.12f, 1.74f, .26f}, {-5.20f, 1.38f, 1.66f, .11f}, {-5.62f, 1.46f, 1.62f, .02f}};
    hull(m, g, s, 96, 40, .74f, f, [](float x, float a) {
      const float side = a < 90 || a > 270 ? (a > 270 ? a - 360 : a) : 180 - a;
      if (x < 1.00f && x > .42f && side > 10 && fabsf(a - 90) > 4) return 1;
      if (x < .30f && x > -.72f && side > 10 && side < 52) return 1;
      if (x < -.84f && x > -1.55f && side > 14 && side < 50) return 1;
      return side < 5 && side > -12 - (x < -1.5f ? 14 : 0) ? 2 : 0;
    });
    m.st = f[0];
    const float Y = 2.26f;
    for (float z : {-1.f, 1.f}) {
      wing(m, {.52f, Y, 0}, {.52f, Y + .05f, z * 2.9f}, {-1.60f, -.05f, 0}, {-1.60f, -.05f, 0}, .13f, 6, 24);
      wing(m, {.52f, Y + .05f, z * 2.9f}, {.36f, Y + .13f, z * 5.45f}, {-1.60f, -.05f, 0}, {-1.12f, -.02f, 0}, .12f, 6, 24);
      m.st = f[2];
      wing(m, {.37f, Y + .13f, z * 5.40f}, {.30f, Y + .16f, z * 5.62f}, {-1.14f, -.02f, 0}, {-.86f, 0, 0}, .11f, 2, 18);
      m.st = f[3];
      m.cyl({-.86f, Y - .02f, z * 3.0f}, {-.62f, Y + .06f, z * 5.3f}, .008f, .008f, 4, false);
      m.cyl({-.84f, Y - .04f, z * .75f}, {-.84f, Y - .02f, z * 2.9f}, .008f, .008f, 4, false);
      m.st = f[0];
      wing(m, {.22f, .78f, z * .58f}, {.12f, Y - .02f, z * 2.72f}, {-.17f, 0, 0}, {-.17f, 0, 0}, .30f, 3, 12);
      wing(m, {-4.62f, 1.56f, 0}, {-4.86f, 1.56f, z * 1.72f}, {-1.02f, 0, 0}, {-.66f, 0, 0}, .10f, 4, 16);
      wing(m, {-.22f, .62f, z * .45f}, {-.34f, .24f, z * 1.18f}, {-.20f, 0, 0}, {-.13f, 0, 0}, .28f, 2, 10);
      wheel(m, {-.40f, .22f, z * 1.27f}, .22f, .075f);
      m.st = f[2];
      m.ball({-.40f, .29f, z * 1.27f}, {.36f, .17f, .125f}, 14, 8);
    }
    m.st = f[0];
    wing(m, {-4.05f, 1.62f, 0}, {-5.18f, 3.06f, 0}, {-1.60f, 0, 0}, {-.72f, 0, 0}, .09f, 5, 18);
    m.st = f[2];
    wing(m, {-5.02f, 2.86f, 0}, {-5.24f, 3.12f, 0}, {-.86f, 0, 0}, {-.64f, 0, 0}, .092f, 1, 18);
    wheel(m, {1.72f, .19f, 0}, .19f, .065f);
    m.st = S(0xb9bdc2, M_METAL, .35f, 0, .7f);
    m.cyl({1.70f, .70f, 0}, {1.72f, .22f, .09f}, .035f, .025f, 8);
    m.st = S(0x101112, M_METAL, .7f);
    for (float z : {-.24f, .24f}) m.box({2.24f, 1.18f, z}, {.05f, .09f, .11f});
    m.tube({{1.6f, .62f, .2f}, {1.45f, .46f, .2f}}, .035f, 8);
    m.st = S(0xb9bdc2, M_METAL, .3f, 0, .8f);
    m.st = S(0x25272a, M_PLAIN, .9f);
    m.bbox({-1.4f, .66f, -.5f}, {1.0f, .70f, .5f});
    m.bbox({.66f, 1.14f, -.52f}, {.98f, 1.54f, .52f});
    const Finish cloth = S(0x5a4632, M_CLOTH, .85f);
    for (float z : {-.27f, .27f}) seat(m, {.02f, 1.02f, z}, cloth), seat(m, {-.92f, 1.05f, z}, cloth);
    for (int i = 0; i < 8; i++) {
      const float z = -.42f + (i % 4) * .15f, y = i < 4 ? 1.44f : 1.29f, a = i * 1.7f;
      m.st = S(0xd8dadc, M_GLOW, .4f, .3f);
      m.cyl({.658f, y, z}, {.653f, y, z}, .058f, .058f, 18);
      m.st = S(0x090a0b, M_PLAIN, .4f);
      m.cyl({.655f, y, z}, {.650f, y, z}, .053f, .053f, 18);
      m.st = S(0xffffff, M_GLOW, .4f, .8f);
      m.cyl({.648f, y, z}, {.648f, y + .043f * cosf(a), z + .043f * sinf(a)}, .003f, .002f, 4);
    }
    m.st = S(0x151617, M_GRIP, .7f);
    for (float z : {-.27f, .27f}) {
      m.cyl({.66f, 1.33f, z}, {.47f, 1.33f, z}, .014f, .014f, 8);
      m.tube({{.47f, 1.42f, z - .15f}, {.47f, 1.33f, z - .13f}, {.47f, 1.32f, z + .13f}, {.47f, 1.42f, z + .15f}}, .014f, 8);
    }
    m.st = S(0xff2a1c, M_GLOW, .3f, 2);
    m.ball({.32f, Y + .16f, -5.66f}, {.06f, .03f, .03f}, 8, 5);
    m.st = S(0x20ff60, M_GLOW, .3f, 2);
    m.ball({.32f, Y + .16f, 5.66f}, {.06f, .03f, .03f}, 8, 5);
    body[CK_PLANE].upload(o), glass[CK_PLANE].upload(p);
    Mesh q;
    MB r(&q);
    r.st = S(0xf0f1f0, M_CARPAINT, .2f);
    r.ball({.06f, 0, 0}, {.26f, .15f, .15f}, 18, 10);
    r.st = S(0x1a1c1f, M_PLAIN, .5f);
    for (int i = 0; i < 2; i++) {
      const float e = i ? 1.f : -1.f;
      r.st = S(0x1a1c1f, M_PLAIN, .5f);
      wing(r, {.03f, e * .10f, -.06f}, {.0f, e * .84f, -.05f}, {-.05f, 0, .13f}, {-.02f, 0, .11f}, .12f, 5, 10);
      r.st = S(0xe2b21e, M_PLAIN, .5f);
      wing(r, {.0f, e * .84f, -.05f}, {.0f, e * .94f, -.04f}, {-.02f, 0, .11f}, {-.01f, 0, .08f}, .12f, 1, 10);
    }
    prop.upload(q);
    Mesh d;
    MB v(&d);
    v.st = S(0x1c1e20, M_PANE, .8f, 0, .05f);
    for (int i = 0; i < 32; i++) {
      const float a = TAU * i / 32, b = TAU * (i + 1) / 32;
      v.quad({0, cosf(a) * .16f, sinf(a) * .16f}, {0, cosf(b) * .16f, sinf(b) * .16f}, {0, cosf(b) * .94f, sinf(b) * .94f}, {0, cosf(a) * .94f, sinf(a) * .94f});
    }
    blur.upload(d);
  }
  // The shape of a planing hull. s: 0 stern .. 1 bow, e: 0 keel, 1 chine, 2 gunwale
  static vec3 planing(float L, float B, float H, float s, int e, float z) {
    const float f = powf(s, 3.f), w = B * .5f * sqrtf(std::max(0.f, 1 - powf(s, 3.4f)));
    const float x = L * (s - .5f) + (e == 2 ? L * .035f * f : 0);
    return e == 0 ? vec3{x - L * .06f * f, H * .62f * powf(s, 5.f), 0} : e == 1 ? vec3{x, H * (.26f + .44f * powf(s, 3.f)), z * w * .88f} : vec3{x, H * (1 + .22f * s * s), z * std::max(.02f, w)};
  }
  static void bottom(MB &m, float L, float B, float H, Finish under, Finish side, Finish stripe) {
    const int n = 26;
    for (float z : {-1.f, 1.f})
      for (int i = 0; i < n; i++) {
        const float a = (float)i / n, b = (float)(i + 1) / n;
        auto face = [&](vec3 p, vec3 q, vec3 r, vec3 t) { z > 0 ? m.quad(p, q, r, t) : m.quad(t, r, q, p); };
        const vec3 k0 = planing(L, B, H, a, 0, z), k1 = planing(L, B, H, b, 0, z), c0 = planing(L, B, H, a, 1, z), c1 = planing(L, B, H, b, 1, z), g0 = planing(L, B, H, a, 2, z),
                   g1 = planing(L, B, H, b, 2, z);
        m.st = under;
        face(k0, k1, c1, c0);
        const vec3 s0 = lerp(c0, g0, .46f), s1 = lerp(c1, g1, .46f), t0 = lerp(c0, g0, .66f), t1 = lerp(c1, g1, .66f);
        m.st = side;
        face(c0, c1, s1, s0), face(t0, t1, g1, g0);
        m.st = stripe;
        face(s0, s1, t1, t0);
        m.st = S(0x17181a, M_RUBBER, .7f);
        m.cyl(g0, g1, .028f, .028f, 6, false);
      }
    m.st = side;
    const vec3 k = planing(L, B, H, 0, 0, 1), c = planing(L, B, H, 0, 1, 1), g = planing(L, B, H, 0, 2, 1);
    m.quad({c.x, c.y, -c.z}, {c.x, c.y, c.z}, {g.x, g.y, g.z}, {g.x, g.y, -g.z});
    m.st = under;
    m.quad({c.x, c.y, c.z}, {c.x, c.y, -c.z}, k, k);
  }
  void boat() {
    Mesh o, p;
    MB m(&o), g(&p);
    const float L = 7.1f, B = 2.44f, H = 1.18f, F = .44f;
    const Finish white = S(0xf3f3ee, M_CARPAINT, .22f), paint = S(0xffffff, M_CARPAINT, .16f), deck = S(0xb99a6c, M_WOOD, .55f), vinyl = S(0xe9e4d8, M_PLAIN, .55f);
    bottom(m, L, B, H, S(0x1b2a3a, M_PLAIN, .5f), white, paint);
    auto G = [&](float s, float z) { return planing(L, B, H, s, 2, z); };
    const int n = 26;
    for (int i = 0; i < n; i++) {
      const float a = (float)i / n, b = (float)(i + 1) / n;
      const bool fore = a > .60f;
      for (float z : {-1.f, 1.f}) {
        vec3 g0 = G(a, z), g1 = G(b, z), i0 = g0 - vec3{0, 0, z * std::min(.20f, fabsf(g0.z))}, i1 = g1 - vec3{0, 0, z * std::min(.20f, fabsf(g1.z))};
        m.st = white;
        z > 0 ? m.quad(g0, g1, i1, i0) : m.quad(i0, i1, g1, g0);
        if (fore) {
          vec3 m0{i0.x, i0.y + .05f, 0}, m1{i1.x, i1.y + .05f, 0};
          z > 0 ? m.quad(i0, i1, m1, m0) : m.quad(m0, m1, i1, i0);
        } else {
          const vec3 f0{i0.x, F, i0.z * .96f}, f1{i1.x, F, i1.z * .96f};
          m.st = vinyl;
          z > 0 ? m.quad(i0, i1, f1, f0) : m.quad(f0, f1, i1, i0);
          m.st = deck;
          z > 0 ? m.quad(f0, f1, {f1.x, F, 0}, {f0.x, F, 0}) : m.quad({f0.x, F, 0}, {f1.x, F, 0}, f1, f0);
        }
      }
    }
    const vec3 bh = G(.605f, 1);
    m.st = white;
    m.bbox({bh.x - .05f, F, -bh.z + .15f}, {bh.x, bh.y + .04f, bh.z - .15f});
    m.bbox({-L * .5f, F, -1.02f}, {-L * .5f + .14f, H, 1.02f});
    // console, wheel and screen
    m.st = white;
    m.bbox({.05f, F, -.52f}, {.62f, 1.36f, .72f}, 4);
    m.st = S(0x1a1c1f, M_PLAIN, .5f);
    m.bbox({.04f, 1.36f, -.50f}, {.56f, 1.40f, .70f});
    for (int i = 0; i < 4; i++) {
      m.st = S(0x0b0c0d, M_PLAIN, .25f);
      m.cyl({.045f, 1.24f, .02f + i * .16f}, {.036f, 1.24f, .02f + i * .16f}, .058f, .058f, 18);
      m.st = S(0x8fd0ff, M_GLOW, .4f, .9f);
      m.cyl({.034f, 1.24f, .02f + i * .16f}, {.034f, 1.24f + .04f * cosf(i * 2.f), .02f + i * .16f + .04f * sinf(i * 2.f)}, .003f, .002f, 4);
    }
    m.st = S(0x2b2e32, M_METAL, .35f, 0, .8f);
    for (int i = 0; i < 20; i++) {
      const float a = TAU * i / 20, b = TAU * (i + 1) / 20;
      auto P = [](float q) { return vec3{-.10f - .06f * cosf(q), 1.30f + .175f * cosf(q), .34f + .185f * sinf(q)}; };
      m.cyl(P(a), P(b), .016f, .016f, 7, false);
      if (i % 7 == 0) m.cyl({-.06f, 1.28f, .34f}, P(a), .010f, .010f, 5, false);
    }
    m.cyl({.05f, 1.24f, .34f}, {-.07f, 1.29f, .34f}, .022f, .022f, 8);
    g.st = S(0x39474c, M_PANE, .04f, 0, .20f);
    g.quad({.60f, 1.38f, .72f}, {.60f, 1.38f, -.52f}, {.34f, 1.86f, -.46f}, {.34f, 1.86f, .66f});
    for (float z : {-.52f, .72f}) g.quad({.60f, 1.38f, z}, {.14f, 1.38f, z}, {.20f, 1.70f, z * .97f}, {.34f, 1.86f, z * .92f});
    m.tube({{.14f, 1.38f, -.53f}, {.34f, 1.88f, -.47f}, {.34f, 1.88f, .67f}, {.14f, 1.38f, .73f}}, .016f, 7);
    for (float z : {-.36f, .34f}) {
      m.st = S(0x2b2e32, M_METAL, .35f, 0, .8f);
      m.cyl({-.6f, F, z}, {-.6f, .98f, z}, .05f, .05f, 10);
      seat(m, {-.55f, 1.18f, z}, vinyl);
    }
    m.st = vinyl;
    m.bbox({-2.95f, F, -.95f}, {-2.35f, .86f, .95f}, 0);
    m.bbox({-3.10f, .86f, -.95f}, {-2.92f, 1.24f, .95f}, 0);
    // rails, cleats, outboard
    m.st = S(0xc4c9cd, M_METAL, .22f, 0, .9f);
    for (float z : {-1.f, 1.f}) {
      std::vector<vec3> r;
      for (int i = 0; i <= 9; i++) {
        const float s = lerp(.62f, .985f, i / 9.f);
        r.push_back(G(s, z) + vec3{0, .30f * smooth(0, .12f, (s - .62f)), -z * .07f});
        if (i % 3 == 2) m.cyl(G(s, z) - vec3{0, 0, z * .07f}, r.back(), .012f, .012f, 6, false);
      }
      m.tube(r, .014f, 7);
      for (float s : {.08f, .50f, .80f}) m.box(G(s, z) + vec3{0, .035f, -z * .10f}, {.085f, .012f, .016f});
    }
    m.st = S(0x202327, M_CARPAINT, .22f);
    const Ring cow[] = {{{-3.34f, 1.62f, 0}, {0, .10f, 0}, {0, 0, .12f}, {.13f, .14f, .15f}, M_CARPAINT, .22f}, {{-3.46f, 1.52f, 0}, {0, .30f, 0}, {0, 0, .22f}, {.13f, .14f, .15f}, M_CARPAINT, .22f},
                        {{-3.80f, 1.48f, 0}, {0, .34f, 0}, {0, 0, .25f}, {.13f, .14f, .15f}, M_CARPAINT, .22f}, {{-4.16f, 1.44f, 0}, {0, .28f, 0}, {0, 0, .20f}, {.13f, .14f, .15f}, M_CARPAINT, .22f},
                        {{-4.24f, 1.44f, 0}, {0, .12f, 0}, {0, 0, .10f}, {.13f, .14f, .15f}, M_CARPAINT, .22f}};
    m.loft(cow, 5, 22, true, .8f);
    wing(m, {-3.62f, 1.22f, 0}, {-3.78f, .02f, 0}, {-.36f, 0, 0}, {-.30f, 0, 0}, .34f, 4, 14);
    wing(m, {-3.80f, .04f, 0}, {-3.90f, -.42f, 0}, {-.26f, 0, 0}, {-.14f, 0, 0}, .26f, 2, 12);
    m.st = S(0xc4c9cd, M_METAL, .3f, 0, .8f);
    m.cyl({-3.72f, -.12f, 0}, {-4.14f, -.12f, 0}, .06f, .05f, 12);
    m.box({-3.42f, .98f, 0}, {.10f, .18f, .11f});
    body[CK_BOAT].upload(o), glass[CK_BOAT].upload(p);
  }
  void jetski() {
    Mesh o;
    MB m(&o);
    const Finish white = S(0xf3f3ee, M_CARPAINT, .2f), paint = S(0xffffff, M_CARPAINT, .14f), black = S(0x16181a, M_PLAIN, .55f);
    bottom(m, 3.15f, 1.16f, .62f, S(0x15171a, M_PLAIN, .5f), white, paint);
    auto G = [&](float s, float z) { return planing(3.15f, 1.16f, .62f, s, 2, z); };
    for (int i = 0; i < 20; i++)
      for (float z : {-1.f, 1.f}) {
        const float a = i / 20.f, b = (i + 1) / 20.f;
        const vec3 g0 = G(a, z), g1 = G(b, z);
        const float d = .10f * smooth(.02f, .10f, a) * smooth(.66f, .56f, a), e = .10f * smooth(.02f, .10f, b) * smooth(.66f, .56f, b);
        m.st = a < .60f ? black : white;
        const vec3 q0{g0.x, g0.y - d, g0.z * .90f}, q1{g1.x, g1.y - e, g1.z * .90f}, c0{g0.x, g0.y - d + .02f, 0}, c1{g1.x, g1.y - e + .02f, 0};
        z > 0 ? (m.quad(g0, g1, q1, q0), m.quad(q0, q1, c1, c0)) : (m.quad(q0, q1, g1, g0), m.quad(c0, c1, q1, q0));
      }
    auto R_ = [](float x, float y, float h, float w, vec3 c, Mat k, float r) { return Ring{{x, y, 0}, {0, h, 0}, {0, 0, w}, c, k, r}; };
    const vec3 W{1, 1, 1}, K = rgb(0x1a1c1f);
    const Ring hood[] = {R_(1.52f, .74f, .03f, .05f, W, M_CARPAINT, .15f), R_(1.25f, .80f, .14f, .26f, W, M_CARPAINT, .15f), R_(.85f, .88f, .24f, .36f, W, M_CARPAINT, .15f),
                         R_(.48f, .92f, .27f, .32f, W, M_CARPAINT, .15f), R_(.26f, .86f, .24f, .24f, W, M_CARPAINT, .15f)};
    m.loft(hood, 5, 22, true, .85f);
    const Ring sit[] = {R_(.34f, .76f, .16f, .17f, K, M_PLAIN, .6f), R_(.0f, .76f, .18f, .19f, K, M_PLAIN, .6f), R_(-.45f, .76f, .19f, .21f, K, M_PLAIN, .6f),
                        R_(-.75f, .80f, .22f, .20f, K, M_PLAIN, .6f), R_(-1.25f, .80f, .20f, .18f, K, M_PLAIN, .6f), R_(-1.36f, .78f, .10f, .10f, K, M_PLAIN, .6f)};
    m.loft(sit, 6, 20, true, .8f);
    m.st = paint;
    m.bbox({-1.30f, .56f, -.24f}, {.30f, .68f, .24f}, 0);
    m.st = S(0x2b2e32, M_METAL, .4f, 0, .6f);
    m.cyl({.62f, 1.08f, 0}, {.40f, 1.26f, 0}, .05f, .04f, 10);
    m.tube({{.26f, 1.27f, -.38f}, {.38f, 1.27f, -.14f}, {.38f, 1.27f, .14f}, {.26f, 1.27f, .38f}}, .017f, 8);
    m.st = S(0x101112, M_GRIP, .85f);
    for (float z : {-1.f, 1.f}) m.cyl({.31f, 1.27f, z * .28f}, {.255f, 1.27f, z * .40f}, .023f, .023f, 10);
    m.st = S(0x8fd0ff, M_GLOW, .3f, .6f);
    m.box({.52f, 1.19f, 0}, {.05f, .004f, .09f});
    for (float z : {-1.f, 1.f}) {
      m.st = black;
      m.cyl({.86f, 1.02f, z * .36f}, {.80f, 1.12f, z * .52f}, .014f, .014f, 6, false);
      m.ball({.80f, 1.14f, z * .54f}, {.03f, .055f, .08f}, 10, 6);
    }
    m.st = S(0x2b2e32, M_METAL, .4f, 0, .6f);
    m.cyl({-1.50f, .22f, 0}, {-1.68f, .22f, 0}, .10f, .08f, 14);
    body[CK_JETSKI].upload(o);
  }
  void jet() {
    Mesh o, p;
    MB m(&o), g(&p);
    const Finish f[4] = {S(0xffffff, M_CARPAINT, .55f), S(0x39474c, M_PANE, .04f, 0, .22f), S(0x59636a, M_METAL, .55f), S(0x101214, M_RUBBER, .6f)};
    const std::vector<Sec> s = {{8.4f, 1.92f, 1.98f, .02f}, {7.2f, 1.72f, 2.16f, .22f}, {5.8f, 1.50f, 2.48f, .42f}, {4.9f, 1.35f, 3.00f, .52f}, {4.0f, 1.25f, 3.22f, .60f}, {2.9f, 1.20f, 3.02f, .68f},
                                {1.4f, 1.15f, 2.85f, .80f}, {-1.f, 1.15f, 2.80f, .86f}, {-4.f, 1.35f, 2.75f, .72f}, {-6.2f, 1.55f, 2.55f, .50f}, {-6.6f, 1.62f, 2.48f, .44f}};
    hull(m, g, s, 120, 40, .86f, f, [](float x, float a) {
      const float side = a < 90 || a > 270 ? (a > 270 ? a - 360 : a) : 180 - a;
      if (x < 5.45f && x > 2.75f && side > 10 && fabsf(x - 4.75f) > .05f) return 1;
      return x > 7.1f || x < -6.1f ? 2 : 0;
    });
    for (float z : {-1.f, 1.f}) {
      m.st = f[0];
      wing(m, {2.6f, 1.98f, z * .6f}, {-1.6f, 1.92f, z * 5.4f}, {-5.6f, 0, 0}, {-1.7f, 0, 0}, .045f, 8, 20);
      wing(m, {-4.3f, 2.02f, z * .5f}, {-6.0f, 2.02f, z * 2.9f}, {-2.5f, 0, 0}, {-1.1f, 0, 0}, .05f, 4, 16);
      wing(m, {-3.4f, 2.45f, z * .62f}, {-5.6f, 4.9f, z * 1.25f}, {-2.7f, 0, 0}, {-1.1f, 0, 0}, .05f, 5, 16);
      m.box({.9f, 1.72f, z * .98f}, {2.3f, .46f, .30f});
      m.st = f[3];
      m.box({3.19f, 1.72f, z * .98f}, {.02f, .38f, .24f});  // the mouth of the intake
      m.st = S(0xd8d6ce, M_METAL, .5f);
      m.cyl({-3.6f, 1.72f, z * 3.4f}, {-.6f, 1.72f, z * 3.4f}, .10f, .09f, 10);
      m.cyl({-.6f, 1.72f, z * 3.4f}, {-.2f, 1.72f, z * 3.4f}, .09f, .01f, 10);
      m.st = S(0xb9bdc2, M_METAL, .35f, 0, .7f);
      m.cyl({-1.4f, 1.4f, z * .7f}, {-1.4f, .36f, z * 1.05f}, .07f, .05f, 8);
      wheel(m, {-1.4f, .36f, z * 1.15f}, .36f, .12f);
    }
    m.st = S(0xb9bdc2, M_METAL, .35f, 0, .7f);
    m.cyl({5.0f, 1.5f, 0}, {5.0f, .28f, .10f}, .06f, .045f, 8);
    wheel(m, {5.0f, .26f, 0}, .26f, .09f);
    m.st = f[3];
    m.cyl({-6.55f, 2.05f, 0}, {-7.0f, 2.05f, 0}, .43f, .34f, 24, false);
    m.cyl({-6.62f, 2.05f, 0}, {-6.60f, 2.05f, 0}, .42f, .42f, 24);
    m.st = S(0x17191b, M_PLAIN, .8f);  // the cockpit: floor, panel, screens, stick and throttle
    m.bbox({2.9f, 1.50f, -.40f}, {5.0f, 1.56f, .40f});
    m.bbox({4.62f, 1.9f, -.36f}, {4.9f, 2.50f, .36f});
    seat(m, {3.70f, 1.85f, 0}, S(0x3a4032, M_CLOTH, .85f));
    for (float z : {-.20f, 0.f, .20f}) {
      m.st = S(z == 0 ? 0x2c8a4a : 0x2a6a86, M_GLOW, .4f, .12f);
      m.bbox({4.612f, 2.18f, z - .08f}, {4.618f, 2.34f, z + .08f});
    }
    m.st = S(0x151617, M_GRIP, .7f);
    m.cyl({4.22f, 1.56f, 0}, {4.16f, 2.16f, 0}, .016f, .016f, 8);
    m.cyl({4.10f, 2.02f, -.34f}, {4.10f, 2.14f, -.34f}, .018f, .018f, 8);
    body[CK_JET].upload(o), glass[CK_JET].upload(p);
  }
  void init() {
    if (!body[0].n) jetski(), boat(), heli(), plane(), jet();
  }
  void draw(MB &b, const CraftS &c, const mat4 &world, vec3 tint, vec3 eye, bool own, float t) {
    const float L = len(c.p - eye);
    if (L > (c.kind >= CK_HELI ? 1500.f : 700.f)) return;
    init();
    static_assert(CK_JETSKI == 0 && CK_BOAT == 1 && CK_HELI == 2 && CK_PLANE == 3 && CK_JET == 4 && CK_N == 5);
    static_assert(CF_ON == 1 && CF_WRECK == 2 && CF_COP == 16);
    using Matrix = gridlock_CraftDrawMatrix;
    static_assert(sizeof(Matrix) == sizeof(mat4) && alignof(Matrix) == alignof(mat4) && offsetof(mat4, m) == 0);
    static_assert(offsetof(Matrix, front) == 0 && offsetof(Matrix, up) == 16 &&
                  offsetof(Matrix, right) == 32 && offsetof(Matrix, origin) == 48);
    const gridlock_CraftDrawFrame frame{__builtin_bit_cast(Matrix, world), {eye.x, eye.y, eye.z}, {tint.x, tint.y, tint.z},
                                        CRAFT[c.kind].cy, c.spin, c.rotor, t, gEnv.night(), c.kind, c.flags, own};
    gridlock_CraftDrawPlan plan{};
    bloodCall<grid_craft_display>(&plan, &frame);
    const auto X = __builtin_bit_cast(mat4, plan.hull);
    R.inst(&body[c.kind], X, {plan.tint.x, plan.tint.y, plan.tint.z, 1});
    if (glass[c.kind].n && plan.glass) R.inst(&glass[c.kind], X);
    const GpuMesh *attachments[] = {&fan[1], &disc[0], &disc[1], &tail, &prop, &blur};
    for (uint64_t i = 0; i < plan.part_count; ++i) {
      const auto &p = plan.parts[i];
      R.inst(attachments[p.mesh], __builtin_bit_cast(mat4, p.model));
    }
    auto vec = [](gridlock_DynamicsVec v) -> vec3 { return {v.x, v.y, v.z}; };
    uint64_t next = 0;
    auto emit = [&](uint64_t stop) {
      while (next < stop) {
        const auto &g = plan.beacons[next++];
        const vec3 p = vec(g.centre), s = vec(g.side), u = vec(g.up);
        b.st = S(vec(g.colour), M_GLOW, .5f, 3);
        b.quad(p - u, p + s, p + u, p - s);
      }
    };
    for (uint64_t i = 0; i < plan.light_count; ++i) {
      const auto &l = plan.lights[i];
      emit(l.after);
      R.light(vec(l.position), vec(l.colour), l.radius, vec(l.direction), l.cone);
    }
    emit(plan.beacon_count);
  }
};
static CraftArt craftArt;

// ---- how they move -----------------------------------------------------------
struct Crafts {
  Craft c[CRAFT_N];
  int mine = -1;
  Rng r{4471};
  struct Boom {
    vec3 p;
    float power;
  };
  std::vector<Boom> booms;  // for the player's step to set off: explosions belong to him
  float kick = 0, bash = 0;  // a blow felt by whoever sits in it, and what it does to him
  void init() {
    static const struct {
      int kind;
      vec3 p;
      float yaw;
      unsigned col;
    } AT[CRAFT_N] = {
        {CK_BOAT, {-590, WATER_Y, -230.2f}, PI, 0x123a78},      {CK_JETSKI, {-576, WATER_Y, -231}, 0, 0xb01c0c},       {CK_JETSKI, {-562.5f, WATER_Y, 925}, PI, 0x0c7a48},
        {CK_BOAT, {-535, WATER_Y, 924.2f}, PI, 0x9c1414},       {CK_BOAT, {-1196, WATER_Y, -394.2f}, 0, 0xe0a21c},     {CK_JETSKI, {-1207, WATER_Y, -395}, 0, 0x2b2e8a},
        {CK_HELI, {-525, CURB, 948}, -.6f, 0x1f4a8a},           {CK_HELI, {-548, CURB, 948}, 2.6f, 0xb4231f},          {CK_HELI, {-1120, NJ_LOW, 120}, .6f, 0xe0e0dc},
        {CK_PLANE, {-1130, NJ_LOW, -190}, 0, 0xa81616},          {CK_PLANE, {-1130, NJ_LOW, -150}, .3f, 0x123a78},       {CK_PLANE, {-1168, NJ_LOW, -110}, 0, 0xe0a21c},
        {CK_JETSKI, {-1126, WATER_Y, 443}, 0, 0xd0480c},      // on the flight deck of the carrier (Kit::carrier)
        {CK_HELI, {-513.7f, 15, 36.5f}, 2.2f, 0x6a7a5a},        {CK_JET, {-508.f, 15, 57}, 2.74f, 0x8f999e},        {CK_JET, {-616.4f, 15, 30.4f}, .54f, 0x8f999e},
        {CK_JET, {-595, 15, 29.4f}, .54f, 0x7c868c},            {CK_JET, {-573.6f, 15, 29.4f}, .54f, 0xb8bec0},        {CK_JET, {-552.2f, 15, 57}, 2.74f, 0xb8bec0},
        {CK_JET, {-532.9f, 15, 57}, 2.74f, 0xb8bec0},
        // at the foot of the pier, and on the apron of the airfield
        {CK_JET, {-468, CURB, -34}, .8f, 0xb8bec0},             {CK_HELI, {-468, CURB, -16}, 2.4f, 0x5a6a4c},           {CK_JET, {-1128, NJ_LOW, -60}, .5f, 0xb8bec0},
        {CK_JET, {-1128, NJ_LOW, -84}, .5f, 0x8f999e},
        {CK_PLANE, {-1, -1, -1}, 0, 0},                        {CK_PLANE, {-1, -1, -1}, 0, 0}};
    for (int i = 0; i < CRAFT_N; i++)
      if (AT[i].p.x == -1) c[i] = Craft();
      else put(i, AT[i].kind, AT[i].p, AT[i].yaw, rgb(AT[i].col));
    mine = -1;
  }
  void put(int i, int kind, vec3 ground, float yaw, vec3 tint) {
    Craft &k = c[i];
    k = Craft();
    k.kind = kind, k.tint = tint, k.yaw0 = yaw;
    k.home = k.p = ground + vec3{0, k.floats() ? .05f : CRAFT[kind].cy, 0};
    k.q = qaxis({0, 1, 0}, -yaw);
  }
  void reset(int i) { put(i, c[i].kind, c[i].home - vec3{0, c[i].floats() ? .05f : c[i].s().cy, 0}, c[i].yaw0, c[i].tint); }
  static gridlock_CraftCandidate queryPose(const Craft &k, int slot) {
    static_assert(CK_JETSKI == 0 && CK_BOAT == 1 && CK_HELI == 2 && CK_PLANE == 3 && CK_JET == 4 && CK_N == 5);
    const auto &s = k.s();
    return {{k.p.x, k.p.y, k.p.z}, {k.q.x, k.q.y, k.q.z, k.q.w},
            {s.half.x, s.half.y, s.half.z}, s.cy, k.kind, slot};
  }
  // The one he could climb into from p.
  int near_(vec3 p) const {
    gridlock_CraftCandidate rows[CRAFT_N];
    int count = 0;
    for (int i = 0; i < CRAFT_N; i++) {
      const Craft &k = c[i];
      if (k.kind < 0 || k.wreck || len(k.p - p) > 12 || len(k.v) > 4.5f) continue;
      rows[count++] = queryPose(k, i);
    }
    if (!count) return -1;
    const gridlock_DynamicsVec at{p.x, p.y, p.z};
    return bloodCall<grid_craft_near>(rows, count, &at);
  }
  // Where a shot meets one of them: keep wrecks and preserve slot order.
  float ray(vec3 o, vec3 d, float best, int *who, int skip = -1) const {
    gridlock_CraftCandidate rows[CRAFT_N];
    int count = 0;
    for (int i = 0; i < CRAFT_N; i++) {
      const Craft &k = c[i];
      if (k.kind < 0 || i == skip || len(cross(k.p - o, d)) > 8) continue;
      rows[count++] = queryPose(k, i);
    }
    if (!count) return best;
    const gridlock_DynamicsVec at{o.x, o.y, o.z}, dir{d.x, d.y, d.z};
    const auto hit = bloodCall<grid_craft_ray>(rows, count, &at, &dir, best);
    if (hit.id >= 0) *who = hit.id;
    return hit.value;
  }
  void hurt(int i, float a) {
    Craft &k = c[i];
    if (k.wreck) return;
    k.hp -= a;
    k.still = 0;
  }
  void burst(int i) {
    Craft &k = c[i];
    if (k.wreck) return;
    k.wreck = true, k.on = false, k.hp = 0, k.away = 0;
    k.v += vec3{0, 3.5f, 0};
    k.w += r.dir() * 1.6f;
    booms.push_back({k.p, k.kind == CK_JETSKI ? .7f : 1.f});
  }
  void hit(int i, vec3 at, vec3 n, float speed) {  // the body met something at this speed
    Craft &k = c[i];
    const float hard = k.kind == CK_BOAT ? 7.f : k.kind == CK_JETSKI ? 9.f : 5.f;
    if (speed > 1.2f && k.noise <= 0) noiseAt(speed > 6 ? SX_CRASH : SX_THUD, at, std::min(1.f, .12f * speed), r.r(.85f, 1.1f)), k.noise = .22f;
    if (i == mine) kick = std::max(kick, sat(speed * .07f));
    if (speed <= hard) return;
    fx.burst(at, n * 2.f + vec3{0, 1, 0}, 12, 3.5f, {8, 5, 2}, 1, .012f, Fx::SPARK, 9.8f, .6f);
    hurt(i, (speed - hard) * (k.floats() ? .030f : .058f));
    if (i == mine) bash += (speed - hard) * .045f;
  }
  void step(int i, float dt) {
    Craft &k = c[i];
    const CraftSpec &s = k.s();
    k.noise -= dt;
    const vec3 F = k.X(), U = k.Y(), Rt = k.Z(), up{0, 1, 0};
    const vec3 I = (s.half * s.half) * .42f + vec3{.25f, .25f, .25f}, J{1 / (I.y + I.z), 1 / (I.x + I.z), 1 / (I.x + I.y)};
    vec3 a{0, -9.81f, 0}, al{0, 0, 0};
    auto spin = [&](vec3 t) {  // a torque, through the inertia of the body, to an angular acceleration
      return F * (dot(t, F) * J.x) + U * (dot(t, U) * J.y) + Rt * (dot(t, Rt) * J.z);
    };
    auto velAt = [&](vec3 x) { return k.v + cross(k.w, x - k.p); };
    const bool alive = k.on && !k.wreck && k.hp > 0;
    const float sp = dot(k.v, F), side = dot(k.v, Rt), pitch = asinf(clampf(F.y, -1, 1)), roll = asinf(clampf(-Rt.y, -1, 1));
    const float wy = waterY(k.p.x, k.p.z);
    // ---- water ----
    static_assert(CK_JETSKI == 0 && CK_BOAT == 1 && CK_HELI == 2 && CK_PLANE == 3 && CK_JET == 4 && CK_N == 5);
    auto craftVec = [](vec3 v) -> gridlock_CraftVec { return {v.x, v.y, v.z}; };
    gridlock_CraftFrame frame{k.kind, alive, k.wreck, k.touch == 0, false,
        k.hp, k.p.y, 0, sp, side, pitch, roll, k.in.pitch, k.in.roll, k.in.yaw, k.in.lift,
        k.yaw0, craftVec(k.home - k.p), craftVec(F), craftVec(U), craftVec(Rt), craftVec(k.v), craftVec(k.w)};
    gridlock_CraftMotion motion{craftVec(a), craftVec(al), k.thr, k.rotor, k.spin, 0};
    if (k.floats()) {
      gridlock_HullContact hull{};
      hull.inverse = craftVec(J);
      hull.height = s.cy;
      hull.away = k.away;
      hull.noise = k.noise;
      vec3 points[4];
      float level[4];
      for (int q = 0; q < 4; q++) {
        const vec3 x = k.at({(q & 1 ? .78f : -.78f) * s.half.x, .12f, (q & 2 ? .8f : -.8f) * s.half.z});
        points[q] = x;
        level[q] = waterY(x.x, x.z);
        hull.arm[q] = craftVec(x - k.p);
        hull.depth[q] = level[q] - x.y;
      }
      const auto wave = bloodCall<grid_hull_water>(&frame, &motion, &hull);
      frame.wet = wave.wet;
      if (wave.corner >= 0) {
        const vec3 x = points[wave.corner];
        fx.splash({x.x, level[wave.corner], x.z}, wave.splash, k.v * .4f);
        noiseAt(SX_SPLASH, x, wave.volume, r.r(.9f, 1.15f));
        k.noise = wave.cooldown;
        if (i == mine) kick = std::max(kick, wave.kick);
      }
    } else if (const float low = k.at({0, .1f, 0}).y; low < wy) {
      const auto entry = bloodCall<grid_aircraft_water>(&frame, &motion, wy - low, k.wetT, dt);
      frame.wet = entry.wet;
      if (entry.splash > 0) {
        fx.splash({k.p.x, wy, k.p.z}, entry.splash, flat(k.v));
        noiseAt(SX_SPLASH, k.p, 1, .75f);
        if (entry.damage > 0) hurt(i, entry.damage);
      }
      k.wetT = entry.elapsed;
      if (entry.shutdown) k.on = false;
      if (entry.foam && r.chance(dt * 9)) fx.foam(vec3{k.p.x, wy, k.p.z} + vec3{r.r(-2.f, 2.f), 0, r.r(-2.f, 2.f)}, r.r(.2f, .6f), .5f);
    } else
      k.wetT = 0;
    // ---- propulsion and flight controls ----
    // Keep the pre-impact alive flag but use the updated health and immersion.
    frame.health = k.hp;
    frame.submerged = k.wetT != 0;
    const float wet = frame.wet;
    bloodCall<grid_craft_controls>(&frame, &motion, dt);
    k.thr = motion.throttle;
    k.rotor = motion.rotor;
    k.spin = motion.spin;
    a = {motion.accel.x, motion.accel.y, motion.accel.z};
    al = {motion.angular.x, motion.angular.y, motion.angular.z};
    // ---- wake, rotor wash and blade impacts ----
    if (k.floats()) {
      if (wet > .2f && len(k.v) > 2.5f) {
        const vec3 st = k.at({-s.half.x, .1f, 0});
        const float y = waterY(st.x, st.z);
        if (r.chance(dt * std::min(40.f, 6 + len(k.v) * 1.6f))) fx.wake({st.x, y, st.z}, flat(k.v), s.half.z * .8f);
        if (sp > 9 && r.chance(dt * 34)) {
          const float z = r.chance(.5f) ? 1.f : -1.f;
          const vec3 bow = k.at({s.half.x * r.r(-.1f, .45f), .15f, z * s.half.z});
          fx.burst({bow.x, waterY(bow.x, bow.z) + .05f, bow.z}, Rt * (z * sp * .16f) + F * (sp * .35f) + up * (1.2f + sp * .06f), 5, 1.1f, {.88f, .94f, 1}, .55f, .03f, Fx::DROP, 9.8f, .7f);
        }
        if (k.kind == CK_JETSKI && k.thr > .4f && r.chance(dt * 40)) fx.burst({st.x, y + .1f, st.z}, F * (-4.f * k.thr) + up * 3.4f, 5, .9f, {.88f, .94f, 1}, .6f, .03f, Fx::DROP, 9.8f, .8f);
      }
    } else if (k.kind == CK_HELI) {
      const float P = motion.power;
      if (P > .02f && !k.wreck) {
        const float over = k.p.y - s.cy - std::max(W.ground(k.p.x, k.p.z, k.p.y).y, wy);  // what the wind of the blades does to the ground
        if (over < 9 && r.chance(dt * 26 * P)) {
          const float g = r.r(0, TAU);
          const vec3 d = yawDir(g), q = k.p + d * r.r(2.f, 5.5f);
          const bool sea = wy > terrainY(k.p.x, k.p.z);
          const float y = sea ? waterY(q.x, q.z) : W.ground(q.x, q.z, k.p.y).y;
          if (sea) fx.foam({q.x, y, q.z}, r.r(.5f, 1.2f), .35f), fx.burst({q.x, y + .1f, q.z}, d * 5.f + up, 3, 1.2f, {.88f, .94f, 1}, .4f, .02f, Fx::DROP, 9.8f, .6f);
          else fx.burst({q.x, y + .15f, q.z}, d * (7.f * (1 - over / 12)) + up * .5f, 2, .9f, {.52f, .49f, .44f}, .16f, .35f, Fx::VAPOUR, 0, 1.3f);
        }
        // the blades themselves: one of them is looked at in every step
        if (P > .25f) {
          const vec3 hub = k.at({0, 3.2f, 0}), d = F * cosf(k.spin) + Rt * sinf(k.spin);
          const float t = W.ray(hub, d, 5.25f);
          if (t < 5.2f) {
            const vec3 x = hub + d * t;
            fx.burst(x, d * -3.f + up, 9, 5, {8, 5, 2}, 1, .012f, Fx::SPARK, 9.8f, .7f);
            if (k.noise <= 0) noiseAt(SX_SCRAPE_CAR, x, 1, 1.3f), noiseAt(SX_CRASH, x, .6f, 1.4f), k.noise = .18f;
            a -= d * 26.f, al += U * r.r(-6.f, 6.f) + F * r.r(-8.f, 8.f);
            hurt(i, .055f);
            if (i == mine) kick = std::max(kick, .5f);
          }
        }
      }
      a -= flat(k.v) * .095f + up * (k.v.y * .02f);
      al -= k.w * .5f;
    }
    // ---- ground under skids, wheels and keels ----
    static const vec3 PT[CK_N][7] = {{{1.1f, .05f, 0}, {-1.3f, .05f, .4f}, {-1.3f, .05f, -.4f}, {0, 1.2f, 0}, {0, .4f, .55f}, {0, .4f, -.55f}, {-1.3f, .9f, 0}},
                                     {{2.4f, .15f, 0}, {-3.0f, .05f, .9f}, {-3.0f, .05f, -.9f}, {.3f, 1.8f, 0}, {0, .9f, 1.2f}, {0, .9f, -1.2f}, {-3.4f, 1.6f, 0}},
                                     {{1.7f, 0, 1.16f}, {1.7f, 0, -1.16f}, {-1.6f, 0, 1.16f}, {-1.6f, 0, -1.16f}, {-7.3f, 1.2f, 0}, {0, 3.2f, 0}, {2.6f, .6f, 0}},
                                     {{1.72f, 0, 0}, {-.40f, 0, 1.27f}, {-.40f, 0, -1.27f}, {-5.6f, 1.3f, 0}, {.2f, 2.4f, 5.5f}, {.2f, 2.4f, -5.5f}, {2.3f, .75f, 0}},
                                     {{5.0f, 0, 0}, {-1.4f, 0, 1.15f}, {-1.4f, 0, -1.15f}, {-6.8f, 1.6f, 0}, {-2.6f, 1.9f, 5.4f}, {-2.6f, 1.9f, -5.4f}, {8.2f, 1.8f, 0}}};
    // Ground probes are read-only. Keep their order so impact audio and
    // scrape sparks consume the same random draws when contacts overlap.
    gridlock_CraftGroundPoint contacts[7];
    int count = 0;
    k.touch = 0;
    for (int q = 0; q < 7; q++) {
      const vec3 x = k.at(PT[k.kind][q]);
      const Ground g = W.ground(x.x, x.z, x.y + 1.1f);
      const float d = g.y - x.y;
      if (d <= 0) continue;
      contacts[count++] = {craftVec(x), craftVec(g.n), d, q};
    }
    if (count) {
      const auto centre = craftVec(k.p), inverse = craftVec(J);
      gridlock_CraftGroundEffect effects[7]{};
      // Rotor impacts may have changed both accelerations after propulsion.
      motion.accel = craftVec(a);
      motion.angular = craftVec(al);
      bloodCall<grid_craft_ground>(&frame, &motion, &centre, &inverse, k.on, contacts, count, effects, count);
      a = {motion.accel.x, motion.accel.y, motion.accel.z};
      al = {motion.angular.x, motion.angular.y, motion.angular.z};
      auto point = [](gridlock_CraftVec v) -> vec3 { return {v.x, v.y, v.z}; };
      for (int j = 0; j < count; ++j) {
        const auto &e = effects[j];
        const vec3 x = point(contacts[j].point);
        ++k.touch;
        if (e.hit > 0) hit(i, x, point(contacts[j].normal), e.hit);
        if (e.sparks && r.chance(dt * 40)) fx.burst(x, point(e.direction), 5, 2.5f, {8, 5, 2}, 1, .010f, Fx::SPARK, 9.8f, .5f);
      }
    }
    // ---- walls ----
    const int balls = k.kind == CK_JETSKI ? 1 : 3;
    for (int q = 0; q < balls; q++) {
      const float rad = std::min(1.2f, s.half.z + .1f), x0 = balls == 1 ? 0 : (q - 1) * (s.half.x - .35f);
      vec3 x = k.at({k.kind == CK_PLANE && q == 0 ? -3.8f : x0, s.cy, 0}), foot = x - vec3{0, std::min(.7f, s.half.y), 0}, n;
      const vec3 f0 = foot;
      if (!W.collide(foot, rad, .45f, 1.2f, n)) continue;
      const vec3 vx = velAt(x);
      const float vn = dot(vx, n);
      k.p += (foot - f0) * .9f;
      if (vn >= 0) continue;
      hit(i, x - n * rad, n, -vn);
      k.v -= n * (vn * 1.12f);
      k.v = projPlane(k.v, n) * (1 - 1.2f * dt) + n * dot(k.v, n);
      k.w += spin(cross(x - k.p, n * (-vn * .35f)));
    }
    for (auto &car : cars.v) {
      if (!car.on || !carNear(car, k.p, s.half.x + 1)) continue;
      for (int q = -1; q <= 1; q++) {
        const vec3 x = k.at({q * (s.half.x - .4f), s.cy, 0});
        vec3 n;
        const float d = carBall(car, x, std::min(1.f, s.half.z), n);
        if (d <= 0) continue;
        const float vn = dot(velAt(x) - car.v, n), m = car.s().mass / (car.s().mass + (k.kind == CK_JETSKI ? 350.f : 1200.f));
        k.p += n * (d * .5f);
        if (vn >= 0) continue;
        hit(i, x - n * .8f, n, -vn);
        k.v -= n * (vn * 1.15f * m);
        car.v += n * (vn * 1.15f * (1 - m)), car.mode = VM_SIM, car.idle = 0;
        if (vn < -5) cars.hurt(car.id, x - n * .8f, n * -1.f, sat(-vn * .03f), i == mine ? 0 : -1);
      }
    }
    if (i == mine && len(k.v) > 3.5f)
      for (int j = 0; j < NPC_ALL; j++) {
        const auto &n = life.npc[j];
        if (!n.on || n.rag >= 0 || len(n.p - k.p) > s.half.x + 2) continue;
        const vec3 l = k.local(n.p + vec3{0, 1, 0});
        if (fabsf(l.x) > s.half.x + .3f || fabsf(l.z) > s.half.z + .3f || fabsf(l.y - s.cy) > s.half.y + .9f) continue;
        life.hit(j, n.p + vec3{0, 1, 0}, k.v * .7f + up * 1.5f, len(k.v) * .09f, true);
        gEvents.push(EV_PED_HIT, n.p, len(k.v), j, 0);
      }
    // ---- and on with it ----
    gridlock_CraftBody body{craftVec(k.p), craftVec(k.v), craftVec(k.w)};
    const auto linearAccel = craftVec(a), angularAccel = craftVec(al);
    bloodCall<grid_craft_integrate>(&body, &linearAccel, &angularAccel, dt);
    k.p = {body.position.x, body.position.y, body.position.z};
    k.v = {body.velocity.x, body.velocity.y, body.velocity.z};
    k.w = {body.omega.x, body.omega.y, body.omega.z};
    // Keep qaxis here to preserve the platform's paired sine/cosine rounding.
    if (const float l = len(k.w); l > 1e-5f) k.q = qnorm(qmul(qaxis(k.w / l, l * dt), k.q));
    if (const float b = terrainY(k.p.x, k.p.z) + .3f; k.p.y < b) k.p.y = b, k.v.y = std::max(0.f, k.v.y);
    if (!std::isfinite(len(k.p) + len(k.v) + len(k.w))) reset(i);
    if (!k.wreck && k.hp < .45f && r.chance(dt * 24)) fx.smoke(k.at({k.floats() ? -s.half.x : -.8f, s.cy + .8f, 0}), k.v * .3f + up, k.hp < .2f ? 1.0f : .6f, k.hp < .2f ? 1 : .5f, 1.8f);
    if (k.wreck && k.away < 14 && k.p.y > wy && r.chance(dt * 20)) fx.smoke(k.p + vec3{0, .8f, 0}, up * 1.6f, 1.3f, 1, 2.6f);
    if (!k.wreck && k.hp <= 0) {
      k.dieT += dt;
      if (k.floats() || k.touch || k.dieT > 7) burst(i);
      else if (k.wetT > 1) k.hp = .01f, k.on = false;  // drowned, not burst
    }
    const bool rest = !k.on && (k.touch || (k.floats() && wet > .4f)) && len(k.v) < .12f && len(k.w) < .06f && k.rotor < .01f;
    k.still = rest ? k.still + dt : 0;
  }
  bool aloft() const {  // he is in the air, too high for anybody on the ground
    return mine >= 0 && !c[mine].floats() && !c[mine].touch && c[mine].p.y > std::max(W.ground(c[mine].p.x, c[mine].p.z, c[mine].p.y).y, waterY(c[mine].p.x, c[mine].p.z)) + 8;
  }
  static bool solid_(vec3 p) {
    if (inRiver(p.x) && terrainY(p.x, p.z) < WATER_Y && p.y < WATER_Y + 1) return true;
    for (auto &t : W.tile)
      if (t->state == Tile::LIVE && t->dist(p) <= 0) return true;
    return false;
  }
  void run(float dt, vec3 hero_) {
    if (c[0].kind < 0) init();
    kick = damp(kick, 0, 7, dt);
    static_assert(CK_JETSKI == 0 && CK_BOAT == 1 && CK_HELI == 2 && CK_PLANE == 3 && CK_JET == 4);
    static_assert(BI_HELI == BI_BOAT + 1 && BI_PLANE == BI_BOAT + 2);
    auto point = [](vec3 v) -> gridlock_CraftVec { return {v.x, v.y, v.z}; };
    gridlock_CraftWatch fleet[CRAFT_N];
    for (int i = 0; i < CRAFT_N; ++i) {
      const Craft &k = c[i];
      fleet[i] = {point(k.p), point(k.home), k.kind, k.touch, k.away, k.wetT, k.still, i == mine, k.cop, k.wreck, k.on};
    }
    // A hit can wake a parked aircraft in this very tick.
    for (const Event &e : gEvents.last) {
      if (e.type != EV_EXPLODE) continue;
      const auto source = point(e.p);
      gridlock_CraftImpact hits[CRAFT_N]{};
      const auto n = bloodCall<grid_craft_blast>(fleet, CRAFT_N, &source, hits, CRAFT_N);
      for (size_t j = 0; j < n; ++j) {
        const auto &h = hits[j];
        Craft &k = c[h.slot];
        k.v += vec3{h.impulse.x, h.impulse.y, h.impulse.z};
        k.w += vec3{h.spin.x, h.spin.y, h.spin.z};
        hurt(h.slot, h.damage);
        fleet[h.slot].still = k.still;
      }
    }
    const auto observer = point(hero_);
    gridlock_CraftDuty duties[CRAFT_N]{};
    bloodCall<grid_craft_duties>(fleet, CRAFT_N, &observer, dt, duties, CRAFT_N);
    for (int i = 0; i < CRAFT_N; ++i) {
      Craft &k = c[i];
      if (k.kind < 0) continue;
      const auto &a = duties[i];
      if (a.retire) {
        k = Craft();
        continue;
      }
      if (a.colour) gDash.blips.push_back({k.p, a.colour, BI_BOAT + a.icon, false, CRAFT[k.kind].name});
      if (a.release) k.in = CraftCtl(), k.on = a.powered;
      k.away = a.away;
      if (a.reset) reset(i);
      else if (a.advance && (!a.probe || solid_(k.p))) step(i, dt);
    }
  }
  // Keeps somebody on his feet, or swimming, out of the hulls. shortcut: nobody can stand on a deck, needed once boats carry passengers
  void aside(vec3 &p, float r) const {
    for (int i = 0; i < CRAFT_N; i++) {
      const Craft &k = c[i];
      if (k.kind < 0 || i == mine || len(k.p - p) > 7) continue;
      const vec3 l = k.local(p + vec3{0, .9f, 0}), h = k.s().half;
      const float ox = h.x + r - fabsf(l.x), oz = h.z + r - fabsf(l.z);
      if (ox <= 0 || oz <= 0 || fabsf(l.y - k.s().cy) > h.y + .8f) continue;
      p += flat(ox < oz ? k.X() * (ox * (l.x < 0 ? -1.f : 1.f)) : k.Z() * (oz * (l.z < 0 ? -1.f : 1.f)));
    }
  }
  CraftS snap(int i) const {
    const Craft &k = c[i];
    CraftS o;
    o.kind = k.kind;
    if (k.kind < 0) return o;
    o.p = k.p, o.q = k.q, o.v = k.v, o.rotor = k.rotor, o.spin = k.spin, o.pitch = k.in.pitch, o.roll = k.in.roll, o.yaw = k.in.yaw;
    o.flags = (k.on ? CF_ON : 0) | (k.wreck ? CF_WRECK : 0) | (k.wetT > 0 ? CF_WET : 0) | (k.hp < .45f ? CF_SMOKE : 0) | (k.cop ? CF_COP : 0);
    return o;
  }
  void write(Snap &s) const {
    s.ride = mine;
    for (int i = 0; i < CRAFT_N; i++) {
      s.craft[i] = snap(i);
    }
  }
  void draw(MB &b, const Snap &s, const View &v) {
    static struct {  // for motion blur: where each was in the last picture. Without it the cockpit is smeared along with the view
      mat4 x;
      int kind = -1, tick = 0;
    } was[CRAFT_N];
    for (int i = 0; i < CRAFT_N; i++) {
      const CraftS &o = s.craft[i];
      if (o.kind < 0) continue;
      const CraftSpec &q = CRAFT[o.kind];
      const mat4 x = mTrans(o.p) * mQuat(o.q);
      auto &w = was[i];
      if (const float far_ = len(o.p - v.eye), step = len(vec3{w.x.m[12], w.x.m[13], w.x.m[14]} - o.p); w.kind == o.kind && w.tick == R.tick - 1 && far_ < 160 && step < 8) {
        const float tail = o.kind == CK_HELI ? 2.f : o.kind == CK_PLANE ? 1.4f : 0;  // the box reaches back over the tail
        R.movers.push_back({x, w.x, {-tail, .25f, 0}, q.half * 1.05f + vec3{tail + .1f, .45f, .1f}});
      }
      w = {x, o.kind, R.tick};
      craftArt.draw(b, o, x, c[i].tint, v.eye, i == s.ride, s.t);
    }
  }
  // What a hand holds at the controls, as it is modelled in CraftArt: the middle of the handle, along: towards the left hand's side of a bar (see holdBar),
  // back: where the forearm comes from, R: its radius. The boat's wheel turns, so its hands move with it. World frame.
  struct Handle {
    vec3 p, along, back;
    float R;
  };
  struct Handles { Handle side[2]; };
  static gridlock_PedCockpitFrame cockpitFrame(const CraftS &c) {
    static_assert(CK_JETSKI == 0 && CK_BOAT == 1 && CK_HELI == 2 && CK_PLANE == 3 && CK_JET == 4 && CK_N == 5);
    const auto &s = CRAFT[c.kind];
    return {__builtin_bit_cast(gridlock_DynamicsVec, c.p), __builtin_bit_cast(gridlock_TrafficQuaternion, c.q),
            __builtin_bit_cast(gridlock_DynamicsVec, s.seat), s.cy, c.yaw, c.roll, c.kind};
  }
  static Handles handles(const CraftS &c) {
    using Grip = gridlock_PedPilotGrip;
    static_assert(sizeof(Grip) == sizeof(Handle) && alignof(Grip) == alignof(Handle));
    static_assert(offsetof(Grip, point) == offsetof(Handle, p) && offsetof(Grip, along) == offsetof(Handle, along) &&
                  offsetof(Grip, back) == offsetof(Handle, back) && offsetof(Grip, radius) == offsetof(Handle, R));
    const auto frame = cockpitFrame(c);
    return __builtin_bit_cast(Handles, bloodCall<grid_ped_pilot_grips>(&frame));
  }
  static Handle handle(const CraftS &c, int side) { return handles(c).side[side != 0]; }
  // Whoever sits at the controls.
  static BodyIn pilot(const CraftS &c, const Look &L) {
    const auto frame = cockpitFrame(c);
    gridlock_PedTakeBody body{};
    bloodCall<grid_ped_pilot>(&body, &frame, L.fem);
    return __builtin_bit_cast(BodyIn, body);
  }
};
static Crafts crafts;
