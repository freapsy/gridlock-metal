#pragma once
// Close-up meshes. Keep the original material islands intact, including every UV seam,
// and build the extra geometry once in the local frame of each animated part.
struct WeaponDetail {
  // The cut between two planes gets a narrow curved highlight. Adjacent triangles
  // can have different texture coordinates even on the same side of an edge.
  static void bevel(Mesh &m, const Bodies::Part &src, float width, float low, float end) {
    struct Corner {
      uint32_t side[3] = {};
      int count = 0;
      float radius = 0;
      vec3 sum;
    };
    std::unordered_map<uint64_t, uint32_t> at;
    std::vector<Corner> point;
    std::vector<uint32_t> id, face;
    for (uint32_t i = 0; i < m.v.size(); i++) {
      const auto &p = src.v[i].p;
      const uint64_t key = (uint16_t)p[0] | (uint64_t)(uint16_t)p[1] << 16 | (uint64_t)(uint16_t)p[2] << 32;
      const auto pos = at.emplace(key, (uint32_t)point.size());
      if (pos.second) {
        point.emplace_back();
        if (m.v[i].p.y > low && m.v[i].p.x < end) point.back().radius = width;
      }
      id.push_back(pos.first->second);
      Corner &c = point[id.back()];
      int j = 0;
      while (j < std::min(c.count, 3) && dot(m.v[c.side[j]].n, m.v[i].n) < .999f) j++;
      if (j == 3) c.radius = 0;
      else if (j == c.count) c.side[c.count++] = i, c.sum += m.v[i].n;
      face.push_back(j == 3 ? i : c.side[j]);
    }
    // Leave open boundaries, inside corners and very tight folds alone.
    std::unordered_map<uint64_t, std::pair<uint32_t,uint32_t>> edges;
    std::vector<std::array<uint32_t,4>> strips;
    for (size_t i = 0; i < m.i.size(); i += 3)
      for (int j = 0; j < 3; j++) {
        const uint32_t a = m.i[i+j], b = m.i[i+(j+1)%3], u = id[a], v = id[b];
        if (u == v) continue;
        Corner &c = point[u];
        const vec3 d = m.v[b].p - m.v[a].p;
        c.radius = std::min(c.radius, .22f * len(d));
        if (dot(d, c.sum) > .10f * len(d)) c.radius = 0;
        const uint64_t k = ((uint64_t)std::min(u,v) << 32) | std::max(u,v);
        auto e = edges.emplace(k, std::make_pair(a,b));
        if (e.second) continue;
        auto [p,q] = e.first->second;
        if (id[p] != v) c.radius = point[v].radius = 0;
        else if (face[a] != face[q] || face[b] != face[p]) strips.push_back({face[a],face[b],face[p],face[q]});
        edges.erase(e.first);
      }
    for (size_t i = 0; i < m.i.size(); i += 3) {
      // Keep sub-pixel slivers from folding over when their neighbours move.
      const uint32_t a=m.i[i], b=m.i[i+1], c=m.i[i+2];
      const vec3 u=m.v[b].p-m.v[a].p, v=m.v[c].p-m.v[a].p;
      if (len(cross(u,v)) < .12f*width*std::max({len(u),len(v),len(u-v)}))
        point[id[a]].radius = point[id[b]].radius = point[id[c]].radius = 0;
    }
    for (auto &e : edges) point[id[e.second.first]].radius = point[id[e.second.second]].radius = 0;
    for (uint32_t i = 0; i < m.v.size(); i++) {
      const Corner &c = point[id[i]];
      const vec3 n = m.v[face[i]].n;
      if (c.count > 1 && c.radius > 0) m.v[i].p -= (c.sum - n * dot(c.sum,n)) * c.radius;
    }
    MB b(&m);
    b.st = HeavyKit::F(0x454649, HeavyKit::STEEL, .39f, .52f);
    std::vector<uint32_t> rim(m.v.size(), UINT32_MAX);
    auto edge = [&](uint32_t i) {
      if (rim[i] == UINT32_MAX) {
        const Vtx v = m.v[i];
        const vec3 n = norm(v.n + point[id[i]].sum * .48f);
        rim[i] = b.vert(v.p, n, {v.p.x + v.p.z*.7f, v.p.y - v.p.z*.3f});
      }
      return rim[i];
    };
    for (auto &s : strips) {
      const bool a = point[id[s[0]]].radius > 0 && s[0] != s[3], b_ = point[id[s[1]]].radius > 0 && s[1] != s[2];
      if (a) HeavyKit::tri(b, edge(s[0]), edge(s[1]), edge(s[3]));
      if (b_) HeavyKit::tri(b, edge(s[1]), edge(s[2]), edge(s[3]));
    }
    for (const Corner &c : point)
      if (c.count == 3 && c.radius > 0) HeavyKit::tri(b, edge(c.side[0]), edge(c.side[1]), edge(c.side[2]));
  }

