// ============================================================================
//  9. DRIVING AND CRASHING
//     Rigid bodies on four sprung wheels, wrapped in a lattice of nodes that
//     bends. A contact is a point with a depth: while the metal can still give
//     it only resists with the force the sheet yields at and the lattice takes
//     the depth; once it has folded up the contact turns hard. That is what
//     makes a crash take time and stop a car over half a metre of crumple.
// ============================================================================

static const float CAR_G = 9.81f;  // sprung mass, free flight and detached panels in m/s²

// How each car drives, on top of its VehSpec.
struct Feel {
  float front, rear, lean, turn, hand, spin;
  int gears;
  float red, pull, cam = 0;
};  // tyre grip front and rear, share of cornering force that rolls the body, steering quickness, handbrake turn, wheelspin the engine may cause, gears, red
    // line, extra pull for the heavy ones, revs at which the valve timing changes (0 = never)
static const Feel FEEL[VK_SPORTBIKE] = {{1.02f, 1.06f, .95f, 1.0f, 1.00f, .96f, 4, 5400, 1},      {1.02f, 1.08f, .92f, 1.0f, 1.00f, .94f, 4, 5600, 1},
                                        {1.04f, 1.08f, .85f, 1.25f, 1.05f, .95f, 5, 6400, 1.15f}, {1.06f, 1.10f, .45f, 1.45f, 1.05f, .96f, 6, 8000, 1},
                                        {1.05f, 1.00f, .80f, 1.15f, 1.20f, 1.35f, 4, 6200, 1},    {.98f, 1.08f, 1.0f, .85f, .85f, .93f, 5, 5400, 1},
                                        {.96f, 1.08f, .95f, .75f, .70f, .93f, 5, 5600, 1},        {1.05f, 1.07f, .70f, 1.2f, 1.10f, 1.02f, 5, 6000, 1},
                                        {.97f, 1.10f, 1.0f, .85f, .75f, .93f, 5, 4800, 1.3f},     {.95f, 1.12f, .95f, .7f, .50f, .92f, 5, 3400, 1.7f},
                                        {.95f, 1.14f, .95f, .62f, .40f, .92f, 5, 2700, 2.0f},
                                        {1.10f, 1.06f, .70f, 1.40f, 1.15f, .97f, 5, 8400, 1.05f, 5800},   // turns in like a kart and lifts a wheel over it
                                        {1.05f, 1.04f, .55f, 1.42f, 1.15f, 1.06f, 6, 9000, 1.02f, 5850},  // balanced; the tail comes when asked
                                        {1.05f, 1.12f, .45f, 1.40f, 1.02f, .97f, 5, 8000, 1.02f, 5800},   // weight over the driven wheels
                                        {1.11f, 1.08f, .78f, 1.24f, 1.05f, .96f, 5, 7400, 1.05f, 5200},   // the SH pushes itself round the bend
                                        {1.12f, 1.06f, .45f, 1.36f, 1.15f, 1.00f, 5, 8200, 1.02f, 5400},
                                        {1.02f, 1.01f, .92f, 1.08f, 1.18f, 1.22f, 4, 5800, 1.12f}};      // 1956 Stanier Classic: plush V8 cruiser with tail-out drift

// What a kind of vehicle is like from outside: where its skin is, how far each node may move and what it takes to bend it.
struct Hull {
  vec3 rest[LN], shape[LN], lo[LN], hi[LN], invI;
  float give[LN], top[LX], tuck, yield, R, low;
  int skin[LN],
      n = 0;  // rest: lattice nodes, shape: the same nodes pulled in to the real outline (bonnet, roof, sloping glass). lo, hi: limits of displacement
  void make(int kind) {
    static const float T[VK_N][LX] = {{.60f, .66f, .97f, 1, .76f, .64f, .54f},
                                      {.60f, .66f, .97f, 1, .76f, .64f, .54f},
                                      {.80f, .98f, 1, 1, .84f, .62f, .52f},
                                      {.74f, .82f, .96f, 1, .82f, .62f, .46f},
                                      {.62f, .68f, .95f, 1, .80f, .66f, .56f},
                                      {.94f, 1, 1, 1, .86f, .66f, .60f},
                                      {.60f, .95f, 1, 1, 1, .68f, .54f},
                                      {.60f, .66f, .97f, 1, .76f, .64f, .54f},
                                      {.98f, 1, 1, 1, 1, .82f, .54f},
                                      {1, 1, 1, 1, 1, .84f, .78f},
                                      {1, 1, 1, 1, 1, 1, .98f},
                                      {.68f, .95f, 1, 1, .78f, .62f, .46f},
                                      {.60f, .68f, .78f, .92f, .68f, .58f, .40f},
                                      {.72f, .76f, .92f, 1, .72f, .56f, .40f},
                                      {.64f, .72f, .95f, 1, .72f, .58f, .40f},
                                      {.64f, .72f, .95f, 1, .72f, .58f, .40f},
                                      {.62f, .68f, .96f, 1, .78f, .66f, .56f},
                                      {.8f, .9f, .75f, .8f, .9f, 1, .8f},
                                      {.6f, .7f, .6f, .7f, .8f, 1, .8f},
                                      {.7f, .9f, .8f, .6f, .8f, 1, .8f},
                                      {.6f, .8f, .8f, .7f, .8f, 1, .8f}};
    const VehSpec &s = VEH[kind];
    vec3 h = s.half;
    float sx = 2 * h.x / (LX - 1), sy = 2 * h.y / (LY - 1), sz = 2 * h.z / (LZ - 1);
    bool tall = kind == VK_BUS || kind == VK_TRUCK || kind == VK_VAN, car = s.cls == VC_CAR;
    tuck = !car ? .5f : tall ? .97f : .84f;
    low = s.cy - h.y + (car ? .05f : 0);
    for (int i = 0; i < LX; i++) top[i] = T[kind][i];
    for (int i = 0; i < LX; i++)
      for (int j = 0; j < LY; j++)
        for (int k = 0; k < LZ; k++) {
          int n0 = (i * LY + j) * LZ + k;
          vec3 p = rest[n0] = latticeRest(s, i, j, k);
          int e = std::min(i, LX - 1 - i);
          float ty = s.cy - h.y + 2 * h.y * top[i];
          p.y = j == 0 ? low + (e == 0 && car ? .06f : 0) : lerp(low, ty, j * .5f);
          if (j == 2) p.z *= tuck;
          shape[n0] = p;
          if (e == 0 || j != 1 || k == 0 || k == LZ - 1) skin[n++] = n0;
          float cx = std::min(sx * (e == 0   ? .90f
                                    : e == 1 ? .68f
                                             : .20f),
                              e == 0 ? .95f : .62f),
                cz = k == 0 || k == LZ - 1 ? std::min(sz * .72f, .46f) : .22f, cy = j == 2 ? std::min(sy * .60f, .55f) : .16f;
          lo[n0] = {i < 3 ? -.12f : -cx, -cy, k < 2 ? -.14f : -cz};
          hi[n0] = {i > 3 ? .12f : cx, j == 0 ? .22f : j == 2 && e == 1 && !tall ? .44f : .26f, k < 2 ? cz : .14f};
          give[n0] = e == 0 ? 1 : e == 1 ? .7f : j == 2 ? .5f : .34f;
        }
    vec3 b = h * h;
    float m = s.mass;
    invI = vec3{1 / (m * (b.y + b.z) * .42f), 1 / (m * (b.x + b.z) * .30f), 1 / (m * (b.x + b.y) * .34f)};
    yield = m * 11.5f;
    R = len(h) + .15f;
  }
};
struct Hulls {
  Hull h[VK_N];
  Hulls() {
    for (int k = 0; k < VK_N; k++) h[k].make(k);
  }
  const Hull &operator[](int k) const { return h[k]; }
};
static const Hulls gHull;

// The links of the lattice: along each axis and across every face of its cells.
struct Links {
  using L = gridlock_CarBendLink;
  std::vector<L> l;
  Links() {
    auto id = [](int i, int j, int k) { return (uint8_t)((i * LY + j) * LZ + k); };
    auto in = [](int i, int j, int k) { return i >= 0 && j >= 0 && k >= 0 && i < LX && j < LY && k < LZ; };
    static const int D[9][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}, {1, 1, 0}, {1, -1, 0}, {1, 0, 1}, {1, 0, -1}, {0, 1, 1}, {0, 1, -1}};
    for (auto &d : D)
      for (int i = 0; i < LX; i++)
        for (int j = 0; j < LY; j++)
          for (int k = 0; k < LZ; k++)
            if (in(i + d[0], j + d[1], k + d[2]))
              l.push_back({id(i, j, k), id(i + d[0], j + d[1], k + d[2]), std::abs(d[0]) + std::abs(d[1]) + std::abs(d[2]) == 1 ? .30f : .16f});
  }
};
static const Links gLinks;

// A vehicle as the collision code sees it during one tick: axes, mass and its skin in the world, bent as it is now.
struct Shell {
  Vehicle *c = nullptr;
  const Hull *h = nullptr;
  vec3 X, Y, Z, O, G, lo, hi, P[LN], i0, i1, i2, v0;
  float im = 0, work = 0, bang = 0, slide = 0;
  vec3 at, away, l0, l1, slideP, slideV, move;
  int foe = -1, wall = -1;
  bool deep = false;  // work: energy lost to metal per kilogram; bang: hardest closing speed this tick, at: where, away: which way is out of the other body
                      // there, l0, l1: corners of the touching part, body frame, foe: against which vehicle
  void pose(Vehicle &v) {
    c = &v;
    h = &gHull[v.kind];
    X = v.fwd();
    Y = v.up();
    Z = v.right();
    O = v.p;
    G = O + Y * v.s().cgY;
    im = 1 / v.s().mass;
    vec3 d = h->invI;
    i0 = X * (d.x * X.x) + Y * (d.y * Y.x) + Z * (d.z * Z.x);
    i1 = X * (d.x * X.y) + Y * (d.y * Y.y) + Z * (d.z * Z.y);
    i2 = X * (d.x * X.z) + Y * (d.y * Y.z) + Z * (d.z * Z.z);
  }
  void fix() {
    im = 0;
    i0 = i1 = i2 = {0, 0, 0};
  }  // stands like a rock
  void set(Vehicle &v) {
    pose(v);
    work = bang = slide = 0;
    foe = wall = -1;
    deep = false;
    v0 = v.v;
    move = {0, 0, 0};
    l0 = {1e9f, 1e9f, 1e9f};
    l1 = l0 * -1.f;
    lo = {1e9f, 1e9f, 1e9f};
    hi = lo * -1.f;
    bool bent = v.dent >= 0 || v.soft;
    for (int k = 0; k < h->n; k++) {
      int n = h->skin[k];
      vec3 p = world(bent ? h->shape[n] + v.d[n] : h->shape[n]);
      P[n] = p;
      lo = {std::min(lo.x, p.x), std::min(lo.y, p.y), std::min(lo.z, p.z)};
      hi = {std::max(hi.x, p.x), std::max(hi.y, p.y), std::max(hi.z, p.z)};
    }
  }
  vec3 world(vec3 l) const { return O + X * l.x + Y * l.y + Z * l.z; }
  vec3 turnIn(vec3 a) const { return {dot(a, X), dot(a, Y), dot(a, Z)}; }
  vec3 local(vec3 p) const { return turnIn(p - O); }
  float roof(float x) const {
    const VehSpec &s = c->s();
    const float u = clampf((x / s.half.x * .5f + .5f) * (LX - 1), 0, LX - 1.001f);
    const int i = (int)u;
    return s.cy + s.half.y * (2 * lerp(h->top[i], h->top[i + 1], u - i) - 1);
  }  // height of the undented body x metres ahead of its middle
  vec3 vel(vec3 p) const { return c->v + cross(c->w, p - G); }
  vec3 spin(vec3 t) const { return {dot(i0, t), dot(i1, t), dot(i2, t)}; }
  void push(vec3 p, vec3 J) {
    c->v += J * im;
    c->w += spin(cross(p - G, J));
  }  // an impulse at a point
  float easy(vec3 p, vec3 n) const {
    vec3 r = cross(p - G, n);
    return im + dot(r, spin(r));
  }  // how easily that point moves along n, 1/kg
  // Is a point (body frame, moving at vl) inside the bent body, grown by rad? Gives the way out through the side it came in by. over, under: how far the body
  // the point belongs to reaches below and above it. Out over the top or underneath the whole of that body has to go, not the point alone, or bonnets would act
  // as wedges and lift the car in front (a truck at speed does climb over a car).
  bool inside(vec3 l, vec3 vl, float rad, vec3 &n, float &depth, bool sides = false, float over = 0, float under = 0) const {
    const VehSpec &s = c->s();
    if (!(fabsf(l.x) <= s.half.x + rad + .15f) || fabsf(l.z) > s.half.z + rad + .15f || l.y < h->low - rad - .1f || l.y > s.cy + s.half.y + rad + .2f)
      return false;
    float u = clampf((l.x / s.half.x * .5f + .5f) * (LX - 1), 0, LX - 1.001f);
    int i = (int)u;
    float ty = s.cy - s.half.y + 2 * s.half.y * lerp(h->top[i], h->top[i + 1], u - i), by = h->low,
          hz = s.half.z * lerp(1.f, h->tuck, sat((l.y - s.cy + s.half.y * .3f) / s.half.y)), xf = s.half.x, xr = -s.half.x, zl = -hz, zr = hz;
    if (c->dent >= 0 || c->soft) {
      xf += latticeAt(s, c->d, {s.half.x, l.y, l.z}).x;
      xr += latticeAt(s, c->d, {-s.half.x, l.y, l.z}).x;
      zr += latticeAt(s, c->d, {l.x, l.y, s.half.z}).z;
      zl += latticeAt(s, c->d, {l.x, l.y, -s.half.z}).z;
      ty += latticeAt(s, c->d, {l.x, s.cy + s.half.y, l.z}).y;
    }
    const float D[6] = {xf - l.x + rad, l.x - xr + rad, zr - l.z + rad, l.z - zl + rad, ty - l.y + rad, l.y - by + rad},
                in[6] = {-vl.x, vl.x, -vl.z, vl.z, -vl.y, vl.y};
    static const vec3 N[6] = {{1, 0, 0}, {-1, 0, 0}, {0, 0, 1}, {0, 0, -1}, {0, 1, 0}, {0, -1, 0}};
    float best = 1e9f;
    int b = -1;
    for (int k = 0; k < 6; k++) {
      if (D[k] <= 0) return false;
      if (sides && k > 3) continue;
      float way = k == 4 ? D[k] + over : k == 5 ? D[k] + under : D[k], q = way / (std::max(in[k], 0.f) + .5f);
      if (way > D[k] && way > .16f + .03f * std::max(in[k], 0.f)) q *= 5;
      if (q < best) {
        best = q;
        b = k;
      }
    }
    if (b < 0) return false;
    n = N[b];
    depth = D[b];
    return true;
  }
};

// One contact. n points towards a. b is null when a touches the world.
struct Hit {
  Shell *a, *b;
  vec3 p, n;
  float depth;
  int na = -1, nb = -1, sol = -1;
  float grip = .25f, wide = 1;
  bool soft = false;
  float cap = 1e18f, e = 0, mn = 0, mt = 0, jn = 0, jt = 0, v0 = 0, vt = 0, left = 0, part = 1, mid = 0;
  bool level = false;
  float post = -1;  // radius of a post or a corner that cuts in, -1 for anything wide
  vec3 t, an, bn, at, bt, ian, ibn, iat, ibt;
};  // na, nb: the lattice node that touches, -1 when the point lies between nodes; wide: how many nodes' worth of metal resists; left: depth the metal could
    // not take; part: a's share of the crumple; level: two upright cars push each other, mid: half way up the height they share

// ---- finding contacts --------------------------------------------------------
struct Contacts {
  std::vector<Hit> hit;
  std::vector<gridlock_CarWorldSolid> near;
  void add(Shell &a, Shell *b, vec3 p, vec3 n, float depth, int na, int nb, float grip, int sol = -1, float wide = 1) {
    Hit h;
    h.a = &a;
    h.b = b;
    h.p = p;
    h.n = n;
    h.depth = depth;
    h.na = na;
    h.nb = nb;
    h.grip = grip;
    h.sol = sol;
    h.wide = wide;
    hit.push_back(h);
  }
  // Contacts of a body with the land and everything standing on it.
  void world(Shell &s) {
    using Point = gridlock_DynamicsVec;
    static_assert(SOL_BOX == 0 && SOL_WEDGE == 1 && SOL_QUARTER == 2 && SOL_CYL == 3 && SOL_POLY == 4);
    static_assert(LN == 84 && CUT_V == 6 && LX == 7);
    auto point = [](vec3 v) { return __builtin_bit_cast(Point, v); };
    const Hull &h = *s.h;
    const float ground = terrainY(s.G.x, s.G.z);
    gridlock_CarGroundPoint land[LN];
    size_t samples = 0;
    if (s.lo.y < ground + .02f || !terrainFlat(s.G.x, s.G.z) || !terrainFlat(s.lo.x, s.lo.z) || !terrainFlat(s.hi.x, s.hi.z))
      for (int k = 0; k < h.n; ++k) {
        const int node = h.skin[k];
        const vec3 p = s.P[node];
        const float y = terrainY(p.x, p.z);
        if (p.y < y) land[samples++] = {point(terrainN(p.x, p.z)), y, node};
      }

    near.clear();
    const vec3 c = (s.lo + s.hi) * .5f;
    W.near(c.x, c.z, h.R, [&](int i, const Solid &q) {
      if (q.y0 > s.hi.y || std::max(q.ya, q.yb) < s.lo.y) return false;
      const vec2 r = q.reach();
      if (q.cx + r.x < s.lo.x || q.cx - r.x > s.hi.x || q.cz + r.y < s.lo.z || q.cz - r.y > s.hi.z) return false;
      const auto edges = q.t == SOL_POLY ? uint32_t(q.np) : 0u;
      gridlock_CarWorldSolid row{i, q.t, q.prop, edges, q.cx, q.cz, q.hx, q.hz, q.cs, q.sn, q.y0, q.ya, q.yb,
                                 q.t == SOL_QUARTER ? q.R : 0.f, r.x, r.y, {}, q.thin};
      for (uint32_t j = 0; j < edges; ++j) {
        const vec2 a = q.pt[j], e = norm(q.pt[(j + 1) % edges] - a);
        row.corner[j] = {a.x, a.y, e.y, -e.x};
      }
      near.push_back(row);
      return false;
    });
    if (!samples && near.empty()) return;

    // The pair adapter verifies the layout of the borrowed point arrays.
    auto read = [](const vec3 *p) { return reinterpret_cast<const Point *>(p); };
    const auto &spec = s.c->s();
    gridlock_CarPairFrame frame{point(s.lo), point(s.hi), point(s.O), point(s.G), point(s.X), point(s.Y), point(s.Z),
                                {}, {}, point(spec.half), spec.cy, h.low, h.tuck, spec.mass, {}, spec.cls == VC_CAR};
    memcpy(frame.roof, h.top, sizeof frame.roof);
    gridlock_CarWorldPoint rows[2 * (LN + 6)];
    size_t first = 0;
    do {
      frame.velocity = point(s.c->v);
      frame.spin = point(s.c->w);
      const int bent = s.c->dent >= 0 || s.c->soft ? LN : 0;
      const auto result = bloodCall<grid_car_world>(&frame, s.c->in.thr, ground, first,
          h.skin, h.n, read(s.P), LN, read(s.c->d), bent, read(s.c->d + LN), CUT_V,
          land, samples, near.data(), near.size(), rows, 2 * (LN + 6));
      const size_t base = hit.size();
      for (size_t i = 0; i < result.count; ++i) {
        const auto &r = rows[i];
        add(s, nullptr, __builtin_bit_cast(vec3, r.point), __builtin_bit_cast(vec3, r.normal),
            r.depth, r.node, -1, r.grip, r.solid, r.width);
        hit.back().post = r.post;
      }
      samples = 0;
      first = result.next;
      const int id = result.knock, from = int(base + result.start);
      if (id >= 0 && knock(s, id, from)) {
        hit.resize(from);
        // breakProp can remove several solids, including a neighbour used
        // to test whether an otherwise good exit face is buried.
        for (auto &row : near) {
          const Solid &q = W.sol[row.id];
          row.y0 = q.y0, row.ya = q.ya, row.yb = q.yb;
        }
      }
    } while (first < near.size());
  }
  // Contacts between two bodies: the nodes of each inside the other.
  void pair(Shell &a, Shell &b) {
    if (a.lo.x > b.hi.x || b.lo.x > a.hi.x || a.lo.z > b.hi.z || b.lo.z > a.hi.z || a.lo.y > b.hi.y || b.lo.y > a.hi.y) return;
    // Borrow the same node layout as dent. Skin order determines contact
    // order, so only the populated prefix of each index list is passed.
    using Point = gridlock_DynamicsVec;
    static_assert(LX == 7 && LY == 3 && LZ == 4 && LN == 84);
    static_assert(std::is_standard_layout_v<vec3> && std::is_standard_layout_v<Point>);
    static_assert(std::is_trivially_copyable_v<vec3> && std::is_trivially_copyable_v<Point>);
    static_assert(sizeof(vec3) == sizeof(Point) && alignof(vec3) == alignof(Point));
    static_assert(offsetof(vec3,x) == offsetof(Point,x) && offsetof(vec3,y) == offsetof(Point,y) && offsetof(vec3,z) == offsetof(Point,z));
    auto frame = [](const Shell &s) {
      auto point = [](vec3 v) { return __builtin_bit_cast(Point, v); };
      const auto &spec = s.c->s();
      gridlock_CarPairFrame f{
          point(s.lo), point(s.hi), point(s.O), point(s.G), point(s.X), point(s.Y), point(s.Z),
          point(s.c->v), point(s.c->w), point(spec.half), spec.cy, s.h->low, s.h->tuck, spec.mass, {}, spec.cls == VC_CAR};
      memcpy(f.roof, s.h->top, sizeof f.roof);
      return f;
    };
    const auto first = frame(a), second = frame(b);
    auto nodes = [](const vec3 *p) { return reinterpret_cast<const Point *>(p); };
    auto bent = [](const Vehicle &v) { return v.dent >= 0 || v.soft ? LN : 0; };
    // Blood validates both bool fields on entry, including unused rows.
    gridlock_CarPairPoint contacts[2 * LN]{};
    const auto count = bloodCall<grid_car_pair>(&first, &second,
        a.h->skin, a.h->n, nodes(a.P), LN, nodes(a.c->d), bent(*a.c),
        b.h->skin, b.h->n, nodes(b.P), LN, nodes(b.c->d), bent(*b.c), contacts, 2 * LN);
    for (size_t i = 0; i < count; ++i) {
      const auto &c = contacts[i];
      add(a, &b, (c.second ? b : a).P[c.node], __builtin_bit_cast(vec3, c.normal), c.depth,
          c.second ? -1 : c.node, c.second ? c.node : -1, .25f);
      hit.back().level = c.level;
      hit.back().mid = c.mid;
    }
  }
  bool knock(Shell &s, int id, int from);  // street furniture: true when it gave way
};

// ---- bending -----------------------------------------------------------------
static float nodeNoise(uint32_t gen, int n, int ch) {
  uint32_t h = gen * 73856093u ^ (uint32_t)n * 19349663u ^ (uint32_t)ch * 83492791u;
  h ^= h >> 13;
  h *= 0x5bd1e995u;
  h ^= h >> 15;
  return (h & 0xffff) / 32768.f - 1;
}  // -1..1, the same for one car every time
static vec3 clampNode(const Hull &h, int n, vec3 d) {
  return {clampf(d.x, h.lo[n].x, h.hi[n].x), clampf(d.y, h.lo[n].y, h.hi[n].y), clampf(d.z, h.lo[n].z, h.hi[n].z)};
}
// Pushes the skin in by up to depth along m (body frame), at one node or spread around a point. Returns how much the metal took; full is how much of its travel
// is used up.
static float dent(Vehicle &c, int node, vec3 at, vec3 m, float depth, float &full) {
  const Hull &h = gHull[c.kind];
  if (depth <= 0) return 0;
  // Lend the same contiguous node buffers as bendStep, including only the
  // populated prefix of the skin index array. All work is synchronous.
  using Point = gridlock_DynamicsVec;
  static_assert(LX == 7 && LY == 3 && LZ == 4 && LN == 84 && CUT_V == 6);
  static_assert(std::is_standard_layout_v<vec3> && std::is_standard_layout_v<Point>);
  static_assert(std::is_trivially_copyable_v<vec3> && std::is_trivially_copyable_v<Point>);
  static_assert(sizeof(vec3) == sizeof(Point) && alignof(vec3) == alignof(Point));
  static_assert(offsetof(vec3,x) == offsetof(Point,x) && offsetof(vec3,y) == offsetof(Point,y) &&
                offsetof(vec3,z) == offsetof(Point,z) && sizeof(vec3) == 3*sizeof(float));
  auto read = [](const vec3 *p) { return reinterpret_cast<const Point *>(p); };
  const VehSpec &s = c.s();
  const gridlock_CarImpact hit{{s.half.x,s.half.y,s.half.z}, {at.x,at.y,at.z}, {m.x,m.y,m.z}, s.cy, depth, full};
  const auto result = bloodCall<grid_car_dent>(&hit, c.gen, node, reinterpret_cast<Point *>(c.d), LN+CUT_V,
      c.pin, LN, read(h.lo), LN, read(h.hi), LN, read(h.shape), LN, h.skin, h.n);
  c.soft = true;
  c.crushT = 0;
  full = result.full;
  return result.taken;
}
// A post or a corner cuts into the sheet between the lattice's nodes. at: its axis (body frame), m: the way the metal goes. Returns how much it took; the lattice
// around it bends by the rest.
static float notch(Vehicle &c, vec3 at, vec3 m, float depth, float r, float &full) {
  const VehSpec &s = c.s();
  const gridlock_CarImpact hit{{s.half.x,s.half.y,s.half.z}, {at.x,at.y,at.z}, {m.x,m.y,m.z}, s.cy, depth, full};
  const auto result = bloodCall<grid_car_notch>(&hit, r, reinterpret_cast<gridlock_DynamicsVec *>(c.d), LN+CUT_V);
  full = result.full;
  return result.taken;
}
// One tick of the lattice: springs to its bent shape, links that carry the blow through the body, yield. kick: the body's own change of speed (body frame),
// which the loose metal resists.
static void bendStep(Vehicle &c, vec3 kick, float dt) {
  const Hull &h = gHull[c.kind];
  // Lend only the contiguous elements for the duration of this call.
  // C++ continues to access all native vectors through vec3.
  using Point = gridlock_DynamicsVec;
  static_assert(LX == 7 && LY == 3 && LZ == 4 && LN == 84 && CUT_V == 6);
  static_assert(std::is_standard_layout_v<vec3> && std::is_standard_layout_v<Point>);
  static_assert(std::is_trivially_copyable_v<vec3> && std::is_trivially_copyable_v<Point>);
  static_assert(sizeof(vec3) == sizeof(Point) && alignof(vec3) == alignof(Point));
  static_assert(offsetof(vec3,x) == offsetof(Point,x) && offsetof(vec3,y) == offsetof(Point,y) &&
                offsetof(vec3,z) == offsetof(Point,z) && sizeof(vec3) == 3*sizeof(float));
  auto read = [](const vec3 *p) { return reinterpret_cast<const Point *>(p); };
  auto write = [](vec3 *p) { return reinterpret_cast<Point *>(p); };
  const gridlock_CarBendInput step{{kick.x,kick.y,kick.z}, dt, c.crushT, c.soft};
  static const Point none{};
  const auto *prior = c.dent >= 0 ? read(gDents.d[c.dent].d) : &none;
  const auto result = bloodCall<grid_car_bend>(&step, write(c.d), LN+CUT_V, write(c.dv), LN,
      write(c.set), LN, c.pin, LN, read(h.rest), LN, h.give, LN, read(h.lo), LN, read(h.hi), LN,
      gLinks.l.data(), gLinks.l.size(), prior, c.dent >= 0 ? LN+CUT_V : 0);
  c.crushT = result.elapsed;
  c.soft = result.active;
  if (result.store) {
    c.dent = gDents.put(c.d);
    c.dentAt = gDents.puts;
    for (int w = 0; w < 4; w++) {
      float cam;
      wheelBend(c.kind, w, c.d, c.toe[w], cam);
    }
  }
}

// ---- noises, wreckage and broken parts ---------------------------------------
static void noiseAt(int sfx, vec3 p, float vol, float pitch = 1) { snd.at(sfx, p, std::min(vol, 1.2f), pitch); }
static void fallEffects(Ragdoll &g,bool out) {
  if(!g.shot || g.upT>=0 || g.wet) return;
  if(!g.landed && g.t>.13f && g.slam>1.7f) {
    const vec3 p=g.p[J_PELVIS];
    if(p.y-W.ground(p.x,p.z,p.y+.22f).y<.42f) {
      noiseAt(SX_THUD,p,clampf(g.slam*.13f,.26f,.84f),.76f);
      g.landed=true;
    }
  }
  if(out && !g.stained && g.settled()) {
    const vec3 w = lerp(g.p[J_CHEST], g.p[J_PELVIS], .22f), d = norm(flat(g.p[J_CHEST] - g.p[J_PELVIS]) + vec3{.001f, 0, 0}), s{-d.z, 0, d.x};
    fx.stain(w, .46f);
    fx.stain(w + s * .34f + d * .10f, .17f, 1, s * 1.4f);  // what runs out from under him finds the slope
    g.stained=true;
  }
}

