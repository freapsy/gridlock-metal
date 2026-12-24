// Included in Kit. All display art is created during the usual sign-atlas pass.
inline static vec4 owlPrint[12];
void paintOwl(Sheet &sheet) {
  for(int j=0;j<12;j++) owlPrint[j]=sheet.add(216,288,[j](Paint &p) {
    constexpr unsigned ink=0x1e171a, paper=0xeed4a6;
    unsigned bg=j%2?ink:paper, fg=j%2?paper:ink, accent=j%3==2?0x2d958b:0xc03725;
    const char *names[]={"NIGHT OWL","NOCTURNE","TRUE BLUE","LATE SHIFT","BAD LUCK","MIDNIGHT",
                         "FLASH","ECLIPSE","WILD","FATE","STARS","WINGS"};
    p.all(bg); p.frame(fg,7,3); p.frame(accent,12,1);
    p.text(names[j],F_COND,33,108,246,fg,176);
    p.text("I N K   /   4 7 T H",F_HELV,17,108,24,fg,175);
    for(int k=0;k<32;k++){
      float a=TAU*k/32, x=cosf(a),y=sinf(a),r=k%2?72:83;
      p.line(fg,108+58*x,141+58*y,108+r*x,141+r*y,2);
    }
    p.disc(accent,108,141,59);
    p.ring(fg,108,141,60,4);
    if (j>=6 && j%3==0) {
      for(int k=0;k<8;k++){
        float a=k*TAU/8;
        p.disc(ink,108+33*cosf(a),141+33*sinf(a),18);
        p.disc(paper,108+33*cosf(a),141+33*sinf(a),12);
      }
      p.disc(ink,108,141,25);p.disc(accent,108,141,17);
    }else if(j>=6 && j%3==1) {
      p.disc(paper,108,156,40); p.disc(ink,122,167,35);
      for(int i=0;i<7;i++)p.line(ink,64+i*3,120-i*5,152-i*3,120-i*5,3);
    }else if(j>=6) {
      for(int side:{-1,1})for(int i=0;i<8;i++){
        p.line(paper,108+side*15,120+i*4,108+side*(42+4*i),112+9*i,4);
      }
      p.poly(ink,{{81,153},{108,144},{135,153},{108,89}});
    }else if(j%3==0){
      p.disc(ink,108,151,47,38); p.fill(paper,87,98,42,38);
      p.disc(paper,108,151,44,36);
      for(int x:{90,126}) p.disc(ink,x,147,13,12);
      for(int x=94;x<=124;x+=7) p.line(ink,x,96,x,109,3);
      p.poly(ink,{{108,139},{99,120},{117,120}});
    }else if(j%3==1){
      p.poly(ink,{{30,141},{108,184},{186,141},{108,98}});
      p.disc(paper,108,141,56,26); p.disc(ink,108,141,26);
      p.ring(accent,108,141,18,4); p.disc(paper,114,150,6);
    }else{
      p.line(ink,108,147,108,212,15);p.line(paper,108,154,108,209,5);
      p.poly(ink,{{88,163},{128,163},{108,62}});
      p.poly(paper,{{108,161},{124,161},{108,72}});
      p.line(ink,68,165,148,165,13);p.line(paper,68,165,148,165,5);
    }
    std::mt19937 wear(812+j);
    for(int k=0;k<1550;k++)
      p.fill(k%2?paper:ink,wear()%216,wear()%288,1+wear()%4,1,.29f);
    for(int k=0;k<7;k++)p.fill(fg,23+k*24,46,19,3);
  });
}

