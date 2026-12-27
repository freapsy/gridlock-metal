// make build/arsenal && build/arsenal [film|refs]
// Real first-person input, sounds and Metal frames, fd 3 for film (see smg.cpp).
// "refs" renders the hand study at native 2560 x 1440 to build/refs.
#define LOOK_LIBRARY
#include "look.cpp"
#include <cassert>
#include <filesystem>
int main(int argc, char **argv) {
  const bool film = argc > 1 && !strcmp(argv[1], "film");
  const bool refs = argc > 1 && !strcmp(argv[1], "refs");
  w = refs ? 2560 : 1280;
  h = w * 9 / 16;
  boot(true);
  struct Close { ~Close() { W.shut(); } } close;
  saves.off = true;
  front.setQuality(getenv("LOW") ? 0 : 3);
  game.in.hit[K_OK] = true;
  gStory = false; step(2); missions.cur=-1;
  // Keep the camera available through the whole sequence. An arrest
  // during the last reload would turn off the first-person view.
  police.off = true;
  police.clear();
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
  const std::string dir = refs ? "build/refs/" : getenv("LOW") ? "build/low/" : "build/final/";
  if (!film) std::filesystem::create_directories(dir);
  const char *names[] = {"","bat","pistol","smg","rifle","pump","mg","rpg"};
  std::string tag;
  FILE *stream = film ? fdopen(3, "wb") : nullptr;
  FILE *sound = film ? fopen("build/arsenal.f32", "wb") : nullptr;
  assert(!film || (stream && sound));
  if (film) snd.music = false;
  std::vector<uint8_t> pixels(size_t(w)*h*4);
  auto frame = [&](const char *name = nullptr) {
    if (!name && !film) { step(1); return; }
    const float dt = 1/60.f;
    const auto v = game.advance(dt);
    game.mix();
    game.draw(v,dt,fb,w,h,1,false);
    if (film || (name && !strcmp(name,"ads"))) {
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
    } else if (!refs || tag=="bat" || !strcmp(name,"ready") || !strcmp(name,"left") ||
               !strcmp(name,"right") || !strcmp(name,"insert") || !strcmp(name,"align") || !strcmp(name,"handoff")) {
      png(dir+tag+"-"+name+".png");
    }
  };
  auto advance = [&](int n) { while (n-- > 0) frame(); };
  auto press = [&](int k) { game.in.hit[k] = game.in.down[k] = true; };
  for (int gun: {WP_PISTOL, WP_SMG, WP_SHOTGUN, WP_RIFLE, WP_MG, WP_RPG}) {
    tag=names[gun];
    hero.weapon=gun;
    hero.has[gun]=true;
    hero.ammo[gun]=160;
    const int cap=Fps::cap(gun);
    fps.mag[gun]=cap;
    mcam.yaw=0;
    mcam.pitch=gun==WP_RPG?-.24f:-.11f;
    step(75);
    auto &fit=viewmodel.fit[gun];
    assert(fps.active() && fit[0].done && fit[1].done);
    fprintf(stderr,"%s: grip (mm) %.2f/%.2f %.2f/%.2f\n",tag.c_str(),1000*fit[0].inside,1000*fit[0].away,1000*fit[1].inside,1000*fit[1].away);
    advance(22);
    frame("ready");
    if (!film) {
      viewmodel.orbitAt={.39f,-.12f,.09f};
      viewmodel.orbitZoom=gun==WP_PISTOL?1.27f:.78f;
      viewmodel.orbit={1.30f,.24f}; frame("side");
      viewmodel.orbit={}; viewmodel.orbitZoom=1;
    }
    press(K_AIM);
    advance(34); frame("ads");
    game.in.down[K_AIM]=false;
    advance(24);
    const unsigned spent=viewmodel.nextBrass;
    press(K_FIRE); frame("shot");
    if(gun==WP_MG || gun==WP_SMG)advance(22);
    game.in.down[K_FIRE]=false;
    advance(59);
    int total=hero.ammo[gun];
    fprintf(stderr,"%s: shot %d left %d/%d reload %.3f\n",tag.c_str(),160-total,fps.mag[gun],cap,fps.reloadT);
    const int fired=160-total;
    // 23 pictures at 60 Hz cover 46 simulation ticks. The MP fires on
    // ticks 1,10,19,28,37,46 while the MG fires on 1,13,25,37.
    assert(fired==(gun==WP_MG?4:gun==WP_SMG?6:1) && fps.mag[gun]==cap-fired);
    assert(viewmodel.nextBrass-spent==(gun==WP_RPG ? 0u : unsigned(fired)));
    auto reload=[&](bool empty) {
      if(fps.reloadT<=0)game.in.hit[K_RESET]=true;
      frame();
      assert(fps.reloadT>0);
      int last=0;
      float prev=-1;
      for(int i=0;fps.reloadT>0;++i){
        assert(i<460 && hero.ammo[gun]==total);
        float u=fps.reloadU();
        int mark=u>=.79f?4:u>=.52f?3:u>=.37f?2:u>=.18f?1:0;
        // The baseline stills use the empty reload for the shared names.
        const char *emptyShots[] = {nullptr, "release", "fetch", "insert", "handle"};
        const char *partialShots[] = {nullptr, "partial-release", "partial-fetch", "partial-insert", "seat"};
        const char *picture = mark==last ? nullptr : (empty ? emptyShots : partialShots)[mark];
        if (empty && gun==WP_RPG && prev<.465f && u>=.465f) picture="align";
        if (empty && gun==WP_RIFLE && prev<.31f && u>=.31f) picture="handoff";
        if (empty && gun==WP_RIFLE && prev<.69f && u>=.69f) picture="return";
        frame(picture);
        prev=u;
        last=mark;
      }
      fprintf(stderr,"%s: reload %d/%d, total %d\n",tag.c_str(),fps.mag[gun],cap,hero.ammo[gun]);
      assert(fps.mag[gun]==cap && hero.ammo[gun]==total);
      advance(28);
    };
    reload(cap==1);
    if(!film && cap>1){fps.mag[gun]=0;reload(true);}
  }
  tag="bat";
  hero.has[WP_BAT]=true;
  hero.weapon=WP_BAT;
  mcam.yaw=0; mcam.pitch=-.11f;
  step(75);
  advance(22); frame("ready");
  press(K_AIM);
  advance(34); frame("ads");
  assert(fps.active() && hero.mode==PM_FOOT && viewmodel.shown==WP_BAT);
  assert(viewmodel.batReady>.99f);
  press(K_FIRE); frame();
  game.in.down[K_FIRE]=false;
  assert(player.act==Player::A_HIT && player.clip==&CL_BAT);
  advance(6); frame("wind");
  advance(6); frame("shot");
  advance(36); game.in.down[K_AIM]=false;
  advance(36);
  assert(viewmodel.batReady<.01f);
  if(!film) {
    // Close views of a single still grip, for modelling checks on both sides.
    for (int gun : {WP_PISTOL, WP_SMG, WP_SHOTGUN, WP_RIFLE, WP_MG, WP_RPG, WP_BAT}) {
      tag=names[gun];
      hero.has[gun]=true; hero.weapon=gun;
      if (gun>=WP_PISTOL) {hero.ammo[gun]=160; fps.mag[gun]=Fps::cap(gun);}
      step(74);
      viewmodel.orbitAt=gun==WP_PISTOL?vec3{.34f,-.09f,.08f}:vec3{.445f,-.14f,.10f};
      viewmodel.orbitZoom=gun==WP_PISTOL?1.90f:1.26f;
      viewmodel.orbit={1.44f,.14f}; frame("left");
      viewmodel.orbit={-1.44f,.14f}; frame("right");
      viewmodel.orbit={}; viewmodel.orbitZoom=1;
    }
    // Reload on the exact step where the previous model disappears.
    // The following frame must use the box grip, never the pistol magazine.
    const View v = game.advance(1/60.f);
    hero.weapon = WP_MG;
    fps.reloadT = fps.reloadD = 2.f;
    viewmodel.shown = WP_PISTOL;
    viewmodel.up = 0;
    auto &box = viewmodel.fit[WP_MG][2];
    const auto reference = box;
    assert(reference.done);
    box = {};
    viewmodel.draw(game.shown,v,true,1/60.f);
    assert(viewmodel.shown==WP_MG && !box.done);
    viewmodel.draw(game.shown,v,true,1/60.f);
    assert(box.done && len(box.g.w-reference.g.w)<.0001f && dot(box.g.x,reference.g.x)>.999f);
    fprintf(stderr,"pistol to MG: correct grip on immediate reload\n");
  }
  if(stream)fclose(stream);
  if(sound)fclose(sound);
  return 0;
}
