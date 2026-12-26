// ============================================================================
//  6. CHARACTERS
//     A person is 23 joint positions. The same representation is posed by the
//     animator, simulated by the bail ragdoll, recorded for replays and skinned
//     every frame, so all of those blend freely.
// ============================================================================

enum Joint {
  J_PELVIS,
  J_CHEST,
  J_NECK,
  J_HEAD,
  J_LOOK,
  J_SHL,
  J_ELL,
  J_HAL,
  J_SHR,
  J_ELR,
  J_HAR,
  J_HIPL,
  J_KNL,
  J_ANL,
  J_HIPR,
  J_KNR,
  J_ANR,
  J_TOEL,
  J_TOER,
  J_SOL,
  J_SOR,
  J_PML,
  J_PMR,
  J_N
};  // SO: sole under the ankle. PM: a point off the palm; the further out, the tighter the grip
struct Skel {
  vec3 j[J_N];
};
static const float THIGH = .43f, SHIN = .42f, UARM = .28f, FARM = .27f, ANKLE = .082f;

struct Look {
  vec3 skin, top, pants, shoe, hair, hat;
  int hatT = 0, topT = 0, hairT = 0, bag = 0;
  float baggy = 1, scale = 1, bulk = 1;
  vec3 bagC{.2f, .2f, .22f};
  vec3 top2{.80f, .78f, .72f}, sole{.86f, .84f, .78f}, trim{.8f, .8f, .8f};
  float belly = 0;
  int shoeT = 0, beard = 0, hold = 0;
  int wear = 0;
  int body = -1, suit = -1, cut = -1;  // which body, clothes and hair of bodies.h; -1: whatever suits the rest
  bool longS = false, fem = false, skirt = false, stripes = false, open = false, glasses = false, phones = false, capBack = false, hero = false;
};  // topT 0 tee 1 hoodie 2 jacket 3 long coat 4 suit 5 puffer 6 track top   hatT 1 beanie 2 cap 3 bucket 4 fedora 5 hood up 6 peaked service cap 7 hard hat 8
    // cook's hat   bag 1 backpack 2 shopping 3 briefcase 4 shoulder bag hairT 0 short 1 long 2 afro 3 shaved 4 ponytail 5 bob 6 spiky 7 cornrows 8 receding 9
    // bun   shoeT 0 skate shoe 1 leather 2 boot   beard 1 goatee 2 full 3 stubble   hold 1 phone 2 coffee
enum Wear {
  WR_BELT = 1,
  WR_BADGE = 2,
  WR_VEST = 4,
  WR_APRON = 8,
  WR_CAMERA = 16,
  WR_SCARF = 32,
  WR_SHORTS = 64,
  WR_BRASS = 128,
  WR_POUCH = 256,
  WR_PATCH = 512,
  WR_TIE = 1024
};  // Look::wear, extras worn on top: duty belt with holster, badge, reflective vest, apron, camera round the neck, scarf, short trousers, two rows of brass
    // buttons, waist pouch, shoulder patches, collar and tie

static vec3 ik2(vec3 a, vec3 &c, float l1, float l2, vec3 pole) {  // middle joint of a two-bone limb; clamps the target to reach
  vec3 d = c - a;
  float L = len(d), mx = (l1 + l2) * .999f;
  if (L > mx) {
    c = a + d * (mx / L);
    d = c - a;
    L = mx;
  }
  if (L < 1e-3f) return a + norm(pole) * l1;
  vec3 u = d / L;
  float x = (l1 * l1 - l2 * l2 + L * L) / (2 * L), h = sqrtf(std::max(0.f, l1 * l1 - x * x));
  vec3 p = projPlane(pole, u);
  return a + u * x + norm(p) * h;
}
// Palm direction of a relaxed hand: the thumb side turns to the front of the body.
static vec3 restPalm(vec3 fd, vec3 front, vec3 spine, int q) {
  vec3 t = norm(projPlane(front + spine * .45f, fd));
  return q ? cross(t, fd) : cross(fd, t);
}
struct BodyIn {
  vec3 pelvis, up, hipR, spine, shR, anL, anR, toeL, toeR, haL, haR, look, kneeL, kneeR, elbL, elbR, upL{0, 1, 0}, upR{0, 1, 0}, pmL{0, 0, 0}, pmR{0, 0, 0};
  float shW = .172f, girth = 1;
};
static Skel solveBody(const BodyIn &b) {
  // The take and blend bridges check every input field and the joint layout.
  static_assert(J_PELVIS == 0 && J_CHEST == 1 && J_NECK == 2 && J_HEAD == 3 && J_LOOK == 4);
  static_assert(J_SHL == 5 && J_ELL == 6 && J_HAL == 7 && J_SHR == 8 && J_ELR == 9 && J_HAR == 10);
  static_assert(J_PML == 21 && J_PMR == 22 && J_N == 23);
  const auto body = __builtin_bit_cast(gridlock_PedTakeBody, b);
  gridlock_PedSkeleton pose{};
  bloodCall<grid_ped_solve>(&pose, &body);
  return __builtin_bit_cast(Skel, pose);
}

