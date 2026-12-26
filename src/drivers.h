// ============================================================================
//  10. COMPUTER DRIVERS
//      Anyone chasing, fleeing or racing in a VM_SIM vehicle has a Pilot, which
//      works the same pedals as the player. Ordinary traffic runs on rails.
// ============================================================================

// Is every tile under a point built, so that a wheel finds the road there? Beyond the loaded city there are no decks, kerbs or walls.
static bool tileReady(vec3 p) {
  for (auto &t : W.tile)
    if (t->kind != TK_WATER && t->state != Tile::LIVE && p.x >= t->x0 && p.x <= t->x1 && p.z >= t->z0 && p.z <= t->z1) return false;
  return true;
}
// Can things appear or vanish at p without the player noticing? near: never closer than this.
static bool unseen(vec3 p, float near = 45) {
  vec3 e = hero.p + vec3{0, 2.2f, 0} - norm(flat(hero.look)) * 5.f, d = p + vec3{0, 1, 0} - e;
  float l = len(d);
  if (l < near) return false;
  if (l > 260 || dot(flat(d) / l, norm(flat(hero.look))) < .35f) return true;
  return !W.clear(e, p + vec3{0, 1.2f, 0}) && !W.clear(e, p + vec3{0, 3, 0});
}

// The road network for people who ignore one-way signs: every stretch can be driven both ways. A leg is 2 * road + direction, 0 along the points of the road
// and 1 against them.
struct Streets {
  struct Way {
    std::vector<vec3> p;
    std::vector<float> d;
    float hw, spd, len;
    int n0, n1;
    bool law[2], split;
  };
  std::vector<Way> way;
  std::vector<std::vector<int>> out;
  // Immutable routing view, built once in the same order as way and out.
  std::vector<gridlock_StreetRoad> routeRoads;
  std::vector<gridlock_StreetNode> routeNodes;
  std::vector<int> routeExits;
  std::vector<gridlock_StreetRecord> routeState;
  // One immutable polyline table for street projection, pursuit and roadblocks.
  struct RoadGeometry {
    std::vector<gridlock_PilotSpan> spans;
    std::vector<gridlock_PilotMark> marks;
  } geometry;
  void init() {
    if (!way.empty()) return;
    auto add = [&](std::vector<vec3> p, float hw, float spd, int a, int b, bool f, bool k, bool split) {
      Way w;
      w.p = std::move(p);
      w.d = {0};
      for (size_t i = 1; i < w.p.size(); i++) w.d.push_back(w.d.back() + len(w.p[i] - w.p[i - 1]));
      w.len = w.d.back();
      w.hw = hw;
      w.spd = spd;
      w.n0 = a;
      w.n1 = b;
      w.law[0] = f;
      w.law[1] = k;
      w.split = split;
      way.push_back(w);
    };
    for (const Road &r : gMap.road)
      add(r.p, r.hw, r.spd, r.n0, r.n1, !r.fwd.empty(), !r.back.empty(), !r.fwd.empty() && !r.back.empty() && (r.kind == RK_AVENUE || r.kind == RK_BRIDGE));
    {
      int a = gMap.grid[A10][47], b = gMap.grid[A9][47];
      add({gMap.node[a].p, gMap.node[b].p}, 5, 7, a, b, true, true, false);
    }  // the last one is the skaters' block, closed to traffic but open to a determined driver
    out.resize(gMap.node.size());
    for (int i = 0; i < (int)way.size(); i++) {
      out[way[i].n0].push_back(2 * i);
      out[way[i].n1].push_back(2 * i + 1);
    }
    size_t marks = 0;
    for (const auto &w : way) marks += w.p.size();
    geometry.spans.reserve(way.size());
    geometry.marks.reserve(marks);
    routeRoads.reserve(way.size());
    routeState.resize(2 * way.size());
    for (int i = 0; i < (int)way.size(); ++i) {
      const Way &w = way[i];
      geometry.spans.push_back({uint32_t(geometry.marks.size()), uint32_t(w.p.size()), w.hw});
      for (size_t j = 0; j < w.p.size(); ++j) {
        const auto &p = w.p[j];
        geometry.marks.push_back({{p.x, p.y, p.z}, w.d[j]});
      }
      vec3 a, b;
      at(2*i, 0, &a);
      at(2*i+1, 0, &b);
      routeRoads.push_back({w.len, w.spd, {w.n0, w.n1}, {{a.x,a.z}, {b.x,b.z}},
                            {w.law[0], w.law[1]}, w.split});
    }
    routeNodes.reserve(out.size());
    routeExits.reserve(2 * way.size());
    for (size_t i = 0; i < out.size(); ++i) {
      const auto &j = gMap.node[i];
      routeNodes.push_back({{j.p.x,j.p.y,j.p.z}, j.rx, j.rz, uint32_t(routeExits.size()), uint32_t(out[i].size())});
      routeExits.insert(routeExits.end(), out[i].begin(), out[i].end());
    }
  }
  vec3 at(int leg, float s, vec3 *dir = nullptr) const {
    const Way &w = way[leg >> 1];
    bool b = leg & 1;
    float u = clampf(b ? w.len - s : s, 0, w.len);
    size_t k = 1;
    while (k + 1 < w.p.size() && w.d[k] < u) k++;
    vec3 e = w.p[k] - w.p[k - 1];
    float l = std::max(1e-4f, w.d[k] - w.d[k - 1]);
    if (dir) *dir = norm(b ? -e : e);
    return w.p[k - 1] + e * ((u - w.d[k - 1]) / l);
  }
  int end(int leg) const { return leg & 1 ? way[leg >> 1].n0 : way[leg >> 1].n1; }
  // The lane index includes turns across junctions and uses the map's own bins.
  static gridlock_StreetProjection locate(vec3 p) {
    gridlock_StreetProjection q{{p.x, p.y, p.z}, -1, -1, 0};
    const int l = gMap.nearest(p, nullptr, {0, 0, 0}, true, 40);
    if (l >= 0) {
      const auto &lane = gMap.lane[l];
      if (lane.link) q.junction = lane.n0;
      else q.road = lane.road;
    }
    return q;
  }
  void project(gridlock_StreetProjection *queries, size_t count) const {
    bloodCall<grid_street_nearest>(queries, count, geometry.spans.data(), geometry.spans.size(),
        geometry.marks.data(), geometry.marks.size(), routeNodes.data(), routeNodes.size(),
        routeExits.data(), routeExits.size());
  }
  int nearest(vec3 p, float &s) const {
    if (way.empty()) return -1;
    auto q = locate(p);
    project(&q, 1);
    if (q.road >= 0) s = q.along;
    return q.road;
  }
  // Quickest way from a to b for someone heading along head: turn: seconds it costs to turn round. Gives the legs in order, and how far along the first and
  // last one it starts and ends.
  bool find(vec3 a, vec3 head, vec3 b, std::vector<int> &leg, float &s0, float &s1, float turn = 4.5f) {
    init();
    leg.clear();
    gridlock_StreetProjection pair[] = {locate(a), locate(b)};
    project(pair, 2);
    const int ra = pair[0].road, rb = pair[1].road;
    const float sa = pair[0].along, sb = pair[1].along;
    if (ra < 0 || rb < 0) return false;
    gridlock_StreetQuery query{{a.x,a.y,a.z}, {head.x,head.y,head.z}, ra, rb, sa, sb, turn, {}, {}, {}};
    // Keep interpolation on native polylines. Reverse distances can round
    // to a different segment at a bend, so sample each direction separately.
    for (int k = 0; k < 2; ++k) {
      vec3 d;
      at(2*ra+k, k ? way[ra].len-sa : sa, &d);
      query.initial[k] = {d.x,d.y,d.z};
      if (way[rb].split) {
        const vec3 p = at(2*rb+k, k ? way[rb].len-sb : sb, &d);
        query.tangent[k] = {d.x,d.z};
        query.offset[k] = {b.x-p.x,b.z-p.z};
      }
    }
    int path[400];
    const auto plan = bloodCall<grid_street_route>(&query, routeRoads.data(), routeRoads.size(),
        routeNodes.data(), routeNodes.size(), routeExits.data(), routeExits.size(),
        routeState.data(), routeState.size(), path, 400);
    if (plan.tail >= 0) { tail = plan.tail; s1 = plan.stop; }
    if (plan.count || plan.junction) s0 = plan.start;
    if (!plan.count) return false;
    leg.assign(path, path + plan.count);
    return true;
  }
  int tail = 0;
};
static Streets streets;

