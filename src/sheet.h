// Sheet metal. The soft body of a car (the lattice in vehicles.h) says how far each region was pushed; the skin over it keeps its length, so where it is
// squeezed it has to fold, and where it is pulled it tears. The same solver makes the study (fine, tests/fps.cpp group "sheet") and the game (coarse).
#pragma once
struct Sheet {
  struct Link {
    uint32_t a, b;
    float len, len0;
  };
  struct Hang {  // a corner of a mesh rides on a field of the sheet
    uint32_t at[3];
    float w[3];
  };
  std::vector<Mesh> out;  // the skins as given, moved
  std::vector<vec3> rest, x, goal, up;  // the corners of the fields: both layers of a hood share them
  std::vector<float> hold, squeeze;
  std::vector<Link> edge, fold;
  std::vector<std::array<uint32_t, 3>> face;
  std::vector<std::vector<Hang>> on;
  std::vector<std::vector<vec3>> was;  // the corners at rest

  static uint64_t pair(uint32_t a, uint32_t b) { return a < b ? (uint64_t)a << 32 | b : (uint64_t)b << 32 | a; }

  // Halves every edge that is longer than h, the same way on both sides of it.
  static void refine(Mesh &m, float h) {
    for (int pass = 0; pass < 5; pass++) {
      std::unordered_map<uint64_t, uint32_t> mid;
      std::vector<uint32_t> n;
      bool any = false;
      auto half = [&](uint32_t a, uint32_t b) {
        const auto it = mid.find(pair(a, b));
        if (it != mid.end()) return it->second;
        const Vtx &p = m.v[a], &q = m.v[b];
        Vtx o = p;
        o.p = (p.p + q.p) * .5f, o.n = norm(p.n + q.n), o.uv = (p.uv + q.uv) * .5f;
        for (int k = 0; k < 4; k++) o.c[k] = (uint8_t)((p.c[k] + q.c[k] + 1) / 2);
        m.v.push_back(o);
        return mid[pair(a, b)] = (uint32_t)m.v.size() - 1;
      };
      for (size_t t = 0; t + 2 < m.i.size(); t += 3) {
        const uint32_t i[3] = {m.i[t], m.i[t + 1], m.i[t + 2]};
        int cut[3], c = 0;
        for (int k = 0; k < 3; k++) c += cut[k] = len(m.v[i[k]].p - m.v[i[(k + 1) % 3]].p) > h;
        if (!c) {
          n.insert(n.end(), i, i + 3);
          continue;
        }
        any = true;
        uint32_t e[3];
        for (int k = 0; k < 3; k++) e[k] = cut[k] ? half(i[k], i[(k + 1) % 3]) : 0;
        if (c == 3) {
          for (uint32_t q : {i[0], e[0], e[2], e[0], i[1], e[1], e[2], e[1], i[2], e[0], e[1], e[2]}) n.push_back(q);
        } else {
          int k = 0;
          while (c == 1 ? !cut[k] : cut[k]) k++;  // one cut: the cut side; two: the whole one
          const uint32_t A = i[k], B = i[(k + 1) % 3], C = i[(k + 2) % 3];
          if (c == 1) {
            for (uint32_t q : {A, e[k], C, e[k], B, C}) n.push_back(q);
          } else {
            const uint32_t p = e[(k + 1) % 3], q_ = e[(k + 2) % 3];
            for (uint32_t q : {A, B, p, A, p, q_, q_, p, C}) n.push_back(q);
          }
        }
      }
      m.i.swap(n);
      if (!any) break;
    }
  }

  static vec3 closest(vec3 p, vec3 a, vec3 b, vec3 c) {  // the weights of the point of a triangle nearest to p
    const vec3 ab = b - a, ac = c - a, ap = p - a, bp = p - b, cp = p - c;
    const float d1 = dot(ab, ap), d2 = dot(ac, ap), d3 = dot(ab, bp), d4 = dot(ac, bp), d5 = dot(ab, cp), d6 = dot(ac, cp);
    if (d1 <= 0 && d2 <= 0) return {1, 0, 0};
    if (d3 >= 0 && d4 <= d3) return {0, 1, 0};
    if (d6 >= 0 && d5 <= d6) return {0, 0, 1};
    const float vc = d1 * d4 - d3 * d2, vb = d5 * d2 - d1 * d6, va = d3 * d6 - d5 * d4;
    if (vc <= 0 && d1 >= 0 && d3 <= 0) return {1 - d1 / (d1 - d3), d1 / (d1 - d3), 0};
    if (vb <= 0 && d2 >= 0 && d6 <= 0) return {1 - d2 / (d2 - d6), 0, d2 / (d2 - d6)};
    if (va <= 0 && d4 >= d3 && d5 >= d6) {
      const float t = (d4 - d3) / (d4 - d3 + d5 - d6);
      return {0, 1 - t, t};
    }
    const float k = 1 / (va + vb + vc);
    return {va * k, vb * k, vc * k};
  }

