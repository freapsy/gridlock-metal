#pragma once

// Bind a published collision to the precise observation made in Life::hear.
// Only the current tick borrows the queue. Blood owns all follow-up decisions.
struct StreetFlight {
  gridlock_StreetFilm record{};
  int slot=-1;
  vec3 before{}, velocity{};
  uint32_t plate=0;

  void observe(float dt, bool active) {
    const bool disabled=!active || hero.dead || hero.busted || police.off || police.cap<=0 ||
                        hero.heat>0 || police.call.delay>0;
    if(disabled) { record={}; slot=-1; return; }
    if(life.lastFilmer>=0 && life.filmedEvent>=0 && size_t(life.filmedEvent)<gEvents.last.size()){
      gridlock_BusEvent events[256];
      size_t count=0;
      for(const auto &q:gEvents.last)
        events[count++]={q.type,q.p.x,q.p.y,q.p.z,q.mag,q.who,q.by};
      const int hitIndex=bloodCall<grid_film_contact>(events,count,life.filmedEvent,hero.veh);
      if(hitIndex<0) return;
      const Event &e=gEvents.last.begin()[hitIndex];
      const auto *c=e.who>=0 && e.who<VEH_MAX? &cars.v[e.who]:nullptr;
      const vec3 axis=flat(e.p-before);
      const gridlock_StreetImpact hit{Player::walkPoint(e.p),plate,life.lastFilmer,e.mag,
        dot(velocity,axis)/std::max(.01f,len(axis)),c && c->on && !c->mission && c->driver==DR_CIVIL,
        e.type==EV_CRASH && e.by==DR_PLAYER && e.who!=hero.veh};
      if(bloodCall<grid_film_begin>(&record,&hit)){
        slot=-1;
        for(int i=0;i<NPC_N;++i) if(life.npc[i].on && life.npc[i].id==record.witness){slot=i;break;}
        if(slot<0){record={};return;}
        gDash.hint("Witness filming. Stop near the crash.",2.2f);
      }
    }
    if(!record.car || slot<0) return;
    auto &n=life.npc[slot];
    const gridlock_FilmDeparture frame{dt,len(flat(hero.p-Player::walkVec(record.at))),len(flat(hero.v)),n.id,
      Life::up(n) && n.hp>0 && n.mode==Life::M_GAWK && n.act==Life::AC_FILM, disabled};
    gridlock_Rng r{police.r.s};
    int out=bloodCall<grid_film_tick>(&record,&frame,&police.call,&r);
    police.r.s=r.s;
    if(out==1) gDash.hint("You stopped. No hit-and-run report.",2);
    if(out==2) gDash.hint("Witness reported your car.",2);
  }
};
