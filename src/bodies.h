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
    Part brow, hairs, arm;  // hairs: brows and lashes one by one, for a face right before the eye; arm: both bare arms in full, for his own eyes
    float sole;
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
      for (Piece &s : b.suit) dentition(s.lod[0], b.e[B_HEAD]);
      const Skull sk(b);
      measure(b, sk);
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

  // The simplified dental mesh has gaps across the incisors. Fit rounded crowns to each head's existing arch.
  // Keep the tongue, atlas coordinates, head weights and lower jaw motion from the source mesh.
  static void dentition(Part &q, vec3 eye) {
    auto tooth = [](const BVtx &v) { return isMouth(v) && v.uv[0] > 59000; };
    size_t first = 0, last;
    while (first < q.v.size() && !tooth(q.v[first])) ++first;
    last = first;
    while (last < q.v.size() && tooth(q.v[last])) ++last;
    const size_t count = last - first;
    if (count < 700 || std::any_of(q.v.begin() + last, q.v.end(), tooth)) return;
    std::vector<Shift> at(count);
    for (const Shift &x : q.x)
      if (x.i >= first && x.i < last) at[x.i - first] = x;
    float front = -1, bite = 1, jawFront = -1;
    Shift jaw{};
    for (size_t i = first; i < last; ++i) {
      const vec3 p = rest(q.v[i]) - eye;
      if (fabsf(p.z) > .0085f || p.x < -.004f) continue;
      const Shift &x = at[i - first];
      if (x.d[MO_TALK][1] < -8) {
        if (p.x > jawFront) jaw = x, jawFront = p.x;
      } else front = std::max(front, p.x), bite = std::min(bite, p.y);
    }
    if (jawFront < 0 || front < 0 || bite > -.04f || bite < -.095f) return;
    const BVtx sample = q.v[first];
    // Keep the centre of the vowel open, with less jaw travel towards each corner of the lips.
    for (Shift &x : q.x) {
      const BVtx &v = q.v[x.i];
      if (v.slot != BS_SKIN) continue;
      const vec3 p = rest(v) - eye;
      const float near = smooth(.038f, .019f, fabsf(p.y - bite)) * smooth(-.017f, .008f, p.x) * smooth(.037f, .025f, fabsf(p.z));
      const float aperture = .86f - .29f * smooth(.005f, .022f, fabsf(p.z));
      for (int8_t &d : x.d[MO_TALK]) d = (int8_t)roundf(d * lerp(1, aperture, near));
    }
    for (int8_t &d : jaw.d[MO_TALK]) d = (int8_t)roundf(d * .90f);
    size_t n = 0;
    for (size_t i = 0; i < q.i.size(); i += 3)
      if (q.i[i] < first || q.i[i] >= last)
        for (size_t j = i; j < i + 3; j++) q.i[n++] = (uint16_t)(q.i[j] >= last ? q.i[j] - count : q.i[j]);
    q.i.resize(n);
    n = 0;
    for (Shift x : q.x)
      if (x.i < first || x.i >= last) {
        if (x.i >= last) x.i -= count;
        q.x[n++] = x;
      }
    q.x.resize(n);
    q.v.erase(q.v.begin() + first, q.v.begin() + last);
    // Each arch is wider at the canines and recedes into the cheek. The last row turns under the biting edge.
    static constexpr float edge[2][6] = {{0, 8.25f, 14.85f, 20.25f, 24.1f, 26.7f}, {0, 5.85f, 11.95f, 17.50f, 21.8f, 25.1f}};
    static constexpr float across[] = {-1, -.90f, -.64f, 0, .64f, .90f, 1};
    static constexpr float height[] = {9.3f, 4.f, 1.f, .2f, 0}, recess[] = {.42f, 0, .06f, .28f, 1.6f};
    const float scale = clampf((front - jawFront) / .0055f, .93f, 1.04f);
    for (int lower = 0; lower <= 1; ++lower)
      for (int k = -5; k < 5; k++) {
        const int toothId = k < 0 ? -1 - k : k;
        const float side = k < 0 ? -1.f : 1.f, up = lower ? -1.f : 1.f;
        const float a = edge[lower][toothId], b = edge[lower][toothId + 1], mid = side * (a + b) * .5f;
        const float tip = (lower ? -3.20f : -3.55f) + up * (toothId == 1 ? .57f : toothId > 2 ? .4f : 0.f) + .11f * side;
        const uint16_t start = (uint16_t)q.v.size();
        vec3 normals[35]{};
        for (int row = 0; row < 5; row++)
          for (int j = 0; j < 7; ++j) {
            const float u = across[j], end = u * u * u * u;
            const float z = scale * (mid + u * ((b - a) * .5f - .035f)), t = z / (26 * scale);
            const float x = 1.7f + lower * 3.8f + 14.f * t * t + 6.f * t * t * t * t + recess[row] + .55f * end;
            const float y = tip + up * (height[row] + .58f * end + (toothId == 2 ? .50f * u * u : 0.f));
            const vec3 pos = eye + vec3{front - .001f * x, bite + .001f * y, .001f * z};
            BVtx v = bare(pos, {1, 0, 0}, 0, 0, sample.layer, sample.slot);
            v.uv[0] = sample.uv[0], v.uv[1] = sample.uv[1];
            if (lower) jaw.i = (uint16_t)q.v.size(), q.x.push_back(jaw);
            q.v.push_back(v);
            if (row && j) {
              const int h = start + row * 7 + j;
              const int tri[] = {h - 8, h - 7, h, h - 8, h, h - 1};
              for (int l = 0; l < 6; l += 3) {
                const int ia = tri[l], ib = tri[l + (lower ? 2 : 1)], ic = tri[l + (lower ? 1 : 2)];
                const vec3 n = norm(cross(rest(q.v[ib]) - rest(q.v[ia]), rest(q.v[ic]) - rest(q.v[ia])));
                for (int idx : {ia,ib,ic}) q.i.push_back((uint16_t)idx), normals[idx-start] += n;
              }
            }
          }
        for (int j = 0; j < 35; j++) {
          const vec3 n = norm(normals[j]) * 126.f;
          BVtx &v = q.v[start+j];
          v.n[0] = (int8_t)n.x, v.n[1] = (int8_t)n.y, v.n[2] = (int8_t)n.z;
        }
      }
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
  // Hair as it grew in the code picture (vorbild/kopf.mm): locks start in the skin, are combed over the skull and lie on it and on each other, some fall into the forehead.
  // In the game a lock is a ribbon of eight steps whose strands the shader draws (picture 255: uv.x = lock.across / 32, uv.y from root to tip; the higher the lock number, the further out it lies).
  struct Skull {  // how far a point is from the skin and which way is out, on a grid of a centimetre
    static constexpr int G = 32;
    static constexpr float C = .010f;
    vec3 lo;
    std::vector<vec4> f;
    Skull(const Body &b) : lo(b.e[B_HEAD] + vec3{-.215f, -.17f, -.155f}), f(G * G * G) {
      std::vector<vec3> p, n;
      for (const BVtx &v : b.suit[0].lod[0].v)
        if (const vec3 q = rest(v); v.slot == BS_SKIN && q.y > lo.y - .03f && q.x > lo.x - .1f && fabsf(q.z) < .2f) p.push_back(q), n.push_back(norm(vec3{(float)v.n[0], (float)v.n[1], (float)v.n[2]}));
      for (int i = 0; i < G * G * G; i++) {
        const vec3 a = lo + vec3{(float)(i % G), (float)(i / G % G), (float)(i / G / G)} * C;
        float best = 1e9f;
        size_t at = 0;
        for (size_t k = 0; k < p.size(); k++)
          if (const float d = dot(a - p[k], a - p[k]); d < best) best = d, at = k;
        if (!p.empty()) f[i] = {n[at].x, n[at].y, n[at].z, dot(a - p[at], n[at])};
      }
    }
    float at(vec3 p, vec3 &n) const {
      const vec3 a = (p - lo) / C;
      const float x = clampf(a.x, 0, G - 1.01f), y = clampf(a.y, 0, G - 1.01f), z = clampf(a.z, 0, G - 1.01f), u = x - floorf(x), v = y - floorf(y), w = z - floorf(z);
      float d = 0;
      n = {0, 0, 0};
      for (int k = 0; k < 8; k++) {
        const vec4 &q = f[(((int)z + (k >> 2)) * G + (int)y + (k >> 1 & 1)) * G + (int)x + (k & 1)];
        const float s = (k & 1 ? u : 1 - u) * (k & 2 ? v : 1 - v) * (k & 4 ? w : 1 - w);
        n += vec3{q.x, q.y, q.z} * s, d += q.w * s;
      }
      n = norm(n);
      return d;
    }
  };
  static void measure(Body &b, const Skull &sk) {
    float raw[Body::DE + 1][Body::DT];
    const vec3 c = b.domeAt();
    for (int j = 0; j <= Body::DE; j++)
      for (int i = 0; i < Body::DT; i++) {
        const float t = TAU * i / Body::DT, h = -.6f + (PI / 2 + .6f) * j / Body::DE;
        const vec3 d = {cosf(h) * cosf(t), sinf(h), cosf(h) * sinf(t)};
        vec3 n;
        float r = .05f;
        while (r < .14f && sk.at(c + d * r, n) < 0) r += .001f;
        raw[j][i] = r;
      }
    for (int j = 0; j <= Body::DE; j++)
      for (int i = 0; i < Body::DT; i++) {
        float sum = 0, all = 0;
        for (int y = -2; y <= 2; y++)
          for (int x = -4; x <= 4; x++) {
            const float w = expf(-(x * x / 8.f + y * y / 2.f)), q = raw[std::min(std::max(j + y, 0), (int)Body::DE)][(i + x + Body::DT) % Body::DT];
            sum += w * q, all += w;
          }
        b.dome[j][i] = j == Body::DE ? raw[j][0] : std::max(sum / all, raw[j][i] - .002f);
      }
  }
  static float scalp(float u, float v) {  // where hair grows in the picture of a head; the shader's stubble ends at the same line
    const float dv = fabsf(v - .4925f);
    const float edge = .218f + .004f * smooth(.034f, 0, dv) - .005f * smooth(.035f, .075f, dv) + .110f * smooth(.075f, .185f, dv);
    const float ear = sqrtf((u - .300f) * (u - .300f) + (dv - .200f) * (dv - .200f));
    return smooth(edge + .014f, edge - .012f, u) * (1 - smooth(.215f, .235f, dv) * smooth(.257f, .277f, u)) * smooth(.045f, .059f, ear);
  }
  static BVtx bare(vec3 p, vec3 n, float u, float v, int layer, int slot) {
    BVtx w = {};
    w.p[0] = (int16_t)(p.x * 20000), w.p[1] = (int16_t)(p.y * 20000), w.p[2] = (int16_t)(p.z * 20000);
    w.n[0] = (int8_t)(n.x * 126), w.n[1] = (int8_t)(n.y * 126), w.n[2] = (int8_t)(n.z * 126);
    w.uv[0] = (uint16_t)(clampf(u, 0, 1) * 65535), w.uv[1] = (uint16_t)(clampf(v, 0, 1) * 65535);
    w.layer = (uint8_t)layer, w.slot = (uint8_t)slot, w.b[0] = B_HEAD, w.w[0] = 255;
    return w;
  }
  static void grow(const Body &b, const Skull &sk, int cut, Part &q, float dense) {
    const vec3 eye = b.e[B_HEAD];
    const Part &skin = b.suit[0].lod[0];
    q = Part();
    struct Cut { float top, side, nape, lift, fall, wild; } c = cut == HA_SHORT1 ? Cut{.104f, .032f, .058f, .024f, .62f, .62f} : cut == HA_SHORT2 ? Cut{.062f, .020f, .026f, .012f, 0, .45f} : cut == HA_SHORT3 ? Cut{.190f, .150f, .150f, .014f, .55f, .40f} : cut == HA_BOB || cut == HA_BOB2 ? Cut{.250f, .185f, .140f, .010f, .6f, .22f} : cut == HA_LONG ? Cut{.440f, .380f, .330f, .010f, .6f, .16f} : cut == HA_AFRO ? Cut{.100f, .085f, .075f, .034f, 0, .5f} : Cut{.044f, .016f, .020f, .015f, .35f, .62f};
    const float part = cut == HA_SHORT3 ? .012f : cut == HA_SHORT2 ? -.034f : -.018f, falls = cut == HA_SHORT3 || cut == HA_BOB || cut == HA_BOB2 || cut == HA_LONG ? 1.f : 0.f;
    Rng r(4711 + cut);
    const float locks = (cut == HA_SHORT4 ? 1300 : cut == HA_SHORT2 ? 1100 : 900) * dense, thin = std::min(820 / locks, 1.7f);
    struct Lock { vec3 at[9], out[9]; float rank; };
    std::vector<Lock> guide;  // seen close, the locks only lead: thousands of fine strands run beside them and close towards their tips
    // Sample the mask at the follicle. The triangles at the temples are wider than the transition to bare skin.
    auto root = [&](const BVtx &A, const BVtx &B, const BVtx &C, vec3 a, vec3 e1, vec3 e2, vec3 &p, float &inner) {
      float u = r.f(), v = r.f();
      if (u + v > 1) u = 1 - u, v = 1 - v;
      auto coord = [&](int i) { return (A.uv[i] * (1 - u - v) + B.uv[i] * u + C.uv[i] * v) / 65535.f; };
      const float tu = coord(0), tv = coord(1), cover = scalp(tu, tv);
      if (cover < 1 && !r.chance(cover)) return false;
      p = a + e1 * u + e2 * v;
      inner = cover * scalp(tu + .015f, tv);
      return true;
    };
    // skin() pushes BS_HAIR out 1.8 mm per vertex. Cancel the offset here so the two curved edges still meet at the tip.
    auto ribbon = [&](vec3 p, vec3 normal, float across, float along) {
      q.v.push_back(bare(p - normal * .0018f, normal, across, along, 255, BS_HAIR));
    };
    auto atTemple = [&](vec3 p) {
      return smooth(eye.y + .061f, eye.y + .017f, p.y) * smooth(eye.x - .077f, eye.x - .040f, p.x) * smooth(.043f, .059f, fabsf(p.z));
    };
    // Taper fine locks across the forehead or temple. Coarse ribbons need their width for coverage.
    auto taper = [&](vec3 p) {
      const float fringe = smooth(eye.x - .050f, eye.x - .010f, p.x) * smooth(eye.y + .076f, eye.y + .048f, p.y);
      const float sideburn = smooth(eye.x - .080f, eye.x - .052f, p.x) * smooth(eye.y + .065f, eye.y + .002f, p.y);
      return 1 - std::max(.55f * fringe, .30f * sideburn);
    };
    float area = 0;
    for (int pass = 0; pass < 2; pass++)
      for (size_t t = 0; t + 2 < skin.i.size(); t += 3) {
        const BVtx &A = skin.v[skin.i[t]], &B = skin.v[skin.i[t + 1]], &C = skin.v[skin.i[t + 2]];
        if (A.slot != BS_SKIN || rest(A).y < eye.y - .16f) continue;
        const vec3 a = rest(A), e1 = rest(B) - a, e2 = rest(C) - a;
        if (std::min({A.uv[0], B.uv[0], C.uv[0]}) > .342f * 65535) continue;
        const float size = len(cross(e1, e2));
        if (!pass) {
          area += size * scalp((A.uv[0] + B.uv[0] + C.uv[0]) / (3 * 65535.f), (A.uv[1] + B.uv[1] + C.uv[1]) / (3 * 65535.f));
          continue;
        }
        if (area <= 0) return;
        for (float k = size / area * locks; k > 0 && q.v.size() < 60000; k--) {
          if (k < 1 && !r.chance(k)) break;
          vec3 p, n;
          float inner;
          if (!root(A, B, C, a, e1, e2, p, inner)) continue;
          sk.at(p, n);
          const float top = smooth(eye.y + .025f, eye.y + .075f, p.y), nape = smooth(eye.x - .11f, eye.x - .15f, p.x) * (1 - top), rank = r.f();
          const bool front = p.x > eye.x - .050f && p.y > eye.y + .040f;
          // Sideburns run down in front of the ear, far shorter than the swept hair above it.
          const float sideRoot = atTemple(p);
          const float temple = falls > 0 ? 0.f : sideRoot;
          const float L = lerp(lerp(c.side * 1.35f, c.top, top), c.nape, nape) * r.r(.80f, 1.16f) * (1 - .30f * temple);
          const float lift = (.0035f + c.lift * (.35f + .65f * top) * rank) * (falls > 0 ? .8f : lerp(.5f, 1.f, inner) * (1 - .70f * temple));
          // Nearby locks bend together, with the finer growth at the edge swept back into the hair.
          const float sweep = sinf((p.z - part) * 114.f + (p.x - eye.x) * 48.f);
          const float fall = falls > 0 ? 1.f : front && r.chance(c.fall * inner * (.8f + .35f * sweep)) ? 1.f : 0.f;
          const vec3 will = (r.dir() * .63f + vec3{0, 0, sweep * .52f}) * (c.wild * (.45f + .55f * top));
          vec3 d = norm(n * .9f + lerp(vec3{-.6f, 0, 0}, vec3{-.06f, -.8f, 0}, sideRoot)), at[9], out[9];
          const int steps = dense < 1 ? 5 : 8;
          for (int i = 0; i <= steps; i++) {
            vec3 m;
            const float h = sk.at(p, m), s = (float)i / steps, up = smooth(eye.y + .025f, eye.y + .075f, p.y), back = smooth(eye.x - .095f, eye.x - .15f, p.x), sd = p.z > part ? 1.f : -1.f;
            at[i] = p, out[i] = m;
            vec3 comb = lerp(vec3{-1, .10f + .25f * up, .45f * sd * up} + vec3{-.1f, -.75f, 0} * (1 - up), vec3{-.25f, -1, 0}, back);
            comb = lerp(comb, vec3{-.08f, -1, 0}, temple);
            const vec3 down = falls > 0 ? vec3{-.55f, -1, 1.1f * sd * up} : vec3{.18f, -.90f, .92f * sd};
            comb = norm(projPlane(norm(lerp(comb, down, fall * (falls > 0 ? 1.f : smooth(.04f, .26f, s)))), m));
            const float want = lift * smooth(0, .35f, s) * (1 - .55f * s) + .0012f;
            d = norm(d * .45f + (comb + will * (.2f + .5f * s) + m * clampf((want - h) * 160, -.6f, .9f)) * .55f);
            if (falls > 0 && p.y < eye.y - .05f) d = norm(lerp(d, vec3{0, -1, 0}, .5f));  // below the ears nothing holds it
            if (cut == HA_AFRO) {  // curls: round and round, a finger thick
              const float a = i * 1.9f + rank * 40;
              const vec3 e = norm(cross(m, vec3{.3f, .2f, 1}));
              d = norm(m * .30f + e * cosf(a) + cross(m, e) * sinf(a));
            }
            p += d * (L / steps * (falls > 0 ? lerp(.40f, 1.60f, (i + .5f) / (steps + 1)) : 1.f));  // short steps where it bends over the skull
            if (falls > 0 && p.x > eye.x - .060f) {  // tuck gradually around the temple
              // Locks already beside the eye take a shorter route behind the ear.
              const float tuck = smooth(eye.y + .085f, eye.y + .025f, p.y) * (1 - .65f * sideRoot);
              p.x = lerp(p.x, eye.x - .060f, .75f * tuck);
              p.z += (at[0].z > part ? 1 : -1) * .012f * tuck;
            }
            if (const float low = smooth(eye.y - .15f, eye.y - .27f, p.y); cut == HA_LONG && low > 0) p.x = lerp(p.x, std::min(p.x, eye.x - .205f), low * .6f);  // over the shoulders and down the back
            if (p.y > sk.lo.y) {
              const float gap = falls > 0 ? .0035f : .0018f, e = sk.at(p, m);
              if (e < gap) p += m * (gap - e);
            }
          }
          if (dense >= 1) {
            Lock l;
            std::copy(at, at + 9, l.at), std::copy(out, out + 9, l.out), l.rank = rank;
            guide.push_back(l);
            continue;
          }
          const int id = std::min(31, (int)(rank * 32));
          const float wide = r.r(.0050f, .0085f) * thin * (falls > 0 ? 1.35f : cut == HA_SHORT4 ? .75f : 1.f), roll = r.r(-.35f, .35f);
          const uint16_t k0 = (uint16_t)q.v.size();
          for (int i = 0; i <= steps; i++) {
            const float s = (float)i / steps, w = wide * ((falls > 0 ? .16f : .42f) + (falls > 0 ? 1.f : .75f) * smooth(0, falls > 0 ? .12f : .3f, s)) * (1 - .88f * smooth(.35f, 1, s)) * lerp(.40f, 1.f, std::max(inner, smooth(.02f, .36f, s)));
            const vec3 dir = norm(at[std::min(i + 1, steps)] - at[std::max(i - 1, 0)]), side = norm(cross(dir, out[i])), flat_ = norm(side + out[i] * (roll * s)), nn = norm(cross(flat_, dir));
            for (int e = 0; e < 2; e++) {
              const float x = e ? 1.f : -1.f;
              ribbon(at[i] + flat_ * (w * x), norm(nn * .5f + out[i] * .8f + flat_ * (.32f * x)), (id + (e ? .985f : .015f)) / 32, s);
            }
            if (i)
              for (int o : {-2, -1, 0, -1, 1, 0}) q.i.push_back((uint16_t)(k0 + i * 2 + o));
          }
        }
      }
    if (guide.size() < 2) return;
    const float fine = cut == HA_SHORT4 ? 3600 : 4100;
    for (size_t t = 0; t + 2 < skin.i.size(); t += 3) {
      const BVtx &A = skin.v[skin.i[t]], &B = skin.v[skin.i[t + 1]], &C = skin.v[skin.i[t + 2]];
      if (A.slot != BS_SKIN || rest(A).y < eye.y - .16f) continue;
      const vec3 a = rest(A), e1 = rest(B) - a, e2 = rest(C) - a;
      if (std::min({A.uv[0], B.uv[0], C.uv[0]}) > .342f * 65535) continue;
      for (float k = len(cross(e1, e2)) / area * fine * (a.x > eye.x - .075f && a.y > eye.y + .04f ? 1.80f : .85f); k > 0 && q.v.size() < 62000; k--) {
        if (k < 1 && !r.chance(k)) break;
        vec3 p;
        float inner;
        if (!root(A, B, C, a, e1, e2, p, inner)) continue;
        float da = 1e9f, db = 1e9f;
        const Lock *la = &guide[0], *lb = la;
        for (const Lock &l : guide) {
          const vec3 o = l.at[0] - p;
          const float d = dot(o, o) * (1 + .35f * l.rank) * (falls > 0 && (l.at[0].z > part) != (p.z > part) ? 30.f : 1.f);  // nobody combs across a parting
          if (d < da) lb = la, db = da, la = &l, da = d;
          else if (d < db) lb = &l, db = d;
        }
        const bool stray = inner > .9f && r.chance(.07f);
        const float lengthScale = r.r(.76f, 1.f);
        const float L = lengthScale * (stray ? lerp(r.r(.34f, .76f), 1.f, inner) : 1.f);
        const float hold = stray ? .15f : r.r(.54f, .89f), w = .31f * sqrtf(da / std::max(db, 1e-9f));
        const float widthScale = falls > 0 ? lerp(1.4f, .85f, atTemple(p)) : cut == HA_AFRO ? 1.f : 1.f - .39f * smooth(.44f, .95f, la->rank);
        const float wide = stray ? r.r(.00015f, .00032f) : r.r(.00115f, .00255f) * widthScale * lerp(.20f, 1, inner);
        // Long locks travel farther in the first segment. Shorten the transparent root at the parting.
        const float start = falls > 0 ? lerp(.012f, .092f, inner) : .014f;
        const float roll = r.r(-.55f, .55f), rank = clampf(la->rank + r.r(-.13f, .13f), 0, .999f);
        const vec3 wob = r.dir() * (stray ? r.r(.002f, .008f) : r.r(.0004f, .0018f));
        // Only the close mesh needs individual roots. Draw neighbouring follicles closer to the part,
        // keeping a narrow strip of scalp and both comb directions intact.
        const float dz = p.z - part;
        const float parting = falls > 0 ? smooth(.018f, .006f, fabsf(dz)) * smooth(eye.y + .032f, eye.y + .071f, p.y) : 0.f;
        const float temple = cut == HA_AFRO ? 0.f : atTemple(p);
        const float loose = cut == HA_AFRO ? 0.f : std::max({1 - inner, parting, temple});
        const float ridge = sgn(dz) * (.00105f + .055f * fabsf(dz) + .00045f * roll);
        const float fan = std::min(.006f, len(la->at[1] - la->at[0]) * .55f) + .005f * temple;
        const vec3 along = la->at[1] - la->at[0];
        const vec3 spread = norm(cross(along, la->out[0])) * (roll * loose * fan);
        const int steps = 5, id = (int)(rank * 32);
        vec3 at[6], out[6];
        bool throat = false;  // a strand that ends up in front of the neck is left out
        for (int i = 0; i <= steps; i++) {
          // Spend more of the five segments on the dome, before long hair falls almost straight.
          const float s = (float)i / steps, x = std::min(s * L * 8 * (falls > 0 ? .58f + .42f * s : 1.f), 7.999f), f = x - (int)x;
          const int n = (int)x;
          const vec3 ga = lerp(la->at[n], la->at[n + 1], f), gb = lerp(lb->at[n], lb->at[n + 1], f), own = p + (ga - la->at[0]) * (1 - w) + (gb - lb->at[0]) * w;
          out[i] = norm(lerp(la->out[n], la->out[n + 1], f));
          // Fan out at the skin and join the guide again before the ends, without changing the strand count.
          at[i] = lerp(own, ga, hold * smooth(.02f + loose * .18f, .85f, s)) + wob * (s * s);
          at[i] += spread * (4 * s * (1 - s) * smooth(.72f, .12f, s));
          at[i].z += (ridge - dz) * parting * smooth(.44f, 0, s);
          if (!i) at[i] += out[i] * (.00080f * parting + .00055f * temple);
          if (temple > 0 && falls == 0) at[i].y -= temple * (.0025f + .0045f * roll) * (4 * s * (1 - s));
          if (stray) at[i] += out[i] * (.017f * s * (1 - s));
          if (i && at[i].y > sk.lo.y) {
            vec3 m;
            const float gap = falls > 0 ? .0045f : .0018f, e = sk.at(at[i], m);
            if (e < gap) at[i] += m * (gap - e);
          }
          throat |= at[i].y < eye.y - .12f && at[i].x > eye.x - .10f && fabsf(at[i].z) < .055f;
        }
        if (throat) continue;
        // A small bend across neighbouring samples rounds the combed crest without flattening tight curls.
        if (cut != HA_AFRO && falls == 0) {
          vec3 prev = at[0];
          for (int i = 1; i < steps; i++) {
            const vec3 old = at[i];
            at[i] = lerp(old, (prev + at[i + 1]) * .5f, .38f);
            prev = old;
            vec3 m;
            if (const float e = sk.at(at[i], m); e < .0016f) at[i] += m * (.0016f - e);
          }
        }
        const uint16_t k0 = (uint16_t)q.v.size();
        vec3 previous = {};
        for (int i = 0; i <= steps; i++) {
          const float s = (float)i / steps;
          const float rootWidth = lerp(.12f, .80f, inner) * (1 - .12f * parting);
          const float h = wide * (1 - .90f * smooth(.36f, 1, s)) * (i ? 1.f : rootWidth) * taper(at[i]) * (1 + temple * (.37f - .54f * inner));
          const vec3 dir = norm(at[std::min(i + 1, steps)] - at[std::max(i - 1, 0)]), side = norm(cross(dir, out[i]));
          vec3 flat_ = norm(side + out[i] * roll);
          const vec3 nn = norm(cross(flat_, dir));
          if (dot(previous, flat_) < 0) flat_ *= -1.f;  // keep both edges continuous over a tight bend
          previous = flat_;
          for (int e = 0; e < 2; e++) {
            const float x = e ? 1.f : -1.f;
            ribbon(at[i] + flat_ * (h * x), norm(nn * .5f + out[i] * .8f + flat_ * (.32f * x)), (id + (e ? .985f : .015f)) / 32, lerp(start, 1.f, s));
          }
          if (i)
            for (int o : {-2, -1, 0, -1, 1, 0}) q.i.push_back((uint16_t)(k0 + i * 2 + o));
        }
      }
    }
  }
  static float whiskers(float u, float v, bool goatee) {  // where a beard grows in the picture of a head, as the shader paints it (renderer.h, "a beard")
    const float dv = fabsf(v - .4925f);
    if (u < .29f || u > .487f || dv > .198f) return 0;
    // The two wings part under the nose, then droop towards the corners of the mouth.
    const float wing = smooth(.006f, .045f, dv), a = (u - .390f) / .0225f, c = dv / .032f;
    const float lip_ = smooth(.351f, .360f, u - .009f * wing) * (1 - smooth(.367f, .379f, u - .016f * wing)) *
                       (1 - smooth(.031f, .047f, dv)) * (.48f + .52f * smooth(.001f, .009f, dv));
    const float edge = .395f - .021f * smooth(.015f, .046f, dv) + .007f * smooth(.044f, .075f, dv) - .074f * smooth(.073f, .183f, dv);
    float jaw = smooth(-.011f, .036f, u - edge) * (1 - smooth(.168f, .198f, dv)) * (1 - smooth(.447f, .487f, u + dv * .24f));
    jaw *= 1 - .62f * smooth(.005f, .017f, dv) * (1 - smooth(.019f, .032f, dv)) * (1 - smooth(.415f, .428f, u));
    if (goatee) jaw *= 1 - smooth(.035f, .056f, dv + .008f * smooth(.420f, .460f, u));
    return std::max(jaw, lip_) * smooth(1.f, 1.20f, sqrtf(a * a + c * c));
  }
  static constexpr size_t beardPoints = 8, beardIndices = 18;  // four pairs, three quads per whisker
  static void growBeard(const Body &b, const Skull &sk, Part &q, bool goatee) {
    const vec3 eye = b.e[B_HEAD];
    const Part &skin = b.suit[0].lod[0];
    std::vector<Shift> shift(skin.v.size());
    for (const Shift &x : skin.x) shift[x.i] = x;
    Rng r(goatee ? 919 : 477), rank(1927);
    std::vector<std::pair<float, uint16_t>> strands;
    float area = 0;
    for (int pass = 0; pass < 2; pass++)
      for (size_t t = 0; t + 2 < skin.i.size(); t += 3) {
        const BVtx &A = skin.v[skin.i[t]], &B = skin.v[skin.i[t + 1]], &C = skin.v[skin.i[t + 2]];
        const vec3 a = rest(A), e1 = rest(B) - a, e2 = rest(C) - a;
        if (A.slot != BS_SKIN || a.y < eye.y - .20f) continue;
        const float size = len(cross(e1, e2));
        const float mu = (A.uv[0] + B.uv[0] + C.uv[0]) / (3 * 65535.f), mv = (A.uv[1] + B.uv[1] + C.uv[1]) / (3 * 65535.f);
        if (!pass) {
          area += size * whiskers(mu, mv, goatee);
          continue;
        }
        const float density = 1 + (.82f * (1 - smooth(.378f, .395f, mu)) + .40f * smooth(.402f, .420f, mu) * (1 - smooth(.430f, .450f, mu))) *
                                  (1 - smooth(.030f, .050f, fabsf(mv - .4925f)));
        for (float k = size * density / std::max(area, 1e-6f) * (goatee ? 2300 : 5800); k > 0 && q.v.size() < 65000; k--) {
          if (k < 1 && !r.chance(k)) break;
          float u = r.f(), v = r.f();
          if (u + v > 1) u = 1 - u, v = 1 - v;
          const float tu = (A.uv[0] + ((float)B.uv[0] - A.uv[0]) * u + ((float)C.uv[0] - A.uv[0]) * v) / 65535.f, tv = (A.uv[1] + ((float)B.uv[1] - A.uv[1]) * u + ((float)C.uv[1] - A.uv[1]) * v) / 65535.f;
          const float g = whiskers(tu, tv, goatee);
          if (!r.chance(g * (.70f + .30f * g))) continue;
          vec3 p = a + e1 * u + e2 * v;
          auto normal = [](const BVtx &w) { return vec3{(float)w.n[0], (float)w.n[1], (float)w.n[2]}; };
          vec3 m = norm(normal(A) * (1 - u - v) + normal(B) * u + normal(C) * v);
          const float z = fabsf(p.z), chin = smooth(.050f, .010f, z) * smooth(eye.y - .073f, eye.y - .111f, p.y);
          const float lip_ = (1 - smooth(.376f, .396f, tu)) * (1 - smooth(.032f, .050f, fabsf(tv - .4925f)));
          // Neighbours share a slight curl. Cheek hairs turn in, upper lip hairs sweep out.
          const float wave = sinf(420.f * p.z + 185.f * p.y), sweep = lerp(-.22f, .62f - .34f * smooth(.013f, .029f, z), lip_);
          const float L = lerp(lerp(goatee ? .007f : .009f, goatee ? .012f : .017f, chin), .0075f, lip_) *
                          r.r(.66f, 1.12f) * lerp(.32f, 1.f, g) * (1 + .07f * wave);
          const float wide = r.r(.00023f, .00045f) * lerp(.34f, 1.f, g) * (1 - .18f * lip_), roll = r.r(-.58f, .58f);
          const vec3 will = r.dir() * (.27f + .12f * lip_), to = norm(vec3{.08f, -1, sgn(p.z) * sweep + .13f * wave});
          vec3 d = norm(m * lerp(.36f, .75f, g) + to * .70f + will), at[4], out[4];
          for (int i = 0; i < 4; i++) {
            if (i) {
              vec3 next;
              const float h = sk.at(p, next);
              m = norm(lerp(m, next, .45f));
              p += m * clampf(.00065f - h, 0, L * .14f);
            }
            at[i] = p, out[i] = m;
            p += d * (L / 3), d = norm(d + to * .65f + will * .3f);
          }
          const int id = r.i(32);
          const uint16_t k0 = (uint16_t)q.v.size();
          const float jaw = smooth(.069f, .106f, eye.y - at[0].y);
          strands.emplace_back(rank.f() / (.65f + .35f * g + .60f * jaw + .18f * lip_), k0);
          // Store one expression per whisker, interpolated from the skin at its root.
          const Shift &sa = shift[skin.i[t]], &sb = shift[skin.i[t + 1]], &sc = shift[skin.i[t + 2]];
          Shift root = {};
          root.i = k0;
          bool moves = false;
          for (int k = 0; k < MO_N; k++)
            for (int j = 0; j < 3; j++) {
              root.d[k][j] = (int8_t)roundf(sa.d[k][j] * (1 - u - v) + sb.d[k][j] * u + sc.d[k][j] * v);
              moves |= root.d[k][j] != 0;
            }
          if (moves) q.x.push_back(root);
          for (int i = 0; i < 4; i++) {
            const float s = i / 3.f, w = wide * (i ? 1 - .82f * smooth(.32f, 1, s) : .42f);
            const vec3 dir = norm(at[std::min(i + 1, 3)] - at[std::max(i - 1, 0)]), side = norm(cross(dir, out[i])), flat_ = norm(side + out[i] * roll), nn = norm(cross(flat_, dir));
            for (int e = 0; e < 2; e++) {
              const float x = e ? 1.f : -1.f;
              // Undo skin()'s scalp offset on both edges. It otherwise lifts roots and spreads even pointed tips.
              const vec3 n = norm(nn * .5f + out[i] * .8f + flat_ * (.19f * x));
              q.v.push_back(bare(at[i] + flat_ * (w * x) - n * .0018f, n, (id + (e ? .985f : .015f)) / 32, .08f + .86f * s, 255, BS_HAIR));
            }
          }
        }
      }
    // At a distance the sparse hairs on the cheek give way first. Keep more of the jawline.
    std::sort(strands.begin(), strands.end());
    // Keep each visible prefix contiguous for skinning and shortening. Remap its expressions once.
    std::vector<uint16_t> roots(strands.size());
    std::vector<BVtx> ordered;
    ordered.reserve(q.v.size());
    q.i.reserve(strands.size() * beardIndices);
    for (const auto &strand : strands) {
      const auto root = (uint16_t)ordered.size();
      roots[strand.second / beardPoints] = root;
      ordered.insert(ordered.end(), q.v.begin() + strand.second, q.v.begin() + strand.second + beardPoints);
      for (int i = 1; i < 4; i++)
        for (int o : {-2, -1, 0, -1, 1, 0}) q.i.push_back((uint16_t)(root + i * 2 + o));
    }
    q.v.swap(ordered);
    for (Shift &x : q.x) x.i = roots[x.i / beardPoints];
    std::sort(q.x.begin(), q.x.end(), [](const Shift &a, const Shift &b) { return a.i < b.i; });
  }
  // Single hairs instead of the pictures of brows and lashes; they follow every grimace of the picture's nearest point.
  static void lashes(Body &b) {
    const vec3 eye = b.e[B_HEAD];
    std::vector<vec3> tri[2];  // the skin and the balls of the eyes, seen from the front
    const Part &s = b.suit[0].lod[0];
    for (size_t t = 0; t + 2 < s.i.size(); t += 3) {
      const BVtx *v[3] = {&s.v[s.i[t]], &s.v[s.i[t + 1]], &s.v[s.i[t + 2]]};
      const vec3 q = rest(*v[0]) - eye;
      if ((v[0]->slot != BS_SKIN && v[0]->slot != BS_EYE) || q.x < -.06f || q.y < -.03f || q.y > .04f) continue;
      for (int k = 0; k < 3; k++) tri[v[0]->slot == BS_EYE].push_back(rest(*v[k]) - eye);
    }
    auto front = [&](int k, float y, float z) {
      float best = -1;
      for (size_t t = 0; t + 2 < tri[k].size(); t += 3) {
        const vec3 a = tri[k][t], e = tri[k][t + 1] - a, f = tri[k][t + 2] - a;
        const float D = e.y * f.z - f.y * e.z;
        if (fabsf(D) < 1e-12f) continue;
        const float u = ((y - a.y) * f.z - f.y * (z - a.z)) / D, v = (e.y * (z - a.z) - (y - a.y) * e.z) / D;
        if (u >= 0 && v >= 0 && u + v <= 1) best = std::max(best, a.x + e.x * u + f.x * v);
      }
      return best;
    };
    Part &q = b.hairs = b.brow;
    const size_t old = q.v.size(), shifts = q.x.size();
    q.i.clear();  // the pictures themselves are drawn no more, their points still carry the grimaces
    auto hair = [&](vec3 p, vec3 a, vec3 to, float L, float w, int slot) {
      size_t near = 0;
      float best = 1e9f;
      for (size_t k = 0; k < old; k++)
        if (const vec3 o = rest(q.v[k]) - eye - p; q.v[k].slot == slot && dot(o, o) < best) best = dot(o, o), near = k;
      a = norm(a), to = norm(to);
      const vec3 m = p + a * (L * .5f), t = m + to * (L * .5f), sd = norm(cross(a, vec3{1, .01f, 0})) * w, up = norm(vec3{1, .5f, 0});
      const uint16_t k0 = (uint16_t)q.v.size();
      for (const vec3 &x : {p - sd, p + sd, m - sd * .8f, m + sd * .8f, t}) {
        BVtx v = bare(eye + x, up, .5f, .5f, 254, slot);
        std::copy(q.v[near].b, q.v[near].b + 4, v.b), std::copy(q.v[near].w, q.v[near].w + 4, v.w);
        q.v.push_back(v);
      }
      for (size_t k = 0; k < shifts; k++)
        if (q.x[k].i == near)
          for (int c = 0; c < 5; c++) {
            Shift x = q.x[k];
            x.i = (uint16_t)(k0 + c), q.x.push_back(x);
          }
      for (int c : {0, 1, 3, 0, 3, 2, 2, 3, 4}) q.i.push_back((uint16_t)(k0 + c));
    };
    Rng r(77);
    for (int i = 0; i < 860; i++) {
      const float f = r.f(), sd = i & 1 ? 1.f : -1.f, w = (b.fem ? .0025f : .0043f) * (1 - .72f * f * f) * smooth(-.06f, .16f, f), off = r.r(-1, 1), y = .0072f + .0075f * sinf(f * 2.45f) - .0040f * f * f * f + off * w, z = sd * (.012f + .038f * f), in = smooth(.45f, 0, f), x = front(0, y, z);
      const float bend = clampf((front(0, y, z + sd * .004f) - x) / .004f, -3.f, 0.f);  // round the temple with the skin, not straight on into the air
      if (x > -.05f && !r.chance(.5f * (1 - smooth(0, .3f, f)))) hair({x, y, z}, vec3{.26f + .8f * bend, .35f + 1.1f * in, .8f * sd} + r.dir() * .20f, vec3{-.05f + bend, (off > 0 ? -.35f : .08f) + .5f * in, sd} + r.dir() * .16f, r.r(.006f, .011f), .00017f, BS_BROW);
    }
    for (int sd = -1; sd <= 1; sd += 2)
      for (int up = 0; up < 2; up++)
        for (int i = 0, n = up ? 66 : 34; i < n; i++) {  // a lid ends where, from the front, eye turns into skin
          const float f = (i + r.r(.1f, .9f)) / n, z = sd * (.020f + .0235f * f);
          auto sees = [&](float y) { return front(1, y, z) > front(0, y, z); };
          float in = 1, out = up ? .014f : -.014f;
          for (float y : {0.f, .002f, -.002f, .004f, -.004f})
            if (in == 1 && sees(y)) in = y;
          if (in == 1) continue;
          for (int k = 0; k < 9; k++) {
            const float m = (in + out) / 2;
            (sees(m) ? in : out) = m;
          }
          // Short fine lashes near the tear duct, longer and fanning out towards the temple.
          const float side = (f - .34f) * 1.28f * sd, taper = (.42f + .58f * smooth(0, .38f, f)) * (1 - .30f * smooth(.77f, 1, f));
          const float length = taper * (up ? r.r(.005f, .008f) * (b.fem ? 1.13f : 1.f) : r.r(.0026f, .0043f));
          const float width = r.r(.82f, 1.14f) * (.55f + .45f * taper) * (up ? .000135f : .00009f);
          hair({front(0, out + (up ? .0003f : -.0003f), z), out, z}, vec3{1, up ? -.07f : -.11f, side * .48f} + r.dir() * .09f, vec3{.52f, up ? 1.15f : -.83f, side} + r.dir() * .17f, length, width, BS_LASH);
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
      const float cut = reach > .80f ? 1.03f : .50f;  // where the sleeve ends: a long one at the wrist, a short one leaves the forearm bare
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
        if (cut > .8f) hem = clampf(hem, .040f, .043f);  // a cuff sits close at the wrist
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
                  const int hand = (int)(120 * smooth(cut - .07f, cut - .02f, t));  // the cuff goes half the way with a bent wrist, or the hand comes through it
                  v.b[0] = (uint8_t)(lo + BO_FARM), v.b[1] = (uint8_t)(lo + BO_HAND), v.w[0] = (uint8_t)(255 - hand), v.w[1] = (uint8_t)hand, v.w[2] = v.w[3] = 0;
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
      case 3: return -1;
      case 7: return HA_SHORT1;
      case 8: return HA_SHORT2;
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
        Rot in{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
        if (f && !k) {  // spread fingers draw together as they close
          const vec3 at = norm(d - h.z * (dot(d, h.z) * .85f * smooth(.1f, 1.3f, ang[f][0] + ang[f][1])));
          in = arc(d, at), d = at;
        }
        Rot r = mul(turn(norm(cross(d, to)), ang[f][k]), in);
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
    // What somebody weighs sits on the belly first, then on hips and thighs. Nothing for him who has a body of his own.
    const float fat = L.body >= 0 ? 0 : clampf((L.bulk - 1.02f) * 5 + L.belly * .7f, -.5f, 1.1f);
    const int AL = B_ARM, AR = B_ARM + B_SIDE;
    const vec3 ms = (b.a[AL] + b.a[AR]) * .5f, shp = j[J_CHEST] + nu * .085f;
    M[B_PELVIS] = about(wide({P.x * (1 + .08f * fat), P.y, P.z}, 1 + .07f * fat), b.a[B_PELVIS], (j[J_HIPL] + j[J_HIPR]) * .5f);
    M[B_CHEST] = about(wide(C, clampf(len(j[J_SHR] - j[J_SHL]) / len(b.a[AR] - b.a[AL]), .92f, 1.14f)), ms, shp);
    {
      vec3 u = norm(P.y + C.y), f = norm(P.x + C.x), q = b.a[B_SPINE];
      const Rot mid = nrm(f, u, u);
      M[B_SPINE] = about(wide({mid.x * (1 + (L.fem ? .13f : .20f) * fat), mid.y, mid.z}, 1 + .12f * fat), q, (M[B_PELVIS] * q + M[B_CHEST] * q) * .5f);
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
          static const float REST[3] = {.26f, .40f, .22f}, FIST[3] = {1.05f, 1.45f, .75f}, TREST[3] = {.04f, .10f, .12f}, TFIST[3] = {.35f, .45f, .55f};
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
      if (fat) thick(o + BO_THIGH, 1 + .11f * fat), thick(o + BO_SHIN, 1 + .06f * fat);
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
  // Bunch the cloth at elbows, knees and cuffs. Send the amount of compression
  // and distance along the limb to the shader for the finer creases.
  struct Gather {
    static bool fabric(int slot) { return slot == BS_TOP || slot == BS_PANTS || slot == BS_TOP2 || slot == BS_FIXED; }
    // Only the single-layer jersey and the plain jeans can lift along the vertex normal.
    // On tailored pieces this would split pockets, buttons and turned-back cuffs.
    static bool loose(const BVtx &v) {
      const int cut = v.layer - 10;
      return (v.slot == BS_TOP && (cut == SU_TEE || cut == SU_WHITE || cut == SU_LONG || cut == SU_FTEE || cut == SU_SPORT)) ||
             (v.slot == BS_PANTS && (cut <= SU_SHIRT || cut == SU_FTEE || cut == SU_SPORT));
    }
    vec3 u[B_N];
    float off[B_N], len_[4], bend_[4], flex_[4];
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
        bend_[l] = .13f * len(joint[l]), flex_[l] = .13f * len(top[l]);
      }
    }
    // Broad folds lift the silhouette and turn the normal together. Work at rest, before
    // the joint bends, so a change of pose squeezes the same fold instead of sliding it.
    void at(const BVtx &v, Vtx &out, const Aff *M, bool fine) const {
      out.m[1] = 0;
      int l = -1, bone = v.b[0];
      float w = 0, s = 0;
      const vec3 p = rest(v);
      for (int k = 0; k < 4 && v.w[k]; k++) {
        const int b = v.b[k];
        if (limb[b] < 0 || (l >= 0 && limb[b] != l)) continue;
        if (l < 0) bone = b, l = limb[b];
        w += v.w[k], s += v.w[k] * (dot(u[b], p) + off[b]);
      }
      float load, phase;
      vec3 slope;
      if (l < 0) {
        if (!fine || v.slot != BS_TOP || p.y > .31f || p.y < -.02f || !loose(v)) return;
        // Spare fabric hangs over the waistband, a little higher at the sides.
        const float h = p.y - .76f * p.z * p.z;
        load = smooth(-.04f, .05f, h) * smooth(.30f, .09f, h) * .21f;
        phase = h * 62 + p.x * 11 + p.z * 13 + v.layer * 2.4f;
        slope = {11, 62, 13 - 94 * p.z};
      } else {
        s /= w;
        out.m[1] = MB::b8(s / 1.1f);
        const vec3 n = vec3{(float)v.n[0], (float)v.n[1], (float)v.n[2]} / 127.f;
        auto near = [&](float c, float r) { const float a = std::max(0.f, 1 - .30f * (s - c) * (s - c) / (r * r)); return a * a * a; };
        auto in = [&](vec3 e) { return .87f * std::max(0.f, dot(n, e)); };
        const float mid = len_[l], end = l < 2 ? mid + .20f : mid * 1.86f;
        load = sat(w / 255 * std::max(near(mid, l < 2 ? .085f : .115f) * ((l < 2 ? .25f : .18f) + bend_[l] + in(joint[l])),
                     std::max(near(end, .075f) * (l < 2 ? .31f : .47f), l < 2 ? 0 : near(.05f, .09f) * (.15f + flex_[l] + in(top[l])))));
        const vec3 bias{17, 0, l & 1 ? 14.f : -14.f};
        const float freq = l < 2 ? 83.f : 64.f;
        phase = (s - mid) * freq + dot(p, bias) + l * 1.7f;
        slope = u[bone] * freq + bias;
      }
      if (load < .02f) return;
      if (!fine || !loose(v)) {
        out.c[3] = MB::b8(1 - load);
        return;
      }
      const float wave = .5f + .5f * sinf(phase), lift = .0054f * load;
      // Inside a sharp bend the triangles are already close to touching. Keep
      // the shading there but let the extra thickness fall to zero at the joint.
      const float room = l < 0 ? 1.f : 1 - smooth(.03f, .085f, bend_[l]) * smooth(.19f, .065f, fabsf(s - len_[l]));
      out.p += out.n * (lift * wave * room);
      out.n = norm(out.n - projPlane(M[bone].r * slope, out.n) * (.5f * lift * cosf(phase)));
      out.c[3] = MB::b8(1 - load * (1 - .52f * wave));  // shade in the valley, strongest inside a bend
    }
  };
  // One smooth change of space for skin, eyes, brows, lashes, beard and hair. All distances are from the midpoint of the eyes.
  struct Form {
    vec3 eye;
    uint32_t who = 0;
    float scaleY = 1, wide = 0, jaw = 0, length = 0, chin = 0, nose = 0, wing = 0, cheek = 0, brow = 0;
    float lips = 0, mouth = 0, tip_ = 0, hollow = 0, sag = 0, lid = 0, smile = 0;
    float spacing = 0, depth = 0, tilt = 0, arch = 0, bridge = 0, cheekY = 0, lipY = 0;
    float fold = 0, bow = 0, eyeBias = 0, browBias = 0, bend = 0, cornerBias = 0, jawBias = 0;
    Form() = default;
    Form(const Body &b, uint32_t h, float old) : eye(b.e[B_HEAD]), who(h), scaleY(b.fem ? 1.14f : 1.f) {
      Rng r(h ^ 0x5bd1e995u);
      auto pick = [&](float m) { return clampf((r.r(-1, 1) + r.r(-1, 1)) * .75f, -1, 1) * m; };
      wide = pick(.068f), jaw = pick(b.fem ? .075f : .103f), length = pick(.069f), chin = pick(.0048f);
      jaw = clampf(jaw, -.116f - wide, .136f - wide);  // the two widths add up near the angle of the jaw
      nose = pick(.0058f), wing = pick(.22f), cheek = pick(.0039f), brow = pick(b.fem ? .0022f : .0034f);
      lips = pick(.00195f), mouth = pick(.133f), tip_ = pick(.0033f);
      hollow = pick(.0027f) + old * .0016f, sag = old * r.r(.002f, .005f), lid = r.r(.025f, .125f) + old * .035f;
      smile = r.r(.0006f, .00325f) - old * .0009f;
      spacing = pick(.0019f), depth = pick(.0023f) - old * .0007f, tilt = pick(.058f), arch = pick(.0018f);
      bridge = pick(.0023f), cheekY = pick(.006f), lipY = pick(.00185f);
      eyeBias = pick(.00065f), browBias = pick(.001f), bend = pick(.0016f), cornerBias = pick(.0009f), jawBias = pick(.0022f);
      fold = r.r(.00028f, .00086f) + old * .00048f, bow = r.r(.0003f, .0011f);
    }
    static float hump(float x, float w) { x = 1 - x * x / (w * w); return x > 0 ? x * x : 0; }
    vec3 at(vec3 p) const {
      const vec3 q = p - eye;
      if (q.y < -.16f || q.y > .10f) return p;
      // The mouth sits about 62 mm below the eyes on the shorter heads and 71 mm on the others.
      const float y = q.y * scaleY, z = fabsf(q.z), s = q.z < 0 ? -1.f : 1.f;
      const float in = smooth(-.16f, -.105f, y), low = smooth(-.032f, -.092f, y) * in;
      p.z += q.z * (wide * in * smooth(.10f, .035f, q.y) + jaw * low * smooth(.015f, .055f, z));
      // The cheeks lie nearly level with the eyes in profile. Fade back towards the ears.
      const float front = smooth(-.056f, .005f, q.x);
      if (!front || q.y >= .042f) return p;
      p.y += (q.y + .006f) * smooth(-.006f, -.024f, q.y) * length * in * front;
      p.z += jawBias * low * front;
      if (q.y > -.042f) {
        // Move the entire socket with the eye. Keep the globe round as the temples widen.
        const float orbit = smooth(.003f, .018f, z) * smooth(.066f, .045f, z) * smooth(.042f, .009f, fabsf(q.y)) * front;
        const float side = z - .031f;
        p.z += s * orbit * (spacing - wide * side);
        p.y += orbit * (eyeBias * s + tilt * side);
        p.x += orbit * depth;
        const float browBone = hump(z - .030f, .037f) * hump(q.y - .018f, .015f) * front;
        p.x += browBone * brow;
        p.y += browBone * (arch * hump(z - .038f, .023f) + browBias * q.z / .032f);
      }
      if (y >= .007f) return p;
      if (z < .034f && y > -.074f) {
        const float ridge = hump(z, .025f) * hump(y + .038f, .036f) * front;
        p.x += ridge * nose + hump(z, .020f) * hump(y + .017f, .024f) * front * bridge;
        p.z += ridge * bend + q.z * wing * hump(z, .034f) * hump(y + .046f, .022f) * front;
        p.y += hump(z, .027f) * hump(y + .043f, .026f) * front * tip_;
      }
      // A high cheekbone still ends below the lower lid, even at full blink.
      const float c = hump(z - .044f, .034f) * hump(y + .034f - cheekY, .025f - cheekY) * front;
      p.z += s * c * cheek, p.x += c * cheek * .72f;
      if (y >= -.032f) return p;
      const float chinPad = hump(z, .045f) * smooth(-.073f, -.112f, y) * in * front;
      p.x += chinPad * chin, p.y -= chinPad * chin * .32f;
      // The soft fold from the wing of the nose rolls into the top of the cheek beside the mouth.
      const float crease = z - (.017f + .015f * smooth(-.036f, -.078f, y));
      p.x += (hump(crease - .010f, .016f) * .55f - hump(crease, .009f)) * hump(y + .058f, .024f) * front * fold;
      const float m = hump(y + .071f, .033f) * front;
      p.x += m * hump(z, .033f) * (lips - .0018f * smooth(.028f, .044f, q.x));
      p.z += q.z * m * mouth * hump(z, .062f);
      // The two peaks of the upper lip frame a shallow groove below the nose.
      p.x -= hump(z, .006f) * hump(y + .060f, .011f) * front * bow;
      p.y += hump(y + .065f, .013f) * (hump(z - .006f, .006f) - hump(z, .005f) * .46f) * front * bow;
      p.y += m * hump(z, .050f) * lipY;
      const float corner = hump(z - .027f, .022f) * hump(y + .071f, .027f) * front;
      p.y += corner * (smile + s * cornerBias), p.x -= corner * smile * .35f;
      p.z -= s * hump(z - .052f, .030f) * hump(y + .064f, .032f) * front * hollow;
      const float jowl = hump(z - .044f, .030f) * hump(y + .092f, .032f) * front * in;
      p.y -= jowl * sag, p.z += s * jowl * sag * .5f;
      return p;
    }
  };
  // The head of one person at rest, with the light falling on his own features. Worked out once, then only bent. shortcut: the 64 parts of heads used last, more when
  // that many people stand within a few steps.
  struct Own {
    uint32_t who = 0, used = 0;
    const Part *part = nullptr;
    std::vector<vec3> p, n;
  };
  static bool isHead(int slot) { return slot == BS_SKIN || slot == BS_HAIR || slot == BS_EYE || slot == BS_BROW || slot == BS_LASH; }
  // people.py packs teeth and tongue in the shoe material. The head bone distinguishes them from footwear.
  static bool isMouth(const BVtx &v) { return v.slot == BS_SHOE && v.b[0] == B_HEAD; }
  static const Own &own(const Part &part, const Form &f) {
    static Own all[64];
    static uint32_t clock = 0;
    Own *o = all;
    for (Own &q : all) {
      if (q.part == &part && q.who == f.who) return q.used = ++clock, q;
      if (q.used < o->used) o = &q;
    }
    o->who = f.who, o->part = &part, o->used = ++clock, o->p.resize(part.v.size()), o->n.resize(part.v.size());
    for (size_t i = 0; i < part.v.size(); i++) {
      const BVtx &v = part.v[i];
      const vec3 p = rest(v), n = vec3{(float)v.n[0], (float)v.n[1], (float)v.n[2]} / 127.f;
      o->p[i] = p, o->n[i] = n;
      if (p.y < f.eye.y - .16f || p.y > f.eye.y + .10f || (!isHead(v.slot) && !isMouth(v))) continue;
      const vec3 q = o->p[i] = f.at(p);
      if (v.slot == BS_EYE || dot(n, n) < .25f) continue;
      const vec3 a = norm(cross(n, fabsf(n.y) < .8f ? vec3{0, 1, 0} : vec3{1, 0, 0})), b = cross(n, a);
      const vec3 t = cross(f.at(p + a * .0006f) - q, f.at(p + b * .0006f) - q);
      if (dot(t, n) > 0) o->n[i] = norm(t);
    }
    return *o;
  }
  // Bends one part and writes it into a mesh. pal: what each slot is painted with; the picture goes into the parameter, the slot where the glow is otherwise.
  static void skin(Mesh &m, const Part &p, const Aff *M, const Finish *pal, float puff = 0, const Face *face = nullptr, vec3 sway = {0, 0, 0}, float crown = 0, uint8_t beard = 0, const Gather *gather = nullptr, const Form *form = nullptr, int cloth = 0, const Body *eyes = nullptr) {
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
    const Own *his = form ? &own(p, *form) : nullptr;
    const bool looking = eyes && face && (face->lift || face->glance || face->focus > 0);
    Rot gaze[2];
    if (looking) {
      const vec3 freeDir = norm({eyes->eyeRadius, face->lift, face->glance});
      gaze[0] = gaze[1] = arc({1, 0, 0}, freeDir);
      if (face->focus > 0) {
        vec3 centre = form ? form->at(eyes->eyePivot) : eyes->eyePivot;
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
          for (int i = 0; i < 2; i++) {
            const vec3 aim = norm(local + vec3{0, 0, i ? half : -half});
            gaze[i] = arc({1, 0, 0}, norm(lerp(freeDir, aim, weight)));
          }
        }
      }
    }
    for (const BVtx &v : p.v) {
      const size_t at = &v - p.v.data();
      const f4 *b = c[v.b[0]];
      f4 X = b[0] * v.w[0], Y = b[1] * v.w[0], Z = b[2] * v.w[0], T = b[3] * v.w[0];
      for (int k = 1; k < 4 && v.w[k]; k++) b = c[v.b[k]], X += b[0] * v.w[k], Y += b[1] * v.w[k], Z += b[2] * v.w[k], T += b[3] * v.w[k];
      const float K = 1 / 20000.f;
      vec3 localN = his ? his->n[at] : vec3{(float)v.n[0], (float)v.n[1], (float)v.n[2]};
      vec3 pos = his ? his->p[at] : vec3{v.p[0]*K,v.p[1]*K,v.p[2]*K};
      if (looking && v.slot == BS_EYE) {
        // Rotate inside the socket before applying the same head shape as the eyelids.
        vec3 pivot = eyes->eyePivot;
        if (v.p[2] < 0) pivot.z = -pivot.z;
        const Rot &turnEye = gaze[v.p[2] < 0];
        pos = pivot + turnEye * (rest(v) - pivot);
        if (form) pos = form->at(pos);
        localN = turnEye * localN;
      }
      if (face) pos += moved[at];
      const f4 n = X * localN.x + Y * localN.y + Z * localN.z;
      const vec3 nn = norm(vec3{n.x, n.y, n.z});
      f4 q=X*pos.x+Y*pos.y+Z*pos.z+T;
      if (crown > 0 && pos.y < crown) {
        const float w = sat((crown - pos.y) / .30f);  // the lower, the freer it hangs
        q += f4{sway.x, sway.y, sway.z, 0} * (w * sqrtf(w));
      }
      const uint8_t *s = paint[v.slot];
      const float o = v.slot == BS_TOP ? puff : v.slot == BS_HAIR ? .0018f : 0;  // hair hugs the scalp without floating over the forehead
      *d++ = {{q.x + nn.x * o, q.y + nn.y * o, q.z + nn.z * o}, nn, {v.uv[0] / 65535.f, v.uv[1] / 65535.f}, {s[0], s[1], s[2], (uint8_t)(255 - (v.slot == BS_SKIN ? std::max(v.pad, beard) : v.pad))}, {s[3], s[4], (uint8_t)(v.slot == BS_TOP ? v.slot | cloth << 5 : v.slot), v.layer}};
      if (gather && Gather::fabric(v.slot)) gather->at(v, d[-1], M, face != nullptr);
      if (cloth == 1 && v.slot == BS_TOP) {
        // Lay the stripes across the assembled jersey at rest, before the shoulder
        // bends. The two sleeve axes follow the upper and lower arm in the bind pose.
        // Shared positions then agree even on the opposite sides of a UV seam.
        const vec3 r = rest(v);
        const float side = fabsf(r.z);
        const float upper = .17f + .76f * (.46f - r.y) + .65f * (side - .17f);
        const float lower = .408f + .50f * (.275f - r.y) + .49f * (side - .34f) + .70f * (r.x - .02f);
        const float sleeve = lerp(upper, lower, smooth(.29f, .44f, side + r.x * .42f));
        d[-1].m[1] = MB::b8(lerp(.63f - r.y, sleeve, smooth(.135f, .242f, side)) / .77f);
      }
    }
    size_t k = m.i.size();
    m.i.resize(k + p.i.size());
    for (uint16_t i : p.i) m.i[k++] = base + i;
  }
  // Where a point of the vest lies on a triangle of the shirt. Cut once for each shirt, afterwards it only moves along.
  struct Sewn {
    uint16_t i[3];
    vec3 w;
    Vtx v;
  };
  struct Vest {
    std::vector<Sewn> at;
    std::vector<uint32_t> i;
  };
  // A safety vest, cut out of the shirt at rest: what lies on the trunk, a finger's breadth off it, with armholes, a neck, a hem and bands that reflect.
  Vest sew(const Body &b, const Part &p) const {
    struct P {
      vec3 r, w;  // at rest, and its share of the three corners
      float arm;  // how much of it moves with the arm
    };
    Vest m;
    const vec3 eye = b.e[B_HEAD];
    std::vector<uint8_t> trunk(p.v.size());
    std::vector<float> sleeve(p.v.size());
    for (size_t i = 0; i < p.v.size(); i++) {
      float arm = 0;
      for (int k = 0; k < 4; k++) arm += p.v[i].b[k] >= B_ARM ? p.v[i].w[k] : 0;
      sleeve[i] = arm, trunk[i] = p.v[i].slot != BS_SKIN && p.v[i].slot != BS_HAIR && p.v[i].slot != BS_EYE;
    }
    auto cutBy = [](std::vector<P> &q, auto &&f) {  // keeps where f > 0
      std::vector<P> o;
      for (size_t i = 0; i < q.size(); i++) {
        const P &a = q[i], &c = q[(i + 1) % q.size()];
        const float x = f(a), y = f(c);
        if (x > 0) o.push_back(a);
        if (x > 0 != y > 0) {
          const float t = x / (x - y);
          o.push_back({lerp(a.r, c.r, t), lerp(a.w, c.w, t), lerp(a.arm, c.arm, t)});
        }
      }
      q = o;
    };
    auto cut = [&](std::vector<P> &q, auto &&f) { cutBy(q, [&](const P &a) { return f(a.r); }); };
    static const float Y[] = {-.66f, -.52f, -.47f, -.40f, -.35f, -.08f};  // below the eyes: hem, band, band, neck
    std::vector<P> q;
    for (size_t t = 0; t + 2 < p.i.size(); t += 3) {
      if (!trunk[p.i[t]] || !trunk[p.i[t + 1]] || !trunk[p.i[t + 2]]) continue;
      for (int s = 0; s < 5; s++)
        for (int e = 0; e < 3; e++) {  // the middle, the straps with their bands, the sides
          q.clear();
          for (int k = 0; k < 3; k++) q.push_back({rest(p.v[p.i[t + k]]) - eye, {k == 0 ? 1.f : 0.f, k == 1 ? 1.f : 0.f, k == 2 ? 1.f : 0.f}, sleeve[p.i[t + k]]});
          cutBy(q, [](const P &a) { return 140 - a.arm; });
          cut(q, [](vec3 r) { return sqrtf((r.x + .085f) * (r.x + .085f) + r.z * r.z) - .108f * smooth(-.26f, -.20f, r.y); });  // it lies beside the collar, not over it
          cut(q, [&](vec3 r) { return r.y - Y[s]; });
          cut(q, [&](vec3 r) { return Y[s + 1] - r.y; });
          cut(q, [&](vec3 r) { return e == 0 ? .075f - fabsf(r.z) : fabsf(r.z) - (e == 1 ? .075f : .12f); });
          if (e == 1) cut(q, [&](vec3 r) { return .12f - fabsf(r.z); });
          cut(q, [&](vec3 r) { return .165f + .10f * sat((-.32f - r.y) / .10f) - fabsf(r.z); });                  // armholes
          cut(q, [&](vec3 r) { return -.12f - .21f * sat(1 - fabsf(r.z) / .085f) * (r.x > -.05f ? 1.f : .25f) - r.y; });  // the neck, deep in front
          if (q.size() < 3) continue;
          const bool shine = s == 1 || s == 3 || e == 1, zip = s != 1 && s != 3 && e == 0;
          const vec3 col = shine ? vec3{.52f, .54f, .53f} : vec3{.74f, .20f, .025f};
          const uint32_t at = (uint32_t)m.at.size();
          for (const P &v : q) {
            const float dark = zip && v.r.x > 0 && fabsf(v.r.z) < .006f ? .3f : 1;
            m.at.push_back({{p.i[t], p.i[t + 1], p.i[t + 2]}, v.w, {{}, {}, {v.r.z * 2, v.r.y * 2}, {MB::b8(col.x * dark), MB::b8(col.y * dark), MB::b8(col.z * dark), 255}, {M_CLOTH, MB::b8(shine ? .35f : .8f), 0, 0}}});
          }
          for (uint32_t k = 1; k + 1 < q.size(); k++) m.i.push_back(at), m.i.push_back(at + k), m.i.push_back(at + k + 1);
        }
    }
    return m;
  }
  void vest(Mesh &m, const Body &b, const Part &p, uint32_t base) const {
    static std::map<const Part *, Vest> cut;  // the shirts are loaded once and stay where they are
    auto it = cut.find(&p);
    if (it == cut.end()) it = cut.emplace(&p, sew(b, p)).first;
    const uint32_t at = (uint32_t)m.v.size();
    for (const Sewn &q : it->second.at) {
      const Vtx &a = m.v[base + q.i[0]], &c = m.v[base + q.i[1]], &d = m.v[base + q.i[2]];
      Vtx v = q.v;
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
    pal[BS_HAIR] = S(L.hero ? L.hair : lerp(L.hair, vec3{1.05f, 1, .93f} * grey, .42f) * std::min(1.f, lerp(.42f, .20f, sat((std::max(L.hair.x, std::max(L.hair.y, L.hair.z)) - std::min(L.hair.x, std::min(L.hair.y, L.hair.z))) * 9)) / std::max(grey, .01f)), M_CLOTH, .6f);
    pal[BS_FIXED] = S(plain, M_CLOTH, .7f);
    pal[BS_EYE] = S(plain, M_PLAIN, L.hero ? .16f : .12f);  // .16: brown eyes, whatever the picture says
    pal[BS_BROW] = S(L.hair * std::min(1.25f, .075f / std::max(dot(L.hair, {.3f, .6f, .1f}), .01f)) * 1.35f * vec3{.88f, 1, 1.08f} + vec3{.020f, .017f, .014f}, M_CLOTH, .8f);  // grey hair, darker brows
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
    const float r = bit == SEV_WAIST ? .125f : bit == SEV_HEAD ? .058f : bit < SEV_LEG_L ? .043f : .058f;
    const vec3 a = norm(cross(out, fabsf(out.y) < .8f ? vec3{0, 1, 0} : vec3{1, 0, 0})), b = cross(out, a);
    Rng q{77u + bit * 5u + far_};
    const int N = 18;
    vec3 ring[4][N];
    for (int e = 0; e < 4; e++)
      for (int k = 0; k < N; k++) {
        const float t = TAU * k / N, w = r * (e == 0 ? .92f : e == 1 ? q.r(.84f, 1.02f) : e == 2 ? q.r(.50f, .72f) : .24f);
        ring[e][k] = o + (a * cosf(t) + b * sinf(t)) * w + out * (r * (e == 0 ? -.75f : e == 1 ? q.r(-.10f, .16f) : e == 2 ? q.r(-.28f, .20f) : q.r(-.30f, -.12f)));
      }
    const vec3 deep{.17f, .008f, .008f}, raw{.42f, .040f, .032f};
    auto one = [&](vec3 p, vec3 c, vec3 d) {
      const vec3 n = norm(cross(c - p, d - p));
      const uint32_t i = mb.vert(p, n, {p.x, p.z});
      mb.vert(c, n, {c.x, c.z}), mb.vert(d, n, {d.x, d.z}), mb.tri(i, i + 1, i + 2);
    };
    auto face = [&](vec3 p, vec3 c, vec3 d) {
      if (dot(cross(c - p, d - p), out) < 0) std::swap(c, d);
      one(p, c, d);
    };
    for (int e = 0; e < 3; e++)
      for (int k = 0; k < N; k++) {
        const int n = (k + 1) % N;
        mb.st = S(lerp(deep, raw, q.f() * (e == 1 ? 1.f : .6f)), M_PLAIN, q.r(.34f, .55f));
        face(ring[e][k], ring[e + 1][k], ring[e][n]), face(ring[e][n], ring[e + 1][k], ring[e + 1][n]);
      }
    for (int k = 0; k < N; k++) mb.st = S(deep, M_PLAIN, .4f), face(ring[3][k], ring[3][(k + 1) % N], o - out * (r * .35f));
    const int shreds = bit == SEV_WAIST ? 11 : 6;
    for (int k = 0; k < shreds; k++) {  // strands and flaps, thin and long
      const float t = q.r(0, TAU), L = r * q.r(.35f, bit == SEV_WAIST ? .7f : .75f), w = r * q.r(.05f, .13f);
      const vec3 d = a * cosf(t) + b * sinf(t), side = cross(out, d), p = o + d * (r * q.r(.35f, .95f)), e = p + (out + d * q.r(-.2f, .5f) + side * q.r(-.5f, .5f)) * L - vec3{0, L * .3f, 0};
      mb.st = S(lerp(deep, raw, q.f()), M_PLAIN, .4f);
      one(p - side * w, p + side * w, e), one(e, p + side * w, p - side * w);
    }
    mb.st = S(vec3{.46f, .30f, .21f}, M_PLAIN, .42f);  // the bone, broken off slantwise and stained
    const bool two = bit < SEV_LEG_L && bit != SEV_HEAD;
    const float w = bit == SEV_WAIST ? .021f : bit == SEV_HEAD ? .017f : two ? .0085f : .0165f;
    for (int k = 0; k < (two ? 2 : 1); k++) {
      const vec3 c = o + a * (two ? (k ? .014f : -.014f) : 0.f);
      mb.cyl(c - out * (r * .4f), c + (out + a * .12f) * (r * (two ? .42f : .24f) * (k ? .6f : 1.f)), w, w * .8f, 9);
    }
  }
  bool draw(MB &mb, const Skel &s, const Look &L, vec3 top, int lod, Face expression) {
    if (body.empty()) return false;
    const uint32_t h = hash(L);
    const Body &b = body[pick(L, h)];
    Aff M[B_N];
    pose(b, s, L, M);
    headX = frame(M[B_HEAD].r.x, M[B_HEAD].r.y, M[B_HEAD].r.z, M[B_HEAD] * b.e[B_HEAD]), headOf = (int)(&b - body.data());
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
    const Part *su = find(b.suit, suitOf(L, h), lod), *ha = find(b.hair, hairOf(L, h), lod);
    const bool near = !lod && len(s.j[J_HEAD] - eye) < (L.hero ? 7.f : 3.5f);
    if (near)
      for (const Piece &q : b.hair)
        if (q.id == hairOf(L, h) && !q.fine.i.empty()) ha = &q.fine;
    const float sh = dot(L.shoe, {.33f, .33f, .33f});
    const uint32_t at = (uint32_t)mb.out->v.size();
    const Part &worn = su ? *su : b.suit[0].lod[lod];
    const Face *face=lod==0 ? &expression : nullptr;
    const Gather gather(b, M);
    const float hi_ = std::max({L.hair.x, L.hair.y, L.hair.z}), old = hi_ > .12f && hi_ - std::min({L.hair.x, L.hair.y, L.hair.z}) < hi_ * .2f;  // grey hair
    const Form mine(b, h, old), *form = L.body < 0 && lod < 2 ? &mine : nullptr;  // who was given a body keeps its face
    if (!expression.w[MO_DEAD]) expression.w[MO_BLINK] = std::max(expression.w[MO_BLINK], form ? mine.lid : .13f);  // nobody at ease holds his eyes wide open
    // Six shades of each style, fitted into the skin's existing beard byte.
    const int style = L.fem ? 0 : L.beard == 2 ? 19 : L.beard == 1 ? 5 : L.beard == 3 ? 12 : 0;
    const int shade = old ? 4 + (hi_ > .38f) : (int)clampf((pal[BS_HAIR].col.x - .055f) * 11.f, 0.f, 3.f);
    const uint8_t beardCode = style ? style + shade : 0;
    skin(*mb.out, worn, M, pal, L.topT == 5 ? .014f : 0, face, {0, 0, 0}, 0, beardCode, lod < 2 ? &gather : nullptr, form, clothOf(L, suitOf(L, h), h), &b);  // the shader grows it on the jaw
    if (L.wear & WR_VEST && lod < 2 && !only) vest(*mb.out, b, worn, at);
    if (who >= 0 && (holes || !shots.empty())) bleed(*mb.out, worn, at, lod < 2);
    if (only ? only >= SEV_LEG_L : !(sev & SEV_WAIST) && (sev & (SEV_LEG_L | SEV_LEG_R)) != (SEV_LEG_L | SEV_LEG_R))
      skin(*mb.out, b.shoe[L.shoeT ? (L.shoe.x > L.shoe.z * 1.4f ? 0 : 1) : sh < .3f ? 1 : L.shoe.z > L.shoe.x * 1.2f ? 3 : 2].lod[lod], M, pal);
    const bool head = only ? only == SEV_HEAD : !(sev & SEV_HEAD);
    if (ha && head)
      skin(*mb.out, *ha, M, pal, 0, nullptr, lod < 2 ? tress(s.j[J_HEAD], norm(flat(s.j[J_LOOK] - s.j[J_HEAD]))) : vec3{0, 0, 0}, lod < 2 && L.fem ? b.e[B_HEAD].y + .05f : 0, 0, nullptr, form);
    if (!lod && head) skin(*mb.out, near ? b.hairs : b.brow, M, pal, 0, face, {0, 0, 0}, 0, 0, nullptr, form);
    pal[BS_HAIR].col = pal[BS_HAIR].col * 1.02f + vec3{.024f, .021f, .017f};  // a beard is a shade lighter than the hair of the head
    if (near && head && !L.fem && L.body < 0 && (L.beard == 1 || L.beard == 2)) {
      const Part &beard = b.beard[L.beard == 1];
      const size_t start = mb.out->v.size();
      skin(*mb.out, beard, M, pal, 0, nullptr, {0, 0, 0}, 0, 0, nullptr, form);
      const float fade = smooth(.65f, 1.f, len(s.j[J_HEAD] - eye) / (L.hero ? 7.f : 3.5f));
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
