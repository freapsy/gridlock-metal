// GRIDLOCK Blood / Bandit 427. Repeatable inspection with fixed cameras and
// the game's own damage snapshots. No window and no player saves.
#define LOOK_LIBRARY
#include "look.cpp"
int main(int argc,char **argv) {
  if(argc<2) return 2;
  const std::string dir=argv[1];
  w=argc>2 ? atoi(argv[2]) : 2560; if(w<640 || w>4096) return 2;
  h=w*9/16;
  boot(true);
  game.in.hit[K_OK]=true; step(2);
  front.setQuality(3); R.fixedPixels=true; fps.on=false;
  gEnv.hour=15; gEnv.rate=0; gEnv.rain=gEnv.wet=0;
  player.toFoot({-31,0,1.5f},0);
  for(auto &c:cars.v)c.on=false;
  for(auto &b:debris.b)b.on=false;
  int id=cars.spawn(VK_MUSCLE,{-16.5f,.1f,2.50f},0,VM_SIM);
  if(id<0)return 3;
  auto &car=cars.v[id]; car.driver=DR_NONE; car.col=rgb(0xb31c25);
  for(int i=0;i<60;i++)game.advance(1.f/60);
  game.mix();
  auto shot=[&](const char *name,vec3 eye,vec3 to,float fov) {
    View v; v.eye=car.p+qrot(car.q,eye);v.at=car.p+qrot(car.q,to);v.fov=fov;
    for(int q=0;q<19;q++){ game.draw(v,1.f/60,fb,w,h,1,false); done(); }
    if(R.grade!=3 || !R.fixedPixels || R.samples!=4 || R.lite || R.bare || R.W!=w || R.H!=h || R.skip || R.scale!=1)
      {fprintf(stderr,"Unexpected render settings\n");_Exit(9);}
    png(dir+"/"+name+".png");fprintf(stderr,"%s\n",name);
  };
  auto &o=game.shown.veh_[id];
  fprintf(stderr,"vehicle %d, kind %d, %.3f,%.3f,%.3f, engine %d v8 %d\n",id,o.kind,o.p.x,o.p.y,o.p.z,carArt.engineOut[VK_MUSCLE],carArt.engineV8[VK_MUSCLE]);
  if(!carArt.engineOut[VK_MUSCLE] || !carArt.engineV8[VK_MUSCLE])return 4;
  for(int j=0;j<Bandit427::Count;j++) {
    auto &g=carArt.banditUnit[j];
    fprintf(stderr,"unit %d: %d tri, centre %.3f %.3f %.3f, half %.3f %.3f %.3f\n",
       j,g.n/3,g.c.x,g.c.y,g.c.z,g.h.x,g.h.y,g.h.z);
    if(!g.n || g.h.x<=0 || g.h.y<=0 || g.h.z<=0 || !std::isfinite(len(g.h)+len(g.c)))return 5;
    if(j==Bandit427::Motor ? carArt.banditAsh[j].n!=0 : carArt.banditAsh[j].n!=g.n)return 6;
  }
  shot("cockpit",{-.465f,1.084f,-.353f},{.43f,.815f,-.157f},1.06f);
  shot("dash",{-.50f,1.05f,.245f},{.25f,.748f,-.115f},.932f);
  o.door=1;
  shot("cabin",{-.94f,1.12f,-1.62f},{-.119f,.686f,-.18f},.825f);
  o.door=0;
  o.broken|=1u<<VP_HOOD;
  shot("motor",{2.99f,2.79f,-1.135f},{1.42f,.647f,0},.69f);
  shot("top",{1.845f,2.09f,-.12f},{1.37f,.659f,0},.78f);
  o.broken |= 1u<<VP_BUMP_F | 1u<<VP_LAMP_L | 1u<<VP_LAMP_R;
  shot("nose",{3.95f,1.30f,-.69f},{1.85f,.55f,0},.70f);
  o.broken |= 1u<<VP_TRUNK;
  shot("boot",{-3.55f,2.12f,.665f},{-2.025f,.72f,0},.70f);
  o.broken=0;car.loose|=1u<<VP_HOOD | 1u<<VP_TRUNK | 1u<<VP_DOOR_FL | 1u<<VP_DOOR_FR;
  for(int i=0;i<90;i++) { game.advance(1.f/60);game.mix(); }
  shot("open",{3.73f,2.28f,-3.18f},{.14f,.649f,0},.745f);
  const Vehicle ready=car;
  cars.explode(id,DR_PLAYER);hero.hp=1;
  fprintf(stderr,"explosion broken %x debris:",car.broken);
  for(auto &b:debris.b)if(b.on)fprintf(stderr," %d",b.mesh);
  fprintf(stderr,"\n");
  auto verify=[&]{
    unsigned mask=0;
    for(auto &b:debris.b)if(b.on && b.mesh>=DEB_BANDIT && b.mesh<DEB_BANDIT+Bandit427::Count){
      int j=b.mesh-DEB_BANDIT;
      const auto &unit=carArt.banditUnit[j];
      if(mask>>j&1 || len(b.h-unit.h)>1e-5f || len(b.c-car.at(unit.c))>1e-5f ||
         len(b.off-unit.c)>1e-5f || !std::isfinite(len(b.v)+len(b.w)) || b.m<=0)return false;
      mask|=1u<<j;
    }
    return mask==car.ejected && (mask>>Bandit427::Motor&1);
  };
  if(!verify())return 7;
  const unsigned released=car.ejected;
  fprintf(stderr,"released mask %02x\n",released);
  for(int i=0;i<16;i++)game.advance(1.f/60);game.mix();
  if(o.ejected!=released)return 10;
  shot("blast",{6.45f,2.43f,-5.64f},{.16f,1.10f,0},.89f);
  for(int i=0;i<254;i++)game.advance(1.f/60);game.mix();
  shot("wreck",{3.57f,2.33f,-3.60f},{.25f,.51f,0},.76f);
  // Separate inspection shot: arrange the actual detached meshes on the
  // asphalt in an otherwise unused render snapshot. Never change live debris.
  {
    const vec3 base{-11.5f,.015f,2.4f};
    unsigned laid=0;
    for(auto &d:game.shown.deb) {
      if(d.mesh<DEB_BANDIT || d.mesh>=DEB_BANDIT+Bandit427::Count) {d.mesh=-1;continue;}
      int j=d.mesh-DEB_BANDIT;
      auto &g=carArt.banditUnit[j];
      vec3 xy[]={{-1.11f,0,-.96f},{-1.11f,0,-.29f},{-1.11f,0,.94f},{0,0,0},
                 {.99f,0,.51f},{.93f,0,-.61f},{.50f,0,1.35f},{.13f,0,-1.02f}};
      d.q=qaxis({0,1,0},j==Bandit427::Dash?PI:j==Bandit427::Impact?PI*.5f:-.15f);
      d.p=base+xy[j]+vec3{0,g.h.y,0}-qrot(d.q,g.c);
      laid|=1u<<j;
    }
    fprintf(stderr,"inspection mask %02x\n",laid);
    if(laid>>Bandit427::Motor&1) {
      auto local=[&](vec3 r){return qrot(qconj(car.q),base+r-car.p);};
      shot("parts",local({3.4f,2.67f,-1.26f}),local({-.04f,.269f,.065f}),.65f);
      shot("block",local({1.145f,.91f,-.79f}),local({.0f,.332f,.0f}),.667f);
    }
  }
  // Check partial ejections with the normal Blood random draws. Every
  // optional assembly must sometimes stay mounted and sometimes come off.
  unsigned ever=0,always=255;
  bool masks[256]={};
  for(unsigned seed=1;seed<=32;seed++) {
    car=ready;
    car.q=qaxis({0,1,0},TAU*seed/32.f);
    debris.r=Rng(seed);
    for(auto &d:debris.b)d.on=false;
    cars.explode(id,DR_PLAYER);
    if(!verify())return 11;
    cars.write(game.shown);
    if(game.shown.veh_[id].ejected!=car.ejected)return 12;
    ever|=car.ejected;always&=car.ejected;masks[car.ejected]=true;
  }
  fprintf(stderr,"32 blasts, %d distinct masks, union %02x intersection %02x\n",
          (int)std::count(masks,masks+256,true),ever,always);
  if(ever!=255 || always!=(1u<<Bandit427::Motor))return 13;
  W.shut();_Exit(0);
}
