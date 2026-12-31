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
        // Keep road coordinates continuous across tile boundaries; the
        // short side street uses its own centreline and longitudinal axis.
        if(f.mat==M_ASPHALT || f.mat==M_PAINT){
          const bool side=z1<=CZ-ROAD;
          m.st.param=(side ? 254.f : 253.f)/255.f;
          const float origin=CX+(side ? SIDE_X : 0.f);
          m.quadUV({u0,Y+y,v1},{u1,Y+y,v1},{u1,Y+y,v0},{u0,Y+y,v0},
                   {u0-origin,v1-CZ,u1-origin,v0-CZ});
        } else m.quad({u0, Y + y, v1}, {u1, Y + y, v1}, {u1, Y + y, v0}, {u0, Y + y, v0});
      }
  };
  const Finish tar = S(0x55555a, M_ASPHALT, .95f), walk = S(0xb0a99c, M_SIDEWALK, .92f), kerb = S(0x9a958c, M_STONE, .85f), paint = S(0xd8b13a, M_PAINT, .8f), white = S(0xd8d6cc, M_PAINT, .8f);
  if(!gSmallBlock) {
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
      slab(x0, x1, z0, z1, BASE - Y, walk);
      const float a = std::max(CX + x0, t.x0), b = std::min(CX + x1, t.x1), c = std::max(CZ + z0, t.z0), d = std::min(CZ + z1, t.z1);
      if (b - a < .01f || d - c < .01f) return;
      m.st = kerb;
      m.bbox({a, Y, c}, {b, Y + .158f, d}, 12);
      if (fine) solidBox({a, Y - .3f, c}, {b, BASE, d}, SF_CONCRETE);
    };
    pavements(pave);
  }
  for (int h = 0; h < HOUSES; h++) {
    if(gSmallBlock && h!=HOUSES-1) continue;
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
  auto cottageSolids=[&] {
    for (const House &h : HOUSE) {  // what one stands on and bumps into on the verandah behind a house of boards
      if(gSmallBlock && &h!=&HOUSE[HOUSES-1]) continue;
      const vec3 p{CX + h.x + (h.nx - 5) * U, Y, CZ + (h.front ? h.z : h.z + h.nz * U)};
      if (h.skin != 2 || !t.has(p.x, p.z)) continue;
      const float o = h.front ? -1.f : 1.f;
      static const float B[][5] = {{.85f, 0, .85f, 2, .16f}, {1.57f, -1.3f, .06f, .68f, 1.1f}, {1.57f, 1.3f, .06f, .68f, 1.1f}, {.85f, -1.92f, .8f, .06f, 1.1f}, {.85f, 1.92f, .8f, .06f, 1.1f}};
      for (auto &b : B) sol[solid(SOL_BOX, p + vec3{b[1], 0, o * b[0]}, {b[3], 0, b[2]}, 0, Y - .2f, Y + b[4], Y + b[4], SF_WOOD)].F = PORCHBOX;
    }
    if (const vec3 g{CX + 9.41f, Y, CZ + 17.62f}; t.has(g.x, g.z)) sol[solid(SOL_BOX, g, {1.1f, 0, .5f}, 0, Y - 1, Y + 2, Y + 2, SF_METAL)].F = GASBOX;
  };
  if(gSmallBlock) {
    if(!fine) return;
    const vec3 o=origin(HOUSE[HOUSES-1]);
    if(t.has(o.x+5.412f,o.z+4.51f)) {
      mesh_CabinSolid boxes[15];
      const int count=bloodCall<grid_cabin_steps>(boxes,std::size(boxes));
      if(count!=int(std::size(boxes))) std::abort();
      for(const auto &b:boxes)
        solidBox(o+Hamlet::worldPoint(b.low),o+Hamlet::worldPoint(b.high),SF_WOOD);
    }
    const auto &s=Hamlet::sample;
    const vec3 p{CX+s.tree.x,Y,CZ+s.tree.z};
    if(t.has(p.x,p.z)) solid(SOL_CYL,p,{.42f,0,.42f},0,Y-2,Y+5,Y+5,SF_WOOD,true);
    auto edge=[&](float x,float z,float x1,float z1) {
      float a=std::max(CX+x,t.x0), b=std::min(CX+x1,t.x1);
      float c=std::max(CZ+z,t.z0), d=std::min(CZ+z1,t.z1);
      if(a<b && c<d) solidBox({a,Y-6,c},{b,Y+12,d},SF_CONCRETE);
    };
    edge(s.lo.x-1,s.lo.z-1,s.lo.x,s.hi.z+1);
    edge(s.hi.x,s.lo.z-1,s.hi.x+1,s.hi.z+1);
    edge(s.lo.x,s.lo.z-1,s.hi.x,s.lo.z);
    edge(s.lo.x,s.hi.z,s.hi.x,s.hi.z+1);
    return;
  }
  for (int i = 0; i < 12; i++) {  // lamps along the kerb
    const float x = -74 + i * 13.f, side = i & 1 ? 1.f : -1.f;
    if (side < 0 && fabsf(x - SIDE_X) < 7) continue;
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
  // Blood emits the geometry and an ordered list of native world registrations.
  // This dispatch table mirrors the N_* IDs in engine/mesh/nature_tile.blood.
  for (const auto &item : natureTile(mesh,{t.x0,t.x1,t.z0,t.z1},fine)) {
    const vec3 p=worldPoint(item.p), h=worldPoint(item.half);
    if (item.kind==9 || item.kind==10) {
      solidBox(p-h,p+h,SF_CONCRETE);
      continue;
    }
    if (item.kind==12) {
      solid(SOL_CYL,{p.x,0,p.z},{h.x,0,h.z},0,p.y-h.y,p.y+h.y,p.y+h.y,SF_CONCRETE,true);
      continue;
    }
    if (item.kind==11) {  // Blood places the panel, Kit owns the packed lettering atlas.
      if(item.seed<tFascia.size()) {
        const vec3 along{h.x,0,0}, up{0,h.y,0};
        m.st=S(vec3{.82f,.82f,.82f},M_SIGN,.5f,.05f,1);
        m.quadUV(p-along-up,p+along-up,p+along+up,p-along+up,tFascia[item.seed]);
      }
      continue;
    }
    if (item.kind==8) {
      solid(SOL_CYL,{p.x,0,p.z},{h.x,0,h.z},0,0,p.y+h.y,p.y+h.y,SF_WOOD,true);
      sol.back().trunk=true;
      continue;
    }
    if (item.kind==1 || item.kind==2) {
      const bool trunk=item.kind==1;
      solid(SOL_CYL,{p.x,trunk ? 0.f : p.y,p.z},{h.x,0,h.z},0,p.y-(trunk ? .5f : 1.f),p.y+h.y,p.y+h.y,trunk ? SF_WOOD : SF_CONCRETE,true);
      sol.back().trunk=trunk;
      continue;
    }
    m.X=mTrans(p)*mQuat(qaxis({0,1,0},item.yaw));
    switch (item.kind) {
      case 3: dsJetty(m,item.seed); break;
      case 4: dsFallenTree(m,item.seed); break;
      case 5: dsFern(m,item.seed); break;
      case 6: dsMeadow(m,item.seed); break;
      case 7: dsReeds(m,item.seed); break;
      default: badNature("unknown item");
    }
    m.X=mat4();
    if (h.x>0) solid(SOL_BOX,p,{h.x,0,h.z},item.yaw,p.y-1,p.y+h.y,p.y+h.y,SF_WOOD);
  }
  if (!fine) return;
  const auto thing = [&](float x, float z, float yaw, vec3 half, auto make) {  // stands on the meadow and stops who walks into it
    const vec3 p{CX + x, Y, CZ + z};
    if (!t.has(p.x, p.z)) return;
    m.X = mTrans(p) * mQuat(qaxis({0, 1, 0}, yaw)), make(), m.X = mat4();
    if (half.x > 0) solid(SOL_BOX, p, {half.x, 0, half.z}, yaw, Y - 1, Y + half.y, Y + half.y, SF_WOOD);
  };
  thing(27, 24, 2.5f, {1.5f, 1.3f, .8f}, [&] { dsTractor(m); });
  thing(-56, 21, -.4f, {1.2f, 2.2f, 1.0f}, [&] { dsGardenShed(m, 5); });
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
  cottageSolids();
  for (int i = 0; i < 9; i++)  // along the field with the tractor
    if (i != 4) thing(22 + i * 3.02f, 14 + .25f * sinf(i * 1.7f), PI / 2, {.22f, .85f, 1.5f}, [&] { dsFieldWall(m, 30 + i); });
}
