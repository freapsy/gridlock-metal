// Headless integration check. Exercise the real call, map and officer paths
// on an isolated collision grid without rendering or opening a saved game.
#define GAME_TEST
#include "../gridlock.cpp"
#include <cassert>

int main() {
  W.cell.resize(World::GX * World::GZ);
  const vec3 scene{-33, 0, -1}, hidden{-3, 0, -1};
  const float dt = 1.f / 60;
  hero.p = scene;
  police.crime(.9f, 1, scene);
  assert(!police.wanted() && police.call.delay == 0);

  police.heli.on = true;
  police.heli.p = scene + vec3{0, 20, 0};
  assert(police.witness(scene) == 2);
  // A solid roof must also block the helicopter's witness check.
  W.sol.push_back({SOL_BOX, scene.x, scene.z, 1, 1, 1, 0, 3, 4, 4, 0, SF_METAL, false});
  W.mark.push_back(0);
  W.cell[World::cz(scene.z) * World::GX + World::cx(scene.x)].push_back(0);
  assert(police.witness(scene) == 0);
  police.heli.on = false;

  auto &witness = life.npc[0];
  witness.on = true;
  witness.p = scene + vec3{2, 0, 0};
  hero.mode = PM_CAR;
  hero.veh = 0;
  auto &car = cars.v[0];
  car.on = true;
  car.kind = VK_CAB;
  car.gen = 40;
  car.p = scene;
  police.crime(.9f, 1, scene);
  assert(!police.wanted() && police.call.delay > 0);
  // A different car can even reuse the old vehicle slot.
  car.gen = 41;
  hero.p = car.p = hidden;
  for (int i = 0; i < 310 && !police.wanted(); i++) police.watch(dt);
  assert(hero.stars() == 1 && gDash.search && police.known == 41);
  assert(len(gDash.searchAt - scene) < .01f);

  auto &cop = police.a[0];
  cop.on = true;
  cop.job = Actor::HUNT;
  cop.p = scene + vec3{10, 0, 0};
  police.tick = 22;
  police.act(0, dt);
  assert(cop.sees && cop.v.x < 0 && police.known == 41);
  cop.p = hidden - vec3{10, 0, 0};
  police.tick = 44;
  police.act(0, dt);
  police.watch(dt);
  assert(!gDash.search && police.known == 42 && len(police.last - hidden) < .01f);
  fprintf(stderr, "PASS witness at -33, search at -33, changed car ignored at 20 m and identified at 10 m\n");

  police.clear();
  police.rankT = 0;
  police.beatT = police.crookT = 100;
  cop.job = Actor::BEAT;
  cop.id = 20001;
  cop.p = scene + vec3{1.2f, 0, 0};
  cop.v = {};
  witness.mode = Life::M_DOWN;
  witness.id = 42;
  witness.hp = .35f;
  witness.bleed = .02f;
  static Snap snapshot;
  for (int i = 0; i < 160; ++i) {
    police.dispatch(dt);
    police.act(0, dt);
    if (i == 60) {
      police.write(snapshot);
      const auto &pose = snapshot.npc[NPC_N];
      assert(pose.pose == PK_AIM && pose.item == 0 && pose.cheer > .9f);
      assert(witness.bleed > 0);
    }
    if (!witness.bleed) break;
  }
  assert(witness.bleed == 0 && witness.hp == .35f && !police.aid.officer);
  fprintf(stderr, "PASS idle officer kneels unarmed and stops bleeding without restoring HP\n");
}
