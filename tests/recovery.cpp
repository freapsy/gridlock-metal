// Headless windshield ejection on the same flat asphalt as handling.cpp.
// build/recovery [crash magnitude] [run|idle] [lateral input]
// D-1 logged EV_CRASH 45.31 at frame 44. Isolate that impulse from
// secondary collisions. Follow mode d at two physics ticks per frame.
#define GAME_TEST
#include "../gridlock.cpp"
#include <cassert>
#include <chrono>
struct Contact {
  vec3 start{};
  int ticks=0;
  float drift=0;
  bool update(vec3 p) {
    if (p.y>.025f) {ticks=0; return false;}
    if (!ticks++) start=p;
    drift=std::max(drift,len(flat(p-start)));
    return ticks==5;
  }
};
static float degrees(vec3 a,vec3 b){
  assert(len(a)>.01f && len(b)>.01f);
  return acosf(clampf(dot(norm(a),norm(b)),-1,1))*180/PI;
}

struct RecoveryCheck {
  int hand=-1,head=-1,rest=-1,rise=-1,release=-1,air=0,kneeling=0,steps=0,posts=0;
  float knee=0,hip=0,elbow=0,peak=0,depth=0,slide=0,hipHeight=0;
  float lengths[4]{};
  vec3 last{};
  Contact contact[4];
  float previous[2][12]{};
  Skel was[2]{};
  void sample(int tick){
    const Ragdoll &g=player.rag;
    const auto &k=player.sk;
    const auto &j=k.j;
    for(int i=0;i<J_N;i++) {
      assert(std::isfinite(dot(j[i],j[i])));
      if(i!=J_LOOK) depth=std::max(depth,-j[i].y);
    }
    if(g.upT<=0) {
      // Solver particles have thickness. Check their lower surfaces,
      // as well as the retargeted joints and shoe and palm markers.
      for(int i=0;i<J_SOL;i++) depth=std::max(depth,Ragdoll::RAD[i]-g.p[i].y);
      if(hand<0 && (g.p[J_HAL].y<=.041f || g.p[J_HAR].y<=.041f)) hand=tick;
      if(head<0 && g.p[J_HEAD].y<=.111f) head=tick;
      if(g.lies>=4 && len(g.vel())<.65f) {
        if(rest<0) rest=tick;
      } else rest=-1;
    }
    if(g.upT>=0) {
      if(rise<0) {
        rise=tick;
        assert(g.tape>=0 && j[J_ANL].y<.19f && j[J_ANR].y<.19f);
      }
      if(hero.mode==PM_FOOT && release<0) {
        release=tick;
        hipHeight=j[J_PELVIS].y;
        last=hero.p;
      }
      if(release<0 && std::min(j[J_KNL].y,j[J_KNR].y)<.08f &&
          fabsf(j[J_KNL].y-j[J_KNR].y)>.12f) ++kneeling;
      // Track the toe and heel independently, including contact across
      // the mode switch. Measure against touchdown, not the last tick.
      for(int i=0;i<4;i++) {
        const vec3 p=j[J_TOEL+i];
        if(contact[i].update(p)) {
          if(release<0) ++posts;
          else if(i>=2 && steps<4) {
            lengths[steps++]=len(flat(p-last));
            last=p;
          }
        }
        slide=std::max(slide,contact[i].drift);
      }
    }
    const int parity=tick%2; // Check both 60 Hz sampling offsets.
    float angles[12]{};
    vec3 spine=j[1]-j[0];
    for(int side=0;side<2;side++) {
      int h=J_HIPL+3*side,a=J_SHL+3*side;
      vec3 thigh=j[h+1]-j[h],shin=j[h+2]-j[h+1],upper=j[a+1]-j[a];
      angles[side]=degrees(thigh,shin);
      angles[2+side]=degrees(-spine,thigh);
      angles[4+side]=degrees(upper,j[a+2]-j[a+1]);
      angles[6+side]=degrees(-spine,upper);
      angles[8+side]=degrees(-shin,j[J_TOEL+side]-j[h+2]);
      assert(angles[side]<155 && angles[2+side]<145 && angles[4+side]<150);
      assert(angles[6+side]<178 && angles[8+side]>45 && angles[8+side]<150);
      assert(fabsf(len(upper)-.28f)<.015f && fabsf(len(j[a+2]-j[a+1])-.27f)<.015f);
    }
    angles[10]=degrees(spine,j[2]-j[1]);
    angles[11]=degrees(j[2]-j[1],j[3]-j[2]);
    assert(angles[10]<50 && angles[11]<65);
    if(parity && hand<0 && g.lies==0) {
      ++air;
      knee=std::max(knee,fabsf(angles[0]-angles[1]));
      hip=std::max(hip,fabsf(angles[2]-angles[3]));
      elbow=std::max(elbow,fabsf(angles[4]-angles[5]));
    }
    if(tick>=2) {
      for(int i=0;i<12;i++){
        float change=fabsf(angles[i]-previous[parity][i]);
        if(change>=35) fprintf(stderr,"tick %d angle %d changed %.1f to %.1f\n",tick,i,previous[parity][i],angles[i]);
        peak=std::max(peak,change);
      }
      for(int i=1;i<J_SOL;i++){
        int p=PARENT[i];
        float change=degrees(j[i]-j[p],was[parity].j[i]-was[parity].j[p]);
        if(change>=35) fprintf(stderr,"tick %d bone %d changed %.1f degrees\n",tick,i,change);
        peak=std::max(peak,change);
      }
    }
    was[parity]=k;
    std::copy(angles,angles+12,previous[parity]);
  }
  void finish(bool idle){
    float duration=(release-rest)*DT;
    printf("air %d frames, L/R knee %.1f hip %.1f elbow %.1f deg, hand/head %d/%d, rest/rise/run %d/%d/%d (%.3fs), "
           "peak %.1f deg/frame, depth %.2f cm, slip %.2f cm, supports %d/%d, steps %.2f %.2f %.2f %.2f m\n",
           air,knee,hip,elbow,hand,head,rest,rise,release,duration,peak,100*depth,100*slide,posts,steps,
           lengths[0],lengths[1],lengths[2],lengths[3]);
    fflush(stdout);
    assert(air>=12 && knee>20 && hip>12 && elbow>20);
    assert(hand>=0 && (head<0 || hand<head) && hand<rest && rest<=rise && rise<release);
    assert(kneeling>=4 && (idle ? hipHeight>.87f : hipHeight<.87f) && duration>=1.8f && duration<=2.6f);
    // 35 degrees per video frame permits a rapid protective reflex,
    // but catches a one-frame knee flip or a snapped blend.
    assert(peak<35 && depth<=.02f && slide<.03f);
    assert(posts>=2);
    if(!idle) assert(steps==4 && lengths[0]<lengths[1] && lengths[1]<lengths[2] && lengths[2]<lengths[3]);
  }
};

