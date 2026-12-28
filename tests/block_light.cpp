// Fixed 1080p Ultra views and two laps in the playable Test Block.
// Run build/block_light DIR [bench] with an existing output folder.
// clip sends bottom-up 1920x1080 RGBA to stdout, outside timed runs.
#define LOOK_LIBRARY
#include "look.cpp"
#include <cassert>
int main(int argc,char **argv) {
  if(argc<2) return 2;
  const std::string dir=argv[1];
  boot(true);
  front.setQuality(3);
  front.blockAt=true;
  front.leave();
  game.mode=Game::PLAY;
  R.fixedPixels=true;
  front.sky=1;
  gEnv.rate=0;
  const vec3 center{Hamlet::CX,NJ_Y,Hamlet::CZ};
  auto frame=[&](vec3 at,vec3 aim,float hour,float rain=0.f){
    gEnv.hour=hour; gEnv.fog=gEnv.rain=gEnv.wet=rain;
    hero.p=center+vec3{at.x,.1f,at.z}; hero.hp=1;
    game.advance(1.f/60); game.mix();
    View v; v.eye=center+at; v.at=center+aim; v.fov=1.02f;
    game.draw(v,1.f/60,fb,w,h,1,false); done();
  };
  auto ride=[&](int i){
    float x=-55+i*.19f;
    frame({x,2.1f,-1.7f},{x+17,1.96f,-1.2f+sinf(i*.017f)*3.1f},17.35f);
  };
  if(argc>2 && !strcmp(argv[2],"life")) {
    gEnv.hour=17.35f;
    int pairs=0,people=0;
    float distance[4]{};
    for(int tick=0;tick<2400;++tick) {
      game.advance(1.f/60); game.mix();
      if(!(tick%120)) {
        int p=0,m=0;
        for(auto &n:life.npc) if(n.on && Hamlet::inside(n.p.x,n.p.z)) {++p; m+=n.mate>=0 && n.lead;}
        people=std::max(people,p);pairs=std::max(pairs,m);
        fprintf(stderr,"%d pedestrians %d pairs %d, x",tick,p,m);
      }
      for(int k=0;k<4;++k) {
        auto slot=block.moving[k];
        if(slot.id<0) return 4;
        auto &c=cars.v[slot.id];
        if(!c.on || c.gen!=slot.gen || c.mode!=VM_RAIL || c.driver!=DR_CIVIL) return 5;
        if(!std::isfinite(c.p.x) || fabsf(c.p.z-Hamlet::CZ)>3) return 6;
        distance[k]+=len(c.v)/60;
        if(!(tick%120))fprintf(stderr," %.1f",c.p.x-Hamlet::CX);
        for(int j=0;j<k;j++) if(len(flat(cars.v[block.moving[j].id].p-c.p))<1.6f) return 7;
      }
      if(!(tick%120))fprintf(stderr,"\n");
    }
    for(float d:distance) {fprintf(stderr,"travelled %.1f m\n",d);if(d<165) return 8;}
    if(pairs<2 || people<16) return 9;
    auto &c=cars.v[block.moving[0].id];
    c.mode=VM_SIM; c.driver=DR_PLAYER;
    vec3 at=c.p; block.drive(1.f/60);
    if(block.moving[0].id!=-1 || len(c.p-at)>.001f || c.driver!=DR_PLAYER) return 10;
    fprintf(stderr,"street life OK\n");W.shut();_Exit(0);
  }
  for(int i=0;i<100;++i) ride(0);
  assert(R.blockLight && R.fr.pal[15].w>.95f);
  assert(gBlock && !gSmallBlock && !R.sunnyPlot && R.grade==3 && R.W==1920 && R.H==1080);
  if(argc>2 && !strcmp(argv[2],"ends")){
    for(int dirSign:{-1,1}) {
      for(int i=0;i<42;++i)frame({dirSign*35.f,2.1f,0},{dirSign*74.f,10.f,-dirSign*6.f},16.6f);
      png(dir+(dirSign<0?"/west-end.png":"/east-end.png"));
    }
  } else if(argc>2 && !strcmp(argv[2],"clip")){
    std::vector<uint8_t> pixels(w*h*4);
    for(int i=0;i<480;++i){
      ride(i);
      glBindFramebuffer(GL_FRAMEBUFFER,fb);
      glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());
      if(fwrite(pixels.data(),1,pixels.size(),stdout)!=pixels.size())_Exit(3);
    }
    if(fflush(stdout))_Exit(3);
  } else if(argc>2) {
    std::vector<double> elapsed;
    for(int lap=0;lap<2;++lap){
      for(int i=0;i<40;++i) ride(0);
      double t=ms();
      for(int i=0;i<480;++i){
        ride(i);
        double next=ms();elapsed.push_back(next-t);t=next;
      }
    }
    FILE *f=fopen((dir+"/frames.csv").c_str(),"w");assert(f);
    fprintf(f,"frame,ms\n");
    int i=0;for(double dt:elapsed) fprintf(f,"%d,%.5f\n",i++,dt);
    fclose(f);
  } else {
    struct Shot {const char *name; vec3 eye,at; float hour, rain;};
    const Shot shots[]={
      {"west",{-8,1.68f,1},{-28,1.8f,-2},17.35f},
      {"east",{-43,2.25f,-2.5f},{-20,2.f,.2f},17.35f},
      {"shop",{-17,1.72f,-4.95f},{-34,2.f,-5.7f},16.6f},
      {"cross",{19,1.8f,3.8f},{6,2.2f,-1.8f},17.75f},
      {"sun",{-3,1.65f,-2.6f},{-20,2.6f,3.7f},18.65f},
      {"day",{-8,1.68f,1},{-28,1.8f,-2},15},
      {"night",{-8,1.68f,1},{-28,1.8f,-2},22,.72f}};
    for(auto &s:shots){
      for(int i=0;i<40;++i)frame(s.eye,s.at,s.hour,s.rain);
      if(s.rain>.7f) assert(R.fr.pal[15].w==0.f);
      png(dir+"/"+s.name+".png");
    }
  }
  fprintf(stderr,"Test Block OK %dx%d Ultra\n",R.W,R.H);
  W.shut();_Exit(0);
}