// Where a part of a car is, body frame: middle and half size. Used when it comes off.
struct CarPartCatalog {
  gridlock_CarPartBox boxes[VK_N * VP_N];
  gridlock_CarDoor doors[VK_N * 4];
  CarPartCatalog() {
    static_assert(LX == 7 && VK_N == 21 && VK_COMPACT == 2 && VK_SPORT == 3 && VK_MUSCLE == 4 && VK_VAN == 8 &&
                  VK_TRUCK == 9 && VK_BUS == 10 && VK_CIVIC == 11 && VK_PRELUDE_R == 15);
    static_assert(VP_BUMP_F == 0 && VP_BUMP_R == 1 && VP_HOOD == 2 && VP_TRUNK == 3 && VP_DOOR_FL == 4 && VP_DOOR_FR == 5 &&
                  VP_DOOR_RL == 6 && VP_DOOR_RR == 7 && VP_GLASS_F == 8 && VP_GLASS_R == 9 && VP_GLASS_L == 10 && VP_GLASS_RT == 11 &&
                  VP_WHEEL_FL == 12 && VP_WHEEL_FR == 13 && VP_WHEEL_RL == 14 && VP_WHEEL_RR == 15 && VP_LAMP_L == 16 && VP_LAMP_R == 17 && VP_N == 18);
    gridlock_PartShape input[VK_N]{};
    for (int k = 0; k < VK_N; ++k) {
      const auto &s = VEH[k];
      const auto f = axleOf(k, false), r = axleOf(k, true);
      input[k] = {{s.half.x, s.half.y, s.half.z}, s.cy, s.door.x, s.seat.x,
                  {s.axF, f.R, f.W, f.track}, {s.axR, r.R, r.W, r.track}, {}};
      std::copy_n(gHull[k].top, LX, input[k].roof);
    }
    if (!bloodCall<grid_car_parts>(input, VK_N, boxes, VK_N * VP_N, doors, VK_N * 4)) std::abort();
  }
};
static const CarPartCatalog &carPartCatalog() {
  static const CarPartCatalog catalog;
  return catalog;
}
static const gridlock_CarPartBox &carPart(int kind, int part) {
  // The old switch used the left side window as its default.
  return carPartCatalog().boxes[kind * VP_N + ((unsigned)part < VP_N ? part : VP_GLASS_L)];
}
static void partBox(int kind, int part, vec3 &c, vec3 &h) {
  const auto &p = carPart(kind, part);
  c = {p.centre.x, p.centre.y, p.centre.z};
  h = {p.half.x, p.half.y, p.half.z};
}
static bool hasPart(int kind, int part) {
  return carPart(kind, part).present;
}

// Loose pieces on the road: torn-off car parts, knocked-down street furniture and (90 + kind of weapon) guns that somebody has dropped.
enum { DEB_HAT = 80, HATS = 10, DEB_GUN = 90 };  // 80 + k: the hats, bags and phones dropped last, see dropThing. shortcut: ten at a time, give them numbers of their own if they vanish too soon
enum { DEB_LIMB = 19000, LIMBS = 32, DEB_CHUNK = 19100, CHUNKS = 8, GEARS = 24, DEB_GEAR = DEB_CHUNK + CHUNKS };  // pieces of people, see tear in player.h; lumps of masonry
enum { DEB_BANDIT = DEB_GEAR + GEARS };
enum { DEB_ROOM = 20000, ROOM_THINGS = 128 };  // furniture of the room he is in (interiors.h)
enum { DEB_SMAG = DEB_BANDIT + Bandit427::Count };
static_assert(int(DEB_SMAG) < int(DEB_ROOM));
static GpuMesh smgMagazine;
static const GpuMesh *gRoomMesh[ROOM_THINGS] = {};
static float (*gStruck)(int sol, vec3 p, vec3 d, float dmg) = nullptr;  // tells the furniture about a bullet. How far to where it comes out again, or 0
static const GpuMesh *gGuns = nullptr;  // by kind of weapon
static_assert(PR_COUNT <= DEB_HAT && DEB_HAT + HATS <= DEB_GUN, "props and guns share the numbers");
static gridlock_PropFixture propFixture(int kind);
static void applyTopple(int pi, const gridlock_PropFall &r, int by);
static gridlock_DynamicsVec propPoint(vec3 p) { return {p.x,p.y,p.z}; }
static vec3 propVec(gridlock_DynamicsVec p) { return {p.x,p.y,p.z}; }
static gridlock_HydrantFlow nearbyHydrant(vec3 at) {
  if (fx.spout.empty()) return {};
  gridlock_HydrantOutlet outlets[12];
  int n = 0;
  for (const auto &q : fx.spout) {
    if (n == 12) break;
    outlets[n++] = {propPoint(q.p), q.t};
  }
  const auto observer = propPoint(at);
  return bloodCall<grid_hydrant_near>(outlets, n, &observer, gTime);
}
struct Debris {
  struct Bit {
    bool burning = false;
    bool on = false, still = false, round = false;  // round: a soldier's gun, gone with this round of the infantry war
    int mesh = -1, dent = -1, by = DR_NONE;
    int dropId = 0;
    long dentAt = 0;
    vec3 col, c, v, w, h, off;
    quat q;
    float m = 10, t = 0, rest = 0;
  };
  Bit b[DEB_N];
  Rng r{606};  // c: middle, h: half size, off: from the mesh's origin to its middle
  int add(int mesh, vec3 origin, quat q, vec3 off, vec3 h, float m, vec3 v, vec3 w, vec3 col, int dent, int by = DR_NONE) {
    int k = -1;
    float worst = -1;
    for (int i = 0; i < DEB_N; i++) {
      if (!b[i].on) {
        k = i;
        break;
      }
      float q0 = b[i].t + len(b[i].c - hero.p) * .5f;
      if (q0 > worst) {
        worst = q0;
        k = i;
      }
    }
    Bit n;
    n.on = true;
    n.mesh = mesh;
    n.by = by;
    n.dent = dent;
    n.dentAt = gDents.puts;
    n.col = col;
    n.q = q;
    n.off = off;
    n.h = h;
    n.c = origin + qrot(q, off);
    n.v = v;
    n.w = w;
    n.m = m;
    b[k] = n;
    return k;
  }
  void endRound() {
    for (Bit &o : b)
      if (o.round) o.on = o.round = false;
  }
  void prop(int id, vec3 v, vec3 hitAt, int by) {  // a fixture leaves the ground at speed v, struck at hitAt
    const Prop q = W.props[id];
    const PropDef &d = PROPS[q.kind];
    vec3 h{d.r, d.h * .5f, d.r}, off{0, d.h * .5f, 0};
    if (q.kind == PR_BENCH || q.kind == PR_SAWHORSE || q.kind == PR_HOTDOG || q.kind == PR_BIKERACK) h.z = d.r * .45f;
    if (q.kind == PR_SHED) {
      h = {1.9f, 1.75f, 1.5f};
      off.x = 1.95f;
    }
    if (q.kind == PR_TOLLARM) {
      h = {.1f, .5f, 1.6f};
      off.z = -1.6f;
    }
    const quat face = qaxis({0, 1, 0}, -q.yaw);
    vec3 c = q.p + qrot(face, off), arm = hitAt - c;
    vec3 ax = cross(arm, v);
    float k = d.h > 2.5f ? .55f : 1.f;
    add(q.kind, q.p, face, off, h, d.mass, v * k, ax * (1.4f / (h.y * h.y + .15f)) * (d.h > 2.5f ? .8f : .35f) + r.dir() * (d.h > 2.5f ? .2f : 2.f), {1, 1, 1},
        -1, by);
  }
  void step(float dt) {
    static_assert(DEB_GUN == 90 && DEB_LIMB == 19000 && DEB_CHUNK == 19100);
    auto point = [](vec3 p) -> gridlock_DynamicsVec { return {p.x, p.y, p.z}; };
    auto vec = [](gridlock_DynamicsVec p) -> vec3 { return {p.x, p.y, p.z}; };
    gridlock_DebrisBody bodies[DEB_N];
    Bit *slots[DEB_N];
    int count = 0;
    for (Bit &o : b) {
      if (!o.on) continue;
      slots[count] = &o;
      bodies[count++] = {point(o.c), point(o.v), point(o.w), point(o.h), {o.q.x, o.q.y, o.q.z, o.q.w},
                         o.mesh, o.m, o.t, o.rest, o.dent >= 0 ? o.dentAt : -1L, o.still};
    }
    if (!count) return;
    const auto observer = point(hero.p);
    const auto flow = nearbyHydrant(hero.p);
    bloodCall<grid_debris_flight>(bodies, count, &observer, gDents.puts, DentPool::N * 2 / 5, dt, &flow);

    // Retire each struck fixture once. Delay allocation until every slot
    // of this step has been written back: a full pool may recycle any slot.
    std::vector<std::pair<gridlock_PropKick,int>> relays;
    gridlock_DebrisCorner corners[8 * DEB_N];
    int used = 0, moving = 0;
    for (int i = 0; i < count; ++i) {
      auto &d = bodies[i];
      if (d.expired || d.still) continue;
      ++moving;
      vec3 c = vec(d.centre), h = vec(d.half), sample{c.x, d.probe_y, c.z}, n;
      if (d.probe_reach > 0) {
        int solid = -1;
        const float distance = W.ray(c, vec(d.probe_axis), d.probe_reach, true, &solid);
        const int id = solid >= 0 ? W.sol[solid].prop : -1;
        if (id >= 0) {
          const auto f = propFixture(W.props[id].kind);
          const auto hit = bloodCall<grid_prop_relay>(&d, distance, id, &f);
          if (hit.id >= 0) {
            W.breakProp(hit.id);
            relays.emplace_back(hit, slots[i]->by);
          }
        }
      }
      if (W.collide(sample, .12f, .25f, .3f, n)) {
        c += vec3{sample.x - c.x, 0, sample.z - c.z};
        d.centre = point(c);
        d.wall = point(n);
      }
      const float gy = W.ground(c.x, c.z, c.y + .4f).y;
      if (c.y - d.radius > gy + .3f) continue;
      d.ground = true;
      const quat q{d.rotation.x, d.rotation.y, d.rotation.z, d.rotation.w};
      for (int k = 0; k < 8; ++k) {
        const vec3 a = qrot(q, {k & 1 ? h.x : -h.x, k & 2 ? h.y : -h.y, k & 4 ? h.z : -h.z}), p = c + a;
        corners[used++] = {point(a), d.radius > .9f ? W.ground(p.x, p.z, p.y + .5f).y : gy};
      }
    }
    gridlock_Rng state{r.s};
    if (moving) bloodCall<grid_debris_contacts>(bodies, count, corners, used, &state, dt);

    // Apply each slot's effects in order, preserving the shared random stream.
    int next = 0;
    for (int i = 0; i < count; ++i) {
      Bit &o = *slots[i];
      const auto &d = bodies[i];
      o.t = d.age;
      if (d.expired) {
        o.on = false;
        continue;
      }
      if (d.renew) {
        const Dent copy = gDents.d[o.dent];
        o.dent = gDents.put(copy.d);
        o.dentAt = gDents.puts;
      }
      if (o.still && d.still) continue;  // Water can wake a dormant slot before the contact pass.
      r.s = d.seed;
      if (d.burst) fx.burst(o.c, vec(d.burst_v), 4, .5f, {.150f, .0035f, .0045f}, .97f, .006f, Fx::BLOOD, 9.8f, .9f);
      o.c = vec(d.centre);
      o.v = vec(d.v);
      o.w = vec(d.w);
      o.q = {d.rotation.x, d.rotation.y, d.rotation.z, d.rotation.w};
      o.still = d.still;
      o.rest = d.rest;
      if (o.burning && !o.still) {
        const float k=bloodCall<grid_ember_trail>(o.t,dt,len(o.v),R.lite);
        if (k>0) {
          fx.smoke(o.c,{.07f,.77f,0},.37f*k,.97f,.72f);
          fx.burst(o.c,o.v*.3f,1,.26f,{1,.62f,.21f},.97f,.15f*k,Fx::FLAME,-1.f,.17f);
        }
      }
      if (d.thud) noiseAt(SX_THUD, o.c, .3f, 1.3f);
      if (!d.ground) continue;
      for (int k = 0; k < 8; ++k) {
        const auto &a = corners[next++];
        const vec3 p = o.c + vec(a.arm);
        if (a.clank) noiseAt(SX_CLANK, p, .22f, 1.7f);
        if (a.stain > 0) {
          r.s = a.seed;
          fx.stain(p, a.stain, .8f, vec(a.drift));
        }
        if (a.volume > 0) noiseAt(d.sheet ? SX_CLANK : SX_THUD, p, a.volume, d.sheet ? .8f : 1.2f);
        r.s = a.seed;
        if (a.sparks) fx.sparks(p, vec(a.drift), 2);
      }
      o.c.y = d.settled_y;
    }
    for (const auto &[hit,by] : relays) applyTopple(hit.id, hit.fall, by);
  }
  // A moving car kicks what lies in its way.
  void kick(const Shell &s) {
    if (len(s.c->v) < 1) return;
    auto point = [](vec3 p) -> gridlock_DynamicsVec { return {p.x, p.y, p.z}; };
    auto vec = [](gridlock_DynamicsVec p) -> vec3 { return {p.x, p.y, p.z}; };
    gridlock_DebrisKick hits[DEB_N];
    Bit *slots[DEB_N];
    int count = 0;
    for (Bit &o : b) {
      if (!o.on || o.t < .25f || o.m > 90 || o.c.x < s.lo.x - .3f || o.c.x > s.hi.x + .3f || o.c.z < s.lo.z - .3f || o.c.z > s.hi.z + .3f ||
          o.c.y > s.hi.y + .3f || o.c.y < s.lo.y - .4f)
        continue;
      vec3 n;
      float depth;
      const vec3 relative = o.v - s.vel(o.c);
      if (!s.inside(s.local(o.c), s.turnIn(relative), std::min(.3f, std::min(o.h.x, o.h.z)), n, depth, true)) continue;
      slots[count] = &o;
      hits[count++] = {point(o.c), point(o.v), point(o.w), point(s.X * n.x + s.Z * n.z), point(relative), depth, o.still, o.rest};
    }
    if (!count) return;
    gridlock_Rng state{r.s};
    bloodCall<grid_debris_kick>(hits, count, &state);
    for (int i = 0; i < count; ++i) {
      Bit &o = *slots[i];
      const auto &h = hits[i];
      r.s = h.seed;
      o.v = vec(h.v);
      o.w = vec(h.w);
      if (h.volume > 0) noiseAt(SX_THUD, o.c, h.volume, 1.25f);
      o.c = vec(h.centre);
      o.still = h.still;
      o.rest = h.rest;
    }
  }
  void write(Snap &s) const {
    for (int i = 0; i < DEB_N; i++) {
      const Bit &o = b[i];
      DebS &d = s.deb[i];
      d.mesh = o.on ? (int16_t)o.mesh : (int16_t)-1;
      if (!o.on) continue;
      d.q = o.q;
      d.p = o.c - qrot(o.q, o.off);
      d.dent = (int16_t)o.dent;
      d.col = o.col;
    }
  }
};
static Debris debris;

struct Hats {
  Mesh m[HATS];
  GpuMesh g[HATS];
  bool fresh[HATS] = {};
  int at = 0;
  const GpuMesh *ready(int k) {
    if (fresh[k]) g[k].upload(m[k]), fresh[k] = false;
    return &g[k];
  }
};
static Hats gHats;
struct Limbs {
  Mesh m[LIMBS];
  GpuMesh g[LIMBS], chunk[CHUNKS + GEARS];
  bool fresh[LIMBS] = {};
  int at = 0;
  const GpuMesh *ready(int k) {
    if (fresh[k]) g[k].upload(m[k]), fresh[k] = false;
    return &g[k];
  }
  static float size(int k) { return .13f + .045f * (k % 5); }
  const GpuMesh *lump(int k) {
    if (!chunk[k].n) {
      Mesh a;
      MB b(&a);
      Rng q{91u + 17u * k};
      if (k >= CHUNKS) {  // what was inside a car, scorched
        k == CHUNKS ? dsEngine(b) : k == CHUNKS + 1 ? dsGearbox(b) : k == CHUNKS + 2 ? dsAxle(b) : k == CHUNKS + 3 ? dsExhaust(b) : k == CHUNKS + 4 ? dsCarSeat(b, 0x2a211b) : k == CHUNKS + 5 ? dsRadiator2(b) : k == CHUNKS + 6 ? dsBattery(b) : k == CHUNKS + 7 ? dsFuelTank(b) : k == CHUNKS + 8 ? dsSteeringWheel(b) : k == CHUNKS + 9 ? dsDashPanel(b) : k == CHUNKS + 10 ? dsBikeEngine(b) : k == CHUNKS + 11 ? dsBikeWheel(b) : k == CHUNKS + 12 ? dsBikeTank(b, 0x23262b) : k == CHUNKS + 13 ? dsTruckAxle(b) : k == CHUNKS + 14 ? dsCargo(b, 7) : k == CHUNKS + 15 ? dsBikeFork(b) : k == CHUNKS + 16 ? dsStrut(b) : k == CHUNKS + 17 ? dsBurstTyre(b, 3) : k == CHUNKS + 18 ? dsDriveShaft(b) : k == CHUNKS + 19 ? dsInlineFour(b) : k == CHUNKS + 20 ? dsRadiatorSmashed(b) : k == CHUNKS + 21 ? dsCrashBeam(b) : k == CHUNKS + 22 ? dsHeadlampBroken(b) : dsAirIntake(b);
        vec3 lo{9, 9, 9}, hi{-9, -9, -9};
        for (auto &q_ : a.v) lo = {std::min(lo.x, q_.p.x), std::min(lo.y, q_.p.y), std::min(lo.z, q_.p.z)}, hi = {std::max(hi.x, q_.p.x), std::max(hi.y, q_.p.y), std::max(hi.z, q_.p.z)};
        for (auto &q_ : a.v) q_.p -= (lo + hi) * .5f;
        chunk[k].upload(a);
        return &chunk[k];
      }
      const float s = size(k);
      dsBrickClump(b, 5 + k);  // bricks in their mortar, plaster behind, broken off out of line
      vec3 lo{9, 9, 9}, hi{-9, -9, -9};
      for (auto &q_ : a.v) lo = {std::min(lo.x, q_.p.x), std::min(lo.y, q_.p.y), std::min(lo.z, q_.p.z)}, hi = {std::max(hi.x, q_.p.x), std::max(hi.y, q_.p.y), std::max(hi.z, q_.p.z)};
      const float f = 2 * s / (hi.x - lo.x);
      for (auto &q_ : a.v) q_.p = (q_.p - (lo + hi) * .5f) * vec3{f, .22f / (hi.y - lo.y), f};
      chunk[k].upload(a);
    }
    return &chunk[k];
  }
};
static Limbs gLimbs;

// The windscreen is struck at u, v (0..1 across and up the pane). It keeps every star; the fourth blow knocks it out. After RallyBench (MIT).
static bool starGlass(Vehicle &c, float u, float v) {
  gridlock_CarDamage damage{c.broken, c.loose, c.stars};
  const bool hit = bloodCall<grid_car_glass>(&damage, &carPart(c.kind, VP_GLASS_F), u, v, false);
  c.loose = damage.loose;
  c.stars = damage.stars;
  return hit;
}
static bool starGlass(Vehicle &c, vec3 l);
// Takes a part off a vehicle: metal flies away as debris, glass and lamps burst. kick: extra speed, world frame.
static void tearOff(Vehicle &c, int part, vec3 kick) {
  if ((unsigned)part >= VP_N) return;
  const auto &shape = carPart(c.kind, part);
  auto vec = [](gridlock_DynamicsVec v) { return vec3{v.x, v.y, v.z}; };
  auto point = [](vec3 v) -> gridlock_DynamicsVec { return {v.x, v.y, v.z}; };
  const vec3 m = vec(shape.centre), local = m + latticeAt(c.s(), c.d, m), at = c.at(local);
  const gridlock_CarBreakInput hit{point(c.v), point(c.w), point(at - c.cg()), point(kick),
                                  point(carArt.mid[c.kind][part]), point(carArt.size[c.kind][part]),
                                  c.sndT[2], c.s().cls == VC_CAR, c.wrecked,
                                  c.kind==VK_MUSCLE && carArt.banditUnit[Bandit427::Motor].n!=0,
                                  point(c.right()),c.noseLoad,gTime-c.noseAt};
  gridlock_CarDamage damage{c.broken, c.loose, c.stars};
  gridlock_Rng state{debris.r.s};
  const auto effect = bloodCall<grid_car_break>(&damage, &state, part, &shape, &hit);
  c.broken = damage.broken;
  c.loose = damage.loose;
  for (int i = 0; i < effect.groups; ++i) {
    const vec3 p = effect.groups == 1 ? at : c.at(local + vec3{0, 0, (i - 1) * effect.spread});
    fx.shards(p, vec(effect.shard_velocity), effect.shards);
  }
  if (effect.volume > 0) {
    debris.r.s = effect.sound_seed;
    noiseAt(SX_GLASS, at, effect.volume, effect.pitch);
    c.sndT[2] = effect.cooldown;
  }
  if (!effect.debris) return;
  debris.r.s = state.s;
  const bool lamp = effect.housing;
  if (effect.use_panel) {
    debris.add(100+c.kind*VP_N+part,c.p,c.q,vec(effect.centre),vec(effect.half),effect.mass,vec(effect.velocity),vec(effect.spin),c.col,-1);
    return;
  }
  debris.add(lamp ? DEB_GEAR + 22 : 100 + c.kind * VP_N + part, lamp ? at + c.fwd() * effect.advance : c.p,
             c.q, vec(effect.centre), vec(effect.half), effect.mass, vec(effect.velocity), vec(effect.spin),
             lamp ? vec3{1, 1, 1} : c.col, lamp ? -1 : c.dent);
}

// ---- impulses ----------------------------------------------------------------
// Solves all contacts of a tick together. Soft ones are held to the force the metal yields at, and bend it by their depth.
static void resolve(std::vector<Hit> &hits, float dt) {
  for (Hit &h : hits) {
    Shell &a = *h.a, *b = h.b;
    vec3 ra = h.p - a.G, rb = b ? h.p - b->G : vec3{0, 0, 0};
    if (h.level) {
      const float even = lerp(.75f, .30f, smooth(16, 30, dot(b->c->v - a.c->v, h.n)));
      ra.y = lerp(h.mid - a.G.y, -.08f * a.c->s().cgY, even);
      rb.y = lerp(h.mid - b->G.y, -.08f * b->c->s().cgY, even);
      if (const float dive = .16f * smooth(5, 22, dot(b->c->v - a.c->v, h.n)); dive > 0)
        ra.y -= dive * fabsf(dot(h.n, a.X)), rb.y -= dive * fabsf(dot(h.n, b->X));
    }  // bumpers, sills and crossmembers take a push over their whole height, so it goes in near the middle of mass and not at the lowest node, or the struck
       // car would be tipped over the nose of the other. At real speed it still may be, and whatever is hit on the nose lifts its tail
    vec3 rel = a.c->v + cross(a.c->w, ra) - (b ? b->c->v + cross(b->c->w, rb) : vec3{0, 0, 0});
    h.v0 = -dot(rel, h.n);
    vec3 tv = rel + h.n * h.v0;
    h.vt = len(tv);
    h.t = h.vt > .01f ? tv / h.vt : norm(cross(h.n, vec3{.31f, .2f, .93f}));
    h.an = cross(ra, h.n);
    h.at = cross(ra, h.t);
    h.ian = a.spin(h.an);
    h.iat = a.spin(h.at);
    float kn = a.im + dot(h.an, h.ian), kt = a.im + dot(h.at, h.iat);
    if (b) {
      h.bn = cross(rb, h.n);
      h.bt = cross(rb, h.t);
      h.ibn = b->spin(h.bn);
      h.ibt = b->spin(h.bt);
      kn += b->im + dot(h.bn, h.ibn);
      kt += b->im + dot(h.bt, h.ibt);
    }
    h.mn = kn > 0 ? 1 / kn : 0;
    h.mt = kt > 0 ? 1 / kt : 0;
    h.left = h.depth - .012f;
    bool ca = a.c->s().cls == VC_CAR, cb = b && b->c->s().cls == VC_CAR;
    if (h.v0 < 1.1f || !(ca || cb)) {
      h.e = h.v0 > 1 ? .12f : 0;
      h.part = b ? .5f : 1;
      continue;
    }
    float ya = ca ? a.h->yield : 1e9f, yb = cb ? b->h->yield : 1e9f;
    if (ca && cb) {
      const float A = ya, B = yb;
      if (fabsf(dot(h.n, a.Z)) > .7f) ya = std::min(A, B * 3.5f);
      if (fabsf(dot(h.n, b->Z)) > .7f) yb = std::min(B, A * 3.5f);
    }  // the flank of a bus is sheet metal too
    h.soft = true;
    h.part = b ? yb / (ya + yb) : 1;
    float full = 0, took = 0;
    const vec3 la = a.local(h.p), ma = a.turnIn(h.n), lb = b ? b->local(h.p) : la, mb = b ? b->turnIn(-h.n) : ma;
    if (h.post >= 0) took += notch(*a.c, la, ma, h.depth, h.post, full);
    if (ca) took += dent(*a.c, h.na, la, ma, (h.depth - took) * h.part, full);
    if (cb) took += dent(*b->c, h.nb, lb, mb, h.depth * (1 - h.part), full);
    if (ca && cb && h.depth - took > .02f) {
      took += dent(*a.c, h.na, la, ma, h.depth - took, full);
      if (h.depth - took > .02f) took += dent(*b->c, h.nb, lb, mb, h.depth - took, full);
    }  // what one of them cannot take any more the other one has to
    h.left = h.depth - took;
    if (h.left < .03f)
      h.cap = std::min(ya, yb) * dt * h.wide * (b ? ca && cb ? .62f : .24f : 1) * (1 + 2.6f * full * full);
    else
      h.e = .08f;
  }
  if (hits.empty()) return;
  // Garage assigns a unique slot to each live shell. Reserve index zero
  // for the world and send only participating bodies, in first-hit order.
  uint32_t slot[VEH_MAX] = {}, count = 0;
  Shell *source[VEH_MAX + 1];
  gridlock_CarImpactBody bodies[VEH_MAX + 1];
  bodies[0] = {};
  auto vectorOf = [](vec3 v) { return __builtin_bit_cast(gridlock_DynamicsVec, v); };
  auto indexOf = [&](Shell *s) -> uint32_t {
    if (!s) return 0;
    auto &i = slot[s->c->id];
    if (!i) {
      i = ++count;
      source[i] = s;
      bodies[i] = {vectorOf(s->c->v), vectorOf(s->c->w), vectorOf(s->move), s->im, s->work, s->deep};
    }
    return i;
  };
  static thread_local std::vector<gridlock_CarImpactPoint> points;
  points.clear();
  points.reserve(hits.size());
  for (const Hit &h : hits)
    points.push_back({indexOf(h.a), indexOf(h.b),
                      vectorOf(h.n), vectorOf(h.an), vectorOf(h.bn), vectorOf(h.ian), vectorOf(h.ibn),
                      vectorOf(h.t), vectorOf(h.at), vectorOf(h.bt), vectorOf(h.iat), vectorOf(h.ibt),
                      h.mn, h.mt, h.jn, h.jt, h.v0, h.e, h.cap, h.grip, h.part, h.left});
  bloodCall<grid_car_resolve>(bodies, count + 1, points.data(), points.size());
  for (uint32_t i = 1; i <= count; ++i) {
    Shell &s = *source[i];
    const auto &body = bodies[i];
    s.c->v = __builtin_bit_cast(vec3, body.v);
    s.c->w = __builtin_bit_cast(vec3, body.w);
    s.move = __builtin_bit_cast(vec3, body.shift);
    s.work = body.work;
    s.deep = body.deep;
  }

  // Keep the host's ordered attribution of impacts, walls and scrapes.
  for (size_t i = 0; i < hits.size(); ++i) {
    Hit &h = hits[i];
    h.jn = points[i].jn;
    h.jt = points[i].jt;
    if (h.jn > 0) {
      Shell &a = *h.a, *b = h.b;
      for (Shell *s : {h.a, h.b})
        if (s) {
          const vec3 l = s->local(h.p);
          s->l0 = {std::min(s->l0.x, l.x), std::min(s->l0.y, l.y), std::min(s->l0.z, l.z)};
          s->l1 = {std::max(s->l1.x, l.x), std::max(s->l1.y, l.y), std::max(s->l1.z, l.z)};
          if (h.v0 > s->bang) {
            s->bang = h.v0;
            s->wall = b ? -1 : h.sol;
            s->at = h.p;
            s->away = s == h.a ? h.n : -h.n;
            s->foe = s == h.a ? (b ? b->c->id : -1) : a.c->id;
          }
          if (h.vt > 2.2f && h.vt > s->slide) {
            s->slide = h.vt;
            s->slideP = h.p;
            s->slideV = h.t * (s == h.a ? h.vt : -h.vt);
          }
        }
    }
  }
}

// Speed at which each kind of street furniture gives way to a 1700 kg car; a lighter thing needs more.
static gridlock_PropFixture propFixture(int kind) {
  static_assert(PR_TRASH == 5 && PR_SAWHORSE == 9 && PR_AFRAME == 19);
  static_assert(PR_COUNT == 45 && PR_LAMP == 0 && PR_SIGNAL == 1 && PR_HYDRANT == 2 && PR_NEWSBOX == 4 &&
                PR_PHONE == 6 && PR_CONE == 8 && PR_SIGNAL_B == 22 && PR_SIGPOLE == 23 && PR_NEWS2 == 24 &&
                PR_NEWS4 == 26 && PR_CART == 29 && PR_HGLASS == 41);
  return {kind, PROPS[kind].mass, PROPS[kind].h};
}