void nightOwl() {
  using B=OwlModel::Builder;
  const vec3 base=NightOwl::origin();
  MB m(&mesh), pane(&glass);
  B model;
  model.objects.reserve(2650);
  model.scene();
  auto xyz=[](B::Q a)->vec3 { return {a.x,a.y,a.z}; };
  for (const auto &p:model.objects) {
    vec3 o=base+xyz(p.o), h=xyz(p.b), c=xyz(p.c);
    const int mat=int(p.x.w), type=int(p.o.w);
    MB &b=mat==B::GLASS ? pane : m;
    b.X=mat4{{p.x.x,p.x.y,p.x.z,0, p.y.x,p.y.y,p.y.z,0, p.z.x,p.z.y,p.z.z,0, o.x,o.y,o.z,1}};
    vec3 paint{sqrtf(c.x),sqrtf(c.y),sqrtf(c.z)};
    switch(mat) {
      case B::EMIT: {
        float peak=std::max({c.x,c.y,c.z});
        vec3 n=c/peak;
        b.st=S(vec3{sqrtf(n.x),sqrtf(n.y),sqrtf(n.z)},M_GLOW,.22f,std::min(1.f,peak*.08f),peak>18?.98f:0.f);
        break;
      }
      case B::GLASS:
        b.st=S(0x779699,M_PANE,.08f,0,.15f);
        b.quad({-h.x,-h.y,0},{h.x,-h.y,0},{h.x,h.y,0},{-h.x,h.y,0});
        continue;
      case B::STEEL: if(h.x*h.y>.12f&&h.z<.03f){ b.st=S(0xdfe6ea,M_METAL,.045f,0,.95f);break; } [[fallthrough]];
      case B::BRASS: b.st=S(paint,M_METAL,.31f,0,.72f);break;
      case B::SHUTTER: b.st=S(0x423e3d,M_CORRUGATE,.67f);break;
      case B::BRICK: b.st=S(0x51332e,M_BRICK,.91f);break;
      case B::WOOD: b.st=S(paint,M_WOOD,.48f);break;
      case B::VINYL: b.st=S(paint,M_PLAIN,.29f);break;
      case B::PRINT:
        decal(b,{-h.x,-h.y,h.z},{2*h.x,0,0},{0,2*h.y,0},owlPrint[int(p.y.w)%12],p.o.z<0?.022f:.014f);
        continue;
      case B::TILE:
        b.st=S(0x534b47,M_PLAIN,.6f); b.box({},h);
        for(int i=0;i<9;i++) for(int j=0;j<10;j++){
          float x=-2.f+i*.45f,z=-1.935f+j*.45f;
          b.st=S((i+j)%2?0x503f3b:0xd9c8ac,M_PLAIN,.31f);
          b.quad({x,h.y+.002f,z},{x,h.y+.002f,z+.446f},{x+.446f,h.y+.002f,z+.446f},{x+.446f,h.y+.002f,z});
        }
        continue;
      case B::LEAF:
        if(type) { b.st=S(paint,M_PLAIN,.47f); break; }
        b.st=S(paint,M_PLAIN,.47f);  // a pointed blade, folded along the middle, seen from both sides
        for(float s:{-1.f,1.f}){ const vec3 u={-h.x,0,0},v={h.x,-h.x*.16f,0},w={-h.x*.15f,h.x*.05f,s*h.z*1.5f}; for(float o:{-1.f,1.f}){ const vec3 n=norm(vec3{.1f,o,o*s*.35f}); const uint32_t k=b.vert(u,n,{0,0}); b.vert(v,n,{1,0}); b.vert(w,n,{0,1}); if(o*s>0) b.tri(k,k+2,k+1); else b.tri(k,k+1,k+2); } }
        continue;
      default: b.st=S(paint,M_PLAIN,.78f);
    }
    // A small constant bounce term for fittings underneath the counter / mirror shelves.
    if(mat==B::BRASS) b.st.emis=.12f;
    else if(mat==B::LEAF) b.st.emis=.07f;
    else if(p.o.z<0 && mat!=B::EMIT) b.st.emis=.039f;
    if(!type) b.box({},h);
    else {
      float l=type==1 ? std::max(.0001f,h.y-.66f*h.x) : h.y;
      int sides=h.x>.5f?88:h.x>.18f?32:h.x>.03f?12:6;
      b.cyl({0,-l,0},{0,l,0},h.x,h.x,sides,type==2||mat!=B::EMIT);
    }
  }
  m.X=mTrans(base);
  m.st=S(vec3{1,.32f,.80f},M_GLOW,.3f,.9f); m.box({1.7f,2.98f,-4.40f},{1.7f,.012f,.012f});
  m.st=S(vec3{.80f,.36f,1},M_GLOW,.3f,.9f); m.box({-.10f,2.98f,-2.6f},{.012f,.012f,1.7f});
  wLamp(base+vec3{.35f,1.53f,-1.75f},{4.25f,1.18f,2.68f},2.85f);
  wLamp(base+vec3{2.25f,1.61f,-1.63f},{6.4f,5.6f,4.9f},2.08f);
  wLamp(base+vec3{.70f,1.38f,.46f},{2.32f,2.10f,2.48f},2.7f);
  wLamp(base+vec3{-2.15f,1.58f,1.62f},{8.5f,.9f,.5f},4.6f);
  wLamp(base+vec3{1.5f,2.77f,.87f},{8.f,.5f,.25f},4.6f);
  wLamp(base+vec3{-.64f,2.44f,.67f},{3.8f,3.21f,2.85f},3.4f);
  wLamp(base+vec3{1.62f,2.46f,-1.47f},{9.5f,7.36f,6.45f},4.65f);
  wLamp(base+vec3{2.07f,2.3f,-3.68f},{6.8f,4.29f,4.05f},3.9f);
}

