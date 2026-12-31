#pragma once
// Guns out of guns.bin with their close-up detail, built once in the local frame of each animated part.
struct WeaponDetail {
  static void place(Mesh &m, int part, const mat4 &x, float pull = 0) {
    const auto &src = gBodies.gun[part];
    int id = -1;
    switch (part) {
      case Bodies::GU_SLIDE: id = 10; break;
      case Bodies::GU_FRAME: id = 11; break;
      case Bodies::GU_HAMMER: id = 12; break;
      case Bodies::GU_PUMP: id = 13; break;
      case Bodies::GU_SMG: id = 14; break;
      case Bodies::GU_SCOPE: id = 15; break;
      case Bodies::GU_SMAG: case Bodies::GU_SBOLT:
        break;
      default: return Bodies::place(m, src, x);
    }
    static Mesh cache[Bodies::GU_N];
    Mesh &local = cache[part];
    if (local.v.empty()) {
      Mesh base;
      Bodies::place(base, src, mat4{});
      local = id < 0 ? base : HeavyKit::build(id, base, src.v);
      static_assert(sizeof(Vtx)==sizeof(gridlock_SkinOut));
      bloodCall<grid_weapon_metal>((gridlock_SkinOut *)local.v.data(),local.v.size(),uint8_t(M_METAL));
      if (part == Bodies::GU_SMG || id < 0) {  // engine/quarry_gun.blood; every worn face takes one more point
        const uint64_t count = local.v.size();
        local.v.resize(count + local.i.size() / 3);
        local.v.resize(bloodCall<grid_quarry_gun_finish>(part - Bodies::GU_SMG, (gridlock_SkinOut *)local.v.data(), local.v.size(), count, local.i.data(), local.i.size()));
      }
    }
    const size_t start = m.v.size();
    HeavyKit::emit(m, local, x);
    if ((part == Bodies::GU_SMG || part == Bodies::GU_PUMP) && pull > 0) {
      // tools/arms.py bakes the same trigger into two receivers 4 mm apart.
      // Cache the isolated strip in each mesh's own index space.
      const float dy = part == Bodies::GU_PUMP ? .004f : 0;
      static std::vector<uint32_t> triggers[Bodies::GU_N];
      auto &trigger = triggers[part];
      if (trigger.empty()) {
        for (size_t i = 0; i < local.v.size(); ++i) {
          const auto &p = local.v[i].p;
          const float y = p.y-dy;
          if (p.x > (y < .007f ? .041f : .035f) && p.x < .053f && y > .001f && y < .035f && fabsf(p.z) < .004f)
            trigger.push_back((uint32_t)i);
        }
      }
      const vec3 pivot{.040f,.032f+dy,0};
      const mat4 pressed = x * mTrans(pivot) * mQuat(qaxis({0,0,1},-.128f*pull)) * mTrans(-pivot);
      for (auto index : trigger) {
        auto &v = m.v[start+index];
        v.p = xform(pressed,local.v[index].p);
        v.n = xdir(pressed,local.v[index].n);
      }
    }
  }
};