static bool gives(int kind, float v, float m, float *lim = nullptr) {
  const auto f = propFixture(kind);
  const auto result = bloodCall<grid_prop_gives>(&f, v, m);
  if (lim) *lim = result.speed;
  return result.gives;
}
// Preserve the order of world changes, event delivery, sound and particle draws.
static void applyTopple(int pi, const gridlock_PropFall &r, int by) {
  const vec3 base = W.props[pi].p, at = propVec(r.at);
  W.breakProp(pi);
  debris.prop(pi, propVec(r.debris), at, by);
  gEvents.push(EV_PROP, at, r.speed, pi, by);
  noiseAt(r.heavy ? SX_CRASH : r.clang ? SX_CLANK : SX_THUD, at, r.volume, r.pitch);
  if (r.sparks) fx.sparks(at, propVec(r.spark_v), r.sparks);
  if (r.geyser) fx.geyser(base);
  for (int i = 0; i < r.groups; ++i)
    fx.shards(r.groups == 1 ? at : base + vec3{0,r.pane_y[i],0}, propVec(r.shard_v), r.shards);
  if (r.glass_volume) noiseAt(SX_GLASS, at, r.glass_volume, 1);
  if (r.electric) fx.sparks(base + vec3{0,r.lift,0}, propVec(r.electric_v), r.electric);
}
static void topple(int pi, vec3 at, vec3 n, float v, vec3 vc, int by) {
  const auto f = propFixture(W.props[pi].kind);
  const auto p = propPoint(at), normal = propPoint(n), speed = propPoint(vc);
  applyTopple(pi, bloodCall<grid_prop_topple>(&f, &p, &normal, v, &speed), by);
}
static gridlock_BootImpact bootProp(vec3 origin, vec3 forward, float reach) {
  int solid = -1;
  const float distance = W.ray(origin, forward, reach, true, &solid);
  const int id = solid >= 0 ? W.sol[solid].prop : -1;
  const auto f = id >= 0 ? propFixture(W.props[id].kind) : gridlock_PropFixture{};
  const auto p = propPoint(origin), dir = propPoint(forward);
  gridlock_BootPiece pieces[DEB_N];
  int count = 0;
  for (int i = 0; i < DEB_N; ++i) {
    const auto &b = debris.b[i];
    if (b.on) pieces[count++] = {i, b.mesh, propPoint(b.c), b.m, b.h.x};
  }
  const auto hit = bloodCall<grid_prop_boot>(&p, &dir, distance, id, &f, pieces, count);
  if (hit.fixture >= 0) applyTopple(hit.fixture, hit.fall, DR_PLAYER);
  if (hit.slot >= 0) {
    auto &b = debris.b[hit.slot];
    b.by = DR_PLAYER;
    b.v = propVec(hit.fall.debris);
    b.w = propVec(hit.spin);
    b.still = false;
    b.rest = 0;
    noiseAt(hit.fall.clang ? SX_CLANK : SX_THUD, b.c, hit.fall.volume, hit.fall.pitch);
  }
  return hit;
}
// Feet, boards and bicycle wheels kick traffic cones over.
static void kickCones(vec3 p, vec3 v, int by) {
  if (dot(v, v) < 1) return;
  std::vector<gridlock_PropCone> cones;
  W.near(p.x, p.z, .3f, [&](int, const Solid &s) {
    if (W.cone(s)) cones.push_back({s.prop, {s.cx,s.y0,s.cz}, propPoint(W.props[s.prop].p)});
    return false;
  });
  if (cones.empty()) return;
  const auto f = propFixture(PR_CONE);
  const auto at = propPoint(p), speed = propPoint(v);
  const auto result = bloodCall<grid_prop_cones>(&f, &at, &speed, cones.data(), cones.size());
  if (result.id >= 0) applyTopple(result.id, result.fall, by);
}
// Send only the new contacts. Reuse Shell::push for the inertia tensor.
bool Contacts::knock(Shell &s, int id, int from) {
  const int pi = W.sol[id].prop;
  const Prop &q = W.props[pi];
  if (q.broken || (size_t)from >= hit.size()) return false;
  const auto f = propFixture(q.kind);
  const gridlock_PropBody body{propPoint(s.G), propPoint(s.c->v), propPoint(s.c->w),
                               s.c->s().mass, s.work, s.bang, s.c->s().cls == VC_CAR};
  const size_t count = hit.size() - from;
  gridlock_PropContact local[16];
  std::vector<gridlock_PropContact> extra;
  if (count > 16) extra.resize(count);
  auto *points = extra.empty() ? local : extra.data();
  for (size_t i = 0; i < count; ++i)
    points[i] = {propPoint(hit[from+i].p), propPoint(hit[from+i].n)};
  const auto result = bloodCall<grid_prop_knock>(&f, &body, points, count);
  if (result.index < 0) return false;
  const Hit &h = hit[from+result.index];
  s.push(h.p, propVec(result.impulse));
  if (result.depth > 0) {
    float full = 0;
    dent(*s.c, h.na, s.local(h.p), s.turnIn(h.n), result.depth, full);
  }
  s.work = result.work;
  if (result.strongest) {
    s.bang = result.bang;
    s.at = h.p;
    s.away = h.n;
  }
  applyTopple(pi, result.fall, s.c->driver);
  return true;
}

// ---- driving -----------------------------------------------------------------
#ifdef GAME_TEST
static float surfaceGrip(int sf) {
  switch (sf) {
    case SF_GRASS:
      return .62f;
    case SF_DIRT:
      return .66f;
    case SF_WOOD:
      return .85f;
    case SF_METAL:
      return .82f;
    case SF_BRICK:
      return .95f;
    case SF_WATER:
      return .3f;
    default:
      return 1;
  }
}
#endif
// Height of the ground under a wheel: the tyre is round, so it meets a kerb a little early and climbs it.
static Ground underWheel(vec3 p, vec3 dir, float r, float yMax) {
  Ground g = W.ground(p.x, p.z, yMax);
  for (float q : {.66f, -.66f}) {
    Ground a = W.ground(p.x + dir.x * r * q, p.z + dir.z * r * q, yMax);
    a.y -= r * .249f;
    if (a.y > g.y) g.y = a.y;
  }
  return g;
}
// Suspension, tyres, engine and steering of a car for one tick: changes its velocity and spin.
// Digressive damping at high shaft speed lets a wheel climb a kerb, then controls rebound.
// Progressive compression stops engage over the last 16% of travel.
#ifdef GAME_TEST
static float wheelLoad(float rest,float travel,float compression,float neighbour,float rate,float speed,float geometry) {
  return bloodCall<grid_wheel_load>(rest, travel, compression, neighbour, rate, speed, geometry);
}
#endif
// Shared by rigid-body contacts and both visible front wheels. The inside
// wheel traces a tighter circle, converging with the outside one at speed.
static float steerAt(int kind,int w,float centre){
  if (w > 1) return 0.0f;
  const auto &s = VEH[kind];
  return bloodCall<grid_steer_at>(w, centre, axleOf(kind, false).track, s.axF - s.axR);
}
#ifdef GAME_TEST
struct PatchFeel {
  float friction, drag, corner;
};
static PatchFeel tyrePatch(int sf,float wet,float speed,float toe,bool loose,bool offroad){
  bool grass=sf==SF_GRASS, soil=grass || sf==SF_DIRT;
  float pace=smooth(3,25,fabsf(speed)), bent=smooth(.025f,.26f,fabsf(toe));
  float grip=surfaceGrip(sf)*(1.f-wet*(grass?.40f:soil?.29f:.26f))*
      (1.f-1.10f*fabsf(toe))*(loose?.81f:1.f);
  // Rolling resistance is a fraction of actual wheel load. Saturate at a
  // crawl so the tyre does not propel the vehicle backwards after stopping.
  float drag=soil?(grass?.073f:.033f)*(.66f+.48f*pace+.73f*wet):0;
  if(offroad && soil){grip*=1.08f;drag*=.84f;}
  drag+=.052f*bent+(loose?.061f:0.f);
  return {grip,drag*(.24f+.76f*smooth(0,2,fabsf(speed))),soil?(grass?7.3f:9.2f):13.5f};
}
// RallyBench-inspired aquaplaning / hydroplaning (MIT, src/physics/tyre.ts): fast tyres over deep wet road puddles lose grip smoothly.
static float rallyAquaplane(float x, float z, int surf, float wet, float speed) {
  if (surf != SF_ASPHALT || wet < .42f || speed < 11.f) return 0.f;
  const float p = .5f + .5f * sinf(x * .13f + cosf(z * .11f) * 1.4f) * cosf(z * .09f - sinf(x * .07f));
  const float depth = .024f * smooth(.58f, .90f, p) * smooth(.42f, 1.f, wet);
  return sat((depth - .004f) / .020f) * sat((speed - 11.f) / 20.f);
}
#endif
// Ported from Komorebi (MIT, Leonxlnx/komorebi src/game/vehicle/tyre.js & steering.js):
// Soft deadzone with zero slope at edge, inverse cubic brush curve, and combined-slip friction ellipse.
#ifdef GAME_TEST
static float komorebiBeyond(float x, float dead) {
  const float a = fabsf(x) - dead;
  return a <= 0.f ? 0.f : sgn(x) * (a * a) / (a + dead);
}
static void komorebiTyre(float slipLong, float slipLat, float peakForce, float peakLong, float peakLat, float slide, float falloff, float &fx, float &fy,
                         float &use) {
  const float x = slipLong / peakLong, y = slipLat / peakLat, k = sqrtf(x * x + y * y);
  if (k < 1e-6f) {
    fx = fy = use = 0.f;
    return;
  }
  float share;
  if (k < 1.f) {
    const float r = 1.f - k;
    share = 1.f - r * r * r;
  } else {
    const float d = falloff * (k - 1.f);
    share = slide + (1.f - slide) / (1.f + d * d);
  }
  const float inv = peakForce * share / k;
  fx = inv * x;
  fy = inv * y;
  use = k;
}
#endif
static void driveCar(Shell &b, float dt) {
  Vehicle &c = *b.c;
  const VehSpec &s = c.s();
  const Feel &f = FEEL[c.kind];
  const float m = s.mass, sp = dot(c.v, b.X), side = dot(c.v, b.Z), a = fabsf(sp), T = suspTravel(c.kind);
  static_assert(DR_NONE == -1 && DR_PLAYER == 0);
  static_assert(VL_HEAD == 1 && VL_BRAKE == 2 && VL_REVERSE == 16 && VL_HORN == 64);
  const float wb = s.axF - s.axR;
  gridlock_DynamicsControls controls{c.thr, c.brakePressure, c.v.y, 0, false, 0};
  gridlock_DriveState driveState{c.gear, c.shiftT, c.rpm, c.engine, false, 0, 0};
  const gridlock_Driveline driveline{f.gears, s.vmax, s.power, f.pull, f.red, f.cam,
      (c.kind == VK_BUS || c.kind == VK_TRUCK) ? 620.f : 850.f, s.drive,
      axleOf(c.kind, false).R, axleOf(c.kind, true).R};
  gridlock_DynamicsInput command{};
  command.speed = sp;
  command.side = side;
  command.wheelbase = wb;
  command.grip = s.grip;
  command.lock = s.steer;
  command.turn = f.turn;
  command.previous = c.steer;
  command.steer = c.in.steer;
  command.throttle = c.in.thr;
  command.brake = c.in.brk;
  command.health = c.health;
  command.wet_time = c.wetT;
  command.blood = c.blood;
  command.time = gTime;
  command.id = c.id;
  command.driver = c.driver;
  command.wounded = c.wound >= 0;
  command.wrecked = c.wrecked;
  command.hand = c.in.hand;
  command.lamps = gEnv.lamps();
  command.horn = c.in.horn;
  command.stuck = c.stuck;
  const auto steering = bloodCall<grid_dynamics_drive>(&controls, &driveState, &driveline, &command,
      c.wv[0], c.wv[1], c.wv[2], c.wv[3], dt);
  const float V = steering.speed, beta = steering.beta;
  const float thr = controls.throttle, brk = controls.pressure;
  const bool dead = controls.dead;
  c.v.y = controls.vertical;
  c.brakePressure = brk;
  c.thr = controls.pedal;
  c.steer = steering.steer;
  c.gear = driveState.gear;
  c.shiftT = driveState.shift;
  c.rpm = driveState.rpm;
  c.engine = driveState.engine;
  const float vg = driveState.limit, push = driveState.push;
  const bool upshifted = driveState.upshift;
  // The host samples the world. One synchronous Blood call then resolves all
  // four wheels in order. Effects retain their original per-wheel RNG order.
  static_assert(SF_ASPHALT==0 && SF_CONCRETE==1 && SF_WOOD==2 && SF_METAL==3 &&
                SF_BRICK==4 && SF_GRASS==5 && SF_DIRT==6 && SF_WATER==7);
  struct RoadNoise {
    float cells[128 * 128];
    RoadNoise() { bloodCall<grid_road_noise>(cells, 128 * 128); }
  };
  static const RoadNoise road;
  auto toBlood = [](vec3 p) -> gridlock_DynamicsVec { return {p.x, p.y, p.z}; };
  auto fromBlood = [](gridlock_DynamicsVec p) -> vec3 { return {p.x, p.y, p.z}; };
  gridlock_ContactMotion motion{};
  motion.velocity = toBlood(c.v);
  motion.angular = toBlood(c.w);
  gridlock_ContactFrame axle{};
  axle.nose = toBlood(b.X);
  axle.up = toBlood(b.Y);
  axle.right = toBlood(b.Z);
  axle.origin = toBlood(b.O);
  axle.centre = toBlood(b.G);
  axle.inertia_x = toBlood(b.i0);
  axle.inertia_y = toBlood(b.i1);
  axle.inertia_z = toBlood(b.i2);
  axle.hero = toBlood(hero.p);
  axle.inv_mass = b.im;
  axle.mass = m;
  axle.axle_f = s.axF;
  axle.axle_r = s.axR;
  axle.track = axleOf(c.kind, false).track;
  axle.height = s.cgY;
  axle.lean = f.lean;
  axle.travel = T;
  axle.steer = c.steer;
  axle.speed = sp;
  axle.wet = gEnv.wet;
  axle.grip = s.grip;
  axle.front_grip = f.front;
  axle.rear_grip = f.rear;
  axle.push = push;
  axle.drive = s.drive;
  axle.brake = brk;
  axle.strength = s.brake;
  axle.pedal = c.thr;
  axle.throttle = thr;
  axle.spin_limit = f.spin;
  axle.gear_limit = vg;
  axle.dt = dt;
  axle.first = lround(gTime * 120.) & 1;
  axle.nose_load=c.noseLoad;
  axle.since_hit=gTime-c.noseAt;
  axle.quick = quickCar(c.kind);
  axle.offroad = c.kind == VK_SUV;
  axle.hand = c.in.hand;
  Ground g[4]{};  // Later leaf effects also read g[2].surf.
  gridlock_ContactWheel wheels[4]{};
  for (int w = 0; w < 4; ++w) {
    auto &row = wheels[w];
    row.radius = axleOf(c.kind, w > 1).R;
    row.toe = c.toe[w];
    row.broken = (c.broken >> (VP_WHEEL_FL + w)) & 1;
    row.loose = (c.loose >> (VP_WHEEL_FL + w)) & 1;
    row.marking = (c.marking >> w) & 1;
    row.mark = toBlood(c.mark[w]);
    row.suspension = c.susp[w];
    row.omega = c.wv[w];
    row.angle = c.spin[w];
    if (b.Y.y < .3f) continue;
    const auto hub = b.world(wheelHub(c.kind, w, 0, c.dent >= 0 ? c.d : nullptr));
    auto &ground = g[w];
    ground = underWheel(hub, b.X, row.radius * (row.broken ? .48f : 1.f), hub.y + T * b.Y.y + .08f);
    row.hub = toBlood(hub);
    row.normal = toBlood(ground.n);
    row.ground = ground.y;
    row.surface = ground.surf;
    row.valid = ground.y >= terrainY(hub.x, hub.z) - .5f;
  }
  bloodCall<grid_wheel_contacts>(&motion, &axle, wheels, 4, road.cells, 128 * 128);
  const int down = motion.down;
  if (down && c.wrecked) {
    const bool first=!(c.contact[0] || c.contact[1] || c.contact[2] || c.contact[3]);
    const auto hit=bloodCall<grid_wreck_landing>(c.v.y,motion.velocity.y,first,len(hero.p-c.p));
    motion.velocity.y=hit.rebound;
    if (hit.volume>0) for (const auto &wheel:wheels) if (wheel.contact) {
      const vec3 p{wheel.hub.x,wheel.ground+.05f,wheel.hub.z};
      fx.sparks(p,c.v*.3f,15);
      fx.dust(p,flat(c.v)*.4f,hit.volume);
      fx.shards(p,{0,1,0},9);
      noiseAt(SX_CRASH,p,hit.volume,.68f);
      noiseAt(SX_THUD,p,hit.volume*.7f,.63f);
      cars.landingShake=std::max(cars.landingShake,hit.shake);
      break;
    }
  }
  const float slide = motion.slide, slam = motion.slam;
  const vec3 slamP = fromBlood(motion.slam_point);
  c.v = fromBlood(motion.velocity);
  c.w = fromBlood(motion.angular);
  for (int i = 0; i < 4; ++i) {
    const int w = i ^ axle.first;
    const auto &row = wheels[w];
    const vec3 last = c.mark[w];
    c.contact[w] = row.contact;
    c.susp[w] = row.suspension;
    c.wv[w] = row.omega;
    c.spin[w] = row.angle;
    c.slip[w] = row.slip;
    c.mark[w] = fromBlood(row.mark);
    if (row.marking) c.marking |= 1 << w;
    else c.marking &= ~(1 << w);
    if (!row.contact) continue;
    const int sf = row.surface;
    const bool soft = sf == SF_GRASS || sf == SF_DIRT;
    const vec3 gp{row.hub.x, row.ground, row.hub.z}, n = fromBlood(row.normal);
    const vec3 velocity = fromBlood(row.velocity);
    if (row.broken) {
      if (!row.marking) continue;
      const float v = row.longitudinal;
      const vec3 vt = fromBlood(row.direction);
      if (row.skid) fx.skid(last, c.mark[w], .055f, 1, sf);
      if (soft) {
        if (debris.r.chance(sat(v / 12) * .4f)) fx.dust(gp, velocity * .3f, .25f);
      } else if (debris.r.chance(sat(v / 9) * .75f)) fx.sparks(gp + n * .03f, vt * .55f + n * debris.r.r(.4f, 1.6f), 1 + (int)(v * .22f));
      if (c.sndT[2] <= 0) noiseAt(SX_SCRAPE_CAR, gp, .16f + .42f * sat(v / 16), debris.r.r(.85f, .95f) + .25f * sat(v / 25)), c.sndT[2] = .16f;
      continue;
    }
    const bool front = w < 2;
    const float vx = row.longitudinal, mk = row.slip, swim = row.swim;
    const vec3 u = fromBlood(row.direction);
    if (row.marking) {
      if (row.skid) fx.skid(last, c.mark[w], axleOf(c.kind, w > 1).W * .92f, soft ? .35f + mk * .4f : row.rubber, sf);
      const bool burnout = c.in.thr > .55f && (c.in.brk > .35f || c.in.hand) && a < 4.5f && !front;
      if (debris.r.chance((burnout ? .65f : soft ? .06f * sat(a / 12) + mk * .2f : mk * mk * .52f)) && len(gp - hero.p) < 90)
        fx.tyre(gp, velocity * .25f + u * (vx - row.omega * row.radius) * .12f, burnout ? 1.f : soft ? sat(a / 14) : std::min(1.f, mk * 1.15f), sf);
    }
    // Komorebi rolling wet-road spray & loose-soil gravel/clod throw (MIT, world/fx/wheels.js).
    if (a > 6.f && len(gp - hero.p) < 75.f) {
      const float rearGain = front ? .42f : 1.f;
      const float gust = .45f + .55f * sinf(gTime * 7.3f + w * 2.1f + c.id * 1.7f);
      if (front && swim > .35f && c.soakT > 2.6f) c.soakT = 0, c.soakK = .45f + .55f * swim, c.soakZ = w & 1 ? .30f : -.30f;
      if (gEnv.wet > .22f) {
        const float mist = (sat((a - 5.5f) / 18.f) * gEnv.wet + swim * .65f) * rearGain;
        if (debris.r.chance(mist * (34.f + 20.f * mk + 30.f * swim) * gust * dt))
          fx.wheelSpray(gp - u * .22f, velocity, -u * sgn(sp), mist + mk * .45f + swim * .55f, true, soft);
      } else if (soft && (a > 8.f || mk > .18f)) {
        const float rip = (sat((a - 6.f) / 20.f) * .35f + mk * .95f) * rearGain;
        if (debris.r.chance(rip * 11.f * gust * dt))
          fx.wheelSpray(gp - u * .18f, velocity, -u * sgn(sp), rip, false, true);
      }
    }
  }
  const float wy = waterY(b.G.x, b.G.z);
  gridlock_DynamicsBody body{};
  body.v = {c.v.x, c.v.y, c.v.z};
  body.w = {c.w.x, c.w.y, c.w.z};
  body.flip = c.flipT;
  body.wet = c.wetT;
  gridlock_DynamicsFrame frame{};
  frame.nose = {b.X.x, b.X.y, b.X.z};
  frame.up = {b.Y.x, b.Y.y, b.Y.z};
  frame.right = {b.Z.x, b.Z.y, b.Z.z};
  frame.speed = V;
  frame.beta = beta;
  frame.forward = sp;
  frame.grip = s.grip;
  frame.hand_gain = f.hand;
  frame.steer = c.in.steer;
  frame.throttle = c.in.thr;
  frame.lean = c.in.lean;
  frame.power = s.power;
  frame.vmax = s.vmax;
  frame.mass = m;
  frame.wing = c.kind == VK_SPORT || c.kind == VK_NSX ? .0016f : honda(c.kind) ? .0011f : .0007f;
  frame.height = b.G.y;
  frame.water = wy;
  frame.half_y = s.half.y;
  frame.contact = down;
  frame.hand = c.in.hand;
  frame.can_right = c.driver >= 0 && c.driver != DR_CIVIL && !dead;
  // Preserve the host geometry before a landing, then replay emissions in
  // simulation order. FX and sound own their own random generators.
  static_assert(VP_BUMP_F==0 && VP_BUMP_R==1 && SF_ASPHALT==0 && SF_GRASS==5 && SF_DIRT==6);
  static_assert((VL_BRAKE|VL_HEAD|VL_REVERSE|VL_HORN)==83);
  gridlock_ChassisState chassis{};
  chassis.random = {debris.r.s};
  chassis.health = c.health;
  chassis.hit_time = c.hitT;
  chassis.hit_speed = c.hitV;
  chassis.skid_timer = c.sndT[0];
  chassis.exhaust = c.exh;
  chassis.pop_until = c.popUntil;
  chassis.pop_next = c.popNext;
  chassis.previous_pedal = c.wasThr;
  chassis.loose = c.loose;
  chassis.lights = c.lights;
  gridlock_ChassisTick tick{};
  tick.centre = {b.G.x, b.G.y, b.G.z};
  tick.hero = {hero.p.x, hero.p.y, hero.p.z};
  tick.slam = slam;
  tick.slide = slide;
  tick.time = gTime;
  tick.rpm = c.rpm;
  tick.red = f.red;
  tick.pedal = c.thr;
  tick.half_x = s.half.x;
  tick.half_z = s.half.z;
  tick.roof_centre = s.cy;
  tick.ridge = Ridge::gate;
  tick.surface = down >= 2 ? g[2].surf : SF_ASPHALT;
  tick.season = gEnv.season;
  tick.signals = controls.signals;
  tick.broken = c.broken;
  tick.running = c.engine && !dead;
  tick.quick = quickCar(c.kind);
  tick.dual = c.kind == VK_SPORT || c.kind == VK_NSX || c.kind == VK_S2000 || c.kind == VK_MUSCLE;
  tick.shifted = upshifted;
  tick.player = c.driver == DR_PLAYER;
  gridlock_ChassisEffects emission{};
  bloodCall<grid_chassis_step>(&body, &frame, &chassis, &tick, &emission, dt);
  auto chassisVec = [](gridlock_DynamicsVec p) -> vec3 { return {p.x,p.y,p.z}; };
  if (emission.depth > 0) {
    float full = 0;
    dent(c, -1, b.turnIn(slamP) + vec3{0,.1f,0}, {0,1,0}, emission.depth, full);
    fx.sparks(b.O + slamP, c.v * .5f, 10);
    fx.dust(b.O + slamP, c.v * .2f, .3f);
    noiseAt(SX_CRASH, b.G, emission.crash_volume, .8f);
  }
  c.health = chassis.health;
  c.hitT = chassis.hit_time;
  c.hitV = chassis.hit_speed;
  c.loose = chassis.loose;
  c.sndT[0] = chassis.skid_timer;
  c.exh = chassis.exhaust;
  c.popUntil = chassis.pop_until;
  c.popNext = chassis.pop_next;
  c.wasThr = chassis.previous_pedal;
  c.lights = chassis.lights;
  debris.r.s = chassis.random.s;
  c.v = chassisVec(body.v);
  c.w = chassisVec(body.w);
  c.flipT = body.flip;
  c.wetT = body.wet;
  const vec3 waterTop{b.G.x,wy,b.G.z};
  if (body.splash) {
    const vec3 entry = chassisVec(body.entry);
    fx.splash(waterTop, emission.splash, flat(entry));
    gEvents.push(EV_SPLASH, waterTop, -entry.y, c.id, c.driver);
    noiseAt(SX_SPLASH, b.G, 1, .8f);
  }
  if (emission.wake) fx.wake(waterTop, flat(c.v), s.half.z);
  if (emission.foam_radius > 0) fx.foam(chassisVec(emission.foam), emission.foam_radius, emission.foam_power);
  if (emission.skid_volume > 0) noiseAt(SX_SKID, b.G, emission.skid_volume, emission.skid_pitch);
  if (emission.exhaust > 0) fx.exhaust(b.world(chassisVec(emission.outlet)), c.v * .4f - b.X * .9f, emission.exhaust);
  auto emitPipes = [&](gridlock_ChassisPop pop) {
    if (pop.power <= 0) return;
    const auto pipe = [&](float side) { return b.world({-s.half.x - .06f, s.cy - s.half.y + .18f, side * s.half.z * .54f}); };
    fx.backfire(pipe(pop.side), -b.X, c.v, pop.power);
    if (pop.second > 0) fx.backfire(pipe(-pop.side), -b.X, c.v, pop.second);
  };
  emitPipes(emission.shift);
  if (emission.backfire_volume > 0) noiseAt(SX_BACKFIRE, b.G, emission.backfire_volume, emission.backfire_pitch);
  emitPipes(emission.overrun);
  if (emission.leaf_life > 0) {
    static const unsigned pal[4] = {0xb8621c, 0xc98a22, 0x8f3416, 0x705622};
    fx.add(b.world(chassisVec(emission.leaf)), chassisVec(emission.leaf_velocity), emission.leaf_life,
           .048f, .052f, rgb(pal[emission.leaf_colour]), .95f, Fx::LEAF, .32f, 1.25f);
  }
}

