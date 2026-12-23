// First person: pictures of hands and weapons, and a run through everything that has rules. Never reads or writes the saved game.
//   fps gl|metal shots DIR [name]     GRIDLOCK_TUNE=file sets the numbers of tune() without a new build
//   fps gl|metal rules
#define LOOK_LIBRARY
#include "look.cpp"
#include <sys/time.h>
static int bad = 0;
static void check(bool ok, const char *what) {
  fprintf(stderr, "%s  %s\n", ok ? "ok  " : "FAIL", what);
  bad += !ok;
}
static void press(int k) { game.in.hit[k] = true, step(1); }
static void hold_(int k, bool d) { game.in.hit[k] = d && !game.in.down[k], game.in.down[k] = d; }
static void start() {
  game.in = Input();
  game.in.hit[K_OK] = true;
  step(2);
  R.lite = false;
  hud.help = false;
  gEnv.rate = 0;
  player.toFoot({-33, 0, -1}, 0);
  mcam.yaw = 0, mcam.pitch = 0;
  hero.has[WP_BAT] = true;
  step(50);
}
static void calm() { for (int &o : life.ragOf) o = -1;  /* the tests overwrite whoever lay there */  // an empty street
  for (auto &n : life.npc) n.on = false;
}
int main(int argc, char **argv) {
  if (argc < 3) return 1;
  const bool shots = !strcmp(argv[2], "shots");
  if (!shots) w = 320, h = 180, quick = true;
  boot(!strcmp(argv[1], "metal"));
  struct StopWorkers { ~StopWorkers() { W.shut(); } } stopWorkers;
  start();
  if (shots) {
    const std::string dir = argv[3], only = argc > 4 ? argv[4] : "";
    auto shot = [&](const char *n) {
      if (only.empty() || std::string(n).find(only) != std::string::npos) png(dir + "/" + n + ".png");
    };
    gEnv.hour = 15;
    if (only == "street") {  // staged: a thief with a purse (0-2), two men fighting (3-5)
      const vec3 home = hero.p;
      quick = true, missions.cur = -1, police.clear();
      for (int k = 0; k < 2; k++) {
        calm(), street.end(1e9f);
        hero.p = home, mcam.yaw = cam.yaw = 0, mcam.pitch = 0, step(2);
        for (int i : {0, 1}) {
          auto &n = life.npc[i];
          n = Life::Npc(), n.on = true, n.id = 200 + i, n.guts = .9f, n.p = home + vec3{9.5f, 0, i * 1.6f - .8f};
          n.p.y = W.ground(n.p.x, n.p.z, n.p.y + 1).y;
          Rng g(31 + i * 7);
          n.look = citizenLook(g), n.look.hold = 0, n.lk = gWardrobe.put(n.look), n.want = 1.3f, n.link = life.net.find(n.p, 60);
        }
        k ? street.row() : street.snatch();
        for (int f = 0; f < 3; f++) quick = true, step(k ? 45 : 22), quick = false, step(4), png(dir + "/street" + std::to_string(k * 3 + f) + ".png");
      }
      return 0;
    }
    if (only == "cockpit") {
      quick = true;
      calm();
      gEnv.hour = 15.f;
      // 1) LHD sedan cockpit view while turning
      const int sd = cars.spawn(VK_SEDAN, {-30, .1f, 0}, 0, VM_SIM);
      cars.v[sd].driver = DR_NONE;
      player.toFoot(player.doorSpot(cars.v[sd], -1), 0), step(15);
      player.beginEnter(sd);
      for (int i = 0; i < 400 && hero.mode != PM_CAR; i++) step(1);
      mcam.mode = cam.mode = 3;
      hold_(K_RIGHT, true), step(18);
      quick = false;
      step(4);
      png(dir + "/cockpit-sedan.png");
      hold_(K_RIGHT, false);
      // 2) RHD Civic Type R cockpit view on 46th Street
      quick = true;
      player.toFoot({-44, .14f, stZ(46) + 7}, -PI / 2), step(55);
      int cv = -1;
      for (auto &c : cars.v)
        if (c.on && c.kind == VK_CIVIC && !c.locked) { cv = c.id; break; }
      if (cv >= 0) {
        player.toFoot(player.doorSpot(cars.v[cv], 1), -PI / 2), step(20);
        player.beginEnter(cv);
        for (int i = 0; i < 400 && hero.mode != PM_CAR; i++) step(1);
        mcam.mode = cam.mode = 3;
        hold_(K_LEFT, true), step(14);
        quick = false;
        step(4);
        png(dir + "/cockpit-civic.png");
        hold_(K_LEFT, false);
      }
      return 0;
    }
    if(only=="response"){
      quick=true; calm();
      auto fired=[&](int fx,long from){
        for(long i=from;i<snd.notes;i++) if(snd.note[i%Audio::NOTES].sfx==fx) return true;
        return false;
      };
      vec3 origin{Ridge::homes[1],Ridge::top+.14f,Ridge::front-2.5f};
      W.stream(origin,{},true); player.toFoot(origin,PI/2); mcam.yaw=PI/2;
      press(K_3);step(48);
      fps.bodycam=2;
      long start=snd.notes;
      press(K_FIRE);
      check(fired(SX_ROOM_HIT,start),"short early return under the ceiling");
      step(2);
      vec3 d{0,0,1}; fps.beam=d;
      check(fps.followBeam(d,1.f/60,0).y>.025f,"beam lifts with pistol recoil");
      // quick mode draws only once per 30 steps. Exercise the lamp at the
      // actual presentation rate, including settling after a small pan.
      float worst=0;
      for(int hz:{30,60,120}){
        auto controller=fps;
        controller.beam=norm(vec3{.2f,.09f,1});
        vec3 aim{};
        for(int frame=0;frame<hz*3/4;frame++){
          controller.settle(1.f/hz,false);
          aim=controller.followBeam(d,1.f/hz,0);
        }
        worst=std::max(worst,len(aim-d));
      }
      check(worst<.0001f,"beam settles back on line at 30, 60 and 120 Hz");
      step(44);
      for(auto &c:viewmodel.brass)c.age=10;
      auto hit=[&](vec3 p){
        auto &c=viewmodel.brass[0];
        c={p,{0,-3,0},0,0,.019f,0};
        long n=snd.notes;
        viewmodel.animateCases(DT);
        return fired(SX_CASING,n);
      };
      check(hit(origin+vec3{0,.012f,0}),"brass rings on floorboards");
      vec3 lawn=origin+vec3{5,-.129f,12};
      check(W.ground(lawn.x,lawn.z,lawn.y+.1f).surf==SF_GRASS && !hit(lawn),"grass absorbs the case");
      player.toFoot(lawn,-PI/2);step(28);start=snd.notes;
      press(K_FIRE);
      check(fired(SX_SHOT,start) && !fired(SX_ROOM_HIT,start),"outdoor shot has no ceiling return");
      for(int type:{SX_CASING,SX_ROOM_HIT,SX_CRASH}){
        Noises f;
        auto bank=f.get(type);
        float peak=0; bool finite=true;
        for(auto &wave:bank) for(float y:wave) { finite &= std::isfinite(y);peak=std::max(peak,fabsf(y)); }
        check(finite && peak>.05f && peak<=1,"synthesized samples in range");
      }
      return bad?2:0;
    }
    if(only=="climb"){
      using namespace Ridge;
      quick=true; calm(); gEnv.hour=16.5f;
      vec3 startAt{NJ_AV[2]+1.7f,NJ_Y+.025f,gate+9.f};
      W.stream(startAt,{},true); player.toFoot(startAt,-PI/2);step(8);
      int id=cars.spawn(VK_CIVIC,startAt,-PI/2);
      if(id<0)return 2;
      player.enter(id); auto &car=cars.v[id];
      float error=0,altitude=0;
      int shot=0;
      for(int f=0;f<1200 && hero.mode==PM_CAR;++f){
        float d=gate-car.p.z;
        if(d>164) break;
        float aim=10.f;
        vec3 goal{pathX(2,d+aim)+1.7f,car.p.y,car.p.z-aim};
        float e=dot(norm(flat(goal-car.p)),car.right());
        game.in.ax=clampf(e*1.72f,-1,1);
        hold_(K_UP,car.speed()<14);
        step(1);
        altitude=std::max(altitude,car.p.y-NJ_Y);
        error=std::max(error,fabsf(car.p.x-pathX(2,gate-car.p.z)-1.7f));
        if(shot<3 && d>28+shot*54){
          View v; v.eye=car.at({-6,1.94f,1.32f}); v.at=car.at({1,.94f,0}); v.fov=.90f;
          for(int i=0;i<8;i++){game.draw(v,1.f/60,fb,w,h,1,false);done();}
          png(dir+"/drive"+std::to_string(++shot)+".png");
        }
      }
      hold_(K_UP,false); game.in.ax=0;
      fprintf(stderr,"%.2f m north of gate, %.2f m climb, %.2f m max deviation\n",gate-car.p.z,altitude,error);
      check(gate-car.p.z>=164 && altitude>10,"drive from street grid up the winding hill");
      check(error<2.6f && hero.mode==PM_CAR && car.health>.95f,"remains on road without crashing");
      return bad?2:0;
    }
    if(only=="action"){
      quick=true; calm();
      const vec3 p{Ridge::homes[1],Ridge::top+.14f,Ridge::front+1.42f};
      W.stream(p,{},true); player.toFoot(p,PI/2); mcam.yaw=PI/2; mcam.pitch=0;
      auto snap=[&](const char *name){
        quick=false; step(1); png(dir+"/"+name+".png");quick=true;
      };
      quick=false; step(52); quick=true;
      press(K_6); step(53);
      snap("rifle-ready");
      check(R.heldOn && hero.weapon==WP_RIFLE,"rifle drawn");
      unsigned cases=viewmodel.nextBrass;
      press(K_FIRE);step(8);snap("rifle-recoil");
      check(viewmodel.nextBrass==cases && fps.mag[WP_RIFLE]==4,"case stays until the bolt opens");
      step(14);snap("rifle-cycle");
      check(viewmodel.nextBrass==cases+1,"one rifle case ejected on extraction");
      step(38);snap("rifle-return");
      check(viewmodel.nextBrass==cases+1 && player.fireT<=0,"action closed, ready again");
      hold_(K_AIM,true);step(42);snap("optic");
      check(mcam.fov<.32f && !R.heldOn,"optical sight and magnification");
      hold_(K_AIM,false);step(38);
      press(K_3);step(48);snap("service");
      press(K_4);step(48);snap("compact");
      return bad?2:0;
    }
    if(only=="tyres"){
      quick=true; calm();
      const float outer=steerAt(VK_CIVIC,0,.41f), inner=steerAt(VK_CIVIC,1,.41f);
      check(inner>.41f && outer<.41f && fabsf(inner+steerAt(VK_CIVIC,0,-.41f))<.0001f &&
        steerAt(VK_CIVIC,3,.41f)==0,"inside front wheel turns more in both directions");
      auto grass=tyrePatch(SF_GRASS,0,17,0,false,false);
      auto road=tyrePatch(SF_ASPHALT,0,17,0,false,false);
      auto dirt=tyrePatch(SF_DIRT,0,17,0,false,false);
      auto wreck=tyrePatch(SF_ASPHALT,0,17,.19f,true,false);
      check(grass.drag>dirt.drag && dirt.drag>road.drag && road.friction>dirt.friction,"rolling losses and grip");
      check(wreck.drag>road.drag && wreck.friction<road.friction,"damaged wheels pull and scrub");
      check(tyrePatch(SF_DIRT,1,17,0,false,false).friction<dirt.friction &&
            tyrePatch(SF_DIRT,0,17,0,false,true).drag<dirt.drag,"rain and SUV response");
      auto brake=[&](bool gravel){
        const vec3 p=gravel?vec3{-1560,Ridge::top+.02f,Ridge::gate-226}:vec3{-1650,Ridge::top+.02f,Ridge::gate-Ridge::crest+1.6f};
        float yaw=gravel?PI/2:0;
        W.stream(p,{},true); player.toFoot(p,yaw); step(8);
        int id=cars.spawn(VK_CIVIC,p,yaw);
        if(id<0)return -1.f;
        player.enter(id); auto &car=cars.v[id];
        step(18);
        const vec3 at=car.p;
        car.v=car.fwd()*17;
        for(float &omega:car.wv) omega=17/car.s().wheelR;
        hold_(K_DOWN,true);
        int ticks=0;
        while(car.speed()>1.3f && ticks++<350) step(1);
        hold_(K_DOWN,false);
        float dist=len(flat(car.p-at));
        fprintf(stderr,"%s %.2f m, %d ticks, final speed %.2f\n",gravel?"dirt":"road",dist,ticks,car.speed());
        check(ticks>20 && ticks<350 && hero.mode==PM_CAR && dist>5 && dist<48,"controlled stop from 17 m/s");
        player.toFoot(p,yaw);
        return dist;
      };
      gEnv.wet=gEnv.rain=0;
      float dry=brake(false), loose=brake(true);
      check(loose>dry*1.12f,"longer stopping distance on gravel");
      return bad?2:0;
    }
    if (only=="ridge") {
      using namespace Ridge;
      quick=true; calm(); gEnv.hour=16.5f;
      auto move=[&](vec3 p,float yaw){
        W.stream(p,{},true); player.toFoot(p,yaw); mcam.yaw=yaw; mcam.pitch=0; step(24);
      };
      auto pic=[&](std::string name,vec3 p,vec3 at,float fov=.93f){
        View v; v.eye=p; v.at=at; v.fov=fov;v.focus=len(at-p);
        for(int i=0;i<8;i++){game.draw(v,1.f/60,fb,w,h,1,false);done();}
        png(dir+"/"+name+".png");
      };
      float grade=0; int blocked=0; float length=0;
      move({-1560,40.1f,gate+9},-PI/2);
      routes([&](int i,int j,vec2 a,vec2 b){
        float slope=fabsf(terrainY(a.x,a.y)-terrainY(b.x,b.y))/len(b-a);
        grade=std::max(grade,slope); length+=len(b-a);
        for(float offset:{-2.f,0.f,2.f}){
          vec2 p=a+norm(vec2{b.y-a.y,a.x-b.x})*offset;
          float y=terrainY(p.x,p.y);
          if(W.ground(p.x,p.y,y+1.6f).y>y+.17f)++blocked;
        }
      });
      fprintf(stderr,"%.1f m track, grade %.3f, raised %d\n",length,grade,blocked);
      check(grade<.145f && !blocked,"three clear approaches");
      check(W.ground(-1560,gate-2,45).surf==SF_DIRT && W.ground(-1740,gate-2,45).surf==SF_ASPHALT,"separate gravel and paved contacts");
      move({-1550,top+.1f,gate-crest},PI);
      pic("panorama",{-1568,114,-1180},{-1588,52,-1300},.86f);
      pic("highway",{-1578,top+1.52f,gate-crest+1.2f},{-1654,top,-1305});
      int access=0;
      for(float x:homes){
        vec3 o{x,top,Ridge::front};
        move(o+vec3{0,.05f,5},-PI/2);
        if(x==homes[1]){
          move(o+vec3{10,.05f,7},-PI/2);
          pic("cottage",o+vec3{-6.8f,1.83f,10},o+vec3{0,2.1f,-1},.85f);
          pic("lounge",o+vec3{.58f,1.72f,-2.16f},o+vec3{-3.2f,1.25f,-3.3f},1.13f);
          pic("kitchen",o+vec3{-1.1f,1.65f,-1.8f},o+vec3{3.4f,1.35f,-3.6f},.95f);
          pic("room",o+vec3{1.25f,1.63f,-7.77f},o+vec3{-3,1.27f,-6.8f},1.03f);
          move(o+vec3{0,.05f,5},-PI/2);
        }
        hold_(K_UP,true); for(int j=0;j<240 && hero.p.z>Ridge::front-6;++j) step(1); hold_(K_UP,false); step(5);
        fprintf(stderr,"door %.1f reached %.2f %.2f %.2f\n",x,hero.p.x,hero.p.y,hero.p.z);
        check(hero.p.z<Ridge::front-5 && fabsf(hero.p.y-top-.14f)<.1f,"walk to bedroom");
        hold_(K_DOWN,true);for(int j=0;j<250 && hero.p.z<Ridge::front+3;++j) step(1);hold_(K_DOWN,false);step(6);
        check(hero.p.z>Ridge::front+2.2f && fabsf(hero.p.y-top)<.1f,"walk back outside");
        for(auto &c:cars.v) if(c.on && !c.locked && len(c.p-(o+vec3{1,0,13}))<3)++access;
      }
      fprintf(stderr,"cars %d\n",access);
      check(access>=3,"parked cars at the houses");
      vec2 a=route(2,75),b=route(2,118);
      move({a.x,height(a.x,a.y)+.08f,a.y},-PI/2);
      pic("country",{a.x,height(a.x,a.y)+1.55f,a.y},{b.x,height(b.x,b.y)+.84f,b.y});
      return bad?2:0;
    }
    if (only=="cover") {
      calm();
      const int first=cars.spawn(VK_NSX,{-21,0,-1},PI/2);
      const int next=cars.spawn(VK_NSX,{-21,0,4},PI/2);
      const int k=police.person(AR_COP,{-18,0,-1},PI,WP_PISTOL);
      if(first<0 || next<0 || k<0) return 2;
      Actor &n=police.a[k];
      n.sees=true; n.job=Actor::HUNT; n.think=0; n.fire=3;
      auto tick=[&](){police.shootout(k,hero.p,len(n.p-hero.p),1.f/60);};
      tick();
      check(n.cover==first && n.sheltered(),"chooses nearby parked car");
      cars.v[first].v={0,0,-4};
      tick();
      check(n.cover==next && n.sheltered(),"leaves driving car for second cover");
      cars.v[next].wrecked=true;
      tick();
      check(n.cover!=next && n.cover!=first,"abandons wreck too");
      return bad?2:0;
    }
    if (only=="chase") {
      // A real driving input on 10th Ave, with live traffic and officers in pursuit.
      const vec3 startAt{avX(A10),.02f,stZ(47)-46};
      const float yaw=-PI/2;
      quick=true; player.toFoot(startAt,yaw); step(6);
      const int id=cars.spawn(VK_CIVIC,startAt,yaw);
      if(id<0) return 2;
      auto &car=cars.v[id];
      player.enter(id); hero.heat=2.6f;
      car.v=car.fwd()*16.f;
      for(float &omega:car.wv) omega=16.f/car.s().wheelR;
      const int cop=police.unit(VK_POLICE,startAt+vec3{0,0,16},yaw,2,Squad::CHASE);
      check(cop>=0,"police pursuit present");
      hold_(K_UP,true);
      int nearby=0, follow=0, junctions=0;
      float far=0;
      int samples=0, firstFace=R.cityProbe.updates; double worst=0,total=0;
      for(int f=0;f<800 && hero.mode==PM_CAR;f++){
        const float err=car.p.x-startAt.x+car.fwd().x*10.f;
        hold_(K_LEFT,err>.35f); hold_(K_RIGHT,err<-.35f);
        step(1);
        far=std::max(far,startAt.z-car.p.z);
        int count=0;
        for(auto &c:cars.v) if(c.on && c.driver==DR_CIVIL && len(c.p-car.p)<90) ++count;
        nearby=std::max(nearby,count);
        if(cop>=0 && police.u[cop].on && police.u[cop].car>=0){
          const Squad &s=police.u[cop];
          const auto &patrol=cars.v[s.car];
          if(patrol.on && patrol.gen==s.gen && len(patrol.p-car.p)<80) ++follow;
        }
        if(car.p.z<stZ(48+junctions)-7 && fabsf(car.p.x-startAt.x)<9) ++junctions;
        if(f%8==0 && f>40) {
          View v; v.eye=car.at({-6,2.1f,2.25f}); v.at=car.at({1,.71f,0}); v.fov=.93f;
          auto t=ms(); game.draw(v,1.f/60,fb,w,h,1,false); done();
          double dt=ms()-t; total+=dt; worst=std::max(worst,dt); ++samples;
          if(f==96 || f==216 || f==360 || f==440 || f==648) png(dir+"/run"+std::to_string(f)+".png");
        }
        if(junctions>=4) break;
      }
      hold_(K_UP,false); hold_(K_LEFT,false); hold_(K_RIGHT,false);
      fprintf(stderr,"%.1f m north, %d intersections, peak %d civilian cars, followed %d frames, %d draws %.2f mean %.2f worst ms\n",
              far,junctions,nearby,follow,samples,total/std::max(samples,1),worst);
      fprintf(stderr,"%d city faces including regular game views\n",R.cityProbe.updates-firstFace);
      check(follow>60 && nearby>0,"pursuit runs with civilian traffic");
      check(junctions>=2,"drives across multiple intersections");
      return bad?2:0;
    }
    if (only=="damage") {
      quick=true; calm();
      vec3 d{0,0,1}, p{};
      bool found=false;
      for(int x=-105;x<130 && !found;++x) {
        vec3 o{float(x),1.28f,6};
        int id=-1;
        float t=W.ray(o,d,13,true,&id);
        Breach b; b.r=2.32f; b.seed=937u+31u*(uint32_t)W.version;
        if((x<-60 || x>18) && t>2 && t<13 && carsRay(o,d,t)>=t && W.measure(b,o+d*t,-d,id) && !b.in && b.foot && std::min(b.lf,b.rt)>1.25f) {
          p=o+d*t; found=true;
        }
      }
      check(found,"found intact street facade"); if (!found) return 2;
      player.toFoot({p.x,.18f,p.z-2.55f},PI/2); mcam.yaw=PI/2; step(20);
      auto snap=[&](std::string name) {
        View v; v.eye=p-d*7+vec3{1.7f,.64f,0}; v.at=p+vec3{0,.62f,0}; v.fov=.84f; v.focus=7;
        game.draw(v,1.f/60,fb,w,h,1,false); done(); png(dir+"/"+name+".png");
      };
      snap("wall");
      const double begun=ms();
      gEvents.push(EV_EXPLODE,p-d*1.1f,1,-1,DR_PLAYER); step(4);
      const double colliders=ms();
      check(W.hurt.size()==1,"blast opens one wall"); if(W.hurt.empty()) return 2;
      Breach b=W.hurt.back();
      auto &tile=*W.tile[b.tile];
      for(int wait=0; wait<2500 && tile.made!=tile.rev; ++wait){
        W.stream(p,{},true); std::this_thread::sleep_for(std::chrono::milliseconds(2));
      }
      fprintf(stderr,"4 sim frames incl. collision %.2f ms, updated mesh ready after %.2f ms\n",colliders-begun,ms()-begun);
      check(tile.made==tile.rev,"updated mesh committed");
      step(72); snap("breach");
      auto open=[&](){return W.ray(b.c+b.n*.85f,-b.n,1.85f,true)>1.7f;};
      check(open(),"line of sight through new opening");
      check(!breakFront({EV_WALL,p,25,-1,0,-d}) && W.hurt.size()==1,"duplicate impact ignored");
      player.toFoot({b.c.x,.18f,b.c.z-1.42f},PI/2); mcam.yaw=PI/2; step(3);
      hold_(K_UP,true); step(70); hold_(K_UP,false);
      fprintf(stderr,"wall %.2f %.2f player %.2f %.2f %.2f\n",p.x,p.z,hero.p.x,hero.p.y,hero.p.z);
      check(dot(hero.p-b.c,b.n)<-.4f,"walk inside");
      quick=false; step(2); png(dir+"/inside.png"); quick=true;
      W.stream({1200,0,800},{},true); W.stream(p,{},true);
      check(open(),"breach reloads after streaming");
      W.restore({}); W.stream(p,{},true);
      check(!open() && W.hurt.empty(),"new run restores solid");
      check(breakFront({EV_WALL,p,25,-1,0,-d}) && open(),"direct hard impact opens wall");
      W.restore({}); W.stream(p,{},true);
      vec3 launch{p.x,.02f,p.z-8};
      player.toFoot(launch,PI/2); calm();
      int i=cars.spawn(VK_CIVIC,launch,PI/2);
      if(i<0) return 2;
      player.enter(i);
      auto &car=cars.v[i];
      car.v=d*30;
      for(float &omega:car.wv) omega=30/car.s().wheelR;
      hold_(K_UP,true);
      for(int n=0;n<40 && W.hurt.empty();++n) step(1);
      hold_(K_UP,false);
      fprintf(stderr,"impact at %.2f %.2f, breaches %zu\n",car.p.x,car.p.z,W.hurt.size());
      check(!W.hurt.empty() && open(),"vehicle contact produces a real breach");
      return bad?2:0;
    }
    if (only=="world") {
      auto capture=[&](std::string name) {
        quick=false; step(2); png(dir+"/"+name+".png"); quick=true;
      };
      quick=true; calm();
      char folder[]="/private/tmp/gridlock-phone-XXXXXX";
      if(!mkdtemp(folder)) return 3;
      saves.dir=folder; saves.off=false;
      press(K_PHONE); step(210);
      capture("phone");
      auto &phone=IFone::phone;
      check(phone.active() && phone.os.ready(),"phone boots");
      phone.camOpen(true);
      phone.camShoot(0);
      capture("album");
      check(phone.gallery.photo[0]!=0,"shutter captured the street");
      phone.gallery.finishShot(true);
      check(phone.gallery.result.saved,"shutter writes photo and index");
      phone.camOpen(false);
      press(K_PHONE); step(70);
      phone.quit();
      unlink((std::string(folder)+"/IFONE Photos/"+phone.gallery.names[0]).c_str());
      rmdir((std::string(folder)+"/IFONE Photos").c_str());
      unlink((std::string(folder)+"/ifone.txt").c_str());
      unlink((std::string(folder)+"/save.txt").c_str());
      saves.off=true; saves.dir.clear();
      if(rmdir(folder)) fprintf(stderr,"inspect test folder %s\n",folder);
      check(!phone.active(),"phone closes");
      press(K_PAUSE); front.page=Front::OPTIONS; front.opt=12; step(18);
      capture("options"); press(K_PAUSE); step(12); press(K_PAUSE); step(14);
      check(game.mode==Game::PLAY,"resume after options");
      for(int i=0;i<2;i++) {
        auto &room=inter.rooms[i];
        player.toFoot(room.door,0); step(40); press(K_ACT); step(105);
        fprintf(stderr,"room %d at %.1f %.1f %.1f\n",gInside,hero.p.x,hero.p.y,hero.p.z);
        check(gInside==i && len(hero.p-inter.rooms[i].p)<5,"keeper room has solid floor");
        check(inter.keeperSlot[i]>=0 && life.npc[inter.keeperSlot[i]].vendor, "staff survives district change");
        mcam.yaw=PI+.36f; step(16); capture(i?"depot":"second");
        if(!i){
          player.toFoot(room.p+vec3{.2f,.08f,-1.84f},-PI/2);
          mcam.yaw=-PI/2; step(20); press(K_ACT);
          check(gShopMenu,"open store at counter");
          capture("gear"); hero.cash=900;
          press(K_ACT); step(3);
          check(gGearOwned&1 && gGear[0]==0 && hero.cash==900-GEAR[0].price,"gear bought once");
          press(K_X);
          player.toFoot(room.p+vec3{3.4f,.08f,0},PI); step(25);
        }
        press(K_ACT); step(100);
        check(gInside==-1 && len(hero.p-inter.rooms[i].door)<4,"street return");
      }
      return bad?2:0;
    }
    if (only=="bodycam") {
      calm();
      quick=true;
      auto still=[&](const char *name,int setting) {
        fps.bodycam=setting;
        step(35);
        quick=false;
        step(3);
        png(dir+"/"+name+".png");
        quick=true;
      };
      press(K_3);
      still("standard",0);
      still("wide",1);
      hold_(K_AIM,true); still("sight",1);
      hold_(K_AIM,false); press(K_4); still("wide-smg",1);
      gEnv.hour=23;
      player.toFoot({.5f,.2f,-12.7f},-2.84f);
      mcam.yaw=-2.84f; mcam.pitch=.12f;
      still("shop",1);
      auto middle=[&]{ std::vector<uint8_t> q(40*40*4); glReadPixels(w/2-20,h/2+40,40,40,GL_RGBA,GL_UNSIGNED_BYTE,q.data()); int n=0; for(size_t i=0;i<q.size();i++) if(i%4<3) n+=q[i]; return n; };
      const int dark=middle(); still("light",2);
      check(middle()>dark*1.25f,"the bodycam light reaches the wall in front");
      press(K_PAUSE);
      front.page=Front::OPTIONS;
      front.opt=10;
      quick=false; step(20);
      png(dir+"/body-options.png");
      return 0;
    }
    if (only=="block") {
      calm();
      auto go = [&](vec3 p,float yaw,float pitch,const char *label) {
        player.toFoot(p,yaw); mcam.yaw=yaw; mcam.pitch=pitch; quick=true; step(28); quick=false; step(2);
        for (int i=0;i<200 && !rooms.ready(p);i++) usleep(20000), step(1);
        step(12);
        png(dir+"/"+label+".png");
      };
      go({1,0,-1},-PI/2,-.15f,"shops");
      go({.5f,.2f,-12.7f},-2.84f,.12f,"deli");
      go({6,.2f,-12.38f},-2.10f,.12f,"pizza");
      go({Deli::ladderX,.2f,-9.27f},-PI/2,-.55f,"ladder");
      go({-14.75f,.2f,-12.1f},-1.89f,.52f,"records");
      go({-52,.2f,-12.1f},-1.89f,.52f,"video");
      go({.4f,.2f,-12.3f},PI*.93f,.16f,"deli-clerk");
      go({7.6f,.2f,-12.3f},PI*1.13f,.10f,"pizza-room");
      go({-12.6f,.2f,-12.3f},PI*1.13f,.13f,"records-room");
      go({-50.4f,.2f,-12.3f},PI*1.13f,.13f,"video-room");
      go({1,Deli::roof,-12.17f},PI/2,.67f,"roof");
      press(K_6); quick=true; step(45); hold_(K_AIM,true); step(38); quick=false; step(2);
      png(dir+"/rooftop-scope.png");
      return 0;
    }
    if (only=="doors") {  // what tells an open place from a painted front
      calm();
      auto go = [&](vec3 p,float yaw,float pitch,const char *label) {
        player.toFoot(p,yaw); mcam.yaw=yaw; mcam.pitch=pitch; quick=true; step(28); quick=false; step(2);
        for (int i=0;i<200 && !rooms.ready(p);i++) usleep(20000), step(1);
        step(12);
        png(dir+"/"+label+".png");
      };
      go({4,.2f,-5.5f},-PI/2,0,"open-deli");
      go({-46,.2f,-7},-2.3f,0,"open-video");
      go({Ridge::homes[1]+2,Ridge::top+.1f,Ridge::front+12},-PI/2,0,"open-ridge");
      go({4,.2f,-5.5f},-PI/2,0,"back");
      press(K_PAUSE); front.openMap(true); chart.magTo=1.2f; quick=false; step(40); png(dir+"/open-map.png");
      return 0;
    }
    if (only=="rifle") {
      press(K_6); step(60); shot("rifle");
      hold_(K_AIM,true); step(42); shot("rifle-aim"); return 0;
    }
    if (only=="paint") {
      calm(); quick=true;
      player.toFoot({-44,.14f,stZ(46)+7},-PI/2); mcam.yaw=-PI/2; step(45);
      int found=0;
      for(auto &c:cars.v) if(c.on && (c.kind==VK_CIVIC || c.kind==VK_NSX) && fabsf(c.p.z-stZ(46)-4.85f)<.5f && c.p.x>-61 && c.p.x<-30){
        ++found;
        for(int night=0;night<2;++night){
          gEnv.hour=night?21:15;
          game.advance(1.f/60);
          View v; v.eye=c.at({4.12f,1.43f,-3.85f}); v.at=c.at({.18f,.71f,0}); v.fov=.60f;
          v.focus=len(v.eye-v.at); v.dof=.30f;
          auto draw=[&](){game.draw(v,1.f/60,fb,w,h,1,false); done();};
          std::string name=dir+(c.kind==VK_CIVIC?"/civic":"/nsx")+(night?"Night":"Day");
          R.cityProbe.enabled=false;
          draw(); draw(); png(name+"Off.png");
          R.cityProbe.enabled=true;
          int count=R.cityProbe.updates;
          for(int i=0;i<16;++i){
            draw();
            if(i==4) check(R.cityProbe.weight==0,"no incomplete city texture");
          }
          fprintf(stderr,"faces %d at %.2f %.2f %.2f, target %.2f %.2f\n",R.cityProbe.updates-count,R.cityProbe.at.x,R.cityProbe.at.y,R.cityProbe.at.z,c.p.x,c.p.z);
          check(R.cityProbe.weight>.99f && len(R.cityProbe.at-c.p)<2.5f,"probe follows the visible car");
          check(R.cityProbe.updates-count==6,"stationary shot reuses all six faces");
          png(name+"On.png");
          R.lite=true; draw();
          check(R.cityProbe.weight==0 && R.cityProbe.age==0,"lite drops probe and uses sky");
          R.lite=false;
        }
      }
      check(found==2,"two paint finishes");
      return bad?2:0;
    }
    if (only=="meet") {
      calm();
      quick=true;
      player.toFoot({-44,.14f,stZ(46)+7},-PI/2);
      mcam.yaw=-PI/2;
      step(45);
      auto snap = [&](std::string name,vec3 e,vec3 a,float angle) {
        View v=game.advance(1.f/60);
        if(angle>0) {
          v=View(); v.eye=e; v.at=a; v.fov=angle; v.focus=len(e-a); v.dof=.30f;
        }
        game.draw(v,1.f/60,fb,w,h,1,angle==0);
        done();
        png(dir+"/"+name+".png");
      };
      int civic=-1, types=0;
      for(auto &c : cars.v) if(c.on && honda(c.kind) && fabsf(c.p.z-stZ(46)-4.85f)<.5f && c.p.x>-61 && c.p.x<-30) {
        fprintf(stderr,"%s  %.2f %.2f %.2f locked=%d\n",c.s().name,c.p.x,c.p.y,c.p.z,c.locked);
        types|=1<<(c.kind-VK_CIVIC);
        if(c.kind==VK_CIVIC) civic=c.id;
        const std::string id=std::to_string(c.kind-VK_CIVIC);
        snap("meet"+id,c.at({4.12f,1.43f,-3.85f}),c.at({.18f,.71f,0}),.60f);
        snap("tail"+id,c.at({-4.f,1.27f,-3.67f}),c.at({-.12f,.69f,0}),.62f);
      }
      snap("row",{-24,2.1f,stZ(46)-3.4f},{-43,.57f,stZ(46)+5.42f},.52f);
      if(civic<0 || types!=31) return 2;
      auto &c=cars.v[civic];
      player.enter(c.id);
      hero.weapon=WP_PISTOL;
      step(35);
      hold_(K_AIM,true); mcam.yaw=hero.yaw+1.23f; mcam.pitch=.04f;
      step(36);
      snap("civic-right",c.at({1.3f,1.38f,2.42f}),c.at({-.11f,1.06f,.66f}),.55f);
      mcam.yaw=hero.yaw; step(46);
      snap("civic-play",{}, {},0);
      hold_(K_AIM,false); step(32);
      hold_(K_MANUAL,true); press(K_CAM); hold_(K_MANUAL,false);
      snap("photo",{}, {},0);
      press(K_HELP); press(K_RESET);
      snap("photo-clear",{}, {},0);
      return 0;
    }
    if (only=="driver") {
      calm();
      for (auto &c : cars.v) if(c.on && c.driver<=0 && c.s().cls==VC_CAR && !c.wrecked && len(c.p-hero.p)<35) {
        quick=true;
        player.enter(c.id);
        hero.weapon=WP_PISTOL;
        hero.ammo[WP_PISTOL]=40;
        fps.mag[WP_PISTOL]=8;
        step(35);
        auto aim = [&](float angle) {
          mcam.yaw=hero.yaw+angle;
          mcam.pitch=.035f;
          hold_(K_AIM,true);
          step(44);
        };
        auto capture = [&](std::string name, vec3 eye, vec3 at, float fov) {
          View v=game.advance(1/60.f);
          if(fov>0) {
            v=View();
            v.eye=c.at(eye);
            v.at=c.at(at);
            v.fov=fov;
            v.focus=len(v.eye-v.at);
            v.dof=.35f;
          }
          game.draw(v,1/60.f,fb,w,h,1,fov==0);
          done();
          png(dir+"/"+name+".png");
        };
        const vec3 center{.12f,1.14f,-.70f}, front{1.4f,1.36f,-2.05f};
        aim(0);
        capture("forward",front,center,.56f);
        capture("play",{}, {},0);
        aim(-1.26f);
        capture("side",{.15f,1.22f,-2.9f},center,.53f);
        capture("front",front,center,.55f);
        capture("back",{-1.4f,1.56f,-2.16f},center,.47f);
        hold_(K_FIRE,true);
        for(int i=0;i<10;i++) {
          capture("fire"+std::to_string(i),front,center,.55f);
          hold_(K_FIRE,false);
        }
        aim(-2.87f);
        capture("rear",{-1.3f,1.35f,-2.00f},center,.55f);
        capture("reverse",{}, {},0);
        aim(1.38f);
        capture("right",{.76f,1.3f,2.1f},{.16f,1.12f,-.08f},.48f);
        hero.weapon=WP_SMG;
        aim(-.63f);
        hold_(K_LEFT,true);
        step(8);
        capture("smg",front,center,.58f);
        hold_(K_LEFT,false);
        // Same driver, different window and roof heights. No changes to the playable fleet.
        hero.weapon=WP_PISTOL;
        gEnv.hour=17.8f;
        for (int kind : {VK_SEDAN,VK_SPORT,VK_SUV}) {
          c.kind=kind;
          c.dent=-1;
          c.col=rgb(kind==VK_SPORT ? 0x243b51 : kind==VK_SUV ? 0x344339 : 0x68232b);
          aim(-1.92f);
          const vec3 pivot=c.s().seat + vec3{.015f,.49f,-.41f};
          capture(kind==VK_SPORT ? "sport" : kind==VK_SUV ? "suv" : "sedan",
                  pivot+vec3{.76f,.09f,-1.62f},pivot,.53f);
        }
        return 0;
      }
      return 2;
    }
    if (only=="feel") {  // people along a kerb, from the side; a dropped pistol
      calm();
      float zk=1e9f;
      for (float z=3; z<9 && zk>1e8f; z+=.04f) if (W.ground(-30,z+.04f,1).y-W.ground(-30,z,1).y>.08f) zk=z+.02f;
      for (int i=0;i<4;i++) {
        auto &n=life.npc[i]; n=std::decay_t<decltype(n)>(); n.on=true; n.hp=1; n.id=(int16_t)(900+i); n.mode=Life::M_STAND; n.fuss=99; n.vendor=true;
        n.look=roleLook(RL_CLERK,life.r); n.lk=gWardrobe.put(n.look);
        n.p={-30+i*.9f,0,zk+.02f}; n.p.y=W.ground(n.p.x,n.p.z,1).y; n.yaw=0;
      }
      debris.add(DEB_GUN+WP_PISTOL,{-31.2f,.6f,zk-.7f},quat(),{.06f,0,0},{.1f,.025f,.08f},1,{},{1,2,0},{1,1,1},-1);
      hero.p.z=zk-9;
      for (int i=0;i<90;i++) game.advance(1/60.f);
      for (int k=0;k<2;k++) {
        View v; v.eye=k?vec3{-31.9f,.9f,zk-1.3f}:vec3{-33.2f,.75f,zk+.1f}; v.at=k?vec3{-31.2f,.02f,zk-.7f}:vec3{-29,.45f,zk}; v.fov=.8f;
        for (int i=0;i<12;i++) game.advance(1/60.f), game.draw(v,1/60.f,fb,w,h,1,false), done();
        png(dir+(k?"/gun.png":"/kerb.png"));
      }
      return 0;
    }
    if (only=="hood") {  // a car into somebody standing: a nudge, 9 m/s and 17 m/s, seen from the kerb
      static const float V[3] = {3.2f, 9, 17};
      for (int kind = 0; kind < 3; kind++) {
        const vec3 at{avX(A10), 0, stZ(47) - 40};
        calm(), player.toFoot(at + vec3{-5.6f, 0, 2.f}, 0), hero.weapon = WP_FISTS, step(4);
        for (auto &c : cars.v) if (c.on && len(c.p - at) < 40) c.on = false;
        auto &n = life.npc[0];
        n = std::decay_t<decltype(n)>(), n.on = true, n.hp = 1, n.id = 77, n.p = at, n.yaw = 0, n.puppet = true, n.mode = Life::M_PUPPET;
        n.p.y = W.ground(at.x, at.z, 1).y, n.look = roleLook(RL_COOK, life.r), n.lk = gWardrobe.put(n.look);
        const int id = cars.spawn(VK_SEDAN, at + vec3{0, .05f, 3.1f + V[kind] * .12f}, -PI / 2, VM_SIM);
        if (id < 0) return 2;
        auto &c = cars.v[id];
        const vec3 f = c.fwd();
        c.v = flat(f) * V[kind];
        for (float &w_ : c.wv) w_ = V[kind] / c.s().wheelR;
        c.driver = DR_CIVIL;
        for (int k = 0; k < 12; k++) {
          step(k < 6 ? 6 : 14);
          const vec3 mid = lerp(n.p, c.p, .5f) + vec3{0, .8f, 0};
          View v; v.eye = mid + vec3{-4.6f, 1.1f, .4f}, v.at = mid, v.fov = .85f;
          for (int q = 0; q < 2; q++) game.draw(v, 1.f / 60, fb, w, h, 1, false), done();
          png(dir + "/hood" + std::to_string(kind) + (char)('a' + k) + ".png");
        }
        fprintf(stderr, "      hood %d: rag %d hp %.2f cracked %d out %d dent %d v %.1f\n", kind, n.rag, n.hp, c.loose >> VP_GLASS_F & 1, c.broken >> VP_GLASS_F & 1, c.dent, len(c.v));
        if (kind) check(n.rag >= 0 && c.bodyT > 0, "struck and marked the car");
        if (kind == 2) check((c.loose | c.broken) >> VP_GLASS_F & 1, "his head cracks the windscreen");
        { View v; v.eye = c.at({4.6f, 2.1f, 1.9f}), v.at = c.at({1.2f, .8f, 0}), v.fov = .8f; for (int q = 0; q < 3; q++) game.draw(v, 1.f / 60, fb, w, h, 1, false), done(); png(dir + "/hood" + std::to_string(kind) + "z.png"); }
        c.on = false;
      }
      return bad?2:0;
    }
    if (only=="drive") {
      for (auto &c : cars.v) if(c.on && c.driver<=0 && c.s().cls==VC_CAR && !c.wrecked && len(c.p-hero.p)<35) {
        player.enter(c.id); hero.weapon=WP_PISTOL; step(20);
        hold_(K_AIM,true); step(45); shot("drive");
        const uint32_t was=c.broken;
        press(K_FIRE); step(3);
        check(c.broken!=was && (c.broken&(1u<<VP_GLASS_L|1u<<VP_GLASS_RT)),"the first shot breaks his own side window");
        shot("drive-fired"); return bad?2:0;
      }
      return 2;
    }
    // The same moment again from somewhere else: round to the side, up, what lies in the middle, how much closer.
    auto around = [&](const std::string &name, vec2 o, vec3 at, float zoom) {
      viewmodel.orbit = o, viewmodel.orbitAt = at, viewmodel.orbitZoom = zoom;
      game.draw(game.advance(0), 0, fb, w, h, front.sceneScale(w) * R.scale), done();
      png(dir + "/" + name + ".png");
      viewmodel.orbit = {}, viewmodel.orbitZoom = 1;
    };
    static const vec2 SIDES[] = {{.01f, 0}, {1.4f, 0}, {-1.4f, 0}, {.5f, -1.0f}, {3.1f, 0}, {-.6f, 1.f}};
    if (only == "run") {  // on foot at full speed, four moments of a stride with every weapon (n0..), and walking (n4..)
      for (int k = 0; k < WP_N; k++) {
        hero.weapon = k, hero.has[k] = true;
        for (int f = 0; f < 6; f++) {
          game.in.down[K_UP] = true, game.in.down[K_MANUAL] = f < 4;
          step(f == 0 || f == 4 ? 40 : 5);
          png(dir + "/n" + std::to_string(k) + std::to_string(f) + ".png");
        }
        game.in = Input(), player.toFoot({-33, 0, -1}, 0), step(30);
      }
      return 0;
    }
    if (only == "grip") {  // the hands on the weapons from all around
      for (int w : {K_3, K_4, K_6, K_7, K_2, K_1}) {
        press(w), step(45);
        for (int i = 0; i < 6; i++) around("g" + std::to_string(w == K_3 ? 0 : w == K_4 ? 1 : w == K_6 ? 4 : w == K_7 ? 5 : w == K_2 ? 2 : 3) + std::to_string(i), SIDES[i], {.38f, -.15f, .08f}, 1);
      }
      return 0;
    }
    if (only == "reload") {  // empty pistol and SMG: the other hand fetches a magazine and works the slide, as he sees it and from his left
      calm();
      for (int w : {WP_PISTOL, WP_SMG}) {
        press(w == WP_PISTOL ? K_3 : K_4), step(45);
        hero.ammo[w] = 60, fps.mag[w] = 0, press(K_RESET);
        const float T = fps.reloadD;
        for (int i = 0; i < 12; i++) {
          while (fps.reloadT > 0 && fps.reloadU() < (i + 1) / 13.f) step(1);
          const std::string n = std::string(w == WP_PISTOL ? "p" : "s") + (i < 10 ? "0" : "") + std::to_string(i);
          around(n, {}, {}, 1), around(n + "l", {1.3f, .1f}, {.38f, -.10f, .04f}, 1.2f);
        }
        check(T > 1.7f, "an empty weapon takes longer");
        while (fps.reloadT > 0) step(1);
        check(fps.mag[w] == Fps::cap(w), "full again");
        step(20);
      }
      return bad ? 2 : 0;
    }
    if (only == "bolt") {  // the right hand works the bolt: one shot in steps of 1/20 s, as he sees it, from the right and from above
      calm();
      float gap;
      gBodies.pinch(player.look, 1, Viewmodel::BEND[Viewmodel::P_KNOB], Viewmodel::THUMB[Viewmodel::P_KNOB], &gap);
      printf("thumb to index finger %.1f mm\n", gap * 1000);
      check(gap > .036f && gap < .050f, "thumb and index finger close on the knob");  // 28 mm of steel and two finger pads
      press(K_6), step(53);
      game.in.hit[K_FIRE] = true, step(4);
      for (int i = 0; i < 16; i++, step(3)) {
        const std::string n = std::string(i < 10 ? "0" : "") + std::to_string(i);
        around("eye" + n, {}, {}, 1);
        around("right" + n, {-1.4f, .15f}, {.34f, -.11f, .18f}, 1.7f);
        around("top" + n, {-.5f, 1.1f}, {.34f, -.11f, .18f}, 1.7f);
      }
      return bad ? 2 : 0;
    }
    if (only == "shotgun") {  // at the hip, aimed, one shot with the pump in steps of 1/20 s, loading, and from outside
      auto pic = [&](const std::string &n) { png(dir + "/" + n + ".png"); };
      calm();
      hero.ammo[WP_SHOTGUN] = 60;
      press(K_7), step(60), pic("0hip"), around("1left", {1.4f, .1f}, {.40f, -.12f, .10f}, 1.3f), around("2right", {-1.4f, .1f}, {.40f, -.12f, .10f}, 1.3f);
      hold_(K_AIM, true), step(45), pic("3aim"), hold_(K_AIM, false), step(40);
      game.in.hit[K_FIRE] = true, step(1), pic("4fire0");
      for (int i = 0; i < 9; i++) step(4), pic("4fire" + std::to_string(i + 1));
      step(40);
      fps.mag[WP_SHOTGUN] = 3, press(K_RESET);
      for (int i = 0; i < 12; i++) step(6), pic(std::string("5load") + char('a' + i)), around(std::string("6loadleft") + char('a' + i), {1.0f, -.35f}, {.36f, -.14f, .08f}, 1.2f);
      return 0;
    }
    if (only == "splash") {  // somebody in front of a wall
      calm(), mcam.yaw = 0;
      float best = 1e9f, yaw = 0;
      for (float y = 0; y < TAU; y += .1f)
        if (const float t = W.ray(hero.p + vec3{0, 1.5f, 0}, yawDir(y), 60); t < best) best = t, yaw = y;
      player.toFoot(hero.p + yawDir(yaw) * (best - 4.2f), yaw), mcam.yaw = yaw, step(30);
      auto &n = life.npc[0];
      n = std::decay_t<decltype(n)>(), n.on = true, n.hp = 1, n.id = 77, n.mode = Life::M_STAND, n.fuss = 99, n.look = roleLook(RL_CLERK, life.r), n.lk = gWardrobe.put(n.look);
      n.p = hero.p + yawDir(yaw) * 3.1f, n.yaw = yaw + PI;
      n.vendor = true;
      press(K_7), step(50);
      n.p = hero.p + yawDir(yaw) * 3.1f, n.yaw = yaw + PI, n.v = {}, n.mode = Life::M_STAND, step(1), shot("splash0");
      game.in.hit[K_FIRE] = true, step(3), png(dir + "/splash1.png"), step(12), png(dir + "/splash2.png"), step(90), png(dir + "/splash3.png");
      return 0;
    }
    press(K_3), step(45), shot("pistol-hip");
    hold_(K_AIM, true), step(40), shot("pistol-aim");
    hold_(K_AIM, false), step(30);
    game.in.hit[K_FIRE] = true, step(1), shot("pistol-fire"), step(2), shot("pistol-fire2"), step(40);
    press(K_RESET);
    for (int i = 0; i < 6; i++) step(13), shot(("pistol-reload" + std::to_string(i)).c_str());
    step(40);
    hold_(K_UP, true), hold_(K_MANUAL, true), step(40), shot("pistol-sprint"), hold_(K_UP, false), hold_(K_MANUAL, false), step(40);
    press(K_4), step(45), shot("smg-hip");
    hold_(K_AIM, true), step(40), shot("smg-aim");
    hold_(K_FIRE, true), step(14), shot("smg-aimfire"), hold_(K_AIM, false), step(20), shot("smg-fire"), hold_(K_FIRE, false), step(40);
    hero.ammo[WP_SMG] -= fps.mag[WP_SMG], fps.mag[WP_SMG] = 0, press(K_RESET);
    for (int i = 0; i < 8; i++) step(15), shot(("smg-reload" + std::to_string(i)).c_str());
    step(30);
    press(K_1), step(40), press(K_KICK), step(4), shot("jab"), step(30), press(K_KICK), step(7), shot("cross"), step(40), shot("fists");
    press(K_2), step(40), shot("bat"), press(K_KICK), step(12), shot("bat-swing"), step(50);
    gEnv.hour = 22, press(K_4), step(45), shot("night");
    game.in.hit[K_PAUSE] = true, step(3), front.go(Front::OPTIONS), step(20), shot("options");
    {  // the same with a controller in the hands: its buttons on the keycaps
      PadState p;
      Held held;
      p.on = p.b[PB_LB] = true;
      padPlay.step(p, 1 / 60.f, game.in, held), p.b[PB_LB] = false;
      auto pad = [&](int n) {
        while (n--) padPlay.step(p, 1 / 60.f, game.in, held), step(1);
      };
      front.go(Front::KEYS), pad(20), shot("pad-foot");
      front.tab = GU_CAR, pad(5), shot("pad-car");
      p.b[PB_MENU] = true, pad(2), p.b[PB_MENU] = false, pad(30), shot("pad-street");
      p.on = false, pad(1);
    }
    _Exit(0);
  }
  calm();
  press(K_6); step(38);
  check(hero.weapon==WP_RIFLE && fps.mag[WP_RIFLE]==5 && R.heldOn,"6 selects scoped rifle");
  hold_(K_AIM,true); step(35);
  check(mcam.fov<.32f && !R.heldOn,"scope magnifies and hides the weapon");
  press(K_FIRE); step(12); press(K_FIRE);
  check(fps.mag[WP_RIFLE]==4,"rifle needs time to cycle");
  hold_(K_AIM,false); press(K_RESET); step(180);
  check(fps.mag[WP_RIFLE]==5 && hero.ammo[WP_RIFLE]==19,"rifle magazine and reserve");
  // ---- magazine and reserve ----
  press(K_3), step(40);
  const int a0 = hero.ammo[WP_PISTOL], m0 = fps.mag[WP_PISTOL];
  check(m0 == 15 && fps.reserve(WP_PISTOL) == a0 - 15, "a full magazine to begin with, the rest in reserve");
  press(K_FIRE), step(20);
  check(fps.mag[WP_PISTOL] == m0 - 1 && hero.ammo[WP_PISTOL] == a0 - 1, "one click, one round");
  hold_(K_FIRE, true), step(40), hold_(K_FIRE, false);
  check(fps.mag[WP_PISTOL] == m0 - 2, "the pistol does not fire on by itself");
  press(K_RESET), step(20);
  check(fps.reloadT > 0, "R reloads");
  press(K_FIRE);
  check(fps.mag[WP_PISTOL] == m0 - 2, "no shot while reloading");
  step(100);
  check(fps.mag[WP_PISTOL] == 15 && hero.ammo[WP_PISTOL] == a0 - 2 && fps.reloadT <= 0, "after it the magazine is full and nothing was lost");
  press(K_RESET), step(2);
  check(fps.reloadT <= 0, "a full magazine is left alone");
  for (int i = 0; i < 60 && fps.mag[WP_PISTOL] > 0; i++) press(K_FIRE), step(12);
  press(K_FIRE), step(2);
  check(fps.reloadT > 0, "an empty magazine: the trigger reloads");
  press(K_4), step(3);
  check(fps.reloadT <= 0 && fps.mag[WP_PISTOL] == 0, "changing the weapon breaks it off");
  step(40);
  const int s0 = hero.ammo[WP_SMG];
  hold_(K_FIRE, true), step(60), hold_(K_FIRE, false);
  check(s0 - hero.ammo[WP_SMG] >= 11 && s0 - hero.ammo[WP_SMG] <= 15, "the submachine gun fires about 13 rounds a second");
  hero.ammo[WP_SMG] = fps.mag[WP_SMG] = 0, step(30);
  press(K_FIRE), step(5);
  check(hero.ammo[WP_SMG] == 0 && fps.reloadT <= 0, "nothing left: a click and no more");
  press(K_5), step(2);
  check(hero.ammo[WP_SMG] == Fps::AMMO_MAX && fps.mag[WP_SMG] == 30 && hero.ammo[WP_PISTOL] == Fps::AMMO_MAX && fps.mag[WP_PISTOL] == 15, "5 fills up every gun, the empty one too");
  // ---- where the bullet goes ----
  hero.ammo[WP_PISTOL] = 200, fps.mag[WP_PISTOL] = 15, press(K_3), step(60);
  auto place = [&](float d, float side) {  // somebody d metres ahead
    calm();
    auto &n = life.npc[0];
    n = std::decay_t<decltype(n)>();
    n.on = true;
    n.p = hero.p + yawDir(mcam.yaw) * d + vec3{-sinf(mcam.yaw), 0, cosf(mcam.yaw)} * side;
    n.hp = 1;
  };
  auto aimAt = [&](vec3 p) {
    const vec3 d = p - (hero.p + fps.rel);
    mcam.yaw = atan2f(d.z, d.x);
    mcam.pitch = -atan2f(d.y, len(flat(d)));
  };
  for (float d : {1.6f, 6.f, 30.f}) {
    int hits = 0;
    const int holes = gBodies.holes;
    mcam.yaw = 0;
    for (int i = 0; i < 6; i++) {
      place(d, 0);
      hold_(K_AIM, true), step(24);
      place(d, 0);
      aimAt(life.npc[0].p + vec3{0, 1.2f, 0});
      fps.hitT = 9;
      game.in.hit[K_FIRE] = true, step(1);
      hits += fps.hitT < 1;
      fps.mag[WP_PISTOL] = 15;
      hold_(K_AIM, false), step(20);
    }
    fprintf(stderr, "      %.1f m: %d of 6\n", d, hits);
    check(hits >= (d > 20 ? 5 : 6), "aimed at the chest it hits");
    check(gBodies.holes - holes >= hits, "and leaves a hole in him");
  }
  {  // police and gangs are drawn elsewhere
    calm(), mcam.yaw = 0;
    const int k = police.person(AR_THUG, hero.p + vec3{5, 0, 0}, PI, WP_BAT, -1), holes = gBodies.holes;
    hold_(K_AIM, true), step(24);
    aimAt(police.a[k].p + vec3{0, 1.2f, 0});
    game.in.hit[K_FIRE] = true, step(1);
    hold_(K_AIM, false), step(20);
    check(gBodies.holes > holes, "a gangster gets his hole too");
    police.drop(k);
    step(20);
  }
  // ---- the feel of things: feet on kerbs, guns that fall, rifle bullets through doors, the camera behind a car ----
  {
    calm();
    float zk = 1e9f;
    for (float z = 3; z < 9 && zk > 1e8f; z += .04f)
      if (W.ground(-30, z + .04f, 1).y - W.ground(-30, z, 1).y > .08f) zk = z + .02f;
    check(zk < 1e8f, "there is a kerb on 47th Street");
    const vec3 at{-30, W.ground(-30, zk + .1f, 1).y, zk + .02f};  // facing along it: one foot up, one down
    Skel k = walkSkel(at, 0, 0, 0, 0, 0, false, life.npc[0].look, 0);
    footing(k, at.y, yawDir(0));
    float worst = 0;
    for (int q : {(int)J_SOL, (int)J_SOR}) worst = std::max(worst, fabsf(k.j[q].y - W.ground(k.j[q].x, k.j[q].z, at.y + .3f).y));
    check(worst < .03f && fabsf(k.j[J_SOL].y - k.j[J_SOR].y) > .08f, "one foot on the kerb, one on the road, neither in the air");

    const int t = police.person(AR_THUG, hero.p + vec3{4, 0, 0}, PI, WP_PISTOL, -1);
    police.hit(t, police.a[t].p + vec3{0, 1.3f, 0}, {2, 0, 0}, 5, true);
    Debris::Bit *gun = nullptr;
    for (auto &b : debris.b) if (b.on && b.mesh == DEB_GUN + WP_PISTOL) gun = &b;
    check(gun, "a gangster drops his pistol when he dies");
    if (gun) {
      step(150);
      check(gun->on && gun->c.y < hero.p.y + .15f, "it comes to rest on the ground");
      const int had = hero.ammo[WP_PISTOL];
      const vec3 home = hero.p;
      hero.p = {gun->c.x, home.y, gun->c.z}, step(2);
      check(!gun->on && hero.ammo[WP_PISTOL] == std::min(Fps::AMMO_MAX, had + 12), "and can be picked up");
      hero.p = home;
    }
    police.drop(t);

    calm();
    const int c = cars.spawn(VK_SEDAN, hero.p + vec3{3, 0, 0}, PI / 2);
    if (c >= 0) {
      auto &n = life.npc[0];
      const float yaw0 = mcam.yaw;
      mcam.yaw = 0;
      const vec3 o = hero.p + vec3{0, .75f, .5f};
      place(5.5f, .5f);
      n.hp = 1, player.bullet(o, {1, 0, 0}, 90, .35f, 0, -1);
      check(n.hp > .99f, "a pistol bullet stays in the car");
      n.hp = 1, player.bullet(o, {1, 0, 0}, 200, .6f, 0, -1, true);
      check(n.hp < .95f, "a rifle bullet goes through its doors");
      cars.v[c].on = false;
      mcam.yaw = yaw0;
    }
    check(Player::thick({0, 0, 0}, {1, 0, 0}, 1, -1, -1) == 0, "but not through a house");

    for (int hz : {30, 60, 120}) {
      ModeCam m;
      const vec3 F{1, 0, 0};
      float v = 0, most = 0;
      for (int i = 0; i < hz; i++) v += 5.f / hz, m.sway(F * v, F, 1.f / hz);
      const float gas = m.push;
      for (int i = 0; i < hz; i++) v -= 9.f / hz, m.sway(F * v, F, 1.f / hz);
      const float brake = m.push;
      m.velWas = F * 15.f;
      for (int i = 0; i < hz; i++) m.sway({0, 0, 0}, F, 1.f / hz), most = std::max(most, m.knock.x);
      check(gas > .12f && brake < -.2f && most > .06f && most < .3f && len(m.knock) < .01f, "the car camera falls back, closes up, and is thrown forward in a crash");
    }
    calm();
  }
  // ---- the shotgun, the splash behind somebody, the clock that stops for a blow ----
  {
    calm(), mcam.yaw = 0, mcam.pitch = 0;
    hero.ammo[WP_SHOTGUN] = 30, fps.mag[WP_SHOTGUN] = 6;
    press(K_7), step(60);
    check(hero.weapon == WP_SHOTGUN && R.heldOn, "7 takes the shotgun");
    const unsigned cases = viewmodel.nextBrass;
    game.in.hit[K_FIRE] = true, step(1);
    check(fps.mag[WP_SHOTGUN] == 5 && viewmodel.nextBrass == cases, "one shell for nine pellets, the case stays in");
    game.in.hit[K_FIRE] = true, step(12);
    check(fps.mag[WP_SHOTGUN] == 5, "it has to be pumped first");
    step(30);
    check(viewmodel.nextBrass == cases + 1, "pumping throws the case out");
    fps.mag[WP_SHOTGUN] = 2, press(K_RESET), step(50);
    check(fps.mag[WP_SHOTGUN] == 3 && fps.reloadT > 0, "loaded shell by shell");
    step(20), game.in.hit[K_FIRE] = true, step(2);
    check(fps.reloadT <= 0 && fps.mag[WP_SHOTGUN] < 4, "and a shot stops it");
    step(60), fps.mag[WP_SHOTGUN] = 0, press(K_RESET), step(260);
    check(fps.mag[WP_SHOTGUN] == 6 && fps.reloadT <= 0, "until it is full");
    int near_ = 0, far_ = 0;
    for (int i = 0; i < 6; i++) {
      place(3, 0), hold_(K_AIM, true), step(20), aimAt(life.npc[0].p + vec3{0, 1.2f, 0}), life.npc[0].hp = 1;
      game.in.hit[K_FIRE] = true, step(1), near_ += life.npc[0].hp <= 0;
      hold_(K_AIM, false), step(60), fps.refill();
      place(38, 0), hold_(K_AIM, true), step(20), aimAt(life.npc[0].p + vec3{0, 1.2f, 0}), life.npc[0].hp = 1;
      game.in.hit[K_FIRE] = true, step(1), far_ += life.npc[0].hp <= 0;
      hold_(K_AIM, false), step(60), fps.refill();
    }
    fprintf(stderr, "      shotgun kills %d of 6 at 3 m, %d of 6 at 38 m\n", near_, far_);
    check(near_ >= 5 && far_ <= 1, "deadly close by, weak far off");

    float best = 1e9f, yaw = 0;
    for (float y = 0; y < TAU; y += .1f)
      if (const float t = W.ray(hero.p + vec3{0, 1.2f, 0}, yawDir(y), 60); t < best) best = t, yaw = y;
    const vec3 d = yawDir(yaw), o = hero.p + vec3{0, 1.2f, 0} + d * (best - 3.5f), home = hero.p;
    auto splashes = [&] { int n = 0; for (auto &m : fx.marks) n += m.kind == 6 && m.t > gTime - .5f; return n; };
    for (int on = 1; on >= 0; on--) {
      calm(), step(40);
      auto &n = life.npc[0];
      n = std::decay_t<decltype(n)>(), n.on = true, n.hp = 1, n.id = 77, n.p = o + d * 2.2f - vec3{0, 1.2f, 0};
      fx.bloodOn = on;
      const int was = splashes();
      player.bullet(o, d, 60, .5f, 0, -1);
      check(on ? splashes() > was : splashes() == was, on ? "the wall behind him is splashed" : "not with blood effects off");
    }
    fx.bloodOn = true;
    calm(), hero.p = home, mcam.yaw = 0, step(2);
    {  // turning about at a run takes a step to brake
      calm();
      const vec3 home = hero.p;
      hold_(K_MANUAL, true), hold_(K_UP, true), step(45);
      const vec3 f = norm(flat(player.hv));
      const float was = dot(player.hv, f);
      hold_(K_UP, false), hold_(K_DOWN, true);
      int n = 0;
      while (n < 90 && dot(player.hv, f) > -1.5f) step(1), n++;
      hold_(K_DOWN, false), hold_(K_MANUAL, false), step(30);
      fprintf(stderr, "      %.1f m/s, about in %d ticks\n", was, n);
      check(was > 3.5f && n > 14 && n < 45, "he plants a foot to turn about");
      hero.p = home, step(2);
    }
    for (const bool shop : {false, true}) {  // a hold-up, at a cart and in a shop
      place(3, 0);
      auto &n = life.npc[0];
      n.vendor = true, n.clerk = shop, n.id = shop ? 79 : 78, n.guts = .6f, n.look = roleLook(RL_COOK, life.r), n.lk = gWardrobe.put(n.look);
      inter.robbed.clear();
      const long cash = hero.cash;
      const int job = missions.cur;
      missions.cur = -1;  // the first job keeps the police away
      police.clear();
      press(K_3), hold_(K_AIM, true), step(30);
      for (int i = 0; i < 24; i++) mcam.pitch = 0, step(12), aimAt(n.p + vec3{0, 1.2f, 0});
      check(n.mode == Life::M_HANDS, "a gun on somebody who sells: hands up");
      const long got = hero.cash - cash;
      fprintf(stderr, "      took $%ld\n", got);
      check(shop ? got >= 4 * 55 && got <= 4 * 115 : got >= 4 * 14 && got <= 4 * 30, shop ? "a shop has more in the till" : "he empties the till");
      step(120);
      check(hero.cash - cash == got, "once");
      step(shop ? 520 : 330);
      check(hero.heat > 0, "and the police hear of it");
      missions.cur = job;
      hold_(K_AIM, false), police.clear(), calm(), step(30);
    }
    {  // a gangster shot in the leg goes on firing from the ground
      const int t = police.person(AR_THUG, hero.p + vec3{7, 0, 0}, PI, WP_PISTOL, -1);
      auto &q = police.a[t];
      const float hp = hero.hp;
      player.bullet(q.p + vec3{-1, .5f, 0}, {1, 0, 0}, 3, .3f, 0, -1), step(20);
      if (q.rag < 0) police.hit(t, q.p + vec3{0, .5f, .1f}, {4, 0, 0}, .1f, true), q.limpT = 18;
      int shots = 0;
      const int before = q.shots;
      for (int i = 0; i < 420; i++) hero.hp = hp, step(1), shots += q.rag >= 0 && q.shots > before + shots;
      fprintf(stderr, "      %d shots from the ground, hp %.2f\n", shots, q.hp);
      check(q.out || shots > 0, "down but not out, he goes on firing");
      check(!q.out, "a leg does not kill");
      hero.hp = hp, police.drop(t), calm(), police.clear(), step(10);
    }
    {  // the street by itself: a purse is snatched, two men fight, a driver takes a challenge
      const int job = missions.cur;
      missions.cur = -1;
      auto pair = [&] {
        calm(), police.clear(), street.end(1e9f);
        hero.p = home, mcam.yaw = cam.yaw = 0, step(2);
        for (int i : {0, 1}) {
          auto &n = life.npc[i];
          n = Life::Npc(), n.on = true, n.id = 200 + i, n.guts = .9f, n.p = home + vec3{12, 0, i * 3.f};
          n.p.y = W.ground(n.p.x, n.p.z, n.p.y + 1).y;
          n.look = roleLook(RL_COOK, life.r), n.look.hold = 0, n.lk = gWardrobe.put(n.look), n.want = 1.3f, n.link = life.net.find(n.p, 60);
        }
        hero.hp = 1;
      };
      pair();
      check(street.snatch(), "a purse is snatched");
      const int th = street.a;
      const vec3 from = life.npc[th].p;
      step(150);
      fprintf(stderr, "      he ran %.0f m\n", len(life.npc[th].p - from));
      check(street.kind == Street::SNATCH && len(life.npc[th].p - from) > 7, "and the thief runs");
      const long cash = hero.cash;
      gEvents.push(EV_PED_HIT, life.npc[th].p, 3, th, 0);
      life.hit(th, life.npc[th].p + vec3{0, 1.3f, 0}, {5, 1, 0}, .1f), step(6);
      check(hero.heat == 0, "nobody calls the police for a thief");
      hero.p = life.npc[th].p, step(20);
      for (int i = 0; i < 10 && hero.cash == cash; i++) hero.p = life.npc[th].p, step(5);
      check(hero.cash >= cash + 60, "whoever stops him gets a reward");
      pair();
      check(street.row(), "two passers-by fall out");
      const float h0 = hero.hp;
      float low = 2;
      for (int i = 0; i < 80 && street.kind; i++) step(20), low = std::min({low, life.npc[0].hp, life.npc[1].hp});
      fprintf(stderr, "      the worse off has %.2f left\n", low);
      check(low < 1 && hero.hp == h0, "and hit each other, not him");
      check(street.kind == Street::NONE, "and it ends");
      calm(), street.end(1e9f), police.clear();
      const vec3 lane{avX(A10), 0, stZ(47) - 40};
      for (auto &c : cars.v) if (c.on && len(c.p - lane) < 60) cars.remove(c.id);
      hero.p = lane, step(60);
      const int mine = cars.spawn(VK_NSX, onLand(lane), -PI / 2, VM_SIM), his = cars.spawn(VK_CIVIC, onLand(lane + vec3{3.4f, 0, 0}), -PI / 2, VM_SIM);
      cars.v[his].driver = DR_CIVIL;
      player.enter(mine);
      step(10);
      cars.v[mine].in.horn = true;
      check(street.dare(), "the horn beside a waiting car: a race");
      const vec3 grid = cars.v[his].p;
      step(60 * 9);
      fprintf(stderr, "      he is %.0f m on\n", len(cars.v[his].p - grid));
      check(len(cars.v[his].p - grid) > 40, "he takes it seriously");
      if (street.kind == Street::DARE) {
        const long c0 = hero.cash;
        cars.v[mine].p = onLand(street.to), hero.p = cars.v[mine].p, step(3);
        check(hero.cash == c0 + 200, "the first across the line is paid");
      }
      check(street.kind == Street::NONE && !cars.v[his].mission, "and the other one drives on");
      cars.remove(his), player.toFoot(home, 0), cars.remove(mine);
      missions.cur = job;
      calm(), police.clear(), step(30);
    }
    gPace.hold = .045f;
    const float t0 = gTime;
    step(2);
    check(gTime == t0, "a blow holds the clock");
    step(8);
    check(gTime > t0, "for a moment");
    gPace.slow = .45f;
    const float t1 = gTime;
    step(18);
    check(gTime - t1 < .16f, "slow motion");
    step(30);
    const float t2 = gTime;
    step(30);
    check(fabsf(gTime - t2 - .5f) < .03f, "and back to normal");
    hero.p = home;
  }
  // ---- cover: a wall between him and somebody ----
  {
    mcam.pitch = 0;
    float best = 1e9f, yaw = 0;
    for (float y = 0; y < TAU; y += .1f)
      if (const float t = W.ray(hero.p + vec3{0, 1.5f, 0}, yawDir(y), 60); t < best) best = t, yaw = y;
    fprintf(stderr, "      wall at %.1f m\n", best);
    mcam.yaw = yaw;
    player.toFoot(hero.p + yawDir(yaw) * (best - .55f), yaw);
    mcam.yaw = yaw;
    step(40);
    check(fps.wall > .5f, "the weapon is lowered in front of a wall");
    place(2.2f, 0);
    fps.hitT = 9;
    const float hp = life.npc[0].hp;
    for (int i = 0; i < 5; i++) press(K_FIRE), step(12);
    check(fps.hitT > .3f && life.npc[0].hp == hp, "nothing goes through the wall");
  }
  // ---- camera optics and backward-compatible option flags ----
  {
    auto old=saves.held;
    fps.bodycam=0;
    front.option(10,1);
    front.option(10,1);
    saves.keep(saves.held);
    fps.bodycam=0;
    saves.options();
    check(fps.bodycam==2 && fps.bob, "bodycam: option and head movement round-trip independently");
    for (int l : {3, 0}) {  // low, medium, high, ultra: kept in the file, and low is really cheaper
      front.setQuality(l), saves.keep(saves.held), front.setQuality(1);
      SaveData q;
      check(Saves::parse(Saves::text(saves.held), q) && q.graphics == l, "graphics: the level is written and read back");
      saves.options();
      check(front.quality == l && R.lite == !l && (R.shutter > 0) == (l > 1) && front.optValue(6) == (l ? "ULTRA" : "LOW"), "graphics: the level sets the effects");
    }
    front.setQuality(2);
    saves.held.eye[2]=1;
    saves.options();
    check(fps.bodycam==0 && fps.bob,"bodycam: older options stay on the original camera");
    saves.held=old;
    ModeCam a,b;
    for(int i=0;i<15;i++) a.bankTowards(.04f,1.f/30);
    for(int i=0;i<60;i++) b.bankTowards(.04f,1.f/120);
    check(fabsf(a.bank-b.bank)<.00001f && a.bank>.039f,"bodycam: equal bank at 30 and 120 Hz");
    fps.bodycam=1;
    step(50);
    const float wide=mcam.fov;
    hold_(K_AIM,true); step(50);
    check(wide>fps.fovBase()+.2f && mcam.fov<fps.fovBase() &&
          dot(norm(mcam.oldAt-mcam.oldEye),fps.dir(mcam.yaw,mcam.pitch))>.999f,
          "bodycam: wider at rest, sight returns to the centre ray");
    hold_(K_AIM,false);
    fps.bodycam=0;
  }
  // ---- movement and views ----
  calm();
  player.toFoot({-33, 0, -1}, 0), mcam.yaw = 0, mcam.pitch = 0, step(40);
  {
    vec3 p = hero.p;
    hold_(K_RIGHT, true), step(60), hold_(K_RIGHT, false);
    const vec3 d = hero.p - p;
    check(d.z > 2 && fabsf(d.x) < .6f && fabsf(wrapPi(hero.yaw)) < .1f && mcam.yaw == 0, "D goes sideways and does not turn him");
    game.in.mx = 100, step(1);
    const float y = mcam.yaw;
    step(90);
    check(fabsf(y - 100 * .0026f * Front::gainOf(front.gain)) < .01f && mcam.yaw == y, "the view goes with the mouse and stays");
    game.in.hit[K_CAM] = true, step(40);
    check(!fps.active() && !R.heldOn && len(mcam.eye - hero.p) > 1.8f, "C: from outside");
    game.in.hit[K_CAM] = true, step(40);
    check(fps.active() && fps.inside && fabsf(wrapPi(mcam.yaw - y)) < .35f, "C: back in his head, looking the same way");
  }
  {
    game.in.hit[K_BOARD] = true, step(40);
    check(hero.mode == PM_FOOT, "G does nothing any more: there is no skateboard");
    game.in.hit[K_3] = true, step(60);
    check(fps.inside && hero.weapon == WP_PISTOL && R.heldOn, "3: pistol in hand");
    int v = -1;
    for (auto &c : cars.v)
      if (c.on && c.driver <= 0 && c.s().cls == VC_CAR && (v < 0 || len(c.p - hero.p) < len(cars.v[v].p - hero.p))) v = c.id;
    if (v < 0) check(false, "a parked car is needed for this");
    else {
      player.toFoot(player.doorSpot(cars.v[v], 1), 0), step(20);
      game.in.hit[K_ENTER] = true;
      for (int i = 0; i < 400 && hero.mode != PM_CAR; i++) step(1);
      step(60);
      check(hero.mode == PM_CAR && !fps.active() && !R.heldOn, "F: in the car, with its own camera");
      hero.ammo[WP_PISTOL]=40; fps.mag[WP_PISTOL]=8;
      press(K_FIRE);
      check(fps.mag[WP_PISTOL]==8,"car: no accidental shot without aiming");
      hold_(K_AIM,true); step(28);
      float health=cars.v[v].health;
      press(K_FIRE);
      check(player.aiming && fps.mag[WP_PISTOL]==7 && hero.ammo[WP_PISTOL]==39 && cars.v[v].health==health,"car: fire from window, no self hit");
      press(K_RESET); step(135);
      check(fps.mag[WP_PISTOL]==Fps::cap(WP_PISTOL),"car: reload when aiming");
      hold_(K_AIM,false); step(10);
      game.in.hit[K_ENTER] = true;
      for (int i = 0; i < 400 && hero.mode != PM_FOOT; i++) step(1);
      step(60);
      check(hero.mode == PM_FOOT && fps.inside && R.heldOn, "F: out again, first person and weapon are back");
    }
  }
  {
    const int m = fps.mag[WP_PISTOL];
    game.in.hit[K_PAUSE] = true, step(10);
    const bool paused = game.mode == Game::PAUSE;
    game.in.hit[K_PAUSE] = true, step(10);
    check(paused && game.mode == Game::PLAY && fps.mag[WP_PISTOL] == m && fps.active(), "pause and on");
  }
  {  // ---- the controller ----
    Held held;
    PadState p;
    p.on = true;
    auto run = [&](int n) {
      for (int i = 0; i < n; i++) padPlay.step(p, 1 / 60.f, game.in, held), step(1);
    };
    auto tap = [&](int b) { p.b[b] = true, run(2), p.b[b] = false, run(2); };
    calm();
    player.toFoot({-33, 0, -1}, 0), mcam.yaw = 0, mcam.pitch = 0, run(30);
    vec3 q = hero.p;
    p.ly = .55f, run(60);
    const float half = len(hero.p - q);
    q = hero.p, p.ly = 1, run(60);
    const float whole = len(hero.p - q);
    check(gPad && half > .8f && half < whole * .75f, "left stick: half way is a slow walk");
    q = hero.p, tap(PB_L3), run(56);
    check(len(hero.p - q) > whole * 1.3f, "a click on it: he runs");
    p.ly = 0, run(20);
    p.rx = 1, run(30), p.rx = 0, run(2);
    check(mcam.yaw > .8f && mcam.yaw < 2.6f, "right stick: he looks round");
    hero.weapon = WP_PISTOL, tap(PB_RB), run(40);
    check(hero.weapon == WP_SMG, "RB: next weapon");
    tap(PB_LB), run(40);
    check(hero.weapon == WP_PISTOL, "LB: the one before");
    hero.ammo[WP_PISTOL] = 50, fps.mag[WP_PISTOL] = 9;
    p.lt = 1, run(25);
    check(player.aiming && player.aimW > .8f, "LT: aims");
    p.rt = 1, run(40);
    check(fps.mag[WP_PISTOL] == 8, "RT: one shot for one pull");
    p.lt = p.rt = 0, run(20), tap(PB_X);
    check(fps.reloadT > 0, "X: reloads");
    run(110), tap(PB_B), run(20);
    check(player.sneaking, "B: ducks and stays down");
    tap(PB_B), run(20), tap(PB_MENU);
    check(!player.sneaking && game.mode == Game::PAUSE && front.page == Front::HOME, "menu button: pause");
    const int s0 = front.sel;
    tap(PB_DOWN);
    check(front.sel == s0 + 1, "the cross moves through the menu");
    tap(PB_B), run(5);
    check(game.mode == Game::PLAY, "B: back to the street");
    tap(PB_VIEW);
    check(game.mode == Game::PAUSE && front.page == Front::CHART, "view button: map");
    tap(PB_B), run(5);
    tap(PB_UP), run(10);
    const bool phoneUp = IFone::phone.active();
    tap(PB_UP), run(80);
    check(phoneUp && !IFone::phone.active(), "D-Pad Up opens and closes the IFONE");
    hero.weapon = WP_SHOTGUN, tap(PB_RB), run(15);
    const bool gotMg = hero.weapon == WP_MG;
    tap(PB_RB), run(15);
    check(gotMg && hero.weapon == WP_RPG, "RB cycles into the heavy MG and RPG");
    hero.weapon = WP_PISTOL, run(15);
    int v = -1;
    for (auto &c : cars.v)
      if (c.on && c.driver <= 0 && !c.wrecked && c.s().cls == VC_CAR && (v < 0 || len(c.p - hero.p) < len(cars.v[v].p - hero.p))) v = c.id;
    if (v >= 0) {
      player.toFoot(player.doorSpot(cars.v[v], 1), 0), run(20), tap(PB_Y);
      for (int i = 0; i < 400 && hero.mode != PM_CAR; i++) run(1);
      run(60);
      p.rt = .4f, run(50);
      const float slow = cars.v[hero.veh].in.thr;
      p.rt = 1, run(2);
      check(hero.mode == PM_CAR && slow > .2f && slow < .6f && cars.v[hero.veh].in.thr > .9f, "Y gets in, RT gives as much gas as it is pulled");
      p.b[PB_LB]=true; run(24);
      int rounds=hero.ammo[hero.weapon];
      tap(PB_RB);
      check(player.aiming && cars.v[v].in.thr>.9f && hero.ammo[hero.weapon]<rounds,"LB and RB fire while RT stays on gas");
      p.b[PB_LB]=false;
      p.rt = 0, run(8);
      p.b[PB_RB] = true, run(4);
      const bool rbHand = cars.v[hero.veh].in.hand > .5f;
      p.b[PB_RB] = false, run(4);
      const int w0 = hero.weapon;
      tap(PB_X), run(6);
      check(rbHand && hero.weapon != w0, "car: RB pulls the handbrake and X switches drive-by weapon");
      p.b[PB_L3] = p.b[PB_R3] = true, run(2);
      p.b[PB_L3] = p.b[PB_R3] = false, run(4);
      const bool photoUp = game.photo.on;
      tap(PB_B), run(4);
      check(photoUp && !game.photo.on, "car: L3+R3 opens photo mode and B exits");
    }
    check(ink.mark("F") == "Y" && ink.row("A D") == "LS" && ink.mark("F2") == "D-UP", "prompts show the buttons");
    p.on = false, run(1);
    check(!gPad && ink.mark("F") == "F" && !game.in.down[K_UP], "pulled out: nothing stays pressed, the keys are back");
  }
  {
    fps.mag[WP_PISTOL] = 7;
    const SaveData d = saves.take();
    SaveData q, old;
    check(Saves::parse(Saves::text(d), q) && q.mag[WP_PISTOL] == 7 && Saves::text(q) == Saves::text(d), "the magazine is saved and read back");
    std::string s = Saves::text(d), l;
    for (const char *k : {"magazine", "first_person"}) {
      const size_t a = s.find(std::string("\n") + k);
      if (a != std::string::npos) s.erase(a, s.find('\n', a + 1) - a);
    }
    check(Saves::parse(s, old) && old.mag[WP_PISTOL] == -1 && old.ammo[WP_PISTOL] == d.ammo[WP_PISTOL] && old.eye[0] == 1, "a file from before first person still loads");
  }
  if (hero.mode==PM_CAR) {
    auto &c=cars.v[hero.veh];
    c.p={-30,0,0}; c.q=qbasis({1,0,0},{0,1,0});
    for(auto &car:cars.v) if(car.id!=c.id) car.on=false;
    calm();
    auto &n=life.npc[0]; n.on=true; n.p={-24,0,0}; n.yaw=PI; n.rag=-1; n.hp=1; n.mode=Life::M_WALK;
    hero.weapon=WP_PISTOL; hero.ammo[WP_PISTOL]=12; fps.mag[WP_PISTOL]=8;
    player.fireT=fps.reloadT=0;
    player.camEye={-35,3,0}; player.carView=norm(n.p+vec3{0,1.25f,0}-player.camEye);
    Input in{}; in.down[K_AIM]=in.hit[K_FIRE]=true;
    const long startFx=fx.asked;
    player.carGun(in,c,1.f/60);
    static Snap shot;
    player.write(shot);
    const vec3 muzzle=xform(Player::aimedGrip(shot.sk,true,shot.aim),Player::barrel(WP_PISTOL));
    bool matches=false;
    for (long i=startFx;i<fx.asked;i++) {
      const auto &ev=fx.log[i%Fx::LOG];
      if(ev.what==Fx::A_FLASH && len(ev.a-muzzle)<.005f) matches=true;
    }
    check(shot.item==(WP_PISTOL|ITEM_FLASH|ITEM_LEFT) && matches,"car: rendered left pistol and logged flash agree within 5 mm");
    check(n.hp<1 && n.hp>0 && n.rag>=0,"vehicle reticle resolves to a pedestrian from the window");
    in.hit[K_FIRE]=false;
    player.carView=c.right();
    for(int i=0;i<24;i++) player.carGun(in,c,1.f/60);
    player.write(shot);
    check((shot.item & 15)==WP_PISTOL && !(shot.item & ITEM_LEFT) && dot(shot.aim,c.right())>.95f,
          "car: across cabin uses the right hand");
    bool clearance=true, joints=true;
    for(int kind=0;kind<VK_N;kind++) if(VEH[kind].cls==VC_CAR) {
      auto &f=carArt.info[kind];
      const auto &spec=VEH[kind];
      for(float steer : {-.65f,0.f,.65f}) for(float yaw : {-2.9f,-1.57f,0.f,1.57f}) {
        auto k=CarArt::sit(f,spec.seat,steer,false,yawDir(yaw),1,spec.half.z,yaw<=0,0);
        clearance &= k.j[J_HEAD].y <= f.roofY-.17f && driverSide(kind)*(k.j[J_HEAD].z-spec.seat.z) <= .101f;
        if(!clearance && (k.j[J_HEAD].y > f.roofY-.17f || driverSide(kind)*(k.j[J_HEAD].z-spec.seat.z) > .101f))
          fprintf(stderr,"headroom %s %f %f\n",spec.name,f.roofY-k.j[J_HEAD].y,k.j[J_HEAD].z-spec.seat.z);
        for(int sh : {J_SHL,J_SHR})
          joints &= fabsf(len(k.j[sh]-k.j[sh+1])-UARM)<.001f && fabsf(len(k.j[sh+1]-k.j[sh+2])-FARM)<.001f;
      }
    }
    check(clearance && joints,"car: headroom and both arm lengths across the fleet at three steering angles");
    in.down[K_AIM]=false;
    for(int i=0;i<24;i++) player.carGun(in,c,1.f/60);
    player.write(shot);
    auto steering=player.seated(c,player.look);
    check(!shot.item && len(shot.sk.j[J_HAR]-steering.j[J_HAR])<.001f && len(shot.sk.j[J_HAL]-steering.j[J_HAL])<.001f,
          "car: release restores both hands to steering wheel");
  }
  game.in=Input();
  calm();
  for (float x : {.515f,7.515f,-12.985f,-50.485f}) {
    player.toFoot({x,.14f,-10.65f},-PI/2); mcam.yaw=-PI/2; mcam.pitch=0; step(8);
    hold_(K_UP,true); step(49); hold_(K_UP,false);
    fprintf(stderr,"shop %.2f %.2f %.2f\n",hero.p.x,hero.p.y,hero.p.z);
    check(hero.p.z<-12.47f && hero.p.z>-15 && hero.p.y<.3f,"walk through open shop door, stop at interior");
    hold_(K_DOWN,true); step(90); hold_(K_DOWN,false);
    check(hero.p.z>-11.5f,"walk out of shop");
  }
  player.toFoot({Deli::ladderX,CURB,Deli::ladderZ+.55f},-PI/2); mcam.yaw=-PI/2;
  step(15); press(K_OLLIE); step(586);
  fprintf(stderr,"roof %.2f %.2f %.2f\n",hero.p.x,hero.p.y,hero.p.z);
  check(player.ladderEnd()==-1 && player.ground,"climb from sidewalk to roof");
  press(K_OLLIE); step(586);
  check(player.ladderEnd()==1 && player.ground,"climb down to sidewalk");
  player.toFoot({1,Deli::roof,-12.17f},PI/2); mcam.yaw=PI/2;
  press(K_6); step(45); hold_(K_AIM,true); step(36);
  place(32,0); auto &ped=life.npc[0]; ped.p.y=0; ped.yaw=-PI/2;
  const vec3 at=ped.p+vec3{0,1.17f,0};
  aimAt(at); fps.killT=9; press(K_FIRE);
  check(ped.hp>0 && ped.hp<1 && fps.killT>.38f,"scope on the roof hits a person below without a false kill marker");
  vec3 back={1,Deli::roof+1.6f,-14};
  check(W.ray(back,norm(at-back),30,true)<3,"parapet stops the shot from farther back");
  {
    SaveData raw, back;
    bool codes=true;
    for (int k=0;k<VK_N;k++) {
      int id=codeOf(k);
      codes &= id>=0 && id<VK_N && kindOf(id)==k;
      raw.rides.push_back({k,0xc8160c});
      raw.list |= 1ull<<k;
    }
    check(codes && kindOf(11)==VK_SPORTBIKE && kindOf(12)==VK_CHOPPER && kindOf(13)==VK_SCOOTER &&
          kindOf(14)==VK_BMX && codeOf(VK_CIVIC)==15,"old bike IDs and new car IDs");
    check(Saves::parse(Saves::text(raw),back) && raw.rides==back.rides && raw.list==back.list,
          "garage and wanted list round trip, including red paint");
  }
  game.in=Input();
  calm();
  player.toFoot({-44,.14f,stZ(46)+7},-PI/2); mcam.yaw=-PI/2; mcam.pitch=0;
  step(55);
  int civic=-1, types=0;
  for(auto &c:cars.v) if(c.on && honda(c.kind) && !c.locked && fabsf(c.p.z-stZ(46)-4.85f)<.5f && c.p.x>-61 && c.p.x<-30) {
    types |= 1<<(c.kind-VK_CIVIC);
    if(c.kind==VK_CIVIC) civic=c.id;
  }
  check(civic>=0 && types==31,"five unlocked Hondas on 46th");
  if(civic>=0) {
    auto &c=cars.v[civic];
    player.toFoot(player.doorSpot(c,1),-PI/2); mcam.yaw=-PI/2;
    step(30); press(K_ENTER);
    bool right=player.side>0;
    for(int i=0;i<240 && hero.mode!=PM_CAR;i++) step(1);
    check(right && hero.mode==PM_CAR && hero.veh==civic && !player.carLeft,"Civic: enter at the right door with F");
    if(hero.mode==PM_CAR && hero.veh==civic) {
      step(35);
      hold_(K_UP,true); hold_(K_MANUAL,true); press(K_CAM); hold_(K_MANUAL,false);
      float t0=gTime;
      step(8);
      check(game.photo.on && game.photo.zoom==1 && t0==gTime,"car photo: pause and ignore held accelerator");
      hold_(K_UP,false); step(1); press(K_CAM); press(K_OLLIE); press(K_RESET); press(K_HELP);
      check(game.photo.shot==1 && game.photo.lens==2 && game.photo.depth && !game.photo.guides && gTime==t0,
            "car photo: change angle, lens, depth and HUD while frozen");
      press(K_PAUSE); step(2);
      check(!game.photo.on && game.mode==Game::PLAY && gTime>t0 && hero.veh==civic,"car photo: Esc resumes driving");
      // Cycle through all 4 car cameras into true RHD Cockpit FPV (mode 3)
      mcam.mode = cam.mode = 0;
      press(K_CAM); const int m1 = mcam.mode;
      press(K_CAM); const int m2 = mcam.mode;
      press(K_CAM); const int m3 = mcam.mode;
      step(25);
      const vec3 locEye = c.local(player.camEye);
      const auto &fi = carArt.info[c.kind];
      const bool insideRhd = m1 == 1 && m2 == 2 && m3 == 3 && locEye.z > .15f && locEye.y < fi.roofY && locEye.y > c.s().seat.y + .40f;
      hold_(K_V, true), step(6);
      const bool lookedBack = dot(player.carView, c.fwd()) < -.75f;
      hold_(K_V, false), step(6);
      press(K_CAM);
      check(insideRhd && lookedBack && mcam.mode == 0, "Civic: C cycles into RHD cockpit FPV inside cabin and V looks back");
      hero.weapon=WP_PISTOL;
      hold_(K_AIM,true); mcam.yaw=hero.yaw+1.23f; step(35);
      check((game.shown.item&15)==WP_PISTOL && !(game.shown.item&ITEM_LEFT) && dot(game.shown.aim,c.right())>.5f,
            "Civic: aim out the right window");
      hold_(K_AIM,false); step(30); press(K_ENTER); step(150);
      check(hero.mode==PM_FOOT && c.local(hero.p).z>0,"Civic: leave on the right with F");
    }
  }
  {
    check(Traffic::queued(2,4,0) && !Traffic::queued(1,4,0) && !Traffic::queued(0,0,0),"traffic: active queue limits new spawns locally");
    Actor a;
    auto &car=cars.v[0];
    const auto old=car;
    car.on=true; car.v={}; car.wrecked=false;
    a.role=AR_THUG; a.parked=car.p; a.cover=0; a.coverGen=car.gen;
    a.p=a.post={5,0,0}; a.on=a.hostile=true; a.aim=1;
    a.nearMiss({0,1.44f,.56f},{1,0,0},2);
    check(a.sheltered() && a.aim==1,"wall stops near miss response");
    a.nearMiss({0,1.44f,.56f},{1,0,0},8);
    check(a.duck>0 && a.aim<.5f,"near miss interrupts aim in cover");
    car.v={2,0,0};
    check(!a.sheltered(),"moving car no longer protects shooter");
    car.v={}; ++car.gen;
    check(!a.sheltered(),"reused car slot is not the same cover");
    car=old;
  }
  {  // hands up or cowering, every way round: aimed at the chest or the head it is the chest or the head that is hit, never only an arm in front of it
    Rng g(9);
    int bad_ = 0, all_ = 0;
    for (int n = 0; n < 12; n++) {
      const Look l = citizenLook(g);
      for (const Clip *c : {&CL_HANDSUP, &CL_COWER})
        for (int a = 0; a < 8; a++)
          for (int j : {(int)J_CHEST, (int)J_HEAD}) {
            const Skel k = clipSkel({0, 0, 0}, 0, *c, .5f, l);
            const vec3 d = yawDir(a * PI / 4);
            Player::Zone z = Player::MISS;
            Player::traceBody(k, k.j[j] - d * 3, d, 6, z);
            all_++, bad_ += z == Player::MISS || z == Player::LEFT_ARM || z == Player::RIGHT_ARM;
          }
    }
    fprintf(stderr, "arms in the way %d of %d\n", bad_, all_);
    check(!bad_, "raised arms do not shield anybody");
  }
  {  // the man at the wheel can be hit through his window, dies there, and is dragged out dead
    player.toFoot({-33, 0, -1}, 0), step(20);
    const int i = cars.spawn(VK_SEDAN, hero.p + vec3{5, .1f, 0}, PI / 2, VM_SIM);
    Vehicle &c = cars.v[i];
    c.driver = DR_CIVIL;
    step(30);
    const vec3 head = driverSkel(Player::carSnap(c)).j[J_HEAD], o = head + c.right() * (player.homeSide(c) * 4.f), d = norm(head - o);
    const float t = player.bullet(o, d, 60, .35f, DR_PLAYER, -1);
    check(c.crew < 1 && t > 3.5f && t < 4.2f, "a bullet reaches the driver through the glass");
    for (int k = 0; k < 4 && c.driver > 0; k++) player.bullet(o, d, 60, .35f, DR_PLAYER, -1);
    check(c.driver == DR_NONE && c.corpse == DR_CIVIL, "he dies at the wheel");
    step(20);
    check(game.shown.veh_[i].corpse == DR_CIVIL, "and is still seen there");
    player.toFoot(player.doorSpot(c, player.homeSide(c)), 0);
    c.v = {0, 0, 0};
    player.beginEnter(i);
    for (int k = 0; k < 400 && hero.mode != PM_CAR; k++) step(1);
    int dead = 0;
    for (auto &n : life.npc) dead += n.on && n.hp <= 0 && n.rag >= 0;
    check(hero.mode == PM_CAR && c.corpse < 0 && dead, "taking his car drags him out");
    player.toFoot({-33, 0, -1}, 0), cars.remove(i), step(20);
    hero.heat = 0;
  }
  {  // a car bearing down on people: most step aside, some freeze, a few leap, hardly anybody rolls
    int step_ = 0, freeze = 0, leap = 0, roll = 0;
    const int i = cars.spawn(VK_SEDAN, hero.p + vec3{40, .1f, 0}, 0, VM_SIM);
    for (int n = 0; n < 200; n++) {
      Vehicle &c = cars.v[i];
      c.gen = 5000 + n * 7, c.driver = DR_RACER, c.v = {12, 0, 0};
      auto &q = life.npc[0];
      q = Life::Npc();
      q.on = true, q.id = 3 + n * 5, q.hp = 1, q.look = citizenLook(*new Rng(n)), q.lk = gWardrobe.put(q.look), q.guts = .5f;
      q.p = c.p + vec3{c.s().half.x + 5, -c.p.y + CURB * 0, .2f}, q.p.y = c.p.y;
      life.threats(DT);
      if (q.rag >= 0) leap++, life.ragOf[q.rag] = -1, q.rag = -1;
      else if (q.mode == Life::M_DIVE) roll++;
      else if (q.stun > .3f && len(q.slide) < .1f) freeze++;
      else if (len(q.slide) > 1) step_++;
    }
    life.npc[0].on = false, cars.remove(i);
    fprintf(stderr, "aside %d frozen %d leap %d roll %d\n", step_, freeze, leap, roll);
    check(step_ > 90 && freeze > 20 && leap > 20 && roll > 0 && roll < 20, "people dodge like people");
  }
  {
    auto expression=expressionOf(NpcS{},0.f);
    NpcS x; x.talk=.5f; x.react=1;
    auto talking=expressionOf(x,.3f);
    x.pose=PK_FALLEN;
    check(talking.w[Bodies::MO_TALK]>0 && talking.w[Bodies::MO_FEAR]>expression.w[Bodies::MO_FEAR] && expressionOf(x,.46f).w[Bodies::MO_DEAD]==1,"faces follow speech, alertness and unconsciousness");
    auto k=solveBody(moveBody({0,0,0},0,Move(),player.look,0));
    bool ok=true;
    for(int q=0;q<4;q++){
      int j=q<2?(q?J_SHR:J_SHL):(q==2?J_HIPL:J_HIPR);
      vec3 p=q<2?k.j[j+1]:lerp(k.j[j+1],k.j[j+2],.5f);
      Player::Zone z=Player::MISS;
      Player::traceBody(k,p+vec3{0,0,(q%2?1.f:-1.f)},vec3{0,0,(q%2?-1.f:1.f)},q<2?.97f:2.f,z);  // short of the trunk behind the arm
      ok &= z==Player::LEFT_ARM+q;
    }
    check(ok,"animated arms and legs use their own hit zones on both sides");
    Player::Zone z=Player::MISS;
    Player::traceBody(k,k.j[J_HEAD]+vec3{0,1,0},{0,-1,0},2,z);
    check(z==Player::HEAD,"vertical ray hits head from above");
    float travel=.2f,rest=3100.f,height=SUSP_REST*travel;
    float base=wheelLoad(rest,travel,height,height,0,0,1);
    check(fabsf(base-rest)<.1f && wheelLoad(rest,travel,height,height,-.5f,12,1)<base &&
          wheelLoad(rest,travel,height,height,.5f,12,1)>base &&
          wheelLoad(rest,travel,.275f,height,5,20,1)<=6*rest,"wheel load: static ride height, compression, rebound, stop");
    Fps f;
    Rng r(166);
    f.fired(true,0,r); float first=f.impulseSide;
    f.fired(true,0,r); float second=f.impulseSide;
    f.settle(.42f,true); f.fired(true,0,r);
    check(second!=first && first==f.impulseSide && f.burstIndex==1, "SMG pattern resets after the trigger rests");
    auto &c=viewmodel.brass[0];
    c={{-33,.5f,0},{.4f,0,.1f},0,0,.019f,0};
    for(int i=0;i<195;i++) viewmodel.animateCases(DT);
    check(c.bounces==3 && fabsf(c.p.y-.005f)<.03f,"spent case settles on pavement");
    for(int i=0;i<270;i++) viewmodel.animateCases(DT);
    check(c.age>3.6f,"spent cases expire");
  }
  {  // ---- MG (8), slow bleedout, dismemberment, sprint bumping and RPG (9) ----
    calm();
    player.toFoot({-33, 0, -1}, 0), mcam.yaw = 0, mcam.pitch = 0, step(20);
    hero.ammo[WP_MG] = 160, fps.mag[WP_MG] = 80;
    press(K_8);
    step(35);
    check(hero.weapon == WP_MG && fps.mag[WP_MG] == 80 && R.heldOn, "8 selects the heavy machine gun");
    hold_(K_FIRE, true), step(36), hold_(K_FIRE, false), step(5);
    check(fps.mag[WP_MG] <= 76 && fps.mag[WP_MG] >= 72, "MG fires full auto");

    // Repeated leg hits cause slow ~25-35 s bleedout while conscious at first
    calm();
    player.toFoot({-33, 0, -1}, 0), mcam.yaw = 0, mcam.pitch = 0, step(15);
    press(K_3), step(25);
    place(6, 0);
    auto &bled = life.npc[0];
    bled.hp = 1.f, bled.blood = 1.f, bled.bleed = 0.f, bled.wounds = 0;
    const vec3 footA = bled.p + vec3{0, .28f, -.08f};
    const vec3 dirA = norm(footA - (player.base() + fps.rel));
    player.bullet(player.base() + fps.rel, dirA, 30, .20f, DR_PLAYER, -1);
    player.bullet(player.base() + fps.rel, dirA, 30, .20f, DR_PLAYER, -1);
    const bool bleedingDown = bled.rag >= 0 && bled.hp > 0 && bled.bleed >= .022f;
    step(300);  // 5 s: still alive and bleeding out
    const bool stillAliveAt5s = bled.hp > 0 && bled.blood < .95f && bled.blood > .45f;
    for (int t = 0; t < 2400 && bled.hp > 0; t++) step(1);  // up to 40 s more
    check(bleedingDown && stillAliveAt5s && bled.hp <= 0 && bled.blood <= 0, "repeated leg hits bleed out slowly over ~25-35 s");

    // Close-range shotgun dismemberment respects fx.bloodOn
    gBodies.clearSevers();
    calm();
    player.toFoot({-33, 0, -1}, 0), mcam.yaw = 0, mcam.pitch = 0, step(15);
    hero.ammo[WP_SHOTGUN] = 24, fps.mag[WP_SHOTGUN] = 6;
    press(K_7), step(35);
    place(2.4f, 0);
    auto &vic1 = life.npc[0];
    vic1.hp = 1.f;
    const bool savedBlood = fx.bloodOn;
    fx.bloodOn = false;
    aimAt(vic1.p + vec3{0, 1.62f, 0});
    press(K_FIRE);
    step(4);
    const uint8_t maskOff = gBodies.severedMask(vic1.id);
    step(75);
    place(2.4f, 0);
    auto &vic2 = life.npc[0];
    vic2.id += 99, vic2.hp = 1.f;
    fx.bloodOn = true;
    aimAt(vic2.p + vec3{0, 1.62f, 0});
    press(K_FIRE);
    step(4);
    const uint8_t maskOn = gBodies.severedMask(vic2.id);
    fx.bloodOn = savedBlood;
    check(maskOff == 0 && maskOn != 0, "close-range shotgun dismembers only when blood effects are on");

    // Hard sprint bump knocks a pedestrian down into ragdoll
    calm();
    player.toFoot({-33, 0, -1}, 0), mcam.yaw = 0, mcam.pitch = 0, step(15);
    press(K_1), step(10);
    place(3.2f, 0);
    auto &bumped = life.npc[0];
    bumped.hp = 1.f, bumped.mode = Life::M_STAND, bumped.rag = -1, bumped.yaw = 0, bumped.stun = 0;
    hold_(K_UP, true), hold_(K_MANUAL, true);
    bool knocked = false;
    for (int t = 0; t < 70; t++) {
      step(1);
      if (bumped.rag >= 0) {
        knocked = true;
        break;
      }
    }
    hold_(K_UP, false), hold_(K_MANUAL, false);
    check(knocked, "sprinting straight into a pedestrian knocks them down");

    // RPG (9): launch rocket onto the street ahead and verify detonation
    calm();
    player.toFoot({-33, 0, -1}, 0), mcam.yaw = 0, mcam.pitch = 0, step(15);
    hero.ammo[WP_RPG] = 6, fps.mag[WP_RPG] = 1;
    press(K_9);
    step(35);
    check(hero.weapon == WP_RPG && fps.mag[WP_RPG] == 1 && R.heldOn, "9 selects the RPG launcher");
    mcam.pitch = .22f, step(5);
    press(K_FIRE);
    step(2);
    bool flying = false;
    for (const auto &rk : player.rockets) flying |= rk.on;
    check(flying && fps.mag[WP_RPG] == 0, "RPG fires a live rocket and empties the tube");
    step(45);
    bool stillFlying = false;
    for (const auto &rk : player.rockets) stillFlying |= rk.on;
    check(!stillFlying, "RPG rocket impacts and detonates");
    mcam.pitch = 0;
    police.clear();
    hero.heat = 0;
    player.shake = 0;
    W.restore({});
  }
  fprintf(stderr, bad ? "%d wrong\n" : "all good\n", bad);
  _Exit(bad ? 1 : 0);
}
