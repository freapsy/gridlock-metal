#define LOOK_LIBRARY
#include "look.cpp"
#include <cassert>
// Independent distance check against the actual Blood arm pose.
static vec3 closestPoint(const Surface::Tri &t, vec3 p) {  // the closest point of a triangle
  const vec3 ab = t.b - t.a, ac = t.c - t.a, ap = p - t.a, bp = p - t.b, cp = p - t.c;
  const float d1 = dot(ab, ap), d2 = dot(ac, ap), d3 = dot(ab, bp), d4 = dot(ac, bp), d5 = dot(ab, cp), d6 = dot(ac, cp);
  if (d1 <= 0 && d2 <= 0) return t.a;
  if (d3 >= 0 && d4 <= d3) return t.b;
  if (d6 >= 0 && d5 <= d6) return t.c;
  const float vc = d1 * d4 - d3 * d2, vb = d5 * d2 - d1 * d6, va = d3 * d6 - d5 * d4;
  if (vc <= 0 && d1 >= 0 && d3 <= 0) return t.a + ab * (d1 / (d1 - d3));
  if (vb <= 0 && d2 >= 0 && d6 <= 0) return t.a + ac * (d2 / (d2 - d6));
  if (va <= 0 && d4 - d3 >= 0 && d5 - d6 >= 0) return t.b + (t.c - t.b) * ((d4 - d3) / (d4 - d3 + d5 - d6));
  const float k = 1 / (va + vb + vc);
  return t.a + ab * (vb * k) + ac * (vc * k);
}
// A grip can be close to the gun and still go through the other hand.
// Check both directions on the rendered skin. Use vertex normals to orient
// the closest face, since the two arms are mirrored. Ignore the open cuffs.
static void checkHands(const Mesh &a, const Mesh &b) {
  Surface skin;
  for (size_t i=0; i+2<b.i.size(); i+=3) {
    const auto &p=b.v[b.i[i]], &q=b.v[b.i[i+1]], &r=b.v[b.i[i+2]];
    const auto n=skin.tri.size();
    skin.add(p.p,q.p,r.p,{},.12f);
    if (skin.tri.size()>n && dot(skin.tri.back().n,p.n+q.n+r.n)<0)
      skin.tri.back().n=-skin.tri.back().n;
  }
  float worst=0;
  int close=0;
  for(const auto &v:a.v){
    if(v.p.x<-.09f || v.p.y>.065f || v.p.y<-.091f)continue;
    float gap=.022f;
    for (const auto &t:skin.tri) {
      const vec3 d=v.p-closestPoint(t,v.p);
      if(dot(d,d)<gap*gap)gap=copysignf(len(d),dot(d,t.n));
    }
    if(fabsf(gap)<.002f)++close;
    worst=std::min(worst,gap);
  }
  fprintf(stderr,"pistol skin: %d close vertices, worst signed gap %.2f mm\n",close,1000*worst);
  assert(close>10 && worst>-.003f);
}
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
  for(int wp:{WP_PISTOL, WP_SMG, WP_SHOTGUN, WP_RIFLE, WP_MG, WP_RPG}){
    std::string name=wp==WP_PISTOL?"pistol":wp==WP_SMG?"smg":wp==WP_SHOTGUN?"pump":wp==WP_RIFLE?"rifle":wp==WP_MG?"mg":"rpg";
    hero.has[wp]=true; hero.ammo[wp]=100; hero.weapon=wp; fps.mag[wp]=Fps::cap(wp);
    step(62); pic(name);
    viewmodel.orbit={1.30f,.24f}; viewmodel.orbitAt={.38f,-.12f,.09f}; viewmodel.orbitZoom=wp==WP_PISTOL?1.55f:1.04f; 
    pic(name+"-side"); viewmodel.orbit={}; viewmodel.orbitZoom=1;
    game.in.hit[K_AIM]=game.in.down[K_AIM]=true; step(32); pic(name+"-ads"); game.in.down[K_AIM]=false; step(30);
    Mesh model;
    auto part = [&](int id) { WeaponDetail::place(model, id, mat4{}); };
    if (wp == WP_SMG || wp == WP_SHOTGUN || wp == WP_MG || wp == WP_RPG) {
      const auto receiver = [&](Mesh &dest, float pull) {
        if (wp == WP_MG || wp == WP_RPG) heavy().receiver(dest,mat4{},wp == WP_RPG,pull);
        else WeaponDetail::place(dest,wp==WP_SMG ? Bodies::GU_SMG : Bodies::GU_PUMP,mat4{},pull);
      };
      receiver(model,0);
      Mesh pressed;
      receiver(pressed,1);
      assert(model.i == pressed.i && model.v.size() == pressed.v.size());
      float travel = 0, stretch = 0;
      for (size_t i = 0; i < model.i.size(); ++i) {
        const auto a = model.i[i], c = model.i[i%3 == 2 ? i-2 : i+1];
        travel = std::max(travel, model.v[a].p.x - pressed.v[a].p.x);
        stretch = std::max(stretch, fabsf(len(model.v[a].p-model.v[c].p)-len(pressed.v[a].p-pressed.v[c].p)));
      }
      fprintf(stderr,"%s trigger travel %.3f mm, edge distortion %.4f mm\n",name.c_str(),travel*1000,stretch*1000);
      assert(travel > .002f && travel < .005f && stretch < .00001f);
      if (wp == WP_SMG) { part(Bodies::GU_SBOLT); part(Bodies::GU_SMAG); }
      if (wp == WP_SHOTGUN) part(Bodies::GU_FOREND);
      if (wp == WP_MG) HeavyKit::emit(model,heavy().mgBox,mat4{});
    }
    if (wp == WP_PISTOL) {
      for (int id : {Bodies::GU_FRAME, Bodies::GU_MAG, Bodies::GU_SLIDE, Bodies::GU_TRIGGER}) part(id);
      Mesh left, right;
      MB l(&left),r(&right);
      viewmodel.hold(l,viewmodel.fit[wp][0].g,Viewmodel::P_LEFT,-1);
      viewmodel.hold(r,viewmodel.fit[wp][1].g,Viewmodel::P_RIGHT,1);
      checkHands(left,right);
      checkHands(right,left);
    }
    if (wp == WP_RIFLE) for (int id : {Bodies::GU_RIFLE, Bodies::GU_SCOPE, Bodies::GU_LENS, Bodies::GU_WRAP, Bodies::GU_BOLT, Bodies::GU_COCK, Bodies::GU_RTRIGGER}) part(id);
    for(int k=0;k<2;k++){
      auto fit=viewmodel.fit[wp][k]; printf("%s %d fit %d %.3f %.3f\n",name.c_str(),k,fit.done,fit.inside*1000.f,fit.away*1000.f);
      const bool fieldThumb=wp==WP_SMG && k==0 && argc>1 && std::string(argv[1])=="quarry";
      if(fieldThumb){
        assert(len(viewmodel.fieldSupport.thumb[2]-fit.f.thumb[2])>.002f);
        fit.f=viewmodel.fieldSupport;
      }
      assert(fit.done && fit.inside<.004f && fabsf(fit.away)<.004f);
      if (wp == WP_PISTOL && k == 0) continue;  // wraps the strong hand, not the metal
      const auto surface = Viewmodel::around(model, mat4{}, fit.g.w + fit.g.x * .08f);
      const auto &b = gBodies.body[gBodies.pick(player.look, Bodies::hash(player.look))];
      float thick[15];
      std::vector<vec3> palm;
      gBodies.flesh(b, k, thick, palm);
      const vec3 wrist = fit.g.w - fit.g.x * Viewmodel::CREASE;
      const auto arm = bloodCall<grid_grip_elbow>(Bodies::vec(wrist), k ? 1.f : -1.f, wp == WP_PISTOL);
      const Bodies::Rot rot{fit.g.x, fit.g.y, cross(fit.g.x,fit.g.y)*(k ? -1.f : 1.f)};
      const auto hand = __builtin_bit_cast(gridlock_BodyTurn,rot);
      Bodies::Aff m[B_ALL];
      bloodCall<grid_arm_pose>(Bodies::bones(b), b.bones, k, &arm.shoulder, &arm.elbow, Bodies::vec(wrist), &hand,
                               &fit.f.bend[0][0], 12, Bodies::vec(fit.f.thumb[0]), 5, reinterpret_cast<gridlock_BodyPlace *>(m), b.bones);
      for (int tip : {0,1,2,5,8,11,14}) {
        const bool cradle = k==0 && (wp==WP_SMG || wp==WP_SHOTGUN || wp==WP_RIFLE || wp==WP_MG);
        if (tip<2 && !cradle) continue;
        const int j = B_ARM + k * B_SIDE + BO_FINGER + tip;
        if (k == 1 && tip == 5) {
          // Proximity alone also passes if the finger curls around the
          // outside of the trigger guard. Check the actual pad in weapon space.
          const vec3 pad = m[j] * lerp(b.a[j], b.e[j], .4f);
          printf("%s trigger pad %.2f %.2f %.2f mm\n",name.c_str(),pad.x*1000,pad.y*1000,pad.z*1000);
          const vec3 goal = wp==WP_PISTOL ? vec3{.058f,.019f,0} : wp==WP_SHOTGUN ? vec3{.055f,.015f,0} :
                            wp==WP_MG ? vec3{.034f,.018f,0} : wp==WP_RPG ? vec3{.048f,.028f,0} :
                            wp==WP_RIFLE ? vec3{.054f,.016f,0} : vec3{.053f,.015f,0};
          assert(len(goal-pad)<.010f);
          if (wp == WP_SMG) assert(pad.x > .043f && pad.x < .063f && pad.y > .005f && pad.y < .025f && fabsf(pad.z) < .012f);
        }
        float gap = 1.f;
        for (int sample = 0; sample <= 5; ++sample) {
          const vec3 p = m[j] * lerp(b.a[j], b.e[j], sample / 5.f);
          for (const auto &t : surface.tri)
            gap = std::min(gap, len(closestPoint(t, p) - p) - thick[tip]);
        }
        if (tip < 2) {
          // The thumb base lies on the palm side of the grip. Allow its
          // natural hollow but reject the old 26–31 mm gap under the stock.
          fprintf(stderr,"%s thumb segment %d gap %.3f mm\n", name.c_str(),tip,1000*gap);
          if (fieldThumb && tip==0) assert(gap<.004f);
          assert(gap >= -.004f && gap < (tip==0 ? .009f : .004f));
          continue;
        }
        printf("%s %d finger %d clearance %.3f mm\n", name.c_str(), k, tip / 3, 1000 * gap);
        assert(fabsf(gap) < .004f);
      }
      if (k == 1 && wp != WP_PISTOL) {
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
    printf("kick %d %.5f %.5f %.5f\n", i,viewmodel.motion.push.offset.x,viewmodel.motion.turn.offset.x,viewmodel.motion.sway.offset.z); }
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