// ---- damage ------------------------------------------------------------------
// Decide on the unchanged lattice, then replay in order for sounds and debris RNG.
static void shed(Vehicle &c, float bang, vec3 out) {
  const auto &s = c.s();
  if (s.cls != VC_CAR) return;
  const gridlock_CarShedInput hit{{s.half.x,s.half.y,s.half.z}, s.cy, s.door.x, bang, c.kind, c.gen, c.broken, c.stars};
  // bendStep verifies the vec3 layout. Neither view includes the extra cut vertices.
  auto read = [](const vec3 *p) { return reinterpret_cast<const gridlock_DynamicsVec *>(p); };
  const auto plan = bloodCall<grid_car_shed>(&hit, read(c.d), LN, read(c.dv), LN, &carPart(c.kind, VP_WHEEL_FL), 4);
  for (uint64_t i = 0; i < plan.panels; ++i) {
    const int part = plan.order[i];
    if (plan.loose & (1u << part)) c.loose |= 1u << part;
    else tearOff(c, part, out);
  }
  for (uint32_t i = 0; i < plan.cracks; ++i) {
    if (!starGlass(c, plan.u[i], plan.v[i])) break;
    noiseAt(SX_GLASS, c.p, .30f, 1.4f);
  }
  for (uint64_t i = plan.panels; i < plan.count; ++i) {
    const int part = plan.order[i];
    tearOff(c, part, part < VP_WHEEL_FL ? out : out + c.right() * (part & 1 ? 2.f : -2.f));
  }
}
// What a hard hit leaves behind: flakes of paint and trim, crumbs on the road, a radiator that bursts and a horn that will not stop.
static void scatter(Vehicle &c, vec3 at, vec3 v, float bang) {
  const float k = sat(bang / 20);
  fx.burst(at, v + vec3{0, 1.4f, 0}, 5 + (int)(26 * k), 2.2f + 3.5f * k, c.col * .8f, 1, .013f, Fx::TRIM_BIT, 9.8f, 1.3f);
  fx.burst(at, v + vec3{0, 1.2f, 0}, 5 + (int)(24 * k), 2 + 3 * k, {.05f, .05f, .055f}, 1, .017f, Fx::TRIM_BIT, 9.8f, 1.3f);
  if (bang > 9)
    fx.burst(at, v + vec3{0, 2.2f + 2 * k, 0}, 2 + (int)(9 * k), 2 + 3 * k, k > .7f ? c.col * .6f : vec3{.06f, .06f, .065f}, 1, .034f, Fx::TRIM_BIT, 9.8f, 1.5f);
  if (const float g = W.ground(at.x, at.z, at.y + .3f).y; at.y - g < 1.6f && !inRiver(at.x))
    fx.litter({at.x + c.v.x * .06f, g, at.z + c.v.z * .06f}, .6f + 1.1f * k, .30f + .60f * k, c.col);
}
// A moment after a hard hit it shows what else has gone: the radiator, the horn.
static void aftermath(Vehicle &c) {
  Rng &r = debris.r;
  const float bang = c.hitV;
  const vec3 at = c.at({c.s().half.x * .8f, c.s().cy, 0});
  float in = 0;
  for (int q = 0; q < LZ; q++) in = std::max(in, -c.d[((LX - 1) * LY + 1) * LZ + q].x);
  // The mid-engined NSX has its coolant radiator behind the front bumper.
  if (in > .22f && c.boil == 0 && c.kind != VK_BUS && c.kind != VK_SPORT) c.boil = r.r(16, 30), noiseAt(SX_SPRAY, at, .20f, .7f);
  if (in > .28f && bang > 11 && c.stuck == 0 && r.chance(c.driver == DR_PLAYER ? .22f : .4f)) c.stuck = r.r(4, 12);
}
// After the contacts of a tick: health, parts, sound, sparks and the news.
static void suffer(Shell &s, int by) {
  Vehicle &c = *s.c;
  if (s.work == 0 && s.bang == 0 && s.slide == 0 && !c.soft) return;
  static_assert(VK_TRUCK == 9 && VK_BUS == 10 && VP_GLASS_L == 10 && VP_GLASS_RT == 11);
  auto vec = [](vec3 v) { return __builtin_bit_cast(gridlock_DynamicsVec, v); };
  auto xyz = [](gridlock_DynamicsVec v) { return __builtin_bit_cast(vec3, v); };
  const gridlock_CarImpactFrame frame{
      vec(s.O), vec(s.X), vec(s.Y), vec(s.Z), vec(s.at), vec(s.away), vec(s.l0), vec(s.l1),
      vec(s.v0), vec(s.slideV), vec(c.p), s.work, s.bang, s.slide, c.s().mass, c.health,
      c.hitT, c.hitV, c.crushT, c.sndT[1], c.kind, c.s().cls == VC_CAR, c.driver == DR_PLAYER, c.wrecked, c.soft,
      R.lite, c.boil==0 && c.kind!=VK_BUS && c.kind!=VK_SPORT};
  gridlock_CarImpactEffects effects{};
  bloodCall<grid_car_suffer>(&effects, &frame);
  if (effects.damage) {
    c.health = effects.health;
    c.blame = by;
  }
  if (effects.announce) {
    c.noseLoad=effects.dive;
    c.noseAt=gTime;
    gEvents.push(EV_CRASH, s.at, s.bang, c.id, by);
    if (effects.check_wall && W.house(s.wall) && gEvents.now.size() < 256)
      gEvents.now.push_back({EV_WALL, s.at, s.bang, c.id, by, xyz(effects.normal)});
    if (effects.sound_hold > 0) {
      noiseAt(effects.heavy ? SX_CRASH : SX_THUD, s.at, effects.volume, debris.r.r(.9f, 1.1f) * effects.pitch);
      c.sndT[1] = effects.sound_hold;
    }
    if (effects.spark_count)
      for (const auto &edge : effects.edges) {
        const vec3 at = xyz(edge.point);
        fx.sparks(at, xyz(edge.sparks), effects.spark_count);
        fx.dust(at, xyz(edge.dust), effects.dust);
        if (effects.scatter > 0) scatter(c, at, xyz(edge.fragments), effects.scatter);
      }
    if (effects.steam)
      fx.puff(c.at({c.s().half.x*.72f,c.s().cy+.22f,0}),xyz(effects.jet),effects.steam,1.65f,
               {.74f,.74f,.74f},.32f,.22f,-.35f,.72f,Fx::FUME);
    if (effects.pane) tearOff(c, effects.pane, xyz(effects.kick));
  }
  if (effects.reset) {
    c.hitV = effects.hit_speed;
    c.hitT = 0;
    c.idle = 0;
  }
  // Breaking the window may just have claimed the shared sound timer.
  if (effects.scrape_count && c.sndT[2] <= 0) {
    fx.sparks(s.slideP, xyz(effects.scrape_velocity), effects.scrape_count);
    if (debris.r.chance(effects.scrape_chance)) noiseAt(SX_SCRAPE_CAR, s.slideP, effects.scrape_volume, debris.r.r(.9f, 1.1f));
    c.sndT[2] = effects.scrape_hold;
  }
  if (effects.shed) shed(c, effects.strength, xyz(effects.outward));
}
// Smoke, fire and loose parts, at any time and in any mode.
// A sprung door stands out from the side by about 35 degrees (Hang swings the picture round that): hinge and outer edge in the world.
static bool doorOut(const Vehicle &c, int part, vec3 &hinge, vec3 &edge) {
  if (part < VP_DOOR_FL || part > VP_DOOR_RR) return false;
  if (!(c.loose >> part & 1) || c.broken >> part & 1) return false;
  const auto &door = carPartCatalog().doors[c.kind * 4 + part - VP_DOOR_FL];
  hinge = c.at({door.hinge.x, door.hinge.y, door.hinge.z});
  edge = c.at({door.edge.x, door.edge.y, door.edge.z});
  return true;
}
// It is struck at its edge: gives way, or is torn off its hinges, and drags at that side of the car.
static void doorStruck(Vehicle &c, int part, vec3 at, float v, float weight) {  // weight: 1 a post, less for a person
  const vec3 back = norm(flat(c.v)) * -1.f;
  const float side = part == VP_DOOR_FR || part == VP_DOOR_RR ? 1.f : -1.f, k = weight * std::min(v, 14.f);
  c.v += back * (.035f * k), c.w.y -= side * .035f * k;  // that side is held back for a moment
  noiseAt(v > 5 ? SX_CRASH : SX_THUD, at, clampf(.10f + v * .03f, 0, .6f), 1.15f);
  if (weight > .5f) fx.sparks(at, c.v * .4f + vec3{0, 1, 0}, (int)clampf(v, 3, 14));
  if (v * lerp(.6f, 1.f, weight) > 5) tearOff(c, part, back * (v * .7f) + c.right() * (side * 2.5f) + vec3{0, 1.5f, 0});
}
static void upkeep(Vehicle &c, float dt) {
  static_assert(VL_HORN == 64 && VL_FIRE == 128 && VK_BUS == 10);
  const VehSpec &s = c.s();
  const float sp = len(c.v);
  gridlock_UpkeepTick tick{c.hitT, {c.sndT[0], c.sndT[1], c.sndT[2]}, c.hitV, sp, dt, gTime, c.health, c.boil, c.fireT, c.stuck,
                           gDents.puts - c.dentAt, DentPool::N * 2 / 5, c.id, c.loose, c.dent >= 0, c.wrecked,
                           c.mode == VM_SIM, s.cls == VC_CAR, c.contact[0]};
  const auto next = bloodCall<grid_car_upkeep>(&tick);
  c.hitT = tick.hit;
  std::copy_n(tick.sounds, 3, c.sndT);
  Rng &r = debris.r;
  if (next.refresh) {
    c.dent = gDents.put(c.d);
    c.dentAt = gDents.puts;
  }
  if (next.panels) {
    gridlock_UpkeepCursor cursor{};
    for (;;) {
      // tearOff can consume debris.r and clear loose bits before the next panel.
      gridlock_Rng state{r.s};
      const auto event = bloodCall<grid_car_upkeep_panel>(&cursor, &state, c.loose, &tick);
      r.s = state.s;
      if (event.part < 0) break;
      if (event.sparks) {
        vec3 m, h;
        partBox(c.kind, event.part, m, h);
        fx.sparks(c.at({m.x, .03f, event.offset}), c.v * .8f, 2);
      } else {
        tearOff(c, event.part, {0, event.kick, 0});
      }
    }
  }
  if (next.doors && (c.loose >> VP_DOOR_FL & 15u))
    for (int p = VP_DOOR_FL; p <= VP_DOOR_RR; p++)  // shortcut: posts and walls only, other cars once doors have a body of their own
      if (vec3 h, e; doorOut(c, p, h, e)) {
        const vec3 d = e - h, way = c.v * (dt * 1.5f);
        const float l = len(d), w = len(way);
        if (const float t = W.ray(h, d / l, l), u = W.ray(e, way / std::max(w, 1e-4f), w); (t < l - .04f && t > .10f) || u < w - 1e-3f) doorStruck(c, p, t < l - .04f ? h + d * (t / l) : e, sp, 1);
      }
  if (next.scrape && ((c.loose >> VP_BUMP_F | c.loose >> VP_BUMP_R) & 1)) {
    noiseAt(SX_SCRAPE_CAR, c.p, next.volume, next.pitch);
    if (next.sparks && len(c.p - hero.p) < 85) {
      const float bx = (c.loose >> VP_BUMP_F & 1) ? s.half.x * .95f : -s.half.x * .95f;
      fx.sparks(c.at({bx, .08f, next.side * s.half.z}), c.v * .35f + vec3{0, .9f, 0}, next.sparks);
    }
  }
  if (next.aftermath) aftermath(c);
  if (!next.service) return;
  gridlock_UpkeepHeat heat{{s.half.x, s.half.y, s.half.z}, s.cy, c.health, c.stuck, c.boil, c.fireT, c.burn,
                           c.lights, c.kind, c.wrecked, c.engine, s.cls == VC_CAR, s.cls == VC_MOTO && c.driver == DR_NONE, R.lite};
  const auto effect = bloodCall<grid_car_upkeep_heat>(&heat, dt);
  c.stuck = heat.stuck;
  c.boil = heat.boil;
  c.lights = (c.lights & ~VL_HORN) | (heat.lights & VL_HORN);
  if (!effect.active) return;
  const bool nearby = len(c.p - hero.p) < 170;
  vec3 e{effect.origin.x, effect.origin.y, effect.origin.z};
  if (c.dent >= 0) e += latticeAt(s, c.d, e) * .7f;
  float wide = s.half.z * .5f;
  vec3 p = c.at(e), v = c.v * .35f;
  auto puff = [&](float rate, float size, float dark, float rise, float life) {
    if (nearby && r.chance(rate * dt))
      fx.smoke(p + c.right() * r.r(-wide, wide), v + vec3{r.r(-.3f, .5f), rise * r.r(.8f, 1.2f), r.r(-.3f, .3f)}, size * r.r(.8f, 1.25f), dark,
               life * r.r(.8f, 1.2f));
  };
  auto burnUp = [&](float rate, float size) {
    float up = clampf(size, .45f, 1);
    if (nearby && r.chance(rate * dt)) {
      vec3 q = p + c.right() * r.r(-wide, wide) * 1.3f + c.fwd() * r.r(-.5f, .5f);
      fx.fire(q, v + vec3{r.r(-.2f, .3f), r.r(1.3f, 2.5f) * up, r.r(-.2f, .2f)}, size * r.r(.8f, 1.3f), r.r(.42f, .8f) * up);
    }
  };
  if (effect.radiator_rate > 0) {
    // The lateral draw happens even when the radiator is out of sight.
    const vec3 q = c.at({e.x + s.half.x * .16f, e.y + .06f, r.r(-wide, wide) * .7f});
    if (nearby && r.chance(effect.radiator_rate * dt))
      fx.smoke(q, v + vec3{r.r(-.3f, .4f), r.r(1.1f, 2.4f) * effect.radiator_lift, r.r(-.3f, .3f)}, r.r(.45f, .95f), .05f, r.r(.9f, 1.7f),true);
  }
  c.lights = heat.lights;
  c.fireT = heat.fire;
  c.burn = heat.burn;
  if (effect.remove) return cars.remove(c.id);
  if (effect.wreck_fire) {
    if (!nearby || (!effect.smoke && effect.flame_size<=0)) return;
    const auto air=bloodCall<grid_wreck_wind>(gTime,c.p.x,c.p.z);
    const vec3 wind{air.x,0,air.z};
    const vec3 cabin=c.at({0,s.cy+s.half.y*.82f,0});
    if (effect.smoke)
      fx.smoke(lerp(p,cabin,.69f),wind+v+vec3{0,effect.rise,0},effect.size,effect.dark,effect.life);
    if (effect.flame_size>0) {
      // Keep visual variation off the garage and debris random streams.
      Rng &fl=fx.r;
      const vec3 vent=(effect.cabin?cabin:p)+c.right()*fl.r(-wide,wide)+c.fwd()*fl.r(-.34f,.34f);
      fx.fire(vent,v+wind*.46f+vec3{0,fl.r(1.7f,3.1f),0},effect.flame_size*fl.r(.78f,1.14f),fl.r(.48f,.78f),effect.radiance,true);
      if (effect.coal) fx.burst(vent,wind+vec3{0,3,0},1,1,{8,3,.4f},1,.012f,Fx::SPARK,.85f,1.45f);
      if (effect.ash) fx.burst(vent,wind+vec3{0,3,0},1,.85f,{.15f,.12f,.09f},.84f,.017f,Fx::DROP,.62f,2.4f);
      if (effect.spill && c.up().y>.6f && len(c.v)<.9f) {
        vec3 pool=c.at({e.x*.82f,0,s.half.z*1.25f});
        const Ground g=W.ground(pool.x,pool.z,pool.y+.4f);
        if (fabsf(g.y-pool.y)<.45f && g.y>waterY(pool.x,pool.z)) {
          pool.y=g.y+.08f;
          fx.burst(pool,wind*.28f+vec3{0,.74f,0},1,.27f,{1,.53f,.12f},.88f,.21f,Fx::FLAME,-.62f,.62f);
        }
      }
    }
    return;
  }
  if (effect.flame_rate > 0) burnUp(effect.flame_rate, effect.flame_size);
  if (effect.smoke) puff(effect.smoke_rate, effect.size, effect.dark, effect.rise, effect.life);
  if (effect.explode) cars.explode(c.id, c.blame);
}
static bool starGlass(Vehicle &c, vec3 l) {  // l: in the body frame
  gridlock_CarDamage damage{c.broken, c.loose, c.stars};
  const bool hit = bloodCall<grid_car_glass>(&damage, &carPart(c.kind, VP_GLASS_F), l.z, l.y, true);
  c.loose = damage.loose;
  c.stars = damage.stars;
  return hit;
}
inline void Garage::hurt(int i, vec3 p, vec3 dir, float amount, int by) {  // a bullet, a bat or a blast at p, going along dir
  if (i < 0 || !v[i].on || v[i].wrecked) return;
  Vehicle &c = v[i];
  const auto &s = c.s();
  const vec3 l = c.local(p);
  auto vec = [](gridlock_DynamicsVec a) -> vec3 { return {a.x, a.y, a.z}; };
  const gridlock_CarStrike hit{{l.x,l.y,l.z}, {dir.x,dir.y,dir.z}, s.cy, s.half.z, s.seat.x,
                              c.health, amount, s.cls == VC_CAR, c.mode == VM_RAIL, by};
  const auto a = bloodCall<grid_car_hurt>(&hit);
  c.health = a.health;
  if (a.depth > 0) {
    float full = 0;
    dent(c, -1, l, qrot(qconj(c.q), dir), a.depth, full);
    if (a.pane >= 0) {
      bool crack = a.star && starGlass(c, l);
      if (!crack) {
        gridlock_Rng state{r.s};
        const auto glass = bloodCall<grid_car_strike_glass>(&state, &hit, a.pane, c.kind, c.broken, c.loose);
        r.s = state.s;
        c.loose = glass.loose;
        if (glass.tear) tearOff(c, a.pane, vec(glass.kick));
        crack = glass.crack;
      }
      if (crack) noiseAt(SX_GLASS, p, .28f, 1.5f);
    }
  }
  fx.sparks(p, vec(a.sparks), 5);
  if (a.simulate) c.mode = VM_SIM;
  c.blame = a.blame;
}
inline void Garage::explode(int i, int by, bool propelled) {
  Vehicle &c = v[i];
  if (c.wrecked) return;
  using Point = gridlock_DynamicsVec;
  auto point = [](vec3 a) -> Point { return {a.x, a.y, a.z}; };
  auto vec = [](Point a) -> vec3 { return {a.x, a.y, a.z}; };
  const auto &s = c.s();
  const gridlock_BlastSource source{point(c.v), {c.q.x,c.q.y,c.q.z,c.q.w}, c.kind, s.half.x, s.cy, s.mass,
                                     s.cls == VC_CAR, s.cls == VC_MOTO, carArt.engineOut[c.kind], carArt.engineV8[c.kind]};
  Rng &q = debris.r;
  gridlock_Rng state{q.s};
  const auto blast = bloodCall<grid_car_wreck>(&state, &source);
  c.wrecked = blast.wrecked;
  c.health = blast.health;
  c.burn = blast.burn;
  c.fireT = blast.fire;
  c.engine = blast.engine;
  c.siren = blast.siren;
  c.idle = blast.idle;
  const vec3 at = c.at({0, s.cy, 0});
  gEvents.push(EV_WRECKED, at, 0, i, by);
  gEvents.push(EV_EXPLODE, at, 1, i, by);
  fx.explode(at, blast.size,true);
  q.s = state.s;
  noiseAt(SX_BOOM, at, 1.2f, blast.pitch);

  auto eject = [&](bool cargo) {
    gridlock_BlastGear gear[20]{};
    state.s = q.s;
    const auto count = bloodCall<grid_car_gear>(&state, &source, cargo, gear, 20);
    for (uint64_t k = 0; k < count; ++k) {
      const auto &e = gear[k];
      q.s = e.seed;
      const int u=e.unit;
      if(unsigned(u)<Bandit427::Count && carArt.banditUnit[u].n) {
        const auto &part=carArt.banditUnit[u];
        c.ejected|=uint8_t(1u<<u);
        debris.b[debris.add(DEB_BANDIT+u,c.p,c.q,part.c,part.h,e.mass,vec(e.velocity),vec(e.spin),{1,1,1},-1)].burning=e.burning;
        continue;
      }
      const int slot=debris.add(DEB_GEAR + e.mesh, c.at(vec(e.local)), c.q, {}, vec(e.half), e.mass,
                                vec(e.velocity), vec(e.spin), {1,1,1}, -1);
      debris.b[slot].burning=e.burning;
    }
    q.s = state.s;  // trailing chance draws may have skipped the last pieces
  };
  if (blast.cargo) eject(true);
  if (blast.panels) {
    const auto *boxes = &carPart(c.kind, 0);
    for (uint64_t next = 0; next < VP_N;) {
      state.s = q.s;  // tearOff also draws from the debris stream
      const auto panel = bloodCall<grid_car_blast_panel>(&state, &source, next, boxes, VP_N);
      q.s = state.s;
      if (panel.part < 0) break;
      tearOff(c, panel.part, vec(panel.kick));
      next = panel.next;
    }
    eject(false);
    const auto &h = gHull[c.kind];
    // Same checked vec3 layout as dent. Exclude the six extra cut vertices.
    auto read = [](const vec3 *p) { return reinterpret_cast<const Point *>(p); };
    bloodCall<grid_car_blast_nodes>(&state, s.cy, reinterpret_cast<Point *>(c.d), LN,
                                    reinterpret_cast<Point *>(c.dv), LN, read(h.rest), LN, read(h.lo), LN, read(h.hi), LN);
    q.s = state.s;
    c.soft = true;
    c.crushT = 0;
  }
  for (auto &o : v) {
    if (!o.on) continue;
    const auto &model = o.s();
    const vec3 delta = o.at({0, model.cy, 0}) - at;
    const float distance = len(delta);
    if (o.id != i && distance > blast.radius) continue;
    const gridlock_BlastTarget target{point(delta), point(o.local(at)), {-o.q.x,-o.q.y,-o.q.z,o.q.w},
                                      point(o.v), point(o.w), point(model.half), model.mass, model.cy, o.health, o.blame,
                                      o.lane, o.id == i, model.cls == VC_CAR, o.wrecked, o.mode == VM_SIM, propelled};
    state.s = q.s;
    const auto wave = bloodCall<grid_car_blast_wave>(&state, &target, distance, blast.radius, by);
    q.s = state.s;
    o.mode = VM_SIM;
    o.lane = wave.lane;
    o.idle = 0;
    o.v = vec(wave.velocity);
    o.w = vec(wave.spin);
    if (wave.dent) {
      float full = 0;
      dent(o, -1, vec(wave.point), vec(wave.direction), wave.depth, full);
      shed(o, wave.strength, vec(wave.push));
    }
    o.blame = wave.blame;
    o.health = wave.health;
    if (wave.ignite) {
      state.s = q.s;
      o.fireT = bloodCall<grid_car_blast_fire>(&state, o.fireT);
      q.s = state.s;
    }
  }
}

// ---- one tick of every vehicle -----------------------------------------------
static void bikeWrite(const Vehicle &c, VehS &o);
static void bikeStep(Vehicle &c, float dt);  // motorcycles and bicycles, in the bikes module
struct Crash {
  std::vector<Shell> sh;
  std::vector<int> act;
  Contacts con;
};
static Crash crash;
inline void Garage::step(float dt) {
  landingShake=0;
  std::vector<Shell> &sh = crash.sh;
  sh.resize(VEH_MAX);
  crash.act.clear();
  crash.con.hit.clear();
  bool on_[VEH_MAX] = {};
  debris.step(dt);  // on_: in motion this tick
  static_assert(VEH_MAX <= 256 && VK_N <= 256 && VK_BUS == 10);
  gridlock_FleetGlass glass[VEH_MAX];
  size_t screens = 0;
  for (Vehicle &c : v) {
    if (!c.on) continue;
    upkeep(c, dt);
    c.soakT += dt;
    // Capture the current state before driving can reset soakT or put
    // the car to sleep. An unpowered, stationary blade cannot start.
    const bool powered = c.engine && c.driver != DR_NONE;
    if (c.wipe != 0 || powered)
      glass[screens++] = {c.soakT, c.wipe, c.gen, uint8_t(c.id), uint8_t(c.kind), c.s().cls == VC_CAR,
                          c.mode == VM_PARKED, ((c.broken | c.loose) & (1u << VP_GLASS_F)) != 0, powered};
    if (c.mode != VM_SIM) {
      if (c.soft && c.s().cls == VC_CAR) bendStep(c, {0, 0, 0}, dt);
      continue;
    }
    static_assert(DR_NONE == -1 && DR_PLAYER == 0 && VL_HEAD == 1 && VL_BRAKE == 2 && VL_HORN == 64);
    gridlock_VehicleActivity activity{};
    activity.velocity = {c.v.x, c.v.y, c.v.z};
    activity.angular = {c.w.x, c.w.y, c.w.z};
    activity.up_y = c.up().y;
    activity.driver = c.driver;
    activity.throttle = c.in.thr;
    activity.brake = c.in.brk;
    activity.steering = c.in.steer;
    activity.idle = c.idle;
    activity.rpm = c.rpm;
    activity.lights = c.lights;
    activity.stuck = c.stuck;
    activity.horn = c.in.horn;
    activity.jump = c.in.jump;
    activity.soft = c.soft;
    activity.supported = c.contact[0] || c.contact[2];
    activity.car = c.s().cls == VC_CAR;
    activity.engine = c.engine;
    activity.lamps = gEnv.lamps();
    const auto rest = bloodCall<grid_vehicle_rest>(&activity, dt);
    c.idle = rest.idle;
    if (rest.clear_input) {
      c.in = VehCtl();
      c.in.hand = true;
    }
    if (rest.sleeping) {
      c.v = c.w = {0, 0, 0};
      for (float &q : c.wv) q = 0;
      if (rest.park) c.mode = VM_PARKED;
      c.rpm = rest.rpm;
      c.thr = 0;
      c.lights = rest.lights;
      continue;
    }
    if (c.s().cls == VC_CAR) {
      sh[c.id].pose(c);
      driveCar(sh[c.id], dt);
    } else
      bikeStep(c, dt);
    if (!c.on) continue;
    sh[c.id].set(c);
    crash.act.push_back(c.id);
    on_[c.id] = true;
  }
  // Only the stroke is deferred. Never write the sampled splash timer
  // back over this tick's wheel contacts.
  if (screens) {
    bloodCall<grid_fleet_wipers>(glass, screens, gEnv.rain, dt);
    for (size_t k = 0; k < screens; ++k) v[glass[k].slot].wipe = glass[k].stroke;
  }
  // Pair selection needs only positions and hull radii. Contacts may change
  // velocity and wake other vehicles, but positions stay fixed until solve.
  if (!crash.act.empty()) {
    static_assert(VEH_MAX <= 256);
    auto point = [](vec3 p) -> gridlock_DynamicsVec { return {p.x,p.y,p.z}; };
    gridlock_WakeBounds fleet[VEH_MAX]{};
    for (const Vehicle &o : v)
      if (o.on) fleet[o.id] = {point(o.p), gHull[o.kind].R, o.s().cls == VC_CAR, true};
    constexpr size_t limit = VEH_MAX * (VEH_MAX + 1) / 2;
    gridlock_WakePair work[limit];
    auto &hits = crash.con.hit;
    for (size_t first = 0; first < crash.act.size();) {
      const auto end = crash.act.size();
      const auto count = bloodCall<grid_car_wake_pairs>(fleet, VEH_MAX, crash.act.data() + first, end - first, work, limit);
      first = end;  // no pointers into act survive a subsequent push_back
      for (size_t k = 0; k < count; ++k) {
        const auto row = work[k];
        Shell &a = sh[row.source];
        if (row.source == row.target) {
          crash.con.world(a);
          continue;
        }
        Vehicle &o = v[row.target];
        Shell &b = sh[row.target];
        if (!on_[row.target]) {
          b.set(o);
          b.fix();
        }
        const size_t from = hits.size();
        crash.con.pair(a, b);
        if (on_[row.target] || hits.size() == from) continue;

        // Only a new contact against a fixed shell can add to this tick's
        // queue. The pair solver emits at most one hit per skin node.
        const gridlock_PropBody moving{point(a.G), point(a.c->v), point(a.c->w),
                                       a.c->s().mass, a.work, a.bang, a.c->s().cls == VC_CAR};
        const auto velocity = point(o.v);
        gridlock_PropContact contacts[2 * LN];
        const size_t added = hits.size() - from;
        for (size_t q = 0; q < added; ++q)
          contacts[q] = {point(hits[from+q].p), point(hits[from+q].n)};
        const auto action = bloodCall<grid_car_wake_contact>(&moving, &velocity, o.mode == VM_RAIL, o.lane, contacts, added);
        if (!action.activate) continue;
        if (action.reset_input) {
          o.in = VehCtl();
          o.in.brk = action.brake;
        }
        o.lane = action.lane;
        o.mode = VM_SIM;
        o.idle = action.idle;
        b.pose(o);
        crash.act.push_back(o.id);
        on_[o.id] = true;
      }
    }
  }
  solve(dt);
  people(dt);
}
inline void Garage::solve(float dt) {
  resolve(crash.con.hit, dt);
  if (crash.act.empty()) return;
  // Garage::step adds each live slot once, including newly awakened cars.
  // Compute independent poses together, then commit in impact order.
  gridlock_CarStepMotion active[VEH_MAX];
  auto point = [](vec3 p) { return __builtin_bit_cast(gridlock_DynamicsVec, p); };
  for (size_t k = 0; k < crash.act.size(); ++k) {
    const Shell &s = crash.sh[crash.act[k]];
    const Vehicle &c = *s.c;
    const bool car = c.s().cls == VC_CAR;
    active[k] = {point(car ? s.G : c.p), point(c.v), point(c.w), point(s.move),
                 __builtin_bit_cast(gridlock_TrafficQuaternion, c.q), s.X.x, s.X.z, c.s().cgY, car, s.deep};
  }
  bloodCall<grid_car_integrate>(active, crash.act.size(), dt);
  for (size_t k = 0; k < crash.act.size(); ++k) {
    Shell &s = crash.sh[crash.act[k]];
    Vehicle &c = *s.c;
    const auto &m = active[k];
    const bool car = m.car;
    c.p = __builtin_bit_cast(vec3, m.position);
    c.v = __builtin_bit_cast(vec3, m.velocity);
    c.w = __builtin_bit_cast(vec3, m.spin);
    c.q = __builtin_bit_cast(quat, m.rotation);
    s.move = __builtin_bit_cast(vec3, m.shift);
    if (car) {
      float g = terrainY(c.p.x, c.p.z);
      if (c.p.y < g - 2.5f) {
        c.p.y = g + .3f;
        c.v = {0, 0, 0};
      }
    }
    if (car && c.soft) bendStep(c, s.turnIn(c.v - s.v0), dt);
    suffer(s, s.foe >= 0 ? v[s.foe].driver : c.driver);
    debris.kick(s);
  }
}
inline void Garage::write(Snap &s) const {
  for (int i = 0; i < VEH_MAX; i++) {
    const Vehicle &c = v[i];
    VehS &o = s.veh_[i];
    if (!c.on) {
      o.kind = -1;
      continue;
    }
    o.p = c.p;
    o.q = c.q;
    if (c.noseLoad>0 && gTime-c.noseAt<.44f && !c.wrecked) {
      const auto &spec=c.s();
      const float pitch=bloodCall<grid_impact_pitch>(c.noseLoad,gTime-c.noseAt,spec.axF-spec.axR);
      o.q=qmul(c.q,qaxis({0,0,1},pitch));
      const vec3 pivot{spec.axF,0,0};
      o.p+=qrot(c.q,pivot)-qrot(o.q,pivot);
    }
    o.col = c.col;
    o.door = c.door;
    o.steer = c.steer;
    o.spinF = c.spin[0];
    o.spinR = c.spin[2];
    for (int k = 0; k < 4; k++) {
      o.susp[k] = c.susp[k];
      o.slide = k ? std::max(o.slide, c.slip[k]) : c.slip[k];
    }
    o.lean = c.lean;
    o.rpm = c.rpm;
    o.burn = c.burn;
    o.wreckAge=c.wrecked ? c.fireT : -1.f;
    o.ejected = c.ejected;
    if(c.kind==VK_MUSCLE) o.ex[1]=len(c.v);
    o.kind = (int16_t)c.kind;
    o.dent = (int16_t)c.dent;
    o.gen = c.gen;
    o.broken = c.broken;
    o.loose = c.loose;
    o.stars = c.stars;
    o.lights = c.lights | (c.siren ? VL_SIREN : 0);
    o.driver = (int8_t)c.driver;
    o.corpse = (int8_t)c.corpse;
    o.wound = c.wound;
    if (c.s().cls != VC_CAR)
      bikeWrite(c, o);
    else
      o.ex[0] = fabsf(c.wipe);
  }
  debris.write(s);
  for (const Vehicle &c : v)
    if (c.on) {
      VehS &o = s.veh_[c.id];
      o.thr = c.in.thr != 0 ? c.in.thr : c.thr;
      o.gear = (int8_t)(c.mode == VM_SIM ? c.gear : -1);
      o.engine = c.engine;
    }
}
// ---- two wheels --------------------------------------------------------------
// Motorcycles and the BMX. On the ground a bike is a sprung body on two rolling wheels that steers by leaning; in the air it is heading, pitch and lean about
// its centre of mass; quarter pipes, rails and walls have their own ways of moving; once it has thrown its rider it is a rigid body like any other.

// Scoring lives with the other tricks in the stunts module, which comes later in the file.
static void bikeTrick(const std::string &name, float pts, bool fresh = true);  // adds a trick to the running combo; one that is not fresh adds no multiplier
static bool bikeAgain(int rail);
static void bikeDown();
static void bikeHold(float ptsPerSec, float dt);  // keeps the combo alive and growing: wheelies, grinds, burnouts
static void bikeCue(int ev);                      // marks the replay: 0 take-off, 1 trick, 2 grind or wheelie, 3 landing, 5 end of a grind. See TrickRec
static void bikeLand(bool clean);
static void bikeBail(const char *why);
static void bikeNote(const char *s);  // a small message that scores nothing

static const float BG = 11.2f;  // gravity, the same as the skateboard's
enum BikeMode { BM_ROLL, BM_QUARTER, BM_AIR, BM_GRIND, BM_WALL, BM_TUMBLE };
enum BikePose { BZ_NONE, BZ_SUPERMAN, BZ_CANCAN, BZ_NOHAND, BZ_NOFOOT, BZ_XUP, BZ_HEEL, BZ_NACNAC, BZ_CLIFF, BZ_LAZY, BZ_TABLE, BZ_BARSPIN, BZ_WHIP };
struct BikeTune {
  float lean, leanK, steer, accel, turn, balance, spin, flip, wall, drop;
};  // steepest lean, how fast it leans, steering lock, best acceleration, cornering bonus, wheelie angle, air spin and flip speed, wall and landing speeds that
    // throw the rider
static const BikeTune BTUNE[4] = {{.98f, 7.5f, .50f, 8.8f, 1.45f, .74f, 2.4f, 5.4f, 9.0f, 14.5f},
                                  {.72f, 5.5f, .46f, 5.6f, 1.30f, .60f, 1.4f, 4.0f, 9.0f, 12.0f},
                                  {.78f, 8.0f, .62f, 3.8f, 1.35f, .66f, 1.9f, 4.8f, 8.0f, 11.5f},
                                  {.60f, 10.0f, .72f, 3.6f, 1.25f, .62f, 7.4f, 8.4f, 6.8f, 13.0f}};

