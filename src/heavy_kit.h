// The machine gun and the rocket launcher, one drawing for the hands in front of the eye and for everybody else.
// x along the barrel, y up, z to the right, metres. The parts below (slab, lathe) serve any other weapon or tool as well.
struct HeavyKit {
  enum { STEEL = 13, LENS = 14, POLYMER = 15, TIMBER = 16 };  // slots of the shader's branch for people and what they hold
  static Finish F(unsigned hex, int slot, float rough, float wear = .12f) { return S(hex, M_PERSON, rough, slot / 255.f, wear); }
  struct P { float x, y, r = 0; };  // a corner of an outline and how far it is rounded
  static void tri(MB &g, uint32_t a, uint32_t b, uint32_t c) {  // whichever way round agrees with the normals
    const auto &v = g.out->v;
    if (dot(cross(v[b].p - v[a].p, v[c].p - v[a].p), v[a].n + v[b].n + v[c].n) < 0) std::swap(b, c);
    g.tri(a, b, c);
  }
  static std::vector<vec2> outline(const std::vector<P> &p) {
    std::vector<vec2> o;
    const int n = (int)p.size();
    for (int i = 0; i < n; i++) {
      const vec2 c{p[i].x, p[i].y}, a{p[(i + n - 1) % n].x, p[(i + n - 1) % n].y}, b{p[(i + 1) % n].x, p[(i + 1) % n].y};
      const float la = hypotf(a.x - c.x, a.y - c.y), lb = hypotf(b.x - c.x, b.y - c.y), r = std::min(p[i].r, .45f * std::min(la, lb));
      if (r <= 0) { o.push_back(c); continue; }
      const vec2 s{c.x + (a.x - c.x) * r / la, c.y + (a.y - c.y) * r / la}, e{c.x + (b.x - c.x) * r / lb, c.y + (b.y - c.y) * r / lb};
      for (int k = 0; k <= 4; k++) {
        const float t = k / 4.f, u = 1 - t;
        o.push_back({u * u * s.x + 2 * u * t * c.x + t * t * e.x, u * u * s.y + 2 * u * t * c.y + t * t * e.y});
      }
    }
    return o;
  }
  // An outline in x and y, given counter-clockwise, as thick as 2 hz, its edges broken by a bevel on which the finish is worn off.
  static void slab(MB &g, const std::vector<P> &pts, float z, float hz, float bevel, float worn = .85f) {
    const std::vector<vec2> o = outline(pts);
    const int n = (int)o.size();
    std::vector<vec2> en(n), in(n);
    for (int i = 0; i < n; i++) {
      const vec2 d{o[(i + 1) % n].x - o[i].x, o[(i + 1) % n].y - o[i].y};
      const float l = std::max(hypotf(d.x, d.y), 1e-6f);
      en[i] = {d.y / l, -d.x / l};
    }
    for (int i = 0; i < n; i++) {
      const vec2 a = en[(i + n - 1) % n], b = en[i];
      const float k = bevel / std::max(1 + a.x * b.x + a.y * b.y, .35f);
      in[i] = {o[i].x - (a.x + b.x) * k, o[i].y - (a.y + b.y) * k};
    }
    auto soft = [&](int i, int edge) {  // rounded corners shade round, real corners stay sharp
      const vec2 a = en[(i + n - 1) % n], b = en[i], e = en[edge];
      return a.x * b.x + a.y * b.y > .80f ? norm(vec3{a.x + b.x, a.y + b.y, 0}) : vec3{e.x, e.y, 0};
    };
    const Finish keep = g.st;
    float run = 0;
    for (int i = 0; i < n; i++) {
      const int j = (i + 1) % n;
      const vec3 na = soft(i, i), nb = soft(j, i);
      const float l = hypotf(o[j].x - o[i].x, o[j].y - o[i].y), w = hz - bevel;
      g.st = keep;
      const uint32_t a = g.vert({o[i].x, o[i].y, z - w}, na, {run, -w}), b = g.vert({o[j].x, o[j].y, z - w}, nb, {run + l, -w}), c = g.vert({o[j].x, o[j].y, z + w}, nb, {run + l, w}),
                     d = g.vert({o[i].x, o[i].y, z + w}, na, {run, w});
      tri(g, a, b, c), tri(g, a, c, d);
      if (bevel > 0) {
        g.st.param = worn;
        for (float s : {-1.f, 1.f}) {
          const vec3 k{0, 0, s};
          const uint32_t p = g.vert({o[i].x, o[i].y, z + s * w}, na + k * .5f, {run, 0}), q = g.vert({o[j].x, o[j].y, z + s * w}, nb + k * .5f, {run + l, 0}),
                         r = g.vert({in[j].x, in[j].y, z + s * hz}, nb * .5f + k, {run + l, bevel}), t = g.vert({in[i].x, in[i].y, z + s * hz}, na * .5f + k, {run, bevel});
          tri(g, p, q, r), tri(g, p, r, t);
        }
      }
      run += l;
    }
    g.st = keep;
    // the two faces: ears cut off one by one
    std::vector<int> left(n);
    for (int i = 0; i < n; i++) left[i] = i;
    const uint32_t f0 = (uint32_t)g.out->v.size();
    for (float s : {-1.f, 1.f})
      for (int i = 0; i < n; i++) g.vert({in[i].x, in[i].y, z + s * hz}, {0, 0, s}, {in[i].x, in[i].y});
    auto side = [&](int a, int b, int c) { return (in[b].x - in[a].x) * (in[c].y - in[a].y) - (in[b].y - in[a].y) * (in[c].x - in[a].x); };
    for (int guard = 0; left.size() > 2 && guard < 4 * n; guard++) {
      const int m = (int)left.size(), i = guard % m, a = left[(i + m - 1) % m], b = left[i], c = left[(i + 1) % m];
      bool ear = side(a, b, c) > 0;
      for (int q : left) ear = ear && (q == a || q == b || q == c || side(a, b, q) < 0 || side(b, c, q) < 0 || side(c, a, q) < 0);
      if (!ear && guard < 3 * n) continue;
      for (int k = 0; k < 2; k++) tri(g, f0 + k * n + a, f0 + k * n + b, f0 + k * n + c);
      left.erase(left.begin() + i);
    }
  }
  static void block(MB &g, vec3 c, vec3 h, float bevel, float worn = .85f) {
    slab(g, {{c.x - h.x, c.y - h.y}, {c.x + h.x, c.y - h.y}, {c.x + h.x, c.y + h.y}, {c.x - h.x, c.y + h.y}}, c.z, h.z, bevel, worn);
  }
  // Turned on a lathe: x and radius along the axis through y, z. Gentle changes of slope shade smooth, steep ones are edges.
  static void lathe(MB &g, const std::vector<vec2> &p, float y, float z, int seg = 24, float a0 = 0, float a1 = TAU) {
    const int n = (int)p.size();
    auto slope = [&](int i) { const float dx = p[i + 1].x - p[i].x, dr = p[i + 1].y - p[i].y, l = std::max(hypotf(dx, dr), 1e-6f); return vec2{-dr / l, dx / l}; };
    float run = 0;
    for (int i = 0; i + 1 < n; i++) {
      const vec2 s = slope(i);
      vec2 e[2] = {s, s};
      if (i > 0)
        if (const vec2 q = slope(i - 1); q.x * s.x + q.y * s.y > .80f) e[0] = {q.x + s.x, q.y + s.y};
      if (i + 2 < n)
        if (const vec2 q = slope(i + 1); q.x * s.x + q.y * s.y > .80f) e[1] = {q.x + s.x, q.y + s.y};
      const float l = hypotf(p[i + 1].x - p[i].x, p[i + 1].y - p[i].y);
      const uint32_t base = (uint32_t)g.out->v.size();
      for (int k = 0; k <= seg; k++) {
        const float a = a0 + (a1 - a0) * k / seg, c = cosf(a), d = sinf(a), r = std::max(p[i].y, p[i + 1].y);
        for (int q = 0; q < 2; q++) g.vert({p[i + q].x, y + p[i + q].y * c, z + p[i + q].y * d}, norm(vec3{e[q].x, e[q].y * c, e[q].y * d}), {run + q * l, a * r});
      }
      for (int k = 0; k < seg; k++) {
        const uint32_t b = base + k * 2;
        if (p[i].y > 1e-5f) tri(g, b, b + 2, b + 1);
        if (p[i + 1].y > 1e-5f) tri(g, b + 2, b + 3, b + 1);
      }
      run += l;
    }
  }
  static void rivet(MB &g, float x, float y, float z, float r, float h) {  // a domed head on either side
    const mat4 X = g.X;
    const Finish keep = g.st;
    g.st.param = .7f;
    for (float s : {-1.f, 1.f}) g.X = X * mTrans({x, y, s * z}) * mQuat(qaxis({0, 1, 0}, -s * PI / 2)), lathe(g, {{0, r}, {h * .5f, r * .92f}, {h, r * .5f}, {h * 1.1f, 0}}, 0, 0, 10);
    g.X = X, g.st = keep;
  }
  static void emit(Mesh &m, const Mesh &part, const mat4 &X) {
    const uint32_t base = (uint32_t)m.v.size();
    m.v.reserve(m.v.size() + part.v.size());
    for (Vtx v : part.v) v.p = xform(X, v.p), v.n = xdir(X, v.n), m.v.push_back(v);
    for (uint32_t i : part.i) m.i.push_back(base + i);
  }

