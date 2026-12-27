// Generated part by part by DeepSeek V4.1 Flash, checked and fitted here: what stands in the rooms of the small map. Front is +x, metres.
#pragma once
static void dsKitchen(MB &m) { NightMesh::put<grid_placed_dsKitchen>(m, 123u); }
#include "adapter.h"
namespace Placed::Original {
static void dsDining(MB &m) {
    const mat4 X0 = m.X;
    Rng rng(123);

    m.st = S(0x6B4423, M_WOOD, 0.58f, 0.0f, 0.0f);
    m.roundBox(vec3{0.0f, 0.73f, 0.0f}, vec3{0.75f, 0.02f, 0.425f}, 0.006f);
    m.box(vec3{0.0f, 0.664f, 0.31f}, vec3{0.59f, 0.048f, 0.012f});
    m.box(vec3{0.0f, 0.664f, -0.31f}, vec3{0.59f, 0.048f, 0.012f});
    m.box(vec3{0.635f, 0.664f, 0.0f}, vec3{0.012f, 0.048f, 0.32f});
    m.box(vec3{-0.635f, 0.664f, 0.0f}, vec3{0.012f, 0.048f, 0.32f});
    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            m.cyl(vec3{sx * 0.62f, 0.0f, sz * 0.33f},
                  vec3{sx * 0.62f, 0.72f, sz * 0.33f},
                  0.044f, 0.030f, 8, false);
        }
    }

    m.st = S(0x855830, M_WOOD, 0.62f, 0.0f, 0.0f);
    auto buildChair = [&](float cx, float cz, float yaw) {
        m.X = X0 * mTrans(vec3{cx, 0.0f, cz}) *
              mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw));
        m.roundBox(vec3{0.0f, 0.45f, 0.0f}, vec3{0.20f, 0.018f, 0.20f}, 0.006f);
        auto turnedLeg = [&](float x, float z) {
            m.cyl(vec3{x, 0.0f, z}, vec3{x, 0.075f, z}, 0.017f, 0.027f, 8, false);
            m.cyl(vec3{x, 0.075f, z}, vec3{x, 0.14f, z}, 0.027f, 0.016f, 8, false);
            m.cyl(vec3{x, 0.14f, z}, vec3{x, 0.44f, z}, 0.016f, 0.021f, 8, false);
        };
        turnedLeg(0.16f, 0.16f);
        turnedLeg(0.16f, -0.16f);
        turnedLeg(-0.16f, 0.16f);
        turnedLeg(-0.16f, -0.16f);
        m.cyl(vec3{-0.16f, 0.43f, 0.16f}, vec3{-0.20f, 0.885f, 0.16f}, 0.019f, 0.014f, 8, true);
        m.cyl(vec3{-0.16f, 0.43f, -0.16f}, vec3{-0.20f, 0.885f, -0.16f}, 0.019f, 0.014f, 8, true);
        m.cyl(vec3{-0.16f, 0.17f, 0.16f}, vec3{0.16f, 0.17f, 0.16f}, 0.011f, 0.011f, 6, false);
        m.cyl(vec3{-0.16f, 0.17f, -0.16f}, vec3{0.16f, 0.17f, -0.16f}, 0.011f, 0.011f, 6, false);
        m.cyl(vec3{0.16f, 0.22f, -0.16f}, vec3{0.16f, 0.22f, 0.16f}, 0.011f, 0.011f, 6, false);
        m.cyl(vec3{-0.16f, 0.14f, -0.16f}, vec3{-0.16f, 0.14f, 0.16f}, 0.011f, 0.011f, 6, false);
        m.tube(std::vector<vec3>{vec3{-0.198f, 0.868f, -0.172f},
                                 vec3{-0.213f, 0.886f, 0.0f},
                                 vec3{-0.198f, 0.868f, 0.172f}},
               0.018f, 8);
        m.cyl(vec3{-0.162f, 0.45f, 0.105f}, vec3{-0.207f, 0.878f, 0.105f}, 0.011f, 0.008f, 6, false);
        m.cyl(vec3{-0.162f, 0.45f, 0.0f}, vec3{-0.207f, 0.878f, 0.0f}, 0.011f, 0.008f, 6, false);
        m.cyl(vec3{-0.162f, 0.45f, -0.105f}, vec3{-0.207f, 0.878f, -0.105f}, 0.011f, 0.008f, 6, false);
    };
    for (int sz = -1; sz <= 1; sz += 2) {
        for (int sx = -1; sx <= 1; sx += 2) {
            float cx = sx * 0.40f + rng.r(-0.015f, 0.015f);
            float cz = sz * 0.615f + rng.r(-0.01f, 0.01f);
            float yaw = (sz > 0 ? 1.0f : -1.0f) * (PI * 0.5f) + rng.r(-0.05f, 0.05f);
            buildChair(cx, cz, yaw);
        }
    }
    m.X = X0;

    m.st = S(0xEDE8DC, M_PLAIN, 0.50f, 0.0f, 0.0f);
    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            float px = sx * 0.40f;
            float pz = sz * 0.27f;
            m.cyl(vec3{px, 0.75f, pz}, vec3{px, 0.758f, pz}, 0.095f, 0.134f, 14, false);
            m.cyl(vec3{px, 0.758f, pz}, vec3{px, 0.763f, pz}, 0.134f, 0.128f, 14, true);
        }
    }

    m.st = S(0xA98660, M_WOOD, 0.88f, 0.0f, 0.0f);
    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            float gx = sx * 0.20f;
            float gz = sz * 0.33f;
            m.cyl(vec3{gx, 0.748f, gz}, vec3{gx, 0.754f, gz}, 0.050f, 0.050f, 12, true);
        }
    }
    m.st = S(0xC6E2EE, M_PLAIN, 0.05f, 0.0f, 0.0f);
    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            float gx = sx * 0.20f;
            float gz = sz * 0.33f;
            m.cyl(vec3{gx, 0.752f, gz}, vec3{gx, 0.870f, gz}, 0.027f, 0.038f, 12, true);
        }
    }

    m.st = S(0x46627A, M_PLAIN, 0.55f, 0.0f, 0.0f);
    m.cyl(vec3{0.0f, 0.748f, 0.0f}, vec3{0.0f, 0.764f, 0.0f}, 0.065f, 0.075f, 14, false);
    m.cyl(vec3{0.0f, 0.764f, 0.0f}, vec3{0.0f, 0.798f, 0.0f}, 0.075f, 0.115f, 14, false);
    m.cyl(vec3{0.0f, 0.798f, 0.0f}, vec3{0.0f, 0.828f, 0.0f}, 0.115f, 0.148f, 14, true);

    m.st = S(0xE08A24, M_PLAIN, 0.55f, 0.0f, 0.0f);
    m.ball(vec3{0.050f, 0.869f, 0.035f}, vec3{0.046f, 0.044f, 0.046f}, 8, 5);
    m.st = S(0xB03020, M_PLAIN, 0.50f, 0.0f, 0.0f);
    m.ball(vec3{-0.050f, 0.867f, 0.042f}, vec3{0.044f, 0.042f, 0.044f}, 8, 5);
    m.st = S(0x86A63C, M_PLAIN, 0.50f, 0.0f, 0.0f);
    m.ball(vec3{-0.020f, 0.867f, -0.064f}, vec3{0.043f, 0.041f, 0.043f}, 8, 5);
    m.st = S(0xE3C33C, M_PLAIN, 0.55f, 0.0f, 0.0f);
    m.ball(vec3{0.062f, 0.865f, -0.046f}, vec3{0.045f, 0.041f, 0.045f}, 8, 5);
    m.st = S(0xB03020, M_PLAIN, 0.50f, 0.0f, 0.0f);
    m.ball(vec3{0.006f, 0.913f, -0.002f}, vec3{0.042f, 0.039f, 0.042f}, 8, 5);
    m.st = S(0x4A3320, M_WOOD, 0.90f, 0.0f, 0.0f);
    m.cyl(vec3{0.006f, 0.950f, -0.002f}, vec3{0.010f, 0.968f, -0.004f}, 0.0045f, 0.003f, 5, true);

    float px = 0.635f;
    float pz = 0.327f;
    float pyaw = 0.11f + rng.r(-0.03f, 0.03f);
    m.st = S(0xDAD4C4, M_PLAIN, 0.85f, 0.0f, 0.0f);
    m.X = X0 * mTrans(vec3{px, 0.75f, pz}) *
          mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, pyaw));
    m.box(vec3{0.0f, 0.004f, 0.0f}, vec3{0.09f, 0.006f, 0.06f});
    m.X = X0 * mTrans(vec3{px, 0.75f, pz}) *
          mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, pyaw)) *
          mTrans(vec3{0.0f, 0.008f, -0.018f}) *
          mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, -0.07f));
    m.box(vec3{0.0f, 0.003f, 0.0f}, vec3{0.086f, 0.003f, 0.034f});
    m.st = S(0x2E2E2C, M_PLAIN, 0.80f, 0.0f, 0.0f);
    m.box(vec3{0.0f, 0.0062f, -0.012f}, vec3{0.072f, 0.0008f, 0.004f});
    m.box(vec3{-0.015f, 0.0062f, -0.001f}, vec3{0.045f, 0.0008f, 0.0025f});
    m.box(vec3{-0.020f, 0.0062f, 0.007f}, vec3{0.040f, 0.0008f, 0.0025f});
    m.box(vec3{0.055f, 0.0062f, 0.012f}, vec3{0.026f, 0.0008f, 0.007f});

    m.X = X0;
}
}
static void dsDining(MB &m) {
    Placed::build<false, Placed::Original::dsDining>(m);
}