struct Bike {
  uint32_t gen = 0;
  int mode = BM_ROLL, man = 0;
  float yaw = 0, th = 0, ln = 0, yawV = 0, thV = 0, lnV = 0, bank = 0, s = 0, vl = 0, vy = 0, comp[2] = {}, off = 0,
        crouch = 0;  // man: 1 wheelie or manual, -1 stoppie or nose manual. th nose up, ln right side down; s forward and vl rightward speed over the ground
  float mBal = 0, mBalV = 0, mT = 0, dist = 0, airT = 0, tl = .5f, slope = 0, th0 = 0, turn = 0, rev = 0, slip = 0, skidT = 0, burn = 0, scrape = 0, rest = 0,
        restill = 0, landT = 9, slideD = 0;
  bool wOld = false, sOld = false, manKey = false, popped = false,
       slid = false;  // tl: seconds until touchdown; slope: pitch of the ground there; rev: rest of a half turn out of a backward landing
  bool railNear = false, vert = false;
  int vq = -1;
  vec3 vp;
  float psi = 0, psiV = 0, chi = 0, vu = 0;
  quat q0;
  float blend = 1;  // over a quarter pipe: path point, turn about the ramp's normal, flip. q0, blend: eases out of the last pose
  int rail = -1, gType = 0, lastRail = -1;
  float gs = 0, gv = 0, gT = 0, bal = 0, balV = 0, gSide = 1, noGrind = 0;
  vec3 snap;  // on a rail
  vec3 wn;
  float wallT = 0;
  float barGo = 0, whipGo = 0, barAsk = 0, whipAsk = 0, still = 0;
  int barN = 0, whipN = 0, hold = 0;
  float holdT = 0;
  bool named = false;
  float ex[BX_N] = {}, crank = 0;
  int pose = 0;
  vec3 lastP, lastV, lastW, fling;
  int over = -1;
  quat lastQ;  // fling: how fast the rider leaves the bike when he is thrown; he keeps most of his speed when it stops dead. over: the car he goes over, or -1
  float railYaw = 0, railLean = 0, sleep = 0, cam = 0;
};
static Bike gBikes[VEH_MAX];
static struct {
  Input in;
  int id = -1;
} gBikeIn;  // the player's keys, for tricks

// Turns the player's keys into controls. Call once per tick for the bike being ridden.
static VehCtl bikeCtl(const Input &in, const Vehicle &c) {
  VehCtl k;
  bool w = in.down[K_UP], s = in.down[K_DOWN];
  float sp = c.speed();
  k.thr = w ? 1.f : 0;
  if (s) {
    if (sp > .8f || w)
      k.brk = c.s().cls == VC_BICYCLE && gBikes[c.id].man > 0 ? 0 : 1;
    else
      k.thr = -.6f;
  }
  k.steer = in.ax != 0 ? in.ax : (in.down[K_RIGHT] ? 1.f : 0) - (in.down[K_LEFT] ? 1.f : 0);
  if (in.gas > 0) k.thr *= in.gas;
  if (in.brake > 0) k.brk *= in.brake;
  k.horn = in.down[K_HORN];
  k.lean = in.down[K_MANUAL] || in.down[K_X] ? 1.f : 0;
  if (c.s().cls == VC_BICYCLE)
    k.jump = in.down[K_OLLIE];
  else
    k.hand = in.down[K_OLLIE];
  gBikeIn.in = in;
  gBikeIn.id = c.id;
  return k;
}

struct WheelHit {
  float lift;
  vec3 n;
  int id, surf;
};                                                       // lift: how far the wheel has to rise to clear the ground, negative in the air
static WheelHit wheelProbe(vec3 hub, vec3 f, float R) {  // a wheel is round, so kerbs and stairs lift it before the axle gets there
  static const float A[] = {0, .45f, -.45f, .9f, -.9f, 1.25f, -1.25f};
  WheelHit o{-1e9f, {0, 1, 0}, -1, 0};
  for (float a : A) {
    vec3 p = hub + f * (R * sinf(a));
    Ground g = W.ground(p.x, p.z, hub.y + .04f);
    float l = g.y - (hub.y - R * cosf(a));
    if (l > o.lift) o = {l, g.n, g.id, g.surf};
  }
  return o;
}
static bool bikeNear(const Vehicle &c) { return len(c.p - hero.p) < 70; }  // close enough to hear and to see smoke
static void bikeSfx(const Vehicle &c, int s, float vol, float pitch = 1) { snd.at(s, c.p, vol, pitch); }
static float trackYaw(const Bike &b, vec3 v) { return len(flat(v)) > .6f ? atan2f(v.z, v.x) : b.yaw; }

struct RailAt {
  int i;
  float s;
  vec3 p, d;
};                // a place on a rail: which one, how far along, where, and which way it runs
struct BikeSim {  // one tick of one bike
  Vehicle &c;
  Bike &b;
  const VehSpec &s;
  const BikeGeo &g;
  const BikeTune &t;
  const int k;
  const bool bmx, me;
  const float dt;
  float lost = 0;
  int over = -1;  // lost: speed that knocking things over cost this tick; over: the vehicle it hit hardest
  BikeSim(Vehicle &v, Bike &bb, float d)
      : c(v), b(bb), s(v.s()), g(BIKE[bikeIdx(v.kind)]), t(BTUNE[bikeIdx(v.kind)]), k(bikeIdx(v.kind)), bmx(k == 3), me(v.driver == DR_PLAYER), dt(d) {}
  bool hit(int key) const { return me && gBikeIn.id == c.id && gBikeIn.in.hit[key]; }
  bool down(int key) const { return me && gBikeIn.id == c.id && gBikeIn.in.down[key]; }
  vec3 F() const { return yawDir(b.yaw); }
  vec3 Rt() const { return {-sinf(b.yaw), 0, cosf(b.yaw)}; }
  float L() const { return s.axF - s.axR; }
  quat rot(float roll) const { return qmul(qmul(qaxis({0, 1, 0}, -b.yaw), qaxis({0, 0, 1}, b.th)), qaxis({1, 0, 0}, roll)); }
  void pose() {
    quat q = rot(b.ln + b.bank);
    b.blend = std::min(1.f, b.blend + dt * 4.5f);
    c.q = b.blend < 1 ? qlerp(b.q0, q, smooth(0, 1, b.blend)) : q;
  }
  void ease() {
    b.q0 = c.q;
    b.blend = 0;
  }

  // ---- the rider comes off ----
  void thrown(float mag, const char *why, vec3 kick, vec3 spin) {
    if (c.driver >= 0) {
      gEvents.push(EV_BAIL, c.p + vec3{0, .8f, 0}, mag, c.id, c.driver);
      if (me) bikeBail(why);
      if (dot(b.fling, b.fling) == 0) b.fling = c.v;
    }
    c.driver = DR_NONE;
    c.in = VehCtl();
    b.mode = BM_TUMBLE;
    b.sleep = 0;
    b.man = 0;
    b.vert = false;
    b.rail = -1;
    c.v += kick;
    c.w = spin;
    for (float &e : b.ex) e = 0;
    b.pose = 0;
    b.crank = 0;
    c.health = std::max(.05f, c.health - mag * .012f);
    bikeSfx(c, mag > 7 ? SX_CRASH : SX_BAIL, sat(mag / 14) * .7f + .25f);
    if (mag > 9 && k == 0) c.broken |= 1u << VP_LAMP_L;
  }
  void fall(float mag, const char *why) {
    vec3 f = F(), r = Rt();
    float sd = b.ln != 0 ? sgn(b.ln) : 1;
    thrown(mag, why, {0, .8f, 0}, f * (sd * 3.2f) + r * (sgn(b.thV) * std::min(3.f, fabsf(b.thV))) + vec3{0, -b.yawV * .4f, 0});
  }

  // Pushes the bike out of walls and other vehicles. Returns the speed it met them with, and the way out in n.
  float walls(vec3 &n, bool &jam) {
    float worst = 0;
    int met = 0;
    over = -1;
    vec3 f = F() * cosf(b.th);
    const float rad = bmx ? .22f : .28f, step = b.mode == BM_AIR ? .40f : bmx ? .24f : .37f;
    n = {0, 0, 0};
    vec3 vel = c.v;
    if (b.mode == BM_AIR && (fabsf(cosf(b.th)) < .5f || b.vert)) f = f * .3f;
    for (float x : {s.axF + s.wheelR - rad, 0.f, s.axR - s.wheelR + rad}) {
      vec3 q = c.p + f * x, q0 = q, w;
      q.y = c.p.y + x * sinf(b.th);
      if (b.mode == BM_AIR)
        q.y = std::max(q.y, c.p.y - .3f);
      else if (x != 0)
        for (float y = c.p.y, u = .16f;; u += .16f) {
          u = std::min(u, fabsf(x));
          Ground gr = W.ground(c.p.x + f.x * sgn(x) * u, c.p.z + f.z * sgn(x) * u, y + step);
          y = std::max(y - .16f, gr.y);
          if (u >= fabsf(x)) {
            q.y = std::max(q.y, y);
            break;
          }
        }  // stairs are climbed one at a time
      vec3 q1 = q;
      int who = -1;
      if (b.mode != BM_QUARTER && W.collide(q, rad, step, 1.35f, w, -1, &who)) {
        float vn = -dot(vel, w);
        int pi = W.sol[who].prop;
        if (pi >= 0 && gives(W.props[pi].kind, vn, s.mass)) {
          topple(pi, q + w * -rad + vec3{0, .5f, 0}, w, vn, vel, c.driver);
          float m = PROPS[W.props[pi].kind].mass;
          lost += vn * m / (m + s.mass);
        } else {
          vec3 d = flat(q - q1);
          c.p += d;
          if (vn > worst) {
            worst = vn;
            over = -1;
          }
          n += w;
          met++;
        }
      }
      for (auto &o : cars.v) {
        if (!o.on || o.id == c.id || fabsf(o.p.x - q0.x) > 7 || fabsf(o.p.z - q0.z) > 7) continue;
        const VehSpec &e = o.s();
        vec3 l = o.local(c.p + f * x + vec3{0, .4f, 0});
        if (l.y > e.cy + e.half.y * (o.s().cls == VC_CAR ? .85f : 1.f) || l.y < -1) continue;
        float dx = e.half.x + rad - fabsf(l.x), dz = e.half.z + rad - fabsf(l.z);
        if (dx <= 0 || dz <= 0) continue;
        vec3 w2 = dx < dz ? o.dir({sgn(l.x), 0, 0}) : o.dir({0, 0, sgn(l.z)});
        c.p += flat(w2) * std::min(dx, dz);
        float vn = -dot(vel - o.v, w2);
        if (vn > 0) {
          if (vn > worst) {
            worst = vn;
            over = o.id;
          }
          if (vn > 3 && c.driver >= 0) gEvents.push(EV_CRASH, q0, vn, o.id, c.driver);
          if (vn > 4 && e.cls == VC_CAR) {
            if (o.mode == VM_RAIL) {
              o.lane = -1;
              o.in = VehCtl();
              o.in.brk = 1;
            }
            o.mode = VM_SIM;
            o.idle = 0;
            vec3 at = q0 + vec3{0, .6f, 0} - w2 * rad;
            cars.hurt(o.id, at, -w2, std::min(.36f, vn * .0155f * std::min(1.f, .35f + s.mass / 260)), c.driver);
            o.w.y += dot(cross(at - o.p, w2 * -vn), vec3{0, 1, 0}) * s.mass / (e.mass * e.half.x * e.half.x * .6f);
          }
          if (o.mode == VM_SIM) o.v -= w2 * (vn * std::min(.6f, s.mass / e.mass));
        }
        n += w2;
      }
    }
    jam = met > 1 && len(n) < .7f;
    if (len(n) > .01f) n = norm(flat(n));
    return worst;  // jam: pushed from both ends at once
  }
  // A glancing blow is steered along, and he holds on through a harder one of those; a square one stops the bike or throws the rider.
  bool bump(vec3 &vel) {
    kickCones(c.p, c.v, c.driver);
    vec3 n;
    bool jam = false;
    lost = 0;
    float hit = walls(n, jam);
    if (lost > 0) {
      float v = len(vel);
      vel *= std::max(0.f, 1 - lost * 1.2f / std::max(v, 1.f));
      c.health = std::max(.05f, c.health - lost * .006f);
      if (lost > t.wall * .6f && c.driver >= 0) {
        c.v = vel;
        thrown(lost, "Slammed!", {0, 2.4f, 0}, Rt() * -3.f);
        return true;
      }
    }
    if (jam) vel *= expf(-14 * dt);
    if (len(n) < .5f) return false;
    float vn = dot(vel, n);
    if (vn < 0) vel -= n * (vn * 1.12f);
    if (hit <= 1.2f) return false;
    bikeSfx(c, hit > 4 ? SX_CRASH : SX_THUD, sat(hit / 12) * .8f + .1f);
    if (hit > 2.5f) {
      fx.sparks(c.p + n * -.4f + vec3{0, .5f, 0}, vel, (int)hit);
      if (c.driver >= 0) gEvents.push(EV_CRASH, c.p, hit, c.id, c.driver);
      c.health = std::max(.05f, c.health - hit * .006f);
    }
    if (hit > t.wall * (1 + .55f * sat(1 - hit / (len(b.lastV) * .6f + .1f))) && c.driver >= 0) {
      c.v = vel;
      b.fling = b.lastV * .72f + n * .6f;
      b.over = over;
      vec3 up{0, 2.2f + hit * .10f, 0};
      thrown(hit, "Slammed!", up, cross(vec3{0, 1, 0}, n) * -(hit * .35f) + vec3{0, sgn(cross(n, vel).y) * 2, 0});
      return true;
    }
    float a = atan2f(vel.z, vel.x), d = wrapPi(a - b.yaw);
    if (len(flat(vel)) > 1.5f && fabsf(d) < 1.2f) b.yaw += d * .5f;
    return false;
  }

  // ---- taking off ----
  void toAir(bool pop) {
    b.mode = BM_AIR;
    b.airT = 0;
    b.vert = false;
    b.popped = pop;
    b.th0 = b.th;
    b.turn = 0;
    b.wOld = down(K_UP);
    b.sOld = down(K_DOWN);
    b.man = 0;
    b.barN = b.whipN = 0;
    b.yawV *= pop ? .3f : .15f;
    b.off = 0;
    b.rev = 0;
    b.ex[BX_BACK] *= .5f;
    if (me && (pop || c.v.y > 1.6f)) bikeCue(0);
    predict();
  }
  void hop(float ch) {
    float up = 2.9f + 2.4f * ch;
    c.v = F() * b.s + Rt() * b.vl + vec3{0, std::max(b.vy, 0.f) * .55f + up, 0};
    b.thV = 1.7f;
    toAir(true);
    b.crouch = 0;
    bikeSfx(c, SX_POP, .4f + .3f * ch, .8f);
  }
  void predict() {  // where and when the wheels come down
    vec3 p = c.p, v = c.v;
    const float h = .05f;
    b.tl = 3;
    b.slope = 0;
    b.railNear = false;
    RailAt ra;
    for (int i = 0; i < 60; i++) {
      vec3 q = p + v * h;
      if (me && bmx && v.y < 1 && i < 16 && !b.railNear) b.railNear = findRail(p, .9f, -.3f, .35f, ra);
      v.y -= BG * h;
      Ground gr = W.ground(q.x, q.z, std::max(p.y, q.y) + .3f);
      if (q.y <= gr.y && v.y < 0) {
        b.tl = i * h;
        vec3 f = F();
        b.slope = clampf(atan2f(-dot(gr.n, f), gr.n.y), -.8f, .8f);
        return;
      }
      p = q;
    }
  }

  // ---- both wheels (or one) on the road ----
  void roll() {
    // Front penetration changes the height used for the rear world query.
    // Use the host sag for both hub placement and spring rate.
    const gridlock_BikeGeometry geometry{s.axF, s.axR, s.cgY, BIKE_SAG, bmx};
    gridlock_BikeSuspension suspension{};
    suspension.position = {c.p.x, c.p.y, c.p.z};
    suspension.velocity.y = b.vy;
    suspension.pitch = b.th;
    suspension.pitch_rate = b.thV;
    suspension.bank = b.bank;
    suspension.landed = b.landT;
    const float ct = cosf(b.th), st = sinf(b.th);
    vec3 f = F(), r = Rt();
    WheelHit w[2];
    bool on[2];
    for (int i = 0; i < 2; ++i) {
      const float ax = i ? s.axR : s.axF, travel = i ? g.susR : g.susF;
      const float hy = s.wheelR - BIKE_SAG * travel, X = ax * ct - hy * st;
      vec3 hub = c.p + f * X;
      hub.y = suspension.position.y + ax * st + hy * ct;
      w[i] = wheelProbe(hub, f, s.wheelR);
      gridlock_BikeProbe probe{};
      probe.normal = {w[i].n.x, w[i].n.y, w[i].n.z};
      probe.forward = {f.x, f.y, f.z};
      probe.lift = w[i].lift;
      probe.previous = b.comp[i];
      probe.travel = travel;
      probe.offset = X;
      probe.pitch_sine = st;
      probe.speed = b.s;
      probe.front = i == 0;
      probe.rider = c.driver >= 0;
      probe.manual = b.man != 0;
      b.comp[i] = bloodCall<grid_bike_spring>(&suspension, &geometry, &probe, dt);
      c.contact[i ? 2 : 0] = on[i] = b.comp[i] > 0;
    }
    const bool gr = on[0] || on[1];
    const float push = suspension.push;
    c.p.y = suspension.position.y;
    b.th = suspension.pitch;
    b.thV = suspension.pitch_rate;
    b.vy = suspension.velocity.y;
    b.landT = suspension.landed;
    // Two-wheel drive, braking and steering use the same contact samples.
    static_assert(SF_WOOD == 2 && SF_METAL == 3 && SF_GRASS == 5 && SF_DIRT == 6);
    gridlock_BikeDrive state{};
    state.speed = b.s;
    state.side = b.vl;
    state.yaw = b.yaw;
    state.turn_rate = b.yawV;
    state.lean = b.ln;
    state.lean_rate = b.lnV;
    state.slip = b.slip;
    state.burn_time = b.burn;
    state.remaining_turn = b.rev;
    state.slope = b.slope;
    gridlock_BikeRoad road{};
    road.power = s.power;
    road.mass = s.mass;
    road.vmax = s.vmax;
    road.accel = t.accel;
    road.braking = s.brake;
    road.grip = s.grip;
    road.wheelbase = L();
    road.lean_limit = t.lean;
    road.lean_rate = t.leanK;
    road.steering_lock = t.steer;
    road.cornering = t.turn;
    road.throttle = c.in.thr;
    road.brake = c.in.brk;
    road.steer = c.in.steer;
    road.push = push;
    road.wet = gEnv.wet;
    road.front_surface = w[0].surf;
    road.rear_surface = w[1].surf;
    road.manual = b.man;
    road.front = on[0];
    road.rear = on[1];
    road.rider = c.driver >= 0;
    road.hand = c.in.hand;
    road.bmx = bmx;
    const auto response = bloodCall<grid_bike_roll>(&state, &road, dt);
    float sp = state.speed;  // balance() may still change this before b.s is committed.
    b.vl = state.side;
    b.yaw = state.yaw;
    b.yawV = state.turn_rate;
    b.ln = state.lean;
    b.lnV = state.lean_rate;
    b.slip = state.slip;
    b.burn = state.burn_time;
    b.rev = state.remaining_turn;
    b.slope = state.slope;
    const bool burn = response.burnout, lock2 = response.locked;
    b.slid = lock2;
    f = yawDir(response.frame_yaw);
    r = {-f.z, 0, f.x};
    if (response.check_fall) {
      c.v = f * sp + r * b.vl + vec3{0, b.vy, 0};
      float sl = b.slip;
      if (!lock2 && fabsf(sl) < 1.15f && !bmx && fabsf(sl) > .86f && len(c.v) > 14) {
        thrown(len(c.v), "High side!", {0, 3.4f, 0}, f * (sgn(sl) * -6.5f) + vec3{0, -sgn(sl) * 2, 0});
        return;
      }
      if (fabsf(sl) > 1.1f) {
        thrown(len(c.v) * .7f, "Low side!", {0, .3f, 0}, f * (sgn(sl) * 4.f));
        return;
      }
    }
    // wheelies and stoppies are a balancing act, like manuals on the board
    balance(sp, on);
    if (b.mode != BM_ROLL) return;
    const float ac = response.pitch_force;
    // the body moves about its centre of mass after the balance correction
    suspension.pitch_rate = b.thV;
    gridlock_BikeTravel motion{};
    motion.forward = {f.x, f.y, f.z};
    motion.right = {r.x, r.y, r.z};
    motion.speed = sp;
    motion.side = b.vl;
    motion.slope = b.slope;
    motion.pitch_force = ac;
    motion.manual = b.man != 0;
    bloodCall<grid_bike_body>(&suspension, &geometry, &motion, dt);
    b.s = sp;
    b.th = suspension.pitch;
    b.thV = suspension.pitch_rate;
    b.bank = suspension.bank;
    c.p = {suspension.position.x, suspension.position.y, suspension.position.z};
    c.v = {suspension.velocity.x, suspension.velocity.y, suspension.velocity.z};
    if (bump(c.v)) return;
    b.s = dot(c.v, F());
    b.vl = dot(c.v, Rt());
    if (c.driver >= 0 && fabsf(b.th) > 1.45f) {
      fall(5, b.th > 0 ? "Looped it!" : "Over the bars!");
      return;
    }
    if (gr) {
      b.off = 0;
      Ground deep = W.ground(c.p.x, c.p.z, c.p.y + .5f);
      if (deep.y > c.p.y + .20f && !b.man) c.p.y = deep.y - .02f;
    } else if ((b.off += dt) > (b.vy > 1 ? .02f : .05f)) {
      toAir(false);
      return;
    }
    rollExtras(burn, lock2, w[1].surf, on);
    if (b.mode == BM_ROLL) quarterEntry(w);
  }
  void balance(float &sp, const bool *on) {
    gridlock_BikeBalance state{b.man, b.mT, b.dist, b.mBal, b.mBalV, b.thV, sp, b.manKey, b.wOld, b.sOld};
    const gridlock_BikeBalanceInput input{b.th, t.balance, float(c.gen), c.in.lean, c.in.brk, b.rev != 0,
                                         on[0], on[1], c.driver >= 0, me, bmx, down(K_UP), down(K_DOWN)};
    const auto feedback = bloodCall<grid_bike_balance>(&state, &input, dt);
    b.man = state.mode;
    b.mT = state.seconds;
    b.dist = state.distance;
    b.mBal = state.offset;
    b.mBalV = state.rate;
    b.thV = state.pitch_rate;
    sp = state.speed;
    b.manKey = state.latched;
    b.wOld = state.old_up;
    b.sOld = state.old_down;

    const bool rear = feedback.direction > 0;
    const char *name = bmx ? (rear ? "Manual" : "Nose Manual") : rear ? "Wheelie" : "Stoppie";
    if (feedback.start_points) {
      bikeCue(2);
      bikeTrick(name, feedback.start_points);
    }
    if (feedback.hold_rate) bikeHold(feedback.hold_rate, dt);
    if (feedback.severity) {
      c.v = F() * sp + vec3{0, 1, 0};
      b.s = sp;
      thrown(feedback.severity, rear ? "Looped it!" : "Over the bars!", F() * (rear ? -.5f : 1.f), Rt() * b.thV * 1.2f);
      return;
    }
    if (feedback.distance_points) bikeTrick(fmt("%s %d ft", name, (int)(b.dist * 3.28f)), feedback.distance_points);
    if (feedback.lost) bikeNote("Lost it");
  }
  void rollExtras(bool burn, bool lock2, int surf, const bool *on) {
    const float prior_slide = b.slideD;
    gridlock_BikeGroundState state{b.crouch, b.skidT, b.scrape, b.slideD, b.named};
    const gridlock_BikeGroundInput input{b.s, b.vl, b.slip, c.in.brk, b.burn, b.ln, t.lean, bmx, me, b.man != 0,
                                        c.in.jump && c.driver >= 0, on[0] || on[1], burn, lock2, bikeNear(c),
                                        surf == SF_GRASS, surf == SF_DIRT};
    const auto feedback = bloodCall<grid_bike_ground_tricks>(&state, &input, dt);
    b.crouch = state.crouch;
    b.skidT = state.skid_timer;
    b.scrape = state.scrape_timer;
    b.slideD = state.slide_distance;
    b.named = state.named;
    if (feedback.hop) {
      hop(feedback.hop);
      return;
    }
    vec3 rear = c.p + F() * s.axR + vec3{0, .06f, 0};
    if (feedback.skid_sound) bikeSfx(c, SX_SKID, bmx ? .12f : .30f, bmx ? 1.5f : 1.1f);
    if (feedback.smoke_rate)
      for (int n = fx.rate(6, feedback.smoke_rate, dt); n > 0; n--)
        fx.smoke(rear, F() * (burn ? -1.6f : b.s * .2f) + vec3{0, .7f, 0}, burn ? 1.1f : .7f, .12f, burn ? 1.8f : 1.1f);
    if (feedback.dust_rate)
      for (int n = fx.rate(7, feedback.dust_rate, dt); n > 0; n--)
        fx.burst(rear, F() * -1.f + vec3{0, 1.2f, 0}, 1, .8f, {.30f, .22f, .14f}, .7f, .035f, 2, 9, .7f);
    if (feedback.burn_sound) bikeSfx(c, SX_SKID, .28f, 1.25f);
    if (feedback.burn_start) {
      bikeCue(2);
      bikeTrick("Burnout", feedback.burn_start);
    }
    if (feedback.burn_hold) bikeHold(feedback.burn_hold, dt);
    if (feedback.slide_start) {
      bikeCue(2);
      bikeTrick("Powerslide", feedback.slide_start);
    }
    if (feedback.slide_hold) bikeHold(feedback.slide_hold, dt);
    if (feedback.slide_end) bikeTrick(fmt("Powerslide %d ft", (int)(prior_slide * 3.28f)), feedback.slide_end);
    if (feedback.sparks)
      for (int n = fx.rate(8, 40, dt); n > 0; n--) fx.sparks(c.at({-.25f, .1f, sgn(b.ln) * .3f}), c.v, 1);
    if (feedback.scrape_sound) bikeSfx(c, SX_SCRAPE, .10f, 1.3f);
  }

