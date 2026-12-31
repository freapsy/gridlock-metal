// ============================================================================
//  2. RENDERER
//     One vertex format, one "uber" material shader with procedural surfaces.
//     Frame: sun shadow cascades -> mirrored scene (puddles, water) -> HDR MSAA
//     scene -> ambient occlusion, bloom, sun shafts -> grade (or VHS look).
// ============================================================================

enum Mat : uint8_t {
  M_PLAIN,
  M_BRICK,
  M_ASPHALT,
  M_SIDEWALK,
  M_WINDOW,
  M_SHOPWIN,
  M_SIGN,
  M_METAL,
  M_WOOD,
  M_PLY,
  M_WATER,
  M_CLOTH,
  M_LEAF,
  M_FENCE,
  M_STONE,
  M_PAVER,
  M_GLOW,
  M_CARPAINT,
  M_SKIN,
  M_PAINT,
  M_ROOF,
  M_CORRUGATE,
  M_PANE,
  M_RUBBER,
  M_GRIP,
  M_GRASS,
  M_ROCK,
  M_RIVER,
  M_CURTAIN,
  M_FACADE,
  M_SCREEN,
  M_PERSON,
  M_HAIR  // the pictures of people: parameter = layer, glow = BodySlot. The rest: see the renderer notes: M_FACADE and M_CURTAIN draw a whole wall of windows on one quad, M_SCREEN is a moving video billboard
};

static const int LX = 7, LY = 3, LZ = 4, LN = LX * LY * LZ;  // soft-body lattice: nodes along the length, height and width of a vehicle

struct Vtx {
  vec3 p, n;
  vec2 uv;
  uint8_t c[4];
  uint8_t m[4];
};  // m = material, roughness, emissive, parameter
struct Finish {
  vec3 col{.8f, .8f, .8f};
  Mat mat = M_PLAIN;
  float rough = .7f, emis = 0, param = 0;
};
struct Mesh {
  std::vector<Vtx> v;
  std::vector<uint32_t> i;
  // Dynamic batches known to have one shader family. Index offsets
  // are in corners and refer to this mesh until the next clear().
  struct Span { size_t begin, end; };
  std::vector<Span> uniformParts;
  std::vector<uint32_t> actorSun;
  size_t actorCorners=0;
  void clear() {
    uniformParts.clear(); actorSun.clear(); actorCorners=0;
    v.clear();
    i.clear();
  }
};
struct Ring {
  vec3 c, a, b;
  vec3 col;
  Mat mat = M_CLOTH;
  float rough = .85f;
};  // ellipse cross-section used by lofts

static Finish S(vec3 c, Mat m = M_PLAIN, float r = .7f, float e = 0, float p = 0) {
  Finish s;
  s.col = c;
  s.mat = m;
  s.rough = r;
  s.emis = e;
  s.param = p;
  return s;
}
static Finish S(unsigned h, Mat m = M_PLAIN, float r = .7f, float e = 0, float p = 0) { return S(rgb(h), m, r, e, p); }

struct RoomRec {  // what a room is furnished with, for rooms.h
  struct Glow {
    vec3 p, h, col;
    float power;
  };
  std::vector<std::pair<vec3, vec3>> boxes;
  std::vector<Glow> glows;
};
struct MB {  // mesh builder: writes into a Mesh through a transform
  Mesh *out;
  RoomRec *rec = nullptr;  // shortcut: boxes stay upright and square to the axes. A turned room needs its corners turned first
  mat4 X;
  Finish st;
  bool shadowOnly = false;  // never publish separate visible instances for a shadow caster
  explicit MB(Mesh *m) : out(m) {}
  static uint8_t b8(float f) { return (uint8_t)(sat(f) * 255.f + .5f); }
  uint32_t vert(vec3 p, vec3 n, vec2 uv) {
    Vtx v;
    v.p = xform(X, p);
    v.n = norm(xdir(X, n));
    v.uv = uv;
    v.c[0] = b8(st.col.x);
    v.c[1] = b8(st.col.y);
    v.c[2] = b8(st.col.z);
    v.c[3] = 255;
    v.m[0] = st.mat;
    v.m[1] = b8(st.rough);
    v.m[2] = b8(st.emis);
    v.m[3] = b8(st.param);
    out->v.push_back(v);
    return (uint32_t)out->v.size() - 1;
  }
  void tri(uint32_t a, uint32_t b, uint32_t c) {
    out->i.push_back(a);
    out->i.push_back(b);
    out->i.push_back(c);
  }
  // The same strip of quads joins each pair of neighbouring rings.
  void grid(uint32_t base, int rows, int seg) {
    if (rows <= 0 || seg <= 0) return;
    auto &indices = out->i;
    const size_t start = indices.size();
    indices.resize(start + (size_t)rows * seg * 6);
    uint32_t *p = indices.data() + start;
    for (int j = 0; j < rows; j++)
      for (int i = 0; i < seg; i++) {
        const uint32_t k = base + j * (seg + 1) + i;
        *p++ = k; *p++ = k + seg + 1; *p++ = k + seg + 2;
        *p++ = k; *p++ = k + seg + 2; *p++ = k + 1;
      }
  }
  // Counter-clockwise quad seen from outside. UVs default to metres measured along the edges.
  void quad(vec3 a, vec3 b, vec3 c, vec3 d) {
    vec3 n = norm(cross(b - a, c - a)), t, w;
    if (fabsf(n.y) > .75f) {
      t = norm(vec3{1, 0, 0} - n * n.x);
      w = cross(t, n);
    } else {
      t = norm(cross(vec3{0, 1, 0}, n));
      w = cross(n, t);
    }
    auto uv = [&](vec3 p) { return vec2{dot(p, t), dot(p, w)}; };
    uint32_t i = vert(a, n, uv(a));
    vert(b, n, uv(b));
    vert(c, n, uv(c));
    vert(d, n, uv(d));
    tri(i, i + 1, i + 2);
    tri(i, i + 2, i + 3);
  }
  void quadUV(vec3 a, vec3 b, vec3 c, vec3 d, vec4 r) {  // r = u0 v0 u1 v1, a is bottom-left
    vec3 n = norm(cross(b - a, c - a));
    uint32_t i = vert(a, n, {r.x, r.y});
    vert(b, n, {r.z, r.y});
    vert(c, n, {r.z, r.w});
    vert(d, n, {r.x, r.w});
    if (st.mat==M_SHOPWIN) {  // city shop quads share the avenue frame encoding
      const float width=len(b-a), height=len(d-a);
      for (int j=0;j<4;j++) {
        Vtx &v=out->v[i+j];
        v.c[0]=j==1 || j==2 ? 255 : 0;
        v.c[1]=j>=2 ? 255 : 0;
        v.c[2]=b8(width/15.3f);
        v.m[2]=b8(height/5.1f);
        v.m[3]=254;
      }
    }
    tri(i, i + 1, i + 2);
    tri(i, i + 2, i + 3);
  }
  void note(vec3 c, vec3 h) {
    if (!rec) return;
    const vec3 p = xform(X, c);
    h = {fabsf(X.m[0]) * h.x + fabsf(X.m[8]) * h.z, h.y, fabsf(X.m[2]) * h.x + fabsf(X.m[10]) * h.z};  // turned by quarters
    if (st.mat != M_GLOW)
      rec->boxes.push_back({p - h, p + h});
    else if (st.emis >= .25f)
      rec->glows.push_back({p, h, st.col, st.emis});
  }
  void box(vec3 c, vec3 h, int skip = 0) {  // skip bits: 1=-x 2=+x 4=-y 8=+y 16=-z 32=+z
    note(c, h);
    vec3 a = c - h, b = c + h;
    if (!(skip & 32)) quad({a.x, a.y, b.z}, {b.x, a.y, b.z}, {b.x, b.y, b.z}, {a.x, b.y, b.z});
    if (!(skip & 16)) quad({b.x, a.y, a.z}, {a.x, a.y, a.z}, {a.x, b.y, a.z}, {b.x, b.y, a.z});
    if (!(skip & 2)) quad({b.x, a.y, b.z}, {b.x, a.y, a.z}, {b.x, b.y, a.z}, {b.x, b.y, b.z});
    if (!(skip & 1)) quad({a.x, a.y, a.z}, {a.x, a.y, b.z}, {a.x, b.y, b.z}, {a.x, b.y, a.z});
    if (!(skip & 8)) quad({a.x, b.y, b.z}, {b.x, b.y, b.z}, {b.x, b.y, a.z}, {a.x, b.y, a.z});
    if (!(skip & 4)) quad({a.x, a.y, a.z}, {b.x, a.y, a.z}, {b.x, a.y, b.z}, {a.x, a.y, b.z});
  }
  void bbox(vec3 lo, vec3 hi, int skip = 0) { box((lo + hi) * .5f, (hi - lo) * .5f, skip); }
  void roundBox(vec3 c, vec3 h, float r) {  // box with chamfered edges; catches highlights
    note(c, h);
    r = std::min(r, std::min(h.x, std::min(h.y, h.z)) * .98f);
    vec3 q = h - vec3{r, r, r};
    for (int ax = 0; ax < 3; ax++)
      for (int s = -1; s <= 1; s += 2) {
        vec3 n{ax == 0 ? (float)s : 0, ax == 1 ? (float)s : 0, ax == 2 ? (float)s : 0};
        vec3 u = ax == 0 ? vec3{0, 1, 0} : ax == 1 ? vec3{0, 0, 1} : vec3{1, 0, 0}, w = cross(n, u);
        vec3 o = c + n * (ax == 0 ? h.x : ax == 1 ? h.y : h.z), U = u * fabsf(dot(u, q)), W = w * fabsf(dot(w, q));
        quad(o - U - W, o + U - W, o + U + W, o - U + W);
      }
    for (int e = 0; e < 12; e++) {
      int ax = e / 4, a1 = (ax + 1) % 3, a2 = (ax + 2) % 3;
      float s1 = e & 1 ? 1 : -1, s2 = e & 2 ? 1 : -1;
      auto v = [&](int k, float f) { return vec3{k == 0 ? f : 0, k == 1 ? f : 0, k == 2 ? f : 0}; };
      auto g = [&](vec3 t, int k) { return k == 0 ? t.x : k == 1 ? t.y : t.z; };
      vec3 L = v(ax, g(q, ax)), A = c + v(a1, s1 * g(h, a1)) + v(a2, s2 * g(q, a2)), B = c + v(a1, s1 * g(q, a1)) + v(a2, s2 * g(h, a2));
      vec3 n = v(a1, s1) + v(a2, s2);
      if (dot(cross(L * 2.f, B - A), n) > 0)
        quad(A - L, A + L, B + L, B - L);
      else
        quad(A + L, A - L, B - L, B + L);
    }
    for (int k = 0; k < 8; k++) {
      float sx = k & 1 ? 1 : -1, sy = k & 2 ? 1 : -1, sz = k & 4 ? 1 : -1;
      vec3 A = c + vec3{sx * h.x, sy * q.y, sz * q.z}, B = c + vec3{sx * q.x, sy * h.y, sz * q.z}, C = c + vec3{sx * q.x, sy * q.y, sz * h.z},
           n = norm(vec3{sx, sy, sz});
      // Each corner is an equilateral triangle. A single UV for all three points gives anisotropic filters a zero-area footprint.
      float u = r * sqrtf(.5f);
      uint32_t i = vert(A, n, {0, 0});
      vert(B, n, {2 * u, 0});
      vert(C, n, {u, u * sqrtf(3.f)});
      tri(i, i + 1, i + 2);
    }
  }
  // Share the unit circles between limbs. Keep the last sample separate for seams.
  static vec2 circle(int seg, int i) {
    struct Circles {
      vec2 pt[33][33];
      Circles() {
        for (int n = 1; n <= 32; n++)
          for (int j = 0; j <= n; j++) {
            const float t = TAU * j / n;
            pt[n][j] = {cosf(t), sinf(t)};
          }
      }
    };
    static const Circles rings;
    if (seg > 0 && seg <= 32) return rings.pt[seg][i];
    const float t = TAU * i / seg;
    return {cosf(t), sinf(t)};
  }
  void cyl(vec3 a, vec3 b, float r0, float r1, int seg = 12, bool caps = true) {
    vec3 d = norm(b - a), u = fabsf(d.y) < .9f ? norm(cross(d, vec3{0, 1, 0})) : norm(cross(d, vec3{1, 0, 0})), w = cross(d, u);
    float L = len(b - a), sl = L > 1e-5f ? (r0 - r1) / L : 0;
    uint32_t base = 0;
    for (int i = 0; i <= seg; i++) {
      float t = TAU * i / seg;
      vec2 cs = circle(seg, i);
      vec3 n = u * cs.x + w * cs.y;
      uint32_t k = vert(a + n * r0, n + d * sl, {t * r0, 0});
      vert(b + n * r1, n + d * sl, {t * r0, L});
      if (!i) base = k;
    }
    for (int i = 0; i < seg; i++) {
      uint32_t k = base + i * 2;
      tri(k, k + 2, k + 3);
      tri(k, k + 3, k + 1);
    }
    if (caps)
      for (int e = 0; e < 2; e++) {
        vec3 c = e ? b : a, n = e ? d : -d;
        float r = e ? r1 : r0;
        if (r < 1e-4f) continue;
        uint32_t m = vert(c, n, {0, 0});
        for (int i = 0; i <= seg; i++) {
          vec2 cs = circle(seg, i);
          vec3 q = u * cs.x + w * cs.y;
          vert(c + q * r, n, {cs.x * r, cs.y * r});
        }
        for (int i = 0; i < seg; i++) tri(m, m + 1 + i + (e ? 0 : 1), m + 1 + i + (e ? 1 : 0));
      }
  }
  void tube(const std::vector<vec3> &p, float r, int seg = 8) {
    for (size_t i = 0; i + 1 < p.size(); i++) cyl(p[i], p[i + 1], r, r, seg, false);
    for (auto &q : p) ball(q, {r, r, r}, seg, 4);
  }
  void ball(vec3 c, vec3 r, int seg = 14, int ring = 9) {
    uint32_t base = (uint32_t)out->v.size();
    for (int j = 0; j <= ring; j++)
      for (int i = 0; i <= seg; i++) {
        float a = PI * j / ring - PI / 2, t = TAU * i / seg;
        vec2 cs = circle(seg, i);
        vec3 n{cosf(a) * cs.x, sinf(a), cosf(a) * cs.y};
        vert(c + n * r, {n.x / r.x, n.y / r.y, n.z / r.z}, {t * r.x, a * r.y});
      }
    grid(base, ring, seg);
  }
  // A leafy crown to look at from afar: three upright pictures of one crossing each other and one lying flat, shaded like a ball. e: half sizes.
  void foot(vec3 b, float r, float h, float turn) {  // where a trunk of radius r meets the ground at b: it widens over the height h into a few roots
    const int seg = 15, rows = 4;
    auto at = [&](float a, float v) {
      const float g = (1 - v) * (1 - v), root = .5f + .5f * sinf(a * 3 + turn + 1.3f * sinf(a + turn));
      const float q = r * (.95f + g * .41f + (1 - v) * 1.15f * g * root * root + .10f * sinf(v * PI) * root);
      return b + vec3{cosf(a) * q, h * v - .12f * (1 - v), sinf(a) * q};
    };
    const uint32_t k = (uint32_t)out->v.size();
    for (int j = 0; j <= rows; j++)
      for (int i = 0; i <= seg; i++) {
        const float a = TAU * i / seg, v = (float)j / rows;
        vert(at(a, v), norm(cross(at(a, v + .02f) - at(a, v - .02f), at(a + .02f, v) - at(a - .02f, v))), {a * r, h * v});
      }
    for (int j = 0; j < rows; j++)
      for (int i = 0; i < seg; i++) {
        const uint32_t q = k + j * (seg + 1) + i;
        tri(q, q + seg + 1, q + seg + 2), tri(q, q + seg + 2, q + 1);
      }
  }
  void crown(vec3 c, vec3 e, vec3 col, float turn = 0) {
    Finish keep = st;
    st = S(col, M_LEAF, .9f, 0, .5f);
    for (int k = 0; k < 4; k++) {
      float a = turn + k * PI / 3;
      vec3 u = vec3{cosf(a), 0, sinf(a)} * (e.x * 1.22f), w = k < 3 ? vec3{0, e.y * 1.18f, 0} : vec3{-sinf(a), 0, cosf(a)} * (e.z * 1.22f),
           o = k < 3 ? c : c + vec3{0, e.y * .22f, 0};
      uint32_t v = (uint32_t)out->v.size();
      for (int i = 0; i < 4; i++) {
        float x = i == 1 || i == 2 ? 1.f : -1.f, y = i > 1 ? 1.f : -1.f;
        vert(o + u * x + w * y, u * (x / e.x) + w * (y / (k < 3 ? e.y : e.z)) + vec3{0, k < 3 ? .3f : 1.4f, 0}, {k + (x + 1) * .5f, (y + 1) * .5f});
      }
      tri(v, v + 1, v + 2);
      tri(v, v + 2, v + 3);
    }
    st = keep;
  }
  // Smooth surface through a list of elliptical rings; the workhorse behind people, cars and cloth.
  void loft(const Ring *rg, int n, int seg = 12, bool caps = true, float pw = 1.f) {
    uint32_t base = (uint32_t)out->v.size();
    Finish keep = st;
    std::vector<vec3> P(n * (seg + 1));
    for (int j = 0; j < n; j++)
      for (int i = 0; i <= seg; i++) {
        vec2 cs = circle(seg, i == seg ? 0 : i);
        float c = cs.x, s = cs.y;
        if (pw != 1.f) {
          c = sgn(c) * powf(fabsf(c), pw);
          s = sgn(s) * powf(fabsf(s), pw);
        }
        P[j * (seg + 1) + i] = rg[j].c + rg[j].a * c + rg[j].b * s;
      }
    for (int j = 0; j < n; j++) {
      st.col = rg[j].col;
      st.mat = rg[j].mat;
      st.rough = rg[j].rough;
      for (int i = 0; i <= seg; i++) {
        int ip = i == seg ? 1 : i + 1, im = i ? i - 1 : seg - 1, jp = std::min(j + 1, n - 1), jm = std::max(j - 1, 0);
        vec3 q = P[j * (seg + 1) + i], du = P[j * (seg + 1) + ip] - P[j * (seg + 1) + im], dv = P[jp * (seg + 1) + i] - P[jm * (seg + 1) + i];
        vec3 nn = cross(du, dv);
        vec3 rad = q - rg[j].c;
        if (len(nn) < 1e-9f) nn = rad;
        if (dot(nn, rad) < 0 && len(rad) > 1e-5f) nn = -nn;
        vert(q, nn, {(float)i / seg, (float)j / std::max(1, n - 1)});
      }
    }
    grid(base, n - 1, seg);
    if (caps)
      for (int e = 0; e < 2; e++) {
        int j = e ? n - 1 : 0;
        st.col = rg[j].col;
        st.mat = rg[j].mat;
        st.rough = rg[j].rough;
        vec3 nn = norm(rg[j].c - rg[e ? n - 2 : 1].c);
        uint32_t m = vert(rg[j].c, nn, {0, 0});
        for (int i = 0; i <= seg; i++) vert(P[j * (seg + 1) + i], nn, circle(seg, i == seg ? 0 : i) * (1.f / TAU));
        for (int i = 0; i < seg; i++) tri(m, m + 1 + i, m + 2 + i);
      }
    st = keep;
  }
};

#include "pier_film.h"

// ---- scene shaders: sky, haze, reflections, lamps and every procedural material ----

// Shared by every stage that needs light, sky or weather. The Frame block is filled once per frame by Renderer::environment().
static const char *GLSL_COMMON = R"GLSL(
layout(std140) uniform Frame{ mat4 uSh[5]; vec4 uPal[18],uPud[16],uRip[8]; vec4 uSunT,uSunC,uSky,uMoon,uEnvA,uEnvB,uGridP,uFog,uRainP; mat4 uRainM; vec4 uAir,uRoomN,uRoom[18],uWipe[3]; };
#define uSun uSunT.xyz
#define uTime uSunT.w
#define uSunCol uSunC.rgb
#define uExp uSunC.a
#define uNight uEnvA.x
#define uStreetLight uPal[15].w
#define uWet uEnvA.y
#define uRain uEnvA.z
#define uHomes uEnvA.w
#define uOffice uEnvB.x
#define uGain uEnvB.y
#define uCloud uEnvB.z
#define uNPud int(uEnvB.w)
uniform vec3 uCam; uniform vec2 uRes; uniform sampler2DArray uNoise; uniform sampler2D uLDat; uniform usampler2D uLIdx;
const float PI=3.14159265;
float h11(float p){p=fract(p*.1031);p*=p+33.33;p*=p+p;return fract(p);}
float h21(vec2 p){vec3 q=fract(vec3(p.xyx)*.1031);q+=dot(q,q.yzx+33.33);return fract((q.x+q.y)*q.z);}
vec2 h22(vec2 p){vec3 q=fract(vec3(p.xyx)*vec3(.1031,.1030,.0973));q+=dot(q,q.yzx+33.33);return fract((q.xx+q.yz)*q.zy);}
float nsl(vec2 p,float l){return textureLod(uNoise,vec3(p,0.),l).r;}
float lum(vec3 c){return dot(c,vec3(.25,.66,.09));}
vec3 shade(vec3 c,vec3 occ){
#ifdef VIEW
  return c;
#endif
  float l=lum(c)*uExp; return c*mix(1.,occ.r,.95-.25*smoothstep(.35,1.6,l))*(1.-occ.b*.66*smoothstep(.10,.45,l)); }      // occ: FS_BLUR. Occlusion mostly dims ambient light, the short shadows (z) only what the sun reaches
float toSun(vec3 d){ return dot(normalize(d.xz+1e-5),normalize(uSky.xz+1e-5))*.5+.5; }      // 1 towards the sun's side of the horizon, 0 away from it
vec3 hazeCol(vec3 d){ float az=toSun(d); return mix(uPal[7].rgb,uPal[6].rgb,az*az*az); }
vec3 skyCol(vec3 d){
  float h=clamp(d.y,0.,1.), s=max(dot(d,uSky.xyz),0.), az=toSun(d), a3=az*az*az;
  vec3 c=mix(mix(uPal[1].rgb,uPal[0].rgb,a3),mix(uPal[3].rgb,uPal[2].rgb,a3*az),smoothstep(0.,.26,h)); c=mix(c,uPal[4].rgb,smoothstep(.12,.80,h));
  return c+uPal[5].rgb*(pow(s,7.)*.42+pow(s,80.)*1.1);
}
// What a shiny surface at height y sees: sky, plus a believable street canyon near the horizon with its windows lit at night.
vec3 envAt(vec3 d,float rough,float y){
  vec3 c=skyCol(vec3(d.x,abs(d.y),d.z));
  float az=atan(d.z,d.x)*9.; float id=floor(az); float top=(.16+.34*h11(id+3.))/(1.+max(y-6.,0.)*.016);
  float w=mix(.004,.25,rough), b=1.-smoothstep(top-w,top+w,d.y);
  vec2 g=vec2(fract(az)*5.,d.y*34.); vec2 f=abs(fract(g)-.5);
  float win=smoothstep(.36+rough*.5,.30-rough*.8,max(f.x,f.y))*(1.-smoothstep(.05,.4,rough)), lit=step(1.-uHomes*.45,h21(floor(g)+id));
  vec3 bc=mix(vec3(.15,.11,.09),vec3(.22,.19,.17),h11(id))*uPal[16].w; bc=mix(bc,vec3(.07,.09,.13)*uPal[16].w,win*.7);
  bc*=.65+.75*max(dot(normalize(d.xz+1e-4),-normalize(uSky.xz+1e-5)),0.); bc+=vec3(.55,.36,.20)*uGain*mix(uHomes*.10,win*lit*.5,1.-smoothstep(.05,.4,rough));
  c=mix(c,bc,b);
  if(d.y<0.) c=mix(c,uPal[16].rgb,smoothstep(0.,-.12-rough*.3,d.y));
  return c;
}
// Aerial perspective: a light, height-dependent haze. A kilometre of street stays readable; rain and fog thicken it.
float hazeAmt(vec3 p){ vec3 v=p-uCam; float d=max(length(v)-150.*uStreetLight,0.); if(d<=0.) return 0.; float k=v.y/uFog.y,h=exp(-max(uCam.y,0.)/uFog.y)*(abs(k)>.001?(1.-exp(-k))/k:1.); return 1.-exp(-d*uFog.x*h-uFog.z*(1.-exp(-d/170.))*min(h,1.)); }
vec3 fogged(vec3 c,vec3 p){ float air=hazeAmt(p);
  return mix(c,hazeCol(p-uCam),min(air,.97)); }
// ---- lamps, headlights, sirens, neon. Each cell of a map-aligned grid lists the lights that reach it, strongest first ----
vec3 gCoatN=vec3(0.),gCoatS=vec3(0.);      // a second, smooth layer over the same spot: its normal (0: none) and what the lamps leave on it
float gRetro=0.;      // street signs and number plates throw light back to where it came from
void lamps(vec3 p,vec3 n,vec3 v,float rough,float wrap,inout vec3 dif,inout vec3 spe){
  if(uGridP.w<.5) return; ivec2 c=ivec2(floor((p.xz-uGridP.xy)*uGridP.z)); if(min(c.x,c.y)<0||max(c.x,c.y)>=96) return; float a=max(rough*rough,.02),a2=a*a;
  for(int k=0;k<16;k++){ uint q=texelFetch(uLIdx,ivec2(c.x*4+(k>>2),c.y),0)[k&3]; if(q==0u) return; int i=int(q)-1;
    vec4 A=texelFetch(uLDat,ivec2(0,i),0); vec3 L=A.xyz-p; float d2=dot(L,L),w=1.-d2*A.w; if(w<=0.) continue; vec4 B=texelFetch(uLDat,ivec2(1,i),0); L*=inversesqrt(d2+1e-4);
    float at=w*w/(1.+d2*A.w*7.),gz=.22,hi=24.; if(B.w>0.){ vec4 D=texelFetch(uLDat,ivec2(2,i),0); float c=clamp((-dot(L,D.xyz)-B.w)/(1.-B.w),0.,1.); at*=D.w>.5?c*c*(1.8-.8*c)*mix(1.,.16,smoothstep(-.015,.07,-L.y)):smoothstep(0.,.45,c); if(D.w>.5){ gz=.30; hi=7.; at*=min(1.,.2+d2*.02)*mix(.42,1.,abs(n.y)); } } if(at<.002) continue;      // a headlight is brightest in its middle, fades out sideways and is cut off above the lamp, so that it lights the road and not the faces
    // Transient point lights never enter the cached street panorama.
    // Roll the flash off before several simultaneous blasts bleach plaster.
#ifdef MIRROR
    if(B.w<0.) continue;
#else
    if(B.w< -1.5) at/=1.+.21*B.r*at;
#if defined(P_RICH)||defined(P_PANE)||defined(P_WALL)
    if(B.w<0.){
      vec3 gap_=reflect(-v,n)-L;
      float lob_=max(0.,1.-dot(gap_,gap_*vec3(19.,5.,19.)));
      float fres_=.055+.945*pow(1.-clamp(dot(n,v),0.,1.),5.);
      spe+=B.rgb*(at*lob_*lob_*fres_*3.8);
    }
#endif
#endif
    float nl=dot(n,L); if(B.w>0.) nl=mix(nl,1.,gz*smoothstep(0.,.30,nl)); dif+=B.rgb*(at*max((nl+wrap)/(1.+wrap),0.));
#ifdef P_CUT
    if(gRetro>0.&&dot(n,L)>.2) dif+=B.rgb*(at*gRetro*pow(max(dot(L,v),0.),60.));
#endif
#ifdef P_BASE
    if(dot(gCoatN,gCoatN)>.5){ float cl=dot(gCoatN,L); if(B.w>0.) cl=mix(cl,1.,gz*smoothstep(0.,.30,cl)); if(cl>0.){ vec3 H=normalize(L+v); float nh=clamp(dot(gCoatN,H),0.,1.),ca2=mix(.0004,.00018,uWet),dd=nh*nh*(ca2-1.)+1.; gCoatS+=B.rgb*(at*min(ca2/(dd*dd),hi*mix(1.,1.35,uWet*uNight))*.25*clamp(cl,0.,1.)*(.04+.96*pow(1.-clamp(dot(v,H),0.,1.),5.))); } }
#endif
    if(rough<.8){ vec3 H=normalize(L+v); float nh=clamp(dot(n,H),0.,1.),dd=nh*nh*(a2-1.)+1.; spe+=B.rgb*(at*min(a2/(dd*dd),hi)*.25*clamp(nl,0.,1.)*(.04+.96*pow(1.-clamp(dot(v,H),0.,1.),5.))); } }
}
// The city's street lamps beyond the reach of real lights: pools along the kerbs, seen from afar as strings of orange. x: strength at p
float lampGlow(vec3 p){ float d=length(p.xz-uCam.xz),f=smoothstep(120.,175.,d); if(f<=0.||uNight<=.01) return 0.; vec2 q=p.xz; float in_=step(-478.,q.x)*step(q.x,1908.),lo=in_>0.?p.y:q.x<-1370.?p.y-40.:p.y-2.; f*=mix(.14,1.,in_); float r=(.55+.45*cos(q.x*.2417))*(.55+.45*cos(q.y*.2417)); return f*uNight*exp(-max(lo-1.,0.)*.13)*mix(.45,.35+r,exp(-d*.0018)); }
// ---- rain lying on the ground. x: damp, y: standing water, z: depth ----
vec3 pools(vec2 p){ if(uWet<.01) return vec3(0.); float n=nsl(p*.024,1.)*.50+nsl(p*.088+.31,1.)*.32+nsl(p*.27+.63,0.)*.18; return vec3(uWet,smoothstep(.545,.585,n+uWet*.090)*smoothstep(.15,.7,uWet),clamp((n-.53)*6.5,0.,1.)); }
vec2 dropRings(vec2 p,float cell,float rate){      // slope of small rings from scattered falling drops
  vec2 g=vec2(0.); for(int k=0;k<3;k++){ vec2 q=p/cell+float(k)*7.31; vec2 gi=floor(q); float s=h21(gi+float(k)*13.),t0=uTime*rate+s*7.,t=fract(t0); vec2 dv=(fract(q)-.5-(h22(gi+floor(t0)*3.7)-.5)*.5)*cell; float r=length(dv),x=(r-t*cell*.46)/(cell*.075);
    g+=dv/(r+1e-3)*cos(x*2.4)*exp(-x*x*.55)*(1.-t)*(1.-t)*smoothstep(.02,.22,t); } return g;
}
// River surface: wind waves from three layers of a slope map. xy: mean slope over the pixel, z: how much the slopes inside it vary, w: height
uniform sampler2D uWave;
vec4 river(vec2 p,float amp){ vec2 w=vec2(-.79,.61)*uTime; vec4 a=texture(uWave,(p+w*1.7)/11.),b=texture(uWave,(p.yx*vec2(1.,-1.)+w.yx*2.6)/37.+.3),c=texture(uWave,(p+w*4.1)/131.+.6); vec2 bs=vec2(-b.y,b.x);
  vec2 s=a.xy*.55+bs*.60+c.xy*.45; float v=max(a.z-dot(a.xy,a.xy),0.)*.30+max(b.z-dot(b.xy,b.xy),0.)*.36+max(c.z-dot(c.xy,c.xy),0.)*.20; return vec4(s*amp,v*amp*amp,a.w*.25+b.w*.4+c.w*.35); }
)GLSL";

// Attributes 5..9 place an instance: rows of its matrix, paint colour (w: use it) and 1 + its row in the deformation texture. Static tiles leave them at their
// constant defaults.
static const char *VS_SCENE = R"GLSL(
layout(location=0) in vec3 aP; layout(location=1) in vec4 aN; layout(location=2) in vec2 aUV; layout(location=3) in vec4 aC; layout(location=4) in vec4 aM;
layout(location=5) in vec4 aI0; layout(location=6) in vec4 aI1; layout(location=7) in vec4 aI2; layout(location=8) in vec4 aTint; layout(location=9) in float aDef;
uniform mat4 uVP; uniform sampler2D uDef; uniform float uGust; uniform vec4 uPressure;
#if defined(COLOUR)
uniform vec3 uHeldOrigin;
#ifdef P_PROP
uniform float uStackDay;
#endif
#endif
#ifdef MIRROR
uniform float uPlane;
#endif
#ifdef COLOUR
out vec4 vN; out vec4 vC;
#endif
#if defined(COLOUR)||defined(CUTDEPTH)
out vec3 vP; out vec2 vUV; flat out int vId;
#endif
// Soft body: trilinear displacement by the vehicle's lattice (same as latticeAt), and the normal carried through its gradient so that creases catch the light.
float fold(float x){ x=abs(fract(x)-.5)*2.; return x*x*1.7+x*.3-1.; }
// Sheet metal does not shrink, it folds: sharp crests over round valleys that cross each other at a slant. p: undeformed point, k: how much the skin is squeezed along the car, across it, and sheared. Height in metres.
vec4 folds(vec3 p){ float s=p.z*.9+p.y*1.15,w=sin(s*1.7+p.x*2.9)*.30+sin(p.x*4.7-s*3.1+1.)*.17,u=.5+.5*sin(p.x*2.3-s*3.7+w*3.),v=1.-.75*u; return vec4(fold(p.x*1.7+s*.95+w)*(.35+.65*u),fold(p.x*2.1-s*1.4-w*.8+.3)*v,fold(p.x*4.3+s*2.7+w*2.+.1)*(1.-abs(u*2.-1.)*.6),fold(s*2.3+p.x*.5+w)*(.4+.6*v)); }
float crease(vec4 f,vec3 k){ return k.x*(.085*f.x+.075*f.y+.022*f.z)+k.y*(.085*f.w+.04*f.y)+k.z*(.03*f.x+.03*f.y); }
// The folds rise along a direction that depends on the place alone, not on the normal, so that panels that share an edge stay closed.
float cutw(int r,int i){ return texelFetch(uDef,ivec2(i,r),0).w; }
// A post's notch (cutDeep in vehicles.h): how far the metal at q goes along k.zw. e: depth, radius. It fades with the way behind the skin.
float cut(vec2 q,vec4 k,vec2 e){ vec2 w=q-k.xy; float a=dot(w,k.zw),b=abs(w.x*k.w-w.y*k.z),f=1.-min(b/(.22+.8*e.x+.35*e.y),1.),t=max(e.x*f*sqrt(sqrt(f)),b<e.y?e.x-e.y+sqrt(e.y*e.y-b*b):0.); return a<0.?t:t*pow(max(0.,1.-a/mix(.42,.80,k.z*k.z)),1.15); }
void bend(inout vec3 p,inout vec3 n,out vec3 sq,out float amt){ int r=int(mod(aDef,4096.)+.5)-1; vec4 h=texelFetch(uDef,ivec2(84,r),0); vec3 g=clamp((vec3(p.x,p.y-h.w,p.z)/h.xyz*.5+.5)*vec3(6.,2.,3.),vec3(0.),vec3(5.999,1.999,2.999)); ivec3 i=ivec3(g); vec3 f=g-vec3(i),o=vec3(0.),dx=o,dy=o,dz=o;
  for(int c=0;c<8;c++){ ivec3 e=ivec3(c&1,(c>>1)&1,c>>2); vec3 d=texelFetch(uDef,ivec2(((i.x+e.x)*3+i.y+e.y)*4+i.z+e.z,r),0).xyz,w=mix(1.-f,f,vec3(e)),s=vec3(e)*2.-1.; o+=d*(w.x*w.y*w.z); dx+=d*(s.x*w.y*w.z); dy+=d*(s.y*w.x*w.z); dz+=d*(s.z*w.x*w.y); }
  vec3 X=vec3(1,0,0)+dx*3./h.x,Y=vec3(0,1,0)+dy/h.y,Z=vec3(0,0,1)+dz*1.5/h.z; sq=clamp(vec3(1.-X.x,1.-Z.z,.5*(abs(X.y)+abs(X.z)+abs(Z.x)+abs(Z.y))),vec3(0.),vec3(.8,.8,.5)); vec3 q=p; p+=o+normalize(vec3(0.,.35+max(p.y-h.w,-.2*h.y),p.z))*(crease(folds(q),sq)*.55); n=n.x*cross(Y,Z)+n.y*cross(Z,X)+n.z*cross(X,Y); amt=length(o);
  for(int i=0;i<3;i++){ float D=cutw(r,i*6+2); if(D<=0.) break; vec4 k=vec4(cutw(r,i*6),cutw(r,i*6+1),cutw(r,i*6+3),cutw(r,i*6+4)); vec2 e=vec2(D,cutw(r,i*6+5)); float t=cut(q.xz,k,e); if(t<=0.) continue;
    vec2 g=(vec2(cut(q.xz+vec2(.02,0.),k,e),cut(q.xz+vec2(0.,.02),k,e))-t)*50.; vec3 N=vec3(k.z,0.,k.w),G=clamp(vec3(g.x,0.,g.y),-2.5,2.5); p+=N*t; n=n*max(.2,1.+dot(N,G))-G*dot(N,n); sq.x=min(.8,sq.x+t*.5); amt+=t; } }
#ifdef COLOUR
#if defined(P_BASE)||defined(P_PANE)
out vec3 vB;
#endif
#endif
#if defined(P_BASE)&&defined(COLOUR)
out vec3 vK;
#endif
void main(){ vec3 p=aP,n=aN.xyz,sq=vec3(0.); float amt=0.; int m=int(aM.x*255.+.5);
  if(aDef!=0.){  // 0 rigid, -1 sweeping, positive rows carry collision damage
#if defined(P_BASE)||defined(SOLID_DEPTH)
    // The spindle turns in the plane of the screen. Follow the actual glass along its normal, then dent both together.
    if(aC.a<1.5/255.){
      int side=int(aC.a*255.+.5);
      vec4 h=texelFetch(uDef,ivec2(side,int(aUV.y)),0);
      vec2 axis=vec2(h.y,-h.x);
      if(aDef>.5 && aUV.x>2.5) p.xy+=.0004*axis;  // leave clearance for the creases in a damaged screen
      if(aTint.w>1.){
        vec4 b=textureLod(uDef,(aUV+vec2(.5,aTint.w-.5))/vec2(textureSize(uDef,0)),0.);
        vec2 r=normalize(b.zw);
        mat2 turn=mat2(r.y-1.,r.x,-r.x,r.y-1.);
        vec2 d=turn*(vec2(p.z,dot(p.xy,h.xy))-h.zw),k=turn*vec2(n.z,dot(n.xy,h.xy));
        p.z+=d.x; p.xy+=h.xy*d.y+axis*b[side];
        n.z+=k.x; n.xy+=h.xy*k.y;
      }
    }
#endif
    if(aDef>4095.){ vec3 P=p,N=n; bend(p,n,sq,amt); p=P; n=N; if(m==17) sq=vec3(-1.,1.-aC.a,0.); }      // its folds are in the mesh already (sheet.h), and how sharp each is
    else if(aDef>.5){ bend(p,n,sq,amt); if(m==19||m==6) p+=normalize(n)*min(.16*(sq.x+sq.y+sq.z)+.02*amt,.035); }
  }
#ifdef P_PROP
  // Undo the ellipsoid normal scaling to shrink about the bulb centre.
  bool stackBulb_=m==16 && int(aM.w*255.+.5)==242;
  if(stackBulb_ && uStackDay>0.){
    vec3 radii_=vec3(1.6,3.6,1.6);
    p-=normalize(aN.xyz*radii_)*radii_*vec3(.75,.876,.75)*uStackDay;
  }
#endif
  vec4 q=vec4(p,1.),w=vec4(dot(aI0,q),dot(aI1,q),dot(aI2,q),1.); if(m==12){ float g=uGust,a=.035+.03*sin(g*.43+w.x*.031+w.z*.023); w.x+=a*sin(g*1.9+w.x*.55+w.z*.37+w.y*.6)+.012*sin(g*6.3+dot(w.xyz,vec3(2.1,3.3,1.7))); w.z+=a*cos(g*1.6+w.x*.41-w.z*.52+w.y*.5); w.y+=.5*a*sin(g*2.7+w.x*.9+w.z*.7);
    if(uPressure.w>0.){
      vec3 offset_=w.xyz-uPressure.xyz;
      float fall_=1.-smoothstep(12.,210.,dot(offset_,offset_));
      w.xyz+=offset_*(.061*fall_*uPressure.w);
    }
  }      // foliage stirs in the wind
  if(m==25&&aTint.w<0.){ float g=uGust,s=max(aP.y,0.); s*=s*3.2/(1.+40.*s*s); w.x+=s*(1.+sin(g*1.7+w.x*.6+w.z*.35)+.5*sin(g*4.9+w.x*3.1)); w.z+=s*(.4+cos(g*1.4+w.z*.55-w.x*.3)); }      // so does the grass round the camera (turf.h)
  // The net of waves round the camera (aTint.x: height of the sea, see swellAt). Short waves end sooner than the net does, and none of it goes ashore.
  if(m==27&&aTint.x>0.){ w.x=w.x>-477.?(w.x<715.?-477.:max(w.x,1907.)):max(w.x,-1271.); float r=length(p.xz),h=0.; vec2 sl=vec2(0.);
    for(int i=0;i<4;i++){ vec4 k=i==0?vec4(.80,.60,.153,1.225):i==1?vec4(-.28,.96,.273,1.636):i==2?vec4(.96,-.28,.546,2.310):vec4(.38,.925,1.013,3.150); vec2 a=i==0?vec2(.46,232.):i==1?vec2(.28,180.):i==2?vec2(.17,105.):vec2(.09,46.);
      float f=(dot(k.xy,w.xz)*k.z-uGust*k.w),e=exp(sin(f)-1.),g=a.x*1.1565*(1.-smoothstep(a.y*.5,a.y,r)); h+=g*(e-.1353); sl+=k.xy*(g*e*cos(f)*k.z); }
    w.y+=h*aTint.x+.012; n=normalize(vec3(-sl.x*aTint.x,1.,-sl.y*aTint.x)); amt=h; }
  if(m==31){ int sl=int(aM.z*255.+.5)&31; if(sl==1||sl==2||sl==5||sl==9) amt=1.-aC.a; }      // cloth: how hard it is squeezed at a joint (Bodies::Gather)
#if defined(P_CUT)&&defined(COLOUR)
  bool strand=m==32&&int(aM.w*255.+.5)==252; vec2 lie_=vec2(0.);      // a single hair: aN runs along it, aC is the way out of the scalp, aUV.x its half width and side. Never thinner than a pixel; fewer of them instead
  if(strand){ vec3 T=normalize(vec3(dot(aI0.xyz,n),dot(aI1.xyz,n),dot(aI2.xyz,n))),e=normalize(vec3(uVP[0][3],uVP[1][3],uVP[2][3])),o=aC.rgb*2.-1.; float r=abs(aUV.x),wide=max(r,aTint.w*.55); w.xyz+=normalize(cross(T,e)+1e-6)*(sign(aUV.x)*(aM.z>r/wide*1.25?0.:wide)*mix(1.,.35,aUV.y));
    o=normalize(vec3(dot(aI0.xyz,o),dot(aI1.xyz,o),dot(aI2.xyz,o))); o/=abs(o.x)+abs(o.y)+abs(o.z); lie_=o.y>=0.?o.xz:(1.-abs(o.zx))*vec2(o.x>=0.?1.:-1.,o.z>=0.?1.:-1.); amt=aUV.y; }
#endif
  gl_Position=uVP*w;
#if defined(P_BASE)&&defined(COLOUR)
  // Car paint needs the original panel position. For people and held items
  // preserve a precise position for the screen-space surface derivatives.
  vB=m==17?aP:w.xyz; vK=sq;
#ifdef P_TRIM
  bool charred_=m==7 && (int(aM.w*255.+.5)==251 || int(aM.w*255.+.5)==250);
  if(charred_) vK=aP;
#endif
#ifdef P_PROP
  if(m==8) vK=aP; // stable cabin coordinates in metres
#endif
  // The straight panels need car-up in the fragment shader. During damage
  // vK still carries the original deformation data, including deep folds.
  if(m==17&&aDef<=.5&&int(aM.w*255.+.5)==42) vK=vec3(aI0.y,aI1.y,aI2.y);
#endif
#if defined(P_PANE)&&defined(COLOUR)
  vB=aP;
#endif
#ifdef COLOUR
  w.xyz+=uHeldOrigin;
  vN=vec4(dot(aI0.xyz,n),dot(aI1.xyz,n),dot(aI2.xyz,n),amt); vec3 c=aC.rgb; if(m==17&&aTint.w>0.&&aM.w<.5||m==25&&aTint.w<0.||aTint.w<-1.5) c*=aTint.rgb; c=pow(c,vec3(2.2)); c*=.94-.30*pow(dot(c,vec3(.33)),1.5); vC=vec4(c,m==31&&int(aM.z*255.+.5)==0?aC.a:aM.y); if(m==6&&aUV.x>=60.) vC.rgb=aTint.rgb;  // skin: how much of it is his own hand, or a beard
#if defined(P_TRIM) && defined(P_BASE)
  if(charred_){
    if(int(aM.w*255.+.5)==251) vC.rgb*=pow(aTint.rgb,vec3(2.2));
    vC.a=aDef>4095.?1.-aC.a:clamp(amt*.7,0.,1.);
    vN.w=aTint.w;
  }
#endif
#ifdef P_RICH
  if(m==5 && int(aM.w*255.+.5)==254) vC=vec4(aC.rg,15.3*aC.b,5.1*aM.z);
#endif
#ifdef P_PROP
  if(stackBulb_) vC.rgb*=1.-.955*uStackDay;
#endif
  // The groom stores scalp transfer in the same byte as skin occlusion.
  if(m==31 && aM.w>208.5/255. && aM.w<212.5/255.) vC.a=aC.a;
  // The scanned sheets supply roughness themselves. Reserve 255 for
  // tinted street variants, leaving both calibrated player looks neutral.
  if(m==31&&int(aM.z*255.+.5)==0&&aM.w>199.5/255.&&aM.w<205.5/255.)
    vC.rgb=aM.y>.98?pow(vec3(clamp(aC.r/.6,.34,1.15)),vec3(1.76,1.52,1.48)):vec3(1.);
#ifdef P_CUT
  if(strand) vC.rgb=aTint.rgb*(.58+aM.y);  // pigment shared by both segments
#endif
  if(m==19||m==6) gl_Position.z-=gl_Position.w*5e-7;                 // paint and posters win over the surface they lie on, however far away
#endif
#if defined(COLOUR)||defined(CUTDEPTH)
  vP=w.xyz; vUV=aUV;
#if defined(P_CUT)&&defined(COLOUR)
  if(strand) vUV=lie_;
#endif
  vId=m|int(aM.w*255.+.5)<<8|int(aM.z*255.+.5)<<16;
#ifdef P_ACTOR
#ifdef COLOUR
  int layer_=int(aM.w*255.+.5),slot_=int(aM.z*255.+.5)&31;
  if(m==31 && slot_==0 && (layer_==200 || layer_==201 || (layer_>=22 && layer_<=36))){
    int tone_=int(aM.y*255.+.5);
    if(tone_==127 || tone_==254){ vK.yz=aC.gb; vId|=1<<27; }
  }
  if(m==31 && slot_==1 && (layer_==10 || layer_==11 || layer_==17 || layer_==18 || layer_==19 || layer_==21) && aUV.x>=2.){
    vUV.x-=2.;
    vId|=1<<28;
  }
  if(m==31 && slot_==1 && (layer_==14 || layer_==16) && aUV.x>1.){
    vec2 panel_=floor(aUV*.5);
    vUV=aUV-2.*panel_;
    vK=vec3(-1.,(panel_-512.)*.002);
  }
  if(m==31 && slot_==0 && layer_>=22 && layer_<=36){
    vId+=(201-layer_)*256;
    vC.rgb=vec3(1.);
    vK.x=float(layer_-21)/15.;
  } else if(m==31 && (slot_==1||slot_==2) && layer_>=22 && layer_<=201){
    int wear_=(layer_-10)/12;
    vId-=wear_*3072;
    vK.x=float(wear_)/15.;
    if(slot_==1){
      vId|=1<<28;
      vec2 packed_=floor(aUV*.5);
      vUV=aUV-2.*packed_;
      vK.yz=packed_*(.002*vK.x);
    }
  }
#endif
  if(m==31&&aM.z<.5/255.&&aM.y>.98) vId|=1<<26; // tinted street skin, independent of the chosen complexion
#endif
  // A metallic finish belongs to the whole car. Dirt and light can change the
  // albedo across a panel, so only the original tint selects the paint type.
  if(m==17&&aTint.w>0.&&max(aTint.r,max(aTint.g,aTint.b))<.88&&fract(sin(dot(floor(aTint.rgb*63.),vec3(1.,7.,31.)))*43.7)>.42) vId|=1<<24;
  if(aDef>.5) vId|=1<<25;  // bent body
#endif
#ifdef MIRROR
  gl_ClipDistance[0]=w.y-uPlane-.012;
#endif
}
)GLSL";

// Foliage picture (Renderer::makeLeaves), shared by the scene and the shadow maps. Layers: 0 a branch of small leaves, 1 a twig of big ones, 2 a closed hedge
// that tiles, 3 the crown of a whole tree, 4 leaves lying about. The parameter of M_LEAF picks one: 0 a card (one picture per unit of uv, turned over by its
// whole part; small cards get big leaves), .25 litter, .5 crown, 1 hedge.
static const char *LEAF_GLSL = R"GLSL(
uniform sampler2DArray uLeaf;
float leafLayer(float par,float metres){ return par>.75?2.:par>.4?3.:par>.15?4.:metres>1.15?0.:1.; }
vec2 leafUV(vec2 uv,float par){ if(par>.75) return uv; vec2 k=floor(uv),f=uv-k; float h=fract(sin(dot(k,vec2(12.98,78.23)))*437.5); if(h>.5) f.x=1.-f.x; if(fract(h*7.)>.5) f.y=1.-f.y; return f; }
)GLSL";

// The scene shader is compiled once per family of materials (P_BASE, P_GROUND, P_WALL, P_RICH, P_LAND, P_CUT, P_PANE): small programs keep far more pixels in flight on
// the GPU than one that knows everything. LOW: the mirror image in puddles.
static const char *FS_SCENE = R"GLSL(
in vec3 vP; in vec4 vN; in vec2 vUV; in vec4 vC; flat in int vId;
#if defined(P_BASE)||defined(P_PANE)
in vec3 vB;
#endif
#ifdef P_BASE
in vec3 vK;                           // cars: the point on the undamaged body, and how much the skin there is squeezed
float fold(float x){ float r=max(.07,fwidth(x)*3.); x=abs(fract(x)-.5)*2.; float t=1.-x; x=1.-sqrt(t*t+r*r)+r*.5; return x*x*1.7+x*.3-1.; }      // sheet metal folds over a radius: a sharp ridge would come out as a staircase of pixels
vec4 folds(vec3 p){ float s=p.z*.9+p.y*1.15,w=sin(s*1.7+p.x*2.9)*.30+sin(p.x*4.7-s*3.1+1.)*.17,u=.5+.5*sin(p.x*2.3-s*3.7+w*3.),v=1.-.75*u; return vec4(fold(p.x*1.7+s*.95+w)*(.35+.65*u),fold(p.x*2.1-s*1.4-w*.8+.3)*v,fold(p.x*4.3+s*2.7+w*2.+.1)*(1.-abs(u*2.-1.)*.6),fold(s*2.3+p.x*.5+w)*(.4+.6*v)); }      // the same as in the vertex shader
float crease(vec4 f,vec3 k){ return k.x*(.085*f.x+.075*f.y+.022*f.z)+k.y*(.085*f.w+.04*f.y)+k.z*(.03*f.x+.03*f.y); }
#endif
layout(location=0) out vec4 oC;                    // alpha: how strongly wet ground here mirrors the screen, picked up by the reflection pass
uniform sampler2DArray uPeople;                    // people from afar: skin, suits, shoes, hair
uniform sampler2DArray uFine;                      // 2048 each: skin and cloth, then pairs of colour + metal and slope + roughness + shade (tools/surfaces.py)
uniform sampler2D uMeter;                         // previous complete frame, never the active render target
uniform sampler2DArray uHero;                      // 4096 each (2048 on <=9 GB Macs): hero head and body sheets
bool portraitSheet(int layer){ return layer==200||layer==204; }
vec4 opened(vec4 c){ return vec4(c.rgb,c.a*2.-1.); }      // see makeFine()
uniform float uDetailBias;
#define FINE(p,l) opened(texture(uFine,vec3(p,l),uDetailBias))
#define HERO(p,l) opened(texture(uHero,vec3(p,l),uDetailBias))
vec3 lin(vec3 c){ return pow(c,vec3(2.2)); }
uniform sampler2DArray uMat;
vec3 GRAIN(int id){                                // picture, repeats per metre, strength
  if(id==0||id==14||id==1||id==19) return vec3(0.,1.1,id==14?.50:id==0?.36:.4); if(id==11) return vec3(1.,6.2,.55); if(id==8||id==9) return vec3(2.,1.2,.7);
  if(id==7||id==21) return vec3(3.,1.4,.5); if(id==20||id==24) return vec3(4.,2.,.9); if(id==25) return vec3(5.,1.15,.85); if(id==23) return vec3(6.,14.,.42); if(id==26) return vec3(7.,.75,.9); return vec3(0.); }
// What a rough surface gives back of the light around it, after Karis: x times the colour at normal incidence, plus y.
vec2 envShare(float r,float nv){ vec4 k=r*vec4(-1.,-.0275,-.572,.022)+vec4(1.,.0425,1.04,-.04); float a=min(k.x*k.x,exp2(-9.28*nv))*k.x+k.y; return vec2(-1.04,1.04)*a+k.zw; }
uniform float uViewHands,uActorDetail;
#if defined(P_WALL)||defined(P_RICH)||defined(P_PANE)
uniform int uGlassCount;
uniform vec4 uGlassWave[4];
// One arrival and one random choice per opening. Local coordinates
// span the actual frame, independently of the room texture behind it.
vec3 fractured(vec3 c,vec3 centre_,vec2 q,vec2 key_,vec3 view_,float px_,bool removable_){
  float pressure_=0.;
  for(int j_=0;j_<uGlassCount;j_++){
    vec4 wave_=uGlassWave[j_];
    vec3 e_=centre_-wave_.xyz;
    pressure_=max(pressure_,1.-dot(e_,e_)/max(.001,wave_.w*wave_.w));
  }
  if(pressure_<=0.) return c;
  vec2 seed_=h22(key_+vec2(3.71,8.13));
  if(seed_.x>min(.965,pressure_*1.55)) return c;
  if(seed_.y>.5) q=q.yx;
  if(seed_.x>.43) q.x=1.-q.x;
  float back_=smoothstep(.38,.93,dot(-view_,uSun));
  vec3 gleam_=vec3(.023,.026,.027)*uPal[16].w+uSunCol*(.13*back_);
  if(removable_ && pressure_>.39+.26*seed_.y){
    // A few uneven teeth left in the rebate, with a mostly empty aperture.
    vec2 inset_=min(q,1.-q);
    float edge_=min(inset_.x,inset_.y);
    float along_=inset_.x<inset_.y?q.y:q.x;
    float cut_=max(0.,nsl(vec2(along_*1.76,seed_.y+step(inset_.y,inset_.x)*.31),1.)-.54)*.17;
    float lip_=1.-smoothstep(.0,.002+px_*.42,abs(edge_-cut_));
    vec3 dark_=min(c*.18,vec3(.016,.017,.019)*uPal[16].w);
    return mix(dark_,c,smoothstep(-.001,.001,cut_-edge_))+gleam_*lip_*step(.002,cut_);
  }
  // An edge crack with a single shorter fork. No radial spokes or rings.
  vec2 r_=q-vec2(seed_.y<.66?0.:.19,.18+.64*seed_.x);
  float span_=.24+.69*seed_.y;
  if(r_.x<0. || r_.x>span_) return c;
  float jog_=(nsl(vec2(r_.x*1.07,seed_.x),.8)-.5)*.045;
  float y_=r_.y-r_.x*(seed_.y-.5)*.87-jog_-.13*max(0.,r_.x-.21);
  float fork_=r_.x-span_*.35;
  float gap_=abs(y_);
  if(fork_>0. && fork_<span_*.39) gap_=min(gap_,abs(y_+fork_*(.24+.52*seed_.x)+.54*jog_));
  float w_=max(.00065,px_*.64);
  float line_=(1.-smoothstep(.0,w_,gap_))*(1.-smoothstep(.71,1.,r_.x/span_));
  return c+gleam_*(line_*min(1.,.0026/w_));
}
#endif
uniform sampler2DArray uAtlas,uAirL; uniform sampler2D uRefl,uWear,uWords; uniform sampler2DArrayShadow uShadow; uniform float uPlane;
#ifdef LOW
const bool hi=false;
#else
const bool hi=true;
#endif
// The photographed surroundings (layer 49, tools/panorama.py: day, overcast, blue hour, night) in the brightness and tint of our own sky.
vec3 pano(vec2 a,float k,float r){ vec2 o=vec2(mod(k,2.),floor(k*.5)); a=clamp(a,vec2(.004,.008),vec2(.996,.992)); vec2 t=vec2((o.x+a.x)*.5,(o.y+a.y)*.25); float s=smoothstep(.30,.62,r);
  vec3 c=textureLod(uFine,vec3(t+vec2(0.,s>.5?.5:0.),49.),r*4.).rgb; if(s>.01&&s<.99) c=mix(textureLod(uFine,vec3(t,49.),r*4.).rgb,textureLod(uFine,vec3(t+vec2(0.,.5),49.),1.).rgb,s); return pow(c,vec3(2.2))*6.; }
vec3 envPic(vec3 d,float r,float y){ vec3 c=envAt(d,r,y); if(d.y<-.25) return c; vec2 a=vec2(atan(d.z,d.x)*.15915+.5,acos(clamp(d.y,-1.,1.))*.31831); float n=uNight*2.,k=h21(gl_FragCoord.xy+7.)<uCloud?1.:0.;
  vec3 p=n<1.?pano(a,k,r):pano(a,2.,r); if(n>.01) p=mix(p,n<1.?pano(a,2.,r):pano(a,3.,r),n<1.?n:n-1.); p=mix(vec3(lum(p)),p,.55); vec3 g=skyCol(vec3(d.x,max(d.y,.30),d.z)); return mix(c,p*mix(vec3(lum(g)),g,.55),smoothstep(-.25,-.02,d.y)*mix(.80,.45,uNight)); }
#define ENV(d,r) envPic(d,r,vP.y)
#ifndef LOW
#if defined(P_BASE)||defined(P_PANE)||defined(P_RICH)
#define CITY_CAPTURE
#endif
#endif
#ifdef CITY_CAPTURE
uniform sampler2DArray uCity;
uniform vec3 uCityAt;
uniform float uCityMix;
// The view matrices below use world up on the four sides and +/- Z at the poles.
// The small overscan leaves room for filtering without sampling an adjacent face.
vec3 faceUV(vec3 d){
  vec3 a=abs(d);
  vec2 q; float layer;
  if(a.x>=max(a.y,a.z)){
    q=vec2(d.z*sign(d.x),d.y)/max(a.x,.001); layer=d.x>0.?0.:1.;
  }else if(a.y>=a.z){
    q=vec2(d.x,d.z*sign(d.y))/a.y; layer=d.y>0.?2.:3.;
  }else{
    q=vec2(-d.x*sign(d.z),d.y)/a.z; layer=d.z>0.?4.:5.;
  }
  return vec3(.5+q*.48,layer);
}
vec3 localCity(vec3 ray,float blur,vec3 fallback){
  vec3 offset=vP-uCityAt;
  float weight=uCityMix*(1.-smoothstep(4.,19.,length(offset)));
  if(weight<.001) return fallback;
  vec3 p=faceUV(ray+offset*.058);
  vec4 hit=textureLod(uCity,p,blur);
  // The capture stores inverse range in spare alpha. A road just below
  // a door needs much more parallax than a building a block away.
  if((vId&255)==17 && ((vId>>8)&255)==42){
    float inv=clamp(hit.a-1.,0.,.33);
    vec3 dp=offset*inv;
    vec3 side=dp-ray*dot(ray,dp);
    vec3 corrected=ray*sqrt(max(.15,1.-dot(side,side)))+side;
    vec4 nearHit=textureLod(uCity,faceUV(corrected),blur);
    float trust=1.-smoothstep(.028,.16,abs(max(nearHit.a,1.)-max(hit.a,1.)));
    hit.rgb=mix(hit.rgb,nearHit.rgb,trust);
    return mix(fallback,min(hit.rgb,vec3(9.)),weight);
  }
  return mix(fallback,min(hit.rgb,vec3(7.)),weight*.75);
}
#else
#define localCity(d,r,c) (c)
#endif
vec4 out_(vec3 c,float a){
#ifdef MIRROR
  if(uPlane < -9000.) a=1.+1./max(1.,distance(vP,uCam));
#endif
#ifdef VIEW
  return vec4(VIEW==1?vec3(0.):VIEW==2?normalize(vN.xyz)*.5+.5:c,1.);
#endif
  if(uSky.w<0.) { vec3 x=max(c,0.); return vec4(pow(x/(x+.86),vec3(.454545)),a); }
  c=min(c,vec3(48.)); return vec4(fogged(c.r+c.g+c.b<150.?c:vec3(0.),vP),a); }      // what leaves the shader: neither a glint near infinity nor a sliver of a triangle with no direction may get into the smaller copies of the picture
float ns(vec2 p){return texture(uNoise,vec3(p,0.)).r;}

float shadowTap(vec3 t,float c,mat2 R){
  const vec2 K[8]=vec2[8](vec2(-.32,-.94),vec2(.52,-.68),vec2(.96,-.1),vec2(.46,.52),vec2(-.15,.95),vec2(-.72,.45),vec2(-.85,-.32),vec2(.08,-.12));
  float r=0.; const float px=1./1536.; for(int i=0;i<8;i+=2) r+=texture(uShadow,vec4(t.xy+R*K[i]*px,c,t.z));
  if(dot(R[0],R[0])>9.){ for(int i=0;i<8;i++) r+=texture(uShadow,vec4(t.xy+R*K[i].yx*px*(i%2==0?.45:.8),c,t.z)); return r/12.; }      // the wide edge on skin: four alone are sand
  return r/4.;
}
// Crowns of street trees out of the picture break the sun into flecks, as gobo() does in vorbild/ecke.metal. Over streets and avenues only, in patches; uPal[14].w: how much foliage the season has left.
// shortcut: the crowns are not tied to the trees that stand there, give each tree a disc once somebody notices.
float crowns(vec3 p){
  if(p.y>7.||uNight>.5||uSun.y<.12||uPal[14].w<.01) return 1.; vec2 q=p.xz+uSun.xz/uSun.y*(7.-p.y); if(q.x<-470.||q.x>1900.) return 1.;
  float way=min(abs(mod(q.x+528.,176.)-88.),abs(mod(q.y+38.,76.)-38.)); if(way>15.) return 1.; float own=smoothstep(3.,.0,abs(q.x-43.)-8.)*smoothstep(3.,0.,abs(q.y+4.)-7.),k=max(own,smoothstep(.50,.62,ns(q*.013+.3))*smoothstep(15.,11.,way))*uPal[14].w*smoothstep(7.,5.5,p.y); if(k<.01) return 1.;
  float a=ns(q*.19)*.56+ns(q.yx*.47+.4)*.30+ns(q*1.05+.7)*.14; return mix(1.,smoothstep(.37,.53,a),k); }
float shadowAt(vec3 p,vec3 n,float wide){                     // four cascades, each fading into the next near its edge
  float an=(wide>2.?fract(52.9829*fract(dot(gl_FragCoord.xy,vec2(.06711,.00584)))+uTime*37.):h21(gl_FragCoord.xy))*6.283,r=1.,k=1.; mat2 R=mat2(cos(an),sin(an),-sin(an),cos(an));
  for(int c=0;c<4;c++){
    if(c==3 && uSky.w<0.) break;
    vec3 q=p+n*(c==0?.025:c==1?.06:c==2?.20:.80),t=(uSh[c]*vec4(q,1.)).xyz*.5+.5; vec2 e=abs(t.xy-.5); float m=max(e.x,e.y); if(m>.49||t.z>=1.) continue;
    float s=shadowTap(vec3(t.xy,t.z-(c<3?.0005:.0002)),float(c),R*wide*(c==0?1.8:c==1?1.3:1.1)); r=k<1.?mix(s,r,k):s; if(k<1.||m<.44) return r>.01?r*crowns(p):r; k=1.-smoothstep(.44,.49,m);
  }
  return r;
}
float shadowAt(vec3 p,vec3 n){ return shadowAt(p,n,1.); }
// The main character has a map of his own, 1.5 mm to the texel: only there does a chest or an arm throw an edge one can see. Less than 0 outside it.
float shadowOwn(vec3 p,vec3 n){
  vec3 t=(uSh[4]*vec4(p+n*.0022,1.)).xyz*.5+.5; if(max(abs(t.x-.5),abs(t.y-.5))>.49||t.z>=1.) return -1.;
  float an=6.283*fract(52.9829*fract(dot(gl_FragCoord.xy,vec2(.06711,.00584)))+uTime*37.),r=0.;
  // The wide panel gives a wider penumbra than the sun. Follow the
  // receiver plane across the filter instead of shadowing the slope itself.
  float radius=mix(3.2,12.,uPal[0].w);
  // 2 * 1.15^2 / 899, from the character orthographic projection.
  vec3 plane=(uSh[4]*vec4(n,0.)).xyz;
  vec2 slope=plane.xy*(.00294/max(dot(n,uSun),.38));
  for(int i=0;i<10;i++){
    float g=float(i)*2.4+an;
    vec2 offset=vec2(cos(g),sin(g))*sqrt((float(i)+.5)/10.)*(radius/1536.);
    r+=texture(uShadow,vec4(t.xy+offset,4.,t.z-.0000012+clamp(dot(slope,offset),-.000017,.000017)));
  }
  r/=10.; return r>.01?r*crowns(p):r; }
// The first city cascade needs a large bias. Use the existing actor map
// only in its inner footprint so hands, shoes and a kneeling leg cast right
// up to the ground. Fade to the street cascade before leaving that tile.
float groundContact(vec3 p,vec3 n,float street){
  vec2 q=abs((uSh[4]*vec4(p,1.)).xy);
  float nearEdge=max(q.x,q.y);
  if(nearEdge>=.96 || street<=.01) return street;
  float own=shadowOwn(p,n);
  if(own<0.) return street;
  return mix(street,min(own,street),1.-smoothstep(.76,.96,nearEdge));
}
vec3 surfacePoint(){
#ifdef P_BASE
  return (vId&255)==17?vP:vB;
#else
  return vP;
#endif
}
vec3 bump(vec3 n,float h,float k){                 // perturb a normal from a scalar height, using screen derivatives
  vec3 dx=dFdx(surfacePoint()),dy=dFdy(surfacePoint()); vec3 r1=cross(dy,n),r2=cross(n,dx); float det=dot(dx,r1);
  vec3 g=sign(det)*(dFdx(h)*r1+dFdy(h)*r2); return normalize(max(abs(det),1.e-11)*n-g*k);
}
vec3 relief(vec3 n,vec2 t,vec2 s){                 // s: slope along the axes of a picture laid out by t
  vec3 a=dFdx(surfacePoint()),b=dFdy(surfacePoint()),p=cross(n,a),q=cross(b,n); vec2 u=dFdx(t),v=dFdy(t); vec3 T=q*u.x+p*v.x,B=q*u.y+p*v.y; float m=max(dot(T,T),dot(B,B)); return m>1e-24?normalize(n+(T*s.x+B*s.y)*inversesqrt(m)):n;
}
// Fallen leaves as in vorbild/ecke.metal, one to a cell: xyz colour, w cover; n: how the curled leaf tilts; the shade beside it goes into dim. dens: share of cells that hold one
vec4 fallen(vec2 p,float dens,vec2 sun,out vec2 n,inout float dim){
  vec4 best=vec4(0.); n=vec2(0.);
  for(int k=0;k<2;k++){
    vec2 q=p*(k==0?3.1:4.3)+float(k)*17.3,c=floor(q); float a=h21(c+3.7); if(a>dens) continue;
    float b=h21(c+9.1),sz=(.050+.035*b)*(k==0?3.1:4.3),an=6.283*h21(c+5.3); vec2 o=q-c-.28-.44*h22(c+1.9); mat2 m=mat2(cos(an),sin(an),-sin(an),cos(an));
    for(int pass=0;pass<2;pass++){
      vec2 d=m*(pass==0?o:o+sun*sz*.35)/sz; float l=length(d)+1e-4,t=atan(d.y,d.x),e=.52+.26*abs(cos(t*2.5))+.10*cos(t)+.06*cos(t*15.+b*9.),w=fwidth(l)+.02; float in_=smoothstep(w,-w,l-e); in_=max(in_,smoothstep(.05+w,.03,abs(d.y+.12*sin(d.x*3.)))*step(d.x,0.)*step(-1.25,d.x));
      if(pass==1){ dim=min(dim,1.-.55*in_*(1.-best.w)); continue; }
      if(in_>best.w){ float vein=smoothstep(.10,.0,abs(fract(t/1.2566+.5)-.5)*l*2.)*.35; vec3 col=mix(vec3(.46,.25,.045),vec3(.25,.085,.022),b); col=mix(col,vec3(.115,.060,.028),step(.72,h21(c+12.))); best=vec4(col*(.75+.45*h21(c+15.)+vein*.5-.25*l),in_); n=transpose(m)*d*(.55*l); }
    } }
  return best; }
vec3 granite(vec2 p,float fg,out float rough){      // the kerb of vorbild/ecke.metal: grey with dark and light grains, lengths of 1.8 m
  float k=1.-smoothstep(.001,.007,fg),a=texture(uNoise,vec3(p*31.,2.)).r,b=texture(uNoise,vec3(p.yx*43.+.37,0.)).r; vec3 c=mix(vec3(.31,.30,.285),b>.5?vec3(.56,.54,.50):vec3(.07),smoothstep(.40,.65,a)*k*.8); rough=.72; return c*(.60+.62*ns(p*.9)); }
void laid(vec2 t,float l,out vec4 c,out vec4 r){   // a pair without a visible repeat: the picture is shifted from patch to patch, and the patches run into each other
  float k=ns(t*.061)*9.,i=floor(k); vec2 a=sin(vec2(3.,7.)*i),b=sin(vec2(3.,7.)*(i+1.)),x=dFdx(t),y=dFdy(t); vec4 c1=opened(textureGrad(uFine,vec3(t+a,l),x,y)),c2=opened(textureGrad(uFine,vec3(t+b,l),x,y));
  float w=smoothstep(.25,.75,k-i-.25*(lum(c1.rgb)-lum(c2.rgb))); c=mix(c1,c2,w); if(w==0.) r=opened(textureGrad(uFine,vec3(t+a,l+1.),x,y));
  else if(w==1.) r=opened(textureGrad(uFine,vec3(t+b,l+1.),x,y));
  else r=mix(opened(textureGrad(uFine,vec3(t+a,l+1.),x,y)),opened(textureGrad(uFine,vec3(t+b,l+1.),x,y)),w);
}
// Repeating line of half width w (in periods) that fades to its average once a period is smaller than a pixel.
float pline(float x,float w,float f){ f=max(f,1e-4); float d=abs(fract(x-.5)-.5); return mix(clamp((min(d+f*.5,w)-max(d-f*.5,-w))/f,0.,1.),min(2.*w,1.),smoothstep(.35,1.1,f)); }
float above(float e,float x,float f){ return clamp((x-e)/max(f,1e-4)+.5,0.,1.); }     // step() softened over the pixel footprint f
float inside(vec2 q,vec2 lo,vec2 hi,vec2 f){ vec2 k=clamp((min(q+f*.5,hi)-max(q-f*.5,lo))/f,0.,1.); return k.x*k.y; }      // share of the pixel that a rectangle covers
float bar(float x,float c,float w,float f){ return clamp((min(x+f*.5,c+w)-max(x-f*.5,c-w))/f,0.,1.); }
vec3 desat(vec3 c,float s){ return mix(vec3(lum(c)),c,s); }
// Light worked out beforehand for the rooms he can walk into (rooms.h). q: place in the room, 0 to 1. The share for a normal follows Geomerics' reconstruction of a linear harmonic.
float gRoom=0.; vec3 gRoomE=vec3(0.),gRoomD=vec3(0.,1.,0.);
vec4 roomTex(vec3 q,float base,float slice){ float l=floor(slice/8.),c=slice-l*8.; vec2 o=vec2(mod(c,2.)*64.,floor(c*.5)*32.); return textureLod(uAirL,vec3((o+clamp(q.xy*vec2(64.,32.),vec2(.5),vec2(63.5,31.5)))/128.,base+l),0.); }
vec4 roomPart(vec3 q,float base,float set){ float s=clamp(q.z*28.-.5,0.,27.),f=floor(s); vec4 L=mix(roomTex(q,base,set+f),roomTex(q,base,set+min(f+1.,27.)),s-f); return vec4((L.gba*254.-127.)/127.*step(.002,L.r),L.r*L.r*4.); }
vec3 roomHue(vec3 q,float base){ float s=clamp(q.z*28.-.5,0.,27.),f=floor(s); vec3 c=mix(roomTex(q,base,56.+f).rgb,roomTex(q,base,56.+min(f+1.,27.)).rgb,s-f); return c*c; }
float roomE(vec4 L,vec3 n){ float r=clamp(length(L.xyz),1e-4,.98),h=.5+.5*dot(L.xyz/max(length(L.xyz),1e-4),n),p=1.+2.*r,a=(1.-r)/(1.+r); return L.w*(a+(1.-a)*(p+1.)*pow(max(h,1e-3),p)); }
// Patterns of cloth (Bodies::clothOf). uv: about a metre to the unit; base: what the garment is dyed with, which also picks the second colour and the size.
vec3 woven(int k,vec2 uv,vec3 alb,vec3 base,vec3 shade){
  float r=h11(dot(base,vec3(91.7,37.3,11.9))+float(k)*3.1),l=lum(base),w=max(length(fwidth(uv)),1e-5); vec3 two=l>.22?base*mix(vec3(.16,.18,.26),vec3(.34,.12,.10),step(.6,r)):mix(vec3(.52,.49,.42),vec3(.46,.30,.10),step(.7,r));
  if(k==1){ float n=mix(16.,34.,r),f=abs(fract(uv.y*n)-.5)*2.,e=max(.003,fwidth(uv.y)*n*2.); return shade*mix(base,two,smoothstep(.62-e,.62+e,f)*(1.-smoothstep(.5,1.2,e))+.38*smoothstep(.5,1.2,e)); }
  if(k==2){ vec2 q=uv*mix(9.,14.,r),f=fract(q),e=vec2(w*mix(9.,14.,r))+.004; vec2 b=smoothstep(vec2(.28)-e,vec2(.28)+e,f)*(1.-smoothstep(vec2(.66)-e,vec2(.66)+e,f)),t=smoothstep(.030+e.x,.030,abs(f-.84))*.8; return shade*mix(mix(base,two,(b.x+b.y)*.46),vec3(.62,.58,.48),max(t.x,t.y)*.5); }
  if(k==3){ float n=mix(21.,29.,r); vec3 c=base; for(int i=0;i<2;i++){ vec2 q=uv*n*(i==0?1.:1.7)+float(i)*4.7,g=floor(q),d=fract(q)-.5-(h22(g+float(i)*9.)-.5)*.34; float a=atan(d.y,d.x)+h21(g)*6.3,m=length(d),pet=.27+.12*cos(a*5.),e=w*n*2.+.01,on=smoothstep(pet+e,pet-e,m)*(i==0?1.:step(.45,h21(g+3.))); vec3 f=i==0?mix(two,vec3(.62,.56,.46),step(.55,h21(g+7.))):mix(base,vec3(.05,.13,.06),.7); c=mix(c,f,on*.9); if(i==0) c=mix(c,vec3(.55,.32,.05),smoothstep(.085+e,.085-e,m)); } return shade*c; }
  if(k==4){ float a=ns(uv*11.)+.35*(ns(uv*31.)-.5),b=ns(uv*13.+7.)+.35*(ns(uv*37.+3.)-.5); vec3 c=mix(vec3(.13,.13,.075),vec3(.24,.21,.13),smoothstep(.50,.53,a)); c=mix(c,vec3(.062,.075,.040),smoothstep(.55,.58,b)); return shade*mix(c,vec3(.020,.020,.016),smoothstep(.66,.69,ns(uv*17.+21.)+.2*(ns(uv*41.)-.5))); }
  if(k==5){
    // One upper-sleeve panel lies sideways in the atlas. The fine pinstripe
    // follows the grain of each panel, with its coverage preserved at a distance.
    float x=(uv.x>.72&&uv.y<.16?uv.y:uv.x)*mix(101.,129.,r);
    float line_=pline(x,.030,w*114.);
    return alb*(1.+(line_-.06)*mix(1.05,.42,smoothstep(.03,.3,l)));
  }
  // Dyed flecks run with the yarn. Let the mipmap integrate the shortest fibres.
  float y=texture(uNoise,vec3(uv*vec2(.65,3.8),2.)).r-.5,s=texture(uNoise,vec3(uv*vec2(4.5,1.3)+.27,2.)).r-.5;
  return alb*(1.+.26*y+.18*s)+vec3(.014)*smoothstep(.20,.42,y);

}
float indoors_(vec3 p){ for(int i=0;i<int(uRoomN.x);i++){ vec3 q=(p-uRoom[i*3].xyz)*uRoom[i*3+1].xyz; if(min(min(q.x,q.y),q.z)>-.03&&max(max(q.x,q.y),q.z)<1.03) return 1.; } return 0.; }
bool roomLight(vec3 p,vec3 n,out vec3 e){ int k=int(uRoomN.x); for(int i=0;i<k;i++){ vec4 o=uRoom[i*3]; vec3 q=(p+n*.08-o.xyz)*uRoom[i*3+1].xyz; if(min(min(q.x,q.y),q.z)<0.||max(max(q.x,q.y),q.z)>1.) continue;
  float base=6.+o.w*11.; vec4 A=roomPart(q,base,0.),B=roomPart(q,base,28.); vec3 lamp=roomHue(q,base)*uGain*mix(4.,1.,uNight),day=uPal[8].rgb*1.3+uPal[9].rgb*.7; day=mix(day,lum(day)*vec3(1.04,1.,.93),.75*uPal[16].w); e=lamp*roomE(A,n)+day*roomE(B,n);
  gRoom=1.; /* what comes in from a street has mostly been thrown back by sunny ground and walls */ gRoomE=lamp*A.w+day*B.w; gRoomD=normalize(A.xyz*A.w*lum(lamp)+B.xyz*B.w*lum(day)+vec3(0.,1e-4,0.)); return true; } return false; }
vec3 ambient(vec3 n,float y){ if(uPal[0].w>.5) return uPal[8].rgb; vec3 room; if(uRoomN.x>.5&&roomLight(vec3(vP.x,y,vP.z),n,room)) return room;                      // sky above, glow from the sun side, light bounced off sunny walls. Down in a street less sky shows, and more of what arrives has been thrown from wall to wall, which makes it warmer
  vec3 sf=normalize(vec3(uSky.x,0.,uSky.z)+1e-5); vec3 a=mix(uPal[9].rgb,uPal[8].rgb,n.y*.5+.5)+uPal[10].rgb*max(dot(n,sf),0.)+uPal[11].rgb*max(-dot(n,sf),0.); float open_=smoothstep(-.5,24.,y+n.y*4.);
  vec3 far=a*mix(vec3(1.),vec3(1.42,1.33,1.20),uPal[16].w)*mix(mix(vec3(.80),vec3(1.08,.96,.82),uPal[16].w),vec3(1.),open_);
  vec2 mid=abs(vP.xz-uAir.xy); float k=uAir.w*(1.-smoothstep(96.,122.,max(mid.x,mid.y))); if(k<=0.) return far*mix(1.,.62,smoothstep(.45,1.05,uPal[16].w)*(1.-uCloud));      // close by, airlight.h knows what each place really sees
  vec3 q=vec3(vP.x,y,vP.z)+n*1.1; float l=clamp(log2(max(q.y-uAir.z+1.9,2.6)/2.6),0.,5.),f=floor(l); vec2 u=(q.xz-uAir.xy)/256.+.5; vec4 L=mix(textureLod(uAirL,vec3(u,f),0.),textureLod(uAirL,vec3(u,min(f+1.,5.)),0.),l-f);
  float o=L.r*.5,E=clamp(o+dot(vec3(L.g-.5,2.*o*(1.-o),L.b-.5),n),0.,1.); vec3 s=uPal[8].rgb+uPal[10].rgb*max(dot(n,sf),0.)+uPal[11].rgb*max(-dot(n,sf),0.);
  vec3 near=s*E*mix(1.,1.12,uPal[16].w)+uPal[9].rgb*(1.-E)*(.15+.85*L.r)*mix(1.,.75,uPal[16].w)+uSunCol*vec3(.30,.25,.19)*L.a*.5*mix(1.,.6,E)*(1.+1.8*max(-n.y,0.));      // what looks down sees nothing but the sunny ground
  // Reuse sky visibility and the sunlit fraction in the street irradiance grid.
  // Cool open shade, warmer reflected light towards the foot of a wall.
  near+=uStreetLight*(s*vec3(.055,.065,.060)*E+uSunCol*vec3(.055,.045,.03)*L.a*(1.-E));
  return mix(far,near,k)*mix(1.,.62,smoothstep(.45,1.05,uPal[16].w)*(1.-uCloud)); }

vec3 streetIn(vec3 N,vec3 R,vec3 sky){                 // what an upright surface down in a street mirrors: houses opposite, the street between, sky only above their roofs
  // shortcut: a made-up row of houses 18 m away, the real ones when reflections are ray traced
  float streetY_=vP.y-uAir.z*uAir.w;
  vec2 al=normalize(vec2(-N.z,N.x)+1e-5); float away=max(dot(R,N),.06),run=dot(vP.xz,al)+dot(R.xz,al)/away*18.,hgt=streetY_+R.y/away*18.,hs=floor(run/9.),id_=texture(uNoise,vec3(vec2(hs*.137,.3),0.)).r,top_=13.+9.*id_;
  vec2 w_=vec2(fract(run/9.*4.),fract((hgt-4.6)/3.4)); float soft=clamp(fwidth(run)*.45,.02,.5),pane_=smoothstep(.27-soft,.27+soft,w_.x)*smoothstep(.73+soft,.73-soft,w_.x)*smoothstep(.2,.24+soft,w_.y)*smoothstep(.80+soft,.78-soft,w_.y)*step(4.6,hgt);
  vec3 wall_=mix(vec3(.25,.15,.11),vec3(.42,.37,.30),smoothstep(.35,.65,texture(uNoise,vec3(vec2(hs*.21,.7),0.)).r)); wall_=mix(wall_,vec3(.10,.11,.12),step(hgt,4.)*.75); wall_=mix(wall_,vec3(.07,.08,.10),pane_*.85);
  vec3 far_=wall_*(ambient(-N,uAir.z*uAir.w+6.)+uSunCol*max(-dot(N,uSun),0.)*.8);
  if(uNight>.05){      // soft realistic night-rain neon storefront bands reflected in wet car flanks and shop glass (from nachtregen.metal)
    float nh_=h11(hs*3.7+1.9); vec3 neon_=nh_<.34?vec3(.14,1.35,1.65):nh_<.67?vec3(1.55,.20,.92):vec3(1.65,.98,.24);
    float strip_=smoothstep(.62,.10,abs(hgt-3.15))*smoothstep(.35,.75,h11(hs*5.1+.4))*smoothstep(.08,.28,fract(run/9.))*smoothstep(.92,.72,fract(run/9.));
    float sign_=smoothstep(.36,.08,abs(fract(run/9.)-.5))*smoothstep(.68,.12,abs(hgt-2.15))*step(.55,h11(hs*2.3+7.));
    far_+=neon_*(strip_*.46+sign_*.36)*uNight*mix(.35,.95,uWet)*uGain;
  }
  far_=mix(far_,vec3(.17,.165,.155)*(ambient(vec3(0.,1.,0.),1.)+uSunCol*max(uSun.y,0.)*.6),smoothstep(.02,-.06,R.y+streetY_*.02));      // the street between
  return mix(far_,sky,smoothstep(top_-.3,top_+.5,hgt)); }

vec3 roadSeen(vec3 R,vec3 e){ return mix(e,vec3(.17,.165,.155)*(uPal[8].rgb+uSunCol*max(uSun.y,0.)*.6),smoothstep(.02,-.12,R.y)); }      // looking down, a reflection finds the road and not the bottom of the sky
// Flat metal mirrors the row of houses. On rounded chrome that row would break up into tiles, there the sky, the road and the real surroundings do it.
vec3 metalSees(vec3 N,vec3 R,vec3 Ng,float rough,bool street){ vec3 e=ENV(R,rough); if(!street) return e;
  float bend_=smoothstep(.10,.60,length(fwidth(Ng))/max(length(fwidth(vP)),1e-4)); vec3 s=roadSeen(R,e); if(bend_<.99&&abs(Ng.y)<.4) s=mix(streetIn(N,R,e),s,bend_); s=localCity(R,clamp(.2+rough*4.+log2(1.+60.*length(fwidth(R))),.2,3.8),s);      // tight curves squeeze the picture together: read it that much softer
  if(uNight>.01){      // the lit signs, windows and lamps of a whole street, more than the small picture of it holds: soft streaks of orange, teal and violet (vorbild/heck.metal)
    float a_=atan(R.z,R.x),h_=R.y-.09-.07*sin(a_*7.+1.),w_=smoothstep(.25,.95,.5+.5*sin(a_*11.+2.*sin(a_*5.)))*(1.-smoothstep(.12,.5,length(fwidth(R))));
    vec3 hue_=mix(mix(vec3(1.75,.72,.22),vec3(.22,1.25,1.40),smoothstep(-.3,.3,sin(a_*3.+.7))),vec3(.95,.45,1.75),smoothstep(.45,.9,sin(a_*5.+3.)));
    s+=uNight*lum(uPal[8].rgb)*(vec3(1.01,.92,1.04)*smoothstep(-.7,.5,R.y)+vec3(1.25,1.02,.80)*1.2*exp(-22.*(R.y-.10)*(R.y-.10))+hue_*6.5*w_*exp(-70.*h_*h_)); }
  return s; }

// ---- standing water ----
#if defined(P_GROUND)||defined(P_RICH)||defined(P_RIVER)
vec3 mirror(vec2 g){                               // half-resolution mirror image, four taps to smooth its edges
  vec2 u=gl_FragCoord.xy/uRes+g,e=1./vec2(textureSize(uRefl,0)); return .25*(texture(uRefl,u+e*vec2(.75,.3)).rgb+texture(uRefl,u+e*vec2(-.3,.75)).rgb+texture(uRefl,u-e*vec2(.75,.3)).rgb+texture(uRefl,u-e*vec2(-.3,.75)).rgb);
}
vec3 puddle(vec2 p){                               // the skate block's own puddles. x: damp ground, y: water cover, z: depth
  if(max(abs(p.x)-92.,abs(p.y-20.)-62.)>0.) return vec3(0.); float L=-9.; for(int i=0;i<uNPud;i++){ vec4 q=uPud[i]; if(q.z>.1) L=max(L,1.-length((p-q.xy)/vec2(1.,q.w))/q.z); }
  if(L<-.7) return vec3(0.);
  L+=(nsl(p*.13,3.)-.5)*.75+(nsl(p*.43+.3,2.)-.5)*.34-.08;
  return vec3(smoothstep(-.42,.02,L)*(.75+.5*nsl(p*.9,2.)),smoothstep(.0,.11,L),clamp(L*2.2,0.,1.));
}
vec2 waves(vec2 p,float k0){                       // slope of a few crossing wavelets
  vec2 g=vec2(0.); float ph=nsl(p*.21,3.)*9.; for(int i=0;i<5;i++){ float f=float(i),a=f*2.4+.7,k=k0*(1.+f*.62); vec2 d=vec2(cos(a),sin(a)); g+=d*cos(dot(p,d)*k+uTime*sqrt(9.8*k)*.55+ph)/(1.+f*.35); } return g;
}
vec2 wakeRings(vec2 p){ vec2 g=vec2(0.); for(int i=0;i<8;i++){ vec4 q=uRip[i]; if(q.w<=0.) continue; vec2 dv=p-q.xy; float r=length(dv),x=(r-q.z*.95)/(.07+q.z*.05); g+=dv/(r+.02)*sin(x*3.)*exp(-x*x*.35)*q.w*q.w; } return g; }
#endif

// ---- rooms behind glass ----
#if defined(P_WALL)||defined(P_RICH)
vec3 pack(float h){                                // printed packaging: a handful of ink colours rather than a rainbow
  const vec3 K[10]=vec3[10](vec3(.52,.07,.05),vec3(.62,.44,.09),vec3(.60,.57,.50),vec3(.07,.14,.36),vec3(.09,.27,.12),vec3(.58,.24,.06),vec3(.25,.15,.08),vec3(.55,.48,.36),vec3(.10,.30,.34),vec3(.44,.10,.16)); return desat(K[int(fract(h)*9.99)],.88);
}
// Light of a lit room by its hash: mostly warm bulbs, some tubes, a few televisions.
vec3 bulb(float r,float office){ vec3 c=mix(mix(vec3(1.0,.62,.31),vec3(1.0,.80,.54),h11(r*31.)),vec3(.80,.94,.98),step(1.-.22-.45*office,h11(r*53.))); float tv=step(.955,h11(r*71.))*(1.-office); return mix(c,vec3(.34,.50,.95)*(.65+.35*h11(floor(uTime*3.+r*90.)+r)),tv); }
// A box room seen from its window at p (x, y across the opening, z into the building) along d. r: its hash, lit: 0 dark, 1 lights on.
vec3 roomAt(vec3 p,vec3 d,vec3 room,float r,float lit,float office){
  vec3 inv=1./(max(abs(d),vec3(1e-4))*(step(vec3(0.),d)*2.-1.)),t=max(-p*inv,(room-p)*inv); t.z=(room.z-p.z)*inv.z; float k=min(t.x,min(t.y,t.z)); vec3 h=p+d*k,c=mix(vec3(.52,.44,.34),vec3(.36,.42,.42),h11(r*91.)); c=mix(c,vec3(.58,.58,.55),office); float gl=0.;
  if(k==t.z){ c*=.85; vec2 f=abs(h.xy-vec2(room.x*(.3+.4*h11(r*7.)),1.7)); if(f.x<.42&&f.y<.30&&office<.5) c=mix(vec3(.30,.13,.09),vec3(.10,.17,.24),h11(r*13.)); c*=1.-.6*step(h.y,.82)*step(abs(h.x-room.x*.5),.9); if(office>.5) c*=1.-.45*step(h.y,1.35)*step(.3,fract(h.x*.62+r)); }
  else if(k==t.y){ if(h.y>1.6){ c=vec3(.66,.62,.54); if(office>.5){ vec2 g=abs(fract(vec2(h.x/1.6,h.z/1.9))-.5); gl=step(g.x,.36)*step(g.y,.07); } else gl=smoothstep(.20,.13,length(h.xz-room.xz*.5)); } else c=vec3(.20,.13,.08); }
  else c*=1.-.5*step(h.y,.75+.9*h11(r*3.))*step(abs(h.z-room.z*.55),.7);
  vec3 b=bulb(r,office); return c*(b*uGain*lit*(.30+.62*smoothstep(.3,3.2,h.y))*exp(-h.z*.10)+vec3(.10,.12,.16)*uPal[16].w*exp(-h.z*.22)*(1.-h.z*.12))+b*gl*lit*uGain*1.5;
}
#endif
#ifdef P_WALL
float glint(){ return 1.+1.5*uNight*smoothstep(150.,1100.,distance(vP,uCam)); }      // lit windows read brighter against the dark from afar, as they do to the eye
// The glass of one window: q runs over the opening from lo to up (metres), id its hash, V3 the view in wall space (z inwards). Rooms up close, a flat average far away.
vec3 windowCol(vec2 q,vec2 lo,vec2 up,float r,vec3 d,vec3 N,vec3 V,float sh,float fw,float lit,float office,float far){
  vec2 cq=clamp((q-lo)/(up-lo),0.,1.); float near=1.-smoothstep(.03,.09,fw); vec3 b=bulb(r,office)*glint(),in_=mix(vec3(.028,.032,.042)*uPal[16].w,b*uGain*.36,lit);
  if(near>0.&&hi) in_=mix(in_,roomAt(vec3(q.x+1.6,q.y,0.),d,vec3(3.2,3.35,office>.5?7.:4.),r,lit,office),near);
  float bl=h11(r*37.),ty=h11(r*61.),m; vec3 day=ambient(N,vP.y)*.36+uSunCol*max(dot(N,uSun),0.)*sh*.42,bc; vec3 back=b*uGain*lit*(office>.5?.20:.30);
  if(office>.5){ m=above(1.-bl*bl*.95,cq.y,fw)*step(.25,ty); bc=vec3(.60,.60,.56)*mix(.55+.45*smoothstep(0.,.4,abs(fract(q.y/.055)-.5)*2.),.80,smoothstep(.012,.035,fw)); }      // venetian blinds, down by different amounts
  else if(ty>.37){ m=step(.14,bl)*above(.08+.27*bl,abs(cq.x-.48+.045*sin(cq.y*3.+r*17.)),fw); bc=mix(vec3(.60,.56,.47),mix(vec3(.42,.47,.48),vec3(.36,.20,.15),step(.7,h11(r*17.))),h11(r*5.))*(.72+.28*sin(q.x*70.+sin(q.y*2.)*.6)*(1.-smoothstep(.01,.04,fw))); }      // curtains
  else { m=step(.22,bl)*above(.92-bl*.62,cq.y,fw); bc=mix(vec3(.62,.58,.48),vec3(.50,.52,.50),h11(r*5.)); }                                                                       // roller shades
  in_=mix(in_,bc*(day+back),m);
  vec3 mean=mix(mix(vec3(.030,.034,.044)*uPal[16].w,b*uGain*.33,lit),vec3(.5,.48,.42)*(day+back),.33); return mix(in_,mean,far);
}
#endif
#ifdef P_RICH
// A shelf bay seen face on: groups of repeated products, shelf boards with a price strip, dark gaps.
vec3 shelves(vec2 q,float rh,float seed,float f,float gaudy){
  float row=floor(q.y/rh), y=fract(q.y/rh), fy=f/rh, gx=q.x/.42+row*.37; float gi=floor(gx); vec2 id=vec2(gi+seed*17.,row); float hh=h21(id),h2=h21(id+41.3),kind=h21(id+19.);
  float u=kind<.32?.078+.02*h2:kind<.50?.070:mix(.085,.15,h2),n=floor(q.x/u),x=fract(q.x/u);
  vec3 c=mix(vec3(.46,.40,.31)*(.6+.6*h2),pack(mix(h11(floor(hh*3.)+seed*37.),hh,step(.72,h2))),step(h21(id+7.),.45+.5*gaudy));      // most goods in a shop share three colours of its own
  float near=1.-smoothstep(.012,.045,f), top=mix(.56,.86,h21(id+3.1)), stock=step(.06,h2);
  float rect=(1.-above(top,y,fy))*mix(1.,.72+.28*smoothstep(.0,.18,min(x,1.-x)),near)*stock; vec3 g=c*(.55+.45*y/top); float item=rect;
  if(near>0.){      // close by each thing has its own outline: bottles, stacked cans, cartons, bags
    float X=(x-.5)*u,Y=(y-.075)*rh,H=(top-.075)*rh,t=clamp(Y/H,0.,1.),r=u*.44,hw=r,one=h21(vec2(n,row+seed*3.)); vec3 ink=pack(fract(hh+.37)),k=c;
    if(kind<.32){ hw=r*mix(1.,.36,smoothstep(.56,.78,t)); vec3 glass=mix(c*.55,vec3(.05,.10,.04),step(.6,hh)); float lab=above(.14,t,f/H)*(1.-above(.50,t,f/H)); k=mix(glass,mix(vec3(.72,.68,.58),ink,step(.5,h2)),lab); k=mix(k,ink*.55,lab*above(.27,t,f/H)*(1.-above(.36,t,f/H))); k=mix(k,ink,above(.92,t,f/H)); }
    else if(kind<.50){ H=min(rh*.80,.232); float z=mod(Y,.116); hw=.032; k=mix(c,vec3(.74,.70,.62),above(.040,z,f)*(1.-above(.074,z,f))); k=mix(k,vec3(.50),1.-above(.007,z,f)*(1.-above(.107,z,f))); }
    else if(kind<.84){ hw=u*.475; vec2 a=vec2(abs(X)/hw,t); float art=1.-smoothstep(.0,.10+f/hw,length((a-vec2(0.,.42))*vec2(1.,1.5))-.52); k=mix(c,mix(ink,vec3(.78,.74,.64),step(.5,one*.2+h2*.8)),art*.85); k=mix(k,vec3(.82,.79,.70),above(.74,t,f/H)*(1.-above(.86,t,f/H))*step(a.x,.78)); k*=mix(1.,.62,step(.93,a.x)); }
    else { hw=u*.46*(.90+.10*sin(t*3.1))*mix(1.,.95,step(.5,fract(t*31.))*step(.90,t)); float fold=ns(vec2(q.x*9.+one*7.,q.y*13.)); k=mix(c,vec3(.80,.76,.62),(1.-smoothstep(.30,.42,length(vec2(X/hw,(t-.52)*1.4))))*.9)*(.72+.56*fold); }
    float round_=kind<.50?sqrt(max(1.-X*X/(hw*hw+1e-6),0.)):1.; k*=(.40+.60*round_)*(.88+.24*one); if(kind<.50||kind>.84) k+=vec3(.16)*exp(-pow((X+hw*.42)/(hw*.16+f),2.));
    float m=(1.-smoothstep(-f*.5,f*.5+1e-4,abs(X)-hw))*(1.-smoothstep(-f*.5,f*.5+1e-4,Y-H))*stock*step(.07,one); k*=.62+.38*smoothstep(0.,.05,Y)*(1.-.35*smoothstep(.55,1.,y));
    g=mix(g,k,near); item=mix(rect,m,near); }
  vec3 b=mix(vec3(.030,.026,.022),g,item); return mix(b,mix(vec3(.62,.60,.54),vec3(.45,.10,.06),step(.8,h21(id+5.))),(1.-above(.075,y,fy))*.8*mix(.6,1.,near));
}
// A dressed shop behind its window; the trade follows from the position along the street.
vec3 rail_(vec2 q,float seed,float f,vec3 wall){      // clothes on a rail, folded things on the board above
  float g=q.x/.085,id=floor(g),lo=.52+.34*h11(floor(id*.13)+seed); vec3 c=pack(h11(floor(id*.34)+seed*9.))*(.50+.60*mix(fract(g+.18*sin(q.y*7.+id)),.5,smoothstep(.02,.07,f)));
  c=mix(wall,c,step(lo,q.y)*step(q.y,1.52)*step(.10,h11(id+seed))); c=mix(c,vec3(.55),(1.-smoothstep(.0,.012+f,abs(q.y-1.60)))); return q.y>1.78&&q.y<2.3?shelves(q-vec2(0.,1.78),.26,seed+5.,f,.5):c;
}
vec3 interior(vec3 N,vec3 V,vec2 uv,float dist,float fw,float sh){
  vec3 R=normalize(cross(vec3(0,1,0),N)+vec3(1e-5,0.,0.)),d=vec3(dot(-V,R),-V.y,max(dot(V,N),.03)); vec3 sl=vec3(dot(uSun,R),uSun.y,-dot(uSun,N));
  float si=floor(uv.x/25.2),i=mod(si,14.); vec3 p=vec3(uv.x-si*25.2,uv.y,0.); float sd=h11(si+4.7),D=5.4+1.8*sd;
  vec3 tone=mix(vec3(1.0,.90,.74),vec3(.84,.96,1.0),step(.45,h11(si*3.+.2))); bool cool=i==3.||i==7.; float vr=i==4.||i==10.||i==11.||i==2.||i==8.?mod(floor(si/14.),4.):0.; if(cool) tone=vec3(.74,.90,1.05);
  bool records=i==1.,food=i==2.||i==8.,net=i==3.,skate=i==5.,wash=i==7.,cuts=i==12.,desk=i==6.||i==9.||i==13.; float gaudy=i==11.?1.:i==10.?.25:.6;
  vec3 wall=mix(vec3(.46,.42,.35),.30+.22*cos(6.28*(h11(si*7.7)*.35+vec3(0.,.12,.25))),.55); if(net) wall=vec3(.07,.08,.15); if(cuts) wall=vec3(.50,.52,.52);
  float tb=D/d.z,ty=d.y>0.?(3.0-p.y)/d.y:-p.y/min(d.y,-1e-4),tx=d.x<0.&&p.x>2.6?(2.6-p.x)/min(d.x,-1e-4):1e4; float k=min(tb,min(ty,tx)); vec3 h=p+d*k,c; float glow=0.;
  float f=fw*(dist+k)/dist;
  if(k==tb){ vec2 q=h.xy; c=wall;                  // back wall, dressed for the trade
    if(records){ vec2 g=q/.36; vec2 id=floor(g); vec2 e=abs(fract(g)-.5); vec3 s=pack(h21(id+si))*mix(.35,1.2,h21(id+9.)); s=mix(s,pack(h21(id+27.)),step(length(fract(g)-.5),.2)); c=mix(wall,s,(1.-above(.43,max(e.x,e.y),f/.36))*step(1.0,q.y)*(1.-above(2.52,q.y,f))); if(q.y<1.) c=shelves(q,.33,sd,f,.9); }
    else if(skate){ float g=q.x/.27; vec2 e=vec2(abs(fract(g)-.5)*.27,abs(q.y-1.75)); float dk=length(max(vec2(e.x,e.y-.30),0.))-.095; vec3 s=pack(h11(floor(g)*1.7+si)); s=mix(s,pack(h11(floor(g)*3.1+4.)),step(abs(q.y-1.75),.14)); c=mix(wall,s,smoothstep(f,0.,dk)); if(q.y<1.05) c=shelves(q,.35,sd,f,.4); }
    else if(food&&vr==1.){ vec2 g=vec2(q.x/1.15,q.y); vec2 id=vec2(floor(g.x),3.),e=abs(vec2((fract(g.x)-.5)*1.15,q.y-1.72)); float fr=max(e.x-.20-.12*h21(id+si),e.y-.27); c=mix(pack(h11(si*8.7)),vec3(.48,.34,.22),.55)*.85; c=mix(c,mix(pack(h21(id+sd))*(.4+.7*fract(q.x*1.3+q.y)),vec3(.52,.40,.20),step(-.045,fr)),step(fr,0.));      // a dining room: panelling and pictures
      if(q.y<1.) c=vec3(.19,.105,.055)*(1.-.4*step(.93,fract(q.x/.45))*(1.-smoothstep(.02,.05,f)))*(q.y>.93?1.7:1.); }
    else if(food&&vr==3.){ float x=q.x/.115,b=floor(x),r=floor(q.y/.40),y=fract(q.y/.40),a=h21(vec2(b+si*3.,r)),bw=y<.42+.12*a?.34:.12; c=vec3(.17,.09,.05); if(q.y>1.2&&q.y<2.4){ c=vec3(.95,.52,.20)*(.45+.55*y); glow=.55; float s=step(y,.62+.18*a)*step(.12,a)*mix(step(abs(fract(x)-.5),bw),.55,smoothstep(.03,.08,f)); c=mix(c,mix(vec3(.05,.10,.04),vec3(.22,.07,.02),h21(vec2(b,r+9.)))*(.6+a),s); glow*=1.-s; if(y<.07){ c=vec3(.10,.055,.03); glow=0.; } } }      // a bar: bottles in front of a lit wall
    else if(food){ if(q.y>1.75&&q.y<2.5){ vec2 g=vec2(fract(q.x/1.3),(q.y-1.75)/.75); glow=step(.03,g.x)*step(g.x,.97); c=mix(mix(vec3(.75,.70,.58),vec3(.12,.11,.10),step(.5,h11(si*2.3))),pack(h11(si*5.1)),step(.8,g.y)); float tx1=step(.45,h21(vec2(floor(q.x/.05),floor(g.y*9.))))*step(.3,fract(g.y*9.))*step(g.y,.78); c=mix(c,vec3(.90,.86,.74)-c*.98,.75*mix(tx1,.35,smoothstep(.02,.06,f))); } else if(q.y<1.75){ vec3 tile=sd<.3?vec3(.42,.42,.40):mix(pack(h11(si*8.7)),vec3(.50,.47,.40),.35); c=mix(tile*(1.-.3*max(step(.92,fract(q.x/.2)),step(.92,fract(q.y/.2)))*(1.-smoothstep(.01,.03,f))),vec3(.10,.10,.10),step(abs(fract(q.x/1.7)-.5),.32)*step(.7,q.y)*step(q.y,1.5)); if(abs(fract(q.x/1.7)-.5)<.25&&q.y>.95&&q.y<1.1) { c=vec3(1.0,.42,.10); glow=.8; } } }
    else if(net){ c=wall*(.7+.6*q.y/3.); vec2 g=vec2(fract(q.x/2.4)-.5,q.y-2.); glow=step(length(g*vec2(2.4,1.)),.34)*step(.27,length(g*vec2(2.4,1.))); c=mix(c,vec3(.15,.75,.85),glow); }
    else if(wash){ vec2 g=vec2(fract(q.x/.74)-.5,q.y-(q.y>1.05?1.55:.52)); vec2 e=abs(g)*vec2(.74,1.); float r=length(g*vec2(.74,1.)); c=q.y<2.1?mix(vec3(.55,.57,.58),vec3(.60),step(r,.24)):wall; c=mix(c,vec3(.035,.05,.06),step(r,.19)); c*=1.-.6*step(.345,e.x); }
    else if(cuts){ vec2 e=abs(vec2(fract(q.x/1.8)-.5,(q.y-1.65)/1.8))*1.8; c=mix(wall,vec3(.20,.24,.27)+.12*step(.3,fract((q.x+q.y)*.9)),step(e.x,.55)*step(e.y,.55)); if(q.y<.95&&q.y>.8) c=vec3(.10,.08,.07); }
    else if(i==0.){ if(q.y<2.15){ float g=fract(q.x/.78); c=shelves(q,.36,sd,f,1.)*vec3(1.1,1.25,1.4); glow=.45; c=mix(c,vec3(.10,.10,.11),step(abs(g-.5),.5)*step(.455,abs(g-.5))); } else if(q.y<2.45){ c=vec3(.55,.05,.05); glow=.5; } }
    else if(desk&&i!=9.){ vec2 g=q/vec2(.24,.30); vec2 id=floor(g),e=abs(fract(g)-.5); c=mix(wall*.8,pack(h21(id+si)),step(max(e.x*1.2,e.y),.34)*step(1.,q.y)*step(q.y,2.4)*step(.2,h21(id+2.))); }
    else if(vr==1.) c=rail_(q,sd,f,wall);
    else if(vr==2.){ vec2 g=q/vec2(.72,.62)+vec2(0.,.12); vec2 id=floor(g),e=abs(fract(g)-.5)*vec2(.72,.62); float fr=max(e.x-.16-.12*h21(id+si),e.y-.20); c=mix(wall,mix(pack(h21(id+sd))*(.5+.7*fract(q.x*1.3+q.y)),vec3(.62,.56,.42),step(-.035,fr)),step(fr,0.)*step(1.,q.y)*step(q.y,2.6)); if(q.y<.95) c=shelves(q,.31,sd,f,gaudy); }
    else c=q.y<2.3?shelves(q,.36,sd,f,gaudy):wall;
    c*=mix(1.,.45,smoothstep(1.6,3.,abs(fract(q.x/6.3+sd)-.5)*6.3)*.6); }
  else if(k==ty){ if(d.y>0.){ c=vec3(.34,.33,.30); vec2 g=vec2(fract(h.x/1.9)-.5,fract(h.z/1.7)-.5); float s=smoothstep(.42+f,.40,abs(g.x))*(1.-smoothstep(.045,.05+f,abs(g.y))); glow=s*2.6; c=mix(c,vec3(.48+.52*uNight),s); }
    else { vec2 g=floor(h.xz/.4); c=mix(vec3(.24,.21,.17),vec3(.33,.30,.26),mod(g.x+g.y,2.)*step(f,.2)*step(.35,sd)); } }
  else c=h.y<2.2&&!net&&!cuts&&!food?(vr==1.?rail_(h.zy,sd+3.,f,wall*.8):shelves(h.zy,.36,sd+3.,f,gaudy)):wall*.8;
  // an island or counter part way in gives the parallax that sells the depth
  float zc=desk||food?2.1:2.5,hc=food||desk?1.08:net?1.2:records?.98:wash?.55:cuts?1.15:1.38, tc=zc/d.z; vec3 q=p+d*tc; float px=net?1.15:cuts?1.8:desk||food?30.:3.1, gx=fract(q.x/px), gw=net||cuts?.62:desk||food?1.:.72; bool dine=food&&vr==1.,bar_=food&&vr==3.; if(dine){ px=1.75; gx=fract(q.x/px); }
  if(tc<k&&q.y<hc&&gx<gw){ float ff=fw*(dist+tc)/dist,gl=0.; vec2 u=vec2(gx*px,q.y); vec3 ci=vec3(.03); bool on=true;
    if(net){ vec2 e=abs(vec2(u.x-.36,q.y-.98)); if(q.y>.74){ on=max(e.x-.21,e.y-.18)<0.; ci=vec3(.42,.40,.35); if(e.x<.165&&e.y<.13){ ci=mix(vec3(.10,.30,.75),vec3(.35,.70,.90),h21(vec2(floor(q.x/px),floor(uTime*.4)))); gl=1.4; } } else if(q.y>.70) ci=vec3(.34,.24,.15); }
    else if(cuts){ float e=abs(u.x-.5); on=q.y>.45?e<.24:e<.09; ci=q.y>.45?vec3(.30,.03,.025):vec3(.45); }
    else if(records) ci=q.y>.70?mix(pack(h11(floor(q.x/.05)+si)),vec3(.32,.24,.17),smoothstep(.02,.06,ff)):vec3(.20,.13,.075)*(q.y<.12?.3:1.);
    else if(dine){ float tx_=abs(u.x-.54),cx=abs(u.x-1.40); bool tb_=tx_<.52&&q.y<.78&&(q.y>.50||tx_<.05); on=tb_||(cx<.19&&q.y<.95&&(q.y>.42||cx>.155)); ci=!tb_?vec3(.17,.09,.05)*(.75+.5*step(.12,fract(u.y/.11))):q.y>.50?mix(vec3(.60,.56,.48),pack(h11(si*3.9)),.55*step(.5,fract(q.x/.13))*step(ff,.08))*(q.y>.74?1.15:.8):vec3(.05); }
    else if(bar_) ci=q.y>1.02?vec3(.42,.24,.12):vec3(.20,.11,.06)*(1.-.45*step(.94,fract(q.x/.6)))*(q.y<.12?.4:1.);
    else if(food||desk){ ci=q.y>1.02?vec3(.50,.48,.44):mix(pack(h11(si*3.9)),vec3(.42,.40,.36),desk?.8:step(.6,sd)); if(q.y>.55&&q.y<1.&&food){ ci=mix(vec3(.10,.09,.08),vec3(.62,.40,.16),step(h21(vec2(floor(q.x/.28),1.)),.75)*step(abs(fract(q.x/.28)-.5),.4)*step(q.y,.78)); gl=.4; } ci*=q.y<.1?.3:1.; }
    else if(wash) ci=vec3(.52,.24,.05)*(q.y>.42?1.:.12);
    else if(vr==1.){ ci=rail_(vec2(q.x,q.y+.22),sd+1.,ff,vec3(.03)); on=q.y>.3; } else ci=shelves(vec2(q.x,q.y+.02),.34,sd+1.,ff,gaudy);
    if(on){ c=ci; glow=gl; h=q; k=tc; } }
  if(dine&&tc<k&&q.y>1.9&&q.y<3.&&abs(gx*px-.54)<(q.y>2.12?.012:.09+.55*(2.12-q.y))){ c=q.y>2.12?vec3(.04):vec3(1.,.66,.30); glow=q.y>2.12?0.:1.5; h=q; k=tc; }      // a lamp over every table
  // goods in the window itself, standing on the sill in daylight
  if(!net&&!wash&&!cuts&&!dine&&!bar_){ float tw=.42/d.z; vec3 w=p+d*tw; float g=w.x/.62; vec2 id=vec2(floor(g),si); float a=h21(id),bw=mix(.10,.24,h21(id+3.)),bh=.62+mix(.12,.50,h21(id+5.)); if(tw<k&&a>.42&&w.y<bh&&abs(fract(g)-.5)*.62<bw){ vec2 e=vec2(abs(fract(g)-.5)*.62/bw,(w.y-.6)/(bh-.6)); c=pack(h21(id+8.)); c=mix(c,pack(h21(id+13.)),step(.42,e.y)*step(e.y,.74)*step(e.x,.78)); c*=.75+.25*e.y; h=w; k=tw; glow=0.; } }
  float sy=h.y+uSun.y*h.z/max(-sl.z,.05); float beam=sl.z<0.&&h.z>.05?step(.62,sy)*step(sy,2.7)*sh:0.; if(h.z<.05) beam=0.;
  float lit_=smoothstep(.01,.32,uNight);
  vec3 light=tone*uGain*lit_*(.34+.50*smoothstep(-.2,3.,h.y))*mix(1.,.66,h.z/D)
            +vec3(.24,.26,.30)*uPal[16].w*(.18+.82*exp(-h.z*.9))+uSunCol*beam*.42;
  return c*(light+tone*uGain*glow*.80*lit_);
}
// ---- moving pictures on the big screens. u: 0..1 each way, a: width over height ----
float word(vec2 q,float k,float w){ q=q/vec2(w,w*.25)+.5; if(min(q.x,q.y)<0.||max(q.x,q.y)>1.) return 0.; return texture(uWords,vec2((mod(k,4.)+q.x)*.25,.25+(floor(k*.25)+1.-q.y)*.125)).r; }       // printed word k centred on the origin, w wide and a quarter as high
float ticker(float x,float y,float row,float sp){ return y<0.||y>1.?0.:texture(uWords,vec2(fract(x/32.+uTime*sp),(row+1.-y)/16.)).r; }    // x in letter heights
float blob(vec2 p,vec2 c,vec2 r){ return length((p-c)/r)-1.; }
float seg(vec2 p,vec2 a,vec2 b,float w){ vec2 e=b-a; return length(p-a-e*clamp(dot(p-a,e)/dot(e,e),0.,1.))-w; }
float dancer(vec2 p,float b){                    // distance to a figure dancing on the spot; b: the beat
  float s=sin(b),k=abs(sin(b*.5)),z=.05*s; vec2 h=vec2(z,-.06+.03*k),sl=h+vec2(-.085-z,.20),sr=h+vec2(.085-z,.20),el=sl+vec2(-.13,.05+.10*s),er=sr+vec2(.13,.05-.10*s),kl=h+vec2(-.12-.04*s,-.16+.05*k),kr=h+vec2(.12-.05*s,-.17),fl=vec2(-.15,-.40+.06*max(s,0.)),fr=vec2(.14,-.40+.06*max(-s,0.));
  float d=min(blob(p,h+vec2(-z*.6,.33),vec2(.070,.085))*.07,seg(p,h+vec2(0.,.02),h+vec2(-z*.8,.17),.090)); d=min(d,min(seg(p,h,kl,.066),seg(p,h,kr,.066))); d=min(d,min(seg(p,kl,fl,.048),seg(p,kr,fr,.048))); d=min(d,min(seg(p,fl,fl+vec2(-.05,-.005),.034),seg(p,fr,fr+vec2(.05,-.005),.034)));
  d=min(d,min(seg(p,sl,el,.038),seg(p,sr,er,.038))); return min(d,min(seg(p,el,el+vec2(.02+.05*s,.15),.030),seg(p,er,er+vec2(-.02+.05*s,.14),.030)));
}
vec3 screenCol(int ch,vec2 u,float a,float seed){
  vec2 p=(u-.5)*vec2(a,1.); float t=uTime,m=min(a,1.); vec3 c=vec3(0.); p/=m;
  if(ch==0){ vec2 q=vec2(u.x*a,fract(u.y*3.)); float r=floor(u.y*3.); float s=ticker(q.x*3.*1.3,(q.y-.16)*1.45,r,.010+.004*r); vec3 k=r<.5?vec3(1.,.55,.06):r<1.5?vec3(.95,.16,.10):vec3(.25,.95,.35); c=vec3(.012)+k*s; }
  else if(ch==1){ float b=floor(u.x*7.); c=vec3(step(b,1.)+step(4.,b)*step(b,5.),step(b,3.),1.-mod(b,2.)); c=u.y<.25?vec3(.03+.9*step(.4,u.x)*step(u.x,.6)):c*.75; c=mix(c,vec3(1.),smoothstep(.02,.0,abs(u.y-fract(t*.21)))*.5); }
  else if(ch==2){ float g=.5+.5*sin(t*.8); c=mix(vec3(.55,.02,.02),vec3(.95,.12,.03),u.y+.25*sin(p.x*3.+t)); vec2 q=p*mat2(cos(.12*sin(t)),sin(.12*sin(t)),-sin(.12*sin(t)),cos(.12*sin(t))); float w=.115-.055*smoothstep(.02,.20,q.y)+.02*smoothstep(-.10,-.25,q.y); float b=max(abs(q.x)-w,abs(q.y+.02)-.36); float sh=.35+.65*smoothstep(-w,w,q.x)*smoothstep(w,.2*w,q.x)*1.4; vec3 gl=vec3(.20,.06,.02)*sh+vec3(.7,.5,.4)*smoothstep(.012,.0,abs(q.x+w*.55)); gl=mix(gl,vec3(.95,.93,.88)*sh,step(abs(q.y+.08),.075)); c=mix(c,gl,step(b,0.)); vec2 bb=fract(vec2(p.x*7.,p.y*7.-t*.7))-.5; c+=.25*step(length(bb),.09)*step(.7,h21(floor(vec2(p.x*7.,p.y*7.-t*.7)))); c=mix(c,vec3(1.,.95,.85),word(p-vec2(0.,.40+.01*g),0.,.80)); }
  else if(ch==3){ float A=max(a,1.),nb=floor(A/.72+.5),bw=A/nb,i=floor((p.x+A*.5)/bw),b=t*7.5+i*2.1,k=clamp(1./a,1.,1.55),n=mod(floor(t*.4)+i,3.); vec3 bg=n<.5?vec3(.90,.36,.12):n<1.5?vec3(.10,.52,.56):vec3(.80,.62,.14); p.x-=(i+.5)*bw-A*.5; p/=k; c=bg*(1.05-.45*length(p))*(1.+.16*step(.5,fract(length(p-vec2(0.,.06))*4.5-t*.9))); c=mix(c,bg*.42,smoothstep(-.405,-.41,p.y));      // a dancer in each band of colour, over spreading rings, with two echoes of the step before
    c=mix(c,c*.72,step(dancer(p-vec2(-.17,0.),b-1.1),0.)); c=mix(c,c*.72,step(dancer(p-vec2(.17,0.),b-1.1),0.)); c=mix(c,vec3(.012,.010,.016),step(dancer(p,b),0.)); vec2 h=vec2(.02*sin(b),.27+.03*abs(sin(b*.5))); c=mix(c,vec3(1.,.93,.80),step(abs(blob(p,h,vec2(.085,.098)))-.09,0.)*step(h.y,p.y)); c=mix(c,vec3(1.,.93,.80),step(min(blob(p,h+vec2(-.078,-.008),vec2(.020,.034)),blob(p,h+vec2(.078,-.008),vec2(.020,.034))),0.)); c=mix(c,vec3(1.),word(p-vec2(0.,-.46),1.,.42)); }
  else if(ch==4){ c=vec3(.01,.02,.05)+vec3(.02,.06,.12)*max(pline(u.x*12.,.03,.02),pline(u.y*7.,.03,.02)); float x=u.x+t*.03,y=.30+.42*nsl(vec2(x*.11,.37+seed),1.)+.10*nsl(vec2(x*.7,.7),0.); vec3 k=mix(vec3(.95,.15,.10),vec3(.2,.95,.35),step(.5,nsl(vec2(floor(x*8.)/8.*.11+.1,.37+seed),1.))); c+=k*(smoothstep(.02,.004,abs(u.y-y))+.22*step(u.y,y)*step(.17,u.y)); if(u.y<.15) c=vec3(.5,.04,.03)+ticker(u.x*a*7.,(u.y-.02)*8.5,3.,.012); }
  else if(ch==5){ c=mix(vec3(.90,.40,.02),vec3(.95,.70,.05),u.y); c=mix(c,vec3(1.,.9,.3),.45*step(.5,fract((p.x+p.y*.5)*3.-t*.4))); vec2 q=p-vec2(.03*sin(t*2.),.02+.05*abs(sin(t*2.))); float so=max(abs(q.x)-.36,abs(q.y+.13)-.030),up_=max(max(q.y-.10+.55*max(q.x+.02,0.),-q.y-.10),abs(q.x)-.34); up_=min(up_,max(abs(q.x+.24)-.10,abs(q.y-.04)-.13)); c=mix(c,vec3(.10,.14,.55),step(up_,0.)); c=mix(c,vec3(.98),step(so,0.)); float sw=abs(q.y+.02-.35*(q.x+.05)*(q.x+.05)-.02)-.022*(1.-smoothstep(-.2,.3,q.x)); c=mix(c,vec3(.95,.2,.1),step(max(sw,abs(q.x)-.22),0.)*step(up_,0.)); c=mix(c,vec3(.10,.08,.12),word(p-vec2(0.,-.36),2.,.85)); }
  else if(ch==6){ c=mix(vec3(.02,.10,.35),vec3(.10,.45,.75),u.y)+.10*sin(length(p-vec2(-.2,0.))*30.-t*4.); vec2 q=p-vec2(-.18,-.02); float bd=min(max(abs(q.x)-.11,abs(q.y+.14)-.15),max(abs(q.x)-.11,abs(q.y-.17)-.15)); c=mix(c,vec3(.72,.75,.80)*(.8+.3*q.y),step(bd,0.)); c=mix(c,mix(vec3(.15,.75,.35),vec3(.95,.8,.2),step(.5,fract(t*.5+q.y*3.))),step(max(abs(q.x)-.08,abs(q.y-.18)-.10),0.)); vec2 kp=abs(fract((q-vec2(-.09,-.27))/vec2(.06,.052))-.5); c=mix(c,vec3(.10,.12,.2),step(max(kp.x,kp.y),.34)*step(max(abs(q.x)-.09,abs(q.y+.16)-.11),0.)); c=mix(c,vec3(1.),word(p-vec2(.22,.10),3.,.42)+word(p-vec2(.22,.0),4.,.42)); }
  else if(ch==7){ c=mix(vec3(.02,.06,.20),vec3(.06,.18,.42),u.y)*(.8+.4*step(.5,fract(p.x*3.+t*.05))); float hd=blob(p,vec2(-.05+.006*sin(t*2.3),.12),vec2(.105,.135)); float bd=max(blob(p,vec2(-.05,-.34),vec2(.30,.32)),0.); c=mix(c,vec3(.08,.08,.12),step(bd,0.)); c=mix(c,vec3(.9),step(max(abs(p.x+.05)-.05,abs(p.y+.09)-.07),0.)); c=mix(c,vec3(.7,.1,.08),step(max(abs(p.x+.05)-.018,abs(p.y+.11)-.09),0.)); c=mix(c,vec3(.80,.55,.42),step(hd,0.)); c=mix(c,vec3(.16,.09,.05),step(hd,0.)*step(.175,p.y)); c=mix(c,vec3(.35,.08,.07),step(blob(p,vec2(-.05,.055),vec2(.032,.006+.012*abs(sin(t*9.)*sin(t*3.1)))),0.)); if(u.y<.24){ c=u.y>.13?vec3(.75,.05,.05):vec3(.93); c=mix(c,u.y>.13?vec3(1.):vec3(.05),u.y>.13?word(vec2(u.x*a-.30,u.y-.185),5.,.55):ticker(u.x*a*10.,(u.y-.015)*9.5,1.,.010)); } }
  else if(ch==8){ float n=22.,i=floor(u.x*n),e=.18+.70*nsl(vec2(i*.071,t*.35),0.)*(.6+.5*abs(sin(t*4.+i*.4))); vec3 k=.5+.5*cos(6.28*(u.y*.6+t*.1+vec3(0.,.33,.67))); c=k*step(u.y,e)*step(.14,fract(u.x*n))*step(.2,fract(u.y*26.)); c+=k.zxy*.12; }
  else if(ch==9){ if(abs(u.y-.5)<.36){ float n=nsl(p*.22+vec2(t*.012,-t*.02),1.),f=nsl(p*.5+n*.3-vec2(0.,t*.05),0.); c=mix(vec3(.02,.01,.03),vec3(1.0,.42,.08),smoothstep(.35,.75,f+.25-length(p)*.6))+vec3(1.,.9,.6)*pow(max(1.-length(p*vec2(1.,1.6))*1.6,0.),3.)*(.7+.3*sin(t*13.)); c=mix(c,vec3(1.),word(p,6.+step(.5,fract(t*.2)),.90)*smoothstep(0.,.2,abs(fract(t*.2+.5)-.5))); } }
  else if(ch==10){ float hr=floor(uPal[17].w),mi=floor(fract(uPal[17].w)*60.); vec2 q=p*vec2(5.2,3.1)+vec2(2.6,.0); float i=floor(q.x); if(i>=0.&&i<5.&&abs(q.y)<.75){ float dg=i<.5?floor(hr/10.):i<1.5?mod(hr,10.):i<2.5?-1.:i<3.5?floor(mi/10.):mod(mi,10.); vec2 g=vec2(fract(q.x)-.5,q.y); if(dg<-.5) c=vec3(1.,.25,.05)*step(length(vec2(g.x,abs(g.y)-.25)),.09); else { int s=int[10](0x77,0x12,0x5D,0x5B,0x3A,0x6B,0x6F,0x52,0x7F,0x7B)[int(dg)]; float w=.075,o=0.; vec2 e=abs(g); 
        o=max(o,float((s>>6)&1)*step(abs(g.y-.6),w)*step(e.x,.26)); o=max(o,float((s>>5)&1)*step(abs(g.x+.33),w)*step(abs(g.y-.3),.24)); o=max(o,float((s>>4)&1)*step(abs(g.x-.33),w)*step(abs(g.y-.3),.24)); o=max(o,float((s>>3)&1)*step(abs(g.y),w)*step(e.x,.26)); o=max(o,float((s>>2)&1)*step(abs(g.x+.33),w)*step(abs(g.y+.3),.24)); o=max(o,float((s>>1)&1)*step(abs(g.x-.33),w)*step(abs(g.y+.3),.24)); o=max(o,float(s&1)*step(abs(g.y+.6),w)*step(e.x,.26)); c=vec3(1.,.25,.05)*o; } } c+=vec3(.03,.01,.01); }
  else if(ch==11){ float hz=.06; c=u.y>.5+hz?mix(vec3(1.,.45,.15),vec3(.15,.12,.45),(u.y-.5)*2.):vec3(.05); if(u.y>.5+hz) c=mix(c,vec3(1.,.85,.4),smoothstep(.16,.15,length(p-vec2(0.,.16)))); if(u.y<.5+hz){ float z=.12/(.5+hz-u.y+.01),x=p.x*z; c=mix(vec3(.05,.05,.06),vec3(.9,.8,.3),step(abs(x),.03)*step(.5,fract(z*1.5+t*3.))); c=mix(c,vec3(.12,.05,.14),step(.55,abs(x))); } vec2 q=p-vec2(.03*sin(t*.9),-.20+.004*sin(t*21.)); float b=min(max(abs(q.x)-.25,abs(q.y)-.055),max(abs(q.x)-.17+max(q.y-.06,0.)*.7,abs(q.y-.10)-.055)); c=mix(c,vec3(.80,.05,.03),step(b,0.)); c=mix(c,vec3(1.,.1,.05)*1.5,step(max(abs(abs(q.x)-.18)-.05,abs(q.y-.01)-.017),0.)); c=mix(c,vec3(.02),step(max(abs(abs(q.x)-.17)-.05,abs(q.y+.075)-.03),0.)); c=mix(c,vec3(1.),word(p-vec2(0.,.40),8.,.75)); }
  else if(ch==12){ c=mix(vec3(.03,.02,.05),vec3(.45,.22,.30),smoothstep(.0,1.,u.x+.3*sin(u.y*3.+t*.4))); float f=blob(p,vec2(.14,.06),vec2(.20,.29)); f=min(f,seg(p,vec2(.16,-.2),vec2(.22,-.5),.09)); f=min(f,max(blob(p,vec2(-.055,.05),vec2(.045,.05)),0.)); c=mix(c,vec3(.02,.01,.02),step(f,0.)*.95); c=mix(c,vec3(.95,.70,.35),step(max(abs(p.x+.22)-.055,abs(p.y+.17)-.09),0.)*(.6+.5*smoothstep(-.28,-.17,p.x))); c=mix(c,vec3(.95,.85,.7),word(p-vec2(0.,-.40),9.,.6)); }
  else if(ch==13){ c=mix(vec3(.95,.70,.05),vec3(.90,.35,.02),length(p)*1.4); c=mix(c,vec3(1.,.85,.2),.4*step(.5,fract(atan(p.y,p.x)*1.91+t*.08))); vec2 q=p-vec2(0.,-.02); float o=.03*abs(sin(t*2.2)); 
    c=mix(c,vec3(.72,.38,.12),step(max(blob(q,vec2(0.,.06+o*2.),vec2(.30,.20)),-(q.y-.06-o*2.)),0.)); c=mix(c,vec3(.25,.65,.12),step(abs(q.y-.035-o*1.4-.012*sin(q.x*40.))-.018,0.)*step(abs(q.x),.32)); c=mix(c,vec3(.98,.75,.05),step(max(abs(q.y+.005-o)-.016,abs(q.x)-.30),0.)); c=mix(c,vec3(.28,.12,.05),step(max(abs(q.y+.055-o*.5)-.035,abs(q.x)-.29),0.)); c=mix(c,vec3(.75,.42,.15),step(max(abs(q.y+.14)-.045,abs(q.x)-.28),0.)); c=mix(c,vec3(.75,.05,.03),word(p-vec2(0.,.38),10.,.85)); }
  else if(ch==14){ float n=nsl(p*.12+vec2(t*.01,0.),2.),k=sin(p.x*5.+n*14.+t)+sin(p.y*6.-n*11.+t*.7); c=.5+.5*cos(k*1.5+vec3(0.,1.6,3.2)+t*.3); c*=c; c=mix(c,vec3(1.),word(p,11.,.80)*smoothstep(.1,.3,fract(t*.1))); }
  else { vec2 q=floor(p*56.); c=vec3(.01,.01,.04)+.5*step(.992,h21(q+floor(t*.5))); vec2 g=q-vec2(floor(sin(t*.6)*8.),4.); vec2 k=floor(g/vec2(12.,10.)); vec2 e=mod(g,vec2(12.,10.)); if(abs(k.x+.5)<2.&&k.y>=0.&&k.y<2.){ float x=abs(e.x-5.),y=e.y,fr=step(.5,fract(t*1.5)); bool on=(y==3.||y==4.)&&x<6.||y==5.&&x<5.&&x!=2.||y==6.&&x<4.||y==7.&&x==3.||y==2.&&(fr>.5?x==2.:x==4.)||y==1.&&(fr>.5?x==4.:x==1.); if(on) c=k.y<.5?vec3(.3,1.,.4):vec3(1.,.4,.9); } float sx=floor(sin(t*1.1)*16.); if(q.y>-22.&&q.y<-18.&&abs(q.x-sx)<(q.y<-20.?5.:1.5)) c=vec3(.3,.8,1.); if(q.x==sx&&mod(q.y+22.-floor(t*40.),44.)<3.&&q.y>-18.) c=vec3(1.,1.,.4); c=mix(c,vec3(1.,.9,.3),word(p-vec2(0.,.42),12.,.5)); }
  return c;
}
#endif

// Inside a vehicle lamp. uv: metres from the bulb. x: prism brightness, y: glint of the reflector cells, z: shade towards the housing. The pattern lies 14 mm behind the skin.
vec3 lampLens(vec2 uv,vec3 N,vec3 V,bool jewel){
  vec2 a=dFdx(uv),b=dFdy(uv); vec3 px=dFdx(vP),py=dFdy(vP); float d=a.x*b.y-a.y*b.x; d=abs(d)<1e-12?1e-12:d; vec3 T=(px*b.y-py*a.y)/d,B=(py*a.x-px*b.x)/d;
  float nv=max(abs(dot(N,V)),.30); vec2 q=uv-vec2(dot(V,T),dot(V,B))*(.014/nv); float fw=max(length(a),length(b)),r=length(q);
  float ring=mix(.5,.5+.5*cos(r*1257.),smoothstep(.0040,.0014,fw)),disc=smoothstep(.034,.031,r);
  if(jewel){  // a round lens of the fifties (vorbild/heck.metal): honeycomb in the middle, rings, a fluted rim
    r=length(uv-(uv-q)*.3); float s=smoothstep(.0040,.0014,fw),core=smoothstep(.0245,.0235,r),rim=smoothstep(.0600,.0620,r); vec2 g=uv/.0034; g.x+=.5*mod(floor(g.y),2.); vec2 e=abs(fract(g)-.5);
    float k=mix(mix(.35+.85*mix(.5,.5+.5*cos(r*1496.),s),.30+.55*mix(.6,1.-smoothstep(.25,.5,max(e.x,e.y)),s),core),.45+.5*mix(.5,.5+.5*cos(atan(uv.y,uv.x)*90.),s),rim);
    return vec3(k*(1.-.5*(smoothstep(.0012+fw,.0003,abs(r-.0240))+smoothstep(.0014+fw,.0004,abs(r-.0610)))),0.,mix(.55,1.,smoothstep(.085,.05,r))); }
  vec2 c=q/.0065; c.x+=.5*mod(floor(c.y),2.); vec2 ic=floor(c),fc=fract(c)-.5; float seen=smoothstep(.0052,.0016,fw),cell=mix(.5,h21(ic+7.),seen)*(1.-.45*seen*smoothstep(.30,.50,max(abs(fc.x),abs(fc.y))));
  float bowl=.55+.45*smoothstep(.10,.0,r); return vec3(mix(cell,mix(.42,1.,ring),disc)*bowl,pow(cell,6.)*(1.-disc)*seen,mix(.55,1.,smoothstep(.13,.02,r))); }
void main(){
  vec3 geom=cross(dFdx(surfacePoint()),dFdy(surfacePoint())); vec3 Ng=normalize(dot(geom,geom)>1.e-22?geom:vN.xyz); vec3 V=uCam-vP; float dist=length(V); V/=dist; if(dot(Ng,V)<0.) Ng=-Ng;
  vec3 N=normalize(vN.xyz); if(dot(N,Ng)<0.) N=-N; vec3 smoothN=N;
  int id=vId&255;
  // These are the exact inputs admitted by famOf. Express the range here
  // so the shader compiler can eliminate unrelated material paths.
#ifdef P_SHELL
  id=17;
#endif
#ifdef P_TRIM
  id=id==7?7:0;
#endif
#ifdef P_PROP
  id=id==8?8:id==9?9:id==16?16:id==20?20:id==21?21:id==23?23:24;
#endif
#if defined(P_PIER)||defined(P_FIBRE)
  id=31;
#endif
#ifdef P_ACTOR
  id=id==11?11:id==18?18:31;
#endif
#ifdef P_GROUND
  id=id==2?2:id==3?3:id==19?19:15;
#endif
#ifdef P_WALL
  id=id==1?1:id==4?4:id==14?14:id==28?28:29;
#endif
  float par=float((vId>>8)&255)/255.; vec3 alb=vC.rgb; float rough=vC.a, metal=0., em=float((vId>>16)&255)/255.*8.*uGain, alpha=1., spec=.04, clear=0., wrap=0.; float heldSteel=0.,self=0.,cut=1.; bool worn=false; vec4 hairT=vec4(0.); vec3 emi=alb*em; vec2 uv=vUV; vec3 wet=vec3(0.),film=vec3(0.); float heroAO=1.,heroThick=.05;
#ifdef P_BASE
  // Test-only matte paper. Avoid the facade shader treating it as masonry.
  if(uPal[0].w>.5 && id==0 && ((vId>>8)&255)==254){
    float floorLight=1.;
    if(N.y>.01) floorLight=groundContact(vP,N,shadowAt(vP,N,3.8));
    oC=out_(vec3(.270,.268,.275)*(.122+.278*floorLight*(.86+.14*N.y)),0.);
    return;
  }
#endif
  vec2 f2=max(abs(dFdx(uv)),abs(dFdy(uv)))+1e-6, fp=max(abs(dFdx(vP.xz)),abs(dFdy(vP.xz))); float fw=max(f2.x,f2.y), fg=max(fp.x,fp.y);     // pixel footprint in uv and on the ground
  float close=1.-smoothstep(.008,.05,fw);
#ifdef P_PROP
  // Sunny timber, cut ends, split cedar, masonry, brick and painted trim.
  // The normal scene uses the other finishes. A separate side light picks
  // up the detail under the eaves while the meadow stays backlit.
  int cabinMat=(vId>>8)&255;
  if(uSky.w<0. && id==8 && cabinMat>=118 && cabinMat<=128) {
    vec3 P=vK;
    vec3 L=normalize(vec3(.48,.78,-.79));
    float nd=dot(N,L);
    vec3 tc=(uSh[3]*vec4(vP+N*.009,1.)).xyz*.5+.5;
    float sunlit=shadowTap(tc-vec3(0.,0.,.000009),3.,mat2(1.48,.41,-.41,1.48));
    float ao=1.,fiber=0.;
    vec2 g=uv;
    if(cabinMat==123) g=vec2(P.y,abs(vN.z)>.8?P.x:P.z);
    if(cabinMat==120) g=vec2(P.y,P.z+P.x);
    float coarse=ns(g*.45)-.5;
    // Open sky is occluded by both the projecting wing and the porch roof.
    // Fade the effect out towards the rail and below the steps.
    float porch=(1.-smoothstep(5.26,5.6,P.x))*smoothstep(-2.01,-.36,P.z)*
                (1.-smoothstep(.16,.42,P.z))*(1.-smoothstep(2.84,3.01,P.y));
    float shelter=porch*(.66+.34*smoothstep(.15,2.4,P.y));
    if(cabinMat==126 || cabinMat==127) {
      // Soft transmission at curled edges. Small centres and petals pick
      // up bounce light even in the baskets under the porch.
      bool petal=cabinMat==127;
      float wrap=.24+.76*abs(nd);
      float speck=ns(P.xy*6.7+P.zz*4.1)-.5;
      float turn=clamp(.42+.51*N.y,0.,1.);
      vec3 fill=mix(vec3(.21,.17,.1),vec3(.69,.75,.86),turn);
      vec3 direct=vec3(2.48,2.1,1.88)*wrap*sunlit;
      float lift=petal?.19:.023;
      float detail=1.-smoothstep(.085,.44,fw);
      float vein=abs(uv.y*2.-1.);
      if(rough<.4) {
        if(petal) {
          float threadRibs=cos(17.*vein+4.*uv.x+speck*3.);
          float edge=smoothstep(.71,1.,vein);
          alb*=mix(vec3(.51,.28,.14),vec3(1.),smoothstep(.04,.64,uv.x));
          alb*=1.+(.16*threadRibs+.21*edge)*detail;
          alb+=vec3(.07,.051,.035)*smoothstep(.67,1.,uv.x)*detail;
        }else{
          float rib=1.-smoothstep(.01,.105,vein);
          float lines=cos(35.*uv.x-vein*6.+speck*1.7);
          alb*=.62+.37*uv.x+(.56*rib+.14*lines+.21*vein)*detail;
        }
      } else if(!petal) {
        alb*=.44+.32*speck;
      }
      vec3 rgb=alb*(direct+fill+lift)*(1.+speck*.71)*(1.-shelter*.29);
      oC=out_(rgb+vec3(.012,.01,.006)*sunlit*turn*turn,0.);
      return;
    }
    if(cabinMat==128) {
      // Thrown terracotta, darker at the base with a dusty lip.
      float grit=ns(uv*vec2(4.5,8.5))-.5;
      float throwing=cos(P.y*359.+coarse*4.)*(1.-smoothstep(.003,.013,fw));
      fiber=.44*grit+.15*throwing;
      alb*=1.+fiber;
      ao*=.53+.47*smoothstep(-.59,-.34,P.y);
    } else if(cabinMat==122 || cabinMat==124 || cabinMat==125) {
      // Corner distance in metres from the quad UVs. Smooth the bevel
      // over a pixel footprint, retaining the dark mortar at a distance.
      vec2 along=abs(dFdx(uv))*length(dFdy(P))+abs(dFdy(uv))*length(dFdx(P));
      float area=length(cross(dFdx(P),dFdy(P)));
      vec2 edge=min(uv,1.-uv)*area/max(along,vec2(.0000001));
      float distEdge=min(edge.x,edge.y);
      float px=clamp(sqrt(area),.0005,.027);
      float lip=cabinMat==122?.019:(cabinMat==124?.009:.006);
      float chips=ns((P.xy+P.zz)*2.9)-.5;
      float pores=texture(uNoise,vec3((P.xy+P.zz)*1.35,2.)).r-.5;
      float line=distEdge+(cabinMat==125?0.:chips*lip*.66);
      float rolled=1.-smoothstep(.0,lip+px*.54,line);
      if(cabinMat==125){
        alb*=1.+.12*coarse+.11*pores;
        ao*=1.-.33*rolled;
        ao*=.77+.23*smoothstep(.0,.13,max(-P.z,P.z-9.02));
      }else{
        fiber=.72*chips+.81*pores+.46*coarse;
        alb*=max(vec3(.24),1.+fiber*vec3(1.,.94,.87));
        ao*=1.-.59*rolled;
        if(cabinMat==122) {
          ao*=.53+.47*smoothstep(-.57,-.15,P.y);
          ao*=1.-.52*smoothstep(-.13,-.014,P.y);
          alb=mix(alb,alb*vec3(.58,.85,.39),smoothstep(.48,.81,.38+coarse-.53*P.y)*.86);
        }
      }
      // A sliver of reflected light on the upper side of the rolled edge.
      float ridge=1.-smoothstep(.0,lip+.45*px,abs(line-lip));
      alb*=1.+.24*ridge*sunlit;
    } else if(cabinMat==121) {
      vec2 end_=uv;
      float radius=length(end_+vec2(.01,-.018))+.008*coarse;
      float cut=smoothstep(.75,.99,cos(radius*532.))*(1.-smoothstep(.002,.012,fw));
      fiber=coarse*.73-.43*cut-.13;
      alb*=1.+fiber;
      ao*=1.-.63*smoothstep(.115,.151,length(end_));
    } else {
      // The annual bands bend around a local knot. Fade narrow lines
      // before they are smaller than a screen pixel.
      vec2 board=g*vec2(.59,3.31126);
      vec2 cell=floor(board);
      float seed=h21(cell);
      vec2 delta=(fract(board)-vec2(.23+.53*seed,.37+.22*seed))*vec2(1.13,1.);
      vec2 oval=delta*vec2(1.,1.62);
      float knot=dot(oval,oval);
      float warp=max(0.,1.-knot*12.)*smoothstep(.44,.8,seed);
      float drift=ns(g*vec2(.27,.96))-.5;
      float arc=g.y+.021*drift+.081*delta.y*warp;
      float ribbons=ns(vec2(.18*g.x,2.1*arc))-.5;
      float sliver=ns(vec2(.87*g.x,7.6*arc))-.5;
      float lines=cos(arc*380.+20.*ribbons+drift*4.);
      float vein=smoothstep(.7,1.,lines)*(1.-smoothstep(.002,.012,f2.y));
      float pit=warp*(1.-smoothstep(.0008,.005,knot));
      float whirl=cos(148.*sqrt(knot+.0001)+drift*4.);
      fiber=coarse*.32+ribbons*.68+sliver*.61-.28*vein-.53*pit+
            .18*whirl*warp*(1.-smoothstep(.003,.018,fw));
      if(cabinMat==120) {
        fiber+=.28*coarse;
        alb*=vec3(.88,.90,.96);
        ao*=.58+.42*smoothstep(0.,.065,uv.y);
        ao*=.52+.48*smoothstep(.0,.045,min(uv.x,1.-uv.x));
        ao*=1.-.26*smoothstep(.83,1.,uv.y);
      }
      alb*=max(vec3(.1),1.+fiber*vec3(.85,1.,1.19));
      if(cabinMat==119) {
        float seam=abs(fract(P.y/.302)-.5);
        ao*=1.-.54*smoothstep(.35,.505,seam);
        // Dark recess at the interlocked ends and just below the cornice.
        float endDist=min(abs(P.x-5.483),min(abs(P.x-.071),abs(P.x-10.753)));
        if(P.z<.1 || P.z>8.96) ao*=.52+.48*smoothstep(.1,.34,endDist);
        ao*=1.-.43*smoothstep(2.74,3.34,P.y)*(1.-smoothstep(3.34,3.64,P.y));
        ao*=.60+.40*smoothstep(.0,.26,P.y);
        // Soften the transition into the sill, trim and planter shadows.
        float contact=shadowTap(tc-vec3(0.,0.,.00005),3.,mat2(2.84,.85,-.85,2.84));
        ao*=.79+.21*contact;
      }
    }
    vec3 glow=vec3(0.);
    if(cabinMat!=124 && P.y<3.12 && P.z<.27 && P.x<5.4) {
      vec3 lamp=vec3(2.592,1.805,-.333)-P;
      glow=vec3(1.,.51,.155)*(.175/(.015+dot(lamp,lamp)))*max(.04,dot(N,normalize(lamp)));
    }
    float shade=clamp(.52+.48*N.y,0.,1.);
    vec3 sky=mix(vec3(.23,.115,.071),vec3(.60,.62,.71),shade);
    sky*=mix(vec3(1.),vec3(.36,.265,.255),shelter);
    vec3 warm=vec3(2.01,1.56,1.33)*sunlit*max(nd,0.);
    if(cabinMat==125) { sky*=1.24; warm*=vec3(1.23,1.38,1.54); }
    float back=max(0.,dot(N,uSun))*shadowAt(vP,N);
    // Paint has a tighter highlight than rough split timber or porous stone.
    bool mineral=cabinMat==122 || cabinMat==124;
    float gloss=cabinMat==125?65.:(mineral?9.:24.);
    float polish=cabinMat==125?.17:(mineral?.022:.069);
    float specular=pow(max(0.,dot(N,normalize(V+L))),gloss)*polish*
                   sunlit*ao*clamp(1.+fiber,.4,1.4);
    vec3 c=alb*(sky+warm+glow+vec3(.68,.61,.54)*back*(1.-.8*shelter))*ao+vec3(specular);
    oC=out_(c,0.);
    return;
  }
#endif


#ifdef P_WALL
  bool lid=(id==29||id==28)&&abs(N.y)>.7,fac=id==29&&!lid,cur=id==28&&!lid,brick=id==1,stone=id==14; float open=0.,pane=0.,sh=-1.; vec3 glass=vec3(0.);
  if(fac||cur){                                    // a whole wall of windows on one quad
    vec3 R3=normalize(cross(vec3(0,1,0),N)+vec3(1e-4,0,0)); vec3 d=vec3(dot(-V,R3),-V.y,max(dot(V,N),.05)),sl=vec3(dot(uSun,R3),uSun.y,-dot(uSun,N)); sh=dot(N,uSun)>0.?shadowAt(vP,Ng):0.; float bh=h11(floor(uv.x/64.)*1.7+3.),day=uPal[16].w; int st=int(par*8.+.5);
    if(fac){
      const vec4 WR[8]=vec4[8](vec4(.62,.90,2.75,.15),vec4(.74,.85,2.85,.24),vec4(1.34,.95,2.45,.07),vec4(.72,.72,2.92,.34),vec4(1.34,.62,3.04,.50),vec4(1.46,.98,3.18,.06),vec4(1.30,.72,3.02,.20),vec4(.70,.90,2.80,.20));      // half width, sill, head, depth of the reveal
      const vec2 P=vec2(3.2,3.4); vec4 w=WR[st]; vec2 id2=floor(uv/P),q=uv-id2*P-vec2(1.6,0.),lo=vec2(-w.x,w.y),up=vec2(w.x,w.z); float r=h21(id2*1.37+7.3),far=smoothstep(.40,1.0,max(f2.x/P.x,f2.y/P.y)),near=1.-smoothstep(.05,.14,fw),mean=(up.x-lo.x)*(up.y-lo.y)/(P.x*P.y);
      vec2 g=q+d.xy/d.z*w.w*near; open=inside(q,lo,up,f2); pane=open*inside(g,lo,up,f2); open=mix(open,mean,far); pane=mix(pane,mean*.93,far);
      bool off=st>=3&&st<=5; float lv=max(log2(fw*2.2),0.),cs=exp2(floor(lv)); vec2 lc=floor(id2/cs); float share=off?uOffice*mix(.25,1.5,h21(vec2(floor(id2.y),floor(uv.x/64.)*3.1))):uHomes; share=clamp(share,0.,.96); float lit=mix(step(1.-share,h21(lc*2.13+.7)),share,1.-1./(cs*mix(1.,2.,fract(lv))));
      if(pane>.004){
        float shg=sh; if(near>0.&&sh>0.&&sl.z<0.){ vec2 s3=g+sl.xy/max(-sl.z,.04)*w.w; shg*=mix(1.,inside(s3,lo,up,vec2(.03)),near); }
        glass=windowCol(g,lo,up,r,d,N,V,shg,fw,lit,off?1.:0.,far);
        vec2 e=g; float fr=1.-inside(e,lo+.05,up-.05,f2),mid=(lo.y+up.y)*.5; vec3 fc=vec3(.42,.40,.36);
        if(st<=1||st==3||st==7){ fr=max(fr,bar(e.y,mid,.025,f2.y)); if(st==1) fr=max(fr,bar(e.x,0.,.018,f2.x)); fc=mix(vec3(.10,.09,.08),vec3(.50,.47,.40),step(.45,h11(bh*17.))); if(st==7) fc=vec3(.07,.10,.08); }
        else if(st==2){ fr=max(fr,max(bar(abs(e.x),.50,.03,f2.x),bar(e.y,1.45,.025,f2.y)*step(.50,abs(e.x)))); fc=vec3(.45,.46,.46); }
        else if(st==6){ vec2 mt=(e-lo)/vec2(.433,.46); fr=max(fr,max(pline(mt.x,.035,f2.x/.433),pline(mt.y,.035,f2.y/.46))); fc=vec3(.075,.095,.09); }
        else { fr=max(fr,max(bar(e.x,0.,.03,f2.x),st==4?bar(e.y,2.35,.03,f2.y):0.)); fc=vec3(.20,.20,.20); }
        fr=mix(fr,.16,far); vec2 tl=(h22(id2+bh*9.)-.5)*(.012+.02*step(3.,float(st)))*(1.-far); float wob=(nsl(g*vec2(.055,.04)+r,3.)-.5)*.03*near; vec3 n2=normalize(N+R3*(tl.x+wob)+vec3(0,1,0)*(tl.y+wob*.6)),R=reflect(-V,n2); float F=.05+.95*pow(1.-clamp(dot(N,V),0.,1.),5.); F=mix(F,1.,off?.20:.11);
        glass=mix(glass*mix(1.,.80,float(off)),ENV(R,mix(.14,.40,smoothstep(.03,.25,fw))),F)+uSunCol*pow(max(dot(R,uSun),0.),mix(900.,120.,far))*shg*mix(7.,1.2,far);
        if(near>0. && uGlassCount>0){
          vec3 centre_=vP-R3*q.x+vec3(0.,mid-q.y,0.);
          glass=fractured(glass,centre_,(g-lo)/(up-lo),id2+bh,V,fw*.55,true);
        }
        glass=mix(glass,fc*(ambient(N,vP.y)*.8+uSunCol*max(dot(N,uSun),0.)*shg),fr);
        if((st==0||st==1||st==2||st==7)&&fract(r*13.7)<.19&&near>0.){ float ac=inside(q,vec2(-.33,lo.y-.02),vec2(.33,lo.y+.40),f2)*near; vec3 k=vec3(.42,.41,.37)*(.75+.25*smoothstep(.2,.5,abs(fract(q.y/.05)-.5)))*(ambient(N,vP.y)+uSunCol*max(dot(N,uSun),0.)*sh); glass=mix(glass,k,ac); }      // a window air conditioner
      }
      float jam=clamp(open-pane,0.,1.),dress=0.; brick=st==0||st==2||st==6||st==7; stone=!brick; vec3 trim=mix(vec3(.50,.46,.38),vec3(.32,.20,.15),step(.6,h11(bh*7.)));
      if(st==2) alb=mix(alb,vec3(.50),.25);
      // A recessed reveal and rain beneath the sill, in the existing bay coordinates.
      float below_=lo.y-.14-q.y;
      float lip_=smoothstep(-.04,.02,below_)*(1.-smoothstep(.02,.39,below_))
                 *(1.-smoothstep(w.x,w.x+.19,abs(q.x)));
      alb*=1.-near*(.34*jam+lip_*(.24+.32*r));
      if(st==1 && near>0. && hi && dist<35.){
        float drip_=ns(vec2(q.x*2.7+r,uv.y*.14));
        float trail_=smoothstep(.48,.72,drip_)*(1.-smoothstep(.06,.73,below_));
        alb*=1.-near*.38*trail_*step(0.,below_)*step(abs(q.x),w.x+.08);
      }
      if(st==0||st==1||st==7||st==6){ float sill=inside(q,vec2(lo.x-.10,lo.y-.14),vec2(up.x+.10,lo.y),f2),lin=st==1?0.:inside(q,vec2(lo.x-.13,up.y),vec2(up.x+.13,up.y+.22),f2); dress=max(sill,lin); if(st==7) dress=max(dress,(inside(q,vec2(lo.x-.14,lo.y),vec2(up.x+.14,up.y),f2)-open)); if(st==1) trim=alb*1.08; if(st==6) trim=vec3(.34,.32,.29); dress=mix(dress,.07,far); }
      if(st==7||st==1){ float bd=pline((uv.y+.35)/(3.4*4.),.018,f2.y/13.6); dress=max(dress,bd); }
      if(st==3){ float rib=inside(vec2(abs(q.x),0.),vec2(1.12,-1.),vec2(1.7,1.),vec2(f2.x,.1)),sp=(1.-step(1.12,abs(q.x))); alb*=mix(mix(1.,.62,sp*(1.-far)),.85,far); N=normalize(N+R3*(.5*bar(q.x,-1.12,.05,f2.x)-.5*bar(q.x,1.12,.05,f2.x))*(1.-far)); dress=0.; }
      if(st==4){ float jt=max(pline(uv.x/3.2,.004,f2.x/3.2),pline(uv.y/3.4,.004,f2.y/3.4)); alb*=1.-.4*jt; }
      if(st==5){ float jt=max(pline(uv.x/1.6,.008,f2.x/1.6),max(bar(q.y,.86,.02,f2.y),bar(q.y,3.30,.02,f2.y))); vec4 pc=FINE(uv/3.2,29.),pr=FINE(uv/3.2,30.); alb*=mix(vec3(1.),lin(pc.rgb)*4.6*mix(1.,pr.a,.45),.38); alb*=1.-.55*mix(jt,.05,far); stone=false; rough=clamp(.42+(pr.b-.5)*.28,.25,.80); metal=.14; if(hi) N=relief(N,uv,(pr.rg*2.-1.)*.35); }
      if(!off||st==4){ float str=ns(vec2(q.x*.9+r*3.,uv.y*.05)); alb*=1.-.20*smoothstep(.45,.75,str)*step(abs(q.x),w.x+.1)*smoothstep(lo.y,lo.y-.7,q.y)*step(q.y,lo.y)*(1.-far); }      // rain streaks under the sills
      alb=mix(alb,trim,dress); if(dress>.5){ brick=false; stone=false; vec4 tc=FINE(uv/2.6,29.),tr=FINE(uv/2.6,30.); alb*=mix(vec3(1.),lin(tc.rgb)*4.6*mix(1.,tr.a,.5),.55)*(.84+.28*ns(uv*.23)); rough=clamp(tr.b+.22,.52,1.); if(hi) N=relief(N,uv,(tr.rg*2.-1.)*.55); }
      if(jam>.01){ vec3 jn=g.x>up.x?-R3:g.x<lo.x?R3:g.y>up.y?vec3(0,-1,0):vec3(0,1,0); alb=mix(alb,(g.y<lo.y?trim:alb*.85),jam/max(1.-pane,.02)); N=normalize(mix(N,jn,jam)); brick=stone=false; }
    } else {                                       // curtain wall: mullions every 1.6 m, a spandrel band at every 3.9 m floor
      const vec3 TN[6]=vec3[6](vec3(.10,.22,.22),vec3(.20,.13,.07),vec3(.22,.24,.25),vec3(.035,.038,.045),vec3(.07,.20,.13),vec3(.09,.17,.30)); vec3 tn=TN[clamp(st,0,5)]; const vec2 P=vec2(1.6,3.9); vec2 id2=floor(uv/P),q=uv-id2*P; float far=smoothstep(.40,1.0,max(f2.x/P.x,f2.y/P.y)),near=1.-smoothstep(.05,.14,fw),ofw=smoothstep(.35,.9,f2.y/P.y);
      float sp=mix(1.-above(.98,q.y,f2.y),.25,ofw),mu=max(pline(uv.x/P.x,.026,f2.x/P.x),max(bar(q.y,.98,.035,f2.y),bar(q.y,.03,.03,f2.y)+bar(q.y,3.9,.03,f2.y))); if(ofw>0.) mu=mix(mu,.08,ofw);
      float fh=h21(vec2(id2.y,floor(uv.x/64.)*7.7)),lv=max(log2(fw*3.4),0.),cs=exp2(floor(lv)); vec2 room=vec2(floor(id2.x/3.),id2.y),lc=floor(room/cs); float share=clamp(uOffice*mix(.15,1.7,fh),0.,.97),lit=mix(step(1.-share,h21(lc*2.13+4.1)),share,1.-1./(cs*mix(1.,2.,fract(lv)))),r=h21(room+bh*31.); vec3 b=mix(vec3(1.,.90,.72),vec3(.84,.96,1.),step(.5,fract(r*7.+bh)));
      vec3 in_=mix(vec3(.030,.034,.040)*day,b*uGain*.40*glint(),lit); if(near>0.&&hi){ vec3 rc=roomAt(vec3(uv.x-room.x*4.8,q.y,0.),d,vec3(4.8,3.25,9.),r,lit,1.); float bl=step(.45,fract(r*17.)),bd=bl*above(3.6-2.2*fract(r*41.),q.y,fw); in_=mix(in_,rc,near); in_=mix(in_,vec3(.55)*(ambient(N,vP.y)*.3+b*lit*uGain*.2),bd*near); }
      in_*=mix(vec3(.9),tn*3.2,.6); in_=mix(in_,tn*(ambient(N,vP.y)+uSunCol*max(dot(N,uSun),0.)*sh)*.55,sp);
      vec2 tl=(h22(id2+bh*5.)-.5)*.016*(1.-far); vec2 pq=(q/P-.5)*vec2(1.,.6); vec3 n2=normalize(N+R3*(tl.x+pq.x*.010*(1.-far))+vec3(0,1,0)*(tl.y+pq.y*.010*(1.-far))),R=reflect(-V,n2); float F=.05+.95*pow(1.-clamp(dot(N,V),0.,1.),5.); F=mix(F,1.,st==2?.42:st==3?.16:.30); vec3 rt=mix(vec3(1.),tn/max(max(tn.r,tn.g),tn.b),.45);
      glass=mix(in_,ENV(R,mix(.10,.35,smoothstep(.03,.25,fw)))*rt,F)+uSunCol*rt*pow(max(dot(R,uSun),0.),mix(1200.,160.,far))*sh*mix(9.,1.6,far); pane=1.-clamp(mu,0.,1.); alb=st==1?vec3(.17,.12,.07):st==3?vec3(.05):vec3(.36,.37,.38); metal=.5; rough=.4; open=1.;
    }
  }
  if(lid){ float g=texture(uNoise,vec3(vP.xz*.9,2.)).r,l=ns(vP.xz*.031); alb=mix(vec3(.17,.155,.14),vec3(.26,.245,.22),h21(floor(vP.xz/30.)))*(.6+.5*l)*(.8+.4*g); rough=.95; }      // the flat top of a box whose walls are one of these
  if(pane<.996&&brick){                            // running bond, sooty and uneven
    // The wall of vorbild/ecke.metal: its shape comes as a picture of 10 bricks by 24 rows, 20 mm deep (alpha of the first); colour is given to every single brick here, so nothing repeats.
    float kind=step(.62,h21(floor(vP.xz/23.)+7.)),far=smoothstep(.02,.07,f2.y),deep=0.; const vec2 WALL=vec2(2.255,1.812); vec2 q=uv,dx=dFdx(uv)/WALL,dy=dFdy(uv)/WALL;
    if(hi&&dist<14.){                              // look into the joints: follow the view down to the surface, then the sun up again
      vec3 a=dFdx(vP),b=dFdy(vP),p1=cross(b,Ng),p2=cross(Ng,a); float det=dot(a,p1),fade=smoothstep(14.,9.,dist); vec2 ux=dFdx(uv),uy=dFdy(uv);
      if(abs(det)>1e-12){ vec3 T=(p1*ux.x+p2*uy.x)/det,B=(p1*ux.y+p2*uy.y)/det; vec2 e=-vec2(dot(T,V),dot(B,V))/max(dot(Ng,V),.18)*.020*fade; float z=1.,was=0.,h_=0.;
        for(int i=0;i<12;i++){ h_=textureGrad(uFine,vec3((uv+e*(1.-z))/WALL,31.),dx,dy).a*2.-1.; if(h_>=z) break; was=z-h_; z-=1./12.; }
        z+=(1./12.)*clamp((h_-z)/max(h_-z+was,1e-4),0.,1.); q=uv+e*(1.-z);
        float sl=dot(Ng,uSun); if(sl>.02){ vec2 g=vec2(dot(T,uSun),dot(B,uSun))/max(sl,.12)*.020; for(int i=1;i<=6;i++){ float u=(1.-z)*float(i)/6.; deep=max(deep,(textureGrad(uFine,vec3((q+g*u)/WALL,31.),dx,dy).a*2.-1.-z-u)*(1.2-.1*float(i))); } deep=smoothstep(.02,.22,deep)*fade; } } }
    vec4 ph=opened(textureGrad(uFine,vec3(q/WALL,31.),dx,dy)),pn=opened(textureGrad(uFine,vec3(q/WALL,32.),dx,dy)); float row=floor(q.y/.0755),joint=mix(smoothstep(.52,.36,ph.a),.22,far); vec2 id_=vec2(floor(q.x/.2255+.5*mod(row,2.)),row); float b1=h21(id_),b2=h21(id_+vec2(91.,13.));
    vec3 own_=mix(vec3(.80,.76,.74),vec3(1.16,1.14,1.11),b1); own_=mix(own_,vec3(.58,.58,.60),step(.90,b2)); own_=mix(own_,vec3(1.30,1.38,1.44),step(.95,b1)*.6); own_=mix(own_,vec3(1.),max(far,.35*kind)); float d_=lum(lin(ph.rgb))*5.;
    alb=desat(alb,.92)*own_*d_; alb*=mix(.66,1.16,smoothstep(.28,.70,ns(uv*vec2(.11,.09)))); alb=mix(alb,vec3(.30,.275,.24)*d_*mix(1.,.62,kind),joint);
    float soot=ns(uv*vec2(.35,.035)),blot=ns(uv*.09); alb*=.84+.32*blot; alb*=mix(1.,.72,smoothstep(.48,.78,soot)); alb=mix(alb,vec3(lum(alb))*1.15+.02,.24*smoothstep(.62,.80,ns(uv*vec2(.22,.16)+.4))*smoothstep(.35,.65,texture(uNoise,vec3(uv*.31,2.)).r));      // soot, and salts that bloom out of old brick
    alb*=mix(1.,pn.a,.75); cut=1.-deep; rough=clamp(pn.b,.6,1.); if(hi) N=relief(N,uv,(pn.rg*2.-1.)*1.35);
  } else if(stone&&par>.99&&vP.y<.17&&vP.y>-.05&&abs(Ng.y)<.5){      // the front of a kerb: granite, dark where the gutter splashes
    vec2 q=vec2(dot(vP.xz,vec2(-Ng.z,Ng.x)),vP.y); alb=granite(q,fg+fw,rough)*(1.-.55*smoothstep(.09,.0,vP.y))*(1.-.6*pline((abs(Ng.z)>.7?vP.x:vP.z)/1.8,.0035,fw/1.8)); if(hi) N=bump(N,texture(uNoise,vec3(q*3.1,2.)).r*close,.0014);
  } else if(pane<.996&&stone){                     // cut stone; param = block size
    vec2 bs=fac?vec2(1.6,.85):mix(vec2(.9,.45),vec2(2.4,1.0),par); vec2 b=uv/bs; b.x+=.5*mod(floor(b.y),2.); float fs=smoothstep(.4,1.2,fw/bs.y),j=max(pline(b.x,.007/bs.x,f2.x/bs.x),pline(b.y,.007/bs.y,f2.y/bs.y)); float g=texture(uNoise,vec3(uv*1.1,2.)).r,l=ns(uv*.13); alb*=(.74+.20*mix(h21(floor(b)),.5,fs))*(.72+.35*l+.18*g); alb*=1.-(fac?.61:.45)*j; alb*=mix(1.,.83,smoothstep(.5,.8,ns(uv*vec2(.5,.05)+.2))); vec2 pt=uv/2.4+h22(floor(b)); vec4 pn=opened(textureGrad(uFine,vec3(pt,30.),dFdx(uv)/2.4,dFdy(uv)/2.4)); alb*=lin(textureGrad(uFine,vec3(pt,29.),dFdx(uv)/2.4,dFdy(uv)/2.4).rgb)*4.8*mix(1.,pn.a,.52); rough=clamp(pn.b+.20,.48,1.); if(hi) N=relief(bump(N,g*.2*close-j,.003),uv,(pn.rg*2.-1.)*1.15);
  } else if(id==4){                                // apartment glass with a room behind it, set in a modelled frame
    vec2 cid=floor(uv/vec2(3.1,3.3)),lq=vec2(uv.x-cid.x*3.1-1.55,uv.y-cid.y*3.3); float r=h21(cid*1.7+floor(vP.xz*.05)); vec3 R3=normalize(cross(vec3(0,1,0),N)+vec3(1e-4,0,0)); sh=shadowAt(vP,N); float share=mix(uHomes,uOffice*.6,step(.8,h21(floor(vP.xz*.02)))),far=smoothstep(.5,1.6,fw),lit=mix(step(1.-share,fract(r*7.13)),share,far);
    vec3 inn=windowCol(vec2(lq.x*1.05,lq.y),vec2(-.72,.9),vec2(.72,2.7),r,vec3(dot(-V,R3),-V.y,max(dot(V,N),.05)),N,V,sh,fw,lit,0.,far);
    float wob=(nsl(uv*vec2(.055,.04),3.)-.5)*.05*(1.-smoothstep(.05,.3,fw)); vec3 n2=normalize(N+vec3(wob,wob*.6,-wob)),R=reflect(-V,n2); float F=.05+.95*pow(1.-clamp(dot(N,V),0.,1.),5.); F=mix(F,1.,.14);
    vec3 c=inn*.90*(1.-F)+ENV(R,mix(.05,.4,smoothstep(.03,.25,fw)))*F; c=mix(c,vec3(.30,.27,.22)*(ambient(N,vP.y)*.4+uSunCol*sh*.2),ns(uv*vec2(.21,.33))*.025)+uSunCol*pow(max(dot(R,uSun),0.),900.)*sh*6.; vec3 dl=vec3(0.),sl=dl; lamps(vP,N,V,.25,0.,dl,sl); oC=vec4(fogged(c+dl*.04+sl*.5,vP),0.); return;
  }
#endif

#ifdef P_GROUND
  if(id==2||id==19){                               // asphalt, and paint worn into it
    vec2 p=vP.xz; float g=texture(uNoise,vec3(p*1.7,2.)).r, l=ns(p*.045), q=ns(p*.23+.4); vec4 w1=texture(uWear,p/12.); vec3 a; float ck=0.,seal=0.,oil=0.; bool block=abs(p.x)<88.&&abs(p.y)<6.&&vP.y<3.;
    bool localRoad_=((vId>>8)&255)==253 || ((vId>>8)&255)==254;
    if(localRoad_) p=((vId>>8)&255)==254?uv.yx:uv;
    if(block || localRoad_){                       // the skate block keeps its own well-worn street
      vec4 w2=texture(uWear,mat2(.8,.6,-.6,.8)*p/17.+.37); a=vec3(.072,.072,.072)*(.72+.38*l+.24*q)*(.72+.56*g); a+=.05*smoothstep(.80,.95,g)*close;                     // aggregate showing through
      float ln=abs(abs(p.y)-2.); a*=1.+.10*smoothstep(.45,.15,abs(ln-.78)); a*=1.-.24*smoothstep(.55,.05,ln+(q-.5)*.5)*smoothstep(.25,.7,ns(vec2(p.x*.05,3.7))); a*=1.-.42*smoothstep(4.9,6.,abs(p.y)+(q-.5)*.8);      // wheel tracks, drip line, gutter grime
      vec2 cs=vec2(11.,5.2),pc=floor((p+vec2(3.,.8))/cs),pf=(fract((p+vec2(3.,.8))/cs)-.5)*cs; float hp=h21(pc); if(hp>(localRoad_?.36:.60)){ vec2 hs=vec2(.6+4.*h21(pc+3.),.45+1.6*h21(pc+5.)); vec2 e=abs(pf-(h22(pc+8.)-.5)*(cs-hs*2.)*.9)-hs; float bd=max(e.x,e.y)+(q-.5)*.05; float in_=smoothstep(.012+fg,-.012,bd); a=mix(a,mix(vec3(.066,.066,.068),vec3(.092,.090,.087),step(.86,hp))*(.7+.35*l+.6*(g-.5)),in_*.9); seal=smoothstep(.034+fg,.02,abs(bd)); w1*=1.-in_; w2*=1.-in_*.8; }  // utility cuts
      float al=w1.b*smoothstep(.60,.72,ns(p*.052+.23)); ck=max(max(w1.r*smoothstep(.36,.50,l),w2.r*smoothstep(.56,.68,ns(p*.031+.6))),al); seal=max(seal,max(w1.g*smoothstep(.40,.46,ns(p*.027+.1)),smoothstep(.030+fg,.012,abs(p.y+.10*(ns(p*.05)-.5)-.42)))); a*=1.-.30*smoothstep(.62,.72,ns(p*.052+.23)); oil=max(smoothstep(.70,.82,ns(p*.13+.7)),w2.a);
    } else {                                       // the rest of the city: lanes worn along the grid, blocks resurfaced at different times, the odd trench
      bool isl=p.x>-478.&&p.x<1908.&&vP.y<2.; float ax=mod(p.x+528.,176.)-88.,sz=mod(p.y+38.,76.)-38.; bool av=isl&&abs(ax)<13.; float s=av?p.y:p.x,t=av?ax:sz,e=isl?(av?abs(ax)-8.:abs(sz)-6.):-9.; if(isl&&e>4.) t=p.x*.96-p.y*.19,s=p.y,e=-9.; vec2 blk=isl?floor(vec2((p.x+(av?528.:440.))/176.,(p.y+38.)/(av?152.:76.))):floor(p/90.); float age=h21(blk+(av?31.:0.)),big=ns(p*.0063+.2),mid=ns(p*.017+.7);
      a=mix(vec3(.046,.047,.049),vec3(.096,.095,.092),age*.7+.3*big)*(.82+.24*mid+.14*l+.10*q)*(.76+.48*g); a+=.028*smoothstep(.80,.95,g)*close*age;
      float ln=isl||vP.y>3.?(av?abs(fract(t/3.5+.5)-.5)*3.5:abs(abs(t)-1.8)):9.; a*=1.+.09*smoothstep(.50,.10,abs(ln-.78)); a*=1.-.20*smoothstep(.60,.05,ln+(q-.5)*.6)*smoothstep(.30,.75,ns(vec2(s*.031,floor(t/3.5+.5)*.13+.3)));      // polished wheel tracks, a darker drip line between them
      a*=1.-.38*smoothstep(-1.3,.1,e+(q-.5)*1.2)*step(e,3.);
      vec2 cs=vec2(37.,3.3),k=vec2(s+11.*h11(floor(t/cs.y)+3.),t)/cs,pc=floor(k),pf=(k-pc-.5)*cs; float hp=h21(pc+blk*3.); if(hp>.80&&isl){ vec2 hs=vec2(1.2+15.*h21(pc+3.)*h21(pc+4.),.30+1.0*h21(pc+5.)); vec2 e2=abs(pf-(h22(pc+8.)-.5)*(cs-hs*2.)*.9)-hs; float bd=max(e2.x,e2.y)+(q-.5)*.10+(l-.5)*.2,in_=smoothstep(.03+fg,-.03,bd),nw=h21(pc+9.); a=mix(a,mix(vec3(.050,.051,.054),vec3(.140,.137,.130),nw)*(.75+.35*l+.5*(g-.5)),in_*.75); seal=.6*smoothstep(.05+fg,.02,abs(bd))*(1.-smoothstep(.05,.3,fg)); w1*=1.-in_; }
      float m1=smoothstep(.54,.70,ns(p*.0137+.4))*age; ck=max(w1.r*m1,w1.b*smoothstep(.70,.78,ns(p*.0191+.23))*step(.4,age)*.8); seal=max(seal,w1.g*smoothstep(.55,.62,ns(p*.0113+.1))*.8); 
      if(isl&&h21(floor(p/7.)+3.)>.9875){ vec2 mc=fract(p/7.)*7.-3.5-2.*(h22(floor(p/7.))-.5),mk=abs(fract(mc/.075)-.5); float mr=length(mc),st=mix(smoothstep(.34,.24,max(mk.x,mk.y)),.4,smoothstep(.015,.05,fg)); a=mix(a,mix(vec3(.026,.025,.024),vec3(.085,.080,.074),mr>.345?smoothstep(.006+fg,.0,abs(mr-.352))*-.8+.8:st),smoothstep(.41+fg,.40,mr)); }      // cast iron covers: a waffle of studs in a ring
      vec2 r2=mat2(.8,.6,-.6,.8)*p; oil=max(smoothstep(.60,.74,ns(r2*.057+.7)*.55+ns(p*.0127+.2)*.45),texture(uWear,r2/23.+.2).a*smoothstep(.55,.70,ns(p*.0091+.5)))*.7;
    }
    if(localRoad_){
      // A sealed service trench and iron cover. Offset consecutive lids
      // between the wheel tracks. Reuse aggregate and wear for oil fringes.
      float run_=floor((p.x+12.)/23.);
      vec2 lid_=vec2(p.x-23.*run_+3.1,p.y-(1.26+1.04*h11(run_+7.)));
      float m_=length(lid_);
      if(m_<.49){
        vec2 studs_=abs(fract(lid_/.065)-.5);
        float mesh_=mix(.38,1.-smoothstep(.21,.37,max(studs_.x,studs_.y)),1.-smoothstep(.009,.044,fg));
        float crown_=1.-smoothstep(.003,.014+fg,abs(m_-.346));
        float cover_=1.-smoothstep(.375,.393+fg,m_);
        a=mix(a,vec3(.026,.026,.027)+(.041*mesh_+.047*crown_),cover_);
        seal=max(seal,1.-smoothstep(.012,.036+fg,abs(m_-.387)));
        ck*=1.-cover_;
      }
      float spot_=1.-smoothstep(.14,.37,abs(abs(p.y)-1.82)+.23*(q-.5));
      oil=max(oil,.89*spot_*smoothstep(.49,.67,l*.53+q*.47+.10*(g-.5)));
    }
    a*=1.-.89*ck; a=mix(a,vec3(.020,.020,.022),seal*.88); a*=1.-.51*oil; rough=.94-.20*oil-.14*seal;
    if(id==19){ float w=smoothstep(.26,.50,texture(uNoise,vec3(p*.9+.3,0.)).r*.6+ns(p*.17)*.55); w*=1.-.85*ck; a=mix(a,desat(alb,.82)*(.55+.30*q+.16*g),mix(w*.90,.72,smoothstep(.05,.3,fg))); rough=.75; }
    vec4 ph,pn; laid(p/2.3,27.,ph,pn); a*=mix(vec3(1.),lin(ph.rgb)*5.*mix(1.,pn.a,.6),(.92-.14*uStreetLight)*(1.-seal)); rough=clamp(rough+(pn.b-.77)*.8*(1.-seal),.3,1.); alb=a; if(vP.y<3.&&p.y>-7.) wet=puddle(p); film=pools(p);
    if(uWet>.05){      // stone-edged puddle shorelines & crisp wet asphalt micro-sheen (from nachtregen.metal)
      film.y=smoothstep(.16,.64,film.y+(.54-pn.a)*.30*smoothstep(.05,.55,film.y)*(1.-smoothstep(.75,.98,film.y)));
      alb*=mix(1.,mix(.62,.34,film.y),uWet*uNight*.85);
      rough=mix(rough,mix(clamp(rough*.42,.12,.34),.06,film.y),uWet);
    }
    if(hi&&fg<.05) N=bump(N,l*.3,.0042*(1.-smoothstep(.01,.05,fg))); if(hi) N=relief(N,p,(pn.rg*2.-1.)*mix(2.2,2.8,uWet*uNight)*(1.-seal)*(1.-.88*film.y));
    if(id==2&&hi&&dist<34.&&uWet<.5&&vP.y<3.&&uPal[13].w>0.){ float gut=block?smoothstep(4.6,5.9,abs(p.y)):0.; if(!block&&p.x>-478.&&p.x<1908.){ float ax=abs(mod(p.x+528.,176.)-88.),sz=abs(mod(p.y+38.,76.)-38.); gut=ax<13.?smoothstep(6.6,7.9,ax):smoothstep(4.6,5.9,sz)*step(sz,6.3); }      // the wind sweeps them into the gutter
      vec2 ln; vec4 lf=fallen(p,uPal[13].w*(.03*smoothstep(.5,.7,ns(p*.05))+.75*gut*smoothstep(.36,.60,ns(p*.09+.2)))*smoothstep(34.,20.,dist),normalize(uSun.xz+1e-4),ln,cut); alb=mix(alb,lf.rgb*.85,lf.w); rough=mix(rough,.62,lf.w); N=normalize(N+vec3(ln.x,0.,ln.y)*lf.w); }
  } else if(id==3){                                // sidewalk flags with joints, gum, stains and the odd hairline crack
    alb=mix(vec3(lum(alb)),alb,.5);      // cast concrete is grey, the sun brings the warmth
    vec2 p=vP.xz; vec2 c=p/1.52; float j=max(pline(c.x,.0065,fp.x/1.52),pline(c.y,.0065,fp.y/1.52)),ff=smoothstep(.4,1.1,fg/1.52); vec2 ci=floor(c); float t=mix(h21(ci),.5,ff);
    float g=texture(uNoise,vec3(p*1.3,2.)).r,l=ns(p*.07),q=ns(p*.31); alb*=(.34+.17*t)*(.68+.36*l+.24*q)*(.84+.32*g)*mix(vec3(1.02,1.,.96),vec3(.96,1.,1.04),mix(h21(ci+2.),.5,ff));
    vec2 gc=p*2.3; vec2 gi=floor(gc); vec2 go=h22(gi); float gz=h21(gi+4.),gum=smoothstep(.30,.75,ns(p*.043+.6))*step(.74,gz)*smoothstep(.02+fg*2.,-.01,length((fract(gc)-.15-.7*go)*vec2(1.,.8+.5*go.x))-.045-.3*(gz-.74)); alb=mix(alb,vec3(.055),gum*.7);
    float ck=texture(uWear,p/9.+h22(ci)).r*step(.78,h21(ci+6.))*(1.-ff); alb*=1.-.7*ck; alb*=1.-.60*j; alb*=1.-.30*smoothstep(.58,.78,ns(p*.11+.3)); alb*=1.-.45*texture(uWear,p/10.).a;
    vec2 pt=p/2.4+h22(ci),pd=dFdx(p)/2.4,pe=dFdy(p)/2.4; alb*=lin(textureGrad(uFine,vec3(pt,29.),pd,pe).rgb)*4.6; vec4 pn=opened(textureGrad(uFine,vec3(pt,30.),pd,pe)); wet=puddle(p); film=pools(p)*vec3(1.,.55,1.); rough=clamp(pn.b+.30,.5,1.);
    { bool own_=abs(p.x)<88.&&abs(p.y)<12.; float ax=abs(mod(p.x+528.,176.)-88.),sz=abs(mod(p.y+38.,76.)-38.),e=9.,along=0.; if(vP.y<.3&&p.x>-478.&&p.x<1908.){ if(sz>=5.99&&ax>8.&&sz<6.3) e=sz-6.,along=p.x; if(ax>=7.99&&sz>6.&&ax<8.3&&!own_) e=ax-8.,along=p.y; }
      if(e<.24){ float r_,in_=smoothstep(.156+fg,.156-fg,e),j2=pline(along/1.8,.0035,fg/1.8),gap=smoothstep(.012+fg,.0,abs(e-.158)); vec3 g_=granite(p,fg,r_)*(1.-.6*j2)*(1.-.35*smoothstep(.03,.0,e)); alb=mix(alb,g_,in_)*(1.-.6*gap); j*=1.-in_; rough=mix(rough,r_,in_); } } if(hi&&fg<.05) N=bump(N,g*.2*close-j,.0035*(1.-smoothstep(.01,.05,fg))); if(hi) N=relief(N,p,(pn.rg*2.-1.)*5.);
    if(hi&&dist<34.&&uWet<.5&&uPal[13].w>.0){ vec2 ln; vec4 lf=fallen(p,uPal[13].w*(1.-indoors_(vP))*(.09+.55*smoothstep(.46,.74,ns(p*.055+.6)))*smoothstep(34.,20.,dist),normalize(uSun.xz+1e-4),ln,cut); alb=mix(alb,lf.rgb,lf.w); rough=mix(rough,.62,lf.w); N=normalize(N+vec3(ln.x,0.,ln.y)*lf.w); }      // the photographed concrete is nearly level
  } else if(id==15){                               // hexagonal plaza pavers
    vec2 p=vP.xz/.32; const vec2 s=vec2(1.,1.7320508); vec4 hc=floor(vec4(p,p-vec2(.5,1.))/s.xyxy)+.5; vec4 h=vec4(p-hc.xy*s,p-(hc.zw+.5)*s); vec4 z=dot(h.xy,h.xy)<dot(h.zw,h.zw)?vec4(h.xy,hc.xy):vec4(h.zw,hc.zw+.5);
    vec2 a=abs(z.xy); float d=.5-max(dot(a,s*.5),a.x); float k=fg/.32; float j=mix(clamp((.034-d)/max(k,.02)+.5,0.,1.),.13,smoothstep(.12,.45,k)); float fd=1.-smoothstep(.2,.7,k),l=ns(vP.xz*.06),g=texture(uNoise,vec3(vP.xz*1.4,2.)).r,q=ns(vP.xz*.27+.1),t=mix(.5,h21(z.zw),fd);
    alb*=(.70+.30*t)*(.66+.42*l+.16*q)*(.84+.32*g)*mix(vec3(1.05,.98,.93),vec3(.95,1.,1.05),mix(.5,h21(z.zw+7.),fd)); alb*=1.-.52*j; alb*=1.-.35*smoothstep(.60,.78,ns(vP.xz*.10+.5)); alb*=1.-.4*texture(uWear,vP.xz/11.).a; wet=puddle(vP.xz); rough=.88; if(hi&&k<.5) N=bump(N,g*.35*close-j,.0045*fd);
    film=pools(vP.xz)*vec3(1.,.55,1.);
  }
#endif

#ifdef P_RICH
  if(id==5){ if(dot(vN.xyz,V)<0.) discard;                                       // shop glass with a dressed interior behind it
    float sh=shadowAt(vP,N); vec3 inn=desat(interior(N,V,uv,dist,fw,sh),.69)*mix(.48,.86,uNight);
    float wob=(nsl(uv*vec2(.055,.04),3.)-.5)*.05; vec3 n2=normalize(N+vec3(wob,wob*.6,-wob)); vec3 R=reflect(-V,n2); float F=.05+.95*pow(1.-clamp(dot(N,V),0.,1.),5.); F=mix(F,1.,mix(.26,.10,uNight));
    vec3 e=localCity(R,.6,streetIn(N,R,ENV(R,.10))); float s=pow(max(dot(R,uSun),0.),900.)*sh; float dirt=ns(uv*vec2(.21,.33))*.25+(1.-smoothstep(.45,1.2,vP.y))*(.4+.55*ns(uv*vec2(2.4,.15))); vec3 dl=vec3(0.),sl=dl; lamps(vP,n2,V,.2,0.,dl,sl);
    vec3 c=mix(inn*.90*(1.-F)+e*F,vec3(.30,.27,.22)*(ambient(N,vP.y)*.4+uSunCol*sh*.2),dirt*.10)+uSunCol*s*6.+sl*.74+dl*.024;
    if(uGlassCount>0){
      bool framed_=((vId>>8)&255)==254;
      vec2 span_=framed_?vC.ba:vec2(2.4,2.6);
      vec2 q_=framed_?vC.rg:fract(uv/span_);
      vec2 offset_=(q_-.5)*span_;
      vec3 centre_=vP-vec3(N.z*offset_.x,offset_.y,-N.x*offset_.x);
      vec2 key_=floor(centre_.xz*2.+.37)+floor(centre_.y)*vec2(.73,.41);
      c=fractured(c,centre_,q_,key_,V,fw/max(.6,min(span_.x,span_.y)),framed_);
    }
    oC=out_(c,0.); return;
  } else if(id==30){                               // video billboard: LED dots up close
    if(dot(vN.xyz,V)<0.){ oC=out_(vec3(.045,.047,.050)*(.7+.6*ns(vP.xz*.7+vP.y*1.3))*(ambient(N,vP.y)+uSunCol*max(dot(N,uSun),0.)*shadowAt(vP,N)),0.); return; }
    vec3 Px=dFdx(vP),Py=dFdy(vP); vec2 ux=dFdx(uv),uy=dFdy(uv); float det=ux.x*uy.y-uy.x*ux.y; det=abs(det)<1e-12?1e-12:det; float su=length(Px*uy.y-Py*ux.y),sv=length(Py*ux.x-Px*uy.x),a=clamp(su/max(sv,1e-9),.1,10.); a=exp2(floor(log2(a)*4.+.5)*.25); float W=su/abs(det);
    int ch=int(par*16.+.5)&15; vec2 cell=clamp(vec2(W,W/a)/.055,vec2(1.),vec2(4e3)),u=uv; float px=max(f2.x*cell.x,f2.y*cell.y),led=1.-smoothstep(.25,.6,px); u=mix(u,(floor(u*cell)+.5)/cell,led); vec3 c=pow(max(screenCol(ch,clamp(u,0.,1.),a,h21(floor(vP.xz*.1))),0.),vec3(1.6)); vec2 e=fract(uv*cell)-.5; c*=mix(1.,smoothstep(.55,.25,length(e))*1.9,led*.85);
    vec3 R=reflect(-V,N); float sh=shadowAt(vP,N); c=c*max(em,1.2*uGain)*mix(.34,.52,uNight)+vec3(.008)*(ambient(N,vP.y)+uSunCol*max(dot(N,uSun),0.)*sh)+ENV(R,.5)*.012; oC=out_(c,0.); return;
  } else if(id==10){                               // fountain water over a tiled floor
    vec2 p=vP.xz,c0=p-uPud[0].xy; float r=length(c0),sh=shadowAt(vP,vec3(0,1,0)); bool pool=par<.5,pond=par<.1; vec2 g=waves(p,9.)*(pond?.007:.016); float turb=0.;      // a pond: only the wind on it, mud below
    bool inlet = pond && ((vId>>8)&255)==13;
    if(pond){
      if(inlet) g = g*1.35 + (vec2(ns(p*vec2(.31,1.14)+uTime*.043),ns(p*vec2(.48,1.67)-uTime*.051))-.5)*.032;
      g+=dropRings(p,.9,1.1)*.11*uRain;
    }
    else if(pool){ float a=atan(c0.y,c0.x),sg=PI*.2,ai=(a-sg*floor(a/sg+.5)); vec2 dv=vec2(r*cos(ai)-1.8,r*sin(ai)); float rr=length(dv); vec2 er=c0/max(r,.01),et=vec2(-er.y,er.x); vec2 dd=(er*dv.x+et*dv.y)/(rr+.02);          // rings where the ten rim jets and the overflow land
      g+=dd*sin(rr*34.-uTime*11.)*exp(-rr*1.9)*.13; float r2=r-1.42; g+=er*sign(r2)*sin(abs(r2)*30.-uTime*9.)*exp(-abs(r2)*2.4)*.10; turb=smoothstep(.34,.05,rr)+smoothstep(.22,.02,abs(r2)); g+=dropRings(p,.55,1.6)*.10*smoothstep(3.2,1.8,r); }
    else { g+=c0/max(r,.01)*sin(r*26.-uTime*8.)*.09*exp(-r*.8); turb=smoothstep(.36,.10,r); }
    g*=1.-.75*smoothstep(.012,.09,fg); g+=(vec2(nsl(p*1.3+uTime*.11,1.),nsl(p*1.3-uTime*.13+.4,1.))-.5)*turb*.35; N=normalize(vec3(-g.x,1.,-g.y));
    vec3 R=reflect(-V,N); R.y=abs(R.y); float nv=max(dot(N,V),0.),F=.02+.98*pow(1.-nv,5.); bool mir=hi&&pool&&abs(vP.y-uPlane)<.12; vec3 rf=mir?mirror(g*vec2(.55,.35)):ENV(R,.05);
    float shallows=inlet?smoothstep(.72,1.01,uv.x+.045*(ns(p*.46)-.5)):0.;
    float dep=inlet?mix(.41,.028,shallows):pool?.30:.12; vec3 T=refract(-V,N,.75); vec2 b=p+T.xz/max(-T.y,.2)*dep; vec2 bw=b-uPud[0].xy; float bf=fg*1.3/.22; float tl=max(pline(b.x/.22,.035,bf),pline(b.y/.22,.035,bf)); float tv=h21(floor(b/.22));
    vec3 bed=mix(vec3(.20,.33,.34),vec3(.26,.40,.39),mix(tv,.5,smoothstep(.3,1.,bf)))*(1.-.35*tl); if(!pool) bed=vec3(.24,.29,.27); if(pond) bed=vec3(.050,.048,.026)*(.6+.8*ns(b*.9)); bed*=.72+.4*ns(b*.3);
    if(inlet){
      float grain=texture(uNoise,vec3(b*.66,2.)).r;
      bed=mix(vec3(.026,.046,.023),vec3(.183,.109,.045),shallows)*(.47+.73*grain+.39*ns(b*.17));
      F=mix(.06,.84,F)*mix(1.,.60,shallows);
      bed*=.71;
      if(!mir) rf*=vec3(.61,.72,.69);
    }
    vec2 cu=b*2.1+vec2(uTime*.10,-uTime*.07); float c1=1.-abs(nsl(cu*.13,2.)*2.-1.),c2=1.-abs(nsl(cu*.17+.3-uTime*.013,2.)*2.-1.); float cau=pow(clamp(c1*c2*1.12,0.,1.),7.)*2.6;
    vec3 deep=bed*(vec3(.16,.21,.27)*uPal[16].w+uSunCol*sh*.52*(.62+cau))*mix(vec3(1.),vec3(.66,.90,.92),clamp(dep*2.4/max(nv,.3),0.,1.)); vec3 dl=vec3(0.),sl=dl; lamps(vP,N,V,.12,0.,dl,sl); deep+=bed*dl; vec3 H=normalize(V+uSun); float s=pow(max(dot(N,H),0.),700.)*sh;
    float foam=turb*smoothstep(.42,.70,nsl(p*1.1+vec2(uTime*.23,-uTime*.19),.5)); vec3 c=deep*(1.-F)+rf*F+uSunCol*s*8.+sl; c=mix(c,vec3(.80,.84,.86)*(uPal[8].rgb*.52+uSunCol*sh*.42),foam*.72); oC=out_(c,0.); return;
  }
#endif

#ifdef P_RIVER
  {                                             // big water: wind waves, a sun path, foam along the shore; colour = its body, param = how rough. A program of its own: with the shop interiors aboard it took far longer
    vec2 p=vP.xz; float amp=.35+1.1*par+.25*uRain,sh=shadowAt(vP,vec3(0,1,0)); vec4 wv=river(p,amp); float shore=min(min(abs(p.x+478.),abs(p.x+1270.)),abs(p.x-1908.)); if(min(shore,0.)<0.) shore=0.;
    if(V.y<0.&&uCam.y<vP.y){      // from below: the whole sky squeezed into one round window, and around it only the dark water again
      vec3 n2=normalize(vec3(wv.x*1.6,-1.,wv.y*1.6)+vec3(vN.x,0.,vN.z)); float ct=max(dot(n2,V),0.),w2=smoothstep(.60,.74,ct); vec3 T=normalize(vec3(-V.x*1.5,max(-V.y*1.5-.45,.08),-V.z*1.5)); vec3 deep=alb*(uPal[8].rgb*.5+uSunCol*.12);
      oC=out_(mix(deep*(.8+.5*wv.w),ENV(T,.1)*vec3(.62,.90,.92)+uSunCol*pow(max(dot(-V,normalize(uSun+vec3(0.,.4,0.))),0.),60.)*.5,w2),0.); return; }
    vec2 g=wv.xy-vN.xz/max(vN.y,.3);
    // Komorebi-style dual-frequency rain ripples and current-stretched bright/dark mirror bands (MIT, water.js & rain.js).
    if(uRain>.05&&fg<.14) g+=(dropRings(p,.9,1.1)+dropRings(p.yx+vec2(4.3,1.7),1.31,.82)*.65)*.11*uRain;
    N=normalize(vec3(-g.x,1.,-g.y)); float nv=max(dot(N,V),.001),flat_=max(V.y,.001),F=.02+.98*pow(1.-max(nv,.06),5.); F*=1./(1.+wv.z*9.); vec3 R=reflect(-V,N); R.y=abs(R.y)+.02+wv.z*.6; R=normalize(R);
    float band=nsl(vec2(p.x*.16,p.y*.06-uTime*.045),0.)*.6+nsl(vec2(p.x*.42,p.y*.14-uTime*.075)+2.3,0.)*.4;
    vec3 skyR=ENV(R,clamp(.12+wv.z*2.,0.,.6))*mix(.72,1.16,smoothstep(.38,.88,band+(wv.w-.5)*.28));
    vec3 body=alb*(uPal[8].rgb*.42+uSunCol*sh*.16*max(uSun.y,0.))*mix(.75,1.35,wv.w)*(1.+1.4*vN.w*vN.w); vec3 c=body*(1.-F)+skyR*F;
    vec3 H=normalize(V+uSun); float a2=clamp(.0009+wv.z*1.1,.0009,.25); float ch=max(dot(N,H),1e-3),tn=(1.-ch*ch)/(ch*ch),D=exp(-tn/a2)/(PI*a2*ch*ch*ch*ch); c+=uSunCol*sh*min(D*.06,14.)*(.02+.98*pow(1.-max(dot(V,H),0.),5.))*max(uSun.y*2.,.12)/max(nv,.08);      // slopes inside the pixel widen the highlight, so the glitter path never sparkles
    float fo=0.;
    if(fg<1.2||shore<16.||vN.w>.01){                // far out the crests are smaller than a pixel
    float fn=nsl(p*.11+uTime*vec2(.011,-.007),0.)*.6+nsl(p*.031-uTime*vec2(.004,.006),0.)*.4,lace=1.-5.*abs(nsl(p*.19+(fn-.5)*.35+uTime*vec2(.004,-.003),0.)-.5);
    float foamTh=1.-abs(nsl(p*vec2(.65,.18)+vec2(fn*.9,-uTime*.05),0.)*2.-1.)*1.25; lace=max(lace,foamTh*.65);
    float edge=smoothstep(7.,.2,shore+(fn-.5)*7.+sin(uTime*.6+p.y*.07)*.8); fo=edge*mix(smoothstep(.35,.95,lace),.8,smoothstep(.9,.1,shore+sin(uTime*.9+p.y*.21)*.4))*smoothstep(.02,.35,lace+edge*.5); fo=max(fo,smoothstep(.70,.80,wv.w+.12*(fn-.5))*.5*par*(1.-smoothstep(.2,1.2,fg))); fo=max(fo,smoothstep(.50,.80,vN.w+.22*(fn-.5)+.10*(wv.w-.5))*smoothstep(.25,.75,lace)*(.25+.75*uRain)); c=mix(c,vec3(.62,.66,.68)*(uPal[8].rgb*.55+uSunCol*sh*.35),fo*.75);
    }
    vec3 dl=vec3(0.),sl=dl; lamps(vP,N,V,clamp(.12+wv.z*2.,0.,.7),0.,dl,sl); c+=sl*.5+dl*alb*.3; oC=out_(c,F*(1.-fo)*(1.-hazeAmt(vP))*step(.5,float(hi))); return;
  }
#endif

#ifdef P_LAND
  if(id==25){                               // grass: clumps, blades close by, worn paths and fallen leaves
    vec2 p=vP.xz; float l=ns(p*.021),q=ns(p*.13+.3),g=texture(uNoise,vec3(p*1.9,2.)).r,b=ns(p*vec2(2.7,2.1)); float bl=1.-smoothstep(.006,.03,fg); alb=desat(alb,.50)*vec3(1.04,1.,.90)*(.50+.36*l+.26*q)*(.72+.56*g)*mix(vec3(.94,1.,.88),vec3(1.20,1.02,.78),smoothstep(.30,.72,ns(p*.037+.6))); alb*=mix(1.,.62+.75*b,bl); float dry=smoothstep(.62,.80,ns(p*.05+.13)+.18*(q-.5)); alb=mix(alb,vec3(.170,.135,.085)*(.7+.6*q),dry*.60);
    bool bank=((vId>>8)&255)==203, pasture=bank||((vId>>8)&255)==204;
    if(pasture){
      // A blade is a thin ribbon. Both sides see the same skylight, even at grazing angles.
      N=normalize(vN.xyz); smoothN=N;
      alb=desat(mix(alb,vC.rgb*(.39+.29*q+.38*g),.74),.70);
      spec=.016;
    }
    // where no blades are drawn any more the meadow keeps its tufts: dark green clumps, pale dry stands, each with a shaded foot
    float mid=smoothstep(.012,.05,fg)*smoothstep(.02,.10,1.-N.y+.10*ns(p*.017)),t1=ns(mat2(.8,.6,-.6,.8)*p*.083+.21),t2=ns(mat2(.35,.94,-.94,.35)*p*.37+.5),t3=ns(p*1.13),tuft=smoothstep(.38,.64,t1*.45+t2*.33+t3*.22); alb*=mix(1.,mix(.60,1.12,tuft),mid*.80); alb=mix(alb,alb*vec3(1.22,1.04,.70),mid*smoothstep(.50,.64,ns(p*.043+.7))*.8);
    vec2 lp=p*3.1,li=floor(lp),lo=h22(li+5.),lv=(fract(lp)-.25-.5*lo)*mat2(cos(lo.x*6.),sin(lo.x*6.),-sin(lo.x*6.),cos(lo.x*6.)); float lf=step(pasture?.915:.72,h21(li+1.)+.30*(ns(p*.06)-.5))*smoothstep(.17+fg*3.,.14,length(lv*vec2(1.,1.8)))*(1.-smoothstep(.05,.2,fg)); alb=mix(alb,mix(vec3(.36,.20,.03),vec3(.30,.09,.02),h21(li+9.)),lf*.9); rough=.92; wrap=.25; if(hi) N=bump(N,(b+g)*bl*.5+q*.5,.02*bl+.004); alb*=mix(1.,mix(.72,.88,uNight),uWet)*(1.+.8*uNight);
    if(bank){
      // The dry edge uses the exact grass shader above. Blend damp silt in only
      // near the water, modulating the waterline with patches of grit.
      vec4 mud,grit; laid(p/2.1,54.,mud,grit);
      float wet=1.-smoothstep(.49,.85,vC.a);
      float wetEdge=smoothstep(.04,.85,wet+.25*(g-.5));
      float gravel=mix(.70,lum(pow(mud.rgb,vec3(2.2)))*4.2,.66);
      vec3 silt=mix(vC.rgb,vec3(.044,.027,.016),.48)*gravel*(.47+.87*g);
      alb=mix(alb,silt,wetEdge);
      rough=mix(.92,.44,wetEdge);
      if(hi) N=relief(N,p,(grit.rg*2.-1.)*(.71*wetEdge));
    }
  } else if(id==26&&(((vId>>8)&255)==1||((vId>>8)&255)==2)){            // sand from photographs: fine grain, stony dry earth in patches (small copies of the noise: the full one shows its cells as rows of dots)
    vec2 p=vP.xz; vec4 a,b,c,d; laid(p/2.2,52.,a,b); laid(p/3.1,54.,c,d); vec2 pr=vec2(p.x*.83-p.y*.56,p.x*.56+p.y*.83); float big=clamp((textureLod(uNoise,vec3(p*.0071,0.),4.).r-.5)*1.8+.5,0.,1.),mid=clamp((textureLod(uNoise,vec3(pr*.019+.3,0.),4.).r-.5)*1.8+.5,0.,1.),k=smoothstep(.50,.66,big*.55+mid*.45+(1.-N.y)*.5+.10*(lum(c.rgb)-.45));
    alb=mix(vec3(lum(alb)),alb,.58); float far=smoothstep(.012,.06,fg)*.7; alb*=mix(mix(pow(a.rgb,vec3(2.2)),pow(c.rgb,vec3(2.2))*1.05,k),vec3(.2),far)*4.6*(.77+.36*big+.12*mid); alb*=mix(1.,.55,uWet); rough=mix(clamp(mix(b.b,d.b,k)+.12,.6,1.),.42,uWet*.7);
    if(hi&&((vId>>8)&255)==1) N=relief(N,p,(mix(b.rg,d.rg,k)*2.-1.)*mix(2.4,3.2,k)*(1.-far));      // from afar a repeating picture shows its repeats
    if(((vId>>8)&255)==2){
      float lane=p.x+1690.+sin(p.y*.21)*.8;
      float shoulder=smoothstep(1.0,5.5,abs(lane));
      float gravel=smoothstep(.22,.82,.22*big+.27*mid+.27*ns(pr*.25)+.24*shoulder);
      vec4 stone,grain;
      laid(pr*.247,54.,stone,grain);
      vec3 soil=mix(mix(a.rgb,c.rgb,gravel),stone.rgb,.52);
      float cr=clamp(dot(soil,vec3(.34,.48,.18)),.035,.96);
      alb=mix(alb,vec3(.295,.204,.128)*(.38+2.33*cr*cr)*(.78+.46*mid),.73);
      alb*=mix(1.05,.7,gravel)*(.79+.32*ns(pr*.23));
      // Pair of compressed tracks with intermittent chevron tread.
      float tread=abs(lane)-1.12;
      float track=(1.-smoothstep(.15,.26,abs(tread)))*smoothstep(.39,.66,mid*.4+big*.6);
      float blocks=smoothstep(.22,.35,abs(fract(p.y*6.8+abs(tread)*3.1)-.5));
      alb*=vC.a*(1.-track*(.072+.102*blocks*(1.-far)));  // baked vertex response from Blood
      rough=.94;
      if(hi) N=relief(N,p,(mix(b.rg,d.rg,gravel)*2.-1.)*1.68*(1.-far));
    }
  } else if(id==26){                               // rock: weathered beds that tilt a little, broken by joints, with stains running down and lichen on the ledges
    vec3 an=pow(abs(N),vec3(6.)); an/=an.x+an.y+an.z; vec2 h=vec2(ns(vP.xz*.013),ns(vP.zy*.017+.4))-.5; float bed=vP.y+dot(vP.xz,vec2(.07,-.05))+h.x*3.5+h.y*1.5,along=vP.x*.75-vP.z*.66,b1=floor(bed/1.35+.35*h.y),s1=h11(b1*1.7+3.),fy=fract(bed/1.35+.35*h.y);
    float g=an.x*texture(uNoise,vec3(vP.zy*.75,2.)).r+an.y*texture(uNoise,vec3(vP.xz*.75,2.)).r+an.z*texture(uNoise,vec3(vP.xy*.75,2.)).r,m=an.x*ns(vP.zy*vec2(.11,.17))+an.y*ns(vP.xz*.12)+an.z*ns(vP.xy*vec2(.11,.17)),f=an.x*ns(vP.zy*vec2(.62,.85)+.3)+an.y*ns(vP.xz*.66+.3)+an.z*ns(vP.xy*vec2(.62,.85)+.3); float wd=2.2+3.*h11(b1+9.),jx=along/wd+s1*7.+(m-.5)*.5,jt=smoothstep(.030+fg*.3,.0,abs(fract(jx)-.5)*step(.35,h21(vec2(floor(jx+.5),b1)))+.0)*(1.-an.y),lb=smoothstep(.10,.0,min(fy,1.-fy)*1.35)*(1.-an.y),blk=h21(vec2(floor(jx+.5),b1+5.));
    alb=desat(alb,.75)*(.62+.42*m+.34*f)*(.78+.44*g)*mix(.86,1.12,blk*.7+.3*s1)*mix(vec3(1.04,.99,.94),vec3(.96,1.,1.04),s1); alb*=1.-.50*jt; alb*=1.-.22*lb; float run=ns(vec2(along*.42,vP.y*.021)); alb*=mix(1.,.66,smoothstep(.52,.78,run)*(1.-an.y)); alb=mix(alb,vec3(.17,.17,.115)*(.6+.8*g),smoothstep(.50,.74,f*.45+m*.35+.32*(N.y-.25))*.55); alb=mix(alb,vec3(.16,.135,.095)*(.6+.8*f),smoothstep(.70,.95,N.y)*.55); alb*=mix(1.,.6,uWet); rough=mix(.90,.45,uWet*.8);
    if(hi) N=bump(N,(m*1.3+f*.9+g*.25+blk*.5)*(1.-smoothstep(.12,.9,fg))-jt*.5-lb*.45,.085*(1.-smoothstep(.15,1.2,fg)));
    { vec2 t=an.y>max(an.x,an.z)?vP.xz:an.x>an.z?vP.zy:vP.xy; vec4 a,b; laid(t/2.6,56.,a,b); alb*=mix(1.,lum(pow(a.rgb,vec3(2.2)))*5.,.75)*mix(.7,1.,b.a); if(hi&&an.y>max(an.x,an.z)) N=relief(N,t,(b.rg*2.-1.)*2.2); }      // the grain of real sandstone
  }
#endif

#ifdef P_CUT
  if(id==32&&((vId>>16)&255)==13){                 // a bullet hole in cloth or skin, and the blood that spreads round it: uv -1..1, vC.a: how far it has come
    emi=vec3(0.); vec2 q=uv; if(q.y<0.) q.y*=mix(1.,.78,vC.a); float r=length(q),sd=vC.r*7.,n=ns(uv*.09+sd)*.6+ns(uv*.31+sd)*.4,e=mix(.15,.46,vC.a)*(.50+.95*n+.35*(texture(uNoise,vec3(uv*.55+sd,2.)).r-.5)),hole=smoothstep(.085,.060,length(uv)*(.8+.4*n));
    if(dot(N,V)<0.) N=-N;
    float run=0.,bead=0.; for(int i=0;i<3;i++){ float h=h21(vec2(sd+float(i)*3.7,float(i)+1.)),h2=h21(vec2(float(i)*5.1+2.,sd)),len=vC.a*(.62+.33*h),y=-uv.y-.05,x=uv.x-(h2-.5)*.42-(ns(vec2(uv.y*.35,sd+float(i)))-.5)*.16*smoothstep(0.,.4,y),tip=exp(-pow((y-len)/.05,2.)),w=.022+.016*h2+.016*tip; float d=smoothstep(w*1.3,w*.5,abs(x))*smoothstep(-.03,.03,y)*smoothstep(len+.05,len-.01,y); run=max(run,d); bead=max(bead,d*tip); }      // threads of blood that run down out of the stain
    float soak=smoothstep(e+.16,e-.10,r),lip=exp(-pow((length(uv)-.115-.03*(n-.5))/.030,2.)),dry=smoothstep(.45,1.,vC.a)*smoothstep(e*.45,e,r)*(1.-run);
    alpha=max(max(soak*mix(.72,.94,smoothstep(e,e*.3,r)),run*.95),max(hole,lip*.9)); if(alpha<.06) discard;
    alb=mix(vec3(.034,.0022,.0018),vec3(.017,.0010,.0010),smoothstep(.5,.1,r)); alb=mix(alb,vec3(.022,.0050,.0030),dry*.7); alb=mix(alb,vec3(.055,.0060,.0045),lip*.5); alb=mix(alb,vec3(.004),hole);
    rough=mix(mix(.22,.72,dry),.14,max(run,lip*.8)); rough=mix(rough,.9,hole); spec=.05; if(hi) N=bump(N,lip-hole*1.4+run*.35+bead*.5,.0011);
  } else if(id==32){                               // hair, brows, lashes
    int hp=(vId>>8)&255; if(hp==252){              // one hair of thousands (see the vertex shader)
      emi=vec3(0.); alpha=1.; vec3 o=vec3(vUV.x,1.-abs(vUV.x)-abs(vUV.y),vUV.y); if(o.y<0.) o.xz=(1.-abs(o.zx))*vec2(o.x>=0.?1.:-1.,o.z>=0.?1.:-1.); vec3 T=normalize(vN.xyz); N=normalize(o); float tip_=smoothstep(0.,.84,vN.w);
      alb*=mix(.28,1.20,tip_); wrap=.31; rough=.57; spec=.009;
      hairT=vec4(T,.38+.55*tip_);
      N=normalize(N+.19*T*(tip_-.5));
    } else if(hp>=253){              // hair that has grown (Bodies::grow, after vorbild/kopf): a ribbon of strands, or a single hair of brow or lash
      emi=vec3(0.); N=normalize(vN.xyz); float nv=dot(N,V); if(nv<0.) N=normalize(N-1.1*nv*V); wrap=.30; rough=.50; spec=.014; alpha=1.;
      if(hp==255){ float lk=floor(uv.x*32.),a=fract(uv.x*32.),v=uv.y,n=5.,px=length(vec2(dFdx(a),dFdy(a)))*n,s=a*n+(ns(vec2(lk*3.7+a*3.,v*3.))-.5)*1.6,k=floor(s),h=h21(vec2(k,lk)),near_=1.-smoothstep(.55,1.5,px);
        float edge=smoothstep(0.,.10,a)*smoothstep(1.,.90,a),tip=smoothstep(1.02,.60+.34*h,v)*smoothstep(.02+.16*h,.06+.20*h,v),gap=smoothstep(.50,.30,abs(fract(s)-.5)-.10*h+.16*smoothstep(.4,1.,v)),cov=mix(.78,gap,near_)*edge*tip;
        cov+=(1.-near_)*.25*(1.-v)*edge; alpha=clamp((cov-.20)*2.1,0.,1.); if(cov<.22) discard;
        float round_=(fract(s)-.5)*near_; alb*=mix(.62,1.50,mix(.5,h,near_))*mix(.30,1.10,smoothstep(0.,.55,v))*mix(.62,1.10,lk/31.)*mix(1.,1.-1.1*abs(round_),near_);
        // Preserve the difference between adjacent locks once a pixel
        // covers several filaments. Let the variations travel with the hair.
        float tuft_=h11(lk+2.7)-.5;
        alb=desat(alb,.78)*(1.+tuft_*.61*(1.-near_));
        vec3 tu=dFdx(vP)*dFdy(uv.x)-dFdy(vP)*dFdx(uv.x); tu*=inversesqrt(max(dot(tu,tu),1e-20)); tu=normalize(tu-N*dot(tu,N)+vec3(0.,1e-5,0.)); hairT=vec4(tu,.72+.24*near_); vec3 sd_=cross(tu,N); N=normalize(N+sd_*round_*.6+tu*(h-.5)*.12); rough=clamp(.46+(h-.5)*.18,.3,.7); }
      else if(hp==253){ float st=ns(vec2(uv.x*620.,uv.y*2.5))*.65+ns(vec2(uv.x*1500.,uv.y*4.))*.35; alpha=clamp((uv.y*1.25-st)*4.+.5,0.,1.); if(alpha<.08) discard; alb*=.52+.71*st; spec=.008; rough=.8; }      // what lies under the hair frays out along the hairline
      else spec=.010,rough=.85,hairT=vec4(normalize(cross(N,vec3(.05,1.,0.))),.10);      // a brow is hair too: lit and seen like it at night
    } else {
    vec4 t=texture(uPeople,vec3(uv,float((vId>>8)&255))); bool isHair=((vId>>16)&255)==4; float aRaw=t.a;
    float fade=1.-smoothstep(4.,14.,dist);
    if(isHair && hi && dist<14.){
      float wisp=(ns(uv*vec2(148.,4.))-.5)*.22+(ns(uv*vec2(58.,3.))-.5)*.10;
      aRaw+=wisp*fade*(1.-smoothstep(.60,.95,t.a));
    }
    // Small pictures of hair average a strand with the gap beside it, so the coverage grows as they shrink. The inside of a lock is turned towards the eye and lies in the shade of
    // the head. Locks differ a little in shade and are darker where the strands are packed. All three after Vibe (shaders/people.glsl, MIT).
    vec2 hs=vec2(textureSize(uPeople,0).xy); float hl=max(0.,log2(max(length(dFdx(uv)*hs),length(dFdy(uv)*hs))));
    if(isHair) aRaw=min(aRaw*(1.+.25*hl),1.);
    alpha=aRaw; if(alpha<.36) discard; alpha=clamp((alpha-.36)*2.4+.15,0.,1.); alb*=t.rgb*2.; emi=vec3(0.); wrap=.30; rough=.62; spec=.026;
    if(isHair) N=normalize(vN.xyz);      // a strand is lit by the way it grows, whichever side is seen: turned over, the tips behind the crown would look at the ground and be black
    float nv=dot(N,V); if(nv<0.){ N=normalize(N-(isHair?1.1:2.)*nv*V); if(isHair) alb*=mix(1.,.80,smoothstep(0.,.4,-nv)); }
    if(isHair){ float lock=ns(uv*vec2(26.,1.7)); alb=desat(alb,.70)*mix(.80,1.18,smoothstep(.25,.75,lock))*mix(1.,.85,smoothstep(.55,.15,t.r)); }
    if(isHair && hi && dist<14.){
      // Fine strand variation and natural root darkening along the bangs and hairline.
      float strand=ns(uv*vec2(78.,3.5))-.5, fineS=ns(uv*vec2(185.,6.))-.5;
      float rootOcc=mix(.78,1.04,smoothstep(.38,.86,t.a));
      vec3 tu=dFdx(vP)*dFdy(uv.x)-dFdy(vP)*dFdx(uv.x);
      vec3 strandDir=tu*inversesqrt(max(dot(tu,tu),.000000000001));
      strandDir=normalize(strandDir-N*dot(strandDir,N)+vec3(0.,1e-5,0.));
      hairT=vec4(strandDir,fade);
      float part=ns(uv*vec2(41.,5.)+ns(uv*vec2(9.,7.))*2.2);      // locks with dark partings between them
      alb*=rootOcc*(1.+(strand*.62+fineS*.40)*fade)*mix(1.,.50+.95*smoothstep(.22,.70,part),fade); rough=clamp(rough+(strand*.16+fineS*.08)*fade,.38,.90);
      N=bump(N,(strand*.7+fineS*.45+.35*lum(t.rgb)+1.6*part)*fade,.00085);
    }
    }
  } else if(id==6&&uv.x>=60.){                    // a windscreen that was struck: up to three stars, packed into the tint
    vec2 q=vec2(uv.x-64.,uv.y); float c=0.,frost=0.; int n=0; vec3 st=vC.rgb*1023.+.5;
    for(int k=0;k<3;k++) if(int(st[k])>0) n++;
    for(int k=0;k<3;k++){ int s=int(st[k])-1; if(s<0) continue;
      // Laminated glass splits in nearly straight spokes that run out unevenly, the farther the more blows the pane has had, and rings of short chords between them.
      vec2 at=vec2(float(s%32)/31.,float(s/32)/30.),d=(q-at)*vec2(1.32,.74); float r=length(d),sd=float(s)*.37+float(k),a=atan(d.y,d.x)/6.28318+.5,N_=19.;
      a+=((nsl(vec2(r*1.6,sd),4.)-.5)*.050+(nsl(vec2(r*9.,sd+9.),3.)-.5)*.004)/(6.28318*(r+.05)); float c0=floor(a*N_),id0=mod(c0,N_),off=(h21(vec2(id0,sd))-.5)*.62,w=abs(fract(a*N_)-.5-off)/N_*6.28318*r;
      float L=mix(.08,.34+.28*float(n),pow(h21(vec2(id0+31.,sd)),2.)),t=clamp(r/L,0.,1.),wide=mix(.0012,.0003,t); c=max(c,smoothstep(wide+fw,wide*.4,w)*min(1.,wide*2.4/max(fw,.0004))*(1.-smoothstep(.85,1.,t))*(1.-.45*t));
      for(int j=1;j<6;j++){ float g=float(j),e=h21(vec2(id0,g*3.1+sd)); if(e>.92-.095*g+.03*float(n)) continue; float R=(.010+.0075*g*g)*(1.+.34*(h21(vec2(id0+g*7.,sd))-.5)); c=max(c,smoothstep(.0008+fw,.0002,abs(r*cos((fract(a*N_)-.5)/N_*6.28318)-R-(fract(a*N_)-.5)*R*.25*(e-.4)))*min(1.,.0019/max(fw,.0004))*(.85-.06*g)); }
      frost=max(frost,smoothstep(.034,.004,r)*(.45+.45*ns(d*320.))); }
    alpha=clamp(max(c,frost),0.,1.)*.92; if(alpha<.03) discard; alb=vec3(.60,.65,.64); emi=vec3(0.); rough=.30; spec=.08; if(dot(N,V)<0.) N=-N;
  } else if(id==6){                                       // printed signage
    vec4 t=texture(uAtlas,vec3(fract(uv.x),uv.y,floor(uv.x))); alpha=t.a; if(alpha<.35) discard; alb=desat(t.rgb,.90)*vC.rgb*.90; emi=alb*em*(1.+uNight*3.*smoothstep(.18,.6,lum(alb))); if(em>1.8*uGain) emi*=1.+2.2*uNight; gRetro=((vId>>8)&255)==2?26.:0.;      // neon
    alb*=.80+.3*ns(vP.xz*.4+vP.y*.3); if(par>.5) alpha=1.; if(rough<.68&&dot(vN.xyz,V)<0.){ alb=vec3(.115,.118,.122)*(.7+.6*ns(vP.xz*.9+vP.y*1.7)); emi=vec3(0.); } rough=.55;      // from behind: plain sheet metal; cloth (rough) shows through
  } else if(id==12){                               // foliage: cards cut out by a picture of twigs, lit as one soft crown
    vec2 dx=dFdx(uv),dy=dFdy(uv); float lay=leafLayer(par,length(dFdx(vP))/max(length(dx),1e-7)); vec4 t=textureGrad(uLeaf,vec3(leafUV(uv,par),lay),dx,dy); float thin=min(smoothstep(.55,1.25,dist),smoothstep(.13,.30,dot(Ng,V))); alpha=clamp((t.a-mix(1.02,.5,thin))/max(fwidth(t.a),.02)+.5,0.,1.); if(alpha<.02||thin<.01) discard;      // right before the eye every leaf shrinks into its middle, and so do cards seen from their edge: no dots
    float sh=t.r*1.22+.04,hue=t.g-.5,nl=1.-smoothstep(12.,45.,dist);      // close by every leaf hangs its own way and those within the crown are dark
    { float gr=smoothstep(.0,.35,(alb.g-alb.r)/max(alb.g,.01)); alb=mix(alb,alb.g*vec3(.70,.86,.24)+vec3(.004),gr*.80); }      // summer green is olive, never emerald
    alb=desat(alb,.80)*mix(vec3(1.),vec3(1.22,.96,.62),hue)*sh*mix(.60+.62*t.b,.26+1.22*t.b,nl); N=normalize(vN.xyz+vec3(0,.25,0)+V*.6*max(1.-length(vN.xyz),0.)+((t.g-.5)*2.6*normalize(cross(vN.xyz,vec3(.31,.9,.29))+1e-4)+(t.b-.5)*1.3*vec3(.2,1.,.1))*nl); wrap=.45-.22*nl; rough=.72-.08*nl; spec=.03-.006*nl; alb*=mix(vec3(1.),vec3(1.10,1.10,.92),nl); alb*=mix(1.,.8,uWet);
    float back=max(dot(-N,uSun),0.)*.55+pow(max(dot(-V,uSun),0.),4.)*.8; if(uSunCol.g>.002) emi+=alb*vec3(1.05,1.,.55)*uSunCol*back*shadowAt(vP+uSun*.35,uSun)*.62;      // the sun shining through
  } else {                                         // chain link
    vec2 g=vec2(uv.x+uv.y,uv.x-uv.y)/.085; vec2 f=abs(fract(g)-.5); float d=.5-max(f.x,f.y); float k=fw/.085; alpha=mix(1.-smoothstep(.10-k*.6,.10+k*.6,d),.36,smoothstep(.12,.55,k)); if(alpha<.06) discard; metal=.7; rough=.45;
  }
#endif
#ifdef P_PANE
  { bool screen=uWipe[1].w>.5&&dist<2.6&&par>.10&&par<.30&&vB.x>0.&&abs(N.y)>.22; float wiped=99.,soak=0.; vec2 soakN=vec2(0.),wq=vec2(0.);
    if(screen){ vec3 ln=abs(cross(dFdx(vB),dFdy(vB))); screen=ln.z<ln.x; }
    if(screen){      // when a blade last passed here: the blades are the ones one sees, not a pattern of their own
      wq=vec2(vB.z,dot(vB.xy,uWipe[0].xy));
      if(uWipe[1].y>0.) for(int i=0;i<2;i++){ vec2 d=wq-vec2(i==0?uWipe[0].z:uWipe[0].w,uWipe[2].w); float hand=sign(uWipe[1].z); d.x*=hand; float r=length(d); if(r<.09||r>abs(uWipe[1].z)+.075) continue;
        float th=(atan(d.y,d.x)-asin(min(.057/r,1.))-.075)/1.2217; if(th<0.||th>1.) continue; float u=.5-sin(asin(clamp(1.-2.*th,-1.,1.))/3.),w=uWipe[1].x;
        float a=w>=0.?(u<=w?w-u:w+u):(u>=-w?u+w:2.-u+w); wiped=min(wiped,a/uWipe[1].y); }
      if(uWipe[2].y>0.){      // a sheet of water thrown up by the wheels (after water/wet.py, NVlabs/nanolize code2video-rally, Apache-2.0): lobes and ropes, thinning as a film does, dragged up the glass by the wind
        float t=uWipe[2].x; vec3 e_=vec3(0.); for(int i=0;i<3;i++){ vec2 q=wq+(i==1?vec2(.004,0.):i==2?vec2(0.,.004):vec2(0.)); vec2 f=(q-vec2(uWipe[2].z,uWipe[2].w+.10))/vec2(.86,.72); float far=length(f),h=smoothstep(1.15,.55,far+.45*(ns(q*1.4+uWipe[2].y*31.)-.5));
          vec2 s=q-vec2(0.,.16*log(1.+4.*t)); s+=(vec2(ns(s*1.5),ns(s*1.5+17.3))-.5)*.10; h*=(.25+1.5*pow(ns(s*vec2(3.,1.9)+uWipe[2].y*57.),1.5))*(.5+ns(s*vec2(12.,6.)));
          h*=smoothstep(0.,.03,t-far*.07); e_[i]=max(h*2.1/sqrt(1.+9.*h*h*t)*smoothstep(6.,2.5,t)-.05-.03*t,0.)*uWipe[2].y; }
        if(wiped<t) e_*=.05+.10*smoothstep(.6,.9,ns(vec2(length(wq-vec2(uWipe[0].z,uWipe[2].w))*25.,3.)))*smoothstep(1.2,.1,wiped);
        soak=e_.x; soakN=(e_.yz-e_.x)*vec2(1.,1.); } }
    vec3 Np=N; float dropMask=0., dropRim=0.; vec2 dropDir=vec2(0.);
    // RallyBench-inspired windscreen & side-window raindrops in distortion-free car-local metres (MIT, docs/rain.md & sides.wgsl).
    if(hi && par>.10 && par<.30 && (uRain>.02 || uWet>.18) && dist<14.){
      float rainK=clamp(max(uRain,uWet*.45),0.,1.)*(1.-smoothstep(8.,14.,dist));
      vec3 locN=abs(cross(dFdx(vB),dFdy(vB)));
      bool isSide=locN.z>locN.x;
      vec2 pm=isSide?vec2(vB.x,vB.y):vec2(vB.z,vB.y*1.20);
      // Dual-wiper clearing fans on sloped windscreens: swept arcs clear cleanly and slowly refill behind the blades.
      float clearW=1.;
      if(!isSide && abs(N.y)>.22 && uRain>.08){
        float phaseW=fract(uTime*.44);
        float cArc=1.;
        for(int wi=0;wi<2;wi++){
          vec2 piv=vec2(wi==0?-.28:.24,.78);
          vec2 d=pm-piv;
          float ang=atan(d.x,max(d.y,.03));
          float fan=smoothstep(.66,.54,length(d))*smoothstep(.08,.18,length(d))*smoothstep(-1.15,-.95,ang)*smoothstep(1.15,.95,ang);
          float age=fract(phaseW-clamp((ang+1.05)/2.1,0.,1.)*.55);
          cArc=min(cArc,mix(1.,smoothstep(.04,.82,age)*.75+.08,fan*smoothstep(.08,.35,uRain)));
        }
        clearW=screen?smoothstep(.05,1.9,wiped)*.8+.04:cArc;
      }
      vec2 slp=vec2(0.);
      // Layer 1: delicate running drops trickling down with sinuous micro-trails.
      { vec2 g=pm*vec2(22.,10.5); float col=h11(floor(g.x)*1.37+7.1),t=uTime*(.16+.30*uRain)*(.65+.7*col)+col*19.; g.y+=t*.30;      // a column runs down as one, or drops are cut off square where cells meet
        vec2 f=fract(g)-.5; float sd=h21(floor(g)*1.37+7.1);
        float wig=sin(g.y*6.2832+col*6.28)*.16*(.5+.5*col);
        float x=f.x-wig, y=f.y-sin(t*6.283)*.14;
        float rd1=length(vec2(x*1.55,y*2.2));
        float head=smoothstep(.26,.07,rd1);
        float rim1=smoothstep(.28,.17,rd1)*smoothstep(.07,.19,rd1);
        float tr=smoothstep(.10,.02,abs(x))*smoothstep(-.46,.04,y)*smoothstep(.22,-.04,y);
        float bead=smoothstep(.13,.03,length(vec2(x*2.2,fract(g.y*3.2+sd*5.)-.5)))*tr;
        float on1=step(.32,sd);
        float m1=max(head,bead*.75)*on1;
        slp+=vec2(x*2.0,y*2.8)*m1;
        dropMask=max(dropMask,m1);
        dropRim=max(dropRim,rim1*on1);
        dropDir+=vec2(x,y)*m1;
      }
      // Layer 2: fine clinging micro-beads scattered cleanly across the glass.
      { vec2 g2=pm*56., c2=floor(g2), o2=(h22(c2+3.7)-.5)*.40;
        vec2 d2=fract(g2)-.5-o2;
        float r2=.14+.14*h21(c2+11.3), ld2=length(d2), on2=step(.58,h21(c2+5.9));
        float m2=smoothstep(r2,r2*.25,ld2)*on2;
        float rim2=smoothstep(r2*1.05,r2*.70,ld2)*smoothstep(r2*.30,r2*.75,ld2)*on2;
        slp+=d2*(m2*4.2);
        dropMask=max(dropMask,m2*.85);
        dropRim=max(dropRim,rim2*.80);
        dropDir+=d2*m2;
      }
      float kDrop=rainK*clearW;
      dropMask*=kDrop;
      dropRim*=kDrop;
      if(dropMask>.01){
        vec3 T2=vec3(0.,1.,0.)-N*N.y; float l2=length(T2); T2=l2>1e-3?T2/l2:vec3(1.,0.,0.);
        vec3 T1=normalize(cross(T2,N));
        Np=normalize(N+(T1*slp.x+T2*slp.y)*(.55*kDrop));
      }
    }
    if(par>.30 && dist<36.){
      vec2 wall_=vec2(dot(vP.xz,vec2(N.z,-N.x)),vP.y);
      float bow_=(nsl(wall_*vec2(.086,.054),2.)-.5)*.062;
      Np=normalize(Np+vec3(N.z,.58,-N.x)*bow_);
    }
    if(soak>.004) Np=normalize(Np+vec3(soakN.y*.5,soakN.y,soakN.x)*-2.6);
    vec3 R=reflect(-V,Np); float F=.06+.94*pow(1.-clamp(dot(Np,V),0.,1.),5.); vec3 windowSky=ENV(R,.05);
    if(par>.30){                         // a shop window looks at the houses across the street, the sky shows only above their roofs
      windowSky=localCity(R,mix(.9,.2,dropMask),streetIn(N,R,windowSky)); F=mix(F,1.,.06); }
#ifdef CITY_CAPTURE
    if(par>.10 && par<.30 && uCityMix>0.){
      windowSky=localCity(R,mix(.48,.12,dropMask),windowSky);
      F=mix(F,.135+.865*pow(1.-clamp(dot(Np,V),0.,1.),4.),uCityMix*(1.-smoothstep(4.,19.,distance(vP,uCityAt))));
    }
#endif
    vec3 c=mix((par>.30?vec3(lum(alb))*.6:alb)*.25*uPal[16].w,windowSky,par>.30?min(F*2.2,1.):F),dl=vec3(0.),sl=dl; lamps(vP,Np,V,mix(.15,.06,dropMask),0.,dl,sl);
    c+=uSunCol*pow(max(dot(R,uSun),0.),mix(700.,240.,dropMask))*5.*shadowAt(vP,N)+sl*(.6+1.5*dropMask);
    if(dropMask>.01){
      float bottomCres=smoothstep(.0,.10,-dropDir.y);      // a drop is clear: it turns the view upside down, dark above, a small bright crescent below
      vec3 beadCol=windowSky*(.14+1.05*bottomCres)+dl*.12*bottomCres;
      c=mix(c,beadCol,clamp(dropMask*.48+dropRim*.36,0.,.72));
      c+=windowSky*(dropRim*bottomCres*.5);
    }
    float opacity=F+.16+par+dropMask*.09+dropRim*.12;
    int glazing=(vId>>8)&255;
    if(glazing==23){
      vec2 sides_=min(uv,1.-uv);
      float rim_=1.-smoothstep(.003,.012+fw*.55,min(sides_.x,sides_.y));
      opacity=.064+.085*F+.34*rim_;
      c+=rim_*(windowSky*.42+uSunCol*(.11+.22*max(dot(R,uSun),0.)));
    } else if(uGlassCount>0 && (glazing==84 || glazing==31) && abs(Ng.y)<.05){
      // Physics removes these panes and rebuilds the frame on breakage.
      vec2 span_=vec2(vC.a*5.1,float((vId>>16)&255)*.02);
      vec2 offset_=(uv-.5)*span_;
      vec3 centre_=vP-vec3(abs(N.z)*offset_.x,offset_.y,abs(N.x)*offset_.x);
      vec2 key_=floor(centre_.xz*2.+.37)+floor(centre_.y)*vec2(.73,.41);
      c=fractured(c,centre_,uv,key_,V,fw,false);
    }
    // Four mipmapped views of the actual meadow. The overlap around
    // diagonals avoids a hard jump as the player walks across the plot.
    if(uSky.w<0. && abs(vC.a-.045)<.003 && (glazing==21 || glazing==22)) {
      float outward=dot(vN.xyz,V);
      vec2 bars=vec2(glazing==22?4.:2.,2.);
      vec2 cell=uv*bars;
      vec2 rim=min(fract(cell),1.-fract(cell));
      float rebate=min(rim.x,rim.y);
      vec2 onWall=vec2(vB.x+vB.z,vB.y);
      float streak=ns(onWall*vec2(1.7,.08))-.5;
      float pane=h21(floor(cell)+vec2(7.11,3.8))-.5;
      // Slight bend in the glass and parallax relative to the tree line.
      vec3 ray=R+(vB-vec3(5.41,3.55,3.44)-vN.xyz*7.)*.055;
      ray.y+=.018*pane+.005*streak;
      vec2 xz=abs(ray.xz);
      float side=smoothstep(.72,1.28,xz.x/max(.001,xz.y));
      vec2 rz=vec2(-sign(ray.z)*ray.x*.28125,-.50*ray.y)/max(.01,xz.y)+.5;
      vec2 rx=vec2( sign(ray.x)*ray.z*.28125,-.50*ray.y)/max(.01,xz.x)+.5;
      // Avoid atlas bleed and nearby transient objects at the lower edge.
      vec3 az=vec3(clamp(rz,vec2(.02),vec2(.98,.82)),ray.z>0.?10.:8.);
      vec3 ax=vec3(clamp(rx,vec2(.02),vec2(.98,.82)),ray.x>0.?11.:9.);
      float lod=clamp(fw*37.,.07,2.4);
      vec3 reflected=mix(textureLod(uMat,az,lod).rgb,textureLod(uMat,ax,lod).rgb,side);
      float fres=pow(1.-clamp(abs(outward),0.,1.),3.);
      float underRoof=(1.-smoothstep(5.28,5.48,vB.x))*(1.-smoothstep(.2,.4,abs(vB.z)))*(1.-smoothstep(2.7,3.1,vB.y));
      vec3 paneTint=vec3(.014,.013,.012);
      vec3 shine=lin(reflected)*vec3(.245,.264,.282)*(.56+fres);
      c=(paneTint+shine)*(.51+.49*smoothstep(.01,.15,rebate))*(1.+.15*pane+.08*streak);
      c*=1.-underRoof*.53;
      float eave=1.-smoothstep(.87,.99,uv.y);
      c*=.53+.47*eave;
      opacity=.75+.19*fres;
      if(outward<0.) { c=paneTint; opacity=.12+.21*fres; }
    }
    if(soak>.004){ float body=1.-exp(-soak*3.4),lip=clamp(length(soakN)*3.2,0.,1.); vec3 day=ambient(vec3(0.,1.,0.),vP.y)+uSunCol*.25; c=mix(c,mix(vec3(.17,.145,.115),vec3(.46,.45,.42),lip*.8)*day+windowSky*.10+dl*.2,body); opacity=mix(opacity,.93,body); }
    if(par>.30){  // real shop interiors, with less tint after dark
      float film=ns(vec2(dot(vP.xz,vec2(N.z,-N.x))*1.6,vP.y*.18));
      c*=vec3(.95,1.,.98); opacity+=.10*film-.24*uNight;
    }
#ifdef VIEW
    discard;
#endif
    oC=out_(c,clamp(opacity,0.,1.)); return; }      // clear panes, blended
#endif

#ifdef P_BASE
  if(id==0&&((vId>>8)&255)==246){                 // pressed grille, UV in metres on the bumper
    // Two staggered triangular lattices. Fade into their area average before the
    // wires become subpixel, including at grazing angles on the curved ends.
    float cell=.0205, footprint=fw/cell;
    vec2 g=uv/cell, period=vec2(1.,1.73205);
    vec2 a=mod(g,period)-period*.5, b=mod(g+period*.5,period)-period*.5;
    vec2 p=abs(dot(a,a)<dot(b,b)?a:b);
    float edge=max(p.x,dot(p,vec2(.5,.866025))), aa=clamp(footprint*.6,.012,.22);
    float visible=1.-smoothstep(.20,.68,footprint);
    float rib=mix(.28,smoothstep(.424-aa,.424+aa,edge),visible);
    float housing=step(.59,uv.y)*smoothstep(.436,.451,abs(uv.x));
    rib*=1.-housing;
    alb=mix(vec3(.002,.0025,.003),vec3(.067,.075,.09),rib);
    rough=mix(.82,.38,rib); metal=.53*rib; spec=.018+.024*rib;
    if(hi) N=bump(N,smoothstep(.37,.49,edge),.00165*visible*(1.-housing));
  } else if((id==0||id==16)&&((vId>>8)&255)==245){ // each rear cell has a perimeter light guide and a fluted reflector
    vec2 d=abs(uv)-vec2(.052,.021);
    float r=length(max(d,vec2(0.)))+min(max(d.x,d.y),0.);
    float a=clamp(fw,.0006,.012);
    float guide=1.-smoothstep(.004-a,.004+a,abs(r-.011));
    float core=1.-smoothstep(.001-a,.001+a,r);
    float flute=.5+.5*cos(uv.x*753.98)*(1.-smoothstep(.001,.006,fw));
    alb=vec3(.18,.002,.003)+vec3(.50,.009,.006)*guide+vec3(.16,.003,.003)*core*flute;
    clear=.86; rough=.15; spec=.045;
    float stop=step(1.2,em/max(.0001,uGain));
    emi=vec3(1.,.017,.008)*em*(.04+guide*1.35+core*mix(.09,.92,stop)*(.65+.45*flute));
  } else if(id==0&&par>.80&&rough<.15){                   // vehicle tail/indicator/reverse polycarbonate lens over a chrome reflector
    clear=.92; rough=.10; spec=.055; vec3 L_=lampLens(uv,N,V,par>.965); alb=mix(alb*mix(.55,.95,smoothstep(.1,.35,alb.g)),alb,smoothstep(.0,.3,alb.b))*mix(.30,1.55,L_.x)*L_.z+alb*L_.y*.5;
    if(hi) N=bump(N,L_.x,.0012);
  } else if(id==0&&((vId>>8)&255)!=3&&((vId>>8)&255)!=5&&rough>.55&&abs(Ng.y)<.45&&dist>2.2&&dist<42.){      // smooth architectural plaster / painted masonry walls (exclude close cockpit interior trim)
    vec2 wp=vec2(dot(vP.xz,vec2(-Ng.z,Ng.x)),vP.y);
    vec4 pc=FINE(wp/3.0,29.),pr=FINE(wp/3.0,30.);
    float m=smoothstep(42.,14.,dist);
    alb*=mix(vec3(1.),lin(pc.rgb)*4.6*mix(1.,pr.a,.48),.42*m);
    rough=clamp(rough+(pr.b-.55)*.30*m,.45,1.);
    if(hi) N=relief(N,wp,(pr.rg*2.-1.)*(.55-.42*indoors_(vP))*m);
    float out_k=m*(1.-indoors_(vP));
    if(out_k>.01){                                 // old paint outdoors: it blisters off in flakes, first low down and under ledges, and leaves primer and grey plaster with a dark rim
      float big=ns(wp*.23+5.3),fl=texture(uNoise,vec3(wp*.55,2.)).r*.55+texture(uNoise,vec3(wp*1.9+.3,2.)).r*.45,at=.80-.16*smoothstep(.50,.80,big)-.07*exp(-max(vP.y-.1,0.)*1.6),off=smoothstep(at,at+.012+fw*.6,fl),rim=smoothstep(at-.030,at,fl)*(1.-off);
      vec3 under=mix(vec3(.33,.31,.28),vec3(.20,.185,.165),smoothstep(at+.03,at+.09,fl)); alb=mix(alb,under*(.8+.4*pr.a),off*.80*out_k); alb*=1.-.35*rim*out_k; rough=mix(rough,.92,off*out_k);
      if(hi) N=bump(N,-off*close,.0012*out_k);
    }
  } else if(id==7&&((vId>>8)&255)==249){   // rolled enamel and weathered girders
    vec2 side=abs(N.x)>abs(N.z)?vP.zy:vP.xy;
    if(abs(N.y)>.75) side=vP.xz;
    float dirt=ns(side*vec2(.65,.39)), streak=ns(side*vec2(4.7,.26)), flake=ns(side*5.4);
    float seam=abs(fract((vP.y-26.42)*.5+.5)-.5);
    float band=1.-smoothstep(.007,.017+fg,seam);
    float wetRun=ns(side*vec2(1.7,.046));
    float low=1.-smoothstep(26.4,27.4,vP.y);
    // Pale sheets keep their enamel and rust in runs below the lap, the dark girders all over.
    float enamel=smoothstep(.16,.42,lum(alb)),below=fract((28.42-vP.y)*.5)*2.;
    float runs=smoothstep(.56,.74,ns(side*vec2(3.3,.06)+5.)+.22*(flake-.5))*exp(-below*1.5)*enamel;
    float oxide=smoothstep(.54,.65,.25*streak+.36*flake+.21*dirt+.18*wetRun+.09*band+.09*low+.10*runs);
    oxide=max(oxide*(.37+.53*low+.08*band),.80*runs);
    alb*=mix(mix(.65,.88,enamel),mix(1.18,1.06,enamel),wetRun)*(1.-mix(.27,.12,enamel)*low);
    alb*=mix(mix(.67,.86,enamel),mix(1.16,1.06,enamel),.65*dirt+.35*streak)*(1.-.41*band);
    alb=mix(alb,vec3(.40,.29,.185),enamel*(.10+.38*low*dirt));
    alb=mix(alb,mix(vec3(.085,.026,.010),vec3(.29,.105,.032),flake)*(.7+.5*dirt),oxide);
    rough=mix(.56,.91,oxide);
    metal=.18;
  } else if(id==7&&(((vId>>8)&255)==251||((vId>>8)&255)==250)){
    // Panel space survives rolling and all subsequent vehicle motion.
    vec2 q=vec2(vK.x+.71*vK.z,vK.y+.43*vK.z-.18*vK.x);
    float age_=16.*vN.w;
    // One advancing burn boundary, high at the tail and low at the
    // motor. Fine structure changes only the lip, never the whole flank.
    float broad_=ns(q*.086+2.)-.5,fold_=ns(q*.28+7.)-.5;
    float front_=clamp(.53-.21*vK.x-.27*(vK.y-.74)+.23*broad_,0.,1.);
    float burn_=smoothstep(.3+.81*front_,.69+.81*front_,age_);
    float edge_=vK.x+1.47+.96*(vK.y-.74)+.42*broad_+.11*fold_;
    float char_=burn_*smoothstep(-.32,.22,edge_);
    float lip_=burn_*(1.-smoothstep(.02,.24,abs(edge_)));
    float bubble_=lip_*smoothstep(.46,.79,ns(q*1.95));
    float ash_=smoothstep(.57,.98,N.y)*(.74+.31*broad_);
    vec3 coal_=mix(vec3(.008,.008,.009),vec3(.096,.097,.098),ash_)*(1.+.19*broad_);
    alb=mix(alb,coal_,char_)*(1.-.26*bubble_);
    float tear_=smoothstep(.48,.84,vC.a)*burn_;
    alb=mix(alb,vec3(.098),tear_*.46);
    metal=mix(.32,0.,char_)+.32*tear_;
    rough=mix(.33,.96,char_)-.08*bubble_;
    spec=mix(.04,.018,char_);
    float ember_=tear_*(1.-smoothstep(1.6,13.,age_));
    emi=vec3(.93,.085,.007)*ember_*(.8+.2*sin(29.*uTime+q.x*18.));
    if(hi) N=bump(N,bubble_,.0011*close);
  } else if((id==7||id==0)&&(((vId>>8)&255)==3||((vId>>8)&255)==252)){      // as in vorbild/ecke.metal: thick old paint that flakes off iron (7) or wood (0); 252: castings that never were painted
    bool bare=((vId>>8)&255)==252; vec3 an=abs(Ng); vec2 q=an.y>.7?vP.xz:vec2(vP.x*.8+vP.z*.6+(vP.x*.6-vP.z*.8)*.35,vP.y); if(id==0) q*=vec2(1.6,.55);
    float mid=ns(q*1.7),fine_=texture(uNoise,vec3(q*9.1,2.)).r,n=ns(q*2.3)*.45+ns(q*6.1+3.)*.35+texture(uNoise,vec3(q*3.7,2.)).r*.20,m2=ns(q*3.1+5.)*.5+ns(q*8.3+1.)*.5,wd=.010+fw*.4;
    float ru=smoothstep(.555,.555+wd,n+(id==7?.10*smoothstep(.22,.0,vP.y-.14):0.)),pr=smoothstep(.640,.640+wd,m2),rim=smoothstep(.525,.555,n)*(1.-ru);
    alb*=.66+.62*mid; alb=mix(alb,alb*1.35+.012,rim*.6);
    if(id==7){ if(!bare) alb=mix(alb,vec3(.34,.30,.22),.75*pr*(1.-ru)); alb=mix(alb,mix(vec3(.10,.040,.020),vec3(.30,.125,.045),fine_),ru*(bare?.7:.9)); metal=bare?.6*(1.-ru):0.; rough=mix(bare?.42:.40+.22*mid,.92,ru); clear=0.; }
    else { alb=mix(alb,vec3(.27,.20,.135)*(.55+.7*texture(uNoise,vec3(vec2(q.x*7.,q.y*.5),2.)).r),max(ru,.6*pr)); rough=mix(.46,.88,max(ru,pr)); }
    alb*=1.-.30*smoothstep(.55,.75,ns(vec2(q.x*4.3,q.y*.40))); if(hi) N=bump(N,(fine_*.35-ru-.5*pr*(1.-ru))*max(close,.0),.0011);
  } else if(id==7){                                // metal; param = bare metal amount
    metal=par; float s=ns(uv*vec2(.7,3.)); rough=clamp(rough*(.75+.5*s),.05,1.); alb*=.82+.3*s; float rust=smoothstep(.60,.86,ns(uv*vec2(.37,.21)+vP.zx*.043)*.65+ns(uv*vec2(1.9,.55))*.45)*(1.-par); alb=mix(desat(alb,.82)*mix(.92,1.,par),vec3(.16,.075,.035),rust*.40); clear=(1.-par)*.35*(1.-rust);
  } else if(id==8||id==9){                         // planks / skate-lite plywood
    int finishCode=(vId>>8)&255;
    if(id==8 && finishCode==245){       // windfall: broken bark, grey lichen and a damp moss cap
      vec2 p=vP.xz+vP.y*vec2(.59,.83);
      float patch=ns(p*.47)*.48+ns(p*1.13)*.27+ns(p*2.83)*.25;
      float detail=texture(uNoise,vec3(p*1.12,2.)).r;
      float fibre=abs(ns(uv*vec2(3.92,.47)+.06*ns(uv*.85))-.5);
      float bark=smoothstep(.02,.22,fibre)*.36+detail*.42+.22*ns(p*1.4);
      float moss=smoothstep(.53,.73,patch+.45*(detail-.5)+.31*(N.y-.63));
      float lichen=smoothstep(.63,.74,ns(p*.87)*.41+.34*detail+.25*ns(p*3.35));
      alb=mix(alb*vec3(.54,.51,.44),vec3(.165,.16,.122),lichen*.63);
      alb=mix(alb,vec3(.049,.059,.011),moss)*(.23+1.28*bark);
      rough=.94;
      if(hi) N=bump(N,bark*close,.012);
    } else if(id==8&&finishCode>=115&&finishCode<=117){ // cottage siding, individual oak planks and polished walnut
      bool siding=finishCode==115, floorOak=finishCode==116;
      vec2 p=floorOak?uv*vec2(1.,.144):uv;
      float wave=ns(p*vec2(1.22,5.6));
      float grain=ns(vec2(p.x*1.85,p.y*71.+wave*1.9));
      float fine=ns(vec2(p.x*4.6,p.y*219.+wave*5.2));
      float fiber=(grain-.5)*.62+(wave-.5)*.38+(fine-.5)*.26*close;
      if(siding){
        float row=floor(uv.y/.0755);
        float edge_=1.-smoothstep(.0,.11+f2.y*4.,fract(uv.y/.0755));
        float nearBase=1.-smoothstep(.05,.46,uv.y);
        float splash=ns(uv*vec2(23.,31.));
        alb*=1.-edge_*.16-nearBase*smoothstep(.57,.84,splash)*.57;
        float stain=ns(vec2(uv.x*2.35,row*.39));
        alb*=1.+fiber*.12-.13*smoothstep(.66,.98,stain);
        rough=.62+.14*grain;
      }else{
        float seam=floorOak?1.-smoothstep(.0,.017+f2.y*.58,min(uv.y,1.-uv.y)):0.;
        alb*=vec3(.99,1.,1.)*(1.+fiber*.43)*(1.-.48*seam);
        alb=mix(alb,vec3(lum(alb)),.14);
        rough=clamp(rough+.12*fiber+.16*seam,.21,.6);
        if(hi) N=bump(N,close*(fiber*.26-seam),.0011);
      }
    }else if(id==8&&par>.5){ float wv=ns(uv*vec2(.45,.33))-.5,n1=ns(vec2(uv.x*1.15+wv*.20,uv.y*.17)),n2=ns(vec2(uv.x*2.3-wv*.3+.37,uv.y*.42+.61)),fr=smoothstep(.0,.15,abs(n1-.5))*(.55+.45*smoothstep(.0,.13,abs(n2-.5))),br=mix(.62,fr*(.72+.5*ns(uv*vec2(3.1,2.3))),max(close,.35)); alb=desat(alb,.55)*vec3(1.05,1.03,1.)*(.30+1.55*br); rough=.95; if(hi) N=bump(N,br*close,.016); }      // bark: ridges between furrows that part and meet again up the trunk
    else if(id==9&&par>.5){                  // painted construction panels, in metres
      vec2 p=vec2(dot(vP.xz,vec2(N.z,-N.x)),vP.y);
      float seam=pline(p.x/1.22,.005,fwidth(p.x)/1.22);
      vec4 grain=vec4(lin(FINE(p/2.4,29.).rgb),.5);
      float runs=ns(p*vec2(.88,.055)),soil=1.-smoothstep(.15,.80,vP.y+.24*runs);
      alb=desat(alb,.69)*mix(vec3(1.),grain.rgb*4.8,.72)*(.58+.40*runs)*(1.-.6*seam);
      alb=mix(alb,vec3(.057,.048,.036),soil*.44); rough=.68+.22*runs;
      if(hi) N=bump(N,grain.a*.36*close-seam,.002);
    }
    else { float w=id==8?.14:1.22; float k=floor(uv.y/w); float f=fract(uv.y/w); vec2 q=vec2(uv.x*.35+h11(k)*7.,uv.y*(id==8?3.5:1.2)); float gr=ns(q)*.7+ns(q*vec2(3.,4.))*.3;
    alb=desat(alb,.86)*(.62+.55*gr)*(id==8?.82+.3*h11(k+2.):1.); float j=pline(uv.y/w,.004/w,f2.y/w); alb*=1.-.65*j; rough=id==8?.75:.55; if(hi) N=bump(N,gr*close-j,.0016);
    if(id==9){ float sc=smoothstep(.56,.72,texture(uNoise,vec3(uv*vec2(.12,1.9),0.)).r); alb=mix(alb,alb*.58,sc*.5); alb*=1.-.35*smoothstep(.55,.8,ns(uv*.17+.2)); } }
  } else if(id==11){ float w=ns(uv*2.3); alb=desat(alb,.94)*(.88+.10*w+.08*ns(uv*7.1)); wrap=.30; rough=.95; spec=.03;           // cloth
    if(par>.5&&((vId>>8)&255)!=248){           // sun-bleached canvas; 248 is the sleeve of the infantry
      float x=dot(vP.xz,normalize(vec2(N.z,-N.x)+vec2(.0001)));
      float fold=cos(x*16.+w*.65)*(1.-smoothstep(12.,32.,dist));
      float grime=ns(vec2(x*.85,vP.y*.32));
      alb=desat(alb,.72)*(.53+.28*grime+.09*fold); wrap=.17;
      if(hi) N=bump(N,(fold+w*.34)*close,.004);
    }
    if(hi&&((vId>>8)&255)==248){               // sleeve and glove of the infantry, uv in metres, .30 once round the arm: ripstop, twill, broken creases, dust and wear
      float px=max(length(dFdx(uv)),length(dFdy(uv)));
      vec2 q=abs(fract(uv/.0075)-.5);
      float rib=smoothstep(.38,.48,max(q.x,q.y))*(1.-smoothstep(.0010,.0026,px));
      float twill=sin((uv.x+uv.y)*3141.593)*(1.-smoothstep(.00035,.0009,px));
      float a=1.-abs(2.*ns(vec2(uv.x*6.6667+uv.y*3.,uv.y*8.))-1.),b=1.-abs(2.*ns(vec2(uv.x*3.3333-uv.y*5.,uv.y*13.+.37))-1.);
      float crease=smoothstep(.72,.98,a)*.65+smoothstep(.76,.98,b)*.5;
      float dust=smoothstep(.42,.70,ns(uv*vec2(3.3333,2.9)+.61)),worn_=smoothstep(.55,.80,ns(uv*vec2(10.,7.3)+.23));
      alb*=(1.-.30*crease)*(1.+.13*rib+.10*twill);
      alb=mix(alb,vec3(.245,.190,.130),.30*dust); alb*=1.+.28*worn_*(1.-crease);
      N=bump(N,crease*-.0011+rib*.00013+twill*.00005,1.);
    }
  } else if(id==16&&((vId>>8)&255)==240){  // street luminaire, independent of vehicle lenses and signs
    float lit_=smoothstep(.01,.32,uNight);
    emi=alb*(em+1.5*uGain)*lit_;
    alb*=mix(.32,1.,lit_);
  } else if(id==16&&par>.86&&par<.94){           // a lit lamp: the bulb burns through the rings of its lens, the edge stays deep in colour
    vec3 L_=lampLens(uv,N,V,par>.91); float r=length(uv),hot=exp(-r*r/.0009); clear=.92; spec=.055; emi=em*(1.+3.5*uNight)*(alb*mix(alb,vec3(1.),smoothstep(.1,.35,alb.g)*.8)*(.10+.55*exp(-r*r/.006))*mix(.45,1.5,L_.x)*L_.z+mix(alb,vec3(1.,.62,.40),.35*hot)*hot*mix(.6,1.3,L_.x)*1.5); alb*=.35*L_.z;
  } else if(id==16){ emi=alb*(em+1.5*uGain)*(1.+1.65*step(.97,par));  // extra gain for thin neon tubes
  } else if(id==17){                               // car paint under clear coat. Some colours carry flakes, all carry dust near the sills and streaks where the rain ran down
    // The paint stays on the panel as it moves and crumples. Only the light should travel across it.
    bool enamel=((vId>>8)&255)==42;
    vec3 b=vB; bool flakes=enamel||(vId>>24&1)!=0; clear=1.; rough=max(rough,.42);
    vec3 pigment=alb;
    if(!enamel){ float hi_=max(alb.r,max(alb.g,alb.b)),loud=(hi_-min(alb.r,min(alb.g,alb.b)))/max(hi_,.02); alb=mix(alb,max(desat(alb,1.38),vec3(.003))*mix(.27,.86,smoothstep(.06,.50,lum(alb))),smoothstep(.25,.85,loud)); }      // the pigment of a strong colour is deep, the clear coat makes it bright
    if(!enamel) alb*=(.81+.034*ns(b.xz*.5+b.y*vec2(.13,.21)))*mix(1.,.52,smoothstep(.22,.80,lum(alb)));      // a white car is no lamp: below it the coat and the shape can be seen
    float dust=smoothstep(.85,.22,b.y)*(.45+.55*ns(b.xy*vec2(.7,1.3)+b.z)),run=smoothstep(.50,.95,ns(vec2(b.x*2.1+b.z*1.7,b.y*.16+.3)))*smoothstep(.55,.25,abs(N.y));
    // Komorebi wheel-arch & rear-tail spray pattern (MIT, assets/car/materials.js): road grime builds behind arches and on the tail.
    float wf=exp(-pow((b.x-1.25)*1.8,2.))+exp(-pow((b.x+1.30)*1.9,2.)),tail=smoothstep(-1.45,-2.15,b.x)*smoothstep(.92,.26,b.y);
    dust=max(dust,max(run*.30,(wf*smoothstep(.74,.18,b.y)*.55+tail*.48)*(.35+.65*ns(b.xz*3.1+b.y*4.))))*mix(.45,1.,smoothstep(.02,.22,lum(alb)));
    if(!enamel){ alb=mix(alb,vec3(.13,.115,.10),dust*.18); clear=1.-dust*.40; alb*=mix(.42,1.,smoothstep(.10,.92,b.y+.30*N.y));      // the street below takes light from the flanks
    if(hi&&flakes){ alb*=mix(.74,1.22,pow(clamp(dot(N,V),0.,1.),1.4)); metal=.38; rough=.38; float c0=1.-smoothstep(.0008,.0026,length(fwidth(b)));
      if(c0>0.) alb*=1.+c0*(h21(floor(b.xy*690.)+floor(b.z*690.)*7.)-.5)*.23; } }
    if(enamel){  // Bandit 427. The stripes share the panel's position even when a hinge opens.
      float z=abs(b.z), w=clamp(fwidth(b.z)*.58,.0007,.045);
      float upper=smoothstep(.796,.810,b.y);
      float bands=(smoothstep(.033-w,.033+w,z)-smoothstep(.244-w,.244+w,z))*upper;
      float key=(1.-smoothstep(.003-w,.003+w,abs(z-.257)))*upper;
      float sill=step(.79,z)*(1.-smoothstep(1.05,1.12,abs(b.x-.045)));
      float line=abs(b.y-(.296-.012*b.x)), h=clamp(fwidth(b.y)*.58,.0006,.03);
      float rocker=sill*(1.-smoothstep(.032-h,.032+h,line));
      key+=sill*(1.-smoothstep(.004-h,.004+h,abs(line-.046)));
      float ink=max(bands,rocker);
      // Tinted metallic base underneath a neutral dielectric coat. Darken
      // the face at grazing incidence (flop), keeping the customer's colour.
      // Resolve the shoulder crease continuously instead of interpolating
      // between irregularly spaced rows of triangles on the two doors.
      if(hi && (vId>>25&1)==0 && z>.865 && b.y>.59 && b.y<.89 && abs(b.x)<.80){
        vec3 up=normalize(vK);
        float tilt=dot(N,up);
        float target=-.035-.11*(1.-smoothstep(.59,.685,b.y))
                     +(.34+.037*b.x)*smoothstep(.768,.830,b.y);
        float panel=smoothstep(.868,.895,z)*smoothstep(.59,.666,b.y)
                   *(1.-smoothstep(.838,.882,b.y))*(1.-smoothstep(.56,.80,abs(b.x)));
        float blendPanel=panel*(1.-smoothstep(.13,.25,abs(target-tilt)));
        vec3 tangent=normalize(N-up*tilt+N*.00001);
        N=normalize(mix(N,tangent*sqrt(1.-target*target)+up*target,blendPanel));
      }
      float facing=clamp(dot(N,V),0.,1.);
      float flakeAA=1.-smoothstep(.0007,.0024,length(fwidth(b)));
      float fleck=0.;
      if(hi&&flakeAA>0.) fleck=(h21(floor(b.xy*710.)+floor(b.z*710.)*7.)-.5)*flakeAA;
      float saturation=1.-min(pigment.r,min(pigment.g,pigment.b))/max(.01,max(pigment.r,max(pigment.g,pigment.b)));
      vec3 tone=max(desat(pigment,1.+.13*saturation),pigment*.46);
      float flake=mix(.60,1.01,facing*facing)+.22*fleck;
      float base=mix(.39,.36,smoothstep(.22,.80,lum(pigment)));
      float occlusion=mix(.38,1.,smoothstep(.10,.99,b.y+.27*N.y));
      float film=clamp(dust*(.13+.30*smoothstep(.48,.16,b.y)),0.,.42);
      alb=mix(tone*(base*flake),vec3(.009,.011,.014),ink);
      alb=mix(alb,vec3(.26,.205,.135),key*.92);
      alb=mix(alb,vec3(.080,.061,.049),film*.11)*occlusion;
      metal=mix(.38,.46,ink)*(1.-film*.40);
      clear=(1.-.35*ink)*(1.-.38*film);
      rough=mix(.30,.34,ink)+.14*film-.026*fleck;
    }
    if((vId>>25&1)!=0){                      // bent: the folds again, sharp to the pixel, scuffs where something rubbed, and a little bare metal where a fold is sharp enough to crack the paint
      bool real=vK.x<-.5; vec4 f=folds(b); vec3 k=real?vec3(0.):max(vK-.015,0.); float cr=real?vK.y:0.,bent=smoothstep(.01,.06,vN.w),dm=min(k.x+k.y+k.z,1.); if(hi) N=bump(N,crease(f,k)*bent,.8);
      float n=ns(b.xy*.42+b.z*.31),m=ns(b.zy*1.3+b.x*.9),near=smoothstep(.10,.42,vN.w),rub=near*smoothstep(.55,.72,n*.5+m*.5+dm*.20)*(real?.35:1.),lines=ns(vec2(b.x*.55+b.z*.5,b.y*4.6)); rub*=smoothstep(.40,.64,lines)*.9+.1;
      vec4 e4=smoothstep(vec4(.80),vec4(.985),abs(f))*vec4(k.x+k.z*.5,k.x+k.z*.5,k.x*.6,k.y); float crack=max(max(e4.x,e4.y),max(e4.z,e4.w)); crack=smoothstep(.16,.46,crack*(.35+1.3*m)*smoothstep(.42,.60,n+dm*.12)); if(real) crack=smoothstep(.50,.62,cr*.75+(ns(b.xy*17.+b.z*13.)-.5)*.55+(m-.5)*.3)*.8;
      vec3 mark=mix(vec3(.115,.11,.105),vec3(.05,.047,.044),smoothstep(.03,.30,lum(alb))); alb=mix(alb*mix(1.,.80,smoothstep(.05,.7,dm)),mark,rub*.80);
      // what it scraped along leaves long thin scratches, and where the sheet is bent hardest the paint flakes off in sharp-edged chips down to the primer
      float hurt=smoothstep(.05,.20,vN.w),scr=hurt*(.35+.65*dm)*smoothstep(.56,.68,ns(vec2(b.x*1.3+b.z*1.1,b.y*74.+b.x*3.)))*smoothstep(.40,.56,ns(b.xy*vec2(1.7,5.)+b.z*2.3+7.)),crest=max(max(abs(f.x),abs(f.y)),abs(f.w)),chip=hurt*smoothstep(.55,.58,ns(b.xy*3.1+b.z*2.7)*.50+ns(b.zy*31.+b.x*27.)*.22+smoothstep(.45,.95,crest)*.24+(n-.5)*.5+min(dm,.5)*.10); if(real) chip=smoothstep(.62,.66,cr*.62+(ns(b.xy*9.+b.z*7.)-.5)*.45+(ns(b.zy*41.+b.x*33.)-.5)*.35+(m-.5)*.25), scr*=.45;
      alb=mix(alb,mix(vec3(.30,.29,.28),vec3(.10,.095,.09),smoothstep(.05,.40,lum(alb))),max(scr*.85,chip*.9)); clear*=1.-.85*max(scr,chip); rough=mix(rough,.74,max(scr,chip));
      alb=mix(alb,vec3(.20,.195,.19),crack*.75); metal=max(metal,crack*.55); clear*=1.-.80*max(rub,crack); rough=mix(rough,mix(.66,.42,crack),max(rub,crack)); }
  } else if(id==31){                               // people: slots as in BodySlot
    int sl=(vId>>16)&255,cloth=0; if((sl&31)==1){ cloth=sl>>5; sl=1; } float own=1.-vC.a, nr=1.-smoothstep(5.,14.,distance(vP,uCam)); vec4 t=vec4(1.); if(((vId>>8)&255)<204) t=texture(uPeople,vec3(uv,float((vId>>8)&255)),sl==6 ? -.72*uActorDetail*nr : 0.); alb*=t.rgb*2.; emi=vec3(0.);
    if(sl>=10) self=.60*(1.-smoothstep(.6,1.2,distance(vP,uCam)));   // his own weapon: what faces him mirrors his dark figure, not the open sky
    int studyLayer=(vId>>8)&255;
#ifdef P_FIBRE
    studyLayer=clamp(studyLayer,206,215);
#endif
#ifdef P_PIER
    studyLayer=studyLayer==204?204:205; sl=0;
#endif
    if(studyLayer>=206&&studyLayer<=215){
      vec2 at_=clamp(uv,vec2(.001),vec2(.999));
      if(studyLayer==206){
        alb=lin(HERO(at_*.5+vec2(.5,0.),6.).rgb)*PIER_DYE1; rough=PIER_ROUGH1; spec=PIER_SPEC1;
      }else if(studyLayer==207){
        alb=lin(HERO(at_*vec2(.5,.25)+vec2(.5,.75),6.).rgb)*PIER_DYE2; rough=PIER_ROUGH2; spec=PIER_SPEC2;
      }else if(studyLayer==208){
        // The studio iris sits behind a separate, transparent cornea.
        // Recreate its convex normal in the moving eye's UV frame.
        vec2 st_=(at_-.5)*4.;
        vec2 ax_=dFdx(st_),ay_=dFdy(st_);
        vec3 dx_=dFdx(surfacePoint()),dy_=dFdy(surfacePoint());
        float inv_=sign(ax_.x*ay_.y-ax_.y*ay_.x);
        vec3 tx_=(dx_*ay_.y-dy_*ax_.y)*inv_;
        vec3 ty_=(dy_*ax_.x-dx_*ay_.x)*inv_;
        tx_*=inversesqrt(max(dot(tx_,tx_),1.e-26));
        ty_*=inversesqrt(max(dot(ty_,ty_),1.e-26));
        float blur_=max(length(ax_),length(ay_)), rad_=length(st_);
        float sharp_=nr*(1.-smoothstep(.15,.55,blur_));
        // Both irises use the same increasing horizontal and vertical axes.
        vec3 forward_=normalize(cross(tx_,ty_)+1.e-6*N);
        if(dot(forward_,N)<0.) forward_=-forward_;
        vec2 side_=vec2(dot(tx_,V),dot(ty_,V));
        // Undo the local tangent tilt across the globe when placing the
        // small sky catchlights. Both pupils share the same world direction.
        vec2 view_=clamp(side_+st_*.42,vec2(-.8),vec2(.8));
        // The iris is recessed below the cornea. Keep the white rim
        // fixed while the pupil refracts behind it at oblique angles.
        vec2 pupil_=st_-sharp_*(vec2(0.,.178)+view_*.065)*(1.-smoothstep(.72,1.52,rad_));
        pupil_*=1.-.003*sharp_;
        vec2 ir_=clamp(.5+.25*pupil_,vec2(.002),vec2(.998))*.375+vec2(.0625,.5625);
        rad_=length(pupil_);
        vec2 skyKey_=vec2(-.22,.296)+vec2(dot(tx_,uSun),dot(ty_,uSun))*.085*(1.-uNight);
        vec2 g_=st_-view_*.08-skyKey_-.04;
        float var_=2.62*PIER_ROUGH11*PIER_ROUGH11+.25*blur_*blur_;
        vec2 g2_=g_-vec2(.18,-.045);
        float gleam_=(exp(-dot(g_,g_*vec2(.70,1.10))/var_)+
                      .12*exp(-dot(g2_,g2_)*2./var_))*(.021/var_);
        vec3 skylight_=mix(vec3(lum(uPal[8].rgb)),uPal[8].rgb,.33)+uNight*vec3(.34,.30,.27);
        float lid_=(1.-.46*smoothstep(.20,.78,st_.y))*(1.-.19*smoothstep(.30,.87,-st_.y));
        // Preserve the brown iris when the cornea reflects the sky.
        // Fall off gradually at the sclera under the upper lid.
        float white_=smoothstep(.77,1.18,rad_);
        alb=lin(HERO(ir_,6.).rgb)*PIER_DYE3*lid_*mix(1.23,1.09,white_)*(1.-.33*smoothstep(1.05,1.95,rad_));
        float pooling_=sharp_*(1.-smoothstep(.0,.105,abs(st_.y+.54+.12*abs(st_.x))));
        alb*=1.-.17*smoothstep(.15,.55,st_.y);
        rough=PIER_ROUGH3; clear=0.; spec=PIER_SPEC3; wrap=.45; cut=.29; self=.99;
        emi=(.15*alb+vec3(.017,.010,.006)*(1.-smoothstep(.59,.89,rad_)))*uNight*lid_+alb*(.54+.14*white_)*lum(uPal[8].rgb)+
            skylight_*sharp_*(gleam_*86.*pow((PIER_CORNEA-1.)/(PIER_CORNEA+1.),2.)+.009*exp(-dot(g_,g_*vec2(4.,25.))))*lid_;
        emi+=pooling_*skylight_*.034;
        N=normalize(mix(N,normalize(forward_+.49*(tx_*st_.x+ty_*st_.y)),sharp_*(1.-smoothstep(.52,1.3,rad_))*.73));
      }else if(studyLayer<=212){
        vec3 dye_=studyLayer==210?PIER_DYE5:studyLayer==211?PIER_DYE6:PIER_DYE7;
        vec2 fibre_=at_*vec2(.5,.25)+vec2(.5,.5);
        alb=studyLayer==209?PIER_DYE4:lin(HERO(fibre_,6.).rgb)*dye_;
        rough=studyLayer==209?PIER_ROUGH4:studyLayer==210?PIER_ROUGH5:studyLayer==211?PIER_ROUGH6:PIER_ROUGH7;
        spec=studyLayer==209?PIER_SPEC4:studyLayer==210?PIER_SPEC5:studyLayer==211?PIER_SPEC6:PIER_SPEC7;
        self=.83;
        // The narrow locks have a longitudinal UV axis. Spread the lobe
        // along that axis rather than tracing a row of bright dots.
        if(studyLayer>209){
          vec3 strand_=dFdx(vP)*dFdy(uv.x)-dFdy(vP)*dFdx(uv.x);
          float t2_=dot(strand_,strand_);
          hairT=vec4(strand_*inversesqrt(max(t2_,1.e-24)),.19*smoothstep(1.e-22,1.e-19,t2_));
        }
      }else if(studyLayer==213){ alb=PIER_DYE8; rough=PIER_ROUGH8; spec=PIER_SPEC8; }
      else if(studyLayer==214){ alb=PIER_DYE9; rough=PIER_ROUGH9; metal=PIER_GOLD; }
      else{ alb=PIER_DYE10; rough=PIER_ROUGH10; metal=.5; }
      if(studyLayer==206 || studyLayer==207){
        // Resolve satin and knit in the fabric's coordinates. Integrate
        // the weave to neutral when its period drops below two pixels.
        vec2 phase_=uv*(studyLayer==206?vec2(PIER_WEAVE1):vec2(PIER_WEAVE2));
        vec2 amp_=1.-smoothstep(vec2(.12),vec2(.47),fwidth(phase_));
        vec2 yarn_=cos(phase_*6.283185)*amp_;
        float thread_=.58*yarn_.x+.42*yarn_.y;
        // The white yarn has a higher diffuse return than the ink.
        float yarnValue_=smoothstep(.048,.48,lum(alb));
        alb*=(1.+.085*thread_)*(1.08+.28*yarnValue_);
        rough=clamp(rough-.09*thread_,.43,.78);
        N=relief(N,uv,.72*(studyLayer==206?PIER_THREAD1:PIER_THREAD2)*sin(phase_*6.283185)*amp_);
        wrap=.15;
      }
    }
    else if(sl==0&&studyLayer>=200&&studyLayer<=205){       // own id so legacy id==18 tweaks (desat, orange wrap/SSS, normal blur, emi) skip calibrated human_v2 skin
      id=33; spec=studyLayer>=204?.030:.0243; wrap=.24; bool head=portraitSheet(studyLayer); float fl=studyLayer==204?6.:studyLayer==205?4.:2.*float(studyLayer-200); vec2 albedoUV_=studyLayer==204?uv*.5:uv; float portrait_=head ? uActorDetail*smoothstep(2.4,4.7,dist)*(1.-smoothstep(8.2,11.,dist)) : 0.;
      float bias_=uDetailBias-1.08*portrait_;
      vec4 c_=opened(texture(uHero,vec3(albedoUV_,fl),bias_)),q_=opened(texture(uHero,vec3(uv,fl+1.),bias_)); alb=lin(c_.rgb); alb=studyLayer>=204?desat(alb,.68)*vec3(1.02,1.03,.97):desat(alb,.60)*vec3(1.,1.,.94)*mix(.84,1.03,smoothstep(.35,1.,q_.b)); rough=clamp(c_.a,.18,1.);      // the game's film curve is steeper than the stand's and drives red further: some of it is given back first
      heroAO=max(q_.b,.06); heroThick=q_.a*.05;
      if(studyLayer==201) alb=mix(alb,vec3(.148,.151,.155),vK.x*.23*nr);
      // Build 99 also stores the neck blend in pad. Only the held pass
      // uses the sleeve_cut value as a palm-to-knuckle weight.
      bool handSheet_=uViewHands>.5 && !head && studyLayer<203 && own>.1;
      if(hi){ vec2 s_=q_.rg*2.-1.; float relief_=handSheet_?2.05:studyLayer>=204?(head?1.:2.05):mix(1.63,1.,clamp((own*255.-34.)/220.,0.,1.)); N=relief(N,uv,s_*(relief_*inversesqrt(max(1.-dot(s_,s_),.05))));
        float pfreq=head?320.:560.,pfade=(1.-smoothstep(1.3,4.,dist))*(1.-smoothstep(.28,.62,fw*pfreq));
        if(studyLayer<204 && (head || uActorDetail<.5) && !handSheet_ && dist<5.){
          float flush_=smoothstep(.39,.73,ns(uv*(head?5.4:10.6)+.41));
          alb*=mix(vec3(1.),vec3(1.12,.93,.91),flush_*(1.-smoothstep(2.,5.,dist)));
          pfade=min(1.,pfade*1.32);
        }
        if(handSheet_) pfade*=.16;
        if(pfade>.01){ vec2 pq=uv*pfreq+ns(uv*(head?45.:95.))*1.3,pg=floor(pq); float pit=smoothstep(.34,.06,length(fract(pq)-h22(pg)*.5-.25))*(.35+.65*h21(pg+5.)),net=texture(uNoise,vec3(uv*(head?2.2:5.),2.)).r;
          N=bump(N,(net*.65-pit*.85)*pfade,studyLayer>=204?(head?.000085:.000235):(head?.00011:.00022)); alb*=1.-(studyLayer>=204?(head?.021:.073):(head?.062:.096))*pit*pfade; rough=clamp(rough+(.20*pit+.14*(net-.5))*pfade,.18,1.); } }
      if(handSheet_){
        // The hand is far closer than the body at which the studio normal
        // sheet was calibrated. Keep the folds but reduce pore highlights.
        N=normalize(mix(smoothN,N,.44));
        rough=clamp(rough,.40,.65);
        alb*=vec3(1.035,1.,.945);
      }
      if(studyLayer>=204){
        // The studio coating is a broad second GGX lobe evaluated with skin below.
        // Leave the sharp enamel reflection path disabled.
        spec=PIER_SPEC0; clear=0.;
        alb*=PIER_DYE0; rough*=PIER_ROUGH0;
        // Match the soft studio light without baking its direction into a sunny street.
        // Leave brows, lashes, nostrils and the red edge of the lips alone.
        float base_=lum(alb);
        float tissue_=smoothstep(.012,.103,base_)*(1.-smoothstep(.12,.28,alb.r-2.6*alb.g));
        // Retain the pigment contrast around the mouth and eyelids.
        float headTone_=min(own*2.008,1.);
        // The studio vermilion is redder and cooler than the surrounding
        // skin. Preserve it as the ambient changes, including in daylight.
        float rose_=smoothstep(.80,.95,c_.b/max(.04,c_.g))*
                    smoothstep(.16,.27,c_.r-c_.g)*headTone_*.57;
        alb=mix(alb,vec3(.446,.208,.134),tissue_*(.13+.18*headTone_)*(1.-.85*rose_));
        alb*=mix(vec3(1.),vec3(1.16,.923,1.19),rose_);
        // In the pier mesh the second half of the byte describes scalp
        // occlusion beneath the short guides, not a beard or a decal.
        // Recover the midtones already shaded in the portrait atlas.
        // Leave the dark lash line, lip colour and scalp occlusion intact.
        if(studyLayer==204){
          float recover_=tissue_*headTone_*(1.-rose_)*(1.-smoothstep(.084,.277,base_));
          alb=mix(alb,vec3(.417,.207,.142),.258*recover_);
        }
        float roots_=smoothstep(.4981,.94,own);
        alb=mix(alb,vec3(.025,.013,.008),roots_*.956);
        N=normalize(mix(smoothN,N,.35));
        rough=clamp(.215+.54*rough,.414,.68);
        wrap=.66;
      }
      else {
        // Keep the broad planes of the face readable between the texels
        // of the normal map. Retain the finer relief at portrait distance.
        float scatter_=handSheet_?0.:mix(.13,.41,smoothstep(.6,3.8,dist));
        // Reduce the amplified high-frequency shadow on the male head without filtering the iris or hair.
        if(head){
          scatter_=max(scatter_,.60)-.29*portrait_;
          heroAO=mix(heroAO,sqrt(heroAO),.52-.36*portrait_);
          if(((vId>>26)&3)==3 && portrait_>0.){
            // Distances on the unposed scan in mm. Keep a soft socket
            // and brow ridge after the individual hairs become subpixel.
            float y_=vK.y*300.-166.,z_=vK.z*100.;
            float dx_=z_-32.,arc_=y_-15.+.013*dx_*dx_-.12*dx_;
            float brow_=smoothstep(6.,1.,abs(arc_))*smoothstep(28.,15.,abs(dx_));
            float socket_=smoothstep(1.35,.18,length(vec2(dx_*.038,y_*.063)));
            float jaw_=smoothstep(-31.,-56.,y_+max(0.,36.-z_)*.66)*smoothstep(81.,58.,z_)*smoothstep(-129.,-108.,y_);
            float roots_=smoothstep(66.,78.,y_+.26*z_)*smoothstep(94.,76.,z_);
            float beard_=smoothstep(11.,19.,own*255.);
            alb*=1.-portrait_*(.49*brow_+.24*socket_+.32*jaw_*beard_+.31*roots_);
            heroAO*=1.-.20*portrait_*socket_;
          }
        }
        N=normalize(mix(N,smoothN,scatter_));
        // Reduce the broad specular stripe while preserving the skin relief.
        rough=min(sqrt(rough*rough+(head?.155:.14)),1.);
      }
      if(studyLayer==201 && (vId&(1<<27))!=0 && uActorDetail>.5){
        float fleck_=ns(uv*83.)-.5;
        alb*=1.+nr*(.054*fleck_-.105*vK.y);
        rough=max(rough,.59+.04*fleck_);
        spec=.019;
      }
      alb*=vC.rgb;
    }
    else if(studyLayer==216){         // his knitted shorts
      alb=lin(HERO(uv,8.).rgb)*1.12; rough=.88; spec=.022;
      if(hi){
        // The leg mesh already folds with the hip. The weave should not
        // turn every crease into a specular stripe at gameplay distance.
        vec2 s_=HERO(uv,9.).rg*2.-1.;
        float strength_=mix(1.02,.52,smoothstep(1.,4.8,dist));
        N=relief(N,uv,s_*strength_*inversesqrt(max(1.-dot(s_,s_),.12)));
      }
    }
    else if(((vId>>8)&255)==203){         // teeth, gums and tongue: from dark to light along u, one after the other along v
      // Enamel is behind the lip. Keep the moist catchlight broad and dim.
      alb=uv.y<.34?mix(vec3(.081,.068,.059),vec3(.49,.453,.418),uv.x):mix(vec3(.10,.022,.020),vec3(.40,.150,.135),uv.x);
      // Shade the oral cavity with mostly diffuse bounce from the opening.
      bool enamel_=uv.y<.34;
      float aperture_=smoothstep(.0,.82,dot(N,V));
      rough=enamel_?.50:.41;spec=.009;
      alb*=enamel_?.53:.29;
      self=.84;cut=enamel_?.20:.09;wrap=.36;
      // Indirect light fades out as the lips turn away from the viewer.
      emi=alb*(enamel_?.55:.035)*(.60+.40*aperture_)*mix(1.-.7*gRoom,.13,uNight);
      N=normalize(mix(N,V,.28));
    }
    else if(sl==0){                            // skin. The fine picture (tools/skin.py) holds pores, lines and lips of four heads, and the hands
      id=18; wrap=.435; float dk=exp(-lum(alb)*11.); alb=desat(alb,mix(.55,.50,dk))*vec3(.97,1.,1.03)+vec3(.021,.0155,.0120)*dk;      // dark skin is brown, not red, and never as dark as cloth
      int who=(vId>>8)&255; bool head=uv.x<.525; vec2 fu=head?vec2(uv.x/.52,uv.y):(uv-vec2(.53,.0))/vec2(.47,.24); float fl=!head?4.:who==1||who==4?1.:who<5?0.:who==6||who==9?3.:2.;
      vec4 f=FINE(fu,fl); float in_=step(max(abs(fu.x-.5),abs(fu.y-.5)),.5);
      // The first-person hand already has microstructure in the atlas.
      // Keep broad creases but avoid multiplying high-frequency contrast
      // again in all three of the colour, normal and roughness channels.
      if(own>.1){
        f.a=mix(.5,f.a,.21);
        // A deep palm crease can turn a few tiny triangles away from
        // their vertex normals. Avoid flipping a whole row of knuckles.
        if(dot(N,V)<-.12) N=-N;
        smoothN=N;
      }
      // the creases of the lips are faint, and not all alike
      float mouth_=head?1.-smoothstep(.85,1.2,length(vec2((uv.x-.390)/.0215,(uv.y-.4925)/.031))):0.; if(mouth_>0.) f.rga=mix(f.rga,mix(vec3(.5),f.rga,.30+.55*ns(uv*150.)),mouth_);
      rough=mix(.54,f.b,in_); spec=.042; alb*=1.+(f.a-.5)*4.6*in_; rough=clamp(rough-.08+(f.a-.5)*-.9*in_,.2,1.);
      if(hi&&own>.1){
        vec2 lo=textureLod(uFine,vec3(fu,fl),4.).rg*2.-1.;
        // Keep tendon relief, filtering the much smaller grain separately.
        N=relief(N,fu,(lo*1.95+(f.rg*2.-1.-lo)*.075)*in_);
        rough=max(rough+.07,.50)+(ns(uv*61.)-.5)*.036;
        alb*=1.+(ns(uv*23.)-.5)*.062;
        alb.r*=1.+(ns(uv*37.+5.)-.5)*.043;
      }
      else if(hi) N=relief(N,fu,(f.rg*2.-1.)*in_*3.6);
      if(head&&own>.012&&own<.1){          // a beard: 5..10 round the mouth, 12..17 stubble, 19..24 full (Bodies::draw).
        // Same contours as Bodies::whiskers, including the bare patches beside the tuft below the lip.
        float u_=uv.x,dv=abs(uv.y-.4925),wing=smoothstep(.006,.045,dv),lip=length(vec2((u_-.390)/.0225,dv/.032));
        float stache=smoothstep(.351,.360,u_-.009*wing)*(1.-smoothstep(.367,.379,u_-.016*wing))*
                     (1.-smoothstep(.031,.047,dv))*(.48+.52*smoothstep(.001,.009,dv));
        float edge=.395-.021*smoothstep(.015,.046,dv)+.007*smoothstep(.044,.075,dv)-.074*smoothstep(.073,.183,dv);
        float jaw=smoothstep(-.011,.036,u_-edge)*(1.-smoothstep(.168,.198,dv))*(1.-smoothstep(.447,.487,u_+dv*.24));
        jaw*=1.-.62*smoothstep(.005,.017,dv)*(1.-smoothstep(.019,.032,dv))*(1.-smoothstep(.415,.428,u_));
        if(own<.045) jaw*=1.-smoothstep(.035,.056,dv+.008*smoothstep(.420,.460,u_));
        float seed_=float(who)*3.7+vC.r*41.;
        vec2 growth=vec2(texture(uNoise,vec3(uv*vec2(9.,13.)+seed_,0.)).r,texture(uNoise,vec3(uv*vec2(9.,13.)+seed_,1.)).r)-.5;
        float zone=max(jaw,stache)*smoothstep(1.,1.20,lip),density=zone*(1.+.84*growth.x);
        // A short shaft and a softer follicle. Fade to their average shade as they get smaller than a pixel.
        float one=nr*(1.-smoothstep(.00055,.00185,fw)),hairs=0.;
        if(one>0.&&zone>0.){
          float aa=clamp(fw*205.,.025,.28),flow=sign(uv.y-.4925)*mix(-.20,.85,stache)+.54*growth.y;
          for(int k=0;k<2;k++){
            vec2 q=uv*(k==0?vec2(402.,465.):vec2(475.,413.))+seed_+float(k)*17.3;
            vec2 cell=floor(q),o=h22(cell),delta=fract(q)-.5-(o-.5)*vec2(.37,.49);
            vec2 dir=normalize(vec2(1.,flow+.68*(h21(cell+8.)-.5)));
            float span=.13+.09*o.y,t=clamp(dot(delta,dir),-span,span),rad=.076-.029*t/span;
            float shaft=1.-smoothstep(rad-aa,rad+aa,length(delta-dir*t));
            float root=1.-smoothstep(.015,.16+aa,length(delta+dir*span));
            float ink=max(shaft,.55*root)*(.66+.30*o.x)*min(1.,.15/aa);
            hairs=max(hairs,ink*step(h21(cell+5.),.09+.80*density));
          }
          hairs*=one*smoothstep(0.,.29,density);
        }
        bool short_=own>.045&&own<.07;
        float shade=floor(own*255.+.5)-(own<.045?5.:short_?12.:19.);
        vec3 dye=shade<3.5?vec3(.003,.002,.0016)+shade*vec3(.018,.009,.0045):vec3(.052,.047,.042)*(shade-3.);
        float bed=clamp(density*(short_?mix(.38,.23,one):mix(.68,.48,one)),0.,.86);
        alb=mix(alb,alb*vec3(.10,.14,.19)+vec3(.018,.016,.014)+dye*.55,bed);
        alb=mix(alb,dye,hairs);
        rough=mix(rough,.72,zone*.57); spec*=1.-.30*zone-.24*hairs;
        // As the ribbons thin out, keep the same hair colour and direction on the skin.
        if(!short_&&dist>2.2){
          float upper=(1.-smoothstep(.373,.396,u_))*(1.-smoothstep(.035,.056,dv));
          float across=dv+(u_-.375)*mix(.19,-.54,upper)+.002*growth.y;
          vec2 streak=vec2(texture(uNoise,vec3(vec2(u_*13.,across*82.)+seed_,0.)).r,texture(uNoise,vec3(vec2(u_*13.,across*82.)+seed_,1.)).r)-.5;
          // Retain a soft transition on the cheek, even when the last strands are too small to see.
          float coat=smoothstep(2.20,3.34,dist)*smoothstep(.0,.92,zone*(1.-.13*upper+.32*growth.x+.47*streak.x));
          alb=mix(alb,dye*(1.+1.7*streak.y)+vec3(.001),coat*(.97-.07*one));
          // A telephoto lens can still resolve the shafts after the last ribbon is gone.
          float fiber=0.;
          if(one>0.&&coat>0.){
            float aa=clamp(fw*230.,.04,.30);
            for(int k=0;k<2;k++){
              vec2 q=vec2(u_*112.,across*537.)+seed_+float(k)*vec2(.43,.58);
              vec2 o=h22(floor(q)+float(k)*7.5),p=fract(q)-.5;
              float lateral=p.y+(o.y-.5)*.49+p.x*(o.x-.5)*.52;
              float shaft=(1.-smoothstep(.085-aa,.085+aa,abs(lateral)))*(1.-smoothstep(.13,.49,abs(p.x)));
              fiber=max(fiber,shaft*(.66+.34*o.x));
            }
          }
          alb*=1.-coat*(.34*hairs+.69*one*fiber);
          rough=mix(rough,.78,.72*coat);
          spec*=1.-.92*coat;
        }
      }
      if(head&&hi){                        // the hair thins out over a finger's breadth of short stubble instead of ending like a cap; blood shows unevenly under the skin, and some of it shines more
        float dv=abs(uv.y-.4925),edge_=.222+.105*smoothstep(.075,.185,dv)+(ns(uv*41.)-.5)*.012,st_=texture(uNoise,vec3(uv*vec2(17.,31.),2.)).r,cov=smoothstep(edge_+.022+.012*(st_-.5),edge_-.040,uv.x)*(1.-smoothstep(.215,.235,dv)*step(.27,uv.x));
        // seen close it is single stubs, each cut off short, over skin that is only shaded; further off they melt into one tone
        float fs_=max(length(dFdx(uv)),length(dFdy(uv))),stub=0.,one_=nr*(1.-smoothstep(.0009,.0024,fs_)),tone=cov*mix(.74,smoothstep(.15,.60,st_+cov*.45-.08),nr)*.92;
        for(int k=0;k<2;k++){ vec2 q=uv*vec2(620.,690.)+float(k)*vec2(17.3,9.1)+2.*ns(uv*50.),g=floor(q),o=h22(g+float(k)*7.)*.6+.2; stub=max(stub,smoothstep(.34,.12,length(fract(q)-o))*step(h21(g+5.),cov*.95)*(.5+.5*o.x)); }
        alb=mix(alb,vec3(.040,.030,.023)+alb*.12,tone*mix(1.,.86,one_)); alb=mix(alb,vec3(.026,.020,.016),stub*one_*.72); rough=mix(rough,.72,cov*.6);
        rough-=.07*exp(-pow(length(vec2((uv.x-.275)/.050,dv/.085)),2.))+.045*exp(-pow(length(vec2((uv.x-.335)/.030,dv/.022)),2.));      // brow and nose shine a little
        float rim_=smoothstep(.30,.70,normalize(vN.xyz).y)*exp(-pow(length(vec2((uv.x-.302)/.030,(dv-.066)/.042)),6.)); alb*=1.-.58*rim_; rough=mix(rough,.6,rim_);      // the edge of the lower lid lies in the shade of the lashes
        float bl=ns(uv*13.+3.1)-.5; alb*=vec3(1.+.10*bl,1.-.05*bl,1.-.07*bl);
        // Sun spots and a few moles, everybody's own; the nose and the cheeks are redder than the brow.
        float seed_=float(who)*3.7+vC.r*41.; vec2 mq=uv*21.+seed_,mg=floor(mq),mo=h22(mg)*.7+.15; float mole=smoothstep(.052,.026,length(fract(mq)-mo))*step(.90,h21(mg+2.)),spots=smoothstep(.60,.78,ns(uv*92.+seed_))*smoothstep(.42,.62,ns(uv*9.+seed_));
        alb*=mix(vec3(1.),vec3(.80,.70,.62),spots*.42*nr)*mix(vec3(1.),vec3(.34,.24,.20),mole*nr*(1.-cov));
        float warm=exp(-pow(length(vec2((uv.x-.335)/.045,dv/.085)),2.)); alb*=mix(vec3(1.),vec3(1.03,.92,.91),warm*.5); rough=clamp(rough-.07+(ns(uv*23.)-.5)*.16+.05*dk,.30,1.);      // a thin film of oil and sweat, never varnish
      }
      float big=!head&&uv.y>.245?2.5:1.;      // the picture of the body is laid out this much smaller than those of head and hands
      if(!head){      // one tone from the shoulder to the toes, blood and sun under it unevenly, freckles, a few moles, fine dark hair on forearms, shins and breastbone
        vec3 mean=textureLod(uPeople,vec3(.76,.42,float(who)),5.).rgb; alb*=mix(vec3(1.),mean/max(textureLod(uPeople,vec3(uv,float(who)),4.5).rgb,vec3(.08)),.62);
        if(hi){ vec2 bq=uv*big+vC.r*41.; float bl=ns(bq*5.3)-.5,fl_=ns(bq*17.+3.)-.5; alb*=vec3(1.+.06*bl+.03*fl_,1.-.06*bl-.04*fl_,1.-.09*bl-.05*fl_)*(1.+.16*(ns(bq*2.1+7.)-.5));
          vec2 mq=bq*16.,mg=floor(mq),mo=h22(mg)*.7+.15; float mole=smoothstep(.045,.020,length(fract(mq)-mo))*step(.93,h21(mg+2.)),spots=smoothstep(.62,.80,ns(bq*88.))*smoothstep(.45,.65,ns(bq*6.));
          alb*=mix(vec3(1.),vec3(.82,.72,.64),spots*.34*nr)*mix(vec3(1.),vec3(.36,.25,.20),mole*nr);
          rough=clamp(rough+(ns(bq*7.)-.5)*.20-.05,.32,1.);
          if(big>1.&&own<=.1){ float arm_=smoothstep(.60,.565,uv.x)+smoothstep(.925,.96,uv.x),shin=smoothstep(.735,.775,uv.y),chest_=smoothstep(.055,.012,abs(uv.x-.762))*smoothstep(.36,.40,uv.y)*smoothstep(.62,.48,uv.y);
            arm_*=step(uv.y,.45); vec2 way=arm_>.01?vec2(90.,520.):vec2(620.,80.); float st_=texture(uNoise,vec3(uv*way*.35+2.*ns(uv*14.),2.)).r,thick=clamp(arm_*.8+shin*.7+chest_*.5,0.,1.)*(.4+.9*ns(uv*21.)),f_=1.-smoothstep(.0002,.0008,length(fwidth(uv)));
            alb*=1.-thick*mix(.10,.62*smoothstep(.62,.80,st_),f_)*nr; } } }
      float por_=(1.-smoothstep(.0007,.0019,length(fwidth(uv))*big))*(head?1.:.6)*(1.-dk*.5);
      if(own>.1) por_*=.13;
      if(hi&&por_>.01){      // pores a good millimetre apart, deepest on nose and cheeks, and the fine net of lines between them
        vec2 pq=uv*390.*big+ns(uv*60.*big)*1.5,pg=floor(pq); float pit=smoothstep(.34,.06,length(fract(pq)-h22(pg)*.5-.25))*(.35+.65*h21(pg+5.)),net=texture(uNoise,vec3(uv*29.*big,2.)).r,zone=head?.45+.75*exp(-pow(length(vec2((uv.x-.325)/.07,abs(uv.y-.4925)/.10)),2.)):.5;
        N=bump(N,(net*.7-pit*zone)*por_,.00024); alb*=1.-(.17*pit*zone+.09*(.5-net))*por_; rough=clamp(rough+(.10*pit+.12*(net-.5))*por_,.3,1.); }
      if(own<.1) own=0.;
      alb=alb/(1.+.22*max(alb-vec3(.49),vec3(0.)));
      float rim=1.-clamp(dot(N,V),0.,1.);
      // A soft skylight on curved forms keeps faces legible against a bright street.
      float edge=rim*rim*(.4+.6*max(N.y,0.));
      float lift=.32;
      if(own>.1){                          // his own hands and forearms, a hand's breadth from the eye
        float back=clamp((own-.16)/.84,0.,1.), fine_=1.-smoothstep(.0006,.0020,length(fwidth(uv)));
        vec2 strand=vec2(uv.x*28.+uv.y*6.,uv.y*2.3)+.011*ns(uv*67.);
        float hair=smoothstep(.69,.85,texture(uNoise,vec3(strand,2.)).r)*back*fine_*smoothstep(.23,.29,uv.y);
        N=normalize(mix(N,smoothN,.38));
        alb=desat(alb,.91)*mix(vec3(1.05,1.,.945),vec3(.99,1.,.975),smoothstep(.30,.70,ns(uv*3.1)))*(1.-.18*hair);
        spec=.033; wrap=.41; lift=.46;
      }
      emi=(alb*vec3(1.,.84,.77)*.043+sqrt(max(alb,vec3(0.)))*vec3(.068,.082,.107)*edge)*nr*uPal[16].w*lift;
    }
    else if(sl==6){                       // eyes: keep the original atlas for distant faces
      bool brown_=rough>.14; rough=.21; spec=.022; alb*=vec3(.90,.89,.88);
      if(hi && nr>0.){
        // The two islands in people.py's EYE rectangle both run from nose to temple, then down.
        vec2 e=(uv-vec2(.53,.88))/.12;
        float side_=e.x>e.y?-1.:1.;
        vec2 pos=(e-(side_<0.?vec2(.702,.314):vec2(.294,.717)))*8.55;
        vec2 ax=dFdx(pos),ay=dFdy(pos);
        float pix=clamp(max(length(ax),length(ay)),.012,.9),aa=.022+.52*pix;
        float sharp=nr*(1.-smoothstep(.20,brown_?.58:.84,pix));
        // Tangent in the direction of the temple. The iris lies behind the curved clear surface.
        vec3 T=(dFdx(surfacePoint())*ay.y-dFdy(surfacePoint())*ax.y)*sign(ax.x*ay.y-ax.y*ay.x);
        T-=N*dot(N,T); T*=inversesqrt(max(dot(T,T),1.e-24));
        vec3 B=cross(N,T)*side_;
        vec2 view_=vec2(dot(V,T),dot(V,B))+max(dot(V,N),0.)*(pos*vec2(.48,.54)+vec2(.05,.13));
        float dome=max(1.-dot(pos,pos)*1.24,0.);
        vec2 q=(pos-view_*(.24*dome))*(brown_?1.066:1.);
        float rad=length(q),pupil=.302+.115*uNight;
        float seed=h11(float((vId>>8)&255)*13.71+7.);
        // Radial fibres, a warmer broken collar around the pupil and a soft dark limbus.
        vec2 fibre=vec2(texture(uNoise,vec3(q/max(rad,.16)*(.81+.09*rad)+seed+.23*side_,0.)).r,texture(uNoise,vec3(q/max(rad,.16)*(.81+.09*rad)+seed+.23*side_,1.)).r)-.5;
        vec3 hue=mix(vec3(.080,.044,.024),vec3(.067,.093,.092),brown_?0.:smoothstep(.72,.97,seed));
        float collar=1.-smoothstep(.05,.26,rad-pupil+fibre.y*.19);
        vec3 iris=mix(hue,vec3(.107,.067,.034),.64*collar)*(1.45+1.90*fibre.x+.30*q.y);
        iris*=1.-.71*smoothstep(.65-aa,.85+aa,rad+.050*fibre.y);
        iris*=smoothstep(pupil-aa,pupil+aa,rad);
        float corner=smoothstep(1.,1.72,abs(pos.x)+.16*fibre.y);
        vec3 white_=mix(vec3(.43,.415,.395),vec3(.27,.17,.155),corner)*(1.+.11*fibre.y);
        float x2=pos.x*pos.x;
        float upper=smoothstep(-.54,.18,pos.y-.135*x2),lower=smoothstep(.29,.80,pos.y+.076*x2);
        float shade_=(.44+.56*upper)*(1.-.30*lower);
        if(brown_){      // his: the lid lies over the ball and keeps the light off it, the white is no lamp
          float turn=atan(q.y,q.x)/6.28318,f1=texture(uNoise,vec3(vec2(turn*2.,rad*.05+.3*side_),0.)).r-.5,f2=texture(uNoise,vec3(vec2(turn*5.+.02*f1,rad*.09+.37),1.)).r-.5,wide_=pupil+.035;
          float ring=1.-smoothstep(.02,.24,rad-wide_+f1*.20),pit_=smoothstep(.16,.34,texture(uNoise,vec3(vec2(turn*3.,rad*.22+.71),2.)).r-.5)*smoothstep(.35,.5,rad)*smoothstep(.85,.7,rad);
          iris=mix(vec3(.067,.083,.073),vec3(.156,.166,.137),clamp(ring*.75+.30*smoothstep(-.1,.7,q.y),0.,1.))*(1.+1.5*f1+1.9*f2)*(1.-.55*pit_);
          iris*=1.-.80*smoothstep(.66-aa,.88+aa,rad+.04*f1); iris*=smoothstep(wide_-aa,wide_+aa,rad);
          white_=mix(vec3(.40,.375,.35),vec3(.25,.150,.130),smoothstep(1.05,1.75,abs(pos.x))); { vec2 w_=pos+.10*(vec2(texture(uNoise,vec3(pos*.23+.3*side_,0.)).r,texture(uNoise,vec3(pos*.23+.3*side_,1.)).r)-.5); float vn=smoothstep(.055,.0,abs(texture(uNoise,vec3(w_*vec2(.10,.34)+.17,0.)).r-.5))*.7+smoothstep(.045,.0,abs(texture(uNoise,vec3(w_*vec2(.19,.62)+.61,1.)).r-.5))*.5; white_*=mix(vec3(1.),vec3(.96,.70,.66),clamp(vn,0.,1.)*smoothstep(.95,1.6,abs(pos.x))*.8); }      // fine vessels from the corners
          upper=smoothstep(-.80,.10,pos.y-.135*x2); shade_=(.285+.715*upper)*(1.-.34*lower)*(1.-.45*smoothstep(.95,1.70,abs(pos.x)));
        }
        alb=mix(alb,mix(iris,white_,smoothstep(.875-aa,.93+aa,rad))*shade_,sharp);
        if(brown_) cut*=.45;      // the edge of a shadow that is coarser than the eye
        // The same patch of sky in both eyes. Broaden sub-pixel glints without adding light.
        vec2 gl=pos-.48*view_-vec2(.245*side_,-.16);
        float area=(brown_?.0046:.0085)+.23*pix*pix,flash=exp(-dot(gl,gl*vec2(.80,1.25))/area)*((brown_?.0078:.0085)/area);
        float sheen=exp(-38.*gl.y*gl.y-3.5*gl.x*gl.x);
        vec3 light_=mix(uPal[8].rgb,vec3(lum(uPal[8].rgb)),.58)*1.09+uPal[17].rgb*(.92*uNight);
        if(!brown_){
          // Keep the reflection of the sky on the convex cornea visible
          // when only a few pixels still span the iris.
          float glint_=(1.-uNight)*smoothstep(.15,.43,pix);
          flash*=1.+glint_*.85;
          // Avoid lifting the whole pupil with a broad environment reflection.
          self=.35*glint_*dome;
        }
        emi=light_*(flash+.031*sheen)*sharp*(.48+.52*upper); if(brown_) emi+=light_*sharp*.045*dome*smoothstep(.15,-.55,pos.y)*(.6+.8*texture(uNoise,vec3(pos*.11+.4,0.)).r);      // roofs and sky in the wet dome
        if(brown_){
          // A narrow tear line just above the lower lid. Filter the
          // moving highlight as the iris gets smaller on screen.
          float wetLine_=1.-smoothstep(.018,.075+aa,abs(pos.y+.083*x2-.48));
          emi+=light_*sharp*.037*wetLine_*(1.-smoothstep(.56,1.50,abs(pos.x)));
          alb*=vec3(.78,.765,.733);
        } rough=mix(rough,.145,sharp*dome); self+=(brown_?.10:.38)*sharp;
        wrap=.16*sharp; cut*=1.-sharp*(.21+.28*(1.-upper));  // direct light is softened by the lash line
      }
      emi+=alb*vec3(1.,.90,.80)*(.26*uNight*smoothstep(26.,9.,distance(vP,uCam)));      // the city's glow, as on the skin around it
    }
    else if(sl==10){ float l=float((vId>>8)&255); vec4 c=FINE(uv,l),r=FINE(uv,l+1.); alb=lin(c.rgb)*mix(1.,r.a,.6); metal=c.a; rough=clamp(r.b,.14,1.); if(hi) N=relief(N,uv,r.rg*2.-1.);
      // Pairs in guns.bin (tools/guns.py). Layer 21 also contains the bat.
      // Keep marks in the material UVs, so none slide as the player turns.
      if(hi && (l==17. || l==19. || l==23. || l==25.) && self>.001){
        float nearEye=self/.60, steel=smoothstep(.12,.83,metal);
        float rubbed=smoothstep(.12,.31,lum(alb))*(1.-smoothstep(.42,.72,rough))*steel;
        float finish=steel*(1.-rubbed);
        vec2 grain=vec2(texture(uNoise,vec3(uv*vec2(.65,8.5),0.)).r,texture(uNoise,vec3(uv*vec2(.65,8.5),2.)).r)-.5;
        vec2 oil=vec2(texture(uNoise,vec3(uv*.17,0.)).r,texture(uNoise,vec3(uv*.17,1.)).r)-.5;
        float brush=(grain.x*.085+grain.y*.04)*steel;
        float pocket=1.-r.a;
        float polish=rubbed*.07+oil.x*.085+brush;
        vec3 blue=vec3(.53,.58,.64);
        vec3 base=alb*mix(vec3(.90),blue,finish)*(1.-.43*pocket);
        base=mix(base,vec3(.34,.335,.325),.19*rubbed);
        alb=mix(alb,base,nearEye);
        float matte=mix(.52,.365,steel)-.055*rubbed;
        float grit=max(matte,mix(rough,.415,.46*finish)+.085*pocket-polish);
        rough=mix(rough,min(grit,.95),nearEye);
        heldSteel=nearEye*steel; self*=.91+.26*finish;
      }
      if(hi&&l==47.&&max(uv.x,uv.y)<.5&&alb.r>alb.g*3.2&&alb.r>.06){      // the hydrant's red paint has come off down to primer and rust, first where it is knocked and where water stands (vorbild/ecke.metal)
        vec2 q=vec2(vP.x*.8+vP.z*.6,vP.y); float n=ns(q*1.9)*.55+ns(q*5.7+3.)*.3+texture(uNoise,vec3(q*3.1,2.)).r*.15,low=smoothstep(.30,.0,vP.y-.15)*.10,chip=smoothstep(.585,.60,n+low),rim=smoothstep(.560,.585,n+low)-chip;
        alb*=vec3(1.05,.42,.36)*(.62+.5*ns(q*.9+7.)); alb=mix(alb,alb*1.5+.02,rim*.7); alb=mix(alb,mix(vec3(.16,.062,.024),vec3(.050,.028,.020),ns(q*9.)),chip); alb=mix(alb,vec3(.13,.052,.022),.45*smoothstep(.55,.75,ns(vec2(q.x*4.,q.y*.45)))*smoothstep(.9,.3,vP.y)); rough=mix(max(rough,.42)+.08,.88,chip); metal*=.2; metal*=1.-chip; N=bump(N,chip,-.0010*nr);
      } }      // weapons and things in the street
    else if(sl==14){ alb=vec3(.004,.009,.017); metal=0.; rough=.085; spec=.055; clear=.52; self=.18; }      // coated lenses
    else if(sl>12){      // HeavyKit: 13 steel, 15 moulding, 16 timber; the parameter says how much of the finish is gone, uv in metres
      float wear=float((vId>>8)&255)/255.,g=texture(uNoise,vec3(uv*7.,2.)).r,w=ns(uv*31.),q=ns(uv*140.+7.),scr=smoothstep(.70,.86,texture(uNoise,vec3(uv*vec2(.9,9.)+.3,0.)).r),bare=smoothstep(.50,.62,wear*.62+w*.26+q*.22+scr*.10-.06);
      alb=vC.rgb; metal=0.;
      if(sl==13){ metal=.88; alb*=.82+.36*w; alb=mix(alb,vec3(.21,.205,.20),bare*(.30+.55*q)); rough=clamp(vC.a+(g-.5)*.08+(w-.5)*.20-bare*.08,.16,1.); if(hi) N=bump(N,g*.5+scr*.5,.000035); }
      else if(sl==16){
        // Saw-cut fibres follow the shaft. Average the finest pores beyond
        // their pixel footprint so they do not crawl during the swing.
        float warp_=.0012*(w-.5)+.002*ns(uv*8.), across_=uv.y+warp_;
        float keep_=1.-smoothstep(.00045,.00145,fwidth(across_));
        float ring=ns(vec2(uv.x*5.,across_*252.));
        float fine=mix(.5,ns(vec2(uv.x*36.,across_*960.)),keep_);
        alb=desat(alb,.82)*(.34+.52*ring+.23*fine)*(.83+.32*w);
        alb=mix(alb,alb*.48,scr*.5); alb=mix(alb,vec3(.36,.22,.12),bare*.42);
        rough=clamp(vC.a+(fine-.5)*.13+bare*.2,.29,.80); spec=.04;
        clear=.16*(1.-bare);
        if(hi) N=bump(N,fine*.45+ring*.55,.000053);
      }
      else { alb*=.84+.30*w; alb=mix(alb,alb*1.7+.012,bare*.55); rough=clamp(vC.a+(g-.5)*.18-bare*.10,.2,1.); if(hi) N=bump(N,g,.00009); }
    }
    else if(sl>10){ float g=texture(uNoise,vec3(uv*.9,2.)).r,sc=smoothstep(.62,.80,texture(uNoise,vec3(uv*vec2(.035,1.3)+.3,0.)).r),w=ns(uv*.11); metal=sl==11?.9:0.; alb=vC.rgb*(.80+.4*w); alb=mix(alb,vec3(.34,.33,.32),sc*(sl==11?.30:.06)*(.3+w)); rough=clamp(vC.a+(g-.5)*.22+(w-.5)*.25-sc*.12,.18,1.); if(hi) N=bump(N,sl==11?g*.12+sc*.2:g,sl==11?.0004:.0003); }      // steel and plastic of the weapon without a picture
    else if(sl==3&&((vId>>8)&255)<10){
      // These vertices share the shoe slot. The far end of the mouth strip in people.py holds enamel.
      // Sample it without the shoe dye. The lips shade it from the sky and most of the sun.
      bool enamel_=uv.x>.85;
      alb=enamel_?desat(t.rgb,.46)*1.47:t.rgb*.86;
      rough=enamel_?.50:.56; spec=enamel_?.017:.014;
      wrap=.40; cut=enamel_?.24:.08; self=.82;
      if(enamel_){
        // The narrow opening lets in some indirect city light at night, as on the eyes.
        float open_=smoothstep(.0,.84,dot(N,V));
        emi=alb*vec3(.039,.032,.027)*uNight*nr*(.46+.54*open_);
        N=normalize(mix(N,V,.22));
      }
    }
    else if(sl==3){ rough=.5; if(hi) N=bump(N,t.a,.0016*nr); }
    else if(sl==4||sl==7){ id=11; wrap=.30; rough=.72; spec=.02; float st=texture(uNoise,vec3(uv*vec2(9.,9.),2.)).r-.5; vec3 h=vec3(0.,-1.,0.)+N*N.y+vec3(st,0.,-st)*.5; h-=N*dot(h,N); hairT=vec4(normalize(h+vec3(0.,1e-5,0.)),(sl==4?1.:.25)*nr*smoothstep(.0,.35,1.-abs(N.y))*(.55+.9*(st+.5))); alb*=.80+.4*ns(vec2(uv.x*190.,uv.y*5.)); }      // hair: which way the strands run
    else {
      id=11; worn=true;
      int cut_=((vId>>8)&255)-10;       // tools/people.py ALLS, in the same order as Bodies::SU_TEE ...
      // A folded sleeve can turn a narrow triangle past its vertex normals.
      // Keep the outside of the closed tube lit consistently across that edge.
      if(sl==1&&cut_==6&&vC.a>.05&&vC.a<.39&&dot(vN.xyz,N)<0.){ N=-N; smoothN=N; }
      bool knit=sl==1&&(cut_<=2||cut_==8||cut_==9||cut_==11);
      bool cotton_=(vId&(1<<28))!=0 && sl==1 && (cut_==0||cut_==1||cut_==7||cut_==8||cut_==9||cut_==11);
      float compression_=cotton_ && cloth==1 ? .13 : vN.w;
      wrap=knit?.405:.36; rough=knit?.936:.918; spec=knit?.024:.028;
      if(cloth>0){
        vec3 printUV=vec3(uv,float(cut_+10));
        vec2 patternUV=uv;
        if(cloth==1) patternUV.y=(cotton_?1.-vN.w:vC.a)*(.77*.57);
        vec3 pattern=woven(cloth,patternUV,alb,vC.rgb,textureLod(uPeople,printUV,cloth==2||cloth==3?5.:1.).rgb*2.);
        alb=cloth<=4?desat(pattern,.86)*.89:pattern;
      }
      alb*=.925+.15*ns(uv*9.);
      if(hi){
        vec4 f=FINE(uv,float(cut_+5)); if(cut_<0||cut_>11) f=vec4(.5,.5,.5,1.);
        vec2 tilt=f.rg*2.-1.;
        // The baked folds carry most of the shape. Limit the steepest slopes where the
        // normal map was reconstructed from a dark painted seam.
        N=relief(N,uv,tilt*(1.36*inversesqrt(1.+3.7*dot(tilt,tilt))));
        float high_=cut_==1?0.:clamp(t.a-.5,-.4,.4),wear_=ns(uv*4.3+1.7)-.5;
        alb*=mix(1.,f.a,.63)*(1.+(.16*high_+.18*wear_)*nr);
        // Median UV units per metre on each cut. Keep the yarn and the folds similar
        // in size across jackets, trousers and tees. The weave fades with its pixel footprint.
        float scale_=cut_>=8?(sl==2?.68:.79):cut_>=4?.46:.57;
        vec2 q=uv/scale_;
        float px_=max(length(dFdx(q)),length(dFdy(q))), yarn=1.-smoothstep(.00024,.00069,px_);
        float nap=texture(uNoise,vec3(q*vec2(2.4,6.1),2.)).r-.5;
        float weave=sin(dot(q,knit?vec2(5120.,0.):vec2(2980.,3590.))+nap*1.6);
        rough+=.038*nap+.017*weave*yarn-.033*high_;
        alb*=1.+(.20*nap+.095*weave*yarn)*nr;
        // A broad hanging fold tapers to a pinched hollow on one side. A shorter
        // set crosses it where the garment bunches at a joint or over the belt.
        // Washed jersey and twill. Filter the ribs by the footprint in
        // fabric space so their contrast falls away during a pull-back.
        if(cotton_ || (sl==1&&(cut_==0||cut_==1||cut_==8))){
          float rib_=dot(q,knit?vec2(345.,0.):vec2(205.,267.));
          float yarnMask_=1.-smoothstep(.20,.49,fwidth(rib_));
          float thread_=cos(6.283185*rib_+nap*.8)*yarnMask_;
          float dye_=ns(q*vec2(45.,113.))-.5;
          alb*=1.+nr*(.085*thread_+.13*dye_+.09*nap);
          N=relief(N,q,vec2(thread_*.094,dye_*.075)*nr);
          rough=clamp(rough-.038*thread_-.025*dye_,.63,.98);
        }
        float phase=dot(vC.rgb,vec3(9.,13.,5.))+float(cut_)*1.7;
        float drift=sin(dot(q,vec2(9.,13.))+phase), turn_=sin(dot(q,vec2(17.,-7.))-phase);
        float fall=dot(q,vec2(46.,14.))+phase+1.4*drift+.8*turn_;
        float tuck=dot(q,vec2(-26.,78.))+2.1*turn_+sin(q.y*32.+phase);
        float load_=smoothstep(.012,.43,compression_), hang=smoothstep(-.4,.95,sin(q.y*14.+1.6*turn_)-.48*drift);
        float lip=.5+.5*sin(fall), groove=.5+.5*sin(fall-1.42);
        float hollow=groove*groove*groove*groove*hang, roll=lip*lip*hang;
        float pinch=.5+.5*sin(tuck), valley=pinch*pinch*pinch*(.26*smoothstep(-.1,.85,drift)+load_);
        // Compressed cloth has shorter folds across the sleeve, strongest in the elbow.
        float down=cloth==1?max(0.,vC.a*.77-.17):vC.a*1.1;
        float trough=0.;
        if(!cotton_){
          float kink=sin(dot(q,vec2(29.,14.))+phase)+.58*sin(dot(q,vec2(49.,-21.)));
          float gather_=.5+.5*sin(down*(118.+34.*drift)+kink*2.3+2.6*ns(q*vec2(21.,34.)+phase));      // no two folds of a sleeve are alike
          trough=gather_*gather_*gather_*load_*smoothstep(.055,.15,down)*smoothstep(.22,.66,ns(q*vec2(17.,26.)+3.1*phase));
        }
        float drape=(roll*.0074-hollow*.0034)*(knit?1.:.79)-valley*.0043-trough*.0041;
        alb*=1.+nr*(.032*roll-.104*hollow-.16*valley-.12*compression_-.20*trough);
        if(cotton_){
          // The same bind-space millimetres on both sides of UV splits.
          // Merge the recessed stitch and raised seam into the drape bump.
          float mm_=vC.a*255.;
          float edge_=mm_<80.?mm_-32.:mm_>176.?224.-mm_:mm_-128.;
          float aa_=clamp(fwidth(mm_)*.52,.38,6.);
          float join_=1.-smoothstep(.65,1.65+aa_,abs(edge_));
          float bead_=1.-smoothstep(1.3,3.8+aa_,abs(edge_-3.1));
          float thread_=smoothstep(1.5,.4,aa_)*(.5+.5*cos(dot(q,vec2(1760.,1290.))));
          float show_=smoothstep(7.,2.,aa_)*smoothstep(8.,5.,dist);
          drape+=show_*(.0018*bead_-.0011*join_);
          alb*=1.+show_*(.085*bead_-join_*(.33-.16*thread_));
        }
        if(uActorDetail>.5 && (cut_==4 || cut_==6)){
          if(sl==9) alb*=vec3(.69,.73,.77);
          if(sl==1 && vK.x<-.5){
            vec2 panel_=vK.yz/(-vK.x);
            float y_=panel_.x,z_=abs(panel_.y),rise_=y_-.23;
            float face_=smoothstep(.205,.14,z_)*smoothstep(.20,.05,vC.a);
            float lapel_=z_-(cut_==4?.025:.004)-.24*rise_;
            float width_=clamp(.015+.18*rise_,.0,.068);
            float notch_=smoothstep(.43,.438,y_)*smoothstep(.469,.44,y_);
            float edge_=lapel_-width_+.018*notch_;
            float fold_=face_*smoothstep(.223,.30,y_)*smoothstep(.545,.493,y_);
            float roll_=fold_*smoothstep(-.006,.013,lapel_)*smoothstep(.004,-.007,edge_);
            float welt_=fold_*smoothstep(.008,.001,abs(edge_));
            float shoulder_=smoothstep(.51,.56,y_)*smoothstep(.08,.13,z_)*smoothstep(.011,.001,abs(y_+.39*z_-.607));
            float r_=length(panel_-vec2(.219,cut_==4?.046:.017));
            float button_=face_*smoothstep(.011,.006,r_);
            drape+=.004*roll_-.0019*welt_-.0013*shoulder_+.003*button_;
            alb*=1.+.45*roll_-.31*welt_-.26*shoulder_;
            alb=mix(alb,vec3(.051,.042,.034),button_);
            spec+=.075*button_;
          }
        }
        // A grazing triangle can have an extreme height gradient. Keep some of the original normal.
        N=normalize(mix(N,bump(N,drape,1.65*nr),.58));
        alb=mix(alb,vec3(lum(alb))*1.13+.012,nr*.15*smoothstep(.09,.4,length(tilt)));
        // Trace the bottom edges of the front and back jersey panels in the atlas.
        // Leave the shaped pieces to their baked seams. A UV split alone need not be a seam.
        if(sl==1&&(cut_==0||cut_==2)){
          bool front_=uv.x>.38;
          float x=uv.x-(front_?.56:.175);
          float bottom=cut_==0?(front_?.3716+min(.008,.53*x*x):.380-.19*x*x)
                               :(front_?.4017+.10*x*x:.404-.57*x*x);
          float mm=(bottom-uv.y)*1754., seam=nr*(1.-smoothstep(.0012,.0042,px_))*(1.-step(.71,uv.x));
          float hem=smoothstep(.0,2.4,mm)*(1.-smoothstep(3.,9.,mm));
          float groove_=1.-smoothstep(.3,1.65,abs(mm-8.));
          float stitch=(1.-smoothstep(.12,.65,abs(mm-8.)))*(.5+.5*sin(q.x*1750.));
          alb*=1.+seam*(-.135*groove_-.06*stitch*(1.-smoothstep(.00055,.0015,px_)));
          N=normalize(mix(N,bump(N,hem*.00051-groove_*.00020,1.7*seam),.42));
        }
        N=normalize(mix(N,bump(N,nap+weave*.31,.00026*yarn),.62));
        if(vK.x>0. && nr>.0 && (sl==1||sl==2)){
          float dirt_=vK.x*nr;
          // A thin deposit follows the weave. Only the struck back
          // has enough uninterrupted fabric for a short split.
          float grit_=clamp(.46+nap+wear_*.38+.15*weave*yarn,0.,1.);
          alb=mix(alb,vec3(.083,.078,.071),dirt_*(.05+.19*grit_));
          if(sl==1){
            vec2 drag_=vK.yz/max(.001,vK.x);
            float w_=clamp(px_,.00065,.005);
            float fibres_=ns(drag_*vec2(16.,186.))-.5;
            float scuff_=ns(drag_*vec2(12.,43.)+wear_*.26);
            float patch_=smoothstep(.38,.76,scuff_+.51*fibres_+.36*nap);
            float lint_=clamp(.54+.5*nap+.38*fibres_+.16*weave*yarn,0.,1.);
            alb=mix(alb,vec3(.115,.111,.105)*(.67+.66*lint_),dirt_*patch_*.73);
            float t_=drag_.x+.008;
            float slit_=abs(drag_.y-.016+.22*t_+.0017*fibres_+.0012*nap);
            float radius_=.0032*smoothstep(.021,.002,abs(t_));
            float ends_=smoothstep(.022,.014,abs(t_));
            float torn_=ends_*smoothstep(radius_+w_,radius_-.5*w_,slit_);
            float fray_=ends_*smoothstep(.003+w_,.0002,abs(slit_-radius_))*(.36+lint_*.61);
            alb=mix(alb,vec3(.182,.155,.13),dirt_*fray_);
            alb=mix(alb,vec3(.292,.146,.094),dirt_*torn_);
            rough=mix(rough,.64,dirt_*torn_);
          }
        }
        uv=q*.85;       // same physical scale for the final woven grain
      }
    }      // folds and seams of the cloth
    if(id!=33) alb+=vec3(.020,.019,.018)*smoothstep(.07,.0,lum(alb));      // keep stubble, pores and moles dark on human_v2 skin
  } else if(id==18){ wrap=.25; rough=.6; alb=desat(alb,1.12)*.86;            // skin
  } else if(id==20){ float g=texture(uNoise,vec3(uv*.9,2.)).r,l=ns(uv*.07); alb*=(.6+.6*l)*(.8+.4*g); rough=.95;
  } else if(id==21){ float f=fract(uv.y/.09),k=smoothstep(.045,.012,f2.y); f=sqrt(max(4.*f*(1.-f),0.)); alb*=mix(.92,.52+.48*f,k); if(hi) N=bump(N,f*k,.004); metal=.35; rough=.5;
  } else if(id==23){ float g=texture(uNoise,vec3(uv*2.8,2.)).r,r_=ns(uv*9.); float side=smoothstep(.25,.75,abs(Ng.y)); alb*=.72+.30*g+.14*r_; alb=mix(alb*vec3(.92,.93,.96),alb*vec3(1.16,1.12,1.06),side*.55); rough=mix(.66,.90,side*.7+.3*r_); spec=.038; if(hi) N=bump(N,(g*.6+r_*.4)*close,.0022);
  } else if(id==24){ float g=texture(uNoise,vec3(uv*9.,2.)).r; alb*=.6+.9*g; rough=.95; }
#endif

#ifndef LOW
#if defined(P_BASE)||defined(P_WALL)||defined(P_LAND)
  // ---- fine grain: a normal and roughness map for every kind of surface that has no photograph of its own (Renderer::makeGrain)
  if(dist<26.&&!(id==26&&(((vId>>8)&255)==1||((vId>>8)&255)==2))){ vec3 gr=GRAIN(id); if(id==0&&abs(par-.44)<.01) gr.yz=vec2(2.6,.09); /* indoors a wall is painted, not cast */ if(id==0&&((vId>>8)&255)==5) gr.yz=vec2(6.5,.20); /* moulded trim of a car */ if(gr.z>0.){ vec2 t=uv;
#ifdef P_LAND
    vec3 an=abs(Ng); t=an.y>max(an.x,an.z)?vP.xz:an.x>an.z?vP.zy:vP.xy;
#endif
    t*=gr.y; if(id==11&&worn){ t*=11.; gr.z*=.45; } else if(id==11&&((vId>>8)&255)==248){ t*=5.; gr.z*=.30; } vec4 d=texture(uMat,vec3(t,gr.x)); float k=gr.z*smoothstep(26.,9.,dist);
    vec3 p1=dFdx(surfacePoint()),p2=dFdy(surfacePoint()),c1=cross(N,p1),c2=cross(p2,N); vec2 u1=dFdx(t),u2=dFdy(t); vec3 T=c2*u1.x+c1*u2.x,B=c2*u1.y+c1*u2.y; float m=max(dot(T,T),dot(B,B));
    if(m>1e-18){ vec2 s=(d.xy*2.-1.)*k*inversesqrt(m); N=normalize(N+T*s.x+B*s.y); }
    rough=clamp(rough+(d.z-.5)*.55*k,.05,1.); alb*=1.+(d.a-.5)*1.1*k; } }
#endif
#endif
#if defined(P_BASE)||defined(P_WALL)||defined(P_RICH)||defined(P_CUT)
  if(!(id==17&&((vId>>8)&255)==42)&&id!=18&&id!=11&&id!=12&&id!=13&&id<30&&!(id==8&&par>=.450&&par<=.460)&&!(id==7&&(metal>.6&&rough<.25||((vId>>8)&255)==249))&&!(id==0&&(par>.80&&rough<.15||abs(par-.44)<.01))&&!((id==7||id==0)&&(((vId>>8)&255)==3||((vId>>8)&255)>=250))){      // paint of a city: the louder a colour, the more the sun has taken of it; never brighter than old white, dirty where rain splashes up and runs down
    float ins=1.-indoors_(vP),L=lum(alb),hi_=max(alb.r,max(alb.g,alb.b)),lo_=min(alb.r,min(alb.g,alb.b)),loud=(hi_-lo_)/max(hi_,.02),up=1.-smoothstep(.2,.6,abs(Ng.y)); vec2 w=vec2(dot(vP.xz,vec2(-Ng.z,Ng.x)),vP.y); if(length(fwidth(vN.xyz))>.02*length(fwidth(vP))) w.x=vP.x*.8+vP.z*.6;      // on a rounded thing Ng jumps from facet to facet and would tear the dirt into tiles
    if(id==17){ float low=exp(-max(vP.y-.25,0.)*4.2)*up,d=.45+.55*ns(vP.xz*1.7+vP.y*2.6); alb=mix(alb,vec3(.13,.115,.095),low*d*.40); clear*=1.-.60*low*d; rough=mix(rough,.8,low*d*.7); }      // road dust on the sills
    else { alb=mix(vec3(L)*vec3(1.03,1.,.94),alb,1.-(.25+.37*ins)*smoothstep(.25,.95,loud))*(L>.30?(.30+(L-.30)*mix(.8,.42,ins))/L:1.);
      float run=ns(vec2(w.x*.9,w.y*.07)+3.7),spot=ns(w*.55); up*=.12+.88*ins; alb*=1.-up*(.40*exp(-max(vP.y-.15,0.)*2.8)*(.6+.6*spot)+.25*smoothstep(.50,.80,run)+.14*smoothstep(.45,.75,spot)); rough=min(1.,rough+.10*up); } }
#endif
  // ---- lighting
  float damp=max(min(wet.x,1.),film.x), mw=0.;
  if(damp>0.){ alb*=mix(1.,.46,damp); alb=desat(alb,1.+.25*damp); rough=mix(rough,mix(.38,.27,film.x),damp*.85); spec=mix(spec,.05,damp); N=normalize(mix(N,vec3(0.,1.,0.),damp*.6+.35*film.y)); }
#if defined(P_BASE)||defined(P_WALL)
  if(uWet>0.&&!(uWipe[1].w>.5&&dist<1.9&&id!=17)){ float k=uWet*smoothstep(.1,.7,Ng.y+.12); alb*=1.-.35*k; rough=mix(rough,min(rough,id==11||id==30?.66:.42),k); }
#endif
#define SKIN_OFF
#define SKIN_WIDE
#ifdef P_BASE
#undef SKIN_OFF
#undef SKIN_WIDE
#define SKIN_WIDE ,(faceSkin_||id==33&&portraitSheet((vId>>8)&255)?mix(2.1,5.2,smoothstep(.90,1.55,dist)):id==18||id==33?(dist<1.2?2.1:5.2):id==11&&worn?3.4:1.)      // soften the shadow continuously as a face moves away
#define SKIN_OFF +(id==18||id==33?smoothN*.022:id==11&&worn?smoothN*.020:vec3(0.))      // a face does not cut its own cheek with the steps of the shadow map
  if(id==17&&hi&&uWet>.05&&dist>1.25&&dist<10.&&Ng.y>-.25){      // crisp 3D spherical raindrops with dark refracted contact rim on wet car paint (from nachtregen.metal v4)
    vec3 ab=abs(Ng); bool sideBead=ab.y<.58; vec2 q=(ab.y>.55?vB.xz:(ab.x>.55?vB.zy:vB.xy))*(sideBead?vec2(38.,30.):vec2(36.,36.)),g=floor(q),o=h22(g)*.48+.26;
    vec2 d=fract(q)-o,ds=sideBead?vec2(d.x,d.y*.78):d; float r=.11+.13*h21(g+3.),l=length(ds),on=step(.54,h21(g+9.))*uWet*(1.-smoothstep(4.5,10.,dist))*smoothstep(-.25,.12,Ng.y);
    if(l<r&&on>.01){ float u_=l/r,dome=sqrt(max(1.-u_*u_,.06)); vec3 t1=normalize(cross(Ng,ab.y>.9?vec3(1.,0.,0.):vec3(.013,.97,.21))),t2=cross(Ng,t1);
      N=normalize(N+(t1*ds.x+t2*ds.y)/(r*dome)*.32*on); alb*=mix(1.,.76,smoothstep(.56,.96,u_)*on*.65); } }
  bool faceSkin_=id==18&&(vId&255)==31&&(((vId>>8)&255)>=200?portraitSheet((vId>>8)&255):uv.x<.525);
  vec3 Ns=N; if(id==18) N=normalize(mix(N,smoothN,faceSkin_?.52:.45));      // the surface reflects more detail than the tissues underneath
#endif
#ifdef P_BASE
  vec3 Ncc=N;
  if(clear>0.){
    // Komorebi clearcoat orange-peel micro-normal (MIT, assets/car/materials.js): breaks up sterile mirror reflections close up.
    if(id==17&&hi&&dist<9.) Ncc=normalize(N+(vec3(ns(vB.xy*58.+vB.z*19.),ns(vB.yz*58.+vB.x*19.+3.1),ns(vB.zx*58.+vB.y*19.+6.7))-.5)*((((vId>>8)&255)==42?.0032:.0065)*(1.-smoothstep(4.,9.,dist))));
    gCoatN=Ncc;
  }
#endif
  float ndl=dot(N,uSun),sn=0.; if(ndl>-wrap&&uSunCol.g>.002){ sn=-1.;
#ifdef P_BASE
    if((id==33&&((vId>>8)&255)<204)||(id==11&&worn)||(id==31&&((vId>>8)&255)==216)) sn=shadowOwn(vP,id==33?smoothN:Ng);
#endif
    if(sn<0.) sn=shadowAt(vP SKIN_OFF,id==18||id==33?smoothN:Ng SKIN_WIDE);
#ifdef P_GROUND
    if(hi&&dist<12.&&Ng.y>.8&&(id==2||id==3||id==19)) sn=groundContact(vP,Ng,sn);
#endif
    sn*=cut; }
  float dif=max((ndl+wrap)/(1.+wrap),0.)*sn; vec3 ld=uPal[17].rgb*(lampGlow(vP)*(.6+.4*N.y)),ls=vec3(0.); lamps(vP,N,V,rough,wrap,ld,ls); vec3 amb=ambient(N,vP.y); if(hairT.w>.001) amb=mix(amb,lum(amb)*vec3(1.12,1.,.88),.75)*1.25; float deep=id==18?(1.-smoothstep(.10,.30,lum(alb)))*smoothstep(.22,.34,rough):0.; if(id==18) amb=mix(amb,lum(amb)*mix(vec3(1.05,1.,.93),vec3(1.20,1.07,.92),deep),mix(.60,.88,deep)); if(id==33){ float ao_=mix(((vId>>8)&255)>=204?(((vId>>8)&255)==204?.58:.42):(((vId>>8)&255)==200?.55:.20),1.,heroAO); amb=mix(amb,lum(amb)*vec3(1.03,1.,.96),.62*(1.-uNight))*ao_*mix(.98,1.,uNight); } if(id==11&&worn) amb=mix(amb,lum(amb)*vec3(1.03,1.,.95),.40);      // blood shows through in the shade as well: skin does not go violet under a blue sky.
#ifdef P_ACTOR
  bool streetEye_=id==31 && ((vId>>16)&255)==6 && ((vId>>8)&255)<200 && vC.a<.14;
  if(streetEye_ && dist<7.){
    // Soft daylight falling past the brow, attenuated by the lid above.
    float eye_=(1.-gRoom)*(1.-uNight)*(1.-smoothstep(3.,7.,dist));
    amb=mix(amb,desat(mix(uPal[9].rgb,uPal[8].rgb,.52),.19),.48*eye_);
  }
#endif
  // light wanders from hair to hair and takes on their brown before it comes out: no blue in the shade
#ifdef P_BASE
  vec3 sss=vec3(dif);
  if(id==18){      // red light travels furthest under the skin: the edge of the shadow turns warm and soft
    vec3 reach_=faceSkin_?vec3(.285,.215,.180):vec3(.275,.210,.176);
    vec3 falloff_=mix(vec3(dot(Ns,uSun)),vec3(dot(smoothN,uSun)),faceSkin_?vec3(.718,.51,.34):vec3(.70,.50,.33))+reach_;
    if(faceSkin_){      // the falloff ends round, and the sky fills the shaded cheek
      vec3 tail_=max(.170-abs(falloff_),0.);
      falloff_=(max(falloff_,0.)+tail_*tail_*(.25/.170))*smoothstep(-.435,-.31,ndl);
      amb*=1.+.25*(1.-smoothstep(-.24,.43,ndl)*sn);
    }
    // At arm's length the other hand and the street are broad, warm
    // reflectors. Only return a fraction of available warm upper light
    // to the shaded side. Sleeve skin has its own pad, never a face.
    if(!faceSkin_&&(vId&255)==31&&((vId>>16)&255)==0&&vC.a<.90){
      float shade_=1.-smoothstep(-.32,.42,dot(smoothN,uSun))*sn;
      float broad_=.62+.38*max(smoothN.y,0.);
      amb+=vec3(1.,.82,.67)*shade_*broad_*(amb*.40+uSunCol*(.093*uPal[16].w*(1.-uNight)));
      reach_=vec3(.435,.34,.275);
      falloff_=mix(vec3(dot(Ns,uSun)),vec3(dot(smoothN,uSun)),vec3(.83,.69,.52))+reach_;
    }
    sss=max(falloff_/(1.+reach_),0.)*sn; ls*=faceSkin_?1.20:1.5;
    alb=mix(desat(alb,mix(faceSkin_?.79:.66,1.06,deep)),alb,clamp(sn*1.4,0.,1.)*(faceSkin_?smoothstep(-.40,.22,ndl):1.)); rough=mix(rough,max(rough,.60),deep);
  }
  N=Ns; ndl=dot(N,uSun);
#else
#define sss dif
#endif
  vec3 F0=mix(vec3(spec),alb,metal); vec3 dcol=alb*(1.-metal);
  vec3 H=normalize(V+uSun); float a=max(rough*rough,.012),nh=max(dot(N,H),0.),vh=clamp(dot(V,H),0.,1.),nv=clamp(dot(N,V),.03,1.); float dd=nh*nh*(a*a-1.)+1.; float D=a*a/(PI*dd*dd); float k=(rough+1.)*(rough+1.)/8.; float nl=max(ndl,0.); float G=1./((nv*(1.-k)+k)*(nl*(1.-k)+k));
  // Dyed jersey has no clear surface film. Its broad return follows the dye,
  // without a white grazing term or a second additive silhouette from fuzz.
  vec3 F=worn?F0*dcol:F0+(1.-F0)*pow(1.-vh,5.);
  vec3 sunOn=uSunCol; if((id==18||hairT.w>.001)&&uNight<.5) sunOn=mix(uSunCol,lum(uSunCol)*vec3(1.07,.99,.92),.50);      // one sees a face in a low sun as skin, not as orange (after boris-bikes, src/hero/skin.js, MIT)
  vec2 es=envShare(rough,nv); vec3 many=1.+F0*(1./max(es.x+es.y,.15)-1.);      // what bounces between the grains of rough metal before it leaves again, as in Filament (Apache-2.0): without it rough steel goes too dark
  vec3 c=dcol*(sunOn*sss+amb+ld)+uSunCol*F*many*min(D*G*.25,mix(16.,1.7,heldSteel))*nl*sn+ls*mix(vec3(1.),alb*14.,metal);
#ifdef P_BASE
  if(id==33){ vec3 hSun=uNight<.5?mix(uSunCol,lum(uSunCol)*vec3(1.02,1.,.97),.90):uSunCol; float hgl=dot(smoothN,uSun),hup=nl*sn*smoothstep(-.02,.10,hgl),r2=max(rough*.75,.34),a2=r2*r2,d2=nh*nh*(a2*a2-1.)+1.,k2=(r2+1.)*(r2+1.)/8.,g2=1./((nv*(1.-k2)+k2)*(nl*(1.-k2)+k2));
    // A broad sky lobe keeps the upper planes distinct from downward-facing
    // skin even on the shaded side. Suppress it indoors and under studio fill.
    float skySkin=(1.-uNight)*(1.-gRoom)*(1.-uPal[0].w);
    amb*=1.+skySkin*(.29*N.y-.045);
    int layer_=((vId>>8)&255);
    bool viewHand_=uViewHands>.5&&layer_>200&&layer_<203&&vC.a<.90;
    if(viewHand_){
      float soft_=(1.-smoothstep(-.4,.48,hgl)*sn)*(.76+.24*smoothN.y);
      amb+=vec3(1.,.84,.70)*soft_*(amb*.35+hSun*(.085*skySkin));
    }
    // Keep fine skin colour variation out of the bright shoulder of the
    // film curve when in direct sunlight.
    float compress_=max(lum(hSun)*hup/PI-.68,0.);
    hSun/=1.+.22*compress_;
    vec3 hd=dcol;
    float headWeight_=!viewHand_ && layer_<204?clamp(((1.-vC.a)*255.-34.)/220.,0.,1.):0.;
    if(!viewHand_ && layer_<204){
      // Broad skylight in the eye sockets, under the chin and between
      // muscles. Derive the fill from the street rather than adding emission.
      vec3 sky_=mix(uPal[9].rgb,uPal[8].rgb,.52);
      vec3 soft_=mix(sky_,vec3(lum(sky_)),.73)*(.72+.28*heroAO);
      float fill_=clamp(skySkin,0.,1.)*(1.-smoothstep(.0,.56,hgl));
      amb+=soft_*fill_*(.122+.192*headWeight_)*(.82+.18*clamp(1.-smoothN.y,0.,1.));
      if(((vId>>26)&1)!=0 && dist<7.){
        // A street probe reaches a metre along the normal. On a cheek the
        // samples can straddle the edge of a canopy. Integrate the wider
        // horizon on the shaded planes while keeping the local key light.
        float shade_=(1.-smoothstep(.03,.52,hup))*skySkin*mix(.24,1.,headWeight_)*(1.-smoothstep(3.,7.,dist));
        vec3 skyN_=mix(smoothN,N,.19);
        vec3 horizon_=mix(sky_,vec3(lum(sky_)),.82)*vec3(1.09,1.021,.916);
        float shape_=.78+.10*skyN_.y+.18*dot(skyN_,uSun);
        amb=mix(amb,horizon_*(shape_*(.81+.19*heroAO)),.69*shade_);
      }
    }
    vec3 far_=mix(vec3(ndl),vec3(hgl),mix(vec3(.46,.29,.21),vec3(.92,.80,.68),headWeight_)),w_=mix(vec3(.15,.09,.06),vec3(.24,.16,.12),headWeight_),in_=max((far_+w_)/(1.+w_),0.);      // the stand blurs the light in the skin on the screen (human_v2/stand.metal, blurFS); here each colour takes a softer surface and reaches round the edge of the shadow, red furthest
    if(viewHand_){
      vec3 reach_=vec3(.37,.28,.21);
      in_=max((mix(vec3(ndl),vec3(hgl),vec3(.82,.66,.55))+reach_)/(1.+reach_),0.);
    }
    in_*=in_/(in_+.04)*pow(vec3(sn),vec3(.62,.92,1.));
    c=hd*(hSun*in_/PI+(amb+ld))+ls+uSunCol*F*min(D*G*.25*.88+a2*a2/(PI*d2*d2)*g2*.25*(.10+.03*headWeight_),16.)*hup;      // match stand.metal: divide sun irradiance by PI, two GGX lobes on sharp N
    if(((vId>>8)&255)>=204){
      // Soft diffuse wrap for exposed skin, preserving directional light and occlusion.
      vec3 reach=vec3(.72,.58,.52);
      vec3 wide=max((mix(hgl,ndl,.24)+reach)/(1.+reach),vec3(0.));
      vec3 bounce=amb*(1.20+.13*clamp(1.-hgl,0.,1.)*(1.-uNight));
      // The studio mesh shares its rest-space weight across both
      // sides of the neck UV split. Skinning carries it through motion.
      float faceMix_=min((1.-vC.a)*(255./127.),1.);
      if(faceMix_>0. && uNight<1.){
        // Integrate the sky over a wider cone on the face. The horizon
        // supplies soft fill below the brows and under the cheekbones.
        vec3 horizon_=mix(uPal[9].rgb,uPal[8].rgb,.52);
        // Prevent the nearby ground sample from drawing a hard
        // stripe on the cheek when the normal turns towards the street.
        vec3 softSky_=mix(horizon_,vec3(lum(horizon_)),.78)*(.67+.33*heroAO);
        vec3 fill_=mix(softSky_*1.80,min(bounce,softSky_*2.0),.32);
        bounce=mix(bounce,fill_,.78*(1.-uNight)*faceMix_);
        wide*=mix(1.,.68*smoothstep(-.66,-.23,ndl),faceMix_);
        // Keep the broad part of the key independent of the shadow lookup
        // cutoff, which otherwise cuts hard arcs across the cheek.
        bounce+=hSun*(.087/PI)*(.6+.4*heroAO)*(1.-uNight)*faceMix_;
      }
      // A soft sky contribution keeps the bounced light on a moving face
      // continuous at changes in the air volume. Preserve coloured short
      // scattering in the cavities without painting on a fixed shadow.
      vec3 sky_=mix(uPal[9].rgb,uPal[8].rgb,.56+.24*smoothN.y);
      vec3 fillSky_=mix(sky_,vec3(lum(sky_)),.73);
      float openSky_=1.-uNight;
      bounce=mix(bounce,fillSky_*(1.26+.26*max(smoothN.y,0.))*(.61+.39*heroAO),.46*openSky_);
      vec3 tissueAO_=mix(vec3(.79,.73,.68),vec3(1.),heroAO);
      bounce+=openSky_*faceMix_*fillSky_*vec3(.28,.239,.211);
      vec3 direct=hSun*wide*(.40*sn+.60*sqrt(sn))*.71/PI;
      // Radiance of stand_film's area lights integrated over the diffuse hemisphere.
      // Keep local light and shadow from the city, with a continuous camera-space
      // fill. The exact per-lens fit is only selected by the isolated test rig.
      vec3 vf_=dot(V.xz,V.xz)>1.e-8?normalize(vec3(V.x,0.,V.z)):vec3(0.,0.,1.);
      vec3 right_=vec3(vf_.z,0.,-vf_.x);
      vec3 filmN_=normalize(mix(N,smoothN,PIER_SSS*.78));
      float nx_=dot(filmN_,right_),ny_=filmN_.y,nz_=dot(filmN_,vf_);
      float close_=1.-smoothstep(2.,6.,dist);
      vec3 shA_=mix(PIER_FAR0,PIER_NEAR0,close_);
      vec3 shB_=mix(PIER_FAR1,PIER_NEAR1,close_);
      vec3 shC_=mix(PIER_FAR2,PIER_NEAR2,close_);
      vec3 paper_=mix(PIER_FAR3,PIER_NEAR3,close_);
      bool studio_=uPal[12].w>0.;
      if(studio_){
        shA_=vec3(uPal[0].w,uPal[1].w,uPal[2].w);
        shB_=vec3(uPal[3].w,uPal[4].w,uPal[5].w);
        shC_=vec3(uPal[6].w,uPal[7].w,uPal[8].w);
        paper_=vec3(uPal[9].w,uPal[10].w,uPal[11].w);
      }
      float ev_=dot(shA_,vec3(1.,nx_,ny_))+dot(shB_,vec3(nz_,nx_*nx_,ny_*ny_))+
                dot(shC_,vec3(nx_*ny_,nx_*nz_,ny_*nz_));
      vec3 diffuse_=mix(vec3(clamp(ev_,.20,1.65)),vec3(1.),PIER_SSS*PIER_RADIUS*52.);
      vec3 incident_=direct+bounce;
      // Compress only the broad daylight lobe. Keep direct shadow, coloured
      // light from the street, low light and indoor falloff in the live frame.
      float level_=max(.0001,lum(incident_));
      float reflectance_=level_*uExp;
      float adapt_=clamp(.837/max(reflectance_,.08),.18,2.4);
      float adaptWeight_=smoothstep(.15,.55,reflectance_)*.92;
      vec3 box_=mix(incident_,vec3(level_),.62)*mix(1.,adapt_,adaptWeight_);
      box_*=mix(vec3(1.075,.984,.825),vec3(1.016,1.035,1.027),faceMix_);
      if(studio_) box_=vec3(.916,.925,.89);
      // Adapt the large fill more slowly than a bright sky or dark shop behind
      // the subject. The remaining light, wetness and all reflections stay live.
      float meter_=1.;
      if(!studio_ && uPal[0].w==0.){
        float gain_=clamp(texelFetch(uMeter,ivec2(0),0).r,.68,1.47);
        meter_=uSky.w<0.?1.:gain_;
        box_*=mix(1.,1./gain_,.78+.37*faceMix_*step(0.,uSky.w));
        // Keep soft light in the sockets, particularly against bright sky.
        float shade_=1.-smoothstep(.08,.58,sn*max(0.,hgl));
        box_*=1.+faceMix_*(.055+.153*shade_);
      }
      float amount_=studio_?1.:(.89+.03*faceMix_)*openSky_*(1.-uCloud*.45);
      vec3 soft_=mix(incident_,box_*diffuse_*paper_,amount_);
      soft_*=1.+faceMix_*smoothstep(.1,.58,openSky_)*(1.-smoothstep(.04,.25,lum(hd)))*.28;
      if(((vId>>8)&255)==204 && !studio_){
        // Compress the shadow-side contrast of the face without raising
        // highlights or adding a light source in a dark room.
        float depth_=1.-smoothstep(.38,1.22,lum(soft_)*uExp*meter_);
        float fill_=faceMix_*openSky_*smoothstep(.015,.23,level_*uExp);
        soft_*=vec3(1.)+fill_*(vec3(-.07,-.04,-.036)+depth_*vec3(.31,.345,.39));
      }
      // Warm diffuse sky bounce across the neck and shoulders. The
      // vertex blend follows the neckline through both texture sheets.
      if(!studio_) soft_*=vec3(1.)+vec3(.067,.041,.022)*openSky_*(1.-faceMix_)*smoothstep(.028,.22,reflectance_)*(1.-smoothstep(.82,1.56,reflectance_));
      float coatA_=PIER_COAT*PIER_COAT;
      float coatD_=nh*nh*(coatA_*coatA_-1.)+1.;
      float coatK_=(PIER_COAT+1.)*(PIER_COAT+1.)/8.;
      float coatG_=1./((nv*(1.-coatK_)+coatK_)*(nl*(1.-coatK_)+coatK_));
      float coat_=coatA_*coatA_/(PI*coatD_*coatD_)*coatG_*.25*PIER_CLEAR;
      c=hd*(soft_*tissueAO_+ld)+ls+
        uSunCol*F*min(D*G*.16+coat_,.73)*hup;
    }
    if(heroThick<.025&&hgl<.35&&uSunCol.g>.002){ float tsh=ndl>0.?sn:((vId>>8)&255)>=204?-1.:shadowOwn(vP+uSun*(heroThick+.004),vec3(0.)); if(ndl<=0.) tsh=(tsh<0.?shadowAt(vP+uSun*(heroThick+.004),vec3(0.),1.):tsh)*cut;
      c+=hd*hSun*exp(-heroThick/vec3(.0075,.0026,.0014))*(clamp(.35-hgl,0.,1.)*.22/PI*tsh); } }
#endif
#ifdef P_ACTOR
  if(worn && dist<7.){
    // On worn fabric diffuse skylight grazes the tops of folds.
    // Use the existing drape normal and retain the dye in the troughs.
    float shade_=(1.-smoothstep(.05,.45,nl*sn))*(1.-smoothstep(3.,7.,dist))*(1.-uNight)*(1.-gRoom);
    float crest_=smoothstep(-.32,.56,N.y);
    c=mix(c,desat(c,.80)*(.77+.56*crest_),shade_);
  }
#endif
  if(id==11&&!worn&&dist<40.){      // the fine hairs that stand off cloth catch light from the side and from behind: Charlie sheen with Neubelt's visibility, as in Filament
    vec3 fuzz=sqrt(max(dcol,vec3(0.)))*.30; float s2=max(1.-nh*nh,.0078);
    c+=fuzz*(uSunCol*(sn*nl*.6366*s2/(4.*max(nl+nv-nl*nv,.02)))+(amb+ld)*pow(1.-nv,3.)*.55)*smoothstep(40.,25.,dist); }
  vec3 surface_=N;
#ifdef P_BASE
  if(faceSkin_) surface_=normalize(mix(N,smoothN,.58));
#endif
  // Once all six faces are available the two lobes share one HDR capture.
  // Use its filtered mip for the metallic base, the sharp one for clearcoat.
  bool localFinish=false;
#ifdef CITY_CAPTURE
  localFinish=id==17&&((vId>>8)&255)==42 && uCityMix>=1. && distance(vP,uCityAt)<4.;
#endif
  vec3 R=reflect(-V,surface_); vec3 Fe=(F0*es.x+es.y)*many;
#ifdef P_GROUND
  // Dry aggregate retains the regular material response at grazing angles.
  if(id==2 && Ng.y>.6) c*=1.-.085*uStreetLight*(1.-uWet)*(1.-wet.y);
  if(film.x>0.&&Ng.y>.6){ mw=(.04+.96*pow(1.-clamp(dot(normalize(mix(N,vec3(0,1,0),film.y)),V),0.,1.),mix(3.2,4.8,film.y)))*mix(film.x*.95,1.,film.y)*(1.-wet.y); mw=min(mw*(1.+1.35*uNight),.95); c*=1.-mix(.35,.55,uNight)*film.y*max(film.z,.35); } else if(hi&&uNight>.01&&Ng.y>.6) mw=uNight*(id==2||id==19?.62:.20)*pow(1.-max(V.y,0.),3.)*(1.-wet.y)*(.55+.9*ns(vP.xz*.05));      // the reflection itself is added by the screen-space pass
  if(!hi||mw==0.||film.x<=0.)
#endif
  if(gRoom>0.){ vec3 rh=normalize(V+gRoomD); float rn=clamp(dot(N,rh),0.,1.),rd=rn*rn*(a*a-1.)+1.; c+=gRoomE*F0*min(a*a/(rd*rd),9.)*max(dot(N,gRoomD),0.)*1.6+gRoomE*(.55+.35*R.y)*Fe; }      // the lamps of the room and its walls, not the sky
#ifdef P_BASE
  else if(id==33&&((vId>>8)&255)>=204){
    float so=clamp(pow(nv+heroAO,exp2(-16.*rough-1.))-1.+heroAO,0.,1.),r2=max(rough*.50,.14);
    vec2 e2=envShare(r2,nv);
    vec3 wideEnv_,focusEnv_;
    float close_=1.-smoothstep(.00054,.00109,length(dFdy(vP)));
    if(close_>=1.){
      wideEnv_=ENV(R,rough);
      focusEnv_=ENV(R,r2);
    }else{
      wideEnv_=envAt(R,rough,vP.y);
      focusEnv_=envAt(R,r2,vP.y);
      if(close_>0.){
        wideEnv_=mix(wideEnv_,ENV(R,rough),close_);
        focusEnv_=mix(focusEnv_,ENV(R,r2),close_);
      }
    }
    c+=(wideEnv_*(.030*es.x+es.y)+.18*focusEnv_*(.034*e2.x+e2.y))*so*.40;
  }
  else if(id==33){ float so=clamp(pow(nv+heroAO,exp2(-16.*rough-1.))-1.+heroAO,0.,1.),r2=max(rough*.50,.14); vec2 e2=envShare(r2,nv); vec3 sk_=(ENV(R,rough)*(.0243*es.x+es.y)+.06*ENV(R,r2)*(.034*e2.x+e2.y))*so; c+=mix(sk_,vec3(lum(sk_)),.6*(1.-uNight)); }      // a blue sky on brown skin would read as pink
#endif
  else if((!worn||uWet>.05)&&(rough<.86||metal>.3)){
    vec3 seen_;
#ifdef CITY_CAPTURE
    if(localFinish) seen_=min(textureLod(uCity,faceUV(R+(vP-uCityAt)*.058),min(4.,rough*12.)).rgb,vec3(5.));
    else
#endif
#ifdef P_FIBRE
    // Ocular catchlight is already integrated in corneal coordinates.
    // Avoid a second, faceted panorama glint on the transparent shell.
    seen_=((vId>>8)&255)==208 ? vec3(0.) : envAt(R,rough,vP.y);
#else
    seen_=metalSees(N,R,normalize(vN.xyz),rough,metal>.5&&id!=17&&vP.y<9.&&uAir.w>.5);
#endif
    float hidden_=self*smoothstep(.15,.75,nv);
#ifdef P_BASE
    // Let direct lighting carry the bright core of the low sun. The lips occlude each other.
    if(faceSkin_){
      hidden_=self;
      seen_*=(1.-smoothstep(.67,.86,rough))/(1.+lum(seen_)*.36);
    }
#endif
    c+=seen_*(1.-hidden_)*Fe*mix(.68,1.,metal);
  }
#ifdef P_BASE
#ifdef CITY_CAPTURE
  // RallyBench live window-light sweep inside the player's cabin (MIT, docs/light.md): passing streetlights, neon and trees wash across dash, wheel & sleeves.
  if(uCityMix>0. && gRoom<=0. && id!=17 && dist<2.6){
    float cabinW=uCityMix*(1.-smoothstep(1.2,2.6,dist))*(1.-smoothstep(1.4,3.0,distance(vP,uCityAt)));
    if(cabinW>.01){
      vec3 winLight=localCity(normalize(N+vec3(0.,.25,0.)),3.6,amb);
      c+=dcol*max(winLight-amb*mix(.20,.55,uNight),vec3(0.))*(mix(.62,.18,uNight)*cabinW);
    }
  }
#endif
#endif
#ifdef P_BASE
  if(clear>0.){
    float cWet=id==17?mix(clear,max(clear,.92),uWet*.78):clear;
    vec3 Rcc=reflect(-V,Ncc);
    float Fc=(id==17?mix(.055,.12,uWet*uNight):.04)+.94*pow(1.-nv,mix(5.,4.2,uWet*uNight)); vec3 sl=gCoatS; vec3 coat=vec3(0.);
    if(gRoom>0.) coat=gRoomE*(.55+.35*Rcc.y);
    else if(!localFinish) coat=ENV(Rcc,id==17?mix(.06+.24*(1.-cWet),.025,uWet*.75):mix(.05,.20,uNight));
    if(id==17&&gRoom<=0.){
      if(!localFinish){
        coat=roadSeen(Rcc,coat);
        float side_=(1.-smoothstep(.35,.75,abs(Ncc.y)))*step(.5,uAir.w)*(1.-smoothstep(30.,60.,distance(vP,uCam)));      // the flank of a car in a street mirrors the houses and the road, not bare sky
        if(side_>.01) coat=mix(coat,streetIn(normalize(vec3(Ncc.x,0.,Ncc.z)),Rcc,coat),side_*cWet);
        Fc=mix(Fc,mix(.075,.19,uWet*uNight)+mix(.925,.81,uWet*uNight)*pow(1.-nv,mix(4.2,3.6,uWet*uNight)),side_);
      }
#ifdef CITY_CAPTURE
      float fp=length(fwidth(Rcc));
      coat=localCity(Rcc,clamp(mix(.15,.05,uWet)+mix(1.9,.65,uWet)*(1.-cWet)+log2(1.+18.*fp),.12,3.8),coat);
      Fc=mix(Fc,mix(.095,.23,uWet*uNight)+mix(.905,.77,uWet*uNight)*pow(1.-nv,mix(3.8,3.4,uWet*uNight)),uCityMix*(1.-smoothstep(4.,19.,distance(vP,uCityAt))));
#endif
    }
    if(id==17){ float hi_=max(alb.r,max(alb.g,alb.b)); coat=mix(coat,vec3(lum(coat))*.86,.62*(1.-uNight)*smoothstep(.45,.9,(hi_-min(alb.r,min(alb.g,alb.b)))/max(hi_,.004))); }      // a blue sky over a red bonnet must not turn it pink
    if(id==17 && ((vId>>8)&255)==42){
      // IOR 1.52. Keep window and sky reflections white at grazing angles.
      float edge=1.-clamp(dot(Ncc,V),0.,1.);
      float edge2=edge*edge;
      float f0=mix(.0426,.067,uWet);
      Fc=f0+(1.-f0)*edge2*edge2*edge;
    }
    if(id==17) Fc+=.023*uStreetLight*(1.-Fc);
    c=mix(c,coat,Fc*cWet); float shine=pow(max(dot(Rcc,uSun),0.),420.)*5.;
    if(id==17){
      // A filtered clear layer over the existing colour and metal flakes. Widen small highlights on curved panels.
      float variance=clamp(dot(fwidth(Ncc),fwidth(Ncc))*.28,0.,.025);
      float a2=mix(.0016,.0008,uWet)+variance+.014*(1.-cWet);
      if(((vId>>8)&255)==42) a2=mix(.00049,.00028,uWet)+variance+.008*(1.-cWet);
      float nh=clamp(dot(Ncc,normalize(V+uSun+vec3(.0001))),0.,1.);
      float lobe=(1.-nh)*(1.+nh)+a2*nh*nh;
      shine=(.013+.005*uStreetLight)*a2/(lobe*lobe)*smoothstep(0.,.25,dot(N,uSun));
    }
    c+=(uSunCol*shine*sn+sl*mix(1.,1.45,uWet*uNight))*cWet; }
  // Masked worn steel, polymer and the textured pistol use the same grazing highlights.
  if(id==31 && ((vId>>16)&255)>=10 && hi && dist<4.){
    float bevel=smoothstep(.18,.88,1.-nv);
    float strip=exp(-52.*(R.y-.24)*(R.y-.24));
    float polish=1.-smoothstep(.42,.88,rough);
    float nearGun=1.-smoothstep(1.4,4.,dist);
    vec3 fill=vec3(.72,.83,1.)*(.009+.064*uPal[16].w)+min(ld,vec3(1.))*.055;
    c+=fill*nearGun*(.08+.54*metal)*(.11+.64*bevel+strip*(.24+.52*polish));
    if(((vId>>16)&255)==14){
      // The sky arc moves over the curved glass and vanishes indoors.
      float arc_=exp(-105.*(R.y-.13)*(R.y-.13));
      float sky_=smoothstep(-.30,.42,R.y);
      c*=vec3(.58,.78,.96);
      c+=nearGun*vec3(.20,.48,.89)*(.015+.13*uPal[16].w)*(.08+.45*sky_+.62*arc_);
    }
    c=mix(c,vec3(lum(c))*vec3(.985,1.,1.03),.72*metal*step(rough,.95)*step(lum(alb),.35));      // blued steel and black paint throw the sky back grey: what they show is dust and oil as much as sky
  }
  if(id==18){      // Keep the secondary highlight on the broad curve of the face, away from sharp crease walls.
    float filmH_=faceSkin_?clamp(dot(surface_,H),0.,1.):nh;
    float a3=max(a*(faceSkin_?.46:.30),.02),d3=filmH_*filmH_*(a3*a3-1.)+1.;
    c+=vec3(.42,.17,.09)*dcol*uSunCol*smoothstep(-.35,.15,ndl)*smoothstep(.45,.05,ndl)*sn*.10+uSunCol*F*min(a3*a3/(PI*d3*d3)*G*.25,6.)*nl*sn*(faceSkin_?.34:.34);
  }
#endif
#if defined(P_BASE)||defined(P_CUT)
  if(hairT.w>.001){ float grey_=lum(c); c=mix(c,grey_*mix(vec3(1.),dcol/max(lum(dcol),1e-4),.55),smoothstep(0.,.02,c.b-c.r)*.85);      // what the sky leaves on hair takes on its colour
    float th=dot(hairT.xyz,H),s1=th+.10,s2=th-.16; vec3 own_=sqrt(max(dcol,vec3(0.)));      // two bands across the strands: a sharp one in the colour of the light, a wide one in the colour of the hair (Kajiya and Kay, shifted as by Marschner)
    c+=hairT.w*((uSunCol*sn*smoothstep(-.25,.35,ndl))*(.024*pow(max(1.-s1*s1,0.),56.)+own_*.17*pow(max(1.-s2*s2,0.),14.))+amb*own_*.08*pow(max(1.-dot(hairT.xyz,V)*dot(hairT.xyz,V),0.),6.)); }
#endif
#if defined(P_BASE)||defined(P_CUT)
  if(id==31 && ((vId>>8)&255)>=209 && ((vId>>8)&255)<=212) {
    // When locks are below a pixel, individual tube rims mirror the whole
    // sky. Limit that return to the broad brown lobe seen across a bundle.
    float l_=max(lum(c),.0);
    float env_=clamp(.06*lum(amb)+.006*lum(uSunCol),.018,.052);
    float high_=max(l_-env_,0.);
    c*=1.-.84*high_*high_/max((l_+.0001)*(env_*1.1+high_),.00001);
    c=mix(c,lum(c)*vec3(1.19,.95,.79),.47*smoothstep(.012,.085,l_));
    if(((vId>>8)&255)>209){
      // Fine pigment lines follow the groom as it deforms. Their
      // contribution vanishes with the pixel footprint before aliasing.
      // Each lock spans u=0..1. Resolve broad dye variations before
      // adding smaller ones on those locks covering enough pixels.
      vec3 u_=uv.x*vec3(3.,9.,28.)+.13*sin(uv.y*11.+uv.x*6.);
      vec3 resolved_=1.-smoothstep(vec3(.12),vec3(.48),fwidth(u_));
      float fibre_=dot(sin(6.283*u_)*resolved_,vec3(.52,.38,.27));
      float band_=max(0.,1.-pow(abs(dot(hairT.xyz,H)+.07),2.));
      float satin_=max(0.,dot(smoothN,normalize(V+vec3(-.2,.69,.01))));
      c=c*(.43+.28*fibre_)+vec3(1.14,.91,.76)*
        (pow(band_,24.)*.196*hairT.w+.015*pow(satin_,8.))*(1.+.45*fibre_)*lum(amb);
    }else c*=.45;
    // The short roots pick up the local scalp colour between the fibres.
    float scalp_=clamp(1.-vC.a,0.,1.);
    vec3 rootTint_=vec3(.392,.191,.117)*min(1.08,2.4*lum(amb)+.075*lum(uSunCol)*sn);
    // Tame the blue sky cast on the shadow side of dark chestnut
    // fibres. Preserve the bright specular band as the head rotates.
    float lit_=1.-uNight;
    float stop_=(uSky.w<0. || uPal[12].w>0.)?1.:clamp(texelFetch(uMeter,ivec2(0),0).r,.67,1.50);
    vec3 tint_=vec3(1.194,1.011,.86);
    float envMix_=1.-smoothstep(.02,.24,lum(c));
    c*=mix(vec3(1.),tint_*(.94/stop_),lit_*envMix_*.89);
    c=mix(c,rootTint_,scalp_*.53);
  }
  if((id==18||id==33||id==11||hairT.w>.001||(id==31&&((vId>>8)&255)==208))&&uNight>.01){      // people close by never sink into the dark altogether: the glow of the city, warm from the street and cool from the sky, and a rim of light on skin and hair
    float rim=worn?0.:pow(1.-nv,2.5)*max(.35+N.y,0.); vec3 city=mix(vec3(1.,.80,.60),vec3(.70,.82,1.),clamp(N.y*.6+.4,0.,1.));
    float key_=id==18||id==33?mix(.45,1.75,smoothstep(-.55,.85,dot(N,vec3(-.62,.30,.72)))):1.;      // lit shops stand on one side: a cheek in the light and one in the shade, or a face looks like grey clay
    c+=city*uNight*((dcol+(id==18||id==33?vec3(.020,.013,.009):vec3(0.)))*((id==11?.20:.44*key_)*(.70+.30*N.y+.25*nv)+.26*rim)+vec3(.62,.80,1.25)*rim*(id==11?.022:.045)+(id==11?0.:.011)*(rim+.25*max(N.y,0.)))*smoothstep(26.,9.,distance(vP,uCam)); }
#endif
  if(uRainP.x>0.){ float L=distance(vP,uCam); c+=dcol*vec3(1.,.93,.82)*uRainP.x*max(dot(N,V),0.)/(1.+.07*L*L); }      // the lamp on the video camera, in replays of tricks after dark
#ifdef P_GROUND
  if(wet.y>.004&&Ng.y>.6){                         // the block's puddles: a clean mirror of the scene, disturbed by drops and wheels
    vec2 p=vP.xz; vec2 g=waves(p,13.)*.0022; vec2 jp=p-uPud[1].xy+vec2(.5,.75); float jet=uNPud>1?smoothstep(2.2,.2,length(jp)):0.; if(jet>.01) g+=dropRings(p,.34,1.9)*.085*jet+waves(p*1.7,16.)*.012*jet; g+=dropRings(p,1.7,.35)*.012; if(uRain>.02) g+=dropRings(p,.5,1.6)*.05*uRain; g+=wakeRings(p)*.075; g*=1.-.8*smoothstep(.01,.08,fg);
    vec3 wn=normalize(vec3(-g.x,1.,-g.y)); float Fw=.05+.95*pow(1.-clamp(dot(wn,V),0.,1.),3.4); bool mir=hi&&abs(vP.y-uPlane)<.2;
    vec3 rf=mir?mirror(g*vec2(.75,.55)):ENV(reflect(-V,wn),.05); float s=pow(max(dot(wn,H),0.),900.)*sn; c=mix(c,c*mix(.85,.50,wet.z)*(1.-Fw)+rf*Fw+uSunCol*s*6.,wet.y);
    if(jet>.3){ float fo=smoothstep(.45,1.,jet)*smoothstep(.40,.86,nsl(p*.9+vec2(-uTime*.05,uTime*.21),.5)*.6+nsl(p*2.3-vec2(uTime*.11,uTime*.33),0.)*.4); c=mix(c,vec3(.80,.84,.86)*(uPal[8].rgb*.52+ld*.28+uSunCol*sn*.42),fo*.75*wet.y); }      // churned white where the hydrant lands
  }
#endif
#ifdef P_WALL
  c=mix(c,glass+ls*.5,pane);
#endif
  c+=emi;
  if(id==31&&((vId>>8)&255)==208) c=alb*(.48*lum(uPal[8].rgb)+.12*lum(uSunCol)*sn+.29*lum(amb)+.25*lum(ld)+uNight*.081)+emi;
#ifdef P_CUT
  oC=out_(c,alpha);
#else
  // Reflections use strictly positive alpha. Reserve the negative half
  // of the floating point attachment for local skin and fibre coverage.
  int pierLayer=(vId>>8)&255;
  bool pierSurface=(id==33&&(pierLayer==204||pierLayer==205))||
                   (id==31&&pierLayer>=206&&pierLayer<=213);
  // The scanned male face also bakes the sockets and nostrils. Avoid
  // counting them again in the coarse street contact shadow.
  float coverage_=pierSurface?1.:0.;
#ifdef P_ACTOR
  if(streetEye_ || (id==33 && pierLayer==200 && ((vId>>26)&1)!=0))
    coverage_=.78*(1.-smoothstep(3.,7.,dist));
#endif
  oC=out_(c,coverage_>0.?-coverage_:mw*(1.-hazeAmt(vP)));
#endif
#ifdef VIEW
  oC=vec4(VIEW==1?alb:VIEW==2?N*.5+.5:VIEW==4?amb*.5:VIEW==5?c*.5:emi,1.);
#endif
}
)GLSL";
// ---- helper, particle and post shaders ----

static const char *FS_DEPTH = R"GLSL(
in vec3 vP; in vec2 vUV; flat in int vId;
uniform sampler2DArray uAtlas,uPeople;
void main(){ int id=vId&255; if(id==32&&((vId>>16)&255)==13) discard; if(id==32&&((vId>>8)&255)<254&&texture(uPeople,vec3(vUV,float((vId>>8)&255))).a<.45) discard; if(id==32&&((vId>>8)&255)==255&&vUV.y>.8) discard; if(id==13){ vec2 g=vec2(vUV.x+vUV.y,vUV.x-vUV.y)/.085; vec2 f=abs(fract(g)-.5); if(.5-max(f.x,f.y)>.13) discard; }
  if(id==12){ float par=float((vId>>8)&255)/255.; vec2 dx=dFdx(vUV),dy=dFdy(vUV); if(textureGrad(uLeaf,vec3(leafUV(vUV,par),leafLayer(par,length(dFdx(vP))/max(length(dx),1e-7))),dx,dy).a<.5) discard; }
  if(id==6&&vUV.x<60.&&texture(uAtlas,vec3(fract(vUV.x),vUV.y,floor(vUV.x))).a<.4) discard; }
)GLSL";

static const char *VS_FULL = R"GLSL(
out vec2 q; void main(){ q=vec2((gl_VertexID<<1)&2,gl_VertexID&2); gl_Position=vec4(q*2.-1.,.99999,1.); }
)GLSL";

static const char *FS_SKY = R"GLSL(
in vec2 q; out vec4 o; uniform mat4 uIVP;
// Fair-weather heaps. mass: where one stands and how high; puff: the round knobs on it, a solid noise made of slices of the flat one
float mass(vec2 p,float h,float l){ return textureLod(uNoise,vec3(p*.8+.31,0.),l).r*.62+textureLod(uNoise,vec3(p*2.7+.4,0.),l).r*.38-.462+uCloud*.30-.10*h*h-.05*exp(-h*16.); }
float puff(vec2 p,float h,float l){ float z=h*4.5,k=floor(z),f=z-k; f=f*f*(3.-2.*f); vec2 o=vec2(.37,.71); float a=mix(textureLod(uNoise,vec3(p*7.3+o*k,0.),l).r,textureLod(uNoise,vec3(p*7.3+o*(k+1.),0.),l).r,f),b=mix(textureLod(uNoise,vec3(p*19.+o.yx*k,0.),l).r,textureLod(uNoise,vec3(p*19.+o.yx*(k+1.),0.),l).r,f); return abs(a*2.-1.)*.68+abs(b*2.-1.)*.32; }
void main(){ vec4 f=uIVP*vec4(q*2.-1.,1.,1.); vec3 d=normalize(f.xyz/f.w-uCam); vec3 c=skyCol(d)*mix(1.08,1.,max(uNight,uCloud)); float s=dot(d,uSky.xyz),mu=max(s,0.),ms=max(dot(d,uMoon.xyz),0.);
  if(uSky.w>.01&&d.y>0.){ vec3 a=abs(d); vec3 k=a.x>a.y&&a.x>a.z?vec3(d.yz/a.x,sign(d.x)):a.y>a.z?vec3(d.xz/a.y,sign(d.y)*2.):vec3(d.xy/a.z,sign(d.z)*3.); vec2 g=k.xy*95.,gi=floor(g); vec2 h=h22(gi+k.z*37.); float m=h21(gi+k.z*11.); float r=length(fract(g)-.2-.6*h),w=max((fwidth(g.x)+fwidth(g.y))*.55,.03); if(w<.8) c+=vec3(.85,.92,1.)*uSky.w*step(.95,m)*pow((m-.95)*20.,3.)*smoothstep(w,0.,r)*.30*smoothstep(.06,.55,d.y)*(.75+.25*sin(uTime*(2.+m*5.)+m*90.)); }      // stars, few of them over a lit city
  if(uMoon.w>.001){ float md=smoothstep(.99990,.99994,ms); vec3 mx=normalize(cross(uMoon.xyz,vec3(0,1,0))),my=cross(mx,uMoon.xyz); vec2 mp=vec2(dot(d,mx),dot(d,my))*70.; float mr=.72+.5*(nsl(mp*.11+.2,1.)-.5)-.35*smoothstep(.5,.62,nsl(mp*.05+.6,1.)); c+=uMoon.w*(vec3(1.,.96,.88)*md*mr*1.6+vec3(.20,.24,.34)*(pow(ms,900.)*.30+pow(ms,60.)*.05)); }
  if(d.y>.004){ vec2 p=d.xz/(d.y+.11); vec2 e=normalize(uSky.xz+1e-5);
    float ci=texture(uNoise,vec3(vec2(dot(p,vec2(.8,.6))*.012,dot(p,vec2(-.6,.8))*.060)+uTime*.0002,0.)).r; c=mix(c,uPal[12].rgb*.74+uPal[14].rgb*.53*mu*mu,smoothstep(.52,.80,ci)*.34*smoothstep(.05,.3,d.y));                          // high streaks
    // A march through their layer from the foot upwards. The knobs are only looked up inside a mass; two looks towards the sun give each point its shade.
    float far=smoothstep(.015,.13,d.y),lod=clamp(log2(.35/(d.y+.11)),0.,3.),T=1.,lean=.42*min(1.,1.1/length(p)),jit=h21(gl_FragCoord.xy+floor(uTime*60.)*3.7),phase=.75+.9*pow(mu,8.); vec3 sum=vec3(0.);
    if(far>0.) for(int i=0;i<16;i++){ float h=(float(i)+jit)/16.; vec2 u=p*(1.+lean*h)*.062+vec2(uTime*.0006,.17); float m=mass(u,h,lod); if(m<=0.) continue;
      float n=m-puff(u,h,lod)*mix(.07,.15,h); if(n<=0.) continue; float a=1.-exp(-n*46.*smoothstep(0.,.05,h+.01));
      float od=max(mass(u+e*.010,h+.10,lod),0.)*7.+max(mass(u+e*.024,h+.24,lod),0.)*9.,lit=(exp(-od)*.78+exp(-od*.22)*.30)*(1.-.45*exp(-n*40.))*1.25;
      sum+=T*a*mix(uPal[13].rgb*mix(.50,1.10,h),uPal[12].rgb*phase*1.15,clamp(lit*(.30+1.1*h),0.,1.)*(1.-.55*uCloud)); T*=1.-a; if(T<.03) break; }
    float cl=(1.-T)*far; if(cl>.001){ vec3 cc=sum/max(1.-T,.001)+uPal[14].rgb*pow(mu,6.)*(.4+1.2*T)*(1.-uCloud)+uMoon.w*vec3(.10,.12,.17)*pow(ms,24.)*(1.-cl*.7); c=mix(c,mix(cc,hazeCol(d),smoothstep(.22,.03,d.y)*.7),cl*.94); } }
  c+=uPal[15].rgb*smoothstep(.99955,.99985,s)*(1.-uCloud); if(d.y<0.) c=mix(c,hazeCol(d),smoothstep(0.,-.03,d.y)); o=vec4(mix(c,hazeCol(d),uFog.w*exp(-max(d.y,0.)*5.)),0.); }
)GLSL";

static const char *VS_PART = R"GLSL(
layout(location=0) in vec4 aPS; layout(location=1) in vec4 aCol; layout(location=2) in vec2 aQ; layout(location=3) in vec2 aK;
uniform mat4 uVP; out vec4 vC; out vec2 vQ; flat out vec2 vK; flat out float vS; out vec3 vP; out vec3 vL; out vec4 vH;
void main(){ vH=vec4(hazeCol(aPS.xyz-uCam),min(hazeAmt(aPS.xyz),.97)); vC=aCol; vQ=aQ; vK=aK; vS=aPS.w; vP=aPS.xyz; vL=vec3(0.);
  // Emissive particles and the pressure wave never read lamp light.
  if((aK.x<7.5||aK.x>10.5) && aK.x!=2. && aK.x!=6. && aK.x!=13. && aK.x!=14.){ vL=uPal[17].rgb*lampGlow(vP); vec3 sp=vec3(0.); lamps(vP,vec3(0.,1.,0.),vec3(0.,1.,0.),1.,3.,vL,sp); vL/=max(1.,max(vL.r,vL.g)); } gl_Position=uVP*vec4(aPS.xyz,1.); }
)GLSL";
// kinds: 0 water drop, 1 vapour or dust, 2 spark, 3 leaf, 4 water jet (q.y = seconds in flight), 5 falling water sheet, 6 flame, 7 mark on the ground, 8
// contact shadow, 9 crumbs, 10 blood, 11 stain, 12 lit smoke, 13 hot core, 14 ground wave, 15 glass, 16 paint and trim
static const char *FS_PART = R"GLSL(
uniform vec3 uPlumeSun;
uniform float uFxDetail;
in vec4 vC; in vec2 vQ; flat in vec2 vK; flat in float vS; in vec3 vP; in vec3 vL; in vec4 vH; out vec4 o; uniform sampler2DArrayShadow uShadow; uniform sampler2D uZ; uniform vec3 uAhead;
// ONE, ONE_MINUS_SRC_ALPHA. Burn away the rim before the core.
// Emission and occlusion share the same coverage, including soft contacts.
vec4 flameLayer(vec3 hot,float density,float fuel,float contact){
  float cover=smoothstep(.02,.64,density-.34*(1.-fuel))*smoothstep(.0,.08,fuel)*contact;
  return vec4(hot*((1.-.45*uNight)*cover),cover);
}
// Counter the cool daylight grade locally, leaving night lights alone.
vec3 neutralMist(float light){
  return light*mix(vec3(1.),vec3(1.075,1.,.90),(1.-uNight)*uStreetLight);
}
void main(){ float r=length(vQ),a,k=vK.x,sd=vK.y; vec3 c=vC.rgb;
  if(r>1.&&((k<1.5&&k>.5)||(k>5.5&&k<6.5)||(k>11.5&&k<14.5))) discard;
  if(k>13.5&&k<14.5){  // ground pressure front, broken by the surface
    float grain_=nsl(vP.xz*.19+sd,1.);
    float edge_=abs(r-.91+.057*(grain_-.5));
    a=vC.a*(1.-smoothstep(.006,.078,edge_))*(.32+.92*grain_);
    o=vec4((uPal[8].rgb*.21+uSunCol*.13)*vec3(1.,.79,.52)*a,a); return;
  }
  float soft_=1.,sceneZ_=0.;
  if(dot(uAhead,uAhead)>.5){
    sceneZ_=texelFetch(uZ,ivec2(gl_FragCoord.xy)/2,0).r;
    float gap_=sceneZ_-dot(vP-uCam,uAhead);
    if(gap_<=0.) discard;
    soft_=smoothstep(0.,clamp(.36*vS,.034,.5),gap_);
  }

  if(k>7.5&&k<8.5){ float R=min(min(vS,sd),.35); vec2 e=abs(vQ)-vec2(vS,sd)+R; float d=length(max(e,0.))+min(max(e.x,e.y),0.)-R; a=(1.-smoothstep(-c.r*.25,c.r,d))*vC.a*(1.-hazeAmt(vP)); if(a<.004) discard; o=vec4(0.,0.,0.,a); return; }      // 8 contact shadow: a soft box, vQ in metres from its middle, vS and sd its half sizes, c.r the width of the rim
  if(k>1.5&&k<2.5){
    float offset_=vQ.y-sd*(1.-vQ.x*vQ.x);
    a=exp(-offset_*offset_*4.)*smoothstep(1.,.3,abs(vQ.x))*vC.a; o=vec4(c*10.*a*soft_*mix(uGain,1.,.4),0.); return; }
  if((k>12.5&&k<14.5)||(k>5.5&&k<6.5&&sd<0.)){
    // Expanding fuel lobes. Bend both noise octaves around the axis,
    // keeping the absorbing soot opaque even where emission drops out.
    vec2 roll_=vec2(-vQ.y,vQ.x);
    vec2 uv_=vQ*.165+vec2(sd*.37,sd*.71-uTime*.25);
    float eddy_=nsl(uv_,.5);
    uv_+=roll_*(eddy_-.5)*.24;
    float fold_=nsl(uv_*2.8+vec2(0.,-uTime*.27),.5);
    float curl_=uFxDetail>.5?nsl(uv_*6.3+roll_*(fold_-.5)*.28,.7):fold_;
    // Keep an empty margin inside the quad. Projecting through the
    // turbulent rim lets isolated hot fingers and cold knots cross it.
    float fringe_=smoothstep(.34,.86,r);
    float radius_=r+fringe_*.30*(.5-curl_);
    float body_=.92-radius_+.78*(eddy_-.5)+.51*(fold_-.5);
    float soot_=1.-smoothstep(.02,.13,abs(curl_-.38+.19*(fold_-.5)));
    float temp_=clamp(body_*.83+.53*(fold_-.34)+.24*(curl_-.5)-.55*soot_,0.,1.);
    vec3 coal_=mix(vec3(.023,.014,.011),vec3(.46,.025,.004),smoothstep(.025,.25,temp_));
    vec3 hot_=mix(coal_,vec3(2.4,.33,.018),smoothstep(.22,.56,temp_));
    hot_=mix(hot_,vec3(3.9,2.1,.20),smoothstep(.51,.81,temp_));
    hot_=mix(hot_,vec3(4.9,2.95,.36),smoothstep(.82,.99,temp_));
    if(k>12.5){
      float white_=(1.-smoothstep(.25,.94,sd))*smoothstep(.43,.92,temp_);
      hot_=mix(hot_,vec3(10.,8.9,6.6)*(.58+.67*curl_),white_);
    }
    float burn_=k>12.5?0.:1.-vC.a;
    a=smoothstep(.005,.26,body_-.38*burn_)*(1.-smoothstep(.61,.97,max(radius_,r*.965)));
    o=flameLayer(hot_*mix(c,vec3(1.),.43),a,vC.a,soft_); return;
  }
  if(k>5.5&&k<6.5&&sd>=8.&&sd<16.){
    float y_=.5+.5*vQ.y;
    vec2 uv_=vec2(vQ.x*.14,vQ.y*.12-uTime*.47)+vec2(sd*.37,sd*.71);
    float bend_=nsl(uv_,.5)-.5;
    float strand_=nsl(uv_*vec2(2.85,1.63)+vec2(.12*bend_,-uTime*.22),.5)-.5;
    float x_=abs(vQ.x+bend_*(.28+.86*y_));
    float shape_=.83-x_-.82*y_+.33*bend_+(.34+.68*y_)*strand_;
    float heat_=smoothstep(.015,.54,shape_);
    a=smoothstep(-.07,.24,shape_-.14*(1.-vC.a))*smoothstep(.0,.32,y_)*(1.-smoothstep(.78,1.,r));
    vec3 hot_=mix(vec3(.72,.084,.013),vec3(2.85,1.12,.15),heat_);
    hot_+=vec3(.42,.52,.11)*heat_*heat_*(1.-y_);
    o=flameLayer(hot_*mix(c,vec3(1.),.29),a,vC.a,soft_); return;
  }
  if(k>5.5&&k<6.5){
    bool flash_=sd>=16.;
    if(flash_) sd-=16.;
    vec2 u=vQ*vec2(.17,.13)+vec2(sd*.37,sd*.71-uTime*.42); float n=nsl(u,0.)*.62+nsl(u*2.7+vec2(0.,-uTime*.5),0.)*.38,e=(1.-r)*1.25+(n-.5)*1.5-max(vQ.y,0.)*.25; a=smoothstep(.02,.75,e)*smoothstep(1.,.75,r)*max(smoothstep(-.05,.10+vS*.45,vP.y),step(vP.y,-1.)); vec3 h=mix(vec3(.85,.10,.01),vec3(1.,.42,.06),smoothstep(.0,.45,a)); h=mix(h,vec3(1.,.82,.45),smoothstep(.45,1.,a)); float bg=smoothstep(.45,1.1,vS);
    if(uFxDetail>.5&&bg>.0){
      float curl_=nsl(u*6.3+vec2(n*.21,-uTime*.28),.7)-.5;
      a*=1.+bg*(smoothstep(-.46,.01,curl_+a*.22)-1.);
      h=mix(h,vec3(1.,.69,.23),bg*smoothstep(.36,.86,a+curl_*.62));
    }
    if(flash_){
      // A gun flash is a brief light pulse, separate from burning fuel.
      a*=soft_*vC.a;
      o=vec4(h*c*(7.*a*(1.-.45*uNight)),.35*a); return;
    }
    vec3 hot_=h*c*(mix(6.,3.55,bg)*(.36+.64*vC.a));
    hot_.g=min(hot_.g,hot_.r);
    hot_.b=min(hot_.b,hot_.g);
    o=flameLayer(hot_,a,vC.a,soft_); return;
  }
  vec3 vd=normalize(vP-uCam); float mu=max(dot(vd,uSun),0.),sh=1.; if(uSunCol.g>.002&&(k<11.5||uFxDetail>.5)&&!(k>.5&&k<1.5&&max(c.r,c.g)<.08)) for(int i=0;i<4;i++){ vec3 t=(uSh[i]*vec4(vP,1.)).xyz*.5+.5; if(all(greaterThan(t.xy,vec2(.01)))&&all(lessThan(t.xy,vec2(.99)))){ sh=texture(uShadow,vec4(t.xy,float(i),t.z-.001)); break; } }
  vec3 sky=uPal[8].rgb*vec3(.47,.53,.60)+vL*.8;
  if(k>14.5){
    // The short axis is the thickness of a tumbling chip. Oblique cuts
    // remove different corners of its velocity-aligned footprint.
    float h_=fract(fract(sd)*7.31), t_=fract(fract(sd)*3.57);
    vec2 p_=vec2(vQ.x,vQ.y+vQ.x*(h_-.5)*.64);
    float edge_=max(abs(p_.y),max(abs(p_.x+.47*p_.y+.16*t_),abs(p_.x-.65*p_.y-.17*h_)));
    a=vC.a*(1.-smoothstep(.85,1.,edge_));
    if(a<.004) discard;
    if(k<15.5){
      float flash_=step(8.,sd)*(1.-smoothstep(.015,.11,abs(fract(sd+uTime*4.)-.5)));
      c*=min(vec3(.74),sky*.61+uSunCol*sh*(.08+.14*t_))*(.54+.46*h_);
      c+=uSunCol*sh*flash_*2.3;
    } else c*=sky*.77+uSunCol*sh*(.09+.32*h_);
    o=vec4(mix(c,vH.rgb,vH.a)*a,a); return;
  }
  if(k>11.5){
    // Integrate a noisy chord. One short step toward the sun estimates how
    // much material lies between the visible curl and the light.
    vec2 uv_=vQ*.20+vec2(sd*.37,sd*.71-uTime*.046);
    float broad_=nsl(uv_,1.);
    // Coolant uses the existing smoke samples. Twist the fine octave
    // around each rising lobe and keep the sun-facing rim neutral.
    bool steam_=sd>=8. && sd<16.;
    bool soot_=sd>=16. && sd<32.;
    if((steam_ || soot_) && uFxDetail>.5) uv_+=vec2(-vQ.y,vQ.x)*(.32*(broad_-.5));
    float fine_=uFxDetail>.5?nsl(uv_*3.28+vec2(broad_*.25,-uTime*.06),.5):broad_;
    float n_=mix(broad_,fine_,(steam_ || soot_) ? .52 : .34);
    if(soot_){
      // Narrow and bend the base of each rising curl. The wreck and the
      // blast share this profile so their overlapping feet don't form a disc.
      bool cap_=sd>=24.;
      float x_=abs(vQ.x+.86*(broad_-.5));
      float edge_=cap_?r:max(r,.26+1.12*x_-.27*vQ.y);
      float rho_=smoothstep(.0,.56,.87-edge_+1.48*(n_-.5))*(1.-smoothstep(.78,1.,r));
      // Absorb the sky through the full chord, keeping a soft silhouette.
      float pass_=1.-smoothstep(0.,.82,rho_*vC.a);
      pass_*=pass_;
      a=(1.-pass_*pass_)*soft_;
      if(a<.004) discard;
      // The packed shade also tags long-lived oil in the simulation. Decode
      // it here, using one low albedo for the stem, cap and burning wreck.
      float albedo_=.076+.60*c.g;
      float facing_=dot(vQ,uPlumeSun.xy)+rho_*uPlumeSun.z;
      float rim_=smoothstep(-.32,.90,facing_+.58*(fine_-.5))*(1.-.91*rho_*rho_);
      float light_=albedo_*(.44*lum(uPal[8].rgb)+.27*lum(uSunCol)*sh*rim_+.038*lum(vL));
      light_=mix(light_,lum(vH.rgb),vH.a*smoothstep(28.,100.,length(vP-uCam)));
      c=neutralMist(light_)*vec3(1.07,1.,.93);
      // Counter the residual blue transmitted by dense soot against open
      // sky. Limit the correction where the background itself takes over.
      if(sceneZ_>3000.) c+=vec3(.86,.48,.076)*(uStreetLight*min(1.-a,.04));
      o=vec4(c*a,a); return;
    }
    float rim_=r+(.5-n_)*.94;
    float chord_=sqrt(max(0.,1.-rim_*rim_))*(1.-smoothstep(.67,1.,r));
    float rho_=chord_*smoothstep(.14,.66,n_+.21*(1.-r));
    float facing_=dot(vQ,uPlumeSun.xy)+chord_*uPlumeSun.z;
    float cover_=rho_*(1.-.67*facing_);
    if(uFxDetail>.5) cover_*=.48+1.12*nsl(uv_+uPlumeSun.xy*.043,1.);
    float through_=exp2(-2.6*cover_);
    float fill_=lum(uPal[8].rgb)*(.53-.19*rho_);
    vec3 key_=uSunCol*sh*through_*(.19+.57*smoothstep(-.66,.86,facing_+.7*(fine_-.5)));
    a=(1.-exp2(-2.35*rho_))*vC.a*soft_;
    if(a<.004) discard;
    if(steam_){
      a*=smoothstep(.18,.65,n_+.10*chord_);
      c=neutralMist(c.g*(fill_+lum(key_+vL*.54)));
    } else c*=vec3(fill_)+key_+vL*.54;
    // A close plume must not inherit the colour of the distant horizon.
    o=vec4(mix(c,vH.rgb,vH.a*smoothstep(28.,100.,length(vP-uCam)))*a,a); return;
  }
  if(k<.5){ a=smoothstep(1.,.45,r); float gl=smoothstep(.5,.0,length(vQ-vec2(.2,.3))); c=c*(sky*1.15+uSunCol*sh*(.13+.50*pow(mu,5.)))+(uSunCol*sh+vL)*gl*.30; }
  else if(k<1.5 && sd>=8.){
    // Dry tyre smoke. Break the centre up as well as the silhouette.
    vec2 uv_=vQ*vec2(.13,.21)+vec2(sd*.37,sd*.71-uTime*.046);
    float billow_=nsl(uv_,1.);
    float curl_=nsl(uv_*3.3+vec2(.23*billow_,-uTime*.08),.5);
    float n_=mix(billow_,curl_,.52);
    a=(1.-smoothstep(.21,.98,r))*smoothstep(.26,.73,n_+.13*(1.-r));
    c=neutralMist(c.g*lum(sky*.92+uSunCol*sh*(.15+.18*n_)));
  }
  else if(k<1.5){
    float n=nsl(vQ*.085+sd*.37-vec2(0.,uTime*.012),1.)*.62+nsl(vQ*.24+sd*.71,1.)*.38; if(vS<1.6) n=mix(n,nsl(vQ*.55+sd*1.3,0.),.45*(1.-vS/1.6)); float rr=r+(n-.52)*1.5; a=clamp((1.-rr*abs(rr))*1.15-smoothstep(.10,1.1,vS)*(1.-n)*mix(.35,1.25,smoothstep(.03,.11,c.g)),0.,1.)*smoothstep(1.,.55,r); a*=a*(3.-2.*a)*max(smoothstep(-.10,.12+vS*.3,vP.y),step(vP.y,-1.)); a*=mix(exp(-3.2*r*r)*1.25,1.,smoothstep(.8,1.8,vS)); c*=sky*1.15+uSunCol*sh*(.16+.75*pow(mu,5.)); }
  else if(k>10.5){
    float n=nsl(vQ*.19+sd,0.)*.50+nsl(vQ*.61+sd*.7,0.)*.32+nsl(vQ*2.1+sd*.3,0.)*.18,edge=r+(n-.5)*.80,thick=1.-smoothstep(.30,.86,edge);      // blood: ragged at the rim, nearly black where it stands deep, and wet
    a=(1.-smoothstep(.70,.77,edge))*mix(.90,.985,thick);
    vec3 wn=normalize(vec3((nsl(vQ*.5+sd,0.)-.5)*.07,1.,(nsl(vQ*.5+sd+.4,0.)-.5)*.07)+vec3(vQ.x,0.,vQ.y)*.25*smoothstep(.55,.75,edge)),R=reflect(vd,wn); R.y=abs(R.y);
    float F=.04+.96*pow(1.-clamp(-dot(vd,wn),0.,1.),5.);
    c*=mix(1.55,.62,thick)*(vec3(.30)*(1.-uNight)+sky*.95+uSunCol*sh*.62);
    c+=mix(.25,1.,vS)*(vec3(lum(skyCol(R)))*F*mix(.42,1.,uNight)+vL*(.02+F)*.35+uSunCol*sh*pow(max(dot(R,uSun),0.),500.)*5.*F);
  }
  else if(k>9.5){ float w=mix(.28,.95,smoothstep(-1.,.7,vQ.x)),e=length(vec2(vQ.x,vQ.y/w)); a=1.-smoothstep(.62,1.,e); c*=(vec3(.22)+sky*.62+uSunCol*sh*.30)*mix(.55,1.25,smoothstep(.2,.95,e)); c+=(sky*.10+uSunCol*sh*.16)*smoothstep(.34,.0,length(vQ-vec2(.42,.30))); }  // a drop of blood: dark in the middle, drawn out behind, one wet glint
  else if(k>8.5){ vec2 g=vP.xz*22.,i=floor(g); float h=h21(i+sd),z=max(fwidth(g.x),fwidth(g.y)),t=h21(i+7.7),cv=smoothstep(1.,.1,r)*vC.a; vec2 p=(fract(g)-.5)*mat2(cos(h*40.),sin(h*40.),-sin(h*40.),cos(h*40.))*vec2(1.,1.+1.6*t); // Tempered glass, cut on the bias, with short sun glints.
    float piece_=max(max(abs(p.x),abs(p.y)),abs(p.x+.71*p.y-.05));
    a=mix(step(1.-.59*cv,h)*step(piece_,.21+.23*t),cv*.11,smoothstep(.25,.9,z));
    float glint_=step(.86,h21(i+2.))*step(t,.61);
    c=t<.61?vec3(.46,.61,.63):t<.85?vec3(.03):c;
    c*=sky*1.1+uSunCol*sh*(.45+glint_*2.6); }      // 9 crumbs of glass, plastic and paint
  else if(k>6.5){ float e=max(abs(vQ.x),length(vQ)*step(.001,abs(vQ.y)+abs(dFdx(vQ.y))+abs(dFdy(vQ.y)))),n=nsl(vP.xz*.9+sd,0.); a=smoothstep(1.,.62,e+(n-.5)*.35)*(.72+.5*(n-.3)); c*=sky*1.1+uSunCol*sh*.5; }      // 7 tyre mark, scorch, foam
  else if(k<3.5){ float w=.62*(1.-vQ.x*vQ.x)*(.85+.3*vQ.x); a=smoothstep(w,w-.12,abs(vQ.y)); c*=(.75+.35*smoothstep(.0,.12,abs(vQ.y)))*(sky*1.1+uSunCol*sh*(.42+.5*pow(mu,3.))); }
  else { float t=vQ.y,e=k<4.5?abs(vQ.x):0.; vec2 u=k<4.5?vec2(vQ.x*.035+sd,(t-uTime)*.42):vec2(vQ.x*.16,(t*.55-uTime)*.30);      // moving water: long streaks that travel with the flow and tear apart as it falls
    float n=nsl(u*vec2(1.,.55),0.)*.55+nsl(u*vec2(3.1,1.4)+.37,0.)*.45,br=k<4.5?smoothstep(.10,vK.y<0.?.6:.8,t):smoothstep(.05,.5,t)*.75; a=smoothstep(.30+br*.30,.44+br*.36,n+(1.-br)*.22)*smoothstep(1.,.35,e+(n-.5)*.9*br);
    a*=k<4.5?.70+.45*n:mix(.60,1.,smoothstep(.02,.40,t)); float gl=smoothstep(.60,.74,n); c=c*(sky*1.05+uSunCol*sh*(.12+.55*pow(mu,5.)))*(.78+.5*n)+(uSunCol*sh+vL)*gl*.30; }
  a*=vC.a*soft_; if(a<.004) discard; o=vec4(mix(c,vH.rgb,vH.a)*a,a); }
)GLSL";

// Falling rain: streaks in a box that travels with the camera, placed from their number alone. They catch the light of lamps they fall past.
static const char *VS_RAIN = R"GLSL(
uniform mat4 uVP; uniform sampler2D uRoof; out vec2 vQ; out vec4 vC; 
void main(){ int i=gl_VertexID/6,c=gl_VertexID%6; vec2 q=vec2(c==1||c==2||c==4?1.:-1.,c>1&&c!=3?1.:0.); float s=float(i); vec3 h=vec3(h11(s*.717+1.),h11(s*1.313+7.),h11(s*.531+3.)); const vec3 B=vec3(30.,16.,30.); vec3 v=vec3(-1.1,-8.6-1.6*h.x,.7);
  vec3 p=uCam+mod(h*B+v*uTime-uCam,B)-B*.5; vec4 t=uRainM*vec4(p,1.); vec2 u=t.xy*.5+.5; bool dry=min(u.x,u.y)>0.&&max(u.x,u.y)<1.&&texture(uRoof,u).r<t.z*.5+.5-.0005;
  vec3 e=p-uCam; float d=length(e); vec3 dir=normalize(v),sd=normalize(cross(dir,e)); float w=max(.0018,d*1.1/uRes.y),al=min(.0018/w*2.,1.)*smoothstep(15.,8.,d)*smoothstep(.8,3.5,d); vec3 l=uPal[8].rgb*.50+uSunCol*.05,sp=vec3(0.); lamps(p,vec3(0,1,0),vec3(0,1,0),1.,3.,l,sp); vC=vec4(min(l,vec3(.8))*al,d); vQ=vec2(q.x,q.y);
  p+=sd*q.x*w+dir*(q.y*(.22+.16*h.x)); gl_Position=dry||h.z>uRain*1.05?vec4(0.,0.,2.,1.):uVP*vec4(p,1.); }
)GLSL";
static const char *FS_RAIN = R"GLSL(
in vec2 vQ; in vec4 vC; out vec4 o; uniform sampler2D uZ; void main(){ if(texelFetch(uZ,ivec2(gl_FragCoord.xy)/2,0).r<vC.w) discard; float a=pow(1.-abs(vQ.x),mix(1.,2.1,uNight))*smoothstep(0.,.25,vQ.y)*smoothstep(1.,.6,vQ.y)*mix(.62,.34,uNight); vec3 rc=mix(vC.rgb,mix(vC.rgb,vec3(.58,.74,.98)*max(lum(vC.rgb),.16),.65),uNight); o=vec4(rc*a,a*mix(.16,.11,uNight)); }
)GLSL";

static const char *FS_LINZ = R"GLSL(
out vec4 o;
#ifdef DEPTH_ZERO
uniform sampler2D uDepth;
#else
uniform sampler2DMS uDepth;
#endif
 uniform mat4 uP; void main(){ o=vec4(uP[3][2]/(texelFetch(uDepth,ivec2(gl_FragCoord.xy)*2,0).r*2.-1.+uP[2][2])); }        // half-size view depth
)GLSL";
// Reflections on wet streets and water: follows the mirrored ray through the picture itself, half size. What it cannot find there comes from the sky and the
// stand-in canyon.
static const char *FS_SSR = R"GLSL(
in vec2 q; out vec4 o; uniform sampler2D uTex,uZ; uniform mat4 uVP; uniform vec3 uRight,uUp,uFwd; uniform float uStir;
vec3 at(vec2 u,float z){ return uCam+(uFwd+uRight*(u.x*2.-1.)+uUp*(u.y*2.-1.))*z; }
void main(){ float m=textureLod(uTex,q,0.).a; if(m<.004){ o=vec4(0.); return; } float z=texelFetch(uZ,ivec2(gl_FragCoord.xy),0).r; vec3 p=at(q,z),V=normalize(uCam-p); float d=length(uCam-p); ivec2 t4=ivec2(gl_FragCoord.xy)&3; int b4=(t4.x^t4.y)&1,c4=t4.y&1,d4=((t4.x^t4.y)>>1)&1,e4=t4.y>>1; vec2 r=(vec2(b4*8+c4*4+d4*2+e4,e4*8+d4*4+c4*2+b4)+h21(gl_FragCoord.xy+7.))/16.; r=fract(r+vec2(.7549,.5698)*uStir);      // sixteen directions in every 4 x 4 pixels, which the pass that adds the reflections averages; others in the next picture, which smoothing over time averages
  vec3 n; float rg,pud=0.;
  if(p.y<-1.2){ vec4 w=river(p.xz,.55+.25*uRain); n=normalize(vec3(-w.x,1.,-w.y)); rg=sqrt(w.z)*.8; }      // open water
  else { vec3 k=pools(p.xz); pud=k.y; float g=nsl(p.xz*1.7,0.); vec2 b=(vec2(texture(uNoise,vec3(p.xz*2.3,2.)).r,texture(uNoise,vec3(p.zx*2.3+.4,2.)).r)-.5)*.14*(1.-smoothstep(0.,.55,k.y))/(1.+d*.05); if(uRain>.02) b+=(dropRings(p.xz,.42,1.7)*.055+dropRings(p.xz,.23,2.3)*.030)*uRain*k.y/(1.+d*.11); n=normalize(vec3(b.x,1.,b.y)); rg=mix(mix(.18,.085+.04*g,min(k.x*1.6,1.)),.0025,k.y); }
  vec3 f=normalize(vec3(-V.x,0.,-V.z)+1e-5); n=normalize(n+f*(r.x-.5)*rg*1.2+cross(f,vec3(0,1,0))*(r.y-.5)*rg*.22);                   // roughness smears along the line of sight, which is what draws lamps out into long streaks
  vec3 R=reflect(-V,n); if(R.y<.01) R=normalize(vec3(R.x,.01,R.z)); vec3 c=envAt(R,mix(.12,.03,pud),p.y+1.)*mix(vec3(1.),vec3(.78,.88,1.18),uNight*uWet); float t=.12+z*.012,s0=0.,L=0.; bool hit=false,hid=false; float grow=1.24+.06*r.x;
  for(int i=0;i<26;i++){ vec3 w=p+R*t; vec4 h=uVP*vec4(w,1.); if(h.w<.1) break; vec2 u=h.xy/h.w*.5+.5; if(min(u.x,u.y)<0.||max(u.x,u.y)>1.) break; float zz=textureLod(uZ,u,0.).r,dz=h.w-zz; if(dz>0.&&dz<.6+(t-s0)*1.5){ hit=true; L=t; break; } hid=hid||dz>0.; s0=t; t=t*grow+.10; if(t>900.) break; }
  if(hit){ float a=s0,b=L; for(int i=0;i<5;i++){ float mt=(a+b)*.5; vec4 h=uVP*vec4(p+R*mt,1.); vec2 u=h.xy/h.w*.5+.5; if(h.w>textureLod(uZ,u,0.).r) b=mt; else a=mt; } vec4 h=uVP*vec4(p+R*b,1.); vec2 u=h.xy/h.w*.5+.5; vec2 e=smoothstep(vec2(0.),vec2(.06,.10),min(u,1.-u)); float sp=rg*b/(z+b*.6)*uRes.y*1.5; float ml=clamp(log2(max(sp,1.)),0.,mix(5.,.45,pud)); vec3 k=textureLod(uTex,u+(r.yx-.5)*exp2(ml)*.6*(1.-.85*pud)/uRes,ml).rgb; float l=lum(k)*uExp; float chroma=max(k.r,max(k.g,k.b))-min(k.r,min(k.g,k.b)); k*=min(1.+uNight*(4.2+2.6*smoothstep(.04,.35,chroma*uExp))*smoothstep(.05,.45,l),mix(7.5,1.8,smoothstep(.005,.09,rg))/max(l,1e-3)); c=mix(c,k,e.x*e.y); }        // signs are far brighter than a picture can show: their reflections say so
  else if(hid) c*=mix(.85,.32,uNight);           // lost behind something close: most likely a dark wall, not open sky
  o=vec4(c*m,m+(pud>.55?2.:0.)); }
)GLSL";
static const char *FS_SSRMIX = R"GLSL(
in vec2 q; out vec4 o; uniform sampler2D uTex,uSsr,uZ; void main(){
#ifdef VIEW
  discard;
#endif
  float m=textureLod(uTex,q,0.).a; if(m<.004) discard; ivec2 sz=textureSize(uSsr,0),top=sz-1,ip=clamp(ivec2(q*vec2(sz)),ivec2(0),top); float z=texture(uZ,q).r; vec4 c0=texelFetch(uSsr,ip,0);
  // Sixteen neighbours, weighted by how far they are from this very point: A mirror (puddle) gets a narrow tent; on wet asphalt all
  // sixteen count alike, for they hold the sixteen directions of one pattern. The brighter a sample, the less it counts, or single hits on a lamp stand there as dots.
  bool mirror=c0.a>1.5; vec4 s=vec4(0.); vec2 at_=q*vec2(sz)-.5,f=fract(at_); ivec2 b=ivec2(floor(at_));
  for(int y=-1;y<=2;y++)for(int x=-1;x<=2;x++){ ivec2 p=clamp((mirror?b:ip)+ivec2(x,y),ivec2(0),top); vec2 w=mirror?max(1.-abs(vec2(x,y)-f)*.55,0.):vec2(1.); if(mirror) w*=w; vec4 t=texelFetch(uSsr,p,0); float pud=step(1.5,t.a),ta=t.a-2.*pud;
    float k=step(.004,ta)*w.x*w.y*(mirror?mix(.35,1.,pud):1.-.65*pud)/((1.+abs(texelFetch(uZ,p,0).r-z)*.6)*(1.+lum(t.rgb)*uExp*(mirror?.9:.30))); s+=vec4(t.rgb,ta)*k; }
  o=vec4(s.rgb/max(s.a,1e-4)*m,0.); }
)GLSL";
// Light scattered by the air between the eye and what it sees, half size: halos around lamps and the beams of headlights. uL: place and beam (cosine of its
// half angle, 0 all round), colour, direction of each of the strongest lights in view.
static const char *FS_AIR = R"GLSL(
in vec2 q; out vec4 o; uniform sampler2D uZ; uniform vec3 uRight,uUp,uFwd; uniform vec4 uL[45]; uniform int uN; uniform float uDens;
uniform sampler2DArrayShadow uShadow; uniform vec4 uDust[16]; uniform int uDn,uSteps; uniform float uJt;
// Air one can see: the ray is walked in steps and each step asks the shadow map whether the sun gets there, as in Godot's volumetric fog, only along the ray and without its grid.
float sunAt(vec3 p){ for(int i=0;i<4;i++){ vec3 t=(uSh[i]*vec4(p,1.)).xyz*.5+.5; if(all(greaterThan(t.xy,vec2(.01)))&&all(lessThan(t.xy,vec2(.99)))) return texture(uShadow,vec4(t.xy,float(i),t.z-.001)); } return 1.; }
float dustAt(vec3 p){ float a=0.; for(int i=0;i<uDn;i++){ vec3 e=p-uDust[i*2].xyz; e.y*=1.5; float r=length(e)/uDust[i*2].w; if(r<1.){ vec3 w=p-vec3(0.,uDust[i*2+1].y*.35,0.); float n=(textureLod(uNoise,vec3(w.xz*.013,2.),2.).r+textureLod(uNoise,vec3(w.xy*.015+.37,2.),2.).r+textureLod(uNoise,vec3(w.zy*.014+.71,2.),2.).r)/3.; n=clamp((n-.5)*1.9+.5,0.,1.); a+=uDust[i*2+1].x*smoothstep(1.,.30,r+(n-.5)*1.3); } } return a; }
void main(){
#ifdef VIEW
  o=vec4(0.,0.,0.,1.); return;
#endif
 float z=min(texelFetch(uZ,ivec2(gl_FragCoord.xy),0).r,900.); vec3 d=uFwd+uRight*(q.x*2.-1.)+uUp*(q.y*2.-1.); float k=length(d),D=z*k; d/=k; vec3 s=vec3(0.);
  for(int i=0;i<uN;i++){ vec4 A=uL[i*3]; vec3 B=uL[i*3+1].rgb,l=A.xyz-uCam; float b=dot(l,d),h=sqrt(max(dot(l,l)-b*b,0.)+.06),g=(atan((D-b)/h)+atan(b/h))/h; if(A.w>0.){ vec3 e=d*clamp(b,0.,D)-l; float c=dot(e,uL[i*3+2].xyz)/(length(e)+1e-3); g*=smoothstep(A.w-.05,1.,c)*1.6+.05; } s+=B*max(g-.02,0.); }
  // Komorebi golden-hour forward sun-scattering through streets and forest air (MIT, sky.js).
  float sunLow=smoothstep(.58,.08,uSun.y)*smoothstep(-.05,.04,uSun.y)*(1.-uNight)*(1.-uRain*.85);
  float sunDot=max(dot(d,uSun),0.);
  vec3 komo=uSunCol*(pow(sunDot,6.)*.085+pow(sunDot,32.)*.19)*sunLow*smoothstep(10.,145.,max(D-150.*uStreetLight,0.))*smoothstep(-.18,.28,d.y);
  float nrAir=uNight*uWet;
  s*=uDens*mix(.72,.38,nrAir)*mix(1.,smoothstep(2.5,14.,D)*.85+.15,nrAir); o=vec4(min(mix(vec3(lum(s)),s,mix(.55,.68,nrAir))*mix(vec3(.92,.97,1.12),vec3(.78,.92,1.24),nrAir)+komo,vec3(6.)),1.);   // crisp night-rain mist without milky washout
  if(uSteps<1) return; float mu=dot(d,uSun),ph=.045+.055*pow(1.6-1.2*mu,-1.5)*2.6,T=1.; vec3 a=vec3(0.); float jt=fract(52.9829189*fract(dot(gl_FragCoord.xy,vec2(.06711056,.00583715)))+uJt);
  if(uSunCol.g>.25 && uStreetLight<1.){ float far=min(max(D-150.*uStreetLight,0.),85.),was=0.,sum=0.; for(int i=0;i<uSteps;i++){ float t=far*pow((float(i)+jt)/float(uSteps),1.7),e=far*pow(float(i+1)/float(uSteps),1.7); vec3 p=uCam+d*t; sum+=sunAt(p)*(e-was)*exp(-max(p.y-uCam.y,0.)*.035); was=e; } a+=uSunCol*(sum*ph*.0034*(1.+5.*uFog.w)*(1.-uStreetLight)); }
  if(uDn>0){ float t0=1e9,t1=0.; for(int i=0;i<uDn;i++){ vec3 l=uDust[i*2].xyz-uCam; float b=dot(l,d),h=uDust[i*2].w*uDust[i*2].w-dot(l,l)+b*b; if(h>0.){ h=sqrt(h); if(b+h>0.){ t0=min(t0,max(b-h,0.)); t1=max(t1,b+h); } } } t1=min(t1,D);
    if(t1>t0){ float dt=(t1-t0)/float(uSteps); vec3 am=vec3(lum(uPal[8].rgb))*.46+uPal[17].rgb*lampGlow(uCam+d*(t0+t1)*.5); for(int i=0;i<uSteps;i++){ vec3 p=uCam+d*(t0+dt*(float(i)+jt)); float k=dustAt(p); if(k<.002) continue; float x=exp(-k*dt); a+=T*(1.-x)*vec3(.40,.335,.275)*(am+uSunCol*sunAt(p)*(.16+ph*.7)*mix(.45,1.,T)); T*=x; } } }
  o=vec4(min(o.rgb*T+a,vec3(8.)),T); }
)GLSL";
static const char *FS_AIRMIX = R"GLSL(
in vec2 q; out vec4 o; uniform sampler2D uTex; void main(){ o=texture(uTex,q); }
)GLSL";
static const char *FS_COPY = R"GLSL(
in vec2 q; out vec4 o; uniform sampler2D uTex; void main(){ o=vec4(texture(uTex,q).rgb,0.); }
)GLSL";
// The eye's own exposure: brightness of the picture, weighted to its middle and the ground, smoothed over time in a single pixel. uRate 1 takes the new value
// at once.
static const char *FS_METER = R"GLSL(
in vec2 q; out vec4 o; uniform sampler2D uTex,uZ; uniform float uRate; void main(){ float s=0.,w=0.; for(int y=0;y<11;y++)for(int x=0;x<17;x++){ vec2 u=(vec2(x,y)+.5)/vec2(17.,11.),c=u-vec2(.5,.42); float k=exp(-dot(c,c)*5.)*(texture(uZ,u).r>3000.?.25:1.); s+=k*log2(clamp(lum(textureLod(uTex,u,0.).rgb)*uExp,.006,2.5)); w+=k; }
  float want=exp2(clamp((log2(mix(.215,.046,uNight))-s/w)*mix(.42,.30,uNight),-.55,mix(.55,.40,uNight))); if(!(want>.05&&want<20.)) want=1.; float m=s/w; if(!(abs(m)<50.)) m=0.; o=vec4(want,m,0.,clamp(uRate,0.,1.)); }
)GLSL";
static const char *FS_AO = R"GLSL(
in vec2 q; out vec4 o; uniform sampler2D uZ,uTex; uniform mat4 uP; uniform vec3 uSunV,uBody,uUpV,uBlastV; uniform float uTouch,uNear,uBlastPower;
vec3 pos(vec2 u){ u=floor(u*uRes); float z=texture(uZ,(u+.5)/uRes).r; if(z<HELD) z=.02/max(1.-(1.-uNear/z)/(1.-uNear/HELD),.005);      // hand and weapon back out of the squeezed depth (heldBlur), else every facet shades itself
  u=(u+.25)/uRes; return vec3((u*2.-1.)*z/vec2(uP[0][0],uP[1][1]),-z); }      // rebuilt where the depth was taken, else flat ground shades itself in bands
void main(){ vec3 p=pos(q); if(-p.z>=110.){ o=vec4(1.,min(-p.z/120.,1.),0.,1.); return; } vec2 e=1./uRes; vec3 a=pos(q+vec2(e.x,0))-p,b=p-pos(q-vec2(e.x,0)),c=pos(q+vec2(0,e.y))-p,d=p-pos(q-vec2(0,e.y)); vec3 dx=abs(a.z)<abs(b.z)?a:b,dy=abs(c.z)<abs(d.z)?c:d; vec3 n=normalize(cross(dx,dy));
  bool own=texture(uZ,q).r<HELD; float R1=own?.035:.24, R2=own?.10:.90, occ1=0., occ2=0.; vec2 g=mod(gl_FragCoord.xy,4.); float ph=(g.x+g.y*4.)*.3927+mod(g.x*7.+g.y*3.,5.);
  float sr1=min(R1*uP[1][1]*.5/max(-p.z,own?.1:.25),.09), sr2=min(R2*uP[1][1]*.5/max(-p.z,own?.1:.3),.17);
  vec3 bd=p-uBody; float bh=dot(bd,uUpV);
  bool skin_=uBody.z<0.&&abs(bh)<1.05&&length(bd-uUpV*bh)<.76;
  // Only skin can still use the small radius once its distance weight reaches zero.
  if(-p.z<24. || skin_) for(int i=0;i<6;i++){ float t=(float(i)+.5)/6.; float an=ph+float(i)*2.39996; vec2 u=q+vec2(cos(an)*uRes.y/uRes.x,sin(an))*sr1*sqrt(t); vec3 v=pos(u)-p; float l=length(v); occ1+=max(dot(n,v)/(l+1e-4)-.045,0.)*smoothstep(R1*1.6,R1*.12,l); }
  for(int i=0;i<10;i++){ float t=(float(i)+.5)/10.; float an=ph+1.1+float(i)*2.39996; vec2 u=q+vec2(cos(an)*uRes.y/uRes.x,sin(an))*sr2*sqrt(t); vec3 v=pos(u)-p; float l=length(v); occ2+=max(dot(n,v)/(l+1e-4)-.08,0.)*smoothstep(R2*1.6,R2*.2,l); }
  float ao1=clamp(1.-occ1/6.*2.5,0.,1.), ao2=clamp(1.-occ2/10.*2.1,0.,1.);
  float ao=min(ao2,mix(1.,ao1,smoothstep(24.,6.,-p.z)*.92)),hid=0.;
  // The baked skin map cannot see the other leg, arm or floor. Keep the
  // broad dynamic occlusion, reducing only the noisy sub-facet scale.
  if(skin_){
    float above=smoothstep(.42,.75,bh);
    float local_=min(ao2,mix(1.,ao1,.68));
    ao=mix(1.,local_,mix(.78,.28,above));
  }
  // Where things touch the ground: a short walk towards the sun through the depth of the picture finds what the shadow maps are too coarse for.
  if(uTouch>.5&&dot(n,uSunV)>.05&&!own&&(!skin_||bh<.45)&&-p.z<45.){ float reach=.22+.018*-p.z,jt=h21(gl_FragCoord.xy); vec3 a0=p+n*(.004-.0015*p.z); for(int i=0;i<10;i++){ float t=reach*(float(i)+jt+.2)/10.; vec3 w=a0+uSunV*t; vec2 u=vec2(uP[0][0]*w.x,uP[1][1]*w.y)/-w.z*.5+.5; if(min(u.x,u.y)<0.||max(u.x,u.y)>1.) break; float d=-w.z-texture(uZ,u).r; if(d>.006-.002*p.z&&d<.10+reach*.5&&texture(uZ,u).r>HELD){ hid=1.-t/reach*.6; break; } } hid*=smoothstep(45.,30.,-p.z)*(skin_?.55:1.); }
  // Point-light contact shadow. Only march inside the flash pool, using
  // resolved scene depth. No extra light map or full-resolution pass.
  if(uBlastPower>0. && !own && -p.z<38.){
    vec3 ray_=uBlastV-p;
    float span_=length(ray_);
    if(span_>.25 && span_<17. && dot(n,ray_)>.025*span_){
      vec3 step_=ray_*(min(3.2/span_,.92)/7.);
      vec3 w_=p+n*(.024-.001*p.z);
      for(int i=0;i<7;i++){
        w_+=step_;
        if(w_.z>-.2) break;
        vec2 st_=vec2(uP[0][0]*w_.x,uP[1][1]*w_.y)/-w_.z*.5+.5;
        if(min(st_.x,st_.y)<0.||max(st_.x,st_.y)>1.) break;
        float z_=textureLod(uZ,st_,0.).r;
        float gap_=-w_.z-z_;
        if(z_>HELD && gap_>.038 && gap_<.62){
          hid=max(hid,uBlastPower*(1.-smoothstep(6.,17.,span_)));
          break;
        }
      }
    }
  }
  // The ten-step street probe spans 24 cm. On skin it draws facets
  // under the jaw and counts eye sockets a second time. The short range
  // is already represented by the 19 mm bake, even when off screen.
  if(!own && -p.z<16.) {
    float surface=clamp(-textureLod(uTex,q,0.).a,0.,1.)*(1.-smoothstep(10.,16.,-p.z));
    ao=mix(ao,1.,.73*surface);
    hid*=1.-surface;
  }
  o=vec4(mix(ao,1.,smoothstep(50.,110.,-p.z)),-p.z/120.,hid,1.); }
)GLSL";
// How far each point of the picture has moved since the last one, half size, in shares of the screen: first by the camera alone, then once more inside the box of
// every vehicle that drives (Mover). Hands and weapon travel with the eye.
#define HELD_Z "const float HELD=.1685;\n"  // viewmodel.h puts them into the first few hundredths of the depth
static const char *FS_VEL = R"GLSL(
in vec2 q; out vec4 o; uniform sampler2D uZ; uniform vec3 uRight,uUp,uFwd,uHalf,uMid; uniform mat4 uPrev,uInv,uWas; uniform vec2 uJit; uniform float uBox;
void main(){ float z=texelFetch(uZ,ivec2(gl_FragCoord.xy),0).r; vec2 s=gl_FragCoord.xy/uRes-uJit; if(z<HELD){ if(uBox>.5) discard; o=vec4(0.); return; }
  vec3 p=uCam+(uFwd+uRight*(s.x*2.-1.)+uUp*(s.y*2.-1.))*min(z,5000.); if(uBox>.5){ vec3 l=(uInv*vec4(p,1.)).xyz; if(any(greaterThan(abs(l-uMid),uHalf))) discard; p=(uWas*vec4(l,1.)).xyz; }
  vec4 h=uPrev*vec4(p,1.); o=vec4(h.w>.05?s-(h.xy/h.w*.5+.5):vec2(0.),0.,1.); }
)GLSL";
// Where the puddle mirror is looked at: first the whole picture is closed (nearest depth), then a disc a little larger than each puddle opens it again.
static const char *VS_HOLES = R"GLSL(
uniform mat4 uVP; out vec2 q;
void main(){ int v=gl_VertexID; q=vec2(0.); if(v<3){ gl_Position=vec4(vec2(float((v<<1)&2),float(v&2))*2.-1.,-1.,1.); return; } v-=3;
  vec4 P=uPud[v/72]; int c=v%3; bool pool=P.z<.1; float r=pool?3.6:P.z*1.6+.3,y=pool?.42:abs(P.y)<6.?0.:.14,a=float((v%72)/3+(c==2?1:0))*.2617994; vec2 d=c==0?vec2(0.):vec2(cos(a),sin(a));
  vec4 m=uVP*vec4(P.x,y,P.y,1.),h=uVP*vec4(P.x+d.x*r,y,P.y+d.y*r*(pool?1.:P.w),1.); if(c>0&&m.w>.2&&h.w>.2){ vec2 o=h.xy/h.w-m.xy/m.w; h.xy+=o*inversesqrt(dot(o,o)+1e-8)*.06*h.w; } h.z=h.w*.999999; gl_Position=h; }
)GLSL";
static const char *VS_BOX = R"GLSL(
uniform mat4 uVP; uniform vec3 uHalf,uMid; out vec2 q;
void main(){ const int K[36]=int[36](0,1,3,0,3,2,4,6,7,4,7,5,0,4,5,0,5,1,2,3,7,2,7,6,0,2,6,0,6,4,1,5,7,1,7,3); int k=K[gl_VertexID]; q=vec2(0.); gl_Position=uVP*vec4(uMid+uHalf*(vec3(float(k&1),float((k>>1)&1),float(k>>2))*2.-1.),1.); }
)GLSL";
// Every picture is taken a fraction of a pixel beside the last and laid over what the earlier ones showed, moved along with it. Leaves, wires and glitter hold
// still. What the past shows and the present cannot (outside the spread of the neighbours) is cut off, so nothing leaves a ghost.
static const char *FS_TAA = R"GLSL(
in vec2 q; out vec4 o; uniform sampler2D uTex,uZ,uHist,uVel,uAO; uniform float uKeep,uFresh;
vec3 squash(vec3 c){ return c/(1.+lum(c)*uExp); } vec3 swell(vec3 c){ return c/max(1.-lum(c)*uExp,.02); }
vec3 old(vec2 u){ vec2 p=u*uRes,c=floor(p-.5)+.5,f=p-c,a=f*(-.5+f*(1.-.5*f)),b=1.+f*f*(-2.5+1.5*f),d=f*(.5+f*(2.-1.5*f)),g=f*f*(-.5+.5*f),m=b+d,x=(c+d/m)/uRes; vec2 l=(c-1.)/uRes,h=(c+2.)/uRes;
  vec4 s=vec4(textureLod(uHist,vec2(x.x,l.y),0.).rgb,1.)*(m.x*a.y)+vec4(textureLod(uHist,vec2(l.x,x.y),0.).rgb,1.)*(a.x*m.y)+vec4(textureLod(uHist,x,0.).rgb,1.)*(m.x*m.y)+vec4(textureLod(uHist,vec2(h.x,x.y),0.).rgb,1.)*(g.x*m.y)+vec4(textureLod(uHist,vec2(x.x,h.y),0.).rgb,1.)*(m.x*g.y); return max(s.rgb/s.a,0.); }
void main(){ ivec2 px=ivec2(gl_FragCoord.xy),top=textureSize(uTex,0)-1,ht=textureSize(uZ,0)-1,hp=px/2,b=hp; float zn=1e9;
#ifdef QUAD_DEPTH
  // Each 2x2 quad shares one half-resolution depth neighbourhood. Split
  // the eight neighbours across the lanes, then compare the centre.
  // Choose the first in scan order on equal depths, as in the scalar path.
  int lane=(px.x&1)+2*(px.y&1);
  ivec2 off=ivec2(lane%3-1,lane/3-1);
  float nearA=texelFetch(uZ,clamp(hp+off,ivec2(0),ht),0).r;
  float nearB=texelFetch(uZ,clamp(hp-off,ivec2(0),ht),0).r;
  float midZ=texelFetch(uZ,clamp(hp,ivec2(0),ht),0).r;
  zn=quad_min(min(nearA,min(nearB,midZ)));
  int win=quad_min(nearA==zn?lane:midZ==zn?4:nearB==zn?8-lane:9);
  b=clamp(hp+ivec2(win%3-1,win/3-1),ivec2(0),ht);
#else
  for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++){ ivec2 k=clamp(hp+ivec2(x,y),ivec2(0),ht); float z=texelFetch(uZ,k,0).r; if(z<zn){ zn=z; b=k; } }
#endif
  vec3 occ=texture(uAO,q).rgb,c=vec3(0.),m1=vec3(0.),m2=vec3(0.);
  for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++){ vec3 t=max(texelFetch(uTex,clamp(px+ivec2(x,y),ivec2(0),top),0).rgb,0.); t=squash(shade(t,occ)); if(x==0&&y==0) c=t; m1+=t; m2+=t*t; }
  m1/=9.; vec3 sd=sqrt(max(m2/9.-m1*m1,0.)); vec2 v=texelFetch(uVel,b,0).rg,u=q-v; bool held=zn<HELD; float a=held?.30:mix(.09,.22,clamp(length(v*uRes)*.04,0.,1.));
  a+=uFresh*smoothstep(.6,5.,length(v*uRes))*(1.-a);
  if(min(u.x,u.y)<0.||max(u.x,u.y)>1.||uKeep<.5){ o=vec4(swell(c),1.); return; }
  vec3 h=squash(old(u)),d=h-m1,k=abs(d)/max(sd*(held?1.:1.25),1e-4); float far=max(k.x,max(k.y,k.z)); if(far>1.) h=m1+d/far; o=vec4(swell(mix(h,c,a)),1.); if(!(o.r+o.g+o.b<1e6)) o=vec4(swell(c),1.); }
)GLSL";
// The shutter stays open for part of the time between two pictures: what moves smears along its own path, in front of what stands behind it.
static const char *FS_SMEAR = R"GLSL(
in vec2 q; out vec4 o; uniform sampler2D uTex,uZ,uVel; uniform float uShutter,uSubjectBlur;
uniform vec3 uSubjectLo,uSubjectHi; uniform vec2 uFilm;
uniform float uImpactBlur; uniform mat4 uImpactLocal; uniform vec3 uImpactHalf;
void main(){ vec3 c0=textureLod(uTex,q,0.).rgb; float z0=texture(uZ,q).r; o=vec4(c0,1.); if(z0<HELD) return; vec2 mine=texture(uVel,q).rg,v=mine; for(int i=0;i<8;i++){ float a=float(i)*.7854; vec2 t=texture(uVel,q+vec2(cos(a),sin(a))*(i%2==0?18.:9.)/uRes).rg; if(dot(t,t)>dot(v,v)*1.2) v=t; }
  v*=uShutter; float L=length(v*uRes),cap=uRes.x*.022; if(L<.75) return; v*=min(1.,cap/L);
  // Apply after neighbour dilation AND the speed cap. Keep the true
  // velocity for temporal reprojection and the original sample weights.
  float full=length(v);
  if(uSubjectBlur<1.){
    vec3 pos_=vec3((q*2.-1.)*uFilm,1.)*z0;
    vec3 outside_=max(uSubjectLo-pos_,pos_-uSubjectHi);
    float dist_=max(max(outside_.x,outside_.y),outside_.z);
    float scale_=mix(uSubjectBlur,1.,smoothstep(0.,.09,dist_));
    if(uImpactBlur<1.){
      vec3 local_=(uImpactLocal*vec4(pos_.xy,-pos_.z,1.)).xyz;
      vec3 edge_=abs(local_)-uImpactHalf;
      scale_=min(scale_,mix(uImpactBlur,1.,smoothstep(0.,.09,max(max(edge_.x,edge_.y),edge_.z))));
    }
    v*=scale_;
  }
  float me=clamp(length(mine*uShutter)/full,0.,1.),w=1./(1.+7.*me),j=h21(gl_FragCoord.xy)-.5; vec3 s=c0*w;
  for(int i=0;i<10;i++){ vec2 u=q+v*((float(i)+.5+j)/10.-.5); float z=texture(uZ,u).r; if(z<HELD||min(u.x,u.y)<0.||max(u.x,u.y)>1.) continue; float k=z<z0-.03*z0?clamp(length(texture(uVel,u).rg*uShutter)/full,0.,1.):me; s+=min(textureLod(uTex,u,0.).rgb,vec3(24.))*k; w+=k; } o=vec4(s/w,1.); }
)GLSL";
static const char *FS_BLUR = R"GLSL(
in vec2 q; out vec4 o; uniform sampler2D uTex,uZ; uniform vec3 uSunS;
float rays(vec2 u){ vec2 d=uSunS.xy-u; float g=0.,jt=h21(gl_FragCoord.xy); for(int i=0;i<16;i++){ vec2 v=u+d*(float(i)+jt)/16.*.85; if(v.x<0.||v.y<0.||v.x>=1.||v.y>=1.) break; g+=step(3000.,texture(uZ,v).r)*(1.-float(i)/21.); } vec2 a=d*vec2(uRes.x/uRes.y,1.); return g/16.*exp(-dot(a,a)*2.2); }      // open sky between this pixel and the sun
void main(){ vec2 e=1./uRes; float z=texture(uTex,q).g,s=0.,sh=0.,w=1e-4; for(int y=-2;y<2;y++)for(int x=-2;x<2;x++){ vec3 t=texture(uTex,q+(vec2(x,y)+.5)*e).rgb; float k=.02+max(0.,1.-abs(t.g-z)/(.0025+z*.038)); s+=t.r*k; sh+=t.b*k; w+=k; } o=vec4(s/w,uSunS.z>0.?rays(q):0.,sh/w,1.); }
)GLSL";
static const char *FS_DOWN = R"GLSL(
in vec2 q; out vec4 o; uniform sampler2D uTex; uniform float uFirst; void main(){ vec2 e=1./vec2(textureSize(uTex,0)); vec3 c=vec3(0); float w=0.; for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++){ vec3 t=min(textureLod(uTex,q+vec2(x,y)*e*mix(1.5,1.9,uFirst),0.).rgb,vec3(40.)); float k=uFirst>.5?1./(1.+max(t.r,max(t.g,t.b))):1.; c+=t*k; w+=k; } c/=w; if(uFirst>.5){ float l=max(c.r,max(c.g,c.b))*uExp/.94; c*=smoothstep(1.5,3.6,l); } o=vec4(c,1.); }
)GLSL";
static const char *FS_UP = R"GLSL(
in vec2 q; out vec4 o; uniform sampler2D uTex; void main(){ vec2 e=1./vec2(textureSize(uTex,0)); vec3 c=texture(uTex,q).rgb*4.; c+=(texture(uTex,q+vec2(e.x,0)).rgb+texture(uTex,q-vec2(e.x,0)).rgb+texture(uTex,q+vec2(0,e.y)).rgb+texture(uTex,q-vec2(0,e.y)).rgb)*2.; c+=texture(uTex,q+e).rgb+texture(uTex,q-e).rgb+texture(uTex,q+vec2(e.x,-e.y)).rgb+texture(uTex,q+vec2(-e.x,e.y)).rgb; o=vec4(c/16.,1.); }
)GLSL";
static const char *FS_POST = R"GLSL(
in vec2 q; out vec4 o; uniform sampler2D uTex,uBloom,uAO,uZ,uMeter,uPeripheral; uniform float uPupil;
#ifdef DEPTH_ZERO
uniform sampler2D uDepth;
#else
uniform sampler2DMS uDepth;
#endif
uniform vec4 uHeat[2];
 uniform vec3 uSunS; uniform float uVhs,uBodyLens,uDof,uFocus,uFade,uSat,uNear,uFar;
float lin(vec2 u){
#ifdef DEPTH_ZERO
ivec2 sz=textureSize(uDepth,0);
#else
ivec2 sz=textureSize(uDepth);
#endif
 float z=texelFetch(uDepth,clamp(ivec2(u*vec2(sz)),ivec2(0),sz-1),0).r*2.-1.; return 2.*uNear*uFar/(uFar+uNear-z*(uFar-uNear)); }
uniform float uHeld; // how far he looks over the sights
// Inverse of Viewmodel::draw. Mapping clip z to .04*z-.955*w stores
// depth in [.0025,.0425]. The old approximation put the sights at 10 cm.
float heldBlur(float z){
  if(z>=.1685) return 0.;
  float depth=(1.-uNear/z)/(1.-uNear/uFar);
  float nearFraction=1.-clamp((depth-.0025)*25.,0.,1.)*.995;
  return uHeld*smoothstep(.020/.34,.020/.105,nearFraction);
}
uniform float uUnder; uniform vec3 uSkew; uniform float uPunch,uDone;  // 0: apply AO, 1: sharpen TAA, 2: MetalFX handles edges
// Fractional supersampling. Each pair of bilinear taps covers the
// overlapping source texels on one axis. At a 2:1 pixel-centred resolve,
// the hardware bilinear tap alone already averages the four samples.
vec3 sceneArea(vec2 u,vec2 size_,vec2 span_){
  vec2 p_=u*size_, f_=fract(p_), mid_=floor(p_)+.5;
  vec2 lo_=(mid_-2.*max(.5*span_-f_,vec2(0.))/span_)/size_;
  vec2 hi_=(mid_+2.*max(.5*span_+f_-1.,vec2(0.))/span_)/size_;
  return .25*(textureLod(uTex,lo_,0.).rgb+textureLod(uTex,hi_,0.).rgb+
              textureLod(uTex,vec2(lo_.x,hi_.y),0.).rgb+textureLod(uTex,vec2(hi_.x,lo_.y),0.).rgb);
}
vec3 scene(vec2 u){
  vec2 size_=vec2(textureSize(uTex,0)), span_=size_/uRes;
  bool area_=span_.x>1.001 && (span_.x<1.999 || span_.y<1.999 || uBodyLens>.001 || uVhs>.01 || uDof>.01 || uUnder<1.);
  vec3 c=area_?sceneArea(u,size_,clamp(span_,1.,2.)):textureLod(uTex,u,0.).rgb;
  if(uDone<.5) return shade(c,texture(uAO,u).rgb);
  if(uDone>1.5) return c; // avoid double sharpening and four taps per pixel
  vec2 e=.8/vec2(textureSize(uTex,0)); vec3 a=textureLod(uTex,u+vec2(e.x,0.),0.).rgb,b=textureLod(uTex,u-vec2(e.x,0.),0.).rgb,d=textureLod(uTex,u+vec2(0.,e.y),0.).rgb,f=textureLod(uTex,u-vec2(0.,e.y),0.).rgb; float l=lum(c),A=lum(a),B=lum(b),D=lum(d),F=lum(f); return c*clamp(l+(l-(A+B+D+F)*.25)*(.85-.34*uStreetLight),min(l,min(min(A,B),min(D,F))),max(l,max(max(A,B),max(D,F))))/max(l,1e-5); }
// Film: bright colours give way to white instead of turning into flat neon, as they do on a camera (AgX, after Troy Sobotka; the curve is Benjamin Wrensch's fit).
vec3 film(vec3 c){ c=mat3(.842479062,.0423282423,.0423756549,.0784336,.878468636,.0784336,.0792237451,.0791661275,.879142974)*max(c,1e-6); c=clamp((log2(c)+12.47393)/16.5,0.,1.); vec3 a=c*c,b=a*a; c=15.5*b*a-40.14*b*c+31.96*b-6.868*a*c+.4298*a+.1191*c-.00232;
  c=pow(max(c,0.),vec3(uPunch)); c=max(mix(vec3(dot(c,vec3(.2126,.7152,.0722))),c,mix(1.10,1.02,uNight)),0.); return pow(clamp(mat3(1.196879005,-.0528968518,-.0529716355,-.0980208811,1.15190313,-.0980434501,-.0990297441,-.0989611768,1.151073673)*c,0.,1.),vec3(2.2)); }
void main(){
#ifdef VIEW
  o=vec4(pow(clamp(VIEW==6?vec3(texture(uAO,q).r):textureLod(uTex,q,0.).rgb*(VIEW==3?.125:1.),0.,1.),vec3(1./2.2)),1.); return;
#endif
  vec2 u=q; float t=uTime;
  // Only sample depth inside the two closest projected plumes. A nearer
  // shoulder or weapon clips the refracted background.
  if(uHeat[0].w>0.){
    for(int i=0;i<2;i++){
      vec4 h_=uHeat[i];
      if(h_.w<=0.) break;
      vec2 rel_=(q-h_.xy)*vec2(uRes.x/uRes.y,.72)*h_.w;
      float radius_=dot(rel_,rel_);
      if(radius_<1. && lin(q)>h_.z-.3){
        vec2 drift_=rel_*vec2(.24,.17)-vec2(.03,.54)*t;
        vec2 ripple_=textureLod(uNoise,vec3(drift_,0.),1.).rg-.5;
        u+=ripple_*(1.-radius_)*vec2(3.6,2.1)/uRes;
      }
    }
  }
  float edgeLens=0.;
  if(uBodyLens>.001){
    vec2 off=q-.5;
    float aspect=uRes.x/uRes.y;
    vec2 radial=off*vec2(aspect,1.);
    edgeLens=clamp(4.*dot(radial,radial)/(1.+aspect*aspect),0.,1.);
    u=.5+off*(1.-.175*uBodyLens*(1.-edgeLens));
  }
  if(uVhs>.01){ vec2 c=u-.5; float r2=dot(c*vec2(uRes.x/uRes.y,1.),c*vec2(uRes.x/uRes.y,1.)); u=.5+c*(1.-.15*uVhs+.13*uVhs*r2); float ln=floor(u.y*240.); u.x+=(h21(vec2(ln,floor(t*30.)))-.5)*.0012*uVhs; float tr=smoothstep(.03,.0,abs(fract(u.y*.4+t*.09)-.5)); u.x+=tr*(h21(vec2(ln,floor(t*24.)))-.35)*.0035*uVhs; }
  vec3 c;
  // Outside the eyepiece only light and colour should be legible.
  vec2 field=(q-.5)*vec2(uRes.x/uRes.y,1.);
  bool peripheral=uPupil>0. && 4.*dot(field,field)>uPupil*uPupil;
  if(peripheral){
    vec2 h=.85/vec2(textureSize(uPeripheral,0)), g=.5+(q-.5)*.84;
    c=textureLod(uPeripheral,g,0.).rgb*2.;
    c+=textureLod(uPeripheral,g+h,0.).rgb+textureLod(uPeripheral,g-h,0.).rgb;
    h.x=-h.x;
    c+=textureLod(uPeripheral,g+h,0.).rgb+textureLod(uPeripheral,g-h,0.).rgb;
    c*=.064;
  } else if(uDof>.01){ float z=lin(u),coc=clamp((z-uFocus)/z*uDof,-1.,1.); float mr=.012; vec3 s=vec3(0); float w=0.; float ph=h21(gl_FragCoord.xy)*6.28; for(int i=0;i<36;i++){ float r=sqrt((float(i)+.5)/36.),a=float(i)*2.39996+ph; vec2 v=u+vec2(cos(a)*uRes.y/uRes.x,sin(a))*r*mr; float zz=texture(uZ,v).r; float cc=clamp((zz-uFocus)/zz*uDof,-1.,1.); if(zz>z+.3) cc=min(abs(cc),abs(coc)); float k=smoothstep(r-.15,r+.15,abs(cc))+.004; s+=min(scene(v),vec3(12.))*k; w+=k; } c=s/w; c=mix(scene(u),c,smoothstep(.02,.10,max(abs(coc),.0)+.02)); }
  else c=scene(u);
  if(uPal[12].w>0. && lin(u)>16.){o=vec4(.815,.795,.77,1.);return;}
#define HELDC(u_) (textureLod(uZ,u_,0.).r)
  if(uHeld>.01&&abs(u.x-.5)<.42&&(u.y<.62||(abs(u.x-.5)<.12&&u.y<.68))){      // over the sights the eye is on the far end: the near end of the weapon goes soft (Bodycam)
    float ph=h21(gl_FragCoord.xy)*6.28,own=0.; vec3 s=c; vec2 e1=1.5/uRes.xy; for(int i=0;i<5;i++) own=max(own,heldBlur(HELDC(u+e1*(i==0?vec2(0.):i==1?vec2(1.,0.):i==2?vec2(-1.,0.):i==3?vec2(0.,1.):vec2(0.,-1.)))));      // the last pixel of an edge has its colour from the weapon and its depth from behind it

    if(own>.001){ for(int i=0;i<16;i++){ float r=sqrt((float(i)+.5)/16.),a=float(i)*2.39996+ph; vec2 v=u+vec2(cos(a)*uRes.y/uRes.x,sin(a))*r*.0055; float zz=HELDC(v),k=smoothstep(r-.2,r+.1,zz<.1685?heldBlur(zz):own)*step(.01,max(own,heldBlur(zz))); s+=k>.003?mix(c,min(scene(v),vec3(12.)),k):c; }
    c=s/17.; } }
  if(uUnder<1.){      // under water, or half in it: every pixel looks from its own side of the surface
    float s=uUnder+(uSkew.z+uSkew.x*(u.y*2.-1.)+uSkew.y*(u.x*2.-1.))*.14,k=smoothstep(.012,-.012,s);
    if(k>0.){ vec2 wob=vec2(sin(u.y*17.+t*2.1),cos(u.x*13.+t*1.7))*.0022; vec3 b=scene(u+wob); float z=min(lin(u+wob),400.),day=exp(min(uUnder,0.)*.10); vec3 deep=vec3(.045,.150,.155)*(uPal[8].rgb*.42+uSunCol*.14*max(uSun.y,.05))*day;
      vec3 w=mix(deep,b*mix(vec3(1.),vec3(.50,.88,.90),min(z*.12,1.)),exp(-z*.070)); c=mix(c,w,k); } c*=1.-.35*exp(-abs(s)*70.); }
  if(uVhs>.01){ vec2 e=vec2(.0015*uVhs,0.); c.r=mix(c.r,scene(u+e).r,.8); c.b=mix(c.b,scene(u-e).b,.8); }
  vec3 bl=peripheral?vec3(0.):texture(uBloom,u).rgb;
  c+=bl*.065*(1.+.7*uVhs)*mix(1.,1.5,uNight);
  // RallyBench warm photographic halation (MIT, docs/film.md & picture.wgsl): bright headlights, brake lamps & neon bleed softly in red-orange.
  float halo=max(lum(bl)-.42,0.);
  c+=vec3(1.,.28,.04)*(halo*mix(.026,.056,uNight)*(1.-uVhs));
  c+=min(uSunCol*vec3(.35,.34,.31),vec3(1.))*texture(uAO,u).g*.24*uSunS.z;
  vec3 exposed=c*uExp*texelFetch(uMeter,ivec2(0),0).r*(1.+.16*uVhs);
  if(uPal[12].w>0.) exposed=c;
  // Slightly cooler shaded streets and warm sunlit highlights. Preserve neutral HUD whites.
  float skyMix=(1.-uNight)*(1.-uVhs);
  float daylight=smoothstep(.12,1.05,lum(exposed));
  exposed*=mix(vec3(1.),mix(vec3(.935,.99,1.075),vec3(1.,1.,1.012),daylight),skyMix);
  exposed*=mix(vec3(1.),lum(uSunCol)/max(uSunCol,vec3(.02)),.34*daylight*skyMix);      // the camera has settled on the light: what the sun hits is nearly white, only its warmth is left
  exposed*=mix(vec3(1.),mix(vec3(.965,.985,1.025),vec3(.973,.963,.952),daylight),uStreetLight*skyMix);
  c=film(exposed*mix(1.80,1.9,uNight));
  if(uBodyLens>.001){
    // Share the highlight compression across RGB to preserve the hue of bright signs.
    float peak=max(exposed.r,max(exposed.g,exposed.b));
    vec3 sharedRGB=exposed*(max(c.r,max(c.g,c.b))/max(peak,.0001));
    c=mix(c,sharedRGB,.38*uBodyLens*smoothstep(.55,2.4,peak));
  }
  c=pow(c,vec3(1./2.2));
  float l=dot(c,vec3(.299,.587,.114)); float vivid=max(c.r,max(c.g,c.b))-min(c.r,min(c.g,c.b)); c=mix(vec3(l),c,(mix(mix(.78,1.18,smoothstep(.12,.42,uSun.y)),.95,uNight)-mix(.24,mix(.12,.04,uWet),uNight)*smoothstep(.10,.70,vivid))*uSat*mix(1.,mix(.70,.74,uWet)+mix(.30,.26,uWet)*smoothstep(.02,.32,l),uNight)); c=mix(c,c*c*(3.-2.*c),mix(.46*smoothstep(.10,.50,l),mix(.44,.52,uWet),uNight)); c+=(1.-uNight)*.35*l*exp(-l*9.); c*=mix(mix(vec3(1.005,1.,.995),mix(vec3(.97,1.,1.05),vec3(.93,.98,1.08),uWet),uNight),vec3(1.012,1.0,.975),smoothstep(.12,.80,l));
  c=clamp(c,0.,1.);
  c+=c*(1.-c)*mix(.78,.25,uStreetLight)*smoothstep(.34,.66,l)*skyMix;      // by day sunlit walls and clouds come close to white, as they do on film, and the shade keeps its drawing
  c=mix(c,c*c*(3.-2.*c),.10*uStreetLight*skyMix);
  vec2 vq=q-.5; c*=1.-dot(vq,vq)*(.38+.34*uVhs-.21*uStreetLight*skyMix);
  if(uVhs>.01){ float ln=.5+.5*sin(q.y*uRes.y*PI*.5); c*=1.-.05*uVhs*ln; c=mix(c,c*vec3(1.03,1.,.95)+vec3(.012,.010,.022),uVhs); c+=(h21(gl_FragCoord.xy+floor(t*30.)*7.)-.5)*.045*uVhs; }
  if(uBodyLens>.001){
    c*=mix(vec3(1.),vec3(.975,.997,1.025),uBodyLens)*(1.-.48*uBodyLens*smoothstep(.23,1.,edgeLens));
  }
  float grain_=(uDone>1.5 || float(textureSize(uTex,0).x)>uRes.x+.5)?.004:.012;
  c+=(h21(gl_FragCoord.xy+fract(t)*91.)-.5)*(grain_*(1.-.72*uStreetLight)+.021*uBodyLens); o=vec4(c*uFade,1.); }
)GLSL";

static const char *VS_UI = R"GLSL(
layout(location=0) in vec2 aP; layout(location=1) in vec2 aUV; layout(location=2) in vec4 aC; uniform vec2 uScr; out vec2 vU; out vec4 vC; void main(){ vU=aUV; vC=aC; gl_Position=vec4(aP.x/uScr.x*2.-1.,1.-aP.y/uScr.y*2.,0.,1.); }
)GLSL";
static const char *FS_UI = R"GLSL(
in vec2 vU; in vec4 vC; out vec4 o; uniform sampler2D uFont; void main(){ float a=vU.x<0.?1.:texture(uFont,vU).r; o=vec4(vC.rgb,vC.a*a); }
)GLSL";

struct Prog {
  GLuint id = 0;
  std::vector<std::pair<std::string, GLint>> loc;
  GLint u(const char *n) {
    for (auto &l : loc)
      if (l.first == n) return l.second;
    GLint g = glGetUniformLocation(id, n);
    loc.push_back({n, g});
    return g;
  }
  void use() { glUseProgram(id); }
  void f(const char *n, float a) { glUniform1f(u(n), a); }
  void i(const char *n, int a) { glUniform1i(u(n), a); }
  void v2(const char *n, float a, float b) { glUniform2f(u(n), a, b); }
  void v3(const char *n, vec3 a) { glUniform3f(u(n), a.x, a.y, a.z); }
  void m(const char *n, const mat4 &a) { glUniformMatrix4fv(u(n), 1, GL_FALSE, a.m); }
};
// Every sampler keeps one texture unit for good, so a pass only binds what changes.
enum Unit { TU_NOISE, TU_ATLAS, TU_REFL, TU_SHADOW, TU_WEAR, TU_LDAT, TU_LIDX, TU_WAVE, TU_WORDS, TU_DEF, TU_A, TU_B, TU_C, TU_D, TU_E, TU_LEAF, TU_METER, TU_PEOPLE, TU_AIR, TU_MAT, TU_FINE, TU_HERO };
static int gShaderTrial = 0;  // 1: shaders are being tried out while the game runs, a mistake is no reason to stop; 2: there was one
static GLuint compileStage(GLenum t, const char *name, const char *src, bool common, const std::string &defs) {
  GLuint s = glCreateShader(t);
  const char *p[4] = {"#version 410 core\n", defs.c_str(), common ? GLSL_COMMON : "", src};
  glShaderSource(s, 4, p, nullptr);
  glCompileShader(s);
  GLint ok;
  glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
  if (!ok) {
    char log[4096];
    glGetShaderInfoLog(s, sizeof log, nullptr, log);
    fprintf(stderr, "shader %s failed:\n%s\n", name, log);
    if (!gShaderTrial) exit(1);
    gShaderTrial = 2;
  }
  return s;
}
#ifdef GAME_TEST
static int gView = 0;  // tests/photo.cpp: 1 the bare colour of every surface, 2 its normal, 3 what shines by itself, 4 half the light from all around, 5 half of all that it sends to the eye, 6 what the corners leave of it
#endif
static Prog makeProg(const char *name, const char *vs, const char *fs, const std::string &defs_ = "", bool vsCommon = false, bool fsCommon = true) {
  std::string defs = defs_;
#ifdef GAME_TEST
  if (gView) defs += "#define VIEW " + std::to_string(gView) + "\n";
#endif
  Prog p;
  p.id = glCreateProgram();
  GLuint a = compileStage(GL_VERTEX_SHADER, name, vs, vsCommon, defs), b = compileStage(GL_FRAGMENT_SHADER, name, fs, fsCommon, defs);
  if (gShaderTrial == 2) return p;
  glAttachShader(p.id, a);
  glAttachShader(p.id, b);
  glLinkProgram(p.id);
  GLint ok;
  glGetProgramiv(p.id, GL_LINK_STATUS, &ok);
  if (!ok) {
    char log[4096];
    glGetProgramInfoLog(p.id, sizeof log, nullptr, log);
    fprintf(stderr, "link %s failed:\n%s\n", name, log);
    exit(1);
  }
  glDeleteShader(a);
  glDeleteShader(b);
  GLuint k = glGetUniformBlockIndex(p.id, "Frame");
  if (k != GL_INVALID_INDEX) glUniformBlockBinding(p.id, k, 0);
  p.use();
  static const std::pair<const char *, int> un[] = {{"uNoise", TU_NOISE}, {"uAtlas", TU_ATLAS}, {"uRefl", TU_REFL}, {"uPeripheral", TU_REFL}, {"uShadow", TU_SHADOW}, {"uWear", TU_WEAR},
                                                    {"uLDat", TU_LDAT},   {"uLIdx", TU_LIDX},   {"uWave", TU_WAVE}, {"uWords", TU_WORDS},   {"uDef", TU_DEF},
                                                    {"uLeaf", TU_LEAF},   {"uPeople", TU_PEOPLE},   {"uAirL", TU_AIR},   {"uMat", TU_MAT},   {"uFine", TU_FINE},   {"uHero", TU_HERO},   {"uMeter", TU_METER}, {"uTex", TU_A},     {"uZ", TU_B},           {"uDepth", TU_C},
                                                    {"uCity", TU_D}, {"uHist", TU_D}, {"uVel", TU_C}, {"uBloom", TU_D},     {"uSsr", TU_D},       {"uAO", TU_E},      {"uRoof", TU_E},        {"uFont", TU_A}};
  for (auto &q : un) {
    GLint l = glGetUniformLocation(p.id, q.first);
    if (l >= 0) glUniform1i(l, q.second);
  }
  return p;
}

// Side planes of a view volume; meshes are skipped chunk by chunk when they fall outside.
struct Cull {
  vec4 p[5];
  int n;
  Cull(const mat4 &a, bool persp) : n(persp ? 5 : 4) {  // shadow volumes only use the four sides (casters may sit nearer the sun)
    const float *m = a.m;
    for (int i = 0; i < n; i++) {
      int r = i / 2;
      float s = i & 1 ? -1.f : 1.f;
      vec4 q{m[3] + s * m[r], m[7] + s * m[4 + r], m[11] + s * m[8 + r], m[15] + s * m[12 + r]};
      float l = 1 / len(vec3{q.x, q.y, q.z});
      p[i] = {q.x * l, q.y * l, q.z * l, q.w * l};
    }
  }
  bool out(vec3 c, vec3 h) const {
    for (int i = 0; i < n; i++) {
      const vec4 &q = p[i];
      if (q.x * c.x + q.y * c.y + q.z * c.z + q.w < -(fabsf(q.x) * h.x + fabsf(q.y) * h.y + fabsf(q.z) * h.z)) return true;
    }
    return false;
  }
  bool out(vec3 c, float r) const {
    for (int i = 0; i < n; i++) {
      const vec4 &q = p[i];
      if (q.x * c.x + q.y * c.y + q.z * c.z + q.w < -r) return true;
    }
    return false;
  }
};

// What tall walls hide: a small picture of 1 / distance, drawn on the CPU from the big walls nearest the camera. Whatever lies wholly behind it is never sent
// to the GPU.
struct Veil {
  static const int VW = 320, VH = 192, BK = 8;
  std::vector<float> z, lo;
  mat4 M;  // z: per pixel; lo: smallest value of each 8 x 8 block
  void begin(const mat4 &vp) {
    M = vp;
    z.assign(VW * VH, 0.f);
    lo.assign(VW / BK * (VH / BK), 0.f);
  }
  vec4 clip(vec3 p) const {
    const float *m = M.m;
    return {m[0] * p.x + m[4] * p.y + m[8] * p.z + m[12], m[1] * p.x + m[5] * p.y + m[9] * p.z + m[13], 0, m[3] * p.x + m[7] * p.y + m[11] * p.z + m[15]};
  }
  static vec3 pixel(vec4 c) {
    float i = 1 / c.w;
    return {(c.x * i * .5f + .5f) * VW, (c.y * i * .5f + .5f) * VH, i};
  }
  void wall(const vec3 *p) {
    vec4 a[3] = {clip(p[0]), clip(p[1]), clip(p[2])};
    vec3 q[4];
    int n = 0;
    const float N = .4f;
    for (int i = 0; i < 3; i++) {
      const vec4 &u = a[i], &v = a[(i + 1) % 3];
      if (u.w > N) q[n++] = pixel(u);
      if ((u.w > N) != (v.w > N)) {
        float t = (N - u.w) / (v.w - u.w);
        q[n++] = pixel({lerp(u.x, v.x, t), lerp(u.y, v.y, t), 0, N});
      }
    }
    for (int k = 2; k < n; k++) {
      vec3 A = q[0], B = q[k - 1], C = q[k];
      float ar = (B.x - A.x) * (C.y - A.y) - (B.y - A.y) * (C.x - A.x);
      if (fabsf(ar) < .5f) continue;
      if (ar < 0) {
        std::swap(B, C);
        ar = -ar;
      }
      float gx = ((B.z - A.z) * (C.y - A.y) - (C.z - A.z) * (B.y - A.y)) / ar, gy = ((C.z - A.z) * (B.x - A.x) - (B.z - A.z) * (C.x - A.x)) / ar,
            z0 = A.z - gx * A.x - gy * A.y - .5f * (fabsf(gx) + fabsf(gy));
      int y0 = std::max(0, (int)std::min({A.y, B.y, C.y})), y1 = std::min(VH - 1, (int)std::max({A.y, B.y, C.y}));
      const vec3 *e[4] = {&A, &B, &C, &A};
      for (int y = y0; y <= y1; y++) {
        float cy = y + .5f, l = 0, r = VW;
        for (int i = 0; i < 3; i++) {
          float dx = e[i + 1]->x - e[i]->x, dy = e[i + 1]->y - e[i]->y, f = dx * (cy - e[i]->y) + dy * e[i]->x;
          if (dy > 1e-6f)
            r = std::min(r, f / dy);
          else if (dy < -1e-6f)
            l = std::max(l, f / dy);
          else if (f < 0)
            r = -1;
        }
        float *o = &z[y * VW], v = z0 + gy * cy + gx * .5f;
        for (int x = std::max(0, (int)ceilf(l - .5f)), xe = std::min(VW - 1, (int)floorf(r - .5f)); x <= xe; x++) o[x] = std::max(o[x], v + gx * x);
      }
    }
  }
  void finish() {
    for (int b = 0; b < VH / BK; b++)
      for (int a = 0; a < VW / BK; a++) {
        float m = 1e9f;
        for (int y = 0; y < BK; y++)
          for (int x = 0; x < BK; x++) m = std::min(m, z[(b * BK + y) * VW + a * BK + x]);
        lo[b * (VW / BK) + a] = m;
      }
  }
  bool hides(vec3 c, vec3 h) const {
    float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f, zn = 0;
    for (int i = 0; i < 8; i++) {
      vec4 q = clip({c.x + (i & 1 ? h.x : -h.x), c.y + (i & 2 ? h.y : -h.y), c.z + (i & 4 ? h.z : -h.z)});
      if (q.w < .3f) return false;
      vec3 s = pixel(q);
      x0 = std::min(x0, s.x);
      x1 = std::max(x1, s.x);
      y0 = std::min(y0, s.y);
      y1 = std::max(y1, s.y);
      zn = std::max(zn, s.z);
    }
    int a0 = std::max(0, (int)floorf(x0) - 1), a1 = std::min(VW - 1, (int)floorf(x1) + 1), b0 = std::max(0, (int)floorf(y0) - 1),
        b1 = std::min(VH - 1, (int)floorf(y1) + 1);
    zn *= 1.002f;  // a pixel of margin, so nothing peeps past the edge of a wall
    for (int b = b0 / BK; b <= b1 / BK; b++)
      for (int a = a0 / BK; a <= a1 / BK; a++) {
        if (lo[b * (VW / BK) + a] > zn) continue;
        for (int y = std::max(b0, b * BK), ye = std::min(b1, b * BK + BK - 1); y <= ye; y++)
          for (int x = std::max(a0, a * BK), xe = std::min(a1, a * BK + BK - 1); x <= xe; x++)
            if (z[y * VW + x] <= zn) return false;
      }
    return true;
  }
};

// Families of materials, one shader each. Ground never casts shadows; panes are blended last.
enum Fam : uint8_t { FM_BASE, FM_GROUND, FM_WALL, FM_RICH, FM_LAND, FM_CUT, FM_PANE, FM_RIVER, FM_SHELL, FM_TRIM, FM_PROP, FM_PIER, FM_FIBRE, FM_N };
static Fam famOf(uint8_t m) {
  switch (m) {
    case M_CARPAINT:
      return FM_SHELL;
    case M_METAL:
    case M_PLAIN:
      return FM_TRIM;
    case M_WOOD:
    case M_PLY:
    case M_GLOW:
    case M_ROOF:
    case M_CORRUGATE:
    case M_RUBBER:
    case M_GRIP:
      return FM_PROP;
    case M_ASPHALT:
    case M_PAINT:
    case M_SIDEWALK:
    case M_PAVER:
      return FM_GROUND;
    case M_BRICK:
    case M_STONE:
    case M_WINDOW:
    case M_FACADE:
    case M_CURTAIN:
      return FM_WALL;
    case M_SHOPWIN:
    case M_WATER:
    case M_SCREEN:
      return FM_RICH;
    case M_RIVER:
      return FM_RIVER;
    case M_GRASS:
    case M_ROCK:
      return FM_LAND;  // apart from water and shop interiors: with their registers aboard, a meadow took ten times as long
    case M_SIGN:
    case M_LEAF:
    case M_FENCE:
    case M_HAIR:
      return FM_CUT;
    case M_PANE:
      return FM_PANE;
    default:
      return FM_BASE;
  }
}
struct GVtx {
  vec3 p;
  uint32_t n;
  vec2 uv;
  uint8_t c[4], m[4];
};  // what the GPU gets: 32 bytes, normal in 10 bits an axis
static const int LODS = 4;
static const float LOD_SIZE[LODS] = {0, .06f, .15f, .4f};  // levels of detail: parts below this size in metres are gone and points closer than it are merged
struct Chunk {
  vec3 c, h;
  uint32_t first[LODS], n[LODS];
  Fam fam;
};  // centre, half size, index range of each level
struct Cooked {
  uint32_t actorStart=0,actorCount=0;
  std::vector<GVtx> v;
  std::vector<uint32_t> i;
  std::vector<Chunk> ch;
  std::vector<vec3> wall;
  vec3 lo, hi;
};  // a mesh sorted for the GPU, and the corners of its biggest walls; made on any thread
// Finds equal keys: same(i, j) compares two items, hash(i) mixes one; returns for each item the first one equal to it.
template <class H, class E>
static std::vector<uint32_t> firstOf(uint32_t n, H &&hash, E &&same) {
  uint32_t cap = 16;
  while (cap < n * 2) cap *= 2;
  std::vector<uint32_t> tab(cap, ~0u), o(n);
  for (uint32_t i = 0; i < n; i++) {
    uint32_t h = hash(i) * 2654435761u;
    for (h = (h ^ h >> 15) & (cap - 1);; h = (h + 1) & (cap - 1)) {
      if (tab[h] == ~0u) {
        tab[h] = o[i] = i;
        break;
      }
      if (same(tab[h], i)) {
        o[i] = tab[h];
        break;
      }
    }
  }
  return o;
}
struct Cell3 {
  int x, y, z;
  bool operator==(const Cell3 &o) const { return x == o.x && y == o.y && z == o.z; }
  uint32_t mix() const { return (uint32_t)x * 73856093u ^ (uint32_t)y * 19349663u ^ (uint32_t)z * 83492791u; }
};
static std::vector<Cell3> cellsOf(const Mesh &m, float k) {
  std::vector<Cell3> o(m.v.size());
  for (size_t i = 0; i < o.size(); i++) {
    vec3 p = m.v[i].p;
    o[i] = {(int)floorf(p.x * k), (int)floorf(p.y * k), (int)floorf(p.z * k)};
  }
  return o;
}
// Coarsest level at which each triangle still shows, judged by the whole connected piece it belongs to: a small box counts as small, a sliver of a wall does
// not.
static std::vector<uint8_t> partLevels(const Mesh &m) {
  const uint32_t nv = (uint32_t)m.v.size();
  auto cl = cellsOf(m, 512);
  auto up = firstOf(nv, [&](uint32_t i) { return cl[i].mix(); }, [&](uint32_t a, uint32_t b) { return cl[a] == cl[b]; });
  auto root = [&](uint32_t i) {
    while (up[i] != i) i = up[i] = up[up[i]];
    return i;
  };
  for (size_t t = 0; t + 2 < m.i.size(); t += 3) {
    uint32_t a = root(m.i[t]), b = root(m.i[t + 1]), c = root(m.i[t + 2]);
    up[b] = a;
    up[root(c)] = a;
  }
  std::vector<vec3> lo(nv, vec3{1e9f, 1e9f, 1e9f}), hi(nv, vec3{-1e9f, -1e9f, -1e9f});
  for (uint32_t i = 0; i < nv; i++) {
    uint32_t r = root(i);
    vec3 p = m.v[i].p;
    lo[r] = {std::min(lo[r].x, p.x), std::min(lo[r].y, p.y), std::min(lo[r].z, p.z)};
    hi[r] = {std::max(hi[r].x, p.x), std::max(hi[r].y, p.y), std::max(hi[r].z, p.z)};
  }
  std::vector<uint8_t> o(m.i.size() / 3);
  for (size_t t = 0; t < o.size(); t++) {
    uint32_t r = root(m.i[t * 3]);
    vec3 d = hi[r] - lo[r];
    float a = std::max(d.x, std::max(d.y, d.z)), c = std::min(d.x, std::min(d.y, d.z)), b = d.x + d.y + d.z - a - c, s = sqrtf(a * std::max(b, a * .02f));
    int k = LODS - 1;
    while (k > 0 && s < LOD_SIZE[k] * 1.5f) k--;
    o[t] = famOf(m.v[m.i[t * 3]].m[0]) == FM_CUT ? LODS - 1 : (uint8_t)k;
  }
  return o;  // leaves are small but make up a tree
}
// Sorts triangles by family and cell, turns them to face along their normals, and adds the coarser levels, which use the same vertices. grain: cell size in
// metres, 0 for a single cell; lod: false for meshes that are rebuilt every frame.
static Cooked cook(const Mesh &m, float grain, bool lod = true) {
  Cooked o;
  size_t nt = m.i.size() / 3;
  o.i.resize(nt * 3);
  o.v.resize(m.v.size());
  o.lo = {1e9f, 1e9f, 1e9f};
  o.hi = {-1e9f, -1e9f, -1e9f};
  auto cell = [&](float v) { return (uint32_t)std::max(0, std::min(1023, (int)floorf((v + 4096) / grain))); };
  for (size_t k = 0; k < m.v.size(); k++) {
    const Vtx &a = m.v[k];
    auto q = [](float f) { return (uint32_t)((int)lrintf(clampf(f, -1, 1) * 511) & 1023); };
    GVtx &g = o.v[k];
    g.p = a.p;
    g.n = q(a.n.x) | q(a.n.y) << 10 | q(a.n.z) << 20;
    g.uv = a.uv;
    memcpy(g.c, a.c, 4);
    memcpy(g.m, a.m, 4);
  }
  std::vector<uint64_t> key(nt);
  for (size_t t = 0; t < nt; t++) {
    const Vtx &a = m.v[m.i[t * 3]];
    key[t] = (uint64_t)((uint32_t)famOf(a.m[0]) << 20 | (grain > 0 ? cell(a.p.x) << 10 | cell(a.p.z) : 0)) << 32 | (uint32_t)t;
  }
  if (grain > 0)
    std::sort(key.begin(), key.end());
  else {
    size_t at[FM_N + 1] = {};
    for (uint64_t k : key) at[(k >> 52) + 1]++;
    for (int f = 0; f < FM_N; f++) at[f + 1] += at[f];
    std::vector<uint64_t> t(nt);
    for (uint64_t k : key) t[at[k >> 52]++] = k;
    key.swap(t);
  }
  for (size_t t = 0; t < nt;) {
    size_t e = t;
    uint64_t k0 = key[t] >> 32;
    vec3 lo{1e9f, 1e9f, 1e9f}, hi{-1e9f, -1e9f, -1e9f};
    Chunk c{};
    for (; e < nt && key[e] >> 32 == k0; e++) {
      const uint32_t *w = &m.i[(size_t)(uint32_t)key[e] * 3];
      const Vtx &va = m.v[w[0]], &vb = m.v[w[1]], &vc = m.v[w[2]];
      bool rev = lod && dot(cross(vb.p - va.p, vc.p - va.p), va.n + vb.n + vc.n) < 0;
      for (int j = 0; j < 3; j++) {
        uint32_t q = o.i[e * 3 + j] = w[rev ? 2 - j : j];
        vec3 p = m.v[q].p;
        lo = {std::min(lo.x, p.x), std::min(lo.y, p.y), std::min(lo.z, p.z)};
        hi = {std::max(hi.x, p.x), std::max(hi.y, p.y), std::max(hi.z, p.z)};
      }
    }
    c.c = (lo + hi) * .5f;
    c.h = (hi - lo) * .5f;
    c.fam = (Fam)(k0 >> 20);
    for (int l = 0; l < LODS; l++) {
      c.first[l] = (uint32_t)t * 3;
      c.n[l] = (uint32_t)(e - t) * 3;
    }
    o.ch.push_back(c);
    o.lo = {std::min(lo.x, o.lo.x), std::min(lo.y, o.lo.y), std::min(lo.z, o.lo.z)};
    o.hi = {std::max(hi.x, o.hi.x), std::max(hi.y, o.hi.y), std::max(hi.z, o.hi.z)};
    t = e;
  }
  for (size_t t = 0; t < nt && lod; t++) {
    const Vtx &a = m.v[o.i[t * 3]], &b = m.v[o.i[t * 3 + 1]], &c = m.v[o.i[t * 3 + 2]];
    if ((famOf(a.m[0]) == FM_WALL || a.m[0] == M_ROOF) && len(cross(b.p - a.p, c.p - a.p)) > 20)
      for (vec3 p : {a.p, b.p, c.p}) o.wall.push_back(p);
  }
  if (!lod || nt < 60) return o;
  auto lev = partLevels(m);
  const std::vector<uint32_t> full = o.i;
  o.i.reserve(nt * 6);
  auto near_ = [&](uint32_t a, uint32_t b) {  // two house fronts share a corner but not their windows: there the texture coordinates have to agree too
    const uint8_t k = m.v[a].m[0];
    if (k != M_FACADE && k != M_CURTAIN && k != M_WINDOW && k != M_SHOPWIN && k != M_SCREEN) return true;
    vec2 d = m.v[a].uv - m.v[b].uv;
    const float t = k == M_SCREEN ? .01f : .8f;
    return fabsf(d.x) < t && fabsf(d.y) < t && abs(m.v[a].c[0] - m.v[b].c[0]) + abs(m.v[a].c[1] - m.v[b].c[1]) + abs(m.v[a].c[2] - m.v[b].c[2]) < 12;
  };
  for (int l = 1; l < LODS; l++) {  // merge points of one material that face the same way and share a cell of this level's size
    auto cl = cellsOf(m, 1 / LOD_SIZE[l]);
    std::vector<uint32_t> tag(m.v.size());
    for (size_t i = 0; i < tag.size(); i++) {
      const Vtx &v = m.v[i];
      tag[i] = (uint32_t)(lrintf(v.n.x * 1.4f) + 1) | (uint32_t)(lrintf(v.n.y * 1.4f) + 1) << 2 | (uint32_t)(lrintf(v.n.z * 1.4f) + 1) << 4 |
               (uint32_t)v.m[0] << 6 | (uint32_t)(v.c[0] >> 6) << 14 | (uint32_t)(v.c[1] >> 6) << 16 | (uint32_t)(v.c[2] >> 6) << 18 |
               (uint32_t)(v.m[2] >> 5) << 20;
    }
    auto rep = firstOf((uint32_t)m.v.size(), [&](uint32_t i) { return cl[i].mix() ^ tag[i] * 40503u; },
                       [&](uint32_t a, uint32_t b) { return tag[a] == tag[b] && cl[a] == cl[b] && near_(a, b); });
    for (auto &c : o.ch) {
      uint32_t f = (uint32_t)o.i.size();
      for (uint32_t k = c.first[0], e = k + c.n[0]; k < e; k += 3) {
        if (lev[(uint32_t)key[k / 3]] < l) continue;
        uint32_t q[3] = {full[k], full[k + 1], full[k + 2]};
        if (c.fam != FM_CUT)
          for (uint32_t &i : q) i = rep[i];
        else if (l > 1 && m.v[q[0]].m[0] == M_LEAF && (uint32_t)key[k / 3] / 2 * 2654435761u >> 24 > (l == 2 ? 190u : 130u))
          continue;
        if (q[0] == q[1] || q[1] == q[2] || q[0] == q[2]) continue;
        o.i.insert(o.i.end(), q, q + 3);
      }
      c.first[l] = f;
      c.n[l] = (uint32_t)o.i.size() - f;
    }
  }
  return o;
}
// The short form of cook() for the mesh of all that moves, which is made anew for every picture: one part per family, a single level, one box around
// everything, and the memory is kept.
static void brew(const Mesh &m, Cooked &o) {
  static const std::array<uint8_t, 256> FAM = [] {
    std::array<uint8_t, 256> t;
    for (int i = 0; i < 256; i++) t[i] = famOf((uint8_t)i);
    return t;
  }();
  // Only live actors carry the original atlas tags. Keep the same
  // ordering within a material in both the depth and colour passes.
  auto material = [](const Vtx &v) -> uint8_t {
    if (v.m[0]==M_PERSON && v.m[3]>=206 && v.m[3]<=215) return FM_FIBRE;
    return v.m[0]==M_PERSON && v.m[2]==0 && (v.m[3]==204 || v.m[3]==205) ? uint8_t(FM_PIER) : FAM[v.m[0]];
  };
  // Scatter whole FR03 spans in order. Other surfaces (including
  // dynamic decals) still classify by triangle. Split only on triples.
  auto batches = [&](size_t a, size_t b, auto &&emit) {
    auto other = [&](size_t e) {
      for (; a<e; a+=3) emit(material(m.v[m.i[a]]), a, size_t(3));
    };
    for (auto span : m.uniformParts) {
      if (span.begin>=b) break;
      if (span.end<=a) continue;
      other(span.begin);
      const size_t end=std::min(b,span.end);
      emit(material(m.v[m.i[a]]), a, end-a);
      a=end;
    }
    other(b);
  };
  const size_t nv = m.v.size(), nt = m.i.size() / 3;
  o.v.resize(nv);
  o.i.resize(nt * 3+m.actorSun.size());
  o.ch.clear();
  // In slices on several cores once it is worth it: people close by are a hundred thousand points each. The order of the triangles stays the same.
  static const int PARTS = 8;
  const int parts = nv > 24000 ? PARTS : 1;
  auto each = [&](auto &&f) {
    if (parts == 1) return f(0);
    auto *g = &f;
    dispatch_apply(parts, dispatch_get_global_queue(QOS_CLASS_USER_INTERACTIVE, 0), ^(size_t q) { (*g)((int)q); });
  };
  float los[PARTS][3], his[PARTS][3];
  uint32_t ns[PARTS][FM_N] = {}, to[PARTS][FM_N];
  each([&](int part) {
    float lo[3] = {1e9f, 1e9f, 1e9f}, hi[3] = {-1e9f, -1e9f, -1e9f};
    for (size_t k = nv * part / parts, e = nv * (part + 1) / parts; k < e; k++) {
      const Vtx &a = m.v[k];
      GVtx &g = o.v[k];
      auto q = [](float f) { return (uint32_t)((int)(clampf(f, -1, 1) * 511 + 512.5f) - 512) & 1023; };
      g.p = a.p;
      g.n = q(a.n.x) | q(a.n.y) << 10 | q(a.n.z) << 20;
      g.uv = a.uv;
      memcpy(g.c, a.c, 4);
      memcpy(g.m, a.m, 4);
      const float p[3] = {a.p.x, a.p.y, a.p.z};
      for (int j = 0; j < 3; j++) {
        lo[j] = std::min(lo[j], p[j]);
        hi[j] = std::max(hi[j], p[j]);
      }
    }
    memcpy(los[part], lo, 12), memcpy(his[part], hi, 12);
    uint32_t n[FM_N] = {};
    batches(3*(nt*part/parts),3*(nt*(part+1)/parts),
            [&](uint8_t f, size_t, size_t count) { n[f]+=count; });
    memcpy(ns[part], n, sizeof n);
  });
  float lo[3] = {1e9f, 1e9f, 1e9f}, hi[3] = {-1e9f, -1e9f, -1e9f};
  uint32_t n[FM_N] = {}, at[FM_N] = {};
  for (int q = 0; q < parts; q++) {
    for (int j = 0; j < 3; j++) lo[j] = std::min(lo[j], los[q][j]), hi[j] = std::max(hi[j], his[q][j]);
    for (int f = 0; f < FM_N; f++) n[f] += ns[q][f];
  }
  // Share the live vertex stream between the film and the sun maps.
  // If another source contributed to either family, draw both in full.
  o.actorStart=uint32_t(nt*3);
  o.actorCount=(n[FM_PIER] && m.actorCorners==size_t(n[FM_PIER])+n[FM_FIBRE]) ? uint32_t(m.actorSun.size()) : 0;
  if(o.actorCount) memcpy(o.i.data()+o.actorStart,m.actorSun.data(),o.actorCount*sizeof(uint32_t));
  for (int f = 1; f < FM_N; f++) at[f] = at[f - 1] + n[f - 1];
  for (int f = 0; f < FM_N; f++)
    for (int q = 0, k = at[f]; q < parts; k += ns[q][f], q++) to[q][f] = k;
  o.lo = {lo[0], lo[1], lo[2]};
  o.hi = {hi[0], hi[1], hi[2]};
  for (int f = 0; f < FM_N; f++)
    if (n[f]) {
      Chunk c{};
      c.c = (o.lo + o.hi) * .5f;
      c.h = (o.hi - o.lo) * .5f;
      c.fam = (Fam)f;
      for (int l = 0; l < LODS; l++) {
        c.first[l] = at[f];
        c.n[l] = n[f];
      }
      o.ch.push_back(c);
    }
  each([&](int part) {
    uint32_t at[FM_N];
    memcpy(at, to[part], sizeof at);
    batches(3*(nt*part/parts),3*(nt*(part+1)/parts),
            [&](uint8_t f, size_t first, size_t count) {
              memcpy(o.i.data()+at[f],m.i.data()+first,count*sizeof(uint32_t));
              at[f]+=count;
            });
  });
}
struct InstV {
  float m[12];
  float tint[4];
  float def, pad[3];
};  // one instance as the vertex shader reads it
struct GpuMesh {
  uint32_t actorStart=0,actorCount=0;
  // Skip empty material passes without revisiting every chunk of each instance batch.
  static_assert(FM_N <= 16);
  uint16_t families[LODS]{};
  GLuint vao = 0, vb = 0, ib = 0;
  mutable GLuint vaoI = 0;
  GLsizei n = 0;
  std::vector<Chunk> ch;
  std::vector<vec3> wall;
  vec3 c, h;  // vaoI: the same buffers with per-instance attributes; wall: big walls, three corners each; c, h: bounds
  void layout(GLuint &a) const {
    glGenVertexArrays(1, &a);
    glBindVertexArray(a);
    glBindBuffer(GL_ARRAY_BUFFER, vb);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ib);
    for (int k = 0; k < 5; k++) glEnableVertexAttribArray(k);
    glVertexAttribPointer(0, 3, GL_FLOAT, 0, sizeof(GVtx), (void *)offsetof(GVtx, p));
    glVertexAttribPointer(1, 4, GL_INT_2_10_10_10_REV, 1, sizeof(GVtx), (void *)offsetof(GVtx, n));
    glVertexAttribPointer(2, 2, GL_FLOAT, 0, sizeof(GVtx), (void *)offsetof(GVtx, uv));
    glVertexAttribPointer(3, 4, GL_UNSIGNED_BYTE, 1, sizeof(GVtx), (void *)offsetof(GVtx, c));
    glVertexAttribPointer(4, 4, GL_UNSIGNED_BYTE, 1, sizeof(GVtx), (void *)offsetof(GVtx, m));
  }
#ifdef GAME_TEST
  static inline bool boundsOnly = false;
  static inline bool keep = false;  // tests/photo.cpp wants the triangles as well
  static inline std::unordered_map<GLuint, Cooked> kept;
#endif
  void commit(const Cooked &m, bool dyn = false) {  // GL thread only
    ch = m.ch; actorStart=m.actorStart; actorCount=m.actorCount;
    for (auto &mask : families) mask = 0;
    for (const auto &q : ch)
      for (int l = 0; l < LODS; ++l)
        if (q.n[l]) families[l] |= 1u << q.fam;
    wall = m.wall;
    c = (m.lo + m.hi) * .5f;
    h = (m.hi - m.lo) * .5f;
    n = 0;
    for (auto &q : ch) n += (GLsizei)q.n[0];
#ifdef GAME_TEST
    if (boundsOnly) return;
#endif
    if (!vb) {
      glGenBuffers(1, &vb);
      glGenBuffers(1, &ib);
      layout(vao);
    }
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vb);
    GLenum use = dyn ? GL_STREAM_DRAW : GL_STATIC_DRAW;
    glBufferData(GL_ARRAY_BUFFER, m.v.size() * sizeof(GVtx), m.v.data(), use);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, m.i.size() * 4, m.i.data(), use);
#ifdef GAME_TEST
    if (keep) kept[vb] = m;
#endif
  }
  void settle(const Mesh &m) {  // made during play, and it stays
    static Cooked o;
    brew(m, o);
    commit(o);
  }
  void upload(const Mesh &m, bool dyn = false) {
    if (!dyn) return commit(cook(m, 0));
    static Cooked o;
    brew(m, o);
    commit(o, true);
  }  // small things that move or repeat; tiles are cooked with a grain
  void free() {
    if (vb) {
      glDeleteVertexArrays(1, &vao);
      if (vaoI) glDeleteVertexArrays(1, &vaoI);
      glDeleteBuffers(1, &vb);
      glDeleteBuffers(1, &ib);
    }
    vao = vaoI = vb = ib = 0;
    n = 0;
    ch.clear();
    for (auto &mask : families) mask = 0;
    wall.clear();
  }
  // Draws k instances of one family, whose data starts at byte `at` of the instance buffer.
  void instances(GLuint ivb, size_t at, int k, int fam, int lod) const {
    for (auto &q : ch)
      if (q.fam == fam && q.n[lod]) {
        if (!vaoI) {
          layout(vaoI);
          for (int a = 5; a < 10; a++) {
            glEnableVertexAttribArray(a);
            glVertexAttribDivisor(a, 1);
          }
        }
        glBindVertexArray(vaoI);
        glBindBuffer(GL_ARRAY_BUFFER, ivb);
        for (int a = 0; a < 4; a++) glVertexAttribPointer(5 + a, 4, GL_FLOAT, 0, sizeof(InstV), (void *)(at + a * 16));
        glVertexAttribPointer(9, 1, GL_FLOAT, 0, sizeof(InstV), (void *)(at + offsetof(InstV, def)));
        glDrawElementsInstanced(GL_TRIANGLES, (GLsizei)q.n[lod], GL_UNSIGNED_INT, (void *)(size_t)(q.first[lod] * 4), k);
      }
  }
};

struct Target {
  GLuint fb = 0, tex = 0, depth = 0;
  int w = 0, h = 0;
};
static GLuint makeTex(int w, int h, GLenum ifmt, GLenum fmt, GLenum type, const void *px, bool lin = true, GLenum wrap = GL_CLAMP_TO_EDGE) {
  GLuint t;
  glGenTextures(1, &t);
  glBindTexture(GL_TEXTURE_2D, t);
  glTexImage2D(GL_TEXTURE_2D, 0, ifmt, w, h, 0, fmt, type, px);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, lin ? GL_LINEAR : GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, lin ? GL_LINEAR : GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);
  return t;
}
static void mips() {
  glGenerateMipmap(GL_TEXTURE_2D);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
  glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, 8);
}

struct View {
  vec3 eye, at;
  float fov = 1.0f, roll = 0;
  vec3 up{0, 1, 0};
  float dof = 0, focus = 6, vhs = 0, bodyLens = 0, fade = 1, sat = 1.04f, under = 100;  // under: how far the eye is above the water
  vec3 keep;
  float low = 0, held = 0;  // held: he looks over the sights
  bool live = false;
  gridlock_QuarryOptics optic{};
  float subjectBlur=1, impactBlur=1;
  int impactCar=-1;
  mat4 impactLocal;
  vec3 impactHalf{};
  vec3 subjectLo{},subjectHi{}; // view space, metres
  float inspectionNear = 0; // optional cutaway for architectural inspection
};  // live: the camera behind the player. What moves in between it and keep, or the point low metres below, is drawn thin
struct Puddle {
  float x, z, r, sq;
};
struct PartV {
  float px, py, pz, s;
  uint8_t c[4];
  float qx, qy, k, pad;
};

// Time of day and weather. hour runs 0..24; everything that changes with it reads it here.
struct Env {
  float hour = 17.1f, rain = 0, wet = 0, fog = 0, rate = .5f;  // rate: game minutes per real second
  bool stopped = false;  // the option Clock: the hour stays as it is
  int season = 1;  // 0 summer, 1 autumn, 2 winter, 3 spring: what the street trees are up to
  float night() const {
    float h = fmodf(hour + 24, 24.f);
    return h > 12 ? smooth(18.6f, 20.4f, h) : 1 - smooth(5.2f, 6.8f, h);
  }
  bool lamps() const { return night() > .25f; }
  // Towards the sun (or, half a day behind it, the moon) as seen from the turned Manhattan grid in late summer: it sets over New Jersey. In the afternoon it
  // lags a little to the south, so that it still reaches into the cross streets.
  static vec3 orb(float hour, float dec) {
    float ha = (hour - 12.9f) * PI / 12, la = 40.7f * PI / 180;
    dec *= PI / 180;
    float up = sinf(la) * sinf(dec) + cosf(la) * cosf(dec) * cosf(ha), east = -cosf(dec) * sinf(ha),
          north = cosf(la) * sinf(dec) - sinf(la) * cosf(dec) * cosf(ha),
          g = (29 + (dec > 0 ? 38 * smooth(12.5f, 16.5f, hour) * smooth(19.8f, 17.3f, hour) : 0)) * PI / 180;
    return norm(vec3{east * cosf(g) - north * sinf(g), up, -(north * cosf(g) + east * sinf(g))});
  }
};
static Env gEnv;
static vec3 gHeroAt[4];  // where the main character's body was drawn since the last picture
static std::atomic<int> gHeroN{0};
// His hair close by, strand by strand: written once by Bodies::adopt, hung on the bone of the head for each picture.
struct HairAt {
  mat4 x;
  vec3 col;
  float px;  // size of a pixel at his head, metres
};
static HairAt gHair[4];
static std::atomic<int> gHairN{0};
static Mesh gHairRaw;
static GpuMesh gHairMesh;
static float gDetailPixel = 0;
static float gPixel = 0;  // height of a pixel one metre away

// Season and option knobs shared by the leaf system, the HUD and the options screen.
static float gLeafMul = 1;  // leaf and snow density, from the options screen
static int gHudHC = 0;      // high-contrast HUD on/off
static int gInside = -1;    // the room he is standing in, or -1 out on the street

// Colours of sky and light by the height of the sun, in linear HDR units; blended between rows.
enum Pal {
  PA_HOR,
  PA_HOR2,
  PA_MID,
  PA_MID2,
  PA_ZEN,
  PA_GLOW,
  PA_HAZE,
  PA_HAZE2,
  PA_UP,
  PA_DOWN,
  PA_SIDE,
  PA_BACK,
  PA_CLOUD,
  PA_CLOUD2,
  PA_RIM,
  PA_SUN,
  PA_N
};  // horizon on the sun's side and opposite, the same further up, zenith, glow around the sun, haze likewise, ambient light from above, below, the sun's side
    // and behind, clouds lit, shaded and rimmed, sunlight
struct SkyKey {
  float e, exp;
  vec3 c[PA_N];
};  // e: degrees above the horizon; exp: exposure
static const SkyKey SKY[] = {{-18,
                              1.95f,
                              {{.034f, .036f, .050f},
                               {.026f, .031f, .050f},
                               {.013f, .016f, .030f},
                               {.011f, .015f, .031f},
                               {.0045f, .0065f, .017f},
                               {0, 0, 0},
                               {.027f, .029f, .042f},
                               {.021f, .026f, .040f},
                               {.050f, .061f, .098f},
                               {.040f, .035f, .034f},
                               {0, 0, 0},
                               {0, 0, 0},
                               {.018f, .020f, .030f},
                               {.009f, .011f, .018f},
                               {0, 0, 0},
                               {0, 0, 0}}},
                             {-9,
                              1.55f,
                              {{.12f, .056f, .066f},
                               {.042f, .047f, .078f},
                               {.04f, .036f, .08f},
                               {.022f, .031f, .078f},
                               {.011f, .017f, .048f},
                               {.05f, .02f, .01f},
                               {.050f, .044f, .052f},
                               {.037f, .041f, .062f},
                               {.05f, .063f, .118f},
                               {.038f, .036f, .042f},
                               {.004f, .003f, .002f},
                               {0, 0, 0},
                               {.046f, .044f, .064f},
                               {.024f, .026f, .044f},
                               {0, 0, 0},
                               {0, 0, 0}}},
                             {-4,
                              1.16f,
                              {{.84f, .25f, .085f},
                               {.17f, .14f, .25f},
                               {.42f, .2f, .3f},
                               {.095f, .1f, .27f},
                               {.030f, .055f, .16f},
                               {.75f, .30f, .10f},
                               {.42f, .18f, .13f},
                               {.105f, .1f, .175f},
                               {.145f, .165f, .285f},
                               {.062f, .056f, .068f},
                               {.06f, .035f, .025f},
                               {.02f, .014f, .012f},
                               {.78f, .29f, .22f},
                               {.12f, .11f, .18f},
                               {.5f, .18f, .07f},
                               {0, 0, 0}}},
                             {0,
                              1.02f,
                              {{1.52f, .52f, .15f},
                               {.42f, .29f, .44f},
                               {.88f, .37f, .38f},
                               {.2f, .22f, .48f},
                               {.050f, .105f, .29f},
                               {1.3f, .44f, .13f},
                               {.92f, .38f, .2f},
                               {.25f, .22f, .33f},
                               {.34f, .35f, .49f},
                               {.155f, .13f, .135f},
                               {.15f, .085f, .05f},
                               {.08f, .05f, .035f},
                               {1.60f, .64f, .34f},
                               {.28f, .24f, .34f},
                               {1.1f, .45f, .15f},
                               {1.15f, .44f, .14f}}},
                             {6,
                              .99f,
                              {{1.42f, .82f, .42f},
                               {.50f, .44f, .52f},
                               {.78f, .56f, .44f},
                               {.22f, .33f, .60f},
                               {.062f, .145f, .38f},
                               {1.1f, .58f, .24f},
                               {.92f, .60f, .37f},
                               {.38f, .40f, .50f},
                               {.56f, .58f, .70f},
                               {.27f, .22f, .195f},
                               {.17f, .11f, .07f},
                               {.115f, .075f, .05f},
                               {1.45f, .92f, .60f},
                               {.38f, .36f, .46f},
                               {1.0f, .55f, .22f},
                               {2.35f, 1.22f, .55f}}},
                             {15,
                              .94f,
                              {{1.36f, .88f, .49f},
                               {.52f, .50f, .60f},
                               {.78f, .60f, .45f},
                               {.23f, .37f, .65f},
                               {.068f, .168f, .43f},
                               {1.0f, .58f, .25f},
                               {.92f, .65f, .42f},
                               {.40f, .45f, .58f},
                               {.62f, .67f, .79f},
                               {.30f, .25f, .215f},
                               {.17f, .12f, .075f},
                               {.125f, .085f, .055f},
                               {1.25f, .98f, .76f},
                               {.40f, .41f, .51f},
                               {.95f, .55f, .22f},
                               {2.75f, 1.72f, .95f}}},
                             {30,
                              .92f,
                              {{1.02f, .90f, .74f},
                               {.58f, .64f, .76f},
                               {.60f, .60f, .62f},
                               {.25f, .42f, .73f},
                               {.072f, .188f, .48f},
                               {.78f, .56f, .34f},
                               {.74f, .67f, .60f},
                               {.45f, .54f, .70f},
                               {.68f, .76f, .90f},
                               {.34f, .305f, .275f},
                               {.135f, .105f, .078f},
                               {.118f, .092f, .068f},
                               {1.18f, 1.08f, .98f},
                               {.46f, .49f, .58f},
                               {.62f, .42f, .23f},
                               {2.60f, 2.22f, 1.82f}}},
                             {62,
                              .84f,
                              {{.86f, .92f, 1.0f},
                               {.66f, .76f, .92f},
                               {.42f, .58f, .86f},
                               {.27f, .46f, .80f},
                               {.075f, .20f, .52f},
                               {.55f, .50f, .42f},
                               {.62f, .70f, .80f},
                               {.50f, .62f, .80f},
                               {.72f, .82f, .98f},
                               {.40f, .38f, .35f},
                               {.10f, .09f, .08f},
                               {.11f, .10f, .085f},
                               {1.20f, 1.18f, 1.15f},
                               {.52f, .56f, .64f},
                               {.3f, .28f, .24f},
                               {2.62f, 2.44f, 2.20f}}}};

struct Light {
  vec3 p, c;
  float r;
  vec3 d;
  float cone;
    bool torch = false;
};  // point light when cone is 0, else a spot along d with cos half-angle cone
struct FrameU {
  mat4 sh[5];  // four cascades, then the main character's own
  vec4 pal[18], pud[16], rip[8];
  vec4 sunT, sunC, sky, moon, envA, envB, grid, fog, rainP;
  mat4 rainM;
  vec4 air{0, 0, 0, 0};  // the light grid of airlight.h: its middle, the height of the street, 1 once it is there
  vec4 roomN{0, 0, 0, 0}, room[18];  // rooms.h: how many are near; corner and layer, 1 / size, colour of the lamps
  vec4 wipe[3];  // the screen in front of the driver, see Renderer::wiper
};  // the shaders' Frame block, std140

// ---- files that come with the game: in the app's Resources, or in assets/ next to the sources for the programs in tests/ ----
static std::string assetPath(const char *name) {
  static const std::string dir = [] {
    std::string d;
    CFURLRef u = CFBundleCopyResourcesDirectoryURL(CFBundleGetMainBundle());
    char p[1024];
    if (u && CFURLGetFileSystemRepresentation(u, true, (UInt8 *)p, sizeof p)) d = std::string(p) + "/";
    if (u) CFRelease(u);
    if (!access((d + "people.bin").c_str(), R_OK)) return d;
    d = __FILE__;
    return d.substr(0, d.size() - strlen("src/renderer.h")) + "assets/";
  }();
  return dir + name;
}
static std::string slurp(const std::string &path) {
  std::string s;
  if (FILE *f = fopen(path.c_str(), "rb")) {
    char b[65536];
    for (size_t n; (n = fread(b, 1, sizeof b, f));) s.append(b, n);
    fclose(f);
  }
  return s;
}
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wc23-extensions"
static constexpr unsigned char fieldGlass[] = {
#embed "cabin_sky.bin"
};
static const unsigned char HERO_PIC_0[] = {
#embed "hero_pic_0.jpg"
};
static const unsigned char HERO_PIC_0a[] = {
#embed "hero_pic_0a.jpg"
};
static const unsigned char HERO_PIC_1[] = {
#embed "hero_pic_1.jpg"
};
static const unsigned char HERO_PIC_1a[] = {
#embed "hero_pic_1a.jpg"
};
static const unsigned char HERO_PIC_2[] = {
#embed "hero_pic_2.jpg"
};
static const unsigned char HERO_PIC_2a[] = {
#embed "hero_pic_2a.jpg"
};
static const unsigned char HERO_PIC_3[] = {
#embed "hero_pic_3.jpg"
};
static const unsigned char HERO_PIC_3a[] = {
#embed "hero_pic_3a.jpg"
};
static const unsigned char FRAU_PIC_0[] = {
#embed "frau_pic_0.jpg"
};
static const unsigned char FRAU_PIC_0a[] = {
#embed "frau_pic_0a.jpg"
};
static const unsigned char FRAU_PIC_1[] = {
#embed "frau_pic_1.jpg"
};
static const unsigned char FRAU_PIC_1a[] = {
#embed "frau_pic_1a.jpg"
};
static const unsigned char FRAU_PIC_2[] = {
#embed "frau_pic_2.jpg"
};
static const unsigned char FRAU_PIC_2a[] = {
#embed "frau_pic_2a.jpg"
};
static const unsigned char FRAU_PIC_3[] = {
#embed "frau_pic_3.jpg"
};
static const unsigned char FRAU_PIC_3a[] = {
#embed "frau_pic_3a.jpg"
};
#pragma clang diagnostic pop
// The skin of the one he plays (human_v2/pictures.py), the layers after the last fine_NN.jpg: colour + roughness, slope + hollow + thickness, for head and body.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wc23-extensions"
static const unsigned char HERO_PIC_4[] = {
#embed "hero_pic_4.jpg"
};
static const unsigned char HERO_PIC_4a[] = {
#embed "hero_pic_4a.jpg"
};
static const unsigned char HERO_PIC_5[] = {
#embed "hero_pic_5.jpg"
};
static const unsigned char HERO_PIC_5a[] = {
#embed "hero_pic_5a.jpg"
};
#pragma clang diagnostic pop
static const struct { const unsigned char *p; size_t n; } HERO_PIC[10][2] = {{{HERO_PIC_0, sizeof HERO_PIC_0}, {HERO_PIC_0a, sizeof HERO_PIC_0a}}, {{HERO_PIC_1, sizeof HERO_PIC_1}, {HERO_PIC_1a, sizeof HERO_PIC_1a}}, {{HERO_PIC_2, sizeof HERO_PIC_2}, {HERO_PIC_2a, sizeof HERO_PIC_2a}}, {{HERO_PIC_3, sizeof HERO_PIC_3}, {HERO_PIC_3a, sizeof HERO_PIC_3a}},
  {{FRAU_PIC_0, sizeof FRAU_PIC_0}, {FRAU_PIC_0a, sizeof FRAU_PIC_0a}},
  {{FRAU_PIC_1, sizeof FRAU_PIC_1}, {FRAU_PIC_1a, sizeof FRAU_PIC_1a}},
  {{FRAU_PIC_2, sizeof FRAU_PIC_2}, {FRAU_PIC_2a, sizeof FRAU_PIC_2a}},
  {{FRAU_PIC_3, sizeof FRAU_PIC_3}, {FRAU_PIC_3a, sizeof FRAU_PIC_3a}},
  {{HERO_PIC_4, sizeof HERO_PIC_4}, {HERO_PIC_4a, sizeof HERO_PIC_4a}}, {{HERO_PIC_5, sizeof HERO_PIC_5}, {HERO_PIC_5a, sizeof HERO_PIC_5a}}};
static std::vector<uint8_t> jpegOf(const std::string &s, int n) {  // n x n texels, rgba, the first row at the top; grey if it cannot be read
  std::vector<uint8_t> px((size_t)n * n * 4, 128);
  CFDataRef d = CFDataCreate(nullptr, (const UInt8 *)s.data(), (CFIndex)s.size());
  CGImageSourceRef src = CGImageSourceCreateWithData(d, nullptr);
  if (CGImageRef im = src ? CGImageSourceCreateImageAtIndex(src, 0, nullptr) : nullptr) {
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGColorSpaceRef own = CGImageGetColorSpace(im);
    CGImageRef raw = own && CGColorSpaceGetModel(own) == kCGColorSpaceModelRGB ? CGImageCreateCopyWithColorSpace(im, cs) : nullptr;  // no colour matching
    CGContextRef g = CGBitmapContextCreate(px.data(), n, n, 8, n * 4, cs, kCGImageAlphaNoneSkipLast);
    CGContextDrawImage(g, CGRectMake(0, 0, n, n), raw ? raw : im);
    CGContextRelease(g);
    CGColorSpaceRelease(cs);
    if (raw) CGImageRelease(raw);
    CGImageRelease(im);
  }
  if (src) CFRelease(src);
  CFRelease(d);
  return px;
}
static std::vector<uint8_t> jpeg(const std::string &path, int n) { return jpegOf(slurp(path), n); }
template <class F>
static void inParallel(int n, F &&f, int limit = INT_MAX) {
  int k = std::min({n, limit, std::max(1, (int)std::thread::hardware_concurrency())});
  std::atomic<int> at{0};
  std::vector<std::thread> v;
  for (int i = 0; i < k; i++)
    v.emplace_back([&] {
      for (int j; (j = at++) < n;) f(j);
    });
  for (auto &t : v) t.join();
}

void meadowDraw(const mesh_MeadowWalk &,float,const float *vp=nullptr,const float *ivp=nullptr,GLuint shadow=0,const float *light=nullptr);
void meadowFinish(GLuint colour,GLuint depth,float nearZ,float fade);
struct Renderer {
  bool sunnyPlot=false;
  bool blockLight=false, quarryLight=false;
  // The plot fits inside the first two cascades. Use the farthest layer
  // as a persistent depth map for the cabin's warm directional fill.
  bool cabinDirty=true;
  vec3 cabinCenter{};
  const GpuMesh *cabinCasters[9]={};
  vec3 meadowOrigin{};
#ifdef LOOK_LIBRARY
  const PierLens *pierLens=nullptr;
#endif
  static const int AIR = 128;  // points of the light grid on a side, see airlight.h
  GLuint airTex[2] = {};
  int airAt = 0;
  static const int ROOMS = 10, ROOM_LAYERS = 11, ROOMS_LIT = 6;  // rooms with light of their own (rooms.h): kept, layers each, shown at once
  const uint8_t *roomPx[ROOMS] = {};
  void room(int i, const uint8_t *px) {
    roomPx[i] = px;
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    for (GLuint t : airTex)
      if (t) {
        glBindTexture(GL_TEXTURE_2D_ARRAY, t);
        for (int k = 0; k < ROOM_LAYERS; k++)
          glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, 6 + i * ROOM_LAYERS + k, AIR, AIR, 1, GL_RGBA, GL_UNSIGNED_BYTE, px + (size_t)k * AIR * AIR * 4);
      }
  }
  void airLight(const uint8_t *px, int layers, vec3 mid) {  // two take turns: the picture before may still be reading the other
    airAt ^= 1;
    GLuint &t = airTex[airAt];
    const bool fresh = !t;
    if (fresh) glGenTextures(1, &t);
    glBindTexture(GL_TEXTURE_2D_ARRAY, t);
    if (fresh) {
      glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_RGBA8, AIR, AIR, layers + ROOMS * ROOM_LAYERS, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
      glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
      glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
      glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
      glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    for (int k = 0; k < layers; k++) glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, k, AIR, AIR, 1, GL_RGBA, GL_UNSIGNED_BYTE, px + (size_t)k * AIR * AIR * 4);
    if (fresh)
      for (int i = 0; i < ROOMS; i++)
        if (roomPx[i]) room(i, roomPx[i]);
    fr.air = {mid.x, mid.z, mid.y, 1};
  }
  static const int SM = 1536, CASC = 4, GRID = 96, LMAX = 480, DMAX = 80;
  static constexpr float CELL = 7;  // shadow map size and cascades, light grid cells and their size in metres, lights and bent vehicles per frame
  Prog scene[FM_N], low[FM_N], depth, depthCut, sky, part, rainP, linz, ssr, ssrMix, air, airMix, copy, meter, ao, blur, vel, velBox, holes, taa, smear, down, up, post, ui;
  GpuMesh dyn;
  std::vector<const GpuMesh *> statics, glassy;
  struct Fade {
    const GpuMesh *m;
    float k;
    bool rest;
  };
  std::vector<Fade> fades;  // fades: pairs of meshes changing places in the main view. The first covers k of each pixel's samples, the other the rest
  std::vector<Light> lights;
  int statVer = 0;
  GLuint noise = 0, noisePlanes = 0, wear = 0, wave = 0, atlas = 0, font = 0, words = 0, emptyVao = 0, ubo = 0, ivb = 0, defTex = 0, leaf = 0, people = 0, mat_ = 0, fine = 0, hero = 0, lDat = 0, lIdx = 0, smTex = 0,
         smFb[CASC + 1] = {}, keepTex = 0, keepFb[3] = {}, roofTex = 0, roofFb = 0;
  int W = 0, H = 0;
  GLuint msFb = 0, msCol = 0, msDep = 0, zeroDepth = 0;
  static const int BL = 5;
  Target hdr, refl, zT, ssrT, aoT, aoB, airT, eyeT, up_, velT, past[2], bloom[BL], peripheral;
  GpuMesh ghost, held;           // ghost: throws a shadow but is not seen; held: hands and weapon in front of everything, with a projection of their own
  bool ghostOn = false, heldOn = false;
  mat4 heldP;
  struct Mover {
    mat4 now, was;
    vec3 mid, half;
  };
  std::vector<Mover> movers;  // what drives by itself, with its place in the last picture; emptied by render()
  // How much the picture may cost. 0 low: coarser shapes, no mirrored scene, no motion blur; 1 medium: no motion blur; 2 high: everything; 3
  // Ultra also locks internal resolution and the full effects chain on Metal.
  int grade = 2;
  bool usedMetalFX = false;
  // Retain Ultra's original geometry distances on Retina. Pixel filters and
  // strand thickness still refer to the real raster, including in 4K mode.
  float detailHeight(int outW, int outH) const {
    if (grade != 3 || lite) return float(H);
    return std::max(float(H), outH * std::min(1.f, 2560.f / std::max(1, outW)));
  }
  void setLevel(int l) {
    grade = l;
    lite = l == 0;
    bare = false;
    touch = true;
    shutter = l > 1 ? .45f : 0;
    scale = 1;
    gpuMs = 0;
    calm = 0;
    for (bool &q : tqOn) q = false;
  }
  bool smooth_ = true, touch = true;  // smoothing over time; short shadows where things meet the ground
  float shutter = .45f;               // share of the time between two pictures in which the shutter is open, 0: no motion blur
  float punch = 1.58f;                // contrast of the film
  mat4 wasVP;
  int tick = 0, seen = -9;  // seen: the last tick with a picture worth keeping
  vec3 lastEye{1e9f, 0, 0};
  float lastHour = -9, lastT = 0;
  GLuint partVao = 0, partVb = 0, uiVao = 0, uiVb = 0;
  vec3 sun{0, 1, 0}, sunCol, shSun{0, 0, 0};
  struct { bool on = false; vec3 sun, col, fill; } studio;  // tests only: one lamp and even grey light, as in human_v2/foto_film.blood
  float exposure = .94f, scale = 1;
  std::vector<Puddle> pud;
  mesh_NatureWater natureWater{};  // elevated, stand-alone pond. Never enters the street puddle / skid list.
  vec4 rip[8];
  const float nearZ = .16f, farZ = 6000;
  FrameU fr;
  std::vector<PartV> parts;
  vec3 flashAt{};
  float flashPower=0;
  vec4 glassWave[4]{};
  int glassCount=0;
  void glazing(Prog &p) const {
    const int n=std::min(glassCount,lite ? 1 : 4);
    p.i("uGlassCount",n);
    // Low samples only the newest blast in the circular buffer.
    if(n) glUniform4fv(p.u("uGlassWave"),n,&glassWave[lite ? (glassCount-1)%4 : 0].x);
  }
  vec4 pressure{};
  vec3 heatAt[2]{};
  int heatCount=0;
  size_t sootAt = SIZE_MAX;  // first particle drawn after atmospheric scattering, against resolved depth
  struct Dust { vec4 at, thick; };
  std::vector<Dust> dust;  // clouds that hang in the air and take light away: middle, radius, density
  struct Inst {
    const GpuMesh *m;
    mat4 x;
    vec4 tint;
    int def, thin;
  };
  std::vector<Inst> insts;
  int thin = 0;  // thin: how many of a pixel's four samples to leave out, for things that stand in the way of the camera
  // Queue a mesh for this frame. tint.rgb multiplies car paint (tint.w > 0 turns it on) or, with tint.w = -2, every material; def is a row of the deformation texture, or -1.
  void inst(const GpuMesh *m, const mat4 &x, vec4 tint = {1, 1, 1, 0}, int def = -1) { insts.push_back({m, x, tint, def, thin}); }
  // Immutable rows after the dent lattices hold both blade paths, one row per angle, shared by every car of a kind.
  static constexpr int SWEEP = 64;
  vec4 wiperAt[64][2] = {};  // by kind of car: the way up the screen (x, y), the spindle's z and its height up the screen
  // From behind the wheel: up the screen (x, y), z of both spindles; the stroke (Vehicle::wipe), strokes a second (0: parked), length of a blade and
  // its side, 1 in the cockpit; seconds since water was thrown on it, how much, where (z), height of the spindles up the screen.
  vec4 wiper[3] = {};
  static int sweepRow(int kind) { return DMAX + kind * (SWEEP + 1); }
  static int defRows();
  // Uploads one vehicle's lattice for this frame (displacement of each node in the body frame, metres; node (i, j, k) is at index (i * LY + j) * LZ + k) and
  // returns the row to pass to inst(), or -1 when the frame is full.
  std::vector<vec4> defs;
  int defN = 0;
  int defRow(vec3 half, float cy, const vec3 *d) {
    if (defN >= DMAX) return -1;
    vec4 *o = &defs[defN * (LN + 1)];
    for (int i = 0; i < LN; i++) o[i] = {d[i].x, d[i].y, d[i].z, i < 18 ? (&d[LN + i / 3].x)[i % 3] : 0};  // the notches ride in w
    o[LN] = {half.x, half.y, half.z, cy};
    return defN++;
  }
  // Queue a light for this frame. col: linear light on a surface close to it (1 is a pool under a street lamp, daylight is about 3; it falls to a third a
  // quarter of the way out). r: reach in metres. d, cone: spot direction and cosine of its half angle; leave out for a point light.
  // torch: a round beam. Without it a level beam is a headlight, which lights the road and spares walls and faces.
  void light(vec3 p, vec3 col, float r, vec3 d = {0, 0, 0}, float cone = 0, bool torch = false) { lights.push_back({p, col, r, d, cone, torch}); }

  std::vector<vec3> bulbs;
  void lamp(vec3 p) { bulbs.push_back(p); }  // the standard street lamp, warm white like uPal[17]; p: its bulb
  void lampLights(vec3 eye) {
    for (vec3 p : bulbs)
      if (float k = smooth(185, 125, len(flat(p - eye))) * smooth(.22f, .60f, gEnv.night()); k > 0) light(p, vec3{8.6f, 6.6f, 4.6f} * k, 19.5f, {0, -1, 0}, .51f);  // they stand 22 m apart: a wider cone runs together into one brown floor
    bulbs.clear();
  }  // farther away lampGlow in the shaders takes over

  void programs(const std::function<void(float)> &show) {
    static const char *fam[FM_N] = {"P_BASE", "P_GROUND", "P_WALL", "P_RICH", "P_LAND", "P_CUT", "P_PANE", "P_RIVER", "P_SHELL", "P_TRIM", "P_PROP", "P_PIER", "P_FIBRE"};
    for (int f = 0; f < FM_N; f++) {
      std::string d = std::string("#define COLOUR\n#define ") + fam[f] + "\n" + (f == FM_CUT ? LEAF_GLSL : "");
      if (f==FM_PIER || f==FM_FIBRE) d+="#define P_BASE\n";
      if (f==FM_BASE) d+="#define P_ACTOR\n";
      if (f==FM_SHELL || f==FM_TRIM || f==FM_PROP) d+="#define P_BASE\n";
      if (f==FM_BASE || f==FM_PIER || f==FM_FIBRE || f==FM_TRIM || f==FM_PROP || f==FM_SHELL || f==FM_CUT) d+=pierFilm;
      scene[f] = makeProg(fam[f], VS_SCENE, FS_SCENE, d);
      if (f != FM_PANE) low[f] = makeProg(fam[f], VS_SCENE, FS_SCENE, d + "#define LOW\n#define MIRROR\n");
      show(.1f + .05f * (f + 1));
    }
    depth = makeProg("depth", VS_SCENE, "void main(){}", "#define SOLID_DEPTH\n", false, false);
    depthCut = makeProg("depth cut-out", VS_SCENE, FS_DEPTH, std::string("#define CUTDEPTH\n") + LEAF_GLSL, false, false);
    sky = makeProg("sky", VS_FULL, FS_SKY);
    part = makeProg("particles", VS_PART, FS_PART, "", true);
    rainP = makeProg("rain", VS_RAIN, FS_RAIN, "", true);
    linz = makeProg("depth resolve", VS_FULL, FS_LINZ, gMetal?"#define DEPTH_ZERO\n":"");
    ssr = makeProg("reflections", VS_FULL, FS_SSR);
    ssrMix = makeProg("reflection mix", VS_FULL, FS_SSRMIX);
    air = makeProg("air light", VS_FULL, FS_AIR);
    airMix = makeProg("air over the picture", VS_FULL, FS_AIRMIX);
    copy = makeProg("copy", VS_FULL, FS_COPY);
    meter = makeProg("exposure meter", VS_FULL, FS_METER);
    ao = makeProg("ao", VS_FULL, FS_AO, HELD_Z);
    vel = makeProg("motion", VS_FULL, FS_VEL, HELD_Z);
    // This pass writes only a depth mask over a cleared mirror. Reading
    // colour here used an unbound sampler during the first frame.
    holes = makeProg("puddle mirror openings", VS_HOLES, "out vec4 o; void main(){ o=vec4(0.); }", "", true);
    velBox = makeProg("motion of things", VS_BOX, FS_VEL, HELD_Z);
    taa = makeProg("smoothing over time", VS_FULL, FS_TAA, gMetal ? HELD_Z "#define QUAD_DEPTH\n" : HELD_Z);
    smear = makeProg("motion blur", VS_FULL, FS_SMEAR, HELD_Z);
    blur = makeProg("blur", VS_FULL, FS_BLUR);
    down = makeProg("down", VS_FULL, FS_DOWN);
    up = makeProg("up", VS_FULL, FS_UP);
    post = makeProg("post", VS_FULL, FS_POST, gMetal?"#define DEPTH_ZERO\n":"");
    ui = makeProg("ui", VS_UI, FS_UI, "", false, false);
  }
  // GRIDLOCK_SHADERS=src/renderer.h: the shaders are read from there again whenever the file is saved, while the game runs. A mistake is reported and changes nothing.
  void watchShaders() {
    static const char *file = getenv("GRIDLOCK_SHADERS");
    static time_t was = 0;
    struct stat st;
    if (!file || stat(file, &st) || st.st_mtime == was) return;
    was = st.st_mtime;  // a copy that differs from the start is taken over at once
#define SHADER(x) {#x, &x}
    static const std::pair<const char *, const char **> ALL[] = {SHADER(GLSL_COMMON), SHADER(VS_SCENE), SHADER(LEAF_GLSL), SHADER(FS_SCENE), SHADER(FS_DEPTH), SHADER(VS_FULL), SHADER(FS_SKY), SHADER(VS_PART), SHADER(FS_PART), SHADER(VS_RAIN), SHADER(FS_RAIN), SHADER(FS_LINZ),
                                                                 SHADER(FS_SSR), SHADER(FS_SSRMIX), SHADER(FS_AIR), SHADER(FS_COPY), SHADER(FS_METER), SHADER(FS_AO), SHADER(FS_BLUR), SHADER(FS_DOWN), SHADER(FS_UP), SHADER(FS_POST), SHADER(VS_UI), SHADER(FS_UI)};
#undef SHADER
    const std::string src = slurp(file);
    static std::deque<std::string> kept;  // the programs' sources have to stay where they are
    std::vector<std::pair<const char **, const char *>> old;
    for (auto &q : ALL) {
      const std::string head = std::string("*") + q.first + " = R\"GLSL(";
      const size_t a = src.find(head), e = src.find(")GLSL\"", a);
      if (a == std::string::npos || e == std::string::npos) continue;
      const std::string s = src.substr(a + head.size(), e - a - head.size());
      if (s == *q.second) continue;
      old.push_back({q.second, *q.second});
      kept.push_back(s);
      *q.second = kept.back().c_str();
    }
    if (old.empty()) return;
    // shortcut: every program is made again and the old ones are not freed; fine for an afternoon of trying out
    const Renderer *me = this;
    Prog *all[] = {&depth, &depthCut, &sky, &part, &rainP, &linz, &ssr, &ssrMix, &air, &airMix, &copy, &meter, &ao, &blur, &down, &up, &post, &ui};
    std::vector<Prog> had;
    for (Prog *p : all) had.push_back(*p);
    for (int f = 0; f < FM_N; f++) had.push_back(me->scene[f]), had.push_back(me->low[f]);
    gShaderTrial = 1;
    programs([](float) {});
    const bool bad = gShaderTrial == 2;
    gShaderTrial = 0;
    fprintf(stderr, "shaders %s\n", bad ? "not changed" : "read again");
    if (!bad) return;
    for (auto &q : old) *q.first = q.second;
    size_t k = 0;
    for (Prog *p : all) *p = had[k++];
    for (int f = 0; f < FM_N; f++) scene[f] = had[k++], low[f] = had[k++];
  }

  void init(const std::function<void(float)> &show) {  // show: told now and then how far it has come, 0 .. 1 of the whole start
    programs(show);
    glGenVertexArrays(1, &emptyVao);
    makeGrain();
    makeWear();
    makeWaves();
    makeLeaves();
    makePeople();
    makeFine();
    makeHero();
    glGenBuffers(1, &ubo);
    glGenBuffers(1, &ivb);
    auto depthArray = [&](GLuint &t, GLuint *fb, int n, bool cmp) {
      glGenTextures(1, &t);
      glBindTexture(GL_TEXTURE_2D_ARRAY, t);
      glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_DEPTH_COMPONENT32F, SM, SM, n, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
      GLenum f = cmp ? GL_LINEAR : GL_NEAREST;
      glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, f);
      glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, f);
      glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
      glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
      if (cmp) {
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
      }
      glGenFramebuffers(n, fb);
      for (int i = 0; i < n; i++) {
        glBindFramebuffer(GL_FRAMEBUFFER, fb[i]);
        glFramebufferTextureLayer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, t, 0, i);
        glDrawBuffer(GL_NONE);
        glReadBuffer(GL_NONE);
        glClear(GL_DEPTH_BUFFER_BIT);
      }
    };
    depthArray(smTex, smFb, CASC + 1, true);
    depthArray(keepTex, keepFb, 3, false);
    roofTex = makeTex(512, 512, GL_DEPTH_COMPONENT24, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr, false);
    glGenFramebuffers(1, &roofFb);
    glBindFramebuffer(GL_FRAMEBUFFER, roofFb);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, roofTex, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    defs.resize(DMAX * (LN + 1));
    defTex = makeTex(LN + 1, defRows(), GL_RGBA32F, GL_RGBA, GL_FLOAT, nullptr);  // bend uses exact texels, blades interpolate
    lDat = makeTex(3, LMAX, GL_RGBA32F, GL_RGBA, GL_FLOAT, nullptr, false);
    lIdx = makeTex(GRID * 4, GRID, GL_RGBA16UI, GL_RGBA_INTEGER, GL_UNSIGNED_SHORT, nullptr, false);
    glGenVertexArrays(1, &partVao);
    glGenBuffers(1, &partVb);
    glBindVertexArray(partVao);
    glBindBuffer(GL_ARRAY_BUFFER, partVb);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, 0, sizeof(PartV), (void *)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 4, GL_UNSIGNED_BYTE, 1, sizeof(PartV), (void *)16);
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, 0, sizeof(PartV), (void *)20);
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 2, GL_FLOAT, 0, sizeof(PartV), (void *)28);
    glGenVertexArrays(1, &uiVao);
    glGenBuffers(1, &uiVb);
    glBindVertexArray(uiVao);
    glBindBuffer(GL_ARRAY_BUFFER, uiVb);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, 0, 32, (void *)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, 0, 32, (void *)8);
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 4, GL_FLOAT, 0, 32, (void *)16);
  }
  void makeNoise() {  // R,G: tiling fbm   B: fine grain   A: fbm for cracks
    const int N = 512;
    std::vector<uint16_t> px(N * N * 4);
    Rng r(5);
    std::vector<float> g(N * N * 4);
    auto b16 = [](float v) { return (uint16_t)(sat(v) * 65535 + .5f); };  // 16 bits, or the broad layers would show steps
    auto layer = [&](int ch, int f, float amp) {
      std::vector<float> l(f * f);
      for (auto &v : l) v = r.f();
      for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++) {
          float u = (float)x * f / N, v = (float)y * f / N;
          int a = (int)u, b = (int)v;
          u -= a;
          v -= b;
          u = u * u * (3 - 2 * u);
          v = v * v * (3 - 2 * v);
          float t = lerp(lerp(l[b * f + a], l[b * f + (a + 1) % f], u), lerp(l[(b + 1) % f * f + a], l[(b + 1) % f * f + (a + 1) % f], u), v);
          g[(y * N + x) * 4 + ch] += t * amp;
        }
    };
    for (int c : {0, 1, 3}) {
      float a = .5f;
      for (int f = 8; f <= 256; f *= 2) {
        layer(c, f, a);
        a *= .5f;
      }
    }
    for (int i = 0; i < N * N; i++) {
      for (int c : {0, 1, 3}) px[i * 4 + c] = b16((g[i * 4 + c] / .984f - .5f) * 1.5f + .5f);
    }
    std::vector<float> w(N * N), b(N * N);
    for (auto &v : w) v = r.f() - .5f;  // grain with its low frequencies removed, so tiling never shows as bands
    for (int pass = 0; pass < 2; pass++) {
      const auto &src = pass ? b : w;
      std::vector<float> t(N * N);
      for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++) {
          float sum = 0;
          for (int k = -3; k <= 3; k++) sum += pass ? src[((y + k) & (N - 1)) * N + x] : src[y * N + ((x + k) & (N - 1))];
          t[y * N + x] = sum / 7;
        }
      b.swap(t);
    }
    for (int i = 0; i < N * N; i++) px[i * 4 + 2] = b16(w[i] - b[i] + .5f);
    // A surface generally asks for one noise component at a time. Store
    // them as R16 planes so an 8x anisotropic fetch uses a quarter of the
    // texel bytes. Keep the packed version for ink.h and its RGBA lookups.
    glGenTextures(1,&noisePlanes);
    glBindTexture(GL_TEXTURE_2D_ARRAY,noisePlanes);
    glTexImage3D(GL_TEXTURE_2D_ARRAY,0,GL_R16,N,N,3,0,GL_RED,GL_UNSIGNED_SHORT,nullptr);
    std::vector<uint16_t> plane(N*N);
    for(int k=0;k<3;k++){
      for(int i=0;i<N*N;i++) plane[i]=px[i*4+k];
      glTexSubImage3D(GL_TEXTURE_2D_ARRAY,0,0,0,k,N,N,1,GL_RED,GL_UNSIGNED_SHORT,plane.data());
    }
    glGenerateMipmap(GL_TEXTURE_2D_ARRAY);
    glTexParameteri(GL_TEXTURE_2D_ARRAY,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
    glTexParameterf(GL_TEXTURE_2D_ARRAY,GL_TEXTURE_MAX_ANISOTROPY_EXT,8);
    noise = makeTex(N, N, GL_RGBA16, GL_RGBA, GL_UNSIGNED_SHORT, px.data(), true, GL_REPEAT);
    mips();
  }
  // The fine grain of surfaces, one tiling picture each: R,G slope, B how rough, A how open to light. 0 plaster and stone, 1 weave, 2 wood, 3 worked metal, 4
  // gravel, 5 turf, 6 rubber and leather, 7 rock. GRAIN in the scene shader says who wears which, and how large.
  void makeGrain() {
    const int N = 256, K = 8;
    static const float DEEP[K] = {1.6f, 1.5f, 1.1f, .55f, 2.6f, 2.4f, 1.2f, 2.8f};
    std::vector<uint8_t> px((size_t)N * N * 4 * K);
    inParallel(K, [&](int k) {
      auto hash = [&](int x, int y, int s) {
        uint32_t h = (uint32_t)x * 374761393u + (uint32_t)y * 668265263u + (uint32_t)(s + k * 31) * 2246822519u;
        h = (h ^ h >> 13) * 1274126177u;
        return ((h ^ h >> 16) & 65535) / 65535.f;
      };
      auto vn = [&](float u, float v, int a, int b, int s) {  // smooth noise with a cells across and b down
        u *= a, v *= b;
        const int x = (int)floorf(u), y = (int)floorf(v);
        float f = u - x, g = v - y;
        f = f * f * (3 - 2 * f), g = g * g * (3 - 2 * g);
        auto at = [&](int i, int j) { return hash((i % a + a) % a, (j % b + b) % b, s); };
        return lerp(lerp(at(x, y), at(x + 1, y), f), lerp(at(x, y + 1), at(x + 1, y + 1), f), g);
      };
      auto cells = [&](float u, float v, int a, float &second) {  // distance to the nearest of scattered points, and to the next
        u *= a, v *= a;
        const int x = (int)floorf(u), y = (int)floorf(v);
        float n = 9;
        second = 9;
        for (int j = -1; j <= 1; j++)
          for (int i = -1; i <= 1; i++) {
            const int X = (x + i + a) % a, Y = (y + j + a) % a;
            const float d = hypotf(x + i + hash(X, Y, 1) - u, y + j + hash(X, Y, 2) - v);
            if (d < n) second = n, n = d;
            else second = std::min(second, d);
          }
        return n;
      };
      std::vector<float> h(N * N);
      for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++) {
          const float u = (x + .5f) / N, v = (y + .5f) / N;
          float &o = h[y * N + x], f2;
          if (k == 0) o = .30f * vn(u, v, 7, 7, 1) + .25f * vn(u, v, 30, 30, 2) + .22f * vn(u, v, 90, 90, 3) - .5f * smooth(.74f, .92f, vn(u, v, 42, 42, 4));
          else if (k == 1) {
            const float a = u * 32, b = v * 32;
            const bool over = ((int)a + (int)b) & 1;
            const float p = a - floorf(a), q = b - floorf(b), c = over ? p : q, l = over ? q : p;
            o = sqrtf(std::max(0.f, 1 - 4 * (c - .5f) * (c - .5f))) * (.55f + .45f * sinf(PI * l)) * .8f + .2f * vn(u, v, 128, 128, 1);
          } else if (k == 2) o = .55f * vn(u, v + .02f * vn(u, v, 3, 3, 5), 3, 44, 1) + .30f * vn(u, v, 7, 120, 2) - .3f * smooth(.78f, .95f, vn(u, v, 14, 128, 3));
          else if (k == 3) o = .35f * vn(u, v, 26, 26, 1) + .20f * vn(u, v, 5, 128, 2) - .5f * smooth(.93f, .99f, vn(u, v, 4, 110, 3)) - .4f * smooth(.95f, .99f, vn(v, u, 5, 90, 4));
          else if (k == 4) {
            const float d = cells(u, v, 26, f2);
            o = sqrtf(sat(1 - d * d * 1.5f)) * (.7f + .3f * vn(u, v, 26, 26, 5)) + .1f * vn(u, v, 128, 128, 6);
          } else if (k == 5) o = .25f * vn(u, v, 9, 9, 1) + .1f * vn(u, v, 128, 128, 2);
          else if (k == 6) {
            const float d = cells(u, v, 34, f2);
            o = smooth(.02f, .24f, f2 - d) * .7f + .15f * vn(u, v, 100, 100, 3);
          } else {
            float a = .5f;
            o = 0;
            for (int f = 4; f <= 128; f *= 2, a *= .56f) o += a * (1 - fabsf(2 * vn(u, v, f, f, f) - 1));
          }
        }
      if (k == 5) {  // blades, one over the other
        Rng r(77);
        for (int i = 0; i < 2600; i++) {
          const float a = r.r(0, TAU), L = r.r(10, 30), w = r.r(1.f, 2.1f), top = r.r(.35f, 1), cx = r.r(0, N), cy = r.r(0, N), bow = r.r(-.03f, .03f);
          for (float t = 0; t < L; t += .5f)
            for (float q = -w; q <= w; q += .5f) {
              const float d = a + bow * t, X = cx + cosf(d) * t - sinf(d) * q, Y = cy + sinf(d) * t + cosf(d) * q;
              float &o = h[((int)floorf(Y) & (N - 1)) * N + ((int)floorf(X) & (N - 1))];
              o = std::max(o, top * (.45f + .55f * t / L) * (1 - .5f * fabsf(q) / w));
            }
        }
      }
      float mean = 0, lo = 1e9f, hi = -1e9f;
      for (float q : h) mean += q / h.size(), lo = std::min(lo, q), hi = std::max(hi, q);
      for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++) {
          auto at = [&](int i, int j) { return h[((y + j) & (N - 1)) * N + ((x + i) & (N - 1))]; };
          const float t = (at(0, 0) - lo) / (hi - lo);
          const vec3 n = norm(vec3{(at(-1, 0) - at(1, 0)) * DEEP[k], (at(0, -1) - at(0, 1)) * DEEP[k], 1});
          uint8_t *o = &px[((size_t)k * N * N + y * N + x) * 4];
          o[0] = MB::b8(n.x * .5f + .5f), o[1] = MB::b8(n.y * .5f + .5f);
          o[2] = MB::b8(.5f + (vn((x + .5f) / N, (y + .5f) / N, 11, 11, 9) - .5f) * .7f + (.5f - t) * .3f);
          o[3] = MB::b8(.5f + (at(0, 0) - mean) / (hi - lo) * .9f);
        }
    });
    // Four 256px meadow views, shared with the cabin glazing material.
    static_assert(sizeof fieldGlass==N*N*4*4 && K==8);
    glGenTextures(1, &mat_);
    glBindTexture(GL_TEXTURE_2D_ARRAY, mat_);
    for (int l = 0, n = N; n; l++, n /= 2) glTexImage3D(GL_TEXTURE_2D_ARRAY, l, GL_RGBA8, n, n, K+4, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    for(int k=0;k<4;k++)
      glTexSubImage3D(GL_TEXTURE_2D_ARRAY,0,0,0,K+k,N,N,1,GL_RGBA,GL_UNSIGNED_BYTE,fieldGlass+k*N*N*4);
    for (int k = 0; k < K; k++) glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, k, N, N, 1, GL_RGBA, GL_UNSIGNED_BYTE, &px[(size_t)k * N * N * 4]);
    glGenerateMipmap(GL_TEXTURE_2D_ARRAY);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameterf(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAX_ANISOTROPY_EXT, 4);
  }
  void makeWear() {  // tiling road wear, 12 m across.  R: cracks  G: tar sealant  B: alligator cracking  A: drips
    const int N = 2048;
    const float S = N / 12.f;
    std::vector<uint8_t> px((size_t)N * N * 4, 0);
    Rng r(41);
    auto dab = [&](float x, float y, float rad, int ch, float v) {
      int q = (int)ceilf(rad + .5f), ix = (int)floorf(x), iy = (int)floorf(y);
      for (int j = -q; j <= q; j++)
        for (int i = -q; i <= q; i++) {
          float dx = ix + i + .5f - x, dy = iy + j + .5f - y, a = sat(rad + .5f - sqrtf(dx * dx + dy * dy)) * v;
          uint8_t &o = px[((size_t)((iy + j) & (N - 1)) * N + ((ix + i) & (N - 1))) * 4 + ch];
          o = std::max(o, MB::b8(a));
        }
    };
    std::function<void(float, float, float, float, float, int)> crack = [&](float x, float y, float dir, float L, float w,
                                                                            int depth) {  // jagged walk with side branches, tapering out
      float a = dir, k = 1;
      for (float s = 0; s < L; s += 1) {
        if (r.chance(.22f)) a += r.r(-.75f, .75f);
        a += (dir - a) * .07f;
        dir += r.r(-.012f, .012f);
        if (r.chance(.03f)) k = r.r(.35f, 1.25f);
        x += cosf(a);
        y += sinf(a);
        dab(x, y, w * k * (1 - .7f * s / L), 0, .95f);
        if (depth < 2 && r.chance(.0035f)) crack(x, y, dir + (r.chance(.5f) ? 1 : -1) * r.r(.5f, 1.3f), L * r.r(.10f, .32f), w * .75f, depth + 1);
      }
    };
    for (int i = 0; i < 17; i++) crack(r.r(0, N), r.r(0, N), (r.chance(.6f) ? 0 : PI / 2) + r.r(-.35f, .35f), S * r.r(2.5f, 9), r.r(.7f, 1.35f), 0);
    for (int i = 0; i < 7; i++) {
      float x = r.r(0, N), y = r.r(0, N), d = r.r(0, TAU), a = d, w = r.r(3.2f, 4.6f), k = 1, L = S * r.r(2, 6);
      for (float s = 0; s < L; s += 1.5f) {
        a += r.r(-.09f, .09f) + (d - a) * .012f;
        k = clampf(k + r.r(-.05f, .05f), .7f, 1.25f);
        x += cosf(a) * 1.5f;
        y += sinf(a) * 1.5f;
        dab(x, y, w * k * smooth(0, 30, std::min(s, L - s)), 1, 1);
      }
    }
    const int C = 80;
    std::vector<vec2> P(C * C);
    for (int i = 0; i < C * C; i++) P[i] = {(i % C + r.r(.12f, .88f)) * N / C, (i / C + r.r(.12f, .88f)) * N / C};
    for (int j = 0; j < C; j++)
      for (int i = 0; i < C; i++)
        for (int e = 0; e < 2; e++) {
          if (r.chance(.13f)) continue;
          int i2 = i + (e == 0), j2 = j + (e == 1);
          vec2 a = P[j * C + i], b = P[(j2 % C) * C + i2 % C];
          if (i2 == C) b.x += N;
          if (j2 == C) b.y += N;
          vec2 m = (a + b) * .5f + vec2{r.r(-4, 4), r.r(-4, 4)};
          float w = r.r(.45f, 1.0f);
          for (int h = 0; h < 2; h++) {
            vec2 u = h ? m : a, v = h ? b : m;
            float L = len(v - u);
            for (float s = 0; s < L; s += 1) {
              vec2 q = u + (v - u) * (s / L);
              dab(q.x, q.y, w, 2, .9f);
            }
          }
        }
    for (int i = 0; i < 34; i++) {
      float x = r.r(0, N), y = r.r(0, N), sp = r.r(8, 60);
      for (int k = r.i(26) + 4; k > 0; k--) {
        float a = r.r(0, TAU), d = sp * r.f();
        dab(x + cosf(a) * d, y + sinf(a) * d, r.r(.8f, 5.5f) * (1 - .6f * d / sp), 3, r.r(.25f, .8f));
      }
    }
    wear = makeTex(N, N, GL_RGBA8, GL_RGBA, GL_UNSIGNED_BYTE, px.data(), true, GL_REPEAT);
    mips();
  }
  void makeWaves() {  // tiling wind waves. RG: slope  B: slope squared, so that mip levels know how rough the water inside a pixel is  A: height
    const int N = 256;
    std::vector<float> g((size_t)N * N * 4, 0);
    Rng r(99);
    struct Wv {
      int a, b;
      float ph, amp;
    };
    std::vector<Wv> w;
    for (int i = 0; i < 46; i++) {
      float k = 1.5f * powf(1.075f, (float)i), t = r.r(-1.15f, 1.15f);
      Wv q{(int)lrintf(k * cosf(t)), (int)lrintf(k * sinf(t)), r.r(0, TAU), 0};
      float kk = sqrtf((float)(q.a * q.a + q.b * q.b));
      if (kk < 1) continue;
      q.amp = .085f / (kk * powf(kk, .12f));
      w.push_back(q);
    }
    std::vector<float> sn(N), cs(N);
    for (int i = 0; i < N; i++) {
      sn[i] = sinf(TAU * i / N);
      cs[i] = cosf(TAU * i / N);
    }
    for (auto &q : w) {
      float sp = sinf(q.ph), cp = cosf(q.ph);
      for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++) {
          int k = ((q.a * x + q.b * y) % N + N) % N;
          float s = sn[k] * cp + cs[k] * sp, c = cs[k] * cp - sn[k] * sp;
          float *o = &g[((size_t)y * N + x) * 4];
          o[0] += q.amp * q.a * c;
          o[1] += q.amp * q.b * c;
          o[3] += q.amp * s;
        }
    }
    for (size_t i = 0; i < g.size(); i += 4) {
      g[i + 2] = g[i] * g[i] + g[i + 1] * g[i + 1];
      g[i + 3] = sat(g[i + 3] * 1.4f + .5f);
    }
    wave = makeTex(N, N, GL_RGBA16F, GL_RGBA, GL_FLOAT, g.data(), true, GL_REPEAT);
    mips();
  }
  // Colours are half of what they are on average, ready to be painted; alpha is relief, or cover for hair. Without the files: one grey texel.
  // Four by four pixels in 16 bytes, a quarter of the memory. ImageIO writes the rows from the bottom up, so it gets them that way.
  static std::vector<uint8_t> astc(const std::vector<uint8_t> &px, int n) {
    std::vector<uint8_t> up(px.size()), out;
    for (int y = 0; y < n; y++) memcpy(&up[(size_t)y * n * 4], &px[(size_t)(n - 1 - y) * n * 4], n * 4);
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGDataProviderRef from = CGDataProviderCreateWithData(nullptr, up.data(), up.size(), nullptr);
    CGImageRef im = CGImageCreate(n, n, 8, 32, n * 4, cs, (CGBitmapInfo)kCGImageAlphaLast, from, nullptr, false, kCGRenderingIntentDefault);
    CFMutableDataRef d = CFDataCreateMutable(nullptr, 0);
    if (CGImageDestinationRef to = CGImageDestinationCreateWithData(d, CFSTR("org.khronos.astc"), 1, nullptr)) {
      const int size = 0x44;
      CFNumberRef v = CFNumberCreate(nullptr, kCFNumberIntType, &size);
      const void *k[] = {CFSTR("kCGImagePropertyASTCBlockSize")}, *w[] = {v};
      CFDictionaryRef how = CFDictionaryCreate(nullptr, k, w, 1, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
      CGImageDestinationAddImage(to, im, how);
      if (CGImageDestinationFinalize(to) && CFDataGetLength(d) == (CFIndex)n * n + 16) out.assign(CFDataGetBytePtr(d) + 16, CFDataGetBytePtr(d) + 16 + n * n);
      CFRelease(how), CFRelease(v), CFRelease(to);
    }
    CFRelease(d), CGImageRelease(im), CGDataProviderRelease(from), CGColorSpaceRelease(cs);
    return out;
  }
  // The pictures seen from close by, assets/fine_NN.jpg with their alpha in fine_NNa.jpg: skin, cloth, weapons, ground and walls (tools/skin.py, guns.py, surfaces.py).
  template <class F>
  static void makeArray(GLuint &tex, int K, int hiN, int loN, const char *label, F &&pic) {
    const auto T0 = std::chrono::steady_clock::now();
    uint64_t ram = 0;
    size_t sz = sizeof ram;
    sysctlbyname("hw.memsize", &ram, &sz, nullptr, 0);
    const bool pack = gMetal && K && !astc(std::vector<uint8_t>(16 * 16 * 4, 128), 16).empty();
    const int N = pack ? (ram > 9ull << 30 ? hiN : loN) : 512, L = pack ? (int)log2f(N) - 1 : 1;  // the smallest is one block
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D_ARRAY, tex);
    if (pack) glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAX_LEVEL, L - 1);
    for (int l = 0, n = K ? N : 1; n && (l < L || !pack); l++, n /= 2) glTexImage3D(GL_TEXTURE_2D_ARRAY, l, pack ? GL_FINE : GL_RGBA8, n, n, std::max(K, 1), 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameterf(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAX_ANISOTROPY_EXT, 8);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    std::vector<std::pair<int, std::vector<uint8_t>>> plain;
    std::mutex one;
    inParallel(K, [&](int k) {
      std::vector<uint8_t> px = pic(k, 0, N);
      {  // Release the alpha plane before packing the mip chain.
        const auto al = pic(k, 1, N);
        for (int i = 0; i < N * N; i++) px[i * 4 + 3] = 128 + al[i * 4 + 1] / 2;
      }
      for (int l = 0, n = N; l < L; l++, n /= 2) {
        if (l) {
          std::vector<uint8_t> q((size_t)n * n * 4);
          for (int y = 0; y < n; y++)
            for (int x = 0; x < n; x++)
              for (int c = 0; c < 4; c++) {
                const uint8_t *s = &px[((size_t)y * 2 * n + x) * 8 + c];
                q[((size_t)y * n + x) * 4 + c] = (uint8_t)((s[0] + s[4] + s[n * 8] + s[n * 8 + 4] + 2) / 4);
              }
          px.swap(q);
        }
        const std::vector<uint8_t> z = pack ? astc(px, n) : std::vector<uint8_t>();
        std::lock_guard<std::mutex> g(one);
        if (pack && !z.empty()) gfxBlocks(l, k, n, z.data());
        if (!pack) plain.push_back({k, std::move(px)});
      }
    }, N >= 4096 || ram <= (9ull << 30) ? 4 : K);  // bound concurrent RGBA decodes
    for (auto &q : plain) glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, q.first, N, N, 1, GL_RGBA, GL_UNSIGNED_BYTE, q.second.data());
    fprintf(stderr, "%s %d x %d (%s), %d ms\n", label, N, N, pack ? "ASTC" : "RGBA", (int)std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - T0).count());
    if (!pack) glGenerateMipmap(GL_TEXTURE_2D_ARRAY);
  }
  void makeFine() {
    int K = 0;
    char f[32];
    while (snprintf(f, sizeof f, "fine_%02d.jpg", K), !access(assetPath(f).c_str(), R_OK)) K++;
    makeArray(fine, K, 2048, 1024, "fine", [](int k, int alpha, int N) {
      char p[32];
      snprintf(p, sizeof p, alpha ? "fine_%02da.jpg" : "fine_%02d.jpg", k);
      return jpeg(assetPath(p), N);
    });
  }
  void makeHero() {
    makeArray(hero, 10, 4096, 2048, "hero", [](int k, int alpha, int N) {
      return jpegOf(std::string((const char *)HERO_PIC[k][alpha].p, HERO_PIC[k][alpha].n), N);
    });
  }
  void makePeople() {
    uint64_t ram = 0;
    size_t sz = sizeof ram;
    sysctlbyname("hw.memsize", &ram, &sz, nullptr, 0);
    const int N = ram > 9ull << 30 ? 1024 : 512;  // 160 MB of pictures, or 40 on a Mac with 8 GB
    int K = 0;
    char f[32];
    auto name = [&](int k, const char *e) { return snprintf(f, sizeof f, "people_%02d%s.jpg", k, e), assetPath(f); };
    while (!access(name(K, "a").c_str(), R_OK)) K++;
    std::vector<std::vector<uint8_t>> px(K);
    inParallel(K, [&](int k) {
      char a[32], b[32];
      snprintf(a, sizeof a, "people_%02d.jpg", k), snprintf(b, sizeof b, "people_%02da.jpg", k);
      std::vector<uint8_t> al = jpeg(assetPath(b), N);
      px[k] = jpeg(assetPath(a), N);
      if (k==10) bloodCall<grid_jersey_border>(px[k].data(),px[k].size(),N);
      for (int i = 0; i < N * N; i++) px[k][i * 4 + 3] = al[i * 4 + 1];
    });
    glGenTextures(1, &people);
    glBindTexture(GL_TEXTURE_2D_ARRAY, people);
    const int n0 = K ? N : 1;
    for (int l = 0, n = n0; n; l++, n /= 2) glTexImage3D(GL_TEXTURE_2D_ARRAY, l, GL_SRGB8_ALPHA8, n, n, std::max(K, 1), 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameterf(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAX_ANISOTROPY_EXT, 4);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    for (int k = 0; k < K; k++) glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, k, N, N, 1, GL_RGBA, GL_UNSIGNED_BYTE, px[k].data());
    glGenerateMipmap(GL_TEXTURE_2D_ARRAY);
  }
  void makeLeaves() {  // R: light and shade on each leaf  G: its hue  B: how near the front it lies  A: cover. See LEAF_GLSL for the layers
    const int N = 512, K = 5;
    std::vector<vec4> px((size_t)N * N);
    std::vector<uint8_t> out;
    glGenTextures(1, &leaf);
    glBindTexture(GL_TEXTURE_2D_ARRAY, leaf);
    for (int l = 0, n = N; n; l++, n /= 2) glTexImage3D(GL_TEXTURE_2D_ARRAY, l, GL_RGBA8, n, n, K, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameterf(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAX_ANISOTROPY_EXT, 4);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    for (int k = 0; k < K; k++) {
      Rng r(77 + k);
      std::fill(px.begin(), px.end(), vec4{0, 0, 0, 0});
      auto one = [&](float cx, float cy, float a, float L, float w, float tone, float hue,
                     float front) {  // a pointed oval from its stalk at (cx, cy), one half in shade, with a pale midrib
        cx *= N;
        cy *= N;
        L *= N;
        w *= N;
        float c = cosf(a), s = sinf(a);
        int x0 = (int)floorf(cx + std::min(0.f, c * L) - w), x1 = (int)ceilf(cx + std::max(0.f, c * L) + w), y0 = (int)floorf(cy + std::min(0.f, s * L) - w),
            y1 = (int)ceilf(cy + std::max(0.f, s * L) + w);
        for (int y = y0; y <= y1; y++)
          for (int x = x0; x <= x1; x++) {
            float dx = x + .5f - cx, dy = y + .5f - cy, u = (dx * c + dy * s) / L, v = dy * c - dx * s;
            if (u <= 0 || u >= 1) continue;
            float cov = sat(w * powf(sinf(PI * powf(u, .72f)), .85f) - fabsf(v) + .5f);
            if (cov <= 0) continue;
            vec4 &o = px[(size_t)(y & (N - 1)) * N + (x & (N - 1))];
            float t = tone * (v > 0 ? 1.f : .74f) * (1 + .22f * sat(1 - fabsf(v) / (w * .16f + .4f)) - .12f * u);
            o = {lerp(o.x, t, cov), lerp(o.y, hue, cov), lerp(o.z, front, cov), std::max(o.w, cov)};
          }
      };
      auto twig = [&](int stems, int nodes, float size, float R0) {  // stems that fork from the middle, leaves in pairs along them, and air in between
        for (int i = 0; i < stems; i++) {
          float a = TAU * i / stems + r.r(-.25f, .25f), x = .5f, y = .5f, bow = r.r(-.10f, .10f), hue = r.f();
          const float L = R0 * r.r(.62f, 1.f) / nodes;
          for (int j = 0; j < nodes; j++, a += bow + r.r(-.12f, .12f)) {
            one(x, y, a, L * 1.35f, .0030f, .20f, .9f, .1f);
            x += cosf(a) * L, y += sinf(a) * L;
            if (j < nodes / 4) continue;
            for (float o : {-1.f, 1.f}) {
              const float k_ = size * r.r(.7f, 1.2f);
              if (r.chance(.90f)) one(x, y, a + o * r.r(.45f, 1.35f), k_, k_ * r.r(.22f, .34f), r.r(.34f, .95f), sat(lerp(hue, r.f(), .6f)), r.f());
            }
          }
          one(x, y, a, size, size * .3f, r.r(.5f, .95f), hue, 1);
        }
      };
      if (k == 0)
        twig(17, 17, .062f, .47f);
      else if (k == 1)
        twig(12, 11, .100f, .44f);
      else if (k == 2)
        for (int i = 0; i < 760; i++) {
          float q = .115f * r.r(.8f, 1.2f);
          one(r.f(), r.f(), r.r(0, TAU), q, q * r.r(.25f, .33f), r.r(.40f, .92f), r.f(), i / 760.f);
        }
      else if (k == 3)
        for (int c = 0; c < 46; c++) {
          float t = r.r(0, TAU), q = .37f * powf(r.f(), .55f), x = .5f + cosf(t) * q, y = .5f + sinf(t) * q, R0 = r.r(.055f, .095f),
                up = .62f + .30f * (y - .3f), h = r.f();
          for (int i = 0; i < 70; i++) {
            float a = r.r(0, TAU), d = R0 * sqrtf(r.f()), k_ = r.r(.026f, .038f);
            one(x + cosf(a) * d, y + sinf(a) * d, r.r(0, TAU), k_, k_ * .36f, sat(up + .34f * sinf(a) * d / R0 + r.r(-.12f, .12f)), lerp(h, r.f(), .4f),
                c / 46.f);
          }
        }  // y runs up a crown, so its top is lit and its underside dark
      else
        for (int i = 0; i < 17; i++) {
          float q = r.r(.13f, .20f);
          one(r.r(.14f, .86f), r.r(.14f, .86f), r.r(0, TAU), q, q * r.r(.27f, .36f), r.r(.45f, .92f), r.f(), 1);
        }
      vec4 mean{0, 0, 0, 0};
      float cov = 0;
      for (vec4 &q : px) {
        mean.x += q.x * q.w;
        mean.y += q.y * q.w;
        mean.z += q.z * q.w;
        mean.w += q.w;
        cov += q.w > .5f;
      }
      mean = {mean.x / mean.w, mean.y / mean.w, mean.z / mean.w, 0};
      cov /= N * N;
      std::vector<vec4> a = px, b;
      for (vec4 &q : a) q = {q.x * q.w, q.y * q.w, q.z * q.w, q.w};
      for (int l = 0, n = N; n; l++, n /= 2) {  // smaller copies keep the same share of cover, so that trees do not thin out with distance
        if (l) {
          b.assign((size_t)n * n, vec4{0, 0, 0, 0});
          for (int y = 0; y < n; y++)
            for (int x = 0; x < n; x++)
              for (int e = 0; e < 4; e++) {
                const vec4 &q = a[(size_t)(y * 2 + (e >> 1)) * n * 2 + x * 2 + (e & 1)];
                vec4 &o = b[(size_t)y * n + x];
                o = {o.x + q.x * .25f, o.y + q.y * .25f, o.z + q.z * .25f, o.w + q.w * .25f};
              }
          a.swap(b);
        }
        float lo = .5f, hi = 6;
        for (int i = 0; i < 12 && l; i++) {
          float m = (lo + hi) * .5f, c = 0;
          for (auto &q : a) c += q.w * m > .5f;
          (c / (n * n) < cov ? lo : hi) = m;
        }
        float sc = l ? lo : 1;
        out.resize((size_t)n * n * 4);
        for (int i = 0; i < n * n; i++) {
          const vec4 &q = a[i];
          float w = q.w > 1e-3f ? 1 / q.w : 0;
          vec4 o = w > 0 ? vec4{q.x * w, q.y * w, q.z * w, q.w * sc} : mean;
          out[i * 4] = MB::b8(o.x);
          out[i * 4 + 1] = MB::b8(o.y);
          out[i * 4 + 2] = MB::b8(o.z);
          out[i * 4 + 3] = MB::b8(o.w);
        }
        glTexSubImage3D(GL_TEXTURE_2D_ARRAY, l, 0, 0, k, n, n, 1, GL_RGBA, GL_UNSIGNED_BYTE, out.data());
      }
    }
  }
  // Height of the mirror plane: the street, the raised park or the fountain pool, whichever water is closest in view.
  float mirrorPlane(vec3 eye, vec3 fwd) const {
    float best = 1e9f, y = 0;
    for (auto &q : pud) {
      bool pool = q.r < .1f;
      float r = pool ? 3.2f : q.r, dx = std::max(0.f, fabsf(q.x - eye.x) - r), dz = std::max(0.f, fabsf(q.z - eye.z) - r * q.sq), d = dx * dx + dz * dz;
      if ((q.x - eye.x) * fwd.x + (q.z - eye.z) * fwd.z < -r) d += 900;
      if (d < best) {
        best = d;
        y = pool ? .42f : fabsf(q.z) < 6 ? 0.f : .14f;
      }
    }
    return y;
  }
  // Screen rectangle, in mirror-texture pixels, that covers the skate block's visible puddles. Returns false when there are none within sight.
  bool mirrorRect(const mat4 &VP, vec3 eye, int *rc) const {
    float x0 = 1, y0 = 1, x1 = -1, y1 = -1;
    Cull cu(VP, true);
    const bool pond = natureWater.radius>0;
    for (size_t j=0;j<(pond?1:pud.size());++j) {
      const auto q = pond ? Puddle{natureWater.p.x,natureWater.p.z,natureWater.radius,natureWater.aspect} : pud[j];
      bool pool = q.r < .1f;
      float r = pool ? 3.4f : q.r * 1.1f, y = pond ? natureWater.p.y : pool ? .42f : fabsf(q.z) < 6 ? 0.f : .14f, hz = pool ? r : r * q.sq;
      if ((!pond && (fabsf(q.x - eye.x) + fabsf(q.z - eye.z) > 95 || eye.y > 30)) || cu.out({q.x, y, q.z}, {r, .05f, hz})) continue;
      for (int i = 0; i < 4; i++) {
        vec3 p{q.x + (i & 1 ? r : -r), y, q.z + (i & 2 ? hz : -hz)};
        float w = VP.m[3] * p.x + VP.m[7] * p.y + VP.m[11] * p.z + VP.m[15];
        if (w < .2f) {
          x0 = y0 = -1;
          x1 = y1 = 1;
          break;
        }
        vec3 c = xform(VP, p) / w;
        x0 = std::min(x0, c.x);
        x1 = std::max(x1, c.x);
        y0 = std::min(y0, c.y);
        y1 = std::max(y1, c.y);
      }
    }
    x0 = clampf(x0 - .06f, -1, 1);
    y0 = clampf(y0 - .10f, -1, 1);
    x1 = clampf(x1 + .06f, -1, 1);
    y1 = clampf(y1 + .10f, -1, 1);
    if (x1 <= x0 || y1 <= y0) return false;
    rc[0] = (int)((x0 * .5f + .5f) * refl.w);
    rc[1] = (int)((y0 * .5f + .5f) * refl.h);
    rc[2] = (int)((x1 - x0) * .5f * refl.w) + 1;
    rc[3] = (int)((y1 - y0) * .5f * refl.h) + 1;
    return true;
  }
  static Target makeTarget(int w, int h, GLenum fmt, bool dep) {
    Target t;
    t.w = w;
    t.h = h;
    glGenFramebuffers(1, &t.fb);
    glBindFramebuffer(GL_FRAMEBUFFER, t.fb);
    t.tex = makeTex(w, h, fmt, GL_RGBA, GL_FLOAT, nullptr);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, t.tex, 0);
    if (dep) {
      t.depth = makeTex(w, h, GL_DEPTH_COMPONENT32F, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr, false);
      glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, t.depth, 0);
    }
    return t;
  }
  static void freeTarget(Target &t) {
    if (t.fb) {
      glDeleteFramebuffers(1, &t.fb);
      glDeleteTextures(1, &t.tex);
      if (t.depth) glDeleteTextures(1, &t.depth);
    }
    t = Target();
  }
  int samples = 0;  // per pixel. Low makes do with two, which the smoothing over time hides: a tenth less work on an M1
  void resize(int w, int h) {
    const int n = grade ? 4 : 2;
    if (w == W && h == H && n == samples) return;
    samples = n;
    W = w;
    H = h;
    if (msFb) {
      glDeleteFramebuffers(1, &msFb);
      glDeleteRenderbuffers(1, &msCol);
      glDeleteTextures(1, &msDep);
      if (zeroDepth) glDeleteTextures(1,&zeroDepth);
    }
    glGenFramebuffers(1, &msFb);
    glBindFramebuffer(GL_FRAMEBUFFER, msFb);
    glGenRenderbuffers(1, &msCol);
    glBindRenderbuffer(GL_RENDERBUFFER, msCol);
    if (!gMetal) glRenderbufferStorageMultisample(GL_RENDERBUFFER, samples, GL_RGBA16F, w, h);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, msCol);
    glGenTextures(1, &msDep);
    glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, msDep);
    if (!gMetal) glTexImage2DMultisample(GL_TEXTURE_2D_MULTISAMPLE, samples, GL_DEPTH_COMPONENT32F, w, h, GL_TRUE);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D_MULTISAMPLE, msDep,
                           0);
    // Both post shaders read sample zero only. The tiled resolve avoids
    // writing the other three depth values to unified memory each frame.
    if(gMetal) {
      zeroDepth=makeTex(w,h,GL_DEPTH_COMPONENT32F,GL_DEPTH_COMPONENT,GL_FLOAT,nullptr,false);
    }
    for (Target *t : {&hdr, &refl, &zT, &ssrT, &aoT, &aoB, &airT, &velT, &past[0], &past[1]}) freeTarget(*t);
    seen = -9;
    freeTarget(peripheral);
    for (auto &b : bloom) freeTarget(b);
    int hw = std::max(1, w / 2), hh = std::max(1, h / 2);
    hdr = makeTarget(w, h, GL_RGBA16F, false);
    if (gMetal) gfxSceneResolve(msFb, hdr.tex, zeroDepth, samples);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 5);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glGenerateMipmap(GL_TEXTURE_2D);
    airT = makeTarget(std::max(1, w / 2), std::max(1, h / 2), GL_RGBA16F, false);
    if (!eyeT.fb) eyeT = makeTarget(1, 1, GL_RGBA16F, false), lastHour = -9;
    refl = makeTarget(hw, hh, GL_RGBA16F, true);
    zT = makeTarget(hw, hh, GL_R32F, false);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    ssrT = makeTarget(hw, hh, GL_RGBA16F, false);
    aoT = makeTarget(hw, hh, GL_RGBA16F, false);
    aoB = makeTarget(hw, hh, GL_RGBA8, false);
    velT = makeTarget(hw, hh, GL_RG16F, false);
    for (Target &t : past) t = makeTarget(w, h, GL_RGBA16F, false);
    int bw = w / 2, bh = h / 2;
    for (auto &b : bloom) {
      bw = std::max(1, bw / 2);
      bh = std::max(1, bh / 2);
      b = makeTarget(bw, bh, GL_R11F_G11F_B10F, false);
    }
  }
  static void tex(int u, GLenum t, GLuint id) {
    glActiveTexture(GL_TEXTURE0 + u);
    glBindTexture(t, id);
  }
  static void common(Prog &p, vec3 cam, float w, float h) {
    p.use();
    p.v3("uCam", cam);
    p.v2("uRes", w, h);
  }
  void full(Target &t) {
    glBindFramebuffer(GL_FRAMEBUFFER, t.fb);
    glViewport(0, 0, t.w, t.h);
    glBindVertexArray(emptyVao);
  }

  // ---- light and weather of this moment -----------------------------------
  float lampK = 1;  // strength of the lamps against the sky
  void environment() {
    const auto orbit = bloodCall<grid_sky_orbits>(gEnv.hour);
    const float hr = orbit.hour, rain = sat(gEnv.rain), fog = sat(gEnv.fog), nt = orbit.night, grey = sat(rain * 1.4f);
    vec3 s = {orbit.solar_dir.x, orbit.solar_dir.y, orbit.solar_dir.z}, mo = {orbit.moon.x, orbit.moon.y, orbit.moon.z}, c[PA_N];
    float e = orbit.elevation, ex;
    const int NK = (int)(sizeof SKY / sizeof *SKY);
    int k = 1;
    while (k + 1 < NK && SKY[k].e < e) k++;
    float t = sat((e - SKY[k - 1].e) / (SKY[k].e - SKY[k - 1].e));
    for (int i = 0; i < PA_N; i++) c[i] = lerp(SKY[k - 1].c[i], SKY[k].c[i], t);
    ex = lerp(SKY[k - 1].exp, SKY[k].exp, t);
    auto lum = [](vec3 v) { return v.x * .25f + v.y * .66f + v.z * .09f; };
    // Blend all sky bands and direct light in one call per environment update.
    static_assert(PA_N == 16 && PA_SUN == 15);
    gridlock_SkyMix sky{};
    auto packSky = [](vec3 v) -> gridlock_SkyRGB { return {v.x, v.y, v.z}; };
    auto unpackSky = [](gridlock_SkyRGB v) -> vec3 { return {v.x, v.y, v.z}; };
    for (int i = 0; i < PA_N; ++i) sky.c[i] = packSky(c[i]);
    sky.ex = ex;
    sky.nt = nt;
    sky.grey = grey;
    sky.fog = fog;
    sky.e = e;
    sky.s = packSky(s);
    sky.mo = packSky(mo);
    bloodCall<grid_light_mix>(&sky);
    if(quarryLight) {
      bloodCall<grid_quarry_light>(&sky);
      s=unpackSky(sky.s);
    } else if (!studio.on) bloodCall<grid_world_light>(&sky,sunnyPlot);
    for (int i = 0; i < PA_N; ++i) c[i] = unpackSky(sky.c[i]);
    sun = unpackSky(sky.light_dir);
    sunCol = unpackSky(sky.sun_col);
    ex = sky.ex;
#ifdef LOOK_LIBRARY
    if (pierLens) {
      auto k=pierLens->key;
      sun={-k.z,k.y,k.x};
      sunCol=vec3{1.f,.965f,.91f}*2.15f;
      for (int i=0;i<PA_SUN;i++) c[i]=vec3{.46f,.45f,.46f};
      ex=1.f;
    }
#endif
    if (studio.on) {
      sun = studio.sun, sunCol = studio.col, ex = 1;
      for (int i = 0; i < PA_SUN; i++) c[i] = studio.fill;
      // A single studio fill, not a second copy from both horizon lobes.
      c[PA_SIDE] = c[PA_BACK] = c[PA_SUN] = {};
    }
    exposure = ex;
    auto weather = bloodCall<grid_sky_weather>(hr, gEnv.season, e, nt, grey, rain, fog, ex, mo.y);
    if (quarryLight) bloodCall<grid_quarry_air>(&weather, rain, fog);
    for (int i = 0; i < PA_SUN; i++) fr.pal[i] = {c[i].x, c[i].y, c[i].z, 0};
    fr.pal[13].w = weather.leaves;
    fr.pal[14].w = weather.crowns;
    vec3 d = c[PA_SUN] * 8.f * smooth(-3, 0, e);
    fr.pal[15] = {d.x, d.y, d.z, studio.on ? 0.f : weather.street_light};
    float day = lum(c[PA_UP]) / .70f, gain = weather.gain;
    fr.pal[16] = {.16f * day + .012f, .145f * day + .008f, .135f * day + .005f, day};
    lampK = weather.lamps;  // under a sky that still glows a street lamp is weak; signs and windows keep their strength
    fr.pal[17] = {.70f * gain * lampK, .505f * gain * lampK, .325f * gain * lampK, hr};  // a warm white: under deep orange every yellow and red turns to rust
    fr.sunT = {sun.x, sun.y, sun.z, gTime};
    fr.sunC = {sunCol.x, sunCol.y, sunCol.z, ex};
    fr.sky = {s.x, s.y, s.z, weather.stars};
    fr.moon = {mo.x, mo.y, mo.z, weather.lunar};
    fr.envA = {nt, sat(gEnv.wet), rain, weather.homes};
    fr.envB = {weather.offices, gain, grey, (float)std::min<int>(16, (int)pud.size())};
    fr.fog = {weather.density, weather.distance_m, weather.haze_amount, weather.haze_mix};
#ifdef LOOK_LIBRARY
    // Normally zero. The test programme can replay the calibrated light of one take.
    if (pierLens) {
      fr.pal[15].w=0;
      fr.fog={0,70,0,0};
      for (int i=0;i<12;i++) fr.pal[i].w=pierLens->sh[i];
      fr.pal[12].w=pierLens->contrast;
    }
#endif
    if (studio.on) {
      fr.fog = {0, weather.distance_m, 0, 0};
      fr.pal[14].w = 0;   // no projected tree canopy in the test studio
      fr.pal[0].w = 1;    // diagnostic setup, bypass bounced city light
    }
    for (int i = 0; i < 16; i++) fr.pud[i] = i < (int)pud.size() ? vec4{pud[i].x, pud[i].z, pud[i].r, pud[i].sq} : vec4{};
    for (int i = 0; i < 8; i++) fr.rip[i] = rip[i];
  }
  // Lights go into a texture, and each 7 m cell of a grid around the camera lists the ones that reach it.
  void gridLights(vec3 eye) {
    const float R = CELL * GRID * .5f;
    float x0 = floorf(eye.x / CELL) * CELL - R, z0 = floorf(eye.z / CELL) * CELL - R;
    struct Q {
      float k;
      int i;
    };
    static std::vector<Q> ord;
    ord.clear();
    for (int i = 0; i < (int)lights.size(); i++) {
      Light &l = lights[i];
      float d = len(vec3{l.p.x - eye.x, 0, l.p.z - eye.z}), f = 1 - smooth(R * .72f, R * .93f, d);
      if (f <= 0 || l.r <= 0) continue;
      l.c *= f;
      ord.push_back({d / l.r, i});
    }
    if (ord.size() > (size_t)LMAX) {
      std::nth_element(ord.begin(), ord.begin() + LMAX, ord.end(), [](const Q &a, const Q &b) { return a.k < b.k; });
      ord.resize(LMAX);
    }
    fr.grid = {x0, z0, 1 / CELL, (float)ord.size()};
    if (ord.empty()) return;
    static std::vector<vec4> dat;
    dat.assign((size_t)LMAX * 3, vec4{});
    struct Slot {
      float k;
      uint16_t i;
    };
    static std::vector<Slot> cell;
    static std::vector<uint8_t> cnt;
    cell.resize((size_t)GRID * GRID * 16);
    cnt.assign((size_t)GRID * GRID, 0);
    const int most = grade ? 16 : 8;  // on Low only the strongest eight reach a spot: half a millisecond of a wet night among police cars
    for (int n = 0; n < (int)ord.size(); n++) {
      const Light &l = lights[ord[n].i];
      bool spot = l.cone > 0;
      vec3 dir = spot ? norm(l.d) : vec3{0, -1, 0};
      vec3 c = l.c * (fr.envB.y * lampK);
      dat[n * 3] = {l.p.x, l.p.y, l.p.z, 1 / (l.r * l.r)};
      dat[n * 3 + 1] = {c.x, c.y, c.z, l.cone};
      dat[n * 3 + 2] = {dir.x, dir.y, dir.z, spot && !l.torch && fabsf(dir.y) < .3f ? 1.f : 0.f};
      float pw = c.x + c.y + c.z, sn = spot ? sqrtf(std::max(0.f, 1 - l.cone * l.cone)) : 0, fl = sqrtf(dir.x * dir.x + dir.z * dir.z);
      int a0 = std::max(0, (int)((l.p.x - l.r - x0) / CELL)), a1 = std::min(GRID - 1, (int)((l.p.x + l.r - x0) / CELL)),
          b0 = std::max(0, (int)((l.p.z - l.r - z0) / CELL)), b1 = std::min(GRID - 1, (int)((l.p.z + l.r - z0) / CELL));
      for (int b = b0; b <= b1; b++)
        for (int a = a0; a <= a1; a++) {
          float cx = x0 + (a + .5f) * CELL - l.p.x, cz = z0 + (b + .5f) * CELL - l.p.z, d = sqrtf(cx * cx + cz * cz), m = CELL * .71f;
          if (d > l.r + m) continue;
          if (spot && fl > .6f && d > m) {
            float along = (cx * dir.x + cz * dir.z) / fl, off = fabsf(cx * dir.z - cz * dir.x) / fl;
            if (along < -m || (off - m) * l.cone > (along + m) * sn * 1.05f) continue;
          }  // cells beside a headlight's cone
          float q = std::max(0.f, d - m) / l.r, k = pw * (1 - q * q) / (1 + 7 * q * q);
          int ci = b * GRID + a;
          Slot *s = &cell[(size_t)ci * 16];
          int nn = cnt[ci];
          if (nn == most) {
            if (s[most - 1].k >= k) continue;
            nn = most - 1;
          }
          int at = nn;
          while (at > 0 && s[at - 1].k < k) {
            s[at] = s[at - 1];
            at--;
          }
          s[at] = {k, (uint16_t)(n + 1)};
          cnt[ci] = (uint8_t)(nn + 1);
        }
    }
    static std::vector<uint16_t> ix;
    ix.assign((size_t)GRID * GRID * 16, 0);
    for (int i = 0; i < GRID * GRID; i++)
      for (int j = 0; j < cnt[i]; j++) ix[(size_t)i * 16 + j] = cell[(size_t)i * 16 + j].i;
    tex(TU_LDAT, GL_TEXTURE_2D, lDat);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 3, (GLsizei)ord.size(), GL_RGBA, GL_FLOAT, dat.data());
    tex(TU_LIDX, GL_TEXTURE_2D, lIdx);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, GRID * 4, GRID, GL_RGBA_INTEGER, GL_UNSIGNED_SHORT, ix.data());
  }

  // Picks the twenty lights that glow most in the air in front of the camera.
  void airLights(vec3 eye, vec3 fwd) {
    struct Q {
      float k;
      int i;
    };
    static std::vector<Q> o;
    o.clear();
    air_.clear();
    for (int i = 0; i < (int)lights.size(); i++) {
      const Light &l = lights[i];
      vec3 e = l.p - eye;
      float d = len(e), a = dot(e, fwd);
      if (a < -l.r * .5f || d > 260 || (l.cone <= 0 && d < 1.9f) || (l.cone > .3f && l.cone < .5f)) continue;  // shop windows (Kit::SHOP_CONE) light the pavement, not the air;  // a muzzle flash in his own hands would whiten the whole picture
      o.push_back({(l.c.x + l.c.y + l.c.z) * smooth(260, 150, d) * (a > d * .5f ? 1.f : .45f) / (d + 6), i});
    }
    size_t n = std::min<size_t>(o.size(), 15);
    std::partial_sort(o.begin(), o.begin() + n, o.end(), [](const Q &a, const Q &b) { return a.k > b.k; });
    const float last = o.size() > n && n ? o[n - 1].k : 0;
    for (size_t i = 0; i < n; i++) {
      const Light &l = lights[o[i].i];
      vec3 c = l.c * (fr.envB.y * smooth(260, 150, len(l.p - eye)) * (last > 0 ? sat((o[i].k - last) / (last * .5f + 1e-6f)) : 1) *
                      (l.cone > .5f ? .55f
                       : l.r > 24   ? .25f
                                    : sat(l.r * .09f - .15f))),
           d = l.cone > .5f ? norm(l.d) : vec3{0, 0, 0};
      air_.push_back({l.p.x, l.p.y, l.p.z, l.cone > .5f ? l.cone : 0});
      air_.push_back({c.x, c.y, c.z, 0});
      air_.push_back({d.x, d.y, d.z, 0});
    }  // the weakest fade out, so that none pops
  }

  // ---- geometry -------------------------------------------------------------
  struct Run {
    GLuint vao;
    uint32_t first, n;
    float d = 0;
  };
  std::vector<Run> runs[FM_N];
#ifdef GAME_TEST
  std::vector<const GpuMesh *> shown;  // everything the last picture was made of, wherever it stands; the instances besides
  std::vector<Inst> shownInst;
#endif
  // Collects the index ranges of whatever a view can see, one list per family, neighbours joined. Detail finer than fine metres, or than small times its
  // distance from eye, is left out.
  void see(const Cull &cu, const std::vector<const GpuMesh *> &src, vec3 eye, float small, float fine = 0, float maxD = 1e9f, const Veil *veil = nullptr, bool nearFirst = false, bool outerSun = false) {
    for (auto &r : runs) r.clear();
    auto gap = [&](vec3 c, vec3 h) {
      vec3 d{std::max(0.f, fabsf(c.x - eye.x) - h.x), std::max(0.f, fabsf(c.y - eye.y) - h.y), std::max(0.f, fabsf(c.z - eye.z) - h.z)};
      return len(d);
    };
    for (const GpuMesh *m : src) {
      if (!m->n || cu.out(m->c, m->h) || (maxD < 1e8f && gap(m->c, m->h) > maxD) || (veil && veil->hides(m->c, m->h))) continue;
      for (auto &q : m->ch) {
        if (m->ch.size() > 1 && (cu.out(q.c, q.h) || (veil && veil->hides(q.c, q.h)))) continue;
        int l = level(std::max(fine, small * gap(q.c, q.h)));
        uint32_t n = q.n[l], at = q.first[l];
        if(outerSun && m->actorCount){
          if(q.fam==FM_FIBRE) continue;
          if(q.fam==FM_PIER) { at=m->actorStart; n=m->actorCount; }
        }
        if (!n) continue;
        auto &r = runs[q.fam];
        const bool sorted = nearFirst && q.fam == FM_CUT;
        if (!sorted && !r.empty() && r.back().vao == m->vao && r.back().first + r.back().n == at)
          r.back().n += n;
        else
          r.push_back({m->vao, at, n, sorted ? gap(q.c, q.h) : 0});
      }
    }
    if (nearFirst) std::sort(runs[FM_CUT].begin(), runs[FM_CUT].end(), [](const Run &a, const Run &b) { return a.d < b.d; });  // leaves hide the leaves behind them
  }
  static int level(float size) {
    int l = 0;
    while (l + 1 < LODS && LOD_SIZE[l + 1] <= size) l++;
    return l;
  }  // the coarsest level whose losses stay below this size
  static void solidSides(int f, bool mirrored) {
    if (f == FM_WALL || f == FM_GROUND || f == FM_PIER || f == FM_FIBRE) {
      glEnable(GL_CULL_FACE);
      glFrontFace(mirrored ? GL_CW : GL_CCW);
    } else
      glDisable(GL_CULL_FACE);
  }  // walls and roads are closed bodies: their far sides need no drawing
  static void still() {
    glVertexAttrib4f(5, 1, 0, 0, 0);
    glVertexAttrib4f(6, 0, 1, 0, 0);
    glVertexAttrib4f(7, 0, 0, 1, 0);
    glVertexAttrib4f(8, 1, 1, 1, 0);
    glVertexAttrib1f(9, 0);
  }  // identity placement for meshes that are not instances
  void play(int f) const {
    GLuint v = 0;
    still();
    for (auto &r : runs[f]) {
      if (r.vao != v) glBindVertexArray(v = r.vao);
      glDrawElements(GL_TRIANGLES, (GLsizei)r.n, GL_UNSIGNED_INT, (void *)(size_t)(r.first * 4));
    }
  }
  struct Batch {
    const GpuMesh *m;
    int at, n;
    uint16_t lod, families;
  };
  std::vector<InstV> iv;
  std::vector<vec4> sph;
  // Local city reflections, based on the one-face cadence of GRIDLOCK PR 4.
  // A 2D array works through both backends. It costs about 4.2 MiB at 256 px.
  struct CityProbe {
    int side=0;
    GLuint map=0, fb=0, depth=0;
    int face=0, age=0, updates=0, version=-1;
    float hour=0, weight=0;
    vec3 at{};
    bool enabled=getenv("GRIDLOCK_NO_CITY_REFLECTIONS")==nullptr;
    void reset(){ age=face=0; weight=0; }
    void bind(Prog &p) const { p.v3("uCityAt",at); p.f("uCityMix",weight); }
    bool begin(vec3 eye, int ver, int resolution) {
      if(side!=resolution){
        if(fb){
          glDeleteFramebuffers(1,&fb);
          glDeleteTextures(1,&map);
          glDeleteTextures(1,&depth);
          map=depth=fb=0;
        }
        side=resolution; reset();
      }
      if(age && (len(eye-at)>5.f || fabsf(gEnv.hour-hour)>.32f)) reset();
      if(age>=6 && !face && len(eye-at)<.42f && fabsf(gEnv.hour-hour)<.025f && version==ver) {
        weight=std::min(1.f,weight+.12f);
        return false;
      }
      if(!face) { at=eye; version=ver; hour=gEnv.hour; }
      if(!fb) {
        glGenFramebuffers(1,&fb);
        glGenTextures(1,&map);
        Renderer::tex(TU_D,GL_TEXTURE_2D_ARRAY,map);
        glTexParameteri(GL_TEXTURE_2D_ARRAY,GL_TEXTURE_MAX_LEVEL,4);
        glTexParameteri(GL_TEXTURE_2D_ARRAY,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D_ARRAY,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D_ARRAY,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D_ARRAY,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
        glTexImage3D(GL_TEXTURE_2D_ARRAY,0,GL_RGBA16F,side,side,6,0,GL_RGBA,GL_FLOAT,nullptr);
        depth=makeTex(side,side,GL_DEPTH_COMPONENT32F,GL_DEPTH_COMPONENT,GL_FLOAT,nullptr,false);
        glBindFramebuffer(GL_FRAMEBUFFER,fb);
        glFramebufferTexture2D(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_TEXTURE_2D,depth,0);
      }
      Renderer::tex(TU_D,GL_TEXTURE_2D_ARRAY,0);
      glBindFramebuffer(GL_FRAMEBUFFER,fb);
      glFramebufferTextureLayer(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,map,0,face);
      glViewport(0,0,side,side);
      glClearColor(0,0,0,0);
      glClear(GL_DEPTH_BUFFER_BIT|GL_COLOR_BUFFER_BIT);
      return true;
    }
    mat4 vp() const {
      static const vec3 axis[]={{1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,0,-1}};
      const vec3 up=face==2 ? vec3{0,0,1} : face==3 ? vec3{0,0,-1} : vec3{0,1,0};
      return mPersp(2*atanf(1.f/.96f),1,.25f,460.f)*mLook(at,at+axis[face],up);
    }
    void finish(){
      glBindFramebuffer(GL_FRAMEBUFFER,0);
      face=(face+1)%6; age=std::min(16,age+1); ++updates;
      if(age>=6){
        Renderer::tex(TU_D,GL_TEXTURE_2D_ARRAY,map);
        if(gMetal && age>6) gfxLayerMips((face+5)%6);
        else glGenerateMipmap(GL_TEXTURE_2D_ARRAY);
        weight=std::min(1.f,weight+.12f);
      }
    }
  } cityProbe;
  bool carAnchor(const View &v,vec3 fwd,const Cull &frustum,vec3 &at) const {
    float best=26;
    bool found=false;
    for(size_t i=0;i<insts.size();++i){
      const vec4 s=sph[i];
      if(insts[i].tint.w<=0 || s.w<1.6f || s.w>6) continue;
      vec3 p{s.x,s.y,s.z}, delta=p-v.eye;
      if(frustum.out(p,s.w)) continue;
      float d=len(delta), score=d+1.4f*(d-dot(delta,fwd));
      if(cityProbe.age && len(p-cityProbe.at)<1.6f) score-=2;
      if(score>=best) continue;
      best=score; at=p+vec3{0,.32f,0}; found=true;
    }
    return found;
  }
  // No car in view: shop windows and chrome mirror the street from where the viewer stands. The spot stays until four metres are walked, so a still view costs nothing.
  bool streetAnchor(vec3 eye,vec3 &at) const {
    if(eye.y>7) return false;
    at=cityProbe.age && len(eye-cityProbe.at)<4.f ? cityProbe.at : eye;
    return true;
  }
  // Sorts the queue by mesh so that every pass can draw each mesh once.
  void sortInsts() {
    static const bool bald = getenv("GRIDLOCK_BALD");  // to time the strands
    if (const int k = std::min(gHairN.exchange(0), 4); k && !gHairRaw.v.empty() && !bald) {
      if (!gHairMesh.vb) {
        Cooked o;
        brew(gHairRaw, o);
        gHairMesh.commit(o);  // not as a moving thing: such memory lasts for one picture
      }
      for (int i = 0; i < k; i++) insts.push_back({&gHairMesh, gHair[i].x, {gHair[i].col.x, gHair[i].col.y, gHair[i].col.z, gHair[i].px}, -1, -1});  // -1: the ribbons cast its shadow
    }
    std::stable_sort(insts.begin(), insts.end(), [](const Inst &a, const Inst &b) { return a.m < b.m; });
    iv.clear();
    sph.clear();
    for (auto &i : insts) {
      vec3 c = xform(i.x, i.m->c);
      float s = len(vec3{i.x.m[0], i.x.m[1], i.x.m[2]});
      sph.push_back({c.x, c.y, c.z, (len(i.m->h) + (i.def >= 0 ? .4f : 0)) * std::max(s, .01f)});
    }
  }
  Veil veil, probeVeil;
  std::vector<vec4> air_;                                // what FS_AIR needs: the lights in view that show in the air
  void hang(const Cull &cu, const mat4 &vp, vec3 eye, Veil &veil) {  // draws the veil from the walls that fill most of the view
    struct Q {
      float k;
      const vec3 *p;
    };
    static std::vector<Q> w;
    w.clear();
    veil.begin(vp);
    for (const GpuMesh *m : statics) {
      if (m->wall.empty() || cu.out(m->c, m->h)) continue;
      for (size_t i = 0; i < m->wall.size(); i += 3) {
        const vec3 *p = &m->wall[i];
        vec3 n = cross(p[1] - p[0], p[2] - p[0]), e = eye - p[0];
        float f = dot(n, e);
        if (f <= 0) continue;
        vec3 c = (p[0] + p[1] + p[2]) / 3;
        float d = std::max(4.f, len(c - eye) - .5f * sqrtf(len(n))), k = len(n) / (d * d);
        if (k > .003f) w.push_back({k, p});
      }
    }
    if (w.size() > 400) {
      std::nth_element(w.begin(), w.begin() + 400, w.end(), [](const Q &a, const Q &b) { return a.k > b.k; });
      w.resize(400);
    }
    for (auto &q : w) veil.wall(q.p);
    veil.finish();
  }
  // Instances inside a view, grouped by mesh and detail. small and fine as in see(); whole things below these sizes go as well.
  std::vector<Batch> pick(const Cull &cu, vec3 eye, float small, float fine = 0, float maxD = 1e9f, const Veil *veil = nullptr, int only = -1) {
    std::vector<Batch> o;
    static std::vector<InstV> by[LODS];
    for (size_t i = 0; i < insts.size();) {
      const GpuMesh *m = insts[i].m;
      for (; i < insts.size() && insts[i].m == m; i++) {
        if (only == -1 ? insts[i].thin < 0 : insts[i].thin != (only == -2 ? -1 : only)) continue;  // -1: all that casts a shadow, -2: grass
        const vec4 &s = sph[i];
        vec3 c{s.x, s.y, s.z};
        float d = std::max(0.f, len(c - eye) - s.w), sz = std::max(fine, small * d);
        if (s.w * 2 < sz || d > maxD || cu.out(c, s.w) || (veil && veil->hides(c, {s.w, s.w, s.w}))) continue;
        const Inst &q = insts[i];
        InstV v{};
        for (int r = 0; r < 3; r++)
          for (int k = 0; k < 4; k++) v.m[r * 4 + k] = q.x.m[k * 4 + r];
        v.tint[0] = q.tint.x;
        v.tint[1] = q.tint.y;
        v.tint[2] = q.tint.z;
        v.tint[3] = q.tint.w;
        v.def = (float)(q.def + 1);
        by[level(sz)].push_back(v);
      }
      for (int l = 0; l < LODS; l++)
        if (!by[l].empty()) {
          if (m->n) o.push_back({m, (int)iv.size(), (int)by[l].size(), (uint16_t)l, m->families[l]});
          iv.insert(iv.end(), by[l].begin(), by[l].end());
          by[l].clear();
        }
    }
    return o;
  }
  void play(const std::vector<Batch> &b, int f) const {
    for (auto &q : b) if (q.families & (1u << f)) q.m->instances(ivb, (size_t)q.at * sizeof(InstV), q.n, f, q.lod);
  }

  // ---- shadows ---------------------------------------------------------------
  // Cascade 0 hugs the player and is drawn afresh. The still parts of 1 and 2 are kept and only the moving things added; 3 covers the skyline and holds nothing
  // that moves.
  bool farTurn = false;
  struct Casc {
    mat4 M;
    vec3 at{1e9f, 0, 0}, sun;
    int ver = -1, age = 0;
  };
  Casc cs[CASC];
  static mat4 sunView(vec3 ctr, vec3 sn, float r) {  // orthographic, snapped to whole texels so that edges hold still while the camera moves
    const float D = r > 300 ? 2200.f : 420.f;
    mat4 L = mLook(ctr + sn * D, ctr, {0, 1, 0});
    float tx = 2 * r / SM;
    vec3 o = xform(L, {0, 0, 0});
    L.m[12] -= fmodf(o.x, tx);
    L.m[13] -= fmodf(o.y, tx);
    return mOrtho(-r, r, -r, r, 1, D * 2 + 60) * L;
  }
  void cast(const mat4 &vp, bool still_, const std::vector<Batch> *moving, float fine, bool outerSun=false) {
    Cull cu(vp, false);
    static std::vector<const GpuMesh *> dy;
    dy = {&dyn};
    if (ghostOn) dy.push_back(&ghost);
    for (int k = 0; k < 2; k++) {
      if (k ? !moving : !still_) continue;
      see(cu, k ? dy : statics, {0, 0, 0}, 0, k ? 0 : fine, 1e9f, nullptr, false, k && outerSun);
      for (int cut = 0; cut < 2; cut++) {
        Prog &p = cut ? depthCut : depth;
        p.use();
        p.m("uVP", vp);
        p.f("uGust", gTime);
        if (cut) glUniform4fv(p.u("uPressure"),1,&pressure.x);
        for (int f : {(int)FM_BASE, (int)FM_PIER, (int)FM_FIBRE, (int)FM_SHELL, (int)FM_TRIM, (int)FM_PROP, (int)FM_WALL, (int)FM_RICH, (int)FM_LAND, (int)FM_CUT})
          if ((f == FM_CUT) == (cut == 1)) {
            solidSides(f, false);
            play(f);
            if (k) play(*moving, f);
          }
      }
    }
    glDisable(GL_CULL_FACE);
  }

  // ---- profiling, and the resolution the main loop should use ----------------
  // scale follows the GPU's own time: down in steps when a frame needs more than the budget, back up when there is plenty to spare.
  GLuint tq[4] = {};
  int tqAt = 0;
  bool tqOn[4] = {};
  float gpuMs = 0;
  int calm = 0;
  float budget = 13.5f;
  bool dozing = false;  // dozing: only a few pictures a second are made and the chip runs at its slowest, which says nothing about what it can do
  int tqTurn = 0;       // only one picture in four is timed: asking costs a break in the GPU's work
  void clockStart() {
    if (tqTurn = (tqTurn + 1) & 3; tqTurn) return;
    if (!tq[0]) glGenQueries(4, tq);
    // Metal allows only two frames in flight. Its previous timed frame
    // (four frames ago) is already available. Waiting for the ring to
    // wrap makes the controller react to a size from 16 frames ago.
    const int read = gMetal ? (tqAt + 3) & 3 : tqAt;
    if (tqOn[read]) {
      GLint ok = 0;
      glGetQueryObjectiv(tq[read], GL_QUERY_RESULT_AVAILABLE, &ok);
      if (ok) {
        GLuint64 ns = 0;
        glGetQueryObjectui64v(tq[read], GL_QUERY_RESULT, &ns);
        float ms = ns * 1e-6f;
        if (ms > .05f && ms < 400) {
          gpuMs = gpuMs == 0 ? ms : lerp(gpuMs, ms, .2f);
          pace();
        }
      }
    }
    glBeginQuery(GL_TIME_ELAPSED, tq[tqAt]);
  }
  void clockStop() {
    if (tqTurn) return;
    glEndQuery(GL_TIME_ELAPSED);
    tqOn[tqAt] = true;
    tqAt = (tqAt + 1) & 3;
  }
  bool lite =
      false;  // for slow graphics: coarser meshes sooner, no mirrored scene, no motion blur
  bool bare = false;  // the last resort: no beams of light, no reflections of the screen, no short shadows either. A tenth of a wet night on Low
  bool fixedPixels = false;
  bool frugal = false;  // on battery: a little less work than the screen allows, as long as the picture stays sharp
  void pace() {
    if (fixedPixels || (gMetal && grade==3)) return;
    if (dozing) calm = 0;
    if (++calm < (gMetal && gpuMs > budget * 1.6f ? 2 : gpuMs > budget * 1.15f ? 5 : 12)) return;  // far too slow: every picture until then is a stutter
    float s = scale;
    const bool save = frugal && gpuMs <= budget;
    const float most = save ? budget * .86f : budget, least = save ? .8f : .55f;
    if (gpuMs > most) {
      if (scale > least)
        s = std::max(least, scale * clampf(sqrtf(most * .95f / gpuMs), .7f, .88f));
      else if (!bare && !save && gpuMs > budget * 1.1f) {
        lite = bare = true;
        calm = 0;
      }
    } else if (gpuMs < most * .62f && calm > 60) {
      if (scale < 1)
        s = std::min(1.f, scale / .88f);
    }
    if (s != scale) {
      gpuMs *= s * s / (scale * scale);
      scale = s;
      calm = 0;
    }
  }

  int skip = 0;  // for measuring only (build/look metal country with SCAN set): 1 sun shadows, 2 << family, 128 screen reflections, 256 puddle mirror, 512 smoke and sparks, 1024 lamps
  void render(const View &v, vec3 focus, GLuint outFb, int outW, int outH) {
    const int SK = skip;
    if (SK & 1024) lights.clear();
    watchShaders();
    clockStart();
    const float nearZ=std::max(this->nearZ,v.inspectionNear);
    mat4 P = mPersp(v.fov, (float)W / H, nearZ, farZ);
    vec3 fwd = norm(v.at - v.eye), upv = v.up;
    if (v.roll != 0) upv = qrot(qaxis(fwd, v.roll), upv);
    const mat4 still = P * mLook(v.eye, v.at, upv);
    vec2 jit{0, 0};
    if (!sunnyPlot && smooth_) {
      auto halton = [](int i, int b) {
        float f = 1, r = 0;
        for (; i; i /= b) f /= b, r += f * (i % b);
        return r - .5f;
      };
      jit = {halton(tick % 8 + 1, 2) / W, halton(tick % 8 + 1, 3) / H};
      for (mat4 *q : {&P, &heldP}) q->m[8] -= 2 * jit.x, q->m[9] -= 2 * jit.y;
    }
    mat4 Vm = mLook(v.eye, v.at, upv), VP = P * Vm;
    environment();
    if(sunnyPlot) {
      sun={.35f,.184f,.918501f};
      fr.sunT={sun.x,sun.y,sun.z,gTime};
      fr.sky={sun.x,sun.y,sun.z,-1}; // shared Sunny lens, no second exposure pass
    }
    lampLights(v.eye);
    airLights(v.eye, fwd);
    gridLights(v.eye);
    lights.clear();
    sortInsts();
    // which shadow maps need work: the sun moves in steps of a thirtieth of a degree, the big maps take turns
    static const float R[CASC] = {13, 48, 175, 760}, SNAP[CASC] = {3, 8, 24, 110};
    static const int WAIT[CASC] = {1, 3, 24, 80};
    vec3 ls = norm(vec3{sun.x, std::max(sun.y, .055f), sun.z});
    if (len(ls - shSun) > .0005f) shSun = ls;
    const bool lit = sunCol.y > .002f && !(SK & 1);
    bool redo[CASC] = {};
    int budget = 1;
    for (int c = 0; c < CASC; c++) {
      Casc &k = cs[c];
      if(c==3 && sunnyPlot) {
        const vec3 key=norm(vec3{.48f,.78f,-.79f});
        fr.sh[c]=sunView(cabinCenter,key,10.5f);
        redo[c]=cabinDirty;
        k.ver=-1;
        continue;
      }
      float g = SNAP[c];
      vec3 a = c == 0 ? focus : v.eye + flat(fwd) * (c == 1 ? 16.f : c == 2 ? 40.f : 0.f);
      a = {floorf(a.x / g + .5f) * g, c == 0 ? floorf(a.y / g + .5f) * g : c == 1 ? floorf(a.y / 6) * 6 : 0.f, floorf(a.z / g + .5f) * g};
      k.age++;
      bool moved = len(a - k.at) > .01f, far = len(a - k.at) > R[c] * .4f;
      {  // what stands still is drawn into a map of its own, only when the view has moved on: a wood in leaf costs more than everything else in the picture
        redo[c] = lit && (far || ((moved || k.ver != statVer || len(k.sun - shSun) > 1e-6f) && k.age > WAIT[c]));
        if (c >= 2 && redo[c] && !far && budget-- <= 0) redo[c] = false;
      }
      if (redo[c]) {
        k.at = a;
        k.sun = shSun;
        k.ver = statVer;
        k.age = 0;
        k.M = sunView(a, shSun, R[c]);
      }
      fr.sh[c] = k.M;
    }
    const float ownR = 1.15f;
    vec3 own{0, -1e9f, 0};
    for (int i = std::min(gHeroN.exchange(0), 4); i-- > 0;)
      if (len(gHeroAt[i] - v.at) < len(own - v.at)) own = gHeroAt[i];  // the one looked at
    const bool ownMap = lit && grade && len(own - v.eye) < 14;
    if (ownMap) fr.sh[4] = sunView(own, shSun, ownR);
    else fr.sh[4] = mat4(), fr.sh[4].m[12] = 1e6f;  // outside every street even when the map is inactive
    const bool raining = gEnv.rain > .02f || gEnv.wet > .02f;
    vec3 ra{floorf(v.eye.x / 10) * 10, 0, floorf(v.eye.z / 10) * 10};
    fr.rainM = mOrtho(-45, 45, -45, 45, 1, 460) * mLook(ra + vec3{0, 420, 0}, ra, {0, 0, -1});
    fr.rainP = {fr.envA.x * smooth(.2f, .45f, v.vhs) * .9f, 0, 0, 0};
    for (int i = 0; i < 3; i++) fr.wipe[i] = wiper[i];
    // Skip the previous exposure on first use and after cuts.
    if(!studio.on && fr.pal[12].w==0.f) fr.pal[0].w=(len(v.eye-lastEye)>12 || fabsf(gEnv.hour-lastHour)>.2f)?-1.f:0.f;
    int rc[4];
    const bool pondMirror = natureWater.radius>0;
    const bool mirror = !lite && !(SK & 256) && (!pondMirror || natureWater.reflect) && mirrorRect(VP, v.eye, rc);
    const float plane = mirror ? (pondMirror ? natureWater.p.y : mirrorPlane(v.eye, fwd)) : -1e4f;  // without a mirrored scene the puddles show the sky
    mat4 M;
    M.m[5] = -1;
    M.m[13] = 2 * plane;
    mat4 RVP = P * Vm * M;
    vec3 rcam{v.eye.x, 2 * plane - v.eye.y, v.eye.z};
    const float px = 2 * tanf(v.fov * .5f) / detailHeight(outW, outH) * (!grade ? 3.0f : lite ? 2.0f : grade > 2 ? 1.0f : 1.6f), crude = lite ? 6.f : grade > 2 ? 1.5f : 3.f;
    auto TX = [crude](int c) { return R[c] / SM * crude; };
    const Cull view(VP, true);
    hang(view, VP, v.eye, veil);
    std::vector<Batch> inMain = pick(view, v.eye, px, 0, 1e9f, &veil, 0), inTurf = pick(view, v.eye, px, 0, 1e9f, &veil, -2), inMirror, inSh[3], inOwn, inThin[3];
    inMain.insert(inMain.end(), inTurf.begin(), inTurf.end());
    bool any = false;
    for (auto &q : insts) any |= q.thin > 0;
    if (any)
      for (int k = 0; k < 3; k++) inThin[k] = pick(view, v.eye, px, 0, 1e9f, nullptr, k + 1);
    if (mirror) inMirror = pick(Cull(RVP, true), rcam, px * 3, 0, 130);
    if (lit)
      for (int c = 0; c < (redo[2] ? 3 : 2); c++) inSh[c] = pick(Cull(fr.sh[c], false), v.eye, c ? .004f : 0.f, TX(c));
    std::vector<Batch> cabinDepth;
    if(sunnyPlot && redo[3]){
      auto local=pick(Cull(fr.sh[3],false),v.eye,0,0);
      for(const Batch &b:local) for(auto *m:cabinCasters)
        if(m==b.m) {cabinDepth.push_back(b); break;}
    }
    if (ownMap) inOwn = pick(Cull(fr.sh[4], false), v.eye, 0.f, .002f);
    glBindBuffer(GL_ARRAY_BUFFER, ivb);
    if (!iv.empty()) glBufferData(GL_ARRAY_BUFFER, iv.size() * sizeof(InstV), iv.data(), GL_STREAM_DRAW);
    tex(TU_DEF, GL_TEXTURE_2D, defTex);
    if (defN) glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, LN + 1, defN, GL_RGBA, GL_FLOAT, defs.data());
    defN = 0;
    glBindBuffer(GL_UNIFORM_BUFFER, ubo);
    glBufferData(GL_UNIFORM_BUFFER, sizeof fr, &fr, GL_STREAM_DRAW);
    glBindBufferBase(GL_UNIFORM_BUFFER, 0, ubo);
    tex(TU_NOISE, GL_TEXTURE_2D_ARRAY, noisePlanes);
    tex(TU_ATLAS, GL_TEXTURE_2D_ARRAY, atlas);
    tex(TU_WEAR, GL_TEXTURE_2D, wear);
    tex(TU_WAVE, GL_TEXTURE_2D, wave);
    tex(TU_LEAF, GL_TEXTURE_2D_ARRAY, leaf);
    tex(TU_PEOPLE, GL_TEXTURE_2D_ARRAY, people);
    // Warm-up runs before the first light grid. uAir.w disables its
    // samples, but Metal still requires a valid array and sampler.
    tex(TU_AIR, GL_TEXTURE_2D_ARRAY, airTex[airAt] ? airTex[airAt] : noisePlanes);
    tex(TU_MAT, GL_TEXTURE_2D_ARRAY, mat_);
    tex(TU_FINE, GL_TEXTURE_2D_ARRAY, fine);
    tex(TU_HERO, GL_TEXTURE_2D_ARRAY, hero);
    tex(TU_METER, GL_TEXTURE_2D, eyeT.tex);
    tex(TU_WORDS, GL_TEXTURE_2D, words);
    tex(TU_LDAT, GL_TEXTURE_2D, lDat);
    tex(TU_LIDX, GL_TEXTURE_2D, lIdx);
    tex(TU_REFL, GL_TEXTURE_2D, noise);

    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glDisable(GL_CULL_FACE);
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.6f, 2.f);
    glEnable(GL_DEPTH_CLAMP);
    glViewport(0, 0, SM, SM);
    tex(TU_SHADOW, GL_TEXTURE_2D_ARRAY, 0);
    if(sunnyPlot && redo[3]){
      glBindFramebuffer(GL_FRAMEBUFFER,smFb[3]);
      glClear(GL_DEPTH_BUFFER_BIT);
      depth.use();
      depth.m("uVP",fr.sh[3]);
      depth.f("uGust",gTime);
      for(int f:{(int)FM_TRIM,(int)FM_PROP,(int)FM_WALL}) {
        solidSides(f,false);
        play(cabinDepth,f);
      }
      glDisable(GL_CULL_FACE);
      cabinDirty=cabinDepth.empty();
    }
    if (lit)
      for (int c = 0; c < CASC; c++) {
        if(sunnyPlot && c==3) continue;
        const mat4 &M_ = fr.sh[c];
        if (c == 3) {
          if (!redo[c]) continue;
          glBindFramebuffer(GL_FRAMEBUFFER, smFb[c]);
          glClear(GL_DEPTH_BUFFER_BIT);
          cast(M_, true, nullptr, TX(c));
          continue;
        }
        if (redo[c]) {
          glBindFramebuffer(GL_FRAMEBUFFER, keepFb[c]);
          glClear(GL_DEPTH_BUFFER_BIT);
          cast(M_, true, nullptr, TX(c));
        }
        if (c == 2 && !redo[2]) continue;  // keep the distant cascade between refreshes
        if (c == 1 && !grade && tick & 1 && !redo[1]) continue;  // on Low what moves further than 13 m away casts its shadow thirty times a second
        glBindFramebuffer(GL_READ_FRAMEBUFFER, keepFb[c]);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, smFb[c]);
        glBlitFramebuffer(0, 0, SM, SM, 0, 0, SM, SM, GL_DEPTH_BUFFER_BIT, GL_NEAREST);
        glBindFramebuffer(GL_FRAMEBUFFER, smFb[c]);
        cast(M_, false, &inSh[c], 0, true);
      }
    if (ownMap) {
      glBindFramebuffer(GL_FRAMEBUFFER, smFb[4]);
      glClear(GL_DEPTH_BUFFER_BIT);
      cast(fr.sh[4], true, nullptr, .002f), cast(fr.sh[4], false, &inOwn, 0);
    }
    if (raining && (len(ra - roofAt) > .1f || roofVer != statVer)) {
      roofAt = ra;
      roofVer = statVer;
      glBindFramebuffer(GL_FRAMEBUFFER, roofFb);
      glViewport(0, 0, 512, 512);
      glClear(GL_DEPTH_BUFFER_BIT);
      cast(fr.rainM, true, nullptr, .6f);
    }  // what shelters the ground from the rain
    glDisable(GL_POLYGON_OFFSET_FILL);
    glDisable(GL_DEPTH_CLAMP);
    tex(TU_SHADOW, GL_TEXTURE_2D_ARRAY, smTex);
    tex(TU_E, GL_TEXTURE_2D, roofTex);

    if (!parts.empty()) {
      glBindBuffer(GL_ARRAY_BUFFER, partVb);
      glBufferData(GL_ARRAY_BUFFER, parts.size() * sizeof(PartV), parts.data(), GL_STREAM_DRAW);
    }
    auto drawParts = [&](const mat4 &vp, vec3 cam, float w, float h, int late = -1) {  // -1 all, 0 before scattering, 1 late fire and smoke
      const size_t cut = std::min(sootAt, parts.size()), a = late > 0 ? cut : 0, b = late ? parts.size() : cut;
      if (a == b || SK & 512) return;
      common(part, cam, w, h);
      part.m("uVP", vp);
      const vec3 side = norm(cross(fwd,vec3{0,1,0}));
      part.v3("uPlumeSun",{dot(side,sun),dot(cross(side,fwd),sun),-dot(fwd,sun)});
      part.f("uFxDetail",lite ? 0.f : 1.f);
      part.v3("uAhead", late > 0 ? fwd : vec3{0, 0, 0});
      glBindVertexArray(partVao);
      glDrawArrays(GL_TRIANGLES, (GLint)a, (GLsizei)(b - a));
    };
    auto drawSky = [&](const mat4 &vp, vec3 cam, float w, float h) {
      common(sky, cam, w, h);
      sky.m("uIVP", mInv(vp));
      glBindVertexArray(emptyVao);
      glDepthMask(GL_FALSE);
      glDrawArrays(GL_TRIANGLES, 0, 3);
      glDepthMask(GL_TRUE);
    };
    auto opaque = [&](Prog *pr, const mat4 &vp, vec3 cam, float w, float h, const std::vector<Batch> &b, vec3 origin=vec3{}, bool viewHands=false) {
      for (int f : {(int)FM_BASE, (int)FM_PIER, (int)FM_FIBRE, (int)FM_SHELL, (int)FM_TRIM, (int)FM_PROP, (int)FM_WALL, (int)FM_RICH, (int)FM_LAND, (int)FM_GROUND, (int)FM_RIVER, (int)FM_CUT}) {  // the water after all that hides it
        if (f == FM_CUT) {
          glEnable(GL_BLEND);
          glBlendFuncSeparate(GL_ONE, GL_ZERO, GL_ZERO, GL_ZERO);
          if (pr == scene) glEnable(GL_SAMPLE_ALPHA_TO_COVERAGE);
        }
        Prog &p = pr[f];
        common(p, cam, w, h);
        p.m("uVP", vp);
        p.f("uPlane", plane);
        p.f("uGust", gTime);
        if (f==FM_CUT) glUniform4fv(p.u("uPressure"),1,&pressure.x);
        p.v3("uHeldOrigin",origin);
        // Slightly finer surface mips without additional taps or a sharpening pass.
        p.f("uDetailBias", pr == scene && gMetal && grade == 3 ? (W < outW ? -.38f : -.15f) : 0.f);
        if(pr==scene && (f==FM_RICH || f==FM_WALL)) glazing(p);
        if(f==FM_BASE) {
          p.f("uViewHands",viewHands?1.f:0.f);
          p.f("uActorDetail",!lite && !viewHands && pr==scene ? 1.f:0.f);
        }
        if(f==FM_PROP) p.f("uStackDay",lite ? 0.f:1.f-smooth(.02f,.46f,gEnv.night()));
        if (pr==scene && (f==FM_BASE || f==FM_PIER || f==FM_FIBRE || f==FM_TRIM || f==FM_PROP || f==FM_SHELL || f==FM_RICH)) cityProbe.bind(p);
        if (SK >> ((f == FM_RIVER ? FM_RICH : (f == FM_PIER || f == FM_FIBRE || f == FM_SHELL || f == FM_TRIM || f == FM_PROP) ? FM_BASE : f) + 1) & 1) continue;
        solidSides(f, pr == low);
        play(f);
        play(b, f);
      }
      glDisable(GL_CULL_FACE);
      glDisable(GL_SAMPLE_ALPHA_TO_COVERAGE);
      glDisable(GL_BLEND);
    };
    static std::vector<const GpuMesh *> all;
    all = statics;
    all.push_back(&dyn);
    for (auto &q : fades)
      if (!q.rest) all.erase(std::find(all.begin(), all.end(), q.m));
    vec3 carEye{};
    if (!lite && cityProbe.enabled && !statics.empty() && (carAnchor(v,fwd,view,carEye) || streetAnchor(v.eye,carEye))) {
      if(cityProbe.begin(carEye,statVer,grade==3 ? 512 : 256)){
        mat4 cv=cityProbe.vp();
        // The probe sees in a different direction. Never reuse the eye's
        // occlusion mask, which would erase buildings behind the camera.
        Cull probeView(cv,true);
        hang(probeView,cv,cityProbe.at,probeVeil);
        see(probeView,statics,cityProbe.at,.021f,.23f,225,&probeVeil);
        const float side=cityProbe.side;
        for(int f:{(int)FM_BASE,(int)FM_PIER, (int)FM_FIBRE,(int)FM_SHELL,(int)FM_TRIM,(int)FM_PROP,(int)FM_WALL,(int)FM_RICH,(int)FM_LAND,(int)FM_GROUND,(int)FM_RIVER}){
          Prog &p=low[f];
          common(p,cityProbe.at,side,side);
          p.m("uVP",cv); p.f("uPlane",-10000); p.f("uGust",gTime);
          solidSides(f,false); play(f);
        }
        glDisable(GL_CULL_FACE);
        drawSky(cv,cityProbe.at,side,side);
        cityProbe.finish();
      }
    } else cityProbe.reset();
    tex(TU_D,GL_TEXTURE_2D_ARRAY,cityProbe.weight>0 ? cityProbe.map : people);
    // Only the late particle pass samples resolved depth, but the early
    // draws use the same shader and need the binding from frame one.
    tex(TU_B, GL_TEXTURE_2D, zT.tex);
    if (mirror) {  // mirrored scene for the puddles; only the part of the screen that shows them is worth drawing
      full(refl);
      glEnable(GL_SCISSOR_TEST);
      glScissor(rc[0], rc[1], rc[2], rc[3]);
      glClearColor(0, 0, 0, 0);
      glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
      glDepthFunc(GL_ALWAYS);
      common(holes, v.eye, (float)refl.w, (float)refl.h);
      holes.m("uVP", VP);
      // The pond covers the scissored region. Street holes are at sea level.
      if (!pondMirror) glDrawArrays(GL_TRIANGLES, 0, 3 + 72 * (int)std::min<size_t>(pud.size(), 16));
      glDepthFunc(GL_LEQUAL);
      glEnable(GL_CLIP_DISTANCE0);
      see(Cull(RVP, true), all, rcam, px * 3, 0, 260);
      float w = (float)refl.w, h = (float)refl.h;
      opaque(low, RVP, rcam, w, h, inMirror);
      glDisable(GL_CLIP_DISTANCE0);
      drawSky(RVP, rcam, w, h);
      glEnable(GL_BLEND);
      glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
      glDepthMask(GL_FALSE);
      drawParts(RVP, rcam, w, h);
      glDepthMask(GL_TRUE);
      glDisable(GL_BLEND);
      glDisable(GL_SCISSOR_TEST);
      tex(TU_REFL, GL_TEXTURE_2D, refl.tex);
    }
    // main view
    const float fw = (float)W, fh = (float)H;
    glBindFramebuffer(GL_FRAMEBUFFER, msFb);
    glViewport(0, 0, W, H);
    glClearColor(0, 0, 0, 0);
    glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
    glEnable(GL_MULTISAMPLE);
#ifdef GAME_TEST
    if (GpuMesh::keep) shown = all, shown.insert(shown.end(), glassy.begin(), glassy.end()), shownInst = insts;
#endif
    see(view, all, v.eye, px, 0, 1e9f, &veil, true);
    if(sunnyPlot) {
      const vec3 p=v.eye-meadowOrigin;
      mesh_MeadowWalk w{{p.x,p.y,p.z},atan2f(fwd.x,fwd.z),asinf(clampf(fwd.y,-1,1)),1.6f,0};
      const mat4 relative=P*mLook({},fwd,upv);
      const mat4 light=fr.sh[1]*mTrans(meadowOrigin);
      meadowDraw(w,gTime,relative.m,mInv(relative).m,smTex,light.m);
    }
    opaque(scene, VP, v.eye, fw, fh, inMain);
    if (!fades.empty()) {
      static const GLbitfield some[] = {0, 1, 9, 11, 15};
      glEnable(GL_SAMPLE_MASK);
      for (auto &q : fades) {
        const GLbitfield b = some[(int)(q.k * 4 + .5f)];
        glSampleMaski(0, q.rest ? 15 & ~b : b);
        see(view, {q.m}, v.eye, px, 0, 1e9f, &veil);
        opaque(scene, VP, v.eye, fw, fh, {});
      }
      glDisable(GL_SAMPLE_MASK);
    }
    auto thinly = [&](const std::function<void(const std::vector<Batch> &)> &draw) {
      static const GLbitfield some[] = {11, 9, 1};
      if (!any) return;
      glEnable(GL_SAMPLE_MASK);
      for (int k = 0; k < 3; k++)
        if (!inThin[k].empty()) {
          glSampleMaski(0, some[k]);
          draw(inThin[k]);
        }
      glDisable(GL_SAMPLE_MASK);
    };
    thinly([&](const std::vector<Batch> &b) {
      see(view, {}, v.eye, px);
      opaque(scene, VP, v.eye, fw, fh, b);
    });
    if (heldOn) {  // his own body would lie as a shadow over his hands: they look for the sun from a step further out
      static FrameU near_;
      near_ = fr;
      for (mat4 &q : near_.sh) q = q * mTrans(shSun * 1.6f);
      glBindBuffer(GL_UNIFORM_BUFFER, ubo);
      glBufferData(GL_UNIFORM_BUFFER, sizeof near_, &near_, GL_STREAM_DRAW);
      // Preserve submillimetre lens and hand detail even at the edge of town.
      // Lighting still samples the world after the clip-space transform.
      mat4 axes=Vm;
      axes.m[12]=axes.m[13]=axes.m[14]=0;
      mat4 firstPerson=heldP*axes;
      see(Cull(firstPerson,true), {&held}, {}, 0);
      opaque(scene, firstPerson, v.eye, fw, fh, {}, v.eye, true);
      glBindBuffer(GL_UNIFORM_BUFFER, ubo);
      glBufferData(GL_UNIFORM_BUFFER, sizeof fr, &fr, GL_STREAM_DRAW);
    }
    if(!sunnyPlot) drawSky(VP, v.eye, fw, fh);
    glEnable(GL_BLEND);
    glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ZERO, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    see(view, glassy, v.eye, px, 0, 1e9f, &veil);
    common(scene[FM_PANE], v.eye, fw, fh);
    scene[FM_PANE].m("uVP", VP);
    cityProbe.bind(scene[FM_PANE]);
    glazing(scene[FM_PANE]);
    play(FM_PANE);
    play(inMain, FM_PANE);
    thinly([&](const std::vector<Batch> &b) { play(b, FM_PANE); });
    glBlendFuncSeparate(GL_ONE, GL_ONE_MINUS_SRC_ALPHA, GL_ZERO, GL_ONE_MINUS_SRC_ALPHA);
    drawParts(VP, v.eye, fw, fh, sunnyPlot && outFb==0 ? -1 : 0);
    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, msFb);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, hdr.fb);
    glBlitFramebuffer(0, 0, W, H, 0, 0, W, H, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    // Sunny already has its own lens, colour curve and bloom. Use it once.
    if(sunnyPlot && outFb==0) {
      meadowFinish(hdr.tex,zeroDepth,nearZ,v.fade);
      glDisable(GL_DEPTH_TEST);
      glBindFramebuffer(GL_FRAMEBUFFER,0);
      glViewport(0,0,outW,outH);
      clockStop();
      return;
    }
    // post
    vec3 sp = v.eye + sun * 100.f;
    const float *m = VP.m;
    float cw = m[3] * sp.x + m[7] * sp.y + m[11] * sp.z + m[15];
    vec3 c = xform(VP, sp);
    vec3 ss{0, 0, 0};
    if (cw > 0 && sunCol.x > .3f) ss = {c.x / cw * .5f + .5f, c.y / cw * .5f + .5f, sat(dot(fwd, sun) * 2.f - .4f) * sat(sunCol.x)};
    glDisable(GL_DEPTH_TEST);
    auto tri = [] { glDrawArrays(GL_TRIANGLES, 0, 3); };
    full(zT);
    linz.use();
    tex(TU_C, gMetal ? GL_TEXTURE_2D : GL_TEXTURE_2D_MULTISAMPLE, gMetal ? zeroDepth : msDep);
    linz.m("uP", P);
    tri();
    tex(TU_A, GL_TEXTURE_2D, hdr.tex);
    const bool river = !(SK & 128) && v.eye.x < -150 || v.eye.x > 1500 || v.eye.y > 25;
    const float th = tanf(v.fov * .5f);
    const vec3 rt = norm(cross(fwd, upv)), rgt = rt * (th * W / H), top = cross(rt, fwd) * th;
    auto rays = [&](Prog &p) {
      p.v3("uFwd", fwd);
      p.v3("uRight", rgt);
      p.v3("uUp", top);
    };
    const bool reflectScene = !bare && (raining || river || fr.envA.x > .05f);
    if (reflectScene) {
      tex(TU_A, GL_TEXTURE_2D, hdr.tex);
      glGenerateMipmap(GL_TEXTURE_2D);
      full(ssrT);
      common(ssr, v.eye, (float)ssrT.w, (float)ssrT.h);
      ssr.m("uVP", VP);
      ssr.f("uStir", smooth_ ? tick % 8 : 0);
      rays(ssr);
      tri();
    }
    const int airSteps = bare || grade < 1 || (sunCol.y < .25f && dust.empty()) ? 0 : grade > 2 ? 10 : grade > 1 ? 8 : 6;  // by moonlight one sees no difference
    const bool drawAir = (!air_.empty() || airSteps) && !bare;
    if (drawAir) {
      full(airT);
      common(air, v.eye, (float)airT.w, (float)airT.h);
      rays(air);
      if (!air_.empty()) glUniform4fv(air.u("uL"), (GLsizei)air_.size(), &air_[0].x);
      const int clouds = airSteps ? std::min(8, (int)dust.size()) : 0;
      if (clouds) glUniform4fv(air.u("uDust"), clouds * 2, &dust[0].at.x);
      air.i("uDn", clouds);
      air.i("uSteps", airSteps);
      air.f("uJt", smooth_ ? fmodf(tick * .6180340f, 1.f) : 0);
      air.i("uN", (int)air_.size() / 3);
      air.f("uDens", .010f + .018f * fr.envA.z + .10f * sat(gEnv.fog));
      tri();
    }
    // Air reads depth and shadows only. Finish both half-size targets before
    // opening HDR, so Metal can keep the two blends in one tile pass.
    if (reflectScene || drawAir) {
      glBindFramebuffer(GL_FRAMEBUFFER, hdr.fb);
      glViewport(0, 0, W, H);
      glEnable(GL_BLEND);
      if (reflectScene) {
        tex(TU_D, GL_TEXTURE_2D, ssrT.tex);
        ssrMix.use();
        glBlendFuncSeparate(GL_DST_ALPHA, GL_ONE, GL_ZERO, GL_ONE);
        tri();
      }
      if (drawAir) {
        tex(TU_A, GL_TEXTURE_2D, airT.tex);
        airMix.use();
        glBlendFuncSeparate(GL_ONE, GL_SRC_ALPHA, GL_ZERO, GL_ONE);
        tri();
        tex(TU_A, GL_TEXTURE_2D, hdr.tex);
      }
      glDisable(GL_BLEND);
    }
    if (sootAt < parts.size()) {
      glBindFramebuffer(GL_FRAMEBUFFER, hdr.fb);
      glViewport(0, 0, W, H);
      tex(TU_A, GL_TEXTURE_2D, 0);
      glEnable(GL_BLEND);
      glBlendFuncSeparate(GL_ONE, GL_ONE_MINUS_SRC_ALPHA, GL_ZERO, GL_ONE);
      drawParts(VP, v.eye, fw, fh, 1);
      glDisable(GL_BLEND);
      glBindVertexArray(emptyVao);
      tex(TU_A, GL_TEXTURE_2D, hdr.tex);
    }
    full(aoT);
    common(ao, v.eye, (float)aoT.w, (float)aoT.h);
    ao.m("uP", P);
    const vec3 rgt1 = norm(rgt), sv = norm(shSun);
    ao.v3("uSunV", {dot(sv, rgt1), dot(sv, cross(rgt1, fwd)), -dot(sv, fwd)});
    const vec3 bv = own - v.eye;
    ao.v3("uBody", ownMap ? vec3{dot(bv, rgt1), dot(bv, cross(rgt1, fwd)), -dot(bv, fwd)} : vec3{0, 0, 1});
    ao.v3("uUpV", {rgt1.y, cross(rgt1, fwd).y, -fwd.y});
    const vec3 flash=flashAt-v.eye;
    ao.v3("uBlastV",{dot(flash,rgt1),dot(flash,cross(rgt1,fwd)),-dot(flash,fwd)});
    ao.f("uBlastPower",grade>=2 && !lite && touch && !bare ? flashPower : 0.f);
    ao.f("uNear", nearZ);
    ao.f("uTouch", touch && lit && !bare ? 1 : 0);
    tri();
    full(aoB);
    common(blur, v.eye, (float)aoT.w, (float)aoT.h);
    tex(TU_A, GL_TEXTURE_2D, aoT.tex);
    blur.v3("uSunS", ss);
    tri();
    GLuint pic = hdr.tex;
    if (smooth_) {
      const bool keep = seen == tick - 1 && len(v.eye - lastEye) < 12;
      auto path = [&](Prog &p) {
        common(p, v.eye, (float)velT.w, (float)velT.h);
        rays(p);
        p.m("uPrev", keep ? wasVP : still);
        p.v2("uJit", jit.x, jit.y);
      };
      full(velT);
      path(vel);
      vel.f("uBox", 0);
      tri();
      if (keep && !movers.empty()) {
        path(velBox);
        velBox.f("uBox", 1);
        for (const Mover &q : movers) {
          velBox.m("uVP", VP * q.now);
          velBox.m("uInv", mInv(q.now));
          velBox.m("uWas", q.was);
          velBox.v3("uMid", q.mid);
          velBox.v3("uHalf", q.half);
          glDrawArrays(GL_TRIANGLES, 0, 36);
        }
      }
      const Target &old = past[tick & 1];
      Target &now = past[~tick & 1];
      full(now);
      common(taa, v.eye, (float)W, (float)H);
      taa.f("uKeep", keep ? 1 : 0);
      taa.f("uFresh",v.optic.fresh);
      tex(TU_A, GL_TEXTURE_2D, hdr.tex);
      tex(TU_C, GL_TEXTURE_2D, velT.tex);
      tex(TU_D, GL_TEXTURE_2D, old.tex);
      tex(TU_E, GL_TEXTURE_2D, aoB.tex);
      tri();
      pic = now.tex;
      if ((shutter > 0 && keep && !lite) || gEnv.rain > .02f) {  // rain is drawn over it below and must not get into the past
        full(hdr);
        common(smear, v.eye, (float)W, (float)H);
        // Reduce the simulated exposure when supersampling. A lower frame
        // rate would otherwise blur a walking face across more pixels.
        const float exposure = W > outW ? std::min(.15f,shutter) : shutter;
        smear.f("uSubjectBlur",v.subjectBlur);
        if(v.subjectBlur<1) {
          smear.v2("uFilm",th*W/H,th);
          smear.v3("uSubjectLo",v.subjectLo);
          smear.v3("uSubjectHi",v.subjectHi);
          smear.f("uImpactBlur",v.impactBlur);
          if(v.impactBlur<1) {
            smear.m("uImpactLocal",v.impactLocal*mInv(Vm));
            smear.v3("uImpactHalf",v.impactHalf);
          }
        }
        smear.f("uShutter", keep && !lite ? exposure * (v.optic.pupil>0 ? v.optic.exposure : 1.f) : 0);
        tex(TU_A, GL_TEXTURE_2D, pic);
        tri();
        pic = hdr.tex;
      }
      tex(TU_C, gMetal ? GL_TEXTURE_2D : GL_TEXTURE_2D_MULTISAMPLE, gMetal ? zeroDepth : msDep);
      tex(TU_A, GL_TEXTURE_2D, pic);
      wasVP = still;
      seen = tick;
    }
    ++tick;
    movers.clear();
    if (gEnv.rain > .02f) {  // after the smoothing, which would take the streaks for flicker
      glBindFramebuffer(GL_FRAMEBUFFER, hdr.fb);
      glViewport(0, 0, W, H);
      tex(TU_E, GL_TEXTURE_2D, roofTex);
      tex(TU_A, GL_TEXTURE_2D, 0);
      common(rainP, v.eye, fw, fh);
      rainP.m("uVP", VP);
      glEnable(GL_BLEND);
      glBlendFuncSeparate(GL_ONE, GL_ONE_MINUS_SRC_ALPHA, GL_ZERO, GL_ONE);
      glBindVertexArray(emptyVao);
      glDrawArrays(GL_TRIANGLES, 0, 6 * 14000);
      glDisable(GL_BLEND);
      tex(TU_A, GL_TEXTURE_2D, pic);
    }
    {
      const bool cut = len(v.eye - lastEye) > 12 || fabsf(gEnv.hour - lastHour) > .2f;
      const float dt = clampf(gTime - lastT, 0, .1f);
      lastEye = v.eye;
      lastHour = gEnv.hour;
      lastT = gTime;
      full(eyeT);
      common(meter, v.eye, 1, 1);
      meter.f("uRate", cut ? 1.f : 1 - expf(-1.4f * dt));
      if (cut)
        glDisable(GL_BLEND);
      else
        glEnable(GL_BLEND);
      glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ZERO, GL_ONE);
      tri();
      glDisable(GL_BLEND);
      tex(TU_METER, GL_TEXTURE_2D, eyeT.tex);
    }
    down.use();
    if(v.optic.pupil>0) {
      // Borrow two bloom levels before they are filled. Only the tiny
      // final field (30 x 16 at 1080p) lives through to the post pass.
      if(!peripheral.fb) peripheral=makeTarget(std::max(1,W/64),std::max(1,H/64),GL_R11F_G11F_B10F,false);
      GLuint source=pic;
      down.f("uFirst",0);
      for(Target *dest:{&bloom[0],&bloom[2],&peripheral}){
        full(*dest);
        tex(TU_A,GL_TEXTURE_2D,source);
        tri();
        source=dest->tex;
      }
    }
    for (int i = 0; i < BL; i++) {
      full(bloom[i]);
      tex(TU_A, GL_TEXTURE_2D, i ? bloom[i - 1].tex : pic);
      down.f("uFirst", i ? 0 : 1);
      tri();
    }
    up.use();
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE);
    for (int i = BL - 1; i > 0; i--) {
      full(bloom[i - 1]);
      tex(TU_A, GL_TEXTURE_2D, bloom[i].tex);
      tri();
    }
    glDisable(GL_BLEND);
    const bool sharpen = gMetal && W < outW;  // the finished picture is enlarged by MetalFX, which keeps edges that plain stretching blurs
    if (sharpen) {
      if (up_.w != W || up_.h != H) freeTarget(up_), up_ = makeTarget(W, H, GL_RGB10_A2, false);
      full(up_);
      common(post, v.eye, (float)W, (float)H);
    } else {
      glBindFramebuffer(GL_FRAMEBUFFER, outFb);
      glViewport(0, 0, outW, outH);
      glBindVertexArray(emptyVao);
      common(post, v.eye, (float)outW, (float)outH);
    }
    tex(TU_A, GL_TEXTURE_2D, pic);
    tex(TU_D, GL_TEXTURE_2D, bloom[0].tex);
    tex(TU_E, GL_TEXTURE_2D, aoB.tex);
    post.v3("uSunS", ss);
    post.f("uDone", smooth_ ? (sharpen ? 2 : 1) : 0);
    post.f("uPunch", fr.pal[12].w>0?fr.pal[12].w:lerp(punch - .02f, punch, fr.envA.x));  // softer by day
    post.f("uVhs", v.vhs);
    post.f("uPupil",v.optic.pupil);
    tex(TU_REFL,GL_TEXTURE_2D,v.optic.pupil>0 ? peripheral.tex : bloom[0].tex);
    post.f("uBodyLens", v.bodyLens);
    vec4 heat[2]{};
    int used=0;
    for (int i=0;i<heatCount;++i) {
      const float z=dot(heatAt[i]-v.eye,fwd);
      if (z<2 || z>42) continue;
      const vec3 clip=xform(VP,heatAt[i]);
      heat[used++]={.5f+.5f*clip.x/z,.5f+.5f*clip.y/z,z,2*th*z/1.53f};
    }
    glUniform4fv(post.u("uHeat"),2,&heat[0].x);
    post.f("uDof", v.dof);
    post.f("uHeld", lite ? 0 : v.held);
    post.f("uFocus", v.focus);
    post.f("uFade", v.fade);
    post.f("uSat", v.sat);
    post.f("uUnder", v.under);
    post.v3("uSkew", {top.y, rgt.y, fwd.y});
    post.f("uNear", nearZ);
    post.f("uFar", farZ);
    tri();
    usedMetalFX = sharpen && gfxUpscale(up_.tex, outFb);
    if (sharpen && !usedMetalFX) {
      glBindFramebuffer(GL_FRAMEBUFFER, outFb);
      glViewport(0, 0, outW, outH);
      tex(TU_A, GL_TEXTURE_2D, up_.tex);
      copy.use();
      tri();
    }
    clockStop();
  }
  vec3 roofAt{1e9f, 0, 0};
  int roofVer = -1;
};
static Renderer R;
