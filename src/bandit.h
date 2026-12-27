// Host storage and GPU slots for the Blood Bandit. No vehicle shapes here.
// See engine/mesh/bandit_*.blood and engine/bandit.blood.
namespace Bandit427 {
enum Unit { Driver, Passenger, Dash, Motor, Cooler, Cell, Impact, Filter, Count };
enum Shape { Frame=Count, Body, Front, Rear, Hood, Trunk, Left, Right, LampL, LampR,
             LightL, LightR, Dials, Needle, Steering, Boot, Wheel, Dead, DeckBraces };
static_assert(Count==8 && Frame==8 && DeckBraces==26 && VP_LAMP_L==16 && VP_HOOD==2 && VP_TRUNK==3);
static_assert(M_PLAIN==0 && M_METAL==7 && M_CLOTH==11 && M_GLOW==16 && M_CARPAINT==17 && M_RUBBER==23);
static_assert(sizeof(mesh_Vertex)==sizeof(Vtx) && std::is_trivially_copyable_v<Vtx>);
[[noreturn]] static void failed(const char *stage,int id) {
  fprintf(stderr,"Blood Bandit 427: %s (%d)\n",stage,id);
  abort();
}

// Use typed buffers across the ABI. Never alias vector internals or pass a
// Vtx object as a mesh_Vertex. adapter.h checks all the member offsets.
static std::vector<mesh_Vertex> read(const Mesh &a) {
  std::vector<mesh_Vertex> v(a.v.size());
  if (!v.empty()) memcpy(v.data(),a.v.data(),v.size()*sizeof(Vtx));
  return v;
}
static void append(Mesh &a,const std::vector<mesh_Vertex> &v,const std::vector<uint32_t> &idx,mesh_Size n) {
  if (n.code || n.v>v.size() || n.i>idx.size() || n.i%3 || n.v>UINT32_MAX-a.v.size()) failed("mesh output",n.code);
  uint32_t base=uint32_t(a.v.size());
  a.v.resize(base+n.v);
  if (n.v) memcpy(a.v.data()+base,v.data(),n.v*sizeof(Vtx));
  a.i.reserve(a.i.size()+n.i);
  for (size_t j=0;j<n.i;j++) {
    if (idx[j]>=n.v) failed("index",int(idx[j]));
    a.i.push_back(base+idx[j]);
  }
}
static void build(Mesh &a,int shape,int lod=0) {
  std::vector<mesh_Command> scratch(256);
  std::vector<mesh_Vertex> v;
  std::vector<uint32_t> idx;
  auto run=[&]{return bloodCall<grid_bandit_build>(shape,lod,VEH[VK_MUSCLE].wheelR,scratch.data(),scratch.size(),
                                                   v.data(),v.size(),idx.data(),idx.size());};
  mesh_Size n=run();
  if (n.code==-6) { scratch.resize(n.v); n=run(); }
  if (n.code!=-3 || !n.v || !n.i) failed("size",shape);
  v.resize(n.v);
  idx.resize(n.i);
  mesh_Size written=run();
  if (written.v!=n.v || written.i!=n.i) failed("size changed",shape);
  append(a,v,idx,written);
}
static void trim(Mesh &a,int slot,const std::string &name,bool hi) {
  auto v=read(a);
  auto used=bloodCall<grid_bandit_import>(slot,reinterpret_cast<const uint8_t*>(name.data()),name.size(),hi,
                                          v.data(),v.size(),a.i.data(),a.i.size());
  if (used<0 || size_t(used)>a.i.size() || used%3) failed("CAR1 input",slot);
  a.i.resize(size_t(used));
  if (!v.empty()) memcpy(a.v.data(),v.data(),v.size()*sizeof(Vtx));
}
static void road(Mesh &a,float radius) {
  if (a.v.empty()) return;
  auto v=read(a);
  bloodCall<grid_bandit_road>(v.data(),v.size(),radius);
  memcpy(a.v.data(),v.data(),v.size()*sizeof(Vtx));
}
static Finish tail(bool brake) {
  const auto f=bloodCall<grid_bandit_tail>(brake);
  return S({f.col.x,f.col.y,f.col.z},Mat(f.mat),f.rough,f.emis,f.param);
}
static Mesh &target(CarModel &m,int id) {
  if (id>=0 && id<Count) return m.units[id];
  switch (id) {
    case Frame: return m.guts;
    case Body: return m.body;
    case Front: return m.part[VP_BUMP_F];
    case Rear: return m.part[VP_BUMP_R];
    case Hood: return m.part[VP_HOOD];
    case Trunk: return m.part[VP_TRUNK];
    case Left: return m.part[VP_DOOR_FL];
    case Right: return m.part[VP_DOOR_FR];
    case LampL: return m.part[VP_LAMP_L];
    case LampR: return m.part[VP_LAMP_R];
    case LightL: return m.lit[LT_HEAD_L];
    case LightR: return m.lit[LT_HEAD_R];
    default: failed("slot",id);
  }
}
static bool split(CarModel &m,int slot,const std::string &name,const Mesh &a) {
  auto v=read(a);
  std::vector<int32_t> route(v.size());
  int code=bloodCall<grid_bandit_route>(slot,reinterpret_cast<const uint8_t*>(name.data()),name.size(),
                                         v.data(),v.size(),a.i.data(),a.i.size(),route.data(),route.size());
  if (code<0) failed("islands",slot);
  if (!code) return false;
  m.units.resize(Count);
  std::vector<uint32_t> local(v.size(),UINT32_MAX);
  for (uint32_t j:a.i) {
    auto &dst=target(m,route[j]);
    if (local[j]==UINT32_MAX) { local[j]=uint32_t(dst.v.size()); dst.v.push_back(a.v[j]); }
    dst.i.push_back(local[j]);
  }
  return true;
}
static void assemble(CarModel &m,bool hi) {
  for (int id:{Body,Front,Trunk}) build(target(m,id),id,hi?0:1);
  if (!hi) return;
  m.units.resize(Count);
  for (int id:{Rear,Left,Right,LampL,LampR,LightL,LightR}) build(target(m,id),id);
  for (int id=Driver;id<=Frame;++id) build(target(m,id),id);
  m.engine0=uint32_t(m.guts.i.size());
  for (int id=Motor;id<Count;++id) addMesh(m.guts,m.units[id]);
  m.engine1=uint32_t(m.guts.i.size());
  m.v8=true;
}
static void lids(CarModel &m) {
  for (int id:{Hood,Trunk}) {
    Mesh &a=target(m,id);
    auto src=read(a);
    std::vector<mesh_Vertex> v(src.size());
    std::vector<uint32_t> idx(a.i.size());
    auto n=bloodCall<grid_bandit_lining>(src.data(),src.size(),a.i.data(),a.i.size(),v.data(),v.size(),idx.data(),idx.size());
    append(a,v,idx,n);
    build(a,id==Hood?Hood:DeckBraces);
  }
}
static vec3 dial(int i) {
  static const mesh_V3 pivots[]={bloodCall<grid_bandit_pivot>(false),bloodCall<grid_bandit_pivot>(true)};
  auto p=pivots[i];
  return {p.x,p.y,p.z};
}
} // namespace Bandit427