  // ---- quarter pipes: the wheels follow the curve ----
  void quarterEntry(const WheelHit *w) {
    int qi = -1;
    for (int i = 0; i < 2; i++)
      if (w[i].id >= 0 && W.sol[w[i].id].t == SOL_QUARTER) qi = w[i].id;
    if (qi < 0) {
      b.vq = -1;
      return;
    }
    const Solid &q = W.sol[qi];
    float u, v;
    q.local(c.p.x, c.p.z, u, v);
    if (fabsf(v) > q.hz || u > q.hx || u < -q.hx - s.axF - .15f) return;
    if (c.p.y > q.yb - .15f) return;
    b.mode = BM_QUARTER;
    b.vq = qi;
    b.man = 0;
    b.vp = c.p;
    b.vp.y = quarterTop(q, c.p);
    b.s = b.s / std::max(.4f, cosf(b.th));
    b.vl = 0;
    b.rev = 0;
    ease();
    b.blend = .45f;
  }
  static float quarterTop(const Solid &q, vec3 p) {
    float u, v;
    q.local(p.x, p.z, u, v);
    return u < -q.hx ? q.ya : q.top(u);
  }
  // Walks along the surface from p; past the coping it carries on straight. d is updated to the final direction.
  vec3 along(const Solid &q, vec3 p, vec3 &d, float dist) const {
    const int N = 6;
    float h = dist / N;
    for (int i = 0; i < N; i++) {
      float u, v, sl = 0;
      q.local(p.x, p.z, u, v);
      if (u > q.hx) {
        p += d * h;
        continue;
      }
      if (u > -q.hx) q.top(u, &sl);
      vec3 n = norm(vec3{-sl * q.cs, 1, -sl * q.sn});
      vec3 e = projPlane(d, n);
      if (len(e) > .01f) d = norm(e);
      p += d * h;
      q.local(p.x, p.z, u, v);
      if (u <= q.hx) p.y = u < -q.hx ? q.ya : q.top(u);
    }
    return p;
  }
  void quarter() {
    const Solid &q = W.sol[b.vq];
    float u, v, sl = 0;
    q.local(b.vp.x, b.vp.z, u, v);
    if (u > -q.hx) q.top(std::min(u, q.hx), &sl);
    vec3 o{q.cs, 0, q.sn}, n = norm(vec3{-sl * q.cs, 1, -sl * q.sn}), d = F();
    const VehCtl &in = c.in;
    d = norm(d + vec3{0, -dot(d, n) / std::max(n.y, .05f), 0});
    float asp = fabsf(b.s), steer = in.steer * lerp(1.f, .75f, sat(asp / 9));
    b.ln = damp(b.ln, steer * .45f * sat(asp / 3), 7, dt);
    float om = steer * std::min(3.4f, asp * tanf(t.steer) / L());
    vec3 rt = cross(d, n);
    om += dot(vec3{0, -1, 0}, rt) * 2.1f * sat(asp / 2) * sgn(b.s);
    d = norm(d + rt * (om * dt));
    b.yaw = atan2f(d.z, d.x);
    b.yawV = om;  // gravity swings the nose downhill
    float a = -BG * d.y + (in.thr > 0 && b.s < s.vmax ? std::min(s.power * 1000 / s.mass / std::max(asp, 3.f), t.accel) * in.thr * .9f : 0);
    b.s += a * dt;
    b.s -= sgn(b.s) * std::min(fabsf(b.s), (.15f + in.brk * s.brake * BG * .8f) * dt);
    vec3 e = d * sgn(b.s);
    vec3 p1 = along(q, b.vp, e, fabsf(b.s) * dt);
    vec3 vel = (p1 - b.vp) / dt;
    b.vp = p1;
    q.local(b.vp.x, b.vp.z, u, v);
    c.v = vel;
    if (fabsf(v) > q.hz) {
      c.p = b.vp;
      b.vy = vel.y;
      b.s = dot(vel, F());
      toAir(false);
      return;
    }
    if (u < -q.hx - s.axF - .2f) {
      b.mode = BM_ROLL;
      c.p = b.vp;
      b.th = 0;
      b.thV = 0;
      b.vy = 0;
      b.comp[0] = BIKE_SAG * g.susF;
      b.comp[1] = BIKE_SAG * g.susR;
      b.vq = -1;
      if (b.s < -.5f) b.rev = PI * (in.steer < 0 ? -1.f : 1.f);
      return;
    }
    if (bmx) {
      if (in.jump)
        b.crouch = std::min(1.f, b.crouch + dt / .32f);
      else if (b.crouch > 0 && dot(vel, o) > .5f && u > -q.hx * .2f) {
        float rise = 2 * BG * std::max(0.f, q.yb - b.vp.y), e2 = len(vel) * len(vel) - rise;
        if (e2 > 0) {
          float s2 = sqrtf(e2) + 1.9f * b.crouch;
          b.s = sqrtf(s2 * s2 + rise) * sgn(b.s);
        }
        b.crouch = 0;
        bikeSfx(c, SX_POP, .4f, .8f);
      } else if (!in.jump)
        b.crouch = 0;
    }
    if (u >= q.hx - .015f || b.vp.y > q.yb - .01f) {
      lip(q, vel, o);
      return;
    }
    vec3 df = d, dr = -d;
    vec3 pf = along(q, b.vp, df, s.axF), pr = along(q, b.vp, dr, -s.axR), ch = norm(pf - pr);
    c.p = pr + ch * -s.axR;
    b.th = asinf(clampf(ch.y, -1, 1));
    b.yaw = len(flat(ch)) > .05f ? atan2f(ch.z, ch.x) : b.yaw;
    float side = dot(norm(projPlane(n, ch)), Rt());
    b.bank = damp(b.bank, asinf(clampf(side, -1, 1)) * .9f, 10, dt);
    for (int i = 0; i < 2; i++) b.comp[i] = damp(b.comp[i], (i ? g.susR : g.susF) * std::min(.95f, BIKE_SAG + asp * asp / q.R * .012f), 14, dt);
    c.contact[0] = c.contact[2] = true;
    if (bump(c.v)) return;
  }
  void lip(const Solid &q, vec3 vel, vec3 o) {
    c.p = b.vp;
    c.v = vel;
    if (vel.y < 1.7f || down(K_DOWN)) {
      c.v = o * std::max(1.5f, dot(vel, o)) + vec3{0, std::max(vel.y * .9f, 2.4f), 0};
      b.th = std::min(b.th, 1.0f);
      toAir(true);
      ease();
      return;
    }
    float al = dot(vel, vec3{-q.sn, 0, q.cs});
    float side = c.in.steer != 0 ? sgn(c.in.steer) : fabsf(al) > .5f ? sgn(al) : 1.f;
    toAir(false);
    b.vert = true;
    b.airT = 0;
    b.vu = q.hx - .30f;
    b.psi = 0;
    b.psiV = side * .5f;
    b.chi = 0;
    b.slope = side;
    ease();
    if (me) bikeCue(0);
    bikeSfx(c, SX_CLANK, .3f);
  }
  void vertAir() {
    const Solid &q = W.sol[b.vq];
    vec3 o{q.cs, 0, q.sn}, sd{-q.sn, 0, q.cs};
    float u, v;
    b.airT += dt;
    c.v.y -= BG * dt;
    q.local(b.vp.x, b.vp.z, u, v);
    if (fabsf(v) > q.hz + .3f) {
      b.vert = false;
      b.yaw = trackYaw(b, c.v);
      b.th = -.3f;
      ease();
      return;
    }
    float dy = b.vp.y - q.top(b.vu), kk = c.v.y * c.v.y + 2 * BG * dy;
    b.tl = kk > 0 ? (c.v.y + sqrtf(kk)) / BG : 0;
    float now = dot(c.v, o);
    c.v += o * (damp(now, clampf((b.vu - u) / std::max(b.tl, .10f), -2.2f, 2.2f), 14, dt) - now);
    b.vp += c.v * dt;
    float st = c.in.steer;
    if (st != 0)
      b.psiV = damp(b.psiV, st * 7.6f, 6, dt);
    else {
      float a = b.psi + b.psiV * .22f, goal = PI * (2 * roundf((a - PI * b.slope) / TAU) + b.slope);
      b.psiV = damp(b.psiV, clampf((goal - b.psi) / std::max(.10f, b.tl * .85f), -8, 8), 9, dt);
    }
    b.psi += b.psiV * dt;
    flips(b.chi, 0);
    b.chi += b.thV * dt;
    b.turn = b.psi;
    vec3 U = norm(o * -1.f + vec3{0, .18f, 0}), E = norm(projPlane({0, 1, 0}, U)), S = norm(projPlane(sd, U)), f = E * cosf(b.psi) + S * sinf(b.psi);
    quat qv = qbasis(f, U);
    vec3 cg = b.vp + qrot(qv, {0, s.cgY, 0});
    qv = qmul(qv, qaxis({0, 0, 1}, b.chi));
    b.blend = std::min(1.f, b.blend + dt * 4);
    c.q = b.blend < 1 ? qlerp(b.q0, qv, smooth(0, 1, b.blend)) : qv;
    c.p = cg - qrot(c.q, {0, s.cgY, 0});
    airTricks();
    if (b.vp.y <= quarterTop(q, b.vp) + .01f && c.v.y < 0) {
      float imp = -c.v.y, e1 = fabsf(wrapPi(b.psi - PI)), e0 = fabsf(wrapPi(b.psi)), e2 = fabsf(wrapPi(b.chi));
      b.vert = false;
      b.vp.y = quarterTop(q, b.vp);
      if (std::min(e1, e0) > .95f || e2 > .95f || b.ex[BX_POSE] > .6f || trickOpen()) {
        b.yaw = atan2f(-o.z, -o.x);
        b.th = -1;
        thrown(imp, e2 > .95f ? "Under-rotated!" : "Hung up!", {0, 1, 0}, Rt() * (b.thV * .6f));
        return;
      }
      float clean = std::min(e1, e0) + e2;
      vec3 dn = o * -1.f;
      bool fakie = e0 < e1;
      b.yaw = atan2f(dn.z, dn.x) + (fakie ? PI : 0) + wrapPi(b.psi - (fakie ? 0 : PI)) * .6f;
      b.s = std::max(2.f, len(c.v)) * (clean > .5f ? .8f : .97f) * (fakie ? -1.f : 1.f);
      b.mode = BM_QUARTER;
      ease();
      b.blend = .3f;
      float n = roundf(fabsf(b.psi) / PI);
      landed(clean < .5f, imp * .4f, (int)n, (int)roundf(fabsf(b.chi) / TAU), b.chi > 0, true);
      b.th = -.9f;
      b.thV = 0;
      b.ln = 0;
    }
  }

  // ---- in the air ----
  void flips(float ang, float level) {  // W and S turn the bike over; let go and it settles at the nearest level it can reach
    if (!down(K_UP)) b.wOld = false;
    if (!down(K_DOWN)) b.sOld = false;
    int want = down(K_DOWN) && !b.sOld ? 1 : down(K_UP) && !b.wOld ? -1 : 0;
    if (b.railNear && b.airT < 1.2f && fabsf(b.thV) < 3) want = 0;
    if (want && b.airT > .06f)
      b.thV = damp(b.thV, want * t.flip, 9, dt);
    else {
      float goal = level + TAU * roundf((ang + b.thV * .20f - level) / TAU);
      b.thV = damp(b.thV, clampf((goal - ang) / std::max(.12f, std::min(b.tl, .9f) * .7f), -t.flip, t.flip), 8, dt);
    }
  }
  bool trickOpen() const {
    return bloodCall<grid_bike_trick_open>(b.barGo - b.ex[BX_BARS], b.whipGo - b.ex[BX_WHIP]);
  }
  void airTricks() {
    static_assert(BZ_NONE == 0 && BZ_SUPERMAN == 1 && BZ_CANCAN == 2 && BZ_NOHAND == 3 && BZ_NOFOOT == 4 &&
                  BZ_XUP == 5 && BZ_HEEL == 6 && BZ_NACNAC == 7 && BZ_CLIFF == 8 && BZ_LAZY == 9 && BZ_TABLE == 10);
    gridlock_BikeAirState state{};
    state.bar = {b.ex[BX_BARS], b.barGo, b.barAsk, b.barN};
    state.whip = {b.ex[BX_WHIP], b.whipGo, b.whipAsk, b.whipN};
    state.pose = b.pose;
    state.blend = b.ex[BX_POSE];
    state.hold = b.hold;
    state.seconds = b.holdT;
    state.named = b.named;
    const gridlock_BikeAirInput input{me, bmx, b.airT, b.tl, down(K_SHOVE), down(K_TRE), down(K_HARD),
                                      down(K_IMP), down(K_INDY), down(K_METHOD), down(K_KICK), down(K_HEEL)};
    const auto feedback = bloodCall<grid_bike_air_tricks>(&state, &input, dt);
    b.ex[BX_BARS] = state.bar.angle;
    b.barGo = state.bar.goal;
    b.barAsk = state.bar.request;
    b.barN = state.bar.catches;
    b.ex[BX_WHIP] = state.whip.angle;
    b.whipGo = state.whip.goal;
    b.whipAsk = state.whip.request;
    b.whipN = state.whip.catches;
    b.pose = state.pose;
    b.ex[BX_POSE] = state.blend;
    b.hold = state.hold;
    b.holdT = state.seconds;
    b.named = state.named;

    // Replay and audio keep their original order when both rotations finish together.
    if (feedback.start_bar) {
      bikeCue(1);
      bikeSfx(c, SX_WHOOSH, .45f, 1.2f);
    }
    if (feedback.start_whip) {
      bikeCue(1);
      bikeSfx(c, SX_WHOOSH, .5f, .85f);
    }
    auto caught = [&](int count, const char *name, float points) {
      if (!points) return;
      static const char *prefix[] = {"", "Double ", "Triple ", "Quad "};
      bikeTrick(std::string(prefix[std::clamp(count - 1, 0, 3)]) + name, points);
      bikeSfx(c, SX_CATCH, .45f);
    };
    caught(b.barN, "Barspin", feedback.bar_points);
    caught(b.whipN, "Tailwhip", feedback.whip_points);
    if (feedback.start_pose) {
      bikeCue(1);
      bikeSfx(c, SX_WHOOSH, .35f);
    }
    if (feedback.pose_points) {
      static const char *names[] = {"", "Superman", "Can-Can", "No-Hander", "No-Footer", "X-Up",
                                    "Heel Clicker", "Nac-Nac", "Cliffhanger", "Lazyboy", "Tabletop"};
      bikeTrick(b.pose == BZ_TABLE && !bmx ? "Whip" : names[b.pose], feedback.pose_points);
    }
    if (feedback.hold_rate) bikeHold(feedback.hold_rate, dt);
  }
  void air() {
    for (float &q : b.comp) q *= expf(-12 * dt);
    if (b.vert) {
      vertAir();
      return;
    }
    b.airT += dt;
    b.noGrind = std::max(0.f, b.noGrind - dt);
    if (me ? fmodf(b.airT, .04f) < dt : fmodf(b.airT, .2f) < dt)
      predict();
    else
      b.tl = std::max(0.f, b.tl - dt);
    vec3 cgL{0, s.cgY, 0}, cg = c.p + qrot(rot(b.ln + b.bank), cgL);
    c.v.y -= BG * dt;
    cg += c.v * dt;
    float st = c.driver >= 0 ? c.in.steer : 0, ty = trackYaw(b, c.v), per = bmx ? PI : TAU, back = bmx ? 1 : 1.7f;
    if (b.railNear && c.v.y < 1.5f && fabsf(b.yawV) < 2 && b.airT < 1.2f) st = 0;  // steering towards a rail picks the grind instead of a spin
    if (st != 0 && b.airT > .05f)
      b.yawV = damp(b.yawV, st * t.spin, bmx ? 7 : 4, dt);
    else {
      float a = b.yaw + b.yawV * .20f, goal = ty + per * roundf((a - ty) / per);
      b.yawV = damp(b.yawV, clampf((goal - b.yaw) / std::max(.12f, std::min(b.tl, 1.f) * .8f), -t.spin * back, t.spin * back), 8, dt);
    }
    b.yaw += b.yawV * dt;
    b.turn += b.yawV * dt;
    flips(b.th, (fabsf(wrapPi(b.yaw - ty)) > PI / 2 ? -b.slope : b.slope) + (b.popped && bmx ? .42f * smooth(.38f, .05f, b.airT) : 0));
    b.th += b.thV * dt;
    float lt = st * (bmx ? .28f : .42f) * sat(b.tl * 2 - .3f);
    b.lnV += (40 * (lt - b.ln) - 9 * b.lnV) * dt;
    b.ln += b.lnV * dt;
    b.bank = damp(b.bank, 0, 5, dt);
    c.p = cg - qrot(rot(b.ln + b.bank), cgL);
    airTricks();
    if (bmx && b.airT > .05f && !b.noGrind && c.v.y < 2 && seekRail()) return;
    vec3 v0 = c.v, ah = c.p + norm(flat(c.v) + F() * .01f) * .45f;
    if (len(flat(c.v)) > 1.5f) {
      Ground up = W.ground(ah.x, ah.z, c.p.y + .48f);
      if (up.y > c.p.y + .02f && up.y > W.ground(c.p.x, c.p.z, c.p.y + .2f).y + .08f) {
        c.p.y += (up.y + .02f - c.p.y) * std::min(1.f, 24 * dt);
        c.v.y = std::max(c.v.y, .9f);
      }
    }  // the wheels just make it over an edge
    if (bump(c.v)) return;
    if (bmx && len(c.v - v0) > .3f && wallRide(v0)) return;
    if (c.p.y < W.ground(c.p.x, c.p.z, c.p.y + 1).y - .25f && b.airT > .1f) {
      Ground gg = W.ground(c.p.x, c.p.z, c.p.y + 1);
      c.p.y = gg.y;
    }
    // touchdown
    vec3 f = F();
    float lift = 0;
    WheelHit best{};
    bool touch = false;
    for (int i = 0; i < 2; i++) {
      float hy = s.wheelR - BIKE_SAG * (i ? g.susR : g.susF);
      vec3 hub = c.p + qrot(rot(b.ln + b.bank), {i ? s.axR : s.axF, hy, 0});
      WheelHit w = wheelProbe(hub, f, s.wheelR);
      if (w.lift > 0 && dot(c.v, w.n) < .5f) {
        if (!touch || w.lift > lift) {
          lift = w.lift;
          best = w;
        }
        touch = true;
      }
    }
    vec3 head = c.p + qrot(rot(b.ln + b.bank), {-.05f, 1.30f, 0});
    bool dome = c.driver >= 0 && head.y < W.ground(head.x, head.z, std::max(head.y, c.p.y) + .3f).y + .10f;
    if (dome) {
      thrown(std::max(4.f, -c.v.y), "On your head!", {0, 1, 0}, Rt() * b.thV * .5f);
      return;
    }
    if (touch && b.airT > .03f) touchdown(best, lift);
  }
  void touchdown(const WheelHit &w, float lift) {
    const vec3 f = F();
    const gridlock_BikeLandingContact contact{
        {w.n.x, w.n.y, w.n.z}, {f.x, f.y, f.z}, {c.v.x, c.v.y, c.v.z},
        lift, b.yaw, b.th, b.th0, b.thV, b.ln, b.turn, b.airT, t.drop, b.ex[BX_POSE],
        trickOpen(), c.driver >= 0, bmx, b.popped, b.hold == BZ_XUP};
    const auto result = bloodCall<grid_bike_touchdown>(&contact);
    b.vy = c.v.y;
    if (result.failure) {
      static const char *reasons[] = {"", "Over the bars!", "Looped it!", "Low side!", "Sideways!",
                                      "Backwards!", "Hands on the bars!", "Didn't catch it!", "Too high!"};
      thrown(result.severity, reasons[result.failure], {0, 1.2f, 0}, Rt() * result.right_spin + f * result.forward_spin);
      return;
    }
    c.p.y += result.lift;
    b.mode = BM_ROLL;
    b.landT = 0;
    b.th = result.pitch;
    b.s = result.speed;
    b.vl = result.side;
    b.comp[0] = b.comp[1] = 0;
    b.off = 0;
    b.thV = result.pitch_rate;
    b.lnV = 0;
    b.man = 0;
    if (result.realign) b.rev = result.remaining_turn;
    landed(result.clean, result.impact, result.halves, result.flips, result.back, false);
    if (me && c.in.lean > .5f) b.manKey = false;
  }
  void landed(bool clean, float imp, int halves, int flip, bool back, bool vert) {
    const gridlock_BikeLandingScore score{b.airT, imp, halves, flip, b.barN != 0, b.whipN != 0, b.popped, vert, me, bmx};
    const auto feedback = bloodCall<grid_bike_landed>(&score);
    bikeSfx(c, SX_LAND, feedback.volume, feedback.pitch);
    if (feedback.dust) fx.burst(c.p, c.v * .15f, feedback.dust, .8f, {.7f, .66f, .6f}, .14f, .07f, 1, -.1f, .7f);
    if (feedback.thud) bikeSfx(c, SX_THUD, .3f);
    if (feedback.air_event) gEvents.push(EV_AIR, c.p, b.airT, c.id, c.driver);
    b.ex[BX_BARS] = b.ex[BX_WHIP] = b.barGo = b.whipGo = 0;
    b.hold = 0;
    if (!me) return;
    const int deg = halves * 180;
    const char *twice = flip > 1 ? "Double " : "";
    switch (feedback.trick) {
      case 1: bikeTrick(std::string(twice) + (back ? "Flair" : "Front Flair"), feedback.points); break;
      case 2: bikeTrick(fmt("%sCork %d", twice, deg), feedback.points); break;
      case 3: bikeTrick(std::string(flip > 2 ? "Triple " : twice) + (back ? "Backflip" : "Frontflip"), feedback.points); break;
      case 4: bikeTrick("Truckdriver", feedback.points); break;
      case 5: bikeTrick(fmt("%d Whip", deg), feedback.points); break;
      case 6: bikeTrick(fmt("%d", deg), feedback.points); break;
      case 7: bikeTrick("Air", feedback.points); break;
    }
    if (feedback.air_bonus) bikeTrick(fmt("%.1f s Air", b.airT), feedback.air_bonus);
    if (feedback.bank)
      bikeLand(clean);
    else
      bikeDown();
  }

  // ---- pegs on metal and stone ----
  // Keep the world's traversal order. Reuse storage across short prediction steps.
  gridlock_BikeRailChoice railQuery(vec3 at, bool seek, float radius, float low, float high) const {
    static thread_local std::vector<gridlock_BikeRailEdge> edges;
    edges.clear();
    for (int i : W.railList(at, 2.f)) {
      const Rail &rail = W.rails[i];
      for (size_t j = 1; j < rail.p.size() && j - 1 < rail.d.size(); ++j) {
        const vec3 a = rail.p[j - 1], end = rail.p[j];
        edges.push_back({i, rail.d[j - 1], {a.x, a.y, a.z}, {end.x, end.y, end.z}});
      }
    }
    if (edges.empty()) return {};
    const gridlock_BikeRailQuery request{{at.x, at.y, at.z}, {c.v.x, c.v.y, c.v.z}, s.wheelR,
                                         b.lastRail, b.noGrind, radius, low, high, seek, dt};
    return bloodCall<grid_bike_rail_query>(&request, edges.data(), edges.size());
  }
  static RailAt railAt(const gridlock_BikeRailChoice &pick) {
    return {pick.rail, pick.distance, {pick.point.x, pick.point.y, pick.point.z},
            {pick.direction.x, pick.direction.y, pick.direction.z}};
  }
  bool findRail(vec3 at, float rad, float lo, float hi, RailAt &o) const {
    const auto pick = railQuery(at, false, rad, lo, hi);
    if (!pick.matched) return false;
    o = railAt(pick);
    return true;
  }
  bool seekRail() {
    const auto pick = railQuery(c.p, true, 0, 0, 0);
    if (pick.matched) {
      grindOn(railAt(pick));
      return true;
    }
    if (pick.assisted) c.v = {pick.velocity.x, pick.velocity.y, pick.velocity.z};
    return false;
  }
  void grindOn(const RailAt &q) {
    const gridlock_BikeGrindEntry input{{c.p.x, c.p.y, c.p.z}, {c.v.x, c.v.y, c.v.z},
                                        {q.p.x, q.p.y, q.p.z}, {q.d.x, q.d.y, q.d.z}, W.rails[q.i].side,
                                        b.yaw, c.in.steer, down(K_UP), down(K_DOWN), b.wOld, b.turn, b.airT};
    const auto start = bloodCall<grid_bike_grind_on>(&input);
    b.gSide = start.side;
    b.mode = BM_GRIND;
    b.rail = q.i;
    b.gs = q.s;
    b.gv = start.speed;
    b.gT = b.bal = b.balV = 0;
    b.snap = c.p;
    ease();
    b.gType = start.style;
    if (me) {
      static const char *names[] = {"Double Peg", "Icepick", "Toothpick", "Feeble", "Smith", "Sprocket Slide"};
      bikeCue(2);
      if (start.half_turns) bikeTrick(fmt("%d In", start.half_turns * 180), 90 * start.half_turns);
      b.turn = 0;
      const bool again = bikeAgain(q.i);
      bikeTrick(names[b.gType], start.points * (again ? .5f : 1), !again);
    }
    bikeSfx(c, SX_CLANK, .6f, .9f);
    fx.sparks(q.p, c.v, 8);
    b.ex[BX_BARS] = b.ex[BX_WHIP] = b.barGo = b.whipGo = 0;
    b.hold = 0;
  }
  void grind() {
    const Rail &q = W.rails[b.rail];
    const bool available = q.p.size() > 1;
    vec3 d{}, p{};
    if (available) p = q.at(b.gs, &d);
    gridlock_BikeGrindState state{b.gs, b.gv, b.gT, b.railYaw, b.bal, b.balV, b.scrape, b.crouch,
                                  b.yaw, b.th, b.ln, {c.v.x, c.v.y, c.v.z}};
    const gridlock_BikeGrindTrack track{{p.x, p.y, p.z}, {d.x, d.y, d.z}, {c.p.x, c.p.y, c.p.z},
                                         {b.snap.x, b.snap.y, b.snap.z}, q.total, b.gSide, c.in.steer,
                                         s.axF, s.axR, s.wheelR, float(c.gen), b.rail, b.gType,
                                         available, q.closed, me, c.in.jump, q.surf == SF_METAL && bikeNear(c)};
    const auto motion = bloodCall<grid_bike_grind_step>(&state, &track, dt);
    if (!motion.moving) {
      offRail(state, motion);
      return;
    }
    b.gs = state.distance;
    b.gv = state.speed;
    b.gT = state.time;
    b.railYaw = state.rail_yaw;
    b.bal = state.balance;
    b.balV = state.balance_rate;
    b.scrape = state.scrape;
    b.crouch = state.crouch;
    if (motion.hold_rate) bikeHold(motion.hold_rate, dt);
    auto vec = [](gridlock_DynamicsVec v) { return vec3{v.x, v.y, v.z}; };
    if (motion.sparks)
      for (int n = fx.rate(9, 46, dt); n > 0; n--)
        fx.sparks(p + vec(motion.right) * (b.gSide * .04f), vec(motion.direction) * (-b.gv * .3f), 1);
    b.yaw = state.yaw;
    b.th = state.pitch;
    b.ln = state.lean;
    b.bank = b.lnV = b.thV = b.yawV = 0;
    b.s = b.gv;
    b.vl = 0;
    pose();
    const vec3 peg = qrot(rot(b.ln), vec(motion.peg));
    const vec3 want = vec(motion.target) - peg + vec3{0, .02f, 0} + vec(motion.correction);
    c.p = lerp(vec(motion.approach), want, motion.blend);
    c.v = vec(state.velocity);
    c.contact[0] = c.contact[2] = false;
    if (motion.exit) {
      offRail(state, motion);
      if (motion.fall) fall(motion.fall, "Lost the grind!");
      return;
    }
    vec3 normal;
    bool jam;
    const float hit = walls(normal, jam);
    if (hit > 0) offRail(state, motion, hit, normal);
  }
  void offRail(const gridlock_BikeGrindState &state, const gridlock_BikeGrindMotion &motion, float hit = 0, vec3 normal = {}) {
    const gridlock_DynamicsVec n{normal.x, normal.y, normal.z};
    const auto result = bloodCall<grid_bike_grind_exit>(&state, &motion, &n, hit, t.wall, b.gSide);
    if (result.slam) {
      const auto &r = motion.right;
      thrown(hit, "Slammed!", {0, 2, 0}, vec3{r.x, r.y, r.z} * -4.f);
      return;
    }
    if (!result.leave) return;
    if (me) bikeCue(5);
    b.lastRail = b.rail;
    b.noGrind = result.cooldown;
    b.rail = -1;
    c.v = {result.velocity.x, result.velocity.y, result.velocity.z};
    b.th = result.pitch;
    b.s = result.speed;
    toAir(motion.pop);
    ease();
    if (motion.pop) bikeSfx(c, SX_POP, .5f, .85f);
  }

  // ---- riding along a wall ----
  bool wallRide(vec3 v0) {
    vec3 n = norm(c.v - v0);
    n = flat(n);
    if (len(n) < .7f || !down(K_OLLIE) || b.vert || b.airT < .08f) return false;
    n = norm(n);
    vec3 al = projPlane(v0, n);
    al = flat(al);
    float sp = len(al);
    if (sp < 3.2f || c.p.y < W.ground(c.p.x, c.p.z, c.p.y).y + .35f) return false;
    vec3 p = c.p + vec3{0, .6f, 0};
    if (W.ray(p, -n, 1.6f, true) > 1.5f) return false;
    b.mode = BM_WALL;
    b.wn = n;
    b.wallT = 0;
    b.yaw = atan2f(al.z, al.x);
    c.v = norm(al) * sp + vec3{0, std::max(v0.y, 1.4f), 0};
    ease();
    bikeCue(2);
    bikeTrick("Wall Ride", 300);
    bikeSfx(c, SX_CURB, .6f);
    return true;
  }
  void wall() {
    b.wallT += dt;
    c.v.y -= BG * .42f * dt;
    vec3 n = b.wn, p = c.p + n * .4f + vec3{0, .25f, 0};
    float d = W.ray(p, -n, 1.4f, true);
    c.p += c.v * dt;
    bikeHold(260, dt);
    quat q = qbasis(norm(c.v + vec3{0, .4f, 0}), norm(n + vec3{0, .35f, 0}));
    b.blend = std::min(1.f, b.blend + dt * 7);
    c.q = qlerp(b.q0, q, smooth(0, 1, b.blend));
    Ground gr = W.ground(c.p.x, c.p.z, c.p.y + .1f);
    if (d < 1.3f) c.p += -n * (std::min(d - .42f, .06f));
    bool go = !down(K_OLLIE);
    if (go || d > 1.3f || b.wallT > 1.1f || c.p.y < gr.y + .1f) {
      vec3 out = n * (go ? 3.0f : 1.6f) + vec3{0, go ? 3.2f : .6f, 0};
      c.v += out;
      b.yaw = atan2f(c.v.z, c.v.x);
      b.th = 0;
      b.ln = 0;
      b.thV = b.lnV = 0;
      b.noGrind = 0;
      toAir(go);
      ease();
      if (go) bikeSfx(c, SX_POP, .5f, .85f);
    }
  }

  // ---- on its own: a rigid body on a dozen contact points ----
  void tumble() {
    if (b.sleep > .6f) {
      c.v = c.w = {0, 0, 0};
      return;
    }
    const vec3 I{.10f, .42f, .40f};
    const float R = s.wheelR;
    const gridlock_TumbleInput input{
        {c.v.x, c.v.y, c.v.z}, {c.w.x, c.w.y, c.w.z}, {g.grip.x, g.grip.y, g.grip.z},
        dt, BG, R, s.axF, s.axR, g.foot.y, s.half.z, s.seat.x, s.seat.y, s.cgY, bmx};
    gridlock_DynamicsVec contacts[13]{};
    const auto init = bloodCall<grid_bike_tumble_init>(&input, contacts, std::size(contacts));
    c.v = {init.v.x, init.v.y, init.v.z};
    c.w = {init.w.x, init.w.y, init.w.z};
    const float cy = init.cy;
    vec3 cg = c.at({0, cy, 0}) + c.v * dt;
    c.q = qnorm(qmul(qaxis(norm(c.w + vec3{0, 1e-6f, 0}), len(c.w) * dt), c.q));
    int touch = 0;
    float worst = 0;
    auto invI = [&](vec3 x) {
      vec3 l = qrot(qconj(c.q), x);
      return qrot(c.q, vec3{l.x / I.x, l.y / I.y, l.z / I.z});
    };
    for (int it = 0; it < 2; it++)
      for (const auto &local : contacts) {
        const vec3 q{local.x, local.y, local.z};
        vec3 r = qrot(c.q, q - vec3{0, cy, 0}), p = cg + r;
        Ground gr = W.ground(p.x, p.z, std::max(p.y, cg.y) + .25f);
        float pen = gr.y - p.y;
        if (pen <= 0) continue;
        touch++;
        cg.y += pen * (it ? .3f : .5f);
        vec3 n = gr.n, vr = c.v + cross(c.w, r);
        float vn = dot(vr, n);
        if (vn < 0) {
          worst = std::max(worst, -vn);
          float rn = 1 + dot(cross(invI(cross(r, n)), r), n), j = -vn * (vn < -2 ? 1.22f : 1.f) / rn;
          vec3 J = n * j, vt = vr - n * vn;
          float tl = len(vt);
          if (tl > .01f) {
            vec3 td = vt / tl;
            float rt = 1 + dot(cross(invI(cross(r, td)), r), td);
            J -= td * std::min(tl / rt, j * .55f + BG * dt * .16f);
          }
          c.v += J;
          c.w += invI(cross(r, J));
        }
      }
    for (float x : {0.f, s.axF, s.axR}) {
      vec3 p = cg + qrot(c.q, {x, x != 0 ? R - cy : 0, 0}) - vec3{0, .3f, 0}, p0 = p, n;
      if (!W.collide(p, x != 0 ? R * .9f : .34f, .25f, .7f, n)) continue;
      cg.x += p.x - p0.x;
      cg.z += p.z - p0.z;
      float vn = dot(c.v, n);
      if (vn < 0) {
        c.v -= n * (vn * 1.3f);
        c.w = c.w * .8f + cross(vec3{0, 1, 0}, n) * (vn * -.4f);
        worst = std::max(worst, -vn);
      }
    }
    vec3 ba = cg - qrot(c.q, {0, cy, 0});
    float top = std::max(W.ground(cg.x, cg.z, cg.y + .8f).y, W.ground(ba.x, ba.z, ba.y + .8f).y);
    bool stuck = top > cg.y - .05f;
    if (stuck) {
      cg.y += std::min(top - cg.y + .05f, 4 * dt);
      c.v.y = std::max(c.v.y, 0.f);
    }  // never left inside something
    c.p = cg - qrot(c.q, {0, cy, 0});
    const gridlock_SettleFrame frame{dt, len(c.v), len(c.w), c.dir({0, 1, 0}).y, c.dir({0, 0, 1}).y,
                                       worst, touch != 0, stuck, bmx};
    const auto settle = bloodCall<grid_bike_settle>(&frame, b.scrape, b.still, b.sleep);
    b.scrape = settle.scrape;
    if (settle.sound) bikeSfx(c, settle.sound == 2 ? SX_CRASH : SX_CLANK, settle.volume, settle.pitch);
    if (settle.sparks > 0 && bikeNear(c))
      for (int i = fx.rate(10, settle.sparks, dt); i > 0; i--) fx.sparks(cg - vec3{0, .3f, 0}, c.v, 1);
    b.still = settle.still;
    b.sleep = settle.sleep;
    if (settle.tip) {
      c.w += c.dir({1, 0, 0}) * settle.kick;
      return;
    }
    if (settle.damp) {
      c.v *= .92f;
      c.w *= .90f;
    }
    if (c.p.y < W.ground(c.p.x, c.p.z, cg.y + .3f).y - 1.2f) {
      c.p.y = W.ground(c.p.x, c.p.z, 200).y + .3f;
      c.v = c.w = {0, 0, 0};
    }
  }

