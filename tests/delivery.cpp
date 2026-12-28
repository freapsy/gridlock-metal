// Run build/delivery <existing output directory> on Metal in an isolated profile.
#define LOOK_LIBRARY
#include "look.cpp"
#include <cassert>
#include <sys/resource.h>
int main(int argc,char **argv){
 if(argc!=2)return 2;
 std::string dir=argv[1];
 w=1920;h=1080;boot(true);quick=true;game.in.hit[K_OK]=true;step(2);front.setQuality(3);R.fixedPixels=true;
 gEnv.hour=15;gEnv.rate=0;gEnv.rain=gEnv.wet=0;
 auto state=[&](const char *name){
   auto &d=deli.last;
   fprintf(stderr,"%s at %.2f %.2f id %d truck %d ready %d phase %.2f walking %.2f boxes %d stock %d held %d hint %d paused %d hp %.2f cash %ld\n",name,hero.p.x,hero.p.z,d.actor,d.truck,d.active,d.rig.phase,deli.state.walk,d.boxes,d.stock,d.held,d.hint,deli.state.paused,hero.hp,hero.cash);
 };
 auto at=[&](float x,float z){player.toFoot({x,.15f,z},-1.57f);step(8);};
 auto key=[&]{game.in.hit[K_ACT]=true;step(2);state("E");};
 auto shot=[&](std::string name,int i){
   View v;
   v.at={-.1f,1.42f,-4.71f};v.eye={5.38f,2.2f,-1.37f};v.fov=.74f;
   if(i==1){v.eye={.42f,1.72f,-12.02f};v.at={-1.31f,1.48f,-13.26f};v.fov=.77f;}
   if(i==2){v.eye={-2.7f,1.49f,-10.07f};v.at={.45f,1.01f,-7.8f};v.fov=.83f;}
   if(i==3){v.eye={-1.2f,1.68f,-11.89f};v.at={-1.32f,1.5f,-13.35f};v.fov=.64f;}
   auto &s=game.shown; auto saved=s.flags;s.flags|=SNF_HIDE;
   for(int f=0;f<10;f++){game.draw(v,1.f/60,fb,w,h,1,false);done();}
   if(name=="open" && getenv("BENCH")) {
     auto active=s.delivery;
     for(int on:{0,1,1,0}) {
       s.delivery=active;
       if(!on) s.delivery.active=false;
       for(int n=0;n<36;n++){game.draw(v,1.f/60,fb,w,h,1,false);done();}
       glFinish();
       double t=ms(),old=t;std::vector<double> samples;
       for(int n=0;n<180;n++){game.draw(v,1.f/60,fb,w,h,1,false);done();double now=ms();samples.push_back(now-old);old=now;}
       glFinish();double elapsed=ms()-t;std::sort(samples.begin(),samples.end());
       fprintf(stderr,"Dock %d %d x %d %.2f FPS %.2f ms p95 %.2f p99 %.2f\n",on,R.W,R.H,180000/elapsed,elapsed/180,samples[171],samples[178]);
     }
     s.delivery=active;
     game.draw(v,1.f/60,fb,w,h,1,false);done();
   }
   png(dir+"/"+name+".png");s.flags=saved;
 };
 // Optional raw Metal capture to stdout at 30 Hz. No offline replacement meshes.
 if(getenv("DOCK_CLIP")){
   at(1.61f,-8.51f);
   std::vector<uint8_t> pixels(size_t(w)*h*4);
   for(int f=-10;f<735;f++) {
     step(2);
     auto &s=game.shown;
     View v;
     v.eye={5.38f,2.2f,-1.37f};v.at={-.1f,1.42f,-4.71f};v.fov=.74f;
     if(f>=238 && f<412) {
       v.eye={2.9f,1.92f,-2.62f};v.at={0,1.16f,-5.15f};v.fov=.69f;
     } else if(f>=412 && f<525){
       v.eye={-2.7f,1.45f,-10.07f};v.at={.45f,1.05f,-7.8f};v.fov=.94f;
     } else if(f>=525) {
       v.eye={.19f,1.71f,-12.06f};v.at={-1.42f,1.54f,-13.31f};v.fov=.82f;
     }
     s.flags|=SNF_HIDE;
     game.draw(v,1.f/30,fb,w,h,1,false);done();
     if(f<0)continue;
     glBindFramebuffer(GL_FRAMEBUFFER,fb);
     glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());
     if(fwrite(pixels.data(),1,pixels.size(),stdout)!=pixels.size())_Exit(3);
     if(f%30==0)state("clip");
   }
   fflush(stdout);W.shut();_Exit(0);
 }
 at(-1.25f,-6.7f);step(70);state("init");assert(deli.last.actor>=0 && deli.last.stock==2 && deli.last.hint==1);shot("truck",0);
 key(); step(90);state("opening");shot("unload",0);
 key(); step(16);state("paused");assert(deli.state.paused && deli.state.rig.phase>1.0f);key();step(115);state("closed");assert(deli.last.rig.phase==0);
 key();step(265);state("open");assert(deli.last.rig.phase==4);shot("open",0);
 at(.76f,-6.68f);state("take");key();assert(deli.last.held && deli.last.boxes==1);const long initial=hero.cash;
 at(-1.53f,-12.21f);state("at shelf");shot("before",1);key();step(8);state("placed");assert(!deli.last.held && deli.last.stock==4 && hero.cash==initial+12);shot("after",1);shot("stock",3);
 key();step(8);state("buy");assert(deli.last.stock==3 && hero.cash==initial+10);shot("buy",3);
 at(2.23f,-9.58f);
 for(int j=0;j<28;j++){step(60);state("driver");if(deli.last.carry && deli.state.walk>2.0 && deli.state.walk<3.34)shot("carry",2);}
 assert(deli.last.stock==5 && deli.last.boxes==0);shot("end",1);
 struct rusage u{};getrusage(RUSAGE_SELF,&u);fprintf(stderr,"RSS %ld MiB\n",u.ru_maxrss/1048576);
 W.shut();_Exit(0);
}
