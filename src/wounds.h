// What a bullet does to a body. It is followed through him, and every organ, vessel and bone on its way counts. Hardly anybody drops dead: only the brain
// does that. All else is blood running out, faster or slower by place and calibre, and strength to stand. He stays awake until about a third of his blood is
// left, and dies when it is gone (Life::ragged). How he behaves meanwhile is his manner, see Ragdoll::crawl.
enum Region {
  RG_BRAIN, RG_STEM, RG_FACE, RG_JAW, RG_EAR, RG_THROAT, RG_CAROTID, RG_NAPE, RG_HEART, RG_AORTA, RG_SPINE_HIGH, RG_SPINE_LOW, RG_LUNG, RG_LIVER, RG_SPLEEN, RG_KIDNEY,
  RG_STOMACH, RG_BOWEL, RG_GROIN, RG_PELVIS, RG_RIBS, RG_FLANK, RG_COLLAR, RG_SHOULDER, RG_UPPERARM, RG_ARM_VESSEL, RG_ARM_BONE, RG_ELBOW, RG_FOREARM, RG_WRIST, RG_HAND,
  RG_HIP, RG_THIGH, RG_FEMORAL, RG_THIGH_BONE, RG_KNEE, RG_CALF, RG_SHIN_BONE, RG_ANKLE, RG_FOOT, RG_TOES, RG_N
};
// Display and animation metadata stay with the host. The rules live in health.blood.
struct Harm { const char *name; int manner; };
static const Harm HARM[RG_N] = {
    {"brain", Ragdoll::MN_NONE},
    {"brain stem", Ragdoll::MN_NONE},
    {"face", Ragdoll::MN_FACE},
    {"jaw", Ragdoll::MN_FACE},
    {"ear", Ragdoll::MN_FACE},
    {"windpipe", Ragdoll::MN_CHOKE},
    {"carotid", Ragdoll::MN_CHOKE},
    {"neck bone", Ragdoll::MN_NUMB},
    {"heart", Ragdoll::MN_CHEST},
    {"great vessel", Ragdoll::MN_CHEST},
    {"spine, high", Ragdoll::MN_LEGS},
    {"spine, low", Ragdoll::MN_LEGS},
    {"lung", Ragdoll::MN_CHEST},
    {"liver", Ragdoll::MN_CURL},
    {"spleen", Ragdoll::MN_CURL},
    {"kidney", Ragdoll::MN_CURL},
    {"stomach", Ragdoll::MN_CURL},
    {"bowel", Ragdoll::MN_CURL},
    {"groin", Ragdoll::MN_CURL},
    {"pelvis", Ragdoll::MN_LEG},
    {"ribs", Ragdoll::MN_CHEST},
    {"flank", Ragdoll::MN_CURL},
    {"collarbone", Ragdoll::MN_ARM},
    {"shoulder", Ragdoll::MN_ARM},
    {"upper arm", Ragdoll::MN_ARM},
    {"arm artery", Ragdoll::MN_ARM},
    {"arm bone", Ragdoll::MN_ARM},
    {"elbow", Ragdoll::MN_ARM},
    {"forearm", Ragdoll::MN_ARM},
    {"wrist", Ragdoll::MN_ARM},
    {"hand", Ragdoll::MN_ARM},
    {"hip joint", Ragdoll::MN_LEG},
    {"thigh", Ragdoll::MN_LEG},
    {"thigh artery", Ragdoll::MN_LEG},
    {"thigh bone", Ragdoll::MN_LEG},
    {"knee", Ragdoll::MN_LEG},
    {"calf", Ragdoll::MN_LEG},
    {"shin bone", Ragdoll::MN_LEG},
    {"ankle", Ragdoll::MN_LEG},
    {"foot", Ragdoll::MN_LEG},
    {"toes", Ragdoll::MN_LEG},
};
static const float MORTAL = .010f;  // bleeding faster than this he does not get up again

static int gBledOut = 0;  // people the player has shot who have died of it since, not yet marked as kills
static float gMine[1024];  // when the player last hit the person with this number

struct Hurt {
  float shock = 0, bleed = 0;
  bool dead = false, down = false;
  int region = RG_FLANK, joint = J_CHEST;  // the worst of what it struck, and the joint next to that
  uint64_t all = 0;
};

static_assert(RG_BRAIN == 0 && RG_STEM == 1 && RG_FACE == 2 && RG_JAW == 3 && RG_EAR == 4);
static_assert(RG_THROAT == 5 && RG_CAROTID == 6 && RG_NAPE == 7 && RG_HEART == 8 && RG_AORTA == 9);
static_assert(RG_SPINE_HIGH == 10 && RG_SPINE_LOW == 11 && RG_LUNG == 12 && RG_LIVER == 13 && RG_SPLEEN == 14);
static_assert(RG_KIDNEY == 15 && RG_STOMACH == 16 && RG_BOWEL == 17 && RG_GROIN == 18 && RG_PELVIS == 19);
static_assert(RG_RIBS == 20 && RG_FLANK == 21 && RG_COLLAR == 22 && RG_SHOULDER == 23 && RG_UPPERARM == 24);
static_assert(RG_ARM_VESSEL == 25 && RG_ARM_BONE == 26 && RG_ELBOW == 27 && RG_FOREARM == 28 && RG_WRIST == 29);
static_assert(RG_HAND == 30 && RG_HIP == 31 && RG_THIGH == 32 && RG_FEMORAL == 33 && RG_THIGH_BONE == 34);
static_assert(RG_KNEE == 35 && RG_CALF == 36 && RG_SHIN_BONE == 37 && RG_ANKLE == 38 && RG_FOOT == 39);
static_assert(RG_TOES == 40);
static_assert(J_PELVIS == 0 && J_CHEST == 1 && J_NECK == 2 && J_HEAD == 3 && J_LOOK == 4);
static_assert(J_SHL == 5 && J_SHR == 8 && J_HIPL == 11 && J_HIPR == 14 && J_TOEL == 17 && J_TOER == 18);
static_assert(J_N == 23 && RG_N == 41);

static float calibre(float dmg, bool pierces, bool pellet) {
  return bloodCall<grid_health_calibre>(dmg, pierces, pellet);
}

static Hurt woundOf(const Skel &body, int zone, vec3 at, vec3 d, float e, const Look &l, float hp, float blood, float a, float b) {
  const auto point = [](vec3 p) -> gridlock_HealthPoint { return {p.x, p.y, p.z}; };
  gridlock_HealthShot input{{}, point(at), point(d), point(l.hair), l.scale, l.bulk, hp, blood, e, a, b, zone, l.fem};
  for (int i = 0; i < J_N; ++i) input.joints[i] = point(body.j[i]);
  gridlock_HealthResult result{};
  bloodCall<grid_health_hit>(&input, &result);
  return {result.shock, result.bleed, result.dead, result.down, result.part_id, result.joint, result.regions};
}
