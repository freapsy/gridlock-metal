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
  struct Room : RoomRec {
    vec3 lo, size, open0, open1;  // daylight comes in where a ray leaves the room through this box
    std::vector<uint8_t> px;
    std::atomic<int> state{0};  // 0 furnished, 1 being worked out, 2 done, 3 on the graphics card
    void bake() {
      static_assert(X == 64 && Y == 32 && Z == 28 && RAYS == 64);
      static_assert(Renderer::AIR == 128 && Renderer::ROOM_LAYERS == 11);
      auto point = [](vec3 v) -> gridlock_RoomPoint { return {v.x, v.y, v.z}; };
      const gridlock_RoomBounds bounds{point(lo), point(size), point(open0), point(open1)};
      std::vector<gridlock_RoomBlock> blocks;
      std::vector<gridlock_RoomLight> lights;
      blocks.reserve(boxes.size());
      lights.reserve(glows.size());
      for (const auto &b : boxes) blocks.push_back({point(b.first), point(b.second)});
      for (const auto &g : glows) lights.push_back({point(g.p), point(g.h), point(g.col), g.power});
      px.resize((size_t)Renderer::AIR * Renderer::AIR * 4 * Renderer::ROOM_LAYERS);
      const auto status = bloodCall<grid_room_bake>(&bounds, blocks.data(), blocks.size(),
                                                     lights.data(), lights.size(), px.data(), px.size());
      if (status != 0) {
        std::fprintf(stderr, "GRIDLOCK grid_room_bake failed (%d)\n", int(status));
        std::abort();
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
  // The host owns the mutex, atomic worker state and GPU resources. Snapshot
  // all rooms once, keeping the guest at the front for priority scheduling.
  using Plan = std::array<gridlock_RoomSlot, Renderer::ROOMS>;
  int snapshotLocked(Plan &slots) const {
    int count = 0;
    for (int j = guest ? -1 : 0; j < (int)all.size(); j++) {
      const auto &r = j < 0 ? guest : all[j];
      slots[count++] = {{r->lo.x,r->lo.y,r->lo.z}, {r->size.x,r->size.y,r->size.z}, r->state.load(), j < 0};
    }
    return count;
  }
  int snapshot(Plan &slots) {
    std::lock_guard<std::mutex> g(mu);
    return snapshotLocked(slots);
  }
  bool plan(vec3 eye, Plan &slots) const {
    const int count = snapshotLocked(slots);
    const gridlock_RoomPoint p{eye.x, eye.y, eye.z};
    return bloodCall<grid_room_plan>(&p, slots.data(), count) != 0;
  }
  bool ready(vec3 p) {
    std::lock_guard<std::mutex> g(mu);
    Plan slots;
    return plan(p, slots);
  }
  void update(vec3 eye) {
    std::lock_guard<std::mutex> g(mu);
    Plan slots;
    plan(eye, slots);
    int n = 0, k = 0;
    for (int j = guest ? -1 : 0; j < (int)all.size(); j++) {
      const auto &slot = slots[k++];
      if (!slot.near) continue;
      auto &r = j < 0 ? guest : all[j];
      const int i = j < 0 ? MAX : j;
      if (slot.start) {
        r->state = 1;
        std::thread([r] {
          pthread_set_qos_class_self_np(QOS_CLASS_UTILITY, 0);
          r->bake();
          r->state = 2;
        }).detach();
      }
      if (r->state == 2 && R.fr.air.w) R.room(i, r->px.data()), r->state = 3;
      if (r->state != 3 || n >= Renderer::ROOMS_LIT) continue;
      R.fr.room[n * 3] = {r->lo.x, r->lo.y, r->lo.z, (float)i};
      R.fr.room[n * 3 + 1] = {slot.inv.x, slot.inv.y, slot.inv.z, 0};
      R.fr.room[n * 3 + 2] = {0, 0, 0, 0};
      n++;
    }
    R.fr.roomN.x = n;
  }
};
static Rooms rooms;
