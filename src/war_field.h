// The battlefield in the quarry: where cover stands. Built into the tiles while the war is on (Kit::warWorks), and known to the soldiers (war.h).
struct WarCover {
  float x, z, yaw;
  int kind;  // 0 sandbags, 1 concrete, 2 steel hedgehog (stops a tank, hides nobody)
};
namespace WarField {
static const float CX = (PIT_X0 + PIT_X1) * .5f, CZ = (PIT_Z0 + PIT_Z1) * .5f, LANE = 46, BASE = 122;  // tanks keep to the lanes CX +- LANE
struct Prop {
  float x, z, yaw;
  int kind;     // warMake (war_props.h)
  float clear;  // no cover within this radius
};
// The infantry war leaves the vehicles out (engine/quarry_field.blood), but covers() still keeps their places free.
static bool vehicle(int kind) { return bloodCall<grid_quarry_vehicle>(kind); }
static const std::vector<Prop> &props() {  // both sides alike, wrecks and ruins in no man's land
  static const std::vector<Prop> p = [] {
    std::vector<Prop> p;
    for (float s : {-1.f, 1.f}) {
      const float to = -s * PI * .5f;  // towards the enemy
      auto at = [&](float x, float z, int kind, float clear, float turn = 0) { p.push_back({CX + x * s, CZ + z * s, to + turn, kind, clear}); };
      at(-24, 96, 0, 5), at(68, 92, 1, 4), at(24, 104, 2, 7);
      at(-28, 68, 6, 6), at(-2, 84, 7, 6), at(-16, 45, 10, 5), at(16, 45, 10, 5), at(-70, 106, 11, 6), at(60, 70, 12, 6), at(82, 112, 13, 8), at(-34, 111, 14, 7), at(34, 88, 22, 3), at(10, 98, 42, 2), at(-15, 104, 43, 2), at(-23, 90, 44, 1.6f), at(-52, 98, 45, 5);
    }
    auto mid = [&](float x, float z, float yaw, int kind, float clear) { p.push_back({CX + x, CZ + z, yaw, kind, clear}); };
    mid(-9, 20, .5f, 3, 9), mid(-64, -18, 2.2f, 4, 6), mid(-26, -26, .2f, 5, 8), mid(61, -9, 1.1f, 8, 6), mid(25, -24, 3.3f, 9, 9), mid(78, 28, .3f, 15, 10);
    mid(-19, -34, .8f, 17, 3), mid(37, 12, 2.f, 17, 3), mid(-60, 36, 2.6f, 18, 6), mid(52, -40, .7f, 18, 6);
    mid(-32, -21, 1.2f, 20, 3), mid(-20, -21, -.4f, 20, 3), mid(-29, -31, .5f, 19, 2.4f), mid(31, 19, 2.1f, 20, 3), mid(20, 16, .3f, 19, 2.4f), mid(-72, 8, -1.f, 20, 3), mid(66, 10, 1.9f, 19, 2.4f);
    mid(-46, -8, .9f, 21, 5), mid(44, 27, 2.4f, 21, 5), mid(-36, -29, .3f, 23, 2.8f), mid(27, -34, .8f, 23, 2.8f);
    mid(-20, -31, .5f, 24, 2.6f), mid(33, -27, 2.2f, 24, 2.6f), mid(-33, -26, 1.4f, 25, 2.8f), mid(19, -31, -.6f, 25, 2.8f);
    mid(-24, -36, .4f, 26, 2.2f), mid(17, -21, 2.f, 27, 1.8f), mid(-37, -23, 2.7f, 28, 2.f), mid(30, -17, .9f, 29, 2.2f), mid(-23, -17, 1.8f, 30, 1.8f);  // what was in the houses
    mid(-6, 33, PI * .5f, 31, 2.8f), mid(8, -33, -PI * .5f, 31, 2.8f);
    mid(-3, 9, .4f, 32, 2.4f), mid(48, 14, 1.9f, 33, 2.4f), mid(-52, 22, 2.8f, 33, 2.4f), mid(14, 40, .9f, 32, 2.4f), mid(-14, -44, 2.2f, 32, 2.4f), mid(56, -24, .2f, 33, 2.4f), mid(-74, -8, 1.3f, 32, 2.4f), mid(2, -16, 2.6f, 33, 2.4f);
    mid(-11, 37, 1.57f, 37, 1.4f), mid(13, -37, -1.57f, 37, 1.4f), mid(-9.5f, 38.4f, .5f, 39, .8f), mid(14.6f, -38.4f, 2.f, 39, .8f);  // guns behind the sandbags, and what they fired
    for (float x : {-31.f, -28.4f, 24.f, 26.6f}) mid(x, x < 0 ? 24 : -14, .1f, 38, 1.5f);
    mid(70, 46, .4f, 40, 1.8f), mid(-77, -22, 2.1f, 41, 1.8f), mid(-40, 48, 1.2f, 40, 1.8f), mid(41, -50, 2.9f, 41, 1.8f);
    mid(64.5f, -5.5f, .6f, 36, 1.8f), mid(46, 31, 2.f, 36, 1.8f);  // beside the dead tanks
    for (int i = 0; i < 26; i++) {  // dry grass, most of it in the lee of the rocks
      const float x = 160 * (landNoise(i * 7.3f, 2.1f) - .5f), z = 100 * (landNoise(3.7f, i * 5.9f) - .5f);
      if (fabsf(fabsf(x) - LANE) > 6) mid(x, z, i * 2.4f, 34 + (i & 1), .1f);
    }
    for (vec2 t : {vec2{-44, 6}, vec2{-41, 13}, vec2{-55, -34}, vec2{12, -9}, vec2{34, 33}, vec2{39, -31}, vec2{70, -26}, vec2{-83, 24}, vec2{-12, 52}}) mid(t.x, t.y, t.x * 1.7f, 16, 1.6f);  // what is left of a wood
    return p;
  }();
  return p;
}
static const std::vector<WarCover> &covers() {
  static const std::vector<WarCover> c = [] {
    std::vector<WarCover> c;
    for (int s : {-1, 1})
      for (float row : {13.f, 34.f, 56.f, 80.f})
        for (int i = 0; i < 9; i++) {
          const float x = CX + (i - 4) * 19.f + 9 * (landNoise(i * 3.7f, row * s) - .5f), z = CZ + s * row + 9 * (landNoise(row * s, i * 5.3f) - .5f);
          if (fabsf(fabsf(x - CX) - LANE) < 6.5f) continue;
          bool taken = false;
          for (const Prop &p : props()) taken |= hypotf(p.x - x, p.z - z) < p.clear;
          if (taken) continue;
          const float h = landNoise(i * 9.1f + 4, row * s * 1.7f);
          c.push_back({x, z, .5f * (h - .5f), h > .62f ? 1 : 0});
        }
    for (float x : {-74.f, -22.f, 2.f, 24.f, 73.f}) c.push_back({CX + x, CZ + 5 * (landNoise(x, 2) - .5f), x, 2});
    return c;
  }();
  if(!pitInfantry()) return c;
  static const std::vector<WarCover> yard=[] {
    std::vector<WarCover> out;
    for(const WarCover &q:c)
      if(bloodCall<grid_quarry_cover_stays>(q.x-CX,q.z-CZ)) out.push_back(q);
    for(int i=0;;++i) {
      const auto q=bloodCall<grid_quarry_cover>(i);
      if(q.kind<0) return out;
      out.push_back({CX+q.x,CZ+q.z,q.yaw,q.kind});
    }
  }();
  return yard;
}
}  // namespace WarField
