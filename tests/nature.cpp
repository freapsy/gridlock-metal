// make build/nature && build/nature DIR [quality [width [timed frames]]]
// Reproducible Test Block views. Times full scene draws, excluding simulation and HUD.
#define LOOK_LIBRARY
#include "look.cpp"
static bool validMesh(const Mesh &mesh) {
  if (mesh.i.size()%3 || mesh.i.empty()!=mesh.v.empty()) return false;
  for (uint32_t idx : mesh.i) if (idx>=mesh.v.size()) return false;
  for (const Vtx &v : mesh.v)
    if (!std::isfinite(dot(v.p,v.p)) || !std::isfinite(dot(v.n,v.n)) ||
        !std::isfinite(v.uv.x) || !std::isfinite(v.uv.y)) return false;
  return true;
}
static bool facadeChecks() {
  using namespace Hamlet;
  mesh_CottagePlan plan{0,16,20,2,ST,16*U,16*U,U,V,T,.9f,.12f,.4f,.3f,.3f,0,0,false};
  mesh_CottageCell cells[320];
  for(auto &cell:cells) cell={-2,0};
  gridlock_BlockPiece window{1,0,3,12,2,5};
  mesh_Command cmd[96];
  auto trim=[&] {
    return bloodCall<grid_block_front>(&plan,cells,std::size(cells),&window,1u,2,1,false,false,cmd,std::size(cmd));
  };
  int intact=trim();
  if(intact<=0 || intact>int(std::size(cmd))) return false;
  window.pane_open=true;
  const int broken=trim();
  if(broken<=0 || broken>int(std::size(cmd))) return false;
  int slivers=0;
  for(int i=0;i<broken;i++) if(cmd[i].st.mat==M_PANE) {
    if(cmd[i].st.param!=23.f/255.f || cmd[i].op!=1) return false;
    const auto &q=cmd[i];
    if(fabsf(q.a.z-q.c.z)>.0021f || fabsf(q.b.z-q.d.z)>.0021f) return false;
    if(len(worldPoint(q.a)-worldPoint(q.c))>.14f) return false;
    ++slivers;
  }
  if(!slivers || slivers>8 || broken-slivers!=intact-1) return false;
  window.gone=true;
  if(trim()!=0) return false;
  cells[3].kind=0;
  if(trim()<=0) return false;
  cells[3].kind=-2;
  return trim()==0;
}
static bool natureChecks() {
  if(!facadeChecks()) return false;
  using namespace Hamlet;
  // Stream all four quadrants with the same boundary conventions as the game.
  for (bool fine : {false,true}) {
    int count[13]={},water=0,columns=0;
    std::vector<mesh_NatureBounds> infill;
    std::vector<mesh_NatureItem> crowns, towers;
    std::vector<mesh_V3> street;
    for (int i=0;i<2;++i) for (int j=0;j<2;++j) {
      Mesh mesh;
      const mesh_NatureBounds tile{CX+HX*(i-1),CX+HX*i,CZ+HZ*(j-1),CZ+HZ*j};
      const auto items=natureTile(mesh,tile,fine);
      for (const auto &a : items) {
        if (a.kind<1 || a.kind>12 || a.p.x<tile.x0 || a.p.x>=tile.x1 || a.p.z<tile.z0 || a.p.z>=tile.z1) return false;
        ++count[a.kind];
        if (a.kind==12) {
          if (a.half.x!=a.half.z || a.half.x<=0) return false;
          if (a.half.y<2) {
            ++columns;
            const float edge=std::abs(a.p.z-CZ);
            if (edge-a.half.z<=ROAD || edge+a.half.z>5.1f || std::abs(std::abs(a.p.x-CX)-76)<1.5f) return false;
          } else if(a.p.y-a.half.y<NJ_Y+3.5f) return false;
        }
        if (a.kind==10 && std::abs(a.p.y+a.half.y-BASE)>.001f) return false;
        if (a.kind==11 && (a.half.x*(a.p.z-CZ)>=0 || a.half.y<=0)) return false;
        if (a.kind==9) {
          const float x=a.p.x-CX, z=a.p.z-CZ;
          const mesh_NatureBounds b{x-a.half.x,x+a.half.x,z-a.half.z,z+a.half.z};
          if (a.half.x<=0 || a.half.z<=0 || a.half.y<=0) return false;
          if (a.p.y-a.half.y>NJ_Y+.001f) {
            crowns.push_back(a);
            continue;
          }
          if (std::abs(a.p.y-a.half.y-NJ_Y)>.001f) return false;
          towers.push_back(a);
          if (std::abs(z)-a.half.z<WALK || (z<0 && std::abs(x-SIDE_X)-a.half.x<4.4f)) return false;
          auto overlaps=[&](mesh_NatureBounds w) {
            return w.x1>b.x0 && w.x0<b.x1 && w.z1>b.z0 && w.z0<b.z1;
          };
          for(const auto &h:HOUSE) if(overlaps({h.x,h.x+h.nx*U,h.z,h.z+h.nz*U})) return false;
          for(auto w:infill) if(overlaps(w)) return false;
          infill.push_back(b);
        }
        if(a.kind==8){
          const float x=a.p.x-CX,z=a.p.z-CZ;
          if(std::abs(a.p.y-BASE)>.001f || std::abs(z)<ROAD+.65f || std::abs(z)>WALK-.65f) return false;
          if(z<0 && std::abs(x-SIDE_X)<4.4f) return false;
          for(auto p:street) if(std::abs(p.z-a.p.z)<.1f && std::abs(p.x-a.p.x)<5.f) return false;
          street.push_back(a.p);
        }
      }
      if (!validMesh(mesh)) return false;
      for (const auto &v : mesh.v) if (v.m[0]==M_WATER) ++water;
    }
    fprintf(stderr,"Nature fine=%d: %d water vertices, %d trunks, %d logs, %d reeds, %d street trees\n",
            fine,water,count[1],count[4],count[7],count[8]);
    if (water!=(fine ? 216 : 72)*7 || count[8]!=24 || towers.size()!=16 || crowns.size()!=10 || count[10]!=9 || count[11]!=8 || count[12]!=6 || columns!=4) return false;
    for(const auto &c:crowns) {
      int matches=0;
      for(const auto &a:towers) if (a.seed==c.seed && a.p.x==c.p.x && a.p.z==c.p.z &&
          a.half.x>c.half.x && a.half.z>c.half.z && std::abs((c.p.y-c.half.y)-(a.p.y+a.half.y))<.001f) ++matches;
      if(matches!=1) return false;
    }
    if (fine && (count[1]<9 || count[3]!=1 || count[4]!=3 || count[5]!=12 || count[6]!=14 || count[7]!=9)) return false;
    if (!fine) for (int k=1;k<8;++k) if (count[k]) return false;
  }
  // The clearing masks the wider forest in the Test Block only.
  const mesh_NatureBounds region{-1960,-1392,775,1200};
  const mesh_NatureBounds centre{CX-32,CX+32,CZ-32,CZ+32};
  const mesh_NatureBounds north{CX-40,CX+40,CZ-155,CZ-80};
  Mesh inside;
  if (!forestTile(inside,centre,region,true,NJ_Y,12,true).empty() || !inside.v.empty()) return false;
  if (forestTile(inside,centre,region,false,NJ_Y,12,true).empty() || !validMesh(inside)) return false;
  Mesh near,far;
  const auto trunks=forestTile(near,north,region,true,NJ_Y,12,true);
  if (!forestTile(far,north,region,true,NJ_Y,12,false).empty()) return false;
  if (trunks.empty() || !validMesh(near) || !validMesh(far) || far.v.empty() || far.v.size()>=near.v.size()) return false;
  for (const auto &a : trunks) if (a.kind!=1 || a.half.x<=0 || a.half.y<=0) return false;
  fprintf(stderr,"Forest: %zu colliders, %zu near, %zu distant vertices\n",trunks.size(),near.v.size(),far.v.size());
  uint32_t previous=0;
  for (int model=0;model<7;++model) {
    Mesh mesh;
    previous=Turf::uploadMesh(mesh,model,previous);
    if (!validMesh(mesh) || mesh.i.empty()) return false;
    if (model==4 && (mesh.v.size()!=2500 || mesh.i.size()!=4452)) return false;
    if (model==5 && (mesh.v.size()!=585 || mesh.i.size()!=1053)) return false;
    if (model==6 && (mesh.v.size()!=351 || mesh.i.size()!=351)) return false;
  }
  const mesh_V3 eye{CX,NJ_Y+1.6f,CZ};
  mesh_TurfCell tiny[2]{};
  tiny[1].i=123;
  const auto size=bloodCall<grid_turf_cells>(&natureSite,true,&eye,NJ_Y,3,false,tiny,1u);
  if (size.count<2000 || size.count>2601 || tiny[1].i!=123) return false;
  std::vector<mesh_TurfCell> cells(size.count);
  const auto full=bloodCall<grid_turf_cells>(&natureSite,true,&eye,NJ_Y,3,false,cells.data(),cells.size());
  if (size.count!=full.count || full.mask!=127) return false;
  const auto low=bloodCall<grid_turf_cells>(&natureSite,true,&eye,NJ_Y,0,true,cells.data(),cells.size());
  if (low.count<180 || low.count>230 || low.mask!=96) return false;
  if (bloodCall<grid_turf_cells>(&natureSite,false,&eye,NJ_Y,0,true,tiny,1u).count) return false;
  fprintf(stderr,"Grass cells Low/Ultra: %llu/%llu\n",low.count,full.count);
  return true;
}
int main(int argc, char **argv) {
  if (argc < 2) return 1;
  if (!natureChecks()) { fprintf(stderr,"Test Block mesh or ground check failed\n"); return 3; }
  if (!strcmp(argv[1],"check")) return 0;
  const int level = argc > 2 ? std::clamp(atoi(argv[2]), 0, 3) : 3;
  w = argc > 3 ? std::clamp(atoi(argv[3]), 320, 3840) : 1920;
  h = w * 9 / 16;
  const int samples = argc > 4 ? std::clamp(atoi(argv[4]), 0, 600) : 0;
  boot(true);
  game.in.hit[K_OK] = true;
  step(2);
  front.setQuality(level);
  fps.on = false;
  gEnv.rate = 0;
  block.start();
  R.shutter = 0;
  const vec3 origin{Hamlet::CX,NJ_Y,Hamlet::CZ};
  struct Shot { const char *name; vec3 eye, at; float fov, hour; };
  const Shot shots[] = {
    {"teich", {29.3f,1.4f,40.3f}, {40,.95f,36}, 1.02f, 15},
    {"wiese", {18,1.45f,17}, {27,.9f,20.6f}, .94f, 17},
    {"wald", {-33.2f,1.2f,-40}, {-31,.78f,-44}, .93f, 14.5f},
  };
  auto capture = [&](const Shot &s) {
    View v;
    v.eye = origin + s.eye, v.at = origin + s.at, v.fov = s.fov;
    gEnv.hour = s.hour, gEnv.rain = gEnv.wet = gEnv.fog = 0;
    W.stream(v.eye, norm(v.at-v.eye), true);
    auto draw = [&]() { game.draw(v,1.f/60,fb,w,h,1,false); done(); };
    for (int i = 0; i < 28; i++) draw();
    png(std::string(argv[1]) + "/" + s.name + ".png");
    if (samples) {
      std::vector<double> gpu;
      double start = ms();
      for (int i = 0; i < samples; i++) {
        gTime += 1.f/60;
        draw();
        gpu.push_back(gfxGpuMs());
      }
      glFinish();
      std::sort(gpu.begin(),gpu.end());
      fprintf(stderr,"%s q%d %dx%d  %.2f ms/frame  GPU median %.2f ms  p95 %.2f ms\n",s.name,level,w,h,(ms()-start)/samples,gpu[samples/2],gpu[samples*95/100]);
    }
  };
  for (auto s : shots) capture(s);
  if (getenv("GRIDLOCK_NATURE_EXTRA")) {
    capture({"opposite", {54,1.58f,33}, {37,.65f,36}, 1.17f, 10.3f});
    capture({"dusk", {35,1.94f,36}, {47,1.2f,37}, 1.12f, 19.5f});
    capture({"street", {-8,1.7f,0}, {24,1.55f,1}, 1.02f, 13.5f});
  }
  _Exit(0);
}