  // ---- everything the drawing needs that is not physics ----
  void dress() {
    static_assert(BX_BARS == 0 && BX_WHIP == 1 && BX_CRANK == 2 && BX_TABLE == 3 && BX_POSE == 4 &&
                  BX_CROUCH == 5 && BX_RISE == 6 && BX_BACK == 7 && BX_TUCK == 8 && BX_KICK == 9 && BX_N == 10);
    static_assert(BM_ROLL == 0 && BM_GRIND == 3 && BM_TUMBLE == 5);
    static_assert(BZ_NONE == 0 && BZ_XUP == 5 && BZ_TABLE == 10 && BZ_BARSPIN == 11 && BZ_WHIP == 12);
    // Gear and spin sample final motion, including collisions and tricks.
    static_assert(VL_BRAKE == 2 && VL_HEAD == 1 && VL_HORN == 64);
    gridlock_BikeDisplay display{};
    display.kind = k;
    display.speed = b.s;
    display.vmax = s.vmax;
    display.radius = s.wheelR;
    display.slip = b.slip;
    display.throttle = c.in.thr;
    display.brake = c.in.brk;
    display.hand = c.in.hand;
    display.horn = c.in.horn;
    display.lamps = gEnv.lamps();
    display.rider = c.driver >= 0;
    display.player = me;
    display.engine = c.engine;
    display.airborne = b.mode == BM_AIR;
    display.burnout = b.burn > 0;
    display.locked = b.slid;
    const gridlock_BikeDressInput motion{
        b.mode, b.man, b.yaw, b.yawV, b.lnV, b.vy, b.tl, b.crouch, b.comp[1] / g.susR,
        L(), t.steer, c.in.steer, b.barGo, b.whipGo, c.v.x, c.v.z, b.vert, b.rev != 0};
    gridlock_BikeDressState visual{b.pose, b.crank, c.steer, b.cam};
    bloodCall<grid_bike_dress>(b.ex, BX_N, &visual, &motion, &display, dt);
    b.pose = visual.pose;
    b.crank = visual.crank;
    b.cam = visual.camera;
    c.steer = visual.steering;
    c.lean = b.ln + b.bank;
    gridlock_BikeGauges gauges{};
    gauges.front = c.spin[0];
    gauges.rear = c.spin[2];
    gauges.gear = c.gear;
    gauges.rpm = c.rpm;
    bloodCall<grid_bike_gauges>(&gauges, &display, dt);
    c.spin[0] = c.spin[1] = gauges.front;
    c.spin[2] = c.spin[3] = gauges.rear;
    c.susp[0] = c.susp[1] = sat(b.comp[0] / g.susF);
    c.susp[2] = c.susp[3] = sat(b.comp[1] / g.susR);
    c.slip[2] = gauges.slip;
    c.thr = gauges.pedal;
    if (gauges.shift_sound) bikeSfx(c, SX_SHIFT, .16f, 1.2f);
    c.gear = gauges.gear;
    c.rpm = gauges.rpm;
    c.lights = gauges.lights;
  }

  void run() {
    static_assert(BM_ROLL == 0 && BM_TUMBLE == 5);
    const bool fresh = b.gen != c.gen;
    if (fresh) {
      b = Bike();
      b.gen = c.gen;
      b.lastV = c.v;
      b.lastP = c.p;
      b.lastQ = c.q;
    }
    const gridlock_BikeTick tick{
        __builtin_bit_cast(gridlock_DynamicsVec, c.p - b.lastP), __builtin_bit_cast(gridlock_DynamicsVec, c.v),
        __builtin_bit_cast(gridlock_DynamicsVec, c.v - b.lastV), __builtin_bit_cast(gridlock_DynamicsVec, c.w),
        __builtin_bit_cast(gridlock_DynamicsVec, c.w - b.lastW), __builtin_bit_cast(gridlock_TrafficQuaternion, c.q),
        __builtin_bit_cast(gridlock_TrafficQuaternion, b.lastQ), b.off, fresh, c.driver >= 0, s.cls == VC_BICYCLE, hit(K_KICK), hit(K_HEEL)};
    gridlock_BikeRideState state{b.mode, b.yaw, b.s, b.vl, b.vy, b.sleep, b.rest, b.restill, b.barAsk, b.whipAsk};
    const auto action = bloodCall<grid_bike_state>(&state, &tick, dt);
    b.yaw = state.yaw;
    b.s = state.speed;
    b.vl = state.lateral;
    b.vy = state.climb;
    if (fresh) {
      b.cam = b.yaw;
      b.comp[0] = BIKE_SAG * g.susF;
      b.comp[1] = BIKE_SAG * g.susR;
      b.crank = PI;
    }
    if (action.relocated) {
      b.mode = BM_ROLL;
      b.th = b.ln = b.thV = b.lnV = 0;
      b.man = 0;
      b.vert = false;
      b.rail = -1;
      b.off = 0;
    }
    if (action.knock) thrown(action.impact, "Knocked off!", {0, 1, 0}, __builtin_bit_cast(vec3, action.spin));
    b.mode = state.mode;
    b.sleep = state.sleep;
    if (action.remount) {
      b.fling = {0, 0, 0};
      b.over = -1;
    }
    if (action.recover) {
      b.th = b.ln = b.thV = b.lnV = b.bank = 0;
      const float lie = W.ground(c.p.x, c.p.z, c.p.y + 1).y;
      c.p.y = clampf(c.p.y, lie, lie + .18f);
      c.v = c.w = {0, 0, 0};
      b.comp[0] = BIKE_SAG * g.susF;
      b.comp[1] = BIKE_SAG * g.susR;
      ease();
    }
    if (action.tip) c.w = __builtin_bit_cast(vec3, action.spin);
    b.rest = state.rest;
    b.restill = state.stationary;
    b.barAsk = state.bars;
    b.whipAsk = state.whip;
    const bool asleep = action.asleep;
    if (!asleep) switch (b.mode) {
        case BM_ROLL:
          roll();
          break;
        case BM_QUARTER:
          quarter();
          break;
        case BM_AIR:
          air();
          break;
        case BM_GRIND:
          grind();
          break;
        case BM_WALL:
          wall();
          break;
        default:
          tumble();
      }
    if (b.mode != BM_TUMBLE) {
      if (!(b.mode == BM_AIR && b.vert) && b.mode != BM_WALL) pose();
      c.w = {0, -b.yawV, 0};
    }
    dress();
    water();
    if (!(fabsf(c.p.x) < 1e5f && fabsf(c.p.y) < 1e5f && fabsf(c.p.z) < 1e5f && fabsf(c.q.w) <= 1.01f && fabsf(b.s) < 1e4f)) {
      const vec3 at = b.lastP;
      b = Bike();
      b.gen = c.gen;
      c.p = at;
      c.v = c.w = {0, 0, 0};
      c.q = quat();
    }
    b.lastP = c.p;
    b.lastV = c.v;
    b.lastW = c.w;
    b.lastQ = c.q;
  }
  void water() {
    float wy = waterY(c.p.x, c.p.z);
    if (c.p.y > wy - .15f) return;
    if (c.driver >= 0) {
      fx.splash({c.p.x, wy, c.p.z}, 3);
      bikeSfx(c, SX_SPLASH, .8f);
      gEvents.push(EV_SPLASH, c.p, len(c.v), c.id, c.driver);
      thrown(len(c.v), "Splash!", {0, 0, 0}, {.5f, 0, .5f});
    }
    c.engine = false;
    c.v *= expf(-2.5f * dt);
    c.w *= expf(-2 * dt);
    if (c.p.y < wy - 6) c.v = {0, 0, 0};
  }
};
static void bikeStep(Vehicle &c, float dt) {
  BikeSim(c, gBikes[c.id], dt).run();
  if (gBikeIn.id == c.id) memset(gBikeIn.in.hit, 0, sizeof gBikeIn.in.hit);
}
static int bikeFlags(const Vehicle &c) {  // Snap::flags for whoever rides it
  const Bike &b = gBikes[c.id];
  if (b.gen != c.gen) return SNF_GROUND;
  int f = b.mode == BM_ROLL || b.mode == BM_QUARTER ? SNF_GROUND : 0;
  if (b.mode == BM_GRIND) f |= SNF_GRIND | (b.rail >= 0 && W.rails[b.rail].surf == SF_METAL ? SNF_METAL : 0);
  if (b.mode == BM_WALL) f |= SNF_GRIND;
  if (b.man) f |= SNF_MANUAL;
  if (b.mode == BM_TUMBLE) f |= SNF_BAIL;
  if (c.in.brk > .1f) f |= SNF_BRAKE;
  return f;
}
static void bikeWrite(const Vehicle &c, VehS &o) {
  Bike &b = gBikes[c.id];
  if (c.mode == VM_SIM && b.gen == c.gen) {
    for (int i = 0; i < BX_N; i++) o.ex[i] = b.ex[i];
    o.pose = (int16_t)b.pose;
    return;
  }
  const VehSpec &s = c.s();
  o.susp[0] = o.susp[1] = o.susp[2] = o.susp[3] = BIKE_SAG;
  if (c.mode == VM_PARKED) {
    o.ex[BX_KICK] = 1;
    o.steer = .30f;
    return;
  }
  const float yaw = c.yaw();
  if (b.gen != c.gen) {
    b = Bike();
    b.gen = c.gen;
    b.railYaw = yaw;
  }
  const auto rotation = __builtin_bit_cast(gridlock_TrafficQuaternion, c.q);
  const auto velocity = __builtin_bit_cast(gridlock_DynamicsVec, c.v);
  const auto view = bloodCall<grid_bike_lane_view>(o.ex, BX_N, &rotation, &velocity, yaw, b.railYaw,
                                                   b.railLean, s.axF - s.axR, c.spin[2], s.cls == VC_BICYCLE);
  b.railYaw = b.yaw = yaw;
  b.railLean = o.lean = view.lean;
  b.s = view.speed;
  b.lastP = c.p;
  b.lastQ = c.q;
  b.lastV = c.v;
  o.q = __builtin_bit_cast(quat, view.rotation);
  o.steer = view.steering;
}
// The whole snapshot entry of a bike, for whoever needs its rider before the garage writes its own.
static VehS bikeSnap(const Vehicle &c) {
  VehS o;
  o.p = c.p;
  o.q = c.q;
  o.col = c.col;
  o.steer = c.steer;
  o.spinF = c.spin[0];
  o.spinR = c.spin[2];
  for (int k = 0; k < 4; k++) o.susp[k] = c.susp[k];
  o.lean = c.lean;
  o.rpm = c.rpm;
  o.kind = (int16_t)c.kind;
  o.gen = c.gen;
  o.stars = c.stars;
  o.broken = c.broken;
  o.lights = c.lights;
  o.driver = (int8_t)c.driver;
  bikeWrite(c, o);
  return o;
}
static vec3 bikePos(const Vehicle &c) {
  const Bike &b = gBikes[c.id];
  return b.gen == c.gen && b.mode == BM_AIR ? c.cg() - vec3{0, c.s().cgY, 0} : c.p;
}  // and where: the wheels swing round the middle in a flip
static float bikeHeading(const Vehicle &c) {
  return gBikes[c.id].gen == c.gen ? gBikes[c.id].cam : c.yaw();
}  // where a camera should look: steady through spins and flips
// ---- people in and on vehicles -----------------------------------------------
// Everything here works from the snapshot alone, so the player, traffic and replays all sit the same way.

// Use the very same bar, peg and pedal transforms as the rendered bike.
static gridlock_PedBikeFrame bikePoseFrame(const VehS &o, const Look &L, float effort) {
  static_assert(BZ_BARSPIN == 11 && BZ_WHIP == 12 && VK_BMX == VK_SPORTBIKE+3);
  const BikeRig g(o);
  auto point = [](vec3 p) -> gridlock_DynamicsVec { return {p.x,p.y,p.z}; };
  auto rotation = [](quat q) -> gridlock_TrafficQuaternion { return {q.x,q.y,q.z,q.w}; };
  const float *e = o.ex;
  return {point(o.p), rotation(o.q), rotation(g.body.q), rotation(g.bars.q),
          {point(g.grip(0)),point(g.grip(1))}, {point(g.foot(0)),point(g.foot(1))},
          point(g.g->grip), point(g.g->bb), g.g->crankR, o.steer, o.lean, effort,
          e[BX_BARS], e[BX_WHIP], e[BX_CRANK], e[BX_POSE], e[BX_CROUCH],
          e[BX_RISE], e[BX_BACK], e[BX_TUCK], e[BX_KICK], bikeIdx(o.kind), o.pose, L.fem};
}
static Skel bikeSkel(const VehS &o, const Look &L, float effort) {
  const auto frame = bikePoseFrame(o,L,effort);
  gridlock_PedSkeleton pose{};
  bloodCall<grid_ped_bike>(&pose,&frame);
  return __builtin_bit_cast(Skel,pose);
}

// Where people sit in a car. seat 0 drives; 1 is beside the driver, 2 and 3 behind, and buses go on row by row.
static vec3 carSeat(const VehSpec &s, int seat) {
  vec3 a = s.seat;
  if (seat == 1)
    a.z = -a.z;
  else if (seat > 1) {
    a.x -= s.half.x > 5 ? .95f * (seat / 2) + .5f : s.half.x > 3.9f ? 2.6f : .88f;
    a.z = seat & 1 ? -a.z : a.z;
    a.y += .02f;
  }
  return a;
}
static bool closedCab(int kind) { return kind == VK_TRUCK || kind == VK_BUS || kind == VK_VAN; }  // upright seats and flat, bus-like wheels
struct WheelPose {
  vec3 c, n;
  float r;
};  // steering wheel: middle, axis towards the driver, radius, in the body frame
static WheelPose steeringWheel(int kind) {
  const VehSpec &s = VEH[kind];
  bool up = closedCab(kind);
  return {s.seat + vec3{up ? .40f : .46f, up ? .30f : .34f, 0}, norm(up ? vec3{-.62f, .78f, 0} : vec3{-.92f, .39f, 0}),
          kind == VK_BUS || kind == VK_TRUCK ? .235f : .185f};
}
static Skel carSkel(const VehS &o, const Look &L, float effort, int seat) {
  const VehSpec &s = VEH[o.kind];
  BikeFrame R{o.p, o.q};
  BodyIn b;
  const bool cab = closedCab(o.kind), low = s.seat.y < .50f;
  vec3 h = carSeat(s, seat);
  float back = cab ? .02f : low ? -.38f : -.24f;
  if (seat > 1) back = -.18f;
  back += effort * .10f;
  vec3 fw = R.dir({1, 0, 0}), up = R.dir({0, 1, 0}), rt = R.dir({0, 0, 1});
  auto dv = [&](vec3 a) { return fw * a.x + up * a.y + rt * a.z; };
  b.pelvis = R.at(h + vec3{0, .09f, 0});
  b.spine = norm(dv({sinf(back), cosf(back), clampf(o.steer, -.5f, .5f) * .12f}));
  b.up = up;
  b.hipR = b.shR = rt;
  b.look = norm(dv({1, -.06f, seat ? .15f * sinf(gTime * .3f + (float)o.gen) : o.steer * .8f}));
  if (L.fem) b.shW = .165f;
  if (low || (!cab && L.scale > 1)) b.spine = norm(b.spine - fw * .05f);
  float gas = seat ? 0 : sat(o.rpm / 6000), reach = cab ? .42f : seat > 1 ? .44f : .60f, floor_ = h.y - (cab ? .36f : low ? .16f : .25f);
  for (int q = 0; q < 2; q++) {
    float z = q ? 1.f : -1.f;
    vec3 a = h + vec3{reach + (q ? .02f * gas : -.05f), 0, z * .12f};
    a.y = floor_ + ANKLE;
    (q ? b.anR : b.anL) = R.at(a);
    float t = seat > 1 || cab ? .1f : .5f - (q ? gas * .2f : 0);
    (q ? b.toeR : b.toeL) = R.at(a) + dv({cosf(t) * .15f, sinf(t) * .15f, z * .02f});
    (q ? b.upR : b.upL) = dv({-sinf(t), cosf(t), 0});
    (q ? b.kneeR : b.kneeL) = dv({.35f, 1, z * .18f});
    (q ? b.elbR : b.elbL) = dv({-.3f, -.8f, z * .6f});
  }
  if (seat == 0) {
    WheelPose w = steeringWheel(o.kind);
    vec3 u = norm(projPlane({0, 1, 0}, w.n)), r{0, 0, 1};
    float turn = clampf(o.steer * 2.4f, -1.35f, 1.35f);
    for (int q = 0; q < 2; q++) {
      float a = (q ? .95f : -.95f) + turn * .75f;
      vec3 d = u * cosf(a) + r * sinf(a), p = w.c + d * w.r;
      (q ? b.haR : b.haL) = R.at(p + d * .045f + w.n * .015f);
      (q ? b.pmR : b.pmL) = R.dir(norm(d * -1.f - w.n * .35f)) * .122f;
    }
  } else
    for (int q = 0; q < 2; q++) {
      float z = q ? 1.f : -1.f;
      (q ? b.haR : b.haL) = R.at(h + vec3{.30f, .20f, z * .11f});
      (q ? b.pmR : b.pmL) = dv({.02f, -1, z * -.1f}) * .07f;
    }
  return solveBody(b);
}
// Joints of whoever drives or rides o; passengerSkel for anyone else on board.
static Skel riderSkel(const VehS &o, const Look &L, float effort) { return VEH[o.kind].cls == VC_CAR ? driverSkel(o) : bikeSkel(o, L, effort); }
[[maybe_unused]] static Skel passengerSkel(const VehS &o, const Look &L, int seat) {
  if (VEH[o.kind].cls == VC_CAR) return carSkel(o, L, 0, seat);
  BikeFrame R{o.p, o.q};
  BodyIn b;
  int k = bikeIdx(o.kind);
  static const vec3 HIP[] = {{-.62f, 1.03f, 0}, {-.66f, .83f, 0}, {-.60f, .87f, 0}, {-.62f, .70f, 0}},
                    PEG[] = {{-.52f, .56f, .20f}, {-.36f, .36f, .24f}, {-.16f, .28f, .20f}, {-.46f, .28f, .17f}};
  vec3 h = HIP[k], fw = R.dir({1, 0, 0}), up = R.dir({0, 1, 0}), rt = R.dir({0, 0, 1});
  b.pelvis = R.at(h);
  b.spine = norm(up + fw * (k == 0 ? .45f : .18f));
  b.up = up;
  b.hipR = b.shR = rt;
  b.look = norm(fw + rt * .25f - up * .05f);
  if (L.fem) b.shW = .165f;
  for (int q = 0; q < 2; q++) {
    float z = q ? 1.f : -1.f;
    vec3 a = PEG[k];
    a.z *= z;
    vec3 an = R.at(a) + up * ANKLE - fw * .05f;
    (q ? b.anR : b.anL) = an;
    (q ? b.toeR : b.toeL) = an + fw * .15f;
    (q ? b.upR : b.upL) = up;
    (q ? b.kneeR : b.kneeL) = fw * .8f + up * .5f + rt * (z * .5f);
    (q ? b.elbR : b.elbL) = rt * z - up * .6f;
    (q ? b.haR : b.haL) = R.at({h.x + .42f, h.y + .20f, z * .13f});
    (q ? b.pmR : b.pmL) = rt * (z * -.07f) + fw * .04f;
  }
  return solveBody(b);  // arms round the rider's waist
}

// ---- helmets, and the riders of traffic --------------------------------------
struct HelmetArt {
  GpuMesh shell[2];
  void init() {
    for (int q = 0; q < 2; q++) {
      Mesh o;
      BikeKit k(&o, q ? 1 : 2);
      k.paint();
      k.m.st.rough = .15f;
      auto dome = [&](float u, float v) {
        float a = (u - .5f) * TAU * .998f, y = lerp(-.115f, .150f, v), fl = sqrtf(std::max(0.f, 1 - powf((y - .015f) / .137f, 2))),
              r = std::max(.004f, .130f * powf(fl, .8f));
        if (y < -.02f) r = std::max(r, lerp(.094f, .128f, sat((y + .115f) / .095f)));
        float c = cosf(a), chin = smooth(.55f, 1, c) * smooth(.02f, -.05f, y) * .026f;
        return vec3{(r * 1.10f + chin) * c + .004f, y + .015f, -r * .97f * sinf(a)};
      };
      k.skin(34, 20, dome, true);
      k.m.st = S(0x1a2026, M_PLAIN, .05f);
      k.skin(
          16, 8,
          [&](float u, float v) {
            vec3 p = dome(.5f + (u - .5f) * .52f, lerp(.36f, .72f, v));
            vec3 n = norm(vec3{p.x, 0, p.z});
            return p + n * .0045f;
          },
          false);
      if (!q) {
        k.dark();
        for (float z : {-1.f, 1.f}) k.m.cyl({.012f, .055f, z * .124f}, {.012f, .055f, z * .134f}, .017f, .015f, 12);
      }
      shell[q].upload(o);
    }
  }
};
static HelmetArt helmetArt;
static void drawHelmet(const Skel &s, vec3 col, bool far) {
  vec3 up = norm(s.j[J_HEAD] - s.j[J_NECK]), f = norm(s.j[J_LOOK] - s.j[J_HEAD]);
  R.inst(&helmetArt.shell[far], mTrans(s.j[J_HEAD] + up * .010f) * mQuat(qbasis(norm(projPlane(f, up) + up * .02f), up)), {col.x, col.y, col.z, 1});
}
// Who is at the controls of a vehicle: the same person for as long as it exists.
static Look driverLook(const VehS &o) {
  Rng r((int)(o.gen * 7919u % 1000003u));
  Look l = randomLook(r);
  if (o.driver == DR_COP) {
    l.topT = 2;
    l.top = rgb(0x16203a);
    l.top2 = rgb(0x24365c);
    l.pants = rgb(0x141a2c);
    l.shoeT = 2;
    l.shoe = rgb(0x141416);
    l.hatT = 2;
    l.hat = rgb(0x121a30);
    l.bag = 0;
  }
  if (l.topT == 3 && VEH[o.kind].cls != VC_CAR) l.topT = 2;
  l.hold = 0;
  l.skirt = false;
  if (l.bag == 2 || l.bag == 3) l.bag = 0;
  if (o.kind == VK_BMX) {
    l.bag = 4;
    l.bagC = rgb(r.chance(.5f) ? 0xd8a01c : 0xc8361e);
    if (l.topT > 2) l.topT = 1;
    l.hatT = r.chance(.6f) ? 2 : 1;
  }
  if (o.kind == VK_SPORTBIKE || o.kind == VK_CHOPPER) {
    l.topT = 2;
    l.open = false;
    l.top = o.kind == VK_CHOPPER ? rgb(0x1c1a1a) : o.col * .55f + vec3{.05f, .05f, .05f};
    l.top2 = rgb(0x26262a);
    l.bag = 0;
    l.shoeT = 2;
    l.shoe = rgb(0x17171a);
    l.phones = false;
  }
  return l;
}
// Draws everybody on two wheels except the player. b is the frame's dynamic mesh.
static void drawRiders(MB &b, const Snap &s, const View &v) {
  vec3 f = norm(v.at - v.eye);
  for (int i = 0; i < VEH_MAX; i++) {
    const VehS &o = s.veh_[i];
    if (o.kind < 0 || o.driver < 0 || i == s.veh || VEH[o.kind].cls == VC_CAR) continue;
    vec3 d = o.p - v.eye;
    float L = len(d);
    if (L > 110 * std::min(2.f, 1.05f / v.fov) || (L > 5 && dot(d, f) < -2)) continue;
    bool lid = o.kind != VK_BMX;
    Look l = driverLook(o);
    Skel k = riderSkel(o, l, lid ? 0 : .5f);
    if (lid) {
      l.hatT = 0;
      l.hairT = 3;
    }
    drawPerson(b, k, l, lodFor(L));
    if (lid && !(o.gen % 5 == 0 && o.kind == VK_CHOPPER))
      drawHelmet(k, o.kind == VK_SCOOTER ? rgb(o.gen & 1 ? 0xeeeae0 : 0xc8362a) : o.kind == VK_CHOPPER ? rgb(0x18181a) : o.col, L > 14);
  }
}
// ---- drawing vehicles from a snapshot ----------------------------------------
// Intact cars are one body mesh, one glass mesh and four wheels. Once something is loose or gone the car is drawn part by part.

// Hanging parts swing from how the car moves between two drawn snapshots, so replays need nothing extra. One per slot of the pool.
struct Hang : gridlock_CarHang {
  Hang() : gridlock_CarHang{} {}
  static bool hatch(int k) { return k == VK_COMPACT || k == VK_SUV || k == VK_CIVIC; }
  void step(const VehS &o, float now) {
    static_assert(VP_HOOD == 2 && VP_TRUNK == 3 && VP_DOOR_FL == 4 && VP_DOOR_RR == 7 &&
                  VP_GLASS_F == 8 && VP_LAMP_L == 16 && VK_TRUCK == 9 && VK_VAN == 8);
    const gridlock_CarHangFrame frame{{o.p.x,o.p.y,o.p.z}, {o.q.x,o.q.y,o.q.z,o.q.w},
                                      now, o.gen, o.loose, o.kind, hatch(o.kind)};
    bloodCall<grid_car_hang>(this, &frame);
  }
  vec3 velocity() const { return {v.x, v.y, v.z}; }
  // Where a hanging part sits, relative to the body.
  mat4 pose(const VehS &o, int i) const {
    const int k = o.kind;
    vec3 h = carArt.pivot[k][i];
    quat r;
    if (i <= VP_BUMP_R) {
      vec3 m = carArt.mid[k][i], z = carArt.size[k][i];
      float sg = o.gen >> i & 1 ? 1.f : -1.f, dr = asinf(clampf((m.y - z.y - .03f) / (2 * z.z), 0, .4f));
      h = {m.x, m.y + z.y * .6f, -sg * z.z * .9f};
      r = qmul(qaxis({1, 0, 0}, sg * (dr + a[i])), qaxis({0, 1, 0}, (i ? .05f : -.05f) * sg));
    }  // one end down on the road
    else if (i == VP_HOOD)
      r = qaxis({0, 0, 1}, a[i]);
    else if (i == VP_TRUNK)
      r = k == VK_VAN ? qaxis({0, 1, 0}, -a[i]) : qaxis({0, 0, 1}, -a[i]);
    else if (i <= VP_DOOR_RR)
      r = qaxis({0, 1, 0}, i & 1 ? a[i] : -a[i]);
    else
      r = qaxis({1, .3f, .2f}, .22f);
    return mTrans(h) * mQuat(r) * mTrans(-h);
  }
};

static const std::vector<VehS> &farTraffic(const Snap &s,
                                           const View &v);  // vehicles that are not in the pool: distant traffic and parked cars, from the traffic module
// How much a box hides what the live camera follows, 0..1: the lens is about to go inside it, or it stands across the line of sight. top: its height at x
template <class F>
static float inTheWay(vec3 p, quat q, vec3 mid, vec3 half, const View &v, bool line, F top) {
  const quat u = qconj(q);
  const vec3 e = qrot(u, v.eye - p) - mid;
  auto out = [&](vec3 a) {
    return std::max(std::max(fabsf(a.x) - half.x, fabsf(a.z) - half.z), a.y > 0 ? a.y - (top(clampf(a.x, -half.x, half.x)) - mid.y) : -a.y - half.y);
  };
  float w = smooth(.40f, .10f, out(e)), deep = 1;
  if (line)
    for (float h : {0.f, v.low}) {
      const vec3 k = qrot(u, v.keep - vec3{0, h, 0} - p) - mid;
      for (int i = 1; i < 24; i++) deep = std::min(deep, out(lerp(e, k, i / 26.f)));
      if (v.low <= 0) break;
    }
  return std::max(w, smooth(-.04f, .14f, -deep));
}
// A loose panel has no transparent state. Test the displayed mesh bounds,
// including the original offset from the donor car, in live view and replay.
static bool panelVisible(const DebS &d,const GpuMesh &m,const View &v) {
  if (!m.n) return false;
  float radius=len(m.h);
  if (!bloodCall<grid_cam_loose>(len(d.p+qrot(d.q,m.c)-v.eye),radius)) return false;
  return !v.live || radius<=.35f ||
         inTheWay(d.p,d.q,m.c,m.h,v,true,[&](float){return m.c.y+m.h.y;})==0;
}
// Skins crumpled for good, for cars and for the panels torn off them. Folding takes a tenth of a second on another thread; until it is done the lattice alone
// bends the panel, as it does far away.
struct Crumpled {
  int who = -1;  // the slot of the car, 1000 and the slot of the piece, or 2000 and the slot of a burnt-out car
  uint32_t gen = 0;
  int part = -1, used = 0;  // part -1: the whole car
  bool on = false;
  Dent d;
  GpuMesh skin[1 + VP_N];  // 0 the body
  Cooked made[1 + VP_N];
  std::future<void> job;
  float slip = 0;  // how far the skin stands off the lattice at most

