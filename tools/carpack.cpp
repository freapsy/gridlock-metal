// carpack KIND IN.glb OUT.bin: turns a free car model into the pieces the game bends, opens and tears off.
//   clang++ -std=c++17 -O2 tools/carpack.cpp -o build/carpack
// File: "CAR1", then pieces until the end: u8 lod, u8 slot, u8 length + material name, u32 vertices, u32 triangles,
// vertices (i16 x y z in tenths of a millimetre, i8 normal x y z, i8 0), triangles (u16 x 3). Axes of the game: x ahead, y up, z right.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <limits>
#include <map>
#include <queue>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>
#include "../tests/glb.h"
#include "quadric.h"
enum { BODY, BUMP_F, BUMP_R, HOOD, TRUNK, DOOR_FL, DOOR_FR, DOOR_RL, DOOR_RR, GLASS_F, GLASS_R, PANE_FL, PANE_FR, PANE_RL, PANE_RR, WHEEL, SLOTS };  // the same order as CarBuild::foreign
struct Kind {
  const char *name;
  float shift, axle, hubY;          // how far it moves ahead to sit on the axles of VEH[], and its own front hub
  float front, split, rear0, rear1; // the front doors end here ahead; the post between the doors, or 9 with two doors; the rear edge of the last door's sheet lies between rear0 and rear1
  float in, sill;                   // no door is further in or lower than this
  float nose, noseY, tail, tailY;   // what is ahead of nose and below noseY goes with the bumper; behind tail and below tailY with the rear one, above with the lid
};
static const Kind KIND[] = {{"sedan", .07f, 1.49f, .345f, .96f, -.295f, -1.4f, -1.2f, .59f, .30f, 2.05f, .74f, -2.3f, .70f},
                            {"muscle", -.01f, 1.45f, .350f, .80f, 9, -.75f, -.65f, .53f, .27f, 2.05f, .84f, -2.25f, .92f},
                            {"suv", 0, 1.44f, .405f, .905f, 9, -.20f, -.08f, .74f, .48f, 2.05f, .76f, -2.12f, .64f}};
