// What a bullet leaves in a wall, a post or the road: a shallow bowl of fresh material round a dark bore. The bowl is flat, only its normals lean inwards,
// so lamps and sun shade it like a hollow without a cut in the wall.
#pragma once
struct Pocks {
  enum { STONE, BRICK, SHEET, TIMBER, TAR, EARTH, KINDS };
  static const int MOST = 400, SHAPES = 3;
  struct Pock {
    vec3 p, n;
    float rad, turn, t;
    int kind = -1, shape;
  };
  Pock ring[MOST];
  long made = 0;
  int look = 0;  // the one whose wall is asked next whether it still stands
  GpuMesh mesh[KINDS][SHAPES];
  static int of(int sf) { return sf == SF_METAL ? SHEET : sf == SF_WOOD ? TIMBER : sf == SF_BRICK ? BRICK : sf == SF_ASPHALT ? TAR : STONE; }
  static void bowl(MB &m, int kind, Rng r) {  // radius 1, facing +y
    struct Zone { float r, lean; Finish f; };
    static const unsigned FRESH[KINDS] = {0xb4aea2, 0xa8806c, 0xa9acb0, 0xc39a66, 0x5c5953, bloodCall<grid_quarry_soil_mark>().fresh};
    const bool sheet = kind == SHEET, wood = kind == TIMBER;
    const Mat ma = sheet ? M_METAL : M_PLAIN;
    const vec3 c = rgb(FRESH[kind]);
    const vec3 powder = kind == EARTH ? rgb(bloodCall<grid_quarry_soil_mark>().rim) : vec3{.62f, .59f, .54f};
    const Finish raw = S(c, ma, sheet ? .38f : .95f), dusty = S(lerp(c, powder, sheet ? 0.f : .35f), ma, sheet ? .5f : .95f), dark = S(0x0b0a09, M_PLAIN, 1.f);
    const Zone z[] = {{sheet ? .52f : .20f, 0, dark}, {sheet ? .60f : .30f, .9f, sheet ? raw : S(c * .35f, ma, .95f)}, {sheet ? .80f : .58f, sheet ? -.5f : .55f, raw}, {sheet ? 1.f : .86f, sheet ? -.15f : .75f, dusty}, {1.f, .95f, dusty}};
    const int SEG = 24, Z = sheet ? 4 : 5;
    float ragged[SEG];
    for (float &q : ragged) q = sheet ? 1 + r.r(-.05f, .05f) : r.r(.84f, 1.08f);
    m.st = dark;
    const uint32_t mid = m.vert({0, 0, 0}, {0, 1, 0}, {0, 0});
    uint32_t last = 0;
    for (int k = 0; k < Z; k++) {
      m.st = z[k].f;
      const uint32_t at = (uint32_t)m.out->v.size();
      for (int i = 0; i <= SEG; i++) {
        const int s = i % SEG;
        const float a = s * 2 * PI / SEG, wide = lerp(1.f, ragged[s], z[k].r), R_ = z[k].r * wide, l = z[k].lean * (.75f + .25f * ragged[(s * 7 + k) % SEG]);
        const vec3 d{cosf(a), 0, sinf(a)};
        m.vert({d.x * R_, .001f * k, d.z * R_ * (wood ? 1.9f : 1.f)}, norm(d * -l + vec3{0, 1, 0}), {d.x * R_, d.z * R_});  // wood splits along the grain
      }
      for (int i = 0; i < SEG; i++)
        if (!k) m.tri(mid, at + i + 1, at + i);
        else m.tri(last + i, at + i + 1, at + i), m.tri(last + i, last + i + 1, at + i + 1);
      last = at;
    }
  }
  void add(vec3 p, vec3 n, int sf, bool earth=false) {
    if (fx.past || sf == SF_GRASS || sf == SF_DIRT || sf == SF_WATER) return;
    Rng &r = fx.r;
    static const float R_[KINDS] = {.040f, .036f, .011f, .016f, .028f, bloodCall<grid_quarry_soil_mark>().radius};
    const int k = earth ? EARTH : of(sf);
    ring[made++ % MOST] = {p, n, R_[k] * r.r(.75f, 1.25f), k == TIMBER ? 0.f : r.r(0, 6.28f), gTime, k, r.i(SHAPES)};
  }
  void draw(const View &v) {
    if (!mesh[0][0].n)
      for (int k = 0; k < KINDS; k++)
        for (int s = 0; s < SHAPES; s++) {
          Mesh o;
          MB m(&o);
          bowl(m, k, Rng(k * 31 + s + 1));
          mesh[k][s].upload(o);
        }
    Pock &q = ring[look++ % MOST];
    if (q.kind >= 0 && W.ray(q.p + q.n * .06f, q.n * -1.f, .14f) > .139f && q.p.y > terrainY(q.p.x, q.p.z) + .05f) q.kind = -1;  // its wall has come down
    R.thin = -1;  // no shadow of its own: it would seem to stand off the wall
    for (const Pock &o : ring) {
      if (o.kind < 0 || gTime < o.t) continue;
      const vec3 e = o.p - v.eye;
      const float L = len(e);
      if (L > 45 || dot(e, o.n) > 0) continue;
      // Nearer to the eye it covers the same spot and is not buried in the wall. shortcut: 3 cm, pillars that stand out further than what bullets collide
      // with hide theirs; more than that and the shading of touching things draws a dark smear under it.
      const float s = 1 - std::min(fabsf(o.n.y) > .5f ? .012f : .03f, L * .25f) / std::max(L, .5f);
      const vec3 up = fabsf(o.n.y) < .9f ? vec3{0, 1, 0} : vec3{1, 0, 0}, x = norm(cross(up, o.n)), z = cross(x, o.n);
      const float c_ = cosf(o.turn) * o.rad * s, s_ = sinf(o.turn) * o.rad * s;
      mat4 X = mTrans(v.eye + e * s);
      const vec3 X0 = x * c_ + z * s_, Z0 = z * c_ - x * s_, Y0 = o.n * (o.rad * s);
      for (int i = 0; i < 3; i++) X.m[i] = (&X0.x)[i], X.m[4 + i] = (&Y0.x)[i], X.m[8 + i] = (&Z0.x)[i];
      R.inst(&mesh[o.kind][o.shape], X);
    }
    R.thin = 0;
  }
};
static Pocks pocks;
