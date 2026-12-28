// ============================================================================
//  16. TRAFFIC
//     Who is on the road, where they appear and which of them are real cars.
//     How they drive is in 73a_drivers.inc, what is drawn in 73b_trafficdraw.inc.
// ============================================================================

// ---- the road, prepared ------------------------------------------------------
inline void Traffic::eval(int id, float s, vec3 &p, vec3 &d) const {
  const Lane &l = gMap.lane[id];
  const Geo &g = geo[id];
  if (g.line) {
    d = g.d;
    p = l.p[0] + d * s;
    return;
  }
  const int n = (int)l.p.size();
  int k = std::max(1, std::min(n - 1, 1 + (int)(s / l.len * (n - 1))));
  while (k > 1 && l.d[k - 1] > s) k--;
  while (k + 1 < n && l.d[k] < s) k++;
  const float h = l.d[k] - l.d[k - 1], u = (s - l.d[k - 1]) / h, u2 = u * u, u3 = u2 * u;
  const vec3 a = l.p[k - 1], b = l.p[k], ta = g.t[k - 1] * h, tb = g.t[k] * h;  // a smooth curve through the points, so that nobody turns in steps
  p = a * (2 * u3 - 3 * u2 + 1) + ta * (u3 - 2 * u2 + u) + b * (3 * u2 - 2 * u3) + tb * (u3 - u2);
  d = norm(a * (6 * u2 - 6 * u) + ta * (3 * u2 - 4 * u + 1) + b * (6 * u - 6 * u2) + tb * (3 * u2 - 2 * u));
}
// The point ds ahead of (or behind) the front axle, along the way this driver is going.
inline void Traffic::along(const Agent &a, float ds, vec3 &p, vec3 &d) const {
  float s = a.s + ds;
  int k = 0;
  if (s < 0) {
    int id = a.plan[0];
    for (int b : a.back) {
      if (b < 0) break;
      s += gMap.lane[b].len;
      id = b;
      if (s >= 0) break;
    }
    eval(id, std::max(s, 0.f), p, d);
    if (s < 0) p += d * s;
    return;
  }
  while (k < 3 && a.plan[k + 1] >= 0 && s > gMap.lane[a.plan[k]].len) s -= gMap.lane[a.plan[k++]].len;
  float L = gMap.lane[a.plan[k]].len;
  eval(a.plan[k], std::min(s, L), p, d);
  if (s > L) p += d * (s - L);
}
// One immutable geometry snapshot per survey of the global road map.
// Scratch storage is reused on the simulation thread. No Agent crosses the ABI.
struct NightTrafficMap {
  gridlock_BgBinMap grid{MAP_X0, MAP_Z0, RoadMap::BIN, RoadMap::BX, RoadMap::BZ};
  std::vector<uint64_t> bins;
  std::vector<int32_t> ids;
  std::vector<gridlock_BgAreaPoint> points;
  std::vector<gridlock_BgAreaLane> lanes;
  std::vector<gridlock_TrafficPath> paths;
  std::vector<int32_t> edges;
  std::vector<gridlock_TrafficKnot> knots;
  std::vector<uint8_t> seen;
  std::vector<gridlock_BgDemand> rows;
  gridlock_TrafficIndexKey keys[Traffic::AG]{};
  gridlock_TrafficRequest requests[Traffic::AG]{};
  gridlock_CityPass courtesy{};
  gridlock_TrafficAftermath contact[VEH_MAX]{};
  int32_t rank[Traffic::AG]{};
  std::vector<gridlock_TrafficObject> nearby;
  std::vector<int32_t> selected;  // grows only when the obstacle high-water mark changes
  // Borrow the contiguous elements, never the vector object or its capacity.
  static const gridlock_TrafficObstacle *obstacles(const std::vector<Traffic::Ob> &rows) {
    using A = Traffic::Ob;
    using B = gridlock_TrafficObstacle;
    using P = gridlock_DynamicsVec;
    static_assert(std::is_standard_layout_v<A> && std::is_standard_layout_v<B>);
    static_assert(std::is_trivially_copyable_v<A> && std::is_trivially_copyable_v<B>);
    static_assert(sizeof(vec3) == sizeof(P) && alignof(vec3) == alignof(P) && sizeof(int) == sizeof(int32_t));
    static_assert(offsetof(vec3,x) == offsetof(P,x) && offsetof(vec3,y) == offsetof(P,y) && offsetof(vec3,z) == offsetof(P,z));
    static_assert(sizeof(A) == sizeof(B) && alignof(A) == alignof(B));
    static_assert(offsetof(A,p) == offsetof(B,p) && offsetof(A,f) == offsetof(B,f) && offsetof(A,v) == offsetof(B,v) &&
                  offsetof(A,hx) == offsetof(B,hx) && offsetof(A,hz) == offsetof(B,hz) &&
                  offsetof(A,who) == offsetof(B,who) && offsetof(A,next) == offsetof(B,next));
    return reinterpret_cast<const B *>(rows.data());
  }
  gridlock_TrafficLook sight[25];
  size_t count = 0;
  static constexpr float stride = 2.3f;

  static gridlock_DynamicsVec point(vec3 v) { return {v.x, v.y, v.z}; }
  static gridlock_TrafficView view(const Traffic::Agent &a) {
    const auto &sp = VEH[a.kind];
    return {point(a.p), point(a.dir), sp.half.x, sp.half.z, sp.half.x - sp.axF,
            (sp.axF - sp.axR) * .8f, a.v, a.lat, stride, sp.cls != VC_CAR};
  }
  template<class Sample> void lookAhead(float length, Sample along) {
    count = 0;
    for (float x = 0; x < length && count < 25; x += stride) {
      vec3 p, d;
      along(x, p, d);
      sight[count++] = {point(p), point(d)};
    }
  }

  void publish(Traffic &t, vec3 c, const gridlock_BgCoverage &area) const {
    t.mid = c;
    t.actT = area.timer;
    t.act.resize(area.count);
    for (size_t j = 0; j < t.act.size(); ++j) t.act[j] = {rows[j].lane, rows[j].want};
  }
  void preparePaths(const std::vector<Traffic::Geo> &geo) {
    paths.clear();
    edges.clear();
    knots.clear();
    for (size_t i = 0; i < gMap.lane.size(); ++i) {
      const Lane &l = gMap.lane[i];
      const auto &g = geo[i];
      const size_t begin = knots.size();
      for (size_t j = 0; j < (g.line ? 1 : l.p.size()); ++j) {
        const auto p = l.p[j], d = g.line ? g.d : g.t[j];
        knots.push_back({{p.x, p.y, p.z}, {d.x, d.y, d.z}, l.d[j]});
      }
      paths.push_back({begin, knots.size(), l.len, l.turn, l.link, g.level, uint32_t(edges.size()), uint32_t(l.next.size())});
      edges.insert(edges.end(), l.next.begin(), l.next.end());
    }
  }
  void prepare(const std::vector<Traffic::Geo> &geo) {
    bins.assign(1, 0);
    ids.clear();
    for (const auto &bin : gMap.bin) {
      ids.insert(ids.end(), bin.begin(), bin.end());
      bins.push_back(ids.size());
    }
    lanes.clear();
    points.clear();
    for (size_t i = 0; i < gMap.lane.size(); ++i) {
      const Lane &l = gMap.lane[i];
      const size_t first = points.size();
      if (!l.link)
        for (auto p : l.p) points.push_back({p.x, p.z});
      const int ds = l.link || geo[i].shut ? 0 : districtAt(l.p[l.p.size()/2] + vec3{0, 5, 0});
      if (ds < 0 || ds >= 12) fprintf(stderr, "GRIDLOCK: no traffic density for district %d on lane %zu\n", ds, i);
      lanes.push_back({first, points.size(), l.len, l.link, ds, l.link ? 0 : int(gMap.road[l.road].kind),
                       l.link ? 0.f : gMap.road[l.road].hw, l.spd, geo[i].ease, geo[i].shut});
    }
    seen.resize(lanes.size());
    rows.resize(lanes.size());
  }
};
static NightTrafficMap nightTrafficMap;
// The whole road network is surveyed once. Keep the staging buffers local
// so later intersection checks and the permanent map share no scratch state.
static void nightSurveyGeometry(std::vector<Traffic::Geo> &geo) {
  size_t total = 0;
  for (const auto &l : gMap.lane) total += l.p.size();
  std::vector<gridlock_SurveyPoint> points;
  std::vector<gridlock_SurveyLane> lanes(geo.size());
  points.reserve(total);
  for (size_t i = 0; i < lanes.size(); ++i) {
    const Lane &l = gMap.lane[i];
    auto &row = lanes[i];
    row.first = points.size();
    for (size_t j = 0; j < l.p.size(); ++j)
      points.push_back({{NightTrafficMap::point(l.p[j]), {}, l.d[j]}, 0});
    row.end = points.size();
    row.speed = l.spd;
    row.incoming = l.link ? geo[i].from : -1;
    row.outgoing = l.link ? l.next[0] : -1;
    row.turn = l.turn;
  }
  bloodCall<grid_traffic_survey>(lanes.data(), lanes.size(), points.data(), points.size());
  for (size_t i = 0; i < lanes.size(); ++i) {
    const auto &row = lanes[i];
    auto &g = geo[i];
    g.d = {row.direction.x, row.direction.y, row.direction.z};
    g.line = row.line;
    g.level = row.level;
    g.pr = row.priority;
    g.vmin = row.minimum;
    g.t.resize(row.end - row.first);
    g.lim.resize(g.t.size());
    for (size_t j = 0; j < g.t.size(); ++j) {
      const auto &sample = points[row.first + j];
      const auto &d = sample.knot.d;
      g.t[j] = {d.x, d.y, d.z};
      g.lim[j] = sample.limit;
    }
  }
}

