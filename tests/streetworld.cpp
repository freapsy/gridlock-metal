// Integration check for the optional local 20k bank. No network, window or saves.
// build/streetworld <GSV1> [44.1 kHz mono float output for listening]
#define GAME_TEST
#include "../gridlock.cpp"
#include <cassert>
int main(int argc, char **argv) {
  if(argc<2) return 0;
  auto &v=snd.streetAudio;
  assert(v.openBank(argv[1]) && v.takes.size()==20000);
  FILE *out=argc>2 ? fopen(argv[2],"wb") : nullptr;
  assert(argc<=2 || out);
  static Snap snap{};
  life.me=hero.p=ears.eye={0,0,0};
  ears.right={0,0,1};
  W.cell.resize(World::GX*World::GZ);
  W.rcell.resize(World::GX*World::GZ);
  // The paramedic rejoins a sidewalk after treatment.
  life.net.cell.resize(WalkNet::CX*WalkNet::CZ);
  const int left=life.net.add({-10,0,0});
  const int right=life.net.add({10,0,0});
  life.net.join(left,right,WalkNet::SIDE,-1,1);
  life.net.index(0);
  gTime=1;
  gInside=-1;
  auto person=[](int i,int id,float z) -> Life::Npc& {
    auto &n=life.npc[i];
    n=Life::Npc{};
    n.on=true; n.id=id; n.p={1.7f,0,z};
    return n;
  };
  auto drain=[&](int i) {
    auto &n=life.npc[i];
    assert(n.say && n.sayT>0 && v.active(n.id,gTime));
    for(auto &x:snap.npc) x.id=-1;
    snap.npc[i].id=n.id; snap.npc[i].p=n.p;
    snap.t=gTime+.01f;
    Scene s{};
    s.spoken.serial=v.written.load();
    ears.people(s,snap,1.f/60,1,false,[](int){return 0;});
    assert(s.spoken.gain>0 && std::isfinite(s.spoken.pan));
    int len=512, frames=0;
    float peak=0;
    while (const float *buf=v.pull(s.spoken,len)) {
      for(int j=0;j<len;++j) peak=std::max(peak,fabsf(buf[j]));
      if (out) fwrite(buf,sizeof(float),len,out);
      frames+=len;
      len=512;
    }
    assert(frames>4000 && peak>.002f && peak<=1.f);
    fprintf(stderr,"slot %d cast %u gain %.2f duration %.2f | %s\n",i,n.chatActor,s.spoken.gain,frames/44100.f,n.say);
    if(out) { static float zero[13230]{}; fwrite(zero,sizeof(float),13230,out); }
    gTime=v.until+.5f;
    n.sayT=0;
    n.say=nullptr;
  };
  int pairs=0,flagged=0;
  bool actors[65]{},cues[140]{};
  for(size_t j=0;j<v.takes.size();++j) {
    auto &t=v.takes[j];
    if (t.cue&0x80000000u) { ++flagged; assert(!v.playIndex(1,j,2,gTime,life.npc[0].say,life.npc[0].sayT)); continue; }
    actors[t.actor]=true;
    cues[t.cue]=true;
    if(t.cue==19) {
      assert(j+1<v.takes.size() && v.takes[j+1].cue==20);
      ++pairs;
    }
  }
  for(int i=1;i<=64;++i) assert(actors[i]);
  for(int i=1;i<=139;++i) assert(cues[i]);
  fprintf(stderr,"64 voices, 139 cues, %d pairs, %d blocked\n",pairs,flagged);
  assert(pairs==1500);
  auto &a=person(0,991,-.4f);
  auto &b=person(1,992,.4f);
  a.mate=1; b.mate=0; a.chatActor=56; b.chatActor=18;
  b.look.fem=true;
  life.hushT=0;
  life.chatter();
  assert(life.exchange.phase==1);
  int first=life.exchange.first, second=life.exchange.second;
  drain(first);
  life.hushT=0;
  life.chatter();
  assert(life.exchange.phase==2 && first!=second);
  drain(second);
  auto &officer=police.a[0];
  officer.on=true; officer.id=20001; officer.role=AR_COP; officer.sees=true;
  auto &cop=person(NPC_N,officer.id,1);
  officer.p=cop.p;
  assert(police.officerCue(officer,Police::OBSERVE));
  assert(cop.voiceRole==1 && officer.say==cop.say);
  drain(NPC_N);
  auto &c=person(2,333,-1);
  c.nightOwl=true;
  assert(life.voiceCues(c,{31,25,26}));
  assert(c.chatActor>=13 && c.chatActor<=24);
  drain(2);
  assert(life.voiceCues(c,{133,135,94}));
  drain(2);
  auto &m=person(3,555,.8f);
  m.chatActor=37;
  assert(life.voiceCue(m,91));
  drain(3);
  auto &shop=person(4,227,.2f);
  shop.vendor=true;
  assert(life.voiceCues(shop,{127,123,132}));
  drain(4);
  auto &thug=person(NPC_N+1,20002,-.8f);
  thug.voiceRole=2;
  assert(life.voiceCues(thug,{49,63,55}));
  drain(NPC_N+1);
  if(out) { fclose(out); out=nullptr; }
  // Real emergency assignment, not a direct request for a line.
  for(auto &n:life.npc) n.on=false;
  auto &rosa=person(0,1001,-3.5f);
  rosa.look.fem=true;
  auto &patient=person(1,1002,0);
  patient.mode=Life::M_DOWN; patient.hp=.32f; patient.blood=.8f; patient.bleed=.03f;
  auto &bystander=person(2,1003,1.3f);
  int prompts=0;
  for(int tick=0;tick<600 && patient.bleed>0;tick++) {
    gTime+=1.f/60;
    if(tick==110) rosa.p=patient.p+vec3{0,0,-.9f};
    const auto serial=v.written.load();
    life.medicStep(1.f/60,0);
    if(v.written.load()!=serial) {
      assert(rosa.chatActor==37);
      const auto now=gTime;
      const auto length=rosa.sayT;
      const auto caption=rosa.say;
      drain(0);
      gTime=now; rosa.sayT=length; rosa.say=caption;
      ++prompts;
    }
    rosa.sayT=std::max(0.f,rosa.sayT-1.f/60);
  }
  assert(prompts>=2 && patient.bleed==0 && patient.hp==.32f);
  gTime+=12.f;
  auto &seller=person(3,1101,.25f);
  seller.mode=Life::M_STAND; seller.clerk=seller.vendor=true;
  life.counterTalk(seller,Life::Visit);
  drain(3);
  auto &driver=person(4,1102,-.25f);
  driver.chatActor=12;
  life.spokenLine(driver,L_GRATEFUL);
  drain(4);
  gTime+=8;
  life.spokenLine(driver,L_SOC_HELLO);
  drain(4);
  fprintf(stderr,"PASS spatial voices and complete dialogue exchange\n");
  _Exit(0);
}
