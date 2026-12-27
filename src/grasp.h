#pragma once
// The triangles near a hand. How it closes on them is in engine/hand_close.blood.
struct Surface {
  struct Tri { vec3 a, b, c, n; };
  std::vector<Tri> tri;
  void add(vec3 a, vec3 b, vec3 c, vec3 mid, float r) {
    const vec3 lo{std::min({a.x, b.x, c.x}), std::min({a.y, b.y, c.y}), std::min({a.z, b.z, c.z})}, hi{std::max({a.x, b.x, c.x}), std::max({a.y, b.y, c.y}), std::max({a.z, b.z, c.z})};
    if (lo.x > mid.x + r || hi.x < mid.x - r || lo.y > mid.y + r || hi.y < mid.y - r || lo.z > mid.z + r || hi.z < mid.z - r) return;
    const vec3 n = cross(b - a, c - a);
    if (len(n) >= 1e-10f) tri.push_back({a, b, c, norm(n)});
  }
};