inline void Traffic::survey() {
  const int n = (int)gMap.lane.size();
  geo.assign(n, Geo());
  clash.assign(n, {});
  lo.assign(n, 0);
  hi.assign(n, 0);
  stops.assign(n, {});
  for (int i = 0; i < n; i++)
    if (!gMap.lane[i].link)
      for (int k : gMap.lane[i].next) geo[k].from = i;
  nightSurveyGeometry(geo);
  // All remaining survey passes share the same paths and incoming lanes.
  nightTrafficMap.preparePaths(geo);
  std::vector<gridlock_TurnJunction> nodes;
  std::vector<int32_t> incoming;
  for (const auto &node : gMap.node) {
    const size_t first = incoming.size();
    incoming.insert(incoming.end(), node.in.begin(), node.in.end());
    nodes.push_back({first, incoming.size(), NightTrafficMap::point(node.p)});
  }
  {
    const auto &map = nightTrafficMap;
    std::vector<gridlock_AccessRoad> roads;
    roads.reserve(gMap.road.size());
    for (const auto &road : gMap.road)
      roads.push_back({road.kind, road.n0, uint32_t(road.fwd.size()), uint32_t(road.back.size())});
    std::vector<gridlock_AccessLane> access(n);
    for (int i = 0; i < n; ++i) {
      const auto &l = gMap.lane[i];
      access[i] = {NightTrafficMap::point(geo[i].d), l.road, l.n0, l.n1, geo[i].ease, geo[i].shut};
    }
    bloodCall<grid_traffic_access>(access.data(), access.size(), roads.data(), roads.size(),
        nodes.data(), nodes.size(), incoming.data(), incoming.size(), map.paths.data(), map.paths.size(),
        map.edges.data(), map.edges.size(), map.knots.data(), map.knots.size(), RK_BROADWAY, RK_AVENUE);
    for (int i = 0; i < n; ++i) {
      geo[i].shut = access[i].shut;
      geo[i].ease = access[i].ease;
    }
  }
  {
    const auto &map = nightTrafficMap;
    std::vector<gridlock_ClashPath> paths;
    std::vector<gridlock_TrafficConflict> conflicts;
    for (const auto &node : gMap.node) {
      paths.clear();
      for (int a : node.in)
        for (int k : gMap.lane[a].next)
          if (!geo[k].shut) paths.push_back({map.paths[k], k, geo[k].from});
      if (paths.size() < 2) continue;
      conflicts.resize(paths.size() * (paths.size() - 1));
      const size_t count = bloodCall<grid_traffic_clash>(paths.data(), paths.size(), map.knots.data(), map.knots.size(),
                                                         conflicts.data(), conflicts.size());
      for (size_t i = 0; i < count; ++i) {
        const auto &c = conflicts[i];
        clash[c.lane].push_back({c.other, c.a0, c.a1, c.b0, c.b1, c.merge});
      }
    }
  }
  // Assign districts and densities after access checks. Only links can close
  // here, so no road density or district assignment needs recomputing.
  auto &map = nightTrafficMap;
  map.prepare(geo);
  std::vector<gridlock_TurnRule> rules(n);
  std::vector<gridlock_TrafficConflict> conflicts;
  for (int i = 0; i < n; ++i) {
    const Lane &l = gMap.lane[i];
    const size_t first = conflicts.size();
    for (const Clash &c : clash[i]) conflicts.push_back({i, c.o, c.a0, c.a1, c.b0, c.b1, c.merge});
    rules[i] = {first, conflicts.size(), geo[i].from, l.n0, l.phase, geo[i].early};
  }
  bloodCall<grid_traffic_restrictions>(rules.data(), rules.size(), conflicts.data(), conflicts.size(),
      nodes.data(), nodes.size(), incoming.data(), incoming.size(), map.paths.data(), map.paths.size(),
      map.edges.data(), map.edges.size(), map.knots.data(), map.knots.size(), map.lanes.data(), map.lanes.size(), RK_BROADWAY);
  for (int i = 0; i < n; ++i) {
    const auto &rule = rules[i];
    geo[i].shut = map.lanes[i].shut != 0;
    geo[i].early = rule.early;
    clash[i].resize(rule.end - rule.first);
    for (size_t j = rule.first; j < rule.end; ++j) {
      const auto &c = conflicts[j];
      clash[i][j - rule.first] = {c.other, c.a0, c.a1, c.b0, c.b1, c.merge};
    }
  }
}
inline void Traffic::init() {
  survey();
  const int nb = (int)gMap.block.size();
  std::vector<std::vector<Kit::Spot>> raw(nb);
  std::vector<std::vector<vec3>> shelter(nb);
  std::vector<std::vector<Kit::Item>> rack(nb);
  inParallel(nb, [&](int i) {
    const Block &b = gMap.block[i];
    Kit::kerbSpots(b, raw[i]);
    for (auto &q : Kit::furnish(b, Kit::plan(b)).item)
      if (q.kind == PR_SHELTER)
        shelter[i].push_back(q.p);
      else if (q.kind == PR_BIKERACK)
        rack[i].push_back(q);
  });
  for (auto &v : shelter)
    for (vec3 p : v) {
      float s = 0;
      int l = gMap.nearest(p, &s, {0, 0, 0}, false, 12);
      if (l >= 0 && gMap.lane[l].right < 0 && s > 14 && s < gMap.lane[l].len - 8) stops[l].push_back(s);
    }
  // The kerb bays and bike racks of one block share a random stream.
  static_assert(DS_HELLS == 0 && DS_THEATER == 1 && DS_MIDTOWN == 3 && DS_UPPER == 6 && DS_PIERS == 7 && A6 == 6);
  static_assert(VK_COMPACT == 2 && VK_SPORT == 3 && VK_MUSCLE == 4 && VK_SUV == 5 &&
                VK_CIVIC == 11 && VK_S2000 == 12 && VK_NSX == 13 && VK_PRELUDE == 14);
  std::vector<gridlock_KerbBay> bays, racks;
  std::vector<gridlock_KerbCar> placed;
  for (int i = 0; i < nb; ++i) {
    if (raw[i].empty() && rack[i].empty()) continue;
    const Block &b = gMap.block[i];
    const int ds = districtAt({(b.x0 + b.x1) * .5f, 0, (b.z0 + b.z1) * .5f});
    const gridlock_KerbBlock block{uint32_t(b.id), ds, b.i,
        NightTrafficMap::point(spot.empty() ? vec3{} : spot.back().p), !spot.empty(), !spot.empty() && spot.back().kind >= 0};
    bays.clear();
    racks.clear();
    for (const auto &k : raw[i]) bays.push_back({NightTrafficMap::point(k.p), k.yaw, k.want});
    for (const auto &k : rack[i]) racks.push_back({NightTrafficMap::point(k.p), k.yaw, 0});
    placed.resize(bays.size() + 2 * racks.size());
    const auto result = bloodCall<grid_traffic_kerb_init>(&block, bays.data(), bays.size(), racks.data(), racks.size(),
                                                          placed.data(), placed.size());
    for (size_t j = 0; j < result.count; ++j) {
      const auto &car = placed[j];
      Spot o;
      o.p = {car.p.x, car.p.y, car.p.z};
      o.yaw = car.yaw;
      o.kind = int8_t(car.kind);
      o.locked = car.locked;
      spot.push_back(o);
    }
  }
  // The West 46th meet, the three Ridge homes and all kerb colours
  // share one ordered pass, independent of the live garage RNG.
  {
    const gridlock_PaintSite site{avX(A10), stZ(46), {Ridge::homes[0], Ridge::homes[1], Ridge::homes[2]},
                                  Ridge::top, Ridge::front};
    std::vector<gridlock_PaintSpot> rows(spot.size() + 3);
    for (size_t j = 0; j < spot.size(); ++j) {
      const auto &o = spot[j];
      rows[j] = {{NightTrafficMap::point(o.p), o.yaw, o.kind, o.locked}, NightTrafficMap::point(o.col)};
    }
    bloodCall<grid_traffic_lineup>(&site, rows.data(), rows.size());
    deliveryBay=int(rows.size());
    rows.push_back(bloodCall<grid_deli_bay>());
    spot.resize(rows.size());
    for (size_t j = 0; j < rows.size(); ++j) {
      auto &o = spot[j];
      const auto &car = rows[j].car;
      o.p = {car.p.x, car.p.y, car.p.z};
      o.yaw = car.yaw;
      o.kind = int8_t(car.kind);
      o.locked = car.locked;
      const auto &col = rows[j].colour;
      o.col = {col.x, col.y, col.z};
    }
  }
  spotBin.assign(64 * 64, {});
  for (int i = 0; i < (int)spot.size(); i++)
    if (spot[i].kind >= 0) spotBin[((int)floorf(spot[i].p.x / 40) & 63) * 64 + ((int)floorf(spot[i].p.z / 40) & 63)].push_back(i);
  ag.assign(AG, Agent());
  cell.assign(1024, -1);
  rec.assign(FAR_N, {});
  recT.assign(FAR_N, -1e9f);
  ready = true;
}

// ---- who, where and how many -------------------------------------------------
// Cars per metre of lane at this hour. Midtown is slow all day and only thins out in the small hours; the theatres keep their streets busy until midnight.
inline float Traffic::density(int id) const {
  static_assert(DS_AIR == 12 && DS_RIVER == 11 && RK_STREET == 1 && RK_BROADWAY == 2);
  if (geo[id].shut) return 0;
  const Lane &l = gMap.lane[id];
  const Road &q = gMap.road[l.road];
  const int district = districtAt(l.p[l.p.size() / 2] + vec3{0, 5, 0});
  const float demand = bloodCall<grid_traffic_density>(district, q.kind, q.hw, l.spd, gEnv.hour, geo[id].ease, false);
  if (demand < 0) fprintf(stderr, "GRIDLOCK: no traffic density for district %d on lane %d\n", district, id);
  return demand;
}
inline int Traffic::kindFor(int id) {
  const Lane &l = gMap.lane[id];
  const Road &q = gMap.road[l.road];
  const int ds = districtAt(l.p[l.p.size() / 2] + vec3{0, 5, 0});
  const float h = gEnv.hour;
  static_assert(VK_N == 21 && VK_CAB == 0 && VK_SEDAN == 1 && VK_LIMO == 6 && VK_POLICE == 7 &&
                VK_VAN == 8 && VK_TRUCK == 9 && VK_BUS == 10 && VK_SPORTBIKE == 17 &&
                VK_CHOPPER == 18 && VK_SCOOTER == 19 && VK_BMX == 20);
  static_assert(DS_HELLS == 0 && DS_THEATER == 1 && DS_GARMENT == 2 && DS_MIDTOWN == 3 &&
                DS_TURTLE == 5 && DS_PIERS == 7 && DS_JERSEY == 9 && DS_BRIDGE == 10);
  static_assert(RK_AVENUE == 0 && RK_BRIDGE == 3 && RK_JERSEY == 4);
  const gridlock_TrafficLane lane{ds, q.kind, l.right, q.hw, l.spd, h, hero.heat, std::string(q.name) == "EAST RIVER DR"};
  gridlock_Rng state{r.s};
  const int chosen = bloodCall<grid_traffic_kind>(&state, &lane);
  r.s = state.s;
  return chosen;
}
// Could the player notice something appearing at p? Behind him, round a corner or beyond reach he could not.
inline bool Traffic::seen(vec3 p, float reach) {
  const vec3 eye = hero.mode == PM_BOARD ? cam.eye : mcam.eye, q = p + vec3{0, 1.2f, 0}, d = q - eye;
  const float L = len(d);
  if (L > reach) return false;
  if (L < 16) return true;
  float c = dot(d, flat(hero.look)) / (L * std::max(.05f, len(flat(hero.look))));
  if (player.lookBack) c = -c;
  if (c < .52f) return false;
  return W.clear(eye, q);
}
// Puts a new driver on a lane. open: even where the player can see it, for filling the streets at the start.
inline bool Traffic::put(int id, float s, bool open) {
  const int kind = kindFor(id);
  const VehSpec &sp = VEH[kind];
  const Lane &l = gMap.lane[id];
  const float back = sp.axF + sp.half.x;
  if (s < back + 2 || s > l.len - sp.half.x - 3) return false;
  vec3 p, d;
  eval(id, s - sp.axF, p, d);
  const float D = len(flat(p - hero.p));
  if (D < (open ? 13.f : 30.f)) return false;
  gridlock_SpaceBox boxes[AG + VEH_MAX];
  size_t used = 0;
  auto add = [&](vec3 q, const VehSpec &v) {
    boxes[used++] = {q.x, q.y, q.z, v.half.x, v.half.z};
  };
  int slot_ = -1;
  for (int i = 0; i < AG; ++i) {
    const Agent &o = ag[i];
    if (o.on) add(o.p, VEH[o.kind]);
    else if (slot_ < 0) slot_ = i;
  }
  if (slot_ < 0) return false;
  for (auto &c : cars.v)
    if (c.on && c.mode != VM_RAIL) add(c.p, c.s());
  if (!bloodCall<grid_traffic_spawn_clear>(p.x, p.y, p.z, d.x, d.y, d.z,
                                      sp.half.x, sp.half.z, boxes, used)) return false;
  if (!open && D < SIGHT && seen(p, SIGHT)) return false;
  // The ordered lane has at most AG entries. Only the first car ahead affects the gap.
  gridlock_GapCar laneCars[AG];
  size_t count = 0;
  for (int e = lo[id]; e < hi[id]; ++e) {
    const Agent &o = ag[ord[e]];
    laneCars[count++] = {o.s, o.v, rearOf(o), noseOf(o)};
    if (o.s > s) break;
  }
  const float go = bloodCall<grid_traffic_gap>(l.spd, l.len, s, sp.half.x, sp.axF, laneCars, count);
  if (go < 0.f) return false;
  Agent &a = ag[slot_];
  a = Agent();
  a.on = true;
  a.kind = (uint8_t)kind;
  a.gen = ++cars.gens;
  a.col = cars.paintFor(kind);
  a.drv = kind == VK_POLICE ? DR_COP : DR_CIVIL;
  a.at = tick;
  a.plan[0] = id;
  a.s = s;
  extend(a, 0);
  gridlock_Rng state{r.s};
  const auto profile = bloodCall<grid_traffic_driver>(&state, kind, sp.cls == VC_CAR, gEnv.hour, l.spd, go);
  r.s = state.s;
  a.rude = profile.rude;
  a.pace = profile.pace;
  a.head = profile.head;
  a.s0 = profile.gap;
  a.A = profile.acceleration;
  a.off = profile.off;
  a.vacant = profile.vacant;
  a.v = profile.speed;
  a.odo = profile.odo;
  a.mindT = profile.mind;
  stand(a);
  return true;
}
// Axles on the path, the body between them. Used when a car first appears or comes back to its lane from nowhere.
inline void Traffic::stand(Agent &a) {
  const VehSpec &sp = VEH[a.kind];
  vec3 d, e;
  along(a, 0, a.F, d);
  a.F += vec3{-d.z, 0, d.x} * a.lat;
  along(a, sp.axR - sp.axF, a.T, e);
  a.T += vec3{-e.z, 0, e.x} * a.lat;
  a.dir = norm(a.F - a.T);
  a.T = a.F - a.dir * (sp.axF - sp.axR);
  a.p = a.T - a.dir * sp.axR;
}
inline void Traffic::drop(Agent &a) {
  if (a.car >= 0 && slot[a.car] == a.gen && cars.v[a.car].on && cars.v[a.car].gen == a.gen) cars.remove(a.car);
  if (a.car >= 0) slot[a.car] = 0;
  a.on = false;
  a.car = -1;
}
inline void Traffic::release(int car) {
  for (auto &a : ag)
    if (a.on && a.car == car) {
      slot[car] = 0;
      a.on = false;
      a.car = -1;
      Vehicle &c = cars.v[car];
      if (c.mode == VM_RAIL) c.mode = VM_SIM;
      c.lane = -1;
      c.in = VehCtl();
    }
}
inline void Traffic::sweep(vec3 p, float R) {
  for (auto &a : ag)
    if (a.on && len(a.p - p) < R) drop(a);
}

