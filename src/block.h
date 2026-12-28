// The houses of the small map. Every wall, window, door, floor and roof is made of single pieces that hold on to their neighbours. A blast frees the pieces it
// can break, from where it goes off and past whatever stands in between; then it is worked out anew what the rest still stands on, and what stands on
// nothing comes down piece by piece. Loose pieces are bodies of their own and heap up (rubble.h). shortcut: not part of Snap, a replay shows the houses as they are now.
#include "block_cottage.h"
struct BlockTown {
  enum Kind : uint8_t { BRICK, WINDOW, DOOR, INNER, FLOOR, ROOF };
  struct Piece {
    Kind k;
    uint8_t part, w, h;  // part: wall, or 5 + floor
    float soot = 0;
    int16_t i, j;
    bool gone = false, open = false;  // open: the glass is out
    float hp = 1, due = 0;            // due: when it lets go, 0 never
    vec3 kick{0, 0, 0};
  };
  struct Home {
    std::vector<Piece> p;
    gridlock_BlockLayer layers[Hamlet::WALLS + 4]{};
    std::vector<int32_t> cells;  // piece index by layer and cell, -1 at an opening
    int rows = 0, fa = 0, fb = 0;
    int sol0 = -1;
    bool stale[Hamlet::WALLS + 4] = {}, unfit = true, shaken = false;
    GpuMesh g[Hamlet::WALLS + 4];
    int hurt = 0;
  } home[Hamlet::HOUSES];
  struct Bit {
    bool on = false, still = false;
    uint8_t shape = 0;
    float t = 0, rest = 0, m = 1;
    vec3 c, v, w, h, col;
    quat q;
  };
  static constexpr int BITS = 4000, SOUND_BOARD = 14, PIANO_BENCH = 15, SHAPES = 16;
  std::vector<Bit> bit = std::vector<Bit>(BITS);
  int next = 0, live = 0, dustLeft = 0;
  GpuMesh shape[SHAPES];
  struct Thing {  // a piece of furniture. It goes down with its floor and to bits in a blast
    bool on = false;
    int mesh = 0;
    int16_t lot = -1; // owner stays known even after a hook breaks
    vec3 p, v, col;
    float yaw = 0, hp = 1;
    int16_t home = -1, part = 0, i = 0, j = 0;  // the piece of wall it hangs on
    int lamp = 0;                               // burns after dark: 1 over a table, 2 in a shop, 3 on a stand
  };
  static const int GOODS = 68, PENDANT = 66, PENDANT_ON = 67, FIREWOOD = 65, STUMP = 61, OLDBENCH = 62, BROKEN = 63, STONES = 64, TUBS = 59, HOTDOG = 60, BARRIER = 54, SCOOTER = 55, BIKES = 56, MIXER = 57, BRICKS = 58, SCAFF = 52, GENSET = 53, TARP = 51, LUMBER = 50, GAS = 46, PORCH = 47, PICKET = 48, AERIAL = 49, RUG = 42, LINE = 43, VEG = 44, WORKS = 45, ROLLS = 33, RACK = 34, DUMMY = 35, CASE = 36, JUKE = 37, VEND = 38, TOOLS = 39, DOUSER = 40, PAPERS = 41, AWNING = 16, BOARD = 17, GOOSE = 20, FLOWERS = 21, COOLER = 23, PIPE = 24, SHOE = 25, ESCAPE = 26, FLIGHT = 27, CANOPY = 28, ROBE = 29, WASHER = 30, PIANO = 31, TANK = 32, GRILL = 14, SWING = 15, STAIR = 3, TELLY = 4, TILL = 5, BIKE = 6, BED = 7, BOOKS = 8, CHEST = 9, FRIDGE = 10, LAMP = 11, BASIN = 12, STACK = 13;
  static constexpr float RUN = 3.12f;  // length of a flight of stairs
  static int stairRow(const Hamlet::House &h) { return h.front ? 1 : (h.nz + 1) / 4 + 1; }  // the hole in the floor above begins at this row and is three long
  std::vector<Thing> thing;
  GpuMesh good[GOODS], detail[Cottage::Count], cottageFloor;
  bool floorDirty=true;
  static vec3 goodHalf(int k) {
    static const vec3 SHOP[13] = {{.25f, 1.05f, 1.2f}, {.31f, .78f, .75f}, {.25f, .78f, .3f}, {.27f, .52f, .89f}, {.32f, .75f, .42f}, {.40f, .92f, .47f}, {.10f, .95f, .8f}, {.1f, .6f, .1f}, {.25f, .3f, .45f}, {.7f, .01f, 1.f}, {.4f, .95f, 2.f}, {.5f, .5f, 1.f}, {.5f, .55f, 1.17f}};
    if (k == STUMP) return {.45f, .25f, .45f};
    if (k == OLDBENCH) return {.9f, .42f, .3f};
    if (k == BROKEN) return {1.2f, .5f, .12f};
    if (k == PENDANT) return {.19f, .3f, .19f};
    if (k == FIREWOOD) return {.22f, .45f, .8f};
    if (k == STONES) return {.59f, .3f, .3f};
    if (k == GAS) return {1.1f, 1.f, .5f};
    if (k == SCAFF) return {1.24f, 2.f, .45f};
    if (k == GENSET) return {.34f, .25f, .24f};
    if (k == TUBS) return {1.2f, .48f, .3f};
    if (k == HOTDOG) return {.96f, .6f, .46f};
    if (k == BARRIER) return {1.6f, .62f, .9f};
    if (k == SCOOTER) return {.87f, .54f, .32f};
    if (k == BIKES) return {1.1f, .45f, .36f};
    if (k == MIXER) return {.6f, .65f, .45f};
    if (k == BRICKS) return {.6f, .5f, .5f};
    if (k == TARP) return {2.3f, .67f, .9f};
    if (k == LUMBER) return {1.8f, .475f, .6f};
    if (k == PORCH) return {.85f, 1.45f, 2.f};
    if (k == PICKET) return {.05f, .5f, 1.2f};
    if (k == AERIAL) return {.6f, .9f, .6f};
    if (k >= ROLLS) return SHOP[k - ROLLS];
    return k == 0 ? vec3{.31f, 1.05f, 1.35f} : k == 1 ? vec3{.75f, .45f, .85f} : k == 2 ? vec3{.37f, 1.05f, 1.2f} : k == TELLY ? vec3{.24f, .60f, .60f} : k == TILL ? vec3{.35f, .52f, 1.3f} : k == BIKE ? vec3{.86f, .5f, .22f} : k == BED ? vec3{1.f, .4f, .8f} : k == BOOKS ? vec3{.17f, 1.f, .6f} : k == CHEST ? vec3{.24f, .5f, .55f} : k == FRIDGE ? vec3{.35f, .87f, .36f} : k == LAMP ? vec3{.2f, .8f, .2f} : k == BASIN ? vec3{.25f, .9f, .3f} : k == STACK ? vec3{.45f, 1.1f, .35f} : k == GRILL ? vec3{.7f, .45f, .6f} : k == SWING ? vec3{.3f, 1.05f, 1.25f} : k == AWNING || k == CANOPY ? vec3{.5f, .2f, 1.6f} : k >= BOARD && k < GOOSE ? vec3{.05f, .2f, 1.5f} : k == GOOSE || k == COOLER ? vec3{.2f, .1f, .2f} : k == FLOWERS || k == FLOWERS + 1 ? vec3{.12f, .1f, .4f} : k == PIPE || k == SHOE ? vec3{.05f, 1.3f, .05f} : k == ROBE ? vec3{.3f, 1.f, .65f} : k == WASHER ? vec3{.3f, .45f, .3f} : k == PIANO ? vec3{.35f, .6f, .72f} : k == TANK ? vec3{1.1f, 2.2f, 1.1f} : k >= ESCAPE ? vec3{.5f, .5f, 1.4f} : vec3{.5f, 1.3f, 1.5f}; }
  static constexpr float CLEAN = .44f;  // parameter of M_PLAIN: indoors, no dirt of the street on it
  bool paths = false;  // our pavements are part of the walking net
  Rng r{4177};

  // ---- plan ----
  static int cols(const Hamlet::House &h, int part) { return part == 0 || part == 1 || part == 4 ? h.nx : h.nz; }
  static float deep(int part) { return part == 4 ? .12f : Hamlet::T; }
  // Point of a wall: a along it, y up, d from its outer face inwards.
  static vec3 on(const Hamlet::House &h, int part, float a, float y, float d) {
    const float W_ = h.nx * Hamlet::U, D = h.nz * Hamlet::U;
    return part == 0 ? vec3{a, y, d} : part == 1 ? vec3{a, y, D - d} : part == 2 ? vec3{d, y, a} : part == 3 ? vec3{W_ - d, y, a} : vec3{a, y, D * .5f - .06f + d};
  }
  static vec3 outward(int part) { return part == 0 || part == 4 ? vec3{0, 0, -1} : part == 1 ? vec3{0, 0, 1} : part == 2 ? vec3{-1, 0, 0} : vec3{1, 0, 0}; }
  static vec3 along(int part) { return part == 0 || part == 1 || part == 4 ? vec3{1, 0, 0} : vec3{0, 0, 1}; }
  static constexpr float FU = .902f, FT = .22f;  // a piece of floor: side and depth
  static float level(int part) { return (part - Hamlet::WALLS + 1) * Hamlet::ST * Hamlet::V; }
  // The gable roof of a house of boards, over its flat top floor: each piece of that floor carries the slope above it.
  static constexpr float PITCH = .46f, EAVE = .40f, VERGE = .24f;
  static bool gable(const Hamlet::House &h, int part) { return h.skin == 2 && part == Hamlet::WALLS + h.n - 1; }
  static float slope(const Hamlet::House &h, float z) { return 2 * Hamlet::V + .09f + PITCH * std::min(z, h.nz * Hamlet::U - z); }  // above the top floor
  vec3 mid(int n, const Piece &q) const {
    const Hamlet::House &h = Hamlet::HOUSE[n];
    const vec3 o = Hamlet::origin(h);
    if (gable(h, q.part)) return o + vec3{std::min((q.i + .5f) * FU, h.nx * Hamlet::U), level(q.part) + .5f * slope(h, (q.j + .5f) * FU), std::min((q.j + .5f) * FU, h.nz * Hamlet::U)};
    if (q.part >= Hamlet::WALLS) return o + vec3{std::min((q.i + .5f) * FU, h.nx * Hamlet::U), level(q.part) - FT * .5f, std::min((q.j + .5f) * FU, h.nz * Hamlet::U)};
    return o + vec3{0,0,gSmallBlock && q.part==0 && q.i>=12 ? -1.62f : 0.f} + on(h, q.part, (q.i + q.w * .5f) * Hamlet::U, (q.j + q.h * .5f) * Hamlet::V, deep(q.part) * .5f);
  }
  static vec3 half(const Piece &q) {
    if (q.part >= Hamlet::WALLS) return {FU * .5f, FT * .5f, FU * .5f};
    const vec3 a = along(q.part), o = outward(q.part);
    return a * (q.w * Hamlet::U * .5f) + vec3{0, q.h * Hamlet::V * .5f, 0} + vec3{fabsf(o.x), 0, fabsf(o.z)} * (deep(q.part) * .5f);
  }
  int cell(const Home &a, const Hamlet::House &h, int part, int i, int j) const {
    const int n = part < Hamlet::WALLS ? cols(h, part) : a.fa, m = part < Hamlet::WALLS ? a.rows : a.fb;
    return i < 0 || j < 0 || i >= n || j >= m ? -1 : a.cells[a.layers[part].start + j * n + i];
  }
  bool solidAt(const Home &a, const Hamlet::House &h, int part, int i, int j) const {
    const int k = cell(a, h, part, i, j);
    return k >= 0 && !a.p[k].gone;
  }

  static_assert(BRICK == 0 && WINDOW == 1 && DOOR == 2 && INNER == 3 && FLOOR == 4 && ROOF == 5);
  static_assert(Hamlet::WALLS == 5 && Hamlet::ST == 9);
  void plan(int n) {
    const Hamlet::House &h = Hamlet::HOUSE[n];
    Home &a = home[n];
    const gridlock_BlockHouse house{h.nx, h.nz, h.n, h.front, h.shop, gSmallBlock.load()};
    const int parts = Hamlet::WALLS + h.n;
    a.rows = h.n * Hamlet::ST + 2, a.fa = (h.nx + 1) / 2, a.fb = (h.nz + 1) / 2;
    a.cells.resize((3 * h.nx + 2 * h.nz) * a.rows + a.fa * a.fb * h.n);
    std::vector<gridlock_BlockPiece> pieces(a.cells.size());
    const int count = bloodCall<grid_block_plan>(&house, uint32_t(300 + n), a.layers, parts,
        a.cells.data(), a.cells.size(), pieces.data(), pieces.size());
    if (count < 0 || size_t(count) > pieces.size()) std::abort();
    a.p.clear();
    a.p.reserve(count);
    for (int k = 0; k < count; ++k) {
      const auto &p = pieces[k];
      Piece e;
      e.k = Kind(p.kind), e.part = uint8_t(p.part), e.i = int16_t(p.x), e.j = int16_t(p.y);
      e.w = uint8_t(p.w), e.h = uint8_t(p.h), e.hp = p.hp;
      a.p.push_back(e);
    }
    a.hurt = 0, a.shaken = false, a.unfit = true;
    std::fill_n(a.stale, parts, true);
  }

  static std::vector<gridlock_BlockPiece> blockParts(const Home &a) {
    std::vector<gridlock_BlockPiece> pieces;
    pieces.reserve(a.p.size());
    for (const Piece &p : a.p)
      pieces.push_back({p.k, p.part, p.i, p.j, p.w, p.h, p.hp, p.due, p.kick.x, p.kick.y, p.kick.z, p.gone, p.open});
    return pieces;
  }

  // Blood propagates support, then schedules all failures in the original RNG order.
  int settle(int n) {
    Home &a = home[n];
    auto pieces = blockParts(a);
    gridlock_Rng state{r.s};
    const int fell = bloodCall<grid_block_settle>(a.layers, Hamlet::WALLS + Hamlet::HOUSE[n].n,
        a.cells.data(), a.cells.size(), pieces.data(), pieces.size(), gTime, &state);
    if (fell < 0 || size_t(fell) > pieces.size()) std::abort();
    r.s = state.s;
    if (fell) for (size_t k = 0; k < pieces.size(); ++k) {
      const auto &p = pieces[k];
      a.p[k].due = p.due;
      a.p[k].kick = {p.kick_x, p.kick_y, p.kick_z};
    }
    return fell;
  }

