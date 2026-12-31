// The war as it is fought (War, war.h): soldiers, tanks and jets.
inline int Police::recruit(int team, vec3 p, float yaw) {
  const int arms = r.i(6), k = person(AR_THUG, p, yaw, arms == 0 ? WP_MG : arms == 1 ? WP_RIFLE : WP_SMG);
  if (k < 0) return -1;
  Actor &n = a[k];
  n.team = team, n.hostile = false, n.job = Actor::HUNT, n.hp = .62f, n.think = 0, n.foe = -1, n.spot = -1;
  Look l = roleLook(RL_WORKER, r);
  if (!pitInfantry()) {
    const unsigned cloth = team == 1 ? 0x4a5236 : 0x9a8560, vest = team == 1 ? 0x2f3726 : 0x6f5c3e;
    l.fem = l.skirt = l.phones = l.stripes = l.open = false;
    l.bag = 0, l.bagC = rgb(vest), l.hold = 0;
    l.suit = Bodies::SU_DENIM, l.topT = 2, l.longS = true, l.top = rgb(vest) * r.r(.85f, 1.1f), l.top2 = rgb(cloth);
    l.pants = rgb(cloth) * r.r(.85f, 1.1f), l.baggy = 1.25f, l.belly = 0;
    l.hatT = 7, l.hat = rgb(vest);
    l.shoeT = 2, l.shoe = rgb(team == 1 ? 0x1c1a17 : 0x6b5236), l.sole = rgb(0x141210);
    l.wear = WR_BELT | WR_POUCH;
    if (l.hairT == 1 || l.hairT == 2 || l.hairT == 4 || l.hairT == 5 || l.hairT == 9) l.hairT = 3;
    dress(k, l);
    return k;
  }
  static_assert(Bodies::SU_DENIM == 5 && WR_FIELD == 2048);
  auto worn = __builtin_bit_cast(gridlock_PedLook, l);
  gridlock_Rng state{r.s};
  bloodCall<grid_quarry_uniform>(&state, &worn, team);
  r.s = state.s;
  dress(k, __builtin_bit_cast(Look, worn));
  return k;
}
// Ways across the battlefield: squares of a metre, taken from what a body really runs into, and the shortest way from square to square.
struct WarWays {
  inline static const int NX = (int)(PIT_X1 - PIT_X0), NZ = (int)(PIT_Z1 - PIT_Z0);
  std::vector<uint8_t> shut;
  std::vector<int> way[LAW_N];  // squares still ahead, the next one last
  static int cell(vec3 p) { return std::clamp((int)(p.z - PIT_Z0), 0, NZ - 1) * NX + std::clamp((int)(p.x - PIT_X0), 0, NX - 1); }
  static vec3 mid(int c) { return {PIT_X0 + c % NX + .5f, 0, PIT_Z0 + c / NX + .5f}; }
  void clear() {
    shut.clear();
    for (auto &w : way) w.clear();
  }
  void sample(int c) {
      vec3 p = mid(c), n;
      p.y = terrainY(p.x, p.z);
      const vec3 was = p;
      W.collide(p, .42f, .45f, 1.6f, n);
      shut[c] = len(flat(p - was)) > .04f;
  }
  void survey() {
    shut.assign(NX * NZ, 0);
    for (int c = 0; c < NX * NZ; c++) sample(c);
  }