// The player has been moved: start again around the new place, with queues at the lights as if it had always been there.
inline void Traffic::reset(vec3 c) {
  for (auto &hit : nightTrafficMap.contact) hit = {};
  // Preserve the driver's slot until drop() has checked its live generation.
  std::vector<gridlock_ResetClaim> claims;
  claims.reserve(AG + VEH_MAX);
  for (int i = 0; i < (int)ag.size(); ++i)
    if (ag[i].on) claims.push_back({i, ag[i].car, false, false, false, false});
  for (int i = 0; i < (int)spot.size(); ++i) {
    const int car = spot[i].car;
    if (car >= 0) claims.push_back({i, car, true, cars.v[car].on, false, false});
  }
  bloodCall<grid_traffic_reset>(hero.veh, slot, VEH_MAX, claims.data(), claims.size());
  for (const auto &claim : claims) {
    if (claim.parked) {
      if (claim.remove) cars.remove(claim.car);
      slot[claim.car] = 0;
      spot[claim.index].car = -1;
    } else if (claim.keep) {
      slot[claim.car] = 0;
      ag[claim.index].on = false;
    } else {
      drop(ag[claim.index]);
    }
  }
  last = c;
  mid = spotMid = {1e6f, 0, 0};
  act.clear();
  jam = 0;
  coverage(c);
  const auto &map = nightTrafficMap;
  constexpr int steps = 170;
  gridlock_WarmFrame frames[steps];
  std::vector<gridlock_WarmDemand> rows(act.size());
  const auto warm = bloodCall<grid_traffic_warm>(map.rows.data(), act.size(), map.paths.data(), map.paths.size(),
      streetShare, ease, gTime, rows.data(), rows.size(), frames, steps);
  for (int pass = 0; pass < warm.passes; ++pass)
    for (const auto &q : rows) {
      int count = q.whole + (r.f() < q.extra);
      while (count-- > 0) put(q.lane, r.r(q.start, q.finish), true);
    }
  for (int k = steps; k-- > 0;) {
    clock_ = frames[k].clock;
    obstacles();
    for (int i = 0; i < AG; ++i)
      if (ag[i].on) {
        think(i);
        move(i, warm.dt);
        if (i % 3 == frames[k].group) ponder(i, warm.ponder_dt);
      }
  }
  clock_ = gTime;
  for (auto &a : ag) {
    a.at = tick;
    a.wait = std::min(a.wait, warm.wait_cap);
  }
}
// The lanes in reach and how many cars each should carry. The road the player is on, and what he can look along, gets its full share.
inline void Traffic::coverage(vec3 c) {
  auto &m = nightTrafficMap;
  gridlock_BgCoverage state{{mid.x, mid.z}, actT, 0, 0};
  const gridlock_BgAreaPoint center{c.x, c.z};
  // step() has already advanced actT. reset() forces renewal via mid.
  if (!bloodCall<grid_background_coverage>(&state, &center, 0.f, gEnv.hour, SIGHT, uint64_t(AG), &m.grid,
       m.bins.data(), m.bins.size(), m.ids.data(), m.ids.size(), m.lanes.data(), m.lanes.size(),
       m.points.data(), m.points.size(), m.seen.data(), m.seen.size(), m.rows.data(), m.rows.size())) return;
  m.publish(*this, c, state);
}
inline void Traffic::refill(vec3 c) {
  // The published demand already reflects the district cap. Keep the RNG
  // draws interleaved with put(), whose failures can also consume draws.
  if (act.empty()) return;
  const auto &map = nightTrafficMap;
  const auto plan = bloodCall<grid_street_capacity>(map.rows.data(), act.size(), map.paths.data(), map.paths.size(),
                                                    streetShare, ease, jam, hero.heat);
  for (int k = 0; k < 4 && ord.size() < plan.limit; k++) {
    const Act &q = act[r.i((int)act.size())];
    const float L = gMap.lane[q.lane].len, n = (float)(hi[q.lane] - lo[q.lane]);
    if (n + r.f() > q.want * L * plan.share) continue;
    float held = 0;
    int stopped=0;
    for (int e = lo[q.lane]; e < hi[q.lane]; e++) {
      const auto &driver=ag[ord[e]];
      held+=driver.wait;
      stopped+=driver.v<.65f && driver.slow>3.5f && driver.quiet<=0;
    }
    if (queued(stopped,(int)n,held)) continue;
    if (put(q.lane, r.r(4, L - 4), false)) {
      sort();
      break;
    }
  }
  Agent &a = ag[tick % AG];
  if (!a.on || a.st != T_DRIVE) return;
  if (a.car >= 0 && (cars.v[a.car].mission || cars.v[a.car].stolen)) return;
  // put() may have filled this exact slot. Sample the live agent and ranges.
  const gridlock_StreetSample sample{a.p.x - c.x, a.p.z - c.z, a.wait, a.slow, a.plan[0], int(ord.size())};
  const auto decision = bloodCall<grid_street_departure>(&plan, &sample, GONE, map.paths.data(), map.paths.size(),
                                                         lo.data(), lo.size(), hi.data(), hi.size());
  jam = decision.jam;
  if (decision.distant) {
    drop(a);
    return;
  }
  for (int i = 0; i < decision.checks; ++i)
    if (!seen(a.p)) {
      drop(a);
      break;
    }
}

// ---- the tick ----------------------------------------------------------------
// One pass over slots in their original order. Only the tick snapshot
// updates merge requests, obstacles and coverage. Mid-tick sorts leave them
// untouched (spawn, lane change, or a return from crash physics).
static void nightTrafficIndex(Traffic &t, bool snapshot) {
  auto &m = nightTrafficMap;
  const auto n = size_t(Traffic::AG);
  if (snapshot) t.ob.clear();
  for (size_t i = 0; i < n; ++i) {
    const auto &a = t.ag[i];
    auto &key = m.keys[i];
    if (!a.on || a.st != Traffic::T_DRIVE) {
      key.lane = -1;
      continue;
    }
    key.lane = a.plan[0];
    key.pos = a.s;
    if (!snapshot) continue;
    const auto &sp = VEH[a.kind];
    key.ask = a.askLane;
    key.wait = a.wait;
    key.rear = sp.axF + sp.half.x;
    t.ob.push_back({a.p, a.dir, a.dir * a.v, sp.half.x, sp.half.z, int(i), -1});
  }
  gridlock_TrafficIndexState batch{};
  batch.count = t.ord.size();
  batch.touched = t.touched.size();
  batch.area.mid = {t.mid.x, t.mid.z};
  batch.area.timer = t.actT;
  batch.center = {t.last.x, t.last.z};
  batch.hour = gEnv.hour;
  batch.sight = Traffic::SIGHT;
  batch.snapshot = snapshot;
  // Extend the live ranges before lending them. No vector mutates while lent.
  t.ord.resize(n);
  t.touched.resize(n);
  bloodCall<grid_traffic_index>(&batch, m.keys, n, t.ord.data(), n, m.rank, n,
      t.lo.data(), t.lo.size(), t.hi.data(), t.hi.size(), t.touched.data(), n,
      m.requests, n, &m.grid, m.bins.data(), m.bins.size(), m.ids.data(), m.ids.size(),
      m.lanes.data(), m.lanes.size(), m.points.data(), m.points.size(),
      m.seen.data(), m.seen.size(), m.rows.data(), m.rows.size());
  t.ord.resize(batch.count);
  t.touched.resize(batch.touched);
  if (!snapshot) return;
  if (batch.renewed) m.publish(t, t.last, batch.area);
  t.asks.clear();
  for (size_t i = 0; i < batch.requests; ++i) {
    const auto &q = m.requests[i];
    if (q.lane < 0) {
      auto &a = t.ag[q.slot];
      a.askLane = -1;
      a.asked = 0;
    } else {
      t.asks.push_back({q.lane, q.slot, q.pos});
    }
  }
}
inline void Traffic::sort() {
  nightTrafficIndex(*this, false);
}
// Everything a driver must not run into, hashed by place.
inline void Traffic::obstacles() {
  nightTrafficIndex(*this, true);
  const size_t drivers = ob.size();
  for (const auto &c : cars.v)
    if (c.on && c.mode != VM_RAIL) ob.push_back({c.p, c.fwd(), c.v, c.s().half.x, c.s().half.z, c.id, -1});

  // Keep the large obstacle records in place. Only headings and speeds
  // need scratch storage, reused across snapshots and warm-up ticks.
  static thread_local std::vector<gridlock_StreetHeading> people;
  people.clear();
  if (recd.count) {
    const Snap &s = recd.at(recd.count - 1);
    people.reserve(NPC_N + 1);
    for (int i = 0; i < NPC_N; i++) {
      const NpcS &n = s.npc[i];
      if (n.id < 0 || n.pose == PK_DRIVE || n.pose == PK_ENTER) continue;
      people.push_back({n.yaw, n.speed, i});
      ob.push_back({n.p});
    }
  }
  if (!hero.riding() && hero.mode != PM_SWIM) {
    people.push_back({hero.yaw, 0, -1});
    ob.push_back({hero.p, {}, hero.v});
  }
  // NightTrafficMap::obstacles checks the layout of these same rows.
  auto *rows = reinterpret_cast<gridlock_TrafficObstacle *>(ob.data());
  bloodCall<grid_street_obstacles>(rows, ob.size(), drivers, people.data(), people.size(), cell.data(), cell.size());
}
inline void Traffic::step(float dt, vec3 c) {
  if (!ready) init();
  tick++;
  clock_ = gTime;
  actT -= dt;
  if (len(flat(c - last)) > 60) reset(c);
  last = c;
  hear(c);
  static thread_local gridlock_TickDriver drivers[AG];
  static thread_local gridlock_TickTask tasks[AG];
  size_t live = 0;
  for (int i = 0; i < AG; ++i) {
    const Agent &a = ag[i];
    if (!a.on) continue;
    auto &d = drivers[live++];
    d = {a.at, i, a.st == T_DRIVE, a.car >= 0};
    if (a.car < 0) continue;
    const auto &v = cars.v[a.car];
    d.generation = a.gen;
    d.vehicle_gen = v.gen;
    d.present = v.on;
    d.player = v.driver == DR_PLAYER;
    d.stolen = v.stolen;
    d.mission = v.mission;
    d.rail = v.mode == VM_RAIL;
  }
  const auto plan = bloodCall<grid_traffic_tick>(tick, dt, drivers, live, tasks, AG);
  // Ownership and collision changes must be visible to the obstacle index.
  if (plan.changes)
    for (size_t j = 0; j < plan.count; ++j) {
      const auto &task = tasks[j];
      Agent &a = ag[task.agent];
      if (task.release) {
        slot[a.car] = 0;
        if (task.stray) stray.push_back({a.car, a.gen, gTime});
        a.on = false;
      } else if (task.hit) {
        a.st = T_HIT;
        a.tm = a.wait = 0;
      }
    }
  obstacles();
  for (size_t j = 0; j < plan.count; ++j) {
    const auto &task = tasks[j];
    const int i = task.agent;
    Agent &a = ag[i];
    if (!a.on) continue;
    if (task.crash) {
      crashed(i, dt);
      continue;
    }
    if (task.think) think(i);
    move(i, task.dt);
    if (task.sync) sync(i, dt);
    // move may drop a driver. Timestamp and ponder use the live result.
    if (a.car >= 0 || task.due) a.at = tick;
    if (task.ponder && a.on) ponder(i, plan.ponder_dt);
  }
  refill(c);
  if (plan.promote) {
    promote(c);
    record();
  }
  if (plan.parked) parked(c);
}

