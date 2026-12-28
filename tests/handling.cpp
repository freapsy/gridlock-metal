// Fixed 120 Hz inputs through the same tyres, springs and chassis as free
// play. Manhattan asphalt without streamed obstacles, graphics or saves.
#include <cassert>
#define GAME_TEST
#include "../gridlock.cpp"

struct Handling {
  float entry = 0, heading = 0, slip = 0, settled = 0, rate = 0, offset = 0, speed = 0;
};

// A negative counter duration denotes a plain steering test. Otherwise hold
// the handbrake through turn-in, release it and feed in gas plus opposite lock.
static Handling runCar(int kind, float speed, int hold, int counter = -1, float wet = 0, float dir = 1, int driver = DR_PLAYER, float gas = .6f) {
  gTime = 0;
  gEnv.wet = wet;
  const int i = cars.spawn(kind, {-33, 0, -1}, 0, VM_SIM);
  assert(i >= 0);
  auto &c = cars.v[i];
  c.driver = driver;
  c.v = {speed, 0, 0};
  c.gear = speed > 26 ? 3 : 2;
  for (int j = 0; j < 4; ++j) c.wv[j] = speed / axleOf(kind, j > 1).R;
  Handling h;
  const float deg = 180.f / PI;
  // Settle the suspension for 0.3 s before steering.
  for (int t = -36; t <= hold + 180; ++t) {
    c.in.hand = t >= 0 && t < hold && counter >= 0;
    c.in.steer = t < 0 ? 0 : t < hold ? dir : t < hold + counter ? -dir : 0;
    c.in.thr = t >= hold && counter >= 0 ? gas : 0;
    gTime += DT;
    cars.step(DT);
    if (t == hold - 1) h.entry = c.yaw() * deg;
    if (t == hold + 60) h.slip = atan2f(dot(c.v, c.right()), c.speed()) * deg;
    if (t == hold + 120) h.offset = c.p.z + 1;
  }
  h.heading = c.yaw() * deg;
  h.rate = -c.w.y * deg;
  h.settled = atan2f(dot(c.v, c.right()), c.speed()) * deg;
  h.speed = c.speed();
  cars.remove(i);
  return h;
}

int main() {
  W.cell.resize(World::GX * World::GZ);
  float heading[VK_SPORTBIKE]{};
  for (int kind = 0; kind < VK_SPORTBIKE; ++kind) {
    const auto straight = runCar(kind, 30, 0);
    const auto tap = runCar(kind, 30, 12);
    const auto turn = runCar(kind, 14, 72);
    heading[kind] = turn.heading;
    printf("%s: straight %.2f m, tap %.2f m, corner %.1f deg\n", VEH[kind].name, straight.offset, tap.offset, turn.heading);
    assert(fabsf(straight.offset) < .1f && straight.speed > 15);
    assert(tap.offset > .1f && tap.offset < 1.4f);
    assert(turn.heading > 7 && turn.heading < 50 && fabsf(turn.rate) < 5);
  }
  assert(heading[VK_SPORT] > heading[VK_SEDAN] + 5);
  assert(heading[VK_SEDAN] > heading[VK_BUS] + 5);

  // The civilian receives identical control values, bypassing its route
  // planner. Its response is the unchanged pre-assist handling reference.
  const auto traffic = runCar(VK_MUSCLE, 30, 12, -1, 0, 1, DR_CIVIL);
  assert(traffic.offset > 1.5f && traffic.offset < 1.7f);
  for (float wet : {0.f, .9f}) for (float dir : {-1.f, 1.f}) for (float gas : {0.f, .6f}) {
    const auto coast = runCar(VK_MUSCLE, 18, 54, 0, wet, dir, DR_PLAYER, gas);
    const auto caught = runCar(VK_MUSCLE, 18, 54, 24, wet, dir, DR_PLAYER, gas);
    printf("Bandit: wet %.1f, dir %.0f, gas %.1f, slip %.1f vs %.1f deg\n", wet, dir, gas, coast.slip, caught.slip);
    assert(caught.entry * dir > 25 && caught.entry == coast.entry);
    assert(fabsf(caught.slip) + 4 < fabsf(coast.slip));
    assert(caught.heading * dir > 5 && fabsf(caught.settled) < 5 && fabsf(caught.rate) < 8);
  }
}
