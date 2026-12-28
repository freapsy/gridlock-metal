// ============================================================================
//  The rooms behind the doors.
//     Every door a house was built with is known (Kit::doors). Going through one
//     hollows the house out where the room is, at its true place and height, so
//     the windows look out on the real street. The room comes from a plan
//     (assets/rooms, checked and packed by tools/interiors.py) that fits between
//     the walls. One room exists at a time. Glass breaks, chairs fly, wood
//     lets bullets through; upstairs one goes by lift or stairs, up to the roof.
// ============================================================================
#include "room_plans.h"
struct Indoors {
  enum { ROOM = 2 };  // what gInside says while he is in one of these
  using Door = Kit::Door;
  struct Thing {
    int part, sol = -1;
    uint8_t phys;
    vec3 c, h;  // its box in the world
    vec3 o;     // where the mesh stands
    float hp = 1;
    bool gone = false;
    GpuMesh g;
  };
  struct Hole {
    float a, b, y0, y1;
  };
  static Indoors &indoors_();
  bool on = false;
  Door door;
  int floor = 0, plan = -1, want = -1;  // want: for the tests, this plan and no other
  std::vector<float> lv;  // the floors of this house: how high each lies
  float H = 3;
  vec3 at, r, n, face;  // middle of the floor; right, and towards the door; face: out to the street
  std::vector<std::pair<int, Solid>> was;
  struct Run {
    int a, n;
  } run{0, 0};
  std::vector<Thing> thing;
  GpuMesh mesh, glass;
  std::vector<int> folk;
  vec3 lift{0, -1e6f, 0};
  bool roofed = false;  // he went out on the roof: the way back is at roofP
  vec3 roofP;
  Kit::Head top;
  std::vector<int> guests;  // up on the terrace
  struct {
    int from = 0, to = -9;  // -9: no ride
    float t = 0, dur = 0, open = 0;
    bool rang = false;
  } ride;
  bool riding() const { return ride.to > -9; }
  bool lifted() const { return lv.size() > 5 || door.what == 'L'; }  // a house so high has a lift, the others have stairs
  int windows = 0;

  // ---- which room ----
  static bool wants(char w, bool up, uint8_t t) {  // does a room of type t belong behind a door marked w
    using namespace plans;
    if (w == 'C') return t == RT_APARTMENT;
    if (up) return w == 'O' || w == 'B' ? t == RT_OFFICE || t == RT_CLINIC : w == 'H' || w == 'L' ? t == RT_HOTELROOM : w == 'W' ? t == RT_WORKSHOP || t == RT_STORAGE || t == RT_OFFICE || t == RT_GYM : t == RT_APARTMENT;
    switch (w) {
      case 'A': return t == RT_HALL;
      case 'O': case 'H': case 'B': return t == RT_LOBBY;
      case 'W': return t == RT_WORKSHOP || t == RT_STORAGE;
      case 'b': return t == RT_BAR;
      case 'r': return t == RT_RESTAURANT || t == RT_DINER;
      case 'p': return t == RT_DINER || t == RT_RESTAURANT;
      case 'y': return t == RT_CAFE || t == RT_DINER || t == RT_BAKERY;
      case 'l': return t == RT_LAUNDRY;
      case 'n': return t == RT_BARBER;
      case 'x': return t == RT_PHARMACY;
      case 'o': return t == RT_OFFICE || t == RT_CLINIC || t == RT_GYM;
    }
    return t == RT_SHOP;
  }
  static bool any(char w, bool up, uint8_t t) {  // when nothing of the kind fits: the next best
    using namespace plans;
    if (up) return t == RT_APARTMENT || t == RT_OFFICE || t == RT_HOTELROOM;
    if (strchr("AOHB", w)) return t == RT_HALL || t == RT_LOBBY;
    if (strchr("pryb", w)) return t == RT_DINER || t == RT_BAR || t == RT_CAFE || t == RT_RESTAURANT;
    return t == RT_SHOP || t == RT_OFFICE || t == RT_HALL;
  }
  static const char *kindName(char w) {
    switch (w) {
      case 'A': return "the apartment house";
      case 'O': return "the office building";
      case 'H': return "the hotel";
      case 'L': return "Hotel Alderman";
      case 'B': return "the bank";
      case 'W': return "the warehouse";
      case 'C': return "the house";
    }
    return "the shop";
  }
  static std::string name(const Door &d) {
    if (d.art >= 0 && d.art < 1000 && d.art < (int)Kit::fascias().size()) return Kit::fascias()[d.art].name;
    if (d.art >= 1000 && d.art - 1000 < (int)Kit::shops().size()) return Kit::shops()[d.art - 1000].name;
    return kindName(d.what);
  }