  // h: the size of a field, the smallest flat between two creases
  void build(const std::vector<const Mesh *> &skins, float h) {
    out.clear(), on.clear(), was.clear(), rest.clear(), edge.clear(), fold.clear(), face.clear(), up.clear();
    std::vector<uint8_t> rim;
    using Cells = std::unordered_map<uint64_t, std::vector<uint32_t>>;
    auto cellOf = [h](vec3 p, int n) {
      const float k = 1 / h;
      return (uint64_t)((int)floorf(p.x * k) + n % 3 + 999) << 40 | (uint64_t)((int)floorf(p.y * k) + n / 3 % 3 + 999) << 20 | (uint64_t)((int)floorf(p.z * k) + n / 9 + 999);
    };  // n 0..26: the cell and those round it, 13 its own
    for (const Mesh *skin : skins) {
      out.push_back(*skin);
      Mesh &m = out.back();
      refine(m, h * .5f);
      was.emplace_back();
      for (auto &v : m.v) was.back().push_back(v.p);
      const uint32_t first = (uint32_t)rest.size(), face0 = (uint32_t)face.size();
      // fields of uneven shape: points of the paint in random order, none closer than h to another; every corner belongs to the nearest
      std::vector<uint8_t> paint(m.v.size(), 0);
      for (size_t t = 0; t + 2 < m.i.size(); t += 3)
        if (m.v[m.i[t]].m[0] == M_CARPAINT)
          for (int k = 0; k < 3; k++) paint[m.i[t + k]] = 1;
      std::vector<uint32_t> order;
      for (uint32_t i = 0; i < m.v.size(); i++)
        if (paint[i]) order.push_back(i);
      if (order.empty())
        for (uint32_t i = 0; i < m.v.size(); i++) paint[i] = 1, order.push_back(i);
      uint32_t s = 77777;
      for (size_t i = order.size(); i-- > 1;) s = s * 1664525u + 1013904223u, std::swap(order[i], order[(s >> 8) % (i + 1)]);
      Cells cell;
      auto nearest = [&](vec3 p, float &d) {
        uint32_t o = ~0u;
        for (int n = 0; n < 27; n++)
          if (const auto it = cell.find(cellOf(p, n)); it != cell.end())
            for (uint32_t j : it->second)
              if (const float l = len(rest[j] - p); l < d) d = l, o = j;
        return o;
      };
      for (uint32_t i : order) {
        float d = h;
        if (nearest(m.v[i].p, d) == ~0u) cell[cellOf(m.v[i].p, 13)].push_back((uint32_t)rest.size()), rest.push_back(m.v[i].p);
      }
      up.resize(rest.size()), rim.resize(rest.size(), 0);
      std::vector<uint32_t> of(m.v.size(), ~0u);
      for (uint32_t i : order) {
        float d = 9;
        of[i] = nearest(m.v[i].p, d);
      }
      std::set<std::array<uint32_t, 3>> seen;
      for (size_t t = 0; t + 2 < m.i.size(); t += 3) {
        const uint32_t *i = &m.i[t];
        if (!paint[i[0]] || !paint[i[1]] || !paint[i[2]]) continue;
        std::array<uint32_t, 3> f{of[i[0]], of[i[1]], of[i[2]]};
        const vec3 n = cross(m.v[i[1]].p - m.v[i[0]].p, m.v[i[2]].p - m.v[i[0]].p), c = m.v[i[0]].p;
        if (dot(n, c - vec3{c.x * .7f, -.1f, 0}) > 0)
          for (uint32_t q : f) up[q] += n;
        if (f[0] == f[1] || f[1] == f[2] || f[2] == f[0]) continue;
        std::sort(f.begin(), f.end());
        if (seen.insert(f).second) face.push_back(f);
      }
      struct Side {
        uint32_t far_;
        int n;
      };
      std::map<uint64_t, Side> side;  // in order: a replay folds the same way
      for (size_t t = face0; t < face.size(); t++)
        for (int k = 0; k < 3; k++) {
          const uint32_t a = face[t][k], b = face[t][(k + 1) % 3], c = face[t][(k + 2) % 3];
          const auto r = side.try_emplace(pair(a, b), Side{c, 1});
          const float l = len(rest[a] - rest[b]);
          if (r.second)
            edge.push_back({a, b, l, l});
          else {
            r.first->second.n++;
            const float d = len(rest[c] - rest[r.first->second.far_]);
            if (d > h * .5f) fold.push_back({c, r.first->second.far_, d, d});
          }
        }
      for (auto &q : side)
        if (q.second.n == 1) rim[q.first >> 32] = rim[q.first & 0xffffffffu] = 1;
      // every corner rides on the field nearest to it
      Cells tri;
      for (uint32_t t = face0; t < face.size(); t++) tri[cellOf((rest[face[t][0]] + rest[face[t][1]] + rest[face[t][2]]) * (1 / 3.f), 13)].push_back(t);
      on.emplace_back(m.v.size());
      for (size_t i = 0; i < m.v.size(); i++) {
        Hang &q = on.back()[i];
        const vec3 p = m.v[i].p;
        float best = 9;
        for (int n = 0; n < 27; n++)
          if (const auto it = tri.find(cellOf(p, n)); it != tri.end())
            for (uint32_t t : it->second) {
              const auto &f = face[t];
              const vec3 w = closest(p, rest[f[0]], rest[f[1]], rest[f[2]]);
              const float d = len(rest[f[0]] * w.x + rest[f[1]] * w.y + rest[f[2]] * w.z - p);
              if (d < best) best = d, q = {{f[0], f[1], f[2]}, {w.x, w.y, w.z}};
            }
        if (best < 9) continue;
        uint32_t o = first;  // far from any field: the nearest corner of one
        for (uint32_t j = first; j < rest.size(); j++)
          if (len(rest[j] - p) < len(rest[o] - p)) o = j;
        q = {{o, o, o}, {1, 0, 0}};
      }
    }
    for (auto &n : up) n = dot(n, n) > 1e-12f ? norm(n) : vec3{0, 1, 0};
    // welded to the frame along the rims of a panel; the field between them is free
    hold.resize(rest.size());
    const float rimHold = .12f, field = .006f;
    for (size_t i = 0; i < rest.size(); i++) hold[i] = rim[i] ? rimHold : field;
    squeeze.assign(rest.size(), 0);
    x = goal = rest;
  }