// ---- rigid parts ----
// Heads, hair, hats, hands and shoes are modelled once in their own frame (x forward, y up, z right) and stamped with a palette;
// a template vertex stores (palette slot, shade) in its colour.
enum Slot { C_SKIN, C_LIP, C_GOAT, C_BEARD, C_WHITE, C_IRIS, C_HAIR, C_HAT, C_HAT2, C_SHOE, C_SOLE, C_TRIM, C_LACE, C_TIP, C_N };
static vec3 slot(int c, float shade = 1) { return {c / 255.f, shade * (180 / 255.f), 0}; }
static void stamp(MB &m, const Mesh &t, const mat4 &X, const Finish *pal) {
  auto &o = *m.out;
  uint32_t b = (uint32_t)o.v.size();
  o.v.resize(b + t.v.size());
  Vtx *d = &o.v[b];
  for (const Vtx &q : t.v) {
    const Finish &f = pal[q.c[0]];
    float s = q.c[1] / 180.f;
    *d++ = {xform(X, q.p), xdir(X, q.n), q.uv, {MB::b8(f.col.x * s), MB::b8(f.col.y * s), MB::b8(f.col.z * s), 255}, {f.mat, MB::b8(f.rough), 0, 0}};
  }
  size_t k = o.i.size();
  o.i.resize(k + t.i.size());
  for (uint32_t i : t.i) o.i[k++] = b + i;
}
static void sheet(Mesh &o, int nu, int nv, const std::function<vec3(float, float)> &P,
                  const std::function<vec3(float, float, vec3)> &C) {  // parametric surface over the unit square
  uint32_t b = (uint32_t)o.v.size();
  const float e = .012f;
  for (int j = 0; j <= nv; j++)
    for (int i = 0; i <= nu; i++) {
      float u = (float)i / nu, v = (float)j / nv;
      vec3 p = P(u, v), du = P(u + e, v) - P(u - e, v), dv = P(u, std::min(1.f, v + e)) - P(u, std::max(0.f, v - e)), n = cross(dv, du);
      if (len(n) < 1e-9f) n = p;
      vec3 c = C(u, v, p);
      Vtx x;
      x.p = p;
      x.n = norm(n);
      x.uv = {u * .8f, v * .5f};
      x.c[0] = MB::b8(c.x);
      x.c[1] = MB::b8(c.y);
      o.v.push_back(x);
    }
  for (int j = 0; j < nv; j++)
    for (int i = 0; i < nu; i++) {
      uint32_t k = b + j * (nu + 1) + i;
      for (uint32_t q : {k, k + nu + 1, k + nu + 2, k, k + nu + 2, k + 1}) o.i.push_back(q);
    }
}
static float curve(const float (*t)[2], int n, float x) {  // smooth lookup in a table of (x, y)
  if (x <= t[0][0]) return t[0][1];
  for (int i = 1; i < n; i++)
    if (x <= t[i][0]) {
      float h = t[i][0] - t[i - 1][0], u = (x - t[i - 1][0]) / h;
      auto sl = [&](int k) { return k <= 0 || k >= n - 1 ? 0.f : (t[k + 1][1] - t[k - 1][1]) / (t[k + 1][0] - t[k - 1][0]); };
      float a = t[i - 1][1], b = t[i][1], ma = i == 1 ? (b - a) / h : sl(i - 1), mb = i == n - 1 ? (b - a) / h : sl(i), u2 = u * u, u3 = u2 * u;
      return a * (2 * u3 - 3 * u2 + 1) + ma * h * (u3 - 2 * u2 + u) + b * (3 * u2 - 2 * u3) + mb * h * (u3 - u2);
    }
  return t[n - 1][1];
}
// Skull and face: front, back and side profiles with the features pushed out of them. th = 0 is the nose, y runs chin to crown.
static vec3 headP(float th, float y, bool face) {
  static const float F[][2] = {{-.122f, .030f}, {-.116f, .060f}, {-.104f, .080f}, {-.085f, .082f}, {-.055f, .086f}, {-.02f, .087f},
                               {.015f, .085f},  {.04f, .092f},   {.07f, .091f},   {.10f, .076f},   {.122f, .045f},  {.134f, 0}},
                     B[][2] = {{-.122f, .005f}, {-.10f, .025f}, {-.07f, .054f}, {-.03f, .087f}, {.02f, .104f},
                               {.06f, .107f},   {.09f, .093f},  {.115f, .060f}, {.134f, 0}},
                     Wd[][2] = {{-.122f, .018f}, {-.112f, .036f}, {-.09f, .052f}, {-.06f, .061f}, {-.03f, .068f}, {0, .073f},
                                {.03f, .076f},   {.065f, .076f},  {.095f, .062f}, {.118f, .040f}, {.134f, 0}};
  float c = cosf(th), s = sinf(th), p = c > 0 ? .88f : 1.f;
  float x = powf(fabsf(c), p) * (c > 0 ? curve(F, 12, y) : -curve(B, 9, y)), z = sgn(s) * powf(fabsf(s), p) * curve(Wd, 11, y);
  if (!face || c < 0) return {x, y, z};
  auto g = [](float d, float w) { return expf(-d * d / (w * w)); };
  float az = fabsf(z);
  x -= .009f * g(y - .016f, .013f) * g(az - .031f, .016f);
  x += .004f * g(y - .038f, .010f) * g(az - .028f, .022f);
  z += sgn(z) * .004f * g(y + .012f, .018f) * g(az - .058f, .02f);
  x += .003f * g(y + .012f, .02f) * g(az - .04f, .016f);
  x += (.023f * smooth(.030f, -.022f, y) * smooth(-.043f, -.031f, y)) * g(z, y < -.012f ? .0135f : .0095f);
  x += .0055f * (g(y + .053f, .0055f) + g(y + .066f, .0065f)) * g(z, .021f);
  x -= .003f * g(y + .0592f, .0030f) * g(z, .024f);
  x += .006f * g(y + .102f, .014f) * g(z, .022f);
  return {x, y, z};
}
static float faceTh(float u) {
  float t = u * 2 - 1;
  return PI * t * (.52f + .48f * t * t);
}                                               // denser columns on the face
static const Mesh &headMesh(int q, bool fem) {  // women: finer nose and jaw, thinner higher brows, lashes
  static Mesh M[2][3];
  Mesh &o = M[fem][q];
  if (!o.v.empty()) return o;
  int nu = q == 2 ? 44 : q ? 26 : 10, nv = q == 2 ? 34 : q ? 19 : 7;
  MB b(&o);
  auto Y = [](float v) { return lerp(-.122f, .134f, v < .75f ? v * .92f : .69f + (v - .75f) * 1.24f); };
  sheet(
      o, nu, nv,
      [&](float u, float v) {
        vec3 p = headP(faceTh(u), Y(v), q > 0);
        if (fem) {
          float y = p.y;
          if (p.x > 0) p.x -= .009f * expf(-p.z * p.z * 5500) * smooth(.025f, -.018f, y) * smooth(-.043f, -.031f, y);
          p.z *= 1 - .13f * smooth(-.015f, -.105f, y);
          p.x *= 1 - .06f * smooth(-.05f, -.11f, y);
          p.y = y < -.03f ? -.03f + (y + .03f) * .93f : y;
        }
        return p;
      },
      [&](float u, float, vec3 p) {
        float th = fabsf(faceTh(u)), az = fabsf(p.z), y = p.y;
        if (q && y > -.071f && y < -.0465f && az < .025f && p.x > .06f) return slot(C_LIP);
        if (th < 1.0f && y < -.042f && az < .034f) return slot(C_GOAT);
        if (th < 1.75f && y < lerp(-.036f, .012f, smooth(.5f, 1.5f, th))) return slot(C_BEARD);
        return slot(C_SKIN, 1 - .22f * expf(-(y - .02f) * (y - .02f) * 5000) * expf(-(az - .031f) * (az - .031f) * 4000) * (p.x > 0));
      });
  for (float s : {-1.f, 1.f}) {
    b.st = S(slot(C_SKIN, .96f));
    b.ball({-.008f, .002f, s * .077f}, {.018f, .030f, .009f}, q ? 10 : 6, q ? 7 : 4);
    if (!q) continue;
    b.st = S(slot(C_SKIN, .70f));
    b.ball({-.006f, .003f, s * .0835f}, {.010f, .018f, .004f}, 7, 5);
    b.st = S(slot(C_WHITE));
    b.ball({.0635f, .015f, s * .031f}, {.0135f, .0088f, .0150f}, 10, 8);
    b.st = S(slot(C_IRIS));
    b.ball({.0720f, .0145f, s * .0305f}, {.0062f, .0066f, .0062f}, 8, 6);
    b.st = S(slot(fem ? C_IRIS : C_SKIN, fem ? 1 : .80f));
    b.ball({.0638f, .0212f, s * .0312f}, {.0148f, fem ? .0048f : .0058f, .0162f}, 10, 6);
    b.st = S(slot(C_SKIN, .80f));
    b.ball({.0632f, .0075f, s * .0312f}, {.0138f, .0042f, .0155f}, 10, 6);
    Ring br[5];
    const float bx[] = {.0905f, .0915f, .0885f, .0810f, .0700f}, by[] = {.0355f, .0385f, .0405f, .0390f, .0340f}, bz[] = {.011f, .020f, .031f, .043f, .054f},
                br_[] = {.0030f, .0044f, .0042f, .0034f, .0012f};
    for (int i = 0; i < 5; i++) br[i] = {{bx[i], by[i] + .003f * fem, s * bz[i]}, {.0042f, 0, 0}, {0, br_[i] * (fem ? .55f : 1), 0}, slot(C_HAIR)};
    b.loft(br, 5, 6);
  }
  return o;
}
static vec3 headOff(vec3 p, float t) { return p + norm(p - vec3{-.008f, std::min(p.y, .02f), 0}) * t; }
static const Mesh &hairMesh(int type, bool hat, bool lo) {
  static Mesh M[10][2][2];
  Mesh &o = M[type][hat][lo];
  if (!o.v.empty()) return o;
  MB b(&o);
  static const float HL[][2] = {{0, .084f},      {.45f, .081f},  {.75f, .064f},  {.98f, .040f},   {1.18f, .012f},  {1.33f, -.014f},
                                {1.50f, -.012f}, {1.64f, .032f}, {1.90f, .030f}, {2.12f, -.012f}, {2.45f, -.056f}, {3.15f, -.072f}};
  int nu = lo ? 12 : 40, nv = lo ? 5 : 11;
  static const float TH[] = {.011f, .017f, .055f, .003f, .009f, .018f, .012f, .007f, .008f, .010f};
  float T = TH[type];
  float top = type == 8 ? .070f : .1335f;
  auto wave = [](float a, float k) { return sinf(a * k) * .6f + sinf(a * k * 1.73f + 2) * .4f; };
  sheet(
      o, nu, nv,
      [=](float u, float v) {
        float th = u * TAU - PI, a = fabsf(wrapPi(th));
        float y0 = curve(HL, 12, a);
        if (type == 8) y0 = std::min(y0, .062f);
        float y = lerp(y0, std::max(top, y0), 1 - powf(1 - v, 1.5f));
        float t = T * smooth(-.02f, .22f, v);
        if (hat)
          t = type == 2 ? .034f * smooth(.05f, -.01f, y) * smooth(-.02f, .22f, v) : std::min(t, .007f);
        else if (type == 2)
          t += .005f * wave(th * 3 + v * 9, 2.3f) * smooth(0, .3f, v);
        else if (type == 6)
          t += .022f * smooth(.25f, .7f, v) * powf(fabsf(sinf(th * 5.5f + v * 2)), 2);
        else if (type == 7)
          t += .004f * cosf(headP(th, y, false).z * 330);
        else if (type != 3)
          t += T * .22f * wave(th + v * .8f, 7) * smooth(.1f, .4f, v);
        if (type == 8) t = t * smooth(1, .75f, v) - .022f * smooth(1.30f, 1.02f, a);
        return headOff(headP(th, y, false), t - (v < .001f ? .006f : 0));
      },
      [=](float u, float v, vec3) {
        float s = type == 7 ? 1 : .88f + .16f * wave(u * TAU, 11) + .10f * v;
        return slot(type == 6 && v > .45f && fabsf(sinf((u * TAU - PI) * 5.5f + v * 2)) > .55f ? C_TIP : C_HAIR, s);
      });
  if (type == 1 || type == 5) {
    float bot = type == 1 ? -.245f : -.085f;
    sheet(
        o, lo ? 10 : 30, lo ? 4 : 10,
        [=](float u, float v) {
          float a = lerp(1.12f, TAU - 1.12f, u), y = lerp(hat ? .04f : .075f, bot, v), k = smooth(-.03f, -.10f, y), back = fabsf(wrapPi(a - PI));
          vec3 p = headOff(headP(a, std::max(y, -.045f), false), .013f + .004f * wave(a, 9));
          vec3 q{-.045f + cosf(a) * (type == 1 ? .080f + .03f * smooth(-.12f, -.24f, y) : .066f), y, sinf(a) * (type == 1 ? .092f : .086f)};
          p = lerp({p.x, y, p.z}, q, k);
          p.y += .03f * smooth(1.f, 1.9f, back) * v;
          p.x += .006f * wave(a + v, 6) * v;
          return p;
        },
        [=](float u, float v, vec3) { return slot(C_HAIR, .86f + .2f * wave(u * 5, 9) - .1f * v); });
  }
  if (type == 4) {
    Ring g[] = {
        {{-.098f, .050f, 0}, {0, .014f, 0}, {0, 0, .014f}, slot(C_TRIM)},           {{-.118f, .052f, 0}, {.006f, .020f, 0}, {0, 0, .022f}, slot(C_HAIR)},
        {{-.145f, .020f, 0}, {.020f, .010f, 0}, {0, 0, .026f}, slot(C_HAIR, 1.1f)}, {{-.150f, -.045f, 0}, {.021f, 0, 0}, {0, 0, .025f}, slot(C_HAIR)},
        {{-.140f, -.11f, 0}, {.014f, 0, 0}, {0, 0, .017f}, slot(C_HAIR, .9f)},      {{-.133f, -.15f, 0}, {.003f, 0, 0}, {0, 0, .004f}, slot(C_HAIR, .8f)}};
    b.loft(g, 6, lo ? 6 : 12);
  }
  if (type == 9) {
    b.st = S(slot(C_HAIR, 1.05f));
    b.ball({-.118f, .062f, 0}, {.034f, .036f, .038f}, lo ? 7 : 14, lo ? 5 : 9);
  }
  return o;
}
// A thing built in one grey becomes one that takes its owner's dye: brighter and darker threads stay so.
static void dyeable(Mesh &o, int to, int metal = -1) {  // metal: the slot its metal parts take, if they have one of their own
  std::map<std::array<int, 3>, std::vector<vec3>> at;  // facets that meet at less than 50 degrees become one round surface
  const auto key = [](vec3 p) { return std::array<int, 3>{(int)lroundf(p.x * 5000), (int)lroundf(p.y * 5000), (int)lroundf(p.z * 5000)}; };
  for (const Vtx &v : o.v) at[key(v.p)].push_back(v.n);
  for (Vtx &v : o.v) {
    vec3 n{0, 0, 0};
    for (const vec3 &q : at[key(v.p)])
      if (dot(q, v.n) > .64f) n += q;
    v.n = norm(n);
  }
  const float grey = rgb(0x808080).x;
  for (Vtx &v : o.v) {
    const float l = (v.c[0] * .3f + v.c[1] * .59f + v.c[2] * .11f) / 255.f;
    v.uv = v.uv * 3.f;  // a finer weave than on a coat
    v.c[0] = (uint8_t)(metal >= 0 && v.m[0] == M_METAL ? metal : to), v.c[1] = MB::b8(std::min(1.4f, l / grey) * 180.f / 255.f);
  }
}
// A ready-made thing in its own colours, moved to where it is worn.
static void plant(MB &m, const Mesh &t, const mat4 &X) {
  auto &o = *m.out;
  const uint32_t b = (uint32_t)o.v.size();
  for (Vtx v : t.v) v.p = xform(X, v.p), v.n = norm(xdir(X, v.n)), o.v.push_back(v);
  for (uint32_t i : t.i) o.i.push_back(b + i);
}
static const Mesh &hatMesh(int type, int q) {
  static Mesh M[9][3];
  Mesh &o = M[type][q];
  if (!o.v.empty()) return o;
  MB b(&o);
  if (q && (type == 1 || type == 2 || type == 4 || type == 7)) {  // round as they were made; a head is longer than it is wide
    type == 1 ? dsBeanie(b, 0x808080) : type == 2 ? dsBaseballCap(b, 0x808080) : type == 4 ? dsFedora(b, 0x808080) : dsHardHat(b, 0x808080);
    const vec3 k = type == 1 ? vec3{1.14f, .80f, .93f} : type == 2 ? vec3{1.03f, 1.00f, .84f} : type == 4 ? vec3{1.17f, 1.f, .96f} : vec3{1.03f, .95f, .90f},
               at = type == 1 ? vec3{-.008f, .030f, 0} : type == 2 ? vec3{-.008f, .036f, 0} : type == 4 ? vec3{-.010f, .012f, 0} : vec3{-.008f, .020f, 0};
    for (Vtx &v : o.v) v.p = {v.p.x * k.x + at.x, v.p.y * k.y + at.y, v.p.z * k.z}, v.n = norm(vec3{v.n.x / k.x, v.n.y / k.y, v.n.z / k.z});
    dyeable(o, C_HAT);
    if (type == 7)
      for (Vtx &v : o.v) v.uv = {0, 0};  // a shell has no weave
    return o;
  }
  int nu = q == 2 ? 56 : q ? 28 : 12;
  auto rim = [](float th, float y, float t) {
    vec3 p = headP(th, std::min(y, .060f), false);
    return headOff({p.x, 0, p.z}, t) + vec3{0, y, 0};
  };
  // crown profile: rows of (height, offset from the skull, scale toward the crown, slot, shade)
  struct Row {
    float y, t, k;
    int c;
    float s;
  };
  auto crown = [&](const Row *r, int n, float tilt, float back, float rib) {
    sheet(
        o, nu, n - 1,
        [=](float u, float v) {
          float x = v * (n - 1);
          int i = std::min(n - 2, (int)x);
          float f = x - i;
          float th = u * TAU, y = lerp(r[i].y, r[i + 1].y, f), t = lerp(r[i].t, r[i + 1].t, f), k = lerp(r[i].k, r[i + 1].k, f);
          vec3 p = rim(th, y, t + rib * cosf(th * 28) * (k > .3f));
          return vec3{p.x * k - back * (1 - k), y + p.x * tilt * k, p.z * k};
        },
        [=](float, float v, vec3) {
          const Row &w = r[std::min(n - 1, (int)(v * (n - 1) + .5f))];
          return slot(w.c, w.s);
        });
  };
  if (type == 1) {
    static const Row r[] = {{.034f, .003f, 1, C_HAT, .5f},      {.030f, .011f, 1, C_HAT, .84f},     {.044f, .0155f, 1, C_HAT, .96f},
                            {.064f, .0155f, 1, C_HAT, 1},       {.076f, .011f, 1, C_HAT, .60f},     {.081f, .009f, 1, C_HAT, .9f},
                            {.102f, .012f, .98f, C_HAT, 1},     {.128f, .012f, .88f, C_HAT, 1.02f}, {.152f, .012f, .68f, C_HAT, 1.05f},
                            {.169f, .012f, .38f, C_HAT, 1.05f}, {.175f, .012f, 0, C_HAT, .9f}};
    crown(r, 11, .24f, .040f, q == 2 ? .0020f : 0);
  }
  if (type == 2) {
    static const Row r[] = {{.034f, .004f, 1, C_HAT, .5f},      {.034f, .009f, 1, C_HAT, .9f},      {.075f, .012f, 1, C_HAT, 1},
                            {.108f, .013f, .92f, C_HAT, 1.02f}, {.135f, .013f, .74f, C_HAT, 1.04f}, {.152f, .013f, .44f, C_HAT, 1.04f},
                            {.158f, .013f, 0, C_HAT, 1.04f}};
    crown(r, 7, .10f, 0, 0);
    b.st = S(slot(C_HAT2));
    b.ball({0, .158f, 0}, {.007f, .005f, .007f}, 6, 4);
    for (float d : {0.f, -.004f})
      sheet(
          o, q ? 14 : 6, q ? 4 : 2,
          [=](float u, float v) {
            float a = (u - .5f) * 2.0f;
            vec3 p = rim(a, .040f, .010f);
            float s = sinf(a);
            float out = .078f * v * sqrtf(std::max(0.f, 1 - s * s * .62f));
            return vec3{p.x + out, .052f + d - .030f * s * s * (.35f + v) - .012f * v * v, p.z * (1 + .04f * v)};
          },
          [=](float, float, vec3) { return slot(C_HAT2, d < 0 ? .55f : 1); });
  }
  if (type == 3) {
    static const Row r[] = {{.028f, .056f, 1, C_HAT, .80f},     {.030f, .058f, 1, C_HAT, .95f}, {.046f, .034f, 1, C_HAT, .92f},
                            {.058f, .013f, 1, C_HAT, .75f},     {.090f, .013f, .98f, C_HAT, 1}, {.132f, .012f, .88f, C_HAT, 1.02f},
                            {.146f, .012f, .70f, C_HAT, 1.05f}, {.148f, .012f, 0, C_HAT, 1.05f}};
    crown(r, 8, .04f, 0, 0);
  }
  if (type == 4) {
    static const Row r[] = {{.044f, .080f, 1, C_HAT, .7f},  {.048f, .085f, 1, C_HAT, 1},        {.044f, .045f, 1, C_HAT, .95f},
                            {.044f, .012f, 1, C_HAT2, .7f}, {.068f, .012f, 1, C_HAT2, 1},       {.072f, .013f, 1, C_HAT, .95f},
                            {.116f, .010f, .90f, C_HAT, 1}, {.146f, .006f, .70f, C_HAT, 1.03f}, {.134f, .002f, .30f, C_HAT, .85f},
                            {.130f, 0, 0, C_HAT, .8f}};
    crown(r, 10, .05f, 0, 0);
  }
  if (type == 6) {
    static const Row r[] = {{.034f, .003f, 1, C_HAT2, .7f},     {.032f, .011f, 1, C_HAT2, 1},      {.066f, .013f, 1, C_HAT2, 1.2f},
                            {.068f, .013f, 1, C_HAT, .9f},      {.094f, .027f, 1, C_HAT, 1},       {.112f, .040f, 1, C_HAT, 1.05f},
                            {.122f, .038f, .96f, C_HAT, 1.05f}, {.128f, .020f, .70f, C_HAT, 1.0f}, {.126f, .010f, 0, C_HAT, 1}};
    crown(r, 9, .16f, 0, 0);
    for (float d : {0.f, -.004f})
      sheet(
          o, q ? 14 : 6, q ? 4 : 2,
          [=](float u, float v) {
            float a = (u - .5f) * 1.9f;
            vec3 p = rim(a, .036f, .010f);
            float e = sinf(a), out = .058f * v * sqrtf(std::max(0.f, 1 - e * e * .75f));
            return vec3{p.x + out, .046f + d - .018f * e * e - .026f * v, p.z};
          },
          [=](float, float, vec3) { return slot(C_HAT2, d < 0 ? .6f : 1.6f); });
    if (q) {
      b.st = S(slot(C_TRIM));
      b.ball({.118f, .092f, 0}, {.006f, .017f, .014f}, 8, 6);
    }
  }
  if (type == 7) {
    static const Row r[] = {{.030f, .030f, 1, C_HAT, .7f},      {.032f, .038f, 1, C_HAT, .95f}, {.044f, .024f, 1, C_HAT, .92f},
                            {.070f, .024f, 1, C_HAT, 1},        {.105f, .024f, .95f, C_HAT, 1}, {.140f, .022f, .78f, C_HAT, 1.02f},
                            {.163f, .020f, .48f, C_HAT, 1.05f}, {.172f, .020f, 0, C_HAT, 1.05f}};
    crown(r, 8, .06f, 0, 0);
    if (q) {
      b.st = S(slot(C_HAT, 1.06f));
      for (float z : {-.022f, 0.f, .022f}) {
        Ring g[7];
        for (int i = 0; i < 7; i++) {
          float a = lerp(.55f, 2.6f, i / 6.f);
          g[i] = {{.122f * cosf(a), .064f + .112f * sinf(a), z}, {0, 0, .005f}, vec3{cosf(a), sinf(a), 0} * .005f, slot(C_HAT, 1.06f)};
        }
        b.loft(g, 7, 5);
      }
      sheet(
          o, 12, 2,
          [=](float u, float v) {
            float a = (u - .5f) * 1.7f;
            vec3 p = rim(a, .034f, .034f);
            return vec3{p.x + .030f * v * cosf(a), .036f - .008f * v, p.z};
          },
          [=](float, float, vec3) { return slot(C_HAT, .97f); });
    }
  }
  if (type == 8) {
    static const Row r[] = {{.030f, .004f, 1, C_HAT, .7f}, {.030f, .012f, 1, C_HAT, .95f}, {.085f, .014f, 1, C_HAT, .98f}, {.094f, .020f, 1, C_HAT, .85f},
                            {.135f, .040f, 1, C_HAT, 1},   {.175f, .042f, .98f, C_HAT, 1}, {.198f, .030f, .80f, C_HAT, 1}, {.205f, .010f, 0, C_HAT, .95f}};
    crown(r, 8, .05f, .006f, q ? .004f : 0);
  }
  if (type == 5 && q)  // heavy cotton: a rolled hem round the face, lying on the crown, loose at the sides, a sack behind, gathered at the neck
    sheet(
        o, q == 2 ? 72 : 36, q == 2 ? 34 : 16,
        [=](float u, float v) {
          const float f = (u - .5f) * TAU, low = smooth(.24f, .5f, fabsf(u - .5f)), hem = std::min(v / .16f, 1.f), w = std::max(0.f, (v - .16f) / .84f), a = hem * PI * 1.25f;
          const float loose = smooth(0, .25f, w) * (1 - .6f * smooth(.75f, 1, w)), side = fabsf(sinf(f));
          float fold = .55f * sinf(f * 4.1f + w * 5.f) + .45f * sinf(f * 7.3f - w * 8.f + 1.7f) + .7f * low * sinf(w * 19.f + 2.2f * cosf(f * 2) + 1.f);
          fold = fold * .5f + .35f * fold * fabsf(fold);  // sharp ridges, wide valleys
          const float k = (hem < 1 ? 1.f : lerp(1.f, 1.10f, smooth(0, .3f, w)) * sqrtf(std::max(0.f, 1 - powf(w, 2.6f)))) + (hem < 1 ? 0 : .058f * loose * (.35f + .65f * side) * fold);
          const float roll = .0065f * (1 - cosf(a)), x = lerp(.096f, -.165f, w) - .045f * smooth(.455f, .5f, fabsf(u - .5f)) + (hem < 1 ? .0065f * sinf(a) : 0);
          const float drop = low * (.026f + .050f * w) + .034f * smooth(.45f, 1, w), out = .097f + low * (.030f + .050f * smooth(0, .4f, w));
          return vec3{x + .014f * cosf(f) - low * .022f * (1 - w), .002f + cosf(f) * (.137f * k + roll) - drop, sinf(f) * (out * k + roll)};
        },
        [=](float u, float v, vec3) { return slot(C_HAT, v < .02f ? .55f : v > .145f && v < .19f ? .72f : fabsf(u - .5f) < .006f && v > .19f ? .82f : 1); });
  else if (type == 5)
    sheet(
        o, q ? 22 : 10, q ? 9 : 5,
        [=](float u, float v) {
          float f = (u - .5f) * 4.7f, x = lerp(.082f, -.150f, v),
                k = v < .3f ? lerp(.94f, 1.06f, sinf(v / .3f * PI / 2)) : 1.06f * sqrtf(std::max(0.f, 1 - powf((v - .3f) / .7f, 2.4f)));
          float low = smooth(.30f, .5f, fabsf(u - .5f));
          return vec3{x + .02f * cosf(f) - low * .035f * (1 - v), .005f + cosf(f) * .148f * k - low * .035f, sinf(f) * .108f * k * (1 - .1f * low)};
        },
        [=](float, float v, vec3) { return slot(C_HAT, v < .08f ? .8f : 1); });
  return o;
}
static void hatPaint(const Look &L, Finish *pal) {
  pal[C_HAT] = S(lerp(L.hat, vec3{1.04f, 1, .95f} * dot(L.hat, {.3f, .6f, .1f}), L.hatT == 5 ? .58f : .30f) * (L.hatT == 5 ? 1.12f : .92f), M_CLOTH, .92f);  // like the rest he wears, Bodies::paint
  pal[C_HAT2] = L.hatT == 6 ? S({.022f, .022f, .026f}, M_PLAIN, .28f) : S(L.hat * (L.hatT == 4 ? .4f : .75f), M_CLOTH, .9f);
  pal[C_TRIM] = L.hatT == 6 ? S(0xc9a24a, M_METAL, .3f, 0, .9f) : S(L.hat, M_CLOTH, .9f);
  if (L.hatT == 7) pal[C_HAT] = S(L.hat, M_CLOTH, .42f);  // as cloth, or the street's sun bleaches the yellow away
}
static int voiceOf(const Look &L, int id) {  // which of the recorded voices (Voices in audio.h) belongs to him: it stays his
  const float light = dot(L.hair, {.3f, .6f, .1f});
  return L.fem ? 4 + (id & 1) : light > .12f && L.hair.x < L.hair.z * 1.5f ? 3 : (unsigned)id % 3;  // grey hair: the old man
}
static Mesh hatAlone(const Look &L) {  // for one that lies in the street
  Mesh o;
  MB m(&o);
  Finish pal[C_N];
  hatPaint(L, pal);
  stamp(m, hatMesh(L.hatT, 1), mat4(), pal);
  return o;
}
static void bagInto(MB &m, const Look &L, vec3 e) {  // the shopping bag or briefcase, its handle at the origin of m.X
  if (L.bag == 2) {
    m.st = S(L.bagC, M_PLAIN, .7f);
    Ring b[] = {{{0, -.40f, 0}, {.125f, 0, 0}, {0, 0, .055f}, L.bagC * .85f, M_PLAIN},
                {{0, -.30f, 0}, {.135f, 0, 0}, {0, 0, .062f}, L.bagC, M_PLAIN},
                {{0, -.10f, 0}, {.150f, 0, 0}, {0, 0, .050f}, L.bagC, M_PLAIN}};
    for (auto &r : b) r.c += e;
    m.loft(b, 3, 16, true, .35f);
    m.st = S(0xe8e2d2, M_PLAIN);
    for (float o : {-1.f, 1.f}) {
      m.cyl({-.055f, -.10f, o * .03f}, {-.015f, 0, 0}, .003f, .003f, 4, false);
      m.cyl({.055f, -.10f, o * .03f}, {.015f, 0, 0}, .003f, .003f, 4, false);
      m.box(vec3{0, -.24f, o * .062f} + e, {.055f, .035f, .002f});
    }
  } else {
    static Mesh brief;
    if (brief.v.empty()) {
      MB k(&brief);
      dsBriefcase(k, 0x808080), dyeable(brief, C_HAT, C_TRIM);
    }
    Finish dye[C_N];
    dye[C_HAT] = S(L.bagC, M_PLAIN, .5f), dye[C_TRIM] = S(0xc9a24a, M_METAL, .3f, 0, .9f);
    stamp(m, brief, m.X, dye);
  }
}
static Mesh heldAlone(const Look &L, int what) {  // 0: the bag he carries, 1: a phone, 2: a cup. On its own, for the street
  Mesh o;
  MB m(&o);
  if (what == 0) bagInto(m, L, {0, 0, 0});
  else if (what == 1) {
    m.st = S(0x2a2c34, M_PLAIN, .4f), m.roundBox({0, 0, 0}, {.055f, .011f, .022f}, .006f);
    m.st = S(0x9fb8a0, M_PLAIN, .3f, .1f), m.box({.02f, .0115f, 0}, {.018f, .001f, .015f});
  } else dsCoffeeCup(m);
  return o;
}
// Left hand, wrist at the origin: x along the fingers, y off the back of the hand, z on the thumb side. Mirrored for the right.
static const Mesh &handMesh(int grip, int q) {
  static Mesh M[2][3];
  Mesh &o = M[grip][q];
  if (!o.v.empty()) return o;
  MB b(&o);
  auto R = [](vec3 c, vec3 d, float w, float t, float s = 1) {
    vec3 n = norm(vec3{-d.y, d.x, 0});
    return Ring{c, {0, 0, w}, n * t, slot(C_SKIN, s)};
  };
  if (!q) {
    float a = grip ? 1.5f : .4f;
    Ring g[] = {R({-.015f, 0, 0}, {1, 0, 0}, .024f, .017f), R({.05f, 0, 0}, {1, 0, 0}, .040f, .016f), R({.09f, -.004f, 0}, {1, -a * .5f, 0}, .039f, .013f),
                R(vec3{.09f, -.004f, 0} + vec3{cosf(a), -sinf(a), 0} * .06f, {cosf(a), -sinf(a), 0}, .030f, .010f)};
    b.loft(g, 4, 7);
    return o;
  }
  Ring p[] = {R({-.018f, 0, 0}, {1, 0, 0}, .023f, .018f), R({.008f, 0, 0}, {1, 0, 0}, .026f, .017f), R({.038f, 0, .001f}, {1, 0, 0}, .037f, .0165f),
              R({.068f, .001f, 0}, {1, 0, 0}, .041f, .015f), R({.088f, 0, 0}, {1, 0, 0}, .0395f, .0115f, .94f)};
  b.loft(p, 5, 12, true, .8f);
  for (int i = 0; i < 4; i++) {
    static const float Ln[] = {.069f, .077f, .072f, .057f};
    float z = .0295f - .0197f * i, r = i == 3 ? .0083f : .0095f, A = 0;
    vec3 c{.079f, 0, z};
    Ring g[6];
    for (int k = 0; k < 6; k++) {
      float s0 = grip ? (k == 1 ? 1.0f : k == 3 ? 1.25f : k == 4 ? .5f : 0) : (k == 1 ? .22f + .06f * i : k == 3 ? .36f : k == 4 ? .2f : 0);
      A += s0;
      vec3 d{cosf(A), -sinf(A), (1.5f - i) * (grip ? -.02f : .05f)};
      g[k] = R(c, d, r * (k == 5 ? .5f : k == 4 ? .9f : 1), r * (k == 5 ? .5f : k == 4 ? .88f : 1.02f), k == 2 ? .94f : 1);
      c += d * (Ln[i] * (k == 0 ? .10f : k == 4 ? .14f : .25f));
    }
    b.loft(g, 6, 7);
  }
  {
    vec3 c{.012f, -.004f, .020f}, d = grip ? norm(vec3{.62f, -.62f, .48f}) : norm(vec3{.72f, -.30f, .62f});
    Ring g[5];
    for (int k = 0; k < 5; k++) {
      if (k == 2) d = grip ? norm(vec3{.72f, -.66f, -.25f}) : norm(vec3{.93f, -.25f, .26f});
      float r = k == 4 ? .005f : k == 0 ? .0135f : .0112f;
      vec3 n = norm(cross(d, vec3{0, 1, 0}));
      g[k] = {c, n * r, cross(n, d) * r * .95f, slot(C_SKIN)};
      c += d * (k == 3 ? .010f : .022f);
    }
    b.loft(g, 5, 7);
  }
  return o;
}
// Shoes: ankle at the origin, toe along +x, sole at y = -ANKLE.
static const Mesh &shoeMesh(int type, int q) {
  static Mesh M[3][3];
  Mesh &o = M[type][q];
  if (!o.v.empty()) return o;
  bool dr = type == 1;
  int nu = q == 2 ? 26 : q ? 16 : 8, nv = q == 2 ? 22 : q ? 12 : 6;
  static const float TP[][2] = {{-.078f, -.030f}, {-.070f, .004f}, {-.05f, .020f},  {-.02f, .024f},  {.015f, .016f}, {.05f, -.010f},
                                {.09f, -.028f},   {.13f, -.034f},  {.165f, -.038f}, {.187f, -.050f}, {.198f, -.066f}},
                     WD[][2] = {{-.078f, .020f}, {-.068f, .034f}, {-.04f, .040f}, {.0f, .042f},  {.05f, .046f},
                                {.10f, .051f},   {.14f, .050f},   {.17f, .041f},  {.19f, .024f}, {.198f, .008f}};
  auto P = [=](float u, float v) {
    float x = lerp(-.078f, .198f, v), a = u * TAU, tp = curve(TP, 11, x), w = curve(WD, 10, x), c = cosf(a), s = sinf(a);
    if (dr) {
      w *= .84f;
      tp -= .012f * smooth(.02f, .1f, x);
      x *= 1.05f;
    }
    if (type == 2) tp += .035f * smooth(.04f, .0f, x);
    float y = lerp(-.070f, tp, .5f + .5f * sgn(s) * powf(fabsf(s), s > 0 ? .75f : .5f));
    if (x < 0) x *= 1 - (type ? .46f : .12f) * smooth(-.05f, .015f, y);
    return vec3{x, y, sgn(c) * powf(fabsf(c), .72f) * w};
  };
  sheet(o, nu, nv, P, [=](float u, float, vec3 p) {
    float s = sinf(u * TAU);
    if (type == 0) {
      if (s > .55f && p.x > .02f && p.x < .105f) return slot(C_LACE, .92f);
      float k = p.x - p.y * .9f;
      if (fabsf(s) < .55f && ((k > .055f && k < .080f) || (k > .098f && k < .118f))) return slot(C_TRIM);
      if (p.x > .135f) return slot(C_SHOE, 1.12f);
    }
    return slot(C_SHOE, p.x < -.04f ? .9f : 1);
  });
  float g = dr ? .0f : .005f, h0 = -ANKLE, h1 = dr ? -.068f : -.052f;
  sheet(
      o, nu, dr ? 3 : 4,
      [=](float u, float v) {
        float a = u * TAU, c = cosf(a), s = sinf(a), x = .060f + sgn(c) * powf(fabsf(c), .92f) * (c > 0 ? .145f + g : .142f + g),
              w = (curve(WD, 10, clampf(x, -.066f, .180f)) * (dr ? .84f : 1.f) + g) * powf(fabsf(s), .62f);
        if (dr) x *= 1.05f;
        float k = v < .2f ? v * 5 : v > .8f ? 1 - (v - .8f) * 5 * .5f : 1;
        k = lerp(v < .5f ? 0.f : .8f, 1.f, k);
        return vec3{lerp(.06f, x, k), v < .2f ? h0 : v > .8f ? h1 : lerp(h0, h1, (v - .2f) / .6f), sgn(s) * w * k};
      },
      [=](float, float v, vec3) {
        return slot(C_SOLE, v < .2f ? .5f : v > .45f && v < .6f && !dr ? .8f : 1);
      });
  MB b(&o);
  if (type == 0 && q) {
    b.st = S(slot(C_SHOE, 1.1f));
    b.ball({.012f, .022f, 0}, {.022f, .026f, .030f}, 10, 7);
    if (q == 2)
      for (int i = 0; i < 4; i++) {
        float x = .036f + .018f * i;
        b.st = S(slot(C_WHITE));
        b.X = mTrans({x, curve(TP, 11, x) + .001f, 0}) * mQuat(qaxis({0, 0, 1}, -.42f));
        b.roundBox({0, 0, 0}, {.0042f, .0032f, .021f}, .002f);
        b.X = mat4();
      }
  }
  return o;
}