// ---- which of them are real --------------------------------------------------
// The nearest drivers hold slots in `cars`. Either side of the border looks the same, so this may happen in plain sight.
inline void Traffic::promote(vec3 c) {
  static thread_local gridlock_TrafficPresence drivers[AG];
  static thread_local gridlock_TrafficVehicle pool[VEH_MAX];
  static thread_local gridlock_TrafficPriority order[AG];
  size_t live = 0;
  for (int i = 0; i < AG; ++i) {
    const Agent &a = ag[i];
    if (a.on) drivers[live++] = {{a.p.x, a.p.y, a.p.z}, i, a.car, a.st == T_DRIVE};
  }
  if (!live) return;
  for (int i = 0; i < VEH_MAX; ++i) {
    const Vehicle &v = cars.v[i];
    pool[i] = {v.on ? slot[v.id] : 0u, v.on, v.health, v.dent, v.broken, v.driver};
  }
  const gridlock_TrafficPool input{{c.x, c.y, c.z}, {hero.v.x, hero.v.y, hero.v.z}, KEEP, kerb};
  const auto count = bloodCall<grid_traffic_promote>(&input, drivers, live, pool, VEH_MAX, order, AG);
  for (size_t j = 0; j < count; ++j) {
    const auto &entry = order[j];
    Agent &a = ag[entry.agent];
    if (entry.release) {
      slot[a.car] = 0;
      cars.remove(a.car);
      a.car = -1;
    } else if (entry.drop_if_hidden && !seen(a.p)) {
      drop(a);
    }
  }
  // The host now knows which protected cars are visible and which removals
  // actually succeeded. A spawn consumes exactly one free slot.
  int available = -KEEP;
  for (const auto &v : cars.v) available += !v.on;
  for (size_t j = 0; j < count && available > 0; ++j) {
    const auto &entry = order[j];
    if (!entry.spawn) continue;
    Agent &a = ag[entry.agent];
    if (a.at != tick) {
      move(entry.agent, (tick - a.at) * DT);
      a.at = tick;
    }
    int i = cars.spawn(a.kind, a.p, atan2f(a.dir.z, a.dir.x), VM_RAIL, a.col);
    if (i < 0) break;
    --available;
    Vehicle &v = cars.v[i];
    v.gen = a.gen;
    v.driver = a.drv;
    v.engine = VEH[a.kind].cls != VC_BICYCLE;
    a.car = i;
    slot[i] = a.gen;
    for (int k = 0; k < 4; k++) v.spin[k] = a.odo / axleOf(v.kind, k > 1).R, v.contact[k] = true;
    sync(entry.agent, DT);
  }
}
// The kerb. A space keeps its car; when somebody drives it away the space stays empty for a while.
inline void Traffic::adopt() {  // spaces off the street become known when their tile first comes in, and stay
  for (const Kit::Stand &q : W.stand) {
    auto &bin = spotBin[((int)floorf(q.p.x / 40) & 63) * 64 + ((int)floorf(q.p.z / 40) & 63)];
    bool known = false;
    for (int i : bin) known |= len(spot[i].p - q.p) < 1;
    if (known) continue;
    static const int8_t KIND[] = {VK_SEDAN, VK_COMPACT, VK_SEDAN, VK_SUV, VK_CIVIC, VK_MUSCLE, VK_COMPACT, VK_PRELUDE};
    const uint32_t h = (uint32_t)(int)(q.p.x * 13) * 2654435761u ^ (uint32_t)(int)(q.p.z * 7) * 40503u;
    Spot o;
    o.p = q.p, o.yaw = q.yaw, o.kind = q.kind == 4 ? (int8_t)VK_TRUCK : q.kind == 3 ? (int8_t)VK_VAN : KIND[h >> 13 & 7], o.locked = h >> 17 & 1, o.col = rgb(q.tint);
    bin.push_back((int)spot.size());
    spot.push_back(o);
    spotMid = {1e6f, 0, 0};
  }
  W.stand.clear();
}
inline void Traffic::parked(vec3 c) {
  adopt();
  if (len(flat(c - spotMid)) > 9) {
    spotMid = c;
    near_.clear();
    for (int a = -7; a <= 7; a++)
      for (int b = -7; b <= 7; b++)
        for (int i : spotBin[(((int)floorf(c.x / 40) + a) & 63) * 64 + (((int)floorf(c.z / 40) + b) & 63)])
          if (len(flat(spot[i].p - c)) < 262) near_.push_back(i);
  }
  // Preserve the spot IDs used for generation checks and deterministic ties.
  // Only entries in near_ are populated or read during this pass.
  static thread_local std::vector<gridlock_TrafficBay> bays;
  static thread_local std::vector<gridlock_TrafficPriority> order;
  static thread_local gridlock_TrafficParkCar pool[VEH_MAX];
  bays.resize(spot.size());
  order.resize(near_.size());
  auto point = [](vec3 p) -> gridlock_DynamicsVec { return {p.x, p.y, p.z}; };
  for (int id : near_) {
    const Spot &k = spot[id];
    const vec3 h = VEH[k.kind].half;
    bays[id] = {point(k.p), k.yaw, h.x, h.z, k.gone, k.car, 0, 0};
  }
  for (int i = 0; i < VEH_MAX; ++i) {
    const Vehicle &v = cars.v[i];
    if (!v.on) {
      pool[i].on = 0;
      continue;
    }
    const vec3 h = v.s().half;
    pool[i] = {point(v.p), point(v.v), {-v.q.x, -v.q.y, -v.q.z}, v.q.w, h.x, h.z, v.health,
               v.gen, slot[v.id], 1, v.mode == VM_PARKED, v.mode == VM_SIM, v.driver, v.dent, v.stolen, v.mission};
  }
  gridlock_TrafficParking state{point(c), point(hero.p), point(hero.v), gTime, KEEP, PARKED,
      hero.veh, player.target, hero.riding(), 0};
  const auto count = bloodCall<grid_traffic_park>(&state, near_.data(), near_.size(), bays.data(), bays.size(),
                                                  pool, VEH_MAX, order.data(), order.size());
  kerb = state.kerb;
  for (int id : near_) {
    if (!bays[id].detach) continue;
    Spot &k = spot[id];
    slot[k.car] = 0;
    if (bays[id].stray) stray.push_back({k.car, cars.v[k.car].gen, gTime});
    k.car = -1;
    k.gone = gTime;
  }
  for (size_t j = 0; j < count; ++j) {
    if (!order[j].release) continue;
    Spot &k = spot[order[j].agent];
    slot[k.car] = 0;
    cars.remove(k.car);
    k.car = -1;
  }
  for (size_t j = 0; j < count; ++j) {
    if (!order[j].spawn) continue;
    const int id = order[j].agent;
    Spot &k = spot[id];
    const int i = cars.spawn(k.kind, k.p, k.yaw, VM_PARKED, k.col);
    if (i < 0) break;
    cars.v[i].gen = PARKED + id;
    cars.v[i].locked = k.locked;
    k.car = i;
    slot[i] = PARKED + id;
  }
  // what was ours once and stands about: taken away when nobody can see it any more
  for (size_t i = 0; i < stray.size();) {
    Vehicle &v = cars.v[stray[i].car];
    if (!v.on || v.gen != stray[i].gen) {
      stray[i] = stray.back();
      stray.pop_back();
      continue;
    }
    if (v.driver == DR_PLAYER || v.mission || stray[i].car == hero.veh || player.target == stray[i].car) {
      stray[i].t = gTime;
      i++;
      continue;
    }
    const float d = len(flat(v.p - c)), t = gTime - stray[i].t;
    if (v.driver == DR_NONE && !v.stolen && !v.wrecked && t > 14 && d < 120 && hero.heat <= 0 && dot(v.v, v.v) < .1f && v.health > .35f &&
        (v.s().cls != VC_CAR || v.up().y > .6f) && len(v.p - hero.p) > 4 && fetch(v.id)) {
      stray[i] = stray.back();
      stray.pop_back();
      continue;
    }
    const bool own = v.stolen && !v.wrecked, many = stray.size() > (own ? 14u : v.wrecked ? 4u : 8u);
    if (v.driver <= DR_CIVIL &&
        ((own ? d > 260 && t > 90 : d > 110 && t > 6) || (many && (own ? d > 110 : d > 22) &&
                                                          t > (own         ? 90
                                                               : v.wrecked ? 15
                                                                           : 40))) &&
        !seen(v.p)) {
      cars.remove(stray[i].car);
      stray[i] = stray.back();
      stray.pop_back();
      continue;
    }
    i++;
  }
}
// ---- how they drive ----------------------------------------------------------
// think() looks at the road ahead and asks for an acceleration, move() carries it out, ponder() takes the slower decisions: lanes, stops, horns.

static const float HANDS[VK_N] = {1, 1, 1.12f, 1, 1, 1, .8f, 1, .95f, .82f, .72f, 1.16f, 1.18f, 1.18f, 1.12f, 1.18f, .92f, 1.25f, 1.15f, 1.15f, 1.15f};  // how briskly each kind takes a bend

inline int Traffic::pick(const Agent &a, int id) {
  Agent query = a;
  query.plan[2] = id;
  extend(query, 2);
  return query.plan[3];
}

inline void Traffic::extend(Agent &a, int from) {
  const auto &map = nightTrafficMap;
  gridlock_Rng state{r.s};
  const gridlock_RouteDriver driver{a.kind, a.panic, a.fear.x, a.fear.z};
  const int invalid = bloodCall<grid_traffic_plan>(&state, &driver, gEnv.hour, a.plan, 4, from,
      map.paths.data(), map.paths.size(), map.edges.data(), map.edges.size(), map.lanes.data(), map.lanes.size(),
      map.points.data(), map.points.size(), lo.data(), lo.size(), hi.data(), hi.size());
  r.s = state.s;
  if (invalid >= 0) fprintf(stderr, "GRIDLOCK: no traffic density for outgoing lane %d\n", invalid);
}

