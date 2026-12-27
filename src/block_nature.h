// Native boundary only. The Blood generator owns terrain, vegetation, water
// and placements. The host owns the town plan, collision world and GPU buffers.
namespace Hamlet {
static_assert(M_WOOD==8 && M_WATER==10 && M_LEAF==12 && M_STONE==14 && M_ROOF==20 && M_GRASS==25 && M_ROCK==26);
static const mesh_NatureSite natureSite{{CX,NJ_Y,CZ},HX,HZ,WALK,SIDE_X};
static inline mesh_V3 point(vec3 v) { return {v.x,v.y,v.z}; }
static inline vec3 worldPoint(mesh_V3 v) { return {v.x,v.y,v.z}; }

[[noreturn]] static void badNature(const char *at) {
  fprintf(stderr,"GRIDLOCK Blood: invalid nature output (%s)\n",at);
  abort();
}

// Private scratch per call. Validate the full result before appending anything.
// Vtx and mesh_Vertex layouts are checked at compile time in adapter.h.
template<class Emit>
static void appendNature(Mesh &mesh, Emit emit, size_t initial) {
  std::vector<mesh_Vertex> vertices(initial);
  std::vector<uint32_t> indices(initial*3);
  auto run = [&] { return emit(vertices.data(),vertices.size(),indices.data(),indices.size()); };
  mesh_Size n=run();
  if (n.code==-3) {
    if (n.v>8000000 || n.i>24000000) badNature("capacity");
    vertices.resize(std::max<uint64_t>(1,n.v));
    indices.resize(std::max<uint64_t>(1,n.i));
    n=run();
  }
  const size_t base=mesh.v.size();
  if (n.code || n.v>vertices.size() || n.i>indices.size() || n.i%3 || base>UINT32_MAX-n.v)
    badNature("size");
  if (!n.v && !n.i) return;
  for (size_t j=0;j<n.v;++j) {
    const auto &v=vertices[j];
    if (!NightMesh::finite3(v.p) || !NightMesh::finite3(v.n) || !std::isfinite(v.u) || !std::isfinite(v.v))
      badNature("vertex");
  }
  for (size_t j=0;j<n.i;++j) {
    if (indices[j]>=n.v) badNature("index");
    indices[j]+=uint32_t(base);
  }
  mesh.v.resize(base+n.v);
  memcpy(mesh.v.data()+base,vertices.data(),n.v*sizeof(Vtx));
  mesh.i.insert(mesh.i.end(),indices.begin(),indices.begin()+n.i);
}

template<class Emit>
static std::vector<mesh_NatureItem> natureBatch(Mesh &mesh,bool fine,Emit emit) {
  std::vector<mesh_NatureItem> items(64);
  uint64_t count=0;
  appendNature(mesh,[&](mesh_Vertex *v,size_t nv,uint32_t *ix,size_t ni) {
    auto n=emit(v,nv,ix,ni,items.data(),items.size(),&count);
    if (count>4096 || (count>items.size() && n.code!=-3)) badNature("placements");
    if (count>items.size()) items.resize(count);
    return n;
  },fine ? 8192 : 1536);
  items.resize(count);
  return items;
}

static std::vector<mesh_NatureItem> natureTile(Mesh &mesh,mesh_NatureBounds tile,bool fine) {
  mesh_NatureBounds houses[HOUSES];
  for (int i=0;i<HOUSES;++i) {
    const House &h=HOUSE[i];
    houses[i]={h.x,h.x+h.nx*U,h.z,h.z+h.nz*U};
  }
  return natureBatch(mesh,fine,[&](auto... buffers) {
    return bloodCall<grid_nature_tile>(&natureSite,&tile,houses,HOUSES,fine,buffers...);
  });
}

static std::vector<mesh_NatureItem> forestTile(Mesh &mesh,mesh_NatureBounds tile,mesh_NatureBounds area,
                                               bool block,float y,float gap,bool fine) {
  const mesh_NatureForest f{area,{PIT_X0,PIT_X1,PIT_Z0,PIT_Z1},y,gap};
  return natureBatch(mesh,fine,[&](auto... buffers) {
    return bloodCall<grid_nature_forest>(&natureSite,block,&tile,&f,fine,buffers...);
  });
}

static Finish natureGround(vec3 p) {
  const auto f=bloodCall<grid_pasture>(&natureSite,gBlock.load(),p.x,p.z);
  return S(worldPoint(f.col),Mat(f.mat),f.rough,f.emis,f.param);
}
static mesh_NatureWater natureWater(vec3 eye,int grade) {
  const auto pos=point(eye);
  return bloodCall<grid_nature_water>(&natureSite,&pos,grade);
}
} // namespace Hamlet
