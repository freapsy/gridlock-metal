// ============================================================================
//  6b. BODIES
//     Real people out of assets/people.bin (tools/people.py, MakeHuman, CC0):
//     body, suit, shoes and hair are bent over the 23 joints of a Skel on the
//     CPU, into the same mesh as everything else that moves. The pictures
//     belong to the renderer (makePeople); the game paints them.
// ============================================================================
#include <compression.h>
enum BoneId { B_PELVIS, B_SPINE, B_CHEST, B_NECK, B_HEAD, B_ARM, B_SIDE = 23, B_N = 51 };  // then for each side:
enum BoneOf { BO_UARM, BO_FARM, BO_FARM2, BO_HAND, BO_FINGER, BO_THIGH = 19, BO_SHIN, BO_FOOT, BO_TOE };  // five fingers of three bones, the thumb first
enum BodySlot { BS_SKIN, BS_TOP, BS_PANTS, BS_SHOE, BS_HAIR, BS_FIXED, BS_EYE, BS_BROW, BS_LASH, BS_TOP2, BS_GUN, BS_N };
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wc23-extensions"
alignas(8) static const unsigned char HERO_BODY_0[] = {
#embed "hero_body_0.bin"
}, HERO_BODY_3[] = {
#embed "hero_body_3.bin"
}, HERO_HUMAN[] = {  // human_v2/game.py
#embed "hero_human.bin"
}, FRAU_HUMAN[] = {
#embed "frau_human.bin"
};
#pragma clang diagnostic pop
struct Bodies {
  // What a face can do, tools/people.py MOODS: every point of the head knows where each of them would take it, and they add up.
  enum Mood { MO_FEAR, MO_PAIN, MO_ANGER, MO_DEAD, MO_BLINK, MO_TALK, MO_N };
  struct Face {
    float w[MO_N] = {}, glance = 0, lift = 0;  // glance, lift: metres that the eyes are turned to the side and up
    vec3 target{};  // world point on a screen or page, reconstructed from the recorded pose
    float focus = 0;
  };
  struct Shift {
    uint16_t i;
    int8_t d[MO_N][3];  // 1/4000 m
  };
  static_assert(sizeof(Shift) == 20, "written by tools/people.py");
  typedef float f4 __attribute__((ext_vector_type(4)));
  struct BVtx {
    int16_t p[3];
    uint16_t uv[2];
    int8_t n[3];
    uint8_t layer, slot, pad, b[4], w[4];
  };
  static_assert(sizeof(BVtx) == 24, "written by tools/people.py");
  struct Part {
    std::vector<BVtx> v;
    std::vector<uint16_t> i;
    std::vector<Shift> x;
  };
  struct Piece {
    int id;
    Part lod[3], fine;  // fine: grown locks for a face right before the eye
  };
  struct Body {
    bool fem;
    vec3 eyePivot{};  // centre of the right eye at rest, mirrored for the left
    float eyeRadius = .0157f;
    vec3 a[B_N], e[B_N];  // where the bones begin and end at rest: x to the front, y up, z to the right, between the hips
    std::vector<Piece> suit, shoe, hair;
    Part beard[2];        // grown, for a face right before the eye: full, and only round the mouth
    Part bare;            // the whole body in sports shorts (koerper.py)
    Part brow, hairs, arm, cap, crop, stubble;  // hairs: brows and lashes one by one; arm: bare arms; cap: recessed dark under-scalp for human_v2; crop: his short sides and back
    float sole;
    Part man;                    // the one he plays: a body of his own (human_v2), put under the clothes by dressed()
    std::vector<uint16_t> far[3];  // and the shorter orders for some steps away
    static constexpr int DT = 64, DE = 32;
    float dome[DE + 1][DT];  // how far the head reaches from domeAt() in each direction, hollows and ears drawn over as cloth does it: what a hat is pulled over
    vec3 domeAt() const { return e[B_HEAD] + vec3{-.075f, .025f, 0}; }
    float reach(vec3 d) const {
      const float t = atan2f(d.z, d.x) / TAU * DT + DT, h = clampf((asinf(clampf(d.y / std::max(len(d), 1e-6f), -1, 1)) + .6f) / (PI / 2 + .6f) * DE, 0, DE - .001f);
      const int i = (int)t, j = (int)h;
      return lerp(lerp(dome[j][i % DT], dome[j][(i + 1) % DT], t - i), lerp(dome[j + 1][i % DT], dome[j + 1][(i + 1) % DT], t - i), h - j);
    }
  };
  mat4 headX;       // of whoever was drawn last: from his eyes at rest into the world, for his hat
  int headOf = 0;   // and which body he has
  struct Rot {
    vec3 x, y, z;
    vec3 operator*(vec3 v) const { return x * v.x + y * v.y + z * v.z; }
  };
  struct Aff {
    Rot r;
    vec3 t;
    vec3 operator*(vec3 v) const { return r * v + t; }
  };
  std::vector<Body> body;
  vec3 eye;  // of the camera, set by Game::draw