  static void inset(MB &b, vec3 at, vec3 out, float r, unsigned color) {
    b.st = HeavyKit::F(0x1b1b1c, HeavyKit::STEEL, .54f);
    b.cyl(at-out*.0004f, at+out*.00014f, r*1.35f, r*1.17f, 16);
    b.st = S(color, M_PLAIN, .42f, .045f);
    b.cyl(at+out*.00013f, at+out*.0002f, r, r*.94f, 16);
  }

  static void pistol(Mesh &m, int part) {
    MB b(&m);
    const Finish blue = HeavyKit::F(0x34363a, HeavyKit::STEEL, .43f, .27f);
    if (part == Bodies::GU_SLIDE) {
      // Open the notch a little so daylight remains either side of the front blade.
      for (Vtx &v : m.v)
        if (v.p.x < -.004f && v.p.y > .074f) {
          v.p.z *= 1.53f;
          if (v.p.y > .076f && fabsf(v.p.z) < .002f) v.p.z += copysignf(.00069f,v.p.z);
          v.p.y += (v.p.y-.074f)*.21f;
          v.n = norm(vec3{v.n.x, v.n.y/1.21f, v.n.z/1.53f});
        }
      for (float s : {-1.f,1.f}) {
        inset(b, {-.00765f,.07808f,s*.00443f}, norm(vec3{-1,-.34f,0}), .00090f, 0xe9e6d5);
        // Shallow flutes following the raked back of the slide.
        for (int i = 0; i < 7; i++) {
          const float x = -.029f + .00245f*i;
          b.st = blue;
          HeavyKit::slab(b, {{x,.0477f},{x+.0015f,.0477f},{x+.008f,.06265f},{x+.0065f,.06265f}},
                         .013f*s, .00051f, .00029f, .54f);
        }
      }
      // Recessed pin on the rounded cheek, offset to one side of the hammer.
      const vec3 axis = norm(vec3{-.78f,.51f,.35f}), pin{-.03288f,.05855f,.00540f};
      b.X = mTrans(pin)*mQuat(qaxis(norm(cross(vec3{1,0,0},axis)),acosf(axis.x)));
      b.st = HeavyKit::F(0x17181a,HeavyKit::STEEL,.55f);
      HeavyKit::lathe(b, {{-.00045f,.00216f},{.00017f,.00204f},{.00018f,.00142f},{.00012f,0}},0,0,20);
      b.st = HeavyKit::F(0x494b4e,HeavyKit::STEEL,.35f,.48f);
      HeavyKit::lathe(b, {{.00012f,.00152f},{.00036f,.00129f},{.00040f,0}},0,0,20);
    } else if (part == Bodies::GU_FRAME) {
      for (Vtx &v : m.v)
        if (v.p.x > .158f && v.p.y > .0713f) {
          v.p.z = (v.p.z+.00055f)*1.32f;
          v.p.y += (v.p.y-.0715f)*.28f;
          v.n = norm(vec3{v.n.x, v.n.y/1.28f, v.n.z/1.32f});
        }
      inset(b, {.16095f,.07722f,0}, norm(vec3{-1,.35f,0}), .00118f, 0xffc460);
    } else {
      b.st = blue;
      for (int i = -3; i <= 3; i++) {
        const float x = -.03675f + .001f*i, y = .0635f-.00011f*i*i;
        b.cyl({x,y,-.00175f}, {x,y,.00175f}, .00037f,.00037f,8);
      }
    }
  }

