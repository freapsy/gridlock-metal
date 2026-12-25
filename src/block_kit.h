// Included in Kit: streets, pavements and land of the small map, and the empty boxes its houses fill in (block.h).
void blockTown(const Rect &t, bool fine) {
  using namespace Hamlet;
  if (!t.meets(CX - HX, CX + HX, CZ - HZ, CZ + HZ)) return;
  const float Y = NJ_Y;
  MB m = mb();
  auto slab = [&](float x0, float x1, float z0, float z1, float y, Finish f) {  // cut to the tile, in pieces small enough for the light at the corners
    x0 = std::max(CX + x0, t.x0), x1 = std::min(CX + x1, t.x1), z0 = std::max(CZ + z0, t.z0), z1 = std::min(CZ + z1, t.z1);
    if (x1 - x0 < .01f || z1 - z0 < .01f) return;
    m.st = f;
    const int a = std::max(1, (int)((x1 - x0) / 6)), b = std::max(1, (int)((z1 - z0) / 6));
    for (int i = 0; i < a; i++)
      for (int j = 0; j < b; j++) {
        const float u0 = lerp(x0, x1, (float)i / a), u1 = lerp(x0, x1, (i + 1.f) / a), v0 = lerp(z0, z1, (float)j / b), v1 = lerp(z0, z1, (j + 1.f) / b);
        m.quad({u0, Y + y, v1}, {u1, Y + y, v1}, {u1, Y + y, v0}, {u0, Y + y, v0});
      }
  };
  const Finish tar = S(0x55555a, M_ASPHALT, .95f), walk = S(0xb0a99c, M_SIDEWALK, .92f), kerb = S(0x9a958c, M_STONE, .85f), paint = S(0xd8b13a, M_PAINT, .8f), white = S(0xd8d6cc, M_PAINT, .8f);
  slab(-HX, HX, -ROAD, ROAD, .02f, tar);
  slab(SIDE_X - 3.6f, SIDE_X + 3.6f, -HZ, -ROAD, .02f, tar);
  if (fine)
    for (const Rect &q : {Rect{CX - HX, CX + HX, CZ - ROAD, CZ + ROAD}, Rect{CX + SIDE_X - 3.6f, CX + SIDE_X + 3.6f, CZ - HZ, CZ - ROAD}}) {
      const float a = std::max(q.x0, t.x0), b = std::min(q.x1, t.x1), c = std::max(q.z0, t.z0), d = std::min(q.z1, t.z1);
      if (b > a && d > c) solidBox({a, Y - .3f, c}, {b, Y + .02f, d}, SF_ASPHALT);
    }
  for (float x = -HX + 2; x < HX; x += 9)
    if (fabsf(x + 1.5f - SIDE_X) > 7) slab(x, x + 3, -.07f, .07f, .028f, paint);
  for (float x = -3; x < 3; x += 1.1f) slab(SIDE_X - 9 + 0 * x, SIDE_X - 6.2f, x - .28f + .3f, x + .28f + .3f, .028f, white);
  auto pave = [&](float x0, float x1, float z0, float z1) {
    slab(x0, x1, z0, z1, .16f, walk);
    const float a = std::max(CX + x0, t.x0), b = std::min(CX + x1, t.x1), c = std::max(CZ + z0, t.z0), d = std::min(CZ + z1, t.z1);
    if (b - a < .01f || d - c < .01f) return;
    m.st = kerb;
    m.bbox({a, Y, c}, {b, Y + .158f, d}, 12);
    if (fine) solidBox({a, Y - .3f, c}, {b, Y + .16f, d}, SF_CONCRETE);
  };
  pave(-HX, SIDE_X - 3.6f, -WALK, -ROAD), pave(SIDE_X + 3.6f, HX, -WALK, -ROAD), pave(-HX, HX, ROAD, WALK);
  for (int h = 0; h < HOUSES; h++) {
    const House &q = HOUSE[h];
    const vec3 o = origin(q);
    const float W_ = q.nx * U, D = q.nz * U;
    if (!fine || !t.has(o.x + W_ * .5f, o.z + D * .5f)) continue;
    m.st = S(0x8d877c, M_STONE, .95f);
    m.bbox({o.x - .04f, Y, o.z - .04f}, {o.x + W_ + .04f, o.y - .005f, o.z + D + .04f});
    solidBox({o.x, Y - .5f, o.z}, {o.x + W_, o.y, o.z + D}, SF_WOOD);
    for (int p = 0; p < WALLS + q.n; p++)
      for (int s = 0; s < (p < WALLS ? WSLOT : FSLOT); s++) {
        const bool x = p == 0 || p == 1 || p == 4, fl = p >= WALLS;
        const vec3 c{fl || x ? W_ * .5f : p == 2 ? T * .5f : W_ - T * .5f, 0, fl || !x ? D * .5f : p == 0 ? T * .5f : p == 1 ? D - T * .5f : D * .5f};
        const int k = solid(SOL_BOX, o + c, {fl || x ? W_ * .5f : T * .5f, 0, fl || !x ? D * .5f : T * .5f}, 0, 1e6f, -1e6f, -1e6f, fl ? SF_WOOD : SF_BRICK);
        sol[k].G = -1, sol[k].F = code(h, p, s);
      }
  }
  for (int i = 0; i < 12; i++) {  // trees and lamps along the kerb, and what else stands about on a pavement
    const float x = -74 + i * 13.f, side = i & 1 ? 1.f : -1.f;
    if (side < 0 && fabsf(x - SIDE_X) < 7) continue;
    if (t.has(CX + x, CZ + side * 4.9f)) tree(CX + x, CZ + side * 4.9f, 6.5f + i % 3, 0x9a7a2c + 0x140a00 * (i % 3), 900 + i);
    if (t.has(CX + x + 6, CZ + side * 4.75f)) prop(PR_LAMP, {CX + x + 6, Y + .16f, CZ + side * 4.75f}, side > 0 ? -PI / 2 : PI / 2);
  }
  static const float POLE[] = {-70, -43, -16, 19.5f, 45, 70};
  for (int i = 0; i < 6; i++) {  // wooden poles along the south side, their lines from one to the next and over to the houses
    const vec3 p{CX + POLE[i], Y + .1f, CZ + 6.45f};
    if (!t.has(p.x, p.z)) continue;
    m.st = S(0x5a4632, M_WOOD, .9f, 0, .8f);
    m.cyl(p - vec3{0, .3f, 0}, p + vec3{0, 6.9f, 0}, .17f, .14f, 12);
    solid(SOL_CYL, p, {.17f, 0, .17f}, 0, p.y - .3f, p.y + 9, p.y + 9, SF_WOOD, true);
    if (fine) m.X = mTrans(p + vec3{0, 6.85f, 0}), dsPoleTop(m), m.X = mat4();
    else m.cyl(p + vec3{0, 6.9f, 0}, p + vec3{0, 9, 0}, .14f, .12f, 8), m.box(p + vec3{.1f, 8.7f, 0}, {.05f, .06f, 1.15f}), m.box(p + vec3{.1f, 7.85f, 0}, {.05f, .06f, 1.15f});
    static const vec3 LINE[] = {{.22f, 9.01f, -.95f}, {.22f, 9.01f, 0}, {.22f, 9.01f, .95f}, {.22f, 8.19f, -.95f}, {.22f, 8.19f, .95f}, {-.15f, 6.5f, 0}};  // from insulator to insulator, the telephone line below
    if (i < 5)
      for (const vec3 &l : LINE) wire(sag(p + l, {CX + POLE[i + 1] + l.x, p.y + l.y, p.z + l.z}, l.y > 7 ? .55f : .7f, 10), l.y > 7 ? .014f : .03f);
    for (const House &h : HOUSE) {
      const float mid = h.x + h.nx * U * .5f, top = h.n * ST * V - .22f;
      if (fabsf(mid - POLE[i]) < 13.5f) wire(sag(p + vec3{.22f, 8.19f, -.95f}, {CX + mid, BASE + top, CZ + (h.front ? h.z + h.nz * U + .03f : h.z - .03f)}, .45f, 8), .012f);
    }
  }
  static const struct { int kind; float x, z, yaw; } STAND[] = {{PR_HYDRANT, -31, -4.8f, 0}, {PR_MAILBOX, -23.5f, -4.8f, PI / 2}, {PR_NEWSBOX, -22.4f, -4.8f, PI / 2}, {PR_TRASH, 6, 4.8f, 0}, {PR_BENCH, -8, 6.3f, -PI / 2},
    {PR_BENCH, 26, -6.2f, PI / 2}, {PR_PHONE, 21.5f, -5.0f, PI / 2}, {PR_HYDRANT, 34, 4.8f, 0}, {PR_DUMPSTER, -24, 14.5f, 0}, {PR_GARBAGE, -44, -5.0f, 0}, {PR_GARBAGE, 18, 5.1f, 0}, {PR_METER, -34, -4.7f, 0}, {PR_METER, -28, -4.7f, 0}, {PR_PLANTER, 28, -6.2f, 0}, {PR_CONE, 40, 3.9f, 0}};
  for (auto &q : STAND)
    if (t.has(CX + q.x, CZ + q.z)) prop(q.kind, {CX + q.x, Y + (fabsf(q.z) > ROAD && fabsf(q.z) < WALK ? .16f : 0), CZ + q.z}, q.yaw);
  // a pond with a jetty: ankle deep, inside a low bank
  static const vec3 POND{45, 0, 36};
  const auto shore = [](float a, float k) { return vec3{cosf(a) * (11 + 1.6f * sinf(a * 3 + 1)), 0, sinf(a) * (8 + 1.1f * sinf(a * 2 + 2) + .5f * sinf(a * 5))} * k; };
  const vec3 pond = vec3{CX, Y, CZ} + POND;
  if (t.has(pond.x, pond.z)) {
    const int N = 72;
    for (int i = 0; i < N; i++) {
      const float a = i * TAU / N, b = (i + 1) * TAU / N;
      m.st = S(0x26352c, M_WATER, .05f, 0, .05f);
      uint32_t v = 0;
      for (vec3 q : {pond, pond + shore(a, 1), pond + shore(b, 1)}) {
        const uint32_t k = m.vert({q.x, Y + .10f, q.z}, {0, 1, 0}, {q.x, q.z});
        if (q.x == pond.x && q.z == pond.z) v = k;
      }
      m.tri(v, v + 2, v + 1);
      m.st = S(0x5a5038, M_ROCK, .95f);
      m.quad(pond + shore(a, .97f) + vec3{0, .08f, 0}, pond + shore(b, .97f) + vec3{0, .08f, 0}, pond + shore(b, 1.05f) + vec3{0, .19f, 0}, pond + shore(a, 1.05f) + vec3{0, .19f, 0});
      m.quad(pond + shore(a, 1.05f) + vec3{0, .19f, 0}, pond + shore(b, 1.05f) + vec3{0, .19f, 0}, pond + shore(b, 1.17f), pond + shore(a, 1.17f));
    }
  }
  if (!fine) return;
  if (t.has(pond.x, pond.z)) {
    Rng q(77);
    for (int i = 0; i < 46; i++) {
      const float a = q.r(0, TAU), s = q.r(.10f, .38f);
      m.st = S(rgb(0x8a8172) * q.r(.55f, 1.0f), M_ROCK, .95f);
      m.ball(pond + shore(a, q.r(.98f, 1.10f)) + vec3{0, .10f, 0}, {s, s * .6f, s * q.r(.7f, 1.2f)}, 12, 8);
    }
  }
  const auto thing = [&](float x, float z, float yaw, vec3 half, auto make) {  // stands on the meadow and stops who walks into it
    const vec3 p{CX + x, Y, CZ + z};
    if (!t.has(p.x, p.z)) return;
    m.X = mTrans(p) * mQuat(qaxis({0, 1, 0}, yaw)), make(), m.X = mat4();
    if (half.x > 0) solid(SOL_BOX, p, {half.x, 0, half.z}, yaw, Y - 1, Y + half.y, Y + half.y, SF_WOOD);
  };
  thing(27, 24, 2.5f, {1.5f, 1.3f, .8f}, [&] { dsTractor(m); });
  thing(-56, 21, -.4f, {1.2f, 2.2f, 1.0f}, [&] { dsGardenShed(m, 5); });
  thing(36.2f, 36, 0, {3.0f, .6f, .8f}, [&] { dsJetty(m, 5); });
  thing(-62, 42, .7f, {2.2f, .55f, .3f}, [&] { dsFallenTree(m, 5); });
  thing(62, -38, 2.1f, {2.2f, .55f, .3f}, [&] { dsFallenTree(m, 9); });
  thing(-31, -44, -.5f, {2.2f, .55f, .3f}, [&] { dsFallenTree(m, 14); });
  thing(40.4f, 38.0f, .25f, {1.6f, .5f, .55f}, [&] { dsRowBoat(m); });
  thing(33, 47, -.5f, {}, [&] { dsPicnic(m, 5); });
  thing(29.5f, 31.5f, 2.4f, {.25f, 1.6f, .9f}, [&] { dsParkSign(m); });
  thing(-49, 25, .3f, {.75f, 1.0f, .75f}, [&] { dsWell(m, 5); });
  thing(-46, 35, .5f, {.95f, 2.1f, 1.3f}, [&] { dsSwingSet(m); });
  thing(-53.2f, 23.6f, 2.5f, {.75f, .6f, .3f}, [&] { dsLawnMower(m); });
  thing(-59.4f, 24.2f, .9f, {.73f, .6f, .31f}, [&] { dsWheelbarrow(m); });
  thing(-55.8f, 26.4f, 1.3f, {.45f, .5f, .8f}, [&] { dsColdFrame(m, 3); });
  thing(-41.5f, 31, .3f, {1.4f, .72f, 1.4f}, [&] { dsTrampoline(m); });
  thing(-44.2f, 38.6f, 2.2f, {}, [&] { dsKidBike(m); });
  thing(-54, 19.4f, 2.0f, {.34f, 1, .35f}, [&] { dsToolChest(m); });
  thing(16.1f, 11.5f, 0, {.4f, .85f, .4f}, [&] { dsCondenser(m); });
  thing(-39, -18, 0, {.4f, .85f, .4f}, [&] { dsCondenser(m); });
  for (const vec2 &f : FENCE)
    if (t.has(CX + f.x, CZ + f.y)) sol[solid(SOL_BOX, {CX + f.x, Y, CZ + f.y}, {1.2f, 0, .05f}, 0, Y - .2f, Y + 1, Y + 1, SF_WOOD)].F = PORCHBOX;
  thing(-10.7f, 7.15f, -PI / 2, {.1f, 1.2f, .1f}, [&] { dsMailPost(m); });
  thing(-52.5f, -7.15f, PI / 2, {.1f, 1.2f, .1f}, [&] { dsMailPost(m); });
  thing(-3.5f, 11.5f, -1.9f, {.36f, .9f, .4f}, [&] { dsGardenChair(m); });
  thing(-1.6f, 12.2f, -2.6f, {.36f, .9f, .4f}, [&] { dsGardenChair(m); });
  thing(.9f, 11.9f, .3f, {.75f, .75f, .9f}, [&] { dsPicnicTable(m); });
  thing(-40 + 28 * U + 1.3f, 12.f, .12f, {.6f, .58f, .5f}, [&] { dsPallets(m, 3); });
  thing(3.3f, 9.6f, .2f, {.3f, .9f, .3f}, [&] { dsHoseReel(m); });
  for (const House &h : HOUSE) {  // what one stands on and bumps into on the verandah behind a house of boards
    const vec3 p{CX + h.x + (h.nx - 5) * U, Y, CZ + (h.front ? h.z : h.z + h.nz * U)};
    if (h.skin != 2 || !t.has(p.x, p.z)) continue;
    const float o = h.front ? -1.f : 1.f;
    static const float B[][5] = {{.85f, 0, .85f, 2, .16f}, {1.57f, -1.3f, .06f, .68f, 1.1f}, {1.57f, 1.3f, .06f, .68f, 1.1f}, {.85f, -1.92f, .8f, .06f, 1.1f}, {.85f, 1.92f, .8f, .06f, 1.1f}};
    for (auto &b : B) sol[solid(SOL_BOX, p + vec3{b[1], 0, o * b[0]}, {b[3], 0, b[2]}, 0, Y - .2f, Y + b[4], Y + b[4], SF_WOOD)].F = PORCHBOX;
  }
  if (const vec3 g{CX + 9.41f, Y, CZ + 17.62f}; t.has(g.x, g.z)) sol[solid(SOL_BOX, g, {1.1f, 0, .5f}, 0, Y - 1, Y + 2, Y + 2, SF_METAL)].F = GASBOX;
  static const vec3 GREEN[] = {{-60, 0, 41}, {-64, 0, 43.5f}, {-61, 0, 44.5f}, {60, 0, -37}, {64, 0, -39.5f}, {-29, 0, -43}, {-33, 0, -45.5f}, {-32, 0, -42}, {24, 0, 15}, {31, 0, 15.2f}, {43, 0, 15.1f}, {-57.6f, 0, 23}};
  for (int i = 0; i < 12; i++) thing(GREEN[i].x, GREEN[i].z, i * 1.7f, {}, [&] { dsFern(m, 20 + i); });
  static const vec3 BLOOM[] = {{30.5f, 0, 44}, {35, 0, 48.5f}, {31.5f, 0, 33.5f}, {33, 0, 29}, {28, 0, 29.5f}, {24, 0, 27}, {30, 0, 21.5f}, {38, 0, 26}, {-47, 0, 26.5f}, {-51, 0, 24}, {-53, 0, 19}, {26, 0, 12.8f}, {38, 0, 12.7f}, {57.5f, 0, 27}};
  for (int i = 0; i < 14; i++) thing(BLOOM[i].x, BLOOM[i].z, i * 2.1f, {}, [&] { dsMeadow(m, 40 + i); });
  for (int i = 0; i < 9; i++) {  // reeds along the far shore
    const float a = -.9f + i * .30f + (i > 5 ? 1.2f : 0);
    const vec3 p = POND + shore(a, .96f);
    thing(p.x, p.z, a * 2, {}, [&] {
      const size_t from = m.out->v.size();
      dsReeds(m, 60 + i);
      for (size_t k = from; k < m.out->v.size(); k++) m.out->v[k].c[0] = m.out->v[k].c[0] * .62f, m.out->v[k].c[1] = m.out->v[k].c[1] * .50f, m.out->v[k].c[2] = m.out->v[k].c[2] * .55f;  // autumn
    });
  }
  for (int i = 0; i < 9; i++)  // along the field with the tractor
    if (i != 4) thing(22 + i * 3.02f, 14 + .25f * sinf(i * 1.7f), PI / 2, {.22f, .85f, 1.5f}, [&] { dsFieldWall(m, 30 + i); });
  // meadow, rocks and hedges between the houses and the edge of the woods
  Rng r((unsigned)(t.x0 * 3 + t.z0 * 7) ^ 991u);
  for (int i = 0; i < 900; i++) {
    const float x = r.r(-HX, HX), z = r.r(-HZ, HZ), a = r.f(), e = std::min(HX - fabsf(x), HZ - fabsf(z));
    if (!t.has(CX + x, CZ + z) || fabsf(z) < WALK + 1 || (fabsf(x - SIDE_X) < 5 && z < 0)) continue;
    bool house = false;
    for (const House &q : HOUSE) house |= x > q.x - 1.2f && x < q.x + q.nx * U + 1.2f && z > q.z - 1.2f && z < q.z + q.nz * U + 1.2f;
    const float px = (x - POND.x) / 15, pz = (z - POND.z) / 11.5f;
    if (house || px * px + pz * pz < 1 || (x > 20 && x < 50 && fabsf(z - 14) < 1.6f) || len(vec2{x - 27, z - 24}) < 4 || len(vec2{x + 56, z - 21}) < 3 || len(vec2{x - 33, z - 47}) < 2 || len(vec2{x - 29.5f, z - 31.5f}) < 2 || len(vec2{x + 49, z - 25}) < 2) continue;
    const vec3 p{CX + x, Y, CZ + z};
    if (a < .10f + (e < 16 ? .25f : 0))
      thicket(m, r, p + vec3{0, .5f, 0}, {r.r(.7f, 1.5f), r.r(.5f, .9f), r.r(.7f, 1.4f)}, 18, fine);
    else if (a < .60f)
      fern(m, r, p);
    else if (a < .64f)
      grove(p.x, Y, p.z, r.r(6, 10), fall(r), i, fine);
    else if (a < .68f) {
      const float s = r.r(.25f, .8f);
      m.st = S(rgb(0x8a8172) * r.r(.7f, 1.05f), M_ROCK, .95f);
      m.ball(p + vec3{0, s * .25f, 0}, {s, s * .7f, s * r.r(.7f, 1.2f)}, 12, 8);
      if (s > .5f) solid(SOL_CYL, p, {s * .75f, 0, s * .75f}, 0, Y - 1, Y + s * .8f, Y + s * .8f, SF_CONCRETE, true);
    }
  }
}
