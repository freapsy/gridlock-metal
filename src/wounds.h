// What a bullet does to a body. It is followed through him, and every organ, vessel and bone on its way counts. Hardly anybody drops dead: only the brain
// does that. All else is blood running out, faster or slower by place and calibre, and strength to stand. He stays awake until about a third of his blood is
// left, and dies when it is gone (Life::ragged). How he behaves meanwhile is his manner, see Ragdoll::crawl.
enum Region {
  RG_BRAIN, RG_STEM, RG_FACE, RG_JAW, RG_EAR, RG_THROAT, RG_CAROTID, RG_NAPE, RG_HEART, RG_AORTA, RG_SPINE_HIGH, RG_SPINE_LOW, RG_LUNG, RG_LIVER, RG_SPLEEN, RG_KIDNEY,
  RG_STOMACH, RG_BOWEL, RG_GROIN, RG_PELVIS, RG_RIBS, RG_FLANK, RG_COLLAR, RG_SHOULDER, RG_UPPERARM, RG_ARM_VESSEL, RG_ARM_BONE, RG_ELBOW, RG_FOREARM, RG_WRIST, RG_HAND,
  RG_HIP, RG_THIGH, RG_FEMORAL, RG_THIGH_BONE, RG_KNEE, RG_CALF, RG_SHIN_BONE, RG_ANKLE, RG_FOOT, RG_TOES, RG_N
};
struct Harm {
  const char *name;
  float shock, bleed, down, dead;  // for a healthy grown man and a 9 mm: strength lost, share of his blood lost each second, chance to go down and to drop dead
  int manner;
};
static const Harm HARM[RG_N] = {
    {"brain", .9f, .05f, 1, .95f, Ragdoll::MN_NONE},      {"brain stem", 1, .05f, 1, 1, Ragdoll::MN_NONE},        {"face", .32f, .005f, .5f, 0, Ragdoll::MN_FACE},
    {"jaw", .30f, .007f, .45f, 0, Ragdoll::MN_FACE},      {"ear", .08f, .0008f, .1f, 0, Ragdoll::MN_FACE},        {"windpipe", .40f, .016f, .7f, 0, Ragdoll::MN_CHOKE},
    {"carotid", .45f, .10f, .7f, 0, Ragdoll::MN_CHOKE},   {"neck bone", .9f, .012f, 1, .35f, Ragdoll::MN_NUMB},   {"heart", .8f, .22f, 1, .1f, Ragdoll::MN_CHEST},
    {"great vessel", .6f, .17f, .9f, 0, Ragdoll::MN_CHEST}, {"spine, high", .7f, .014f, 1, 0, Ragdoll::MN_LEGS},  {"spine, low", .5f, .0115f, 1, 0, Ragdoll::MN_LEGS},
    {"lung", .32f, .014f, .5f, 0, Ragdoll::MN_CHEST},     {"liver", .36f, .022f, .6f, 0, Ragdoll::MN_CURL},       {"spleen", .28f, .018f, .45f, 0, Ragdoll::MN_CURL},
    {"kidney", .38f, .014f, .6f, 0, Ragdoll::MN_CURL},    {"stomach", .30f, .016f, .5f, 0, Ragdoll::MN_CURL},     {"bowel", .27f, .018f, .5f, 0, Ragdoll::MN_CURL},
    {"groin", .42f, .010f, .85f, 0, Ragdoll::MN_CURL},    {"pelvis", .36f, .008f, .8f, 0, Ragdoll::MN_LEG},       {"ribs", .20f, .003f, .3f, 0, Ragdoll::MN_CHEST},
    {"flank", .14f, .003f, .2f, 0, Ragdoll::MN_CURL},     {"collarbone", .22f, .006f, .25f, 0, Ragdoll::MN_ARM},  {"shoulder", .20f, .004f, .2f, 0, Ragdoll::MN_ARM},
    {"upper arm", .11f, .002f, .05f, 0, Ragdoll::MN_ARM}, {"arm artery", .16f, .022f, .1f, 0, Ragdoll::MN_ARM},   {"arm bone", .20f, .003f, .15f, 0, Ragdoll::MN_ARM},
    {"elbow", .22f, .002f, .15f, 0, Ragdoll::MN_ARM},     {"forearm", .11f, .0018f, .05f, 0, Ragdoll::MN_ARM},    {"wrist", .14f, .0025f, .05f, 0, Ragdoll::MN_ARM},
    {"hand", .11f, .0008f, .05f, 0, Ragdoll::MN_ARM},     {"hip joint", .32f, .006f, .8f, 0, Ragdoll::MN_LEG},    {"thigh", .20f, .0045f, .4f, 0, Ragdoll::MN_LEG},
    {"thigh artery", .30f, .045f, .7f, 0, Ragdoll::MN_LEG}, {"thigh bone", .36f, .007f, 1, 0, Ragdoll::MN_LEG},   {"knee", .32f, .002f, .95f, 0, Ragdoll::MN_LEG},
    {"calf", .14f, .002f, .3f, 0, Ragdoll::MN_LEG},       {"shin bone", .27f, .002f, .85f, 0, Ragdoll::MN_LEG},   {"ankle", .24f, .0012f, .75f, 0, Ragdoll::MN_LEG},
    {"foot", .16f, .0012f, .45f, 0, Ragdoll::MN_LEG},     {"toes", .11f, .0006f, .25f, 0, Ragdoll::MN_LEG}};
