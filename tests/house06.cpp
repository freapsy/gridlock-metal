// Build with make build/house06, then run build/house06 OUTPUT_DIRECTORY [low].
// Fixed in-game views, no window, HUD, save access, image compositing or asset overrides.
#define LOOK_LIBRARY
#include "look.cpp"
struct HouseCamera { const char *name; vec3 eye, target; float fov; };
static const HouseCamera houseStreet{"01_Fassade", {-4.3f,1.71f,-10.65f},{4.70f,3.12f,2.1f},.674f},
    music{"02_Klavierzimmer", {7.56f,1.46f,3.99f},{4.85f,1.17f,.78f},1.01f},
    dining{"03_Kueche", {.84f,1.54f,8.35f},{4.24f,1.12f,6.5f},.96f};
int main(int argc, char **argv) {
  if (argc < 2) return 1;
  const std::string dir = argv[1];
  const bool low = argc > 2 && std::string(argv[2]) == "low";
  w=low ? 960 : 1920; h=w*9/16;
  boot(true);
  quick=true; game.in.hit[K_OK]=true; step(2);
  R.lite=low; hud.help=false; R.shutter=0; front.setQuality(low?0:3);
  gEnv.rate=0; front.sky=1; gEnv.hour=15.45f; gEnv.season=0; gEnv.wet=gEnv.fog=gEnv.rain=0;
  block.start(); gDash.big.clear(); gDash.bigT=0;
  hero.weapon=WP_FISTS; fps.on=false; step(62);
  const int house=Cottage::HOUSE;
  if (house!=5 || house>=Hamlet::HOUSES || Cottage::site.wall_surface!=SF_WOOD) return 7;
  int owned=0, pendants=0;
  for (const auto &t:block.thing) if (t.lot==house && t.on) {
    owned++;
    if (t.mesh==BlockTown::PENDANT && t.home==house && t.part>=Hamlet::WALLS) pendants++;
  }
  if (owned<31 || pendants!=4) return 8;
  const vec3 o=Hamlet::origin(Hamlet::HOUSE[house]);
  player.toFoot(o+vec3{-9,.03f,-7.f},0);
  for(auto &c:cars.v) if(c.on && Hamlet::inside(c.p.x,c.p.z)) c.on=false;
  auto advance=[&](){
    for(auto &n:life.npc) n.on=false;
    hero.hp=1; game.advance(1.f/60); game.mix(); game.shown.flags |= SNF_HIDE;
  };
  auto shot=[&](HouseCamera s,const char *label=nullptr) {
    View v; v.eye=o+s.eye; v.at=o+s.target; v.fov=s.fov; v.focus=len(v.at-v.eye); v.dof=0;
    auto frame=[&](){game.draw(v,1.f/60,fb,w,h,1,false); done();};
    for(int k=0;k<8;k++) frame();
    const double t=ms();
    for(int k=0;k<10;k++) frame();
    fprintf(stderr,"%s %.2f ms per submitted offscreen frame\n",label?label:s.name,(ms()-t)/10);
    png(dir+"/"+(label?label:s.name)+".png");
  };
  int wreck=0,bench=0,buried=0,walk=0;
  auto stats=[&](int f){
    wreck=bench=buried=walk=0;
    int walls=0,glass=0,moving=0,rest=0,brick=0;
    for(const auto &q:block.home[house].p) walls+=q.gone,glass+=q.open;
    for(const auto &b:block.bit) if(b.on) {
      (b.still?rest:moving)++; brick+=b.shape<6;
      if(!std::isfinite(dot(b.c,b.c)) || !std::isfinite(dot(b.v,b.v))) abort();
      wreck+=b.shape==BlockTown::SOUND_BOARD;
      bench+=b.shape==BlockTown::PIANO_BENCH;
      const float z=b.c.z-Hamlet::CZ;
      if (b.still && z>Hamlet::ROAD+.15f && z<Hamlet::WALK-.15f) {
        walk++;
        buried+=b.c.y<Hamlet::BASE-.015f;
      }
    }
    fprintf(stderr,"frame %d gone %d glass %d moving %d resting %d brick %d\n",f,walls,glass,moving,rest,brick);
    fprintf(stderr,"wreck %d bench %d on walkway %d buried %d\n",wreck,bench,walk,buried);
    return brick ? -1 : walls;
  };
  auto intact=[&](int id) {
    for(const auto &q:block.thing) if(q.on && q.lot==house && q.mesh==id && fabsf(q.p.y-Hamlet::BASE)<.02f) return true;
    return false;
  };
  auto wall=[&](){
    // A ray just below the window must meet the wall before the hit and after resetting.
    return W.ray(o+vec3{14*Hamlet::U,.42f,-.5f},{0,0,1},1.15f)<1.1f;
  };
  for(int i=0;i<40;i++) advance();
  if(stats(0) || !intact(BlockTown::PIANO) || !wall()) return 3;
  shot(houseStreet); shot(music); shot(dining);
  block.blast(o+vec3{14*Hamlet::U,1.48f,-.21f},1);
  for(int i=1;i<=298;i++) {
    advance();
    if(i==32) {stats(i); shot(houseStreet,"06_Bruch");}
  }
  const int lost=stats(298);
  shot(houseStreet,"04_Fassade_Schaden"); shot(music,"05_Klavierzimmer_Schaden");
  if (lost<1 || wreck!=1 || bench!=1 || intact(BlockTown::PIANO) || !intact(1) || !intact(0) || wall() || buried) {
    fprintf(stderr,"FAILED first hit: piano %d dining %d kitchen %d wall %d\n",intact(BlockTown::PIANO),intact(1),intact(0),wall());
    return 4;
  }
  block.blast(o+vec3{14*Hamlet::U,3.54f,-.21f},1);
  for(int i=0;i<470;i++) advance();
  if(stats(768)<=lost || buried) return 5;
  shot(houseStreet,"07_Obergeschoss");
  block.start();
  for(int i=0;i<8;i++) advance();
  if (stats(-1) || wreck || bench || block.live || !intact(BlockTown::PIANO) || !wall()) return 6;
  fprintf(stderr,"PASS: intact, breach, upper storey and reset\n");
  return 0;
}
