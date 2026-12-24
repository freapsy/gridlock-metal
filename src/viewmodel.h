#pragma once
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
  static const Mesh &hand(int pose) {
    static Mesh M[P_N];
    Mesh &o = M[pose];
    if (!o.v.empty()) return o;
    static const float LEN[4][3] = {{.045f, .027f, .022f}, {.049f, .031f, .023f}, {.045f, .029f, .023f}, {.036f, .021f, .020f}}, THICK[4] = {.0092f, .0096f, .0091f, .0080f},
                       BASE[4][3] = {{.086f, .000f, .0290f}, {.090f, .0025f, .0095f}, {.086f, .0015f, -.0100f}, {.077f, -.0025f, -.0275f}};
    MB b(&o);
    auto ring = [](vec3 c, vec3 d, float w, float t, float s = 1) {
      vec3 n = norm(vec3{-d.y, d.x, 0});
      return Ring{c, {0, 0, w}, n * t, slot(C_SKIN, s)};
    };
    const vec3 X{1, 0, 0};
    Ring palm[] = {ring({-.010f, 0, 0}, X, .0262f, .0188f), ring({-.004f, 0, 0}, X, .0268f, .0185f), ring({.004f, .000f, .000f}, X, .0285f, .0180f),
                   ring({.026f, -.001f, .001f}, X, .0350f, .0185f), ring({.050f, .000f, .001f}, X, .0395f, .0175f), ring({.072f, .000f, .000f}, X, .0410f, .0150f),
                   ring({.088f, -.002f, -.001f}, X, .0385f, .0110f, .97f), ring({.096f, -.004f, -.001f}, X, .0330f, .0060f, .92f)};
    b.loft(palm, 8, 20, true, .82f);
    b.st = S(slot(C_SKIN));
    b.ball({.030f, -.010f, .019f}, {.032f, .0135f, .0165f}, 14, 9);    // ball of the thumb
    b.ball({.030f, -.010f, -.020f}, {.034f, .0105f, .0150f}, 12, 8);  // and of the little finger
    if (pose == P_FIST || pose == P_CLUB) {  // what the curled fingers hold
      b.st = S(slot(C_SKIN, .80f));
      b.ball({.078f, -.026f, 0}, {.024f, .019f, .034f}, 14, 9);
    }
    for (int i = 0; i < 4; i++) {
      vec3 c{BASE[i][0], BASE[i][1], BASE[i][2]};
      const float r = THICK[i], side = (1.5f - i) * (pose == P_FIST || pose == P_CLUB ? -.015f : .035f);
      b.st = S(slot(C_SKIN, 1.02f));
      b.ball(c + vec3{-.003f, .0045f, 0}, {.0125f, .0075f, .0088f}, 12, 8);  // knuckle
      std::vector<Ring> g;
      float A = 0;
      auto put = [&](float k, float s = 1) { g.push_back(ring(c, {cosf(A), -sinf(A), side}, r * k, r * k * 1.03f, s)); };
      auto walk = [&](float l) { c += norm(vec3{cosf(A), -sinf(A), side}) * l; };
      c += vec3{-.012f, -.002f, 0};
      put(1.0f);
      walk(.012f);
      for (int j = 0; j < 3; j++) {
        const float w = 1 - .085f * j, bend = BEND[pose][i][j];
        for (int h = 0; h < 3; h++) {
          A += bend / 3;
          put(w * (h == 1 ? 1.07f : 1.04f), h == 1 ? .95f : .985f);
          walk(.0024f);
        }
        const float l = LEN[i][j] - .0072f;
        walk(l * .35f);
        put(w * .98f);
        walk(l * .45f);
        put(w * .95f);
        walk(l * .20f);
        if (j == 2) {
          put(w * .84f);
          const vec3 d = norm(vec3{cosf(A), -sinf(A), side}), up = norm(vec3{sinf(A), cosf(A), 0});
          const vec3 at = c + up * (r * .56f) - d * .003f;
          walk(.0030f);
          put(w * .60f);
          walk(.0018f);
          put(w * .22f);
          b.loft(g.data(), (int)g.size(), 14);
          mat4 was = b.X;
          b.X = frame(d, up, cross(d, up), at);  // nail
          b.st = S(slot(C_TIP));
          b.ball({0, 0, 0}, {.0066f, .0022f, r * .62f}, 10, 6);
          b.X = was;
        }
      }
    }
    const vec3 *t = THUMB[pose];
    std::vector<Ring> g;
    const int N = 14;
    vec3 nail, nd, nu;
    for (int k = 0; k <= N; k++) {
      const float u = 4.f * k / N;
      const int s = std::min(3, (int)u);
      const float f = u - s;
      const vec3 a = t[std::max(0, s - 1)], p = t[s], q = t[s + 1], e = t[std::min(4, s + 2)];
      const vec3 c = (p * 2.f + (q - a) * f + (a * 2.f - p * 5.f + q * 4.f - e) * (f * f) + (p * 3.f - a - q * 3.f + e) * (f * f * f)) * .5f;
      const vec3 d = norm((q - a) + (a * 2.f - p * 5.f + q * 4.f - e) * (2 * f) + (p * 3.f - a - q * 3.f + e) * (3 * f * f));
      const float r = lerp(.0140f, .0098f, sat(u / 2.2f)) * (k == N ? .30f : k == N - 1 ? .78f : 1) * (fabsf(u - 2.1f) < .25f ? 1.06f : 1);
      const vec3 n = norm(cross(d, vec3{0, 1, 0})), m = cross(n, d);
      g.push_back({c, n * r, m * r * .92f, slot(C_SKIN, fabsf(u - 2.1f) < .2f ? .96f : 1)});
      if (k == N - 2) nail = c + m * (r * .60f), nd = d, nu = m;
    }
    b.loft(g.data(), (int)g.size(), 14);
    b.X = frame(nd, nu, cross(nd, nu), nail);
    b.st = S(slot(C_TIP));
    b.ball({0, 0, 0}, {.0080f, .0026f, .0066f}, 10, 6);
    return o;
  }

  // ---- arms ----
  // From the wrist back to an elbow that hangs down and out. Too far away for the arm, the shoulder comes along: nobody sees it.
  void arm(MB &b, vec3 wrist, vec3 hx, vec3 hz, float side) {
    const Look &L = player.look;
    const float U = .30f, F = .265f;
    vec3 sh{-.10f, -.25f, .19f * side}, d = wrist - sh;
    float l = len(d);
    if (l > U + F - .01f) sh += d * ((l - U - F + .01f) / l), d = wrist - sh, l = len(d);
    const float a = (U * U - F * F + l * l) / (2 * l), h = sqrtf(std::max(0.f, U * U - a * a));
    const vec3 n = d / l, pole = norm(projPlane(vec3{-.25f, -.85f, .55f * side}, n)), el = sh + n * a + pole * h;
    const vec3 f = norm(wrist - el), u = norm(projPlane({0, 1, 0}, f)), s = cross(f, u);
    std::vector<Ring> g;
    const Finish skin = S(L.skin * .86f, M_SKIN, .5f);
    // the bare wrist: starts in line with the hand and ends in line with the arm
    const vec3 w0 = wrist + hx * .004f, w1 = wrist - f * .10f, c0 = w0 - hx * .040f, c1 = w1 + f * .035f;
    if (dot(hz, s) < 0) hz = hz * -1.f;
    for (int i = 0; i <= 9; i++) {
      const float t = i / 9.f, q = 1 - t;
      const vec3 c = w0 * (q * q * q) + c0 * (3 * q * q * t) + c1 * (3 * q * t * t) + w1 * (t * t * t), d = norm(lerp(hx, f, smooth(0, .8f, t)));
      const vec3 wide = norm(projPlane(lerp(hz, s, smooth(0, .9f, t)), d));
      const float r = lerp(.0268f, .0310f, t);
      g.push_back({c, wide * r, cross(wide, d) * (r * lerp(.69f, .92f, t)), skin.col, M_SKIN, skin.rough});
    }
    b.loft(g.data(), (int)g.size(), 18);
    g.clear();
    const float s0 = .052f;
    for (int i = 0; i <= 16; i++) {  // sleeve: a cuff, folds that bunch towards it
      const float t = i / 16.f, x = s0 + (F + .02f - s0) * t;
      const float fold = i < 3 ? 0 : .0022f * sinf(i * 2.4f + side) * (1.2f - t);
      const float r = lerp(.0385f, .0560f, powf(t, .8f)) + fold - (i == 0 ? .0030f : 0);
      const vec3 c = wrist - f * x - vec3{0, .004f + .004f * t, 0} + s * (fold * .8f);
      g.push_back({c, s * r * 1.04f, u * r, L.top * (i < 3 ? .86f : i % 5 == 4 ? .90f : 1), M_CLOTH, .88f});
    }
    b.loft(g.data(), (int)g.size(), 22, false);
    g = {{wrist - f * s0, s * .0360f, u * .0345f, L.top * .5f, M_CLOTH, .9f}, {wrist - f * (s0 + .012f), s * .0300f, u * .0285f, L.top * .22f, M_CLOTH, .9f}};
    b.loft(g.data(), 2, 22, false);
    b.st = S(L.top, M_CLOTH, .88f);
    b.cyl(el, sh, .058f, .066f, 14);
    b.ball(el, {.059f, .059f, .059f}, 14, 9);
  }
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
  // From one hold to the next the hand opens on the way, as in the recordings of Handcraft (MIT, Kevin Ngo): the thumb and the index finger let go
  // first, it travels almost flat, then the ring and the little finger close first and the thumb last.
  Fingers fingers(int from, int to, float k) const {
    Fingers a = posed(from), b = posed(to);
    if (from == to || k <= 0) return a;
    if (k >= 1) return b;
    static const float FLAT[4][3] = {{.14f, .10f, .05f}, {.07f, .11f, .07f}, {.12f, .13f, .09f}, {.26f, .16f, .12f}}, OFF[5] = {.05f, .08f, .11f, .14f, 0}, ON[5] = {.10f, .06f, .02f, 0, .14f};
    auto way = [&](int f, auto x, auto open, auto y) {
      const float o = smooth(OFF[f], OFF[f] + .26f, k), c = smooth(.58f + ON[f], .84f + ON[f], k);
      return lerp(lerp(x, open, o * .85f), y, c);
    };
    for (int f = 0; f < 4; f++)
      for (int j = 0; j < 3; j++) a.bend[f][j] = way(f, a.bend[f][j], FLAT[f][j], b.bend[f][j]);
    for (int j = 0; j < 5; j++) a.thumb[j] = way(4, a.thumb[j], THUMB[P_SUPPORT][j], b.thumb[j]);
    return a;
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
  static void clawOf(const Grip &g, int side, const Fingers &f, Bodies::Claw &c) {
    gBodies.claw(player.look, side > 0, g.w - g.x * CREASE, {g.x, g.y, cross(g.x, g.y) * (side > 0 ? -1.f : 1.f)}, f.bend, f.thumb, c);
  }
  static float clear_(const Surface &s, const Bodies::Claw &c, int k) {  // how far one bone's flesh is from the surface
    float d = 1;
    for (int i = 0; i <= 5; i++) d = std::min(d, s.gap(lerp(c.a[k], c.e[k], i / 5.f)) - c.r[k]);
    return d;
  }
  // g, pose: roughly where the hand goes. first: the first finger that closes (1 leaves the index finger at the trigger); thumb: whether it closes as well.
  static Fit fitHand(const Surface &s, Grip g, int pose, int side, int first, bool thumb) {
    Fit o;
    o.f = Fingers();
    memcpy(o.f.bend, BEND[pose], sizeof o.f.bend);
    for (int i = 0; i < 5; i++) o.f.thumb[i] = THUMB[pose][i];
    Bodies::Claw c;
    clawOf(g, side, o.f, c);
    // the palm: a tenth of it may give way, it is soft
    std::vector<float> d;
    for (vec3 p : c.palm)
      if (const float t = s.ray(p + g.y * .03f, -g.y); t < .055f) d.push_back(t - .03f);
    if (d.size() > 8) {
      const size_t n = d.size() / 10;
      std::nth_element(d.begin(), d.begin() + n, d.end());
      const float to = clampf(d[n], -.026f, .026f);
      g.w -= g.y * to, o.away = d[n] - to;
    }
    for (int f = first; f < 4; f++) {
      float *b = o.f.bend[f];
      const float was[3] = {b[0], b[1], b[2]}, rate[3] = {.030f, .034f, .020f}, most[3] = {1.50f, 1.75f, 1.05f};
      auto touch = [&](int k) { return clear_(s, c, 3 + f * 3 + k) < -.0008f; };
      // From the drawn pose, not from the open hand: on the way there the trigger guard would stop it.
      float best = -9, open = 1;
      for (int i = 0; i <= 38; i++) {
        const float k = 1 - .025f * i;
        for (int j = 0; j < 3; j++) b[j] = was[j] * k;
        clawOf(g, side, o.f, c);
        const float d = std::min({clear_(s, c, 3 + f * 3), clear_(s, c, 4 + f * 3), clear_(s, c, 5 + f * 3), -.0008f});
        if (d > best + 1e-5f) best = d, open = k;
        if (d >= -.0008f) break;
      }
      for (int j = 0; j < 3; j++) b[j] = was[j] * open;
      clawOf(g, side, o.f, c);
      if (best < -.0008f) continue;  // no room: as little inside as it can be
      int held = 0;  // the joints before this one are at rest
      bool met = false;
      for (int i = 0; i < 24 && held < 3; i++) {
        const float old[3] = {b[0], b[1], b[2]};
        for (int k = held; k < 3; k++) b[k] = std::min(most[k], b[k] + rate[k]);
        clawOf(g, side, o.f, c);
        for (int k = 2; k >= held; k--)
          if (touch(k)) {
            for (int j = held; j < 3; j++) b[j] = old[j];
            held = k + 1, met = true;
            break;
          }
      }
      if (!met) for (int j = 0; j < 3; j++) b[j] = was[j] * open;
    }
    if (thumb) {
      const vec3 *t = THUMB[pose];
      const vec3 dir[3] = {t[2] - t[0], t[3] - t[2], t[4] - t[3]};
      float a[3] = {};
      auto bend = [&] {
        vec3 p = t[0];
        o.f.thumb[0] = p, o.f.thumb[1] = p + (qrot(qaxis({1, 0, 0}, a[0]), dir[0])) * .5f;
        for (int k = 0; k < 3; k++) o.f.thumb[k + 2] = p += qrot(qaxis({1, 0, 0}, a[k]), dir[k]);
        clawOf(g, side, o.f, c);
      };
      auto touch = [&](int k) {
        if (clear_(s, c, k) < -.0008f) return true;
        for (int q = 3; q < 15; q++)  // his own fingers
          if (k)
            for (int i = 0; i <= 5; i++)
              for (int j = 0; j <= 3; j++)
                if (len(lerp(c.a[k], c.e[k], i / 5.f) - lerp(c.a[q], c.e[q], j / 3.f)) < (c.r[k] + c.r[q]) * .92f) return true;
        return false;
      };
      bend();
      for (int i = 0; i < 30 && (touch(0) || touch(1) || touch(2)); i++) a[0] = a[1] = a[2] -= .03f, bend();
      int held = 0;
      for (int i = 0; i < 20 && held < 3; i++) {
        const float old[3] = {a[0], a[1], a[2]};
        for (int k = held; k < 3; k++) a[k] += .025f;
        if (held && a[held] - a[held - 1] > .75f) break;  // as far as the joint goes
        bend();
        for (int k = 2; k >= held; k--)
          if (touch(k)) {
            for (int j = held; j < 3; j++) a[j] = old[j];
            held = k + 1;
            break;
          }
      }
      bend();
    }
    clawOf(g, side, o.f, c);
    for (int k = 3 + first * 3; k < 15; k++) o.inside = std::max(o.inside, -clear_(s, c, k));
    if (d.size() <= 8) o.away = 1;  // nothing under the palm
    o.g = g, o.done = true;
    return o;
  }
  // Everything in the mesh so far, seen from the weapon.
  static Surface around(const Mesh &m, const mat4 &inv, vec3 mid) {
    Surface s;
    for (size_t i = 0; i + 2 < m.i.size(); i += 3) s.add(xform(inv, m.v[m.i[i]].p), xform(inv, m.v[m.i[i + 1]].p), xform(inv, m.v[m.i[i + 2]].p), mid, .13f);
    return s;
  }
  static constexpr float CREASE = .024f;  // the joint lies deeper than the crease of the skin
  // The hand that has p between its thumb and index finger: x along the fingers, y off the back of the hand.
  static Grip pinch(vec3 p, vec3 x, vec3 y, float side) {
    Grip g = grip({}, x, y);
    const vec3 c = gBodies.body.empty() ? vec3{.100f, -.045f, .034f} : gBodies.pinch(player.look, side > 0, BEND[P_KNOB], THUMB[P_KNOB]);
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
    if (!gBodies.body.empty()) {
      const float U = .29f, F = .265f;  // the elbow hangs down and out; too far away for the arm, the shoulder comes along: nobody sees it
      const vec3 w = g.w - g.x * CREASE;
      const Fingers f = fingers(pose, next < 0 ? pose : next, k);
      vec3 sh{-.10f, -.25f, .19f * side}, d = w - sh;
      float l = len(d);
      if (l > U + F - .01f) sh += d * ((l - U - F + .01f) / l), d = w - sh, l = len(d);
      const float a = (U * U - F * F + l * l) / (2 * l);
      const vec3 n = d / l, el = sh + n * a + norm(projPlane(vec3{-.25f, -.85f, .55f * side}, n)) * sqrtf(std::max(0.f, U * U - a * a));
      return gBodies.arm(*b.out, player.look, player.look.top, side > 0, sh, el, w, {g.x, g.y, cross(g.x, g.y) * (side > 0 ? -1.f : 1.f)}, f.bend, f.thumb);
    }
    if (k > .5f) pose = next;
    if (pose >= P_N) pose = pose == P_RIGHT ? P_TRIGGER : pose == P_CLIP ? P_MAG : P_UNDER;
    static Finish pal[C_N];
    const Look &L = player.look;
    pal[C_SKIN] = S(L.skin * .86f, M_SKIN, .5f);
    pal[C_TIP] = S(lerp(L.skin, vec3{.80f, .56f, .50f}, .45f), M_SKIN, .32f);
    stamp(b, hand(pose), frame(g.x, g.y, cross(g.x, g.y) * (side > 0 ? -1.f : 1.f), g.w), pal);
    arm(b, g.w, g.x, cross(g.x, g.y), side);
  }

  // ---- movement ----
  int shown = WP_FISTS;
  float load = 0, rackSeen = 9;  // shotgun: the left hand is off the pump; where the pump was in the last picture
  float up = 0, sprint = 0, guard = 0, air = 0, t = 0, slideT = 0, side_ = 0, fore = 0;
  vec3 sway, swayV, push, pushV, turn, turnV;  // springs: behind the view, and thrown by the shots
  unsigned seenDischarge=0;
  struct Brass {
    vec3 p,v;
    float age=10, spin=0, length=0;
    int bounces=0;
  } brass[28];
  unsigned nextBrass=0;
  void animateCases(float dt) {
    for(auto &c:brass) if(c.age<3.6f){
      c.age+=dt;
      if(c.bounces>=3) continue;
      c.v.y-=9.81f*dt;
      c.p+=c.v*dt;
      c.spin+=dt*(c.bounces?10:29);
      if(c.v.y>=0) continue;
      const auto floor=W.ground(c.p.x,c.p.z,c.p.y+.19f);
      float y=floor.y+.005f;
      if(c.p.y<y){
        c.p.y=y;
        bool soft=floor.surf==SF_GRASS || floor.surf==SF_DIRT || floor.surf==SF_WATER;
        if(!soft && c.bounces<2 && -c.v.y>.45f){
          float k=floor.surf==SF_WOOD?.54f:1.f;
          snd.at(SX_CASING,c.p,.21f*k*sat(-c.v.y/4.f), (c.length>.03f?.81f:1.f)*(.98f+.045f*sinf(c.spin)));
        }
        c.v=vec3{c.v.x*.57f,-c.v.y*(soft?.12f:.39f),c.v.z*.65f};
        if(++c.bounces==3 || c.v.y<.34f) c.bounces=3;
      }
    }
  }
  void drawCases(MB &b,vec3 eye) const {
    for(const auto &c:brass) if(c.age<3.6f && dot(c.p-eye,c.p-eye)<100){
      float a=c.spin,s=c.bounces==3?0.f:.9f*sinf(a);
      vec3 axis=norm(vec3{cosf(a*.31f),s,sinf(a*.31f)});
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
  static void spring(vec3 &x, vec3 &v, float k, float c, float dt) {
    for (; dt > 0; dt -= .006f) {
      const float h = std::min(dt, .006f);
      v += (x * -k - v * c) * h;
      x += v * h;
    }
  }
  static mat4 rot(float pitch, float yaw, float roll) {  // muzzle up, muzzle to the right, top to the right
    return mQuat(qaxis({0, 1, 0}, -yaw)) * mQuat(qaxis({0, 0, 1}, pitch)) * mQuat(qaxis({1, 0, 0}, roll));
  }
  void draw(const Snap &s, const View &v, bool play, float dt) {
    R.heldOn = false;
    if (!fps.active() || s.mode != PM_FOOT) {
      up = 0;
      shown = hero.weapon;
      return;
    }
    if (gBodies.gun.size() < Bodies::GU_N) return;  // no pictures, no weapons
    const bool pistol = shown == WP_PISTOL, smg = shown == WP_SMG, rifle = shown == WP_RIFLE, pump = shown == WP_SHOTGUN, mg = shown == WP_MG, rpg = shown == WP_RPG,
               gun = pistol || smg || rifle || pump || mg || rpg;
    t += dt;
    // the weapon in hand goes down, the next one comes up
    const bool away = shown != hero.weapon || player.act == Player::A_CLIMB || player.act == Player::A_VAULT || player.act == Player::A_FENCE || !play || !fps.inside;
    up = away ? std::max(0.f, up - dt * 8.5f) : std::min(1.f, up + dt * 3.6f);
    if (shown != hero.weapon && up <= 0) shown = hero.weapon;
    guard = player.act == Player::A_HIT ? 1 : std::max(0.f, guard - dt * .45f);
    sprint = damp(sprint, player.sprinting && fps.reloadT <= 0 ? 1 : 0, 9, dt);
    air = damp(air, s.flags & SNF_GROUND ? 0 : clampf(-s.vel.y * .16f, -1, 1), 9, dt);
    const float ads = smooth(0, 1, player.aimW) * (gun ? 1 : 0), bob = fps.bob ? mcam.walk_ : mcam.walk_ * .5f, st = mcam.stride;
    const vec3 rt{-sinf(mcam.yaw), 0, cosf(mcam.yaw)}, fw = yawDir(mcam.yaw);
    side_ = damp(side_, clampf(dot(s.vel, rt) / 5, -1, 1), 7, dt);
    fore = damp(fore, clampf(dot(s.vel, fw) / 5, -1, 1), 7, dt);
    // turning the head: the weapon follows a little late
    if (dt > 0) {
      const float dy = clampf(wrapPi(mcam.yaw - yaw0) / dt, -9, 9), dp = clampf((mcam.pitch - pitch0) / dt, -9, 9);
      yaw0 = mcam.yaw;
      pitch0 = mcam.pitch;
      swayV += vec3{0, dp * .10f, -dy * .10f} * std::min(1.f, dt * 60);
      sway.y = clampf(sway.y, -.035f, .035f);
      sway.z = clampf(sway.z, -.045f, .045f);
      spring(sway, swayV, 120, 19, dt);
    }
    // a shot
    const float sinceShot = seenDischarge!=fps.discharge && fps.restT<.06f && gun && hero.weapon==fps.lastGun ? 0 : shotSeen + dt;
    seenDischarge=fps.discharge;
    if (sinceShot == 0) {
      static Rng q(77);
      const float k = lerp(1.f, .62f, ads);
      pushV.x -= (rpg ? 2.8f : mg ? 1.55f : smg ? 1.15f : 1.75f) * k;
      pushV.y += (rpg ? .55f : mg ? .22f : smg ? .10f : .35f) * k;
      turnV.x += (rpg ? 9.5f : mg ? 3.2f : smg ? 1.9f : 7.5f) * k;
      turnV.y += fps.impulseSide * (mg ? 2.1f : smg ? 1.65f : 1.8f) * k;
      turnV.z += (.33f*q.r(-1,1)-.84f*fps.impulseSide) * (mg ? 2.4f : smg ? 2.0f : 2.5f) * k;
      flashA = q.r(0, TAU);
    }
    // A spent rifle case leaves the port as the handle travels back.
    const bool cycling=rifle && hero.weapon==WP_RIFLE && fps.lastGun==WP_RIFLE && sinceShot<.84f;
    const bool ejectNow=(cycling && shotSeen<.335f && sinceShot>=.335f) || (pump && fps.rackCase && rackSeen<.32f && fps.rackT>=.32f);
    rackSeen=fps.rackT;
    const float slide=pump?smooth(.20f,.315f,fps.rackT)*(1-smooth(.40f,.53f,fps.rackT)):0.f;
    load=pump?clampf(load+(fps.reloadT>0?dt:-dt)*5.5f,0,1):0.f;
    const float lever=cycling?smooth(.07f,.20f,sinceShot)*(1-smooth(.645f,.82f,sinceShot)):0.f;
    float lift=cycling?smooth(.19f,.29f,sinceShot)*(1-smooth(.53f,.65f,sinceShot)):0.f;
    float travel=cycling?smooth(.27f,.395f,sinceShot)*(1-smooth(.435f,.56f,sinceShot)):0.f;
    shotSeen = sinceShot;
    spring(push, pushV, smg ? 420 : 300, smg ? 27 : 22, dt);
    spring(turn, turnV, smg ? 380 : 260, smg ? 25 : 21, dt);

    static Mesh m;
    m.clear();
    MB b(&m);
    const float raise = 1 - smooth(0, 1, up), low = std::max(raise, fps.wall * .85f * (1 - .3f * ads));
    // bob: a lying eight, the lowest points where the feet land
    const float bk = bob * (1 - .90f * ads);
    const vec3 step{0, -.0075f * bk * (1 + .8f * sprint) * cosf(st * 2), .0085f * bk * (1 + 1.4f * sprint) * sinf(st)};
    const vec3 breath{0, .0011f * (1 - .85f * ads) * sinf(t * 1.7f), .0007f * (1 - .85f * ads) * sinf(t * .9f)};
    const vec3 all = step + breath + sway * (1 - .72f * ads) + vec3{-.012f * fore, .020f * air, -.008f * side_} * (1 - .8f * ads);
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
      const float sight = rpg ? .126f : mg ? .134f : pump ? .1200f : rifle ? .116f : pistol ? tune("sight", .0800f) : .1270f;
      const vec3 hip = pistol ? vec3{tune("p.x", .400f), tune("p.y", -.150f), tune("p.z", .105f)} : vec3{tune("s.x", .300f), tune("s.y", -.183f), tune("s.z", .105f)},
                 aim = pistol ? vec3{tune("pa.x", .430f), -sight, 0} : vec3{tune("sa.x", .235f), -sight, 0};
      vec3 p = lerp(rpg ? vec3{.24f, -.17f, .14f} : mg ? vec3{.31f, -.205f, .125f} : pump ? vec3{tune("g.x",.335f),tune("g.y",-.198f),tune("g.z",.118f)} : rifle ? vec3{.375f,-.216f,.133f} : hip, aim, ads) + all + push;
      const float rl = fps.reloadU(), in = pump ? .72f * smooth(0, 1, load) : smooth(.0f, .16f, rl) * (1 - smooth(.80f, 1.f, rl));
      p += (pistol ? vec3{tune("pr.x", .03f), tune("pr.y", .125f), tune("pr.z", -.065f)} : vec3{tune("sr.x", .13f), tune("sr.y", .115f), tune("sr.z", -.045f)}) * in;
      p += vec3{-.02f, -.018f, -.035f} * sprint;
      p += vec3{-.10f, -.13f, .01f} * low;
      float pitch = turn.x * .10f + tune("hip.pitch", .018f) * (1 - ads) - .34f * sprint * (pistol ? 1.2f : .8f) - (pistol ? .85f : .75f) * low + (pistol ? tune("pr.pitch", .42f) : tune("sr.pitch", .22f)) * in + .05f * air * (1 - ads),
            yaw = turn.y * .05f - tune("hip.yaw", .035f) * (1 - ads) - (pistol ? .35f : .55f) * sprint + (pistol ? tune("pr.yaw", .15f) : tune("sr.yaw", .12f)) * in,
            roll = turn.z * .05f + sway.z * 2.2f * (1 - ads) - .06f * side_ * (1 - ads) - .10f * sprint + (pistol ? tune("pr.roll", .55f) : tune("sr.roll", .46f)) * in + .020f * bk * sinf(st);
      if (fps.bodycam) {
        // Keep the whole grip in one frame. Return to the regular sight line on ADS.
        const float h = (1-ads)*(1-low)*(1-in)*(1-sprint);
        p += vec3{.026f,.018f,-.020f}*h;
        roll -= (.135f + .035f*side_)*h;
        yaw += sway.z*.48f*h;
      }
      // Index the magazine with a small upward push, then let its weight settle.
      float seat=smooth(.51f,.575f,rl)*(1.f-smooth(.575f,.665f,rl))*(pump?.45f:1.f);
      p.y+=.014f*seat;
      pitch-=.035f*seat;
      if (fps.reloadT > 0 && !pump) {  // the weapon has weight: a flick throws the magazine out, it sinks while the other hand is away, jumps when the new one seats, and rings out
        const float w = pistol ? 1.f : rifle || rpg ? .35f : .7f, T = fps.reloadD;
        const float flick = smooth(.08f, .15f, rl) * (1 - smooth(.15f, .27f, rl)), away = smooth(.20f, .36f, rl) * (1 - smooth(.42f, .54f, rl));
        auto ring = [&](float at) { const float q = (rl - at) * T; return q <= 0 ? 0.f : sinf(q * 26) * expf(-q * 9); };  // a blow at this moment, in seconds
        const float hit = rifle ? 0 : ring(rpg ? .82f : .545f), rackd = fps.dry && !rifle ? ring(pistol ? .795f : .87f) : 0;
        roll += w * (.30f * flick + .16f * away - .10f * hit + .08f * rackd);
        pitch += w * (.10f * flick - .13f * away + .15f * hit - .12f * rackd);
        yaw += w * (.12f * away + .05f * hit);
        p += vec3{-.012f * away - .022f * rackd, -.026f * away + .022f * hit, .012f * away} * w;
      }
      if(pump){  // working it pulls the gun back and rocks it
        p+=vec3{-.012f,-.004f,-.010f*(1-ads)}*slide;
        pitch+=.030f*slide;
        roll-=.075f*slide*(1-.6f*ads);
      }
      if(rifle){
        float show=lever*(1.f-ads);
        p+=vec3{.024f,.043f,-.051f}*show;
        roll-=.29f*show;
        pitch+=.052f*show;
        if (fps.reloadT > 0) {  // the bolt is open while five rounds go in from above
          lift = smooth(.06f, .11f, rl) * (1 - smooth(.80f, .86f, rl));
          travel = smooth(.11f, .19f, rl) * (1 - smooth(.70f, .79f, rl));
        }
      }
      const mat4 G = mTrans(p) * rot(pitch, yaw, roll);
      vec3 pivot{0,.081f,-.001f};
      const mat4 action=mTrans(pivot-vec3{.081f*travel,0,0})*
                        mQuat(qaxis({1,0,0},-1.03f*lift))*mTrans(-pivot);
      // what moves on it
      const bool racking = pistol && fps.reloadT > 0 && fps.dry, open = racking ? rl < .80f : pistol && fps.mag[WP_PISTOL] == 0;
      float back = open ? 1 + (racking ? .16f * smooth(.75f, .79f, rl) : 0) : smooth(.075f, .025f, fabsf(sinceShot - .03f)) * (sinceShot < .1f ? 1 : 0);
      float cock = 0;
      if (smg && fps.reloadT > 0 && fps.dry) cock = smooth(.74f, .81f, rl) * (1 - smooth(.85f, .88f, rl));
      vec3 mo;       // the magazine: falls out, a new one comes up along the same line
      bool mag = true;
      const vec3 axis = pistol ? norm(vec3{-.247f, -.969f, 0}) : norm(vec3{.16f, -.98f, 0});
      if (fps.reloadT > 0) {
        const float fall = std::max(0.f, rl - .15f) * fps.reloadD;
        if (rl < .27f)
          mo = axis * std::min(.6f, .12f * sat(fall / .10f) + 3.2f * fall * fall), mag = fall < .32f;
        else
          mo = axis * (.150f * (1 - smooth(.44f, .555f, rl))) + vec3{-.10f, -.26f, -.12f} * (1 - smooth(.27f, .45f, rl));
      }
      const float pull = player.fireT > 0 ? 1.f-smooth(.045f,.118f,sinceShot) : 0.f;
      auto put_ = [&](int part, const mat4 &X) { Bodies::place(m, gBodies.gun[part], X); };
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
        MB g(&m);
        g.X = G;
        g.st = S(0x4a4e54, M_METAL, .46f, 0, .45f);  // heavy gunmetal receiver + feed cover
        g.roundBox({.07f, .068f, 0}, {.18f, .042f, .034f}, .006f);
        g.roundBox({.27f, .066f, 0}, {.12f, .026f, .024f}, .006f);  // vented barrel shroud
        g.st = S(0x3a3d42, M_METAL, .40f, 0, .55f);
        g.cyl({.22f, .082f, 0}, {.60f, .082f, 0}, .013f, .012f, 12);  // heavy barrel
        g.cyl({.58f, .082f, 0}, {.65f, .082f, 0}, .016f, .015f, 10);  // flash hider
        g.cyl({.22f, .054f, 0}, {.47f, .054f, 0}, .009f, .009f, 10);  // gas tube
        // carry handle, folded down to the left, out of the line of sight
        g.cyl({.105f, .098f, -.046f}, {.205f, .098f, -.046f}, .0075f, .0075f, 12);
        for (float x : {.112f, .198f}) g.cyl({x, .092f, -.030f}, {x, .098f, -.046f}, .0045f, .0045f, 8);
        g.box({.56f, .106f, 0}, {.006f, .018f, .004f});  // front sight post
        g.roundBox({-.08f, .108f, 0}, {.012f, .006f, .013f}, .002f);  // rear sight: an open notch
        for (float z : {-.0095f, .0095f}) g.box({-.08f, .119f, z}, {.003f, .007f, .0030f});
        // feed cover with its rail and latch, slots along the shroud, gas block, folded bipod, charging handle
        g.st = S(0x43474c, M_METAL, .50f, 0, .40f);
        g.roundBox({.065f, .108f, 0}, {.105f, .005f, .026f}, .003f);
        for (int k = 0; k < 11; k++) g.box({-.022f + k * .0165f, .1155f, 0}, {.0048f, .0032f, .0105f});
        g.cyl({-.036f, .104f, -.027f}, {-.036f, .104f, .027f}, .0045f, .0045f, 8);
        g.box({.205f, .066f, 0}, {.004f, .031f, .029f}), g.box({.392f, .068f, 0}, {.005f, .028f, .026f});
        g.st = S(0x0a0b0c, M_PLAIN, .95f);
        for (int k = 0; k < 7; k++)
          for (float z : {-.0238f, .0238f}) g.roundBox({.226f + k * .0245f, .072f, z}, {.0082f, .0060f, .0010f}, .0008f);
        for (float z : {-.0346f, .0346f}) g.roundBox({.055f, .062f, z}, {.040f, .0035f, .0008f}, .0006f);  // seam of the receiver
        g.st = S(0x565a60, M_METAL, .42f, 0, .55f);
        g.box({.475f, .068f, 0}, {.012f, .024f, .010f});
        for (float z : {-.017f, .017f}) {
          g.cyl({.468f, .046f, z}, {.255f, .036f, z * 1.25f}, .0050f, .0042f, 8);
          g.box({.250f, .036f, z * 1.25f}, {.010f, .004f, .006f});
        }
        for (float x : {-.045f, .012f, .125f, .165f}) g.cyl({x, .070f, -.0362f}, {x, .070f, .0362f}, .0036f, .0036f, 8);  // pins right through
        g.cyl({.030f, .084f, -.034f}, {.030f, .084f, -.058f}, .0042f, .0055f, 8);
        for (int k = 0; k < 3; k++) g.cyl({.595f + k * .017f, .082f, 0}, {.602f + k * .017f, .082f, 0}, .0178f, .0178f, 12);  // rings of the flash hider
        g.st = S(0x17191b, M_PLAIN, .90f);
        g.roundBox({-.292f, .052f, 0}, {.007f, .040f, .023f}, .004f);  // rubber butt plate
        g.st = S(0x33363a, M_PLAIN, .74f);  // polymer stock & pistol grip
        g.roundBox({-.18f, .055f, 0}, {.11f, .032f, .022f}, .008f);
        g.roundBox({-.02f, .002f, 0}, {.020f, .052f, .016f}, .006f);
        if (mag) {
          g.X = G * mTrans(mo);
          g.st = S(0x3a4232, M_PLAIN, .68f);  // olive 80-round box drum
          g.roundBox({.10f, -.030f, .008f}, {.052f, .062f, .048f}, .008f);
          g.st = S(0xc69e42, M_METAL, .28f, 0, .92f);  // brass belt strip into feed tray
          for (int k = 0; k < 4; k++) g.cyl({.075f + k * .014f, .036f, .032f}, {.075f + k * .014f, .056f, .022f}, .0042f, .0042f, 6);
        }
      } else if (rpg) {
        MB g(&m);
        g.X = G;
        g.st = S(0x353b32, M_METAL, .48f, 0, .65f);  // steel launch tube
        g.cyl({-.42f, .082f, 0}, {.48f, .082f, 0}, .024f, .024f, 16);
        g.cyl({-.52f, .082f, 0}, {-.41f, .082f, 0}, .042f, .024f, 16);  // rear venturi exhaust cone
        g.st = S(0x6c4829, M_WOOD, .68f);  // wooden heat shield around middle
        g.cyl({-.16f, .082f, 0}, {.22f, .082f, 0}, .031f, .031f, 14);
        g.st = S(0x24281f, M_METAL, .42f, 0, .75f);  // bands round the wood, the rim of the cone, the muzzle ring
        for (float x : {-.160f, -.060f, .115f, .216f}) g.cyl({x - .005f, .082f, 0}, {x + .005f, .082f, 0}, .0330f, .0330f, 18);
        g.cyl({-.527f, .082f, 0}, {-.517f, .082f, 0}, .0450f, .0450f, 18), g.cyl({.470f, .082f, 0}, {.486f, .082f, 0}, .0272f, .0272f, 18);
        g.st = S(0x060606, M_PLAIN, .98f);
        g.cyl({-.529f, .082f, 0}, {-.526f, .082f, 0}, .0385f, .0385f, 18);  // the dark throat
        g.st = S(0x26292c, M_METAL, .40f, 0, .80f);
        g.box({.10f, .049f, 0}, {.115f, .005f, .010f});  // trigger housing between the grips
        g.box({.300f, .110f, 0}, {.012f, .005f, .007f}),
        g.box({.060f, .115f, 0}, {.010f, .004f, .012f});  // rear notch
        for (float z : {-.0095f, .0095f}) g.box({.060f, .124f, z}, {.0025f, .007f, .0028f});
        g.X = G * mTrans({.09f, -.006f, 0});
        g.box({.020f, .096f, -.038f}, {.040f, .006f, .007f});  // side mount and the optic on it
        g.cyl({-.030f, .128f, -.046f}, {.095f, .128f, -.046f}, .0155f, .0155f, 14);
        g.cyl({.090f, .128f, -.046f}, {.122f, .128f, -.046f}, .0195f, .0195f, 14);
        g.cyl({.030f, .140f, -.046f}, {.030f, .153f, -.046f}, .0080f, .0075f, 10);
        g.box({.020f, .110f, -.044f}, {.016f, .009f, .006f});
        g.st = S(0x15171a, M_PLAIN, .92f);
        g.cyl({-.052f, .128f, -.046f}, {-.029f, .128f, -.046f}, .0190f, .0165f, 14);  // rubber eyecup
        g.X = G;
        g.st = S(0x202226, M_PLAIN, .75f);  // front & rear grips + leaf sight
        g.roundBox({-.01f, .010f, 0}, {.020f, .052f, .016f}, .005f);
        g.roundBox({.21f, .020f, 0}, {.018f, .044f, .015f}, .005f);
        g.box({.35f, .112f, 0}, {.005f, .008f, .010f}), g.box({.35f, .124f, 0}, {.002f, .009f, .0016f});  // front post
        const bool loaded = fps.mag[WP_RPG] > 0 || (fps.reloadT > 0 && rl > .48f);
        if (loaded) {
          const float ins = fps.reloadT > 0 ? (1.f - smooth(.48f, .82f, rl)) * .28f : 0.f;
          g.st = S(0x3a4a2e, M_METAL, .42f, 0, .55f);  // olive PG-7 warhead
          g.cyl({.46f + ins, .082f, 0}, {.56f + ins, .082f, 0}, .018f, .044f, 14);
          g.cyl({.56f + ins, .082f, 0}, {.72f + ins, .082f, 0}, .044f, .009f, 14);
          g.st = S(0x23291d, M_METAL, .45f, 0, .60f);  // crimped rings, and the stripe that tells what is inside
          for (float x : {.500f, .556f, .574f}) g.cyl({x + ins - .003f, .082f, 0}, {x + ins + .003f, .082f, 0}, x < .52f ? .031f : .0448f, x < .52f ? .031f : .0448f, 18);
          g.st = S(0xb8962c, M_PLAIN, .60f);
          g.cyl({.600f + ins, .082f, 0}, {.609f + ins, .082f, 0}, .0350f, .0328f, 18);
          g.st = S(0x9a9ea4, M_METAL, .28f, 0, .9f);  // nose fuze
          g.cyl({.71f + ins, .082f, 0}, {.75f + ins, .082f, 0}, .009f, .004f, 10);
        }
      } else {
        put_(Bodies::GU_SMG, G), put_(Bodies::GU_SBOLT, G * mTrans({-.075f * cock, 0, 0}));
        if (mag) put_(Bodies::GU_SMAG, G * mTrans(mo));
      }
      // hands, in the weapon's frame
      const Grip right = rifle ? grip({tune("wr.x", -.075f), tune("wr.y", .035f), tune("wr.z", .020f)}, {1.f, tune("wr.dy", -.10f), tune("wr.dz", .02f)}, {tune("wr.yx", -.15f), tune("wr.yy", .35f), .93f}) : grip({mg ? tune("mr.x", -.075f) : tune("r.x", pistol ? -.063f : -.056f), mg ? tune("mr.y", .000f) : tune("r.y", .006f), tune("r.z", .025f)}, {1.f, tune("r.dy", -.132f), tune("r.dz", .084f)}, {-.19f, 0, .98f});
      // The hands are fitted once, the first time the weapon is held still.
      const bool still = !gBodies.body.empty() && up > .5f && fps.reloadT <= 0 && !lever && !slide && !back && load <= 0 && !player.throwing() && hero.weapon == shown;
      Fit *const own = fit[shown];
      if (still && !own[1].done) own[1] = fitHand(around(m, mInv(G), right.w + right.x * .08f), right, P_TRIGGER, 1, 1, false);  // its thumb lies round the back of the grip
      const int closed = own[1].done ? P_RIGHT : P_TRIGGER;
      const size_t firstFinger=m.v.size();
      float hand=lever;
      if (rifle && fps.reloadT > 0) hand = smooth(0, .05f, rl) * (1 - smooth(.22f, .30f, rl)) + smooth(.60f, .69f, rl) * (1 - smooth(.88f, .96f, rl));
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
      Grip left = pistol ? grip({tune("l.x",-.056f), tune("l.y",-.008f), tune("l.z",-.052f)}, {1.f, tune("l.dy",-.20f), tune("l.dz",.11f)}, {.09f, 0, -1}) :
                   pump ? grip({tune("gl.x",.206f) - .082f * slide, tune("gl.y",-.020f), -.046f}, {.50f, .32f, .81f}, {0, -.94f, .35f}) :
                   rpg ? grip({tune("ql.x", .154f), tune("ql.y", .016f), tune("ql.z", -.025f)}, {1.f, -.132f, -.084f}, {-.19f, 0, -.98f}) :
                   mg ? grip({tune("ml.x", .270f), tune("ml.y", -.004f), tune("ml.z", -.046f)}, {.50f, .32f, .81f}, {0, -.94f, .35f}) :
                   grip({.188f, rifle ? -.010f : .000f, -.046f}, {.50f, .32f, .81f}, {0, -.94f, .35f});
      if (still && own[1].done && !own[0].done) own[0] = fitHand(around(m, mInv(G), left.w + left.x * .08f), left, pistol ? P_SUPPORT : rpg ? P_CLUB : P_UNDER, -1, 0, !pistol);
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
        if (!clip_.done && !gBodies.body.empty() && (pistol || shown == WP_SMG)) {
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
        glow(.02f, 0, .030f, {11, 8.2f, 4.6f}, .85f);
        for (int i = 0; i < 5; i++) glow(.035f + .034f * i, q.r(-.016f, .016f), .030f + .008f * i, vec3{5.2f, 2.1f, .55f} * (1 - .13f * i), .50f - .08f * i);
      }
      if (sinceShot < .06f)  // it lights the whole street corner for a moment and is gone
        R.light(fps.muzzle, vec3{1, .66f, .30f} * (tune("flash.light", rpg ? 34.f : pump || rifle ? 28.f : pistol ? 22.f : mg ? 18.f : 13.f) * (1 - sinceShot / .06f)), rpg ? 20 : 15);
      if (sinceShot == 0) {
        fx.burst(fps.muzzle + F*.06f, F*1.6f, rpg ? 7 : mg ? 3 : 2, rpg ? .65f : .28f, {.72f,.71f,.69f}, rpg ? .28f : .10f, rpg ? .09f : .033f, Fx::VAPOUR, -.3f, .7f);
        fx.add(fps.muzzle+F*.037f,F*.55f+Up*.30f+Rt*.08f,.42f+.18f*fps.hot,.018f,.13f,
               {.79f,.79f,.78f},.11f+.09f*fps.hot,Fx::VAPOUR,-.38f,1.75f);
      }
      if (mg && fps.hot > .45f && fmodf(t * 9.f, 1.f) < dt * 9.f) {  // hot barrel smoke after sustained MG burst
        fx.add(fps.muzzle + F * .02f, Up * .45f + F * .12f, .65f, .022f, .16f, {.74f, .74f, .76f}, .09f * fps.hot, Fx::VAPOUR, -.25f, 1.4f);
      }
      if ((!rifle && !pump && !rpg && sinceShot==0) || ejectNow) shell(G, F, Up, Rt, v.eye, k, pistol, s.vel);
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
        hold(b, put(B, grip({-.012f, -.078f, .034f}, {.10f, 1, -.12f}, {-.25f, .1f, 1})), P_CLUB, 1);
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
    if (up <= .01f || (rifle && hero.weapon==WP_RIFLE && player.aimW>.72f)) return;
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
    brass[nextBrass++%28]={p,vel+Rt*r.r(1.45f,2.1f)+U*r.r(1.25f,1.85f)-F*r.r(.16f,.48f),0,r.r(0,TAU),hero.weapon==WP_SHOTGUN?.058f:hero.weapon==WP_MG?.046f:hero.weapon==WP_RIFLE?.049f:.019f,0};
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
    if (!car && hero.weapon==WP_RIFLE && ads>.72f) {
      // Mask the existing zoomed view. No second camera or render target.
      // A moving shadow inside the ocular lens. Keep the centre on the camera ray.
      const float r=Y*lerp(.83f,.91f,smooth(.72f,.99f,ads));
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
      for(float s:{-1.f,1.f}) {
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
    const float h = std::max(1 - fps.hitT / .20f, 1 - fps.killT / .38f);
    if (h > 0) {
      const bool kill = fps.killT < .38f;
      const vec4 c = kill ? vec4{1, .22f, .14f, h} : fps.head ? vec4{1, .78f, .25f, h} : vec4{1, 1, 1, h};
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

static void holdRim(int side, vec3 p, vec3 out, vec3 up, vec3 back, float R, vec3 &wrist, Bodies::Rot &r, float bend[4][3], vec3 thumb[5]) {
  // Solved once for each wheel, in the rim's own frame: x away from the hub, y along the rim, z to the driver. The spokes are left out.
  static std::map<int, Viewmodel::Fit> known;
  Viewmodel::Fit &f = known[(int)lroundf(R * 1000) * 2 + side];
  if (!f.done) {
    Surface rim;
    const float thick = R * .075f;
    auto at = [&](int i, int j) {
      const float a = (i - 16) * .05f, b = j * TAU / 12;
      return vec3{(R + thick * cosf(b)) * cosf(a) - R, (R + thick * cosf(b)) * sinf(a), thick * sinf(b)};
    };
    for (int i = 0; i < 32; i++)
      for (int j = 0; j < 12; j++) rim.add(at(i, j), at(i + 1, j), at(i + 1, j + 1), {}, .16f), rim.add(at(i, j), at(i + 1, j + 1), at(i, j + 1), {}, .16f);
    const vec3 y = norm(vec3{tune("rim.out", .70f), 0, tune("rim.back", .70f)}), x = cross(y, vec3{0, 1, 0});
    f = Viewmodel::fitHand(rim, Viewmodel::grip(y * .030f - x * tune("rim.in", .062f), x, y), Viewmodel::P_CLUB, side ? 1 : -1, 0, true);
  }
  auto world = [&](vec3 v) { return out * v.x + up * v.y + back * v.z; };
  const vec3 x = world(f.g.x), y = world(f.g.y);
  wrist = p + world(f.g.w - f.g.x * Viewmodel::CREASE);
  r = {x, y, cross(x, y) * (side ? -1.f : 1.f)};
  memcpy(bend, f.f.bend, sizeof f.f.bend);
  for (int i = 0; i < 5; i++) thumb[i] = f.f.thumb[i];
}
// A handlebar, from above and behind: out is up, off the bar; solved once for each hand and thickness R.
static void holdBar(int side, vec3 p, vec3 out, vec3 left, vec3 back, vec3 &wrist, Bodies::Rot &r, float bend[4][3], vec3 thumb[5], float R) {
  static std::map<int, Viewmodel::Fit> known;
  Viewmodel::Fit &f = known[(int)lroundf(R * 10000) * 2 + side];
  if (!f.done) {
    Surface bar;
    auto at = [&](int i, int j) { return vec3{R * cosf(j * TAU / 14), -.09f + .018f * i, R * sinf(j * TAU / 14)}; };
    for (int i = 0; i < 10; i++)
      for (int j = 0; j < 14; j++) bar.add(at(i, j), at(i + 1, j), at(i + 1, j + 1), {}, .16f), bar.add(at(i, j), at(i + 1, j + 1), at(i, j + 1), {}, .16f);
    const vec3 y = norm(vec3{1, 0, tune("bar.tip", -.35f)}), x = cross(vec3{0, 1, 0}, y);
    f = Viewmodel::fitHand(bar, Viewmodel::grip(y * (R + .0145f) - x * tune("bar.in", .066f), x, y), Viewmodel::P_CLUB, side ? 1 : -1, 0, true);
  }
  auto world = [&](vec3 v) { return out * v.x + left * v.y + back * v.z; };
  const vec3 x = world(f.g.x), y = world(f.g.y);
  wrist = p + world(f.g.w - f.g.x * Viewmodel::CREASE);
  r = {x, y, cross(x, y) * (side ? -1.f : 1.f)};
  memcpy(bend, f.f.bend, sizeof f.f.bend);
  for (int i = 0; i < 5; i++) thumb[i] = f.f.thumb[i];
}