  // ---- where it goes ----
  static int host(vec3 p) {  // the solid that fills the house at p
    int best = -1;
    for (int i : W.cell[World::cz(p.z) * World::GX + World::cx(p.x)]) {
      const Solid &s = W.sol[i];
      float u, v;
      if (s.thin || s.prop >= 0 || (s.t != SOL_BOX && s.t != SOL_POLY) || s.y0 > p.y || s.yb < p.y || !s.local(p.x, p.z, u, v)) continue;
      if (best < 0 || s.hx * s.hz > W.sol[best].hx * W.sol[best].hz) best = i;
    }
    return best;
  }
  static bool inside(const Poly &p, vec2 q, float pad) {  // convex, whichever way it runs
    const float s = polyArea(p) < 0 ? -1.f : 1.f;
    for (size_t i = 0; i < p.size(); i++) {
      const vec2 e = norm(p[(i + 1) % p.size()] - p[i]), d = q - p[i];
      if ((e.x * d.y - e.y * d.x) * s < pad) return false;
    }
    return true;
  }
  vec2 xz(float x, float z) const { return {at.x + r.x * x + n.x * z, at.z + r.z * x + n.z * z}; }
  void storeys(const Door &d) {
    lv = {d.p.y};
    const vec3 in = d.p - d.n * (d.z + 1.2f);
    int h = host(in + vec3{0, d.what == 'L' ? 6.f : 1.2f, 0});
    if (h < 0 || d.what >= 'a') return;  // a shop is its own ground floor and nothing else
    float y = W.sol[h].G, f = W.sol[h].F;
    if (y <= d.p.y + 2 || f < 2.4f) y = d.p.y + 4.2f, f = 3.3f;
    for (; lv.size() < 90; y += f) {
      bool there = false;
      for (float q : {2.f, 5.f, 9.f, 14.f})
        if (const int k = host(d.p - d.n * q + vec3{0, y - d.p.y + .8f, 0}); k >= 0 && W.sol[k].yb > y + 2.6f) {
          there = true;
          break;
        }
      if (!there) break;
      lv.push_back(y);
    }
  }
  bool taken(const Door &d, float w, float h) const {  // does the shop next door already have something modelled there
    for (auto &t : W.tile) {
      if (t->state != Tile::LIVE || t->dist(at) > 30) continue;
      for (const Door &e : t->doors) {
        if (len(flat(e.p - d.p)) < .3f || len(flat(e.p - at)) > 30 || e.p.y > at.y + H || e.p.y + 3.5f < at.y) continue;
        const vec3 s{e.n.z, 0, -e.n.x};  // to the right as seen from the street
        float x0 = 1e9f, x1 = -1e9f, z0 = 1e9f, z1 = -1e9f;
        for (vec3 q : {e.p + s * e.r, e.p - s * e.l, e.p + s * e.r - e.n * e.z, e.p - s * e.l - e.n * e.z}) {
          const float a = dot(flat(q - at), r), b = dot(flat(q - at), n);
          x0 = std::min(x0, a), x1 = std::max(x1, a), z0 = std::min(z0, b), z1 = std::max(z1, b);
        }
        if (x0 < w && x1 > -w && z0 < h && z1 > -h) return true;
      }
    }
    return false;
  }
  // Finds a plan and its place on the given floor. The street side stays where the door looks; upstairs the room is turned, its back to the street.
  // Where the shop next door fills the ground floor, or a corner house is too narrow, the room lies above, across, or in the house beside it: he comes in
  // under cover of the dark and does not see the difference.
  bool fit(const Door &d, int k) {
    if (fitAt(d, k)) return true;
    if (k) return false;
    for (float aside : {0.f, 9.f, -9.f, 18.f, -18.f, 27.f, -27.f})
      for (float lift : {0.f, 4.2f, 7.6f})
        for (bool turn : {false, true})
          if (fitAt(d, 0, lift, turn, aside)) return true;
    return false;
  }
  bool fitAt(const Door &d, int k, float lift = 0, bool turn = false, float aside = 0) {
    vec3 out = fabsf(d.n.x) > fabsf(d.n.z) ? vec3{d.n.x > 0 ? 1.f : -1.f, 0, 0} : vec3{0, 0, d.n.z > 0 ? 1.f : -1.f};
    face = out;
    n = k ? out * -1.f : out;
    if (turn) n = {out.z, 0, -out.x};
    r = {n.z, 0, -n.x};
    const float y = lv[k] + lift;
    std::vector<int> order;
    for (int pass = 0; pass < 2; pass++) {
      std::vector<int> q;
      for (int i = 0; i < plans::N; i++)
        if (pass ? any(d.what, k > 0, plans::ALL[i].type) && !wants(d.what, k > 0, plans::ALL[i].type) : wants(d.what, k > 0, plans::ALL[i].type)) q.push_back(i);
      if (!q.empty()) std::rotate(q.begin(), q.begin() + (d.seed + k * 7u) % q.size(), q.end());
      order.insert(order.end(), q.begin(), q.end());
    }
    if (want >= 0) order = {want};
    for (float in : {1.2f, 4.f, 8.f, 13.f}) {
      const vec3 q = d.p - out * (d.z + in) + vec3{out.z, 0, -out.x} * aside;
      const int h = host({q.x, y + 1.2f, q.z});
      if (h < 0) continue;
      const Solid &s = W.sol[h];
      const Poly p = Ruin::plan(s);
      float front = -1e9f;
      for (vec2 v : p) front = std::max(front, dot(v, vec2{out.x, out.z}));
      const float off = k ? 0.f : d.z, most = dot(vec2{d.p.x, d.p.z}, vec2{out.x, out.z}) - off;
      front = std::min(front, k ? 1e9f : most);
      const vec3 side{out.z, 0, -out.x};
      const float along = dot(flat(d.p), side) + aside;
      for (int i : order) {
        const plans::Plan &P = plans::ALL[i];
        const float top = std::min(P.h, std::min(s.yb, !lift && k + 1 < (int)lv.size() ? lv[k + 1] : 1e9f) - y - .22f);
        if (top < 2.35f) continue;
        H = top;
        for (float back : {.32f, .8f, 1.6f, 3.f, 5.f})
          for (int j = 0; j < 25; j++) {
            const float dx = (j + 1) / 2 * .5f * (j & 1 ? 1 : -1), z = front - back - (turn ? P.w : P.d) * .5f, x = along + dx;
            at = side * x + out * z;
            at.y = y + .02f;  // a hair above the floor the house has there
            bool ok = true;
            for (float a : {-1.f, 1.f})
              for (float b : {-1.f, 1.f}) ok &= inside(p, xz(a * P.w * .5f, b * P.d * .5f), .16f);
            if (!ok || taken(d, P.w * .5f, P.d * .5f)) continue;
            plan = i;
            return true;
          }
      }
    }
    return false;
  }
  // ---- the hollow ----
  void vanish(int i) {
    Solid &s = W.sol[i];
    was.push_back({i, s});
    s.y0 = 1e6f;
    s.ya = s.yb = -1e6f;
  }
  void restore() {
    if (run.n) W.scrap({-1, run.a, run.n}), run = {0, 0};
    for (auto &q : was)
      if (Solid &s = W.sol[q.first]; s.tile == q.second.tile && s.y0 > 1e5f && s.cx == q.second.cx && s.cz == q.second.cz) s = q.second;
    was.clear();
  }
  void hollow(std::vector<Solid> &o) {
    const plans::Plan &P = plans::ALL[plan];
    const float w = P.w * .5f, d = P.d * .5f;
    const vec2 c{at.x, at.z}, u{r.x, r.z}, v{n.x, n.z};
    std::set<int> hit;
    const float R = std::max(w, d) + .1f;
    for (int b = World::cz(at.z - R); b <= World::cz(at.z + R); b++)
      for (int a = World::cx(at.x - R); a <= World::cx(at.x + R); a++)
        for (int i : W.cell[b * World::GX + a]) hit.insert(i);
    for (int i : hit) {
      const Solid s = W.sol[i];
      if (s.y0 > at.y + H - .02f || s.yb < at.y + .02f || s.yb < s.y0) continue;
      const Poly p = s.t == SOL_POLY || s.t == SOL_BOX || s.t == SOL_WEDGE ? Ruin::plan(s) : Poly{{s.cx - s.hx, s.cz - s.hx}, {s.cx + s.hx, s.cz - s.hx}, {s.cx + s.hx, s.cz + s.hx}, {s.cx - s.hx, s.cz + s.hx}};
      Poly m = clipPoly(clipPoly(clipPoly(clipPoly(p, c - u * w, u), c + u * w, u * -1.f), c - v * d, v), c + v * d, v * -1.f);
      if (m.size() < 3 || fabsf(polyArea(m)) < .01f) continue;
      vanish(i);
      if (s.thin || s.prop >= 0 || (s.t != SOL_POLY && s.t != SOL_BOX)) continue;
      Ruin::prism(o, p, s.y0, std::min(s.yb, at.y), s.surf);
      Ruin::prism(o, p, std::max(s.y0, at.y + H), s.yb, s.surf);
      const float a = std::max(s.y0, at.y), b = std::min(s.yb, at.y + H);
      Ruin::prism(o, clipPoly(p, c - u * w, u * -1.f), a, b, s.surf);
      Ruin::prism(o, clipPoly(p, c + u * w, u), a, b, s.surf);
      m = clipPoly(clipPoly(p, c - u * w, u), c + u * w, u * -1.f);
      Ruin::prism(o, clipPoly(m, c - v * d, v * -1.f), a, b, s.surf);
      Ruin::prism(o, clipPoly(m, c + v * d, v), a, b, s.surf);
    }
    // whatever the house was made of, the room itself is closed
    auto slab = [&](vec3 m, vec3 h, int sf) { o.push_back(boxOf(m, h, sf)); };
    slab({0, -.1f, 0}, {w + .12f, .1f, d + .12f}, P.floorSkin == plans::SK_WOOD_ ? SF_WOOD : SF_CONCRETE);
    slab({0, H + .1f, 0}, {w + .12f, .1f, d + .12f}, SF_CONCRETE);
    for (float s : {-1.f, 1.f}) {
      slab({s * (w + .06f), H * .5f, 0}, {.06f, H * .5f, d + .12f}, SF_CONCRETE);
      slab({0, H * .5f, s * (d + .06f)}, {w, H * .5f, .06f}, SF_CONCRETE);
    }
  }
  mat4 frame() const {
    mat4 X;
    X.m[0] = r.x, X.m[1] = 0, X.m[2] = r.z, X.m[4] = 0, X.m[5] = 1, X.m[6] = 0, X.m[8] = n.x, X.m[9] = 0, X.m[10] = n.z;
    X.m[12] = at.x, X.m[13] = at.y, X.m[14] = at.z;
    return X;
  }
  vec3 out(vec3 h) const { return {fabsf(r.x) * h.x + fabsf(n.x) * h.z, h.y, fabsf(r.z) * h.x + fabsf(n.z) * h.z}; }  // a half size, turned with the room
  Solid boxOf(vec3 m, vec3 h, int sf) const {
    const vec3 c = xform(frame(), m), q = out(h);
    Kit k;
    k.solidBox(c - q, c + q, sf);
    return k.sol[0];
  }

