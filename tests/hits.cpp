#define GAME_TEST
#include "../gridlock.cpp"
#include <cassert>
int main(){
 CGLPixelFormatAttribute attr[]={kCGLPFAOpenGLProfile,(CGLPixelFormatAttribute)0x4100,kCGLPFAAccelerated,(CGLPixelFormatAttribute)0};
 CGLPixelFormatObj fmt; GLint n; CGLContextObj ctx;
 if(CGLChoosePixelFormat(attr,&fmt,&n)||!fmt||CGLCreateContext(fmt,nullptr,&ctx)||CGLSetCurrentContext(ctx))return 2;
 fprintf(stderr,"GPU %s\n",glGetString(GL_RENDERER));
 GLuint fb,rb; int w=1920,h=1080;
 glGenFramebuffers(1,&fb); glBindFramebuffer(GL_FRAMEBUFFER,fb);
 glGenRenderbuffers(1,&rb);glBindRenderbuffer(GL_RENDERBUFFER,rb);glRenderbufferStorage(GL_RENDERBUFFER,GL_RGBA8,w,h);
 glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_RENDERBUFFER,rb);
 if(glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE)return 3;
 saves.open("");saves.off=true;
 game.init(); game.warm(fb,w,h,front.sceneScale(w));game.in=Input();
 auto frame=[&](){game.frame(1.f/60,fb,w,h,front.sceneScale(w)*R.scale);};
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
 const auto saved=a;
 player.bullet(a.p+vec3{-.57f,.44f,-.09f},dir,1,.35f,DR_PLAYER,-1);
 assert(a.rag<0&&a.limp>20&&a.legSide==-1&&a.hp>.65f&&a.hp<1);
 a=saved;
 player.bullet(a.p+vec3{-.57f,1.21f,.22f},dir,1,.35f,DR_PLAYER,-1);
 assert(a.rag<0&&a.guarding>0&&a.armSide==1&&a.hp>.72f&&a.hp<1);
 a=saved;
 player.bullet(a.p+vec3{-.57f,1.3f,0},dir,1,.35f,DR_PLAYER,-1);
 fprintf(stderr,"first hit health %.2f rag %d\n",a.hp,a.rag);
 if(a.rag<0||a.hp>=.5f||a.hp<=0)return 6;
 auto &g=life.rag[a.rag];
 assert(g.shot&&g.recoverAt(a.hp)>5);
 auto probe=g; probe.t=probe.down()+2.2f;
 float alive=0,dying=0;  // they breathe at different rates: how far each gets in two seconds, not one moment
 for(int i=0;i<120;i++,probe.t+=1/60.f) {
  const float y=probe.raw().j[J_HEAD].y;
  alive=std::max(alive,probe.skel(a.look,a.hp).j[J_HEAD].y-y),dying=std::max(dying,probe.skel(a.look,0).j[J_HEAD].y-y);
 }
 assert(alive>dying&&dying>0);
 for(int i=0;i<11;i++)frame();
 if(g.rayHit(g.p[J_CHEST]-dir,dir,2)>=1.f)return 7;
 const long before=snd.notes;
 player.bullet(g.p[J_CHEST]-dir*.52f,dir,1,.35f,DR_PLAYER,-1);
 fprintf(stderr,"second hit health %.2f shot %d\n",a.hp,g.shot);
 assert(a.hp<=0&&g.shot);
 {int k=0;for(long i=before;i<snd.notes;i++)k+=snd.note[i%Audio::NOTES].sfx==SX_KILL;assert(k==1);}
 int peak=0,stains=0,visible=0; auto stamp=[](){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();};
 glFinish();double t=stamp();
 for(int j=0;j<300;j++){
   frame();glFinish();
   int count=0;for(auto &p:fx.ps)if(p.kind==Fx::BLOOD)count++;peak=std::max(peak,count);
   for(auto &p:R.parts)if(p.k==Fx::STAIN)visible++;
 }
 double elapsed=stamp()-t;
 for(long i=0;i<fx.marked;i++)if(fx.marks[i%Fx::MARKS].kind==5)stains++;
 fprintf(stderr,"peak %d marks %d rendered vertices %d landed %d pool %d fps %.1f width %d error %x\n",peak,stains,visible,g.landed,g.stained,300/elapsed,R.W,glGetError());
 assert(peak>0&&stains>0&&g.stained&&g.landed);
 for(auto &p:fx.ps)assert(p.kind!=Fx::BLOOD);
 {int h=0;for(auto &q:gBodies.hole)h+=q.who==a.id;fprintf(stderr,"holes %d\n",h);assert(h>=2&&gBodies.shots.empty());}
 View view;view.eye=g.p[J_CHEST]+vec3{-1,2,-2};view.at=g.p[J_CHEST];
 auto check=[&](){fx.emitQuads(view);for(auto &p:R.parts)if(p.k==Fx::STAIN)return true;return false;};
 assert(check());front.option(7,1);assert(!check());front.option(7,1);assert(check());gTime+=85;assert(!check());assert(saves.writes==0);
 fprintf(stderr,"effects and expiry ok\n");_Exit(0);
}