  void find(int k, vec3 from, vec3 to) {
    if (shut.empty()) survey();
    static thread_local std::vector<float> costs(NX * NZ);
    static thread_local std::vector<int> parents(NX * NZ), path(NX * NZ);
    const auto n = bloodCall<grid_route>(shut.data(), shut.size(), NX, NZ, cell(from), cell(to),
                                         costs.data(), costs.size(), parents.data(), parents.size(),
                                         path.data(), path.size());
    way[k].assign(path.begin(), path.begin() + n);
  }
  bool line(vec3 a, vec3 b) const {
    const int n = 1 + (int)(len(flat(b - a)) * 3);
    for (int i = 1; i <= n; i++)
      if (shut[cell(lerp(a, b, (float)i / n))]) return false;
    return true;
  }
  // Where to head for now: the farthest square in a straight line.
  vec3 next(int k, vec3 p, vec3 to) {
    auto &w = way[k];
    for (int i = std::max(0, (int)w.size() - 9); i + 1 < (int)w.size(); i++)
      if (line(p, mid(w[i]))) {
        w.resize(i + 1);
        break;
      }
    while (!w.empty() && len(flat(mid(w.back()) - p)) < .6f) w.pop_back();
    return w.empty() ? to : mid(w.back());
  }
};
static WarWays gWays;
static gridlock_QuarryMan gMen[LAW_N];  // what engine/quarry_fight.blood remembers of each soldier
inline void War::passingShot(vec3 origin,vec3 direction,float reach,int hit) {
  const auto ray=__builtin_bit_cast(gridlock_DynamicsVec,direction);
  for (int k=0;k<LAW_N;++k) {
    const auto &n=police.a[k];
    if (!n.on || n.out || n.rag>=0 || n.team!=2 || hit==NPC_N+k || gMen[k].id!=n.id) continue;
    const auto offset=__builtin_bit_cast(gridlock_DynamicsVec,origin-n.p);
    bloodCall<grid_quarry_whizz>(&gMen[k],&offset,&ray,reach,n.crouch);
  }
}
// One soldier: from cover to cover towards the enemy, short bursts at whoever he sees.
inline void Police::soldier(int k, float dt) {
  Actor &n = a[k];
  const float f = War::ahead(n.team);
  const bool pit = pitInfantry();
  const vec3 sight = yawDir(mcam.yaw);
  auto chest = [&](int i) { return i == Actor::HERO ? hero.p + vec3{0, hero.mode == PM_RAGDOLL ? .3f : player.sneaking ? .75f : 1.15f, 0} : player.chestOf(NPC_N + i); };
  auto fair = [&](int i) { return i == Actor::HERO ? n.team == 2 && !hero.dead : i >= 0 && a[i].on && !a[i].out && a[i].team && a[i].team != n.team && !(pit && gMen[i].id == a[i].id && gMen[i].waiting); };
  if (!fair(n.foe)) n.foe = -1;
  if ((k + tick) % 30 == 0) {  // who is nearest and in sight; those on the ground come last
    std::pair<float, int> best[3] = {{1e9f, -1}, {1e9f, -1}, {1e9f, -1}};
    for (int i = -1; i < LAW_N; i++) {
      const int q = i < 0 ? Actor::HERO : i;
      if (!fair(q)) continue;
      const float d = len((q == Actor::HERO ? hero.p : a[q].p) - n.p) + (q >= 0 && a[q].rag >= 0 ? 40 : 0) + (q == n.foe ? -8 : 0);
      if (d > 120) continue;
      for (int j = 0; j < 3; j++)
        if (d < best[j].first) {
          for (int m = 2; m > j; m--) best[m] = best[m - 1];
          best[j] = {d, q};
          break;
        }
    }
    n.foe = -1;
    for (auto &q : best)
      if (q.second != -1 && W.clear(n.p + vec3{0, 1.55f, 0}, chest(q.second))) {
        n.foe = q.second;
        break;
      }
  }
  const auto &C = WarField::covers();
  if (pit && gMen[k].id != n.id) gMen[k] = bloodCall<grid_quarry_man>(n.id, false);
  auto squad = [&](int spot) {  // those of his side with the same cover in mind
    gridlock_QuarrySquad s{};
    for (int i = 0; i < LAW_N; i++)
      if (const Actor &q = a[i]; i != k && q.on && !q.out && q.team == n.team && q.spot == spot) bloodCall<grid_quarry_mate>(&s, &gMen[k], &gMen[i], q.rag >= 0);
    return s;
  };
  if ((n.think -= dt) <= 0) {  // on to the next cover, or back from too far forward
    const float mine = (n.p.z - WarField::CZ) * f;
    float best = 1e9f;
    int to = -1;
    for (int i = 0; i < (int)C.size(); i++) {
      if (C[i].kind == 2 || i == n.spot) continue;
      const float z = (C[i].z - WarField::CZ) * f, gain = z - mine;
      if (pit ? !bloodCall<grid_quarry_reach>(z, gain, C[i].x - WarField::CX, C[i].z - WarField::CZ) : z > 38 || gain > 42 || gain < -25) continue;
      bool taken = false;
      if (pit) {
        const auto s = squad(i);
        taken = bloodCall<grid_quarry_full>(&s, C[i].x - WarField::CX, C[i].z - WarField::CZ);
      } else for (const Actor &q : a) taken |= &q != &n && q.on && !q.out && q.team == n.team && q.spot == i;
      if (taken) continue;
      float s = fabsf(C[i].x - n.p.x) + fabsf(gain - 20) * .8f + r.r(0, 22);
      if (pit) s += bloodCall<grid_quarry_assignment>(n.team, C[i].x - hero.p.x, C[i].z - hero.p.z, sight.x, sight.z,
                                                       C[i].x-WarField::CX,C[i].z-WarField::CZ);
      if (s < best) best = s, to = i;
    }
    n.spot = to;
    n.nearest = 1e9f, n.idle = 0;
    n.think = r.r(7, 15);
    n.duck = 0;
    if (pit && to >= 0) {
      const auto s = squad(to);
      bloodCall<grid_quarry_seat>(&gMen[k], &s);
    }
  }
  vec3 post = n.p;
  if (pit && n.spot >= 0) {
    const WarCover &c = C[n.spot];
    const gridlock_QuarryStand stand{c.x-WarField::CX, c.z-WarField::CZ, hero.p.x-WarField::CX, f};
    const auto at = bloodCall<grid_quarry_post>(&gMen[k], &stand);
    post = {at.x+WarField::CX, 0, at.z+WarField::CZ};
  } else if (n.spot >= 0) {
    const WarCover &c = C[n.spot];
    const float side = n.id & 1 ? 1.1f : -1.1f;
    post = {c.x + side, 0, c.z - f * .95f};
  }
  if (n.spot >= 0 && n.nearest > 1e8f) gWays.find(k, n.p, post);
  const float way = len(flat(post - n.p));
  const bool there = way < .5f, run = way > 2.5f;
  vec3 to = chest(n.foe == -1 ? k : n.foe);
  const float d = len(to - n.p);
  bool may = n.foe != -1 && n.stun <= 0 && (!run || d < 22);
  gridlock_QuarryOrder order{};
  const int seat = gMen[k].seat;
  if (pit) {
    gridlock_QuarryView view{dt, way, d, len(flat(hero.p - n.p)), n.hp, n.stun, n.duck, n.think, n.shots, n.foe != -1, n.foe == Actor::HERO};
    if(n.spot>=0) {
      const auto s=squad(n.spot);
      view.post_x=C[n.spot].x-WarField::CX, view.post_z=C[n.spot].z-WarField::CZ, view.lane=s.ahead, view.yard=s.yard, view.crowd=s.crowd;
    }
    order = bloodCall<grid_quarry_soldier>(&gMen[k], &view);
    may = order.engage, n.duck = order.duck, n.think = order.think;
  }
  if (there || way < n.nearest - .5f) n.nearest = way, n.idle = 0;
  if (pit && gMen[k].seat != seat) n.nearest = 1e9f, n.idle = 0;  // he moves up: look for the way there
  if ((n.idle += dt) > 4 && !there) n.think = 0, n.nearest = 1e9f, n.idle = 0;  // no way through to that one: another cover
  n.duck -= dt;
  n.aim = damp(n.aim, pit ? order.aim : may && n.duck <= 0 ? 1.f : 0.f, pit ? order.aim_rate : 8, dt);
  n.crouch = damp(n.crouch, pit ? order.crouch : !there ? 0.f : n.duck > 0 ? 1.f : .30f, pit ? order.crouch_rate : 7, dt);
  n.footing.update(n.yaw, n.sp, dt);
  if (there || len(flat(n.p - n.lastAt)) > .7f) n.lastAt = n.p, n.jam = 0;
  if ((n.jam += dt) > 1.2f) n.aside = r.r(1.2f, 2.2f) * (r.chance(.5f) ? 1 : -1), n.jam = 0;  // caught on something: to one side, a little back
  if (n.aside != 0) {
    const vec3 u = norm(flat(post - n.p) + vec3{1e-3f, 0, 0}), s{-u.z, 0, u.x};
    post = n.p + s * (n.aside > 0 ? 5.f : -5.f) - u * 2.5f;
    n.aside = fabsf(n.aside) > dt ? n.aside - sgn(n.aside) * dt : 0;
  }
  vec3 next = n.aside != 0 ? post : gWays.next(k, n.p, post);
  float pace = run ? may ? 3.6f : 5.6f : 1.8f;
  if (pit) {
    const vec3 off = n.p - hero.p;
    if (const float over = bloodCall<grid_quarry_give_way>(n.team, there, off.x, off.z, sight.x, sight.z)) next = n.p + vec3{-sight.z, 0, sight.x} * over;
    pace = bloodCall<grid_quarry_pace>(order.speed, n.v.x, n.v.z, next.x - n.p.x, next.z - n.p.z);
  }
  go(n, next, pace, dt, !may);
  n.p = war.outOf(n.p, .3f);
  if (!may) {
    if (there) n.yaw = lerpAng(n.yaw, f * PI * .5f, 1 - expf(-5 * dt));
    n.fire = std::max(n.fire, .25f);
    return;
  }
  const vec3 e = norm(flat(to - n.p) + vec3{1e-3f, 0, 0});
  n.yaw = lerpAng(n.yaw, atan2f(e.z, e.x), 1 - expf(-(pit ? order.turn : 10) * dt));
  n.pitch = damp(n.pitch, atan2f(to.y - eye(n).y + .1f, std::max(1.f, d)), 9, dt);
  n.at = to;
  if ((n.fire -= dt) > 0 || n.aim < .85f || (pit && !order.shoot)) return;
  const vec3 g = yawDir(n.yaw);
  vec3 o = eye(n) + g * .62f + vec3{-g.z, 0, g.x} * .14f - vec3{0, .10f, 0};
  const bool sidearm = pit && bloodCall<grid_quarry_sidearm>(n.weapon);
  mat4 X;
  const bool muzzle = sidearm && held(k, X) == n.weapon;  // as drawn: flash and shot leave the same point
  if (muzzle) o = xform(X, Player::barrel(n.weapon));
  const float loose = (pit ? order.loose : n.foe == Actor::HERO ? .022f : .013f) + .010f * sat(n.sp / 4);
  const vec3 u = norm(norm(to - o) + r.dir() * (loose * r.r(.2f, 1.6f)));
  n.flash = .05f, n.kick = 1, n.shots++;
  noiseAt(sidearm ? SX_SHOT : SX_SMG, o, .6f, r.r(.8f, .95f));
  fx.flash(muzzle ? o : o + u * .2f, u);
  gEvents.push(EV_SHOT, o, 1, NPC_N + k, DR_GANG);
  const bool rifle = n.weapon == WP_RIFLE;
  player.bullet(o, u, 130, rifle ? .55f : .20f, DR_GANG, NPC_N + k);
  if (!rifle && ++n.blow % (n.weapon == WP_MG ? 9 : 4))
    n.fire = .11f;
  else {
    n.fire = r.r(.7f, 1.8f);
    if (there && r.chance(.55f)) n.duck = r.r(.8f, 2.2f);
  }
}

