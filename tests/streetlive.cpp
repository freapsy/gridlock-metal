// Use GRIDLOCK_STREET_VOICES=/path/to/local/pack build/streetlive <existing output dir>.
// The game and Core Audio mixer run offline. No capture of the user's system audio.
#define LOOK_LIBRARY
#include "look.cpp"
#include <cassert>
int main(int argc, char **argv) {
  if(argc!=2) return 2;
  boot(true);
  gStory=false;
  front.setQuality(3);
  quick=true;
  game.in.hit[K_OK]=true;
  step(2);
  fps.on=true;
  hero.weapon=WP_FISTS;
  player.toFoot({-33,.18f,-9},0);
  mcam.yaw=mcam.pitch=0;
  step(15);
  gDash.line.clear(); gDash.tipT=0;
  life.hushT=50;
  for(auto &q:life.npc) q.on=false;
  auto &n=life.npc[0];
  n=Life::Npc{};
  n.p=n.home=hero.p+vec3{1.95f,0,0};
  n.on=true;
  n.want=0;
  n.guts=.45f;
  Rng r(107);
  do n.look=citizenLook(r); while(n.look.fem || n.look.hatT);
  n.lk=gWardrobe.put(n.look);
  n.id=987;
  n.yaw=PI;
  auto &v=snd.streetAudio;
  assert(!v.takes.empty());
  step(6);
  game.in.hit[K_ACT]=true;
  std::string dir=argv[1];
  FILE *audio=fopen((dir+"/live.f32").c_str(),"wb");
  assert(audio);
  int heard=0;
  for(int frame=0;frame<205;frame++){
    if(frame==38) quick=false;
    step(1);
    if(frame==38){png(dir+"/hello.png");quick=true;}
    if(frame==1) fprintf(stderr,"Speaker %d, actor %u, line %s, bank %zu, serial %u\n",n.id,
                         grid_street_actor(n.id,voiceOf(n.look,n.id)),n.say?n.say:"-",v.takes.size(),v.written.load());
    float l[735]{},rr[735]{};
    snd.render(l,rr,735);
    if(v.cursor>0) heard++;
    for (const auto &chat : snd.in.chat)
      assert(chat.key != uint32_t(n.id)+1 || chat.gain == 0);
    for(int i=0;i<735;++i){fwrite(l+i,4,1,audio);fwrite(rr+i,4,1,audio);}
  }
  fclose(audio);
  fprintf(stderr,"Frames with dialogue %d\n",heard);
  W.shut();
  _Exit(heard>12?0:1);
}