  // ---- loose pieces ----
  void loose(int sh, vec3 c, quat q, vec3 h, float m, vec3 v, vec3 w, vec3 col) {
    int k = next;
    for (int i = 0; i < 40 && bit[k].on && !(bit[k].still && len(bit[k].h) < .16f); i++) k = (k + 1) % BITS;  // small things that lie still make room first
    next = (k + 1) % BITS;
    Bit b;
    b.on = true, b.shape = (uint8_t)sh, b.c = c, b.q = q, b.h = h, b.m = m, b.v = v, b.w = w, b.col = col;
    bit[k] = b;
    const vec3 fit = h * .92f;  // it has to come out of the gap it leaves
    rubbleBit(k, &c.x, &q.x, &fit.x, m, &v.x, &w.x);
  }
  void dust(vec3 p, vec3 v, float size, vec3 col = {.60f, .54f, .47f}) {
    if (dustLeft <= 0) return;
    dustLeft--;
    fx.burst(p, v, 2, 1.1f, col, .42f, size, Fx::VAPOUR, .22f, 2.6f);
  }
  struct Puff { vec3 p, v; float r, k, t; };
  std::vector<Puff> puff;  // what a falling wall leaves hanging in the air
  void cloud(vec3 p, float size) {
    for (Puff &q : puff)
      if (len(q.p - p) < q.r * .6f && q.t < 1.5f) { q.k = std::min(1.1f, q.k + .25f), q.r += size * .15f; return; }
    if (puff.size() >= 8) puff.erase(puff.begin());
    puff.push_back({p, {r.r(-.25f, .5f), .35f, r.r(-.3f, .3f)}, size, .75f, 0});
  }
  void drift(float dt) {
    R.dust.clear();
    for (size_t i = 0; i < puff.size();) {
      Puff &q = puff[i];
      q.t += dt, q.p += q.v * dt, q.r += (2.2f * expf(-q.t * .9f) + .10f) * dt, q.v.y *= 1 - .3f * dt;
      const float k = q.k * smooth(0, .35f, q.t) * expf(-q.t * .16f);
      if (q.t > 1 && k < .015f) { puff.erase(puff.begin() + i); continue; }
      R.dust.push_back({{q.p.x, q.p.y, q.p.z, q.r}, {k, q.t, 0, 0}}), i++;
    }
  }
  void spawnBit(vec3 centre,const mesh_CottageBit &b) {
    if (unsigned(b.shape)>=SHAPES || !(b.mass>0)) std::abort();
    quat q=qaxis({0,1,0},b.yaw);
    if (b.roll) q=qmul(q,qaxis({0,0,1},b.roll));
    if (b.pitch) q=qmul(q,qaxis({1,0,0},b.pitch));
    loose(b.shape,centre+Cottage::host(b.offset),q,Cottage::host(b.half),b.mass,
          Cottage::host(b.kick),Cottage::host(b.spin),rgb(b.tint));
  }
  template<size_t N> bool spawnBurst(vec3 c,vec3 v,gridlock_Rng state,const mesh_CottageBurst &a,const mesh_CottageBit (&bits)[N],int sound=SX_CRASH) {
    if (size_t(a.count)>N) std::abort();
    r.s=state.s;
    for (int i=0;i<a.count;i++) spawnBit(c,bits[i]);
    if (a.volume>0) noiseAt(sound,c,a.volume,a.rate);
    if (a.dust>0) dust(c+vec3{0,a.dust_y,0},v*a.drift,a.dust,Cottage::host(a.powder));
    return a.count>0;
  }
  void release(int n, int k, vec3 v) {
    Home &a = home[n];
    Piece &q = a.p[k];
    if (q.gone) return;
    q.gone = true, q.due = 0;
    rubbleGone(n, k);
    if (q.part < Hamlet::WALLS && len(v) < 2) v += outward(q.part) * r.r(-.5f, 1.8f) + along(q.part) * r.r(-.4f, .4f);  // what loses its hold leans over, it does not stay stacked
    a.unfit = a.shaken = true, a.hurt++;
    a.stale[q.part] = true;
    const Hamlet::House &h = Hamlet::HOUSE[n];
    const vec3 c = mid(n, q), e = half(q), col = rgb(h.brick), pl = rgb(h.plaster);
    const quat turn = q.part < Hamlet::WALLS && along(q.part).x < .5f ? qaxis({0, 1, 0}, PI * .5f) : quat();
    auto spin = [&](float k) { return r.dir() * (k * (1.2f + .5f * len(v))); };
    auto part = [&](float s) { return v * r.r(.75f, 1.2f) + r.dir() * (s * (.4f + .16f * len(v))); };
    if (n==Cottage::HOUSE && q.k!=DOOR) {
      if (q.k==WINDOW && !q.open) glass(n,q,v);
      mesh_CottageBit bits[6];
      gridlock_Rng state{r.s};
      const auto vel=Cottage::vec(v);
      const auto a=bloodCall<grid_cottage_release>(int(q.k),int(q.part),q.w*Hamlet::U,e.y,h.paint,h.plaster,
          uint32_t(k+991*n),&vel,&state,bits,std::size(bits));
      if (!spawnBurst(c,v,state,a,bits)) std::abort();
      return;
    }
    switch (q.k) {
      case BRICK: {
        const float hard = len(v);
        if (hard < 5 || r.chance(.4f)) loose(r.i(4), c, turn, {.22f, .15f, .11f}, 34, part(1), spin(.8f), col);
        else
          for (int i = 0; i < 4; i++) loose(4 + r.i(2), c + r.dir() * e * .7f, turn, i ? vec3{.105f, .034f, .05f} : vec3{.12f, .08f, .09f}, i ? 3.f : 14.f, part(1.6f), spin(1.6f), col);
        if (r.chance(.5f)) loose(6, c - outward(q.part) * .1f, turn, {r.r(.08f, .2f), .014f, r.r(.08f, .15f)}, 2, part(1.2f), spin(1.2f), pl);
        if (r.chance(.35f)) dust(c, v * .16f, r.r(.5f, .9f));
      } break;
      case INNER:
        loose(6, c, turn, {.21f, .02f, .14f}, 6, part(1), spin(1), pl), loose(7, c, turn, {.21f, .045f, .03f}, 3, part(1), spin(1), {.62f, .47f, .30f});
        if (r.chance(.3f)) dust(c, v * .14f, .6f, {.74f, .72f, .68f});
        break;
      case WINDOW:
        if (!q.open) glass(n, q, v);
        for (int i = 0; i < 4 + q.w; i++) loose(8, c + r.dir() * e * .8f, turn, {i & 1 ? e.y * r.r(.5f, .9f) : r.r(.25f, .45f), .03f, .035f}, 3, part(1.4f), spin(1.4f), {.78f, .75f, .68f});
        break;
      case DOOR:
        for (Leaf &l : leaf)
          if (l.on && l.home == n && l.k == (int)(&q - home[n].p.data())) {
            const vec3 push = v * 26.f;
            rubbleUnhinge(l.slot()), rubbleTap(l.slot(), &l.c.x, &push.x);
            if (len(v) > 7) planks(l, v);
          }
        break;
      case FLOOR:
      case ROOF:
        for (int i = 0; i < 3; i++) loose(7, c + vec3{0, .08f, (i - 1) * .3f}, turn, {.44f, .014f, .14f}, 5, part(.9f), spin(.7f), q.k == ROOF ? vec3{.16f, .15f, .15f} : vec3{.46f, .31f, .19f});
        for (int i = 0; i < 2; i++) loose(9, c + vec3{0, -.04f, (i - .5f) * .45f}, turn, {.44f, .09f, .025f}, 11, part(.8f), spin(.6f), {.60f, .45f, .28f});
        loose(6, c - vec3{0, .1f, 0}, turn, {.3f, .014f, .25f}, 5, part(1), spin(1), pl);
        if (r.chance(.6f)) dust(c, v * .12f, r.r(.7f, 1.2f), {.70f, .66f, .60f});
    }
  }
  // ---- doors: a leaf on a hinge that swings, is shot to splinters and comes off ----
  static constexpr float LEAFW = .39f, LEAFH = 1.02f;  // half of it
  struct Leaf {
    bool on = true, torn = false;  // torn: only the lower half is left
    bool gate = false;             // of iron, in a fence: home and k are -1
    int home, k, at;               // at: its number
    float hp = 1;
    vec3 c, v, w, tint;
    quat q;
    std::vector<vec3> hole;        // where rounds went through, from its middle
    int slot() const { return BITS + at; }
    vec3 half() const { return gate ? vec3{.5f, .575f, .02f} : vec3{LEAFW, LEAFH, .024f}; }
  };
  std::vector<Leaf> leaf;
  GpuMesh cabinLeaf, leafMesh, tornMesh, gateMesh;
  void hang(int n, int k) {
    const Piece &q = home[n].p[k];
    const vec3 al = along(q.part), o = outward(q.part), U_{0, 1, 0}, at = mid(n, q) - al * (q.w * Hamlet::U * .5f - .06f) - vec3{0, q.h * Hamlet::V * .5f - .02f, 0};
    const int way = dot(cross(U_, al), -o) > 0 ? 1 : -1;  // it opens inwards
    Rng g(n * 17 + k);
    const float open = gSmallBlock ? 0.f : (g.chance(.45f) ? g.r(1.1f, 1.5f) : g.r(0, .12f)) * way;
    static const vec3 TINT[4] = {{1, 1, 1}, {4.2f, .42f, .5f}, {1.7f, .9f, 2.2f}, {3.4f, 1.2f, .9f}};
    Leaf l;
    l.home = n, l.k = k, l.at = (int)leaf.size(), l.tint = gSmallBlock ? vec3{1,1,1} : TINT[g.i(4)];
    l.q = qaxis(U_, atan2f(-al.z, al.x) + open), l.c = at + qrot(l.q, {LEAFW, LEAFH, 0});
    const vec3 h{LEAFW, LEAFH - .02f, .024f}, zero{0, 0, 0}, now = qrot(l.q, {1, 0, 0});
    rubbleBit(l.slot(), &l.c.x, &l.q.x, &h.x, 26, &zero.x, &zero.x);
    rubbleHinge(l.slot(), &at.x, &al.x, &now.x, way);
    leaf.push_back(l);
  }
  void hangGate(vec3 at, float open) {  // the hinge at the foot, the gate along x
    const vec3 along_{1, 0, 0}, h{.5f, .555f, .02f}, zero{0, 0, 0};
    Leaf l;
    l.gate = true, l.home = l.k = -1, l.at = (int)leaf.size(), l.tint = {1, 1, 1};
    l.q = qaxis({0, 1, 0}, open), l.c = at + qrot(l.q, {.5f, .615f, 0});
    const vec3 now = qrot(l.q, along_);
    rubbleBit(l.slot(), &l.c.x, &l.q.x, &h.x, 24, &zero.x, &zero.x);
    rubbleHinge(l.slot(), &at.x, &along_.x, &now.x, 1);
    leaf.push_back(l);
  }
  void planks(Leaf &l, vec3 v) {  // what a blast makes of it
    l.on = false, rubbleDrop(l.slot());
    for (int i = 0; i < 5; i++) loose(i < 3 ? 7 : 9, l.c + qrot(l.q, {r.r(-.2f, .2f), (i - 2) * .38f, 0}), l.q, {i < 3 ? .34f : .30f, .02f, .10f}, 4, v * r.r(.6f, 1.2f) + r.dir() * 1.5f, r.dir() * 7, vec3{.10f, .15f, .11f} * l.tint);
    splinters(l.c, v, 14);
  }
  void splinters(vec3 at, vec3 v, int n) {
    for (int i = 0; i < n; i++) loose(9, at + r.dir() * .12f, qaxis(norm(r.dir()), r.r(0, 3)), {r.r(.03f, .11f), .006f, .008f}, .2f, v * r.r(.2f, .8f) + r.dir() * 1.6f, r.dir() * 14, {.58f, .42f, .25f});
  }
  void hurtLeaf(Leaf &l, float hurt, vec3 at, vec3 v) {
    if (l.gate) {  // iron does not splinter: a blast tears it off its hinges
      if (hurt > .5f) rubbleUnhinge(l.slot());
      const vec3 push = v * 14.f;
      if (hurt > .2f) rubbleTap(l.slot(), &at.x, &push.x);
      return;
    }
    l.hp -= hurt;
    if (l.hp <= 0) planks(l, v);
    else if (l.hp < .5f && !l.torn) l.torn = true, l.hole.clear(), splinters(l.c + vec3{0, .5f, 0}, v, 22), noiseAt(SX_CRASH, at, .35f, 1.5f);
  }
  // A round goes through every leaf in its way, gives it a push and leaves a hole. It loses nothing worth counting in 45 mm of wood.
  void through(vec3 o, vec3 d, float t, float dmg) {
    if (!gBlock) return;
    for (Leaf &l : leaf) {
      if (!l.on || len(l.c - o) > t + 2) continue;
      const vec3 a = qrot(qconj(l.q), o - l.c), b = qrot(qconj(l.q), d);
      if (fabsf(b.z) < 1e-4f) continue;
      const float s = -a.z / b.z;
      const vec3 p = a + b * s;
      const vec3 half_ = l.half();
      if (s < 0 || s > t || fabsf(p.x) > half_.x || fabsf(p.y) > half_.y || (l.torn && p.y > .25f)) continue;
      if (l.gate) {  // between the bars, or against one
        const vec3 at = o + d * s, push = d * (4 + 9 * dmg);
        if (r.chance(.35f)) rubbleTap(l.slot(), &at.x, &push.x), fx.sparks(at, d * -2.f, 6), noiseAt(SX_THUD, at, .3f, 1.7f);
        continue;
      }
      const vec3 at = o + d * s, push = d * (6 + 14 * dmg);
      rubbleTap(l.slot(), &at.x, &push.x);
      if (l.hole.size() < 24) l.hole.push_back(p);
      splinters(at + d * .05f, d * 5, 3), dustLeft = std::max(dustLeft, 3);
      hurtLeaf(l, dmg * .28f, at, d * 3);
    }
  }
  void glass(int n, Piece &q, vec3 v) {
    q.open = home[n].unfit = true;  // what follows flies through
    rubbleGone(n, (int)(&q - home[n].p.data()));
    home[n].stale[q.part] = true;
    const vec3 c = mid(n, q), e = half(q);
    if (n==Cottage::HOUSE) {
      mesh_CottageBit bits[18];
      gridlock_Rng state{r.s};
      const auto extent=Cottage::vec(e),vel=Cottage::vec(v);
      const auto a=bloodCall<grid_cottage_glass>(int(q.w),&extent,&vel,&state,bits,std::size(bits));
      if (!spawnBurst(c,v,state,a,bits,SX_GLASS)) std::abort();
      return;
    }
    for (int i = 0; i < 9 * q.w; i++) loose(10 + r.i(3), c + r.dir() * e * .9f, qaxis(norm(r.dir()), r.r(0, 3)), {r.r(.03f, .11f), .003f, r.r(.02f, .07f)}, .3f, v * r.r(.3f, 1.1f) + r.dir() * 1.2f, r.dir() * r.r(3, 14), {.72f, .82f, .80f});
    noiseAt(SX_GLASS, c, .8f, r.r(.85f, 1.15f));
  }
  void solids() {  // everything the rubble can lie on
    rubbleReset(Hamlet::CX, NJ_Y + .02f, Hamlet::CZ, Hamlet::HX, Hamlet::HZ);
    Hamlet::pavements([](float x0, float x1, float z0, float z1) {
      const vec3 h{(x1-x0)*.5f,(Hamlet::BASE-NJ_Y)*.5f,(z1-z0)*.5f};
      const vec3 c{Hamlet::CX+x0+h.x,Hamlet::BASE-h.y,Hamlet::CZ+z0+h.z};
      rubbleSlab(&c.x,&h.x);
    });
    leaf.clear();
    for (int n = gSmallBlock ? Cottage::HOUSE : 0; n < Hamlet::HOUSES; n++) {
      const Hamlet::House &h = Hamlet::HOUSE[n];
      const vec3 o=Hamlet::origin(h);
      const vec3 e{h.nx * Hamlet::U * .5f, (o.y - NJ_Y) * .5f + .25f, h.nz * Hamlet::U * .5f}, c{o.x + e.x, o.y - e.y, o.z + e.z};
      rubbleSlab(&c.x, &e.x);
      for (size_t k = 0; k < home[n].p.size(); k++) {
        const Piece &q = home[n].p[k];
        if (q.gone || q.open) continue;
        if (q.k == DOOR) { hang(n, (int)k); continue; }
        const vec3 m = mid(n, q), d = half(q);
        rubbleWall(n, (int)k, &m.x, &d.x);
      }
    }
    if(!gSmallBlock) for (const float x : {-9.85f, -63.45f}) hangGate({Hamlet::CX + x, NJ_Y, Hamlet::CZ + (x > -20 ? 7.2f : -7.2f)}, .25f);  // where the picket fences end
    rubbleReady();
  }
  // What a car feels of the pieces: the push it gives them comes back on it, and its wheels climb what lies under them. was: how fast the piece went a step ago.
  static void felt(Vehicle &c, const Bit &b, vec3 was, float dt) {
    const VehSpec &s = VEH[c.kind];
    const vec3 l = qrot(qconj(c.q), b.c - c.p);
    const float big = std::max(b.h.x, std::max(b.h.y, b.h.z));
    if (fabsf(l.x) > s.half.x + big + .3f || fabsf(l.z) > s.half.z + big + .3f || l.y > s.cy + .4f || l.y < -.5f) return;
    if (const float sp = len(flat(c.v)); sp > .3f) {
      const vec3 way = flat(c.v) / sp;
      if (const float took = dot(b.v - was, way) * b.m / s.mass; took > 0) c.v += way * -std::min(took, sp * .5f);
      // height of the piece as it lies, and where each wheel meets it
      const vec3 X = qrot(b.q, {b.h.x, 0, 0}), Y = qrot(b.q, {0, b.h.y, 0}), Z = qrot(b.q, {0, 0, b.h.z});
      const float up = fabsf(X.y) + fabsf(Y.y) + fabsf(Z.y), wide = sqrtf(b.h.x * b.h.y + b.h.y * b.h.z + b.h.z * b.h.x) * .75f;
      for (int w = 0; w < 4 && s.cls == VC_CAR; w++) {
        if (c.broken >> (VP_WHEEL_FL + w) & 1) continue;
        const vec3 hub = c.at(wheelHub(c.kind, w, SUSP_REST, nullptr));
        const float R = s.wheelR, h = clampf(b.c.y + up - (hub.y - R), 0, R * .9f), reach = sqrtf(std::max(0.f, 2 * R * h - h * h));
        const vec3 to = flat(b.c - hub);
        const float ahead = dot(to, way), aside = len(to - way * ahead);
        if (h < .012f || ahead < -wide || ahead > reach + wide || aside > s.wheelW * .5f + wide) continue;
        const float steep = std::min(reach / (R - h), 1.6f), hold = b.m / (b.m + 12);  // light ones are flicked aside
        const float a = 9.81f * .25f * steep * hold * (ahead > 0 ? 1.f : -.35f);
        c.v += way * -std::min(a * dt, sp * .5f);
        const vec3 lift = vec3{0, 5.f * hold * h / R * dt * std::min(1.f, sp / 3), 0};
        c.v += lift * .5f, c.w += cross(hub - c.cg(), lift) * .45f;
      }
    }
  }
  void move(float dt) {
    Vehicle *near_[24];
    int cn = 0;
    for (int i = 0; i < (int)(sizeof(cars.v) / sizeof(cars.v[0])); i++) {
      Vehicle &c = cars.v[i];
      if (!c.on || !Hamlet::inside(c.p.x, c.p.z, 10)) { rubbleNoMover(i); continue; }
      if (cn < 24 && c.mode == VM_SIM && dot(c.v, c.v) > .1f) near_[cn++] = &c;
      const VehSpec &s = VEH[c.kind];
      const float top = s.cy + .12f;  // shortcut: up to the bonnet; the cabin is a second box when rubble on roofs matters
      const vec3 e{s.half.x * .95f, (top - .2f) * .5f, s.half.z * .95f}, m = c.p + qrot(c.q, {0, .2f + e.y, 0});
      rubbleMover(i, &m.x, &c.q.x, &e.x, dt);
    }
    if (hero.mode == PM_FOOT) {
      const vec3 e{.20f, .55f, .20f}, m = hero.p + vec3{0, .60f, 0};
      const quat q;
      rubbleMover(-1, &m.x, &q.x, &e.x, dt);
    } else rubbleNoMover(-1);
    RubbleHit hit[256];
    const int hits = rubbleStep(dt, hit, 256);
    for (int i = 0; i < hits; i++) {  // a floor carries what falls on it, or gives way
      Piece &q = home[hit[i].home].p[hit[i].piece];
      if (q.gone || q.part < Hamlet::WALLS || q.due != 0) continue;
      q.hp -= hit[i].mass * hit[i].speed * .0011f;
      if (q.hp < 0) q.due = gTime + .02f, q.kick = {0, -hit[i].speed * .4f, 0}, home[hit[i].home].shaken = true;
    }
    for (Leaf &l : leaf)
      if (l.on) rubbleRead(l.slot(), &l.c.x, &l.q.x, &l.v.x, &l.w.x);
    live = 0;
    for (int k = 0; k < BITS; k++) {
      Bit &b = bit[k];
      if (!b.on) continue;
      live++;
      const vec3 was = b.v;
      const bool moves = rubbleRead(k, &b.c.x, &b.q.x, &b.v.x, &b.w.x);
      b.still = !moves;
      for (int i = 0; i < cn; i++)
        if (const vec3 d = b.c - near_[i]->p; dot(d, d) < 20) felt(*near_[i], b, was, dt);
      if (!moves) continue;
      b.t += dt;
      if (b.c.y < NJ_Y - 5) { rubbleDrop(k), b.on = false; continue; }
      if (was.y < -4 && b.v.y > was.y * .5f && b.m > 10 && r.chance(.3f)) dust(b.c, {0, .5f, 0}, .5f);
      if ((b.v.y < -5 || (b.v.y < -3 && b.m > 12)) && hero.mode == PM_FOOT && len(b.c - hero.p - vec3{0, 1, 0}) < .9f) hero.hurt(.012f * b.m);
    }
  }
  static void dsWallThing(MB &m, bool tools) {  // hangs at breast height, but belongs to the floor like the rest
    const mat4 keep = m.X;
    m.X = keep * mTrans({tools ? 0.f : .19f, tools ? .85f : .95f, 0});
    tools ? dsToolWall(m) : dsExtinguisher(m);
    m.X = keep;
  }
  static void dsPorch(MB &m) {  // from the wall outwards, with somebody's chair on it
    const mat4 keep = m.X;
    m.X = keep * mTrans({.85f, 0, 0}), dsVerandah(m);
    m.X = keep * mTrans({.62f, .165f, 1.25f}) * mQuat(qaxis({0, 1, 0}, .35f)), dsRockingChair(m);
    m.X = keep;
  }
  void furnish() {
    thing.clear();
    if(!gSmallBlock) for (const vec2 &f : Hamlet::FENCE) {
      Thing t;
      t.on = true, t.mesh = PICKET, t.p = {Hamlet::CX + f.x, NJ_Y, Hamlet::CZ + f.y}, t.yaw = PI * .5f, t.col = {.8f, .79f, .74f};
      thing.push_back(t);
    }
    for (int n = gSmallBlock ? Cottage::HOUSE : 0; n < Hamlet::HOUSES; n++) {
      const Hamlet::House &h = Hamlet::HOUSE[n];
      const float W_ = h.nx * Hamlet::U, D = h.nz * Hamlet::U;
      auto put = [&](int k, float x, float z, int s, float yaw, vec3 col) {
        Thing t;
        t.on = true, t.mesh = k, t.lot = n, t.p = Hamlet::origin(h) + vec3{x, s * Hamlet::ST * Hamlet::V, z}, t.yaw = yaw, t.col = col;
        thing.push_back(t);
      };
      if (n==Cottage::HOUSE) {
        mesh_CottageItem items[32];
        const int count=bloodCall<grid_cottage_items>(items,std::size(items),W_,D,Hamlet::U,Hamlet::T,Hamlet::ST*Hamlet::V,
                                                      FU,FT,stairRow(h)*FU-RUN+3*FU);
        if (count<=0 || size_t(count)>std::size(items)) std::abort();
        for (int item=0;item<count;item++) {
          const auto &p=items[item];
          if (unsigned(p.model)>=GOODS) std::abort();
          if(gSmallBlock && (p.p.z<0 || p.p.z>D || p.model==13)) continue;
          put(p.model,p.p.x,p.p.z,0,p.yaw,Cottage::host(p.tint));
          Thing &t=thing.back();
          t.p.y+=p.p.y;
          t.lamp=p.lamp;
          if (p.support>=0) t.home=n,t.part=p.support,t.i=p.col,t.j=p.row;
          if (p.model==GAS) leak=0;
        }
      } else {
        if (h.shop) {  // the sales floor lies between the front and the wall across the middle; t: metres behind the front
          const float in = h.z < 0 ? -1.f : 1.f, face = in * -PI * .5f;  // face: towards the street
          auto shop = [&](int k, float x, float t, float yaw, vec3 c) { put(k, x, h.z < 0 ? D - t : t, 0, yaw, c); };
          const float back = D * .5f - .07f;
          const vec3 wood{.24f, .16f, .10f}, steel{.4f, .42f, .45f}, red{.6f, .06f, .05f};
          shop(DOUSER, W_ * .5f + .7f, back, face, red);
          if (n == 1) {
            for (int i = 0; i < 2; i++) shop(ROLLS, 1.7f + i * 2.5f, back - .27f, face, wood);
            shop(RACK, 2.2f, 3.0f, face, {.5f, .2f, .3f}), shop(RACK, 4.6f, 2.6f, face, {.2f, .4f, .5f});
            for (int i = 0; i < 3; i++) shop(DUMMY, 1.4f + i * 1.1f, .95f, face + (i - 1) * .35f, {.1f, .4f, .45f});
          } else if (n == 3) {
            for (int i = 0; i < 2; i++) shop(CASE, 1.7f + i * 1.95f, 2.6f, face, wood);
            shop(JUKE, 1.3f, back - .34f, face, {.35f, .2f, .12f}), shop(BOOKS, 2.6f, back - .01f, face, wood), shop(TELLY, 4.0f, back - .35f, face, wood), shop(PAPERS, 5.2f, back - .35f, face, {.7f, .66f, .58f});
          } else {
            for (int i = 0; i < 2; i++) shop(TOOLS, 1.0f + i * 3.9f, back - .01f, face, steel);
            shop(VEND, W_ - 1.3f, back - .42f, face, red), shop(PAPERS, 1.0f, 1.0f, face, {.7f, .66f, .58f});
          }
        }
        for (int s = 0; s < h.n; s++) {
          const bool sale = h.shop && !s, in = sale || (n * 7 + s * 3) % 5 != 4;  // in: somebody is at home tonight
          for (float z : {D * .25f, D * .5f + 2.4f}) {  // under the floor above, and down with it
            put(PENDANT, W_ * .36f, z, s, 0, {.17f, .15f, .13f});
            Thing &t = thing.back();
            t.p.y += Hamlet::ST * Hamlet::V - FT, t.home = n, t.part = Hamlet::WALLS + s, t.i = (int)(W_ * .36f / FU), t.j = (int)(z / FU);
            t.lamp = sale ? 2 : in;
          }
          if (n == 4 || !sale) put(n == 4 ? 2 : 0, W_ * .34f, D * .5f + .07f, s, PI * .5f, {.62f, .58f, .52f});
          if (!sale) put(1, W_ * .36f, D * .5f + 2.4f, s, s * .4f, {.30f, .19f, .12f});
          const bool home_ = n != 4 && !(h.shop && !s);  // somebody lives on this floor
          if (home_) {
            put(BOOKS, Hamlet::T + .01f, D * .5f + 1.0f, s, 0, {.30f, .20f, .13f});
            put(LAMP, Hamlet::T + .35f, D - Hamlet::T - .5f, s, 0, {.80f, .76f, .66f}), thing.back().lamp = in ? 3 : 0;
            put(BASIN, W_ * .52f, D * .5f - .29f, s, -PI * .5f, {.40f, .28f, .18f});
          }
          else if (!sale)
            put(FRIDGE, Hamlet::T + .37f, D * .5f + 1.0f, s, 0, {.70f, .70f, .68f});
          if (home_ && !s) put(WASHER, W_ * .12f, D * .5f - .39f, s, -PI * .5f, {.75f, .75f, .73f}), put(PIANO, W_ * .55f, Hamlet::T + .33f, s, PI * .5f, {.16f, .09f, .06f});
          if (home_) put(RUG, W_ * .60f, D * .5f + 2.2f, s, .2f, {.5f, .1f, .08f});
          if (home_ && s) {
            put(BED, Hamlet::T + 1.08f, D * .20f, s, 0, {.35f, .30f, .28f});
            put(CHEST, Hamlet::T + .27f, D * .5f - .85f, s, 0, {.28f, .17f, .10f});
            put(ROBE, W_ * .42f, D * .5f - .39f, s, -PI * .5f, {.30f, .19f, .12f});
          } else if (!sale || n == 4)
            put(n == 4 || (n + s) % 3 == 0 ? 2 : 1, W_ * .30f, n == 4 || (n + s) % 3 == 0 ? D * .5f - .07f : D * .25f, s, -PI * .5f, {.42f, .30f, .20f});
          if (s + 1 < h.n) put(STAIR, W_ - Hamlet::T - 1.02f, stairRow(h) * FU - RUN + 3 * FU, s, 0, {.40f, .27f, .17f});
          if (sale) put(TILL, W_ * .74f, h.z < 0 ? D * .74f : D * .26f, s, h.z < 0 ? PI * .5f : -PI * .5f, {.36f, .24f, .15f});
          if (s) put(TELLY, W_ * .12f, D * .80f, s, .1f, {.30f, .20f, .13f});
          if (n % 2 == s) put(BIKE, W_ * .62f, D * .90f, s, 0, {.10f, .30f, .20f});
        }
        const float yard = h.z < 0 ? -4.5f : D + 4.5f;  // behind the house
        if (n % 2 == 0) put(GRILL, W_ * .35f, yard, 0, n * .7f, {.40f, .30f, .20f});
        if (n == 1 || n == 4) put(LINE, W_ * .30f, yard, 0, n * .5f, {.6f, .6f, .6f});
        if (n == 2 || n == 3) put(VEG, W_ * .80f, yard, 0, n * .4f, {.30f, .20f, .12f});
        if (n == 1) put(LUMBER, W_ * .75f, yard, 0, .15f, {.75f, .58f, .36f}), put(SCAFF, W_ * .16f, h.z < 0 ? -.75f : D + .75f, 0, 0, {.45f, .47f, .50f}), put(GENSET, W_ * .75f - 2.6f, yard, 0, .5f, {.6f, .08f, .08f});
        if (n == 1) put(MIXER, W_ * .75f + 2.7f, yard, 0, 2.4f, {.8f, .45f, .1f}), put(BRICKS, W_ * .75f + .3f, yard - 1.9f, 0, .25f, {.55f, .25f, .18f});
        auto kerb = [&](float t) { return h.z < 0 ? D + t : -t; };  // metres in front of the house
        if (n == 2 || n == 4) put(STUMP, W_ * .15f, yard, 0, n * 1.1f, {.38f, .27f, .18f});
        if (n == 3) put(OLDBENCH, W_ * .5f, yard, 0, .1f, {.40f, .28f, .18f});
        if (n == 0 || n == 3) put(BROKEN, W_ + 1.1f, yard, 0, .1f, {.45f, .34f, .24f});
        if (n == 2) put(FIREWOOD, W_ * .5f, h.z < 0 ? -.35f : D + .35f, 0, PI * .5f, {.42f, .32f, .22f});
        if (n == 0) put(BARRIER, W_ * .74f, kerb(1.35f), 0, 0, {.8f, .3f, .1f});
        if (h.shop) put(TUBS, W_ * .22f, kerb(.36f), 0, 0, {.5f, .3f, .2f});
        if (n == 1) put(HOTDOG, W_ * .82f + .8f, kerb(1.9f), 0, h.z < 0 ? 0 : PI, {.6f, .6f, .62f});
        if (n == 3) put(BIKES, W_ + 1.4f, kerb(.75f), 0, 0, {.45f, .47f, .50f});
        if (n == 4) put(SCOOTER, W_ + 1.2f, kerb(1.9f), 0, .25f, {.35f, .75f, .62f});
        if (n == 2) put(WORKS, W_ + 2.2f, D + 2.0f, 0, PI * .5f, {.8f, .3f, .1f});
        if (n == 0) put(SWING, W_ * .85f, yard, 0, .4f, {.25f, .42f, .38f});
        if (h.n > 2) put(TANK, W_ * .70f, D * .30f, h.n, .3f, {.42f, .30f, .20f});
        if (h.skin != 2) put(AERIAL, W_ * .52f, h.z < 0 ? D - 1.5f : 1.5f, h.n, n * 1.3f, {.5f, .5f, .5f});
        put(STACK, W_ * .22f, D * (h.skin == 2 ? .16f : .5f), h.n, PI * .5f, {.46f, .25f, .18f});
      }
      if(gSmallBlock) continue;
      // Hung on the outer walls: a along the wall, y above the floor of storey s, both in metres; held by the piece behind it.
      auto hang = [&](int k, int part, float a, int s, float y, vec3 col) {
        static const float YAW[4] = {-PI * .5f, PI * .5f, PI, 0};
        Thing t;
        t.on = true, t.mesh = k, t.lot = n, t.yaw = YAW[part], t.col = col, t.home = (int16_t)n, t.part = (int16_t)part;
        t.p = Hamlet::origin(h) + on(h, part, a, s * BlockFront::H + y, 0);
        t.i = (int16_t)std::clamp((int)(a / Hamlet::U), 0, cols(h, part) - 1), t.j = (int16_t)std::clamp((int)((s * BlockFront::H + y + .02f) / Hamlet::V), 0, home[n].rows - 1);
        thing.push_back(t);
      };
      const int f = h.front;
      const float U = Hamlet::U, V = Hamlet::V;
      if (h.shop) {
        for (int x : {2, h.nx / 2 + 3}) hang(n == 3 ? CANOPY : AWNING, f, (x + 3.5f) * U, 0, 2.31f, rgb(n == 3 ? 0x7a1f1c : 0x1f4a38));
        hang(BOARD + (n == 3 ? 0 : n == 4 ? 1 : 2), f, h.nx * U * .5f, 0, 2.30f, {.2f, .15f, .1f});
        for (int e = -1; e <= 1; e += 2) hang(GOOSE, f, h.nx * U * .5f + e * 1.05f, 0, 2.86f, {.15f, .16f, .15f});
      } else
        hang(GOOSE, f, 4 * U, 0, 2.40f, {.15f, .16f, .15f});
      if (h.skin == 2) hang(PORCH, 1 - f, (h.nx - 5) * U, 0, -.16f, {.80f, .78f, .72f});
      else hang(GOOSE, 1 - f, (h.nx - 5) * U, 0, 2.40f, {.15f, .16f, .15f});
      for (int s = 0; s < h.n; s++) {
        for (int part : {f, 1 - f}) hang(s ? PIPE : SHOE, part, (part == f ? h.nx - .55f : .55f) * U, s, .0f, {.35f, .37f, .36f});
        for (int part = 0; part < 4; part++)
          for (int x = 3, k = 0; x + 3 < cols(h, part); x += 5, k++) {
            const int w = cell(home[n], h, part, x, s * Hamlet::ST + 4);
            if (w < 0 || home[n].p[w].k != WINDOW || home[n].p[w].h != 5) continue;
            const int pick = bloodCall<grid_block_fixture>(n,part,s,k);
            if (pick == 1 || pick == 6) hang(FLOWERS + pick % 2, part, (x + 1) * U, s, 3 * V - .06f, {.25f, .32f, .18f});
            if (pick == 3) hang(COOLER, part, (x + 1) * U, s, 3 * V + .03f, {.6f, .6f, .58f});
          }
      }
      if (h.n > 2)
        for (int s = 1; s < h.n; s++) hang(s + 1 < h.n ? FLIGHT : ESCAPE, f, 6.5f * U, s, .22f, {.12f, .12f, .12f});
    }
  }
  // The propane tank: a hole in it burns like a torch, and what stays inside gets hotter until it goes up.
  float leak = 0;  // seconds since then, 0 whole
  vec3 hole, jet;
  int gasSol = -1;
  void puncture(vec3 at, vec3 out, float head) {
    if (leak == 0) hole = at, jet = norm(out + vec3{0, .25f, 0}), noiseAt(SX_SPRAY, at, 1.1f, .7f);
    leak = std::max(leak, head);
  }
  void gas(float dt) {
    Thing *t = nullptr;
    for (Thing &q : thing)
      if (q.on && q.mesh == GAS) t = &q;
    if (gasSol < 0 || gasSol >= (int)W.sol.size() || W.sol[gasSol].F != Hamlet::GASBOX) {
      gasSol = -1;
      for (size_t i = 0; i < W.sol.size() && gasSol < 0; i++)
        if (W.sol[i].F == Hamlet::GASBOX) gasSol = (int)i;
    }
    auto clear = [&] { if (gasSol >= 0) W.sol[gasSol].y0 = 1e6f, W.sol[gasSol].ya = W.sol[gasSol].yb = -1e6f; };
    if (!t) clear();
    if (!t || leak == 0) return;
    const float was = leak;
    leak += dt;
    if ((int)(was * 40) != (int)(leak * 40)) fx.fire(hole + jet * .15f, jet * r.r(7, 11) + r.dir() * .6f, r.r(.28f, .5f) * (1 + leak * .4f), r.r(.22f, .4f));
    if (leak < 2.6f) return;
    t->on = false, clear();  // before the blast, or its own shell would shield the house
    const vec3 c = t->p + vec3{0, 1.2f, 0};
    for (int i = 0; i < 14; i++) loose(10 + r.i(3), c + r.dir() * .5f, qaxis(norm(r.dir()), r.r(0, 3)), {r.r(.15f, .5f), .006f, r.r(.12f, .35f)}, 8, r.dir() * r.r(6, 17) + vec3{0, 6, 0}, r.dir() * r.r(4, 12), {.42f, .41f, .39f});
    player.detonate(c, 2.f);
  }
  void smash(Thing &t, vec3 v) {
    if (t.home >= 0 && t.part < Hamlet::WALLS) t.p += outward(t.part) * .28f, v += outward(t.part) * 1.2f;  // its pieces start in front of the wall, not in it
    if (t.mesh == GAS) return puncture(t.p + vec3{0, 1.2f, 0} - norm(v + vec3{0, .01f, 0}) * .5f, v * -1.f, 2.2f);
    t.on = false;
    if (t.lot==Cottage::HOUSE) {
      mesh_CottageBit bits[17];
      gridlock_Rng state{r.s};
      const auto vel=Cottage::vec(v);
      const auto a=bloodCall<grid_cottage_smash>(t.mesh,t.yaw,&vel,&state,bits,std::size(bits));
      if (spawnBurst(t.p,v,state,a,bits)) {
        floorDirty=true;
        return;
      }
    }
    if (t.mesh == PORCH || t.mesh == PICKET)
      for (Solid &q : W.sol)
        if (const float e = t.mesh == PORCH ? 3.f : .3f; q.F == Hamlet::PORCHBOX && fabsf(q.cx - t.p.x) < e && fabsf(q.cz - t.p.z) < e) q.y0 = 1e6f, q.ya = q.yb = -1e6f;
    const vec3 h = goodHalf(t.mesh);
    for (int i = 0; i < (t.mesh == PORCH ? 60 : 16); i++) {
      const vec3 l{h.x * r.r(-.9f, .9f), h.y * r.r(.1f, 1.9f), h.z * r.r(-.9f, .9f)};
      loose(i % 4 == 3 ? 6 : 7, t.p + qrot(qaxis({0, 1, 0}, -t.yaw), l), qaxis({0, 1, 0}, -t.yaw + r.r(-.5f, .5f)), {r.r(.12f, .34f), .012f, r.r(.07f, .16f)}, 3, v * r.r(.5f, 1.2f) + r.dir() * (1 + .2f * len(v)), r.dir() * 5, t.col * r.r(.7f, 1.2f));
    }
    dust(t.p + vec3{0, .6f, 0}, v * .1f, .7f);
  }
  void things(float dt) {
    for (Thing &t : thing) {
      if (!t.on) continue;
      if (t.mesh == PICKET) {  // a car goes through it, before its nose touches the box behind it
        for (Vehicle &c : cars.v) {
          if (!c.on || dot(c.v, c.v) < 9 || len(c.p - t.p) > 9) continue;
          for (float z : {-1.f, -.5f, 0.f, .5f, 1.f}) {
            const vec3 l = c.local(t.p + vec3{z * 1.2f, .5f, 0}), h = c.s().half;
            if (t.on && fabsf(l.z) < h.z + .1f && fabsf(l.x) < h.x + .25f + .06f * len(c.v)) smash(t, c.v * .7f + vec3{0, 1.5f, 0}), c.v *= .94f;
          }
          if (!t.on) break;
        }
        continue;
      }
      if (t.home >= 0) {
        if (solidAt(home[t.home], Hamlet::HOUSE[t.home], t.part, t.i, t.j)) continue;
        t.home = -1;
      }
      if (t.mesh == STAIR) {  // hangs from the floor above
        for (int n = gSmallBlock ? Cottage::HOUSE : 0; n < Hamlet::HOUSES; n++) {
          const Hamlet::House &h = Hamlet::HOUSE[n];
          const vec3 l = t.p - Hamlet::origin(h);
          if (l.x < 0 || l.z < 0 || l.x > h.nx * Hamlet::U || l.z > h.nz * Hamlet::U) continue;
          const int f = (int)(l.y / (Hamlet::ST * Hamlet::V) + .5f);
          if (!solidAt(home[n], h, Hamlet::WALLS + f, home[n].fa - 1, stairRow(h) + 3)) smash(t, {0, -1, 0});
          if (!t.on) home[n].unfit = true;
        }
        continue;
      }
      float y = t.mesh == GRILL || t.mesh == SWING || t.mesh >= LINE ? W.ground(t.p.x, t.p.z, Hamlet::BASE + 1).y : Hamlet::BASE;
      for (int n = gSmallBlock ? Cottage::HOUSE : 0; n < Hamlet::HOUSES; n++) {
        const Hamlet::House &h = Hamlet::HOUSE[n];
        const vec3 l = t.p - Hamlet::origin(h);
        if (l.x < 0 || l.z < 0 || l.x > h.nx * Hamlet::U || l.z > h.nz * Hamlet::U) continue;
        if(gSmallBlock) y=Hamlet::origin(h).y;
        for (int f = 0; f < h.n; f++) {
          const float at = (f + 1) * Hamlet::ST * Hamlet::V;
          if (l.y > at - .12f && solidAt(home[n], h, Hamlet::WALLS + f, (int)(l.x / FU), (int)(l.z / FU))) y = Hamlet::origin(h).y + at;
        }
      }
      if (t.p.y <= y + .002f) continue;
      t.v.y -= 9.81f * dt, t.p.y += t.v.y * dt;
      if (t.p.y > y) continue;
      t.p.y = y;
      if (t.v.y < -3.5f) smash(t, {0, 1.5f, 0});
      t.v = {0, 0, 0};
    }
  }
  static constexpr int LOT = 10;
  void park() {  // ten cars, no two alike
    static const struct { int kind; float x, z, yaw; unsigned col; } L[LOT] = {{VK_CLASSIC, -44, -3.2f, 0, 0xe0b23a}, {VK_MUSCLE, -18, -3.2f, 0, 0x7a1512}, {VK_VAN, -33, 3.2f, PI, 0xd8d6d0}, {VK_SEDAN, -3, 3.2f, PI, 0x2c3a4c},
      {VK_POLICE, 24, -3.2f, 0, 0x101418}, {VK_SPORT, 38, -3.2f, 0, 0x8c1210}, {VK_SUV, 10, 3.2f, PI, 0x23382c}, {VK_COMPACT, 30, 3.2f, PI, 0x8a9aa2}, {VK_CIVIC, 14.5f, -24, -PI / 2, HONDA_RED}, {VK_TRUCK, 10.96f, -39, PI / 2, 0x3c5a7a}};
    for (auto &c : cars.v)
      if (c.on && Hamlet::inside(c.p.x, c.p.z)) c.on = false;
    if(gSmallBlock) {
      const auto &s=Hamlet::sample;
      cars.spawn(VK_MUSCLE,{Hamlet::CX+s.car.x,NJ_Y+s.car.y,Hamlet::CZ+s.car.z},s.driver_yaw,VM_PARKED,rgb(0x7a1512));
      return;
    }
    for (auto &q : L) cars.spawn(q.kind, {Hamlet::CX + q.x, NJ_Y + .12f, Hamlet::CZ + q.z}, q.yaw, VM_PARKED, rgb(q.col));
  }
  // Road decisions and the path live in Blood. Never retake a car after impact,
  // entry or a slot change. Use the same wheel, engine and pose code as the city.
  struct LocalCar { int id=-1; uint32_t gen=0; };
  gridlock_BlockDriver route[4]{};
  LocalCar moving[4]{};
  void drivePose(Vehicle &c,const gridlock_BlockDriver &a,float dt) {
    auto axle=[&](float x)->gridlock_DynamicsVec {
      return {Hamlet::CX+a.x+x*a.dx,NJ_Y+.02f,Hamlet::CZ+a.z+x*a.dz};
    };
    const gridlock_TrafficPose pose{axle(c.s().axF),axle(c.s().axR),NJ_Y+.02f,NJ_Y+.02f,
      0,0,a.along,a.speed,0,a.accel,2.25f,0,0,DR_CIVIL};
    const int lights=(a.brake?VL_BRAKE:0)|((gEnv.hour<6.5f||gEnv.hour>18.6f||gEnv.rain>.3f)?VL_HEAD:0);
    Traffic::applyPose(c,pose,dt,a.steer,-1,lights);
  }
  void startDrivers() {
    static const int kind[]={VK_COMPACT,VK_CIVIC,VK_S2000,VK_COMPACT};
    static const unsigned tint[]={0x266383,0xdfd7bf,0xb3311e,0xd39826};
    if(!bloodCall<grid_block_drivers>(route,std::size(route))) std::abort();
    for(size_t j=0;j<std::size(route);++j) {
      auto &a=route[j];
      int i=cars.spawn(kind[j],{Hamlet::CX+a.x,NJ_Y+.02f,Hamlet::CZ+a.z},0,VM_RAIL,rgb(tint[j]));
      if(i<0) continue;
      auto &c=cars.v[i];
      moving[j]={i,c.gen};
      for(auto &wheel:c.contact) wheel=true;
      drivePose(c,a,0);
    }
  }
  void stopDrivers() {
    for(auto &m:moving) {
      if(m.id>=0 && cars.v[m.id].gen==m.gen && cars.v[m.id].mode==VM_RAIL && cars.v[m.id].driver==DR_CIVIL) cars.remove(m.id);
      m={};
    }
  }
  void drive(float dt) {
    gridlock_BlockObstacle obs[VEH_MAX+NPC_N+1];
    size_t n=0;
    auto add=[&](vec3 p,vec3 vel,float rx,float rz,int id) {
      if(fabsf(p.z-Hamlet::CZ)<7 && fabsf(p.y-NJ_Y)<1.9f && fabsf(p.x-Hamlet::CX)<84)
        obs[n++]={p.x-Hamlet::CX,p.z-Hamlet::CZ,vel.x,vel.z,rx,rz,id};
    };
    if(hero.veh<0) add(hero.p,hero.v,.4f,.4f,-1);
    for(const auto &person:life.npc) if(person.on) add(person.p,person.v,.34f,.34f,-1);
    for(const auto &c:cars.v) if(c.on) {
      const auto f=c.fwd(),h=c.s().half;
      add(c.p,c.v,fabsf(f.x)*h.x+fabsf(f.z)*h.z,fabsf(f.z)*h.x+fabsf(f.x)*h.z,c.id);
    }
    for(size_t j=0;j<std::size(route);++j) {
      auto &m=moving[j];
      if(m.id<0) continue;
      auto &c=cars.v[m.id];
      if(!c.on || c.gen!=m.gen || c.mode!=VM_RAIL) {m={}; continue;}
      if(c.driver!=DR_CIVIL || c.stolen || c.wrecked || c.crew<=0 || c.fireT>0) {
        c.mode=VM_SIM;
        if(c.driver!=DR_PLAYER) c.in.hand=true;
        m={}; continue;
      }
      bloodCall<grid_block_drive>(&route[j],m.id,c.s().half.x,c.s().half.z,dt,obs,n);
      drivePose(c,route[j],dt);
    }
  }
  void walkways() {
    if (paths) return;
    paths = true;
    WalkNet &w = life.net;
    const int from = (int)w.link.size();
    auto P = [](float x, float z) { return vec3{Hamlet::CX + x, NJ_Y + .16f, Hamlet::CZ + z}; };
    const float a = -Hamlet::HX + 6, b = Hamlet::HX - 6, l = Hamlet::SIDE_X - 7.6f, r_ = Hamlet::SIDE_X + 6;
    const auto n = w.strip({P(a, -5.9f), P(-30, -5.9f), P(l, -5.9f)}, WalkNet::SIDE, -.5f, .5f), e = w.strip({P(r_, -5.9f), P(40, -5.9f), P(b, -5.9f)}, WalkNet::SIDE, -.5f, .5f),
               s = w.strip({P(a, 5.9f), P(-25, 5.9f), P(l, 5.9f), P(r_, 5.9f), P(45, 5.9f), P(b, 5.9f)}, WalkNet::SIDE, -.5f, .5f);
    w.join(n[2], s[2], WalkNet::PATH, -.8f, .8f), w.join(e[0], s[3], WalkNet::PATH, -.8f, .8f), w.join(n[0], s[0], WalkNet::PATH, -.8f, .8f), w.join(e[2], s[5], WalkNet::PATH, -.8f, .8f), w.join(n[2], e[0], WalkNet::PATH, -.5f, .5f);
    w.index(from);
  }