// Whatever lies near the next `reach` metres of the way.
inline void Traffic::gather_(const Agent &a, float reach) {
  auto &map = nightTrafficMap;
  map.nearby.clear();
  if (ob.empty()) return;
  if (map.selected.size() < ob.size()) map.selected.resize(ob.size());
  const auto &mid = map.sight[map.count / 2].p;
  const auto count = bloodCall<grid_traffic_near>(&mid, reach, map.obstacles(ob), ob.size(),
      cell.data(), cell.size(), map.selected.data(), map.selected.size());
  for (size_t j = 0; j < count; ++j) {
    const Ob &o = ob[map.selected[j]];
    // These can change between drivers, unlike the geometry of the tick.
    const Agent *driver = o.who >= 0 && o.who < AG ? &ag[o.who] : nullptr;
    if (driver && driver->gen == a.gen) continue;
    map.nearby.push_back({map.point(o.p), map.point(o.f), map.point(o.v), o.hx, o.hz, o.who,
                          driver && driver->halt != H_NONE, driver && driver->quiet > 0});
  }
}
static inline float swing(const Traffic::Agent &a) {
  return 3 + 1.5f * (VEH[a.kind].axF - VEH[a.kind].axR);
}  // clear road needed in front to get round something
// Room in front of the bumper (way 1) or behind the car (way -1), straight along the body.
inline float Traffic::space(const Agent &a, int me, float way, int *who) const {
  if (ob.empty()) return 20;
  const auto view = NightTrafficMap::view(a);
  const auto result = bloodCall<grid_traffic_space>(&view, me, a.car, way, NightTrafficMap::obstacles(ob), ob.size());
  if (who && result.who >= 0) *who = result.who;
  return result.room;
}
// Ordered slices are scratch storage only. No driver state is mirrored between ticks.
inline float Traffic::junction(Agent &a, float &hold) {
  static_assert(SG_GREEN == 0 && SG_YELLOW == 1 && SG_RED == 2);
  const int now_ = a.plan[0];
  const Lane &l = gMap.lane[now_];
  const VehSpec &sp = VEH[a.kind];
  const float nose = sp.half.x - sp.axF, end = l.len - a.s;
  const int lk = l.link ? now_ : a.plan[1];
  const float line = end - nose - a.off - (l.link ? 0 : geo[now_].early);
  // Only collect traffic in the driver's braking horizon.
  if (lk >= 0 && !l.link && line > a.v * a.v * .25f + a.v * 1.5f + 9) return 99;
  static thread_local std::vector<gridlock_FlowConflict> zones;
  static thread_local std::vector<gridlock_FlowPeer> peers;
  static thread_local std::vector<float> queue;
  zones.clear();
  peers.clear();
  queue.clear();
  gridlock_FlowJunction view{};
  view.v = a.v;
  if (lk < 0) {
    view.dead_end = true;
    view.line = end - nose - 1;
    return bloodCall<grid_flow_junction>(&view, hold, queue.data(), queue.size(), zones.data(), zones.size(), peers.data(), peers.size()).best;
  }
  const Lane &q = gMap.lane[lk];
  const Junction &j = gMap.node[q.n0];
  const bool before = !l.link && end - nose > .15f;
  view = {l.link ? -a.s : end, line, nose, sp.half.x*2, a.v, a.A, a.head, a.s0, a.wait, a.rude,
          geo[lk].pr, geo[lk].vmin, INF, 0, a.ticket, gMap.light(q.n0,q.phase,clock_), q.turn,
          before, l.link, j.signal, a.panic>0 || (a.lights & VL_SIREN) || a.clear>0, a.give>0, false, a.run};
  if (before) {
    const int ex = q.next[0];
    if (lo[ex] < hi[ex]) {
      const auto &o = ag[ord[lo[ex]]];
      view.room = o.s - rearOf(o);
      view.leaving = o.v;
      for (int e : j.in)
        for (int k : gMap.lane[e].next)
          if (gMap.lane[k].next[0] == ex)
            for (int i = lo[k]; i < hi[k]; ++i) queue.push_back(VEH[ag[ord[i]].kind].half.x * 2);
    }
  }
  for (const Clash &c : clash[lk]) {
    const Lane &o = gMap.lane[c.o];
    const int from = geo[c.o].from;
    auto append = [&](const Agent &x) {
      peers.push_back({x.s, rearOf(x), noseOf(x), x.v, x.wait, x.cd[0], x.foe, x.ticket,
                       x.gen == a.gen, x.foe >= 0 && x.foe < AG && &ag[x.foe] == &a, x.plan[1] == c.o});
    };
    const auto first = (uint32_t)peers.size();
    for (int i = lo[c.o]; i < hi[c.o]; ++i) append(ag[ord[i]]);
    const auto incoming = (uint32_t)peers.size();
    for (int i = hi[from]-1; i >= lo[from]; --i) append(ag[ord[i]]);
    zones.push_back({c.a0, c.a1, c.b0, c.b1, gMap.lane[from].len, geo[c.o].pr, first, incoming,
                     (uint32_t)peers.size(), c.merge, o.link && o.phase != q.phase,
                     j.signal && gMap.light(q.n0,o.phase,clock_) == SG_RED});
  }
  const auto decision = bloodCall<grid_flow_junction>(&view, hold, queue.data(), queue.size(), zones.data(), zones.size(),
                                                       peers.data(), peers.size());
  a.why = (char)decision.why;
  a.run = decision.running;
  hold = decision.hold;
  return decision.best;
}
inline void Traffic::think(int i) {
  Agent &a = ag[i];
  const VehSpec &sp = VEH[a.kind];
  const Lane &l = gMap.lane[a.plan[0]];
  const Geo &g = geo[a.plan[0]];
  const float nose = sp.half.x - sp.axF, v = a.v, end = l.len - a.s;
  const bool two = sp.cls != VC_CAR;
  auto &map = nightTrafficMap;
  const float reach = clampf(v * v * .2f + v * 1.1f + 8, 10, 50);
  map.lookAhead(reach + nose, [&](float x, vec3 &p, vec3 &d) { along(a, x, p, d); });
  gather_(a, reach);
  int foe = -1;
  float hold = INF, gap = INF, vl = 0;
  // the car ahead on this lane and the next ones
  {
    float off = 0;
    const float hw = sp.half.z;
    const int rank = nightTrafficMap.rank[i];
    const int lane = a.plan[0];
    // A previous move can have advanced the driver beyond the indexed lane.
    int k = 0, e = (rank >= lo[lane] && rank < hi[lane] && ord[rank] == i ? rank : hi[lane]) + 1;
    for (; k < 4 && a.plan[k] >= 0 && off - a.s < 90; k++) {
      const int id = a.plan[k];
      if (k) e = lo[id];
      bool found = false;
      for (; e < hi[id]; e++) {
        const Agent &o = ag[ord[e]];
        if (&o == &a) continue;
        const float side = hw + VEH[o.kind].half.z + .12f;
        if (fabsf(o.lat - a.lat) > side && fabsf(o.latT - a.latT) > side) continue;
        const float d = off + o.s - rearOf(o) - a.s - nose;
        if (d < -1) continue;
        gap = d;
        vl = o.v;
        foe = ord[e];
        found = true;
        break;
      }
      if (found) break;
      off += gMap.lane[id].len;
    }
  }
  a.cd[0] = gap;
  static thread_local std::vector<gridlock_FlowMerge> merges;
  merges.clear();
  for (const Ask &q : asks)
    if (q.lane == a.plan[0] && q.who != i) merges.push_back({q.s - a.s - nose, 0, true});
  for (int id : g.over)
    for (int e = lo[id]; e < hi[id]; e++) {  // another road runs across this one at a flat angle: who is ahead goes first
      const Agent &o = ag[ord[e]];
      const vec3 q = o.F - a.F, rt{-a.dir.z, 0, a.dir.x};
      const float x = dot(q, a.dir), z = dot(q, rt);
      if (x < 0 || x > 40 || fabsf(z) > sp.half.z + VEH[o.kind].half.z + 1 + std::max(0.f, x - 6) * .12f || z * dot(o.dir, rt) > 0) continue;
      const float d = x - rearOf(o) - nose;
      merges.push_back({d, o.v, false});
    }
  // Check all offsets against the same ordered set of nearby objects.
  const Road &rd = gMap.road[l.road];
  const auto &of = rd.fwd.size() > size_t(l.idx) ? rd.fwd : rd.back;
  const float middle = l.link || size_t(l.idx) >= of.size() ? 0.f : of[l.idx];
  const float curb = rd.hw - (rd.kind == RK_BRIDGE || l.spd > 16 ? .5f : 2.35f);
  gridlock_TrafficAvoid avoid{a.latT, a.mindT, a.wait, INF, middle, curb, l.left >= 0, l.right >= 0,
      !rd.back.empty(), !l.link && end > 24 && l.phase >= 0, a.halt != H_NONE, false};
  const int k = l.link ? 1 : 2, lk = a.plan[k+1];
  float next_light = INF;
  if (lk >= 0 && gMap.lane[lk].link && gMap.light(gMap.lane[lk].n0, gMap.lane[lk].phase, clock_) != SG_GREEN) {
    next_light = end - nose - a.off - (a.plan[k] >= 0 ? geo[a.plan[k]].early : 0);
    for (int e = 1; e <= k; ++e) next_light += a.plan[e] >= 0 ? gMap.lane[a.plan[e]].len : 0;
  }
  const float jn = junction(a, hold);
  a.cd[1] = hold;
  gridlock_FlowRoad roads[3];
  int count = 0;
  for (int e = 1; e < 4 && a.plan[e] >= 0; ++e) {
    const auto &road = gMap.lane[a.plan[e]];
    const auto &shape = geo[a.plan[e]];
    roads[count++] = {road.spd, shape.vmin, road.len, shape.line};
  }
  auto quiet = [&](int id) { return id >= 0 && id < AG && ag[id].quiet > 0; };
  const gridlock_FlowDrive observation{
      v, a.A, a.head, a.s0, l.spd, a.pace, HANDS[a.kind], a.rude, a.s, end, gap, vl, INF, 0,
      a.age - a.lastBack, swing(a), next_light, jn, hold, a.haltS - a.s, a.latT - a.lat, a.quiet, foe, -1,
      a.panic > 0, a.way > 0, a.clear > 0, a.limp, gEnv.wet > .4f, two, foe >= 0 && ag[foe].halt != H_NONE,
      quiet(foe), false, a.halt != H_NONE && a.haltLane == a.plan[0]};
  const auto view = map.view(a);
  const auto command = bloodCall<grid_traffic_decide>(&avoid, &view, map.nearby.data(), map.nearby.size(),
      map.sight, map.count, &observation, l.d.data(), g.line ? 0 : l.d.size(),
      g.lim.data(), g.line ? 0 : g.lim.size(), roads, count, merges.data(), merges.size());
  a.latT = avoid.target;
  a.mindT = avoid.mind;
  a.shut = avoid.blocked;
  a.cd[2] = avoid.gap;
  a.quiet = command.quiet;
  a.foe = command.foe;
  a.want = command.want;
}

inline void Traffic::move(int i, float dt) {
  Agent &a = ag[i];
  const VehSpec &sp = VEH[a.kind];
  const auto &map = nightTrafficMap;
  static_assert(VC_CAR == 0 && VC_MOTO == 1 && VC_BICYCLE == 2 && H_NONE == 0 && H_BUS == 1);
  static_assert(VL_LEFT == 4 && VL_RIGHT == 8 && VL_HEAD == 1 && VL_BRAKE == 2 && VL_HORN == 64 && VL_TAXI == 256 && VL_REVERSE == 16);
  const gridlock_TrafficStep step{dt, a.want, sp.axF - sp.axR, sp.axR, sp.steer, a.haltS, a.haltLat,
      sp.cls, a.shut, a.rude < .9f, a.limp, gEnv.lamps() || gEnv.rain > .3f, a.vacant};
  auto xyz = [](vec3 p) -> gridlock_DynamicsVec { return {p.x, p.y, p.z}; };
  auto native = [](gridlock_DynamicsVec p) -> vec3 { return {p.x, p.y, p.z}; };
  gridlock_TrafficMove x{
      {a.age, a.quiet, a.panic, a.way, a.clear, a.give, a.honk, a.sigT, a.mindT,
       a.wait, a.slow, a.back_, a.v, a.acc, a.s, a.odo},
      {a.lat, a.latV, a.latT, a.haltT, a.sigT, a.sig, a.lights, a.late, false},
      xyz(a.F), xyz(a.T), xyz(a.p), xyz(a.dir), a.steer, a.dive, a.diveV, a.roll,
      {a.plan[0], a.plan[1], a.plan[2], a.plan[3]}, {a.back[0], a.back[1]}, a.halt, a.haltLane};

  gridlock_TrafficRouting route{{r.s}, {a.kind, a.panic, a.fear.x, a.fear.z}, gEnv.hour, tickets, a.ticket, a.run, -1};
  const bool live = bloodCall<grid_traffic_move>(&x, &step, &route, map.paths.data(), map.paths.size(),
      map.knots.data(), map.knots.size(), map.edges.data(), map.edges.size(), map.lanes.data(), map.lanes.size(),
      map.points.data(), map.points.size(), lo.data(), lo.size(), hi.data(), hi.size());
  if (route.invalid >= 0) fprintf(stderr, "GRIDLOCK: no traffic density for outgoing lane %d\n", route.invalid);
  r.s = route.rng.s;
  tickets = route.tickets;
  a.ticket = route.ticket;
  a.run = route.running;
  a.s = x.m.position;
  a.v = x.m.v;
  a.panic = x.m.panic;
  for (int k = 0; k < 4; ++k) a.plan[k] = x.plan[k];
  for (int k = 0; k < 2; ++k) a.back[k] = x.back[k];
  a.age = x.m.age;
  a.quiet = x.m.quiet;
  a.way = x.m.way;
  a.clear = x.m.clear;
  a.give = x.m.give;
  a.honk = x.m.honk;
  a.mindT = x.m.mind;
  a.wait = x.m.waiting;
  a.slow = x.m.slow;
  a.back_ = x.m.reverse_left;
  a.acc = x.m.accel;
  a.odo = x.m.odometer;
  a.halt = Halt(x.halt);
  a.haltLane = x.stop_lane;
  a.lat = x.g.position;
  a.latV = x.g.velocity;
  a.latT = x.g.target;
  a.haltT = x.g.stop_time;
  a.sigT = x.g.signal_time;
  a.sig = x.g.signal;
  a.lights = x.g.lights;
  a.late = x.g.braking;
  a.F = native(x.front);
  a.T = native(x.tail);
  a.p = native(x.centre);
  a.dir = native(x.dir);
  a.steer = x.steer;
  a.dive = x.dive;
  a.diveV = x.dive_rate;
  a.roll = x.roll;
  if (!live) drop(a);
}
// The event batch has already drawn the driver's cooldown. Apply the
// global audio limiter and enqueue the horn in the usual host order.
static void nightTrafficSound(Traffic &t, Traffic::Agent &a, float loud) {
  if (t.clock_ < gTime - .001f || (gTime - t.hornAt < .16f && gTime >= t.hornAt)) return;
  t.hornAt = gTime;
  static const float P[VK_N] = {1, .94f, 1.22f, 1.05f, .86f, .9f, .92f, 1, .97f, .72f, .66f, 1.12f, 1.08f, 1.02f, .98f, .98f, .88f, 1.3f, 1.05f, 1.55f, 1};
  noiseAt(a.kind == VK_BMX ? SX_BELL : SX_HORN, a.p + vec3{0, 1, 0}, loud, P[a.kind] * lerp(.96f, 1.04f, (a.gen & 31) / 31.f));
  if (a.kind != VK_BMX) gEvents.push(EV_HORN, a.p, 1, a.car, a.drv);
}