// ---- skinning ----
struct Sec {
  vec3 c, a, b;
  float f = 1, k = 1;
  vec3 col;
  Mat mat = M_CLOTH;
  float sq = 0;
};             // cross-section: a = half width, b = half depth, f and k scale the front and back halves, sq squares off the front
struct Skin {  // lofted cloth and limbs, plus trim laid on the last tube
  MB *mb = nullptr;
  int n = 0, sg = 0, lap = 0;
  vec3 P[34 * 33], N[34 * 33], la[2], ld[2];
  float lr = 0, ll = 0;  // the first lap rows of a tube are kept off the thighs: start, direction, radius and length of each
  static const vec2 *circle(int seg, bool box) {
    static vec2 T[2][33][33];
    vec2 *t = T[box][seg];
    if (t[0].x == 0)
      for (int i = 0; i <= seg; i++) {
        float a = TAU * (i % seg) / seg, c = cosf(a), s = sinf(a), p = box ? .58f : 1;
        t[i] = {sgn(c) * powf(fabsf(c), p) + 1e-6f, sgn(s) * powf(fabsf(s), p)};
      }
    return t;
  }
  uint32_t put(vec3 p, vec3 nn, vec2 uv, vec3 c, Mat mt) {
    mb->out->v.push_back({p, nn, uv, {MB::b8(c.x), MB::b8(c.y), MB::b8(c.z), 255}, {mt, mt == M_SKIN ? (uint8_t)140 : (uint8_t)235, 0, 0}});
    return (uint32_t)mb->out->v.size() - 1;
  }
  void tube(const Sec *s, int n_, int seg, int c0 = 1, int c1 = 1) {  // caps: 0 open, 1 flat, 2 hollow and dark like a sleeve end
    n = n_;
    sg = seg;
    const vec2 *t = circle(seg, false), *t2 = circle(seg, true);
    int w = seg + 1;
    for (int j = 0; j < n; j++)
      for (int i = 0; i <= seg; i++) {
        float q = t[i].y > 0 ? s[j].sq : 0, x = lerp(t[i].x, t2[i].x, q), y = lerp(t[i].y, t2[i].y, q);
        P[j * w + i] = s[j].c + s[j].a * x + s[j].b * (y * (y > 0 ? s[j].f : s[j].k));
      }
    for (int k = 0; k < lap * w; k++) {
      const Sec &c = s[k / w];
      vec3 o = P[k] - c.c, u = norm(cross(c.b, c.a));
      for (int q = 0; q < 2; q++) {
        vec3 d = P[k] - la[q];
        float t = clampf(dot(d, ld[q]), 0, ll), e;
        d -= ld[q] * t;
        e = len(d);
        if (e < lr)
          P[k] = la[q] + ld[q] * t + norm(projPlane(d + norm(o) * .05f - u * (.10f * std::max(0.f, dot(ld[q], c.b) / (len(c.b) + 1e-6f))), ld[q])) * lr;
      }
    }
    uint32_t base = (uint32_t)mb->out->v.size();
    for (int j = 0; j < n; j++)
      for (int i = 0; i <= seg; i++) {
        int jp = std::min(j + 1, n - 1), jm = std::max(j - 1, 0);
        vec3 q = P[j * w + i], nn = cross(P[j * w + (i + 1) % seg] - P[j * w + (i + seg - 1) % seg], P[jp * w + i] - P[jm * w + i]), rad = q - s[j].c;
        if (dot(nn, nn) < 1e-16f) nn = rad;
        if (dot(nn, rad) < 0) nn = -nn;
        N[j * w + i] = nn = norm(nn);
        put(q, nn, {.9f * i / seg, .35f * j}, s[j].col, s[j].mat);
      }
    for (int j = 0; j + 1 < n; j++)
      for (int i = 0; i < seg; i++) {
        uint32_t k = base + j * w + i;
        mb->tri(k, k + w, k + w + 1);
        mb->tri(k, k + w + 1, k + 1);
      }
    for (int e = 0; e < 2; e++)
      if (int c = e ? c1 : c0) {
        int j = e ? n - 1 : 0;
        vec3 nn = norm(s[j].c - s[e ? n - 2 : 1].c), col = c == 2 ? s[j].col * .34f : s[j].col;
        uint32_t k = put(s[j].c - nn * (c == 2 ? .03f : -.004f), nn, {0, 0}, col, s[j].mat);
        for (int i = 0; i <= seg; i++) put(P[j * w + i], nn, {0, 0}, col, s[j].mat);
        for (int i = 0; i < seg; i++) mb->tri(k, k + 1 + i, k + 2 + i);
      }
  }
  vec3 at(int j, float u, vec3 &nn) const {
    float x = (u - floorf(u)) * sg;
    int i = std::min(sg - 1, (int)x), k = j * (sg + 1) + i;
    x -= i;
    nn = norm(lerp(N[k], N[k + 1], x));
    return lerp(P[k], P[k + 1], x);
  }
  void ribbon(int j0, int j1, float u0, float u1, float w0, float w1, vec3 col, float lift = .004f,
              Mat mt = M_CLOTH) {  // strip along the tube; u 0 right, .25 front, .5 left, .75 back
    uint32_t b = 0;
    for (int j = j0; j <= j1; j++) {
      float t = (float)(j - j0) / std::max(1, j1 - j0), u = lerp(u0, u1, t);
      vec3 nn, x, p = at(j, u, nn), q = at(std::min(j + 1, n - 1), u, x) - at(std::max(j - 1, 0), u, x), sd = norm(cross(nn, q)) * lerp(w0, w1, t);
      uint32_t k = put(p + sd + nn * lift, nn, {.1f, t}, col, mt);
      put(p - sd + nn * lift, nn, {.2f, t}, col, mt);
      if (j == j0) b = k;
    }
    for (int j = 0; j < j1 - j0; j++) {
      uint32_t k = b + j * 2;
      mb->tri(k, k + 1, k + 3);
      mb->tri(k, k + 3, k + 2);
    }
  }
  void apron(int top, const Sec *low, int nl, vec3 col) {  // bib laid on rows top..0 of the shirt, then down over the lap along the sections low
    const int K = 8, m = top + 1 + nl;
    vec3 q[12][K + 1];
    for (int j = 0; j < m; j++)
      for (int i = 0; i <= K; i++) {
        float x = 2.f * i / K - 1;
        if (j <= top) {
          vec3 nn;
          q[j][i] = at(top - j, .25f - x * lerp(.075f, .20f, smooth(0, .55f, (float)j / top)), nn);
          q[j][i] += nn * (.012f + (j == top) * .016f);
        } else {
          const Sec &c = low[j - top - 1];
          float a = x * 1.2f;
          q[j][i] = c.c + c.a * sinf(a) + c.b * (c.f * cosf(a));
        }
      }
    uint32_t b = (uint32_t)mb->out->v.size();
    for (int j = 0; j < m; j++)
      for (int i = 0; i <= K; i++)
        put(q[j][i], norm(cross(q[j][std::min(i + 1, K)] - q[j][std::max(i - 1, 0)], q[std::max(j - 1, 0)][i] - q[std::min(j + 1, m - 1)][i])),
            {.5f * i / K, .12f * j}, col, M_CLOTH);
    for (int j = 0; j + 1 < m; j++)
      for (int i = 0; i < K; i++) {
        uint32_t k = b + j * (K + 1) + i;
        mb->tri(k, k + K + 1, k + K + 2);
        mb->tri(k, k + K + 2, k + 1);
      }
  }
  void print(int j0, int j1, float u0, float u1, vec4 uv) {  // picture from the sign atlas wrapped onto the cloth
    const int K = 8;
    uint32_t b = 0;
    for (int j = j0; j <= j1; j++)
      for (int i = 0; i <= K; i++) {
        vec3 nn, p = at(j, lerp(u0, u1, (float)i / K), nn);
        uint32_t k = put(p + nn * .004f, nn, {lerp(uv.x, uv.z, (float)i / K), lerp(uv.y, uv.w, (float)(j - j0) / (j1 - j0))}, {.92f, .92f, .92f}, M_SIGN);
        if (j == j0 && !i) b = k;
      }
    for (int j = 0; j < j1 - j0; j++)
      for (int i = 0; i < K; i++) {
        uint32_t k = b + j * (K + 1) + i;
        mb->tri(k, k + 1, k + K + 2);
        mb->tri(k, k + K + 2, k + K + 1);
      }
  }
};
static vec3 limbAt(vec3 a, vec3 k, vec3 c, float t, vec3 &d) {  // t 0..1 along the first bone, 1..2 along the second, rounded at the joint
  const float w = .30f;
  if (t < 1 - w) {
    d = norm(k - a);
    return lerp(a, k, t);
  }
  if (t > 1 + w) {
    d = norm(c - k);
    return lerp(k, c, t - 1);
  }
  vec3 k0 = lerp(a, k, 1 - w), k1 = lerp(k, c, w);
  float q = (t - 1 + w) / (2 * w);
  d = norm(lerp(k - k0, k1 - k, q));
  return lerp(lerp(k0, k, q), lerp(k, k1, q), q);
}
struct LSec {
  float t, r, f, k;
  vec3 col;
  Mat mat;
};  // limb section: position along the limb, radius, front and back bulge
static void limb(Skin &sk, vec3 a, vec3 k, vec3 c, vec3 s0, vec3 s1, const LSec *q, int n, int seg, int c0, int c1) {
  Sec g[34];
  vec3 prev = s0;
  for (int i = 0; i < n; i++) {
    vec3 d, p = limbAt(a, k, c, q[i].t, d);
    vec3 s = norm(projPlane(q[i].t > 1.2f ? lerp(prev, s1, .35f) : prev, d));
    prev = s;
    g[i] = {p, s * q[i].r, cross(s, d) * q[i].r, q[i].f, q[i].k, q[i].col, q[i].mat};
  }
  sk.tube(g, n, seg, c0, c1);
}
static mat4 frame(vec3 x, vec3 y, vec3 z, vec3 p, float s = 1) {
  mat4 r;
  r.m[0] = x.x * s;
  r.m[1] = x.y * s;
  r.m[2] = x.z * s;
  r.m[4] = y.x * s;
  r.m[5] = y.y * s;
  r.m[6] = y.z * s;
  r.m[8] = z.x * s;
  r.m[9] = z.y * s;
  r.m[10] = z.z * s;
  r.m[12] = p.x;
  r.m[13] = p.y;
  r.m[14] = p.z;
  return r;
}