  // ---- what happens to them ----
  void blast(vec3 at, float power) {
    if (!gBlock || !Hamlet::inside(at.x, at.z, 12)) return;
    const float R = 5.4f * powf(power, .5f);
    dustLeft = std::max(dustLeft, 60);
    struct Hit { int n, k; vec3 v; };
    std::vector<Hit> out;
    for (int n = gSmallBlock ? Cottage::HOUSE : 0; n < Hamlet::HOUSES; n++) {
      Home &a = home[n];
      for (size_t k = 0; k < a.p.size(); k++) {
        Piece &q = a.p[k];
        if (q.gone) continue;
        const vec3 e = mid(n, q) - at;
        const float d = len(e);
        if (d > R * 2.4f) continue;
        float push = power * 5.2f / (.55f + d * d);
        if (q.k == WINDOW && !q.open && d < R * 2.2f && r.chance(1.6f * push + .15f)) glass(n, q, e / std::max(d, .2f) * std::min(9.f, 14 * push + 1.5f));
        if (push * 1.7f < q.hp) {
          if (d < R) q.soot = std::min(1.f, q.soot + 1.1f * smooth(R, R * .3f, d)), a.stale[q.part] = true;
          continue;
        }
        if (d > .8f)  // behind something that still stands it gets only what comes round the corner
          if (const float t = W.ray(at, e / d, d); t < d - .55f - (gable(Hamlet::HOUSE[n], q.part) ? 1.3f : 0)) push *= .22f;
        const float face = q.part < Hamlet::WALLS ? fabsf(dot(e / std::max(d, .01f), outward(q.part))) : fabsf(e.y) / std::max(d, .01f);
        push *= .45f + .75f * face;  // flat against a wall it bites, along it it slides off
        q.hp -= push;
        q.soot = 1, a.stale[q.part] = true;
        if (q.hp <= 0) out.push_back({n, (int)k, norm(e + r.dir() * (.22f * d + .1f)) * std::min(19.f, 3.2f + 6.5f * push) + vec3{0, r.r(.4f, 2.6f), 0}});
      }
    }
    // Do not accelerate new furniture twice (initial kick plus rubblePush).
    std::vector<std::pair<Thing*,vec3>> broken;
    for (Thing &t : thing)
      if (t.on) {
        const vec3 e = t.p + vec3{0, .7f, 0} - at;
        const float d = len(e);
        const int response=t.lot==Cottage::HOUSE ? bloodCall<grid_cottage_impact>(t.mesh,t.home>=0,d,power) : 1;
        if (!response) continue;
        if (t.mesh != STAIR && d < R * 1.1f && (t.mesh == PORCH || t.mesh == PICKET || W.ray(at, e / std::max(d, .01f), d) > d - 1.1f)) {
          const vec3 kick = e / std::max(d,.3f)*std::min(12.f,power*26/(1+d*d)+2);
          if (response==2) broken.push_back({&t,kick}); else smash(t,kick);
        }
      }
    for (const Hit &o : out) if(o.n!=Cottage::HOUSE) release(o.n, o.k, o.v);
    for (Leaf &l : leaf)
      if (l.on) {
        const vec3 e = l.c - at;
        const float d = std::max(len(e), .2f), push = power * 5.2f / (.55f + d * d);
        if (push > .22f && W.ray(at, e / d, d) > d - 1.3f) hurtLeaf(l, push * .75f, l.c, e / d * std::min(12.f, 3 + 5 * push));
      }
    rubblePush(&at.x, R, 7 * power);
    for (const Hit &o : out) if(o.n==Cottage::HOUSE) release(o.n, o.k, o.v);
    for (auto &p : broken) smash(*p.first,p.second);
    if (out.size() > 6) cloud(at + vec3{0, .8f, 0}, 2.2f + std::min(3.f, out.size() * .02f));
    if (!out.empty()) player.shake = std::max(player.shake, .4f);
  }
  // A car runs into a wall: what lies before its nose gives way, harder the faster and heavier it is. Returns how many pieces went.
  int ram(vec3 at, vec3 d, float v, float mass) {
    if (!gBlock || v < 4 || !Hamlet::inside(at.x, at.z, 4)) return 0;
    d = norm(flat(d));
    int went = 0;
    const float e = v * v / 90 * mass / 1500;
    dustLeft = std::max(dustLeft, 30);
    for (int n = gSmallBlock ? Cottage::HOUSE : 0; n < Hamlet::HOUSES; n++)
      for (size_t k = 0; k < home[n].p.size(); k++) {
        Piece &q = home[n].p[k];
        if (q.gone || q.part >= Hamlet::WALLS) continue;
        const vec3 l = mid(n, q) - at;
        const float ahead = dot(l, d), side = std::max(0.f, fabsf(l.x * d.z - l.z * d.x) - .75f), up = std::max(0.f, fabsf(mid(n, q).y - Hamlet::origin(Hamlet::HOUSE[n]).y - .55f) - .5f);
        if (ahead < -1.2f || ahead > 1.2f || side > 1.6f || up > 1.6f) continue;
        const float push = e / (.6f + 3 * (side * side + up * up));
        if (q.k == WINDOW && !q.open && push > .15f) glass(n, q, d * (v * .5f));
        q.hp -= push;
        if (q.hp <= 0) release(n, (int)k, d * (v * r.r(.35f, .75f)) + vec3{0, r.r(0, 1.2f), 0}), went++;
      }
    for (Thing &t : thing)
      if (const vec3 l = t.p + vec3{0, .5f, 0} - at; went && t.on && t.home < 0 && t.mesh != STAIR && len(l) < 1.9f) smash(t, d * (v * .6f));
    return went;
  }
  // The piece behind solid i of the world at this point; -1: none of ours.
  int find(int i, vec3 at, vec3 d, int &n) const {
    if (!gBlock || i < 0 || W.sol[i].F < 1 || W.sol[i].G >= 0) return -1;
    const int c = (int)W.sol[i].F - 1, part = c / 64 % 16;
    n = c / 1024;
    if (n >= Hamlet::HOUSES) return -1;
    const vec3 l = at + d * .03f - Hamlet::origin(Hamlet::HOUSE[n]);
    const int k = part < Hamlet::WALLS ? cell(home[n], Hamlet::HOUSE[n], part, (int)(dot(l, along(part)) / Hamlet::U), (int)(l.y / Hamlet::V)) : cell(home[n], Hamlet::HOUSE[n], part, (int)(l.x / FU), (int)(l.z / FU));
    return k >= 0 && home[n].p[k].gone ? -1 : k;
  }
  bool pane(int i, vec3 at, vec3 v) {  // something thrown meets a wall: true if it was glass and it goes on through
    int n = 0;
    const int k = find(i, at, norm(v), n);
    if (k < 0 || home[n].p[k].k != WINDOW) return false;
    if (!home[n].p[k].open) glass(n, home[n].p[k], v * .5f);
    return true;
  }
  // A round that met one of our boxes, solid i of the world.
  void shot(int i, vec3 at, vec3 d, float dmg) {
    if (gBlock && i >= 0 && W.sol[i].F == Hamlet::GASBOX) return puncture(at, d * -1.f, .01f);
    int n = 0;
    const int k = find(i, at, d, n);
    if (k < 0) return;
    Piece &q = home[n].p[k];
    dustLeft = std::max(dustLeft, 6);
    if (q.k == WINDOW && !q.open) return glass(n, q, d * 3);
    q.hp -= dmg * (q.k == BRICK ? .22f : .45f);
    if (n == Cottage::HOUSE) {
      gridlock_Rng state{r.s};
      const auto dir=Cottage::vec(d);
      spawnBit(at,bloodCall<grid_cottage_chip>(int(q.part),&dir,Hamlet::HOUSE[n].plaster,&state));
      r.s=state.s;
    } else loose(5, at, quat(), {r.r(.012f, .03f), .012f, .014f}, .4f, d * -r.r(1, 3) + r.dir() * 1.5f, r.dir() * 12, rgb(Hamlet::HOUSE[n].brick));
    if (q.hp <= 0) release(n, k, d * 2.5f + r.dir());
  }

