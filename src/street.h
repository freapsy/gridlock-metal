// Things that happen in the street by themselves while no job is running: a purse is snatched, two men come to blows, a driver takes up a challenge.
#pragma once
struct Street {
  enum Kind { NONE, SNATCH, ROW, DARE };
  int kind = NONE, a = -1, b = -1;  // SNATCH: a thief, b robbed. ROW: the two of them. DARE: a is the other car
  int ida = 0, idb = 0;
  float t = 0, wait = 50, distance = 0;
  gridlock_CitySignal signal{};
  bool down = false, returning = false, first = true;
  int bag = 3;
  vec3 bagColour;
  vec3 to;
  Driver drv;
  Rng r{7117};
  static bool walker(const Life::Npc &n, int allowed = 0) {
    return n.on && n.mode == Life::M_WALK && n.rag < 0 && n.hp > 0 && !n.puppet && !n.vendor && !(n.kit & ~allowed) && n.mate < 0 && n.pal < 0 && !n.look.hold && n.link >= 0 && n.stun <= 0;
  }
  bool there(int i, int id) const { return i >= 0 && life.npc[i].on && life.npc[i].id == id; }
  void end(float pause) {
    if (kind == DARE && a >= 0 && cars.v[a].on && (int)cars.v[a].gen == ida) {
      Vehicle &c = cars.v[a];
      c.mission = false;
      c.in = VehCtl();
      if (c.driver == DR_RACER) c.driver = DR_CIVIL;
    }
    first = returning = false;
    kind = NONE;
    a = b = -1;
    wait = pause;
  }
  // Two passers-by the player can see, close to each other.
  bool couple(float lo, float hi, float apart_) {
    float best = apart_;
    a = -1;
    for (int i = 0; i < NPC_N; i++) {
      const auto &p = life.npc[i];
      const float d = len(p.p - hero.p);
      if (!walker(p) || d < lo || d > hi || fabsf(p.p.y - hero.p.y) > 2 || dot(flat(p.p - hero.p), yawDir(cam.yaw)) < d * .5f) continue;
      for (int k = 0; k < i; k++) {
        const auto &q = life.npc[k];
        if (const float e = len(q.p - p.p); walker(q) && e < best) best = e, a = i, b = k;
      }
    }
    return a >= 0;
  }
  void passing() {
    gridlock_CityWalker rows[NPC_N];
    size_t count = 0;
    for (int i = 0; i < NPC_N; ++i) {
      const auto &n = life.npc[i];
      if (!walker(n, KT_LEFT) || size_t(n.link) >= life.net.link.size()) continue;
      const vec3 d = n.p - hero.p;
      rows[count++] = {i, {d.x, d.y, d.z}, dot(d, hero.look), n.look.bag, life.net.link[n.link].kind == WalkNet::CROSS};
    }
    const auto pick = bloodCall<grid_city_snatch>(rows, count);
    if (pick.thief < 0) return;
    auto &n = life.npc[pick.thief], &m = life.npc[pick.owner];
    const vec3 chest{0, 1.25f, 0};
    if (!W.clear(hero.p + chest, n.p + chest) || !W.clear(n.p + chest, m.p + chest)) return;
    a = pick.thief;
    b = pick.owner;
    bag = m.look.bag;
    bagColour = m.look.bagC;
    m.look.bag = 0;
    m.kit &= ~KT_LEFT;
    m.lk = gWardrobe.put(m.look);
    takeBag();
  }
  bool snatch() {
    if (!couple(9, 34, 9)) return false;
    auto &th = life.npc[a], &v = life.npc[b];
    if (th.look.fem && !v.look.fem) std::swap(a, b);
    bag = 3;
    bagColour = {.42f, .05f, .07f};
    takeBag();
    return true;
  }
  void takeBag() {
    auto &n = life.npc[a], &m = life.npc[b];
    kind = SNATCH, t = 0, down = returning = false, ida = n.id, idb = m.id;
    n.look.bag = bag, n.look.bagC = bagColour, n.lk = gWardrobe.put(n.look);
    n.guts = 1;
    life.flee(a, m.p, 40);
    n.droppedBag = {};
    n.thief = true;
    life.look(m, n.p, 6);
    life.speak(m, L_ROBBED, true);
    life.shout(m, .6f);
    gDash.hint("Bag snatched! Run up to the thief to grab it back", 4);
  }
  bool row() {
    if (!couple(6, 30, 6)) return false;
    kind = ROW, t = 0;
    for (int i : {a, b}) {
      auto &n = life.npc[i];
      n.mode = Life::M_FIGHT, n.foe = i == a ? b : a;
      n.t = 0, n.a = 9, n.b = 0, n.cool = r.r(.2f, 1.2f), n.fuss = r.r(14, 22), n.next = -1, n.hold = HD_NONE;
    }
    ida = life.npc[a].id, idb = life.npc[b].id;
    life.speak(life.npc[a], L_ROW, true);
    life.shout(life.npc[a], .5f);
    return true;
  }
  // Check the route before making an offer. The goal stays put while the
  // two cars creep up to the light.
  bool course(const Vehicle &me) {
    const vec3 want = me.p + me.fwd() * 420.f;
    auto way = gMap.route(me.p, want, me.fwd());
    distance = 0;
    for (size_t k = 1; k < way.size(); k++) distance += len(way[k] - way[k - 1]);
    if (distance < 250 || distance > 800) return false;
    to = way.back();
    return true;
  }
  bool dare(int i = -1) {
    if (hero.veh < 0 || hero.mode != PM_CAR) return false;
    Vehicle &me = cars.v[hero.veh];
    if (!me.in.horn || len(me.v) > 5 || me.wrecked) return false;
    if (i < 0) {
      // Direct challenge for a pair placed outside the traffic simulation.
      i = cars.nearest(me.p, 5, [&](const Vehicle &c) {
        return c.id != me.id && c.driver == DR_CIVIL && !c.mission && !c.wrecked && c.s().cls == VC_CAR && c.kind != VK_BUS && c.kind != VK_TRUCK && len(c.v) < 5 && dot(c.fwd(), me.fwd()) > .8f;
      });
      if (i < 0 || !course(me)) return false;
    }
    Vehicle &c = cars.v[i];
    kind = DARE, a = i, ida = (int)c.gen, t = -3, drv = Driver();
    c.mission = true, c.mode = VM_SIM, c.driver = DR_RACER, c.engine = true;
    gDash.say("STREET RACE", fmt("%d m, $200 to whoever is first", (int)distance), 0xffc020, 2.6f);
    return true;
  }
  bool meet(const Vehicle &me) {
    gridlock_CityNeighbour rows[VEH_MAX];
    Traffic::Agent *source[VEH_MAX];
    size_t n = 0;
    for (auto &driver : traffic.ag) {
      if (!driver.on || driver.car < 0 || driver.st != Traffic::T_DRIVE) continue;
      const auto &c = cars.v[driver.car];
      if (!c.on || c.gen != driver.gen || c.driver != DR_CIVIL || c.mission || c.wrecked || c.s().cls != VC_CAR) continue;
      const vec3 local = me.local(c.p);
      source[n] = &driver;
      rows[n++] = {c.gen, c.kind, quickCar(c.kind), local.x, local.z, local.y, dot(c.fwd(), me.fwd()),
                   driver.v, driver.rude, driver.honk, driver.halt, driver.panic, driver.way, driver.limp, driver.foe >= 0};
    }
    const auto reply = bloodCall<grid_city_reply>(&signal, rows, n);
    if (reply.index < 0) return false;
    auto &driver = *source[reply.index];
    if (reply.race) return dare(driver.car);
    if (reply.horn > 0) {
      driver.honk = reply.horn;
      nightTrafficSound(traffic, driver, reply.volume);
    }
    if (reply.invite && !course(me)) signal.offer = 0;
    if (signal.offer > 0)
      gDash.hint(reply.right ? "Driver on your right wants to race. Honk to accept" :
                               "Driver on your left wants to race. Honk to accept", .3f);
    return false;
  }
  void step(float dt) {
    static_assert(NONE == 0 && SNATCH == 1 && ROW == 2);
    const bool idle = missions.cur < 0 && !hero.dead && !hero.busted && gInside < 0;
    // The race has its own Blood decision. Do not call both on the same tick.
    if (kind == DARE) {
      t += dt;
      return race(dt, idle);
    }
    gridlock_CityEventsInput ev{};
    Debris::Bit *loose = nullptr;
    vec3 target{};
    ev.foot = hero.mode == PM_FOOT && player.act == Player::A_MOVE;
    ev.board = hero.mode == PM_BOARD;
    ev.first = first;
    ev.returning = returning;
    if (kind == NONE) {
      const Vehicle *me = hero.veh >= 0 ? &cars.v[hero.veh] : nullptr;
      if (me || signal.player) {
        const gridlock_CityDrive drive{me ? me->gen : 0u, me ? len(me->v) : 0.f, me ? me->kind : -1,
            idle, me && hero.mode == PM_CAR, me && me->wrecked, hero.heat > 0, me && me->in.horn};
        if (bloodCall<grid_city_signal>(&signal, dt, &drive) && me && meet(*me)) return;
        ev.offered = signal.offer > 0;
      }
      if (!idle) return;
      ev.speed = len(flat(hero.v));
    } else if (returning) {
      if (there(b, idb)) {
        const auto &owner = life.npc[b];
        ev.valid_pair = true;
        ev.m_up = Life::up(owner);
        ev.owner_dist = len(owner.p - hero.p);
        if (ev.owner_dist < 3) ev.visible = W.clear(hero.p + vec3{0, 1, 0}, owner.p + vec3{0, 1, 0});
      }
    } else if (there(a, ida) && there(b, idb)) {
      const auto &n = life.npc[a], &m = life.npc[b];
      ev.valid_pair = true;
      if (kind == ROW) {
        ev.n_foe = n.foe;
        ev.m_foe = m.foe;
      } else {
        ev.n_rag = n.rag;
        ev.n_hp = n.hp;
        ev.n_mode_down = n.mode == Life::M_DOWN;
        ev.n_mode_flee = n.mode == Life::M_FLEE;
        ev.n_thief = n.thief;
        ev.m_up = Life::up(m);
        ev.m_walk = m.mode == Life::M_WALK;
        ev.m_crossing = size_t(m.link) < life.net.link.size() && life.net.link[m.link].kind == WalkNet::CROSS;
        ev.m_watching = m.mode == Life::M_GAWK && m.lines == &L_ROBBED;
        if (n.droppedBag.slot >= 0) {
          loose = &debris.b[n.droppedBag.slot];
          ev.drop_id = n.droppedBag.id;
          ev.live_id = loose->on ? loose->dropId : 0;
        }
        target = loose ? loose->c : n.p;
        const vec3 d = target - hero.p;
        ev.target_dist = len(d);
        if (ev.foot && ev.target_dist < 3) {
          const vec3 toward = norm(flat(d));
          ev.facing = dot(hero.look, toward);
          ev.approach = dot(hero.v, toward);
          ev.visible = W.clear(hero.p + vec3{0, 1, 0}, loose ? target : target + vec3{0, 1, 0});
        }
      }
    }
    ev.kind = kind;
    ev.t = t;
    ev.wait = wait;
    ev.dt = dt;
    ev.idle = idle;
    ev.has_heat = hero.heat > 0;
    ev.in_veh = hero.veh >= 0;
    ev.down = down;
    const auto plan = bloodCall<grid_city_events>(&ev);
    t = plan.t;
    wait = plan.wait;
    down = plan.down;
    if (plan.look_for_bag) return passing();
    if (plan.try_spawn) {
      r.chance(.55f) ? snatch() : row();
      return;
    }
    if (ev.valid_pair && (plan.blip_kind != 0 || plan.clear_thief)) {
      auto &m = life.npc[b];
      if (!returning) {
        auto &n = life.npc[a];
        if (plan.owner_watch > 0) {
          m.mode = Life::M_GAWK;
          m.goal = m.p;
          m.t = 0;
          m.fuss = plan.owner_watch;
          m.act = Life::AC_NONE;
          m.hold = HD_NONE;
          m.lines = &L_ROBBED;
        }
        if (plan.owner_track) life.look(m, n.p, .3f);
        if (plan.owner_release) life.resume(m);
        if (plan.clear_thief) n.thief = false;
        if (plan.caught) {
          if (loose) loose->on = false;
          else n.look.bag = 0, n.lk = gWardrobe.put(n.look);
          returning = true;
          gDash.hint("You got the bag. Bring it back to the owner", 3);
        } else if (plan.blip_kind) {
          gDash.blip(target, plan.blip_colour, BI_DOT, false, plan.blip_kind == 1 ? "Thief" : "Purse");
        }
        if (plan.robbed_alert) life.look(m, n.p, 4), life.speak(m, L_ROBBED, true), life.shout(m, .4f);
        if (plan.hint_got_away) gDash.hint("The thief got away", 3);
      }
      if (plan.blip_kind == 3) gDash.blip(m.p, plan.blip_colour, BI_DOT, false, "Bag owner");
      if (plan.returned_purse) {
        m.look.bag = bag;
        m.look.bagC = bagColour;
        m.kit |= KT_LEFT;
        m.lk = gWardrobe.put(m.look);
        places.pay(plan.reward_base + plan.reward_step * r.i(plan.reward_rolls), "Reward for the purse");
        if (plan.grateful) life.look(m, hero.p, 4), life.speak(m, L_GRATEFUL, true), m.cheer = 1;
      }
    }
    if (plan.end_event) end(r.r(plan.end_pause_lo, plan.end_pause_hi));
  }
  void race(float dt, bool idle) {
    Vehicle &c = cars.v[a];
    if (!c.on || (int)c.gen != ida || c.wrecked || c.driver != DR_RACER) return end(60);

    const auto result = bloodCall<grid_race>(idle, hero.veh >= 0, t, dt, len(flat(to - hero.p)), len(flat(to - c.p)));
    if (result.cancelled) {
      gDash.hint("The race is off", 2.5f);
      return end(60);
    }
    beacons.add(onLand(to), 6, 0xffc020, false);
    gDash.blip(to, 0xffc020, BI_DOT, true, "Finish");
    gDash.blip(c.p, 0xff5040, BI_CAR, false, "Rival");
    if (t < 0) {
      c.in = VehCtl(), c.in.hand = true;

      if (result.countdown) gDash.say(std::to_string(result.countdown), "", 0xffc020, .8f), snd.play(SX_BELL, .5f, 0, .8f);
      return;
    }
    if (result.go) gDash.say("GO!", "", 0x7af08a, .9f), snd.play(SX_BELL, .8f, 0, 1.4f);
    drv.drive(c, to, {0, 0, 0}, result.speed, true, dt);
    if (result.result > 0) {
      places.pay(200, "First across the line");
      end(r.r(40, 80));
    } else if (result.result < 0) {
      gDash.say("BEATEN", "The other one was faster", 0xff6050, 3);
      end(r.r(40, 80));
    }
  }
};
static Street street;
