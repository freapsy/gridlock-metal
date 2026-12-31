// Headless. Exercise the actual gait, snapshot grip and menu/save bridge.
#define GAME_TEST
#include "../gridlock.cpp"
#include <cassert>

// Independent of the Blood closest-pair implementation. Distance to the
// finite barrel segment is convex along each capsule's centre line.
static float separation(vec3 a, vec3 b, vec3 start, vec3 end) {
  vec3 d = norm(end-start);
  auto at = [&](float t) {
    vec3 v = lerp(a,b,t)-start;
    return len(v-d*clampf(dot(v,d),0,len(end-start)));
  };
  float lo=0, hi=1;
  for (int i=0; i<24; ++i) {
    float x=lerp(lo,hi,1.f/3), y=lerp(lo,hi,2.f/3);
    if (at(x)<at(y)) hi=y; else lo=x;
  }
  return std::min({at(0),at(1),at(.5f*(lo+hi))});
}
static float worst[4], hand, clavicle;
static int samples;

static void checkGun(const Skel &k, int weapon, vec3 axis, float scale, bool loading) {
  const float rear[] = {.24f,.33f,.33f,.35f,.527f}, fore[] = {.18f,.20f,.21f,.18f,.21f};
  mat4 x;
  assert(Player::itemAt(k,weapon,axis,x));
  vec3 end = xform(x,Player::barrel(weapon));
  vec3 start = xform(x,{-rear[weapon-WP_SMG],0,Player::barrel(weapon).z});
  assert(dot(norm(end-start),axis)>.9999f);
  const int a[]={J_PELVIS,J_CHEST,J_SHL,J_HEAD}, b[]={J_CHEST,J_NECK,J_SHR,J_HEAD};
  const float r[]={.164f,.119f,.096f,.125f};
  for (int i=0;i<4;i++) {
    float gap=separation(k.j[a[i]],k.j[b[i]],start,end)-r[i]*scale-.045f;
    assert(std::isfinite(gap));
    worst[i]=std::min(worst[i],gap);
  }
  if (!loading) {
    vec3 tip=k.j[J_HAL]+norm(k.j[J_HAL]-k.j[J_ELL])*.075f+norm(k.j[J_PML]-k.j[J_HAL])*.028f;
    hand=std::max(hand,len(tip-xform(x,{fore[weapon-WP_SMG],0,weapon==WP_RPG?.012f:.044f})));
  }
  samples++;
}
int main() {
  assert(!hud.cinematic && front.optValue(17)=="OFF");
  assert(Front::row(13)==17 && Front::row(17)==3);
  front.option(17,1);
  SaveData save, loaded;
  saves.keep(save);
  assert(save.cinematic && Saves::parse(Saves::text(save),loaded) && loaded.cinematic);
  assert(Saves::parse("music 1\nshake 1\nhud_hc 1\nend\n",loaded) && !loaded.cinematic);
  front.option(17,-1);
  assert(!hud.cinematic);
  static Snap snap, prev, cur, mid;
  prev.mode=cur.mode=PM_FOOT;
  for (int weapon=WP_SMG; weapon<=WP_RPG; ++weapon) {
    for (auto &x:worst) x=1;
    samples=0; hand=clavicle=0;
    for (float scale:{.92f,1.f,1.08f}) for (float speed:{0.f,2.3f,7.1f})
      for (float pitch:{-1.1f,-.1f,0.f,.85f}) for (float yaw:{0.f,1.8f,-1.2f}) {
        Look l;
        l.scale=scale; l.fem=scale<1;
        vec3 pos{2,0,-3}, frontDir=yawDir(yaw);
        vec3 sight=yawDir(yaw*.25f)*cosf(pitch)+vec3{0,sinf(pitch),0};
        gridlock_LongHold hold{};
        prev.longAxis={};
        for (int t=0;t<220;t++) {
          Move m;
          m.phase=t*.09f; m.speed=speed; m.dir=speed==2.3f ? PI : 0;
          m.low=pitch<-.5f ? .8f : 0;
          Skel k=sized(solveBody(moveBody(pos,yaw,m,l,t/120.f)),pos,scale);
          float raise=speed>0 ? std::min(sat((t-40)/40.f),sat((136-t)/40.f)) :
              (t<40 ? 0.f : t<96 ? 1-expf(-(t-40)*16.f/120) : expf(-(t-96)*9.f/120));
          float kick=t>=82 ? expf(-(t-82)*14.f/120) : 0;
          float reload=t>=140 && t<185 ? (t-140)/45.f : 0;
          gridlock_LongInput in{t<190?weapon:0,Life::pedVec(frontDir),Life::pedVec(sight),
                                raise,kick,scale,speed,m.phase,reload,false,true};
          const float width=len(k.j[J_SHR]-k.j[J_SHL]);
          vec3 d=longPose(k,hold,in,1.f/120);
          if (len(d)>.5f) {
            checkGun(k,weapon,d,scale,reload>0);
            cur.longAxis=d; cur.item=weapon; cur.supportGrip=reload==0;
            if (len(prev.longAxis)>.5f) {
              for (int j=0;j<J_N;j++) mid.sk.j[j]=lerp(prev.sk.j[j],k.j[j],.5f);
              mixLongGun(mid,prev,cur,cur,.5f);
              checkGun(mid.sk,weapon,mid.longAxis,scale,reload>0);
            }
            clavicle=std::max(clavicle,len(k.j[J_SHR]-k.j[J_SHL])-width);
          } else assert(t<10 || t>200);
          prev.sk=k; prev.longAxis=d; prev.item=weapon;
        }
        assert(!hold.weapon);
        for (int pose:{PK_NONE,PK_RUN,PK_AIM}) for (float duck:{0.f,1.f}) {
          NpcS n;
          n.pose=pose; n.cheer=duck; n.item=weapon; n.a=pitch; n.yaw=yaw; n.p=pos; n.speed=speed;
          vec3 axis;
          auto k=npcSkel(n,l,snap,&axis);
          checkGun(k,weapon,axis,scale,false);
        }
      }
    // Also cover the real player and replay path, including the first
    // and last visible ticks. A platform skips streamed ground queries.
    hero.mode=PM_FOOT;
    hero.p={2,0,-3}; hero.yaw=0;
    player.plat=0;
    player.look.scale=1;
    player.aimDir=norm(vec3{1,-.06f,.03f});
    player.longHold={};
    prev.item=0; prev.longAxis={};
    player.aimW=0;
    for (int t=0;t<220;t++) {
      hero.weapon=t<185 ? weapon : WP_FISTS;
      player.aiming=t>=40 && t<123;
      player.aimW=damp(player.aimW,player.aiming ? 1.f : 0.f,player.aiming ? 16 : 9,1.f/120);
      player.kick=t<88 ? 0 : expf(-(t-88)*14.f/120);
      player.hv=t<30 ? vec3{7,0,0} : vec3{};
      player.phase=t*.09f;
      player.pose(1.f/120);
      player.write(cur);
      if (t>=10 && t<=198) assert((cur.item&15)==weapon);
      if (t>=210) assert(!cur.item);
      if (cur.item) checkGun(cur.sk,weapon,cur.longAxis,1,false);
      if (t) {
        mixSnap(mid,prev,cur,.5f);
        if (mid.item) checkGun(mid.sk,weapon,mid.longAxis,1,false);
      }
      prev=cur;
    }
    assert(samples>40000 && hand<.001f && clavicle<.04f);
    for (float gap:worst) assert(gap>0);
    fprintf(stderr,"w%d n=%d clearance mm core %.2f neck %.2f shoulders %.2f head %.2f, grip error %.3f, shoulder spread +%.2f\n",
            weapon,samples,worst[0]*1000,worst[1]*1000,worst[2]*1000,worst[3]*1000,hand*1000,clavicle*1000);
  }
}
