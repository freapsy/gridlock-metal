// First person: pictures of hands and weapons, and a run through everything that has rules. Never reads or writes the saved game.
//   fps gl|metal shots DIR [name]     GRIDLOCK_TUNE=file sets the numbers of tune() without a new build
//   fps gl|metal rules
//   fps gl|metal craft | air          boats, helicopters, aeroplanes, diving | the airfield
#define LOOK_LIBRARY
#include "look.cpp"
#include "ride.h"
#include "foreign.h"
#include <sys/time.h>
#include <sys/stat.h>
#include <cerrno>
#include <csignal>
#include <fcntl.h>
#include <poll.h>
#include <unistd.h>
static int bad = 0;
static void check(bool ok, const char *what) {
  fprintf(stderr, "%s  %s\n", ok ? "ok  " : "FAIL", what);
  bad += !ok;
}
static void check(const char *what, bool ok, const std::string &seen) { check(ok, (std::string(what) + (seen.empty() ? "" : " (" + seen + ")")).c_str()); }
static void press(int k) { game.in.hit[k] = true, step(1); }
static void hold_(int k, bool d) { game.in.hit[k] = d && !game.in.down[k], game.in.down[k] = d; }
static void start() {
  game.in = Input();
  game.in.hit[K_OK] = true;
  step(2);
  R.lite = false;
  hud.help = false;
  gEnv.rate = 0;
  player.toFoot({-33, 0, -1}, 0);
  mcam.yaw = 0, mcam.pitch = 0;
  hero.has[WP_BAT] = true;
  step(50);
}
static void calm() { for (int &o : life.ragOf) o = -1;  /* the tests overwrite whoever lay there */  // an empty street
  for (auto &n : life.npc) n.on = false;
}
// Boats, a helicopter and an aeroplane; and what holds under water. Its own mode, so that it can run beside the other rules.
static void craftRules() {
  calm();
  auto hold = [&](std::vector<int> k, int n) {
    for (int i = 0; i < n; i++) {
      for (int q : k) game.in.down[q] = true;
      step(1);
    }
    for (int q : k) game.in.down[q] = false;
  };
  const float was = gSea;
  gSea = .5f;
  float lo = 9, hi = -9;
  for (int i = 0; i < 400; i++) lo = std::min(lo, swellAt(-760 + i * .7f, 30)), hi = std::max(hi, swellAt(-760 + i * .7f, 30));
  check(lo > -.02f && hi > .15f && hi < 1.2f, "the river has waves that never fall below its level");
  gSea = was;
  W.stream({-560, 2, 900}, {0, 0, 1}, true);
  player.toFoot({-561.5f, CURB, 927.2f}, 0), step(20);
  check(player.nearCraft == 2, "a jet ski lies at the heliport pier");
  press(K_ENTER), step(80);
  check(hero.mode == PM_CRAFT && crafts.mine == 2 && crafts.c[2].on, "F gets on and starts it");
  hold({K_UP}, 600);
  const Craft &ski = crafts.c[2];
  fprintf(stderr, "      jet ski: %.1f m/s, %.1f above the water, hp %.2f\n", len(ski.v), ski.p.y - waterY(ski.p.x, ski.p.z), ski.hp);
  check(len(ski.v) > 14 && len(ski.v) < 30 && fabsf(ski.p.y - waterY(ski.p.x, ski.p.z)) < 1.6f && ski.Y().y > .7f, "it planes across the river, the right way up");
  const float h0 = ski.heading();
  hold({K_UP, K_RIGHT}, 120);
  check(wrapPi(ski.heading() - h0) > .5f, "and turns to the right");
  step(500), press(K_ENTER), step(40);
  check(hero.mode == PM_SWIM && crafts.mine < 0, "F in the middle of the river: into the water");
  const float air = hero.air;
  hold({K_X}, 400);
  fprintf(stderr, "      diving %d, %.1f m down, air %.2f\n", player.diving, player.sunk, hero.air);
  check(player.diving && player.sunk > 2 && hero.air < air - .05f, "X dives and uses up his breath");
  hold({K_OLLIE}, 500);
  check(!player.diving || player.sunk < .3f, "SPACE brings him up again");
  calm();
  W.stream({-530, 2, 940}, {0, 0, 1}, true);
  player.toFoot({-524, CURB, 944.8f}, 0), step(30);
  check(player.nearCraft == 6, "a helicopter stands on the pier");
  press(K_ENTER), step(500);
  Craft &heli = crafts.c[6];
  fprintf(stderr, "      rotor %.2f, height %.2f, touch %d, hp %.2f\n", heli.rotor, heli.p.y, heli.touch, heli.hp);
  check(hero.mode == PM_CRAFT && heli.rotor > .95f && heli.touch > 2, "its rotor turns and it stays on its skids");
  hold({K_OLLIE}, 700);
  const float up = heli.p.y;
  step(300);
  fprintf(stderr, "      climbed to %.1f, after letting go %.1f at %.1f m/s, tilt %.2f\n", up, heli.p.y, len(heli.v), heli.Y().y);
  check(up > 25 && fabsf(heli.p.y - up) < 8 && len(heli.v) < 3 && heli.Y().y > .97f, "SPACE climbs, and with no key it hovers");
  hold({K_UP}, 700);
  check(len(flat(heli.v)) > 20 && heli.p.y > 12, "W flies forward and keeps its height");
  step(700);
  PadState pad;
  pad.on = true;
  PadPlay pp;
  Held held;
  auto padRun = [&](int n) { for (int i = 0; i < n; i++) pp.step(pad, DT, game.in, held), step(1); };
  padRun(4);
  const float y0 = heli.p.y;
  pad.rt = 1, padRun(240);
  check(heli.p.y > y0 + 6, "on the controller RT climbs");
  pad.rt = 0, pad.b[PB_RB] = true;
  const float q0 = heli.heading();
  padRun(150);
  check(wrapPi(heli.heading() - q0) > .4f, "RB turns the nose to the right");
  pad = PadState(), padRun(3), game.in = Input(), gPad = false;
  press(K_ENTER), step(30);
  check(hero.mode == PM_RAGDOLL || hero.dead, "getting out up there is a fall");
  calm();
  crafts.reset(6);
  W.stream({-760, 2, 300}, {0, 0, 1}, true);
  crafts.put(9, CK_PLANE, {-760, 90, 500}, -PI / 2, {1, 1, 1});
  Craft &pl = crafts.c[9];
  pl.v = {0, 0, -45}, pl.on = true, pl.thr = .7f, pl.rotor = .8f;
  player.aboardCraft(9), step(600);
  fprintf(stderr, "      plane: %.1f m/s at %.1f m, up %.2f\n", len(pl.v), pl.p.y, pl.Y().y);
  check(pl.p.y > 60 && pl.p.y < 160 && len(pl.v) > 30 && pl.Y().y > .9f, "an aeroplane flies level by itself");
  const float p0 = pl.p.y;
  hold({K_DOWN, K_OLLIE}, 240);
  check(pl.p.y > p0 + 10, "S pulls it up");
  for (int i = 0; i < 6; i++) step(120), fprintf(stderr, "      hands off: %.0f m/s, %.0f m, up %.2f, nose %.2f\n", len(pl.v), pl.p.y, pl.Y().y, pl.X().y);
  check(pl.Y().y > .85f && len(pl.v) > 30 && pl.p.y > 40, "and with no hand on the stick it finds back to level flight");
  const float t0 = pl.heading();
  hold({K_RIGHT}, 60);
  const float lean = asinf(clampf(-pl.Z().y, -1, 1));
  hold({K_DOWN}, 200);
  fprintf(stderr, "      leaning %.2f turns it by %.2f, %.0f m/s\n", lean, wrapPi(pl.heading() - t0), len(pl.v));
  check(wrapPi(pl.heading() - t0) > .3f, "banking to the right turns it to the right");
  player.toFoot({-33, 0, -1}, 0), step(5);
  check(crafts.mine < 0, "a job that puts him elsewhere takes him out of it");
  crafts.c[9] = Craft();
  crafts.init(), W.stream({-33, 2, -1}, {0, 0, 1}, true), police.clear(), hero.heat = 0, step(30);
}
// The airfield: its tower, its runway and the way there. Beside the other rules, too.
static void yardRules() {  // what stands in car parks and yards is no scenery: he can get in and drive off
  struct {
    const char *name;
    vec3 p;
  } const at[] = {{"tow pound", {-560, CURB, 634}}, {"loading pier", {-512, CURB, -645}}, {"yard across the river", {-1246, NJ_Y, 598}}, {"airport car park", {-1139, NJ_LOW, 331}}};
  for (auto &q : at) {
    calm(), quick = true;
    W.stream(q.p, {1, 0, 0}, true);
    player.toFoot(q.p, 0), step(40);
    int cars_ = 0, best = -1;
    for (auto &v : cars.v)
      if (v.on && v.mode == VM_PARKED && len(flat(v.p - q.p)) < 60) {
        cars_++;
        if (!v.locked && (best < 0 || len(v.p - q.p) < len(cars.v[best].p - q.p))) best = v.id;
      }
    fprintf(stderr, "      %s: %d cars, the nearest open one %.1f m away\n", q.name, cars_, best < 0 ? -1.f : len(cars.v[best].p - q.p));
    check(cars_ > 0 && best >= 0, "real cars stand off the street");
    if (best < 0) continue;
    const vec3 c = cars.v[best].p, side = cars.v[best].at({0, 0, -cars.v[best].s().half.z - .7f});
    player.toFoot({side.x, q.p.y, side.z}, atan2f(c.z - side.z, c.x - side.x)), step(25);
    press(K_ENTER);
    for (int n = 0; n < 700 && (n < 9 || hero.mode == PM_ENTER); n++) step(1);
    check(hero.mode == PM_CAR && hero.veh >= 0 && len(cars.v[hero.veh].p - c) < 5, "he gets into it");
    if (hero.mode != PM_CAR) continue;
    const vec3 from = cars.v[hero.veh].p;
    const float y = from.y;
    game.in.down[K_UP] = true, step(50), game.in.down[K_UP] = false;
    const float a = len(cars.v[hero.veh].p - from);
    game.in.down[K_DOWN] = true, step(110), game.in.down[K_DOWN] = false;
    fprintf(stderr, "      drove %.1f m, then back to %.1f m, sank %.2f m\n", a, len(cars.v[hero.veh].p - from), y - cars.v[hero.veh].p.y);
    check(std::max(a, len(cars.v[hero.veh].p - from)) > 1.f && fabsf(y - cars.v[hero.veh].p.y) < .4f, "and it drives");
  }
  quick = false, calm();
}
// Many falls, in the open and beside walls, worked out without pictures: once they lie there, no limb may run through another and no joint may be bent the wrong way.
static float limbGap(vec3 a, vec3 b, vec3 c, vec3 d) {  // between two straight limbs, sampled
  float best = 1e9f;
  for (int i = 0; i <= 20; i++) {
    const vec3 q = lerp(a, b, i / 20.f), e = d - c;
    best = std::min(best, len(c + e * sat(dot(q - c, e) / std::max(dot(e, e), 1e-6f)) - q));
  }
  return best;
}
static void bodyRules() {
  static const int LIMB[8][2] = {{J_HIPL, J_KNL}, {J_KNL, J_ANL}, {J_HIPR, J_KNR}, {J_KNR, J_ANR}, {J_SHL, J_ELL}, {J_ELL, J_HAL}, {J_SHR, J_ELR}, {J_ELR, J_HAR}};
  static const vec3 HIT[6] = {{0, 1.25f, .05f}, {0, 1.02f, -.05f}, {0, 1.33f, .17f}, {0, .62f, .10f}, {0, .45f, -.10f}, {0, 1.62f, 0}};
  float twist = 0;
  int longest = 0;
  auto turned = [](const Skel &q) {  // how far the face is off the way the shoulders face, in degrees
    const vec3 *p = q.j;
    return 57.3f * acosf(clampf(dot(norm(p[J_LOOK] - p[J_HEAD]), norm(cross(p[J_NECK] - p[J_CHEST], p[J_SHR] - p[J_SHL]))), -1, 1));
  };
  int n = 0, legs = 0, arms = 0, knees = 0, feet = 0, bones = 0, roll = 0, leap = 0, up_ = 0;
  const Look look = life.npc[0].look;
  for (int k = 0; k < 240; k++) {
    vec3 at = hero.p + vec3{(k % 8) * 1.7f - 6, 0, (k / 8 % 5) * 1.3f - 3};
    if (k & 1) {  // half of them right beside a wall
      float best = 40, yaw = 0;
      for (float y = 0; y < TAU; y += .2f)
        if (const float w = W.ray(at + vec3{0, 1.2f, 0}, yawDir(y), 40); w < best) best = w, yaw = y;
      at += yawDir(yaw) * std::max(0.f, best - .4f);
    }
    at.y = W.ground(at.x, at.z, hero.p.y + 1).y;
    const float face = k * 2.4f, from = k * 1.1f;
    const Skel up = walkSkel(at, face, k * .7f, k % 5 == 4 ? 4.f : 0.f, 0, 0, false, look, k);
    auto g = std::make_unique<Ragdoll>();
    const vec3 d = yawDir(from), h = HIT[k % 6];
    g->start(up, yawDir(face) * (k % 5 == 4 ? 4.f : 0.f));
    if (k % 7 == 6) g->hit(at + vec3{0, .6f, 0}, d * 6 + vec3{0, 2, 0});
    else g->pierce(k % 6 == 5 ? up.j[J_HEAD] : at + vec3{0, h.y, 0} + vec3{-d.z, 0, d.x} * h.z, d * 3.6f);
    vec3 rest;
    float late = 0, high = 0;
    int over = 0;
    for (int i = 0; i < 1200; i++) {
      g->step(1 / 120.f);
      const float a = turned(g->raw());
      over = a > 95 ? over + 1 : 0, longest = std::max(longest, over);
      if (i == 1199) twist = std::max(twist, a);
      if (g->t < g->down() + 2.6f) rest = g->p[J_PELVIS];
      else late = std::max(late, len(g->p[J_PELVIS] - rest)), high = std::max(high, g->p[J_PELVIS].y - rest.y);
    }
    roll += late > .75f, leap += high > .25f, up_ += g->p[J_PELVIS].y - at.y > .34f && len(g->wall) < .5f;
    if (late > .75f || high > .25f) fprintf(stderr, "  fall %d hit %d%s wall %.0f style %d down %.1f: moved %.2f, up %.2f, end speed %.2f lies %d chest %.2f pelvis %.2f\n", k, k % 6, k % 7 == 6 ? " car" : k % 5 == 4 ? " running" : "", len(g->wall), g->style, g->down(), late, high, len(g->vel()), g->lies, g->p[J_CHEST].y - at.y, g->p[J_PELVIS].y - at.y);
    const Skel seen = g->raw();  // as he is drawn
    const vec3 *p = seen.j;
    auto gap = [&](int a, int b) { return limbGap(p[LIMB[a][0]], p[LIMB[a][1]], p[LIMB[b][0]], p[LIMB[b][1]]); };
    n++;
    float L = 1e9f, A = 1e9f;
    for (int a = 0; a < 2; a++)
      for (int b = 2; b < 4; b++)
        if (a || b == 3) L = std::min(L, gap(a, b));  // the thighs meet at the hips anyway
    for (int a : {5, 7}) {
      for (int b = 0; b < 4; b++) A = std::min(A, gap(a, b));
      A = std::min(A, limbGap(p[LIMB[a][0]], p[LIMB[a][1]], p[J_PELVIS], p[J_CHEST]) - .045f);
    }
    A = std::min(A, gap(5, 7));
    legs += L < .085f, arms += A < .06f;
    const vec3 r = norm(p[J_HIPR] - p[J_HIPL]), f = norm(cross(p[J_CHEST] - p[J_PELVIS], r));
    bool kn = false, ft = false, bo = false;
    for (int h_ : {(int)J_HIPL, (int)J_HIPR}) {
      const vec3 th = p[h_ + 1] - p[h_], sh = p[h_ + 2] - p[h_ + 1], off = p[h_ + 1] - (p[h_] + p[h_ + 2]) * .5f, toe = p[h_ == J_HIPL ? J_TOEL : J_TOER] - p[h_ + 2];
      kn |= fabsf(dot(off, r)) > .06f + .9f * len(off - r * dot(off, r)) || dot(off, f) < -.05f;
      const vec3 s = norm(sh), ahead = norm((th - s * dot(th, s)) * 2 + (f - s * dot(f, s)) * .3f);
      ft |= dot(toe, ahead) < .02f;
    }
    const int(*C)[2] = Ragdoll::bones();
    for (int i = 0; i < 25; i++)
      if (const float e = len(p[C[i][0]] - p[C[i][1]]) - g->L[i]; fabsf(e) > .035f) {
        const vec3 u = p[C[i][0]], v = p[C[i][1]];
        bo = true, fprintf(stderr, "  fall %d bone %d (%d-%d) off by %.3f: %.2f %.2f %.2f to %.2f %.2f %.2f, ground %.2f, wall %.0f\n", k, i, C[i][0], C[i][1], e, u.x, u.y, u.z, v.x, v.y, v.z, W.ground(u.x, u.z, u.y + .5f).y, len(g->wall));
      }
    knees += kn, feet += ft, bones += bo;
  }
  fprintf(stderr, "bodies: %d fell. legs through each other %d, arms in the body %d, knees bent sideways %d, feet turned round %d, bones stretched %d, rolls on %d, leaps up %d, hips in the air %d\n", n, legs, arms, knees, feet, bones, roll, leap, up_);
  check("nobody's head turns round to his back", twist < 95 && longest < 12, fmt("at rest %.0f degrees at most, never beyond 95 for more than %d ms", twist, longest * 1000 / 120));
  check(roll <= n / 40 && leap <= n / 100 && up_ <= n / 40, "whoever lies there stays where he is");
  check(legs == 0 && arms <= n / 50, "nobody lies there with his limbs running through each other");
  check(knees <= n / 50 && feet <= n / 50 && bones == 0, "knees, feet and bones of the fallen are never bent the wrong way");
}
// What was wrong when I played it myself: rounds passing beside the crosshair, heads turned to the back, a briefcase held by a dying man, a car that rolled on three wheels as on four.
static void playedRules() {
  calm(), police.clear();
  auto lying = [] { int n = 0; for (auto &b : debris.b) n += b.on; return n; };
  const vec3 home = {-33, W.ground(-33, -1, 3).y, -1};
  W.stream(home, {1, 0, 0}, true), player.toFoot(home, 0);
  while (!fps.on) fps.on = true;
  hero.has[WP_PISTOL] = true, hero.weapon = WP_PISTOL, hero.ammo[WP_PISTOL] = 200;
  int met = 0, dropped = 0;
  for (int k = 0; k < 6; k++) {
    calm();
    auto &n = life.npc[71];
    n = Life::Npc(), n.on = true, n.id = 900 + k, n.p = n.was = home + vec3{3.f + k * 1.5f, 0, 0}, n.gy = n.p.y, n.yaw = n.face = PI, n.want = 0;
    Rng g(31 + k);
    n.look = citizenLook(g), n.look.bag = 2 + (k & 1), n.lk = gWardrobe.put(n.look), n.link = life.net.find(n.p, 60);
    step(3);
    const vec3 to = n.p + vec3{0, 1.60f * n.look.scale, 0} - (player.base() + fps.rel);
    mcam.yaw = cam.yaw = atan2f(to.z, to.x), mcam.pitch = -atan2f(to.y, len(flat(to)));
    step(2);
    met += fabsf(len(player.aimAt - (player.base() + fps.rel)) - len(to)) < .5f;
    const int was = lying();
    life.hit(71, n.p + vec3{0, 1.1f, 0}, {4, 0, 0}, .4f, true, .02f, .5f);
    dropped += lying() > was;
  }
  check("the crosshair rests on whoever stands under it", met == 6, fmt("%d of 6", met));
  {  // on the run with a bullet in him: hands on the wound, not in the air
    auto &n = life.npc[71];
    int right = 0;
    for (int k = -1; k < 2; k++) {
      n = Life::Npc(), n.on = true, n.id = 1, n.p = n.was = home + vec3{4, 0, 0}, n.mode = Life::M_FLEE, n.sp = 4, n.t = 2, n.armSide = k, n.guarding = 60;
      static Snap s;
      life.write(s);
      right += s.npc[71].hold == (k < 0 ? HD_ARM_L : k ? HD_ARM_R : HD_TRUNK) && s.npc[71].b == 0;
    }
    check("the wounded who can still run hold the wound", right == 3, fmt("%d of 3", right));
    n.on = false;
  }
  check("whoever is shot lets go of what he carries", dropped == 6, fmt("%d of 6", dropped));
  calm();
  {  // shot at the wheel: out of the door and down to the road in one movement
    const int i = cars.spawn(VK_SEDAN, home + vec3{5, .1f, 0}, 0, VM_SIM);
    Vehicle &c = cars.v[i];
    step(20);
    Rng g(5);
    const int who = life.crawlOut(c, citizenLook(g), driverSkel(Player::carSnap(c)), c.right() * -1.f);
    float jump = 0, low = 9;
    if (who >= 0 && life.npc[who].rag >= 0) {
      const Ragdoll &q = life.rag[life.npc[who].rag];
      vec3 was[J_N];
      for (int k = 0; k < 480; k++) {
        std::copy(q.p, q.p + J_LOOK, was), step(1);
        for (int j = 0; j < J_LOOK; j++) jump = std::max(jump, len(q.p[j] - was[j]));
      }
      low = q.p[J_PELVIS].y - home.y;
    }
    check("the driver who is shot slides out of his seat to the road without a leap", who >= 0 && jump < .12f && low < .45f, fmt("at most %.3f m a step, hips end %.2f high", jump, low));
    c.on = false;
  }
  {  // the same for a policeman
    calm(), police.clear();
    const int i = police.unit(VK_POLICE, home + vec3{5, .1f, 0}, 0, 2, Squad::CHASE);
    float jump = 0, low = 9;
    int who = -1;
    if (i >= 0) {
      Vehicle &c = cars.v[police.u[i].car];
      step(2), c.v = {0, 0, 0};
      c.wound = J_CHEST, c.blood = .8f, c.crew = .5f, c.shotAt = gTime;
      police.getOut(i);
      for (int k = 0; k < LAW_N; k++)
        if (police.a[k].on && police.a[k].rag >= 0) who = k;
      if (who >= 0) {
        const Ragdoll &q = police.rag[police.a[who].rag];
        vec3 was[J_N];
        for (int k = 0; k < 420 && police.a[who].rag >= 0; k++) {
          std::copy(q.p, q.p + J_LOOK, was), step(1);
          for (int j = 0; j < J_LOOK; j++) jump = std::max(jump, len(q.p[j] - was[j]));
          low = std::min(low, q.p[J_PELVIS].y - home.y);
        }
      }
    }
    check("so does a policeman who is shot at the wheel", who >= 0 && jump < .12f && low < .45f, fmt("at most %.3f m a step, hips %.2f high", jump, low));
    police.clear();
  }
  // three wheels
  float run[2], sink[2];
  for (int k = 0; k < 2; k++) {
    const vec3 at = {-84, W.ground(-84, 60, 3).y + .1f, 60};
    W.stream(at, {0, 0, 1}, true), player.toFoot(at + vec3{6, 0, 0}, 0);
    for (auto &v : cars.v) v.on = false;
    const int i = cars.spawn(VK_COMPACT, at, PI / 2, VM_SIM);
    Vehicle &c = cars.v[i];
    c.on = c.mission = true;
    step(30);
    if (k) tearOff(c, VP_WHEEL_FL, c.right() * -3.f);
    step(30), c.v = c.fwd() * 14.f;
    const vec3 from = c.p;
    for (int q = 0; q < 150; q++) {
      for (auto &v : cars.v) v.on = v.on && &v == &c;  // cross traffic once ran into it
      step(1);
    }
    run[k] = len(flat(c.p - from)), sink[k] = c.at({1.2f, 0, -.6f}).y;
    c.on = false;
  }
  check("a car without a front wheel sinks onto that corner and drags", run[1] < run[0] * .8f && sink[1] < sink[0] - .05f, fmt("%.1f m against %.1f m, %.2f lower", run[1], run[0], sink[0] - sink[1]));
  // sprung doors: a car runs close past somebody, once shut and once with its doors standing out
  int down[2], torn[2];
  for (int k = 0; k < 2; k++) {
    const vec3 at = {-84, W.ground(-84, 60, 3).y + .1f, 60};
    for (auto &v : cars.v) v.on = false;
    for (auto &n : life.npc) n.on = false;
    for (int &o : life.ragOf) o = -1;
    const int i = cars.spawn(VK_SEDAN, at, PI / 2, VM_SIM);
    Vehicle &c = cars.v[i];
    c.on = c.mission = true;
    step(30);
    auto &n = life.npc[0];
    Rng gen(5);
    n = {}, n.on = true, n.look = citizenLook(gen), n.lk = gWardrobe.put(n.look), n.hp = 1, n.rag = -1, n.mode = Life::M_STAND;
    n.p = n.home = n.was = c.p + c.fwd() * 9.f + c.right() * (c.s().half.z + .42f), n.p.y = W.ground(n.p.x, n.p.z, 3).y;
    step(2);
    if (k) c.loose |= 15u << VP_DOOR_FL;
    down[k] = 0, c.v = c.fwd() * 13.f;
    for (int t = 0; t < 80 && !down[k]; t++) n.p = n.home, n.v = n.slide = {}, step(1), down[k] = n.rag >= 0;  // held there: left alone he would step aside
    torn[k] = c.broken >> VP_DOOR_FL & 15;
    c.on = n.on = false;
  }
  check("a door standing open strikes whom the car itself would have missed, and is torn off", !down[0] && down[1] && !torn[0] && torn[1], fmt("shut %d, open %d, torn %x", down[0], down[1], torn[1]));
  // and along a house front, a hand's breadth clear of the paint
  int left[2] = {-1, -1};
  for (int k = 0; k < 2; k++) {
    const vec3 o = {-84, 1.f, 60};
    for (auto &v : cars.v) v.on = false;
    const float to = W.ray(o, {1, 0, 0}, 40);
    player.toFoot({o.x, W.ground(o.x, o.z - 14, 3).y, o.z - 14}, 0);
    const int i = cars.spawn(VK_SEDAN, {o.x + to - VEH[VK_SEDAN].half.z - .30f, W.ground(o.x + to - 1.3f, o.z, 3).y + .1f, o.z}, PI / 2, VM_SIM);
    Vehicle &c = cars.v[i];
    c.on = c.mission = true;
    step(20);
    if (k) c.loose |= 15u << VP_DOOR_FL;
    c.v = c.fwd() * 9.f;
    for (int t = 0; t < 25; t++) {
      for (auto &n : life.npc) n.on = false;  // nobody else on the pavement
      step(1);
    }
    left[k] = c.broken >> VP_DOOR_FL & 15;
    if (k) fprintf(stderr, "      wall %.1f m away, car at %.2f of the wall, %.1f m on\n", to, o.x + to - c.p.x, c.p.z - o.z);
    c.on = false;
  }
  check("a wall takes off the doors that stand open towards it", !left[0] && (left[1] & 5) == 5, fmt("shut %x, open %x", left[0], left[1]));
}
static void brewRules() {  // a big mesh is prepared in slices on several cores: the same triangles in the same order as one after the other
  Rng r(5);
  Mesh m;
  for (int i = 0; i < 40000; i++) { Vtx v{}; v.p = {r.r(-9, 9), r.r(-9, 9), r.r(-9, 9)}, v.n = r.dir(), v.m[0] = (uint8_t)r.i(41); m.v.push_back(v); }
  for (int i = 0; i < 90001 * 3; i++) m.i.push_back((uint32_t)r.i(40000));
  Cooked o;
  brew(m, o);
  std::vector<uint32_t> want[FM_N], all;
  for (size_t t = 0; t < m.i.size(); t += 3) { auto &w = want[famOf(m.v[m.i[t]].m[0])]; w.insert(w.end(), &m.i[t], &m.i[t] + 3); }
  for (auto &w : want) all.insert(all.end(), w.begin(), w.end());
  vec3 lo{99, 99, 99}, hi = lo * -1.f;
  for (auto &v : m.v) lo = {std::min(lo.x, v.p.x), std::min(lo.y, v.p.y), std::min(lo.z, v.p.z)}, hi = {std::max(hi.x, v.p.x), std::max(hi.y, v.p.y), std::max(hi.z, v.p.z)};
  check("a mesh prepared on several cores is the same as on one", all == o.i && len(o.lo - lo) + len(o.hi - hi) == 0 && o.v.size() == m.v.size(), fmt("%d triangles, %d families", (int)o.i.size() / 3, (int)o.ch.size()));
}
static void rubbleRules() {  // a car that runs into a heap of bricks is slowed by it and shaken, on the bare road it is not
  float far_[2], shook[2];
  const bool had = gBlock;
  gBlock = true;
  for (int k = 0; k < 2; k++) {
    const vec3 at{Hamlet::CX, NJ_Y + .1f, Hamlet::CZ};
    player.toFoot(at + vec3{-6, 0, 5}, 0), step(40);
    for (auto &v : cars.v) v.on = false;
    const int i = cars.spawn(VK_SEDAN, at + vec3{-12, 0, 0}, 0, VM_SIM);
    Vehicle &c = cars.v[i];
    c.on = c.mission = true;
    if (k) {
      Rng r(3);
      for (int q = 0; q < 160; q++) block.loose(0, at + vec3{r.r(-3.f, 0.f), r.r(.1f, .7f), r.r(-1.6f, 1.6f)}, qaxis(r.dir(), r.r(0, 3)), {.10f, .05f, .05f}, 6, {}, {}, {.5f, .25f, .2f});
    }
    step(60);
    const vec3 from = c.p;
    shook[k] = 0, c.v = c.fwd() * 9.f;
    for (int t = 0; t < 120; t++) step(1), shook[k] = std::max(shook[k], len(vec3{c.w.x, 0, c.w.z}));
    far_[k] = len(flat(c.p - from)), c.on = false;
  }
  gBlock = had;
  check("a heap of bricks slows a car and shakes it", far_[1] < far_[0] * .93f && far_[1] > 5 && shook[1] > shook[0] * 1.2f && shook[1] < 3, fmt("%.1f m against %.1f m, shaken %.2f against %.2f", far_[1], far_[0], shook[1], shook[0]));
}
static void optionRules() {  // Police off: the stars go and stay away. Clock: the hour he picks stays
  calm();
  police.cap = 5, police.raise(3, 3);
  const bool had = hero.heat > 1;
  front.option(16, 1), step(2);
  const bool gone = hero.heat == 0;
  police.crime(3, 3, hero.p, true), hero.heat = std::max(hero.heat, 2.f), step(3);  // as a job would do it
  check(had && gone && hero.heat == 0 && front.optValue(16) == "OFF", "with the police switched off the stars vanish and none come");
  front.option(16, 1), police.crime(3, 3, hero.p, true);
  check(hero.heat > 0, "switched on again, they come after him");
  police.clear();
  const float h = gEnv.hour, rate = gEnv.rate;
  gEnv.rate = 30, front.option(15, 1), step(30);
  const bool stood = gEnv.hour == h;
  while (front.optValue(4) != "NOON") front.option(4, 1);
  step(30);
  const bool noon = gEnv.hour == 12.5f && gEnv.night() == 0;
  front.option(15, 1), step(30);
  check(stood && noon && gEnv.hour > 12.6f, "the hour can be picked and made to stand still");
  gEnv.hour = h, gEnv.rate = rate;
}
static void turbineRules() {
  float x[512], low = 0, high = 0, peak = 0;
  bool ok = true;
  Turbine t;
  auto run = [&](float want) {  // crossings of zero: how high it sounds
    int up = 0;
    float e = 0, last = 0;
    for (int k = 0; k < 260; k++) {
      t.render(x, 512, want, 1, 1);
      for (float y : x) {
        ok &= std::isfinite(y), peak = std::max(peak, fabsf(y));
        if (k > 180) e += y * y, up += (y > 0) != (last > 0);
        last = y;
      }
    }
    fprintf(stderr, "      turbine %.1f: loudness %.3f, %.0f Hz, peak %.2f\n", want, sqrtf(e / (79 * 512)), up / 2.f / (79 * 512) * 44100, peak);
    return sqrtf(e / (79 * 512));
  };
  low = run(.2f), high = run(1);
  const float off = run(0);
  check(ok && peak < 6 && high > low * 2 && off < .01f, "the turbine grows louder with its speed and falls silent when it stops");
}
static void leanRules() {  // setting off, stopping and turning show in the whole body, and the feet stay where they are
  NpcS n;
  n.id = 3, n.p = hero.p, n.speed = 1.2f;
  Look l;
  auto at = [&](float push, float bank) { n.push = push, n.bank = bank; return personSkel(n, l, game.shown); };
  const Skel a = at(0, 0), f = at(1, 0), b = at(-1, 0), r = at(0, .2f);
  const vec3 F = yawDir(n.yaw), R_{-F.z, 0, F.x};
  auto head = [&](const Skel &s, vec3 d) { return dot(s.j[J_HEAD] - a.j[J_HEAD], d); };
  fprintf(stderr, "      lean %.2f %.2f %.2f\n", head(f, F), head(b, F), head(r, R_));
  check(head(f, F) > .06f && head(b, F) < -.06f && head(r, R_) > .06f, "walkers lean into setting off, stopping and turning");
  bool same = true;
  for (int i : {J_ANL, J_ANR, J_KNL, J_KNR}) same = same && len(f.j[i] - a.j[i]) < 1e-4f;
  check(same && fabsf(len(f.j[J_ELL] - f.j[J_SHL]) - len(a.j[J_ELL] - a.j[J_SHL])) < 1e-3f, "and neither feet nor limbs give for it");
}
static void airRules() {
  turbineRules(), yardRules(), bodyRules(), optionRules(), playedRules();
  calm();
  auto hold = [&](std::vector<int> k, int n) {
    for (int i = 0; i < n; i++) {
      for (int q : k) game.in.down[q] = true;
      step(1);
    }
    for (int q : k) game.in.down[q] = false;
  };
  // Every aircraft that stands around lets him in, from whichever side he walks up to it.
  for (int i = 0; i < CRAFT_N; i++) {
    const Craft &k = crafts.c[i];
    if (k.kind < CK_HELI || k.p.x > -2) continue;
    int in = 0, of = 0;
    for (int d = 0; d < 8; d++) {
      calm();
      W.stream(k.home + vec3{0, 2, 0}, {0, 0, 1}, true);
      const float a = d * PI / 4;
      const vec3 from = k.p + vec3{cosf(a), 0, sinf(a)} * (k.kind == CK_JET ? 8.f : 9.f);
      if (W.ground(from.x, from.z, k.home.y).y < k.home.y - k.s().cy - .6f) continue;  // beyond the edge of the deck
      of++;
      player.toFoot({from.x, k.home.y, from.z}, a + PI), step(10);
      for (int n = 0; n < 240; n++) mcam.yaw = cam.yaw = hero.yaw = atan2f(k.p.z - hero.p.z, k.p.x - hero.p.x), game.in.down[K_UP] = true, step(1);
      game.in.down[K_UP] = false, step(20);
      const float off = len(flat(hero.p - k.p));
      press(K_ENTER), step(30);
      const bool ok = hero.mode == PM_CRAFT && crafts.mine == i;
      in += ok;
      if (!ok) fprintf(stderr, "      craft %d kind %d from %d: mode %d, %.1f m away, near %d, car %d, y %.2f\n", i, k.kind, d * 45, hero.mode, off, player.nearCraft, player.nearVeh, hero.p.y - k.p.y);
    }
    fprintf(stderr, "      craft %d: %d of %d sides\n", i, in, of);
    check(of > 3 && in == of && len(k.p - k.home) < 1, "he gets into every aircraft from every side");
  }
  calm();
  {
    W.stream({-590, 16, 40}, {-1, 0, 0}, true);
    crafts.put(15, CK_JET, {-530, 15, 46}, PI, {1, 1, 1});
    player.toFoot({-533.7f, 15, 48.2f}, -PI / 2), step(30);
    press(K_ENTER), step(80);
    Craft &j = crafts.c[15];
    check(hero.mode == PM_CRAFT && crafts.mine == 15, "a jet on the flight deck of the carrier");
    for (int n = 0; n < 900 && j.p.x > -900; n++) {
      game.in.down[K_OLLIE] = true, game.in.down[K_DOWN] = len(j.v) > 34 && j.Y().y > .9f && j.X().y < .15f, step(1);
      if (!(n % 60)) fprintf(stderr, "      jet x %.0f, y %.1f, %.1f m/s, nose %.2f, touch %d\n", j.p.x, j.p.y, len(j.v), j.X().y, j.touch);
    }
    game.in.down[K_DOWN] = false;
    const float y0 = j.p.y;
    step(600), game.in.down[K_OLLIE] = false;
    fprintf(stderr, "      jet: %.1f m/s, height %.0f then %.0f, hp %.2f, up %.2f\n", len(j.v), y0, j.p.y, j.hp, j.Y().y);
    check(y0 > 16 && j.p.y > 10 && j.hp > .99f && len(j.v) > 60 && len(j.v) < 110 && j.Y().y > .7f, "it takes off from the deck and flies level by itself");
  }
  calm();
  W.stream({-1140, 4, 20}, {0, 0, 1}, true);
  player.toFoot({-1153.4f, NJ_LOW, 15.9f}, 0), step(20);
  for (int f = 0; f < 5; f++) {
    auto walk = [&](vec3 to) {
      for (int i = 0; i < 400 && len(flat(to - hero.p)) > .25f; i++) mcam.yaw = cam.yaw = hero.yaw = atan2f(to.z - hero.p.z, to.x - hero.p.x), game.in.down[K_UP] = true, step(1);
      game.in.down[K_UP] = false;
    };
    const float xe = f & 1 ? -1152.9f : -1147.1f;
    walk({xe, 0, f & 1 ? 14.65f : 15.85f}), walk({xe, 0, f & 1 ? 15.85f : 14.65f});
  }
  fprintf(stderr, "      tower: %.1f %.1f %.1f\n", hero.p.x, hero.p.y, hero.p.z);
  check(hero.p.y > 16.2f, "the stairs of the tower lead up to its gallery");
  check(districtAt(hero.p) == DS_AIR, "and that is the airfield");
  crafts.put(9, CK_PLANE, {-1040, NJ_LOW, 410}, -PI / 2, {1, 1, 1});
  W.stream({-1040, 4, 400}, {0, 0, -1}, true);
  player.toFoot({-1037.4f, NJ_LOW, 409}, 0), step(30);
  check(player.nearCraft == 9, "an aeroplane on the runway");
  press(K_ENTER), step(80);
  Craft &c = crafts.c[9];
  for (int n = 0; n < 2400 && c.p.y < NJ_LOW + 12; n++) {
    game.in.down[K_OLLIE] = true, game.in.down[K_DOWN] = len(c.v) > 27, step(1);
    if (!(n % 300)) fprintf(stderr, "      z %.0f, %.1f m/s, y %.2f, touch %d\n", c.p.z, len(c.v), c.p.y, c.touch);
  }
  game.in.down[K_OLLIE] = game.in.down[K_DOWN] = false;
  fprintf(stderr, "      off the ground at z %.0f, %.1f m/s, hp %.2f\n", c.p.z, len(c.v), c.hp);
  check(c.p.y > NJ_LOW + 11 && c.p.z > -150 && c.hp > .99f, "it takes off long before the runway ends");
  calm();
  W.stream({-1040, 4, 200}, {0, 0, -1}, true);
  crafts.put(9, CK_PLANE, {-1040, NJ_LOW + 9, 330}, -PI / 2, {1, 1, 1});
  c.v = {0, -1.5f, -36}, c.on = true, c.thr = .25f, c.rotor = .4f;
  player.aboardCraft(9);
  for (int i = 0; i < 1800 && !(c.touch && len(c.v) < 1); i++) {
    const float want = clampf(-(c.p.y - c.s().cy - NJ_LOW) * .22f, -1.7f, -.7f);
    game.in.down[K_DOWN] = c.touch == 0 && c.v.y < want, game.in.down[K_X] = true, step(1);
    if (!(i % 120)) fprintf(stderr, "      z %.0f, %.1f m/s, y %.2f, sink %.1f, touch %d, up %.2f\n", c.p.z, len(c.v), c.p.y, c.v.y, c.touch, c.Y().y);
  }
  game.in.down[K_DOWN] = game.in.down[K_X] = false;
  fprintf(stderr, "      landed at z %.0f, %.1f m/s, up %.2f, hp %.2f\n", c.p.z, len(c.v), c.Y().y, c.hp);
  check(c.touch >= 2 && len(c.v) < 1.5f && c.Y().y > .95f && c.hp > .8f && c.p.z > -290, "and lands on it");
  calm(), player.toFoot({-1168, NJ_LOW, 480}, 0);
  W.stream({-1168, 2, 460}, {0, 0, 1}, true);
  const int car = cars.spawn(VK_SEDAN, {-1168, NJ_LOW + .1f, 500}, -PI / 2, VM_SIM);
  cars.v[car].driver = DR_NONE, player.toFoot(player.doorSpot(cars.v[car], -1), 0), step(15), player.beginEnter(car);
  for (int i = 0; i < 500 && hero.mode != PM_CAR; i++) step(1);
  hold({K_UP}, 420);
  fprintf(stderr, "      mode %d, car at %.0f %.1f %.0f\n", hero.mode, cars.v[car].p.x, cars.v[car].p.y, cars.v[car].p.z);
  // the police in the air
  player.exit(), step(60), calm();
  crafts.put(9, CK_PLANE, {-800, 150, 400}, -PI / 2, {1, 1, 1});
  c.v = {0, 0, -45}, c.on = true, c.thr = .7f, c.rotor = .8f;
  W.stream({-800, 100, 400}, {0, 0, -1}, true);
  player.aboardCraft(9);
  hero.heat = 4.8f, police.wingT = police.heliT = 0;
  float near_ = 1e9f, chop = 1e9f, hurt = c.hp;
  int seen = 0, low = 0;
  for (int i = 0; i < 3300 && c.hp > .2f; i++) {
    hero.heat = std::max(hero.heat, 4.8f), hero.hp = 1, police.unseen = 0;
    game.in.down[K_RIGHT] = i % 500 < 60, game.in.down[K_DOWN] = c.p.y < 110, step(1);
    for (int k = CRAFT_COP; k < CRAFT_N; k++) {
      const Craft &q = crafts.c[k];
      if (q.kind < 0) continue;
      seen |= 1 << (k - CRAFT_COP), near_ = std::min(near_, len(q.p - c.p)), low += q.wreck;
      if (!(i % 400)) fprintf(stderr, "      eagle %d: %.0f m off, %.0f m/s, y %.0f, hp %.2f\n", k, len(q.p - c.p), len(q.v), q.p.y, q.hp);
    }
    if (police.heli.on) chop = std::min(chop, len(police.heli.p - c.p));
  }
  game.in.down[K_RIGHT] = game.in.down[K_DOWN] = false;
  fprintf(stderr, "      planes seen %d, nearest %.0f m, wrecked ticks %d, helicopter %.0f m, own hp %.2f of %.2f at %.0f m\n", seen, near_, low, chop, c.hp, hurt, c.p.y);
  check(seen == 3 && near_ < 130 && !low, "with five stars in the air two police planes come after him and do not crash by themselves");
  check(chop < 120, "and so does the helicopter");
  check(c.hp < hurt, "they do hit him");
  crafts.c[CRAFT_COP].hp = 0;
  for (int i = 0; i < 900 && !crafts.c[CRAFT_COP].wreck; i++) step(1);
  check(crafts.c[CRAFT_COP].wreck || crafts.c[CRAFT_COP].kind < 0, "one that is shot down goes down");
  police.heli.on = true, police.heli.down = false, police.heli.hp = 1;
  const vec3 tail = police.heli.p + qrot(police.heli.q, {-7, 2.4f, 0}), eye = tail + vec3{0, 0, 30};
  police.struck(eye, norm(tail - eye), 100, 1);
  police.struck(eye, norm(tail - eye), 100, 1);
  check(police.heli.hp <= 0 && !police.struck(eye, {0, 0, 1}, 100, 1), "two shots into the tail rotor bring the helicopter down");
  check(cars.v[car].p.z < 420 && fabsf(cars.v[car].p.y - NJ_LOW) < 1, "one drives there from the terminal");
}
// Whatever looks usable is: every boat from the shore and from the water, and doors of every trade all over town, by key and on the controller.
static void useRules() {
  PadState p;
  PadPlay pp;
  Held held;
  auto tap = [&](bool pad, int key, int button) {
    if (!pad) return press(key);
    p = PadState(), p.on = true;
    auto run = [&](int n) { for (int i = 0; i < n; i++) pp.step(p, DT, game.in, held), step(1); };
    run(3), p.b[button] = true, run(2), p.b[button] = false, run(3);
    p.on = false, pp.step(p, DT, game.in, held), game.in = Input(), gPad = false;
  };
  auto towards = [&](vec3 to, int n, float near) {
    for (int i = 0; i < n && len(flat(to - hero.p)) > near; i++) mcam.yaw = cam.yaw = hero.yaw = atan2f(to.z - hero.p.z, to.x - hero.p.x), game.in.down[K_UP] = true, step(1);
    game.in.down[K_UP] = false, step(15);
  };
  for (int i = 0; i < CRAFT_N; i++) {
    const Craft &k = crafts.c[i];
    if (k.kind >= CK_HELI || k.kind < 0 || k.p.x > -2) continue;
    int land = 0, spots = 0, wet = 0;
    for (int d = 0; d < 16; d++) {
      calm(), W.stream(k.home + vec3{0, 2, 0}, {0, 0, 1}, true);
      const float a = d * PI / 8;
      for (float r = 2; r < 9; r += .5f) {  // the first firm ground in that direction
        const vec3 q = k.home + vec3{cosf(a), 0, sinf(a)} * r;
        const Ground g = W.ground(q.x, q.z, 6);
        if (g.y < WATER_Y + .3f || g.y > 5) continue;
        spots++;
        player.toFoot({q.x, g.y, q.z}, a + PI), step(12);
        for (int n = 0; n < 90 && player.nearCraft != i && hero.mode == PM_FOOT; n++) mcam.yaw = cam.yaw = hero.yaw = a + PI, game.in.down[K_UP] = true, step(1);
        game.in.down[K_UP] = false, step(4);
        tap(d & 1, K_ENTER, PB_Y), step(20);
        land += hero.mode == PM_CRAFT && crafts.mine == i;
        break;
      }
    }
    for (int pad = 0; pad < 2; pad++) {
      calm(), W.stream(k.home + vec3{0, 2, 0}, {0, 0, 1}, true);
      vec3 q = k.home;
      for (int d = 0; d < 16; d++)
        if (const vec3 t = k.home + vec3{cosf(d * PI / 8), 0, sinf(d * PI / 8)} * 7; W.ground(t.x, t.z, 6).y < WATER_Y - 1) q = t;
      player.toFoot({q.x, WATER_Y - .8f, q.z}, 0), step(60);
      const int was = hero.mode;
      towards(k.p, 500, 1.2f);
      tap(pad, K_ENTER, PB_Y), step(20);
      wet += hero.mode == PM_CRAFT && crafts.mine == i;
      if (hero.mode != PM_CRAFT) fprintf(stderr, "      craft %d from the water: mode %d then %d, %.1f m away, near %d\n", i, was, hero.mode, len(flat(hero.p - k.p)), player.nearCraft);
    }
    fprintf(stderr, "      craft %d kind %d: %d of %d from the shore, %d of 2 from the water\n", i, k.kind, land, spots, wet);
    check(land > 0 && wet == 2, "he gets into every boat from the shore and from the water");
  }
  std::map<char, std::pair<int, int>> n;
  int turn = 0;
  static const vec3 AT[] = {{-33, 0, -1}, {-300, 0, 200}, {250, 0, -300}, {-100, 0, 700}, {300, 0, 500}, {-350, 0, -600}, {0, 0, 330}, {120, 0, -900}, {-250, 0, 900}, {-1500, NJ_Y, 100}, {700, 0, 100}, {1200, 0, -400}, {-420, 0, 450}, {900, 0, 700}, {420, 0, -120}};
  for (vec3 c : AT) {
    calm(), W.stream(c, {1, 0, 0}, true);
    std::vector<Kit::Door> all;
    std::map<char, int> here;
    for (auto &t : W.tile)
      if (t->state == Tile::LIVE)
        for (auto &d : t->doors)
          if (here[d.what]++ < 1) all.push_back(d);
    for (const Kit::Door &d : all) {
      if (const char *only = getenv("DOOR"); only && !strstr(only, (std::to_string((int)d.p.x) + "," + std::to_string((int)d.p.z)).c_str())) continue;
      calm(), hero.hp = 1;
      W.stream(d.p, {1, 0, 0}, true);
      const vec3 sill = d.p + d.n * .7f, out = d.p + d.n * 2.3f;  // nearer than bus shelters and stalls
      player.toFoot({out.x, W.ground(out.x, out.z, d.p.y + 1).y, out.z}, atan2f(-d.n.z, -d.n.x)), step(10);
      towards(sill, 300, .5f);
      const vec3 stood = hero.p;
      const bool pad = turn++ & 1;
      auto through = [&](bool in) {
        for (int i = 0; i < 2400 && (i < 3 || places.dipT >= 0 || indoors.riding()); i++) usleep(places.dipT >= 0 ? 4000 : 0), step(1);
        step(5);
        return (gInside >= 0) == in;
      };
      const int mode0 = hero.mode;
      const float far_ = len(flat(d.p + d.n * (d.what == 'O' || d.what == 'H' ? 1.1f : .45f) - hero.p));
      tap(pad, K_ACT, PB_RIGHT);
      const bool in = through(true);
      bool back = false;
      if (in) {
        player.toFoot(indoors.entry(), 0), step(8);
        tap(pad, K_ACT, PB_RIGHT), step(3);
        if (gLift.up) gLift.sel = -1, tap(pad, K_ACT, PB_RIGHT);  // a house with floors: the street
        back = through(false) && len(flat(hero.p - d.p)) < 6;
      }
      auto &[ok, of] = n[d.what];
      of++, ok += in && back;
      if (!in || !back) fprintf(stderr, "      door %c at %.1f %.1f %.1f, %s: in %d, out %d, stood %.1f m off, art %d; mode %d then %d, %.2f from the ring, dead %d busted %d, y %.2f\n", d.what, d.p.x, d.p.y, d.p.z, pad ? "controller" : "keys", in, back, len(flat(stood - d.p)), d.art, mode0, hero.mode, far_, hero.dead, hero.busted, stood.y);
    }
  }
  for (auto &[w, q] : n) {
    fprintf(stderr, "      doors %c: %d of %d\n", w, q.first, q.second);
    check(q.first == q.second, "every door of that trade leads in and out");
  }
  calm();
}
int main(int argc, char **argv) {
  if (argc < 3) return 1;
  const bool shots = !strcmp(argv[2], "shots");
  if (!shots) w = 320, h = 180, quick = true;
  boot(!strcmp(argv[1], "metal"));
  struct StopWorkers { ~StopWorkers() { W.shut(); } } stopWorkers;
  start();
  if (!strcmp(argv[2],"balance")) {
    calm(); police.clear();
    const auto &L=player.look;
    const vec3 p=hero.p+vec3{3.f,0,0};
    const Skel base=walkSkel(p,0,.2f,0,0,0,false,L,6);
    float stretch=0, grip=0, dip=0;
    bool finite=true, exact=true;
    for (int zone : {1,3,4,5,6}) for (float speed : {0.f,1.5f,4.7f}) for (bool held : {false,true}) {
      const auto gait=walkSkel(p,0,1.8f,speed,0,0,false,L,6);
      gridlock_BalanceCue c{};
      const auto impulse=Life::pedVec({1,0,1}), origin=Life::pedVec(p);
      bloodCall<grid_balance_start>(&c,gTime,zone,&impulse,0,&origin,L.scale,false);
      for (int frame=0;frame<=106;++frame) {
        Skel k=gait;
        auto pose=__builtin_bit_cast(gridlock_PedSkeleton,k);
        bloodCall<grid_balance_pose>(&pose,&c,c.start+frame/120.f,0,L.scale,speed,held);
        k=__builtin_bit_cast(Skel,pose);
        if (frame==0 || frame>=104) exact&=!memcmp(&k,&gait,sizeof k);
        for (int i=1;i<J_N;++i) {
          const int j=PARENT[i];
          finite&=std::isfinite(dot(k.j[i],k.j[i]));
          stretch=std::max(stretch,fabsf(len(k.j[i]-k.j[j])-len(gait.j[i]-gait.j[j])));
        }
        if (held) for (int j : {J_HAL,J_HAR,J_PML,J_PMR,J_SHL,J_SHR})
          grip=std::max(grip,len((k.j[j]-k.j[J_CHEST])-(gait.j[j]-gait.j[J_CHEST])));
        dip=std::max(dip,gait.j[0].y-k.j[0].y);
      }
    }
    check("standing, walking and running preserve every bone",finite && stretch<.0002f,fmt("%.6f m",stretch));
    check("both grips stay fixed relative to the chest",grip<.0001f,fmt("%.6f m",grip));
    check(exact && dip>.1f,"the pose starts and finishes on the source stride");
    auto &n=life.npc[0];
    n=Life::Npc(); n.p=n.was=n.home=p; n.on=true; n.look=L; n.id=6; n.guts=0;
    n.lk=gWardrobe.put(n.look); n.mode=Life::M_STAND; n.gy=p.y;
    life.hit(0,base.j[J_CHEST],{0,0,-1.7f},.05f,true,0,0,Player::CORE,&base);
    check(n.rag<0,"a light torso hit leaves the subject standing");
    check(n.balance.across==-100 && n.balance.zone==Player::CORE && len(n.slide)==0,"torso hit records direction without sliding");
    const auto cue=n.balance;
    life.hit(0,base.j[J_SHL],{1,0,0},.02f,true,0,0,Player::LEFT_ARM,&base);
    check(!memcmp(&cue,&n.balance,sizeof cue),"a second pellet cannot reset a planted step");
    static Snap scene;
    scene.t=gTime+.27f;
    life.write(scene);
    const Skel reacting=personSkel(scene.npc[0],n.look,scene);
    n.balance={};
    const Skel replay=personSkel(scene.npc[0],n.look,scene);
    check(!memcmp(&reacting,&replay,sizeof replay) && reacting.j[0].y<base.j[0].y-.055f,
          "the replay is independent of the live cue");
    life.hit(0,reacting.j[J_CHEST],{4,0,0},.1f,true,0,0,Player::CORE,&reacting);
    auto inherits=[&](const Ragdoll &body) {
      for (int j=0;j<J_N;++j) if (len(body.p[j]-reacting.j[j])>.0001f) return false;
      return true;
    };
    check(n.rag>=0 && inherits(life.rag[n.rag]),"a second impact starts the fall at the visible joints");
    auto &a=police.a[0];
    a=Actor(); a.on=true; a.p=p; a.look=L;
    police.hit(0,base.j[J_SHR],{1,0,0},.05f,true,Player::RIGHT_ARM,&base);
    check(a.balance.zone==Player::RIGHT_ARM && a.rag<0,"an armed man uses the affected shoulder");
    police.hit(0,reacting.j[J_CHEST],{4,0,0},.05f,true,Player::CORE,&reacting);
    check(a.rag>=0 && inherits(police.rag[a.rag]),"an armed man keeps his pose at the physics handoff");
    const vec3 start=player.sk.j[J_CHEST]+vec3{1.15f,0,0};
    const vec3 before=hero.p;
    const float hp=hero.hp;
    player.bullet(start,{-1,0,0},2,.22f,DR_COP,NPC_N);
    check(player.balance.zone && hero.hp<hp && len(hero.p-before)==0,"an incoming round reaches the player without moving his controls");
    fprintf(stderr,bad ? "%d wrong\n" : "all good\n",bad);
    _Exit(bad ? 1 : 0);
  }
  if (!strcmp(argv[2], "window")) {
    calm();
    const int id = cars.spawn(VK_CIVIC, {-30,.1f,3}, 0, VM_SIM);
    check(id >= 0, "spawn a right hand drive car on the test street");
    if (id < 0) _Exit(1);
    player.enter(id);
    mcam.mode = cam.mode = 3;
    hero.has[WP_SMG] = true;
    hero.weapon = WP_SMG;
    hero.ammo[WP_SMG] = 90;
    fps.mag[WP_SMG] = 30;
    step(60);
    auto &car = cars.v[id];
    check(hero.mode == PM_CAR && hero.veh == id && mcam.mode == 3 && car.local(player.camEye).z > .15f,
          "cockpit eye is inside the right seat");
    Held mouse;
    auto tap = [&] {
      mouse.set(SRC_LEFT, true, game.in);
      mouse.set(SRC_LEFT, false, game.in);
      step(1);
    };
    tap();
    check(fps.mag[WP_SMG] == 30, "drive without aiming does not spend a round");
    hold_(K_AIM,true);
    for (int side : {1,-1}) {
      for (int n=0; n<42; n++) {
        mcam.freeT = 1;
        mcam.yaw = hero.yaw + side*1.23f;
        mcam.pitch = 0;
        step(1);
      }
      check(player.aiming && player.carLeft == (side < 0) && dot(player.carView,car.right())*side > .5f,
            "cockpit aims out of the selected window");
      int before = hero.ammo[WP_SMG];
      tap();
      static Snap pose;
      player.write(pose);
      check(fps.mag[WP_SMG] == 29 && hero.ammo[WP_SMG] == before-1 && (pose.item & ITEM_FLASH)
            && bool(pose.item & ITEM_LEFT) == (side < 0), "released tap fires once with a flash in the correct hand");
      tap();
      step(20);
      check(fps.mag[WP_SMG] == 29, "cooldown discards the second tap");
      press(K_RESET);
      for (int i=0; i<180 && fps.reloadT>0 && fps.reloadU()<.4f; i++) step(1);
      player.write(pose);
      check(fps.reloadT>0 && dot(pose.aim-player.aimDir,car.up()) < -.25f,
            "weapon dips during reload without moving the aim ray");
      tap();
      step(250);
      player.write(pose);
      check(fps.reloadT<=0 && fps.mag[WP_SMG]==30 && hero.ammo[WP_SMG]==before-1
            && dot(pose.aim,player.aimDir)>.999f, "reload restores aim and never replays the tap");
    }
    fprintf(stderr, bad ? "%d wrong\n" : "all good\n",bad);
    _Exit(bad ? 1 : 0);
  }
  if (!strcmp(argv[2], "motion")) {
    calm();
    const int keys[] = {K_3,K_4,K_6,K_7,K_8,K_9};
    const int weapons[] = {WP_PISTOL,WP_SMG,WP_RIFLE,WP_SHOTGUN,WP_MG,WP_RPG};
    for (int i=0; i<6; i++) {
      const auto &m = viewmodel.motion;
      const int gun = weapons[i];
      hero.has[gun] = true;
      hero.ammo[gun] = 100;
      fps.mag[gun] = -1;
      press(keys[i]);
      step(90);
      check(fps.active() && R.heldOn && viewmodel.shown==gun && hero.weapon==gun && fps.mag[gun]>0,
            "selected weapon is in the first-person view");
      mcam.pitch = -.85f;
      step(3);
      const int old = fps.mag[gun];
      press(K_FIRE);
      check(fps.mag[gun]==old-1 && m.push.offset.x<0 && m.turn.offset.x>0,
            "a shot moves the visible weapon up and back");
      const auto before = m;
      const unsigned cases = viewmodel.nextBrass;
      View v{};
      v.eye = player.camEye;
      v.at = v.eye + hero.look;
      viewmodel.draw(game.shown,v,true,0);
      check(before.turn.speed.x==m.turn.speed.x && before.push.offset.x==m.push.offset.x &&
            viewmodel.nextBrass==cases && fps.mag[gun]==old-1,
            "drawing a second pass does not double recoil or ejection");
      press(K_1);
      step(11);
      check(m.turn.speed.x==0 && m.turn.offset.x==0 && m.push.speed.x==0 && m.push.offset.x==0,
            "holstering clears the old recoil before the next draw");
    }
    fprintf(stderr,bad ? "%d wrong\n" : "all good\n",bad);
    _Exit(bad ? 1 : 0);
  }
  if (!strcmp(argv[2], "cadence")) {
    calm();
    for (int wpn : {WP_SMG, WP_MG}) {
      float hipPeak = 0;
      for (bool ads : {false,true}) {
        hero.has[wpn] = true;
        hero.ammo[wpn] = 160;
        const int rounds = wpn == WP_SMG ? 30 : 80;
        const int expected = wpn == WP_SMG ? 14 : 10;
        fps.mag[wpn] = rounds;
        press(wpn == WP_SMG ? K_4 : K_8);
        hold_(K_AIM, ads);
        step(60);
        mcam.pitch = -.55f;
        check(fps.active() && hero.weapon == wpn && (ads ? player.aimW > .98f : player.aimW < .02f),
              "first-person automatic weapon and aim state ready");
        float peak = 0;
        hold_(K_FIRE,true);
        for (int frame = 0; frame < 60; ++frame) {
          step(1);
          peak = std::max(peak, fps.kickP);
        }
        hold_(K_FIRE,false);
        const int fired = rounds - fps.mag[wpn];
        fprintf(stderr, "      weapon %d ADS %d shots %d peak %.6f\n", wpn, ads, fired, peak);
        check(fired == expected && hero.ammo[wpn] == 160 - fired, "one second of continuous fire keeps the intended tick interval");
        check(fps.burstIndex == fired && peak > .005f, "each shot contributes to the recoil pattern");
        if (ads) check(peak < hipPeak * .80f, "aiming reduces peak recoil within a burst");
        else hipPeak = peak;
        step(60);
        check(fps.mag[wpn] == rounds - fired && fabsf(fps.kickP) < .0001f &&
              fabsf(fps.kickY) < .0001f && fps.bloom < .0001f, "releasing the trigger stops fire and settles transient recoil");
        press(K_FIRE);
        check(fps.burstIndex == 1 && fps.mag[wpn] == rounds - fired - 1, "the next tap starts a fresh pattern");
        hold_(K_AIM,false);
        step(60);
      }
    }
    fprintf(stderr, bad ? "%d wrong\n" : "all good\n", bad);
    _Exit(bad ? 1 : 0);
  }
  if (!strcmp(argv[2], "response")) {
    calm();
    static Snap scene;
    const auto *saved = player.lastPose;
    for (int q = 0; q < 4; ++q) {
      auto &n = life.npc[q];
      n = std::decay_t<decltype(n)>();
      n.on = true;
      n.id = 42 + q;
      n.p = hero.p + vec3{4,0,0};
      n.yaw = 0;
      scene.t=gTime;
      life.write(scene);
      player.lastPose = &scene;
      const auto body = personSkel(scene.npc[q], n.look, scene);
      const bool leg = q >= 2;
      const int j = leg ? (q == 2 ? J_HIPL : J_HIPR) : (q == 0 ? J_SHL : J_SHR);
      const vec3 point = leg ? lerp(body.j[j+1], body.j[j+2], .5f) : body.j[j+1];
      const int sign = (q % 2) ? 1 : -1;
      const vec3 direction{0,0,float(-sign)}, start = point - direction;
      Player::Zone z = Player::MISS;
      // The torso behind an arm takes priority. Test both the full ray and
      // the isolated limb, stopping the latter just in front of the torso.
      if (!leg) {
        Player::Zone through = Player::MISS;
        player.traceNpc(q, start, direction, 2, through);
        fprintf(stderr, "      arm %d full ray zone %d\n", q, int(through));
        check(through == Player::CORE, "a long side ray through an arm reaches the torso");
      }
      const float reach = leg ? 2.f : .97f;
      player.traceNpc(q, start, direction, reach, z);
      fprintf(stderr, "      limb %d isolated zone %d\n", q, int(z));
      check(z == Player::LEFT_ARM + q, "animated limb intersected on the intended side");
      fps.hitT = fps.killT = 9;
      const float distance = player.bullet(start, direction, reach, .35f, DR_PLAYER, -1);
      check(distance < reach && n.wounds == 1 && fps.hitT == 0, "the limb hit reaches the character and the HUD once");
      check(leg ? n.legSide == sign && n.limp == 24 : n.armSide == sign && n.guarding == 60,
            "the reaction records the matching arm or leg");
      life.write(scene);
      const auto &shown = scene.npc[q];
      const int hold = leg ? (sign < 0 ? HD_LEG_L : HD_LEG_R) : (sign < 0 ? HD_ARM_L : HD_ARM_R);
      check(n.rag >= 0 ? shown.pose == PK_RAGDOLL : (shown.hold == hold && shown.phone > .99f),
            "the pose sent to the renderer contains the fall or the matching limb response");
      if (n.rag<0) check(shown.balance.zone==z && shown.balance.start==scene.t,"the live hit ray selects the matching movement");
      n.on = false;
    }
    player.lastPose = saved;
    fprintf(stderr, bad ? "%d wrong\n" : "all good\n", bad);
    _Exit(bad ? 1 : 0);
  }
  if (!strcmp(argv[2], "trigger")) {
    calm();
    Held mouse;
    auto tap = [&] {
      mouse.set(SRC_LEFT, true, game.in);
      mouse.set(SRC_LEFT, false, game.in);
      check(game.in.hit[K_FIRE] && !game.in.down[K_FIRE], "mouse tap dispatched before the frame");
      step(1);
    };
    for (int weapon : {WP_SMG, WP_MG}) {
      hero.has[weapon] = true;
      hero.ammo[weapon] = 160;
      fps.mag[weapon] = weapon == WP_SMG ? 30 : 80;
      press(weapon == WP_SMG ? K_4 : K_8);
      step(45);
      check(hero.weapon == weapon && fps.active(), "automatic weapon selected in first person");
      const int rounds = fps.mag[weapon], ammo = hero.ammo[weapon];
      tap();
      check(fps.mag[weapon] == rounds - 1 && hero.ammo[weapon] == ammo - 1,
            "a released click fires exactly once");
      tap();
      step(30);
      check(fps.mag[weapon] == rounds - 1, "cooldown blocks the next tap without queuing a shot");
      tap();
      step(30);
      check(fps.mag[weapon] == rounds - 2, "a later tap fires once and stops");
      press(K_RESET);
      step(3);
      tap();
      check(fps.reloadT > 0 && fps.mag[weapon] == rounds - 2, "no automatic tap during reload");
      step(300);
      check(fps.mag[weapon] == rounds && hero.ammo[weapon] == ammo - 2, "reload cannot replay a tap");
    }
    fprintf(stderr, bad ? "%d wrong\n" : "all good\n", bad);
    _Exit(bad ? 1 : 0);
  }
  if (!strcmp(argv[2], "driver")) {
    calm();
    const int id = cars.spawn(VK_SEDAN, hero.p + vec3{5,.1f,0}, PI/2, VM_SIM);
    check(id >= 0, "delayed driver fixture spawned");
    if (id < 0) _Exit(1);
    auto &c = cars.v[id];
    for (auto &v : cars.v) if (v.id != id) v.bleed = 0;
    for (int scenario : {0,1,2}) {
      c.driver = DR_CIVIL;
      c.corpse = DR_NONE;
      c.mode = VM_RAIL;
      c.shotAt = scenario==0 ? gTime-1 : scenario==1 ? gTime-180 : -999;
      c.blood = .342f;
      c.bleed = .1f;
      fps.hitT = fps.killT = 9;
      gBledOut = 0;
      player.bleedInCars(.05f);
      check(c.driver==DR_CIVIL && c.blood>.33f && !gBledOut, "driver remains active before the threshold");
      player.bleedInCars(.10f);
      check(c.driver==DR_NONE && c.corpse==DR_CIVIL && c.mode==VM_SIM, "driver leaves control to vehicle physics");
      check(gBledOut==int(scenario==0), "only a recent player hit is attributed");
      fps.step(1.f/60);
      const auto cue = bloodCall<grid_impact_cue>(fps.hitT, fps.killT, fps.head);
      check(!gBledOut && cue.kill==(scenario==0) && (cue.alpha>0)==(scenario==0),
            "a delayed confirmation reaches the HUD once");
      const float level = c.blood;
      player.bleedInCars(.5f);
      fps.step(.5f);
      check(c.blood==level && !gBledOut && fps.killT>.38f, "a vacant seat cannot trigger a duplicate confirmation");
    }
    fprintf(stderr,bad ? "%d wrong\n" : "all good\n",bad);
    _Exit(bad ? 1 : 0);
  }
  if (!strcmp(argv[2], "feedback")) {
    calm();
    fps.hitT = fps.killT = 9;
    fps.hit(true, true);
    auto cue = [] { return bloodCall<grid_impact_cue>(fps.hitT, fps.killT, fps.head); };
    check(cue().kill, "new elimination shows confirmation");
    fps.step(.08f);
    fps.hit(false, false);
    check(!cue().kill && !cue().head && cue().alpha == 1, "new ordinary hit replaces a recent elimination");
    fps.hit(true, false);
    for (int j = 0; j < 8; ++j) fps.hit(false, false);
    check(cue().head && !cue().kill, "pellets in the same tick preserve the head marker");
    fps.step(.21f);
    check(cue().alpha == 0, "an older elimination cannot light up again");
    const int i = cars.spawn(VK_SEDAN, hero.p + vec3{5, .1f, 0}, PI / 2, VM_SIM);
    check(i >= 0, "driver fixture spawned");
    if (i >= 0) {
      auto &c = cars.v[i];
      c.driver = DR_CIVIL;
      step(30);
      const auto head = [&] { return driverSkel(Player::carSnap(c)).j[J_HEAD]; };
      const vec3 origin = head() + c.right() * (player.homeSide(c) * 4.f);
      fps.hitT = fps.killT = 9;
      for (int j = 0; j < 9 && c.driver > 0; ++j)
        player.bullet(origin, norm(head() - origin), 60, .35f, DR_PLAYER, -1);
      check(c.driver == DR_NONE && c.corpse == DR_CIVIL && cue().kill, "driver elimination is confirmed");
      fps.step(.5f);
      const float before = fps.hitT;
      const float distance = player.bullet(origin, norm(head() - origin), 60, .35f, DR_PLAYER, -1);
      check(distance > 3.5f && distance < 4.2f && fps.hitT == before && cue().alpha == 0,
            "a further hit on the same dead driver makes no new living target marker");
    }
    calm();
    fps.on=true;
    player.toFoot({-33,0,-1},0);
    hero.weapon=WP_BAT;
    player.clip=&CL_BAT;
    fps.hitT=fps.killT=9;
    player.blow();
    check(cue().alpha==0, "swinging at empty air leaves the hit marker off");
    auto placeTarget=[&](int index,float distance) {
      auto &n=life.npc[index];
      n=std::decay_t<decltype(n)>();
      n.p=hero.p+yawDir(hero.yaw)*distance;
      n.on=true; n.hp=1; n.id=77+index; n.rag=-1; n.mode=Life::M_STAND;
      n.look=citizenLook(life.r); n.lk=gWardrobe.put(n.look);
    };
    placeTarget(0,1.1f);
    player.blow();
    check(life.npc[0].hp==.5f && cue().alpha==1 && !cue().kill, "bat confirms a real contact at the impact frame");
    calm();
    fps.hitT=fps.killT=9;
    hero.weapon=WP_RPG;
    placeTarget(1,4.f);
    const vec3 impact=player.chestOf(1)+vec3{0,.12f,0};
    player.detonate(impact,1.f,true);
    check(cue().kill && !player.liveTarget(1), "portable launcher confirms a live target on detonation");
    fps.hitT=fps.killT=9;
    player.detonate(impact,1.f,true);
    check(cue().alpha==0, "a repeated blast cannot confirm a defeated target twice");
    placeTarget(2,4.2f);
    player.detonate(impact);
    check(cue().alpha==0, "an unrelated explosion cannot trigger a launcher confirmation");
    fprintf(stderr, bad ? "%d wrong\n" : "all good\n", bad);
    _Exit(bad ? 1 : 0);
  }
  if (!strcmp(argv[2], "craft") || !strcmp(argv[2], "air") || !strcmp(argv[2], "bodies") || !strcmp(argv[2], "use")) {
    argv[2][0] == 'c' ? craftRules() : argv[2][0] == 'u' ? useRules() : argv[2][0] == 'b' ? (bodyRules(), optionRules(), playedRules(), leanRules(), rubbleRules(), brewRules()) : airRules();
    fprintf(stderr, bad ? "%d wrong\n" : "all good\n", bad);
    _Exit(bad ? 1 : 0);
  }
  if (shots) {
    const std::string dir = argv[3], only = argc > 4 ? argv[4] : "";
    auto shot = [&](const char *n) {
      if (only.empty() || std::string(n).find(only) != std::string::npos) png(dir + "/" + n + ".png");
    };
    gEnv.hour = 15;
    if (only == "street") {  // staged: a thief with a purse (0-2), two men fighting (3-5)
      const vec3 home = hero.p;
      quick = true, missions.cur = -1, police.clear();
      for (int k = 0; k < 2; k++) {
        calm(), street.end(1e9f);
        hero.p = home, mcam.yaw = cam.yaw = 0, mcam.pitch = 0, step(2);
        for (int i : {0, 1}) {
          auto &n = life.npc[i];
          n = Life::Npc(), n.on = true, n.id = 200 + i, n.guts = .9f, n.p = home + vec3{9.5f, 0, i * 1.6f - .8f};
          n.p.y = W.ground(n.p.x, n.p.z, n.p.y + 1).y;
          Rng g(31 + i * 7);
          n.look = citizenLook(g), n.look.hold = 0, n.lk = gWardrobe.put(n.look), n.want = 1.3f, n.link = life.net.find(n.p, 60);
        }
        k ? street.row() : street.snatch();
        for (int f = 0; f < 3; f++) quick = true, step(k ? 45 : 22), quick = false, step(4), png(dir + "/street" + std::to_string(k * 3 + f) + ".png");
      }
      return 0;
    }
    if (only == "fall") {  // eight people seen from the side, struck in different places: they go over at full length instead of folding up on the spot
      const vec3 home = hero.p;
      static const struct { float y, z; vec3 dv; } HIT[8] = {{1.30f, .05f, {2.2f, .2f, 0}}, {1.25f, -.06f, {2.2f, .2f, 0}}, {1.35f, .02f, {-2.2f, .2f, 0}}, {1.62f, 0, {2.4f, .2f, 0}},
                                                             {.50f, .09f, {2.2f, .1f, 0}},  {1.05f, .03f, {2.2f, .2f, 0}}, {1.30f, .20f, {2.2f, .2f, 0}},   {1.28f, 0, {3.5f, 1.2f, 0}}};
      float sum = 0;
      int flat_ = 0, n_ = 0;
      for (int round = 0; round < 4; round++) {
        quick = true, calm(), missions.cur = -1, police.clear(), fx.bloodOn = true;
        hero.p = home - vec3{0, 0, 0}, mcam.yaw = cam.yaw = 0, mcam.pitch = .10f, step(30);
        vec3 feet[4];
        for (int i = 0; i < 4; i++) {
          auto &n = life.npc[i];
          n = Life::Npc(), n.on = true, n.id = 500 + round * 8 + i, n.p = home + vec3{5.f, 0, -2.4f + 1.6f * i}, n.p.y = W.ground(n.p.x, n.p.z, n.p.y + 1).y, n.yaw = n.face = PI / 2;
          Rng g(63 + i + round * 9);
          n.look = citizenLook(g), n.look.hold = 0, n.lk = gWardrobe.put(n.look), n.want = 0, n.link = life.net.find(n.p, 60), feet[i] = n.p;
        }
        step(2);
        for (int i = 0; i < 4; i++) {  // they stand sideways to the camera: along the street is their left and right
          const auto &h = HIT[(round & 1) * 4 + i];
          life.hit(i, life.npc[i].p + vec3{0, h.y, 0}, vec3{h.z, h.dv.y, h.dv.x * (round < 2 ? 1.f : -1.f)}, h.y > 1.5f ? 3.f : 1.2f , true, .05f);
        }
        for (int f = 0; f < 6; f++) quick = false, step(1), png(dir + "/fall" + std::to_string(round) + std::to_string(f) + ".png"), quick = true, step(f < 4 ? 15 : 60);
        for (int i = 0; i < 4; i++)
          if (life.npc[i].rag >= 0) {
            const Ragdoll &g = life.rag[life.npc[i].rag];
            const float body = len(g.p[J_HEAD] - g.p[J_PELVIS]) + len(g.p[J_PELVIS] - (g.p[J_ANL] + g.p[J_ANR]) * .5f), away = len(flat(g.p[J_HEAD] - feet[i]));
            printf("round %d man %d: lies %.2f m long, head %.2f m from where he stood, style %d, knelt %.1f s\n", round, i, body, away, g.style, g.kneel);
            sum += away, flat_ += (away > .9f || g.kneel > 0) && body > 1.15f, n_++;  // whoever reels back, kneels and pitches forward ends with his head where he stood
          }
      }
      printf("fall: head %.2f m away on average, %d of %d at length\n", sum / std::max(1, n_), flat_, n_);
      check(n_ >= 12 && flat_ * 4 >= n_ * 3, "whoever is shot goes over at full length");
      return bad ? 2 : 0;
    }
    if (only == "catch") {  // people knocked over, not shot: their hands are on the ground before their heads
      const vec3 home = hero.p;
      int first = 0, n_ = 0;
      float knock = 0;
      for (int round = 0; round < 6; round++) {
        quick = true, calm(), missions.cur = -1, police.clear(), hero.p = home, mcam.yaw = cam.yaw = 0, mcam.pitch = .10f, step(20);
        for (int i = 0; i < 4; i++) {
          auto &n = life.npc[i];
          n = Life::Npc(), n.on = true, n.id = 700 + round * 8 + i, n.p = home + vec3{5.f, 0, -3.f + 2.f * i}, n.p.y = W.ground(n.p.x, n.p.z, n.p.y + 1).y, n.yaw = n.face = PI / 2;
          Rng g(163 + i + round * 9);
          n.look = citizenLook(g), n.look.hold = 0, n.lk = gWardrobe.put(n.look), n.want = 0, n.link = life.net.find(n.p, 60);
        }
        step(2);
        const float a = round * TAU / 6;
        for (int i = 0; i < 4; i++) life.hit(i, life.npc[i].p + vec3{0, 1.25f, 0}, vec3{cosf(a), .25f, sinf(a)} * (3.2f + 1.1f * i), .3f);
        bool hand[4] = {}, head[4] = {};
        for (int f = 0; f < 90; f++) {
          step(1);
          for (int i = 0; i < 4; i++)
            if (life.npc[i].rag >= 0 && !head[i]) {
              const Ragdoll &g = life.rag[life.npc[i].rag];
              auto over = [&](int j) { return g.p[j].y - W.ground(g.p[j].x, g.p[j].z, g.p[j].y).y; };
              if (!hand[i]) hand[i] = std::min(over(J_HAL), over(J_HAR)) < .09f;
              if (over(J_HEAD) < .16f) head[i] = true, first += hand[i], n_++, knock += std::max(0.f, (g.q[J_HEAD].y - g.p[J_HEAD].y) * 120);
            }
          if (round < 4 && f % 12 == 5 && f < 72) quick = false, step(1), png(dir + "/catch" + std::to_string(round) + std::to_string(f / 12) + ".png"), quick = true;
        }
      }
      printf("catch: hands first %d of %d, head comes down with %.2f m/s\n", first, n_, knock / std::max(1, n_));
      check(n_ < 8 || first * 4 >= n_ * 3, "whoever is knocked over puts out his hands");
      return bad ? 2 : 0;
    }
    if (only == "kill") {  // three metres off, shot twice in the chest and once in the head: what the bullet does, picture by picture
      const vec3 home = hero.p;
      quick = true, calm(), missions.cur = -1, police.clear(), fx.bloodOn = true;
      hero.has[WP_PISTOL] = true, hero.ammo[WP_PISTOL] = 60, hero.p = home, mcam.yaw = cam.yaw = 0, mcam.pitch = 0, press(K_3), step(60);
      auto &n = life.npc[0];
      n = Life::Npc(), n.on = true, n.id = 402, n.p = home + vec3{3.f, 0, .1f}, n.p.y = W.ground(n.p.x, n.p.z, n.p.y + 1).y, n.yaw = n.face = PI;
      Rng g(63);
      n.look = citizenLook(g), n.look.hold = 0, n.lk = gWardrobe.put(n.look), n.want = 0, n.link = life.net.find(n.p, 60);
      hold_(K_AIM, true), step(25);
      int at = 0;
      for (int s = 0; s < 3; s++) {
        const vec3 e = (n.rag >= 0 ? life.rag[n.rag].p[s < 2 ? J_CHEST : J_HEAD] : n.p + vec3{0, s < 2 ? 1.3f : 1.62f, 0}) - (hero.p + vec3{0, 1.62f, 0});
        mcam.yaw = atan2f(e.z, e.x), mcam.pitch = atan2f(-e.y, len(flat(e))), step(12);
        quick = false, press(K_FIRE), png(dir + "/kill" + std::to_string(at++) + ".png");
        for (int f = 0; f < 3; f++) quick = true, step(f ? 9 : 2), quick = false, step(1), png(dir + "/kill" + std::to_string(at++) + ".png");
        quick = true, step(10);
      }
      return 0;
    }
    if (only == "burst") {  // a rocket among six people beside a car, and one man shot in the leg: pieces fly, the wounded man lives on for a while
      const vec3 home = hero.p;
      auto stand = [&](int i, vec3 at) {
        auto &n = life.npc[i];
        n = Life::Npc(), n.on = true, n.id = 300 + i, n.p = at, n.p.y = W.ground(at.x, at.z, at.y + 1).y;
        Rng g(77 + i * 5);
        n.look = citizenLook(g), n.look.hold = 0, n.lk = gWardrobe.put(n.look), n.want = 1.3f, n.link = life.net.find(n.p, 60);
      };
      auto pic = [&](const std::string &n) { quick = false, step(1), png(dir + "/" + n + ".png"), quick = true; };
      quick = true, calm(), missions.cur = -1, police.clear(), gBodies.clearSevers(), fx.bloodOn = true;
      hero.p = home, mcam.yaw = cam.yaw = 0, mcam.pitch = -.06f, step(2);
      auto watch = [&](vec3 o, float d, const std::string &n) {  // from d metres away, looking at o
        hero.p = o - vec3{d, 0, 0}, hero.p.y = W.ground(hero.p.x, hero.p.z, o.y + 1).y, hero.v = {0, 0, 0}, step(25);
        const vec3 e = o - (hero.p + vec3{0, 1.62f, 0});
        mcam.yaw = atan2f(e.z, e.x), mcam.pitch = atan2f(-e.y, len(flat(e))), step(25), pic(n);
      };
      for (int q = 0; q < 2; q++) {  // everything at once, with little push: the pieces lie together and can be looked at
        calm(), gBodies.clearSevers();
        for (auto &b : debris.b) b.on = false;
        stand(q, home + vec3{4.f, 0, q ? 3.f : -1.f});
        life.hit(q, life.npc[q].p + vec3{0, 1.2f, 0}, {2.4f, .6f, 0}, 3, true, .1f), step(6);
        player.tear(q, 63, {.9f, .4f, 0}), step(8);
        watch(life.rag[std::max(0, life.npc[q].rag)].p[J_CHEST], 2.1f, "near" + std::to_string(q * 2)), step(60);
        watch(life.rag[std::max(0, life.npc[q].rag)].p[J_CHEST], 1.3f, "near" + std::to_string(q * 2 + 1));
      }
      if (getenv("NEAR")) return 0;
      calm(), gBodies.clearSevers(), hero.p = home, mcam.yaw = cam.yaw = 0, mcam.pitch = -.06f, step(30);
      const vec3 at = home + vec3{9.5f, .3f, 0};
      for (int i = 0; i < 6; i++) stand(i, at + vec3{cosf(i * 1.05f), 0, sinf(i * 1.05f)} * (1.3f + .55f * i));
      const int car = cars.spawn(VK_SEDAN, home + vec3{12.2f, .1f, 2.2f}, 1.2f, VM_SIM);
      step(3), pic("burst0");
      player.detonate(at, 1), step(2);
      int limbs = 0, metal = 0, torn = 0;
      for (auto &b : debris.b) limbs += b.on && b.mesh >= DEB_LIMB && b.mesh < DEB_CHUNK, metal += b.on && b.mesh >= 100 && b.mesh < DEB_LIMB;
      for (int i = 0; i < 6; i++) torn += gBodies.severedMask(300 + i) != 0;
      printf("limbs %d, of the car %d, torn %d of 6\n", limbs, metal, torn);
      check(limbs >= 10 && torn >= 5, "a rocket takes the people beside it apart");
      check(metal >= 6 && cars.v[car].wrecked, "and the car");
      for (int k = 1; k < 6; k++) step(k < 3 ? 9 : k < 4 ? 30 : 90), pic("burst" + std::to_string(k));
      calm(), gBodies.clearSevers(), hero.p = home, mcam.pitch = .30f, step(2);
      for (auto &b : debris.b) b.on = false;
      stand(1, home + vec3{4.2f, 0, .3f});
      auto &n = life.npc[1];
      n.id = 303, n.yaw = n.face = 0;  // one of those who crawl
      life.hit(1, n.p + vec3{0, .5f, 0}, {2.6f, .2f, .3f}, .25f, true, .016f), life.hit(1, n.p + vec3{0, .6f, .1f}, {2.6f, .2f, .3f}, .1f, true, .016f);
      for (int k = 0; k < 6; k++) step(k ? 170 : 40), printf("wounded %d: hp %.2f blood %.2f crawled %.2f\n", k, n.hp, n.blood, n.rag >= 0 ? life.rag[n.rag].crawled : -1.f), mcam.yaw = atan2f(n.p.z - hero.p.z, n.p.x - hero.p.x), mcam.pitch = .24f, watch(life.rag[std::max(0, n.rag)].p[J_CHEST], 1.9f, "hurt" + std::to_string(k));
      return bad ? 2 : 0;
    }
    if (only == "handling") {  // numbers, no pictures: how far a car dives, squats and leans, and how long a shot throws the sight off
      quick = true, calm(), hero.has[WP_PISTOL] = true, hero.ammo[WP_PISTOL] = 60;
      press(K_3), step(60), hold_(K_AIM, true), step(40);
      const float p0 = fps.kickP;
      press(K_FIRE);
      float top = 0;
      int peak = 0, back = 0;
      for (int i = 1; i < 60; i++) {
        if (fps.kickP - p0 > top) top = fps.kickP - p0, peak = i;
        if (!back && i > peak + 1 && fps.kickP - p0 < top * .2f) back = i;
        step(1);
      }
      hold_(K_AIM, false);
      printf("pistol: %.2f degrees up after %.2f s, 80%% back after %.2f s\n", top * 57.3f, peak / 60.f, back / 60.f);
      const vec3 at0{AIR_RUN, W.ground(AIR_RUN, -250, 60).y + .1f, -250};  // nothing in the way on the runway
      for (int kind : {VK_SEDAN, VK_SPORT, VK_CIVIC, VK_VAN}) {
        const int id = (player.toFoot(at0 + vec3{8, 0, 0}, PI / 2), W.stream(at0, {}, true), cars.spawn(kind, at0, PI / 2, VM_SIM));
        cars.v[id].driver = DR_NONE;
        player.toFoot(player.doorSpot(cars.v[id], -1), 0), step(15), player.beginEnter(id);
        for (int i = 0; i < 400 && hero.mode != PM_CAR; i++) step(1);
        if (hero.mode != PM_CAR) { printf("%d: not in\n", kind); continue; }
        auto &c = cars.v[id];
        auto nose = [&] { return asinf(clampf(qrot(c.q, {1, 0, 0}).y, -1, 1)) * 57.3f; };
        auto lean = [&] { return asinf(clampf(qrot(c.q, {0, 0, 1}).y, -1, 1)) * 57.3f; };
        c.v = {}, step(60);
        const quat q0 = c.q;
        const vec3 F = norm(flat(qrot(c.q, {1, 0, 0})));
        const float n0 = nose(), l0 = lean();
        float squat = 0, dive = 0, side = 0;
        hold_(K_UP, true);
        for (int i = 0; i < 150; i++) step(1), squat = std::max(squat, nose() - n0);
        const float v0 = len(c.v);
        hold_(K_LEFT, true);
        for (int i = 0; i < 24; i++) step(1), side = std::max(side, fabsf(lean() - l0));
        hold_(K_LEFT, false), hold_(K_UP, false);
        c.p = {at0.x, c.p.y, at0.z + 60}, c.q = q0, c.v = F * 16, c.w = {}, step(20);
        const vec3 a = c.p;
        const float v1 = len(c.v), n1 = nose();
        hold_(K_DOWN, true);
        int t = 0;
        while (t < 240 && dot(c.v, F) > .4f) step(1), t++, dive = std::max(dive, n1 - nose());
        hold_(K_DOWN, false);
        printf("car %d: squat %.1f, lean %.1f at %.0f m/s, dive %.1f degrees, %.0f m/s to 0 in %.1f s and %.1f m\n", kind, squat, side, v0, dive, v1, t / 60.f, len(c.p - a));
        check(dive > .6f && dive < 3 && squat > .4f && squat < 3 && t < 180, "a car nods under the brakes and squats under power, and stops");
        player.toFoot(at0 + vec3{8, 0, 0}, 0), c.on = false, step(10);
      }
      return 0;
    }
    if (only == "front") {  // what stands behind a bumper that is gone
      quick = true, calm(), gEnv.hour = 15.f;
      int n = 0;
      for (int k : {VK_PRELUDE, VK_SEDAN, VK_CIVIC, VK_NSX}) {
        const int i = cars.spawn(k, {-30, .1f, 0}, 0, VM_SIM);
        cars.v[i].driver = DR_NONE;
        cars.v[i].broken |= 1u << VP_BUMP_F;
        player.toFoot({-26.4f, .1f, 1.4f}, PI), step(30);
        const vec3 d = cars.v[i].p + vec3{1.8f, .1f, 0} - (hero.p + vec3{0, 1.6f, 0});
        mcam.mode = 0, mcam.yaw = atan2f(d.z, d.x), mcam.pitch = -atan2f(d.y, len(flat(d)));
        quick = false, step(4), quick = true, png(dir + "/front" + std::to_string(n++) + ".png");
        cars.remove(i);
      }
      return 0;
    }
    if (only == "soak") {  // water thrown on the windscreen, and the blades that clear it
      quick = true, calm(), gEnv.hour = 15.f, gEnv.rain = .5f, gEnv.wet = 1;
      const int sd = cars.spawn(VK_SEDAN, {-30, .1f, 0}, 0, VM_SIM);
      cars.v[sd].driver = DR_NONE;
      player.toFoot(player.doorSpot(cars.v[sd], -1), 0), step(15);
      player.beginEnter(sd);
      for (int i = 0; i < 400 && hero.mode != PM_CAR; i++) step(1);
      mcam.mode = cam.mode = 3;
      step(90);
      Vehicle &c = cars.v[sd];
      check(c.wipe != 0, "the wipers run in the rain");
      quick = false, step(4), png(dir + "/soak0.png");
      c.soakT = 0, c.soakK = 1, c.soakZ = -.3f;
      for (int i = 1; i < 9; i++) step(i < 3 ? 5 : 14), png(dir + "/soak" + std::to_string(i) + ".png");
      check(c.soakT > 1 && c.soakT < 3, "the water on the glass grows old");
      return 0;
    }
    if (only == "reflect") {  // headlights on a street sign and on a number plate
      quick = true;
      calm();
      gEnv.hour = 23.f;
      const Prop *q = nullptr;
      for (auto &p : W.props)
        if (p.kind == PR_SIGNPOST && !p.broken && fabsf(p.p.z) < 60 && (!q || len(flat(p.p - vec3{-30, 0, 0})) < len(flat(q->p - vec3{-30, 0, 0})))) q = &p;
      check(q != nullptr, "there is a sign to drive up to");
      if (!q) return 1;
      const vec3 face = xform(mAt({0, 0, 0}, q->yaw), vec3{1, 0, 0});
      vec3 side = cross(face, vec3{0, 1, 0});
      if (W.ground(q->p.x + side.x * 3, q->p.z + side.z * 3, 3).y > W.ground(q->p.x - side.x * 3, q->p.z - side.z * 3, 3).y - .05f) side = side * -1.f;  // the road lies lower
      const vec3 at = q->p + face * 12.f + side * 4.4f;
      for (auto &c : cars.v)
        if (len(flat(c.p - q->p)) < 30) c.on = false;
      const int sd = cars.spawn(VK_SEDAN, {at.x, at.y + .1f, at.z}, atan2f(-face.z, -face.x), VM_SIM);
      const vec3 ah = q->p + face * 3.f + side * 4.4f;
      cars.spawn(VK_SEDAN, {ah.x, ah.y + .1f, ah.z}, atan2f(-face.z, -face.x), VM_PARKED);
      cars.v[sd].driver = DR_NONE;
      player.toFoot(player.doorSpot(cars.v[sd], -1), 0), step(15);
      player.beginEnter(sd);
      for (int i = 0; i < 400 && hero.mode != PM_CAR; i++) step(1);
      quick = false;
      step(40);
      printf("lights %d engine %d night %.2f lamps %d, car %.1f %.1f, sign %.1f %.1f yaw %.2f\n", cars.v[sd].lights, (int)cars.v[sd].engine, gEnv.night(), (int)gEnv.lamps(), cars.v[sd].p.x, cars.v[sd].p.z, q->p.x, q->p.z, q->yaw);
      png(dir + "/reflect-behind.png");
      mcam.mode = cam.mode = 3;
      step(40);
      png(dir + "/reflect-seat.png");
      gEnv.rain = gEnv.wet = 1;
      step(30);
      png(dir + "/reflect-wet.png");
      mcam.mode = cam.mode = 0;
      hold_(K_UP, true), step(150);
      png(dir + "/reflect-drive.png");
      hold_(K_UP, false);
      return 0;
    }
    if (only == "cockpit") {
      quick = true;
      calm();
      gEnv.hour = 15.f;
      // 1) LHD sedan cockpit view while turning
      const int sd = cars.spawn(VK_SEDAN, {-30, .1f, 0}, 0, VM_SIM);
      cars.v[sd].driver = DR_NONE;
      player.toFoot(player.doorSpot(cars.v[sd], -1), 0), step(15);
      player.beginEnter(sd);
      for (int i = 0; i < 400 && hero.mode != PM_CAR; i++) step(1);
      mcam.mode = cam.mode = 3;
      hold_(K_RIGHT, true), step(18);
      quick = false;
      step(4);
      png(dir + "/cockpit-sedan.png");
      for (int side = 0; side < 2; side++) {  // at nine and at three o'clock the thumb is up and the fingers go round the far side of the rim
        const vec3 out{0, 0, side ? 1.f : -1.f}, up{0, 1, 0}, back{-1, 0, 0};
        vec3 wrist, th[5];
        Bodies::Rot r;
        float bend[4][3];
        holdRim(side, out * .19f, out, up, back, .19f, wrist, r, bend, th);
        check(side ? "the right hand holds the wheel the right way round" : "the left hand holds the wheel the right way round", r.z.y > .8f && dot(r.x, back) < -.4f && dot(wrist, back) > 0, fmt("thumb %.2f fingers %.2f wrist %.3f", r.z.y, dot(r.x, back), dot(wrist, back)));
      }
      hold_(K_RIGHT, false);
      // 2) RHD Civic Type R cockpit view on 46th Street
      quick = true;
      player.toFoot({-44, .14f, stZ(46) + 7}, -PI / 2), step(55);
      int cv = -1;
      for (auto &c : cars.v)
        if (c.on && c.kind == VK_CIVIC && !c.locked) { cv = c.id; break; }
      if (cv >= 0) {
        player.toFoot(player.doorSpot(cars.v[cv], 1), -PI / 2), step(20);
        player.beginEnter(cv);
        for (int i = 0; i < 400 && hero.mode != PM_CAR; i++) step(1);
        mcam.mode = cam.mode = 3;
        hold_(K_LEFT, true), step(14);
        quick = false;
        step(4);
        png(dir + "/cockpit-civic.png");
        for (int i = 0; i < 3; i++) {  // straight on with the door shut, then turned either way
          hold_(K_LEFT, i == 1), hold_(K_RIGHT, i == 2);
          quick = true, step(40), quick = false, step(4);
          png(dir + "/cockpit-civic" + std::to_string(i) + ".png");
          if (!i) {
            const Vehicle &c = cars.v[cv];
            printf("door %.2f broken %x dent %d mode %d\n", c.door, c.broken, c.dent, (int)hero.mode);
            check(fabsf(c.door) < .01f, "the door is shut again");
            for (int k = 0; k < 2; k++) {
              for (int n = 0; n < 5; n++) mcam.freeT = 1, mcam.yaw = hero.yaw + (k ? 1.1f : .55f), step(1);
              png(dir + "/cockpit-civic-side" + std::to_string(k) + ".png");
            }
            mcam.freeT = 0;
          }
        }
        hold_(K_RIGHT, false);
        hold_(K_LEFT, false);
      }
      // 3) from under the helmet: straight on, and with the bars turned
      for (int k : {VK_SPORTBIKE, VK_BMX}) {
        if (hero.mode != PM_FOOT) player.toFoot({-30, .1f, 0}, 0), step(10);
        const int id = cars.spawn(k, {-30, .1f, 3}, 0, VM_SIM);
        player.enter(id), mcam.mode = cam.mode = 3;
        for (int i = 0; i < 2; i++) {
          hold_(K_RIGHT, i == 1);
          quick = true, step(25), quick = false, step(4);
          png(dir + "/cockpit-bike" + (k == VK_BMX ? "b" : "a") + std::to_string(i) + ".png");
        }
        hold_(K_RIGHT, false);
      }
      // 4) at the controls of a jet ski, a boat, a helicopter and a plane: as he sees them, then turned to look down at his hands
      int off_ = 0;
      for (int k = 0; k < CK_N; k++) {
        player.toFoot({-760, k >= CK_HELI ? 90.f : waterY(-760, 500) + 1, 501}, -PI / 2);
        crafts.put(9, k, {-760, k >= CK_HELI ? 90.f : waterY(-760, 500), 500}, -PI / 2, {1, 1, 1});
        W.stream({-760, 5, 500}, {0, 0, -1}, true);
        player.aboardCraft(9), mcam.mode = cam.mode = 2;
        quick = true, step(50), quick = false, step(4);
        const CraftS o = crafts.snap(9);
        for (int side = 0; side < 2; side++) {
          const float d = len(player.craftPose(o, {1, 0, 0}, 0, 0).j[side ? J_HAR : J_HAL] - Crafts::handle(o, side).p);
          fprintf(stderr, "craft %d hand %d: %.3f m from the handle\n", k, side, d);
          if (d > .09f) printf("FAIL  a hand is off the controls\n"), off_++;
        }
        png(dir + "/cockpit-craft" + std::to_string(k) + "a.png");
        for (int side = 0; side < 2; side++) {
          View q;
          q.eye = o.p + qrot(o.q, CRAFT[k].eye - vec3{0, CRAFT[k].cy, 0}), q.at = Crafts::handle(o, side).p, q.fov = .75f;
          for (int i = 0; i < 5; i++) game.draw(q, 1.f / 60, fb, w, h, 1, false), done();
          png(dir + "/cockpit-craft" + std::to_string(k) + (side ? "c.png" : "b.png"));
        }
      }
      if (off_) return 3;
      return 0;
    }
    if(only=="response"){
      quick=true; calm();
      auto fired=[&](int fx,long from){
        for(long i=from;i<snd.notes;i++) if(snd.note[i%Audio::NOTES].sfx==fx) return true;
        return false;
      };
      vec3 origin{Ridge::homes[1],Ridge::top+.14f,Ridge::front-2.5f};
      W.stream(origin,{},true); player.toFoot(origin,PI/2); mcam.yaw=PI/2;
      press(K_3);step(48);
      fps.bodycam=2;
      long start=snd.notes;
      press(K_FIRE);
      check(fired(SX_ROOM_HIT,start),"short early return under the ceiling");
      step(2);
      vec3 d{0,0,1}; fps.beam=d;
      check(fps.followBeam(d,1.f/60,0).y>.025f,"beam lifts with pistol recoil");
      // quick mode draws only once per 30 steps. Exercise the lamp at the
      // actual presentation rate, including settling after a small pan.
      float worst=0;
      for(int hz:{30,60,120}){
        auto controller=fps;
        controller.beam=norm(vec3{.2f,.09f,1});
        vec3 aim{};
        for(int frame=0;frame<hz*3/4;frame++){
          controller.settle(1.f/hz,false);
          aim=controller.followBeam(d,1.f/hz,0);
        }
        worst=std::max(worst,len(aim-d));
      }
      check(worst<.0001f,"beam settles back on line at 30, 60 and 120 Hz");
      step(44);
      for(auto &c:viewmodel.brass)c.age=10;
      auto hit=[&](vec3 p){
        auto &c=viewmodel.brass[0];
        c=Viewmodel::spent(p,{0,-3,0},.019f);
        long n=snd.notes;
        viewmodel.animateCases(DT);
        return fired(SX_CASING,n);
      };
      check(hit(origin+vec3{0,.012f,0}),"brass rings on floorboards");
      vec3 lawn=origin+vec3{5,-.129f,12};
      check(W.ground(lawn.x,lawn.z,lawn.y+.1f).surf==SF_GRASS && !hit(lawn),"grass absorbs the case");
      player.toFoot(lawn,-PI/2);step(28);start=snd.notes;
      press(K_FIRE);
      check(fired(SX_SHOT,start) && !fired(SX_ROOM_HIT,start),"outdoor shot has no ceiling return");
      for(int type:{SX_CASING,SX_ROOM_HIT,SX_CRASH}){
        Noises f;
        auto bank=f.get(type);
        float peak=0; bool finite=true;
        for(auto &wave:bank) for(float y:wave) { finite &= std::isfinite(y);peak=std::max(peak,fabsf(y)); }
        check(finite && peak>.05f && peak<=1,"synthesized samples in range");
      }
      return bad?2:0;
    }
    if (only == "crash") {  // what is left of a car after a pole, a wall, another car's side, and a blow from the right
      quick = true; calm(); gEnv.hour = 15;
      const vec3 here = hero.p;
      auto run = [&](const std::string &n, vec3 to, vec3 d, float v, int kind, float back, float off) {
        const vec3 s = cross(d, vec3{0, 1, 0});
        vec3 p = to - d * (VEH[kind].half.x + back) + s * off;
        p.y = W.ground(p.x, p.z, to.y + .6f).y + .05f;
        player.toFoot(p - d * 9.f + s * 5.f, 0);
        const int id = cars.spawn(kind, p, atan2f(d.z, d.x), VM_SIM);
        if (id < 0) return check(false, "car for the crash");
        step(6);
        auto &c = cars.v[id];
        c.v = d * v;
        step(150);
        auto pic = [&](const char *w_, vec3 l, vec3 at, float fov) {
          View q;
          q.eye = c.at(l), q.at = c.at(at), q.fov = fov;
          if (q.eye.y < c.p.y + .4f) q.eye.y = c.p.y + .4f;
          for (int i = 0; i < 6; i++) game.draw(q, 1.f / 60, fb, w, h, 1, false), done();
          png(dir + "/" + n + w_ + ".png");
        };
        const vec3 e = VEH[kind].half;
        if (n[0] == 'w') c.v = d * -4.5f, step(70);  // back from the wall to see the front
        pic("a", {e.x + 1.9f, 1.5f, 1.7f}, {e.x * .5f, .7f, 0}, .85f);
        pic("b", {-1.2f, 1.45f, -3.6f}, {.5f, .7f, 0}, .85f);
        if (n[0] == 'p') c.v = d * -4.f, step(50), pic("d", {e.x + 1.5f, 3.1f, .3f}, {e.x * .7f, .5f, 0}, .85f), pic("e", {e.x + 2.6f, 1.1f, 1.1f}, {e.x * .6f, .6f, 0}, .75f);  // backed off, the notch lies open
        pic("c", {e.x * .55f, 1.75f, -.9f}, {.3f, 1.05f, .1f}, .75f);
        fprintf(stderr, "%s: health %.2f loose %x broken %x nose %.2f m in\n", n.c_str(), c.health, c.loose, c.broken, -latticeAt(c.s(), c.d, {e.x, c.s().cy, 0}).x);
        if (n[0] == 'p') check(c.d[LN].z > .1f && c.d[LN].z < .47f && fabsf(cutRoom(c.d, {c.d[LN].x, 0, c.d[LN].y}, {1, 0, 0}) - c.d[LN].z) < .001f, "a post leaves a notch in the nose, and fits into it");
        fprintf(stderr, "  notches %.2f %.2f %.2f m\n", c.d[LN].z, c.d[LN + 2].z, c.d[LN + 4].z);
        cars.remove(id);
      };
      int pole = -1;
      float best = 1e9f;
      for (int i = 0; i < (int)W.sol.size(); i++) {
        const Solid &q = W.sol[i];
        const vec3 c{q.cx, here.y, q.cz};
        if (q.hx > .16f || q.hz > .16f || std::max(q.ya, q.yb) - here.y < 2.5f || q.y0 > here.y + .4f) continue;
        for (int k = 0; k < 4; k++) {
          const vec3 d = yawDir(k * PI / 2), from = c - d * 9.f + vec3{0, .7f, 0}, side = cross(d, vec3{0, 1, 0});
          if (W.ray(from, d, 8.5f) < 8.5f || W.ray(from + side * 1.1f, d, 10.5f) < 10.5f || W.ray(from - side * 1.1f, d, 10.5f) < 10.5f) continue;
          if (carsRay(from, d, 9) < 9 || len(c - here) > best) continue;
          best = len(c - here), pole = i * 4 + k;
        }
      }
      check(pole >= 0, "a pole with a free way to it");
      if (pole >= 0) {
        const vec3 c{W.sol[pole / 4].cx, here.y, W.sol[pole / 4].cz}, d = yawDir(pole % 4 * PI / 2);
        run("pole", c, d, 13, VK_SEDAN, 4.f, .15f), run("pole2", c, d, 20, VK_CIVIC, 5.f, -.5f);
      }
      // a house front across the street with nothing before it
      vec3 d{0, 0, 1}, p = here;
      best = 1e9f;
      for (int i = -30; i <= 30; i++)
        for (int k = 0; k < 4; k++) {
          const vec3 q = yawDir(k * PI / 2), s = cross(q, vec3{0, 1, 0}), o = here + s * (i * 1.7f) + vec3{0, .7f, 0};
          int who = -1;
          const float t = W.ray(o, q, 34, true, &who);
          if (who < 0 || t > 33 || t < 9 || W.sol[who].prop >= 0 || W.sol[who].top(0) < 5 || len(o + q * t - here) > best) continue;
          if (fabsf(W.ray(o + s * 1.f, q, 34) - t) > .05f || fabsf(W.ray(o - s * 1.f, q, 34) - t) > .05f || carsRay(o, q, t) < t) continue;
          best = len(o + q * t - here), p = o + q * t, d = q;
        }
      run("wall", p, d, 11, VK_SEDAN, 3.f, 0);
      run("wall2", p, d, 17, VK_CIVIC, 3.f, 0);
      return bad ? 2 : 0;
    }
    if (only == "stance") {  // low, landing, turning on the spot, the walk from in front and round a bend, a real wall
      quick = true; calm(); gEnv.hour = 14;
      fps.on = false;
      const vec3 at = hero.p;
      const float yaw = hero.yaw;
      auto pic = [&](const std::string &n, vec3 from, float up = 1.1f) {
        View v;
        v.eye = hero.p + from + vec3{0, up, 0}, v.at = hero.p + vec3{0, .85f, 0}, v.fov = .8f;
        game.draw(v, 1.f / 60, fb, w, h, 1, false), done();
        png(dir + "/" + n + ".png");
      };
      const vec3 F = yawDir(yaw), side = cross(F, vec3{0, 1, 0});
      float slip = 0;
      vec3 foot[2];
      bool down[2] = {};
      auto planted = [&](bool from) {  // how far a foot on the ground moves in a frame
        for (int q = 0; q < 2; q++) {
          const vec3 a = player.sk.j[q ? J_SOR : J_SOL];
          const bool d = a.y < hero.p.y + .012f;
          if (from && d && down[q]) slip = std::max(slip, len(flat(a - foot[q])));
          down[q] = d, foot[q] = a;
        }
      };
      player.toFoot(at, yaw), step(30);
      hold_(K_X, true);
      for (int i = 0; i < 6; i++) step(5), pic("d" + std::to_string(i), side * -2.8f);
      step(20);
      hold_(K_UP, true), step(40);
      for (int i = 0; i < 40; i++) {
        step(1), planted(i > 0);
        if (i % 5 == 0) pic("s" + std::to_string(i / 5), side * -2.8f);
      }
      printf("low walk: planted foot moves %.4f m a frame at %.2f m/s\n", slip, len(hero.v));
      check(slip < .012f, "low walk holds its feet");
      hold_(K_UP, false), hold_(K_X, false), step(60);
      player.toFoot(at, yaw), step(20);
      player.landed(7.f);
      for (int i = 0; i < 8; i++) step(5), pic("l" + std::to_string(i), side * -2.8f);
      step(60);
      // turning: his body goes round at once, his feet after it
      slip = 0;
      for (int i = 0; i < 48; i++) {
        hero.yaw = wrapPi(yaw + 1.9f * sat(i / 40.f));
        step(1), planted(i > 0);
        if (i % 6 == 0) pic("t" + std::to_string(i / 6), F * 2.8f);
      }
      float left = 0;
      for (int q = 0; q < 2; q++) left = std::max(left, fabsf(wrapPi(player.footing.yaw[q] - hero.yaw)));
      printf("turning: planted foot moves %.4f m a frame, %.2f rad behind at the end\n", slip, left);
      check(slip < .012f && left < .56f, "his feet step round after him");
      for (int run = 0; run < 2; run++) {  // from in front; round a bend
        player.toFoot(at, yaw), step(10);
        hold_(K_UP, true), hold_(K_MANUAL, run), step(50);
        for (int i = 0; i < 8; i++) {
          if (i == 4) hold_(K_RIGHT, true), step(12);
          step(5), pic(std::string(run ? "r" : "w") + std::to_string(i), yawDir(hero.yaw) * 3.2f);
        }
        hold_(K_UP, false), hold_(K_RIGHT, false), hold_(K_MANUAL, false), step(60);
      }
      // over the first few walls and ledges of the town itself
      int over = 0, up = 0;
      for (int gx = -40; gx <= 40 && over + up < 4; gx++)
        for (int gz = -40; gz <= 40 && over + up < 4; gz++) {
          const vec3 p{at.x + gx * 2.3f, 0, at.z + gz * 2.3f};
          const Ground g = W.ground(p.x, p.z, at.y + .5f);
          if (fabsf(g.y - at.y) > .4f) continue;
          for (int d = 0; d < 4; d++) {
            const float y = d * PI / 2;
            vec3 z;
            const vec3 b{p.x, g.y, p.z};
            vec3 b_ = b;
            if (W.collide(b_, .3f, .3f, 1.7f, z)) break;
            hero.p = b;
            Player::Ledge l;
            if (!player.findLedge(yawDir(y), 1.2f, 1.5f, l) || l.car >= 0 || l.h < .55f || (l.over ? over : up) >= 2) continue;
            player.toFoot(b, y), step(6);
            if (!player.findLedge(yawDir(y), 1.2f, 1.5f, l)) continue;
            player.startClimb(l);
            if (!player.recorded) continue;
            const std::string n = l.over ? "wv" + std::to_string(over++) : "wc" + std::to_string(up++);
            const vec3 s = cross(yawDir(y), vec3{0, 1, 0}), c = l.edge;
            const int k = (int)ceilf(player.actD * 60);
            for (int i = 0; i < k; i++) {
              if (i % std::max(1, k / 6) == 0 && i / std::max(1, k / 6) < 6) {
                View v;
                v.eye = c - s * 3.2f - yawDir(y) * .6f + vec3{0, .9f, 0}, v.at = c + vec3{0, .1f, 0}, v.fov = .8f;
                game.draw(v, 1.f / 60, fb, w, h, 1, false), done();
                png(dir + "/" + n + std::to_string(i / std::max(1, k / 6)) + ".png");
              }
              step(1);
            }
            step(30);
            printf("%s at %.1f %.1f, %.2f m high, ends %.2f above\n", n.c_str(), c.x, c.z, l.h, hero.p.y - b.y);
            break;
          }
        }
      check(over + up > 0, "walls of the town are crossed");
      fps.on = true;
      return bad ? 2 : 0;
    }
    if (only == "cross") {  // over a low wall and up onto a ledge, seen from the side
      quick = true; calm(); gEnv.hour = 14;
      const vec3 at = hero.p;
      fps.on = false;
      const float yaw = hero.yaw;
      const vec3 F = yawDir(yaw), side = cross(F, vec3{0, 1, 0});
      for (int k = 0; k < 4; k++) {
        const float hi = k == 0 ? .9f : k == 1 ? 1.2f : k == 2 ? .7f : 1.4f;
        player.toFoot(at, yaw), step(20);
        Player::Ledge l;
        l.n = F * -1.f, l.h = hi, l.over = k < 2;
        l.edge = hero.p + F * .85f + vec3{0, hi, 0};
        l.land = l.over ? l.edge + F * .62f - vec3{0, hi, 0} : l.edge + F * .98f;
        const vec3 from = hero.p;
        player.startClimb(l);
        player.lg.land = l.land;
        const int n = (int)ceilf(player.actD * 60);
        float jump = 0, slip = 0, reach = 0;
        vec3 was = hero.p, foot[2];
        bool down[2] = {};
        for (int i = 0; i < n; i++) {
          step(1);
          if (player.act != Player::A_VAULT && player.act != Player::A_CLIMB) break;
          jump = std::max(jump, len(hero.p - was)), was = hero.p;
          const BodyIn b = player.standing(0);
          for (int q = 0; q < 2; q++) {
            const vec3 a = q ? b.anR : b.anL;
            const float over = a.y - ANKLE - (dot(a - l.edge, F) > -.05f && !l.over ? l.edge.y : from.y);
            if (over < .02f && down[q]) slip = std::max(slip, len(flat(a - foot[q])));
            down[q] = over < .02f, foot[q] = a;
            const float held = player.cx.hold(q, lerp(player.cx.from, player.cx.to, player.actT / player.actD));
            if (held > .99f) reach = std::max(reach, len(player.sk.j[q ? J_HAR : J_HAL] - l.edge) - .45f);
          }
          if (i % std::max(1, n / 8) == 0 && i / std::max(1, n / 8) < 8) {
            View v;
            v.eye = l.edge - side * 3.4f + vec3{0, 1.1f - hi, 0}, v.at = l.edge + vec3{0, .75f - hi, 0}, v.fov = .8f;
            game.draw(v, 1.f / 60, fb, w, h, 1, false), done();
            png(dir + "/x" + std::to_string(k) + std::to_string(i / std::max(1, n / 8)) + ".png");
          }
        }
        printf("crossing %d: %.2f s, %.3f m most in a step, planted foot moves %.3f m, hand %.3f m short\n", k, n / 60.f, jump, slip, reach);
        check(jump < .16f && slip < .06f && reach < .05f, "recorded crossing holds its contacts");
      }
      fps.on = true;
      return bad ? 2 : 0;
    }
    if(only=="climb"){
      using namespace Ridge;
      quick=true; calm(); gEnv.hour=16.5f;
      vec3 startAt{NJ_AV[2]+1.7f,NJ_Y+.025f,gate+9.f};
      W.stream(startAt,{},true); player.toFoot(startAt,-PI/2);step(8);
      int id=cars.spawn(VK_CIVIC,startAt,-PI/2);
      if(id<0)return 2;
      player.enter(id); auto &car=cars.v[id];
      float error=0,altitude=0;
      int shot=0;
      for(int f=0;f<1200 && hero.mode==PM_CAR;++f){
        float d=gate-car.p.z;
        if(d>164) break;
        float aim=10.f;
        vec3 goal{pathX(2,d+aim)+1.7f,car.p.y,car.p.z-aim};
        float e=dot(norm(flat(goal-car.p)),car.right());
        game.in.ax=clampf(e*1.72f,-1,1);
        hold_(K_UP,car.speed()<14);
        step(1);
        altitude=std::max(altitude,car.p.y-NJ_Y);
        error=std::max(error,fabsf(car.p.x-pathX(2,gate-car.p.z)-1.7f));
        if(shot<3 && d>28+shot*54){
          View v; v.eye=car.at({-6,1.94f,1.32f}); v.at=car.at({1,.94f,0}); v.fov=.90f;
          for(int i=0;i<8;i++){game.draw(v,1.f/60,fb,w,h,1,false);done();}
          png(dir+"/drive"+std::to_string(++shot)+".png");
        }
      }
      hold_(K_UP,false); game.in.ax=0;
      fprintf(stderr,"%.2f m north of gate, %.2f m climb, %.2f m max deviation\n",gate-car.p.z,altitude,error);
      check(gate-car.p.z>=164 && altitude>10,"drive from street grid up the winding hill");
      check(error<2.6f && hero.mode==PM_CAR && car.health>.95f,"remains on road without crashing");
      return bad?2:0;
    }
    if(only=="action"){
      quick=true; calm();
      const vec3 p{Ridge::homes[1],Ridge::top+.14f,Ridge::front+1.42f};
      W.stream(p,{},true); player.toFoot(p,PI/2); mcam.yaw=PI/2; mcam.pitch=0;
      auto snap=[&](const char *name){
        quick=false; step(1); png(dir+"/"+name+".png");quick=true;
      };
      quick=false; step(52); quick=true;
      press(K_6); step(53);
      snap("rifle-ready");
      check(R.heldOn && hero.weapon==WP_RIFLE,"rifle drawn");
      unsigned cases=viewmodel.nextBrass;
      press(K_FIRE);step(8);snap("rifle-recoil");
      check(viewmodel.nextBrass==cases && fps.mag[WP_RIFLE]==4,"case stays until the bolt opens");
      step(14);snap("rifle-cycle");
      check(viewmodel.nextBrass==cases+1,"one rifle case ejected on extraction");
      step(38);snap("rifle-return");
      check(viewmodel.nextBrass==cases+1 && player.fireT<=0,"action closed, ready again");
      hold_(K_AIM,true);step(42);snap("optic");
      check(mcam.fov<.32f && !R.heldOn,"optical sight and magnification");
      hold_(K_AIM,false);step(38);
      press(K_3);step(48);snap("service");
      press(K_4);step(48);snap("compact");
      return bad?2:0;
    }
    if(only=="tyres"){
      quick=true; calm();
      const float outer=steerAt(VK_CIVIC,0,.41f), inner=steerAt(VK_CIVIC,1,.41f);
      check(inner>.41f && outer<.41f && fabsf(inner+steerAt(VK_CIVIC,0,-.41f))<.0001f &&
        steerAt(VK_CIVIC,3,.41f)==0,"inside front wheel turns more in both directions");
      auto grass=tyrePatch(SF_GRASS,0,17,0,false,false);
      auto road=tyrePatch(SF_ASPHALT,0,17,0,false,false);
      auto dirt=tyrePatch(SF_DIRT,0,17,0,false,false);
      auto wreck=tyrePatch(SF_ASPHALT,0,17,.19f,true,false);
      check(grass.drag>dirt.drag && dirt.drag>road.drag && road.friction>dirt.friction,"rolling losses and grip");
      check(wreck.drag>road.drag && wreck.friction<road.friction,"damaged wheels pull and scrub");
      check(tyrePatch(SF_DIRT,1,17,0,false,false).friction<dirt.friction &&
            tyrePatch(SF_DIRT,0,17,0,false,true).drag<dirt.drag,"rain and SUV response");
      auto brake=[&](bool gravel){
        const vec3 p=gravel?vec3{-1560,Ridge::top+.02f,Ridge::gate-226}:vec3{-1650,Ridge::top+.02f,Ridge::gate-Ridge::crest+1.6f};
        float yaw=gravel?PI/2:0;
        W.stream(p,{},true); player.toFoot(p,yaw); step(8);
        int id=cars.spawn(VK_CIVIC,p,yaw);
        if(id<0)return -1.f;
        player.enter(id); auto &car=cars.v[id];
        step(18);
        const vec3 at=car.p;
        car.v=car.fwd()*17;
        for(float &omega:car.wv) omega=17/car.s().wheelR;
        hold_(K_DOWN,true);
        int ticks=0;
        while(car.speed()>1.3f && ticks++<350) step(1);
        hold_(K_DOWN,false);
        float dist=len(flat(car.p-at));
        fprintf(stderr,"%s %.2f m, %d ticks, final speed %.2f\n",gravel?"dirt":"road",dist,ticks,car.speed());
        check(ticks>20 && ticks<350 && hero.mode==PM_CAR && dist>5 && dist<48,"controlled stop from 17 m/s");
        player.toFoot(p,yaw);
        return dist;
      };
      gEnv.wet=gEnv.rain=0;
      float dry=brake(false), loose=brake(true);
      check(loose>dry*1.12f,"longer stopping distance on gravel");
      return bad?2:0;
    }
    if (only=="ridge") {
      using namespace Ridge;
      quick=true; calm(); gEnv.hour=16.5f;
      auto move=[&](vec3 p,float yaw){
        W.stream(p,{},true); player.toFoot(p,yaw); mcam.yaw=yaw; mcam.pitch=0; step(24);
      };
      auto pic=[&](std::string name,vec3 p,vec3 at,float fov=.93f){
        View v; v.eye=p; v.at=at; v.fov=fov;v.focus=len(at-p);
        for(int i=0;i<8;i++){game.draw(v,1.f/60,fb,w,h,1,false);done();}
        png(dir+"/"+name+".png");
      };
      float grade=0; int blocked=0; float length=0;
      move({-1560,40.1f,gate+9},-PI/2);
      routes([&](int i,int j,vec2 a,vec2 b){
        float slope=fabsf(terrainY(a.x,a.y)-terrainY(b.x,b.y))/len(b-a);
        grade=std::max(grade,slope); length+=len(b-a);
        for(float offset:{-2.f,0.f,2.f}){
          vec2 p=a+norm(vec2{b.y-a.y,a.x-b.x})*offset;
          float y=terrainY(p.x,p.y);
          if(W.ground(p.x,p.y,y+1.6f).y>y+.17f)++blocked;
        }
      });
      fprintf(stderr,"%.1f m track, grade %.3f, raised %d\n",length,grade,blocked);
      check(grade<.145f && !blocked,"three clear approaches");
      check(W.ground(-1560,gate-2,45).surf==SF_DIRT && W.ground(-1740,gate-2,45).surf==SF_ASPHALT,"separate gravel and paved contacts");
      move({-1550,top+.1f,gate-crest},PI);
      pic("panorama",{-1568,114,-1180},{-1588,52,-1300},.86f);
      pic("highway",{-1578,top+1.52f,gate-crest+1.2f},{-1654,top,-1305});
      int access=0;
      for(float x:homes){
        vec3 o{x,top,Ridge::front};
        move(o+vec3{0,.05f,5},-PI/2);
        if(x==homes[1]){
          move(o+vec3{10,.05f,7},-PI/2);
          pic("cottage",o+vec3{-6.8f,1.83f,10},o+vec3{0,2.1f,-1},.85f);
          pic("lounge",o+vec3{.58f,1.72f,-2.16f},o+vec3{-3.2f,1.25f,-3.3f},1.13f);
          pic("kitchen",o+vec3{-1.1f,1.65f,-1.8f},o+vec3{3.4f,1.35f,-3.6f},.95f);
          pic("room",o+vec3{1.25f,1.63f,-7.77f},o+vec3{-3,1.27f,-6.8f},1.03f);
          move(o+vec3{0,.05f,5},-PI/2);
        }
        hold_(K_UP,true); for(int j=0;j<240 && hero.p.z>Ridge::front-6;++j) step(1); hold_(K_UP,false); step(5);
        fprintf(stderr,"door %.1f reached %.2f %.2f %.2f\n",x,hero.p.x,hero.p.y,hero.p.z);
        check(hero.p.z<Ridge::front-5 && fabsf(hero.p.y-top-.14f)<.1f,"walk to bedroom");
        hold_(K_DOWN,true);for(int j=0;j<250 && hero.p.z<Ridge::front+3;++j) step(1);hold_(K_DOWN,false);step(6);
        check(hero.p.z>Ridge::front+2.2f && fabsf(hero.p.y-top)<.1f,"walk back outside");
        for(auto &c:cars.v) if(c.on && !c.locked && len(c.p-(o+vec3{1,0,13}))<3)++access;
      }
      fprintf(stderr,"cars %d\n",access);
      check(access>=3,"parked cars at the houses");
      vec2 a=route(2,75),b=route(2,118);
      move({a.x,height(a.x,a.y)+.08f,a.y},-PI/2);
      int w = 0;
      for (vec2 q : {vec2{-1694, 926}, vec2{-1493, 1055}, vec2{-1800, gate - 120}, vec2{-1430, gate - 60}}) {  // among the trees, by day
        const float y = terrainY(q.x, q.y);
        move({q.x, y + .08f, q.y}, 0);
        pic(("forest" + std::to_string(w++)).c_str(), {q.x, y + 1.65f, q.y}, {q.x + 20, y + .9f, q.y + 9});
      }
      pic("country",{a.x,height(a.x,a.y)+1.55f,a.y},{b.x,height(b.x,b.y)+.84f,b.y});
      return bad?2:0;
    }
    if (only=="cover") {
      calm();
      for(auto &c:cars.v) if(c.on && len(flat(c.p-vec3{-21,0,1}))<14) c.on=false;  // whatever is parked there would be cover too
      const int first=cars.spawn(VK_NSX,{-21,0,-1},PI/2);
      const int next=cars.spawn(VK_NSX,{-21,0,4},PI/2);
      const int k=police.person(AR_COP,{-18,0,-1},PI,WP_PISTOL);
      if(first<0 || next<0 || k<0) return 2;
      Actor &n=police.a[k];
      n.sees=true; n.job=Actor::HUNT; n.think=0; n.fire=3;
      auto tick=[&](){police.shootout(k,hero.p,len(n.p-hero.p),1.f/60);};
      tick();
      check(n.cover==first && n.sheltered(),"chooses nearby parked car");
      cars.v[first].v={0,0,-4};
      tick();
      check(n.cover==next && n.sheltered(),"leaves driving car for second cover");
      cars.v[next].wrecked=true;
      tick();
      check(n.cover!=next && n.cover!=first,"abandons wreck too");
      cars.v[first].on=cars.v[next].on=false;
      n.on=false;
      const int g[2]={police.person(AR_COP,hero.p+vec3{10,0,-1},PI,WP_PISTOL),police.person(AR_COP,hero.p+vec3{10,0,1},PI,WP_PISTOL)};
      if(g[0]<0 || g[1]<0) return 2;
      const vec3 from=norm(flat(police.a[g[0]].p-hero.p));
      police.flanker=-1; police.flankT=0;
      int who=-1, most=0; float way=1;
      for(int i=0;i<360;++i) {
        police.shooters=1;  // somebody keeps him busy
        for(int q:g) { Actor &u=police.a[q]; u.sees=true; u.job=Actor::HUNT; u.fire=3; police.shootout(q,hero.p,len(u.p-hero.p),1.f/60); }
        if(police.flanker>=0) who=police.flanker, ++most;
        if(who>=0) way=std::min(way,dot(from,norm(flat(police.a[who].p-hero.p))));
      }
      fprintf(stderr,"flank: who %d, %d ticks, cos %.2f\n",who,most,way);
      check(who==g[0] || who==g[1],"one man goes round him");
      check(way<.6f,"and really gets to his side");
      return bad?2:0;
    }
    if (only=="chase") {
      // A real driving input on 10th Ave, with live traffic and officers in pursuit.
      const vec3 startAt{avX(A10),.02f,stZ(47)-46};
      const float yaw=-PI/2;
      quick=true; player.toFoot(startAt,yaw); step(6);
      const int id=cars.spawn(VK_CIVIC,startAt,yaw);
      if(id<0) return 2;
      auto &car=cars.v[id];
      player.enter(id); hero.heat=2.6f;
      car.v=car.fwd()*16.f;
      for(float &omega:car.wv) omega=16.f/car.s().wheelR;
      const int cop=police.unit(VK_POLICE,startAt+vec3{0,0,16},yaw,2,Squad::CHASE);
      check(cop>=0,"police pursuit present");
      hold_(K_UP,true);
      int nearby=0, follow=0, junctions=0;
      float far=0;
      int samples=0, firstFace=R.cityProbe.updates; double worst=0,total=0;
      for(int f=0;f<800 && hero.mode==PM_CAR;f++){
        const float err=car.p.x-startAt.x+car.fwd().x*10.f;
        hold_(K_LEFT,err>.35f); hold_(K_RIGHT,err<-.35f);
        for(auto &c:cars.v) {  // he drives straight on without looking: whoever stands across his lane is taken away
          const vec3 d=flat(c.p-car.p); const float on=dot(d,car.fwd());
          if(c.on && &c!=&car && !(cop>=0 && police.u[cop].car==&c-cars.v) && on>0 && on<34 && len(d-car.fwd()*on)<7) c.on=false;
        }
        step(1);
        far=std::max(far,startAt.z-car.p.z);
        int count=0;
        for(auto &c:cars.v) if(c.on && c.driver==DR_CIVIL && len(c.p-car.p)<90) ++count;
        nearby=std::max(nearby,count);
        if(cop>=0 && police.u[cop].on && police.u[cop].car>=0){
          const Squad &s=police.u[cop];
          const auto &patrol=cars.v[s.car];
          if(patrol.on && patrol.gen==s.gen && len(patrol.p-car.p)<80) ++follow;
        }
        if(car.p.z<stZ(48+junctions)-7 && fabsf(car.p.x-startAt.x)<9) ++junctions;
        if(f%8==0 && f>40) {
          View v; v.eye=car.at({-6,2.1f,2.25f}); v.at=car.at({1,.71f,0}); v.fov=.93f;
          auto t=ms(); game.draw(v,1.f/60,fb,w,h,1,false); done();
          double dt=ms()-t; total+=dt; worst=std::max(worst,dt); ++samples;
          if(f==96 || f==216 || f==360 || f==440 || f==648) png(dir+"/run"+std::to_string(f)+".png");
        }
        if(junctions>=4) break;
      }
      if(hero.mode!=PM_CAR) {
        fprintf(stderr,"out of the car: mode %d health %.0f, car wrecked %d at %.1f %.1f\n",(int)hero.mode,(double)hero.hp,(int)car.wrecked,car.p.x,car.p.z);
        for(auto &c:cars.v) if(c.on && len(c.p-car.p)<12) fprintf(stderr,"  near: %s driver %d at %.1f %.1f v %.1f\n",c.s().name,(int)c.driver,c.p.x,c.p.z,len(c.v));
      }
      hold_(K_UP,false); hold_(K_LEFT,false); hold_(K_RIGHT,false);
      fprintf(stderr,"%.1f m north, %d intersections, peak %d civilian cars, followed %d frames, %d draws %.2f mean %.2f worst ms\n",
              far,junctions,nearby,follow,samples,total/std::max(samples,1),worst);
      fprintf(stderr,"%d city faces including regular game views\n",R.cityProbe.updates-firstFace);
      check(follow>60 && nearby>0,"pursuit runs with civilian traffic");
      check(junctions>=2,"drives across multiple intersections");
      return bad?2:0;
    }
    if (only=="damage") {
      quick=true; calm();
      vec3 d{0,0,1}, p{};
      bool found=false;
      for(int x=-105;x<130 && !found;++x) {
        vec3 o{float(x),1.28f,6};
        int id=-1;
        float t=W.ray(o,d,13,true,&id);
        Breach b; b.r=2.32f; b.seed=937u+31u*(uint32_t)W.version;
        if((x<-60 || x>18) && t>2 && t<13 && carsRay(o,d,t)>=t && W.measure(b,o+d*t,-d,id) && !b.in && b.foot && std::min(b.lf,b.rt)>1.25f) {
          p=o+d*t; found=true;
        }
      }
      check(found,"found intact street facade"); if (!found) return 2;
      player.toFoot({p.x,.18f,p.z-2.55f},PI/2); mcam.yaw=PI/2; step(20);
      auto snap=[&](std::string name) {
        View v; v.eye=p-d*7+vec3{1.7f,.64f,0}; v.at=p+vec3{0,.62f,0}; v.fov=.84f; v.focus=7;
        game.draw(v,1.f/60,fb,w,h,1,false); done(); png(dir+"/"+name+".png");
      };
      snap("wall");
      const double begun=ms();
      gEvents.push(EV_EXPLODE,p-d*1.1f,1,-1,DR_PLAYER); step(4);
      const double colliders=ms();
      check(W.hurt.size()==1,"blast opens one wall"); if(W.hurt.empty()) return 2;
      Breach b=W.hurt.back();
      auto &tile=*W.tile[b.tile];
      for(int wait=0; wait<2500 && tile.made!=tile.rev; ++wait){
        W.stream(p,{},true); std::this_thread::sleep_for(std::chrono::milliseconds(2));
      }
      fprintf(stderr,"4 sim frames incl. collision %.2f ms, updated mesh ready after %.2f ms\n",colliders-begun,ms()-begun);
      check(tile.made==tile.rev,"updated mesh committed");
      step(72); snap("breach");
      auto open=[&](){return W.ray(b.c+b.n*.85f,-b.n,1.85f,true)>1.7f;};
      check(open(),"line of sight through new opening");
      check(!breakFront({EV_WALL,p,25,-1,0,-d}) && W.hurt.size()==1,"duplicate impact ignored");
      player.toFoot({b.c.x,.18f,b.c.z-1.42f},PI/2); mcam.yaw=PI/2; step(3);
      hold_(K_UP,true); step(70); hold_(K_UP,false);
      fprintf(stderr,"wall %.2f %.2f player %.2f %.2f %.2f\n",p.x,p.z,hero.p.x,hero.p.y,hero.p.z);
      check(dot(hero.p-b.c,b.n)<-.4f,"walk inside");
      quick=false; step(2); png(dir+"/inside.png"); quick=true;
      W.stream({1200,0,800},{},true); W.stream(p,{},true);
      check(open(),"breach reloads after streaming");
      W.restore({}); W.stream(p,{},true);
      check(!open() && W.hurt.empty(),"new run restores solid");
      check(breakFront({EV_WALL,p,25,-1,0,-d}) && open(),"direct hard impact opens wall");
      W.restore({}); W.stream(p,{},true);
      vec3 launch{p.x,.02f,p.z-8};
      player.toFoot(launch,PI/2); calm();
      int i=cars.spawn(VK_CIVIC,launch,PI/2);
      if(i<0) return 2;
      player.enter(i);
      auto &car=cars.v[i];
      car.v=d*30;
      for(float &omega:car.wv) omega=30/car.s().wheelR;
      hold_(K_UP,true);
      for(int n=0;n<40 && W.hurt.empty();++n) step(1);
      hold_(K_UP,false);
      fprintf(stderr,"impact at %.2f %.2f, breaches %zu\n",car.p.x,car.p.z,W.hurt.size());
      check(!W.hurt.empty() && open(),"vehicle contact produces a real breach");
      return bad?2:0;
    }
    if (only=="world") {
      auto capture=[&](std::string name) {
        quick=false; step(2); png(dir+"/"+name+".png"); quick=true;
      };
      quick=true; calm();
      char folder[]="/private/tmp/gridlock-phone-XXXXXX";
      if(!mkdtemp(folder)) return 3;
      saves.dir=folder; saves.off=false;
      press(K_PHONE); step(210);
      capture("phone");
      auto &phone=IFone::phone;
      check(phone.active() && phone.os.ready(),"phone boots");
      phone.camOpen(true);
      phone.camShoot(0);
      capture("album");
      check(phone.gallery.photo[0]!=0,"shutter captured the street");
      phone.gallery.finishShot(true);
      check(phone.gallery.result.saved,"shutter writes photo and index");
      phone.camOpen(false);
      press(K_PHONE); step(70);
      phone.quit();
      unlink((std::string(folder)+"/IFONE Photos/"+phone.gallery.names[0]).c_str());
      rmdir((std::string(folder)+"/IFONE Photos").c_str());
      unlink((std::string(folder)+"/ifone.txt").c_str());
      unlink((std::string(folder)+"/save.txt").c_str());
      saves.off=true; saves.dir.clear();
      if(rmdir(folder)) fprintf(stderr,"inspect test folder %s\n",folder);
      check(!phone.active(),"phone closes");
      press(K_PAUSE); front.page=Front::OPTIONS; front.opt=12; step(18);
      capture("options"); press(K_PAUSE); step(12); press(K_PAUSE); step(14);
      check(game.mode==Game::PLAY,"resume after options");
      for(int i=0;i<2;i++) {
        auto &room=inter.rooms[i];
        player.toFoot(room.door,0); step(40); press(K_ACT); step(105);
        fprintf(stderr,"room %d at %.1f %.1f %.1f\n",gInside,hero.p.x,hero.p.y,hero.p.z);
        check(gInside==i && len(hero.p-inter.rooms[i].p)<5,"keeper room has solid floor");
        check(inter.keeperSlot[i]>=0 && life.npc[inter.keeperSlot[i]].vendor, "staff survives district change");
        mcam.yaw=PI+.36f; step(16); capture(i?"depot":"second");
        if(!i){
          player.toFoot(room.p+vec3{.2f,.08f,-1.84f},-PI/2);
          mcam.yaw=-PI/2; step(20); press(K_ACT);
          check(gShopMenu,"open store at counter");
          capture("gear"); hero.cash=900;
          press(K_ACT); step(3);
          check(gGearOwned&1 && gGear[0]==0 && hero.cash==900-GEAR[0].price,"gear bought once");
          press(K_X);
          player.toFoot(room.p+vec3{3.4f,.08f,0},PI); step(25);
        }
        press(K_ACT); step(100);
        check(gInside==-1 && len(hero.p-inter.rooms[i].door)<4,"street return");
      }
      return bad?2:0;
    }
    if (only=="bodycam") {
      calm();
      quick=true;
      auto still=[&](const char *name,int setting) {
        fps.bodycam=setting;
        step(35);
        quick=false;
        step(3);
        png(dir+"/"+name+".png");
        quick=true;
      };
      press(K_3);
      still("standard",0);
      still("wide",1);
      hold_(K_AIM,true); still("sight",1);
      hold_(K_AIM,false); press(K_4); still("wide-smg",1);
      gEnv.hour=23;
      player.toFoot({.5f,.2f,-12.7f},-2.84f);
      mcam.yaw=-2.84f; mcam.pitch=.12f;
      still("shop",1);
      auto middle=[&]{ std::vector<uint8_t> q(40*40*4); glReadPixels(w/2-20,h/2+40,40,40,GL_RGBA,GL_UNSIGNED_BYTE,q.data()); int n=0; for(size_t i=0;i<q.size();i++) if(i%4<3) n+=q[i]; return n; };
      const int dark=middle(); still("light",2);
      check(middle()>dark*1.25f,"the bodycam light reaches the wall in front");
      press(K_PAUSE);
      front.page=Front::OPTIONS;
      front.opt=10;
      quick=false; step(20);
      png(dir+"/body-options.png");
      return 0;
    }
    if (only=="block") {
      calm();
      auto go = [&](vec3 p,float yaw,float pitch,const char *label) {
        player.toFoot(p,yaw); mcam.yaw=yaw; mcam.pitch=pitch; quick=true; step(28); quick=false; step(2);
        for (int i=0;i<200 && !rooms.ready(p);i++) usleep(20000), step(1);
        step(12);
        png(dir+"/"+label+".png");
      };
      go({1,0,-1},-PI/2,-.15f,"shops");
      go({.5f,.2f,-12.7f},-2.84f,.12f,"deli");
      go({6,.2f,-12.38f},-2.10f,.12f,"pizza");
      go({Deli::ladderX,.2f,-9.27f},-PI/2,-.55f,"ladder");
      go({-14.75f,.2f,-12.1f},-1.89f,.52f,"records");
      go({-52,.2f,-12.1f},-1.89f,.52f,"video");
      go({.4f,.2f,-12.3f},PI*.93f,.16f,"deli-clerk");
      go({7.6f,.2f,-12.3f},PI*1.13f,.10f,"pizza-room");
      go({-12.6f,.2f,-12.3f},PI*1.13f,.13f,"records-room");
      go({-50.4f,.2f,-12.3f},PI*1.13f,.13f,"video-room");
      go({1,Deli::roof,-12.17f},PI/2,.67f,"roof");
      press(K_6); quick=true; step(45); hold_(K_AIM,true); step(38); quick=false; step(2);
      png(dir+"/rooftop-scope.png");
      return 0;
    }
    if (only=="doors") {  // what tells an open place from a painted front
      calm();
      auto go = [&](vec3 p,float yaw,float pitch,const char *label) {
        player.toFoot(p,yaw); mcam.yaw=yaw; mcam.pitch=pitch; quick=true; step(28); quick=false; step(2);
        for (int i=0;i<200 && !rooms.ready(p);i++) usleep(20000), step(1);
        step(12);
        png(dir+"/"+label+".png");
      };
      go({4,.2f,-5.5f},-PI/2,0,"open-deli");
      go({-46,.2f,-7},-2.3f,0,"open-video");
      go({Ridge::homes[1]+2,Ridge::top+.1f,Ridge::front+12},-PI/2,0,"open-ridge");
      go({4,.2f,-5.5f},-PI/2,0,"back");
      press(K_PAUSE); front.openMap(true); chart.magTo=1.2f; quick=false; step(40); png(dir+"/open-map.png");
      return 0;
    }
    if (only=="scope") {  // the three steps of the rifle's glass
      calm(); quick=true;
      player.toFoot({4,.14f,-5.5f},0); mcam.yaw=0; mcam.pitch=0; press(K_6); step(60); hold_(K_AIM,true); step(50);
      float was=mcam.fov;
      for (int i=0;i<3;i++) {
        quick=false; step(8); shot(fmt("scope%d",i).c_str()); quick=true;
        press(K_CAM); step(40);
        if (i<2) check("the glass of the rifle enlarges further", mcam.fov<was*.6f, fmt("%.3f to %.3f",was,mcam.fov)), was=mcam.fov;
      }
      check("after the strongest glass comes the weakest", fps.glass==0, "");
      return 0;
    }
    if (only=="fight") {  // two minutes of war without the player: do they get at each other?
      quick=true; war.start(false); war.raid=1e9f; step(10); player.toFoot({War::on(WarField::CX,0).x-90,PIT_Y,WarField::CZ-140},0);
      std::map<int,vec3> was; int stuck=0, seen=0;
      for (int t=0;t<12;t++) {
        for (int k=0;k<600;k++) { hero.hp=1; step(1); }
        for (int k=0;k<(int)(sizeof(police.a)/sizeof(police.a[0]));k++) { auto &q=police.a[k]; if (!q.on||q.out||q.spot<0) continue; const auto &c=WarField::covers()[q.spot]; const float way=hypotf(c.x-q.p.x,c.z-q.p.z); seen++; if (way>3 && q.rag<0 && q.sp<1 && was.count(k) && len(was[k]-q.p)<1.5f) stuck++, fprintf(stderr,"stuck %d at %.0f %.0f, %.0f m to go, foe %d\n",k,q.p.x-WarField::CX,q.p.z-WarField::CZ,way,q.foe); was[k]=q.p; }
        fprintf(stderr,"%3d s: %d and %d left\n",(t+1)*10,war.left[1],war.left[2]);
      }
      { auto t0=std::chrono::steady_clock::now(); auto ms=[&]{ const auto t=std::chrono::steady_clock::now(); const float d=std::chrono::duration<float,std::milli>(t-t0).count(); t0=t; return d; };
        gWays.survey(); const float s0=ms(); const auto &C=WarField::covers(); float worst=0; for (int i=0;i<60;i++) { ms(); gWays.find(0,War::on(C[i%C.size()].x,C[i%C.size()].z-2),War::on(C[i*7%C.size()].x,C[i*7%C.size()].z+2)); worst=std::max(worst,ms()); }
        int shut=0, covered=0; for (uint8_t q:gWays.shut) shut+=q; for (const auto &c:C) covered+=gWays.shut[WarWays::cell({c.x,0,c.z})];
        check("the map of ways knows the obstacles", shut>300 && covered>=(int)C.size()*9/10, fmt("%d squares shut, %d of %d covers",shut,covered,(int)C.size()));
        check("finding a way is quick", worst<4, fmt("%.0f ms once for the map, at most %.2f ms a way",s0,worst)); }
      check("nobody hangs on an obstacle", stuck*20<=seen, fmt("%d of %d",stuck,seen));
      // who wins hangs on every single round: at least three on either side and a dozen in all
      check("both sides lose men", war.left[1]<=57 && war.left[2]<=57 && war.left[1]+war.left[2]<=108, fmt("%d and %d",war.left[1],war.left[2]));
      return 0;
    }
    if (only=="kerb") {  // street furniture where it stands in town, from two sides
      struct P { int kind; const char *n; float d; };
      int found=0; quick=true; step(30);
      for (const P &k : {P{PR_MAILBOX,"mail",2.4f},P{PR_PHONE,"phone",2.6f},P{PR_METER,"meter",1.7f},P{PR_DUMPSTER,"dump",3.8f},P{PR_NEWSSTAND,"stand",5.f}}) {
        const Prop *b=nullptr; const vec3 me=hero.p;
        for (const Prop &q : W.props) if (q.kind==k.kind && !q.broken && (!b || len(q.p-me)<len(b->p-me))) b=&q;
        for (int t=1;t<14 && !b;t++) { player.toFoot({me.x+(t%2?1:-1)*t*45.f,CURB,me.z+(t%3-1)*70.f},0); step(90); for (const Prop &q : W.props) if (q.kind==k.kind && !q.broken) b=&q; }
        if (!b) { fprintf(stderr,"none near: %s\n",k.n); continue; }
        found++; const Prop q=*b;
        for (int v=0;v<2;v++) { const vec3 e=yawDir(q.yaw+(v?-.7f:.6f))*-1.f; vec3 p=q.p-e*k.d; player.toFoot(p,0); hero.hp=1; mcam.yaw=atan2f(e.z,e.x); mcam.pitch=.18f; quick=false; step(40); png(dir+fmt("/%s%d.png",k.n,v)); quick=true; }
      }
      check("the street has its furniture", found>=4, fmt("%d of 5",found));
      return 0;
    }
    if (only=="driver") {  // at the wheel: unhurt, hit in the belly, the left arm, the leg, the neck, dead
      quick=true; block.start(); gDash.big.clear(); gDash.bigT=0; step(60); hero.weapon=WP_FISTS;
      const int i=cars.spawn(VK_CLASSIC, vec3{Hamlet::CX-5,NJ_Y+.05f,Hamlet::CZ+.5f}, 0, VM_SIM); Vehicle &c=cars.v[i]; c.driver=DR_CIVIL; c.gen=77; c.in.hand=true;
      const int J[]={-1,J_PELVIS,J_SHL+1,J_HIPL+1,J_NECK,-2};
      for (int k=0;k<6;k++) { c.wound=(int8_t)std::max(-1,J[k]); if (J[k]==-2) c.corpse=DR_CIVIL, c.driver=DR_NONE; c.v={0,0,0};
        const vec3 h=c.at(c.s().seat+vec3{.1f,.45f,0}), p=h+c.fwd()*1.0f-c.right()*1.55f, e=h-vec3{p.x,NJ_Y+1.62f,p.z};
        player.toFoot({p.x,NJ_Y+.02f,p.z},0); mcam.yaw=atan2f(e.z,e.x); mcam.pitch=-atan2f(e.y,len(flat(e))); quick=false; step(6); png(dir+fmt("/seat%d.png",k)); quick=true; }
      return 0;
    }
    if (only=="hamlet") {  // the small map: whole, hit by two rockets from different places, and shot at
      quick=true; block.start(); gDash.big.clear(); gDash.bigT=0; step(60); hero.weapon=WP_FISTS;
      auto look=[&](const char *n, vec3 rel, vec3 to) { const vec3 p{Hamlet::CX+rel.x,NJ_Y+.02f,Hamlet::CZ+rel.z}, e=vec3{Hamlet::CX+to.x,NJ_Y+to.y,Hamlet::CZ+to.z}-(p+vec3{0,1.6f,0}); player.toFoot(p,0); hero.hp=1; mcam.yaw=atan2f(e.z,e.x); mcam.pitch=-atan2f(e.y,len(flat(e))); quick=false; step(8); png(dir+fmt("/%s.png",n)); quick=true; };
      auto gone=[&](int h) { int n=0; for (auto &q:block.home[h].p) n+=q.gone; return n; };
      for (int h=0;h<Hamlet::HOUSES;h++) { const int f=block.settle(h); check(fmt("house %d stands by itself",h).c_str(), f==0 && block.home[h].sol0>=0, fmt("%d fall, %d pieces, box %d",f,(int)block.home[h].p.size(),block.home[h].sol0)); }
      int parked=0,driving=0,people=0,pairs=0;
      for(auto &n:life.npc) if(n.on && Hamlet::inside(n.p.x,n.p.z)) {++people;pairs+=n.lead && n.mate>=0;}
      for(auto &c:cars.v) if(c.on && Hamlet::inside(c.p.x,c.p.z)) {
        parked+=c.mode==VM_PARKED;
        driving+=c.mode==VM_RAIL && c.driver==DR_CIVIL && len(c.v)>1;
      }
      check("ten parked cars and four moving drivers",parked==10 && driving==4,fmt("%d parked, %d moving",parked,driving));
      check("pedestrians and walking companions",people>=10 && people<=26 && pairs>=1,fmt("%d people, %d pairs",people,pairs));
      look("street", {-60,0,2.5f}, {10,3,-2}); look("corner", {8,0,2}, {-28,4,-9}); look("house", {-15,0,5}, {-15,2.6f,-7}); look("south", {30,0,-1}, {8,2.5f,9}); look("room", {-18.6f,.16f,-9.5f}, {-14,1.2f,-13}); look("pond", {24,0,40}, {45,.5f,35}); look("garden", {-52,0,42}, {-51,.6f,27}); look("farm", {19,0,18}, {34,1,22}); look("shed", {-49,0,27}, {-57,1.4f,20}); look("edge", {-56,0,37}, {-63,.6f,43});
      const vec3 o{Hamlet::CX,NJ_Y,Hamlet::CZ};
      look("roof", {-8,0,12}, {4,6.5f,11}); look("gable", {-4,0,17}, {4,5.5f,12}); look("pole", {15.5f,0,3}, {19.5f,8,6.4f}); look("yard", {15,0,24}, {9,1.5f,17}); look("porch", {17,0,20.5f}, {12.4f,1.3f,16.5f}); look("onporch", {12.6f,.2f,16.7f}, {13.7f,.6f,16.6f}); look("porch2", {-47.5f,0,-21}, {-44.2f,1.4f,-16.5f}); look("swing", {-47.5f,0,27}, {-43,1,34});
      for (int h : {2,4,5}) {
        auto stair=std::find_if(block.thing.begin(),block.thing.end(),[&](const auto &t) {
          return t.on && t.mesh==BlockTown::STAIR && t.lot==h && std::abs(t.p.y-Hamlet::BASE)<.1f;
        });
        if (stair==block.thing.end()) {check("ground floor staircase exists",false,fmt("house %d",h));continue;}
        auto &t=*stair;
        player.toFoot(t.p+vec3{.5f,.05f,.25f},PI/2); mcam.yaw=PI/2; mcam.pitch=0; printf("foot of the stairs: ground %.2f %.2f %.2f\n",W.ground(t.p.x+.5f,t.p.z-.2f,Hamlet::BASE+.4f).y-Hamlet::BASE,W.ground(t.p.x+.5f,t.p.z+.3f,Hamlet::BASE+.4f).y-Hamlet::BASE,W.ground(t.p.x+.5f,t.p.z+.8f,Hamlet::BASE+.9f).y-Hamlet::BASE); hold_(K_UP,true); step(170); hold_(K_UP,false); step(20);
        check("he can walk up the stairs", hero.p.y>Hamlet::BASE+2.6f, fmt("house %d, %.2f of %.2f, moved %.2f %.2f",h,hero.p.y-Hamlet::BASE,Hamlet::ST*Hamlet::V,hero.p.x-t.p.x,hero.p.z-t.p.z));
      }
      look("stairs", {-13.2f,.16f,-11.5f}, {-10.5f,1.3f,-13.5f});
      for (auto &t:block.thing) if (t.on && (t.mesh==BlockTown::LUMBER || t.mesh==BlockTown::TARP)) {  // from the side that lies open
        const float s=t.p.z<Hamlet::origin(Hamlet::HOUSE[t.mesh==BlockTown::LUMBER?1:5]).z?-1.f:1.f;
        const vec3 from=t.p+vec3{3.6f,0,s*4.2f}; player.toFoot({from.x,W.ground(from.x,from.z,2).y,from.z},0); const vec3 d=t.p+vec3{t.mesh==BlockTown::LUMBER?-1.4f:0.f,t.mesh==BlockTown::LUMBER?1.1f:.1f,0}-(hero.p+vec3{0,1.6f,0}); mcam.yaw=atan2f(d.z,d.x); mcam.pitch=-atan2f(d.y,len(flat(d))); quick=false; step(10); png(dir+(t.mesh==BlockTown::TARP?"/tarp.png":"/lumber.png")); quick=true;
      }
      look("new0", {-41.5f,0,-1.5f}, {-44.6f,.4f,-5.5f}); look("new1", {40.5f,0,-2.6f}, {37.9f,.5f,-6.1f}); look("new2", {-23.4f,0,2.6f}, {-26.2f,.6f,5}); look("new3", {-22.2f,0,-24.6f}, {-26.6f,.5f,-21.4f}); look("new4", {-24.6f,0,-1.4f}, {-28.2f,.9f,-5.4f}); look("new5", {-31.8f,0,-3.2f}, {-34.6f,.5f,-6.6f});
      look("fence", {-9.5f,0,2.5f}, {-3.5f,.9f,8}); look("garden", {-3.4f,0,8.2f}, {-1.f,.6f,12}); look("pallets", {-22.5f,0,8.6f}, {-25.6f,.5f,12}); look("aerial", {-27,0,-3.5f}, {-33,3.2f,8}); look("hose", {1.2f,0,8.9f}, {3.3f,.5f,9.6f});
      { auto up=[&]{ int n=0; for (auto &t:block.thing) n+=t.on && t.mesh==BlockTown::PICKET; return n; }; const int was=up(), i=cars.spawn(VK_SEDAN,o+vec3{-57.4f,.1f,-.5f},-PI/2,VM_SIM); Vehicle &c=cars.v[i]; c.driver=DR_CIVIL; c.v=c.fwd()*12.f; float far_=0;
        quick=false; for (int k=0;k<60;k++) { step(1); if (k==32) { look("through", {-52,0,-2}, {-57.4f,.9f,-8}); } far_=std::max(far_,o.z-c.p.z); } quick=true;
        check("a car goes through the fence", was==9 && up()<9 && up()>5 && far_>8.5f, fmt("%d of %d stand, %.1f m on",up(),was,far_)); cars.remove(i); }
      player.detonate(o+vec3{-15,1.6f,-6.4f},1); quick=false; step(5); quick=true; look("hit0", {-15,0,5}, {-15,2.6f,-7}); step(50); look("hit1", {-15,0,5}, {-15,2.6f,-7}); step(300); look("hit2", {-15,0,5}, {-15,2.6f,-7}); look("hit3", {-9,0,-2}, {-15,1.8f,-9});
      const int a=gone(2);
      player.detonate(o+vec3{8,2.2f,6.6f},1); step(300); look("other", {13,0,-3}, {8,2.4f,8}); const int b=gone(5);
      for (int k=0;k<5;k++) player.detonate(o+vec3{-47+k*1.6f,1.2f,-6.5f},1), step(30);
      player.detonate(o+vec3{9.4f,8.6f,9},1); step(200); look("roofhit", {9,0,-3}, {9,6,8}); look("rafters", {3,0,-4}, {8,7,9});
      { auto tank=[&]{ for (auto &t:block.thing) if (t.mesh==BlockTown::GAS && t.on) return true; return false; };
        check("the propane tank stands", tank() && block.gasSol>=0, fmt("box %d",block.gasSol)); player.toFoot(o+vec3{4,.02f,31},0);
        const vec3 e=o+vec3{4,1.6f,31}, g=norm(o+vec3{9.4f,1.4f,17.6f}-e); int at=-1; const float l=W.ray(e,g,40,false,&at); if (at>=0) block.shot(at,e+g*l,g,.3f);
        check("a round makes a hole in it", block.leak>0, fmt("solid %d after %.1f m",at,l)); quick=false; step(70); mcam.yaw=atan2f(g.z,g.x); mcam.pitch=0; hero.hp=1; step(2); png(dir+"/gas0.png"); const bool yet=tank(); step(100); png(dir+"/gas1.png"); quick=true; step(200); png(dir+"/gas2.png");
        { int up=0; for (auto &t:block.thing) up+=t.on && t.mesh==BlockTown::PORCH; check("and takes the verandah along", up==1, fmt("%d of 2 stand",up)); }
        check("it burns first, then goes up", yet && !tank(), fmt("%.1f s",block.leak)); hero.hp=1; }
      step(400); look("ruin", {-46,0,4}, {-47,2.5f,-9}); const int c=gone(0);
      check("a rocket takes a hole, not the house", a>8 && a<(int)block.home[2].p.size()*2/3 && b>8, fmt("%d, %d, five rockets %d of %d",a,b,c,(int)block.home[0].p.size()));
      int lie=0, air=0; for (auto &q:block.bit) if (q.on) (q.still?lie:air)++;
      check("what has come down lies still", air<40 && lie>50, fmt("%d lie, %d move",lie,air));
      return bad ? 2 : 0;
    }
    if (only=="bounce") {  // light thrown back: a sunny room, the foot of a sunny wall, somebody on a bright pavement, a shop at night
      quick=true; block.start(); gDash.big.clear(); gDash.bigT=0; step(60); hero.weapon=WP_FISTS; const vec3 o{Hamlet::CX,NJ_Y,Hamlet::CZ}; for (auto &n:life.npc) n.on=false; int i=0;
      auto look=[&](vec3 p, vec3 to) { const vec3 e=to-(p+vec3{0,1.6f,0}); hero.hp=1; player.toFoot(p,0); mcam.yaw=atan2f(e.z,e.x); mcam.pitch=-atan2f(e.y,hypotf(e.x,e.z)); quick=false; step(14); png(dir+fmt("/bounce%d.png",i++)); quick=true; };
      for (float h : {9.5f, 16.5f, 21.5f}) { gEnv.hour=h; step(40);
        for (int n : {0,3}) { const auto &q=Hamlet::HOUSE[n]; const vec3 c=Hamlet::origin(q)+vec3{q.nx*Hamlet::U*.5f,.16f,q.nz*Hamlet::U*.5f}; look(c+vec3{1.6f,0,1.2f}, c+vec3{-3,.6f,3}); look(c+vec3{-1.5f,0,-1.6f}, c+vec3{3,.5f,-3}); }
        look(o+vec3{-19,.02f,3.5f}, o+vec3{-13,.6f,-7}); look(o+vec3{4,.02f,-3}, o+vec3{14,.8f,7}); }
      return 0;
    }
    if (only=="yards") {  // the newest things on the small map
      quick=true; block.start(); gDash.big.clear(); gDash.bigT=0; step(60); for (auto &n:life.npc) n.on=false; int i=0;
      for (const auto &t:block.thing) if (t.mesh>=BlockTown::STUMP && t.on && i<8) { const float w=.7f+i*.5f+(t.mesh==BlockTown::FIREWOOD?PI:0); const vec3 p=t.p+vec3{cosf(w),0,sinf(w)}*2.6f, e=t.p-p; hero.hp=1; hero.weapon=WP_FISTS; player.toFoot({p.x,NJ_Y+.2f,p.z},0); mcam.yaw=atan2f(e.z,e.x); mcam.pitch=.42f; quick=false; step(8); png(dir+fmt("/yard%d.png",i++)); quick=true; }
      check("the new things stand on the small map", i>=6, fmt("%d",i)); return 0;
    }
    if (only=="air") {  // sunlight in the air: a room with windows, the street with a low sun, and the dust of a wall that comes down
      quick=true; block.start(); gDash.big.clear(); gDash.bigT=0; step(60); hero.weapon=WP_FISTS; for (auto &n:life.npc) n.on=false;
      const vec3 o{Hamlet::CX,NJ_Y,Hamlet::CZ};
      auto look=[&](const char *n, vec3 rel, vec3 to) { const vec3 p=o+vec3{rel.x,rel.y+.02f,rel.z}, e=o+to-(p+vec3{0,1.6f,0}); player.toFoot(p,0); hero.hp=1; mcam.yaw=atan2f(e.z,e.x); mcam.pitch=atan2f(e.y,hypotf(e.x,e.z)); quick=false; step(12); png(dir+"/"+n+".png"); quick=true; };
      const float was=gEnv.hour;
      look("day", {-60,0,2.5f}, {10,3,-2}); gEnv.hour=17.4f; step(30); look("low", {-60,0,2.5f}, {10,3,-2}); look("against", {8,0,2}, {-60,4,-3}); look("room", {-18.6f,.16f,-9.5f}, {-14,1.2f,-13});
      gEnv.hour=was; player.toFoot(o+vec3{-15,.02f,26},0); step(30); for (int k=0;k<3;k++) player.detonate(o+vec3{-19+k*3.f,1.2f,-6.5f},1), step(20), hero.hp=1;
      look("dust0", {-13,0,3.5f}, {-15,2.4f,-7}); step(90); look("dust1", {-13,0,3.5f}, {-15,2.4f,-7}); step(300); look("dust2", {-13,0,3.5f}, {-15,2.4f,-7}); step(900); look("dust3", {-13,0,3.5f}, {-15,2.4f,-7});
      check("the dust settles in the end", R.dust.empty() || R.dust[0].thick.x<.1f, fmt("%d clouds",(int)R.dust.size()));
      return 0;
    }
    if (only=="rubble") {  // what is left of a house after five rockets, and what the rubble does afterwards.
      quick=true; block.start(); gDash.big.clear(); gDash.bigT=0; step(60); hero.weapon=WP_FISTS; for (auto &n:life.npc) n.on=false;
      const vec3 o{Hamlet::CX,NJ_Y,Hamlet::CZ};
      auto look=[&](const char *n, vec3 rel, vec3 to) { const vec3 p=o+vec3{rel.x,.02f,rel.z}, e=o+to-(p+vec3{0,1.6f,0}); player.toFoot(p,0); hero.hp=1; mcam.yaw=atan2f(e.z,e.x); mcam.pitch=atan2f(e.y,hypotf(e.x,e.z)); quick=false; step(3); png(dir+"/"+n+".png"); quick=true; };
      for (int k=0;k<5;k++) player.detonate(o+vec3{-19+k*2.f,1.2f,-6.5f},1), step(k==4?25:30);
      look("fall", {-15,0,5}, {-15,2.f,-7}); double most=0, sum=0; int n=0;
      for (int k=0;k<500;k++) { const auto a=std::chrono::steady_clock::now(); block.move(DT); const double ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-a).count(); most=std::max(most,ms), sum+=ms, n++; hero.hp=1; step(1); }
      look("heap", {-15,0,3}, {-15,.8f,-6}); look("near", {-17.5f,0,-2.6f}, {-15,.2f,-6}); look("side", {-22,0,-3.5f}, {-15,.5f,-6});
      int lie=0, air=0, into=0; for (auto &q:block.bit) if (q.on) { (q.still?lie:air)++; if (q.m>5 && q.c.y<NJ_Y-.02f) into++; }
      check("what has come down lies still", air<40 && lie>50, fmt("%d lie, %d move",lie,air)); check("nothing sinks into the ground", into==0, fmt("%d",into));
      fprintf(stderr,"rubble: %.2f ms on average, %.2f at most\n",sum/n,most);
      return bad ? 2 : 0;
    }
    if (only=="ram") {  // facades of the small map, and a car that drives into a house, slowly and fast
      quick=true; block.start(); gDash.big.clear(); gDash.bigT=0; step(60); hero.weapon=WP_FISTS; for (auto &n:life.npc) n.on=false;
      auto look=[&](const char *n, vec3 rel, vec3 to) { const vec3 p{Hamlet::CX+rel.x,NJ_Y+.02f,Hamlet::CZ+rel.z}, e=vec3{Hamlet::CX+to.x,NJ_Y+to.y,Hamlet::CZ+to.z}-(p+vec3{0,1.6f,0}); player.toFoot(p,0); hero.hp=1; mcam.yaw=atan2f(e.z,e.x); mcam.pitch=-atan2f(e.y,len(flat(e))); quick=false; step(8); png(dir+fmt("/%s.png",n)); quick=true; };
      look("shop",{-31,0,3.4f},{-31,3.4f,-7}); look("close",{-27,0,-4.4f},{-33.5f,2.3f,-7}); look("low",{-34,0,-3},{-34,2,7}); look("home",{-15,0,1.5f},{-15,2.6f,-7}); look("side",{32,0,3},{30,2.4f,-7}); look("back",{-12,0,-25},{-15,2.4f,-16});
      int hung=0; for (auto &t:block.thing) hung+=t.on && t.home>=0; check("the walls carry something", hung>60, fmt("%d",hung));
      auto gone=[&](int h) { int n=0; for (auto &q:block.home[h].p) n+=q.gone; return n; };
      int car=-1; for (auto &c:cars.v) if (c.on && c.s().cls==VC_CAR && Hamlet::inside(c.p.x,c.p.z)) { car=c.id; break; }
      for (float v : {3.f,19.f}) { auto &c=cars.v[car]; const int h=v<9?0:2, was=gone(h); const float x=Hamlet::CX+Hamlet::HOUSE[h].x+7.2f, z0=Hamlet::CZ-Hamlet::WALK+c.s().half.x+1.2f;
        for (auto &o:cars.v) if (o.id!=car && o.on && fabsf(o.p.x-x)<6 && fabsf(o.p.z-z0)<8) o.on=false;
        c.p={x,NJ_Y+.45f,z0}; c.q=qaxis({0,1,0},PI/2); c.v={0,0,-v}; c.w={0,0,0}; c.mode=VM_SIM; c.lane=-1; c.driver=DR_NONE; c.in=VehCtl();
        if (c.fwd().z>0) c.q=qaxis({0,1,0},-PI/2);
        player.toFoot({x+6,NJ_Y+.02f,z0+4},0); const vec3 e=vec3{x,NJ_Y+1.2f,z0-3}-(hero.p+vec3{0,1.6f,0}); mcam.yaw=atan2f(e.z,e.x); mcam.pitch=-atan2f(e.y,len(flat(e)));
        for (int k=0;k<3;k++) { quick=false; step(k?8:12); if (v>9) png(dir+fmt("/ram%d.png",k)); quick=true; step(k?120:14); }
        const int n=gone(h)-was; if (v<9) check("a nudge leaves the wall standing", n==0, fmt("%d",n)); else check("a fast car breaks through the wall", n>5 && n<(int)block.home[h].p.size()/2, fmt("%d of %d, nose %.1f m past the wall",n,(int)block.home[h].p.size(),z0-c.p.z-1.2f)); }
      return 0;
    }
    if (only=="shops") {  // the three shops from their doors
      quick=true; block.start(); gDash.big.clear(); gDash.bigT=0; step(60); for (auto &n:life.npc) n.on=false; int k=0;
      for (int h : {1,3,4}) for (int e=0;e<2;e++) { const Hamlet::House &H=Hamlet::HOUSE[h]; const float w=H.nx*Hamlet::U, d=H.nz*Hamlet::U; const bool b=H.z<0; const vec3 o=Hamlet::origin(H);
        const vec3 at=o+vec3{e?w-1.2f:w*.42f,.02f,b?d-1.0f:1.0f}, to=o+vec3{e?w*.2f:w*.22f,1.0f,d*.5f}; player.toFoot(at,0); step(5); const vec3 l=to-(hero.p+vec3{0,1.6f,0}); mcam.yaw=atan2f(l.z,l.x); mcam.pitch=-atan2f(l.y,len(flat(l))); quick=false; step(8); png(dir+fmt("/shop%d.png",k++)); quick=true; }
      return 0;
    }
    if (only=="nades") {  // grenades thrown by hand at one house: against the wall, through a window, at the door, at its foot
      quick=true; block.start(); gDash.big.clear(); gDash.bigT=0; step(60); for (auto &n:life.npc) n.on=false; for (auto &c:cars.v) if (c.on && Hamlet::inside(c.p.x,c.p.z)) c.on=false;
      const int h=2; const vec3 o=Hamlet::origin(Hamlet::HOUSE[h]); const float w=Hamlet::HOUSE[h].nx*Hamlet::U; vec3 mids[4]; int broke[4];
      static const struct { float x, y; const char *n; } AIM[4]={{.79f,1.75f,"window 2"},{13*.451f/(24*.451f)+.04f,1.75f,"window"},{.15f,1.2f,"door"},{.25f,.1f,"foot"}};
      for (int k=0;k<4;k++) { for (int i=0;i<Hamlet::HOUSES;i++) block.plan(i); for (auto &b:block.bit) b.on=false; block.furnish(); step(5);
        const vec3 to=o+vec3{w*AIM[k].x,AIM[k].y,Hamlet::HOUSE[h].nz*Hamlet::U}; player.toFoot({to.x,NJ_Y+.02f,Hamlet::CZ+1.5f},0); hero.hp=1; hero.nades=5; step(5);
        const vec3 e=to-(hero.p+vec3{0,1.6f,0}); mcam.yaw=atan2f(e.z,e.x); { const float far_=len(flat(e)), T=far_/15.5f; mcam.pitch=-atan2f(e.y-3.1f*T+4.9f*T*T,far_); } step(3); hold_(K_THROW,true); step(2); hold_(K_THROW,false);
        vec3 last{0,0,0}; for (int f=0;f<400;f++) { step(1); bool any=false; for (auto &n:player.nades) if (n.on) any=true, last=n.p; if (f>60 && !any) break; }
        hero.hp=1; quick=false; step(6); png(dir+fmt("/nade%da.png",k)); quick=true; step(260); hero.hp=1; const vec3 c=o+vec3{w*.5f,2.6f,Hamlet::HOUSE[h].nz*Hamlet::U}-(hero.p+vec3{0,1.6f,0}); mcam.yaw=atan2f(c.z,c.x); mcam.pitch=-atan2f(c.y,len(flat(c))); quick=false; step(8); png(dir+fmt("/nade%db.png",k)); quick=true;
        vec3 m{0,0,0}; int g=0; for (auto &q:block.home[h].p) if (q.gone) m+=block.mid(h,q)-o, g++; mids[k]=g?m/(float)g:m; broke[k]=g; const vec3 l=last-o;
        printf("%-7s went off at %.1f %.1f %.1f, %d pieces, middle %.1f %.1f %.1f\n",AIM[k].n,l.x,l.y,l.z,g,mids[k].x,mids[k].y,mids[k].z);
        if (k<2) check("a grenade goes through the pane and off inside", l.z<Hamlet::HOUSE[h].nz*Hamlet::U-.25f, fmt("%.2f",l.z)); }
      bool same=false; for (int a=0;a<4;a++) for (int b=0;b<a;b++) same|=broke[a] && broke[b] && len(mids[a]-mids[b])<.3f; same|=!broke[0]||!broke[1]||!broke[2]; check("every throw breaks something else", !same, "");
      return 0;
    }
    if (only=="leaf") {  // the leaves of the house doors: walked open, shot at, blown up
      quick=true; block.start(); gDash.big.clear(); gDash.bigT=0; step(60); hero.weapon=WP_FISTS; for (auto &n:life.npc) n.on=false;
      auto &L=block.leaf; auto turned=[&](int i){ const BlockTown::Leaf &l=L[i]; const vec3 d=qrot(l.q,{1,0,0}), al=BlockTown::along(block.home[l.home].p[l.k].part); return acosf(clampf(dot(d,al),-1.f,1.f)); };
      check("every door has its leaf", L.size()>=Hamlet::HOUSES, fmt("%d",(int)L.size()));
      int shut=-1, far_=-1; bool hung=true; for (int i=0;i<(int)L.size();i++) { hung&=rubbleHung(L[i].slot()); if (!L[i].gate && turned(i)<.2f && block.home[L[i].home].p[L[i].k].part==Hamlet::HOUSE[L[i].home].front) (shut<0?shut:far_)=i; }
      check("they all hang", hung, "");
      if (shut<0 || far_<0) { check("two front doors are shut", false, ""); return 0; }
      auto stand=[&](int i, float d, float side) { const BlockTown::Leaf &l=L[i]; const vec3 m=block.mid(l.home,block.home[l.home].p[l.k]), o=BlockTown::outward(block.home[l.home].p[l.k].part), a=BlockTown::along(block.home[l.home].p[l.k].part), p=m+o*d+a*side; player.toFoot({p.x,W.ground(p.x,p.z,m.y).y,p.z},0); hero.hp=1; const vec3 e=m-(hero.p+vec3{0,1.62f,0}); mcam.yaw=atan2f(e.z,e.x); mcam.pitch=-atan2f(e.y,len(flat(e))); };
      auto pic=[&](const char *n) { quick=false; step(6); png(dir+fmt("/%s.png",n)); quick=true; };
      stand(shut,2.4f,.5f); step(3); pic("door0"); stand(shut,1.2f,0); step(3); const float was=turned(shut); hold_(K_UP,true); float most=0; for (int f=0;f<90;f++) { step(1); most=std::max(most,turned(shut)); if (f==32) pic("door1"); } hold_(K_UP,false); step(5); printf("widest %.2f\n",most);
      check("he walks it open", turned(shut)>was+.6f, fmt("%.2f to %.2f",was,turned(shut))); check("and it stays on its hinge", rubbleHung(L[shut].slot()), "");
      stand(far_,3.f,.7f); step(20); const float w1=turned(far_); { const vec3 o=hero.p+vec3{0,1.5f,0}; vec3 e=norm(L[far_].c+qrot(L[far_].q,{.25f,.3f,0})-o); for (int k=0;k<3;k++) { const float t=player.bullet(o,e,60,.35f,DR_PLAYER,-1); (void)t; step(1); } step(20); }
      check("rounds push it and leave holes", turned(far_)>w1+.03f && L[far_].hole.size()==3, fmt("%.2f to %.2f, %d holes",w1,turned(far_),(int)L[far_].hole.size())); pic("door2");
      { const vec3 o=hero.p+vec3{0,1.5f,0}; for (int k=0;k<4;k++) { const vec3 e=norm(L[far_].c+qrot(L[far_].q,{.1f,.1f*k-.3f,0})-o); player.bullet(o,e,60,.35f,DR_PLAYER,-1), step(2); } step(30); }
      check("seven rifle rounds splinter it", L[far_].torn, fmt("%.2f left",L[far_].hp)); pic("door3");
      const vec3 at=L[shut].c+BlockTown::outward(block.home[L[shut].home].p[L[shut].k].part)*1.4f; stand(shut,7.f,1.f); step(3); block.blast(at,1); step(12); pic("door4"); check("a blast takes the door off", !L[shut].on || !rubbleHung(L[shut].slot()), ""); check("the others stay", rubbleHung(L[far_].slot()), ""); step(120); pic("door5");
      return 0;
    }
    if (only=="pocks") {  // bullet holes: every kind side by side on one wall, then real shots
      quick=true; block.start(); gDash.big.clear(); gDash.bigT=0; step(60); hero.weapon=WP_FISTS; for (auto &n:life.npc) n.on=false;
      const vec3 o{Hamlet::CX-14,NJ_Y+1.5f,Hamlet::CZ-3}; int sol=-1; const float t=W.ray(o,{0,0,-1},12,false,&sol); const vec3 wall=o+vec3{0,0,-t};
      check("a wall stands there", t<11.9f, fmt("%.2f",t)); player.toFoot({wall.x,NJ_Y+.02f,wall.z+.9f},0); step(20);
      const int SF[]={SF_CONCRETE,SF_BRICK,SF_METAL,SF_WOOD,SF_ASPHALT}; for (int k=0;k<15;k++) pocks.add(wall+vec3{(k%5-2)*.14f,(k/5-1)*.13f,.004f},{0,0,1},SF[k%5]);
      auto pic=[&](const char *n, vec3 to) { const vec3 e=to-(hero.p+vec3{0,1.6f,0}); mcam.yaw=atan2f(e.z,e.x); mcam.pitch=-atan2f(e.y,len(flat(e))); quick=false; step(6); png(dir+fmt("/%s.png",n)); quick=true; };
      pic("pocks0",wall); player.toFoot({wall.x+1.6f,NJ_Y+.02f,wall.z+4.5f},0); const long was=pocks.made; const vec3 eye=hero.p+vec3{0,1.6f,0};
      for (int k=0;k<12;k++) player.bullet(eye,norm(wall+vec3{.9f+(k%4)*.2f,(k/4)*.22f-.2f,0}-eye),60,.35f,DR_PLAYER,-1),step(2);
      check("every shot leaves its mark", pocks.made-was>=10, fmt("%d",(int)(pocks.made-was))); step(120); pic("pocks1",wall+vec3{1.1f,0,0});
      { gBlock=false; player.toFoot({0,0,0},0); step(60); const vec3 e0=hero.p+vec3{0,1.5f,0}; vec3 best{1,0,0}; float d0=1e9f; for (int k=0;k<32;k++) { const vec3 d{cosf(k*PI/16),0,sinf(k*PI/16)}; int s_=-1; const float l=W.ray(e0,d,60,false,&s_); if (s_>=0 && W.sol[s_].surf==SF_BRICK && l<d0) d0=l,best=d; }
        const vec3 at=e0+best*d0; player.toFoot({at.x-best.x*2.4f,hero.p.y,at.z-best.z*2.4f},0); step(10); const vec3 e1=hero.p+vec3{0,1.6f,0}; for (int k=0;k<9;k++) player.bullet(e1,norm(at+vec3{0,(k/3-1)*.25f,0}+vec3{-best.z,0,best.x}*((k%3-1)*.3f)-e1),60,.35f,DR_PLAYER,-1),step(2); step(120); pic("pocks2",at); }
      pocks.add({wall.x,NJ_Y+30,wall.z},{0,0,1},SF_BRICK); const int up=(int)((pocks.made-1)%Pocks::MOST); quick=false; step(Pocks::MOST+5); check("a hole whose wall is gone goes too", pocks.ring[up].kind<0, "");
      return 0;
    }
    if (only=="stump") {  // what stays in the pavement of what is knocked down, and the iron gates
      quick=true; block.start(); gDash.big.clear(); gDash.bigT=0; step(60); hero.weapon=WP_FISTS; for (auto &n:life.npc) n.on=false;
      auto pic=[&](const char *n, vec3 to) { const vec3 e=to-(hero.p+vec3{0,1.6f,0}); mcam.yaw=atan2f(e.z,e.x); mcam.pitch=-atan2f(e.y,len(flat(e))); quick=false; step(6); png(dir+fmt("/%s.png",n)); quick=true; };
      auto &L=block.leaf; int g=-1; for (int i=0;i<(int)L.size();i++) if (L[i].gate) { g=i; break; }
      check("a gate hangs in the fence", g>=0 && rubbleHung(L[std::max(g,0)].slot()), ""); if (g<0) return 0;
      const vec3 c=L[g].c; player.toFoot({c.x-.2f,NJ_Y+.02f,c.z-2.2f},0); step(20); pic("gate0",c);
      const quat was=L[g].q; const vec3 push{0,0,40}; rubbleTap(L[g].slot(),&L[g].c.x,&push.x); step(25); pic("gate1",c);
      const float turn=2*acosf(std::min(1.f,fabsf(was.x*L[g].q.x+was.y*L[g].q.y+was.z*L[g].q.z+was.w*L[g].q.w))); check("pushed, it swings and stays on its hinge", turn>.2f && rubbleHung(L[g].slot()), fmt("%.2f",turn));
      block.blast(c+vec3{0,0,.8f},1); step(60); check("a blast tears it off", !rubbleHung(L[g].slot()), ""); pic("gate2",L[g].c);
      gWar=gBlock=false; int k=0;
      for (int kind : {PR_LAMP,PR_HYDRANT,PR_SIGNPOST,PR_METER,PR_MAILBOX}) {
        player.toFoot({0,0,0},0); step(60); int at=-1; float best=1e9f;
        for (int i=0;i<(int)W.props.size();i++) if (W.props[i].kind==kind && !W.props[i].broken && len(W.props[i].p-hero.p)<best) best=len(W.props[i].p-hero.p), at=i;
        check("there is one to knock down", at>=0, fmt("%d",kind)); if (at<0) continue;
        const vec3 p=W.props[at].p; player.toFoot(p+vec3{1.5f,.02f,.9f},0); step(60); topple(at,p+vec3{0,.5f,0},{1,0,0},9,{-9,0,0},-1); step(150); pic(fmt("stump%d",k++).c_str(),p);
        check("it is down and leaves something", W.props[at].broken && W.propStump[kind].n>0, fmt("%d",kind));
      }
      return 0;
    }
    if (only=="lot") {  // the ten cars of the small map
      quick=true; block.start(); gDash.big.clear(); gDash.bigT=0; hero.weapon=WP_FISTS; step(60); for (auto &n:life.npc) n.on=false; int k=0;
      for (auto &c:cars.v) if (c.on && Hamlet::inside(c.p.x,c.p.z) && k<BlockTown::LOT) {
        const vec3 road{0,0,c.p.z>Hamlet::CZ?-1.f:1.f}; const float far_=c.s().half.x/2.4f; const vec3 p=c.p+c.fwd()*(3.4f*far_)+c.right()*((dot(c.right(),road)<-.5f?-3.6f:3.6f)*far_); player.toFoot({p.x,NJ_Y+.03f,p.z},0);
        const vec3 e=c.p+vec3{0,.6f,0}-(hero.p+vec3{0,1.6f,0}); mcam.yaw=atan2f(e.z,e.x); mcam.pitch=-atan2f(e.y,len(flat(e))); quick=false; step(6); png(dir+fmt("/lot%d.png",k++)); quick=true; }
      check("ten cars stand there", k==BlockTown::LOT, fmt("%d",k));
      return 0;
    }
    if (only=="arms") {  // every weapon as he sees it on the small map: carried, aimed, fired
      quick=true; block.start(); gDash.big.clear(); gDash.bigT=0; step(60); for (auto &n:life.npc) n.on=false;
      for (int w=0;w<WP_N;w++) hero.has[w]=true, hero.ammo[w]=60;
      player.toFoot({Hamlet::CX-8,NJ_Y+.02f,Hamlet::CZ+1},0); mcam.yaw=PI; mcam.pitch=0;
      for (int w : {WP_PISTOL,WP_SMG,WP_RIFLE,WP_SHOTGUN,WP_MG,WP_RPG,WP_BAT,WP_FISTS}) {
        hero.weapon=w; fps.mag[w]=std::max(1,fps.mag[w]); quick=true; step(80); quick=false; step(16); png(dir+fmt("/arm%da.png",w));
        if (w==WP_BAT || w==WP_FISTS) continue;
        hold_(K_AIM,true); quick=true; step(50); quick=false; step(16); png(dir+fmt("/arm%db.png",w)); hold_(K_AIM,false); quick=true; step(30);
      }
      return 0;
    }
    if (only=="poses") {  // gunmen as in the Bodycam pictures: at ease, on aim, down behind cover, from the front and from the side
      quick=true; block.start(); gDash.big.clear(); gDash.bigT=0; hero.weapon=WP_FISTS; step(60); for (auto &n:life.npc) n.on=false; for (auto &c:cars.v) if (c.on && Hamlet::inside(c.p.x,c.p.z)) c.on=false;
      const vec3 at{Hamlet::CX-22,NJ_Y+.02f,Hamlet::CZ+1}; int k=0;
      for (auto &m:std::vector<std::array<int,2>>{{AR_COP,WP_PISTOL},{AR_SWAT,WP_SMG},{AR_SWAT,WP_RIFLE}}) for (float duck:{-1.f,0.f,1.f}) {
        for (auto &q:police.a) q.on=false; const int i=police.person(m[0],at,PI,m[1]); if (i<0) return 2; Actor &n=police.a[i];
        for (int f=0;f<2;f++) { const vec3 e=f?vec3{0,0,2.6f}:vec3{-2.6f,0,.5f}; player.toFoot(at+e,0); mcam.yaw=atan2f(-e.z,-e.x); mcam.pitch=.30f; quick=false;
          for (int q=0;q<30;q++) { hero.hp=1; hero.heat=0; n.on=true; n.p=at; n.v={0,0,0}; n.sp=0; n.yaw=PI; n.footing.update(PI,1,0); n.pitch=0; n.aim=duck<0?0.f:1.f; n.crouch=std::max(0.f,duck); n.job=Actor::POST; n.fire=9; n.sees=false; step(1); }
          png(dir+fmt("/pose%d%c.png",k,f?'b':'a')); quick=true; }
        k++; }
      return 0;
    }
    if (only=="folk") {  // the ten who live on the small map
      quick=true; block.start(); gDash.big.clear(); gDash.bigT=0; hero.weapon=WP_FISTS; step(900);
      bool met[TOWNSFOLK]={}; int two=0, some=0; for (auto &n:life.npc) if (n.on) { some++; if (n.town>=0) two+=met[n.town], met[n.town]=true; }
      check("ten people, no one twice", some>=8 && !two, fmt("%d there, %d twice",some,two));
      for (auto &n:life.npc) n.on=false;
      for (int k=0;k<TOWNSFOLK;k++) {
        auto &n=life.npc[0]; const vec3 at{Hamlet::CX-22,NJ_Y+.02f,Hamlet::CZ+1};
        for (int f=0;f<3;f++) {  // forty frames each: the picture has to settle, or the road shines through him
          player.toFoot(at-vec3{f==1?.75f:f?1.5f:2.5f,0,0},0); hero.hp=1;
          n=Life::Npc(); n.on=true; n.id=500+k; n.hp=1; n.rag=-1; n.town=k; n.link=life.net.find(at,60); n.look=townLook(k); n.lk=gWardrobe.put(n.look); n.p=at; n.gy=at.y; n.yaw=f==2?.5f:PI; n.mode=Life::M_STAND; n.a=1; n.t=60;
          mcam.yaw=0; mcam.pitch=f==1?.08f:.24f; quick=false; for (int q=0;q<40;q++) n.a=1, n.t=60, n.mode=Life::M_STAND, n.p=at, n.v={0,0,0}, n.yaw=f==2?.5f:PI, hero.hp=1, step(1); png(dir+fmt("/folk%d%c.png",k,"abc"[f])); quick=true;
        }
      }
      return 0;
    }
    if (only=="wreck") {  // a car goes off on the small map, and what stands in the rooms
      quick=true; block.start(); gDash.big.clear(); gDash.bigT=0; step(60); hero.weapon=WP_FISTS; for (auto &n:life.npc) n.on=false;
      int k=0; for (int t : {BlockTown::TELLY, BlockTown::TILL, BlockTown::BIKE, BlockTown::BED, BlockTown::FRIDGE, BlockTown::BASIN, BlockTown::STACK, BlockTown::GRILL, BlockTown::LINE, BlockTown::VEG, BlockTown::WORKS, BlockTown::RUG}) for (auto &g:block.thing) if (g.mesh==t && g.on) {
        const vec3 p=g.p+yawDir(g.yaw+.5f)*(t>=BlockTown::GRILL?4.f:2.3f); player.toFoot(p+vec3{0,.03f,0},0); const vec3 e=g.p+vec3{0,.6f,0}-(p+vec3{0,1.6f,0}); mcam.yaw=atan2f(e.z,e.x); mcam.pitch=-atan2f(e.y,len(flat(e))); quick=false; step(6); png(dir+fmt("/good%d.png",k++)); quick=true; break; }
      int best=-1; for (auto &c:cars.v) if (c.on && Hamlet::inside(c.p.x,c.p.z) && c.s().cls==VC_CAR && (best<0 || len(c.p-hero.p)<len(cars.v[best].p-hero.p))) best=c.id;
      auto &c=cars.v[best]; const vec3 at=c.p, p{at.x-8,NJ_Y+.03f,Hamlet::CZ}; player.toFoot(p,0); const vec3 e=at+vec3{0,.6f,0}-(p+vec3{0,1.6f,0}); mcam.yaw=atan2f(e.z,e.x); mcam.pitch=.05f; step(3);
      cars.explode(best,DR_PLAYER); hero.hp=1; int in=0; for (auto &b:debris.b) in+=b.on && b.mesh>=DEB_GEAR && b.mesh<DEB_GEAR+GEARS;
      check("a car that blows up throws out its insides", in>=2, fmt("%d parts",in));
      for (int i=0;i<4;i++) { quick=true; step(i==0?14:i==1?26:i==2?70:300); hero.hp=1; quick=false; step(2); png(dir+fmt("/wreck%d.png",i)); }
      quick=true; for (int i=0,n=0;i<DEB_N && n<4;i++) if (auto &b=debris.b[i]; b.on && b.mesh>=DEB_GEAR && b.mesh<DEB_GEAR+GEARS) {
        const vec3 p=b.c+vec3{1.6f,0,.9f}; player.toFoot({p.x,NJ_Y+.03f,p.z},0); const vec3 e=b.c-(vec3{p.x,NJ_Y+1.6f,p.z}); mcam.yaw=atan2f(e.z,e.x); mcam.pitch=-atan2f(e.y,len(flat(e))); quick=false; step(6); png(dir+fmt("/gear%d.png",n++)); quick=true; }
      return 0;
    }
    if (only=="four") {  // a small car goes off: its four-cylinder flies and the bay is empty
      quick=true; block.start(); gDash.big.clear(); gDash.bigT=0; step(60); hero.weapon=WP_FISTS; for (auto &n:life.npc) n.on=false; for (auto &c:cars.v) if (c.on && Hamlet::inside(c.p.x,c.p.z)) c.on=false;
      const vec3 at{Hamlet::CX,NJ_Y+.6f,Hamlet::CZ}; const int id=cars.spawn(VK_COMPACT,at,.4f); player.toFoot({at.x-7,NJ_Y+.03f,at.z},0); mcam.yaw=0; mcam.pitch=.05f; step(20); cars.explode(id,DR_PLAYER);
      decltype(&debris.b[0]) e=nullptr; int v8=0; for (auto &b:debris.b) if (b.on && b.mesh==DEB_GEAR+19) e=&b; else if (b.on && b.mesh==DEB_GEAR) v8++;
      check("a small car throws out one engine, a four", e && !v8, "");
      for (int i=0;i<5 && e;i++) { quick=true; step(i?10:4); if (i==4) { step(260); const vec3 p=e->c+vec3{1.5f,0,.8f}; player.toFoot({p.x,NJ_Y+.03f,p.z},0); } hero.hp=1; const vec3 d=e->c-(hero.p+vec3{0,1.6f,0}); mcam.yaw=atan2f(d.z,d.x); mcam.pitch=-atan2f(d.y,len(flat(d))); quick=false; step(2); png(dir+fmt("/four%d.png",i)); }
      return 0;
    }
    if (only=="sheet") {  // two cars meet head-on: the lattice alone, then the skin as sheet metal over it, seen from the same places
      quick=true; block.start(); gDash.big.clear(); gDash.bigT=0; step(60); hero.weapon=WP_FISTS; for (auto &n:life.npc) n.on=false; for (auto &c:cars.v) if (c.on && Hamlet::inside(c.p.x,c.p.z)) c.on=false;
      const vec3 at{Hamlet::CX,NJ_Y+.6f,Hamlet::CZ}; player.toFoot({at.x,NJ_Y+.03f,at.z-6.f},0); step(20);
      const float speed=getenv("SPEED")?(float)atof(getenv("SPEED")):19.f; int id[2];
      for (int s=0;s<2;s++) { id[s]=cars.spawn(s?VK_SEDAN:VK_MUSCLE,{at.x+(s?7.f:-7.f),at.y,at.z+(s?.45f:0.f)},s?PI:0.f,VM_SIM); cars.v[id[s]].v={s?-speed:speed,0,0}; cars.v[id[s]].driver=DR_NONE; }
      gCrumples.off=true; step(150); hero.hp=1; for (int s:id) cars.v[s].broken&=15u<<VP_GLASS_F,cars.v[s].loose=0; for (auto &b:debris.b) b.on=false;
      for (int round=0;round<2;round++) {
        if (round) { gCrumples.off=false; quick=false; for (int i=0;i<90;i++) { step(1); usleep(5000); } quick=true; int on=0; float far_=0; for (auto &q:gCrumples.c) if (q.on && q.part<0) on++, far_=std::max(far_,q.slip); check("both skins fold",on>=2,fmt("%d",on)); check("no point of the skin runs away",far_<.45f && far_>.02f,fmt("%.2f m",far_)); }
        int k=0; for (int s=0;s<2;s++) for (float a:{.7f,-.6f}) { auto &c=cars.v[id[s]]; const vec3 f=qrot(c.q,{1,0,0}), r=qrot(c.q,{0,0,1}), t=c.p+f*1.5f+vec3{0,.1f,0}, p=c.p+f*(a>0?3.2f:4.1f)+r*(a>0?3.1f:-2.6f); player.toFoot({p.x,NJ_Y+.03f,p.z},0); const vec3 e=t-vec3{p.x,NJ_Y+1.65f,p.z}; mcam.yaw=atan2f(e.z,e.x); mcam.pitch=-atan2f(e.y,len(flat(e))); quick=false; step(6); png(dir+fmt("/sheet%d%c.png",k++,round?'b':'a')); quick=true; }
      }
      return 0;
    }
    if (only=="bike") {  // a motorcycle and a truck go off: nothing whole is left of the first, the second loses its axle and its load
      quick=true; block.start(); gDash.big.clear(); gDash.bigT=0; step(60); hero.weapon=WP_FISTS; for (auto &n:life.npc) n.on=false; for (auto &c:cars.v) if (c.on && Hamlet::inside(c.p.x,c.p.z)) c.on=false;
      const int kinds[2]={VK_SPORTBIKE,VK_TRUCK}; for (int t=0;t<2;t++) { const vec3 at{Hamlet::CX,NJ_Y+.6f,Hamlet::CZ}; const int id=cars.spawn(kinds[t],at,.4f); auto &c=cars.v[id]; player.toFoot({at.x-(t?11.f:6.f),NJ_Y+.03f,at.z},0); mcam.yaw=0; mcam.pitch=.08f; step(20);
        quick=false; step(2); png(dir+fmt("/bike%d.png",t*4)); quick=true; for (auto &b:debris.b) b.on=false; cars.explode(id,DR_PLAYER); hero.hp=1; int in=0; for (auto &b:debris.b) in+=b.on && b.mesh>=DEB_GEAR+(t?13:10) && b.mesh<DEB_GEAR+(t?15:16);
        check(t?"a truck throws out its axle and its load":"a motorcycle comes apart",in==(t?4:5),fmt("%d",in));
        for (int i=0;i<3;i++) { quick=true; step(i==0?12:i==1?40:320); hero.hp=1; quick=false; step(2); png(dir+fmt("/bike%d.png",t*4+1+i)); } quick=true;
        if (!t) check("and nothing whole is left of it",!c.on || !c.wrecked,""); c.on=false; }
      return 0;
    }
    if (only=="field") {  // what stands about on the battlefield
      quick=true; war.start(false); war.raid=1e9f; gDash.big.clear(); gDash.bigT=0; step(30);
      hero.weapon=WP_FISTS; int n=0;
      for (const auto &q:WarField::props()) {
        for (auto &k:police.a) k.on=false;
        const vec3 at=War::on(q.x,q.z), p=at+vec3{cosf(q.yaw+.6f),0,sinf(q.yaw+.6f)}*(q.kind==1||q.kind==13?13.f:q.clear+5.f), e=at-p;
        hero.hp=1; player.toFoot({p.x,terrainY(p.x,p.z),p.z},0); mcam.yaw=atan2f(e.z,e.x); mcam.pitch=q.kind==1?-.10f:.04f;
        quick=false; step(6); if (n<11||n>21) png(dir+fmt("/field%02d.png",n)); quick=true; n++;
      }
      check("at least 50 pieces stand on the field", n>=50, fmt("%d",n));
      return 0;
    }
    if (only=="tank") {  // in, about, a shot, out again
      quick=true; war.start(false); war.raid=1e9f; gDash.big.clear(); gDash.bigT=0; step(200);
      auto &k=war.tank[0];
      const vec3 q=k.p+vec3{3.5f,0,0}; player.toFoot({q.x,terrainY(q.x,q.z),q.z},-PI/2); step(4);
      press(K_ENTER); step(4);
      check("F puts him into the tank", hero.inTank, "");
      const vec3 was=k.p; const float yaw=k.yaw; mcam.yaw=-PI/2; mcam.pitch=.05f;
      hold_(K_UP,true); step(150); hold_(K_RIGHT,true); step(60); hold_(K_RIGHT,false); hold_(K_UP,false);
      check("it drives and turns", len(k.p-was)>6 && fabsf(wrapPi(k.yaw-yaw))>.2f, fmt("%.1f m, %.2f",len(k.p-was),wrapPi(k.yaw-yaw)));
      step(200); quick=false; step(6); png(dir+"/tank-drive.png");
      k.fire=0; press(K_FIRE); bool shell=false; for (auto &r_:player.rockets) shell|=r_.on;
      step(3); png(dir+"/tank-fire.png"); check("it fires", shell, "");
      hold_(K_AIM,true); step(50); png(dir+"/tank-sight.png"); hold_(K_AIM,false); quick=true;
      const float hp=hero.hp; hero.hurt(.5f); check("the armour keeps him whole", hero.hp==hp, "");
      press(K_ENTER); step(6);
      check("F lets him out beside it", !hero.inTank && hero.mode==PM_FOOT && len(hero.p-k.p)<6, "");
      for (int v=0;v<2;v++) { const auto &k=war.tank[v]; const vec3 e=yawDir(k.yaw+(v?2.5f:-.6f))*-1.f; const vec3 at=k.p-e*7.5f; player.toFoot({at.x,terrainY(at.x,at.z),at.z},0); hero.hp=1; mcam.yaw=atan2f(e.z,e.x); mcam.pitch=.03f; quick=false; step(10); png(dir+fmt("/near%d.png",v)); quick=true; }
      press(K_ENTER); step(4); player.detonate(k.p+vec3{0,2.2f,0},1); step(2); player.detonate(k.p+vec3{0,2.2f,0},1); step(6);
      check("a wrecked tank throws him out", k.wreck && !hero.inTank, fmt("%.2f",hero.hp));
      return 0;
    }
    if (only=="models" || only=="bandit") {  // the modelled cars: whole, with everything open, by night with their lamps on, and after a blast
      quick=true; gEnv.rain=gEnv.wet=0; for (auto &n : life.npc) n.on=false; player.toFoot({-31,0,1.5f},0);
      const int KINDS[3]={VK_SEDAN,VK_MUSCLE,VK_SUV}; const char *N[3]={"senator","bandit","tamarack"};
      for (int k_=0;k_<3;k_++) {
        const int k=getenv("LAST")?2-k_:k_;
        if (only=="bandit" && KINDS[k]!=VK_MUSCLE) continue;
        for (auto &c : cars.v) c.on=false; for (auto &b:debris.b) b.on=false; gEnv.hour=15;
        const auto &L=carArt.lod[KINDS[k]]; const float big=k==2?1.15f:1;
        check("the model is there", L[0].part[VP_DOOR_FR].n>3000 && L[0].part[VP_HOOD].n>0 && L[0].part[VP_TRUNK].n>0 && L[0].part[VP_BUMP_F].n>0 && L[0].part[VP_BUMP_R].n>0 && L[0].pane[VP_GLASS_F].n>0 && L[0].dpane[1].n>0 && carArt.lit[KINDS[k]][LT_BRAKE].n>0 && carArt.lit[KINDS[k]][LT_HEAD_L].n>0, N[k]);
        check("its distant versions are lighter", L[1].whole.n<L[0].whole.n/2 && carArt.far[KINDS[k]].n<L[1].whole.n, fmt("%d %d %d",(int)L[0].whole.n/3,(int)L[1].whole.n/3,(int)carArt.far[KINDS[k]].n/3));
        const bool design = only=="bandit";
        if (design) {
          check("projectors and breakable covers on both sides",L[0].part[VP_LAMP_L].n && L[0].part[VP_LAMP_R].n &&
                L[0].pane[VP_LAMP_L].n && L[0].pane[VP_LAMP_R].n && carArt.lit[VK_MUSCLE][LT_HEAD_R].n && carArt.lit[VK_MUSCLE][LT_TAIL].n, N[k]);
          const auto &rims=carArt.wheel[VK_MUSCLE][0];
          check("detailed, simplified and spinning wheels",rims[0].n>rims[1].n && rims[1].n && rims[2].n &&
                carArt.stop[VK_MUSCLE][0].n && carArt.stop[VK_MUSCLE][1].n, N[k]);
          bool clean=true;
          for (const auto &decal:carArt.livery[VK_MUSCLE]) clean &= decal.n==0;
          check(clean,"no duplicate stripes");
        }
        const vec3 P = design ? vec3{-16.5f,0,2.50f} : vec3{-16.5f,0,1.5f};
        const int id=cars.spawn(KINDS[k],P+vec3{0,.1f,0},0,VM_SIM);
        if(id<0) return 1;
        auto &c=cars.v[id];
        c.driver=DR_NONE;
        if (design) c.col=rgb(0xb31c25);
        auto shot=[&](const char *n, vec3 o, vec3 t, float fov=.75f) {
          View v;
          v.eye=c.p+qrot(c.q,o*big-vec3{0,.1f,0}), v.at=c.p+qrot(c.q,t*big-vec3{0,.1f,0}), v.fov=fov;
          quick=false;
          const bool timing = design && gMetal && getenv("BANDIT_BENCH") && !strcmp(n,"a");
          std::vector<double> samples;
          for (int q=0;q<(timing ? 120 : 8);q++) {
            game.draw(v,1.f/60,fb,w,h,1,false);
            done();
            if(timing && q>=24) samples.push_back(gfxGpuMs());
          }
          if(timing) {
            std::sort(samples.begin(),samples.end());
            fprintf(stderr,"GPU ms (%dx%d, 96 frames) median %.3f p95 %.3f\n",w,h,samples[48],samples[91]);
          }
          quick=true;
          png(dir+"/"+N[k]+"-"+n+".png");
        };
        for (int i=0;i<60;i++) game.advance(1/60.f);
        float low=9; for (int q=0;q<4;q++) { const vec3 hb=c.p+qrot(c.q,CarArt::hub(KINDS[k],q,c.susp[q])); low=std::min(low,hb.y-VEH[KINDS[k]].wheelR-W.ground(hb.x,hb.z,hb.y).y); }
        check("it stands on its wheels", fabsf(low)<.03f, fmt("%.3f m, springs %.2f %.2f",low,c.susp[0],c.susp[2])+fmt(" at %.2f",c.p.y));
        shot("a",{4.3f,1.45f,3.6f},{.2f,.6f,0}); shot("b",{-4.4f,1.7f,3.4f},{-.2f,.65f,0}); shot("c",{9,2.2f,7},{0,.6f,0},.35f);
        if (design) {
          shot("profile",{.05f,1.0f,6.1f},{0,.58f,0},.54f);
          shot("front",{4.9f,.92f,.40f},{2.1f,.54f,0},.55f);
          shot("wheel",{2.24f,.61f,2.12f},{1.4f,.35f,.86f},.69f);
          shot("nose",{3.37f,1.02f,1.41f},{2.33f,.60f,.39f},.63f);
          shot("rear",{-4.95f,.91f,-.5f},{-2.2f,.58f,0},.56f);
          shot("cover",{4.85f,1.06f,3.52f},{.36f,.56f,0},.564f);
        }
        c.loose|=1u<<VP_HOOD|1u<<VP_TRUNK|1u<<VP_DOOR_FL|1u<<VP_DOOR_FR|(k?0:1u<<VP_DOOR_RL|1u<<VP_DOOR_RR); for (int i=0;i<90;i++) game.frame(1/60.f,fb,w,h,1), done();
        shot("open0",{3.9f,2.1f,3.6f},{0,.7f,0}); shot("open1",{-4.4f,2.0f,-3.2f},{-.4f,.7f,0});
        c.loose=0; gEnv.hour=22.5f; for (int i=0;i<20;i++) game.advance(1/60.f);
        c.lights|=VL_HEAD|VL_BRAKE|VL_LEFT|VL_RIGHT; game.mix(); game.shown.veh_[id].lights|=VL_HEAD|VL_BRAKE|VL_LEFT|VL_RIGHT;
        shot("night0",{4.6f,1.2f,2.6f},{1.2f,.6f,0}); shot("night1",{-4.6f,1.3f,2.6f},{-1.2f,.7f,0});
        gEnv.hour=15; cars.explode(id,DR_PLAYER); hero.hp=1; for (int i=0;i<200;i++) game.advance(1/60.f);
        shot("burst",{4.6f,1.8f,3.6f},{0,.6f,0});
      }
      return bad ? 1 : 0;
    }
    if (only=="foreign") {  // three free cars out of their files beside three of ours, from the same places
      static GpuMesh fm[3]; const char *F[3]={"executive-sedan","muscle-coupe","boxy-off-roader"}; const std::string from=getenv("CARS")?getenv("CARS"):".";
      for (int k=0;k<3;k++) fm[k]=foreignCar(from+"/"+F[k]+".glb");
      quick=true; gEnv.hour=15; gEnv.rain=gEnv.wet=0; const vec3 P[3]={{-20,0,1.5f},{-9,0,1.5f},{2,0,1.5f}};
      for (auto &c : cars.v) c.on=false;
      const int OURS[3]={VK_SEDAN,VK_MUSCLE,VK_SUV};
      int id[3]={-1,-1,-1};
      for (int who=0;who<2;who++) {
        for (int k=0;k<3;k++) if (!who) { id[k]=cars.spawn(OURS[k],P[k]+vec3{0,.1f,0},0,VM_SIM); if (id[k]>=0) cars.v[id[k]].driver=DR_NONE; } else if (id[k]>=0) cars.v[id[k]].on=false;
        game.stage=nullptr; if (who) game.stage=[&]{ for (int k=0;k<3;k++) if (fm[k].n) R.inst(&fm[k],mTrans(P[k]+vec3{0,W.ground(P[k].x,P[k].z,1).y,0}),{1,1,1,1}); };
        for (int i=0;i<60;i++) game.advance(1/60.f);
        for (int k=0;k<3;k++) for (int s=0;s<3;s++) {
          const vec3 o[3]={{4.3f,1.45f,3.6f},{-4.4f,1.7f,3.4f},{2.6f,.95f,2.0f}}, t[3]={{.2f,.6f,0},{-.2f,.65f,0},{1.7f,.6f,.5f}};
          View v; v.eye=P[k]+o[s], v.at=P[k]+t[s], v.fov=.75f;
          for (int q=0;q<8;q++) game.draw(v,1.f/60,fb,w,h,1,false), done();
          png(dir+"/"+(who?"theirs":"ours")+std::to_string(k)+char('a'+s)+".png");
        }
      }
      game.stage=nullptr;
      return 0;
    }
    if (only=="hood") {  // what lies under a lid that is gone, on three makes
      quick=true; int k=0; gEnv.hour=14, gEnv.rain=gEnv.wet=0;
      for (int kind : {VK_MUSCLE, VK_SEDAN, VK_SUV}) {
        const vec3 at{-14.f+k*9,.1f,1.5f}; const int id=cars.spawn(kind,at,0,VM_SIM); cars.v[id].driver=DR_NONE;
        for (int i=0;i<40;i++) game.advance(1/60.f);
        cars.v[id].broken|=1u<<VP_HOOD;
        View v; v.at=cars.v[id].p+vec3{1.5f,.25f,0}; v.eye=v.at+vec3{1.6f,1.05f,-1.3f}; v.fov=.95f;
        for (int i=0;i<8;i++) game.advance(1/60.f),game.draw(v,1/60.f,fb,w,h,1),done();
        png(dir+"/hood"+std::to_string(k++)+".png");
      }
      return 0;
    }
    if (only=="menuwar") {  // into the war and out of it, and to a start place, by the buttons of the menus
      quick=true;
      auto choose=[&](int id) { auto it=front.items(); for (int i=0;i<(int)it.size();i++) if (it[i].second==id) front.sel=i; press(K_OK); step(4); };
      game.mode=Game::TITLE; front.title=true; front.go(Front::HOME); step(4);
      choose(8);
      check("WAR ZONE on the title starts the war", gWar && game.mode==Game::PLAY && hero.p.z>PIT_Z0 && hero.p.z<PIT_Z1, "");
      game.mode=Game::PAUSE; front.openPause(); step(4); choose(8);
      check("LEAVE THE WAR leads back to the city", !gWar && game.mode==Game::PLAY && hero.p.x>SHORE_W, fmt("%.0f %.0f",hero.p.x,hero.p.z));
      game.mode=Game::PAUSE; front.openPause(); step(4); choose(9);
      for (int i=0;i<3;i++) press(K_DOWN);
      press(K_OK); step(4);
      check("GO TO, AIRPORT", game.mode==Game::PLAY && onAir(hero.p.x,hero.p.z), fmt("%.0f %.0f",hero.p.x,hero.p.z));
      game.mode=Game::PAUSE; front.openPause(); step(4); choose(9); press(K_UP); press(K_OK); step(20);
      check("the map opens to choose", front.page==Front::CHART && chart.choose, "");
      press(K_OK); step(4);
      check("a click on the map starts there", game.mode==Game::PLAY && !chart.choose, "");
      return 0;
    }
    if (only=="places") {  // every start place, and marks on the map in a house, in the river and in a corner of the map
      const auto &P=Front::places_();
      auto look_=[&](const std::string &n, vec3 p, float yaw) {
        Front::travel(p,yaw); quick=true; step(50); quick=false; step(6);
        vec3 q=hero.p, z;
        const bool ok=hero.mode==PM_FOOT && !W.collide(q,.27f,.42f,1.6f,z) && hero.p.y>waterY(hero.p.x,hero.p.z) && fabsf(hero.p.y-terrainY(hero.p.x,hero.p.z))<1.f;
        check(("he stands free at: "+n).c_str(), ok, fmt("%.0f %.1f %.0f",hero.p.x,hero.p.y,hero.p.z));
        png(dir+"/"+n+".png");
      };
      for (size_t i=0;i+1<P.size();i++) look_(fmt("place%d",(int)i),P[i].p,P[i].yaw);
      look_("map-house",{60,0,-60},0); look_("map-river",{-900,0,300},0); look_("map-corner",{1980,0,1110},0);
      press(K_PAUSE); front.go(Front::PLACES); step(30); png(dir+"/places-menu.png");
      return 0;
    }
#include "quarry.h"
    if (only=="wartime") {  // milliseconds a picture takes in the middle of the battle
      quick=true; war.start(false); step(900);
      player.toFoot(War::on(WarField::CX+6,WarField::CZ+60),-PI/2); mcam.yaw=-PI/2; mcam.pitch=0; quick=false; step(30);
      std::vector<double> ms;
      for (int i=0;i<400;i++) { hero.hp=1; timeval a_,b_; gettimeofday(&a_,nullptr); step(1); gettimeofday(&b_,nullptr); ms.push_back((b_.tv_sec-a_.tv_sec)*1e3+(b_.tv_usec-a_.tv_usec)*1e-3); }
      std::sort(ms.begin(),ms.end());
      fprintf(stderr,"war: median %.2f, 95%% %.2f, worst %.2f ms\n",ms[200],ms[380],ms[399]);
      return 0;
    }
    if (only=="infantry") {  // the war of the menu: no vehicle of any kind, in the next round neither, and the classic war is still there
      quick=true; unsetenv("GRIDLOCK_WAR_CLASSIC"); check("the menu starts the infantry war", Front::infantryWar(), "");
      setenv("GRIDLOCK_WAR_CLASSIC","1",1); check("GRIDLOCK_WAR_CLASSIC=1 asks for the classic one", !Front::infantryWar(), ""); unsetenv("GRIDLOCK_WAR_CLASSIC");
      auto men=[&](int t){ int n=0; for (auto &a:police.a) n+=a.on && !a.out && a.team==t; return n; };
      auto none=[&]{ bool any=war.tank[0].on || war.tank[1].on || war.jet.on || hero.inTank; for (auto &b:war.bomb) any|=b.on; return !any; };
      auto run=[&](int n){ bool ok=true; for (int i=0;i<n;i++) { hero.hp=1; war.raid=0; step(1); ok&=none(); } return ok; };
      auto wrecks=[&]{  // squares shut where the wrecks stand
        gWays.survey(); int n=0;
        for (const auto &q:WarField::props()) if (WarField::vehicle(q.kind)) for (int x=-1;x<=1;x++) for (int z=-1;z<=1;z++) n+=gWays.shut[WarWays::cell({q.x+x,0,q.z+z})];
        return n; };
      auto dressed=[&](bool field){ bool ok=true; for (auto &a:police.a) if (a.on && a.team) ok&=a.look.wear==(field ? WR_FIELD : WR_BELT|WR_POUCH) && (a.look.hatT==7)!=field; return ok; };
      war.start(); step(20);
      check("both sides take the field", men(1)==War::SIDE && men(2)==War::SIDE, fmt("%d and %d",men(1),men(2)));
      check("in the kit of the infantry", dressed(true), "");
      check("no tank, jet or bomb though a raid is due", run(300), "");
      const int bare=wrecks();
      war.left[2]=0; const bool still=run(5); check("the round ends", war.overT>=0, "");
      bool ok=still; for (int i=0;i<1200 && war.overT>=0;i++) ok&=run(1);
      check("the next round begins", war.overT<0 && war.left[1]==War::SCORE && war.left[2]==War::SCORE, fmt("%d and %d",war.left[1],war.left[2]));
      check("and brings none either", ok && run(300), "");
      war.start(false); step(20); const int full=wrecks();
      check("the classic war keeps its old uniforms", dressed(false), "");
      check("the classic war has its tanks", !gWarInfantry && war.tank[0].on && war.tank[1].on, "");
      check("the wrecks stand in the classic war only", bare<full, fmt("%d and %d squares shut",bare,full));
      war.raid=0; for (int i=0;i<40 && !war.jet.on;i++) hero.hp=1, step(1);
      check("and its jets", war.jet.on, "");
      war.start(); check("back to infantry nothing is left of them", gWarInfantry && run(60) && wrecks()==bare, "");
      war.stop(); step(4); check("and out of the war", !gWar && men(1)+men(2)==0, "");
      return bad ? 2 : 0;
    }
    if (only=="war") {
      quick=true; war.start(false); step(20);
      const long cash=hero.cash;
      auto men=[&](int t){ int n=0; for (auto &a:police.a) n+=a.on && !a.out && a.team==t; return n; };
      check("both sides take the field", men(1)==War::SIDE && men(2)==War::SIDE, fmt("%d and %d",men(1),men(2)));
      war.raid=1e9f;
      gDash.big.clear(); gDash.bigT=0;
      const vec3 stand=War::on(WarField::CX+6,WarField::CZ+42);
      auto keep=[&](float yaw,float pitch){ player.toFoot(stand,yaw); mcam.yaw=yaw; mcam.pitch=pitch; hero.hp=1; hero.armor=1; };
      for (int i=0;i<6;i++) { keep(-PI/2,.02f); for (int j=0;j<4;j++) step(75), hero.hp=1; quick=false; step(4); png(dir+fmt("/war%d.png",i)); quick=true; }
      for (int t:{1,2}) {  // one man of each side from close by, and one who has just been hit
        for (auto &m:police.a) if (m.on && !m.out && m.team==t && m.rag<0) {
          const vec3 at=m.p+vec3{t==1?2.0f:-2.0f,0,t==1?-1.6f:1.6f}, e=m.p-at;
          player.toFoot({at.x,terrainY(at.x,at.z),at.z},0); mcam.yaw=atan2f(e.z,e.x); mcam.pitch=.12f; hero.hp=1; hero.weapon=WP_PISTOL; quick=false; step(12); png(dir+fmt("/man%d.png",t)); quick=true; break;
        }
      }
      hero.weapon=WP_SMG;
      check("men fall", war.left[1]+war.left[2]<2*War::SCORE, fmt("%d and %d left",war.left[1],war.left[2]));
      check("the fallen are replaced", men(1)>=War::SIDE-3 && men(2)>=War::SIDE-3, fmt("%d and %d",men(1),men(2)));
      check("nobody calls the police", hero.heat==0, "");
      {  // the tanks from close by, then two rockets into one
        auto &k=war.tank[0]; const vec3 s=k.p+vec3{7.5f,0,-7.f};
        player.toFoot({s.x,terrainY(s.x,s.z),s.z},0); const vec3 e=k.p-s; mcam.yaw=atan2f(e.z,e.x); mcam.pitch=.0f; hero.hp=1; quick=false; step(3); png(dir+"/tank.png"); quick=true;
        auto &o=war.tank[1];
        for (int i=0;i<2 && !o.wreck;i++) player.detonate(o.p+vec3{0,2.2f,0},1), step(3);
        check("two rockets destroy a tank", o.wreck, fmt("%.2f",o.hp));
      }
      keep(-PI/2,-.35f); hero.weapon=WP_RPG; step(30);
      war.jet=War::Jet(); war.raid=0; int tries=0;
      while (!war.jet.on && tries++<300) step(1);
      war.jet.team=2;
      bool fired=false, seen=false; float close=1e9f; const int had=war.left[2];
      for (int i=0;i<900 && war.jet.on && !war.jet.hit;i++) {  // he aims at where the jet is, not ahead of it
        const vec3 e=norm(war.jet.p-mcam.eye); mcam.yaw=atan2f(e.z,e.x); mcam.pitch=-asinf(e.y); hero.hp=1;
        const float d=len(war.jet.p-hero.p);
        if (!seen && d<120) seen=true, quick=false, step(2), png(dir+"/raid.png"), quick=true;
        if (!fired && (d<118 || (d<160 && d>close+1))) press(K_FIRE), fired=true, fprintf(stderr,"fired at %.0f m\n",d);  // it does not always pass right overhead
        close=std::min(close,d);
        step(1);
      }
      check("a rocket aimed at the plane brings it down", war.jet.hit && war.left[2]<had, fmt("fired %d, nearest %.0f m, hit %d, %d to %d",fired,close,war.jet.hit,had,war.left[2]));
      quick=false; step(20); png(dir+"/planedown.png"); quick=true;
      war.jet=War::Jet(); for (auto &b:war.bomb) b.on=false; war.raid=0; for (int i=0;i<40 && !war.jet.on;i++) step(1);
      war.jet.team=2; int bombs=0; bool any[8]={};
      for (int i=0;i<1200 && (war.jet.on || i<30);i++) {
        hero.hp=1; step(1);
        for (int b=0;b<8;b++) { if (any[b] && !war.bomb[b].on) { bombs++; if (bombs==3) { quick=false; png(dir+"/bombs.png"); quick=true; } } any[b]=war.bomb[b].on; }
      }
      check("the bombs of a raid all come down", bombs==6, fmt("%d",bombs));
      war.stop(); step(20);
      check("after the war he is back with what he had", !gWar && hero.cash==cash && men(1)+men(2)==0, "");
      return 0;
    }
    if (only=="rifle") {
      press(K_6); step(60); shot("rifle");
      hold_(K_AIM,true); step(42); shot("rifle-aim"); return 0;
    }
    if (only=="paint") {
      calm(); quick=true;
      player.toFoot({-44,.14f,stZ(46)+7},-PI/2); mcam.yaw=-PI/2; step(45);
      int found=0;
      for(auto &c:cars.v) if(c.on && (c.kind==VK_CIVIC || c.kind==VK_NSX) && fabsf(c.p.z-stZ(46)-4.85f)<.5f && c.p.x>-61 && c.p.x<-30){
        ++found;
        for(int night=0;night<2;++night){
          gEnv.hour=night?21:15;
          game.advance(1.f/60);
          View v; v.eye=c.at({4.12f,1.43f,-3.85f}); v.at=c.at({.18f,.71f,0}); v.fov=.60f;
          v.focus=len(v.eye-v.at); v.dof=.30f;
          auto draw=[&](){game.draw(v,1.f/60,fb,w,h,1,false); done();};
          std::string name=dir+(c.kind==VK_CIVIC?"/civic":"/nsx")+(night?"Night":"Day");
          R.cityProbe.enabled=false;
          draw(); draw(); png(name+"Off.png");
          R.cityProbe.enabled=true;
          int count=R.cityProbe.updates;
          for(int i=0;i<16;++i){
            draw();
            if(i==4) check(R.cityProbe.weight==0,"no incomplete city texture");
          }
          fprintf(stderr,"faces %d at %.2f %.2f %.2f, target %.2f %.2f\n",R.cityProbe.updates-count,R.cityProbe.at.x,R.cityProbe.at.y,R.cityProbe.at.z,c.p.x,c.p.z);
          check(R.cityProbe.weight>.99f && len(R.cityProbe.at-c.p)<2.5f,"probe follows the visible car");
          check(R.cityProbe.updates-count==6,"stationary shot reuses all six faces");
          png(name+"On.png");
          R.lite=true; draw();
          check(R.cityProbe.weight==0 && R.cityProbe.age==0,"lite drops probe and uses sky");
          R.lite=false;
        }
      }
      check(found==2,"two paint finishes");
      return bad?2:0;
    }
    if (only=="meet") {
      calm();
      quick=true;
      player.toFoot({-44,.14f,stZ(46)+7},-PI/2);
      mcam.yaw=-PI/2;
      step(45);
      auto snap = [&](std::string name,vec3 e,vec3 a,float angle) {
        View v=game.advance(1.f/60);
        if(angle>0) {
          v=View(); v.eye=e; v.at=a; v.fov=angle; v.focus=len(e-a); v.dof=.30f;
        }
        game.draw(v,1.f/60,fb,w,h,1,angle==0);
        done();
        png(dir+"/"+name+".png");
      };
      int civic=-1, types=0;
      for(auto &c : cars.v) if(c.on && honda(c.kind) && fabsf(c.p.z-stZ(46)-4.85f)<.5f && c.p.x>-61 && c.p.x<-30) {
        fprintf(stderr,"%s  %.2f %.2f %.2f locked=%d\n",c.s().name,c.p.x,c.p.y,c.p.z,c.locked);
        types|=1<<(c.kind-VK_CIVIC);
        if(c.kind==VK_CIVIC) civic=c.id;
        const std::string id=std::to_string(c.kind-VK_CIVIC);
        snap("meet"+id,c.at({4.12f,1.43f,-3.85f}),c.at({.18f,.71f,0}),.60f);
        snap("tail"+id,c.at({-4.f,1.27f,-3.67f}),c.at({-.12f,.69f,0}),.62f);
      }
      snap("row",{-24,2.1f,stZ(46)-3.4f},{-43,.57f,stZ(46)+5.42f},.52f);
      if(civic<0 || types!=31) return 2;
      auto &c=cars.v[civic];
      player.enter(c.id);
      hero.weapon=WP_PISTOL;
      step(35);
      hold_(K_AIM,true); mcam.yaw=hero.yaw+1.23f; mcam.pitch=.04f;
      step(36);
      snap("civic-right",c.at({1.3f,1.38f,2.42f}),c.at({-.11f,1.06f,.66f}),.55f);
      mcam.yaw=hero.yaw; step(46);
      snap("civic-play",{}, {},0);
      hold_(K_AIM,false); step(32);
      hold_(K_MANUAL,true); press(K_CAM); hold_(K_MANUAL,false);
      snap("photo",{}, {},0);
      press(K_HELP); press(K_RESET);
      snap("photo-clear",{}, {},0);
      return 0;
    }
    if (only=="driver") {
      calm();
      for (auto &c : cars.v) if(c.on && c.driver<=0 && c.s().cls==VC_CAR && !c.wrecked && len(c.p-hero.p)<35) {
        quick=true;
        player.enter(c.id);
        hero.weapon=WP_PISTOL;
        hero.ammo[WP_PISTOL]=40;
        fps.mag[WP_PISTOL]=8;
        step(35);
        auto aim = [&](float angle) {
          mcam.yaw=hero.yaw+angle;
          mcam.pitch=.035f;
          hold_(K_AIM,true);
          step(44);
        };
        auto capture = [&](std::string name, vec3 eye, vec3 at, float fov) {
          View v=game.advance(1/60.f);
          if(fov>0) {
            v=View();
            v.eye=c.at(eye);
            v.at=c.at(at);
            v.fov=fov;
            v.focus=len(v.eye-v.at);
            v.dof=.35f;
          }
          game.draw(v,1/60.f,fb,w,h,1,fov==0);
          done();
          png(dir+"/"+name+".png");
        };
        const vec3 center{.12f,1.14f,-.70f}, front{1.4f,1.36f,-2.05f};
        aim(0);
        capture("forward",front,center,.56f);
        capture("play",{}, {},0);
        aim(-1.26f);
        capture("side",{.15f,1.22f,-2.9f},center,.53f);
        capture("front",front,center,.55f);
        capture("back",{-1.4f,1.56f,-2.16f},center,.47f);
        hold_(K_FIRE,true);
        for(int i=0;i<10;i++) {
          capture("fire"+std::to_string(i),front,center,.55f);
          hold_(K_FIRE,false);
        }
        aim(-2.87f);
        capture("rear",{-1.3f,1.35f,-2.00f},center,.55f);
        capture("reverse",{}, {},0);
        aim(1.38f);
        capture("right",{.76f,1.3f,2.1f},{.16f,1.12f,-.08f},.48f);
        hero.weapon=WP_SMG;
        aim(-.63f);
        hold_(K_LEFT,true);
        step(8);
        capture("smg",front,center,.58f);
        hold_(K_LEFT,false);
        // Same driver, different window and roof heights. No changes to the playable fleet.
        hero.weapon=WP_PISTOL;
        gEnv.hour=17.8f;
        for (int kind : {VK_SEDAN,VK_SPORT,VK_SUV}) {
          c.kind=kind;
          c.dent=-1;
          c.col=rgb(kind==VK_SPORT ? 0x243b51 : kind==VK_SUV ? 0x344339 : 0x68232b);
          aim(-1.92f);
          const vec3 pivot=c.s().seat + vec3{.015f,.49f,-.41f};
          capture(kind==VK_SPORT ? "sport" : kind==VK_SUV ? "suv" : "sedan",
                  pivot+vec3{.76f,.09f,-1.62f},pivot,.53f);
        }
        return 0;
      }
      return 2;
    }
    if (only=="feel") {  // people along a kerb, from the side; a dropped pistol
      calm();
      float zk=1e9f;
      for (float z=3; z<9 && zk>1e8f; z+=.04f) if (W.ground(-30,z+.04f,1).y-W.ground(-30,z,1).y>.08f) zk=z+.02f;
      for (int i=0;i<4;i++) {
        auto &n=life.npc[i]; n=std::decay_t<decltype(n)>(); n.on=true; n.hp=1; n.id=(int16_t)(900+i); n.mode=Life::M_STAND; n.fuss=99; n.vendor=true;
        n.look=roleLook(RL_CLERK,life.r); n.lk=gWardrobe.put(n.look);
        n.p={-30+i*.9f,0,zk+.02f}; n.p.y=W.ground(n.p.x,n.p.z,1).y; n.yaw=0;
      }
      debris.add(DEB_GUN+WP_PISTOL,{-31.2f,.6f,zk-.7f},quat(),{.06f,0,0},{.1f,.025f,.08f},1,{},{1,2,0},{1,1,1},-1);
      hero.p.z=zk-9;
      for (int i=0;i<90;i++) game.advance(1/60.f);
      for (int k=0;k<2;k++) {
        View v; v.eye=k?vec3{-31.9f,.9f,zk-1.3f}:vec3{-33.2f,.75f,zk+.1f}; v.at=k?vec3{-31.2f,.02f,zk-.7f}:vec3{-29,.45f,zk}; v.fov=.8f;
        for (int i=0;i<12;i++) game.advance(1/60.f), game.draw(v,1/60.f,fb,w,h,1,false), done();
        png(dir+(k?"/gun.png":"/kerb.png"));
      }
      return 0;
    }
    if (only=="bonnet") {  // a car into somebody standing: a nudge, 9 m/s and 17 m/s, seen from the kerb
      static const float V[3] = {3.2f, 9, 17};
      for (int kind = 0; kind < 3; kind++) {
        const vec3 at{avX(A10), 0, stZ(47) - 40};
        calm(), player.toFoot(at + vec3{-5.6f, 0, 2.f}, 0), hero.weapon = WP_FISTS, step(4);
        for (auto &c : cars.v) if (c.on && len(c.p - at) < 40) c.on = false;
        auto &n = life.npc[0];
        n = std::decay_t<decltype(n)>(), n.on = true, n.hp = 1, n.id = 77, n.p = at, n.yaw = 0, n.puppet = true, n.mode = Life::M_PUPPET;
        n.p.y = W.ground(at.x, at.z, 1).y, n.look = roleLook(RL_COOK, life.r), n.lk = gWardrobe.put(n.look);
        const int id = cars.spawn(VK_SEDAN, at + vec3{0, .05f, 3.1f + V[kind] * .12f}, -PI / 2, VM_SIM);
        if (id < 0) return 2;
        auto &c = cars.v[id];
        const vec3 f = c.fwd();
        c.v = flat(f) * V[kind];
        for (float &w_ : c.wv) w_ = V[kind] / c.s().wheelR;
        c.driver = DR_CIVIL;
        for (int k = 0; k < 12; k++) {
          step(k < 6 ? 6 : 14);
          const vec3 mid = lerp(n.p, c.p, .5f) + vec3{0, .8f, 0};
          View v; v.eye = mid + vec3{-4.6f, 1.1f, .4f}, v.at = mid, v.fov = .85f;
          for (int q = 0; q < 2; q++) game.draw(v, 1.f / 60, fb, w, h, 1, false), done();
          png(dir + "/hood" + std::to_string(kind) + (char)('a' + k) + ".png");
        }
        fprintf(stderr, "      hood %d: rag %d hp %.2f cracked %d out %d dent %d v %.1f\n", kind, n.rag, n.hp, c.loose >> VP_GLASS_F & 1, c.broken >> VP_GLASS_F & 1, c.dent, len(c.v));
        if (kind) check(n.rag >= 0 && c.bodyT > 0, "struck and marked the car");
        if (kind == 2) check("17 m/s all but kills him", n.hp < .5f, fmt("%.2f", n.hp));
        if (kind == 2) check((c.loose | c.broken) >> VP_GLASS_F & 1, "his head cracks the windscreen");
        { View v; v.eye = c.at({4.6f, 2.1f, 1.9f}), v.at = c.at({1.2f, .8f, 0}), v.fov = .8f; for (int q = 0; q < 3; q++) game.draw(v, 1.f / 60, fb, w, h, 1, false), done(); png(dir + "/hood" + std::to_string(kind) + "z.png"); }
        c.on = false;
      }
      return bad?2:0;
    }
    if (only == "nade") {  // the weapon wheel, the throw in single pictures, and what it does by day, at dusk and at night
      quick = true, calm(), police.clear(), step(30);
      auto pic = [&](const std::string &n) { quick = false, step(1), png(dir + "/" + n + ".png"), quick = true; };
      {  // the strip of keys with a controller connected
        Held held;
        PadState p;
        p.on = true, hero.weapon = WP_PISTOL, padPlay.step(p, 1 / 60.f, game.in, held), step(20), pic("pad-foot");
        p.on = false, padPlay.step(p, 1 / 60.f, game.in, held);
      }
      hold_(K_HELP, true), step(14), game.in.mx = 80, game.in.my = 40, step(8), pic("wheel"), hold_(K_HELP, false), step(40);
      auto series = [&](const std::string &n, int gap) {
        hero.nades = 5, press(K_THROW);
        for (int i = 0; i < 6; i++) step(gap), pic(n + char('a' + i));
        step(200), W.restore({}), hero.hp = 1, hero.heat = 0, police.clear();
      };
      for (int w : {WP_PISTOL, WP_RIFLE, WP_FISTS}) hero.weapon = w, step(60), series("throw" + std::to_string(w), 5);
      fps.on = false, hero.weapon = WP_PISTOL, step(60), mcam.yaw = .9f, step(20), series("out", 5), fps.on = true, mcam.yaw = 0, step(60);
      int k = 0;
      for (float hour : {14.f, 18.9f, 23.f}) {
        gEnv.hour = hour, player.toFoot({-33, 0, -1}, 0), mcam.yaw = 0, mcam.pitch = .02f, hero.hp = 1, step(90);
        auto &n = player.nades[0];
        n = {}, n.on = true, n.p = hero.p + vec3{17, .1f, 1}, n.t = Player::FUSE - .02f;
        const std::string b = "boom" + std::to_string(k++);
        step(1);
        int at = 0, i = 0;
        for (int f : {1, 3, 10, 20, 40, 90}) step(f - at - 1), pic(b + char('a' + i++)), at = f;
        step(260), W.restore({}), hero.heat = 0, police.clear();
      }
      gEnv.hour = 14;
      const int id = cars.spawn(VK_SEDAN, {-30, .1f, 0}, 0, VM_SIM);
      cars.v[id].driver = DR_NONE, player.enter(id), step(30);
      for (int m : {0, 3}) mcam.mode = cam.mode = m, step(20), mcam.yaw = m ? -.5f : 1.f, step(4), series(m ? "cockpit" : "car", 5);
      return bad ? 2 : 0;
    }
    if (only=="drive") {
      for (auto &c : cars.v) if(c.on && c.driver<=0 && c.s().cls==VC_CAR && !c.wrecked && len(c.p-hero.p)<35) {
        player.enter(c.id); hero.weapon=WP_PISTOL; step(20);
        hold_(K_AIM,true); step(45); shot("drive");
        const uint32_t was=c.broken;
        press(K_FIRE); step(3);
        check(c.broken!=was && (c.broken&(1u<<VP_GLASS_L|1u<<VP_GLASS_RT)),"the first shot breaks his own side window");
        shot("drive-fired"); return bad?2:0;
      }
      return 2;
    }
    // The same moment again from somewhere else: round to the side, up, what lies in the middle, how much closer.
    auto around = [&](const std::string &name, vec2 o, vec3 at, float zoom) {
      viewmodel.orbit = o, viewmodel.orbitAt = at, viewmodel.orbitZoom = zoom;
      game.draw(game.advance(0), 0, fb, w, h, front.sceneScale(w) * R.scale), done();
      png(dir + "/" + name + ".png");
      viewmodel.orbit = {}, viewmodel.orbitZoom = 1;
    };
    static const vec2 SIDES[] = {{.01f, 0}, {1.4f, 0}, {-1.4f, 0}, {.5f, -1.0f}, {3.1f, 0}, {-.6f, 1.f}};
    if (only == "run") {  // on foot at full speed, four moments of a stride with every weapon (n0..), and walking (n4..)
      for (int k = 0; k < WP_N; k++) {
        hero.weapon = k, hero.has[k] = true;
        for (int f = 0; f < 6; f++) {
          game.in.down[K_UP] = true, game.in.down[K_MANUAL] = f < 4;
          step(f == 0 || f == 4 ? 40 : 5);
          png(dir + "/n" + std::to_string(k) + std::to_string(f) + ".png");
        }
        game.in = Input(), player.toFoot({-33, 0, -1}, 0), step(30);
      }
      return 0;
    }
    if (only == "pistol") {  // the pistol alone, for trying out holds: from behind, right, left, below, in front, above, and as the player sees it
      press(K_3), step(60);
      if (dir.find("mass") != std::string::npos) {
        for (float y = -.09f; y < .12f; y += .015f) {
          vec3 lo{9, 9, 9}, hi{-9, -9, -9};
          for (int k : {(int)Bodies::GU_FRAME, (int)Bodies::GU_TRIGGER})
            for (auto &v : gBodies.gun[k].v)
              if (const vec3 q = vec3{(float)v.p[0], (float)v.p[1], (float)v.p[2]} / 20000.f; fabsf(q.y - y) < .008f) lo = {std::min(lo.x, q.x), 0, std::min(lo.z, q.z)}, hi = {std::max(hi.x, q.x), 0, std::max(hi.z, q.z)};
          printf("y %.3f  x %.3f..%.3f  z %.3f..%.3f\n", y, lo.x, hi.x, lo.z, hi.z);
        }
      }
      for (int i = 0; i < 6; i++) around("p" + std::to_string(i), SIDES[i], {.36f, -.14f, .08f}, 1.6f);
      quick = false, step(1), png(dir + "/p6.png"), hold_(K_AIM, true), step(40), quick = false, step(1), png(dir + "/p7.png");
      for (int k = 0; k < 2; k++) printf("%s: %.1f mm inside, palm %.1f mm off\n", k ? "right" : "left", viewmodel.fit[WP_PISTOL][k].inside * 1000, viewmodel.fit[WP_PISTOL][k].away * 1000);
      return 0;
    }
    if (only == "grip") {  // the hands on the weapons from all around
      for (int w = 0; w < WP_N; w++) hero.has[w] = true, hero.ammo[w] = std::max(hero.ammo[w], 40);
      for (int w : {K_3, K_4, K_6, K_7, K_8, K_9, K_2, K_1}) {
        press(w), step(45);
        for (int i = 0; i < 6; i++) around("g" + std::to_string(w == K_3 ? 0 : w == K_4 ? 1 : w == K_6 ? 4 : w == K_7 ? 5 : w == K_8 ? 6 : w == K_9 ? 7 : w == K_2 ? 2 : 3) + std::to_string(i), SIDES[i], {.38f, -.15f, .08f}, 1);
      }
      for (int w : {K_8, K_9}) {  // the two heavy ones as the player sees them
        const std::string n = w == K_8 ? "mg" : "rpg";
        press(w), step(70), quick = false, step(1), png(dir + "/" + n + "-hip.png"), hold_(K_AIM, true), step(40), quick = false, step(1), png(dir + "/" + n + "-aim.png"), hold_(K_AIM, false), step(30);
      }
      for (int w : {WP_PISTOL, WP_SMG, WP_RIFLE, WP_SHOTGUN, WP_MG, WP_RPG})
        for (int k = 0; k < 2; k++) {
          const auto &f = viewmodel.fit[w][k];
          printf("weapon %d %s hand: %.1f mm inside, palm %.1f mm off\n", w, k ? "right" : "left", f.inside * 1000, f.away * 1000);
          check(f.done && f.inside < .004f && fabsf(f.away) < .004f, "the fingers lie on the weapon, not in it");
        }
      return bad ? 2 : 0;
    }
    if (only == "reload" || only=="infantryreload") {  // empty pistol and SMG: the other hand fetches a magazine and works the slide, as he sees it and from his left
      if(only=="infantryreload"){war.start(); step(20);} else calm();
      for (int w : {WP_PISTOL, WP_SMG}) {
        press(w == WP_PISTOL ? K_3 : K_4), step(45);
        hero.ammo[w] = 60, fps.mag[w] = 0, press(K_RESET);
        const float T = fps.reloadD;
        for (int i = 0; i < 12; i++) {
          while (fps.reloadT > 0 && fps.reloadU() < (i + 1) / 13.f) step(1);
          const std::string n = std::string(w == WP_PISTOL ? "p" : "s") + (i < 10 ? "0" : "") + std::to_string(i);
          around(n, {}, {}, 1), around(n + "l", {1.3f, .1f}, {.38f, -.10f, .04f}, 1.2f);
        }
        printf("magazine %d: %.1f mm in, palm %.1f mm off\n", w, viewmodel.fit[w][2].inside * 1000, viewmodel.fit[w][2].away * 1000);
        check(viewmodel.fit[w][2].done && viewmodel.fit[w][2].inside < .004f && fabsf(viewmodel.fit[w][2].away) < .004f, "the hand holds the magazine");
        check(T > 1.7f, "an empty weapon takes longer");
        while (fps.reloadT > 0) step(1);
        check(fps.mag[w] == Fps::cap(w), "full again");
        step(20);
      }
      return bad ? 2 : 0;
    }
    if (only == "bolt") {  // the right hand works the bolt: one shot in steps of 1/20 s, as he sees it, from the right and from above
      calm();
      float gap;
      Viewmodel::knob(true, &gap);
      printf("thumb to index finger %.1f mm\n", gap * 1000);
      check(gap > .036f && gap < .050f, "thumb and index finger close on the knob");  // 28 mm of steel and two finger pads
      press(K_6), step(53);
      game.in.hit[K_FIRE] = true, step(4);
      for (int i = 0; i < 16; i++, step(3)) {
        const std::string n = std::string(i < 10 ? "0" : "") + std::to_string(i);
        around("eye" + n, {}, {}, 1);
        around("right" + n, {-1.4f, .15f}, {.34f, -.11f, .18f}, 1.7f);
        around("top" + n, {-.5f, 1.1f}, {.34f, -.11f, .18f}, 1.7f);
      }
      return bad ? 2 : 0;
    }
    if (only == "shotgun") {  // at the hip, aimed, one shot with the pump in steps of 1/20 s, loading, and from outside
      auto pic = [&](const std::string &n) { png(dir + "/" + n + ".png"); };
      calm();
      hero.ammo[WP_SHOTGUN] = 60;
      press(K_7), step(60), pic("0hip"), around("1left", {1.4f, .1f}, {.40f, -.12f, .10f}, 1.3f), around("2right", {-1.4f, .1f}, {.40f, -.12f, .10f}, 1.3f);
      hold_(K_AIM, true), step(45), pic("3aim"), hold_(K_AIM, false), step(40);
      game.in.hit[K_FIRE] = true, step(1), pic("4fire0");
      for (int i = 0; i < 9; i++) step(4), pic("4fire" + std::to_string(i + 1));
      step(40);
      fps.mag[WP_SHOTGUN] = 3, press(K_RESET);
      for (int i = 0; i < 12; i++) step(6), pic(std::string("5load") + char('a' + i)), around(std::string("6loadleft") + char('a' + i), {1.0f, -.35f}, {.36f, -.14f, .08f}, 1.2f);
      return 0;
    }
    if (only == "flash") {  // what a shot lights up at night beside a wall: the picture before it (0) and the three after it, per weapon
      calm(), mcam.yaw = 0, gEnv.hour = 23.5f;
      float best = 1e9f, yaw = 0;
      for (float y = 0; y < TAU; y += .1f)
        if (const float t = W.ray(hero.p + vec3{0, 1.5f, 0}, yawDir(y), 60); t < best) best = t, yaw = y;
      player.toFoot(hero.p + yawDir(yaw) * (best - 1.6f), yaw - 1.1f), mcam.yaw = yaw - 1.1f, step(30);
      for (int w : {WP_PISTOL, WP_SMG, WP_SHOTGUN, WP_RIFLE}) {
        hero.has[w] = true, hero.ammo[w] = 60, hero.weapon = w, step(60);
        const std::string n = dir + "/flash" + std::to_string(w);
        png(n + "0.png"), game.in.hit[K_FIRE] = game.in.down[K_FIRE] = true;
        for (int i = 1; i < 4; i++) step(1), png(n + std::to_string(i) + ".png");
        game.in.down[K_FIRE] = false, step(60), hero.heat = 0, police.clear();
      }
      return 0;
    }
    if (only == "splash") {  // somebody in front of a wall
      calm(), mcam.yaw = 0;
      float best = 1e9f, yaw = 0;
      for (float y = 0; y < TAU; y += .1f)
        if (const float t = W.ray(hero.p + vec3{0, 1.5f, 0}, yawDir(y), 60); t < best) best = t, yaw = y;
      player.toFoot(hero.p + yawDir(yaw) * (best - 4.2f), yaw), mcam.yaw = yaw, step(30);
      auto &n = life.npc[0];
      n = std::decay_t<decltype(n)>(), n.on = true, n.hp = 1, n.id = 77, n.mode = Life::M_STAND, n.fuss = 99, n.look = roleLook(RL_CLERK, life.r), n.lk = gWardrobe.put(n.look);
      n.p = hero.p + yawDir(yaw) * 3.1f, n.yaw = yaw + PI;
      n.vendor = true;
      press(K_7), step(50);
      n.p = hero.p + yawDir(yaw) * 3.1f, n.yaw = yaw + PI, n.v = {}, n.mode = Life::M_STAND, step(1), shot("splash0");
      game.in.hit[K_FIRE] = true, step(3), png(dir + "/splash1.png"), step(12), png(dir + "/splash2.png"), step(90), png(dir + "/splash3.png");
      return 0;
    }
    press(K_3), step(45), shot("pistol-hip");
    hold_(K_AIM, true), step(40), shot("pistol-aim");
    hold_(K_AIM, false), step(30);
    game.in.hit[K_FIRE] = true, step(1), shot("pistol-fire"), step(2), shot("pistol-fire2"), step(40);
    press(K_RESET);
    for (int i = 0; i < 6; i++) step(13), shot(("pistol-reload" + std::to_string(i)).c_str());
    step(40);
    hold_(K_UP, true), hold_(K_MANUAL, true), step(40), shot("pistol-sprint"), hold_(K_UP, false), hold_(K_MANUAL, false), step(40);
    press(K_4), step(45), shot("smg-hip");
    hold_(K_AIM, true), step(40), shot("smg-aim");
    hold_(K_FIRE, true), step(14), shot("smg-aimfire"), hold_(K_AIM, false), step(20), shot("smg-fire"), hold_(K_FIRE, false), step(40);
    hero.ammo[WP_SMG] -= fps.mag[WP_SMG], fps.mag[WP_SMG] = 0, press(K_RESET);
    for (int i = 0; i < 8; i++) step(15), shot(("smg-reload" + std::to_string(i)).c_str());
    step(30);
    press(K_1), step(40), press(K_KICK), step(4), shot("jab"), step(30), press(K_KICK), step(7), shot("cross"), step(40), shot("fists");
    press(K_2), step(40), shot("bat"), press(K_KICK), step(12), shot("bat-swing"), step(50);
    gEnv.hour = 22, press(K_4), step(45), shot("night");
    game.in.hit[K_PAUSE] = true, step(3), front.go(Front::OPTIONS), step(20), shot("options");
    {  // the same with a controller in the hands: its buttons on the keycaps
      PadState p;
      Held held;
      p.on = p.b[PB_LB] = true;
      padPlay.step(p, 1 / 60.f, game.in, held), p.b[PB_LB] = false;
      auto pad = [&](int n) {
        while (n--) padPlay.step(p, 1 / 60.f, game.in, held), step(1);
      };
      front.go(Front::KEYS), pad(20), shot("pad-foot");
      front.tab = GU_CAR, pad(5), shot("pad-car");
      p.b[PB_MENU] = true, pad(2), p.b[PB_MENU] = false, pad(30), shot("pad-street");
      p.on = false, pad(1);
    }
    _Exit(0);
  }
  calm();
  press(K_6); step(38);
  check(hero.weapon==WP_RIFLE && fps.mag[WP_RIFLE]==5 && R.heldOn,"6 selects scoped rifle");
  hold_(K_AIM,true); step(35);
  check(mcam.fov<.32f && !R.heldOn,"scope magnifies and hides the weapon");
  press(K_FIRE); step(12); press(K_FIRE);
  check(fps.mag[WP_RIFLE]==4,"rifle needs time to cycle");
  hold_(K_AIM,false); press(K_RESET); step(180);
  check(fps.mag[WP_RIFLE]==5 && hero.ammo[WP_RIFLE]==19,"rifle magazine and reserve");
  // ---- magazine and reserve ----
  press(K_3), step(40);
  const int a0 = hero.ammo[WP_PISTOL], m0 = fps.mag[WP_PISTOL];
  check(m0 == 15 && fps.reserve(WP_PISTOL) == a0 - 15, "a full magazine to begin with, the rest in reserve");
  press(K_FIRE), step(20);
  check(fps.mag[WP_PISTOL] == m0 - 1 && hero.ammo[WP_PISTOL] == a0 - 1, "one click, one round");
  hold_(K_FIRE, true), step(40), hold_(K_FIRE, false);
  check(fps.mag[WP_PISTOL] == m0 - 2, "the pistol does not fire on by itself");
  press(K_RESET), step(20);
  check(fps.reloadT > 0, "R reloads");
  press(K_FIRE);
  check(fps.mag[WP_PISTOL] == m0 - 2, "no shot while reloading");
  step(100);
  check(fps.mag[WP_PISTOL] == 15 && hero.ammo[WP_PISTOL] == a0 - 2 && fps.reloadT <= 0, "after it the magazine is full and nothing was lost");
  press(K_RESET), step(2);
  check(fps.reloadT <= 0, "a full magazine is left alone");
  for (int i = 0; i < 60 && fps.mag[WP_PISTOL] > 0; i++) press(K_FIRE), step(12);
  press(K_FIRE), step(2);
  check(fps.reloadT > 0, "an empty magazine: the trigger reloads");
  press(K_4), step(3);
  check(fps.reloadT <= 0 && fps.mag[WP_PISTOL] == 0, "changing the weapon breaks it off");
  step(40);
  const int s0 = hero.ammo[WP_SMG];
  hold_(K_FIRE, true), step(60), hold_(K_FIRE, false);
  check(s0 - hero.ammo[WP_SMG] >= 11 && s0 - hero.ammo[WP_SMG] <= 15, "the submachine gun fires about 13 rounds a second");
  hero.ammo[WP_SMG] = fps.mag[WP_SMG] = 0, step(30);
  press(K_FIRE), step(5);
  check(hero.ammo[WP_SMG] == 0 && fps.reloadT <= 0, "nothing left: a click and no more");
  press(K_5), step(2);
  check(hero.ammo[WP_SMG] == Fps::AMMO_MAX && fps.mag[WP_SMG] == 30 && hero.ammo[WP_PISTOL] == Fps::AMMO_MAX && fps.mag[WP_PISTOL] == 15, "5 fills up every gun, the empty one too");
  // ---- where the bullet goes ----
  hero.ammo[WP_PISTOL] = 200, fps.mag[WP_PISTOL] = 15, press(K_3), step(60);
  auto place = [&](float d, float side) {  // somebody d metres ahead
    calm();
    auto &n = life.npc[0];
    n = std::decay_t<decltype(n)>();
    n.on = true;
    n.p = hero.p + yawDir(mcam.yaw) * d + vec3{-sinf(mcam.yaw), 0, cosf(mcam.yaw)} * side;
    n.hp = 1;
  };
  auto aimAt = [&](vec3 p) {
    const vec3 d = p - (hero.p + fps.rel);
    mcam.yaw = atan2f(d.z, d.x);
    mcam.pitch = -atan2f(d.y, len(flat(d)));
  };
  for (float d : {1.6f, 6.f, 30.f}) {
    int hits = 0;
    const int holes = gBodies.holes;
    mcam.yaw = 0;
    for (int i = 0; i < 6; i++) {
      place(d, 0);
      hold_(K_AIM, true), step(24);
      place(d, 0);
      aimAt(life.npc[0].p + vec3{0, 1.2f, 0});
      fps.hitT = 9;
      game.in.hit[K_FIRE] = true, step(1);
      hits += fps.hitT < 1;
      fps.mag[WP_PISTOL] = 15;
      hold_(K_AIM, false), step(20);
    }
    fprintf(stderr, "      %.1f m: %d of 6\n", d, hits);
    check(hits >= (d > 20 ? 5 : 6), "aimed at the chest it hits");
    check(gBodies.holes - holes >= hits, "and leaves a hole in him");
  }
  {  // police and gangs are drawn elsewhere
    calm(), mcam.yaw = 0;
    const int k = police.person(AR_THUG, hero.p + vec3{5, 0, 0}, PI, WP_BAT, -1), holes = gBodies.holes;
    hold_(K_AIM, true), step(24);
    aimAt(police.a[k].p + vec3{0, 1.2f, 0});
    game.in.hit[K_FIRE] = true, step(1);
    hold_(K_AIM, false), step(20);
    check(gBodies.holes > holes, "a gangster gets his hole too");
    police.drop(k);
    step(20);
  }
  // ---- the feel of things: feet on kerbs, guns that fall, rifle bullets through doors, the camera behind a car ----
  {
    calm();
    float zk = 1e9f;
    for (float z = 3; z < 9 && zk > 1e8f; z += .04f)
      if (W.ground(-30, z + .04f, 1).y - W.ground(-30, z, 1).y > .08f) zk = z + .02f;
    check(zk < 1e8f, "there is a kerb on 47th Street");
    const vec3 at{-30, W.ground(-30, zk + .1f, 1).y, zk + .02f};  // facing along it: one foot up, one down
    Skel k = walkSkel(at, 0, 0, 0, 0, 0, false, life.npc[0].look, 0);
    footing(k, at.y, yawDir(0));
    float worst = 0;
    for (int q : {(int)J_SOL, (int)J_SOR}) worst = std::max(worst, fabsf(k.j[q].y - W.ground(k.j[q].x, k.j[q].z, at.y + .3f).y));
    check(worst < .03f && fabsf(k.j[J_SOL].y - k.j[J_SOR].y) > .08f, "one foot on the kerb, one on the road, neither in the air");

    const int t = police.person(AR_THUG, hero.p + vec3{4, 0, 0}, PI, WP_PISTOL, -1);
    police.hit(t, police.a[t].p + vec3{0, 1.3f, 0}, {2, 0, 0}, 5, true);
    Debris::Bit *gun = nullptr;
    for (auto &b : debris.b) if (b.on && b.mesh == DEB_GUN + WP_PISTOL) gun = &b;
    check(gun, "a gangster drops his pistol when he dies");
    if (gun) {
      step(150);
      check(gun->on && gun->c.y < hero.p.y + .15f, "it comes to rest on the ground");
      const int had = hero.ammo[WP_PISTOL];
      const vec3 home = hero.p;
      hero.p = {gun->c.x, home.y, gun->c.z}, step(2);
      check(!gun->on && hero.ammo[WP_PISTOL] == std::min(Fps::AMMO_MAX, had + 12), "and can be picked up");
      hero.p = home;
    }
    police.drop(t);

    calm();
    const int c = cars.spawn(VK_SEDAN, hero.p + vec3{3, 0, 0}, PI / 2);
    if (c >= 0) {
      auto &n = life.npc[0];
      const float yaw0 = mcam.yaw;
      mcam.yaw = 0;
      const vec3 o = hero.p + vec3{0, .75f, .5f};
      place(5.5f, .5f);
      n.hp = 1, player.bullet(o, {1, 0, 0}, 90, .35f, 0, -1);
      check(n.hp > .99f, "a pistol bullet stays in the car");
      n.hp = 1, player.bullet(o, {1, 0, 0}, 200, .6f, 0, -1, true);
      check(n.hp < .95f, "a rifle bullet goes through its doors");
      cars.v[c].on = false;
      mcam.yaw = yaw0;
    }
    check(Player::thick({0, 0, 0}, {1, 0, 0}, 1, -1, -1) == 0, "but not through a house");

    for (int hz : {30, 60, 120}) {
      ModeCam m;
      const vec3 F{1, 0, 0};
      float v = 0, most = 0;
      for (int i = 0; i < hz; i++) v += 5.f / hz, m.sway(F * v, F, 1.f / hz);
      const float gas = m.push;
      for (int i = 0; i < hz; i++) v -= 9.f / hz, m.sway(F * v, F, 1.f / hz);
      const float brake = m.push;
      m.velWas = F * 15.f;
      for (int i = 0; i < hz; i++) m.sway({0, 0, 0}, F, 1.f / hz), most = std::max(most, m.knock.x);
      check(gas > .12f && brake < -.2f && most > .06f && most < .3f && len(m.knock) < .01f, "the car camera falls back, closes up, and is thrown forward in a crash");
    }
    calm();
  }
  // ---- the shotgun, the splash behind somebody, the clock that stops for a blow ----
  {
    calm(), mcam.yaw = 0, mcam.pitch = 0;
    hero.ammo[WP_SHOTGUN] = 30, fps.mag[WP_SHOTGUN] = 6;
    press(K_7), step(60);
    check(hero.weapon == WP_SHOTGUN && R.heldOn, "7 takes the shotgun");
    const unsigned cases = viewmodel.nextBrass;
    game.in.hit[K_FIRE] = true, step(1);
    check(fps.mag[WP_SHOTGUN] == 5 && viewmodel.nextBrass == cases, "one shell for nine pellets, the case stays in");
    game.in.hit[K_FIRE] = true, step(12);
    check(fps.mag[WP_SHOTGUN] == 5, "it has to be pumped first");
    step(30);
    check(viewmodel.nextBrass == cases + 1, "pumping throws the case out");
    fps.mag[WP_SHOTGUN] = 2, press(K_RESET), step(50);
    check(fps.mag[WP_SHOTGUN] == 3 && fps.reloadT > 0, "loaded shell by shell");
    step(20), game.in.hit[K_FIRE] = true, step(2);
    check(fps.reloadT <= 0 && fps.mag[WP_SHOTGUN] < 4, "and a shot stops it");
    step(60), fps.mag[WP_SHOTGUN] = 0, press(K_RESET), step(260);
    check(fps.mag[WP_SHOTGUN] == 6 && fps.reloadT <= 0, "until it is full");
    int near_ = 0, far_ = 0;
    for (int i = 0; i < 6; i++) {
      place(3, 0), hold_(K_AIM, true), step(20), aimAt(life.npc[0].p + vec3{0, 1.2f, 0}), life.npc[0].hp = 1, life.npc[0].bleed = 0;
      game.in.hit[K_FIRE] = true, step(1), near_ += life.npc[0].hp <= 0 || life.npc[0].bleed > .06f;
      hold_(K_AIM, false), step(60), fps.refill();
      place(38, 0), hold_(K_AIM, true), step(20), aimAt(life.npc[0].p + vec3{0, 1.2f, 0}), life.npc[0].hp = 1, life.npc[0].bleed = 0;
      game.in.hit[K_FIRE] = true, step(1), far_ += life.npc[0].hp <= 0 || life.npc[0].bleed > .06f;
      hold_(K_AIM, false), step(60), fps.refill();
    }
    fprintf(stderr, "      shotgun kills %d of 6 at 3 m, %d of 6 at 38 m\n", near_, far_);
    check(near_ >= 5 && far_ <= 1, "deadly close by, weak far off");

    float best = 1e9f, yaw = 0;
    for (float y = 0; y < TAU; y += .1f)
      if (const float t = W.ray(hero.p + vec3{0, 1.2f, 0}, yawDir(y), 60); t < best) best = t, yaw = y;
    const vec3 d = yawDir(yaw), o = hero.p + vec3{0, 1.2f, 0} + d * (best - 3.5f), home = hero.p;
    auto splashes = [&] { int n = 0; for (auto &m : fx.marks) n += m.kind == 6 && m.t > gTime - .5f; return n; };
    for (int on = 1; on >= 0; on--) {
      calm(), step(40);
      auto &n = life.npc[0];
      n = std::decay_t<decltype(n)>(), n.on = true, n.hp = 1, n.id = 77, n.p = o + d * 2.2f - vec3{0, 1.2f, 0};
      fx.bloodOn = on;
      const int was = splashes();
      player.bullet(o, d, 60, .5f, 0, -1);
      check(on ? splashes() > was : splashes() == was, on ? "the wall behind him is splashed" : "not with blood effects off");
    }
    fx.bloodOn = true;
    calm(), hero.p = home, mcam.yaw = 0, step(2);
    {  // turning about at a run takes a step to brake
      calm();
      const vec3 home = hero.p;
      hold_(K_MANUAL, true), hold_(K_UP, true), step(45);
      const vec3 f = norm(flat(player.hv));
      const float was = dot(player.hv, f);
      hold_(K_UP, false), hold_(K_DOWN, true);
      int n = 0;
      while (n < 90 && dot(player.hv, f) > -1.5f) step(1), n++;
      hold_(K_DOWN, false), hold_(K_MANUAL, false), step(30);
      fprintf(stderr, "      %.1f m/s, about in %d ticks\n", was, n);
      check(was > 3.5f && n > 14 && n < 45, "he plants a foot to turn about");
      hero.p = home, step(2);
    }
    for (const bool shop : {false, true}) {  // a hold-up, at a cart and in a shop
      place(3, 0);
      auto &n = life.npc[0];
      n.vendor = true, n.clerk = shop, n.id = shop ? 79 : 78, n.guts = .6f, n.look = roleLook(RL_COOK, life.r), n.lk = gWardrobe.put(n.look);
      inter.robbed.clear();
      const long cash = hero.cash;
      const int job = missions.cur;
      missions.cur = -1;  // the first job keeps the police away
      police.clear();
      press(K_3), hold_(K_AIM, true), step(30);
      for (int i = 0; i < 24; i++) mcam.pitch = 0, step(12), aimAt(n.p + vec3{0, 1.2f, 0});
      check(n.mode == Life::M_HANDS, "a gun on somebody who sells: hands up");
      const long got = hero.cash - cash;
      fprintf(stderr, "      took $%ld\n", got);
      check(shop ? got >= 4 * 55 && got <= 4 * 115 : got >= 4 * 14 && got <= 4 * 30, shop ? "a shop has more in the till" : "he empties the till");
      step(120);
      check(hero.cash - cash == got, "once");
      step(shop ? 520 : 330);
      check(hero.heat > 0, "and the police hear of it");
      missions.cur = job;
      hold_(K_AIM, false), police.clear(), calm(), step(30);
    }
    {  // a gangster shot in the leg goes on firing from the ground
      const int t = police.person(AR_THUG, hero.p + vec3{7, 0, 0}, PI, WP_PISTOL, -1);
      auto &q = police.a[t];
      const float hp = hero.hp;
      player.bullet(q.p + vec3{-1, .5f, 0}, {1, 0, 0}, 3, .3f, 0, -1), step(20);
      if (q.rag < 0) police.hit(t, q.p + vec3{0, .5f, .1f}, {4, 0, 0}, .1f, true), q.limpT = 18;
      int shots = 0;
      const int before = q.shots;
      for (int i = 0; i < 420; i++) hero.hp = hp, step(1), shots += q.rag >= 0 && q.shots > before + shots;
      fprintf(stderr, "      %d shots from the ground, hp %.2f\n", shots, q.hp);
      check(q.out || shots > 0, "down but not out, he goes on firing");
      check(!q.out, "a leg does not kill");
      hero.hp = hp, police.drop(t), calm(), police.clear(), step(10);
    }
    {  // the street by itself: a purse is snatched, two men fight, a driver takes a challenge
      const int job = missions.cur;
      missions.cur = -1;
      auto pair = [&] {
        calm(), police.clear(), street.end(1e9f);
        hero.p = home, mcam.yaw = cam.yaw = 0, step(2);
        for (int i : {0, 1}) {
          auto &n = life.npc[i];
          n = Life::Npc(), n.on = true, n.id = 200 + i, n.guts = .9f, n.p = home + vec3{12, 0, i * 3.f};
          n.p.y = W.ground(n.p.x, n.p.z, n.p.y + 1).y;
          n.look = roleLook(RL_COOK, life.r), n.look.hold = 0, n.lk = gWardrobe.put(n.look), n.want = 1.3f, n.link = life.net.find(n.p, 60);
        }
        hero.hp = 1;
      };
      pair();
      check(street.snatch(), "a purse is snatched");
      const int th = street.a;
      const vec3 from = life.npc[th].p;
      step(150);
      fprintf(stderr, "      he ran %.0f m\n", len(life.npc[th].p - from));
      check(street.kind == Street::SNATCH && len(life.npc[th].p - from) > 7, "and the thief runs");
      const long cash = hero.cash;
      gEvents.push(EV_PED_HIT, life.npc[th].p, 3, th, 0);
      life.hit(th, life.npc[th].p + vec3{0, 1.3f, 0}, {5, 1, 0}, .1f), step(6);
      check(hero.heat == 0, "nobody calls the police for a thief");
      const auto dropped = life.npc[th].droppedBag;
      const int owner = street.b;
      check(dropped.slot >= 0 && owner >= 0, "the runner dropped the purse");
      if (dropped.slot >= 0 && owner >= 0) {
        auto &purse = debris.b[dropped.slot];
        for (int i = 0; i < 10 && !street.returning && purse.on && purse.dropId == dropped.id; ++i) {
          hero.p = onLand(purse.c);
          step(5);
        }
        check(street.returning && !purse.on && hero.cash == cash, "picked up the purse without a payout");
        hero.p = life.npc[owner].p, step(5);
        const long paid = hero.cash;
        step(10);
        check(street.kind == Street::NONE && life.npc[owner].look.bag == street.bag &&
              paid >= cash + 60 && hero.cash == paid, "only returning the purse earns one reward");
      }
      pair();
      check(street.row(), "two passers-by fall out");
      const float h0 = hero.hp;
      float low = 2;
      for (int i = 0; i < 80 && street.kind; i++) step(20), low = std::min({low, life.npc[0].hp, life.npc[1].hp});
      fprintf(stderr, "      the worse off has %.2f left\n", low);
      check(low < 1 && hero.hp == h0, "and hit each other, not him");
      check(street.kind == Street::NONE, "and it ends");
      calm(), street.end(1e9f), police.clear();
      const vec3 lane{avX(A10), 0, stZ(47) - 40};
      for (auto &c : cars.v) if (c.on && len(c.p - lane) < 200) cars.remove(c.id);  // a clear road: what traffic does here is not the point
      hero.p = lane, step(60);
      const int mine = cars.spawn(VK_NSX, onLand(lane), -PI / 2, VM_SIM), his = cars.spawn(VK_CIVIC, onLand(lane + vec3{3.4f, 0, 0}), -PI / 2, VM_SIM);
      cars.v[his].driver = DR_CIVIL;
      player.enter(mine);
      step(10);
      cars.v[mine].in.horn = true;
      check(street.dare(), "the horn beside a waiting car: a race");
      const vec3 grid = cars.v[his].p;
      for (int k = 0; k < 18; k++) {  // and it stays clear
        for (auto &c : cars.v) if (c.on && c.id != mine && c.id != his && len(c.p - lane) < 220) cars.remove(c.id);
        step(30);
      }
      fprintf(stderr, "      he is %.0f m on\n", len(cars.v[his].p - grid));
      check(len(cars.v[his].p - grid) > 40, "he takes it seriously");
      if (street.kind == Street::DARE) {
        const long c0 = hero.cash;
        cars.v[mine].p = onLand(street.to), hero.p = cars.v[mine].p, step(3);
        check(hero.cash == c0 + 200, "the first across the line is paid");
      }
      check(street.kind == Street::NONE && !cars.v[his].mission, "and the other one drives on");
      cars.remove(his), player.toFoot(home, 0), cars.remove(mine);
      missions.cur = job;
      calm(), police.clear(), step(30);
    }
    gPace.hold = .045f;
    const float t0 = gTime;
    step(2);
    check(gTime == t0, "a blow holds the clock");
    step(8);
    check(gTime > t0, "for a moment");
    gPace.slow = .45f;
    const float t1 = gTime;
    step(18);
    check(gTime - t1 < .16f, "slow motion");
    step(30);
    const float t2 = gTime;
    step(30);
    check(fabsf(gTime - t2 - .5f) < .03f, "and back to normal");
    hero.p = home;
  }
  // ---- cover: a wall between him and somebody ----
  {
    mcam.pitch = 0;
    float best = 1e9f, yaw = 0;
    for (float y = 0; y < TAU; y += .1f)
      if (const float t = W.ray(hero.p + vec3{0, 1.5f, 0}, yawDir(y), 60); t < best) best = t, yaw = y;
    fprintf(stderr, "      wall at %.1f m\n", best);
    mcam.yaw = yaw;
    player.toFoot(hero.p + yawDir(yaw) * (best - .55f), yaw);
    mcam.yaw = yaw;
    step(40);
    check(fps.wall > .5f, "the weapon is lowered in front of a wall");
    place(2.2f, 0);
    fps.hitT = 9;
    const float hp = life.npc[0].hp;
    for (int i = 0; i < 5; i++) press(K_FIRE), step(12);
    check(fps.hitT > .3f && life.npc[0].hp == hp, "nothing goes through the wall");
  }
  // ---- camera optics and backward-compatible option flags ----
  {
    auto old=saves.held;
    fps.bodycam=0;
    front.option(10,1);
    front.option(10,1);
    saves.keep(saves.held);
    fps.bodycam=0;
    saves.options();
    check(fps.bodycam==2 && fps.bob, "bodycam: option and head movement round-trip independently");
    for (int l : {3, 0}) {  // low, medium, high, ultra: kept in the file, and low is really cheaper
      front.setQuality(l), saves.keep(saves.held), front.setQuality(1);
      SaveData q;
      check(Saves::parse(Saves::text(saves.held), q) && q.graphics == l, "graphics: the level is written and read back");
      saves.options();
      check(front.quality == l && R.lite == !l && (R.shutter > 0) == (l > 1) && front.optValue(6) == (l ? "ULTRA" : "LOW"), "graphics: the level sets the effects");
    }
    front.setQuality(2);
    saves.held.eye[2]=1;
    saves.options();
    check(fps.bodycam==0 && fps.bob,"bodycam: older options stay on the original camera");
    saves.held=old;
    ModeCam a,b;
    for(int i=0;i<15;i++) a.bankTowards(.04f,1.f/30);
    for(int i=0;i<60;i++) b.bankTowards(.04f,1.f/120);
    check(fabsf(a.bank-b.bank)<.00001f && a.bank>.039f,"bodycam: equal bank at 30 and 120 Hz");
    fps.bodycam=1;
    step(50);
    const float wide=mcam.fov;
    hold_(K_AIM,true); step(50);
    check(wide>fps.fovBase()+.2f && mcam.fov<fps.fovBase() &&
          dot(norm(mcam.oldAt-mcam.oldEye),fps.dir(mcam.yaw,mcam.pitch))>.999f,
          "bodycam: wider at rest, sight returns to the centre ray");
    hold_(K_AIM,false);
    fps.bodycam=0;
  }
  // ---- movement and views ----
  calm();
  player.toFoot({-33, 0, -1}, 0), mcam.yaw = 0, mcam.pitch = 0, step(40);
  {
    vec3 p = hero.p;
    hold_(K_RIGHT, true), step(60), hold_(K_RIGHT, false);
    const vec3 d = hero.p - p;
    check(d.z > 2 && fabsf(d.x) < .6f && fabsf(wrapPi(hero.yaw)) < .1f && mcam.yaw == 0, "D goes sideways and does not turn him");
    game.in.mx = 100, step(1);
    const float y = mcam.yaw;
    step(90);
    check(fabsf(y - 100 * .0026f * Front::gainOf(front.gain)) < .01f && mcam.yaw == y, "the view goes with the mouse and stays");
    game.in.hit[K_CAM] = true, step(40);
    check(!fps.active() && !R.heldOn && len(mcam.eye - hero.p) > 1.8f, "C: from outside");
    game.in.hit[K_CAM] = true, step(40);
    check(fps.active() && fps.inside && fabsf(wrapPi(mcam.yaw - y)) < .35f, "C: back in his head, looking the same way");
  }
  {
    game.in.hit[K_BOARD] = true, step(40);
    check(hero.mode == PM_FOOT, "G does nothing any more: there is no skateboard");
    game.in.hit[K_3] = true, step(60);
    check(fps.inside && hero.weapon == WP_PISTOL && R.heldOn, "3: pistol in hand");
    check(R.ghostOn && std::none_of(R.insts.begin(),R.insts.end(),
          [](const auto &inst){ return inst.m==&gHairMesh; }),
          "FPS: the hidden head casts a shadow without drawing hair across the camera");
    int v = -1;
    for (auto &c : cars.v)
      if (c.on && c.driver <= 0 && c.s().cls == VC_CAR && (v < 0 || len(c.p - hero.p) < len(cars.v[v].p - hero.p))) v = c.id;
    if (v < 0) check(false, "a parked car is needed for this");
    else {
      player.toFoot(player.doorSpot(cars.v[v], 1), 0), step(20);
      game.in.hit[K_ENTER] = true;
      for (int i = 0; i < 400 && hero.mode != PM_CAR; i++) step(1);
      step(60);
      check(hero.mode == PM_CAR && !fps.active() && !R.heldOn, "F: in the car, with its own camera");
      hero.ammo[WP_PISTOL]=40; fps.mag[WP_PISTOL]=8;
      press(K_FIRE);
      check(fps.mag[WP_PISTOL]==8,"car: no accidental shot without aiming");
      hold_(K_AIM,true); step(28);
      float health=cars.v[v].health;
      press(K_FIRE);
      check(player.aiming && fps.mag[WP_PISTOL]==7 && hero.ammo[WP_PISTOL]==39 && cars.v[v].health==health,"car: fire from window, no self hit");
      press(K_RESET); step(135);
      check(fps.mag[WP_PISTOL]==Fps::cap(WP_PISTOL),"car: reload when aiming");
      hold_(K_AIM,false); step(10);
      game.in.hit[K_ENTER] = true;
      for (int i = 0; i < 400 && hero.mode != PM_FOOT; i++) step(1);
      step(60);
      check(hero.mode == PM_FOOT && fps.inside && R.heldOn, "F: out again, first person and weapon are back");
    }
  }
  {
    const int m = fps.mag[WP_PISTOL];
    game.in.hit[K_PAUSE] = true, step(10);
    const bool paused = game.mode == Game::PAUSE;
    game.in.hit[K_PAUSE] = true, step(10);
    check(paused && game.mode == Game::PLAY && fps.mag[WP_PISTOL] == m && fps.active(), "pause and on");
  }
  {  // ---- the controller ----
    Held held;
    PadState p;
    p.on = true;
    auto run = [&](int n) {
      for (int i = 0; i < n; i++) padPlay.step(p, 1 / 60.f, game.in, held), step(1);
    };
    auto tap = [&](int b) { p.b[b] = true, run(2), p.b[b] = false, run(2); };
    calm();
    gPad = false, run(1);
    check(gPad && ink.mark("F") == "Y" && ink.mark("P") == "MENU", "connected and not touched yet: the prompts already show the buttons");
    {
      const float was[]={R.scale,R.gpuMs,R.budget}; const int calm=R.calm; const bool lite=R.lite, bare=R.bare;
      auto settle=[&](float full){ for(int n=0;n<200;n++) R.gpuMs=full*R.scale*R.scale, R.pace(); return R.scale; };
      R.budget=13.5f; R.lite=true; R.bare=false; R.scale=1; R.frugal=true;
      check(settle(13)<1 && R.scale>=.7999f && settle(16)>=.7999f && !R.bare,"on battery the picture gets cheaper, but stays sharp");
      check(settle(30)<.7f,"a graphics chip that cannot keep up still goes lower");
      check(!R.bare && (settle(80), R.bare),"light cones and reflections go last");
      R.scale=1; R.bare=false; R.frugal=false;
      check(settle(13)==1,"at the socket the picture stays whole");
      R.scale=was[0]; R.gpuMs=was[1]; R.budget=was[2]; R.calm=calm; R.lite=lite; R.bare=bare;
    }
    player.toFoot({-33, 0, -1}, 0), mcam.yaw = 0, mcam.pitch = 0, run(30);
    vec3 q = hero.p;
    p.ly = .55f, run(60);
    const float half = len(hero.p - q);
    q = hero.p, p.ly = 1, run(60);
    const float whole = len(hero.p - q);
    check(gPad && half > .8f && half < whole * .75f, "left stick: half way is a slow walk");
    q = hero.p, tap(PB_L3), run(56);
    check(len(hero.p - q) > whole * 1.3f, "a click on it: he runs");
    p.ly = 0, run(20);
    p.rx = 1, run(30), p.rx = 0, run(2);
    check(mcam.yaw > .8f && mcam.yaw < 2.6f, "right stick: he looks round");
    hero.weapon = WP_PISTOL, tap(PB_RB), run(40);
    check(hero.weapon == WP_SMG, "RB: next weapon");
    tap(PB_LB), run(40);
    check(hero.weapon == WP_PISTOL, "LB: the one before");
    hero.ammo[WP_PISTOL] = 50, fps.mag[WP_PISTOL] = 9;
    p.lt = 1, run(25);
    check(player.aiming && player.aimW > .8f, "LT: aims");
    p.rt = 1, run(40);
    check(fps.mag[WP_PISTOL] == 8, "RT: one shot for one pull");
    p.lt = p.rt = 0, run(20), tap(PB_X);
    check(fps.reloadT > 0, "X: reloads");
    run(110), tap(PB_B), run(20);
    check(player.sneaking, "B: ducks and stays down");
    tap(PB_B), run(20), tap(PB_MENU);
    check(!player.sneaking && game.mode == Game::PAUSE && front.page == Front::HOME, "menu button: pause");
    const int s0 = front.sel;
    tap(PB_DOWN);
    check(front.sel == s0 + 1, "the cross moves through the menu");
    tap(PB_B), run(5);
    check(game.mode == Game::PLAY, "B: back to the street");
    tap(PB_VIEW);
    check(game.mode == Game::PAUSE && front.page == Front::CHART, "view button: map");
    tap(PB_B), run(5);
    tap(PB_UP), run(10);
    const bool phoneUp = IFone::phone.active();
    tap(PB_UP), run(80);
    check(phoneUp && !IFone::phone.active(), "D-Pad Up opens and closes the IFONE");
    hero.weapon = WP_SHOTGUN, tap(PB_RB), run(15);
    const bool gotMg = hero.weapon == WP_MG;
    tap(PB_RB), run(15);
    check(gotMg && hero.weapon == WP_RPG, "RB cycles into the heavy MG and RPG");
    hero.weapon = WP_PISTOL, run(15);
    int v = -1;
    for (auto &c : cars.v)
      if (c.on && c.driver <= 0 && !c.wrecked && c.s().cls == VC_CAR && (v < 0 || len(c.p - hero.p) < len(cars.v[v].p - hero.p))) v = c.id;
    if (v >= 0) {
      player.toFoot(player.doorSpot(cars.v[v], 1), 0), run(20), tap(PB_Y);
      for (int i = 0; i < 400 && hero.mode != PM_CAR; i++) run(1);
      run(60);
      p.rt = .4f, run(50);
      const float slow = cars.v[hero.veh].in.thr;
      p.rt = 1, run(2);
      check(hero.mode == PM_CAR && slow > .2f && slow < .6f && cars.v[hero.veh].in.thr > .9f, "Y gets in, RT gives as much gas as it is pulled");
      if (hero.veh>=0) v=hero.veh;  // he may have got into a nearer one
      p.b[PB_LB]=true; run(24);
      int rounds=hero.ammo[hero.weapon];
      tap(PB_RB);
      check("LB and RB fire while RT stays on gas", player.aiming && cars.v[v].in.thr>.9f && hero.ammo[hero.weapon]<rounds, fmt("aims %d, gas %.2f, rounds %d of %d, weapon %d, mag %d, car %d speed %.1f crash %.2f", player.aiming, cars.v[v].in.thr, hero.ammo[hero.weapon], rounds, hero.weapon, fps.mag[hero.weapon], cars.v[v].kind, len(cars.v[v].v), cars.v[v].health));
      p.b[PB_LB]=false;
      p.rt = 0, run(8);
      p.b[PB_RB] = true, run(4);
      const bool rbHand = cars.v[hero.veh].in.hand > .5f;
      p.b[PB_RB] = false, run(4);
      const int w0 = hero.weapon;
      tap(PB_X), run(6);
      check(rbHand && hero.weapon != w0, "car: RB pulls the handbrake and X switches drive-by weapon");
      check(ModeCam::driftShare(.2f) < .13f && ModeCam::driftShare(1) > .75f && ModeCam::driftShare(-1) == -ModeCam::driftShare(1), "a strong drift shows the flank of the car, a small slip leaves the view calm");
      p.b[PB_L3] = p.b[PB_R3] = true, run(2);
      p.b[PB_L3] = p.b[PB_R3] = false, run(4);
      const bool photoUp = game.photo.on;
      tap(PB_B), run(4);
      check(photoUp && !game.photo.on, "car: L3+R3 opens photo mode and B exits");
    }
    check(ink.mark("F") == "Y" && ink.row("A D") == "LS" && ink.mark("F2") == "D-UP", "prompts show the buttons");
    p.on = false, run(1);
    check(!gPad && ink.mark("F") == "F" && !game.in.down[K_UP], "pulled out: nothing stays pressed, the keys are back");
  }
  {
    fps.mag[WP_PISTOL] = 7;
    const SaveData d = saves.take();
    SaveData q, old;
    check(Saves::parse(Saves::text(d), q) && q.mag[WP_PISTOL] == 7 && Saves::text(q) == Saves::text(d), "the magazine is saved and read back");
    std::string s = Saves::text(d), l;
    for (const char *k : {"magazine", "first_person"}) {
      const size_t a = s.find(std::string("\n") + k);
      if (a != std::string::npos) s.erase(a, s.find('\n', a + 1) - a);
    }
    check(Saves::parse(s, old) && old.mag[WP_PISTOL] == -1 && old.ammo[WP_PISTOL] == d.ammo[WP_PISTOL] && old.eye[0] == 1, "a file from before first person still loads");
  }
  if (hero.mode==PM_CAR) {
    auto &c=cars.v[hero.veh];
    c.p={-30,0,0}; c.q=qbasis({1,0,0},{0,1,0});
    for(auto &car:cars.v) if(car.id!=c.id) car.on=false;
    calm();
    auto &n=life.npc[0]; n.on=true; n.p={-24,0,0}; n.yaw=PI; n.rag=-1; n.hp=1; n.mode=Life::M_WALK;
    hero.weapon=WP_PISTOL; hero.ammo[WP_PISTOL]=12; fps.mag[WP_PISTOL]=8;
    player.fireT=fps.reloadT=0;
    player.camEye={-35,3,0}; player.carView=norm(walkSkel(n.p,n.yaw,n.phase,n.sp,0,0,false,n.look,n.id).j[J_CHEST]-player.camEye);
    Input in{}; in.down[K_AIM]=in.hit[K_FIRE]=true;
    const long startFx=fx.asked;
    player.carGun(in,c,1.f/60);
    static Snap shot;
    player.write(shot);
    const vec3 muzzle=xform(Player::aimedGrip(shot.sk,true,shot.aim),Player::barrel(WP_PISTOL));
    bool matches=false;
    for (long i=startFx;i<fx.asked;i++) {
      const auto &ev=fx.log[i%Fx::LOG];
      if(ev.what==Fx::A_FLASH && len(ev.a-muzzle)<.005f) matches=true;
    }
    check(shot.item==(WP_PISTOL|ITEM_FLASH|ITEM_LEFT) && matches,"car: rendered left pistol and logged flash agree within 5 mm");
    check(n.hp<1 && n.hp>0 && n.bleed>0,"vehicle reticle resolves to a pedestrian from the window");
    in.hit[K_FIRE]=false;
    player.carView=c.right();
    for(int i=0;i<24;i++) player.carGun(in,c,1.f/60);
    player.write(shot);
    check((shot.item & 15)==WP_PISTOL && !(shot.item & ITEM_LEFT) && dot(shot.aim,c.right())>.95f,
          "car: across cabin uses the right hand");
    bool clearance=true, joints=true;
    for(int kind=0;kind<VK_N;kind++) if(VEH[kind].cls==VC_CAR) {
      auto &f=carArt.info[kind];
      const auto &spec=VEH[kind];
      for(float steer : {-.65f,0.f,.65f}) for(float yaw : {-2.9f,-1.57f,0.f,1.57f}) {
        auto k=CarArt::sit(f,spec.seat,steer,false,yawDir(yaw),1,spec.half.z,yaw<=0,0);
        clearance &= k.j[J_HEAD].y <= f.roofY-.17f && driverSide(kind)*(k.j[J_HEAD].z-spec.seat.z) <= .101f;
        if(!clearance && (k.j[J_HEAD].y > f.roofY-.17f || driverSide(kind)*(k.j[J_HEAD].z-spec.seat.z) > .101f))
          fprintf(stderr,"headroom %s %f %f\n",spec.name,f.roofY-k.j[J_HEAD].y,k.j[J_HEAD].z-spec.seat.z);
        for(int sh : {J_SHL,J_SHR})
          joints &= fabsf(len(k.j[sh]-k.j[sh+1])-UARM)<.001f && fabsf(len(k.j[sh+1]-k.j[sh+2])-FARM)<.001f;
      }
    }
    check(clearance && joints,"car: headroom and both arm lengths across the fleet at three steering angles");
    in.down[K_AIM]=false;
    for(int i=0;i<24;i++) player.carGun(in,c,1.f/60);
    player.write(shot);
    auto steering=player.seated(c,player.look);
    check(!shot.item && len(shot.sk.j[J_HAR]-steering.j[J_HAR])<.001f && len(shot.sk.j[J_HAL]-steering.j[J_HAL])<.001f,
          "car: release restores both hands to steering wheel");
  }
  game.in=Input();
  calm();
  for (float x : {.515f,7.515f,-12.985f,-50.485f}) {
    player.toFoot({x,.14f,-10.65f},-PI/2); mcam.yaw=-PI/2; mcam.pitch=0; step(8);
    hold_(K_UP,true); step(49); hold_(K_UP,false);
    fprintf(stderr,"shop %.2f %.2f %.2f\n",hero.p.x,hero.p.y,hero.p.z);
    check(hero.p.z<-12.47f && hero.p.z>-15 && hero.p.y<.3f,"walk through open shop door, stop at interior");
    hold_(K_DOWN,true); step(90); hold_(K_DOWN,false);
    check(hero.p.z>-11.5f,"walk out of shop");
  }
  player.toFoot({Deli::ladderX,CURB,Deli::ladderZ+.55f},-PI/2); mcam.yaw=-PI/2;
  step(15); press(K_OLLIE); step(586);
  fprintf(stderr,"roof %.2f %.2f %.2f\n",hero.p.x,hero.p.y,hero.p.z);
  check(player.ladderEnd()==-1 && player.ground,"climb from sidewalk to roof");
  press(K_OLLIE); step(586);
  check(player.ladderEnd()==1 && player.ground,"climb down to sidewalk");
  player.toFoot({1,Deli::roof,-12.17f},PI/2); mcam.yaw=PI/2;
  press(K_6); step(45); hold_(K_AIM,true); step(36);
  place(32,0); auto &ped=life.npc[0]; ped.p.y=0; ped.yaw=-PI/2;
  const vec3 at=ped.p+vec3{0,1.17f,0};
  aimAt(at); fps.killT=9; press(K_FIRE);
  check(fps.round.live && ped.hp==1,"the round is still airborne after one frame");
  int frames=1;
  while (fps.round.live && frames<12) {step(1); ++frames;}
  check("the downhill shot travels about 37 metres",!fps.round.live && frames>=6 && frames<=8,fmt("%d frames",frames));
  check(ped.hp>0 && ped.hp<1 && fps.killT>.38f,"scope on the roof hits a person below without a false kill marker");
  vec3 back={1,Deli::roof+1.6f,-14};
  check(W.ray(back,norm(at-back),30,true)<3,"parapet stops the shot from farther back");
  {
    SaveData raw, back;
    bool codes=true;
    for (int k=0;k<VK_N;k++) {
      int id=codeOf(k);
      codes &= id>=0 && id<VK_N && kindOf(id)==k;
      raw.rides.push_back({k,0xc8160c});
      raw.list |= 1ull<<k;
    }
    check(codes && kindOf(11)==VK_SPORTBIKE && kindOf(12)==VK_CHOPPER && kindOf(13)==VK_SCOOTER &&
          kindOf(14)==VK_BMX && codeOf(VK_CIVIC)==15,"old bike IDs and new car IDs");
    check(Saves::parse(Saves::text(raw),back) && raw.rides==back.rides && raw.list==back.list,
          "garage and wanted list round trip, including red paint");
  }
  game.in=Input();
  calm();
  player.toFoot({-44,.14f,stZ(46)+7},-PI/2); mcam.yaw=-PI/2; mcam.pitch=0;
  step(55);
  int civic=-1, types=0;
  for(auto &c:cars.v) if(c.on && honda(c.kind) && !c.locked && fabsf(c.p.z-stZ(46)-4.85f)<.5f && c.p.x>-61 && c.p.x<-30) {
    types |= 1<<(c.kind-VK_CIVIC);
    if(c.kind==VK_CIVIC) civic=c.id;
  }
  check(civic>=0 && types==31,"five unlocked Hondas on 46th");
  if(civic>=0) {
    auto &c=cars.v[civic];
    player.toFoot(player.doorSpot(c,1),-PI/2); mcam.yaw=-PI/2;
    step(30); press(K_ENTER);
    bool right=player.side>0;
    for(int i=0;i<240 && hero.mode!=PM_CAR;i++) step(1);
    check(right && hero.mode==PM_CAR && hero.veh==civic && !player.carLeft,"Civic: enter at the right door with F");
    if(hero.mode==PM_CAR && hero.veh==civic) {
      step(35);
      hold_(K_UP,true); hold_(K_MANUAL,true); press(K_CAM); hold_(K_MANUAL,false);
      float t0=gTime;
      step(8);
      check(game.photo.on && game.photo.zoom==1 && t0==gTime,"car photo: pause and ignore held accelerator");
      hold_(K_UP,false); step(1); press(K_CAM); press(K_OLLIE); press(K_RESET); press(K_HELP);
      check(game.photo.shot==1 && game.photo.lens==2 && game.photo.depth && !game.photo.guides && gTime==t0,
            "car photo: change angle, lens, depth and HUD while frozen");
      press(K_PAUSE); step(2);
      check(!game.photo.on && game.mode==Game::PLAY && gTime>t0 && hero.veh==civic,"car photo: Esc resumes driving");
      // Cycle through all 4 car cameras into true RHD Cockpit FPV (mode 3)
      mcam.mode = cam.mode = 0;
      press(K_CAM); const int m1 = mcam.mode;
      press(K_CAM); const int m2 = mcam.mode;
      press(K_CAM); const int m3 = mcam.mode;
      step(25);
      const vec3 locEye = c.local(player.camEye);
      const auto &fi = carArt.info[c.kind];
      const bool insideRhd = m1 == 1 && m2 == 2 && m3 == 3 && locEye.z > .15f && locEye.y < fi.roofY && locEye.y > c.s().seat.y + .40f;
      hold_(K_V, true), step(6);
      const bool lookedBack = dot(player.carView, c.fwd()) < -.75f;
      hold_(K_V, false), step(6);
      press(K_CAM);
      check(insideRhd && lookedBack && mcam.mode == 0, "Civic: C cycles into RHD cockpit FPV inside cabin and V looks back");
      hero.weapon=WP_PISTOL;
      hold_(K_AIM,true); mcam.yaw=hero.yaw+1.23f; step(35);
      check((game.shown.item&15)==WP_PISTOL && !(game.shown.item&ITEM_LEFT) && dot(game.shown.aim,c.right())>.5f,
            "Civic: aim out the right window");
      hold_(K_AIM,false); step(30); press(K_ENTER); step(150);
      check(hero.mode==PM_FOOT && c.local(hero.p).z>0,"Civic: leave on the right with F");
    }
  }
  {
    check(Traffic::queued(2,4,0) && !Traffic::queued(1,4,0) && !Traffic::queued(0,0,0),"traffic: active queue limits new spawns locally");
    Actor a;
    auto &car=cars.v[0];
    const auto old=car;
    car.on=true; car.v={}; car.wrecked=false;
    a.role=AR_THUG; a.parked=car.p; a.cover=0; a.coverGen=car.gen;
    a.p=a.post={5,0,0}; a.on=a.hostile=true; a.aim=1;
    a.nearMiss({0,1.44f,.56f},{1,0,0},2);
    check(a.sheltered() && a.aim==1,"wall stops near miss response");
    a.nearMiss({0,1.44f,.56f},{1,0,0},8);
    check(a.duck>0 && a.aim<.5f,"near miss interrupts aim in cover");
    car.v={2,0,0};
    check(!a.sheltered(),"moving car no longer protects shooter");
    car.v={}; ++car.gen;
    check(!a.sheltered(),"reused car slot is not the same cover");
    car=old;
  }
  {  // hands up or cowering, every way round: aimed at the chest or the head it is the chest or the head that is hit, never only an arm in front of it
    Rng g(9);
    int bad_ = 0, all_ = 0;
    for (int n = 0; n < 12; n++) {
      const Look l = citizenLook(g);
      for (const Clip *c : {&CL_HANDSUP, &CL_COWER})
        for (int a = 0; a < 8; a++)
          for (int j : {(int)J_CHEST, (int)J_HEAD}) {
            const Skel k = clipSkel({0, 0, 0}, 0, *c, .5f, l);
            const vec3 d = yawDir(a * PI / 4);
            Player::Zone z = Player::MISS;
            Player::traceBody(k, k.j[j] - d * 3, d, 6, z);
            all_++, bad_ += z == Player::MISS || z == Player::LEFT_ARM || z == Player::RIGHT_ARM;
          }
    }
    fprintf(stderr, "arms in the way %d of %d\n", bad_, all_);
    check(!bad_, "raised arms do not shield anybody");
  }
  {  // shot in the belly or the leg at the wheel he lives on, bleeds, and takes his wounds along when he is dragged out
    for (int leg = 0; leg < 2; leg++) {
      player.toFoot({-33, 0, -1}, 0), step(20);
      const int i = cars.spawn(VK_SEDAN, hero.p + vec3{5, .1f, 0}, PI / 2, VM_SIM);
      Vehicle &c = cars.v[i];
      c.driver = DR_CIVIL;
      step(30);
      const Skel k = driverSkel(Player::carSnap(c));
      const vec3 to = leg ? lerp(k.j[J_HIPL], k.j[J_HIPL + 1], .6f) : lerp(k.j[J_PELVIS], k.j[J_CHEST], .35f), o = to + c.right() * (player.homeSide(c) * 3.f) + vec3{0, 1.2f, 0}, d = norm(to - o);
      for (int q = 0; q < 6 && c.wound < 0; q++) player.bullet(o, d, 60, .35f, DR_PLAYER, -1);
      check(c.wound >= 0 && c.bleed > 0 && c.driver == DR_CIVIL && c.corpse < 0, "a wound does not kill the driver on the spot");
      fprintf(stderr, "driver: joint %d, %.3f a second, %.2f left\n", c.wound, c.bleed, c.crew);
      const float bleed = c.bleed;
      step(60);
      check(c.blood < 1 && c.driver == DR_CIVIL, "he bleeds at the wheel");
      if (leg) {
        player.toFoot(player.doorSpot(c, player.homeSide(c)), 0), c.v = {0, 0, 0}, player.beginEnter(i);
        for (int q = 0; q < 400 && hero.mode != PM_CAR; q++) step(1);
        bool found = false;
        for (auto &n : life.npc)
          if (n.on && n.wounds && n.blood < 1 && len(n.p - hero.p) < 9) {
            fprintf(stderr, "dragged out: %.2f left, %.2f blood, %.4f a second of %.4f\n", n.hp, n.blood, n.bleed, bleed);
            found |= n.hp > 0 && n.bleed > 0 && n.bleed <= bleed;  // a small wound clots with time
          }
        check(found && c.wound < 0, "dragged out, he takes his wounds along");
      } else {
        c.bleed = .2f, step(300);
        check(c.driver == DR_NONE && c.corpse == DR_CIVIL, "bled out, he slumps over the wheel");
      }
      player.toFoot({-33, 0, -1}, 0), cars.remove(i), step(20);
      hero.heat = 0;
    }
  }
  {  // the man at the wheel can be hit through his window, dies there, and is dragged out dead
    player.toFoot({-33, 0, -1}, 0), step(20);
    const int i = cars.spawn(VK_SEDAN, hero.p + vec3{5, .1f, 0}, PI / 2, VM_SIM);
    Vehicle &c = cars.v[i];
    c.driver = DR_CIVIL;
    step(30);
    const vec3 head = driverSkel(Player::carSnap(c)).j[J_HEAD], o = head + c.right() * (player.homeSide(c) * 4.f), d = norm(head - o);
    const float t = player.bullet(o, d, 60, .35f, DR_PLAYER, -1);
    check(c.crew < 1 && t > 3.5f && t < 4.2f, "a bullet reaches the driver through the glass");
    for (int k = 0; k < 8 && c.driver > 0; k++) {  // hurt, he doubles up at once: every shot is aimed anew
      const vec3 h = driverSkel(Player::carSnap(c)).j[J_HEAD];
      player.bullet(o, norm(h - o), 60, .35f, DR_PLAYER, -1);
      fprintf(stderr, "driver: head moved %.2f, %.2f left, bleeding %.3f, joint %d\n", len(h - head), c.crew, c.bleed, c.wound);
    }
    check(c.driver == DR_NONE && c.corpse == DR_CIVIL, "he dies at the wheel");
    step(20);
    check(game.shown.veh_[i].corpse == DR_CIVIL, "and is still seen there");
    player.toFoot(player.doorSpot(c, player.homeSide(c)), 0);
    c.v = {0, 0, 0};
    player.beginEnter(i);
    for (int k = 0; k < 400 && hero.mode != PM_CAR; k++) step(1);
    int dead = 0;
    for (auto &n : life.npc) dead += n.on && n.hp <= 0 && n.rag >= 0;
    check(hero.mode == PM_CAR && c.corpse < 0 && dead, "taking his car drags him out");
    player.toFoot({-33, 0, -1}, 0), cars.remove(i), step(20);
    hero.heat = 0;
  }
  {  // a car bearing down on people: most step aside, some freeze, a few leap, hardly anybody rolls
    int step_ = 0, freeze = 0, leap = 0, roll = 0;
    const int i = cars.spawn(VK_SEDAN, hero.p + vec3{40, .1f, 0}, 0, VM_SIM);
    for (int n = 0; n < 200; n++) {
      Vehicle &c = cars.v[i];
      c.gen = 5000 + n * 7, c.driver = DR_RACER, c.v = {12, 0, 0};
      auto &q = life.npc[0];
      q = Life::Npc();
      q.on = true, q.id = 3 + n * 5, q.hp = 1, q.look = citizenLook(*new Rng(n)), q.lk = gWardrobe.put(q.look), q.guts = .5f;
      q.p = c.p + vec3{c.s().half.x + 5, -c.p.y + CURB * 0, .2f}, q.p.y = c.p.y;
      life.threats(DT);
      if (q.rag >= 0) leap++, life.ragOf[q.rag] = -1, q.rag = -1;
      else if (q.mode == Life::M_DIVE) roll++;
      else if (q.stun > .3f && len(q.slide) < .1f) freeze++;
      else if (len(q.slide) > 1) step_++;
    }
    life.npc[0].on = false, cars.remove(i);
    fprintf(stderr, "aside %d frozen %d leap %d roll %d\n", step_, freeze, leap, roll);
    check(step_ > 90 && freeze > 20 && leap > 20 && roll > 0 && roll < 20, "people dodge like people");
  }
  {  // the recorded gait: a planted foot stays where it is, legs and arms are never pulled longer than they are
    float slip = 0, sunk = 0, jump = 0, reach = 0;
    for (float v : {1.35f, 1.6f, 2.4f, 3.2f, 5.f, 7.f}) {  // 1.6: down low
      Look L;
      const bool slow = v < 1.5f, low = !slow && v < 2.1f;
      const float cyc = slow ? TAU / 4.75f : strideOf(v);
      const int N = 240;
      Skel was;
      const float s0 = slip, u0 = sunk, j0 = jump, r0 = reach;
      slip = sunk = jump = reach = 0;
      for (int i = 0; i <= 2 * N; i++) {
        const float z = cyc * i / N;
        Move m;
        m.phase = TAU * i / N, m.speed = v, m.low = low ? .9f : 0;
        const vec3 at = yawDir(0) * z;
        const Skel k = slow ? walkSkel(at, 0, m.phase, v, 0, 0, false, L, 1) : solveBody(moveBody(at, 0, m, L, 0));
        for (int q = 0; q < 2; q++) {
          const int so = q ? J_SOR : J_SOL, to = q ? J_TOER : J_TOEL, h = q ? J_HIPR : J_HIPL, sh = q ? J_SHR : J_SHL;
          const float c = float((i + (q ? 0 : N / 2)) % N) / N, sole = k.j[so].y, toe = k.j[to].y;
          sunk = std::max(sunk, std::max(-sole, .02f - toe));
          if (i && c > .06f && c < (v < 2 ? .26f : .10f) && was.j[so].y < .015f && sole < .015f) slip = std::max(slip, len(flat(k.j[so] - was.j[so])) * N / cyc);
          if (i) jump = std::max(jump, len(k.j[h + 2] - was.j[h + 2]) * N / cyc);
          reach = std::max(reach, std::max(len(k.j[h + 2] - k.j[h]) - THIGH - SHIN, len(k.j[sh + 2] - k.j[sh]) - UARM - FARM));
        }
        was = k;
      }
      fprintf(stderr, "  gait at %.2f: slip %.3f sunk %.3f foot %.2f reach %.4f\n", v, slip, sunk, jump, reach);
      slip = std::max(slip, s0), sunk = std::max(sunk, u0), jump = std::max(jump, j0), reach = std::max(reach, r0);
    }
    fprintf(stderr, "gait: slip %.3f of the speed, sunk %.3f m, fastest foot %.2f, overreach %.4f m\n", slip, sunk, jump, reach);
    check(slip < .25f && sunk < .03f && jump < 5.6f &&  // down low a foot stands for two thirds of the cycle and has to hurry the more
               reach < .012f, "recorded gait: planted feet hold, nothing stretches");
  }
  {  // sideways and backwards with a gun up: shorter steps, and the planted foot still holds
    const float yaw = hero.yaw;
    const vec3 hv = player.hv;
    const bool aim = player.aiming;
    player.runBend.reset(), hero.yaw = 0, player.aiming = true;
    float slip = 0, least = 1, ahead = 0;
    for (float dir : {0.f, 1.57f, -1.57f, 2.4f, PI}) {
      const float v = 2.8f;
      player.hv = yawDir(dir) * v;
      const float cut = player.cutShort(), cyc = player.stepLen(v);
      if (dir == 0) ahead = cut;
      else least = std::min(least, cut);
      Skel was;
      for (int i = 0; i <= 240; i++) {
        Move m;
        m.phase = TAU * i / 240, m.speed = v, m.dir = dir, m.bendShort = cut;
        const Skel k = solveBody(moveBody(yawDir(dir) * (cyc * i / 240), 0, m, Look(), 0));
        const float c = i / 240.f;
        if (i && k.j[J_SOR].y < .012f && was.j[J_SOR].y < .012f && (fabsf(dir) > 1.95f ? c > .92f && c < .98f : c > .04f && c < .10f))
          slip = std::max(slip, len(flat(k.j[J_SOR] - was.j[J_SOR])) * 240 / cyc);
        was = k;
      }
    }
    player.hv = hv, hero.yaw = yaw, player.aiming = aim;
    fprintf(stderr, "side step: slip %.3f, shorter by %.2f (ahead %.2f)\n", slip, least, ahead);
    check(slip < .30f && least > .18f && ahead < .01f, "side and back steps are shorter and hold the ground");
  }
  {
    auto expression=expressionOf(NpcS{},0.f);
    NpcS x; x.talk=.5f; x.react=1;
    auto talking=expressionOf(x,.3f);
    x.pose=PK_FALLEN;
    check(talking.w[Bodies::MO_TALK]>0 && talking.w[Bodies::MO_FEAR]>expression.w[Bodies::MO_FEAR] && expressionOf(x,.46f).w[Bodies::MO_DEAD]==1,"faces follow speech, alertness and unconsciousness");
    auto k=solveBody(moveBody({0,0,0},0,Move(),player.look,0));
    bool ok=true;
    for(int q=0;q<4;q++){
      int j=q<2?(q?J_SHR:J_SHL):(q==2?J_HIPL:J_HIPR);
      vec3 p=q<2?k.j[j+1]:lerp(k.j[j+1],k.j[j+2],.5f);
      Player::Zone z=Player::MISS;
      Player::traceBody(k,p+vec3{0,0,(q%2?1.f:-1.f)},vec3{0,0,(q%2?-1.f:1.f)},q<2?.97f:2.f,z);  // short of the trunk behind the arm
      ok &= z==Player::LEFT_ARM+q;
    }
    check(ok,"animated arms and legs use their own hit zones on both sides");
    Player::Zone z=Player::MISS;
    Player::traceBody(k,k.j[J_HEAD]+vec3{0,1,0},{0,-1,0},2,z);
    check(z==Player::HEAD,"vertical ray hits head from above");
    float travel=.2f,rest=3100.f,height=SUSP_REST*travel;
    float base=wheelLoad(rest,travel,height,height,0,0,1);
    check(fabsf(base-rest)<.1f && wheelLoad(rest,travel,height,height,-.5f,12,1)<base &&
          wheelLoad(rest,travel,height,height,.5f,12,1)>base &&
          wheelLoad(rest,travel,.275f,height,5,20,1)<=6*rest,"wheel load: static ride height, compression, rebound, stop");
    {  // Komorebi brush tyre & soft-deadzone steering checks
      float fx0 = 0, fy0 = 0, u0 = 0, fx1 = 0, fy1 = 0, u1 = 0, fx2 = 0, fy2 = 0, u2 = 0;
      komorebiTyre(.08f, 0.f, 1000.f, .16f, .16f, .72f, 1.45f, fx0, fy0, u0);
      komorebiTyre(.16f, 0.f, 1000.f, .16f, .16f, .72f, 1.45f, fx1, fy1, u1);
      komorebiTyre(.32f, 0.f, 1000.f, .16f, .16f, .72f, 1.45f, fx2, fy2, u2);
      check(fx0 > 800.f && fabsf(fx1 - 1000.f) < 1.f && fx2 < fx1 && fx2 > 720.f && komorebiBeyond(.04f, .05f) == 0.f && komorebiBeyond(.15f, .05f) > .04f,
            "komorebi brush tyre peaks at k=1, drops smoothly in slide, and beyond() has soft deadzone");
    }
    {  // Stride procedural gait style & curved running bend checks
      Look femL{}, copL{};
      femL.fem = true;
      copL.wear = WR_BADGE;
      const StrideStyle sf = strideStyleFor(femL, 7), sc = strideStyleFor(copL, 7);
      StrideBend sb;
      for (int i = 0; i < 30; i++) sb.update(1.f / 60.f, 1.4f, 6.2f, true);
      check(sf.sway > sc.sway && sf.stance < sc.stance && sc.posture < 0.f && sb.roll() > .12f && sb.shorter > .04f && sb.gaze() > .08f,
            "stride gait styles differentiate posture/stance/sway and running bend leans into turns");
    }
    {  // RallyBench aquaplaning check: zero on dry/slow roads, active at high speed on wet road puddles
      float peakAqua = 0.f;
      for (int i = 0; i < 40; i++) peakAqua = std::max(peakAqua, rallyAquaplane(i * 4.f, i * 3.f, SF_ASPHALT, .95f, 28.f));
      check(rallyAquaplane(0.f, 0.f, SF_ASPHALT, .2f, 28.f) == 0.f && rallyAquaplane(0.f, 0.f, SF_ASPHALT, 1.f, 8.f) == 0.f && peakAqua > .35f,
            "rallybench aquaplaning triggers only at speed in wet road puddles");
    }
    Fps f;
    Rng r(166);
    f.fired(true,0,r); float first=f.impulseSide;
    f.fired(true,0,r); float second=f.impulseSide;
    f.settle(.42f,true); f.fired(true,0,r);
    check(second!=first && first==f.impulseSide && f.burstIndex==1, "SMG pattern resets after the trigger rests");
    auto &c=viewmodel.brass[0];
    c=Viewmodel::spent({-33,.5f,0},{.4f,0,.1f},.019f);
    for(int i=0;i<195;i++) viewmodel.animateCases(DT);
    check(c.bounces==3 && fabsf(c.p.y-.005f)<.03f,"spent case settles on pavement");
    for(int i=0;i<270;i++) viewmodel.animateCases(DT);
    check(c.age>3.6f,"spent cases expire");
  }
  {  // ---- MG (8), slow bleedout, dismemberment, sprint bumping and RPG (9) ----
    calm();
    player.toFoot({-33, 0, -1}, 0), mcam.yaw = 0, mcam.pitch = 0, step(20);
    hero.ammo[WP_MG] = 160, fps.mag[WP_MG] = 80;
    press(K_8);
    step(35);
    check(hero.weapon == WP_MG && fps.mag[WP_MG] == 80 && R.heldOn, "8 selects the heavy machine gun");
    hold_(K_FIRE, true), step(36), hold_(K_FIRE, false), step(5);
    check(fps.mag[WP_MG] <= 76 && fps.mag[WP_MG] >= 72, "MG fires full auto");

    // Where, with what and whom decides how fast somebody goes. Hardly anybody drops dead.
    calm();
    player.toFoot({-33, 0, -1}, 0), mcam.yaw = 0, mcam.pitch = 0, step(15);
    press(K_3), step(25);
    auto &bled = life.npc[0];
    auto shoot_ = [&](float y, int n) {
      place(6, 0), bled.hp = 1.f, bled.blood = 1.f, bled.bleed = 0.f, bled.wounds = 0;
      for (int k = 0; k < n; k++) {
        const vec3 o = player.base() + fps.rel, a = bled.rag >= 0 ? life.rag[bled.rag].p[J_ANL] : [&] { const Skel k_ = walkSkel(bled.p, bled.yaw, bled.phase, bled.sp, 0, 0, false, bled.look, bled.id); return y < .5f ? k_.j[J_ANL] : k_.j[J_PELVIS] + vec3{0, .05f, -.08f}; }();
        player.bullet(o, norm(a - o), 30, .35f, DR_PLAYER, -1);
        if (n > 1) step(20);
      }
    };
    shoot_(.12f, 3);
    const float feet = bled.bleed;
    step(1200);
    check(bled.hp > .15f && bled.blood > .6f && feet < MORTAL, "three rounds in the feet kill nobody");
    int awake = 0, dead_ = 0;
    float when = 0;
    for (int k = 0; k < 4; k++) {
      shoot_(1.0f, 1);
      step(300), awake += bled.hp > 0 && bled.blood > .4f, fprintf(stderr, "belly %d: hp %.2f blood %.2f bleed %.4f\n", k, bled.hp, bled.blood, bled.bleed);
      int t = 300;
      while (t < 9000 && bled.hp > 0) step(1), t++;
      dead_ += bled.hp <= 0, when += t / 120.f / 4;
    }
    fprintf(stderr, "belly: awake after 5 s %d of 4, dead %d of 4, on average after %.0f s\n", awake, dead_, when);
    check(awake == 4 && dead_ >= 3 && when > 15, "a round in the belly kills slowly, and he is awake at first");
    {
      Rng q(3);
      Look man, old = man, woman = man;
      old.hair = {.6f, .6f, .58f}, man.hair = woman.hair = {.1f, .06f, .04f}, woman.fem = true, woman.scale = .94f;
      const Skel K = walkSkel({0, 0, 0}, 0, 0, 0, 0, 0, false, man, 1);
      uint64_t seen = 0;  // thousands of rounds from all sides find every part there is
      auto fire = [&](const Skel &k, const Look &l, float e, float hp, Rng &g) {
        for (;;) {
          const vec3 to = lerp(k.j[J_ANL], k.j[J_HEAD], g.f()) + g.dir() * .3f, o = to + norm(flat(g.dir()) + vec3{.01f, 0, 0}) * 3.f, d = norm(to - o);
          Player::Zone z = Player::MISS;
          if (const float t = Player::traceBody(k, o, d, 6, z); t < 6) return woundOf(k, z, o + d * t, d, e, l, hp, 1, g.f(), g.f());
        }
      };
      auto mean = [&](float e, const Look &l, float hp, float &shock) { Rng g(9); float b = 0; shock = 0; for (int i = 0; i < 6000; i++) { const Hurt w = fire(K, l, e, hp, g); seen |= w.all, b += w.bleed / 6000, shock += w.shock / 6000; } return b; };
      float s1, s2, s3, s4, s5;
      const float usual = mean(1, man, 1, s1), rifle = mean(3.4f, man, 1, s2), grey = mean(1, old, 1, s3), she = mean(1, woman, 1, s4), hurt = mean(1, man, .3f, s5);
      int parts = 0;
      for (int g = 0; g < RG_N; g++) parts += seen >> g & 1, seen >> g & 1 ? 0 : printf("never struck: %s\n", HARM[g].name);
      check("every part of the body can be struck", parts == RG_N, fmt("%d of %d", parts, (int)RG_N));
      check("calibre, age, size and earlier wounds all count", rifle > 1.6f * usual && grey > 1.2f * usual && she > usual && s5 > 1.2f * s1, fmt("%.4f %.4f %.4f %.4f", usual, rifle, grey, she));
      int brain = 0;
      const vec3 top = K.j[J_HEAD] + vec3{0, .03f, 0};
      for (int k = 0; k < 400; k++) brain += woundOf(K, 2, top + vec3{.12f, 0, 0}, {-1, 0, 0}, 1, man, 1, 1, q.f(), q.f()).dead;
      check("a round in the brain ends it at once", brain > 350, fmt("%d of 400", brain));
    }

    // Close-range shotgun dismemberment respects fx.bloodOn
    gBodies.clearSevers();
    calm();
    player.toFoot({-33, 0, -1}, 0), mcam.yaw = 0, mcam.pitch = 0, step(15);
    hero.ammo[WP_SHOTGUN] = 24, fps.mag[WP_SHOTGUN] = 6;
    press(K_7), step(35);
    place(2.4f, 0);
    auto &vic1 = life.npc[0];
    vic1.hp = 1.f;
    const bool savedBlood = fx.bloodOn;
    fx.bloodOn = false;
    aimAt(walkSkel(vic1.p, vic1.yaw, vic1.phase, 0, 0, 0, false, vic1.look, vic1.id).j[J_HEAD] + vec3{0, .07f, 0});
    press(K_FIRE);
    step(4);
    const uint8_t maskOff = gBodies.severedMask(vic1.id);
    step(75);
    place(2.4f, 0);
    auto &vic2 = life.npc[0];
    vic2.id += 99, vic2.hp = 1.f, step(1);
    fx.bloodOn = true;
    aimAt(walkSkel(vic2.p, vic2.yaw, vic2.phase, 0, 0, 0, false, vic2.look, vic2.id).j[J_HEAD] + vec3{0, .07f, 0});
    press(K_FIRE);
    step(4);
    const uint8_t maskOn = gBodies.severedMask(vic2.id);
    fx.bloodOn = savedBlood;
    check(maskOff == 0 && maskOn != 0, "close-range shotgun dismembers only when blood effects are on");

    // Hard sprint bump knocks a pedestrian down into ragdoll
    calm();
    player.toFoot({-33, 0, -1}, 0), mcam.yaw = 0, mcam.pitch = 0, step(15);
    press(K_1), step(10);
    place(3.2f, 0);
    auto &bumped = life.npc[0];
    bumped.hp = 1.f, bumped.mode = Life::M_STAND, bumped.rag = -1, bumped.yaw = 0, bumped.stun = 0;
    hold_(K_UP, true), hold_(K_MANUAL, true);
    bool knocked = false;
    for (int t = 0; t < 70; t++) {
      step(1);
      if (bumped.rag >= 0) {
        knocked = true;
        break;
      }
    }
    hold_(K_UP, false), hold_(K_MANUAL, false);
    check(knocked, "sprinting straight into a pedestrian knocks them down");

    // The weapon wheel: short, held, and how slow the street gets
    calm();
    player.toFoot({-33, 0, -1}, 0), mcam.yaw = 0, mcam.pitch = 0, step(15);
    press(K_3), step(30), press(K_7), step(30);
    hold_(K_HELP, true), step(4), hold_(K_HELP, false), step(30);
    check(hero.weapon == WP_PISTOL && !gWheel.open, "TAB tapped: the weapon before");
    hold_(K_HELP, true), step(24);
    const bool wheelUp = gWheel.open;
    const float t0 = gTime, yaw0 = mcam.yaw;
    const int had = hero.ammo[WP_PISTOL];
    hold_(K_FIRE, true), step(60), hold_(K_FIRE, false);
    check(wheelUp && gTime - t0 > .12f && gTime - t0 < .30f, "TAB held: the wheel opens and the street runs at a fifth");
    game.in.mx = 200, step(1), game.in.my = 200, step(1);
    check(gWheel.sel == WP_SMG && mcam.yaw == yaw0 && hero.ammo[WP_PISTOL] == had, "the mouse picks a weapon, the head stays still and nothing fires");
    hold_(K_HELP, false), step(40);
    check(hero.weapon == WP_SMG && !gWheel.open && gPace.wheel == 0, "let go: the weapon is in his hand and time runs again");

    // Grenades: thrown, bounced, burnt down; what stands next to them suffers
    player.toFoot({-33, 0, -1}, 0), mcam.yaw = 0, mcam.pitch = 0, step(20);
    hero.nades = 3, hero.heat = 0;
    place(17, 0);
    life.npc[0].hp = 1, life.npc[0].rag = -1, life.npc[0].mode = Life::M_STAND;
    press(K_THROW), step(10);
    const bool inHand = !player.tossed && hero.nades == 2 && player.throwing();
    step(14);
    int live = 0, hops = 0;
    for (auto &n : player.nades) live += n.on;
    float far = 0;
    bool through = false;
    for (int i = 0; i < 128; i++) {
      step(1);
      for (auto &n : player.nades)
        if (n.on) far = std::max(far, len(n.p - hero.p)), hops = std::max(hops, n.bounced), through |= n.p.y < W.ground(n.p.x, n.p.z, n.p.y + .4f).y - .05f;
    }
    check(inHand && live == 1, "G: the pin, then it leaves the hand");
    check(hops > 0 && far > 9 && far < 40 && !through, "it flies in an arc and bounces on the street");
    step(20);
    live = 0;
    for (auto &n : player.nades) live += n.on;
    check(!live && (life.npc[0].rag >= 0 || life.npc[0].hp < 1), "the fuse burns down, it goes off, and whoever stood there goes down");
    hero.nades = 0, step(60), press(K_THROW), step(40);
    check(player.tossed && hero.nades == 0, "no grenade left: nothing is thrown");
    police.clear(), hero.heat = 0, hero.hp = 1, W.restore({});
    {  // out of a moving car, backwards at whoever follows; and on the controller
      calm();
      const int a = cars.spawn(VK_SEDAN, {-30, .1f, 0}, 0, VM_SIM), b = cars.spawn(VK_SEDAN, {-44, .1f, 0}, 0, VM_SIM);
      Vehicle &mine = cars.v[a], &his = cars.v[b];
      mine.driver = his.driver = DR_NONE;
      player.enter(a), hero.nades = 4, step(20);
      Held held;
      PadState p;
      p.on = true;
      auto run = [&](int n) {
        for (int i = 0; i < n; i++) padPlay.step(p, 1 / 60.f, game.in, held), step(1);
      };
      run(10);
      const int radio = hero.nades;
      p.b[PB_LB] = true, run(20), p.b[PB_LEFT] = true, run(2), p.b[PB_LEFT] = false;
      const bool pulled = !player.tossed && hero.nades == radio - 1;
      mcam.yaw = PI, run(20);
      p.b[PB_LB] = false;
      bool out = false;
      for (auto &n : player.nades) out |= n.on && len(n.p - mine.p) > 1;
      check(pulled && out && (mine.broken & (1u << VP_GLASS_L | 1u << VP_GLASS_RT)), "LB and the cross to the left: a grenade out of the side window");
      const float x0 = his.p.x;
      const uint8_t hurt = his.wrecked;
      const float v0 = len(his.v);
      float most = v0;
      for (int i = 0; i < 190; i++) {
        mine.v = {std::min(16.f, 4.f + i * .3f), mine.v.y, 0}, run(1), most = std::max(most, len(his.v));
      }
      check(!mine.wrecked && !hero.dead && (his.wrecked != hurt || most > 2.5f || fabsf(his.p.x - x0) > .3f), "it stops the car behind and not his own");
      player.exit(), run(60), player.toFoot({-33, 0, -1}, 0), run(30);
      mine.on = his.on = false;
      hero.has[WP_PISTOL] = hero.has[WP_MG] = true, hero.weapon = WP_PISTOL, run(20);
      p.b[PB_LB] = true, run(16), p.rx = -1, run(6);
      const int left = gWheel.sel;
      const float yaw = mcam.yaw;
      p.rx = 0, run(4), p.b[PB_LB] = false, run(30);
      check(left == WP_MG && hero.weapon == WP_MG && mcam.yaw == yaw, "LB held and the right stick: the wheel on the controller");
      p.lt = 1, run(20), hero.nades = 3, hero.ammo[WP_MG] = 100, p.b[PB_LEFT] = true, run(3), p.b[PB_LEFT] = false, run(3);
      check(!player.tossed && hero.nades == 2 && hero.ammo[WP_MG] == 100, "LT and the cross to the left throws, and does not fill up");
      p.lt = 0, run(230);
      p = PadState(), run(2), p.on = false, run(2);
      police.clear(), hero.heat = 0, hero.hp = 1, W.restore({});
    }

    {  // a room behind every door: in, up, out on the roof, back, things that break, out again
      calm();
      hero.hp = 1, gEnv.hour = 15;
      player.toFoot({-33, 0, -1}, 0), step(20);
      Kit::Door door;
      float best = 1e9f;
      for (auto &t : W.tile)
        if (t->state == Tile::LIVE)
          for (auto &d : t->doors)
            if (d.what == 'A' && len(d.p - hero.p) < best) best = len(d.p - hero.p), door = d;
      auto through = [&] {  // the dark lasts until the light of the room is worked out, which takes real time
        for (int i = 0; i < 2400 && (i < 3 || places.dipT >= 0 || indoors.riding()); i++) usleep(places.dipT >= 0 ? 4000 : 0), step(1);
        step(5);
      };
      const vec3 front_ = door.p + door.n * .5f;
      player.toFoot(front_, 0), step(10);
      const std::vector<Solid> before = W.sol;
      press(K_ACT), through();
      check(best < 200 && gInside == Indoors::ROOM && indoors.floor == 0 && len(hero.p - indoors.at) < 7, "E at a house door leads into its hall");
      check(W.ray(indoors.at + vec3{0, 1.5f, 0}, {0, -1, 0}, 4) < 1.6f && W.ray(indoors.at + vec3{0, 1.5f, 0}, indoors.r, 9) < 5, "the hall has a floor and walls");
      player.toFoot(indoors.lift, 0), step(8);
      PadState p;
      p.on = true;
      Held held;
      auto run = [&](int n) {
        for (int i = 0; i < n; i++) padPlay.step(p, 1 / 60.f, game.in, held), step(1);
      };
      press(K_ACT), step(3);
      check(gLift.up && gLift.n == (int)indoors.lv.size() + 1, "the stairs ask for a floor");
      run(5), p.b[PB_UP] = true, run(2), p.b[PB_UP] = false, run(3), p.b[PB_A] = true, run(2), p.b[PB_A] = false, run(2), through();
      check(!gLift.up && gInside == Indoors::ROOM && indoors.floor == 1 && hero.p.y > door.p.y + 2.5f, "the cross and A on the controller take him one floor up");
      p = PadState(), run(2);
      int glass = -1, chair = -1, wood = -1;
      for (int i = 0; i < (int)indoors.thing.size(); i++) {
        const int k = indoors.thing[i].phys;
        if (k == plans::PH_SHATTER_GLASS) glass = i;
        if (k == plans::PH_DYNAMIC_TIP) chair = i;
        if (k == plans::PH_WOOD_PENETRABLE) wood = i;
      }
      auto hit = [&](int i, float dmg, float aside = 0) {
        const Indoors::Thing &t = indoors.thing[i];
        const float up = t.h.y + .3f;
        player.bullet(t.c + vec3{t.h.x * aside, up, t.h.z * aside}, {0, -1, 0}, up + .6f, dmg, DR_PLAYER, -1);
      };
      auto flying = [] { int n = 0; for (auto &b : debris.b) n += b.on && b.mesh >= DEB_ROOM; return n; };
      if (glass >= 0) hit(glass, .3f);
      if (chair >= 0) hit(chair, .5f);
      if (wood >= 0) hit(wood, .3f, .85f);  // past what stands on it
      check(glass >= 0 && indoors.thing[glass].gone, "a bottle bursts when it is hit");
      check(chair >= 0 && indoors.thing[chair].gone && flying() > 0, "a shot chair flies");
      check(wood >= 0 && !indoors.thing[wood].gone && indoors.thing[wood].hp < 1.4f, "a wooden table takes the first bullet");
      indoors.blast(indoors.at + vec3{0, .5f, 0}, 9);
      int left = 0;
      for (auto &t : indoors.thing) left += !t.gone;
      step(60);
      check(left == 0, "an explosion clears the room");
      player.toFoot(indoors.entry(), 0), step(8), press(K_ACT), step(3);
      gLift.sel = gLift.n - 1, press(K_ACT);
      const bool high = indoors.lifted();
      bool cab = false, shut = false;
      for (int i = 0; i < 1200 && !(cab && shut) && high; i++) usleep(places.dipT >= 0 ? 4000 : 0), step(1), cab |= indoors.riding() && indoors.on, shut |= cab && indoors.ride.open < .01f;
      check(cab == high && shut == high, "a high house has a lift with doors that close, a low one has stairs");
      through();
      check(gInside < 0 && indoors.roofed && hero.p.y > door.p.y + 8 && W.ground(hero.p.x, hero.p.z, hero.p.y + 1).y > hero.p.y - .6f, "the last button is the roof, and he stands on it");
      const vec3 up_ = hero.p;
      {  // whoever was asked up there stays, however far below the street is
        std::vector<int> g;
        Indoors::guest(up_ + vec3{1.2f, 0, 0}, 0, 1, g);
        life.me = up_ - vec3{0, 60, 0};
        step(130);
        check(g.size() == 1 && life.npc[g[0]].on && life.npc[g[0]].guest, "guests stay although he came up a long way");
        if (g.size()) life.drop(g[0]);
      }
      press(K_ACT), through();
      check(gInside == Indoors::ROOM && indoors.floor == (int)indoors.lv.size() - 1, "and back inside on the top floor");
      player.toFoot(indoors.entry(), 0), step(8), press(K_ACT), step(3);
      gLift.sel = -1, press(K_ACT), through();
      check(gInside < 0 && !indoors.on && len(flat(hero.p - front_)) < 2.5f && fabsf(hero.p.y - door.p.y) < 1.5f, "STREET puts him in front of the house again");
      bool same = true;
      std::string odd_;
      std::set<int> live;
      for (auto &c : W.cell) live.insert(c.begin(), c.end());
      for (auto &q : W.props)  // a lamp post that traffic ran over meanwhile is not the house
        if (q.broken)
          for (int k = 0; k < q.nsol; k++)
            if (live.erase(q.sol0 + k)) printf("      out in the street meanwhile: prop %d at %.1f %.1f\n", (int)(&q - &W.props[0]), q.p.x, q.p.z);
      for (int i : live)
        if (i < (int)before.size() && before[i].tile == W.sol[i].tile && before[i].cx == W.sol[i].cx && before[i].cz == W.sol[i].cz && before[i].y0 != W.sol[i].y0) {
          if (same) odd_ = fmt("solid %d type %d at %.1f %.1f: %.2f, was %.2f", i, (int)W.sol[i].t, W.sol[i].cx, W.sol[i].cz, W.sol[i].y0, before[i].y0);
          printf("      odd %d tile %d t %d->%d h %.2f %.2f y %.2f..%.2f F %d->%d time %.2f\n", i, before[i].tile, (int)before[i].t, (int)W.sol[i].t, before[i].hx, before[i].hz, before[i].ya, before[i].yb, (int)before[i].F, (int)W.sol[i].F, gTime);
          for (auto &q : W.props) if (i >= q.sol0 && i < q.sol0 + q.nsol) printf("        prop kind %d broken %d at %.2f\n", q.kind, q.broken, q.brokenAt);
          same = false;
        }
      check("the house is as solid as before", same, odd_);
      press(K_ACT), through(), hero.hurt(9), step(500);
      check(gInside < 0 && !indoors.on && !gShopMenu, "dying in there does not leave him in there");
      hero.dead = false, hero.hp = 1, player.toFoot({-33, 0, -1}, 0), step(30);
    }

    {  // through the hall of the hotel by car, in at the front and out at the side
      calm();
      hero.hp = 1, gEnv.hour = 15;
      player.toFoot({68, .2f, 6}, PI / 2), W.stream({68, 2, 6}, {0, 0, 1}, true), step(30);
      int all = 0, glass = 0;
      for (const Prop &q : W.props) all += q.kind >= PR_HSOFA && !q.broken && len(q.p - Hotel::mid()) < 25;
      check(all > 45 && indoors.crew.size() > 6, "the hall is furnished and has people in it");
      const int slot = cars.spawn(VK_SEDAN, {68, .2f, 1}, PI / 2, VM_SIM);
      check(slot >= 0, "a car for the hotel");
      Vehicle &c = cars.v[slot];
      player.enter(slot), step(3);
      float far_ = 0;
      bool out = false;
      for (int i = 0; i < 420 && !out; i++) {
        const vec3 to = c.p.z < 21 ? vec3{68, 0, 25} : vec3{84, 0, 25};
        const vec3 e = norm(flat(to - c.p));
        c.v = {e.x * 9, c.v.y, e.z * 9};
        c.q = qaxis({0, 1, 0}, -atan2f(e.z, e.x));
        step(1);
        far_ = std::max(far_, c.p.z), out = c.p.x > 79;
      }
      int left = 0;
      for (const Prop &q : W.props) left += q.kind >= PR_HSOFA && !q.broken && len(q.p - Hotel::mid()) < 25, glass += q.kind == PR_HGLASS && q.broken;
      fprintf(stderr, "      %d pieces before, %d after, %d panes gone, he is at %.1f %.1f\n", all, left, glass, c.p.x, c.p.z);
      check(out && glass >= 2 && left < all - 2, "in through the glass, over the furniture and out on the avenue");
      player.exit(), step(60), player.toFoot({-60, 0, -1}, 0), step(400);
      left = 0;
      for (const Prop &q : W.props) left += q.kind >= PR_HSOFA && !q.broken && len(q.p - Hotel::mid()) < 25;
      check(left == all, "tidied up once he is far away");
      player.toFoot({62.6f, .2f, 33.2f}, 0), step(20), press(K_ACT), step(3);
      check(gLift.up, "the hotel lift asks for a floor");
      gLift.sel = 2, press(K_ACT);
      for (int i = 0; i < 2400 && (i < 3 || places.dipT >= 0 || indoors.riding()); i++) usleep(places.dipT >= 0 ? 4000 : 0), step(1);
      check(gInside == Indoors::ROOM && hero.p.y > 6, "and takes him to a room upstairs");
      player.toFoot(indoors.entry(), 0), step(8), press(K_ACT), step(3), gLift.sel = 0, press(K_ACT);
      for (int i = 0; i < 2400 && (i < 3 || places.dipT >= 0 || indoors.riding()); i++) usleep(places.dipT >= 0 ? 4000 : 0), step(1);
      check(gInside < 0 && len(hero.p - Hotel::lift()) < 2, "and back down to the hall");
      police.clear(), hero.heat = 0, player.toFoot({-33, 0, -1}, 0), step(30);
    }

    // RPG (9): launch rocket onto the street ahead and verify detonation
    calm();
    player.toFoot({-33, 0, -1}, 0), mcam.yaw = 0, mcam.pitch = 0, step(15);
    hero.ammo[WP_RPG] = 6, fps.mag[WP_RPG] = 1;
    press(K_9);
    step(35);
    check(hero.weapon == WP_RPG && fps.mag[WP_RPG] == 1 && R.heldOn, "9 selects the RPG launcher");
    mcam.pitch = .22f, step(5);
    press(K_FIRE);
    step(2);
    bool flying = false;
    for (const auto &rk : player.rockets) flying |= rk.on;
    check(flying && fps.mag[WP_RPG] == 0, "RPG fires a live rocket and empties the tube");
    step(45);
    bool stillFlying = false;
    for (const auto &rk : player.rockets) stillFlying |= rk.on;
    check(!stillFlying, "RPG rocket impacts and detonates");
    mcam.pitch = 0;
    police.clear();
    hero.heat = 0;
    player.shake = 0;
    W.restore({});
  }
  fprintf(stderr, bad ? "%d wrong\n" : "all good\n", bad);
  _Exit(bad ? 1 : 0);
}