static const float HUBZ = .80f;
struct Piece { std::vector<float> p, n; std::vector<uint32_t> i; std::vector<uint8_t> m; };
static bool starts(const std::string &s, const char *t) { return s.rfind(t, 0) == 0; }
// From a distance nobody sees small things or hard edges: corners at one place become one, so that they can be simplified at all.
static void far(Piece &q, const std::vector<GlbMat> &mt, int l) {
  static const char *SMALL[] = {"Wiper", "Speaker", "Screen", "Exhaust", "Belt", "Pedal", "Handle_Cup", "Projector", "Seal", "Piano", "Mesh", "Cap", "Wood", "Reflector", "Lamp_Wall", "Lamp_Red", "Lamp_Amber", "Lamp_Chrome", "Lens_Dim", "Frit", "Arch"},
                    *BIG[] = {"Paint", "Glass", "Tyre", "Sidewall", "Alloy", "Lens_Red", "Lamp_Black", "Chrome", "Under"};
  Piece o;
  const float cell = l > 1 ? 120 : 1200;
  std::map<std::array<int, 3>, uint32_t> at;
  std::vector<uint32_t> to(q.p.size() / 3);
  for (size_t i = 0; i < to.size(); i++) {
    auto r = at.insert({{(int)lrintf(q.p[i * 3] * cell), (int)lrintf(q.p[i * 3 + 1] * cell), (int)lrintf(q.p[i * 3 + 2] * cell)}, (uint32_t)(o.p.size() / 3)});
    if (r.second) o.p.insert(o.p.end(), &q.p[i * 3], &q.p[i * 3] + 3), o.n.insert(o.n.end(), 3, 0.f);
    to[i] = r.first->second;
  }
  for (size_t i = 0; i < q.m.size(); i++) {
    const std::string &n = mt[q.m[i]].name;
    auto in = [&](const char *s) { return starts(n, s); };
    if (std::any_of(std::begin(SMALL), std::end(SMALL), in) || (l > 1 && !std::any_of(std::begin(BIG), std::end(BIG), in))) continue;
    const uint32_t t[3] = {to[q.i[i * 3]], to[q.i[i * 3 + 1]], to[q.i[i * 3 + 2]]};
    if (t[0] == t[1] || t[1] == t[2] || t[0] == t[2]) continue;
    const float *a = &o.p[t[0] * 3], *b = &o.p[t[1] * 3], *c = &o.p[t[2] * 3], u[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]}, v[3] = {c[0] - a[0], c[1] - a[1], c[2] - a[2]};
    const float x[3] = {u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]};
    for (uint32_t k : t)
      for (int j = 0; j < 3; j++) o.n[k * 3 + j] += x[j];
    o.i.insert(o.i.end(), t, t + 3), o.m.push_back(q.m[i]);
  }
  for (size_t i = 0; i + 2 < o.n.size(); i += 3) {
    const float s = sqrtf(o.n[i] * o.n[i] + o.n[i + 1] * o.n[i + 1] + o.n[i + 2] * o.n[i + 2]);
    if (s > 0) o.n[i] /= s, o.n[i + 1] /= s, o.n[i + 2] /= s;
    else o.n[i + 1] = 1;
  }
  q = o;
}
static bool doorSheet(const GlbMesh &g, size_t v, const Kind &K) {  // does this corner belong to the sheet of the last door? found by walking its triangles once
  static std::map<const GlbMesh *, std::vector<bool>> done;
  auto &b = done[&g];
  if (b.empty()) {
    std::vector<uint32_t> up(g.p.size() / 3);
    std::map<std::array<int, 3>, uint32_t> at;
    for (uint32_t i = 0; i < up.size(); i++) up[i] = at.insert({{(int)lrintf(g.p[i * 3] * 2000), (int)lrintf(g.p[i * 3 + 1] * 2000), (int)lrintf(g.p[i * 3 + 2] * 2000)}, i}).first->second;
    std::function<uint32_t(uint32_t)> root = [&](uint32_t x) { while (up[x] != x) x = up[x] = up[up[x]]; return x; };
    for (size_t i = 0; i + 2 < g.i.size(); i += 3) up[root(g.i[i])] = root(g.i[i + 1]), up[root(g.i[i + 2])] = root(g.i[i + 1]);
    std::vector<float> lo(up.size(), 9), hi(up.size(), -9);
    for (uint32_t i = 0; i < up.size(); i++) lo[root(i)] = std::min(lo[root(i)], g.p[i * 3 + 2]), hi[root(i)] = std::max(hi[root(i)], g.p[i * 3 + 2]);
    for (uint32_t i = 0; i < up.size(); i++) b.push_back(lo[root(i)] > K.rear0 && lo[root(i)] < K.rear1 && hi[root(i)] < K.front + .06f && hi[root(i)] - lo[root(i)] > .8f);
  }
  return b[v];
}
int main(int c, char **a) {
  const Kind *kind = nullptr;
  for (auto &q : KIND)
    if (c > 3 && !strcmp(a[1], q.name)) kind = &q;
  if (!kind) return fprintf(stderr, "carpack sedan|muscle|suv IN.glb OUT.bin\n"), 1;
  const Kind &K = *kind;
  std::vector<uint8_t> d;
  FILE *f = fopen(a[2], "rb");
  if (!f) return perror(a[2]), 1;
  uint8_t buf[65536];
  for (size_t n; (n = fread(buf, 1, sizeof buf, f)) > 0;) d.insert(d.end(), buf, buf + n);
  fclose(f);
  std::vector<GlbMesh> ms;
  std::vector<GlbMat> mt;
  if (!glbRead(d.data(), d.size(), ms, mt)) return fprintf(stderr, "not a model\n"), 1;
  static const char *DROP[] = {"Spring", "Damper", "Dark", "Bolt", "Pad", "Caliper", "Steel", "Cast", "Chassis", "Disc", "Plate"};  // our own brakes and number plates go there
  Piece all[SLOTS];
  std::vector<std::pair<float, float>> rear;  // the rear edge of the rear door, height and x, out of its painted sheet
  for (auto &g : ms)
    if (g.node == "Body" && starts(mt[(size_t)std::max(g.mat, 0)].name, "Paint"))
      for (float y = .27f; y < 1.90f; y += .02f) {
        float x = 9;
        for (size_t i = 0; i < g.i.size(); i++) {  // where the edges of its triangles pass this height
          const float *u = &g.p[g.i[i] * 3], *v = &g.p[g.i[i / 3 * 3 + (i + 1) % 3] * 3];
          if ((u[1] < y) != (v[1] < y) && doorSheet(g, g.i[i], K)) x = std::min(x, u[2] + (v[2] - u[2]) * (y - u[1]) / (v[1] - u[1]));
        }
        if (x < 9) rear.push_back({y, x});
      }
  auto rearEdge = [&](float y) {
    if (rear.empty()) return K.rear1;
    size_t k = 1;
    while (k + 1 < rear.size() && rear[k].first < y) k++;
    if (rear.size() < 2) return rear[0].second;
    const float t = std::max(0.f, std::min(1.f, (y - rear[k - 1].first) / (rear[k].first - rear[k - 1].first)));
    return rear[k - 1].second + (rear[k].second - rear[k - 1].second) * t + .012f;
  };
  for (auto &g : ms) {
    const std::string &mat = mt[(size_t)std::max(g.mat, 0)].name;
    const bool wheel = g.node == "Wheel_FR", spare = g.node == "Spare_Wheel";
    if (!wheel && !spare && g.node != "Body") continue;
    if (std::any_of(std::begin(DROP), std::end(DROP), [&](const char *s) { return starts(mat, s); })) continue;
    std::vector<int> up;  // which corners hang together
    std::map<std::array<int, 3>, int> at;
    std::vector<int> id(g.p.size() / 3);
    for (size_t i = 0; i < id.size(); i++) {
      auto r = at.insert({{(int)lrintf(g.p[i * 3] * 2000), (int)lrintf(g.p[i * 3 + 1] * 2000), (int)lrintf(g.p[i * 3 + 2] * 2000)}, (int)up.size()});
      if (r.second) up.push_back((int)up.size());
      id[i] = r.first->second;
    }
    std::function<int(int)> root = [&](int x) { while (up[x] != x) x = up[x] = up[up[x]]; return x; };
    for (size_t i = 0; i + 2 < g.i.size(); i += 3) up[root(id[g.i[i]])] = root(id[g.i[i + 1]]), up[root(id[g.i[i + 2]])] = root(id[g.i[i + 1]]);
    struct Box { float lo[3] = {9, 9, 9}, hi[3] = {-9, -9, -9}; };
    std::map<int, Box> box;
    for (uint32_t v : g.i) {
      Box &b = box[root(id[v])];
      const float q[3] = {g.p[v * 3 + 2], g.p[v * 3 + 1], -g.p[v * 3]};
      for (int k = 0; k < 3; k++) b.lo[k] = std::min(b.lo[k], q[k]), b.hi[k] = std::max(b.hi[k], q[k]);
    }
    if (g.node == "Body" && mat == "Skin") {  // the lining runs along the whole side: cut it where the doors end
      std::vector<uint32_t> o;
      auto door = [&](const float *q) { return q[0] * q[0] < K.in * K.in || q[1] < K.sill || q[2] > K.front || q[2] < rearEdge(q[1]) ? 0 : K.split < 9 && q[2] < K.split ? 2 : 1; };
      auto cross = [&](uint32_t u, uint32_t v) {
        float lo = 0, hi = 1, q[3];
        const int at0 = door(&g.p[u * 3]);
        for (int k = 0; k < 14; k++) {
          const float t = (lo + hi) / 2;
          for (int j = 0; j < 3; j++) q[j] = g.p[u * 3 + j] + (g.p[v * 3 + j] - g.p[u * 3 + j]) * t;
          (door(q) == at0 ? lo : hi) = t;
        }
        for (int j = 0; j < 3; j++) g.p.push_back(g.p[u * 3 + j] + (g.p[v * 3 + j] - g.p[u * 3 + j]) * hi);
        for (int j = 0; j < 3; j++) g.n.push_back(g.n[u * 3 + j] + (g.n[v * 3 + j] - g.n[u * 3 + j]) * hi);
        id.push_back(id[u]);
        return (uint32_t)(g.p.size() / 3 - 1);
      };
      for (int round = 0; round < 2; round++, g.i = o, o.clear())  // twice: a triangle may reach over two edges
        for (size_t i = 0; i + 2 < g.i.size(); i += 3) {
          int k = 0;
          const int in[3] = {door(&g.p[g.i[i] * 3]), door(&g.p[g.i[i + 1] * 3]), door(&g.p[g.i[i + 2] * 3])};
          if (in[0] == in[1] && in[1] == in[2]) {
            o.insert(o.end(), &g.i[i], &g.i[i] + 3);
            continue;
          }
          while (k < 2 && in[(k + 1) % 3] != in[(k + 2) % 3]) k++;  // the corner that is alone
          const uint32_t A = g.i[i + k], B = g.i[i + (k + 1) % 3], C = g.i[i + (k + 2) % 3], p = cross(A, B), q = cross(A, C);
          o.insert(o.end(), {A, p, q, p, B, C, p, C, q});
        }
    }
    std::map<std::pair<int, uint32_t>, uint32_t> seen;
    for (size_t i = 0; i + 2 < g.i.size(); i += 3) {
      const Box &b = box[root(id[g.i[i]])];
      float m[3] = {};
      for (int k = 0; k < 3; k++) m[0] += g.p[g.i[i + k] * 3 + 2] / 3, m[1] += g.p[g.i[i + k] * 3 + 1] / 3, m[2] -= g.p[g.i[i + k] * 3] / 3;
      const float w = fabsf(m[2]);
      const bool lining = mat == "Skin";
      const bool r = m[2] > 0, wide = b.lo[2] < -.3f && b.hi[2] > .3f;
      int s = BODY;
      const bool last = m[0] < (K.split < 9 ? K.split : -9);
      if (wheel) s = WHEEL;
      else if (spare) s = TRUNK;
      else if (mat == "Glass") s = wide ? (m[0] > -.5f ? GLASS_F : GLASS_R) : ((K.split < 9 ? b.lo[0] > K.split : b.lo[0] > K.rear0 && b.hi[0] < K.front) ? PANE_FL : PANE_RL) + r;
      else if (starts(mat, "Paint")) {
        if (wide || w < .3f) s = b.lo[0] > 1.75f ? BUMP_F : b.lo[0] > .6f && b.lo[1] > .7f ? HOOD : b.hi[0] < -1.6f ? (b.lo[1] > .63f ? TRUNK : BUMP_R) : BODY;
        else if (b.lo[0] > (K.split < 9 ? K.split : K.rear0) - .02f && b.hi[0] < K.front + .02f && (b.lo[1] < .8f || w > .84f)) s = DOOR_FL + r;  // with its mirror
        else if (K.split < 9 && b.lo[0] > K.rear0 && b.hi[0] < K.split + .02f) s = DOOR_RL + r;
      } else if (starts(mat, "Lens") || starts(mat, "LED") || starts(mat, "Projector") || starts(mat, "Lamp_") || mat == "Gap" || mat == "Under" || mat == "Arch" || starts(mat, "Seat") || mat == "Carpet" || starts(mat, "Belt") || mat == "Frit" || mat == "Wiper" || mat == "Headliner" || mat == "Exhaust") {
        if (mat == "Lamp_Amber" && w > .9f && fabsf(m[0]) < 1) s = DOOR_FL + r;  // the repeater in the mirror
      } else if (m[0] > K.nose && m[1] < K.noseY) s = BUMP_F;
      else if (m[0] < K.tail) s = m[1] < K.tailY ? BUMP_R : w < .66f ? TRUNK : BODY;
      else if (lining) s = w > K.in && m[1] > K.sill && m[0] < K.front && m[0] > rearEdge(m[1]) ? (last ? DOOR_RL : DOOR_FL) + r : BODY;
      else if (m[1] > K.sill && w > (m[0] > .2f ? K.in + .17f : K.in) && m[0] > K.rear0 && m[0] < K.front && !wide) s = (last ? DOOR_RL : DOOR_FL) + r;
      Piece &o = all[s];
      for (int k = 0; k < 3; k++) {
        const uint32_t v = g.i[i + k];
        auto t = seen.insert({{s, v}, (uint32_t)(o.p.size() / 3)});
        if (t.second) {
          float q[3] = {g.p[v * 3 + 2], g.p[v * 3 + 1], -g.p[v * 3]};
          if (wheel) q[0] -= K.axle, q[1] -= K.hubY, q[2] -= HUBZ;
          else q[0] += K.shift;
          o.p.insert(o.p.end(), q, q + 3);
          const float n[3] = {g.n[v * 3 + 2], g.n[v * 3 + 1], -g.n[v * 3]};
          o.n.insert(o.n.end(), n, n + 3);
        }
        o.i.push_back(t.first->second);
      }
      o.m.push_back((uint8_t)g.mat);
    }
  }
  FILE *out = fopen(a[3], "wb");
  if (!out) return perror(a[3]), 1;
  fwrite("CAR1", 1, 4, out);
  static const float SHARE[3] = {.42f, .07f, .03f}, ERR[3] = {.0012f, .012f, .05f};  // near, middle, far: share of the triangles and how far the surface may stray
  for (int l = 0; l < 3; l++) {
    size_t total = 0;
    for (int s = 0; s < SLOTS; s++) {
      Piece q = all[s];
      if (l) far(q, mt, l);
      if (q.m.empty()) continue;
      quadric(q.p, q.n, q.i, q.m, (size_t)(q.m.size() * SHARE[l]), ERR[l]);
      total += q.m.size();
      for (size_t m = 0; m < mt.size(); m++) {
        std::map<uint32_t, uint16_t> v;
        std::vector<uint32_t> back;
        std::vector<uint16_t> t;
        auto flush = [&] {
          if (t.empty()) return;
          const uint8_t head[3] = {(uint8_t)l, (uint8_t)s, (uint8_t)mt[m].name.size()};
          const uint32_t n[2] = {(uint32_t)back.size(), (uint32_t)t.size() / 3};
          fwrite(head, 1, 3, out), fwrite(mt[m].name.data(), 1, mt[m].name.size(), out), fwrite(n, 4, 2, out);
          for (uint32_t k : back) {
            int16_t p[3];
            int8_t nn[4] = {};
            for (int j = 0; j < 3; j++) p[j] = (int16_t)lrintf(q.p[k * 3 + j] * 10000), nn[j] = (int8_t)lrintf(std::max(-1.f, std::min(1.f, q.n[k * 3 + j])) * 127);
            fwrite(p, 2, 3, out), fwrite(nn, 1, 4, out);
          }
          fwrite(t.data(), 2, t.size(), out);
          v.clear(), back.clear(), t.clear();
        };
        for (size_t i = 0; i < q.m.size(); i++) {
          if (q.m[i] != m) continue;
          if (back.size() > 65000) flush();
          for (int k = 0; k < 3; k++) {
            auto r = v.insert({q.i[i * 3 + k], (uint16_t)back.size()});
            if (r.second) back.push_back(q.i[i * 3 + k]);
            t.push_back(r.first->second);
          }
        }
        flush();
      }
      if (!l) printf("slot %2d: %zu -> %zu\n", s, all[s].m.size(), q.m.size());
    }
    printf("lod %d: %zu triangles\n", l, total);
  }
  return fclose(out);
}