  // ---- what is in it ----
  static Finish skin(int k, uint32_t col) {
    using namespace plans;
    switch (k) {
      case SK_WOOD_: return S(col, M_WOOD, .55f);
      case SK_METAL_: return S(col, M_METAL, .35f, 0, .7f);
      case SK_CLOTH_: return S(col, M_CLOTH, .95f);
      case SK_STONE_: return S(col, M_STONE, .3f, 0, 1);
      case SK_TILE_: return S(col, M_PLAIN, .22f);
      case SK_GLOW_: return S(col, M_GLOW, .5f, .5f);
      case SK_BRICK_: return S(col, M_BRICK, .9f, 0, .5f);
      case SK_GLASS_: return S(0xd4dcdc, M_PANE, .05f, 0, .07f);
    }
    return S(col, M_PLAIN, .75f);
  }
  static vec3 size(const plans::Part &p) {  // full size of one part before it is turned
    using namespace plans;
    static const int it[] = {Ruin::IT_SOFA, Ruin::IT_CHAIR, Ruin::IT_TABLE, Ruin::IT_TV, Ruin::IT_BED, Ruin::IT_NIGHT, Ruin::IT_WARDROBE, Ruin::IT_BOOKS, Ruin::IT_FRIDGE, Ruin::IT_STOVE,
                             Ruin::IT_SINK, Ruin::IT_TUB, Ruin::IT_TOILET, Ruin::IT_DESK, Ruin::IT_FILES, Ruin::IT_RACK, Ruin::IT_CRATES, Ruin::IT_COUNTER, Ruin::IT_LAMP, Ruin::IT_PLANT};
    static const vec3 own[] = {{.44f, .9f, .46f}, {.36f, .75f, .36f}, {.08f, .3f, .08f}, {.08f, .12f, .08f}, {.24f, .03f, .24f}, {.42f, .4f, .3f}, {.4f, .34f, .4f}};
    if (p.shape < SH_SOFA) return {p.s[0], p.s[1], p.s[2]};
    return p.shape < SH_CHAIR ? Ruin::size(it[p.shape - SH_SOFA]) * 2.f : own[p.shape - SH_CHAIR];
  }
  static bool sells(uint8_t t) {
    using namespace plans;
    return t == RT_SHOP || t == RT_BAKERY || t == RT_CAFE || t == RT_DINER || t == RT_PHARMACY || t == RT_LAUNDRY;
  }
  inline static int ware = -1;  // what the shelves of the room being furnished hold: 0 food, 1 films, 2 records (goods.h), -1 nothing to buy
  // Draws one part standing on the origin of m. pane: where its glass goes.
  static void draw(MB &m, const plans::Part &p, uint32_t seed, float cut) {
    using namespace plans;
    Rng g(seed);
    vec3 s = size(p);
    s.y = std::min(s.y, cut);
    const vec3 h = s * .5f;
    m.st = skin(p.skin, p.col);
    if (p.shape == SH_RACK && ware >= 0) {
      m.st = S(ware == 0 ? 0xc8c6be : 0x34343a, M_METAL, .5f, 0, .2f);
      for (float a : {-1.f, 1.f}) m.box({a * (h.x - .012f), h.y, 0}, {.012f, h.y, h.z});
      m.box({0, s.y - .012f, 0}, {h.x, .012f, h.z});
      m.box({0, h.y, -h.z + .01f}, {h.x - .02f, h.y - .03f, .006f});
      const int rows = std::max(2, (int)(s.y / .40f));
      for (int f = 0; f < rows; f++) Kit::shelfRow(m, {-h.x + .02f, .12f + f * (s.y - .12f) / rows, h.z - .305f}, {1, 0, 0}, {0, 0, 1}, s.x - .04f, (s.y - .12f) / rows - .04f, ware, g);
      return;
    }
    if (p.shape == SH_BOX && ware >= 0 && p.skin == SK_GLOW_ && s.y > 1.2f && s.x > .5f && s.z < .06f) {  // a lit panel this tall is a cooler
      m.st = S(0xdfe8ec, M_GLOW, .5f, .16f);
      m.box({0, h.y, 0}, h);
      for (int f = 0; f < 5; f++) Kit::shelfRow(m, {-h.x + .03f, .03f + f * s.y / 5, .01f}, {1, 0, 0}, {0, 0, 1}, s.x - .06f, s.y / 5 - .03f, 3, g);
      m.st = S(0x24282c, M_METAL, .35f, 0, .5f);
      for (float a : {-1.f, 1.f}) m.box({a * (h.x - .02f), h.y, .17f}, {.02f, h.y, .17f}), m.box({0, a > 0 ? s.y - .02f : .01f, .17f}, {h.x, .02f, .17f});
      m.st = S(0xf4f8ff, M_GLOW, .5f, .5f);
      for (float a : {-1.f, 1.f}) m.box({a * (h.x - .046f), h.y, .305f}, {.006f, h.y - .05f, .006f});
      m.st = S(0xc4c8cc, M_METAL, .25f, 0, .9f);
      m.box({h.x - .02f, h.y, .37f}, {.010f, .20f, .010f});
      for (float a : {-1.f, 1.f}) m.box({h.x - .02f, h.y + a * .18f, .35f}, {.008f, .010f, .02f});
      return;
    }
    if (p.shape == SH_BOX && ware >= 0 && p.c[1] > .5f && std::min({s.x, s.y, s.z}) > .05f && s.y < .42f && std::max(s.x, s.z) < .75f && (p.skin == SK_PLAIN_ || p.skin == SK_PAINT_ || p.skin == SK_CLOTH_)) {
      const bool side = fabsf(p.c[0]) > fabsf(p.c[2]) * .7f;  // a stack of the same package, its face to the room
      const vec3 n = side ? vec3{p.c[0] > 0 ? -1.f : 1.f, 0, 0} : vec3{0, 0, p.c[2] > 0 ? -1.f : 1.f}, u{n.z, 0, -n.x};
      const float L = side ? s.z : s.x, D = side ? s.x : s.z;
      Kit::Good q = Kit::goods[0][g.i(10)];  // the first ten are boxes
      const int k = std::max(1, (int)roundf(L / (s.y * .68f)));
      q.w = L / k - .004f, q.h = s.y, q.d = D;
      for (int i = 0; i < k; i++) Kit::good(m, q, u * ((i + .5f) * L / k - L * .5f), u, n, 0);
      return;
    }
    if (p.shape >= SH_SOFA && p.shape < SH_CHAIR) return Ruin::draw(m, p.shape - SH_SOFA, g);  // the same order as Ruin::IT_
    switch (p.shape) {
      case SH_CYL: m.cyl({0, 0, 0}, {0, s.y, 0}, h.x, h.x, 16); break;
      case SH_BALL: m.ball({0, h.y, 0}, h, 14, 10); break;
      case SH_CHAIR: {
        const Finish seat = m.st, leg = S(0x3a2a1c, M_WOOD, .5f);
        m.st = leg;
        for (float a : {-1.f, 1.f}) {
          m.box({a * .19f, .22f, .19f}, {.018f, .22f, .018f});
          m.box({a * .19f, .45f, -.20f}, {.018f, .45f, .018f});
        }
        for (float y : {.62f, .73f, .85f}) m.box({0, y, -.20f}, {.18f, .032f, .012f});
        m.st = seat;
        m.roundBox({0, .455f, 0}, {.215f, .028f, .215f}, .02f);
        break;
      }
      case SH_STOOL: {
        const Finish seat = m.st;
        m.st = S(0xb8bcc0, M_METAL, .25f, 0, .9f);
        m.cyl({0, 0, 0}, {0, .02f, 0}, .17f, .16f, 16);
        m.cyl({0, .02f, 0}, {0, .67f, 0}, .028f, .028f, 10, false);
        m.cyl({0, .25f, 0}, {0, .265f, 0}, .13f, .13f, 14);
        m.st = seat;
        m.cyl({0, .67f, 0}, {0, .75f, 0}, .18f, .17f, 18);
        break;
      }
      case SH_BOTTLE:
        m.st = S(p.col, M_PLAIN, .06f);
        m.cyl({0, 0, 0}, {0, .19f, 0}, .036f, .036f, 10);
        m.cyl({0, .19f, 0}, {0, .235f, 0}, .036f, .013f, 10, false);
        m.cyl({0, .235f, 0}, {0, .29f, 0}, .013f, .013f, 8);
        m.st = S(0xe8dcc0, M_PLAIN, .8f);
        m.cyl({0, .06f, 0}, {0, .14f, 0}, .0368f, .0368f, 10, false);
        break;
      case SH_GLASS:
        m.st = S(0xb8ccd0, M_PLAIN, .05f);
        m.cyl({0, 0, 0}, {0, .012f, 0}, .028f, .03f, 12);
        m.cyl({0, .012f, 0}, {0, .12f, 0}, .03f, .036f, 12, false);
        m.st = S(g.chance(.5f) ? 0xc8842a : 0x5a2418, M_PLAIN, .1f);
        m.cyl({0, .012f, 0}, {0, .08f, 0}, .028f, .032f, 12);
        break;
      case SH_PLATE:
        m.st = S(p.col, M_PLAIN, .15f);
        m.cyl({0, 0, 0}, {0, .018f, 0}, .07f, .12f, 18);
        m.st = S(g.chance(.5f) ? 0x9a5a2a : 0x5a7a30, M_PLAIN, .7f);
        m.ball({.02f, .022f, 0}, {.055f, .016f, .045f}, 9, 6);
        break;
      case SH_MONITOR:
        m.st = S(0x2a2a2c, M_PLAIN, .4f);
        m.roundBox({0, .22f, -.02f}, {.2f, .17f, .12f}, .03f);
        m.box({0, .025f, -.02f}, {.1f, .025f, .09f});
        m.st = S(0x7ab0d8, M_GLOW, .2f, .12f);
        m.box({0, .22f, .102f}, {.16f, .125f, .003f}, 16);
        break;
      case SH_REGISTER:
        Kit::till(m, {0, 0, 0}, {0, 0, 1});
        break;
      default:
        if (std::min(h.x, h.z) < .035f && h.y > .16f && std::max(h.x, h.z) > .14f && p.c[1] > 1.1f && (p.skin == SK_PLAIN_ || p.skin == SK_CLOTH_ || p.skin == SK_PAINT_)) {  // a picture on the wall
          const bool side = h.x < h.z;
          const float w = side ? h.z : h.x, d = side ? h.x : h.z, sx = side ? p.c[0] : p.c[2];
          m.st = S(g.chance(.5f) ? 0x2a2018 : 0xb09a68, M_WOOD, .5f);
          m.box({0, h.y, 0}, h);
          const float f = sx > 0 ? -1.f : 1.f, z = d + .004f;  // it looks into the room
          auto P = [&](float a, float y, float o) { return side ? vec3{f * o, y, -f * a} : vec3{f * a, y, f * o}; };
          auto leaf = [&](float a, float b, float o) { m.quad(P(-a, h.y - b, o), P(a, h.y - b, o), P(a, h.y + b, o), P(-a, h.y + b, o)); };
          m.st = S(p.col, M_PLAIN, .8f);
          leaf(w - .03f, h.y - .03f, z);
          const bool wide = w > h.y * 1.6f;
          const float b = h.y * .80f, a = wide ? std::min(w * .86f, b * 2.06f) : std::min(w * .8f, b * .72f);
          Kit::decal(m, P(-a, h.y - b, z + .004f), P(a, h.y - b, z + .004f) - P(-a, h.y - b, z + .004f), {0, 2 * b, 0}, wide ? Kit::tAds[g.i(8)] : Kit::tPosters[g.i(12)]);
          break;
        }
        if (p.skin == SK_STONE_ || p.skin == SK_BRICK_ || p.skin == SK_GLASS_ || std::min({h.x, h.y, h.z}) < .02f) m.box({0, h.y, 0}, h);
        else m.roundBox({0, h.y, 0}, h, std::min(.018f, std::min({h.x, h.y, h.z}) * .4f));
    }
  }
  void furnish(std::vector<Solid> &o, Mesh &a, Mesh &b, RoomRec &rec) {
    using namespace plans;
    const Plan &P = ALL[plan];
    const mat4 F = frame();
    MB m(&a), pane(&b);
    m.rec = &rec;
    lift = {0, -1e6f, 0};
    ware = !sells(P.type) ? -1 : P.type == RT_SHOP && door.seed % 5 < 2 ? 1 + door.seed % 5 : 0;
    for (int i = P.p0; i < P.p1; i++)
      if (PARTS[i].shape == SH_BOTTLE && P.type == RT_SHOP) ware = 0;  // drinks: a grocer's
    for (int i = P.p0; i < P.p1; i++) {
      const Part &p = PARTS[i];
      vec3 s = size(p), c{p.c[0], p.shape < SH_SOFA ? p.c[1] - s.y * .5f : p.c[1], p.c[2]};  // the middle of its foot
      if (c.y >= H - .05f) c.y = H - s.y - .005f;
      if (c.y + s.y > P.h - .06f) {  // it reached the ceiling of the plan, so it reaches this one
        if (s.y > .6f) s.y = H - c.y;
        else c.y = H - s.y - .005f;
      } else if (c.y + s.y > H) c.y = std::max(0.f, H - s.y - .01f);
      const float t = p.turn * PI * .5f, co = roundf(cosf(t)), si = roundf(sinf(t));
      mat4 T;
      T.m[0] = co, T.m[1] = 0, T.m[2] = -si, T.m[4] = 0, T.m[5] = 1, T.m[6] = 0, T.m[8] = si, T.m[9] = 0, T.m[10] = co;
      T.m[12] = c.x, T.m[13] = c.y, T.m[14] = c.z;
      const vec3 th = p.turn & 1 ? vec3{s.z, s.y, s.x} * .5f : s * .5f;  // its half size in the room
      const vec3 mid = c + vec3{0, th.y, 0};
      if (p.phys == PH_ELEVATOR || p.phys == PH_DOOR) {
        const vec3 q = xform(F, {c.x, 0, c.z + (fabsf(c.z) > fabsf(c.x) ? (c.z < 0 ? .8f : -.8f) : 0.f)});
        if (lift.y < -1e5f || p.phys == PH_ELEVATOR) lift = q;
      }
      const bool loose = p.phys == PH_DYNAMIC_TIP || p.phys == PH_SHATTER_GLASS || p.phys == PH_WOOD_PENETRABLE;
      const int sf = p.skin == SK_METAL_ ? SF_METAL : p.skin == SK_STONE_ || p.skin == SK_TILE_ || p.skin == SK_BRICK_ ? SF_CONCRETE : SF_WOOD;
      if (loose) {
        Thing q;
        q.part = i, q.phys = p.phys, q.c = xform(F, mid), q.h = out(th), q.o = xform(F, c);
        q.hp = p.phys == PH_WOOD_PENETRABLE ? 1.4f : 1.f;
        Mesh g;
        MB k(&g);
        k.X = F * T;
        k.X.m[12] = k.X.m[13] = k.X.m[14] = 0;
        draw(k, p, door.seed + i, s.y);
        q.g.upload(g);
        if (th.y > .3f) rec.boxes.push_back({q.c - q.h * .8f, q.c + q.h * .8f});
        q.sol = (int)o.size();
        o.push_back(boxOf(mid, {std::max(th.x, .03f), th.y, std::max(th.z, .03f)}, sf));
        o.back().thin = p.phys == PH_SHATTER_GLASS || th.y < .2f;
        thing.push_back(std::move(q));
        continue;
      }
      MB &k = p.skin == SK_GLASS_ && p.shape < SH_SOFA ? pane : m;
      k.X = F * T;
      if (p.shape >= SH_SOFA) k.rec = nullptr, rec.boxes.push_back({xform(F, mid) - out(th) * .85f, xform(F, mid) + out(th) * .85f});
      draw(k, p, door.seed + i, s.y);
      m.rec = &rec;
      if (th.y > .09f && c.y < 2.2f) o.push_back(boxOf(mid, th, sf));
    }
    // the lamps: tubes behind a grid where people work, a round shade at home
    const bool home = P.type == RT_APARTMENT || P.type == RT_HOTELROOM || P.type == RT_HALL || P.type == RT_LOBBY, dim = P.type == RT_BAR || P.type == RT_RESTAURANT;
    float sum = 1e-3f;
    for (int i = P.g0; i < P.g1; i++) sum += GLOWS[i].k;
    for (int i = P.g0; i < P.g1; i++) {
      const Glow &q = GLOWS[i];
      m.X = F;
      const float flux = (home ? .034f : dim ? .022f : .052f) * P.w * P.d * q.k / sum;  // the shops of the city have .055 to a square metre
      m.rec = nullptr;
      if (!home && !dim) {
        m.st = S(0xe8e8e4, M_PLAIN, .5f);
        m.box({q.p[0], H - .02f, q.p[2]}, {.64f, .02f, .19f}, 8);
        m.st = S(q.col, M_GLOW, .5f, std::min(.95f, .6f * q.k));
        for (float s : {-.085f, .085f}) m.box({q.p[0], H - .045f, q.p[2] + s}, {.6f, .008f, .06f}, 8);
        rec.glows.push_back({xform(F, {q.p[0], H - .045f, q.p[2]}), out({.6f, .01f, .15f}), rgb(q.col), flux / .36f});
        continue;
      }
      rec.glows.push_back({xform(F, {q.p[0], H - .1f, q.p[2]}), {.2f, .01f, .2f}, rgb(q.col), flux / .16f});
      m.st = S(0xd8d4cc, M_PLAIN, .4f);
      m.cyl({q.p[0], H - .03f, q.p[2]}, {q.p[0], H, q.p[2]}, .19f, .21f, 18);
      m.st = S(q.col, M_GLOW, .5f, std::min(.95f, .5f * q.k));
      m.ball({q.p[0], H - .04f, q.p[2]}, {.175f, .075f, .175f}, 18, 8);
    }
  }
  // One wall, seen from inside, with its windows cut out. o: its left foot as seen from the room; d: along it to the right; in: into the room.
  void wall(MB &m, MB &pane, vec3 o, vec3 d, float L, vec3 in, const std::vector<Hole> &hole, float deep, const Finish &st) {
    auto P = [&](float s, float y, float z) { return o + d * s + vec3{0, y, 0} - in * z; };
    auto face_ = [&](float a, float b, float y0, float y1) {
      if (b - a > .005f && y1 - y0 > .005f) m.quad(P(a, y0, 0), P(b, y0, 0), P(b, y1, 0), P(a, y1, 0));
    };
    float x = 0;
    m.st = st;
    for (const Hole &h : hole) {
      m.st = st;
      face_(x, h.a, 0, H), face_(h.a, h.b, 0, h.y0), face_(h.a, h.b, h.y1, H);
      x = h.b;
      m.st = S(0xe4e0d4, M_PLAIN, .5f);
      m.quad(P(h.a, h.y0, 0), P(h.a, h.y0, deep), P(h.a, h.y1, deep), P(h.a, h.y1, 0));
      m.quad(P(h.b, h.y0, deep), P(h.b, h.y0, 0), P(h.b, h.y1, 0), P(h.b, h.y1, deep));
      m.quad(P(h.a, h.y0, 0), P(h.b, h.y0, 0), P(h.b, h.y0, deep), P(h.a, h.y0, deep));
      m.quad(P(h.a, h.y1, deep), P(h.b, h.y1, deep), P(h.b, h.y1, 0), P(h.a, h.y1, 0));
      auto bar = [&](float a, float b, float y0, float y1, float z, float t) {
        const vec3 p = P(a, y0, z + t), q = P(b, y1, z - t);
        m.bbox({std::min(p.x, q.x), y0 + o.y, std::min(p.z, q.z)}, {std::max(p.x, q.x), y1 + o.y, std::max(p.z, q.z)});
      };
      const float z = std::min(deep, .12f), f = .045f, my = (h.y0 + h.y1) * .5f;
      bar(h.a, h.a + f, h.y0, h.y1, z, .03f), bar(h.b - f, h.b, h.y0, h.y1, z, .03f), bar(h.a, h.b, h.y0, h.y0 + f, z, .03f), bar(h.a, h.b, h.y1 - f, h.y1, z, .03f);
      if (h.b - h.a < 1.6f) bar(h.a, h.b, my - .02f, my + .02f, z, .03f);  // a sash
      bar(h.a - .06f, h.b + .06f, h.y0 - .05f, h.y0, -.03f, .06f);        // the sill
      pane.st = S(0x7c8c90, M_PANE, .06f, 0, .2f);
      pane.quad(P(h.a, h.y0, z), P(h.b, h.y0, z), P(h.b, h.y1, z), P(h.a, h.y1, z));
    }
    m.st = st;
    face_(x, L, 0, H);
  }
  void shell(Mesh &a, Mesh &b, vec3 &day0, vec3 &day1) {
    using namespace plans;
    const Plan &P = ALL[plan];
    const float w = P.w * .5f, d = P.d * .5f;
    MB m(&a), pane(&b);
    m.X = frame();
    const uint32_t fc = P.floor;
    if (P.floorSkin == SK_TILE_) {
      for (float x = -w; x < w - .01f; x += .5f)
        for (float z = -d; z < d - .01f; z += .5f) {
          const bool odd = ((int)roundf((x + w) * 2) + (int)roundf((z + d) * 2)) & 1;
          m.st = S(rgb(fc) * (odd ? 1.08f : .62f), M_PLAIN, .16f);
          m.quad({x, 0, std::min(z + .5f, d)}, {std::min(x + .5f, w), 0, std::min(z + .5f, d)}, {std::min(x + .5f, w), 0, z}, {x, 0, z});
        }
    } else {
      m.st = skin(P.floorSkin, fc);
      m.quad({-w, 0, d}, {w, 0, d}, {w, 0, -d}, {-w, 0, -d});
    }
    m.st = S(0xd8d4c8, M_PLAIN, .9f);
    m.quad({-w, H, -d}, {w, H, -d}, {w, H, d}, {-w, H, d});
    // the four walls: a window wherever the street is close behind and nothing stands in front of it
    day0 = day1 = at;
    windows = 0;
    float most = 0;
    const mat4 F = frame();
    MB flat_(&a), gl(&b);
    for (int k = 0; k < 4; k++) {
      const bool side = k > 1;
      const float s = k & 1 ? 1.f : -1.f, L = side ? P.d : P.w;
      const vec3 in = side ? r * -s : n * -s, dir = vec3{-in.z, 0, in.x} * -1.f, foot = xform(F, side ? vec3{s * w, 0, 0} : vec3{0, 0, s * d}) - dir * (L * .5f);
      std::vector<Hole> hole;
      float deep = .2f;
      const float want = floor ? 1.15f : 1.9f, step = want + (floor ? .75f : .45f);
      const int cnt = P.type == RT_LIFT ? 0 : (int)((L - .7f) / step);
      for (int i = 0; i < cnt; i++) {
        const float c = L * .5f + (i - (cnt - 1) * .5f) * step;
        Hole h{c - want * .5f, c + want * .5f, floor ? .95f : .75f, std::min(H - .3f, floor ? 2.35f : 2.55f)};
        const vec3 q = foot + dir * c + vec3{0, 1.6f, 0};
        if (k == 1 && fabsf(c - L * .5f) < 1.f + want * .5f) continue;  // the door
        float far = 0;  // how thick the wall is here
        while (far < 2.2f && host(q - in * (far + .1f)) >= 0) far += .1f;
        if (far >= 2.2f || W.ray(q - in * (far + .15f), in * -1.f, 3.2f) < 3.f) continue;
        bool free = true;
        for (int j = P.p0; j < P.p1; j++) {
          const Part &p = PARTS[j];
          const vec3 z = size(p), t = p.turn & 1 ? vec3{z.z, z.y, z.x} : z;
          const float y0 = p.shape < SH_SOFA ? p.c[1] - z.y * .5f : p.c[1];
          const vec3 rel = xform(F, {p.c[0], 0, p.c[2]}) - foot;
          const vec3 o_ = out(t * .5f);
          const float along = dot(rel, dir), wide = fabsf(dot(o_, vec3{fabsf(dir.x), 0, fabsf(dir.z)})), gap = dot(rel, in) - fabsf(dot(o_, vec3{fabsf(in.x), 0, fabsf(in.z)}));
          if (y0 + z.y > h.y0 + .02f && y0 < h.y1 && gap < .3f && along + wide > h.a - .05f && along - wide < h.b + .05f) free = false;
        }
        if (!free) continue;
        hole.push_back(h);
        deep = std::max(.1f, far);
        windows++;
      }
      wall(flat_, gl, foot, dir, L, in, hole, deep, skin(P.wallSkin, P.wall));
      flat_.st = S(0xb8b0a0, M_PLAIN, .6f);  // skirting
      for (float t = 0; t < 1; t++) {
        const vec3 p = foot + in * .012f, q = foot + dir * L;
        flat_.quad(p, p + dir * L, p + dir * L + vec3{0, .09f, 0}, p + vec3{0, .09f, 0});
        flat_.quad(p + vec3{0, .09f, 0}, p + dir * L + vec3{0, .09f, 0}, q + vec3{0, .09f, 0}, foot + vec3{0, .09f, 0});
      }
      if (!hole.empty() && hole.size() * L > most) {
        most = hole.size() * L;
        const vec3 p = foot + dir * hole.front().a + vec3{0, hole.front().y0, 0} - in * 1.f, q = foot + dir * hole.back().b + vec3{0, hole.front().y1, 0} + in * .2f;
        day0 = {std::min(p.x, q.x), std::min(p.y, q.y), std::min(p.z, q.z)}, day1 = {std::max(p.x, q.x), std::max(p.y, q.y), std::max(p.z, q.z)};
      }
    }
    if (P.type == RT_LIFT) return;
    // the way out
    const float dw = .5f, dh = 2.1f;
    m.st = S(0x4a3828, M_WOOD, .5f);
    for (float q : {-dw - .09f, dw}) m.bbox({q, 0, d - .05f}, {q + .09f, dh + .09f, d}, 0);
    m.bbox({-dw, dh, d - .05f}, {dw, dh + .09f, d}, 0);
    m.st = S(floor ? 0x6a4a30 : 0x3a4640, floor ? M_WOOD : M_METAL, .45f);
    m.bbox({-dw, .01f, d - .03f}, {dw, dh, d}, 0);
    m.st = S(rgb(floor ? 0x7a563a : 0x4a5850), floor ? M_WOOD : M_METAL, .45f);
    for (float y : {.2f, 1.15f}) m.bbox({-dw + .12f, y, d - .042f}, {dw - .12f, y + .8f, d - .03f}, 0);
    m.st = S(0xc8a860, M_METAL, .25f, 0, .9f);
    m.ball({dw - .07f, 1.03f, d - .07f}, {.03f, .03f, .03f}, 10, 8);
    m.st = S(0xff3020, M_GLOW, .5f, .2f);
    m.bbox({-.17f, dh + .16f, d - .04f}, {.17f, dh + .28f, d}, 0);
  }