  static void ringSight(MB &b, bool pump) {
    // Chamfered front and back faces on the near aperture. Leave the existing
    // opening free, including the small amount of daylight under the bead.
    const float x = pump ? -.050f : -.062f, h = pump ? .120f : .127f, r = pump ? .0095f : .0092f;
    const Finish black = HeavyKit::F(0x25272a, HeavyKit::STEEL, .52f);
    const Finish edge = HeavyKit::F(0x393d42, HeavyKit::STEEL, .40f, .48f);
    b.st = black;
    HeavyKit::lathe(b, {{x-.0027f,r-.0009f},{x-.0027f,r+.0013f},{x-.0022f,r+.0020f},
                 {x+.0010f,r+.0020f},{x+.0021f,r+.0010f},{x+.0021f,r-.0010f},
                 {x+.0012f,r-.0021f},{x-.0016f,r-.0021f},{x-.0027f,r-.0009f}},h,0,40);
    b.st = edge;
    HeavyKit::lathe(b, {{x-.0025f,r-.0011f},{x-.0028f,r-.00065f},{x-.0028f,r-.00035f},
                 {x-.0025f,r-.00012f}},h,0,40);
    // Graduations at the sides of the rear sight and a fluted adjuster.
    for (float s : {-1.f,1.f}) {
      b.st = S(0xcbbfa6,M_PLAIN,.48f);
      b.box({x-.00276f,h,s*r}, {.00010f,.00029f,.00086f});
    }
    const float y = pump ? .108f : .1115f, z = pump ? .0115f : .0095f;
    b.st = black;
    b.cyl({x,y,0},{x,y,z+.001f},.003f,.003f,16);
    b.X = mTrans({x,y,z})*mQuat(qaxis({0,1,0},-PI/2));
    HeavyKit::lathe(b, {{-.001f,.0047f},{.0005f,.006f},{.0048f,.006f},{.0055f,.0052f},{.0055f,.0023f},
                  {.0050f,.0020f},{.0050f,0}},0,0,24);
    b.st = edge;
    for (int i=0;i<16;i++) {
      const vec2 p = MB::circle(16,i)*.00588f;
      b.cyl({.00045f,p.x,p.y},{.00485f,p.x,p.y},.00056f,.00056f,6);
    }
    b.X = {};
    if (!pump) {
      // Two recessed fasteners near the top of the rear cover.
      for (float side : {-1.f,1.f}) {
        b.st = black;
        HeavyKit::lathe(b, {{-.1127f,0},{-.1136f,.0027f},{-.1136f,.0039f},{-.1126f,.0044f}}, .087f, side*.010f,16);
        b.st = edge;
        HeavyKit::lathe(b, {{-.1145f,.0011f},{-.1144f,.0022f},{-.1135f,.0029f}}, .087f,side*.010f,16);
        b.st = black;
        b.cyl({-.11447f,.087f,side*.010f},{-.113f,.087f,side*.010f},.00115f,.00115f,6);
      }
    }
  }

  static void shells(MB &b) {
    // Star-shaped folds on the visible red caps in the spare-shell carrier.
    for (int k=0;k<5;k++) {
      const vec3 c{-.010f+.0205f*k,.09264f,-.0318f};
      b.X = mTrans(c)*mQuat(qaxis({0,0,1},PI/2));
      b.st = S(0x91211c,M_PLAIN,.56f);
      HeavyKit::lathe(b, {{-.00036f,.0083f},{.00018f,.0082f},{.00047f,.0078f},
                     {.00040f,.0071f},{-.00004f,.0068f}},0,0,20);
      for (int j=0;j<16;j++) {
        const float u = j*TAU/16+k*1.72f, v = u+TAU/16;
        const float a = j%2 ? .00033f : -.0001f, e = j%2 ? -.0001f : .00033f;
        const vec3 p{a,.0071f*cosf(u),.0071f*sinf(u)}, q{e,.0071f*cosf(v),.0071f*sinf(v)};
        b.st = S(j%2 ? 0xac2b20 : 0x941b19,M_PLAIN,.51f);
        b.quad({a,.0006f*cosf(u),.0006f*sinf(u)},p,q,{e,.0006f*cosf(v),.0006f*sinf(v)});
      }
    }
    b.X = {};
  }

  static void scope(MB &b) {
    b.st = HeavyKit::F(0x26282a, HeavyKit::STEEL, .50f);
    HeavyKit::lathe(b,{{.075f,.0072f},{.073f,.0072f},{.07245f,.0077f},{.07245f,.0095f},
                 {.0734f,.01015f},{.085f,.01015f},{.086f,.009f},{.086f,.0079f}}, .11592f,-.0005f,32);
    b.st = HeavyKit::F(0x393b3e,HeavyKit::STEEL,.37f,.54f);
    for (float x : {.075f,.078f,.081f})
      HeavyKit::lathe(b,{{x-.00075f,.010f},{x-.0004f,.01045f},{x+.0004f,.01045f},{x+.00075f,.010f}},.11592f,-.0005f,32);
  }

  static void place(Mesh &m, int part, const mat4 &x) {
    const auto &src = gBodies.gun[part];
    const bool pistolPart = part == Bodies::GU_SLIDE || part == Bodies::GU_FRAME || part == Bodies::GU_HAMMER;
    if (!pistolPart && part != Bodies::GU_PUMP && part != Bodies::GU_SMG && part != Bodies::GU_SCOPE)
      return Bodies::place(m,src,x);
    static Mesh cache[Bodies::GU_N];
    Mesh &local = cache[part];
    if (local.v.empty()) {
      Bodies::place(local,src,mat4{});
      MB b(&local);
      if (pistolPart) {
        bevel(local,src,.00048f,.045f,.18f);
        pistol(local,part);
      } else if (part == Bodies::GU_SCOPE) scope(b);
      else {
        ringSight(b,part==Bodies::GU_PUMP);
        if (part==Bodies::GU_PUMP) shells(b);
      }
    }
    HeavyKit::emit(m, local, x);
  }
};