// Hands the agent's state to its vehicle.
inline void Traffic::sync(int i, float dt) {
  Agent &a = ag[i];
  if (!a.on || a.car < 0) return;
  Vehicle &c = cars.v[a.car];
  const VehSpec &sp = VEH[a.kind];
  static_assert(H_GOODS == 3 && DR_NONE == -1);
  const bool level = geo[a.plan[0]].level;
  auto ground = [level](vec3 p) {
    return level ? p.y : W.ground(p.x, p.z, p.y + .5f).y;
  };
  const gridlock_TrafficPose pose{NightTrafficMap::point(a.F), NightTrafficMap::point(a.T),
      ground(a.F), ground(a.T), a.dive, a.roll, a.s, a.v, a.back_, a.acc, a.A, a.halt, a.haltT, a.drv};
  applyPose(c,pose,dt,a.steer,a.plan[0],a.lights);
}
inline void Traffic::applyPose(Vehicle &c,const gridlock_TrafficPose &pose,float dt,float steer,int lane,int lights) {
  const VehSpec &sp=c.s();
  const gridlock_TrafficChassis chassis{sp.axF, sp.axR, sp.track, suspTravel(c.kind), SUSP_REST,
      axleOf(c.kind, false).R, axleOf(c.kind, true).R, sp.cls == VC_CAR, c.kind == VK_BUS || c.kind == VK_TRUCK};
  gridlock_TrafficBody body{};
  for (int w = 0; w < 4; ++w) body.spin[w] = c.spin[w];
  body.rpm = c.rpm;
  bloodCall<grid_traffic_sync>(&body, &pose, &chassis, dt);

  c.p = {body.centre.x, body.centre.y, body.centre.z};
  c.q = {body.rotation.x, body.rotation.y, body.rotation.z, body.rotation.w};
  c.v = {body.velocity.x, body.velocity.y, body.velocity.z};
  c.w = {};
  c.steer = steer;
  c.in = VehCtl();
  c.lane = lane;
  c.laneS = body.lane_position;
  c.lights = lights;
  c.driver = body.driver;
  c.thr = body.throttle;
  c.idle = 0;
  for (int w = 0; w < 4; ++w) {
    c.susp[w] = body.suspension[w];
    c.wv[w] = body.wheel_speed[w];
    c.spin[w] = body.spin[w];
    c.slip[w] = 0;
  }
  c.gear = body.gear;
  c.rpm = body.rpm;
}

// ---- decisions ---------------------------------------------------------------
inline void Traffic::blow(Agent &a, float loud) {
  if (a.honk > 0) return;
  a.honk = r.r(.35f, .75f);
  nightTrafficSound(*this, a, loud);
}
// Moves over to lane `to` when that is worth `gain` m/s2 and nobody is in the way.
inline bool Traffic::change(int i, int to, float gain) {
  if (geo[to].shut) return false;
  Agent &a = ag[i];
  const VehSpec &sp = VEH[a.kind];
  const Lane &l = gMap.lane[to];
  float s = a.s;
  vec3 p, d;
  for (int k = 0; k < 2; k++) {
    eval(to, clampf(s, 0, l.len), p, d);
    s += dot(a.F - p, d);
  }
  const float nose = noseOf(a), rear = rearOf(a);
  if (s < rear + 1 || s > l.len - 8) return false;
  eval(to, s, p, d);
  const float side = dot(a.F - p, vec3{-d.z, 0, d.x});
  if (fabsf(side) > 5) return false;
  float ahead = INF, va = 0;
  for (int e = lo[to]; e < hi[to]; e++) {
    const Agent &o = ag[ord[e]];
    const float f = o.s - rearOf(o) - s - nose, b = s - rear - o.s - noseOf(o);
    if (f < 1.2f && b < 1.2f) return false;
    if (o.s > s && f < ahead) ahead = f, va = o.v;
    if (o.s <= s && b < 2 + o.v * .5f + std::max(0.f, o.v - a.v) * (a.wait > 5 ? .8f : 1.7f)) return false;
  }
  for (int id : geo[to].over)
    for (int e = lo[id]; e < hi[id]; e++) {
      const Agent &o = ag[ord[e]];
      const vec3 q = o.F - p;
      const float x = dot(q, d), z = dot(q, vec3{-d.z, 0, d.x});
      if (&o != &a && fabsf(z) < sp.half.z + VEH[o.kind].half.z + .7f && x < nose + rearOf(o) + 1.5f && x > -rear - noseOf(o) - 1.5f - o.v * .6f) return false;
    }
  const float lead = a.foe >= 0 && a.foe < 1000 ? ag[a.foe].v : 0;
  auto &map = nightTrafficMap;
  map.lookAhead(26.f, [&](float x, vec3 &position, vec3 &dir) { along(a, x, position, dir); });
  gather_(a, 26);
  const auto view = map.view(a);
  const gridlock_TrafficShift shift{map.point(p), map.point(d), side, rear, a.cd[0], a.cd[2], lead,
      ahead, va, a.A, a.head, a.s0, gain, a.foe >= 0};
  if (!bloodCall<grid_traffic_shift>(&shift, &view, map.nearby.data(), map.nearby.size(), map.sight, map.count))
    return false;
  const bool right = to == gMap.lane[a.plan[0]].right;
  a.plan[0] = to;
  a.askLane = -1;
  a.asked = 0;
  a.s = s;
  a.lat = side;
  a.latT = 0;
  a.back[0] = a.back[1] = -1;
  extend(a, 0);
  a.sig = right ? VL_RIGHT : VL_LEFT;
  a.sigT = a.rude > .8f ? 0 : 2.2f;
  a.mindT = r.r(3, 7) * (1.3f - a.rude);
  a.run = false;
  sort();
  return true;
}
inline void Traffic::ponder(int i, float dt) {
  Agent &a = ag[i];
  const Lane &l = gMap.lane[a.plan[0]];
  const bool car = VEH[a.kind].cls == VC_CAR, real = clock_ >= gTime - .001f;
  const float end = l.len - a.s, near = len(a.p - hero.p);
  if (!l.link && a.halt == H_NONE && end > 26 && a.panic <= 0 && a.way <= 0) {  // reasons to stop at the kerb
    static_assert(H_NONE == 0 && H_BUS == 1 && H_FARE == 2 && H_GOODS == 3);
    const auto &list = stops[a.plan[0]];
    const bool goods = a.kind == VK_VAN || a.kind == VK_TRUCK;
    if ((a.kind == VK_BUS && !list.empty()) || a.kind == VK_CAB || goods) {
      const Road &rd = gMap.road[l.road];
      const gridlock_BgKerb input{a.kind, a.s, a.v, a.age, dt, gEnv.hour, l.len, l.spd,
          l.left, l.right, rd.kind, l.phase, VEH[a.kind].axF, rd.hw, a.kind == VK_BUS ? rd.fwd[l.idx] : 0.f};
      int occupied = 0;
      if (goods && l.right < 0 && l.left >= 0 && l.spd < 16 && a.age > 5 && gEnv.hour > 6 && gEnv.hour < 21)
        for (const auto &o : ag)
          if (o.on && o.halt == H_GOODS) {
            occupied += len(o.p - a.p) < 90 ? 9 : 1;
            if (occupied >= 6) break;
          }
      gridlock_Rng state{r.s};
      const auto visit = bloodCall<grid_traffic_kerb>(&state, &input, list.data(), list.size(), occupied);
      r.s = state.s;
      if (visit.halt >= 0) a.haltS = visit.at;
      if (visit.halt == H_NONE && a.kind == VK_CAB) a.haltLane = -1;
      if (visit.halt > 0) {
        a.halt = static_cast<Halt>(visit.halt);
        a.haltLane = a.plan[0];
        a.haltT = visit.duration;
        a.haltLat = visit.offset;
        if (a.halt == H_FARE) a.vacant = !a.vacant;
      }
    }
  }
  const Agent *leader = a.foe >= 0 && a.foe < AG ? &ag[a.foe] : nullptr;
  const int halt = leader ? int(leader->halt) : H_NONE;
  if (!l.link && a.mindT <= 0 && (l.left >= 0 || l.right >= 0)) {
    const gridlock_QueueLane lane{l.left, l.right, a.kind, a.foe, halt, a.s, end, a.way,
        a.lat - a.latT, a.v, a.wait, a.rude, a.asked, dt, car, a.halt != H_NONE,
        nightTrafficMap.courtesy, a.gen, a.plan[0], gTime, a.panic, a.quiet};
    gridlock_Rng state{r.s};
    const auto choice = bloodCall<grid_queue_lane>(&state, &lane);
    r.s = state.s;
    if ((choice.first < 0 || !change(i, choice.first, choice.gain)) &&
        (choice.second < 0 || !change(i, choice.second, choice.gain)) && choice.request) {
      a.asked = choice.asked;
      a.askLane = choice.target;
      if (choice.target >= 0) {
        a.sig = choice.target == l.right ? VL_RIGHT : VL_LEFT;
        a.sigT = 1;
      }
    }
  }
  if (!real) return;
  // Moving traffic with no hard braking or prolonged wait only ages the push.
  if (a.v >= 1 && a.wait <= 9 && a.want >= -5) {
    a.push -= dt;
    return;
  }
  // change() may have consumed random draws and changed the pose. Keep the
  // original junction and remaining distance for the route decision.
  const float walk = a.foe >= 2000 && a.foe - 2000 < NPC_ALL ? life.npc[a.foe - 2000].sp : 0.f;
  const gridlock_QueueStatus queue{i, a.car, a.foe, hero.veh, a.gen, halt,
      leader ? leader->foe : -1, leader ? leader->gen : 0u,
      leader ? leader->quiet : 0.f, leader ? leader->v : 0.f, walk, end, a.s, dt,
      gTime, hornAt, near, a.honk, a.rude, a.wait, a.quiet, a.want, a.push, a.back_,
      a.age - a.lastBack, a.cd[0], a.cd[2], swing(a), l.link, l.next.size() > 1, a.back[0] >= 0};
  const auto view = NightTrafficMap::view(a);
  gridlock_Rng state{r.s};
  const auto cmd = bloodCall<grid_traffic_queue>(&state, &queue, &view, NightTrafficMap::obstacles(ob), ob.size());
  r.s = state.s;
  a.honk = cmd.honk;
  if (cmd.volume > 0) nightTrafficSound(*this, a, cmd.volume);
  if (cmd.shout > 0) noiseAt(SX_SHOUT, a.p + vec3{0, 1, 0}, .5f, cmd.shout);
  if (cmd.skid) noiseAt(SX_SKID, a.p, .25f, 1.1f);
  if (cmd.replan) extend(a, 0);
  a.push = cmd.push;
  if (cmd.follower >= 0 && cmd.follower < AG) ag[cmd.follower].push = .8f;
  if (cmd.reverse > 0) {
    a.back_ = cmd.reverse;
    a.lastBack = a.age;
  }
}

