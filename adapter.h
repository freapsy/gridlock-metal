#pragma once
#include "grid.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iterator>
#include <limits>
#include <type_traits>
#include <vector>

// Nach renderer.h einbinden. Jeder Aufruf besitzt eigene Arbeitspuffer.
namespace Placed {
namespace Abi {
template<class T, class... Fields>
constexpr bool allOfType = (std::is_same_v<T, Fields> && ...);
template<class... Types>
constexpr bool plain = ((std::is_standard_layout_v<Types> && std::is_trivially_copyable_v<Types>) && ...);

static_assert(plain<vec2, vec3, mesh_V3, mesh_Transform, mesh_Vertex, Vtx>);
static_assert(sizeof(float)==4 && sizeof(vec2)==8 && sizeof(vec3)==12 && sizeof(mesh_V3)==12);
static_assert(allOfType<float, decltype(vec2::x), decltype(vec2::y),
                       decltype(vec3::x), decltype(vec3::y), decltype(vec3::z),
                       decltype(mesh_V3::x), decltype(mesh_V3::y), decltype(mesh_V3::z)>);
static_assert(offsetof(vec2,x)==0 && offsetof(vec2,y)==4);
static_assert(offsetof(vec3,x)==0 && offsetof(vec3,y)==4 && offsetof(vec3,z)==8);
static_assert(offsetof(mesh_V3,x)==0 && offsetof(mesh_V3,y)==4 && offsetof(mesh_V3,z)==8);

// memcmp erfasst genau vier direkt aufeinanderfolgende Spalten ohne Füllbytes.
static_assert(allOfType<mesh_V3, decltype(mesh_Transform::x), decltype(mesh_Transform::y),
                         decltype(mesh_Transform::z), decltype(mesh_Transform::p)>);
static_assert(sizeof(mesh_Transform)==4*sizeof(mesh_V3) && sizeof(mesh_Transform)==48);
static_assert(offsetof(mesh_Transform,x)==0 && offsetof(mesh_Transform,y)==12 &&
              offsetof(mesh_Transform,z)==24 && offsetof(mesh_Transform,p)==36);
static_assert(std::is_same_v<decltype(mesh_Placement::xf), mesh_Transform>);

// memcpy übernimmt die Vertexdaten direkt, einschließlich aller acht gepackten Kanäle.
static_assert(sizeof(mesh_Vertex)==sizeof(Vtx) && sizeof(Vtx)==40 && alignof(mesh_Vertex)==alignof(Vtx));
static_assert(allOfType<vec3, decltype(Vtx::p), decltype(Vtx::n)> && std::is_same_v<decltype(Vtx::uv),vec2>);
static_assert(allOfType<mesh_V3, decltype(mesh_Vertex::p), decltype(mesh_Vertex::n)>);
static_assert(allOfType<float, decltype(mesh_Vertex::u), decltype(mesh_Vertex::v)>);
static_assert(allOfType<uint8_t[4], decltype(Vtx::c), decltype(Vtx::m)>);
static_assert(allOfType<uint8_t, decltype(mesh_Vertex::red), decltype(mesh_Vertex::green),
                        decltype(mesh_Vertex::blue), decltype(mesh_Vertex::alpha),
                        decltype(mesh_Vertex::mat), decltype(mesh_Vertex::rough),
                        decltype(mesh_Vertex::emis), decltype(mesh_Vertex::param)>);
static_assert(offsetof(Vtx,p)==0 && offsetof(Vtx,n)==12 && offsetof(Vtx,uv)==24 &&
              offsetof(Vtx,c)==32 && offsetof(Vtx,m)==36);
static_assert(offsetof(mesh_Vertex,p)==offsetof(Vtx,p));
static_assert(offsetof(mesh_Vertex,n)==offsetof(Vtx,n));
static_assert(offsetof(mesh_Vertex,u)==offsetof(Vtx,uv)+offsetof(vec2,x));
static_assert(offsetof(mesh_Vertex,v)==offsetof(Vtx,uv)+offsetof(vec2,y));
static_assert(offsetof(mesh_Vertex,red)==offsetof(Vtx,c)+0);
static_assert(offsetof(mesh_Vertex,green)==offsetof(Vtx,c)+1);
static_assert(offsetof(mesh_Vertex,blue)==offsetof(Vtx,c)+2);
static_assert(offsetof(mesh_Vertex,alpha)==offsetof(Vtx,c)+3);
static_assert(offsetof(mesh_Vertex,mat)==offsetof(Vtx,m)+0);
static_assert(offsetof(mesh_Vertex,rough)==offsetof(Vtx,m)+1);
static_assert(offsetof(mesh_Vertex,emis)==offsetof(Vtx,m)+2);
static_assert(offsetof(mesh_Vertex,param)==offsetof(Vtx,m)+3);
} // namespace Abi

struct ModelSize { size_t commands, vertices, indices, boxes; };
constexpr ModelSize chairSize{76,3812,7392,22};
constexpr ModelSize diningSize{132,4254,11736,15};

static bool append(MB &m, bool chair, int mode=1) {
    if (!m.out || (mode!=0 && mode!=1)) return false;
    const auto *a=m.X.m;
    if (a[3]!=0 || a[7]!=0 || a[11]!=0 || a[15]!=1) return false;
    auto col=[&](int k) -> mesh_V3 { return {a[k],a[k+1],a[k+2]}; };
    const mesh_Transform xf{col(0),col(4),col(8),col(12)};
    const auto &s=m.st;
    mesh_Placement state{xf,{{s.col.x,s.col.y,s.col.z},s.mat,s.rough,s.emis,s.param}};
    const auto &expected=chair?chairSize:diningSize;
    mesh_Command commands[std::max(chairSize.commands,diningSize.commands)];
    uint32_t rng=0;
    int count=chair ? bloodCall<grid_placed_chair>(commands,std::size(commands),&rng,123,mode,&state)
                    : bloodCall<grid_placed_dining>(commands,std::size(commands),&rng,mode,&state);
    if (count<0 || size_t(count)!=expected.commands || rng!=(chair?2951498281u:565065938u) ||
        memcmp(&state.xf,&xf,sizeof(xf)) || unsigned(state.st.mat)>255) return false;

    const size_t nv=expected.vertices, ni=expected.indices;
    auto &mesh=*m.out;
    const size_t base=mesh.v.size();
    if (base>UINT32_MAX-(nv-1) || mesh.i.max_size()-mesh.i.size()<ni) return false;
    std::vector<mesh_Vertex> v(nv);
    std::vector<uint32_t> idx(ni);
    auto n=bloodCall<grid_mesh_build>(commands,expected.commands,v.data(),v.size(),idx.data(),idx.size());
    if (n.code || n.v!=nv || n.i!=ni) return false;
    for (auto &i:idx) {
        if (i>=nv) return false;
        i+=uint32_t(base);
    }

    mesh_RoomBox boxes[std::max(chairSize.boxes,diningSize.boxes)];
    const size_t nb=expected.boxes;
    if (m.rec) {
        mesh_RoomGlow unused{}; // Beide Modelle haben keine Leuchten. Die Ausgabelänge bleibt null.
        auto room=bloodCall<grid_room>(commands,expected.commands,mode,boxes,std::size(boxes),&unused,0);
        if (room.code || room.boxes!=nb || room.glows!=0) return false;
        if (m.rec->boxes.max_size()-m.rec->boxes.size()<nb) return false;
        m.rec->boxes.reserve(m.rec->boxes.size()+nb);
    }
    // Erst nach allen Prüfungen ändern sich Längen und Nutzdaten des Aufrufers.
    mesh.v.reserve(base+nv);
    mesh.i.reserve(mesh.i.size()+ni);
    mesh.v.resize(base+nv);
    memcpy(mesh.v.data()+base,v.data(),nv*sizeof(Vtx));
    mesh.i.insert(mesh.i.end(),idx.begin(),idx.end());
    if (m.rec) for (size_t j=0;j<nb;++j) {
        const auto &b=boxes[j];
        m.rec->boxes.push_back({{b.lo.x,b.lo.y,b.lo.z},{b.hi.x,b.hi.y,b.hi.z}});
    }
    const auto &f=state.st;
    m.st=S(vec3{f.col.x,f.col.y,f.col.z},Mat(f.mat),f.rough,f.emis,f.param);
    return true;
}

// Both implementations use uint32_t indices. Never enter either one if
// the original MB cannot represent the result or has no destination.
static bool canAppend(const MB &m, bool chair) {
    if (!m.out) return false;
    const auto &expected=chair?chairSize:diningSize;
    const auto &v=m.out->v;
    const auto &i=m.out->i;
    return v.size()<=UINT32_MAX-(expected.vertices-1) && v.max_size()-v.size()>=expected.vertices &&
        i.max_size()-i.size()>=expected.indices &&
        (!m.rec || m.rec->boxes.max_size()-m.rec->boxes.size()>=expected.boxes);
}

static bool supported(const MB &m) {
    const auto &s=m.st;
    if (s.mat>M_HAIR || !std::isfinite(s.col.x) || !std::isfinite(s.col.y) ||
        !std::isfinite(s.col.z) || !std::isfinite(s.rough) ||
        !std::isfinite(s.emis) || !std::isfinite(s.param)) return false;
    for (float x : m.X.m) if (!std::isfinite(x)) return false;
    // The tested world placements consist of a translation and a yaw.
    const auto &a=m.X.m;
    if (a[3]!=0 || a[7]!=0 || a[11]!=0 || a[15]!=1 ||
        a[1]!=0 || a[4]!=0 || a[5]!=1 || a[6]!=0 || a[9]!=0 ||
        a[0]!=a[10] || a[2]!=-a[8]) return false;
    const double length2=double(a[0])*a[0]+double(a[2])*a[2];
    return std::abs(length2-1.0)<=16*std::numeric_limits<float>::epsilon();
}

static bool tryBlood(MB &m, bool chair) {
    return canAppend(m,chair) && supported(m) && append(m,chair);
}

template<bool chair, void (*original)(MB&)>
static void build(MB &m) {
    if (tryBlood(m,chair)) return;
    if (!canAppend(m,chair)) {
        std::fprintf(stderr,"GRIDLOCK %s: invalid destination or index range\n",
                     chair?"dsGardenChair":"dsDining");
        return;
    }
    original(m);
}
} // namespace Placed
