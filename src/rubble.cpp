#include <Jolt/Jolt.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Constraints/HingeConstraint.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/RegisterTypes.h>
#include <algorithm>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <vector>
#include "rubble.h"
using namespace JPH;
namespace {
// FIXED: ground and houses. PIECE: rubble. CHIP: shards and splinters, which touch the houses but not each other. MOVER: cars and people.
enum : ObjectLayer { FIXED, PIECE, CHIP, MOVER };
struct Broad final : BroadPhaseLayerInterface {
  uint GetNumBroadPhaseLayers() const override { return 2; }
  BroadPhaseLayer GetBroadPhaseLayer(ObjectLayer l) const override { return BroadPhaseLayer(l == FIXED ? 0 : 1); }
};
struct Wide final : ObjectVsBroadPhaseLayerFilter {
  bool ShouldCollide(ObjectLayer a, BroadPhaseLayer b) const override { return a == PIECE || a == CHIP ? true : b == BroadPhaseLayer(1); }
};
struct Pairs final : ObjectLayerPairFilter {
  bool ShouldCollide(ObjectLayer a, ObjectLayer b) const override {
    if (a > b) std::swap(a, b);
    return a == FIXED ? b == PIECE || b == CHIP : a == PIECE ? b != CHIP : false;
  }
};
constexpr uint64 STANDS = 1ull << 40;
struct Listener final : ContactListener {
  std::mutex m;
  std::vector<RubbleHit> hits;
  void OnContactAdded(const Body &a, const Body &b, const ContactManifold &, ContactSettings &) override {
    const Body &s = a.IsStatic() ? a : b, &d = a.IsStatic() ? b : a;
    if (!s.IsStatic() || !d.IsDynamic() || !(s.GetUserData() & STANDS)) return;
    const float fall = -d.GetLinearVelocity().GetY();
    if (fall < 3) return;
    const uint64 u = s.GetUserData();
    std::lock_guard<std::mutex> l(m);
    hits.push_back({int(u >> 20 & 0xfffff), int(u & 0xfffff), 1 / d.GetMotionProperties()->GetInverseMass(), fall});
  }
};
struct World {
  Broad broad; Wide wide; Pairs pairs; Listener ears;
  TempAllocatorImplWithMallocFallback temp{32 << 20};
  JobSystemThreadPool jobs{cMaxPhysicsJobs, cMaxPhysicsBarriers, 3};
  PhysicsSystem sys;
  std::unordered_map<int, BodyID> stands, movers;
  std::vector<BodyID> bit;
  std::unordered_map<int, Ref<HingeConstraint>> hinge;
  World() {
    sys.Init(24000, 0, 24000, 16000, broad, wide, pairs);
    sys.SetContactListener(&ears);
    PhysicsSettings p = sys.GetPhysicsSettings();
    p.mTimeBeforeSleep = .4f, p.mPointVelocitySleepThreshold = .06f;
    sys.SetPhysicsSettings(p);
  }
  BodyInterface &bodies() { return sys.GetBodyInterface(); }
};
std::unique_ptr<World> gW;
Vec3 V(const float *a) { return Vec3(a[0], a[1], a[2]); }
Quat Q(const float *a) { return Quat(a[0], a[1], a[2], a[3]).Normalized(); }
RefConst<Shape> box(const float *h) {
  const Vec3 e = Vec3::sMax(V(h), Vec3::sReplicate(.008f));
  return new BoxShape(e, std::min(.01f, e.ReduceMin() * .5f));
}
void still(World &w, const float *c, const float *h, uint64 tag, BodyID *out) {
  BodyCreationSettings s(box(h), V(c), Quat::sIdentity(), EMotionType::Static, FIXED);
  s.mUserData = tag, s.mFriction = tag && h[1] > .1f + .02f ? .2f : .8f;  // nothing hangs on by the side of a wall
  const BodyID id = w.bodies().CreateAndAddBody(s, EActivation::DontActivate);
  if (out) *out = id;
}
void remove(World &w, BodyID id) {
  if (!id.IsInvalid()) w.bodies().RemoveBody(id), w.bodies().DestroyBody(id);
}
}  // namespace
void rubbleReset(float cx, float ground, float cz, float hx, float hz) {
  static const bool once = [] { RegisterDefaultAllocator(); Factory::sInstance = new Factory(); RegisterTypes(); return true; }();
  (void)once;
  gW.reset();
  gW = std::make_unique<World>();
  const float c[3] = {cx, ground - 1, cz}, h[3] = {hx + 40, 1, hz + 40};
  still(*gW, c, h, 0, nullptr);
}
void rubbleSlab(const float c[3], const float h[3]) { still(*gW, c, h, 0, nullptr); }
void rubbleWall(int home, int piece, const float c[3], const float h[3]) {
  BodyID id;
  still(*gW, c, h, STANDS | uint64(home) << 20 | uint64(piece), &id);
  gW->stands[home << 20 | piece] = id;
}
void rubbleGone(int home, int piece) {
  if (!gW) return;
  const auto i = gW->stands.find(home << 20 | piece);
  if (i == gW->stands.end()) return;
  AABox b = gW->bodies().GetTransformedShape(i->second).GetWorldSpaceBounds();
  b.ExpandBy(Vec3::sReplicate(.15f));
  gW->bodies().ActivateBodiesInAABox(b, SpecifiedBroadPhaseLayerFilter(BroadPhaseLayer(1)), {});
  remove(*gW, i->second);
  gW->stands.erase(i);
}
void rubbleReady() { gW->sys.OptimizeBroadPhase(); }
void rubbleUnhinge(int slot) {
  if (!gW) return;
  const auto i = gW->hinge.find(slot);
  if (i != gW->hinge.end()) gW->sys.RemoveConstraint(i->second), gW->hinge.erase(i);
}
bool rubbleHung(int slot) { return gW && gW->hinge.count(slot); }
void rubbleHinge(int slot, const float at[3], const float shut[3], const float now[3], int way) {
  if (!gW || slot >= (int)gW->bit.size()) return;
  Body *b = gW->sys.GetBodyLockInterfaceNoLock().TryGetBody(gW->bit[slot]);
  if (!b) return;
  rubbleUnhinge(slot);
  HingeConstraintSettings s;
  s.mPoint1 = s.mPoint2 = V(at), s.mHingeAxis1 = s.mHingeAxis2 = Vec3::sAxisY(), s.mNormalAxis1 = V(shut), s.mNormalAxis2 = V(now);
  s.mLimitsMin = way > 0 ? 0 : -1.5f, s.mLimitsMax = way > 0 ? 1.5f : 0, s.mMaxFrictionTorque = 4;
  Ref<HingeConstraint> c = static_cast<HingeConstraint *>(s.Create(Body::sFixedToWorld, *b));
  b->GetMotionProperties()->SetAngularDamping(1.8f);  // it swings to and fro once, not all day
  gW->sys.AddConstraint(c), gW->hinge[slot] = c;
}
void rubbleTap(int slot, const float at[3], const float push[3]) {
  if (gW && slot < (int)gW->bit.size() && !gW->bit[slot].IsInvalid()) gW->bodies().AddImpulse(gW->bit[slot], V(push), V(at));
}
void rubbleDrop(int slot) {
  if (!gW || slot >= (int)gW->bit.size()) return;
  rubbleUnhinge(slot);
  remove(*gW, gW->bit[slot]);
  gW->bit[slot] = BodyID();
}
void rubbleBit(int slot, const float c[3], const float q[4], const float h[3], float mass, const float v[3], const float w[3]) {
  if (!gW) return;
  if (slot >= (int)gW->bit.size()) gW->bit.resize(slot + 1);
  rubbleDrop(slot);
  BodyCreationSettings s(box(h), V(c), Q(q), EMotionType::Dynamic, mass < 1 ? CHIP : PIECE);
  s.mOverrideMassProperties = EOverrideMassProperties::CalculateInertia, s.mMassPropertiesOverride.mMass = mass;
  s.mFriction = .75f, s.mRestitution = .08f, s.mLinearDamping = mass < 1 ? .5f : .05f, s.mAngularDamping = .25f;
  s.mLinearVelocity = V(v), s.mAngularVelocity = V(w), s.mMaxLinearVelocity = 60, s.mMaxAngularVelocity = 30;
  if (V(v).Length() > 12) s.mMotionQuality = EMotionQuality::LinearCast;  // not through a wall in one step
  gW->bit[slot] = gW->bodies().CreateAndAddBody(s, EActivation::Activate);
}
bool rubbleRead(int slot, float c[3], float q[4], float v[3], float w[3]) {
  if (!gW || slot >= (int)gW->bit.size() || gW->bit[slot].IsInvalid()) return false;
  BodyInterface &b = gW->bodies();
  const BodyID id = gW->bit[slot];
  RVec3 p; Quat r; Vec3 lv, av;
  b.GetPositionAndRotation(id, p, r), b.GetLinearAndAngularVelocity(id, lv, av);
  c[0] = p.GetX(), c[1] = p.GetY(), c[2] = p.GetZ(), q[0] = r.GetX(), q[1] = r.GetY(), q[2] = r.GetZ(), q[3] = r.GetW();
  lv.StoreFloat3((Float3 *)v), av.StoreFloat3((Float3 *)w);
  return b.IsActive(id);
}
void rubbleMover(int id, const float c[3], const float q[4], const float h[3], float dt) {
  if (!gW) return;
  BodyInterface &b = gW->bodies();
  BodyID &m = gW->movers[id];
  if (m.IsInvalid()) {
    BodyCreationSettings s(box(h), V(c), Q(q), EMotionType::Kinematic, MOVER);
    s.mFriction = .5f;
    m = b.CreateAndAddBody(s, EActivation::DontActivate);
    return;
  }
  const Vec3 step = V(c) - Vec3(b.GetPosition(m));
  if (step.Length() > 3) b.SetPositionAndRotation(m, V(c), Q(q), EActivation::DontActivate);  // put somewhere else, did not drive there
  else if (step.Length() > .001f || !b.GetRotation(m).IsClose(Q(q), 1e-6f)) b.MoveKinematic(m, V(c), Q(q), dt);
  else if (b.IsActive(m)) b.SetLinearAndAngularVelocity(m, Vec3::sZero(), Vec3::sZero());
}
void rubbleNoMover(int id) {
  if (!gW) return;
  const auto i = gW->movers.find(id);
  if (i != gW->movers.end()) remove(*gW, i->second), gW->movers.erase(i);
}
void rubblePush(const float at[3], float radius, float speed) {
  if (!gW) return;
  BodyInterface &b = gW->bodies();
  for (const BodyID id : gW->bit) {
    if (id.IsInvalid()) continue;
    const Vec3 e = Vec3(b.GetPosition(id)) - V(at);
    const float d = e.Length();
    if (d < radius) b.AddLinearVelocity(id, (e / std::max(d, .3f) + Vec3(0, .5f, 0)) * (speed * (1 - d / radius))), b.ActivateBody(id);
  }
}
int rubbleStep(float dt, RubbleHit *hits, int most) {
  if (!gW || dt <= 0) return 0;
  gW->ears.hits.clear();
  gW->sys.Update(dt, dt > 1 / 50.f ? 2 : 1, &gW->temp, &gW->jobs);
  for (auto i = gW->hinge.begin(); i != gW->hinge.end();)  // 260 Ns in one step rips the screws out of the frame
    if (i->second->GetTotalLambdaPosition().Length() > 260) gW->sys.RemoveConstraint(i->second), i = gW->hinge.erase(i);
    else ++i;
  const int n = std::min<int>(most, (int)gW->ears.hits.size());
  std::copy_n(gW->ears.hits.begin(), n, hits);
  return n;
}
