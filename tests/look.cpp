// Draws the game without a window, through OpenGL or Metal. Never reads or writes the saved game.
//   look gl|metal shots DIR [w h]     the same places, hours and weather as PNG files
//   look gl|metal bench [w h]         the same camera ride along a street, times in milliseconds
#define GAME_TEST
#include "../gridlock.cpp"
#include <ImageIO/ImageIO.h>
static double ms() { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
static GLuint fb, rb;
static int w = 1920, h = 1080;
static void png(const std::string &name) {
  std::vector<uint8_t> p((size_t)w * h * 4), q(p.size());
  glBindFramebuffer(GL_FRAMEBUFFER, fb);
  glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, p.data());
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
      viewmodel.draw(game.shown, v, true, 1 / 60.f);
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
  if (getenv("PLAIN")) R.smooth_ = R.touch = false, R.shutter = 0;  // for comparing: without smoothing over time, motion blur and short shadows
  player.toFoot({-33, 0, -1}, 0);
  gEnv.rate = 0;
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
    _Exit(0);
  }
  if (!bench) {
    static const struct { const char *n; float hour, rain, fog; } K[] = {{"day", 15, 0, 0}, {"dusk", 19.2f, 0, 0}, {"night", 22.5f, 0, 0}, {"night-rain", 22, 1, 0}, {"fog", 9, 0, 1}};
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
  for (int pass = 0; pass < 2; pass++) {
    std::vector<double> cpu, all, gpu;
    int captures=R.cityProbe.updates;
    gEnv.hour = pass ? 22 : 15;
    gEnv.rain = gEnv.wet = pass;
    for (int i = -60; i < 420; i++) {
      gEnv.rain = gEnv.wet = pass;
      const double a = ms();
      View v = game.advance(1 / 60.f);
      game.mix();
      const float x = -60 + std::max(0, i) * .16f;
      v = View();
      v.eye = {x, 1.7f, 6};
      v.at = v.eye + vec3{1, -.02f, .25f * sinf(i * .012f)};
      v.fov = 1.2f;
      if (country) {
        const float u = std::max(0, i) * .5f * .62f;
        const vec2 p = Ridge::route(2, u), n = Ridge::route(2, u + 12);
        v.eye = {p.x, terrainY(p.x, p.y) + 1.5f, p.y}, v.at = {n.x, terrainY(n.x, n.y) + 1.3f, n.y};
        hero.p = v.eye - vec3{0, 1.5f, 0};
      }
      game.draw(v, 1 / 60.f, fb, w, h, front.sceneScale(w));
      if (country && getenv("COUNT") && i >= 0 && i % 120 == 60 && !pass) {  // where the triangles are: the picture, then the three shadow maps that are redrawn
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
      glFinish();
      const double c = ms();
      done();
      if (i >= 0) cpu.push_back(b - a), all.push_back(c - a), gpu.push_back(R.gpuMs);
    }
    auto q = [](std::vector<double> &v, double k) { std::sort(v.begin(), v.end()); return v[(size_t)(k * (v.size() - 1))]; };
    fprintf(stderr, "city faces updated %d\n",R.cityProbe.updates-captures);
    fprintf(stderr, "%s %s %dx%d  CPU %.2f / %.2f   GPU %.2f / %.2f   whole %.2f / %.2f   (median / 95%%, ms)\n", argv[1], pass ? "night rain" : "afternoon", R.W, R.H, q(cpu, .5), q(cpu, .95), q(gpu, .5), q(gpu, .95), q(all, .5), q(all, .95));
  }
  _Exit(0);
}
#endif
