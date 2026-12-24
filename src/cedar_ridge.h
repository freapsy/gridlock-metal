// Included in Kit. All coordinates here are local to the front door.
// Open porches lead to a sitting room and a back bedroom in the same world.
void ridgeHouse(int id,bool fine){
  const vec3 o{Ridge::homes[id],Ridge::top,Ridge::front};
  MB m=mb(); m.X=mAt(o,0);
  RoomRec rec;
  if(fine) m.rec=&rec;
  const unsigned paint[]={0x964938,0x597474,0xd6b76b}, sofa[]={0x416258,0x985e3a,0x345268};
  Finish trim=S(0xe4ddc9,M_WOOD,.76f), siding=S(paint[id],M_WOOD,.87f),
    pine=S(0x865434,M_WOOD,.61f),dark=S(0x4c3021,M_WOOD,.79f),iron=S(0x333333,M_METAL,.52f),
    cream=S(0xe5d6b7,M_PLAIN,.82f),fabric=S(sofa[id],M_CLOTH,.89f), linen=S(0xf1dfbd,M_CLOTH,.85f);
  auto box=[&](vec3 a,vec3 b,Finish f,bool hard=false){
    m.st=f; m.bbox(a,b);
    if(fine && hard) solidBox(o+a,o+b,SF_WOOD);
  };
  float H=3.24f;
  box({-5.6f,-.2f,-8.6f},{5.6f,.14f,2.1f},pine,true);
  box({-5.65f,H,-8.65f},{5.65f,H+.16f,0},trim,true);
  for(float s:{-1.f,1.f}){
    float a=s*5.5f;
    // Leave two separate windows in each end wall.
    box({a-.1f,.14f,-8.6f},{a+.1f,H,0},siding,true);
    float x=3.3f*s;
    for(float z:{-8.5f,-.1f}){
      box({x-1.1f,.14f,z-.1f},{x+1.1f,1.04f,z+.1f},siding,true);
      box({x-1.1f,2.51f,z-.1f},{x+1.1f,H,z+.1f},siding,true);
      for(float b:{-1.f,1.f}) {
        float mid=x+1.65f*b;
        box({mid-.55f,.14f,z-.1f},{mid+.55f,H,z+.1f},siding,true);
        mid=x+1.08f*b;
        box({mid-.056f,.97f,z-.15f},{mid+.056f,2.59f,z+.15f},trim);
      }
      box({x-1.2f,1.00f,z-.21f},{x+1.2f,1.09f,z+.21f},trim);
      box({x-1.17f,2.49f,z-.14f},{x+1.17f,2.62f,z+.14f},trim);
      box({x-.031f,1.07f,z-.06f},{x+.031f,2.51f,z+.06f},trim);
      box({x-1.1f,1.88f,z-.05f},{x+1.1f,1.94f,z+.05f},trim);
      if(fine) for(float b:{-1.f,1.f}){
        float u=x+b*1.41f;
        box({u-.23f,1.03f,z+.103f},{u+.23f,2.54f,z+.17f},dark);
        for(int i=0;i<11;i++) box({u-.2f,1.09f+i*.13f,z+.17f},{u+.2f,1.16f+i*.13f,z+.19f},pine);
      }
    }
    for(float u:{s*2.15f,s*5.33f}) box({u-.093f,.14f,1.8f},{u+.093f,2.84f,1.99f},trim,true);
    box({a-.1f,.14f,0},{a+.1f,H,.07f},trim);
    box({s*.83f-.08f,.14f,-.23f},{s*.83f+.08f,2.63f,.09f},trim);
    // Roof ridge runs along X. End gables close the attic.
    m.st=dark;
    m.quad({a,H,-8.6f},{a,H,0},{a,H+2,-4.3f},{a,H+2,-4.3f});
    m.quad({a,H,0},{a,H,-8.6f},{a,H+2,-4.3f},{a,H+2,-4.3f});
    float z=-4.3f+4.96f*s;
    m.st=S(id==1?0x464142:0x363e41,M_ROOF,.81f);
    m.quad({-6*s,H+2,-4.3f},{-6*s,H-.18f,z},{6*s,H-.18f,z},{6*s,H+2,-4.3f});
    box({-6,H-.28f,z-.045f},{6,H-.13f,z+.045f},trim);
    for(float u:{-5.95f,5.95f}){
      m.st=trim; m.cyl({u,H+2,-4.3f},{u,H-.2f,z},.106f,.106f,6);
    }
  }
  box({-1.1f,.14f,-8.6f},{1.1f,H,-8.4f},siding,true);
  box({-1.1f,2.57f,-.2f},{1.1f,H,0},siding,true);
  box({-1.1f,.14f,-.2f},{-.8f,2.57f,0},siding,true);
  box({.8f,.14f,-.2f},{1.1f,2.57f,0},siding,true);
  box({-.95f,2.53f,-.23f},{.95f,2.68f,.05f},trim);
  box({-5.84f,2.8f,-.02f},{5.84f,2.96f,2.29f},dark,true);
  box({-5.84f,2.79f,2.25f},{5.84f,2.97f,2.33f},trim);
  box({3.84f,3.3f,-5.7f},{4.66f,5.74f,-4.92f},S(0x864939,M_BRICK,.9f));
  box({3.73f,5.74f,-5.79f},{4.77f,5.88f,-4.82f},iron);
  if(!fine) return;
  box({1.13f,1.95f,0},{1.73f,2.34f,.05f},dark); decal(m,{1.15f,1.97f,.056f},{.56f,0,0},{0,.35f,0},tOpen,.10f);
  for(float x=-5.4f;x<5.4f;x+=.31f) box({x,.14f,-8.4f},{x+.009f,.143f,2.08f},dark);
  for(float s:{-1.f,1.f}){
    float a=s<0?-5.4f:.88f, b=s<0?-.88f:5.4f;
    box({a,.14f,-4.63f},{b,H,-4.47f},cream,true);
    box({a,.14f,-4.46f},{b,.31f,-4.42f},trim);
    for(float y=.3f;y<H;y+=.18f){
      if(y<1 || y>2.62f) box({a,y,0},{b,y+.018f,.019f},siding);
      else box({s*1.55f-.46f,y,0},{s*1.55f+.46f,y+.018f,.019f},siding);
    }
  }
  box({-.88f,2.5f,-4.63f},{.88f,H,-4.47f},cream,true);
  box({-.86f,.16f,-1.7f},{-.76f,2.54f,-.21f},dark,true);
  m.st=S(0xd0a047,M_METAL,.31f); m.ball({-.73f,1.21f,-1.55f},{.06f,.06f,.06f},9,6);
  // Distinct upholstery, seat cushions, throw pillows and a low table.
  box({-4.9f,.14f,-4.23f},{-1.32f,.58f,-3.15f},fabric,true);
  box({-4.9f,.56f,-4.23f},{-1.32f,1.14f,-3.97f},fabric,true);
  for(float a:{-4.79f,-1.52f}) box({a-.12f,.53f,-4.18f},{a+.12f,.9f,-3.13f},fabric,true);
  for(int j=0;j<3;j++){
    float a=-4.64f+j*.97f;
    box({a,.57f,-3.98f},{a+.952f,.72f,-3.15f},fabric);
    box({a,.73f,-3.98f},{a+.95f,1.18f,-3.76f},fabric);
  }
  m.st=linen; m.ball({-4.11f,.91f,-3.57f},{.33f,.31f,.16f},10,7);
  box({-4.95f,.149f,-3.6f},{-1.21f,.164f,-.78f},S(0x934333,M_CLOTH,.98f));
  for(float z:{-2.53f,-1.76f}) for(float x:{-4.f,-2.14f}) box({x,.16f,z},{x+.09f,.62f,z+.09f},dark);
  box({-4.17f,.6f,-2.64f},{-1.88f,.69f,-1.56f},pine,true);
  box({-3.85f,.69f,-2.34f},{-3.4f,.74f,-2.06f},linen);
  m.st=cream; m.cyl({-2.56f,.69f,-2},{-2.56f,.84f,-2},.072f,.079f,10);
  // Kitchen wall and enamel range.
  box({1.09f,.14f,-4.44f},{5.34f,1.02f,-3.66f},trim,true);
  box({1.03f,1.02f,-4.44f},{5.39f,1.12f,-3.61f},dark,true);
  for(float x=1.18f;x<5.1f;x+=.69f){
    box({x,.23f,-3.66f},{x+.64f,.96f,-3.61f},pine);
    box({x+.41f,.84f,-3.61f},{x+.6f,.88f,-3.54f},iron);
    box({x,1.84f,-4.45f},{x+.66f,2.65f,-4.03f},trim,true);
    box({x+.11f,1.91f,-4.03f},{x+.17f,2.13f,-3.99f},iron);
  }
  box({2.25f,1.12f,-4.37f},{3.29f,1.145f,-3.66f},iron);
  for(float x:{2.51f,3.02f}) for(float z:{-3.83f,-4.19f}){m.st=dark;m.cyl({x,1.145f,z},{x,1.16f,z},.135f,.135f,12);}
  box({4.38f,.14f,-3.45f},{5.35f,2.24f,-2.5f},cream,true);
  box({4.32f,1.33f,-3.45f},{4.38f,1.38f,-2.5f},iron);
  // Kitchen tiles, sink, jars and iron tap.
  for(int j=0;j<4;j++)for(int k=0;k<23;k++){
    vec3 a{1.1f+.18f*k,1.12f+.18f*j,-4.455f};
    box(a,a+vec3{.174f,.174f,.024f},S(k%3?0x81958a:0x9caea3,M_PLAIN,.29f));
  }
  box({3.57f,1.12f,-4.29f},{4.24f,1.14f,-3.78f},S(0x929896,M_METAL,.26f));
  box({3.6f,1.14f,-4.26f},{4.21f,1.145f,-3.81f},iron);
  m.st=S(0xaaa9a1,M_METAL,.21f);
  m.tube({{3.88f,1.12f,-4.33f},{3.88f,1.44f,-4.33f},{3.88f,1.48f,-4.25f},{3.88f,1.48f,-4.08f},{3.88f,1.42f,-4.08f}},.021f,9);
  for(int i=0;i<4;i++){
    vec3 a{1.27f+i*.21f,1.12f,-4.24f},b=a+vec3{0,.29f-i*.031f,0};
    m.st=i%2?linen:fabric; m.cyl(a,b,.083f,.076f,10);
    m.st=pine;m.cyl(b,b+vec3{0,.025f,0},.081f,.081f,10);
  }
  // Porch bench, planters and a framed landscape.
  box({-4.9f,.51f,.28f},{-2.95f,.61f,.93f},pine,true);
  for(float x:{-4.77f,-3.11f}){
    box({x,.14f,.39f},{x+.08f,1.21f,.48f},dark);
    box({x,.14f,.75f},{x+.08f,.51f,.84f},dark);
  }
  for(int i=0;i<3;i++) box({-4.9f,.69f+i*.18f,.34f},{-2.95f,.84f+i*.18f,.46f},pine);
  Rng plants(1023+id);
  for(float x:{-4.93f,-1.7f,1.7f,4.93f}){
    m.st=S(0x995937,M_PLAIN,.78f);
    m.cyl({x,.14f,1.49f},{x,.56f,1.49f},.155f,.24f,11);
    foliage(m,{x,.76f,1.49f},{.32f,.33f,.32f},60,plants,.105f,.06f);
  }
  box({-4.25f,1.62f,-4.465f},{-1.91f,2.77f,-4.39f},dark);
  box({-4.16f,1.71f,-4.39f},{-2.f,2.68f,-4.381f},linen);
  box({-4.04f,1.78f,-4.38f},{-2.12f,2.61f,-4.37f},S(0x6a949f,M_PLAIN,.91f));
  m.st=S(0xffc470,M_PLAIN,.8f); m.cyl({-2.58f,2.34f,-4.37f},{-2.58f,2.34f,-4.36f},.16f,.16f,18);
  for(int i=0;i<20;i++){
    float x=-4.04f+.096f*i, y=2.16f+.15f*sinf(i*.5f);
    box({x,1.78f,-4.37f},{x+.096f,y,-4.35f},S(0x395349,M_PLAIN,.84f));
  }
  // Back room, bed, bookcase, pictures and pools of warm light.
  box({-4.53f,.14f,-8.19f},{-2.22f,.5f,-5.54f},pine,true);
  box({-4.53f,.5f,-8.19f},{-2.22f,.78f,-5.54f},linen,true);
  box({-4.57f,.72f,-7.41f},{-2.18f,.81f,-5.49f},fabric);
  for(float x:{-3.95f,-2.86f}){ m.st=linen;m.ball({x,.85f,-7.82f},{.49f,.13f,.29f},10,6); }
  box({1.5f,.14f,-5.04f},{4.83f,2.41f,-4.64f},dark,true);
  Rng r(481+id);
  for(int i=0;i<5;i++) for(float x=1.6f;x<4.64f;x+=.131f)
    box({x,.24f+i*.425f,-5.115f},{x+.117f,r.r(.46f,.64f)+i*.425f,-5.f},S(rgb(paint[r.i(3)])*r.r(.6f,1.5f),M_PLAIN,.78f));
  for(float z:{-6.46f,-2.19f,1.08f}){
    float roof=z>0?2.8f:H;
    m.st=iron; m.cyl({0,roof, z},{0,roof-.31f,z},.013f,.013f,6);
    m.st=S(0xffcc88,M_GLOW,.55f,.65f);
    m.cyl({0,roof-.3f,z},{0,roof-.45f,z},.104f,.22f,12);
    if(z<0) rec.glows.push_back({o+vec3{0,roof-.45f,z},{.16f,.05f,.16f},rgb(0xffcc88),2.4f});
    emit.push_back({6,o+vec3{0,roof-.53f,z}});
  }
  const vec3 lo=o+vec3{-5.4f,.1f,-8.42f},hi=o+vec3{5.4f,H,-.1f};
  rooms.add(lo,hi,lo+vec3{-1,.8f,-1},hi+vec3{1,0,1},std::move(rec));
}
// A bush: a dense core seen from anywhere; near by, twigs around it.
void thicket(MB &m,Rng &u,vec3 c,vec3 e,int n,bool fine){
  const vec3 col=lerp(rgb(0x43522a),rgb(0x80632f),u.f()*u.f())*u.r(.8f,1.15f);
  m.crown(c,e*.85f,col,u.r(0,TAU));
  for(int k=0;fine && k<n;k++){
    vec3 o=u.dir(); o.y=fabsf(o.y)*.9f-.15f;
    const vec3 a=c+o*e*u.r(.55f,.95f), nn=norm(o+u.dir()*.6f), r0=norm(cross(nn,u.dir()))*u.r(.30f,.46f), r1=cross(nn,r0);
    m.st=S(col*u.r(.75f,1.2f),M_LEAF,.85f);
    m.quadUV(a-r0-r1,a+r0-r1,a+r0+r1,a-r0+r1,{0,0,1,1});
  }
}
void fern(MB &m,Rng &fr,vec3 base){
  const int fronds=5 + fr.i(3);
  const float sc=fr.r(.58f,1.08f);
  m.st=S(lerp(rgb(0x2d4e23),rgb(0x4f6d2c),fr.r(0,1)),M_LEAF,.88f);
  for(int fi=0;fi<fronds;fi++){
    const float ang=TAU*(fi+fr.r(-.22f,.22f))/fronds, ca=cosf(ang), sa=sinf(ang);
    const vec3 dir{ca,0,sa}, side{-sa,0,ca};
    const float L=.68f*sc*fr.r(.82f,1.18f), arch=.34f*sc*fr.r(.85f,1.2f);
    vec3 p0=base, p1=base+dir*(L*.48f)+vec3{0,arch,0}, p2=base+dir*L+vec3{0,arch*.42f,0};
    const float w=.15f*sc;  // the picture of a twig gives the outline
    m.quadUV(p0-side*w,p0+side*w,p1+side*w,p1-side*w,{0,0,1,.5f});
    m.quadUV(p1-side*w,p1+side*w,p2+side*w,p2-side*w,{0,.5f,1,1});
  }
}
void cedarRidge(const Rect &t,bool fine){
  using namespace Ridge;
  if(t.z0>=gate || t.x0>=-1386) return;
  float end=std::min(t.z1,gate),east=std::min(t.x1,-1386.f);
  MB m=mb();
  auto tint=[](vec3 p,vec3 n){
    float u=landNoise(.032f*p.x,.039f*p.z),v=landNoise(.125f*p.x,.083f*p.z);
    return S(lerp(rgb(0x546338),rgb(0xaba14f),u)*(.78f+.36f*v),M_GRASS,.94f);
  };
  ground_mesh(t.x0,east,t.z0,end,(int)ceilf((east-t.x0)/2.5f),(int)ceilf((end-t.z0)/2.5f),height,tint);
  auto at=[](vec2 p,float h=0){return vec3{p.x,height(p.x,p.y)+h,p.y};};
  auto strip=[&](vec2 a,vec2 b,vec2 na,vec2 nb,float left,float right,float lift,Finish f){
    m.st=f;
    m.quad(at(a+na*left,lift),at(a+na*right,lift),at(b+nb*right,lift),at(b+nb*left,lift));
  };
  auto normal=[](int i,float x,float z){
    if(i==3) return vec2{0,1};
    float d=gate-z;
    if(d>170 && i!=1) return norm(vec2{x-(i==2?-1674:-1486),170-d})*(i==2?-1.f:1.f);
    return norm(vec2{1,(pathX(i,d+.1f)-pathX(i,d-.1f))*5});
  };
  routes([&](int i,int j,vec2 a,vec2 b){
    if(!t.has((a.x+b.x)*.5f,(a.y+b.y)*.5f)) return;
    vec2 l=normal(i,a.x,a.y),r=normal(i,b.x,b.y);
    bool loose=i==1;
    float w=loose?3.29f:4.5f;
    if(loose && a.y<gate-crest+4.4f) return;
    // Divide the width so the cross slope follows the same hill as the wheels.
    for(int k=-2;k<2;k++)
      strip(a,b,l,r,k*w*.5f,(k+1)*w*.5f,.037f,loose?S(0xa58a64,M_ROOF,.94f):S(0x4c4a49,M_ASPHALT,.86f));
    for(float s:{-1.f,1.f}){
      if(!loose && (i!=3 || (s>0?fabsf(a.x+1560)>4:fabsf(a.x+1664)>3 && fabsf(a.x+1570)>3 && fabsf(a.x+1496)>3))){
        strip(a,b,l,r,s*w-.62f,s*w+.62f,.026f,S(0x998466,M_ROOF,.94f));
        strip(a,b,l,r,s*4.12f-.062f,s*4.12f+.062f,.052f,S(0xd0cbb6,M_PLAIN,.82f));
      }
      if(loose) strip(a,b,l,r,s*1.04f-.23f,s*1.04f+.23f,.049f,S(0x81694d,M_ROOF,.93f));
      else strip(a,b,l,r,s*.105f-.046f,s*.105f+.046f,.054f,S(0xe4ac42,M_PLAIN,.8f));
      if(fine && i!=3 && !loose && j%13==6){
        vec3 p=at(a+l*(s*5.88f));
        m.st=S(0xe8e4d7,M_PLAIN,.8f); m.box(p+vec3{0,.4f,0},{.056f,.48f,.056f});
        m.st=S(0xc84a18,M_GLOW,.62f,.055f); m.box(p+vec3{0,.75f,0},{.058f,.067f,.058f});
      }
    }
  });
  for(int id=0;id<3;id++){
    float x=Ridge::homes[id];
    if(!t.has(x,front))continue;
    ridgeHouse(id,fine);
    m.st=S(0x988262,M_ROOF,.96f); m.bbox({x-2,top-.12f,front+2.1f},{x+2,top+.018f,front+25.62f});
    // Split-rail fence, with an open drive and an enamel mailbox.
    for(float s:{-1.f,1.f}){
      vec3 a{x+s*3.1f,top,front+21};
      m.st=S(0x816044,M_WOOD,.88f);
      for(int k=0;k<=9;k++) m.box(a+vec3{s*k*2.7f,.63f,0},{.077f,.69f,.078f});
      for(float y:{.49f,.95f}) m.box(a+vec3{s*12.15f,y,0},{12.21f,.066f,.047f});
      if(fine) solidBox(a+vec3{s*12.15f-12.15f,0,-.076f},a+vec3{s*12.15f+12.15f,1.08f,.076f},SF_WOOD,true);
    }
    m.st=S(0x353639,M_METAL,.64f);m.box({x-3.1f,top+1.35f,front+21},{.18f,.15f,.31f});
    m.st=S(0xbb311e,M_METAL,.52f);m.box({x-2.9f,top+1.52f,front+21},{.015f,.18f,.048f});
  }
  if(fine){
    poleLine(t,{-1701,top,gate-crest+7},{-1462,top,gate-crest+7},-PI/2,104,{-1560});
    // Grasses and scree have no collision. Keep the two shoulders clear.
    for(int j=0;j<30;j++)for(int i=0;i<42;i++){
      Rng r((int)(t.x0*31+t.z0*77)+i*7423+j*97);
      float x=t.x0+i*4.2f+r.r(0,4),z=t.z0+j*4.55f+r.r(0,4),d=gate-z;
      if(x>=east || z>=end || d<2 || paved(x,d)<5.35f || gravel(x,d)<4.1f) continue;
      if(d>253 && d<278 && x>-1700 && x<-1450)continue;
      float c=landNoise(.1f*x,.1f*z);
      if(c<.32f) continue;
      if(c>.73f && r.chance(.4f)){
        float v=r.r(.28f,.91f);
        m.st=S(rgb(0x81796a)*r.r(.6f,1.35f),M_ROCK,.92f);
        m.ball({x,height(x,z)-.07f,z},{v,v*.59f,v*.91f},6,4);
      }
      for(int k=0;k<4;k++){
        vec2 p{x+r.r(-.6f,.6f),z+r.r(-.6f,.6f)};
        vec3 a=at(p,-.04f);
        float h=r.r(.17f,.52f),b=r.r(.018f,.06f);
        m.st=S(lerp(rgb(0x687330),rgb(0xd0a75c),r.r(0,1)),M_GRASS,.93f);
        vec3 u{b,0,b*.5f}, tip=a+vec3{h*.26f,h,-h*.23f};
        m.quad(a-u,a+u,tip+u*.06f,tip-u*.06f);
        m.quad(a+u,a-u,tip-u*.06f,tip+u*.06f);
      }
      // Komorebi-inspired arched woodland ferns (MIT, plants/fern.js) along shaded forest slopes & gravel verges.
      if(c>.48f && r.chance(.42f)){
        Rng fr(9917 + i*313 + j*617 + (int)(t.x0*13 + t.z0*29));
        const vec3 base=at({x,z},-.02f);
        fern(m,fr,base);
      }
      // Komorebi-inspired Susuki pampas grass plumes (MIT, plants/susuki.js) nodding together on sunny hillsides.
      if(c>.38f && c<.68f && r.chance(.22f)){
        Rng sr(14207 + i*521 + j*883 + (int)(t.x0*17 + t.z0*31));
        const vec3 base=at({x,z},-.02f), nod{.82f,0,.57f};
        const int stalks=3 + sr.i(3);
        const Finish stem=S(rgb(0x9a894f)*sr.r(.82f,1.15f),M_GRASS,.92f);
        const Finish plume=S(lerp(rgb(0xa8905e),rgb(0xc4ae82),sr.r(0,1)),M_GRASS,.84f);
        for(int si=0;si<stalks;si++){
          const float a=TAU*si/stalks + sr.r(-.35f,.35f), h=sr.r(.95f,1.42f);
          const vec3 foot=base+vec3{cosf(a),0,sinf(a)}*sr.r(.03f,.11f);
          const vec3 tip=foot+vec3{cosf(a)*.14f,h,sinf(a)*.14f}+nod*(h*.18f);
          const vec3 sd{-sinf(a),0,cosf(a)};
          m.st=stem;
          m.quad(foot-sd*.012f,foot+sd*.012f,tip+sd*.005f,tip-sd*.005f);
          m.quad(foot+sd*.012f,foot-sd*.012f,tip-sd*.005f,tip+sd*.005f);
          const vec3 pt=tip+nod*.28f+vec3{0,.14f,0};
          m.st=plume;
          for(int crossPass=0;crossPass<2;crossPass++){
            const vec3 pw=(crossPass==0?sd:norm(vec3{-nod.z,0,nod.x}))*.048f;
            const vec3 mid=lerp(tip,pt,.4f), wide=pw*.62f;
            m.quad(tip-pw*.12f,tip+pw*.12f,mid+wide,mid-wide);
            m.quad(tip+pw*.12f,tip-pw*.12f,mid-wide,mid+wide);
            m.quad(mid-wide,mid+wide,pt+pw*.05f,pt-pw*.05f);
            m.quad(mid+wide,mid-wide,pt-pw*.05f,pt+pw*.05f);
          }
        }
      }
    }
  }
  // Patchy tree lines give way to a meadow and golden hay bales along the dirt cut.
  for(int j=0;j<56;j++)for(int i=0;i<70;i++){
    Rng q(741+i*8521+j*734);
    float x=-1960+i*8.3f+q.r(0,8),z=-1500+j*8.2f+q.r(0,8),d=gate-z;
    if(!t.has(x,z)||x>-1393||d<4 || paved(x,d)<8.6f || gravel(x,d)<6) continue;
    if(d>238 && d<282 && x>-1704 && x<-1454)continue;
    float y=height(x,z), f=landNoise(x*.023f,z*.024f);
    Rng u(90173+i*617+j*3571);      // brush draws its own numbers, so a tree keeps its height and colour from near to far
    auto brush=[&](vec3 c,vec3 e,int n){ thicket(m,u,c,e,n,fine); };
    if((d<210 && x>-1698 && x<-1464 && f<.76f) || f<.27f){
      if(u.chance(.5f)) brush({x,y+.3f,z},{1.5f,.62f,1.4f},12);
      if(f<.25f && q.chance(.26f) && d<215 && x>-1698 && x<-1464){
        m.st=S(0xc1994b,M_GRASS,.9f);
        m.cyl({x-1,y+.69f,z},{x+1,y+.69f,z},.83f,.83f,12);
        if(fine) solidBox({x-1,y-.12f,z-.7f},{x+1,y+1.44f,z+.7f},SF_WOOD);
      }
    } else {
      if(u.chance(.68f)) brush({x+1,y+.67f,z},{1.68f,1.1f,1.51f},20);
      if(u.chance(.55f)){
        float bx=x+u.r(-4.5f,4.5f),bz=z+u.r(-4.5f,4.5f),bd=gate-bz;
        if(t.has(bx,bz) && bx<-1393 && paved(bx,bd)>7.5f && gravel(bx,bd)>5) brush({bx,height(bx,bz)+.45f,bz},{1.3f,.8f,1.2f},14);
      }
      float h=q.r(6,12)+f*5;
      unsigned c=q.chance(.48f)?fall(q):q.chance(.5f)?0x516331:0x344c29;
      grove(x,y,z,h,c,(i*53+j*421)%4051,fine);
    }
  }
}
