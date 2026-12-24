// A "photograph" of a place in the game: every ray of light followed as in nature, however long it takes. The aim for the look of the game itself.
//   photo metal DIR [w h [rays per pixel]]      writes game.png, colour.png, normal.png, glow.png and photo.png
// The surfaces are those of the game's own shaders (Renderer gView), the light is not.
// shortcut: daylight only and no clouds or lamps; add R's light list when nights are to be compared.
#define LOOK_LIBRARY
#include "look.cpp"

struct Tri {
  vec3 a, e1, e2, n, col;
  float rough, glow;
  uint8_t mat, par;
};
struct Node {
  vec3 lo, hi;
  int at, n;  // n > 0: a leaf with tri[at ..]; else its children are at, at + 1
};
static std::vector<Tri> tri;
static std::vector<Node> node;
static float axis(vec3 v, int k) { return k == 0 ? v.x : k == 1 ? v.y : v.z; }
static vec3 lo3(vec3 a, vec3 b) { return {std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z)}; }
static vec3 hi3(vec3 a, vec3 b) { return {std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z)}; }
static vec3 mul3(vec3 a, vec3 b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
static vec3 xyz(vec4 v) { return {v.x, v.y, v.z}; }

static void build() {
  node.clear(), node.reserve(tri.size()), node.push_back({{}, {}, 0, (int)tri.size()});
  for (size_t q = 0; q < node.size(); q++) {
    vec3 lo{1e9f, 1e9f, 1e9f}, hi = lo * -1.f, cl = lo, ch = hi;
    const int at = node[q].at, n = node[q].n;
    for (int i = at; i < at + n; i++) {
      const Tri &t = tri[i];
      const vec3 b = t.a + t.e1, c = t.a + t.e2, m = t.a + (t.e1 + t.e2) / 3.f;
      lo = lo3(lo, lo3(t.a, lo3(b, c))), hi = hi3(hi, hi3(t.a, hi3(b, c))), cl = lo3(cl, m), ch = hi3(ch, m);
    }
    node[q].lo = lo, node[q].hi = hi;
    if (n <= 4) continue;
    const vec3 d = ch - cl;
    const int k = d.x > d.y && d.x > d.z ? 0 : d.y > d.z ? 1 : 2;
    const float o = axis(cl, k), w_ = axis(d, k);
    if (w_ < 1e-6f) continue;
    // sixteen bins, split where the surface rule expects the least work
    struct Bin { vec3 lo{1e9f, 1e9f, 1e9f}, hi{-1e9f, -1e9f, -1e9f}; int n = 0; } bin[16];
    auto of = [&](const Tri &t) { return std::min(15, (int)((axis(t.a + (t.e1 + t.e2) / 3.f, k) - o) / w_ * 16)); };
    for (int i = at; i < at + n; i++) {
      Bin &b = bin[of(tri[i])];
      const Tri &t = tri[i];
      b.lo = lo3(b.lo, lo3(t.a, lo3(t.a + t.e1, t.a + t.e2))), b.hi = hi3(b.hi, hi3(t.a, hi3(t.a + t.e1, t.a + t.e2))), b.n++;
    }
    auto area = [](const Bin &b) { const vec3 s = b.hi - b.lo; return b.n ? (s.x * s.y + s.y * s.z + s.z * s.x) * b.n : 0.f; };
    float right[16] = {}, best = 1e30f;
    Bin a;
    for (int i = 15; i > 0; i--) a.lo = lo3(a.lo, bin[i].lo), a.hi = hi3(a.hi, bin[i].hi), a.n += bin[i].n, right[i] = area(a);
    a = Bin();
    int cut = 8;
    for (int i = 0; i < 15; i++) {
      a.lo = lo3(a.lo, bin[i].lo), a.hi = hi3(a.hi, bin[i].hi), a.n += bin[i].n;
      if (const float c = area(a) + right[i + 1]; a.n && a.n < n && c < best) best = c, cut = i + 1;
    }
    const int m = (int)(std::partition(tri.begin() + at, tri.begin() + at + n, [&](const Tri &t) { return of(t) < cut; }) - tri.begin()) - at;
    if (m == 0 || m == n) continue;
    const int kid = (int)node.size();
    node[q].at = kid, node[q].n = 0;
    node.push_back({{}, {}, at, m}), node.push_back({{}, {}, at + m, n - m});
  }
}
static bool seeThrough(int mat) { return mat == M_PANE; }
static float cover(int mat) { return mat == M_LEAF ? .5f : mat == M_FENCE ? .3f : 1.f; }  // how much of the card there is
static float rnd(uint32_t &s) { return s = s * 747796405u + 2891336453u, (((s >> ((s >> 28) + 4)) ^ s) * 277803737u >> 8) * (1.f / 16777216.f); }
// The first triangle on the way, or -1. any: whichever, for shadows; panes let the sun through.
static int hit(vec3 o, vec3 d, float &far_, uint32_t &seed, bool any, bool panes) {
  const vec3 inv{1 / (fabsf(d.x) < 1e-9f ? 1e-9f : d.x), 1 / (fabsf(d.y) < 1e-9f ? 1e-9f : d.y), 1 / (fabsf(d.z) < 1e-9f ? 1e-9f : d.z)};
  auto box = [&](const Node &b) {
    const vec3 p = mul3(b.lo - o, inv), q = mul3(b.hi - o, inv);
    const float t0 = std::max({std::min(p.x, q.x), std::min(p.y, q.y), std::min(p.z, q.z), 0.f}), t1 = std::min({std::max(p.x, q.x), std::max(p.y, q.y), std::max(p.z, q.z), far_});
    return t0 <= t1 ? t0 : 1e30f;
  };
  int stack[96], n = 0, got = -1;
  if (box(node[0]) > 1e29f) return -1;
  stack[n++] = 0;
  while (n) {
    const Node &b = node[stack[--n]];
    if (b.n) {
      for (int i = b.at; i < b.at + b.n; i++) {
        const Tri &t = tri[i];
        const vec3 p = cross(d, t.e2);
        const float det = dot(t.e1, p);
        if (fabsf(det) < 1e-12f) continue;
        const vec3 s = o - t.a;
        const float u = dot(s, p) / det;
        if (u < 0 || u > 1) continue;
        const vec3 q = cross(s, t.e1);
        const float v = dot(d, q) / det, l = dot(t.e2, q) / det;
        if (v < 0 || u + v > 1 || l < 1e-4f || l >= far_) continue;
        if (!panes && seeThrough(t.mat)) continue;
        if (const float c = cover(t.mat); c < 1 && rnd(seed) > c) continue;
        far_ = l, got = i;
        if (any) return got;
      }
      continue;
    }
    const float t0 = box(node[b.at]), t1 = box(node[b.at + 1]);
    const bool swap = t1 < t0;
    if (std::max(t0, t1) < 1e29f) stack[n++] = b.at + (swap ? 0 : 1);
    if (std::min(t0, t1) < 1e29f) stack[n++] = b.at + (swap ? 1 : 0);
  }
  return got;
}
static vec3 sky(vec3 d) {  // skyCol of the shaders
  auto P = [](int i) { return xyz(R.fr.pal[i]); };
  auto side = [](vec3 v) { return norm(vec3{v.x + 1e-5f, 0, v.z + 1e-5f}); };
  const float h = clampf(d.y, 0, 1), s = std::max(dot(d, R.sun), 0.f), az = dot(side(d), side(R.sun)) * .5f + .5f, a3 = az * az * az;
  const vec3 c = lerp(lerp(lerp(P(1), P(0), a3), lerp(P(3), P(2), a3 * az), smooth(0, .26f, h)), P(4), smooth(.12f, .80f, h));
  return c + P(5) * (powf(s, 7) * .42f + powf(s, 80) * 1.1f);
}
static vec3 around(vec3 n, float u, float v, float power) {  // a direction about n; power 1: as a matt surface scatters
  const vec3 t = norm(fabsf(n.y) < .9f ? cross(n, vec3{0, 1, 0}) : cross(n, vec3{1, 0, 0})), b = cross(n, t);
  const float c = powf(1 - u, 1 / (power + 1)), s = sqrtf(std::max(0.f, 1 - c * c)), f = v * 2 * PI;
  return t * (s * cosf(f)) + b * (s * sinf(f)) + n * c;
}
struct Pic {
  std::vector<uint8_t> p;
  vec3 at(int x, int y) const {  // y from the top, linear
    const uint8_t *q = &p[((size_t)(h - 1 - y) * w + x) * 4];
    return {powf(q[0] / 255.f, 2.2f), powf(q[1] / 255.f, 2.2f), powf(q[2] / 255.f, 2.2f)};
  }
  void read() { p.resize((size_t)w * h * 4), glBindFramebuffer(GL_FRAMEBUFFER, fb), glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, p.data()); }
};
static vec3 film(vec3 c) {  // the curve of FS_POST
  auto M = [](const float *m, vec3 v) { return vec3{m[0] * v.x + m[3] * v.y + m[6] * v.z, m[1] * v.x + m[4] * v.y + m[7] * v.z, m[2] * v.x + m[5] * v.y + m[8] * v.z}; };
  static const float A[9] = {.842479062f, .0423282423f, .0423756549f, .0784336f, .878468636f, .0784336f, .0792237451f, .0791661275f, .879142974f},
                     B[9] = {1.196879005f, -.0528968518f, -.0529716355f, -.0980208811f, 1.15190313f, -.0980434501f, -.0990297441f, -.0989611768f, 1.151073673f};
  c = M(A, c);
  auto f = [](float x) {
    x = clampf((log2f(std::max(x, 1e-6f)) + 12.47393f) / 16.5f, 0, 1);
    const float a = x * x, b = a * a;
    return std::max(0.f, 15.5f * b * a - 40.14f * b * x + 31.96f * b - 6.868f * a * x + .4298f * a + .1191f * x - .00232f);
  };
  c = M(B, {f(c.x), f(c.y), f(c.z)});
  auto g = [](float x) { return x = clampf(x, 0, 1), lerp(x, x * x * (3 - 2 * x), .52f); };
  return {g(c.x), g(c.y), g(c.z)};
}
int main(int argc, char **argv) {
  if (argc < 3) return 1;
  const std::string dir = argv[2];
  w = argc > 4 ? atoi(argv[3]) : 1280, h = argc > 4 ? atoi(argv[4]) : 720;
  const int rays = argc > 5 ? atoi(argv[5]) : 96;
  GpuMesh::keep = true;
  boot(!strcmp(argv[1], "metal"));
  game.in.hit[K_OK] = true;
  step(2);
  fps.on = false;
  front.setQuality(3);
  if (getenv("SKIP")) R.skip = atoi(getenv("SKIP"));
  player.toFoot({-33, 0, -1}, 0);
  gEnv.rate = 0, gEnv.hour = 15, gEnv.rain = gEnv.wet = 0;
  View v;
  v.eye = {-39, 1.65f, 2}, v.at = {-18, 2.4f, -7}, v.fov = 1.05f;
  if (getenv("HOUR")) gEnv.hour = (float)atof(getenv("HOUR"));
  if (const char *e = getenv("EYE")) sscanf(e, "%f,%f,%f,%f,%f,%f", &v.eye.x, &v.eye.y, &v.eye.z, &v.at.x, &v.at.y, &v.at.z);
  for (int i = 0; i < 8; i++) gEnv.rain = gEnv.wet = 0, game.advance(1 / 60.f), game.draw(v, 1 / 60.f, fb, w, h, 1, false), done();
  if (!rays) {  // only the picture of the game, its colours and the light from all around. AT=x,y (shares of the picture, from the top left): their values
    float ax = .5f, ay = .5f;
    if (const char *e = getenv("AT")) sscanf(e, "%f,%f", &ax, &ay);
    for (int k : {0, 1, 4, 5, 6}) {
      if (k) gView = k, R.programs([](float) {});
      for (int i = 0; i < 10; i++) game.draw(v, 1e-4f, fb, w, h, 1, false), done();
      Pic p;
      p.read(), png(dir + (k == 0 ? "/game.png" : k == 1 ? "/colour.png" : k == 4 ? "/around.png" : k == 5 ? "/raw.png" : "/corners.png"));
      const vec3 c = p.at((int)(ax * w), (int)(ay * h)) * (k == 4 || k == 5 ? 2.f : 1.f);
      printf("view %d at %.2f %.2f: %.3f %.3f %.3f\n", k, ax, ay, c.x, c.y, c.z);
    }
    printf("sun %.2f %.2f %.2f\n", R.sunCol.x, R.sunCol.y, R.sunCol.z), fflush(stdout);
    _Exit(0);
  }
  Pic pic[4];
  static const char *NAME[] = {"game", "colour", "normal", "glow"};
  for (int k = 0; k < 4; k++) {
    if (k) gView = k, R.programs([](float) {});
    for (int i = 0; i < 10; i++) game.draw(v, 1e-4f, fb, w, h, 1, false), done();
    pic[k].read(), png(dir + "/" + NAME[k] + ".png");
  }
  // ---- the triangles ----
  auto add = [&](const GpuMesh *m, const mat4 *x, vec4 tint) {
    const auto it = GpuMesh::kept.find(m->vb);
    if (it == GpuMesh::kept.end()) return;
    const Cooked &c = it->second;
    for (auto &q : c.ch)
      for (uint32_t i = q.first[0]; i + 2 < q.first[0] + q.n[0]; i += 3) {
        const GVtx *g[3] = {&c.v[c.i[i]], &c.v[c.i[i + 1]], &c.v[c.i[i + 2]]};
        vec3 p[3], col;
        for (int k = 0; k < 3; k++) p[k] = x ? xform(*x, g[k]->p) : g[k]->p, col += vec3{powf(g[k]->c[0] / 255.f, 2.2f), powf(g[k]->c[1] / 255.f, 2.2f), powf(g[k]->c[2] / 255.f, 2.2f)} / 3.f;
        if (len(p[0] - v.eye) > 260) continue;
        Tri t;
        t.a = p[0], t.e1 = p[1] - p[0], t.e2 = p[2] - p[0];
        const vec3 n = cross(t.e1, t.e2);
        if (dot(n, n) < 1e-16f) continue;
        t.n = norm(n), t.mat = g[0]->m[0], t.rough = g[0]->m[1] / 255.f, t.glow = g[0]->m[2] / 255.f * 8, t.par = g[0]->m[3];
        if (t.mat == M_CARPAINT && tint.w > 0) col = mul3(col, xyz(tint));
        if (t.mat == M_SIGN) col = col * .35f;
        t.col = col;
        tri.push_back(t);
      }
  };
  for (auto *m : R.shown) add(m, nullptr, {});
  for (auto &i : R.shownInst) add(i.m, &i.x, i.tint);
  double t0 = ms();
  build();
  fprintf(stderr, "%zu triangles from %zu meshes and %zu instances, tree in %.0f ms\n", tri.size(), R.shown.size(), R.shownInst.size(), ms() - t0);
  // ---- the light ----
  const vec3 sun = R.sun, sunCol = R.sunCol, fw = norm(v.at - v.eye), rt = norm(cross(fw, vec3{0, 1, 0})), up = cross(rt, fw);
  const float ty = tanf(v.fov * .5f), tx = ty * w / h;
  std::vector<vec3> out((size_t)w * h);
  std::atomic<int> off{0};
  t0 = ms();
  inParallel(h, [&](int y) {
    for (int x = 0; x < w; x++) {
      uint32_t seed = (uint32_t)(y * w + x) * 2654435761u + 7;
      const vec3 d0 = norm(fw + rt * ((x + .5f) / w * 2 - 1) * tx + up * (1 - (y + .5f) / h * 2) * ty);
      vec3 sum;
      for (int s = 0; s < rays; s++) {
        vec3 o = v.eye, d = d0, k{1, 1, 1}, got;
        bool first = true;  // still on the way from the camera: colour, normal and glow come from the game's pictures
        for (int bounce = 0; bounce < 6; bounce++) {
          float l = 1e9f;
          const int i = hit(o, d, l, seed, false, true);
          if (i < 0) {
            got += mul3(k, first ? pic[3].at(x, y) * 8.f : sky(d));
            break;
          }
          const Tri &t = tri[i];
          const vec3 at = o + d * l;
          vec3 g = dot(t.n, d) > 0 ? t.n * -1.f : t.n;
          if (seeThrough(t.mat)) {
            const float f = .04f + .96f * powf(1 - clampf(-dot(g, d), 0, 1), 5);
            if (rnd(seed) < f * 1.9f)
              o = at + g * 1e-3f, d = d - g * (2 * dot(d, g)), first = false;  // both faces of the pane mirror
            else
              o = at + d * 1e-3f, k = k * .96f;
            continue;
          }
          vec3 n = g, col = t.col, glow = t.col * t.glow;
          if (first) {
            col = pic[1].at(x, y), glow = pic[3].at(x, y) * 8.f;
            const uint8_t *q = &pic[2].p[((size_t)(h - 1 - y) * w + x) * 4];
            auto un = [](uint8_t b) { return powf(b / 255.f, 2.2f) * 2 - 1; };
            n = norm(vec3{un(q[0]), un(q[1]), un(q[2])});
            if (dot(n, g) < .1f) n = g;
            first = false;
          }
          got += mul3(k, glow);
          const bool metal = t.mat == M_METAL, coat = t.mat == M_CARPAINT;
          const float r = coat ? .03f : std::max(t.rough, .05f), f0 = metal ? .6f : .04f, f = f0 + (1 - f0) * powf(1 - clampf(-dot(n, d), 0, 1), 5) * (1 - r);
          const vec3 mir = d - n * (2 * dot(d, n));
          const float ps = clampf(f, .05f, .95f);
          if (rnd(seed) < ps) {
            k = k * (f / ps);
            if (metal) k = mul3(k, lerp(vec3{1, 1, 1}, col, .8f));
            d = around(mir, rnd(seed), rnd(seed), 2 / std::max(r * r * r * r, 1e-5f));
            if (dot(d, g) <= 0) break;
          } else {
            k = mul3(k, col) * ((1 - f) / (1 - ps));
            if (metal) k = k * .3f;
            const vec3 to = around(sun, rnd(seed), rnd(seed), 60000);
            float far_ = 1e9f;
            const float c = dot(n, to);
            if (c > 0 && dot(g, to) > 0 && hit(at + g * 2e-3f, to, far_, seed, true, false) < 0) got += mul3(k, sunCol) * c;
            d = around(n, rnd(seed), rnd(seed), 1);
            if (dot(d, g) <= 0) break;
          }
          o = at + g * 1e-3f;
          if (const float p = std::max({k.x, k.y, k.z}); bounce > 1) {
            if (rnd(seed) > p) break;
            k = k / std::max(p, 1e-3f);
          }
        }
        const float m = std::max({got.x, got.y, got.z});
        sum += m > 20 ? got * (20 / m) : got;
      }
      out[(size_t)y * w + x] = sum / (float)rays;
    }
  });
  fprintf(stderr, "%d rays a pixel in %.0f s\n", rays, (ms() - t0) / 1000);
  // ---- exposed so that it is as bright as the picture of the game ----
  auto lum = [](vec3 c) { return c.x * .3f + c.y * .59f + c.z * .11f; };
  double want = 0;
  for (int i = 0; i < w * h; i++) want += lum(vec3{(float)pic[0].p[i * 4], (float)pic[0].p[i * 4 + 1], (float)pic[0].p[i * 4 + 2]}) / 255 / (w * h);
  float ex = 1;
  for (float s = 4; s > 1.01f; s = sqrtf(s)) {
    double is = 0;
    for (int i = 0; i < w * h; i += 7) is += lum(film(out[i] * ex)) * 7 / (w * h);
    ex *= is < want ? s : 1 / s;
  }
  fprintf(stderr, "exposure %.2f, mean %.2f\n", ex, want);
  std::vector<uint8_t> px((size_t)w * h * 4, 255);
  for (int y = 0; y < h; y++)
    for (int x = 0; x < w; x++) {
      const vec3 c = film(out[(size_t)y * w + x] * ex);
      uint8_t *q = &px[((size_t)(h - 1 - y) * w + x) * 4];
      q[0] = (uint8_t)(c.x * 255), q[1] = (uint8_t)(c.y * 255), q[2] = (uint8_t)(c.z * 255);
    }
  writePng(dir + "/photo.png", px);
  _Exit(0);
}