inline void War::begin(int team, Tank &k) {
  k = Tank();
  k.on = true, k.team = team;
  k.p = on(WarField::CX + WarField::LANE * (r.chance(.5f) ? 1 : -1), WarField::CZ - ahead(team) * (WarField::BASE - 4));
  k.yaw = k.turret = ahead(team) * PI * .5f;
  k.goal = -70, k.fire = r.r(4, 7);
}
// Tiles may be streamed back in after a breach. Only adjust the panel slots
// in this cell, preserving their indices and the world broad phase.
inline void War::syncWall() {
  const auto q=bloodCall<grid_quarry_panel>(5);
  std::vector<int> slots,cells;
  W.near(WarField::CX+q.x,WarField::CZ+q.z,40.f,[&](int i,const Solid &s){
    if (s.panel) slots.push_back(i);
    return false;
  });
  // Finish the query before moving slots between spatial buckets.
  for (int i:slots) {
    auto &dst=W.sol[i];
    const int k=dst.panel-1;
    const auto &p=wall.pieces[k];
    const auto part=bloodCall<grid_quarry_footprint>(k,&p);
    const float x=WarField::CX+part.x,z=WarField::CZ+part.z;
    if (dst.ya==PIT_Y+part.high && dst.cx==x && dst.cz==z && dst.hx==part.w && dst.hz==part.d) continue;
    cells.push_back(WarWays::cell({dst.cx,PIT_Y,dst.cz}));
    cells.push_back(WarWays::cell({x,PIT_Y,z}));
    W.moveBox(i,x,z,part.w,part.d,p.rest ? -p.turn : 0.f);
    dst.y0=PIT_Y+part.low;
    dst.ya=dst.yb=PIT_Y+part.high;
  }
  if (!gWays.shut.empty()) {
    std::sort(cells.begin(),cells.end());
    cells.erase(std::unique(cells.begin(),cells.end()),cells.end());
    for (int at:cells) for (int y=-1;y<=1;++y) for (int x=-1;x<=1;++x)
      gWays.sample(at+y*WarWays::NX+x);
  }
  wall.changed=false;
  wallTiles=W.live;
}
inline void War::fallWall(float dt) {
  if (wall.changed || (wall.loose && wallTiles!=W.live)) syncWall();
  if (!wall.moving) return;
  for (auto &p:wall.pieces)
    if (p.free && !p.rest) p.floor=terrainY(WarField::CX+p.x,WarField::CZ+p.z)-PIT_Y;
  bloodCall<grid_quarry_fall>(&wall,dt);
  if (wall.changed) syncWall();
  for (auto &p:wall.pieces) if (p.puff) {
    p.puff=false;
    const vec3 at{WarField::CX+p.x,PIT_Y+p.y,WarField::CZ+p.z};
    if (p.thud>0) {noiseAt(SX_THUD,at,p.thud,1.22f-.43f*p.size); p.thud=0;}
    const auto q=bloodCall<grid_quarry_dust>(p.taps!=0);
    const vec3 tint{q.r,q.g,q.b};
    fx.burst(at,{q.drift,q.up,0},q.haze,q.speed,tint,q.alpha,q.radius,Fx::VAPOUR,0,q.life);
    fx.burst(at,{p.vx,q.up,p.vz},q.grit,q.speed,tint,1,.025f,Fx::DROP,9.81f,q.life);
  }
}
inline void War::reset() {
  incoming={}; fps.clearFlight();
  point={};
  if (pitInfantry()) {
    bloodCall<grid_quarry_rebuild>(&wall); syncWall();
    debris.endRound(), gEvents.orphan(NPC_N, LAW_N);
  }
  gWays.clear();
  leave(false);
  left[1] = left[2] = SCORE;
  overT = -1, raid = r.r(18, 28), reserve = 0;
  jet = Jet();
  for (Bomb &b : bomb) b = Bomb();
  for (int k = 0; k < LAW_N; k++)
    if (police.a[k].on) police.drop(k);
  if (pitMode().vehicles) begin(1, tank[0]), begin(2, tank[1]);
  else tank[0] = tank[1] = Tank();
  for (int t : {1, 2})
    for (int i = 0; i < SIDE; i++)
    {
      vec3 p=on(WarField::CX+(i-SIDE*.5f+.5f)*17+r.r(-3,3), WarField::CZ-ahead(t)*(WarField::BASE-45+r.r(-6,6)));
      int ambush=-1;
      if(gWarInfantry)
        if(const auto q=bloodCall<grid_quarry_scout>(t,i); q.on) p=on(WarField::CX+q.x,WarField::CZ+q.z), ambush=q.cover;
      const int k=police.recruit(t,p,ahead(t)*PI*.5f);
      if(ambush<0 || k<0) continue;
      const auto c=bloodCall<grid_quarry_cover>(ambush);
      Actor &n=police.a[k];
      for(int j=0;j<(int)WarField::covers().size();j++)
        if(const WarCover &w=WarField::covers()[j]; hypotf(w.x-WarField::CX-c.x,w.z-WarField::CZ-c.z)<.01f) n.spot=j;
      const auto begin=bloodCall<grid_quarry_opening>(n.id,ambush);
      n.think=begin.think, n.crouch=begin.crouch, n.aim=begin.aim, n.weapon=begin.weapon;
      gMen[k]=begin.man;
    }
}
inline void War::pack() {  // what he carried in the city, and where he was
  fps.clearFlight();
  memcpy(gear.has, hero.has, sizeof gear.has), memcpy(gear.ammo, hero.ammo, sizeof gear.ammo), memcpy(gear.mag, fps.mag, sizeof gear.mag);
  gear.weapon = hero.weapon, gear.nades = hero.nades, gear.armor = hero.armor;
  home = hero.p, homeYaw = hero.yaw;
}
inline void War::unpack() {
  fps.clearFlight();
  memcpy(hero.has, gear.has, sizeof gear.has), memcpy(hero.ammo, gear.ammo, sizeof gear.ammo), memcpy(fps.mag, gear.mag, sizeof gear.mag);
  hero.weapon = gear.weapon, hero.nades = gear.nades, hero.armor = gear.armor;
  hero.dead = false, hero.deadT = 0, hero.hp = 1, hero.heat = 0;
}
inline void War::start(bool infantryOnly) {
  if (gWar && gWarInfantry == infantryOnly) return reset();
  stop();  // the other kind of war stands on other ground: by way of the city
  police.clear();
  pack();
  gWarInfantry = infantryOnly;
  gWar = true;
  W.renew(on(WarField::CX, WarField::CZ), PIT_X0, PIT_X1, PIT_Z0, PIT_Z1);
  hero.equipStarterKit();
  hero.ammo[WP_RPG] = std::max(hero.ammo[WP_RPG], 12), hero.ammo[WP_SMG] = std::max(hero.ammo[WP_SMG], 300), hero.ammo[WP_MG] = std::max(hero.ammo[WP_MG], 240);
  hero.weapon = WP_SMG, hero.armor = 1, hero.hp = 1;
  reset();
  const auto place = bloodCall<grid_quarry_start>();
  const vec3 p = infantryOnly ? on(WarField::CX + place.x, WarField::CZ + place.z) : on(WarField::CX + 6, WarField::CZ - ahead(1) * (WarField::BASE - 30));
  player.toFoot(p, infantryOnly ? place.yaw : ahead(1) * PI * .5f);
  mcam.yaw = hero.yaw, mcam.pitch = 0;
  gDash.line.clear();
  gDash.goalOn = false;
  gDash.say("WAR ZONE", pitInfantry() ? "Hold the striped lane in Mill 02 to cut enemy reserves." : "Hold the quarry. Green is your side.", 0xffd23e, 5);
}
inline void War::stop(bool quit) {  // back to the city with what he had
  if (!gWar) return;
  if (pitInfantry()) { debris.endRound(); gEvents.orphan(NPC_N, LAW_N); }
  hero.inTank = false;
  gWar = false;
  for (int k = 0; k < LAW_N; k++)
    if (police.a[k].on) police.drop(k);
  tank[0] = tank[1] = Tank(), jet = Jet();
  for (Bomb &b : bomb) b = Bomb();
  unpack();
  gDash.task.clear();
  if (quit) return;
  W.renew(home, PIT_X0, PIT_X1, PIT_Z0, PIT_Z1);
  player.toFoot(home, homeYaw);
  mcam.yaw = homeYaw, mcam.pitch = 0;
}
inline void War::fell(int team, int n) {
  if (gWar && overT < 0) left[team] = std::max(0, left[team] - n);
}
// An explosion of the player's or of anybody's: 1 is a rocket.
inline void War::blast(vec3 at, float power) {
  if (!gWar) return;
  if (pitInfantry()) {
    if (bloodCall<grid_quarry_fracture>(&wall,at.x-WarField::CX,at.y-PIT_Y,at.z-WarField::CZ,power)) syncWall();
    return;
  }
  for (Tank &k : tank) {
    if (!k.on || k.wreck) continue;
    const vec3 e = at - k.p - vec3{0, 1.2f, 0}, f = yawDir(k.yaw), s{-f.z, 0, f.x};
    const float out = len(vec3{std::max(0.f, fabsf(dot(e, f)) - 3.5f), std::max(0.f, fabsf(e.y) - 1.3f), std::max(0.f, fabsf(dot(e, s)) - 1.75f)});
    if (out > 2.2f) continue;
    k.hp -= .52f * power * (1 - .25f * out);
    if (k.hp > 0) continue;
    k.wreck = true, k.t = 0, k.sp = 0, k.el = -.12f;
    fell(k.team, 5);
    fx.explode(k.p + vec3{0, 2, 0}, 2.2f);
    gDash.say(k.team == 1 ? "TANK LOST" : "TANK DESTROYED", "", k.team == 1 ? 0xff5a4a : 0x6ee07a, 2.5f);
  }
  if (jet.on && len(jet.p - at) < 8) jet.hp -= 1;
}
inline void War::shot(int who, vec3 at, vec3 d, float dmg, bool mine) {
  fx.sparks(at, d * -3.f, who == 2 ? 9 : 5);
  if (mine) fps.hit(false, false);
  if (who == 2) jet.hp -= dmg * .10f;
}
inline bool War::target(Tank &k) {
  const Tank &o = tank[2 - k.team];
  const vec3 from = k.p + vec3{0, 2.1f, 0};
  if (o.on && !o.wreck && r.chance(.45f) && W.clear(from, o.p + vec3{0, 1.6f, 0})) return k.aim = o.p + vec3{0, 1.3f, 0}, true;
  if (k.team == 2 && !hero.dead && r.chance(.22f) && W.clear(from, hero.p + vec3{0, 1.2f, 0})) return k.aim = hero.p + flat(r.dir()) * 4.f + vec3{0, .2f, 0}, true;
  for (int i = 0; i < 8; i++) {
    const Actor &n = police.a[r.i(LAW_N)];
    if (n.on && !n.out && n.team == 3 - k.team && len(n.p - k.p) > 16 && W.clear(from, n.p + vec3{0, 1.2f, 0})) return k.aim = n.p + flat(r.dir()) * 1.6f + vec3{0, .3f, 0}, true;
  }
  return false;
}
// The tank on the ground: its slope, its dust, and whoever is under the tracks.
inline void War::lie(Tank &k, float dt) {
  k.p.y = damp(k.p.y, terrainY(k.p.x, k.p.z), 9, dt);
  const vec3 fw = yawDir(k.yaw), s{-fw.z, 0, fw.x};  // the slope between its four corners, not the one under its middle
  auto y = [&](vec3 q) { return terrainY(q.x, q.z); };
  const vec3 along = fw * 5.f + vec3{0, y(k.p + fw * 2.5f) - y(k.p - fw * 2.5f), 0}, over = s * 3.f + vec3{0, y(k.p + s * 1.5f) - y(k.p - s * 1.5f), 0};
  vec3 up = norm(cross(over, along));
  if (up.y < 0) up = up * -1.f;
  k.n = norm(lerp(k.n, up, 1 - expf(-4 * dt)));
  if (fabsf(k.sp) > 1) {
    if (r.chance(dt * 14)) fx.smoke(k.p - fw * (3.4f * sgn(k.sp)) + s * (r.chance(.5f) ? 1.5f : -1.5f) + vec3{0, .3f, 0}, {0, .7f, 0}, .8f, .25f, 1.6f);
    for (int i = 0; i < NPC_ALL; i++) {  // whoever is under the tracks
      if (!life.npc[i].on) continue;
      const vec3 e = player.chestOf(i) - k.p;
      if (fabsf(dot(e, fw)) < 3.6f && fabsf(dot(e, s)) < 1.7f && e.y < .8f) life.hit(i, k.p + e, fw * (k.sp * .4f), 2, false, .1f, .3f);
    }
  }
}
// A shell from the gun towards at.
inline bool War::fire(Tank &k, vec3 at) {
  for (auto &rk : player.rockets)
    if (!rk.on) {
      const vec3 m = muzzle(k), d = norm(at - m);
      rk = {true, m, d * 150.f, 0, true};
      k.kick = 1;
      fx.flash(m + d * .4f, d), fx.explode(m + d * .8f, .28f);
      for (int i = 0; i < 7; i++) fx.smoke(m + d * (.4f * i), d * (6.f - i * .6f) + r.dir() * .8f, .55f, .2f, 1.3f);
      noiseAt(SX_BOOM, m, .9f, 1.35f);
      return true;
    }
  return false;
}
inline void War::leave(bool hurt) {
  if (!hero.inTank) return;
  hero.inTank = false;
  Tank &k = tank[0];
  k.parked = true, k.sp = 0, k.fire = 4;
  const vec3 f = yawDir(k.yaw), s{-f.z, 0, f.x}, q = k.p + s * 2.6f;
  player.toFoot({q.x, terrainY(q.x, q.z), q.z}, mcam.yaw);
  if (hurt) hero.hurt(.45f), hero.v = s * 4.f;
}
// The player at the controls: the sticks drive the hull, the view aims the gun.
inline void War::steer(const Input &in, float dt) {
  Tank &k = tank[0];
  k.t += dt, k.fire -= dt, k.kick = damp(k.kick, 0, 5, dt);
  player.tankAim = in.down[K_AIM];
  const float gas = clampf(in.ay + in.down[K_UP] - in.down[K_DOWN], -1, 1), turn = clampf(in.ax + in.down[K_RIGHT] - in.down[K_LEFT], -1, 1);
  k.sp = damp(k.sp, gas > 0 ? gas * 9.5f : gas * 5.f, gas == 0 ? 2.2f : 1.1f, dt);
  k.track = damp(k.track, turn * (k.sp < -.5f ? -.75f : .75f), 4, dt);
  k.yaw = wrapPi(k.yaw + k.track * dt);
  vec3 q = k.p + yawDir(k.yaw) * (k.sp * dt), n;
  const float x0 = PIT_X0 + 24, x1 = PIT_X1 - 24, z0 = PIT_Z0 + 16, z1 = PIT_Z1 - 16;
  if (q.x < x0 || q.x > x1 || q.z < z0 || q.z > z1) k.sp *= .9f;
  q.x = clampf(q.x, x0, x1), q.z = clampf(q.z, z0, z1);
  const vec3 w = q;
  W.collide(q, 1.7f, 1.3f, 2.2f, n);  // it rolls over sandbags, a digger stops it
  if (len(flat(q - w)) > .02f) k.sp *= .94f, player.shake = std::max(player.shake, .12f);
  k.p.x = q.x, k.p.z = q.z;
  lie(k, dt);
  // what the view points at, and the gun after it
  const vec3 d = fps.dir(mcam.yaw, mcam.pitch), eye = player.camEye;
  int who = -1;
  const float far_ = std::min(W.sight(eye, d, 260, true), ray(eye, d, 260, &who));
  k.aim = eye + d * (who == 0 ? 260.f : far_);
  const vec3 e = k.aim - xform(turretX(k), {1.2f, .42f, 0});
  k.turret = wrapPi(k.turret + clampf(wrapPi(atan2f(e.z, e.x) - k.turret), -1.15f * dt, 1.15f * dt));
  k.el = damp(k.el, clampf(atan2f(e.y, len(flat(e))), -.16f, .35f), 6, dt);
  if (in.hit[K_FIRE] && k.fire <= 0) {
    const mat4 X = turretX(k) * mTrans({1.2f, .42f, 0}) * mQuat(qaxis({0, 0, 1}, k.el));
    if (fire(k, xform(X, {200, 0, 0}))) k.fire = 2.4f, player.shake = std::max(player.shake, .55f), rumble(.9f, .6f, .22f);
  }
  if (fabsf(k.sp) > 3) rumble(.12f, 0, .05f);
  hero.p = k.p, hero.v = yawDir(k.yaw) * k.sp, hero.yaw = k.yaw;
  if (k.wreck) leave(true);
  else if (in.hit[K_ENTER]) leave(false);
}
inline void War::drive(Tank &k, float dt) {
  k.t += dt;
  k.kick = damp(k.kick, 0, 5, dt);
  if (k.wreck) {
    if (fmodf(k.t, .09f) < dt) fx.smoke(k.p + vec3{r.r(-.8f, .8f), 2.2f, r.r(-.5f, .5f)}, {.5f, 3.2f, .3f}, 1.5f, 1, 4), fx.fire(k.p + vec3{r.r(-1, 1), 2.1f, r.r(-.6f, .6f)}, {0, 1.8f, 0}, .7f, .6f);
    lie(k, dt);
    if (k.t > 40) begin(k.team, k);
    return;
  }
  if (&k == tank && hero.inTank) return;
  const float f = ahead(k.team), z = (k.p.z - WarField::CZ) * f;
  if ((k.stay -= dt) <= 0) k.stay = r.r(9, 18), k.goal = r.r(-85, 14);
  const float want = fabsf(k.goal - z) < 1.f ? 0.f : clampf(k.goal - z, -3.2f, 5.f);
  k.sp = k.parked ? 0 : damp(k.sp, want, 1.4f, dt);
  k.p.z += f * k.sp * dt;
  lie(k, dt);
  if ((k.look -= dt) <= 0) k.look = 1.2f, k.has = target(k);
  const vec3 o = xform(turretX(k), {1.2f, .42f, 0}), e = k.aim - o;
  const float yaw = k.has ? atan2f(e.z, e.x) : k.yaw, off = wrapPi(yaw - k.turret);
  k.turret = wrapPi(k.turret + clampf(off, -.55f * dt, .55f * dt));
  k.el = damp(k.el, k.has ? clampf(atan2f(e.y, len(flat(e))) + .004f, -.16f, .35f) : 0, 3, dt);
  k.fire -= dt;
  if (!k.has || k.fire > 0 || fabsf(off) > .02f) return;
  if (fire(k, k.aim)) k.fire = r.r(5, 8.5f);
}
inline void War::fly(float dt) {
  if (!jet.on && (raid -= dt) <= 0 && overT < 0) {
    raid = r.r(35, 60);
    jet = Jet();
    jet.on = true, jet.team = r.chance(.62f) ? 2 : 1, jet.bombs = 6;
    const float way = r.chance(.5f) ? 1.f : -1.f;
    jet.z = WarField::CZ + ahead(jet.team) * r.r(22, 62);
    jet.p = {WarField::CX - way * 620, PIT_Y + 62, jet.z}, jet.v = {way * 68, 0, 0};
    if (jet.team == 2) gDash.say("AIR RAID", hero.has[WP_RPG] ? "Bring it down with the RPG." : "Take cover!", 0xff5a4a, 4);
    else gDash.say("AIR SUPPORT", "Your side is dropping the bombs.", 0x6ee07a, 3);
  }
  if (jet.on) {
    jet.t += dt;
    if (jet.hp <= 0 && !jet.hit) {
      jet.hit = true, jet.t = 0;
      fx.explode(jet.p, 1.8f);
      noiseAt(SX_BOOM, jet.p, 1.2f, .9f);
      fell(jet.team, 6);
      gDash.say(jet.team == 2 ? "PLANE DOWN" : "WE LOST A PLANE", "", jet.team == 2 ? 0x6ee07a : 0xff5a4a, 3);
    }
    if (jet.hit) {
      jet.v.y -= 13 * dt, jet.roll += 3.4f * dt;
      if (fmodf(jet.t, .03f) < dt) fx.smoke(jet.p - norm(jet.v) * 5.f, jet.v * .1f, 1.9f, 1, 4), fx.fire(jet.p - norm(jet.v) * 4.f, jet.v * .5f, 1.3f, .4f);
    } else if (jet.bombs > 0) {  // let go so that the row falls about the middle of the pit
      const float way = sgn(jet.v.x), fall = sqrtf(2 * 62 / 9.81f), over = (jet.p.x + jet.v.x * fall - WarField::CX) * way + 52;
      if (over > (6 - jet.bombs) * 20.f)
        for (Bomb &b : bomb)
          if (!b.on) {
            b = {true, jet.p + vec3{0, -1.2f, jet.bombs % 2 ? 1.6f : -1.6f}, jet.v + vec3{0, -1, r.r(-1.5f, 1.5f)}};
            jet.bombs--;
            break;
          }
    }
    jet.p += jet.v * dt;
    if (jet.hit && jet.p.y < std::max(terrainY(jet.p.x, jet.p.z), waterY(jet.p.x, jet.p.z)) + 1) {
      jet.on = false;
      player.detonate(jet.p, 1.5f), fx.explode(jet.p + vec3{0, 2, 0}, 2.4f);
    } else if (fabsf(jet.p.x - WarField::CX) > 700)
      jet.on = false;
  }
  for (Bomb &b : bomb) {
    if (!b.on) continue;
    b.v.y -= 9.81f * dt;
    b.p += b.v * dt;
    if (b.p.y > terrainY(b.p.x, b.p.z) + .1f) continue;
    b.on = false;
    player.detonate({b.p.x, terrainY(b.p.x, b.p.z) + .1f, b.p.z}, 1);
  }
}
inline void War::step(float dt) {
  if (!gWar) return;
  if (pitInfantry()) {
    bloodCall<grid_quarry_decay>(&incoming,dt);
    fallWall(dt);
  }
  int n[3] = {};
  const bool capture=pitInfantry() && overT<0;
  auto present=[&](vec3 p,int team) {
    bloodCall<grid_quarry_presence>(&point,p.x-WarField::CX,p.y-PIT_Y,p.z-WarField::CZ,team);
  };
  if(capture && !hero.dead && hero.mode==PM_FOOT && !hero.inTank) present(hero.p,1);
  for (const Actor &q : police.a)
    if (q.on && q.team) {
      if(capture && !q.out && q.rag<0) present(q.p,q.team);
      if (!q.out) n[q.team]++, gDash.blip(q.p, q.team == 1 ? 0x6ee07a : 0xe03028, q.team == 1 ? BI_DOT : BI_ENEMY);
    }
  if(capture) {
    const int team=bloodCall<grid_quarry_claim>(&point,dt);
    if(team) fell(team);
  }
  if (pitMode().vehicles) {
    for (Tank &k : tank) {
      drive(k, dt);
      if (!k.wreck) gDash.blip(k.p, k.team == 1 ? 0x6ee07a : 0xe03028, BI_CAR);
    }
    fly(dt);
  }
  if (hero.mode == PM_FOOT && !hero.inTank) {
    hero.p = outOf(hero.p, .3f);
    if (tank[0].on && !tank[0].wreck && len(tank[0].p - hero.p) < 5.2f) gDash.hint("[F] Drive the tank", .25f);
  }
  if (overT < 0 && (left[1] <= 0 || left[2] <= 0)) {
    overT = 9;
    gDash.say(left[2] <= 0 ? "VICTORY" : "DEFEAT", "The next battle is about to start.", left[2] <= 0 ? 0x6ee07a : 0xff5a4a, 6);
  }
  if (overT >= 0) {
    if ((overT -= dt) <= 0) reset();
  } else if ((reserve -= dt) <= 0) {  // whoever fell is replaced from behind his own line, one at a time
    reserve = 1.1f;
    const int t = n[1] <= n[2] ? 1 : 2;
    if (n[t] < SIDE && n[t] < left[t]) police.recruit(t, base(t), ahead(t) * PI * .5f);
  }
  if (r.chance(dt * 7)) {  // what still burns from the day before
    const WarCover &h = WarField::covers()[(size_t)r.i(4) * 17 % WarField::covers().size()];
    const vec3 q = on(h.x + 4, h.z + 3) + flat(r.dir()) * .7f;
    fx.smoke(q + vec3{0, .5f, 0}, {1.0f, 3.0f, .4f}, 2.0f, .85f, 7), fx.fire(q, {0, 1.6f, 0}, .7f, .6f);
  }
  gDash.task = fmt("YOUR SIDE %d   ENEMY %d", left[1], left[2]);
}
