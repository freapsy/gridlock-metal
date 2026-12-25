#define LOOK_LIBRARY
#include "look.cpp"
#include <cassert>
int main(){  // through Metal, like the game itself
 boot(true);
 auto frame=[&](){game.frame(1.f/60,fb,w,h,front.sceneScale(w)*R.scale);done();};
 game.in.hit[K_OK]=true;
 for(int j=0;j<48;j++)frame();
 assert(game.mode==Game::PLAY);
 assert(snd.up[SX_IMPACT] && snd.bank[SX_IMPACT].size()==3);
 for(auto &v:snd.bank[SX_IMPACT]){assert(!v.empty());float peak=0;for(auto val:v){assert(std::isfinite(val));peak=std::max(peak,fabsf(val));}fprintf(stderr,"audio %.3f\n",peak);}
 // The rifle: louder below 120 Hz and longer than the pistol, and nothing clips or breaks.
 auto low=[](const Wave &v){float y=0,e=0;for(float x:v){y+=(x-y)*.017f;e+=y*y;}return e;};
 auto tail=[](const Wave &v){float e=0;for(size_t k=22050;k<v.size();k++)e+=v[k]*v[k];return e;};
 for(int k:{SX_RIFLE,SX_KILL,SX_SHOT}){assert(snd.up[k]);const Wave &v=snd.bank[k][0];float peak=0;for(float x:v){assert(std::isfinite(x));peak=std::max(peak,fabsf(x));}fprintf(stderr,"sound %d: %.2f s peak %.2f low %.1f tail %.2f\n",k,v.size()/44100.f,peak,low(v),tail(v));assert(peak<=1.01f&&peak>.1f);}
 assert(low(snd.bank[SX_RIFLE][0])>1.5f*low(snd.bank[SX_SHOT][0])&&tail(snd.bank[SX_RIFLE][0])>3*tail(snd.bank[SX_SHOT][0]));
 int id=-1;float minD=35.f;
 for(int i=0;i<NPC_N;i++){auto &a=life.npc[i];float l=len(a.p-hero.p); if(a.on&&!a.puppet&&a.mode==Life::M_WALK&&a.rag<0&&a.hp==1&&l<minD){minD=l;id=i;}}
 if(id<0)return 5;
 auto &a=life.npc[id];
 a.p=hero.p+yawDir(mcam.yaw)*6;  // in view, or he is not drawn
 vec3 dir={1,0,0};
 a.yaw=0;
 frame();  // shown once where he now stands, so the rounds meet the pose that was drawn and not the rough cylinder
 const auto saved=a;
 assert(player.lastPose);
 const Skel stood=personSkel(player.lastPose->npc[id],a.look,*player.lastPose);  // aimed at the limb itself, wherever he has put it
 // Whether a limb wound throws him down is chance: every round must meet that limb and leave him alive, and some must leave him standing.
 auto limb=[&](vec3 at,vec3 way,bool bone,auto right){
  int up=0;
  for(int n=0;n<16;n++){
   a=saved;
   player.bullet(at-way*.57f,way,1,.35f,DR_PLAYER,-1);
   if(!right()||a.hp<=.4f||a.hp>=1)fprintf(stderr,"limb %d: rag %d limp %.0f/%d guard %.0f/%d health %.2f\n",n,a.rag,a.limp,a.legSide,a.guarding,a.armSide,a.hp);
   assert(right()&&a.hp>.4f&&a.hp<1);
   if(a.rag>=0)life.rag[a.rag].on=false; else up++;
  }
  fprintf(stderr,"limb: %d of 16 stay up\n",up);
  assert(bone?up<4:up>0);  // nobody stands on a broken shin
 };
 const vec3 shin=lerp(stood.j[J_KNL],stood.j[J_ANL],.3f);
 limb(shin,dir,true,[&]{return a.limp>20&&a.legSide==-1;});
 limb(shin+vec3{0,0,-.045f},dir,false,[&]{return a.limp>20&&a.legSide==-1;});
 limb(stood.j[J_ELR]+vec3{0,0,.02f},dir,false,[&]{return a.guarding>0&&a.armSide==1;});  // from behind: from the side the round goes on into the body, and that counts
 a=saved;
 const long before=snd.notes;
 for(int k=0;k<6&&a.rag<0;k++)a=saved,player.bullet(a.p+vec3{-.57f,1.27f*a.look.scale,.07f},dir,1,.35f,DR_PLAYER,-1);  // some keep their feet at first
 fprintf(stderr,"first hit health %.2f rag %d\n",a.hp,a.rag);
 if(a.rag<0||a.hp>=.85f||a.hp<=0||a.bleed<MORTAL)return 6;
 auto &g=life.rag[a.rag];
 assert(g.shot&&g.recoverAt(a.hp)>4);
 auto probe=g; probe.t=probe.down()+2.2f;
 float alive=0,dying=0;  // they breathe at different rates: how far each gets in two seconds, not one moment
 for(int i=0;i<120;i++,probe.t+=1/60.f) {
  const float y=probe.raw().j[J_HEAD].y;
  alive=std::max(alive,probe.skel(a.look,a.hp).j[J_HEAD].y-y),dying=std::max(dying,probe.skel(a.look,0).j[J_HEAD].y-y);
 }
 assert(alive>dying&&dying>0);
 for(int i=0;i<11;i++)frame();
 if(g.rayHit(g.p[J_CHEST]-dir,dir,2)>=1.f)return 7;
 player.bullet(g.p[J_CHEST]-dir*.52f,dir,1,.35f,DR_PLAYER,-1);
 fprintf(stderr,"second hit health %.2f shot %d\n",a.hp,g.shot);
 assert(a.hp>0&&a.blood>.9f&&g.shot);  // awake, and bleeding to death
 a.blood=.004f; for(int i=0;i<90&&a.hp>0;i++)frame();
 assert(a.hp<=0); frame();  // he bleeds to death, and then the kill is marked
 {int k=0;for(long i=before;i<snd.notes;i++)k+=snd.note[i%Audio::NOTES].sfx==SX_KILL;assert(k>=1);}
 int peak=0,stains=0,visible=0; auto stamp=[](){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();};
 double t=stamp();
 for(int j=0;j<300;j++){
   frame();
   int count=0;for(auto &p:fx.ps)if(p.kind==Fx::BLOOD)count++;peak=std::max(peak,count);
   for(auto &p:R.parts)if(p.k==Fx::STAIN)visible++;
 }
 double elapsed=stamp()-t;
 for(long i=0;i<fx.marked;i++)if(fx.marks[i%Fx::MARKS].kind==5)stains++;
 fprintf(stderr,"peak %d marks %d rendered vertices %d landed %d pool %d fps %.1f width %d\n",peak,stains,visible,g.landed,g.stained,300/elapsed,R.W);
 assert(peak>0&&stains>0&&g.stained&&g.landed);
 for(auto &p:fx.ps)assert(p.kind!=Fx::BLOOD);
 {int h=0;for(auto &q:gBodies.hole)h+=q.who==a.id;fprintf(stderr,"holes %d\n",h);assert(h>=2&&gBodies.shots.empty());}
 View view;view.eye=g.p[J_CHEST]+vec3{-1,2,-2};view.at=g.p[J_CHEST];
 auto check=[&](){fx.emitQuads(view);for(auto &p:R.parts)if(p.k==Fx::STAIN)return true;return false;};
 assert(check());front.option(7,1);assert(!check());front.option(7,1);assert(check());gTime+=85;assert(!check());assert(saves.writes==0);
 fprintf(stderr,"effects and expiry ok\n");_Exit(0);
}
