// ============================================================================
//  Light inside the rooms he can walk into, worked out once.
//     While a room is being furnished, MB::rec notes every box as something that
//     casts a shadow and every glowing one as a lamp. A grid of 64 x 32 x 28
//     points then learns what the lamps and the windows send there, from which
//     side, with one bounce. The shader reads it in ambient() (renderer.h).
//     The lamps and the daylight are kept apart, so it holds at any hour.
// ============================================================================
struct Rooms {
  static const int X = 64, Y = 32, Z = 28, N = X * Y * Z, MAX = Renderer::ROOMS - 1, RAYS = 64;
  struct Lamp {
    vec3 p, h, c;  // middle, half size, colour
    float w;       // how strong
  };
  struct Room : RoomRec {
    vec3 lo, size, open0, open1;  // daylight comes in where a ray leaves the room through this box
    std::vector<uint8_t> px;
    std::vector<uint8_t> full;
    std::vector<vec4> lit[3];  // lamps, daylight: xyz the side it comes from, w how much; the lamps' colour, times w
    std::atomic<int> state{0};  // 0 furnished, 1 being worked out, 2 done, 3 on the graphics card
    static int at(int x, int y, int z) { return (z * Y + y) * X + x; }
    void fill() {
      full.assign(N, 0);
      const vec3 k{X / size.x, Y / size.y, Z / size.z};
      for (const auto &b : boxes) {
        const vec3 a = (b.first - lo) * k, c = (b.second - lo) * k;
        auto span = [](float u, float v, int n, int &i, int &j) {  // cells whose middle it covers, or the one it is thinner than
          i = (int)ceilf(u - .5f), j = (int)floorf(v - .5f);
          if (j < i) i = j = (int)floorf((u + v) * .5f);
          i = std::max(i, 0), j = std::min(j, n - 1);
        };
        int x0, x1, y0, y1, z0, z1;
        span(a.x, c.x, X, x0, x1), span(a.y, c.y, Y, y0, y1), span(a.z, c.z, Z, z0, z1);
        for (int z = z0; z <= z1; z++)
          for (int y = y0; y <= y1; y++)
            for (int x = x0; x <= x1; x++) full[at(x, y, z)] = 1;
      }
    }
    // From o along d, both in cells. 0 nothing up to `far`, 1 something in the way, 2 left the room. at: the last free cell, n: the face it met.
    int hit(vec3 o, vec3 d, float far, vec3 &where, int &last, vec3 &n) const {
      int c[3] = {(int)o.x, (int)o.y, (int)o.z};
      const int top[3] = {X, Y, Z};
      const float D[3] = {d.x, d.y, d.z}, O[3] = {o.x, o.y, o.z};
      float t[3], inv[3];
      int st[3];
      for (int i = 0; i < 3; i++) {
        inv[i] = fabsf(D[i]) > 1e-6f ? 1 / fabsf(D[i]) : 1e9f;
        st[i] = D[i] > 0 ? 1 : -1;
        t[i] = (D[i] > 0 ? c[i] + 1 - O[i] : O[i] - c[i]) * inv[i];
      }
      last = at(c[0], c[1], c[2]);
      for (;;) {
        const int a = t[0] < t[1] ? (t[0] < t[2] ? 0 : 2) : (t[1] < t[2] ? 1 : 2);
        if (t[a] >= far) return 0;
        const float now = t[a];
        c[a] += st[a], t[a] += inv[a];
        n = {a == 0 ? (float)-st[0] : 0, a == 1 ? (float)-st[1] : 0, a == 2 ? (float)-st[2] : 0};
        if (c[a] < 0 || c[a] >= top[a]) return where = o + d * now, 2;
        const int k = at(c[0], c[1], c[2]);
        if (full[k]) return where = o + d * now, 1;
        last = k;
      }
    }
    static float facing(vec4 l, vec3 n) { return std::max(0.f, l.w + 2 * (l.x * n.x + l.y * n.y + l.z * n.z)); }
    static void hue(vec4 &e, vec3 col, float c) { e.x += col.x * c, e.y += col.y * c, e.z += col.z * c, e.w += c; }
    void bake() {
      fill();
      for (auto &l : lit) l.assign(N, vec4{0, 0, 0, 0});
      const vec3 k{X / size.x, Y / size.y, Z / size.z}, cell{size.x / X, size.y / Y, size.z / Z};
      std::vector<Lamp> lamps;
      for (const auto &g : glows) {
        const float a = 4 * std::max(g.h.x * g.h.z, std::max(g.h.x * g.h.y, g.h.y * g.h.z)), w = g.power * a;
        lamps.push_back({g.p, g.h, g.col, w});
      }
      vec3 w, n;
      int last;
      for (int z = 0; z < Z; z++)  // straight from the lamps
        for (int y = 0; y < Y; y++)
          for (int x = 0; x < X; x++) {
            const int i = at(x, y, z);
            if (full[i]) continue;
            const vec3 o{x + .5f, y + .5f, z + .5f}, p = lo + o * cell;
            vec4 &e = lit[0][i];
            for (const Lamp &l : lamps)
              for (int s = -1; s < 2; s++) {
                const vec3 q = l.p + (l.h.x >= l.h.z ? vec3{l.h.x * s * .7f, 0, 0} : vec3{0, 0, l.h.z * s * .7f}) - vec3{0, l.h.y + .06f, 0}, d = q - p;
                const float r2 = dot(d, d), r = sqrtf(r2) + 1e-4f;
                const vec3 dir = d * (1 / r), g = (q - lo) * k - o;
                const float reach = len(g);
                if (reach > .5f && hit(o, g * (1 / reach), reach - .5f, w, last, n)) continue;
                const float c = l.w * 6.f * std::max(.18f, dir.y) / (r2 + .12f) / 3;
                e.w += c * .25f, e.x += dir.x * c * .25f, e.y += dir.y * c * .25f, e.z += dir.z * c * .25f;
                hue(lit[2][i], l.c, c * .25f);
              }
          }
      const std::vector<vec4> first = lit[0], hues = lit[2];
      for (int z = 0; z < Z; z++)
        for (int y = 0; y < Y; y++)
          for (int x = 0; x < X; x++) {
            const int i = at(x, y, z);
            if (full[i]) continue;
            const float turn = ((x * 7 + y * 13 + z * 5) & 15) * .39f;
            for (int j = 0; j < RAYS; j++) {
              const float u = 1 - (j + .5f) * 2 / RAYS, r = sqrtf(1 - u * u), a = j * 2.399963f + turn;
              const vec3 dir{r * cosf(a), u, r * sinf(a)}, g = dir * k;
              const int what = hit({x + .5f, y + .5f, z + .5f}, g * (1 / len(g)), 1e6f, w, last, n);
              const vec3 out = lo + w * cell;
              if (what == 2 && out.x > open0.x && out.y > open0.y && out.z > open0.z && out.x < open1.x && out.y < open1.y && out.z < open1.z) {
                const float c = 1.f / RAYS * (dir.y > -.1f ? 1.f : .5f);
                lit[1][i].w += c, lit[1][i].x += dir.x * c, lit[1][i].y += dir.y * c, lit[1][i].z += dir.z * c;
              } else {
                const float c = facing(first[last], n) * .62f / RAYS;  // shortcut: every wall throws back the same grey, note the colour of the boxes when it shows
                lit[0][i].w += c, lit[0][i].x += dir.x * c, lit[0][i].y += dir.y * c, lit[0][i].z += dir.z * c;
                if (const vec4 &m = hues[last]; m.w > 0) hue(lit[2][i], vec3{m.x, m.y, m.z} * (1 / m.w), c);
              }
            }
          }
      const std::vector<vec4> day = lit[1];  // daylight once round the room
      for (int z = 0; z < Z; z++)
        for (int y = 0; y < Y; y++)
          for (int x = 0; x < X; x++) {
            const int i = at(x, y, z);
            if (full[i]) continue;
            for (int j = 0; j < 32; j++) {
              const float u = 1 - (j + .5f) * 2 / 32, r = sqrtf(1 - u * u), a = j * 2.399963f;
              const vec3 dir{r * cosf(a), u, r * sinf(a)}, g = dir * k;
              if (hit({x + .5f, y + .5f, z + .5f}, g * (1 / len(g)), 1e6f, w, last, n) != 1) continue;
              const float c = facing(day[last], n) * .5f / 32;
              lit[1][i].w += c, lit[1][i].x += dir.x * c, lit[1][i].y += dir.y * c, lit[1][i].z += dir.z * c;
            }
          }
      for (auto &l : lit) soften(l), spread(l);
      pack();
      for (auto &l : lit) std::vector<vec4>().swap(l);
      std::vector<uint8_t>().swap(full);
    }
    void soften(std::vector<vec4> &l) {  // few rays leave blotches: two passes over the free neighbours, never through a wall
      for (int pass = 0; pass < 2; pass++) {
        const std::vector<vec4> was = l;
        for (int z = 0; z < Z; z++)
          for (int y = 0; y < Y; y++)
            for (int x = 0; x < X; x++) {
              const int i = at(x, y, z);
              if (full[i]) continue;
              vec4 s = was[i];
              float m = 1;
              auto add = [&](bool in, int j) {
                if (in && !full[j]) s.x += was[j].x, s.y += was[j].y, s.z += was[j].z, s.w += was[j].w, m++;
              };
              add(x > 0, i - 1), add(x < X - 1, i + 1), add(y > 0, i - X), add(y < Y - 1, i + X), add(z > 0, i - X * Y), add(z < Z - 1, i + X * Y);
              l[i] = {s.x / m, s.y / m, s.z / m, s.w / m};
            }
      }
    }
    void spread(std::vector<vec4> &l) {  // cells inside things take over what is next to them, or every edge would be dark
      std::vector<uint8_t> has(N);
      for (int i = 0; i < N; i++) has[i] = !full[i];
      for (int pass = 0; pass < 3; pass++) {
        const std::vector<uint8_t> was = has;
        for (int z = 0; z < Z; z++)
          for (int y = 0; y < Y; y++)
            for (int x = 0; x < X; x++) {
              const int i = at(x, y, z);
              if (was[i]) continue;
              vec4 s{0, 0, 0, 0};
              int m = 0;
              auto add = [&](bool in, int j) {
                if (in && was[j]) s.x += l[j].x, s.y += l[j].y, s.z += l[j].z, s.w += l[j].w, m++;
              };
              add(x > 0, i - 1), add(x < X - 1, i + 1), add(y > 0, i - X), add(y < Y - 1, i + X), add(z > 0, i - X * Y), add(z < Z - 1, i + X * Y);
              if (m) l[i] = {s.x / m, s.y / m, s.z / m, s.w / m}, has[i] = 1;
            }
      }
    }
    void pack() {  // eight slices to a layer: lamps, daylight, colour of the lamps
      const int A = Renderer::AIR;
      px.assign((size_t)A * A * 4 * Renderer::ROOM_LAYERS, 0);
      for (int set = 0; set < 3; set++)
        for (int z = 0; z < Z; z++) {
          const int s = set * Z + z;
          for (int y = 0; y < Y; y++)
            for (int x = 0; x < X; x++) {
              const vec4 &l = lit[set][at(x, y, z)];
              uint8_t *q = &px[((size_t)(s / 8) * A * A + ((s % 8) / 2 * Y + y) * A + (s % 2) * X + x) * 4];
              const float w = l.w + 1e-6f;
              auto b8 = [](float v) { return (uint8_t)(sat(v) * 254 + .5f); };
              if (set == 2) {
                q[0] = b8(sqrtf(l.x / w)), q[1] = b8(sqrtf(l.y / w)), q[2] = b8(sqrtf(l.z / w)), q[3] = 255;
                continue;
              }
              q[0] = b8(sqrtf(l.w * .25f)), q[1] = b8(l.x / w * .5f + .5f), q[2] = b8(l.y / w * .5f + .5f), q[3] = b8(l.z / w * .5f + .5f);
            }
        }
    }
  };
  std::mutex mu;
  std::vector<std::shared_ptr<Room>> all;
  void add(vec3 lo, vec3 hi, vec3 open0, vec3 open1, RoomRec &&rec) {  // the same place again, as when its street comes back into view, changes nothing
    std::lock_guard<std::mutex> g(mu);
    for (auto &r : all)
      if (len(r->lo - lo) < .5f) return;
    if (all.size() >= MAX) return;
    auto r = std::make_shared<Room>();
    (RoomRec &)*r = std::move(rec);
    r->lo = lo, r->size = hi - lo, r->open0 = open0, r->open1 = open1;
    all.push_back(r);
  }
  // The room behind the last door he went through (interiors.h) has the last place to itself.
  std::shared_ptr<Room> guest;
  void lend(vec3 lo, vec3 hi, vec3 open0, vec3 open1, RoomRec &&rec) {
    std::lock_guard<std::mutex> g(mu);
    guest = std::make_shared<Room>();
    (RoomRec &)*guest = std::move(rec);
    guest->lo = lo, guest->size = hi - lo, guest->open0 = open0, guest->open1 = open1;
  }
  void back() {
    std::lock_guard<std::mutex> g(mu);
    guest.reset();
  }
  bool ready(vec3 p) {  // for the tests: false while the room around p is still dark
    std::lock_guard<std::mutex> g(mu);
    if (guest && guest->state != 3) return false;
    for (auto &r : all)
      if (r->state != 3 && p.x > r->lo.x && p.z > r->lo.z && p.x < r->lo.x + r->size.x && p.z < r->lo.z + r->size.z) return false;
    return true;
  }
  void update(vec3 eye) {
    std::lock_guard<std::mutex> g(mu);
    int n = 0;
    bool busy = false;
    for (auto &r : all) busy |= r->state == 1;
    for (int j = guest ? -1 : 0; j < (int)all.size(); j++) {
      auto &r = j < 0 ? guest : all[j];
      const int i = j < 0 ? MAX : j;
      if (len(flat(r->lo + r->size * .5f - eye)) > 45) continue;
      if (r->state == 0 && (!busy || j < 0)) {
        busy = true, r->state = 1;
        std::thread([r] {
          pthread_set_qos_class_self_np(QOS_CLASS_UTILITY, 0);
          r->bake();
          r->state = 2;
        }).detach();
      }
      if (r->state == 2 && R.fr.air.w) R.room(i, r->px.data()), r->state = 3;
      if (r->state != 3 || n >= Renderer::ROOMS_LIT) continue;
      R.fr.room[n * 3] = {r->lo.x, r->lo.y, r->lo.z, (float)i};
      R.fr.room[n * 3 + 1] = {1 / r->size.x, 1 / r->size.y, 1 / r->size.z, 0};
      R.fr.room[n * 3 + 2] = {0, 0, 0, 0};
      n++;
    }
    R.fr.roomN.x = n;
  }
};
static Rooms rooms;