static const float MORTAL = .010f;  // bleeding faster than this he does not get up again

static int gBledOut = 0;  // people the player has shot who have died of it since, not yet marked as kills
static float gMine[1024];  // when the player last hit the person with this number

struct Hurt {
  float shock = 0, bleed = 0;
  bool dead = false, down = false;
  int region = RG_FLANK, joint = J_CHEST;  // the worst of what it struck, and the joint next to that
  uint64_t all = 0;
};
// How much a body can take: blood goes with size, an old one has less in reserve.
static bool aged(const Look &l) {
  const float hi = std::max(l.hair.x, std::max(l.hair.y, l.hair.z)), lo = std::min(l.hair.x, std::min(l.hair.y, l.hair.z));
  return hi > .32f && hi - lo < .09f;  // grey or white hair
}
static float toughness(const Look &l) { return clampf(l.scale * l.scale * l.scale * lerp(.9f, 1.1f, sat(l.bulk - .5f)) * (l.fem ? .88f : 1.f) * (aged(l) ? .72f : 1.f), .5f, 1.5f); }
// How hard a round strikes, 1: a 9 mm. The strength the weapons are listed with tells them apart; the rifles go straight through.
static float calibre(float dmg, bool pierces, bool pellet) { return pellet ? .55f * sat(dmg / .17f) : pierces ? (dmg > .5f ? 3.4f : 2.4f) : dmg > .5f ? 3.f : 1.f; }
// How near the path of the round, from o along d for its length, comes to the line a..b.
static float pathTo(vec3 o, vec3 d, float length, vec3 a, vec3 b) {
  float best = 1e9f;
  for (int i = 0; i <= 8; i++) {
    const vec3 q = lerp(a, b, i / 8.f);
    best = std::min(best, len(o + d * clampf(dot(q - o, d), 0.f, length) - q));
  }
  return best;
}
// Everything the path crosses: zone 1 trunk, 2 head, 3 4 left and right arm, 5 6 left and right leg.
static Hurt pathThrough(const Skel &k, int zone, vec3 at, vec3 d, float s) {
  Hurt w;
  int rank = -1;
  auto organ = [&](Region g, int joint, vec3 a, vec3 b, float r) {
    if (pathTo(at, d, zone == 1 ? .42f : .24f, a, b) > r * s) return;
    const Harm &h = HARM[g];
    w.all |= 1ull << g, w.shock = std::max(w.shock, h.shock), w.bleed += h.bleed;
    if (const int v = (int)(h.dead * 4000 + h.bleed * 8000 + h.shock * 100); v > rank) rank = v, w.region = g, w.joint = joint;
  };
  auto spot = [&](Region g, int joint, vec3 a, float r) { organ(g, joint, a, a, r); };
  const vec3 *j = k.j;
  if (zone >= 3) {
    const bool leg = zone >= 5, right = !(zone & 1);
    const int a = leg ? (right ? J_HIPR : J_HIPL) : right ? J_SHR : J_SHL;
    const vec3 u = norm(j[J_CHEST] - j[J_PELVIS]), in = norm(j[J_HIPL] - j[J_HIPR]) * (right ? 1.f : -1.f), S_ = j[a], M = j[a + 1], E = j[a + 2], along = norm(E - M);
    if (leg) {
      const vec3 toe = j[right ? J_TOER : J_TOEL];
      spot(RG_HIP, a, S_, .062f), spot(RG_KNEE, a + 1, M, .058f), spot(RG_ANKLE, a + 2, E, .046f);
      organ(RG_FEMORAL, a + 1, S_ + in * .03f, lerp(S_, M, .7f) + in * .028f, .013f), organ(RG_THIGH_BONE, a + 1, lerp(S_, M, .12f), lerp(S_, M, .9f), .019f);
      organ(RG_SHIN_BONE, a + 2, lerp(M, E, .1f), lerp(M, E, .92f), .017f);
      organ(RG_FOOT, a + 2, lerp(E, toe, .2f), lerp(E, toe, .62f), .042f), organ(RG_TOES, a + 2, lerp(E, toe, .75f), toe, .042f);
      if (!w.all) pathTo(at, d, .24f, S_, M) < pathTo(at, d, .24f, M, E) ? spot(RG_THIGH, a + 1, at, 1) : spot(RG_CALF, a + 2, at, 1);
      else if (w.all & (1ull << RG_FEMORAL | 1ull << RG_THIGH_BONE)) w.bleed += HARM[RG_THIGH].bleed;
    } else {
      spot(RG_SHOULDER, a, S_, .052f), spot(RG_ELBOW, a + 1, M, .036f), spot(RG_WRIST, a + 2, E - along * .02f, .026f), organ(RG_HAND, a + 2, E + along * .03f, E + along * .14f, .048f);
      organ(RG_ARM_VESSEL, a + 1, S_ + in * .022f, M + in * .016f, .009f), organ(RG_ARM_BONE, a + 1, lerp(S_, M, .15f), lerp(S_, M, .9f), .013f);
      if (!w.all) pathTo(at, d, .24f, S_, M) < pathTo(at, d, .24f, M, E) ? spot(RG_UPPERARM, a + 1, at, 1) : spot(RG_FOREARM, a + 2, at, 1);
    }
    (void)u;
    return w;
  }
  const vec3 C = j[J_CHEST], P = j[J_PELVIS], u = norm(C - P), f = norm(cross(u, j[J_HIPR] - j[J_HIPL])), r = cross(f, u);
  const vec3 H = j[J_HEAD], N = j[J_NECK], up = norm(H - N), look = norm(projPlane(j[J_LOOK] - H, up) + f * 1e-3f), ear = cross(look, up);
  auto body = [&](vec3 o, float x, float y, float z) { return o + r * (x * s) + u * (y * s) + f * (z * s); };
  auto skull = [&](float x, float y, float z) { return H + ear * (x * s) + up * (y * s) + look * (z * s); };
  spot(RG_STEM, J_HEAD, skull(0, -.045f, -.035f), .022f), spot(RG_BRAIN, J_HEAD, skull(0, .035f, -.015f), .074f);
  if (zone == 2 || pathTo(at, d, .3f, N, H) < .09f * s) {
    spot(RG_FACE, J_HEAD, skull(0, -.015f, .075f), .050f), spot(RG_JAW, J_HEAD, skull(0, -.075f, .050f), .042f);
    const vec3 low = lerp(C, N, .85f), high = lerp(N, H, .45f);
    organ(RG_THROAT, J_NECK, low + look * (.045f * s), high + look * (.045f * s), .020f), organ(RG_NAPE, J_NECK, low - look * (.03f * s), high - look * (.03f * s), .018f);
    for (float o : {-1.f, 1.f}) organ(RG_CAROTID, J_NECK, low + ear * (o * .035f * s) + look * (.02f * s), high + ear * (o * .035f * s) + look * (.02f * s), .011f);
    if (!w.all && zone == 2) spot(RG_EAR, J_HEAD, at, 1);
  }
  if (zone == 2) return w;
  spot(RG_HEART, J_CHEST, body(C, -.025f, -.02f, .035f), .042f), organ(RG_AORTA, J_CHEST, body(C, 0, .05f, 0), body(P, 0, .10f, -.02f), .013f);
  organ(RG_SPINE_HIGH, J_CHEST, body(C, 0, -.05f, -.075f), body(C, 0, .12f, -.06f), .017f), organ(RG_SPINE_LOW, J_PELVIS, body(P, 0, .04f, -.075f), body(C, 0, -.07f, -.075f), .017f);
  for (float o : {-1.f, 1.f}) {
    const bool right = o > 0;
    organ(RG_LUNG, J_CHEST, body(C, o * .08f, -.04f, 0), body(C, o * .065f, .07f, 0), .060f);
    spot(RG_KIDNEY, J_PELVIS, body(C, o * .065f, -.20f, -.055f), .032f);
    organ(RG_COLLAR, right ? J_SHR : J_SHL, body(j[right ? J_SHR : J_SHL], -o * .12f, .03f, .03f), body(j[right ? J_SHR : J_SHL], -o * .03f, .02f, .02f), .018f);
    spot(RG_SHOULDER, right ? J_SHR : J_SHL, j[right ? J_SHR : J_SHL], .055f);
    spot(RG_HIP, right ? J_HIPR : J_HIPL, j[right ? J_HIPR : J_HIPL], .055f);
  }
  spot(RG_LIVER, J_PELVIS, body(C, .055f, -.145f, .015f), .062f), spot(RG_SPLEEN, J_PELVIS, body(C, -.105f, -.13f, -.035f), .036f), spot(RG_STOMACH, J_PELVIS, body(C, -.045f, -.155f, .04f), .050f);
  organ(RG_BOWEL, J_PELVIS, body(P, -.05f, .10f, .03f), body(P, .05f, .10f, .03f), .072f), spot(RG_GROIN, J_PELVIS, body(P, 0, -.075f, .07f), .050f);
  organ(RG_PELVIS, J_PELVIS, body(P, -.07f, .0f, -.02f), body(P, .07f, .0f, -.02f), .045f);
  if (!w.all) dot(at - P, u) > .22f * s ? spot(RG_RIBS, J_CHEST, at, 1) : spot(RG_FLANK, J_PELVIS, at, 1);
  return w;
}
// hp, blood: what earlier hits and blows have left him. a, b: chance, 0 to 1.
static Hurt woundOf(const Skel &body, int zone, vec3 at, vec3 d, float e, const Look &l, float hp, float blood, float a, float b) {
  Hurt w = pathThrough(body, zone, at, d, l.scale);
  const float k = powf(e, .6f) / toughness(l), weak = 1 + .5f * (1 - sat(hp)) + .4f * (1 - sat(blood));
  const Harm &h = HARM[w.region];
  w.dead = a < h.dead * (e < .8f ? .55f : 1.f);
  w.down = b < h.down * k * weak || (hp < .55f && b < .8f);
  // the worse the wound, the likelier he goes down: both hang on b
  w.bleed *= k * lerp(1.2f, .8f, b), w.shock *= std::min(1.8f, k) * weak;
  return w;
}
