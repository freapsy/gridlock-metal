#pragma once
// A hand that closes on what it holds. The palm is laid against the surface, then every finger bends joint by joint until it touches (Viewmodel::fitHand).
struct Surface {  // the triangles near a hand, in cells of one centimetre
  static constexpr float CELL = .01f, REACH = .018f;
  struct Tri { vec3 a, b, c, n; };
  std::vector<Tri> tri;
  std::unordered_map<int64_t, std::vector<int>> cell;
  static int64_t key(int x, int y, int z) { return ((int64_t)(x + 4096) << 26) | ((int64_t)(y + 4096) << 13) | (int64_t)(z + 4096); }
  static int at(float v) { return (int)floorf(v / CELL); }
  void add(vec3 a, vec3 b, vec3 c, vec3 mid, float r) {
    const vec3 lo{std::min({a.x, b.x, c.x}), std::min({a.y, b.y, c.y}), std::min({a.z, b.z, c.z})}, hi{std::max({a.x, b.x, c.x}), std::max({a.y, b.y, c.y}), std::max({a.z, b.z, c.z})};
    if (lo.x > mid.x + r || hi.x < mid.x - r || lo.y > mid.y + r || hi.y < mid.y - r || lo.z > mid.z + r || hi.z < mid.z - r) return;
    const vec3 n = cross(b - a, c - a);
    if (len(n) < 1e-10f) return;
    const int id = (int)tri.size();
    tri.push_back({a, b, c, norm(n)});
    auto from = [&](float v, float m) { return at(std::max(v, m - r) - REACH); };
    auto to = [&](float v, float m) { return at(std::min(v, m + r) + REACH); };
    const float slack = REACH + CELL * .87f;
    for (int x = from(lo.x, mid.x); x <= to(hi.x, mid.x); x++)
      for (int y = from(lo.y, mid.y); y <= to(hi.y, mid.y); y++)
        for (int z = from(lo.z, mid.z); z <= to(hi.z, mid.z); z++)
          if (len(near(tri.back(), vec3{x + .5f, y + .5f, z + .5f} * CELL) - vec3{x + .5f, y + .5f, z + .5f} * CELL) < slack) cell[key(x, y, z)].push_back(id);
  }
  static vec3 near(const Tri &t, vec3 p) {  // the closest point of a triangle
    const vec3 ab = t.b - t.a, ac = t.c - t.a, ap = p - t.a, bp = p - t.b, cp = p - t.c;
    const float d1 = dot(ab, ap), d2 = dot(ac, ap), d3 = dot(ab, bp), d4 = dot(ac, bp), d5 = dot(ab, cp), d6 = dot(ac, cp);
    if (d1 <= 0 && d2 <= 0) return t.a;
    if (d3 >= 0 && d4 <= d3) return t.b;
    if (d6 >= 0 && d5 <= d6) return t.c;
    const float vc = d1 * d4 - d3 * d2, vb = d5 * d2 - d1 * d6, va = d3 * d6 - d5 * d4;
    if (vc <= 0 && d1 >= 0 && d3 <= 0) return t.a + ab * (d1 / (d1 - d3));
    if (vb <= 0 && d2 >= 0 && d6 <= 0) return t.a + ac * (d2 / (d2 - d6));
    if (va <= 0 && d4 - d3 >= 0 && d5 - d6 >= 0) return t.b + (t.c - t.b) * ((d4 - d3) / (d4 - d3 + d5 - d6));
    const float k = 1 / (va + vb + vc);
    return t.a + ab * (vb * k) + ac * (vc * k);
  }
  float gap(vec3 p) const {  // metres to the surface, REACH when nothing is near
    auto it = cell.find(key(at(p.x), at(p.y), at(p.z)));
    float d = REACH;
    if (it != cell.end())
      for (int i : it->second) d = std::min(d, len(near(tri[i], p) - p));
    return d;
  }
  float ray(vec3 p, vec3 d) const {  // to the first surface that faces the ray
    float best = 1e9f;
    for (const Tri &t : tri) {
      const float k = dot(t.n, d);
      if (fabsf(k) < 1e-5f) continue;
      const float u = dot(t.a - p, t.n) / k;
      if (u < 0 || u >= best) continue;
      const vec3 q = p + d * u;
      if (dot(cross(t.b - t.a, q - t.a), t.n) >= 0 && dot(cross(t.c - t.b, q - t.b), t.n) >= 0 && dot(cross(t.a - t.c, q - t.c), t.n) >= 0) best = u;
    }
    return best;
  }
};