  static Rot mul(const Rot &a, const Rot &b) { return {a * b.x, a * b.y, a * b.z}; }
  static Rot flip(const Rot &a) { return {{a.x.x, a.y.x, a.z.x}, {a.x.y, a.y.y, a.z.y}, {a.x.z, a.y.z, a.z.z}}; }
  static Rot turn(vec3 k, float a) {
    const float c = cosf(a), s = sinf(a);
    auto f = [&](vec3 v) { return v * c + cross(k, v) * s + k * (dot(k, v) * (1 - c)); };
    return {f({1, 0, 0}), f({0, 1, 0}), f({0, 0, 1})};
  }
  static Rot arc(vec3 a, vec3 b) {  // the shortest way from one direction to another
    vec3 k = cross(a, b);
    const float s = len(k), c = dot(a, b);
    if (s < 1e-4f) return c > 0 ? Rot{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}} : turn(norm(cross(a, fabsf(a.y) < .9f ? vec3{0, 1, 0} : vec3{1, 0, 0})), PI);
    return turn(k / s, atan2f(s, c));
  }
  static Rot stretch(const Rot &r, vec3 a, float k) {  // r, after a stretch by k along a
    vec3 q = (r * a) * (k - 1);
    return {r.x + q * a.x, r.y + q * a.y, r.z + q * a.z};
  }
  static Aff about(const Rot &r, vec3 rest, vec3 at) { return {r, at - r * rest}; }

  std::vector<Part> gun;   // GunPart
  std::vector<Part> prop;  // hydrant, trash can, bag of rubbish, each once in full and once for a few steps away
  enum GunPart { GU_FRAME, GU_SLIDE, GU_MAG, GU_HAMMER, GU_TRIGGER, GU_BAT, GU_RIFLE, GU_BOLT, GU_COCK, GU_RTRIGGER, GU_SCOPE, GU_LENS, GU_ROUND, GU_WRAP, GU_SMG, GU_SMAG, GU_SBOLT, GU_PUMP, GU_FOREND, GU_WHOLE, GU_N = GU_WHOLE + 5 };
  static std::vector<uint8_t> unpack(const char *name) { return unpack(slurp(assetPath(name))); }
  static std::vector<uint8_t> unpack(const std::string &s) {
    uint32_t n = 0;
    if (s.size() > 8) memcpy(&n, s.data(), 4);
    std::vector<uint8_t> raw(n);
    // COMPRESSION_ZLIB is the bare stream: past the two bytes of zlib's header
    if (n && compression_decode_buffer(raw.data(), n, (const uint8_t *)s.data() + 6, s.size() - 6, nullptr, COMPRESSION_ZLIB) != n) raw.clear();
    return raw;
  }
  // One explicitly selected female look. Keep the historical body IDs (including
  // body.back() for first person) and all their outfit caches in their old order.
  Body beach{};
  std::vector<Part> beachParts, beachFar, beachLocks;
  bool loadBeach() {
    auto bytes = unpack(std::string((const char *)FRAU_HUMAN, sizeof FRAU_HUMAN));
    if (bytes.size() < 28 || memcmp(bytes.data(), "FR03", 4)) return false;
    size_t off = 4;
    auto read = [&](void *to, size_t length) {
      if (length > bytes.size() - off) return false;
      if (length) memcpy(to, bytes.data() + off, length);
      off += length;
      return true;
    };
    uint32_t joints, count;
    if (!read(&joints, 4) || joints != B_N || !read(&count, 4) || count == 0 || count > 64) return false;
    if (!read(&beach.eyePivot, 12) || !read(&beach.eyeRadius, 4)) return false;
    beach.fem = true;
    beach.sole = 0;
    for (int i = 0; i < B_N; ++i)
      if (!read(&beach.a[i], 12) || !read(&beach.e[i], 12)) return false;
    std::vector<Part> pieces, distant, locks;
    unsigned complete = 0;
    for (uint32_t piece = 0; piece < count; ++piece) {
      Part q;
      uint32_t id, nv, ni, nx;
      if (!read(&id, 4) || (id >= 32 ? (id < 36 || id > 39) : (id & 15u) > 10) || !read(&nv, 4) || !nv || nv > 65535 ||
          !read(&ni, 4) || !ni || ni % 3 || ni > 2000000 || !read(&nx, 4) || nx > nv) return false;
      q.v.resize(nv), q.i.resize(ni), q.x.resize(nx);
      if (!read(q.v.data(), nv * sizeof(BVtx)) || !read(q.i.data(), ni * 2) ||
          !read(q.x.data(), nx * sizeof(Shift))) return false;
      for (auto k : q.i) if (k >= nv) return false;
      for (const auto &x : q.x) if (x.i >= nv) return false;
      for (const BVtx &v : q.v) {
        if (id == 0) beach.sole = std::min(beach.sole, v.p[1] / 20000.f);
        if (v.slot >= BS_N || v.layer < 204 || v.layer > 215) return false;
        int total = 0;
        for (int j = 0; j < 4; ++j) {
          if (v.b[j] >= B_N) return false;
          total += v.w[j];
        }
        if (total != 255) return false;
        const bool ok = (id & 15u) ? v.layer == 205+(id & 15u) : v.layer == 204 || v.layer == 205;
        if (!ok) return false;
      }
      if (id >= 32) complete |= 1u << (id-36);
      (id >= 32 ? locks : id < 16 ? pieces : distant).emplace_back(std::move(q));
    }
    if (off != bytes.size() || pieces.empty() || distant.empty() || beach.sole > -.5f) return false;
    if (complete != 15u) return false;
    beachLocks = std::move(locks);
    beachFar = std::move(distant);
    beachParts = std::move(pieces);
    return true;
  }
  bool load() {
    std::vector<uint8_t> raw = unpack("people.bin"), arms = unpack("guns.bin"), things = unpack("props.bin");
    if (raw.empty()) return false;
    const uint8_t *p = raw.data();
    auto get = [&](void *to, size_t k) { memcpy(to, p, k), p += k; };
    auto u32 = [&] {
      uint32_t x;
      get(&x, 4);
      return x;
    };
    auto part = [&](Part &q) {
      q.v.resize(u32());
      q.i.resize(u32());
      q.x.resize(u32());
      get(q.v.data(), q.v.size() * sizeof(BVtx));
      get(q.i.data(), q.i.size() * 2);
      get(q.x.data(), q.x.size() * sizeof(Shift));
    };
    auto pieces = [&](std::vector<Piece> &l, int k, bool id) {
      l.resize(k);
      for (int i = 0; i < k; i++) {
        l[i].id = id ? (int)u32() : i;
        for (auto &q : l[i].lod) part(q);
      }
    };
    if (u32() != 0x324c5050) return false;  // "PPL2"
    body.resize(u32());
    if (u32() != B_N) return body.clear(), false;
    u32();
    const int shoes = u32();
    u32();
    Body his;
    const auto finish = [&](Body &b) {
      const Skull sk = skull(b);
      bloodCall<grid_hair_dome>(sk.data(), sk.size(), vec(b.e[B_HEAD]), &b.dome[0][0], sizeof b.dome / 4);
      // Fit p = centre + radius * normal once per head. The smaller heads have smaller eyes.
      vec3 sumP{}, sumN{};
      float pn = 0, nn = 0, points = 0;
      for (const BVtx &v : b.suit[0].lod[0].v) if (v.slot == BS_EYE && v.p[2] > 0) {
        const vec3 p = rest(v) - b.e[B_HEAD], n = vec3{(float)v.n[0], (float)v.n[1], (float)v.n[2]} / 127.f;
        sumP += p, sumN += n, pn += dot(p, n), nn += dot(n, n), points++;
      }
      if (points > 0) {
        const float variance = nn - dot(sumN, sumN) / points;
        if (variance > .001f) b.eyeRadius = clampf((pn - dot(sumP, sumN) / points) / variance, .012f, .018f);
        b.eyePivot = b.e[B_HEAD] + (sumP - sumN * b.eyeRadius) / points;
      }
      for (Piece &h : b.hair)
        if (h.id != HA_BRAID && h.id != HA_TAIL && (b.fem || h.id >= HA_SHORT1)) {
          if (h.id >= HA_SHORT1) hairline(b, h);
          grow(b, sk, h.id, h.fine, 1), grow(b, sk, h.id, h.lod[0], .42f);
        }
      if (!b.fem) growBeard(b, sk, b.beard[0], false), growBeard(b, sk, b.beard[1], true);
      lashes(b);
      b.sole = 1e9f;
      for (auto &v : b.shoe[0].lod[0].v) b.sole = std::min(b.sole, v.p[1] / 20000.f);
    };
    for (Body &b : body) {
      b.fem = u32();
      const int ns = u32(), nh = u32();
      for (int k = 0; k < B_N; k++) get(&b.a[k], 12), get(&b.e[k], 12);
      pieces(b.suit, ns, true);
      pieces(b.shoe, shoes, false);
      pieces(b.hair, nh, true);
      part(b.brow);
      part(b.arm);
      if (&b == body.data()) his = b;
      for (Piece &s : b.suit) dentition(s.lod[0], b.e[B_HEAD]);
      if (const int k = (int)(&b - body.data()); k == 0 || k == 3) {
        const std::vector<uint8_t> own = unpack(k ? std::string((const char *)HERO_BODY_3, sizeof HERO_BODY_3) : std::string((const char *)HERO_BODY_0, sizeof HERO_BODY_0));
        const uint8_t *rest = std::exchange(p, own.data());
        part(b.bare), p = rest;
        const auto size = bloodCall<grid_body_sculpt_size>(Bodies::raw(b.bare.v), b.bare.v.size(), b.bare.i.data(), b.bare.i.size());
        Part fine;  // the grimaces stay with the points they had: those keep their numbers
        fine.v.resize(size.v), fine.i.resize(size.i), fine.x = b.bare.x;
        bloodCall<grid_body_sculpt>(Bodies::raw(b.bare.v), b.bare.v.size(), b.bare.i.data(), b.bare.i.size(), bones(b), B_N, Bodies::raw(fine.v), fine.v.size(), fine.i.data(), fine.i.size());
        b.bare = std::move(fine);
        dentition(b.bare, b.e[B_HEAD]);
      }
      finish(b);
    }
    adopt(his, finish);
    if (!loadBeach()) return false;
    if (!arms.empty()) {
      p = arms.data() + 4;
      gun.resize(u32());
      for (auto &q : gun) part(q);
    }
    if (!things.empty()) {
      p = things.data() + 4;
      prop.resize(u32());
      for (auto &q : prop) part(q);
    }
    return true;
  }

  // The one he plays gets the body of human_v2 (game.py laid it into the rest pose of body 0): hair, beard and lashes grow on that head, its arms are what he sees of himself.
  template <class F> void adopt(Body &b, F &&finish) {
    const std::vector<uint8_t> own = unpack(std::string((const char *)HERO_HUMAN, sizeof HERO_HUMAN));
    if (own.empty()) return;
    const uint8_t *p = own.data();
    const auto get = [&](void *to, size_t k) { memcpy(to, p, k), p += k; };
    uint32_t n[3];
    get(n, sizeof n);
    Part &m = b.man;
    m.v.resize(n[0]), m.i.resize(n[1]), m.x.resize(n[2]);
    get(m.v.data(), m.v.size() * sizeof(BVtx)), get(m.i.data(), m.i.size() * 2), get(m.x.data(), m.x.size() * sizeof(Shift));
    Part before = m;  // the same with the places of the old picture, by which hair is grown
    for (BVtx &v : before.v) {
      uint16_t uv[2];
      get(uv, 4);
      if (v.slot == BS_SKIN) memcpy(v.uv, uv, 4), v.layer = 0;
    }
    for (auto &q : b.far) {
      uint32_t k;
      get(&k, 4);
      q.resize(k), get(q.data(), k * 2);
    }
    const auto limb = [](const BVtx &v) { return v.b[0] >= B_ARM && (v.b[0] - B_ARM) % B_SIDE < BO_THIGH; };
    b.arm = Part(), b.bare = m;
    std::vector<int> at(m.v.size(), -1);
    for (size_t k = 0; k + 2 < m.i.size(); k += 3)
      if (limb(m.v[m.i[k]]) && limb(m.v[m.i[k + 1]]) && limb(m.v[m.i[k + 2]]))
        for (int j = 0; j < 3; j++) {
          int &o = at[m.i[k + j]];
          if (o < 0) o = (int)b.arm.v.size(), b.arm.v.push_back(m.v[m.i[k + j]]);
          b.arm.i.push_back((uint16_t)o);
        }
    {  // sports shorts with plane-clipped waist and hem so edges follow exact lines
      constexpr int yHi = 1500, yLo = -3400;  // match game.py (.075, -.17) * 20000
      const size_t n0 = b.bare.v.size();
      auto pushOut = [](BVtx v) {
        v.slot = BS_PANTS, v.layer = 10;
        for (int j = 0; j < 3; j++) v.p[j] = (int16_t)clampf(v.p[j] + v.n[j] * 80.f / 127.f, -32767.f, 32767.f);
        return v;
      };
      auto inShorts = [&](uint16_t k) { return (b.bare.v[k].pad & 1) && b.bare.v[k].p[1] <= yHi && b.bare.v[k].p[1] >= yLo; };
      std::vector<uint8_t> onBorder(n0, 0);
      std::vector<int> pantOf(n0, -1);
      for (size_t k = 0; k + 2 < b.bare.i.size(); k += 3) {
        const uint16_t a = b.bare.i[k], c = b.bare.i[k + 1], d = b.bare.i[k + 2];
        if (!((b.bare.v[a].pad | b.bare.v[c].pad | b.bare.v[d].pad) & 1)) continue;
        if (!(inShorts(a) && inShorts(c) && inShorts(d))) onBorder[a] = onBorder[c] = onBorder[d] = 1;
      }
      for (size_t i = 0; i < n0; i++)  // mutate interior shorts verts in place to stay under 65535
        if ((b.bare.v[i].pad & 1) && !onBorder[i]) b.bare.v[i] = pushOut(b.bare.v[i]), pantOf[i] = (int)i;
      auto pantV = [&](uint16_t i) -> uint16_t {
        if (i >= n0) return i;
        if (pantOf[i] < 0 && b.bare.v.size() < 65534) pantOf[i] = (int)b.bare.v.size(), b.bare.v.push_back(pushOut(b.bare.v[i]));
        return pantOf[i] >= 0 ? (uint16_t)pantOf[i] : i;
      };
      std::map<uint64_t, std::pair<uint16_t, uint16_t>> cuts;
      auto splitEdge = [&](uint16_t u, uint16_t v, int yCut) -> std::pair<uint16_t, uint16_t> {
        const uint64_t key = (uint64_t)std::min(u, v) | ((uint64_t)std::max(u, v) << 16) | ((uint64_t)(yCut == yHi) << 32);
        if (auto it = cuts.find(key); it != cuts.end()) return it->second;
        if (b.bare.v.size() + 2 > 65534) return {u, pantV(u)};
        const BVtx &A = b.bare.v[u], &B = b.bare.v[v];
        const float t = clampf((float)(yCut - A.p[1]) / (float)(B.p[1] - A.p[1] ? B.p[1] - A.p[1] : 1), 0.f, 1.f);
        BVtx s = t < .5f ? A : B;
        s.slot = BS_SKIN, s.pad &= ~1;
        s.p[0] = (int16_t)lerp((float)A.p[0], (float)B.p[0], t), s.p[1] = (int16_t)yCut, s.p[2] = (int16_t)lerp((float)A.p[2], (float)B.p[2], t);
        for (int j = 0; j < 2; j++) s.uv[j] = (uint16_t)lerp((float)A.uv[j], (float)B.uv[j], t);
        const vec3 nn = norm(lerp(vec3{(float)A.n[0], (float)A.n[1], (float)A.n[2]}, vec3{(float)B.n[0], (float)B.n[1], (float)B.n[2]}, t));
        s.n[0] = (int8_t)(nn.x * 127.f), s.n[1] = (int8_t)(nn.y * 127.f), s.n[2] = (int8_t)(nn.z * 127.f);
        const uint16_t si = (uint16_t)b.bare.v.size(), pi = (uint16_t)(si + 1);
        b.bare.v.push_back(s), b.bare.v.push_back(pushOut(s));
        return cuts[key] = {si, pi};
      };
      std::vector<uint16_t> outI;
      outI.reserve(b.bare.i.size() + 2048);
      auto hem = [&](std::pair<uint16_t, uint16_t> e0, std::pair<uint16_t, uint16_t> e1, float up) {
        if (e0.first == e1.first || e0.second == e1.second || e0.first == e0.second) return;
        const bool fl = cross(rest(b.bare.v[e1.first]) - rest(b.bare.v[e0.first]), rest(b.bare.v[e1.second]) - rest(b.bare.v[e0.first])).y * up < 0;
        const uint16_t s0 = e0.first, s1 = e1.first, p0 = e0.second, p1 = e1.second;
        if (fl) outI.insert(outI.end(), {s1, s0, p1, p1, s0, p0});  // pants verts last for flat vId
        else outI.insert(outI.end(), {s0, s1, p1, s0, p1, p0});
      };
      auto clip = [&](const std::pair<uint16_t, uint16_t> t[3], int yCut, bool below, std::vector<std::pair<uint16_t, uint16_t>> &inT, std::vector<std::pair<uint16_t, uint16_t>> &outT) {
        bool ok[3];
        int nIn = 0;
        for (int j = 0; j < 3; j++) {
          const int y = b.bare.v[t[j].first].p[1];
          ok[j] = below ? y <= yCut : y >= yCut;
          nIn += ok[j];
        }
        if (nIn == 3) { inT.insert(inT.end(), t, t + 3); return; }
        if (nIn == 0) { outT.insert(outT.end(), t, t + 3); return; }
        int r = 0;
        while (nIn == 1 ? !ok[r] : ok[r]) r++;
        const auto v0 = t[r], v1 = t[(r + 1) % 3], v2 = t[(r + 2) % 3];
        if (nIn == 1) {
          const auto a = splitEdge(v0.first, v1.first, yCut), c = splitEdge(v0.first, v2.first, yCut);
          inT.insert(inT.end(), {v0, a, c});
          outT.insert(outT.end(), {a, v1, v2, a, v2, c});
          hem(a, c, below ? 1.f : -1.f);
        } else {
          const auto a = splitEdge(v1.first, v0.first, yCut), c = splitEdge(v2.first, v0.first, yCut);
          inT.insert(inT.end(), {v1, v2, c, v1, c, a});
          outT.insert(outT.end(), {v0, a, c});
          hem(c, a, below ? 1.f : -1.f);
        }
      };
      for (size_t k = 0; k + 2 < b.bare.i.size(); k += 3) {
        const uint16_t ia = b.bare.i[k], ib = b.bare.i[k + 1], ic = b.bare.i[k + 2];
        if (!((b.bare.v[ia].pad | b.bare.v[ib].pad | b.bare.v[ic].pad) & 1)) { outI.insert(outI.end(), {ia, ib, ic}); continue; }
        if (inShorts(ia) && inShorts(ib) && inShorts(ic)) { outI.insert(outI.end(), {pantV(ia), pantV(ib), pantV(ic)}); continue; }
        const std::pair<uint16_t, uint16_t> tri[3] = {{ia, pantV(ia)}, {ib, pantV(ib)}, {ic, pantV(ic)}};
        std::vector<std::pair<uint16_t, uint16_t>> mid, hiOut, loIn, loOut;
        clip(tri, yHi, true, mid, hiOut);
        for (size_t q = 0; q + 2 < mid.size(); q += 3) clip(&mid[q], yLo, false, loIn, loOut);
        for (const auto &v : hiOut) outI.push_back(v.first);
        for (const auto &v : loOut) outI.push_back(v.first);
        for (const auto &v : loIn) outI.push_back(v.second);
      }
      b.bare.i = std::move(outI);
    }
    Part worn = dress(b.suit[0].lod[0], before, before.i);
    std::swap(b.suit[0].lod[0], worn), finish(b), std::swap(b.suit[0].lod[0], worn);
    {  // hero short hair: denser growth, visible roots, wider strands, recessed under-scalp cap (human_v2 skips painted scalp stubble)
      std::swap(b.suit[0].lod[0], worn);
      const Skull sk = skull(b);
      const vec3 ep = b.eyePivot;
      {  // own Part from 3D b.man coords (immune to legacy UV seams), tucked well behind the front wisps
        b.cap = Part();
        std::vector<int> map(b.man.v.size(), -1);
        for (size_t k = 0; k + 2 < b.man.i.size() && b.cap.v.size() + 3 < 65534; k += 3) {
          const uint16_t id[3] = {b.man.i[k], b.man.i[k + 1], b.man.i[k + 2]};
          bool ok = true;
          for (uint16_t vi : id) {
            const BVtx &sv = b.man.v[vi];
            const vec3 q = rest(sv) - vec3{ep.x, ep.y, 0};
            if (sv.slot != BS_SKIN || q.y < -.065f || hairIn(rest(sv), ep) < -.004f) ok = false;
          }
          if (!ok) continue;
          for (uint16_t vi : id)
            if (map[vi] < 0) {
              if (b.cap.v.size() >= 65534) { ok = false; break; }
              BVtx cv = b.man.v[vi];
              cv.slot = BS_HAIR, cv.layer = 253;
              const vec3 q = rest(cv) - vec3{ep.x, ep.y, 0};
              cv.uv[0] = (uint16_t)(clampf((q.z + q.y * .7f + .2f) * 2.f, 0.f, 1.f) * 65535.f), cv.uv[1] = (uint16_t)(smooth(.001f, .021f, hairIn(rest(cv), ep)) * 65535.f);  // across the strands, cover
              for (int j = 0; j < 3; j++) cv.p[j] = (int16_t)clampf(cv.p[j] - cv.n[j] * 24.f / 127.f, -32767.f, 32767.f);  // +0.6 mm after body_skin's +1.8 mm
              map[vi] = (int)b.cap.v.size(), b.cap.v.push_back(cv);
            }
          if (ok) for (uint16_t vi : id) b.cap.i.push_back((uint16_t)map[vi]);
        }
      }
      for (Piece &h : b.hair)
        if (h.id == HA_SHORT1 || h.id == HA_SHORT2 || h.id == HA_SHORT4) {
          if (h.id == HA_SHORT1) {  // the cut he wears
            crop(b, sk, ep, h.fine);
            continue;
          }
          grow(b, sk, h.id, h.fine, 1.25f);
          for (size_t k = 0; k + 1 < h.fine.v.size(); k += 2) {
            BVtx &a = h.fine.v[k], &c = h.fine.v[k + 1];
            if (a.layer != 255 || c.layer != 255) continue;
            for (BVtx *pv : {&a, &c}) pv->uv[1] = (uint16_t)((.24f + .76f * (pv->uv[1] / 65535.f)) * 65535.f);  // clear renderer.h root fade
            for (int j = 0; j < 3; j++) {
              const float mid = (a.p[j] + c.p[j]) * .5f, half = (c.p[j] - a.p[j]) * .725f;
              a.p[j] = (int16_t)clampf(mid - half, -32767.f, 32767.f), c.p[j] = (int16_t)clampf(mid + half, -32767.f, 32767.f);
            }
          }
          std::vector<uint16_t> keep;
          keep.reserve(h.fine.i.size());
          for (size_t k = 0; k + 2 < h.fine.i.size(); k += 3) {
            bool bad = false;
            for (int j = 0; j < 3; j++) {
              const vec3 p = rest(h.fine.v[h.fine.i[k + j]]);
              if (p.y < ep.y - .075f && p.x > ep.x - .095f) bad = true;  // drop stray ribbons below ear/jaw
            }
            for (size_t q = h.fine.i[k] / 12 * 12, n = 0; n < 12 && q + n < h.fine.v.size() && !bad; n++) {  // a strand that dips into the temple or the forehead goes as a whole
              const vec3 p = rest(h.fine.v[q + n]);
              if ((p.y < ep.y + .046f && p.x > ep.x - .055f) || (p.y >= ep.y + .046f && hairIn(p, ep) < -.003f)) bad = true;
            }
            if (!bad) keep.insert(keep.end(), h.fine.i.begin() + k, h.fine.i.begin() + k + 3);
          }
          h.fine.i = std::move(keep);
        }
      std::swap(b.suit[0].lod[0], worn);
    }
    {  // lashes on the rim of the new lids
      std::vector<vec3> triSkin, triEye;
      const vec3 ep = b.eyePivot;
      for (size_t k = 0; k + 2 < b.man.i.size(); k += 3) {
        const BVtx &a = b.man.v[b.man.i[k]], &c = b.man.v[b.man.i[k + 1]], &d = b.man.v[b.man.i[k + 2]];
        const vec3 pa = rest(a);
        if (pa.x < ep.x - .06f || pa.y < ep.y - .03f || pa.y > ep.y + .06f || fabsf(pa.z) > .08f) continue;
        if (a.slot == BS_EYE) triEye.push_back(pa), triEye.push_back(rest(c)), triEye.push_back(rest(d));
        else if (a.slot == BS_SKIN) triSkin.push_back(pa), triSkin.push_back(rest(c)), triSkin.push_back(rest(d));
      }
      auto frontOf = [](const std::vector<vec3> &tri, float y, float z) {
        float best = -1e9f;
        for (size_t t = 0; t + 2 < tri.size(); t += 3) {
          const vec3 a = tri[t], e = tri[t + 1] - a, f = tri[t + 2] - a;
          const float den = e.y * f.z - f.y * e.z;
          if (fabsf(den) < 1e-12f) continue;
          const float u = ((y - a.y) * f.z - f.y * (z - a.z)) / den, v = (e.y * (z - a.z) - (y - a.y) * e.z) / den;
          if (u >= 0 && v >= 0 && u + v <= 1) best = std::max(best, a.x + e.x * u + f.x * v);
        }
        return best;
      };
      auto putP = [](BVtx &vj, vec3 p) {
        vj.p[0] = (int16_t)clampf(p.x * 20000.f, -32767.f, 32767.f);
        vj.p[1] = (int16_t)clampf(p.y * 20000.f, -32767.f, 32767.f);
        vj.p[2] = (int16_t)clampf(p.z * 20000.f, -32767.f, 32767.f);
      };
      // His brows are painted hair by hair (human_v2/paint.c). His lashes grow here: round the rim of the open eye, in tufts, the upper ones
      // short and nearly straight, the lower ones sparse, all leaning towards the corners (menschen/04 and 18 among the references).
      b.hairs = Part();
      Rng r(77), keep(77);
      for (int s = 0; s < 2; s++) {
        const float sd = s ? 1.f : -1.f, zc = sd * (fabsf(ep.z) + .001f);
        const int M = 160;
        vec3 rim[M];  // seen from the front, from the temple over the upper lid to the nose and back below
        for (int k = 0; k < M; k++) {
          const float th = TAU * k / M, y = sinf(th), zz = cosf(th) * sd;
          float in = 0, out = .024f;
          for (int it = 0; it < 12; it++) {
            const float m = (in + out) * .5f;
            if (frontOf(triEye, ep.y + y * m, zc + zz * m) > frontOf(triSkin, ep.y + y * m, zc + zz * m)) in = m;
            else out = m;
          }
          out += y > 0 ? .0004f : .0011f;  // below, the wet edge of the lid stays free
          rim[k] = {0, ep.y + y * out, zc + zz * out};
          rim[k].x = frontOf(triSkin, rim[k].y, rim[k].z);
        }
        for (int up = 1; up >= 0; up--) {
          const int from = up ? 159 : 150, to = up ? 236 : 90, step = up ? 1 : -1;
          std::vector<vec3> line;
          for (int k = from; k != to; k += step)
            if (rim[k % M].x > ep.x - .05f) line.push_back(rim[k % M]);
          if (line.size() < 8) continue;
          std::vector<float> at{0};
          for (size_t k = 1; k < line.size(); k++) at.push_back(at.back() + len(line[k] - line[k - 1]));
          const int tufts = up ? 24 : 13, each = up ? 3 : 2;
          for (int t = 0; t < tufts; t++) {
            const float ut = (t + r.r(.2f, .8f)) / tufts, lean = r.r(-.17f, .17f), grown = r.r(.72f, 1.10f);
            for (int h = 0; h < each * 2; h++) {  // each hair twice, crosswise: a single ribbon vanishes when seen edge-on
              if (h % 2 == 0) keep = r;
              else r = keep;
              const float off = (h / 2 - (each - 1) * .5f) / each, u = clampf(ut + off * 1.05f / tufts, 0.f, 1.f), want = u * at.back();
              size_t k = 1;
              while (k + 1 < at.size() && at[k] < want) k++;
              const vec3 root = line[k - 1] + (line[k] - line[k - 1]) * clampf((want - at[k - 1]) / std::max(at[k] - at[k - 1], 1e-6f), 0.f, 1.f);
              const float full = smooth(0.f, .22f, u) * .40f + .60f - .40f * smooth(.60f, 1.f, u);  // a man's: even, no wing at the temple
              const float L = (up ? .0062f : .0032f) * full * grown * r.r(.86f, 1.06f);
              const float fan = sd * ((.46f - u) * (up ? .70f : .55f) + lean - off * .13f);  // the tips of a tuft meet
              const float w = (up ? .00012f : .00010f) * r.r(.85f, 1.15f);
              size_t near = 0;
              float best = 1e9f;
              for (size_t q = 0; q < b.man.v.size(); q++)
                if (b.man.v[q].slot == BS_SKIN) {
                  const vec3 d = rest(b.man.v[q]) - root;
                  if (dot(d, d) < best) best = dot(d, d), near = q;
                }
              const uint16_t k0 = (uint16_t)b.hairs.v.size();
              auto curve = [&](float g) {
                return up ? root + vec3{.80f * g - .12f * g * g, .02f * g + .26f * g * g, fan * g} * L : root + vec3{.72f * g - .22f * g * g, -.42f * g - .30f * g * g, fan * g} * L;
              };
              for (int c = 0; c < 9; c++) {
                const float g = (c / 2) * .25f;
                const vec3 dir = norm(curve(g + .05f) - curve(g - .05f)), side = norm(cross(dir, h % 2 ? vec3{0, 0, 1} : vec3{0, 1, .01f}));
                BVtx q{};
                putP(q, curve(g) + side * (c == 8 ? 0.f : (c & 1 ? w : -w) * (1.f - .75f * g)));
                q.uv[0] = q.uv[1] = 32768, q.n[0] = 113, q.n[1] = 57, q.layer = 254, q.slot = BS_LASH;
                memcpy(q.b, b.man.v[near].b, 4), memcpy(q.w, b.man.v[near].w, 4);
                b.hairs.v.push_back(q);
              }
              for (int c = 0; c < 6; c += 2)  // both sides: one is turned away from half of all cameras
                for (int j : {0, 1, 3, 0, 3, 2, 0, 3, 1, 0, 2, 3}) b.hairs.i.push_back((uint16_t)(k0 + c + j));
              for (int j : {6, 7, 8, 6, 8, 7}) b.hairs.i.push_back((uint16_t)(k0 + j));
              for (size_t q = 0, n = b.man.x.size(); q < n; q++)
                if (b.man.x[q].i == near)
                  for (int c = 0; c < 9; c++) b.hairs.x.push_back(b.man.x[q]), b.hairs.x.back().i = (uint16_t)(k0 + c);
            }
          }
        }
      }
    }
    {  // the short new hairs along the hairline, one by one
      const vec3 ep = b.eyePivot;
      Rng r(131);
      std::vector<std::vector<uint32_t>> moods_(b.man.v.size());  // what each point of the skin does in a grimace: its hairs do the same
      for (uint32_t q = 0; q < b.man.x.size(); q++) moods_[b.man.x[q].i].push_back(q);
      auto sprout = [&](size_t k, vec3 root, vec3 nn, vec3 d, float L, float w, float lift, float turn, float longer) {
        const vec3 bend = cross(nn, d) * turn, side = norm(cross(nn, d));
        const uint16_t k0 = (uint16_t)b.hairs.v.size(), at = b.man.i[k];
        L *= longer;
        for (int c = 0; c < 7; c++) {
          const float g = (c / 2) / 3.f;
          const vec3 p = root + (d * g + bend * (g * g) + nn * (lift * g - lift * .65f * g * g)) * L + side * (c == 6 ? 0.f : (c & 1 ? w : -w) * (1 - .7f * g)) - nn * .0018f;  // body_skin lifts hair by 1.8 mm
          BVtx q = b.man.v[at];
          q.p[0] = (int16_t)(p.x * 20000.f), q.p[1] = (int16_t)(p.y * 20000.f), q.p[2] = (int16_t)(p.z * 20000.f);
          q.uv[0] = q.uv[1] = 32768, q.layer = 254, q.slot = BS_HAIR;
          b.hairs.v.push_back(q);
          for (uint32_t m : moods_[at]) b.hairs.x.push_back(b.man.x[m]), b.hairs.x.back().i = (uint16_t)(k0 + c);
        }
        for (int c = 0; c < 4; c += 2)
          for (int j : {0, 1, 3, 0, 3, 2, 0, 3, 1, 0, 2, 3}) b.hairs.i.push_back((uint16_t)(k0 + c + j));
        for (int j : {4, 5, 6, 4, 6, 5}) b.hairs.i.push_back((uint16_t)(k0 + j));
      };
      // His brows: hairs that stand up at the nose, lie outwards along the arch and close over it from above and below; between them the finer ones of paint.c.
      for (size_t k = 0; k + 2 < b.man.i.size(); k += 3) {
        const BVtx *t[3] = {&b.man.v[b.man.i[k]], &b.man.v[b.man.i[k + 1]], &b.man.v[b.man.i[k + 2]]};
        if (t[0]->slot != BS_SKIN) continue;
        const vec3 a = rest(*t[0]), e = rest(*t[1]) - a, f = rest(*t[2]) - a;
        if (a.x < ep.x - .02f || a.y < ep.y + .004f || a.y > ep.y + .042f || fabsf(a.z) > .068f) continue;
        for (int n = (int)(len(cross(e, f)) * .5f * 1500000.f + r.r(0.f, 1.f)); n > 0 && b.hairs.v.size() < 60000; n--) {
          float u = r.r(0.f, 1.f), v = r.r(0.f, 1.f);
          if (u + v > 1) u = 1 - u, v = 1 - v;
          const vec3 root = a + e * u + f * v, nn = norm(vec3{(float)t[0]->n[0], (float)t[0]->n[1], (float)t[0]->n[2]});
          const float sd = root.z < 0 ? -1.f : 1.f, x = (fabsf(root.z) / 1.053f - .0105f) / .0415f, c = clampf(x, 0.f, 1.f);  // along the brow, as in paint.c
          const float off = (root.y - ep.y) / 1.053f + 1.5792f + (sd < 0 ? BROW_L : BROW_R) - (1.5968f + .0062f * sinf(c * 2.2f)), wide = .0060f * (1.f - .55f * c * c);
          const float full = smooth(-.10f, .16f, x) * smooth(1.10f, .55f, x) * smooth(1.05f, .45f, fabsf(off) / wide);
          if (r.r(0.f, 1.f) > full) continue;
          const float lean = 1.25f + (.12f - 1.25f) * smooth(0.f, .50f, x) - .65f * off / wide * smooth(.08f, .4f, x) + r.r(-.30f, .30f) - .15f * smooth(.6f, 1.f, x);
          vec3 d = vec3{0, lean, sd};
          d = norm(d - nn * dot(d, nn));
          sprout(k, root, nn, d, (.0072f - .0026f * smooth(.5f, 1.f, x)) * r.r(.65f, 1.15f), r.r(.00005f, .00008f), .20f, sd * r.r(-.30f, .10f), 1.f);
        }
      }
      for (size_t k = 0; k + 2 < b.man.i.size(); k += 3) {
        const BVtx *t[3] = {&b.man.v[b.man.i[k]], &b.man.v[b.man.i[k + 1]], &b.man.v[b.man.i[k + 2]]};
        if (t[0]->slot != BS_SKIN) continue;
        const vec3 a = rest(*t[0]), e = rest(*t[1]) - a, f = rest(*t[2]) - a;
        const float in = hairIn(a, ep);
        const bool side_ = a.x < ep.x - .040f && a.x > ep.x - .080f && a.y < ep.y + .055f;  // here nothing longer hangs over them
        if (in < (side_ ? -.010f : -.007f) || in > (side_ ? .026f : .013f) || (a.y < ep.y - .020f && a.x > ep.x - .090f)) continue;
        const float want = len(cross(e, f)) * .5f * 620000.f * smooth(side_ ? -.010f : -.007f, .003f, in) * (side_ ? .85f : .75f);  // hairs per square metre
        for (int n = (int)(want + r.r(0.f, 1.f)); n > 0 && b.hairs.v.size() < 60000; n--) {
          float u = r.r(0.f, 1.f), v = r.r(0.f, 1.f);
          if (u + v > 1) u = 1 - u, v = 1 - v;
          const vec3 root = a + e * u + f * v, nn = norm(vec3{(float)t[0]->n[0], (float)t[0]->n[1], (float)t[0]->n[2]});
          const float sd = root.z < 0 ? -1.f : 1.f, down = smooth(.058f, .040f, root.y - ep.y), L = (.005f + (side_ ? .009f : .014f) * smooth(-.006f, .012f, in)) * r.r(.6f, 1.3f);
          vec3 d = vec3{-.60f, .50f, sd * .55f} * (1 - down) + vec3{-.55f, -.80f, 0} * down + vec3{r.r(-.3f, .3f), r.r(-.3f, .3f), r.r(-.3f, .3f)};
          d = norm(d - nn * dot(d, nn));
          sprout(k, root, nn, d, L, r.r(.00006f, .00010f), .16f, r.r(-.25f, .25f), down > .5f ? 1.35f : 1.f);
        }
      }
    }
    if (b.eyeRadius > 0) {  // three days unshaven: each hair a splinter of two millimetres, thick on lip and chin, thin on the cheek, none along the edge of the lip
      const vec3 ep = b.eyePivot;
      Rng r(577);
      std::vector<std::vector<uint32_t>> moods_(b.man.v.size());
      for (uint32_t q = 0; q < b.man.x.size(); q++) moods_[b.man.x[q].i].push_back(q);
      for (size_t k = 0; k + 2 < b.man.i.size(); k += 3) {
        const BVtx *t[3] = {&b.man.v[b.man.i[k]], &b.man.v[b.man.i[k + 1]], &b.man.v[b.man.i[k + 2]]};
        if (t[0]->slot != BS_SKIN) continue;
        const vec3 a = rest(*t[0]), e = rest(*t[1]) - a, f = rest(*t[2]) - a, nn = norm(vec3{(float)t[0]->n[0], (float)t[0]->n[1], (float)t[0]->n[2]});
        const float az = fabsf(a.z) / 1.053f, y = (a.y - ep.y) / 1.053f + 1.5792f, x = (a.x - ep.x) / 1.053f + .1203f;  // in the measure of paint.c
        if (y > 1.545f || y < 1.425f || x < .012f || az > .080f) continue;
        const float mx = std::min(az / .0282f, 1.f), arch = powf(1 - mx * mx, .75f), over = y - (1.5078f + .0100f * arch), under = 1.5068f - .0078f * arch - y;
        if (az < .030f && x > .10f && over < .0022f && under < .0022f) continue;  // the lips
        if (az < .020f && x < .125f && y > 1.480f) continue;                      // inside the mouth
        const float lip = smooth(.040f, .026f, az) * smooth(1.505f, 1.512f, y) * smooth(1.533f, 1.526f, y), chin = smooth(.034f, .018f, az) * smooth(1.500f, 1.494f, y) * smooth(1.450f, 1.462f, y);
        const float line = 1.520f + .022f * smooth(.075f, .030f, x), cheek = smooth(line, line - .016f, y) * smooth(1.440f, 1.462f, y) * smooth(.020f, .040f, x) * smooth(.012f, .030f, az), throat = .45f * smooth(1.428f, 1.440f, y) * smooth(1.470f, 1.455f, y) * smooth(.045f, .065f, x);
        const float want = len(cross(e, f)) * .5f * 780000.f * std::min(1.f, std::max(std::max(lip, chin), std::max(.62f * cheek, throat)));
        for (int n = (int)(want + r.r(0.f, 1.f)); n > 0 && b.stubble.v.size() + 3 < 65000; n--) {
          float u = r.r(0.f, 1.f), v = r.r(0.f, 1.f);
          if (u + v > 1) u = 1 - u, v = 1 - v;
          const vec3 root = a + e * u + f * v;
          vec3 d = vec3{r.r(-.35f, .15f), -1.f, r.r(-.35f, .35f) + (a.z < 0 ? -.25f : .25f)};
          d = norm(norm(d - nn * dot(d, nn)) + nn * r.r(.30f, .75f));
          const vec3 side = norm(cross(nn, d)), tip = root + d * (r.r(.0014f, .0028f) * (1.f + .25f * std::max(lip, chin)));
          const float w = r.r(.00009f, .00014f);
          const uint16_t k0 = (uint16_t)b.stubble.v.size(), at = b.man.i[k];
          for (int c = 0; c < 3; c++) {
            const vec3 p = (c == 2 ? tip : root + side * (c ? w : -w)) - nn * .0018f;
            BVtx q = b.man.v[at];
            q.p[0] = (int16_t)(p.x * 20000.f), q.p[1] = (int16_t)(p.y * 20000.f), q.p[2] = (int16_t)(p.z * 20000.f);
            q.uv[0] = q.uv[1] = 32768, q.layer = 254, q.slot = BS_HAIR;
            b.stubble.v.push_back(q);
            for (uint32_t m : moods_[at]) b.stubble.x.push_back(b.man.x[m]), b.stubble.x.back().i = (uint16_t)(k0 + c);
          }
          for (int j : {0, 1, 2, 0, 2, 1}) b.stubble.i.push_back((uint16_t)(k0 + j));
        }
      }
    }
    b.brow = Part();  // painted
    body.push_back(std::move(b));
  }
  // Cloth of the old figure, skin of the new one wherever the cloth leaves it bare (human_dress.blood). The grimaces find their points again: the order stays.
  static Part dress(const Part &suit, const Part &man, const std::vector<uint16_t> &order) {
    Part q;
    q.v.resize(65535), q.i.resize(suit.i.size() + order.size());
    const gridlock_SkinSize n = bloodCall<grid_human_dress>(raw(suit.v), suit.v.size(), suit.i.data(), suit.i.size(), raw(man.v), man.v.size(), order.data(), order.size(), raw(q.v), q.v.size(), q.i.data(), q.i.size());
    if (!n.v) return suit;
    q.v.resize(n.v), q.i.resize(n.i), q.v.shrink_to_fit(), q.i.shrink_to_fit();
    std::vector<int> to(man.v.size(), -1);
    size_t j = 0;
    while (j < n.v && !(q.v[j].pad & 2)) j++;
    for (size_t i = 0; i < man.v.size() && j < n.v; i++)
      if (!memcmp(&man.v[i], &q.v[j], sizeof(BVtx))) to[i] = (int)j++;
    for (Shift x : man.x)
      if (to[x.i] >= 0) x.i = (uint16_t)to[x.i], q.x.push_back(x);
    return q;
  }
  static const Part &dressed(const Body &b, const Part &suit, int level) {  // level: 0 in full, 1.. fewer triangles
    static std::map<std::pair<const Part *, int>, Part> all;
    const auto [at, fresh] = all.try_emplace({&suit, level});
    if (fresh) at->second = dress(suit, b.man, level ? b.far[level - 1] : b.man.i);
    return at->second;
  }
  static const Part &bareAt(const Body &b, int level) {  // b.far shares b.bare's vertex order on the hero body
    if (!level || b.far[level - 1].empty()) return b.bare;
    static std::map<std::pair<const Part *, int>, Part> all;
    const auto [at, fresh] = all.try_emplace({&b.bare, level});
    if (fresh) at->second = {b.bare.v, b.far[level - 1], b.bare.x};
    return at->second;
  }
  // Blood writes hair, teeth and lashes into rooms big enough for any head; what it did not need is given back.
  static const gridlock_SkinVertex *raw(const std::vector<BVtx> &v) { return reinterpret_cast<const gridlock_SkinVertex *>(v.data()); }
  static gridlock_SkinVertex *raw(std::vector<BVtx> &v) { return reinterpret_cast<gridlock_SkinVertex *>(v.data()); }
  static gridlock_SkinMood *moods(std::vector<Shift> &x) { return reinterpret_cast<gridlock_SkinMood *>(x.data()); }
  static const gridlock_DynamicsVec *vec(const vec3 &v) { return reinterpret_cast<const gridlock_DynamicsVec *>(&v); }
  template <class F> static void grown(Part &q, size_t nv, size_t nx, F &&fill) {
    const size_t ni = q.i.size();
    q.v.resize(65536), q.i.resize(ni + 262144), q.x.resize(nx + 65536);
    const gridlock_SkinSize n = fill(nv, ni, nx);
    q.v.resize(n.v), q.i.resize(n.i), q.x.resize(n.x);
    q.v.shrink_to_fit(), q.i.shrink_to_fit(), q.x.shrink_to_fit();
  }
  // The simplified dental mesh has gaps across the incisors. Fit rounded crowns to each head's existing arch.
  // Keep the tongue, atlas coordinates, head weights and lower jaw motion from the source mesh.
  static void dentition(Part &q, vec3 eye) {
    grown(q, q.v.size(), q.x.size(), [&](size_t nv, size_t ni, size_t nx) {
      return bloodCall<grid_face_teeth>(raw(q.v), q.v.size(), nv, q.i.data(), q.i.size(), ni, moods(q.x), q.x.size(), nx, vec(eye));
    });
  }
  // The short cuts stand off the forehead in a thick roll, like a cap. They grow out of the skin instead: thin at the edge, full further back.
  static void hairline(const Body &b, Piece &h) {
    const auto &skin = b.suit[0].lod[0].v;
    for (Part &q : h.lod) bloodCall<grid_hair_line>(raw(skin), skin.size(), vec(b.e[B_HEAD]), raw(q.v), q.v.size());
  }
  // Hair as it grew in the code picture (vorbild/kopf.mm): locks start in the skin, are combed over the skull and lie on it and on each other, some fall into the forehead.
  // In the game a lock is a ribbon of eight steps whose strands the shader draws (picture 255: uv.x = lock.across / 32, uv.y from root to tip; the higher the lock number, the further out it lies).
  using Skull = std::vector<gridlock_HairCell>;  // how far a point is from the skin and which way is out, on a grid of a centimetre
  static Skull skull(const Body &b) {
    const auto &skin = b.suit[0].lod[0].v;
    Skull f(32 * 32 * 32);
    bloodCall<grid_hair_skull>(raw(skin), skin.size(), vec(b.e[B_HEAD]), f.data(), f.size());
    return f;
  }
  // How far inside the hero's hair a point of the head lies, in metres: over the forehead, down the temple, round the ear to the nape. human_v2/paint.c draws the roots along the same line.
  static constexpr float BROW_L = .0016f, BROW_R = .0024f;  // how far body.py's sculpt() lowers his brows, in the measure of paint.c
  static float hairIn(vec3 p, vec3 ep) {
    const vec3 q = p - vec3{ep.x, ep.y, 0};
    const float az = fabsf(q.z), wave = .0016f * sinf(az * 210.f + 1.f) + .0011f * sinf(az * 470.f);
    const float brow = q.y - (.077f - .026f * smooth(.020f, .068f, az)) + wave, round_ = smooth(-.128f, -.098f, q.x), nape = q.y - lerp(-.056f + .018f * smooth(.030f, .060f, az), .015f, round_) + wave;
    const float temple = -.043f - .013f * smooth(.035f, -.010f, q.y) + wave - q.x, burn = std::min(std::min(temple, q.y + .013f), q.x + .076f);  // the sideburn ends before the ear
    const float in = std::max(std::max(brow, std::min(-.068f - q.x, nape)), std::max(burn, std::min(temple, q.y - .015f)));
    return az > .070f && q.x < -.078f ? std::min(in, std::max(-.110f - q.x, q.y - .017f)) : in;  // round the ear, never on it
  }
  // The hero's hair, strand by strand from his scalp: sides and back short and close, the top combed back in one loose sweep that every hair follows; neighbours close into locks towards their tips.
  static void crop(Body &b, const Skull &sk, vec3 ep, Part &top) {
    top = Part(), b.crop = Part();
    const float *cell = reinterpret_cast<const float *>(sk.data());  // normal and distance on a grid of 32 a side, 10 mm wide, as hair_skull_at() reads it
    const vec3 lo = b.e[B_HEAD] + vec3{-.215f, -.17f, -.155f};
    auto field = [&](vec3 p, vec3 &n) {
      const vec3 g = (p - lo) * 100.f;
      const float x = clampf(g.x, 0, 30.99f), y = clampf(g.y, 0, 30.99f), z = clampf(g.z, 0, 30.99f);
      const int X = (int)x, Y = (int)y, Z = (int)z;
      float d = 0;
      n = {0, 0, 0};
      for (int c = 0; c < 8; c++) {
        const float w = (c & 1 ? x - X : 1 - x + X) * (c & 2 ? y - Y : 1 - y + Y) * (c & 4 ? z - Z : 1 - z + Z);
        const float *q = cell + (((Z + (c >> 2)) * 32 + Y + (c >> 1 & 1)) * 32 + X + (c & 1)) * 4;
        n = n + vec3{q[0], q[1], q[2]} * w, d += q[3] * w;
      }
      n = norm(n);
      return d;
    };
    auto flow = [&](vec3 p, float sway) {  // backwards and a little to his left on top, down behind and at the sides
      const vec3 q = p - vec3{ep.x, ep.y, 0};
      const float low = smooth(.092f, .036f, q.y) * (1 - .62f * smooth(-.090f, -.045f, q.x) * smooth(.012f, .042f, q.y));  // at the temple it is still combed back
      return vec3{-1.f + .70f * low, -.12f - .88f * low, (.20f + sway) * (1 - low)};
    };
    auto wavy = [](vec3 p) { return .30f * sinf(p.z * 74.f + 2.2f * sinf(p.x * 41.f) + .6f) + .11f * sinf(p.z * 171.f + p.x * 63.f); };
    Rng r(907);
    auto strand = [&](Part &q, const BVtx &like, vec3 p, float L, float rise, float lay, float wide, float lk, float from, float stray, vec3 lock, float pull) {
      vec3 at[6], out[6], nn;
      const float sway = wavy(p) + stray;
      for (int s = 0; s < 6; s++) {
        const float g = s / 5.f, d = field(p, nn);
        p = p + nn * (.0005f + rise * smooth(0.f, .60f, g) * (1 - lay * smooth(.45f, 1.f, g)) - d);
        at[s] = p, out[s] = nn;
        vec3 dir = flow(p, sway);
        dir = norm(dir - nn * dot(dir, nn));
        const vec3 across = cross(nn, dir);
        p = p + dir * (L * .2f) + across * (dot(lock - p, across) * pull * .2f);
      }
      const float roll = r.r(-.30f, .30f);
      const uint16_t k0 = (uint16_t)q.v.size();
      for (int s = 0; s < 6; s++) {
        const vec3 d = norm(at[std::min(s + 1, 5)] - at[std::max(s - 1, 0)]), side = norm(norm(cross(d, out[s])) + out[s] * roll);
        for (int j = 0; j < 2; j++) {
          const float x = j ? 1.f : -1.f, g = s / 5.f;
          const vec3 n1 = norm(out[s] + side * (.30f * x)), pt = at[s] + side * (x * wide * (1 - .94f * smooth(.35f, 1.f, g))) - n1 * .0018f;
          BVtx c = like;
          c.p[0] = (int16_t)(pt.x * 20000.f), c.p[1] = (int16_t)(pt.y * 20000.f), c.p[2] = (int16_t)(pt.z * 20000.f);
          c.n[0] = (int8_t)(n1.x * 126.f), c.n[1] = (int8_t)(n1.y * 126.f), c.n[2] = (int8_t)(n1.z * 126.f);
          c.uv[0] = (uint16_t)((lk + (j ? .985f : .015f)) / 32.f * 65535.f), c.uv[1] = (uint16_t)((from + (1 - from) * g) * 65535.f), c.layer = 255, c.slot = BS_HAIR;
          q.v.push_back(c);
        }
        if (s)
          for (int j : {-2, -1, 0, -1, 1, 0}) q.i.push_back((uint16_t)(k0 + s * 2 + j));
      }
    };
    float all[2] = {}, share[2] = {};  // first how many hairs each part wants, then as many as it can hold, evenly
    for (int pass = 0; pass < 2; pass++) {
      if (pass)
        for (int m = 0; m < 2; m++) share[m] = std::min(1.f, 5250.f / std::max(all[m], 1.f));
      for (size_t k = 0; k + 2 < b.man.i.size(); k += 3) {
        const BVtx *t[3] = {&b.man.v[b.man.i[k]], &b.man.v[b.man.i[k + 1]], &b.man.v[b.man.i[k + 2]]};
        if (t[0]->slot != BS_SKIN) continue;
        const vec3 a = rest(*t[0]), e = rest(*t[1]) - a, f = rest(*t[2]) - a, q = a - vec3{ep.x, ep.y, 0};
        const float in = hairIn(a, ep), high = smooth(.030f, .085f, q.y), crown = smooth(.070f, .108f, q.y), mane = smooth(.046f, .070f, q.y) * smooth(-.176f, -.070f, q.x), area = len(cross(e, f)) * .5f;
        if (in < -.001f) continue;
        const float want[2] = {area * 118000.f * (1.55f - .55f * high) * smooth(.002f, .012f, in) * (1 - mane), area * 480000.f * smooth(-.001f, .006f, in) * mane};
        for (int m = 0; m < 2; m++) {
          if (!pass) {
            all[m] += want[m];
            continue;
          }
          Part &to = m ? top : b.crop;
          for (int n = (int)(want[m] * share[m] + r.r(0.f, 1.f)); n > 0 && to.v.size() + 12 < 65534; n--) {
            float u = r.r(0.f, 1.f), v = r.r(0.f, 1.f);
            if (u + v > 1) u = 1 - u, v = 1 - v;
            const vec3 p = a + e * u + f * v;
            if (!m) {
              const float L = (.0045f + .0085f * smooth(.0f, .030f, in) + .017f * high + .020f * crown) * r.r(.75f, 1.2f);
              strand(to, *t[0], p, L, (.0010f + .10f * L) * r.r(.45f, 1.3f), .45f, .00098f + .00020f * high, floorf(r.r(13.f, 27.99f)), .46f - .30f * high, r.r(-.16f, .16f), p, 0);
              continue;
            }
            // the top: short and fine at the edge, six centimetres behind it, standing up off the forehead before it lies back
            const float edge = smooth(-.001f, .018f, in), front = smooth(-.085f, -.010f, q.x), inner = sqrtf(r.r(.02f, 1.f));
            const int cx = (int)floorf(p.x / .0085f), cz = (int)floorf(p.z / .0065f);
            Rng own((uint32_t)(cx * 7919 + cz * 104729 + 77));  // one lock: its middle, length and tone
            const vec3 lock{(cx + own.r(.2f, .8f)) * .0085f, p.y, (cz + own.r(.2f, .8f)) * .0065f};
            const float body = smooth(.052f, .088f, q.y), L = lerp(.026f, lerp(.034f + .012f * front, lerp(.030f, .074f, smooth(-.150f, -.020f, p.x - ep.x)), edge), body) * own.r(.88f, 1.12f) * r.r(.82f, 1.10f), tone = 13.f + 11.f * own.r(0.f, 1.f) + r.r(-3.f, 3.f);
            const bool loose = r.r(0.f, 1.f) < .030f;
            strand(to, *t[0], p, L, (.0030f + lerp(.0040f, .0160f, front) * edge * body) * inner * own.r(.86f, 1.12f) * (loose ? 1.4f : 1.f), lerp(.70f, .62f, front), loose ? .00030f : lerp(.00034f, .00074f, edge), floorf(clampf(tone, 9.f, 30.f)), .02f + .12f * inner,
                   own.r(-.17f, .17f) + r.r(-.06f, .06f) * (loose ? 5.f : 1.f), lock, .9f);
          }
        }
      }
    }
  }
  static void grow(const Body &b, const Skull &f, int cut, Part &q, float dense) {
    const Part &skin = b.suit[0].lod[0];
    q = Part();
    grown(q, 0, 0, [&](size_t, size_t, size_t) {
      return bloodCall<grid_hair_grow>(raw(skin.v), skin.v.size(), skin.i.data(), skin.i.size(), f.data(), f.size(), vec(b.e[B_HEAD]), cut, dense, raw(q.v), q.v.size(), q.i.data(), q.i.size());
    });
  }
  static constexpr size_t beardPoints = 8, beardIndices = 18;  // four pairs, three quads per whisker
  static void growBeard(const Body &b, const Skull &f, Part &q, bool goatee) {
    const Part &skin = b.suit[0].lod[0];
    q = Part();
    grown(q, 0, 0, [&](size_t, size_t, size_t) {
      return bloodCall<grid_hair_beard>(raw(skin.v), skin.v.size(), skin.i.data(), skin.i.size(), reinterpret_cast<const gridlock_SkinMood *>(skin.x.data()), skin.x.size(), f.data(), f.size(), vec(b.e[B_HEAD]),
                                        goatee, raw(q.v), q.v.size(), q.i.data(), q.i.size(), moods(q.x), q.x.size());
    });
  }
  // Single hairs instead of the pictures of brows and lashes; they follow every grimace of the picture's nearest point.
  static void lashes(Body &b) {
    const Part &skin = b.suit[0].lod[0];
    Part &q = b.hairs = b.brow;
    q.i.clear();  // the pictures themselves are drawn no more, their points still carry the grimaces
    grown(q, q.v.size(), q.x.size(), [&](size_t nv, size_t, size_t nx) {
      return bloodCall<grid_face_lashes>(raw(skin.v), skin.v.size(), skin.i.data(), skin.i.size(), vec(b.e[B_HEAD]), b.fem, raw(q.v), q.v.size(), nv, q.i.data(), q.i.size(), moods(q.x), q.x.size(), nx);
    });
  }
  static uint32_t hash(const Look &L) {  // the same person every time, out of what he looks like
    uint32_t h = 2166136261u;
    for (float f : {L.skin.x, L.skin.z, L.top.x, L.top.y, L.pants.x, L.pants.z, L.hair.x, L.bulk, L.baggy}) h = (h ^ (uint32_t)(f * 4096)) * 16777619u;
    return h ^ h >> 15;
  }
  int pick(const Look &L, uint32_t h) const {
    if (L.hero && !body.back().man.v.empty()) return (int)body.size() - 1;
    if (L.body >= 0 && L.body < (int)body.size()) return L.body;
    const int f = L.fem ? 5 : 0;
    const float l = dot(L.skin, {.3f, .6f, .1f});
    const bool big = L.belly > .3f || L.bulk > 1.12f;
    if (l < .36f) return f + (f ? h & 1 ? 2 : 4 : big ? 4 : 2);
    return f + (big ? 1 : h % 5 < 2 ? 3 : 0);
  }
  static const Part *find(const std::vector<Piece> &l, int id, int lod) {
    for (auto &q : l)
      if (q.id == id) return &q.lod[lod];
    return nullptr;
  }
  // One arm in first person: wrist, elbow and shoulder, the hand's frame (along the fingers, off its back, to the thumb), the fingers and the thumb.
  // bend: index to little finger, three joints each, measured from the straight hand; thumb: five points in the frame of the left hand.
  void arm(Mesh &m, const Look &L, vec3 top, int side, vec3 sh, vec3 el, vec3 wr, const Rot &h, const float bend[4][3], const vec3 thumb[5]) const {
    const uint32_t id = hash(L);
    const Body &b = body[pick(L, id)];
    const int o = B_ARM + side * B_SIDE;
    static Part own[2][2];  // the arms of this body, the sleeves of this suit
    static uint32_t have = ~0u;
    static int haveSuit = -1;
    const int suit = suitOf(L, id);
    const bool bare = suit == SU_BARE;
    if (have != id || haveSuit != suit) {
      have = id, haveSuit = suit;
      const Part *su = bare ? nullptr : find(b.suit, suit, 0);
      const Part &cloth = su ? *su : b.suit[0].lod[0];
      const float reach = bare ? 0.f : bloodCall<grid_sleeve_reach>(raw(cloth.v), cloth.v.size(), bones(b) + B_ARM + BO_FARM);  // how far down the forearm this top has cloth at all
      const float cut = bare ? -9.f : reach > .80f ? 1.03f : .50f;  // bare arm keeps skin up to the shoulder
      for (int k = 0; k < 4; k++) {
        Part &to = own[k >> 1][k & 1];
        if (bare && (k & 1)) {
          to = Part();
          continue;
        }
        const Part &from = k & 1 ? cloth : b.arm;
        to.v.resize(32768), to.i.resize(196608);
        const auto v = reinterpret_cast<gridlock_SkinVertex *>(to.v.data());
        gridlock_SkinSize n = bloodCall<grid_sleeve_cut>(raw(from.v), from.v.size(), from.i.data(), from.i.size(), bones(b) + B_ARM + (k >> 1) * B_SIDE + BO_FARM, vec(handRest(b, k >> 1).y), k >> 1, bool(k & 1), cut,
                                                         v, to.v.size(), to.i.data(), to.i.size());
        if (k & 1) n = bloodCall<grid_sleeve_fine>(&n, v, to.v.size(), to.i.data(), to.i.size());
        to.v.resize(n.v), to.i.resize(n.i);
      }
    }
    Aff M[B_N];
    static_assert(sizeof(Rot) == sizeof(gridlock_BodyTurn));
    const auto turned = __builtin_bit_cast(gridlock_BodyTurn, h);
    bloodCall<grid_arm_pose>(bones(b), B_N, side, vec(sh), vec(el), vec(wr), &turned, &bend[0][0], 12, reinterpret_cast<const gridlock_DynamicsVec *>(thumb), 5, reinterpret_cast<gridlock_BodyPlace *>(M), B_N);
    Finish pal[BS_N];
    paint(L, top, pal);
    const Gather g{b, true};
    skin(m, own[side][0], M, pal, 0, nullptr, {0, 0, 0}, 0, 0, &g);
    if (!own[side][1].i.empty()) skin(m, own[side][1], M, pal, 0, nullptr, {0, 0, 0}, 0, 0, &g);
  }
  // Where thumb and index finger meet, in the hand's own frame (as for arm()), and how far apart their bones are there.
  static const gridlock_BodyBone *bones(const Body &b) {  // where every bone begins and ends at rest, as Blood reads them
    static thread_local gridlock_BodyBone o[B_N];
    for (int i = 0; i < B_N; i++) o[i] = {__builtin_bit_cast(gridlock_DynamicsVec, b.a[i]), __builtin_bit_cast(gridlock_DynamicsVec, b.e[i])};
    return o;
  }
  // How thick the flesh round the finger bones is, and the skin of the palm at rest: for fitting a hand to a thing (Viewmodel::fitHand).
  void flesh(const Body &b, int side, float thick[15], std::vector<vec3> &palm) const {
    const int o = B_ARM + side * B_SIDE;
    const vec3 back = handRest(b, side).y;
    float n[15] = {};
    for (int k = 0; k < 15; k++) thick[k] = 0;
    for (const BVtx &v : b.arm.v) {
      if (const int k = v.b[0] - (o + BO_FINGER); k >= 0 && k < 15 && v.w[0] > 150)
        thick[k] += len(projPlane(rest(v) - b.a[v.b[0]], norm(b.e[v.b[0]] - b.a[v.b[0]]))), n[k]++;
      if (v.b[0] == o + BO_HAND && v.w[0] > 200 && dot(vec3{(float)v.n[0], (float)v.n[1], (float)v.n[2]}, back) < -60) palm.push_back(rest(v));
    }
    for (int k = 0; k < 15; k++) thick[k] = n[k] ? thick[k] / n[k] : .008f;
  }
  enum { SU_TEE, SU_WHITE, SU_LONG, SU_SHIRT, SU_JACKET, SU_DENIM, SU_SUIT, SU_WORK, SU_FTEE, SU_FSHORTS, SU_SKIRT, SU_SPORT, SU_BARE };  // the order of ALLS
  enum { HA_AFRO, HA_BOB, HA_BOB2, HA_BRAID, HA_LONG, HA_TAIL, HA_SHORT1, HA_SHORT2, HA_SHORT3, HA_SHORT4 };                       // sorted by name
  static int suitOf(const Look &L, uint32_t h) {
    if (L.suit >= 0) return L.suit;
    const int t = L.topT;
    if (L.fem) {
      if (L.skirt || t == 4) return SU_SKIRT;
      if (t == 0) return L.wear & WR_SHORTS ? SU_FSHORTS : L.longS ? SU_LONG : SU_FTEE;
      return t == 2 || t == 5 ? SU_JACKET : t == 3 ? SU_SHIRT : SU_LONG;
    }
    if (L.wear & WR_APRON || L.hatT == 7) return SU_WORK;
    if (t == 0) return L.longS ? (L.stripes || h & 1 ? SU_SHIRT : SU_LONG) : h & 2 ? SU_WHITE : SU_TEE;
    return t == 3 || t == 4 ? SU_SUIT : t == 5 || (t == 2 && h & 1) ? SU_JACKET : t == 2 ? SU_DENIM : SU_LONG;
  }
  static int hairOf(const Look &L, uint32_t h) {
    if (L.cut >= 0 && !L.hatT) return L.cut;
    if (L.fem) switch (L.hairT) {
        case 1: return HA_LONG;
        case 2: return HA_AFRO;
        case 3: return -1;
        case 4: return HA_TAIL;
        case 5: return h & 4 ? HA_BOB : HA_BOB2;
        case 9: return HA_BRAID;
        default: return L.hatT ? HA_TAIL : HA_SHORT3;
      }
    if (L.hatT) return -1;  // the scalp of the picture is that of short hair
    switch (L.hairT) {
      case 2: return HA_AFRO;
      case 3: return -1;
      case 7: return HA_SHORT1;
      case 8: return HA_SHORT2;
      case 6: return HA_SHORT4;
      default: return h % 3 == 0 ? HA_SHORT1 : h % 3 == 1 ? HA_SHORT2 : HA_SHORT4;
    }
  }

  // Bends the fingers of one hand: three angles for each, the thumb first. The bones of the hand must be there already.
  static Rot handRest(const Body &b, int side) {  // x along the fingers, y out of the back of the hand, z to the thumb; mirrored on the right
    const int o = B_ARM + side * B_SIDE;
    vec3 x = norm(b.e[o + BO_HAND] - b.a[o + BO_HAND]), z = norm(projPlane(b.a[o + BO_FINGER + 3] - b.a[o + BO_FINGER + 12], x));
    return {x, side ? cross(x, z) : cross(z, x), z};
  }

  void pose(const Body &b, const Skel &s, const Look &L, Aff *M, float pain = 0) const {
    static_assert(sizeof(Aff) == sizeof(gridlock_BodyPlace) && sizeof(Skel) == J_N * sizeof(gridlock_DynamicsVec));
    const gridlock_BodyPoseInput in{L.bulk, (float)L.belly, b.sole, fmodf(gTime, 2300) + hash(L) % 23, pain, bool(L.fem), L.body >= 0, L.topT == 5, bool(L.hold), L.bag > 1 && L.bag < 4, &b == &beach};
    bloodCall<grid_body_pose>(reinterpret_cast<const gridlock_DynamicsVec *>(s.j), J_N, bones(b), B_N, &in, reinterpret_cast<gridlock_BodyPlace *>(M), B_N);
  }

  // Long hair hangs from the head on a spring. Whose it is follows from where the head was a moment ago.
  struct Tress {
    vec3 at, v, x, u;
    float t = -9;
  } tresses[24];
  vec3 tress(vec3 head, vec3 face) {
    Tress *q = nullptr, *old = tresses;
    for (Tress &o : tresses) {
      if (o.t < old->t) old = &o;
      const float gone = gTime - o.t;
      if (gone >= 0 && gone < .25f && len(o.at + o.v * gone - head) < .30f && (!q || len(o.at - head) < len(q->at - head))) q = &o;
    }
    if (!q) {
      *old = Tress(), old->at = head, old->t = gTime;
      return {0, 0, 0};
    }
    const float dt = gTime - q->t;
    if (dt < 1e-4f) return q->x;  // the same moment again, from another side
    const vec3 v = lerp(q->v, (head - q->at) / dt, 1 - expf(-25 * dt));
    vec3 pull = (v - q->v) / dt * .55f + v * 1.1f;
    if (const float l = len(pull); l > 22) pull = pull * (22 / l);
    for (int i = 0; i < 4; i++) {
      q->u += (q->x * -150.f - q->u * 7.f - pull) * (dt / 4);
      q->x += q->u * (dt / 4);
      if (const float in = dot(q->x, face) - .012f; in > 0) q->x += face * -in, q->u += face * (-1.3f * std::max(0.f, dot(q->u, face)));  // it lands on his back
    }
    q->at = head, q->v = v, q->t = gTime;
    return q->x;
  }
  // Bunch the cloth at elbows, knees and cuffs. Send the amount of compression
  // and distance along the limb to the shader for the finer creases.
  struct Gather {  // whose cloth folds
    const Body &b;
    bool sleeve = false;  // a sleeve on its own, for the first person view
  };
  // One smooth change of space for skin, eyes, brows, lashes, beard and hair. All distances are from the midpoint of the eyes.
  using Form = gridlock_FaceForm;
  static Form formOf(const Body &b, uint32_t h, float old) { return bloodCall<grid_face_form>(vec(b.e[B_HEAD]), b.fem, h, old); }
  static vec3 shaped(const Form &f, vec3 p) { return __builtin_bit_cast(vec3, bloodCall<grid_face_point>(&f, vec(p))); }
  // The head of one person at rest, with the light falling on his own features. Worked out once, then only bent. shortcut: the 64 parts of heads used last, more when
  // that many people stand within a few steps.
  struct SkinAt { vec3 p, n; };
  struct Own {
    uint32_t who = 0, used = 0;
    const Part *part = nullptr;
    std::vector<SkinAt> at;
  };
  static const Own &own(const Part &part, const Form &f) {
    static Own all[64];
    static uint32_t clock = 0;
    Own *o = all;
    for (Own &q : all) {
      if (q.part == &part && q.who == f.who) return q.used = ++clock, q;
      if (q.used < o->used) o = &q;
    }
    o->who = f.who, o->part = &part, o->used = ++clock, o->at.resize(part.v.size());
    bloodCall<grid_face_own>(raw(part.v), part.v.size(), &f, reinterpret_cast<gridlock_SkinPoint *>(o->at.data()), o->at.size());
    return *o;
  }
  // Bends one part and writes it into a mesh. pal: what each slot is painted with; the picture goes into the parameter, the slot where the glow is otherwise.
  static void skin(Mesh &m, const Part &p, const Aff *M, const Finish *pal, float puff = 0, const Face *face = nullptr, vec3 sway = {0, 0, 0}, float crown = 0, uint8_t beard = 0, const Gather *gather = nullptr, const Form *form = nullptr, int cloth = 0, const Body *eyes = nullptr) {
    uint8_t paint[BS_N][5];
    for (int i = 0; i < BS_N; i++) {
      const Finish &f = pal[i];
      paint[i][0] = MB::b8(f.col.x), paint[i][1] = MB::b8(f.col.y), paint[i][2] = MB::b8(f.col.z);
      paint[i][3] = i == BS_HAIR || i == BS_BROW || i == BS_LASH ? M_HAIR : M_PERSON, paint[i][4] = MB::b8(f.rough);
    }
    static std::vector<vec3> moved;  // shortcut: the light still falls as on the face at rest, new normals when a grimace has to throw folds
    if (face) {
      moved.assign(p.v.size(), {0, 0, 0});
      for (const Shift &x : p.x)
        for (int k = 0; k < MO_N; k++)
          if (face->w[k]) moved[x.i] += vec3{(float)x.d[k][0], (float)x.d[k][1], (float)x.d[k][2]} * (face->w[k] / 4000);
    }
    const uint32_t base = (uint32_t)m.v.size();
    m.v.resize(base + p.v.size());
    Vtx *d = &m.v[base];
    const Own *his = form ? &own(p, *form) : nullptr;
    const bool looking = eyes && face && (face->lift || face->glance || face->focus > 0);
    Rot gaze[2];
    if (looking) {
      const vec3 freeDir = norm({eyes->eyeRadius, face->lift, face->glance});
      gaze[0] = gaze[1] = arc({1, 0, 0}, freeDir);
      if (face->focus > 0) {
        vec3 centre = form ? shaped(*form, eyes->eyePivot) : eyes->eyePivot;
        const float half = centre.z;
        centre.z = 0;
        const Aff &head = M[B_HEAD];
        vec3 local = flip(head.r) * (face->target - head * centre);
        const float weight = face->focus * smooth(.12f, .20f, local.x);
        if (weight > 0) {
          // Limit the shared target when a hand crosses the face. Clamping one eye alone separates the rays.
          const float reach = std::max(0.f, .36f * local.x - half);
          local.y = clampf(local.y, -.32f * local.x, .29f * local.x);
          local.z = clampf(local.z, -reach, reach);
          const float sep = half * smooth(.25f, 1.1f, local.x);  // avoid cross-eyed convergence in close-ups
          for (int i = 0; i < 2; i++) {
            const vec3 aim = norm(local + vec3{0, 0, i ? sep : -sep});
            gaze[i] = arc({1, 0, 0}, norm(lerp(freeDir, aim, weight)));
          }
        }
      }
    }
    static std::vector<SkinAt> shape;  // only where a face moves or the head has its own form; otherwise Blood reads the part as it is
    shape.clear();
    if (face || his)
      for (const BVtx &v : p.v) {
        const size_t at = &v - p.v.data();
        SkinAt o = his ? his->at[at] : SkinAt{rest(v), {(float)v.n[0], (float)v.n[1], (float)v.n[2]}};
        if (looking && v.slot == BS_EYE) {
          // Rotate inside the socket before applying the same head shape as the eyelids.
          vec3 pivot = eyes->eyePivot;
          if (v.p[2] < 0) pivot.z = -pivot.z;
          const Rot &turnEye = gaze[v.p[2] < 0];
          o.p = pivot + turnEye * (rest(v) - pivot);
          if (form) o.p = shaped(*form, o.p);
          o.n = turnEye * o.n;
        }
        if (face) o.p += moved[at];
        shape.push_back(o);
      }
    static_assert(sizeof(BVtx) == sizeof(gridlock_SkinVertex) && offsetof(BVtx, w) == offsetof(gridlock_SkinVertex, w) && sizeof(Vtx) == sizeof(gridlock_SkinOut) && sizeof(SkinAt) == sizeof(gridlock_SkinPoint));
    const SkinAt none{};
    const gridlock_SkinStyle style{{sway.x, sway.y, sway.z}, puff, crown, beard, cloth};
    if (!p.v.empty())
      bloodCall<grid_body_skin>(reinterpret_cast<const gridlock_SkinVertex *>(p.v.data()), p.v.size(), reinterpret_cast<const gridlock_SkinPoint *>(shape.empty() ? &none : shape.data()), shape.size(),
                                reinterpret_cast<const gridlock_BodyPlace *>(M), B_N, &paint[0][0], sizeof paint, &style, reinterpret_cast<gridlock_SkinOut *>(d), p.v.size());
    if (gather)
      bloodCall<grid_fold_cloth>(raw(p.v), p.v.size(), bones(gather->b), B_N, reinterpret_cast<const gridlock_BodyPlace *>(M), B_N, face != nullptr, gather->sleeve, reinterpret_cast<gridlock_SkinOut *>(d), p.v.size());
    size_t k = m.i.size();
    m.i.resize(k + p.i.size());
    for (uint16_t i : p.i) m.i[k++] = base + i;
  }
  // Where a point of the vest lies on a triangle of the shirt. Cut once for each shirt, afterwards it only moves along.
  struct Vest {
    std::vector<gridlock_WearPoint> at;
    std::vector<uint32_t> i;
  };
  // A safety vest, cut out of the shirt at rest: what lies on the trunk, a finger's breadth off it, with armholes, a neck, a hem and bands that reflect.
  static Vest sew(const Body &b, const Part &p) {
    Vest m;
    m.at.resize(65536), m.i.resize(196608);
    const gridlock_SkinSize n = bloodCall<grid_wound_vest>(raw(p.v), p.v.size(), p.i.data(), p.i.size(), vec(b.e[B_HEAD]), m.at.data(), m.at.size(), m.i.data(), m.i.size());
    m.at.resize(n.v), m.i.resize(n.i), m.at.shrink_to_fit(), m.i.shrink_to_fit();
    return m;
  }
  void vest(Mesh &m, const Body &b, const Part &p, uint32_t base) const {
    static std::map<const Part *, Vest> cut;  // the shirts are loaded once and stay where they are
    auto it = cut.find(&p);
    if (it == cut.end()) it = cut.emplace(&p, sew(b, p)).first;
    const uint32_t at = (uint32_t)m.v.size();
    for (const gridlock_WearPoint &q : it->second.at) {
      const Vtx &a = m.v[base + q.i[0]], &c = m.v[base + q.i[1]], &d = m.v[base + q.i[2]];
      Vtx v = __builtin_bit_cast(Vtx, q.v);
      v.n = norm(a.n * q.w.x + c.n * q.w.y + d.n * q.w.z);
      v.p = a.p * q.w.x + c.p * q.w.y + d.p * q.w.z + v.n * .013f;
      m.v.push_back(v);
    }
    for (uint32_t i : it->second.i) m.i.push_back(at + i);
  }
  static void place(Mesh &m, const Part &p, const mat4 &X) {  // a thing that does not bend
    const uint32_t base = (uint32_t)m.v.size();
    for (const BVtx &v : p.v)
      m.v.push_back({xform(X, vec3{(float)v.p[0], (float)v.p[1], (float)v.p[2]} / 20000.f), norm(xdir(X, vec3{(float)v.n[0], (float)v.n[1], (float)v.n[2]})), {v.uv[0] / 65535.f, v.uv[1] / 65535.f}, {255, 255, 255, 255}, {M_PERSON, 128, v.slot, v.layer}});
    for (uint16_t i : p.i) m.i.push_back(base + i);
  }
  static void paint(const Look &L, vec3 top, Finish *pal) {
    const vec3 plain{.735f, .735f, .735f};  // leaves a picture as it is
    pal[BS_SKIN] = S(L.skin * vec3{.88f, .82f, .80f}, M_SKIN, .50f);  // fair skin stays below burning out in the sun
    auto worn = [&](vec3 c) { return L.hero ? c : lerp(c, vec3{1.04f, 1, .95f} * dot(c, {.3f, .6f, .1f}), .30f) * .92f; };  // washed often: no cloth in the street is as loud as paint
    pal[BS_TOP] = S(worn(top), M_CLOTH, .9f);
    pal[BS_PANTS] = S(worn(L.pants), M_CLOTH, .9f);
    pal[BS_TOP2] = S(worn(L.top2), M_CLOTH, .9f);
    pal[BS_SHOE] = S(L.shoe.x > L.shoe.z * 1.4f && L.shoeT ? vec3{.27f, .36f, .47f} : plain * .82f, M_PLAIN, .55f);  // the picture of the brown boot is a loud orange
    const float grey = dot(L.hair, {.3f, .6f, .1f});  // hair is a dull thing next to paint, and white hair still darker than paper
    pal[BS_HAIR] = S(L.hero ? L.hair * vec3{.66f, .62f, .58f} : lerp(L.hair, vec3{1.05f, 1, .93f} * grey, .42f) * std::min(1.f, lerp(.42f, .20f, sat((std::max(L.hair.x, std::max(L.hair.y, L.hair.z)) - std::min(L.hair.x, std::min(L.hair.y, L.hair.z))) * 9)) / std::max(grey, .01f)), M_CLOTH, .6f);
    pal[BS_FIXED] = S(plain, M_CLOTH, .7f);
    pal[BS_EYE] = S(plain, M_PLAIN, L.hero ? .16f : .12f);  // .16: brown eyes, whatever the picture says
    pal[BS_BROW] = S(L.hair * std::min(1.25f, .075f / std::max(dot(L.hair, {.3f, .6f, .1f}), .01f)) * 1.35f * vec3{.88f, 1, 1.08f} + vec3{.020f, .017f, .014f}, M_CLOTH, .8f);  // grey hair, darker brows
    pal[BS_LASH] = S(L.hero ? vec3{.085f, .060f, .045f} : vec3{.05f, .04f, .04f}, M_CLOTH, .8f);
  }
  // ---- bullet holes ----
  // A shot is only noted; the next picture of that person knows where every point of him is and turns it into a place on the body at rest, from where it
  // moves with him, whatever the detail he is drawn in. shortcut: the newest 48 in the whole town, more when somebody counts them.
  struct Shot {
    int who;
    vec3 at, dir;
    float t;
  };
  struct Hole {
    int who = -1;
    vec3 p, n;
    float t = 0, size = 1;
  };
  std::vector<Shot> shots;
  Hole hole[48];
  int holes = 0, who = -1;  // who: the person that is being drawn, NpcS::id
  void shot(int id, vec3 at, vec3 dir) { shots.push_back({id, at, dir, gTime}); }
  static vec3 rest(const BVtx &v) { return vec3{(float)v.p[0], (float)v.p[1], (float)v.p[2]} / 20000.f; }
  void bleed(Mesh &m, const Part &p, uint32_t base, bool show) {
    for (size_t k = 0; k < shots.size();) {
      const Shot q = shots[k];
      if (q.who != who && gTime - q.t < .5f) {
        k++;
        continue;
      }
      shots.erase(shots.begin() + k);
      if (q.who != who) continue;
      const auto [in, out] = bloodCall<grid_wound_find>(raw(p.v), p.v.size(), reinterpret_cast<const gridlock_SkinOut *>(&m.v[base]), p.v.size(), vec(q.at), vec(q.dir));
      if (in >= 0) hole[holes++ % 48] = {who, rest(p.v[in]), norm(vec3{(float)p.v[in].n[0], (float)p.v[in].n[1], (float)p.v[in].n[2]}), gTime, 1};
      if (out >= 0) hole[holes++ % 48] = {who, rest(p.v[out]), norm(vec3{(float)p.v[out].n[0], (float)p.v[out].n[1], (float)p.v[out].n[2]}), gTime, 1.35f};
    }
    for (int h = 0; show && h < std::min(holes, 48); h++) {  // too small to see from afar, but there when one walks up
      const Hole &q = hole[h];
      if (q.who != who || gTime < q.t) continue;
      static std::vector<gridlock_SkinOut> torn(65536);
      const size_t n = bloodCall<grid_wound_mark>(raw(p.v), p.v.size(), p.i.data(), p.i.size(), reinterpret_cast<const gridlock_SkinOut *>(&m.v[base]), p.v.size(), vec(q.p), vec(q.n), q.size, gTime - q.t, h,
                                                  torn.data(), torn.size());
      const Vtx *v = reinterpret_cast<const Vtx *>(torn.data());
      for (size_t k = 0; k < n; k++) m.i.push_back((uint32_t)(m.v.size() + k));
      m.v.insert(m.v.end(), v, v + n);
    }
  }
  enum SeverBit : uint8_t { SEV_HEAD = 1, SEV_ARM_L = 2, SEV_ARM_R = 4, SEV_LEG_L = 8, SEV_LEG_R = 16, SEV_WAIST = 32 };  // WAIST: everything below the belt
  uint8_t only = 0, carries = 0;  // draw() makes just this piece; carries: what is missing from it already
  static int jointOf(uint8_t bit) { return bit == SEV_HEAD ? J_NECK : bit == SEV_ARM_L ? J_ELL : bit == SEV_ARM_R ? J_ELR : bit == SEV_LEG_L ? J_KNL : bit == SEV_LEG_R ? J_KNR : J_PELVIS; }
  static void bonesOf(uint8_t bit, bool *in) {
    std::fill(in, in + B_N, false);
    if (bit == SEV_HEAD) in[B_HEAD] = true;
    if (bit == SEV_WAIST) in[B_PELVIS] = true;
    for (int q = 0; q < 2; q++) {
      bool *o = in + B_ARM + q * B_SIDE;
      if (bit == (q ? SEV_ARM_R : SEV_ARM_L)) {
        o[BO_FARM] = o[BO_FARM2] = o[BO_HAND] = true;
        for (int f = 0; f < 15; f++) o[BO_FINGER + f] = true;
      }
      if (bit == SEV_WAIST) o[BO_THIGH] = true;
      if (bit == SEV_WAIST || bit == (q ? SEV_LEG_R : SEV_LEG_L)) o[BO_SHIN] = o[BO_FOOT] = o[BO_TOE] = true;
    }
  }
  // One piece of somebody, in the clothes he has on, as a mesh about its own middle: c where that was, h half its size.
  bool piece(const Skel &s, const Look &L, uint8_t bit, uint8_t mask, Mesh &out, vec3 &c, vec3 &h) {
    out.clear();
    static Mesh all;
    all.clear();
    MB mb(&all);
    only = bit, carries = mask & ~bit;
    const int w = who;
    who = -1;
    const bool ok = draw(mb, s, L, L.top * std::min(1.f, .62f / std::max(L.top.x, std::max(L.top.y, L.top.z))), 0, Face{});
    only = carries = 0, who = w;
    if (!ok) return false;
    std::vector<int> to(all.v.size(), -1);
    vec3 lo{1e9f, 1e9f, 1e9f}, hi = -lo;
    for (size_t k = 0; k + 2 < all.i.size(); k += 3) {
      const uint32_t *t = &all.i[k];
      if (len(cross(all.v[t[1]].p - all.v[t[0]].p, all.v[t[2]].p - all.v[t[0]].p)) < 1e-9f) continue;  // the rest of him, shrunk to a point
      for (int q = 0; q < 3; q++) {
        int &n = to[t[q]];
        if (n < 0) {
          n = (int)out.v.size();
          out.v.push_back(all.v[t[q]]);
          const vec3 p = all.v[t[q]].p;
          lo = {std::min(lo.x, p.x), std::min(lo.y, p.y), std::min(lo.z, p.z)}, hi = {std::max(hi.x, p.x), std::max(hi.y, p.y), std::max(hi.z, p.z)};
        }
        out.i.push_back(n);
      }
    }
    if (out.i.empty()) return false;
    c = (lo + hi) * .5f, h = (hi - lo) * .5f;
    for (Vtx &v : out.v) v.p -= c;
    return true;
  }
  struct SeverRec {
    int who = -1;
    uint8_t mask = 0;
  };
  static const int SEV_N = 64;
  SeverRec sevs[SEV_N];
  int sevAt = 0;
  void clearSevers() {
    for (auto &e : sevs) e = {};
    sevAt = 0;
  }
  void sever(int w, uint8_t bit) {
    if (w < 0 || !bit) return;
    for (auto &e : sevs)
      if (e.who == w) {
        e.mask |= bit;
        return;
      }
    sevs[sevAt++ % SEV_N] = {w, bit};
  }
  uint8_t severedMask(int w) const {
    if (w < 0) return 0;
    for (const auto &e : sevs)
      if (e.who == w) return e.mask;
    return 0;
  }
  // What the cloth of the top is patterned with: 0 plain, 1 stripes, 2 checked flannel, 3 flowers, 4 camouflage, 5 pinstripe, 6 flecked yarn. The shader weaves it (slot, upper three bits).
  static int clothOf(const Look &L, int suit, uint32_t h) {
    if (L.wear || L.body >= 0 || L.suit >= 0 || L.stripes || L.hatT == 5) return 0;  // a hood is cut from the same cloth as the rest, and it has no pattern
     // uniforms, those with a part to play, tracksuits
    const int k = (h >> 9) % 100;
    switch (suit) {
      case SU_TEE:
      case SU_FTEE:
      case SU_FSHORTS: return k < 18 ? 1 : k < 36 ? 3 : k < 46 ? 4 : k < 66 ? 6 : 0;
      case SU_SHIRT: return k < 42 ? 2 : k < 76 ? 3 : 0;
      case SU_LONG: return k < 20 ? 1 : k < 30 ? 4 : k < 60 ? 6 : 0;
      case SU_SUIT: return k < 34 ? 5 : k < 58 ? 6 : 0;
    }
    return 0;
  }
  // Where he came apart: torn wet flesh round the end of a bone, a ragged edge of skin and strands hanging from it. out: away from the piece.
  static void stump(MB &mb, vec3 o, vec3 out, uint8_t bit, bool far_) {
    static std::vector<gridlock_SkinOut> v(2048);
    static std::vector<uint32_t> ix(8192);
    const gridlock_SkinSize n = bloodCall<grid_wound_stump>(vec(o), vec(out), bit, far_, v.data(), v.size(), ix.data(), ix.size());
    const uint32_t at = (uint32_t)mb.out->v.size();
    const Vtx *p = reinterpret_cast<const Vtx *>(v.data());
    mb.out->v.insert(mb.out->v.end(), p, p + n.v);
    for (size_t k = 0; k < n.i; k++) mb.out->i.push_back(at + ix[k]);
  }
  // The clothes of the one he plays, with four times the triangles.
  static const Part &tailored(const Part &p) {
    static std::map<const Part *, Part> all;
    const auto [at, fresh] = all.try_emplace(&p, p);
    Part &q = at->second;
    if (fresh && p.v.size() + p.i.size() < 65536) {  // no more new points than edges, and those still fit an index
      gridlock_SkinSize n{p.v.size(), p.i.size(), 0};
      q.v.resize(p.v.size() + p.i.size()), q.i.resize(p.i.size() * 4);
      n = bloodCall<grid_sleeve_fine>(&n, reinterpret_cast<gridlock_SkinVertex *>(q.v.data()), q.v.size(), q.i.data(), q.i.size());
      q.v.resize(n.v), q.i.resize(n.i);
    }
    return q;
  }
  bool draw(MB &mb, const Skel &s, const Look &L, vec3 top, int lod, Face expression) {
    if (body.empty()) return false;
    const uint32_t h = hash(L);
    const int normalBody = pick(L, h);
    const bool studio = L.fem && L.suit == SU_BARE && !beachParts.empty();
    const Body &b = studio ? beach : body[normalBody];
    Aff M[B_N];
    pose(b, s, L, M, std::max(expression.w[MO_PAIN], expression.w[MO_FEAR] * .5f));
    headX = frame(M[B_HEAD].r.x, M[B_HEAD].r.y, M[B_HEAD].r.z, M[B_HEAD] * b.e[B_HEAD]), headOf = normalBody;
    const uint8_t sev = only ? carries : severedMask(who);
    bool in[B_N];
    auto collapse = [&](uint8_t bit, bool rest) {  // everything beyond (or on this side of) a joint shrinks to a point in it
      bonesOf(bit, in);
      for (int i = 0; i < B_N; i++)
        if (in[i] != rest) M[i].r = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, M[i].t = s.j[jointOf(bit)];
    };
    for (int k = 0; k < 6; k++)
      if (sev >> k & 1) collapse(1 << k, false);
    if (only) collapse(only, true);
    Finish pal[BS_N];
    paint(L, top, pal);
    if (studio) {
      const Face *face = lod == 0 ? &expression : nullptr;
      const vec3 sway = lod < 2 ? tress(s.j[J_HEAD], norm(flat(s.j[J_LOOK]-s.j[J_HEAD]))) : vec3{};
      // Choose the groom independently so reducing hair density never
      // swaps a close face for the unanimated distance mesh.
      const float distance = len(s.j[J_HEAD] - eye);
      const bool fineLocks = !R.lite && lod == 0 && distance < (R.grade > 2 ? 4.5f : 2.4f) && !beachLocks.empty();
      const bool lightLocks = R.lite && lod == 0 && distance > 2.4f;
      auto emit = [&](const Part &q) {
        const int layer = q.v.front().layer;
        const bool tissue = layer == 204 || layer == 205;
        const uint32_t first = (uint32_t)mb.out->v.size();
        const bool moving = layer == 208 || (!q.x.empty() && face && std::any_of(
            expression.w, expression.w + MO_N, [](float v){ return fabsf(v) > .0001f; }));
        const bool tail = layer >= 209 && layer <= 212;
        skin(*mb.out, q, M, pal, 0, moving ? face : nullptr, sway, tail ? b.e[B_HEAD].y-.055f : 0, 0, nullptr, nullptr, 0, &b);
        if (tissue && who >= 0 && (holes || !shots.empty())) bleed(*mb.out, q, first, lod < 2);
      };
      auto hair = [](const Part &q) {
        const int layer = q.v.front().layer;
        return layer >= 209 && layer <= 212;
      };
      for (const Part &q : (lod > 0 ? beachFar : beachParts))
        if (!(fineLocks || lightLocks) || !hair(q)) emit(q);
      if (fineLocks) for (const Part &q : beachLocks) emit(q);
      if (lightLocks) for (const Part &q : beachFar) if (hair(q)) emit(q);
      return true;
    }
    const Part *su = find(b.suit, suitOf(L, h), lod), *ha = find(b.hair, hairOf(L, h), lod);
    const float detailRange = L.hero && !R.lite ? 7.f : 3.5f;
    const bool near = !lod && len(s.j[J_HEAD] - eye) < detailRange;
    if (near)
      for (const Piece &q : b.hair)
        if (q.id == hairOf(L, h) && !q.fine.i.empty()) ha = &q.fine;
    const float sh = dot(L.shoe, {.33f, .33f, .33f});
    const uint32_t at = (uint32_t)mb.out->v.size();
    const bool bare = L.suit == SU_BARE && !b.bare.v.empty();
    const Part &sewn = bare ? bareAt(b, near ? 0 : lod + 1) : su ? *su : b.suit[0].lod[lod], &cloth = near && L.hero && !bare ? tailored(sewn) : sewn,
               &worn = b.man.v.empty() || bare ? cloth : dressed(b, cloth, near ? 0 : lod + 1);
    const Face *face=lod==0 ? &expression : nullptr;
    const Gather gather{b};
    const float hi_ = std::max({L.hair.x, L.hair.y, L.hair.z}), old = hi_ > .12f && hi_ - std::min({L.hair.x, L.hair.y, L.hair.z}) < hi_ * .2f;  // grey hair
    const Form mine = formOf(b, h, old), *form = L.body < 0 && lod < 2 && b.man.v.empty() ? &mine : nullptr;  // who was given a body keeps its face
    if (L.hero && !expression.w[MO_DEAD]) expression.w[MO_ANGER] = std::max(expression.w[MO_ANGER], .26f), expression.w[MO_BLINK] = std::max(expression.w[MO_BLINK], .17f);  // at ease he still looks stern, through narrowed lids
    if (!expression.w[MO_DEAD]) expression.w[MO_BLINK] = std::max(expression.w[MO_BLINK], form ? mine.lid * .35f : .02f);  // nobody at ease holds his eyes wide open
    // Six shades of each style, fitted into the skin's existing beard byte.
    const int style = L.fem ? 0 : L.beard == 2 ? 19 : L.beard == 1 ? 5 : L.beard == 3 ? 12 : 0;
    const int shade = old ? 4 + (hi_ > .38f) : (int)clampf((pal[BS_HAIR].col.x - .055f) * 11.f, 0.f, 3.f);
    const uint8_t beardCode = style ? style + shade : 0;
    skin(*mb.out, worn, M, pal, L.topT == 5 ? .014f : 0, face, {0, 0, 0}, 0, beardCode, lod < 2 ? &gather : nullptr, form, clothOf(L, suitOf(L, h), h), &b);  // the shader grows it on the jaw
    if (bare && !lod)
      bloodCall<grid_muscle_flex>(raw(worn.v), worn.v.size(), bones(b), B_N, reinterpret_cast<const gridlock_BodyPlace *>(M), B_N, std::min(1.f, .12f + expression.w[MO_PAIN] + .6f * expression.w[MO_ANGER]),
                                  expression.w[MO_DEAD] ? 0.f : sinf(gTime * 1.55f + h % 7), reinterpret_cast<gridlock_SkinOut *>(&mb.out->v[at]), worn.v.size());
    if (L.wear & WR_VEST && lod < 2 && !only) vest(*mb.out, b, worn, at);
    if (who >= 0 && (holes || !shots.empty())) bleed(*mb.out, worn, at, lod < 2);
    if (bare) {
    } else if (only ? only >= SEV_LEG_L : !(sev & SEV_WAIST) && (sev & (SEV_LEG_L | SEV_LEG_R)) != (SEV_LEG_L | SEV_LEG_R))
      skin(*mb.out, b.shoe[L.shoeT ? (L.shoe.x > L.shoe.z * 1.4f ? 0 : 1) : sh < .3f ? 1 : L.shoe.z > L.shoe.x * 1.2f ? 3 : 2].lod[lod], M, pal);
    const bool head = only ? only == SEV_HEAD : !(sev & SEV_HEAD);
    if (ha && head) {
      if (lod < 2 && !b.cap.i.empty()) skin(*mb.out, b.cap, M, pal, 0, nullptr, {0, 0, 0}, 0, 0, nullptr, form);
      if (lod < 2 && !b.crop.i.empty()) skin(*mb.out, b.crop, M, pal, 0, nullptr, {0, 0, 0}, 0, 0, nullptr, form);
      skin(*mb.out, *ha, M, pal, 0, nullptr, lod < 2 ? tress(s.j[J_HEAD], norm(flat(s.j[J_LOOK] - s.j[J_HEAD]))) : vec3{0, 0, 0}, lod < 2 && L.fem ? b.e[B_HEAD].y + .05f : 0, 0, nullptr, form);
    }
    if (!lod && head) skin(*mb.out, near ? b.hairs : b.brow, M, pal, 0, face, {0, 0, 0}, 0, 0, nullptr, form);
    if (!lod && near && head && L.hero && !b.stubble.i.empty()) skin(*mb.out, b.stubble, M, pal, 0, face, {0, 0, 0}, 0, 0, nullptr, form);
    pal[BS_HAIR].col = pal[BS_HAIR].col * 1.02f + vec3{.024f, .021f, .017f};  // a beard is a shade lighter than the hair of the head
    if (near && head && !L.fem && L.body < 0 && (L.beard == 1 || L.beard == 2)) {
      const Part &beard = b.beard[L.beard == 1];
      const size_t start = mb.out->v.size();
      skin(*mb.out, beard, M, pal, 0, nullptr, {0, 0, 0}, 0, 0, nullptr, form);
      const float fade = smooth(.65f, 1.f, len(s.j[J_HEAD] - eye) / detailRange);
      if (fade > 0) {
        // Shorten the silhouette continuously. Each ribbon contracts into its own follicle
        // before it leaves the index buffer, even if the camera is zoomed in.
        const size_t total = beard.i.size() / beardIndices;
        const float left = 1.25f * (1 - fade * fade);
        const size_t keep = std::min(total, (size_t)(left * total));
        mb.out->i.resize(mb.out->i.size() - (total - keep) * beardIndices);
        mb.out->v.resize(start + keep * beardPoints);
        for (size_t i = 0; i < keep; i++) {
          Vtx *v = mb.out->v.data() + start + i * beardPoints;
          const vec3 root = (v[0].p + v[1].p) * .5f;
          const float extent = (1 - .54f * fade) * smooth(0, .25f, left - (i + .5f) / total);
          for (size_t j = 0; j < beardPoints; j++) v[j].p = lerp(root, v[j].p, extent);
        }
      }
      // The strands follow their follicles as the jaw opens. Blinks leave them still.
      if (expression.w[MO_FEAR] || expression.w[MO_PAIN] || expression.w[MO_ANGER] || expression.w[MO_DEAD] || expression.w[MO_TALK])
        for (const Shift &x : beard.x) {
          if (start + x.i >= mb.out->v.size()) break;
          vec3 d = {};
          for (int k = 0; k < MO_N; k++)
            if (expression.w[k] && k != MO_BLINK) d += vec3{(float)x.d[k][0], (float)x.d[k][1], (float)x.d[k][2]} * (expression.w[k] / 4000);
          d = M[B_HEAD].r * d;
          for (size_t j = 0; j < beardPoints; j++) mb.out->v[start + x.i + j].p += d;
        }
    }
    if ((sev | only) && lod < 2)  // raw flesh with the bone in it where he came apart
      for (int k = 0; k < 6; k++) {
        const uint8_t bit = 1 << k;
        const bool leg = bit == SEV_LEG_L || bit == SEV_LEG_R;
        if (only ? bit != only && !(only == SEV_WAIST && leg && carries & bit) : !(sev & bit) || (leg && sev & SEV_WAIST)) continue;
        static const int NEXT[6] = {J_HEAD, J_HAL, J_HAR, J_ANL, J_ANR, J_KNL}, BEFORE[6] = {J_CHEST, J_SHL, J_SHR, J_HIPL, J_HIPR, J_CHEST};
        const vec3 o = s.j[jointOf(bit)];
        stump(mb, bit == SEV_WAIST && bit != only ? o + norm(s.j[J_CHEST] - o) * .065f : o, bit == only ? norm(s.j[BEFORE[k]] - o) : bit == SEV_WAIST ? norm(o - s.j[J_CHEST]) : norm(s.j[NEXT[k]] - o), bit, bit == only);
      }
    return true;
  }
};
static Bodies gBodies;
// A weathered board along x with rounded edges, cut from the timber in the lower right of picture 47. row 0..1: which piece of it.
static bool placeBoard(Mesh &m, const mat4 &X, vec3 c, vec3 h, float row) {
  if (gBodies.prop.empty()) return false;
  const float r = std::min(h.y, h.z) * .45f, v0 = .53f + .42f * row;
  vec2 ring[12], nr[12];
  for (int q = 0; q < 4; q++)
    for (int i = 0; i < 3; i++) {
      const float a = (q + i * .5f) * PI * .5f, sy = q < 2 ? 1.f : -1.f, sz = q == 0 || q == 3 ? 1.f : -1.f;
      nr[q * 3 + i] = {sinf(a), cosf(a)};  // y, z
      ring[q * 3 + i] = {sy * (h.y - r) + r * sinf(a), sz * (h.z - r) + r * cosf(a)};
    }
  auto put = [&](vec3 p, vec3 n, vec2 uv) { m.v.push_back({xform(X, c + p), norm(xdir(X, n)), uv, {255, 255, 255, 255}, {M_PERSON, 128, BS_GUN, 47}}); };
  const uint32_t b = (uint32_t)m.v.size();
  for (float s : {-1.f, 1.f})
    for (int i = 0; i <= 12; i++) put({s * h.x, ring[i % 12].x, ring[i % 12].y}, {0, nr[i % 12].x, nr[i % 12].y}, {.75f + s * .23f, v0 + .028f * fabsf(i / 6.f - 1)});
  for (uint32_t i = 0; i < 12; i++) for (uint32_t k : {i, i + 1, i + 14, i, i + 14, i + 13}) m.i.push_back(b + k);
  for (float s : {-1.f, 1.f}) {
    const uint32_t e = (uint32_t)m.v.size();
    for (int i = 0; i < 12; i++) put({s * h.x, ring[i].x, ring[i].y}, {s, 0, 0}, {.52f + ring[i].x * .2f, v0 + ring[i].y * .2f});
    for (uint32_t i = 1; i < 11; i++) for (uint32_t k : {0u, i, i + 1}) m.i.push_back(e + k);
  }
  return true;
}
static bool placeThing(Mesh &m, int part, const mat4 &X, float size) {
  if (part >= (int)gBodies.prop.size()) return false;
  const size_t n = m.v.size();
  Bodies::place(m, gBodies.prop[part], mat4());
  for (size_t i = n; i < m.v.size(); i++) m.v[i].p = xform(X, m.v[i].p * size), m.v[i].n = xdir(X, m.v[i].n);
  return true;
}
