// ============================================================================
//  The Hotel Alderman on the corner of the avenue: a hall as deep as the house,
//  open to two streets. A car goes in at the front and out at the side; what
//  stands in its way are props like the ones on the street (world_base.h).
// ============================================================================
struct Hotel {
  static constexpr float X0 = 60, X1 = 75, Z0 = 11, Z1 = 45, Y = .18f, H = 3.95f;  // the house, its floor, its ceiling over the floor
  static constexpr float A0 = 65.2f, A1 = 70.8f, B0 = 22.2f, B1 = 27.8f, D = 3.3f;  // the way in (x) and out (z), and how high they are
  static vec3 mid() { return {67.5f, Y, 24}; }
  static vec3 lift() { return {62.6f, Y, 33.95f}; }
};
struct HotelHole {
  float a, b, y0, y1;
  bool glass;
};
// One outer wall with its openings. o: left foot as seen from the street, r: along it, n: out to the street, t: how thick.
static void hotelWall(MB &m, MB &pane, vec3 o, vec3 r, vec3 n, float L, float top, float t, const std::vector<HotelHole> &hole, bool outside, bool inside) {
  auto P = [&](float s, float y, float z) { return o + r * s + vec3{0, y, 0} - n * z; };
  const Finish stone = S(0xc8bca4, M_STONE, .55f, 0, .7f), panel = S(0xb8a684, M_PLAIN, .6f), brass = S(0xb08a48, M_METAL, .28f, 0, .9f);
  auto sheet = [&](float a, float b, float y0, float y1) {
    if (b - a < .005f || y1 - y0 < .005f) return;
    if (outside) m.st = stone, m.quad(P(a, y0, 0), P(b, y0, 0), P(b, y1, 0), P(a, y1, 0));
    if (inside) m.st = panel, m.quad(P(b, y0, t), P(a, y0, t), P(a, y1, t), P(b, y1, t));
  };
  float x = 0;
  auto bar = [&](float a, float b, float y0, float y1, float z0, float z1) {
    const vec3 p = P(a, y0, z0), q = P(b, y1, z1);
    m.bbox({std::min(p.x, q.x), p.y, std::min(p.z, q.z)}, {std::max(p.x, q.x), q.y, std::max(p.z, q.z)});
  };
  for (const HotelHole &h : hole) {
    sheet(x, h.a, 0, top), sheet(h.a, h.b, 0, h.y0), sheet(h.a, h.b, h.y1, top);
    x = h.b;
    if (!inside) continue;
    m.st = stone;
    m.quad(P(h.a, h.y0, 0), P(h.a, h.y0, t), P(h.a, h.y1, t), P(h.a, h.y1, 0));
    m.quad(P(h.b, h.y0, t), P(h.b, h.y0, 0), P(h.b, h.y1, 0), P(h.b, h.y1, t));
    m.quad(P(h.a, h.y0, 0), P(h.b, h.y0, 0), P(h.b, h.y0, t), P(h.a, h.y0, t));
    m.quad(P(h.a, h.y1, t), P(h.b, h.y1, t), P(h.b, h.y1, 0), P(h.a, h.y1, 0));
    m.st = brass;
    const float z = t * .5f;
    bar(h.a, h.a + .07f, h.y0, h.y1, z - .04f, z + .04f), bar(h.b - .07f, h.b, h.y0, h.y1, z - .04f, z + .04f), bar(h.a, h.b, h.y1 - .08f, h.y1, z - .04f, z + .04f);
    if (!h.glass) continue;
    bar(h.a, h.b, h.y0, h.y0 + .08f, z - .04f, z + .04f);
    for (float q = h.a + 1.3f; q < h.b - .5f; q += 1.3f) bar(q - .02f, q + .02f, h.y0, h.y1, z - .03f, z + .03f);
    pane.st = S(0x8c9a9c, M_PANE, .05f, 0, .16f);
    pane.quad(P(h.a, h.y0, z), P(h.b, h.y0, z), P(h.b, h.y1, z), P(h.a, h.y1, z));
  }
  sheet(x, L, 0, top);
}
static std::vector<HotelHole> hotelFront() { return {{.7f, 3.4f, .5f, 3.3f, true}, {75 - Hotel::A1, 75 - Hotel::A0, 0, Hotel::D, false}, {10.6f, 14.3f, .5f, 3.3f, true}}; }
static std::vector<HotelHole> hotelSideHoles() {  // s runs from z = 45 northwards
  return {{1, 4.6f, .5f, 3.2f, true}, {5.6f, 9.2f, .5f, 3.2f, true}, {11.8f, 16.2f, .5f, 3.2f, true}, {45 - Hotel::B1, 45 - Hotel::B0, 0, Hotel::D, false}, {24.2f, 28, .5f, 3.2f, true}, {29, 32.8f, .5f, 3.2f, true}};
}
inline void Kit::hotelSide() {  // the avenue, down to the street
  const float g = CURB + 4.3f;
  if (farView) {
    MB m = mb();
    m.st = S(0xc8bca4, M_STONE, .55f, 0, .7f);
    m.quad({75.04f, CURB, 45}, {75.04f, CURB, 11}, {75.04f, g, 11}, {75.04f, g, 45});
    return;
  }
  MB m = mb(), pane(&glass);
  hotelWall(m, pane, {75.04f, CURB, 45}, {0, 0, -1}, {1, 0, 0}, 34, 4.3f, .4f, hotelSideHoles(), true, true);
  m.st = S(0x5a1c20, M_CLOTH, .85f);  // the awning over the way out
  m.quad({75.05f, CURB + 3.75f, 28.2f}, {77, CURB + 3.35f, 28.2f}, {77, CURB + 3.35f, 21.8f}, {75.05f, CURB + 3.75f, 21.8f});
  m.quad({77, CURB + 3.35f, 28.2f}, {77, CURB + 3.05f, 28.2f}, {77, CURB + 3.05f, 21.8f}, {77, CURB + 3.35f, 21.8f});
}
inline void Kit::hotelHall() {
  using Q = Hotel;
  MB m = mb(), pane(&glass);
  RoomRec rec;
  const float y = Q::Y, top = y + Q::H, x0 = Q::X0 + .2f, x1 = Q::X1 - .36f, z0 = Q::Z0 + .4f, z1 = Q::Z1 - .3f, zp = 34;
  hotelWall(m, pane, {75, CURB, 11}, {-1, 0, 0}, {0, 0, -1}, 15, 4.3f, .4f, hotelFront(), true, true);
  // marble in two colours, and a carpet from door to door
  for (float x = x0; x < x1 - .01f; x += 1.2f)
    for (float z = Q::Z0; z < zp - .01f; z += 1.15f) {
      const bool odd = ((int)roundf((x - x0) / 1.2f) + (int)roundf((z - Q::Z0) / 1.15f)) & 1;
      const float a = std::min(x + 1.2f, x1 + .36f), b = std::min(z + 1.15f, zp);
      m.st = S(odd ? 0xd8cfba : 0x8c7a62, M_PLAIN, .09f);
      m.quad({x, y, b}, {a, y, b}, {a, y, z}, {x, y, z});
    }
  m.st = S(0x5a2a26, M_CLOTH, .95f);
  m.quad({x0, y, z1}, {x1, y, z1}, {x1, y, zp}, {x0, y, zp});
  m.st = S(0x6a1a20, M_CLOTH, .95f);
  m.quad({66.2f, y + .008f, 27}, {69.8f, y + .008f, 27}, {69.8f, y + .008f, 11.3f}, {66.2f, y + .008f, 11.3f});
  m.st = S(0xe4dccb, M_PLAIN, .8f);
  m.quad({x0, top, z0 - .4f}, {x1 + .36f, top, z0 - .4f}, {x1 + .36f, top, z1}, {x0, top, z1});
  // west and south walls, dark panelling up to the shoulder
  m.st = S(0xb8a684, M_PLAIN, .6f);
  m.quad({x0, y, z1}, {x0, y, z0 - .4f}, {x0, top, z0 - .4f}, {x0, top, z1});
  m.quad({x1, y, z1}, {x0, y, z1}, {x0, top, z1}, {x1, top, z1});
  m.rec = &rec;
  m.st = S(0x4a2e1c, M_WOOD, .4f);
  for (float z = z0; z < z1 - .5f; z += 1.3f) m.bbox({x0, y, z}, {x0 + .05f, y + 1.35f, z + 1.22f}, 0);
  m.bbox({x0, y + 1.38f, z0}, {x0 + .09f, y + 1.46f, z1}, 0);
  for (float z : {z0, zp - .3f}) m.bbox({x0, top - .16f, z}, {x1, top, z + .22f}, 8);
  // the wall between hall and restaurant, with the lifts in it
  const Finish wall = S(0xb8a684, M_PLAIN, .6f);
  m.st = wall;
  m.bbox({x0, y, zp}, {65, top, zp + .3f}, 0);
  m.bbox({65, y + 2.9f, zp}, {71.4f, top, zp + .3f}, 0);
  m.bbox({71.4f, y, zp}, {x1, top, zp + .3f}, 0);
  solidBox({Q::X0, 0, zp}, {65, top, zp + .3f}, SF_CONCRETE);
  solidBox({71.4f, 0, zp}, {Q::X1, top, zp + .3f}, SF_CONCRETE);
  solidBox({65, y + 2.9f, zp}, {71.4f, top, zp + .3f}, SF_CONCRETE);
  for (float x : {61.0f, 62.6f, 64.2f}) {
    m.st = S(0xb08a48, M_METAL, .28f, 0, .9f);
    m.bbox({x - .62f, y, zp - .05f}, {x + .62f, y + 2.3f, zp}, 32);
    m.st = S(0xa8acae, M_METAL, .2f, 0, .9f);
    for (float s : {-1.f, 1.f}) m.bbox({x + s * .26f - .245f, y + .02f, zp - .075f}, {x + s * .26f + .245f, y + 2.18f, zp - .05f}, 32);
    m.st = S(0xffa040, M_GLOW, .5f, .3f);
    m.bbox({x - .16f, y + 2.42f, zp - .05f}, {x + .16f, y + 2.56f, zp - .01f}, 32);
  }
  // columns beside the way through
  for (vec2 c : {vec2{64, 17.5f}, vec2{64, 23.5f}, vec2{64, 29.5f}, vec2{72.6f, 15}, vec2{72.6f, 31}}) {
    m.st = S(0x6a5238, M_STONE, .16f, 0, .4f);
    m.bbox({c.x - .3f, y, c.y - .3f}, {c.x + .3f, top - .3f, c.y + .3f}, 12);
    m.st = S(0xc8a860, M_METAL, .3f, 0, .9f);
    m.bbox({c.x - .36f, y, c.y - .36f}, {c.x + .36f, y + .22f, c.y + .36f}, 0);
    m.bbox({c.x - .4f, top - .32f, c.y - .4f}, {c.x + .4f, top, c.y + .4f}, 0);
    solidBox({c.x - .3f, 0, c.y - .3f}, {c.x + .3f, top, c.y + .3f}, SF_CONCRETE);
  }
  // behind the reception: pigeonholes for the keys, a clock, the name
  m.st = S(0x3a2214, M_WOOD, .45f);
  m.bbox({x0 + .05f, y + .9f, 15.2f}, {x0 + .28f, y + 2.5f, 20.8f}, 1);
  for (int i = 0; i < 5; i++)
    for (int j = 0; j < 18; j++) {
      m.rec = nullptr;
      m.st = S((i * 7 + j * 3) % 5 ? 0x14100c : 0xd8d0bc, M_PLAIN, .8f);
      m.bbox({x0 + .28f, y + .98f + i * .3f, 15.3f + j * .305f}, {x0 + .29f, y + 1.2f + i * .3f, 15.54f + j * .305f}, 1);
      m.st = S(0xd0a850, M_METAL, .25f, 0, .9f);
      if ((i + j) % 3) m.box({x0 + .3f, y + 1.06f + i * .3f, 15.42f + j * .305f}, {.008f, .04f, .02f});
    }
  m.rec = &rec;
  // pictures, the buffet and the bar at the back
  static const unsigned art[] = {0x2a4a5a, 0x7a3a20, 0x3a5a30, 0x8a6a2a};
  for (int i = 0; i < 4; i++) {
    const float z = (float[]){12.6f, 25.5f, 31, 39}[i];
    m.st = S(0xb08a48, M_METAL, .3f, 0, .8f);
    m.bbox({x0 + .05f, y + 1.65f, z - .75f}, {x0 + .1f, y + 2.75f, z + .75f}, 1);
    m.st = S(art[i], M_PLAIN, .5f);
    m.bbox({x0 + .1f, y + 1.73f, z - .67f}, {x0 + .11f, y + 2.67f, z + .67f}, 1);
  }
  m.st = S(0x4a2e1c, M_WOOD, .4f);
  m.bbox({62.5f, y, 42.9f}, {72, y + 1.02f, 43.6f}, 0);
  m.st = S(0x2c2a28, M_STONE, .12f, 0, .4f);
  m.bbox({62.4f, y + 1.02f, 42.8f}, {72.1f, y + 1.07f, 43.7f}, 0);
  solidBox({62.4f, 0, 42.8f}, {72.1f, y + 1.07f, 43.7f}, SF_WOOD);
  m.st = S(0x3a2214, M_WOOD, .45f);
  for (float q : {1.35f, 1.8f, 2.25f}) m.bbox({63, y + q, z1 - .28f}, {71.6f, y + q + .03f, z1}, 32);
  m.rec = nullptr;
  Rng g(9);
  for (float q : {1.38f, 1.83f, 2.28f})
    for (float x = 63.1f; x < 71.5f; x += g.r(.11f, .2f)) {
      static const unsigned bc[] = {0x2a5a30, 0x7a3a14, 0xc8a050, 0x8a1a1a, 0x9ab8c0};
      m.st = S(bc[g.i(5)], M_PLAIN, .06f);
      m.cyl({x, y + q, z1 - .14f}, {x, y + q + .2f, z1 - .14f}, .035f, .035f, 8);
      m.cyl({x, y + q + .2f, z1 - .14f}, {x, y + q + .29f, z1 - .14f}, .014f, .012f, 6);
    }
  // light: chandeliers over the hall, small lamps over the tables
  auto lamp = [&](vec3 p, float R, float power, bool grand) {
    m.st = S(0xb08a48, M_METAL, .28f, 0, .9f);
    m.cyl({p.x, p.y, p.z}, {p.x, top, p.z}, .015f, .015f, 6, false);
    m.cyl({p.x, p.y - .02f, p.z}, {p.x, p.y + .05f, p.z}, R, R * .9f, 24);
    m.st = S(0xffdca0, M_GLOW, .4f, .55f);
    const int n = grand ? 12 : 1;
    for (int i = 0; i < n; i++) m.ball(p + (grand ? vec3{cosf(i * TAU / n) * R, .12f, sinf(i * TAU / n) * R} : vec3{0, -.08f, 0}), grand ? vec3{.05f, .085f, .05f} : vec3{.12f, .1f, .12f}, 10, 7);
    rec.glows.push_back({p, {.35f, .05f, .35f}, rgb(0xffd8a0), power});
  };
  for (float z : {15.f, 21.f, 27.f, 32.f}) lamp({68, y + 3.05f, z}, .62f, 2.2f, true);
  for (float z : {16.f, 19.f}) lamp({61.6f, y + 2.9f, z}, .16f, .9f, false);
  for (float x : {63.f, 68.f, 72.8f})
    for (float z : {37.f, 41.f}) lamp({x, y + 2.7f, z}, .16f, .9f, false);
  // the name over the front door, in light
  {
    MB f = facade({75, CURB, 11}, {-1, 0, 0}, {0, 0, -1});
    f.st = S(0x5a1c20, M_CLOTH, .85f);
    f.quad({3.9f, 3.35f, 2.1f}, {10.1f, 3.35f, 2.1f}, {10.1f, 3.75f, .05f}, {3.9f, 3.75f, .05f});
    f.quad({3.9f, 3.02f, 2.1f}, {10.1f, 3.02f, 2.1f}, {10.1f, 3.35f, 2.1f}, {3.9f, 3.35f, 2.1f});
    f.st = S(0xffe0a0, M_GLOW, .5f, .5f);
    for (float x = 4.1f; x < 10.1f; x += .3f) f.ball({x, 3.0f, 2.1f}, {.03f, .03f, .03f}, 6, 4);
    // HOTEL, upright on the corner, a letter to a box
    static const char *const font[5] = {"101101111101101", "111101101101111", "111010010010010", "111100110100111", "100100100100111"};
    f.st = S(0x2a1214, M_METAL, .5f);
    f.bbox({.35f, 4.9f, .25f}, {.5f, 10.6f, 1.55f});
    f.st = S(0xff4a3a, M_GLOW, .5f, .7f);
    for (int k = 0; k < 5; k++)
      for (int c = 0; c < 15; c++)
        if (font[k][c] == '1') {
          const float v = 10.35f - k * 1.12f - c / 3 * .19f;
          for (int side = 0; side < 2; side++) {  // to be read from either end of the street
            const float u = .52f + (side ? c % 3 : 2 - c % 3) * .3f;
            f.bbox({side ? .31f : .5f, v - .17f, u - .02f}, {side ? .35f : .54f, v, u + .28f});
          }
        }
    lights.push_back({{74, CURB + 7.5f, 9}, rgb(0xff5040) * 5.f, 11});
  }
  // solid: floor, walls, and the house above
  solidBox({Q::X0, 0, Q::Z0}, {Q::X1, y, Q::Z1}, SF_CONCRETE);
  auto up = [&](float a, float b, float c, float d, float from) { solidBox({a, from, c}, {b, top + .05f, d}, SF_CONCRETE); };
  up(Q::X0, Q::A0, Q::Z0, Q::Z0 + .4f, 0), up(Q::A1, Q::X1, Q::Z0, Q::Z0 + .4f, 0), up(Q::A0, Q::A1, Q::Z0, Q::Z0 + .4f, y + Q::D);
  up(Q::X1 - .36f, Q::X1, Q::Z0, Q::B0, 0), up(Q::X1 - .36f, Q::X1, Q::B1, Q::Z1, 0), up(Q::X1 - .36f, Q::X1, Q::B0, Q::B1, y + Q::D);
  up(Q::X0, Q::X0 + .2f, Q::Z0, Q::Z1, 0), up(Q::X0, Q::X1, Q::Z1 - .3f, Q::Z1, 0);
  rooms.add({x0 - .02f, y - .03f, Q::Z0 + .02f}, {Q::X1 - .02f, top + .02f, z1 + .02f}, {Q::X1 - .8f, y, 12}, {Q::X1 + 1, y + 3.3f, 44}, std::move(rec));
  // everything a car can take along
  const float R_ = 0, L_ = PI, N_ = -PI / 2, S_ = PI / 2;  // the way it faces
  auto put = [&](int kind, float x, float z, float yaw) { prop(kind, {x, y, z}, yaw); };
  for (float s : {-1.f, 1.f})
    for (float q : {1.45f, 2.3f}) put(PR_HGLASS, 68 + s * q, Q::Z0 + .2f, N_), put(PR_HGLASS, Q::X1 - .16f, 25 + s * q, R_);
  for (float z : {15.9f, 18.f, 20.1f}) put(PR_HDESK, 62.4f, z, R_);
  put(PR_HPLANT, 68, 18.6f, R_);
  for (vec2 q : {vec2{65.9f, 30.6f}, vec2{69.9f, 30.6f}}) put(PR_HSOFA, q.x, q.y + 1.2f, N_), put(PR_HTABLE, q.x, q.y - .2f, R_), put(PR_HCHAIR, q.x - 1.4f, q.y - .3f, R_), put(PR_HCHAIR, q.x + 1.4f, q.y - .3f, L_);
  put(PR_HSOFA, 73.4f, 18.2f, L_), put(PR_HTABLE, 72.1f, 18.2f, S_), put(PR_HLAMP, 73.9f, 16.7f, R_), put(PR_HLAMP, 73.9f, 19.7f, R_);
  put(PR_HCART, 64.4f, 13.4f, S_), put(PR_HCART, 65.2f, 14.6f, R_ + .5f);
  for (vec2 q : {vec2{61.1f, 12.3f}, vec2{73.9f, 12.3f}, vec2{73.9f, 21.5f}, vec2{73.9f, 28.5f}, vec2{71.9f, 33.2f}, vec2{65.4f, 33.2f}, vec2{61, 26.8f}}) put(PR_HPLANT, q.x, q.y, 0);
  put(PR_HCHAIR, 61.6f, 24.6f, R_), put(PR_HCHAIR, 61.6f, 29, R_), put(PR_HLAMP, 61.2f, 25.6f, R_);
  for (float x : {63.f, 68.f, 72.6f})
    for (float z : {37.f, 40.4f}) {
      put(PR_HTABLE, x, z, R_);
      put(PR_HSEAT, x - .1f, z - .75f, S_), put(PR_HSEAT, x + .1f, z + .75f, N_);
    }
}
inline void Kit::hotelProp(int k) {  // stand on y = 0 and face +x
  MB m = mb();
  m.X = mAt({0, 0, 0}, -PI / 2);
  Rng g(k);
  auto thing = [&](int it) {
    m.st = S(0x6a3a2a, M_CLOTH, .8f);
    Ruin::draw(m, it, g);
    const vec3 h = Ruin::size(it);
    solid(SOL_BOX, {0, 0, 0}, {h.z, 0, h.x}, 0, 0, h.y * (it == Ruin::IT_SOFA || it == Ruin::IT_CHAIR ? 1.f : 2.f), h.y * (it == Ruin::IT_SOFA || it == Ruin::IT_CHAIR ? 1.f : 2.f), SF_WOOD, true);
  };
  const Finish brass = S(0xb08a48, M_METAL, .28f, 0, .9f);
  switch (k) {
    case PR_HSOFA: thing(Ruin::IT_SOFA); break;
    case PR_HCHAIR: thing(Ruin::IT_CHAIR); break;
    case PR_HTABLE: thing(Ruin::IT_TABLE); break;
    case PR_HLAMP: thing(Ruin::IT_LAMP); break;
    case PR_HSEAT:
      m.st = S(0x3a2214, M_WOOD, .45f);
      for (float a : {-1.f, 1.f}) m.box({a * .19f, .22f, .19f}, {.02f, .22f, .02f}), m.box({a * .19f, .48f, -.2f}, {.02f, .48f, .02f});
      m.box({0, .9f, -.2f}, {.19f, .05f, .015f});
      m.st = S(0x7a1c22, M_CLOTH, .9f);
      m.roundBox({0, .47f, 0}, {.215f, .04f, .215f}, .03f);
      m.roundBox({0, .7f, -.2f}, {.16f, .13f, .025f}, .02f);
      solid(SOL_BOX, {0, 0, 0}, {.2f, 0, .2f}, 0, 0, .5f, .5f, SF_WOOD, true);
      break;
    case PR_HPLANT:
      m.st = S(0x2a2624, M_STONE, .14f, 0, .4f);
      lathe(m, {0, 0, 0}, {0, 1, 0}, {{.2f, 0}, {.34f, .5f}, {.37f, .5f}, {.37f, .58f}, {.3f, .58f}, {.28f, .52f}, {0, .52f}}, 18);
      for (int f = 0; f < 11; f++) {  // fronds that bend over under their own weight
        const float a = f * 2.4f, reach = g.r(.45f, .7f), rise = g.r(.75f, 1.15f);
        const vec3 out{cosf(a), 0, sinf(a)}, side{-out.z, 0, out.x};
        auto at = [&](float t) { return vec3{0, .52f, 0} + out * (reach * t * (.35f + .65f * t)) + vec3{0, rise * (1.45f * t - .75f * t * t), 0}; };
        const vec3 green = rgb(0x3f6a2c) * g.r(.75f, 1.2f);
        m.st = S(green, M_PLAIN, .45f);
        for (int i = 0; i < 6; i++) m.cyl(at(i / 6.f), at((i + 1) / 6.f), .009f - i * .001f, .008f - i * .001f, 4, false);
        for (int i = 3; i < 17; i++) {
          const float t = i / 16.f, L = .24f * sinf(PI * (.12f + .8f * t));
          const vec3 b = at(t), fw = norm(at(t + .02f) - at(t - .02f));
          for (float s : {-1.f, 1.f}) {
            const vec3 tip = b + side * (s * L) + fw * (L * .55f) + vec3{0, -.35f * L, 0};
            m.quad(b - fw * .014f, b + fw * .014f, tip + fw * .003f, tip - fw * .003f);
          }
        }
      }
      solid(SOL_CYL, {0, 0, 0}, {.36f, 0, .36f}, 0, 0, .6f, .6f, SF_CONCRETE, true);
      break;
    case PR_HCART:
      m.st = brass;
      for (float a : {-.5f, .5f})
        for (float b : {-.28f, .28f}) m.cyl({a, .14f, b}, {a, 1.5f, b}, .018f, .018f, 8), m.ball({a, .07f, b}, {.05f, .07f, .05f}, 8, 6);
      for (float b : {-.28f, .28f}) m.cyl({-.5f, 1.5f, b}, {.5f, 1.5f, b}, .018f, .018f, 8);
      for (float a : {-.5f, .5f}) m.cyl({a, 1.5f, -.28f}, {a, 1.75f, 0}, .018f, .018f, 8), m.cyl({a, 1.5f, .28f}, {a, 1.75f, 0}, .018f, .018f, 8);
      m.st = S(0x6a1a20, M_CLOTH, .95f);
      m.box({0, .17f, 0}, {.52f, .03f, .3f});
      for (int i = 0; i < 4; i++) {
        static const unsigned c[] = {0x3a2a20, 0x1c2a3a, 0x7a4a24, 0x24302a};
        m.st = S(c[i], M_CLOTH, .7f);
        m.roundBox({(i & 1 ? .24f : -.24f), i < 2 ? .42f : .86f, 0}, {.21f, .22f, .15f + .03f * i}, .03f);
      }
      solid(SOL_BOX, {0, 0, 0}, {.3f, 0, .52f}, 0, 0, 1.1f, 1.1f, SF_METAL, true);
      break;
    case PR_HDESK:
      m.st = S(0x4a2a18, M_WOOD, .35f);
      m.box({0, .52f, 0}, {1.04f, .52f, .36f});
      for (float a : {-.69f, 0.f, .69f}) m.st = S(0x6a4226, M_WOOD, .35f), m.box({a, .55f, .37f}, {.29f, .36f, .015f});
      m.st = S(0x2c2a28, M_STONE, .1f, 0, .4f);
      m.box({0, 1.07f, .02f}, {1.06f, .03f, .42f});
      m.st = brass;
      m.box({0, .06f, .385f}, {1.04f, .06f, .01f});
      m.ball({.5f, 1.12f, .1f}, {.05f, .035f, .05f}, 12, 7);
      m.st = S(0xe8e2d0, M_PLAIN, .8f);
      m.box({-.4f, 1.105f, .1f}, {.16f, .006f, .11f});
      solid(SOL_BOX, {0, 0, 0}, {.4f, 0, 1.05f}, 0, 0, 1.1f, 1.1f, SF_WOOD, true);
      break;
    case PR_HGLASS: {
      m.st = brass;
      for (float a : {-.41f, .41f}) m.box({a, 1.6f, 0}, {.018f, 1.6f, .03f});
      for (float a : {.03f, 3.17f}) m.box({0, a, 0}, {.42f, .03f, .03f});
      m.cyl({.33f, .8f, .06f}, {.33f, 1.5f, .06f}, .016f, .016f, 8);
      MB p(&glass);
      p.X = m.X;
      p.st = S(0x8c9a9c, M_PANE, .05f, 0, .14f);
      p.quad({-.4f, .05f, 0}, {.4f, .05f, 0}, {.4f, 3.15f, 0}, {-.4f, 3.15f, 0});
      solid(SOL_BOX, {0, 0, 0}, {.04f, 0, .42f}, 0, 0, 3.2f, 3.2f, SF_METAL, true);
      break;
    }
  }
}