  // ---- boxes for everybody who bumps into them ----
  void fit(int n) {
    const Hamlet::House &h = Hamlet::HOUSE[n];
    Home &a = home[n];
    const float want = Hamlet::code(n, 0, 0);
    if (a.sol0 < 0 || a.sol0 >= (int)W.sol.size() || W.sol[a.sol0].F != want || W.sol[a.sol0].G >= 0) {
      a.sol0 = -1;
      for (size_t i = 0; i < W.sol.size(); i++)
        if (W.sol[i].G < 0 && W.sol[i].F == want) a.sol0 = (int)i;
      if (a.sol0 < 0) return;  // its tile is not there yet
    }
    static_assert(Hamlet::WSLOT == 40 && Hamlet::FSLOT == 28);
    const int parts = Hamlet::WALLS + h.n;
    const auto pieces = blockParts(a);
    std::vector<gridlock_BlockRect> boxes(Hamlet::WALLS * Hamlet::WSLOT + h.n * Hamlet::FSLOT);
    // Rubble-only simulations stream the tile before plan(). Just as in the
    // original empty grid, all rectangular slots are inactive. Still set the
    // wedge slots below. Never bypass validation for a partially built house.
    const bool unplanned = a.rows == 0 && a.fa == 0 && a.fb == 0 && a.cells.empty() && a.p.empty();
    const int placed = unplanned ? 0 : bloodCall<grid_block_fit>(a.layers, parts, a.cells.data(), a.cells.size(),
        pieces.data(), pieces.size(), gable(h, parts - 1), gSmallBlock.load(), boxes.data(), boxes.size());
    if (placed < 0 || size_t(placed) > boxes.size()) std::abort();
    a.unfit = false;
    const vec3 o = Hamlet::origin(h);
    int s0 = a.sol0;
    for (int part = 0; part < Hamlet::WALLS + h.n; part++) {
      const bool wall = part < Hamlet::WALLS;
      const int all = wall ? Hamlet::WSLOT : Hamlet::FSLOT;
      int slots = all;
      if (!wall) {  // its last box is the slope of the stairs that lead up to it
        slots--;
        Solid &q = W.sol[s0 + slots];
        q.t = SOL_WEDGE, q.y0 = 1e6f, q.ya = q.yb = -1e6f;
        for (const Thing &t : thing)
          if (const vec3 l = t.p - o; t.on && t.mesh == STAIR && l.x > 0 && l.z > 0 && l.x < h.nx * Hamlet::U && l.z < h.nz * Hamlet::U && fabsf(l.y - level(part - 1)) < .5f) {
            q.cx = t.p.x + .5f, q.cz = t.p.z + RUN * .5f, q.hx = RUN * .5f, q.hz = .5f, q.cs = 0, q.sn = 1;
            q.y0 = t.p.y - .02f, q.ya = t.p.y + .02f, q.yb = t.p.y + Hamlet::ST * Hamlet::V;
          }
        if (gable(h, part))  // the two slopes. shortcut: a slope with a hole in it stops nothing any more, give each piece its own once somebody can climb up there
          for (int e = 0; e < 2; e++) {
            const float D = h.nz * Hamlet::U, W_ = h.nx * Hamlet::U, low = o.y + level(part) + slope(h, 0);
            Solid &g = W.sol[s0 + --slots];
            bool whole = true;
            for (const Piece &p : a.p)
              if (p.part == part && ((p.j + .5f) * FU > D * .5f) == (e == 1)) whole &= !p.gone;
            g.t = SOL_WEDGE, g.cx = o.x + W_ * .5f, g.cz = o.z + D * (e ? .75f : .25f), g.hx = D * .25f, g.hz = W_ * .5f, g.cs = 0, g.sn = e ? -1 : 1;
            g.y0 = whole ? low - .1f : 1e6f, g.ya = whole ? low : -1e6f, g.yb = whole ? low + PITCH * D * .5f : -1e6f;
          }
      }
      for (int s = 0; s < slots; s++) {
        const auto &box = boxes[s0 - a.sol0 + s];
        const int bi = box.x, bj = box.y, bw = box.width, bh = box.height;
        Solid &q = W.sol[s0 + s];
        if (!bw) {
          q.y0 = 1e6f, q.ya = q.yb = -1e6f;
          continue;
        }
        vec3 A, B;
        if (wall && n==Cottage::HOUSE) q.surf=Cottage::site.wall_surface;
        if (wall)
          A = on(h, part, bi * Hamlet::U, bj * Hamlet::V, 0), B = on(h, part, (bi + bw) * Hamlet::U, (bj + bh) * Hamlet::V, deep(part));
        else
          A = {bi * FU, level(part) - FT, bj * FU}, B = {std::min((bi + bw) * FU, h.nx * Hamlet::U), level(part), std::min((bj + bh) * FU, h.nz * Hamlet::U)};
        if(gSmallBlock && part==0 && bi>=12) A.z-=1.62f,B.z-=1.62f;
        q.cx = o.x + (A.x + B.x) * .5f, q.cz = o.z + (A.z + B.z) * .5f, q.hx = fabsf(B.x - A.x) * .5f, q.hz = fabsf(B.z - A.z) * .5f;
        q.y0 = o.y + std::min(A.y, B.y), q.ya = q.yb = o.y + std::max(A.y, B.y);
      }
      s0 += all;
    }
  }

