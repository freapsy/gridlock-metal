// ============================================================================
//  6b. BODIES
//     Real people out of assets/people.bin (tools/people.py, MakeHuman, CC0):
//     body, suit, shoes and hair are bent over the 23 joints of a Skel on the
//     CPU, into the same mesh as everything else that moves. The pictures
//     belong to the renderer (makePeople); the game paints them.
// ============================================================================
#include <compression.h>
enum BoneId { B_PELVIS, B_SPINE, B_CHEST, B_NECK, B_HEAD, B_ARM, B_SIDE = 23, B_N = 51, B_ALL = 57 };  // then for each side:
enum BoneOf { BO_UARM, BO_FARM, BO_FARM2, BO_HAND, BO_FINGER, BO_THIGH = 19, BO_SHIN, BO_FOOT, BO_TOE };  // five fingers of three bones, the thumb first
enum BodySlot { BS_SKIN, BS_TOP, BS_PANTS, BS_SHOE, BS_HAIR, BS_FIXED, BS_EYE, BS_BROW, BS_LASH, BS_TOP2, BS_GUN, BS_N };
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wc23-extensions"
alignas(8) static const unsigned char HERO_BODY_0[] = {
#embed "hero_body_0.bin"
}, HERO_BODY_3[] = {
#embed "hero_body_3.bin"
}, HERO_HUMAN[] = {  // human_v2/game.py
#embed "hero_human.bin"
}, FRAU_HUMAN[] = {
#embed "frau_human.bin"
}, FRAU_CASTER[] = {
#embed "frau_caster.bin"
}, HERO_HAIR[] = {  // human_v2/haare.py
#embed "hero_hair.bin"
};
#pragma clang diagnostic pop
struct Bodies {
  // What a face can do, tools/people.py MOODS: every point of the head knows where each of them would take it, and they add up.
  enum Mood { MO_FEAR, MO_PAIN, MO_ANGER, MO_DEAD, MO_BLINK, MO_TALK, MO_N };
  struct Face {
    float w[MO_N] = {}, glance = 0, lift = 0;  // glance, lift: metres that the eyes are turned to the side and up
    vec3 target{};  // world point on a screen or page, reconstructed from the recorded pose
    gridlock_FallPrint landing{};
    float focus = 0, dust = 0, smgLoad = 0;
    vec3 longAxis{};
    gridlock_PortraitCue cue{};
    int detail = 0;
    float breath = 0, effort = -1;  // negative uses the ordinary bystander's breathing cycle
  };
  struct Shift {
    uint16_t i;
    int8_t d[MO_N][3];  // 1/4000 m
  };
  static_assert(sizeof(Shift) == 20, "written by tools/people.py");
  typedef float f4 __attribute__((ext_vector_type(4)));
  struct BVtx {
    int16_t p[3];
    uint16_t uv[2];
    int8_t n[3];
    uint8_t layer, slot, pad, b[4], w[4];
  };
  static_assert(sizeof(BVtx) == 24, "written by tools/people.py");
  struct Part {
    std::vector<BVtx> v;
    std::vector<uint16_t> i;
    std::vector<Shift> x;
    bool oneFamily = false;
    std::vector<uint16_t> caster;
  };
  struct Piece {
    int id;
    Part lod[3], fine;  // fine: grown locks for a face right before the eye
  };
  struct Body {
    bool fem;
    vec3 eyePivot{};  // centre of the right eye at rest, mirrored for the left
    float eyeRadius = .0157f;
    int bones = B_N;             // the one he plays has six helpers more: upper arms and thighs without their twist, collar bones
    vec3 a[B_ALL], e[B_ALL];  // where the bones begin and end at rest: x to the front, y up, z to the right, between the hips
    std::vector<Piece> suit, shoe, hair;
    Part beard[2];        // grown, for a face right before the eye: full, and only round the mouth
    Part bare;            // the whole body in sports shorts (koerper.py)
    std::vector<gridlock_HipPoint> hip[3];  // human_v2/huefte.py: skin, shorts, body hair
    Part brow, hairs, arm, cap, crop, stubble, fuzz, shorts;  // hairs: brows and lashes one by one; arm: bare arms; cap: recessed dark under-scalp for human_v2; crop: his short sides and back
    float sole;
    Part man;                    // the one he plays: a body of his own (human_v2), put under the clothes by dressed()
    std::vector<uint16_t> far[3];  // and the shorter orders for some steps away
    static constexpr int DT = 64, DE = 32;
    float dome[DE + 1][DT];  // how far the head reaches from domeAt() in each direction, hollows and ears drawn over as cloth does it: what a hat is pulled over
    vec3 domeAt() const { return e[B_HEAD] + vec3{-.075f, .025f, 0}; }
    float reach(vec3 d) const {
      const float t = atan2f(d.z, d.x) / TAU * DT + DT, h = clampf((asinf(clampf(d.y / std::max(len(d), 1e-6f), -1, 1)) + .6f) / (PI / 2 + .6f) * DE, 0, DE - .001f);
      const int i = (int)t, j = (int)h;
      return lerp(lerp(dome[j][i % DT], dome[j][(i + 1) % DT], t - i), lerp(dome[j + 1][i % DT], dome[j + 1][(i + 1) % DT], t - i), h - j);
    }
  };
  mat4 headX;       // of whoever was drawn last: from his eyes at rest into the world, for his hat
  int headOf = 0;   // and which body he has
  struct Rot {
    vec3 x, y, z;
    vec3 operator*(vec3 v) const { return x * v.x + y * v.y + z * v.z; }
  };
  struct Aff {
    Rot r;
    vec3 t;
    vec3 operator*(vec3 v) const { return r * v + t; }
  };
  std::vector<Body> body;
  vec3 eye;  // of the camera, set by Game::draw

