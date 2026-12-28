// Same cast, camera and timeline for both runs. DIR must already exist.
// build/crowd DIR 3  or  GRIDLOCK_NPC_PREVIEW=0 build/crowd DIR 3
// ALL_SUITS=1 captures all standing outfits. ROLES=1 adds residents and uniforms.
// STRESS=1 adds 20 people. BENCH_ONLY=1 skips PNGs.
#define LOOK_LIBRARY
#include "look.cpp"
#include <sys/resource.h>
#include <cassert>
int main(int argc,char **argv) {
  if(argc<2) return 2;
  const std::string dir=argv[1];
  const int quality=argc>2 ? atoi(argv[2]) : 3;
  if(getenv("FACE"))w=h=720;
  boot(true);
  quick=true;
  game.in.hit[K_OK]=true; step(2);
  front.setQuality(quality); R.fixedPixels=true;
  fps.on=true; fps.bob=false; hero.weapon=WP_FISTS;
  player.toFoot({-33,0,-1},0);
  front.sky=1; gEnv.rate=0; gEnv.hour=15; gEnv.rain=gEnv.wet=0;
  step(30);
  auto &s=game.shown; s.flags |= SNF_HIDE;
  viewmodel.up=0; fps.inside=false;
  for(auto &o:s.npc) o.id=-1;
  for(auto &o:s.far) o.link=-1;
  Look cast[10]; int look[10];
  for(int i=0;i<10;i++){
    Rng rng(107+13*i);
    do cast[i]=citizenLook(rng); while(cast[i].fem!=bool(i%2) || cast[i].hatT);
    const int outfits[]={0,8,6,10,7,3,5,9,2,4};
    const int cuts[]={7,5,-1,1,6,2,-1,4,9,3};
    cast[i].suit=outfits[i]; cast[i].cut=cuts[i];
    look[i]=gWardrobe.put(cast[i]);
    const auto &l=cast[i];
    if(gBodies.streetCast){
      assert(gBodies.street(l));
      Look alt=l; alt.suit=Bodies::SU_JACKET; alt.hatT=1; alt.top=vec3{.1f,.2f,.3f};
      const auto a=__builtin_bit_cast(gridlock_PedLook,l),b=__builtin_bit_cast(gridlock_PedLook,alt);
      assert(bloodCall<grid_ped_portrait_key>(&a)==bloodCall<grid_ped_portrait_key>(&b));
      alt.hero=true; assert(!gBodies.street(alt));
      alt.hero=false; alt.suit=Bodies::SU_BARE; assert(!gBodies.street(alt));
    }
  }
  const auto place=[&](int i,int index,vec3 p) {
    auto &o=s.npc[i]; o=NpcS{}; o.id=20+index; o.pose=PK_NONE; o.look=look[index]; o.p=p; o.yaw=PI;
  };
  const auto frame=[&](View v){game.draw(v,1.f/60,fb,w,h,front.sceneScale(w),false);done();};
  const auto take=[&](View v,std::string name){
    R.seen=-9;
    for(int k=0;k<9;k++)frame(v);
    png(dir+"/"+name+".png");
  };
  const vec3 base=hero.p+vec3{3.f,0,0};
  std::vector<Look> residents(cast,cast+10);
  for(int i=0;i<TOWNSFOLK;i++) residents.push_back(townLook(i));
  for(int role=0;role<RL_N;role++) {
    Rng rng(511+role);
    residents.push_back(roleLook(role,rng));
  }
  for(int suit=0;suit<12;suit++) for(int f:{0,1}) {
    if(f ? (suit<8 && (suit<2 || suit>4)) : suit>=8) continue;
    Look l=cast[f]; l.suit=suit;
    residents.push_back(l);
  }
  if(gBodies.streetCast) {
    Mesh mesh; MB builder(&mesh);
    auto verify=[&](int i,const Skel &sk,const Look &l) {
      for(int tier:{0,1,2}) {
        mesh.clear();
        gBodies.eye=sk.j[J_HEAD]+vec3{tier==0?-1.f:tier==1?-14.f:-36.f,0,0};
        const Bodies::Part *outfit=nullptr;
        assert(gBodies.draw(builder,sk,l,l.top,tier,{},&outfit));
        assert(outfit && !outfit->i.empty());
        if(l.fem) {
          for(const auto &v:outfit->v)
            assert(v.slot==BS_TOP || v.slot==BS_TOP2 || v.slot==BS_PANTS);
          // Hair strands and gear also use zero as a material parameter.
          for(const auto &v:mesh.v) if(v.m[0]==M_PERSON && v.m[2]==BS_SKIN && v.m[3]!=204 && v.m[3]!=205){
            fprintf(stderr,"unexpected skin layer %d actor %d tier %d\n",v.m[3],i,tier);
            assert(false);
          }
        }
        for(auto j:mesh.i) assert(j<mesh.v.size());
        int hands[2]={},skin=0, shoes=0;
        for(const auto &v:mesh.v) {
          assert(std::isfinite(dot(v.p,v.p)) && len(v.p-sk.j[J_PELVIS])<2.5f);
          shoes += v.m[0]==M_PERSON && v.m[2]==BS_SHOE;
          skin += v.m[0]==M_PERSON && v.m[2]==BS_SKIN && v.m[3]>=200 && v.m[3]<=205;
          if(v.m[0]==M_PERSON && v.m[2]==BS_SKIN) for(int side=0;side<2;side++)
            hands[side]+=len(v.p-sk.j[side?J_HAR:J_HAL])<.126f;
        }
        assert(shoes>0);
        if(!skin || !hands[0] || !hands[1]){
          fprintf(stderr,"actor=%d tier=%d skin=%d near wrists=%d/%d\n",i,tier,skin,hands[0],hands[1]);
          assert(skin>0 && hands[0]>0 && hands[1]>0);
        }
      }
    };
    int checked=0;
    for(int i=0;i<(int)residents.size();i++){
      const Look &l=residents[i];
      if(l.hero || l.suit==Bodies::SU_BARE) continue;
      assert(gBodies.street(l));
      place(0,i%10,base);
      s.npc[0].look=gWardrobe.put(l);
      auto sk=personSkel(s.npc[0],l,s);
      verify(i,sk,l);
      ++checked;
    }
    for(int k=0;k<2;k++) for(bool passenger:{false,true}) for(float turn:{-.45f,.45f}) {
      auto l=cast[k]; l.bag=0; l.hold=0;
      auto sk=CarArt::sit(carArt.info[VK_CAB],VEH[VK_CAB].seat,turn,passenger);
      verify(100+k,sk,l);
    }
    fprintf(stderr,"street cast: %d outfits/people and 8 cabin poses x 3 tiers verified\n",checked);
    assert(!gBodies.streetHead[0][0].x.empty());
    s.npc[0].id=-1;
  }
  if(getenv("FACE")){
    place(0,0,base);
    auto &o=s.npc[0];
    auto sk=personSkel(o,cast[0],s);
    View v; v.at=sk.j[J_HEAD]; v.eye=v.at+vec3{-.94f,.03f,.12f}; v.fov=.43f;
    float start=0;
    for(int k=0;k<720;k++) if(expressionOf(o,k/60.f).w[Bodies::MO_BLINK]>.92f){start=k/60.f;break;}
    if(getenv("START"))start=atof(getenv("START"));
    fprintf(stderr,"first blink %.5f\n",start);
    for(int k=-16;k<90;k++){
      s.t=start+(k-25)/30.f;
      o.talk=k>=35 && k<80 ? .76f:0;
      o.gaze=k<35?-.6f:.9f;
      frame(v);
      if(k>=0)png(dir+"/f"+std::to_string(k)+".png");
    }
    for(int actor : {0,1,2,3}){
      place(0,actor,base);
      auto sk=personSkel(o,cast[actor],s);
      v.at=sk.j[J_HEAD];v.eye=v.at+vec3{-.92f,.01f,-.08f};
      for(int j=0;j<1800;j++) if(expressionOf(o,j/120.f).w[Bodies::MO_BLINK]>.985f){s.t=j/120.f;break;}
      for(int hour : {15,22}){
        gEnv.hour=s.hour=hour;
        take(v,"lid"+std::to_string(actor)+"-"+std::to_string(hour));
      }
    }
    W.shut();_Exit(0);
  }
  if(!getenv("BENCH_ONLY")) {
    for(int i=0;i<10;i++){
      place(0,i,base);
      auto sk=personSkel(s.npc[0],cast[i],s);
      View v; v.at=sk.j[J_HEAD]; v.eye=v.at+vec3{-.94f,.03f,.25f}; v.fov=.43f;
      take(v,"face"+std::to_string(i));
      if(i<2 || getenv("ALL_SUITS")){
        v.at=base+vec3{0,.92f,0}; v.eye=v.at+vec3{-3.2f,.2f,.9f}; v.fov=.68f;
        take(v,"stand"+std::to_string(i));
      }
    }
  }
  if(getenv("PORTRAITS_ONLY")) { W.shut(); _Exit(0); }
  for(int count:{2,10,20}){
    if(count==20 && !getenv("STRESS")) break;
    gEnv.hour=15;
    for(int i=0;i<count;i++)place(i,i%10,base+vec3{float(i/5)*1.5f,0,(i%5-(count==2?.5f:2.f))*.92f+(i/5)*.49f});
    for(int i=10;i<count;i++){
      s.npc[i].id=20+i;
      s.npc[i].look=gWardrobe.put(residents[i]);
    }
    View v; v.at=base+vec3{0,.98f,0}; v.eye=v.at+vec3{-3.65f,.4f,0}; v.fov=.8f;
    if(!getenv("BENCH_ONLY"))take(v,"day"+std::to_string(count));
    for(int i=0;i<35;i++)frame(v);
    glFinish();
    std::vector<double> dt,gpu;
    double start=ms(),last=start;
    for(int k=0;k<120;k++){
      s.t+=1.f/60;
      for(int i=0;i<count;i++)s.npc[i].yaw=PI+.22f*sinf(s.t*2.f+i);
      frame(v);
      auto now=ms(); dt.push_back(now-last);last=now;gpu.push_back(gfxGpuMs());
    }
    glFinish(); double elapsed=ms()-start;
    std::sort(dt.begin(),dt.end()); std::sort(gpu.begin(),gpu.end());
    rusage usage{};getrusage(RUSAGE_SELF,&usage);
    fprintf(stderr,"crowd %d %dx%d %.1f FPS %.2f ms submit95 %.2f GPU50 %.2f peak %.0f MiB\n",count,R.W,R.H,120000/elapsed,elapsed/120,dt[114],gpu[60],usage.ru_maxrss/1048576.);
    if(count==10 && !getenv("BENCH_ONLY")){
      for (int i=0;i<10;i++) { s.npc[i].speed=1.35f; s.npc[i].phase=i*.96f; }
      take(v,"walk");
      gEnv.hour=22;take(v,"night");
    }
  }
  if(!getenv("BENCH_ONLY")) {
    gEnv.hour=15;
    for(auto &o:s.npc) o.id=-1;
    View v; v.at=base+vec3{0,.92f,0}; v.eye=v.at+vec3{-3.25f,.2f,1.3f}; v.fov=.68f;
    if(getenv("ROLES")) for(int from:{10,15,20,25,30,35,40}){
      for(auto &o:s.npc) o.id=-1;
      for(int j=0;j<5 && from+j<(int)residents.size();j++){
        place(j,j,base+vec3{0,0,(j-2.f)*.82f});
        s.npc[j].look=gWardrobe.put(residents[from+j]);
      }
      View group=v; group.eye=group.at+vec3{-3.8f,.06f,0};
      take(group,"group"+std::to_string(from));
    }
    for(auto &o:s.npc) o.id=-1;
    for (int pose:{PK_RUN,PK_SIT,PK_COWER,PK_HANDSUP,PK_FALLEN,PK_NONE}) {
      for(int i=0;i<2;++i){
        place(i,i,base+vec3{0,pose==PK_SIT?.48f:0.f,(i-.5f)*1.25f});
        auto &o=s.npc[i]; o.pose=pose; o.a=1; o.phase=i+.6f;
        if(pose==PK_RUN){o.speed=4.2f;o.b=1;}
        if(pose==PK_NONE){o.talk=.86f;o.gaze=.8f;}
      }
      take(v,"pose"+std::to_string(pose));
    }
  }
  W.shut(); _Exit(0);
}