  static const Sheet &base(int kind, int part) {  // the fields of a skin, laid out once
    static std::mutex m;
    static auto &all = *new std::map<int, Sheet>;  // never freed: a job may still be folding while the game closes
    std::lock_guard<std::mutex> l(m);
    const auto r = all.try_emplace(kind * 64 + part + 1);
    if (r.second) {
      std::vector<const Mesh *> v;
      for (int i = part < 0 ? 0 : part + 1; i <= (part < 0 ? VP_N : part + 1); i++) v.push_back(&carArt.sheet[kind][i]);
      r.first->second.build(v, .11f);
    }
    return r.first->second;
  }
  void fold(int kind) {
    const VehSpec &s = VEH[kind];
    Sheet q = base(kind, part);
    auto push = [&](vec3 p) { return latticeAt(s, d.d, p) + cutPush(d.d, p); };
    q.press(push, 24, 24);
    q.skin(push);
    slip = 0;
    for (size_t i = 0; i < q.x.size(); i++) slip = std::max(slip, len(q.x[i] - q.goal[i]));
    if (who >= 2000)
      for (Mesh &o : q.out) o = CarArt::burnt(std::move(o));
    for (size_t i = 0; i < q.out.size(); i++) brew(q.out[i], made[part < 0 ? i : part + 1]);
  }
};
struct Crumples {
  static const int N = 28;
  Crumpled c[N];
  int busy = 0;
  bool off = false;  // tests: the lattice alone
  static float worst(const vec3 *a, const vec3 *b) {
    float o = 0;
    for (int i = 0; i < LN + CUT_V; i++) o = std::max(o, len(a[i] - (b ? b[i] : vec3{})));
    return o;
  }
  // The skin of a car, or of one part of it, in the shape d; null while there is none.
  const Crumpled *get(int who, uint32_t gen, int kind, int part, const vec3 *d) {
    if (off || !d || carArt.sheet[kind][part + 1].i.empty() || worst(d, nullptr) < .035f) return nullptr;  // two-wheelers have no sheet metal
    Crumpled *o = nullptr, *old = nullptr;
    for (auto &q : c) {
      if (q.who == who && q.gen == gen && q.part == part) o = &q;
      if (!q.job.valid() && q.used < R.tick - 2 && (!old || q.used < old->used)) old = &q;
    }
    if (!o) {
      if (!old) return nullptr;
      o = old, o->who = who, o->gen = gen, o->part = part, o->on = false;
    }
    o->used = R.tick;
    if (o->job.valid()) {
      if (o->job.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
        o->job.get(), busy--;
        for (int i = 0; i <= VP_N; i++)
          if (!o->made[i].i.empty() && (part < 0 || i == part + 1)) o->skin[i].commit(o->made[i]), o->made[i] = Cooked();
        o->on = true;
      }
    } else if ((!o->on || worst(d, o->d.d) > .012f) && busy < 2) {
      memcpy(o->d.d, d, sizeof(Dent)), busy++;
      o->job = std::async(std::launch::async, [o, kind] { o->fold(kind); });
    }
    return o->on ? o : nullptr;
  }
};
static Crumples gCrumples;
inline void Garage::draw(const Snap &s, const View &vw) {
  static Hang hang[VEH_MAX + 1];
  const CarArt &A = carArt;
  const vec3 look = norm(vw.at - vw.eye);
  const float zoom = tanf(vw.fov * .5f) / .55f, night = gEnv.night();
  static const mat4 I;
  const std::vector<VehS> &more = farTraffic(s, vw);
  static std::vector<std::pair<float, int>> near;
  near.resize(VEH_MAX + more.size());
  int n = 0;
  for (int i = 0; i < VEH_MAX; i++)
    if (s.veh_[i].kind >= 0) {
      float d = len(s.veh_[i].p - vw.eye);
      if (d < 420) near[n++] = {d, i};
    }
  for (size_t i = 0; i < more.size(); i++) near[n++] = {len(more[i].p - vw.eye), VEH_MAX + (int)i};
  std::sort(near.begin(), near.begin() + n);
  int beams = 0, crews = 0, flashes = 0;
  R.heatCount=0;
  static Mesh crew;
  crew.clear();
  MB cm(&crew);
  for (int e = 0; e < n; e++) {
    const int at = near[e].second;
    const VehS &o = at < VEH_MAX ? s.veh_[at] : more[at - VEH_MAX];
    const float D = near[e].first, Z = D * zoom;
    const int k = o.kind;
    const VehSpec &sp = VEH[k];
    if (at < VEH_MAX) {  // for motion blur: where it was in the last picture
      static struct {
        mat4 x;
        uint32_t gen;
        int tick;
      } was[VEH_MAX];
      auto &w = was[at];
      const mat4 x = mTrans(o.p) * mQuat(o.q);
      if (w.tick == R.tick - 1 && w.gen == o.gen && D < 120 && len(vec3{w.x.m[12], w.x.m[13], w.x.m[14]} - o.p) > .003f)
        R.movers.push_back({x, w.x, {0, sp.cy, 0}, sp.half * 1.04f + vec3{.08f, sp.cls == VC_CAR ? .3f : .9f, .08f}});
      w = {x, o.gen, R.tick};
    }
    fx.under(o, D);
    R.thin = vw.live && D < 16 && at != s.veh ? (int)(3 * inTheWay(
                                                              o.p, o.q, {0, sp.cy, 0}, sp.half, vw, s.mode != PM_ENTER && at != vw.impactCar,
                                                              [&](float x) { return sp.cls == VC_CAR ? bodyTop(k, x) : sp.cy + sp.half.y; }) +
                                                      .5f)
                                              : 0;
    if (sp.cls != VC_CAR) {
      drawBike(o, vw, D);
      continue;
    }
    Hang &hg = hang[std::min(at, VEH_MAX)];
    hg.step(o, s.t);
    const mat4 X = mTrans(o.p) * mQuat(o.q);
    const uint32_t id = (o.gen * 2654435761u) >> 8;
    const vec3 fwd = qrot(o.q, {1, 0, 0}), up = qrot(o.q, {0, 1, 0}), rt = qrot(o.q, {0, 0, 1});
    const bool ahead = dot(o.p - vw.eye, look) > -sp.half.x - 1;
    // colour: sun-faded, dusty or freshly washed, and black once it has burned
    float dirt = (id & 255) / 255.f;
    dirt *= dirt * (k == VK_LIMO || k == VK_SPORT || k == VK_POLICE || honda(k) ? .06f : .20f);
    float char_ = o.wreckAge<0 ? o.burn*.35f : smooth(.3f,1.5f,o.wreckAge);
    vec3 c = lerp(lerp(o.col, vec3{.36f, .33f, .28f}, dirt), vec3{.030f, .026f, .024f}, char_ * .94f);
    vec4 tint{c.x, c.y, c.z, 1};
    // lamps burn at any distance
    const bool on = fmodf(s.t * 1.45f + (id & 15) / 16.f, 1.f) < .5f;
    const int L = o.wreckAge>=0 ? o.lights & VL_FIRE : o.lights;
    const uint32_t gone = o.broken;
    const bool bandit = k==VK_MUSCLE && A.banditUnit[Bandit427::Motor].n;
    const auto detail = bandit ? bloodCall<grid_bandit_view>(gone,o.loose,o.ejected,Z,o.engine,o.rpm,o.ex[1]) : gridlock_BanditView{};
    auto lit = [&](int m, int def = -1) {
      if (A.lit[k][m].n) R.inst(&A.lit[k][m], X, {1, 1, 1, 0}, def);
    };
    const vec3 *dn = o.dent >= 0 ? gDents.d[o.dent].d : nullptr;
    const int l = Z < (honda(k) ? 42 : 30) ? 0 : 1, row = dn && Z < 140 ? R.defRow(sp.half, sp.cy, dn) : -1;
    const bool lampL = !(gone >> VP_LAMP_L & 1), lampR = !(gone >> VP_LAMP_R & 1), lid = !((gone | o.loose) >> VP_TRUNK & 1) || k == VK_TRUCK;
    if (L & VL_HEAD) {
      if (lampL) lit(LT_HEAD_L, row);
      if (lampR) lit(LT_HEAD_R, row);
      if (lid) lit(LT_TAIL, row);
      if (k == VK_BUS) lit(LT_ROOF, row);
    }
    if (L & VL_BRAKE && lid) lit(LT_BRAKE, row);
    if (L & VL_REVERSE && lid) lit(LT_REV, row);
    if (L & VL_LEFT && on && lampL) lit(LT_IND_L, row);
    if (L & VL_RIGHT && on && lampR) lit(LT_IND_R, row);
    if (L & VL_TAXI) lit(LT_ROOF, row);
    const float fl = fmodf(s.t * 2.1f + (id & 7) / 8.f, 1.f);
    const bool strobe = fmodf(fl * 6, 1.f) < .55f;
    if (L & VL_SIREN && strobe) lit(fl < .5f ? LT_RED : LT_BLUE, row);
    if (L & VL_SIREN && k == VK_POLICE && flashes < 5) {
      flashes++;
      if (strobe)
        R.light(o.p + up * (sp.cy * 2 + .35f) + rt * (fl < .5f ? -.35f : .35f), (fl < .5f ? vec3{1, .08f, .06f} : vec3{.10f, .22f, 1}) * lerp(1.2f, 5.f, night),
                17);
    }
    if (night > .15f && D < 130 && beams < 12 && L & VL_HEAD && (lampL || lampR)) {
      const auto &f = A.info[k];
      vec3 dir = norm(fwd - up * .075f), col = vec3{1, .87f, .63f} * (night * 45.f);
      if (beams < 3 && lampL && lampR)
        for (float q : {-1.f, 1.f}) R.light(o.p + qrot(o.q, vec3{f.head.x + .06f, f.head.y, f.head.z * q}), col * .62f, 34, norm(dir + rt * (q * .06f)), .90f);
      else
        R.light(o.p + qrot(o.q, vec3{f.head.x + .06f, f.head.y,
                                     lampL && lampR ? 0
                                     : lampL        ? -f.head.z
                                                    : f.head.z}),
                col * (lampL && lampR ? 1 : .6f), 34, dir, .88f);
      if (beams < 7)
        R.light(o.p + qrot(o.q, vec3{f.tail.x - .25f, f.tail.y, 0}), vec3{1, .05f, .03f} * (night * (L & VL_BRAKE ? 1.7f : .5f)), L & VL_BRAKE ? 5.f : 3.2f);
      beams++;
    }
    if ((L & VL_FIRE) && ahead && D<42 && !R.lite && R.grade>=2 && R.heatCount<2)
      R.heatAt[R.heatCount++]=o.p+fwd*(sp.half.x*.32f)+vec3{0,sp.cy+1.65f,0};
    if (L & VL_FIRE && D < 160) {
      const float fire=bloodCall<grid_wreck_radiance>(o.wreckAge);
      R.light(o.p + up * (sp.cy + .5f) + fwd * (sp.half.x * .4f), vec3{1, .42f, .10f} * (2.6f + .7f * sinf(s.t * 23 + id) + .5f * sinf(s.t * 37))*fire, 13, {}, -1.f);
    }
    if (k == VK_BUS && L & VL_HEAD && night > .15f && D < 60)
      for (float x : {-3.2f, 1.6f}) R.light(o.p + qrot(o.q, vec3{x, 2.35f, 0}), vec3{.86f, 1, .88f} * (night * 1.3f), 4.2f);
    if (o.wreckAge>=0 && Z < 90) {
      const vec4 huskTint{o.col.x,o.col.y,o.col.z,sat(o.wreckAge/16.f)};
      const Crumpled *cr = at < VEH_MAX && Z < 45 && row >= 0 ? gCrumples.get(2000 + at, o.gen, k, -1, dn) : nullptr;
      for (int i = -1; i < VP_N; i++) {
        const bool own = cr && cr->skin[1 + i].n;
        const GpuMesh &h = own ? cr->skin[1 + i] : i < 0 ? A.husk[k].body : A.husk[k].part[i];
        if (h.n && (i < 0 || !(gone >> i & 1))) R.inst(&h, i >= 0 && o.loose >> i & 1 ? X * hg.pose(o, i) : X, huskTint, own ? row + 4096 : row);
      }
      const bool exposed = bandit ? detail.front : (gone & (1u << VP_HOOD | 1u << VP_TRUNK));
      if (bandit && detail.rear) R.inst(&A.banditBootAsh,X,huskTint,row);
      if (A.husk[k].guts.n && exposed) R.inst(&A.husk[k].guts, X, huskTint, row);
      if (bandit) for(int i=0;i<Bandit427::Count;++i)
        if ((detail.mounted>>i&1) && A.banditAsh[i].n) R.inst(&A.banditAsh[i],X,huskTint,row);
      for (int i = 0; i < 4; i++)
        if (!(gone >> (VP_WHEEL_FL + i) & 1))
          R.inst(&A.husk[k].wheel[honda(k) && i > 1],
                 X * mTrans(CarArt::hub(k, i, o.susp[i]) - vec3{0, axleOf(k, i > 1).R * .12f, 0}) *
                     mQuat(qmul(qaxis({1, 0, 0}, i & 1 ? .08f : -.08f), i & 1 ? quat() : qaxis({0, 1, 0}, PI))));
      continue;
    }
    const int lv = id >> 4 & 3;
    const GpuMesh *sign = k == VK_VAN && (id >> 9 & 3) == 0 ? nullptr : A.livery[k][lv].n ? &A.livery[k][lv] : nullptr;
    if (k == VK_MUSCLE && (gone | o.loose) >> VP_HOOD & 1) sign = nullptr;
    if (sign && Z < 260) {
      vec3 sc = k == VK_MUSCLE ? lerp(lv ? vec3{.05f, .05f, .055f} : vec3{.85f, .85f, .83f}, {.03f, .026f, .024f}, char_) : c;
      if (k == VK_MUSCLE && lv == (o.col.x + o.col.y + o.col.z < 1.2f)) sc = vec3{.9f, .9f, .9f} - sc;
      R.inst(sign, X, {sc.x, sc.y, sc.z, 1}, row);
    }
    if (Z > 140) {
      R.inst(&A.far[k], X, tint);
      continue;
    }

    // body: whole, or piece by piece
    const uint32_t PARTS = 0xff | 1u << VP_LAMP_L | 1u << VP_LAMP_R, PANES = 15u << VP_GLASS_F;
    const CarArt::Lod &g = A.lod[k][l];
    const int odd = l == 0 && k <= VK_SUV && k != VK_CAB && (id >> 12 & 31) == 0 ? VP_DOOR_FL + (id >> 17 & 3) : -1;
    const bool lift = k==VK_TRUCK && s.delivery.active && at==s.delivery.truck && o.gen==uint32_t(s.delivery.gen);
    const bool apart = lift || (gone | o.loose) & PARTS || odd >= 0 || fabsf(o.door) > .01f || (k == VK_NSX && L & VL_HEAD && Z < 60);  // odd: one door from the scrapyard in another colour
    if (l && Z > 60 && !apart && !(gone >> VP_WHEEL_FL & 15)) {
      R.inst(&A.mids[k], X, tint, row);
      continue;
    }
    const bool rearInLid = Hang::hatch(k) || k == VK_VAN;
    const int swung = fabsf(o.door) > .01f ? (o.door * driverSide(k) < 0 ? VP_DOOR_FL : VP_DOOR_FR) : -1;  // door: above 0 the driver's, below it the other
    auto place = [&](int i) {
      if (lift && i==VP_TRUNK) {
        const vec3 h=A.pivot[k][i];
        return X*mTrans(h)*mQuat(qaxis({0,0,1},s.delivery.rig.hatch))*mTrans(-h);
      }
      if (i == swung) {
        vec3 h = A.pivot[k][i];
        return X * mTrans(h) * mQuat(qaxis({0, 1, 0}, 1.12f * o.door * driverSide(k))) * mTrans(-h);
      }
      if (k == VK_NSX && L & VL_HEAD && (i == VP_LAMP_L || i == VP_LAMP_R)) {  // the lamps come up
        const vec3 h = A.pivot[k][i];
        return (o.loose >> i & 1 ? X * hg.pose(o, i) : X) * mTrans(h) * mQuat(qaxis({0, 0, 1}, CarBuild::POP)) * mTrans(-h);
      }
      return o.loose >> i & 1 ? X * hg.pose(o, i) : X;
    };
    int shell = row;
    if (!l && o.ex[0] > 0 && !((gone | o.loose) >> VP_GLASS_F & 1)) {
      tint.w += Renderer::SWEEP * smooth(0, 1, o.ex[0]);
      if (row < 0) shell = -2;  // pick() adds one. Zero still skips all deformation on rigid meshes.
    }
    const Crumpled *cr = at < VEH_MAX && !l && row >= 0 ? gCrumples.get(at, o.gen, k, -1, dn) : nullptr;
    if (cr) {
      R.inst(&cr->skin[0], X, tint, row + 4096);
      for (int i = 0; i < VP_N; i++)
        if (cr->skin[1 + i].n && !(gone >> i & 1)) R.inst(&cr->skin[1 + i], place(i), i == odd ? vec4{.23f, .22f, .21f, 1} : tint, row + 4096);
      if (bandit) for(int i=0;i<Bandit427::Motor;++i) R.inst(&A.banditUnit[i],X,tint,row);
      if (A.guts[k].n && (!bandit || detail.front)) R.inst(&A.guts[k], !(gone >> VP_HOOD & 1) ? X * mTrans({0, -.09f, 0}) : X, tint, row);
    } else if (!apart)
      R.inst(&g.whole, X, tint, shell);
    else {
      R.inst(&g.body, X, tint, shell);
      for (int i = 0; i < VP_N; i++)
        if (g.part[i].n && !(gone >> i & 1)) R.inst(&g.part[i], place(i), i == odd ? vec4{.23f, .22f, .21f, 1} : tint, row);
      const bool showBay=bandit ? detail.front : ((gone | o.loose) >> VP_HOOD & 1 || (gone | o.loose) >> VP_TRUNK & 1 || !lampL || !lampR);
      if (l == 0 && A.guts[k].n && showBay) R.inst(&A.guts[k], dn && !(gone >> VP_HOOD & 1) ? X * mTrans({0, -.09f, 0}) : X, tint, row);  // under a crumpled lid its stiff frame would come through the sheet
    }
    if (bandit && !l && detail.rear) R.inst(&A.banditBoot, X, tint, row);
    if (!l && Z < 45 && A.whip[k].n) R.inst(&A.whip[k], X * mTrans(A.whipAt[k]) * mQuat(qaxis({0, 0, 1}, -hg.whip[0])) * mQuat(qaxis({1, 0, 0}, hg.whip[1])) * mTrans(-A.whipAt[k]), {1, 1, 1, 0}, row);
    // glass: whole, cracked or knocked out; a door takes its window along
    const int openPane = at == s.veh && s.mode == PM_CAR && s.item ? (s.item & ITEM_LEFT ? 4 : 5) : -1;
    if (openPane < 0 && !apart && !((gone | o.loose) & PANES && l == 0)) {
      if (g.glass.n) R.inst(&g.glass, X, {1, 1, 1, 0}, row);
    } else {
      for (int i : {VP_LAMP_L, VP_LAMP_R, VP_BUMP_F, VP_BUMP_R})
        if (g.pane[i].n && !(gone >> i & 1)) R.inst(&g.pane[i], place(i), {1, 1, 1, 0}, row);
      for (int i = 0; i < 8; i++) {
        const GpuMesh &pn = i < 4 ? g.pane[VP_GLASS_F + i] : g.dpane[i - 4];
        int bit = i < 4 ? VP_GLASS_F + i : i & 1 ? VP_GLASS_RT : VP_GLASS_L, host = i >= 4 ? VP_DOOR_FL + i - 4 : i == 1 && rearInLid ? (int)VP_TRUNK : -1;
        if (i == openPane || !pn.n || (host >= 0 && gone >> host & 1)) continue;
        mat4 Y = host >= 0 ? place(host) : X;
        bool out = gone >> bit & 1;
        if (l || !out) R.inst(&pn, Y, {1, 1, 1, 0}, row);
        if (l == 0 && (out || o.loose >> bit & 1)) {
          const uint32_t st = o.stars ? o.stars : 1 + 15 + 32 * 15;
          R.inst(out ? &A.shard[k][i] : &A.crack[k][i], Y, i || out ? vec4{1, 1, 1, 0} : vec4{(st & 1023) / 1023.f, (st >> 10 & 1023) / 1023.f, (st >> 20 & 1023) / 1023.f, 0}, row);
        }
      }
    }
    // wheels: suspension, steering, spin, and pushed askew by a bent body
    const int ws = id % A.wheels[k];
    const float spd = len(hg.velocity());
    for (int i = 0; i < 4; i++) {
      if (gone >> (VP_WHEEL_FL + i) & 1) continue;
      vec3 h = CarArt::hub(k, i, o.susp[i]);
      float camber = 0, toe = -steerAt(k,i,o.steer);
      if (dn) {
        vec3 m = latticeAt(sp, dn, h), t = latticeAt(sp, dn, h + vec3{0, .25f, 0}), b = latticeAt(sp, dn, h - vec3{0, .25f, 0}),
             q = latticeAt(sp, dn, h + vec3{.3f, 0, 0});
        h.x += clampf(m.x * .8f, -.45f, .45f);
        h.z += clampf(m.z, -.24f, .24f) * .7f;
        camber = clampf((t.z - b.z) * 1.2f, -.35f, .35f);
        toe += clampf((m.z - q.z) * 1.5f, -.3f, .3f);
      }
      if (i > 1 && (k == VK_TRUCK || k == VK_BUS) && Z < 60)
        R.inst(&A.wheel[k][ws][1], X * mTrans(h + vec3{0, 0, (i & 1 ? -1.f : 1.f) * (sp.wheelW + .03f)}) * mQuat(qaxis({0, 0, 1}, -o.spinR)));  // twin tyres
      if (o.loose >> (VP_WHEEL_FL + i) & 1) camber += .10f * sinf(i < 2 ? o.spinF : o.spinR) + (i & 1 ? .14f : -.14f);
      R.inst(&A.wheel[k][honda(k) ? int(i > 1) : ws][Z > (honda(k) ? 40 : 20)     ? 1
                             : spd > (honda(k) ? 24 : 13) ? 2
                                                          : 0],
             X * mTrans(h) *
                 mQuat(qmul(qmul(qaxis({0, 1, 0}, toe), qaxis({1, 0, 0}, camber)),
                            qmul(qaxis({0, 0, 1}, -(i < 2 ? o.spinF : o.spinR)), i & 1 ? quat() : qaxis({0, 1, 0}, PI)))));
      if (A.stop[k][i > 1].n && Z < 18) {  // calipers sit towards the middle of the car on either side
        const float fl = (i < 2) == ((i & 1) == 1) ? 0 : PI;
        R.inst(&A.stop[k][i > 1], X * mTrans(h) * mQuat(qmul(qmul(qaxis({0, 1, 0}, toe), qaxis({1, 0, 0}, camber)), qmul(i & 1 ? quat() : qaxis({0, 1, 0}, PI), qaxis({0, 0, 1}, fl)))));
      }
    }
    if (l || !ahead) continue;
    const auto &f = A.info[k];
    auto in = [&](vec3 p) { return X * mTrans(dn ? p + latticeAt(sp, dn, p) : p); };  // things inside move with the shell around them
    if (Z < 32) {
      mat4 sc;
      sc.m[0] = sc.m[5] = sc.m[10] = f.helmR;
      R.inst(bandit ? &A.banditWheel : &A.helm, in(f.helm) * mQuat(qmul(qaxis({0, 0, 1}, -f.helmTilt), qaxis({1, 0, 0}, -o.steer * 3))) * sc);
    }
    if (detail.instruments) {
      R.inst(&A.banditDials,X,tint,row);
      for(int j=0;j<2;j++) {
        const float angle=j ? detail.speed : detail.rpm;
        R.inst(&A.banditNeedle,in(Bandit427::dial(j))*mQuat(qaxis({1,0,0},angle)));
      }
    }
    if (!bandit && gone >> VP_BUMP_F & 1 && sp.cls == VC_CAR && k < VK_BUS && Z < 45 && A.size[k][VP_BUMP_F].x > 0) {  // the bumper off: the beam it sat on, and the radiator behind
      const vec3 m = A.mid[k][VP_BUMP_F], z = A.size[k][VP_BUMP_F];
      const float w = std::min(z.z, .85f) / .67f * .72f;
      mat4 sc = mScale(1);
      sc.m[0] = .55f, sc.m[5] = .5f, sc.m[10] = w;
      R.inst(gLimbs.lump(CHUNKS + 21), in({m.x - z.x * .4f, m.y + .02f, 0}) * sc, {1, 1, 1, 1});
      sc.m[0] = .8f, sc.m[5] = .8f, sc.m[10] = w * 1.25f;
      R.inst(gLimbs.lump(CHUNKS + 20), in({m.x - z.x - .10f, m.y + .10f, 0}) * sc, {1, 1, 1, 1});
    }
    if (Z < 36)
      for (int q = 0; q < 2; q++) {
        int on_ = f.plateOn[q];
        if (on_ >= 0 && gone >> on_ & 1) continue;
        if (!q && k != VK_BUS && (id >> 20 & 15) == 0) continue;
        mat4 P = f.plate[q];
        if (P.m[15] == 0) continue;  // none fitted
        if (const vec3 at{P.m[12], P.m[13], P.m[14]}; dn) P = mTrans(latticeAt(sp, dn, at) + cutPush(dn, at)) * P;
        R.inst(&A.plate[k == VK_CAB ? 14 + (id & 1) : id % 14], (on_ >= 0 && o.loose >> on_ & 1 ? X * hg.pose(o, on_) : X) * P);
      }
    // people: posed and steering close by, frozen stand-ins farther off, fares and passengers in the back
    if (Z > 40) continue;
    if (o.driver >= 0 || o.corpse >= 0) {
      bool me = o.driver == DR_PLAYER;
      vec3 hd = o.p + qrot(o.q, sp.seat + vec3{0, .7f, 0});
      if (me && !(s.flags & SNF_HIDE)) {
      } else if (len(hd - vw.eye) < .5f) {
      } else if (me || (Z < 13 && crews < 3)) {
        crews++;
        drawPerson(cm, driverSkel(o), CarArt::crewLook(o.gen, o.corpse >= 0 ? o.corpse : o.driver), me || Z < 7 ? 0 : 1);
      } else
        R.inst(&A.sitter[0][o.driver == DR_COP ? CarArt::CREW - 1 : id % (CarArt::CREW - 1)], in({sp.seat.x, std::min(sp.seat.y, f.roofY - .71f), sp.seat.z}));
      if (k == VK_POLICE && id >> 5 & 1) R.inst(&A.sitter[1][CarArt::CREW - 1], in({sp.seat.x, sp.seat.y, -sp.seat.z}));
      if (k == VK_CAB && !me && !(L & VL_TAXI)) R.inst(&A.sitter[1][(id >> 3) % (CarArt::CREW - 1)], in({-.84f, .60f, id >> 6 & 1 ? .40f : -.40f}));
      if (k == VK_BUS)
        for (int q = 0; q < 14; q++)
          if (id >> q & 1) {
            bool back = q > 9;
            R.inst(&A.sitter[1][(id + q * 5) % (CarArt::CREW - 1)],
                   in({back ? -3.95f - .75f * (q & 1) : 3.0f - .80f * (q / 2), back ? 1.38f : 1.0f, (q & 1 ? .74f : -.74f) + (q % 3 - 1) * .2f}));
          }
    }
  }
  R.thin = 0;
  if (!crew.i.empty()) {
    carArt.crew.upload(crew, true);
    R.inst(&carArt.crew, I);
  }
  for (auto &d : s.deb) {  // pieces that have come off
    if (d.mesh < 0 || len(d.p - vw.eye) > 130) continue;
    // A detached panel still uses the original car origin, often metres
    // from its centre. Use the displayed transform, also in replay.
    mat4 X = mTrans(d.p) * mQuat(d.q);
    const bool close=len(d.p-vw.eye)<10;
    auto clearLens=[&](const GpuMesh *mesh) {
      return !close || !mesh || !mesh->n ||
             bloodCall<grid_cam_loose>(len(xform(X,mesh->c)-vw.eye),len(mesh->h));
    };
    if (d.mesh==DEB_SMAG) {
      R.thin=0;
      if (smgMagazine.n && clearLens(&smgMagazine)) R.inst(&smgMagazine,X);
      continue;
    }
    if (d.mesh>=DEB_BANDIT && d.mesh<DEB_BANDIT+Bandit427::Count) {
      R.thin=0;
      if (!clearLens(&A.banditUnit[d.mesh-DEB_BANDIT])) continue;
      fx.fragment(&A.banditUnit[d.mesh-DEB_BANDIT],X,d.q,vw.eye);
      R.inst(&A.banditUnit[d.mesh-DEB_BANDIT],X);
      if(d.mesh==DEB_BANDIT+Bandit427::Dash && len(d.p-vw.eye)<9) R.inst(&A.banditDeadDials,X);
      continue;
    }
    if (d.mesh >= DEB_LIMB && d.mesh < DEB_ROOM) {
      R.thin = 0;
      const auto *mesh = d.mesh >= DEB_CHUNK ? gLimbs.lump(d.mesh - DEB_CHUNK) : gLimbs.ready(d.mesh - DEB_LIMB);
      if (!clearLens(mesh)) continue;
      if (d.mesh>=DEB_CHUNK) fx.fragment(mesh,X,d.q,vw.eye);
      R.inst(mesh, X);
      continue;
    }
    if (d.mesh >= DEB_ROOM) {
      R.thin = 0;
      if (const GpuMesh *g = gRoomMesh[d.mesh - DEB_ROOM]; g && clearLens(g)) R.inst(g, X);
      continue;
    }
    R.thin=0;
    if (close || (vw.live && len(d.p - vw.eye) < 16)) {
      const GpuMesh *m = d.mesh < PR_COUNT                                       ? &W.propMesh[d.mesh]
                         : d.mesh >= 100 && (d.mesh - 100) / VP_N < VK_SPORTBIKE ? &A.lod[(d.mesh - 100) / VP_N][0].part[(d.mesh - 100) % VP_N]
                                                                                 : nullptr;
      if (m && m->n && !panelVisible(d,*m,vw)) continue;
    }
    if (d.mesh < 100) {
      if (d.mesh < PR_COUNT) R.inst(&W.propMesh[d.mesh], X);
      else if (d.mesh >= DEB_HAT && d.mesh < DEB_HAT + HATS) {
        const auto *hat=gHats.ready(d.mesh-DEB_HAT);
        if(clearLens(hat)) R.inst(hat,X);
      }
      else if (d.mesh >= DEB_GUN && gGuns && clearLens(&gGuns[d.mesh-DEB_GUN])) R.inst(&gGuns[d.mesh - DEB_GUN], X);
      continue;
    }
    int k = (d.mesh - 100) / VP_N, i = (d.mesh - 100) % VP_N;
    if (k >= VK_SPORTBIKE) continue;
    vec4 t{d.col.x, d.col.y, d.col.z, 1};
    const int row = d.dent >= 0 && len(d.p - vw.eye) < 45 ? R.defRow(VEH[k].half, VEH[k].cy, gDents.d[d.dent].d) : -1;
    if (i >= VP_WHEEL_FL && i <= VP_WHEEL_RR) {
      const auto *wheel=&A.wheel[k][honda(k) && i >= VP_WHEEL_RL][0];
      const mat4 hub=X*mTrans(CarArt::hub(k, i - VP_WHEEL_FL, SUSP_REST))*mQuat(i & 1 ? quat() : qaxis({0, 1, 0}, PI));
      if (close && !bloodCall<grid_cam_loose>(len(xform(hub,wheel->c)-vw.eye),len(wheel->h))) continue;
      fx.fragment(wheel,hub,d.q,vw.eye);
      R.inst(wheel,hub);
      continue;
    }
    fx.fragment(&A.lod[k][0].part[i],X,d.q,vw.eye);
    const Crumpled *cr = row >= 0 && len(d.p - vw.eye) < 30 && carArt.sheet[k][1 + i].i.size() ? gCrumples.get(1000 + (int)(&d - s.deb), d.dent, k, i, gDents.d[d.dent].d) : nullptr;
    if (cr)
      R.inst(&cr->skin[1 + i], X, t, row + 4096);
    else if (A.lod[k][0].part[i].n)
      R.inst(&A.lod[k][0].part[i], X, t, row);
  }
  R.thin = 0;
}