static float pilotRisk(int slot, vec3 &p,
                       vec3 &v);  // in the police module: person number slot for drivers to watch out for; returns his radius, 0 when there is nobody

struct Pilot : gridlock_PilotState {
  Pilot() : gridlock_PilotState{} { hold = 99; stop = 1e9f; }
  enum Way {
    GO,
    RAM,
    BESIDE,
    AHEAD,
    BEHIND
  };  // what to do with the goal when it is near: stop there, run into it, keep level with it, get in front of it and slow it down, or sit on its tail
  static constexpr float H = 4;  // metres between points of the path
  std::vector<vec3> path;
  size_t at = 0;
  void reset() {
    *this = Pilot();
  }  // again: seconds until it may look for another way; stuck: seconds without getting anywhere; back: seconds of reversing left
  std::vector<float> lim, lo, hi;
  vec3 to, from;
  int way = GO, prey = -1, shape = 0;
  float side = 1, frac = 0;
  bool direct = false, warp = true;
  vec3 fork;
  uint32_t gen =
      0;  // lim: speed each point can be taken at; lo, hi: room to the left (negative) and right of it. prey: vehicle being hunted, never dodged. side: which
          // side of it to keep, +1 its right. off: how far it swerves off its line now. hold: speed allowed by what is in front. stop: distance to a red light.
          // shut: a wall or something parked is in the way, and wall: for how many seconds. warp: may reappear elsewhere when hopelessly stuck out of sight