// ---- what happens to them ----------------------------------------------------
inline void Traffic::hear(vec3) {
  static_assert(EV_CRASH == 0 && EV_SHOT == 3 && EV_HORN == 8 && EV_EXPLODE == 11);
  static_assert(DR_PLAYER == 0 && H_NONE == 0 && H_GOODS == 3);
  const auto point = NightTrafficMap::point;
  gridlock_TrafficAlert alerts[256]; // EventBus publishes up to 256 events.
  gridlock_TrafficSiren sirens[VEH_MAX];
  size_t events = 0, sources = 0;
  static_assert(DR_CIVIL == 1);
  for (const Event &e : gEvents.last) {
    if (e.type == EV_SHOT || e.type == EV_EXPLODE || e.type == EV_HORN || e.type == EV_CRASH)
      alerts[events++] = {point(e.p), e.type, e.by, e.mag};
    if (e.type == EV_CRASH && e.who >= 0 && e.who < VEH_MAX) {
      const auto &v = cars.v[e.who];
      if (v.on && v.gen == slot[e.who])
        bloodCall<grid_traffic_contact>(&nightTrafficMap.contact[e.who], v.gen, e.by, v.driver, e.mag);
    }
  }
  if (tick % 15 == 0)
    for (const auto &v : cars.v) {
      if (!v.on) continue;
      const bool chased = v.id == hero.veh && hero.heat > 1;
      if (v.siren || chased) sirens[sources++] = {point(v.p), point(v.v), v.id, v.siren, chased};
    }
  if (!events && !sources) return;

  // Simulation-thread scratch, ordered by agent slot, never by distance.
  static gridlock_TrafficListener drivers[AG];
  static gridlock_TrafficReaction actions[2 * AG];
  size_t n = 0;
  for (int i = 0; i < AG; ++i) {
    const auto &a = ag[i];
    if (!a.on || a.st != T_DRIVE) continue;
    const auto &l = gMap.lane[a.plan[0]];
    const bool civilian = VEH[a.kind].cls == VC_CAR && a.kind != VK_BUS && a.drv == DR_CIVIL;
    drivers[n++] = {i, a.car, a.kind, civilian, true, l.left >= 0, l.right >= 0,
        point(a.p), point(a.dir), a.v, a.s, {a.plan[0], a.plan[1], a.plan[2], a.plan[3]},
        a.panic, point(a.fear), a.halt, a.haltLane, a.latT, a.wait, a.mindT, a.honk, a.give, a.clear, a.way,
        a.gen, a.rude, a.quiet, a.sigT, a.limp};
  }
  if (!n) return;
  const auto &map = nightTrafficMap;
  gridlock_TrafficHearing pass{{r.s}, gEnv.hour, point(yawDir(hero.yaw)), 0, 0, -1, gTime, nightTrafficMap.courtesy};
  bool done;
  do {
    done = bloodCall<grid_traffic_hear>(&pass, drivers, n, alerts, events, sirens, sources,
        actions, 2 * n, map.paths.data(), map.paths.size(), map.edges.data(), map.edges.size(),
        map.lanes.data(), map.lanes.size(), map.points.data(), map.points.size(),
        lo.data(), lo.size(), hi.data(), hi.size());
    if (pass.invalid >= 0) fprintf(stderr, "GRIDLOCK: no traffic density for outgoing lane %d\n", pass.invalid);
    r.s = pass.rng.s;
    for (size_t j = 0; j < n; ++j) {
      const auto &x = drivers[j];
      if (!x.active) continue;
      Agent &a = ag[x.id];
      for (int k = 0; k < 4; ++k) a.plan[k] = x.plan[k];
      a.panic = x.panic;
      a.fear = {x.fear.x, x.fear.y, x.fear.z};
      a.halt = Halt(x.halt);
      a.haltLane = x.stop_lane;
      a.latT = x.target;
      a.wait = x.wait;
      a.mindT = x.mind;
      a.honk = x.honk;
      a.give = x.give;
      a.clear = x.clear;
      a.way = x.way;
    }
    for (size_t j = 0; j < pass.count; ++j) {
      const auto &effect = actions[j];
      auto &x = drivers[effect.listener];
      Agent &a = ag[x.id];
      if (effect.leave) {
        getOut(a, 1);
        x.active = a.on;
      } else nightTrafficSound(*this, a, effect.volume);
    }
  } while (!done);
  nightTrafficMap.courtesy = pass.courtesy;
}
// 0 confronts, 1 runs, 2 checks the doors after a crash before deciding.
inline void Traffic::getOut(Agent &a, int mood) {
  if (a.car < 0) return;
  Vehicle &c = cars.v[a.car];
  if (c.driver <= DR_PLAYER || c.corpse >= 0) return;
  const Look who = crewOf(c);
  const vec3 d = c.s().door;
  vec3 q = c.at({d.x, 0, d.z * (a.kind == VK_BUS ? 1.05f : 1.f)});
  q.y = W.ground(q.x, q.z, c.p.y + .8f).y;
  const bool collision = mood == 2;
  gridlock_TrafficDoorChoice choice{};
  if (collision) {
    auto &contact = nightTrafficMap.contact[a.car];
    const float home = player.homeSide(c);
    const vec3 left = player.doorSpot(c, home), right = player.doorSpot(c, -home);
    auto site = [&](vec3 p) -> gridlock_TrafficDoorSite {
      return {Player::roomAt(p, a.car) && W.clear(c.at({c.s().seat.x, c.s().cy, 0}), p + vec3{0, .8f, 0}),
              p.y - c.p.y, len(hero.p - p)};
    };
    const auto near = site(left), far = site(right);
    choice = bloodCall<grid_traffic_door_choice>(&contact, gTime, &near, &far);
    q = choice.side > 0 ? left : right;
    if (choice.opening) noiseAt(SX_DOOR, q, .5f);
    if (!choice.leave) return;
    mood = choice.mood;
  }
  const vec3 out = norm(flat(c.at({d.x, 0, d.z}) - c.at({d.x, 0, 0})));
  const bool hurt = c.wound >= 0 && c.s().cls == VC_CAR && a.kind != VK_BUS && c.fireT <= 0 && c.up().y > .8f && W.ray(q + vec3{0, .5f, 0}, out, 1.6f, true) >= 1.6f;
  const auto exit = bloodCall<grid_traffic_exit>(c.door, mood, c.wound >= 0, hurt,
      c.s().cls == VC_CAR && a.kind != VK_BUS, hero.p.x - q.x, hero.p.z - q.z);
  if (exit.opening) noiseAt(SX_DOOR, q, .5f);
  if (hurt && c.door < 1) c.door = exit.door;
  if (exit.waiting) return;
  bool recorded = false;
  if (!hurt || life.crawlOut(c, who, driverSkel(Player::carSnap(c)), out) < 0) {
    const int slot = life.stepOut(q, exit.yaw, who, exit.mood);
    if (slot < 0) return;
    if (collision) {
      static_assert(HD_POINT == 14);
      auto &n = life.npc[slot];
      bloodCall<grid_social_incident>(&n.social, gTime, true, true, false);
      if (n.mode == Life::M_ACT) {
        n.hold = choice.gesture;
        n.fuss = choice.duration;
      }
    }
    life.takeAlong(slot, c);
    recorded = snd.streetAudio.active(life.npc[slot].id,gTime);
    if (!collision) noiseAt(SX_DOOR, q, .5f);
  }
  if (!exit.mood && !recorded) noiseAt(SX_SHOUT, q + vec3{0, 1.6f, 0}, .8f, who.fem ? 1.6f : 1);
  bloodCall<grid_traffic_departed>(&nightTrafficMap.contact[a.car], c.gen, collision);
  c.driver = DR_NONE;
  c.door = collision ? choice.side : exit.door;
  c.locked = false;
  c.in = VehCtl();
  if (c.mode == VM_RAIL || collision) c.mode = VM_SIM, c.in.hand = true;
  c.lane = -1;
  slot[a.car] = 0;
  stray.push_back({a.car, a.gen, gTime});
  a.on = false;
  a.car = -1;
}
// Physics has this car. When it has come to rest its driver collects himself and drives on, limps on, or gives up.
inline void Traffic::crashed(int i, float dt) {
  Agent &a = ag[i];
  Vehicle &c = cars.v[a.car];
  a.p = c.p;
  a.dir = norm(flat(c.fwd()));
  a.v = len(c.v);
  static_assert(T_HIT == 1 && T_BACK == 2 && DR_PLAYER == 0);
  auto xyz = [](vec3 p) -> gridlock_DynamicsVec { return {p.x, p.y, p.z}; };
  const Vehicle *h = hero.mode == PM_CAR && hero.veh >= 0 && hero.veh != a.car ? &cars.v[hero.veh] : nullptr;
  gridlock_CrashState state{a.tm, a.wait, a.st, a.limp};
  const gridlock_CrashScene scene{
      a.gen, a.v, c.health, c.fireT, c.up().y, c.blood, c.hitV, c.driver,
      c.wound >= 0, c.wrecked, bool((c.broken >> VP_WHEEL_FL) & 15),
      player.target == a.car, VEH[a.kind].cls == VC_CAR, a.kind == VK_BUS, c.blame == DR_PLAYER,
      xyz(c.p), xyz(hero.p), c.s().half.x, h ? xyz(h->p) : gridlock_DynamicsVec{},
      h ? xyz(h->fwd()) : gridlock_DynamicsVec{}, h ? h->in.thr : 0.f, h ? h->s().half.x : 0.f, gTime, len(c.w)};
  const auto action = bloodCall<grid_traffic_crash>(&state, &nightTrafficMap.contact[a.car], &scene, dt);
  a.tm = state.elapsed;
  a.wait = state.stopped;
  a.st = Stage(state.stage);
  a.limp = state.limp;
  if (action.target) {
    if (c.mode == VM_RAIL) c.mode = VM_SIM;
    return;
  }
  if (action.release) {
    slot[a.car] = 0;
    stray.push_back({a.car, a.gen, gTime});
    a.on = false;
    return;
  }
  c.in = VehCtl();
  c.in.brk = action.brake;
  if (action.hazard) c.lights |= VL_LEFT | VL_RIGHT;
  if (action.horn) nightTrafficSound(*this, a, .65f);
  if (action.animate) c.door = action.door;
  if (action.leave >= 0) {
    getOut(a, action.leave);
    return;
  }
  if (action.shout > 0) {
    noiseAt(SX_SHOUT, c.p + vec3{0, 1, 0}, .7f, action.shout);
    a.honk = 0;
    blow(a, .5f);
  }
  if (!action.recover || rejoin(a)) return;
  if (action.expired) {
    getOut(a, 0);
    return;
  }
  float s = 0;
  int l = gMap.nearest(c.p, &s, a.dir, true, 9);
  if (l < 0) l = gMap.nearest(c.p, &s, {0, 0, 0}, true, 16);
  if (l < 0) return;
  vec3 p, d;
  eval(l, s, p, d);
  const vec3 q = p + d * 6.5f;
  const float ahead = space(a, i, 1), behind = space(a, i, -1);
  const gridlock_RecoveryView view{a.tm, ahead, behind, c.speed(), c.yaw(), xyz(a.dir), xyz(d), xyz(c.local(q))};
  const auto control = bloodCall<grid_traffic_recover>(&view);
  c.in.brk = control.brake;
  c.in.thr = control.throttle;
  c.in.steer = control.steer;
  c.lights |= VL_LEFT | VL_RIGHT;
}
// A car that stands more or less along a lane is put back on its rails exactly where it is.
inline bool Traffic::rejoin(Agent &a) {
  Vehicle &c = cars.v[a.car];
  const VehSpec &sp = c.s();
  if (c.up().y < .985f && fabsf(c.p.y) < .3f) return false;
  if (len(c.v) > 1.2f || len(c.w) > .5f) return false;
  const vec3 F = c.at({sp.axF, 0, 0}), f = norm(flat(c.fwd()));
  float s = 0;
  int l = gMap.nearest(F, &s, f, false, 4.4f);
  if (l < 0) l = gMap.nearest(F, &s, f, true, 4.4f);
  if (l < 0) return false;
  vec3 p, d;
  if (gMap.lane[l].link && geo[l].shut) {
    const int nd = gMap.lane[l].n0;
    float best = 4.4f;
    l = -1;
    for (int e : gMap.node[nd].in)
      for (int k : gMap.lane[e].next)
        if (!geo[k].shut)
          for (float x = .5f; x < gMap.lane[k].len; x += .5f) {
            eval(k, x, p, d);
            const float m = len(F - p);
            if (m < best && dot(d, f) > .62f) best = m, l = k, s = x;
          }
    if (l < 0) return false;
  }  // nobody drives there: the nearest way that is open
  const auto &map = nightTrafficMap;
  gridlock_TrafficRejoin fit{{F.x, F.y, F.z}, {f.x, f.y, f.z}, l, s, 0, 0};
  gridlock_TrafficRouting route{{r.s}, {a.kind, a.panic, a.fear.x, a.fear.z}, gEnv.hour, tickets, a.ticket, a.run, -1};
  if (!bloodCall<grid_traffic_rejoin>(&fit, &route, a.plan, 4, map.paths.data(), map.paths.size(),
      map.knots.data(), map.knots.size(), map.edges.data(), map.edges.size(), map.lanes.data(), map.lanes.size(),
      map.points.data(), map.points.size(), lo.data(), lo.size(), hi.data(), hi.size())) return false;
  if (route.invalid >= 0) fprintf(stderr, "GRIDLOCK: no traffic density for outgoing lane %d\n", route.invalid);
  r.s = route.rng.s;
  tickets = route.tickets;
  a.ticket = route.ticket;
  a.back[0] = a.back[1] = -1;
  a.s = fit.distance;
  a.lat = fit.lateral;
  a.latV = 0;
  a.latT = 0;
  a.v = a.acc = a.want = 0;
  a.F = F;
  a.F.y = fit.height;
  a.T = c.at({sp.axR, 0, 0});
  a.T.y = fit.height;
  a.dir = f;
  a.halt = H_NONE;
  a.haltLane = -1;
  a.run = route.running;
  a.wait = 0;
  a.dive = a.diveV = a.roll = 0;
  a.honk = 0;
  nightTrafficMap.contact[a.car] = {};
  a.st = T_DRIVE;
  a.at = tick;
  c.mode = VM_RAIL;
  c.lane = l;
  c.v = c.w = {0, 0, 0};
  sort();
  return true;
}
inline bool Traffic::adopt(int car, bool steer) {
  static_assert(DR_CIVIL == 1 && T_BACK == 2);
  if (car < 0 || car >= VEH_MAX) return false;
  Vehicle &c = cars.v[car];
  // Find the first reusable agent without copying the entire population.
  int free = 0;
  while (free < int(ag.size()) && ag[free].on) ++free;
  const gridlock_TrafficOffer offer{c.on, c.driver, slot[car], free < int(ag.size()) ? free : -1,
                                    steer, NightTrafficMap::point(c.fwd())};
  gridlock_Rng state{r.s};
  const auto plan = bloodCall<grid_traffic_adopt>(&state, &offer);
  if (plan.agent < 0) return false;
  r.s = state.s;
  Agent &a = ag[plan.agent];
  a = Agent();
  a.on = true;
  a.kind = (uint8_t)c.kind;
  a.gen = c.gen;
  a.col = c.col;
  a.drv = (int8_t)c.driver;
  a.car = car;
  a.off = plan.offset;
  a.rude = plan.rude;
  a.at = tick;
  if (!rejoin(a)) {
    if (plan.fallback < 0) {
      a.on = false;
      a.car = -1;
      return false;
    }
    a.st = Stage(plan.fallback);
    a.p = c.p;
    a.dir = {plan.direction.x, plan.direction.y, plan.direction.z};
    c.mode = VM_SIM;
  }
  slot[car] = a.gen;
  return true;
}
// An abandoned car or motorcycle stands in the way: whoever walks closest goes there, gets in and drives on.
inline bool Traffic::fetch(int car) {
  static_assert(Life::M_WALK == 0 && Life::M_GO == 1 && Life::M_ACT == 2);
  if (car < 0 || car >= VEH_MAX) return false;
  Vehicle &v = cars.v[car];
  if (!bloodCall<grid_traffic_can_fetch>(&nightTrafficMap.contact[car], v.gen)) return false;
  const auto point = NightTrafficMap::point;
  gridlock_TrafficWalker walkers[NPC_N];
  size_t count = 0;
  for (int i = 0; i < NPC_N; ++i) {
    const auto &n = life.npc[i];
    if (n.on) walkers[count++] = {i, n.mode, point(n.p), point(n.goal), n.t, n.want,
                                  n.rag, n.mate, n.car, n.kit, n.puppet, n.vendor};
  }
  if (!count) return false;
  const auto p = point(v.p);
  const auto action = bloodCall<grid_traffic_fetch>(&p, v.yaw(), v.up().y, v.s().half.z, walkers, count);
  if (action.walker < 0) return false;
  if (!action.enter) {
    auto &n = life.npc[action.walker];
    n.mode = Life::M_GO;
    n.act = Life::AC_NONE;
    n.goal = {action.goal.x, action.goal.y, action.goal.z};
    n.t = action.time;
    n.want = action.pace;
    n.fuss = action.fuss;
    return false;
  }
  v.driver = DR_CIVIL;
  if (action.right_vehicle) {
    const auto &q = action.rotation;
    v.q = {q.x, q.y, q.z, q.w};
    v.p.y = action.height;
    v.w = v.v = {};
  }
  if (!adopt(car, true)) {
    v.driver = DR_NONE;
    return false;
  }
  life.drop(action.walker);
  v.in = VehCtl();
  return true;
}
// ---- what is drawn -----------------------------------------------------------
// The drivers without a slot in `cars` are written down thirty times a second for as long as a replay can reach back.
inline void Traffic::record() {
  const size_t k = recN++ % FAR_N;
  recT[k] = gTime;
  const auto point = NightTrafficMap::point;
  static gridlock_FarDriver drivers[AG];
  static gridlock_FarVehicle rows[AG];
  size_t count = 0;
  for (const auto &a : ag)
    if (a.on && a.car < 0)
      drivers[count++] = {point(a.p), point(a.dir), point(a.col), a.v, a.odo, tick - a.at, a.gen, a.lights, a.kind};
  auto &o = rec[k];
  o.clear();
  if (!count) return;
  bloodCall<grid_traffic_record>(drivers, count, DT, rows, count);
  o.reserve(count);
  for (size_t i = 0; i < count; ++i) {
    const auto &r = rows[i];
    o.push_back({{r.p.x, r.p.y, r.p.z}, r.speed, r.yaw, r.pitch, r.odometer, r.gen, r.lights, r.kind, r.red, r.green, r.blue});
  }
}
// Vehicles for the renderer beyond those in the snapshot: far traffic as it was at that moment, and the cars at the kerbs.
inline void Traffic::gather(const Snap &s, const View &v) {
  extra.clear();
  if (!ready || !recN) return;
  const auto point = NightTrafficMap::point;
  uint32_t present[VEH_MAX];
  size_t count = 0;
  for (const auto &o : s.veh_)
    if (o.kind >= 0) present[count++] = o.gen;
  const gridlock_FarCamera camera{point(v.eye), point(v.at), v.fov, s.t, uint64_t(recN)};
  const auto frame = bloodCall<grid_traffic_frame>(&camera, recT.data(), recT.size(), present, count);
  const auto &recording = rec[frame.index];
  if (recording.empty() && near_.empty()) return;

  // Lend a single recording and the current nearby kerb list. The native
  // replay ring and the renderer's VehS objects remain independent.
  static gridlock_FarVehicle rows[AG];
  size_t n = 0;
  for (const auto &f : recording)
    rows[n++] = {point(f.p), f.v, f.yaw, f.pitch, f.odo, f.gen, f.lights, f.kind, f.r, f.g, f.b};
  static std::vector<gridlock_FarParked> kerbs;
  kerbs.clear();
  for (int i : near_) {
    const auto &k = spot[i];
    kerbs.push_back({point(k.p), point(k.col), k.yaw, k.gone, PARKED + i, k.kind});
  }
  static const auto models = [] {
    std::array<gridlock_FarModel, VK_N> data{};
    for (int k = 0; k < VK_N; ++k) {
      const bool two = VEH[k].cls != VC_CAR;
      data[k] = {axleOf(k, false).R, axleOf(k, true).R, two ? BIKE_SAG : SUSP_REST, two,
                 k == VK_POLICE ? DR_COP : DR_CIVIL};
    }
    return data;
  }();
  static std::vector<gridlock_FarDraw> output;
  output.resize(n + kerbs.size());
  const size_t visible = bloodCall<grid_traffic_gather>(&frame, present, count, rows, n,
      kerbs.data(), kerbs.size(), models.data(), models.size(), output.data(), output.size());
  extra.reserve(visible);
  for (size_t i = 0; i < visible; ++i) {
    const auto &r = output[i];
    VehS o;
    o.p = {r.p.x, r.p.y, r.p.z};
    o.q = {r.rotation.x, r.rotation.y, r.rotation.z, r.rotation.w};
    o.col = {r.colour.x, r.colour.y, r.colour.z};
    o.kind = r.kind;
    o.gen = r.gen;
    o.lights = r.lights;
    o.driver = r.driver;
    o.spinF = r.front;
    o.spinR = r.rear;
    for (float &q : o.susp) q = r.suspension;
    o.ex[BX_KICK] = r.kick;
    o.steer = r.steer;
    extra.push_back(o);
  }
}
static const std::vector<VehS> &farTraffic(const Snap &s, const View &v) {
  traffic.gather(s, v);
  return traffic.extra;
}