  static float grain(vec3 p, float f) {  // smooth noise of about 1/f metres, -1..1: where the first ripple starts
    p = p * f;
    const vec3 i{floorf(p.x), floorf(p.y), floorf(p.z)}, u = p - i;
    auto h = [&](int a, int b, int c) {
      uint32_t s = (uint32_t)((int)i.x + a) * 73856093u ^ (uint32_t)((int)i.y + b) * 19349663u ^ (uint32_t)((int)i.z + c) * 83492791u;
      s = (s ^ s >> 13) * 1274126177u;
      return (float)((s ^ s >> 16) & 0xffff) / 32767.5f - 1;
    };
    auto e = [](float t) { return t * t * (3 - 2 * t); };
    float o = 0;
    for (int c = 0; c < 8; c++) o += h(c & 1, c >> 1 & 1, c >> 2) * (c & 1 ? e(u.x) : 1 - e(u.x)) * (c >> 1 & 1 ? e(u.y) : 1 - e(u.y)) * (c >> 2 ? e(u.z) : 1 - e(u.z));
    return o;
  }

  // Takes the skin from where it is to the shape the lattice has now. push: how far the body moved at a point of it (rest pose, body frame).
  template <class F>
  void press(F push, int steps, int rounds) {
    const float bend_ = .3f, least = .97f, seed = .3f, size = 2.2f;
    std::vector<vec3> to(rest.size());
    float most = 0;
    for (size_t i = 0; i < rest.size(); i++) to[i] = rest[i] + push(rest[i]), most = std::max(most, len(to[i] - goal[i]));
    if (most < .002f) return;
    std::vector<vec3> by(rest.size());
    for (size_t i = 0; i < rest.size(); i++) by[i] = (to[i] - goal[i]) / (float)steps;
    for (int s = 0; s < steps; s++) {
      for (size_t i = 0; i < x.size(); i++) goal[i] += by[i], x[i] += by[i];
      std::fill(squeeze.begin(), squeeze.end(), 0.f);
      for (auto &e : edge) {
        const float q = 1 - len(x[e.a] - x[e.b]) / e.len;
        if (q > 0) squeeze[e.a] = std::max(squeeze[e.a], q), squeeze[e.b] = std::max(squeeze[e.b], q);
      }
      // a squeezed field gives way to the outside, unevenly
      for (size_t i = 0; i < x.size(); i++)
        if (squeeze[i] > .002f)
          x[i] += up[i] * (std::min(squeeze[i], .1f) * (seed * grain(rest[i], size) + .05f));
      for (int r = 0; r < rounds; r++) {
        for (auto &e : edge) {
          const vec3 d = x[e.b] - x[e.a];
          const float l = len(d);
          if (l < 1e-6f) continue;
          const vec3 c = d * ((l - e.len) / l * .5f * (l > e.len ? .9f : .7f));
          x[e.a] += c, x[e.b] -= c;
        }
        for (auto &e : fold) {
          const vec3 d = x[e.b] - x[e.a];
          const float l = len(d);
          if (l < 1e-6f) continue;
          const vec3 c = d * ((l - e.len) / l * .5f * bend_);
          x[e.a] += c, x[e.b] -= c;
        }
        for (size_t i = 0; i < x.size(); i++) {
          x[i] += (goal[i] - x[i]) * hold[i];
          const float in = dot(x[i] - goal[i], up[i]);  // the engine and the frame are behind it
          if (in < -.09f) x[i] += up[i] * ((-.09f - in) * .5f);
        }
      }
      // steel that gave way stays that way: a crease keeps its angle, a stretched field its length
      for (auto &e : fold) {
        const float l = len(x[e.b] - x[e.a]), d = l - e.len;
        if (fabsf(d) > .012f * e.len0) e.len += d * .5f;
      }
      for (auto &e : edge) {
        const float l = len(x[e.b] - x[e.a]), d = l - e.len;
        if (fabsf(d) > .03f * e.len0) e.len = clampf(e.len + d * .12f, e.len0 * least, e.len0 * 1.15f);
      }
    }
  }

