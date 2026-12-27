#pragma once
// Guns out of guns.bin with their close-up detail, built once in the local frame of each animated part.
struct WeaponDetail {
  static void place(Mesh &m, int part, const mat4 &x) {
    const auto &src = gBodies.gun[part];
    int id = -1;
    switch (part) {
      case Bodies::GU_SLIDE: id = 10; break;
      case Bodies::GU_FRAME: id = 11; break;
      case Bodies::GU_HAMMER: id = 12; break;
      case Bodies::GU_PUMP: id = 13; break;
      case Bodies::GU_SMG: id = 14; break;
      case Bodies::GU_SCOPE: id = 15; break;
      default: return Bodies::place(m, src, x);
    }
    static Mesh cache[Bodies::GU_N];
    Mesh &local = cache[part];
    if (local.v.empty()) {
      Mesh base;
      Bodies::place(base, src, mat4{});
      local = HeavyKit::build(id, base, src.v);
    }
    HeavyKit::emit(m, local, x);
  }
};