// ---- signals -----------------------------------------------------------------
// Lamps in the housings of Kit::signalHeads, as instances of a few small meshes. They depend on the time alone, so a replay shows them as they were.
struct SignalArt {
  enum { LAMP = 0, HAND = 3, MAN = 4 };
  GpuMesh m[5];
  std::vector<gridlock_SignalGroup> groups;
  std::vector<gridlock_SignalFace> heads;
  std::vector<mat4> transforms;
  std::vector<gridlock_SignalCommand> commands;
  bool ready = false;
  void init() {
    static const unsigned lit[] = {0x2ee68a, 0xffb81c, 0xff2a14};
    for (int i = 0; i < 3; i++) {
      Mesh o;
      MB b(&o);
      b.st = S(lit[i], M_GLOW, .5f, .62f);
      b.cyl({.021f, 0, 0}, {.034f, 0, 0}, .112f, .098f, 14);
      b.st = S(lerp(rgb(lit[i]), vec3{1, 1, 1}, .45f), M_GLOW, .5f, .8f);
      b.cyl({.034f, 0, 0}, {.037f, 0, 0}, .055f, .05f, 10);
      m[i].upload(o);
    }
    auto bar = [](MB &b, float z0, float y0, float z1, float y1, float w) {
      vec3 p{.0395f, y0, z0}, q{.0395f, y1, z1}, d = norm(q - p), n{0, -d.z * w, d.y * w};
      b.quad(p + n, p - n, q - n, q + n);
      b.quad(p - n, p + n, q + n, q - n);
    };
    {
      Mesh o;
      MB b(&o);
      b.st = S(0xff6a1c, M_GLOW, .5f, .62f);
      bar(b, 0, -.10f, 0, .012f, .042f);
      static const float f[4][2] = {{-.032f, .078f}, {-.011f, .10f}, {.011f, .096f}, {.032f, .07f}};
      for (auto &q : f) bar(b, q[0], .0f, q[0], q[1], .0082f);
      bar(b, .034f, -.045f, .073f, .018f, .0095f);
      m[HAND].upload(o);
    }
    {
      Mesh o;
      MB b(&o);
      b.st = S(0xf6f2e6, M_GLOW, .5f, .55f);
      b.cyl({.038f, .088f, .004f}, {.040f, .088f, .004f}, .017f, .017f, 9);
      bar(b, .002f, .066f, -.004f, -.008f, .019f);
      bar(b, -.004f, -.006f, .026f, -.055f, .0095f);
      bar(b, .026f, -.055f, .022f, -.105f, .0085f);
      bar(b, -.006f, -.006f, -.024f, -.06f, .0095f);
      bar(b, -.024f, -.06f, -.052f, -.098f, .0085f);
      bar(b, .006f, .056f, .040f, .018f, .0075f);
      bar(b, .040f, .018f, .060f, .026f, .0065f);
      bar(b, -.004f, .056f, -.034f, .026f, .0075f);
      bar(b, -.034f, .026f, -.040f, -.010f, .0065f);
      m[MAN].upload(o);
    }
    // Build the immutable signal layout once, preserving junction and
    // housing order. Only visible commands cross back on each frame.
    groups.clear();
    heads.clear();
    transforms.clear();
    const auto point = NightTrafficMap::point;
    std::vector<Kit::SignalHead> row;
    for (size_t i = 0; i < gMap.node.size(); ++i) {
      const auto &node = gMap.node[i];
      if (!node.signal) continue;
      Kit::signalHeads((int)i, row);
      if (row.empty()) continue;
      const size_t first = heads.size();
      for (const auto &h : row) {
        heads.push_back({point(h.p), point(h.n), h.phase, h.walk});
        transforms.push_back(mAt(h.p, atan2f(h.n.z, h.n.x)));
      }
      groups.push_back({point(node.p), node.off, first, heads.size()});
    }
    commands.resize(heads.size());
    ready = true;
  }
};
static SignalArt signalArt;
inline void Traffic::drawSignals(MB &b, vec3 eye) {
  for (auto &o : extra)
    if (o.kind >= VK_SPORTBIKE && o.driver >= 0)
      if (float L = len(o.p - eye); L < 150) {
        bool lid = o.kind != VK_BMX;
        Look l = driverLook(o);
        Skel k = riderSkel(o, l, lid ? 0 : .5f);
        if (lid) l.hatT = 0, l.hairT = 3;
        drawPerson(b, k, l, 2);
        if (lid) drawHelmet(k, o.kind == VK_SCOOTER ? rgb(0xeeeae0) : o.kind == VK_CHOPPER ? rgb(0x18181a) : o.col, true);
      }  // riders of the bikes in far traffic
  static_assert(SG_GREEN == 0 && SG_YELLOW == 1 && SG_RED == 2 && SignalArt::HAND == 3 && SignalArt::MAN == 4);
  auto &art = signalArt;
  if (!art.ready) art.init();
  if (art.heads.empty()) return;
  const auto observer = NightTrafficMap::point(eye);
  const size_t count = bloodCall<grid_traffic_signals>(&observer, gTime, gEnv.night(),
      art.groups.data(), art.groups.size(), art.heads.data(), art.heads.size(),
      art.commands.data(), art.commands.size());
  for (size_t i = 0; i < count; ++i) {
    const auto &cmd = art.commands[i];
    const mat4 &X = art.transforms[cmd.index];
    if (cmd.mesh >= SignalArt::HAND) R.inst(&art.m[cmd.mesh], X);
    else R.inst(&art.m[cmd.mesh], X * mTrans({0, cmd.height, 0}));
    if (cmd.radius > 0) {
      const auto &p = cmd.position, &c = cmd.colour;
      R.light({p.x, p.y, p.z}, {c.x, c.y, c.z}, cmd.radius);
    }
  }
}
