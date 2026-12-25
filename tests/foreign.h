// Cars of others, straight out of their files, for a look beside our own. Only for tests; the reader is not part of the game.
#include <map>
#include "glb.h"
static GpuMesh foreignCar(const std::string &path) {  // theirs: z ahead, x to the left; ours: x ahead, z to the right
  GpuMesh out;
  FILE *f = fopen(path.c_str(), "rb");
  if (!f) return fprintf(stderr, "no %s\n", path.c_str()), out;
  std::vector<uint8_t> d;
  uint8_t b[65536];
  for (size_t n; (n = fread(b, 1, sizeof b, f)) > 0;) d.insert(d.end(), b, b + n);
  fclose(f);
  std::vector<GlbMesh> ms;
  std::vector<GlbMat> mt;
  if (!glbRead(d.data(), d.size(), ms, mt)) return fprintf(stderr, "cannot read %s\n", path.c_str()), out;
  Mesh m;
  MB k(&m);
  size_t tris = 0;
  for (auto &g : ms) {
    const GlbMat &a = mt[(size_t)std::max(g.mat, 0)];
    const std::string &n = a.name;
    auto is = [&](const char *s) { return n.rfind(s, 0) == 0; };
    vec3 c{powf(a.col[0], 1 / 2.2f), powf(a.col[1], 1 / 2.2f), powf(a.col[2], 1 / 2.2f)};
    if (c.x > .98f && c.y > .98f && c.z > .98f)  // theirs is a picture, which we do not read
      c = is("Seat_Insert") ? rgb(0x2c2a28) : is("Seat") ? rgb(0x3a3430) : is("Tyre") || is("Tread") || is("Side") ? rgb(0x1b1b1c) : is("LED") ? c : is("Plate") ? rgb(0xd8d6cc) : is("Skin") || is("Trim") || is("Plastic") ? rgb(0x202123) : rgb(0x18181a);
    k.st = S(c, is("Paint") ? M_CARPAINT : is("Glass") || (is("Lens") && !is("Lens_Red")) ? M_PANE : a.metal > .5f ? M_METAL : M_PLAIN, a.rough, 0, is("Paint") ? .22f : is("Glass") ? .20f : 0);
    if (is("Glass")) k.st = S(0x43504c, M_PANE, .05f, 0, .20f);
    if (is("Tyre") || is("Tread") || is("Side")) k.st = S(rgb(0x1b1b1c), M_RUBBER, .9f);
    const uint32_t base = (uint32_t)m.v.size();
    for (size_t i = 0; i * 3 < g.p.size(); i++)
      k.vert({g.p[i * 3 + 2], g.p[i * 3 + 1], -g.p[i * 3]}, {g.n[i * 3 + 2], g.n[i * 3 + 1], -g.n[i * 3]}, g.uv.size() > i * 2 + 1 ? vec2{g.uv[i * 2], g.uv[i * 2 + 1]} : vec2{0, 0});
    for (size_t i = 0; i + 2 < g.i.size(); i += 3) k.tri(base + g.i[i], base + g.i[i + 1], base + g.i[i + 2]);
    tris += g.i.size() / 3;
  }
  out.upload(m);
  fprintf(stderr, "foreign car %zu triangles\n", tris);
  return out;
}