// Body silhouette by height above the pelvis: half width, front depth, back depth.
static vec3 torso(float v, bool fem) {
  static const float M_[][4] = {{-.17f, .080f, .050f, .055f}, {-.10f, .155f, .098f, .122f}, {0, .166f, .106f, .128f},    {.09f, .154f, .104f, .100f},
                                {.18f, .152f, .108f, .094f},  {.28f, .163f, .121f, .106f},  {.36f, .174f, .126f, .114f}, {.41f, .176f, .112f, .110f},
                                {.45f, .158f, .088f, .092f},  {.483f, .106f, .068f, .076f}, {.512f, .066f, .060f, .060f}},
                     F_[][4] = {{-.17f, .080f, .050f, .058f}, {-.10f, .165f, .094f, .128f}, {0, .164f, .094f, .126f},    {.09f, .138f, .088f, .092f},
                                {.18f, .128f, .092f, .083f},  {.28f, .142f, .128f, .092f},  {.36f, .150f, .118f, .100f}, {.41f, .150f, .098f, .098f},
                                {.45f, .134f, .078f, .084f},  {.483f, .090f, .060f, .068f}, {.512f, .055f, .050f, .052f}};
  const float(*t)[4] = fem ? F_ : M_;
  if (v <= t[0][0]) return {t[0][1], t[0][2], t[0][3]};
  for (int i = 1; i < 11; i++)
    if (v <= t[i][0]) {
      float k = (v - t[i - 1][0]) / (t[i][0] - t[i - 1][0]);
      return {lerp(t[i - 1][1], t[i][1], k), lerp(t[i - 1][2], t[i][2], k), lerp(t[i - 1][3], t[i][3], k)};
    }
  return {t[10][1], t[10][2], t[10][3]};
}
static int lodFor(float dist) { return dist < 12 ? 0 : dist < 34 ? 1 : 2; }  // which level of detail suits a person this far from the camera
#include "bodies.h"
// Corners that lie on each other share their light unless the edge between them is sharp.
static void soften(Mesh &o, float sharp) {
  std::map<std::array<int, 3>, std::vector<uint32_t>> at;
  for (Vtx &v : o.v) v.n = {0, 0, 0};
  std::vector<vec3> own(o.v.size(), vec3{0, 0, 0});
  for (size_t t = 0; t + 2 < o.i.size(); t += 3) {
    const vec3 n = cross(o.v[o.i[t + 1]].p - o.v[o.i[t]].p, o.v[o.i[t + 2]].p - o.v[o.i[t]].p);
    for (int k = 0; k < 3; k++) own[o.i[t + k]] += n;
  }
  for (uint32_t i = 0; i < o.v.size(); i++) at[{(int)lroundf(o.v[i].p.x * 2e4f), (int)lroundf(o.v[i].p.y * 2e4f), (int)lroundf(o.v[i].p.z * 2e4f)}].push_back(i);
  for (auto &g : at)
    for (uint32_t i : g.second) {
      vec3 n{0, 0, 0};
      for (uint32_t k : g.second)
        if (dot(own[i], own[k]) >= sharp * len(own[i]) * len(own[k])) n += own[k];
      o.v[i].n = norm(n);
    }
}
// Bucket hat, hood, felt hat and service cap, cut to the measured skull b (c: its middle, from the eyes). x ahead, y up.
static void hatCut(Mesh &o, const Bodies::Body &b, vec3 c, int type, int q) {
  const float up = b.reach({0, 1, 0}), side = b.reach({0, 0, 1}), rear = b.reach({-1, 0, 0});
  auto skin = [&](int nu, int nv, auto &&at) {  // at(u, v, slot, shade): a sheet of points, both ends of u may meet
    const uint32_t o0 = (uint32_t)o.v.size();
    for (int j = 0; j <= nv; j++)
      for (int i = 0; i <= nu; i++) {
        int c_ = C_HAT;
        float shade = 1;
        const vec3 p = at((float)i / nu, j, c_, shade);
        o.v.push_back({c + p, {0, 1, 0}, type == 4 ? vec2{0, 0} : vec2{(float)i / nu * 1.7f, (float)j / nv * .8f}, {(uint8_t)c_, (uint8_t)(clampf(shade, 0, 1.4f) * 180), 0, 255}, {0, 0, 0, 0}});
        if (i && j) {
          const uint32_t k = (uint32_t)o.v.size() - 1, l = k - nu - 1;
          for (uint32_t x : {l - 1, k, l, l - 1, k - 1, k}) o.i.push_back(x);
        }
      }
    return o0;
  };
  if (type == 5) {
    const int nu = q ? 72 : 24, hem = q ? 7 : 2, body = q ? 26 : 8;
    skin(nu, hem + body, [&](float u, int j, int &, float &shade) {
      const float f = (u - .5f) * TAU, cf = cosf(f), sf = sinf(f), low = smooth(.1f, -.9f, cf);
      const float roll = std::min(1.f, (float)j / hem) * PI * 1.3f, w = std::max(0.f, (float)(j - hem) / body);
      const float k = sqrtf(std::max(0.f, 1 - powf(w, 2.8f)));
      float fold = .55f * sinf(f * 4.1f + w * 5) + .45f * sinf(f * 7.3f - w * 8 + 1.7f) + .6f * low * sinf(w * 17 + 2.2f * cosf(f * 2) + 1);
      fold = fold * .5f + .35f * fold * fabsf(fold);
      const float loose = smooth(0, .25f, w) * (1 - .7f * smooth(.75f, 1, w)) * (.35f + .65f * fabsf(sf)), out = .0055f * (1 - cosf(roll)) + (j > hem ? .010f * loose * fold : 0);
      const float tall = cf > 0 ? up + .016f : lerp(up + .016f, .186f, smooth(0, -1, cf)), wide = side + lerp(.020f, .024f, smooth(0, .4f, w)) - .016f * low;
      vec3 p{lerp(.074f + .006f * low, -(rear + .034f), w) + (j <= hem ? .0055f * sinf(roll) : 0), cf * (tall * k + out) - .020f * smooth(.4f, 1, w), sf * (wide * k + out)};
      if (const float l = len(p), r = b.reach(p) + .0075f; p.y > -.03f && l < r) p = p * (r / l);  // never through the skull
      shade = j < 2 ? .6f : j == hem || j == hem + 1 ? .74f : 1 + .07f * fold;
      return p;
    });
    return;
  }
  struct Row { float y, k, off; int c; float s; };  // height over the rim, share of the head's girth, margin
  const float seat = type == 6 ? .016f : .003f, top = up - seat + .012f;
  std::vector<Row> r;
  if (type == 3)
    r = {{.010f, 1, .001f, C_HAT, .4f}, {.000f, 1, .004f, C_HAT, .5f}, {-.026f, 1, .046f, C_HAT, .6f}, {-.026f, 1, .0485f, C_HAT, .9f}, {-.0235f, 1, .0485f, C_HAT, .8f}, {-.017f, 1, .036f, C_HAT, 1}, {-.0165f, 1, .035f, C_HAT, .84f}, {-.016f, 1, .034f, C_HAT, 1},
         {-.007f, 1, .021f, C_HAT, 1}, {-.0065f, 1, .020f, C_HAT, .84f}, {-.006f, 1, .019f, C_HAT, 1}, {.003f, 1, .0085f, C_HAT, .70f}, {.008f, 1, .0085f, C_HAT, .95f}, {.040f, .99f, .0085f, C_HAT, 1}, {top - .016f, .93f, .007f, C_HAT, 1.02f}, {top - .003f, .87f, .005f, C_HAT, .84f}, {top, .84f, .004f, C_HAT, 1}, {top + .005f, .45f, .002f, C_HAT, 1.03f}, {top + .006f, 0, 0, C_HAT, 1.03f}};
  if (type == 4)
    r = {{.012f, 1, .001f, C_HAT2, .5f}, {.001f, 1, .003f, C_HAT, .5f}, {.000f, 1, .028f, C_HAT, .62f}, {.000f, 1, .054f, C_HAT, .72f}, {.0015f, 1, .0555f, C_HAT, .9f}, {.003f, 1, .054f, C_HAT, .8f}, {.003f, 1, .030f, C_HAT, 1}, {.004f, 1, .009f, C_HAT, .8f},
         {.0045f, 1, .0085f, C_HAT2, .8f}, {.018f, .995f, .0085f, C_HAT2, 1}, {.031f, .985f, .0085f, C_HAT2, .9f}, {.032f, .985f, .0065f, C_HAT, .75f}, {.060f, .935f, .0065f, C_HAT, 1}, {.086f, .87f, .006f, C_HAT, 1.02f}, {.103f, .79f, .005f, C_HAT, 1.08f}, {.110f, .66f, .003f, C_HAT, 1.10f}, {.108f, .45f, 0, C_HAT, .92f}, {.106f, .2f, 0, C_HAT, .78f}, {.106f, 0, 0, C_HAT, .74f}};
  if (type == 6)
    r = {{.010f, 1, .001f, C_HAT, .4f}, {.000f, 1, .003f, C_HAT, .5f}, {.000f, 1, .0075f, C_HAT, .6f}, {.003f, 1, .0085f, C_HAT, .62f}, {.036f, 1, .0085f, C_HAT, .62f}, {.0375f, 1, .0105f, C_HAT, .5f}, {.040f, 1, .0115f, C_HAT, 1}, {.056f, 1, .024f, C_HAT, 1},
         {.069f, 1, .034f, C_HAT, 1.02f}, {.0725f, 1, .0365f, C_HAT, .72f}, {.076f, 1, .034f, C_HAT, 1.04f}, {.080f, .90f, .022f, C_HAT, 1}, {.083f, .60f, .008f, C_HAT, .97f}, {.084f, .3f, 0, C_HAT, .97f}, {.084f, 0, 0, C_HAT, .97f}};
  auto rim = [&](float t) { return seat + .006f * cosf(t); };
  auto girth = [&](float t, float y) { const vec3 d{cosf(t), y / .10f, sinf(t)}; return b.reach(d) * len(flat(norm(d))); };
  const int step = q ? 2 : 1;
  skin(q ? 64 : 24, ((int)r.size() - 1) * step, [&](float u, int j, int &c_, float &shade) {
    const int n = (int)r.size(), i = std::min(n - 2, j / step);
    const float f = (float)j / step - i, t = u * TAU, ct = cosf(t), st = sinf(t);
    const Row &A = r[i], &B = r[i + 1];
    float y = lerp(A.y, B.y, f), k = lerp(A.k, B.k, f), off = lerp(A.off, B.off, f);
    c_ = f < .5f ? A.c : B.c, shade = lerp(A.s, B.s, f);
    if (type == 4) {
      const float brim = smooth(.012f, .054f, off), high = smooth(.045f, .10f, y);
      y += brim * (st * st * .013f - (ct > 0 ? .010f * ct * ct : -.012f * ct * ct));
      const float dent = expf(-(fabsf(t > PI ? t - TAU : t) - .62f) * (fabsf(t > PI ? t - TAU : t) - .62f) * 14);  // two fingers have pinched it in front
      off -= high * dent * .026f, shade *= 1 - .22f * high * dent;
      const float across = k * st;  // and a hand has creased the crown from front to back
      y += high * (.006f * ct - (k < .8f ? .022f * expf(-across * across * 14) * (1 - .3f * ct) : 0));
    }
    if (type == 6) y += smooth(.05f, .075f, y) * (.018f * ct * k + .004f), off += smooth(.045f, .07f, y) * .006f * ct;
    if (type == 3) y += .0018f * sinf(t * 5 + 1) * smooth(.010f, .046f, off), off += .0018f * sinf(t * 3) * smooth(.05f, .08f, y);
    const float g = girth(t, rim(t)) * k + off;
    vec3 p{ct * g, rim(t) + y, st * g};
    if (const float l = len(p), s = b.reach(p) + .004f; y > .03f && l < s) p = p * (s / l);
    return p;
  });
  if (type != 6) return;
  for (int face = 0; face < 2; face++)  // the peak: patent leather, curved both ways, 2 mm thick
    skin(q ? 28 : 10, q ? 8 : 3, [&](float u, int j, int &c_, float &shade) {
      if (face) u = 1 - u;
      const float a = (u - .5f) * 2.3f, v = (float)j / (q ? 8 : 3), l = .056f * sqrtf(std::max(0.f, 1 - powf(fabsf(u - .5f) * 2, 2.4f))) * v, g = girth(a, rim(a)) + .0080f;
      c_ = C_HAT2, shade = face ? .6f : v > .9f ? .7f : 1;
      return vec3{cosf(a) * g + l * lerp(1.f, cosf(a), .4f), rim(a) + .004f - face * .002f - l * .62f - .10f * l * v - .010f * sinf(a) * sinf(a) * v, sinf(a) * (g + l * .35f)};
    });
  const float g = girth(0, rim(0)) + .0085f;
  skin(q ? 28 : 10, q ? 3 : 1, [&](float u, int j, int &c_, float &shade) {  // strap along the band
    const float a = (u - .5f) * 2.4f, v = (float)j / (q ? 3 : 1);
    c_ = C_TRIM, shade = v < .1f || v > .9f ? .7f : 1;
    return vec3{cosf(a), 0, sinf(a)} * (girth(a, rim(a)) + .0105f) + vec3{0, rim(a) + .007f + .008f * v, 0};
  });
  const float tilt = .30f;
  skin(q ? 32 : 16, 3, [&](float u, int j, int &c_, float &shade) {  // the badge: eight rays round a boss
    const float a = u * TAU, ray = .5f + .5f * cosf(a * 8), R = j == 0 ? .0165f + .004f * ray : j == 1 ? .012f : j == 2 ? .0085f : 0, h = j == 0 ? 0 : j == 1 ? .0025f : j == 2 ? .0032f : .0055f;
    c_ = C_TRIM, shade = j == 1 ? .62f + .3f * ray : 1;
    return vec3{g + .008f + h + tilt * sinf(a) * R, rim(0) + .047f + sinf(a) * R * 1.15f, -cosf(a) * R};
  });
}
// Woolly hat and baseball cap pulled over the very head that wears them (Bodies::Body::dome), measured from his eyes.
static const Mesh &hatOn(int type, bool back, int who, int q) {
  static std::map<int, Mesh> M;
  Mesh &o = M[who * 32 + type * 4 + back * 2 + (q > 0)];
  if (!o.v.empty()) return o;
  const Bodies::Body &b = gBodies.body[who];
  const vec3 c = b.domeAt() - b.e[B_HEAD];
  if (type >= 3) {
    hatCut(o, b, c, type, q);
    soften(o, type == 5 ? -.2f : .5f);
    return o;
  }
  if (type == 2) {
    MB m(&o);
    dsBaseballCap(m, 0x808080);
    for (Vtx &v : o.v) {
      vec3 p = v.p;
      if (back) p.x = -p.x, p.z = -p.z, p.y += .050f * clampf(p.x / .1085f, -1, 1) * smooth(.112f, .060f, p.y);  // pushed up from the forehead, the peak down the neck
      p.y -= back ? .030f : .018f;
      const vec3 d = norm(p);
      const float stiff = (back ? .3f : 1.f) * smooth(-.1f, .7f, d.x) * smooth(.15f, .6f, d.y) * smooth(1.f, .8f, d.y);
      v.p = c + d * ((b.reach(d) + .0065f + .009f * stiff + .004f * smooth(.3f, 1.f, d.y)) * len({v.p.x / .1085f, v.p.y / .112f, v.p.z / .1085f}));
    }
    dyeable(o, C_HAT);
    soften(o, .55f);
    return o;
  }
  const int ribs = 104, nu = q ? ribs * 4 : 52, cuff = q ? 12 : 4, rise = q ? 26 : 10, nv = 2 + cuff + 2 + rise;
  Rng r(77);
  std::vector<float> row(nv + 1);
  for (float &x : row) x = r.r(-1, 1);
  for (int j = 0; j <= nv; j++)
    for (int i = 0; i <= nu; i++) {
      const float t = TAU * (i % nu) / nu, ct = cosf(t);
      const float rim = -.012f + .024f * ct - .012f * smooth(-.3f, -1.f, ct) + .0015f * sinf(3 * t + 1), top = rim + .058f + .002f * sinf(2 * t);  // heights over the middle of the head
      // inside edge, round the fold, up the turned-over cuff, in behind it, over the crown
      float y, off, shade = 1, rib = 1;
      if (j < 2) y = rim + (j ? .000f : .010f), off = j ? .0035f : .0015f, shade = .45f, rib = .3f;
      else if (j < 2 + cuff) {
        const float s = (float)(j - 2) / (cuff - 1);
        y = lerp(rim, top, s), off = .0035f + .0060f * powf(std::max(0.f, sinf(PI * clampf(.06f + s * .88f, 0, 1))), .35f), shade = lerp(.80f, 1.f, smooth(0, .15f, s)) * lerp(1.f, .86f, smooth(.9f, 1, s));
      } else if (j < 4 + cuff) y = top - (j == 2 + cuff ? .001f : .000f), off = .0058f, shade = .50f, rib = .5f;
      else y = 0, off = 0;
      vec3 d;
      if (j < 4 + cuff) {
        const float R = b.reach({ct, y / .10f, sinf(t)}), h = asinf(clampf(y / R, -.6f, .99f));
        d = {cosf(h) * ct, sinf(h), cosf(h) * sinf(t)};
      } else {
        const float s = (float)(j - 4 - cuff) / (rise - 1), R0 = b.reach({ct, top / .10f, sinf(t)}), h = lerp(asinf(clampf(top / R0, -.6f, .99f)), PI / 2, s);
        d = {cosf(h) * ct, sinf(h), cosf(h) * sinf(t)};
        off = lerp(.0060f, .0125f, smooth(0, .5f, s)) + .006f * smooth(.3f, 1.f, s) + .013f * smooth(.25f, .8f, s) * smooth(.4f, -.9f, d.x);  // a little loose, more so behind
        off += .0016f * sinf(d.x * 60 + 2 * sinf(d.z * 34)) * smooth(0, .3f, s) * smooth(1, .75f, s);
        shade = lerp(.78f, 1.02f, smooth(0, .10f, s)), rib = smooth(1.f, .72f, s);
      }
      const float w = q ? cosf(TAU * i / 4.f) : 0;  // two up, two down
      const vec3 p = c + d * (b.reach(d) + off + .0011f * w * rib + .00022f * row[j] * rib);
      const float s = clampf(shade * (1 + .13f * w * rib + .05f * row[j]), 0, 1.4f);
      o.v.push_back({p, d, {TAU * i / nu * .09f, d.y * .1f}, {(uint8_t)C_HAT, (uint8_t)(s * 180), 0, 255}, {0, 0, 0, 0}});
      if (i && j) {
        const uint32_t k = (uint32_t)o.v.size() - 1, l = k - nu - 1;
        for (uint32_t x : {l - 1, l, k, l - 1, k, k - 1}) o.i.push_back(x);
      }
    }
  if (const vec3 n = cross(o.v[o.i[nu * 6 * 6 + 1]].p - o.v[o.i[nu * 6 * 6]].p, o.v[o.i[nu * 6 * 6 + 2]].p - o.v[o.i[nu * 6 * 6]].p); dot(n, o.v[o.i[nu * 6 * 6]].n) < 0)
    for (size_t t = 0; t + 2 < o.i.size(); t += 3) std::swap(o.i[t + 1], o.i[t + 2]);
  soften(o, -.2f);
  return o;
}
static void drawPerson(MB &m, const Skel &s, const Look &L0, int lod, Bodies::Face face={}) {       // lod 0 near, 1 middle, 2 far
  Look cut;
  const uint8_t gone = gBodies.severedMask(gBodies.who);
  if (gone) {  // what he wore or carried there went with it
    cut = L0;
    if (gone & Bodies::SEV_HEAD) cut.hatT = 0, cut.glasses = cut.phones = false;
    if (gone & (Bodies::SEV_ARM_L | Bodies::SEV_ARM_R)) cut.hold = 0, cut.bag = cut.bag == 2 || cut.bag == 3 ? 0 : cut.bag;
    if (gone & (Bodies::SEV_WAIST | Bodies::SEV_LEG_L | Bodies::SEV_LEG_R)) cut.topT = cut.topT == 3 ? 2 : cut.topT, cut.skirt = false;
  }
  const Look &L = gone ? cut : L0;
  const vec3 *j = s.j;
  static Skin sk;
  sk.mb = &m;
  const int Q = L.hero ? 2 : lod ? 0 : 1, sg = Q == 2 ? 20 : Q ? 14 : 8, tt = L.topT;
  const float bk = L.bulk;
  vec3 hr = norm(j[J_HIPR] - j[J_HIPL]), sr = norm(j[J_SHR] - j[J_SHL]), up = norm(j[J_CHEST] - j[J_PELVIS]), nu = norm(j[J_NECK] - j[J_CHEST]),
       hf = norm(cross(up, hr)), sf = norm(cross(nu, sr)), pv = j[J_PELVIS], ch = j[J_CHEST], hd = j[J_HEAD];
  auto ring = [&](float v, float lo, float ex, vec3 col, Mat mt = M_CLOTH) {  // body cross-section at height v, loosened by a factor plus a margin
    float t = smooth(0, .34f, v);
    vec3 r = norm(lerp(hr, sr, t)), f = norm(lerp(hf, sf, t)), w = torso(v, L.fem);
    w.y += L.belly * .085f * expf(-(v - .13f) * (v - .13f) * 60);
    vec3 c = v < .36f ? pv + up * v : ch + nu * (v - .36f);
    float b = v > .44f ? lerp(1.f, bk, .4f) : bk;
    return Sec{c, r * (w.x * lo * b + ex), f, w.y * lo * b + ex, w.z * lo * b + ex, col, mt};
  };
  float lift = .50f * sat(1 + dot(up, norm(j[J_KNL] + j[J_KNR] - j[J_HIPL] - j[J_HIPR])) - .15f);  // the front of a top rides up as the hips fold
  auto over = [&](Sec c, float v) {  // a hem below the hips hangs over the thighs instead of cutting into them
    if (tt == 3) return c;
    for (int q = 0; q < 2 && v < .03f; q++) {
      vec3 hp = j[q ? J_HIPR : J_HIPL], d = norm(j[q ? J_KNR : J_KNL] - hp),
           o = hp + d * std::min(.22f, std::max(0.f, -v + .01f) / std::max(.35f, -dot(d, up))) - c.c;
      float r = lerp(.090f, .103f, sat((L.baggy - 1) / .55f)) * lerp(1.f, bk, .7f) + .016f, fe = dot(o, hf) + r, w = len(c.a),
            we = std::min(fabsf(dot(o, hr)) + r, w + .05f);
      c.f = std::max(c.f, std::min(fe, c.f + .10f));
      if (we > w) c.a = c.a * (we / w);
    }
    c.sq = smooth(.06f, -.08f, v) * .9f;
    float up_ = lift * smooth(.10f, -.10f, v);
    c.b = c.b + up * up_;
    c.k *= 1 - .22f * up_;
    return c;
  };
  // a point on the pair of thighs and shins, for coats and skirts that hang around both
  auto drape = [&](float t, float r, vec3 col) {
    vec3 dl, dr, a = limbAt(j[J_HIPL], j[J_KNL], j[J_ANL], t, dl), b = limbAt(j[J_HIPR], j[J_KNR], j[J_ANR], t, dr), d = norm(dl + dr),
                 x = norm(projPlane(hr, d)), y = cross(x, d), q = b - a;
    float h = fabsf(dot(q, x)) * .5f + r, g = fabsf(dot(q, y)) * .5f + r * .92f;
    return Sec{(a + b) * .5f, x * h, y, g, g, col, M_CLOTH};
  };
  Sec g[34];
  LSec l[34];
  int n = 0;
  vec3 T = L.top * std::min(1.f, .62f / std::max(L.top.x, std::max(L.top.y, L.top.z))), dk = T * .82f;  // white cloth is kept below burning out in the sun
  sk.lr = lerp(.088f, .100f, sat((L.baggy - 1) / .55f)) * lerp(1.f, bk, .7f) + .012f;
  for (int q = 0; q < 2; q++) {
    sk.la[q] = j[q ? J_HIPR : J_HIPL];
    sk.ld[q] = norm(j[q ? J_KNR : J_KNL] - sk.la[q]);
  }

  const size_t bodyStart = m.out->v.size();
  const bool real = gBodies.draw(m, s, L, T, lod, face);  // without its file the figures are built from tubes, as before
  if (lod > 1) {  // a small figure: six tubes, a head and whatever has a strong outline
    const bool bare_ = L.skirt || (L.wear & WR_SHORTS);
    vec3 body = L.wear & WR_VEST ? vec3{.80f, .30f, .04f} : T;
    const float lo = tt == 0 ? 1.06f : tt == 5 ? 1.24f : 1.13f, hem = tt == 3 ? -.10f : tt == 4 ? -.16f : L.skirt ? -.02f : -.09f;
    g[n++] = ring(-.16f, .8f, 0, L.pants);
    g[n++] = ring(-.07f, 1.05f, .004f, L.pants);
    g[n++] = ring(.05f, 1, 0, L.pants);
    if (L.skirt) {
      g[0] = ring(.05f, 1.02f, .004f, L.pants);
      g[1] = drape(.45f, .10f, L.pants);
      g[2] = drape(1.05f, .11f, L.pants * .9f);
    }
    if (tt != 3 && !real) sk.tube(g, n, 6, 1, 0);
    n = 0;
    if (tt == 3) {
      g[n++] = drape(.95f, .115f, T * .85f);
      g[n++] = drape(.45f, .115f, T);
    }
    g[n++] = ring(hem, lo, .010f, body * .92f);
    if (real && tt == 3 && !L.fem) sk.tube(g, n, 6, 0, 1);
    g[n++] = ring(.14f, lo, .010f, body);
    g[n++] = ring(.33f, lo, .010f, body);
    g[n++] = ring(.44f, lo, .006f, T);
    g[n++] = ring(.515f, 1, .002f, T * .9f);
    if (!real) sk.tube(g, n, 6, 0, 1);
    for (int q = 0; q < 2 && !real; q++) {
      vec3 hp = j[q ? J_HIPR : J_HIPL], kn = j[q ? J_KNR : J_KNL], an = j[q ? J_ANR : J_ANL], f = norm(j[q ? J_TOER : J_TOEL] - an),
           u = norm(projPlane(kn - an, f)), sd = cross(f, u);
      float w = sat((L.baggy - 1) / .55f), r = lerp(1.f, bk, .7f);
      vec3 c = L.skirt ? L.trim : L.pants, c2 = bare_ ? (L.skirt ? L.trim : L.skin) : L.pants;
      const LSec e[] = {{0, .080f * r, 1, 1.2f, c, M_CLOTH},
                        {.5f, lerp(.080f, .098f, w) * r, 1, 1, c, M_CLOTH},
                        {1, lerp(.064f, .087f, w) * r * (bare_ ? .85f : 1), 1, 1, c2, M_CLOTH},
                        {1.95f, (bare_ ? .040f : lerp(.057f, .100f, w)) * r, 1.1f, 1, c2, M_CLOTH}};
      limb(sk, hp, kn, an - u * .02f, hr, sd, e, 4, 5, 0, 0);
      vec3 so = an - u * .045f;
      Sec b[] = {{so - f * .07f, sd * .042f, u * .038f, 1, 1, L.shoe, M_CLOTH}, {so + f * .17f - u * .012f, sd * .044f, u * .022f, 1, 1, L.shoe, M_CLOTH}};
      sk.tube(b, 2, 4);
    }
    for (int q = 0; q < 2 && !real; q++) {
      vec3 sh = j[q ? J_SHR : J_SHL] - nu * .02f, el = j[q ? J_ELR : J_ELL], ha = j[q ? J_HAR : J_HAL], in = sr * (q ? -1.f : 1.f);
      float r = (tt == 0 ? 1.05f : tt == 5 ? 1.4f : 1.2f) * (L.fem ? .88f : 1.f);
      vec3 c = tt == 0 ? (L.longS ? L.top2 : L.skin) : T;
      const LSec e[] = {{0, .050f * r, 1, 1, T, M_CLOTH},
                        {.6f, .054f * r, 1, 1, T, M_CLOTH},
                        {1, .044f * r, 1, 1, c, M_CLOTH},
                        {1.7f, .036f * r, 1, 1, c, M_CLOTH},
                        {1.76f, .034f, 1, 1, L.skin, M_SKIN}};
      limb(sk, sh + in * .03f, el, ha, nu, nu, e, 5, 4, 1, 0);
      vec3 d = norm(ha - el);
      Sec h[] = {{ha - d * .05f, nu * .030f, sf * .028f, 1, 1, L.skin, M_SKIN}, {ha + d * .11f, nu * .030f, sf * .022f, 1, 1, L.skin * .95f, M_SKIN}};
      for (Sec &x : h) {
        x.a = norm(projPlane(sf, d)) * .036f;
        x.b = norm(cross(d, x.a)) * .026f;
      }
      sk.tube(h, 2, 4, 0, 1);
    }
    vec3 fw = norm(j[J_LOOK] - hd), hu = norm(projPlane(norm(hd - j[J_NECK]), fw));
    m.X = frame(fw, hu, cross(fw, hu), hd, L.fem ? .95f : 1);
    m.st = S(L.skin, M_SKIN, .55f);
    if (!real) m.ball({.004f, -.010f, 0}, {.090f, .125f, .074f}, 7, 4), m.cyl({-.02f, -.17f, 0}, {-.01f, -.07f, 0}, .055f, .050f, 5, false);
    const float th = L.hairT == 2 ? 1.35f : L.hairT == 3 ? .97f : 1.05f;
    if (L.hatT) {
      m.st = S(L.hat, M_CLOTH, .9f);
      m.ball({-.012f, .062f, 0}, {.110f, L.hatT == 8 ? .16f : .105f, .096f}, 6, 4);
      if (L.hatT > 1 && L.hatT != 5 && L.hatT != 8)
        m.box({L.capBack                    ? -.10f
               : L.hatT == 4 || L.hatT == 3 ? 0
                                            : .10f,
               .040f, 0},
              {L.hatT == 3 || L.hatT == 4 ? .15f : .07f, .006f, L.hatT == 3 || L.hatT == 4 ? .14f : .07f});
    }
    if (!real && (!L.hatT || L.fem)) {
      m.st = S(L.hair, M_CLOTH, .9f);
      m.ball({-.026f, .030f, 0}, {.088f * th, .108f * th, .082f * th}, 6, 4);
      if (L.hairT == 1 || L.hairT == 5) m.ball({-.050f, -.09f, 0}, {.050f, .13f, .078f}, 5, 3);
    }
    m.X = mat4();
    if (L.bag == 1) {
      m.X = frame(sf, nu, sr, ch);
      m.st = S(L.bagC, M_CLOTH, .9f);
      m.box({-.175f * bk, -.07f, 0}, {.065f, .185f, .135f});
      m.X = mat4();
    } else if (L.bag > 1 && L.bag < 4) {
      m.X = mTrans(j[J_HAR]) * mQuat(qbasis(norm(flat(hf)), {0, 1, 0}));
      m.st = S(L.bagC, M_PLAIN, .6f);
      m.box({0, -.22f, 0}, {.17f, .14f, .045f});
      m.X = mat4();
    }
    return;
  }

  // ---- hips, legs and shoes
  bool bare = L.skirt;
  if (!real) {
  const vec3 pc = tt == 3 ? T : L.pants;
  {  // what a long coat hides has the coat's colour, so nothing dark shows through it in mid stride
    const float V[] = {-.182f, -.165f, -.135f, -.09f, -.03f, .04f, .10f};
    for (float v : V)
      g[n++] = ring(v, (1.02f + lift * (bare || tt == 3 ? 0 : 1.6f) * smooth(-.105f, -.16f, v)) * (v < -.17f ? .72f : 1), .002f, pc * (v < -.17f ? .7f : 1));
    sk.tube(g, n, sg);
    if (!bare && L.topT != 3 && Q) {
      sk.ribbon(5, 6, 0, 0, .012f, .012f, pc * .7f);
    }
  }
  for (int q = 0; q < 2; q++) {
    vec3 hp = j[q ? J_HIPR : J_HIPL], kn = j[q ? J_KNR : J_KNL], an = j[q ? J_ANR : J_ANL], to = j[q ? J_TOER : J_TOEL], leg = norm(an - kn), f = norm(to - an),
         uf = an - j[q ? J_SOR : J_SOL];
    float ul = len(uf);
    uf = ul > .06f && ul < .105f ? uf / ul : -leg;
    uf = norm(projPlane(uf, f));
    vec3 sd = cross(f, uf);
    float b = L.baggy, w = sat((b - 1) / .55f), th = lerp(1.f, bk, .7f) * (L.fem ? 1.03f : 1.f);
    vec3 c = bare ? L.trim : L.pants;
    Mat mt = bare && L.trim.x == L.skin.x ? M_SKIN : M_CLOTH;
    float bend_ = 1 - dot(norm(kn - hp), leg);
    n = 0;
    auto sec = [&](float t, float r, float fr, float kr, float sh) { l[n++] = {t, r, fr, kr, (tt == 3 && t < .7f ? T : c) * sh, mt}; };
    vec3 a0 = hp - norm(kn - hp) * .05f + hf * -.004f, end = an - uf * (bare ? -.01f : lerp(.030f, .046f, w)) + f * (bare ? 0 : .012f * w);
    auto lr = [&](float x, float y) { return lerp(x, y, w) * th; };
    const bool sh_ = L.wear & WR_SHORTS;
    if (bare || sh_) {
      if (sh_) {
        c = L.skin;
        mt = M_SKIN;
        end = an + uf * .01f;
      }
      sec(0, .075f, 1, 1, 1);
      sec(.5f, .072f, 1, 1, 1);
      sec(.85f, .057f, 1, 1, 1);
      sec(1.02f, .052f, 1.1f, .95f, 1);
      sec(1.3f, .050f, .9f, 1.25f, 1);
      sec(1.6f, .043f, .95f, 1.1f, 1);
      sec(1.88f, .034f, 1, 1, 1);
      sec(2, .034f, 1, 1, 1);
      limb(sk, a0, kn, end, hr, sd, l, n, Q == 2 ? 16 : Q ? 11 : 7, 1, 1);
    }
    if (sh_) {
      n = 0;
      c = L.pants;
      mt = M_CLOTH;
      sec(0, .066f * th, 1, 1.35f, .96f);
      sec(.08f, .084f * th, .95f, 1.38f, 1);
      sec(.3f, lr(.090f, .098f), 1, 1.17f, 1);
      sec(.65f, lr(.086f, .104f), 1.05f, 1, 1);
      sec(.95f, lr(.082f, .110f), 1.08f, 1, .98f);
      sec(1.02f, lr(.083f, .112f), 1.08f, 1, .88f);
      limb(sk, a0, kn, end, hr, sd, l, n, Q ? 14 : 8, 1, 2);
    } else if (!bare) {
      sec(0, .066f * th, 1, 1.35f, .96f);
      sec(.08f, .083f * th, .95f, 1.38f, 1);
      sec(.26f, lr(.088f, .096f), 1.0f, 1.17f, 1);
      sec(.55f, lr(.080f, .098f), 1.05f, 1, 1);
      if (Q) sec(.80f, lr(.070f, .092f), 1.04f, 1, 1);
      sec(1.0f, lr(.064f, .087f), 1.08f + .1f * bend_, .95f - .2f * bend_, 1.04f);
      if (Q) sec(1.2f, lr(.062f, .088f), 1, 1.04f, .98f);
      sec(1.45f, lr(.059f, .092f), .96f, 1.1f, .98f);
      if (Q) {
        float z = w * .006f + .001f;
        sec(1.60f, lr(.057f, .095f), 1, 1.03f, 1);
        sec(1.70f, lr(.056f, .095f) + z * .6f, 1.02f, 1.05f, 1.02f);
        sec(1.745f, lr(.055f, .093f) - z, 1.05f, .97f, .88f);
        sec(1.80f, lr(.055f, .097f) + z * .3f, 1.0f, 1.08f, 1.02f);
        sec(1.85f, lr(.055f, .098f) + z * .3f, 1.10f, 1.02f, 1);
        sec(1.89f, lr(.055f, .096f) - z, 1.12f, .94f, .86f);
      }
      sec(1.95f, lr(.057f, .101f), 1.14f, 1.03f, 1);
      sec(2.0f, lr(.057f, .102f), 1.17f, 1.02f, .92f);
      limb(sk, a0, kn, end, hr, sd, l, n, Q == 2 ? 20 : Q ? 14 : 8, 1, 2);
      if (L.stripes && Q)
        for (float o : {-.022f, .022f}) sk.ribbon(2, n - 1, (q ? 0 : .5f) + o, (q ? 0 : .5f) + o, .008f, .008f, L.trim);
    }
    Finish pal[C_N];
    pal[C_SHOE] = S(L.shoe, L.shoeT == 1 ? M_PLAIN : M_CLOTH, L.shoeT == 1 ? .35f : .8f);
    pal[C_SOLE] = S(L.sole, M_PLAIN, .7f);
    pal[C_TRIM] = S(L.trim, M_CLOTH, .8f);
    pal[C_LACE] = S(L.shoe * .8f, M_CLOTH, .9f);
    pal[C_WHITE] = S(0xeee9dc, M_CLOTH, .9f);
    stamp(m, shoeMesh(L.shoeT, Q), frame(f, uf, sd, an, L.fem ? .90f : 1), pal);
  }
  }
  if (L.skirt && !real) {
    n = 0;
    g[n++] = ring(.10f, 1.03f, .008f, T * .8f);
    g[n++] = ring(.02f, 1.0f, .004f, L.pants);
    g[n++] = ring(-.06f, 1.04f, .010f, L.pants);
    for (float t : {.35f, .65f, .92f, 1.12f}) g[n++] = drape(t, .085f + .022f * t, L.pants * (t > 1.1f ? .9f : 1));
    sk.lap = Q ? n : 0;
    sk.ll = .42f;
    sk.tube(g, n, sg + 2, 1, 2);
    sk.lap = 0;
  }

  // ---- torso
  float lo = 1, ex = .008f;
  const float *V;
  int nv;
  static const float VT[] = {-.125f, -.09f, -.04f, .03f, .10f, .18f, .26f, .33f, .39f, .43f, .462f, .488f, .508f},
                     VS[] = {-.13f, -.06f, .03f, .12f, .22f, .32f, .40f, .45f, .485f, .508f};
  V = Q ? VT : VS;
  nv = Q ? 13 : 10;
  n = 0;
  float hem = tt == 0 ? (L.skirt ? -.02f : -.090f) : tt == 1 ? -.075f : tt == 2 || tt == 3 ? -.10f : tt == 4 ? -.17f : tt == 5 ? -.045f : tt == 6 ? -.055f : 0;
  lo = tt == 0 ? 1.05f : tt == 1 ? 1.10f : tt == 2 ? 1.11f : tt == 3 ? 1.10f : tt == 4 ? 1.07f : tt == 5 ? 1.16f : 1.09f;
  ex = tt == 5 ? .022f : tt == 0 ? .008f + .010f * (L.baggy > 1.3f) : .012f;
  if (tt == 3 && real && !L.fem) {  // the skirts of a long coat hang from the jacket; the women's suits have no jacket to hang them from
    for (float t : {.98f, .72f, .46f}) g[n++] = drape(t, .108f * lerp(1.f, bk, .8f) + .014f * t, T * (t > .9f ? .85f : 1));
    for (float v : {-.10f, -.02f, .05f}) g[n++] = ring(v, 1.10f, .014f, T);
    sk.lap = Q ? 6 : 0;
    sk.ll = .42f;
    sk.tube(g, n, sg + 2, 2, 1);
    sk.lap = 0;
  }
  if (!real) {
  if (tt == 3) {
    for (float t : {.98f, .72f, .46f}) g[n++] = drape(t, .108f * lerp(1.f, bk, .8f) + .014f * t, T * (t > .9f ? .85f : 1));
  }
  if (tt == 5 && Q) {
    const int K = 8;
    for (int i = 0; i <= K; i++) {
      float v = lerp(-.045f, .455f, (float)i / K);
      Sec c = ring(v, lo, i && i < K ? .012f : .004f, T * .74f);
      g[n++] = c;
      if (i < K) {
        for (float o : {.3f, .7f}) g[n++] = ring(v + .0625f * o, lo, ex, T * 1.03f);
      }
    }
    g[n++] = ring(.478f, 1.2f, .024f, T);
    g[n++] = ring(.520f, 1.25f, .030f, T);
    g[n++] = ring(.545f, 1.2f, .022f, T * .9f);
  } else {
    if ((tt == 1 || tt == 6) && Q) {
      g[n++] = over(ring(hem - .012f, 1.03f, .004f, dk), hem);
      g[n++] = over(ring(hem + .028f, 1.03f, .005f, dk), hem + .03f);
    }  // ribbed waistband
    for (int i = 0; i < nv; i++) {
      float v = std::max(V[i], hem + .012f * i * (V[i] < hem));
      if (i && V[i] < hem) continue;
      float r = ex;
      if (tt == 0) r += (.010f - .012f * lift) * smooth(.10f, -.10f, v);
      if (tt == 1 || tt == 6) r += .016f * expf(-(v - .02f) * (v - .02f) * 180);
      if (tt == 4) r += .014f * smooth(.02f, -.17f, v);
      if (v > .47f) r *= .45f;
      g[n++] = over(ring(v, v > .47f ? lerp(lo, 1.f, .7f) : lo, r, T * (v < hem + .01f && tt != 3 ? .88f : 1)), v);
    }
    if (tt == 2 || tt == 3 || tt == 6) {
      g[n++] = ring(.535f, 1.12f, .008f, T * .95f);
      g[n++] = ring(.548f, 1.05f, .003f, T * .8f);
    }  // stand-up collar
  }
  sk.lap = Q ? 6 : 0;
  sk.ll = tt == 3 ? .42f : .24f;
  sk.tube(g, n, sg + 2, tt == 1 || tt == 6 ? 1 : 2, 1);
  sk.lap = 0;
  if ((L.wear & WR_APRON) && Q) {
    Sec c[] = {drape(.30f, .152f, L.trim), drape(.74f, .134f, L.trim)};
    sk.apron(7, c, 2, L.trim);
  }
  int jt = n - 1, bot = tt == 3 ? 2 : 0;
  if (tt == 0 && L.hero) sk.print(6, 8, .75f - .115f, .75f + .115f, Kit::tBoard);
  if (Q) {
    if (tt == 0) {
      Sec c[] = {ring(.500f, 1.06f, .006f, dk), ring(.512f, 1.06f, .007f, dk), ring(.517f, .72f, 0, dk)};
      sk.tube(c, 3, sg);
    } else if (tt == 4) {
      int a = n - 6;
      sk.ribbon(a, jt, .25f, .25f, .004f, .062f, {.86f, .86f, .84f});
      sk.ribbon(a, jt, .25f, .25f, .013f, .012f, L.trim, .009f);
      for (float o : {-1.f, 1.f}) sk.ribbon(a - 1, jt, .25f + o * .004f, .25f + o * .080f, .008f, .016f, T * .72f, .010f);
      sk.ribbon(bot, a, .25f, .25f, .003f, .003f, T * .55f);
    } else if (L.open && tt != 1) {
      sk.ribbon(bot, jt, .25f, .25f, .030f, .050f, L.top2);
      for (float o : {-1.f, 1.f}) sk.ribbon(bot, jt, .25f + o * .038f, .25f + o * .085f, .006f, .012f, T * .74f, .008f);
    } else if (tt != 1) {
      sk.ribbon(bot, jt, .25f, .25f, .006f, .006f, tt == 3 ? T * .6f : vec3{.55f, .55f, .56f}, .005f);
    }
    if (tt == 1 && Q) {
      sk.ribbon(2, 5, .165f, .20f, .004f, .004f, T * .68f);
      sk.ribbon(2, 5, .335f, .30f, .004f, .004f, T * .68f);
    }
    if (tt == 3)
      for (float o : {.13f, .37f}) sk.ribbon(4, 5, o, o, .055f, .055f, T * .8f, .006f);
  }
  }
  if (tt == 1 && L.hatT != 5) {  // hood lying on the shoulders
    // right collarbone, side of the neck, shoulder, behind, the sack: to the side, up, ahead, half thickness
    static const float H[][4] = {
        {.012f, .452f, .100f, .010f}, {.052f, .482f, .082f, .017f}, {.086f, .508f, .032f, .024f}, {.090f, .512f, -.042f, .034f}, {0, .488f, -.104f, .048f}};
    n = Q ? 25 : 9;
    const auto ctl = [&](int i, int c) { i = std::max(0, std::min(8, i)); return H[i < 5 ? i : 8 - i][c] * (c == 0 && i > 4 ? -1.f : 1.f); };
    for (int i = 0; i < n; i++) {
      const float t = i * 8.f / (n - 1);
      const int k = std::min(7, (int)t);
      const float f = t - k, o = real ? 1.25f : 1;
      float q[4];
      for (int c = 0; c < 4; c++) {  // a smooth line through them
        const float a = ctl(k - 1, c), b = ctl(k, c), d = ctl(k + 1, c), e = ctl(k + 2, c);
        q[c] = b + .5f * f * (d - a + f * (2 * a - 5 * b + 4 * d - e + f * (3 * (b - d) + e - a)));
      }
      const float fold = Q ? sinf(i * 1.9f + .6f) * .5f + sinf(i * 3.1f) * .3f : 0;
      g[i].c = ch + sr * (q[0] * o) + nu * (q[1] - .36f + (real ? .022f : 0) + .004f * fold) + sf * (q[2] * o);
      g[i].col = T * (1 + .10f * fold);
      g[i].a = {std::max(.004f, q[3] * (1 + .13f * fold)), 0, 0};
    }
    for (int i = 0; i < n; i++) {
      vec3 d = norm(g[std::min(n - 1, i + 1)].c - g[std::max(0, i - 1)].c), o = norm(projPlane(nu, d));
      float r = g[i].a.x;
      g[i].a = norm(cross(d, o)) * r;
      g[i].b = o * r * .80f;
    }
    sk.tube(g, n, Q ? 12 : 6);
    if (Q)
      for (float o : {-1.f, 1.f}) {
        vec3 nn = sf;
        m.st = S(0xdedace, M_CLOTH);
        m.cyl(ch + sr * (o * .034f) + nu * .10f + nn * .118f * bk, ch + sr * (o * .040f) - nu * .06f + nn * .150f * bk, .0035f, .0035f, 5);
      }
  }

  // ---- arms and hands
  vec3 slv = tt == 0 ? (L.longS ? L.top2 : L.skin) : T;
  Mat sm = tt == 0 && !L.longS ? M_SKIN : M_CLOTH;
  float am = lerp(1.f, bk, .6f) * (L.fem ? .88f : 1.f), wide = tt == 0              ? (L.longS ? 1.06f : .94f)
                                                               : tt == 5            ? 1.42f
                                                               : tt == 1 || tt == 6 ? 1.26f
                                                               : tt == 4            ? 1.16f
                                                                                    : 1.24f;
  Finish pal[C_N];
  pal[C_SKIN] = S(L.skin, M_SKIN, .55f);
  for (int q = 0; q < 2; q++) {
    vec3 sh = j[q ? J_SHR : J_SHL] - nu * .020f, el = j[q ? J_ELR : J_ELL], ha = j[q ? J_HAR : J_HAL], in = sr * (q ? -1.f : 1.f), a0 = sh + in * .040f;
    vec3 fd = norm(ha - el);
    if (!real) {
    n = 0;
    bool cuff = sm == M_CLOTH;
    auto sec = [&](float t, float r, float shd = 1, float x = 1) { l[n++] = {t, r * am * wide * x, 1, 1, slv * shd, sm}; };
    sec(0, .030f);
    sec(.07f, .052f);
    sec(.18f, .0605f);
    if (Q) sec(.32f, .0585f);
    sec(.55f, .052f);
    if (tt == 5 && Q) {
      for (float t : {.66f, .80f, .94f, 1.08f, 1.24f, 1.40f, 1.56f, 1.72f, 1.86f}) {
        sec(t - .05f, .044f, .76f, .93f);
        sec(t + .02f, .046f, 1.03f, 1.05f);
      }
      sec(1.95f, .034f, .8f);
    } else {
      if (Q) sec(.80f, .047f);
      sec(1.0f, .044f, 1, 1.03f);
      if (Q) sec(1.2f, .044f, .97f);
      sec(1.45f, .041f);
      sec(1.75f, .035f, 1, cuff ? 1.12f : 1);
      if (cuff && Q) {
        sec(1.88f, .032f, 1, 1.18f);
        sec(1.90f, .030f, .8f, 1.0f);
      }
      sec(1.985f, .0290f, cuff ? .8f : 1, cuff ? 1.02f : .95f);
    }
    limb(sk, a0, el, ha, nu, nu, l, n, Q == 2 ? 16 : Q ? 11 : 7, 1, cuff ? 2 : 1);
    if (L.stripes && Q && tt != 0)
      for (float o : {-.03f, .03f}) sk.ribbon(1, n - 2, .25f + o, .25f + o, .006f, .006f, L.trim);
    if (tt == 0) {
      n = 0;
      float z = L.baggy > 1.3f ? 1.f : .6f;
      for (vec2 v : {vec2{0, .034f}, vec2{.07f, .060f}, vec2{.18f, .069f}, vec2{.38f, .071f + .005f * z}, vec2{.60f, .072f + .010f * z},
                     vec2{.72f + .1f * z, .073f + .013f * z}})
        l[n++] = {v.x, v.y * am, 1, 1, T * (v.x > .7f ? .88f : 1), M_CLOTH};
      limb(sk, a0, el, ha, nu, nu, l, n, Q == 2 ? 18 : Q ? 12 : 8, 1, 2);
    }
    }
    vec3 pm = j[q ? J_PMR : J_PML] - ha;
    float pl = len(pm), grip = sat((pl - .075f) / .04f);
    if (pl < .05f || pl > .135f) {
      pm = restPalm(fd, sf, nu, q);
      grip = 0;
    } else
      pm = pm / pl;
    if (L.bag > 1 && L.bag < 4 && q) grip = 1;
    if (L.hold && !q) grip = 1;
    vec3 hx = projPlane(fd, pm);
    if (len(hx) < .15f) hx = projPlane(-nu, pm);
    hx = norm(hx);
    if (!real) stamp(m, handMesh(grip > .5f, Q), frame(hx, -pm, q ? cross(-pm, hx) : cross(hx, -pm), ha, L.fem ? .84f : .93f), pal);
    if (L.hold == 1 && !q) {
      m.X = frame(hx, -pm, cross(hx, -pm), ha);
      m.st = S(0x2a2c34, M_PLAIN, .4f);
      m.roundBox({.075f, -.034f, .01f}, {.055f, .011f, .022f}, .006f);
      m.st = S(0x9fb8a0, M_PLAIN, .3f, .1f);
      m.box({.095f, -.046f, .01f}, {.018f, .002f, .015f});
      m.X = mat4();
    }
    if (L.hold == 2 && !q) {
      vec3 c = ha + hx * .06f + pm * .045f;
static Mesh cup;
      if (cup.v.empty()) {
        MB k(&cup);
        dsCoffeeCup(k);
      }
      plant(m, cup, mTrans(c - vec3{0, .068f, 0}));
    }
    if (q && (L.bag == 2 || L.bag == 3)) {
      vec3 h = ha + hx * .085f + pm * .02f, f = norm(flat(hf)), e = L.fem ? vec3{0, .05f, 0} : vec3{};
      m.X = mTrans(h) * mQuat(qbasis(f, {0, 1, 0}));
      bagInto(m, L, e);
      m.X = mat4();
    }
  }

  // ---- neck and head
  vec3 fw = norm(j[J_LOOK] - hd), hu = norm(projPlane(norm(hd - j[J_NECK]), fw)), rt = cross(fw, hu), nx = norm(projPlane(sr, hu)), nz = cross(hu, nx);
  float nr = (L.fem ? .043f : .053f) * lerp(1.f, bk, .35f);
  if (!real) {
    Sec c[] = {{ch + nu * .115f, sr * (nr * 1.25f), sf * (nr * 1.2f), 1, 1, L.skin * .8f, M_SKIN},
               {ch + nu * .155f - sf * .004f, sr * nr, sf * nr, 1, 1.05f, L.skin * .88f, M_SKIN},
               {lerp(j[J_NECK], hd, .30f) - fw * .012f, nx * nr, nz * nr, 1, 1.0f, L.skin * .92f, M_SKIN},
               {hd - hu * .060f - fw * .014f, nx * (nr * 1.04f), nz * (nr * 1.02f), 1, 1.02f, L.skin * .95f, M_SKIN},
               {hd - hu * .025f - fw * .010f, nx * (nr * .9f), nz * (nr * .9f), 1, 1.1f, L.skin * .95f, M_SKIN}};
    sk.tube(c, 5, Q ? 14 : 7, 0, 0);
  }
  mat4 X = frame(fw, hu, rt, hd, L.fem ? .95f : 1);
  vec3 stub = lerp(L.skin, L.hair, .30f);
  pal[C_LIP] = S(lerp(L.skin * .88f, L.fem ? vec3{.62f, .18f, .18f} : vec3{.55f, .28f, .24f}, L.fem ? .42f : .20f), M_SKIN, .5f);
  pal[C_GOAT] = L.beard == 1 || L.beard == 2 ? S(L.hair, M_CLOTH, .9f) : S(L.beard == 3 ? stub : L.skin, M_SKIN, .55f);
  pal[C_BEARD] = L.beard == 2 ? S(L.hair, M_CLOTH, .9f) : S(L.beard == 3 ? stub : L.skin, M_SKIN, .55f);
  pal[C_WHITE] = S(0xe6e0d8, M_PLAIN, .4f);
  pal[C_IRIS] = S(0x1c120c, M_PLAIN, .3f);
  pal[C_HAIR] = S(L.hair, M_CLOTH, .8f);
  hatPaint(L, pal);
  pal[C_TIP] = S(lerp(L.hair, vec3{.88f, .74f, .42f}, .75f), M_CLOTH, .8f);
  if (!real) stamp(m, headMesh(Q, L.fem), X, pal);
  if (!real && L.hatT != 5 && !(L.hairT == 3 && L.hatT == 1)) stamp(m, hairMesh(L.hairT, L.hatT > 0, !Q), X, pal);
  if (real && L.hatT && L.hatT < 7)
    stamp(m, hatOn(L.hatT, L.capBack, gBodies.headOf, Q), gBodies.headX, pal);
  else if (L.hatT == 2 && L.capBack)
    stamp(m, hatMesh(2, Q), X * frame({-1, 0, 0}, {0, 1, 0}, {0, 0, -1}, {.004f, .008f, 0}), pal);
  else if (L.hatT)
    stamp(m, hatMesh(L.hatT, Q), real && L.hatT == 5 ? X * frame({1.02f, 0, 0}, {0, .94f, 0}, {0, 0, Q ? .90f : .80f}, {.012f, -.006f, 0}) : X, pal);  // the hood was cut for a rounder head
  if (Q) {
    m.X = X;
    if (L.glasses) {
      m.st = S(0x15151a, M_PLAIN, .25f);
      const float hi = std::max(L.hair.x, std::max(L.hair.y, L.hair.z)), lo = std::min(L.hair.x, std::min(L.hair.y, L.hair.z));
      const bool read = hi > .32f && hi - lo < .09f;  // the old wear them to see: rims, no dark glass
      for (float o : {-1.f, 1.f}) {
        if (read)
          for (int k = 0; k < 24; k++) {
            auto at = [&](int i) { const float a = TAU * i / 24, z = .032f + .0225f * cosf(a); return vec3{.101f - 2.2f * z * z, .010f + .0165f * sinf(a), o * z}; };  // bent round the face
            m.cyl(at(k), at(k + 1), .0010f, .0010f, 6, false);
          }
        else
          m.roundBox({.088f, .014f, o * .032f}, {.004f, .015f, .023f}, .003f);
        m.cyl({read ? .0945f : .088f, .018f, o * .053f}, {.082f, .019f, o * .0735f}, .0012f, .0012f, 6, false);  // hinge, then the arm back over the ear
        m.cyl({.082f, .019f, o * .0735f}, {-.006f, .017f, o * .0800f}, .0012f, .0012f, 6, false);
      }
      m.cyl({read ? .1005f : .092f, .015f, -.0105f}, {read ? .1005f : .092f, .015f, .0105f}, .0012f, .0012f, 6, false);
    }
    if (L.phones) {
if (Q) {
        static Mesh phones;
        if (phones.v.empty()) {
          MB k(&phones);
          dsHeadphones(k);
          for (Vtx &v : phones.v) {  // smaller cups, and a band that clears the hair
            const float z = fabsf(v.p.z);
            v.p = {v.p.x * .66f, v.p.y * lerp(.66f, 1.38f, smooth(.035f, .085f, v.p.y)), (z > .068f ? .068f + (z - .068f) * .50f : z) * (v.p.z < 0 ? -1.f : 1.f)};
          }
        }
        const float r = L.hatT == 1 || L.hairT == 2 ? 1.12f : 1;
        plant(m, phones, m.X * frame({1, 0, 0}, {0, r, 0}, {0, 0, 1}, {-.008f, 0, 0}));
      } else {
      m.st = S(0xb8bcc2, M_METAL, .35f, 0, .8f);
      vec3 a{-.01f, .0f, .088f};
      for (int i = 0; i < 10; i++) {
        float t = PI * (i + 1) / 10;
        float r = L.hatT == 1 || L.hairT == 2 ? 1.12f : 1;
        vec3 b{-.01f, .152f * sinf(t) * r, .088f * cosf(t) + 0.f};
        m.cyl(a, b, .005f, .005f, 5, false);
        a = b;
      }
      for (float o : {-1.f, 1.f}) {
        m.st = S(0x17171a, M_PLAIN, .6f);
        m.cyl({-.008f, .002f, o * .076f}, {-.008f, .002f, o * .098f}, .034f, .030f, 12);
        m.st = S(L.trim, M_PLAIN, .4f);
        m.cyl({-.008f, .002f, o * .098f}, {-.008f, .002f, o * .101f}, .018f, .016f, 10);
      }
      }
    }
    m.X = mat4();
  }

  // ---- extras
  if (L.wear) {
    const int w = L.wear;
    auto band = [&](float v0, float v1, float lo_, float ex_, vec3 col) {
      Sec c[] = {ring(v0, lo_, ex_ - .003f, col * .8f), ring(v0 + .004f, lo_, ex_, col), ring(v1 - .004f, lo_, ex_, col),
                 ring(v1, lo_, ex_ - .003f, col * .8f)};
      sk.tube(c, 4, sg + 2, 0, 0);
    };
    auto front = [&](float v) {
      vec3 t = torso(v, L.fem);
      return t.y * lo * bk + ex + L.belly * .092f * lo * bk * expf(-(v - .13f) * (v - .13f) * 60);
    };
    auto on = [&](float x, float v, float z) { return pv + up * std::min(v, .36f) + nu * std::max(0.f, v - .36f) + sr * x + sf * (z * front(v)); };
    if (w & WR_VEST && !real) {  // a scanned body wears one cut to its shirt (Bodies::vest)
      Sec c[9];
      int k = 0;
      for (float v : {-.075f, -.02f, .06f, .14f, .22f, .30f, .37f, .42f, .455f}) c[k++] = ring(v, lo * 1.03f, ex + .012f, {.80f, .27f, .03f});
      sk.tube(c, 9, sg + 2, 2, 2);
      if (Q) {
        for (float o : {-1.f, 1.f}) sk.ribbon(0, 8, .25f + o * .095f, .25f + o * .085f, .017f, .017f, {.62f, .64f, .62f});
        sk.ribbon(0, 8, .25f, .25f, .004f, .004f, {.12f, .12f, .10f});
      }
      band(.03f, .065f, lo * 1.03f, ex + .017f, {.62f, .64f, .62f});
    }
    if ((w & (WR_BELT | WR_POUCH)) && Q) {
      band(w & WR_BELT ? -.008f : .012f, w & WR_BELT ? .040f : .036f, tt == 0 ? 1.06f : 1.10f, ex + .012f, {.030f, .029f, .032f});
      mat4 B = frame(hf, up, hr, pv);
      vec3 t = torso(.02f, L.fem) * bk;
      m.X = B;
      if (w & WR_BELT) {
        m.st = S(0xb8bcc2, M_METAL, .3f, 0, .9f);
        m.box({t.y * 1.1f + .022f, .016f, 0}, {.004f, .017f, .024f});
        m.st = S(0x17171a, M_PLAIN, .45f);
        m.roundBox({.010f, -.055f, t.x * 1.1f + .036f}, {.038f, .078f, .017f}, .008f);
        m.st = S(0x0f0f11, M_PLAIN, .5f);
        m.roundBox({-.018f, .034f, t.x * 1.1f + .038f}, {.018f, .034f, .013f}, .004f);
        m.st = S(0x1c1c20, M_PLAIN, .5f);
        m.roundBox({-.035f, .018f, -t.x * 1.1f - .030f}, {.022f, .056f, .015f}, .004f);
        m.cyl({-.045f, .07f, -t.x * 1.1f - .030f}, {-.045f, .14f, -t.x * 1.1f - .030f}, .005f, .004f, 6);
        for (float o : {-1.f, 1.f}) m.roundBox({t.y * .9f + .016f, .008f, o * t.x * .62f}, {.012f, .026f, .024f}, .005f);
        m.roundBox({-t.z * 1.1f - .020f, .010f, .05f}, {.014f, .028f, .030f}, .005f);
      } else {
        m.st = S(L.bagC, M_CLOTH, .85f);
        m.roundBox({t.y * 1.1f + .052f + L.belly * .05f, .005f, .02f}, {.036f, .052f, .092f}, .022f);
        m.st = S(0xb8bcc2, M_METAL, .35f, 0, .8f);
        m.box({t.y * 1.1f + .088f + L.belly * .05f, .030f, .02f}, {.002f, .002f, .070f});
      }
      m.X = mat4();
    }
    if ((w & WR_BADGE) && Q) {
      vec3 c = on(-.072f, .365f, .97f);
      m.X = frame(sf, nu, sr, c);
      m.st = S(0xd2aa48, M_METAL, .25f, 0, .95f);
      m.ball({0, 0, 0}, {.007f, .024f, .019f}, 8, 6);
      m.box({-.002f, -.002f, .144f}, {.004f, .006f, .026f});
      m.X = mat4();
    }
    if ((w & WR_PATCH) && Q)
      for (int q = 0; q < 2; q++) {
        vec3 a = j[q ? J_SHR : J_SHL], b = j[q ? J_ELR : J_ELL], d = norm(b - a), o = norm(projPlane(sr * (q ? 1.f : -1.f) + sf * .15f, d));
        m.X = frame(o, -d, cross(o, -d), lerp(a, b, .36f) + o * (.0535f * am * wide));
        m.st = S(0x24427e, M_CLOTH, .8f);
        m.ball({0, 0, 0}, {.006f, .036f, .029f}, 8, 6);
        m.st = S(0xd2aa48, M_CLOTH, .7f);
        m.ball({.003f, .004f, 0}, {.005f, .018f, .014f}, 7, 5);
        m.X = mat4();
      }
    if ((w & WR_TIE) && Q) {
      vec3 a = on(0, .455f, 1.0f) + sf * .006f, e = on(0, .385f, 1.0f) + sf * .012f, b = on(0, .28f, 1.0f) + sf * .012f, c = on(0, .08f, 1.0f) + sf * .016f,
           d = on(0, .185f, 1.0f) + sf * .016f;
      Sec t[] = {{a, sr * .015f, sf * .010f, 1, 1, L.trim},
                 {lerp(a, e, .4f), sr * .009f, sf * .007f, 1, 1, L.trim * .85f},
                 {e, sr * .015f, sf * .005f, 1, 1, L.trim},
                 {b, sr * .021f, sf * .005f, 1, 1, L.trim},
                 {d, sr * .025f, sf * .005f, 1, 1, L.trim},
                 {c, sr * .029f, sf * .005f, 1, 1, L.trim},
                 {c - up * .035f, sr * .003f, sf * .004f, 1, 1, L.trim}};
      sk.tube(t, 7, 6);
      m.st = S(T * 1.08f, M_CLOTH, .9f);
      for (float o : {-1.f, 1.f}) {
        m.X =
            frame(norm(sf + sr * o * .5f), norm(nu + sr * o * .5f), norm(cross(norm(sf + sr * o * .5f), norm(nu + sr * o * .5f))), on(o * .036f, .470f, 1.0f));
        m.box({0, 0, 0}, {.004f, .016f, .028f});
      }
      m.X = mat4();
    }
    if ((w & WR_BRASS) && Q) {
      m.st = S(0xd2aa48, M_METAL, .25f, 0, .95f);
      for (float v : {.02f, .11f, .20f, .29f})
        for (float o : {-1.f, 1.f}) m.ball(on(o * (.040f + .06f * v), v, 1.02f), {.0085f, .0085f, .0085f}, 7, 5);
      for (float o : {-1.f, 1.f}) {
        vec3 a = j[o > 0 ? J_SHR : J_SHL];
        m.X = frame(sf, nu, sr, a + nu * (.040f * bk) - sr * (o * .035f));
        m.roundBox({0, 0, 0}, {.035f, .006f, .052f}, .005f);
        m.X = mat4();
      }
    }
    // WR_SCARF intentionally omitted (removed on user request)
    if ((w & WR_CAMERA) && Q) {
      vec3 c = on(0, .20f, 1) + sf * .040f, a = on(-.075f, .47f, .55f), b = on(.075f, .47f, .55f);
      for (float o : {-1.f, 1.f}) {
        vec3 p0 = c + sr * (o * .062f) + nu * .03f, p1 = o < 0 ? a : b;
        Sec t[] = {{p0, sr * .007f, sf * .003f, 1, 1, {.03f, .03f, .035f}},
                   {lerp(p0, p1, .5f) + sf * .015f, sr * .007f, sf * .003f, 1, 1, {.03f, .03f, .035f}},
                   {p1, sr * .007f, sf * .003f, 1, 1, {.03f, .03f, .035f}},
                   {ch + nu * .15f - sf * .06f + sr * (o * .02f), sr * .007f, sf * .003f, 1, 1, {.03f, .03f, .035f}}};
        sk.tube(t, 4, 5);
      }
      m.X = frame(sf, nu, sr, c);
      m.st = S(0x1a1a1e, M_PLAIN, .45f);
      m.roundBox({0, 0, 0}, {.024f, .036f, .064f}, .007f);
      m.st = S(0xa8acb2, M_METAL, .35f, 0, .8f);
      m.box({0, .038f, 0}, {.020f, .006f, .050f});
      m.st = S(0x101014, M_PLAIN, .3f);
      m.cyl({.02f, -.004f, .008f}, {.062f, -.004f, .008f}, .028f, .026f, 14);
      m.st = S(0x3a4a68, M_PLAIN, .1f);
      m.cyl({.0615f, -.004f, .008f}, {.063f, -.004f, .008f}, .020f, .020f, 12);
      m.X = mat4();
    }
  }

  // ---- bags worn on the body
  auto P3 = [&](float x, float y, float z) { return ch + sr * x + nu * y + sf * z; };
  float dp = bk * (tt == 5 ? 1.25f : tt == 0 ? 1.08f : 1.18f);
  auto strap = [&](std::initializer_list<vec3> p, vec3 col, float w) {
    n = 0;
    for (auto &q : p) g[n++].c = q;
    for (int i = 0; i < n; i++) {
      vec3 d = norm(p.begin()[std::min(n - 1, i + 1)] - p.begin()[std::max(0, i - 1)]), o = norm(projPlane(p.begin()[i] - (ch - nu * .02f), d));
      g[i].a = cross(d, o) * w;
      g[i].b = o * .007f;
      g[i].f = g[i].k = 1;
      g[i].col = col;
      g[i].mat = M_CLOTH;
    }
    sk.tube(g, n, 6);
  };
  if (L.bag == 1) {
    m.X = frame(sf, nu, sr, ch);
    float b = -.110f * dp;
    if (Q) {
      static Mesh pack;
      if (pack.v.empty()) {
        MB k(&pack);
        dsBackpackSoft(k), dyeable(pack, C_HAT);
      }
      Finish dye[C_N];
      dye[C_HAT] = S(L.bagC, M_CLOTH, .88f);
      stamp(m, pack, m.X * mTrans({b - .052f, -.070f, 0}), dye);
    } else {
    Ring r[] = {{{b - .06f, -.275f, 0}, {.050f, 0, 0}, {0, 0, .115f}, L.bagC * .8f}, {{b - .068f, -.24f, 0}, {.078f, 0, 0}, {0, 0, .140f}, L.bagC},
                {{b - .070f, -.08f, 0}, {.082f, 0, 0}, {0, 0, .146f}, L.bagC},       {{b - .060f, .06f, 0}, {.072f, 0, 0}, {0, 0, .138f}, L.bagC},
                {{b - .045f, .115f, 0}, {.045f, 0, 0}, {0, 0, .110f}, L.bagC},       {{b - .035f, .13f, 0}, {.012f, 0, 0}, {0, 0, .06f}, L.bagC * .9f}};
    m.loft(r, 6, Q ? 18 : 10, true, .62f);
    }
    m.X = mat4();
    if (real && !lod) {
      // Fit the padded harness to the clothed shoulders after skinning. The
      // dominant bone excludes the forearms when a hand crosses the chest.
      const uint32_t key = Bodies::hash(L);
      const auto &body = gBodies.body[gBodies.pick(L, key)];
      const auto *suit = Bodies::find(body.suit, Bodies::suitOf(L, key), 0);
      const auto &vertices = (suit ? *suit : body.suit[0].lod[0]).v;
      // Topology never changes during a suit's lifetime. Skip face, shoes,
      // fingers and legs on subsequent frames. Part indices are 16-bit.
      static std::unordered_map<const Bodies::BVtx *, std::vector<uint16_t>> torsoNodes;
      auto entry = torsoNodes.try_emplace(vertices.data());
      auto &nodes = entry.first->second;
      if (entry.second) {
        for (size_t j=0; j<vertices.size(); ++j) {
          const auto &v = vertices[j];
          if (v.b[0]<B_HEAD && (v.slot==BS_TOP || v.slot==BS_TOP2 || v.slot==BS_FIXED || v.slot==BS_SKIN))
            nodes.push_back((uint16_t)j);
        }
      }
      const float wide = lerp(1.f, bk, .60f);
      const vec3 path[] = {
        {.073f, .036f,-.132f}, {.079f, .093f,-.087f}, {.088f, .120f,-.042f},
        {.094f, .128f, .008f}, {.096f, .118f, .050f}, {.096f, .092f, .091f},
        {.096f, .055f, .116f}, {.097f, .012f, .128f}, {.107f,-.029f, .126f},
        {.124f,-.063f, .112f}, {.142f,-.092f, .089f}, {.155f,-.113f, .055f},
        {.158f,-.134f,-.010f}, {.129f,-.167f,-.131f}
      };
      constexpr int count = sizeof(path) / sizeof(*path);
      for (float side : {-1.f,1.f}) {
        vec3 out[count];
        float offset[count] = {};
        for (int i=0; i<count; ++i) {
          const vec3 p = path[i];
          g[i].c = P3(side*p.x*wide, p.y, p.z*dp*.9f);
        }
        // A rounded support envelope bridges the valleys between folds.
        for (int i=1; i<count-1; ++i) {
          const vec3 tangent = norm(g[i+1].c - g[i-1].c);
          out[i] = norm(projPlane(i < 6 ? cross(sr,tangent) : sf + sr*(side*std::max(0.f,(i-7)*.4f)),tangent));
          offset[i] = -.022f;
        }
        for (uint16_t j : nodes) {
          const vec3 p=m.out->v[bodyStart+j].p;
          const float x=dot(p-ch,sr)*side;
          if (x<.030f || x>.22f || fabsf(dot(p-ch,nu))>.21f) continue;
          for (int i=1; i<count-1; ++i) {
            const vec3 d=p-g[i].c;
            const float along=dot(d,out[i]), across=dot(d,d)-along*along;
            if (across<.0049f) offset[i]=std::max(offset[i],along+.011f-10.f*across);
          }
        }
        for (int i=1; i<count-1; ++i)
          g[i].c += out[i]*clampf(.20f*(offset[i-1]+offset[i+1])+.60f*offset[i],-.020f,.055f);
        for (int i=0; i<count; ++i) {
          const vec3 d = norm(g[std::min(count-1,i+1)].c-g[std::max(0,i-1)].c);
          const vec3 normal = norm(projPlane(out[std::max(1,std::min(i,count-2))],d));
          const float pad = smooth(.0f,2.f,i)*smooth(11.f,8.f,i);
          g[i] = {g[i].c, cross(d,normal)*(.0125f+.012f*pad), normal*(.002f+.0055f*pad),
                  1,1,lerp(vec3{.036f,.033f,.031f}, L.bagC*.78f, pad),M_CLOTH,.85f};
        }
        sk.tube(g,count,12);
        // Dark piping and narrow webbing take the load at the adjuster.
        const vec3 edge=L.bagC*.32f + vec3{.01f,.009f,.009f};
        for (float u : {.123f,.377f}) sk.ribbon(1,10,u,u,.0015f,.0015f,edge,.0008f);
        sk.ribbon(5,10,.25f,.25f,.008f,.009f,edge,.0009f);
        const vec3 a=norm(g[9].a), b=norm(g[9].b);
        m.X=frame(a,b,cross(a,b),g[9].c+b*.007f);
        m.st=S(0x282728,M_PLAIN,.48f);
        for (float o : {-1.f,1.f}) {
          m.box({.014f*o,0,0},{.002f,.003f,.012f});
          m.box({0,0,.010f*o},{.014f,.003f,.002f});
        }
        m.X=mat4();
      }
    } else {
      const float out = real ? 1 + .14f * clampf((L.bulk - 1.02f) * 5 + L.belly * .7f, 0, 1.1f) : 1;  // round the belly of Bodies::pose, under the arm and back to the pack
      for (float o : {real ? -.84f : -1.f, real ? .84f : 1.f})  // the new bodies are slimmer there
        strap({P3(o * .080f, .02f, -.115f * dp), P3(o * .092f, .106f, -.07f * dp), P3(o * .098f, .120f * lerp(1, bk, .3f), .015f),
               P3(o * .104f, .065f, .100f * dp), P3(o * .122f, -.015f, .130f * dp * out), P3(o * .158f * out, -.080f, .100f * dp * out), P3(o * .190f * bk * out, -.125f, .010f), P3(o * .165f * bk * out, -.155f, -.100f * dp)},
              L.bagC * .8f, .021f);
    }
  }
  if (L.bag == 4) {
    vec3 b = pv - hr * (.215f * bk) - up * .02f - hf * .02f;
    strap({P3(.070f, .11f, .0f) - sr * .15f, P3(-.10f, .10f, .07f * dp), P3(-.135f, -.05f, .115f * dp), b + hf * .09f + up * .10f}, L.bagC * .7f, .011f);
    strap({P3(.070f, .11f, .0f) - sr * .15f, P3(-.10f, .10f, -.07f * dp), P3(-.14f, -.08f, -.115f * dp), b - hf * .09f + up * .10f}, L.bagC * .7f, .011f);
    m.X = frame(hf, up, hr, b);
    if (Q) {
      static Mesh bag;
      if (bag.v.empty()) {
        MB k(&bag);
        dsLeatherBag(k), dyeable(bag, C_HAT);
      }
      Finish dye[C_N];
      dye[C_HAT] = S(L.bagC, M_PLAIN, .5f);
      stamp(m, bag, m.X * mQuat(qaxis({0, 1, 0}, PI)), dye);
    } else {
      m.st = S(L.bagC, M_PLAIN, .5f);
      m.roundBox({0, 0, 0}, {.145f, .105f, .040f}, .022f);
    }
    m.X = mat4();
  }
}