int main(int argc,char **argv){
  W.cell.resize(World::GX * World::GZ);
  const auto *model=CarBuild::foreignOf(VK_MUSCLE);
  auto &seat=carArt.info[VK_MUSCLE];
  seat.helm=model->helm; seat.helmR=.185f; seat.helmTilt=.42f;
  seat.floorY=model->floorY; seat.roofY=model->roofY;
  int id=cars.spawn(VK_MUSCLE,{-38,0,-1},0,VM_SIM);
  auto &car=cars.v[id];
  player.enter(id);
  for(int j=0;j<90;j++){cars.step(DT);gEvents.flip();}
  fps.on=false;
  hero.hp=1; hero.weapon=WP_FISTS;
  hero.look=norm(vec3{-1,0,argc>3?float(atof(argv[3])):0.f});
  gEvents.push(EV_CRASH,car.at({1,.4f,0}),argc>1?atof(argv[1]):45.31,id,DR_CIVIL);
  gEvents.flip();
  player.events();
  cars.remove(id);
  assert(hero.mode==PM_RAGDOLL);
  gEvents.flip();
  RecoveryCheck check;
  Input in{};
  const bool idle=argc>2 && !strcmp(argv[2],"idle");
  using Clock=std::chrono::steady_clock;
  double total=0, selection=0;
  for(int tick=0;tick<800;tick++){
    gTime+=DT;
    const bool hurry=!idle && check.rise<0 && tick>=110 && (tick-110)%12==0;
    in.down[K_UP]=hurry || (!idle && check.rise>=0 && tick-check.rise>=196);
    in.down[K_MANUAL]=!idle && hero.mode==PM_FOOT;
    in.hit[K_UP]=hurry;
    auto begin=Clock::now();
    player.step(in,DT);
    double us=std::chrono::duration<double,std::micro>(Clock::now()-begin).count();
    total+=us;
    if(check.rise<0 && player.rag.upT>=0) selection=us;
    check.sample(tick);
    if(check.release>=0 && tick-check.release>=160){
      printf("Player::step mean %.1f us/tick, rise selection tick %.1f us\n",total/(tick+1),selection);
      break;
    }
  }
  check.finish(idle);
}
