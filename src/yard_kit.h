// What stands about on the land around the small map's houses: tractor, shed, field wall, jetty, fallen tree.
static void dsTractor(MB &m) { NightMesh::put<grid_placed_dsTractor>(m, 123u); }
static void dsGardenShed(MB &m, int seed) { NightMesh::put<grid_placed_dsGardenShed>(m, uint32_t(seed)); }
static void dsFieldWall(MB &m, int seed) { NightMesh::put<grid_placed_dsFieldWall>(m, uint32_t(seed)); }
static void dsJetty(MB &m, int seed) { NightMesh::put<grid_placed_dsJetty>(m, uint32_t(seed)); }
static void dsFallenTree(MB &m, int seed) { NightMesh::put<grid_placed_dsFallenTree>(m, uint32_t(seed)); }
static void dsReeds(MB &m, int seed) { NightMesh::put<grid_placed_dsReeds>(m, uint32_t(seed)); }

static void dsMeadow(MB &m, int seed) { NightMesh::put<grid_placed_dsMeadow>(m, uint32_t(seed)); }

static void dsFern(MB &m, int seed) { NightMesh::put<grid_placed_dsFern>(m, uint32_t(seed)); }

static void dsRowBoat(MB &m) { NightMesh::put<grid_placed_dsRowBoat>(m, 123u); }

static void dsPicnic(MB &m, int seed) { NightMesh::put<grid_placed_dsPicnic>(m, uint32_t(seed)); }

static void dsParkSign(MB &m) { NightMesh::put<grid_placed_dsParkSign>(m, 123u); }

static void dsWell(MB &m, int seed) { NightMesh::put<grid_placed_dsWell>(m, uint32_t(seed)); }

static void dsSwingSet(MB &m) { NightMesh::put<grid_placed_dsSwingSet>(m, 123u); }

static void dsLawnMower(MB &m) { NightMesh::put<grid_placed_dsLawnMower>(m, 123u); }

static void dsWheelbarrow(MB &m) { NightMesh::put<grid_placed_dsWheelbarrow>(m, 123u); }

static void dsColdFrame(MB &m, int seed) { NightMesh::put<grid_placed_dsColdFrame>(m, uint32_t(seed)); }

static void dsPropaneTank(MB &m) { NightMesh::put<grid_placed_dsPropaneTank>(m, 123u); }

static void dsTrampoline(MB &m) { NightMesh::put<grid_placed_dsTrampoline>(m, 123u); }

static void dsKidBike(MB &m) { NightMesh::put<grid_placed_dsKidBike>(m, 123u); }

static void dsPoleTop(MB &m) { NightMesh::put<grid_placed_dsPoleTop>(m, 123u); }

static void dsCondenser(MB &m) { NightMesh::put<grid_placed_dsCondenser>(m, 123u); }

static void dsToolChest(MB &m) { NightMesh::put<grid_placed_dsToolChest>(m, 123u); }

static void dsVerandah(MB &m) { NightMesh::put<grid_placed_dsVerandah>(m, 123u); }

static void dsRockingChair(MB &m) { NightMesh::put<grid_placed_dsRockingChair>(m, 123u); }

static void dsMailPost(MB &m) { NightMesh::put<grid_placed_dsMailPost>(m, 123u); }

static void dsPicketFence(MB &m, int seed) { NightMesh::put<grid_placed_dsPicketFence>(m, uint32_t(seed)); }