// ---- the board: deck with kicks and concave, grip, graphic, trucks, wheels ----
static const float DECK_Y = .105f, BOARD_HALF = .405f;
static void buildBoard(MB &m, vec4 graphic) {
  const int N = 26, K = 8;
  auto prof = [](float x) {
    float a = fabsf(x);
    return a > .245f ? powf((a - .245f) / .16f, 1.5f) * .062f : 0.f;
  };
  auto wid = [](float x) {
    float a = fabsf(x), e = .30f;
    return a > e ? .103f * sqrtf(std::max(0.f, 1 - powf((a - e) / (BOARD_HALF - e), 2.3f))) : .103f;
  };
  for (int side = 0; side < 2; side++)
    for (int i = 0; i < N; i++)
      for (int k = 0; k < K; k++) {
        float x0 = lerp(-BOARD_HALF, BOARD_HALF, (float)i / N), x1 = lerp(-BOARD_HALF, BOARD_HALF, (float)(i + 1) / N);
        float v0 = -1 + 2.f * k / K, v1 = v0 + 2.f / K;
        auto P = [&](float x, float v) { return vec3{x, DECK_Y + prof(x) + .007f * v * v - (side ? .012f : 0), v * wid(x)}; };
        vec3 a = P(x0, v0), b = P(x1, v0), c = P(x1, v1), d = P(x0, v1);
        if (side) {
          m.st = S({1, 1, 1}, M_SIGN, .3f, 0, 1);
          auto U = [&](vec3 p) { return vec2{lerp(graphic.x, graphic.z, p.x / (2 * BOARD_HALF) + .5f), lerp(graphic.y, graphic.w, p.z / .206f + .5f)}; };
          vec3 n{0, -1, 0};
          uint32_t q = m.vert(a, n, U(a));
          m.vert(b, n, U(b));
          m.vert(c, n, U(c));
          m.vert(d, n, U(d));
          m.tri(q, q + 1, q + 2);
          m.tri(q, q + 2, q + 3);
        } else {
          m.st = S(0x1a1a1c, M_GRIP, .95f);
          m.quad(d, c, b, a);
        }
      }
  m.st = S(0xd8a860, M_PLAIN, .6f);
  for (int s = -1; s <= 1; s += 2)
    for (int i = 0; i < N; i++) {
      float x0 = lerp(-BOARD_HALF, BOARD_HALF, (float)i / N), x1 = lerp(-BOARD_HALF, BOARD_HALF, (float)(i + 1) / N);
      vec3 a{x0, DECK_Y + prof(x0) + .007f, s * wid(x0)}, b{x1, DECK_Y + prof(x1) + .007f, s * wid(x1)}, dn{0, -.012f, 0};
      m.quad(a + dn, b + dn, b, a);
    }
  for (float s : {-.215f, .215f}) {
    m.st = S(0xb8bcc2, M_METAL, .3f, 0, .95f);
    m.box({s, DECK_Y - .018f, 0}, {.042f, .006f, .028f});
    m.box({s - sgn(s) * .008f, DECK_Y - .038f, 0}, {.018f, .02f, .016f});
    m.cyl({s, .030f, -.07f}, {s, .030f, .07f}, .012f, .012f, 8);
    m.st = S(0xf2efe6, M_PLAIN, .35f);
    for (float w : {-.086f, .086f}) {
      m.cyl({s, .0275f, w - .017f}, {s, .0275f, w + .017f}, .0275f, .0275f, 16);
      m.st = S(0xb8bcc2, M_METAL, .3f, 0, .9f);
      m.cyl({s, .0275f, w - .019f}, {s, .0275f, w + .019f}, .011f, .011f, 8);
      m.st = S(0xf2efe6, M_PLAIN, .35f);
    }
    m.st = S(0xc8ccd0, M_METAL, .3f, 0, .9f);
    for (float a : {-.03f, .03f})
      for (float b : {-.018f, .018f}) m.box({s + a, DECK_Y + .002f, b}, {.004f, .0015f, .004f});
  }
}

