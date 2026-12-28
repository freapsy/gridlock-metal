// Sunny with a live resident. Exercise the menu edge and the same draw path as play.
#define LOOK_LIBRARY
#include "look.cpp"
#include <cassert>
// One triangle beyond the old fixed scratch space. A clamp would still
// lose the last triangle. The second pass reads from the resized mesh.
static void denseMark() {
  Bodies::Part part;
  part.v.resize(3);
  Mesh mesh;
  mesh.v.resize(3);
  for (int k=0;k<3;++k) {
    part.v[k].n[0]=127;
    part.v[k].p[1]=k==1 ? 300 : 0;
    part.v[k].p[2]=k==2 ? 300 : 0;
    mesh.v[k].p=Bodies::rest(part.v[k]);
    mesh.v[k].n={1,0,0};
  }
  for(int k=0;k<65538;++k) part.i.push_back(k%3);
  gBodies.who=17;
  gBodies.hole[0]={17,{},vec3{1,0,0},gTime,1};
  gBodies.holes=1;
  gBodies.bleed(mesh,part,0,true);
  assert(mesh.i.size()==part.i.size() && mesh.v.size()==part.i.size()+3);
  for(size_t k=0;k<mesh.i.size();++k) {
    assert(mesh.i[k]==k+3);
    assert(len(mesh.v[k+3].p-mesh.v[k%3].p)<.002f);
  }
  gBodies.holes=0;
  gBodies.who=-1;
}
int main() {
  denseMark();
  w=960; h=540;
  boot(true);
  front.setQuality(getenv("QUALITY") ? atoi(getenv("QUALITY")) : 3);
  front.blockAt=front.smallAt=true;
  front.leave();
  game.mode=Game::PLAY;
  fps.on=true;
  fx.bloodOn=true;
  hero.weapon=WP_PISTOL;
  step(6);
  int i=0;
  while(i<NPC_N && !life.npc[i].on) ++i;
  assert(i<NPC_N && gSmallBlock);
  auto &n=life.npc[i];
  const vec3 frontDir=yawDir(n.yaw);
  const vec3 eye=n.p+frontDir*1.65f;
  player.toFoot(eye,n.yaw+PI);
  cam.yaw=mcam.yaw=n.yaw+PI;
  mcam.pitch=0;
  step(5);
  auto pause=[](){
    game.in.hit[K_PAUSE]=true;
    step(2);
    assert(game.mode==Game::PAUSE);
    game.in.hit[K_PAUSE]=true;
    step(2);
    assert(game.mode==Game::PLAY);
  };
  pause();
  const auto &o=game.shown.npc[i];
  const Skel sk=personSkel(o,gWardrobe[o.look],game.shown);
  const vec3 head=sk.j[J_HEAD], from=hero.p+vec3{0,1.62f,0};
  fprintf(stderr,"NPC %d look %d head distance %.2f pause before OK\n",o.id,o.look,len(head-from));
  Player::Zone zone=Player::MISS;
  player.traceNpc(i,from,norm(head-from),60,zone);
  assert(zone==Player::HEAD);
  const auto distance=player.bullet(from,norm(head-from),60,.35f,DR_PLAYER,-1,false,WP_PISTOL);
  fprintf(stderr,"hit %.3f wounds %d shots %zu hp %.3f\n",distance,n.wounds,gBodies.shots.size(),n.hp);
  assert(distance<3 && !gBodies.shots.empty());
  pause();
  assert(gBodies.holes>0);
  pause();
  step(8);
  pause();
  fprintf(stderr,"Sunny pistol, head impact and resume OK, marks %d\n",gBodies.holes);
  W.shut();
  _Exit(0);
}