static void dsWorkbench(MB &m) { NightMesh::put<grid_placed_dsWorkbench>(m, 123u); }
static void dsTv(MB &m) { NightMesh::put<grid_placed_dsTv>(m, 123u); }
static void dsCounter(MB &m, int seed) { NightMesh::put<grid_placed_dsCounter>(m, uint32_t(seed)); }
static void dsBike(MB &m, unsigned paint) { NightMesh::put<grid_placed_dsBike>(m, 123u, paint); }
static void dsBed(MB &m, unsigned cloth) { NightMesh::put<grid_placed_dsBed>(m, 123u, cloth); }
static void dsBookcase(MB &m, int seed) { NightMesh::put<grid_placed_dsBookcase>(m, uint32_t(seed)); }
static void dsDresser(MB &m) { NightMesh::put<grid_placed_dsDresser>(m, 123u); }
static void dsFridge(MB &m) { NightMesh::put<grid_placed_dsFridge>(m, 123u); }
static void dsFloorLamp(MB &m) { NightMesh::put<grid_placed_dsFloorLamp>(m, 123u); }
static void dsBath(MB &m) { NightMesh::put<grid_placed_dsBath>(m, 123u); }
static void dsChimney(MB &m) { NightMesh::put<grid_placed_dsChimney>(m, 123u); }
static void dsBarbecue(MB &m) { NightMesh::put<grid_placed_dsBarbecue>(m, 123u); }
static void dsSwing(MB &m) { NightMesh::put<grid_placed_dsSwing>(m, 123u); }
static void dsWardrobe(MB &m) { NightMesh::put<grid_placed_dsWardrobe>(m, 123u); }
static void dsWasher(MB &m) { NightMesh::put<grid_placed_dsWasher>(m, 123u); }
static void dsPiano(MB &m) { NightMesh::put<grid_placed_dsPiano>(m, 123u); }
static void dsRoofTank(MB &m) { NightMesh::put<grid_placed_dsRoofTank>(m, 123u); }
static void dsFabricShelf(MB &m) { NightMesh::put<grid_placed_dsFabricShelf>(m, 123u); }
static void dsClothesRack(MB &m) { NightMesh::put<grid_placed_dsClothesRack>(m, 123u); }
static void dsMannequin(MB &m) { NightMesh::put<grid_placed_dsMannequin>(m, 123u); }
static void dsPawnCase(MB &m) { NightMesh::put<grid_placed_dsPawnCase>(m, 123u); }
static void dsJukebox(MB &m) { NightMesh::put<grid_placed_dsJukebox>(m, 123u); }
static void dsVending(MB &m) { NightMesh::put<grid_placed_dsVending>(m, 123u); }
static void dsToolWall(MB &m) { NightMesh::put<grid_placed_dsToolWall>(m, 123u); }
static void dsExtinguisher(MB &m) { NightMesh::put<grid_placed_dsExtinguisher>(m, 123u); }
static void dsNewspaperPile(MB &m, int seed) { NightMesh::put<grid_placed_dsNewspaperPile>(m, uint32_t(seed)); }
static void dsRug(MB &m, int seed) { NightMesh::put<grid_placed_dsRug>(m, uint32_t(seed)); }
static void dsClothesline(MB &m, int seed) { NightMesh::put<grid_placed_dsClothesline>(m, uint32_t(seed)); }
static void dsVegetableBed(MB &m, int seed) { NightMesh::put<grid_placed_dsVegetableBed>(m, uint32_t(seed)); }
static void dsRoadworks(MB &m, int seed) { NightMesh::put<grid_placed_dsRoadworks>(m, uint32_t(seed)); }