void owlCollision(vec3 o,float width,float height,float depth) {
  const vec3 base=NightOwl::origin();
  const float roof=o.y+height;
  solidBox({o.x,0,o.z-depth},{o.x+width,roof,o.z-4.57f},SF_BRICK);
  solidBox({o.x,0,o.z-4.57f},{base.x-.17f,roof,o.z},SF_BRICK);
  solidBox({base.x+3.66f,0,o.z-4.57f},{o.x+width,roof,o.z},SF_BRICK);
  solidBox({base.x-.17f,0,o.z-4.57f},{base.x+3.66f,o.y+.056f,o.z+.16f},SF_CONCRETE);
  solidBox({base.x-.17f,o.y+3.18f,o.z-4.57f},{base.x+3.66f,roof,o.z},SF_BRICK);
  solidBox({o.x,roof,o.z-.34f},{o.x+width,roof+1,o.z},SF_BRICK);
  RoomRec rec;
  auto block=[&](vec3 a,vec3 b,int surf,bool prop=false){
    solidBox(base+a,base+b,surf);
    if(prop) rec.boxes.push_back({base+a,base+b});
  };
  block({-3.1f,0,0},{-2.88f,4.3f,2.95f},SF_BRICK);
  block({-3.1f,3.79f,0},{3.88f,3.97f,2.38f},SF_METAL);
  block({-.17f,0,.06f},{1.42f,2.55f,.17f},SF_METAL);
  block({2.48f,0,.06f},{3.89f,2.55f,.17f},SF_METAL);
  block({2.39f,0,.14f},{2.54f,2.46f,1.19f},SF_METAL);
  block({-.17f,2.54f,0},{3.66f,3.18f,.18f},SF_BRICK);
  block({-.453f,0,.38f},{.005f,.49f,.85f},SF_CONCRETE);
  block({-.125f,0,-1.225f},{1.385f,1.04f,-.605f},SF_WOOD,true);
  block({1.73f,.05f,-2.97f},{2.55f,.85f,-1.74f},SF_METAL,true);
  block({1.81f,.85f,-3.01f},{2.47f,1.55f,-2.62f},SF_METAL,true);
  block({2.79f,.05f,-2.32f},{2.87f,2.f,-2.24f},SF_METAL);
  block({3.35f,.77f,-4.08f},{3.66f,.92f,-.48f},SF_WOOD,true);
  block({-.15f,1.1f,-3.03f},{1.145f,2.18f,-2.77f},SF_WOOD,true);
  for(float z:{-3.82f,-2.46f,-1.15f})
    rec.glows.push_back({base+vec3{1.62f,3.14f,z},{.655f,.02f,.08f},{1,.82f,.7f},1.f});
  rec.glows.push_back({base+vec3{1.7f,2.98f,-4.40f},{1.7f,.012f,.012f},{1,.10f,.62f},14.f});  // the violet tube round the back of the ceiling
  rec.glows.push_back({base+vec3{-.10f,2.98f,-2.6f},{.012f,.012f,1.7f},{.62f,.12f,1},14.f});
  rooms.add(base+vec3{-.18f,-.02f,-4.58f},base+vec3{3.66f,3.18f,.06f},
            base+vec3{-.12f,0,-.22f},base+vec3{3.33f,2.52f,1},std::move(rec));
}
