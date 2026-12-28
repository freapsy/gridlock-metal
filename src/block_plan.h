// The small map: a hamlet in the woods south of the quarry in which every house is put together from single pieces (block.h). What both the tiles
// (Kit::blockTown) and the pieces have to agree on. A piece of wall is two bricks wide and four courses high, so breaks follow the joints of the picture.
static int cabinAngle=-1;  // save-free world test only
static std::atomic<bool> gBlock{false};
static bool apart() { return gWar || gBlock; }  // a map of its own: no missions, no police, nothing of it is saved
static void blockShot(int solid, vec3 at, vec3 d, float dmg);
static void blockThrough(vec3 o, vec3 d, float t, float dmg);
static bool blockPane(int solid, vec3 at, vec3 v);
namespace Hamlet {
static const float HX = 82, HZ = 66;           // the clearing
static const float U = .451f, V = .302f, T = .23f, BASE = NJ_Y + .16f;  // piece of wall: width, height, depth; the floor of the houses
static const float ROAD = 4.3f, WALK = 6.9f, SIDE_X = 13;             // half widths of road and pavement; where the side road branches off to the north
static const int ST = 9;                                              // pieces to a storey
// Rendering, player collision and the rigid body world share the same kerbs.
template<class F> static void pavements(F pave) {
  if(gSmallBlock) return;
  gridlock_BlockWalk walks[3];
  if (!bloodCall<grid_block_walks>(HX,SIDE_X,WALK,ROAD,walks,std::size(walks))) std::abort();
  for (const auto &w:walks) pave(w.x0,w.x1,w.z0,w.z1);
}
struct House {
  float x, z;       // corner with the least x and z, from the middle of the clearing
  int nx, nz, n;    // pieces along x and z, storeys
  int front;        // wall towards the street: 0 looks to -z, 1 to +z
  unsigned brick, plaster;
  bool shop;
  int skin;         // what covers the brick outside: 0 nothing, 1 painted render, 2 painted boards
  unsigned paint;
};
static const House HOUSE[] = {
    {-52, -WALK - 20 * U, 22, 20, 2, 1, 0x8a4a38, 0xcfc4ae, false, 2, 0x8fa3ab}, {-37, -WALK - 22 * U, 26, 22, 3, 1, 0x7a3c30, 0xb9c2b8, true, 0, 0},
    {-20, -WALK - 20 * U, 24, 20, 2, 1, 0x9a6248, 0xd2bfa0, false, 1, 0xcbbca2}, {23, -WALK - 24 * U, 30, 24, 2, 1, 0x84503c, 0xc8c8c0, true, 0, 0},
    {-40, WALK, 28, 22, 1, 0, 0x93705a, 0xb8b4a8, true, 1, 0x9aa596},            {4, WALK, 24, 20, 2, 0, 0x74382c, 0xd8ccb4, false, 2, 0xdbd9d1},
};
static const int HOUSES = sizeof HOUSE / sizeof *HOUSE, WALLS = 5, WSLOT = 40, FSLOT = 28;  // four outer walls and one across the middle; boxes the world keeps per wall and floor
static const float GASBOX = 90001;  // Solid::F of the propane tank behind the last house
static const float PORCHBOX = 90002;  // and of a verandah's deck and rails
static const vec2 FENCE[] = {{-7.6f, 7.2f}, {-5.2f, 7.2f}, {-2.8f, 7.2f}, {-.4f, 7.2f}, {2, 7.2f}, {-54, -7.2f}, {-56.4f, -7.2f}, {-58.8f, -7.2f}, {-61.2f, -7.2f}};  // lengths of picket fence, along the pavements
static inline bool inside(float x, float z, float pad = 0) { return fabsf(x - CX) < HX + pad && fabsf(z - CZ) < HZ + pad; }
static inline vec3 origin(const House &h) { return {CX + h.x, gSmallBlock ? NJ_Y+.60f : BASE, CZ + h.z + (gSmallBlock ? 1.95f : 0.f)}; }
static inline float code(int house, int part, int slot) { return 1.f + slot + 64 * (part + 16 * house); }  // written into Solid::F: whose box this is. part: wall, or 5 + floor
}  // namespace Hamlet