  // ---- pictures ----
  static void face(MB &m, vec3 a, vec3 b, vec3 c, vec3 d, vec3 out) {
    if (dot(cross(b - a, c - a), out) > 0) m.quad(a, b, c, d); else m.quad(d, c, b, a);
  }
  void bakeFloor() {
    using namespace Hamlet;
    const auto &h=HOUSE[Cottage::HOUSE];
    std::vector<mesh_CottageFixture> items;
    for (const Thing &t:thing) if (t.on && t.lot==Cottage::HOUSE && fabsf(t.p.y-origin(h).y)<.02f) {
      const auto p=t.p-origin(h);
      items.push_back({t.mesh,p.x,p.z,t.yaw});
    }
    mesh_CottageFixture dummy{};
    Cottage::upload(cottageFloor,[&](mesh_Vertex *v,size_t nv,uint32_t *idx,size_t ni) {
      return bloodCall<grid_cottage_floor>(h.nx*U-T,h.nz*U-T,T,items.empty()?&dummy:items.data(),items.size(),v,nv,idx,ni);
    },[](mesh_Vertex*,size_t){return true;});
    floorDirty=false;
  }

  void architecturalLayer(Home &a,int lot,int part,Mesh *trim=nullptr) {
    const auto &h=Hamlet::HOUSE[lot];
    const auto layer=a.layers[part];
    const mesh_CottagePlan plan{part,layer.width,layer.height,h.n,Hamlet::ST,h.nx*Hamlet::U,h.nz*Hamlet::U,
      Hamlet::U,Hamlet::V,deep(part),FU,FT,PITCH,EAVE,VERGE,h.plaster,h.paint,gSmallBlock.load()};
    const auto pieces=blockParts(a);
    std::vector<mesh_CottageCell> cells(layer.width*layer.height);
    for (size_t j=0;j<cells.size();j++) {
      const auto k=a.cells[layer.start+j];
      if (k<0) cells[j]={-1,0};
      else {const auto &p=a.p[k]; cells[j]={p.gone?-2:int(p.k),p.soot};}
    }
    std::vector<mesh_Command> cmd(2048);
    auto generate=[&](){
      if(trim)
        return bloodCall<grid_block_front>(&plan,cells.data(),cells.size(),pieces.data(),pieces.size(),lot,h.front,h.shop,h.skin==2,cmd.data(),cmd.size());
      if(gSmallBlock && (part<4 || part==6))
        return bloodCall<grid_cabin_arch>(&plan,cells.data(),cells.size(),pieces.data(),pieces.size(),cmd.data(),cmd.size());
      return bloodCall<grid_cottage_arch>(&plan,cells.data(),cells.size(),pieces.data(),pieces.size(),cmd.data(),cmd.size());};
    const int count=generate();
    if (count<0) std::abort();
    if (size_t(count)>cmd.size()) {
      cmd.resize(count);
      if (generate()!=count) std::abort();
    }
    if(trim) {
      // The layer is rebuilt after damage. Merge the trim into that same
      // mesh before soot shading, with no extra instances or per-frame work.
      if(count) Hamlet::appendNature(*trim,[&](auto... buffers) {
        return bloodCall<grid_mesh_build>(cmd.data(),count,buffers...);
      },size_t(count)*24);
      return;
    }
    Cottage::upload(a.g[part],[&](mesh_Vertex *v,size_t nv,uint32_t *idx,size_t ni){
      return bloodCall<grid_mesh_build>(cmd.data(),count,v,nv,idx,ni);
    },[&](mesh_Vertex *v,size_t nv){
      return bloodCall<grid_cottage_shade>(&plan,cells.data(),cells.size(),a.hurt!=0,v,nv);
    });
    a.stale[part]=false;
  }