  Mesh mg, mgBox, rpg, rocket;
  HeavyKit() { machineGun(), ammoBox(), launcher(), warhead(); }

  void machineGun() {
    MB g(&mg);
    const Finish black = F(0x2c2e31, STEEL, .46f, .16f), dark = F(0x222427, STEEL, .40f, .22f), poly = F(0x26282a, POLYMER, .66f, .08f), hole = F(0x050505, POLYMER, .95f, 0);
    g.st = black;  // receiver: pressed steel, riveted
    slab(g, {{-.108f, .034f, .004f}, {.150f, .030f, .006f}, {.240f, .040f, .004f}, {.240f, .092f, .003f}, {-.108f, .092f, .006f}}, 0, .0270f, .0022f);
    slab(g, {{-.092f, .0555f}, {.232f, .0555f}, {.232f, .0615f}, {-.092f, .0615f}}, 0, .0296f, .0014f);  // rail the bolt runs on
    slab(g, {{-.085f, .069f, .003f}, {.000f, .069f, .003f}, {.000f, .085f, .003f}, {-.085f, .085f, .003f}}, 0, .0284f, .0012f, .5f);
    slab(g, {{.172f, .066f, .003f}, {.228f, .066f, .003f}, {.228f, .087f, .003f}, {.172f, .087f, .003f}}, 0, .0288f, .0012f, .5f);
    g.st = hole;
    block(g, {.092f, .073f, .0268f}, {.036f, .0085f, .0010f}, .0004f, 0);  // where the empties fly out
    g.st = dark;
    slab(g, {{.054f, .0815f}, {.132f, .0815f}, {.128f, .0860f}, {.058f, .0860f}}, .0300f, .0040f, .0010f);
    for (float x : {-.078f, -.030f, .018f, .160f, .205f}) rivet(g, x, .046f, .0270f, .0032f, .0016f);
    for (float x : {-.060f, .186f, .216f}) rivet(g, x, .077f, .0284f, .0026f, .0014f);
    g.st = black;  // tray and cover, the cover pressed with ribs, the rail on it
    slab(g, {{.030f, .0880f}, {.152f, .0880f}, {.152f, .0945f}, {.030f, .0945f}}, -.0050f, .0330f, .0012f);
    slab(g, {{-.078f, .0925f, .002f}, {.166f, .0925f, .002f}, {.174f, .1000f, .003f}, {.160f, .1110f, .005f}, {-.054f, .1110f, .008f}, {-.078f, .1030f, .004f}}, 0, .0258f, .0034f, .7f);
    for (float z : {-.0195f, .0195f}) slab(g, {{-.045f, .1090f}, {.150f, .1090f}, {.144f, .1127f}, {-.040f, .1127f}}, z, .0032f, .0010f);
    g.st = dark;
    slab(g, {{-.030f, .1090f}, {.150f, .1090f}, {.150f, .1140f}, {-.030f, .1140f}}, 0, .0078f, .0008f);
    for (int k = 0; k < 13; k++) slab(g, {{-.0285f + k * .0140f, .1135f}, {-.0205f + k * .0140f, .1135f}, {-.0212f + k * .0140f, .1185f}, {-.0278f + k * .0140f, .1185f}}, 0, .0105f, .0013f);
    latheAcross(g, -.066f, .1000f, .0300f, .0050f);  // latch of the cover
    block(g, {-.080f, .1080f, 0}, {.011f, .0050f, .0125f}, .0012f);  // rear sight: an open notch between two ears, a drum on the side
    for (float z : {-.0095f, .0095f}) slab(g, {{-.0840f, .1110f}, {-.0760f, .1110f}, {-.0772f, .1346f, .001f}, {-.0826f, .1346f, .001f}}, z, .0030f, .0007f);
    lathe(g, {{-.0880f, 0}, {-.0880f, .0052f}, {-.0720f, .0052f}, {-.0720f, 0}}, .1090f, .0175f, 14);
    // barrel, its heat shield, gas tube and block
    g.st = F(0x25272a, STEEL, .34f, .20f);
    lathe(g, {{.225f, .0158f}, {.250f, .0158f}, {.252f, .0132f}, {.400f, .0124f}, {.402f, .0148f}, {.412f, .0148f}, {.414f, .0108f}, {.558f, .0100f}, {.560f, .0128f}, {.576f, .0128f}, {.578f, .0110f}, {.590f, .0110f}, {.592f, .0146f}, {.644f, .0140f}, {.650f, .0122f}, {.650f, .0066f}}, .082f, 0, 26);
    g.st = hole;
    lathe(g, {{.650f, .0068f}, {.6495f, 0}}, .082f, 0, 14);
    const mat4 X = g.X;
    for (int k = 0; k < 6; k++) g.X = X * mTrans({0, .082f, 0}) * mQuat(qaxis({1, 0, 0}, (k + .5f) * TAU / 6)), block(g, {.618f, .01385f, 0}, {.017f, .0008f, .0017f}, .0003f, 0);  // slots of the flash hider
    g.X = X, g.st = black;
    lathe(g, {{.246f, .0205f}, {.398f, .0195f}}, .082f, 0, 18, -1.35f, 1.35f);
    lathe(g, {{.246f, .0190f}, {.246f, .0205f}}, .082f, 0, 18, -1.35f, 1.35f), lathe(g, {{.398f, .0195f}, {.398f, .0180f}}, .082f, 0, 18, -1.35f, 1.35f);
    g.st = hole;
    for (int k = 0; k < 6; k++)
      for (float a : {-.95f, 0.f, .95f}) g.X = X * mTrans({.264f + k * .0232f, .082f, 0}) * mQuat(qaxis({1, 0, 0}, a)), slab(g, {{-.0072f, .0186f}, {.0072f, .0186f}, {.0072f, .0208f - k * .00015f}, {-.0072f, .0208f - k * .00015f}}, 0, .0036f, .0002f, 0);
    g.X = X, g.st = dark;
    lathe(g, {{.236f, .0086f}, {.458f, .0086f}, {.460f, .0118f}, {.468f, .0118f}, {.469f, .0100f}, {.496f, .0100f}, {.500f, .0085f}, {.500f, 0}}, .054f, 0, 18);
    slab(g, {{.468f, .046f, .004f}, {.492f, .046f, .004f}, {.488f, .084f, .003f}, {.484f, .098f, .004f}, {.474f, .098f, .004f}, {.470f, .084f, .003f}}, 0, .0100f, .0016f);
    slab(g, {{.546f, .088f, .002f}, {.574f, .088f, .002f}, {.568f, .1130f, .002f}, {.552f, .1130f, .002f}}, 0, .0080f, .0014f);  // front sight: a post between two ears
    lathePost(g, .560f, .1120f, .1337f, .0015f);
    for (float z : {-.0085f, .0085f}) slab(g, {{.553f, .1110f}, {.567f, .1110f}, {.563f, .1335f, .002f}, {.557f, .1335f, .002f}}, z, .0013f, .0005f);
    // forend with its ribs, folded bipod below, carrying handle folded down to the left
    g.st = poly;
    slab(g, {{.242f, .040f, .005f}, {.394f, .043f, .010f}, {.394f, .0800f, .004f}, {.242f, .0840f, .004f}}, 0, .0238f, .0065f, .25f);
    for (int k = 0; k < 9; k++) block(g, {.258f + k * .0150f, .0620f, 0}, {.0036f, .0120f, .0246f}, .0012f, .3f);
    g.st = dark;
    for (float z : {-.017f, .017f}) {
      g.cyl({.468f, .046f, z}, {.360f, .0408f, z * 1.14f}, .0052f, .0052f, 12), g.cyl({.362f, .0409f, z * 1.13f}, {.255f, .036f, z * 1.25f}, .0040f, .0040f, 12);
      block(g, {.250f, .036f, z * 1.25f}, {.0100f, .0036f, .0060f}, .0014f);
    }
    for (float x : {.112f, .198f}) g.cyl({x, .092f, -.028f}, {x, .098f, -.046f}, .0042f, .0042f, 10);
    g.st = poly;
    lathe(g, {{.103f, 0}, {.104f, .0060f}, {.108f, .0080f}, {.130f, .0086f}, {.155f, .0080f}, {.180f, .0086f}, {.202f, .0080f}, {.206f, .0060f}, {.207f, 0}}, .098f, -.046f, 16);
    // charging handle on the right, trigger and guard
    g.st = dark;
    block(g, {.030f, .0585f, .0330f}, {.0100f, .0055f, .0050f}, .0014f);
    g.cyl({.030f, .0585f, .036f}, {.030f, .0585f, .056f}, .0044f, .0052f, 12);
    g.tube({{.002f, .034f, 0}, {.005f, .012f, 0}, {.014f, .002f, 0}, {.036f, .000f, 0}, {.050f, .008f, 0}, {.056f, .032f, 0}}, .0024f, 8);
    slab(g, {{.021f, .008f, .002f}, {.026f, .010f, .002f}, {.025f, .034f}, {.016f, .034f}}, 0, .0032f, .0010f);
    // stock with its rubber plate, pistol grip
    g.st = poly;
    slab(g, {{-.300f, .012f, .006f}, {-.235f, .018f, .014f}, {-.158f, .036f, .018f}, {-.104f, .038f, .003f}, {-.104f, .089f, .003f}, {-.140f, .094f, .010f}, {-.300f, .094f, .010f}}, 0, .0190f, .0055f, .22f);
    slab(g, {{-.285f, .034f, .008f}, {-.232f, .038f, .010f}, {-.175f, .056f, .008f}, {-.175f, .076f, .006f}, {-.285f, .076f, .006f}}, 0, .0200f, .0012f, .2f);
    slab(g, {{-.043f, -.046f, .008f}, {-.008f, -.050f, .008f}, {.000f, .036f, .004f}, {-.040f, .036f, .004f}}, 0, .0160f, .0055f, .22f);
    for (int k = 0; k < 6; k++) block(g, {-.0245f, -.030f + k * .0088f, 0}, {.0120f, .0016f, .0164f}, .0008f, .2f);
    g.st = F(0x121314, POLYMER, .92f, 0);
    slab(g, {{-.309f, .008f, .005f}, {-.299f, .008f, .002f}, {-.299f, .098f, .002f}, {-.309f, .098f, .008f}}, 0, .0212f, .0030f, 0);
    for (int k = 0; k < 7; k++) block(g, {-.3092f, .020f + k * .0110f, 0}, {.0012f, .0022f, .0180f}, .0005f, 0);
    // What the eye is right behind when aiming: a ribbed rubber cheek rest, screwed down, and the loop of the sling.
    slab(g, {{-.286f, .0915f, .002f}, {-.166f, .0915f, .002f}, {-.172f, .0975f, .003f}, {-.280f, .0975f, .003f}}, 0, .0150f, .0030f, .2f);
    for (int k = 0; k < 15; k++) block(g, {-.274f + k * .0070f, .0978f, 0}, {.0020f, .0010f, .0125f}, .0007f, 0);
    g.st = F(0x54575b, STEEL, .42f, .30f);
    for (float x : {-.292f, -.158f}) lathePost(g, x, .0935f, .0962f, .0032f);
    g.tube({{-.148f, .088f, .0180f}, {-.148f, .092f, .0290f}, {-.128f, .092f, .0290f}, {-.128f, .088f, .0180f}}, .0016f, 8);
  }
  static void latheAcross(MB &g, float x, float y, float hz, float r) {
    const mat4 X = g.X;
    g.X = X * mTrans({x, y, 0}) * mQuat(qaxis({0, 1, 0}, PI / 2)), lathe(g, {{-hz, 0}, {-hz, r * .8f}, {-hz + .0015f, r}, {hz - .0015f, r}, {hz, r * .8f}, {hz, 0}}, 0, 0, 14), g.X = X;
  }
  static void lathePost(MB &g, float x, float y0, float y1, float r) {
    const mat4 X = g.X;
    g.X = X * mTrans({x, y0, 0}) * mQuat(qaxis({0, 0, 1}, PI / 2)), lathe(g, {{0, r * 1.6f}, {(y1 - y0) * .4f, r * 1.5f}, {(y1 - y0) * .45f, r}, {y1 - y0, r}, {y1 - y0, 0}}, 0, 0, 10), g.X = X;
  }
  static void cartridge(MB &g, float x, float y, float z) {
    g.st = F(0xb98a3c, STEEL, .26f, 0);
    lathe(g, {{x, 0}, {x, .0044f}, {x + .0014f, .0048f}, {x + .0020f, .0041f}, {x + .0032f, .0048f}, {x + .0370f, .0046f}, {x + .0405f, .0033f}, {x + .0460f, .0032f}}, y, z, 12);
    g.st = F(0xa35a34, STEEL, .30f, 0);
    lathe(g, {{x + .0460f, .0029f}, {x + .0510f, .0025f}, {x + .0560f, .0012f}, {x + .0575f, 0}}, y, z, 12);
    g.st = F(0x33343a, STEEL, .42f, .3f);  // link
    lathe(g, {{x + .0110f, .0047f}, {x + .0110f, .0056f}, {x + .0200f, .0056f}, {x + .0200f, .0047f}}, y, z, 12);
  }
  void ammoBox() {
    MB g(&mgBox);
    g.st = F(0x444a32, POLYMER, .62f, .30f);
    slab(g, {{.044f, -.092f, .010f}, {.156f, -.092f, .010f}, {.156f, .020f, .004f}, {.044f, .020f, .004f}}, .006f, .0460f, .0060f, .7f);
    slab(g, {{.041f, .012f, .003f}, {.159f, .012f, .003f}, {.159f, .027f, .005f}, {.041f, .027f, .005f}}, .006f, .0480f, .0028f, .8f);  // lid
    for (float y : {-.074f, -.054f, -.034f, -.014f}) slab(g, {{.058f, y - .0035f, .003f}, {.142f, y - .0035f, .003f}, {.142f, y + .0035f, .003f}, {.058f, y + .0035f, .003f}}, .006f, .0482f, .0016f, .6f);
    g.st = F(0x2a2c2e, STEEL, .42f, .4f);
    block(g, {.160f, .006f, .006f}, {.0022f, .0140f, .0120f}, .0008f), block(g, {.100f, .0290f, .006f}, {.0300f, .0030f, .0200f}, .0012f);
    for (int k = 0; k < 8; k++) {
      const float u = k / 7.f;
      cartridge(g, .064f, lerp(.0250f, .0905f, u), -.0350f - .0085f * sinf(PI * u));
    }
  }
  void launcher() {
    MB g(&rpg);
    const Finish tube = F(0x33372c, STEEL, .50f, .26f), black = F(0x232528, STEEL, .42f, .22f), hole = F(0x050505, POLYMER, .95f, 0), grip = F(0x35211a, POLYMER, .40f, .10f);
    g.st = tube;
    lathe(g, {{-.527f, .0400f}, {-.527f, .0440f}, {-.518f, .0445f}, {-.514f, .0405f}, {-.490f, .0350f}, {-.460f, .0300f}, {-.425f, .0262f}, {-.395f, .0250f}, {-.330f, .0250f}, {-.324f, .0278f}, {-.300f, .0288f}, {-.185f, .0288f}, {-.166f, .0262f}}, .082f, 0, 32);
    lathe(g, {{.218f, .0250f}, {.236f, .0232f}, {.330f, .0226f}, {.466f, .0226f}, {.468f, .0266f}, {.486f, .0266f}, {.486f, .0200f}}, .082f, 0, 30);
    g.st = hole;
    lathe(g, {{-.527f, .0400f}, {-.500f, .0300f}, {-.480f, 0}}, .082f, 0, 24), lathe(g, {{.486f, .0202f}, {.480f, 0}}, .082f, 0, 20);
    g.st = F(0x6a4a30, TIMBER, .50f, .2f);  // heat shield of laminated wood in two halves
    lathe(g, {{-.162f, .0262f}, {-.162f, .0305f}, {-.154f, .0326f}, {-.080f, .0332f}, {.020f, .0336f}, {.120f, .0332f}, {.208f, .0326f}, {.216f, .0305f}, {.216f, .0262f}}, .082f, 0, 36);
    g.st = hole;
    for (float z : {-.0330f, .0330f}) block(g, {.026f, .082f, z}, {.176f, .0006f, .0008f}, .0001f, 0);
    g.st = black;
    for (float x : {-.140f, -.050f, .108f, .196f}) lathe(g, {{x - .0055f, .0320f}, {x - .0050f, .0345f}, {x + .0050f, .0345f}, {x + .0055f, .0320f}}, .082f, 0, 32), block(g, {x, .1165f, .010f}, {.0040f, .0020f, .0050f}, .0008f);
    // trigger housing, trigger, guard, hammer
    slab(g, {{-.036f, .046f, .004f}, {.150f, .046f, .006f}, {.142f, .058f, .003f}, {-.030f, .060f, .003f}}, 0, .0105f, .0018f);
    g.tube({{.012f, .046f, 0}, {.016f, .022f, 0}, {.026f, .012f, 0}, {.050f, .012f, 0}, {.062f, .024f, 0}, {.066f, .046f, 0}}, .0025f, 8);
    slab(g, {{.034f, .018f, .002f}, {.039f, .020f, .002f}, {.038f, .047f}, {.029f, .047f}}, 0, .0034f, .0010f);
    rivet(g, -.015f, .052f, .0105f, .0034f, .0016f), rivet(g, .095f, .052f, .0105f, .0034f, .0016f);
    slab(g, {{-.052f, .042f, .003f}, {-.040f, .040f, .003f}, {-.032f, .056f}, {-.044f, .060f, .003f}}, 0, .0040f, .0012f);
    // folding sights
    block(g, {.060f, .1150f, 0}, {.0110f, .0036f, .0125f}, .0012f);
    for (float z : {-.0095f, .0095f}) slab(g, {{.0565f, .1170f}, {.0635f, .1170f}, {.0625f, .1310f, .001f}, {.0575f, .1310f, .001f}}, z, .0028f, .0006f);
    block(g, {.350f, .1080f, 0}, {.0090f, .0045f, .0090f}, .0014f), lathePost(g, .350f, .1110f, .1330f, .0015f);
    // grips of brown moulding
    g.st = grip;
    slab(g, {{-.036f, -.040f, .009f}, {-.002f, -.043f, .009f}, {.010f, .046f, .004f}, {-.028f, .046f, .004f}}, 0, .0160f, .0055f, .3f);
    slab(g, {{.192f, -.022f, .008f}, {.226f, -.024f, .008f}, {.228f, .056f, .004f}, {.193f, .056f, .004f}}, 0, .0150f, .0055f, .3f);
    for (int k = 0; k < 6; k++) block(g, {-.0165f + k * .0016f, -.026f + k * .0095f, 0}, {.0120f, .0016f, .0163f}, .0008f, .3f);
    for (int k = 0; k < 6; k++) block(g, {.2100f, -.010f + k * .0095f, 0}, {.0115f, .0016f, .0153f}, .0008f, .3f);
    // the optic on its side mount: housing, bellows at the eye, hooded lens, lamp and drums
    g.X = mTrans({.09f, -.006f, 0}), g.st = black;
    block(g, {.020f, .096f, -.036f}, {.040f, .0055f, .0090f}, .0018f);
    slab(g, {{-.004f, .100f, .002f}, {.044f, .100f, .002f}, {.040f, .116f}, {.000f, .116f}}, -.0445f, .0060f, .0014f);
    lathe(g, {{-.032f, 0}, {-.032f, .0150f}, {-.020f, .0160f}, {.006f, .0160f}, {.010f, .0178f}, {.050f, .0178f}, {.054f, .0158f}, {.084f, .0158f}, {.088f, .0196f}, {.122f, .0200f}, {.122f, .0178f}, {.112f, .0170f}}, .128f, -.046f, 28);
    for (float x : {.022f, .038f}) lathePostAt(g, x, .1440f, -.046f, .0075f, .0100f);
    lathe(g, {{.012f, 0}, {.012f, .0060f}, {.046f, .0060f}, {.046f, 0}}, .128f, -.0665f, 14);
    g.st = F(0x101418, LENS, .05f, 0);
    lathe(g, {{.112f, .0172f}, {.114f, .0100f}, {.1145f, 0}}, .128f, -.046f, 22);
    lathe(g, {{-.0325f, 0}, {-.0322f, .0100f}}, .128f, -.046f, 18);
    g.st = F(0x141516, POLYMER, .92f, 0);
    lathe(g, {{-.028f, .0150f}, {-.031f, .0178f}, {-.034f, .0158f}, {-.037f, .0184f}, {-.040f, .0162f}, {-.043f, .0188f}, {-.050f, .0196f}, {-.052f, .0184f}, {-.050f, .0150f}, {-.034f, .0110f}}, .128f, -.046f, 24);
  }
  static void lathePostAt(MB &g, float x, float y, float z, float r, float h) {
    const mat4 X = g.X;
    g.X = X * mTrans({x, y, z}) * mQuat(qaxis({0, 0, 1}, PI / 2)), lathe(g, {{0, r}, {h * .8f, r}, {h, r * .85f}, {h, 0}}, 0, 0, 16), g.X = X;
  }
  void warhead() {
    MB g(&rocket);
    g.st = F(0x4c5434, STEEL, .48f, .10f);
    lathe(g, {{.470f, .0195f}, {.500f, .0205f}, {.512f, .0275f}, {.528f, .0375f}, {.542f, .0430f}, {.554f, .0446f}, {.556f, .0452f}, {.574f, .0452f}, {.576f, .0444f}, {.592f, .0418f}, {.620f, .0352f}, {.650f, .0278f}, {.680f, .0200f}, {.700f, .0140f}, {.710f, .0128f}}, .082f, 0, 34);
    g.st = F(0xc09a34, POLYMER, .60f, .15f);
    lathe(g, {{.6060f, .0390f}, {.6150f, .0369f}}, .082f, 0, 34);
    g.st = F(0x8c9096, STEEL, .28f, .3f);
    lathe(g, {{.710f, .0128f}, {.714f, .0128f}, {.715f, .0100f}, {.736f, .0092f}, {.746f, .0070f}, {.752f, .0036f}, {.753f, 0}}, .082f, 0, 20);
  }
};
static const HeavyKit &heavy() {
  static const HeavyKit k;
  return k;
}
