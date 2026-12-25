// Plays the game from written orders, one per line on standard input, so that whoever develops it can walk about, shoot, drive and look at what comes of it.
// Time stands still between the orders. Never reads or writes the saved game.
//   play metal DIR [width height]
//   key up,left 60 | tap enter | turn 30 -5 (degrees) | wait 60 | weapon 0..7 | fire 10 | aim head|chest|belly|arm|leg|foot|driver|car (the nearest) | go x z [yaw]
//   man ahead side [bag 2 3] [hold 1 2] | car kind ahead side [driver 0 1] | drive kind | strip fl|fr|rl|rr (loses that wheel) | clear | leave (the nearest driver gets out) | eye 1|3 (person) | hour h | rain 0..1 | shot NAME | film NAME pictures ticks | rec | wav NAME | state
#define LOOK_LIBRARY
#include "look.cpp"
#include <iostream>
#include <map>
#include <sstream>
static const int SR = 44100;
static std::vector<int16_t> tape;
static bool taping = false;
static void go(int n) {
  static float L[SR / 60], Rr[SR / 60];
  for (int i = 0; i < n; i++) {
    missions.cur = -1;  // no job: one would mend his car
    step(1);
    if (!taping) continue;
    snd.render(L, Rr, SR / 60);
    for (int k = 0; k < SR / 60; k++)
      for (float x : {L[k], Rr[k]}) tape.push_back((int16_t)(clampf(x, -1, 1) * 32767));
  }
}
static void wav(const std::string &name) {
  FILE *f = fopen(name.c_str(), "wb");
  if (!f) return;
  const uint32_t n = (uint32_t)tape.size() * 2, h[11] = {0x46464952, n + 36, 0x45564157, 0x20746d66, 16, 0x00020001, SR, (uint32_t)SR * 4, 0x00100004, 0x61746164, n};
  fwrite(h, 4, 11, f), fwrite(tape.data(), 2, tape.size(), f), fclose(f);
}
static int nearest(bool shell, bool manned = false) {  // in front of him first
  int b = -1;
  float s = 1e9f;
  const vec3 f = yawDir(mcam.yaw);
  auto rate = [&](int i, vec3 p) {
    const vec3 d = p - hero.p;
    if (const float q = len(d) * (dot(d, f) > 0 ? 1.f : 4.f); q < s) s = q, b = i;
  };
  if (shell) {
    for (auto &v : cars.v)
      if (v.on && v.id != hero.veh && (!manned || v.driver > 0)) rate(v.id, v.p);
  } else
    for (int i = 0; i < NPC_N; i++)
      if (life.npc[i].on) rate(i, life.npc[i].p);
  return b;
}
static void lookAt(vec3 q) {
  const vec3 d = q - (fps.on ? hero.p + vec3{0, 1.62f, 0} : mcam.oldEye);
  mcam.yaw = cam.yaw = atan2f(d.z, d.x), mcam.pitch = -atan2f(d.y, len(flat(d)));
}
static void state() {
  printf("he: mode %d at %.1f %.1f %.1f, yaw %.0f, hp %.2f, weapon %d, stars %.1f\n", hero.mode, hero.p.x, hero.p.y, hero.p.z, hero.yaw * 57.3f, hero.hp, hero.weapon, hero.heat);
  for (int i = 0; i < NPC_N; i++)
    if (const auto &n = life.npc[i]; n.on && len(n.p - hero.p) < 12) {  // where the middle of the picture meets him
      Player::Zone z = Player::MISS;
      const vec3 o = player.base() + fps.rel, d = player.aimDir;
      const float t = player.traceNpc(i, o, d, 60, z);
      const Skel k = personSkel(player.lastPose->npc[i], n.look, *player.lastPose);
      auto off = [&](vec3 q) { return len((q - o) - d * dot(q - o, d)); };
      printf("  aim at man %d: zone %d at %.2f m, line passes the head joint %.3f, neck %.3f; joint %.2f high, scale %.2f, aimAt %.2f off the line\n", i, z, t, off(k.j[J_HEAD]), off(k.j[J_NECK]), k.j[J_HEAD].y - n.p.y, n.look.scale, off(player.aimAt));
    }
  if (hero.veh >= 0) {
    const Vehicle &c = cars.v[hero.veh];
    printf("  car: kind %d, %.1f m/s, health %.2f, off %x, up %.2f, height %.2f\n", c.kind, len(c.v), c.health, c.broken, c.up().y, c.p.y);
  }
  for (int i = 0; i < NPC_N; i++)
    if (auto &n = life.npc[i]; n.on && len(n.p - hero.p) < 25) {
      printf("  man %d: %.1f m, mode %d, hp %.2f, blood %.2f, bleeds %.3f, arm %.0f leg %.0f", i, len(n.p - hero.p), n.mode, n.hp, n.blood, n.bleed, n.guarding, n.limp);
      if (n.rag >= 0) {
        const Ragdoll &g = life.rag[n.rag];
        const vec3 f = norm(cross(g.p[J_NECK] - g.p[J_CHEST], g.p[J_SHR] - g.p[J_SHL]));
        printf(", down %.1f s, manner %d, style %d, crawled %.2f, leaving %.1f, head turned %.0f", g.t, g.manner, g.style, g.crawled, g.exitT, acosf(clampf(dot(norm(g.p[J_LOOK] - g.p[J_HEAD]), f), -1, 1)) * 57.3f);
      }
      puts("");
    }
  for (auto &v : cars.v)
    if (v.on && v.id != hero.veh && len(v.p - hero.p) < 25) printf("  car %d: kind %d, %.1f m, %.1f m/s, driver %d, wound %d, blood %.2f, door %.2f, off %x\n", v.id, v.kind, len(v.p - hero.p), len(v.v), v.driver, v.wound, v.blood, v.door, v.broken);
}
int main(int argc, char **argv) {
  if (argc < 3) return 1;
  const std::string dir = argv[2];
  w = argc > 4 ? atoi(argv[3]) : 1280, h = argc > 4 ? atoi(argv[4]) : 720;
  boot(!strcmp(argv[1], "metal"));
  struct StopWorkers { ~StopWorkers() { W.shut(); } } stopWorkers;
  game.in.hit[K_OK] = true, step(2);
  fps.on = true, R.lite = false, hud.help = false, gEnv.rate = 0;
  front.setQuality(getenv("QUALITY") ? atoi(getenv("QUALITY")) : 3);
  player.toFoot({-33, 0, -1}, 0), mcam.yaw = mcam.pitch = 0, step(30);
  static const std::map<std::string, int> KEY = {{"up", K_UP}, {"down", K_DOWN}, {"left", K_LEFT}, {"right", K_RIGHT}, {"jump", K_OLLIE}, {"run", K_MANUAL}, {"enter", K_ENTER}, {"act", K_ACT}, {"reload", K_RESET},
                                                 {"kick", K_KICK}, {"aim", K_AIM}, {"fire", K_FIRE}, {"grenade", K_THROW}, {"camera", K_CAM}, {"crouch", K_X}, {"ammo", K_5}, {"horn", K_HORN}};
  static const std::map<std::string, float> AT = {{"head", 1.62f}, {"chest", 1.32f}, {"belly", 1.05f}, {"arm", 1.15f}, {"leg", .62f}, {"foot", .10f}};
  puts("ready"), fflush(stdout);
  auto ahead = [](float a, float s) {
    const vec3 f = yawDir(mcam.yaw), p = hero.p + f * a + vec3{-f.z, 0, f.x} * s;
    return vec3{p.x, W.ground(p.x, p.z, hero.p.y + 1).y, p.z};
  };
  for (std::string line; std::getline(std::cin, line);) {
    std::istringstream in(line);
    std::string c, a;
    if (!(in >> c)) continue;
    float x = 0, y = 0;
    if (c == "key" || c == "tap") {
      int n = 1;
      in >> a >> n;
      std::vector<int> k;
      std::istringstream l(a);
      for (std::string q; std::getline(l, q, ',');)
        if (auto it = KEY.find(q); it != KEY.end()) k.push_back(it->second);
        else printf("no key %s\n", q.c_str());
      for (int q : k) game.in.hit[q] = true;
      for (int i = 0; i < n; i++) {
        for (int q : k) game.in.down[q] = true;
        go(1);
      }
      for (int q : k) game.in.down[q] = false, game.in.rel[q] = true;
      go(1);
    } else if (c == "turn") in >> x >> y, mcam.yaw = cam.yaw = wrapPi(mcam.yaw + x / 57.3f), mcam.pitch += y / 57.3f, go(1);
    else if (c == "wait") in >> x, go((int)x);
    else if (c == "weapon") in >> x, hero.has[(int)x] = true, hero.weapon = (int)x, game.in.hit[K_5] = true, go(40);
    else if (c == "fire") {
      in >> x, game.in.hit[K_FIRE] = true;
      for (int i = 0; i < (int)x; i++) game.in.down[K_FIRE] = true, go(1);
      game.in.down[K_FIRE] = false, game.in.rel[K_FIRE] = true, go(1);
    } else if (c == "aim") {
      in >> a;
      const bool shell = a == "driver" || a == "car";
      const int i = nearest(shell, a == "driver");
      if (i < 0) puts("nobody there");
      else if (shell) lookAt(a == "car" ? cars.v[i].at({0, .5f, 0}) : driverSkel(Player::carSnap(cars.v[i])).j[J_CHEST]), go(1);
      else if (AT.count(a)) {
        const auto &n = life.npc[i];
        const float h_ = AT.at(a);
        const vec3 side = yawDir(n.yaw + PI / 2);
        const int j = a == "head" ? J_HEAD : a == "chest" ? J_CHEST : a == "belly" ? J_PELVIS : a == "arm" ? J_ELR : a == "leg" ? J_KNR : J_ANR;
        lookAt(n.rag >= 0 ? life.rag[n.rag].p[j] : n.p + vec3{0, h_ * n.look.scale, 0} + side * (a == "arm" ? .25f : h_ < .7f ? .09f : 0.f)), go(1);
      }
    } else if (c == "hurt") {  // hurt 0|-1|1: the man nearest by keeps on his feet with a wound in the trunk, the left or the right arm
      in >> x;
      if (const int i = nearest(false, false); i >= 0) life.npc[i].armSide = (int)x, life.npc[i].guarding = 60, go(20);
    } else if (c == "beside") {  // beside AHEAD SIDE: stand next to the man nearest by, seen from where he is heading, and look at him
      in >> x >> y;
      const int i = nearest(false, false);
      if (i < 0) { puts("nobody there"); continue; }
      const auto &n = life.npc[i];
      const vec3 f = yawDir(n.yaw), p = n.p + f * x + vec3{-f.z, 0, f.x} * y;
      player.toFoot({p.x, W.ground(p.x, p.z, p.y + 1).y, p.z}, 0);
      lookAt(n.p + vec3{0, 1.1f, 0}), go(1);
    } else if (c == "go") {
      float z = 0;
      in >> x >> z >> y;
      W.stream({x, 2, z}, yawDir(y / 57.3f), true), player.toFoot({x, W.ground(x, z, 40).y, z}, y / 57.3f), mcam.yaw = cam.yaw = y / 57.3f, mcam.pitch = 0, go(20);
    } else if (c == "man") {
      int bag = 0, hold = 0;
      in >> x >> y >> bag >> hold;
      static int made = 0;
      const int i = life.slot();
      if (i < 0) { puts("no room"); continue; }
      auto &n = life.npc[i];
      n = Life::Npc(), n.on = true, n.id = 700 + made, n.p = n.was = ahead(x, y), n.gy = n.p.y, n.yaw = n.face = mcam.yaw + PI;
      Rng g(63 + made++);
      n.look = citizenLook(g), n.look.hold = hold, n.look.bag = bag, n.lk = gWardrobe.put(n.look), n.want = 0, n.link = life.net.find(n.p, 60), go(1);
    } else if (c == "car" || c == "drive") {
      int kind = 0, driver = 1;
      if (c == "car") in >> kind >> x >> y >> driver;
      else in >> kind, x = 4;
      const vec3 p = ahead(x, y);
      const int id = cars.spawn(kind, p + vec3{0, .1f, 0}, mcam.yaw, VM_SIM);
      if (id < 0) { puts("no car"); continue; }
      cars.v[id].driver = driver ? DR_CIVIL : DR_NONE;
      if (c == "drive") cars.v[id].driver = DR_NONE, player.toFoot(player.doorSpot(cars.v[id], -1), mcam.yaw), go(10), player.beginEnter(id), go(260);
    } else if (c == "cop") {  // cop AHEAD SIDE: a police car whose driver has been shot in the chest; they get out
      in >> x >> y;
      const int u = police.unit(VK_POLICE, ahead(x, y) + vec3{0, .1f, 0}, mcam.yaw, 2, Squad::CHASE);
      if (u < 0) { puts("no car"); continue; }
      Vehicle &v = cars.v[police.u[u].car];
      go(2), v.v = {0, 0, 0}, v.wound = J_CHEST, v.blood = .8f, v.crew = .5f, v.shotAt = gTime, police.getOut(u);
    } else if (c == "leave") {  // the driver of the nearest manned car gets out the way traffic does it
      Traffic::Agent g;
      if (g.car = nearest(true, true); g.car < 0) { puts("no driver"); continue; }
      g.on = true, g.kind = cars.v[g.car].kind;
      for (int i = 0; i < 90 && g.car >= 0; i++) traffic.getOut(g, 1), go(1);
    } else if (c == "eye") {
      in >> x;
      while (fps.on != (x == 1)) fps.on = !fps.on;
      go(10);
    } else if (c == "strip") {
      in >> a;
      const int q = a == "fl" ? 0 : a == "fr" ? 1 : a == "rl" ? 2 : 3;
      if (hero.veh >= 0 && a == "doors") cars.v[hero.veh].loose |= 15u << VP_DOOR_FL;
      else if (hero.veh >= 0) tearOff(cars.v[hero.veh], VP_WHEEL_FL + q, cars.v[hero.veh].right() * (q & 1 ? 3.f : -3.f));
      go(1);
    } else if (c == "clear") {
      for (int &o : life.ragOf) o = -1;
      for (auto &n : life.npc) n.on = false;
      police.clear();
    } else if (c == "hour") in >> gEnv.hour, go(2);
    else if (c == "rain") in >> x, gEnv.wet = x, go(2);
    else if (c == "shot") in >> a, go(1), png(dir + "/" + a + ".png");
    else if (c == "film") {
      int n = 8, k = 10;
      in >> a >> n >> k;
      for (int i = 0; i < n; i++) go(k), png(dir + "/" + a + std::to_string(i / 10) + std::to_string(i % 10) + ".png");
    } else if (c == "rec") taping = true, tape.clear();
    else if (c == "wav") in >> a, taping = false, wav(dir + "/" + a + ".wav");
    else if (c == "state") state();
    else printf("what is %s?\n", c.c_str());
    puts("."), fflush(stdout);
  }
}