// ---- skater pose: a vector of parameters, every one eased toward a target ----
// Feet are given on the deck: along the board, height over the grip, across toward the toes, then yaw toward the nose, pitch (toe up) and roll.
enum PoseP {
  P_CROUCH,
  P_BEND,
  P_TILT,
  P_TWIST,
  P_HIPTW,
  P_SHX,
  P_SHZ,
  P_LX,
  P_LY,
  P_LZ,
  P_LYAW,
  P_LPIT,
  P_LROL,
  P_RX,
  P_RY,
  P_RZ,
  P_RYAW,
  P_RPIT,
  P_RROL,
  P_ALX,
  P_ALY,
  P_ALZ,
  P_ARX,
  P_ARY,
  P_ARZ,
  P_GRAB,
  P_N
};
struct Pose {
  float v[P_N] = {};
  float &operator[](int i) { return v[i]; }
  float operator[](int i) const { return v[i]; }
};
static Pose restPose() {
  Pose p;
  p[P_CROUCH] = .15f;
  p[P_BEND] = .20f;
  p[P_TWIST] = .55f;
  p[P_HIPTW] = .12f;
  p[P_LX] = .20f;
  p[P_RX] = -.25f;
  p[P_LYAW] = .50f;
  p[P_RYAW] = .06f;
  p[P_ALX] = .14f;
  p[P_ALY] = -.46f;
  p[P_ALZ] = .12f;
  p[P_ARX] = -.12f;
  p[P_ARY] = -.47f;
  p[P_ARZ] = .10f;
  return p;
}
// Borrow all 26 spring channels. Deck contacts, torso, grab and the final
// joint solve are a single Blood call, with the original board dimensions.
static Skel skaterSkel(const Pose &p, vec3 board, quat bq, vec3 body, vec3 look, vec3 grabPt) {
  static_assert(P_CROUCH==0 && P_BEND==1 && P_TILT==2 && P_TWIST==3 && P_HIPTW==4 && P_SHX==5 && P_SHZ==6);
  static_assert(P_LX==7 && P_LY==8 && P_LZ==9 && P_LYAW==10 && P_LPIT==11 && P_LROL==12);
  static_assert(P_RX==13 && P_RY==14 && P_RZ==15 && P_RYAW==16 && P_RPIT==17 && P_RROL==18);
  static_assert(P_ALX==19 && P_ALY==20 && P_ALZ==21 && P_ARX==22 && P_ARY==23 && P_ARZ==24 && P_GRAB==25 && P_N==26);
  const gridlock_PedSkaterFrame frame{
      {board.x,board.y,board.z}, {bq.x,bq.y,bq.z,bq.w}, {body.x,body.y,body.z},
      {look.x,look.y,look.z}, {grabPt.x,grabPt.y,grabPt.z}, DECK_Y, BOARD_HALF};
  gridlock_PedSkeleton pose{};
  bloodCall<grid_ped_skater_pose>(&pose, &frame, p.v, P_N);
  return __builtin_bit_cast(Skel, pose);
}

// ---- Stride procedural gait styles & curved running (MIT, jakey/stride) ----
struct StrideStyle {
  float weight = 0, stride = 0, stance = 0, bounce = 0, sway = 0, twist = 0, posture = 0, swing = 0, elbow = 0, carriage = 0, bank = 0, expression = 0;
};
static float strideBlend(float trim, float bias) {
  const float mag = fabsf(bias);
  const float shift = mag < .78f ? bias : sgn(bias) * (.78f + .2f * tanhf((mag - .78f) / .2f));
  return trim + (1.f - fabsf(trim)) * shift;
}
static StrideStyle strideResolve(float presentation, float footwork, float confidence, float energy, float fluidity, float swagger, float weightTrim = 0) {
  StrideStyle s;
  const float p = clampf(presentation, -1.f, 1.f), f = clampf(footwork, -1.f, 1.f), c = clampf(confidence, -1.f, 1.f),
              e = clampf(energy, -1.f, 1.f), l = clampf(fluidity, -1.f, 1.f), w = clampf(swagger, -1.f, 1.f);
  s.weight = strideBlend(clampf(weightTrim, -1.f, 1.f), -.67f * f);
  s.stride = strideBlend(0, .53f * e + .22f * c - .08f * w);
  s.stance = strideBlend(0, .72f * p - .22f * f + .12f * c + .15f * w);
  s.bounce = strideBlend(0, .30f * f + .17f * e + .19f * l + .20f * w);
  s.sway = strideBlend(0, -.84f * p + .16f * l + .33f * w);
  s.twist = strideBlend(0, .39f * p + .33f * l + .48f * w);
  s.posture = strideBlend(0, .16f * p - .48f * c + .23f * e - .09f * w);
  s.swing = strideBlend(0, .10f * p + .49f * e + .19f * c + .13f * l + .12f * w);
  s.elbow = strideBlend(0, .11f * p + .30f * e - .18f * c - .10f * l);
  s.carriage = strideBlend(0, .74f * p + .21f * c + .16f * w);
  s.bank = strideBlend(0, .35f * l + .29f * e + .19f * w);
  s.expression = strideBlend(0, .52f * l + .18f * e + .18f * w);
  return s;
}
// Deterministic per-person gait personality derived from build, wardrobe and seed (zero per-NPC state).
static StrideStyle strideStyleFor(const Look &L, int seed) {
  auto h = [&](uint32_t salt) {
    uint32_t x = (uint32_t)(seed * 2654435761u) ^ (salt * 2246822519u);
    x ^= x >> 16;
    x *= 0x45d9f3bu;
    x ^= x >> 16;
    return (float)(x & 1023u) * (2.f / 1023.f) - 1.f;
  };
  const bool cop = (L.wear & WR_BADGE) != 0;
  const float heavy = clampf((L.bulk - 1.f) * 2.2f + L.belly * .75f, -.4f, .85f);
  const float presentation = L.fem ? clampf(-.62f + .24f * h(1), -1.f, -.25f) : clampf(.42f + .34f * h(1), .05f, .95f);
  const float footwork = clampf(-.38f * heavy + .42f * h(2), -.85f, .85f);
  const float confidence = cop ? clampf(.62f + .22f * h(3), .35f, .95f) : clampf(.10f + .58f * h(3), -.75f, .85f);
  const float energy = cop ? clampf(.32f + .24f * h(4), 0.f, .75f) : clampf(-.18f * heavy + .55f * h(4), -.75f, .75f);
  const float fluidity = clampf((L.fem ? .28f : -.05f) - .22f * heavy + .40f * h(5), -.75f, .85f);
  const float swagger = cop ? clampf(.20f + .20f * h(6), -.1f, .5f) : clampf((L.fem ? .08f : .18f) + .55f * h(6), -.65f, .90f);
  return strideResolve(presentation, footwork, confidence, energy, fluidity, swagger, heavy * .55f);
}
// Centripetal curved-running controller (MIT, jakey/stride src/running-bend.js).
struct StrideBend {
  float press = 0, shorter = 0, lateral = 0, balance = 0, tilt = 0, glance = 0;
  void reset() { *this = {}; }
  void update(float dt, float yawRate, float speed, bool active) {
    gridlock_PedBend b{press, shorter, lateral, balance, tilt, glance};
    bloodCall<grid_ped_bend>(&b, dt, yawRate, speed, active);
    *this = {b.press, b.shorter, b.lateral, b.balance, b.roll, b.gaze};
  }
  float roll() const { return tilt; }
  float gaze() const { return glance; }
};

// ---- walking, jogging, sprinting ----
struct Move {
  float phase = 0, speed = 0, dir = 0, lean = 0, acc = 0, crouch = 0, bendShort = 0, bendGaze = 0, low = 0, foot[2] = {}, lift[2] = {};
  int seed = -1;
};  // dir: way of travel relative to the facing (strafing, backing up); lean: sideways into a turn; acc: -1 braking .. 1 setting off
    // low: down on his haunches. foot: how far each foot is turned from the body when he stands, lift: off the ground
