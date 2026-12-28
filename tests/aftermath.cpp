// A staged contact on the real map. Drive the normal event queue, traffic
// exit, bystander AI, delayed dispatch and Metal without reading a save.
#define LOOK_LIBRARY
#include "look.cpp"
#include <cassert>
struct TrafficTest {
  static void hear(){traffic.hear(hero.p);}
  static void stop(int index){traffic.crashed(index, DT);}
};
int main(int argc,char **argv){
  const bool clip=argc==3 && !strcmp(argv[2],"--video");
  if(argc!=2 && !clip) return 2;
  boot(true);
  quick=true; game.in.hit[K_OK]=true; step(2);
  front.setQuality(3); R.fixedPixels=true;
  gEnv.hour=15;gEnv.rain=gEnv.wet=0;
  player.toFoot({-5,.15f,-8},0);step(10);
  police.clear();police.off=false;police.cap=5;gTime=30;
  // Feed the actual seller post through the host's targeting check, then
  // try the shelf with empty hands during and after the interruption.
  player.toFoot({-1.53f,.15f,-12.21f},PI);
  life.me=hero.p;
  auto &clerk=life.npc[0];
  clerk=Life::Npc{};clerk.on=clerk.vendor=clerk.clerk=true;
  clerk.id=512;clerk.post=12;clerk.mode=Life::M_HANDS;clerk.p=Life::posts()[12].p;
  hero.weapon=WP_PISTOL;hero.aim=1;hero.look=norm(clerk.p-hero.p-vec3{0,.4f,0});
  inter.holdup();
  assert(inter.robbed.deli_until==gTime+75);
  hero.weapon=WP_FISTS;hero.aim=0;
  missions.cur=-1; player.aiming=false;player.aimW=0;
  gKeys.act=true;
  const auto balance=hero.cash;
  deli.step(DT,true);
  fprintf(stderr,"store hold %d s, hint %d\n",deli.last.wait_seconds,deli.last.hint);
  assert(deli.last.hint==12 && hero.cash==balance);
  gTime+=76;gKeys.act=true;deli.step(DT,true);
  assert(deli.last.event==6 && hero.cash==balance-2);
  inter.hold.alarm=-1;
  for(auto &v:cars.v) if(v.on && len(flat(v.p))<15 && v.kind!=VK_TRUCK)v.on=false;
  for(auto &n:life.npc) n.on=false;
  for(auto &r:life.ragOf)r=-1;
  int a=cars.spawn(VK_SEDAN,{-4,0,-1.7f},0,VM_SIM);
  int b=cars.spawn(VK_CIVIC,{.7f,0,-1.7f},0,VM_SIM,{.32f,.043f,.051f});
  assert(a>=0 && b>=0);
  hero.veh=a; hero.mode=PM_CAR;hero.p=cars.v[a].p;hero.v={};
  cars.v[a].driver=DR_PLAYER; cars.v[b].driver=DR_CIVIL;
  traffic.slot[b]=cars.v[b].gen;
  auto &d=traffic.ag[0]; d={}; d.on=true;d.st=Traffic::T_HIT;d.car=b;d.gen=cars.v[b].gen;d.kind=VK_CIVIC;
  vec3 hit={-1.6f,.68f,-1.7f};
  Rng r(109);
  life.me=hero.p;life.gawkT=0;
  for(int i=0;i<3;i++){
    auto &n=life.npc[i]; n=Life::Npc{};n.on=true;n.id=601+i;
    n.p=n.was=n.home={-2.f+5*i,.15f,6.85f};n.gy=.15f;
    n.dir=norm(flat(hit-n.p));n.yaw=Life::toYaw(n.dir);n.link=life.net.find(n.p,40);
    n.look=citizenLook(r); n.look.hold=0;n.look.bag=0;n.lk=gWardrobe.put(n.look);
  }
  gEvents.flip();
  gEvents.push(EV_CRASH,hit,14,a,DR_CIVIL);
  gEvents.push(EV_CRASH,hit,14,b,DR_PLAYER);
  gEvents.flip();TrafficTest::hear(); life.hear(DT,false);
  auto &f=game.flight;
  f.velocity={15,0,0};f.before=hero.p;f.plate=police.currentCar();
  f.observe(DT,true);
  fprintf(stderr,"film %d event %d slot %d plate %u\n",life.lastFilmer,life.filmedEvent,f.slot,f.record.car);
  assert(f.slot>=0 && f.record.car==f.plate && f.plate!=0);
  auto &n=life.npc[f.slot];
  auto fleeing=f;
  gEvents.flip(); life.hear(DT,false);
  auto &s=game.shown;
  auto frame=[&](bool frontView){
    View v; v.eye=n.p+vec3{frontView?.72f:-1.6f,1.63f,frontView?-1.40f:1.75f};
    v.at=frontView?n.p+vec3{0,1.4f,-.2f}:vec3{.25f,1.45f,-2.f};
    v.fov=frontView?.62f:.99f;
    return v;
  };
  auto publish=[&](){s.t=gTime;cars.write(s);life.write(s);s.flags|=SNF_HIDE;};
  std::vector<uint8_t> pixels;
  if(clip) pixels.resize(size_t(w)*h*4);
  for(int k=0;k<(clip?480:256);k++){
    gTime+=DT;
    if(d.on)TrafficTest::stop(0);
    for(int i=0;i<NPC_N;i++)if(life.npc[i].on) life.person(i,DT,false);
    f.observe(DT,true);
    if(clip && k%4==3){
      publish();
      const auto v=frame(k>=228);
      for(int pass=0;pass<((k==3||k==231)?6:1);++pass){
        game.draw(v,1.f/30,fb,w,h,1,false);done();
      }
      glBindFramebuffer(GL_FRAMEBUFFER,fb);
      glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());
      if(fwrite(pixels.data(),1,pixels.size(),stdout)!=pixels.size()) return 3;
    }
  }
  if(clip){int rc=fflush(stdout);W.shut();_Exit(rc?3:0);}
  fprintf(stderr,"hold %d mode %d car %d door %.2f observer %d stopped %.2f\n",n.hold,n.mode,cars.v[b].driver,cars.v[b].door,d.on,f.record.stopped);
  assert(n.hold==HD_FILM && !d.on && cars.v[b].driver==DR_NONE);
  assert(!f.record.car && !police.call.delay && f.record.stopped>=1.4f);
  publish();
  const auto &witness=s.npc[f.slot];
  const auto &look=gWardrobe[witness.look];
  const auto skel=personSkel(witness,look,s);
  Mesh phone;
  MB mb(&phone);
  carry(mb,witness,look,skel,s,true);
  assert(!phone.i.empty() && witness.hold==HD_FILM);
  const auto mid=(skel.j[J_HAL]+skel.j[J_HAR])*.5f;
  for(const auto &v:phone.v) assert(len(v.p-mid)<.18f);
  fprintf(stderr,"phone %zu tris wrist spacing %.3f\n",phone.i.size()/3,len(skel.j[J_HAL]-skel.j[J_HAR]));
  for(int j=0;j<2;j++){
    View v=frame(j!=0);
    for(int k=0;k<6;k++){game.draw(v,1.f/60,fb,w,h,1,false);done();}
    png(std::string(argv[1])+(j?"/phone.png":"/witness.png"));
  }
  hero.p.x=28;hero.v.x=18;
  for(int k=0;k<100;k++) fleeing.observe(DT,true);
  assert(police.call.delay>0 && police.call.car==f.plate && police.call.at.x==hit.x);
  for(int k=0;k<625 && police.call.delay>0;k++) police.watch(DT);
  fprintf(stderr,"confirmed heat %.2f reported %u, original %u\n",hero.heat,police.known,f.plate);
  assert(hero.heat>0 && police.known==f.plate && police.last.x==hit.x);
  W.shut();_Exit(0);
}
