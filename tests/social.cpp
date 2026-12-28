// A single pedestrian on 47th Street. Run with GRIDLOCK_SAVES= build/social.
#define LOOK_LIBRARY
#include "look.cpp"
#include <cassert>

int main(int argc, char **argv) {
  boot(true);
  gStory = false;
  quick = true;
  game.in.hit[K_OK] = true;
  step(2);
  player.toFoot({-33, .18f, -9}, 0);
  mcam.yaw = mcam.pitch = 0;
  step(15);
  gDash.line.clear();
  gDash.tipT = 0;
  life.hushT = 50;
  for (auto &q : life.npc) q.on = false;
  auto &n = life.npc[0];
  auto place = [&] {
    n = Life::Npc{};
    n.p = hero.p + vec3{1.8f, 0, 0};
    n.on = true;
    n.want = 0;
    n.guts = .8f;
    n.id = 987;
  };
  auto press = [] {
    game.in.hit[K_ACT] = true;
    step(1);
  };
  place();
  step(6);
  fprintf(stderr, "Hint: %s (%g), at %.1f,%.1f,%.1f, mode %d job %d\n", gDash.tip.c_str(), gDash.tipT, hero.p.x, hero.p.y, hero.p.z, n.mode, missions.cur);
  assert(gDash.tipT > 0 && gDash.tip == "E: say hello");
  press();
  assert(n.social.visits == 1 && n.say && n.sayT > 0);
  fprintf(stderr, "First: %s\n", n.say);
  press();
  step(45);
  const auto &pose = game.cur.npc[0];
  fprintf(stderr, "Facing %.3f, gesture %d weight %.2f, talk %.2f\n", dot(yawDir(n.yaw), norm(flat(hero.p - n.p))), pose.hold, pose.phone, pose.talk);
  assert(n.social.visits == 1 && dot(yawDir(n.yaw), norm(flat(hero.p - n.p))) > .9f);
  assert(pose.hold == HD_HAIL && pose.phone > .8f && pose.talk > .7f);
  if (argc > 1) {
    quick = false;
    step(1);
    png(argv[1]);
    quick = true;
  }
  // With the optional voice pack the actual recording determines duration.
  step(124);
  if (n.sayT > 0) step(int(ceilf(n.sayT * 60)) + 2);
  press();
  assert(n.social.visits == 2 && n.say && n.sayT > 0);
  fprintf(stderr, "Repeat: %s\n", n.say);
  // Walk into the same pedestrian, keeping the real contact and recovery path.
  n.p = n.home = hero.p + vec3{.4f, 0, 0};
  life.mv = {2, 0, 0};
  life.spd = 2;
  life.person(0, DT, false);
  assert(n.social.wary > gTime && n.social.weight == 0 && n.stun > 0);
  step(160);
  if (n.sayT > 0) step(int(ceilf(n.sayT * 60)) + 2);
  press();
  step(22);
  fprintf(stderr, "Shoulder: %s, gesture %d\n", n.say, game.cur.npc[0].hold);
  assert(n.sayT > 0 && game.cur.npc[0].hold == HD_POINT);
  player.toFoot(inter.rooms[0].door, 0);
  step(5);
  place();
  press();
  assert(n.social.visits == 0 && places.busy());
  fprintf(stderr, "Shop took the action. Memory %zu bytes per NPC.\n", sizeof(n.social));
  W.shut();
  _Exit(0);
}