  // The meshes: the lattice as it is, and on it what the fields fold away from it. So where nothing folds, trim and seals stay on the paint to the hair.
  template <class F>
  void skin(F push) {
    std::vector<vec3> off(x.size());
    for (size_t i = 0; i < x.size(); i++) off[i] = (x[i] - goal[i]) * smooth(.004f, .016f, len(x[i] - goal[i]));
    for (size_t s = 0; s < out.size(); s++) {
      Mesh &m = out[s];
      for (size_t i = 0; i < m.v.size(); i++) {
        const Hang &q = on[s][i];
        vec3 d = push(was[s][i]);
        for (int k = 0; k < 3; k++) d += off[q.at[k]] * q.w[k];
        m.v[i].p = was[s][i] + d;
      }
      std::vector<vec3> n(m.v.size()), n0(m.v.size()), u(m.v.size()), u0(m.v.size());
      std::vector<int> c(m.v.size(), 0);
      for (size_t t = 0; t + 2 < m.i.size(); t += 3) {
        const uint32_t *i = &m.i[t];
        const vec3 a = cross(m.v[i[1]].p - m.v[i[0]].p, m.v[i[2]].p - m.v[i[0]].p), b = cross(was[s][i[1]] - was[s][i[0]], was[s][i[2]] - was[s][i[0]]);
        const vec3 ua = dot(a, a) > 1e-16f ? norm(a) : vec3{}, ub = dot(b, b) > 1e-16f ? norm(b) : vec3{};
        for (int k = 0; k < 3; k++) n[i[k]] += a, n0[i[k]] += b, u[i[k]] += ua, u0[i[k]] += ub, c[i[k]]++;
      }
      for (size_t i = 0; i < m.v.size(); i++) {  // the modelled normal, turned as its faces turned
        if (dot(n[i], n[i]) < 1e-14f || dot(n0[i], n0[i]) < 1e-14f) continue;
        m.v[i].n = norm(m.v[i].n + norm(n[i]) - norm(n0[i]));
        if (m.v[i].m[0] == M_CARPAINT) m.v[i].c[3] = (uint8_t)(255 - 250 * sat((len(u0[i]) - len(u[i])) / c[i] * 9));  // how sharp the crease is here: there the paint cracks
      }
    }
  }
};
