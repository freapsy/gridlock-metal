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
struct Bodies {
  // What a face can do, tools/people.py MOODS: every point of the head knows where each of them would take it, and they add up.
  enum Mood { MO_FEAR, MO_PAIN, MO_ANGER, MO_DEAD, MO_BLINK, MO_TALK, MO_N };
  struct Face {
    float w[MO_N] = {}, glance = 0;  // glance: metres that the eyes are turned to the side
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
    Part lod[3];
  };
  struct Body {
    bool fem;
    vec3 a[B_N], e[B_N];  // where the bones begin and end at rest: x to the front, y up, z to the right, between the hips
    std::vector<Piece> suit, shoe, hair;
    Part brow, arm;  // arm: both bare arms in full, for his own eyes
    float sole;
  };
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
  static std::vector<uint8_t> unpack(const char *name) {
    std::string s = slurp(assetPath(name));
    uint32_t n = 0;
    if (s.size() > 8) memcpy(&n, s.data(), 4);
    std::vector<uint8_t> raw(n);
    // COMPRESSION_ZLIB is the bare stream: past the two bytes of zlib's header
    if (n && compression_decode_buffer(raw.data(), n, (const uint8_t *)s.data() + 6, s.size() - 6, nullptr, COMPRESSION_ZLIB) != n) raw.clear();
    return raw;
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
    for (Body &b : body) {
      b.fem = u32();
      const int ns = u32(), nh = u32();
      for (int k = 0; k < B_N; k++) get(&b.a[k], 12), get(&b.e[k], 12);
      pieces(b.suit, ns, true);
      pieces(b.shoe, shoes, false);
      pieces(b.hair, nh, true);
      part(b.brow);
      part(b.arm);
      for (Piece &h : b.hair)
        if (h.id == HA_SHORT1 || h.id == HA_SHORT2 || h.id == HA_SHORT3 || h.id == HA_SHORT4) hairline(b, h), tufts(b, h.lod[0]);
      b.sole = 1e9f;
      for (auto &v : b.shoe[0].lod[0].v) b.sole = std::min(b.sole, v.p[1] / 20000.f);
    }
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

  // The short cuts stand off the forehead in a thick roll, like a cap. They grow out of the skin instead: thin at the edge, full further back.
  static void hairline(const Body &b, Piece &h) {
    const vec3 eye = b.e[B_HEAD];
    std::vector<std::pair<vec3, vec3>> scalp;
    for (const BVtx &v : b.suit[0].lod[0].v)
      if (const vec3 p = vec3{(float)v.p[0], (float)v.p[1], (float)v.p[2]} / 20000.f; v.slot == BS_SKIN && p.y > eye.y - .06f)
        scalp.push_back({p, norm(vec3{(float)v.n[0], (float)v.n[1], (float)v.n[2]})});
    for (Part &q : h.lod)
      for (BVtx &v : q.v) {
        vec3 p = vec3{(float)v.p[0], (float)v.p[1], (float)v.p[2]} / 20000.f;
        const float w = smooth(eye.x - .085f, eye.x - .035f, p.x) * smooth(eye.y + .115f, eye.y + .065f, p.y);
        if (w <= 0) continue;
        const std::pair<vec3, vec3> *at = nullptr;
        float best = 1e9f;
        for (auto &s : scalp)
          if (const float d = dot(s.first - p, s.first - p); d < best) best = d, at = &s;
        const float off = at ? dot(p - at->first, at->second) : 0;
        if (off > .003f) p += at->second * ((.003f + (off - .003f) * .15f - off) * w);
        if (at) {  // lit like the skin it lies on, not like the underside of a roll
          const vec3 n = norm(lerp(vec3{(float)v.n[0], (float)v.n[1], (float)v.n[2]} / 127.f, at->second, .8f * w)) * 127.f;
          v.n[0] = (int8_t)n.x, v.n[1] = (int8_t)n.y, v.n[2] = (int8_t)n.z;
        }
        v.p[0] = (int16_t)(p.x * 20000), v.p[1] = (int16_t)(p.y * 20000), v.p[2] = (int16_t)(p.z * 20000);
      }
  }
  // Seen from close by a short cut is no smooth cap: small pointed tufts grow out of it, away from the crown, and break its outline, its edge and the seam of its picture.
  static void tufts(const Body &b, Part &q) {
    const vec3 crown = b.e[B_HEAD] + vec3{-.12f, .13f, 0}, eye = b.e[B_HEAD];
    const size_t n0 = q.i.size();
    float area = 0;
    auto cut = [&](size_t t, vec3 *p) {
      for (int k = 0; k < 3; k++) p[k] = rest(q.v[q.i[t + k]]);
      return cross(p[1] - p[0], p[2] - p[0]);
    };
    vec3 p[3];
    for (size_t t = 0; t < n0; t += 3) area += len(cut(t, p));
    Rng r(9001);
    for (size_t t = 0; t < n0 && q.v.size() < 65000; t += 3) {
      const vec3 face = cut(t, p);
      for (float k = len(face) / area * 2600; k > 0; k--) {
        if (k < 1 && !r.chance(k)) break;
        float u = r.f(), v = r.f();
        if (u + v > 1) u = 1 - u, v = 1 - v;
        const BVtx &A = q.v[q.i[t]], &B = q.v[q.i[t + 1]], &C = q.v[q.i[t + 2]];
        auto mix3 = [&](float x, float y, float z) { return x * (1 - u - v) + y * u + z * v; };
        const vec3 at = p[0] * (1 - u - v) + p[1] * u + p[2] * v, n = norm(vec3{mix3(A.n[0], B.n[0], C.n[0]), mix3(A.n[1], B.n[1], C.n[1]), mix3(A.n[2], B.n[2], C.n[2])});
        const float top = smooth(eye.y + .05f, eye.y + .12f, at.y);
        const vec3 along = norm(projPlane(norm(at - crown) + r.dir() * .45f, n)), side = cross(along, n) * r.r(.0009f, .0021f);
        const float L = lerp(.011f, .019f, top) * r.r(.7f, 1.3f);
        const vec3 corner[3] = {at - side - n * .001f, at + side - n * .001f, at + along * L + n * (L * r.r(.04f, .17f))};
        for (int c = 0; c < 3; c++) {
          BVtx w = A;
          w.p[0] = (int16_t)(corner[c].x * 20000), w.p[1] = (int16_t)(corner[c].y * 20000), w.p[2] = (int16_t)(corner[c].z * 20000);
          w.n[0] = (int8_t)(n.x * 126), w.n[1] = (int8_t)(n.y * 126), w.n[2] = (int8_t)(n.z * 126);
          const float uu = mix3(A.uv[0], B.uv[0], C.uv[0]) + (c == 1 ? 120 : 0), vv = mix3(A.uv[1], B.uv[1], C.uv[1]) + (c == 2 ? 300 : 0);
          w.uv[0] = (uint16_t)clampf(uu, 0, 65535), w.uv[1] = (uint16_t)clampf(vv, 0, 65535);
          q.i.push_back((uint16_t)q.v.size()), q.v.push_back(w);
        }
      }
    }
  }
  static uint32_t hash(const Look &L) {  // the same person every time, out of what he looks like
    uint32_t h = 2166136261u;
    for (float f : {L.skin.x, L.skin.z, L.top.x, L.top.y, L.pants.x, L.pants.z, L.hair.x, L.bulk, L.baggy}) h = (h ^ (uint32_t)(f * 4096)) * 16777619u;
    return h ^ h >> 15;
  }
  int pick(const Look &L, uint32_t h) const {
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
    if (have != id) {
      have = id;
      const Part *su = find(b.suit, suitOf(L, id), 0);
      const Part &cloth = su ? *su : b.suit[0].lod[0];
      float reach = 0;  // how far down the forearm this top has cloth at all
      for (const BVtx &v : cloth.v)
        if (v.slot != BS_SKIN && v.b[0] >= B_ARM && v.b[0] < B_ARM + BO_THIGH) {
          const vec3 a = b.a[B_ARM + BO_FARM], d = b.e[B_ARM + BO_FARM] - a;
          reach = std::max(reach, dot(vec3{(float)v.p[0], (float)v.p[1], (float)v.p[2]} / 20000.f - a, d) / dot(d, d));
        }
      const float cut = reach > .80f ? .97f : .50f;  // where the sleeve ends: a long one at the wrist, a short one leaves the forearm bare
      for (int k = 0; k < 4; k++) {
        const Part &from = k & 1 ? cloth : b.arm;
        Part &to = own[k >> 1][k & 1];
        std::vector<int> at(from.v.size(), -1);
        to.v.clear(), to.i.clear();
        const int lo = B_ARM + (k >> 1) * B_SIDE;
        const vec3 ea = b.a[lo + BO_FARM], ed = b.e[lo + BO_FARM] - ea;
        auto along = [&](const BVtx &v) { return dot(vec3{(float)v.p[0], (float)v.p[1], (float)v.p[2]} / 20000.f - ea, ed) / dot(ed, ed); };
        auto mine = [&](uint16_t i) {
          const BVtx &v = from.v[i];
          return v.b[0] >= lo && v.b[0] < lo + BO_THIGH && (k & 1 ? v.slot != BS_SKIN : along(v) > cut - .16f);
        };
        float hem = 0;  // how wide the sleeve is where it is rolled up
        int rim = 0;
        for (const BVtx &v : from.v)
          if (const float t = along(v); k & 1 && v.slot != BS_SKIN && v.b[0] >= lo && v.b[0] < lo + BO_THIGH && t > cut - .10f && t < cut)
            hem += len(projPlane(vec3{(float)v.p[0], (float)v.p[1], (float)v.p[2]} / 20000.f - ea, norm(ed))), rim++;
        hem = rim ? hem / rim : .045f;
        if (cut > .8f) hem = std::min(hem, .037f);  // a cuff sits close at the wrist
        for (size_t t = 0; t < from.i.size(); t += 3)
          if (mine(from.i[t]) && mine(from.i[t + 1]) && mine(from.i[t + 2]))
            for (int c = 0; c < 3; c++) {
              const int i = from.i[t + c];
              if (at[i] < 0) {
                at[i] = (int)to.v.size(), to.v.push_back(from.v[i]);
                BVtx &v = to.v.back();
                if (v.slot == BS_SKIN)  // his own skin is seen from close by: the shader adds pores, and veins and hair where this says it is the back of the hand
                  v.pad = (uint8_t)(40 + 215 * sat(dot(vec3{(float)v.n[0], (float)v.n[1], (float)v.n[2]} / 127.f, handRest(b, k >> 1).y) * .8f + .35f));
                const float t = along(v);  // what is past the end of the sleeve gathers there in a hem
                if (k & 1 && cut > .8f && t > .35f && t <= cut) {  // a long sleeve narrows evenly down to its cuff
                  const vec3 p = vec3{(float)v.p[0], (float)v.p[1], (float)v.p[2]} / 20000.f, u = norm(ed), o = projPlane(p - ea, u);
                  const float w = len(o), n = lerp(w, std::min(w, hem + .004f), smooth(.35f, cut, t));
                  const vec3 q = (p - o * (1 - n / std::max(w, 1e-4f))) * 20000.f;
                  v.p[0] = (int16_t)q.x, v.p[1] = (int16_t)q.y, v.p[2] = (int16_t)q.z;
                }
                if (k & 1 && cut > .8f && t > cut - .07f) {  // and ends there in one straight edge: a ragged one lets flaps stand off and sun through
                  const vec3 p = vec3{(float)v.p[0], (float)v.p[1], (float)v.p[2]} / 20000.f, u = norm(ed), out = norm(projPlane(p - ea, u));
                  const vec3 q = (ea + ed * lerp(t, cut + .02f, smooth(cut - .07f, cut - .03f, t)) + out * (hem + .003f)) * 20000.f, n = out * 127.f;
                  v.p[0] = (int16_t)q.x, v.p[1] = (int16_t)q.y, v.p[2] = (int16_t)q.z;
                  v.n[0] = (int8_t)n.x, v.n[1] = (int8_t)n.y, v.n[2] = (int8_t)n.z;
                  v.b[0] = (uint8_t)(lo + BO_FARM), v.w[0] = 255, v.w[1] = 0;
                } else if (k & 1 && t > cut) {  // a rolled cuff: over the thickest part, round, and back in under itself
                  const vec3 p = vec3{(float)v.p[0], (float)v.p[1], (float)v.p[2]} / 20000.f, u = norm(ed), out = norm(projPlane(p - ea, u));
                  const float s = sat((t - cut) / .42f), r = hem + .0045f * sinf(PI * std::min(1.f, s * 1.5f)) - .012f * smooth(.6f, 1, s);
                  const vec3 q = (ea + ed * (cut + .055f * sinf(PI * .5f * std::min(1.f, s * 1.6f))) + out * r) * 20000.f, n = norm(out + u * (s * 1.4f)) * 127.f;
                  v.p[0] = (int16_t)q.x, v.p[1] = (int16_t)q.y, v.p[2] = (int16_t)q.z;
                  v.n[0] = (int8_t)n.x, v.n[1] = (int8_t)n.y, v.n[2] = (int8_t)n.z;
                  v.b[0] = (uint8_t)(lo + BO_FARM), v.w[0] = 255, v.w[1] = 0;
                }
              }
              to.i.push_back((uint16_t)at[i]);
            }
      }
    }
    Aff M[B_N];
    const Rot hr = handRest(b, side), H = mul(h, flip(hr));
    auto bone = [&](int i, const Rot &from, vec3 a, vec3 e) {
      vec3 r = b.e[i] - b.a[i], u = norm(r), d = e - a;
      const Rot t = mul(arc(norm(from * u), norm(d)), from);
      M[i] = about(stretch(t, u, len(d) / len(r)), b.a[i], a);
      return t;
    };
    const vec3 fd = norm(wr - el);
    // the arm follows the hand: half of the turn between them is taken back towards the elbow
    const Rot fa = bone(o + BO_FARM2, H, el, wr);
    const vec3 t0 = norm(projPlane(fa * hr.z, fd)), dn = norm(projPlane(vec3{0, 1, 0}, fd));
    const float tw = clampf(atan2f(dot(cross(t0, dn), fd), dot(t0, dn)), -1.f, 1.f) * .5f;
    M[o + BO_FARM] = about(mul(turn(fd, tw), M[o + BO_FARM2].r), b.a[o + BO_FARM], el);
    bone(o + BO_UARM, mul(turn(fd, tw), fa), sh, el);
    for (Aff &a : M)
      if (&a < M + o || &a >= M + o + BO_THIGH) a = M[o + BO_UARM];
    M[o + BO_HAND] = about(H, b.a[o + BO_HAND], wr);
    fingers(b, M, side, h, bend, thumb);
    Finish pal[BS_N];
    paint(L, top, pal);
    const Gather g(b, M);
    skin(m, own[side][0], M, pal, 0, nullptr, {0, 0, 0}, 0, 0, &g);
    skin(m, own[side][1], M, pal, 0, nullptr, {0, 0, 0}, 0, 0, &g);
  }
  // Where thumb and index finger meet, in the hand's own frame (as for arm()), and how far apart their bones are there.
  vec3 pinch(const Look &L, int side, const float bend[4][3], const vec3 thumb[5], float *gap = nullptr) const {
    const Body &b = body[pick(L, hash(L))];
    const int o = B_ARM + side * B_SIDE;
    const Rot h{{1, 0, 0}, {0, 1, 0}, {0, 0, side ? -1.f : 1.f}};
    Aff M[B_N];
    M[o + BO_HAND] = about(mul(h, flip(handRest(b, side))), b.a[o + BO_HAND], {});
    fingers(b, M, side, h, bend, thumb);
    auto tip = [&](int f) { const int i = o + BO_FINGER + f * 3 + 2; return M[i] * ((b.a[i] + b.e[i]) * .5f); };
    const vec3 p = tip(0), q = tip(1), c = (p + q) * .5f;
    if (gap) *gap = len(p - q);
    return {c.x, c.y, c.z * h.z.z};
  }
  // The bones of one hand, how thick the flesh round them is, and the skin of the palm: for fitting it to a thing (Viewmodel::fitHand).
  struct Claw {
    vec3 a[15], e[15];
    float r[15];
    std::vector<vec3> palm;
  };
  void claw(const Look &L, int side, vec3 wr, const Rot &h, const float bend[4][3], const vec3 thumb[5], Claw &c) const {
    const Body &b = body[pick(L, hash(L))];
    const int o = B_ARM + side * B_SIDE;
    const Rot hr = handRest(b, side);
    Aff M[B_N];
    M[o + BO_HAND] = about(mul(h, flip(hr)), b.a[o + BO_HAND], wr);
    fingers(b, M, side, h, bend, thumb);
    static float thick[2][15];
    if (!thick[side][0]) {
      float sum[15] = {}, n[15] = {};
      for (const BVtx &v : b.arm.v)
        if (const int k = v.b[0] - (o + BO_FINGER); k >= 0 && k < 15 && v.w[0] > 150) {
          const vec3 u = norm(b.e[v.b[0]] - b.a[v.b[0]]);
          sum[k] += len(projPlane(rest(v) - b.a[v.b[0]], u)), n[k]++;
        }
      for (int k = 0; k < 15; k++) thick[side][k] = n[k] ? sum[k] / n[k] : .008f;
    }
    for (int k = 0; k < 15; k++) {
      const int i = o + BO_FINGER + k;
      c.a[k] = M[i] * b.a[i], c.e[k] = M[i] * b.e[i], c.r[k] = thick[side][k];
    }
    c.palm.clear();
    for (const BVtx &v : b.arm.v)
      if (v.b[0] == o + BO_HAND && v.w[0] > 200 && dot(vec3{(float)v.n[0], (float)v.n[1], (float)v.n[2]}, hr.y) < -60) c.palm.push_back(M[o + BO_HAND] * rest(v));
  }
  void fingers(const Body &b, Aff *M, int side, const Rot &h, const float bend[4][3], const vec3 thumb[5]) const {
    const int o = B_ARM + side * B_SIDE;
    const Rot hr = handRest(b, side);
    float ang[5][3] = {};
    for (int f = 1; f < 5; f++) {
      float was = 0;
      for (int k = 0; k < 3; k++) {
        const int i = o + BO_FINGER + f * 3 + k;
        const float now = asinf(clampf(-dot(norm(b.e[i] - b.a[i]), hr.y), -1, 1));
        ang[f][k] = bend[f - 1][k] - (now - was);
        was = now;
      }
    }
    curl(b, M, side, ang);
    for (int k = 0; k < 3; k++) {
      const int i = o + BO_FINGER + k;
      const vec3 q = k ? thumb[k + 2] - thumb[k + 1] : thumb[2] - thumb[0], d = norm(h.x * q.x + h.y * q.y + h.z * q.z);
      const Aff &from = k ? M[i - 1] : M[o + BO_HAND];
      M[i] = about(mul(arc(norm(from.r * (b.e[i] - b.a[i])), d), from.r), b.a[i], from * b.a[i]);
    }
  }
  enum { SU_TEE, SU_WHITE, SU_LONG, SU_SHIRT, SU_JACKET, SU_DENIM, SU_SUIT, SU_WORK, SU_FTEE, SU_FSHORTS, SU_SKIRT, SU_SPORT };  // the order of ALLS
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
      case 3:
      case 7:
      case 8: return -1;
      case 6: return HA_SHORT4;
      default: return h % 3 == 0 ? HA_SHORT1 : h % 3 == 1 ? HA_SHORT2 : HA_SHORT4;
    }
  }

  // Bends the fingers of one hand: three angles for each, the thumb first. The bones of the hand must be there already.
  static void curl(const Body &b, Aff *M, int side, const float ang[5][3]) {
    const int o = B_ARM + side * B_SIDE;
    const Rot h = handRest(b, side);
    for (int f = 0; f < 5; f++)
      for (int k = 0; k < 3; k++) {
        const int i = o + BO_FINGER + f * 3 + k;
        vec3 d = norm(b.e[i] - b.a[i]), to = f ? -h.y : norm(-h.y * .55f - h.z);  // the thumb closes across the palm
        const Aff &up = k ? M[i - 1] : M[o + BO_HAND];
        Rot r = turn(norm(cross(d, to)), ang[f][k]);
        M[i] = {mul(up.r, r), up * b.a[i] - mul(up.r, r) * b.a[i]};
      }
  }
  static Rot handRest(const Body &b, int side) {  // x along the fingers, y out of the back of the hand, z to the thumb; mirrored on the right
    const int o = B_ARM + side * B_SIDE;
    vec3 x = norm(b.e[o + BO_HAND] - b.a[o + BO_HAND]), z = norm(projPlane(b.a[o + BO_FINGER + 3] - b.a[o + BO_FINGER + 12], x));
    return {x, side ? cross(x, z) : cross(z, x), z};
  }

  void pose(const Body &b, const Skel &s, const Look &L, Aff *M) const {
    const vec3 *j = s.j;
    auto nrm = [](vec3 f, vec3 u, vec3 r) {  // a frame from a front, an up that rules and a right
      (void)r;
      f = norm(projPlane(f, u));
      return Rot{f, u, cross(f, u)};
    };
    vec3 hr = norm(j[J_HIPR] - j[J_HIPL]), sr = norm(j[J_SHR] - j[J_SHL]), up = norm(j[J_CHEST] - j[J_PELVIS]), nu = norm(j[J_NECK] - j[J_CHEST]);
    const Rot P = nrm(cross(up, hr), up, hr), C = nrm(cross(nu, sr), nu, sr);
    const float bk = lerp(1.f, L.bulk, .5f);
    auto wide = [&](Rot r, float kz) { return Rot{r.x * bk, r.y, r.z * (bk * kz)}; };
    const int AL = B_ARM, AR = B_ARM + B_SIDE;
    const vec3 ms = (b.a[AL] + b.a[AR]) * .5f, shp = j[J_CHEST] + nu * .085f;
    M[B_PELVIS] = about(wide(P, 1), b.a[B_PELVIS], (j[J_HIPL] + j[J_HIPR]) * .5f);
    M[B_CHEST] = about(wide(C, clampf(len(j[J_SHR] - j[J_SHL]) / len(b.a[AR] - b.a[AL]), .92f, 1.14f)), ms, shp);
    {
      vec3 u = norm(P.y + C.y), f = norm(P.x + C.x), q = b.a[B_SPINE];
      M[B_SPINE] = about(wide(nrm(f, u, u), 1), q, (M[B_PELVIS] * q + M[B_CHEST] * q) * .5f);
    }
    vec3 hd = j[J_HEAD], fw = norm(j[J_LOOK] - hd), hu = norm(projPlane(norm(hd - j[J_NECK]), fw));
    M[B_HEAD] = about({fw, hu, cross(fw, hu)}, b.e[B_HEAD], hd + fw * .073f + hu * .012f);
    {
      vec3 a = M[B_CHEST] * b.a[B_NECK], e = M[B_HEAD] * b.a[B_HEAD], r = b.a[B_HEAD] - b.a[B_NECK], d = e - a, u = norm(r);
      const Rot half = nrm(C.x + fw, norm(C.y + hu), hu);
      M[B_NECK] = about(stretch(mul(arc(norm(half * u), norm(d)), half), u, len(d) / len(r)), b.a[B_NECK], a);
    }
    auto bone = [&](int i, const Rot &from, vec3 a, vec3 e) {  // turns as little as it can against the one before; returns the turn without the stretch
      vec3 r = b.e[i] - b.a[i], u = norm(r), d = e - a;
      const Rot t = mul(arc(norm(from * u), norm(d)), from);
      M[i] = about(stretch(t, u, len(d) / len(r)), b.a[i], a);
      return t;
    };
    for (int q = 0; q < 2; q++) {
      const int o = q ? AR : AL;
      vec3 sh = j[q ? J_SHR : J_SHL], el = j[q ? J_ELR : J_ELL], ha = j[q ? J_HAR : J_HAL], fd = norm(ha - el);
      const Rot ua = bone(o + BO_UARM, C, sh, el), fa = bone(o + BO_FARM, ua, el, ha);
      auto thick = [&](int i, float k) { M[i] = about(stretch({M[i].r.x * k, M[i].r.y * k, M[i].r.z * k}, norm(b.e[i] - b.a[i]), 1 / k), b.a[i], M[i] * b.a[i]); };
      const float slim = L.topT == 5 ? 1.f : .90f;  // the sleeves of the suits are cut wide, a puffer jacket may be
      thick(o + BO_UARM, lerp(1.f, L.bulk, 1.1f) * slim), thick(o + BO_FARM, lerp(1.f, L.bulk, .5f) * lerp(1.f, slim, .5f));
      vec3 pm = j[q ? J_PMR : J_PML] - ha;
      const float pl = len(pm);
      float grip = sat((pl - .075f) / .04f);
      if (pl < .05f || pl > .135f)
        pm = restPalm(fd, C.x, C.y, q), grip = 0;
      else
        pm = pm / pl;
      if ((L.bag > 1 && L.bag < 4 && q) || (L.hold && !q)) grip = 1;
      vec3 hx = projPlane(fd, pm);
      if (len(hx) < .15f) hx = projPlane(-C.y, pm);
      hx = norm(hx);
      const Rot hr_ = handRest(b, q), hp = {hx, -pm, q ? cross(-pm, hx) : cross(hx, -pm)}, H = mul(hp, flip(hr_));
      M[o + BO_HAND] = about(H, b.a[o + BO_HAND], ha);
      vec3 t0 = norm(projPlane(fa * hr_.z, fd)), t1 = norm(projPlane(hp.z, fd));  // half of what the wrist turns shows in the lower half of the forearm
      const float tw = clampf(atan2f(dot(cross(t0, t1), fd), dot(t0, t1)), -2.4f, 2.4f) * .5f;
      const Aff &f0 = M[o + BO_FARM];
      M[o + BO_FARM2] = about(mul(turn(fd, tw), f0.r), b.a[o + BO_FARM], el);
      float ang[5][3];
      for (int f = 0; f < 5; f++)
        for (int k = 0; k < 3; k++) {
          static const float REST[3] = {.40f, .58f, .36f}, FIST[3] = {1.05f, 1.45f, .75f}, TREST[3] = {.22f, .24f, .26f}, TFIST[3] = {.35f, .45f, .55f};
          ang[f][k] = f ? lerp(REST[k] * (.7f + .15f * f), FIST[k], grip) : lerp(TREST[k], TFIST[k], grip);
        }
      curl(b, M, q, ang);
      vec3 hp_ = j[q ? J_HIPR : J_HIPL], kn = j[q ? J_KNR : J_KNL], an = j[q ? J_ANR : J_ANL], f = norm(j[q ? J_TOER : J_TOEL] - an), leg = norm(an - kn),
           uf = an - j[q ? J_SOR : J_SOL];
      const float ul = len(uf);
      uf = norm(projPlane(ul > .06f && ul < .105f ? uf / ul : -leg, f));
      const int F = o + BO_FOOT;
      an += uf * (b.a[F].y - b.sole - ANKLE);  // the sole stays on the ground, whatever the shoe
      const Rot th = bone(o + BO_THIGH, P, hp_, kn);
      bone(o + BO_SHIN, th, kn, an);
      vec3 rf = norm(flat(b.a[o + BO_TOE] - b.a[F]));
      M[F] = M[F + 1] = about(mul({f, uf, cross(f, uf)}, flip({rf, {0, 1, 0}, cross(rf, vec3{0, 1, 0})})), b.a[F], an);
    }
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
  // Where cloth gathers: inside a bent elbow, behind a bent knee, over the lap, and a little above the cuffs. The shader is told how far down the limb a
  // point lies (metres / REACH) and how hard it is squeezed there, and lays its folds across the limb.
  struct Gather {
    static constexpr float REACH = 1.1f;
    vec3 u[B_N];
    float off[B_N], len_[4];
    int8_t limb[B_N];
    vec3 joint[4], top[4];  // towards the inside of the bend, as long as it is bent
    Gather(const Body &b, const Aff *M) {
      for (int i = 0; i < B_N; i++) limb[i] = -1;
      auto seen = [&](int from, int i) {  // the way of bone i in the rest pose of the bone it hangs on, less its way at rest
        const vec3 r = norm(b.e[i] - b.a[i]), d = norm(M[i].r * r);
        const Rot &f = M[from].r;
        const vec3 v = norm(vec3{dot(f.x, d) / std::max(.01f, dot(f.x, f.x)), dot(f.y, d) / std::max(.01f, dot(f.y, f.y)), dot(f.z, d) / std::max(.01f, dot(f.z, f.z))});
        return projPlane(v - r, norm(b.e[from] - b.a[from]));
      };
      for (int l = 0; l < 4; l++) {
        const int o = B_ARM + (l & 1 ? B_SIDE : 0), up = o + (l < 2 ? BO_UARM : BO_THIGH), low = o + (l < 2 ? BO_FARM : BO_SHIN);
        len_[l] = len(b.e[up] - b.a[up]);
        for (int i : {up, low, l < 2 ? o + BO_FARM2 : low})
          u[i] = norm(b.e[i] - b.a[i]), off[i] = (i == up ? 0 : len_[l]) - dot(u[i], b.a[i]), limb[i] = (int8_t)l;
        joint[l] = seen(up, low);
        top[l] = l < 2 ? vec3{0, 0, 0} : seen(B_PELVIS, up);
      }
    }
    void at(const BVtx &v, uint8_t &squeeze, uint8_t &down) const {
      int l = -1;
      float w = 0, s = 0;
      const vec3 p = vec3{(float)v.p[0], (float)v.p[1], (float)v.p[2]} / 20000.f, n = vec3{(float)v.n[0], (float)v.n[1], (float)v.n[2]} / 127.f;
      for (int k = 0; k < 4 && v.w[k]; k++)
        if (const int b = v.b[k]; limb[b] >= 0 && (l < 0 || limb[b] == l)) l = limb[b], w += v.w[k], s += v.w[k] * (dot(u[b], p) + off[b]);
      squeeze = 255, down = 0;
      if (l < 0) return;
      s /= w;
      auto near = [&](float c, float r) { return expf(-(s - c) * (s - c) / (r * r)); };
      auto in = [&](vec3 e) { const float a = len(e); return a < .02f ? 0.f : a * (.25f + .75f * std::max(0.f, dot(n, e / a))); };
      const float mid = len_[l], end = l < 2 ? mid + .20f : mid * 1.86f,
                  k = std::max(near(mid, l < 2 ? .075f : .10f) * ((l < 2 ? .20f : .11f) + in(joint[l])), std::max(near(end, .06f) * (l < 2 ? .22f : .34f), l < 2 ? 0 : near(.05f, .08f) * (.10f + in(top[l]))));
      squeeze = (uint8_t)(255 - 255 * sat(k * w / 255)), down = (uint8_t)(255 * sat(s / REACH));
    }
  };
  // Bends one part and writes it into a mesh. pal: what each slot is painted with; the picture goes into the parameter, the slot where the glow is otherwise.
  static void skin(Mesh &m, const Part &p, const Aff *M, const Finish *pal, float puff = 0, const Face *face = nullptr, vec3 sway = {0, 0, 0}, float crown = 0, uint8_t beard = 0, const Gather *gather = nullptr) {
    static f4 c[B_N][4];
    for (int i = 0; i < B_N; i++) {
      const Rot &r = M[i].r;
      const vec3 q[4] = {r.x, r.y, r.z, M[i].t};
      for (int k = 0; k < 4; k++) c[i][k] = f4{q[k].x, q[k].y, q[k].z, 0} * (1 / 255.f);
    }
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
    for (const BVtx &v : p.v) {
      const f4 *b = c[v.b[0]];
      f4 X = b[0] * v.w[0], Y = b[1] * v.w[0], Z = b[2] * v.w[0], T = b[3] * v.w[0];
      for (int k = 1; k < 4 && v.w[k]; k++) b = c[v.b[k]], X += b[0] * v.w[k], Y += b[1] * v.w[k], Z += b[2] * v.w[k], T += b[3] * v.w[k];
      const float K = 1 / 20000.f;
      const f4 n = X * v.n[0] + Y * v.n[1] + Z * v.n[2];
      const vec3 nn = norm(vec3{n.x, n.y, n.z});
      vec3 pos{v.p[0]*K,v.p[1]*K,v.p[2]*K};
      if (face) pos += moved[&v - p.v.data()], pos.z += v.slot == BS_EYE ? face->glance : 0;
      f4 q=X*pos.x+Y*pos.y+Z*pos.z+T;
      if (crown > 0 && pos.y < crown) {
        const float w = sat((crown - pos.y) / .30f);  // the lower, the freer it hangs
        q += f4{sway.x, sway.y, sway.z, 0} * (w * sqrtf(w));
      }
      const uint8_t *s = paint[v.slot];
      const float o = v.slot == BS_TOP ? puff : v.slot == BS_HAIR ? .0018f : 0;  // hair hugs the scalp without floating over the forehead
      *d++ = {{q.x + nn.x * o, q.y + nn.y * o, q.z + nn.z * o}, nn, {v.uv[0] / 65535.f, v.uv[1] / 65535.f}, {s[0], s[1], s[2], (uint8_t)(255 - (v.slot == BS_SKIN ? std::max(v.pad, beard) : v.pad))}, {s[3], s[4], v.slot, v.layer}};
      if (gather && (v.slot == BS_TOP || v.slot == BS_PANTS || v.slot == BS_TOP2 || v.slot == BS_FIXED)) gather->at(v, d[-1].c[3], d[-1].m[1]);
    }
    size_t k = m.i.size();
    m.i.resize(k + p.i.size());
    for (uint16_t i : p.i) m.i[k++] = base + i;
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
    pal[BS_TOP] = S(top, M_CLOTH, .9f);
    pal[BS_PANTS] = S(L.pants, M_CLOTH, .9f);
    pal[BS_TOP2] = S(L.top2, M_CLOTH, .9f);
    pal[BS_SHOE] = S(plain * .82f, M_PLAIN, .55f);
    pal[BS_HAIR] = S(L.hair, M_CLOTH, .6f);
    pal[BS_FIXED] = S(plain, M_CLOTH, .7f);
    pal[BS_EYE] = S(plain, M_PLAIN, .12f);
    pal[BS_BROW] = S(L.hair * std::min(1.25f, .16f / std::max(dot(L.hair, {.3f, .6f, .1f}), .01f)) + vec3{.02f, .015f, .01f}, M_CLOTH, .8f);  // grey hair, darker brows
    pal[BS_LASH] = S({.05f, .04f, .04f}, M_CLOTH, .8f);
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
      int in = -1, out = -1;
      float a = 1e9f, z = -1e9f, near = 1e9f;
      for (size_t i = 0; i < p.v.size(); i++) {
        const vec3 d = m.v[base + i].p - q.at;
        const float t = dot(d, q.dir), r = len(d - q.dir * t), face = dot(m.v[base + i].n, q.dir);
        if (face < -.2f && r + (t > a ? .02f : 0) < near && r > .03f) near = r, in = (int)i;  // nothing on the line itself: the nearest side of him
        if (r < .03f && t < a && face < -.2f) a = t, near = 0, in = (int)i;
        if (r < .04f && t > z && face > .2f) z = t, out = (int)i;
      }
      if (in >= 0 && near < .3f) hole[holes++ % 48] = {who, rest(p.v[in]), norm(vec3{(float)p.v[in].n[0], (float)p.v[in].n[1], (float)p.v[in].n[2]}), gTime, 1};
      if (out >= 0) hole[holes++ % 48] = {who, rest(p.v[out]), norm(vec3{(float)p.v[out].n[0], (float)p.v[out].n[1], (float)p.v[out].n[2]}), gTime, 1.35f};
    }
    for (int h = 0; show && h < std::min(holes, 48); h++) {  // too small to see from afar, but there when one walks up
      const Hole &q = hole[h];
      if (q.who != who || gTime < q.t) continue;
      const float R = .075f * q.size;
      const vec3 u = norm(cross(fabsf(q.n.y) < .9f ? vec3{0, 1, 0} : vec3{1, 0, 0}, q.n)), v = cross(q.n, u);
      for (size_t t = 0; t < p.i.size(); t += 3) {
        vec3 d[3];
        bool close = false;
        for (int c = 0; c < 3; c++) d[c] = rest(p.v[p.i[t + c]]) - q.p, close |= len(d[c]) < R * 1.3f;
        if (!close) close = len((d[0] + d[1] + d[2]) * (1 / 3.f)) < R;
        const BVtx &a = p.v[p.i[t]];
        if (!close || a.n[0] * q.n.x + a.n[1] * q.n.y + a.n[2] * q.n.z < 10) continue;
        for (int c = 0; c < 3; c++) {
          Vtx x = m.v[base + p.i[t + c]];
          x.p += x.n * .0016f;
          x.uv = {dot(d[c], u) / R, dot(d[c], v) / R};
          x.c[0] = (uint8_t)(h * 5);
          x.m[0] = M_HAIR, x.m[1] = MB::b8(1 - expf(-(gTime - q.t) * .45f)), x.m[2] = 13, x.m[3] = 0;
          m.i.push_back((uint32_t)m.v.size());
          m.v.push_back(x);
        }
      }
    }
  }
  enum SeverBit : uint8_t { SEV_HEAD = 1, SEV_ARM_L = 2, SEV_ARM_R = 4, SEV_LEG_L = 8, SEV_LEG_R = 16 };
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
  bool draw(MB &mb, const Skel &s, const Look &L, vec3 top, int lod, Face expression) {
    if (body.empty()) return false;
    const uint32_t h = hash(L);
    const Body &b = body[pick(L, h)];
    Aff M[B_N];
    pose(b, s, L, M);
    const uint8_t sev = severedMask(who);
    auto collapse = [&](int bone, vec3 stump) {
      M[bone].r = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
      M[bone].t = stump;
    };
    if (sev) {
      if (sev & SEV_HEAD) collapse(B_HEAD, s.j[J_NECK]);
      if (sev & SEV_ARM_L) {
        collapse(B_ARM + BO_FARM, s.j[J_ELL]);
        collapse(B_ARM + BO_FARM2, s.j[J_ELL]);
        collapse(B_ARM + BO_HAND, s.j[J_ELL]);
        for (int f = 0; f < 15; f++) collapse(B_ARM + BO_FINGER + f, s.j[J_ELL]);
      }
      if (sev & SEV_ARM_R) {
        const int R0 = B_ARM + B_SIDE;
        collapse(R0 + BO_FARM, s.j[J_ELR]);
        collapse(R0 + BO_FARM2, s.j[J_ELR]);
        collapse(R0 + BO_HAND, s.j[J_ELR]);
        for (int f = 0; f < 15; f++) collapse(R0 + BO_FINGER + f, s.j[J_ELR]);
      }
      if (sev & SEV_LEG_L) {
        collapse(B_ARM + BO_SHIN, s.j[J_KNL]);
        collapse(B_ARM + BO_FOOT, s.j[J_KNL]);
        collapse(B_ARM + BO_TOE, s.j[J_KNL]);
      }
      if (sev & SEV_LEG_R) {
        const int R0 = B_ARM + B_SIDE;
        collapse(R0 + BO_SHIN, s.j[J_KNR]);
        collapse(R0 + BO_FOOT, s.j[J_KNR]);
        collapse(R0 + BO_TOE, s.j[J_KNR]);
      }
    }
    Finish pal[BS_N];
    paint(L, top, pal);
    const Part *su = find(b.suit, suitOf(L, h), lod), *ha = find(b.hair, hairOf(L, h), lod);
    const float sh = dot(L.shoe, {.33f, .33f, .33f});
    const uint32_t at = (uint32_t)mb.out->v.size();
    const Part &worn = su ? *su : b.suit[0].lod[lod];
    const Face *face=lod==0 ? &expression : nullptr;
    const Gather gather(b, M);
    skin(*mb.out, worn, M, pal, L.topT == 5 ? .014f : 0, face, {0, 0, 0}, 0, L.fem ? 0 : L.beard == 2 ? 22 : L.beard == 1 ? 8 : L.beard == 3 ? 14 : 0, lod < 2 ? &gather : nullptr);  // the shader grows it on the jaw
    if (who >= 0 && (holes || !shots.empty())) bleed(*mb.out, worn, at, lod < 2);
    if ((sev & (SEV_LEG_L | SEV_LEG_R)) != (SEV_LEG_L | SEV_LEG_R))
      skin(*mb.out, b.shoe[L.shoeT ? (L.shoe.x > L.shoe.z * 1.4f ? 0 : 1) : sh < .3f ? 1 : L.shoe.z > L.shoe.x * 1.2f ? 3 : 2].lod[lod], M, pal);
    if (ha && !(sev & SEV_HEAD))
      skin(*mb.out, *ha, M, pal, 0, nullptr, lod < 2 ? tress(s.j[J_HEAD], norm(flat(s.j[J_LOOK] - s.j[J_HEAD]))) : vec3{0, 0, 0}, lod < 2 && L.fem ? b.e[B_HEAD].y + .05f : 0);
    if (!lod && !(sev & SEV_HEAD)) skin(*mb.out, b.brow, M, pal, 0, face);
    if (sev && lod < 2) {  // dark wet crimson stump caps at severed joints
      mb.st = S(0x3a0507, M_PLAIN, .12f);
      if (sev & SEV_HEAD) mb.ball(s.j[J_NECK], {.055f, .048f, .055f}, 8, 5);
      if (sev & SEV_ARM_L) mb.ball(s.j[J_ELL], {.038f, .038f, .038f}, 7, 4);
      if (sev & SEV_ARM_R) mb.ball(s.j[J_ELR], {.038f, .038f, .038f}, 7, 4);
      if (sev & SEV_LEG_L) mb.ball(s.j[J_KNL], {.052f, .048f, .052f}, 7, 4);
      if (sev & SEV_LEG_R) mb.ball(s.j[J_KNR], {.052f, .048f, .052f}, 7, 4);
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