  // ---- going in and out ----
  bool put(const Door d, int k) {
    clear();
    gStruck = [](int sol, vec3 p, vec3 v, float dmg) { return indoors_().struck(sol, p, v, dmg); };
    door = d;
    storeys(d);
    if (k < 0 || k >= (int)lv.size()) return false;
    floor = k;
    if (!fit(d, k)) return false;
    std::vector<Solid> o;
    Mesh a, b;
    RoomRec rec;
    vec3 d0, d1;
    shell(a, b, d0, d1);
    furnish(o, a, b, rec);
    const size_t own = o.size();
    hollow(o);
    run = {W.sSol.take((int)o.size()), (int)o.size()};
    if (W.sSol.top > (int)W.sol.size()) W.sol.resize(W.sSol.top);
    W.mark.resize(W.sol.size(), 0);
    for (int i = 0; i < run.n; i++) {
      W.sol[run.a + i] = o[i];
      W.sol[run.a + i].tile = W.sol[run.a + i].src = -1;
      if ((size_t)i < own) W.sol[run.a + i].G = -1;
      W.enlist(run.a + i);
    }
    for (Thing &t : thing) t.sol += run.a;
    mesh.upload(a), glass.upload(b);
    const plans::Plan &P = plans::ALL[plan];
    const vec3 h = out({P.w * .5f, 0, P.d * .5f});
    rooms.lend(at - h + vec3{0, .001f, 0}, at + h + vec3{0, H, 0}, d0, d1, std::move(rec));
    for (size_t i = 0; i < thing.size() && i < ROOM_THINGS; i++) gRoomMesh[i] = &thing[i].g;
    on = true;
    return true;
  }
  void people() {
    const plans::Plan &P = plans::ALL[plan];
    for (int i = P.n0; i < P.n1; i++) {
      const plans::Who &q = plans::WHO[i];
      const vec3 to = r * sinf(q.yaw) + n * cosf(q.yaw);
      vec3 p = xform(frame(), {q.x, 0, q.z});
      if (!q.how) {  // up on the seat, whatever it belongs to
        float seat = .46f;
        for (int j = P.p0; j < P.p1; j++) {
          const plans::Part &s = plans::PARTS[j];
          vec3 z = size(s) * .5f;
          if (s.turn & 1) std::swap(z.x, z.z);
          if (fabsf(s.c[0] - q.x) > z.x || fabsf(s.c[2] - q.z) > z.z) continue;
          if (s.shape == plans::SH_STOOL) seat = .75f;
          if (const float top = s.c[1] + z.y; s.shape < plans::SH_SOFA && top > .3f && top < .8f) seat = top;
        }
        p.y += seat;
      }
      const int j = life.settle(p, atan2f(to.z, to.x), q.how ? Life::M_STAND : Life::M_SIT, q.how == 2 ? Life::AC_VEND : Life::AC_REST);
      if (j < 0) return;
      Life::Npc &w = life.npc[j];
      if (q.how == 2) w.vendor = w.clerk = true, w.guts = .5f, w.look = roleLook(P.type == plans::RT_DINER || P.type == plans::RT_RESTAURANT ? RL_COOK : RL_CLERK, life.r);
      if (w.look.bag == 2 || w.look.bag == 3) w.look.bag = 0;
      w.guest = true;
      w.nightOwl = P.type == plans::RT_BAR && !w.vendor;
      w.retail = w.vendor && (P.type == plans::RT_SHOP || P.type == plans::RT_PHARMACY || P.type == plans::RT_BAKERY);
      w.lk = gWardrobe.put(w.look);
      folk.push_back(j);
    }
  }
  vec3 entry() const { return xform(frame(), {0, .03f, plans::ALL[plan].d * .5f - .75f}); }
  void clear() {
    if (!on && was.empty()) return;
    restore();
    for (int j : folk)
      if (life.npc[j].on && len(life.npc[j].p - at) < 14 && fabsf(life.npc[j].p.y - at.y) < 2) life.npc[j].on = false;
    folk.clear();
    for (auto &b : debris.b)
      if (b.mesh >= DEB_ROOM) b.on = false;
    for (auto &q : gRoomMesh) q = nullptr;
    for (Thing &t : thing) t.g.free();
    thing.clear();
    rooms.back();
    on = false;
  }

