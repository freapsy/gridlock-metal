// The native world supplies ground contacts. Blood selects cells, meshes,
// transforms, tint and detail levels. Keep GPU handles and terrain cache here.
struct Turf {
  std::unordered_map<uint64_t,mesh_TurfPatch> at;
  std::vector<mesh_TurfCell> cells;
  GpuMesh models[7];
  int ver=-1;
  bool block=false;

  static uint32_t uploadMesh(Mesh &mesh,int id,uint32_t previous) {
    uint32_t next=0;
    Hamlet::appendNature(mesh,[&](mesh_Vertex *v,size_t nv,uint32_t *ix,size_t ni) {
      return bloodCall<grid_turf_mesh>(id,previous,&next,v,nv,ix,ni);
    },4096);
    return next;
  }
  static mesh_TurfPatch grow(int i,int j,bool block) {
    const auto seed=bloodCall<grid_turf_seed>(i,j);
    const auto p=seed.p;
    const float up=terrainY(p.x,p.z)+seed.probe;
    const Ground g=W.ground(p.x,p.z,up);
    if (g.surf!=SF_GRASS) return {};
    float drop=0;
    for (float dx : {-seed.corner,seed.corner})
      for (float dz : {-seed.corner,seed.corner}) {
        const Ground edge=W.ground(p.x+dx,p.z+dz,up);
        if (edge.surf!=SF_GRASS) return {};
        drop=std::max(drop,fabsf(edge.y-g.y));
      }
    vec3 c{p.x,g.y,p.z},n;
    if (W.collide(c,.5f,.25f,1.5f,n)) return {};
    const auto normal=Hamlet::point(g.n);
    return bloodCall<grid_turf_patch>(&Hamlet::natureSite,block,&seed,g.y,&normal,drop,inWoods(p.x,p.z),Ridge::inside(p.x,p.z));
  }
  void draw(vec3 eye) {
    const bool active=gBlock.load();
    const auto viewPos=Hamlet::point(eye);
    const float ground=terrainY(eye.x,eye.z);
    const auto gather=[&] {
      return bloodCall<grid_turf_cells>(&Hamlet::natureSite,active,&viewPos,ground,R.grade,R.lite,cells.data(),cells.size());
    };
    if (cells.empty()) cells.resize(256);
    auto view=gather();
    if (view.count>cells.size()) {
      if (view.count>65536) Hamlet::badNature("grass capacity");
      cells.resize(view.count);
      view=gather();
      if (view.count>cells.size()) Hamlet::badNature("grass count");
    }
    if (!view.count) return;
    if (ver!=W.version || block!=active || at.size()>6000) {
      at.clear();
      ver=W.version;
      block=active;
    }
    uint32_t sequence=0;
    for (int id=0;id<7;++id) if ((view.mask & (1u<<id)) && !models[id].n) {
      Mesh mesh;
      sequence=uploadMesh(mesh,id,sequence);
      models[id].upload(mesh);
    }
    const int was=R.thin;
    R.thin=-1;
    for (size_t j=0;j<view.count;++j) {
      const auto &cell=cells[j];
      const uint64_t key=uint64_t(uint32_t(cell.i))<<32 | uint32_t(cell.j);
      auto [it,fresh]=at.try_emplace(key);
      if (fresh) it->second=grow(cell.i,cell.j,block);
      const auto &patch=it->second;
      if (!patch.family) continue;
      const int id=patch.family==3 ? cell.meadow : patch.family==2 ? cell.wild : cell.lawn;
      if (id<0) continue;
      if (id>=7 || !(view.mask & (1u<<id))) Hamlet::badNature("grass model");
      mat4 x;
      const auto &b=patch.xf;
      memcpy(x.m,&b.x,sizeof(b.x));
      memcpy(x.m+4,&b.y,sizeof(b.y));
      memcpy(x.m+8,&b.z,sizeof(b.z));
      memcpy(x.m+12,&b.p,sizeof(b.p));
      x.m[4]*=cell.fade; x.m[5]*=cell.fade; x.m[6]*=cell.fade;
      R.inst(&models[id],x,{patch.col.x,patch.col.y,patch.col.z,-1});
    }
    R.thin=was;
  }
};
static Turf turf;
