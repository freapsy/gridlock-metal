struct MeadowInput {
  bool key[128]{}, shift=false;
  float dx=0, dy=0;
  mesh_MeadowKeys read(float dt,const PadState &p) {
    auto stick=[](float x){ return copysignf(std::max(0.f,fabsf(x)-.15f)/.85f,x); };
    mesh_MeadowKeys k{float((key[13]||key[126])-(key[1]||key[125]))+stick(p.ly),
                      float((key[2]||key[124])-(key[0]||key[123]))+stick(p.lx),
                      dx*.0023f+dt*2.35f*stick(p.rx),-dy*.0023f+dt*1.72f*stick(p.ry),
                      key[7]||p.b[PB_B],shift||p.b[PB_L3]};
    dx=dy=0;
    return k;
  }
} meadowInput;
bool meadowEvent(id e) {
  unsigned long type=msg<unsigned long>(e,"type"),mods=msg<unsigned long>(e,"modifierFlags");
  if(type==10||type==11) {
    if(type==10 && (mods & (1UL<<20))) return false;
    int c=msg<unsigned short>(e,"keyCode");
    if(c==53 && type==10) front.sunny=false;
    if(c<128) meadowInput.key[c]=type==10;
    return true;
  }
  if(type==12) meadowInput.shift=mods & (1UL<<17);
  if(type==1 && active() && msg<id>(e,"window")==win &&
     inside(msg<CGPoint>(e,"locationInWindow"),5)) grab(true);
  if(grabbed && (type==5 || type==6 || type==7 || type==27)) {
    meadowInput.dx+=msg<double>(e,"deltaX");
    meadowInput.dy+=msg<double>(e,"deltaY");
  }
  return false;
}
// Keep the title scene paused. Feed the original Meadow renderer directly
// into the current window without changing the saved graphics preset.
bool sunnyActive=false;
GLuint soilTexture=0;
mesh_MeadowWalk walker{};
float fieldTime=0;
void sunnyFrame(float dt) {
  if(!sunnyActive) {
    sunnyActive=true;
    held.none(game.in);
    meadowInput={};
    gfxSize(1920,1080);
    soilTexture=meadowSoil();
    meadowInit(R.leaf,soilTexture,3,false,0);
    walker=bloodCall<grid_meadow_start>(0);
    fieldTime=0;
    grab(active());
    ears.away=true;
    msg<void>(win,"setTitle:",nsstr("GRIDLOCK Blood  ·  Sunny  ·  WASD  /  Shift  /  X  /  Esc"));
    dt=0;
  }
  PadState pad;
  if(active()) padRead(pad);
  else dt=0;
  if(pad.b[PB_MENU]) front.sunny=false;
  dt=std::min(dt,.05f);
  auto keys=meadowInput.read(dt,pad);
  bloodCall<grid_meadow_walk>(&walker,&keys,dt);
  fieldTime+=dt;
  glBindFramebuffer(GL_FRAMEBUFFER,0);
  meadowDraw(walker,fieldTime);
  if(testRide.worlds) {
    if(++testRide.worldFrame==115) {
      testRide.w=1920;
      testRide.h=1080;
      testRide.shot("sunny.ppm");
      front.sunny=false;
    }
  }
  flip();
}
void sunnyEnd(){
  meadowRelease();
  glDeleteTextures(1,&soilTexture);
  soilTexture=0;
  sunnyActive=false;
  meadowInput={};
  held.none(game.in);
  game.in=Input();
  front.press=false;
  grab(false);
  fresh=true;
  msg<void>(win,"setTitle:",nsstr("GRIDLOCK Blood"));
}