  void picture(int n, int part) {
    const Hamlet::House &h = Hamlet::HOUSE[n];
    Home &a = home[n];
    if (n==Cottage::HOUSE) return architecturalLayer(a,n,part);
    Mesh o;
    MB m(&o);
    if (part < Hamlet::WALLS) walls(m, h, a, part, n); else floors(m, h, a, part, n), gable(h, part) ? gables(m, h, a, part, n) : void();
    if (part<4) architecturalLayer(a,n,part,&o);
    if (a.hurt)  // the soot of the pieces round it, run together smoothly
      for (Vtx &v : o.v) {
        const bool wall = part < Hamlet::WALLS;
        const float x = (wall ? dot(v.p, along(part)) / Hamlet::U : v.p.x / FU) - .5f, y = (wall ? v.p.y / Hamlet::V : v.p.z / FU) - .5f, fx_ = x - floorf(x), fy = y - floorf(y);
        const int i = (int)floorf(x), j = (int)floorf(y);
        const float k = lerp(lerp(sootAt(a, h, part, i, j), sootAt(a, h, part, i + 1, j), fx_), lerp(sootAt(a, h, part, i, j + 1), sootAt(a, h, part, i + 1, j + 1), fx_), fy);
        for (int q = 0; q < 3; q++) v.c[q] = (uint8_t)(v.c[q] * (1 - .74f * k));
      }
    a.g[part].upload(o);
    a.stale[part] = false;
  }
  float sootAt(const Home &a, const Hamlet::House &h, int part, int i, int j) const {
    const int n = part < Hamlet::WALLS ? cols(h, part) : a.fa, m = part < Hamlet::WALLS ? a.rows : a.fb, k = cell(a, h, part, std::max(0, std::min(n - 1, i)), std::max(0, std::min(m - 1, j)));
    return k < 0 ? 0 : a.p[k].soot;
  }
  bool sooty(const Home &a, const Hamlet::House &h, int part, int i, int j) const {
    for (int y = -1; y < 2; y++)
      for (int x = -1; x < 2; x++)
        if (sootAt(a, h, part, i + x, j + y) > 0) return true;
    return false;
  }
  void walls(MB &m, const Hamlet::House &h, const Home &a, int part, int n) {
    using namespace Hamlet;
    const int c = cols(h, part);
    const float t = deep(part), CR = V / 4;
    const vec3 out = outward(part), al = along(part);
    auto P = [&](float x, float y, float d) { return on(h, part, x, y, d); };
    auto kindAt = [&](int i, int j) { const int k = cell(a, h, part, i, j); return k < 0 || a.p[k].gone ? -1 : (int)a.p[k].k; };
    auto was = [&](int i, int j) { const int k = cell(a, h, part, i, j); return k >= 0 && a.p[k].gone; };
    const bool inner = part == 4;
    const Kind own = inner ? INNER : BRICK;
    const bool frame = !inner && h.skin == 2;  // boards on studs: no bricks behind them
    const vec3 core = inner ? vec3{.62f, .58f, .50f} : frame ? vec3{.46f, .34f, .22f} : rgb(h.brick) * .9f;
    const Mat within = inner ? M_PLAIN : frame ? M_WOOD : M_BRICK;
    auto snap = [&](int i, int j, int q) { return .05f - .19f * Rng((unsigned)(i * 131 + j * 977 + q * 31 + part * 7919 + 5)).f(); };  // each board breaks where it likes
    for (int j = 0; j < a.rows; j++)
      for (int i = 0; i < c;) {
        if (kindAt(i, j) != own) { i++; continue; }
        const bool black = sooty(a, h, part, i, j);
        int e = i + 1;
        while (!black && e < c && kindAt(e, j) == own && !sooty(a, h, part, e, j)) e++;
        const bool lo = was(i - 1, j), hi = was(e, j);  // broken off there: every other course sticks out by half a brick
        for (int q = 0; q < 4; q++) {
          const float sh = inner ? (q & 1 ? .05f : -.04f) : q & 1 ? -U * .25f : 0, x0 = i * U + (!lo ? 0 : frame ? snap(i, j, q) : sh), x1 = e * U + (!hi ? 0 : frame ? -snap(e, j, q) : sh), y0 = j * V + q * CR, y1 = y0 + CR;
          const Finish room = j % ST == 0 && q < 2 ? S(0xe4dfd2, M_PLAIN, .45f, 0, CLEAN) : h.shop && j < 3 ? S(0x4c4034, M_PLAIN, .45f, 0, CLEAN) : S(rgb(h.plaster), M_PLAIN, .54f, 0, CLEAN);  // skirting board, in shops a dark dado, then the painted wall; from .55 on the shader takes it for an outer wall and stains it
          m.st = inner ? room : h.skin == 1 ? S(rgb(h.paint), M_PLAIN, .93f) : h.skin ? S(rgb(h.paint), M_WOOD, .72f) : S(rgb(h.brick), M_BRICK, .92f);
          if (inner || h.skin < 2) face(m, P(x0, y0, 0), P(x1, y0, 0), P(x1, y1, 0), P(x0, y1, 0), out);
          else {  // boards, each lapping over the one below
            face(m, P(x0, y0, -.024f), P(x1, y0, -.024f), P(x1, y1, -.004f), P(x0, y1, -.004f), norm(out + vec3{0, .18f, 0}));
            face(m, P(x0, y0, -.024f), P(x1, y0, -.024f), P(x1, y0, 0), P(x0, y0, 0), {0, -1, 0});
          }
          m.st = room;
          face(m, P(x0, y0, t), P(x1, y0, t), P(x1, y1, t), P(x0, y1, t), -out);
          m.st = S(core, within, .95f);
          for (int side = 0; side < 2; side++) {
            const int nb = side ? e : i - 1;
            const float x = side ? x1 : x0;
            const bool corner = part < 4 && (nb < 0 || nb >= c);
            if (!corner && kindAt(nb, j) == own) continue;
            if (corner && h.skin) m.st = h.skin == 1 ? S(rgb(h.paint), M_PLAIN, .93f) : S(0xe6e1d4, M_WOOD, .7f);
            face(m, P(x, y0, 0), P(x, y0, t), P(x, y1, t), P(x, y1, 0), al * (side ? 1.f : -1.f));
            if (!(side ? hi : lo)) continue;
            const float xb = x + (side ? -.24f : .24f);  // the ledges between the teeth
            m.st = frame ? S(core, M_WOOD, .95f) : S(vec3{.52f, .47f, .41f}, M_STONE, .95f);
            face(m, P(x, y1, 0), P(xb, y1, 0), P(xb, y1, t), P(x, y1, t), {0, 1, 0}), face(m, P(x, y0, 0), P(xb, y0, 0), P(xb, y0, t), P(x, y0, t), {0, -1, 0});
            m.st = S(core, within, .95f);
          }
        }
        for (int k = i; k < e; k++) {
          m.st = frame ? S(core, M_WOOD, .95f) : S((j == a.rows - 1 && !was(k, j + 1) ? vec3{.50f, .48f, .44f} : vec3{.52f, .45f, .38f}), M_STONE, .95f);
          if (kindAt(k, j + 1) != own) face(m, P(k * U, (j + 1) * V, 0), P((k + 1) * U, (j + 1) * V, 0), P((k + 1) * U, (j + 1) * V, t), P(k * U, (j + 1) * V, t), {0, 1, 0});
          if (j && kindAt(k, j - 1) != own) face(m, P(k * U, j * V, 0), P((k + 1) * U, j * V, 0), P((k + 1) * U, j * V, t), P(k * U, j * V, t), {0, -1, 0});
        }
        i = e;
      }
    auto bar = [&](float x0, float x1, float y0, float y1, float d0, float d1) {
      const vec3 A = P(x0, y0, d0), B = P(x1, y1, d1);
      m.bbox({std::min(A.x, B.x), y0, std::min(A.z, B.z)}, {std::max(A.x, B.x), y1, std::max(A.z, B.z)});
    };
    if (!inner && h.skin == 2)  // boards on edge cover the corners
      for (int j = 0; j < a.rows; j++)
        for (int e : {0, c - 1})
          if (kindAt(e, j) == BRICK) m.st = S(0xe6e1d4, M_WOOD, .7f), bar(e ? c * U - .11f : 0, e ? c * U : .11f, j * V, (j + 1) * V, -.034f, 0);
    if (!inner)  // cornice along the top
      for (int i = 0; i < c; i++)
        if (kindAt(i, a.rows - 1) == BRICK) m.st = S(0x8f8778, M_STONE, .9f), bar(i * U, (i + 1) * U, a.rows * V, a.rows * V + .07f, -.34f, t + .03f);
    if (!inner && part == h.front)
      for (int i = 0; i < c; i++)
        if (kindAt(i, a.rows - 1) == BRICK && kindAt(i, a.rows - 2) == BRICK) {
          const float x = i * U, y = a.rows * V;
          m.st = S(h.shop ? 0x4a5a4c : 0x8f8778, M_WOOD, .8f);
          bar(x, x + U, y - .07f, y, -.30f, 0), bar(x, x + U, y - .20f, y - .07f, -.16f, 0), bar(x, x + U, y - .46f, y - .20f, -.05f, 0), bar(x, x + U, y - .52f, y - .46f, -.09f, 0);
          for (int k = 0; k < 4; k++) bar(x + k * U / 4 + .02f, x + k * U / 4 + .08f, y - .17f, y - .09f, -.20f, -.16f);  // dentils
          if (!(i & 1)) bar(x + .15f, x + .30f, y - .44f, y - .07f, -.15f, -.05f), bar(x + .16f, x + .29f, y - .24f, y - .07f, -.27f, -.15f);  // brackets
        }
    for (const Piece &q : a.p) {
      if (q.gone || q.part != part || (q.k != WINDOW && q.k != DOOR)) continue;
      const float x0 = q.i * U, x1 = (q.i + q.w) * U, y0 = q.j * V, y1 = (q.j + q.h) * V, f = .055f;
      m.st = S(0xa39a88, M_STONE, .9f);
      if (q.k == WINDOW) bar(x0 - .08f, x1 + .08f, y0 - .09f, y0 + .02f, -.07f, t);
      bar(x0 - .10f, x1 + .10f, y1, y1 + .20f, -.035f, .02f);
      m.st = S((q.k == DOOR ? rgb(0x3a2a20) : h.shop && q.w > 2 ? rgb(0x2c3a34) : rgb(0xd9d3c4)), M_WOOD, .7f);
      bar(x0, x0 + f, y0, y1, .07f, .17f), bar(x1 - f, x1, y0, y1, .07f, .17f), bar(x0, x1, y1 - f, y1, .07f, .17f);
      if (q.k == DOOR) {  // its leaf hangs on a hinge: see leaves
        continue;
      }
      bar(x0, x1, y0 + .02f, y0 + .02f + f, .07f, .17f);
      if (q.w <= 2) bar(x0, x1, (y0 + y1) * .5f - .025f, (y0 + y1) * .5f + .025f, .08f, .15f);
      for (int i = 1; i < q.w / 2; i++) bar(x0 + (x1 - x0) * i / (q.w / 2) - .025f, x0 + (x1 - x0) * i / (q.w / 2) + .025f, y0, y1, .08f, .16f);
      m.st = S(0x9fb0ae, M_PANE, .04f, 0, .10f);
      Rng g(q.i * 91 + q.j * 7 + part);
      if (q.open)  // splinters stay in the putty. Blood owns intact glazing.
        for (int i = 0; i < 7 * q.w; i++) {
          const float u = g.f(), L = g.r(.04f, .24f), w = g.r(.03f, .09f);
          const bool side = i & 1;
          const float X = side ? (i & 2 ? x0 + f : x1 - f) : lerp(x0 + f, x1 - f, u), Y = side ? lerp(y0 + f, y1 - f, u) : i & 2 ? y0 + f : y1 - f;
          const vec2 in = side ? vec2{i & 2 ? 1.f : -1.f, 0} : vec2{0, i & 2 ? 1.f : -1.f}, tg{in.y, in.x};
          const vec3 A = P(X - tg.x * w, Y - tg.y * w, .12f), B = P(X + tg.x * w, Y + tg.y * w, .12f), C = P(X + in.x * L, Y + in.y * L, .12f);
          const uint32_t v = m.vert(A, out, {0, 0});
          m.vert(B, out, {0, 0}), m.vert(C, out, {0, 0});
          if (dot(cross(B - A, C - A), out) > 0) m.tri(v, v + 1, v + 2); else m.tri(v, v + 2, v + 1);
        }
    }
  }
  void floors(MB &m, const Hamlet::House &h, const Home &a, int part, int n) {
    using namespace Hamlet;
    const bool roof = part - WALLS == h.n - 1;
    const float y = level(part) + (roof ? .02f : 0), W_ = h.nx * U - T, D = h.nz * U - T;  // the roofing lies over the inner wall
    Rng g(part * 31 + n);
    if (part == WALLS)  // boards or tiles on the ground
      for (int j = 0; j < 4; j++)
        for (int i = 0; i < 4; i++) {
          m.st = S(h.shop ? 0x7a5636 : 0x6b4a2e, M_WOOD, .6f);
          const float x0 = lerp(T, W_, i / 4.f), x1 = lerp(T, W_, (i + 1) / 4.f), z0 = lerp(T, D, j / 4.f), z1 = lerp(T, D, (j + 1) / 4.f);
          m.quad({x0, .004f, z1}, {x1, .004f, z1}, {x1, .004f, z0}, {x0, .004f, z0});
        }
    for (int j = 0; j < a.fb; j++)
      for (int i = 0; i < a.fa; i++) {
        const float x0 = std::max(T, i * FU), x1 = std::min(W_, (i + 1) * FU), z0 = std::max(T, j * FU), z1 = std::min(D, (j + 1) * FU), j1 = g.r(.08f, .34f), j2 = g.r(.08f, .34f), bend = g.r(-.10f, .02f);
        const int k = cell(a, h, part, i, j);
        if (k < 0 || a.p[k].gone || x1 <= x0 || z1 <= z0) continue;
        m.st = roof ? S(vec3{.13f, .125f, .12f}, M_ROOF, .95f) : S(vec3{.40f, .27f, .17f}, M_WOOD, .6f);
        m.quad({x0, y, z1}, {x1, y, z1}, {x1, y, z0}, {x0, y, z0});
        m.st = S(0xe6e4de, M_PLAIN, .54f, 0, CLEAN);
        m.quad({x0, y - FT, z0}, {x1, y - FT, z0}, {x1, y - FT, z1}, {x0, y - FT, z1});
        const bool l = solidAt(a, h, part, i - 1, j) || i == 0, r_ = solidAt(a, h, part, i + 1, j) || i == a.fa - 1, b = solidAt(a, h, part, i, j - 1) || j == 0, f = solidAt(a, h, part, i, j + 1) || j == a.fb - 1;
        if (l && r_ && b && f) continue;
        m.st = S(vec3{.52f, .38f, .24f}, M_WOOD, .85f);
        for (float z : {z0 + .22f, z0 + .67f})  // joists, broken off unevenly
          if (z < z1 && (!l || !r_)) m.bbox({x0 - (l ? 0 : j1), y - FT + .015f, z - .022f}, {x1 + (r_ ? 0 : j2), y - .02f, z + .022f});
        for (int q = 0; q < 6; q++) {  // boards
          const float u = lerp(z0, z1, q / 6.f), w = (z1 - z0) / 6 - .008f;
          if (!l) m.bbox({x0 - g.r(.02f, .22f), y - .022f, u}, {x0, y - .001f, u + w});
          if (!r_) m.bbox({x1, y - .022f, u}, {x1 + g.r(.02f, .22f), y - .001f, u + w});
        }
        if (!b) m.bbox({x0, y - FT + .01f, z0}, {x1, y - .003f, z0 + .03f});
        if (!f) m.bbox({x0, y - FT + .01f, z1 - .03f}, {x1, y - .003f, z1});
      }
  }
  void gables(MB &m, const Hamlet::House &h, const Home &a, int part, int n) {
    using namespace Hamlet;
    const float W_ = h.nx * U, D = h.nz * U, y0 = level(part), TH = .10f;
    const vec3 tint = rgb(n ? 0x4a3a34 : 0x3d4348);
    const Finish trim = S(0xe6e1d4, M_WOOD, .7f), skin = S(rgb(h.paint), M_WOOD, .72f);
    Rng g(900 + n);
    auto up = [&](float z) { return y0 + slope(h, z); };
    auto plank = [&](float x0, float x1, float za, float zb, float over, float under) {  // a board that follows the slope
      const vec3 A{x0, up(za) + over, za}, B{x1, up(za) + over, za}, C{x1, up(zb) + over, zb}, E{x0, up(zb) + over, zb}, d{0, over - under, 0};
      const vec3 nrm = norm(vec3{0, 1, za + zb < D ? -PITCH : PITCH}), f{0, 0, zb > za ? 1.f : -1.f};
      face(m, A, B, C, E, nrm), face(m, A - d, B - d, C - d, E - d, -nrm);
      face(m, A, A - d, E - d, E, {-1, 0, 0}), face(m, B, B - d, C - d, C, {1, 0, 0});
      face(m, A, B, B - d, A - d, -f), face(m, E, C, C - d, E - d, f);
    };
    for (const Piece &q : a.p) {
      if (q.part != part || q.gone) continue;
      const bool l = q.i == 0, r_ = q.i == a.fa - 1;
      const float x0 = l ? -VERGE : q.i * FU, x1 = r_ ? W_ + VERGE : (q.i + 1) * FU, c0 = q.j * FU, c1 = std::min(D, (q.j + 1) * FU);
      for (int e = 0; e < 2; e++) {  // a piece under the ridge has a share in both slopes
        const float za = e ? std::max(c0, D * .5f) : c0, zb = e ? c1 : std::min(c1, D * .5f);
        if (zb - za < .01f) continue;
        const float lo = e ? (q.j == a.fb - 1 ? D + EAVE : zb) : (q.j ? za : -EAVE), hi = e ? za : zb;  // towards the eave, towards the ridge
        const vec3 nrm = norm(vec3{0, 1, e ? PITCH : -PITCH}), down{0, 0, e ? 1.f : -1.f};
        m.st = S(vec3{.50f, .37f, .24f}, M_WOOD, .9f);
        face(m, {x0, up(lo) - .02f, lo}, {x1, up(lo) - .02f, lo}, {x1, up(hi) - .02f, hi}, {x0, up(hi) - .02f, hi}, -nrm);
        for (int k = 0; k < 2; k++) plank(q.i * FU + .20f + k * .45f, q.i * FU + .245f + k * .45f, lo, hi, -.02f, -.02f - TH);  // rafters
        const int rows = std::max(1, (int)(fabsf(hi - lo) / .165f + .5f));
        for (int c = 0; c < rows; c++) {  // shingles, each course lapping over the one below, joints staggered
          const float u = lerp(lo, hi, (float)c / rows), v = lerp(lo, hi, (c + 1.f) / rows);
          const int w = std::max(3, (int)((x1 - x0) / .28f + .5f));
          for (int k = 0; k <= w; k++) {
            const float s = (c & 1) ? .5f : 0, p = std::max(x0, lerp(x0, x1, (k - s) / w)), t = std::min(x1, lerp(x0, x1, (k + 1 - s) / w));
            if (t - p < .005f) continue;
            const float lift = .022f + g.r(0, .006f);
            m.st = S(tint * g.r(.74f, 1.22f), M_ROOF, .92f);
            face(m, {p + .003f, up(u) + lift, u}, {t - .003f, up(u) + lift, u}, {t - .003f, up(v) + .004f, v}, {p + .003f, up(v) + .004f, v}, nrm);
            m.st = S(tint * .45f, M_ROOF, .95f);
            face(m, {p, up(u) + lift, u}, {t, up(u) + lift, u}, {t, up(u) - .02f, u}, {p, up(u) - .02f, u}, down);
          }
        }
        if (fabsf(hi - D * .5f) < .01f) m.st = S(tint * .8f, M_ROOF, .92f), plank(x0, x1, D * .5f - (e ? -.15f : .15f), D * .5f, .045f, .015f);  // ridge
        if (lo < 0 || lo > D) {  // fascia and gutter
          const float z = lo, s = e ? 1.f : -1.f;
          m.st = trim, m.bbox({x0, up(z) - .19f, std::min(z, z - s * .025f)}, {x1, up(z) - .005f, std::max(z, z - s * .025f)});
          m.st = trim, m.quad({x0, up(z) - .19f, e ? D : z}, {x1, up(z) - .19f, e ? D : z}, {x1, up(z) - .19f, e ? z : 0}, {x0, up(z) - .19f, e ? z : 0}), m.quad({x0, up(z) - .19f, e ? z : 0}, {x1, up(z) - .19f, e ? z : 0}, {x1, up(z) - .19f, e ? D : z}, {x0, up(z) - .19f, e ? D : z});
          m.st = S(0xb8bab6, M_METAL, .5f), m.cyl({x0, up(z) - .06f, z + s * .06f}, {x1, up(z) - .06f, z + s * .06f}, .055f, .055f, 10);
        }
        for (int side = 0; side < 2; side++) {
          if (!(side ? r_ : l)) continue;
          const float X = side ? W_ : 0, V_ = side ? x1 : x0;
          m.st = trim, plank(std::min(V_, V_ + (side ? -.03f : .03f)), std::max(V_, V_ + (side ? -.03f : .03f)), lo, hi, .012f, -.19f);
          const vec3 out{side ? 1.f : -1.f, 0, 0};
          auto edge = [&](float y) { const float z = (y - y0 - 2 * V - .09f) / PITCH; return e ? std::min(za + (zb - za), D - z) : std::max(za, z); };
          const float foot = y0 + 2 * V;
          for (int c = 0; foot + c * V / 4 < up(hi); c++) {  // the gable wall in the same boards as the house
            const float b0 = foot + c * V / 4, b1 = std::min(b0 + V / 4, up(hi)), u = edge(b0), v = edge(b1);
            m.st = skin;
            face(m, {X + out.x * .024f, b0, u}, {X + out.x * .024f, b0, hi}, {X + out.x * .004f, b1, hi}, {X + out.x * .004f, b1, v}, norm(out + vec3{0, .18f, 0}));
            m.st = S(vec3{.55f, .42f, .28f}, M_WOOD, .9f), face(m, {X, b0, u}, {X, b0, hi}, {X, b1, hi}, {X, b1, v}, -out);
          }
        }
      }
      if ((l || r_) && c0 < D * .5f && c1 >= D * .5f - .01f) {  // a vent high up in the gable
        const float X = r_ ? W_ : 0, s = r_ ? 1.f : -1.f, y = up(D * .5f) - 1.15f, z = D * .5f;
        m.st = trim, m.box({X + s * .03f, y + .30f, z}, {.02f, .33f, .25f});
        for (int k = 0; k < 7; k++) m.st = S(k & 1 ? 0xc9c4b6 : 0x3a3834, M_WOOD, .8f), m.box({X + s * .052f, y + .06f + k * .08f, z}, {.012f, .032f, .20f});
      }
    }
  }
  static void flight(MB &m) {  // up along +z, a metre wide
    const float H = Hamlet::ST * Hamlet::V;
    const int n = 14;
    for (int i = 0; i < n; i++) {
      const float y = H * (i + 1) / n, z = RUN * i / n, d = RUN / n;
      m.st = S(0x6b4a2e, M_WOOD, .55f), m.bbox({.03f, y - .035f, z - .025f}, {.97f, y, z + d});
      m.st = S(0xd8d2c4, M_PAINT, .7f), m.bbox({.05f, y - H / n, z}, {.95f, y - .035f, z + .02f});
      m.st = S(0xd8d2c4, M_WOOD, .7f), m.bbox({.045f, y, z + d * .4f}, {.075f, y + .86f, z + d * .4f + .03f});
    }
    for (int i = 0; i < 2; i++) {  // the strings and the rail follow the slope
      const mat4 keep = m.X;
      m.X = m.X * mTrans({i ? .975f : .015f, H * .5f - .06f, RUN * .5f}) * mQuat(qaxis({1, 0, 0}, -atan2f(H, RUN)));
      m.st = S(0xd8d2c4, M_WOOD, .7f), m.box({0, 0, 0}, {.018f, .15f, len(vec3{0, H, RUN}) * .5f});
      if (!i) m.st = S(0x4a2f1c, M_WOOD, .4f), m.roundBox({.045f, .80f, 0}, {.032f, .025f, len(vec3{0, H, RUN}) * .5f}, .012f);
      m.X = keep;
    }
  }
  void shapes() {
    if(gSmallBlock && !cabinLeaf.n) {
      mesh_Command cmd[64];
      int count=bloodCall<grid_cabin_leaf>(cmd,std::size(cmd));
      if(count<=0 || size_t(count)>std::size(cmd)) std::abort();
      Cottage::upload(cabinLeaf,[&](mesh_Vertex *v,size_t nv,uint32_t *idx,size_t ni){
        return bloodCall<grid_mesh_build>(cmd,count,v,nv,idx,ni);
      },[](mesh_Vertex*,size_t){return true;});
    }
    if (shape[0].n) return;
    for (int k = 0; k < 2; k++) {
      Mesh o;
      MB m(&o);
      k ? dsDoorSplintered(m, 3) : dsHouseDoor(m);
      (k ? tornMesh : leafMesh).upload(o);
    }
    {
      Mesh o;
      MB m(&o);
      dsYardGate(m);
      gateMesh.upload(o);
    }
    for (int k = 0; k < GOODS; k++) {
      Mesh o;
      MB m(&o);
      if (k >= AWNING) {
        if (k == AWNING || k == CANOPY) BlockFront::awning(m, k == AWNING ? 0x1f4a38 : 0x7a1f1c);
        else if (k < GOOSE) BlockFront::board(m, Kit::tShop.empty() ? vec4{0, 0, 1, 1} : Kit::tShop[(k * 5 + 1) % (int)Kit::tShop.size()], 0x2c211a);
        else if (k == GOOSE) BlockFront::lamp(m);
        else if (k < COOLER) BlockFront::flowers(m, k);
        else if (k == COOLER) BlockFront::cooler(m);
        else if (k < ESCAPE) BlockFront::pipe(m, k == SHOE);
        else if (k < CANOPY) BlockFront::escape(m, k == FLIGHT);
        else k == STUMP ? dsTreeStumpG(m, 3) : k == OLDBENCH ? dsParkBenchOld(m, 3) : k == BROKEN ? dsFenceBroken(m, 3) : k == STONES ? dsRoadBlock(m, 3) : k == FIREWOOD ? dsFirewood(m, 3) : k >= PENDANT ? BlockFront::pendant(m, k == PENDANT_ON) : k == ROBE ? dsWardrobe(m) : k == WASHER ? dsWasher(m) : k == PIANO ? dsPiano(m) : k == GAS ? dsPropaneTank(m) : k == LUMBER ? dsLumberStack(m, 3) : k == TARP ? dsTarpCar(m, 3) : k == SCAFF ? dsScaffoldBay(m, 3) : k == GENSET ? dsGenerator(m, 3) : k == TUBS ? dsShopPlanters(m, 3) : k == HOTDOG ? dsHotdogCart(m) : k == BARRIER ? dsRoadworkSet(m, 3) : k == SCOOTER ? dsScooterParked(m, 3) : k == BIKES ? dsBikeRack(m, 3) : k == MIXER ? dsCementMixer(m, 3) : k == BRICKS ? dsBrickPallet(m, 3) : k == PORCH ? dsPorch(m) : k == PICKET ? dsPicketFence(m, 3) : k == AERIAL ? dsRoofAerial(m) : k == TANK ? dsRoofTank(m) : k == ROLLS ? dsFabricShelf(m) : k == RACK ? dsClothesRack(m) : k == DUMMY ? dsMannequin(m) : k == CASE ? dsPawnCase(m) : k == JUKE ? dsJukebox(m) : k == VEND ? dsVending(m) : k == PAPERS ? dsNewspaperPile(m, 7) : k == RUG ? dsRug(m, 7) : k == LINE ? dsClothesline(m, 7) : k == VEG ? dsVegetableBed(m, 7) : k == WORKS ? dsRoadworks(m, 7) : dsWallThing(m, k == TOOLS);
        good[k].upload(o);
        continue;
      }
      k == 0 ? dsKitchen(m) : k == 1 ? dsDining(m) : k == 2 ? dsWorkbench(m) : k == TELLY ? dsTv(m) : k == TILL ? dsCounter(m, 7) : k == BIKE ? dsBike(m, 0x1f5a3c) : k == BED ? dsBed(m, 0x4a6076) : k == BOOKS ? dsBookcase(m, 7) : k == CHEST ? dsDresser(m) : k == FRIDGE ? dsFridge(m) : k == LAMP ? dsFloorLamp(m) : k == BASIN ? dsBath(m) : k == STACK ? dsChimney(m) : k == GRILL ? dsBarbecue(m) : k == SWING ? dsSwing(m) : flight(m);
      good[k].upload(o);
    }
    for (int k=0;k<Cottage::Count;k++) {
      Mesh o;
      MB m(&o);
      if (!NightMesh::append<grid_cottage_model>(m,123u,k,Hamlet::ST*Hamlet::V,RUN)) std::abort();
      detail[k].upload(o);
    }
    Rng q(5);
    for (int k = 0; k < SHAPES; k++) {
      Mesh o;
      MB m(&o);
      const vec3 w{1, 1, 1};
      if (k==SOUND_BOARD || k==PIANO_BENCH) {
        if (!NightMesh::append<grid_cottage_model>(m,123u,5+k-SOUND_BOARD,Hamlet::ST*Hamlet::V,RUN)) std::abort();
      }
      else if (k < 4) {  // two bricks wide, four courses high, some corners missing: half extents .22 .15 .11
        for (int c = 0; c < 4; c++)
          for (int i = 0; i < 2; i++) {
            if (q.chance(.14f)) continue;
            m.st = S(w * q.r(.72f, 1.15f) * .82f, M_BRICK, .95f, 0, .5f);
            m.box({(i - .5f) * .2255f + (c & 1 ? .056f : -.056f) + q.r(-.004f, .004f), (c - 1.5f) * .0755f, q.r(-.006f, .006f)}, {q.r(.085f, .107f), .0325f, q.r(.095f, .11f)});
          }
        m.st = S(w * vec3{.95f, 1.25f, 1.4f}, M_STONE, .95f);
        m.box({0, 0, 0}, {.17f, .13f, .092f});
      } else if (k < 6) {  // one brick, or half of one
        m.st = S(w * .85f, M_BRICK, .95f, 0, .5f);
        Wrecker::clod(m, {k == 4 ? 1.f : .7f, 1, 1}, .22f, q);
      } else if (k == 6) {  // plaster on its laths
        m.st = S(w, M_PLAIN, .95f);
        Wrecker::clod(m, {1, 1, 1}, .40f, q);
      } else if (k == 13) {
        m.st = S(w, M_ROCK, .95f);
        Wrecker::clod(m, {1, 1, 1}, .45f, q);
      } else if (k < 10) {  // boards and beams, splintered at the ends
        m.st = S(w, M_WOOD, .85f);
        const int n = k == 7 ? 3 : 1;
        for (int i = 0; i < n; i++) {
          const float z0 = -1 + 2.f * i / n, z1 = z0 + 2.f / n - (n > 1 ? .03f : 0), e0 = q.r(.70f, .98f), e1 = q.r(.70f, .98f);
          m.bbox({-e0, -1, z0}, {e1, 1, z1});
          for (int s = 0; s < 3; s++) {
            const float a = lerp(z0, z1, s / 3.f), b = lerp(z0, z1, (s + 1) / 3.f);
            m.bbox({-e0 - q.r(.02f, .28f), -.7f, a}, {-e0, .7f, b}), m.bbox({e1, -.7f, a}, {e1 + q.r(.02f, .28f), .7f, b});
          }
        }
      } else {  // glass
        m.st = S(w * .8f, M_METAL, .08f, 0, .1f);
        const vec3 A{-1, 0, q.r(-1, 0)}, B{q.r(.2f, 1), 0, 1}, C{q.r(.2f, 1), 0, -1}, up{0, 1, 0};
        m.quad(A + up, B + up, C + up, C + up), m.quad(A - up, C - up, B - up, B - up);
      }
      shape[k].upload(o);
    }
  }
  void draw(const View &v) {
    if (!gBlock) return;
    shapes();
    for (int n = gSmallBlock ? Cottage::HOUSE : 0; n < Hamlet::HOUSES; n++) {
      const mat4 X = mTrans(Hamlet::origin(Hamlet::HOUSE[n]));
      for (int k = 0; k < Hamlet::WALLS + Hamlet::HOUSE[n].n; k++) {
        if(gSmallBlock) {
          R.cabinCenter=Hamlet::origin(Hamlet::HOUSE[n])+vec3{5.41f,3.4f,3.45f};
          R.cabinCasters[k]=&home[n].g[k];
          R.cabinDirty|=home[n].stale[k];
        }
        if (home[n].stale[k]) picture(n, k);
        if (home[n].g[k].n) R.inst(&home[n].g[k], X, {1, 1, 1, 1});
      }
    }
    for (const Leaf &l : leaf) {
      if (!l.on || len(l.c - v.eye) > 120) continue;
      if (l.gate) {
        R.inst(&gateMesh, mTrans(l.c) * mQuat(l.q) * mTrans({-.5f, -.575f, 0}));
        continue;
      }
      const mat4 X = mTrans(l.c) * mQuat(l.q) * mTrans({-LEAFW, -LEAFH, 0});
      mat4 Y = l.torn ? X * mYaw(PI * -.5f) : X;
      const int wide = l.torn ? 8 : 0;  // the leaf runs along z in one mesh, along x in the other
      if(!gSmallBlock || l.torn) for (int i = 0; i < 3; i++) Y.m[wide + i] *= .85f;
      R.inst(l.torn ? &tornMesh : gSmallBlock ? &cabinLeaf : &leafMesh, Y, {l.tint.x, l.tint.y, l.tint.z, 1});
      if (len(l.c - v.eye) < 30)
        for (const vec3 &h : l.hole) {
          mat4 H = mTrans(l.c) * mQuat(l.q) * mTrans({h.x, h.y, 0});
          const vec3 s{.011f, .012f, .0255f};
          for (int i = 0; i < 3; i++) H.m[i] *= s.x, H.m[4 + i] *= s.y, H.m[8 + i] *= s.z;
          R.inst(&shape[7], H, {.012f, .009f, .007f, -2});
        }
    }
    if (floorDirty) bakeFloor();
    const vec3 base=Hamlet::origin(Hamlet::HOUSE[Cottage::HOUSE]);
    R.inst(&cottageFloor,mTrans(base));
    const bool dark = gEnv.night() > .35f;
    const auto &site=Cottage::site;
    const auto eye=Cottage::vec(v.eye-base);
    const auto &house=home[site.lot];
    const int pane=cell(house,Hamlet::HOUSE[site.lot],site.wall,site.col,site.row);
    const bool blocked=pane>=0 && !house.p[pane].gone && !house.p[pane].open;
    const auto visit=bloodCall<grid_cottage_view>(&eye,Hamlet::U,Hamlet::T,dark,blocked);
    const auto rug=base+Cottage::host(visit.rug);
    if (visit.show) R.inst(&detail[Cottage::Runner],mAt(rug,visit.angle));
    Cottage::light(rug,visit.spill);
    for (const Thing &t : thing) {
      if (!t.on || len(t.p - v.eye) > 90) continue;
      const mat4 X=mAt(t.p,t.yaw);
      if (t.lot==Cottage::HOUSE) {
        const auto draw=bloodCall<grid_cottage_draw>(t.mesh,t.lamp,t.home>=0,dot(t.p-v.eye,t.p-v.eye),dark);
        if (draw.detail>=Cottage::Count || unsigned(draw.model)>=GOODS) std::abort();
        R.inst(draw.detail>=0 ? &detail[draw.detail] : &good[draw.model],X);
        Cottage::light(t.p,draw.light);
        continue;
      }
      const bool lit=dark && t.lamp && (t.mesh!=PENDANT || t.home>=0);
      R.inst(&good[lit && t.mesh==PENDANT ? PENDANT_ON : t.mesh],X);
      if (lit && t.lamp == 3) R.light(t.p + vec3{0, 1.45f, 0}, vec3{1, .66f, .36f} * 1.6f, 4.5f);
      else if (lit) R.light(t.p - vec3{0, .66f, 0}, t.lamp == 2 ? vec3{1, .86f, .66f} * 5.f : vec3{1, .72f, .44f} * 6.f, 8.f);
    }
    for (const Bit &b : bit) {
      if (!b.on || len(b.c - v.eye) > (len(b.h) < .12f ? 45.f : 170.f)) continue;
      mat4 X = mTrans(b.c) * mQuat(b.q);
      if (b.shape == SOUND_BOARD || b.shape == PIANO_BENCH) {
        R.inst(&shape[b.shape],X);
        continue;
      }
      const vec3 s = b.shape < 4 ? vec3{1, 1, 1} : b.h;
      for (int i = 0; i < 3; i++) X.m[i] *= s.x, X.m[4 + i] *= s.y, X.m[8 + i] *= s.z;
      R.inst(&shape[b.shape], X, {b.col.x, b.col.y, b.col.z, -2});
    }
  }