// Metres covered by one cycle of two steps. Advance phase by speed * dt * TAU / strideOf(speed) and planted feet stay where they are.
static float strideOf(float v) {
  static const float T[][2] = {{0, 1.32f}, {1.6f, 1.32f}, {2.4f, 1.72f}, {3.9f, 2.45f}, {5.5f, 3.2f}, {7.2f, 3.9f}, {9, 4.5f}};
  return v < 1.6f ? 1.32f : curve(T, 7, v);
}
static vec3 shoulderAt(const BodyIn &b, int q) { return b.pelvis + b.spine * .36f + norm(b.spine + b.up * .5f) * .085f + b.shR * (q ? b.shW : -b.shW); }
// Recorded walk, run and sprint, blended by speed. Vectors are (right, up, forward), side 1 is the right. The feet are looked up by how far each
// is through its stance or swing, so a planted foot stands still at any speed and any length of cycle.
struct Gait {
  vec3 pelvis, up, hipR, shR, spine, look, an[2], dir[2], fup[2], knee[2], hand[2], elb[2];
};
// The clip tables are contiguous, read-only views. One call samples all
// joints, including the opposite half-cycle of the left arm and foot.
static Gait sampleGait(const gridlock_PedGaitStep &step) {
  static_assert(gaits::BODY == 32 && gaits::FOOT == 16 && clips::WAYS == 7);
  static_assert(sizeof(gaits::body) == 4*32*24*sizeof(float) && sizeof(gaits::foot) == 4*32*12*sizeof(float));
  static_assert(sizeof(gaits::CONTACT) == 4*sizeof(float) && sizeof(clips::way_) == 7*32*30*sizeof(float));
  static_assert(sizeof(Gait) == sizeof(gridlock_PedGaitPose) && alignof(Gait) == alignof(gridlock_PedGaitPose));
  static_assert(sizeof(vec3) == sizeof(gridlock_DynamicsVec) && sizeof(vec3) == 3*sizeof(float));
  static_assert(offsetof(Gait, pelvis) == 0 && offsetof(Gait, up) == sizeof(vec3) && offsetof(Gait, hipR) == 2*sizeof(vec3));
  static_assert(offsetof(Gait, shR) == 3*sizeof(vec3) && offsetof(Gait, spine) == 4*sizeof(vec3) && offsetof(Gait, look) == 5*sizeof(vec3));
  static_assert(offsetof(Gait, an) == 6*sizeof(vec3) && offsetof(Gait, dir) == 8*sizeof(vec3) && offsetof(Gait, fup) == 10*sizeof(vec3));
  static_assert(offsetof(Gait, knee) == 12*sizeof(vec3) && offsetof(Gait, hand) == 14*sizeof(vec3) && offsetof(Gait, elb) == 16*sizeof(vec3));
  gridlock_PedGaitPose pose{};
  bloodCall<grid_ped_gait>(&pose, &step,
      &gaits::body[0][0][0], 4*gaits::BODY*24, &gaits::foot[0][0][0], 4*2*gaits::FOOT*12,
      gaits::CONTACT, 4, &clips::way_[0][0][0], clips::WAYS*32*30);
  return __builtin_bit_cast(Gait, pose);
}
static Gait gaitAt(float rn, float sp, float cyc, float speed, float bendScale, float low) {
  return sampleGait({cyc, rn, sp, low, speed, bendScale, 0, 0, 0, 0, 0, false, false});
}
static Gait walkGait(const Look &L, int seed, float cyc) {
  return sampleGait({cyc, 0, 0, 0, 0, 1, L.bulk, L.belly, L.topT, L.hatT, seed, L.fem, true});
}
static vec3 r3(const float *r, int k) { return {r[3 * k], r[3 * k + 1], r[3 * k + 2]}; }
// A row of take_data.h about a point on the ground. left: the other way round.
struct RecordedTake {
  const float (*rows)[takes::ROW];
  int count;
  bool cyclic = false;
  float height = 0, recorded = 0;
  bool over = false;
  size_t size() const { return (size_t)count * takes::ROW; }
};
static BodyIn takeBody(RecordedTake t, float frame, vec3 at, float yaw, bool left, const Look &L) {
  static_assert(takes::ROW == 54 && sizeof(vec3) == sizeof(gridlock_DynamicsVec));
  static_assert(sizeof(BodyIn) == sizeof(gridlock_PedTakeBody) && alignof(BodyIn) == alignof(gridlock_PedTakeBody));
#define TAKE_FIELD(a,b) static_assert(offsetof(BodyIn,a) == offsetof(gridlock_PedTakeBody,b))
#define TAKE_PAIR(a,b,pair) TAKE_FIELD(a,pair); static_assert(offsetof(BodyIn,b) == offsetof(BodyIn,a) + sizeof(vec3))
  TAKE_FIELD(pelvis,pelvis); TAKE_FIELD(up,up); TAKE_FIELD(hipR,hipR); TAKE_FIELD(spine,spine); TAKE_FIELD(shR,shR);
  TAKE_PAIR(anL,anR,ankle); TAKE_PAIR(toeL,toeR,toe); TAKE_PAIR(haL,haR,hand); TAKE_FIELD(look,look);
  TAKE_PAIR(kneeL,kneeR,knee); TAKE_PAIR(elbL,elbR,elbow); TAKE_PAIR(upL,upR,foot_up); TAKE_PAIR(pmL,pmR,palm);
  TAKE_FIELD(shW,width); TAKE_FIELD(girth,girth);
#undef TAKE_PAIR
#undef TAKE_FIELD
  const gridlock_PedTakeStep step{{at.x,at.y,at.z},yaw,frame,t.height,t.recorded,left,L.fem,t.cyclic,t.over};
  gridlock_PedTakeBody body{};
  bloodCall<grid_ped_take>(&body, &step, &t.rows[0][0], t.size());
  return __builtin_bit_cast(BodyIn,body);
}
// Standing on the spot: his feet stay where they are while he turns, and step after him one at a time, the outer one first (after Stride's turn).
struct Footing : gridlock_PedFootTurn {
  Footing() : gridlock_PedFootTurn{{}, 0, 1, -1} {}
  void update(float body, float speed, float dt) {
    bloodCall<grid_ped_foot_turn>(this, body, speed, dt);
  }
  void to(Move &m, float body) const {
    const auto pose = bloodCall<grid_ped_foot_pose>(this, body);
    memcpy(m.foot, pose.foot, sizeof m.foot);
    memcpy(m.lift, pose.lift, sizeof m.lift);
  }
};
static gridlock_PedMotionStyle motionStyle(const StrideStyle &s) {
  return {s.weight, s.stance, s.bounce, s.sway, s.twist, s.posture, s.swing, s.elbow, s.carriage, s.expression};
}
static gridlock_PedActor motionActor(vec3 p, float yaw, float tm, float st, int seed, const Look &l) {
  return {{p.x,p.y,p.z}, yaw, tm, st, l.bulk, l.belly, seed, l.topT, l.bag, l.hold, l.fem};
}
static BodyIn moveBody(vec3 p, float yaw, const Move &m, const Look &L, float tm) {
  const auto style = motionStyle(m.seed >= 0 ? strideStyleFor(L, m.seed) : StrideStyle{});
  const bool back = fabsf(m.dir) > 1.95f;
  const float dir = back ? wrapPi(m.dir + PI) : m.dir;
  const float v = m.speed, st = smooth(.05f, .8f, v), rn = smooth(2.1f, 3.6f, v), sp = smooth(4.4f, 7.f, v);
  const float bendScale = 1.f - clampf(m.bendShort, 0.f, .22f), low = m.low * (1 - rn);
  const float c0 = m.phase / TAU, cycle = c0 - floorf(c0);
  const auto gait = __builtin_bit_cast(gridlock_PedGaitPose, gaitAt(rn, sp, back ? 1-cycle : cycle, v, bendScale, low));
  const auto actor = motionActor(p, yaw, tm, st, m.seed, L);
  const gridlock_PedTravel travel{dir, rn, low, m.crouch, m.lean, m.acc, m.bendShort, m.bendGaze,
                               {m.foot[0],m.foot[1]}, {m.lift[0],m.lift[1]}};
  auto pose = __builtin_bit_cast(gridlock_PedTakeBody, BodyIn{});
  bloodCall<grid_ped_move>(&pose, &actor, &travel, &style, &gait);
  BodyIn b = __builtin_bit_cast(BodyIn, pose);
  if (const float w = (1 - st) * sat(low * 6); w > 0) {  // down on the spot: the recorded way down
    const BodyIn d = takeBody({takes::down_, 21}, low * 20, p, yaw, false, L);
    for (auto f : {&BodyIn::pelvis, &BodyIn::up, &BodyIn::hipR, &BodyIn::spine, &BodyIn::shR, &BodyIn::anL, &BodyIn::anR, &BodyIn::toeL, &BodyIn::toeR, &BodyIn::haL,
                   &BodyIn::haR, &BodyIn::look, &BodyIn::kneeL, &BodyIn::kneeR, &BodyIn::elbL, &BodyIn::elbR})
      b.*f = lerp(b.*f, d.*f, w);
  }
  return b;
}
static Skel sized(Skel k, vec3 p, float s) {
  if (s != 1)
    for (auto &q : k.j) q = p + (q - p) * s;
  return k;
}  // a taller or shorter person, feet on the same spot

// Each foot on the ground that is under it: one on the kerb and one on the road, or both on a slope. y: the height the pose was made for. The hips follow the
// lower foot and the other knee bends.
static_assert(J_N == 23 && J_HIPL == 11 && J_KNL == 12 && J_ANL == 13 && J_HIPR == 14 && J_KNR == 15 && J_ANR == 16);
static_assert(J_TOEL == 17 && J_TOER == 18 && J_SOL == 19 && J_SOR == 20);
static_assert(sizeof(Skel) == sizeof(gridlock_PedSkeleton) && alignof(Skel) == alignof(gridlock_PedSkeleton));
static_assert(offsetof(Skel, j) == offsetof(gridlock_PedSkeleton, j) && sizeof(vec3) == sizeof(gridlock_DynamicsVec));
static void footing(Skel &k, float y, vec3 f) {
  static const int SO[2] = {J_SOL, J_SOR};
  float d[2];
  for (int q = 0; q < 2; q++) {
    const vec3 s = k.j[SO[q]];
    auto at = [&](float u) { return clampf(W.ground(s.x + f.x * u, s.z + f.z * u, y + .30f).y - y, -.24f, .24f); };
    // Planted feet lock to exact ground; swinging feet use Stride stair/riser look-ahead so toes clear kerbs & steps.
    d[q] = s.y < y + .02f ? at(0) : std::max((at(-.13f) + at(0) + at(.13f)) / 3, at(.14f) * .85f);
  }
  if (std::max(fabsf(d[0]), fabsf(d[1])) < .012f) return;
  // World probes and the fast exit for flat ground stay on this side.
  auto pose = __builtin_bit_cast(gridlock_PedSkeleton, k);
  const gridlock_DynamicsVec front{f.x,f.y,f.z};
  bloodCall<grid_ped_footing>(&pose, &front, d[0], d[1]);
  k = __builtin_bit_cast(Skel, pose);
}
// ---- pedestrians ----
// Pose from a walk phase. react throws the hands up (0..1), cheer celebrates, sit folds the legs.
// Dragging a leg, as recorded: the right one, or the left with left. phase as in walkSkel.
static Skel hurtSkel(vec3 p, float yaw, float phase, bool left, const Look &L) {
  const BodyIn b = takeBody({clips::hurt_, clips::hurtN, true}, phase, p, yaw, left, L);
  return sized(solveBody(b), p, L.scale);
}
static Skel walkSkel(vec3 p, float yaw, float phase, float speed, float react, float cheer, bool sit, const Look &L, int seed) {
  if (speed > 2.1f && !sit) {
    Move m;
    m.phase = phase;
    m.speed = speed;
    m.seed = seed;
    return sized(solveBody(moveBody(p, yaw, m, L, gTime + seed)), p, L.scale);
  }  // running people: see strideOf for the phase
  const auto style = motionStyle(strideStyleFor(L, seed));
  const float st = sit ? 0 : smooth(.05f, .7f, speed);
  const float c0 = phase / TAU, cycle = c0 - floorf(c0);
  const auto gait = __builtin_bit_cast(gridlock_PedGaitPose, walkGait(L, seed, cycle));
  const auto actor = motionActor(p, yaw, gTime + seed * 1.7f, st, seed, L);
  float ground = 0;
  if (sit) {
    const vec3 F = yawDir(yaw);
    const Ground g = W.ground(p.x + F.x * .5f, p.z + F.z * .5f, p.y - .05f);
    ground = std::max(g.y, p.y - .52f) - p.y;
  }
  const gridlock_PedStroll walk{cosf(TAU * cycle), react, cheer, ground, sit};
  auto pose = __builtin_bit_cast(gridlock_PedTakeBody, BodyIn{});
  bloodCall<grid_ped_walk>(&pose, &actor, &walk, &style, &gait);
  return sized(solveBody(__builtin_bit_cast(BodyIn, pose)), p, L.scale);
}
// Wardrobe: a character type first, then colours and extras that suit it.
enum Role { RL_ANY, RL_COP, RL_WORKER, RL_TOURIST, RL_COOK, RL_NURSE, RL_DOORMAN, RL_COURIER, RL_CLERK, RL_N };
// Check the complete value representation before bit-casting. No aliasing
// between C++ objects and Blood pointers, and no per-field conversion.
static_assert(std::is_standard_layout_v<Look> && std::is_standard_layout_v<gridlock_PedLook>);
static_assert(sizeof(Look) == sizeof(gridlock_PedLook) && alignof(Look) == alignof(gridlock_PedLook));
static_assert(sizeof(vec3) == sizeof(gridlock_DynamicsVec) && alignof(vec3) == alignof(gridlock_DynamicsVec));
#define LOOK_FIELD(A,B,F,T) static_assert(__builtin_offsetof(A,F) == __builtin_offsetof(B,F) && std::is_same_v<decltype(A::F),T> && std::is_same_v<decltype(B::F),T>)
LOOK_FIELD(vec3,gridlock_DynamicsVec,x,float);
LOOK_FIELD(vec3,gridlock_DynamicsVec,y,float);
LOOK_FIELD(vec3,gridlock_DynamicsVec,z,float);
#define LOOK_RGB(F) static_assert(__builtin_offsetof(Look,F) == __builtin_offsetof(gridlock_PedLook,F) && std::is_same_v<decltype(Look::F),vec3> && std::is_same_v<decltype(gridlock_PedLook::F),gridlock_DynamicsVec>)
LOOK_RGB(skin); LOOK_RGB(top); LOOK_RGB(pants); LOOK_RGB(shoe); LOOK_RGB(hair);
LOOK_RGB(hat); LOOK_RGB(bagC); LOOK_RGB(top2); LOOK_RGB(sole); LOOK_RGB(trim);
#undef LOOK_RGB
#define LOOK_VALUE(F,T) LOOK_FIELD(Look,gridlock_PedLook,F,T)
LOOK_VALUE(hatT,int); LOOK_VALUE(topT,int); LOOK_VALUE(hairT,int); LOOK_VALUE(bag,int);
LOOK_VALUE(baggy,float); LOOK_VALUE(scale,float); LOOK_VALUE(bulk,float); LOOK_VALUE(belly,float);
LOOK_VALUE(shoeT,int); LOOK_VALUE(beard,int); LOOK_VALUE(hold,int); LOOK_VALUE(wear,int);
LOOK_VALUE(body,int); LOOK_VALUE(suit,int); LOOK_VALUE(cut,int);
LOOK_VALUE(longS,bool); LOOK_VALUE(fem,bool); LOOK_VALUE(skirt,bool); LOOK_VALUE(stripes,bool);
LOOK_VALUE(open,bool); LOOK_VALUE(glasses,bool); LOOK_VALUE(phones,bool); LOOK_VALUE(capBack,bool); LOOK_VALUE(hero,bool);
#undef LOOK_VALUE
#undef LOOK_FIELD
static_assert(RL_ANY == 0 && RL_COP == 1 && RL_WORKER == 2 && RL_TOURIST == 3 && RL_COOK == 4 &&
              RL_NURSE == 5 && RL_DOORMAN == 6 && RL_COURIER == 7 && RL_CLERK == 8 && RL_N == 9);
static_assert(WR_BELT == 1 && WR_BADGE == 2 && WR_VEST == 4 && WR_APRON == 8 && WR_CAMERA == 16 &&
              WR_SHORTS == 64 && WR_BRASS == 128 && WR_POUCH == 256 && WR_PATCH == 512 && WR_TIE == 1024);

static Look dressLook(int role, Rng &r, float streetDraw) {
  auto l = __builtin_bit_cast(gridlock_PedLook, Look{});
  gridlock_Rng state{r.s};
  bloodCall<grid_ped_citizen>(&state, &l, role, streetDraw);
  r.s = state.s;
  return __builtin_bit_cast(Look, l);
}
static Look roleLook(int role, Rng &r) {
  return dressLook(role, r, -1.f);
}
constexpr int TOWNSFOLK = 10;
static Look townLook(int k) {
  auto l = __builtin_bit_cast(gridlock_PedLook, Look{});
  bloodCall<grid_ped_town>(&l, k);
  return __builtin_bit_cast(Look, l);
}
static Look randomLook(Rng &r) {
  auto l = __builtin_bit_cast(gridlock_PedLook, Look{});
  gridlock_Rng state{r.s};
  bloodCall<grid_ped_random>(&state, &l);
  r.s = state.s;
  return __builtin_bit_cast(Look, l);
}
static Look citizenLook(Rng &r) {
  return dressLook(RL_ANY, r, -1.f);
}
static Look skaterLook() {
  auto l = __builtin_bit_cast(gridlock_PedLook, Look{});
  bloodCall<grid_ped_skater>(&l);
  return __builtin_bit_cast(Look, l);
}
// ---- keyframed poses -----------------------------------------------------------
// A clip is a table of keys. The body is described in its own frame: x forward, y up, z outwards on either side; metres and radians.
enum KeyP {
  KP_T,
  KP_X,
  KP_Y,
  KP_TILT,
  KP_BEND,
  KP_SIDE,
  KP_HTW,
  KP_STW,
  KP_LX,
  KP_LY,
  KP_LZ,
  KP_LP,
  KP_RX,
  KP_RY,
  KP_RZ,
  KP_RP,
  KP_AX,
  KP_AY,
  KP_AZ,
  KP_BX,
  KP_BY,
  KP_BZ,
  KP_LOOK,
  KP_N
};
struct PoseKey {
  float v[KP_N];
};  // time; pelvis forward and height, lean of the whole body, extra bend of the back, lean to the right, twist of hips and shoulders (right side forward);
    // left foot x, sole y, z, toe-up pitch; right foot; left hand from its shoulder along the torso; right hand; gaze
struct Clip {
  const PoseKey *k;
  int n;
  float len() const { return k[n - 1].v[0]; }
};
static const PoseKey CK_JAB[] = {
    {{0, 0, .87f, .05f, .10f, 0, .15f, .25f, .16f, 0, .10f, 0, -.18f, 0, .13f, -.2f, .24f, -.06f, -.05f, .17f, -.09f, -.07f, -.02f}},
    {{.09f, .06f, .86f, .08f, .10f, 0, -.05f, -.55f, .22f, 0, .10f, 0, -.18f, 0, .13f, -.35f, .53f, .03f, -.10f, .16f, -.06f, -.08f, 0}},
    {{.15f, .06f, .86f, .08f, .10f, 0, -.05f, -.50f, .22f, 0, .10f, 0, -.18f, 0, .13f, -.35f, .51f, .02f, -.10f, .16f, -.06f, -.08f, 0}},
    {{.32f, .02f, .87f, .05f, .10f, 0, .10f, .20f, .18f, 0, .10f, 0, -.18f, 0, .13f, -.2f, .24f, -.06f, -.05f, .17f, -.09f, -.07f, -.02f}}};
static const PoseKey CK_CROSS[] = {
    {{0, .02f, .87f, .05f, .10f, 0, .10f, .20f, .18f, 0, .10f, 0, -.18f, 0, .13f, -.2f, .24f, -.06f, -.05f, .17f, -.09f, -.07f, -.02f}},
    {{.05f, .02f, .86f, .04f, .08f, 0, -.15f, -.15f, .20f, 0, .10f, 0, -.18f, 0, .13f, -.2f, .22f, -.05f, -.05f, .05f, -.12f, .02f, -.02f}},
    {{.13f, .12f, .85f, .12f, .14f, 0, .55f, .80f, .24f, 0, .10f, 0, -.14f, 0, .12f, -.75f, .18f, -.08f, -.06f, .54f, .04f, -.16f, 0}},
    {{.19f, .12f, .85f, .12f, .14f, 0, .55f, .74f, .24f, 0, .10f, 0, -.14f, 0, .12f, -.75f, .18f, -.08f, -.06f, .52f, .03f, -.16f, 0}},
    {{.38f, .04f, .87f, .05f, .10f, 0, .10f, .20f, .18f, 0, .10f, 0, -.18f, 0, .13f, -.2f, .24f, -.06f, -.05f, .17f, -.09f, -.07f, -.02f}}};
static const PoseKey CK_HOOK[] = {
    {{0, .04f, .87f, .05f, .10f, 0, .10f, .20f, .18f, 0, .10f, 0, -.18f, 0, .13f, -.2f, .24f, -.06f, -.05f, .17f, -.09f, -.07f, -.02f}},
    {{.10f, .04f, .80f, .10f, .20f, .10f, -.30f, -.45f, .20f, 0, .11f, 0, -.18f, 0, .13f, -.3f, .20f, -.05f, -.03f, .02f, -.22f, .16f, -.05f}},
    {{.20f, .16f, .90f, .02f, .02f, -.05f, .60f, .85f, .26f, 0, .10f, 0, -.10f, 0, .11f, -.85f, .12f, -.15f, .02f, .40f, .14f, -.20f, .10f}},
    {{.28f, .16f, .90f, .02f, .02f, -.05f, .60f, .90f, .26f, 0, .10f, 0, -.10f, 0, .11f, -.85f, .12f, -.15f, .02f, .34f, .24f, -.24f, .10f}},
    {{.55f, .06f, .88f, .03f, .08f, 0, .10f, .15f, .14f, 0, .10f, 0, -.12f, 0, .12f, -.1f, .18f, -.16f, -.02f, .14f, -.18f, -.03f, -.02f}}};
static const PoseKey CK_KICK[] = {
    {{0, 0, .88f, .03f, .08f, 0, 0, 0, .10f, 0, .09f, 0, -.16f, 0, .12f, -.3f, .20f, -.12f, 0, .16f, -.14f, 0, -.02f}},
    {{.13f, .05f, .88f, -.08f, .18f, -.05f, .30f, -.10f, .06f, 0, .06f, 0, .26f, .42f, .08f, -.35f, .24f, -.05f, .06f, .06f, -.18f, .14f, 0}},
    {{.21f, .14f, .91f, -.46f, .14f, -.12f, .70f, -.35f, .04f, 0, .05f, 0, .93f, 1.00f, .02f, .75f, .28f, -.02f, .14f, -.05f, -.25f, .22f, .02f}},
    {{.27f, .14f, .91f, -.42f, .14f, -.12f, .65f, -.30f, .04f, 0, .05f, 0, .90f, .95f, .02f, .70f, .28f, -.02f, .14f, -.05f, -.25f, .22f, .02f}},
    {{.40f, .04f, .88f, -.02f, .12f, 0, .15f, 0, .04f, 0, .08f, 0, .26f, .22f, .10f, 0, .18f, -.20f, .06f, .10f, -.28f, .08f, -.02f}},
    {{.56f, 0, .90f, .01f, .06f, 0, 0, 0, .05f, 0, .10f, 0, .05f, 0, .11f, 0, .10f, -.40f, .06f, .10f, -.40f, .06f, -.03f}}};
