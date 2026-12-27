// make build/smg && mkdir -p out && build/smg [film]
// Off-screen Metal capture with the real input, shot, model and reload paths.
// No HUD on stills. In film mode stream RGBX (bottom-up) on fd 3, 1280x720 at 60 Hz,
// and save interleaved stereo effects at 44100 Hz in build/mp.f32.
#define LOOK_LIBRARY
#include "look.cpp"
#include <cassert>
int main(int argc, char **argv) {
  const bool film = argc > 1 && !strcmp(argv[1], "film");
  w = film ? 1280 : 1920;
  h = w * 9 / 16;
  boot(true);
  struct Close { ~Close() { W.shut(); } } close;
  saves.off = true;
  front.setQuality(getenv("LOW") ? 0 : 3);
  game.in.hit[K_OK] = true;
  step(2);
  fps.on = true;
  R.lite = false;
  R.shutter = 0;
  gEnv.rate = 0;
  gEnv.hour = 15;
  front.sky = 1;
  player.toFoot({-33,0,-1},0);
  mcam.yaw = mcam.pitch = 0;
  quick = true;
  step(45);
  for (auto &n : life.npc) n.on = false;
  hero.weapon = WP_SMG;
  hero.has[WP_SMG] = true;
  hero.ammo[WP_SMG] = 100;
  fps.mag[WP_SMG] = 30;
  step(75);
  auto &fit = viewmodel.fit[WP_SMG];
  assert(fps.active() && fit[0].done && fit[1].done);
  FILE *stream = film ? fdopen(3, "wb") : nullptr;
  FILE *sound = film ? fopen("build/mp.f32", "wb") : nullptr;
  assert(!film || (stream && sound));
  if (film) snd.music = false;
  std::vector<uint8_t> pixels(size_t(w)*h*4);
  auto frame = [&](const char *name = nullptr) {
    if (!name && !film) { step(1); return; }
    const float dt = 1/60.f;
    const auto v = game.advance(dt);
    game.mix();
    game.draw(v,dt,fb,w,h,1,false);
    if (film) {
      ui.begin(w,h);
      viewmodel.hairs(v);
      ui.flush(fb,w,h);
    }
    done();
    if (film) {
      // Offline sound effects only. A silent scene excludes the radio and
      // title track without dropping the events submitted by game.mix().
      snd.post.put() = {};
      snd.post.send();
      constexpr int samples = 44100 / 60;
      float l[samples], r[samples], stereo[samples*2];
      snd.render(l,r,samples);
      for (int i = 0; i < samples; ++i) {
        stereo[2*i] = l[i];
        stereo[2*i+1] = r[i];
      }
      if (fwrite(stereo,sizeof(float),2*samples,sound) != 2*samples) exit(4);
      glBindFramebuffer(GL_FRAMEBUFFER,fb);
      glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());
      const size_t count = fwrite(pixels.data(),1,pixels.size(),stream);
      if (count != pixels.size()) exit(3);
    } else png(std::string("out/mp-")+name+".png");
  };
  auto advance = [&](int n) { while (n-- > 0) frame(); };
  auto press = [&](int k) { game.in.hit[k] = game.in.down[k] = true; };
  advance(film ? 40 : 4);
  frame("ready");
  if (!film) {
    viewmodel.orbitAt={.39f,-.12f,.09f};
    viewmodel.orbitZoom=.87f;
    viewmodel.orbit={1.30f,.24f}; frame("side");
    viewmodel.orbit={-1.30f,.22f}; frame("reverse");
    viewmodel.orbit={}; viewmodel.orbitZoom=1;
  }
  press(K_AIM);
  advance(36); frame("ads");
  assert(player.aimW > .98f);
  const unsigned spent = viewmodel.nextBrass;
  press(K_FIRE);
  frame("shot"); advance(22);
  game.in.down[K_FIRE] = false;
  advance(21);
  game.in.down[K_AIM] = false;
  advance(24);
  const int count = 30 - fps.mag[WP_SMG];
  assert(count == 6 && viewmodel.nextBrass-spent == count && hero.ammo[WP_SMG] == 100-count);
  press(K_FIRE); frame("flash"); advance(6);
  game.in.down[K_FIRE] = false;
  advance(23);
  auto reload = [&](bool dry) {
    const int total = hero.ammo[WP_SMG];
    const int old = fps.mag[WP_SMG];
    game.in.hit[K_RESET] = true;
    frame();
    assert(fps.reloadT > 0 && fps.dry == dry);
    int last = 0;
    for (int i = 1; fps.reloadT > 0; ++i) {
      assert(i < 150 && hero.ammo[WP_SMG] == total);
      const float phase = fps.reloadU();
      assert(fps.mag[WP_SMG] == (phase >= .60f ? 30 : old));
      const int mark = phase >= .8f ? 4 : phase >= .53f ? 3 : phase >= .39f ? 2 : phase >= .22f ? 1 : 0;
      frame(mark == last || !dry ? nullptr : mark == 4 ? "handle" : mark == 3 ? "insert" : mark == 2 ? "fetch" : "release");
      last = mark;
    }
    assert(fps.mag[WP_SMG] == 30 && hero.ammo[WP_SMG] == total);
    assert(fit[2].done && fit[2].inside < .004f && fabsf(fit[2].away) < .004f);
    fprintf(stderr,"MP %s reload, hand %.2f / %.2f mm, %d rounds total\n",dry?"empty":"partial",fit[2].inside*1000,fit[2].away*1000,total);
  };
  reload(false);
  advance(30);
  // Start the next take with two rounds left to exercise an empty reload.
  fps.mag[WP_SMG] = 2;
  press(K_FIRE); advance(7);
  game.in.down[K_FIRE] = false;
  advance(18);
  assert(fps.mag[WP_SMG] == 0);
  reload(true);
  advance(40);
  if (stream) fclose(stream);
  if (sound) fclose(sound);
}
