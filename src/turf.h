// Grass one stands in: patches of single blades round the camera on every lawn and meadow. They take the colour, the normal and the pattern of the ground they grow
// from, so they only add depth and an outline. Not drawn on the lowest level of the graphics.
struct Turf {
  static constexpr float CELL = 1.25f;
  struct Patch {
    bool on = false;
    mat4 x;
    vec4 tint;
  };
  std::unordered_map<int64_t, Patch> at;
  GpuMesh mesh;
  int ver = -1;
  static void blades(Mesh &o, Rng &r) {
    MB m(&o);
    m.rec = nullptr;
    for (int i = 0; i < 150; i++) {
      const float a = r.r(0, TAU), b = r.r(0, TAU), h = r.r(.45f, 1.f) * .105f, w = r.r(.0045f, .0085f), lean = r.r(.15f, .75f) * h, g = r.r(.86f, 1.12f);
      const vec3 p{r.r(-.7f, .7f) * CELL, -.03f, r.r(-.7f, .7f) * CELL}, u = vec3{cosf(a), 0, sinf(a)} * w, l = vec3{cosf(b), 0, sinf(b)} * lean, n = norm(vec3{0, 1, 0} + l * 2.f);
      uint32_t k[5];
      m.st = S(vec3{.74f, .74f, .72f} * g, M_GRASS, .92f), k[0] = m.vert(p - u, n, {0, 0}), k[1] = m.vert(p + u, n, {1, 0});
      m.st = S(vec3{.88f, .88f, .85f} * g, M_GRASS, .85f);
      const vec3 q = p + l * .35f + vec3{0, .03f + h * .6f, 0};
      k[2] = m.vert(q - u * .75f, n, {0, .5f}), k[3] = m.vert(q + u * .75f, n, {1, .5f});
      m.st = S(vec3{.97f, .97f, .92f} * g, M_GRASS, .8f), k[4] = m.vert(p + l + vec3{0, .03f + h, 0}, n, {.5f, 1});
      m.tri(k[0], k[1], k[3]), m.tri(k[0], k[3], k[2]), m.tri(k[2], k[3], k[4]);
    }
  }
  static Patch grow(int i, int j) {
    Patch q;
    Rng r((uint32_t)(i * 73856093) ^ (uint32_t)(j * 19349663));
    const vec3 p{(i + .5f) * CELL + r.r(-.2f, .2f), 0, (j + .5f) * CELL + r.r(-.2f, .2f)};
    const float up = terrainY(p.x, p.z) + 1.2f;
    const Ground g = W.ground(p.x, p.z, up);
    if (g.surf != SF_GRASS || g.n.y < .72f) return q;
    for (vec2 e : {vec2{.75f, .75f}, vec2{-.75f, .75f}, vec2{.75f, -.75f}, vec2{-.75f, -.75f}}) {
      const Ground h = W.ground(p.x + e.x, p.z + e.y, up);
      if (h.surf != SF_GRASS || fabsf(h.y - g.y) > .8f) return q;
    }
    vec3 c{p.x, g.y, p.z}, n;
    if (W.collide(c, .5f, .25f, 1.5f, n)) return q;  // a wall, a trunk, a floor
    const float f = landNoise(p.x * .11f, p.z * .11f);
    const bool wood = inWoods(p.x, p.z), wild = wood || Ridge::inside(p.x, p.z);
    vec3 col = rgb(0x5a6a34);
    if (wild) col = lerp(rgb(0x546338), rgb(0xaba14f), landNoise(.032f * p.x, .039f * p.z)) * (.78f + .36f * landNoise(.125f * p.x, .083f * p.z));
    if (wood) {
      if (landNoise(p.x * .21f, p.z * .19f + 5) > .62f) return q;  // leaves lie too deep here
      col = woodsTint(p.x, p.z);
    }
    const float a = r.r(0, TAU), tall = (wild ? 1.1f + 1.5f * f : .75f + .5f * f) * r.r(.85f, 1.15f);
    const vec3 u = norm(cross(g.n, vec3{cosf(a), 0, sinf(a)})), w = cross(u, g.n);
    q.x.m[0] = u.x, q.x.m[1] = u.y, q.x.m[2] = u.z, q.x.m[4] = g.n.x * tall, q.x.m[5] = g.n.y * tall, q.x.m[6] = g.n.z * tall;
    q.x.m[8] = w.x, q.x.m[9] = w.y, q.x.m[10] = w.z, q.x.m[12] = p.x, q.x.m[13] = g.y, q.x.m[14] = p.z;
    q.tint = {col.x * 1.12f, col.y * 1.12f, col.z * 1.12f, -1};
    q.on = true;
    return q;
  }
  void draw(vec3 eye) {
    if (R.lite || eye.y > terrainY(eye.x, eye.z) + 30) return;
    if (!mesh.n) {
      Rng r(77);
      Mesh m;
      blades(m, r);
      mesh.upload(m);
    }
    if (ver != W.version || at.size() > 6000) at.clear(), ver = W.version;
    const float far_ = R.grade > 2 ? 32.f : R.grade > 1 ? 24.f : 14.f;
    const int n = (int)(far_ / CELL), ci = (int)floorf(eye.x / CELL), cj = (int)floorf(eye.z / CELL);
    const int was = R.thin;
    R.thin = -1;  // seen by the camera only: no shadows, no mirrors
    for (int j = cj - n; j <= cj + n; j++)
      for (int i = ci - n; i <= ci + n; i++) {
        const float d = len(vec2{(i + .5f) * CELL - eye.x, (j + .5f) * CELL - eye.z});
        if (d > far_) continue;
        auto [it, fresh] = at.try_emplace((int64_t)i << 32 | (uint32_t)j);
        if (fresh) it->second = grow(i, j);
        if (!it->second.on) continue;
        mat4 x = it->second.x;
        const float k = 1 - smooth(far_ * .6f, far_, d) * .92f;  // sinks into the ground with distance
        x.m[4] *= k, x.m[5] *= k, x.m[6] *= k;
        R.inst(&mesh, x, it->second.tint);
      }
    R.thin = was;
  }
};
static Turf turf;