static void dsLumberStack(MB &m, int seed) { NightMesh::put<grid_placed_dsLumberStack>(m, uint32_t(seed)); }

static void dsTarpCar(MB &m, int seed) { NightMesh::put<grid_placed_dsTarpCar>(m, uint32_t(seed)); }

static void dsScaffoldBay(MB &m, int seed) { NightMesh::put<grid_placed_dsScaffoldBay>(m, uint32_t(seed)); }

static void dsGenerator(MB &m, int seed) { NightMesh::put<grid_placed_dsGenerator>(m, uint32_t(seed)); }

static void dsRoadworkSet(MB &m, int seed) { NightMesh::put<grid_placed_dsRoadworkSet>(m, uint32_t(seed)); }

static void dsScooterParked(MB &m, int seed) { NightMesh::put<grid_placed_dsScooterParked>(m, uint32_t(seed)); }

static void dsBikeRack(MB &m, int seed) { NightMesh::put<grid_placed_dsBikeRack>(m, uint32_t(seed)); }

static void dsCementMixer(MB &m, int seed) { NightMesh::put<grid_placed_dsCementMixer>(m, uint32_t(seed)); }

static void dsBrickPallet(MB &m, int seed) { NightMesh::put<grid_placed_dsBrickPallet>(m, uint32_t(seed)); }

static void dsShopPlanters(MB &m, int seed) { NightMesh::put<grid_placed_dsShopPlanters>(m, uint32_t(seed)); }

static void dsHotdogCart(MB &m) { NightMesh::put<grid_placed_dsHotdogCart>(m, 123u); }
static void dsHouseDoor(MB &m) { NightMesh::put<grid_placed_dsHouseDoor>(m, 123u); }
static void dsDoorSplintered(MB &m, int seed) { NightMesh::put<grid_placed_dsDoorSplintered>(m, uint32_t(seed)); }
static void dsYardGate(MB &m) { NightMesh::put<grid_placed_dsYardGate>(m, 123u); }
