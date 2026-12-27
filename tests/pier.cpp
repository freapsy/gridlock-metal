// West Pier on Metal, at the same camera transforms across builds.
// build/pier DIR|bench [width height]. Like look.cpp, never opens a save.
#define LOOK_LIBRARY
#include "look.cpp"
#include "../src/ride.h"
#include <cassert>

// The normal application used to be much slower than GRIDLOCK_RIDE at
// exactly the same settings. Check the actual scale selection, including
// the preview launched with Option, on both small and Retina windows.
static void checkBudgets() {
  TestRide ride;
  const int cap[]={1600,1600,1920,1920};
  for(int q=0;q<4;++q) {
    front.setQuality(q);
    assert(front.maxWidth()==cap[q]);
    for(bool visit:{false,true}) for(bool test:{false,true}) {
      ride.on=test?"1":nullptr;
      ride.pier=visit;
      ride.pixels=nullptr;
      assert(!ride.fixed());
      for(int width:{1280,2560,2880,3840}) {
        const float initial=ride.resolution(width,width*5/8,1);
        assert(initial<=1 && fabsf(initial*width-std::min(width,cap[q]))<.01f);
        assert(fabsf(ride.resolution(width,width*5/8,.7f)-initial*.7f)<1e-5f);
      }
    }
    ride.pixels="unknown";
    assert(!ride.fixed());
    ride.pixels="4k";
    assert(ride.fixed()==(q>=2));
    if(q>=2) assert(ride.resolution(1920,1080,.7f)==2);
    ride.pixels="native";
    if(q>=2) assert(ride.resolution(1920,1080,.7f)==1);
    ride.pier=false;
    assert(!ride.fixed());
    R.fixedPixels=ride.fixed();
    R.budget=13.5f;
    R.gpuMs=33;
    R.pace();
    assert(R.scale==1);
    R.pace();
    if(q==3) {
      for (int height : {1440,1600}) {
        const float sc=ride.resolution(2560,height,1);
        assert(int(sc*2560)==1920 && int(sc*height)==height*3/4);
      }
      // Sustained overload must keep Metal Ultra at full scale with all effects.
      for(int i=0;i<120;++i) R.pace();
      assert(R.scale==1 && !R.lite && !R.bare);
    } else {
      assert(R.scale<1);
    }
  }
  front.setQuality(0);
  assert(R.scale==1 && R.lite && !R.bare);
  R.gpuMs=33;
  R.pace();
  R.pace();
  assert(R.scale<1);
  fprintf(stderr,"PASS adaptive Low/Medium/High, fixed Metal Ultra, return to Low, Option launch and capture overrides\n");
}
int main(int argc, char **argv){
  if (argc < 2) return 1;
  if (argc == 4) w=atoi(argv[2]),h=atoi(argv[3]);
  const std::string dir=argv[1];
  boot(true);
  struct Close{~Close(){W.shut();}} close;
  checkBudgets();
  const bool bench=dir=="bench";
  // Compare identical snapshots. done() queues work, so use several frames
  // in flight, warm up, then time a long batch. Metal times one frame in four.
  auto run=[&](View cam,const char *label,int level,bool adapt) {
    front.setQuality(level);
    R.budget=13.5f;
    R.fixedPixels=adapt ? testRide.fixed() : true;
    R.seen=-9;
    const int warm=adapt ? 144 : 32;
    std::vector<double> gpu,host;
    double start=0;
    for(int i=-warm;i<120;i++){
      if(!i)start=ms();
      const double t=ms();
      const float scale=adapt ? testRide.resolution(w,h,R.scale) : front.sceneScale(w);
      game.draw(cam,1.f/60.f,fb,w,h,scale,false);
      if(i>=0)host.push_back(ms()-t);
      done();
      if(i>=0 && !R.tqTurn)gpu.push_back(gfxGpuMs());
    }
    const double mean=(ms()-start)/120;
    std::sort(gpu.begin(),gpu.end());
    std::sort(host.begin(),host.end());
    fprintf(stderr,"%s q%d %dx%d frame=%.2f gpu50=%.2f gpu95=%.2f host50=%.2f ms\n",
            label,level,R.W,R.H,mean,gpu[gpu.size()/2],gpu[gpu.size()*95/100],host[host.size()/2]);
  };
  if(bench) {
    testRide.on=nullptr;
    testRide.pier=false;
    const View title=game.advance(1.f/60.f);
    game.mix();
    run(title,"start",0,true);
    run(title,"start",2,true);
    R.budget=1e9f;
  }
  Held held;
  front.setQuality(0);
  testRide.pier=true;
  testRide.on=nullptr;
  testRide.step(0,0,true,w,h,game.in,held);
  View v;
  for (int i=0;i<198;++i) {
    v=game.advance(1.f/60.f);
    game.mix();
    if (i%24==0) {game.draw(v,1.f/60.f,fb,w,h,1,false); done();}
  }
  NpcS *model=nullptr;
  for (auto &n:game.shown.npc) if(n.id>=0 && n.look>=0){
    const auto &l=gWardrobe[n.look];
    if(l.fem && l.suit==Bodies::SU_BARE)model=&n;
  }
  assert(model);
  auto shot=[&](View cam,const char *label,float factor){
    R.fixedPixels=true;
    const float scale=testRide.resolution(w,h,factor);
    R.seen=-9;
    for(int i=0;i<12;i++){
      game.draw(cam,1.f/60.f,fb,w,h,scale,false);
      done();
    }
    fprintf(stderr,"%s: %d x %d. FOV %.3f, distance %.2f m\n",label,R.W,R.H,cam.fov,len(model->p+vec3{0,.9f,0}-cam.eye));
    png(dir+"/"+label+".png");
  };
  if (!bench) {shot(v,"walk",.55f); shot(v,"walk-full",1.f);}
  View study;
  study.at=model->p+vec3{0,.9f,0};
  study.eye=study.at+yawDir(model->yaw)*3.3f+vec3{0,.25f,0};
  study.fov=.59f;
  if(bench){
    const auto id=model->id;
    for(auto camera:{v,study}){
      const bool near=camera.fov==study.fov;
      run(camera,near?"near+":"walk+",0,false);
      model->id=-1;
      run(camera,near?"near-":"walk-",0,false);
      model->id=id;
    }
    return 0;
  }
  shot(study,"body",.55f);
  shot(study,"body-full",1.f);
  auto sk=personSkel(*model,gWardrobe[model->look],game.shown);
  study.at=sk.j[J_HEAD];
  study.eye=study.at+yawDir(model->yaw)*1.25f;
  study.fov=.36f;
  shot(study,"face",.55f);
  shot(study,"face-full",1.f);
  front.setQuality(2);
  shot(study,"high",1);
}