  static Rot mul(const Rot &a, const Rot &b) { return {a * b.x, a * b.y, a * b.z}; }
  static Rot flip(const Rot &a) { return {{a.x.x, a.y.x, a.z.x}, {a.x.y, a.y.y, a.z.y}, {a.x.z, a.y.z, a.z.z}}; }
  static Rot turn(vec3 k, float a) {
    const float c = cosf(a), s = sinf(a);
    auto f = [&](vec3 v) { return v * c + cross(k, v) * s + k * (dot(k, v) * (1 - c)); };
    return {f({1, 0, 0}), f({0, 1, 0}), f({0, 0, 1})};
  }
  static Rot arc(vec3 a, vec3 b) {  // the shortest way from one direction to another
    vec3 k = cross(a, b);
    const float s = len(k), c = dot(a, b);
    if (s < 1e-4f) return c > 0 ? Rot{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}} : turn(norm(cross(a, fabsf(a.y) < .9f ? vec3{0, 1, 0} : vec3{1, 0, 0})), PI);
    return turn(k / s, atan2f(s, c));
  }
  static Rot stretch(const Rot &r, vec3 a, float k) {  // r, after a stretch by k along a
    vec3 q = (r * a) * (k - 1);
    return {r.x + q * a.x, r.y + q * a.y, r.z + q * a.z};
  }
  static Aff about(const Rot &r, vec3 rest, vec3 at) { return {r, at - r * rest}; }

  std::vector<Part> gun;   // GunPart
  std::vector<Part> prop;  // hydrant, trash can, bag of rubbish, each once in full and once for a few steps away
  enum GunPart { GU_FRAME, GU_SLIDE, GU_MAG, GU_HAMMER, GU_TRIGGER, GU_BAT, GU_RIFLE, GU_BOLT, GU_COCK, GU_RTRIGGER, GU_SCOPE, GU_LENS, GU_ROUND, GU_WRAP, GU_SMG, GU_SMAG, GU_SBOLT, GU_PUMP, GU_FOREND, GU_WHOLE, GU_N = GU_WHOLE + 5 };
  static std::vector<uint8_t> unpack(const char *name) { return unpack(slurp(assetPath(name))); }
  static std::vector<uint8_t> unpack(const std::string &s) {
    uint32_t n = 0;
    if (s.size() > 8) memcpy(&n, s.data(), 4);
    std::vector<uint8_t> raw(n);
    // COMPRESSION_ZLIB is the bare stream: past the two bytes of zlib's header
    if (n && compression_decode_buffer(raw.data(), n, (const uint8_t *)s.data() + 6, s.size() - 6, nullptr, COMPRESSION_ZLIB) != n) raw.clear();
    return raw;
  }
  // One explicitly selected female look. Keep the historical body IDs (including
  // body.back() for first person) and all their outfit caches in their old order.
  // GRIDLOCK_NPC_PREVIEW=0 is the rollback path for the street cast.
  bool streetCast = true;
  Part pony[3], streetHead[2][4], eyesPier[3], streetArms[2][3], streetLegs[3][3], midriff[3];
  std::vector<Piece> streetSuits;
  bool street(const Look &L) const {
    return streetCast && !L.hero && L.suit!=SU_BARE && !body.empty() &&
           (L.fem ? !streetSuits.empty() : !body.back().man.v.empty());
  }
  Body beach{};
  std::vector<Part> beachParts, beachFar, beachLocks;
  Part pierArms, pierBite, pierHead[4];
  // Compact a skin or garment cut once, remapping sparse expression indices.
  template<class Keep> static bool appendCut(Part &to, const Part &from, Keep keep) {
    std::vector<int> index(from.v.size(),-1);
    for (size_t t=0; t+2<from.i.size(); t+=3) {
      auto src = from.i.data()+t;
      if (!keep(from.v[src[0]],from.v[src[1]],from.v[src[2]])) continue;
      for(int k=0;k<3;++k) {
        auto &j=index[src[k]];
        if (j<0) {
          if(to.v.size()>=65535) return false;
          j=int(to.v.size());
          to.v.push_back(from.v[src[k]]);
        }
        to.i.push_back(uint16_t(j));
      }
    }
    for (auto x:from.x) if(index[x.i]>=0) {
      x.i=uint16_t(index[x.i]);
      to.x.push_back(x);
    }
    return true;
  }
  // Weld quantized positions once for the medium and distant skin only.
  // Preserve UV islands and separately bound limbs. No work in the draw loop.
  static Part cluster(const Part &q, int step) {
    Part result;
    std::unordered_map<uint64_t,uint16_t> cells;
    std::vector<uint16_t> index(q.v.size());
    for (size_t j=0;j<q.v.size();++j) {
      auto &v=q.v[j];
      uint64_t key=v.layer;
      key=key*64+v.b[0];
      for(auto x:v.p) key=key*1024+(32768+x)/step;
      for(auto x:v.uv) key=key*4+(x>>14);
      auto entry=cells.try_emplace(key,uint16_t(result.v.size()));
      if(entry.second) result.v.push_back(v);
      index[j]=entry.first->second;
    }
    for(size_t j=0;j<q.i.size();j+=3) {
      uint16_t a=index[q.i[j]],b=index[q.i[j+1]],c=index[q.i[j+2]];
      if(a!=b && a!=c && b!=c) result.i.insert(result.i.end(),{a,b,c});
    }
    return result;
  }

  // Find only open edges of the cut. Unify UV copies for counting, but
  // keep their separate normals and texture coordinates in the facing.
  static void jersey(Part &q,const Body &b,bool fem) {
    using Position=std::array<int16_t,3>;
    struct Edge { int count=0; uint16_t a=0,b=0; };
    std::map<std::pair<Position,Position>,Edge> edges;
    auto top=[](const BVtx &v){return v.slot==BS_TOP && v.p[1]>3500;};
    auto key=[](const BVtx &v){return Position{v.p[0],v.p[1],v.p[2]};};
    for(size_t t=0;t+2<q.i.size();t+=3) for(int j=0;j<3;j++){
      auto a=q.i[t+j], c=q.i[t+(j+1)%3];
      if(!top(q.v[a]) || !top(q.v[c])) continue;
      auto x=key(q.v[a]),y=key(q.v[c]);
      auto &e=edges[std::minmax(x,y)];
      ++e.count;e.a=a;e.b=c;
    }
    const size_t base=q.v.size();
    std::map<uint16_t,uint16_t> inside;
    for(const auto &[_,e]:edges)if(e.count==1) {
      inside.emplace(e.a,0);inside.emplace(e.b,0);
    }
    if(base+inside.size()>65535 || inside.empty())return;
    q.v.reserve(base+inside.size());
    for(auto &[idx,dst]:inside){ dst=uint16_t(q.v.size());q.v.push_back(q.v[idx]); }
    bloodCall<grid_jersey_turn>(raw(q.v)+base,inside.size(),bones(b),B_N,fem);
    for(const auto &[_,e]:edges)if(e.count==1) {
      const auto a=inside.at(e.a),c=inside.at(e.b);
      q.i.insert(q.i.end(),{e.b,e.a,a,e.b,a,c});
    }
  }

  // The Pier mesh is authored with lowered arms. Projecting it to the
  // outstretched wardrobe bind destroys its hand pose. Instead skin the two
  // layers with separate palettes computed from the same world joints.
  bool prepareWoman() {
    if (body.size()<=5 || beachFar.empty()) return false;
    streetSuits.clear();
    pony[0]=Part{};
    auto all=[](const BVtx&,const BVtx&,const BVtx&){return true;};
    for (const Part &q:beachFar) {
      int layer=q.v.front().layer;
      if (layer>=209 && layer<=213 && !appendCut(pony[0],q,all)) return false;
    }
    pony[1]=cluster(pony[0],180);
    pony[2]=cluster(pony[0],380);
    for (const Piece &piece:body[5].suit) {
      auto &cut=streetSuits.emplace_back();
      cut.id=piece.id;
      for (int k=0;k<3;++k) {
        if (!appendCut(cut.lod[k],piece.lod[k],[](const BVtx &a,const BVtx &b,const BVtx &c) {
          // Remove the old head, lashes, teeth, eyes and all old skin.
          auto fabric=[](const BVtx &v){return v.slot==BS_TOP || v.slot==BS_TOP2 || v.slot==BS_PANTS;};
          return fabric(a) || fabric(b) || fabric(c);
        })) return false;
        if(!cut.lod[k].v.empty())
          bloodCall<grid_ped_garment_fit>(raw(cut.lod[k].v),cut.lod[k].v.size(),piece.id);
        if(piece.id==SU_FTEE) jersey(cut.lod[k],body[5],true);
      }
    }
    // Shared body variants: one open collar, one short sleeve, shorts,
    // skirt, cropped shirt. Never bring the swimsuit into a street outfit.
    for (int detail=0;detail<2;detail++) {
      for (const auto &q:detail ? beachFar : beachParts) {
        const int layer=q.v.front().layer;
        if(layer==208) {
          if(!appendCut(eyesPier[detail],q,all)) return false;
          continue;
        }
        if(layer!=204 && layer!=205) continue;
        for (int id:{SU_FTEE,SU_SKIRT,SU_LONG,SU_FSHORTS,SU_SPORT}) {
          const bool open=id==SU_SKIRT;
          const bool portrait=id==SU_FTEE || open;
          if(!detail && !portrait) continue;
          Part src=q;
          std::vector<uint8_t> region(q.v.size());
          if(!bloodCall<grid_ped_coverage>(bones(beach),B_N,id,raw(src.v),src.v.size(),region.data(),region.size())) return false;
          auto cut=[&](Part &dst,int zone) {
            return appendCut(dst,src,[&](const BVtx &a,const BVtx &b,const BVtx &c) {
              return region[&a-src.v.data()]==zone && region[&b-src.v.data()]==zone && region[&c-src.v.data()]==zone;
            });
          };
          if(portrait && !cut(streetHead[open][detail],1)) return false;
          if(!detail && id==SU_FTEE && !cut(pierArms,2)) return false;
          if(!detail) continue;
          if(id==SU_FTEE || id==SU_LONG)
            if(!cut(streetArms[id==SU_FTEE][0],2)) return false;
          if(id==SU_FSHORTS || open || id==SU_LONG)
            if(!cut(streetLegs[open ? 2 : id==SU_FSHORTS][0],3)) return false;
          if(id==SU_SPORT && !cut(midriff[0],4)) return false;
        }
      }
    }
    for(auto &head:streetHead) {
      if(head[0].x.empty() || head[1].i.empty()) return false;
      head[2]=cluster(head[1],340);
      head[3]=cluster(head[1],116); // medium distance, keep eyelids separate
    }
    for(int tier=0;tier<4;++tier) {
      auto &part=pierHead[tier];
      part=streetHead[0][tier];
      bloodCall<grid_pier_oval>(raw(part.v),part.v.size());
    }
    eyesPier[2]=cluster(eyesPier[1],150);
    // Keep the new dental surfaces separate from the original skin and
    // shadow indices. Only the close Pier face uses this part.
    pierBite.v.resize(702);pierBite.i.resize(3120);pierBite.x.resize(378);
    auto bite=bloodCall<grid_pier_bite>(raw(pierBite.v),pierBite.v.size(),pierBite.i.data(),
        pierBite.i.size(),moods(pierBite.x),pierBite.x.size());
    if(bite.v!=pierBite.v.size() || bite.i!=pierBite.i.size() || bite.x!=pierBite.x.size()) return false;
    auto reduce=[](auto &parts){
      parts[1]=cluster(parts[0],215);
      parts[2]=cluster(parts[0],515);
    };
    for(auto &a:streetArms) reduce(a);
    for(auto &a:streetLegs) reduce(a);
    reduce(midriff);
    return true;
  }
  bool loadBeach() {
    auto bytes = unpack(std::string((const char *)FRAU_HUMAN, sizeof FRAU_HUMAN));
    if (bytes.size() < 28 || memcmp(bytes.data(), "FR03", 4)) return false;
    size_t off = 4;
    auto read = [&](void *to, size_t length) {
      if (length > bytes.size() - off) return false;
      if (length) memcpy(to, bytes.data() + off, length);
      off += length;
      return true;
    };
    uint32_t joints, count;
    if (!read(&joints, 4) || joints != B_N || !read(&count, 4) || count == 0 || count > 64) return false;
    if (!read(&beach.eyePivot, 12) || !read(&beach.eyeRadius, 4)) return false;
    beach.fem = true;
    beach.sole = 0;
    for (int i = 0; i < B_N; ++i)
      if (!read(&beach.a[i], 12) || !read(&beach.e[i], 12)) return false;
    std::vector<Part> pieces, distant, locks;
    // Shadow streams only index existing skinned points. Reject a stale
    // sidecar instead of letting it index a different part or LOD.
    const auto coarse = unpack(std::string((const char *)FRAU_CASTER, sizeof FRAU_CASTER));
    if (coarse.size()<4 || memcmp(coarse.data(),"CS01",4)) return false;
    size_t cursor=4;
    unsigned complete = 0;
    for (uint32_t piece = 0; piece < count; ++piece) {
      Part q;
      uint32_t id, nv, ni, nx;
      if (!read(&id, 4) || (id >= 32 ? (id < 36 || id > 39) : (id & 15u) > 10) || !read(&nv, 4) || !nv || nv > 65535 ||
          !read(&ni, 4) || !ni || ni % 3 || ni > 2000000 || !read(&nx, 4) || nx > nv) return false;
      if (coarse.size()-cursor < 16) return false;
      uint32_t meta[4]; memcpy(meta,coarse.data()+cursor,16); cursor+=16;
      const uint32_t nc=meta[3];
      if(meta[0]!=id || meta[1]!=nv || meta[2]!=ni || !nc || nc>ni || nc%3 || nc>(coarse.size()-cursor)/2) return false;
      q.caster.resize(nc);
      memcpy(q.caster.data(),coarse.data()+cursor,nc*2); cursor+=nc*2;
      for(auto k:q.caster) if(k>=nv) return false;
      q.v.resize(nv), q.i.resize(ni), q.x.resize(nx);
      if (!read(q.v.data(), nv * sizeof(BVtx)) || !read(q.i.data(), ni * 2) ||
          !read(q.x.data(), nx * sizeof(Shift))) return false;
      for (auto k : q.i) if (k >= nv) return false;
      for (const auto &x : q.x) if (x.i >= nv) return false;
      for (const BVtx &v : q.v) {
        if (id == 0) beach.sole = std::min(beach.sole, v.p[1] / 20000.f);
        if (v.slot >= BS_N || v.layer < 204 || v.layer > 215) return false;
        int total = 0;
        for (int j = 0; j < 4; ++j) {
          if (v.b[j] >= B_N) return false;
          total += v.w[j];
        }
        if (total != 255) return false;
        const bool ok = (id & 15u) ? v.layer == 205+(id & 15u) : v.layer == 204 || v.layer == 205;
        if (!ok) return false;
      }
      q.oneFamily = std::all_of(q.v.begin(),q.v.end(),[](const BVtx &v) {
        return v.layer <= 205 ? v.slot == BS_SKIN : v.slot == BS_FIXED || v.slot == BS_EYE;
      });
      if (id >= 32) complete |= 1u << (id-36);
      (id >= 32 ? locks : id < 16 ? pieces : distant).emplace_back(std::move(q));
    }
    if (off != bytes.size() || pieces.empty() || distant.empty() || beach.sole > -.5f) return false;
    if (cursor!=coarse.size() || complete != 15u) return false;
    beachLocks = std::move(locks);
    beachFar = std::move(distant);
    beachParts = std::move(pieces);
    return true;
  }
  bool load() {
    std::vector<uint8_t> raw = unpack("people.bin"), arms = unpack("guns.bin"), things = unpack("props.bin");
    if (raw.empty()) return false;
    const uint8_t *p = raw.data();
    auto get = [&](void *to, size_t k) { memcpy(to, p, k), p += k; };
    auto u32 = [&] {
      uint32_t x;
      get(&x, 4);
      return x;
    };
    auto part = [&](Part &q) {
      q.v.resize(u32());
      q.i.resize(u32());
      q.x.resize(u32());
      get(q.v.data(), q.v.size() * sizeof(BVtx));
      get(q.i.data(), q.i.size() * 2);
      get(q.x.data(), q.x.size() * sizeof(Shift));
    };
    auto pieces = [&](std::vector<Piece> &l, int k, bool id) {
      l.resize(k);
      for (int i = 0; i < k; i++) {
        l[i].id = id ? (int)u32() : i;
        for (auto &q : l[i].lod) part(q);
      }
    };
    if (u32() != 0x324c5050) return false;  // "PPL2"
    body.resize(u32());
    if (u32() != B_N) return body.clear(), false;
    u32();
    const int shoes = u32();
    u32();
    Body his;
    const auto finish = [&](Body &b) {
      const Skull sk = skull(b);
      bloodCall<grid_hair_dome>(sk.data(), sk.size(), vec(b.e[B_HEAD]), &b.dome[0][0], sizeof b.dome / 4);
      // Fit p = centre + radius * normal once per head. The smaller heads have smaller eyes.
      vec3 sumP{}, sumN{};
      float pn = 0, nn = 0, points = 0;
      for (const BVtx &v : b.suit[0].lod[0].v) if (v.slot == BS_EYE && v.p[2] > 0) {
        const vec3 p = rest(v) - b.e[B_HEAD], n = vec3{(float)v.n[0], (float)v.n[1], (float)v.n[2]} / 127.f;
        sumP += p, sumN += n, pn += dot(p, n), nn += dot(n, n), points++;
      }
      if (points > 0) {
        const float variance = nn - dot(sumN, sumN) / points;
        if (variance > .001f) b.eyeRadius = clampf((pn - dot(sumP, sumN) / points) / variance, .012f, .018f);
        b.eyePivot = b.e[B_HEAD] + (sumP - sumN * b.eyeRadius) / points;
      }
      for (Piece &h : b.hair)
        if (h.id != HA_BRAID && h.id != HA_TAIL && (b.fem || h.id >= HA_SHORT1)) {
          if (h.id >= HA_SHORT1) hairline(b, h);
          grow(b, sk, h.id, h.fine, 1), grow(b, sk, h.id, h.lod[0], .42f);
        }
      if (!b.fem) growBeard(b, sk, b.beard[0], false), growBeard(b, sk, b.beard[1], true);
      lashes(b);
      b.sole = 1e9f;
      for (auto &v : b.shoe[0].lod[0].v) b.sole = std::min(b.sole, v.p[1] / 20000.f);
    };
    for (Body &b : body) {
      b.fem = u32();
      const int ns = u32(), nh = u32();
      for (int k = 0; k < B_N; k++) get(&b.a[k], 12), get(&b.e[k], 12);
      pieces(b.suit, ns, true);
      pieces(b.shoe, shoes, false);
      pieces(b.hair, nh, true);
      part(b.brow);
      part(b.arm);
      if (&b == body.data()) his = b;
      for (Piece &s : b.suit) dentition(s.lod[0], b.e[B_HEAD]);
      if (const int k = (int)(&b - body.data()); k == 0 || k == 3) {
        const std::vector<uint8_t> own = unpack(k ? std::string((const char *)HERO_BODY_3, sizeof HERO_BODY_3) : std::string((const char *)HERO_BODY_0, sizeof HERO_BODY_0));
        const uint8_t *rest = std::exchange(p, own.data());
        part(b.bare), p = rest;
        const auto size = bloodCall<grid_body_sculpt_size>(Bodies::raw(b.bare.v), b.bare.v.size(), b.bare.i.data(), b.bare.i.size());
        Part fine;  // the grimaces stay with the points they had: those keep their numbers
        fine.v.resize(size.v), fine.i.resize(size.i), fine.x = b.bare.x;
        bloodCall<grid_body_sculpt>(Bodies::raw(b.bare.v), b.bare.v.size(), b.bare.i.data(), b.bare.i.size(), bones(b), B_N, Bodies::raw(fine.v), fine.v.size(), fine.i.data(), fine.i.size());
        b.bare = std::move(fine);
        dentition(b.bare, b.e[B_HEAD]);
      }
      finish(b);
    }
    adopt(his, finish);
    if (!loadBeach()) return false;
    const char *preview = getenv("GRIDLOCK_NPC_PREVIEW");
    streetCast = !preview || strcmp(preview, "0");
    if (streetCast && !prepareWoman()) return false;
    // Never do the spatial clothing search when a new passer-by enters a frame.
    if (streetCast && !body.back().man.v.empty()) {
      const auto &man = body.back();
      for (const Piece &outfit:man.suit) {
        dressed(man,outfit.lod[0],1,true);
        dressed(man,outfit.lod[0],2,true);
        dressed(man,outfit.lod[1],3,true);
        dressed(man,outfit.lod[2],3,true);
      }
    }
    if (!arms.empty()) {
      p = arms.data() + 4;
      gun.resize(u32());
      for (auto &q : gun) part(q);
    }
    if (!things.empty()) {
      p = things.data() + 4;
      prop.resize(u32());
      for (auto &q : prop) part(q);
    }
    return true;
  }

  // The one he plays gets the body of human_v2 (game.py laid it into the rest pose of body 0): hair, beard and lashes grow on that head, its arms are what he sees of himself.
  static void strands() {  // his hair as single hairs of two pieces each, for Renderer to widen (hp==252 in VS_SCENE)
    uint32_t n;
    vec3 mid;
    memcpy(&n, HERO_HAIR, 4), memcpy(&mid, HERO_HAIR + 4, 12);
    const int16_t *p = reinterpret_cast<const int16_t *>(HERO_HAIR + 16);
    const int8_t *out = reinterpret_cast<const int8_t *>(p + n * 12);
    Mesh &m = gHairRaw;
    m.v.resize(n * 6), m.i.resize(n * 12);
    for (uint32_t h = 0; h < n; h++, p += 12, out += 3) {
      vec3 q[4];
      for (int k = 0; k < 4; k++) q[k] = mid + vec3{(float)p[k * 3], (float)p[k * 3 + 1], (float)p[k * 3 + 2]} / 2e5f;
      // In the rest groom the nape is below the ears, behind the crown.
      // Thin the final two centimetres so skin shows between short ends.
      const float nape = smooth(.69f,.647f,q[0].y) * smooth(.032f,.001f,q[0].x);
      const float width = .000062f * (1.f - .66f*nape);
      // Dye neighbours together once at the root. The LOD rank must stay
      // independent of colour or the remaining strands darken at distance.
      const unsigned lock = unsigned(floorf((q[0].z+.1f)*138)) + 37u*unsigned(floorf((q[0].x+.3f*q[0].y)*138));
      const uint8_t pigment = uint8_t(36 + ((lock*2654435761u)>>25) + ((h*2246822519u)>>27));
      // Lift a few tips on the existing strands, keeping roots and LOD rank.
      const unsigned rank=(h*2654435761u)>>24;
      if(rank<12){
        const vec3 outer{float(out[0]),float(out[1]),float(out[2])};
        const vec3 lift=outer*((.003f+.00054f*rank)/127.f);
        q[2]+=lift*.35f;
        q[3]+=lift+(q[3]-q[2])*.48f;
      }
      const vec3 at[3] = {q[0], (q[1] + q[2]) * .5f, q[3]}, way[3] = {norm(q[1] - q[0]), norm(q[2] - q[1]), norm(q[3] - q[2])};
      for (int k = 0; k < 6; k++) {
        Vtx &v = m.v[h * 6 + k];
        v.p = at[k / 2], v.n = way[k / 2], v.uv = {k & 1 ? width : -width, k / 2 * .5f};
        for (int c = 0; c < 3; c++) v.c[c] = (uint8_t)(128 + out[c]);
        v.c[3] = 255, v.m[0] = M_HAIR, v.m[1] = pigment, v.m[2] = (uint8_t)(h * 256ull / n), v.m[3] = 252;
      }
      static const uint8_t T[12] = {0, 1, 3, 0, 3, 2, 2, 3, 5, 2, 5, 4};
      for (int k = 0; k < 12; k++) m.i[h * 12 + k] = h * 6 + T[k];
    }
  }
  template <class F> void adopt(Body &b, F &&finish) {
    const std::vector<uint8_t> own = unpack(std::string((const char *)HERO_HUMAN, sizeof HERO_HUMAN));
    if (own.empty()) return;
    const uint8_t *p = own.data();
    const auto get = [&](void *to, size_t k) { memcpy(to, p, k), p += k; };
    uint32_t n[3];
    get(n, sizeof n);
    Part &m = b.man;
    m.v.resize(n[0]), m.i.resize(n[1]), m.x.resize(n[2]);
    get(m.v.data(), m.v.size() * sizeof(BVtx)), get(m.i.data(), m.i.size() * 2), get(m.x.data(), m.x.size() * sizeof(Shift));
    bloodCall<grid_seat_bite>(raw(m.v),m.v.size(),moods(m.x),m.x.size());
    Part before = m;  // the same with the places of the old picture, by which hair is grown
    for (BVtx &v : before.v) {
      uint16_t uv[2];
      get(uv, 4);
      if (v.slot == BS_SKIN) memcpy(v.uv, uv, 4), v.layer = 0;
    }
    for (auto &q : b.far) {
      uint32_t k;
      get(&k, 4);
      q.resize(k), get(q.data(), k * 2);
    }
    b.bones = B_ALL;
    for (int i = 0; i < B_ALL; i++) get(&b.a[i], sizeof(vec3)), get(&b.e[i], sizeof(vec3));  // his own joints
    float way[B_N][3][4];
    get(way, sizeof way);
    Part grew[7];  // human_v2/haare.py: head hair in three, brows and lashes, stubble, body hair, shorts
    for (Part &q : grew) get(n, sizeof n), q.v.resize(n[0]), q.i.resize(n[1]), q.x.resize(n[2]), get(q.v.data(), n[0] * sizeof(BVtx)), get(q.i.data(), n[1] * 2), get(q.x.data(), n[2] * sizeof(Shift));
    for (auto &q : b.hip) {
      uint32_t k;
      get(&k, 4), q.resize(k), get(q.data(), k * sizeof q[0]);
    }
    std::map<std::array<int, 3>, std::vector<uint32_t>> near;  // his upper arms by cells of 2 cm: they are stouter than those the sleeves were cut for
    const auto cell = [](const int16_t *p) { return std::array<int, 3>{(p[0] + 32768) / 400, (p[1] + 32768) / 400, (p[2] + 32768) / 400}; };
    const auto upper = [](int k) { return k == B_ARM || k == B_ARM + B_SIDE || k == B_N || k == B_N + 1; };
    for (size_t i = 0; i < m.v.size(); i++)
      if (upper(m.v[i].b[0]) || upper(m.v[i].b[1])) near[cell(m.v[i].p)].push_back((uint32_t)i);
    const auto over = [&](BVtx &v) {  // cloth lies at least 5 mm above the skin
      const auto c = cell(v.p);
      const vec3 p = rest(v);
      const BVtx *best = nullptr;
      float d = .03f;
      for (int k = 0; k < 27; k++)
        if (const auto at = near.find({c[0] + k % 3 - 1, c[1] + k / 3 % 3 - 1, c[2] + k / 9 - 1}); at != near.end())
          for (uint32_t i : at->second)
            if (const float e = len(rest(m.v[i]) - p); e < d) d = e, best = &m.v[i];
      if (!best) return;
      const vec3 n = norm(vec3{(float)best->n[0], (float)best->n[1], (float)best->n[2]});
      float arm = 0;  // fades out towards chest and back
      for (int k = 0; k < 4; k++) arm += upper(v.b[k]) ? v.w[k] / 255.f : 0;
      const vec3 to = p + n * (std::max(0.f, .005f - dot(p - rest(*best), n)) * smooth(.05f, .60f, arm));
      v.p[0] = (int16_t)lrintf(to.x * 20000), v.p[1] = (int16_t)lrintf(to.y * 20000), v.p[2] = (int16_t)lrintf(to.z * 20000);
    };
    const auto refit = [&](Part &q) {  // clothes and shoes cut for body 0 come onto his bones
      for (BVtx &v : q.v) {
        const float at[4] = {(float)v.p[0], (float)v.p[1], (float)v.p[2], 20000}, up[3] = {(float)v.n[0], (float)v.n[1], (float)v.n[2]};
        float to[3] = {}, no[3] = {};
        for (int j = 0; j < 4; j++)
          for (int r = 0; r < 3; r++)
            for (int c = 0; c < 4; c++) to[r] += v.w[j] / 255.f * way[v.b[j]][r][c] * at[c], no[r] += c < 3 ? v.w[j] / 255.f * way[v.b[j]][r][c] * up[c] : 0;
        const vec3 n = norm(vec3{no[0], no[1], no[2]}) * 127.f;
        for (int r = 0; r < 3; r++) v.p[r] = (int16_t)lrintf(to[r]);
        v.n[0] = (int8_t)n.x, v.n[1] = (int8_t)n.y, v.n[2] = (int8_t)n.z;
        if (v.slot != BS_SKIN) over(v);
        for (int k = 0; k < 4; k++) {  // near the shoulder and the hip cloth turns as little as the skin below it (rig.split)
          const int o = v.b[k] - B_ARM, on = o % B_SIDE, side = o / B_SIDE;
          if (o < 0 || v.b[k] >= B_N || !v.w[k] || (on != BO_UARM && on != BO_THIGH)) continue;
          const vec3 at0 = b.a[v.b[k]], along = b.e[v.b[k]] - at0;
          const int part = (int)lrintf(v.w[k] * smooth(on == BO_THIGH ? -.10f : .10f, on == BO_THIGH ? .90f : .85f, dot(rest(v) - at0, along) / dot(along, along)));
          const uint8_t help = (uint8_t)(B_N + (on == BO_THIGH ? 2 : 0) + side);
          int room = 0;
          while (room < 4 && v.w[room]) room++;
          if (!part || (room == 4 && part * 2 < v.w[k])) v.b[k] = help;
          else if (part < v.w[k] && room < 4) v.b[room] = help, v.w[room] = (uint8_t)(v.w[k] - part), v.w[k] = (uint8_t)part;
        }
      }
    };
    const auto strip = [&](Part &q) {  // skin of body 0 inside a sleeve goes, or his own would be kept for it (human_dress)
      for (int side = 0; side < 2; side++) {
        const int k = B_ARM + side * B_SIDE;
        const vec3 along = b.e[k] - b.a[k];
        const auto far = [&](const BVtx &v) { return dot(rest(v) - b.a[k], along) / len(along); };
        const auto on = [&](const BVtx &v) { return v.b[0] == k || v.b[0] == B_N + side; };
        float hem = -1;
        for (const BVtx &v : q.v)
          if (v.slot != BS_SKIN && on(v)) hem = std::max(hem, far(v));
        for (BVtx &v : q.v)
          if (v.slot == BS_SKIN && on(v) && far(v) < hem - .02f) v.b[0] = B_HEAD, v.w[0] = 255, v.w[1] = v.w[2] = v.w[3] = 0;
      }
    };
    for (auto *l : {&b.suit, &b.shoe})
      for (Piece &q : *l) {
        for (Part &k : q.lod) refit(k), strip(k);
        refit(q.fine);
      }
    bloodCall<grid_player_fit_skin>(raw(m.v),m.v.size());
    const auto limb = [](const BVtx &v) { return v.b[0] >= B_ARM && (v.b[0] - B_ARM) % B_SIDE < BO_THIGH; };
    b.arm = Part(), b.bare = m;
    std::vector<int> at(m.v.size(), -1);
    for (size_t k = 0; k + 2 < m.i.size(); k += 3)
      if (limb(m.v[m.i[k]]) && limb(m.v[m.i[k + 1]]) && limb(m.v[m.i[k + 2]]))
        for (int j = 0; j < 3; j++) {
          int &o = at[m.i[k + j]];
          if (o < 0) o = (int)b.arm.v.size(), b.arm.v.push_back(m.v[m.i[k + j]]);
          b.arm.i.push_back((uint16_t)o);
        }
    b.bare.i = uncovered(b.bare, b.bare.i);
    Part worn = dress(b.suit[0].lod[0], before, before.i);
    std::swap(b.suit[0].lod[0], worn), finish(b), std::swap(b.suit[0].lod[0], worn);
    {  // his other short cuts; the one he wears comes from human_v2/haare.py
      std::swap(b.suit[0].lod[0], worn);
      const Skull sk = skull(b);
      const vec3 ep = b.eyePivot;
      for (Piece &h : b.hair)
        if (h.id == HA_SHORT2 || h.id == HA_SHORT4) {
          grow(b, sk, h.id, h.fine, 1.25f);
          for (size_t k = 0; k + 1 < h.fine.v.size(); k += 2) {
            BVtx &a = h.fine.v[k], &c = h.fine.v[k + 1];
            if (a.layer != 255 || c.layer != 255) continue;
            for (BVtx *pv : {&a, &c}) pv->uv[1] = (uint16_t)((.24f + .76f * (pv->uv[1] / 65535.f)) * 65535.f);  // clear renderer.h root fade
            for (int j = 0; j < 3; j++) {
              const float mid = (a.p[j] + c.p[j]) * .5f, half = (c.p[j] - a.p[j]) * .725f;
              a.p[j] = (int16_t)clampf(mid - half, -32767.f, 32767.f), c.p[j] = (int16_t)clampf(mid + half, -32767.f, 32767.f);
            }
          }
          std::vector<uint16_t> keep;
          keep.reserve(h.fine.i.size());
          for (size_t k = 0; k + 2 < h.fine.i.size(); k += 3) {
            bool bad = false;
            for (int j = 0; j < 3; j++) {
              const vec3 p = rest(h.fine.v[h.fine.i[k + j]]);
              if (p.y < ep.y - .075f && p.x > ep.x - .095f) bad = true;  // drop stray ribbons below ear/jaw
            }
            for (size_t q = h.fine.i[k] / 12 * 12, n = 0; n < 12 && q + n < h.fine.v.size() && !bad; n++) {  // a strand that dips into the temple or the forehead goes as a whole
              const vec3 p = rest(h.fine.v[q + n]);
              if ((p.y < ep.y + .046f && p.x > ep.x - .055f) || (p.y >= ep.y + .046f && hairIn(p, ep) < -.003f)) bad = true;
            }
            if (!bad) keep.insert(keep.end(), h.fine.i.begin() + k, h.fine.i.begin() + k + 3);
          }
          h.fine.i = std::move(keep);
        }
      std::swap(b.suit[0].lod[0], worn);
    }
    b.cap = std::move(grew[0]), b.crop = std::move(grew[1]), b.hairs = std::move(grew[3]), b.stubble = std::move(grew[4]), b.fuzz = std::move(grew[5]), b.shorts = std::move(grew[6]);
    // Layer 204 is reserved for West Pier skin in the shared renderer.
    for (auto &v : b.shorts.v) v.layer = 216;
    // Three ribbon pairs per body hair. Restore projected width lost to
    // 50 micron position quantisation and keep the tips clear of flexed skin.
    for (size_t i = 0; i + 5 < b.fuzz.v.size(); i += 6) {
      auto *strip = b.fuzz.v.data() + i;
      const bool leg = strip[0].p[1] < -4500;
      for (int pair = 0; pair < 3; ++pair) {
        auto &a = strip[2*pair], &z = strip[2*pair+1];
        for (int j = 0; j < 3; ++j) {
          const float centre = .5f * (a.p[j] + z.p[j]) + (leg ? 6.f + pair*6.f : 3.f + pair*2.f) * a.n[j]/126.f;
          const float width = .5f * (z.p[j] - a.p[j]) * (leg ? 1.68f : 1.35f);
          a.p[j] = int16_t(lroundf(centre - width)), z.p[j] = int16_t(lroundf(centre + width));
        }
      }
    }
    for (Piece &h : b.hair)
      if (h.id == HA_SHORT1) h.lod[0] = h.lod[1] = h.lod[2] = h.fine = grew[2];
    b.brow = Part();  // painted
    strands();
    body.push_back(std::move(b));
  }
  // Cloth of the old figure, skin of the new one wherever the cloth leaves it bare (human_dress.blood). The grimaces find their points again: the order stays.
  static Part dress(const Part &suit, const Part &man, const std::vector<uint16_t> &order) {
    Part q;
    q.v.resize(65535), q.i.resize(suit.i.size() + order.size());
    const gridlock_SkinSize n = bloodCall<grid_human_dress>(raw(suit.v), suit.v.size(), suit.i.data(), suit.i.size(), raw(man.v), man.v.size(), order.data(), order.size(), raw(q.v), q.v.size(), q.i.data(), q.i.size());
    if (!n.v) return suit;
    q.v.resize(n.v), q.i.resize(n.i), q.v.shrink_to_fit(), q.i.shrink_to_fit();
    std::vector<int> to(man.v.size(), -1);
    size_t j = 0;
    while (j < n.v && !(q.v[j].pad & 2)) j++;
    for (size_t i = 0; i < man.v.size() && j < n.v; i++)
      if (!memcmp(&man.v[i], &q.v[j], sizeof(BVtx))) to[i] = (int)j++;
    for (Shift x : man.x)
      if (to[x.i] >= 0) x.i = (uint16_t)to[x.i], q.x.push_back(x);
    return q;
  }
  static const Part &dressed(const Body &b, const Part &suit, int level, bool street=false) {
    // Separate the player cache from trimmed pedestrian clothing.
    static std::map<std::pair<const Part *, int>, Part> all;
    const auto [at, fresh] = all.try_emplace({&suit, level+(street ? 4 : 0)});
    if(fresh) {
      auto &part=at->second;
      part=dress(suit, b.man, level ? b.far[level - 1] : b.man.i);
      const bool tee=std::any_of(suit.v.begin(),suit.v.end(),[](const BVtx &v){return v.layer==10 && v.slot==BS_TOP;});
      if(tee) {
        bloodCall<grid_jersey_under>(raw(part.v),part.v.size(),bones(b),B_N);
        jersey(part,b,false);
      }
      if(street && !tee && !part.v.empty()) {
        std::vector<uint8_t> hide(part.v.size());
        Part trimmed;
        if(bloodCall<grid_ped_shoulders>(raw(part.v),part.v.size(),hide.data(),hide.size()) &&
           appendCut(trimmed,part,[&](const BVtx &a,const BVtx &b,const BVtx &c) {
             return !(hide[&a-part.v.data()] || hide[&b-part.v.data()] || hide[&c-part.v.data()]);
           }) && !trimmed.i.empty()) part=std::move(trimmed);
      }
    }
    return at->second;
  }
  static std::vector<uint16_t> uncovered(const Part &q, const std::vector<uint16_t> &from) {  // without the skin that lies well under the shorts (marked by game.py)
    std::vector<uint16_t> to;
    for (size_t k = 0; k + 2 < from.size(); k += 3)
      if (!(q.v[from[k]].pad & q.v[from[k + 1]].pad & q.v[from[k + 2]].pad & 1)) to.insert(to.end(), {from[k], from[k + 1], from[k + 2]});
    return to;
  }
  static const Part &bareAt(const Body &b, int level) {  // b.far shares b.bare's vertex order on the hero body
    if (!level || b.far[level - 1].empty()) return b.bare;
    static std::map<std::pair<const Part *, int>, Part> all;
    const auto [at, fresh] = all.try_emplace({&b.bare, level});
    if (fresh) at->second = {b.bare.v, uncovered(b.bare, b.far[level - 1]), b.bare.x};
    return at->second;
  }
  // Blood writes hair, teeth and lashes into rooms big enough for any head; what it did not need is given back.
  static const gridlock_SkinVertex *raw(const std::vector<BVtx> &v) { return reinterpret_cast<const gridlock_SkinVertex *>(v.data()); }
  static gridlock_SkinVertex *raw(std::vector<BVtx> &v) { return reinterpret_cast<gridlock_SkinVertex *>(v.data()); }
  static gridlock_SkinMood *moods(std::vector<Shift> &x) { return reinterpret_cast<gridlock_SkinMood *>(x.data()); }
  static const gridlock_DynamicsVec *vec(const vec3 &v) { return reinterpret_cast<const gridlock_DynamicsVec *>(&v); }
  template <class F> static void grown(Part &q, size_t nv, size_t nx, F &&fill) {
    const size_t ni = q.i.size();
    q.v.resize(65536), q.i.resize(ni + 262144), q.x.resize(nx + 65536);
    const gridlock_SkinSize n = fill(nv, ni, nx);
    q.v.resize(n.v), q.i.resize(n.i), q.x.resize(n.x);
    q.v.shrink_to_fit(), q.i.shrink_to_fit(), q.x.shrink_to_fit();
  }
  // The simplified dental mesh has gaps across the incisors. Fit rounded crowns to each head's existing arch.
  // Keep the tongue, atlas coordinates, head weights and lower jaw motion from the source mesh.
  static void dentition(Part &q, vec3 eye) {
    grown(q, q.v.size(), q.x.size(), [&](size_t nv, size_t ni, size_t nx) {
      return bloodCall<grid_face_teeth>(raw(q.v), q.v.size(), nv, q.i.data(), q.i.size(), ni, moods(q.x), q.x.size(), nx, vec(eye));
    });
  }
  // The short cuts stand off the forehead in a thick roll, like a cap. They grow out of the skin instead: thin at the edge, full further back.
  static void hairline(const Body &b, Piece &h) {
    const auto &skin = b.suit[0].lod[0].v;
    for (Part &q : h.lod) bloodCall<grid_hair_line>(raw(skin), skin.size(), vec(b.e[B_HEAD]), raw(q.v), q.v.size());
  }
  // Hair as it grew in the code picture (vorbild/kopf.mm): locks start in the skin, are combed over the skull and lie on it and on each other, some fall into the forehead.
  // In the game a lock is a ribbon of eight steps whose strands the shader draws (picture 255: uv.x = lock.across / 32, uv.y from root to tip; the higher the lock number, the further out it lies).
  using Skull = std::vector<gridlock_HairCell>;  // how far a point is from the skin and which way is out, on a grid of a centimetre
  static Skull skull(const Body &b) {
    const auto &skin = b.suit[0].lod[0].v;
    Skull f(32 * 32 * 32);
    bloodCall<grid_hair_skull>(raw(skin), skin.size(), vec(b.e[B_HEAD]), f.data(), f.size());
    return f;
  }
  // How far inside the hero's hair a point of the head lies, in metres: over the forehead, down the temple, round the ear to the nape. human_v2/paint.c draws the roots along the same line.
  static constexpr float BROW_L = .0016f, BROW_R = .0024f;  // how far body.py's sculpt() lowers his brows, in the measure of paint.c
  static float hairIn(vec3 p, vec3 ep) {
    const vec3 q = p - vec3{ep.x, ep.y, 0};
    const float az = fabsf(q.z), wave = .0016f * sinf(az * 210.f + 1.f) + .0011f * sinf(az * 470.f);
    const float brow = q.y - (.077f - .026f * smooth(.020f, .068f, az)) + wave, round_ = smooth(-.128f, -.098f, q.x), nape = q.y - lerp(-.056f + .018f * smooth(.030f, .060f, az), .015f, round_) + wave;
    const float temple = -.043f - .013f * smooth(.035f, -.010f, q.y) + wave - q.x, burn = std::min(std::min(temple, q.y + .013f), q.x + .076f);  // the sideburn ends before the ear
    const float in = std::max(std::max(brow, std::min(-.068f - q.x, nape)), std::max(burn, std::min(temple, q.y - .015f)));
    return az > .070f && q.x < -.078f ? std::min(in, std::max(-.110f - q.x, q.y - .017f)) : in;  // round the ear, never on it
  }
  static void grow(const Body &b, const Skull &f, int cut, Part &q, float dense) {
    const Part &skin = b.suit[0].lod[0];
    q = Part();
    grown(q, 0, 0, [&](size_t, size_t, size_t) {
      return bloodCall<grid_hair_grow>(raw(skin.v), skin.v.size(), skin.i.data(), skin.i.size(), f.data(), f.size(), vec(b.e[B_HEAD]), cut, dense, raw(q.v), q.v.size(), q.i.data(), q.i.size());
    });
  }
  static constexpr size_t beardPoints = 8, beardIndices = 18;  // four pairs, three quads per whisker
  static void growBeard(const Body &b, const Skull &f, Part &q, bool goatee) {
    const Part &skin = b.suit[0].lod[0];
    q = Part();
    grown(q, 0, 0, [&](size_t, size_t, size_t) {
      return bloodCall<grid_hair_beard>(raw(skin.v), skin.v.size(), skin.i.data(), skin.i.size(), reinterpret_cast<const gridlock_SkinMood *>(skin.x.data()), skin.x.size(), f.data(), f.size(), vec(b.e[B_HEAD]),
                                        goatee, raw(q.v), q.v.size(), q.i.data(), q.i.size(), moods(q.x), q.x.size());
    });
  }
  // Single hairs instead of the pictures of brows and lashes; they follow every grimace of the picture's nearest point.
  static void lashes(Body &b) {
    const Part &skin = b.suit[0].lod[0];
    Part &q = b.hairs = b.brow;
    q.i.clear();  // the pictures themselves are drawn no more, their points still carry the grimaces
    grown(q, q.v.size(), q.x.size(), [&](size_t nv, size_t, size_t nx) {
      return bloodCall<grid_face_lashes>(raw(skin.v), skin.v.size(), skin.i.data(), skin.i.size(), vec(b.e[B_HEAD]), b.fem, raw(q.v), q.v.size(), nv, q.i.data(), q.i.size(), moods(q.x), q.x.size(), nx);
    });
  }
  static uint32_t hash(const Look &L) {  // the same person every time, out of what he looks like
    uint32_t h = 2166136261u;
    for (float f : {L.skin.x, L.skin.z, L.top.x, L.top.y, L.pants.x, L.pants.z, L.hair.x, L.bulk, L.baggy}) h = (h ^ (uint32_t)(f * 4096)) * 16777619u;
    return h ^ h >> 15;
  }
  int pick(const Look &L, uint32_t h) const {
    if (L.hero && !body.back().man.v.empty()) return (int)body.size() - 1;
    if (L.body >= 0 && L.body < (int)body.size()) return L.body;
    const int f = L.fem ? 5 : 0;
    const float l = dot(L.skin, {.3f, .6f, .1f});
    const bool big = L.belly > .3f || L.bulk > 1.12f;
    if (l < .36f) return f + (f ? h & 1 ? 2 : 4 : big ? 4 : 2);
    return f + (big ? 1 : h % 5 < 2 ? 3 : 0);
  }
  static const Part *find(const std::vector<Piece> &l, int id, int lod) {
    for (auto &q : l)
      if (q.id == id) return &q.lod[lod];
    return nullptr;
  }
  // One arm in first person: wrist, elbow and shoulder, the hand's frame (along the fingers, off its back, to the thumb), the fingers and the thumb.
  // bend: index to little finger, three joints each, measured from the straight hand; thumb: five points in the frame of the left hand.
  void arm(Mesh &m, const Look &L, vec3 top, int side, vec3 sh, vec3 el, vec3 wr, const Rot &h, const float bend[4][3], const vec3 thumb[5]) const {
    const uint32_t id = hash(L);
    const Body &b = body[pick(L, id)];
    const int o = B_ARM + side * B_SIDE;
    static Part own[2][2];  // the arms of this body, the sleeves of this suit
    static uint32_t have = ~0u;
    static int haveSuit = -1;
    const int suit = suitOf(L, id);
    const bool bare = suit == SU_BARE;
    if (have != id || haveSuit != suit) {
      have = id, haveSuit = suit;
      const Part *su = bare ? nullptr : find(b.suit, suit, 0);
      const Part &cloth = su ? *su : b.suit[0].lod[0];
      const float reach = bare ? 0.f : bloodCall<grid_sleeve_reach>(raw(cloth.v), cloth.v.size(), bones(b) + B_ARM + BO_FARM);  // how far down the forearm this top has cloth at all
      const float cut = bare ? -9.f : reach > .80f ? 1.03f : .50f;  // bare arm keeps skin up to the shoulder
      for (int k = 0; k < 4; k++) {
        Part &to = own[k >> 1][k & 1];
        if (bare && (k & 1)) {
          to = Part();
          continue;
        }
        const Part &from = k & 1 ? cloth : b.arm;
        to.v.resize(32768), to.i.resize(196608);
        const auto v = reinterpret_cast<gridlock_SkinVertex *>(to.v.data());
        gridlock_SkinSize n = bloodCall<grid_sleeve_cut>(raw(from.v), from.v.size(), from.i.data(), from.i.size(), bones(b) + B_ARM + (k >> 1) * B_SIDE + BO_FARM, vec(handRest(b, k >> 1).y), k >> 1, bool(k & 1), cut,
                                                         v, to.v.size(), to.i.data(), to.i.size());
        if (k & 1) n = bloodCall<grid_sleeve_fine>(&n, v, to.v.size(), to.i.data(), to.i.size());
        to.v.resize(n.v), to.i.resize(n.i);
      }
    }
    Aff M[B_ALL];
    static_assert(sizeof(Rot) == sizeof(gridlock_BodyTurn));
    const auto turned = __builtin_bit_cast(gridlock_BodyTurn, h);
    bloodCall<grid_arm_pose>(bones(b), b.bones, side, vec(sh), vec(el), vec(wr), &turned, &bend[0][0], 12, reinterpret_cast<const gridlock_DynamicsVec *>(thumb), 5, reinterpret_cast<gridlock_BodyPlace *>(M), b.bones);
    Finish pal[BS_N];
    paint(L, top, pal);
    const Gather g{b, true};
    skin(m, own[side][0], M, pal, 0, nullptr, {0, 0, 0}, 0, 0, &g);
    if (!own[side][1].i.empty()) skin(m, own[side][1], M, pal, 0, nullptr, {0, 0, 0}, 0, 0, &g);
  }
  // Where thumb and index finger meet, in the hand's own frame (as for arm()), and how far apart their bones are there.
  static const gridlock_BodyBone *bones(const Body &b) {  // where every bone begins and ends at rest, as Blood reads them
    static thread_local gridlock_BodyBone o[B_ALL];
    for (int i = 0; i < b.bones; i++) o[i] = {__builtin_bit_cast(gridlock_DynamicsVec, b.a[i]), __builtin_bit_cast(gridlock_DynamicsVec, b.e[i])};
    return o;
  }
  // How thick the flesh round the finger bones is, and the skin of the palm at rest: for fitting a hand to a thing (Viewmodel::fitHand).
  void flesh(const Body &b, int side, float thick[15], std::vector<vec3> &palm) const {
    const int o = B_ARM + side * B_SIDE;
    const vec3 back = handRest(b, side).y, x = handRest(b, side).x;
    float n[15] = {};
    for (int k = 0; k < 15; k++) thick[k] = 0;
    for (const BVtx &v : b.arm.v) {
      if (const int k = v.b[0] - (o + BO_FINGER); k >= 0 && k < 15 && v.w[0] > 150)
        thick[k] += len(projPlane(rest(v) - b.a[v.b[0]], norm(b.e[v.b[0]] - b.a[v.b[0]]))), n[k]++;
      int hold = 0;  // the hand's share: on a softly bound hand thumb and fingers have most of the palm
      for (int j = 0; j < 4; j++) hold += v.b[j] == o + BO_HAND ? v.w[j] : 0;
      const float along = dot(rest(v) - b.a[o + BO_HAND], x) / len(b.e[o + BO_HAND] - b.a[o + BO_HAND]);
      if (hold > 40 && along > .2f && along < 1 && dot(vec3{(float)v.n[0], (float)v.n[1], (float)v.n[2]}, back) < -60) palm.push_back(rest(v));
    }
    for (int k = 0; k < 15; k++) thick[k] = n[k] ? thick[k] / n[k] : .008f;
  }
  enum { SU_TEE, SU_WHITE, SU_LONG, SU_SHIRT, SU_JACKET, SU_DENIM, SU_SUIT, SU_WORK, SU_FTEE, SU_FSHORTS, SU_SKIRT, SU_SPORT, SU_BARE, SU_PIER };  // the order of ALLS
  enum { HA_AFRO, HA_BOB, HA_BOB2, HA_BRAID, HA_LONG, HA_TAIL, HA_SHORT1, HA_SHORT2, HA_SHORT3, HA_SHORT4 };                       // sorted by name
  static int suitOf(const Look &L, uint32_t h) {
    if (L.suit == SU_PIER) return SU_FTEE;
    if (L.suit >= 0) return L.suit;
    const int t = L.topT;
    if (L.fem) {
      if (L.skirt || t == 4) return SU_SKIRT;
      if (t == 0) return L.wear & WR_SHORTS ? SU_FSHORTS : L.longS ? SU_LONG : SU_FTEE;
      return t == 2 || t == 5 ? SU_JACKET : t == 3 ? SU_SHIRT : SU_LONG;
    }
    if (L.wear & WR_APRON || L.hatT == 7) return SU_WORK;
    if (t == 0) return L.longS ? (L.stripes || h & 1 ? SU_SHIRT : SU_LONG) : h & 2 ? SU_WHITE : SU_TEE;
    return t == 3 || t == 4 ? SU_SUIT : t == 5 || (t == 2 && h & 1) ? SU_JACKET : t == 2 ? SU_DENIM : SU_LONG;
  }
  static int hairOf(const Look &L, uint32_t h) {
    if (L.cut >= 0 && !L.hatT) return L.cut;
    if (L.fem) switch (L.hairT) {
        case 1: return HA_LONG;
        case 2: return HA_AFRO;
        case 3: return -1;
        case 4: return HA_TAIL;
        case 5: return h & 4 ? HA_BOB : HA_BOB2;
        case 9: return HA_BRAID;
        default: return L.hatT ? HA_TAIL : HA_SHORT3;
      }
    if (L.hatT) return -1;  // the scalp of the picture is that of short hair
    switch (L.hairT) {
      case 2: return HA_AFRO;
      case 3: return -1;
      case 7: return HA_SHORT1;
      case 8: return HA_SHORT2;
      case 6: return HA_SHORT4;
      default: return h % 3 == 0 ? HA_SHORT1 : h % 3 == 1 ? HA_SHORT2 : HA_SHORT4;
    }
  }

  // Bends the fingers of one hand: three angles for each, the thumb first. The bones of the hand must be there already.
  static Rot handRest(const Body &b, int side) {  // x along the fingers, y out of the back of the hand, z to the thumb; mirrored on the right
    const int o = B_ARM + side * B_SIDE;
    vec3 x = norm(b.e[o + BO_HAND] - b.a[o + BO_HAND]), z = norm(projPlane(b.a[o + BO_FINGER + 3] - b.a[o + BO_FINGER + 12], x));
    return {x, side ? cross(x, z) : cross(z, x), z};
  }

  void pose(const Body &b, const Skel &s, const Look &L, Aff *M, float pain = 0) const {
    static_assert(sizeof(Aff) == sizeof(gridlock_BodyPlace) && sizeof(Skel) == J_N * sizeof(gridlock_DynamicsVec));
    const gridlock_BodyPoseInput in{L.bulk, (float)L.belly, b.sole, fmodf(gTime, 2300) + hash(L) % 23, pain, bool(L.fem), L.body >= 0, L.topT == 5, bool(L.hold), L.bag > 1 && L.bag < 4, &b == &beach, street(L)};
    bloodCall<grid_body_pose>(reinterpret_cast<const gridlock_DynamicsVec *>(s.j), J_N, bones(b), b.bones, &in, reinterpret_cast<gridlock_BodyPlace *>(M), b.bones);
    if (b.bones > B_N && !L.shoeT)
      for (uint64_t q = 0; q < 2; q++) {
        const vec3 toe = s.j[q ? J_TOER : J_TOEL];
        bloodCall<grid_foot_down>(bones(b), b.bones, q, W.ground(toe.x, toe.z, s.j[q ? J_ANR : J_ANL].y + .25f).y, b.sole, reinterpret_cast<gridlock_BodyPlace *>(M), b.bones);
      }
  }

  static void magazineHand(const Body &b,const Skel &s,vec3 axis,float t,Aff *m) {
    const auto body=__builtin_bit_cast(gridlock_PedSkeleton,s);
    const auto dir=__builtin_bit_cast(gridlock_DynamicsVec,axis);
    bloodCall<grid_smg_hand>(&body,&dir,t,bones(b),b.bones,reinterpret_cast<gridlock_BodyPlace *>(m),b.bones);
  }

  // Long hair hangs from the head on a spring. Whose it is follows from where the head was a moment ago.
  struct Tress {
    vec3 at, v, x, u;
    float t = -9;
  } tresses[24];
  vec3 tress(vec3 head, vec3 face) {
    Tress *q = nullptr, *old = tresses;
    for (Tress &o : tresses) {
      if (o.t < old->t) old = &o;
      const float gone = gTime - o.t;
      if (gone >= 0 && gone < .25f && len(o.at + o.v * gone - head) < .30f && (!q || len(o.at - head) < len(q->at - head))) q = &o;
    }
    if (!q) {
      *old = Tress(), old->at = head, old->t = gTime;
      return {0, 0, 0};
    }
    const float dt = gTime - q->t;
    if (dt < 1e-4f) return q->x;  // the same moment again, from another side
    const vec3 v = lerp(q->v, (head - q->at) / dt, 1 - expf(-25 * dt));
    vec3 pull = (v - q->v) / dt * .55f + v * 1.1f;
    if (const float l = len(pull); l > 22) pull = pull * (22 / l);
    for (int i = 0; i < 4; i++) {
      q->u += (q->x * -150.f - q->u * 7.f - pull) * (dt / 4);
      q->x += q->u * (dt / 4);
      if (const float in = dot(q->x, face) - .012f; in > 0) q->x += face * -in, q->u += face * (-1.3f * std::max(0.f, dot(q->u, face)));  // it lands on his back
    }
    q->at = head, q->v = v, q->t = gTime;
    return q->x;
  }
  // Bunch the cloth at elbows, knees and cuffs. Send the amount of compression
  // and distance along the limb to the shader for the finer creases.
  struct Gather {  // whose cloth folds
    const Body &b;
    bool sleeve = false;  // a sleeve on its own, for the first person view
    bool detail = false;
  };
  // One smooth change of space for skin, eyes, brows, lashes, beard and hair. All distances are from the midpoint of the eyes.
  using Form = gridlock_FaceForm;
  static Form formOf(const Body &b, uint32_t h, float old) { return bloodCall<grid_face_form>(vec(b.e[B_HEAD]), b.fem, h, old); }
  static vec3 shaped(const Form &f, vec3 p) { return __builtin_bit_cast(vec3, bloodCall<grid_face_point>(&f, vec(p))); }
  // The head of one person at rest, with the light falling on his own features. Worked out once, then only bent. shortcut: the 64 parts of heads used last, more when
  // that many people stand within a few steps.
  struct SkinAt { vec3 p, n; };
  struct Own {
    uint32_t who = 0, used = 0;
    const Part *part = nullptr;
    std::vector<SkinAt> at;
  };
  static const Own &own(const Part &part, const Form &f) {
    // Keep the shaped parts of a street crowd hot. Bound retained vertex
    // storage even after cycling through many different close-up faces.
    static Own all[160];
    static size_t stored=0;
    constexpr size_t budget=(64u<<20)/sizeof(SkinAt);
    static uint32_t clock = 0;
    Own *o = all;
    for (Own &q : all) {
      if (q.part == &part && q.who == f.who) return q.used = ++clock, q;
      if (q.used < o->used) o = &q;
    }
    stored-=o->at.capacity();
    if(o->at.capacity()<part.v.size()) std::vector<SkinAt>(part.v.size()).swap(o->at);
    else o->at.resize(part.v.size());
    stored+=o->at.capacity();
    o->who=f.who; o->part=&part; o->used=++clock;
    while(stored>budget) {
      Own *victim=nullptr;
      for(auto &q:all) if(&q!=o && q.part && (!victim || q.used<victim->used)) victim=&q;
      if(!victim) break;
      stored-=victim->at.capacity();
      *victim=Own{};
    }
    bloodCall<grid_face_own>(raw(part.v), part.v.size(), &f, reinterpret_cast<gridlock_SkinPoint *>(o->at.data()), o->at.size());
    return *o;
  }
  // The shorts as loose cloth: which points hang together, 1 to 5 cm apart, and how far each stands off the skin.
  struct Drape {
    std::vector<uint32_t> who, group, first, next, tris, rim;
    std::vector<float> ease, fan;
    std::vector<gridlock_SkinPoint> work, flow;
  };
  static void drape(const Part &p, Vtx *out, const Body &b, const Aff *M) {
    static std::map<const Part *, Drape> all;
    const auto [it, fresh] = all.try_emplace(&p);
    Drape &d = it->second;
    if (fresh) {
      std::map<std::array<int16_t, 3>, uint32_t> at;
      std::vector<int> of(p.v.size(), -1);
      std::vector<vec3> rp, rn;
      for (size_t i = 0; i < p.v.size(); i++)
        if (const BVtx &v = p.v[i]; v.slot == BS_PANTS && !(v.pad & 4)) {  // 4: the inside of a hem stays on the skin
          const auto [q, now] = at.try_emplace({v.p[0], v.p[1], v.p[2]}, (uint32_t)rp.size());
          if (now) rp.push_back(rest(v)), rn.push_back({0, 0, 0});
          rn[q->second] += vec3{(float)v.n[0], (float)v.n[1], (float)v.n[2]};
          of[i] = (int)q->second, d.who.push_back((uint32_t)i), d.group.push_back(q->second);
        }
      std::map<std::pair<uint32_t, uint32_t>, int> edge;
      for (size_t k = 0; k + 2 < p.i.size(); k += 3) {
        const int t[3] = {of[p.i[k]], of[p.i[k + 1]], of[p.i[k + 2]]};
        if (t[0] < 0 || t[1] < 0 || t[2] < 0) continue;
        for (int j = 0; j < 3; j++) d.tris.push_back((uint32_t)t[j]), edge[std::minmax((uint32_t)t[j], (uint32_t)t[(j + 1) % 3])]++;
      }
      for (size_t k = 0; k + 2 < d.tris.size(); k += 3) {
        uint32_t *t = &d.tris[k];
        if (dot(cross(rp[t[1]] - rp[t[0]], rp[t[2]] - rp[t[0]]), rn[t[0]] + rn[t[1]] + rn[t[2]]) < 0) std::swap(t[1], t[2]);
      }
      std::vector<uint8_t> rim(rp.size(), 0);
      std::map<uint32_t, std::vector<uint32_t>> beside;
      for (const auto &[e, n] : edge)
        if (n == 1) rim[e.first] = rim[e.second] = 1, beside[e.first].push_back(e.second), beside[e.second].push_back(e.first);
      for (const auto &[g, o] : beside)
        if (o.size() == 2) d.rim.insert(d.rim.end(), {g, o[0], o[1]});
      std::map<std::array<int, 3>, std::vector<uint32_t>> cell;
      const auto of3 = [](vec3 q) { return std::array<int, 3>{(int)floorf(q.x / .05f), (int)floorf(q.y / .05f), (int)floorf(q.z / .05f)}; };
      float top = -9;
      for (uint32_t g = 0; g < rp.size(); g++) rn[g] = norm(rn[g]), cell[of3(rp[g])].push_back(g), top = std::max(top, rp[g].y);
      for (uint32_t g = 0; g < rp.size(); g++) {
        d.first.push_back((uint32_t)d.next.size());
        const vec3 n = rn[g], u = norm(cross(n, fabsf(n.y) < .8f ? vec3{0, 1, 0} : vec3{1, 0, 0})), w = cross(n, u);
        int best[8];
        float far[8];
        for (int k = 0; k < 8; k++) best[k] = -1, far[k] = 1;
        const auto c = of3(rp[g]);
        for (int x = -1; x < 2; x++)
          for (int y = -1; y < 2; y++)
            for (int z = -1; z < 2; z++)
              if (const auto f = cell.find({c[0] + x, c[1] + y, c[2] + z}); f != cell.end())
                for (uint32_t o : f->second) {
                  const vec3 q = rp[o] - rp[g];
                  const float l = len(q);
                  if (o == g || l < .012f || l > .05f || dot(rn[o], n) < .1f || rim[g]) continue;
                  const int k = (int)((atan2f(dot(q, w), dot(q, u)) + PI) / TAU * 7.99f);
                  if (const float miss = fabsf(l - .040f); miss < far[k]) far[k] = miss, best[k] = (int)o;
                }
        for (int k = 0; k < 4; k++)  // always in opposite pairs, or the cloth would creep
          if (best[k] >= 0 && best[k + 4] >= 0) d.next.push_back((uint32_t)best[k]), d.next.push_back((uint32_t)best[k + 4]);
        d.ease.push_back(std::max(rim[g] ? .0025f : .0004f, .006f * clampf((rp[g].y - top + .05f) / .035f, 0, 1)));  // the waistband stands clear of a belly that flexes under it
        // the garment already lies on the skin: it only has to bridge what the bent body pulls in
      }
      d.first.push_back((uint32_t)d.next.size());
      d.work.resize(rp.size()), d.flow.resize(rp.size()), d.fan.resize(rp.size());
    }
    if (!d.who.empty())
      bloodCall<grid_cloth_drape>(d.who.data(), d.who.size(), d.group.data(), d.group.size(), d.first.data(), d.first.size(), d.next.data(), d.next.size(), d.ease.data(), d.ease.size(), d.tris.data(), d.tris.size(), d.rim.data(), d.rim.size(),
                                  bones(b), B_N, reinterpret_cast<const gridlock_BodyPlace *>(M), B_N, d.fan.data(), d.fan.size(), fresh,
                                  d.work.data(), d.work.size(), d.flow.data(), d.flow.size(), reinterpret_cast<gridlock_SkinOut *>(out), p.v.size());
  }
  // Bends one part and writes it into a mesh. pal: what each slot is painted with; the picture goes into the parameter, the slot where the glow is otherwise.
  static void skin(Mesh &m, const Part &p, const Aff *M, const Finish *pal, float puff = 0, const Face *face = nullptr, vec3 sway = {0, 0, 0}, float crown = 0, uint8_t beard = 0, const Gather *gather = nullptr, const Form *form = nullptr, int cloth = 0, const Body *eyes = nullptr) {
    uint8_t paint[BS_N][5];
    for (int i = 0; i < BS_N; i++) {
      const Finish &f = pal[i];
      paint[i][0] = MB::b8(f.col.x), paint[i][1] = MB::b8(f.col.y), paint[i][2] = MB::b8(f.col.z);
      paint[i][3] = i == BS_HAIR || i == BS_BROW || i == BS_LASH ? M_HAIR : M_PERSON, paint[i][4] = MB::b8(f.rough);
    }
    static std::vector<vec3> moved;  // shortcut: the light still falls as on the face at rest, new normals when a grimace has to throw folds
    const bool expressive=face && !p.x.empty();
    const auto lid=face && face->w[MO_BLINK]>.65f ? bloodCall<grid_lid_contact>(face->w[MO_BLINK]) : gridlock_LidContact{};
    if (expressive) {
      float weight[MO_N];
      int active[MO_N], count=0;
      for(int k=0;k<MO_N;++k) if(face->w[k]) {
        weight[k]=(k==MO_BLINK && lid.clearance ? lid.weight : face->w[k])/4000;
        active[count++]=k;
      }
      moved.assign(p.v.size(), {0, 0, 0});
      for (const Shift &x : p.x)
        for (int j=0;j<count;j++) {
          const int k=active[j];
          moved[x.i] += vec3{(float)x.d[k][0], (float)x.d[k][1], (float)x.d[k][2]} * weight[k];
        }
    }
    const uint32_t base = (uint32_t)m.v.size();
    m.v.resize(base + p.v.size());
    Vtx *d = &m.v[base];
    const Own *his = form ? &own(p, *form) : nullptr;
    const bool looking = eyes && face && (face->lift || face->glance || face->focus > 0);
    Rot gaze[2];
    if (looking) {
      const vec3 freeDir = norm({eyes->eyeRadius, face->lift, face->glance});
      gaze[0] = gaze[1] = arc({1, 0, 0}, freeDir);
      if (face->focus > 0) {
        vec3 centre = form ? shaped(*form, eyes->eyePivot) : eyes->eyePivot;
        const float half = centre.z;
        centre.z = 0;
        const Aff &head = M[B_HEAD];
        vec3 local = flip(head.r) * (face->target - head * centre);
        const float weight = face->focus * smooth(.12f, .20f, local.x);
        if (weight > 0) {
          // Limit the shared target when a hand crosses the face. Clamping one eye alone separates the rays.
          const float reach = std::max(0.f, .36f * local.x - half);
          local.y = clampf(local.y, -.32f * local.x, .29f * local.x);
          local.z = clampf(local.z, -reach, reach);
          const float sep = half * smooth(.25f, 1.1f, local.x);  // avoid cross-eyed convergence in close-ups
          for (int i = 0; i < 2; i++) {
            const vec3 aim = norm(local + vec3{0, 0, i ? sep : -sep});
            gaze[i] = arc({1, 0, 0}, norm(lerp(freeDir, aim, weight)));
          }
        }
      }
    }
    static std::vector<SkinAt> shape;  // only where a face moves or the head has its own form; otherwise Blood reads the part as it is
    shape.clear();
    if (expressive || looking || (eyes && lid.clearance) || (face && face->detail && !eyes && !gather && !p.v.empty() && p.v.front().layer<204))
      for (const BVtx &v : p.v) {
        const size_t at = &v - p.v.data();
        SkinAt o = his ? his->at[at] : SkinAt{rest(v), {(float)v.n[0], (float)v.n[1], (float)v.n[2]}};
        if (looking && v.slot == BS_EYE) {
          // Rotate inside the socket before applying the same head shape as the eyelids.
          vec3 pivot = eyes->eyePivot;
          if (v.p[2] < 0) pivot.z = -pivot.z;
          const Rot &turnEye = gaze[v.p[2] < 0];
          o.p = pivot + turnEye * (rest(v) - pivot);
          if (form) o.p = shaped(*form, o.p);
          o.n = turnEye * o.n;
        }
        if (lid.clearance && v.slot==BS_EYE) o.p.x-=lid.clearance;
        if (expressive) o.p += moved[at];
        shape.push_back(o);
      }
    if (face && face->detail && !shape.empty() && (face->cue.smile || face->cue.round || face->cue.brow))
      bloodCall<grid_portrait_features>(raw(p.v),p.v.size(),reinterpret_cast<gridlock_SkinPoint *>(shape.data()),shape.size(),face->detail==1,&face->cue);
    static_assert(sizeof(BVtx) == sizeof(gridlock_SkinVertex) && offsetof(BVtx, w) == offsetof(gridlock_SkinVertex, w) && sizeof(Vtx) == sizeof(gridlock_SkinOut) && sizeof(SkinAt) == sizeof(gridlock_SkinPoint));
    // Rigid hair and non-expressive parts reuse Blood's shaped buffer directly.
    const auto &points=shape.empty() && his ? his->at : shape;
    const SkinAt none{};
    const gridlock_SkinStyle style{{sway.x, sway.y, sway.z}, puff, crown, beard, cloth, face && !R.lite ? int(face->dust*15+.5f) : 0,face ? face->landing : gridlock_FallPrint{}};
    // Each cloth correction reads only its own skinned point and the
    // shared pose. Finish it within that slice while both are cache-hot.
    const size_t count = p.v.size();
    if (count) {
      const bool detail=gather && gather->detail;
      const size_t slices = detail && count>=8192 ? (count>=32768 ? 16 : 4) : count < 16384 ? 1 : 4;
      auto skin = [&](size_t q) {
        const size_t start = count*q/slices, n = count*(q+1)/slices-start;
        bloodCall<grid_body_skin>(reinterpret_cast<const gridlock_SkinVertex *>(p.v.data()+start), n,
                                  reinterpret_cast<const gridlock_SkinPoint *>(points.empty() ? &none : points.data()+start), points.empty() ? 0 : n,
                                  reinterpret_cast<const gridlock_BodyPlace *>(M), B_ALL, &paint[0][0], sizeof paint, &style,
                                  reinterpret_cast<gridlock_SkinOut *>(d+start), n);
        if (gather)
          bloodCall<grid_fold_cloth>(raw(p.v)+start,n,bones(gather->b),B_N,reinterpret_cast<const gridlock_BodyPlace *>(M),B_N,
                                     face!=nullptr,gather->sleeve,detail,reinterpret_cast<gridlock_SkinOut *>(d+start),n);
      };
      if (slices == 1) skin(0);
      else {
        auto *job = &skin;
        dispatch_apply(slices, dispatch_get_global_queue(QOS_CLASS_USER_INTERACTIVE, 0), ^(size_t q) { (*job)(q); });
      }
    }
    size_t k = m.i.size();
    m.i.resize(k + p.i.size());
    for (uint16_t i : p.i) m.i[k++] = base + i;
  }
  // Where a point of the vest lies on a triangle of the shirt. Cut once for each shirt, afterwards it only moves along.
  struct Vest {
    std::vector<gridlock_WearPoint> at;
    std::vector<uint32_t> i;
  };
  // A safety vest, cut out of the shirt at rest: what lies on the trunk, a finger's breadth off it, with armholes, a neck, a hem and bands that reflect.
  static Vest sew(const Body &b, const Part &p) {
    Vest m;
    m.at.resize(65536), m.i.resize(196608);
    const gridlock_SkinSize n = bloodCall<grid_wound_vest>(raw(p.v), p.v.size(), p.i.data(), p.i.size(), vec(b.e[B_HEAD]), m.at.data(), m.at.size(), m.i.data(), m.i.size());
    m.at.resize(n.v), m.i.resize(n.i), m.at.shrink_to_fit(), m.i.shrink_to_fit();
    return m;
  }
  void vest(Mesh &m, const Body &b, const Part &p, uint32_t base) const {
    static std::map<const Part *, Vest> cut;  // the shirts are loaded once and stay where they are
    auto it = cut.find(&p);
    if (it == cut.end()) it = cut.emplace(&p, sew(b, p)).first;
    const uint32_t at = (uint32_t)m.v.size();
    for (const gridlock_WearPoint &q : it->second.at) {
      const Vtx &a = m.v[base + q.i[0]], &c = m.v[base + q.i[1]], &d = m.v[base + q.i[2]];
      Vtx v = __builtin_bit_cast(Vtx, q.v);
      v.n = norm(a.n * q.w.x + c.n * q.w.y + d.n * q.w.z);
      v.p = a.p * q.w.x + c.p * q.w.y + d.p * q.w.z + v.n * .013f;
      m.v.push_back(v);
    }
    for (uint32_t i : it->second.i) m.i.push_back(at + i);
  }
  static void place(Mesh &m, const Part &p, const mat4 &X) {  // a thing that does not bend
    const uint32_t base = (uint32_t)m.v.size();
    for (const BVtx &v : p.v)
      m.v.push_back({xform(X, vec3{(float)v.p[0], (float)v.p[1], (float)v.p[2]} / 20000.f), norm(xdir(X, vec3{(float)v.n[0], (float)v.n[1], (float)v.n[2]})), {v.uv[0] / 65535.f, v.uv[1] / 65535.f}, {255, 255, 255, 255}, {M_PERSON, 128, v.slot, v.layer}});
    for (uint16_t i : p.i) m.i.push_back(base + i);
  }
  static void paint(const Look &L, vec3 top, Finish *pal) {
    const vec3 plain{.735f, .735f, .735f};  // leaves a picture as it is
    pal[BS_SKIN] = S(L.skin * vec3{.88f, .82f, .80f}, M_SKIN, .50f);  // fair skin stays below burning out in the sun
    auto worn = [&](vec3 c) { return L.hero ? c : lerp(c, vec3{1.04f, 1, .95f} * dot(c, {.3f, .6f, .1f}), .30f) * .92f; };  // washed often: no cloth in the street is as loud as paint
    pal[BS_TOP] = S(worn(top), M_CLOTH, .9f);
    pal[BS_PANTS] = S(worn(L.pants), M_CLOTH, .9f);
    if (L.suit == SU_BARE) pal[BS_PANTS] = S({.030f, .050f, .120f}, M_CLOTH, .9f);
    pal[BS_TOP2] = S(worn(L.top2), M_CLOTH, .9f);
    pal[BS_SHOE] = S(L.shoe.x > L.shoe.z * 1.4f && L.shoeT ? vec3{.27f, .36f, .47f} : plain * .82f, M_PLAIN, .55f);  // the picture of the brown boot is a loud orange
    const float grey = dot(L.hair, {.3f, .6f, .1f});  // hair is a dull thing next to paint, and white hair still darker than paper
    pal[BS_HAIR] = S(L.hero ? L.hair * vec3{.68f, .76f, .88f} : lerp(L.hair, vec3{1.05f, 1, .93f} * grey, .42f) * std::min(1.f, lerp(.42f, .20f, sat((std::max(L.hair.x, std::max(L.hair.y, L.hair.z)) - std::min(L.hair.x, std::min(L.hair.y, L.hair.z))) * 9)) / std::max(grey, .01f)), M_CLOTH, .6f);
    pal[BS_FIXED] = S(plain, M_CLOTH, .7f);
    pal[BS_EYE] = S(plain, M_PLAIN, L.hero ? .16f : .12f);  // .16: brown eyes, whatever the picture says
    pal[BS_BROW] = S(L.hair * std::min(1.25f, .075f / std::max(dot(L.hair, {.3f, .6f, .1f}), .01f)) * 1.35f * vec3{.88f, 1, 1.08f} + vec3{.020f, .017f, .014f}, M_CLOTH, .8f);  // grey hair, darker brows
    if (L.hero) pal[BS_BROW].col = {.255f, .205f, .165f};  // human_v2/foto_film.blood, as it looks with the light that goes through
    pal[BS_LASH] = S(L.hero ? vec3{.085f, .060f, .045f} : vec3{.05f, .04f, .04f}, M_CLOTH, .8f);
  }
  // ---- bullet holes ----
  // A shot is only noted; the next picture of that person knows where every point of him is and turns it into a place on the body at rest, from where it
  // moves with him, whatever the detail he is drawn in. shortcut: the newest 48 in the whole town, more when somebody counts them.
  struct Shot {
    int who;
    vec3 at, dir;
    float t;
  };
  struct Hole {
    int who = -1;
    vec3 p, n;
    float t = 0, size = 1;
  };
  std::vector<Shot> shots;
  Hole hole[48];
  int holes = 0, who = -1;  // who: the person that is being drawn, NpcS::id
  void shot(int id, vec3 at, vec3 dir) { shots.push_back({id, at, dir, gTime}); }
  static vec3 rest(const BVtx &v) { return vec3{(float)v.p[0], (float)v.p[1], (float)v.p[2]} / 20000.f; }
  void bleed(Mesh &m, const Part &p, uint32_t base, bool show) {
    for (size_t k = 0; k < shots.size();) {
      const Shot q = shots[k];
      if (gTime-q.t>=.5f) { shots.erase(shots.begin()+k); continue; }
      if (q.who!=who) { ++k; continue; }
      const auto [in, out] = bloodCall<grid_wound_find>(raw(p.v), p.v.size(), reinterpret_cast<const gridlock_SkinOut *>(&m.v[base]), p.v.size(), vec(q.at), vec(q.dir));
      // Separate head, arms and clothing can belong to the same person.
      if (in<0 && out<0) { ++k; continue; }
      shots.erase(shots.begin()+k);
      if (in >= 0) hole[holes++ % 48] = {who, rest(p.v[in]), norm(vec3{(float)p.v[in].n[0], (float)p.v[in].n[1], (float)p.v[in].n[2]}), gTime, 1};
      if (out >= 0) hole[holes++ % 48] = {who, rest(p.v[out]), norm(vec3{(float)p.v[out].n[0], (float)p.v[out].n[1], (float)p.v[out].n[2]}), gTime, 1.35f};
    }
    for (int h = 0; show && h < std::min(holes, 48); h++) {  // too small to see from afar, but there when one walks up
      const Hole &q = hole[h];
      if (q.who != who || gTime < q.t) continue;
      bloodCall<grid_wound_fabric>(raw(p.v),p.v.size(),reinterpret_cast<gridlock_SkinOut *>(m.v.data()+base),
                                   p.v.size(),vec(q.p),gTime-q.t);
      // A dense head can produce more than 65k corners even with 16-bit
      // vertex indices. Each input triangle emits at most one triangle.
      // Keep batches triangle-aligned and reacquire the skinned vertices
      // after each insert, which may reallocate the mesh.
      static constexpr size_t batch = 3 * 21845;
      static std::vector<gridlock_SkinOut> torn(batch);
      for (size_t first = 0; first < p.i.size(); first += batch) {
        const size_t count = std::min(batch, p.i.size() - first);
        const size_t n = bloodCall<grid_wound_mark>(raw(p.v), p.v.size(), p.i.data() + first, count,
            reinterpret_cast<const gridlock_SkinOut *>(m.v.data() + base), p.v.size(),
            vec(q.p), vec(q.n), q.size, gTime - q.t, h, torn.data(), torn.size());
        const Vtx *v = reinterpret_cast<const Vtx *>(torn.data());
        for (size_t k = 0; k < n; k++) m.i.push_back((uint32_t)(m.v.size() + k));
        m.v.insert(m.v.end(), v, v + n);
      }
    }
  }
  enum SeverBit : uint8_t { SEV_HEAD = 1, SEV_ARM_L = 2, SEV_ARM_R = 4, SEV_LEG_L = 8, SEV_LEG_R = 16, SEV_WAIST = 32 };  // WAIST: everything below the belt
  uint8_t only = 0, carries = 0;  // draw() makes just this piece; carries: what is missing from it already
  static int jointOf(uint8_t bit) { return bit == SEV_HEAD ? J_NECK : bit == SEV_ARM_L ? J_ELL : bit == SEV_ARM_R ? J_ELR : bit == SEV_LEG_L ? J_KNL : bit == SEV_LEG_R ? J_KNR : J_PELVIS; }
  static void bonesOf(uint8_t bit, bool *in) {
    std::fill(in, in + B_ALL, false);
    if (bit == SEV_HEAD) in[B_HEAD] = true;
    if (bit == SEV_WAIST) in[B_PELVIS] = true;
    for (int q = 0; q < 2; q++) {
      bool *o = in + B_ARM + q * B_SIDE;
      if (bit == (q ? SEV_ARM_R : SEV_ARM_L)) {
        o[BO_FARM] = o[BO_FARM2] = o[BO_HAND] = true;
        for (int f = 0; f < 15; f++) o[BO_FINGER + f] = true;
      }
      if (bit == SEV_WAIST) o[BO_THIGH] = in[B_N + 2 + q] = true;
      if (bit == SEV_WAIST || bit == (q ? SEV_LEG_R : SEV_LEG_L)) o[BO_SHIN] = o[BO_FOOT] = o[BO_TOE] = true;
    }
  }
  // One piece of somebody, in the clothes he has on, as a mesh about its own middle: c where that was, h half its size.
  bool piece(const Skel &s, const Look &L, uint8_t bit, uint8_t mask, Mesh &out, vec3 &c, vec3 &h) {
    out.clear();
    static Mesh all;
    all.clear();
    MB mb(&all);
    only = bit, carries = mask & ~bit;
    const int w = who;
    who = -1;
    const bool ok = draw(mb, s, L, L.top * std::min(1.f, .62f / std::max(L.top.x, std::max(L.top.y, L.top.z))), 0, Face{});
    only = carries = 0, who = w;
    if (!ok) return false;
    std::vector<int> to(all.v.size(), -1);
    vec3 lo{1e9f, 1e9f, 1e9f}, hi = -lo;
    for (size_t k = 0; k + 2 < all.i.size(); k += 3) {
      const uint32_t *t = &all.i[k];
      if (len(cross(all.v[t[1]].p - all.v[t[0]].p, all.v[t[2]].p - all.v[t[0]].p)) < 1e-9f) continue;  // the rest of him, shrunk to a point
      for (int q = 0; q < 3; q++) {
        int &n = to[t[q]];
        if (n < 0) {
          n = (int)out.v.size();
          out.v.push_back(all.v[t[q]]);
          const vec3 p = all.v[t[q]].p;
          lo = {std::min(lo.x, p.x), std::min(lo.y, p.y), std::min(lo.z, p.z)}, hi = {std::max(hi.x, p.x), std::max(hi.y, p.y), std::max(hi.z, p.z)};
        }
        out.i.push_back(n);
      }
    }
    if (out.i.empty()) return false;
    c = (lo + hi) * .5f, h = (hi - lo) * .5f;
    for (Vtx &v : out.v) v.p -= c;
    return true;
  }
  struct SeverRec {
    int who = -1;
    uint8_t mask = 0;
  };
  static const int SEV_N = 64;
  SeverRec sevs[SEV_N];
  int sevAt = 0;
  void clearSevers() {
    for (auto &e : sevs) e = {};
    sevAt = 0;
  }
  void sever(int w, uint8_t bit) {
    if (w < 0 || !bit) return;
    for (auto &e : sevs)
      if (e.who == w) {
        e.mask |= bit;
        return;
      }
    sevs[sevAt++ % SEV_N] = {w, bit};
  }
  uint8_t severedMask(int w) const {
    if (w < 0) return 0;
    for (const auto &e : sevs)
      if (e.who == w) return e.mask;
    return 0;
  }
  // What the cloth of the top is patterned with: 0 plain, 1 stripes, 2 checked flannel, 3 flowers, 4 camouflage, 5 pinstripe, 6 flecked yarn. The shader weaves it (slot, upper three bits).
  static int clothOf(const Look &L, int suit, uint32_t h) {
    if (L.wear || L.body >= 0 || L.suit >= 0 || L.stripes || L.hatT == 5) return 0;  // a hood is cut from the same cloth as the rest, and it has no pattern
     // uniforms, those with a part to play, tracksuits
    const int k = (h >> 9) % 100;
    switch (suit) {
      case SU_TEE:
      case SU_FTEE:
      case SU_FSHORTS: return k < 18 ? 1 : k < 36 ? 3 : k < 46 ? 4 : k < 66 ? 6 : 0;
      case SU_SHIRT: return k < 42 ? 2 : k < 76 ? 3 : 0;
      case SU_LONG: return k < 20 ? 1 : k < 30 ? 4 : k < 60 ? 6 : 0;
      case SU_SUIT: return k < 34 ? 5 : k < 58 ? 6 : 0;
    }
    return 0;
  }
  // Where he came apart: torn wet flesh round the end of a bone, a ragged edge of skin and strands hanging from it. out: away from the piece.
  static void stump(MB &mb, vec3 o, vec3 out, uint8_t bit, bool far_) {
    static std::vector<gridlock_SkinOut> v(2048);
    static std::vector<uint32_t> ix(8192);
    const gridlock_SkinSize n = bloodCall<grid_wound_stump>(vec(o), vec(out), bit, far_, v.data(), v.size(), ix.data(), ix.size());
    const uint32_t at = (uint32_t)mb.out->v.size();
    const Vtx *p = reinterpret_cast<const Vtx *>(v.data());
    mb.out->v.insert(mb.out->v.end(), p, p + n.v);
    for (size_t k = 0; k < n.i; k++) mb.out->i.push_back(at + ix[k]);
  }
  // The clothes of the one he plays, with four times the triangles.
  static const Part &tailored(const Part &p) {
    static std::map<const Part *, Part> all;
    const auto [at, fresh] = all.try_emplace(&p, p);
    Part &q = at->second;
    if (fresh && p.v.size() + p.i.size() < 65536) {  // no more new points than edges, and those still fit an index
      gridlock_SkinSize n{p.v.size(), p.i.size(), 0};
      q.v.resize(p.v.size() + p.i.size()), q.i.resize(p.i.size() * 4);
      n = bloodCall<grid_sleeve_fine>(&n, reinterpret_cast<gridlock_SkinVertex *>(q.v.data()), q.v.size(), q.i.data(), q.i.size());
      q.v.resize(n.v), q.i.resize(n.i);
    }
    return q;
  }
  bool draw(MB &mb, const Skel &s, const Look &L, vec3 top, int lod, Face expression, const Part **outfit = nullptr) {
    if (body.empty()) return false;
    const uint32_t h = hash(L);
    const bool civilian = street(L);
    const int normalBody = civilian ? (L.fem ? 5 : int(body.size()) - 1) : pick(L, h);
    const bool pier = civilian && L.fem && L.suit == SU_PIER;
    const bool studio = L.fem && L.suit == SU_BARE && !beachParts.empty();
    const Body &b = studio ? beach : body[normalBody];
    Aff M[B_ALL]{}, native[B_ALL]{};
    const bool fitted = civilian && L.fem;
    const float pain=std::max(expression.w[MO_PAIN], expression.w[MO_FEAR] * .5f);
    pose(b,s,L,M,pain);
    if (expression.smgLoad>0) magazineHand(b,s,expression.longAxis,expression.smgLoad,M);
    if(fitted) pose(beach,s,L,native,pain);
    headX = frame(M[B_HEAD].r.x, M[B_HEAD].r.y, M[B_HEAD].r.z, M[B_HEAD] * b.e[B_HEAD]), headOf = normalBody;
    const uint8_t sev = only ? carries : severedMask(who);
    bool in[B_ALL];
    auto collapse = [&](uint8_t bit, bool rest) {  // everything beyond (or on this side of) a joint shrinks to a point in it
      bonesOf(bit, in);
      for (int i = 0; i < B_ALL; i++)
        if (in[i] != rest) M[i].r = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, M[i].t = s.j[jointOf(bit)];
      if (fitted) for (int i=0;i<B_N;++i) if(in[i]!=rest) native[i]=M[i];
    };
    for (int k = 0; k < 6; k++)
      if (sev >> k & 1) collapse(1 << k, false);
    if (only) collapse(only, true);
    if (L.hero && !lod)
      if (const int k = gHeroN++; k < 4) gHeroAt[k] = s.j[J_PELVIS];
    Finish pal[BS_N];
    paint(L, top, pal);
    if (civilian) pal[BS_SKIN] = S(L.skin * vec3{.88f,.82f,.80f}, M_SKIN, 1.f);
    // Keep the compact hair shadow stream when changing outfit. Trimmed
    // head and arms use their own indices. Other families stay separate.
    auto actorRange=[&](const Part &q,uint32_t first) {
      auto &out=*mb.out;
      const auto end=out.i.size();
      if(q.i.empty()) return;
      out.uniformParts.push_back({end-q.i.size(),end});
      const auto &ix=q.caster.empty()?q.i:q.caster;
      auto off=out.actorSun.size();
      out.actorSun.resize(off+ix.size());
      for(size_t j=0;j<ix.size();j++)out.actorSun[off+j]=first+ix[j];
      out.actorCorners+=q.i.size();
    };
    if ((studio || pier) && !lod) expression.w[MO_BLINK] = bloodCall<grid_portrait_lid>(
          expression.w[MO_BLINK], expression.lift, expression.w[MO_FEAR], expression.w[MO_PAIN], expression.w[MO_DEAD]);
    if (studio) {
      const Face *face = lod == 0 ? &expression : nullptr;
      const vec3 sway = lod < 2 ? tress(s.j[J_HEAD], norm(flat(s.j[J_LOOK]-s.j[J_HEAD]))) : vec3{};
      // Choose the groom independently so reducing hair density never
      // swaps a close face for the unanimated distance mesh.
      const float distance = len(s.j[J_HEAD] - eye);
      const auto groom = bloodCall<grid_ponytail_lod>(distance, gPixel, R.grade, R.lite, lod);
      const bool fineLocks = groom == 0 && !beachLocks.empty();
      const bool lightLocks = lod == 0 && groom == 2;
      auto emit = [&](const Part &q) {
        const int layer = q.v.front().layer;
        const bool tissue = layer == 204 || layer == 205;
        const uint32_t first = (uint32_t)mb.out->v.size();
        const bool moving = layer == 208 || (!q.x.empty() && face && std::any_of(
            expression.w, expression.w + MO_N, [](float v){ return fabsf(v) > .0001f; }));
        const bool tail = layer >= 209 && layer <= 212;
        skin(*mb.out, q, M, pal, 0, moving ? face : nullptr, sway, tail ? b.e[B_HEAD].y-.055f : 0, 0, nullptr, nullptr, 0, &b);
        if(q.oneFamily) actorRange(q,first);
        if (tissue && who >= 0 && (holes || !shots.empty())) bleed(*mb.out, q, first, lod < 2);
      };
      auto hair = [](const Part &q) {
        const int layer = q.v.front().layer;
        return layer >= 209 && layer <= 212;
      };
      for (const Part &q : (lod > 0 ? beachFar : beachParts))
        if (!(fineLocks || lightLocks) || !hair(q)) emit(q);
      if (fineLocks) for (const Part &q : beachLocks) emit(q);
      if (lightLocks) for (const Part &q : beachFar) if (hair(q)) emit(q);
      return true;
    }
    const auto &wardrobe = fitted ? streetSuits : b.suit;
    const Part *su = find(wardrobe, suitOf(L, h), lod), *ha = find(b.hair, hairOf(L, h), lod);
    const float away = len(s.j[J_HEAD] - eye);
    const float detailRange = L.hero && !R.lite ? 7.f : 3.5f;
    const bool near = !lod && away < detailRange;
    if (near)
      for (const Piece &q : b.hair)
        if (q.id == hairOf(L, h) && !q.fine.i.empty()) ha = &q.fine;
    const float sh = dot(L.shoe, {.33f, .33f, .33f});
    const uint32_t at = (uint32_t)mb.out->v.size();
    const bool bare = L.suit == SU_BARE && !b.bare.v.empty();
    const bool head = only ? only == SEV_HEAD : !(sev & SEV_HEAD);
    const int level = civilian ? (lod ? 3 : near || (!R.lite && away<8.6f) ? 1 : 2) : (near ? 0 : lod + 1);
    const Part &sewn = bare ? bareAt(b, near ? 0 : lod + 1) : su ? *su : wardrobe[0].lod[lod], &cloth = (near && L.hero || pier && !lod && away<6.f) && !bare ? tailored(sewn) : sewn,
               &worn = b.man.v.empty() || bare ? cloth : dressed(b, cloth, level, civilian);
    if (outfit) *outfit = &worn;
    if(!lod && (pier || L.hero)) {
      expression.detail=pier?1:2;
      if(pier) expression.w[MO_TALK]*=1.48f;
      const float lid=expression.w[MO_BLINK];
      expression.w[MO_BLINK]=lid+(1-lid)*expression.cue.lid;
    }
    const Face *face=lod==0 ? &expression : nullptr;
    const Gather gather{b,false,!R.lite && !lod && away<9.f};
    const float hi_ = std::max({L.hair.x, L.hair.y, L.hair.z}), old = hi_ > .12f && hi_ - std::min({L.hair.x, L.hair.y, L.hair.z}) < hi_ * .2f;  // grey hair
    const auto person = __builtin_bit_cast(gridlock_PedLook,L);
    const uint32_t portrait = civilian ? bloodCall<grid_ped_portrait_key>(&person) : h;
    const Form mine = formOf(b, portrait, old);
    const Form *form = lod<2 && !pier && (civilian || (L.body<0 && b.man.v.empty())) ? &mine : nullptr;
    if (!expression.w[MO_DEAD]) expression.w[MO_BLINK] = std::max(expression.w[MO_BLINK], L.hero ? .162f : form ? mine.lid * .35f : .02f);  // nobody at ease holds his eyes wide open
    // Six shades of each style, fitted into the skin's existing beard byte.
    const int style = L.fem ? 0 : L.beard == 2 ? 19 : L.beard == 1 ? 5 : L.beard == 3 ? 12 : 0;
    const int shade = old ? 4 + (hi_ > .38f) : (int)clampf((pal[BS_HAIR].col.x - .055f) * 11.f, 0.f, 3.f);
    const uint8_t beardCode = style ? style + shade : 0;
    const int suit = su ? suitOf(L,h) : wardrobe.front().id;
    skin(*mb.out,worn,M,pal,L.topT==5 ? .014f : 0,fitted && !pier ? nullptr : face,{},0,beardCode,
         lod<2 ? &gather : nullptr,fitted ? nullptr : form,clothOf(L,suit,h),&b);
    const Form features=fitted ? formOf(beach,portrait,old) : Form{};
    if (fitted) {
      const bool detailed = !lod && away < (pier ? (R.lite?3.2f:6.f) : R.lite ? 1.55f : 2.45f);
      const int tier = detailed ? 0 : lod==2 ? 2 : 1;
      const int limb = lod==2 ? 2 : lod || away>(R.lite ? 3.f : 5.5f) ? 1 : 0;
      const int headTier=tier==1 && (lod || away>(R.lite?4.f:8.6f)) ? 3 : tier;
      auto emit = [&](const Part &q,bool facial,bool eyes=false) {
        const auto first = (uint32_t)mb.out->v.size();
        skin(*mb.out,q,native,pal,0,facial ? face : nullptr,{},0,0,nullptr,
             facial && form ? &features : nullptr,0,eyes ? &beach : nullptr);
        if(pier) actorRange(q,first);
        if (who>=0 && (holes || !shots.empty())) bleed(*mb.out,q,first,lod<2);
      };
      if (head) {
        emit(pier ? pierHead[headTier] : streetHead[suit==SU_SKIRT][headTier],true);
        emit(eyesPier[tier],true,true);
        if (pier && detailed) emit(pierBite,true);
      }
      emit(pier && detailed ? pierArms : streetArms[suit==SU_FTEE || suit==SU_FSHORTS || suit==SU_SPORT][limb],false);
      emit(streetLegs[suit==SU_SKIRT ? 2 : suit==SU_FSHORTS][limb],false);
      if (suit==SU_SPORT) emit(midriff[limb],false);
    }
    if (bare && !lod) {
      const float tension = expression.effort < 0 ? .34f : .22f + .38f * expression.effort;
      const float breath = expression.effort < 0 ? sinf(gTime * 1.55f + h % 7) : expression.breath;
      bloodCall<grid_muscle_flex>(raw(worn.v), worn.v.size(), bones(b), B_N, reinterpret_cast<const gridlock_BodyPlace *>(M), B_N, std::min(1.f, tension + expression.w[MO_PAIN] + .6f * expression.w[MO_ANGER]),
                                  expression.w[MO_DEAD] ? 0.f : breath, reinterpret_cast<gridlock_SkinOut *>(&mb.out->v[at]), worn.v.size());
    }
    const auto bend = [&](int k, const Part &p, size_t from) {  // belly, seat and thigh give way as in the reference
      if (!b.hip[k].empty())
        bloodCall<grid_hip_shape>(b.hip[k].data(), b.hip[k].size(), raw(p.v), p.v.size(), bones(b), B_N, reinterpret_cast<const gridlock_BodyPlace *>(M), B_ALL, reinterpret_cast<gridlock_SkinOut *>(&mb.out->v[from]), p.v.size());
    };
    if (bare) bend(0, worn, at);
    if (bare && !only && !b.shorts.i.empty()) {
      const size_t on = mb.out->v.size();
      skin(*mb.out, b.shorts, M, pal, 0, nullptr, {0, 0, 0}, 0, 0, nullptr, form);
      bend(1, b.shorts, on);
      if (near) drape(b.shorts, &mb.out->v[on], b, M);
    }
    if (L.wear & WR_VEST && lod < 2 && !only) vest(*mb.out, b, worn, at);
    if (who >= 0 && (holes || !shots.empty())) bleed(*mb.out, worn, at, lod < 2);
    if (!bare && (only ? only >= SEV_LEG_L : !(sev & SEV_WAIST) && (sev & (SEV_LEG_L | SEV_LEG_R)) != (SEV_LEG_L | SEV_LEG_R))) {
      const auto &shoes=b.shoe[L.shoeT ? (L.shoe.x>L.shoe.z*1.4f ? 0 : 1) : sh<.3f ? 1 : L.shoe.z>L.shoe.x*1.2f ? 3 : 2].lod;
      // Some boot sets omit the far mesh entirely. Keep their small middle
      // tier instead of leaving a gap between the trouser hem and the ground.
      int shoeTier=lod;
      if(civilian) while(shoeTier && shoes[shoeTier].i.empty()) --shoeTier;
      skin(*mb.out,shoes[shoeTier],M,pal);
    }
    // A zoomed or high resolution close-up can resolve hair beyond three
    // metres. Keep the low tier budget and cap the reach for distant actors.
    const bool fineHead = !mb.shadowOnly && L.hero && !lod && (away < (R.lite ? 1.35f : 3.f) ||
        (R.grade >= 2 && away < 4.5f && gDetailPixel > 0 && gDetailPixel * away < .00086f));
    // The old braid fringe cuts through the Pier forehead. Use the tied
    // Pier groom for both tied styles, at all distances, including hats.
    const int cut=hairOf(L,h);
    const int hairTier=lod==2 ? 2 : lod || away>(R.lite?3.f:5.f) ? 1 : 0;
    if (pier && head) {
      const auto groom=bloodCall<grid_ponytail_lod>(away,gPixel,R.grade,R.lite,lod);
      const auto sway=lod<2 ? tress(s.j[J_HEAD],norm(flat(s.j[J_LOOK]-s.j[J_HEAD]))) : vec3{};
      auto locks=[&](const Part &q) {
        const int l=q.v.front().layer;
        const bool tail=l>=209 && l<=212;
        if(tail || (l>=213 && l<=215)){
          const uint32_t first=mb.out->v.size();
          skin(*mb.out,q,native,pal,0,nullptr,sway,tail ? beach.e[B_HEAD].y-.055f : 0);
          if(q.oneFamily) actorRange(q,first);
        }
      };
      const bool fine=groom==0 && !beachLocks.empty();
      for(const auto &q:groom==2 ? beachFar : beachParts)
        if(!fine || q.v.front().layer>=213) locks(q);
      if(fine) for(const auto &q:beachLocks) locks(q);
    } else if (fitted && head && (cut==HA_TAIL || cut==HA_BRAID) && !pony[hairTier].i.empty()) {
      skin(*mb.out, pony[hairTier], native, pal, 0, nullptr, lod<2 ? tress(s.j[J_HEAD],norm(flat(s.j[J_LOOK]-s.j[J_HEAD]))) : vec3{},
           beach.e[B_HEAD].y-.055f,0,nullptr,form ? &features : nullptr);
    } else if (ha && head) {
      const bool every = fineHead && !gHairRaw.v.empty();
      if (every)
        if (const int k = gHairN++; k < 4) {
          const Aff &a = M[B_HEAD];
          HairAt &q = gHair[k];
          q.x = mat4();
          const vec3 c[4] = {a.r.x, a.r.y, a.r.z, a.t};
          for (int i = 0; i < 4; i++) q.x.m[i * 4] = c[i].x, q.x.m[i * 4 + 1] = c[i].y, q.x.m[i * 4 + 2] = c[i].z;
          const vec3 h = pal[BS_HAIR].col;
          q.col = vec3{powf(h.x, 2.2f), powf(h.y, 2.2f), powf(h.z, 2.2f)} * 2.9f, q.px = gPixel * away;
        }
      if (near && away < 4.f && !every && !b.cap.i.empty()) skin(*mb.out, b.cap, M, pal, 0, nullptr, {0, 0, 0}, 0, 0, nullptr, form);
      if (lod < 2 && !every && !b.crop.i.empty()) skin(*mb.out, b.crop, M, pal, 0, nullptr, {0, 0, 0}, 0, 0, nullptr, form);
      if (!every) skin(*mb.out, *ha, M, pal, 0, nullptr, lod < 2 ? tress(s.j[J_HEAD], norm(flat(s.j[J_LOOK] - s.j[J_HEAD]))) : vec3{0, 0, 0}, lod < 2 && L.fem ? b.e[B_HEAD].y + .05f : 0, 0, nullptr, form);
    }
    if (!lod && head && !(civilian && L.fem)) skin(*mb.out, near ? b.hairs : b.brow, M, pal, 0, face, {0, 0, 0}, 0, 0, nullptr, form);
    if (fineHead && head && !b.stubble.i.empty()) skin(*mb.out, b.stubble, M, pal, 0, face, {0, 0, 0}, 0, 0, nullptr, form);
    if (near && away < 4.f && bare && !only && !b.fuzz.i.empty()) {
      const size_t on = mb.out->v.size();
      skin(*mb.out, b.fuzz, M, pal, 0, nullptr, {0, 0, 0}, 0, 0, nullptr, form);
      bend(2, b.fuzz, on);
    }
    pal[BS_HAIR].col = pal[BS_HAIR].col * 1.02f + vec3{.024f, .021f, .017f};  // a beard is a shade lighter than the hair of the head
    if (near && head && !L.fem && L.body < 0 && (L.beard == 1 || L.beard == 2)) {
      const Part &beard = b.beard[L.beard == 1];
      const size_t start = mb.out->v.size();
      skin(*mb.out, beard, M, pal, 0, nullptr, {0, 0, 0}, 0, 0, nullptr, form);
      const float fade = smooth(.65f, 1.f, len(s.j[J_HEAD] - eye) / detailRange);
      if (fade > 0) {
        // Shorten the silhouette continuously. Each ribbon contracts into its own follicle
        // before it leaves the index buffer, even if the camera is zoomed in.
        const size_t total = beard.i.size() / beardIndices;
        const float left = 1.25f * (1 - fade * fade);
        const size_t keep = std::min(total, (size_t)(left * total));
        mb.out->i.resize(mb.out->i.size() - (total - keep) * beardIndices);
        mb.out->v.resize(start + keep * beardPoints);
        for (size_t i = 0; i < keep; i++) {
          Vtx *v = mb.out->v.data() + start + i * beardPoints;
          const vec3 root = (v[0].p + v[1].p) * .5f;
          const float extent = (1 - .54f * fade) * smooth(0, .25f, left - (i + .5f) / total);
          for (size_t j = 0; j < beardPoints; j++) v[j].p = lerp(root, v[j].p, extent);
        }
      }
      // The strands follow their follicles as the jaw opens. Blinks leave them still.
      if (expression.w[MO_FEAR] || expression.w[MO_PAIN] || expression.w[MO_ANGER] || expression.w[MO_DEAD] || expression.w[MO_TALK])
        for (const Shift &x : beard.x) {
          if (start + x.i >= mb.out->v.size()) break;
          vec3 d = {};
          for (int k = 0; k < MO_N; k++)
            if (expression.w[k] && k != MO_BLINK) d += vec3{(float)x.d[k][0], (float)x.d[k][1], (float)x.d[k][2]} * (expression.w[k] / 4000);
          d = M[B_HEAD].r * d;
          for (size_t j = 0; j < beardPoints; j++) mb.out->v[start + x.i + j].p += d;
        }
    }
    if ((sev | only) && lod < 2)  // raw flesh with the bone in it where he came apart
      for (int k = 0; k < 6; k++) {
        const uint8_t bit = 1 << k;
        const bool leg = bit == SEV_LEG_L || bit == SEV_LEG_R;
        if (only ? bit != only && !(only == SEV_WAIST && leg && carries & bit) : !(sev & bit) || (leg && sev & SEV_WAIST)) continue;
        static const int NEXT[6] = {J_HEAD, J_HAL, J_HAR, J_ANL, J_ANR, J_KNL}, BEFORE[6] = {J_CHEST, J_SHL, J_SHR, J_HIPL, J_HIPR, J_CHEST};
        const vec3 o = s.j[jointOf(bit)];
        stump(mb, bit == SEV_WAIST && bit != only ? o + norm(s.j[J_CHEST] - o) * .065f : o, bit == only ? norm(s.j[BEFORE[k]] - o) : bit == SEV_WAIST ? norm(o - s.j[J_CHEST]) : norm(s.j[NEXT[k]] - o), bit, bit == only);
      }
    return true;
  }
};
static Bodies gBodies;
// A weathered board along x with rounded edges, cut from the timber in the lower right of picture 47. row 0..1: which piece of it.
static bool placeBoard(Mesh &m, const mat4 &X, vec3 c, vec3 h, float row) {
  if (gBodies.prop.empty()) return false;
  const float r = std::min(h.y, h.z) * .45f, v0 = .53f + .42f * row;
  vec2 ring[12], nr[12];
  for (int q = 0; q < 4; q++)
    for (int i = 0; i < 3; i++) {
      const float a = (q + i * .5f) * PI * .5f, sy = q < 2 ? 1.f : -1.f, sz = q == 0 || q == 3 ? 1.f : -1.f;
      nr[q * 3 + i] = {sinf(a), cosf(a)};  // y, z
      ring[q * 3 + i] = {sy * (h.y - r) + r * sinf(a), sz * (h.z - r) + r * cosf(a)};
    }
  auto put = [&](vec3 p, vec3 n, vec2 uv) { m.v.push_back({xform(X, c + p), norm(xdir(X, n)), uv, {255, 255, 255, 255}, {M_PERSON, 128, BS_GUN, 47}}); };
  const uint32_t b = (uint32_t)m.v.size();
  for (float s : {-1.f, 1.f})
    for (int i = 0; i <= 12; i++) put({s * h.x, ring[i % 12].x, ring[i % 12].y}, {0, nr[i % 12].x, nr[i % 12].y}, {.75f + s * .23f, v0 + .028f * fabsf(i / 6.f - 1)});
  for (uint32_t i = 0; i < 12; i++) for (uint32_t k : {i, i + 1, i + 14, i, i + 14, i + 13}) m.i.push_back(b + k);
  for (float s : {-1.f, 1.f}) {
    const uint32_t e = (uint32_t)m.v.size();
    for (int i = 0; i < 12; i++) put({s * h.x, ring[i].x, ring[i].y}, {s, 0, 0}, {.52f + ring[i].x * .2f, v0 + ring[i].y * .2f});
    for (uint32_t i = 1; i < 11; i++) for (uint32_t k : {0u, i, i + 1}) m.i.push_back(e + k);
  }
  return true;
}
static bool placeThing(Mesh &m, int part, const mat4 &X, float size) {
  if (part >= (int)gBodies.prop.size()) return false;
  const size_t n = m.v.size();
  Bodies::place(m, gBodies.prop[part], mat4());
  for (size_t i = n; i < m.v.size(); i++) m.v[i].p = xform(X, m.v[i].p * size), m.v[i].n = xdir(X, m.v[i].n);
  return true;
}