  // ---- what the vehicle can do ----
  using Can = gridlock_PilotGuide;
  static gridlock_PilotCar spec(const Vehicle &c) {
    const VehSpec &s = c.s();
    const BikeTune *bike = s.cls == VC_CAR ? nullptr : &BTUNE[bikeIdx(c.kind)];
    return {s.grip, s.mass, s.cgY, s.brake, gEnv.wet, s.vmax, s.half.x, s.half.z, s.axF - s.axR,
            CAR_G, bike ? BG * bike->turn : 0.f, bike ? bike->steer : s.steer, bike ? bike->lean : 0.f, bike != nullptr};
  }

  // ---- finding the way ----
  // Turns a rough line with room on both sides into points H apart that take the bends as wide as the room allows, and works out how fast each can be driven.
  struct Knot {
    vec3 p, n;
    float lo, hi, o;
  };
  void lay(std::vector<Knot> &k, const Can &q, float top, bool rude) {
    at = 0;
    frac = 0;
    path.clear();
    lo.clear();
    hi.clear();
    lim.clear();
    if (k.size() < 2) return;

    std::vector<gridlock_PilotKnot> knots;
    knots.reserve(k.size());
    for (const Knot &v : k)
      knots.push_back({{v.p.x, v.p.y, v.p.z}, {v.n.x, v.n.y, v.n.z}, v.lo, v.hi, v.o});

    // plan normally supplies a knot every six metres. For sparse input
    // Blood reports the exact size and keeps the optimised offsets for reuse.
    std::vector<gridlock_PilotSample> samples(2 * k.size());
    auto layLine = [&](bool retry) {
      return bloodCall<grid_pilot_lay>(knots.data(), knots.size(), samples.data(), samples.size(), &q, H, top, rude, retry);
    };
    const size_t n = layLine(false);
    if (n > samples.size()) {
      samples.resize(n);
      if (layLine(true) != n) std::abort();
    }
    if (rude)
      for (size_t i = 0; i < k.size(); ++i) k[i].o = knots[i].offset;
    path.reserve(n);
    lo.reserve(n);
    hi.reserve(n);
    lim.reserve(n);
    for (size_t i = 0; i < n; ++i) {
      const auto &s = samples[i];
      path.push_back({s.p.x, s.p.y, s.p.z});
      lo.push_back(s.lo);
      hi.push_back(s.hi);
      lim.push_back(s.limit);
    }
  }
  void plan(const Vehicle &c, vec3 goal, float top, bool rude, const Can &q) {
    vec3 f = flat(c.fwd());
    f = len(f) > .1f ? norm(f) : vec3{1, 0, 0};
    to = goal;
    from = c.p;
    const float speed = c.speed();
    const auto point = [](vec3 p) -> gridlock_DynamicsVec { return {p.x, p.y, p.z}; };
    gridlock_PilotPlan plan{point(c.p), point(f), point(goal), speed, q.wide, 0, 0, rude};

    static std::vector<int> leg;
    std::vector<gridlock_DynamicsVec> lanes;
    leg.clear();
    if (rude) {
      streets.find(c.p, speed > -2 ? f : -f, goal, leg, plan.start, plan.stop, q.half > 3 ? 40.f : 4.5f);
    } else {
      auto route = gMap.route(c.p, goal, f);
      lanes.reserve(route.size());
      for (vec3 p : route) lanes.push_back(point(p));
    }

    const auto &geometry = roadGeometry(rude);
    // Only on a new plan. The first call also measures long approaches
    // outside the road network, where the normal estimate can fall short.
    std::vector<gridlock_PilotKnot> knots(16 + leg.size()*24 + lanes.size()*2);
    auto build = [&] {
      return bloodCall<grid_pilot_plan>(&plan, leg.data(), leg.size(), streets.routeRoads.data(), streets.routeRoads.size(),
          geometry.spans.data(), geometry.spans.size(), geometry.marks.data(), geometry.marks.size(), lanes.data(), lanes.size(), knots.data(), knots.size());
    };
    auto range = build();
    if (range.end > knots.size()) {
      knots.resize(range.end);
      range = build();
      if (range.end != knots.size()) std::abort();
    }
    std::vector<Knot> z;
    z.reserve(range.end - range.first);
    for (size_t i = range.first; i < range.end; ++i) {
      const auto &k = knots[i];
      z.push_back({{k.p.x,k.p.y,k.p.z}, {k.normal.x,k.normal.y,k.normal.z}, k.lo, k.hi, k.offset});
    }
    lay(z, q, top, rude);
    again = 1.6f;
    shape = (int)path.size();
  }

