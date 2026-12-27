#pragma once
#include "adapter.h"

// The mesh stays untouched until the complete model has passed validation.
// Stage room occluders and lamps until the same model can be committed.
namespace NightMesh {
#ifdef NIGHT_MESH_VERIFY
static thread_local size_t completed = 0;
#endif
static bool finite3(mesh_V3 a) {
    return std::isfinite(a.x) && std::isfinite(a.y) && std::isfinite(a.z);
}
static bool validFinish(const mesh_Finish &s) {
    return unsigned(s.mat)<=M_HAIR && finite3(s.col) && std::isfinite(s.rough) &&
           std::isfinite(s.emis) && std::isfinite(s.param);
}

// A skipped face still casts a shadow. Read the original command stream
// rather than trying to recover boxes from the triangulated mesh.
struct Recording {
    std::vector<mesh_RoomBox> boxes;
    std::vector<mesh_RoomGlow> glows;

    bool build(const RoomRec &rec, const mesh_Command *cmd, size_t count) {
        static_assert(M_GLOW==16);
        for (size_t i=0;i<count;++i) {
            const auto &c=cmd[i];
            if (!validFinish(c.st) || !finite3(c.a) || !finite3(c.b) || !finite3(c.c) || !finite3(c.d) ||
                !finite3(c.xf.x) || !finite3(c.xf.y) || !finite3(c.xf.z) || !finite3(c.xf.p)) return false;
        }
        mesh_RoomBox box{};
        mesh_RoomGlow glow{};
        const auto size=grid_room(cmd,count,0,&box,0,&glow,0);
        const bool any=size.boxes || size.glows;
        if (blood_last_trap_code() || size.code!=(any ? -3 : 0) ||
            size.boxes>count || size.glows>count-size.boxes ||
            size.boxes>rec.boxes.max_size()-rec.boxes.size() ||
            size.glows>rec.glows.max_size()-rec.glows.size()) return false;
        if (!any) return true;
        boxes.resize(size.boxes);
        glows.resize(size.glows);
        const auto built=grid_room(cmd,count,0,boxes.empty()?&box:boxes.data(),boxes.size(),
                                   glows.empty()?&glow:glows.data(),glows.size());
        if (blood_last_trap_code() || built.code || built.boxes!=size.boxes || built.glows!=size.glows) return false;
        for (const auto &b:boxes)
            if (!finite3(b.lo) || !finite3(b.hi) || b.lo.x>b.hi.x || b.lo.y>b.hi.y || b.lo.z>b.hi.z) return false;
        for (const auto &g:glows)
            if (!finite3(g.p) || !finite3(g.h) || !finite3(g.col) || !std::isfinite(g.power) ||
                g.power<.25f || g.h.x<0 || g.h.y<0 || g.h.z<0) return false;
        return true;
    }

    void carry(const mat4 &X) {  // the upright box round the box that was carried over
        auto move=[&](mesh_V3 &lo, mesh_V3 &hi) {
            const vec3 c=xform(X,vec3{lo.x+hi.x,lo.y+hi.y,lo.z+hi.z}*.5f), h=vec3{hi.x-lo.x,hi.y-lo.y,hi.z-lo.z}*.5f;
            const float *a=X.m;
            const vec3 e{fabsf(a[0])*h.x+fabsf(a[4])*h.y+fabsf(a[8])*h.z, fabsf(a[1])*h.x+fabsf(a[5])*h.y+fabsf(a[9])*h.z, fabsf(a[2])*h.x+fabsf(a[6])*h.y+fabsf(a[10])*h.z};
            lo={c.x-e.x,c.y-e.y,c.z-e.z}, hi={c.x+e.x,c.y+e.y,c.z+e.z};
        };
        for (auto &b:boxes) move(b.lo,b.hi);
        for (auto &g:glows) {
            mesh_V3 lo{g.p.x-g.h.x,g.p.y-g.h.y,g.p.z-g.h.z}, hi{g.p.x+g.h.x,g.p.y+g.h.y,g.p.z+g.h.z};
            move(lo,hi);
            g.p={(lo.x+hi.x)*.5f,(lo.y+hi.y)*.5f,(lo.z+hi.z)*.5f}, g.h={(hi.x-lo.x)*.5f,(hi.y-lo.y)*.5f,(hi.z-lo.z)*.5f};
        }
    }

