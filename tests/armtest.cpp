#define LOOK_LIBRARY
#include "look.cpp"
#include <cassert>
int main(int argc,char **argv){
  w=1280; h=720; boot(true);
  struct Close{~Close(){W.shut();}} close;
  saves.off=true; front.setQuality(getenv("LOW") ? 0 : 3);
  const std::string dir="out/";
  game.in.hit[K_OK]=true; step(2);
  fps.on=true; hud.help=false; R.lite=false; R.shutter=0; gEnv.rate=0; gEnv.hour=15; front.sky=1;
  player.toFoot({-33,0,-1},0); mcam.yaw=0; mcam.pitch=0; quick=true; step(45);
  for(auto &n:life.npc) n.on=false;
  auto pic=[&](std::string name){ quick=false; step(8); png(dir+name+".png"); quick=true; };
  for(int wp:{WP_PISTOL, WP_SMG, WP_SHOTGUN, WP_RIFLE}){
    std::string name=wp==WP_PISTOL?"pistol":wp==WP_SMG?"smg":wp==WP_SHOTGUN?"pump":"rifle";
    hero.has[wp]=true; hero.ammo[wp]=100; hero.weapon=wp; fps.mag[wp]=Fps::cap(wp);
    step(62); pic(name);
    viewmodel.orbit={1.30f,.24f}; viewmodel.orbitAt={.38f,-.12f,.09f}; viewmodel.orbitZoom=wp==WP_PISTOL?1.55f:1.04f; 
    pic(name+"-side"); viewmodel.orbit={}; viewmodel.orbitZoom=1;
    game.in.hit[K_AIM]=game.in.down[K_AIM]=true; step(32); pic(name+"-ads"); game.in.down[K_AIM]=false; step(30);
    Mesh model;
    auto part = [&](int id) { WeaponDetail::place(model, id, mat4{}); };
    if (wp == WP_SMG) for (int id : {Bodies::GU_SMG, Bodies::GU_SBOLT, Bodies::GU_SMAG}) part(id);
    if (wp == WP_SHOTGUN) for (int id : {Bodies::GU_PUMP, Bodies::GU_FOREND}) part(id);
    if (wp == WP_RIFLE) for (int id : {Bodies::GU_RIFLE, Bodies::GU_SCOPE, Bodies::GU_LENS, Bodies::GU_WRAP, Bodies::GU_BOLT, Bodies::GU_COCK, Bodies::GU_RTRIGGER}) part(id);
    for(int k=0;k<2;k++){
      auto& fit=viewmodel.fit[wp][k]; printf("%s %d fit %d %.3f %.3f\n",name.c_str(),k,fit.done,fit.inside*1000.f,fit.away*1000.f);
      assert(fit.done && fit.inside<.004f && fabsf(fit.away)<.004f);
      if (wp == WP_PISTOL) continue;
      const auto surface = Viewmodel::around(model, mat4{}, fit.g.w + fit.g.x * .08f);
      Bodies::Claw hand;
      Viewmodel::clawOf(fit.g, k ? 1 : -1, fit.f, hand);
      for (int tip : {2,5,8,11,14}) {
        const float gap = Viewmodel::clear_(surface, hand, tip);
        printf("%s %d finger %d clearance %.3f mm\n", name.c_str(), k, tip / 3, 1000 * gap);
        assert(fabsf(gap) < .004f);
      }
      if (k == 1) {
        const float middle = fit.f.bend[1][0];
        printf("%s middle %.3f\n", name.c_str(), middle);
        assert(middle > .95f);
      }
    }
  }
  hero.weapon=WP_PISTOL; step(64); gEnv.hour=22.5f; step(30); pic("pistol-night");
  gEnv.hour=15; step(30); quick=false;
  for(int i=0;i<34;i++){ if(!i)game.in.hit[K_FIRE]=true; step(1);
    if(i==0||i==2||i==5||i==9||i==16||i==32)png(dir+"kick"+std::to_string(i)+".png"); 
    printf("kick %d %.5f %.5f %.5f\n", i,viewmodel.push.x,viewmodel.turn.x,viewmodel.sway.z); }
  for (int wp : {WP_SMG, WP_SHOTGUN, WP_RIFLE}) {
    const std::string name = wp==WP_SMG?"smg":wp==WP_SHOTGUN?"pump":"rifle";
    hero.weapon=wp;
    step(62);
    viewmodel.orbit={-1.30f,.22f};
    viewmodel.orbitAt={.38f,-.12f,.09f};
    viewmodel.orbitZoom=wp==WP_SMG ? 1.04f : .94f;
    pic(name+"-reverse");
    viewmodel.orbit={};
    viewmodel.orbitZoom=1;
  }
  return 0;
}