static const PoseKey CK_BAT[] = {
    {{0, 0, .87f, .04f, .08f, 0, .05f, -.35f, .16f, 0, .12f, 0, -.16f, 0, .14f, -.1f, .30f, -.05f, -.24f, .10f, .04f, .02f, -.02f}},
    {{.14f, -.04f, .85f, 0, .06f, .05f, -.35f, -1.0f, .20f, 0, .13f, 0, -.18f, 0, .15f, -.1f, .26f, .06f, -.34f, .0f, .12f, .12f, -.02f}},
    {{.25f, .12f, .86f, .10f, .16f, 0, .45f, .55f, .30f, 0, .13f, 0, -.16f, 0, .14f, -.75f, .42f, -.10f, .02f, .50f, -.08f, -.22f, -.05f}},
    {{.33f, .12f, .86f, .10f, .18f, -.05f, .60f, 1.05f, .30f, 0, .13f, 0, -.16f, 0, .14f, -.85f, .20f, -.06f, .24f, .34f, .0f, -.40f, -.05f}},
    {{.62f, .02f, .89f, .03f, .07f, 0, .05f, .0f, .12f, 0, .11f, 0, -.10f, 0, .12f, 0, .14f, -.34f, .03f, .12f, -.40f, .06f, -.03f}}};
static const PoseKey CK_LAND[] = {
    {{0, 0, .80f, .10f, .28f, 0, 0, 0, .10f, 0, .13f, 0, -.06f, 0, .13f, -.1f, .22f, -.12f, .24f, .22f, -.12f, .24f, -.20f}},
    {{.09f, -.02f, .58f, .22f, .55f, 0, 0, .05f, .10f, 0, .14f, 0, -.08f, 0, .14f, -.35f, .24f, -.34f, .22f, .26f, -.36f, .20f, -.30f}},
    {{.40f, 0, .90f, .02f, .08f, 0, 0, 0, .05f, 0, .11f, 0, -.04f, 0, .11f, 0, .10f, -.47f, .08f, .10f, -.47f, .08f, -.05f}}};
static const PoseKey CK_ROLL[] = {
    {{0, 0, .70f, .35f, .55f, 0, 0, 0, .10f, 0, .12f, 0, -.10f, 0, .12f, -.3f, .38f, -.10f, .02f, .38f, -.10f, .02f, -.5f}},
    {{.14f, .10f, .42f, 1.35f, .95f, .10f, 0, .2f, -.22f, .02f, .11f, -.9f, -.30f, .06f, .12f, -1.1f, .34f, .16f, .04f, .30f, .10f, .0f, -1.0f}},
    {{.29f, .18f, .31f, 2.95f, .95f, .10f, 0, .2f, -.02f, .68f, .10f, -2.3f, .06f, .72f, .12f, -2.5f, .28f, -.15f, -.02f, .26f, -.16f, -.02f, -2.4f}},
    {{.43f, .10f, .17f, 4.45f, .80f, 0, 0, 0, .42f, .46f, .10f, -4.6f, .36f, .40f, .12f, -4.8f, .30f, -.22f, 0, .28f, -.22f, 0, -4.4f}},
    {{.56f, -.02f, .36f, 5.60f, .70f, 0, 0, 0, .20f, .02f, .11f, -6.1f, .08f, 0, .12f, -6.28f, .30f, -.18f, .06f, .28f, -.2f, .05f, -5.9f}},
    {{.80f, 0, .90f, 6.283f, .10f, 0, 0, 0, .05f, 0, .11f, -6.283f, -.04f, 0, .11f, -6.283f, .10f, -.45f, .08f, .10f, -.45f, .08f, -6.33f}}};
static const PoseKey CK_UPBACK[] = {
    {{0, -.42f, .13f, -1.50f, .02f, 0, 0, 0, .40f, .05f, .12f, 1.30f, .38f, .06f, .14f, 1.25f, .05f, -.42f, .20f, .05f, -.42f, .20f, 1.3f}},
    {{.32f, -.40f, .13f, -1.05f, .30f, 0, 0, .15f, .26f, .0f, .13f, .45f, .36f, .02f, .15f, .8f, -.12f, -.36f, .24f, .10f, -.36f, .20f, .7f}},
    {{.60f, -.34f, .17f, -.38f, .45f, -.12f, 0, -.25f, .04f, 0, .14f, .05f, .20f, 0, .16f, .15f, -.16f, -.42f, .22f, .30f, -.26f, .10f, .2f}},
    {{.88f, -.15f, .42f, .25f, .50f, -.08f, 0, -.15f, .04f, 0, .13f, 0, -.06f, 0, .14f, -.45f, -.02f, -.48f, .18f, .30f, -.34f, .06f, 0}},
    {{1.12f, -.02f, .74f, .18f, .28f, 0, 0, 0, .05f, 0, .11f, 0, -.05f, 0, .12f, -.1f, .16f, -.44f, .10f, .20f, -.42f, .08f, -.05f}},
    {{1.36f, 0, .950f, 0, .05f, 0, 0, 0, .04f, 0, .10f, 0, -.03f, 0, .11f, 0, .06f, -.50f, .06f, .06f, -.50f, .06f, -.05f}}};
static const PoseKey CK_UPFRONT[] = {
    {{0, .02f, .12f, 1.50f, -.02f, 0, 0, 0, -.82f, .09f, .10f, -2.5f, -.80f, .09f, .13f, -2.5f, .16f, .14f, .14f, .16f, .14f, .14f, -.2f}},
    {{.30f, -.02f, .20f, 1.28f, -.22f, 0, 0, 0, -.72f, .03f, .10f, -1.7f, -.62f, .02f, .15f, -1.6f, .34f, .02f, .10f, .34f, .02f, .10f, .1f}},
    {{.58f, -.12f, .42f, .95f, -.02f, 0, 0, .10f, -.48f, 0, .11f, -1.2f, .02f, .06f, .15f, -.2f, .42f, -.22f, .06f, .40f, -.26f, .08f, .1f}},
    {{.84f, -.04f, .56f, .45f, .28f, 0, 0, .10f, -.34f, 0, .11f, -.95f, .16f, 0, .13f, 0, .30f, -.38f, .08f, .26f, -.36f, .04f, 0}},
    {{1.10f, .02f, .80f, .15f, .18f, 0, 0, 0, -.14f, 0, .11f, -.4f, .08f, 0, .12f, 0, .14f, -.46f, .08f, .16f, -.44f, .06f, -.05f}},
    {{1.36f, 0, .950f, 0, .05f, 0, 0, 0, .04f, 0, .10f, 0, -.03f, 0, .11f, 0, .06f, -.50f, .06f, .06f, -.50f, .06f, -.05f}}};
// Climbing: the root is carried up the wall by the caller; 0..1 is progress, hands are pinned to the edge until about .8.
static const PoseKey CK_CLIMB[] = {
    {{0, -.02f, .90f, .02f, .02f, 0, 0, 0, .10f, 0, .10f, 0, -.05f, 0, .11f, -.4f, .22f, .44f, .02f, .22f, .44f, .02f, .5f}},
    {{.22f, -.10f, .96f, -.05f, -.02f, 0, 0, .1f, .20f, .20f, .10f, .55f, -.02f, .02f, .11f, -.8f, .20f, .50f, .04f, .20f, .50f, .04f, .6f}},
    {{.48f, -.06f, .94f, .10f, .05f, .03f, .1f, -.1f, .06f, .12f, .10f, -.5f, .24f, .46f, .10f, .35f, .30f, .10f, .08f, .30f, .10f, .08f, .3f}},
    {{.70f, .04f, .86f, .50f, .28f, 0, 0, 0, .02f, .24f, .10f, -.9f, .28f, .42f, .14f, .1f, .28f, -.30f, .10f, .28f, -.30f, .10f, -.2f}},
    {{.86f, .02f, .60f, .42f, .40f, 0, 0, .1f, -.22f, .10f, .11f, -.9f, .14f, .02f, .13f, 0, .26f, -.40f, .10f, .26f, -.40f, .10f, -.1f}},
    {{1, 0, .90f, .03f, .08f, 0, 0, 0, -.05f, 0, .10f, -.1f, .06f, 0, .11f, 0, .10f, -.47f, .07f, .10f, -.47f, .07f, -.05f}}};
// Over a low wall or a fence: the left hand takes the weight while the legs swing across.
static const PoseKey CK_VAULT[] = {
    {{0, 0, .86f, .14f, .14f, 0, .1f, -.2f, .20f, .05f, .09f, -.1f, -.30f, .05f, .10f, -.9f, .36f, -.20f, .06f, .05f, -.36f, .16f, -.15f}},
    {{.30f, .02f, .98f, .28f, .22f, -.20f, .3f, -.3f, .0f, .38f, .02f, -.9f, .12f, .60f, .26f, -.5f, .16f, -.44f, .06f, .10f, -.12f, .34f, -.15f}},
    {{.62f, .04f, 1.02f, .10f, .28f, -.22f, .35f, -.4f, .34f, .60f, .02f, -.1f, .42f, .66f, .26f, .1f, -.16f, -.44f, .10f, .24f, .0f, .34f, -.15f}},
    {{1, 0, .82f, .10f, .22f, 0, 0, 0, .20f, 0, .11f, .1f, -.08f, .06f, .12f, -.3f, .12f, -.26f, .24f, .22f, -.16f, .24f, -.2f}}};
static const PoseKey CK_COWER[] = {
    {{0, -.02f, .60f, .16f, .62f, 0, 0, .05f, .10f, 0, .12f, 0, -.14f, 0, .12f, -.45f, .16f, .24f, -.06f, .14f, .28f, -.06f, -.7f}},
    {{1, -.06f, .36f, .22f, .86f, 0, 0, 0, .08f, 0, .12f, 0, -.16f, 0, .13f, -.8f, .06f, .20f, -.11f, .04f, .22f, -.11f, -1.0f}}};
static const PoseKey CK_HANDSUP[] = {{{0, 0, .947f, 0, .03f, 0, 0, 0, .03f, 0, .12f, 0, -.02f, 0, .12f, 0, .10f, .40f, .14f, .10f, .40f, .14f, 0}},
                                     {{1, 0, .932f, .02f, .02f, 0, 0, .04f, .03f, 0, .12f, 0, -.02f, 0, .12f, 0, .07f, .43f, .10f, .07f, .43f, .10f, -.05f}}};
static const PoseKey CK_FALLEN[] = {
    {{0, 0, .12f, -1.48f, .03f, 0, 0, .1f, .62f, .16f, .14f, .4f, .82f, .05f, .16f, 1.2f, .10f, -.38f, .24f, .20f, -.20f, .30f, 1.2f}},
    {{1, 0, .12f, -1.30f, .12f, .05f, 0, -.1f, .60f, .18f, .12f, .4f, .78f, .06f, .18f, 1.2f, .12f, -.30f, .20f, .24f, -.12f, .18f, 1.0f}}};
// What he does while nobody touches the controls.
static const PoseKey CK_STRETCH[] = {
    {{0, 0, .950f, 0, .05f, 0, 0, 0, .04f, 0, .10f, 0, -.03f, 0, .11f, 0, .06f, -.50f, .06f, .06f, -.50f, .06f, -.05f}},
    {{.8f, 0, .954f, -.04f, -.02f, 0, 0, 0, .04f, 0, .10f, 0, -.03f, 0, .11f, 0, .12f, .30f, .10f, .12f, .30f, .10f, .15f}},
    {{1.5f, 0, .967f, -.07f, -.08f, .06f, 0, 0, .04f, 0, .10f, 0, -.03f, 0, .11f, 0, .02f, .52f, -.06f, .02f, .52f, -.06f, .45f}},
    {{2.2f, 0, .962f, -.06f, -.08f, -.07f, 0, 0, .04f, 0, .10f, 0, -.03f, 0, .11f, 0, .0f, .52f, -.06f, .02f, .52f, -.06f, .40f}},
    {{3.2f, 0, .950f, 0, .05f, 0, 0, 0, .04f, 0, .10f, 0, -.03f, 0, .11f, 0, .06f, -.50f, .06f, .06f, -.50f, .06f, -.05f}}};
static const PoseKey CK_WATCH[] = {
    {{0, 0, .950f, 0, .05f, 0, 0, 0, .04f, 0, .10f, 0, -.03f, 0, .11f, 0, .06f, -.50f, .06f, .06f, -.50f, .06f, -.05f}},
    {{.5f, 0, .947f, 0, .10f, .02f, 0, .05f, .04f, 0, .10f, 0, -.03f, 0, .11f, 0, .28f, -.16f, -.14f, .06f, -.50f, .06f, -.40f}},
    {{1.6f, 0, .947f, 0, .10f, .02f, 0, .05f, .04f, 0, .10f, 0, -.03f, 0, .11f, 0, .28f, -.15f, -.14f, .06f, -.50f, .06f, -.42f}},
    {{2.2f, 0, .950f, 0, .05f, 0, 0, 0, .04f, 0, .10f, 0, -.03f, 0, .11f, 0, .06f, -.50f, .06f, .06f, -.50f, .06f, -.05f}}};
static const PoseKey CK_SHAKE[] = {
    {{0, 0, .950f, 0, .05f, 0, 0, 0, .04f, 0, .10f, 0, -.03f, 0, .11f, 0, .06f, -.50f, .06f, .06f, -.50f, .06f, -.05f}},
    {{.5f, 0, .932f, 0, .08f, -.08f, .1f, -.1f, .04f, 0, .08f, 0, .16f, .14f, .12f, .3f, .08f, -.46f, .12f, .10f, -.44f, .10f, -.35f}},
    {{.8f, 0, .932f, 0, .08f, -.08f, -.1f, .1f, .04f, 0, .08f, 0, .02f, .12f, .16f, -.5f, .08f, -.46f, .12f, .10f, -.44f, .10f, -.35f}},
    {{1.1f, 0, .932f, 0, .08f, -.08f, .1f, -.1f, .04f, 0, .08f, 0, .16f, .14f, .12f, .3f, .08f, -.46f, .12f, .10f, -.44f, .10f, -.30f}},
    {{1.7f, 0, .950f, 0, .05f, 0, 0, 0, .04f, 0, .10f, 0, -.03f, 0, .11f, 0, .06f, -.50f, .06f, .06f, -.50f, .06f, -.05f}}};
#define CLIP(a) \
  Clip { a, (int)(sizeof(a) / sizeof(a[0])) }
static const Clip CL_JAB = CLIP(CK_JAB), CL_CROSS = CLIP(CK_CROSS), CL_HOOK = CLIP(CK_HOOK), CL_KICK = CLIP(CK_KICK), CL_BAT = CLIP(CK_BAT),
                  CL_LAND = CLIP(CK_LAND), CL_ROLL = CLIP(CK_ROLL), CL_UPBACK = CLIP(CK_UPBACK), CL_UPFRONT = CLIP(CK_UPFRONT), CL_CLIMB = CLIP(CK_CLIMB),
                  CL_VAULT = CLIP(CK_VAULT), CL_COWER = CLIP(CK_COWER), CL_HANDSUP = CLIP(CK_HANDSUP), CL_FALLEN = CLIP(CK_FALLEN),
                  CL_STRETCH = CLIP(CK_STRETCH), CL_WATCH = CLIP(CK_WATCH), CL_SHAKE = CLIP(CK_SHAKE);
#undef CLIP

// Borrow the contiguous keys from the existing clip table. Individual
// keys can still be mirrored or edited before the host requests a pose.
static_assert(KP_T == 0 && KP_X == 1 && KP_Y == 2 && KP_TILT == 3 && KP_BEND == 4 && KP_SIDE == 5 && KP_HTW == 6 && KP_STW == 7);
static_assert(KP_LX == 8 && KP_RX == 12 && KP_AX == 16 && KP_BX == 19 && KP_LOOK == 22 && KP_N == 23);
static_assert(sizeof(PoseKey) == KP_N*sizeof(float) && offsetof(PoseKey,v) == 0);
static PoseKey keyAt(const Clip &c, float t) {
  PoseKey key{};
  bloodCall<grid_ped_key>(key.v, KP_N, c.k[0].v, (size_t)c.n * KP_N, t);
  return key;
}
static PoseKey mixKey(const PoseKey &a, const PoseKey &b, float t) {
  PoseKey key{};
  bloodCall<grid_ped_mix_key>(key.v, KP_N, a.v, KP_N, b.v, KP_N, t);
  return key;
}
static BodyIn clipBody(vec3 p, float yaw, const Clip &c, float t, const Look &L, float grip) {
  const gridlock_PedClipFrame frame{{p.x,p.y,p.z},yaw,t,grip,L.fem};
  auto body = __builtin_bit_cast(gridlock_PedTakeBody, BodyIn{});
  bloodCall<grid_ped_clip>(&body, &frame, c.k[0].v, (size_t)c.n * KP_N);
  return __builtin_bit_cast(BodyIn,body);
}
static BodyIn poseBody(vec3 p, float yaw, const PoseKey &key, const Look &L, float grip = 0) {
  return clipBody(p, yaw, {&key,1}, 0, L, grip);
}
static Skel clipSkel(vec3 p, float yaw, const Clip &c, float t, const Look &L, float grip = 0) {
  return sized(solveBody(clipBody(p, yaw, c, t, L, grip)), p, L.scale);
}
// A recorded crossing, 30 frames a second: over a low wall, or up onto a ledge. Fitted to a lip h above the ground he starts from.
struct Crossing {
  bool over = false, left = false;  // left: the other way round
  float h = 1, from = 0, to = 1;    // frames
  int n() const { return over ? 35 : 41; }
  float high() const { return over ? takes::vaultHigh : takes::climbHigh; }
  RecordedTake take() const { return {over ? takes::vault_ : takes::climb_, n(), false, h, high(), over}; }
  vec3 hips(float f) const {
    const auto t = take();
    const auto v = bloodCall<grid_ped_take_hips>(&t.rows[0][0], t.size(), f, h, high(), over, left);
    return {v.x, v.y, v.z};
  }
  float frameAt(float z) const {
    const auto t = take();
    return bloodCall<grid_ped_take_frame>(&t.rows[0][0], t.size(), z);
  }
  float hold(int q, float f) const {  // how much hand q (1 the right) is on the lip
    const bool r = (q == 1) != left;
    return over ? r ? smooth(6, 10, f) * (1 - smooth(21, 25, f)) : 0 : smooth(4, 8, f) * (1 - smooth(r ? 22 : 16, r ? 26 : 20, f));
  }
};
static BodyIn crossBody(const Crossing &c, float f, vec3 lip, float yaw, const Look &L) {
  return takeBody(c.take(), f, lip, yaw, c.left, L);
}
// Puts a hand somewhere definite. w 0..1 how much; pole: where the elbow points; palm: the way the palm faces (its length sets the grip, .11 is a fist).
static void reachTo(BodyIn &b, int q, vec3 target, vec3 pole, float w, vec3 palm = {0, 0, 0}) {
  vec3 &h = q ? b.haR : b.haL, &e = q ? b.elbR : b.elbL;
  h = lerp(h, target, w);
  e = lerp(norm(e), norm(pole), w);
  if (len(palm) > .01f && w > .5f) (q ? b.pmR : b.pmL) = palm;
}
// Turns a closed hand so that what it holds sticks out of the thumb side along t.
static void gripAlong(BodyIn &b, int q, vec3 t) {
  vec3 fd = norm((q ? b.haR : b.haL) - shoulderAt(b, q));
  vec3 pm = norm(cross(t, fd));
  (q ? b.pmR : b.pmL) = pm * (q ? .112f : -.112f);
}
// The recorded-take bridge above verifies every BodyIn offset. Reuse
// that layout for a single upper-body pass, including both hands.
template<auto pose, class... Args>
static void applyAim(BodyIn &b, Args... args) {
  auto body = __builtin_bit_cast(gridlock_PedTakeBody, b);
  bloodCall<pose>(&body, args...);
  b = __builtin_bit_cast(BodyIn, body);
}
static void aimPose(BodyIn &b, vec3 d, bool smg, float w, float kick) {
  const gridlock_DynamicsVec direction{d.x,d.y,d.z};
  applyAim<grid_ped_aim>(b, &direction, smg, w, kick);
}

// How a long gun sits on its man: metres from the right hand back to the butt and forward to the left hand, and how high the hand is over the shoulder joint.
struct Stock {
  float back, fore, up;
};
static Stock stockOf(int weapon) {  // Weapon, from WP_SMG on
  static const Stock s[] = {{.24f, .21f, .05f}, {.33f, .30f, .05f}, {.33f, .34f, .05f}, {.35f, .27f, .03f}, {.04f, .20f, .13f}};
  return s[std::max(0, std::min(4, weapon - 3))];
}
static void shoulderGun(BodyIn &b, vec3 d, Stock s, float w, float kick) {
  const gridlock_DynamicsVec direction{d.x,d.y,d.z};
  applyAim<grid_ped_shoulder>(b, &direction, s.back, s.fore, s.up, w, kick);
}
// The way a long gun points while nobody is about: across the body, muzzle down to the left.
static vec3 carryDir(float yaw) {
  const vec3 f = yawDir(yaw);
  return norm(f * .52f - cross(f, vec3{0, 1, 0}) * .62f - vec3{0, .58f, 0});
}
static void carryGun(BodyIn &b, float yaw, Stock s, float sway) {
  const vec3 f = yawDir(yaw), d = carryDir(yaw);
  const gridlock_DynamicsVec front{f.x,f.y,f.z}, direction{d.x,d.y,d.z};
  applyAim<grid_ped_carry>(b, &front, &direction, s.fore, sway);
}
// Behind cover: right knee on the ground, left foot in front, hunched forward. w 0..1 from the pose he had.
static void kneel(BodyIn &b, vec3 p, float yaw, float w) {
  const vec3 f = yawDir(yaw), u{0, 1, 0}, r = cross(f, u);
  auto to = [&](vec3 &a, vec3 q) { a = lerp(a, q, w); };
  auto dir = [&](vec3 &a, vec3 q) { a = norm(lerp(a, norm(q), w)); };
  to(b.pelvis, p + u * .50f - f * .02f), dir(b.up, u + f * .16f), dir(b.hipR, r - f * .30f), dir(b.spine, u + f * .52f);
  to(b.anL, p + f * .34f - r * .13f + u * ANKLE), to(b.toeL, p + f * .48f - r * .16f + u * ANKLE), dir(b.kneeL, f - r * .22f + u * .5f), dir(b.upL, u);
  to(b.anR, p - f * .40f + r * .15f + u * .125f), to(b.toeR, p - f * .30f + r * .16f + u * .02f), dir(b.kneeR, f * .9f - u + r * .25f), dir(b.upR, u * .7f - f * .7f);
}

// ---- working with finished skeletons ---------------------------------------------
static const int8_t PARENT[J_N] = {-1,     J_PELVIS, J_CHEST,  J_NECK, J_HEAD, J_CHEST, J_SHL, J_ELL, J_CHEST, J_SHR, J_ELR, J_PELVIS,
                                   J_HIPL, J_KNL,    J_PELVIS, J_HIPR, J_KNR,  J_ANL,   J_ANR, J_ANL, J_ANR,   J_HAL, J_HAR};
// Between two poses, bone by bone, so that limbs keep their length on the way.
static Skel blendSkel(const Skel &a, const Skel &b, float t, bool even = false) {  // even: bones turn at a steady rate, also when they have to turn right round
  if (t <= 0) return a;
  if (t >= 1) return b;
  const auto first = __builtin_bit_cast(gridlock_PedSkeleton, a);
  const auto last = __builtin_bit_cast(gridlock_PedSkeleton, b);
  gridlock_PedSkeleton pose{};
  // The root sentinel (-1) is never followed. All other indices fit a byte.
  bloodCall<grid_ped_blend>(&pose, &first, &last, reinterpret_cast<const uint8_t *>(PARENT), J_N, t, even);
  return __builtin_bit_cast(Skel, pose);
}
static Skel moved(Skel k, vec3 from, float y0, vec3 to, float y1) {
  auto pose = __builtin_bit_cast(gridlock_PedSkeleton, k);
  const gridlock_DynamicsVec origin{from.x,from.y,from.z}, target{to.x,to.y,to.z};
  bloodCall<grid_ped_moved>(&pose, &origin, &target, y0-y1);
  return __builtin_bit_cast(Skel, pose);
}  // carries a pose along with a body that has moved and turned
