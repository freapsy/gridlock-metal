// What hangs on the walls of the small map: awnings, shop signs, down pipes, lamps, flower boxes, air conditioners and fire escapes. +x points away from the
// wall, whose face lies at x = 0; z runs along it. Each is a BlockTown::Thing held by one piece of wall and falls with it.
namespace BlockFront {
static const float H = Hamlet::ST * Hamlet::V;
static void awning(MB &m, unsigned dark) {  // the top edge at y = 0
  const float w = 1.66f, out = .98f, drop = .40f;
  const int n = 14, k = 4;
  auto at = [&](int i, int j, float under) {
    const float s = (float)j / k, z = lerp(w, -w, (float)i / n);
    return vec3{out * s, -drop * s - .045f * sinf(PI * s) - .012f * sinf(PI * s) * cosf(z * 11) - under, z};
  };
  for (int i = 0; i < n; i++) {
    m.st = S(i & 1 ? 0xd9d2bf : dark, M_CLOTH, .85f);
    for (int j = 0; j < k; j++) {
      m.quad(at(i, j, 0), at(i, j + 1, 0), at(i + 1, j + 1, 0), at(i + 1, j, 0));
      m.quad(at(i + 1, j, .006f), at(i + 1, j + 1, .006f), at(i, j + 1, .006f), at(i, j, .006f));
    }
    const vec3 a = at(i, k, 0), b = at(i + 1, k, 0);  // the scalloped edge
    const float L[5] = {.10f, .155f, .175f, .155f, .10f};
    for (int c = 0; c < 4; c++) {
      const vec3 p = lerp(a, b, c / 4.f), q = lerp(a, b, (c + 1) / 4.f), pl = p - vec3{0, L[c], 0}, ql = q - vec3{0, L[c + 1], 0}, in{-.006f, 0, 0};
      m.quad(pl, ql, q, p), m.quad(ql + in, pl + in, p + in, q + in);
    }
  }
  m.st = S(0x2a2c2e, M_METAL, .5f, 0, .7f);
  m.cyl({.03f, -.02f, -w}, {.03f, -.02f, w}, .035f, .035f, 10);
  m.cyl({out, -drop - .012f, -w}, {out, -drop - .012f, w}, .014f, .014f, 8);
  for (float z : {-w + .03f, w - .03f}) m.tube({{.0f, -.75f, z}, {.35f, -.58f, z}, {out - .02f, -drop - .02f, z}}, .012f, 7), m.box({.01f, -.75f, z}, {.012f, .06f, .025f});
}
static void board(MB &m, vec4 art, unsigned frame) {  // a painted sign in a moulded frame, 3.1 m long; its lower edge at y = 0
  const float w = 1.55f, h = .40f;
  m.st = S(frame, M_WOOD, .6f);
  m.roundBox({.03f, h * .5f, 0}, {.03f, h * .5f, w}, .01f);
  for (float y : {.012f, h - .012f}) m.roundBox({.058f, y, 0}, {.02f, .020f, w + .02f}, .008f);
  for (float z : {-w, w}) m.roundBox({.058f, h * .5f, z}, {.02f, h * .5f, .020f}, .008f);
  m.st = S(0xffffff, M_SIGN, .55f, .05f);
  m.quadUV({.062f, .03f, w - .02f}, {.062f, .03f, -w + .02f}, {.062f, h - .03f, -w + .02f}, {.062f, h - .03f, w - .02f}, art);
}
static void lamp(MB &m) {  // a goose neck over a door
  m.st = S(0x1f2a26, M_METAL, .5f, 0, .5f);
  m.cyl({0, 0, 0}, {.025f, 0, 0}, .06f, .05f, 14);
  m.tube({{.02f, 0, 0}, {.12f, .10f, 0}, {.25f, .15f, 0}, {.36f, .11f, 0}, {.40f, .02f, 0}}, .012f, 8);
  m.cyl({.40f, .03f, 0}, {.40f, -.02f, 0}, .03f, .045f, 14);
  m.cyl({.40f, -.02f, 0}, {.40f, -.10f, 0}, .045f, .15f, 20, false);
  m.st = S(0xe8e2d2, M_PLAIN, .6f);
  m.cyl({.40f, -.101f, 0}, {.40f, -.022f, 0}, .147f, .042f, 20, false);
  m.st = S(0xfff0cf, M_GLOW, .5f, .8f, 240.f/255.f);
  m.ball({.40f, -.075f, 0}, {.035f, .045f, .035f}, 12, 8);
}
static void pendant(MB &m, bool on) {  // hangs from a ceiling at y = 0
  m.st = S(0x2a2622, M_METAL, .5f, 0, .5f);
  m.cyl({0, 0, 0}, {0, -.03f, 0}, .055f, .05f, 16);
  m.cyl({0, -.03f, 0}, {0, -.42f, 0}, .006f, .006f, 6);
  m.cyl({0, -.42f, 0}, {0, -.48f, 0}, .028f, .036f, 14);
  m.cyl({0, -.48f, 0}, {0, -.62f, 0}, .045f, .19f, 24, false);
  m.st = S(0xefe6d2, M_PLAIN, .6f, on ? .35f : 0);
  m.cyl({0, -.621f, 0}, {0, -.482f, 0}, .187f, .042f, 24, false);
  m.st = S(0xfff0cf, M_PLAIN, .4f, on ? 1.f : 0);
  m.ball({0, -.57f, 0}, {.045f, .055f, .045f}, 14, 10);
}
static void flowers(MB &m, unsigned seed) {  // hangs under a sill, its rim at y = 0
  Rng r(seed);
  m.st = S(0x4e5a48, M_WOOD, .8f);
  m.roundBox({.12f, -.09f, 0}, {.10f, .09f, .42f}, .012f);
  m.st = S(0x2f3a2e, M_WOOD, .8f);
  m.roundBox({.12f, -.01f, 0}, {.115f, .015f, .44f}, .006f);
  m.st = S(0x24190f, M_ROCK, 1);
  m.box({.12f, .004f, 0}, {.09f, .004f, .40f});
  m.st = S(0x26282a, M_METAL, .6f, 0, .6f);
  for (float z : {-.28f, .28f}) m.box({.10f, -.19f, z}, {.10f, .008f, .012f}), m.box({.008f, -.26f, z}, {.008f, .08f, .012f});
  static const unsigned G[4] = {0x35551f, 0x44662a, 0x2b4a1c, 0x587a34}, F[4] = {0xb8242c, 0xd8566c, 0xe6e0d6, 0xc7401e};
  auto leaf = [&](vec3 p, vec3 d, float l, float w) {
    const vec3 s = norm(cross(d, vec3{.1f, 1, .2f})) * w, t = p + d * l, c = p + d * (l * .5f);
    m.quad(p, c + s, t, c - s), m.quad(c - s, t, c + s, p);
  };
  for (int i = 0; i < 190; i++) {
    m.st = S(rgb(G[r.i(4)]) * r.r(.8f, 1.2f), M_PLAIN, .7f);
    const vec3 p{r.r(.04f, .21f), r.r(0, .16f), r.r(-.40f, .40f)};
    leaf(p, norm(r.dir() + vec3{.35f, p.x > .16f && r.chance(.4f) ? -1.f : .7f, 0}), r.r(.05f, .10f), r.r(.012f, .022f));
  }
  for (int i = 0; i < 34; i++) {
    const vec3 p{r.r(.05f, .25f), r.r(.12f, .24f), r.r(-.40f, .40f)};
    m.st = S(rgb(F[(seed + (i % 5 == 0)) % 4]) * r.r(.85f, 1.1f), M_PLAIN, .6f);
    for (int k = 0; k < 5; k++) leaf(p, norm(vec3{.4f, .5f, 0} + vec3{.3f * cosf(k * TAU / 5), .5f * cosf(k * TAU / 5), .8f * sinf(k * TAU / 5)}), .034f, .013f);
  }
}
static void cooler(MB &m) {  // sticks out of the lower half of a window, stands on the sill at y = 0
  m.st = S(0xb9b5a8, M_METAL, .6f, 0, .2f);
  m.roundBox({.12f, .20f, 0}, {.22f, .19f, .29f}, .012f);
  m.st = S(0x3a3b3a, M_METAL, .7f, 0, .3f);
  m.box({.341f, .20f, 0}, {.002f, .16f, .26f});
  m.st = S(0xa29e92, M_METAL, .6f, 0, .3f);
  for (int i = 0; i < 26; i++) m.box({.346f, .20f, -.25f + i * .02f}, {.004f, .16f, .0025f});
  for (int s = -1; s <= 1; s += 2)
    for (int i = 0; i < 7; i++) m.box({.22f, .10f + i * .03f, s * .291f}, {.07f, .005f, .003f});
  m.st = S(0x6b4a30, M_METAL, .9f);
  m.box({.30f, .012f, .1f}, {.05f, .006f, .16f});
  m.st = S(0x55585a, M_METAL, .6f, 0, .6f);
  for (float z : {-.2f, .2f}) m.cyl({.30f, .01f, z}, {.0f, -.24f, z}, .010f, .010f, 6);
}
static void pipe(MB &m, bool foot) {  // one storey of a down pipe
  const float x = .07f, r = .042f;
  m.st = S(0x5c625f, M_METAL, .65f, 0, .5f);
  const float y0 = foot ? .20f : 0;
  m.cyl({x, y0, 0}, {x, H + .01f, 0}, r, r, 14, false);
  if (foot) m.tube({{x, y0 + .02f, 0}, {x + .02f, .13f, 0}, {x + .16f, .06f, 0}}, r, 12);
  for (float y : {.45f, H - .45f}) m.cyl({x, y - .02f, 0}, {x, y + .02f, 0}, r + .007f, r + .007f, 14), m.box({.02f, y, 0}, {.02f, .02f, .075f});
  m.cyl({x, H * .5f - .05f, 0}, {x, H * .5f + .05f, 0}, r + .008f, r + .005f, 14);
}
static void escape(MB &m, bool stairs) {  // a landing of a fire escape at y = 0, with the flight up to the next one
  const float w = 1.45f, d = .98f, up = .95f;
  m.st = S(0x1c1e1f, M_METAL, .7f, 0, .4f);
  for (float x : {.03f, d}) m.box({x, 0, 0}, {.02f, .035f, w});
  for (float z : {-w, w}) m.box({d * .5f, 0, z}, {d * .5f, .035f, .02f});
  for (float x = .09f; x < d - .02f; x += .055f)  // a grating one sees the street through; the flight comes up through the gap
    m.bbox({x - .004f, -.012f, stairs ? -w : -w + (x > .5f ? .75f : 0)}, {x + .004f, .016f, w});
  for (float z = -w + .3f; z < w; z += .3f) m.box({d * .5f, -.016f, z}, {d * .5f, .004f, .006f});
  auto bar = [&](vec3 a, vec3 b, float r) { m.cyl(a, b, r, r, 6, false); };
  for (float y : {up * .5f, up}) bar({0, y, -w}, {d, y, -w}, .012f), bar({d, y, -w}, {d, y, w}, .012f), bar({d, y, w}, {0, y, w}, .012f);
  for (float z = -w; z <= w + .01f; z += w / 13) bar({d, 0, z}, {d, up, z}, .007f);
  for (float x = .1f; x < d; x += .11f) bar({x, 0, -w}, {x, up, -w}, .007f), bar({x, 0, w}, {x, up, w}, .007f);
  for (float z : {-w, w}) bar({d - .03f, -.02f, z}, {.02f, -.75f, z}, .014f), m.box({.01f, -.75f, z}, {.012f, .09f, .03f});
  if (!stairs) return;
  const vec3 a{.70f, 0, w - .25f}, b{.70f, H, -w + .55f};
  for (float o : {-.24f, .24f}) {
    const vec3 s{o, 0, 0};
    m.tube({a + s, b + s}, .022f, 4), bar(a + s + vec3{0, .8f, 0}, b + s + vec3{0, .8f, 0}, .011f);
    for (int i = 0; i < 4; i++) bar(lerp(a, b, i / 3.5f) + s, lerp(a, b, i / 3.5f) + s + vec3{0, .8f, 0}, .008f);
  }
  for (int i = 1; i < 12; i++) m.box(lerp(a, b, i / 12.f), {.24f, .010f, .085f});
}
}  // namespace BlockFront