  // ---- what happens to the furniture ----
  void loosen(Thing &t, vec3 v, vec3 hitAt) {
    if (t.gone) return;
    t.gone = true;
    Solid &s = W.sol[t.sol];
    s.y0 = 1e6f, s.ya = s.yb = -1e6f;
    const float k = 8 * t.h.x * t.h.y * t.h.z;
    if (t.phys == plans::PH_SHATTER_GLASS) {
      fx.shards(t.c, v * .4f, 10);
      noiseAt(SX_GLASS, t.c, .4f, 1.5f);
    } else {
      const float m = clampf(k * 90, 1.5f, 40);
      debris.add(DEB_ROOM + (int)(&t - &thing[0]), t.o, quat(), t.c - t.o, t.h, m, v, cross(hitAt - t.c, v) * (1.f / (dot(t.h, t.h) + .15f)) + debris.r.dir() * 1.2f, {1, 1, 1}, -1);
      noiseAt(SX_THUD, t.c, .35f, 1.2f);
    }
    for (Thing &o : thing)  // what stood on it comes down as well
      if (!o.gone && o.c.y - o.h.y > t.c.y + t.h.y - .06f && o.c.y - o.h.y < t.c.y + t.h.y + .06f && fabsf(o.c.x - t.c.x) < t.h.x && fabsf(o.c.z - t.c.z) < t.h.z)
        loosen(o, v * .5f + vec3{0, .6f, 0}, o.c);
  }
  float struck(int sol, vec3 p, vec3 d, float dmg) {  // a bullet meets a solid. How far to where it comes out again, or 0
    if (!on || sol < run.a || sol >= run.a + run.n) return 0;
    for (Thing &t : thing)
      if (t.sol == sol && !t.gone) {
        float far_ = 9;
        const float P[3] = {p.x - t.c.x, p.y - t.c.y, p.z - t.c.z}, D[3] = {d.x, d.y, d.z}, Q[3] = {t.h.x, t.h.y, t.h.z};
        for (int i = 0; i < 3; i++)
          if (fabsf(D[i]) > 1e-4f) far_ = std::min(far_, ((D[i] > 0 ? Q[i] : -Q[i]) - P[i]) / D[i]);
        far_ = std::max(far_, 0.f) + .05f;
        if (t.phys == plans::PH_SHATTER_GLASS) return loosen(t, d * 3, p), far_;
        t.hp -= dmg * (t.phys == plans::PH_WOOD_PENETRABLE ? 1.f : 3.f);
        const bool through = t.phys == plans::PH_WOOD_PENETRABLE;
        if (t.hp <= 0) loosen(t, d * clampf(2 + dmg * 3, 2, 5) + vec3{0, 1.1f, 0}, p);
        else if (through) fx.burst(p, d * 1.5f, 8, 1.4f, {.50f, .35f, .20f}, 1, .010f, Fx::DROP, 9.8f, 1);
        return through ? far_ : 0;
      }
    return 0;
  }
  void blast(vec3 p, float R) {
    for (Thing &t : thing)
      if (const float L = len(t.c - p); !t.gone && L < R) loosen(t, (t.c - p) * ((1 - L / R) * 11 / std::max(.4f, L)) + vec3{0, 2.5f, 0}, p);
  }
  void bump() {  // whoever runs into a chair takes it along
    const float sp = len(flat(hero.v));
    if (sp < 2.6f) return;
    const vec3 f = flat(hero.v) / sp;
    bool tipped = false;
    for (Thing &t : thing) {
      if (t.gone || t.phys != plans::PH_DYNAMIC_TIP || t.c.y - t.h.y > hero.p.y + .5f || t.h.y < .15f) continue;
      const vec3 e = flat(t.c - hero.p);
      if (dot(e, f) > 0 && fabsf(e.x) < t.h.x + .42f && fabsf(e.z) < t.h.z + .42f) {
        loosen(t, f * sp * .75f + vec3{0, 1.f, 0}, t.c + vec3{0, t.h.y * .6f, 0} - f * t.h.x);
        tipped = true;
      }
    }
    if (tipped)
      for (int j : folk) {
        auto &n = life.npc[j];
        if (n.on && n.guest && n.vendor) {
          life.counterTalk(n, Life::Damage);
          break;
        }
      }
  }
  // ---- doors, stairs and the lift ----
  int cur = -1;  // the door he stands at
  int tileOf = -1;
  void leave() {  // back to the street
    const Door d = door;
    clear();
    vec3 q = d.p + d.n * (d.what == 'O' || d.what == 'H' ? 1.5f : .8f);
    q.y = W.ground(q.x, q.z, d.p.y + .6f).y + .05f;
    inter_tp(q, atan2f(d.n.z, d.n.x));
    gInside = -1;
  }
  void go(const Door d, int k) {  // under cover of the dark
    if (k >= (int)lv.size() && on) return toRoof();
    if (!put(d, k)) {
      gDash.hint("Locked", 1.5f);
      if (gInside == ROOM) leave();
      return;
    }
    inter_tp(entry(), atan2f(-n.z, -n.x));
    gInside = ROOM;
    people();
  }
  void toRoof() {
    const float x = at.x, z = at.z;
    const Door d = door;
    const std::vector<float> keep = lv;
    clear();
    lv = keep;
    door = d;
    float y = W.ground(x, z, 2000).y;
    top = Kit::Head();
    float best = 45;  // out of the stair head of this house, if it was built with one
    const int h = host({x, lv.back() + .8f, z});
    const Poly p = h < 0 ? Poly() : Ruin::plan(W.sol[h]);
    for (auto &t : W.tile)
      if (t->state == Tile::LIVE)
        for (const Kit::Head &q : t->heads)
          if (const float L = len(flat(q.p - vec3{x, 0, z})); L < best && q.p.y > lv.back() + 2 && p.size() > 2 && inside(p, {q.p.x, q.p.z}, .1f)) best = L, top = q;
    roofP = best < 45 ? top.p + vec3{0, top.terrace ? .12f : .05f, 0} : vec3{x, y + .05f, z};
    roofed = true;
    inter_tp(roofP, best < 45 ? PI / 2 : atan2f(d.n.z, d.n.x));
    gInside = -1;
    gDash.hint(top.terrace ? "The rooftop bar. The way back down is right here" : "The roof. The stairs back down are right here", 4);
    if (!top.terrace) return;
    const float T = top.p.y + .07f, s = top.x0 + 2.1f, c = top.x1 - 1.55f, b0 = top.z0 + .9f, b1 = std::min(top.z1 - .7f, b0 + 3.2f);
    const struct { vec3 p; float yaw; int how; } K[] = {{{(c + top.x1) * .5f - .05f, T, (b0 + b1) * .5f}, PI, 2}, {{s - .45f, T + .46f, top.z1 - .8f}, -PI / 2, 0}, {{s + .4f, T + .46f, top.z1 - .8f}, -PI / 2, 0},
                                                      {{s + .3f, T + .46f, top.z1 - 3.4f}, PI / 2, 0}, {{c - .72f, T + .75f, b0 + .4f}, 0, 0}, {{c - 1.1f, T, b1 + .1f}, -.4f, 1}, {{top.x0 + .6f, T, top.z0 + 1.5f}, PI, 1}};
    for (auto &q : K) guest(q.p, q.yaw, q.how, guests);
  }
  static void guest(vec3 p, float yaw, int how, std::vector<int> &list) {  // how: 0 sits, 1 stands, 2 sells
    const int j = life.settle(p, yaw, how ? Life::M_STAND : Life::M_SIT, how == 2 ? Life::AC_VEND : Life::AC_REST);
    if (j < 0) return;
    Life::Npc &w = life.npc[j];
    if (how == 2) w.vendor = w.clerk = true, w.look = roleLook(RL_CLERK, life.r);
    w.guest = true, w.t = 1e6f, w.lk = gWardrobe.put(w.look);
    w.nightOwl = !w.vendor;  // guests at the rooftop bar
    list.push_back(j);
  }
  void offRoof() {
    for (int j : guests)
      if (life.npc[j].on && life.npc[j].guest && len(life.npc[j].p - top.p) < 25) life.npc[j].on = false;
    guests.clear();
    roofed = false;
  }
  static void inter_tp(vec3 to, float yaw) {
    player.toFoot(to, yaw);
    hero.yaw = yaw;
    cam.init = false;
    mcam.yaw = yaw, mcam.pitch = 0, mcam.init = true;
    snd.play(SX_DOOR, .6f);
  }
  void ask() {  // which floor?
    gShopMenu = gLift.up = true;
    gLift.n = (int)lv.size() + 1;
    gLift.at = gLift.sel = floor;
    gLift.name = name(door);
  }
  bool keys(const Input &in) {
    if (!gLift.up) return false;
    static_assert(K_COUNT == 44);
    const auto choice = bloodCall<grid_lift_keys>(gLift.sel, floor, gLift.n, in.hit, K_COUNT);
    gLift.sel = choice.selected;
    if (choice.close) gShopMenu = gLift.up = false;
    if (choice.travel) {
      const int k = gLift.sel;
      snd.play(SX_CHECKPOINT, .25f);
      places.dip([this, k] {
        if (!lifted() || !board(k)) arrive(k);
      });
    }
    return true;
  }
  void arrive(int k) {
    ride.to = -9;
    if (k < 0 || (k == 0 && door.what == 'L')) leave();
    else go(door, k);
  }
  // The cab is a room like the others, set up on one of the floors for as long as the ride lasts.
  bool board(int k) {
    const int from = floor;
    const auto route = bloodCall<grid_lift_route>(from, k, (int)lv.size());
    if (!route.valid) return false;
    for (want = 0; want < plans::N && plans::ALL[want].type != plans::RT_LIFT;) want++;
    const bool ok = want < plans::N && (put(door, route.target) || put(door, route.fallback));
    want = -1;
    if (!ok) return false;
    inter_tp(at + vec3{0, .03f, 0}, atan2f(n.z, n.x));
    gInside = ROOM;
    ride.from = from, ride.to = k, ride.t = 0, ride.dur = route.duration, ride.open = 1, ride.rang = false;
    return true;
  }
  void rideOn(const gridlock_HallPlan &a) {
    ride.t = a.elapsed;
    ride.open = a.opening;
    if (a.shutter) snd.play(SX_SHUTTER, .16f, 0, 1.5f);
    if (a.start) {
      snd.play(a.long_trip ? SX_LIFT_LONG : SX_LIFT, .30f);
      rumble(.30f, .05f, .22f);
      player.shake = std::max(player.shake, .07f);
    }
    if (a.stop) {
      snd.play(SX_CHECKPOINT, .35f);
      rumble(.22f, .25f, .16f);
      player.shake = std::max(player.shake, .05f);
    }
    if (a.arrive) {
      ride.rang = true;
      places.dip([this] { arrive(ride.to); });
    }
  }
  void step() {
    hotel();
    if (gInside != ROOM) {
      if (on) clear();
      street();
      return;
    }
    const auto point = [](vec3 p) -> gridlock_MapPosition { return {p.x, p.y, p.z}; };
    const float distance = len(hero.p - at);
    const bool active = on && plan >= 0 && plan < plans::N;
    const bool fading = places.dipT > .47f && places.dipT < .52f;
    const bool ready = !active || distance > 30 || !fading || rooms.ready(at);
    const vec3 out_ = active && !riding() ? xform(frame(), {0, .05f, plans::ALL[plan].d * .5f - .55f}) : vec3{};
    const gridlock_HallVisit visit{point(hero.p), point(out_), point(lift), floor, (int)lv.size(), hero.mode,
                                   DT, distance, places.dipT, dark, ride.t, ride.dur, ride.open,
                                   active, ready, riding(), ride.rang, gKeys.act};
    const auto action = bloodCall<grid_interior_hall>(&visit);
    if (action.reset) {
      clear();
      gInside = -1, gShopMenu = gLift.up = false, ride.to = -9;
      return;
    }
    places.dipT = action.fade;
    dark = action.dark;
    for (const Event &e : gEvents.last)
      if (e.type == EV_EXPLODE) blast(e.p, 7);
    if (riding()) return rideOn(action);
    bump();
    beacons.add(out_, .55f, 0x8a7a40, false);
    if (action.show_lift) beacons.add(lift + vec3{0, .05f, 0}, .55f, OPEN_COL, false);
    if (action.exit_hint) gDash.hint(floor ? lifted() ? "E: to the lift" : "E: to the stairs" : "E: back to the street", .2f);
    if (action.lift_hint) gDash.hint(fmt(lifted() ? "E: the lift (%d floors)" : "E: the stairs (%d floors)", (int)lv.size()), .2f);
    if (action.panel || action.leave) gKeys.act = false;
    if (action.panel) ask();
    if (action.leave) places.dip([this] { leave(); });
  }
  float dark = 0;
  // The hall of the Hotel Alderman: its people, its lift, and somebody who tidies up once nobody is looking.
  std::vector<int> crew;
  void hotel() {
    const vec3 mid = Hotel::mid();
    const float L = len(flat(hero.p - mid));
    if (L > 95 && !crew.empty()) {
      for (int j : crew)
        if (life.npc[j].on && life.npc[j].guest && len(life.npc[j].p - mid) < 25) life.npc[j].on = false;
      crew.clear();
    }
    if (L > 80)
      for (const auto &t : W.tile)
        if (t->state == Tile::LIVE && mid.x > t->x0 && mid.x < t->x1 && mid.z > t->z0 && mid.z < t->z1)
          for (int i = t->prop0; i < t->prop0 + t->nprop; i++)
            if (W.props[i].kind >= PR_HSOFA && W.props[i].broken && gTime > W.props[i].brokenAt + 5) W.mendProp(i);
    if (L < 70 && crew.empty()) {
      static const struct { float x, z, yaw; int how; } K[] = {{61.5f, 16.6f, 0, 2}, {61.5f, 19.4f, 0, 1}, {64.6f, 18.4f, PI, 1}, {65.9f, 31.65f, -PI / 2, 0}, {69.6f, 31.65f, -PI / 2, 0}, {71.3f, 30.3f, PI, 0},
                                                               {62.9f, 36.25f, PI / 2, 0}, {68.1f, 41.15f, -PI / 2, 0}, {66.5f, 14.2f, PI / 2, 1}, {67, 42.2f, -PI / 2, 1}};
      for (auto &q : K) {
        const int j = life.settle({q.x, Hotel::Y + (q.how ? 0 : .46f), q.z}, q.yaw, q.how ? Life::M_STAND : Life::M_SIT, q.how == 2 ? Life::AC_VEND : Life::AC_REST);
        if (j < 0) break;
        Life::Npc &w = life.npc[j];
        if (q.how == 2) w.vendor = w.clerk = true, w.look = roleLook(RL_CLERK, life.r);
        w.guest = true, w.t = 1e6f, w.lk = gWardrobe.put(w.look);
        crew.push_back(j);
      }
    }
    if (gInside >= 0 || L > 40 || hero.mode != PM_FOOT || places.dipT >= 0) return;
    const vec3 p = Hotel::lift() + vec3{0, .02f, -.75f};
    beacons.add(p, .55f, OPEN_COL, false);
    if (!near2(p, hero.p, 1.1f, 1.5f)) return;
    gDash.hint("E: choose a floor", .2f);
    if (!gKeys.act) return;
    gKeys.act = false;
    door = {Hotel::lift(), {0, 0, -1}, 'L', .35f, .6f, .6f, -1, 4711};
    storeys(door);
    floor = 0;
    ask();
  }
  void street() {
    if (hero.mode != PM_FOOT || places.dipT >= 0) return;
    if (roofed) {
      if (len(hero.p - roofP) > 90) offRoof();
      else {
        beacons.add(roofP + vec3{0, .03f, 0}, .6f, OPEN_COL, false);
        if (near2(roofP, hero.p, 1.2f, 1.5f)) {
          gDash.hint("E: back inside", .2f);
          if (gKeys.act) {
            gKeys.act = false;
            places.dip([this] {
              offRoof(), floor = (int)lv.size();
              if (!lifted() || !board(floor - 1)) arrive((int)lv.size() - 1);
            });
            return;
          }
        }
      }
    }
    const Door *best = nullptr;
    float bd = 1.75f;
    for (auto &t : W.tile) {
      if (t->state != Tile::LIVE || t->doors.empty() || t->dist(hero.p) > 14) continue;
      for (const Door &d : t->doors) {
        const vec3 e = d.p + d.n * (d.what == 'O' || d.what == 'H' ? 1.1f : .45f);
        const float L = len(flat(e - hero.p));
        if (L > 12 || fabsf(d.p.y - hero.p.y) > 1.6f) continue;
        beacons.add(e + vec3{0, .04f, 0}, .5f, OPEN_COL, false);
        if (L < bd) bd = L, best = &d;
      }
    }
    if (!best) return;
    gDash.hint("E: into " + name(*best), .2f);
    if (!gKeys.act) return;
    gKeys.act = false;
    const Door d = *best;
    places.dip([this, d] { go(d, 0); });
  }
  void draw(MB &b) const {
    if (!on) return;
    if (riding()) {  // the doors, and the number of the floor above them
      const mat4 keep = b.X;
      const Finish st = b.st;
      b.X = frame();
      const float D = plans::ALL[plan].d * .5f, s = ride.open * .52f;
      for (float q : {-1.f, 1.f}) {
        b.st = S(0xc0c4c6, M_METAL, .28f, 0, .85f);
        b.bbox({std::min(q * s, q * (s + .6f)), .01f, D - .018f}, {std::max(q * s, q * (s + .6f)), 2.18f, D - .004f}, 0);
        b.st = S(0x2a2c2e, M_METAL, .5f);
        b.bbox({q * s - .006f, .01f, D - .02f}, {q * s + .006f, 2.18f, D - .004f}, 0);
      }
      b.st = S(0x101214, M_PLAIN, .3f);
      b.bbox({-.24f, 2.22f, D - .10f}, {.24f, 2.46f, D - .07f}, 0);
      const int last = (int)lv.size(), f = (int)roundf(lerp((float)ride.from, (float)std::max(ride.to, 0), smooth(1.f, 1.f + ride.dur, ride.t)));
      static const uint8_t seg[] = {0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f, 0x38, 0x50};  // 0..9, L, r
      const int two[2] = {f <= 0 || f >= last || f + 1 < 10 ? -1 : (f + 1) / 10, f <= 0 ? 10 : f >= last ? 11 : (f + 1) % 10};
      b.st = S(0xff5a20, M_GLOW, .5f, .6f);
      for (int k = 0; k < 2; k++) {
        if (two[k] < 0) continue;
        const float cx = k ? -.06f : .06f, y = 2.34f, w = .036f, h = .040f, z = D - .104f;  // read from inside, so left is +x
        const vec3 at_[7] = {{0, 2 * h, 0}, {-w, h, 1}, {-w, -h, 1}, {0, -2 * h, 0}, {w, -h, 1}, {w, h, 1}, {0, 0, 0}};
        for (int i = 0; i < 7; i++)
          if (seg[two[k]] >> i & 1) b.box({cx + at_[i].x, y + at_[i].y, z}, {at_[i].z > 0 ? .006f : w - .008f, at_[i].z > 0 ? h - .008f : .006f, .003f}, 0);
      }
      b.X = keep, b.st = st;
    }
    R.inst(&mesh, mat4());
    if (glass.n) R.inst(&glass, mat4());
    for (const Thing &t : thing)
      if (!t.gone) R.inst(&t.g, mTrans(t.o));
  }
};
static Indoors indoors;
inline Indoors &Indoors::indoors_() { return indoors; }