  // ---- the course of things ----
  void step(float dt) {
    if (!gBlock) return;
    dustLeft = std::max(dustLeft, 3);
    for (int n = gSmallBlock ? Cottage::HOUSE : 0; n < Hamlet::HOUSES; n++) {
      Home &a = home[n];
      if (a.hurt)
        for (size_t k = 0; k < a.p.size(); k++)
          if (const Piece q = a.p[k]; !q.gone && q.due > 0 && gTime >= q.due) release(n, (int)k, q.kick);
      if (a.shaken) a.shaken = false, settle(n);
      if (a.unfit || a.sol0 < 0 || a.sol0 >= (int)W.sol.size() || W.sol[a.sol0].F != Hamlet::code(n, 0, 0)) fit(n);
    }
    move(dt);
    drift(dt);
    things(dt);
    gas(dt);
  }
  void renew() { W.renew({Hamlet::CX, NJ_Y, Hamlet::CZ}, Hamlet::CX - Hamlet::HX, Hamlet::CX + Hamlet::HX, Hamlet::CZ - Hamlet::HZ, Hamlet::CZ + Hamlet::HZ); }
  float oldHour=0,oldRain=0,oldWet=0,oldFog=0;
  void start(bool small=false) {
    if (!gBlock) war.stop(), war.pack();
    police.clear();
    stopDrivers();
    gSmallBlock=small;
    gBlock = true;
    if(small && Cottage::HOUSE!=Hamlet::HOUSES-1) std::abort();
    if(!small) walkways();
    for (Bit &b : bit) b = Bit();
    puff.clear();
    for (int n = gSmallBlock ? Cottage::HOUSE : 0; n < Hamlet::HOUSES; n++) home[n].sol0 = -1, plan(n);
    solids();
    furnish();  // after the walls: it hangs things on them
    floorDirty=true;
    renew();
    for (int n = gSmallBlock ? Cottage::HOUSE : 0; n < Hamlet::HOUSES; n++) fit(n);
    park();
    hero.equipStarterKit();
    hero.ammo[WP_RPG] = std::max(hero.ammo[WP_RPG], 12), hero.nades = std::max(hero.nades, 12);
    if(small) {
      oldHour=gEnv.hour; oldRain=gEnv.rain; oldWet=gEnv.wet; oldFog=gEnv.fog;
      gEnv.hour=17.1f;
      gEnv.rain=gEnv.wet=gEnv.fog=0;
      const auto &s=Hamlet::sample;
      auto at=[](mesh_V3 p){
        float x=Hamlet::CX+p.x,z=Hamlet::CZ+p.z;
        return vec3{x,terrainY(x,z)+p.y,z};
      };
      player.toFoot(at(s.spawn),s.yaw);
      life.me=hero.p;
      life.reset();
      for(int i=0;i<NPC_N;++i) if(life.npc[i].on) life.drop(i);
      for(auto &f:life.fig) f.link=-1;
      Rng rng(110);
      int i=life.hire(citizenLook(rng),at(s.walker),s.face);
      if(i>=0) life.npc[i].dir=yawDir(s.face);
    } else {
      startDrivers();
      player.toFoot({Hamlet::CX - 11.6f, Hamlet::BASE+.02f, Hamlet::CZ + 5.65f}, PI+.29f);
    }
    mcam.yaw = hero.yaw, mcam.pitch = 0;
  }
  void stop(bool quit = false) {
    if (!gBlock) return;
    stopDrivers();
    if(gSmallBlock.exchange(false)) {
      gEnv.hour=oldHour; gEnv.rain=oldRain; gEnv.wet=oldWet; gEnv.fog=oldFog;
      for(int i=0;i<NPC_N;++i) if(life.npc[i].on) life.drop(i);
      for(auto &c:cars.v) if(c.on && Hamlet::inside(c.p.x,c.p.z)) c.on=false;
    }
    gBlock = false;
    war.unpack();
    if (quit) return;
    for (Bit &b : bit) b.on = false;
    puff.clear(), R.dust.clear();
    renew();
    W.stream(war.home, {0, 0, 0}, true);
    player.toFoot(war.home, war.homeYaw);
    mcam.yaw = war.homeYaw, mcam.pitch = 0;
  }
};
static BlockTown block;
static void blockShot(int solid, vec3 at, vec3 d, float dmg) { block.shot(solid, at, d, dmg); }
static void blockThrough(vec3 o, vec3 d, float t, float dmg) { block.through(o, d, t, dmg); }
static bool blockPane(int solid, vec3 at, vec3 v) { return block.pane(solid, at, v); }
