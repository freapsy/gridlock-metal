// owl [WIDTH [DIR]]: walks in and out of Night Owl Ink and photographs it. Run from the project root. Fresh saves are simulated without reading or writing user data.
#define LOOK_LIBRARY
#include "look.cpp"
int main(int argc,char **argv){
  const std::string out=argc>2?argv[2]:"build";
  w=argc>1?atoi(argv[1]):1280; h=w*9/16;
  boot(true);
  saves.off=false;
  game.in.hit[K_OK]=true; step(2);
  saves.off=true;
  const vec3 base=NightOwl::origin();
  const float entry=NightOwl::entry;
  auto trace=[](const char *name){
    fprintf(stderr,"%s %.3f %.3f %.3f yaw %.2f hour %.2f fps %d\n",name,hero.p.x,hero.p.y,hero.p.z,mcam.yaw,gEnv.hour,fps.on);
  };
  gEnv.rate=0;
  gEnv.hour=22;gEnv.wet=.84f;
  player.toFoot(base+vec3{.69f,0,5.25f},atan2f(-5.25f,-.76f));cam.yaw=mcam.yaw=hero.yaw;mcam.pitch=0;
  step(40); trace("Start");
  png(out+"/start.png");
  bool ok=len(hero.p-base-vec3{.69f,0,5.25f})<.45f && gEnv.hour>20;
  auto walk=[&](float x,float z,int frames){
    for(int i=0;i<frames;i++) {
      if(len(flat(hero.p-vec3{x,0,z}))<.22f)break;
      mcam.yaw=cam.yaw=hero.yaw=atan2f(z-hero.p.z,x-hero.p.x);
      game.in.down[K_UP]=true; step(1);
    }
    game.in.down[K_UP]=false;step(10);
  };
  quick=true;
  walk(entry,base.z+.97f,160);trace("Door");
  walk(entry,base.z-1.13f,120);trace("Inside");
  ok &= hero.p.z<base.z-.65f;
  walk(entry,base.z+2.25f,140);trace("Outside");
  ok &= hero.p.z>base.z+1.6f;
  walk(base.x+.62f,base.z+.94f,100);
  walk(base.x+.62f,base.z-.42f,80); trace("Window");
  ok &= hero.p.z>base.z;
  quick=false;
  fps.on=false;
  player.toFoot(base+vec3{-.9f,0,5.1f},0);
  auto shot=[&](const char *name,vec3 e,vec3 a,float f,float r){
    View v; v.eye=base+e;v.at=base+a;v.fov=f;v.roll=r;
    double start=0;
    for(int i=0;i<75;i++){
      if(i==15){ glFinish();start=ms(); }
      game.advance(1/60.f);gEnv.wet=.78f;
      game.draw(v,1/60.f,fb,w,h,1,false);done();
    }
    glFinish(); fprintf(stderr,"%s %.2f ms/frame\n",name,(ms()-start)/60);
    png(out+"/"+name+".png");
  };
  front.setQuality(3);
  shot("Night-Owl",{.69f,.606f,5.44f},{-.495f,1.572f,0},.91123f,.053f);
  shot("Studio",{1.11f,1.34f,2.24f},{1.54f,1.21f,-.55f},.9825f,0);
  shot("Innen",{1.14f,1.61f,-.23f},{1.89f,1.31f,-3.49f},1.13f,0);
  front.setQuality(0);
  shot("Low",{.69f,.606f,5.44f},{-.495f,1.572f,0},.91123f,.053f);
  fprintf(stderr,"Night Owl walk test %s\n",ok?"PASS":"FAIL");
  _Exit(ok?0:1);
}
