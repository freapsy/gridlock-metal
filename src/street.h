// Things that happen in the street by themselves while no job is running: a purse is snatched, two men come to blows, a driver takes up a challenge.
#pragma once
struct Street {
  enum Kind { NONE, SNATCH, ROW, DARE };
  int kind = NONE, a = -1, b = -1;  // SNATCH: a thief, b robbed. ROW: the two of them. DARE: a is the other car
  int ida = 0, idb = 0;
  float t = 0, wait = 50, askT = 0;
  bool down = false, met = false;
  vec3 to;
  Driver drv;
  Rng r{7117};
  static bool walker(const Life::Npc &n) {
    return n.on && n.mode == Life::M_WALK && n.rag < 0 && n.hp > 0 && !n.puppet && !n.vendor && !n.kit && n.mate < 0 && n.pal < 0 && !n.look.hold && n.link >= 0 && n.stun <= 0;
  }
  bool there(int i, int id) const { return i >= 0 && life.npc[i].on && life.npc[i].id == id; }
  void end(float pause) {
    if (kind == DARE && a >= 0 && cars.v[a].on) {
      Vehicle &c = cars.v[a];
      c.mission = false;
      c.in = VehCtl();
      if (c.driver == DR_RACER) c.driver = DR_CIVIL;
    }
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
  bool snatch() {
    if (!couple(9, 34, 9)) return false;
    auto &th = life.npc[a], &v = life.npc[b];
    if (th.look.fem && !v.look.fem) std::swap(a, b);
    auto &n = life.npc[a], &m = life.npc[b];
    kind = SNATCH, t = 0, down = met = false, ida = n.id, idb = m.id;
    n.look.bag = 3, n.look.bagC = {.42f, .05f, .07f}, n.lk = gWardrobe.put(n.look);
    n.guts = 1;
    life.flee(a, m.p, 40);
    n.thief = true;
    m.stopT = 0;
    life.look(m, n.p, 6);
    life.speak(m, L_ROBBED, true);
    life.shout(m, .6f);
    gDash.hint("A thief has snatched a purse. Knock him down", 4);
    return true;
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
  // The horn beside a car that waits: its driver may want to know who is faster.
  bool dare() {
    if (hero.veh < 0 || hero.mode != PM_CAR) return false;
    Vehicle &me = cars.v[hero.veh];
    if (!me.in.horn || len(me.v) > 5 || me.wrecked) return false;
    int i = cars.nearest(me.p, 5, [&](const Vehicle &c) {
      return c.id != me.id && c.driver == DR_CIVIL && !c.mission && !c.wrecked && c.s().cls == VC_CAR && c.kind != VK_BUS && c.kind != VK_TRUCK && len(c.v) < 5 && dot(c.fwd(), me.fwd()) > .8f;
    });
    if (i < 0) return false;
    const vec3 want = me.p + me.fwd() * 420.f;
    auto way = gMap.route(me.p, want, me.fwd());
    float L = 0;
    for (size_t k = 1; k < way.size(); k++) L += len(way[k] - way[k - 1]);
    if (L < 250 || L > 800) return false;
    Vehicle &c = cars.v[i];
    kind = DARE, a = i, ida = (int)c.gen, t = -3, to = way.back(), drv = Driver();
    c.mission = true, c.mode = VM_SIM, c.driver = DR_RACER, c.engine = true;
    gDash.say("STREET RACE", fmt("%d m, $200 to whoever is first", (int)L), 0xffc020, 2.6f);
    return true;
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
    if (kind == NONE) {
      if (!idle) return;
      if (!(askT > 0)) {
        if (dare()) return;
        ev.horn = hero.veh >= 0 && cars.v[hero.veh].in.horn;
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
        const vec3 d = n.p - hero.p;
        if (!down) ev.thief_dist = len(d);
        if (hero.veh < 0) ev.thief_flat_dist = len(flat(d));
      }
    }
    ev.kind = kind;
    ev.t = t;
    ev.wait = wait;
    ev.ask_t = askT;
    ev.dt = dt;
    ev.idle = idle;
    ev.has_heat = hero.heat > 0;
    ev.in_veh = hero.veh >= 0;
    ev.down = down;
    const auto plan = bloodCall<grid_city_events>(&ev);
    t = plan.t;
    wait = plan.wait;
    askT = plan.ask_t;
    down = plan.down;
    if (plan.try_spawn) {
      r.chance(.55f) ? snatch() : row();
      return;
    }
    if (ev.valid_pair && plan.blip_kind != 0) {
      auto &n = life.npc[a], &m = life.npc[b];
      if (down && plan.clear_thief) n.thief = false;
      gDash.blip(n.p, plan.blip_colour, BI_DOT, false, plan.blip_kind == 1 ? "Thief" : "Purse");
      if (plan.robbed_alert) life.look(m, n.p, 4), life.speak(m, L_ROBBED, true), life.shout(m, .4f);
      if (plan.hint_got_away) gDash.hint("The thief got away", 3);
      if (!down && plan.clear_thief) n.thief = false;
      if (plan.pickup_purse) {
        n.look.bag = 0, n.lk = gWardrobe.put(n.look);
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
