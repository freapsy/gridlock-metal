#pragma once
// Only handles into the host world live here. The lift and stock timeline is snapshotted for replay.
struct Delivery {
  gridlock_DeliState state{};
  gridlock_DeliView last{};
  int driver=-1, id=-1;
  GpuMesh deck,pallet,carton,rail,pair,liner,arms;
  static bool contact(vec3 p,float r) { return bloodCall<grid_deli_block>(p.x,p.y,p.z,r); }
  bool obstacle(int truck) const {
    if (contact(hero.p,.29f)) return true;
    for (const auto &n:life.npc) if(n.on && contact(n.p,.27f)) return true;
    for (const auto &c:cars.v) if(c.on && c.id!=truck && fabsf(c.p.x)<10 && fabsf(c.p.z+4.68f)<10) {
      auto h=VEH[c.kind].half;
      vec3 axis=qrot(c.q,{1,0,0});
      for(float x=h.z-h.x;x<h.x;x+=std::max(.35f,h.z)) if(contact(c.p+axis*x,h.z)) return true;
    }
    return false;
  }
  static void speak(Life::Npc &n,unsigned cue,const char *msg) {
    vec3 d=hero.p-n.p;
    float dist=len(d);
    if(!Life::up(n)||dist>6 || (dist>.1f && W.ray(n.p+vec3{0,1.42f,0},d/dist,dist,true)<dist-.22f)) return;
    if(!life.voiceCue(n,cue)){n.say=msg;n.sayT=2.2f;}
  }
  void step(float dt,bool control) {
    if (driver<0 && !state.held && (fabsf(hero.p.x)>46 || fabsf(hero.p.z+8)>46)) {last={};return;}
    const int slot=traffic.deliveryBay;
    int truck=slot>=0 && slot<int(traffic.spot.size())?traffic.spot[slot].car:-1;
    const auto *c=truck>=0?&cars.v[truck]:nullptr;
    const bool ready=c && c->on && c->kind==VK_TRUCK && c->mode==VM_PARKED &&
      !((c->broken|c->loose)>>VP_TRUNK&1) && len(flat(c->p-traffic.spot[slot].p))<.2f;
    if(driver>=0) {
      auto &n=life.npc[driver];
      if(!n.on||n.id!=id||!n.puppet) { driver=-1; if(len(hero.p-vec3{0,0,-8})>40) id=-1; }
      else if(n.hp<=0||!Life::up(n)||n.mode!=Life::M_PUPPET||!ready){
        life.release(driver);driver=-1;
      } else if(len(hero.p-n.p)>42) { life.drop(driver);driver=-1; id=-1; }
    }
    if(!ready || (driver<0 && len(hero.p-c->p)>42)) id=-1;
    if(ready && id<0 && len(hero.p-c->p)<35) {
      Rng r(108);
      auto l=roleLook(RL_WORKER,r);
      l.top=l.hat={.018f,.062f,.135f};l.hatT=2;l.fem=false;l.hold=l.bag=0;
      driver=life.hire(l,{-.33f,.14f,-6.32f},1.57f);
      if(driver>=0) id=life.npc[driver].id;
    }
    // Mission zero checks proximity only. Other jobs still own E.
    bool usable=control && !hero.dead && !hero.busted && hero.mode==PM_FOOT && player.stage==Player::S_WALK &&
      player.act==Player::A_MOVE && missions.cur<=0 && !missions.talking() && !places.busy() && !IFone::phone.active() && !gWheel.open;
    if(ready && state.rig.phase>0 && hero.mode==PM_FOOT && !hero.dead) {
      auto point=__builtin_bit_cast(gridlock_DynamicsVec,hero.p);
      hero.p=__builtin_bit_cast(vec3,bloodCall<grid_deli_clearance>(&state.rig,&point));
    }
    // Carrying and the weapon IK must never drive the same pair of hands.
    const bool handsFree=hero.weapon==WP_FISTS && !player.aiming && player.aimW<=.02f;
    bool stop=false;
    if(driver>=0 && (state.walk>0 || state.worker)) {
      const auto &n=life.npc[driver];
      auto ahead=[&](vec3 p){auto d=flat(p-n.p);return dot(d,yawDir(n.yaw))>0 && len(d)<.62f;};
      stop=ahead(hero.p);
      for(const auto &q:life.npc) if(q.on && q.id!=id && ahead(q.p)) stop=true;
    }
    const bool moving=!state.paused && (state.command!=0 ||
        (state.timer<=dt && (state.boxes>0 || state.stock<=2)));
    const gridlock_DeliInput input{{hero.p.x,hero.p.y,hero.p.z},dt,hero.hp,int(hero.cash),ready,driver>=0,
        ready && (gKeys.act || moving) && obstacle(truck),stop,usable && handsFree,gKeys.act,
        hero.dead||hero.busted||hero.mode!=PM_FOOT||missions.cur>0||!handsFree,gTime,inter.robbed.deli_until};
    last=bloodCall<grid_deli_step>(&state,&input);
    if(ready){last.truck=truck;last.gen=c->gen;}
    if(driver>=0){
      auto &n=life.npc[driver];last.actor=n.id;
      auto p=__builtin_bit_cast(vec3,last.driver);
      n.v=(p-n.p)/dt;n.p=p;n.yaw=last.yaw;n.sp=last.speed;
      if(last.event==4) speak(n,1,"Taking that inside?");
      if(last.event==2) speak(n,14,"Hey, easy!");
    }
    if(last.used)gKeys.act=false;
    static const char *hint[]={"","[E] Run lift","[E] Pause lift","[E] Reverse lift","[E] Carry a box to Lucky 7",
      "[E] Stock the shelf","[E] Cola + chips  $2","Sold out - delivery pending","[E] Put the box back","","Lift blocked - stand clear"};
    if(last.hint==12) gDash.hint(fmt("Lucky 7 closed after hold-up. Reopens in %ds",last.wait_seconds),.2f);
    else if(last.hint) gDash.hint(hint[last.hint],.2f);
    else if(usable && !handsFree && ready && len(flat(hero.p-vec3{0,0,-6.5f}))<1.6f)
      gDash.hint("Put your weapon away to help with the delivery",.2f);
    if(last.event==4) gDash.say("LUCKY 7","Through the door, first shelf on the left",0xffc020,4);
    if(last.event==9) gDash.say("LUCKY 7","You need $2",0xff8844,2);
    if(last.event==5||last.event==6){
      hero.cash+=last.due;hero.hp=last.health;
      gDash.say("LUCKY 7",last.event==6?"Cola + chips   -$2":last.due?"Stocked   +$12 tip":"Stocked",0xffc020,2);
      for(auto &n:life.npc) if(n.on && n.vendor && n.clerk && len(n.p-hero.p)<5) {speak(n,136,"Thanks!");break;}
    }
  }
  void write(Snap &s) {
    s.delivery=last;
    if(last.held){
      auto pose=__builtin_bit_cast(gridlock_PedSkeleton,s.sk);
      auto p=__builtin_bit_cast(gridlock_DynamicsVec,s.pos),f=__builtin_bit_cast(gridlock_DynamicsVec,yawDir(s.heading));
      bloodCall<grid_deli_pose>(&pose,&p,&f,1.f);
      s.sk=__builtin_bit_cast(Skel,pose);
    }
  }
  void build(){
    auto upload=[](GpuMesh &gpu,int i){Mesh m;MB b(&m);NightMesh::put<grid_placed_dock>(b,unsigned(i));gpu.upload(m);};
    upload(deck,0);upload(carton,1);upload(rail,2);upload(liner,3);upload(arms,4);
    Mesh cargo;MB b(&cargo);dsCargo(b,7);pallet.upload(cargo);
    Mesh stock;MB mb(&stock);
    for(auto kind:{Kit::WA_BAG,Kit::WA_BOTTLE}) for(auto &g:Kit::goods[0]) if(g.kind==kind) {
      const auto print=S(vec3{1,1,1},M_SIGN,.33f);
      if(kind==Kit::WA_BAG) {
        gridlock_DeliPrint vertices[112];
        if(bloodCall<grid_deli_bag>(vertices,112)!=112) continue;
        for(int i=0;i<112;i++) {
          auto &a=vertices[i];mb.st=i<56?print:S(0xa41f16,M_PLAIN,.39f);
          auto index=mb.vert(__builtin_bit_cast(vec3,a.p),__builtin_bit_cast(vec3,a.n),
            {lerp(g.uv.x,g.uv.z,a.u),lerp(g.uv.y,g.uv.w,a.v)});
          if(i%56>=7 && i%7) {mb.tri(index-8,index-7,index);mb.tri(index-8,index,index-1);}
        }
      } else {
        gridlock_DeliRing t[17];int count=int(bloodCall<grid_deli_bottle>(t,17));
        for(int i=1;i<count;i++) {
          auto &k=t[i];vec3 base{.09f,t[i-1].y,.03f};
          mb.st=k.kind==1?print:k.kind==2?S(0xffe6bf,M_PLAIN,.34f):S(g.side,M_PLAIN,.14f);
          if(k.kind==1) Kit::wrap(mb,base,k.radius,k.y-base.y,g.uv,0,16);
          else mb.cyl(base,{base.x,k.y,base.z},t[i-1].radius,k.radius,16,i==count-1);
        }
      }
      break;
    }
    pair.upload(stock);
  }
  void draw(const Snap &s,const View &v) {
    const auto &d=s.delivery;
    if(apart()||len(v.eye-vec3{0,1,-9})>45) return;
    if(!deck.n) return;
    if(d.active && d.truck>=0 && s.veh_[d.truck].gen==uint32_t(d.gen)) {
      auto &o=s.veh_[d.truck];auto x=mTrans(o.p)*mQuat(o.q);
      R.inst(&liner,x);
      R.inst(&pallet,x*mTrans({.14f,1.02f,.06f}));
      const auto &r=d.rig;
      if(r.deck_x< -3.66f){
        const vec3 a{-3.57f,.86f,0},b{r.deck_x+.4f,r.deck_top-.046f,0},ab=b-a;
        R.inst(&arms,x*mTrans((a+b)*.5f)*mQuat(qaxis({0,0,1},atan2f(ab.y,ab.x))),{len(ab),1,1,1});
      }
      R.inst(&deck,x*mTrans({d.rig.deck_x,d.rig.deck_top,0}));
      auto y=x*mTrans({d.rig.pallet_x,d.rig.pallet_y,0});
      R.inst(&pallet,y);
      for(int i=0;i<d.boxes;++i)R.inst(&carton,y*mTrans({0,1.298f,i?.21f:-.21f}));
    }
    auto carry=[&](vec3 p,float yaw){R.inst(&carton,mAt(p,yaw)*mTrans({.36f,1.08f,0}));};
    if(d.carry)carry(__builtin_bit_cast(vec3,d.driver),d.yaw);
    if(d.held)carry(s.pos,s.heading);
    if(len(v.eye-vec3{-1.3,1.4,-13.3})<14){
      auto x=mTrans({-1.3f,1.39f,-13.30f});
      R.inst(&rail,x);
      for(int i=0;i<d.stock;i++)R.inst(&pair,x*mTrans({(i-2.5f)*.34f,0,0}));
    }
  }
};
static Delivery deli;
