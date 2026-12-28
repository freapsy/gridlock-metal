// The actual row of newspaper boxes on West 47th, with saves disabled.
// A kick has to go through the normal foot animation before anything moves.
#define LOOK_LIBRARY
#include "look.cpp"
#include <cassert>

static int fixture(vec3 p) {
  int s = -1;
  W.ray(p + vec3{0, 1.5f, 0}, {0,-1,0}, 1.45f, true, &s);
  assert(s >= 0 && W.sol[s].prop >= 0);
  return W.sol[s].prop;
}
int main() {
  boot(true);
  quick = true;
  game.in.hit[K_OK] = true;
  step(2);
  assert(game.mode == Game::PLAY && !gWar && !gBlock);
  fps.on = false;
  hero.weapon = WP_FISTS;
  int row[4];
  for (int i=0; i<4; ++i) {
    row[i] = fixture({-9.3f + i*.55f, CURB, -6.75f});
    assert(W.props[row[i]].kind == Kit::newsKind(i));
  }
  const int bin = fixture({-37.3f, CURB, -6.8f});
  assert(W.props[bin].kind == PR_TRASH);
  player.toFoot({-10.3f, CURB, -6.75f}, 0);
  mcam.yaw = 0;
  step(2);
  game.in.hit[K_HEEL] = true;
  step(6);
  assert(!W.props[row[0]].broken && player.clip == &CL_KICK);
  step(21);
  int down = 0;
  for (int id : row) down += W.props[id].broken;
  fprintf(stderr,"47th St, one kick: %d/4 boxes down, %zu coins, yaw %.3f\n", down, places.coins.size(), hero.yaw);
  assert(down == 4 && places.coins.size() == 4);
  step(18);
  player.toFoot({-38.3f, CURB, -6.8f}, 0);
  mcam.yaw = 0;
  step(2);
  game.in.hit[K_HEEL] = true;
  step(21);
  assert(W.props[bin].broken);
  // Let the same piece come to rest, then hit it again in the other direction.
  for (int i=0; i<300; ++i) debris.step(1.f/60);
  int slot = -1;
  for (int i=0; i<DEB_N; ++i) {
    const auto &b = debris.b[i];
    if (b.on && b.mesh == PR_TRASH && len(b.c - hero.p) < 10) slot = i;
  }
  assert(slot >= 0);
  const auto &b = debris.b[slot];
  const float travel = len(flat(b.c - W.props[bin].p));
  fprintf(stderr,"bin: %.2f m, rest %d\n",travel,b.still);
  assert(b.still && travel > 1.f);
  const auto before = gEvents.now.size();
  const auto again = bootProp(b.c + vec3{1,0,0}, {-1,0,0}, 1.25f);
  assert(again.slot == slot && !b.still && b.v.x < -3 && gEvents.now.size() == before);
  assert(saves.writes == 0);
  fprintf(stderr,"second kick: %.2f m/s, no duplicate break\n", b.v.x);
  _Exit(0);
}