#include "adapter.h"
namespace Placed::Original {
static void dsGardenChair(MB &m) {
    const mat4 X0 = m.X;
    const Finish st0 = m.st;
    Rng rg(123);

    const float bx = -0.278f;
    const float by = 0.448f;
    const float dx = -0.122f;
    const float dy = 0.5014f;
    const float Lmax = std::sqrt(dx * dx + dy * dy);
    const float ux = dx / Lmax;
    const float uy = dy / Lmax;
    const float nx = uy;
    const float ny = -ux;
    const float th = std::atan2(-dx, dy);
    const float tw = 0.013f;
    const float capR = 0.013f;

    auto P = [&](float s, float lx, float z) -> vec3 {
        return vec3{bx + ux * s + nx * lx, by + uy * s + ny * lx, z};
    };

    const Finish fFrame = S(0x875B35, M_WOOD, 0.73f);
    const Finish fSeat = S(0x9E6F43, M_WOOD, 0.66f);
    const Finish fBack = S(0x996A3E, M_WOOD, 0.68f);
    const Finish fArm = S(0x8D6138, M_WOOD, 0.60f);
    const Finish fScrew = S(0x555550, M_METAL, 0.55f, 0.0f, 0.85f);
    const Finish fRubber = S(0x1D1D1D, M_RUBBER, 0.88f);

    m.st = fRubber;
    m.X = X0;
    for (int k = 0; k < 2; ++k) {
        const float sz = (k == 0) ? -1.0f : 1.0f;
        const vec3 fa{0.322f, 0.0f, sz * 0.326f};
        const vec3 ra{-0.288f, 0.0f, sz * 0.315f};
        m.cyl(fa, vec3{fa.x, 0.022f, fa.z}, 0.034f, 0.0325f, 8, true);
        m.cyl(ra, vec3{ra.x, 0.022f, ra.z}, 0.034f, 0.0325f, 8, true);
    }

    m.st = fFrame;
    for (int k = 0; k < 2; ++k) {
        const float sz = (k == 0) ? -1.0f : 1.0f;
        const vec3 f0{0.322f, 0.0f, sz * 0.326f};
        const vec3 f1{0.282f, 0.645f, sz * 0.320f};
        const vec3 r0{-0.288f, 0.0f, sz * 0.315f};
        const vec3 r1{-0.303f, 0.425f, sz * 0.312f};
        m.cyl(f0, f1, 0.031f, 0.022f, 10, true);
        m.cyl(r0, r1, 0.031f, 0.025f, 10, true);
        m.cyl(lerp(f0, f1, 0.885f), lerp(f0, f1, 0.915f), 0.0265f, 0.0265f, 8, true);
    }

    for (int k = 0; k < 2; ++k) {
        const float sz = (k == 0) ? -1.0f : 1.0f;
        const vec3 a{0.3115f, 0.17f, sz * 0.3244f};
        const vec3 b{-0.2940f, 0.17f, sz * 0.3138f};
        m.cyl(a, b, 0.017f, 0.017f, 8, true);
    }
    m.cyl(vec3{0.0f, 0.17f, -0.320f}, vec3{0.0f, 0.17f, 0.320f}, 0.015f, 0.015f, 8, true);

    for (int k = 0; k < 2; ++k) {
        const float sz = (k == 0) ? -1.0f : 1.0f;
        m.roundBox(vec3{0.012f, 0.390f, sz * 0.278f}, vec3{0.305f, 0.025f, 0.022f}, 0.006f);
    }
    const float xr[3] = {-0.238f, 0.020f, 0.272f};
    for (int k = 0; k < 3; ++k) {
        m.box(vec3{xr[k], 0.395f, 0.0f}, vec3{0.020f, 0.020f, 0.285f});
    }

    m.st = fSeat;
    for (int i = 0; i < 6; ++i) {
        const float xc = -0.240f + 0.105f * static_cast<float>(i);
        m.roundBox(vec3{xc, 0.430f, 0.0f}, vec3{0.045f, 0.015f, 0.280f}, 0.006f);
    }

    m.st = fScrew;
    for (int i = 0; i < 6; ++i) {
        const float xc = -0.240f + 0.105f * static_cast<float>(i);
        for (int k = 0; k < 2; ++k) {
            const float sz = (k == 0) ? -1.0f : 1.0f;
            const float jx = rg.r(-0.0012f, 0.0012f);
            const float jz = rg.r(-0.0008f, 0.0008f);
            m.cyl(vec3{xc + jx, 0.441f, sz * 0.270f + jz}, vec3{xc + jx, 0.4485f, sz * 0.270f + jz}, 0.0062f, 0.0062f, 6, true);
        }
    }

    m.st = fFrame;
    m.X = X0;
    for (int k = 0; k < 2; ++k) {
        const float z = (k == 0) ? -0.312f : 0.312f;
        const vec3 p0 = P(-0.030f, -0.040f, z);
        const vec3 p1 = P(0.515f, -0.040f, z);
        m.cyl(p0, p1, 0.029f, 0.023f, 10, true);
        m.cyl(P(0.512f, -0.040f, z), P(0.520f, -0.040f, z), 0.0235f, 0.014f, 8, true);
    }

    const mat4 Rback = mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, th));
    const vec3 railPos[2] = {P(0.130f, -0.028f, 0.0f), P(0.405f, -0.028f, 0.0f)};
    for (int k = 0; k < 2; ++k) {
        m.X = X0 * mTrans(railPos[k]) * Rback;
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.015f, 0.024f, 0.315f}, 0.005f);
    }

    const float slatDrop[7] = {0.0045f, 0.0030f, 0.0015f, 0.0f, 0.0015f, 0.0030f, 0.0045f};
    for (int i = 0; i < 7; ++i) {
        const float zc = -0.243f + 0.081f * static_cast<float>(i);
        const float L = (dy - slatDrop[i]) / uy + rg.r(-0.0010f, 0.0f);
        const float bodyLen = L - capR;
        m.st = fBack;
        const vec3 c = P(bodyLen * 0.5f, 0.0f, zc);
        m.X = X0 * mTrans(c) * Rback;
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{tw, bodyLen * 0.5f, 0.034f}, 0.0045f);
        const vec3 cc = P(L - capR, 0.0f, zc);
        m.X = X0;
        m.cyl(vec3{cc.x, cc.y, zc - 0.034f}, vec3{cc.x, cc.y, zc + 0.034f}, capR, capR, 10, true);
    }

    m.st = fScrew;
    m.X = X0;
    for (int i = 0; i < 7; ++i) {
        const float zc = -0.243f + 0.081f * static_cast<float>(i);
        for (int k = 0; k < 2; ++k) {
            const float s = (k == 0) ? 0.130f : 0.405f;
            const float jz = rg.r(-0.0010f, 0.0010f);
            m.cyl(P(s, tw - 0.004f, zc + jz), P(s, tw + 0.004f, zc + jz), 0.0062f, 0.0062f, 6, true);
        }
    }

    m.st = fArm;
    m.X = X0;
    for (int k = 0; k < 2; ++k) {
        const float sz = (k == 0) ? -1.0f : 1.0f;
        m.roundBox(vec3{-0.0025f, 0.665f, sz * 0.340f}, vec3{0.3525f, 0.020f, 0.056f}, 0.008f);
    }

    m.st = fScrew;
    for (int k = 0; k < 2; ++k) {
        const float sz = (k == 0) ? -1.0f : 1.0f;
        m.cyl(vec3{0.282f, 0.682f, sz * 0.320f}, vec3{0.282f, 0.690f, sz * 0.320f}, 0.0068f, 0.0068f, 6, true);
        m.cyl(vec3{-0.345f, 0.665f, sz * 0.393f}, vec3{-0.345f, 0.665f, sz * 0.400f}, 0.0065f, 0.0065f, 6, true);
    }

    m.X = X0;
    m.st = st0;
}
}
static void dsGardenChair(MB &m) {
    Placed::build<true, Placed::Original::dsGardenChair>(m);
}

static void dsPicnicTable(MB &m) { NightMesh::put<grid_placed_dsPicnicTable>(m, 123u); }

static void dsHoseReel(MB &m) { NightMesh::put<grid_placed_dsHoseReel>(m, 123u); }

static void dsPallets(MB &m, int seed) { NightMesh::put<grid_placed_dsPallets>(m, uint32_t(seed)); }

static void dsRoofAerial(MB &m) { NightMesh::put<grid_placed_dsRoofAerial>(m, 123u); }