  static const Streets::RoadGeometry &roadGeometry(bool) { return streets.geometry; }

  // ---- watching the road ----
  using Block = gridlock_PilotBlock;
  static gridlock_DynamicsVec sightPoint(vec3 p) { return {p.x, p.y, p.z}; }
  static vec3 sightVec(gridlock_DynamicsVec p) { return {p.x, p.y, p.z}; }
  gridlock_PilotTrack track(const Vehicle &c, vec3 f) const {
    return {sightPoint(c.p), sightPoint(f), sightPoint(fork), at, frac, H, direct};
  }
  // Read only the contiguous point storage during a synchronous call.
  const gridlock_DynamicsVec *trackData() const {
    using Point = gridlock_DynamicsVec;
    static_assert(std::is_standard_layout_v<vec3> && std::is_standard_layout_v<Point>);
    static_assert(sizeof(vec3) == sizeof(Point) && alignof(vec3) == alignof(Point));
    static_assert(offsetof(vec3, x) == offsetof(Point, x) && offsetof(vec3, y) == offsetof(Point, y) &&
                  offsetof(vec3, z) == offsetof(Point, z));
    static const Point empty{};
    return path.empty() ? &empty : reinterpret_cast<const Point *>(path.data());
  }
  vec3 line(const Vehicle &c, float s, vec3 &n) const {
    const auto t = track(c, direct || path.size() < 2 ? c.fwd() : vec3{});
    const auto point = bloodCall<grid_pilot_line>(&t, trackData(), path.size(), s);
    n = sightVec(point.normal);
    return sightVec(point.p);
  }
  static float walls(const gridlock_PilotFan &fan) {
    float b = 99;
    for (const auto *part : {&fan.first, &fan.second}) {
      if (!part->count) break;
      if (part->count > 5) std::abort();
      for (unsigned i = 0; i < part->count; ++i) {
        float t = W.ray(sightVec(part->origins[i]), sightVec(part->direction), part->length, true);
        if (t < part->length) b = std::min(b, part->distance + t);
      }
      if (b < 98) break;
    }
    return b;
  }
  void look(const Vehicle &c, const Can &q, bool rude, float v) {
    static Block bk[400];
    static std::vector<gridlock_PilotRisk> risks;
    risks.clear();
    vec3 f = c.fwd();
    const float far = clampf(v * (!rude ? 2.2f : q.two ? 2.1f : 1.6f) + 7, 10, 66);
    auto see = [&](vec3 p, vec3 w, float r, bool man) {
      risks.push_back({sightPoint(p), sightPoint(w), r, man});
    };
    for (auto &o : cars.v) {
      if (!o.on || o.id == c.id || o.id == prey) continue;
      vec3 d = o.p - c.p;
      if (fabsf(d.x) > far + 6 || fabsf(d.z) > far + 6 || fabsf(d.y) > 5 || dot(d, f) < -4) continue;
      const vec3 h = o.s().half;
      int e = h.x > 3 ? 4 : h.z < .5f ? 1 : 2;
      vec3 u = o.fwd();
      for (int i = 0; i < e; i++) see(o.p + u * (e > 1 ? (h.x - h.z * .8f) * (2.f * i / (e - 1) - 1) : 0.f), o.v, h.z, false);
    }
    for (int i = 0;; i++) {
      vec3 p, w;
      float r = pilotRisk(i, p, w);
      if (r < 0) break;
      if (r == 0 || fabsf(p.x - c.p.x) > far || fabsf(p.z - c.p.z) > far || dot(p - c.p, f) < 0) continue;
      see(p, w, r, true);
    }
    const auto t = track(c, f);
    const float empty = 0;
    const gridlock_PilotRisk none{};
    gridlock_PilotFan current{};
    const auto sweep = bloodCall<grid_pilot_watch>(&t, trackData(), path.size(), lo.empty() ? &empty : lo.data(), lo.size(),
                                                  hi.empty() ? &empty : hi.data(), hi.size(), &q, v, far, off,
                                                  risks.empty() ? &none : risks.data(), risks.size(), bk, 400, &current);
    const auto &eye = sweep.eye;
    const size_t n = sweep.rows;
    if (n > 400) std::abort();
    auto pick = bloodCall<grid_pilot_options>(&q, &eye, bk, n, off, walls(current));
    float distances[15];
    if (pick.count) {
      gridlock_PilotFan fans[15];
      if (!bloodCall<grid_pilot_fans>(&sweep, &pick, fans, 15)) std::abort();
      for (unsigned i = 0; i < pick.count; ++i) distances[i] = walls(fans[i]);
    }
    gridlock_PilotSignal light{};
    if (!rude) {
      float s;
      int l = gMap.nearest(c.p, &s, norm(flat(f)), true, 9);
      if (l >= 0 && !gMap.lane[l].link) {
        const Lane &lane = gMap.lane[l];
        Signal g = gMap.light(lane.n1, lane.phase, gTime);
        light = {lane.len - s, lane.spd, true, g == SG_GREEN, g == SG_YELLOW};
      }
    }
    if (!bloodCall<grid_pilot_scan>(static_cast<gridlock_PilotState *>(this), &q, &eye, bk, n,
                                    &pick, distances, pick.count, &light)) std::abort();
  }

