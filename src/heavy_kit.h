// The machine gun and the rocket launcher, one drawing for the hands in front of the eye and for everybody else, and the
// close-up detail of the other guns. The shapes themselves are in engine/gun_parts.blood.
struct HeavyKit {
  // part: 0 machine gun, 1 its box, 2 launcher, 3 warhead; 10 slide, 11 frame, 12 hammer, 13 pump, 14 SMG, 15 scope, which start from the mesh in guns.bin
  static Mesh build(int part, const Mesh &base = {}, const std::vector<Bodies::BVtx> &src = {}) {
    Mesh m;
    m.v.resize(24000), m.i.resize(120000);
    const auto n = bloodCall<grid_gun_part>(part, (const gridlock_SkinOut *)base.v.data(), base.v.size(), base.i.data(), base.i.size(), (const gridlock_SkinVertex *)src.data(), src.size(),
                                            (gridlock_SkinOut *)m.v.data(), m.v.size(), m.i.data(), m.i.size());
    if (n.v > m.v.size() || n.i > m.i.size()) fprintf(stderr, "gun part %d needs %zu points\n", part, (size_t)n.v), abort();
    m.v.resize(n.v), m.i.resize(n.i);
    return m;
  }
  static void emit(Mesh &m, const Mesh &part, const mat4 &X) {
    const uint32_t base = (uint32_t)m.v.size();
    m.v.reserve(m.v.size() + part.v.size());
    for (Vtx v : part.v) v.p = xform(X, v.p), v.n = xdir(X, v.n), m.v.push_back(v);
    for (uint32_t i : part.i) m.i.push_back(base + i);
  }
  const Mesh mg = build(0), mgBox = build(1), rpg = build(2), rocket = build(3);
  const Mesh mgTrigger = build(4), rocketTrigger = build(5), handle = build(6);
  static vec3 latch(float cock) { return {.094f - .074f*cock, .059f, -.052f}; }
  void receiver(Mesh &m, const mat4 &x, bool launcher, float press = 0, float cock = 0) const {
    emit(m, launcher ? rpg : mg, x);
    const vec3 pivot = launcher ? vec3{.034f,.046f,0} : vec3{.021f,.034f,0};
    emit(m, launcher ? rocketTrigger : mgTrigger,
         x * mTrans(pivot) * mQuat(qaxis({0,0,1},-.16f*press)) * mTrans(-pivot));
    if (!launcher) emit(m, handle, x * mTrans(latch(cock)-latch(0)));
  }
};
static const HeavyKit &heavy() {
  static const HeavyKit k;
  return k;
}
