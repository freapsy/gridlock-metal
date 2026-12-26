// Street furniture seen from close by. Drafted by DeepSeek V4.1 Flash, one function a piece: metres, +x ahead, ground at 0.
#pragma once
static void dsMailbox(MB &m) {
  if (NightMesh::append<grid_placed_dsMailbox>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(2002);

    const float HX = 0.278f, HZ = 0.27f, YB = 0.55f, YT = 1.08f;

    const Finish blue      = S(0x1e3f7d, M_CARPAINT, 0.45f, 0.0f, 0.30f);
    const Finish blueDk    = S(0x16305e, M_CARPAINT, 0.50f, 0.0f, 0.25f);
    const Finish paintChip = S(0x2c4f8e, M_CARPAINT, 0.62f, 0.0f, 0.15f);
    const Finish rust      = S(0x76401f, M_ROCK, 0.92f, 0.0f, 0.05f);
    const Finish rust2     = S(0x96582c, M_ROCK, 0.86f, 0.0f, 0.05f);
    const Finish steel     = S(0xb8bec4, M_METAL, 0.28f, 0.0f, 0.95f);
    const Finish steelDk   = S(0x4d5258, M_METAL, 0.46f, 0.0f, 0.85f);
    const Finish rivetMat  = S(0x6d747b, M_METAL, 0.42f, 0.0f, 0.88f);
    const Finish boltMat   = S(0x554231, M_METAL, 0.86f, 0.0f, 0.45f);
    const Finish rubber    = S(0x111418, M_RUBBER, 0.72f, 0.0f, 0.0f);
    const Finish gasket    = S(0x1d2530, M_RUBBER, 0.80f, 0.0f, 0.0f);
    const Finish paper     = S(0xd9d2bd, M_PLAIN, 0.82f, 0.0f, 0.0f);
    const Finish paper2    = S(0xcab983, M_PLAIN, 0.86f, 0.0f, 0.0f);
    const Finish residue   = S(0x9c9482, M_PLAIN, 0.90f, 0.0f, 0.0f);
    const Finish ink       = S(0x1a2230, M_PLAIN, 0.78f, 0.0f, 0.0f);

    auto qX = [&](float x, float y0, float y1, float z0, float z1, float sgn) {
        if (sgn > 0.0f)
            m.quad(vec3{x, y0, z1}, vec3{x, y0, z0}, vec3{x, y1, z0}, vec3{x, y1, z1});
        else
            m.quad(vec3{x, y0, z0}, vec3{x, y0, z1}, vec3{x, y1, z1}, vec3{x, y1, z0});
    };
    auto qZ = [&](float z, float y0, float y1, float x0, float x1, float sgn) {
        if (sgn > 0.0f)
            m.quad(vec3{x0, y0, z}, vec3{x1, y0, z}, vec3{x1, y1, z}, vec3{x0, y1, z});
        else
            m.quad(vec3{x1, y0, z}, vec3{x0, y0, z}, vec3{x0, y1, z}, vec3{x1, y1, z});
    };
    auto qY = [&](float y, float x0, float x1, float z0, float z1) {
        m.quad(vec3{x0, y, z0}, vec3{x0, y, z1}, vec3{x1, y, z1}, vec3{x1, y, z0});
    };
    auto rivet = [&](vec3 p, vec3 n) {
        m.st = rivetMat;
        m.cyl(p - n * 0.002f, p + n * 0.006f, 0.0090f, 0.0056f, 5, true);
    };

    m.X = X0;

    // main shell
    m.st = blue;
    m.box(vec3{0.0f, (YB + YT) * 0.5f, 0.0f}, vec3{HX, (YT - YB) * 0.5f, HZ});

    // half-round vault along X, slight dents in the middle station
    const int N = 14;
    std::vector<vec3> pP(N + 1), pQ(N + 1), pM(N + 1);
    for (int i = 0; i <= N; ++i) {
        float th = PI * (float)i / (float)N;
        float si = std::sin(th), co = std::cos(th);
        pP[i] = vec3{HX, YT + HZ * si, HZ * co};
        pQ[i] = vec3{-HX, YT + HZ * si, HZ * co};
        float d1 = th - 1.15f, d2 = th - 2.20f;
        float rr = HZ
            - 0.012f * std::exp(-(d1 * d1) / 0.030f)
            - 0.006f * std::exp(-(d2 * d2) / 0.050f)
            - 0.0022f * si * si * (0.5f + 0.5f * std::sin(th * 8.0f + 0.7f));
        if (rr > HZ) rr = HZ;
        if (rr < HZ - 0.020f) rr = HZ - 0.020f;
        pM[i] = vec3{0.0f, YT + rr * si, rr * co};
    }
    m.st = blue;
    for (int i = 0; i < N; ++i) {
        m.quad(pQ[i], pM[i], pM[i + 1], pQ[i + 1]);
        m.quad(pM[i], pP[i], pP[i + 1], pM[i + 1]);
    }
    vec3 Cp{HX, YT, 0.0f}, Cq{-HX, YT, 0.0f};
    for (int k = 0; k < N; k += 2) {
        m.quad(Cp, pP[k + 2], pP[k + 1], pP[k]);
        m.quad(Cq, pQ[k], pQ[k + 1], pQ[k + 2]);
    }

    // rolled rims around both vault end edges
    m.st = blueDk;
    for (int s = 0; s < 2; ++s) {
        float xr = (s == 0) ? (HX + 0.006f) : -(HX + 0.006f);
        std::vector<vec3> pts;
        for (int k = 0; k <= 6; ++k) {
            float th = PI * (float)k / 6.0f;
            pts.push_back(vec3{xr, YT + HZ * std::sin(th), HZ * std::cos(th)});
        }
        m.tube(pts, 0.010f, 5);
    }

    // surrounding band below the vault
    m.st = blueDk;
    m.box(vec3{HX + 0.004f, 1.0125f, 0.0f}, vec3{0.007f, 0.0625f, 0.276f});
    m.box(vec3{-(HX + 0.004f), 1.0125f, 0.0f}, vec3{0.007f, 0.0625f, 0.276f});
    m.box(vec3{0.0f, 1.0125f, HZ + 0.004f}, vec3{HX, 0.0625f, 0.007f});
    m.box(vec3{0.0f, 1.0125f, -(HZ + 0.004f)}, vec3{HX, 0.0625f, 0.007f});

    // corner edge strips (front/back faces)
    m.box(vec3{HX + 0.0065f, 0.8165f, 0.252f}, vec3{0.0065f, 0.2585f, 0.018f});
    m.box(vec3{HX + 0.0065f, 0.8165f, -0.252f}, vec3{0.0065f, 0.2585f, 0.018f});
    m.box(vec3{-(HX + 0.0065f), 0.8165f, 0.252f}, vec3{0.0065f, 0.2585f, 0.018f});
    m.box(vec3{-(HX + 0.0065f), 0.8165f, -0.252f}, vec3{0.0065f, 0.2585f, 0.018f});

    // rivet rows on band and corner strips
    for (int i = 0; i < 5; ++i) {
        float z = -0.20f + 0.10f * (float)i;
        rivet(vec3{0.289f, 1.0125f, z}, vec3{1.0f, 0.0f, 0.0f});
        rivet(vec3{-0.289f, 1.0125f, z}, vec3{-1.0f, 0.0f, 0.0f});
    }
    for (int sz = -1; sz <= 1; sz += 2) {
        rivet(vec3{-0.12f, 1.0125f, (float)sz * 0.281f}, vec3{0.0f, 0.0f, (float)sz});
        rivet(vec3{0.12f, 1.0125f, (float)sz * 0.281f}, vec3{0.0f, 0.0f, (float)sz});
    }
    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            rivet(vec3{(float)sx * 0.291f, 0.69f, (float)sz * 0.252f}, vec3{(float)sx, 0.0f, 0.0f});
            rivet(vec3{(float)sx * 0.291f, 0.87f, (float)sz * 0.252f}, vec3{(float)sx, 0.0f, 0.0f});
        }
    }

    // legs, brackets, base plates, anchor bolts
    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            vec3 p0{0.205f * sx, 0.548f, 0.185f * sz};
            vec3 p1{0.213f * sx, 0.330f, 0.192f * sz};
            vec3 p2{0.224f * sx, 0.015f, 0.204f * sz};
            m.X = X0;
            m.st = blue;
            m.tube(std::vector<vec3>{p0, p1, p2}, 0.022f, 8);

            m.st = blueDk;
            m.box(vec3{0.205f * sx, 0.539f, 0.185f * sz}, vec3{0.052f, 0.015f, 0.052f});

            float yaw = rng.r(-0.06f, 0.06f);
            m.X = X0 * mTrans(vec3{0.226f * sx, 0.012f, 0.206f * sz}) *
                  mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw));
            m.st = rust;
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.065f, 0.012f, 0.055f});
            m.st = paintChip;
            qY(0.0123f, -0.062f, -0.020f, 0.010f, 0.050f);
            qY(0.0123f, -0.030f, 0.008f, 0.028f, 0.046f);
            m.st = boltMat;
            m.cyl(vec3{-0.044f, 0.006f, 0.0f}, vec3{-0.044f, 0.030f, 0.0f}, 0.014f, 0.010f, 6, true);
            m.cyl(vec3{0.044f, 0.006f, 0.0f}, vec3{0.044f, 0.030f, 0.0f}, 0.014f, 0.010f, 6, true);
            m.X = X0;

            float f_sx = (float)sx, f_sz = (float)sz;
            auto legCenter = [&](float y) -> vec3 {
                float t = (0.330f - y) / (0.330f - 0.015f);
                if (t < 0.0f) t = 0.0f;
                if (t > 1.0f) t = 1.0f;
                return vec3{(0.213f + 0.011f * t) * f_sx, y, (0.192f + 0.012f * t) * f_sz};
            };
            float y0 = 0.055f + rng.r(0.0f, 0.020f);
            float y1 = y0 + rng.r(0.045f, 0.070f);
            float hw = rng.r(0.011f, 0.017f);
            vec3 c0 = legCenter(y0), c1 = legCenter(y1);
            float xa = c0.x + f_sx * 0.0233f;
            float xb = c1.x + f_sx * 0.0233f;
            m.st = rust2;
            if (sx > 0) {
                m.quad(vec3{xa, y0, c0.z + hw}, vec3{xa, y0, c0.z - hw},
                       vec3{xb, y1, c1.z - hw}, vec3{xb, y1, c1.z + hw});
            } else {
                m.quad(vec3{xa, y0, c0.z - hw}, vec3{xa, y0, c0.z + hw},
                       vec3{xb, y1, c1.z + hw}, vec3{xb, y1, c1.z - hw});
            }
            float y0b = 0.050f + rng.r(0.0f, 0.025f);
            float y1b = y0b + rng.r(0.035f, 0.060f);
            float hw2 = rng.r(0.010f, 0.015f);
            vec3 d0 = legCenter(y0b), d1 = legCenter(y1b);
            float za = d0.z + f_sz * 0.0233f;
            float zb = d1.z + f_sz * 0.0233f;
            m.st = rust;
            if (sz > 0) {
                m.quad(vec3{d0.x - hw2, y0b, za}, vec3{d0.x + hw2, y0b, za},
                       vec3{d1.x + hw2, y1b, zb}, vec3{d1.x - hw2, y1b, zb});
            } else {
                m.quad(vec3{d0.x + hw2, y0b, za}, vec3{d0.x - hw2, y0b, za},
                       vec3{d1.x - hw2, y1b, zb}, vec3{d1.x + hw2, y1b, zb});
            }
        }
    }

    m.X = X0;
    m.st = blueDk;
    m.box(vec3{0.0f, 0.514f, 0.185f}, vec3{0.205f, 0.015f, 0.018f});
    m.box(vec3{0.0f, 0.514f, -0.185f}, vec3{0.205f, 0.015f, 0.018f});
    m.box(vec3{0.205f, 0.514f, 0.0f}, vec3{0.018f, 0.015f, 0.185f});
    m.box(vec3{-0.205f, 0.514f, 0.0f}, vec3{0.018f, 0.015f, 0.185f});

    // rust streaks at lower corners and back
    m.st = rust2;
    qX(0.2912f, 0.560f, 0.625f, 0.240f, 0.262f, 1);
    qX(-0.2912f, 0.558f, 0.610f, 0.240f, 0.262f, -1);
    m.st = rust;
    qX(0.2912f, 0.556f, 0.606f, -0.262f, -0.240f, 1);
    qX(-0.2912f, 0.558f, 0.632f, -0.262f, -0.240f, -1);
    m.st = rust2;
    qX(-0.2914f, 0.640f, 0.700f, 0.158f, 0.173f, -1);
    m.st = rust;
    qX(-0.2914f, 0.638f, 0.676f, -0.173f, -0.150f, -1);
    qX(-0.2903f, 0.554f, 0.575f, 0.120f, 0.175f, -1);
    m.st = rust2;
    qX(0.2924f, 0.590f, 0.628f, 0.168f, 0.196f, 1);
    m.st = rust;
    qX(0.2924f, 0.590f, 0.618f, -0.198f, -0.172f, 1);

    // front retrieval door
    m.st = blue;
    m.box(vec3{0.285f, 0.758f, 0.0f}, vec3{0.007f, 0.174f, 0.212f});
    m.st = blueDk;
    m.box(vec3{0.28825f, 0.941f, 0.0f}, vec3{0.01025f, 0.009f, 0.226f});
    m.box(vec3{0.28825f, 0.578f, 0.0f}, vec3{0.01025f, 0.008f, 0.226f});
    m.box(vec3{0.28825f, 0.758f, 0.222f}, vec3{0.01025f, 0.174f, 0.010f});
    m.box(vec3{0.28825f, 0.758f, -0.222f}, vec3{0.01025f, 0.174f, 0.010f});

    // lock
    m.st = steelDk;
    m.box(vec3{0.292f, 0.891f, 0.0f}, vec3{0.003f, 0.038f, 0.048f});
    m.st = steel;
    m.cyl(vec3{0.294f, 0.891f, 0.0f}, vec3{0.306f, 0.891f, 0.0f}, 0.027f, 0.026f, 10, true);
    m.st = steelDk;
    m.cyl(vec3{0.306f, 0.891f, 0.0f}, vec3{0.313f, 0.891f, 0.0f}, 0.015f, 0.015f, 8, true);
    m.st = rubber;
    m.quad(vec3{0.3134f, 0.885f, 0.003f}, vec3{0.3134f, 0.885f, -0.003f},
           vec3{0.3134f, 0.897f, -0.003f}, vec3{0.3134f, 0.897f, 0.003f});
    m.st = steelDk;
    m.box(vec3{0.298f, 0.863f, 0.070f}, vec3{0.006f, 0.009f, 0.024f});

    // placard + text lines
    m.st = paper;
    m.box(vec3{0.2925f, 0.7975f, 0.110f}, vec3{0.0015f, 0.0525f, 0.070f});
    m.st = ink;
    m.quad(vec3{0.2944f, 0.836f, 0.166f}, vec3{0.2944f, 0.836f, 0.052f},
           vec3{0.2944f, 0.844f, 0.052f}, vec3{0.2944f, 0.844f, 0.166f});
    m.quad(vec3{0.2944f, 0.814f, 0.148f}, vec3{0.2944f, 0.814f, 0.052f},
           vec3{0.2944f, 0.822f, 0.052f}, vec3{0.2944f, 0.822f, 0.148f});
    m.quad(vec3{0.2944f, 0.792f, 0.116f}, vec3{0.2944f, 0.792f, 0.052f},
           vec3{0.2944f, 0.800f, 0.052f}, vec3{0.2944f, 0.800f, 0.116f});

    // torn sticker on door
    m.st = paper;
    qX(0.2924f, 0.600f, 0.622f, -0.100f, -0.060f, 1);
    m.st = paper2;
    qX(0.2924f, 0.622f, 0.636f, -0.088f, -0.052f, 1);

    // bottom hinges
    m.st = steelDk;
    m.cyl(vec3{0.296f, 0.570f, 0.100f}, vec3{0.296f, 0.570f, 0.170f}, 0.013f, 0.013f, 8, true);
    m.cyl(vec3{0.296f, 0.570f, -0.170f}, vec3{0.296f, 0.570f, -0.100f}, 0.013f, 0.013f, 8, true);
    m.box(vec3{0.2935f, 0.620f, 0.135f}, vec3{0.0035f, 0.050f, 0.016f});
    m.box(vec3{0.2935f, 0.620f, -0.135f}, vec3{0.0035f, 0.050f, 0.016f});

    // door frame rivets
    rivet(vec3{0.2985f, 0.941f, 0.150f}, vec3{1.0f, 0.0f, 0.0f});
    rivet(vec3{0.2985f, 0.941f, -0.150f}, vec3{1.0f, 0.0f, 0.0f});
    rivet(vec3{0.2985f, 0.578f, 0.150f}, vec3{1.0f, 0.0f, 0.0f});
    rivet(vec3{0.2985f, 0.578f, -0.150f}, vec3{1.0f, 0.0f, 0.0f});
    rivet(vec3{0.2985f, 0.760f, 0.222f}, vec3{1.0f, 0.0f, 0.0f});
    rivet(vec3{0.2985f, 0.760f, -0.222f}, vec3{1.0f, 0.0f, 0.0f});

    // upper insertion flap with handle
    m.st = steelDk;
    m.cyl(vec3{0.292f, 1.290f, -0.112f}, vec3{0.292f, 1.290f, 0.112f}, 0.013f, 0.013f, 8, true);
    m.st = blueDk;
    m.box(vec3{0.285f, 1.298f, 0.0f}, vec3{0.007f, 0.010f, 0.095f});

    const float FR = 0.302f, BR = 0.292f, FT = 0.290f, BT = 0.280f, FZ = 0.150f;
    const float Y0 = 1.140f, Y1 = 1.212f, Y2 = 1.282f;
    m.st = blue;
    m.quad(vec3{FR, Y0, FZ}, vec3{FR, Y0, -FZ}, vec3{FR, Y1, -FZ}, vec3{FR, Y1, FZ});
    m.quad(vec3{FR, Y1, FZ}, vec3{FR, Y1, -FZ}, vec3{FT, Y2, -FZ}, vec3{FT, Y2, FZ});
    m.quad(vec3{FR, Y0, FZ}, vec3{BR, Y0, FZ}, vec3{BR, Y0, -FZ}, vec3{FR, Y0, -FZ});
    m.quad(vec3{FR, Y0, FZ}, vec3{FR, Y1, FZ}, vec3{BR, Y1, FZ}, vec3{BR, Y0, FZ});
    m.quad(vec3{FR, Y1, FZ}, vec3{FT, Y2, FZ}, vec3{BT, Y2, FZ}, vec3{BR, Y1, FZ});
    m.quad(vec3{FR, Y0, -FZ}, vec3{BR, Y0, -FZ}, vec3{BR, Y1, -FZ}, vec3{FR, Y1, -FZ});
    m.quad(vec3{FR, Y1, -FZ}, vec3{BR, Y1, -FZ}, vec3{BT, Y2, -FZ}, vec3{FT, Y2, -FZ});
    m.quad(vec3{BR, Y0, -FZ}, vec3{BR, Y0, FZ}, vec3{BR, Y1, FZ}, vec3{BR, Y1, -FZ});
    m.quad(vec3{BR, Y1, -FZ}, vec3{BR, Y1, FZ}, vec3{BT, Y2, FZ}, vec3{BT, Y2, -FZ});

    m.st = rubber;
    m.box(vec3{0.297f, 1.137f, 0.0f}, vec3{0.006f, 0.004f, 0.152f});

    // mail slot gasket and dark opening
    m.st = gasket;
    m.quad(vec3{0.2792f, 1.100f, 0.158f}, vec3{0.2792f, 1.100f, -0.158f},
           vec3{0.2792f, 1.136f, -0.158f}, vec3{0.2792f, 1.136f, 0.158f});
    m.st = rubber;
    m.quad(vec3{0.2798f, 1.108f, 0.148f}, vec3{0.2798f, 1.108f, -0.148f},
           vec3{0.2798f, 1.130f, -0.148f}, vec3{0.2798f, 1.130f, 0.148f});
    m.st = blue;
    m.box(vec3{0.284f, 1.094f, 0.0f}, vec3{0.006f, 0.006f, 0.168f});

    // pull handle
    m.st = steelDk;
    m.box(vec3{0.3055f, 1.166f, 0.112f}, vec3{0.0035f, 0.020f, 0.020f});
    m.box(vec3{0.3055f, 1.166f, -0.112f}, vec3{0.0035f, 0.020f, 0.020f});
    m.st = steel;
    m.cyl(vec3{0.307f, 1.166f, 0.112f}, vec3{0.332f, 1.166f, 0.112f}, 0.009f, 0.009f, 6, true);
    m.cyl(vec3{0.307f, 1.166f, -0.112f}, vec3{0.332f, 1.166f, -0.112f}, 0.009f, 0.009f, 6, true);
    m.cyl(vec3{0.333f, 1.166f, -0.128f}, vec3{0.333f, 1.166f, 0.128f}, 0.011f, 0.011f, 8, true);

    // back access plate, rail, stickers and residue
    m.st = blue;
    m.box(vec3{-0.2845f, 0.785f, 0.0f}, vec3{0.0065f, 0.150f, 0.175f});
    m.st = blueDk;
    m.box(vec3{-0.282f, 0.564f, 0.0f}, vec3{0.008f, 0.012f, 0.235f});

    rivet(vec3{-0.291f, 0.660f, 0.150f}, vec3{-1.0f, 0.0f, 0.0f});
    rivet(vec3{-0.291f, 0.660f, -0.150f}, vec3{-1.0f, 0.0f, 0.0f});
    rivet(vec3{-0.291f, 0.910f, 0.150f}, vec3{-1.0f, 0.0f, 0.0f});
    rivet(vec3{-0.291f, 0.910f, -0.150f}, vec3{-1.0f, 0.0f, 0.0f});

    m.st = residue;
    qX(-0.2913f, 0.845f, 0.878f, 0.045f, 0.150f, -1);
    qX(-0.2912f, 0.878f, 0.902f, 0.085f, 0.138f, -1);
    m.st = paper;
    qX(-0.2918f, 0.855f, 0.886f, 0.058f, 0.138f, -1);
    m.st = paper2;
    qX(-0.2918f, 0.886f, 0.908f, 0.070f, 0.118f, -1);
    qX(-0.2918f, 0.862f, 0.892f, 0.142f, 0.162f, -1);
    m.st = residue;
    qX(-0.2914f, 0.655f, 0.705f, -0.140f, -0.078f, -1);
    m.st = paper;
    qX(-0.2918f, 0.664f, 0.696f, -0.132f, -0.084f, -1);

    m.X = X0;
}
static void dsPayphone(MB &m) {
  if (NightMesh::append<grid_placed_dsPayphone>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(2002);

    auto steel      = S(0xB8BCC0, M_METAL, 0.34f, 0.0f, 0.85f);
    auto steelMid   = S(0xA7ABAF, M_METAL, 0.30f, 0.0f, 0.88f);
    auto steelDark  = S(0x84888C, M_METAL, 0.46f, 0.0f, 0.78f);
    auto steelBrt   = S(0xD2D5D8, M_METAL, 0.22f, 0.0f, 0.90f);
    auto castDark   = S(0x4A4E52, M_METAL, 0.58f, 0.0f, 0.55f);
    auto chrome     = S(0xD8DBDE, M_METAL, 0.16f, 0.0f, 0.95f);
    auto black      = S(0x121316, M_PLAIN, 0.52f, 0.0f, 0.0f);
    auto rubber     = S(0x0D0E10, M_RUBBER, 0.82f, 0.0f, 0.0f);
    auto blackMetal = S(0x1B1D20, M_METAL, 0.42f, 0.0f, 0.50f);
    auto keyCol     = S(0x2B2E31, M_METAL, 0.44f, 0.0f, 0.55f);
    auto legendCol  = S(0xEAEAE4, M_PLAIN, 0.45f, 0.35f, 0.0f);
    auto screenCol  = S(0x9FC79A, M_PLAIN, 0.35f, 0.45f, 0.10f);
    auto screenTxt  = S(0x263A2A, M_PLAIN, 0.50f, 0.0f, 0.0f);
    auto glowCol    = S(0xFFF6DE, M_PLAIN, 0.50f, 1.0f, 0.0f);
    auto ledGreen   = S(0x40E070, M_PLAIN, 0.30f, 0.80f, 0.0f);
    auto ledRed     = S(0xE03A2A, M_PLAIN, 0.40f, 0.60f, 0.0f);
    auto yellowCov  = S(0xE2B21B, M_PLAIN, 0.62f, 0.0f, 0.0f);
    auto paperCol   = S(0xEAE4D2, M_PLAIN, 0.85f, 0.0f, 0.0f);
    auto stRed      = S(0xC22A2A, M_PLAIN, 0.55f, 0.0f, 0.0f);
    auto stWhite    = S(0xF2EEE2, M_PLAIN, 0.60f, 0.0f, 0.0f);
    auto stBlue     = S(0x2C5FA8, M_PLAIN, 0.60f, 0.0f, 0.0f);
    auto stYellow   = S(0xE0B832, M_PLAIN, 0.58f, 0.0f, 0.0f);
    auto stBlack    = S(0x1E1F22, M_PLAIN, 0.62f, 0.0f, 0.0f);
    auto gumPink    = S(0xD8A0A8, M_RUBBER, 0.75f, 0.0f, 0.0f);
    auto gumGrey    = S(0x9A9690, M_RUBBER, 0.80f, 0.0f, 0.0f);
    auto scratchD   = S(0x5B5E61, M_METAL, 0.60f, 0.0f, 0.40f);
    auto scratchL   = S(0xE4E6E8, M_METAL, 0.25f, 0.0f, 0.85f);
    auto rustCol    = S(0x7A4A2C, M_METAL, 0.82f, 0.0f, 0.25f);
    auto flapCol    = S(0x232528, M_METAL, 0.50f, 0.0f, 0.45f);
    auto ridgeCol   = S(0x3A3D40, M_METAL, 0.50f, 0.0f, 0.60f);
    auto grilleCol  = S(0x2A2C2F, M_PLAIN, 0.60f, 0.0f, 0.0f);
    auto bookBar    = S(0x8E1F1F, M_PLAIN, 0.55f, 0.0f, 0.0f);

    auto decal = [&](vec3 pos, vec3 rv, vec3 uv, float hw, float hh, float ang, auto fin) {
        float ca = std::cos(ang);
        float sa = std::sin(ang);
        vec3 rr = rv * ca + uv * sa;
        vec3 uu = uv * ca - rv * sa;
        m.st = fin;
        m.quad(pos - rr * hw - uu * hh, pos + rr * hw - uu * hh,
               pos + rr * hw + uu * hh, pos - rr * hw + uu * hh);
    };

    // ---- base plates, anchor bolts, posts ----
    for (int s = -1; s <= 1; s += 2) {
        float pz = s * 0.28f;
        m.st = steelDark;
        m.roundBox(vec3{-0.19f, 0.009f, pz}, vec3{0.098f, 0.009f, 0.098f}, 0.004f);
        m.st = steel;
        m.cyl(vec3{-0.19f, 0.016f, pz}, vec3{-0.19f, 0.048f, pz}, 0.056f, 0.048f, 14, true);
        m.cyl(vec3{-0.19f, 0.040f, pz}, vec3{-0.19f, 1.050f, pz}, 0.040f, 0.036f, 14, true);
        m.st = steelDark;
        m.cyl(vec3{-0.19f, 1.018f, pz}, vec3{-0.19f, 1.050f, pz}, 0.052f, 0.056f, 14, true);
        m.st = rustCol;
        m.cyl(vec3{-0.19f, 0.052f, pz}, vec3{-0.19f, 0.074f, pz}, 0.0418f, 0.0412f, 14, false);
        for (int ix = -1; ix <= 1; ix += 2) {
            for (int iz = -1; iz <= 1; iz += 2) {
                float bx = -0.19f + ix * 0.068f;
                float bz = pz + iz * 0.068f;
                m.st = steelDark;
                m.cyl(vec3{bx, 0.015f, bz}, vec3{bx, 0.038f, bz}, 0.014f, 0.0125f, 6, true);
                m.st = rustCol;
                m.cyl(vec3{bx, 0.038f, bz}, vec3{bx, 0.047f, bz}, 0.006f, 0.005f, 6, true);
            }
        }
    }
    m.st = steelDark;
    m.cyl(vec3{-0.19f, 0.720f, -0.28f}, vec3{-0.19f, 0.720f, 0.28f}, 0.022f, 0.022f, 10, false);

    // ---- back wall and trim ----
    m.st = steel;
    m.box(vec3{-0.24f, 1.55f, 0.0f}, vec3{0.010f, 0.500f, 0.380f});
    m.st = steelDark;
    m.box(vec3{-0.227f, 2.030f, 0.0f}, vec3{0.0035f, 0.014f, 0.365f});
    m.box(vec3{-0.227f, 1.070f, 0.0f}, vec3{0.0035f, 0.014f, 0.365f});
    m.box(vec3{-0.227f, 1.550f, 0.352f}, vec3{0.0035f, 0.466f, 0.014f});
    m.box(vec3{-0.227f, 1.550f, -0.352f}, vec3{0.0035f, 0.466f, 0.014f});
    m.box(vec3{-0.227f, 1.550f, 0.0f}, vec3{0.0030f, 0.006f, 0.338f});
    for (int s = -1; s <= 1; s += 2) {
        for (int i = 0; i < 4; ++i) {
            float ry = 1.20f + i * 0.24f;
            m.st = steelBrt;
            m.cyl(vec3{-0.231f, ry, s * 0.30f}, vec3{-0.2215f, ry, s * 0.30f}, 0.010f, 0.0075f, 6, true);
        }
    }

    // ---- side walls ----
    for (int s = -1; s <= 1; s += 2) {
        float sz = s * 0.37f;
        m.st = steel;
        m.box(vec3{-0.06f, 1.55f, sz}, vec3{0.190f, 0.500f, 0.010f});
        m.st = steelMid;
        m.box(vec3{-0.06f, 1.55f, s * 0.3805f}, vec3{0.155f, 0.430f, 0.0025f});
        m.st = steelDark;
        m.box(vec3{-0.06f, 1.52f, s * 0.3840f}, vec3{0.158f, 0.006f, 0.0025f});
        m.st = steelDark;
        m.cyl(vec3{0.128f, 1.05f, sz}, vec3{0.128f, 2.05f, sz}, 0.012f, 0.012f, 8, true);
        for (int i = 0; i < 4; ++i) {
            float ry = 1.15f + i * 0.266f;
            m.st = steelBrt;
            m.cyl(vec3{0.112f, ry, s * 0.379f}, vec3{0.112f, ry, s * 0.391f}, 0.011f, 0.0075f, 6, true);
        }
    }

    // ---- roof with light strip ----
    m.st = steel;
    m.box(vec3{-0.075f, 2.082f, 0.0f}, vec3{0.195f, 0.032f, 0.400f});
    m.box(vec3{-0.055f, 2.116f, 0.0f}, vec3{0.225f, 0.004f, 0.415f});
    m.st = steelDark;
    m.box(vec3{0.107f, 2.0795f, 0.0f}, vec3{0.043f, 0.0325f, 0.400f});
    m.st = glowCol;
    m.box(vec3{0.152f, 2.077f, 0.0f}, vec3{0.006f, 0.020f, 0.305f});
    m.st = blackMetal;
    m.box(vec3{0.153f, 2.102f, 0.0f}, vec3{0.0045f, 0.005f, 0.308f});
    m.box(vec3{0.153f, 2.052f, 0.0f}, vec3{0.0045f, 0.005f, 0.308f});
    m.box(vec3{0.153f, 2.077f, 0.318f}, vec3{0.0045f, 0.028f, 0.010f});
    m.box(vec3{0.153f, 2.077f, -0.318f}, vec3{0.0045f, 0.028f, 0.010f});
    for (int i = -1; i <= 1; ++i) {
        m.box(vec3{0.157f, 2.077f, i * 0.110f}, vec3{0.0035f, 0.021f, 0.004f});
    }
    m.st = steelDark;
    m.box(vec3{0.100f, 2.035f, 0.354f}, vec3{0.025f, 0.020f, 0.006f});
    m.box(vec3{0.100f, 2.035f, -0.354f}, vec3{0.025f, 0.020f, 0.006f});

    // ---- phone mount ----
    m.st = castDark;
    m.roundBox(vec3{-0.2225f, 1.530f, 0.0f}, vec3{0.0075f, 0.235f, 0.235f}, 0.006f);
    m.box(vec3{-0.1375f, 1.520f, 0.0f}, vec3{0.0775f, 0.145f, 0.150f});
    m.st = steelDark;
    m.box(vec3{-0.074f, 1.520f, 0.0f}, vec3{0.019f, 0.168f, 0.176f});
    m.st = steelBrt;
    for (int iy = -1; iy <= 1; iy += 2) {
        for (int iz = -1; iz <= 1; iz += 2) {
            float by = 1.53f + iy * 0.195f;
            float bz = iz * 0.195f;
            m.cyl(vec3{-0.217f, by, bz}, vec3{-0.203f, by, bz}, 0.014f, 0.010f, 6, true);
        }
    }

    // ---- housing ----
    m.st = steel;
    m.roundBox(vec3{0.020f, 1.510f, 0.0f}, vec3{0.080f, 0.210f, 0.210f}, 0.014f);
    m.st = steelBrt;
    m.box(vec3{0.101f, 1.510f, 0.0f}, vec3{0.002f, 0.188f, 0.188f});
    const float FX = 0.103f;

    for (int s = -1; s <= 1; s += 2) {
        m.st = steelBrt;
        m.cyl(vec3{-0.020f, 1.365f, s * 0.208f}, vec3{-0.020f, 1.365f, s * 0.221f}, 0.010f, 0.007f, 6, true);
        m.cyl(vec3{-0.020f, 1.655f, s * 0.208f}, vec3{-0.020f, 1.655f, s * 0.221f}, 0.010f, 0.007f, 6, true);
    }

    // ---- handset cradle ----
    m.st = steelDark;
    m.box(vec3{0.104f, 1.535f, 0.132f}, vec3{0.004f, 0.135f, 0.032f});
    m.st = blackMetal;
    m.box(vec3{0.126f, 1.590f, 0.098f}, vec3{0.020f, 0.010f, 0.007f});
    m.box(vec3{0.126f, 1.590f, 0.166f}, vec3{0.020f, 0.010f, 0.007f});
    m.box(vec3{0.126f, 1.480f, 0.098f}, vec3{0.020f, 0.010f, 0.007f});
    m.box(vec3{0.126f, 1.480f, 0.166f}, vec3{0.020f, 0.010f, 0.007f});

    // ---- handset ----
    m.st = black;
    m.roundBox(vec3{0.132f, 1.535f, 0.132f}, vec3{0.024f, 0.070f, 0.029f}, 0.016f);
    m.roundBox(vec3{0.138f, 1.635f, 0.132f}, vec3{0.031f, 0.038f, 0.046f}, 0.020f);
    m.roundBox(vec3{0.142f, 1.435f, 0.132f}, vec3{0.034f, 0.040f, 0.050f}, 0.020f);
    m.st = grilleCol;
    for (int i = 0; i < 2; ++i) {
        float gy = (i == 0) ? -0.007f : 0.007f;
        m.box(vec3{0.1705f, 1.635f + gy, 0.132f}, vec3{0.0018f, 0.0030f, 0.024f});
        m.box(vec3{0.1775f, 1.435f + gy, 0.132f}, vec3{0.0018f, 0.0030f, 0.028f});
    }

    // ---- armored cord ----
    m.st = rubber;
    m.cyl(vec3{0.143f, 1.408f, 0.131f}, vec3{0.157f, 1.364f, 0.141f}, 0.016f, 0.012f, 10, true);
    std::vector<vec3> cable = {
        vec3{0.148f, 1.400f, 0.134f}, vec3{0.160f, 1.352f, 0.142f},
        vec3{0.171f, 1.306f, 0.150f}, vec3{0.180f, 1.258f, 0.157f},
        vec3{0.173f, 1.220f, 0.160f}, vec3{0.149f, 1.192f, 0.158f},
        vec3{0.117f, 1.184f, 0.154f}, vec3{0.087f, 1.196f, 0.150f},
        vec3{0.065f, 1.228f, 0.148f}, vec3{0.052f, 1.268f, 0.150f},
        vec3{0.048f, 1.312f, 0.153f}
    };
    m.tube(cable, 0.012f, 8);
    m.st = rubber;
    m.cyl(vec3{0.048f, 1.314f, 0.153f}, vec3{0.047f, 1.286f, 0.150f}, 0.017f, 0.014f, 10, true);

    // ---- keypad ----
    m.st = castDark;
    m.box(vec3{0.104f, 1.537f, -0.095f}, vec3{0.004f, 0.105f, 0.085f});
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 3; ++col) {
            float ky = 1.612f - row * 0.050f;
            float kz = -0.145f + col * 0.050f;
            m.st = keyCol;
            m.box(vec3{0.1115f, ky, kz}, vec3{0.0055f, 0.019f, 0.019f});
            decal(vec3{0.1174f, ky, kz}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
                  0.009f, 0.006f, 0.0f, legendCol);
        }
    }

    // ---- display ----
    m.st = blackMetal;
    m.box(vec3{0.105f, 1.671f, -0.095f}, vec3{0.0045f, 0.021f, 0.086f});
    m.st = screenCol;
    m.box(vec3{0.1105f, 1.670f, -0.097f}, vec3{0.0025f, 0.014f, 0.072f});
    m.st = ledRed;
    m.box(vec3{0.1100f, 1.670f, -0.0155f}, vec3{0.0020f, 0.004f, 0.003f});
    decal(vec3{0.1134f, 1.676f, -0.130f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.030f, 0.0025f, 0.0f, screenTxt);
    decal(vec3{0.1134f, 1.676f, -0.060f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.022f, 0.0025f, 0.0f, screenTxt);
    decal(vec3{0.1134f, 1.664f, -0.115f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.045f, 0.0020f, 0.0f, screenTxt);

    // ---- coin slot ----
    m.st = steelDark;
    m.box(vec3{0.1035f, 1.575f, 0.040f}, vec3{0.0035f, 0.080f, 0.034f});
    m.st = chrome;
    m.box(vec3{0.1085f, 1.580f, 0.027f}, vec3{0.0025f, 0.055f, 0.004f});
    m.box(vec3{0.1085f, 1.580f, 0.053f}, vec3{0.0025f, 0.055f, 0.004f});
    m.box(vec3{0.1085f, 1.636f, 0.040f}, vec3{0.0025f, 0.004f, 0.009f});
    m.box(vec3{0.1085f, 1.524f, 0.040f}, vec3{0.0025f, 0.004f, 0.009f});
    m.st = black;
    m.box(vec3{0.1075f, 1.580f, 0.040f}, vec3{0.0025f, 0.050f, 0.0065f});
    decal(vec3{0.1073f, 1.508f, 0.025f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.018f, 0.0016f, 0.60f, scratchD);
    decal(vec3{0.1073f, 1.647f, 0.062f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.012f, 0.0014f, -0.30f, scratchL);
    decal(vec3{0.1075f, 1.512f, 0.040f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.012f, 0.0030f, 0.0f, legendCol);
    decal(vec3{0.1075f, 1.647f, 0.040f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.010f, 0.0028f, 0.0f, legendCol);

    // ---- card reader ----
    m.st = castDark;
    m.box(vec3{0.1035f, 1.380f, -0.135f}, vec3{0.0035f, 0.045f, 0.040f});
    m.st = black;
    m.box(vec3{0.1070f, 1.378f, -0.135f}, vec3{0.0020f, 0.029f, 0.0055f});
    m.st = chrome;
    m.box(vec3{0.1080f, 1.380f, -0.150f}, vec3{0.0035f, 0.031f, 0.0030f});
    m.box(vec3{0.1080f, 1.380f, -0.120f}, vec3{0.0035f, 0.031f, 0.0030f});
    m.st = ledGreen;
    m.box(vec3{0.1080f, 1.418f, -0.135f}, vec3{0.0025f, 0.0030f, 0.0060f});
    decal(vec3{0.1074f, 1.3415f, -0.135f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.018f, 0.0025f, 0.0f, legendCol);

    // ---- lock ----
    m.st = steelDark;
    m.cyl(vec3{0.102f, 1.380f, -0.060f}, vec3{0.1125f, 1.380f, -0.060f}, 0.021f, 0.019f, 12, true);
    m.st = chrome;
    m.cyl(vec3{0.1125f, 1.380f, -0.060f}, vec3{0.1160f, 1.380f, -0.060f}, 0.0135f, 0.0130f, 10, true);
    m.X = X0 * mTrans(vec3{0.1155f, 1.380f, -0.060f}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, 0.55f));
    m.st = black;
    m.box(vec3{0.0015f, 0.0f, 0.0f}, vec3{0.0016f, 0.0085f, 0.0026f});
    m.X = X0;

    // ---- coin return ----
    m.st = steelDark;
    m.box(vec3{0.1035f, 1.415f, 0.040f}, vec3{0.0035f, 0.065f, 0.038f});
    m.st = black;
    m.box(vec3{0.1075f, 1.405f, 0.040f}, vec3{0.0025f, 0.034f, 0.026f});
    m.X = X0 * mTrans(vec3{0.109f, 1.437f, 0.040f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, 0.10f));
    m.st = flapCol;
    m.roundBox(vec3{0.001f, -0.028f, 0.0f}, vec3{0.0035f, 0.028f, 0.023f}, 0.003f);
    m.st = ridgeCol;
    m.box(vec3{0.0050f, -0.020f, 0.0f}, vec3{0.0008f, 0.0022f, 0.014f});
    m.box(vec3{0.0050f, -0.008f, 0.0f}, vec3{0.0008f, 0.0022f, 0.014f});
    m.X = X0;
    m.st = blackMetal;
    m.cyl(vec3{0.108f, 1.4385f, 0.014f}, vec3{0.108f, 1.4385f, 0.066f}, 0.005f, 0.005f, 6, true);

    // ---- phonebook holder ----
    m.st = steelDark;
    m.box(vec3{0.0475f, 1.168f, 0.0f}, vec3{0.0825f, 0.008f, 0.124f});
    m.box(vec3{0.027f, 1.230f, 0.118f}, vec3{0.057f, 0.070f, 0.006f});
    m.box(vec3{0.027f, 1.230f, -0.118f}, vec3{0.057f, 0.070f, 0.006f});
    m.box(vec3{-0.024f, 1.230f, 0.0f}, vec3{0.006f, 0.070f, 0.118f});
    m.box(vec3{0.123f, 1.2015f, 0.0f}, vec3{0.006f, 0.0335f, 0.124f});
    m.st = steelBrt;
    for (int s = -1; s <= 1; s += 2) {
        m.cyl(vec3{0.070f, 1.255f, s * 0.123f}, vec3{0.070f, 1.255f, s * 0.133f}, 0.008f, 0.006f, 6, true);
    }

    // ---- phonebook ----
    m.st = paperCol;
    m.box(vec3{0.095f, 1.234f, 0.0f}, vec3{0.019f, 0.058f, 0.098f});
    m.st = yellowCov;
    m.box(vec3{0.115f, 1.235f, 0.0f}, vec3{0.0020f, 0.059f, 0.101f});
    m.box(vec3{0.0745f, 1.235f, 0.0f}, vec3{0.0015f, 0.059f, 0.101f});
    decal(vec3{0.1174f, 1.276f, -0.015f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.060f, 0.006f, 0.0f, bookBar);
    decal(vec3{0.1174f, 1.261f, -0.025f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.036f, 0.004f, 0.0f, bookBar);
    decal(vec3{0.1175f, 1.250f, 0.055f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.022f, 0.009f, 0.04f, stWhite);

    // ---- chewing gum ----
    m.st = gumPink;
    m.ball(vec3{0.055f, 1.156f, -0.052f}, vec3{0.022f, 0.010f, 0.026f}, 8, 5);
    m.ball(vec3{0.060f, 1.165f, 0.3845f}, vec3{0.024f, 0.016f, 0.008f}, 8, 5);
    m.st = gumGrey;
    m.ball(vec3{-0.228f, 1.130f, -0.180f}, vec3{0.009f, 0.018f, 0.022f}, 8, 5);

    // ---- stickers ----
    decal(vec3{0.000f, 1.300f, 0.3838f}, vec3{1.0f, 0.0f, 0.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.062f, 0.085f, 0.08f, stRed);
    decal(vec3{0.000f, 1.302f, 0.3848f}, vec3{1.0f, 0.0f, 0.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.050f, 0.062f, 0.08f, stWhite);
    decal(vec3{0.005f, 1.302f, 0.3858f}, vec3{1.0f, 0.0f, 0.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.032f, 0.020f, 0.08f, stBlue);

    decal(vec3{-0.060f, 1.700f, -0.3838f}, vec3{-1.0f, 0.0f, 0.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.045f, 0.060f, -0.06f, stWhite);
    decal(vec3{-0.060f, 1.703f, -0.3848f}, vec3{-1.0f, 0.0f, 0.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.033f, 0.038f, -0.06f, stRed);

    decal(vec3{-0.2295f, 1.880f, 0.220f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.056f, 0.038f, -0.05f, stWhite);
    decal(vec3{-0.2285f, 1.882f, 0.220f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.040f, 0.022f, -0.05f, stBlue);

    decal(vec3{0.030f, 1.620f, 0.2104f}, vec3{1.0f, 0.0f, 0.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.024f, 0.013f, -0.06f, stWhite);
    decal(vec3{0.031f, 1.620f, 0.2112f}, vec3{1.0f, 0.0f, 0.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.016f, 0.004f, -0.06f, stBlack);

    decal(vec3{0.028f, 1.372f, -0.2104f}, vec3{-1.0f, 0.0f, 0.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.026f, 0.034f, 0.12f, stYellow);
    decal(vec3{0.030f, 1.372f, -0.2114f}, vec3{-1.0f, 0.0f, 0.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.017f, 0.020f, 0.12f, stBlack);

    decal(vec3{0.020f, 1.620f, -0.3595f}, vec3{1.0f, 0.0f, 0.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.045f, 0.030f, 0.06f, stRed);
    decal(vec3{0.022f, 1.620f, -0.3585f}, vec3{1.0f, 0.0f, 0.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.032f, 0.017f, 0.06f, stWhite);

    // ---- scratches: face plate ----
    decal(vec3{FX + 0.0004f, 1.350f, 0.128f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.028f, 0.0022f, 0.35f, scratchD);
    decal(vec3{FX + 0.0004f, 1.362f, 0.102f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.020f, 0.0018f, -0.55f, scratchL);
    decal(vec3{FX + 0.0004f, 1.338f, 0.095f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.016f, 0.0018f, 0.12f, scratchD);
    decal(vec3{FX + 0.0004f, 1.336f, 0.148f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.012f, 0.0016f, -0.25f, scratchL);
    decal(vec3{FX + 0.0004f, 1.328f, -0.050f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.035f, 0.0016f, 0.05f, scratchD);
    decal(vec3{FX + 0.0004f, 1.328f, 0.095f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.022f, 0.0016f, -0.10f, scratchL);
    decal(vec3{FX + 0.0004f, 1.4285f, -0.110f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.030f, 0.0015f, 0.02f, scratchD);

    // ---- scratches: keypad bezel ----
    decal(vec3{0.1084f, 1.438f, -0.100f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.030f, 0.0015f, 0.03f, scratchD);

    // ---- scratches: housing sides ----
    decal(vec3{0.005f, 1.500f, 0.2104f}, vec3{1.0f, 0.0f, 0.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.050f, 0.0025f, 0.60f, scratchD);
    decal(vec3{0.020f, 1.570f, 0.2104f}, vec3{1.0f, 0.0f, 0.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.035f, 0.0020f, -0.35f, scratchL);
    decal(vec3{0.010f, 1.440f, 0.2104f}, vec3{1.0f, 0.0f, 0.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.030f, 0.0020f, 0.15f, scratchD);
    decal(vec3{0.000f, 1.520f, -0.2104f}, vec3{-1.0f, 0.0f, 0.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.045f, 0.0025f, -0.50f, scratchD);
    decal(vec3{0.015f, 1.460f, -0.2104f}, vec3{-1.0f, 0.0f, 0.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.030f, 0.0020f, 0.30f, scratchL);
    decal(vec3{0.005f, 1.620f, -0.2104f}, vec3{-1.0f, 0.0f, 0.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.040f, 0.0020f, -0.20f, scratchD);

    // ---- scratches: back wall ----
    decal(vec3{-0.2295f, 1.860f, -0.250f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.040f, 0.0025f, 0.40f, scratchD);
    decal(vec3{-0.2295f, 1.180f, 0.150f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.030f, 0.0020f, -0.30f, scratchL);
    decal(vec3{-0.2295f, 1.220f, -0.220f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.028f, 0.0020f, 0.20f, scratchD);
    decal(vec3{-0.2295f, 1.900f, -0.280f}, vec3{0.0f, 0.0f, -1.0f}, vec3{0.0f, 1.0f, 0.0f},
          0.030f, 0.0020f, -0.50f, scratchL);

    // ---- scratches: inner walls ----
    for (int s = -1; s <= 1; s += 2) {
        vec3 rv = vec3{-float(s), 0.0f, 0.0f};
        float iz = s * 0.3595f;
        decal(vec3{-0.050f, 1.600f + s * 0.100f, iz}, rv, vec3{0.0f, 1.0f, 0.0f},
              0.040f, 0.0022f, 0.20f, scratchD);
        decal(vec3{0.000f, 1.420f - s * 0.050f, iz}, rv, vec3{0.0f, 1.0f, 0.0f},
              0.030f, 0.0020f, -0.40f, scratchL);
        decal(vec3{-0.060f, 1.800f + s * 0.060f, iz}, rv, vec3{0.0f, 1.0f, 0.0f},
              0.025f, 0.0020f, 0.50f, scratchD);
    }

    // ---- scratches: outer side panels ----
    for (int s = -1; s <= 1; s += 2) {
        vec3 rv = vec3{float(s), 0.0f, 0.0f};
        float oz = s * 0.3833f;
        decal(vec3{-0.150f, 1.700f + s * 0.050f, oz}, rv, vec3{0.0f, 1.0f, 0.0f},
              0.050f, 0.0025f, 0.50f, scratchD);
        decal(vec3{0.020f, 1.820f - s * 0.030f, oz}, rv, vec3{0.0f, 1.0f, 0.0f},
              0.040f, 0.0020f, -0.30f, scratchL);
        decal(vec3{-0.120f, 1.400f + s * 0.040f, oz}, rv, vec3{0.0f, 1.0f, 0.0f},
              0.030f, 0.0020f, 0.20f, scratchD);
        for (int i = 0; i < 3; ++i) {
            float rx = rng.r(-0.170f, 0.040f);
            float ry = rng.r(1.150f, 1.920f);
            float hw = rng.r(0.015f, 0.042f);
            float an = rng.r(-0.60f, 0.60f);
            if (rng.chance(0.4f)) {
                decal(vec3{rx, ry, s * 0.3832f}, rv, vec3{0.0f, 1.0f, 0.0f},
                      hw, 0.0020f, an, scratchL);
            } else {
                decal(vec3{rx, ry, s * 0.3832f}, rv, vec3{0.0f, 1.0f, 0.0f},
                      hw, 0.0020f, an, scratchD);
            }
        }
    }

    m.X = X0;
}
static void dsDumpster(MB &m, unsigned paint)
{
  if (NightMesh::append<grid_placed_dsDumpster>(m, 123u, paint)) return;
    const mat4 X0 = m.X;
    Rng rng(7411);

    auto fPaint   = S(paint, M_METAL, 0.52f, 0.0f, 0.28f);
    auto fPaintW  = S(paint, M_METAL, 0.68f, 0.0f, 0.18f);
    auto fRib     = S(paint, M_METAL, 0.58f, 0.0f, 0.22f);
    auto fRust    = S(0x7A3D1A, M_METAL, 0.94f, 0.0f, 0.05f);
    auto fRust2   = S(0x552811, M_METAL, 0.97f, 0.0f, 0.02f);
    auto fRust3   = S(0x9A5326, M_METAL, 0.90f, 0.0f, 0.08f);
    auto fPrimer  = S(0x9C9D97, M_METAL, 0.74f, 0.0f, 0.18f);
    auto fSteel   = S(0x898C8E, M_METAL, 0.34f, 0.0f, 0.86f);
    auto fZinc    = S(0x777B7E, M_METAL, 0.48f, 0.0f, 0.70f);
    auto fPlast   = S(0x18191B, M_PLAIN, 0.46f, 0.0f, 0.0f);
    auto fPlast2  = S(0x232528, M_PLAIN, 0.60f, 0.0f, 0.0f);
    auto fRubber  = S(0x121213, M_RUBBER, 0.94f, 0.0f, 0.0f);
    auto fGrip    = S(0x1B1C1E, M_GRIP, 0.86f, 0.0f, 0.0f);
    auto fInside  = S(0x463C34, M_METAL, 0.92f, 0.0f, 0.05f);
    auto fDark    = S(0x2B2622, M_METAL, 0.93f, 0.0f, 0.08f);

    auto fBag1 = S(0x1D1E20, M_PLAIN, 0.42f, 0.0f, 0.0f);
    auto fBag2 = S(0x23405E, M_PLAIN, 0.48f, 0.0f, 0.0f);
    auto fBag3 = S(0xB9B4A6, M_PLAIN, 0.60f, 0.0f, 0.0f);
    auto fBag4 = S(0x2E3B2A, M_PLAIN, 0.50f, 0.0f, 0.0f);
    auto fCard    = S(0xB08652, M_PLAIN, 0.92f, 0.0f, 0.0f);
    auto fCard2   = S(0x8E6A3F, M_PLAIN, 0.94f, 0.0f, 0.0f);
    auto fTape    = S(0xC8B284, M_PLAIN, 0.55f, 0.0f, 0.0f);
    auto fGlassG  = S(0x2C5A2E, M_PLAIN, 0.12f, 0.0f, 0.25f);
    auto fGlassB  = S(0x4A2A12, M_PLAIN, 0.12f, 0.0f, 0.25f);
    auto fGlassC  = S(0x86A7A9, M_PLAIN, 0.15f, 0.0f, 0.20f);
    auto fLabel   = S(0xD8D2C0, M_PLAIN, 0.70f, 0.0f, 0.0f);

    const float yBot = 0.16f, yTop = 0.975f, yKink = 0.66f;
    const float hxBot = 0.945f, hxMid = 0.985f, hxTop = 1.016f;
    const float hzBot = 0.628f, hzMid = 0.672f, hzTop = 0.716f;

    auto seg = [&](float y, float b, float mid, float top) -> float {
        if (y <= yKink) return b + (mid - b) * (y - yBot) / (yKink - yBot);
        return mid + (top - mid) * (y - yKink) / (yTop - yKink);
    };
    auto hxAt = [&](float y) -> float { return seg(y, hxBot, hxMid, hxTop); };
    auto hzAt = [&](float y) -> float { return seg(y, hzBot, hzMid, hzTop); };

    struct Dent { float sx, sy, ru, rv, dep; };
    std::vector<Dent> dents[4];
    for (int w = 0; w < 4; ++w) {
        int n = (w < 2) ? 3 : 2;
        for (int k = 0; k < n; ++k) {
            dents[w].push_back({rng.r(0.18f, 0.82f), rng.r(0.30f, 0.86f),
                                rng.r(0.10f, 0.21f), rng.r(0.10f, 0.20f),
                                rng.r(0.010f, 0.022f)});
        }
    }
    auto dentAt = [&](int w, float s, float y) -> float {
        float d = 0.0f;
        for (const auto &D : dents[w]) {
            float a = (s - D.sx) / D.ru, b = (y - D.sy) / D.rv;
            d += D.dep * std::exp(-(a * a + b * b) * 1.5f);
        }
        return d;
    };

    auto wp = [&](int w, float lat, float y, float out) -> vec3 {
        float hx = hxAt(y), hz = hzAt(y);
        if (w == 0) return vec3{lat, y, hz + out};
        if (w == 1) return vec3{-lat, y, -hz - out};
        if (w == 2) return vec3{hx + out, y, lat};
        return vec3{-hx - out, y, lat};
    };
    auto wd = [&](int w, float lat, float y, float out) -> vec3 {
        float half = (w < 2) ? hxAt(y) : hzAt(y);
        float s = lat / (2.0f * half) + 0.5f;
        return wp(w, lat, y, out - dentAt(w, s, y));
    };
    auto wallPt = [&](int w, float t, float y, float out) -> vec3 {
        float half = (w < 2) ? hxAt(y) : hzAt(y);
        return wd(w, -half + 2.0f * half * t, y, out);
    };

    const float rows[6] = {0.160f, 0.330f, 0.500f, 0.660f, 0.810f, 0.968f};

    m.st = fPaint;
    for (int w = 0; w < 4; ++w) {
        int cols = (w < 2) ? 10 : 7;
        for (int i = 0; i < cols; ++i) {
            float t0 = (float)i / cols, t1 = (float)(i + 1) / cols;
            for (int j = 0; j < 5; ++j) {
                float y0 = rows[j], y1 = rows[j + 1];
                vec3 a = wallPt(w, t0, y0, 0.0f);
                vec3 b = wallPt(w, t1, y0, 0.0f);
                vec3 c = wallPt(w, t1, y1, 0.0f);
                vec3 d = wallPt(w, t0, y1, 0.0f);
                m.quad(a, b, c, d);
            }
        }
    }

    m.st = fInside;
    for (int w = 0; w < 4; ++w) {
        float y0 = 0.19f, y1 = 0.96f;
        float hb = ((w < 2) ? hxAt(y0) : hzAt(y0)) - 0.036f;
        float ht = ((w < 2) ? hxAt(y1) : hzAt(y1)) - 0.036f;
        vec3 A = wp(w, -hb, y0, -0.036f);
        vec3 B = wp(w,  hb, y0, -0.036f);
        vec3 C = wp(w,  ht, y1, -0.036f);
        vec3 D = wp(w, -ht, y1, -0.036f);
        m.quad(A, D, C, B);
    }
    {
        float yf = 0.24f;
        float fx = hxAt(yf) - 0.045f, fz = hzAt(yf) - 0.045f;
        m.quad(vec3{-fx, yf, fz}, vec3{fx, yf, fz}, vec3{fx, yf, -fz}, vec3{-fx, yf, -fz});
    }

    m.st = fDark;
    m.quad(vec3{-0.94f, 0.155f, -0.62f}, vec3{0.94f, 0.155f, -0.62f},
           vec3{0.94f, 0.155f, 0.62f}, vec3{-0.94f, 0.155f, 0.62f});

    m.st = fPaintW;
    m.box(vec3{0.0f, 0.140f,  0.645f}, vec3{0.966f, 0.034f, 0.032f});
    m.box(vec3{0.0f, 0.140f, -0.645f}, vec3{0.966f, 0.034f, 0.032f});
    m.box(vec3{ 0.952f, 0.140f, 0.0f}, vec3{0.032f, 0.034f, 0.616f});
    m.box(vec3{-0.952f, 0.140f, 0.0f}, vec3{0.032f, 0.034f, 0.616f});
    m.st = fRust;
    m.box(vec3{0.0f, 0.104f,  0.645f}, vec3{0.972f, 0.008f, 0.036f});
    m.box(vec3{0.0f, 0.104f, -0.645f}, vec3{0.972f, 0.008f, 0.036f});
    m.box(vec3{ 0.958f, 0.104f, 0.0f}, vec3{0.036f, 0.008f, 0.620f});
    m.box(vec3{-0.958f, 0.104f, 0.0f}, vec3{0.036f, 0.008f, 0.620f});

    for (int sk = 0; sk < 2; ++sk) {
        float px = (sk == 0) ? -0.40f : 0.40f;
        m.st = fPaintW;
        m.box(vec3{px, 0.149f, 0.0f}, vec3{0.086f, 0.007f, 0.620f});
        m.box(vec3{px, 0.058f, 0.0f}, vec3{0.086f, 0.007f, 0.620f});
        m.box(vec3{px - 0.078f, 0.1035f, 0.0f}, vec3{0.007f, 0.045f, 0.620f});
        m.box(vec3{px + 0.078f, 0.1035f, 0.0f}, vec3{0.007f, 0.045f, 0.620f});
        m.st = fRust;
        for (int e = 0; e < 2; ++e) {
            float ze = (e == 0) ? -0.632f : 0.632f;
            m.box(vec3{px, 0.158f, ze}, vec3{0.098f, 0.009f, 0.014f});
            m.box(vec3{px, 0.047f, ze}, vec3{0.098f, 0.009f, 0.014f});
        }
        m.st = fZinc;
        for (int e = 0; e < 2; ++e) {
            float ze = (e == 0) ? -0.646f : 0.646f;
            for (int k = 0; k < 2; ++k) {
                float rx = px + ((k == 0) ? -0.072f : 0.072f);
                m.cyl(vec3{rx, 0.158f, ze}, vec3{rx, 0.158f, ze + ((e == 0) ? -0.012f : 0.012f)},
                      0.011f, 0.008f, 6, true);
            }
        }
    }

    m.st = fPaintW;
    for (int sx = 0; sx < 2; ++sx) {
        for (int sz = 0; sz < 2; ++sz) {
            float sxs = (sx == 0) ? -1.0f : 1.0f;
            float szs = (sz == 0) ? -1.0f : 1.0f;
            vec3 pb{sxs * (hxBot - 0.004f), 0.150f, szs * (hzBot - 0.004f)};
            vec3 pt{sxs * (hxTop - 0.006f), 0.972f, szs * (hzTop - 0.006f)};
            m.cyl(pb, pt, 0.031f, 0.029f, 8, false);
            m.st = fRust;
            m.cyl(pb, lerp(pb, pt, 0.13f), 0.0335f, 0.0332f, 8, false);
            m.st = fPaintW;
        }
    }
    m.st = fRust2;
    for (int sx = 0; sx < 2; ++sx) {
        for (int sz = 0; sz < 2; ++sz) {
            float sxs = (sx == 0) ? -1.0f : 1.0f;
            float szs = (sz == 0) ? -1.0f : 1.0f;
            vec3 pb{sxs * (hxBot - 0.004f), 0.150f, szs * (hzBot - 0.004f)};
            vec3 pto{sxs * (hxTop - 0.006f), 0.972f, szs * (hzTop - 0.006f)};
            vec3 pm = lerp(pb, pto, 0.92f);
            vec3 pt = lerp(pb, pto, 1.0f);
            m.cyl(pm, pt, 0.0315f, 0.0310f, 8, true);
        }
    }

    {
        m.st = fPaintW;
        std::vector<vec3> rim;
        float ry = 0.985f;
        float rx = hxTop + 0.010f, rz = hzTop + 0.010f;
        float cr = 0.085f;
        for (int c = 0; c < 4; ++c) {
            float cx = ((c == 0 || c == 3) ? 1.0f : -1.0f) * (rx - cr);
            float cz = ((c < 2) ? 1.0f : -1.0f) * (rz - cr);
            for (int k = 0; k <= 4; ++k) {
                float kk = k;
                float ang, a0;
                if (c == 0) a0 = 0.0f;
                else if (c == 1) a0 = PI * 0.5f;
                else if (c == 2) a0 = PI;
                else a0 = PI * 1.5f;
                ang = a0 + (kk / 4.0f) * PI * 0.5f;
                rim.push_back(vec3{cx + std::cos(ang) * cr, ry, cz + std::sin(ang) * cr});
            }
        }
        rim.push_back(rim[0]);
        m.tube(rim, 0.032f, 8);
        m.st = fRust;
        m.cyl(vec3{-0.34f, ry, rz}, vec3{-0.20f, ry, rz}, 0.0350f, 0.0345f, 8, false);
        m.cyl(vec3{0.26f, ry, -rz}, vec3{0.40f, ry, -rz}, 0.0350f, 0.0345f, 8, false);
        m.cyl(vec3{rx, ry, 0.18f}, vec3{rx, ry, 0.30f}, 0.0350f, 0.0345f, 8, false);
        m.cyl(vec3{-rx, ry, -0.28f}, vec3{-rx, ry, -0.16f}, 0.0350f, 0.0345f, 8, false);
    }

    auto ribSeg = [&](int w, float uc, float y0, float y1, float wb, float wo, float ob, float oo) {
        vec3 oa0 = wp(w, uc - wo, y0, oo), oa1 = wp(w, uc + wo, y0, oo);
        vec3 ob0 = wp(w, uc - wo, y1, oo), ob1 = wp(w, uc + wo, y1, oo);
        m.quad(oa0, oa1, ob1, ob0);
        vec3 ba0 = wp(w, uc - wb, y0, ob), ba1 = wp(w, uc + wb, y0, ob);
        vec3 bb0 = wp(w, uc - wb, y1, ob), bb1 = wp(w, uc + wb, y1, ob);
        m.quad(ba0, oa0, ob0, bb0);
        m.quad(oa1, ba1, bb1, ob1);
    };

    m.st = fRib;
    for (int w = 0; w < 2; ++w) {
        for (int k = 0; k < 5; ++k) {
            float uc = -0.72f + 0.36f * (float)k;
            float yA = 0.205f, yB = yKink - 0.003f, yC = 0.952f;
            ribSeg(w, uc, yA, yB, 0.037f, 0.027f, 0.002f, 0.027f);
            ribSeg(w, uc, yB, yC, 0.037f, 0.027f, 0.002f, 0.027f);
            vec3 c0 = wp(w, uc - 0.037f, yA, 0.002f), c1 = wp(w, uc + 0.037f, yA, 0.002f);
            vec3 c2 = wp(w, uc + 0.027f, yA, 0.027f), c3 = wp(w, uc - 0.027f, yA, 0.027f);
            m.quad(c0, c1, c2, c3);
        }
    }
    for (int w = 2; w < 4; ++w) {
        for (int k = 0; k < 3; ++k) {
            float uc = -0.34f + 0.34f * (float)k;
            float yA = 0.205f, yB = yKink - 0.003f, yC = 0.952f;
            ribSeg(w, uc, yA, yB, 0.035f, 0.026f, 0.002f, 0.026f);
            ribSeg(w, uc, yB, yC, 0.035f, 0.026f, 0.002f, 0.026f);
            vec3 c0 = wp(w, uc - 0.035f, yA, 0.002f), c1 = wp(w, uc + 0.035f, yA, 0.002f);
            vec3 c2 = wp(w, uc + 0.026f, yA, 0.026f), c3 = wp(w, uc - 0.026f, yA, 0.026f);
            m.quad(c0, c1, c2, c3);
        }
    }

    auto patchWall = [&](int w, float lat0, float lat1, float y0, float y1, float out, float jit, bool rust) {
        float j0 = rng.r(-jit, jit), j1 = rng.r(-jit, jit);
        float j2 = rng.r(-jit, jit), j3 = rng.r(-jit, jit);
        float k0 = rng.r(-jit, jit) * 0.6f, k1 = rng.r(-jit, jit) * 0.6f;
        float k2 = rng.r(-jit, jit) * 0.6f, k3 = rng.r(-jit, jit) * 0.6f;
        vec3 a = wd(w, lat0 + j0, y0 + k0, out);
        vec3 b = wd(w, lat1 + j1, y0 + k1, out);
        vec3 c = wd(w, lat1 + j2, y1 + k2, out);
        vec3 d = wd(w, lat0 + j3, y1 + k3, out);
        m.st = rust ? (rng.chance(0.5f) ? fRust : fRust3) : (rng.chance(0.45f) ? fPrimer : fSteel);
        m.quad(a, b, c, d);
    };

    for (int w = 0; w < 4; ++w) {
        float half = (w < 2) ? hxTop : hzTop;
        for (int k = 0; k < 3; ++k) {
            float lat = rng.r(-half * 0.82f, half * 0.55f);
            float wd0 = rng.r(0.05f, 0.16f);
            float yt = rng.r(0.885f, 0.92f);
            patchWall(w, lat, lat + wd0, yt - rng.r(0.03f, 0.08f), yt, 0.010f, 0.012f, true);
        }
        float halfB = (w < 2) ? hxBot : hzBot;
        for (int k = 0; k < 3; ++k) {
            float lat = rng.r(-halfB, halfB - 0.10f);
            float wd0 = rng.r(0.07f, 0.20f);
            float yb0 = rng.r(0.175f, 0.24f);
            patchWall(w, lat, lat + wd0, yb0, yb0 + rng.r(0.04f, 0.10f), 0.010f, 0.012f, true);
        }
        for (int k = 0; k < 2; ++k) {
            float lat = rng.r(-half * 0.75f, half * 0.6f);
            float y0 = rng.r(0.32f, 0.72f);
            float w0 = rng.r(0.06f, 0.15f), h0 = rng.r(0.04f, 0.11f);
            patchWall(w, lat, lat + w0, y0, y0 + h0, 0.011f, 0.014f, false);
        }
        {
            float lat = rng.r(-half * 0.6f, half * 0.5f);
            patchWall(w, lat, lat + rng.r(0.08f, 0.16f), 0.74f, 0.84f, 0.011f, 0.015f, false);
        }
    }
    m.st = fRust;
    for (int w = 0; w < 2; ++w) {
        for (int k = 0; k < 5; ++k) {
            float uc = -0.72f + 0.36f * (float)k;
            float y0 = rng.r(0.20f, 0.36f);
            float sgn = rng.chance(0.5f) ? 1.0f : -1.0f;
            patchWall(w, uc + sgn * 0.010f - 0.028f, uc + sgn * 0.010f + 0.028f,
                      y0, y0 + rng.r(0.08f, 0.2f), 0.0285f, 0.006f, true);
        }
    }
    for (int w = 2; w < 4; ++w) {
        for (int k = 0; k < 3; ++k) {
            float uc = -0.34f + 0.34f * (float)k;
            float y0 = rng.r(0.20f, 0.34f);
            patchWall(w, uc - 0.026f, uc + 0.026f, y0, y0 + rng.r(0.07f, 0.16f), 0.0275f, 0.005f, true);
        }
    }
    for (int sx = 0; sx < 2; ++sx) {
        for (int sz = 0; sz < 2; ++sz) {
            float sxs = (sx == 0) ? -1.0f : 1.0f;
            float szs = (sz == 0) ? -1.0f : 1.0f;
            vec3 pb{sxs * (hxBot - 0.004f), 0.150f, szs * (hzBot - 0.004f)};
            vec3 pt{sxs * (hxTop - 0.006f), 0.972f, szs * (hzTop - 0.006f)};
            m.st = fZinc;
            vec3 o = norm(vec3{sxs, 0.0f, szs});
            for (int k = 1; k <= 2; ++k) {
                vec3 c = lerp(pb, pt, 0.25f * (float)k + 0.08f);
                m.cyl(c, c + o * 0.012f, 0.011f, 0.007f, 6, true);
            }
        }
    }

    auto caster = [&](float cx, float cz, float yaw, bool brake) {
        vec3 base{cx, 0.150f, cz};
        m.st = fZinc;
        m.box(base + vec3{0.0f, -0.006f, 0.0f}, vec3{0.058f, 0.008f, 0.058f});
        m.cyl(base + vec3{0.0f, -0.010f, 0.0f}, base + vec3{0.0f, -0.048f, 0.0f}, 0.030f, 0.028f, 8, true);

        mat4 rot = mTrans(vec3{cx, 0.0f, cz}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw));
        m.X = X0 * rot;
        m.st = fZinc;
        m.box(vec3{0.0f, 0.098f, 0.0f}, vec3{0.050f, 0.010f, 0.060f});
        for (int s = 0; s < 2; ++s) {
            float zs = (s == 0) ? -0.037f : 0.037f;
            vec3 t{0.0f, 0.092f, zs};
            vec3 b{0.046f, 0.058f, zs};
            vec3 c{0.016f, 0.030f, zs};
            m.cyl(t, b, 0.026f, 0.023f, 6, true);
            m.cyl(b, c, 0.022f, 0.021f, 6, true);
        }
        m.st = fRubber;
        m.cyl(vec3{0.0f, 0.060f, -0.030f}, vec3{0.0f, 0.060f, 0.030f}, 0.060f, 0.060f, 12, true);
        m.st = fGrip;
        m.cyl(vec3{0.0f, 0.060f, -0.033f}, vec3{0.0f, 0.060f, 0.033f}, 0.036f, 0.036f, 8, true);
        m.st = fSteel;
        m.cyl(vec3{0.0f, 0.060f, -0.044f}, vec3{0.0f, 0.060f, 0.044f}, 0.012f, 0.012f, 6, true);
        if (brake) {
            m.st = fSteel;
            m.box(vec3{0.082f, 0.074f, 0.0f}, vec3{0.036f, 0.007f, 0.028f});
            m.st = fRust;
            m.box(vec3{-0.070f, 0.064f, 0.0f}, vec3{0.026f, 0.009f, 0.030f});
        }
        m.X = X0;
    };
    caster(-0.80f, -0.485f, 0.38f, true);
    caster( 0.80f, -0.485f, PI - 0.22f, false);
    caster(-0.80f,  0.485f, 0.12f, false);
    caster( 0.80f,  0.485f, PI + 0.34f, true);

    auto buildLid = [&](vec3 hinge, float ang) {
        m.st = fPlast;
        auto topAt = [&](float lx, float lz) -> float {
            float u = lz / 0.725f;
            float t = clampf(u, 0.0f, 1.0f);
            float crown = 0.036f + 0.026f * std::sin(t * PI) * (0.72f + 0.28f * std::cos((lx / 1.035f) * PI * 0.5f));
            return crown;
        };
        m.X = X0 * mTrans(hinge) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, ang));
        float lxs[7] = {-1.035f, -0.70f, -0.35f, 0.0f, 0.35f, 0.70f, 1.035f};
        float lzs[4] = {0.012f, 0.245f, 0.49f, 0.725f};
        for (int i = 0; i < 6; ++i) {
            for (int j = 0; j < 3; ++j) {
                float x0 = lxs[i], x1 = lxs[i + 1];
                float z0 = lzs[j], z1 = lzs[j + 1];
                vec3 a{x0, topAt(x0, z0), z0};
                vec3 b{x1, topAt(x1, z0), z0};
                vec3 c{x1, topAt(x1, z1), z1};
                vec3 d{x0, topAt(x0, z1), z1};
                m.quad(a, b, c, d);
            }
        }
        m.st = fPlast2;
        m.quad(vec3{-1.03f, 0.001f, 0.02f}, vec3{1.03f, 0.001f, 0.02f},
               vec3{1.03f, 0.001f, 0.71f}, vec3{-1.03f, 0.001f, 0.71f});
        {
            m.st = fPlast;
            float xa = -1.035f, xb = 1.035f;
            float zf = 0.725f;
            m.quad(vec3{xa, 0.0f, zf}, vec3{xb, 0.0f, zf}, vec3{xb, topAt(xb, zf), zf}, vec3{xa, topAt(xa, zf), zf});
            m.quad(vec3{xa, 0.0f, zf}, vec3{xa, 0.0f, 0.0f}, vec3{xa, topAt(xa, 0.0f), 0.0f}, vec3{xa, topAt(xa, zf), zf});
            m.quad(vec3{xb, 0.0f, 0.0f}, vec3{xb, 0.0f, zf}, vec3{xb, topAt(xb, zf), zf}, vec3{xb, topAt(xb, 0.0f), 0.0f});
            m.quad(vec3{xa, 0.0f, 0.0f}, vec3{xb, 0.0f, 0.0f}, vec3{xb, topAt(xb, 0.0f), 0.0f}, vec3{xa, topAt(xa, 0.0f), 0.0f});
        }
        m.st = fPlast2;
        {
            float rxs[4] = {-0.78f, -0.26f, 0.26f, 0.78f};
            for (int k = 0; k < 4; ++k) {
                float rx = rxs[k];
                float hw = 0.020f, ho = 0.011f;
                float zs[4] = {0.06f, 0.26f, 0.49f, 0.69f};
                for (int j = 0; j < 3; ++j) {
                    float z0 = zs[j], z1 = zs[j + 1];
                    vec3 a{rx - hw, topAt(rx - hw, z0) + 0.001f, z0};
                    vec3 b{rx + hw, topAt(rx + hw, z0) + 0.001f, z0};
                    vec3 c{rx + hw, topAt(rx + hw, z1) + 0.001f, z1};
                    vec3 d{rx - hw, topAt(rx - hw, z1) + 0.001f, z1};
                    vec3 a2{rx - hw * 0.72f, topAt(rx, z0) + 0.001f + ho, z0};
                    vec3 b2{rx + hw * 0.72f, topAt(rx, z0) + 0.001f + ho, z0};
                    vec3 c2{rx + hw * 0.72f, topAt(rx, z1) + 0.001f + ho, z1};
                    vec3 d2{rx - hw * 0.72f, topAt(rx, z1) + 0.001f + ho, z1};
                    m.quad(a2, b2, c2, d2);
                    m.quad(a, a2, d2, d);
                    m.quad(b2, b, c, c2);
                }
            }
        }
        m.st = fGrip;
        {
            vec3 pa{-0.17f, 0.052f, 0.672f}, pb{0.17f, 0.052f, 0.672f};
            m.cyl(pa, pa + vec3{0.0f, -0.022f, 0.014f}, 0.013f, 0.013f, 6, true);
            m.cyl(pb, pb + vec3{0.0f, -0.022f, 0.014f}, 0.013f, 0.013f, 6, true);
            m.cyl(pa, pb, 0.0145f, 0.0145f, 7, true);
        }
        m.st = fPlast2;
        for (int k = 0; k < 3; ++k) {
            float rx = -0.62f + 0.62f * (float)k;
            m.box(vec3{rx, -0.014f, 0.37f}, vec3{0.018f, 0.014f, 0.30f});
        }
        m.st = fZinc;
        for (int k = 0; k < 3; ++k) {
            float hx0 = -0.74f + 0.74f * (float)k;
            m.box(vec3{hx0, 0.012f, 0.016f}, vec3{0.052f, 0.024f, 0.022f});
            m.cyl(vec3{hx0 - 0.055f, 0.024f, 0.004f}, vec3{hx0 + 0.055f, 0.024f, 0.004f},
                  0.016f, 0.016f, 7, true);
        }
        m.X = X0;
    };

    buildLid(vec3{0.0f, 1.004f, -0.737f}, 0.40f);
    buildLid(vec3{0.0f, 1.004f,  0.737f}, PI);

    auto bag = [&](vec3 c, vec3 ra, float rot, const auto &st,
                   float knotH, float knotTilt) {
        m.st = st;
        m.X = X0 * mTrans(c) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, rot));
        m.ball(vec3{0.0f, 0.0f, 0.0f}, ra, 10, 7);
        m.ball(vec3{ra.x * 0.55f, ra.y * 0.15f, -ra.z * 0.45f},
               vec3{ra.x * 0.62f, ra.y * 0.82f, ra.z * 0.66f}, 9, 6);
        m.ball(vec3{-ra.x * 0.5f, ra.y * 0.05f, ra.z * 0.42f},
               vec3{ra.x * 0.55f, ra.y * 0.74f, ra.z * 0.58f}, 9, 6);
        vec3 kp{ra.x * 0.10f, ra.y * 0.92f, ra.z * 0.05f};
        vec3 kd{knotTilt * 0.07f, knotH, 0.03f};
        m.cyl(kp, kp + kd, 0.042f, 0.013f, 7, false);
        m.ball(kp + kd + vec3{0.0f, 0.022f, 0.0f}, vec3{0.030f, 0.036f, 0.024f}, 7, 5);
        m.ball(kp + kd + vec3{0.030f, 0.010f, 0.012f}, vec3{0.028f, 0.022f, 0.020f}, 6, 4);
        m.X = X0;
    };

    bag(vec3{-0.36f, 0.905f, -0.34f}, vec3{0.34f, 0.285f, 0.31f}, 0.3f, fBag1, 0.115f, 0.8f);
    bag(vec3{ 0.30f, 0.900f, -0.28f}, vec3{0.28f, 0.255f, 0.27f}, 1.1f, fBag2, 0.10f, -0.6f);
    bag(vec3{-0.78f, 0.925f, -0.16f}, vec3{0.215f, 0.205f, 0.215f}, 2.2f, fBag3, 0.09f, 0.5f);
    bag(vec3{ 0.72f, 0.905f, -0.10f}, vec3{0.24f, 0.185f, 0.215f}, 0.7f, fBag4, 0.085f, -0.4f);
    bag(vec3{ 0.06f, 0.930f, -0.53f}, vec3{0.25f, 0.195f, 0.19f}, 1.6f, fBag1, 0.08f, 0.9f);

    auto box = [&](vec3 c, vec3 ra, float yaw, float pitch, float roll, const auto &st, bool flaps, bool tape) {
        m.st = st;
        m.X = X0 * mTrans(c) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw)) *
              mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, roll)) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, pitch));
        m.box(vec3{0.0f, 0.0f, 0.0f}, ra);
        if (tape) {
            m.st = fTape;
            m.box(vec3{0.0f, ra.y + 0.003f, 0.0f}, vec3{ra.x * 1.01f, 0.004f, 0.034f});
        }
        if (flaps) {
            m.st = st;
            for (int s = 0; s < 2; ++s) {
                float sg = (s == 0) ? -1.0f : 1.0f;
                m.X = X0 * mTrans(c) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw)) *
                      mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, roll)) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, pitch));
                m.X = m.X * mTrans(vec3{0.0f, ra.y + 0.02f, sg * ra.z * 0.72f}) *
                      mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, sg * 0.55f));
                m.box(vec3{0.0f, 0.004f, 0.0f}, vec3{ra.x * 0.99f, 0.005f, ra.z * 0.55f});
            }
            for (int s = 0; s < 2; ++s) {
                float sg = (s == 0) ? -1.0f : 1.0f;
                m.X = X0 * mTrans(c) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw)) *
                      mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, roll)) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, pitch));
                m.X = m.X * mTrans(vec3{sg * ra.x * 0.74f, ra.y + 0.015f, 0.0f}) *
                      mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, -sg * 0.7f));
                m.box(vec3{0.0f, 0.004f, 0.0f}, vec3{ra.x * 0.55f, 0.005f, ra.z * 0.99f});
            }
        }
        m.X = X0;
    };

    box(vec3{0.16f, 1.045f, -0.46f}, vec3{0.17f, 0.135f, 0.145f}, 0.45f, 0.22f, -0.16f, fCard, true, true);
    box(vec3{-0.58f, 1.005f, -0.54f}, vec3{0.155f, 0.095f, 0.12f}, -0.35f, 0.10f, 0.24f, fCard2, true, false);
    box(vec3{0.60f, 1.015f, -0.19f}, vec3{0.135f, 0.075f, 0.11f}, 0.9f, -0.2f, 0.35f, fCard, false, true);

    auto bottle = [&](vec3 base, float tiltX, float tiltZ, float yaw, const auto &glass, const auto &capSt, float sc) {
        m.X = X0 * mTrans(base) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw)) *
              mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, tiltX)) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, tiltZ)) *
              mScale(sc);
        m.st = glass;
        m.cyl(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0f, 0.195f, 0.0f}, 0.036f, 0.036f, 8, true);
        m.cyl(vec3{0.0f, 0.195f, 0.0f}, vec3{0.0f, 0.245f, 0.0f}, 0.036f, 0.015f, 8, false);
        m.cyl(vec3{0.0f, 0.245f, 0.0f}, vec3{0.0f, 0.322f, 0.0f}, 0.015f, 0.014f, 8, false);
        m.st = capSt;
        m.cyl(vec3{0.0f, 0.320f, 0.0f}, vec3{0.0f, 0.343f, 0.0f}, 0.017f, 0.017f, 8, true);
        if (rng.chance(0.5f)) {
            m.st = fLabel;
            m.cyl(vec3{0.0f, 0.072f, 0.0f}, vec3{0.0f, 0.138f, 0.0f}, 0.0372f, 0.0372f, 8, false);
        }
        m.X = X0;
    };

    bottle(vec3{0.68f, 1.03f, -0.22f}, 0.42f, -0.28f, 0.4f, fGlassG, fRust, 1.05f);
    bottle(vec3{-0.22f, 1.06f, -0.12f}, 0.55f, 0.35f, 1.2f, fGlassB, fZinc, 1.0f);
    bottle(vec3{-0.94f, 1.00f, -0.42f}, -0.35f, 0.62f, 2.1f, fGlassC, fGlassG, 0.95f);
    bottle(vec3{0.36f, 1.07f, 0.02f}, -0.18f, -0.55f, 0.8f, fGlassB, fZinc, 0.98f);
    bottle(vec3{-0.66f, 1.01f, -0.24f}, 0.30f, 0.50f, 1.7f, fGlassG, fRust, 1.0f);

    m.st = fRust2;
    m.box(vec3{-0.02f, 0.99f, -0.60f}, vec3{0.10f, 0.03f, 0.05f});

    m.X = X0;
}
static void dsMeter(MB &m) {
  if (NightMesh::append<grid_placed_dsMeter>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(0x4d4554);

    const auto paint      = S(0x8e9692, M_CARPAINT, 0.62f, 0.0f, 0.28f);
    const auto paintDark  = S(0x6f7774, M_CARPAINT, 0.68f, 0.0f, 0.38f);
    const auto bezelPaint = S(0x87908c, M_CARPAINT, 0.56f, 0.0f, 0.35f);
    const auto bare       = S(0x535857, M_METAL,    0.43f, 0.0f, 0.78f);
    const auto worn       = S(0x6a706e, M_METAL,    0.55f, 0.0f, 0.55f);
    const auto rust       = S(0x6f4028, M_ROCK,     0.94f, 0.0f, 0.00f);
    const auto glass      = S(0x0b1417, M_METAL,    0.08f, 0.0f, 0.90f);
    const auto dial       = S(0xf3ead0, M_PLAIN,    0.45f, 0.22f, 0.00f);
    const auto needleRed  = S(0xb5422f, M_PLAIN,    0.50f, 0.12f, 0.00f);
    const auto hubMat     = S(0x8e918a, M_METAL,    0.36f, 0.0f, 0.88f);
    const auto darkSlot   = S(0x07090a, M_METAL,    0.50f, 0.0f, 0.25f);
    const auto lockMat    = S(0x757b77, M_METAL,    0.50f, 0.0f, 0.72f);
    const auto brass      = S(0xa9a389, M_METAL,    0.36f, 0.0f, 0.95f);
    const auto knobMat    = S(0x5e6562, M_METAL,    0.52f, 0.0f, 0.55f);
    const auto labelCream = S(0xd8cdb0, M_PLAIN,    0.86f, 0.0f, 0.00f);
    const auto labelRed   = S(0x9f493a, M_PLAIN,    0.85f, 0.0f, 0.00f);
    const auto labelGlue  = S(0x8d826e, M_PLAIN,    0.92f, 0.0f, 0.00f);

    m.X = X0;

    // Fuss und Sockel
    m.st = paintDark;
    m.cyl(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0f, 0.032f, 0.0f}, 0.108f, 0.094f, 16, true);
    m.cyl(vec3{0.0f, 0.032f, 0.0f}, vec3{0.0f, 0.074f, 0.0f}, 0.082f, 0.055f, 10, true);
    m.st = rust;
    m.cyl(vec3{0.0f, 0.070f, 0.0f}, vec3{0.0f, 0.096f, 0.0f}, 0.055f, 0.040f, 10, true);
    for (int k = 0; k < 4; k++) {
        float a = PI * 0.25f + (float)k * PI * 0.5f + r.r(-0.06f, 0.06f);
        float rad = 0.079f + r.r(-0.0015f, 0.0015f);
        float bx = rad * std::cos(a);
        float bz = rad * std::sin(a);
        if (k % 2 == 0) m.st = bare; else m.st = rust;
        m.cyl(vec3{bx, 0.030f, bz}, vec3{bx, 0.049f, bz}, 0.010f, 0.0085f, 6, true);
    }

    // Rohrpfosten
    m.st = paintDark;
    m.cyl(vec3{0.0f, 0.090f, 0.0f}, vec3{0.0f, 0.950f, 0.0f}, 0.030f, 0.029f, 10, false);
    m.cyl(vec3{0.0f, 0.090f, 0.0f}, vec3{0.0f, 0.155f, 0.0f}, 0.042f, 0.036f, 10, true);
    m.st = worn;
    m.cyl(vec3{0.0f, 0.884f, 0.0f}, vec3{0.0f, 0.926f, 0.0f}, 0.038f, 0.037f, 10, true);
    m.cyl(vec3{0.0f, 0.922f, 0.0f}, vec3{0.0f, 1.005f, 0.0f}, 0.046f, 0.056f, 12, true);
    m.st = bare;
    m.cyl(vec3{0.0f, 0.962f, 0.043f}, vec3{0.0f, 0.962f, 0.075f}, 0.009f, 0.008f, 6, true);

    // Gusseiserner Doppelkoerper
    struct Sec { float y, hx, hz; };
    const Sec secs[10] = {
        {0.990f, 0.043f, 0.060f},
        {1.028f, 0.053f, 0.083f},
        {1.075f, 0.064f, 0.109f},
        {1.135f, 0.072f, 0.127f},
        {1.200f, 0.076f, 0.135f},
        {1.260f, 0.075f, 0.133f},
        {1.315f, 0.071f, 0.123f},
        {1.362f, 0.061f, 0.103f},
        {1.398f, 0.046f, 0.074f},
        {1.420f, 0.014f, 0.024f}
    };

    vec3 R[10][12];
    for (int j = 0; j < 10; j++) {
        for (int i = 0; i < 12; i++) {
            float a = (float)i * TAU / 12.0f;
            float c = std::cos(a);
            float s = std::sin(a);
            float px = (c >= 0.0f ? 1.0f : -1.0f) * std::pow(std::abs(c), 0.62f);
            float pz = (s >= 0.0f ? 1.0f : -1.0f) * std::pow(std::abs(s), 0.62f);
            R[j][i] = vec3{secs[j].hx * px, secs[j].y, secs[j].hz * pz};
        }
    }

    m.st = paint;
    for (int j = 0; j < 9; j++) {
        for (int i = 0; i < 12; i++) {
            int k = (i + 1) % 12;
            m.quad(R[j][i], R[j + 1][i], R[j + 1][k], R[j][k]);
        }
    }
    for (int i = 1; i <= 9; i += 2) {
        m.quad(R[9][0], R[9][i + 2], R[9][i + 1], R[9][i]);
    }

    auto hzAt = [&](float y) -> float {
        if (y <= secs[0].y) return secs[0].hz;
        for (int j = 0; j < 9; j++) {
            if (y <= secs[j + 1].y) {
                float t = (y - secs[j].y) / (secs[j + 1].y - secs[j].y);
                return secs[j].hz + (secs[j + 1].hz - secs[j].hz) * t;
            }
        }
        return secs[9].hz;
    };

    // Gezogener Gussgrat der Gehaeusehaelften
    m.st = worn;
    float xb[10], zb[10];
    const float fac = std::pow(std::max(0.0f, 1.0f - std::pow(0.55f, 2.0f / 0.62f)), 0.31f);
    for (int j = 0; j < 10; j++) {
        xb[j] = std::min(0.020f, secs[j].hx * 0.60f);
        zb[j] = secs[j].hz * fac;
    }
    auto qZ = [&](vec3 a, vec3 b, vec3 c, vec3 d, float side) {
        if (side > 0.0f) {
            m.quad(a, b, c, d);
        } else {
            m.quad(vec3{a.x, a.y, -a.z}, vec3{d.x, d.y, -d.z},
                   vec3{c.x, c.y, -c.z}, vec3{b.x, b.y, -b.z});
        }
    };

    for (int j = 0; j < 9; j++) {
        float y0 = secs[j].y, y1 = secs[j + 1].y;
        float z0 = zb[j], z1 = zb[j + 1];
        float r0 = secs[j].hz + 0.0055f;
        float r1 = secs[j + 1].hz + 0.0055f;
        for (int si = -1; si <= 1; si += 2) {
            float side = (float)si;
            vec3 pf0{xb[j], y0, z0}, pf1{xb[j + 1], y1, z1};
            vec3 pr0{0.0f, y0, r0}, pr1{0.0f, y1, r1};
            vec3 pb0{-xb[j], y0, z0}, pb1{-xb[j + 1], y1, z1};
            qZ(pf0, pf1, pr1, pr0, side);
            qZ(pr0, pr1, pb1, pb0, side);
        }
    }

    auto qSide = [&](vec3 a, vec3 b, vec3 c, vec3 d, float dir) {
        if (dir > 0.0f) {
            m.quad(a, b, c, d);
        } else {
            m.quad(vec3{-a.x, a.y, a.z}, vec3{-d.x, d.y, d.z},
                   vec3{-c.x, c.y, c.z}, vec3{-b.x, b.y, b.z});
        }
    };

    auto buildWindow = [&](float dir) {
        const float wy = 1.235f;
        const float oy = 0.133f, oz = 0.102f;
        const float iy = 0.106f, iz = 0.078f;
        const int NS = 12;

        // Ausserer Rahmenabfall / abgewetzte Kante
        for (int i = 0; i < NS; i++) {
            float a0 = (float)i * TAU / (float)NS;
            float a1 = (float)(i + 1) * TAU / (float)NS;
            float ca0 = std::cos(a0), sa0 = std::sin(a0);
            float ca1 = std::cos(a1), sa1 = std::sin(a1);
            vec3 A0{0.056f, wy + oy * ca0, oz * sa0};
            vec3 B0{0.082f, wy + oy * ca0, oz * sa0};
            vec3 A1{0.056f, wy + oy * ca1, oz * sa1};
            vec3 B1{0.082f, wy + oy * ca1, oz * sa1};
            int sel = (i + (dir > 0.0f ? 0 : 3)) % 6;
            if (sel == 1 || sel == 4) m.st = rust;
            else if (sel == 2) m.st = bare;
            else m.st = worn;
            qSide(A0, A1, B1, B0, dir);
        }

        // Stirnflaeche des Rahmens
        for (int i = 0; i < NS; i++) {
            float a0 = (float)i * TAU / (float)NS;
            float a1 = (float)(i + 1) * TAU / (float)NS;
            float ca0 = std::cos(a0), sa0 = std::sin(a0);
            float ca1 = std::cos(a1), sa1 = std::sin(a1);
            vec3 B0{0.082f, wy + oy * ca0, oz * sa0};
            vec3 C0{0.088f, wy + iy * ca0, iz * sa0};
            vec3 B1{0.082f, wy + oy * ca1, oz * sa1};
            vec3 C1{0.088f, wy + iy * ca1, iz * sa1};
            int sel = (i + (dir > 0.0f ? 0 : 5)) % 8;
            if (sel == 3) m.st = bare; else m.st = bezelPaint;
            qSide(C0, B0, B1, C1, dir);
        }

        // Innenwand zum Glas
        for (int i = 0; i < NS; i++) {
            float a0 = (float)i * TAU / (float)NS;
            float a1 = (float)(i + 1) * TAU / (float)NS;
            float ca0 = std::cos(a0), sa0 = std::sin(a0);
            float ca1 = std::cos(a1), sa1 = std::sin(a1);
            vec3 C0{0.088f, wy + iy * ca0, iz * sa0};
            vec3 D0{0.078f, wy + iy * ca0, iz * sa0};
            vec3 C1{0.088f, wy + iy * ca1, iz * sa1};
            vec3 D1{0.078f, wy + iy * ca1, iz * sa1};
            if (i % 5 == 2) m.st = worn; else m.st = bezelPaint;
            qSide(D0, C0, C1, D1, dir);
        }

        // Gewoelbtes dunkles Glas
        m.st = glass;
        const float gs[4] = {0.14f, 0.46f, 0.78f, 1.0f};
        vec3 G[4][12];
        for (int k = 0; k < 4; k++) {
            for (int i = 0; i < 12; i++) {
                float a = (float)i * TAU / 12.0f;
                float s = gs[k];
                float x = 0.073f + 0.023f * std::sqrt(std::max(0.0f, 1.0f - s * s));
                G[k][i] = vec3{x, wy + 0.116f * s * std::cos(a), 0.088f * s * std::sin(a)};
            }
        }
        for (int k = 0; k < 3; k++) {
            for (int i = 0; i < 12; i++) {
                int j = (i + 1) % 12;
                qSide(G[k][i], G[k + 1][i], G[k + 1][j], G[k][j], dir);
            }
        }
        for (int i = 1; i <= 9; i += 2) {
            qSide(G[0][0], G[0][i], G[0][i + 1], G[0][i + 2], dir);
        }
    };

    buildWindow(1.0f);
    buildWindow(-1.0f);

    // Muenzschlitz mit Boss
    m.st = worn;
    m.cyl(vec3{0.018f, 1.389f, 0.0f}, vec3{0.072f, 1.389f, 0.0f}, 0.023f, 0.0205f, 10, true);
    m.st = darkSlot;
    m.box(vec3{0.0725f, 1.389f, 0.0f}, vec3{0.0018f, 0.0155f, 0.0055f});

    // Schloss
    m.st = lockMat;
    m.cyl(vec3{0.047f, 1.058f, 0.0f}, vec3{0.073f, 1.058f, 0.0f}, 0.024f, 0.022f, 8, true);
    m.st = brass;
    m.cyl(vec3{0.072f, 1.058f, 0.0f}, vec3{0.077f, 1.058f, 0.0f}, 0.0125f, 0.0115f, 6, true);
    m.st = darkSlot;
    m.box(vec3{0.0775f, 1.057f, 0.0f}, vec3{0.0012f, 0.0068f, 0.0033f});

    // Drehgriff an der Seite
    m.st = knobMat;
    m.cyl(vec3{-0.015f, 1.185f, 0.122f}, vec3{-0.015f, 1.185f, 0.164f}, 0.010f, 0.010f, 8, false);
    m.cyl(vec3{-0.015f, 1.185f, 0.158f}, vec3{-0.015f, 1.185f, 0.194f}, 0.021f, 0.032f, 10, true);
    m.st = hubMat;
    m.cyl(vec3{-0.015f, 1.185f, 0.192f}, vec3{-0.015f, 1.185f, 0.205f}, 0.032f, 0.022f, 8, true);
    m.st = worn;
    m.cyl(vec3{-0.015f, 1.185f, -0.128f}, vec3{-0.015f, 1.185f, -0.148f}, 0.028f, 0.023f, 8, true);

    // Zifferblatt, Zeiger und Skalenstriche
    auto buildDial = [&](float dir) {
        const float wy = 1.235f, ry = 0.116f, rz = 0.088f;
        m.st = dial;
        for (int k = 0; k < 7; k++) {
            float phi = -1.0f + (float)k * (2.0f / 6.0f);
            float cp = std::cos(phi), sp = std::sin(phi);
            float r0 = (k == 3) ? 0.60f : 0.69f;
            float r1 = (k == 3) ? 0.86f : 0.80f + r.r(-0.01f, 0.01f);
            float hw = 0.013f;
            auto P = [&](float s, float w) -> vec3 {
                float uy = s * cp - w * sp;
                float uz = s * sp + w * cp;
                float r2 = uy * uy + uz * uz;
                float x = 0.073f + 0.023f * std::sqrt(std::max(0.0f, 1.0f - r2)) + 0.0026f;
                return vec3{x, wy + ry * uy, rz * uz};
            };
            qSide(P(r0, -hw), P(r1, -hw), P(r1, hw), P(r0, hw), dir);
        }

        const float na = -0.36f;
        const float ncp = std::cos(na), nsp = std::sin(na);
        const float ns[4] = {0.06f, 0.34f, 0.62f, 0.86f};
        const float nw[4] = {0.055f, 0.045f, 0.027f, 0.0035f};
        auto NP = [&](float s, float w) -> vec3 {
            float uy = s * ncp - w * nsp;
            float uz = s * nsp + w * ncp;
            float r2 = uy * uy + uz * uz;
            float x = 0.073f + 0.023f * std::sqrt(std::max(0.0f, 1.0f - r2)) + 0.0028f;
            return vec3{x, wy + ry * uy, rz * uz};
        };
        for (int k = 0; k < 3; k++) {
            if (k == 2) m.st = needleRed; else m.st = dial;
            float s0 = ns[k], s1 = ns[k + 1];
            float w0 = nw[k], w1 = nw[k + 1];
            qSide(NP(s0, -w0), NP(s1, -w1), NP(s1, w1), NP(s0, w0), dir);
        }

        m.st = hubMat;
        m.cyl(vec3{dir * 0.093f, wy, 0.0f}, vec3{dir * 0.104f, wy, 0.0f}, 0.0115f, 0.0100f, 6, true);
    };

    buildDial(1.0f);
    buildDial(-1.0f);

    // Aufkleberreste und Lackabplatzer
    auto mix3 = [](vec3 a, vec3 b, float t) -> vec3 { return a + (b - a) * t; };

    auto facetPatch = [&](int j, int i, float u0, float u1, float v0, float v1, float off, const auto &mat) {
        int ip = (i + 1) % 12;
        vec3 a0 = R[j][i], a1 = R[j][ip];
        vec3 b0 = R[j + 1][i], b1 = R[j + 1][ip];
        vec3 n = norm(cross(b0 - a0, a1 - a0));
        auto P = [&](float u, float v) -> vec3 {
            vec3 lo = mix3(a0, a1, u);
            vec3 hi = mix3(b0, b1, u);
            return mix3(lo, hi, v) + n * off;
        };
        m.st = mat;
        m.quad(P(u0, v0), P(u0, v1), P(u1, v1), P(u1, v0));
    };

    auto polePt = [](float y, float a, float rad) -> vec3 {
        return vec3{rad * std::cos(a), y, rad * std::sin(a)};
    };
    auto poleQuad = [&](float y0, float y1, float a0, float a1, float rad) {
        m.quad(polePt(y0, a0, rad), polePt(y1, a0, rad),
               polePt(y1, a1, rad), polePt(y0, a1, rad));
    };

    // Abgewetzte Lackstellen am Gusskoerper
    facetPatch(0, 11, 0.18f, 0.72f, 0.18f, 0.82f, 0.0015f, rust);
    facetPatch(1, 2, 0.15f, 0.55f, 0.15f, 0.80f, 0.0015f, rust);
    facetPatch(4, 3, 0.22f, 0.58f, 0.10f, 0.42f, 0.0015f, bare);
    facetPatch(7, 1, 0.18f, 0.66f, 0.22f, 0.80f, 0.0015f, bare);
    facetPatch(5, 11, 0.10f, 0.36f, 0.15f, 0.75f, 0.0015f, bare);
    facetPatch(2, 7, 0.25f, 0.65f, 0.10f, 0.72f, 0.0015f, rust);
    facetPatch(1, 6, 0.30f, 0.70f, 0.20f, 0.60f, 0.0015f, bare);
    m.st = rust;
    poleQuad(0.172f, 0.295f, -0.22f, 0.08f, 0.0305f);

    // Aufkleberrest seitlich am Kopf
    facetPatch(2, 9, 0.50f, 0.85f, 0.08f, 0.30f, 0.0018f, labelGlue);
    facetPatch(2, 9, 0.15f, 0.50f, 0.08f, 0.30f, 0.0024f, labelCream);
    facetPatch(2, 9, 0.15f, 0.85f, 0.30f, 0.88f, 0.0024f, labelCream);
    facetPatch(2, 9, 0.22f, 0.78f, 0.56f, 0.72f, 0.0032f, labelRed);

    // Zerrissener Aufkleber am Pfosten
    m.st = labelCream;
    poleQuad(0.735f, 0.820f, -0.55f, -0.08f, 0.0307f);
    poleQuad(0.760f, 0.820f, -0.08f, 0.28f, 0.0307f);
    poleQuad(0.700f, 0.735f, -0.55f, -0.35f, 0.0307f);
    m.st = labelRed;
    poleQuad(0.778f, 0.800f, -0.45f, 0.18f, 0.0318f);

    // Schrauben am Gehaeuse-Grat
    auto seamBolt = [&](float y, float side) {
        float hz = hzAt(y);
        if (y < 1.2f) m.st = rust; else m.st = bare;
        m.cyl(vec3{0.0f, y, side * (hz - 0.006f)},
              vec3{0.0f, y, side * (hz + 0.021f)},
              0.009f, 0.008f, 6, true);
    };
    seamBolt(1.105f, 1.0f);
    seamBolt(1.105f, -1.0f);
    seamBolt(1.325f, 1.0f);
    seamBolt(1.325f, -1.0f);

    m.X = X0;
}
static void dsNewsstand(MB &m) {
  if (NightMesh::append<grid_placed_dsNewsstand>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(20020517);

    auto rivetX = [&](float x, float y, float z, float rad, float dep) {
        m.X = X0;
        m.cyl(vec3{x, y, z}, vec3{x + dep, y, z}, rad, rad * 0.9f, 5, true);
    };
    auto addPadlock = [&](float x, float y, float z) {
        m.X = X0;
        m.st = S(0xB58B2E, M_METAL, 0.32f, 0.0f, 0.78f);
        m.box(vec3{x, y, z}, vec3{0.016f, 0.034f, 0.028f});
        m.st = S(0x7C8280, M_METAL, 0.30f, 0.0f, 0.85f);
        m.tube(std::vector<vec3>{
            vec3{x, y + 0.028f, z - 0.018f},
            vec3{x, y + 0.062f, z - 0.018f},
            vec3{x, y + 0.076f, z - 0.010f},
            vec3{x, y + 0.080f, z},
            vec3{x, y + 0.076f, z + 0.010f},
            vec3{x, y + 0.062f, z + 0.018f},
            vec3{x, y + 0.028f, z + 0.018f}
        }, 0.0055f, 5);
        m.st = S(0x1B1E1C, M_METAL, 0.50f, 0.0f, 0.20f);
        m.box(vec3{x + 0.018f, y - 0.004f, z}, vec3{0.003f, 0.011f, 0.005f});
    };

    const unsigned int magCol[8] = {
        0xD8342A, 0xE4B52B, 0x2C70B8, 0x2E9B68,
        0x9156A8, 0xE67B2D, 0x1F8FA3, 0xE9DCC0
    };
    const unsigned int magArt[8] = {
        0xF3EAD2, 0x1E2430, 0xE13F34, 0xF5C542,
        0xEAE4D6, 0x2764A8, 0xF08B36, 0x2D9B6E
    };
    const unsigned int candyCol[8] = {
        0xE63946, 0xF4B41A, 0x2E86DE, 0x63B34D,
        0xF28D3B, 0xD84B8C, 0x8E6BC9, 0x22B5A6
    };
    const unsigned int gumCol[6] = {
        0xD53B3B, 0x3B9B5A, 0x2F6FC4, 0x8254B5, 0xE8BE32, 0xE5742D
    };
    const unsigned int lighterCol[6] = {
        0xD63838, 0x2F77C4, 0xE7B62F, 0x3F9B55, 0x8A4DB3, 0xE3712B
    };
    const unsigned int canCol[7] = {
        0xC8342E, 0x2B6FC0, 0xD9D9D2, 0xE1B12A, 0x3D9A62, 0xE37A2D, 0x7E4BA8
    };
    const unsigned int ticketCol[6] = {
        0xD93B34, 0xF0C034, 0x2F75B0, 0x3D9A55, 0x8B5BA8, 0xE4762D
    };

    m.X = X0;
    m.st = S(0x173D2C, M_CARPAINT, 0.55f, 0.0f, 0.15f);
    m.roundBox(vec3{0.0f, 0.055f, 0.0f}, vec3{0.86f, 0.055f, 1.62f}, 0.018f);
    m.st = S(0x3A403C, M_PLAIN, 0.85f, 0.0f, 0.0f);
    m.box(vec3{0.0f, 0.125f, 0.0f}, vec3{0.84f, 0.015f, 1.60f});
    m.st = S(0x23282A, M_RUBBER, 0.90f, 0.0f, 0.0f);
    m.box(vec3{-0.15f, 0.145f, 0.0f}, vec3{0.35f, 0.006f, 1.30f});
    m.st = S(0x6E7470, M_METAL, 0.55f, 0.0f, 0.60f);
    m.box(vec3{0.845f, 0.150f, -1.39f}, vec3{0.025f, 0.010f, 0.17f});

    m.st = S(0x1F5138, M_CARPAINT, 0.38f, 0.0f, 0.28f);
    m.roundBox(vec3{0.81f, 1.24f, -1.59f}, vec3{0.045f, 1.10f, 0.05f}, 0.012f);
    m.roundBox(vec3{0.81f, 1.24f, 1.59f}, vec3{0.045f, 1.10f, 0.05f}, 0.012f);
    m.roundBox(vec3{-0.82f, 1.24f, -1.58f}, vec3{0.045f, 1.10f, 0.05f}, 0.012f);
    m.roundBox(vec3{-0.82f, 1.24f, 1.58f}, vec3{0.045f, 1.10f, 0.05f}, 0.012f);
    m.st = S(0x173D2C, M_CARPAINT, 0.55f, 0.0f, 0.18f);
    m.box(vec3{0.81f, 0.165f, -1.59f}, vec3{0.065f, 0.025f, 0.072f});
    m.box(vec3{0.81f, 0.165f, 1.59f}, vec3{0.065f, 0.025f, 0.072f});
    m.box(vec3{-0.82f, 0.165f, -1.58f}, vec3{0.065f, 0.025f, 0.072f});
    m.box(vec3{-0.82f, 0.165f, 1.58f}, vec3{0.065f, 0.025f, 0.072f});
    m.st = S(0x59605C, M_METAL, 0.35f, 0.0f, 0.80f);
    for (int i = 0; i < 4; ++i) {
        float y = 0.45f + i * 0.52f;
        rivetX(0.854f, y, -1.59f, 0.011f, 0.014f);
        rivetX(0.854f, y, 1.59f, 0.011f, 0.014f);
    }
    rivetX(0.875f, 0.17f, -1.63f, 0.010f, 0.012f);
    rivetX(0.875f, 0.17f, -1.55f, 0.010f, 0.012f);
    rivetX(0.875f, 0.17f, 1.55f, 0.010f, 0.012f);
    rivetX(0.875f, 0.17f, 1.63f, 0.010f, 0.012f);

    m.st = S(0x1F5138, M_CARPAINT, 0.38f, 0.0f, 0.28f);
    m.roundBox(vec3{0.81f, 2.28f, 0.0f}, vec3{0.045f, 0.06f, 1.62f}, 0.012f);
    m.box(vec3{-0.005f, 2.29f, -1.59f}, vec3{0.83f, 0.05f, 0.045f});
    m.box(vec3{-0.005f, 2.29f, 1.59f}, vec3{0.83f, 0.05f, 0.045f});
    m.box(vec3{-0.82f, 2.29f, 0.0f}, vec3{0.045f, 0.05f, 1.59f});
    m.st = S(0x59605C, M_METAL, 0.35f, 0.0f, 0.80f);
    for (int i = 0; i < 6; ++i) {
        rivetX(0.854f, 2.275f, -1.35f + i * 0.54f, 0.011f, 0.014f);
    }

    m.st = S(0x1E4E36, M_CARPAINT, 0.40f, 0.0f, 0.25f);
    m.box(vec3{0.0f, 1.24f, -1.63f}, vec3{0.80f, 1.10f, 0.025f});
    m.box(vec3{0.0f, 1.24f, 1.63f}, vec3{0.80f, 1.10f, 0.025f});
    m.st = S(0x173D2C, M_CARPAINT, 0.50f, 0.0f, 0.20f);
    m.box(vec3{0.0f, 0.52f, -1.662f}, vec3{0.73f, 0.022f, 0.008f});
    m.box(vec3{0.0f, 1.78f, -1.662f}, vec3{0.73f, 0.022f, 0.008f});
    m.box(vec3{0.0f, 0.52f, 1.662f}, vec3{0.73f, 0.022f, 0.008f});
    m.box(vec3{0.0f, 1.78f, 1.662f}, vec3{0.73f, 0.022f, 0.008f});
    m.st = S(0x163A29, M_CARPAINT, 0.48f, 0.0f, 0.22f);
    for (int s = -1; s <= 1; s += 2) {
        float zz = s * 1.667f;
        m.tube(std::vector<vec3>{vec3{-0.62f, 0.32f, zz}, vec3{0.62f, 2.18f, zz}}, 0.014f, 5);
        m.tube(std::vector<vec3>{vec3{-0.62f, 2.18f, zz}, vec3{0.62f, 0.32f, zz}}, 0.014f, 5);
    }

    m.st = S(0x1B4431, M_CARPAINT, 0.50f, 0.0f, 0.15f);
    m.box(vec3{-0.83f, 1.24f, 0.0f}, vec3{0.025f, 1.10f, 1.60f});
    m.st = S(0xC8BFA3, M_PLAIN, 0.85f, 0.0f, 0.0f);
    m.box(vec3{-0.80f, 1.24f, 0.0f}, vec3{0.008f, 1.095f, 1.57f});
    m.st = S(0x1F5138, M_CARPAINT, 0.40f, 0.0f, 0.25f);
    m.box(vec3{-0.789f, 1.24f, -1.57f}, vec3{0.010f, 1.09f, 0.03f});
    m.box(vec3{-0.789f, 1.24f, 1.57f}, vec3{0.010f, 1.09f, 0.03f});
    m.box(vec3{-0.789f, 1.24f, -0.24f}, vec3{0.010f, 1.09f, 0.025f});
    m.box(vec3{-0.789f, 1.24f, 0.40f}, vec3{0.010f, 1.09f, 0.025f});
    m.st = S(0x173D2C, M_CARPAINT, 0.50f, 0.0f, 0.20f);
    m.cyl(vec3{0.81f, 2.08f, -1.54f}, vec3{0.81f, 2.22f, -1.29f}, 0.016f, 0.014f, 6, true);
    m.cyl(vec3{0.81f, 2.08f, 1.54f}, vec3{0.81f, 2.22f, 1.29f}, 0.016f, 0.014f, 6, true);

    m.st = S(0x1C4733, M_CARPAINT, 0.55f, 0.0f, 0.10f);
    m.box(vec3{-0.783f, 1.58f, 0.09f}, vec3{0.012f, 0.22f, 0.23f});
    m.st = S(0xD3A62C, M_METAL, 0.30f, 0.0f, 0.75f);
    m.box(vec3{-0.767f, 1.775f, 0.09f}, vec3{0.012f, 0.014f, 0.23f});
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 4; ++col) {
            m.st = S(ticketCol[(row * 2 + col) % 6], M_PLAIN, 0.60f, 0.0f, 0.0f);
            m.box(vec3{-0.766f, 1.42f + row * 0.125f, -0.045f + col * 0.09f}, vec3{0.004f, 0.042f, 0.038f});
        }
    }

    m.st = S(0x1F5138, M_CARPAINT, 0.40f, 0.0f, 0.25f);
    m.roundBox(vec3{0.61f, 0.55f, 0.165f}, vec3{0.26f, 0.41f, 1.365f}, 0.015f);
    m.st = S(0x153327, M_CARPAINT, 0.60f, 0.0f, 0.10f);
    m.box(vec3{0.873f, 0.21f, 0.165f}, vec3{0.008f, 0.055f, 1.36f});
    m.st = S(0x959A92, M_METAL, 0.38f, 0.0f, 0.75f);
    m.roundBox(vec3{0.605f, 0.985f, 0.165f}, vec3{0.315f, 0.025f, 1.385f}, 0.012f);
    m.st = S(0x173D2C, M_CARPAINT, 0.50f, 0.0f, 0.20f);
    m.box(vec3{0.873f, 0.90f, 0.165f}, vec3{0.012f, 0.032f, 1.365f});
    m.st = S(0x255C40, M_CARPAINT, 0.42f, 0.0f, 0.22f);
    m.roundBox(vec3{0.877f, 0.57f, -0.68f}, vec3{0.012f, 0.275f, 0.295f}, 0.008f);
    m.roundBox(vec3{0.877f, 0.57f, 0.66f}, vec3{0.012f, 0.275f, 0.295f}, 0.008f);
    m.box(vec3{0.878f, 0.57f, 1.10f}, vec3{0.009f, 0.26f, 0.045f});
    m.box(vec3{0.878f, 0.57f, 1.34f}, vec3{0.009f, 0.26f, 0.045f});
    m.box(vec3{0.878f, 0.57f, -1.09f}, vec3{0.009f, 0.26f, 0.045f});
    m.st = S(0x173D2C, M_CARPAINT, 0.50f, 0.0f, 0.18f);
    m.box(vec3{0.877f, 0.57f, -0.04f}, vec3{0.009f, 0.27f, 0.21f});
    m.st = S(0x0E1A15, M_METAL, 0.60f, 0.0f, 0.30f);
    for (int k = 0; k < 5; ++k) {
        m.box(vec3{0.889f, 0.38f + k * 0.095f, -0.04f}, vec3{0.004f, 0.014f, 0.17f});
    }
    m.st = S(0x4C5350, M_METAL, 0.40f, 0.0f, 0.80f);
    m.box(vec3{0.891f, 0.34f, -0.955f}, vec3{0.012f, 0.045f, 0.012f});
    m.box(vec3{0.891f, 0.82f, -0.955f}, vec3{0.012f, 0.045f, 0.012f});
    m.box(vec3{0.891f, 0.34f, 0.935f}, vec3{0.012f, 0.045f, 0.012f});
    m.box(vec3{0.891f, 0.82f, 0.935f}, vec3{0.012f, 0.045f, 0.012f});
    m.box(vec3{0.894f, 0.675f, -0.43f}, vec3{0.012f, 0.028f, 0.036f});
    m.box(vec3{0.894f, 0.675f, 0.405f}, vec3{0.012f, 0.028f, 0.036f});
    m.box(vec3{0.902f, 0.652f, -0.43f}, vec3{0.012f, 0.014f, 0.012f});
    m.box(vec3{0.902f, 0.652f, 0.405f}, vec3{0.012f, 0.014f, 0.012f});
    addPadlock(0.902f, 0.60f, -0.43f);
    addPadlock(0.902f, 0.60f, 0.405f);
    m.st = S(0x59605C, M_METAL, 0.35f, 0.0f, 0.80f);
    rivetX(0.868f, 0.29f, -1.12f, 0.010f, 0.012f);
    rivetX(0.868f, 0.29f, -1.04f, 0.010f, 0.012f);
    rivetX(0.868f, 0.29f, 0.04f, 0.010f, 0.012f);
    rivetX(0.868f, 0.29f, 0.16f, 0.010f, 0.012f);
    rivetX(0.868f, 0.29f, 1.03f, 0.010f, 0.012f);
    rivetX(0.868f, 0.29f, 1.15f, 0.010f, 0.012f);
    rivetX(0.868f, 0.29f, 1.28f, 0.010f, 0.012f);
    rivetX(0.868f, 0.29f, 1.42f, 0.010f, 0.012f);

    m.st = S(0x8A4A2B, M_METAL, 0.92f, 0.0f, 0.10f);
    for (int i = 0; i < 5; ++i) {
        float z = -1.10f + r.r(0.0f, 2.20f);
        m.box(vec3{0.883f, 0.19f + r.r(-0.018f, 0.018f), z}, vec3{0.002f, r.r(0.008f, 0.020f), r.r(0.020f, 0.060f)});
    }

    m.X = X0;
    m.st = S(0x8E9592, M_METAL, 0.32f, 0.0f, 0.82f);
    for (int k = 0; k < 4; ++k) {
        float a = PI * 0.25f + k * PI * 0.5f;
        float ca = std::cos(a);
        float sa = std::sin(a);
        m.cyl(vec3{0.45f + 0.148f * ca, 0.14f, -1.39f + 0.148f * sa},
              vec3{0.45f + 0.080f * ca, 0.705f, -1.39f + 0.080f * sa},
              0.014f, 0.012f, 8, true);
    }
    m.st = S(0x646A67, M_METAL, 0.40f, 0.0f, 0.80f);
    m.cyl(vec3{0.45f, 0.705f, -1.39f}, vec3{0.45f, 0.745f, -1.39f}, 0.085f, 0.085f, 10, true);
    m.st = S(0x8E9592, M_METAL, 0.32f, 0.0f, 0.82f);
    {
        std::vector<vec3> ring;
        for (int i = 0; i <= 12; ++i) {
            float a = i * TAU / 12.0f;
            ring.push_back(vec3{0.45f + 0.124f * std::cos(a), 0.36f, -1.39f + 0.124f * std::sin(a)});
        }
        m.tube(ring, 0.011f, 5);
    }
    m.st = S(0x722923, M_CLOTH, 0.72f, 0.0f, 0.0f);
    m.cyl(vec3{0.45f, 0.745f, -1.39f}, vec3{0.45f, 0.805f, -1.39f}, 0.145f, 0.145f, 14, true);
    m.cyl(vec3{0.45f, 0.805f, -1.39f}, vec3{0.45f, 0.827f, -1.39f}, 0.132f, 0.132f, 14, true);
    m.st = S(0x9DA29C, M_METAL, 0.30f, 0.0f, 0.80f);
    {
        std::vector<vec3> rim;
        for (int i = 0; i <= 12; ++i) {
            float a = i * TAU / 12.0f;
            rim.push_back(vec3{0.45f + 0.146f * std::cos(a), 0.795f, -1.39f + 0.146f * std::sin(a)});
        }
        m.tube(rim, 0.008f, 4);
    }

    m.X = X0;
    m.st = S(0x173D2C, M_CARPAINT, 0.50f, 0.0f, 0.15f);
    m.box(vec3{-0.746f, 1.585f, -0.89f}, vec3{0.046f, 0.535f, 0.65f});
    m.box(vec3{-0.6225f, 1.59f, -1.535f}, vec3{0.0775f, 0.54f, 0.018f});
    m.box(vec3{-0.6225f, 1.59f, -0.245f}, vec3{0.0775f, 0.54f, 0.018f});
    m.box(vec3{-0.6225f, 2.105f, -0.89f}, vec3{0.0775f, 0.025f, 0.66f});
    m.st = S(0x255C40, M_CARPAINT, 0.42f, 0.0f, 0.22f);
    m.box(vec3{-0.60f, 1.139f, -0.89f}, vec3{0.055f, 0.018f, 0.645f});
    m.box(vec3{-0.60f, 1.449f, -0.89f}, vec3{0.055f, 0.018f, 0.645f});
    m.box(vec3{-0.60f, 1.759f, -0.89f}, vec3{0.055f, 0.018f, 0.645f});
    m.st = S(0x9BA09B, M_METAL, 0.35f, 0.0f, 0.75f);
    for (int i = 0; i < 6; ++i) {
        float z = -1.345f + i * 0.18f;
        m.cyl(vec3{-0.553f, 1.157f, z}, vec3{-0.553f, 2.105f, z}, 0.007f, 0.007f, 5, true);
    }
    for (int row = 0; row < 3; ++row) {
        float ry = 1.29f + row * 0.31f;
        for (int col = 0; col < 7; ++col) {
            float zc = -1.435f + col * 0.18f;
            int idx = (row * 5 + col * 3) % 8;
            int ai = (row * 2 + col * 5 + 3) % 8;
            m.st = S(magCol[idx], M_PLAIN, 0.45f + r.r(0.0f, 0.10f), 0.0f, 0.0f);
            mat4 Xm = X0 * mTrans(vec3{-0.670f + r.r(-0.002f, 0.002f), ry + r.r(-0.004f, 0.004f), zc})
                      * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, 0.18f + r.r(-0.03f, 0.035f)))
                      * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, r.r(-0.075f, 0.075f)));
            m.X = Xm;
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.007f, 0.135f, 0.082f});
            m.st = S(magArt[ai], M_PLAIN, 0.50f, 0.0f, 0.0f);
            m.X = Xm * mTrans(vec3{0.0085f, 0.088f, 0.0f});
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0015f, 0.026f, 0.070f});
            m.X = Xm * mTrans(vec3{0.0085f, -0.005f, r.r(-0.010f, 0.010f)});
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0015f, 0.052f, 0.052f});
        }
    }

    m.X = X0;
    m.st = S(0xD8D3C2, M_METAL, 0.48f, 0.0f, 0.15f);
    m.box(vec3{-0.625f, 0.22f, 0.975f}, vec3{0.165f, 0.08f, 0.575f});
    m.box(vec3{-0.775f, 1.065f, 0.975f}, vec3{0.015f, 0.765f, 0.575f});
    m.box(vec3{-0.625f, 1.065f, 0.4225f}, vec3{0.165f, 0.765f, 0.0225f});
    m.box(vec3{-0.625f, 1.065f, 1.5275f}, vec3{0.165f, 0.765f, 0.0225f});
    m.st = S(0x285C42, M_CARPAINT, 0.42f, 0.0f, 0.22f);
    m.roundBox(vec3{-0.625f, 1.885f, 0.975f}, vec3{0.165f, 0.055f, 0.575f}, 0.015f);
    m.box(vec3{-0.448f, 1.885f, 0.975f}, vec3{0.022f, 0.05f, 0.50f});
    m.st = S(0xEEE9D6, M_PLAIN, 0.50f, 0.0f, 0.0f);
    m.box(vec3{-0.424f, 1.885f, 0.78f}, vec3{0.002f, 0.026f, 0.12f});
    m.st = S(0xC6332C, M_PLAIN, 0.50f, 0.0f, 0.0f);
    m.box(vec3{-0.424f, 1.885f, 0.96f}, vec3{0.002f, 0.018f, 0.08f});
    m.st = S(0x2C6DB2, M_PLAIN, 0.50f, 0.0f, 0.0f);
    m.box(vec3{-0.424f, 1.885f, 1.12f}, vec3{0.002f, 0.018f, 0.09f});
    m.st = S(0x1A2A22, M_METAL, 0.60f, 0.0f, 0.30f);
    for (int i = 0; i < 4; ++i) {
        m.box(vec3{-0.456f, 0.175f + i * 0.032f, 0.975f}, vec3{0.006f, 0.009f, 0.40f});
    }
    m.st = S(0xAEB2AC, M_METAL, 0.40f, 0.0f, 0.55f);
    for (int i = 0; i < 4; ++i) {
        float sy = 0.60f + i * 0.32f;
        m.box(vec3{-0.63f, sy, 0.975f}, vec3{0.125f, 0.012f, 0.53f});
        m.box(vec3{-0.500f, sy, 0.975f}, vec3{0.008f, 0.018f, 0.532f});
        m.st = S(0xEFE8D4, M_PLAIN, 0.70f, 0.0f, 0.0f);
        m.box(vec3{-0.490f, sy - 0.002f, 0.975f}, vec3{0.002f, 0.012f, 0.50f});
        m.st = S(0xAEB2AC, M_METAL, 0.40f, 0.0f, 0.55f);
    }

    const float canBase[4] = {0.30f, 0.612f, 1.252f, 1.572f};
    for (int row = 0; row < 4; ++row) {
        for (int j = 0; j < 7; ++j) {
            float z = 0.525f + j * 0.145f;
            float y0 = canBase[row];
            int ci = (row * 3 + j * 2 + r.i(2)) % 7;
            m.st = S(canCol[ci], M_METAL, 0.34f + r.r(0.0f, 0.12f), 0.0f, 0.38f);
            m.cyl(vec3{-0.60f, y0, z}, vec3{-0.60f, y0 + 0.12f, z}, 0.033f, 0.033f, 8, true);
            m.st = S((ci == 0 || ci == 2) ? 0xC8342E : 0xF1ECD9, M_PLAIN, 0.55f, 0.0f, 0.0f);
            m.cyl(vec3{-0.60f, y0 + 0.030f, z}, vec3{-0.60f, y0 + 0.090f, z}, 0.0345f, 0.0345f, 8, false);
        }
    }
    for (int j = 0; j < 7; ++j) {
        float z = 0.525f + j * 0.145f;
        m.st = S((j % 2 == 0) ? 0x2B7A4C : 0x2B6FB0, M_PLAIN, 0.18f, 0.0f, 0.10f);
        m.cyl(vec3{-0.60f, 0.932f, z}, vec3{-0.60f, 1.075f, z}, 0.034f, 0.034f, 8, true);
        m.cyl(vec3{-0.60f, 1.075f, z}, vec3{-0.60f, 1.125f, z}, 0.034f, 0.016f, 8, true);
        m.st = S(0xC2C6C5, M_METAL, 0.25f, 0.0f, 0.85f);
        m.cyl(vec3{-0.60f, 1.125f, z}, vec3{-0.60f, 1.150f, z}, 0.018f, 0.018f, 8, true);
        m.st = S((j % 3 == 0) ? 0xD23B32 : 0xF1EAD6, M_PLAIN, 0.55f, 0.0f, 0.0f);
        m.cyl(vec3{-0.60f, 0.960f, z}, vec3{-0.60f, 1.035f, z}, 0.0355f, 0.0355f, 8, false);
    }

    const float doorH = 1.54f;
    const float doorW = 1.06f;
    const mat4 Xd = X0 * mTrans(vec3{-0.452f, 0.30f, 1.53f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, -0.58f));
    m.st = S(0x1E4E36, M_CARPAINT, 0.35f, 0.0f, 0.30f);
    m.X = Xd;
    m.box(vec3{0.0f, doorH * 0.5f, -0.025f}, vec3{0.022f, doorH * 0.5f, 0.025f});
    m.box(vec3{0.0f, doorH * 0.5f, -(doorW - 0.03f)}, vec3{0.022f, doorH * 0.5f, 0.03f});
    m.box(vec3{0.0f, doorH - 0.035f, -doorW * 0.5f}, vec3{0.022f, 0.035f, doorW * 0.5f});
    m.box(vec3{0.0f, 0.035f, -doorW * 0.5f}, vec3{0.022f, 0.035f, doorW * 0.5f});
    m.st = S(0xBFDDE8, M_PLAIN, 0.12f, 0.18f, 0.25f);
    m.X = Xd * mTrans(vec3{0.006f, 0.77f, -0.54f}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, 0.505f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.003f, 0.80f, 0.015f});
    m.st = S(0x9DA3A0, M_METAL, 0.22f, 0.0f, 0.88f);
    m.X = Xd;
    m.cyl(vec3{0.056f, 0.70f, -doorW + 0.105f}, vec3{0.056f, 1.12f, -doorW + 0.105f}, 0.017f, 0.017f, 8, true);
    m.box(vec3{0.038f, 0.72f, -doorW + 0.105f}, vec3{0.022f, 0.013f, 0.013f});
    m.box(vec3{0.038f, 1.10f, -doorW + 0.105f}, vec3{0.022f, 0.013f, 0.013f});
    m.st = S(0x545B58, M_METAL, 0.35f, 0.0f, 0.80f);
    m.X = Xd;
    m.box(vec3{0.015f, 0.16f, 0.012f}, vec3{0.04f, 0.055f, 0.024f});
    m.box(vec3{0.015f, doorH - 0.16f, 0.012f}, vec3{0.04f, 0.055f, 0.024f});

    m.X = X0;
    m.st = S(0x123B88, M_CARPAINT, 0.35f, 0.0f, 0.15f);
    m.roundBox(vec3{-0.777f, 2.145f, 0.945f}, vec3{0.015f, 0.18f, 0.525f}, 0.010f);
    m.st = S(0xD3A62C, M_METAL, 0.28f, 0.0f, 0.82f);
    m.box(vec3{-0.755f, 2.319f, 0.945f}, vec3{0.016f, 0.018f, 0.545f});
    m.box(vec3{-0.755f, 1.971f, 0.945f}, vec3{0.016f, 0.018f, 0.545f});
    m.box(vec3{-0.755f, 2.145f, 0.432f}, vec3{0.016f, 0.162f, 0.018f});
    m.box(vec3{-0.755f, 2.145f, 1.458f}, vec3{0.016f, 0.162f, 0.018f});
    m.cyl(vec3{-0.762f, 2.15f, 0.945f}, vec3{-0.715f, 2.15f, 0.945f}, 0.125f, 0.125f, 16, true);
    m.st = S(0xF2EAD4, M_PLAIN, 0.45f, 0.0f, 0.0f);
    m.cyl(vec3{-0.716f, 2.15f, 0.945f}, vec3{-0.704f, 2.15f, 0.945f}, 0.100f, 0.100f, 12, true);
    m.st = S(0xC8202A, M_PLAIN, 0.40f, 0.0f, 0.0f);
    for (int k = 0; k < 5; ++k) {
        m.X = X0 * mTrans(vec3{-0.700f, 2.15f, 0.945f}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, k * TAU / 5.0f))
              * mTrans(vec3{0.0f, 0.056f, 0.0f});
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.005f, 0.054f, 0.016f});
    }
    m.X = X0;
    const unsigned int ballC[4] = {0xF2C230, 0xF1EAD8, 0xF1EAD8, 0xC8202A};
    const float ballY[4] = {2.205f, 2.095f, 2.205f, 2.095f};
    const float ballZ[4] = {0.575f, 0.705f, 1.315f, 1.185f};
    for (int i = 0; i < 4; ++i) {
        m.st = S(ballC[i], M_PLAIN, 0.40f, 0.0f, 0.0f);
        m.cyl(vec3{-0.764f, ballY[i], ballZ[i]}, vec3{-0.744f, ballY[i], ballZ[i]}, 0.045f, 0.045f, 10, true);
    }
    m.st = S(0xE6D6A6, M_PLAIN, 0.60f, 0.0f, 0.0f);
    m.X = X0 * mTrans(vec3{-0.759f, 2.06f, 0.70f}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, -0.22f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.002f, 0.012f, 0.29f});

    m.X = X0;
    m.st = S(0x1D4A34, M_CARPAINT, 0.40f, 0.0f, 0.25f);
    m.roundBox(vec3{-0.005f, 2.40f, 0.0f}, vec3{0.935f, 0.06f, 1.685f}, 0.025f);
    m.st = S(0x163C2A, M_CARPAINT, 0.50f, 0.0f, 0.20f);
    m.box(vec3{-0.005f, 2.465f, -0.90f}, vec3{0.90f, 0.006f, 0.018f});
    m.box(vec3{-0.005f, 2.465f, 0.0f}, vec3{0.90f, 0.006f, 0.018f});
    m.box(vec3{-0.005f, 2.465f, 0.90f}, vec3{0.90f, 0.006f, 0.018f});
    m.st = S(0xD4B05C, M_CARPAINT, 0.45f, 0.0f, 0.30f);
    m.box(vec3{0.931f, 2.425f, 0.0f}, vec3{0.006f, 0.008f, 1.66f});

    const float slope = std::atan2(0.185f, 0.430f);
    const float slenHalf = std::sqrt(0.185f * 0.185f + 0.430f * 0.430f) * 0.5f;
    for (int k = 0; k < 8; ++k) {
        float zc = -1.40f + k * 0.40f;
        m.st = S((k % 2 == 0) ? 0xE5D5A6 : 0x24543A, M_CLOTH, 0.82f, 0.0f, 0.0f);
        m.X = X0 * mTrans(vec3{0.715f, 2.5675f, zc}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, slope));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{slenHalf, 0.008f, 0.198f});
    }
    m.st = S(0xD7AC45, M_CLOTH, 0.70f, 0.0f, 0.0f);
    for (int k = 1; k < 8; ++k) {
        m.X = X0 * mTrans(vec3{0.715f, 2.5675f, -1.60f + k * 0.40f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, slope));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{slenHalf, 0.010f, 0.004f});
    }
    m.X = X0;
    m.st = S(0x173D2C, M_CARPAINT, 0.45f, 0.0f, 0.30f);
    m.cyl(vec3{0.50f, 2.463f, -1.60f}, vec3{0.50f, 2.463f, 1.60f}, 0.014f, 0.014f, 8, true);
    m.cyl(vec3{0.93f, 2.660f, -1.60f}, vec3{0.93f, 2.660f, 1.60f}, 0.016f, 0.016f, 8, true);
    for (int k = -1; k <= 1; ++k) {
        float z = k * 0.8f;
        m.cyl(vec3{0.50f, 2.456f, z}, vec3{0.93f, 2.648f, z}, 0.010f, 0.010f, 6, true);
    }
    m.st = S(0x1F5138, M_CARPAINT, 0.42f, 0.0f, 0.28f);
    m.box(vec3{0.86f, 2.466f, -1.50f}, vec3{0.035f, 0.006f, 0.035f});
    m.box(vec3{0.86f, 2.466f, 1.50f}, vec3{0.035f, 0.006f, 0.035f});
    m.cyl(vec3{0.86f, 2.466f, -1.50f}, vec3{0.92f, 2.648f, -1.50f}, 0.014f, 0.014f, 6, true);
    m.cyl(vec3{0.86f, 2.466f, 1.50f}, vec3{0.92f, 2.648f, 1.50f}, 0.014f, 0.014f, 6, true);
    m.st = S(0xD7AC45, M_CLOTH, 0.75f, 0.0f, 0.0f);
    m.box(vec3{0.929f, 2.644f, 0.0f}, vec3{0.010f, 0.012f, 1.56f});
    for (int k = 0; k < 20; ++k) {
        float zc = -1.52f + k * 0.16f;
        float hy = 0.058f + r.r(0.0f, 0.010f);
        m.st = S((k % 2 == 0) ? 0xD9B45C : 0xEFE1B5, M_CLOTH, 0.85f, 0.0f, 0.0f);
        m.box(vec3{0.936f, 2.632f - hy + 0.002f, zc}, vec3{0.007f, hy, 0.016f});
        m.st = S((k % 2 == 0) ? 0xC69B43 : 0xDCCB9A, M_CLOTH, 0.85f, 0.0f, 0.0f);
        m.box(vec3{0.936f, 2.638f, zc}, vec3{0.010f, 0.012f, 0.020f});
    }

    m.X = X0;
    m.st = S(0x18412E, M_CARPAINT, 0.40f, 0.0f, 0.30f);
    m.cyl(vec3{0.875f, 2.265f, -1.53f}, vec3{0.875f, 2.265f, 1.53f}, 0.055f, 0.055f, 14, true);
    m.st = S(0x173D2C, M_CARPAINT, 0.45f, 0.0f, 0.20f);
    m.box(vec3{0.855f, 2.260f, -1.565f}, vec3{0.055f, 0.080f, 0.025f});
    m.box(vec3{0.855f, 2.260f, 1.565f}, vec3{0.055f, 0.080f, 0.025f});
    m.st = S(0x255C40, M_CARPAINT, 0.40f, 0.0f, 0.25f);
    m.box(vec3{0.931f, 2.170f, 0.0f}, vec3{0.011f, 0.040f, 1.50f});
    m.st = S(0x1B4B34, M_CARPAINT, 0.42f, 0.0f, 0.25f);
    m.box(vec3{0.928f, 2.095f, 0.0f}, vec3{0.016f, 0.036f, 1.50f});
    m.st = S(0x153A2A, M_CARPAINT, 0.48f, 0.0f, 0.22f);
    m.box(vec3{0.900f, 2.150f, -1.535f}, vec3{0.028f, 0.090f, 0.022f});
    m.box(vec3{0.900f, 2.150f, 1.535f}, vec3{0.028f, 0.090f, 0.022f});
    m.st = S(0x4E5451, M_METAL, 0.40f, 0.0f, 0.75f);
    m.box(vec3{0.946f, 2.080f, 0.0f}, vec3{0.004f, 0.040f, 0.030f});
    m.box(vec3{0.952f, 2.095f, 0.0f}, vec3{0.004f, 0.012f, 0.016f});
    addPadlock(0.928f, 1.985f, 0.0f);
    m.st = S(0x59605C, M_METAL, 0.35f, 0.0f, 0.80f);
    for (int i = 0; i < 5; ++i) {
        rivetX(0.943f, 2.095f, -1.20f + i * 0.60f, 0.009f, 0.005f);
    }

    m.st = S(0x17191A, M_RUBBER, 0.85f, 0.0f, 0.0f);
    m.cyl(vec3{0.842f, 2.212f, -1.45f}, vec3{0.842f, 2.212f, 1.45f}, 0.008f, 0.008f, 6, true);
    for (int k = 0; k < 4; ++k) {
        float zc = -1.10f + k * 0.73f;
        float yb = 1.985f + r.r(-0.012f, 0.012f);
        m.st = S(0x17191A, M_RUBBER, 0.85f, 0.0f, 0.0f);
        m.tube(std::vector<vec3>{
            vec3{0.842f, 2.212f, zc},
            vec3{0.870f, 2.160f, zc + 0.012f},
            vec3{0.885f, yb + 0.100f, zc}
        }, 0.006f, 5);
        m.st = S(0x3C3A34, M_METAL, 0.45f, 0.0f, 0.55f);
        m.cyl(vec3{0.885f, yb + 0.048f, zc}, vec3{0.885f, yb + 0.100f, zc}, 0.020f, 0.023f, 8, true);
        m.st = S(0xFFDE96, M_PLAIN, 0.25f, 1.0f, 0.0f);
        m.ball(vec3{0.885f, yb, zc}, vec3{0.041f, 0.050f, 0.041f}, 10, 7);
    }

    m.X = X0;
    m.st = S(0x1F4D37, M_CARPAINT, 0.50f, 0.0f, 0.10f);
    m.box(vec3{0.825f, 1.030f, -0.81f}, vec3{0.050f, 0.020f, 0.33f});
    m.box(vec3{0.735f, 1.060f, -0.81f}, vec3{0.080f, 0.050f, 0.33f});
    m.box(vec3{0.640f, 1.085f, -0.81f}, vec3{0.105f, 0.075f, 0.33f});
    m.st = S(0xE6D6A8, M_PLAIN, 0.65f, 0.0f, 0.0f);
    m.box(vec3{0.879f, 1.056f, -0.81f}, vec3{0.006f, 0.012f, 0.33f});
    m.box(vec3{0.819f, 1.116f, -0.81f}, vec3{0.006f, 0.012f, 0.33f});
    m.box(vec3{0.749f, 1.166f, -0.81f}, vec3{0.006f, 0.012f, 0.33f});
    m.st = S(0xF5F0DF, M_PLAIN, 0.70f, 0.0f, 0.0f);
    m.box(vec3{0.886f, 1.062f, -0.81f}, vec3{0.002f, 0.008f, 0.28f});
    m.box(vec3{0.826f, 1.122f, -0.81f}, vec3{0.002f, 0.008f, 0.28f});
    m.box(vec3{0.756f, 1.172f, -0.81f}, vec3{0.002f, 0.008f, 0.28f});
    const float cx[3] = {0.835f, 0.775f, 0.710f};
    const float cy[3] = {1.090f, 1.150f, 1.200f};
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 7; ++col) {
            float zc = -1.095f + col * 0.09f;
            int idx = (row * 3 + col * 2 + r.i(2)) % 8;
            m.st = S(candyCol[idx], M_PLAIN, 0.50f, 0.0f, 0.0f);
            m.box(vec3{cx[row], cy[row], zc}, vec3{0.020f, 0.040f, 0.036f});
            m.st = S(0xF4EEDC, M_PLAIN, 0.60f, 0.0f, 0.0f);
            m.box(vec3{cx[row] + 0.021f, cy[row] + 0.006f, zc}, vec3{0.002f, 0.022f, 0.024f});
        }
    }

    m.X = X0;
    m.st = S(0xCCC7B7, M_PLAIN, 0.55f, 0.0f, 0.12f);
    m.box(vec3{0.445f, 1.085f, -0.21f}, vec3{0.115f, 0.075f, 0.185f});
    m.st = S(0xB7B19F, M_PLAIN, 0.60f, 0.0f, 0.15f);
    m.box(vec3{0.564f, 1.085f, -0.21f}, vec3{0.008f, 0.055f, 0.17f});
    m.st = S(0x9FA5A1, M_METAL, 0.25f, 0.0f, 0.85f);
    m.cyl(vec3{0.583f, 1.080f, -0.30f}, vec3{0.583f, 1.080f, -0.12f}, 0.011f, 0.011f, 8, true);
    m.box(vec3{0.575f, 1.080f, -0.285f}, vec3{0.011f, 0.011f, 0.010f});
    m.box(vec3{0.575f, 1.080f, -0.135f}, vec3{0.011f, 0.011f, 0.010f});
    m.st = S(0xAAA594, M_PLAIN, 0.55f, 0.0f, 0.12f);
    m.box(vec3{0.425f, 1.205f, -0.21f}, vec3{0.095f, 0.045f, 0.165f});
    const mat4 Xk = X0 * mTrans(vec3{0.455f, 1.245f, -0.21f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, -0.35f));
    m.st = S(0x77736A, M_PLAIN, 0.55f, 0.0f, 0.20f);
    m.X = Xk;
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.092f, 0.010f, 0.155f});
    for (int a = 0; a < 3; ++a) {
        for (int b = 0; b < 4; ++b) {
            float lxp = -0.052f + a * 0.050f;
            float lzp = -0.105f + b * 0.070f;
            m.st = S((a == 2 && b == 3) ? 0xB83A2E : ((a == 0 && b == 0) ? 0x3D7E52 : 0xE9E3D0), M_PLAIN, 0.50f, 0.0f, 0.0f);
            m.X = Xk * mTrans(vec3{lxp, 0.016f, lzp});
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.015f, 0.010f, 0.022f});
        }
    }
    m.X = X0;
    m.st = S(0x343936, M_METAL, 0.35f, 0.0f, 0.70f);
    m.cyl(vec3{0.398f, 1.25f, -0.21f}, vec3{0.398f, 1.345f, -0.21f}, 0.018f, 0.018f, 8, true);
    m.box(vec3{0.450f, 1.385f, -0.21f}, vec3{0.040f, 0.060f, 0.11f});
    m.st = S(0x7ECF72, M_PLAIN, 0.32f, 0.65f, 0.0f);
    m.box(vec3{0.491f, 1.385f, -0.21f}, vec3{0.004f, 0.040f, 0.088f});
    m.st = S(0x4B504D, M_PLAIN, 0.60f, 0.0f, 0.15f);
    m.box(vec3{0.365f, 1.285f, -0.33f}, vec3{0.040f, 0.035f, 0.055f});
    m.st = S(0xEFE9D6, M_PLAIN, 0.70f, 0.0f, 0.0f);
    m.box(vec3{0.345f, 1.352f, -0.33f}, vec3{0.002f, 0.032f, 0.035f});
    m.st = S(0x3A3A38, M_PLAIN, 0.80f, 0.0f, 0.0f);
    m.box(vec3{0.348f, 1.345f, -0.33f}, vec3{0.0015f, 0.004f, 0.026f});
    m.box(vec3{0.348f, 1.360f, -0.33f}, vec3{0.0015f, 0.004f, 0.022f});
    m.st = S(0x181A1B, M_RUBBER, 0.85f, 0.0f, 0.0f);
    m.tube(std::vector<vec3>{
        vec3{0.33f, 1.07f, -0.30f},
        vec3{0.30f, 1.04f, -0.33f},
        vec3{0.26f, 0.98f, -0.34f},
        vec3{0.22f, 0.78f, -0.34f}
    }, 0.007f, 6);

    m.X = X0;
    m.st = S(0x1F4D37, M_CARPAINT, 0.50f, 0.0f, 0.10f);
    m.box(vec3{0.855f, 1.025f, -0.16f}, vec3{0.035f, 0.015f, 0.26f});
    m.box(vec3{0.795f, 1.045f, -0.16f}, vec3{0.060f, 0.035f, 0.26f});
    m.box(vec3{0.725f, 1.065f, -0.16f}, vec3{0.085f, 0.055f, 0.26f});
    m.st = S(0xE6D6A8, M_PLAIN, 0.65f, 0.0f, 0.0f);
    m.box(vec3{0.896f, 1.046f, -0.16f}, vec3{0.005f, 0.010f, 0.26f});
    m.box(vec3{0.861f, 1.086f, -0.16f}, vec3{0.005f, 0.010f, 0.26f});
    m.box(vec3{0.816f, 1.126f, -0.16f}, vec3{0.005f, 0.010f, 0.26f});
    const float gx[3] = {0.855f, 0.795f, 0.725f};
    const float gy[3] = {1.085f, 1.125f, 1.165f};
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 6; ++col) {
            float zc = -0.370f + col * 0.085f;
            m.st = S(gumCol[(row * 2 + col) % 6], M_PLAIN, 0.48f, 0.0f, 0.0f);
            m.box(vec3{gx[row], gy[row], zc}, vec3{0.017f, 0.045f, 0.037f});
            m.st = S(0xF5F0E2, M_PLAIN, 0.55f, 0.0f, 0.0f);
            m.box(vec3{gx[row] + 0.019f, gy[row], zc}, vec3{0.002f, 0.017f, 0.034f});
        }
    }

    m.X = X0;
    m.st = S(0x1F4D37, M_CARPAINT, 0.50f, 0.0f, 0.10f);
    m.box(vec3{0.855f, 1.022f, 0.33f}, vec3{0.035f, 0.012f, 0.13f});
    m.box(vec3{0.785f, 1.040f, 0.33f}, vec3{0.060f, 0.030f, 0.13f});
    m.box(vec3{0.715f, 1.055f, 0.33f}, vec3{0.085f, 0.045f, 0.13f});
    m.st = S(0xE6D6A8, M_PLAIN, 0.65f, 0.0f, 0.0f);
    m.box(vec3{0.896f, 1.040f, 0.33f}, vec3{0.005f, 0.010f, 0.13f});
    m.box(vec3{0.851f, 1.076f, 0.33f}, vec3{0.005f, 0.010f, 0.13f});
    m.box(vec3{0.806f, 1.106f, 0.33f}, vec3{0.005f, 0.010f, 0.13f});
    const float lxg[3] = {0.855f, 0.815f, 0.765f};
    const float lyg[3] = {1.034f, 1.070f, 1.100f};
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 4; ++col) {
            float zc = 0.236f + col * 0.062f;
            float base = lyg[row];
            m.st = S(lighterCol[(row + col * 2) % 6], M_PLAIN, 0.40f, 0.0f, 0.10f);
            m.cyl(vec3{lxg[row], base, zc}, vec3{lxg[row], base + 0.058f, zc}, 0.012f, 0.012f, 6, true);
            m.st = S(0xBFC2BF, M_METAL, 0.22f, 0.0f, 0.85f);
            m.cyl(vec3{lxg[row], base + 0.058f, zc}, vec3{lxg[row], base + 0.078f, zc}, 0.0115f, 0.0105f, 6, true);
            m.st = S(0x2A2C2B, M_METAL, 0.45f, 0.0f, 0.45f);
            m.box(vec3{lxg[row] + 0.002f, base + 0.082f, zc}, vec3{0.010f, 0.004f, 0.004f});
        }
    }

    m.X = X0;
    for (int s = 0; s < 3; ++s) {
        float sx = 0.69f;
        float sz = 0.79f + s * 0.285f;
        for (int l = 0; l < 6; ++l) {
            float y = 1.022f + l * 0.024f;
            m.st = S((l % 2 == 0) ? 0xDDD6C3 : 0xD1CAB8, M_PLAIN, 0.86f, 0.0f, 0.0f);
            m.X = X0 * mTrans(vec3{sx + r.r(-0.008f, 0.008f), y, sz + r.r(-0.006f, 0.006f)})
                  * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, r.r(-0.035f, 0.035f)));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.155f, 0.012f, 0.115f});
        }
        m.X = X0;
        m.st = S(0x3B3B3A, M_PLAIN, 0.85f, 0.0f, 0.0f);
        m.box(vec3{sx, 1.1555f, sz - 0.055f}, vec3{0.085f, 0.0015f, 0.012f});
        m.box(vec3{sx - 0.020f, 1.1555f, sz - 0.018f}, vec3{0.065f, 0.0015f, 0.006f});
        m.st = S((s % 2 == 0) ? 0x9A3A2C : 0x2A587B, M_PLAIN, 0.80f, 0.0f, 0.0f);
        m.box(vec3{sx + 0.045f, 1.1555f, sz + 0.065f}, vec3{0.045f, 0.0015f, 0.035f});
        float ax = 0.090f + r.r(-0.015f, 0.015f);
        float ay = 0.052f + r.r(-0.008f, 0.012f);
        float az = 0.070f + r.r(-0.012f, 0.012f);
        float rx = sx + r.r(-0.025f, 0.025f);
        float rz = sz + r.r(-0.030f, 0.030f);
        m.st = S((s == 0) ? 0x8B8880 : ((s == 1) ? 0x8A7460 : 0x7A8386), M_ROCK, 0.90f, 0.0f, 0.0f);
        m.X = X0 * mTrans(vec3{rx, 1.154f + ay * 0.93f, rz})
              * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, r.r(0.0f, TAU)))
              * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, r.r(-0.10f, 0.10f)));
        m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{ax, ay, az}, 7, 5);
    }

    m.X = X0;
    m.st = S(0x864728, M_METAL, 0.92f, 0.0f, 0.10f);
    for (int i = 0; i < 3; ++i) {
        float z = -1.58f + r.r(0.0f, 0.34f);
        m.box(vec3{0.862f, 0.045f + r.r(-0.010f, 0.018f), z}, vec3{0.002f, r.r(0.010f, 0.022f), r.r(0.018f, 0.050f)});
    }
    for (int i = 0; i < 2; ++i) {
        float z = 1.53f + r.r(0.0f, 0.07f);
        m.box(vec3{0.862f, 0.045f + r.r(-0.010f, 0.018f), z}, vec3{0.002f, r.r(0.010f, 0.022f), r.r(0.015f, 0.040f)});
    }
    for (int s = -1; s <= 1; s += 2) {
        for (int i = 0; i < 3; ++i) {
            m.box(vec3{0.857f, 0.22f + r.r(0.0f, 0.18f), s * 1.59f + r.r(-0.035f, 0.035f)},
                  vec3{0.002f, r.r(0.012f, 0.032f), r.r(0.012f, 0.026f)});
        }
        m.box(vec3{0.932f, 2.383f, s * 1.56f + r.r(-0.04f, 0.04f)},
              vec3{0.002f, r.r(0.016f, 0.030f), r.r(0.020f, 0.050f)});
    }

    m.X = X0;
}
static void dsWaterTower(MB &m) {
  if (NightMesh::append<grid_placed_dsWaterTower>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(0x7A11);
    auto reset = [&]() { m.X = X0; };
    auto at = [&](vec3 p, quat q) { m.X = X0 * mTrans(p) * mQuat(q); };
    auto yawQ = [&](float a) { return qaxis(vec3{0.0f, 1.0f, 0.0f}, a); };
    auto radial = [&](float a) { return vec3{std::sin(a), 0.0f, std::cos(a)}; };
    auto bar = [&](vec3 a, vec3 b, float w, float t) {
        vec3 d = b - a;
        float L = len(d);
        vec3 dn = d / L;
        vec3 up{0.0f, 1.0f, 0.0f};
        vec3 ax = cross(up, dn);
        float s = len(ax);
        quat q = qaxis(vec3{0.0f, 0.0f, 1.0f}, 0.0f);
        if (s < 1e-5f) {
            if (dn.y < 0.0f) q = qaxis(vec3{0.0f, 0.0f, 1.0f}, PI);
        } else {
            q = qaxis(ax / s, std::acos(clampf(dot(up, dn), -1.0f, 1.0f)));
        }
        at((a + b) * 0.5f, q);
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{w * 0.5f, L * 0.5f, t * 0.5f});
    };

    reset();
    m.st = S(0x50545A, M_METAL, 0.62f, 0.0f, 0.75f);
    for (int sx = -1; sx <= 1; sx += 2)
        for (int sz = -1; sz <= 1; sz += 2)
            m.box(vec3{sx * 1.30f, 0.02f, sz * 1.30f}, vec3{0.21f, 0.02f, 0.21f});

    m.st = S(0x63676B, M_METAL, 0.5f, 0.0f, 0.8f);
    for (int sx = -1; sx <= 1; sx += 2)
        for (int sz = -1; sz <= 1; sz += 2) {
            m.cyl(vec3{sx * 1.415f, 0.03f, sz * 1.30f}, vec3{sx * 1.415f, 0.08f, sz * 1.30f}, 0.026f, 0.026f, 6, true);
            m.cyl(vec3{sx * 1.30f, 0.03f, sz * 1.415f}, vec3{sx * 1.30f, 0.08f, sz * 1.415f}, 0.026f, 0.026f, 6, true);
        }

    m.st = S(0x5A5D60, M_METAL, 0.6f, 0.0f, 0.8f);
    for (int sx = -1; sx <= 1; sx += 2)
        for (int sz = -1; sz <= 1; sz += 2) {
            float cx = sx * 1.30f, cz = sz * 1.30f;
            m.box(vec3{cx - sx * 0.10f, 1.6375f, cz}, vec3{0.10f, 1.6025f, 0.014f});
            m.box(vec3{cx, 1.6375f, cz - sz * 0.10f}, vec3{0.014f, 1.6025f, 0.10f});
        }

    m.st = S(0x777A7C, M_METAL, 0.45f, 0.0f, 0.85f);
    for (int sx = -1; sx <= 1; sx += 2)
        for (int sz = -1; sz <= 1; sz += 2) {
            float cx = sx * 1.30f, cz = sz * 1.30f;
            for (int k = 0; k < 6; ++k) {
                float y = 0.42f + 0.50f * (float)k;
                if ((k & 1) == 0)
                    m.box(vec3{cx - sx * 0.075f, y, cz + sz * 0.014f}, vec3{0.018f, 0.018f, 0.011f});
                else
                    m.box(vec3{cx + sx * 0.014f, y, cz - sz * 0.075f}, vec3{0.011f, 0.018f, 0.018f});
            }
        }

    float girtY[3] = {1.08f, 2.14f, 3.20f};
    m.st = S(0x565A5E, M_METAL, 0.58f, 0.0f, 0.8f);
    for (int li = 0; li < 3; ++li) {
        float y = girtY[li];
        for (int sz = -1; sz <= 1; sz += 2) {
            m.box(vec3{0.0f, y, sz * 1.30f}, vec3{1.30f, 0.0425f, 0.007f});
            m.box(vec3{0.0f, y - 0.0355f, sz * (1.30f - 0.036f)}, vec3{1.30f, 0.007f, 0.043f});
        }
        for (int sx = -1; sx <= 1; sx += 2) {
            m.box(vec3{sx * 1.30f, y, 0.0f}, vec3{0.007f, 0.0425f, 1.30f});
            m.box(vec3{sx * (1.30f - 0.036f), y - 0.0355f, 0.0f}, vec3{0.043f, 0.007f, 1.30f});
        }
    }

    m.st = S(0x4E5357, M_METAL, 0.55f, 0.0f, 0.78f);
    for (int li = 0; li < 3; ++li) {
        float y = girtY[li];
        for (int sx = -1; sx <= 1; sx += 2)
            for (int sz = -1; sz <= 1; sz += 2)
                m.box(vec3{sx * (1.30f - 0.075f), y, sz * 1.313f}, vec3{0.075f, 0.065f, 0.008f});
    }

    m.st = S(0x73777A, M_METAL, 0.42f, 0.0f, 0.85f);
    for (int li = 0; li < 3; ++li) {
        float y = girtY[li];
        for (int sx = -1; sx <= 1; sx += 2)
            for (int sz = -1; sz <= 1; sz += 2)
                m.box(vec3{sx * (1.30f - 0.075f), y, sz * 1.326f}, vec3{0.016f, 0.016f, 0.007f});
    }

    m.st = S(0x4A4E51, M_METAL, 0.6f, 0.0f, 0.8f);
    reset();
    float bayLo[2] = {0.22f, 1.18f};
    float bayHi[2] = {1.00f, 2.06f};
    for (int bi = 0; bi < 2; ++bi) {
        float y0 = bayLo[bi], y1 = bayHi[bi];
        for (int sz = -1; sz <= 1; sz += 2) {
            float z = sz * 1.318f;
            vec3 a1{-1.27f, y0, z}, b1{1.27f, y1, z};
            vec3 a2{-1.27f, y1, z}, b2{1.27f, y0, z};
            bar(a1, b1, 0.055f, 0.012f);
            bar(a2, b2, 0.055f, 0.012f);
            vec3 m1 = (a1 + b1) * 0.5f, m2 = (a2 + b2) * 0.5f;
            vec3 d1 = norm(b1 - a1), d2 = norm(b2 - a2);
            m.st = S(0x645E55, M_METAL, 0.45f, 0.0f, 0.85f);
            bar(m1 - d1 * 0.07f, m1 + d1 * 0.07f, 0.085f, 0.045f);
            bar(m2 - d2 * 0.07f, m2 + d2 * 0.07f, 0.085f, 0.045f);
            m.st = S(0x4A4E51, M_METAL, 0.6f, 0.0f, 0.8f);
        }
        for (int sx = -1; sx <= 1; sx += 2) {
            float x = sx * 1.318f;
            vec3 a1{x, y0, -1.27f}, b1{x, y1, 1.27f};
            vec3 a2{x, y1, -1.27f}, b2{x, y0, 1.27f};
            bar(a1, b1, 0.012f, 0.055f);
            bar(a2, b2, 0.012f, 0.055f);
            vec3 m1 = (a1 + b1) * 0.5f, m2 = (a2 + b2) * 0.5f;
            vec3 d1 = norm(b1 - a1), d2 = norm(b2 - a2);
            m.st = S(0x645E55, M_METAL, 0.45f, 0.0f, 0.85f);
            bar(m1 - d1 * 0.07f, m1 + d1 * 0.07f, 0.045f, 0.085f);
            bar(m2 - d2 * 0.07f, m2 + d2 * 0.07f, 0.045f, 0.085f);
            m.st = S(0x4A4E51, M_METAL, 0.6f, 0.0f, 0.8f);
        }
    }

    reset();
    for (int k = 0; k < 6; ++k) {
        float z = -1.10f + 0.44f * (float)k;
        m.box(vec3{0.0f, 3.28f, z}, vec3{1.74f, 0.045f, 0.028f});
    }

    int dcols[6] = {0x6B5B47, 0x77664F, 0x5F5040, 0x7F6E58, 0x594A39, 0x70604B};
    for (int i = 0; i < 26; ++i) {
        float x = -1.72f + ((float)i + 0.5f) * (3.44f / 26.0f);
        float hw = 0.0615f + r.r(-0.003f, 0.001f);
        float hz = 1.72f + r.r(-0.022f, 0.018f);
        m.st = S(dcols[r.i(6)], M_WOOD, 0.85f + r.r(0.0f, 0.1f), 0.0f, 0.0f);
        m.box(vec3{x + r.r(-0.003f, 0.003f), 3.356f + r.r(-0.002f, 0.002f), r.r(-0.006f, 0.006f)},
              vec3{hw, 0.03f, hz});
    }

    m.st = S(0x4B3E30, M_WOOD, 0.85f, 0.0f, 0.0f);
    for (int sx = -1; sx <= 1; sx += 2)
        m.box(vec3{sx * 1.735f, 3.33f, 0.0f}, vec3{0.02f, 0.055f, 1.735f});
    for (int sz = -1; sz <= 1; sz += 2)
        m.box(vec3{0.0f, 3.33f, sz * 1.735f}, vec3{1.735f, 0.055f, 0.02f});

    m.st = S(0x565A5D, M_METAL, 0.58f, 0.0f, 0.8f);
    for (int li = 0; li < 3; ++li)
        for (int sz = -1; sz <= 1; sz += 2)
            bar(vec3{1.29f, girtY[li], sz * 0.24f}, vec3{1.88f, girtY[li], sz * 0.24f}, 0.045f, 0.045f);

    reset();
    float staveA[36];
    float staveR[36];
    int scols[8] = {0x6E5A45, 0x7B6850, 0x5E4D3B, 0x85735A, 0x66533E, 0x554533, 0x73614A, 0x8A7C66};
    for (int i = 0; i < 36; ++i) {
        float a = (float)i * TAU / 36.0f;
        float rr = 1.6425f + r.r(-0.005f, 0.005f);
        float hw = 0.1435f + r.r(-0.003f, 0.001f);
        float hh = 1.815f + r.r(0.0f, 0.004f);
        float yc = 5.200f + r.r(-0.002f, 0.001f);
        staveA[i] = a;
        staveR[i] = rr;
        m.st = S(scols[r.i(8)], M_WOOD, 0.85f + r.r(0.0f, 0.12f), 0.0f, 0.0f);
        at(radial(a) * rr + vec3{0.0f, yc, 0.0f}, yawQ(a));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{hw, hh, 0.0225f});
    }

    m.st = S(0x241B12, M_WOOD, 0.95f, 0.0f, 0.0f);
    for (int k = 0; k < 12; ++k) {
        int idx = r.i(36);
        float a = staveA[idx];
        float rr = staveR[idx] + 0.0225f + 0.0025f;
        float hl = r.r(0.30f, 0.75f);
        float yc = 4.2f + r.r(0.0f, 1.8f);
        if (yc + hl > 6.95f) yc = 6.95f - hl;
        float hw = r.r(0.008f, 0.016f);
        at(radial(a) * rr + vec3{0.0f, yc, 0.0f}, yawQ(a));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{hw, hl, 0.0025f});
    }

    int hoopCols[4] = {0x4C4842, 0x58524A, 0x625A4E, 0x534D45};
    for (int i = 0; i < 12; ++i) {
        float yh = 3.605f + 0.295f * (float)i;
        m.st = S(hoopCols[r.i(4)], M_METAL, 0.55f, 0.0f, 0.82f);
        reset();
        m.cyl(vec3{0.0f, yh - 0.028f, 0.0f}, vec3{0.0f, yh + 0.028f, 0.0f}, 1.686f, 1.686f, 20, true);
        float ta = 0.55f + (float)i * 1.047f + r.r(-0.15f, 0.15f);
        m.st = S(0x6B6156, M_METAL, 0.42f, 0.0f, 0.85f);
        at(radial(ta) * 1.708f + vec3{0.0f, yh, 0.0f}, yawQ(ta));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.062f, 0.075f, 0.032f});
        at(radial(ta) * 1.723f + vec3{0.0f, yh, 0.0f}, yawQ(ta));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.105f, 0.020f, 0.018f});
    }

    reset();
    m.st = S(0x4F4C47, M_METAL, 0.6f, 0.0f, 0.82f);
    m.cyl(vec3{0.0f, 3.382f, 0.0f}, vec3{0.0f, 3.452f, 0.0f}, 1.688f, 1.688f, 20, true);
    m.st = S(0x4C3F30, M_WOOD, 0.82f, 0.0f, 0.0f);
    m.cyl(vec3{0.0f, 6.975f, 0.0f}, vec3{0.0f, 7.025f, 0.0f}, 1.700f, 1.700f, 20, true);

    const float slope = 0.90f / 1.62f;
    const float phi = std::atan2(0.90f, 1.62f);
    const float sinPhi = std::sin(phi);
    const float cosPhi = std::cos(phi);
    auto roofPt = [&](float a, float rad, float off) {
        vec3 n = radial(a);
        float yy = 7.02f + (1.80f - rad) * slope;
        vec3 nrm = n * sinPhi + vec3{0.0f, cosPhi, 0.0f};
        return vec3{n.x * rad, yy, n.z * rad} + nrm * off;
    };

    int wcols[6] = {0x6E5D49, 0x7A6953, 0x64533F, 0x83725A, 0x584936, 0x746049};
    for (int i = 0; i < 18; ++i) {
        float a = (float)i * TAU / 18.0f + r.r(-0.008f, 0.008f);
        float hw = (0.99f * TAU / 18.0f) * 0.5f * r.r(0.95f, 0.985f);
        float hl = 0.926f + r.r(-0.02f, 0.015f);
        vec3 n = radial(a);
        vec3 base = n * 0.99f + vec3{0.0f, 7.47f, 0.0f};
        vec3 nrm = n * sinPhi + vec3{0.0f, cosPhi, 0.0f};
        vec3 c = base - nrm * (0.024f + r.r(0.0f, 0.002f));
        m.st = S(wcols[r.i(6)], M_WOOD, 0.86f + r.r(0.0f, 0.1f), 0.0f, 0.0f);
        m.X = X0 * mTrans(c) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, a)) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, phi - PI * 0.5f));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{hw, hl, 0.0225f});
    }

    reset();
    m.st = S(0x232220, M_RUBBER, 0.9f, 0.0f, 0.0f);
    for (int i = 0; i < 24; ++i) {
        float a0 = (float)i * TAU / 24.0f;
        float a1 = a0 + TAU / 24.0f;
        m.quad(roofPt(a0, 1.80f, 0.0f), roofPt(a1, 1.80f, 0.0f),
               roofPt(a1, 0.18f, 0.0f), roofPt(a0, 0.18f, 0.0f));
    }

    m.st = S(0x2C2B28, M_RUBBER, 0.85f, 0.0f, 0.0f);
    for (int i = 0; i < 6; ++i) {
        float a0 = r.r(0.0f, TAU);
        float a1 = a0 + r.r(0.12f, 0.22f);
        float rOut = r.r(1.10f, 1.70f);
        float rIn = rOut - r.r(0.25f, 0.45f);
        m.quad(roofPt(a0, rOut, 0.004f), roofPt(a1, rOut, 0.004f),
               roofPt(a1, rIn, 0.004f), roofPt(a0, rIn, 0.004f));
    }

    m.st = S(0x1B1A18, M_RUBBER, 0.85f, 0.0f, 0.0f);
    for (int i = 0; i < 24; ++i) {
        float a0 = (float)i * TAU / 24.0f;
        float a1 = a0 + TAU / 24.0f;
        vec3 t0 = roofPt(a0, 1.80f, 0.003f), t1 = roofPt(a1, 1.80f, 0.003f);
        vec3 n0 = radial(a0), n1 = radial(a1);
        vec3 b0{n0.x * 1.795f, 6.962f, n0.z * 1.795f};
        vec3 b1{n1.x * 1.795f, 6.962f, n1.z * 1.795f};
        m.quad(t0, b0, b1, t1);
    }

    m.st = S(0x4A3F32, M_WOOD, 0.88f, 0.0f, 0.0f);
    for (int i = 0; i < 24; ++i) {
        float a0 = (float)i * TAU / 24.0f;
        float a1 = a0 + TAU / 24.0f;
        vec3 n0 = radial(a0), n1 = radial(a1);
        vec3 i0{n0.x * 1.70f, 7.024f, n0.z * 1.70f};
        vec3 i1{n1.x * 1.70f, 7.024f, n1.z * 1.70f};
        vec3 o0{n0.x * 1.795f, 6.962f, n0.z * 1.795f};
        vec3 o1{n1.x * 1.795f, 6.962f, n1.z * 1.795f};
        m.quad(i0, i1, o1, o0);
    }

    reset();
    m.st = S(0x5A4934, M_WOOD, 0.85f, 0.0f, 0.0f);
    m.cyl(vec3{0.0f, 7.80f, 0.0f}, vec3{0.0f, 8.055f, 0.0f}, 0.37f, 0.37f, 12, true);
    m.st = S(0x1F1E1C, M_PLAIN, 0.8f, 0.0f, 0.1f);
    m.cyl(vec3{0.0f, 8.055f, 0.0f}, vec3{0.0f, 8.115f, 0.0f}, 0.43f, 0.41f, 12, true);

    m.st = S(0x504C46, M_METAL, 0.5f, 0.0f, 0.85f);
    m.box(vec3{-0.405f, 8.082f, 0.14f}, vec3{0.03f, 0.05f, 0.022f});
    m.box(vec3{-0.405f, 8.082f, -0.14f}, vec3{0.03f, 0.05f, 0.022f});
    m.box(vec3{0.06f, 8.145f, 0.0f}, vec3{0.018f, 0.018f, 0.13f});
    m.box(vec3{0.06f, 8.127f, 0.115f}, vec3{0.018f, 0.017f, 0.018f});
    m.box(vec3{0.06f, 8.127f, -0.115f}, vec3{0.018f, 0.017f, 0.018f});

    float va = 4.92f;
    float vx = std::sin(va) * 0.85f, vz = std::cos(va) * 0.85f;
    m.st = S(0x55595C, M_METAL, 0.5f, 0.0f, 0.8f);
    m.cyl(vec3{vx, 7.50f, vz}, vec3{vx, 8.135f, vz}, 0.055f, 0.055f, 8, true);
    m.cyl(vec3{vx, 8.135f, vz}, vec3{vx, 8.20f, vz}, 0.125f, 0.105f, 8, true);

    reset();
    m.st = S(0x5E6164, M_METAL, 0.55f, 0.0f, 0.82f);
    m.cyl(vec3{1.88f, 0.025f, -0.24f}, vec3{1.88f, 7.45f, -0.24f}, 0.028f, 0.028f, 6, true);
    m.cyl(vec3{1.88f, 0.025f, 0.24f}, vec3{1.88f, 7.45f, 0.24f}, 0.028f, 0.028f, 6, true);
    m.st = S(0x4C4F53, M_METAL, 0.6f, 0.0f, 0.75f);
    m.box(vec3{1.88f, 0.015f, -0.24f}, vec3{0.085f, 0.015f, 0.06f});
    m.box(vec3{1.88f, 0.015f, 0.24f}, vec3{0.085f, 0.015f, 0.06f});
    m.st = S(0x666A6C, M_METAL, 0.5f, 0.0f, 0.8f);
    for (int k = 0; k < 23; ++k) {
        float y = 0.35f + (float)k * (6.90f / 22.0f);
        m.cyl(vec3{1.88f, y, -0.24f}, vec3{1.88f, y, 0.24f}, 0.021f, 0.021f, 6, true);
    }

    m.st = S(0x55585B, M_METAL, 0.6f, 0.0f, 0.8f);
    for (int li = 0; li < 3; ++li)
        for (int sz = -1; sz <= 1; sz += 2)
            bar(vec3{1.64f, girtY[li], sz * 0.24f}, vec3{1.88f, girtY[li], sz * 0.24f}, 0.045f, 0.045f);
    float tankSup[3] = {4.195f, 5.670f, 6.555f};
    for (int li = 0; li < 3; ++li)
        for (int sz = -1; sz <= 1; sz += 2)
            bar(vec3{1.64f, tankSup[li], sz * 0.24f}, vec3{1.88f, tankSup[li], sz * 0.24f}, 0.055f, 0.045f);

    reset();
    m.st = S(0x5B5E61, M_METAL, 0.5f, 0.0f, 0.82f);
    float cgx = 1.88f + std::sqrt(0.36f * 0.36f - 0.24f * 0.24f);
    for (int i = 0; i < 6; ++i) {
        float y = 2.45f + 0.90f * (float)i;
        std::vector<vec3> pts;
        for (int k = 0; k < 10; ++k) {
            float tt = -2.443461f + (float)k * (4.886922f / 9.0f);
            pts.push_back(vec3{cgx + 0.36f * std::cos(tt), y, 0.36f * std::sin(tt)});
        }
        reset();
        m.tube(pts, 0.019f, 4);
    }
    m.st = S(0x636668, M_METAL, 0.5f, 0.0f, 0.8f);
    float strapAng[5] = {-1.5708f, -0.7854f, 0.0f, 0.7854f, 1.5708f};
    for (int k = 0; k < 5; ++k) {
        float x = cgx + 0.36f * std::cos(strapAng[k]);
        float z = 0.36f * std::sin(strapAng[k]);
        reset();
        m.box(vec3{x, 4.715f, z}, vec3{0.012f, 2.285f, 0.012f});
    }

    reset();
    m.st = S(0x8A8E90, M_METAL, 0.5f, 0.0f, 0.75f);
    m.cyl(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0f, 0.07f, 0.0f}, 0.29f, 0.29f, 10, true);
    m.cyl(vec3{0.0f, 0.05f, 0.0f}, vec3{0.0f, 0.42f, 0.0f}, 0.115f, 0.115f, 8, true);
    m.st = S(0x9EA3A5, M_METAL, 0.42f, 0.0f, 0.55f);
    m.cyl(vec3{0.0f, 0.40f, 0.0f}, vec3{0.0f, 3.385f, 0.0f}, 0.20f, 0.20f, 10, true);
    m.st = S(0x7A7E80, M_METAL, 0.5f, 0.0f, 0.8f);
    m.cyl(vec3{0.0f, 3.34f, 0.0f}, vec3{0.0f, 3.385f, 0.0f}, 0.26f, 0.26f, 10, true);
    m.st = S(0x6B6F72, M_METAL, 0.5f, 0.0f, 0.85f);
    for (int i = 0; i < 6; ++i) {
        float y = 0.62f + 0.50f * (float)i;
        m.cyl(vec3{0.0f, y - 0.02f, 0.0f}, vec3{0.0f, y + 0.02f, 0.0f}, 0.212f, 0.212f, 10, true);
    }
    m.st = S(0x868B8D, M_METAL, 0.45f, 0.0f, 0.5f);
    float seamA[3] = {0.6f, 2.6f, 4.6f};
    for (int i = 0; i < 3; ++i) {
        at(radial(seamA[i]) * 0.202f + vec3{0.0f, 1.90f, 0.0f}, yawQ(seamA[i]));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.008f, 1.42f, 0.006f});
    }

    reset();
    float ovx = -1.88f, ovz = 0.36f;
    m.st = S(0x6E706C, M_METAL, 0.55f, 0.0f, 0.78f);
    m.cyl(vec3{-1.56f, 6.84f, ovz}, vec3{ovx, 6.84f, ovz}, 0.075f, 0.075f, 8, true);
    m.ball(vec3{ovx, 6.84f, ovz}, vec3{0.095f, 0.095f, 0.095f}, 8, 4);
    m.cyl(vec3{ovx, 6.84f, ovz}, vec3{ovx, 2.55f, ovz}, 0.075f, 0.075f, 8, true);
    m.cyl(vec3{ovx, 2.52f, ovz}, vec3{ovx, 2.56f, ovz}, 0.086f, 0.086f, 8, true);

    m.st = S(0x4F5357, M_METAL, 0.6f, 0.0f, 0.8f);
    m.box(vec3{-1.638f, 6.84f, ovz}, vec3{0.024f, 0.105f, 0.105f});
    bar(vec3{ovx, 5.080f, ovz}, vec3{-1.64f, 5.080f, ovz}, 0.045f, 0.045f);
    bar(vec3{ovx, 6.555f, ovz}, vec3{-1.64f, 6.555f, ovz}, 0.045f, 0.045f);

    reset();
    m.st = S(0x1C2420, M_PLAIN, 0.18f, 0.0f, 0.0f);
    int wIdx[6] = {26, 27, 28, 29, 30, 28};
    for (int k = 0; k < 6; ++k) {
        int idx = wIdx[k];
        float a = staveA[idx];
        float rr = staveR[idx] + 0.0225f + 0.002f;
        float hl = r.r(0.25f, 0.65f);
        float yc = 6.0f + r.r(0.0f, 0.75f);
        if (yc + hl > 6.95f) yc = 6.95f - hl;
        float hw = r.r(0.022f, 0.055f);
        at(radial(a) * rr + vec3{0.0f, yc, 0.0f}, yawQ(a));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{hw, hl, 0.003f});
    }
    float sa0 = 4.78f, sa1 = 4.90f, sb0 = 4.92f, sb1 = 5.04f;
    m.quad(roofPt(sa0, 1.78f, 0.005f), roofPt(sa1, 1.78f, 0.005f),
           roofPt(sa1, 1.35f, 0.005f), roofPt(sa0, 1.35f, 0.005f));
    m.quad(roofPt(sb0, 1.70f, 0.005f), roofPt(sb1, 1.70f, 0.005f),
           roofPt(sb1, 1.25f, 0.005f), roofPt(sb0, 1.25f, 0.005f));
    at(vec3{-1.585f, 3.386f, 0.36f}, yawQ(0.25f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.13f, 0.0035f, 0.075f});

    m.st = S(0x5E3B27, M_METAL, 0.8f, 0.0f, 0.25f);
    reset();
    m.box(vec3{-1.955f, 5.90f, ovz}, vec3{0.006f, 0.13f, 0.035f});
    m.box(vec3{ovx, 4.30f, ovz + 0.079f}, vec3{0.04f, 0.09f, 0.006f});

    m.X = X0;
}
// Drafted by Gemini 4 Helium High and DeepSeek.
static void dsTreeStumpG(MB &m, unsigned seed) {
  if (NightMesh::append<grid_placed_dsTreeStumpG>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);

    const float h0 = 0.420f + r.r(-0.008f, 0.008f);
    const float cutAng = r.r(0.0f, TAU);
    const float cutSlope = r.r(0.115f, 0.155f);
    const float sx = std::cos(cutAng) * std::tan(cutSlope);
    const float sz = std::sin(cutAng) * std::tan(cutSlope);
    const vec3 nCut = norm(vec3{-sx, 1.0f, -sz});
    auto cutY = [&](float x, float z) -> float {
        return h0 + x * sx + z * sz;
    };

    const int numRoots = 4 + r.i(3);
    struct RootDef {
        float ang, str, wid, reach, bend, radX, radY, sink;
    };
    std::vector<RootDef> roots(numRoots);
    const float rootBaseAng = r.r(0.0f, TAU);
    for (int k = 0; k < numRoots; ++k) {
        RootDef rd;
        rd.ang = rootBaseAng + k * (TAU / float(numRoots)) + r.r(-0.22f, 0.22f);
        rd.str = r.r(0.072f, 0.112f);
        rd.wid = r.r(1.9f, 2.9f);
        rd.reach = r.r(0.47f, 0.65f);
        rd.bend = r.r(-0.22f, 0.22f);
        rd.radX = r.r(0.060f, 0.072f);
        rd.radY = r.r(0.064f, 0.080f);
        rd.sink = r.r(0.011f, 0.020f);
        roots[k] = rd;
    }

    const float ovalPh = r.r(0.0f, TAU);
    const float ovalAmp = r.r(0.014f, 0.025f);
    const float triPh = r.r(0.0f, TAU);
    const float triAmp = r.r(0.006f, 0.012f);
    const float twist = r.r(-0.24f, 0.24f);
    const float rMean = r.r(0.208f, 0.220f);
    const float swPh = r.r(0.0f, TAU);

    // 26 to 32 long, gently winding vertical bark grooves of irregular width & depth (6-12 mm)
    const int nGrooves = 26 + r.i(7);
    const float gStep = TAU / float(nGrooves);
    struct GrooveDef {
        float ang, halfW, depth, amp, freq, ph;
    };
    std::vector<GrooveDef> grooves(nGrooves);
    for (int g = 0; g < nGrooves; ++g) {
        GrooveDef gd;
        gd.ang = g * gStep + r.r(-gStep * 0.26f, gStep * 0.26f);
        gd.halfW = gStep * r.r(0.28f, 0.44f);
        gd.depth = r.r(0.006f, 0.012f);
        gd.amp = r.r(0.022f, 0.055f);
        gd.freq = r.r(3.2f, 6.2f);
        gd.ph = r.r(0.0f, TAU);
        grooves[g] = gd;
    }

    auto wrapDiff = [](float a, float b) -> float {
        float d = a - b;
        while (d > PI) d -= TAU;
        while (d < -PI) d += TAU;
        return d;
    };

    auto stumpBaseR = [&](float ang) -> float {
        return rMean + ovalAmp * std::cos(2.0f * ang - ovalPh)
                     + triAmp * std::sin(3.0f * ang + triPh);
    };

    auto stumpR = [&](float ang, float v) -> float {
        float vc = clampf(v, 0.0f, 1.0f);
        float aTw = ang + twist * (1.0f - vc) * 0.22f;
        float genFlare = 0.055f * std::pow(1.0f - vc, 2.0f);
        float lobe = 0.0f;
        float lobeEnv = std::pow(1.0f - vc, 2.2f);
        for (int k = 0; k < numRoots; ++k) {
            float c = std::max(0.0f, std::cos(aTw - roots[k].ang));
            lobe += roots[k].str * std::pow(c, roots[k].wid);
        }
        return stumpBaseR(aTw) + genFlare + lobe * lobeEnv;
    };

    auto barkDisp = [&](float ang, float v) -> float {
        float vc = clampf(v, 0.0f, 1.0f);
        float gShift = twist * (1.0f - vc) * 0.22f;
        float maxCarve = 0.0f;
        for (int g = 0; g < nGrooves; ++g) {
            const GrooveDef &gd = grooves[g];
            float ga = gd.ang + gd.amp * std::sin(vc * gd.freq + gd.ph) - gShift;
            float da = std::abs(wrapDiff(ang, ga));
            if (da < gd.halfW) {
                float u = da / gd.halfW;
                float carve = gd.depth * 0.5f * (1.0f + std::cos(u * PI));
                if (carve > maxCarve) maxCarve = carve;
            }
        }
        float swell = 0.0022f * std::sin(vc * 7.5f + ang * 3.0f + swPh);
        return 0.0125f + swell - maxCarve;
    };

    const float yBuried = -0.050f;
    auto barkPt = [&](float ang, float v, float extra) -> vec3 {
        float rad = stumpR(ang, v) + barkDisp(ang, v) + extra;
        float x = std::cos(ang) * rad;
        float z = std::sin(ang) * rad;
        return vec3{x, lerp(yBuried, cutY(x, z), v), z};
    };

    // 1. Continuous bark mesh in ONE uniform color 0x3d3026, relief purely via vertices
    const int nAng = 96;
    const int nV = 8;
    const unsigned barkHex = 0x3D3026;
    m.st = S(barkHex, M_WOOD, 0.96f);
    std::vector<vec3> bGrid(size_t(nAng + 1) * (nV + 1));
    for (int i = 0; i <= nAng; ++i) {
        float a = i * (TAU / float(nAng));
        for (int j = 0; j <= nV; ++j) {
            float v = float(j) / float(nV);
            bGrid[size_t(i) * (nV + 1) + size_t(j)] = barkPt(a, v, 0.0f);
        }
    }
    for (int i = 0; i < nAng; ++i) {
        for (int j = 0; j < nV; ++j) {
            size_t i00 = size_t(i) * (nV + 1) + size_t(j);
            size_t i10 = size_t(i + 1) * (nV + 1) + size_t(j);
            size_t i11 = size_t(i + 1) * (nV + 1) + size_t(j + 1);
            size_t i01 = size_t(i) * (nV + 1) + size_t(j + 1);
            m.quad(bGrid[i10], bGrid[i00], bGrid[i01], bGrid[i11]);
        }
    }

    // 2. Slanted cut face with concentric annual rings, watertight to bark top rim
    const int nAngCut = 48;
    const float pithAng = r.r(0.0f, TAU);
    const float pithOff = r.r(0.012f, 0.025f);
    const float px = std::cos(pithAng) * pithOff;
    const float pz = std::sin(pithAng) * pithOff;
    const float wobPh = r.r(0.0f, TAU);

    auto cutRingPt = [&](float ang, float t, float yLift) -> vec3 {
        float rOuter = stumpR(ang, 1.0f);
        float w = 1.0f + (0.04f * std::sin(ang * 3.0f + wobPh)
                        + 0.025f * std::sin(ang * 6.0f - wobPh)) * t * (1.0f - t);
        float tf = (t >= 0.984f) ? t : clampf(t * w, 0.0f, 0.985f);
        float x = lerp(px, std::cos(ang) * rOuter, tf);
        float z = lerp(pz, std::sin(ang) * rOuter, tf);
        return vec3{x, cutY(x, z) + yLift, z};
    };

    const float rStops[12] = {
        0.045f, 0.145f, 0.205f, 0.340f, 0.400f, 0.535f,
        0.595f, 0.725f, 0.785f, 0.900f, 0.955f, 0.985f
    };
    const unsigned ringHex[11] = {
        0xB68A59, 0x825A34, 0xBC9261, 0x7F5732, 0xC19A69, 0x8E663E,
        0xCCA776, 0xA0784B, 0xD6B889, 0xA88255, 0x6E4C2E
    };
    const float ringRough[11] = {
        0.84f, 0.87f, 0.83f, 0.88f, 0.82f, 0.86f,
        0.80f, 0.85f, 0.79f, 0.84f, 0.90f
    };

    for (int b = 0; b < 11; ++b) {
        m.st = S(ringHex[b], M_WOOD, ringRough[b]);
        for (int i = 0; i < nAngCut; ++i) {
            float a0 = i * (TAU / float(nAngCut));
            float a1 = (i + 1) * (TAU / float(nAngCut));
            m.quad(cutRingPt(a0, rStops[b], 0.0f), cutRingPt(a1, rStops[b], 0.0f),
                   cutRingPt(a1, rStops[b + 1], 0.0f), cutRingPt(a0, rStops[b + 1], 0.0f));
        }
    }
    m.st = S(barkHex, M_WOOD, 0.96f);
    for (int i = 0; i < nAngCut; ++i) {
        float a0 = i * (TAU / float(nAngCut));
        float a1 = (i + 1) * (TAU / float(nAngCut));
        vec3 i0 = cutRingPt(a0, 0.985f, 0.0f);
        vec3 i1 = cutRingPt(a1, 0.985f, 0.0f);
        vec3 o0 = bGrid[size_t(2 * i) * (nV + 1) + size_t(nV)];
        vec3 om = bGrid[size_t(2 * i + 1) * (nV + 1) + size_t(nV)];
        vec3 o1 = bGrid[size_t(2 * i + 2) * (nV + 1) + size_t(nV)];
        m.quad(i0, i1, om, o0);
        m.quad(i1, o1, om, i1);
    }

    m.st = S(0x553A23, M_WOOD, 0.91f);
    vec3 pBot{px, cutY(px, pz) - 0.008f, pz};
    m.cyl(pBot, pBot + nCut * 0.0092f, 0.011f, 0.010f, 10, true);

    // 3. Radial drying cracks on the cut face
    m.st = S(0x241A13, M_WOOD, 0.96f);
    float crackAng = r.r(0.0f, TAU);
    for (int ck = 0; ck < 3; ++ck) {
        float ca = crackAng + ck * (TAU / 3.0f) + r.r(-0.35f, 0.35f);
        vec3 dDir{std::cos(ca), 0.0f, std::sin(ca)};
        vec3 dSide = norm(cross(nCut, dDir));
        float t0 = (ck == 0) ? 0.04f : r.r(0.14f, 0.32f);
        float t1 = r.r(0.84f, 0.980f);
        float wMax = r.r(0.0032f, 0.0054f);
        for (int seg = 0; seg < 2; ++seg) {
            float ta = lerp(t0, t1, float(seg) * 0.5f);
            float tb = lerp(t0, t1, float(seg + 1) * 0.5f);
            float wa = (seg == 0) ? 0.0007f : wMax;
            float wb = (seg == 0) ? wMax : wMax * 0.35f;
            vec3 pa = cutRingPt(ca, ta, 0.0011f);
            vec3 pb = cutRingPt(ca, tb, 0.0011f);
            m.quad(pa - dSide * wa, pb - dSide * wb, pb + dSide * wb, pa + dSide * wa);
        }
    }

    // 4. Thicker roots (>= 6 cm collar radius) blending softly into trunk, tips below y = 0
    m.st = S(barkHex, M_WOOD, 0.96f);
    auto buildRootMesh = [&](const std::vector<vec3> &pts, const std::vector<float> &rxs,
                             const std::vector<float> &rys, int cSeg) {
        int lSeg = int(pts.size()) - 1;
        std::vector<std::vector<vec3>> rings(lSeg + 1, std::vector<vec3>(cSeg));
        for (int s = 0; s <= lSeg; ++s) {
            vec3 tDir = (s == 0) ? (pts[1] - pts[0])
                      : (s == lSeg) ? (pts[lSeg] - pts[lSeg - 1])
                                    : (pts[s + 1] - pts[s - 1]);
            tDir = norm(tDir);
            vec3 upRef = (std::abs(tDir.y) > 0.92f) ? vec3{1.0f, 0.0f, 0.0f} : vec3{0.0f, 1.0f, 0.0f};
            vec3 uVec = norm(upRef - tDir * dot(upRef, tDir));
            vec3 rVec = norm(cross(tDir, uVec));
            float tw = float(s) * 0.25f;
            for (int k = 0; k < cSeg; ++k) {
                float phi = k * (TAU / float(cSeg));
                float ridge = 1.0f + 0.09f * std::cos(3.0f * (phi + tw));
                rings[s][k] = pts[s] + rVec * (std::cos(phi) * rxs[s] * ridge)
                                     + uVec * (std::sin(phi) * rys[s] * ridge);
            }
        }
        for (int s = 0; s < lSeg; ++s) {
            for (int k = 0; k < cSeg; ++k) {
                int kn = (k + 1) % cSeg;
                m.quad(rings[s][k], rings[s + 1][k], rings[s + 1][kn], rings[s][kn]);
            }
        }
        vec3 tip = pts[lSeg];
        for (int k = 0; k < cSeg; ++k) {
            int kn = (k + 1) % cSeg;
            m.quad(tip, rings[lSeg][kn], rings[lSeg][k], tip);
        }
    };

    for (int k = 0; k < numRoots; ++k) {
        const RootDef &rd = roots[k];
        const int lSeg = 7;
        std::vector<vec3> pts(lSeg + 1);
        std::vector<float> rxs(lSeg + 1), rys(lSeg + 1);
        float yStart = r.r(0.125f, 0.165f);
        float archH = r.r(0.010f, 0.022f);
        for (int s = 0; s <= lSeg; ++s) {
            float t = float(s) / float(lSeg);
            float rad = lerp(0.115f, rd.reach, t);
            float a = rd.ang + rd.bend * std::sin(t * PI * 1.15f);
            float yFlat = lerp(yStart, -rd.sink, std::pow(t, 0.56f))
                        + archH * std::sin(t * PI) * (1.0f - t);
            pts[s] = vec3{std::cos(a) * rad, yFlat, std::sin(a) * rad};
            rxs[s] = rd.radX * lerp(1.12f, 0.22f, std::pow(t, 0.85f));
            rys[s] = rd.radY * lerp(1.22f, 0.12f, std::pow(t, 0.68f));
        }
        buildRootMesh(pts, rxs, rys, 10);

        if (k == 0 || k == (numRoots / 2)) {
            float side = r.chance(0.5f) ? 1.0f : -1.0f;
            vec3 pBase = pts[3];
            float fAng = rd.ang + side * r.r(0.45f, 0.72f);
            float fLen = r.r(0.19f, 0.28f);
            std::vector<vec3> fPts(5);
            std::vector<float> fRx(5), fRy(5);
            for (int s = 0; s <= 4; ++s) {
                float t = float(s) / 4.0f;
                fPts[s] = vec3{
                    pBase.x + std::cos(fAng) * fLen * t,
                    lerp(pBase.y - 0.002f, -0.012f, std::pow(t, 0.72f)),
                    pBase.z + std::sin(fAng) * fLen * t
                };
                fRx[s] = rd.radX * lerp(0.52f, 0.15f, t);
                fRy[s] = rd.radY * lerp(0.40f, 0.09f, t);
            }
            buildRootMesh(fPts, fRx, fRy, 6);
        }
    }

    // 5. Two layered bracket fungi on the shaded north side
    const float northAng = -PI * 0.5f;
    auto addBracketFungus = [&](float ang, float yWant, float proj, float halfSpan, float thick) {
        float x0 = std::cos(ang) * stumpR(ang, 0.5f);
        float z0 = std::sin(ang) * stumpR(ang, 0.5f);
        float yMax = cutY(x0, z0) - thick - 0.042f;
        float yc = clampf(yWant, 0.16f, yMax);
        float vApprox = clampf((yc - yBuried) / (cutY(x0, z0) - yBuried), 0.1f, 0.9f);
        float rSurf = stumpR(ang, vApprox) - 0.008f;

        vec3 nOut = norm(vec3{std::cos(ang), 0.0f, std::sin(ang)});
        vec3 tanVec = norm(cross(nOut, vec3{0.0f, 1.0f, 0.0f}));
        vec3 anchor = nOut * rSurf + vec3{0.0f, yc, 0.0f};

        const int uSeg = 12;
        const float prS[8] = {0.0f, 0.36f, 0.70f, 0.92f, 1.00f, 0.90f, 0.48f, 0.0f};
        const float prY[8] = {0.42f, 0.52f, 0.36f, 0.22f, -0.02f, -0.34f, -0.44f, -0.62f};
        const unsigned fHex[7] = {0x54321D, 0x8A4E29, 0xB87F46, 0xD8C191, 0xD8C191, 0xC8B99B, 0xB6A687};
        const float fRough[7] = {0.84f, 0.80f, 0.77f, 0.74f, 0.76f, 0.88f, 0.90f};

        std::vector<vec3> grid(size_t(uSeg + 1) * 8);
        for (int j = 0; j <= uSeg; ++j) {
            float u = lerp(-1.0f, 1.0f, float(j) / float(uSeg));
            float fanPhi = u * 1.42f;
            float env = std::pow(std::max(0.0f, std::cos(u * PI * 0.5f)), 0.55f);
            float locProj = proj * env * (1.0f + 0.08f * std::sin(u * 9.0f));
            float locThk = thick * lerp(0.50f, 1.0f, env);
            vec3 dir = norm(nOut * std::cos(fanPhi) + tanVec * std::sin(fanPhi));
            for (int k = 0; k < 8; ++k) {
                float d = locProj * prS[k] + (k == 0 || k == 7 ? -0.014f : 0.0f);
                float hy = locThk * prY[k] + 0.004f * std::sin(u * 7.0f) * prS[k];
                grid[size_t(j) * 8 + k] = anchor + dir * (d + 0.008f) + tanVec * (u * halfSpan * 0.12f)
                                        + vec3{0.0f, hy, 0.0f};
            }
        }
        for (int k = 0; k < 7; ++k) {
            m.st = S(fHex[k], M_WOOD, fRough[k]);
            for (int j = 0; j < uSeg; ++j) {
                m.quad(grid[size_t(j) * 8 + k], grid[size_t(j + 1) * 8 + k],
                       grid[size_t(j + 1) * 8 + k + 1], grid[size_t(j) * 8 + k + 1]);
            }
        }
    };
    addBracketFungus(northAng - 0.62f + r.r(-0.08f, 0.08f), r.r(0.195f, 0.230f),
                     r.r(0.088f, 0.108f), r.r(0.055f, 0.070f), r.r(0.026f, 0.034f));
    addBracketFungus(northAng + 0.56f + r.r(-0.08f, 0.08f), r.r(0.285f, 0.315f),
                     r.r(0.068f, 0.084f), r.r(0.042f, 0.054f), r.r(0.021f, 0.028f));

    // 6. Flat irregular moss cushions (doubled size, <= 8 mm thick, dead matte 0x4a5230)
    m.st = S(0x4A5230, M_PLAIN, 1.0f);
    auto addBarkMoss = [&](float angC, float vC, float widthM, float heightM, float peakT) {
        const int nP = 12;
        float ph1 = r.r(0.0f, TAU), ph2 = r.r(0.0f, TAU);
        float rRef = stumpR(angC, vC);
        float halfA = (widthM * 0.5f) / rRef;
        float halfV = (heightM * 0.5f) / (h0 - yBuried);
        vec3 cPt = barkPt(angC, vC, peakT);
        vec3 ring[2][12];
        for (int ri = 0; ri < 2; ++ri) {
            float rho = (ri == 0) ? 0.56f : 1.0f;
            float lift = (ri == 0) ? (peakT * 0.72f) : -0.0020f;
            for (int k = 0; k < nP; ++k) {
                float phi = k * (TAU / float(nP));
                float edge = 1.0f + 0.22f * std::sin(3.0f * phi + ph1)
                                  + 0.14f * std::cos(5.0f * phi - ph2);
                float a = angC + std::cos(phi) * rho * edge * halfA;
                float v = clampf(vC + std::sin(phi) * rho * edge * halfV, 0.03f, 0.97f);
                ring[ri][k] = barkPt(a, v, lift);
            }
        }
        for (int k = 0; k < nP; ++k) {
            int kn = (k + 1) % nP;
            m.quad(cPt, cPt, ring[0][kn], ring[0][k]);
            m.quad(ring[0][k], ring[0][kn], ring[1][kn], ring[1][k]);
        }
    };

    // North-side bark moss cushions (5 larger flat patches)
    for (int k = 0; k < 5; ++k) {
        float ma = northAng + r.r(-0.75f, 0.75f);
        float mv = (k < 2) ? r.r(0.22f, 0.40f) : (k < 4 ? r.r(0.48f, 0.68f) : r.r(0.70f, 0.80f));
        addBarkMoss(ma, mv, r.r(0.096f, 0.192f), r.r(0.088f, 0.180f), r.r(0.0048f, 0.0076f));
    }

    // Root-angle moss cushions (doubled size, tucked cleanly into root crotches)
    for (int k = 0; k < numRoots; ++k) {
        float dAng = roots[(k + 1) % numRoots].ang - roots[k].ang;
        while (dAng < 0.0f) dAng += TAU;
        while (dAng >= TAU) dAng -= TAU;
        float midAng = roots[k].ang + dAng * 0.5f + r.r(-0.07f, 0.07f);
        float rC = stumpR(midAng, 0.06f) + r.r(0.025f, 0.050f);
        float cx = std::cos(midAng) * rC;
        float cz = std::sin(midAng) * rC;
        float rx = r.r(0.048f, 0.092f);
        float rz = rx * r.r(0.80f, 1.25f);
        float peakT = r.r(0.0048f, 0.0075f);
        float ph1 = r.r(0.0f, TAU), ph2 = r.r(0.0f, TAU);
        auto gPt = [&](float gx, float gz, float lift) -> vec3 {
            float ga = std::atan2(gz, gx);
            float gr = std::sqrt(gx * gx + gz * gz);
            float rBark = stumpR(ga, 0.04f) + 0.006f;
            float climb = clampf((rBark + 0.022f - gr) * 0.55f, 0.0f, 0.026f);
            return vec3{gx, lift + climb, gz};
        };
        const int nP = 10;
        vec3 cPt = gPt(cx, cz, peakT);
        vec3 ring[2][10];
        for (int ri = 0; ri < 2; ++ri) {
            float rho = (ri == 0) ? 0.58f : 1.0f;
            float lift = (ri == 0) ? (peakT * 0.68f) : -0.0020f;
            for (int j = 0; j < nP; ++j) {
                float phi = j * (TAU / float(nP));
                float edge = 1.0f + 0.22f * std::sin(3.0f * phi + ph1)
                                  + 0.14f * std::cos(5.0f * phi - ph2);
                ring[ri][j] = gPt(cx + std::cos(phi) * rx * rho * edge,
                                  cz + std::sin(phi) * rz * rho * edge, lift);
            }
        }
        for (int j = 0; j < nP; ++j) {
            int jn = (j + 1) % nP;
            m.quad(cPt, cPt, ring[0][jn], ring[0][j]);
            m.quad(ring[0][j], ring[0][jn], ring[1][jn], ring[1][j]);
        }
    }

    // 7. Small bark chips grounded near the root collar
    m.st = S(barkHex, M_WOOD, 0.97f);
    for (int k = 0; k < 6; ++k) {
        float a = r.r(0.0f, TAU);
        float d = stumpR(a, 0.0f) + r.r(0.04f, 0.16f);
        vec3 c{std::cos(a) * d, -0.003f, std::sin(a) * d};
        float fa = r.r(0.0f, TAU);
        vec3 fd{std::cos(fa), 0.0f, std::sin(fa)};
        vec3 fs{-fd.z, 0.0f, fd.x};
        float fl = r.r(0.018f, 0.034f), fw = r.r(0.008f, 0.016f), fh = r.r(0.006f, 0.012f);
        vec3 b0 = c - fd * fl - fs * fw;
        vec3 b1 = c + fd * fl - fs * (fw * 0.8f);
        vec3 b2 = c + fd * (fl * 0.85f) + fs * fw;
        vec3 b3 = c - fd * (fl * 0.9f) + fs * (fw * 0.7f);
        vec3 t0 = b0 + vec3{0.0f, fh, 0.0f};
        vec3 t1 = b1 + vec3{0.0f, fh * 0.85f, 0.0f};
        vec3 t2 = b2 + vec3{0.0f, fh * 0.92f, 0.0f};
        vec3 t3 = b3 + vec3{0.0f, fh * 1.05f, 0.0f};
        m.quad(t0, t1, t2, t3);
        m.quad(b0, b1, t1, t0);
        m.quad(b1, b2, t2, t1);
        m.quad(b2, b3, t3, t2);
        m.quad(b3, b0, t0, t3);
    }

    m.X = X0;
}
static void dsParkBenchOld(MB &m, unsigned seed) {
  if (NightMesh::append<grid_placed_dsParkBenchOld>(m, uint32_t(seed))) return;
  const mat4 X0 = m.X;
  Rng r(seed);

  struct SlatDef {
    vec3 c;
    vec3 n;
    float w;
    float t;
    bool seat;
  };
  struct SlatBasis {
    vec3 u;
    vec3 v;
  };

  auto hexMix = [](unsigned c0, unsigned c1, float t) -> unsigned {
    t = clampf(t, 0.0f, 1.0f);
    int r0 = (c0 >> 16) & 255, g0 = (c0 >> 8) & 255, b0 = c0 & 255;
    int r1 = (c1 >> 16) & 255, g1 = (c1 >> 8) & 255, b1 = c1 & 255;
    int rr = static_cast<int>(r0 + (r1 - r0) * t);
    int gg = static_cast<int>(g0 + (g1 - g0) * t);
    int bb = static_cast<int>(b0 + (b1 - b0) * t);
    return (static_cast<unsigned>(rr) << 16) | (static_cast<unsigned>(gg) << 8) | static_cast<unsigned>(bb);
  };

  auto quad2 = [&](const vec3 &a, const vec3 &b, const vec3 &c, const vec3 &d) {
    m.quad(a, b, c, d);
    m.quad(d, c, b, a);
  };

  auto slatBasis = [](const SlatDef &sd) -> SlatBasis {
    vec3 u = norm(sd.n);
    vec3 v = norm(cross(vec3{1.0f, 0.0f, 0.0f}, u));
    return {u, v};
  };

  auto slatTopU = [](const SlatDef &sd, float vf) -> float {
    float ht = sd.t * 0.5f;
    float cr = 0.0029f;
    float av = std::abs(vf);
    if (av <= 0.42f) return ht + cr;
    float s = clampf((av - 0.42f) / (0.94f - 0.42f), 0.0f, 1.0f);
    return ht + cr - (cr + 0.0027f) * s;
  };

  auto slatSag = [](int idx, float x, float &dy, float &twist) {
    dy = 0.0f;
    twist = 0.0f;
    if (idx != 2) return;
    if (x <= 0.165f) {
      if (x > -0.68f) {
        float t = clampf((x + 0.68f) / 0.845f, 0.0f, 1.0f);
        dy = -0.028f * t * t;
        twist = -0.09f * t * t;
      }
    } else {
      if (x < 0.68f) {
        float t = clampf((0.68f - x) / 0.475f, 0.0f, 1.0f);
        dy = -0.044f * t * t;
        twist = 0.11f * t * t;
      }
    }
  };

  auto slatPoint = [&](const SlatDef *slats, int idx, float x, float uOff, float vf) -> vec3 {
    const SlatDef &sd = slats[idx];
    SlatBasis sb = slatBasis(sd);
    float dy = 0.0f, tw = 0.0f;
    slatSag(idx, x, dy, tw);
    float ct = std::cos(tw), st = std::sin(tw);
    vec3 u = sb.u * ct + sb.v * st;
    vec3 v = sb.v * ct - sb.u * st;
    float warp = 0.0012f * std::sin(x * 3.1f + idx * 1.7f);
    return vec3{x, sd.c.y + dy, sd.c.z} + u * (uOff + warp) + v * (sd.w * 0.5f * vf);
  };

  const float frameX = 0.68f;
  const float railR = 0.0125f;

  // 5 seat slats (front waterfall -> rear pocket) + 4 backrest slats (bottom -> top crest)
  const SlatDef slats[9] = {
    {vec3{0.0f, 0.398f, 0.254f}, norm(vec3{0.0f, 0.87f, 0.49f}), 0.062f, 0.024f, true},
    {vec3{0.0f, 0.422f, 0.180f}, norm(vec3{0.0f, 0.985f, 0.17f}), 0.064f, 0.024f, true},
    {vec3{0.0f, 0.425f, 0.102f}, norm(vec3{0.0f, 1.00f, -0.04f}), 0.064f, 0.024f, true},
    {vec3{0.0f, 0.415f, 0.024f}, norm(vec3{0.0f, 0.988f, -0.155f}), 0.064f, 0.024f, true},
    {vec3{0.0f, 0.400f, -0.052f}, norm(vec3{0.0f, 0.975f, -0.22f}), 0.064f, 0.024f, true},
    {vec3{0.0f, 0.515f, -0.148f}, norm(vec3{0.0f, 0.34f, 0.94f}), 0.070f, 0.023f, false},
    {vec3{0.0f, 0.610f, -0.181f}, norm(vec3{0.0f, 0.32f, 0.95f}), 0.070f, 0.023f, false},
    {vec3{0.0f, 0.706f, -0.212f}, norm(vec3{0.0f, 0.27f, 0.96f}), 0.070f, 0.023f, false},
    {vec3{0.0f, 0.798f, -0.236f}, norm(vec3{0.0f, 0.20f, 0.98f}), 0.080f, 0.024f, false}
  };

  const Finish ironMain = S(0x242A27, M_METAL, 0.56f, 0.0f, 0.74f);
  const Finish ironTrim = S(0x363D38, M_METAL, 0.50f, 0.0f, 0.78f);
  const Finish ironRust = S(0x5B3624, M_METAL, 0.86f, 0.0f, 0.24f);
  const Finish ironBolt = S(0x4A3A2E, M_METAL, 0.66f, 0.0f, 0.62f);
  const Finish woodBare = S(0x7A664E, M_WOOD, 0.88f, 0.0f, 0.0f);
  const Finish woodDark = S(0x5C4B39, M_WOOD, 0.91f, 0.0f, 0.0f);
  const Finish woodRaw = S(0x947956, M_WOOD, 0.90f, 0.0f, 0.0f);

  const Finish leafPal[4] = {
    S(0xA47B33, M_PLAIN, 0.80f, 0.0f, 0.0f),
    S(0x884827, M_PLAIN, 0.84f, 0.0f, 0.0f),
    S(0x5E4029, M_PLAIN, 0.88f, 0.0f, 0.0f),
    S(0x6C6233, M_PLAIN, 0.82f, 0.0f, 0.0f)
  };

  auto addSlatRing = [&](int idx, float x, float jagAmp, bool isBreak, vec3 out[8]) {
    const SlatDef &sd = slats[idx];
    float ht = sd.t * 0.5f;
    float b = 0.0045f;
    float hw = sd.w * 0.5f;
    float uP[8] = {ht + 0.0029f, ht - 0.0027f, b - ht, 0.0f - ht, 0.0f - ht, b - ht, ht - 0.0027f, ht + 0.0029f};
    float vP[8] = {0.42f, 0.94f, 1.0f, (hw - b) / hw, (b - hw) / hw, -1.0f, -0.94f, -0.42f};
    for (int k = 0; k < 8; ++k) {
      float dx = isBreak ? jagAmp * std::sin(k * 2.3f + (x > 0.18f ? 1.4f : 0.2f)) : 0.0f;
      out[k] = slatPoint(slats, idx, x + dx, uP[k], vP[k]);
    }
  };

  auto addSlatSpan = [&](int idx, float x0, float x1, int segs, bool cap0, bool cap1, bool brk0, bool brk1, const Finish &bodyF) {
    std::vector<vec3> rings;
    rings.resize((segs + 1) * 8);
    for (int s = 0; s <= segs; ++s) {
      float t = static_cast<float>(s) / static_cast<float>(segs);
      float x = x0 + (x1 - x0) * t;
      bool brk = (s == 0 && brk0) || (s == segs && brk1);
      addSlatRing(idx, x, 0.014f, brk, &rings[s * 8]);
    }
    m.st = bodyF;
    for (int s = 0; s < segs; ++s) {
      const vec3 *a = &rings[s * 8];
      const vec3 *b = &rings[(s + 1) * 8];
      for (int k = 0; k < 8; ++k) {
        int kn = (k + 1) & 7;
        m.quad(a[k], a[kn], b[kn], b[k]);
      }
    }
    if (cap0) {
      m.st = brk0 ? woodRaw : bodyF;
      const vec3 *p = &rings[0];
      m.quad(p[0], p[7], p[6], p[1]);
      m.quad(p[1], p[6], p[5], p[2]);
      m.quad(p[2], p[5], p[4], p[3]);
    }
    if (cap1) {
      m.st = brk1 ? woodRaw : bodyF;
      const vec3 *p = &rings[segs * 8];
      m.quad(p[0], p[1], p[6], p[7]);
      m.quad(p[1], p[2], p[5], p[6]);
      m.quad(p[2], p[3], p[4], p[5]);
    }
  };

  auto addSplinters = [&](int idx, float xEdge, float dirX) {
    m.st = woodRaw;
    const SlatDef &sd = slats[idx];
    for (int i = 0; i < 4; ++i) {
      float vf = -0.68f + i * 0.45f + r.r(-0.08f, 0.08f);
      float u0 = r.r(-sd.t * 0.30f, sd.t * 0.30f);
      float len = r.r(0.018f, 0.036f);
      vec3 a = slatPoint(slats, idx, xEdge - dirX * 0.004f, u0, vf);
      vec3 b = slatPoint(slats, idx, xEdge + dirX * len, u0 + r.r(-0.005f, 0.005f), vf + r.r(-0.10f, 0.10f));
      m.cyl(a, b, r.r(0.0038f, 0.0055f), 0.0009f, 4, true);
    }
  };

  auto addPeelPatch = [&](int idx, float xc, float halfLen, float vCenter, float vHalf, const Finish &f) {
    m.st = f;
    float xL = xc - halfLen, xM = xc, xR = xc + halfLen;
    float v0 = clampf(vCenter - vHalf, -0.86f, 0.86f);
    float v1 = clampf(vCenter + vHalf, -0.86f, 0.86f);
    float vm = (v0 + v1) * 0.5f;
    float vn0 = vCenter - vHalf * 0.55f;
    float vn1 = vCenter + vHalf * 0.55f;
    float off = 0.0010f;
    vec3 pL = slatPoint(slats, idx, xL, slatTopU(slats[idx], vm) + off, vm);
    vec3 pM0 = slatPoint(slats, idx, xM - halfLen * 0.25f, slatTopU(slats[idx], v0) + off, v0);
    vec3 pM1 = slatPoint(slats, idx, xM + halfLen * 0.20f, slatTopU(slats[idx], v1) + off, v1);
    vec3 pR = slatPoint(slats, idx, xR, slatTopU(slats[idx], vm) + off, vm);
    vec3 pC0 = slatPoint(slats, idx, xM + halfLen * 0.18f, slatTopU(slats[idx], vn0) + off, vn0);
    vec3 pC1 = slatPoint(slats, idx, xM - halfLen * 0.22f, slatTopU(slats[idx], vn1) + off, vn1);
    m.quad(pL, pM0, pC0, pC1);
    m.quad(pC1, pC0, pR, pM1);
  };

  auto addBolt = [&](int idx, float x, float vf) {
    const SlatDef &sd = slats[idx];
    float uTop = slatTopU(sd, vf);
    vec3 a = slatPoint(slats, idx, x, uTop - 0.0030f, vf);
    vec3 b = slatPoint(slats, idx, x, uTop + 0.0046f, vf);
    m.st = ironBolt;
    m.cyl(a, b, 0.0060f, 0.0040f, 6, true);
  };

  auto addLeaf = [&](int idx, float x, float vf, float stackOff, float yaw, float scale, const Finish &f) {
    const SlatDef &sd = slats[idx];
    SlatBasis sb = slatBasis(sd);
    float dy = 0.0f, tw = 0.0f;
    slatSag(idx, x, dy, tw);
    float ct = std::cos(tw), st = std::sin(tw);
    vec3 up = sb.u * ct + sb.v * st;
    vec3 fd = norm(vec3{std::cos(yaw), 0.0f, std::sin(yaw)});
    vec3 side = norm(cross(up, fd));
    fd = norm(cross(side, up));
    vec3 base = slatPoint(slats, idx, x, slatTopU(sd, vf) + 0.0016f + stackOff, vf);
    float L = 0.044f * scale, W = 0.022f * scale;
    vec3 p0 = base - fd * (L * 0.45f) + up * (0.0022f * scale);
    vec3 pMid = base + up * (0.0005f * scale);
    vec3 pL1 = base - fd * (L * 0.10f) + side * (W * 0.85f) + up * (0.0055f * scale);
    vec3 pR1 = base - fd * (L * 0.10f) - side * (W * 0.85f) + up * (0.0052f * scale);
    vec3 pL2 = base + fd * (L * 0.28f) + side * (W * 0.55f) + up * (0.0048f * scale);
    vec3 pR2 = base + fd * (L * 0.28f) - side * (W * 0.55f) + up * (0.0042f * scale);
    vec3 pTip = base + fd * (L * 0.62f) + up * (0.0072f * scale);
    m.st = f;
    quad2(p0, pR1, pMid, pL1);
    quad2(pMid, pR1, pR2, pTip);
    quad2(pMid, pTip, pL2, pL1);
    m.st = leafPal[2];
    m.cyl(p0, p0 - fd * (L * 0.22f) + up * (0.0028f * scale), 0.0011f, 0.0007f, 4, false);
  };

  auto railPt = [&](int i, float x) -> vec3 {
    const SlatDef &sd = slats[i];
    vec3 p = sd.c - norm(sd.n) * (sd.t * 0.5f + railR - 0.002f);
    return vec3{x, p.y, p.z};
  };

  auto addRosette = [&](float x, float y, float z, float rad, const Finish &f) {
    m.st = f;
    m.cyl(vec3{x - 0.0155f, y, z}, vec3{x + 0.0155f, y, z}, rad, rad, 7, true);
  };

  auto addCastSide = [&](float sx) {
    // Footpads grounded cleanly at Y = 0
    m.st = ironMain;
    m.box(vec3{sx, 0.009f, 0.262f}, vec3{0.025f, 0.009f, 0.030f});
    m.box(vec3{sx, 0.009f, -0.242f}, vec3{0.025f, 0.009f, 0.030f});
    m.st = ironRust;
    m.cyl(vec3{sx, 0.017f, 0.262f}, vec3{sx, 0.030f, 0.262f}, 0.017f, 0.014f, 6, true);
    m.cyl(vec3{sx, 0.017f, -0.242f}, vec3{sx, 0.030f, -0.242f}, 0.017f, 0.014f, 6, true);

    // Main continuous outer cast loop: front leg -> seat cradle -> backrest spine
    std::vector<vec3> mainLoop = {
      vec3{sx, 0.016f, 0.262f},
      vec3{sx, 0.145f, 0.246f},
      vec3{sx, 0.265f, 0.236f},
      vec3{sx, 0.345f, 0.236f},
      railPt(0, sx), railPt(1, sx), railPt(2, sx), railPt(3, sx), railPt(4, sx),
      vec3{sx, 0.388f, -0.092f},
      vec3{sx, 0.436f, -0.132f},
      railPt(5, sx), railPt(6, sx), railPt(7, sx), railPt(8, sx),
      vec3{sx, 0.822f, -0.262f},
      vec3{sx, 0.835f, -0.276f},
      vec3{sx, 0.816f, -0.285f}
    };
    m.st = ironMain;
    m.tube(mainLoop, railR, 7);

    // Rear curved leg joining rear footpad into rear seat junction
    std::vector<vec3> rearLeg = {
      vec3{sx, 0.016f, -0.242f},
      vec3{sx, 0.082f, -0.218f},
      vec3{sx, 0.145f, -0.185f},
      vec3{sx, 0.218f, -0.148f},
      vec3{sx, 0.292f, -0.106f},
      vec3{sx, 0.346f, -0.072f},
      railPt(4, sx)
    };
    m.tube(rearLeg, railR * 0.94f, 7);

    // Graceful armrest loop sweeping from backrest around front volute to front leg
    std::vector<vec3> armLoop = {
      railPt(6, sx),
      vec3{sx, 0.610f, -0.135f},
      vec3{sx, 0.614f, -0.035f},
      vec3{sx, 0.610f, 0.080f},
      vec3{sx, 0.600f, 0.185f},
      vec3{sx, 0.588f, 0.218f},
      vec3{sx, 0.560f, 0.220f},
      vec3{sx, 0.538f, 0.194f},
      vec3{sx, 0.500f, 0.196f},
      vec3{sx, 0.440f, 0.214f},
      vec3{sx, 0.376f, 0.232f}
    };
    m.st = ironTrim;
    m.tube(armLoop, 0.0112f, 6);

    // Lower tie arch between front and rear legs
    std::vector<vec3> lowArch = {
      vec3{sx, 0.145f, 0.246f},
      vec3{sx, 0.192f, 0.188f},
      vec3{sx, 0.220f, 0.112f},
      vec3{sx, 0.228f, 0.030f},
      vec3{sx, 0.214f, -0.058f},
      vec3{sx, 0.182f, -0.132f},
      vec3{sx, 0.145f, -0.185f}
    };
    m.st = ironMain;
    m.tube(lowArch, 0.0095f, 6);

    // Central opposing C-scroll loops filling under-seat window
    std::vector<vec3> scrollF = {
      vec3{sx, 0.228f, 0.030f},
      vec3{sx, 0.260f, 0.105f},
      vec3{sx, 0.312f, 0.168f},
      vec3{sx, 0.372f, 0.162f},
      vec3{sx, 0.394f, 0.118f},
      vec3{sx, 0.348f, 0.088f},
      vec3{sx, 0.308f, 0.106f},
      vec3{sx, 0.314f, 0.138f}
    };
    std::vector<vec3> scrollB = {
      vec3{sx, 0.228f, 0.030f},
      vec3{sx, 0.262f, -0.038f},
      vec3{sx, 0.316f, -0.068f},
      vec3{sx, 0.368f, -0.044f},
      vec3{sx, 0.388f, 0.004f},
      vec3{sx, 0.344f, 0.030f},
      vec3{sx, 0.306f, 0.012f},
      vec3{sx, 0.312f, -0.020f}
    };
    m.tube(scrollF, 0.0078f, 5);
    m.tube(scrollB, 0.0078f, 5);

    // Front & rear knee scrolls
    std::vector<vec3> kneeF = {
      vec3{sx, 0.210f, 0.240f},
      vec3{sx, 0.270f, 0.200f},
      vec3{sx, 0.340f, 0.194f},
      vec3{sx, 0.386f, 0.226f},
      vec3{sx, 0.352f, 0.236f},
      vec3{sx, 0.312f, 0.220f},
      vec3{sx, 0.308f, 0.198f}
    };
    std::vector<vec3> kneeB = {
      vec3{sx, 0.222f, -0.146f},
      vec3{sx, 0.292f, -0.134f},
      vec3{sx, 0.364f, -0.122f},
      vec3{sx, 0.436f, -0.132f},
      vec3{sx, 0.402f, -0.098f},
      vec3{sx, 0.350f, -0.100f},
      vec3{sx, 0.332f, -0.124f}
    };
    m.tube(kneeF, 0.0075f, 5);
    m.tube(kneeB, 0.0075f, 5);

    // Under-arm decorative S-scroll linking armrest to seat rail
    std::vector<vec3> armS = {
      vec3{sx, 0.611f, 0.020f},
      vec3{sx, 0.562f, 0.056f},
      vec3{sx, 0.506f, 0.036f},
      vec3{sx, 0.460f, -0.006f},
      vec3{sx, 0.415f, 0.018f},
      vec3{sx, 0.394f, 0.064f},
      vec3{sx, 0.422f, 0.088f},
      vec3{sx, 0.456f, 0.064f}
    };
    m.tube(armS, 0.0074f, 5);

    // Backrest top decorative curl
    std::vector<vec3> finial = {
      vec3{sx, 0.816f, -0.285f},
      vec3{sx, 0.794f, -0.282f},
      vec3{sx, 0.788f, -0.264f},
      vec3{sx, 0.802f, -0.258f},
      vec3{sx, 0.812f, -0.268f}
    };
    m.tube(finial, 0.0072f, 5);

    // Cast ornamental bosses/rosettes at major intersections
    addRosette(sx, 0.228f, 0.030f, 0.017f, ironRust);
    addRosette(sx, 0.312f, 0.220f, 0.012f, ironTrim);
    addRosette(sx, 0.376f, -0.055f, 0.015f, ironRust);
    addRosette(sx, 0.506f, 0.036f, 0.012f, ironTrim);
    addRosette(sx, 0.564f, 0.194f, 0.011f, ironTrim);
  };

  addCastSide(-frameX);
  addCastSide(frameX);

  // Horizontal stretchers and anti-rack V-brace connecting both frames
  vec3 stL{0.0f - frameX, 0.228f, 0.030f};
  vec3 stR{frameX, 0.228f, 0.030f};
  vec3 stMid{0.0f, 0.228f, 0.030f};
  vec3 rrL{0.0f - frameX, 0.145f, -0.185f};
  vec3 rrR{frameX, 0.145f, -0.185f};
  vec3 jnL = railPt(4, -frameX);
  vec3 jnR = railPt(4, frameX);
  m.st = ironMain;
  m.cyl(stL, stR, 0.0105f, 0.0105f, 7, false);
  m.cyl(rrL, rrR, 0.0090f, 0.0090f, 7, false);
  m.cyl(stMid, jnL, 0.0075f, 0.0075f, 6, false);
  m.cyl(stMid, jnR, 0.0075f, 0.0075f, 6, false);
  m.st = ironRust;
  m.cyl(vec3{-0.018f, 0.228f, 0.030f}, vec3{0.018f, 0.228f, 0.030f}, 0.015f, 0.015f, 6, true);
  m.cyl(vec3{-frameX, 0.228f, 0.030f}, vec3{-frameX + 0.022f, 0.228f, 0.030f}, 0.015f, 0.015f, 6, true);
  m.cyl(vec3{frameX - 0.022f, 0.228f, 0.030f}, vec3{frameX, 0.228f, 0.030f}, 0.015f, 0.015f, 6, true);
  m.cyl(vec3{-frameX, 0.145f, -0.185f}, vec3{-frameX + 0.020f, 0.145f, -0.185f}, 0.013f, 0.013f, 6, true);
  m.cyl(vec3{frameX - 0.020f, 0.145f, -0.185f}, vec3{frameX, 0.145f, -0.185f}, 0.013f, 0.013f, 6, true);
  m.cyl(vec3{-0.34f, 0.228f, 0.030f}, vec3{-0.28f, 0.228f, 0.030f}, 0.0114f, 0.0114f, 6, true);

  // 9 curved wooden slats (Slat 2 snapped in two sagging halves with splinters)
  for (int i = 0; i < 9; ++i) {
    unsigned col = hexMix(0x2F4535, 0x455E47, r.r(0.0f, 1.0f));
    Finish slatF = S(col, M_WOOD, r.r(0.68f, 0.80f), 0.0f, 0.0f);
    if (i == 2) {
      addSlatSpan(2, -0.90f, 0.165f, 3, true, true, false, true, slatF);
      addSlatSpan(2, 0.205f, 0.90f, 3, true, true, true, false, slatF);
      addSplinters(2, 0.165f, 1.0f);
      addSplinters(2, 0.205f, -1.0f);
    } else {
      addSlatSpan(i, -0.90f, 0.90f, 5, true, true, false, false, slatF);
    }
    // Carriage bolts fastening each slat end to both iron frames
    addBolt(i, -frameX, -0.44f);
    addBolt(i, -frameX, 0.44f);
    addBolt(i, frameX, -0.44f);
    addBolt(i, frameX, 0.44f);
  }

  // Organic peeling-paint exposed wood patches across slats
  for (int i = 0; i < 9; ++i) {
    int np = (i == 2 || i == 8) ? 3 : 2;
    for (int p = 0; p < np; ++p) {
      float xc = r.r(-0.76f, 0.76f);
      if (i == 2 && xc > 0.04f && xc < 0.32f) xc = -0.18f;
      float hl = r.r(0.07f, 0.19f);
      if (i == 2 && xc < 0.16f && xc + hl > 0.14f) hl = 0.13f - xc;
      if (i == 2 && xc > 0.20f && xc - hl < 0.23f) hl = xc - 0.24f;
      if (hl < 0.04f) continue;
      addPeelPatch(i, xc, hl, r.r(-0.36f, 0.36f), r.r(0.24f, 0.42f), (p % 2 == 0) ? woodBare : woodDark);
    }
  }
  addPeelPatch(2, 0.07f, 0.08f, 0.12f, 0.36f, woodRaw);
  addPeelPatch(2, 0.30f, 0.08f, -0.10f, 0.38f, woodRaw);
  addPeelPatch(8, 0.0f, 0.22f, 0.32f, 0.32f, woodBare);

  // Fallen autumn leaves resting directly on the seat slat surfaces
  struct LeafSeed {
    int idx;
    float x;
    float vf;
    float stack;
  };
  const LeafSeed leaves[18] = {
    {0, -0.44f, 0.05f, 0.0f}, {0, 0.36f, -0.18f, 0.0f},
    {1, -0.52f, 0.12f, 0.0f}, {1, -0.47f, -0.12f, 0.0024f},
    {1, -0.12f, 0.08f, 0.0f}, {1, 0.44f, 0.16f, 0.0f},
    {1, 0.56f, -0.05f, 0.0f}, {2, -0.36f, 0.04f, 0.0f},
    {2, -0.18f, -0.10f, 0.0f}, {2, 0.48f, 0.06f, 0.0f},
    {3, -0.58f, -0.08f, 0.0f}, {3, -0.28f, 0.14f, 0.0f},
    {3, 0.08f, -0.12f, 0.0f}, {3, 0.14f, 0.10f, 0.0022f},
    {3, 0.52f, -0.04f, 0.0f}, {4, -0.42f, 0.08f, 0.0f},
    {4, -0.04f, -0.06f, 0.0f}, {4, 0.40f, 0.10f, 0.0f}
  };
  for (int i = 0; i < 18; ++i) {
    const LeafSeed &ls = leaves[i];
    addLeaf(ls.idx, ls.x + r.r(-0.025f, 0.025f), ls.vf, ls.stack, r.r(0.0f, TAU), r.r(0.82f, 1.28f), leafPal[r.i(4)]);
  }

  m.X = X0;
}
static void dsFenceBroken(MB &m, unsigned seed) {
  if (NightMesh::append<grid_placed_dsFenceBroken>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);

    auto pickPaint = [&](float wear) {
        static const unsigned cols[] = {0xE3DEC9u, 0xDCD6C6u, 0xD4CEBEu, 0xE7E2D6u, 0xCCC5B4u};
        unsigned c = cols[r.i(5)];
        return S(c, M_WOOD, clampf(0.68f + wear * 0.12f + r.r(-0.03f, 0.04f), 0.62f, 0.88f), 0.f, 0.f);
    };
    auto pickRawWood = [&](bool fresh) {
        static const unsigned fcols[] = {0xB89C70u, 0xA88C61u, 0x997D55u};
        static const unsigned ocols[] = {0x7C6B56u, 0x6D5E4Bu, 0x5E503Fu};
        unsigned c = fresh ? fcols[r.i(3)] : ocols[r.i(3)];
        return S(c, M_WOOD, clampf(0.86f + r.r(-0.03f, 0.06f), 0.82f, 0.96f), 0.f, 0.f);
    };
    auto pickRust = [&]() {
        static const unsigned cols[] = {0x4B382Cu, 0x5E3E26u, 0x3D322Au};
        return S(cols[r.i(3)], M_METAL, r.r(0.72f, 0.88f), 0.f, r.r(0.45f, 0.62f));
    };

    auto addFrustumBox = [&](float cx, float cz, float y0, float y1,
                             float wx0, float wz0, float wx1, float wz1) {
        vec3 b0{cx - wx0, y0, cz + wz0}, b1{cx + wx0, y0, cz + wz0};
        vec3 b2{cx + wx0, y0, cz - wz0}, b3{cx - wx0, y0, cz - wz0};
        vec3 t0{cx - wx1, y1, cz + wz1}, t1{cx + wx1, y1, cz + wz1};
        vec3 t2{cx + wx1, y1, cz - wz1}, t3{cx - wx1, y1, cz - wz1};
        m.quad(b0, b1, t1, t0); m.quad(b1, b2, t2, t1);
        m.quad(b2, b3, t3, t2); m.quad(b3, b0, t0, t3);
        m.quad(t0, t1, t2, t3); m.quad(b3, b2, b1, b0);
    };

    auto addBevelBox = [&](vec3 c, vec3 h, float bv) {
        float b = clampf(bv, 0.0005f, std::min(h.x, std::min(h.y, h.z)) * 0.42f);
        auto ring = [&](float y, float ox, float oz, float cut, vec3 out[8]) {
            float x1 = ox - cut, z1 = oz - cut;
            out[0] = {c.x - x1, y, c.z + oz}; out[1] = {c.x + x1, y, c.z + oz};
            out[2] = {c.x + ox, y, c.z + z1}; out[3] = {c.x + ox, y, c.z - z1};
            out[4] = {c.x + x1, y, c.z - oz}; out[5] = {c.x - x1, y, c.z - oz};
            out[6] = {c.x - ox, y, c.z - z1}; out[7] = {c.x - ox, y, c.z + z1};
        };
        float c0 = b * 0.25f;
        vec3 R[4][8];
        ring(c.y - h.y,     h.x - b, h.z - b, c0, R[0]);
        ring(c.y - h.y + b, h.x,     h.z,     b,  R[1]);
        ring(c.y + h.y - b, h.x,     h.z,     b,  R[2]);
        ring(c.y + h.y,     h.x - b, h.z - b, c0, R[3]);
        for (int k = 0; k < 3; ++k)
            for (int i = 0; i < 8; ++i) {
                int j = (i + 1) & 7;
                m.quad(R[k][i], R[k][j], R[k + 1][j], R[k + 1][i]);
            }
        m.quad(R[3][7], R[3][0], R[3][1], R[3][2]);
        m.quad(R[3][7], R[3][2], R[3][3], R[3][6]);
        m.quad(R[3][6], R[3][3], R[3][4], R[3][5]);
        m.quad(R[0][2], R[0][1], R[0][0], R[0][7]);
        m.quad(R[0][6], R[0][3], R[0][2], R[0][7]);
        m.quad(R[0][5], R[0][4], R[0][3], R[0][6]);
    };

    auto addExtrudedHex = [&](float cx, float cz, float hw, float hz, float bv,
                              float y0, float ySh, float yTip) {
        float b = clampf(bv, 0.0005f, std::min(hw, hz) * 0.35f);
        float tipW = 0.0045f;
        auto mk = [&](float z, float in, vec3 p[6]) {
            float dx = in, dyT = in * 1.15f;
            p[0] = {cx - hw + dx, y0 + in, z};
            p[1] = {cx + hw - dx, y0 + in, z};
            p[2] = {cx + hw - dx, ySh - in * 0.45f, z};
            p[3] = {cx + tipW,    yTip - dyT, z};
            p[4] = {cx - tipW,    yTip - dyT, z};
            p[5] = {cx - hw + dx, ySh - in * 0.45f, z};
        };
        vec3 P[4][6];
        mk(cz - hz,     b,   P[0]);
        mk(cz - hz + b, 0.f, P[1]);
        mk(cz + hz - b, 0.f, P[2]);
        mk(cz + hz,     b,   P[3]);
        for (int k = 0; k < 3; ++k)
            for (int i = 0; i < 6; ++i) {
                int j = (i + 1) % 6;
                m.quad(P[k][i], P[k][j], P[k + 1][j], P[k + 1][i]);
            }
        m.quad(P[3][0], P[3][1], P[3][2], P[3][5]);
        m.quad(P[3][5], P[3][2], P[3][3], P[3][4]);
        m.quad(P[0][5], P[0][2], P[0][1], P[0][0]);
        m.quad(P[0][4], P[0][3], P[0][2], P[0][5]);
    };

    auto addSplinterShard = [&](vec3 root, vec3 tip, float rx, float rz, float tx, float tz) {
        vec3 d = tip - root;
        bool up = d.y >= 0.f;
        vec3 b0{root.x - rx, root.y, root.z + rz}, b1{root.x + rx, root.y, root.z + rz};
        vec3 b2{root.x + rx, root.y, root.z - rz}, b3{root.x - rx, root.y, root.z - rz};
        vec3 t0{tip.x - tx,  tip.y,  tip.z + tz},  t1{tip.x + tx,  tip.y,  tip.z + tz};
        vec3 t2{tip.x + tx,  tip.y,  tip.z - tz},  t3{tip.x - tx,  tip.y,  tip.z - tz};
        if (up) {
            m.quad(b0, b1, t1, t0); m.quad(b1, b2, t2, t1);
            m.quad(b2, b3, t3, t2); m.quad(b3, b0, t0, t3);
            m.quad(t0, t1, t2, t3);
        } else {
            m.quad(t0, t1, b1, b0); m.quad(t1, t2, b2, b1);
            m.quad(t2, t3, b3, b2); m.quad(t3, t0, b0, b3);
            m.quad(t3, t2, t1, t0);
        }
    };

    auto addSplinterEdge = [&](float cx, float cz, float hw, float hz,
                               const std::vector<float> &yb, bool up, float maxLen) {
        float dir = up ? 1.f : -1.f;
        int n = (int)yb.size() - 1;
        for (int s = 0; s < 13; ++s) {
            float u = (s + r.r(0.15f, 0.85f)) / 13.f;
            float idxF = u * (float)n;
            int idx = clampf(idxF, 0.f, (float)(n - 1));
            float frac = idxF - (float)idx;
            float yEdge = lerp(yb[idx], yb[idx + 1], frac);
            float sx = cx + lerp(-hw + 0.004f, hw - 0.004f, u);
            float sz = cz + r.r(-hz * 0.62f, hz * 0.62f);
            float ln = r.r(0.018f, maxLen);
            float rx = r.r(0.003f, 0.0075f);
            float rz = r.r(0.0018f, 0.0048f);
            vec3 root{sx, yEdge - dir * 0.014f, sz};
            vec3 tip{sx + r.r(-0.007f, 0.007f), yEdge + dir * ln, sz + r.r(-0.006f, 0.006f)};
            m.st = pickRawWood(s % 3 != 0);
            addSplinterShard(root, tip, rx, rz, 0.0010f, 0.0007f);
        }
        // Thin peeling painted front flakes right at break rim
        for (int k = 0; k < 2; ++k) {
            int idx = 1 + r.i(std::max(1, n - 2));
            float sx = cx + lerp(-hw + 0.01f, hw - 0.01f, (float)idx / (float)n);
            float yE = yb[idx];
            m.st = pickPaint(0.9f);
            addSplinterShard({sx, yE - dir * 0.016f, cz + hz - 0.0018f},
                             {sx + r.r(-0.004f, 0.004f), yE + dir * r.r(0.010f, 0.024f), cz + hz + r.r(0.001f, 0.005f)},
                             r.r(0.005f, 0.009f), 0.0016f, 0.0015f, 0.0008f);
        }
    };

    auto addJaggedPicket = [&](float cx, float cz, float hw, float hz,
                               float yFix, const std::vector<float> &yb,
                               bool breakTop, bool hasTip, float ySh, float yTip) {
        int n = (int)yb.size() - 1;
        Finish pSt = pickPaint(0.55f);
        Finish rSt = pickRawWood(true);
        for (int k = 0; k < n; ++k) {
            float x0 = cx + lerp(-hw, hw, (float)k / (float)n);
            float x1 = cx + lerp(-hw, hw, (float)(k + 1) / (float)n);
            float yA = yb[k], yB = yb[k + 1];
            m.st = pSt;
            if (breakTop) {
                m.quad({x0, yFix, cz + hz}, {x1, yFix, cz + hz}, {x1, yB, cz + hz}, {x0, yA, cz + hz});
                m.quad({x1, yFix, cz - hz}, {x0, yFix, cz - hz}, {x0, yA, cz - hz}, {x1, yB, cz - hz});
                m.quad({x0, yFix, cz - hz}, {x1, yFix, cz - hz}, {x1, yFix, cz + hz}, {x0, yFix, cz + hz});
                if (k == 0)     m.quad({x0, yFix, cz - hz}, {x0, yFix, cz + hz}, {x0, yA, cz + hz}, {x0, yA, cz - hz});
                if (k == n - 1) m.quad({x1, yFix, cz + hz}, {x1, yFix, cz - hz}, {x1, yB, cz - hz}, {x1, yB, cz + hz});
                m.st = rSt;
                m.quad({x0, yA, cz + hz}, {x1, yB, cz + hz}, {x1, yB, cz - hz}, {x0, yA, cz - hz});
            } else {
                m.quad({x0, yA, cz + hz}, {x1, yB, cz + hz}, {x1, yFix, cz + hz}, {x0, yFix, cz + hz});
                m.quad({x1, yB, cz - hz}, {x0, yA, cz - hz}, {x0, yFix, cz - hz}, {x1, yFix, cz - hz});
                if (k == 0)     m.quad({x0, yA, cz - hz}, {x0, yA, cz + hz}, {x0, yFix, cz + hz}, {x0, yFix, cz - hz});
                if (k == n - 1) m.quad({x1, yB, cz + hz}, {x1, yB, cz - hz}, {x1, yFix, cz - hz}, {x1, yFix, cz + hz});
                m.st = rSt;
                m.quad({x0, yA, cz - hz}, {x1, yB, cz - hz}, {x1, yB, cz + hz}, {x0, yA, cz + hz});
            }
        }
        if (hasTip) {
            m.st = pSt;
            addExtrudedHex(cx, cz, hw, hz, 0.0022f, ySh - 0.002f, ySh + 0.001f, yTip);
        }
    };

    auto addNail = [&](vec3 facePos, vec3 outDir, float pullOut) {
        m.st = pickRust();
        float rH = r.r(0.0036f, 0.0044f);
        float hH = 0.0022f;
        vec3 base = facePos + outDir * pullOut;
        m.cyl(base + outDir * (-hH * 0.3f), base + outDir * hH, rH, rH * 0.88f, 6, true);
        if (pullOut > 0.0022f)
            m.cyl(facePos + outDir * (-0.008f), base, 0.0014f, 0.0014f, 6, false);
    };

    const float Z_POST = -0.027f;
    const float Z_RAIL =  0.035f;
    const float Z_PICK =  0.062f;
    const float Y_BOT_R = 0.250f;
    const float Y_TOP_R = 0.780f;
    const float HZ_POST = 0.046f, HX_POST = 0.046f;
    const float HZ_RAIL = 0.018f, HY_RAIL = 0.035f;
    const float HZ_PICK = 0.011f;
    const float POST_X[3] = {-1.140f, 0.000f, 1.140f};

    // 1. Three posts with chamfered shafts, damp bases, trim collars, caps, weather cracks, soil mounds
    for (int p = 0; p < 3; ++p) {
        float px = POST_X[p];
        float tiltZ = r.r(-0.005f, 0.005f);
        float tiltX = r.r(-0.004f, 0.004f);
        m.X = X0 * mTrans(vec3{px, 0.f, Z_POST})
                 * mQuat(qaxis(vec3{0.f, 0.f, 1.f}, tiltZ))
                 * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, tiltX));

        float pH = 0.994f + r.r(-0.006f, 0.006f);
        m.st = pickPaint(0.45f);
        addBevelBox({0.f, pH * 0.5f, 0.f}, {HX_POST, pH * 0.5f, HZ_POST}, 0.004f);

        // Damp weathered lower rot band sitting flush on Y=0
        m.st = S(0x5B5247u, M_WOOD, 0.94f, 0.f, 0.f);
        addFrustumBox(0.f, 0.f, 0.0f, 0.068f + r.r(-0.008f, 0.012f),
                      HX_POST + 0.0018f, HZ_POST + 0.0018f,
                      HX_POST + 0.0008f, HZ_POST + 0.0008f);

        // Neck collar, flared cornice, and pyramidal post cap (<= 1.10 m high, <= 1.20 m outer X)
        m.st = pickPaint(0.60f);
        addBevelBox({0.f, pH + 0.007f, 0.f}, {0.050f, 0.010f, 0.050f}, 0.0025f);
        addBevelBox({0.f, pH + 0.025f, 0.f}, {0.056f, 0.011f, 0.056f}, 0.0025f);
        m.st = S(0xCFCABCu, M_WOOD, 0.80f, 0.f, 0.f);
        addFrustumBox(0.f, 0.f, pH + 0.034f, pH + 0.092f, 0.058f, 0.058f, 0.008f, 0.008f);

        // Subtle vertical wood weather checks
        for (int c = 0; c < 2; ++c) {
            float cy = r.r(0.28f, 0.72f);
            float cl = r.r(0.11f, 0.22f);
            float side = (c == 0) ? 1.f : -1.f;
            float ox = (p == 0 && c == 0) ? -HX_POST - 0.0005f : r.r(-0.022f, 0.022f);
            float oz = (p == 0 && c == 0) ? r.r(-0.018f, 0.018f) : side * (HZ_POST + 0.0004f);
            m.st = pickRawWood(false);
            addSplinterShard({ox, cy - cl * 0.5f, oz}, {ox, cy + cl * 0.5f, oz},
                             0.0022f, 0.0014f, 0.0008f, 0.0008f);
        }

        // Subtle ground soil/gravel mounds anchoring each post at Y=0
        m.X = X0;
        for (int s = 0; s < 3; ++s) {
            float ang = (float)s * (TAU / 3.f) + r.r(-0.45f, 0.45f);
            float dist = r.r(0.030f, 0.046f);
            float sx = px + std::cos(ang) * dist;
            float sz = Z_POST + std::sin(ang) * dist;
            float rx = r.r(0.028f, 0.044f);
            float rz = r.r(0.024f, 0.040f);
            float ry = r.r(0.012f, 0.024f);
            sx = clampf(sx, -1.20f + rx, 1.20f - rx);
            static const unsigned dcols[] = {0x534B3Fu, 0x62594Bu, 0x4A4338u};
            m.st = S(dcols[r.i(3)], M_ROCK, 0.95f, 0.f, 0.f);
            m.ball({sx, ry * 0.28f, sz}, {rx, ry, rz}, 8, 4);
        }
    }

    // 2. Two horizontal rails split into left/right carpentry spans meeting at center post
    const float R_Y[2] = {Y_BOT_R, Y_TOP_R};
    for (int ry = 0; ry < 2; ++ry) {
        for (int sp = 0; sp < 2; ++sp) {
            float cx = (sp == 0) ? -0.593f : 0.593f;
            float roll = r.r(-0.004f, 0.004f);
            m.X = X0 * mTrans(vec3{cx, R_Y[ry], Z_RAIL})
                     * mQuat(qaxis(vec3{0.f, 0.f, 1.f}, roll));
            m.st = pickPaint(0.55f);
            addBevelBox({0.f, 0.f, 0.f}, {0.591f, HY_RAIL, HZ_RAIL}, 0.0035f);
            // Subtle raw weathered wood edge chip along top/bottom of rail
            m.st = pickRawWood(false);
            float chx = r.r(-0.35f, 0.35f);
            float chy = (r.chance(0.5f) ? 1.f : -1.f) * (HY_RAIL - 0.001f);
            addSplinterShard({chx - 0.03f, chy, HZ_RAIL - 0.002f},
                             {chx + 0.03f, chy, HZ_RAIL - 0.002f}, 0.0025f, 0.003f, 0.001f, 0.0015f);
            m.X = X0;
        }
        // Visible rusted nails fastening rail butt-joints at center post gap and outer rail ends
        float zF = Z_RAIL + HZ_RAIL;
        addNail({-0.022f, R_Y[ry] + 0.014f, zF}, {0.f, 0.f, 1.f}, r.r(0.0008f, 0.0025f));
        addNail({-0.022f, R_Y[ry] - 0.014f, zF}, {0.f, 0.f, 1.f}, r.r(0.0005f, 0.0020f));
        addNail({ 0.022f, R_Y[ry] + 0.014f, zF}, {0.f, 0.f, 1.f}, r.r(0.0008f, 0.0028f));
        addNail({ 0.022f, R_Y[ry] - 0.014f, zF}, {0.f, 0.f, 1.f}, r.r(0.0005f, 0.0020f));
        addNail({-1.168f, R_Y[ry] + 0.015f, zF}, {0.f, 0.f, 1.f}, r.r(0.0006f, 0.0022f));
        addNail({-1.168f, R_Y[ry] - 0.015f, zF}, {0.f, 0.f, 1.f}, r.r(0.0006f, 0.0022f));
        addNail({ 1.168f, R_Y[ry] + 0.015f, zF}, {0.f, 0.f, 1.f}, r.r(0.0006f, 0.0022f));
        addNail({ 1.168f, R_Y[ry] - 0.015f, zF}, {0.f, 0.f, 1.f}, r.r(0.0006f, 0.0022f));
    }

    // 3. Fourteen pointed pickets (i=3 broken top + leaning tip, i=8 loose hanging, i=10 broken mid)
    for (int i = 0; i < 14; ++i) {
        float px = lerp(-1.105f, 1.105f, (float)i / 13.f);
        float hw = 0.0475f + r.r(-0.0014f, 0.0014f);
        float yBot = 0.042f + r.r(-0.006f, 0.008f);
        float ySh  = 0.960f + r.r(-0.007f, 0.007f);
        float yTip = 1.088f + r.r(-0.010f, 0.007f);
        float pz = Z_PICK + r.r(-0.0008f, 0.0008f);

        auto drawPicketNails = [&](float xN, float zFront, bool bot, bool top) {
            for (int row = 0; row < 2; ++row) {
                if ((row == 0 && !bot) || (row == 1 && !top)) continue;
                float yn = R_Y[row];
                float dx = r.r(0.018f, 0.025f);
                float dy = r.r(0.010f, 0.016f);
                float p1 = r.chance(0.25f) ? r.r(0.003f, 0.006f) : r.r(0.0004f, 0.0018f);
                float p2 = r.chance(0.22f) ? r.r(0.0025f, 0.0055f) : r.r(0.0004f, 0.0018f);
                addNail({xN - dx, yn + dy, zFront}, {0.f, 0.f, 1.f}, p1);
                addNail({xN + dx, yn - dy, zFront}, {0.f, 0.f, 1.f}, p2);
            }
        };

        if (i == 3) {
            // Broken picket #1: snapped jaggedly above the top rail
            std::vector<float> yb(9);
            float baseBrk = 0.856f;
            for (int k = 0; k < 9; ++k) {
                float slope = lerp(-0.024f, 0.032f, (float)k / 8.f);
                yb[k] = baseBrk + slope + r.r(-0.018f, 0.018f);
            }
            addJaggedPicket(px, pz, hw, HZ_PICK, yBot, yb, true, false, ySh, yTip);
            addSplinterEdge(px, pz, hw, HZ_PICK, yb, true, 0.058f);
            drawPicketNails(px, pz + HZ_PICK, true, true);

            // Snapped-off pointed tip resting on ground leaning cleanly against picket 3
            std::vector<float> ybTip(9);
            for (int k = 0; k < 9; ++k) ybTip[k] = 0.028f + (yb[k] - baseBrk) * 0.72f + r.r(-0.006f, 0.006f);
            float alpha = 0.506f; // ~29 deg leaning toward -Z
            float tipLen = 0.236f;
            float yOff = 0.026f;
            float zOff = (pz + HZ_PICK) + (tipLen - 0.006f) * std::sin(alpha) + 0.002f;
            m.X = X0 * mTrans(vec3{px + 0.006f, yOff, zOff})
                     * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, -alpha));
            addJaggedPicket(0.f, 0.f, hw, HZ_PICK, 0.112f, ybTip, false, true, 0.112f, tipLen);
            addSplinterEdge(0.f, 0.f, hw, HZ_PICK, ybTip, false, 0.032f);
            m.X = X0;

        } else if (i == 8) {
            // Loose hanging picket: pivoted on one bent rusted nail in the top rail
            float ang = 0.340f + r.r(-0.016f, 0.016f); // ~19.5 deg toward +X at bottom
            float zShift = 0.025f;
            m.X = X0 * mTrans(vec3{px, Y_TOP_R, pz + zShift})
                     * mQuat(qaxis(vec3{0.f, 0.f, 1.f}, ang))
                     * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, 0.005f))
                     * mTrans(vec3{-px, -Y_TOP_R, -pz});
            m.st = pickPaint(0.75f);
            addExtrudedHex(px, pz, hw, HZ_PICK, 0.0026f, yBot, ySh, yTip);
            // Loose torn nail protruding out the back at bottom rail level
            addNail({px - 0.018f, Y_BOT_R + 0.010f, pz + HZ_PICK}, {0.f, 0.f, 1.f}, 0.005f);
            m.st = pickRust();
            m.cyl({px - 0.018f, Y_BOT_R + 0.010f, pz - HZ_PICK - 0.016f},
                  {px - 0.018f, Y_BOT_R + 0.010f, pz + HZ_PICK + 0.005f}, 0.0014f, 0.0014f, 6, false);
            m.X = X0;

            // Single bent pivot nail connecting top rail solidly through the hanging picket
            vec3 nStart{px, Y_TOP_R, Z_RAIL - 0.004f};
            vec3 nEnd{px, Y_TOP_R - 0.005f, pz + zShift + HZ_PICK + 0.003f};
            m.st = pickRust();
            m.cyl(nStart, nEnd, 0.0016f, 0.0016f, 6, false);
            addNail(nEnd, norm(nEnd - nStart), 0.001f);

            // Bent leftover nail stuck in the bottom rail where picket 8 tore away
            vec3 bStart{px + 0.020f, Y_BOT_R - 0.011f, Z_RAIL + HZ_RAIL - 0.006f};
            vec3 bEnd{px + 0.023f, Y_BOT_R - 0.019f, Z_RAIL + HZ_RAIL + 0.019f};
            m.st = pickRust();
            m.cyl(bStart, bEnd, 0.0014f, 0.0014f, 6, false);
            addNail(bEnd, norm(bEnd - bStart), 0.0006f);

        } else if (i == 10) {
            // Broken picket #2: snapped cleanly out in the middle between bottom and top rails
            std::vector<float> yLow(9), yHigh(9);
            for (int k = 0; k < 9; ++k) {
                float u = (float)k / 8.f;
                yLow[k]  = 0.405f + lerp(-0.028f, 0.024f, u) + r.r(-0.016f, 0.016f);
                yHigh[k] = 0.590f + lerp(-0.022f, 0.030f, u) + r.r(-0.016f, 0.016f);
            }
            addJaggedPicket(px, pz, hw, HZ_PICK, yBot, yLow, true, false, ySh, yTip);
            addSplinterEdge(px, pz, hw, HZ_PICK, yLow, true, 0.056f);
            addJaggedPicket(px, pz, hw, HZ_PICK, ySh, yHigh, false, true, ySh, yTip);
            addSplinterEdge(px, pz, hw, HZ_PICK, yHigh, false, 0.054f);
            drawPicketNails(px, pz + HZ_PICK, true, true);

        } else {
            // Intact pointed picket with slight organic twist/lean and damp lower edge
            float tilt = r.r(-0.009f, 0.009f);
            m.X = X0 * mTrans(vec3{px, Y_BOT_R, pz})
                     * mQuat(qaxis(vec3{0.f, 0.f, 1.f}, tilt))
                     * mTrans(vec3{-px, -Y_BOT_R, -pz});
            m.st = pickPaint(r.r(0.25f, 0.85f));
            addExtrudedHex(px, pz, hw, HZ_PICK, 0.0026f, yBot, ySh, yTip);
            // Slight raw weathered bottom-tip stain/wear on alternating weathered boards
            if (r.chance(0.45f)) {
                m.st = S(0x756B5Cu, M_WOOD, 0.92f, 0.f, 0.f);
                addFrustumBox(px, pz, yBot, yBot + r.r(0.032f, 0.055f),
                              hw + 0.0005f, HZ_PICK + 0.0005f, hw + 0.0002f, HZ_PICK + 0.0002f);
            }
            drawPicketNails(px, pz + HZ_PICK, true, true);
            m.X = X0;
        }
    }

    m.X = X0;
}
static void dsRoadBlock(MB &m, unsigned seed) {
  if (NightMesh::append<grid_placed_dsRoadBlock>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;

    auto rbox = [&](vec3 c, vec3 h, vec3 ax, float ang) {
        m.X = X0 * mTrans(c) * mQuat(qaxis(norm(ax), ang));
        m.box(vec3{0.0f, 0.0f, 0.0f}, h);
        m.X = X0;
    };

    const auto fConc = S(0x8f8b82, M_STONE, 0.86f);
    const auto fCore = S(0x706c64, M_STONE, 0.92f);
    const auto fCore2 = S(0x5f5c55, M_STONE, 0.93f);
    const auto fDark = S(0x504d47, M_STONE, 0.94f);
    const auto fMoss = S(0x4a5230, M_PLAIN, 0.97f);
    const auto fRub = S(0x7e7a71, M_STONE, 0.91f);
    const auto fSteel = S(0x6e685f, M_METAL, 0.52f, 0.0f, 0.75f);
    const auto fSteelD = S(0x56524b, M_METAL, 0.60f, 0.0f, 0.60f);
    const auto fPlug = S(0x5e5a53, M_STONE, 0.95f);

    m.X = X0;
    m.st = fConc;
    m.roundBox(vec3{0.0f, 0.07f, 0.0f}, vec3{0.592f, 0.07f, 0.293f}, 0.022f);
    m.roundBox(vec3{0.0f, 0.3425f, 0.0f}, vec3{0.565f, 0.2175f, 0.272f}, 0.035f);
    m.roundBox(vec3{0.0f, 0.5525f, 0.0f}, vec3{0.54f, 0.0175f, 0.25f}, 0.014f);

    m.st = fCore;
    rbox(vec3{0.521f, 0.549f, 0.233f}, vec3{0.014f, 0.018f, 0.014f}, vec3{0.3f, 1.0f, 0.4f}, r.r(0.24f, 0.34f));
    rbox(vec3{0.576f, 0.034f, 0.278f}, vec3{0.014f, 0.020f, 0.011f}, vec3{0.3f, 1.0f, 0.4f}, r.r(0.16f, 0.24f));
    rbox(vec3{0.550f, 0.315f, -0.258f}, vec3{0.012f, 0.032f, 0.011f}, vec3{0.2f, 1.0f, 0.3f}, r.r(0.26f, 0.36f));
    rbox(vec3{-0.06f, 0.550f, 0.264f}, vec3{0.016f, 0.009f, 0.008f}, vec3{0.3f, 1.0f, 0.2f}, r.r(0.18f, 0.28f));
    rbox(vec3{0.20f, 0.550f, 0.265f}, vec3{0.012f, 0.008f, 0.007f}, vec3{0.2f, 1.0f, 0.3f}, r.r(0.16f, 0.26f));
    rbox(vec3{0.12f, 0.550f, -0.264f}, vec3{0.015f, 0.009f, 0.008f}, vec3{0.3f, 1.0f, -0.2f}, r.r(0.18f, 0.28f));
    rbox(vec3{0.558f, 0.440f, -0.265f}, vec3{0.009f, 0.020f, 0.008f}, vec3{0.2f, 1.0f, 0.3f}, r.r(0.24f, 0.34f));
    rbox(vec3{-0.30f, 0.132f, 0.284f}, vec3{0.018f, 0.007f, 0.007f}, vec3{0.2f, 1.0f, 0.25f}, r.r(0.16f, 0.24f));
    rbox(vec3{-0.520f, 0.548f, -0.232f}, vec3{0.014f, 0.019f, 0.013f}, vec3{0.4f, 1.0f, -0.3f}, r.r(0.26f, 0.36f));
    rbox(vec3{0.320f, 0.007f, -0.283f}, vec3{0.016f, 0.007f, 0.010f}, vec3{0.0f, 1.0f, 0.0f}, r.r(-0.33f, -0.18f));

    m.st = fCore2;
    rbox(vec3{0.548f, 0.542f, 0.254f}, vec3{0.012f, 0.015f, 0.011f}, vec3{1.0f, 0.25f, 0.5f}, r.r(0.22f, 0.32f));
    rbox(vec3{-0.546f, 0.541f, -0.253f}, vec3{0.012f, 0.014f, 0.011f}, vec3{0.3f, 1.0f, 0.4f}, r.r(0.20f, 0.30f));
    rbox(vec3{0.585f, 0.052f, 0.281f}, vec3{0.008f, 0.013f, 0.008f}, vec3{0.4f, 1.0f, 0.2f}, r.r(0.18f, 0.26f));
    rbox(vec3{0.559f, 0.288f, -0.263f}, vec3{0.007f, 0.017f, 0.007f}, vec3{0.3f, 1.0f, 0.2f}, r.r(0.20f, 0.28f));

    m.st = fDark;
    rbox(vec3{0.555f, 0.550f, 0.262f}, vec3{0.006f, 0.007f, 0.005f}, vec3{1.0f, 0.4f, 0.2f}, 0.30f);
    rbox(vec3{-0.552f, 0.551f, -0.260f}, vec3{0.006f, 0.007f, 0.005f}, vec3{0.2f, 1.0f, 0.3f}, 0.30f);

    m.st = fConc;
    rbox(vec3{0.570f, 0.009f, 0.130f}, vec3{0.020f, 0.009f, 0.014f}, vec3{0.0f, 1.0f, 0.0f}, r.r(0.35f, 0.55f));
    rbox(vec3{-0.572f, 0.008f, 0.200f}, vec3{0.016f, 0.008f, 0.012f}, vec3{0.0f, 1.0f, 0.0f}, r.r(0.22f, 0.36f));

    m.st = fRub;
    m.quad(vec3{-0.42f, 0.215f, 0.2726f}, vec3{0.33f, 0.195f, 0.2726f}, vec3{0.42f, 0.445f, 0.2726f}, vec3{-0.34f, 0.468f, 0.2726f});
    m.quad(vec3{0.36f, 0.205f, -0.2726f}, vec3{-0.40f, 0.225f, -0.2726f}, vec3{-0.34f, 0.462f, -0.2726f}, vec3{0.41f, 0.440f, -0.2726f});

    m.st = fMoss;
    m.quad(vec3{-0.566f, 0.024f, 0.2935f}, vec3{-0.32f, 0.024f, 0.2935f}, vec3{-0.32f, 0.100f, 0.2935f}, vec3{-0.566f, 0.066f, 0.2935f});
    m.quad(vec3{-0.32f, 0.024f, 0.2935f}, vec3{-0.04f, 0.024f, 0.2935f}, vec3{-0.04f, 0.050f, 0.2935f}, vec3{-0.32f, 0.100f, 0.2935f});
    m.quad(vec3{-0.04f, 0.024f, 0.2935f}, vec3{0.28f, 0.024f, 0.2935f}, vec3{0.28f, 0.094f, 0.2935f}, vec3{-0.04f, 0.050f, 0.2935f});
    m.quad(vec3{0.28f, 0.024f, 0.2935f}, vec3{0.566f, 0.024f, 0.2935f}, vec3{0.566f, 0.060f, 0.2935f}, vec3{0.28f, 0.094f, 0.2935f});
    m.quad(vec3{-0.28f, 0.024f, -0.2935f}, vec3{-0.566f, 0.024f, -0.2935f}, vec3{-0.566f, 0.056f, -0.2935f}, vec3{-0.28f, 0.090f, -0.2935f});
    m.quad(vec3{0.05f, 0.024f, -0.2935f}, vec3{-0.28f, 0.024f, -0.2935f}, vec3{-0.28f, 0.090f, -0.2935f}, vec3{0.05f, 0.046f, -0.2935f});
    m.quad(vec3{0.31f, 0.024f, -0.2935f}, vec3{0.05f, 0.024f, -0.2935f}, vec3{0.05f, 0.046f, -0.2935f}, vec3{0.31f, 0.098f, -0.2935f});
    m.quad(vec3{0.566f, 0.024f, -0.2935f}, vec3{0.31f, 0.024f, -0.2935f}, vec3{0.31f, 0.098f, -0.2935f}, vec3{0.566f, 0.064f, -0.2935f});
    m.quad(vec3{0.5925f, 0.024f, -0.09f}, vec3{0.5925f, 0.024f, -0.266f}, vec3{0.5925f, 0.070f, -0.266f}, vec3{0.5925f, 0.096f, -0.09f});
    m.quad(vec3{0.5925f, 0.024f, 0.07f}, vec3{0.5925f, 0.024f, -0.09f}, vec3{0.5925f, 0.096f, -0.09f}, vec3{0.5925f, 0.050f, 0.07f});
    m.quad(vec3{0.5925f, 0.024f, 0.266f}, vec3{0.5925f, 0.024f, 0.07f}, vec3{0.5925f, 0.050f, 0.07f}, vec3{0.5925f, 0.082f, 0.266f});
    m.quad(vec3{-0.5925f, 0.024f, -0.266f}, vec3{-0.5925f, 0.024f, -0.07f}, vec3{-0.5925f, 0.052f, -0.07f}, vec3{-0.5925f, 0.078f, -0.266f});
    m.quad(vec3{-0.5925f, 0.024f, -0.07f}, vec3{-0.5925f, 0.024f, 0.09f}, vec3{-0.5925f, 0.094f, 0.09f}, vec3{-0.5925f, 0.052f, -0.07f});
    m.quad(vec3{-0.5925f, 0.024f, 0.09f}, vec3{-0.5925f, 0.024f, 0.266f}, vec3{-0.5925f, 0.062f, 0.266f}, vec3{-0.5925f, 0.094f, 0.09f});

    m.X = X0;
    for (int e = 0; e < 2; ++e) {
        float sx = (e == 0) ? 1.0f : -1.0f;
        m.X = X0 * mTrans(vec3{0.30f * sx, 0.0f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.38f * sx));
        m.st = fSteelD;
        m.cyl(vec3{0.0f, 0.556f, 0.0f}, vec3{0.0f, 0.577f, 0.0f}, 0.030f, 0.026f, 10, true);
        m.st = fSteel;
        std::vector<vec3> pts;
        pts.reserve(13);
        for (int i = 0; i <= 12; ++i) {
            float a = -0.62f + 4.38f * (float)i / 12.0f;
            pts.push_back(vec3{0.021f * std::cos(a), 0.572f + 0.021f * std::sin(a), 0.0f});
        }
        m.tube(pts, 0.0055f, 6);
        m.X = X0;
    }

    m.st = fPlug;
    m.cyl(vec3{0.558f, 0.335f, 0.09f}, vec3{0.568f, 0.335f, 0.09f}, 0.009f, 0.009f, 8, true);
    m.cyl(vec3{0.558f, 0.335f, -0.09f}, vec3{0.568f, 0.335f, -0.09f}, 0.009f, 0.009f, 8, true);
    m.cyl(vec3{-0.558f, 0.335f, 0.09f}, vec3{-0.568f, 0.335f, 0.09f}, 0.009f, 0.009f, 8, true);
    m.cyl(vec3{-0.558f, 0.335f, -0.09f}, vec3{-0.568f, 0.335f, -0.09f}, 0.009f, 0.009f, 8, true);

    m.X = X0;
}
static void dsFirewood(MB &m, unsigned seed) {
  if (NightMesh::append<grid_placed_dsFirewood>(m, uint32_t(seed))) return;
  const mat4 X0 = m.X;
  Rng r(seed);

  auto qOut = [&](vec3 a, vec3 b, vec3 c, vec3 d, vec3 refN) {
    vec3 n = cross(b - a, c - a);
    if (dot(n, refN) >= 0.0f) m.quad(a, b, c, d);
    else m.quad(a, d, c, b);
  };

  auto addRailZ = [&](float cx, float y0, float h, float hw, float z0, float z1, float bv) {
    vec2 p[6] = {
      {cx - hw, y0}, {cx + hw, y0}, {cx + hw, y0 + h - bv},
      {cx + hw - bv, y0 + h}, {cx - hw + bv, y0 + h}, {cx - hw, y0 + h - bv}
    };
    vec2 ctr = {cx, y0 + 0.5f * h};
    for (int i = 0; i < 6; ++i) {
      int j = (i + 1) % 6;
      vec2 mid = {(p[i].x + p[j].x) * 0.5f - ctr.x, (p[i].y + p[j].y) * 0.5f - ctr.y};
      qOut({p[i].x, p[i].y, z0}, {p[j].x, p[j].y, z0},
           {p[j].x, p[j].y, z1}, {p[i].x, p[i].y, z1}, {mid.x, mid.y, 0.0f});
    }
    qOut({p[0].x, p[0].y, z0}, {p[1].x, p[1].y, z0}, {p[2].x, p[2].y, z0}, {p[5].x, p[5].y, z0}, {0, 0, -1});
    qOut({p[5].x, p[5].y, z0}, {p[2].x, p[2].y, z0}, {p[3].x, p[3].y, z0}, {p[4].x, p[4].y, z0}, {0, 0, -1});
    qOut({p[0].x, p[0].y, z1}, {p[1].x, p[1].y, z1}, {p[2].x, p[2].y, z1}, {p[5].x, p[5].y, z1}, {0, 0, 1});
    qOut({p[5].x, p[5].y, z1}, {p[2].x, p[2].y, z1}, {p[3].x, p[3].y, z1}, {p[4].x, p[4].y, z1}, {0, 0, 1});
  };

  auto addFootX = [&](float cz, float y0, float h, float hz, float x0, float x1, float bv) {
    vec2 p[6] = {
      {cz - hz, y0}, {cz + hz, y0}, {cz + hz, y0 + h - bv},
      {cz + hz - bv, y0 + h}, {cz - hz + bv, y0 + h}, {cz - hz, y0 + h - bv}
    };
    vec2 ctr = {cz, y0 + 0.5f * h};
    for (int i = 0; i < 6; ++i) {
      int j = (i + 1) % 6;
      vec2 mid = {(p[i].x + p[j].x) * 0.5f - ctr.x, (p[i].y + p[j].y) * 0.5f - ctr.y};
      qOut({x0, p[i].y, p[i].x}, {x0, p[j].y, p[j].x},
           {x1, p[j].y, p[j].x}, {x1, p[i].y, p[i].x}, {0.0f, mid.y, mid.x});
    }
    qOut({x0, p[0].y, p[0].x}, {x0, p[1].y, p[1].x}, {x0, p[2].y, p[2].x}, {x0, p[5].y, p[5].x}, {-1, 0, 0});
    qOut({x0, p[5].y, p[5].x}, {x0, p[2].y, p[2].x}, {x0, p[3].y, p[3].x}, {x0, p[4].y, p[4].x}, {-1, 0, 0});
    qOut({x1, p[0].y, p[0].x}, {x1, p[1].y, p[1].x}, {x1, p[2].y, p[2].x}, {x1, p[5].y, p[5].x}, {1, 0, 0});
    qOut({x1, p[5].y, p[5].x}, {x1, p[2].y, p[2].x}, {x1, p[3].y, p[3].x}, {x1, p[4].y, p[4].x}, {1, 0, 0});
  };

  auto addPost = [&](float cz) {
    const float hx = 0.040f, hz = 0.035f, b = 0.006f, yTop = 0.870f, yPeak = 0.900f;
    vec2 p[8] = {
      {-hx + b, cz - hz}, {hx - b, cz - hz}, {hx, cz - hz + b}, {hx, cz + hz - b},
      {hx - b, cz + hz}, {-hx + b, cz + hz}, {-hx, cz + hz - b}, {-hx, cz - hz + b}
    };
    m.st = S(0x5B4A38, M_WOOD, 0.86f);
    for (int i = 0; i < 8; ++i) {
      int j = (i + 1) % 8;
      vec3 mid = {(p[i].x + p[j].x) * 0.5f, 0.0f, (p[i].y + p[j].y) * 0.5f - cz};
      qOut({p[i].x, 0.0f, p[i].y}, {p[j].x, 0.0f, p[j].y},
           {p[j].x, yTop, p[j].y}, {p[i].x, yTop, p[i].y}, mid);
    }
    qOut({p[0].x, 0, p[0].y}, {p[1].x, 0, p[1].y}, {p[2].x, 0, p[2].y}, {p[3].x, 0, p[3].y}, {0, -1, 0});
    qOut({p[0].x, 0, p[0].y}, {p[3].x, 0, p[3].y}, {p[4].x, 0, p[4].y}, {p[7].x, 0, p[7].y}, {0, -1, 0});
    qOut({p[7].x, 0, p[7].y}, {p[4].x, 0, p[4].y}, {p[5].x, 0, p[5].y}, {p[6].x, 0, p[6].y}, {0, -1, 0});

    // Hipped weather cap (strictly within z = +-0.800 and y = 0.900)
    m.st = S(0x4E3F30, M_WOOD, 0.88f);
    float rx0 = -hx, rx1 = hx, rz0 = cz - hz, rz1 = cz + hz;
    float cx0 = -0.010f, cx1 = 0.010f, cz0 = cz - 0.008f, cz1 = cz + 0.008f;
    qOut({rx0, yTop, rz0}, {rx1, yTop, rz0}, {cx1, yPeak, cz0}, {cx0, yPeak, cz0}, {0, 0.7f, -0.7f});
    qOut({rx1, yTop, rz0}, {rx1, yTop, rz1}, {cx1, yPeak, cz1}, {cx1, yPeak, cz0}, {0.7f, 0.7f, 0});
    qOut({rx1, yTop, rz1}, {rx0, yTop, rz1}, {cx0, yPeak, cz1}, {cx1, yPeak, cz1}, {0, 0.7f, 0.7f});
    qOut({rx0, yTop, rz1}, {rx0, yTop, rz0}, {cx0, yPeak, cz0}, {cx0, yPeak, cz1}, {-0.7f, 0.7f, 0});
    qOut({cx0, yPeak, cz0}, {cx1, yPeak, cz0}, {cx1, yPeak, cz1}, {cx0, yPeak, cz1}, {0, 1, 0});

    m.st = S(0x323437, M_METAL, 0.54f, 0.0f, 0.82f);
    m.cyl({0.0f, yPeak - 0.002f, cz}, {0.0f, yPeak + 0.003f, cz}, 0.006f, 0.0055f, 6, true);
  };

  // Base sleeper rails and cross-ties (y = 0.000..0.044)
  m.X = X0;
  m.st = S(0x4B3D2E, M_WOOD, 0.89f);
  addRailZ(-0.125f, 0.0f, 0.044f, 0.032f, -0.735f, 0.735f, 0.006f);
  addRailZ(0.125f, 0.0f, 0.044f, 0.032f, -0.735f, 0.735f, 0.006f);
  addFootX(0.0f, 0.0f, 0.036f, 0.028f, -0.155f, 0.155f, 0.005f);

  // Two side posts (outer z = +-0.800 => 1.60 m total), cross-feet, braces, iron brackets
  for (int si = -1; si <= 1; si += 2) {
    float sz = (float)si;
    float pz = sz * 0.765f;
    m.X = X0;
    addPost(pz);
    m.st = S(0x564635, M_WOOD, 0.87f);
    addFootX(pz, 0.0f, 0.044f, 0.032f, -0.195f, -0.038f, 0.006f);
    addFootX(pz, 0.0f, 0.044f, 0.032f, 0.038f, 0.195f, 0.006f);

    for (int xi = -1; xi <= 1; xi += 2) {
      float sx = (float)xi;
      vec3 a = {sx * 0.168f, 0.038f, pz};
      vec3 b = {sx * 0.034f, 0.256f, pz};
      vec3 d = b - a;
      float blen = len(d);
      float ang = atan2f(-d.x, d.y);
      m.st = S(0x5B4A38, M_WOOD, 0.86f);
      m.X = X0 * mTrans((a + b) * 0.5f) * mQuat(qaxis({0, 0, 1}, ang));
      m.box({0, 0, 0}, {0.019f, 0.5f * blen + 0.008f, 0.021f});

      // Forged iron L-bracket and lag bolts at base joint
      m.X = X0;
      m.st = S(0x343638, M_METAL, 0.56f, 0.0f, 0.80f);
      m.box({sx * 0.043f, 0.078f, pz}, {0.003f, 0.034f, 0.024f});
      m.box({sx * 0.068f, 0.047f, pz}, {0.026f, 0.003f, 0.024f});
      m.st = S(0x5D3824, M_METAL, 0.80f, 0.0f, 0.34f);
      m.cyl({sx * 0.045f, 0.092f, pz}, {sx * 0.052f, 0.092f, pz}, 0.0055f, 0.005f, 6, true);
      m.cyl({sx * 0.076f, 0.049f, pz}, {sx * 0.076f, 0.055f, pz}, 0.0055f, 0.005f, 6, true);
      m.cyl({sx * 0.054f, 0.215f, pz - sz * 0.020f}, {sx * 0.054f, 0.215f, pz + sz * 0.026f}, 0.005f, 0.005f, 6, true);
    }
  }
  m.X = X0;

  // Color palettes (bark dark & rough, split wood warm, end-grain bright)
  const unsigned barkCols[4]  = {0x3A2F26, 0x46382B, 0x31271F, 0x4E4237};
  const unsigned splitCols[4] = {0xA98358, 0xB48E62, 0x9D784E, 0xBC986E};
  const unsigned endCols[4]   = {0xD5B88E, 0xDFC49A, 0xC9AA7E, 0xE3CAA3};

  struct LogShape {
    bool isHalf = false;
    int arcN = 10;
    float rad = 0.12f, wedge = 1.57f, rot = 0.0f;
    vec2 oPt = {0.0f, 0.0f};
    std::vector<vec2> pts; // (z, y) in cross-section, shifted so minY == 0
    float minZ = 0.0f, maxZ = 0.0f, maxY = 0.0f;
  };

  auto buildShape = [&](bool isHalf, float rad, float wedge, float rot,
                        const std::vector<float> &noise) -> LogShape {
    LogShape s;
    s.isHalf = isHalf;
    s.arcN = isHalf ? 12 : 10;
    s.rad = rad;
    s.wedge = wedge;
    s.rot = rot;
    s.oPt = {0.0f, 0.0f};
    s.pts.resize(s.arcN + 1);
    float a0 = rot - 0.5f * wedge;
    float minY = 0.0f;
    s.minZ = 0.0f; s.maxZ = 0.0f; s.maxY = 0.0f;
    for (int i = 0; i <= s.arcN; ++i) {
      float a = a0 + wedge * ((float)i / s.arcN);
      float rr = rad * noise[i];
      vec2 v = {cosf(a) * rr, sinf(a) * rr};
      s.pts[i] = v;
      minY = std::min(minY, v.y);
      s.minZ = std::min(s.minZ, v.x);
      s.maxZ = std::max(s.maxZ, v.x);
    }
    s.oPt.y -= minY;
    s.maxY = s.oPt.y;
    for (int i = 0; i <= s.arcN; ++i) {
      s.pts[i].y -= minY;
      s.maxY = std::max(s.maxY, s.pts[i].y);
    }
    return s;
  };

  auto drawLog = [&](const LogShape &s, vec3 pos, float yaw, float lenX, bool groundClamp) {
    const int nL = 2; // 3 rings along X
    const int nP = s.arcN + 1;
    vec3 O[3];
    vec3 P[3][13];
    float tap[3] = {r.r(0.95f, 1.04f), 0.0f, r.r(0.95f, 1.04f)};
    tap[1] = 0.5f * (tap[0] + tap[2]) + r.r(-0.025f, 0.025f);
    float bowZ = r.r(-0.0045f, 0.0045f);
    float bowY = groundClamp ? r.r(0.0f, 0.003f) : r.r(-0.002f, 0.003f);
    float twist = r.r(-0.055f, 0.055f);
    vec2 piv = {0.5f * (s.minZ + s.maxZ), 0.5f * s.maxY};

    float minLocalY = 1e9f;
    for (int k = 0; k <= nL; ++k) {
      float t = (float)k / nL;
      float lx = (t - 0.5f) * lenX;
      float bm = (k == 1) ? 1.0f : 0.0f;
      float tw = twist * (t - 0.5f);
      float ct = cosf(tw), st = sinf(tw);
      auto xform2 = [&](vec2 q, float rnJit) -> vec3 {
        float dz = (q.x - piv.x) * tap[k] * rnJit;
        float dy = (q.y - piv.y) * tap[k] * rnJit;
        float rz = dz * ct - dy * st + piv.x + bowZ * bm;
        float ry = dz * st + dy * ct + piv.y + bowY * bm;
        return {lx, ry, rz};
      };
      O[k] = xform2(s.oPt, 1.0f);
      minLocalY = std::min(minLocalY, O[k].y);
      for (int i = 0; i < nP; ++i) {
        float j = (k == 1) ? r.r(0.97f, 1.03f) : 1.0f;
        P[k][i] = xform2(s.pts[i], j);
        minLocalY = std::min(minLocalY, P[k][i].y);
      }
    }
    if (groundClamp) {
      for (int k = 0; k <= nL; ++k) {
        O[k].y -= minLocalY;
        for (int i = 0; i < nP; ++i) P[k][i].y -= minLocalY;
      }
    }

    int cB = r.i(4), cS = r.i(4), cE = r.i(4);
    m.X = X0 * mTrans(pos) * mQuat(qaxis({0, 1, 0}, yaw));

    // Dark rough bark strictly on outer curved arc
    m.st = S(barkCols[cB], M_WOOD, r.r(0.86f, 0.95f));
    for (int k = 0; k < nL; ++k) {
      for (int i = 0; i < s.arcN; ++i) {
        vec3 mid = (P[k][i] + P[k][i + 1] + P[k + 1][i] + P[k + 1][i + 1]) * 0.25f;
        vec3 oc = (O[k] + O[k + 1]) * 0.5f;
        qOut(P[k][i], P[k][i + 1], P[k + 1][i + 1], P[k + 1][i], mid - oc);
      }
    }

    // Warm split wood on interior flat faces
    m.st = S(splitCols[cS], M_WOOD, r.r(0.72f, 0.82f));
    for (int k = 0; k < nL; ++k) {
      vec3 cMid = (P[k][s.arcN / 2] + P[k + 1][s.arcN / 2]) * 0.5f;
      vec3 oc = (O[k] + O[k + 1]) * 0.5f;
      vec3 n1 = (O[k] + P[k][0]) * 0.5f - cMid;
      vec3 n2 = (O[k] + P[k][s.arcN]) * 0.5f - cMid;
      if (s.isHalf) {
        vec3 flatOut = oc - cMid;
        n1 = flatOut; n2 = flatOut;
      }
      qOut(O[k], P[k][0], P[k + 1][0], O[k + 1], n1);
      qOut(P[k][s.arcN], O[k], O[k + 1], P[k + 1][s.arcN], n2);
    }

    // Bright closed cut end-faces at BOTH ends
    m.st = S(endCols[cE], M_WOOD, r.r(0.74f, 0.84f));
    for (int e = 0; e < 2; ++e) {
      int k = (e == 0) ? 0 : nL;
      vec3 endN = (e == 0) ? vec3{-1, 0, 0} : vec3{1, 0, 0};
      for (int i = 0; i < s.arcN; i += 2) {
        qOut(O[k], P[k][i], P[k][i + 1], P[k][i + 2], endN);
      }
    }

    // Radial dark drying cracks on BOTH ends (tapered wedges, slightly proud to avoid z-fighting)
    m.st = S(0x281D15, M_WOOD, 0.94f);
    for (int e = 0; e < 2; ++e) {
      int k = (e == 0) ? 0 : nL;
      vec3 endN = (e == 0) ? vec3{-1, 0, 0} : vec3{1, 0, 0};
      int nCracks = 2 + r.i(2);
      for (int ci = 0; ci < nCracks; ++ci) {
        float u = ((float)ci + r.r(0.22f, 0.78f)) / nCracks;
        u = clampf(u, 0.08f, 0.92f);
        float fIdx = u * s.arcN;
        int i0 = std::min((int)fIdx, s.arcN - 1);
        float fr = fIdx - i0;
        vec3 rim = lerp(P[k][i0], P[k][i0 + 1], fr);
        float u2 = clampf(u + r.r(-0.07f, 0.07f), 0.06f, 0.94f);
        float fIdx2 = u2 * s.arcN;
        int j0 = std::min((int)fIdx2, s.arcN - 1);
        vec3 rim2 = lerp(P[k][j0], P[k][j0 + 1], fIdx2 - j0);

        vec3 pA = lerp(O[k], rim, r.r(0.03f, 0.16f)) + endN * 0.0022f;
        vec3 pB = lerp(O[k], rim2, r.r(0.55f, 0.88f)) + endN * 0.0022f;
        vec3 dv = pB - pA;
        if (len(dv) < 0.015f) continue;
        vec3 perp = norm(vec3{0.0f, -dv.z, dv.y});
        float w0 = r.r(0.0026f, 0.0044f);
        float w1 = r.r(0.0006f, 0.0014f);
        qOut(pA - perp * w0, pA + perp * w0, pB + perp * w1, pB - perp * w1, endN);
      }
    }
  };

  // Height-field settling solver across z in [-0.722, +0.722]
  const int NB = 96;
  const float zMinStack = -0.722f, zMaxStack = 0.722f;
  const float dzBin = (zMaxStack - zMinStack) / NB;
  float hTop[NB];
  for (int i = 0; i < NB; ++i) hTop[i] = 0.044f;

  auto sampleEnvelope = [&](const LogShape &s, float loOut[NB], float hiOut[NB], int &b0, int &b1) {
    float span = s.maxZ - s.minZ;
    int bw = std::min(NB, std::max(2, (int)(span / dzBin) + 2));
    b0 = 0; b1 = bw - 1;
    for (int i = 0; i < bw; ++i) { loOut[i] = 1e9f; hiOut[i] = -1e9f; }
    auto addEdge = [&](vec2 a, vec2 b) {
      int steps = std::max(2, (int)(fabsf(b.x - a.x) / (dzBin * 0.45f)) + 1);
      for (int st = 0; st <= steps; ++st) {
        float t = (float)st / steps;
        float z = lerp(a.x, b.x, t) - s.minZ;
        float y = lerp(a.y, b.y, t);
        int bi = (int)clampf(z / dzBin, 0.0f, (float)(bw - 1));
        loOut[bi] = std::min(loOut[bi], y);
        hiOut[bi] = std::max(hiOut[bi], y);
      }
    };
    addEdge(s.oPt, s.pts[0]);
    for (int i = 0; i < s.arcN; ++i) addEdge(s.pts[i], s.pts[i + 1]);
    addEdge(s.pts[s.arcN], s.oPt);
    for (int i = 0; i < bw; ++i) {
      if (loOut[i] > 1e8f && i > 0 && loOut[i - 1] < 1e8f) {
        loOut[i] = loOut[i - 1];
        hiOut[i] = hiOut[i - 1];
      }
    }
  };

  // Stack 51 split logs between the posts (+3 foreground = 54 total logs, within 45..60)
  const int nStack = 51;
  for (int li = 0; li < nStack; ++li) {
    float curMax = 0.044f;
    for (int i = 0; i < NB; ++i) curMax = std::max(curMax, hTop[i]);

    bool isHalf = (li > 36 && curMax > 0.78f) ? r.chance(0.55f) : r.chance(0.28f);
    float rad = isHalf ? r.r(0.072f, 0.080f) : r.r(0.125f, 0.160f);
    if (li > 42 && curMax > 0.81f && !isHalf) rad *= 0.84f;
    float wedge = isHalf ? r.r(2.96f, 3.24f) : r.r(1.40f, 1.72f);

    int arcN = isHalf ? 12 : 10;
    std::vector<float> noise(arcN + 1);
    for (int i = 0; i <= arcN; ++i) noise[i] = r.r(0.95f, 1.05f);

    float baseRot = r.r(0.0f, TAU);
    float bestScore = 1e9f, bestY = 0.044f;
    int bestStartBin = 0;
    LogShape bestShape;
    float bestHi[NB] = {};
    int bestBW = 0;

    for (int oi = 0; oi < 3; ++oi) {
      float rot = baseRot + oi * 2.0944f;
      LogShape sh = buildShape(isHalf, rad, wedge, rot, noise);
      float lo[NB], hi[NB];
      int b0, b1;
      sampleEnvelope(sh, lo, hi, b0, b1);
      int bw = b1 - b0 + 1;
      int maxStart = NB - bw;
      if (maxStart < 0) continue;
      int step = std::max(1, maxStart / 26);
      for (int sb = 0; sb <= maxStart; sb += step) {
        float yBase = 0.044f;
        for (int i = 0; i < bw; ++i) {
          if (lo[i] < 1e8f) yBase = std::max(yBase, hTop[sb + i] - lo[i]);
        }
        float gapSum = 0.0f;
        int cnt = 0;
        for (int i = 0; i < bw; ++i) {
          if (lo[i] < 1e8f) { gapSum += (yBase + lo[i] - hTop[sb + i]); ++cnt; }
        }
        float avgGap = cnt > 0 ? gapSum / cnt : 0.0f;
        float topPen = (yBase + sh.maxY > 0.895f) ? (yBase + sh.maxY - 0.895f) * 5.0f : 0.0f;
        float score = yBase + 0.30f * avgGap + topPen + r.r(0.0f, 0.022f);
        if (score < bestScore) {
          bestScore = score;
          bestY = (yBase > 0.046f) ? (yBase - 0.002f) : 0.044f;
          bestStartBin = sb;
          bestShape = sh;
          bestBW = bw;
          for (int i = 0; i < bw; ++i) bestHi[i] = hi[i];
        }
      }
    }

    for (int i = 0; i < bestBW; ++i) {
      if (bestHi[i] > -1e8f) hTop[bestStartBin + i] = std::max(hTop[bestStartBin + i], bestY + bestHi[i]);
    }

    float zPlace = zMinStack + bestStartBin * dzBin - bestShape.minZ;
    float logLen = r.r(0.37f, 0.42f);
    float yaw = r.r(-0.032f, 0.032f);
    float maxReachX = 0.5f * logLen * fabsf(cosf(yaw)) + 0.08f * fabsf(sinf(yaw));
    float xLim = std::max(0.0f, 0.222f - maxReachX);
    float xPlace = r.r(-xLim, xLim);
    drawLog(bestShape, {xPlace, bestY, zPlace}, yaw, logLen, false);
  }

  // Three logs resting cleanly on the ground in front of the stack (x > 0.225, y = 0.0)
  auto placeFrontLog = [&](bool isHalf, float rad, float wedge, float rot,
                           float cx, float cz, float yaw, float lenX) {
    int arcN = isHalf ? 12 : 10;
    std::vector<float> noise(arcN + 1);
    for (int i = 0; i <= arcN; ++i) noise[i] = r.r(0.95f, 1.05f);
    LogShape sh = buildShape(isHalf, rad, wedge, rot, noise);
    drawLog(sh, {cx, 0.0f, cz}, yaw, lenX, true);
  };
  placeFrontLog(false, 0.145f, 1.56f, 0.78f + PI, 0.365f, -0.34f, 1.32f, 0.39f);
  placeFrontLog(true,  0.078f, 3.10f, 0.5f * PI,  0.345f,  0.14f, 1.70f, 0.40f);
  placeFrontLog(false, 0.138f, 1.52f, -0.78f,     0.425f,  0.55f, 1.20f, 0.37f);

  // Small split wood chips and bark splinters grounded near the front
  for (int ci = 0; ci < 5; ++ci) {
    float cx = r.r(0.24f, 0.49f);
    float cz = r.r(-0.66f, 0.68f);
    float ch = r.r(0.004f, 0.008f);
    m.st = S(ci % 2 == 0 ? 0xBD976A : 0x4A3B2E, M_WOOD, r.r(0.82f, 0.92f));
    m.X = X0 * mTrans({cx, ch, cz}) * mQuat(qaxis({0, 1, 0}, r.r(0.0f, TAU)));
    m.box({0, 0, 0}, {r.r(0.018f, 0.042f), ch, r.r(0.006f, 0.014f)});
  }

  m.X = X0;
}
