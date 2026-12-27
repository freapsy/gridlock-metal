// Fixed-resolution Ultra regression run, with scene, traffic and game HUD.
//   build/bandit metal DIR [width [frames [height]]]   or   build/bandit mesh OUTPUT
#define LOOK_LIBRARY
#include "look.cpp"

// Capture the actual imported parts before GPU packing for the offline studio.
static int exportCar(const char *path) {
  CarArt::Out data;
  CarArt::make(VK_MUSCLE,data);
  CarModel &m=data.m[0];
  if (m.body.i.empty() || m.part[VP_LAMP_L].i.empty()) return 3;
  FILE *out=fopen(path,"wb");
  if (!out) return 4;
  auto part=[&](const Mesh &a, int wheel=-1) {
    for (auto i:a.i) {
      auto v=a.v[i];
      if (wheel>=0) {
        if (!(wheel&1)) { v.p.x=-v.p.x; v.p.z=-v.p.z; v.n.x=-v.n.x; v.n.z=-v.n.z; }
        v.p+=CarArt::hub(VK_MUSCLE,wheel,SUSP_REST);
      }
      static_assert(sizeof(Vtx)==40);
      fwrite(&v,sizeof v,1,out);
    }
  };
  part(m.body);
  if(!m.units.empty()) {
    for(int i=0;i<Bandit427::Motor;i++)part(m.units[i]);
    Bandit427::lids(m);
    Mesh details;
    Bandit427::build(details,Bandit427::Boot); Bandit427::build(details,Bandit427::Dials);
    part(details);
  }
  for(auto &a:m.part) part(a);
  for(auto &a:m.pane) part(a);
  for(auto &a:m.dpane) part(a);
  part(m.guts);
  for(int j=0;j<4;j++) { part(data.w[0][0],j); part(data.stop[j/2],j); }
  int bad=ferror(out);
  return fclose(out)||bad;
}

int main(int argc,char **argv) {
  if(argc<3) return 2;
  if(!strcmp(argv[1],"mesh")) return exportCar(argv[2]);
  const std::string dir=argv[2];
  w=argc>3 ? atoi(argv[3]) : 2560;
  h=argc>5 ? atoi(argv[5]) : w*9/16;
  int frames=argc>4 ? atoi(argv[4]) : 240;
  if (h<180 || h>4096 || w<320 || w>4096 || frames<30 || frames>600) return 2;
  boot(true);
  game.in.hit[K_OK]=true;
  step(2);
  front.setQuality(3);
  const float scale = getenv("BANDIT_NATIVE") ? 1.f : front.sceneScale(w);
  R.fixedPixels=true;
  fps.on=false;
  gEnv.hour=15; gEnv.rate=0; gEnv.rain=gEnv.wet=0;
  player.toFoot({-31,0,1.5f},0);
  int id=cars.spawn(VK_MUSCLE,{-16.5f,.1f,2.50f},0,VM_SIM);
  if(id<0) return 3;
  auto &car=cars.v[id];
  car.driver=DR_NONE;
  car.col=rgb(0xb31c25);
  for(int i=0;i<60;i++) game.advance(1.f/60);
  game.mix();
  auto shot=[&](vec3 at,vec3 look,float angle) {
    View v; v.eye=car.p+qrot(car.q,at-vec3{0,.1f,0}); v.at=car.p+qrot(car.q,look-vec3{0,.1f,0}); v.fov=angle;
    game.draw(v,1.f/60,fb,w,h,scale,false);
  };
  auto cover=[&](){shot({4.85f,1.06f,3.52f},{.36f,.56f,0},.564f);};
  bool reported=false;
  auto checkFrame=[&]() {
    done();
    if (!reported) fprintf(stderr,"Raster %dx%d -> %dx%d MetalFX %d\n",R.W,R.H,w,h,R.usedMetalFX);
    reported=true;
    if (R.grade!=3 || !R.fixedPixels || R.samples!=4 || R.lite || R.bare || !R.smooth_ || !R.touch || R.W!=int(w*scale) || R.H!=int(h*scale) || (R.W<w && !R.usedMetalFX) || R.skip || R.scale!=1)
      {fprintf(stderr,"Invalid Ultra setup\n");_Exit(9);}
  };
  auto save=[&](const char *name) { if(!getenv("NO_STILLS")) png(dir+"/"+name+".png"); };
  auto bench=[&](const char *name,auto draw) {
    std::vector<double> dt,gpu;
    for(int q=0;q<45;q++) { draw();checkFrame(); }
    glFinish();
    int updates=R.cityProbe.updates;
    auto last=ms(), start=last;
    for (int q=0;q<frames;q++) {
      draw();checkFrame();
      double t=ms();
      dt.push_back(t-last);last=t;
      gpu.push_back(gfxGpuMs());
    }
    glFinish();
    double elapsed=ms()-start;
    std::sort(dt.begin(),dt.end());
    std::sort(gpu.begin(),gpu.end());
    fprintf(stderr,"%s Ultra %dx%d 4xMSAA %d frames  %.2f fps  %.3f ms/frame  submit p95/p99 %.3f %.3f  GPU median/p95 %.3f %.3f  probe updates %d\n",
            name,w,h,frames,frames*1000./elapsed,elapsed/frames,dt[frames*95/100],dt[frames*99/100],gpu[frames/2],gpu[frames*95/100],R.cityProbe.updates-updates);
    const double limit=1000./60.;
    const auto late=std::count_if(dt.begin(),dt.end(),[&](double ms){return ms>limit;});
    fprintf(stderr,"%s submit > 16.67 ms: %d / %d | slowest submit %.3f ms | wall budget %s\n",
            name,int(late),frames,dt.back(),elapsed<=limit*frames?"met":"missed");
    save(name);
  };
  bench("cover",cover);
  auto detail=[&](const char *name,vec3 eye,vec3 target,float fov) {
    for(int i=0;i<24;i++) { shot(eye,target,fov); checkFrame(); }
    save(name);
  };
  if(!getenv("NO_STILLS")){
    detail("hood",{3.67f,1.66f,1.73f},{1.51f,.72f,.24f},.56f);
    detail("flank",{2.43f,1.02f,2.37f},{.06f,.65f,.91f},.57f);
    detail("rear",{-4.92f,1.28f,3.66f},{-.29f,.59f,0},.566f);
    gEnv.hour=18.3f;
    detail("sunset",{4.85f,1.06f,3.52f},{.36f,.56f,0},.564f);
    gEnv.hour=22.5f;
    detail("night",{4.85f,1.06f,3.52f},{.36f,.56f,0},.564f);
    gEnv.hour=15;
  }
  player.enter(id);
  mcam.mode=cam.mode=0;
  car.v=car.fwd()*8.f;
  const vec3 begin=car.p;
  bench("drive",[&](){
    game.in.down[K_UP]=car.speed()<12;
    game.frame(1.f/60,fb,w,h,scale);
  });
  fprintf(stderr,"%.2fm from start, %.1f km/h, vehicle %d, driver %d\n",len(flat(car.p-begin)),car.speed()*3.6f,id,hero.veh);
  W.shut();
  _Exit(hero.veh==id && len(flat(car.p-begin))>3.f ? 0:5);
}
