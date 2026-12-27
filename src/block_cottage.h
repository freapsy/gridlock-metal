#pragma once
// Host resources and ABI for engine/mesh/cottage*.blood.
namespace Cottage {
static const auto site=bloodCall<grid_cottage_site>();
static const int HOUSE=site.lot;
static vec3 host(mesh_V3 a) { return {a.x,a.y,a.z}; }
static mesh_V3 vec(vec3 a) { return {a.x,a.y,a.z}; }
static void light(vec3 p,const mesh_CottageLight &l) {
  if (l.radius>0) R.light(p+host(l.offset),host(l.power),l.radius,host(l.dir),l.cone);
}
enum Detail { Kitchen, Piano, Dining, Stair, Runner, Count };

template<class Emit, class Shade>
static void upload(GpuMesh &dst, Emit emit, Shade shade) {
  mesh_Vertex dummy{};
  uint32_t idx{};
  const auto size=emit(&dummy,0,&idx,0);
  Mesh o;
  if (size.code==0 && !size.v && !size.i) return dst.upload(o);
  if (size.code!=-3 || !size.v || !size.i || size.i%3 || size.v>o.v.max_size() || size.i>o.i.max_size()) std::abort();
  std::vector<mesh_Vertex> v(size.v);
  o.i.resize(size.i);
  const auto done=emit(v.data(),v.size(),o.i.data(),o.i.size());
  if (done.code || done.v!=size.v || done.i!=size.i || !shade(v.data(),v.size())) std::abort();
  static_assert(sizeof(Vtx)==sizeof(mesh_Vertex));
  o.v.resize(size.v);
  std::memcpy(o.v.data(),v.data(),size.v*sizeof(Vtx));
  dst.upload(o);
}
}