    void append(RoomRec &rec) const {
        auto vec=[](mesh_V3 p) -> vec3 { return {p.x,p.y,p.z}; };
        for (const auto &b:boxes) rec.boxes.emplace_back(vec(b.lo),vec(b.hi));
        for (const auto &g:glows) rec.glows.push_back({vec(g.p),vec(g.h),vec(g.col),g.power});
    }
};

// Additional rigid placements only. Room capture still uses the original yaw guard.
static bool tilted(const MB &m) {
    if (m.rec || !validFinish({{m.st.col.x,m.st.col.y,m.st.col.z},m.st.mat,m.st.rough,m.st.emis,m.st.param})) return false;
    for (float x : m.X.m) if (!std::isfinite(x)) return false;
    const auto &a=m.X.m;
    if (a[3]!=0 || a[7]!=0 || a[11]!=0 || a[15]!=1) return false;
    auto dot3=[&](int i, int j) {
        return double(a[i])*a[j]+double(a[i+1])*a[j+1]+double(a[i+2])*a[j+2];
    };
    constexpr double eps=16.0*std::numeric_limits<float>::epsilon();
    if (std::abs(dot3(0,0)-1.0)>eps || std::abs(dot3(4,4)-1.0)>eps || std::abs(dot3(8,8)-1.0)>eps ||
        std::abs(dot3(0,4))>eps || std::abs(dot3(0,8))>eps || std::abs(dot3(4,8))>eps) return false;
    const double det=double(a[0])*(double(a[5])*a[10]-double(a[6])*a[9])
                    -double(a[4])*(double(a[1])*a[10]-double(a[2])*a[9])
                    +double(a[8])*(double(a[1])*a[6]-double(a[2])*a[5]);
    return std::abs(det-1.0)<=2.0*eps;
}

template<auto emit, class... Params>
static bool append(MB &m, uint32_t seed, Params... params) {
    if (!m.out) return false;
    // Stretched or skewed: built upright at the origin, then carried over point by point.
    const bool rigid=Placed::supported(m) || tilted(m);
    auto col = [&](int k) -> mesh_V3 { return {m.X.m[k],m.X.m[k+1],m.X.m[k+2]}; };
    const mesh_Transform xf=rigid ? mesh_Transform{col(0),col(4),col(8),col(12)} : mesh_Transform{{1,0,0},{0,1,0},{0,0,1},{0,0,0}};
    const auto &s=m.st;
    const mesh_Placement initial{xf,{{s.col.x,s.col.y,s.col.z},s.mat,s.rough,s.emis,s.param}};
    mesh_Placement state=initial;
    std::vector<mesh_Command> commands(256);
    int count=0;
    for (;;) {
        state=initial;
        uint32_t rng=0;
        count=emit(commands.data(),commands.size(),&rng,seed,0,&state,params...);
        if (blood_last_trap_code()) return false;
        if (count!=-1 || commands.size()>=65536) break;
        commands.resize(commands.size()*2);
    }
    if (count<=0 || size_t(count)>commands.size() || memcmp(&xf,&state.xf,sizeof xf) ||
        !validFinish(state.st)) return false;
    mesh_Vertex dummy{};
    uint32_t idx{};
    const auto size=grid_mesh_build(commands.data(),count,&dummy,1,&idx,1);
    auto &mesh=*m.out;
    const auto base=mesh.v.size();
    if (blood_last_trap_code() || size.code!=-3 || !size.v || !size.i || size.i%3 ||
        size.v>8000000 || size.i>24000000 || base>UINT32_MAX-size.v ||
        mesh.v.max_size()-base<size.v || mesh.i.max_size()-mesh.i.size()<size.i) return false;
    std::vector<mesh_Vertex> v(size.v);
    std::vector<uint32_t> indices(size.i);
    const auto built=grid_mesh_build(commands.data(),count,v.data(),v.size(),indices.data(),indices.size());
    if (blood_last_trap_code() || built.code || built.v!=size.v || built.i!=size.i) return false;
    for (auto &i:indices) {
        if (i>=size.v) return false;
        i+=uint32_t(base);
    }
    for (const auto &p:v) {
        if (!std::isfinite(p.p.x) || !std::isfinite(p.p.y) || !std::isfinite(p.p.z) ||
            !std::isfinite(p.n.x) || !std::isfinite(p.n.y) || !std::isfinite(p.n.z) ||
            !std::isfinite(p.u) || !std::isfinite(p.v)) return false;
    }
    if (!rigid)
        for (auto &p:v) {
            const vec3 q=xform(m.X,vec3{p.p.x,p.p.y,p.p.z}), n=norm(xdir(m.X,vec3{p.n.x,p.n.y,p.n.z}));
            p.p={q.x,q.y,q.z}, p.n={n.x,n.y,n.z};
        }
    Recording room;
    if (m.rec) {
        if (!room.build(*m.rec,commands.data(),count)) return false;
        if (!rigid) room.carry(m.X);
        // No validation or allocation remains once the first element is written.
        mesh.v.reserve(base+v.size());
        mesh.i.reserve(mesh.i.size()+indices.size());
        m.rec->boxes.reserve(m.rec->boxes.size()+room.boxes.size());
        m.rec->glows.reserve(m.rec->glows.size()+room.glows.size());
        room.append(*m.rec);
    }
    mesh.v.resize(base+v.size());
    memcpy(mesh.v.data()+base,v.data(),v.size()*sizeof(Vtx));
    mesh.i.insert(mesh.i.end(),indices.begin(),indices.end());
    const auto &f=state.st;
    m.st=S(vec3{f.col.x,f.col.y,f.col.z},Mat(f.mat),f.rough,f.emis,f.param);
#ifdef NIGHT_MESH_VERIFY
    ++completed;
#endif
    return true;
}
// There is no second copy of a model in C++. One that cannot be built is left out and named.
template<auto emit, class... Params>
static void put(MB &m, uint32_t seed, Params... params) {
    if (!append<emit>(m,seed,params...))
        std::fprintf(stderr,"GRIDLOCK: a model could not be built (trap %d, %s)\n",int(blood_last_trap_code()),__PRETTY_FUNCTION__);
}
}