  // Controls for this tick to get c to goal, by road while it is far and straight at it when it is near and in sight. top: m/s. rude: ignores lights and lanes,
  // cuts corners, and may ram.
  VehCtl drive(const Vehicle &c, vec3 goal, vec3 goalV, float top, bool rude, float dt) {
    if (gen != c.gen) {
      int w = way, p = prey;
      float s = side;
      bool wr = warp;
      reset();
      way = w;
      prey = p;
      side = s;
      warp = wr;
      gen = c.gen;
    }
    const auto car = spec(c);
    vec3 f = flat(c.fwd());
    f = len(f) > .1f ? norm(f) : vec3{1, 0, 0};
    const float v = c.speed(), a = fabsf(v);
    // where exactly to be, seen from the thing it hunts
    const float gv = len(flat(goalV));
    vec3 F = gv > 3 ? norm(flat(goalV)) : prey >= 0 ? norm(flat(cars.v[prey].fwd())) : norm(flat(goal - c.p) + vec3{1e-3f, 0, 0}), Rt{-F.z, 0, F.x}, g = goal;
    const float d = len(flat(goal - c.p)), along = dot(goal - c.p, F);
    auto *state = static_cast<gridlock_PilotState *>(this);
    const auto q = bloodCall<grid_pilot_begin>(state, &car, c.id, way, side, top, v, d, along, gv, rude, dt);
    rude = q.rude;
    top = q.top;
    g += F * q.lead + Rt * q.across + flat(goalV) * q.predict;
    if (q.survey) {
      vec3 e = g - c.p;
      float l = len(flat(e));
      direct = false;
      if (l < (way == GO ? 26 : 75) && fabsf(e.y) < std::max(2.5f, l * .16f)) {
        vec3 u = norm(e), r{-u.z, 0, u.x};
        direct = true;
        for (float o : {-1.f, 1.f})
          if (l > 4) direct &= W.ray(c.p + r * (o * q.wide * .8f) + vec3{0, .7f, 0}, u, l - 2.5f, false) >= l - 2.6f;
      }
      static gridlock_PilotBudget budget{-1.f, 0};
      const float drift = path.empty() ? 0.f : len(flat(path[std::min(at, path.size() - 1)] - c.p));
      const gridlock_PilotCourse course{gTime, way, direct, a, gv, l, len(flat(goal - to)), drift, at * H,
                                       path.size() < 2, at + 2 >= path.size()};
      const auto route = bloodCall<grid_pilot_route>(&budget, state, &course);
      fork = g;
      if (route.extend > 0) fork += F * route.extend;
      if (route.search) plan(c, goal, top, rude, q);
      look(c, q, rude, a);
    }
    off = damp(off, swerve, 5, dt);
    if (!path.empty()) {
      auto far = [&](size_t i) { return len(flat(path[i] - c.p)); };
      while (at + 2 < path.size() && far(at + 1) < far(at) + .01f) at++;
      vec3 e = flat(path[std::min(at + 1, path.size() - 1)] - path[at]);
      frac = clampf(dot(flat(c.p - path[at]), e) / std::max(.1f, dot(e, e)), -.5f, 1.2f);
      if (at > 0 && frac < 0) {
        at--;
        frac = clampf(frac + 1, 0, 1);
      }
    }
    // the wheel: bend towards a point on the line, further ahead the faster it goes
    vec3 n, p = line(c, q.reach, n) + n * off;
    vec3 l = c.local(p);
    if (q.two) {
      vec3 r{-f.z, 0, f.x}, e = p - c.p;
      l = {dot(e, f), 0, dot(e, r)};
    }
    const bool onPath = !direct && !path.empty();
    const float limit = onPath ? lim[std::min(path.size() - 1, at + (size_t)std::max(0.f, frac + a * .13f / H))] : 0.f;
    const gridlock_PilotRoad road{way, v, d, gv, along, dot(g - c.p, F), dot(goalV, F), l.x, l.z, limit, dt,
                                  direct || at + 6 > path.size(), onPath, warp};
    const auto action = bloodCall<grid_pilot_drive>(state, &car, &q, &road);
    if (action.check_rear) {
      vec3 r = -f;
      if (W.ray(c.p + vec3{0, .6f, 0} + r * q.half, r, 1.6f, true) < 1.6f) back = std::min(back, .1f);
    }
    if (action.replan) path.clear();
    if (action.rescue) rescue(c);
    VehCtl k;
    k.thr = action.thr;
    k.brk = action.brk;
    k.steer = action.steer;
    k.hand = action.hand;
    return k;
  }
  // Hopelessly wedged and nobody looking: the car turns up on the road nearby.
  bool rescue(const Vehicle &c) {
    if (!unseen(c.p)) return false;
    Vehicle &m = cars.v[c.id];
    std::vector<int> ln;
    gMap.around(c.p, 70, ln);
    for (int tries = 0; tries < 12 && !ln.empty(); tries++) {
      int l = ln[(size_t)(jams * 7 + tries * 13) % ln.size()];
      const Lane &q = gMap.lane[l];
      vec3 d, p = gMap.at(l, q.len * (.2f + .05f * tries), &d);
      if (fabsf(p.y - c.p.y) > 3 || !unseen(p) || !tileReady(p) || cars.nearest(p, 5, [&](const Vehicle &o) { return o.id != c.id; }) >= 0) continue;
      m.p = p + vec3{0, .05f, 0};
      m.q = qbasis(d, {0, 1, 0});
      m.v = m.w = {0, 0, 0};
      jams = 0;
      path.clear();
      again = 0;
      return true;
    }
    return false;
  }
};
