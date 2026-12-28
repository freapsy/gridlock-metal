// Fixed 120 Hz inputs through Street::step on the real road network.
// No renderer, sound device, game loop or saved game needed.
#define GAME_TEST
#include "../gridlock.cpp"
#include <cassert>

struct TrafficTest {
  static void pass(Vehicle &me, Vehicle &lead) {
    auto &t = traffic;
    t.survey();
    t.ag.assign(Traffic::AG, Traffic::Agent());
    t.cell.assign(1024, -1);
    int lane = -1;
    float best = 1e6f;
    for (int i = 0; i < (int)gMap.lane.size(); ++i) {
      const auto &l = gMap.lane[i];
      if (l.link || l.right < 0 || l.len < 60 || !t.geo[i].line || t.geo[l.right].shut) continue;
      const float near = len(l.p[0] - hero.p);
      if (near < best) best = near, lane = i;
    }
    assert(lane >= 0);
    const int right = gMap.lane[lane].right;
    vec3 dir, beside;
    t.eval(lane, 18, lead.p, dir);
    lead.q = me.q = qaxis({0, 1, 0}, -atan2f(dir.z, dir.x));
    hero.p = me.p = lead.p - dir * 10.f;
    hero.yaw = me.yaw();
    const bool joined = t.adopt(lead.id);
    assert(joined);
    auto &a = t.ag[0];
    assert(a.plan[0] == lane);
    a.p = lead.p;
    a.v = 8;
    a.rude = .2f;
    t.last = me.p;
    t.clock_ = gTime = 10;
    t.eval(right, 18, beside, dir);
    const int blocker = cars.spawn(VK_SEDAN, beside, hero.yaw, VM_SIM);
    gEvents.push(EV_HORN, me.p, 1, me.id, DR_PLAYER);
    gEvents.flip();
    t.hear(me.p);
    assert(nightTrafficMap.courtesy.willing && a.wait == 0);
    auto decide = [&] {
      gTime += .5f;
      t.obstacles();
      t.think(0);
      t.ponder(0, 32 * DT);
    };
    decide();
    assert(a.plan[0] == lane);
    cars.remove(blocker);
    decide();
    assert(a.plan[0] == right && a.sig == VL_RIGHT && a.sigT > 0);
    for (int i = 0; i < 120; ++i) t.move(0, DT);
    const float shift = dot(a.p - lead.p, lead.right());
    fprintf(stderr, "Blocked lane held. Gap opened, right indicator on, shifted %.2f m in 1 s.\n", shift);
    assert(shift > 1);
  }
};

static void intercept() {
  Street walk;
  W.cell.resize(World::GX * World::GZ);
  auto &net = life.net;
  net.cell.resize(WalkNet::CX * WalkNet::CZ);
  net.join(net.add({0,0,0}), net.add({35,0,0}), WalkNet::SIDE, -2, 2);
  net.index(0);
  hero.mode = PM_FOOT;
  hero.veh = -1;
  hero.p = {};
  hero.look = {1,0,0};
  hero.v = {1.5f,0,0};
  player.act = Player::A_MOVE;
  for (int i = 0; i < 2; ++i) {
    auto &n = life.npc[i];
    n.on = true;
    n.id = 41 + i;
    n.link = 0;
    n.p = {10.f + i * 1.4f,0,0};
  }
  auto &runner = life.npc[0], &owner = life.npc[1];
  owner.look.bag = 2;
  owner.look.bagC = {.14f,.12f,.46f};
  owner.kit = KT_LEFT;
  for (int i = 0; i < 1320; ++i) walk.step(DT);
  assert(walk.kind == Street::SNATCH && runner.thief && runner.look.bag == 2 && !owner.look.bag);
  assert(owner.mode == Life::M_GAWK && owner.fuss == 5.5f);
  const auto before = hero.cash;
  hero.p = runner.p - hero.look * 1.3f;
  hero.v = {};
  walk.step(DT);
  assert(runner.thief && !walk.returning);
  hero.v = hero.look * 4.f;
  walk.step(DT);
  assert(!runner.thief && !runner.look.bag && walk.returning && hero.cash == before);
  assert(owner.mode == Life::M_WALK);
  runner.on = false;
  hero.p = owner.p;
  walk.step(DT);
  const auto paid = hero.cash;
  walk.step(DT);
  assert(walk.kind == Street::NONE && paid >= before + 60 && paid == hero.cash);
  assert(owner.look.bag == 2 && owner.look.bagC.z == .46f && owner.cheer > 0);
  fprintf(stderr, "Intercepted on foot, returned the original bag after runner despawn, $%ld paid once.\n", paid-before);
}

int main() {
  gMap.build();
  missions.cur = -1;
  hero.p = {avX(A10), 0, stZ(47) - 40};
  hero.mode = PM_CAR;
  hero.veh = cars.spawn(VK_NSX, hero.p, -PI / 2, VM_SIM);
  auto &me = cars.v[hero.veh];
  me.driver = DR_PLAYER;
  const int other = cars.spawn(VK_CIVIC, me.at({0,0,3.4f}), -PI / 2, VM_RAIL);
  auto &c = cars.v[other];
  c.driver = DR_CIVIL;
  traffic.ag.resize(1);
  auto &d = traffic.ag.front();
  d.on = true;
  d.car = other;
  d.gen = c.gen;
  d.rude = .71f;
  d.honk = -4;
  for (int i = 0; i < 240; ++i) street.step(DT);
  assert(street.signal.offer > 0 && street.kind == Street::NONE);
  assert(!c.mission && c.driver == DR_CIVIL && gDash.tip.find("right") != std::string::npos);
  fprintf(stderr, "%s (%.0f m)\n", gDash.tip.c_str(), street.distance);
  me.in.horn = true;
  street.step(DT);
  assert(street.kind == Street::DARE && street.a == other && c.driver == DR_RACER && c.mission);
  street.end(60);
  assert(c.driver == DR_CIVIL && !c.mission);
  street.signal = {};
  d.honk = -4;
  street.step(DT);
  for (int i = 0; i < 900; ++i) street.step(DT);
  assert(street.signal.offer <= 0 && street.kind == Street::NONE && !c.mission);
  fprintf(stderr, "Honk accepted, driver released, held horn timed out.\n");
  traffic.ag.resize(Traffic::AG);
  street.wait = 1e6f;
  me.in.horn = false;
  const auto start = std::chrono::steady_clock::now();
  for (int i = 0; i < 12000; ++i) street.step(DT);
  const auto elapsed = std::chrono::steady_clock::now() - start;
  fprintf(stderr, "Stopped with one neighbour, %.1f ns per Street::step.\n",
          std::chrono::duration<double, std::nano>(elapsed).count() / 12000);
  TrafficTest::pass(me, c);
  intercept();
}
