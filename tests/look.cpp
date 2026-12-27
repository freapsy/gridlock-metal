// Draws the game without a window, through OpenGL or Metal. Never reads or writes the saved game.
//   look gl|metal shots DIR [w h]     the same places, hours and weather as PNG files
//   look gl|metal bench [w h]         the same camera ride along a street, times in milliseconds
#define GAME_TEST
#include "../gridlock.cpp"
#include <ImageIO/ImageIO.h>
static double ms() { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
static GLuint fb, rb;
static int w = 1920, h = 1080;
static void writePng(const std::string &name, const std::vector<uint8_t> &p) {  // the lowest row first
  std::vector<uint8_t> q(p.size());
  for (int y = 0; y < h; y++) memcpy(&q[(size_t)y * w * 4], &p[(size_t)(h - 1 - y) * w * 4], (size_t)w * 4);
  CGColorSpaceRef cs = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
  CGContextRef c = CGBitmapContextCreate(q.data(), w, h, 8, (size_t)w * 4, cs, kCGImageAlphaNoneSkipLast);
  CGImageRef im = CGBitmapContextCreateImage(c);
  CFStringRef s = CFStringCreateWithCString(nullptr, name.c_str(), kCFStringEncodingUTF8);
  CFURLRef u = CFURLCreateWithFileSystemPath(nullptr, s, kCFURLPOSIXPathStyle, false);
  CGImageDestinationRef d = CGImageDestinationCreateWithURL(u, CFSTR("public.png"), 1, nullptr);
  CGImageDestinationAddImage(d, im, nullptr);
  if (!CGImageDestinationFinalize(d)) fprintf(stderr, "cannot write %s\n", name.c_str()), exit(4);
}
static void png(const std::string &name) {
  std::vector<uint8_t> p((size_t)w * h * 4);
  glBindFramebuffer(GL_FRAMEBUFFER, fb);
  glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, p.data());
  writePng(name, p);
}
static void done() {  // end of a picture
  if (gMetal) gfxPresent();
  else glFlush();
}
static bool quick = false;  // tests of rules: only every thirtieth picture is really drawn
static void step(int n) {
  for (int i = 0; i < n; i++) {
    if (static int k = 0; quick && ++k % 30) {
      const View v = game.advance(1 / 60.f);
      game.mix();
      R.lights.clear();
      viewmodel.draw(game.shown, v, true, 1 / 60.f, game.in.down[K_AIM]);
      continue;
    }
    game.frame(1 / 60.f, fb, w, h, front.sceneScale(w) * R.scale);
    done();
  }
}
static void boot(bool metal) {
  if (metal) {
    if (!gfxOpen(nullptr)) _Exit(2);
  } else {
    CGLPixelFormatAttribute attr[] = {kCGLPFAOpenGLProfile, (CGLPixelFormatAttribute)0x4100, kCGLPFAAccelerated, (CGLPixelFormatAttribute)0};
    CGLPixelFormatObj f;
    GLint n;
    CGLContextObj c;
    if (CGLChoosePixelFormat(attr, &f, &n) || !f || CGLCreateContext(f, nullptr, &c) || CGLSetCurrentContext(c)) _Exit(2);
  }
  glGenFramebuffers(1, &fb);
  glBindFramebuffer(GL_FRAMEBUFFER, fb);
  glGenRenderbuffers(1, &rb);
  glBindRenderbuffer(GL_RENDERBUFFER, rb);
  glRenderbufferStorage(GL_RENDERBUFFER, GL_RGBA8, w, h);
  glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, rb);
  double t = ms();
  saves.open("");
  saves.off = true;
  R.budget = 1e9f;  // always at full size
  game.init();
  game.warm(fb, w, h, front.sceneScale(w));
  fprintf(stderr, "start %.0f ms\n", ms() - t);
  game.in = Input();
}
#ifndef LOOK_LIBRARY
int main(int argc, char **argv) {
  if (argc < 3) return 1;
  const bool metal = !strcmp(argv[1], "metal"), country = !strcmp(argv[2], "country"), bench = country || !strcmp(argv[2], "bench");  // bench: along 47th Street; country: up the wooded road to Cedar Ridge at 30 m/s
  const std::string dir = bench ? "" : argv[3];
  if (int a = bench ? 3 : 4; argc > a + 1) w = atoi(argv[a]), h = atoi(argv[a + 1]);
  boot(metal);
  if (!bench) step(3), png(dir + "/title.png");
  game.in.hit[K_OK] = true;
  step(2);
  fps.on = false;
  front.setQuality(getenv("QUALITY") ? atoi(getenv("QUALITY")) : 2);  // 0 low to 3 ultra
  if (getenv("SKIP")) R.skip = atoi(getenv("SKIP"));  // leaves out parts of the picture, see Renderer::skip
  if (getenv("PLAIN")) R.smooth_ = R.touch = false, R.shutter = 0;  // for comparing: without smoothing over time, motion blur and short shadows
  player.toFoot({-33, 0, -1}, 0);
  gEnv.rate = 0;
  if (!strcmp(argv[2], "houses")) {  // over the whole city: which houses have a way in
    int n = 0, in = 0;
    std::set<std::pair<int, int>> seen;
    const int part = argc > 6 ? atoi(argv[6]) : 0, parts = argc > 7 ? atoi(argv[7]) : 1;
    int k = 0;
    for (float z = -1400; z < 1500; z += 260)
      for (float x = -2000; x < 1500; x += 260) {
        if (k++ % parts != part) continue;
        W.stream({x, 2, z}, {1, 0, 0}, true);
        std::vector<Kit::Door> list;
        for (auto &t : W.tile)
          if (t->state == Tile::LIVE) list.insert(list.end(), t->doors.begin(), t->doors.end());
        int here = 0, open_ = 0;
        std::string sample;
        for (const Solid &s : W.sol) {
          if (s.thin || s.prop >= 0 || s.tile < 0 || (s.t != SOL_BOX && s.t != SOL_POLY) || s.yb - s.y0 < 5 || s.y0 > 1e5f || std::min(s.hx, s.hz) < 2.4f || fabsf(s.cx - x) > 130 || fabsf(s.cz - z) > 130) continue;
          if (s.y0 > terrainY(s.cx, s.cz) + 8) continue;  // the upper part of a tower
          if (!seen.insert({(int)roundf(s.cx), (int)roundf(s.cz)}).second) continue;
          here++;
          bool ok = false;
          for (auto &d : list)
            for (float q : {1.2f, 4.f}) {
              const vec3 e = d.p - d.n * (d.z + q);
              float u, v;
              ok |= s.local(e.x, e.z, u, v);
            }
          open_ += ok;
          if (!ok && sample.size() < 90) sample += fmt(" (%.0f %.0f, %.0fx%.0f, %.0f)", s.cx, s.cz, s.hx * 2, s.hz * 2, s.yb - s.y0);
        }
        n += here, in += open_;
        if (here) fprintf(stderr, "%5.0f %5.0f: %3d of %3d %s\n", x, z, open_, here, sample.c_str());
      }
    fprintf(stderr, "houses %d, with a way in %d\n", n, in);
    _Exit(0);
  }
  if (!strcmp(argv[2], "lastdoors")) {  // doors put in afterwards (Kit::lastDoors), a dozen of them
    int n = 0;
    for (vec2 c : {vec2{160, -355}, vec2{-440, -600}, vec2{600, 0}, vec2{1120, 200}, vec2{-420, 420}, vec2{600, 940}}) {
      W.stream({c.x, 2, c.y}, {1, 0, 0}, true);
      int k = 0;
      for (auto &t : W.tile)
        if (t->state == Tile::LIVE)
          for (auto &d : t->doors)
            if (d.z > .09f && d.z < .11f && len(vec2{d.p.x, d.p.z} - c) < 160 && k < 2) {
              View v;
              v.eye = d.p + d.n * 5.5f + vec3{-d.n.z * 2.5f, 1.7f, d.n.x * 2.5f}, v.at = d.p + vec3{0, 1.6f, 0}, v.fov = 1.1f;
              gEnv.hour = 15;
              player.toFoot(d.p + d.n * 9.f, 0);
              for (int i = 0; i < 20; i++) game.advance(1 / 60.f), game.mix(), game.draw(v, 1 / 60.f, fb, w, h, 1), done();
              png(dir + "/ld" + std::to_string(n++) + ".png"), k++;
            }
    }
    _Exit(0);
  }
  if (!strcmp(argv[2], "sea")) {  // the river: from the bank, from the water and from below
    const struct { const char *name; vec3 eye, at; float hour, rain; } views[] = {
      {"bank", {-720, 3.2f, 60}, {-790, -2, 30}, 16, 0}, {"low", {-760, -1.1f, 40}, {-700, 1, 20}, 16, 0}, {"rain", {-760, .6f, 40}, {-700, 1, -20}, 13, 1}, {"dusk", {-900, 1.4f, 40}, {-400, 40, 0}, 18.6f, 0},
      {"night", {-760, 2, 40}, {-500, 30, 30}, 22, 0}, {"under", {-760, -4.6f, 40}, {-740, -4.2f, 34}, 14, 0}, {"window", {-760, -5.4f, 40}, {-757, -2, 38}, 14, 0}, {"half", {-760, -2.05f, 40}, {-720, -1.4f, 20}, 15, 0},
      {"high", {-700, 60, 60}, {-900, 0, 0}, 15, 0}, {"diver", {-752, -3.9f, 43}, {-757, -4.2f, 40}, 14, 0}};
    player.toFoot({-757, -4.6f, 40}, 0);
    W.stream({-757, 2, 40}, {0, 0, 1}, true);
    for (auto &k : views) {
      gEnv.hour = k.hour, gEnv.rain = gEnv.wet = k.rain, gSea = .32f + .6f * k.rain;
      View v;
      v.eye = k.eye, v.at = k.at, v.fov = 1.1f;
      for (int i = 0; i < 40; i++) {
        if (!strcmp(k.name, "diver") && i < 20) hero.p = {-757, -5.4f, 40}, hero.yaw = 1;
        game.in.down[K_X] = i < 20 && !strcmp(k.name, "diver"), game.in.down[K_UP] = !strcmp(k.name, "diver");
        game.advance(1 / 60.f), game.mix(), game.draw(v, 1 / 60.f, fb, w, h, 1), done();
      }
      png(dir + "/" + k.name + ".png");
    }
    fprintf(stderr, "mode %d diving %d sunk %.2f air %.2f\n", hero.mode, player.diving, player.sunk, hero.air);
    _Exit(0);
  }
  if (!strcmp(argv[2], "air")) {  // the airfield
    crafts.init();
    const struct { const char *name; vec3 eye, at; float hour; } views[] = {
      {"over", {-960, 90, 330}, {-1110, 0, 40}, 15}, {"run", {-1040, 3.7f, 425}, {-1040, 2, 200}, 15}, {"hangars", {-1100, 6, -100}, {-1165, 5, -160}, 15}, {"inside", {-1160, 4, -99}, {-1180, 3.6f, -118}, 15},
      {"tower", {-1128, 6, 36}, {-1150, 12, 10}, 15}, {"cab", {-1152.6f, 18.1f, 11.6f}, {-1130, 14, 0}, 15}, {"terminal", {-1130, 5, 92}, {-1165, 5, 62}, 15}, {"pads", {-1098, 7, 160}, {-1122, 2, 128}, 15},
      {"neck", {-1172, 5, 462}, {-1150, 4, 400}, 15}, {"gate", {-1178, 3.7f, 447}, {-1182, 3.2f, 440}, 15}, {"gate2", {-1172, 3.7f, 458}, {-1180, 3.2f, 440}, 15}, {"port", {-490, 1.8f, 940}, {-481, 1.4f, 945}, 15}, {"over-n", {-960, 60, 460}, {-1080, 0, 200}, 22}, {"hangars-n", {-1100, 6, -100}, {-1165, 5, -160}, 22}, {"tower-n", {-1122, 5, 40}, {-1150, 11, 10}, 22}};
    for (auto &k : views) {
      gEnv.hour = k.hour, gEnv.rain = gEnv.wet = 0;
      vec3 q{k.eye.x < -1006 ? k.eye.x : -1040, NJ_LOW, k.eye.z};
      player.toFoot(q, 0), W.stream(k.eye, {0, 0, 1}, true);
      View v;
      v.eye = k.eye, v.at = k.at, v.fov = .95f;
      for (int i = 0; i < 24; i++) game.advance(1 / 60.f), game.draw(v, 1 / 60.f, fb, w, h, 1), done();
      png(dir + "/" + k.name + ".png");
    }
    _Exit(0);
  }
  if (!strcmp(argv[2], "craft")) {  // boats, helicopters, aeroplanes: standing, then under way
    crafts.init();
    crafts.put(8, CK_HELI, {-490, CURB, 935}, .8f, rgb(0xe0e0dc)), crafts.put(9, CK_PLANE, {-495, CURB, 957}, 2.2f, rgb(0xc22a2a));
    const struct { const char *name; int i; vec3 from, at; float hour; } views[] = {
      {"heli", 6, {6.5f, 1.2f, 6.5f}, {-.8f, .2f, 0}, 16}, {"heli2", 6, {-9, 2.2f, -6.5f}, {-1, .3f, 0}, 16}, {"plane", 9, {6.5f, 1.4f, 5.5f}, {-.5f, .1f, 0}, 16}, {"plane2", 9, {-7.5f, 2.4f, -5}, {-1, .1f, 0}, 16},
      {"boat", 3, {-5.5f, 3.0f, 5.5f}, {0, .3f, 0}, 16}, {"boat2", 3, {5.5f, 2.2f, 4.5f}, {0, .3f, 0}, 16}, {"ski", 2, {2.8f, 1.5f, 2.6f}, {0, .2f, 0}, 16}, {"ski2", 2, {-2.6f, 1.7f, 2.4f}, {0, .2f, 0}, 16}, {"night", 6, {7, 1.2f, 7}, {-.8f, .2f, 0}, 22}};
    player.toFoot({-530, CURB, 955}, 0);
    W.stream({-530, 2, 948}, {0, 0, 1}, true);
    step(30);
    for (auto &k : views) {
      gEnv.hour = k.hour, gEnv.rain = gEnv.wet = 0;
      const Craft &c = crafts.c[k.i];
      View v;
      v.eye = c.p + qrot(c.q, k.from), v.at = c.p + qrot(c.q, k.at), v.fov = .95f;
      for (int i = 0; i < 24; i++) game.advance(1 / 60.f), game.draw(v, 1 / 60.f, fb, w, h, 1), done();
      png(dir + "/" + k.name + ".png");
    }
    gEnv.hour = 16.5f;
    const struct { const char *name; int i; vec3 p; float yaw, v; int cam, n; std::vector<int> keys; } rides[] = {
      {"go-ski", 2, {-760, WATER_Y, 500}, -1.2f, 14, 0, 150, {K_UP, K_RIGHT}}, {"go-ski-cab", 2, {-760, WATER_Y, 500}, -1.2f, 14, 2, 90, {K_UP}},
      {"go-boat", 3, {-760, WATER_Y, 500}, -1.2f, 16, 0, 170, {K_UP, K_LEFT}}, {"go-boat-cab", 3, {-760, WATER_Y, 500}, -1.2f, 16, 2, 90, {K_UP}}, {"go-boat-aim", 3, {-760, WATER_Y, 500}, -1.2f, 10, 0, 90, {K_UP, K_AIM}},
      {"go-heli", 6, {-560, 60, 600}, -.9f, 18, 0, 150, {K_UP}}, {"go-heli-cab", 6, {-560, 60, 600}, -.9f, 18, 2, 120, {K_UP}}, {"go-heli-low", 6, {-760, 2, 600}, -.9f, 0, 0, 120, {}},
      {"go-plane", 9, {-620, 120, 700}, -1.1f, 48, 0, 150, {K_RIGHT}}, {"go-plane-cab", 9, {-620, 120, 700}, -1.1f, 48, 2, 120, {}}};
    for (auto &k : rides) {
      Craft &c = crafts.c[k.i];
      if (hero.mode != PM_FOOT) player.toFoot({-530, CURB, 955}, 0);
      crafts.reset(k.i);
      W.stream({k.p.x, 2, k.p.z}, yawDir(k.yaw), true);
      c.p = k.p + vec3{0, c.s().cy, 0}, c.q = qaxis({0, 1, 0}, -k.yaw), c.v = yawDir(k.yaw) * k.v, c.on = true, c.rotor = 1, c.thr = .7f;
      player.aboardCraft(k.i), mcam.mode = k.cam;
      View v;
      for (int i = 0; i < k.n; i++) {
        for (int q : k.keys) game.in.down[q] = true;
        v = game.advance(1 / 60.f), game.mix();
        if (i > k.n - 12) game.draw(v, 1 / 60.f, fb, w, h, 1), done();
        for (int q : k.keys) game.in.down[q] = false;
      }
      fprintf(stderr, "%-12s v %.1f y %.1f thr %.2f touch %d hp %.2f mode %d\n", k.name, len(c.v), c.p.y, c.thr, c.touch, c.hp, hero.mode);
      png(dir + "/" + k.name + ".png");
    }
    _Exit(0);
  }
  if (!strcmp(argv[2], "hotel")) {  // the hall one can drive through
    const struct { const char *name; vec3 eye, at; float hour; } views[] = {
      {"front", {67, 1.8f, -1}, {67.6f, 2.6f, 14}, 15}, {"avenue", {86, 2.2f, 20}, {75, 2.4f, 27}, 15}, {"hall", {66.5f, 1.75f, 12.2f}, {68, 1.4f, 30}, 15}, {"desk", {68.5f, 1.7f, 22}, {61, 1.4f, 16.5f}, 15},
      {"seats", {71, 1.7f, 24}, {66, .9f, 32}, 15}, {"table", {70.6f, 1.7f, 34.8f}, {66, 1.1f, 42}, 15}, {"night", {66, 2, -2}, {68, 2.4f, 14}, 22}, {"out", {68, 1.7f, 26}, {80, 1.6f, 23}, 15}};
    player.toFoot({68, .2f, 14}, PI / 2);
    W.stream({68, 2, 14}, {0, 0, 1}, true);
    step(20);
    for (int i = 0; i < 400 && !rooms.ready(Hotel::mid()); i++) step(1), usleep(5000);
    for (auto &k : views) {
      gEnv.hour = k.hour, gEnv.rain = gEnv.wet = 0;
      View v;
      v.eye = k.eye, v.at = k.at, v.fov = 1.15f;
      for (int i = 0; i < 24; i++) game.advance(1 / 60.f), game.draw(v, 1 / 60.f, fb, w, h, 1), done();
      png(dir + "/" + k.name + ".png");
    }
    _Exit(0);
  }
  if (!strcmp(argv[2], "rooms")) {  // behind the doors: how many open, and one picture of every kind, by day and by night
    gEnv.hour = 15;
    std::map<char, std::vector<Kit::Door>> kind;
    auto picture = [&](std::string n) {
        for (int i = 0; i < 400 && !rooms.ready(indoors.at); i++) game.advance(1 / 60.f), rooms.update(indoors.at), usleep(5000);
        const plans::Plan &P = plans::ALL[indoors.plan];
        for (bool back : {false, true}) {
          View v;
          const mat4 F = indoors.frame();
          const float s = back ? -1.f : 1.f;
          v.eye = xform(F, {P.w * .38f * s, 1.65f, (P.d * .5f - .5f) * s}), v.at = xform(F, {-P.w * .12f * s, 1.05f, -P.d * .15f * s}), v.fov = 1.25f;
          for (int i = 0; i < 24; i++) game.advance(1 / 60.f), game.draw(v, 1 / 60.f, fb, w, h, 1), done();
          png(dir + "/" + n + (back ? "-b" : "") + ".png");
        }
    };
    int all = 0, opens = 0, upper = 0, uppers = 0;
    int place = 0;
    for (vec3 p : {vec3{-33, 0, -1}, vec3{75, 0, 60}, vec3{-200, 0, 100}, vec3{200, 0, 300}, vec3{300, 0, -400}, vec3{-100, 0, 900}}) {
      if (place++ > 1 && getenv("ROOMS")) break;
      player.toFoot(p, 0);
      W.stream(p, {1, 0, 0}, true);
      std::vector<Kit::Door> list;
      for (auto &t : W.tile)
        if (t->state == Tile::LIVE)
          for (auto &d : t->doors)
            if (len(flat(d.p - p)) < 160) list.push_back(d);
      const std::vector<Solid> before = W.sol;
      for (auto &d : list) {
        const bool ok = indoors.put(d, 0);
        all++, opens += ok;
        const size_t floors = indoors.lv.size();
        if (ok && kind[d.what].size() < 2) kind[d.what].push_back(d);
        if (!ok) {
          const int h = Indoors::host(d.p - d.n * (d.z + 1.2f) + vec3{0, 1.2f, 0});
          fprintf(stderr, "shut: %c at %.1f %.1f %.1f host %d %.1f x %.1f, %.1f high\n", d.what, d.p.x, d.p.y, d.p.z, h, h < 0 ? 0 : W.sol[h].hx * 2, h < 0 ? 0 : W.sol[h].hz * 2, h < 0 ? 0 : W.sol[h].yb - d.p.y);
        }
        if (floors > 1) uppers++, upper += indoors.put(d, (int)floors / 2);
      }
      indoors.clear();
      std::set<int> live;
      for (auto &c : W.cell) live.insert(c.begin(), c.end());
      for (int i : live)
        if (before[i].y0 != W.sol[i].y0 || before[i].yb != W.sol[i].yb) fprintf(stderr, "FAIL solid %zu was not put back\n", (size_t)i), _Exit(5);
    }
    fprintf(stderr, "doors %d, open %d; upper floors %d, open %d\n", all, opens, uppers, upper);
    if (const char *only = getenv("ROOMS")) {
      std::vector<Kit::Door> list;
      for (auto &q : kind) list.push_back(q.second[0]);
      for (int i = 0; i < plans::N; i++) {
        if (!strstr(only, plans::ALL[i].name) && strcmp(only, "all")) continue;
        indoors.want = i;
        for (auto &d : list) {
          player.toFoot(d.p + d.n, 0);
          W.stream(d.p, d.n, true);
          if (indoors.storeys(d), !indoors.put(d, 0)) continue;
          gInside = Indoors::ROOM, player.toFoot(indoors.entry(), 0), indoors.people();
          picture(plans::ALL[i].name);
          break;
        }
      }
      _Exit(0);
    }
    for (auto &q : kind)
      for (int up = 0; up < 2; up++) {
        const Kit::Door d = q.second[0];
        player.toFoot(d.p + d.n, 0);
        W.stream(d.p, d.n, true);
        indoors.go(d, 0);
        if (up && indoors.lv.size() < 2) continue;
        if (up) indoors.go(d, (int)indoors.lv.size() / 2);
        if (!indoors.on) continue;
        picture(std::string(1, q.first) + (q.first >= 'a' ? "" : "_") + (up ? "-up" : ""));
        const plans::Plan &P = plans::ALL[indoors.plan];
        fprintf(stderr, "%c %s: %s, floor %d of %d, windows %d, people %d\n", q.first, Indoors::name(d).c_str(), P.name, indoors.floor, (int)indoors.lv.size(), indoors.windows, (int)indoors.folk.size());
      }
    _Exit(0);
  }
  if (!strcmp(argv[2], "roof")) {  // rooftop bars by day and by night, and a ride in a lift
    int bars = 0, houses = 0, rode = 0;
    for (vec3 p : {vec3{75, 0, 60}, vec3{200, 0, 300}, vec3{300, 0, -400}, vec3{-200, 0, 100}, vec3{500, 0, 0}}) {
      player.toFoot(p, 0);
      W.stream(p, {1, 0, 0}, true);
      std::vector<Kit::Door> list;
      for (auto &t : W.tile)
        if (t->state == Tile::LIVE)
          for (auto &d : t->doors)
            if (len(flat(d.p - p)) < 130 && strchr("AOHL", d.what)) list.push_back(d);
      int here = 0;
      for (auto &d : list) {
        if (here > 1 || !indoors.put(d, 0) || indoors.lv.size() < 6) continue;
        houses++;
        if (!rode && indoors.floor == 0 && indoors.board(9)) {
          rode = 1;
          for (int i = 0; i < 400 && !rooms.ready(indoors.at); i++) indoors.ride.t = 0, game.advance(1 / 60.f), rooms.update(indoors.at), usleep(5000);
          for (int k = 0; k < 2; k++) {
            indoors.ride.to = 9, indoors.ride.t = k ? 2.6f : .3f, indoors.ride.open = k ? 0 : .8f;
            View v;
            v.eye = xform(indoors.frame(), {.2f, 1.65f, -.75f}), v.at = xform(indoors.frame(), {-.05f, 1.6f, 1}), v.fov = 1.35f;
            for (int i = 0; i < 20; i++) rooms.update(indoors.at), game.draw(v, 1 / 60.f, fb, w, h, 1), done();
            png(dir + "/lift-" + std::to_string(k) + ".png");
          }
          indoors.ride.to = -9;
          indoors.put(d, 0);
        }
        indoors.clear(), player.toFoot(d.p + d.n, 0);
        for (int i = 0; i < 40; i++) game.advance(1 / 60.f);
        indoors.put(d, 0), indoors.toRoof();
        const Kit::Head t = indoors.top;
        fprintf(stderr, "%s, %d floors: roof at %.1f %.1f %.1f%s\n", Indoors::name(d).c_str(), (int)indoors.lv.size(), hero.p.x, hero.p.y, hero.p.z, t.terrace ? ", with a bar" : ""), fprintf(stderr, "%d guests\n", (int)indoors.guests.size());
        if (!t.terrace) { indoors.offRoof(); continue; }
        here++;
        for (int k = 0; k < 3; k++) {
          gEnv.hour = k == 2 ? 21.5f : 16;
          View v;
          v.eye = k == 1 ? vec3{t.x0 + .5f, t.p.y + 1.75f, t.z0 + .6f} : vec3{t.x0 - 2.5f, t.p.y + 2.6f, t.z0 + 1.2f}, v.at = {t.x1 - 1.5f, t.p.y + 1.1f, t.z1 - 1.2f}, v.fov = 1.2f;
          for (int i = 0; i < 30; i++) game.advance(1 / 60.f), game.draw(v, 1 / 60.f, fb, w, h, 1), done();
          png(dir + "/bar" + std::to_string(bars) + "-" + std::to_string(k) + ".png");
        }
        bars++;
        indoors.offRoof();
      }
    }
    fprintf(stderr, "%d houses, %d rooftop bars\n", houses, bars);
    _Exit(0);
  }
  if (!strcmp(argv[2], "evening")) {  // the same two views at five moments: into the sunset over the river, and down the street away from it
    const vec3 at = hero.p + vec3{0, 1.7f, 0};
    const float H[] = {18.6f, 19.3f, 19.75f, 20.1f, 20.6f};
    for (int k = 0; k < 5; k++)
      for (int side = 0; side < 2; side++) {
        gEnv.hour = H[k];
        const vec3 sun = Env::orb(19.6f, 15), d = norm(vec3{sun.x, 0, sun.z}) * (side ? -1.f : 1.f);
        View v;
        v.eye = side ? at : vec3{-470, 6, 0}, v.at = v.eye + (side ? yawDir(hero.yaw) : d) * 10.f + vec3{0, .9f, 0}, v.fov = 1.f;
        if (!side) W.stream(v.eye, d, true); else W.stream(at, yawDir(hero.yaw), true);
        for (int i = 0; i < 24; i++) gEnv.rain = gEnv.wet = gEnv.fog = 0, gEnv.hour = H[k], game.draw(v, 1 / 60.f, fb, w, h, 1, false), done();
        png(dir + "/eve" + std::to_string(k) + (side ? "b.png" : "a.png"));
        if (!side) fprintf(stderr, "%.2f h: sun %.1f deg, night %.2f\n", H[k], asinf(Env::orb(H[k], 15).y) * 180 / PI, gEnv.night());
      }
    _Exit(0);
  }
  if (!strcmp(argv[2], "cars")) {  // every kind of vehicle from the same place: front and rear quarter. KIND=n for a single one, HOUR=22 for night
    const char *one = getenv("KIND");
    const float hour = getenv("HOUR") ? atof(getenv("HOUR")) : 15;
    for (int k = 0; k < VK_N; k++) {
      if (one && atoi(one) != k) continue;
      const vec3 at{-15.5f, .1f, 1.2f};
      for (auto &c : cars.v) if (c.on && len(flat(c.p - at)) < 12) c.on = false;
      const int id = cars.spawn(k, at, 0, VM_SIM);
      if (id < 0) continue;
      hero.p = at + vec3{-8.f, 0, -5.f};
      for (int i = 0; i < 20; i++) gEnv.hour = hour, gEnv.rain = gEnv.wet = 0, game.advance(1 / 60.f);
      const float L = cars.v[id].s().half.x, H = cars.v[id].s().half.y;
      for (int q = 0; q < 2; q++) {
        View v;
        v.at = cars.v[id].p + vec3{0, H * .75f, 0};
        v.eye = v.at + vec3{(q ? -1.f : 1.f) * L * 1.75f, .35f + H * .5f, L * 1.55f}, v.fov = .62f;
        for (int i = 0; i < 10; i++) gEnv.hour = hour, game.draw(v, 1 / 60.f, fb, w, h, 1, false), done();
        char n[64];
        snprintf(n, sizeof n, "/car%02d%c.png", k, q ? 'b' : 'a');
        png(dir + n);
      }
      cars.v[id].on = false;
    }
    return 0;
  }
  if (!strcmp(argv[2], "classic")) {
    // Hero showcase of the 1956 Stanier Classic in night rain (and daylight) on 47th Street
    const vec3 at{-15.5f, .1f, 1.2f};
    const int cid = cars.spawn(VK_CLASSIC, at, PI * .08f, VM_SIM, rgb(0xffcc12));
    if (cid >= 0) {
      cars.v[cid].engine = true;
      cars.v[cid].idle = 1.2f;
      cars.v[cid].lights = VL_HEAD;
      cars.v[cid].steer = .20f;
    }
    for (int i = 0; i < 20; i++) {
      gEnv.hour = 22; gEnv.rain = gEnv.wet = 1.f;
      if (cid >= 0) cars.v[cid].engine = true, cars.v[cid].idle = 1.2f, cars.v[cid].lights = VL_HEAD, cars.v[cid].steer = .20f;
      game.advance(1 / 60.f);
    }
    const vec3 cp = cid >= 0 ? cars.v[cid].p : at;
    const struct { const char *name; vec3 off, look; float hour, rain; } shots_[] = {
      {"classic-hero-rain",  { 3.35f, 1.10f,  4.05f}, { 0.25f, .78f, 0.0f}, 22, 1.f},
      {"classic-rear-rain",  {-3.45f, 1.15f,  3.80f}, {-0.20f, .78f, 0.0f}, 22, 1.f},
      {"classic-front-rain", { 4.25f, 0.94f,  2.15f}, { 1.10f, .62f, 0.0f}, 22, 1.f},
      {"classic-gta-rain", {5.83f, 1.28f, 4.65f}, {.754f, .776f, .24f}, 22, 1.f},  // the camera of the picture the car was measured from, in the car's own axes
      {"classic-gta-day",  {5.83f, 1.28f, 4.65f}, {.754f, .776f, .24f}, 15, 0.f},
      {"classic-gta-tail-night", {-3.07f, .57f, -1.42f}, {-2.43f, .838f, -.850f}, 22, 0.f},  // the camera of vorbild/heck.metal
      {"classic-gta-tail-day",   {-3.07f, .57f, -1.42f}, {-2.43f, .838f, -.850f}, 15, 0.f},
      {"classic-gta-tail-far",   {-5.6f, 1.35f, -3.0f}, {-1.9f, .75f, -.2f}, 22, 0.f},
      {"classic-rear-day",  {-4.2f, 1.25f, 2.9f}, {-1.9f, .70f, 0.4f}, 15, 0.f},
      {"classic-side-day",  {-.2f, 1.0f, 6.2f}, {-.2f, .75f, 0.f}, 15, 0.f},
      {"classic-hero-day",   { 3.35f, 1.10f,  4.05f}, { 0.25f, .78f, 0.0f}, 15, 0.f},
    };
    for (auto &k : shots_) {
      View v;
      v.eye = cp + k.off;
      v.at  = cp + k.look;
      v.fov = .82f;
      if (strstr(k.name, "gta")) {
        const float yaw = PI * .08f;
        auto own = [&](vec3 q) { return cp + vec3{cosf(yaw) * q.x - sinf(yaw) * q.z, q.y - .1f, sinf(yaw) * q.x + cosf(yaw) * q.z}; };
        v.eye = own(k.off), v.at = own(k.look), v.fov = strstr(k.name, "tail") ? .673f : .3482f;
      }
      hero.p = cp + vec3{-8.f, 0, -5.f};
      gEnv.hour = k.hour; gEnv.rain = gEnv.wet = k.rain;
      if (cid >= 0) cars.v[cid].engine = (k.hour > 18), cars.v[cid].lights = (k.hour > 18 ? VL_HEAD : 0) | (strstr(k.name, "tail") ? VL_BRAKE : 0), cars.v[cid].idle = 1.2f, cars.v[cid].steer = .20f;
      game.advance(1 / 60.f);
      for (int i = 0; i < 12; i++) {
        gEnv.hour = k.hour; gEnv.rain = gEnv.wet = k.rain;
        game.draw(v, 1 / 60.f, fb, w, h, 1, false);
        done();
      }
      png(dir + "/" + k.name + ".png");
    }
    _Exit(0);
  }
  if (!strcmp(argv[2], "street")) {
    // Same corner and weather for a side-by-side comparison of street materials.
    const struct { const char *name; vec3 eye, at; } views[] = {
      {"shop", {-29,1.58f,-3.6f}, {-23,1.84f,-10}},
      {"car", {-30,1.1f,-1.7f}, {-35,1.12f,-5}},
      {"block", {-39,1.65f,2}, {-18,2.4f,-7}},
      {"can", {-35.9f,1.45f,-5.2f}, {-37.3f,.55f,-6.8f}},
      {"hydrant", {8.7f,1.35f,-5.5f}, {10,.5f,-6.7f}},
      {"inside", {.5f,1.62f,-12.9f}, {2.6f,1.5f,-4}},
      {"couch", {24.2f,1.55f,4.6f}, {25.4f,.5f,7.05f}},
      {"bench", {-6.6f,1.5f,17.6f}, {-4.2f,.45f,19.5f}},
      {"wall", {-45,1.65f,-3}, {-60,2.6f,-9.6f}},
      {"window", {-16,1.6f,-5.2f}, {-16.6f,1.3f,-10}},
      {"toys", {-23.5f,1.6f,-4.6f}, {-24.5f,1.35f,-10}},
      {"sky", {-33,1.6f,0}, {-20,9.f,6}},
      {"sky2", {-33,40,0}, {-60,46.f,20}},
      {"decks", {10.5f,1.6f,-6}, {10.5f,1.35f,-10}},
      {"cloth", {-68.5f,1.6f,6}, {-68.5f,1.35f,11}},
    };
    for (bool rain : {false,true}) {
      gEnv.hour = rain ? 22 : 15;
      for (auto &k : views) {
        View v;
        v.eye = k.eye; v.at = k.at; v.fov = 1.05f;
        for (int i=0;i<8;i++) {
          gEnv.rain = gEnv.wet = rain ? 1.f : 0.f;
          game.advance(1 / 60.f);
          game.draw(v, 1 / 60.f, fb, w, h, 1);
          done();
        }
        png(dir + "/" + k.name + (rain ? "-rain.png" : ".png"));
      }
    }
    const int kinds[] = {VK_SEDAN, VK_COMPACT, VK_CAB, VK_POLICE, VK_LIMO, VK_SPORT, VK_MUSCLE, VK_SUV, VK_VAN};
    for (int q = 0; q < 9; q++) {  // the flanks of the plain cars
      const vec3 at{q < 4 ? -30.f + q * 9 : -48.f - (q - 4) * 12, .1f, 1.5f};
      const int id = cars.spawn(kinds[q], at, 0, VM_SIM);
      cars.v[id].driver = DR_NONE;
      View v;
      gEnv.hour = 15, gEnv.rain = gEnv.wet = 0;
      v.at = at + vec3{-.3f, .55f, 0}, v.eye = at + vec3{-1.6f, 1.25f, -4.3f}, v.fov = 1.05f;
      for (int i = 0; i < 40; i++) game.advance(1 / 60.f);
      for (int i = 0; i < 8; i++) game.advance(1 / 60.f), game.draw(v, 1 / 60.f, fb, w, h, 1), done();
      png(dir + "/flank" + std::to_string(q) + ".png");
    }
    W.stream({420, 2, 0}, {1, 0, 0}, true);
    std::vector<Light> glow;  // shop windows of the ordinary streets, whose shelves the shader draws
    for (auto &t : W.tile)
      if (t)
        for (auto &l : t->lights)
          if (l.cone == Kit::SHOP_CONE) glow.push_back(l);
    fprintf(stderr, "%zu shop windows\n", glow.size());
    for (size_t q = 0; q < 6 && glow.size(); q++) {
      const Light &l = glow[q * glow.size() / 6];
      const vec3 out = norm(flat(l.d));
      View v;
      gEnv.hour = 15, gEnv.rain = gEnv.wet = 0;
      v.at = l.p + vec3{0, -1.1f, 0}, v.eye = v.at + out * 2.8f + vec3{0, .2f, 0}, v.fov = 1.05f;
      for (int i = 0; i < 8; i++) game.advance(1 / 60.f), game.draw(v, 1 / 60.f, fb, w, h, 1), done();
      png(dir + "/lite" + std::to_string(q) + ".png");
    }
    int seen = 0;
    for (vec3 q : {vec3{-300, 0, -300}, vec3{-150, 0, 330}, vec3{800, 0, -300}, vec3{300, 0, 300}}) {  // tables in front of a restaurant, wherever one stands
      W.stream(q, {0, 0, -1}, true);
      const Prop *b = nullptr;
      for (const Prop &e : W.props)
        if (e.kind == PR_BISTRO && (!b || len(e.p - q) < len(b->p - q))) b = &e;
      if (!b) continue;
      const vec3 d = yawDir(b->yaw), p = b->p;
      vec3 o{-d.z, 0, d.x}, probe = p + o * 2.2f, n;
      if (W.collide(probe, .4f, .3f, 1.7f, n)) o = o * -1.f;
      View v;
      gEnv.hour = 15, gEnv.rain = gEnv.wet = 0;
      v.eye = p - d * 5.f + o * 1.9f + vec3{0, 1.6f, 0}, v.at = p + d * 3.f + vec3{0, .8f, 0}, v.fov = 1.05f;
      player.toFoot(p - d * 9.f + o * 3.f, 0);
      for (int i = 0; i < 40; i++) game.advance(1 / 60.f), game.draw(v, 1 / 60.f, fb, w, h, 1), done();
      png(dir + "/cafe" + std::to_string(seen++) + ".png");
    }
    for (int k = 0; k < 4; k++) {  // bark close by: a street tree (0), trunks in the wood (1), the same wood with the head in a bush (2, 3)
      const vec3 near_ = k > 1 ? vec3{-1691, 0, 927} : k ? vec3{-1493, 0, 1055} : vec3{-24, 0, 42.8f};
      W.stream({near_.x, 30, near_.z}, {0, 0, -1}, true);
      View v;
      gEnv.hour = 15, gEnv.rain = gEnv.wet = 0;
      const float y = k ? terrainY(near_.x, near_.z) : W.ground(near_.x, near_.z, 3).y;
      vec3 at_ = {near_.x, y, near_.z};
      if (k == 1) {
        float best = 1e9f;
        for (const Solid &s : W.sol)
          if (s.t == SOL_CYL && s.surf == SF_WOOD)
            if (const float d = len(vec2{s.cx - at_.x, s.cz - at_.z}); d < best) best = d, v.at = {s.cx, terrainY(s.cx, s.cz), s.cz};
        at_ = v.at;
      }
      player.toFoot(at_ + vec3{9, 0, 9}, 0);
      v.at = at_ + vec3{0, k > 1 ? .8f : 1.f, 0}, v.eye = at_ + vec3{1.5f, k > 1 ? .9f : 1.5f, 1.7f}, v.fov = 1.05f;
      if (k > 1) v.eye = at_ + vec3{1.2f + (k - 2) * 1.6f, 1.f, 0}, v.at = v.eye + vec3{1.f, -.1f, .45f};
      for (int i = 0; i < 40; i++) game.advance(1 / 60.f), game.draw(v, 1 / 60.f, fb, w, h, 1), done();
      png(dir + "/bark" + std::to_string(k) + ".png");
    }
    W.stream({760, 2, -872}, {0, 0, -1}, true);  // a lantern of the park, wherever the nearest one stands
    vec3 at{};
    for (auto &e : W.emit)
      if (e.kind == 5 && len(e.p - vec3{760, 2, -872}) < len(at - vec3{760, 2, -872})) at = e.p;
    fprintf(stderr, "lantern at %.1f %.1f %.1f\n", at.x, at.y, at.z);
    for (bool night : {false, true}) {
      View v;
      gEnv.hour = night ? 22 : 15, gEnv.rain = gEnv.wet = 0;
      v.at = at + vec3{0, -1.2f, 0}, v.eye = at + vec3{2.6f, -1.7f, 3.4f}, v.fov = 1.05f;
      player.toFoot(v.eye + vec3{4, -1.6f, 4}, 0);
      for (int i = 0; i < 40; i++) game.advance(1 / 60.f), game.draw(v, 1 / 60.f, fb, w, h, 1), done();
      png(dir + (night ? "/lantern-night.png" : "/lantern.png"));
    }
    {  // the jets: on the deck of the carrier and on the airfield
      gEnv.hour = 15;
      const vec3 K[2][2] = {{{-540, 18.5f, 43}, {-524, 16, 56}}, {{-1112, 4.6f, -50}, {-1128, 3.6f, -66}}};
      for (int i = 0; i < 2; i++) {
        View v;
        v.eye = K[i][0], v.at = K[i][1], v.fov = 1.05f;
        W.stream(v.eye, {0, 0, 1}, true), player.toFoot(v.eye + vec3{0, 1, 0} - norm(v.at - v.eye) * 3.f, 0);
        for (int n = 0; n < 40; n++) game.advance(1 / 60.f), game.draw(v, 1 / 60.f, fb, w, h, 1), done();
        png(dir + "/jet" + std::to_string(i) + ".png");
      }
    }
    _Exit(0);
  }
  if (!bench) {
    static const struct { const char *n; float hour, rain, fog; } K[] = {{"day", 15, 0, 0}, {"dusk", 19.9f, 0, 0}, {"night", 22.5f, 0, 0}, {"night-rain", 22, 1, 0}, {"fog", 9, 0, 1}};
    for (auto &k : K) {
      gEnv.hour = k.hour;
      for (int i = 0; i < 20; i++) gEnv.rain = gEnv.wet = k.rain, gEnv.fog = k.fog, step(1);
      png(dir + "/" + k.n + ".png");
    }
    game.in.hit[K_PAUSE] = true;
    step(30);
    png(dir + "/pause.png");
    front.openMap(true);
    step(30);
    png(dir + "/map.png");
    _Exit(0);
  }
  if (country) gEnv.hour = 15, W.stream({Ridge::route(2, 0).x, 40, Ridge::gate}, {0, 0, -30}, true);
  const bool woods = country && getenv("WOODS");  // on foot through the level woods instead
  if (woods) W.stream({-1880, 40, 950}, {8, 0, 0}, true);
  const bool hamlet = country && getenv("HAMLET");  // along the street of the small map, its first house in ruins
  if (hamlet) {
    block.start();
    for (int k = 0; k < 5; k++) player.detonate({Hamlet::CX - 47 + k * 1.6f, NJ_Y + 1.2f, Hamlet::CZ - 6.5f}, 1);
  }
  if (country && getenv("SCAN")) {
    const vec2 p = Ridge::route(2, 120), n = Ridge::route(2, 132);
    View v;
    v.eye = {p.x, terrainY(p.x, p.y) + 1.5f, p.y}, v.at = {n.x, terrainY(n.x, n.y) + 1.3f, n.y}, v.fov = 1.2f;
    hero.p = v.eye;
    for (int i = 0; i < 90; i++) game.advance(1 / 60.f), game.draw(v, 1 / 60.f, fb, w, h, 1), done();
    png(getenv("SCAN"));  // SCAN=picture.png: a fixed view into the wood, timed again without one part of the picture after another (Renderer::skip)
    for (int k : {0, 1, 2, 4, 8, 16, 32, 128, 256, 511, 0}) {
      R.skip = k;
      std::vector<double> t;
      for (int i = 0; i < 40; i++) {
        game.advance(1 / 60.f);
        const double a = ms();
        game.draw(v, 1 / 60.f, fb, w, h, 1), glFinish();
        if (i > 9) t.push_back(ms() - a);
        done();
      }
      std::sort(t.begin(), t.end());
      fprintf(stderr, "without %3d: %.1f ms\n", k, t[15]);
    }
    _Exit(0);
  }
  // RIDE=sea: by boat down the river; RIDE=air: along the runway on the ground; RIDE=fly: over the airfield and out over the water
  const std::string ride_ = getenv("RIDE") ? getenv("RIDE") : "";
  auto rideAt = [&](int i) {
    const float u = std::max(0, i) / 60.f;
    if (ride_ == "bridge") return vec3{-120 - u * 40, BR_YM + 1.7f, BR_Z + 4};
    if (ride_ == "lot") return vec3{-625 + u * 14, CURB + 1.7f, 634};  // through the tow pound, full of cars
    if (ride_ == "roof") return vec3{-60 + u * 6, 62, 6};
    if (ride_ == "hotel") return vec3{67.5f + 2.5f * sinf(u * .8f), Hotel::Y + 1.65f, 40 - u * 3.2f};
    if (ride_ == "dash" || ride_ == "boom") return vec3{avX(A10), 1.7f, stZ(44) - u * (ride_ == "dash" ? 45 : 2)};  // up the avenue as fast as a car goes
    return ride_ == "sea" ? vec3{-700, 1.9f, 300 - u * 26} : ride_ == "air" ? vec3{AIR_RUN, NJ_LOW + 1.7f, AIR_Z1 - 30 - u * 45} : vec3{AIR_RUN + u * 20, 90, AIR_Z1 + 150 - u * 65};
  };
  // RIDE=ski, plane, heli: he really drives one, with its spray, its sound and the game's own camera
  const int craft = ride_ == "ski" ? CK_JETSKI : ride_ == "plane" ? CK_PLANE : ride_ == "heli" ? CK_HELI : ride_ == "jet" ? CK_JET : -1;  // jet: low over the whole town, as fast as anything gets
  const bool hunt = ride_ == "chase";  // he drives up the avenue with six police cars behind him
  int hunted = -1;
  auto flee = [&] {
    const vec3 at{avX(A10), .02f, stZ(44)};
    W.stream(at, {0, 0, -1}, true);
    player.toFoot(at, -PI / 2);
    for (int i = 0; i < 6; i++) game.advance(1 / 60.f);
    hunted = cars.spawn(VK_CIVIC, at, -PI / 2);
    if (hunted < 0) fprintf(stderr, "no car for the chase\n"), _Exit(1);
    player.enter(hunted);
    auto &c = cars.v[hunted];
    c.v = c.fwd() * 16.f;
    for (float &o : c.wv) o = 16.f / c.s().wheelR;
    for (int i = 0; i < 6; i++) police.unit(VK_POLICE, at + vec3{(i % 2) * 3.4f - 1.7f, 0, 14 + i / 2 * 8.f}, -PI / 2, 2, Squad::CHASE);
  };
  auto aboard = [&] {
    const vec3 at = craft == CK_JET ? vec3{avX(A10), 110, 620} : craft == CK_JETSKI ? vec3{-700, WATER_Y + 1, 300} : vec3{AIR_RUN, NJ_LOW + 60, AIR_Z1 + 100};
    if (crafts.mine >= 0) crafts.mine = -1;
    W.stream(at, {0, 0, -1}, true);
    crafts.put(9, craft, at, -PI / 2, {1, 1, 1});
    Craft &c = crafts.c[9];
    c.on = true, c.rotor = c.thr = 1, c.v = {0, 0, craft == CK_PLANE ? -45.f : craft == CK_JET ? -80.f : craft == CK_HELI ? -25.f : -10.f};
    player.aboardCraft(9);
  };
  if (!ride_.empty() && craft < 0 && !hunt) W.stream(rideAt(0), {0, 0, -1}, true);
  if (getenv("SKIP")) R.skip = atoi(getenv("SKIP"));  // without these parts of the picture (Renderer::skip)
  int ver0 = 0;
  for (int pass = 0; pass < 2; pass++) {
    std::vector<double> cpu, all, gpu;
    int captures=R.cityProbe.updates;
    gEnv.hour = pass ? 22 : 15;
    gEnv.rain = gEnv.wet = pass;
    if (craft >= 0) aboard();
    if (hunt) flee();
    if (ride_ == "dash" || ride_ == "boom") W.stream(rideAt(0), {0, 0, -1}, true);  // the second time from the start again
    for (int i = -60; i < 420; i++) {
      gEnv.rain = gEnv.wet = pass;
      if (craft >= 0) game.in.down[K_UP] = craft < CK_PLANE, game.in.down[K_OLLIE] = craft >= CK_PLANE;
      if (hunt) {
        const auto &c = cars.v[hunted];
        const float e = c.p.x - avX(A10) + c.fwd().x * 10;
        hero.heat = 5, hero.hp = 100;
        game.in.down[K_UP] = true, game.in.down[K_LEFT] = e > .35f, game.in.down[K_RIGHT] = e < -.35f;
      }
      if (ride_ == "boom" && i >= 0 && i % 70 == 20) player.detonate(rideAt(i) + vec3{(i % 3 - 1) * 4.f, -1.2f, -16}, 1);
      const double a = ms();
      View v = game.advance(1 / 60.f);
      const double a2 = ms();
      const int ver = W.version;
      game.mix();
      const float x = -60 + std::max(0, i) * .16f;
      if (craft < 0 && !hunt) {
        v = View();
        v.eye = {x, 1.7f, 6};
        v.at = v.eye + vec3{1, -.02f, .25f * sinf(i * .012f)};
        v.fov = 1.2f;
      }
      if (country) {
        const float u = std::max(0, i) * .5f * .62f;
        const vec2 p = Ridge::route(2, u), n = Ridge::route(2, u + 12);
        v.eye = {p.x, terrainY(p.x, p.y) + 1.5f, p.y}, v.at = {n.x, terrainY(n.x, n.y) + 1.3f, n.y};
        hero.p = v.eye - vec3{0, 1.5f, 0};
      }
      if (woods) {
        v.eye = {-1880 + std::max(0, i) * .12f, 41.65f, 950}, v.at = v.eye + vec3{1, -.05f, .3f * sinf(i * .012f)};
        hero.p = v.eye - vec3{0, 1.65f, 0};
      }
      if (hamlet) {
        v.eye = {Hamlet::CX - 70 + std::max(0, i) * .12f, NJ_Y + 1.65f, Hamlet::CZ}, v.at = v.eye + vec3{1, 0, .3f * sinf(i * .012f)};
        hero.p = v.eye - vec3{0, 1.65f, 0}, hero.hp = 1;
      }
      if (!ride_.empty() && craft < 0 && !hunt) {
        v.eye = rideAt(i), v.at = v.eye + vec3{.35f * sinf(i * .012f), ride_ == "fly" ? -.25f : -.02f, -1};
        hero.p = v.eye - vec3{0, 1.6f, 0}, hero.v = {0, 0, 0};
      }
      if (getenv("CROWD")) {  // fourteen people right in front of the camera
        const vec3 f = norm(flat(v.at - v.eye)), g{-f.z, 0, f.x};
        for (int k = 0; k < 14; k++) {
          auto &n = life.npc[k];
          const vec3 at = v.eye + f * (1.6f + (k / 5) * 1.1f) + g * ((k % 5 - 2) * .62f + (k / 5 & 1) * .3f);
          if (i == -1 || !n.on) { Rng g(300 + k * 7); n.look = citizenLook(g), n.lk = gWardrobe.put(n.look); }
          n.on = true, n.mode = Life::M_STAND, n.hp = 1, n.rag = -1, n.v = {0, 0, 0}, n.p = {at.x, W.ground(at.x, at.z, v.eye.y).y, at.z}, n.yaw = atan2f(-f.z, -f.x);
        }
      }
      game.draw(v, 1 / 60.f, fb, w, h, front.sceneScale(w));
      if (getenv("COUNT") && i >= 0 && i % 120 == 60 && !pass) {  // where the triangles are: the picture, then the three shadow maps that are redrawn
        const mat4 VP = mPersp(v.fov, (float)w / h, R.nearZ, R.farZ) * mLook(v.eye, v.at, v.up);
        const float px = 2 * tanf(v.fov * .5f) / R.H * 1.6f, SR[3] = {12, 48, 175};
        for (int m = 0; m < 4; m++) {
          if (m) R.see(Cull(R.fr.sh[m - 1], false), R.statics, {}, 0, SR[m - 1] / R.SM * 3);
          else R.see(Cull(VP, true), R.statics, v.eye, px);
          fprintf(stderr, "%d:%d  triangles k:", i, m);
          for (int f = 0; f < FM_N; f++) {
            long n = 0;
            for (auto &r : R.runs[f]) n += r.n / 3;
            fprintf(stderr, " %ld", n / 1000);
          }
          fprintf(stderr, "\n");
        }
      }
      const double b = ms();
      if (i >= 0 && b - a > 6) fprintf(stderr, "slow %d: advance %.1f, draw %.1f, tiles %d -> %d\n", i, a2 - a, b - a2, ver0, W.version);
      ver0 = W.version, (void)ver;
      glFinish();
      const double c = ms();
      done();
      if (i >= 0) cpu.push_back(b - a), all.push_back(c - a), gpu.push_back(R.gpuMs);
    }
    auto q = [](std::vector<double> &v, double k) { std::sort(v.begin(), v.end()); return v[(size_t)(k * (v.size() - 1))]; };
    {  // stutter is in the worst pictures, not in the median
      std::vector<int> k(all.size());
      for (int i = 0; i < (int)k.size(); i++) k[i] = i;
      std::sort(k.begin(), k.end(), [&](int a, int b) { return all[a] > all[b]; });
      fprintf(stderr, "worst pictures %.1f ms, over 16.7 ms: %d of %d ", all[k[0]], (int)std::count_if(all.begin(), all.end(), [](double x) { return x > 16.7; }), (int)all.size());
      for (int i = 0; i < 5; i++) fprintf(stderr, " %d:%.1f=cpu %.1f gpu %.1f", k[i], all[k[i]], cpu[k[i]], gpu[k[i]]);
      fprintf(stderr, "\n");
    }
    if (getenv("PIC")) png(std::string(getenv("PIC")) + "/" + (ride_.empty() ? "bench" : ride_) + (pass ? "-night.png" : ".png"));
    fprintf(stderr, "city faces updated %d\n",R.cityProbe.updates-captures);
    fprintf(stderr, "%s %s %dx%d  CPU %.2f / %.2f   GPU %.2f / %.2f   whole %.2f / %.2f   (median / 95%%, ms)\n", argv[1], pass ? "night rain" : "afternoon", R.W, R.H, q(cpu, .5), q(cpu, .95), q(gpu, .5), q(gpu, .95), q(all, .5), q(all, .95));
  }
  _Exit(0);
}
#endif
