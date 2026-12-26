// What is inside a car. Drafted by DeepSeek V4.1 Flash: metres, +x ahead, origin in the middle.
#pragma once
static void dsEngine(MB &m) {
  if (NightMesh::append<grid_placed_dsEngine>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(123);
    const float C = 0.70710678f;
    const float XC = -0.04f;
    const float xs[4] = {-0.20f, -0.09f, 0.02f, 0.13f};
    const float tipY = 0.325f + 0.211f * C;
    const float tipZ = 0.110f + 0.235f * C;

    m.X = X0;

    m.st = S(0x24272B, M_METAL, 0.58f, 0.0f, 0.35f);
    m.roundBox(vec3{XC, 0.07f, 0.0f}, vec3{0.28f, 0.07f, 0.135f}, 0.022f);
    m.st = S(0x777B7E, M_METAL, 0.5f, 0.0f, 0.85f);
    m.cyl(vec3{-0.327f, 0.034f, 0.055f}, vec3{-0.314f, 0.034f, 0.055f}, 0.016f, 0.016f, 8);

    m.st = S(0x35393D, M_METAL, 0.62f, 0.0f, 0.35f);
    m.roundBox(vec3{XC, 0.245f, 0.0f}, vec3{0.29f, 0.105f, 0.155f}, 0.02f);

    for (int si = -1; si <= 1; si += 2) {
        float s = (float)si;
        m.st = S(0x4C5155, M_METAL, 0.55f, 0.0f, 0.55f);
        for (int i = 0; i < 2; ++i) {
            float xx = -0.20f + 0.24f * (float)i;
            m.cyl(vec3{xx, 0.19f, s * 0.146f}, vec3{xx, 0.19f, s * 0.160f}, 0.021f, 0.021f, 6, true);
        }
        for (int i = 0; i < 2; ++i) {
            float xx = -0.27f + 0.27f * (float)i;
            m.st = S(0x3E4246, M_METAL, 0.6f, 0.0f, 0.4f);
            m.box(vec3{xx, 0.21f, s * 0.157f}, vec3{0.012f, 0.045f, 0.007f});
        }
    }

    for (int si = -1; si <= 1; si += 2) {
        float s = (float)si;
        vec3 B{XC, 0.325f, s * 0.110f};
        quat rot = qaxis(vec3{1.0f, 0.0f, 0.0f}, s * (PI / 4.0f));
        m.X = X0 * mTrans(B) * mQuat(rot);

        m.st = S(0x34383C, M_METAL, 0.65f, 0.0f, 0.35f);
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.275f, 0.078f, 0.068f});

        m.st = S(0x1D1D1D, M_RUBBER, 0.82f, 0.0f, 0.0f);
        m.box(vec3{0.0f, 0.069f, 0.0f}, vec3{0.267f, 0.004f, 0.075f});

        m.st = S(0x8A8F94, M_METAL, 0.56f, 0.0f, 0.62f);
        m.box(vec3{0.0f, 0.093f, 0.0f}, vec3{0.265f, 0.028f, 0.073f});

        m.st = S(0x7A2016, M_CARPAINT, 0.5f, 0.0f, 0.22f);
        m.roundBox(vec3{0.0f, 0.152f, 0.0f}, vec3{0.25f, 0.032f, 0.058f}, 0.014f);
        for (int iz = -1; iz <= 1; iz += 2)
            m.box(vec3{0.0f, 0.184f, iz * 0.034f}, vec3{0.19f, 0.006f, 0.007f});

        m.st = S(0x8F9499, M_METAL, 0.55f, 0.0f, 0.8f);
        for (int ix = -1; ix <= 1; ix += 2)
            for (int iz = -1; iz <= 1; iz += 2)
                m.cyl(vec3{ix * 0.205f, 0.180f, iz * 0.040f}, vec3{ix * 0.205f, 0.196f, iz * 0.040f}, 0.009f, 0.008f, 6, true);

        if (si > 0) {
            m.st = S(0x25292D, M_METAL, 0.6f, 0.0f, 0.5f);
            m.cyl(vec3{-0.22f, 0.180f, 0.0f}, vec3{-0.22f, 0.206f, 0.0f}, 0.024f, 0.022f, 10, true);
            m.st = S(0x3A3E42, M_METAL, 0.55f, 0.0f, 0.6f);
            m.box(vec3{-0.22f, 0.208f, 0.0f}, vec3{0.022f, 0.004f, 0.006f});
        }

        m.st = S(0x555A5E, M_METAL, 0.5f, 0.0f, 0.75f);
        for (int i = 0; i < 4; ++i) {
            float lx = xs[i] - XC;
            float lz = s * 0.012f;
            m.cyl(vec3{lx, 0.172f, lz}, vec3{lx, 0.198f, lz}, 0.010f, 0.009f, 6, true);
        }
        m.st = S(0xE4DED0, M_PLAIN, 0.55f, 0.0f, 0.0f);
        for (int i = 0; i < 4; ++i) {
            float lx = xs[i] - XC;
            float lz = s * 0.012f;
            m.cyl(vec3{lx, 0.196f, lz}, vec3{lx, 0.225f, lz}, 0.007f, 0.006f, 6, true);
        }

        m.X = X0;
        m.st = S(0x4C3E35, M_METAL, 0.78f, 0.0f, 0.32f);
        for (int i = 0; i < 4; ++i) {
            float jz = rng.r(-0.0012f, 0.0012f);
            float jy = rng.r(-0.001f, 0.001f);
            std::vector<vec3> p = {
                vec3{xs[i], 0.348f, s * 0.230f},
                vec3{xs[i], 0.332f + jy, s * (0.270f + jz)},
                vec3{xs[i], 0.262f - jy, s * (0.278f + jz)},
                vec3{xs[i], 0.185f, s * 0.268f}
            };
            m.tube(p, 0.016f, 6);
        }
    }

    for (int si = -1; si <= 1; si += 2) {
        float s = (float)si;
        m.st = S(0x473B33, M_METAL, 0.82f, 0.0f, 0.3f);
        m.cyl(vec3{-0.26f, 0.16f, s * 0.262f}, vec3{0.17f, 0.16f, s * 0.262f}, 0.032f, 0.032f, 10, true);
        m.st = S(0x6B625B, M_METAL, 0.6f, 0.0f, 0.55f);
        m.cyl(vec3{-0.268f, 0.16f, s * 0.262f}, vec3{-0.26f, 0.16f, s * 0.262f}, 0.036f, 0.036f, 8, true);
        m.cyl(vec3{0.17f, 0.16f, s * 0.262f}, vec3{0.178f, 0.16f, s * 0.262f}, 0.036f, 0.036f, 8, true);
        m.st = S(0x473B33, M_METAL, 0.84f, 0.0f, 0.3f);
        m.cyl(vec3{-0.225f, 0.15f, s * 0.262f}, vec3{-0.225f, 0.075f, s * 0.253f}, 0.026f, 0.026f, 6, true);
    }

    m.st = S(0x8D9296, M_METAL, 0.58f, 0.0f, 0.55f);
    m.roundBox(vec3{XC, 0.478f, 0.0f}, vec3{0.22f, 0.034f, 0.06f}, 0.018f);
    m.box(vec3{XC, 0.510f, 0.0f}, vec3{0.17f, 0.008f, 0.044f});

    m.st = S(0x92979B, M_METAL, 0.55f, 0.0f, 0.6f);
    for (int si = -1; si <= 1; si += 2) {
        float s = (float)si;
        for (int i = 0; i < 4; ++i) {
            std::vector<vec3> p = {
                vec3{xs[i], 0.480f, s * 0.045f},
                vec3{xs[i], 0.458f, s * 0.088f},
                vec3{xs[i], 0.442f, s * 0.128f}
            };
            m.tube(p, 0.021f, 6);
        }
    }

    m.st = S(0x1E1E1E, M_RUBBER, 0.8f, 0.0f, 0.0f);
    m.box(vec3{0.03f, 0.514f, 0.0f}, vec3{0.073f, 0.004f, 0.056f});
    m.st = S(0x757A7E, M_METAL, 0.52f, 0.0f, 0.72f);
    m.box(vec3{0.03f, 0.539f, 0.0f}, vec3{0.062f, 0.027f, 0.048f});
    m.st = S(0x9A9EA2, M_METAL, 0.5f, 0.0f, 0.85f);
    m.cyl(vec3{-0.02f, 0.532f, 0.050f}, vec3{0.10f, 0.532f, 0.050f}, 0.006f, 0.006f, 6, true);
    m.box(vec3{-0.015f, 0.540f, 0.050f}, vec3{0.008f, 0.018f, 0.006f});

    m.st = S(0x30343A, M_METAL, 0.55f, 0.0f, 0.5f);
    m.cyl(vec3{0.03f, 0.557f, 0.0f}, vec3{0.03f, 0.567f, 0.0f}, 0.136f, 0.136f, 16, true);
    m.st = S(0x9C8A6B, M_CLOTH, 0.9f, 0.0f, 0.0f);
    m.cyl(vec3{0.03f, 0.565f, 0.0f}, vec3{0.03f, 0.598f, 0.0f}, 0.126f, 0.126f, 16, true);
    for (int k = 0; k < 10; ++k) {
        float a = TAU * (float)k / 10.0f;
        m.X = X0 * mTrans(vec3{0.03f, 0.5815f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, a));
        m.box(vec3{0.0f, 0.0f, 0.126f}, vec3{0.004f, 0.0165f, 0.003f});
    }
    m.X = X0;
    m.st = S(0x858B90, M_METAL, 0.45f, 0.0f, 0.9f);
    m.ball(vec3{0.03f, 0.592f, 0.0f}, vec3{0.139f, 0.022f, 0.139f}, 14, 6);
    m.st = S(0x40454A, M_METAL, 0.55f, 0.0f, 0.6f);
    m.cyl(vec3{0.03f, 0.608f, 0.0f}, vec3{0.03f, 0.616f, 0.0f}, 0.009f, 0.008f, 6, true);
    m.box(vec3{0.03f, 0.615f, 0.0f}, vec3{0.022f, 0.004f, 0.007f});

    m.st = S(0x6F7478, M_METAL, 0.55f, 0.0f, 0.65f);
    m.cyl(vec3{-0.20f, 0.475f, 0.0f}, vec3{-0.20f, 0.555f, 0.0f}, 0.040f, 0.040f, 12, true);
    m.st = S(0x35241C, M_PLAIN, 0.55f, 0.0f, 0.0f);
    m.cyl(vec3{-0.20f, 0.552f, 0.0f}, vec3{-0.20f, 0.585f, 0.0f}, 0.048f, 0.046f, 14, true);
    m.st = S(0x2A2420, M_PLAIN, 0.6f, 0.0f, 0.0f);
    m.cyl(vec3{-0.20f, 0.583f, 0.0f}, vec3{-0.20f, 0.600f, 0.0f}, 0.016f, 0.012f, 8, true);
    m.st = S(0x7E8387, M_METAL, 0.5f, 0.0f, 0.8f);
    m.cyl(vec3{-0.17f, 0.530f, 0.020f}, vec3{-0.10f, 0.530f, 0.020f}, 0.016f, 0.016f, 8, true);

    m.st = S(0x484C50, M_METAL, 0.58f, 0.0f, 0.45f);
    m.box(vec3{0.247f, 0.250f, 0.0f}, vec3{0.019f, 0.114f, 0.154f});
    m.st = S(0x90959A, M_METAL, 0.5f, 0.0f, 0.85f);
    for (int iy = -1; iy <= 1; iy += 2)
        for (int iz = -1; iz <= 1; iz += 2)
            m.cyl(vec3{0.260f, 0.25f + iy * 0.085f, iz * 0.12f}, vec3{0.274f, 0.25f + iy * 0.085f, iz * 0.12f}, 0.008f, 0.007f, 6, true);

    m.st = S(0x30343A, M_METAL, 0.55f, 0.0f, 0.55f);
    m.cyl(vec3{0.245f, 0.19f, 0.0f}, vec3{0.330f, 0.19f, 0.0f}, 0.028f, 0.028f, 8, true);
    m.st = S(0x22262B, M_METAL, 0.55f, 0.0f, 0.5f);
    m.cyl(vec3{0.282f, 0.19f, 0.0f}, vec3{0.323f, 0.19f, 0.0f}, 0.075f, 0.075f, 14, true);
    for (int f = 0; f < 2; ++f) {
        float x0 = (f == 0) ? 0.286f : 0.312f;
        m.cyl(vec3{x0, 0.19f, 0.0f}, vec3{x0 + 0.007f, 0.19f, 0.0f}, 0.090f, 0.090f, 12, true);
    }
    m.st = S(0xA2A6AA, M_METAL, 0.45f, 0.0f, 0.9f);
    m.cyl(vec3{0.321f, 0.19f, 0.0f}, vec3{0.331f, 0.19f, 0.0f}, 0.012f, 0.011f, 6, true);

    m.st = S(0x55595D, M_METAL, 0.55f, 0.0f, 0.55f);
    m.cyl(vec3{0.245f, 0.375f, 0.0f}, vec3{0.292f, 0.375f, 0.0f}, 0.045f, 0.045f, 12, true);
    m.st = S(0x30343A, M_METAL, 0.55f, 0.0f, 0.55f);
    m.cyl(vec3{0.285f, 0.375f, 0.0f}, vec3{0.325f, 0.375f, 0.0f}, 0.020f, 0.020f, 8, true);
    m.st = S(0x22262B, M_METAL, 0.55f, 0.0f, 0.5f);
    m.cyl(vec3{0.282f, 0.375f, 0.0f}, vec3{0.323f, 0.375f, 0.0f}, 0.060f, 0.060f, 14, true);
    for (int f = 0; f < 2; ++f) {
        float x0 = (f == 0) ? 0.286f : 0.312f;
        m.cyl(vec3{x0, 0.375f, 0.0f}, vec3{x0 + 0.007f, 0.375f, 0.0f}, 0.075f, 0.075f, 12, true);
    }
    m.st = S(0x8D9296, M_METAL, 0.55f, 0.0f, 0.7f);
    m.cyl(vec3{0.320f, 0.375f, 0.0f}, vec3{0.346f, 0.375f, 0.0f}, 0.022f, 0.022f, 8, true);
    m.cyl(vec3{0.344f, 0.375f, 0.0f}, vec3{0.349f, 0.375f, 0.0f}, 0.015f, 0.013f, 6, true);

    m.st = S(0x2A2D30, M_METAL, 0.55f, 0.0f, 0.45f);
    for (int k = 0; k < 7; ++k) {
        float ang = TAU * (float)k / 7.0f + rng.r(-0.03f, 0.03f);
        float pitch = 0.45f + rng.r(-0.02f, 0.02f);
        m.X = X0 * mTrans(vec3{0.333f, 0.375f, 0.0f}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, ang)) * mTrans(vec3{0.0f, 0.080f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, pitch));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0025f, 0.060f, 0.026f});
    }
    m.X = X0;

    m.st = S(0x74797D, M_METAL, 0.55f, 0.0f, 0.65f);
    m.cyl(vec3{0.215f, 0.30f, 0.20f}, vec3{0.290f, 0.30f, 0.20f}, 0.054f, 0.054f, 12, true);
    m.cyl(vec3{0.205f, 0.30f, 0.20f}, vec3{0.220f, 0.30f, 0.20f}, 0.058f, 0.058f, 12, true);
    m.st = S(0x30343A, M_METAL, 0.55f, 0.0f, 0.55f);
    m.cyl(vec3{0.288f, 0.30f, 0.20f}, vec3{0.325f, 0.30f, 0.20f}, 0.017f, 0.017f, 8, true);
    m.st = S(0x22262B, M_METAL, 0.55f, 0.0f, 0.5f);
    m.cyl(vec3{0.282f, 0.30f, 0.20f}, vec3{0.323f, 0.30f, 0.20f}, 0.032f, 0.032f, 12, true);
    for (int f = 0; f < 2; ++f) {
        float x0 = (f == 0) ? 0.286f : 0.312f;
        m.cyl(vec3{x0, 0.30f, 0.20f}, vec3{x0 + 0.007f, 0.30f, 0.20f}, 0.046f, 0.046f, 12, true);
    }
    m.st = S(0x4B5054, M_METAL, 0.55f, 0.0f, 0.55f);
    m.box(vec3{0.238f, 0.292f, 0.155f}, vec3{0.020f, 0.030f, 0.022f});
    m.st = S(0x25292D, M_METAL, 0.6f, 0.0f, 0.5f);
    m.box(vec3{0.245f, 0.362f, 0.20f}, vec3{0.018f, 0.010f, 0.018f});
    m.st = S(0xA2A6AA, M_METAL, 0.45f, 0.0f, 0.9f);
    m.cyl(vec3{0.245f, 0.368f, 0.20f}, vec3{0.245f, 0.382f, 0.20f}, 0.006f, 0.004f, 6, true);

    vec2 cc[3] = {vec2{0.190f, 0.0f}, vec2{0.375f, 0.0f}, vec2{0.300f, 0.200f}};
    float rr[3] = {0.0815f, 0.0665f, 0.0385f};
    std::vector<vec2> pts;
    for (int ci = 0; ci < 3; ++ci) {
        for (int k = 0; k < 20; ++k) {
            float a = TAU * (float)k / 20.0f;
            pts.push_back(vec2{cc[ci].x + rr[ci] * std::cos(a), cc[ci].y + rr[ci] * std::sin(a)});
        }
    }
    std::sort(pts.begin(), pts.end(), [](const vec2 &a, const vec2 &b) {
        return a.x < b.x || (a.x == b.x && a.y < b.y);
    });
    auto cr2 = [](const vec2 &a, const vec2 &b, const vec2 &c) {
        return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    };
    int n = (int)pts.size();
    std::vector<vec2> h(2 * n);
    int k = 0;
    for (int i = 0; i < n; ++i) {
        while (k >= 2 && cr2(h[k - 2], h[k - 1], pts[i]) <= 0.0f) --k;
        h[k++] = pts[i];
    }
    for (int i = n - 2, t = k + 1; i >= 0; --i) {
        while (k >= t && cr2(h[k - 2], h[k - 1], pts[i]) <= 0.0f) --k;
        h[k++] = pts[i];
    }
    h.resize(k - 1);
    std::vector<vec3> belt;
    for (int i = 0; i < (int)h.size(); ++i)
        belt.push_back(vec3{0.3025f, h[i].x, h[i].y});
    belt.push_back(belt.front());
    m.st = S(0x151413, M_RUBBER, 0.82f, 0.0f, 0.0f);
    m.tube(belt, 0.007f, 6);

    m.st = S(0x1B1917, M_RUBBER, 0.78f, 0.0f, 0.0f);
    for (int si = -1; si <= 1; si += 2) {
        float s = (float)si;
        for (int kk = 0; kk < 4; ++kk) {
            float a = (si > 0 ? 0.35f : PI + 0.35f) + 0.78f * (float)kk;
            vec3 p0{-0.20f + 0.038f * std::cos(a), 0.576f, 0.038f * std::sin(a)};
            float tx = (si > 0) ? (0.13f - 0.11f * (float)kk) : (-0.20f + 0.11f * (float)kk);
            float x1 = p0.x + (tx - p0.x) * 0.25f;
            float x2 = p0.x + (tx - p0.x) * 0.68f;
            float z1 = s * (0.105f + 0.012f * (float)kk + rng.r(-0.006f, 0.006f));
            float z2 = s * (0.198f + 0.010f * (float)kk + rng.r(-0.004f, 0.004f));
            float y1 = 0.545f + rng.r(-0.004f, 0.004f);
            float y2 = 0.525f + rng.r(-0.004f, 0.004f);
            std::vector<vec3> w = {
                p0,
                vec3{x1, y1, z1},
                vec3{x2, y2, z2},
                vec3{tx, tipY, s * tipZ}
            };
            m.tube(w, 0.0055f, 6);
        }
    }

    m.X = X0;
}
static void dsGearbox(MB &m){
  if (NightMesh::append<grid_placed_dsGearbox>(m, 123u)) return;
    const float CY=0.43f;
    const mat4 X0=m.X;
    Rng rng(7341);
    auto V=[](float x,float y,float z){ return vec3{x,y,z}; };
    auto A=[&](float x){ return vec3{x,CY,0.0f}; };
    auto RP=[&](float x,float r,float t){ return V(x,CY+r*std::cos(t),r*std::sin(t)); };
    const auto castA=S(0x8b8d87,M_METAL,0.62f,0,0.55f);
    const auto castB=S(0x797c77,M_METAL,0.68f,0,0.50f);
    const auto castIn=S(0x56595b,M_METAL,0.72f,0,0.45f);
    const auto panM=S(0x2c3032,M_METAL,0.60f,0,0.52f);
    const auto boltM=S(0x8b8f90,M_METAL,0.50f,0,0.86f);
    const auto steel=S(0x64696c,M_METAL,0.52f,0,0.85f);
    const auto bright=S(0xa6aaac,M_METAL,0.46f,0,0.95f);
    const auto convM=S(0x525659,M_METAL,0.52f,0,0.80f);
    const auto darkM=S(0x151719,M_METAL,0.85f,0,0.25f);
    const auto darkP=S(0x1b1c1e,M_PLAIN,0.62f,0,0.0f);
    const auto rubber=S(0x131415,M_RUBBER,0.80f,0,0.0f);
    const auto oilM=S(0x15120e,M_PLAIN,0.45f,0,0.0f);
    const auto oil2=S(0x2a231a,M_PLAIN,0.48f,0,0.0f);
    const auto rustM=S(0x5e3a21,M_METAL,0.90f,0,0.10f);
    const auto yellow=S(0xcf9b25,M_PLAIN,0.55f,0,0.0f);
    const auto frac=S(0xb2b4b3,M_METAL,0.48f,0,0.90f);
    auto rib=[&](float x,float az,float rad,float hx,float hy,float hz,float tilt){
        m.X=X0*mTrans(V(x,CY+rad*std::cos(az),rad*std::sin(az)))
            *mQuat(qaxis(V(1,0,0),az))*mQuat(qaxis(V(0,0,1),tilt));
        m.box(V(0,0,0),V(hx,hy,hz));
    };
    m.st=castA;
    m.cyl(A(0.445f),A(0.735f),0.156f,0.235f,16,false);
    m.st=castIn;
    for(int i=0;i<16;i++){
        float t0=i*TAU/16.0f,t1=(i+1)*TAU/16.0f;
        m.quad(RP(0.585f,0.168f,t0),RP(0.735f,0.190f,t0),RP(0.735f,0.190f,t1),RP(0.585f,0.168f,t1));
    }
    m.st=castA;
    for(int i=0;i<16;i++){
        float t0=i*TAU/16.0f,t1=(i+1)*TAU/16.0f;
        m.quad(RP(0.735f,0.190f,t0),RP(0.735f,0.235f,t0),RP(0.735f,0.235f,t1),RP(0.735f,0.190f,t1));
    }
    m.st=darkM;
    m.cyl(A(0.568f),A(0.605f),0.179f,0.179f,10,true);
    m.st=convM;
    m.ball(V(0.660f,CY,0),V(0.057f,0.136f,0.136f),12,5);
    m.st=bright;
    m.cyl(A(0.712f),A(0.742f),0.026f,0.026f,10,true);
    for(int i=0;i<6;i++){
        float a=0.3f+i*TAU/6.0f;
        m.box(V(0.700f,CY+0.105f*std::cos(a),0.105f*std::sin(a)),V(0.008f,0.011f,0.011f));
    }
    m.st=castA;
    for(int i=0;i<6;i++){
        float az=-1.55f+i*0.62f+rng.r(-0.025f,0.025f);
        rib(0.585f+rng.r(-0.007f,0.007f),az,0.193f+rng.r(-0.001f,0.001f),0.115f,0.012f,0.018f,0.266f);
    }
    m.X=X0;
    m.st=boltM;
    for(int i=0;i<8;i++){
        float a=0.19f+i*TAU/8.0f+rng.r(-0.018f,0.018f);
        float rr=0.213f+rng.r(-0.0012f,0.0012f);
        m.cyl(V(0.733f,CY+rr*std::cos(a),rr*std::sin(a)),V(0.749f,CY+rr*std::cos(a),rr*std::sin(a)),0.0105f,0.0105f,6,true);
    }
    const float tiltB=-std::atan(0.079f/0.29f);
    m.st=panM;
    m.X=X0*mTrans(V(0.585f,0.2335f,0.0f))*mQuat(qaxis(V(0,0,1),tiltB));
    m.box(V(0,0,0),V(0.082f,0.006f,0.074f));
    m.st=boltM;
    m.cyl(V(0.052f,-0.004f,0.048f),V(0.052f,-0.021f,0.048f),0.008f,0.008f,6,true);
    m.cyl(V(-0.052f,-0.004f,-0.048f),V(-0.052f,-0.021f,-0.048f),0.008f,0.008f,6,true);
    m.X=X0;
    m.st=castB;
    m.cyl(A(0.13f),A(0.475f),0.185f,0.178f,16,true);
    m.cyl(A(-0.10f),A(0.135f),0.176f,0.183f,16,false);
    m.cyl(A(-0.27f),A(-0.095f),0.104f,0.172f,14,false);
    m.cyl(A(-0.45f),A(-0.26f),0.070f,0.108f,12,false);
    m.cyl(A(-0.30f),A(-0.272f),0.118f,0.118f,10,true);
    float af[4]={-1.15f,-0.45f,0.45f,1.15f};
    for(int i=0;i<4;i++){
        float az=af[i]+rng.r(-0.02f,0.02f);
        rib(0.30f+rng.r(-0.006f,0.006f),az,0.184f+rng.r(-0.001f,0.001f),0.150f,0.012f,0.018f,0.0f);
    }
    float ar[5]={-1.25f,-0.62f,0.0f,0.62f,1.25f};
    for(int i=0;i<5;i++){
        float az=ar[i]+rng.r(-0.02f,0.02f);
        rib(-0.1825f+rng.r(-0.005f,0.005f),az,0.140f,0.088f,0.012f,0.018f,0.370f);
    }
    float at[3]={-1.05f,0.0f,1.05f};
    for(int i=0;i<3;i++){
        float az=at[i]+rng.r(-0.02f,0.02f);
        rib(-0.355f+rng.r(-0.004f,0.004f),az,0.091f,0.080f,0.010f,0.016f,0.197f);
    }
    m.X=X0;
    m.st=boltM;
    for(int i=0;i<4;i++){
        float a=0.8f+i*TAU/4.0f;
        m.cyl(V(-0.316f,CY+0.104f*std::cos(a),0.104f*std::sin(a)),V(-0.299f,CY+0.104f*std::cos(a),0.104f*std::sin(a)),0.009f,0.009f,6,true);
    }
    m.st=castB;
    m.cyl(V(0.185f,0.596f,0.0f),V(0.185f,0.646f,0.0f),0.028f,0.028f,8,true);
    m.st=darkP;
    m.box(V(0.185f,0.654f,0.0f),V(0.019f,0.016f,0.023f));
    m.st=steel;
    m.cyl(V(0.29f,0.586f,0.075f),V(0.29f,0.618f,0.075f),0.015f,0.015f,6,true);
    std::vector<vec3> dt={V(0.29f,0.59f,0.075f),V(0.270f,0.70f,0.09f),V(0.182f,0.744f,0.104f)};
    m.tube(dt,0.008f,6);
    m.st=yellow;
    const vec3 RC=V(0.145f,0.742f,0.104f);
    for(int i=0;i<8;i++){
        float t0=i*TAU/8.0f,t1=(i+1)*TAU/8.0f;
        vec3 q0=V(RC.x+0.014f*std::cos(t0),RC.y+0.014f*std::sin(t0),RC.z);
        vec3 q1=V(RC.x+0.032f*std::cos(t0),RC.y+0.032f*std::sin(t0),RC.z);
        vec3 q2=V(RC.x+0.032f*std::cos(t1),RC.y+0.032f*std::sin(t1),RC.z);
        vec3 q3=V(RC.x+0.014f*std::cos(t1),RC.y+0.014f*std::sin(t1),RC.z);
        m.quad(q0,q1,q2,q3);
        m.quad(q3,q2,q1,q0);
    }
    m.st=castB;
    m.roundBox(V(0.085f,0.283f,0.0f),V(0.275f,0.013f,0.14f),0.010f);
    m.st=panM;
    const vec3 T0=V(-0.17f,0.281f,-0.125f),T1=V(0.34f,0.281f,-0.125f),T2=V(0.34f,0.281f,0.125f),T3=V(-0.17f,0.281f,0.125f);
    const vec3 B0=V(-0.085f,0.132f,-0.085f),B1=V(0.255f,0.132f,-0.085f),B2=V(0.255f,0.132f,0.085f),B3=V(-0.085f,0.132f,0.085f);
    m.quad(T0,T1,B1,B0);
    m.quad(T2,T3,B3,B2);
    m.quad(T1,T2,B2,B1);
    m.quad(T3,T0,B0,B3);
    m.quad(B0,B1,B2,B3);
    for(int i=-1;i<=1;i++) m.box(V(0.085f,0.128f,i*0.050f),V(0.155f,0.006f,0.012f));
    m.X=X0*mTrans(V(0.075f,0.2065f,-0.105f))*mQuat(qaxis(V(1,0,0),PI-0.26f));
    m.box(V(0,0,0),V(0.12f,0.020f,0.008f));
    m.X=X0*mTrans(V(0.075f,0.2065f,0.105f))*mQuat(qaxis(V(1,0,0),0.26f));
    m.box(V(0,0,0),V(0.12f,0.020f,0.008f));
    m.X=X0;
    m.st=boltM;
    float px[3]={-0.11f,0.085f,0.28f};
    for(int s=-1;s<=1;s+=2) for(int i=0;i<3;i++){
        float x=px[i]+rng.r(-0.002f,0.002f);
        float z=s*(0.129f+rng.r(-0.001f,0.001f));
        m.cyl(V(x,0.292f,z),V(x,0.307f,z),0.009f,0.009f,6,true);
    }
    m.st=steel;
    m.cyl(V(0.21f,0.112f,0.0f),V(0.21f,0.137f,0.0f),0.017f,0.017f,6,true);
    m.st=oilM;
    m.box(V(0.050f,0.131f,0.020f),V(0.075f,0.003f,0.045f));
    m.box(V(0.205f,0.131f,-0.005f),V(0.030f,0.003f,0.032f));
    m.st=rustM;
    m.box(V(-0.055f,0.131f,-0.035f),V(0.024f,0.003f,0.030f));
    m.box(V(0.160f,0.131f,0.055f),V(0.030f,0.003f,0.022f));
    m.st=oil2;
    rib(-0.355f,2.85f,0.089f,0.075f,0.0025f,0.018f,0.197f);
    m.X=X0;
    m.st=castB;
    m.cyl(V(-0.482f,CY,0),V(-0.436f,CY,0),0.060f,0.076f,10,true);
    m.st=rubber;
    m.cyl(V(-0.495f,CY,0),V(-0.470f,CY,0),0.046f,0.046f,8,true);
    m.st=oilM;
    m.cyl(V(-0.506f,CY,0),V(-0.492f,CY,0),0.028f,0.028f,8,true);
    m.st=steel;
    m.cyl(V(-0.49f,CY,0),V(-0.555f,CY,0),0.023f,0.023f,10,false);
    m.cyl(V(-0.540f,CY,0),V(-0.602f,CY,0),0.0235f,0.029f,8,false);
    m.cyl(V(-0.580f,CY,0),V(-0.612f,CY,0),0.036f,0.036f,8,true);
    m.roundBox(V(-0.620f,CY,0),V(0.016f,0.034f,0.048f),0.009f);
    m.box(V(-0.678f,CY,0),V(0.011f,0.033f,0.048f));
    m.box(V(-0.641f,CY,-0.036f),V(0.023f,0.031f,0.008f));
    m.box(V(-0.641f,CY,0.036f),V(0.023f,0.031f,0.008f));
    m.box(V(-0.662f,CY-0.030f,0.0f),V(0.020f,0.014f,0.026f));
    m.st=bright;
    m.cyl(V(-0.646f,CY,-0.042f),V(-0.646f,CY,0.042f),0.010f,0.010f,8,false);
    m.cyl(V(-0.646f,0.392f,0.0f),V(-0.646f,0.472f,0.0f),0.010f,0.010f,8,true);
    m.st=steel;
    m.box(V(-0.670f,0.457f,0.0f),V(0.011f,0.008f,0.023f));
    std::vector<vec3> tp={V(-0.692f,0.430f,0.0f),V(-0.708f,0.408f,0.018f),V(-0.713f,0.376f,0.032f),V(-0.704f,0.344f,0.040f)};
    m.tube(tp,0.028f,8);
    m.st=frac;
    vec3 pe=tp[3];
    vec3 de=norm(tp[3]-tp[2]);
    vec3 ue=norm(cross(de,V(0,0,1)));
    vec3 ve=cross(de,ue);
    for(int k=0;k<3;k++){
        float t=-0.5f+k*1.05f+rng.r(-0.12f,0.12f);
        float t2=t+0.42f+rng.r(-0.06f,0.06f);
        vec3 b0=pe+ue*(0.021f*std::cos(t))+ve*(0.021f*std::sin(t))-de*0.004f;
        vec3 b1=pe+ue*(0.021f*std::cos(t2))+ve*(0.021f*std::sin(t2))-de*0.004f;
        float rr=0.026f+rng.r(0.0f,0.010f);
        float ln=0.016f+rng.r(0.0f,0.016f);
        vec3 c0=pe+de*ln+ue*(rr*std::cos(t+0.08f))+ve*(rr*std::sin(t+0.08f));
        vec3 c1=pe+de*(ln*0.75f)+ue*(rr*0.82f*std::cos(t2+0.05f))+ve*(rr*0.82f*std::sin(t2+0.05f));
        m.quad(b0,b1,c1,c0);
        m.quad(c0,c1,b1,b0);
    }
    m.quad(V(-0.662f,0.450f,-0.016f),V(-0.662f,0.463f,-0.012f),V(-0.659f,0.469f,-0.002f),V(-0.661f,0.454f,-0.007f));
    m.quad(V(-0.661f,0.454f,-0.007f),V(-0.659f,0.469f,-0.002f),V(-0.662f,0.463f,-0.012f),V(-0.662f,0.450f,-0.016f));
    m.quad(V(-0.662f,0.451f,0.013f),V(-0.662f,0.463f,0.017f),V(-0.659f,0.467f,0.024f),V(-0.661f,0.452f,0.022f));
    m.quad(V(-0.661f,0.452f,0.022f),V(-0.659f,0.467f,0.024f),V(-0.662f,0.463f,0.017f),V(-0.662f,0.451f,0.013f));
    m.st=oilM;
    auto drip=[&](vec3 p,float len,float r0,float r1){
        m.cyl(p,V(p.x+rng.r(-0.0015f,0.0015f),p.y-len,p.z+rng.r(-0.0015f,0.0015f)),r0,r1,5,true);
    };
    drip(V(0.21f,0.114f,0.0f),0.040f,0.006f,0.0018f);
    drip(V(0.085f,0.274f,-0.132f),0.036f,0.0048f,0.0015f);
    drip(V(-0.484f,0.386f,0.0f),0.036f,0.005f,0.0015f);
    drip(V(-0.665f,0.392f,0.008f),0.030f,0.0045f,0.0012f);
    m.X=X0;
}
static void dsAxle(MB &m) {
  if (NightMesh::append<grid_placed_dsAxle>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(123);

    m.st = S(0x5A3C2A, M_METAL, 0.86f + r.r(-0.03f, 0.03f), 0.0f, 0.22f);
    m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{0.195f, 0.185f, 0.175f}, 14, 8);

    m.st = S(0x493125, M_METAL, 0.88f + r.r(-0.03f, 0.03f), 0.0f, 0.18f);
    m.cyl(vec3{-0.115f, 0.0f, 0.0f}, vec3{-0.175f, 0.0f, 0.0f}, 0.142f, 0.156f, 14, true);
    m.cyl(vec3{-0.175f, 0.0f, 0.0f}, vec3{-0.205f, 0.0f, 0.0f}, 0.150f, 0.132f, 12, true);
    m.cyl(vec3{-0.205f, 0.0f, 0.0f}, vec3{-0.228f, 0.0f, 0.0f}, 0.066f, 0.052f, 6, true);

    m.st = S(0x4A3024, M_METAL, 0.90f + r.r(-0.02f, 0.02f), 0.0f, 0.15f);
    for (int i = 0; i < 4; ++i) {
        float a = static_cast<float>(i) * PI * 0.25f + r.r(-0.07f, 0.07f);
        m.X = X0 * mTrans(vec3{-0.209f, 0.0f, 0.0f}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, a));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.009f, 0.101f, 0.009f});
    }
    m.X = X0;

    m.st = S(0x6B4B33, M_METAL, 0.92f + r.r(-0.02f, 0.02f), 0.0f, 0.25f);
    for (int i = 0; i < 6; ++i) {
        float a = static_cast<float>(i) * TAU / 6.0f + r.r(-0.06f, 0.06f);
        m.box(vec3{-0.180f, std::cos(a) * 0.145f, std::sin(a) * 0.145f}, vec3{0.011f, 0.010f, 0.010f});
    }

    m.st = S(0x3D3028, M_METAL, 0.78f, 0.0f, 0.40f);
    m.cyl(vec3{-0.225f, 0.0f, 0.0f}, vec3{-0.246f, 0.0f, 0.0f}, 0.026f, 0.023f, 5, true);

    m.st = S(0x543828, M_METAL, 0.85f + r.r(-0.02f, 0.02f), 0.0f, 0.28f);
    m.cyl(vec3{0.100f, 0.0f, 0.0f}, vec3{0.190f, 0.0f, 0.0f}, 0.108f, 0.080f, 12, true);
    m.cyl(vec3{0.190f, 0.0f, 0.0f}, vec3{0.265f, 0.0f, 0.0f}, 0.070f, 0.060f, 10, true);
    m.cyl(vec3{0.265f, 0.0f, 0.0f}, vec3{0.295f, 0.0f, 0.0f}, 0.092f, 0.084f, 10, true);

    m.st = S(0x654832, M_METAL, 0.90f, 0.0f, 0.25f);
    for (int i = 0; i < 4; ++i) {
        float a = static_cast<float>(i) * PI * 0.5f + PI * 0.25f + r.r(-0.05f, 0.05f);
        m.box(vec3{0.291f, std::cos(a) * 0.060f, std::sin(a) * 0.060f}, vec3{0.010f, 0.010f, 0.010f});
    }

    for (int i = 0; i < 2; ++i) {
        float s = (i == 0) ? -1.0f : 1.0f;
        m.st = S(0x4E3425, M_METAL, 0.86f + r.r(-0.03f, 0.03f), 0.0f, 0.25f);
        m.cyl(vec3{0.0f, 0.0f, s * 0.115f}, vec3{0.0f, 0.0f, s * 0.625f}, 0.066f, 0.055f, 10, false);
        m.st = S(0x593B28, M_METAL, 0.88f, 0.0f, 0.20f);
        m.cyl(vec3{0.0f, 0.0f, s * 0.152f}, vec3{0.0f, 0.0f, s * 0.202f}, 0.082f, 0.074f, 8, true);
        m.st = S(0x3F2D24, M_METAL, 0.90f, 0.0f, 0.30f);
        m.cyl(vec3{0.0f, 0.0f, s * 0.212f}, vec3{0.0f, 0.0f, s * 0.228f}, 0.072f, 0.070f, 6, false);
    }

    for (int i = 0; i < 2; ++i) {
        float s = (i == 0) ? -1.0f : 1.0f;
        m.st = S(0x4D3A2F, M_METAL, 0.82f + r.r(-0.02f, 0.02f), 0.0f, 0.30f);
        m.cyl(vec3{0.0f, 0.0f, s * 0.590f}, vec3{0.0f, 0.0f, s * 0.622f}, 0.178f, 0.170f, 8, true);
        m.st = S(0x43342D, M_METAL, 0.72f + r.r(-0.02f, 0.02f), 0.0f, 0.45f);
        m.cyl(vec3{0.0f, 0.0f, s * 0.622f}, vec3{0.0f, 0.0f, s * 0.742f}, 0.166f, 0.154f, 16, true);
        m.st = S(0x3A2E27, M_METAL, 0.80f, 0.0f, 0.40f);
        m.cyl(vec3{0.0f, 0.0f, s * 0.735f}, vec3{0.0f, 0.0f, s * 0.750f}, 0.058f, 0.046f, 8, true);
        m.st = S(0x6E4E35, M_METAL, 0.92f, 0.0f, 0.20f);
        for (int j = 0; j < 5; ++j) {
            float a = static_cast<float>(j) * TAU / 5.0f + r.r(-0.04f, 0.04f);
            m.box(vec3{std::cos(a) * 0.087f, std::sin(a) * 0.087f, s * 0.741f}, vec3{0.009f, 0.009f, 0.009f});
        }
    }

    for (int i = 0; i < 2; ++i) {
        float s = (i == 0) ? -1.0f : 1.0f;
        m.st = S(0x4A3325, M_METAL, 0.88f, 0.0f, 0.20f);
        m.cyl(vec3{0.012f, 0.048f, s * 0.365f}, vec3{0.012f, 0.078f, s * 0.365f}, 0.088f, 0.074f, 6, true);
        std::vector<vec3> pts;
        pts.reserve(28);
        float a0 = r.r(0.0f, TAU);
        for (int j = 0; j < 28; ++j) {
            float t = static_cast<float>(j) / 27.0f;
            float a = a0 + t * 3.0f * TAU;
            pts.push_back(vec3{0.012f + std::cos(a) * 0.058f, 0.084f + t * 0.340f, s * 0.365f + std::sin(a) * 0.058f});
        }
        m.st = S(0x5A3D2A, M_METAL, 0.90f + r.r(-0.03f, 0.03f), 0.0f, 0.18f);
        m.tube(pts, 0.011f, 5);
    }

    for (int i = 0; i < 2; ++i) {
        float s = (i == 0) ? -1.0f : 1.0f;
        m.st = S(0x4B3527, M_METAL, 0.88f, 0.0f, 0.25f);
        m.cyl(vec3{0.0f, 0.0f, s * 0.460f}, vec3{0.0f, 0.0f, s * 0.516f}, 0.070f, 0.070f, 6, true);

        m.st = S(0x2D2B28, M_METAL, 0.65f, 0.0f, 0.55f);
        m.cyl(vec3{-0.086f, 0.012f, s * 0.462f}, vec3{-0.086f, 0.012f, s * 0.526f}, 0.026f, 0.026f, 6, true);

        vec3 B{-0.092f, 0.035f, s * 0.489f};
        vec3 T{-0.108f, 0.315f, s * 0.478f};
        vec3 D = T - B;
        m.cyl(B, T, 0.030f, 0.030f, 8, true);

        m.st = S(0x28211D, M_RUBBER, 0.90f, 0.0f, 0.0f);
        m.cyl(B + D * 0.56f, B + D * 0.80f, 0.043f, 0.038f, 6, false);
        m.cyl(B + D * 0.76f, B + D * 0.97f, 0.037f, 0.034f, 6, false);

        m.st = S(0xC8CDD4, M_METAL, 0.28f, 0.0f, 0.95f);
        vec3 U{-0.118f, 0.465f, s * 0.470f};
        m.cyl(B + D * 0.92f, U, 0.010f, 0.010f, 5, false);

        m.st = S(0x322E2A, M_METAL, 0.68f, 0.0f, 0.45f);
        m.cyl(vec3{-0.118f, 0.470f, s * 0.440f}, vec3{-0.118f, 0.470f, s * 0.500f}, 0.026f, 0.026f, 6, true);
    }

    m.st = S(0x3E2E25, M_METAL, 0.84f + r.r(-0.02f, 0.02f), 0.0f, 0.35f);
    std::vector<vec3> bar{
        vec3{-0.046f, 0.022f, -0.558f},
        vec3{-0.088f, -0.020f, -0.515f},
        vec3{-0.120f, -0.078f, -0.450f},
        vec3{-0.136f, -0.096f, -0.300f},
        vec3{-0.138f, -0.100f, 0.000f},
        vec3{-0.136f, -0.096f, 0.300f},
        vec3{-0.120f, -0.078f, 0.450f},
        vec3{-0.088f, -0.020f, 0.515f},
        vec3{-0.046f, 0.022f, 0.558f}
    };
    m.tube(bar, 0.016f, 5);

    m.st = S(0x4A3628, M_METAL, 0.88f, 0.0f, 0.22f);
    for (int i = 0; i < 2; ++i) {
        float s = (i == 0) ? -1.0f : 1.0f;
        m.cyl(vec3{0.0f, 0.0f, s * 0.533f}, vec3{0.0f, 0.0f, s * 0.583f}, 0.068f, 0.068f, 6, true);
    }

    m.st = S(0x2A2622, M_RUBBER, 0.88f, 0.0f, 0.0f);
    for (int i = 0; i < 2; ++i) {
        float s = (i == 0) ? -1.0f : 1.0f;
        m.cyl(vec3{-0.138f, -0.100f, s * 0.255f}, vec3{-0.138f, -0.100f, s * 0.305f}, 0.028f, 0.028f, 6, true);
    }

    m.st = S(0x4A3628, M_METAL, 0.88f, 0.0f, 0.22f);
    for (int i = 0; i < 2; ++i) {
        float s = (i == 0) ? -1.0f : 1.0f;
        m.box(vec3{-0.100f, -0.058f, s * 0.280f}, vec3{0.046f, 0.055f, 0.025f});
    }

    m.st = S(0x4C382A, M_METAL, 0.85f, 0.0f, 0.30f);
    m.box(vec3{-0.197f, 0.060f, 0.0f}, vec3{0.022f, 0.024f, 0.030f});

    for (int i = 0; i < 2; ++i) {
        float s = (i == 0) ? -1.0f : 1.0f;
        std::vector<vec3> bp{
            vec3{-0.192f, 0.060f, 0.0f},
            vec3{-0.062f, 0.066f, s * 0.200f},
            vec3{-0.060f, 0.064f, s * 0.440f},
            vec3{-0.032f, 0.102f, s * 0.602f}
        };
        m.st = S(0x3B302A, M_METAL, 0.78f, 0.0f, 0.40f);
        m.tube(bp, 0.0065f, 4);
        m.st = S(0x463326, M_METAL, 0.90f, 0.0f, 0.20f);
        m.box(vec3{-0.060f, 0.058f, s * 0.255f}, vec3{0.022f, 0.030f, 0.016f});
    }

    m.X = X0;
}
static void dsExhaust(MB &m)
{
  if (NightMesh::append<grid_placed_dsExhaust>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(0xE0A057);
    const vec3 Z{0.0f, 0.0f, 1.0f};

    const auto fRust = S(0x60442f, M_METAL, 0.80f, 0.0f, 0.38f);
    const auto fDark = S(0x35261d, M_METAL, 0.86f, 0.0f, 0.30f);
    const auto fRustOre = S(0x8a4e2c, M_ROCK, 0.95f, 0.0f, 0.04f);
    const auto fRustDk = S(0x41291d, M_ROCK, 0.97f, 0.0f, 0.02f);
    const auto fSteel = S(0x686b69, M_METAL, 0.68f, 0.0f, 0.55f);
    const auto fCat = S(0x8a877e, M_METAL, 0.62f, 0.0f, 0.58f);
    const auto fShield = S(0xa19c90, M_METAL, 0.56f, 0.0f, 0.42f);
    const auto fMuff = S(0x6a5745, M_METAL, 0.78f, 0.0f, 0.36f);
    const auto fRubber = S(0x161514, M_RUBBER, 0.93f, 0.0f, 0.0f);
    const auto fTip = S(0x8b8d88, M_METAL, 0.52f, 0.0f, 0.72f);
    const auto fSoot = S(0x0d0b0a, M_PLAIN, 0.98f, 0.0f, 0.0f);

    m.st = fRust;
    m.cyl(vec3{-1.190f, 0.075f, -0.085f}, vec3{-1.150f, 0.075f, -0.085f}, 0.074f, 0.076f, 10, true);

    m.st = fDark;
    m.cyl(vec3{-1.196f, 0.050f, -0.035f}, vec3{-1.180f, 0.050f, -0.035f}, 0.011f, 0.011f, 6, true);
    m.cyl(vec3{-1.196f, 0.050f, -0.135f}, vec3{-1.180f, 0.050f, -0.135f}, 0.011f, 0.011f, 6, true);

    m.st = fRustOre;
    m.X = X0 * mTrans(vec3{-1.174f, 0.151f, -0.085f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, 0.42f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.010f, 0.020f, 0.022f});
    m.X = X0;

    std::vector<vec3> fp{
        vec3{-1.160f, 0.075f, -0.085f},
        vec3{-1.065f, 0.069f, -0.052f},
        vec3{-0.965f, 0.083f, 0.006f},
        vec3{-0.840f, 0.082f, 0.0f}
    };
    m.st = fRust;
    m.tube(fp, 0.045f, 10);

    const float CY = 0.138f;
    const float CR = 0.130f;

    m.st = fCat;
    m.cyl(vec3{-0.860f, 0.082f, 0.0f}, vec3{-0.735f, CY, 0.0f}, 0.048f, CR, 10, true);
    m.cyl(vec3{-0.735f, CY, 0.0f}, vec3{-0.315f, CY, 0.0f}, CR, CR, 12, true);
    m.cyl(vec3{-0.315f, CY, 0.0f}, vec3{-0.205f, 0.110f, 0.0f}, CR, 0.049f, 10, true);

    m.st = fRustOre;
    float ribA = -0.650f + r.r(-0.008f, 0.008f);
    float ribB = -0.410f + r.r(-0.008f, 0.008f);
    m.cyl(vec3{ribA - 0.010f, CY, 0.0f}, vec3{ribA + 0.010f, CY, 0.0f}, 0.137f, 0.137f, 8, true);
    m.cyl(vec3{ribB - 0.010f, CY, 0.0f}, vec3{ribB + 0.010f, CY, 0.0f}, 0.137f, 0.137f, 8, true);

    m.st = fShield;
    const float shx[3] = {-0.700f, -0.535f, -0.370f};
    const float sha[4] = {-0.850f, -0.283f, 0.283f, 0.850f};
    auto shp = [&](float x, float th) {
        return vec3{x, CY + 0.134f * std::cos(th), 0.134f * std::sin(th)};
    };
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 3; ++j)
            m.quad(shp(shx[i], sha[j]), shp(shx[i], sha[j + 1]), shp(shx[i + 1], sha[j + 1]), shp(shx[i + 1], sha[j]));

    m.st = fDark;
    float bth = 1.35f;
    vec3 bn{0.0f, std::cos(bth), std::sin(bth)};
    vec3 bp{-0.680f, CY + CR * bn.y, CR * bn.z};
    m.cyl(bp - bn * 0.010f, bp + bn * 0.060f, 0.018f, 0.018f, 8, false);
    m.st = fRustOre;
    m.cyl(bp + bn * 0.045f, bp + bn * 0.068f, 0.028f, 0.028f, 6, true);

    auto cP = [&](float x, float th) {
        const float rr = CR + 0.0015f;
        return vec3{x, CY + rr * std::cos(th), rr * std::sin(th)};
    };
    auto catPatch = [&](float x, float th, float hx, float ht) {
        hx *= r.r(0.90f, 1.10f);
        ht *= r.r(0.90f, 1.10f);
        vec3 a = cP(x - hx, th - ht);
        vec3 b = cP(x + hx, th - ht);
        vec3 c = cP(x + hx, th + ht);
        vec3 d = cP(x - hx, th + ht);
        m.quad(a, b, c, d);
        m.quad(d, c, b, a);
    };
    m.st = fRustDk;
    catPatch(-0.590f, 2.15f, 0.045f, 0.18f);
    catPatch(-0.500f, -2.10f, 0.040f, 0.16f);

    m.st = fSteel;
    m.tube(std::vector<vec3>{
        vec3{-0.245f, 0.111f, 0.0f},
        vec3{-0.145f, 0.131f, 0.030f},
        vec3{-0.065f, 0.153f, 0.0f}
    }, 0.046f, 8);

    const vec3 C{0.150f, 0.153f, 0.0f};
    const vec3 A{0.340f, 0.150f, 0.215f};
    m.st = fMuff;
    m.ball(C, A, 16, 8);

    float b1 = -0.170f + r.r(-0.006f, 0.006f);
    float b2 = 0.170f + r.r(-0.006f, 0.006f);
    auto ovalBand = [&](float off) {
        const int N = 10;
        float dx = off / A.x;
        float s = std::sqrt(std::max(0.0f, 1.0f - dx * dx));
        float ry = A.y * s + 0.003f;
        float rz = A.z * s + 0.003f;
        std::vector<vec3> p;
        p.reserve(N + 1);
        for (int i = 0; i <= N; ++i) {
            float a = TAU * float(i) / float(N);
            p.push_back(vec3{C.x + off, C.y + ry * std::cos(a), C.z + rz * std::sin(a)});
        }
        m.tube(p, 0.006f, 4);
    };
    m.st = fRustOre;
    ovalBand(b1);
    ovalBand(b2);

    m.st = fDark;
    auto buckleAt = [&](float off) {
        float dx = off / A.x;
        float s = std::sqrt(std::max(0.0f, 1.0f - dx * dx));
        float yb = C.y + A.y * s + 0.011f;
        m.box(vec3{C.x + off, yb, C.z}, vec3{0.018f, 0.011f, 0.026f});
    };
    buckleAt(b1);
    buckleAt(b2);

    auto surfM = [&](float x, float th, float off) {
        float dx = (x - C.x) / A.x;
        float s = std::sqrt(std::max(0.0f, 1.0f - dx * dx));
        return vec3{x, C.y + (A.y * s + off) * std::cos(th), C.z + (A.z * s + off) * std::sin(th)};
    };
    auto rustM = [&](float x, float th, float hx, float ht) {
        hx *= r.r(0.88f, 1.12f);
        ht *= r.r(0.88f, 1.12f);
        vec3 a = surfM(x - hx, th - ht, 0.0015f);
        vec3 b = surfM(x + hx, th - ht, 0.0015f);
        vec3 c = surfM(x + hx, th + ht, 0.0015f);
        vec3 d = surfM(x - hx, th + ht, 0.0015f);
        m.quad(a, b, c, d);
        m.quad(d, c, b, a);
    };
    m.st = fRustDk;
    rustM(0.020f, 0.35f, 0.050f, 0.20f);
    rustM(-0.080f, 2.35f, 0.052f, 0.22f);
    m.st = fRustOre;
    rustM(0.280f, 1.25f, 0.042f, 0.18f);
    rustM(0.110f, -2.15f, 0.048f, 0.20f);
    m.st = fRustDk;
    rustM(-0.100f, 0.10f, 0.045f, 0.17f);
    rustM(0.360f, -1.15f, 0.040f, 0.16f);

    std::vector<vec3> tp{
        vec3{0.390f, 0.152f, 0.0f},
        vec3{0.550f, 0.125f, -0.018f},
        vec3{0.655f, 0.065f, -0.036f},
        vec3{0.880f, 0.057f, -0.036f},
        vec3{1.020f, 0.061f, -0.005f},
        vec3{1.150f, 0.066f, 0.055f}
    };
    m.st = fSteel;
    m.tube(tp, 0.046f, 10);

    vec3 td0 = norm(tp[1] - tp[0]);
    vec3 pc = lerp(tp[0], tp[1], 0.50f);
    m.st = fDark;
    m.cyl(pc - td0 * 0.035f, pc + td0 * 0.035f, 0.057f, 0.055f, 8, true);

    vec3 td = norm(tp[5] - tp[4]);
    m.st = fTip;
    m.cyl(tp[5] - td * 0.095f, tp[5] + td * 0.025f, 0.050f, 0.052f, 10, true);
    m.st = fSoot;
    m.cyl(tp[5] + td * 0.020f, tp[5] + td * 0.027f, 0.041f, 0.041f, 8, true);

    vec3 dA = norm(fp[2] - fp[1]);
    vec3 cA = lerp(fp[1], fp[2], 0.42f);
    m.st = fDark;
    m.cyl(cA - dA * 0.013f, cA + dA * 0.013f, 0.053f, 0.053f, 8, true);
    vec3 RA = cA + vec3{-0.020f, 0.145f, 0.110f};
    std::vector<vec3> hA{
        cA + vec3{0.0f, 0.045f, 0.0f},
        RA + vec3{0.0f, 0.0f, -0.044f},
        RA + vec3{0.0f, 0.0f, 0.044f},
        RA + vec3{0.030f, 0.065f, 0.064f}
    };
    m.st = fSteel;
    m.tube(hA, 0.009f, 5);
    m.st = fRubber;
    m.cyl(RA - Z * 0.032f, RA + Z * 0.032f, 0.031f, 0.031f, 10, true);

    vec3 dB = norm(tp[4] - tp[3]);
    vec3 cB = lerp(tp[3], tp[4], 0.42f);
    m.st = fDark;
    m.cyl(cB - dB * 0.013f, cB + dB * 0.013f, 0.053f, 0.053f, 8, true);
    vec3 RB = cB + vec3{-0.015f, 0.145f, 0.108f};
    std::vector<vec3> hB{
        cB + vec3{0.0f, 0.045f, 0.0f},
        RB + vec3{0.0f, 0.0f, -0.044f},
        RB + vec3{0.0f, 0.0f, 0.044f},
        RB + vec3{0.028f, 0.062f, 0.063f}
    };
    m.st = fSteel;
    m.tube(hB, 0.009f, 5);
    m.st = fRubber;
    m.cyl(RB - Z * 0.032f, RB + Z * 0.032f, 0.031f, 0.031f, 10, true);

    m.X = X0;
}
static void dsCarSeat(MB &m, unsigned cloth)
{
  if (NightMesh::append<grid_placed_dsCarSeat>(m, 123u, cloth)) return;
    const mat4 X0 = m.X;
    Rng r(7331);
    auto dk = [](unsigned c, int f) -> unsigned {
        unsigned R = (((c >> 16) & 255u) * (unsigned)f) / 100u;
        unsigned G = (((c >> 8) & 255u) * (unsigned)f) / 100u;
        unsigned B = ((c & 255u) * (unsigned)f) / 100u;
        return (R << 16) | (G << 8) | B;
    };
    const unsigned clothD = dk(cloth, 68);
    const unsigned clothF = dk(cloth, 82);

    m.st = S(0x2f3236, M_METAL, 0.58f, 0.0f, 0.55f);
    m.box(vec3{0.03f, 0.225f, 0.0f}, vec3{0.235f, 0.06f, 0.18f});

    m.st = S(0x24262a, M_PLAIN, 0.7f);
    for (int s = -1; s <= 1; s += 2)
        m.roundBox(vec3{0.06f, 0.275f, 0.195f * s}, vec3{0.21f, 0.038f, 0.027f}, 0.012f);
    m.box(vec3{0.252f, 0.275f, 0.0f}, vec3{0.028f, 0.038f, 0.165f});

    m.st = S(0x18191b, M_RUBBER, 0.82f);
    m.box(vec3{0.285f, 0.298f, 0.0f}, vec3{0.007f, 0.03f, 0.13f});

    m.st = S(0x70757b, M_METAL, 0.52f, 0.0f, 0.72f);
    for (int s = -1; s <= 1; s += 2)
        m.roundBox(vec3{0.0f, 0.031f, 0.155f * s}, vec3{0.265f, 0.031f, 0.016f}, 0.006f);

    m.st = S(0x3a3d41, M_METAL, 0.6f, 0.0f, 0.5f);
    m.box(vec3{-0.23f, 0.034f, 0.0f}, vec3{0.022f, 0.02f, 0.145f});
    m.box(vec3{0.23f, 0.034f, 0.0f}, vec3{0.022f, 0.02f, 0.145f});

    m.st = S(0x303337, M_METAL, 0.58f, 0.0f, 0.6f);
    for (int s = -1; s <= 1; s += 2)
        for (int t = -1; t <= 1; t += 2)
            m.box(vec3{0.165f * t, 0.115f, 0.155f * s}, vec3{0.028f, 0.056f, 0.016f});

    m.st = S(0x8d9298, M_METAL, 0.5f, 0.0f, 0.8f);
    for (int s = -1; s <= 1; s += 2)
        for (int t = -1; t <= 1; t += 2)
            m.cyl(vec3{0.09f * t, 0.06f, 0.155f * s}, vec3{0.09f * t, 0.073f, 0.155f * s}, 0.008f, 0.008f, 6, true);

    m.st = S(0x7d4727, M_METAL, 0.88f, 0.0f, 0.15f);
    m.box(vec3{-0.02f, 0.032f, 0.170f}, vec3{0.06f, 0.024f, 0.003f});
    m.box(vec3{0.10f, 0.036f, -0.170f}, vec3{0.055f, 0.02f, 0.003f});
    m.box(vec3{-0.12f, 0.21f, 0.18f}, vec3{0.05f, 0.028f, 0.003f});

    m.st = S(0x565b61, M_METAL, 0.55f, 0.0f, 0.65f);
    m.cyl(vec3{0.10f, 0.255f, 0.175f}, vec3{0.205f, 0.248f, 0.242f}, 0.009f, 0.009f, 6, true);
    m.st = S(0x1d1f22, M_PLAIN, 0.7f);
    m.box(vec3{0.212f, 0.247f, 0.244f}, vec3{0.026f, 0.012f, 0.013f});

    m.st = S(cloth, M_CLOTH, 0.88f);
    m.roundBox(vec3{0.03f, 0.35f, 0.0f}, vec3{0.23f, 0.07f, 0.16f}, 0.03f);
    m.cyl(vec3{0.245f, 0.36f, -0.16f}, vec3{0.245f, 0.36f, 0.16f}, 0.05f, 0.05f, 12, true);
    for (int s = -1; s <= 1; s += 2)
        m.roundBox(vec3{0.1225f, 0.39f, 0.208f * s}, vec3{0.1625f, 0.08f, 0.052f}, 0.024f);

    m.st = S(clothD, M_CLOTH, 0.9f);
    for (int s = -1; s <= 1; s += 2) {
        float z = 0.156f * s;
        m.tube(std::vector<vec3>{vec3{-0.01f, 0.4175f, z}, vec3{0.255f, 0.4175f, z}}, 0.006f, 8);
        float z2 = 0.072f * s;
        m.tube(std::vector<vec3>{vec3{-0.155f, 0.418f, z2}, vec3{0.222f, 0.418f, z2}}, 0.005f, 6);
    }
    m.tube(std::vector<vec3>{vec3{-0.085f, 0.418f, -0.128f}, vec3{-0.085f, 0.418f, 0.128f}}, 0.005f, 6);

    m.st = S(0xe9c63e, M_PLAIN, 0.94f);
    m.ball(vec3{0.142f, 0.42f, -0.075f}, vec3{0.072f, 0.022f, 0.048f}, 10, 6);
    m.st = S(0xd8b535, M_PLAIN, 0.95f);
    m.ball(vec3{0.185f, 0.424f, -0.099f}, vec3{0.028f, 0.016f, 0.02f}, 8, 4);

    m.st = S(clothF, M_CLOTH, 0.92f);
    const float cx = 0.142f, cz = -0.075f, ax = 0.072f, bz = 0.048f;
    for (int i = 0; i < 8; ++i) {
        float ang = (i + r.r(-0.20f, 0.20f)) * TAU / 8.0f;
        float d = 0.19f + r.r(-0.03f, 0.04f);
        float a1 = ang - d, a2 = ang + d;
        float inr = 0.56f + r.r(-0.08f, 0.10f);
        vec3 p1{cx + ax * 1.01f * cosf(a1), 0.4185f, cz + bz * 1.01f * sinf(a1)};
        vec3 p2{cx + ax * 1.01f * cosf(a2), 0.4185f, cz + bz * 1.01f * sinf(a2)};
        vec3 q1{cx + ax * inr * cosf(ang - 0.06f), 0.445f + r.r(0.0f, 0.008f), cz + bz * inr * sinf(ang - 0.06f)};
        vec3 q2{cx + ax * inr * cosf(ang + 0.06f), 0.444f + r.r(0.0f, 0.008f), cz + bz * inr * sinf(ang + 0.06f)};
        m.quad(p1, p2, q2, q1);
        m.quad(q1, q2, p2, p1);
    }

    m.X = X0 * mTrans(vec3{-0.16f, 0.29f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, 0.18f));

    m.st = S(0x2c2e32, M_PLAIN, 0.74f);
    m.roundBox(vec3{-0.028f, 0.222f, 0.0f}, vec3{0.026f, 0.232f, 0.185f}, 0.016f);

    m.st = S(cloth, M_CLOTH, 0.88f);
    m.roundBox(vec3{0.035f, 0.232f, 0.0f}, vec3{0.045f, 0.212f, 0.16f}, 0.034f);
    for (int s = -1; s <= 1; s += 2)
        m.roundBox(vec3{0.042f, 0.225f, 0.208f * s}, vec3{0.05f, 0.205f, 0.052f}, 0.026f);

    m.st = S(clothD, M_CLOTH, 0.9f);
    for (int s = -1; s <= 1; s += 2) {
        float z = 0.156f * s;
        m.tube(std::vector<vec3>{vec3{0.0645f, 0.068f, z}, vec3{0.0645f, 0.408f, z}}, 0.006f, 8);
        float z2 = 0.062f * s;
        m.tube(std::vector<vec3>{vec3{0.082f, 0.07f, z2}, vec3{0.082f, 0.405f, z2}}, 0.005f, 6);
    }
    m.tube(std::vector<vec3>{vec3{0.082f, 0.15f, -0.125f}, vec3{0.082f, 0.15f, 0.125f}}, 0.005f, 6);
    m.tube(std::vector<vec3>{vec3{0.082f, 0.32f, -0.125f}, vec3{0.082f, 0.32f, 0.125f}}, 0.005f, 6);

    m.st = S(0x8f949a, M_METAL, 0.5f, 0.0f, 0.8f);
    for (int s = -1; s <= 1; s += 2)
        m.cyl(vec3{-0.002f, 0.40f, 0.085f * s}, vec3{-0.002f, 0.53f, 0.085f * s}, 0.01f, 0.01f, 10, true);

    m.st = S(cloth, M_CLOTH, 0.87f);
    m.roundBox(vec3{0.03f, 0.554f, 0.0f}, vec3{0.05f, 0.047f, 0.125f}, 0.026f);

    m.st = S(clothD, M_CLOTH, 0.9f);
    m.tube(std::vector<vec3>{vec3{0.082f, 0.555f, -0.095f}, vec3{0.082f, 0.555f, 0.095f}}, 0.005f, 6);
    for (int s = -1; s <= 1; s += 2) {
        float z = 0.045f * s;
        m.tube(std::vector<vec3>{vec3{0.082f, 0.535f, z}, vec3{0.082f, 0.572f, z}}, 0.0045f, 6);
    }

    m.X = X0;

    m.st = S(0x585d63, M_METAL, 0.55f, 0.0f, 0.7f);
    m.cyl(vec3{-0.062f, 0.30f, 0.203f}, vec3{-0.062f, 0.415f, 0.226f}, 0.011f, 0.011f, 8, true);

    m.st = S(0x2b2d30, M_PLAIN, 0.65f);
    m.box(vec3{-0.062f, 0.421f, 0.231f}, vec3{0.017f, 0.014f, 0.016f});

    m.st = S(0x1f2124, M_PLAIN, 0.6f);
    m.box(vec3{-0.062f, 0.462f, 0.237f}, vec3{0.021f, 0.032f, 0.013f});
    m.st = S(0xb5322a, M_PLAIN, 0.62f);
    m.box(vec3{-0.062f, 0.491f, 0.237f}, vec3{0.012f, 0.006f, 0.008f});
    m.st = S(0x0c0d0e, M_PLAIN, 0.85f);
    m.box(vec3{-0.041f, 0.464f, 0.237f}, vec3{0.002f, 0.010f, 0.007f});

    m.X = X0;
}
static void dsRadiator2(MB &m) {
  if (NightMesh::append<grid_placed_dsRadiator2>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(123);

    m.st = S(0xAEB4BC, M_METAL, 0.52f, 0.0f, 0.85f);
    m.box(vec3{0.0f, 0.176f, 0.0f}, vec3{0.023f, 0.009f, 0.245f});
    m.box(vec3{0.0f, -0.176f, 0.0f}, vec3{0.023f, 0.009f, 0.245f});

    m.st = S(0xC6CBD2, M_METAL, 0.48f, 0.0f, 0.88f);
    for (int hy = -1; hy <= 1; hy += 2) {
        for (int k = -1; k <= 1; ++k) {
            float z = k * 0.17f;
            m.cyl(vec3{0.023f, hy * 0.176f, z}, vec3{0.025f, hy * 0.176f, z}, 0.004f, 0.0035f, 6, true);
        }
    }

    m.st = S(0x8E959D, M_METAL, 0.58f, 0.0f, 0.8f);
    for (int i = 0; i < 27; ++i) {
        float z = -0.225f + i * (0.45f / 26.0f);
        float ang = rng.chance(0.27f) ? rng.r(-0.12f, 0.12f) : 0.0f;
        float hx = 0.0175f + rng.r(-0.001f, 0.001f);
        m.X = X0 * mTrans(vec3{0.0f, 0.0f, z}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, ang));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{hx, 0.167f, 0.0018f});
    }
    m.X = X0;

    m.st = S(0xBBC1C9, M_METAL, 0.5f, 0.0f, 0.88f);
    for (int i = 0; i < 17; ++i) {
        float y = -0.152f + i * 0.019f + rng.r(-0.0008f, 0.0008f);
        float rad = 0.0054f + rng.r(-0.0005f, 0.0005f);
        m.cyl(vec3{0.0f, y, -0.245f}, vec3{0.0f, y, 0.245f}, rad, rad, 8, false);
    }

    m.st = S(0x1F2226, M_PLAIN, 0.68f, 0.0f, 0.0f);
    for (int s = -1; s <= 1; s += 2) {
        float zc = s * 0.2975f;
        m.roundBox(vec3{0.0f, 0.0f, zc}, vec3{0.024f, 0.19f, 0.0525f}, 0.006f);
        for (int zi = -1; zi <= 1; zi += 2) {
            float zr = zc + zi * 0.022f;
            m.box(vec3{0.0265f, 0.0f, zr}, vec3{0.0025f, 0.145f, 0.0045f});
            m.box(vec3{-0.0265f, 0.0f, zr}, vec3{0.0025f, 0.145f, 0.0045f});
        }
    }

    m.st = S(0x181A1D, M_PLAIN, 0.62f, 0.0f, 0.0f);
    m.cyl(vec3{0.0f, 0.185f, -0.2975f}, vec3{0.0f, 0.193f, -0.2975f}, 0.018f, 0.016f, 12, true);
    m.cyl(vec3{0.0f, 0.191f, -0.2975f}, vec3{0.0f, 0.203f, -0.2975f}, 0.0145f, 0.0135f, 12, true);
    m.st = S(0x2B2E33, M_PLAIN, 0.55f, 0.0f, 0.0f);
    m.cyl(vec3{0.0f, 0.201f, -0.2975f}, vec3{0.0f, 0.2065f, -0.2975f}, 0.021f, 0.019f, 12, true);
    m.st = S(0x3A3E44, M_PLAIN, 0.6f, 0.0f, 0.0f);
    m.box(vec3{0.0f, 0.2075f, -0.2975f}, vec3{0.0145f, 0.002f, 0.0032f});
    m.box(vec3{0.0f, 0.2075f, -0.2975f}, vec3{0.0032f, 0.002f, 0.0145f});

    m.st = S(0xA8AEB6, M_METAL, 0.5f, 0.0f, 0.82f);
    m.cyl(vec3{0.0f, 0.185f, 0.285f}, vec3{0.0f, 0.192f, 0.285f}, 0.018f, 0.016f, 12, true);
    m.cyl(vec3{0.0f, 0.190f, 0.285f}, vec3{0.0f, 0.207f, 0.285f}, 0.0135f, 0.0125f, 12, true);
    m.st = S(0xB2B8C0, M_METAL, 0.48f, 0.0f, 0.85f);
    m.cyl(vec3{0.0f, 0.195f, 0.285f}, vec3{0.0f, 0.1978f, 0.285f}, 0.0158f, 0.0158f, 12, true);
    m.cyl(vec3{0.0f, 0.2005f, 0.285f}, vec3{0.0f, 0.2033f, 0.285f}, 0.0158f, 0.0158f, 12, true);
    m.st = S(0x0C0D0E, M_RUBBER, 0.9f, 0.0f, 0.0f);
    m.cyl(vec3{0.0f, 0.2069f, 0.285f}, vec3{0.0f, 0.2076f, 0.285f}, 0.0105f, 0.0105f, 10, true);

    m.st = S(0xA8AEB6, M_METAL, 0.5f, 0.0f, 0.82f);
    m.cyl(vec3{0.0f, -0.192f, -0.285f}, vec3{0.0f, -0.185f, -0.285f}, 0.016f, 0.018f, 12, true);
    m.cyl(vec3{0.0f, -0.207f, -0.285f}, vec3{0.0f, -0.190f, -0.285f}, 0.0125f, 0.0135f, 12, true);
    m.st = S(0xB2B8C0, M_METAL, 0.48f, 0.0f, 0.85f);
    m.cyl(vec3{0.0f, -0.1978f, -0.285f}, vec3{0.0f, -0.195f, -0.285f}, 0.0158f, 0.0158f, 12, true);
    m.cyl(vec3{0.0f, -0.2033f, -0.285f}, vec3{0.0f, -0.2005f, -0.285f}, 0.0158f, 0.0158f, 12, true);
    m.st = S(0x0C0D0E, M_RUBBER, 0.9f, 0.0f, 0.0f);
    m.cyl(vec3{0.0f, -0.2076f, -0.285f}, vec3{0.0f, -0.2069f, -0.285f}, 0.0105f, 0.0105f, 10, true);

    m.st = S(0x2A2D31, M_PLAIN, 0.65f, 0.0f, 0.0f);
    m.cyl(vec3{0.0f, -0.186f, 0.328f}, vec3{0.0f, -0.199f, 0.328f}, 0.011f, 0.008f, 10, true);
    m.box(vec3{0.0f, -0.2015f, 0.328f}, vec3{0.012f, 0.0025f, 0.0035f});

    for (int s = -1; s <= 1; s += 2) {
        float zc = s * 0.2975f;
        m.st = S(0x15171A, M_RUBBER, 0.86f, 0.0f, 0.0f);
        m.box(vec3{0.0f, -0.192f, zc}, vec3{0.019f, 0.004f, 0.019f});
        m.st = S(0x575C63, M_METAL, 0.55f, 0.0f, 0.75f);
        m.box(vec3{0.0f, -0.199f, zc}, vec3{0.026f, 0.005f, 0.025f});
        for (int sx = -1; sx <= 1; sx += 2) {
            m.box(vec3{sx * 0.0255f, -0.171f, zc}, vec3{0.003f, 0.029f, 0.019f});
            m.st = S(0x7A8088, M_METAL, 0.52f, 0.0f, 0.85f);
            m.cyl(vec3{sx * 0.0285f, -0.160f, zc}, vec3{sx * 0.02995f, -0.160f, zc}, 0.0052f, 0.0045f, 8, true);
            m.st = S(0x575C63, M_METAL, 0.55f, 0.0f, 0.75f);
        }
        for (int zj = -1; zj <= 1; zj += 2) {
            float zz = zc + zj * 0.013f;
            m.st = S(0x676D75, M_METAL, 0.5f, 0.0f, 0.85f);
            m.cyl(vec3{0.0f, -0.202f, zz}, vec3{0.0f, -0.206f, zz}, 0.0055f, 0.0055f, 6, true);
            m.cyl(vec3{0.0f, -0.206f, zz}, vec3{0.0f, -0.209f, zz}, 0.008f, 0.0075f, 6, true);
        }
    }

    m.st = S(0x74452E, M_PLAIN, 0.93f, 0.0f, 0.0f);
    for (int i = 0; i < 4; ++i) {
        float z = rng.r(-0.20f, 0.20f);
        m.box(vec3{0.0235f, -0.176f + rng.r(-0.0015f, 0.0015f), z}, vec3{0.0012f, rng.r(0.004f, 0.007f), rng.r(0.008f, 0.016f)});
    }
    for (int s = -1; s <= 1; s += 2) {
        float zc = s * 0.2975f;
        m.box(vec3{0.0245f, rng.r(-0.170f, -0.158f), zc + rng.r(-0.015f, 0.015f)}, vec3{0.0012f, 0.0055f, rng.r(0.008f, 0.013f)});
    }

    m.X = X0;
}
static void dsBattery(MB &m) {
  if (NightMesh::append<grid_placed_dsBattery>(m, 123u)) return;
    const mat4 X0 = m.X;
    const auto st0 = m.st;
    Rng rng(7319);
    auto W = [&]() { m.X = X0; };

    auto qTop = [&](float x0, float x1, float y, float z0, float z1) {
        m.quad(vec3{x0, y, z1}, vec3{x1, y, z1}, vec3{x1, y, z0}, vec3{x0, y, z0});
    };
    auto qzP = [&](float x0, float x1, float y0, float y1, float z) {
        m.quad(vec3{x0, y0, z}, vec3{x1, y0, z}, vec3{x1, y1, z}, vec3{x0, y1, z});
    };
    auto qzN = [&](float x0, float x1, float y0, float y1, float z) {
        m.quad(vec3{x0, y0, z}, vec3{x0, y1, z}, vec3{x1, y1, z}, vec3{x1, y0, z});
    };
    auto qxP = [&](float x, float y0, float y1, float z0, float z1) {
        m.quad(vec3{x, y0, z0}, vec3{x, y1, z0}, vec3{x, y1, z1}, vec3{x, y0, z1});
    };
    auto qxN = [&](float x, float y0, float y1, float z0, float z1) {
        m.quad(vec3{x, y0, z1}, vec3{x, y1, z1}, vec3{x, y1, z0}, vec3{x, y0, z0});
    };
    auto topPatch = [&](float x, float z, float sx, float sz) {
        float a = rng.r(-0.5f, 0.5f);
        m.X = X0 * mTrans(vec3{x, 0.07855f, z}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, a));
        m.quad(vec3{-sx, 0.0f, sz}, vec3{sx, 0.0f, sz}, vec3{sx, 0.0f, -sz}, vec3{-sx, 0.0f, -sz});
    };

    W();
    m.st = S(0x1E2124, M_PLAIN, 0.66f);
    m.roundBox(vec3{0.0f, -0.021f, 0.0f}, vec3{0.121f, 0.069f, 0.078f}, 0.007f);

    m.st = S(0x191C1F, M_PLAIN, 0.58f);
    m.roundBox(vec3{0.0f, 0.058f, 0.0f}, vec3{0.125f, 0.013f, 0.081f}, 0.005f);

    m.st = S(0x23262A, M_PLAIN, 0.64f);
    m.roundBox(vec3{0.0f, 0.0745f, 0.0f}, vec3{0.082f, 0.0040f, 0.0745f}, 0.0025f);

    m.st = S(0x212428, M_PLAIN, 0.66f);
    for (int k = 0; k < 2; ++k) {
        float ex = k == 0 ? 1.0f : -1.0f;
        for (int l = 0; l < 2; ++l) {
            float ez = l == 0 ? 1.0f : -1.0f;
            m.box(vec3{ex * 0.102f, 0.0745f, ez * 0.0585f}, vec3{0.020f, 0.0040f, 0.0175f});
        }
    }

    m.st = S(0x282B2F, M_PLAIN, 0.68f);
    m.box(vec3{0.0f, 0.0790f, 0.0690f}, vec3{0.078f, 0.0015f, 0.0040f});
    m.box(vec3{0.0f, 0.0790f, -0.0690f}, vec3{0.078f, 0.0015f, 0.0040f});

    m.st = S(0x111315, M_RUBBER, 0.86f);
    for (int k = 0; k < 2; ++k) {
        float ex = k == 0 ? 1.0f : -1.0f;
        m.box(vec3{ex * 0.103f, 0.0716f, 0.0f}, vec3{0.017f, 0.0009f, 0.033f});
        m.box(vec3{ex * 0.094f, 0.0732f, 0.0f}, vec3{0.0022f, 0.0011f, 0.028f});
        m.box(vec3{ex * 0.112f, 0.0732f, 0.0f}, vec3{0.0022f, 0.0011f, 0.028f});
    }

    m.st = S(0x202326, M_PLAIN, 0.72f);
    m.box(vec3{0.0f, 0.0795f, 0.0f}, vec3{0.0813f, 0.0020f, 0.018f});

    m.st = S(0x2D3033, M_RUBBER, 0.80f);
    for (int i = 0; i < 6; ++i) {
        float cx = -0.070f + 0.028f * (float)i;
        m.cyl(vec3{cx, 0.0800f, 0.0f}, vec3{cx, 0.0865f, 0.0f}, 0.0112f, 0.0100f, 10, true);
    }

    m.st = S(0x101113, M_PLAIN, 0.70f);
    for (int i = 0; i < 6; ++i) {
        float cx = -0.070f + 0.028f * (float)i;
        float a = rng.r(-0.30f, 0.30f);
        m.X = X0 * mTrans(vec3{cx, 0.0867f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, a));
        m.quad(vec3{-0.0058f, 0.0f, 0.0016f}, vec3{0.0058f, 0.0f, 0.0016f}, vec3{0.0058f, 0.0f, -0.0016f}, vec3{-0.0058f, 0.0f, -0.0016f});
    }
    W();

    m.st = S(0x2C6857, M_PLAIN, 0.50f);
    m.cyl(vec3{-0.060f, 0.0775f, -0.050f}, vec3{-0.060f, 0.0815f, -0.050f}, 0.0055f, 0.0050f, 10, true);

    m.st = S(0x131517, M_PLAIN, 0.74f);
    for (int k = 0; k < 2; ++k) {
        float s = k == 0 ? 1.0f : -1.0f;
        m.X = X0 * mTrans(vec3{s * 0.100f, 0.0796f, -s * 0.0585f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, PI * 0.25f));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0052f, 0.0012f, 0.0052f});
    }
    W();

    for (int k = 0; k < 2; ++k) {
        float s = k == 0 ? 1.0f : -1.0f;
        float px = s * 0.100f;
        float pz = s * 0.0585f;
        m.st = S(0x989EA3, M_METAL, 0.55f, 0.0f, 0.85f);
        m.cyl(vec3{px, 0.0785f, pz}, vec3{px, 0.0930f, pz}, 0.0120f, 0.0090f, 10, true);
        m.st = S(0x747A7F, M_METAL, 0.56f, 0.0f, 0.82f);
        m.box(vec3{px, 0.0822f, pz}, vec3{0.0140f, 0.0040f, 0.0160f});
        m.st = S(0x686E74, M_METAL, 0.58f, 0.0f, 0.82f);
        m.box(vec3{px - 0.0118f, 0.0867f, pz}, vec3{0.0034f, 0.0068f, 0.0115f});
        m.box(vec3{px + 0.0118f, 0.0867f, pz}, vec3{0.0034f, 0.0068f, 0.0115f});
        m.st = S(0x7A8085, M_METAL, 0.56f, 0.0f, 0.82f);
        m.box(vec3{px, 0.0855f, pz + s * 0.0110f}, vec3{0.0090f, 0.0060f, 0.0058f});
        m.st = S(0x8D9297, M_METAL, 0.52f, 0.0f, 0.90f);
        m.cyl(vec3{px - 0.0158f, 0.0865f, pz}, vec3{px + 0.0158f, 0.0865f, pz}, 0.0028f, 0.0028f, 6, true);
        m.st = S(0x70767B, M_METAL, 0.56f, 0.0f, 0.86f);
        m.box(vec3{px + s * 0.0176f, 0.0865f, pz}, vec3{0.0020f, 0.0048f, 0.0048f});
        m.st = S(k == 0 ? 0xB3261B : 0x17181A, M_RUBBER, 0.72f);
        float mz = pz + s * 0.0100f;
        m.box(vec3{px, 0.0919f, mz}, vec3{0.0065f, 0.0008f, 0.0038f});
        m.st = S(0xF1ECE0, M_PLAIN, 0.80f);
        qTop(px - 0.0042f, px + 0.0042f, 0.09275f, mz - 0.0008f, mz + 0.0008f);
        if (k == 0) qTop(px - 0.0008f, px + 0.0008f, 0.09275f, mz - 0.0034f, mz + 0.0034f);
    }

    m.st = S(0x8FA79E, M_STONE, 0.95f);
    for (int k = 0; k < 2; ++k) {
        float s = k == 0 ? 1.0f : -1.0f;
        topPatch(s * 0.1185f, s * 0.0670f, rng.r(0.0013f, 0.0019f), rng.r(0.0010f, 0.0015f));
        topPatch(s * 0.0838f, s * 0.0500f, rng.r(0.0010f, 0.0014f), rng.r(0.0009f, 0.0012f));
    }
    W();

    for (int k = 0; k < 2; ++k) {
        float s = k == 0 ? 1.0f : -1.0f;
        m.st = S(k == 0 ? 0x8D1C15 : 0x17181A, M_RUBBER, 0.86f);
        std::vector<vec3> pts;
        pts.push_back(vec3{0.1000f * s, 0.0855f, 0.0740f * s});
        pts.push_back(vec3{0.1035f * s, 0.0872f, 0.0775f * s});
        pts.push_back(vec3{0.1100f * s, 0.0880f, 0.0788f * s});
        pts.push_back(vec3{0.1170f * s, 0.0868f, 0.0775f * s});
        pts.push_back(vec3{0.1225f * s, 0.0835f, 0.0740f * s});
        m.tube(pts, 0.0050f, 8);
        m.st = S(0xB26B3A, M_METAL, 0.56f, 0.0f, 0.90f);
        m.cyl(vec3{0.1192f * s, 0.0860f, 0.0766f * s}, vec3{0.1285f * s, 0.0860f, 0.0755f * s}, 0.0015f, 0.0009f, 5, true);
        m.cyl(vec3{0.1190f * s, 0.0854f, 0.0758f * s}, vec3{0.1278f * s, 0.0825f, 0.0782f * s}, 0.0014f, 0.0009f, 5, true);
        m.cyl(vec3{0.1188f * s, 0.0858f, 0.0756f * s}, vec3{0.1272f * s, 0.0868f, 0.0725f * s}, 0.0014f, 0.0008f, 5, true);
    }
    W();

    m.st = S(0xEDE2C8, M_PLAIN, 0.84f);
    m.box(vec3{-0.038f, -0.020f, 0.0786f}, vec3{0.050f, 0.020f, 0.0011f});
    m.st = S(0xB52A1E, M_PLAIN, 0.82f);
    qzP(-0.086f, 0.010f, -0.0095f, -0.0025f, 0.07975f);
    m.st = S(0xF0B429, M_PLAIN, 0.82f);
    qzP(0.000f, 0.009f, -0.036f, -0.014f, 0.07975f);
    m.st = S(0x1B1C1E, M_PLAIN, 0.84f);
    qzP(-0.085f, -0.030f, -0.0190f, -0.0165f, 0.07975f);
    qzP(-0.085f, -0.048f, -0.0275f, -0.0250f, 0.07975f);
    qzP(-0.085f, -0.058f, -0.0360f, -0.0335f, 0.07975f);

    m.st = S(0xE5A11B, M_PLAIN, 0.84f);
    m.box(vec3{0.045f, -0.016f, -0.0786f}, vec3{0.034f, 0.026f, 0.0011f});
    m.st = S(0x1B1C1E, M_PLAIN, 0.84f);
    qzN(0.014f, 0.076f, 0.002f, 0.008f, -0.07975f);
    m.st = S(0xEEF0E8, M_PLAIN, 0.86f);
    qzN(0.016f, 0.056f, -0.038f, -0.006f, -0.07975f);
    m.st = S(0xB52A1E, M_PLAIN, 0.82f);
    m.X = X0 * mTrans(vec3{0.036f, -0.022f, -0.0798f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, PI * 0.25f));
    m.quad(vec3{-0.0085f, -0.0085f, 0.0f}, vec3{-0.0085f, 0.0085f, 0.0f}, vec3{0.0085f, 0.0085f, 0.0f}, vec3{0.0085f, -0.0085f, 0.0f});
    W();
    m.st = S(0x1B1C1E, M_PLAIN, 0.84f);
    qzN(0.060f, 0.074f, -0.034f, -0.030f, -0.07975f);
    qzN(0.060f, 0.070f, -0.026f, -0.022f, -0.07975f);

    m.st = S(0x1E4F98, M_PLAIN, 0.82f);
    m.box(vec3{0.1216f, -0.022f, 0.0f}, vec3{0.0011f, 0.020f, 0.034f});
    m.st = S(0xEDE8DA, M_PLAIN, 0.84f);
    qxP(0.12275f, -0.014f, -0.007f, -0.028f, 0.028f);
    m.st = S(0xF0B429, M_PLAIN, 0.82f);
    qxP(0.12275f, -0.034f, -0.030f, -0.028f, 0.028f);

    m.st = S(0xE7DFCE, M_PLAIN, 0.84f);
    m.box(vec3{-0.1216f, -0.022f, 0.0f}, vec3{0.0011f, 0.020f, 0.034f});
    m.st = S(0xB52A1E, M_PLAIN, 0.82f);
    qxN(-0.12275f, -0.036f, -0.030f, -0.028f, 0.028f);
    m.st = S(0x1B1C1E, M_PLAIN, 0.84f);
    qxN(-0.12275f, -0.024f, -0.019f, -0.024f, 0.012f);

    m.st = S(0x272A2E, M_PLAIN, 0.68f);
    for (int k = 0; k < 2; ++k) {
        float sz = k == 0 ? 1.0f : -1.0f;
        m.box(vec3{-0.104f, -0.018f, sz * 0.0792f}, vec3{0.0032f, 0.041f, 0.0015f});
        m.box(vec3{0.090f, -0.018f, sz * 0.0792f}, vec3{0.0032f, 0.041f, 0.0015f});
    }
    for (int k = 0; k < 2; ++k) {
        float sx = k == 0 ? 1.0f : -1.0f;
        m.box(vec3{sx * 0.1215f, -0.018f, 0.060f}, vec3{0.0015f, 0.041f, 0.0032f});
        m.box(vec3{sx * 0.1215f, -0.018f, -0.060f}, vec3{0.0015f, 0.041f, 0.0032f});
    }

    m.st = S(0x111214, M_RUBBER, 0.88f);
    for (int k = 0; k < 2; ++k) {
        float sz = k == 0 ? 1.0f : -1.0f;
        m.box(vec3{0.0f, -0.0925f, sz * 0.050f}, vec3{0.090f, 0.0025f, 0.017f});
    }
    m.st = S(0x1A1C1E, M_PLAIN, 0.70f);
    for (int k = 0; k < 2; ++k) {
        float sz = k == 0 ? 1.0f : -1.0f;
        m.box(vec3{0.0f, -0.0845f, sz * 0.0810f}, vec3{0.060f, 0.0035f, 0.0035f});
    }

    m.st = st0;
    m.X = X0;
}
static void dsFuelTank(MB &m) {
  if (NightMesh::append<grid_placed_dsFuelTank>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(123);
    const int N = 32;
    const float HX = 0.246f, HZ = 0.346f;
    const float FX = 0.266f, FZ = 0.366f, FY = 0.005f;

    auto P = [](float t, float hx, float hz, float y) -> vec3 {
        float c = std::cos(t), s = std::sin(t);
        const float e = 0.55f;
        float sx = (c < 0.f) ? -1.f : 1.f;
        float sz = (s < 0.f) ? -1.f : 1.f;
        return vec3{sx * std::pow(std::fabs(c), e) * hx, y,
                    sz * std::pow(std::fabs(s), e) * hz};
    };

    auto band = [&](float y0, float s0, float y1, float s1) {
        for (int i = 0; i < N; ++i) {
            float t0 = TAU * (float)i / (float)N;
            float t1 = TAU * (float)(i + 1) / (float)N;
            m.quad(P(t0, HX * s0, HZ * s0, y0),
                   P(t0, HX * s1, HZ * s1, y1),
                   P(t1, HX * s1, HZ * s1, y1),
                   P(t1, HX * s0, HZ * s0, y0));
        }
    };

    auto cap = [&](float y, float s, bool top) {
        std::vector<vec3> v(N);
        for (int i = 0; i < N; ++i)
            v[i] = P(TAU * (float)i / (float)N, HX * s, HZ * s, y);
        for (int k = 0; k < N / 2 - 1; ++k) {
            vec3 a = v[2 * k], b = v[2 * k + 1], c = v[2 * k + 2], e = v[N - 1];
            if (top) m.quad(a, e, c, b);
            else     m.quad(a, b, c, e);
        }
    };

    // Untere Schale
    m.st = S(0x676C71, M_METAL, 0.58f, 0.f, 0.38f);
    band(-0.112f, 0.820f, -0.103f, 0.930f);
    band(-0.103f, 0.930f, -0.076f, 0.992f);
    band(-0.076f, 0.992f, -0.037f, 1.018f);
    band(-0.037f, 1.018f, -0.005f, 1.000f);
    cap(-0.112f, 0.820f, false);

    // Obere Schale
    m.st = S(0x6F7479, M_METAL, 0.55f, 0.f, 0.42f);
    band(0.005f, 1.000f, 0.037f, 1.018f);
    band(0.037f, 1.018f, 0.076f, 0.992f);
    band(0.076f, 0.992f, 0.103f, 0.930f);
    band(0.103f, 0.930f, 0.112f, 0.820f);
    cap(0.112f, 0.820f, true);

    // Falznaht / Boerdel
    m.st = S(0x53585C, M_METAL, 0.62f, 0.f, 0.32f);
    for (int i = 0; i < N; ++i) {
        float t0 = TAU * (float)i / (float)N;
        float t1 = TAU * (float)(i + 1) / (float)N;
        vec3 b0 = P(t0, HX, HZ, FY), b1 = P(t1, HX, HZ, FY);
        vec3 o0 = P(t0, FX, FZ, FY), o1 = P(t1, FX, FZ, FY);
        vec3 b0d = P(t0, HX, HZ, -FY), b1d = P(t1, HX, HZ, -FY);
        vec3 o0d = P(t0, FX, FZ, -FY), o1d = P(t1, FX, FZ, -FY);
        m.quad(b0, b1, o1, o0);
        m.quad(b0d, o0d, o1d, b1d);
        m.quad(o0d, o0, o1, o1d);
    }

    // Sicken
    auto rib = [&](float zc, float yBase, float yOut, float L) {
        const float Lt = L - 0.014f, wb = 0.016f, wt = 0.009f;
        float zb1 = zc - wb, zb2 = zc + wb, zt1 = zc - wt, zt2 = zc + wt;
        vec3 b00{-L, yBase, zb1}, b01{-L, yBase, zb2}, b10{L, yBase, zb1}, b11{L, yBase, zb2};
        vec3 t00{-Lt, yOut, zt1}, t01{-Lt, yOut, zt2}, t10{Lt, yOut, zt1}, t11{Lt, yOut, zt2};
        bool dn = yOut < yBase;
        auto Q = [&](vec3 a, vec3 b, vec3 c, vec3 d) {
            if (dn) m.quad(d, c, b, a);
            else    m.quad(a, b, c, d);
        };
        Q(t00, t01, t11, t10);
        Q(b01, b11, t11, t01);
        Q(b10, b00, t00, t10);
        Q(b00, b01, t01, t00);
        Q(b11, b10, t10, t11);
    };

    m.st = S(0x787D82, M_METAL, 0.56f, 0.f, 0.42f);
    for (int k = 0; k < 4; ++k)
        rib(-0.24f + 0.16f * (float)k, 0.110f, 0.119f, 0.135f);

    m.st = S(0x5C6166, M_METAL, 0.64f, 0.f, 0.32f);
    for (int k = 0; k < 4; ++k)
        rib(-0.24f + 0.16f * (float)k, -0.110f, -0.119f, 0.135f);

    // Haltebaender
    auto strap = [&](float zc) {
        m.st = S(0x3E4347, M_METAL, 0.52f, 0.f, 0.56f);
        vec2 in[10] = {
            {0.176f, 0.112f}, {0.197f, 0.112f}, {0.230f, 0.092f}, {0.246f, 0.045f}, {0.262f, 0.005f},
            {0.262f, -0.005f}, {0.246f, -0.045f}, {0.230f, -0.092f}, {0.197f, -0.112f}, {0.176f, -0.112f}
        };
        vec2 out[10] = {
            {0.176f, 0.118f}, {0.197f, 0.118f}, {0.235f, 0.096f}, {0.252f, 0.045f}, {0.268f, 0.005f},
            {0.268f, -0.005f}, {0.252f, -0.045f}, {0.235f, -0.096f}, {0.197f, -0.118f}, {0.176f, -0.118f}
        };
        vec2 I[20], O[20];
        for (int k = 0; k < 10; ++k) {
            I[k] = in[k];
            O[k] = out[k];
        }
        for (int k = 0; k < 10; ++k) {
            I[10 + k] = vec2{-in[9 - k].x, in[9 - k].y};
            O[10 + k] = vec2{-out[9 - k].x, out[9 - k].y};
        }
        float z0 = zc - 0.018f, z1 = zc + 0.018f;
        for (int k = 0; k < 20; ++k) {
            int j = (k + 1) % 20;
            m.quad(vec3{O[k].x, O[k].y, z0}, vec3{O[k].x, O[k].y, z1},
                   vec3{O[j].x, O[j].y, z1}, vec3{O[j].x, O[j].y, z0});
            m.quad(vec3{I[k].x, I[k].y, z1}, vec3{I[j].x, I[j].y, z1},
                   vec3{O[j].x, O[j].y, z1}, vec3{O[k].x, O[k].y, z1});
            m.quad(vec3{I[k].x, I[k].y, z0}, vec3{O[k].x, O[k].y, z0},
                   vec3{O[j].x, O[j].y, z0}, vec3{I[j].x, I[j].y, z0});
        }
        // Spannschloss
        m.st = S(0x474C50, M_METAL, 0.52f, 0.f, 0.52f);
        m.box(vec3{0.f, 0.115f, zc}, vec3{0.030f, 0.0048f, 0.022f});
        m.st = S(0x93979A, M_METAL, 0.50f, 0.f, 0.62f);
        m.cyl(vec3{0.f, 0.1105f, zc - 0.036f}, vec3{0.f, 0.1105f, zc - 0.020f},
              0.0055f, 0.0055f, 6, true);
    };

    strap(-0.165f);
    strap(0.165f);

    // Einfuellrohr mit Verschluss
    m.st = S(0x7F8488, M_METAL, 0.50f, 0.f, 0.55f);
    std::vector<vec3> fp = {
        {-0.120f, 0.080f, -0.296f}, {-0.120f, 0.086f, -0.308f}, {-0.120f, 0.088f, -0.322f},
        {-0.120f, 0.088f, -0.338f}, {-0.120f, 0.088f, -0.351f}
    };
    m.tube(fp, 0.022f, 8);
    m.st = S(0x6C7175, M_METAL, 0.55f, 0.f, 0.50f);
    m.cyl(vec3{-0.120f, 0.088f, -0.350f}, vec3{-0.120f, 0.088f, -0.357f},
          0.0265f, 0.0265f, 10, true);
    m.st = S(0x1B1D1F, M_RUBBER, 0.62f, 0.f, 0.f);
    m.cyl(vec3{-0.120f, 0.088f, -0.357f}, vec3{-0.120f, 0.088f, -0.370f},
          0.031f, 0.030f, 12, true);
    m.box(vec3{-0.120f, 0.088f, -0.3715f}, vec3{0.018f, 0.006f, 0.0028f});

    // Geberflansch
    m.st = S(0x83888C, M_METAL, 0.50f, 0.f, 0.58f);
    m.cyl(vec3{0.110f, 0.111f, 0.f}, vec3{0.110f, 0.118f, 0.f},
          0.048f, 0.048f, 12, true);
    m.st = S(0x232629, M_PLAIN, 0.60f, 0.f, 0.f);
    m.cyl(vec3{0.110f, 0.1165f, 0.f}, vec3{0.110f, 0.1195f, 0.f},
          0.020f, 0.020f, 8, true);
    m.st = S(0xA2A6A8, M_METAL, 0.50f, 0.f, 0.65f);
    for (int k = 0; k < 6; ++k) {
        float a = TAU * (float)k / 6.f + 0.3f;
        m.box(vec3{0.110f + 0.036f * std::cos(a), 0.118f, 0.036f * std::sin(a)},
              vec3{0.005f, 0.002f, 0.005f});
    }

    // Kraftstoffleitung auf der Oberseite
    m.st = S(0x7A7F83, M_METAL, 0.52f, 0.f, 0.55f);
    std::vector<vec3> op = {
        {0.128f, 0.108f, 0.030f}, {0.165f, 0.111f, 0.032f},
        {0.190f, 0.111f, 0.034f}, {0.205f, 0.108f, 0.035f}
    };
    m.tube(op, 0.008f, 7);

    // Entlueftung
    m.st = S(0x50555A, M_METAL, 0.55f, 0.f, 0.50f);
    m.cyl(vec3{-0.055f, 0.110f, 0.005f}, vec3{-0.055f, 0.1185f, 0.005f},
          0.012f, 0.010f, 8, true);
    m.st = S(0x1E2022, M_RUBBER, 0.62f, 0.f, 0.f);
    m.box(vec3{-0.055f, 0.1185f, 0.005f}, vec3{0.007f, 0.0014f, 0.007f});

    // Ablassschraube
    m.st = S(0x55595D, M_METAL, 0.55f, 0.f, 0.55f);
    m.cyl(vec3{0.135f, -0.117f, -0.025f}, vec3{0.135f, -0.108f, -0.025f},
          0.014f, 0.014f, 6, true);

    // Punktschweissungen entlang der Falznaht
    m.st = S(0x4C5155, M_METAL, 0.60f, 0.f, 0.35f);
    for (int k = 0; k < 10; ++k) {
        float t = TAU * ((float)k + 0.5f) / 10.f;
        m.box(P(t, (HX + FX) * 0.5f, (HZ + FZ) * 0.5f, 0.0055f),
              vec3{0.0045f, 0.0022f, 0.0045f});
    }

    // Rost und Teerspritzer
    auto blob = [&](vec3 p, vec3 h, float yaw) {
        m.X = X0 * mTrans(p) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, yaw));
        m.box(vec3{0.f, 0.f, 0.f}, h);
        m.X = X0;
    };

    m.st = S(0x7C3B1B, M_METAL, 0.92f, 0.f, 0.12f);
    blob(vec3{0.247f, 0.0058f, 0.190f}, vec3{0.0090f, 0.0025f, 0.030f}, rng.r(-0.12f, 0.12f));
    blob(vec3{-0.252f, 0.0058f, 0.160f}, vec3{0.0075f, 0.0025f, 0.028f}, rng.r(-0.12f, 0.12f));
    blob(vec3{0.257f, 0.0058f, -0.100f}, vec3{0.0075f, 0.0025f, 0.032f}, rng.r(-0.10f, 0.10f));
    blob(vec3{-0.256f, 0.0058f, 0.090f}, vec3{0.0075f, 0.0025f, 0.028f}, rng.r(-0.10f, 0.10f));

    m.st = S(0x96552A, M_STONE, 0.95f, 0.f, 0.f);
    blob(vec3{-0.055f, -0.1110f, 0.020f}, vec3{0.050f, 0.0028f, 0.026f}, 0.35f);
    blob(vec3{0.080f, -0.1110f, 0.020f}, vec3{0.035f, 0.0028f, 0.018f}, -0.50f);
    blob(vec3{0.226f, -0.094f, -0.110f}, vec3{0.006f, 0.009f, 0.028f}, 0.0f);
    blob(vec3{0.264f, 0.000f, 0.060f}, vec3{0.005f, 0.007f, 0.020f}, 0.0f);

    m.st = S(0x111214, M_RUBBER, 0.56f, 0.f, 0.f);
    blob(vec3{-0.155f, -0.1113f, -0.010f}, vec3{0.030f, 0.0040f, 0.020f}, 0.50f + rng.r(-0.1f, 0.1f));
    blob(vec3{0.020f, -0.1113f, -0.038f}, vec3{0.030f, 0.0040f, 0.018f}, -0.30f + rng.r(-0.1f, 0.1f));
    blob(vec3{0.155f, -0.1113f, 0.030f}, vec3{0.030f, 0.0040f, 0.016f}, 0.80f + rng.r(-0.1f, 0.1f));

    m.st = S(0x1B1715, M_PLAIN, 0.62f, 0.f, 0.f);
    blob(vec3{-0.060f, -0.1113f, 0.120f}, vec3{0.024f, 0.0040f, 0.012f}, 0.20f + rng.r(-0.1f, 0.1f));
    blob(vec3{0.246f, -0.050f, 0.105f}, vec3{0.006f, 0.018f, 0.020f}, 0.10f + rng.r(-0.1f, 0.1f));
    blob(vec3{-0.246f, -0.045f, -0.100f}, vec3{0.006f, 0.015f, 0.022f}, -0.15f + rng.r(-0.1f, 0.1f));

    m.X = X0;
}
static void dsSteeringWheel(MB &m) {
  if (NightMesh::append<grid_placed_dsSteeringWheel>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(123);

    const int rimN = 28;
    const float rimRc = 0.172f;
    const float rimTube = 0.018f;
    std::vector<vec3> rim;
    rim.reserve(rimN + 1);
    for (int i = 0; i < rimN; ++i) {
        const float a = (float)i * TAU / (float)rimN;
        const float rad = rimRc + r.r(-0.00035f, 0.00035f);
        rim.push_back(vec3{0.0f, std::cos(a) * rad, std::sin(a) * rad});
    }
    rim.push_back(rim[0]);
    m.st = S(0x6B3B1C, M_WOOD, 0.52f, 0.0f, 0.0f);
    m.tube(rim, rimTube, 8);

    const float spokeCenter = 0.109f;
    const float spokeAng[3] = { PI * 0.5f, PI, PI * 1.5f };
    for (int s = 0; s < 3; ++s) {
        const float phi = spokeAng[s];
        const vec3 d{0.0f, std::cos(phi), std::sin(phi)};
        m.X = X0 * mTrans(vec3{-0.0015f, d.y * spokeCenter, d.z * spokeCenter})
                 * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, phi));

        m.st = S(0xB6BABD, M_METAL, 0.46f, 0.0f, 0.85f);
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0075f, 0.058f, 0.0155f}, 0.0035f);

        m.st = S(0x2F3236, M_METAL, 0.55f, 0.0f, 0.62f);
        m.cyl(vec3{-0.012f, -0.050f, 0.0f}, vec3{0.008f, -0.050f, 0.0f}, 0.023f, 0.021f, 10, true);

        m.st = S(0x050505, M_PLAIN, 0.85f, 0.0f, 0.0f);
        for (int h = 0; h < 2; ++h) {
            const float y = (h == 0 ? -0.012f : 0.024f) + r.r(-0.0012f, 0.0012f);
            const float hr = 0.0060f + r.r(-0.0004f, 0.0004f);
            m.cyl(vec3{-0.0086f, y, 0.0f}, vec3{-0.0068f, y, 0.0f}, hr, hr, 6, true);
        }
    }
    m.X = X0;

    m.st = S(0x33373B, M_METAL, 0.57f, 0.0f, 0.62f);
    m.cyl(vec3{-0.026f, 0.0f, 0.0f}, vec3{0.020f, 0.0f, 0.0f}, 0.060f, 0.054f, 16, true);
    m.st = S(0x3A3E42, M_METAL, 0.58f, 0.0f, 0.58f);
    m.cyl(vec3{0.016f, 0.0f, 0.0f}, vec3{0.046f, 0.0f, 0.0f}, 0.042f, 0.028f, 12, true);

    m.st = S(0xB9BDC0, M_METAL, 0.47f, 0.0f, 0.85f);
    for (int i = 0; i < 3; ++i) {
        const float a = (float)i * TAU / 3.0f + r.r(-0.06f, 0.06f);
        const float rad = 0.0525f + r.r(-0.0006f, 0.0006f);
        const float br = 0.0064f + r.r(-0.0004f, 0.0004f);
        const float by = std::cos(a) * rad, bz = std::sin(a) * rad;
        m.cyl(vec3{-0.0295f, by, bz}, vec3{-0.0235f, by, bz}, br, br, 6, true);
    }

    m.st = S(0xC1C5C8, M_METAL, 0.47f, 0.0f, 0.88f);
    m.cyl(vec3{-0.034f, 0.0f, 0.0f}, vec3{-0.023f, 0.0f, 0.0f}, 0.045f, 0.043f, 16, true);
    m.st = S(0x141517, M_RUBBER, 0.78f, 0.0f, 0.0f);
    m.cyl(vec3{-0.046f, 0.0f, 0.0f}, vec3{-0.030f, 0.0f, 0.0f}, 0.036f, 0.038f, 12, true);
    m.ball(vec3{-0.042f, 0.0f, 0.0f}, vec3{0.020f, 0.034f, 0.034f}, 12, 7);
    m.st = S(0xD0D4D7, M_METAL, 0.46f, 0.0f, 0.90f);
    m.cyl(vec3{-0.0635f, 0.0f, 0.0f}, vec3{-0.060f, 0.0f, 0.0f}, 0.0085f, 0.0080f, 8, true);

    m.st = S(0x54585C, M_METAL, 0.58f, 0.0f, 0.70f);
    m.cyl(vec3{0.0f, 0.0f, 0.0f}, vec3{0.400f, 0.0f, 0.0f}, 0.026f, 0.021f, 12, true);
    m.st = S(0x404448, M_METAL, 0.62f, 0.0f, 0.55f);
    m.cyl(vec3{0.060f, 0.0f, 0.0f}, vec3{0.098f, 0.0f, 0.0f}, 0.034f, 0.032f, 16, true);
    m.st = S(0xB9BDC0, M_METAL, 0.47f, 0.0f, 0.85f);
    m.cyl(vec3{0.079f, 0.030f, 0.0f}, vec3{0.079f, 0.041f, 0.0f}, 0.0075f, 0.0070f, 6, true);

    m.st = S(0x111213, M_RUBBER, 0.85f, 0.0f, 0.0f);
    m.cyl(vec3{0.288f, 0.0f, 0.0f}, vec3{0.304f, 0.0f, 0.0f}, 0.032f, 0.042f, 10, true);
    m.cyl(vec3{0.304f, 0.0f, 0.0f}, vec3{0.320f, 0.0f, 0.0f}, 0.042f, 0.030f, 10, true);
    m.cyl(vec3{0.320f, 0.0f, 0.0f}, vec3{0.336f, 0.0f, 0.0f}, 0.030f, 0.042f, 10, true);
    m.cyl(vec3{0.336f, 0.0f, 0.0f}, vec3{0.352f, 0.0f, 0.0f}, 0.042f, 0.032f, 10, true);

    m.st = S(0x3B3F43, M_METAL, 0.60f, 0.0f, 0.62f);
    m.cyl(vec3{0.384f, 0.0f, 0.0f}, vec3{0.400f, 0.0f, 0.0f}, 0.050f, 0.048f, 14, true);
    m.st = S(0xB9BDC0, M_METAL, 0.47f, 0.0f, 0.85f);
    for (int i = 0; i < 4; ++i) {
        const float a = PI * 0.25f + (float)i * TAU / 4.0f + r.r(-0.05f, 0.05f);
        const float rad = 0.0385f + r.r(-0.0005f, 0.0005f);
        const float by = std::cos(a) * rad, bz = std::sin(a) * rad;
        m.cyl(vec3{0.377f, by, bz}, vec3{0.390f, by, bz}, 0.0075f, 0.0072f, 6, true);
    }

    const vec3 stalkRoot{0.082f, 0.002f, -0.030f};
    const vec3 stalkTip{0.018f, 0.032f, -0.122f};
    const vec3 su = norm(stalkTip - stalkRoot);
    m.st = S(0x141518, M_RUBBER, 0.80f, 0.0f, 0.0f);
    m.cyl(stalkRoot - su * 0.010f, stalkRoot + su * 0.030f, 0.016f, 0.011f, 10, true);
    m.st = S(0x202226, M_PLAIN, 0.62f, 0.0f, 0.05f);
    m.cyl(stalkRoot, stalkTip, 0.010f, 0.0075f, 10, true);
    const vec3 bandC = stalkTip - su * 0.018f;
    m.st = S(0xD9D3C3, M_PLAIN, 0.58f, 0.0f, 0.0f);
    m.cyl(bandC - su * 0.0045f, bandC + su * 0.0045f, 0.0090f, 0.0088f, 10, true);
    m.st = S(0x141518, M_RUBBER, 0.80f, 0.0f, 0.0f);
    m.ball(stalkTip + su * 0.004f, vec3{0.0125f, 0.0125f, 0.0125f}, 10, 6);

    m.st = S(0x42464A, M_METAL, 0.62f, 0.0f, 0.55f);
    m.cyl(vec3{0.088f, -0.016f, 0.022f}, vec3{0.118f, -0.0173f, 0.0612f}, 0.026f, 0.021f, 12, true);

    const vec3 lockL{0.105f, -0.016f, 0.068f};
    const vec3 ax = norm(vec3{-0.88f, 0.09f, 0.46f});
    const vec3 lockFace = lockL + ax * 0.026f;
    const vec3 xAxis{1.0f, 0.0f, 0.0f};
    const vec3 cAx = cross(xAxis, ax);
    const quat qKey = qaxis(norm(cAx), std::acos(clampf(dot(xAxis, ax), -1.0f, 1.0f)));

    m.X = X0 * mTrans(lockFace) * mQuat(qKey);

    m.st = S(0x54585C, M_METAL, 0.60f, 0.0f, 0.60f);
    m.cyl(vec3{-0.054f, 0.0f, 0.0f}, vec3{0.0f, 0.0f, 0.0f}, 0.023f, 0.020f, 12, true);
    m.st = S(0xC6CACD, M_METAL, 0.46f, 0.0f, 0.90f);
    m.cyl(vec3{-0.004f, 0.0f, 0.0f}, vec3{0.005f, 0.0f, 0.0f}, 0.030f, 0.029f, 14, true);
    m.st = S(0x282A2D, M_METAL, 0.55f, 0.0f, 0.50f);
    m.cyl(vec3{0.004f, 0.0f, 0.0f}, vec3{0.010f, 0.0f, 0.0f}, 0.019f, 0.0185f, 12, true);

    m.st = S(0x070708, M_PLAIN, 0.90f, 0.0f, 0.0f);
    m.cyl(vec3{0.0095f, 0.0f, 0.0f}, vec3{0.0115f, 0.0f, 0.0f}, 0.0068f, 0.0068f, 6, true);

    m.st = S(0xB58E4C, M_METAL, 0.50f, 0.0f, 0.85f);
    m.cyl(vec3{0.008f, 0.0f, 0.0f}, vec3{0.035f, 0.0f, 0.0f}, 0.0042f, 0.0042f, 6, true);

    std::vector<vec3> bow;
    bow.reserve(11);
    for (int i = 0; i < 10; ++i) {
        const float a = (float)i * TAU / 10.0f;
        bow.push_back(vec3{0.050f + std::cos(a) * 0.016f,
                           std::sin(a) * 0.012f + r.r(-0.00025f, 0.00025f),
                           r.r(-0.00035f, 0.00035f)});
    }
    bow.push_back(bow[0]);
    m.tube(bow, 0.0032f, 6);

    m.X = X0;
}
static void dsDashPanel(MB &m) {
  if (NightMesh::append<grid_placed_dsDashPanel>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(4711);
    auto rust = [&](vec3 c, vec3 h) {
        const unsigned cols[2] = {0x6B3A1C, 0x7C4824};
        m.st = S(cols[rng.i(2)], M_METAL, 0.90f, 0.0f, 0.25f);
        m.box(c, h);
    };

    m.st = S(0x2D3034, M_PLAIN, 0.78f);
    m.roundBox(vec3{0.026f, 0.090f, 0.0f}, vec3{0.174f, 0.045f, 0.660f}, 0.020f);
    m.roundBox(vec3{-0.085f, -0.028f, 0.0f}, vec3{0.075f, 0.078f, 0.660f}, 0.016f);
    m.st = S(0x242629, M_PLAIN, 0.82f);
    m.roundBox(vec3{0.045f, -0.130f, 0.0f}, vec3{0.155f, 0.043f, 0.660f}, 0.015f);

    m.st = S(0x4A4E52, M_METAL, 0.70f, 0.0f, 0.5f);
    for (int s = -1; s <= 1; s += 2) {
        float sg = (s < 0) ? -1.0f : 1.0f;
        m.box(vec3{0.020f, -0.020f, 0.665f * sg}, vec3{0.150f, 0.130f, 0.006f});
        m.st = S(0x9EA3A8, M_METAL, 0.50f, 0.0f, 0.8f);
        m.box(vec3{-0.060f, 0.060f, 0.6725f * sg}, vec3{0.006f, 0.006f, 0.0025f});
        m.box(vec3{0.090f, -0.100f, 0.6725f * sg}, vec3{0.006f, 0.006f, 0.0025f});
        rust(vec3{0.050f * sg, 0.070f, 0.6715f * sg}, vec3{0.022f, 0.009f, 0.0015f});
        m.st = S(0x4A4E52, M_METAL, 0.70f, 0.0f, 0.5f);
    }

    m.X = X0;
    m.st = S(0x282A2E, M_PLAIN, 0.76f);
    m.roundBox(vec3{-0.158f, 0.152f, -0.340f}, vec3{0.040f, 0.019f, 0.185f}, 0.012f);
    m.roundBox(vec3{-0.152f, 0.083f, -0.517f}, vec3{0.043f, 0.056f, 0.012f}, 0.010f);
    m.roundBox(vec3{-0.152f, 0.083f, -0.163f}, vec3{0.043f, 0.056f, 0.012f}, 0.010f);
    m.st = S(0x1B1D20, M_PLAIN, 0.66f);
    m.box(vec3{-0.152f, 0.069f, -0.340f}, vec3{0.015f, 0.068f, 0.172f});

    auto gauge = [&](float z, float y, float rad, float ang, int seg, bool big) {
        vec3 c{-0.1665f, y, z};
        m.st = S(0xBDC2C7, M_METAL, 0.20f, 0.0f, 1.0f);
        m.cyl(c, c + vec3{-0.0125f, 0.0f, 0.0f}, rad, rad * 0.93f, seg, true);
        m.st = S(0x0D0F12, M_PLAIN, 0.55f);
        m.cyl(vec3{-0.1788f, y, z}, vec3{-0.1805f, y, z}, rad * 0.78f, rad * 0.76f, seg, true);
        int nt = big ? 3 : 2;
        m.st = S(0xE9E4D2, M_PLAIN, 0.60f);
        for (int k = 0; k < nt; ++k) {
            float a = -0.5f * PI + ((float)k - 0.5f * (float)(nt - 1)) * (big ? 0.73f : 0.95f);
            m.X = X0 * mTrans(vec3{-0.1816f, y, z}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, a));
            m.box(vec3{0.0f, 0.0f, rad * 0.63f}, vec3{0.0012f, 0.0018f, rad * 0.085f});
        }
        m.st = S(0xD8431A, M_PLAIN, 0.50f);
        float na = ang + rng.r(-0.06f, 0.06f);
        m.X = X0 * mTrans(vec3{-0.1830f, y, z}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, na));
        m.box(vec3{0.0f, 0.0f, rad * 0.30f}, vec3{0.0008f, 0.0018f, rad * 0.36f});
        if (big && z < -0.34f) {
            m.st = S(0xC9C5B4, M_PLAIN, 0.60f);
            m.X = X0;
            m.box(vec3{-0.1816f, y - rad * 0.44f, z}, vec3{0.0012f, rad * 0.16f, rad * 0.42f});
        }
        m.st = S(0x222428, M_PLAIN, 0.55f);
        m.X = X0;
        float hb = big ? 0.0055f : 0.0035f;
        m.box(vec3{-0.1828f, y, z}, vec3{0.0025f, hb, hb});
        m.X = X0;
    };
    gauge(-0.430f, 0.083f, 0.046f, -1.15f, 14, true);
    gauge(-0.250f, 0.083f, 0.046f, -1.90f, 14, true);
    gauge(-0.362f, 0.026f, 0.014f, -1.20f, 10, false);
    gauge(-0.318f, 0.026f, 0.014f, -1.95f, 10, false);
    m.X = X0;
    m.st = S(0x2E8B46, M_PLAIN, 0.50f, 0.6f);
    m.box(vec3{-0.1685f, 0.112f, -0.356f}, vec3{0.0015f, 0.007f, 0.010f});
    m.st = S(0xD08A20, M_PLAIN, 0.50f, 0.6f);
    m.box(vec3{-0.1685f, 0.112f, -0.324f}, vec3{0.0015f, 0.007f, 0.010f});

    rust(vec3{-0.112f, -0.158f, 0.270f}, vec3{0.0015f, 0.008f, 0.020f});
    rust(vec3{-0.112f, -0.132f, -0.220f}, vec3{0.0015f, 0.006f, 0.016f});
    rust(vec3{-0.112f, -0.160f, -0.480f}, vec3{0.0015f, 0.006f, 0.024f});
    rust(vec3{-0.112f, -0.112f, 0.480f}, vec3{0.0015f, 0.004f, 0.028f});

    auto roundVent = [&](float z, float y, float rad) {
        vec3 c{-0.1595f, y, z};
        m.st = S(0x24272B, M_PLAIN, 0.55f);
        m.cyl(c, c + vec3{-0.013f, 0.0f, 0.0f}, rad, rad * 0.95f, 14, true);
        m.st = S(0x0A0B0D, M_PLAIN, 0.85f);
        m.cyl(c + vec3{-0.013f, 0.0f, 0.0f}, c + vec3{-0.015f, 0.0f, 0.0f}, rad * 0.78f, rad * 0.78f, 12, true);
        m.st = S(0x3C4046, M_PLAIN, 0.60f);
        float xs = -0.1760f;
        for (int k = -1; k <= 1; ++k)
            m.box(vec3{xs, y + (float)k * rad * 0.42f, z}, vec3{0.0016f, rad * 0.055f, rad * 0.78f});
        m.box(vec3{xs, y, z}, vec3{0.0016f, rad * 0.78f, rad * 0.055f});
        m.st = S(0xB8BDC2, M_METAL, 0.22f, 0.0f, 1.0f);
        m.cyl(vec3{-0.1740f, y, z}, vec3{-0.1815f, y, z}, rad * 0.17f, rad * 0.13f, 8, true);
    };
    roundVent(-0.593f, -0.020f, 0.040f);
    roundVent(0.605f, -0.020f, 0.038f);

    m.X = X0;
    m.st = S(0x33363B, M_PLAIN, 0.66f);
    m.roundBox(vec3{-0.165f, -0.022f, 0.0f}, vec3{0.012f, 0.070f, 0.105f}, 0.008f);
    auto rectVent = [&](float zc) {
        m.st = S(0x25282C, M_PLAIN, 0.58f);
        m.box(vec3{-0.1800f, 0.0395f, zc}, vec3{0.0040f, 0.0040f, 0.0430f});
        m.box(vec3{-0.1800f, 0.0045f, zc}, vec3{0.0040f, 0.0040f, 0.0430f});
        m.box(vec3{-0.1800f, 0.0220f, zc - 0.0405f}, vec3{0.0040f, 0.0195f, 0.0025f});
        m.box(vec3{-0.1800f, 0.0220f, zc + 0.0405f}, vec3{0.0040f, 0.0195f, 0.0025f});
        m.st = S(0x090A0C, M_PLAIN, 0.85f);
        m.box(vec3{-0.1790f, 0.0220f, zc}, vec3{0.0026f, 0.0160f, 0.0380f});
        m.st = S(0x41454B, M_PLAIN, 0.60f);
        for (int k = -1; k <= 1; ++k)
            m.box(vec3{-0.1827f, 0.0220f + (float)k * 0.010f, zc}, vec3{0.0014f, 0.0022f, 0.0360f});
    };
    rectVent(-0.050f);
    rectVent(0.050f);
    m.st = S(0xB02018, M_PLAIN, 0.52f);
    m.box(vec3{-0.1802f, 0.244f * 0.10f, 0.0f}, vec3{0.0040f, 0.008f, 0.006f});

    m.st = S(0x17191C, M_PLAIN, 0.55f);
    m.roundBox(vec3{-0.182f, -0.028f, 0.0f}, vec3{0.010f, 0.021f, 0.082f}, 0.004f);
    m.st = S(0x0E1A16, M_PLAIN, 0.30f);
    m.box(vec3{-0.1930f, -0.024f, -0.016f}, vec3{0.0015f, 0.0060f, 0.022f});
    m.st = S(0xE8A030, M_PLAIN, 0.50f, 1.0f);
    m.box(vec3{-0.1950f, -0.0225f, -0.012f}, vec3{0.0008f, 0.0018f, 0.0070f});
    m.st = S(0x08090A, M_PLAIN, 0.80f);
    m.box(vec3{-0.1930f, -0.0130f, 0.018f}, vec3{0.0015f, 0.0030f, 0.036f});
    m.st = S(0x2E3136, M_PLAIN, 0.55f);
    float bz[4] = {-0.036f, -0.012f, 0.012f, 0.036f};
    for (int k = 0; k < 4; ++k)
        m.box(vec3{-0.1930f, -0.041f, bz[k]}, vec3{0.0025f, 0.004f, 0.008f});
    m.st = S(0x24262A, M_PLAIN, 0.55f);
    for (int k = -1; k <= 1; k += 2)
        m.cyl(vec3{-0.1915f, -0.028f, 0.066f * (float)k}, vec3{-0.1985f, -0.028f, 0.066f * (float)k}, 0.010f, 0.0085f, 10, true);
    m.st = S(0x3E4146, M_PLAIN, 0.58f);
    for (int k = -1; k <= 1; ++k)
        m.cyl(vec3{-0.1765f, -0.071f, (float)k * 0.058f}, vec3{-0.1860f, -0.071f, (float)k * 0.058f}, 0.0082f, 0.0072f, 8, true);

    m.st = S(0x3A3D42, M_PLAIN, 0.60f);
    m.box(vec3{-0.165f, 0.003f, 0.380f}, vec3{0.005f, 0.006f, 0.170f});
    m.box(vec3{-0.165f, -0.099f, 0.380f}, vec3{0.005f, 0.006f, 0.170f});
    m.box(vec3{-0.165f, -0.048f, 0.217f}, vec3{0.005f, 0.045f, 0.007f});
    m.box(vec3{-0.165f, -0.048f, 0.543f}, vec3{0.005f, 0.045f, 0.007f});
    m.st = S(0x0E0F11, M_PLAIN, 0.85f);
    m.box(vec3{-0.161f, -0.048f, 0.380f}, vec3{0.002f, 0.044f, 0.154f});
    m.st = S(0x23252A, M_PLAIN, 0.60f);
    m.box(vec3{-0.164f, -0.087f, 0.440f}, vec3{0.004f, 0.006f, 0.014f});
    m.st = S(0xD8CFB4, M_PLAIN, 0.72f);
    m.box(vec3{-0.164f, -0.081f, 0.300f}, vec3{0.003f, 0.012f, 0.024f});
    m.st = S(0x7A7E83, M_METAL, 0.50f, 0.0f, 0.8f);
    m.cyl(vec3{-0.164f, -0.101f, 0.228f}, vec3{-0.164f, -0.101f, 0.258f}, 0.006f, 0.006f, 8, true);
    m.cyl(vec3{-0.164f, -0.101f, 0.502f}, vec3{-0.164f, -0.101f, 0.532f}, 0.006f, 0.006f, 8, true);
    float lidA = 0.220f + rng.r(0.0f, 0.020f);
    m.X = X0 * mTrans(vec3{-0.160f, -0.101f, 0.380f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, lidA));
    m.st = S(0x2A2D31, M_PLAIN, 0.68f);
    m.roundBox(vec3{-0.006f, 0.047f, 0.0f}, vec3{0.006f, 0.047f, 0.160f}, 0.005f);
    m.st = S(0x1E2023, M_PLAIN, 0.55f);
    m.box(vec3{-0.0135f, 0.086f, 0.0f}, vec3{0.0035f, 0.006f, 0.022f});
    m.X = X0;
    m.st = S(0x5C3A1F, M_WOOD, 0.60f);
    m.box(vec3{-0.1635f, 0.022f, 0.380f}, vec3{0.0045f, 0.010f, 0.172f});

    for (int k = -1; k <= 1; ++k) {
        float zc = (float)k * 0.38f;
        m.st = S(0x0C0D0F, M_PLAIN, 0.85f);
        m.box(vec3{0.154f, 0.1358f, zc}, vec3{0.022f, 0.0022f, 0.112f});
        m.st = S(0x3B3E44, M_PLAIN, 0.60f);
        for (int j = -1; j <= 1; j += 2)
            m.box(vec3{0.154f, 0.1386f, zc + (float)j * 0.045f}, vec3{0.019f, 0.0022f, 0.0018f});
    }
    for (int s = -1; s <= 1; s += 2) {
        float zc = (s < 0) ? -0.560f : 0.560f;
        m.st = S(0x0C0D0F, M_PLAIN, 0.85f);
        m.box(vec3{0.100f, 0.1358f, zc}, vec3{0.040f, 0.0022f, 0.055f});
        m.st = S(0x3B3E44, M_PLAIN, 0.60f);
        for (int j = -1; j <= 1; j += 2)
            m.box(vec3{0.100f, 0.1386f, zc + (float)j * 0.020f}, vec3{0.036f, 0.0022f, 0.0018f});
    }

    m.st = S(0x2F3237, M_PLAIN, 0.65f);
    m.box(vec3{-0.1125f, -0.137f, -0.360f}, vec3{0.004f, 0.028f, 0.075f});
    m.st = S(0x9EA3A8, M_METAL, 0.50f, 0.0f, 0.8f);
    m.box(vec3{-0.1170f, -0.137f, -0.415f}, vec3{0.0015f, 0.005f, 0.005f});
    m.box(vec3{-0.1170f, -0.137f, -0.305f}, vec3{0.0015f, 0.005f, 0.005f});
    m.st = S(0x3A3D42, M_PLAIN, 0.62f);
    m.box(vec3{-0.145f, -0.109f, -0.500f}, vec3{0.018f, 0.007f, 0.022f});
    m.st = S(0x1C1E21, M_PLAIN, 0.62f);
    m.box(vec3{-0.166f, -0.1205f, -0.500f}, vec3{0.024f, 0.0055f, 0.014f});

    m.st = S(0x151517, M_RUBBER, 0.82f);
    m.box(vec3{-0.128f, -0.098f, 0.005f}, vec3{0.014f, 0.010f, 0.055f});
    m.st = S(0xC9C1A8, M_PLAIN, 0.62f);
    m.box(vec3{-0.116f, -0.150f, 0.055f}, vec3{0.008f, 0.016f, 0.036f});
    m.box(vec3{-0.113f, -0.148f, -0.110f}, vec3{0.006f, 0.020f, 0.030f});
    m.box(vec3{-0.113f, -0.158f, 0.160f}, vec3{0.006f, 0.014f, 0.024f});
    m.box(vec3{-0.129f, -0.150f, 0.032f}, vec3{0.007f, 0.006f, 0.009f});
    m.box(vec3{-0.129f, -0.150f, 0.055f}, vec3{0.007f, 0.006f, 0.009f});
    m.box(vec3{-0.129f, -0.150f, 0.078f}, vec3{0.007f, 0.006f, 0.009f});

    m.st = S(0xA82222, M_RUBBER, 0.72f);
    m.tube({vec3{-0.132f,-0.102f,-0.032f}, vec3{-0.146f,-0.122f,-0.044f}, vec3{-0.158f,-0.146f,-0.034f}, vec3{-0.150f,-0.163f,-0.008f}, vec3{-0.127f,-0.160f,0.012f}, vec3{-0.129f,-0.150f,0.032f}}, 0.006f, 7);
    m.st = S(0xC9A21E, M_RUBBER, 0.72f);
    m.tube({vec3{-0.132f,-0.102f,-0.018f}, vec3{-0.142f,-0.130f,-0.025f}, vec3{-0.160f,-0.152f,-0.010f}, vec3{-0.162f,-0.166f,0.015f}, vec3{-0.142f,-0.167f,0.040f}, vec3{-0.130f,-0.160f,0.055f}, vec3{-0.129f,-0.150f,0.055f}}, 0.005f, 7);
    m.st = S(0x1E3F7A, M_RUBBER, 0.74f);
    m.tube({vec3{-0.132f,-0.102f,-0.004f}, vec3{-0.148f,-0.126f,0.005f}, vec3{-0.165f,-0.150f,0.022f}, vec3{-0.158f,-0.163f,0.048f}, vec3{-0.138f,-0.162f,0.070f}, vec3{-0.129f,-0.150f,0.078f}}, 0.0045f, 6);
    m.st = S(0x18181A, M_RUBBER, 0.78f);
    m.tube({vec3{-0.134f,-0.102f,0.010f}, vec3{-0.146f,-0.124f,-0.002f}, vec3{-0.162f,-0.144f,-0.025f}, vec3{-0.160f,-0.161f,-0.058f}, vec3{-0.138f,-0.164f,-0.090f}, vec3{-0.112f,-0.156f,-0.108f}, vec3{-0.111f,-0.145f,-0.110f}}, 0.006f, 7);
    m.st = S(0x6E4A26, M_RUBBER, 0.74f);
    m.tube({vec3{-0.134f,-0.102f,0.026f}, vec3{-0.150f,-0.126f,0.020f}, vec3{-0.168f,-0.148f,0.000f}, vec3{-0.166f,-0.164f,-0.032f}, vec3{-0.146f,-0.167f,-0.072f}, vec3{-0.116f,-0.152f,-0.100f}, vec3{-0.112f,-0.138f,-0.105f}}, 0.005f, 6);
    m.st = S(0xCEC9B8, M_RUBBER, 0.74f);
    m.tube({vec3{-0.134f,-0.102f,0.040f}, vec3{-0.148f,-0.127f,0.052f}, vec3{-0.165f,-0.146f,0.085f}, vec3{-0.168f,-0.163f,0.125f}, vec3{-0.145f,-0.167f,0.158f}, vec3{-0.112f,-0.158f,0.160f}}, 0.004f, 6);

    m.X = X0;
}
static void dsBikeEngine(MB &m) {
  if (NightMesh::append<grid_placed_dsBikeEngine>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(123);
    const Finish cast = S(0x8D9294, M_METAL, 0.66f, 0.0f, 0.45f);
    const Finish castDark = S(0x707678, M_METAL, 0.72f, 0.0f, 0.35f);
    const Finish castLight = S(0x9BA0A1, M_METAL, 0.60f, 0.0f, 0.55f);
    const Finish steel = S(0x565A5D, M_METAL, 0.56f, 0.0f, 0.80f);
    const Finish bolt = S(0xAFB3B5, M_METAL, 0.47f, 0.0f, 0.85f);
    const Finish pipeMat = S(0xC0B091, M_METAL, 0.50f, 0.0f, 0.85f);

    m.st = cast;
    m.roundBox(vec3{-0.035f, -0.135f, 0.0f}, vec3{0.165f, 0.072f, 0.148f}, 0.018f);
    m.roundBox(vec3{-0.135f, -0.085f, 0.0f}, vec3{0.060f, 0.055f, 0.128f}, 0.012f);
    m.st = castDark;
    m.roundBox(vec3{-0.020f, -0.192f, 0.0f}, vec3{0.135f, 0.018f, 0.112f}, 0.010f);
    m.st = cast;
    m.box(vec3{0.050f, -0.055f, 0.0f}, vec3{0.078f, 0.008f, 0.178f});

    m.st = S(0x7E8486, M_METAL, 0.70f, 0.0f, 0.40f);
    for (int i = 0; i < 3; i++) {
        float x = 0.035f + 0.0385f * i;
        m.box(vec3{x, -0.118f, 0.148f}, vec3{0.0055f, 0.046f, 0.004f});
        m.box(vec3{x, -0.118f, -0.148f}, vec3{0.0055f, 0.046f, 0.004f});
    }
    m.box(vec3{-0.180f, -0.118f, 0.148f}, vec3{0.0055f, 0.046f, 0.004f});

    const float zi[4] = {-0.1425f, -0.0475f, 0.0475f, 0.1425f};
    m.st = castDark;
    for (int i = 0; i < 4; i++)
        m.cyl(vec3{0.050f, -0.050f, zi[i]}, vec3{0.050f, 0.078f, zi[i]}, 0.0385f, 0.0385f, 14, true);
    m.st = S(0x7C8284, M_METAL, 0.72f, 0.0f, 0.35f);
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 5; j++) {
            float y = -0.040f + j * 0.023f;
            float rad = rng.r(0.0450f, 0.0473f);
            m.cyl(vec3{0.050f, y - 0.003f, zi[i]}, vec3{0.050f, y + 0.003f, zi[i]}, rad, rad, 12, true);
        }
    }

    m.st = castLight;
    m.roundBox(vec3{0.050f, 0.100f, 0.0f}, vec3{0.072f, 0.040f, 0.188f}, 0.012f);
    m.st = S(0x7F8587, M_METAL, 0.70f, 0.0f, 0.40f);
    for (int j = 0; j < 4; j++)
        m.box(vec3{0.050f, 0.072f + j * 0.0195f, 0.0f}, vec3{0.068f, 0.0026f, 0.194f});

    m.st = S(0x42484B, M_METAL, 0.56f, 0.0f, 0.35f);
    m.roundBox(vec3{0.050f, 0.158f, 0.0f}, vec3{0.052f, 0.020f, 0.165f}, 0.008f);
    m.st = S(0x393F42, M_METAL, 0.60f, 0.0f, 0.35f);
    for (int i = 0; i < 2; i++)
        m.box(vec3{0.026f + 0.048f * i, 0.181f, 0.0f}, vec3{0.008f, 0.006f, 0.155f});
    m.st = bolt;
    for (int i = 0; i < 8; i++) {
        float bx = (i < 4) ? 0.0125f : 0.0875f;
        float bz = -0.145f + (i % 4) * 0.0966667f;
        m.cyl(vec3{bx, 0.174f, bz}, vec3{bx, 0.187f, bz}, 0.0055f, 0.0055f, 6, true);
    }
    m.st = S(0x353B3E, M_METAL, 0.55f, 0.0f, 0.40f);
    m.cyl(vec3{0.050f, 0.175f, 0.095f}, vec3{0.050f, 0.190f, 0.095f}, 0.0145f, 0.0140f, 12, true);

    m.st = S(0x757B7D, M_METAL, 0.62f, 0.0f, 0.45f);
    for (int i = 0; i < 4; i++) {
        m.box(vec3{-0.026f, 0.100f, zi[i]}, vec3{0.007f, 0.028f, 0.028f});
        m.cyl(vec3{-0.028f, 0.100f, zi[i]}, vec3{-0.078f, 0.100f, zi[i]}, 0.0245f, 0.0205f, 12, true);
        m.cyl(vec3{-0.078f, 0.100f, zi[i]}, vec3{-0.090f, 0.100f, zi[i]}, 0.0240f, 0.0265f, 12, true);
    }

    m.st = pipeMat;
    for (int i = 0; i < 4; i++) {
        float z = zi[i];
        m.cyl(vec3{0.108f, 0.100f, z}, vec3{0.134f, 0.100f, z}, 0.021f, 0.021f, 12, true);
        float z1 = z * 1.15f, z2 = z * 1.20f, z3 = z * 1.22f;
        std::vector<vec3> pts;
        pts.push_back(vec3{0.126f, 0.100f, z});
        pts.push_back(vec3{0.170f, 0.100f, z1});
        pts.push_back(vec3{0.205f, 0.088f, z2});
        pts.push_back(vec3{0.230f, 0.050f, z3});
        pts.push_back(vec3{0.247f, -0.002f, z3});
        pts.push_back(vec3{0.248f, -0.065f, z3});
        pts.push_back(vec3{0.239f, -0.125f, z3});
        pts.push_back(vec3{0.212f, -0.175f, z3});
        m.tube(pts, 0.013f, 9);
    }

    m.st = S(0xA3A7A8, M_METAL, 0.50f, 0.0f, 0.65f);
    m.cyl(vec3{-0.070f, -0.125f, 0.140f}, vec3{-0.070f, -0.125f, 0.188f}, 0.080f, 0.076f, 18, true);
    m.st = S(0x8B9092, M_METAL, 0.55f, 0.0f, 0.55f);
    m.cyl(vec3{-0.070f, -0.125f, 0.182f}, vec3{-0.070f, -0.125f, 0.196f}, 0.036f, 0.032f, 14, true);
    m.st = bolt;
    for (int i = 0; i < 8; i++) {
        float a = TAU * i / 8.0f + 0.20f;
        float cx = -0.070f + 0.064f * cosf(a), cy = -0.125f + 0.064f * sinf(a);
        m.cyl(vec3{cx, cy, 0.184f}, vec3{cx, cy, 0.196f}, 0.0060f, 0.0060f, 6, true);
    }
    m.cyl(vec3{-0.070f, -0.125f, 0.194f}, vec3{-0.070f, -0.125f, 0.199f}, 0.011f, 0.010f, 8, true);

    m.st = S(0x989C9E, M_METAL, 0.54f, 0.0f, 0.60f);
    m.cyl(vec3{-0.140f, -0.135f, -0.143f}, vec3{-0.140f, -0.135f, -0.166f}, 0.068f, 0.062f, 16, true);
    m.st = bolt;
    for (int i = 0; i < 6; i++) {
        float a = TAU * i / 6.0f + 0.25f;
        float cx = -0.140f + 0.052f * cosf(a), cy = -0.135f + 0.052f * sinf(a);
        m.cyl(vec3{cx, cy, -0.163f}, vec3{cx, cy, -0.172f}, 0.0055f, 0.0055f, 6, true);
    }

    m.st = steel;
    m.cyl(vec3{-0.020f, -0.125f, -0.138f}, vec3{-0.020f, -0.125f, -0.190f}, 0.017f, 0.015f, 12, true);
    m.cyl(vec3{-0.020f, -0.125f, -0.190f}, vec3{-0.020f, -0.125f, -0.176f}, 0.043f, 0.043f, 18, true);
    m.st = bolt;
    m.cyl(vec3{-0.020f, -0.125f, -0.190f}, vec3{-0.020f, -0.125f, -0.198f}, 0.011f, 0.010f, 8, true);
    m.st = steel;
    for (int i = 0; i < 16; i++) {
        float a = TAU * i / 16.0f;
        m.X = X0 * mTrans(vec3{-0.020f + 0.047f * cosf(a), -0.125f + 0.047f * sinf(a), -0.183f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, a));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0045f, 0.0050f, 0.0045f});
    }
    m.X = X0;

    m.cyl(vec3{-0.155f, -0.175f, -0.138f}, vec3{-0.155f, -0.175f, -0.190f}, 0.013f, 0.012f, 12, true);
    m.cyl(vec3{-0.155f, -0.175f, -0.190f}, vec3{-0.155f, -0.175f, -0.178f}, 0.0225f, 0.0225f, 14, true);
    m.st = bolt;
    m.cyl(vec3{-0.155f, -0.175f, -0.190f}, vec3{-0.155f, -0.175f, -0.198f}, 0.0085f, 0.0080f, 8, true);
    m.st = steel;
    for (int i = 0; i < 10; i++) {
        float a = TAU * i / 10.0f;
        m.X = X0 * mTrans(vec3{-0.155f + 0.0262f * cosf(a), -0.175f + 0.0262f * sinf(a), -0.183f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, a));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0042f, 0.0040f, 0.0045f});
    }
    m.X = X0;

    m.st = steel;
    const float Ax = -0.020f, Ay = -0.125f, rA = 0.051f;
    const float Bx = -0.155f, By = -0.175f, rB = 0.030f;
    const float zc = -0.183f;
    float ddx = Bx - Ax, ddy = By - Ay;
    float dl = sqrtf(ddx * ddx + ddy * ddy);
    float ux = ddx / dl, uy = ddy / dl;
    float kk = (rA - rB) / dl;
    float ss = sqrtf(1.0f - kk * kk);
    float nux = kk * ux + ss * uy, nuy = kk * uy - ss * ux;
    float ndx = kk * ux - ss * uy, ndy = kk * uy + ss * ux;
    float t0x = Ax + rA * nux, t0y = Ay + rA * nuy;
    float t1x = Bx + rB * nux, t1y = By + rB * nuy;
    float b0x = Bx + rB * ndx, b0y = By + rB * ndy;
    float b1x = Ax + rA * ndx, b1y = Ay + rA * ndy;
    std::vector<vec3> P;
    for (int i = 0; i <= 6; i++) {
        float t = i / 6.0f;
        P.push_back(vec3{t0x + (t1x - t0x) * t, t0y + (t1y - t0y) * t, zc});
    }
    float aU = atan2f(nuy, nux);
    float aB = atan2f(ndy, ndx);
    if (aB < aU) aB += TAU;
    for (int i = 1; i <= 8; i++) {
        float a = aU + (aB - aU) * (i / 8.0f);
        P.push_back(vec3{Bx + rB * cosf(a), By + rB * sinf(a), zc});
    }
    for (int i = 1; i <= 6; i++) {
        float t = i / 6.0f;
        P.push_back(vec3{b0x + (b1x - b0x) * t, b0y + (b1y - b0y) * t, zc});
    }
    float aA0 = atan2f(ndy, ndx);
    float aA1 = atan2f(nuy, nux);
    if (aA1 < aA0) aA1 += TAU;
    for (int i = 1; i <= 10; i++) {
        float a = aA0 + (aA1 - aA0) * (i / 10.0f);
        P.push_back(vec3{Ax + rA * cosf(a), Ay + rA * sinf(a), zc});
    }
    float pitch = 0.017f, dist = 0.0f, nextD = 0.0f;
    for (int i = 0; i + 1 < (int)P.size(); i++) {
        float sx = P[i + 1].x - P[i].x, sy = P[i + 1].y - P[i].y;
        float L = sqrtf(sx * sx + sy * sy);
        while (nextD < dist + L - 0.0005f) {
            float t = (nextD - dist) / L;
            float px = P[i].x + sx * t, py = P[i].y + sy * t;
            float ang = atan2f(sy, sx);
            m.X = X0 * mTrans(vec3{px, py, zc}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, ang));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0095f, 0.0042f, 0.0055f});
            m.cyl(vec3{0.0f, 0.0f, -0.0065f}, vec3{0.0f, 0.0f, 0.0065f}, 0.0032f, 0.0032f, 6, true);
            nextD += pitch;
        }
        dist += L;
    }
    m.X = X0;

    m.st = castLight;
    m.cyl(vec3{-0.194f, -0.168f, 0.040f}, vec3{-0.212f, -0.168f, 0.040f}, 0.036f, 0.034f, 14, true);
    m.st = S(0x27333C, M_CARPAINT, 0.55f, 0.0f, 0.15f);
    m.cyl(vec3{-0.208f, -0.168f, 0.040f}, vec3{-0.256f, -0.168f, 0.040f}, 0.033f, 0.030f, 16, true);
    m.st = bolt;
    m.cyl(vec3{-0.256f, -0.168f, 0.040f}, vec3{-0.266f, -0.168f, 0.040f}, 0.011f, 0.010f, 8, true);

    m.st = S(0x4B4F52, M_METAL, 0.60f, 0.0f, 0.40f);
    m.cyl(vec3{-0.085f, -0.032f, 0.085f}, vec3{-0.182f, -0.032f, 0.085f}, 0.028f, 0.028f, 14, true);
    m.st = S(0x3D4144, M_METAL, 0.58f, 0.0f, 0.45f);
    m.cyl(vec3{-0.103f, -0.032f, 0.085f}, vec3{-0.111f, -0.032f, 0.085f}, 0.0305f, 0.0305f, 12, true);
    m.cyl(vec3{-0.158f, -0.032f, 0.085f}, vec3{-0.166f, -0.032f, 0.085f}, 0.0305f, 0.0305f, 12, true);
    m.st = bolt;
    m.cyl(vec3{-0.182f, -0.032f, 0.085f}, vec3{-0.192f, -0.032f, 0.085f}, 0.013f, 0.012f, 8, true);

    m.st = castLight;
    m.cyl(vec3{0.124f, -0.170f, -0.090f}, vec3{0.152f, -0.170f, -0.090f}, 0.012f, 0.011f, 10, true);
    m.st = bolt;
    m.cyl(vec3{-0.150f, -0.198f, 0.070f}, vec3{-0.164f, -0.198f, 0.070f}, 0.010f, 0.009f, 8, true);

    m.X = X0;
}
static void dsBikeWheel(MB &m) {
  if (NightMesh::append<grid_placed_dsBikeWheel>(m, 123u)) return;
    const mat4 X0 = m.X;
    const float TT = (float)TAU;
    Rng rng(9173);

    auto ring = [TT](float R, float z, int n) {
        std::vector<vec3> p;
        p.reserve(n + 1);
        for (int i = 0; i <= n; ++i) {
            float a = TT * (float)i / (float)n;
            p.push_back(vec3{R * std::cos(a), R * std::sin(a), z});
        }
        return p;
    };

    m.X = X0;
    m.st = S(0x18191C, M_RUBBER, 0.94f, 0.0f, 0.0f);
    m.tube(ring(0.235f, 0.0f, 32), 0.075f, 16);

    m.st = S(0x111214, M_RUBBER, 0.97f, 0.0f, 0.0f);
    for (int row = 0; row < 2; ++row) {
        float zc = (row == 0) ? -0.032f : 0.032f;
        float tilt = (row == 0) ? 0.38f : -0.38f;
        float ph = (row == 0) ? 0.0f : TT / 40.0f;
        for (int i = 0; i < 20; ++i) {
            float a = ph + TT * (float)i / 20.0f + rng.r(-0.008f, 0.008f);
            float rad = 0.2885f + rng.r(0.0f, 0.0010f);
            float hw = rng.r(0.0115f, 0.0155f);
            m.X = X0 * mTrans(vec3{rad * std::cos(a), rad * std::sin(a), zc})
                      * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, a))
                      * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, tilt));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0145f, hw, 0.0155f});
        }
    }
    m.X = X0;

    m.st = S(0x2C3036, M_METAL, 0.48f, 0.0f, 0.85f);
    m.tube(ring(0.152f, 0.0f, 28), 0.012f, 10);

    m.st = S(0x3A3D42, M_METAL, 0.55f, 0.0f, 0.70f);
    float va = 0.98f;
    m.cyl(vec3{0.143f * std::cos(va), 0.143f * std::sin(va), 0.0f},
          vec3{0.120f * std::cos(va), 0.120f * std::sin(va), 0.0f},
          0.0045f, 0.0035f, 6, true);

    m.st = S(0x363A41, M_METAL, 0.50f, 0.0f, 0.80f);
    for (int k = 0; k < 5; ++k) {
        float a = 0.35f + TT * (float)k / 5.0f + rng.r(-0.010f, 0.010f);
        float cs = std::cos(a), sn = std::sin(a);
        float r0 = 0.034f + rng.r(-0.002f, 0.002f);
        float r1 = 0.150f + rng.r(-0.001f, 0.001f);
        m.cyl(vec3{r0 * cs, r0 * sn, 0.0f}, vec3{r1 * cs, r1 * sn, 0.0f}, 0.0135f, 0.0075f, 10, true);
    }

    m.st = S(0x4A4E55, M_METAL, 0.52f, 0.0f, 0.80f);
    m.cyl(vec3{0.0f, 0.0f, -0.068f}, vec3{0.0f, 0.0f, 0.052f}, 0.042f, 0.046f, 16, true);
    m.st = S(0x3B3F46, M_METAL, 0.50f, 0.0f, 0.85f);
    m.cyl(vec3{0.0f, 0.0f, 0.030f}, vec3{0.0f, 0.0f, 0.054f}, 0.074f, 0.072f, 20, true);
    m.cyl(vec3{0.0f, 0.0f, -0.056f}, vec3{0.0f, 0.0f, -0.030f}, 0.058f, 0.060f, 20, true);
    m.st = S(0x5D6269, M_METAL, 0.48f, 0.0f, 0.90f);
    m.cyl(vec3{0.0f, 0.0f, 0.050f}, vec3{0.0f, 0.0f, 0.078f}, 0.023f, 0.021f, 12, true);
    m.cyl(vec3{0.0f, 0.0f, -0.078f}, vec3{0.0f, 0.0f, -0.050f}, 0.021f, 0.023f, 12, true);
    m.st = S(0x7F848C, M_METAL, 0.46f, 0.0f, 0.95f);
    m.cyl(vec3{0.0f, 0.0f, -0.096f}, vec3{0.0f, 0.0f, 0.096f}, 0.015f, 0.015f, 12, true);
    m.st = S(0x8A8F96, M_METAL, 0.47f, 0.0f, 0.92f);
    m.cyl(vec3{0.0f, 0.0f, 0.078f}, vec3{0.0f, 0.0f, 0.094f}, 0.025f, 0.024f, 6, true);
    m.cyl(vec3{0.0f, 0.0f, -0.094f}, vec3{0.0f, 0.0f, -0.078f}, 0.024f, 0.025f, 6, true);

    const float zl = 0.054f, zh = 0.060f;
    const int NS = 42;
    const float rr[6] = {0.060f, 0.076f, 0.092f, 0.108f, 0.124f, 0.140f};
    m.st = S(0xB6BBC2, M_METAL, 0.46f, 0.0f, 0.92f);
    for (int i = 0; i < NS; ++i) {
        float a0 = TT * (float)i / (float)NS;
        float a1 = TT * (float)(i + 1) / (float)NS;
        float c0 = std::cos(a0), s0 = std::sin(a0);
        float c1 = std::cos(a1), s1 = std::sin(a1);
        for (int j = 0; j < 5; ++j) {
            bool hole = ((j == 1 && i % 3 == 1) || (j == 3 && i % 3 == 2));
            float r0 = rr[j], r1 = rr[j + 1];
            if (hole) {
                m.quad(vec3{r0 * c0, r0 * s0, zl}, vec3{r0 * c1, r0 * s1, zl}, vec3{r0 * c1, r0 * s1, zh}, vec3{r0 * c0, r0 * s0, zh});
                m.quad(vec3{r1 * c0, r1 * s0, zl}, vec3{r1 * c0, r1 * s0, zh}, vec3{r1 * c1, r1 * s1, zh}, vec3{r1 * c1, r1 * s1, zl});
                m.quad(vec3{r0 * c0, r0 * s0, zl}, vec3{r0 * c0, r0 * s0, zh}, vec3{r1 * c0, r1 * s0, zh}, vec3{r1 * c0, r1 * s0, zl});
                m.quad(vec3{r0 * c1, r0 * s1, zl}, vec3{r1 * c1, r1 * s1, zl}, vec3{r1 * c1, r1 * s1, zh}, vec3{r0 * c1, r0 * s1, zh});
                continue;
            }
            m.quad(vec3{r0 * c0, r0 * s0, zh}, vec3{r1 * c0, r1 * s0, zh}, vec3{r1 * c1, r1 * s1, zh}, vec3{r0 * c1, r0 * s1, zh});
            m.quad(vec3{r0 * c0, r0 * s0, zl}, vec3{r0 * c1, r0 * s1, zl}, vec3{r1 * c1, r1 * s1, zl}, vec3{r1 * c0, r1 * s0, zl});
        }
        float ro = rr[5], ri = rr[0];
        m.quad(vec3{ro * c0, ro * s0, zl}, vec3{ro * c1, ro * s1, zl}, vec3{ro * c1, ro * s1, zh}, vec3{ro * c0, ro * s0, zh});
        m.quad(vec3{ri * c0, ri * s0, zl}, vec3{ri * c0, ri * s0, zh}, vec3{ri * c1, ri * s1, zh}, vec3{ri * c1, ri * s1, zl});
    }

    for (int k = 0; k < 8; ++k) {
        float a = 0.16f + TT * (float)k / 8.0f + rng.r(-0.03f, 0.03f);
        float rb = 0.068f + rng.r(-0.0008f, 0.0008f);
        float x = rb * std::cos(a), y = rb * std::sin(a);
        if (k % 3 == 1) {
            m.st = S(0x84604A, M_METAL, 0.68f, 0.0f, 0.45f);
        } else {
            m.st = S(0x9EA4AC, M_METAL, 0.48f, 0.0f, 0.90f);
        }
        m.cyl(vec3{x, y, 0.058f}, vec3{x, y, 0.066f}, 0.0060f, 0.0052f, 6, true);
    }

    float ca = 2.25f;
    mat4 Rc = mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, ca));
    m.X = X0 * Rc;
    m.st = S(0xA8271C, M_CARPAINT, 0.52f, 0.0f, 0.35f);
    m.roundBox(vec3{0.122f, 0.0f, 0.0445f}, vec3{0.027f, 0.043f, 0.0095f}, 0.003f);
    m.roundBox(vec3{0.122f, 0.0f, 0.0695f}, vec3{0.027f, 0.043f, 0.0095f}, 0.003f);
    m.roundBox(vec3{0.148f, 0.0f, 0.057f}, vec3{0.011f, 0.041f, 0.0235f}, 0.003f);
    m.st = S(0x9EA4AC, M_METAL, 0.48f, 0.0f, 0.90f);
    for (int k = 0; k < 4; ++k) {
        float ty = (k & 1) ? 0.029f : -0.029f;
        if (k < 2) {
            m.cyl(vec3{0.118f, ty, 0.079f}, vec3{0.118f, ty, 0.089f}, 0.0055f, 0.0055f, 6, true);
        } else {
            m.cyl(vec3{0.118f, ty, 0.035f}, vec3{0.118f, ty, 0.025f}, 0.0055f, 0.0055f, 6, true);
        }
    }
    m.X = X0;
}
static void dsBikeTank(MB &m, unsigned farbe) {
  if (NightMesh::append<grid_placed_dsBikeTank>(m, 123u, farbe)) return;
    const mat4 X0 = m.X;
    Rng rng(123);
    const float T0 = -0.112f, T1 = 0.492f;
    const float KX[9] = {-0.112f, -0.070f, -0.015f, 0.045f, 0.110f, 0.190f, 0.280f, 0.390f, 0.492f};
    const float KW[9] = {0.072f, 0.120f, 0.148f, 0.155f, 0.156f, 0.151f, 0.130f, 0.091f, 0.036f};
    const float KH[9] = {0.072f, 0.108f, 0.126f, 0.134f, 0.132f, 0.124f, 0.107f, 0.082f, 0.036f};
    const float KY[9] = {0.050f, 0.037f, 0.029f, 0.023f, 0.021f, 0.023f, 0.027f, 0.034f, 0.041f};
    auto profAt = [&](float x, float &w, float &h, float &yc) {
        int k = 0;
        while (k < 7 && x > KX[k + 1]) ++k;
        float t = clampf((x - KX[k]) / (KX[k + 1] - KX[k]), 0.0f, 1.0f);
        t = t * t * (3.0f - 2.0f * t);
        w = KW[k] + (KW[k + 1] - KW[k]) * t;
        h = KH[k] + (KH[k + 1] - KH[k]) * t;
        yc = KY[k] + (KY[k + 1] - KY[k]) * t;
    };
    float dentX = rng.r(0.300f, 0.370f);
    float dentA = rng.r(0.050f, 0.072f);
    auto tankPt = [&](float x, float th, float off) -> vec3 {
        float w, h, yc;
        profAt(x, w, h, yc);
        float ct = cosf(th), st = sinf(th);
        float u = clampf((x - T0) / (T1 - T0), 0.0f, 1.0f);
        float edge = clampf(fminf(u, 1.0f - u) / 0.10f, 0.0f, 1.0f);
        edge = edge * edge * (3.0f - 2.0f * edge);
        float sgnS = (st < 0.0f) ? -1.0f : 1.0f;
        float sgnC = (ct < 0.0f) ? -1.0f : 1.0f;
        float zE = w * st, yE = yc + h * ct;
        float zS = w * sgnS * powf(fabsf(st), 0.88f);
        float yS = yc + h * sgnC * powf(fabsf(ct), 0.88f);
        float zz = zE + (zS - zE) * edge;
        float yy = yE + (yS - yE) * edge;
        float ddx = (x - dentX) / 0.055f;
        float ddt = (th + 1.15f) / 0.32f;
        float dent = expf(-ddx * ddx - ddt * ddt) * edge;
        zz *= 1.0f - dentA * dent;
        yy = yc + (yy - yc) * (1.0f - dentA * 0.40f * dent);
        float kx = (x - 0.020f) / 0.095f;
        float ky = (yy - (yc - 0.042f)) / 0.060f;
        float ind = expf(-kx * kx - ky * ky) * edge;
        float sa = clampf((fabsf(zz) - 0.045f) / 0.060f, 0.0f, 1.0f);
        zz -= ((zz < 0.0f) ? -1.0f : 1.0f) * 0.026f * ind * sa;
        if (off != 0.0f) {
            float oy = yy - yc, oz = zz;
            float l = sqrtf(oy * oy + oz * oz);
            if (l > 0.0001f) {
                yy += oy / l * off;
                zz += oz / l * off;
            }
        }
        return vec3{x, yy, zz};
    };
    const int NX = 17, NT = 24;
    float TH[NT];
    TH[0] = 0.0f;
    TH[1] = 0.145f;
    for (int k = 2; k <= 12; ++k) TH[k] = 0.145f + (PI - 0.145f) * float(k - 1) / 11.0f;
    for (int k = 1; k <= 11; ++k) TH[NT - k] = TAU - TH[k];
    vec3 P[NX][NT];
    for (int i = 0; i < NX; ++i) {
        float x = T0 + (T1 - T0) * float(i) / float(NX - 1);
        for (int j = 0; j < NT; ++j) P[i][j] = tankPt(x, TH[j], 0.0f);
    }
    for (int i = 0; i < NX - 1; ++i) {
        for (int j = 0; j < NT; ++j) {
            bool pad = (i >= 2 && i <= 4) && ((j >= 6 && j <= 7) || (j >= 16 && j <= 17));
            bool stripe = (j == 0 || j == NT - 1);
            bool under = (j == 11 || j == 12);
            bool rustF = (i == 5 && j == 9) || (i == 11 && j == 14);
            if (pad) m.st = S(0x17181A, M_RUBBER, 0.86f);
            else if (stripe) m.st = S(0xEFE3C8, M_CARPAINT, 0.52f, 0.0f, 0.18f);
            else if (under) m.st = S(0x15171A, M_PLAIN, 0.68f);
            else if (rustF) m.st = S(0x7B4322, M_METAL, 0.90f, 0.0f, 0.15f);
            else m.st = S(farbe, M_CARPAINT, 0.47f, 0.0f, 0.30f);
            m.quad(P[i][j], P[i][(j + 1) % NT], P[i + 1][(j + 1) % NT], P[i + 1][j]);
        }
    }
    float tw0, th0, ty0, tw1, th1, ty1;
    profAt(T0, tw0, th0, ty0);
    profAt(T1, tw1, th1, ty1);
    m.st = S(farbe, M_CARPAINT, 0.47f, 0.0f, 0.30f);
    m.cyl(vec3{T0, ty0, 0.0f}, vec3{-0.119f, ty0, 0.0f}, th0 + 0.0015f, 0.038f, 20, true);
    m.cyl(vec3{T1, ty1, 0.0f}, vec3{0.499f, ty1, 0.0f}, th1 + 0.0015f, 0.019f, 20, true);
    m.st = S(0x161616, M_RUBBER, 0.86f);
    m.cyl(vec3{0.115f, 0.145f, 0.0f}, vec3{0.115f, 0.155f, 0.0f}, 0.0440f, 0.0420f, 18, true);
    m.st = S(0xD9E0E6, M_METAL, 0.16f, 0.0f, 1.0f);
    m.cyl(vec3{0.115f, 0.154f, 0.0f}, vec3{0.115f, 0.164f, 0.0f}, 0.0385f, 0.0340f, 18, true);
    m.st = S(0x2A2D31, M_METAL, 0.55f, 0.0f, 0.75f);
    m.cyl(vec3{0.115f, 0.163f, 0.0f}, vec3{0.115f, 0.169f, 0.0f}, 0.0280f, 0.0240f, 16, true);
    m.st = S(0xD9E0E6, M_METAL, 0.16f, 0.0f, 1.0f);
    m.cyl(vec3{0.115f, 0.168f, 0.0f}, vec3{0.115f, 0.1725f, 0.0f}, 0.0110f, 0.0095f, 12, true);
    m.cyl(vec3{0.101f, 0.1696f, -0.019f}, vec3{0.111f, 0.1710f, 0.021f}, 0.0030f, 0.0030f, 6, true);
    m.st = S(0x2E3236, M_METAL, 0.58f, 0.0f, 0.65f);
    float seamX[8] = {-0.068f, 0.006f, 0.078f, 0.150f, 0.222f, 0.294f, 0.366f, 0.442f};
    for (int side = -1; side <= 1; side += 2) {
        std::vector<vec3> sp;
        for (int k = 0; k < 8; ++k) sp.push_back(tankPt(seamX[k], side * 2.32f, 0.0012f));
        m.tube(sp, 0.0030f, 5);
    }
    float rivX[3] = {-0.040f, 0.140f, 0.310f};
    for (int side = -1; side <= 1; side += 2) {
        for (int k = 0; k < 3; ++k) {
            float rx = rivX[k] + rng.r(-0.004f, 0.004f);
            vec3 p0 = tankPt(rx, side * 2.32f, 0.0f);
            vec3 p1 = tankPt(rx, side * 2.32f, 0.010f);
            vec3 n = norm(p1 - p0);
            m.cyl(p0 + n * 0.0015f, p0 + n * 0.0078f, 0.0045f, 0.0032f, 6, true);
        }
    }
    m.st = S(0x17181A, M_RUBBER, 0.86f);
    float ribT[3] = {1.70f, 1.86f, 2.02f};
    float ribX[4] = {-0.027f, -0.001f, 0.029f, 0.063f};
    for (int side = -1; side <= 1; side += 2) {
        for (int q = 0; q < 3; ++q) {
            std::vector<vec3> rp;
            for (int k = 0; k < 4; ++k) rp.push_back(tankPt(ribX[k], side * ribT[q], 0.0010f));
            m.tube(rp, 0.0024f, 4);
        }
    }
    float bx = 0.258f;
    float halfPi = PI * 0.5f;
    for (int side = -1; side <= 1; side += 2) {
        float th = side * halfPi;
        m.st = S(0xD9E0E6, M_METAL, 0.16f, 0.0f, 1.0f);
        m.cyl(tankPt(bx, th, -0.010f), tankPt(bx, th, 0.0035f), 0.0185f, 0.0175f, 14, true);
        m.st = S(0xEFE3C8, M_CARPAINT, 0.52f, 0.0f, 0.18f);
        m.cyl(tankPt(bx, th, 0.0025f), tankPt(bx, th, 0.0050f), 0.0100f, 0.0090f, 8, true);
    }
    float mntX[2] = {-0.018f, 0.225f};
    m.st = S(0x4C5157, M_METAL, 0.62f, 0.0f, 0.75f);
    for (int s = 0; s < 2; ++s) {
        for (int sgn = -1; sgn <= 1; sgn += 2)
            m.box(vec3{mntX[s], -0.107f, sgn * 0.070f}, vec3{0.024f, 0.041f, 0.006f});
        m.cyl(vec3{mntX[s], -0.106f, -0.078f}, vec3{mntX[s], -0.106f, 0.078f}, 0.0075f, 0.0075f, 6, true);
    }
    for (int s = 0; s < 2; ++s) {
        for (int sgn = -1; sgn <= 1; sgn += 2) {
            bool torn = (s == 1 && sgn == -1) || (s == 0 && sgn == 1);
            if (!torn) {
                m.st = S(0x18191B, M_RUBBER, 0.86f);
                m.cyl(vec3{mntX[s], -0.146f, sgn * 0.070f}, vec3{mntX[s], -0.160f, sgn * 0.070f}, 0.0140f, 0.0120f, 6, true);
                m.st = S(0x595E64, M_METAL, 0.60f, 0.0f, 0.75f);
                m.cyl(vec3{mntX[s], -0.159f, sgn * 0.070f}, vec3{mntX[s], -0.169f, sgn * 0.070f}, 0.0090f, 0.0070f, 6, true);
            } else {
                m.st = S(0x74401F, M_METAL, 0.90f, 0.0f, 0.15f);
                for (int q = 0; q < 3; ++q) {
                    float xa = -0.022f + q * 0.014f + rng.r(-0.0015f, 0.0015f);
                    float xb = xa + 0.011f + rng.r(0.0f, 0.003f);
                    float len = rng.r(0.011f, 0.020f);
                    float zt = sgn * 0.070f + rng.r(-0.004f, 0.004f);
                    vec3 a{mntX[s] + xa, -0.147f, sgn * 0.070f};
                    vec3 b{mntX[s] + xb, -0.147f, sgn * 0.070f};
                    vec3 c{mntX[s] + xb * 0.65f + xa * 0.35f, -0.147f - len, zt};
                    vec3 d{mntX[s] + xa * 0.55f + xb * 0.45f, -0.147f - len * 0.72f, zt + sgn * 0.0015f};
                    m.quad(a, b, c, d);
                    m.quad(d, c, b, a);
                }
            }
        }
    }
    const float S0 = -0.492f, S1 = -0.072f;
    const float SKX[9] = {-0.492f, -0.462f, -0.420f, -0.350f, -0.275f, -0.200f, -0.140f, -0.100f, -0.072f};
    const float SKW[9] = {0.040f, 0.085f, 0.102f, 0.110f, 0.108f, 0.100f, 0.085f, 0.065f, 0.050f};
    const float SKH[9] = {0.040f, 0.036f, 0.036f, 0.034f, 0.032f, 0.032f, 0.033f, 0.035f, 0.050f};
    const float SKY[9] = {0.066f, 0.068f, 0.068f, 0.064f, 0.060f, 0.061f, 0.064f, 0.066f, 0.066f};
    auto seatProf = [&](float x, float &w, float &h, float &yc) {
        int k = 0;
        while (k < 7 && x > SKX[k + 1]) ++k;
        float t = clampf((x - SKX[k]) / (SKX[k + 1] - SKX[k]), 0.0f, 1.0f);
        t = t * t * (3.0f - 2.0f * t);
        w = SKW[k] + (SKW[k + 1] - SKW[k]) * t;
        h = SKH[k] + (SKH[k + 1] - SKH[k]) * t;
        yc = SKY[k] + (SKY[k + 1] - SKY[k]) * t;
    };
    auto seatPt = [&](float x, float th, float off) -> vec3 {
        float w, h, yc;
        seatProf(x, w, h, yc);
        float ct = cosf(th), st = sinf(th);
        float u = clampf((x - S0) / (S1 - S0), 0.0f, 1.0f);
        float edge = clampf(fminf(u, 1.0f - u) / 0.12f, 0.0f, 1.0f);
        edge = edge * edge * (3.0f - 2.0f * edge);
        float sgnS = (st < 0.0f) ? -1.0f : 1.0f;
        float sgnC = (ct < 0.0f) ? -1.0f : 1.0f;
        float zE = w * st, yE = yc + h * ct;
        float zS = w * sgnS * powf(fabsf(st), 0.86f);
        float yS = yc + h * sgnC * powf(fabsf(ct), 0.86f);
        float zz = zE + (zS - zE) * edge;
        float yy = yE + (yS - yE) * edge;
        if (off != 0.0f) {
            float oy = yy - yc, oz = zz;
            float l = sqrtf(oy * oy + oz * oz);
            if (l > 0.0001f) {
                yy += oy / l * off;
                zz += oz / l * off;
            }
        }
        return vec3{x, yy, zz};
    };
    const int NXS = 15, NTS = 18;
    vec3 Q[NXS][NTS];
    for (int i = 0; i < NXS; ++i) {
        float x = S0 + (S1 - S0) * float(i) / float(NXS - 1);
        for (int j = 0; j < NTS; ++j) {
            float th = TAU * float(j) / float(NTS);
            Q[i][j] = seatPt(x, th, 0.0f);
        }
    }
    m.st = S(0x5A3321, M_CLOTH, 0.66f);
    for (int i = 0; i < NXS - 1; ++i)
        for (int j = 0; j < NTS; ++j)
            m.quad(Q[i][j], Q[i][(j + 1) % NTS], Q[i + 1][(j + 1) % NTS], Q[i + 1][j]);
    float sw0, sh0, sy0, sw1, sh1, sy1;
    seatProf(S0, sw0, sh0, sy0);
    seatProf(S1, sw1, sh1, sy1);
    m.st = S(0x5A3321, M_CLOTH, 0.66f);
    m.cyl(vec3{S0, sy0, 0.0f}, vec3{-0.498f, sy0, 0.0f}, sh0 + 0.0015f, 0.018f, 18, true);
    m.cyl(vec3{S1, sy1, 0.0f}, vec3{-0.064f, sy1, 0.0f}, sh1 + 0.0015f, 0.026f, 18, true);
    m.st = S(0x2A1710, M_CLOTH, 0.78f);
    float tuckX[4] = {-0.430f, -0.355f, -0.280f, -0.205f};
    float tuckT[5] = {-1.35f, -0.675f, 0.0f, 0.675f, 1.35f};
    for (int q = 0; q < 4; ++q) {
        float sx = tuckX[q] + rng.r(-0.002f, 0.002f);
        std::vector<vec3> tp;
        for (int k = 0; k < 5; ++k) tp.push_back(seatPt(sx, tuckT[k], 0.0012f));
        m.tube(tp, 0.0030f, 5);
    }
    float pipeX[7] = {-0.445f, -0.395f, -0.340f, -0.285f, -0.230f, -0.175f, -0.120f};
    for (int side = -1; side <= 1; side += 2) {
        std::vector<vec3> pp;
        for (int k = 0; k < 7; ++k) pp.push_back(seatPt(pipeX[k], side * 2.02f, 0.0015f));
        m.tube(pp, 0.0028f, 4);
    }
    m.st = S(0x1B1D20, M_METAL, 0.64f, 0.0f, 0.45f);
    m.box(vec3{-0.2725f, 0.035f, 0.0f}, vec3{0.1775f, 0.012f, 0.082f});
    float seatX[2] = {-0.170f, -0.385f};
    m.st = S(0x4C5157, M_METAL, 0.62f, 0.0f, 0.75f);
    for (int s = 0; s < 2; ++s) {
        for (int sgn = -1; sgn <= 1; sgn += 2)
            m.box(vec3{seatX[s], -0.0165f, sgn * 0.060f}, vec3{0.021f, 0.0465f, 0.006f});
        m.box(vec3{seatX[s], -0.049f, 0.0f}, vec3{0.011f, 0.008f, 0.067f});
    }
    for (int s = 0; s < 2; ++s) {
        for (int sgn = -1; sgn <= 1; sgn += 2) {
            bool torn = (s == 1 && sgn == 1);
            if (!torn) {
                m.st = S(0x18191B, M_RUBBER, 0.86f);
                m.cyl(vec3{seatX[s], -0.061f, sgn * 0.060f}, vec3{seatX[s], -0.074f, sgn * 0.060f}, 0.0120f, 0.0100f, 6, true);
                m.st = S(0x595E64, M_METAL, 0.60f, 0.0f, 0.75f);
                m.cyl(vec3{seatX[s], -0.073f, sgn * 0.060f}, vec3{seatX[s], -0.081f, sgn * 0.060f}, 0.0080f, 0.0065f, 6, true);
            } else {
                m.st = S(0x74401F, M_METAL, 0.90f, 0.0f, 0.15f);
                for (int q = 0; q < 3; ++q) {
                    float xa = -0.018f + q * 0.012f + rng.r(-0.0012f, 0.0012f);
                    float xb = xa + 0.010f + rng.r(0.0f, 0.002f);
                    float len = rng.r(0.010f, 0.018f);
                    float zt = 0.060f + rng.r(-0.003f, 0.003f);
                    vec3 a{seatX[1] + xa, -0.062f, 0.060f};
                    vec3 b{seatX[1] + xb, -0.062f, 0.060f};
                    vec3 c{seatX[1] + xb * 0.65f + xa * 0.35f, -0.062f - len, zt};
                    vec3 d{seatX[1] + xa * 0.55f + xb * 0.45f, -0.062f - len * 0.75f, zt + 0.0015f};
                    m.quad(a, b, c, d);
                    m.quad(d, c, b, a);
                }
            }
        }
    }
    m.X = X0;
}
static void dsTruckAxle(MB &m)
{
  if (NightMesh::append<grid_placed_dsTruckAxle>(m, 123u)) return;
    const mat4 X0 = m.X;
    const float k = 0.23f;

    auto tire = [&](float sz, float ph) {
        m.st = S(0x17181a, M_RUBBER, 0.88f);
        std::vector<vec3> pts;
        for (int i = 0; i <= 20; ++i) {
            float a = TAU * (float)i / 20.0f;
            pts.push_back(vec3{0.38f * cosf(a), 0.5f + 0.38f * sinf(a), sz});
        }
        m.tube(pts, 0.12f, 8);
        m.st = S(0x1d1e21, M_RUBBER, 0.92f);
        for (int i = 0; i < 10; ++i) {
            float a = TAU * ((float)i + ph) / 10.0f;
            m.X = X0 * mTrans(vec3{0.0f, 0.5f, sz}) * mQuat(qaxis(vec3{0, 0, 1}, a));
            m.box(vec3{0.466f, 0.0f, 0.0f}, vec3{0.034f, 0.046f, 0.105f});
        }
        m.X = X0;
    };

    m.st = S(0x463a34, M_METAL, 0.80f, 0.0f, 0.45f);
    m.ball(vec3{0, 0.5f, 0}, vec3{0.205f, 0.200f, 0.185f}, 14, 9);

    m.st = S(0x554038, M_METAL, 0.85f, 0.0f, 0.35f);
    m.cyl(vec3{-0.155f, 0.5f, 0}, vec3{-0.212f, 0.5f, 0}, 0.158f, 0.146f, 18);
    m.box(vec3{-0.218f, 0.5f, 0}, vec3{0.008f, 0.082f, 0.018f});
    m.box(vec3{-0.218f, 0.5f, 0}, vec3{0.008f, 0.018f, 0.082f});

    m.st = S(0x74787c, M_METAL, 0.50f, 0.0f, 0.70f);
    for (int i = 0; i < 8; ++i) {
        float a = TAU * ((float)i + 0.5f) / 8.0f;
        float by = 0.5f + 0.132f * sinf(a);
        float bz = 0.132f * cosf(a);
        m.cyl(vec3{-0.212f, by, bz}, vec3{-0.228f, by, bz}, 0.012f, 0.012f, 6);
    }
    m.st = S(0x2c2c2c, M_METAL, 0.62f, 0.0f, 0.50f);
    m.cyl(vec3{-0.212f, 0.385f, 0}, vec3{-0.232f, 0.385f, 0}, 0.026f, 0.024f, 8);

    m.st = S(0x202224, M_RUBBER, 0.82f);
    std::vector<vec3> vent = {
        vec3{0.02f, 0.675f, 0.03f}, vec3{0.03f, 0.76f, 0.02f},
        vec3{0.02f, 0.84f, -0.06f}, vec3{-0.01f, 0.87f, -0.12f}
    };
    m.tube(vent, 0.014f, 6);

    m.st = S(0x4a4d50, M_METAL, 0.60f, 0.0f, 0.50f);
    m.box(vec3{0.08f, 0.688f, 0}, vec3{0.048f, 0.024f, 0.070f});

    m.st = S(0x463a34, M_METAL, 0.78f, 0.0f, 0.45f);
    m.cyl(vec3{0.125f, 0.5f, 0}, vec3{0.33f, 0.5f, 0}, 0.088f, 0.062f, 14);
    m.st = S(0x3d3a37, M_METAL, 0.70f, 0.0f, 0.50f);
    m.cyl(vec3{0.33f, 0.5f, 0}, vec3{0.365f, 0.5f, 0}, 0.076f, 0.076f, 14);
    m.st = S(0x3f4246, M_METAL, 0.55f, 0.0f, 0.60f);
    m.cyl(vec3{0.365f, 0.5f, 0}, vec3{0.40f, 0.5f, 0}, 0.058f, 0.058f, 12);
    m.box(vec3{0.428f, 0.5f, 0.052f}, vec3{0.034f, 0.038f, 0.012f});
    m.box(vec3{0.428f, 0.5f, -0.052f}, vec3{0.034f, 0.038f, 0.012f});
    m.st = S(0x84888c, M_METAL, 0.48f, 0.0f, 0.72f);
    m.cyl(vec3{0.455f, 0.5f, -0.074f}, vec3{0.455f, 0.5f, 0.074f}, 0.018f, 0.018f, 8);
    m.cyl(vec3{0.455f, 0.458f, 0}, vec3{0.455f, 0.542f, 0}, 0.018f, 0.018f, 8);

    for (int si = 0; si < 2; ++si) {
        float s = (si == 0) ? 1.0f : -1.0f;

        tire(s * 1.03f, 0.0f);
        tire(s * 0.75f, 0.5f);

        m.st = S(0x33373c, M_METAL, 0.55f, 0.0f, 0.55f);
        m.cyl(vec3{0, 0.5f, s * 0.64f}, vec3{0, 0.5f, s * 1.10f}, 0.295f, 0.295f, 18);
        m.cyl(vec3{0, 0.5f, s * 0.879f}, vec3{0, 0.5f, s * 0.901f}, 0.315f, 0.315f, 18);

        m.st = S(0x3b3f44, M_METAL, 0.50f, 0.0f, 0.60f);
        m.cyl(vec3{0, 0.5f, s * 1.085f}, vec3{0, 0.5f, s * 1.107f}, 0.320f, 0.320f, 18);
        m.cyl(vec3{0, 0.5f, s * 1.07f}, vec3{0, 0.5f, s * 1.125f}, 0.155f, 0.155f, 16);
        m.cyl(vec3{0, 0.5f, s * 1.125f}, vec3{0, 0.5f, s * 1.142f}, 0.078f, 0.070f, 10);

        m.st = S(0x7d8288, M_METAL, 0.48f, 0.0f, 0.72f);
        for (int i = 0; i < 6; ++i) {
            float a = TAU * ((float)i + 0.5f) / 6.0f;
            float nx = 0.118f * cosf(a);
            float ny = 0.5f + 0.118f * sinf(a);
            m.cyl(vec3{nx, ny, s * 1.125f}, vec3{nx, ny, s * 1.146f}, 0.015f, 0.015f, 6);
        }

        m.st = S(0x3d3a37, M_METAL, 0.78f, 0.0f, 0.40f);
        m.cyl(vec3{0, 0.5f, s * 0.495f}, vec3{0, 0.5f, s * 0.527f}, 0.238f, 0.238f, 18);
        m.st = S(0x6a503f, M_METAL, 0.85f, 0.0f, 0.25f);
        m.cyl(vec3{0, 0.5f, s * 0.523f}, vec3{0, 0.5f, s * 0.645f}, 0.212f, 0.215f, 18);

        m.st = S(0x2e3134, M_METAL, 0.68f, 0.0f, 0.50f);
        m.cyl(vec3{0, 0.5f, s * 0.18f}, vec3{0, 0.5f, s * 0.505f}, 0.082f, 0.082f, 14);
        m.st = S(0x473c35, M_METAL, 0.80f, 0.0f, 0.35f);
        m.cyl(vec3{0, 0.5f, s * 0.138f}, vec3{0, 0.5f, s * 0.205f}, 0.104f, 0.098f, 14);

        float zc = s * 0.40f;
        m.st = S(0x3a3c3f, M_METAL, 0.74f, 0.0f, 0.55f);
        const float hl[4] = {0.78f, 0.62f, 0.47f, 0.32f};
        const int ns[4] = {6, 5, 4, 3};
        const float yc[4] = {0.672f, 0.646f, 0.620f, 0.594f};
        for (int li = 0; li < 4; ++li) {
            int n = ns[li];
            float sl = 2.0f * hl[li] / (float)n;
            for (int j = 0; j < n; ++j) {
                float xc = -hl[li] + ((float)j + 0.5f) * sl;
                float yv = yc[li] + k * xc * xc;
                float ang = atanf(2.0f * k * xc);
                m.X = X0 * mTrans(vec3{xc, yv, zc}) * mQuat(qaxis(vec3{0, 0, 1}, ang));
                m.box(vec3{0, 0, 0}, vec3{sl * 0.53f, 0.013f, 0.052f});
            }
        }
        m.X = X0;

        m.st = S(0x45403b, M_METAL, 0.72f, 0.0f, 0.50f);
        for (int sx = -1; sx <= 1; sx += 2) {
            float xe = 0.805f * (float)sx;
            float ye = 0.672f + k * xe * xe;
            m.cyl(vec3{xe, ye, zc - 0.058f}, vec3{xe, ye, zc + 0.058f}, 0.058f, 0.058f, 12);
        }

        m.st = S(0x59463a, M_METAL, 0.82f, 0.0f, 0.30f);
        m.box(vec3{0, 0.632f, zc}, vec3{0.042f, 0.062f, 0.058f});
        for (int sx = -1; sx <= 1; sx += 2) {
            float xc = 0.20f * (float)sx;
            float yv = 0.633f + k * xc * xc;
            float ang = atanf(2.0f * k * xc);
            m.X = X0 * mTrans(vec3{xc, yv, zc}) * mQuat(qaxis(vec3{0, 0, 1}, ang));
            m.box(vec3{0, 0, 0}, vec3{0.018f, 0.058f, 0.058f});
        }
        m.X = X0;

        m.st = S(0x8a8e93, M_METAL, 0.52f, 0.0f, 0.72f);
        for (int kz = -1; kz <= 1; kz += 2) {
            float zu = zc + 0.073f * (float)kz;
            std::vector<vec3> ub;
            ub.push_back(vec3{-0.095f, 0.714f, zu});
            for (int a = 0; a <= 6; ++a) {
                float t = PI * (1.0f - (float)a / 6.0f);
                ub.push_back(vec3{0.095f * cosf(t), 0.5f + 0.095f * sinf(t), zu});
            }
            ub.push_back(vec3{0.095f, 0.714f, zu});
            m.tube(ub, 0.014f, 6);
        }
        m.box(vec3{0, 0.6995f, zc}, vec3{0.130f, 0.0145f, 0.092f});
        for (int kz = -1; kz <= 1; kz += 2) {
            float zu = zc + 0.073f * (float)kz;
            m.cyl(vec3{-0.095f, 0.714f, zu}, vec3{-0.095f, 0.738f, zu}, 0.018f, 0.018f, 6);
            m.cyl(vec3{0.095f, 0.714f, zu}, vec3{0.095f, 0.738f, zu}, 0.018f, 0.018f, 6);
        }

        m.st = S(0x1b1c1e, M_RUBBER, 0.85f);
        std::vector<vec3> hose = {
            vec3{0.08f, 0.674f, s * 0.055f},
            vec3{0.074f, 0.612f, s * 0.150f},
            vec3{0.070f, 0.557f, s * 0.250f},
            vec3{0.070f, 0.557f, s * 0.340f},
            vec3{0.063f, 0.566f, s * 0.462f},
            vec3{0.058f, 0.615f, s * 0.488f},
            vec3{0.045f, 0.690f, s * 0.508f}
        };
        m.tube(hose, 0.012f, 6);
        m.st = S(0x4a4d50, M_METAL, 0.60f, 0.0f, 0.50f);
        m.box(vec3{0.070f, 0.552f, s * 0.275f}, vec3{0.026f, 0.020f, 0.014f});
    }
    m.X = X0;
}
static void dsCargo(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsCargo>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;

    // ---------- Palette (1.1 x 1.1, Boden bei Y=0) ----------
    const float palTop = 0.146f;
    const unsigned botCol[3] = {0x9c7a4f, 0xa9875b, 0x93714a};
    for (int i = 0; i < 3; ++i) {
        float zc = -0.48f + 0.48f * i + r.r(-0.004f, 0.004f);
        float len = 0.546f + r.r(-0.004f, 0.002f);
        float yaw = r.r(-0.004f, 0.004f);
        m.st = S(botCol[i], M_WOOD, 0.82f, 0.0f, 0.0f);
        m.X = X0 * mTrans(vec3{0.0f, 0.013f, zc}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw));
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{len, 0.013f, 0.05f}, 0.0035f);
    }
    const unsigned strCol[3] = {0xa07e52, 0x967349, 0xaa885c};
    for (int i = 0; i < 3; ++i) {
        float xc = -0.48f + 0.48f * i + r.r(-0.003f, 0.003f);
        float len = 0.546f + r.r(-0.004f, 0.002f);
        float yaw = r.r(-0.003f, 0.003f);
        m.st = S(strCol[i], M_WOOD, 0.80f, 0.0f, 0.0f);
        m.X = X0 * mTrans(vec3{xc, 0.074f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw));
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.05f, 0.048f, len}, 0.004f);
    }
    const unsigned deckCol[7] = {0xb08d5e, 0xa58152, 0xbb9666, 0xa07c4e, 0xb69263, 0x9e7a4c, 0xb38f60};
    float deckZ[7];
    for (int i = 0; i < 7; ++i) {
        float zc = -0.4825f + 0.160833f * i;
        deckZ[i] = zc;
        float len = 0.549f + r.r(-0.003f, 0.001f);
        float yaw = r.r(-0.003f, 0.003f);
        m.st = S(deckCol[i], M_WOOD, 0.78f + r.r(0.0f, 0.06f), 0.0f, 0.0f);
        m.X = X0 * mTrans(vec3{0.0f, 0.134f, zc + r.r(-0.002f, 0.002f)}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw));
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{len, 0.012f, 0.0675f}, 0.003f);
    }
    m.st = S(0x5c5852, M_METAL, 0.55f, 0.0f, 0.9f);
    for (int i = 0; i < 7; ++i) {
        for (int k = 0; k < 3; ++k) {
            float nx = -0.48f + 0.48f * k + r.r(-0.006f, 0.006f);
            float nz = deckZ[i] + r.r(-0.02f, 0.02f);
            m.cyl(vec3{nx, palTop - 0.001f, nz}, vec3{nx, palTop + 0.0022f, nz}, 0.0075f, 0.0062f, 6, true);
        }
    }

    // ---------- Kartonagen ----------
    auto tape = [&](vec3 c, vec3 h, int axis, bool cross) {
        m.st = S((r.chance(0.5f) ? 0xc9a772u : 0xbf9a62u), M_PLAIN, 0.50f, 0.0f, 0.0f);
        float tw = 0.052f;
        float topY = c.y + h.y;
        if (axis == 0) {
            m.box(vec3{c.x, topY + 0.0015f, c.z}, vec3{h.x + 0.0008f, 0.0015f, tw * 0.5f});
            m.box(vec3{c.x - h.x - 0.0012f, topY - 0.036f, c.z}, vec3{0.0015f, 0.037f, tw * 0.5f});
            m.box(vec3{c.x + h.x + 0.0012f, topY - 0.036f, c.z}, vec3{0.0015f, 0.037f, tw * 0.5f});
            if (cross) m.box(vec3{c.x + r.r(-0.06f, 0.06f), topY + 0.0032f, c.z}, vec3{tw * 0.4f, 0.0009f, h.z - 0.004f});
        } else {
            m.box(vec3{c.x, topY + 0.0015f, c.z}, vec3{tw * 0.5f, 0.0015f, h.z + 0.0008f});
            m.box(vec3{c.x, topY - 0.036f, c.z - h.z - 0.0012f}, vec3{tw * 0.5f, 0.037f, 0.0015f});
            m.box(vec3{c.x, topY - 0.036f, c.z + h.z + 0.0012f}, vec3{tw * 0.5f, 0.037f, 0.0015f});
            if (cross) m.box(vec3{c.x, topY + 0.0032f, c.z + r.r(-0.06f, 0.06f)}, vec3{h.x - 0.004f, 0.0009f, tw * 0.4f});
        }
    };
    auto sticker = [&](vec3 p, int face, float w, float h, unsigned col, unsigned mark) {
        m.st = S(0xf0ecdf, M_PLAIN, 0.62f, 0.0f, 0.0f);
        if (face == 0) { // +X
            m.box(vec3{p.x + 0.0011f, p.y, p.z}, vec3{0.0011f, h * 0.5f, w * 0.5f});
            m.st = S(mark, M_PLAIN, 0.64f, 0.0f, 0.0f);
            m.box(vec3{p.x + 0.0025f, p.y + h * 0.24f, p.z}, vec3{0.0008f, h * 0.16f, w * 0.37f});
            m.box(vec3{p.x + 0.0025f, p.y - h * 0.20f, p.z}, vec3{0.0008f, h * 0.10f, w * 0.22f});
        } else if (face == 1) { // -X
            m.box(vec3{p.x - 0.0011f, p.y, p.z}, vec3{0.0011f, h * 0.5f, w * 0.5f});
            m.st = S(mark, M_PLAIN, 0.64f, 0.0f, 0.0f);
            m.box(vec3{p.x - 0.0025f, p.y + h * 0.24f, p.z}, vec3{0.0008f, h * 0.16f, w * 0.37f});
            m.box(vec3{p.x - 0.0025f, p.y - h * 0.20f, p.z}, vec3{0.0008f, h * 0.10f, w * 0.22f});
        } else if (face == 2) { // +Z
            m.box(vec3{p.x, p.y, p.z + 0.0011f}, vec3{w * 0.5f, h * 0.5f, 0.0011f});
            m.st = S(mark, M_PLAIN, 0.64f, 0.0f, 0.0f);
            m.box(vec3{p.x, p.y + h * 0.24f, p.z + 0.0025f}, vec3{w * 0.37f, h * 0.16f, 0.0008f});
            m.box(vec3{p.x, p.y - h * 0.20f, p.z + 0.0025f}, vec3{w * 0.22f, h * 0.10f, 0.0008f});
        } else { // -Z
            m.box(vec3{p.x, p.y, p.z - 0.0011f}, vec3{w * 0.5f, h * 0.5f, 0.0011f});
            m.st = S(mark, M_PLAIN, 0.64f, 0.0f, 0.0f);
            m.box(vec3{p.x, p.y + h * 0.24f, p.z - 0.0025f}, vec3{w * 0.37f, h * 0.16f, 0.0008f});
            m.box(vec3{p.x, p.y - h * 0.20f, p.z - 0.0025f}, vec3{w * 0.22f, h * 0.10f, 0.0008f});
        }
    };
    auto labelTop = [&](vec3 p, float w, float d, float yOff, unsigned mark) {
        m.st = S(0xf0ecdf, M_PLAIN, 0.62f, 0.0f, 0.0f);
        m.box(vec3{p.x, p.y + yOff, p.z}, vec3{w * 0.5f, 0.0009f, d * 0.5f});
        m.st = S(mark, M_PLAIN, 0.64f, 0.0f, 0.0f);
        m.box(vec3{p.x, p.y + yOff + 0.0014f, p.z}, vec3{w * 0.36f, 0.0008f, d * 0.28f});
        m.box(vec3{p.x, p.y + yOff + 0.0014f, p.z + d * 0.32f}, vec3{w * 0.22f, 0.0008f, d * 0.10f});
    };
    auto carton = [&](vec3 c, vec3 h, unsigned col, int axis, bool cross) {
        m.st = S(col, M_PLAIN, 0.86f + r.r(-0.05f, 0.04f), 0.0f, 0.0f);
        m.X = X0;
        m.roundBox(c, h, 0.007f);
        tape(c, h, axis, cross);
        m.X = X0;
    };

    // ---------- Lage 1 (Y 0.146 .. 0.546) ----------
    const vec3 aC{-0.27f, 0.346f, -0.27f}, aH{0.27f, 0.20f, 0.27f};
    const vec3 bC{ 0.27f, 0.346f, -0.26f}, bH{0.27f, 0.20f, 0.26f};
    const vec3 cC{-0.27f, 0.346f,  0.27f}, cH{0.26f, 0.20f, 0.27f};
    const vec3 dC{ 0.26f, 0.346f,  0.27f}, dH{0.27f, 0.20f, 0.27f};
    carton(aC, aH, 0xb38e60, 0, false);
    carton(bC, bH, 0xa98252, 0, true);
    carton(cC, cH, 0xbd9768, 1, false);
    carton(dC, dH, 0xad8757, 0, false);
    sticker(vec3{-0.27f, 0.478f, -0.54f}, 3, 0.13f, 0.085f, 0, 0xc23b2a);
    sticker(vec3{-0.54f, 0.468f, -0.36f}, 1, 0.10f, 0.07f, 0, 0x2b2a28);
    sticker(vec3{ 0.54f, 0.470f, -0.38f}, 0, 0.12f, 0.08f, 0, 0x2f5f96);
    sticker(vec3{ 0.38f, 0.476f, -0.52f}, 3, 0.10f, 0.065f, 0, 0xd9b23a);
    sticker(vec3{-0.53f, 0.462f, 0.34f}, 1, 0.11f, 0.075f, 0, 0xc23b2a);
    sticker(vec3{-0.38f, 0.474f, 0.54f}, 2, 0.14f, 0.085f, 0, 0x2b2a28);
    sticker(vec3{ 0.53f, 0.466f, 0.30f}, 0, 0.10f, 0.07f, 0, 0x2f5f96);
    sticker(vec3{ 0.32f, 0.472f, 0.54f}, 2, 0.12f, 0.08f, 0, 0xc23b2a);

    // ---------- Lage 2 (Y 0.546 .. 0.886) ----------
    const vec3 eC{-0.24f, 0.716f, -0.25f}, eH{0.28f, 0.17f, 0.25f};
    const vec3 gC{-0.26f, 0.716f,  0.27f}, gH{0.26f, 0.17f, 0.27f};
    const vec3 hC{ 0.26f, 0.716f,  0.28f}, hH{0.26f, 0.17f, 0.26f};
    carton(eC, eH, 0xb08a5a, 0, true);
    carton(gC, gH, 0xaa8353, 1, false);
    carton(hC, hH, 0xba9465, 0, false);

    // Karton F mit eingedrueckter Front (+X)
    const float fXlo = 0.04f, fXhi = 0.52f, fYlo = 0.546f, fYhi = 0.886f, fZlo = -0.52f, fZhi = 0.0f;
    const float fDepth = 0.06f;
    const unsigned fCol = 0xc09a6b;
    m.st = S(fCol, M_PLAIN, 0.86f, 0.0f, 0.0f);
    m.X = X0;
    m.roundBox(vec3{0.25f, 0.716f, -0.26f}, vec3{0.21f, 0.17f, 0.26f}, 0.007f);
    tape(vec3{0.28f, 0.716f, -0.26f}, vec3{0.24f, 0.17f, 0.26f}, 1, false);
    m.X = X0;
    {
        const float xf = fXhi - fDepth * 0.5f;
        m.st = S(fCol, M_PLAIN, 0.86f, 0.0f, 0.0f);
        m.roundBox(vec3{xf, 0.8485f, -0.26f}, vec3{fDepth * 0.5f, 0.0375f, 0.26f}, 0.005f);
        m.roundBox(vec3{xf, 0.5835f, -0.26f}, vec3{fDepth * 0.5f, 0.0375f, 0.26f}, 0.005f);
        m.roundBox(vec3{xf, 0.716f, -0.0375f}, vec3{fDepth * 0.5f, 0.095f, 0.0375f}, 0.005f);
        m.roundBox(vec3{xf, 0.716f, -0.4825f}, vec3{fDepth * 0.5f, 0.095f, 0.0375f}, 0.005f);
        const float xo = 0.52f, xi = 0.464f;
        const float oy0 = 0.621f, oy1 = 0.811f, oz0 = -0.445f, oz1 = -0.075f;
        const float iy0 = 0.661f, iy1 = 0.771f, iz0 = -0.405f, iz1 = -0.115f;
        m.quad(vec3{xo, oy0, oz1}, vec3{xo, oy0, oz0}, vec3{xi, iy0, iz0}, vec3{xi, iy0, iz1});
        m.quad(vec3{xo, oy1, oz0}, vec3{xo, oy1, oz1}, vec3{xi, iy1, iz1}, vec3{xi, iy1, iz0});
        m.quad(vec3{xo, oy1, oz1}, vec3{xo, oy0, oz1}, vec3{xi, iy0, iz1}, vec3{xi, iy1, iz1});
        m.quad(vec3{xo, oy0, oz0}, vec3{xo, oy1, oz0}, vec3{xi, iy1, iz0}, vec3{xi, iy0, iz0});
        m.st = S(0xa67f50, M_PLAIN, 0.88f, 0.0f, 0.0f);
        m.quad(vec3{xi, iy0, iz1}, vec3{xi, iy0, iz0}, vec3{xi, iy1, iz0}, vec3{xi, iy1, iz1});
        sticker(vec3{0.28f, 0.5835f, -0.26f}, 0, 0.12f, 0.07f, 0, 0xc23b2a);
        sticker(vec3{0.30f, 0.715f, -0.52f}, 3, 0.10f, 0.07f, 0, 0x2b2a28);
    }
    sticker(vec3{-0.52f, 0.742f, -0.33f}, 1, 0.11f, 0.075f, 0, 0x2b2a28);
    sticker(vec3{-0.36f, 0.744f, -0.50f}, 3, 0.14f, 0.085f, 0, 0x2f5f96);
    sticker(vec3{-0.52f, 0.736f, 0.32f}, 1, 0.12f, 0.08f, 0, 0xd9b23a);
    sticker(vec3{-0.30f, 0.742f, 0.54f}, 2, 0.10f, 0.075f, 0, 0xc23b2a);
    sticker(vec3{ 0.52f, 0.744f, 0.42f}, 0, 0.13f, 0.08f, 0, 0x2b2a28);
    sticker(vec3{ 0.28f, 0.738f, 0.54f}, 2, 0.14f, 0.085f, 0, 0x2f5f96);

    // ---------- Lage 3 (Y 0.886 .. 1.186) ----------
    const vec3 iC{-0.20f, 1.036f, -0.27f}, iH{0.31f, 0.15f, 0.22f};
    const vec3 jC{ 0.31f, 1.036f, -0.25f}, jH{0.20f, 0.15f, 0.25f};
    const vec3 kC{-0.25f, 1.036f,  0.28f}, kH{0.26f, 0.15f, 0.25f};
    const vec3 lC{ 0.265f,1.036f,  0.30f}, lH{0.255f,0.15f, 0.22f};
    carton(iC, iH, 0xb69062, 0, true);
    carton(jC, jH, 0xa47d4e, 1, false);
    carton(kC, kH, 0xbd9768, 0, false);
    carton(lC, lH, 0xb08a5a, 0, true);
    sticker(vec3{-0.51f, 0.960f, -0.30f}, 1, 0.12f, 0.075f, 0, 0xc23b2a);
    sticker(vec3{-0.30f, 0.966f, -0.49f}, 3, 0.14f, 0.085f, 0, 0x2b2a28);
    sticker(vec3{-0.20f, 0.968f, -0.05f}, 2, 0.10f, 0.065f, 0, 0x2f5f96);
    labelTop(vec3{-0.30f, 1.186f, -0.33f}, 0.15f, 0.10f, 0.0019f, 0x2b2a28);
    sticker(vec3{ 0.51f, 0.956f, -0.28f}, 0, 0.12f, 0.075f, 0, 0xd9b23a);
    sticker(vec3{ 0.34f, 0.966f, -0.50f}, 3, 0.10f, 0.07f, 0, 0xc23b2a);
    labelTop(vec3{0.34f, 1.186f, -0.14f}, 0.13f, 0.09f, 0.0019f, 0xc23b2a);
    sticker(vec3{-0.25f, 0.958f, 0.53f}, 2, 0.14f, 0.08f, 0, 0x2b2a28);
    sticker(vec3{-0.51f, 0.966f, 0.40f}, 1, 0.10f, 0.07f, 0, 0x2f5f96);
    labelTop(vec3{-0.24f, 1.186f, 0.42f}, 0.16f, 0.10f, 0.0019f, 0x2f5f96);
    sticker(vec3{ 0.52f, 0.962f, 0.34f}, 0, 0.14f, 0.085f, 0, 0xc23b2a);
    sticker(vec3{ 0.30f, 0.958f, 0.52f}, 2, 0.10f, 0.07f, 0, 0x2b2a28);
    sticker(vec3{ 0.30f, 0.966f, 0.08f}, 3, 0.12f, 0.075f, 0, 0xd9b23a);
    labelTop(vec3{0.30f, 1.186f, 0.30f}, 0.14f, 0.09f, 0.0019f, 0x2b2a28);

    // ---------- Folie an den Kanten ----------
    m.st = S(0xdbe6ec, M_PLAIN, 0.48f, 0.0f, 0.0f);
    m.X = X0;
    // Band um Lage 1
    m.box(vec3{ 0.5425f, 0.32f,  0.0f}, vec3{0.0025f, 0.09f, 0.5425f});
    m.box(vec3{-0.5425f, 0.32f,  0.0f}, vec3{0.0025f, 0.09f, 0.5425f});
    m.box(vec3{ 0.0f, 0.32f,  0.5425f}, vec3{0.545f, 0.09f, 0.0025f});
    m.box(vec3{ 0.0f, 0.32f, -0.5425f}, vec3{0.545f, 0.09f, 0.0025f});
    // Oberes Band + umgeklappte Kante ueber Lage 3
    m.box(vec3{ 0.5215f, 1.138f,  0.015f}, vec3{0.0015f, 0.048f, 0.517f});
    m.box(vec3{-0.5115f, 1.138f,  0.015f}, vec3{0.0015f, 0.048f, 0.517f});
    m.box(vec3{ 0.005f, 1.138f,  0.5315f}, vec3{0.518f, 0.048f, 0.0015f});
    m.box(vec3{ 0.005f, 1.138f, -0.5015f}, vec3{0.518f, 0.048f, 0.0015f});
    // umgeklappter Rand auf der Oberseite
    m.box(vec3{ 0.4955f, 1.1875f,  0.015f}, vec3{0.0255f, 0.0015f, 0.517f});
    m.box(vec3{-0.4855f, 1.1875f,  0.015f}, vec3{0.0255f, 0.0015f, 0.517f});
    m.box(vec3{ 0.005f, 1.1875f,  0.5065f}, vec3{0.518f, 0.0015f, 0.0255f});
    m.box(vec3{ 0.005f, 1.1875f, -0.4765f}, vec3{0.518f, 0.0015f, 0.0255f});

    m.X = X0;
}
static void dsBikeFork(MB &m) {
  if (NightMesh::append<grid_placed_dsBikeFork>(m, 123u)) return;
    const mat4 X0 = m.X;
    m.X = X0;

    const auto cChrome = S(0xC9CED3, M_METAL, 0.17f, 0.0f, 0.96f);
    const auto cAlu = S(0x8C9297, M_METAL, 0.49f, 0.0f, 0.88f);
    const auto cDark = S(0x202327, M_METAL, 0.52f, 0.0f, 0.72f);
    const auto cPaint = S(0x5C1015, M_CARPAINT, 0.50f, 0.0f, 0.40f);
    const auto cPlast = S(0x121315, M_PLAIN, 0.62f, 0.0f, 0.04f);
    const auto cRubber = S(0x0D0E0F, M_RUBBER, 0.87f, 0.0f, 0.0f);
    const auto cGrip = S(0x161718, M_GRIP, 0.91f, 0.0f, 0.0f);
    const auto cRed = S(0x9E1A1B, M_METAL, 0.48f, 0.0f, 0.68f);
    const auto cCream = S(0xE5DEC9, M_PLAIN, 0.54f, 0.10f, 0.0f);
    const auto cLens = S(0xF3E7C0, M_PLAIN, 0.08f, 0.40f, 0.05f);
    const auto cMirror = S(0xC5CDD3, M_PLAIN, 0.09f, 0.0f, 0.96f);
    const auto cAmber = S(0xA65713, M_PLAIN, 0.46f, 0.02f, 0.0f);
    const auto cNeedle = S(0xC7281D, M_PLAIN, 0.56f, 0.04f, 0.0f);

    auto P = [](float y, float z) -> vec3 {
        return vec3{-0.04f + (0.30f - y) * 0.20513f, y, z};
    };

    for (int si = -1; si <= 1; si += 2) {
        const float s = (float)si;
        const float z = s * 0.105f;

        m.st = cChrome;
        m.cyl(P(0.348f, z), P(0.020f, z), 0.022f, 0.022f, 12, true);

        m.st = cPaint;
        m.cyl(P(0.062f, z), P(-0.266f, z), 0.036f, 0.032f, 12, true);

        m.st = cDark;
        m.cyl(P(0.066f, z), P(0.036f, z), 0.041f, 0.041f, 8, true);

        m.st = cRubber;
        m.cyl(P(0.022f, z), P(0.004f, z), 0.041f, 0.041f, 10, true);
        m.cyl(P(-0.004f, z), P(-0.022f, z), 0.043f, 0.043f, 10, true);

        m.st = cAlu;
        m.cyl(P(0.342f, z), P(0.364f, z), 0.025f, 0.025f, 10, true);
        m.cyl(P(0.276f, z), P(0.324f, z), 0.039f, 0.039f, 10, true);
        m.cyl(P(0.121f, z), P(0.179f, z), 0.040f, 0.040f, 10, true);

        m.st = cRed;
        m.cyl(P(0.364f, z), P(0.376f, z), 0.011f, 0.011f, 6, true);

        const vec3 lg = P(-0.278f, z);
        m.st = cDark;
        m.box(vec3{lg.x, -0.278f, z}, vec3{0.033f, 0.021f, 0.031f});

        const vec3 ax = P(-0.280f, z);
        m.st = cAlu;
        m.cyl(vec3{ax.x, ax.y, z}, vec3{ax.x, ax.y, s * 0.045f}, 0.016f, 0.016f, 8, true);

        m.st = cAmber;
        const vec3 rp = P(-0.105f, z);
        m.box(vec3{rp.x, rp.y, s * 0.140f}, vec3{0.013f, 0.028f, 0.005f});
    }

    m.st = cDark;
    m.box(vec3{-0.042f, 0.300f, 0.0f}, vec3{0.046f, 0.020f, 0.156f});
    m.box(vec3{-0.009f, 0.150f, 0.0f}, vec3{0.050f, 0.023f, 0.156f});

    for (int si = -1; si <= 1; si += 2) {
        const float z = (float)si * 0.146f;
        m.st = cAlu;
        m.cyl(vec3{-0.096f, 0.300f, z}, vec3{-0.070f, 0.300f, z}, 0.007f, 0.007f, 6, true);
        m.cyl(vec3{-0.068f, 0.150f, z}, vec3{-0.040f, 0.150f, z}, 0.007f, 0.007f, 6, true);
    }

    m.st = cDark;
    m.cyl(P(0.120f, 0.0f), P(0.350f, 0.0f), 0.028f, 0.028f, 12, true);

    m.st = cAlu;
    m.cyl(P(0.315f, 0.0f), P(0.345f, 0.0f), 0.038f, 0.037f, 10, true);
    m.cyl(P(0.125f, 0.0f), P(0.145f, 0.0f), 0.038f, 0.038f, 10, true);

    m.st = cRed;
    m.cyl(P(0.345f, 0.0f), P(0.360f, 0.0f), 0.016f, 0.016f, 8, true);

    for (int si = -1; si <= 1; si += 2) {
        const float z = (float)si * 0.082f;
        m.st = cAlu;
        m.cyl(vec3{-0.045f, 0.314f, z}, vec3{-0.098f, 0.386f, z}, 0.013f, 0.013f, 8, true);
        m.st = cDark;
        m.box(vec3{-0.097f, 0.390f, z}, vec3{0.027f, 0.021f, 0.027f});
    }

    m.st = cDark;
    m.tube(std::vector<vec3>{
        vec3{-0.128f, 0.380f, -0.258f},
        vec3{-0.124f, 0.385f, -0.205f},
        vec3{-0.110f, 0.392f, -0.145f},
        vec3{-0.098f, 0.392f, -0.075f},
        vec3{-0.095f, 0.388f, 0.0f},
        vec3{-0.098f, 0.392f, 0.075f},
        vec3{-0.110f, 0.392f, 0.145f},
        vec3{-0.124f, 0.385f, 0.205f},
        vec3{-0.128f, 0.380f, 0.258f}
    }, 0.0155f, 8);

    for (int si = -1; si <= 1; si += 2) {
        const float s = (float)si;

        m.st = cPlast;
        m.box(vec3{-0.120f, 0.381f, s * 0.222f}, vec3{0.033f, 0.029f, 0.027f});
        m.cyl(vec3{-0.128f, 0.380f, s * 0.232f}, vec3{-0.128f, 0.380f, s * 0.243f}, 0.030f, 0.030f, 8, true);

        m.st = cGrip;
        m.cyl(vec3{-0.128f, 0.380f, s * 0.241f}, vec3{-0.128f, 0.380f, s * 0.345f}, 0.024f, 0.024f, 12, true);

        m.st = cAlu;
        m.cyl(vec3{-0.128f, 0.380f, s * 0.345f}, vec3{-0.128f, 0.380f, s * 0.374f}, 0.0165f, 0.0155f, 8, true);
        m.cyl(vec3{-0.083f, 0.356f, s * 0.213f}, vec3{-0.083f, 0.404f, s * 0.213f}, 0.0075f, 0.0075f, 6, true);

        m.tube(std::vector<vec3>{
            vec3{-0.080f, 0.382f, s * 0.213f},
            vec3{-0.068f, 0.381f, s * 0.252f},
            vec3{-0.060f, 0.377f, s * 0.292f},
            vec3{-0.064f, 0.369f, s * 0.334f}
        }, 0.0062f, 6);

        m.st = cRed;
        m.ball(vec3{-0.064f, 0.369f, s * 0.337f}, vec3{0.010f, 0.008f, 0.011f}, 6, 4);

        m.st = cPlast;
        m.tube(std::vector<vec3>{
            vec3{-0.127f, 0.397f, s * 0.235f},
            vec3{-0.118f, 0.414f, s * 0.280f},
            vec3{-0.099f, 0.437f, s * 0.292f},
            vec3{-0.087f, 0.449f, s * 0.300f}
        }, 0.0065f, 6);

        m.st = cDark;
        m.ball(vec3{-0.085f, 0.450f, s * 0.305f}, vec3{0.016f, 0.048f, 0.036f}, 12, 6);

        m.st = cMirror;
        m.ball(vec3{-0.0865f, 0.450f, s * 0.305f}, vec3{0.0158f, 0.040f, 0.028f}, 8, 4);
    }

    m.st = cAmber;
    m.box(vec3{-0.100f, 0.427f, 0.222f}, vec3{0.028f, 0.020f, 0.030f});
    m.st = cDark;
    m.cyl(vec3{-0.098f, 0.447f, 0.222f}, vec3{-0.098f, 0.456f, 0.222f}, 0.018f, 0.018f, 8, true);

    const vec3 gn = norm(vec3{-0.5f, 0.75f, 0.0f});
    const vec3 F = vec3{-0.045f, 0.444f, 0.0f};

    m.st = cDark;
    m.cyl(F - gn * 0.055f, F, 0.054f, 0.060f, 14, true);

    m.st = cChrome;
    m.cyl(F - gn * 0.006f, F + gn * 0.003f, 0.065f, 0.063f, 16, true);

    m.st = cCream;
    m.cyl(F + gn * 0.0028f, F + gn * 0.0060f, 0.052f, 0.052f, 14, true);

    const vec3 ge1 = vec3{0.0f, 0.0f, 1.0f};
    const vec3 ge2 = norm(cross(gn, ge1));
    const vec3 tf = F + gn * 0.00605f;
    m.st = cNeedle;
    for (int i = 0; i < 9; ++i) {
        const float a = -1.9f + 3.8f * (float)i / 8.0f;
        const vec3 dr = ge2 * std::cos(a) + ge1 * std::sin(a);
        const vec3 tg = cross(gn, dr);
        const vec3 p0 = tf + dr * 0.037f - tg * 0.0026f;
        const vec3 p1 = tf + dr * 0.048f - tg * 0.0026f;
        const vec3 p2 = tf + dr * 0.048f + tg * 0.0026f;
        const vec3 p3 = tf + dr * 0.037f + tg * 0.0026f;
        m.quad(p0, p1, p2, p3);
    }

    const float na = 0.62f;
    const vec3 nd = ge2 * std::cos(na) + ge1 * std::sin(na);
    const vec3 nc = F + gn * 0.0065f;
    m.st = cNeedle;
    m.tube(std::vector<vec3>{nc - nd * 0.008f, nc + nd * 0.038f}, 0.0022f, 4);

    m.st = cChrome;
    m.cyl(F + gn * 0.0058f, F + gn * 0.0082f, 0.0068f, 0.0068f, 8, true);

    m.st = cDark;
    m.tube(std::vector<vec3>{
        vec3{-0.020f, 0.316f, 0.0f},
        vec3{-0.016f, 0.356f, 0.0f},
        vec3{-0.012f, 0.400f, 0.0f}
    }, 0.011f, 6);

    m.st = cPaint;
    m.cyl(vec3{0.080f, 0.135f, 0.0f}, vec3{0.098f, 0.135f, 0.0f}, 0.066f, 0.070f, 12, true);
    m.cyl(vec3{0.092f, 0.135f, 0.0f}, vec3{0.174f, 0.135f, 0.0f}, 0.070f, 0.101f, 16, true);

    m.st = cChrome;
    m.cyl(vec3{0.170f, 0.135f, 0.0f}, vec3{0.193f, 0.135f, 0.0f}, 0.109f, 0.105f, 16, true);

    m.st = cLens;
    m.ball(vec3{0.191f, 0.135f, 0.0f}, vec3{0.028f, 0.096f, 0.096f}, 14, 5);

    m.st = cDark;
    for (int si = -1; si <= 1; si += 2) {
        const float s = (float)si;
        m.tube(std::vector<vec3>{
            P(0.190f, s * 0.105f),
            vec3{0.045f, 0.185f, s * 0.113f},
            vec3{0.132f, 0.135f, s * 0.088f}
        }, 0.010f, 6);
    }

    m.st = cRubber;
    m.tube(std::vector<vec3>{
        vec3{-0.082f, 0.412f, 0.230f},
        vec3{-0.035f, 0.378f, 0.244f},
        vec3{0.020f, 0.300f, 0.250f},
        vec3{0.105f, 0.200f, 0.242f},
        vec3{0.160f, 0.065f, 0.205f},
        vec3{0.142f, -0.080f, 0.168f},
        vec3{0.090f, -0.180f, 0.150f}
    }, 0.0062f, 6);
    m.st = cAlu;
    m.cyl(vec3{0.090f, -0.180f, 0.150f}, vec3{0.084f, -0.207f, 0.146f}, 0.009f, 0.007f, 6, true);

    m.st = cRubber;
    m.tube(std::vector<vec3>{
        vec3{-0.090f, 0.390f, -0.225f},
        vec3{-0.030f, 0.360f, -0.212f},
        vec3{0.035f, 0.300f, -0.185f},
        vec3{0.010f, 0.200f, -0.168f},
        vec3{-0.015f, 0.080f, -0.162f},
        vec3{-0.055f, -0.050f, -0.156f},
        vec3{-0.030f, -0.170f, -0.160f}
    }, 0.0056f, 6);
    m.st = cAlu;
    m.cyl(vec3{-0.030f, -0.170f, -0.160f}, vec3{-0.022f, -0.196f, -0.163f}, 0.008f, 0.0065f, 6, true);

    m.st = cRubber;
    m.tube(std::vector<vec3>{
        vec3{-0.090f, 0.360f, 0.235f},
        vec3{-0.055f, 0.330f, 0.135f},
        vec3{0.020f, 0.270f, 0.070f},
        vec3{0.052f, 0.170f, 0.040f},
        vec3{0.010f, 0.070f, 0.025f},
        vec3{-0.035f, -0.040f, 0.050f},
        vec3{-0.060f, -0.130f, 0.072f},
        vec3{-0.040f, -0.190f, 0.088f}
    }, 0.0048f, 5);
    m.st = cAlu;
    m.cyl(vec3{-0.040f, -0.190f, 0.088f}, vec3{-0.034f, -0.214f, 0.091f}, 0.0075f, 0.006f, 6, true);

    m.X = X0;
}

static void dsStrut(MB &m)
{
  if (NightMesh::append<grid_placed_dsStrut>(m, 123u)) return;
    const mat4 X0 = m.X;
    auto V = [](float x, float y, float z) { return vec3{x, y, z}; };
    Rng r(123);
    const float ay = 0.125f;

    m.st = S(0xcfd8dc, M_METAL, 0.16f, 0.0f, 0.95f);
    m.cyl(V(-0.333f, ay, 0.0f), V(-0.202f, ay, 0.0f), 0.0115f, 0.0115f, 10, true);

    m.st = S(0x26282b, M_METAL, 0.58f, 0.0f, 0.45f);
    m.cyl(V(-0.205f, ay, 0.0f), V(0.145f, ay, 0.0f), 0.028f, 0.028f, 14, true);

    m.st = S(0x6b3a24, M_METAL, 0.82f, 0.0f, 0.25f);
    float wa = r.r(-0.004f, 0.004f);
    float wb = r.r(-0.004f, 0.004f);
    m.cyl(V(-0.070f + wa, ay, 0.0f), V(-0.045f + wa, ay, 0.0f), 0.0305f, 0.0305f, 14, true);
    m.cyl(V(0.030f + wb, ay, 0.0f), V(0.052f + wb, ay, 0.0f), 0.0305f, 0.0305f, 14, true);

    m.st = S(0x4c4038, M_METAL, 0.72f, 0.0f, 0.35f);
    m.cyl(V(-0.215f, ay, 0.0f), V(-0.196f, ay, 0.0f), 0.036f, 0.034f, 12, true);
    m.cyl(V(-0.245f, ay, 0.0f), V(-0.229f, ay, 0.0f), 0.080f, 0.081f, 18, true);
    m.cyl(V(-0.252f, ay, 0.0f), V(-0.228f, ay, 0.0f), 0.025f, 0.028f, 12, true);
    m.cyl(V(0.073f, ay, 0.0f), V(0.083f, ay, 0.0f), 0.082f, 0.079f, 18, true);
    m.cyl(V(0.082f, ay, 0.0f), V(0.105f, ay, 0.0f), 0.037f, 0.033f, 12, true);

    m.st = S(0xa8842d, M_RUBBER, 0.84f, 0.0f, 0.0f);
    m.cyl(V(-0.229f, ay, 0.0f), V(-0.200f, ay, 0.0f), 0.031f, 0.022f, 10, true);

    const float turns = 6.5f;
    const int N = int(turns * 16.0f);
    std::vector<vec3> coil;
    coil.reserve(N + 1);
    for (int i = 0; i <= N; ++i) {
        float t = float(i) / float(N);
        float a = TAU * turns * t + 0.7f;
        float rad = 0.062f * (1.0f + r.r(-0.006f, 0.006f));
        float x = -0.230f + 0.304f * t + r.r(-0.0007f, 0.0007f);
        coil.push_back(V(x, ay + rad * cosf(a) + r.r(-0.0005f, 0.0005f), rad * sinf(a) + r.r(-0.0005f, 0.0005f)));
    }
    int i1 = N / 8;
    int i2 = N - N / 8;
    std::vector<vec3> c1(coil.begin(), coil.begin() + i1 + 1);
    std::vector<vec3> c2(coil.begin() + i1, coil.begin() + i2 + 1);
    std::vector<vec3> c3(coil.begin() + i2, coil.end());
    m.st = S(0x6f3b23, M_METAL, 0.82f, 0.0f, 0.20f);
    m.tube(c1, 0.0095f, 8);
    m.st = S(0xa8241c, M_CARPAINT, 0.50f, 0.0f, 0.25f);
    m.tube(c2, 0.0095f, 8);
    m.st = S(0x6f3b23, M_METAL, 0.82f, 0.0f, 0.20f);
    m.tube(c3, 0.0095f, 8);

    m.st = S(0x594c43, M_METAL, 0.74f, 0.0f, 0.35f);
    m.cyl(V(-0.326f, ay, 0.0f), V(-0.317f, ay, 0.0f), 0.050f, 0.050f, 16, true);
    m.cyl(V(-0.300f, ay, 0.0f), V(-0.291f, ay, 0.0f), 0.043f, 0.043f, 14, true);

    m.st = S(0x1c1c1e, M_RUBBER, 0.88f, 0.0f, 0.0f);
    m.cyl(V(-0.317f, ay, 0.0f), V(-0.295f, ay, 0.0f), 0.038f, 0.029f, 12, true);

    m.st = S(0x8b8a84, M_METAL, 0.52f, 0.0f, 0.75f);
    m.cyl(V(-0.342f, ay, 0.0f), V(-0.331f, ay, 0.0f), 0.019f, 0.019f, 6, true);
    m.cyl(V(-0.331f, ay, 0.0f), V(-0.326f, ay, 0.0f), 0.026f, 0.026f, 12, true);

    int bent = r.i(3);
    for (int i = 0; i < 3; ++i) {
        float a = 1.1f + TAU * float(i) / 3.0f + r.r(-0.04f, 0.04f);
        float sy = ay + 0.036f * cosf(a);
        float sz = 0.036f * sinf(a);
        if (i == bent) {
            std::vector<vec3> stud = { V(-0.324f, sy, sz), V(-0.333f, sy - 0.004f, sz + 0.003f), V(-0.339f, sy - 0.014f, sz + 0.007f) };
            m.st = S(0x665044, M_METAL, 0.72f, 0.0f, 0.45f);
            m.tube(stud, 0.006f, 6);
        } else {
            m.st = S(0x7c776f, M_METAL, 0.56f, 0.0f, 0.65f);
            m.cyl(V(-0.324f, sy, sz), V(-0.340f, sy + r.r(-0.0005f, 0.0005f), sz), 0.006f, 0.006f, 6, true);
            m.cyl(V(-0.339f, sy, sz), V(-0.331f, sy, sz), 0.0095f, 0.0095f, 6, true);
        }
    }

    m.st = S(0x4a4742, M_METAL, 0.72f, 0.0f, 0.35f);
    m.cyl(V(0.110f, ay, 0.0f), V(0.178f, ay, 0.0f), 0.036f, 0.039f, 14, true);
    m.roundBox(V(0.185f, 0.115f, 0.010f), V(0.055f, 0.055f, 0.034f), 0.012f);

    m.st = S(0x3c3d3f, M_METAL, 0.66f, 0.0f, 0.45f);
    m.box(V(0.145f, ay - 0.018f, -0.044f), V(0.012f, 0.008f, 0.021f));
    m.box(V(0.145f, ay + 0.018f, -0.044f), V(0.012f, 0.008f, 0.021f));
    m.cyl(V(0.145f, 0.089f, -0.044f), V(0.145f, 0.161f, -0.044f), 0.0055f, 0.0055f, 6, true);
    m.cyl(V(0.145f, 0.091f, -0.044f), V(0.145f, 0.099f, -0.044f), 0.009f, 0.009f, 6, true);
    m.cyl(V(0.145f, 0.151f, -0.044f), V(0.145f, 0.160f, -0.044f), 0.009f, 0.009f, 6, true);

    m.st = S(0x4a4742, M_METAL, 0.72f, 0.0f, 0.35f);
    m.cyl(V(0.168f, 0.090f, 0.0f), V(0.156f, 0.056f, -0.012f), 0.024f, 0.018f, 10, true);
    m.cyl(V(0.188f, 0.122f, -0.018f), V(0.174f, 0.106f, -0.056f), 0.022f, 0.014f, 10, true);
    m.cyl(V(0.224f, 0.130f, 0.018f), V(0.224f, 0.130f, 0.051f), 0.044f, 0.044f, 14, true);

    m.st = S(0x1d1d1f, M_RUBBER, 0.86f, 0.0f, 0.0f);
    m.cyl(V(0.156f, 0.060f, -0.011f), V(0.155f, 0.048f, -0.012f), 0.017f, 0.024f, 8, true);

    m.st = S(0x474644, M_METAL, 0.62f, 0.0f, 0.55f);
    m.ball(V(0.155f, 0.038f, -0.012f), V(0.021f, 0.021f, 0.021f), 8, 5);
    m.cyl(V(0.155f, 0.024f, -0.012f), V(0.155f, 0.040f, -0.012f), 0.025f, 0.022f, 10, true);

    m.st = S(0x6f6d69, M_METAL, 0.62f, 0.0f, 0.55f);
    m.cyl(V(0.224f, 0.130f, 0.050f), V(0.224f, 0.130f, 0.060f), 0.118f, 0.118f, 24, true);
    m.st = S(0x8d9192, M_METAL, 0.50f, 0.0f, 0.78f);
    m.cyl(V(0.224f, 0.130f, 0.064f), V(0.224f, 0.130f, 0.074f), 0.118f, 0.118f, 24, true);

    m.st = S(0x3a332d, M_METAL, 0.80f, 0.0f, 0.25f);
    for (int i = 0; i < 12; ++i) {
        float a = TAU * float(i) / 12.0f + 0.07f + r.r(-0.012f, 0.012f);
        float rr = 0.098f + r.r(-0.0015f, 0.0015f);
        vec3 p = V(0.224f + cosf(a) * rr, 0.130f + sinf(a) * rr, 0.062f);
        m.X = X0 * mTrans(p) * mQuat(qaxis(V(0.0f, 0.0f, 1.0f), a));
        m.box(V(0.0f, 0.0f, 0.0f), V(0.011f, 0.0036f, 0.0035f));
    }
    m.X = X0;

    m.st = S(0x4c4038, M_METAL, 0.72f, 0.0f, 0.35f);
    m.cyl(V(0.224f, 0.130f, 0.046f), V(0.224f, 0.130f, 0.087f), 0.068f, 0.062f, 16, true);

    m.st = S(0x585652, M_METAL, 0.58f, 0.0f, 0.55f);
    m.cyl(V(0.224f, 0.130f, 0.086f), V(0.224f, 0.130f, 0.102f), 0.050f, 0.047f, 16, true);

    m.st = S(0x8a8782, M_METAL, 0.50f, 0.0f, 0.80f);
    m.cyl(V(0.224f, 0.130f, 0.098f), V(0.224f, 0.130f, 0.114f), 0.016f, 0.018f, 6, true);
    for (int i = 0; i < 5; ++i) {
        float a = TAU * float(i) / 5.0f + 0.2f;
        float sx = 0.224f + 0.034f * cosf(a);
        float sy = 0.130f + 0.034f * sinf(a);
        m.cyl(V(sx, sy, 0.098f), V(sx, sy, 0.122f), 0.0055f, 0.0055f, 6, true);
    }

    m.st = S(0x27231f, M_PLAIN, 0.92f, 0.0f, 0.0f);
    m.box(V(0.224f, 0.224f, 0.0755f), V(0.028f, 0.024f, 0.0025f));
    m.box(V(0.224f, 0.224f, 0.0485f), V(0.028f, 0.024f, 0.0025f));

    m.st = S(0x9f1c16, M_CARPAINT, 0.50f, 0.0f, 0.20f);
    m.roundBox(V(0.224f, 0.236f, 0.090f), V(0.038f, 0.040f, 0.012f), 0.007f);
    m.roundBox(V(0.224f, 0.236f, 0.034f), V(0.038f, 0.040f, 0.012f), 0.007f);
    m.roundBox(V(0.224f, 0.264f, 0.062f), V(0.036f, 0.016f, 0.040f), 0.009f);

    m.st = S(0x77736c, M_METAL, 0.56f, 0.0f, 0.65f);
    m.cyl(V(0.198f, 0.238f, 0.100f), V(0.198f, 0.238f, 0.110f), 0.008f, 0.008f, 6, true);
    m.cyl(V(0.250f, 0.238f, 0.100f), V(0.250f, 0.238f, 0.110f), 0.008f, 0.008f, 6, true);

    m.st = S(0x4a4742, M_METAL, 0.72f, 0.0f, 0.35f);
    m.cyl(V(0.196f, 0.148f, 0.030f), V(0.200f, 0.202f, 0.034f), 0.010f, 0.012f, 8, true);
    m.cyl(V(0.232f, 0.148f, 0.030f), V(0.240f, 0.202f, 0.034f), 0.010f, 0.012f, 8, true);

    m.st = S(0x7a756d, M_METAL, 0.58f, 0.0f, 0.65f);
    m.cyl(V(0.206f, 0.278f, 0.062f), V(0.206f, 0.292f, 0.062f), 0.0045f, 0.0045f, 6, true);

    m.st = S(0x18191a, M_RUBBER, 0.86f, 0.0f, 0.0f);
    vec3 h0 = V(0.246f, 0.226f, 0.034f);
    vec3 h1 = V(0.262f, 0.212f, 0.016f);
    std::vector<vec3> hose = { h0, h1, V(0.254f, 0.184f, 0.010f), V(0.232f, 0.166f, 0.012f), V(0.212f, 0.154f, 0.020f), V(0.194f, 0.150f, 0.026f) };
    m.tube(hose, 0.005f, 6);
    m.st = S(0x7e7a72, M_METAL, 0.56f, 0.0f, 0.70f);
    m.cyl(lerp(h0, h1, 0.12f), lerp(h0, h1, 0.42f), 0.0075f, 0.0075f, 6, true);

    m.st = S(0x303236, M_METAL, 0.68f, 0.0f, 0.35f);
    vec3 ap = V(0.155f, 0.038f, -0.012f);
    vec3 b1 = V(-0.208f, 0.026f, 0.158f);
    vec3 b2 = V(-0.142f, 0.026f, -0.138f);
    m.cyl(ap, b1, 0.013f, 0.017f, 8, true);
    m.cyl(ap, b2, 0.013f, 0.017f, 8, true);
    m.cyl(V(0.020f, 0.033f, 0.050f), V(0.020f, 0.033f, -0.069f), 0.008f, 0.008f, 8, true);

    m.st = S(0x6e3d27, M_METAL, 0.80f, 0.0f, 0.25f);
    m.cyl(lerp(ap, b1, 0.80f + r.r(-0.02f, 0.02f)), lerp(ap, b1, 0.90f), 0.0182f, 0.0185f, 8, true);
    m.cyl(lerp(ap, b2, 0.74f + r.r(-0.02f, 0.02f)), lerp(ap, b2, 0.85f), 0.0178f, 0.0182f, 8, true);

    auto bushing = [&](vec3 c) {
        m.st = S(0x5a5047, M_METAL, 0.72f, 0.0f, 0.35f);
        m.cyl(V(c.x, c.y, c.z - 0.023f), V(c.x, c.y, c.z + 0.023f), 0.026f, 0.026f, 12, true);
        m.st = S(0x1c1c1e, M_RUBBER, 0.86f, 0.0f, 0.0f);
        m.cyl(V(c.x, c.y, c.z - 0.030f), V(c.x, c.y, c.z + 0.030f), 0.020f, 0.020f, 12, true);
        m.st = S(0x8a8580, M_METAL, 0.56f, 0.0f, 0.65f);
        m.cyl(V(c.x, c.y, c.z - 0.037f), V(c.x, c.y, c.z + 0.037f), 0.010f, 0.010f, 8, true);
    };
    bushing(b1);
    bushing(b2);

    vec3 k = V(0.172f, 0.100f, -0.060f);
    m.st = S(0x474644, M_METAL, 0.62f, 0.0f, 0.55f);
    m.ball(k, V(0.021f, 0.021f, 0.021f), 8, 5);

    m.st = S(0x1d1d1f, M_RUBBER, 0.86f, 0.0f, 0.0f);
    m.cyl(V(0.175f, 0.107f, -0.055f), V(0.171f, 0.095f, -0.063f), 0.014f, 0.022f, 8, true);

    std::vector<vec3> tie = {
        V(0.168f, 0.095f, -0.068f), V(0.132f, 0.070f, -0.088f),
        V(0.078f, 0.040f, -0.113f), V(0.022f, 0.025f, -0.138f),
        V(-0.040f, 0.022f, -0.160f), V(-0.075f, 0.022f, -0.170f),
        V(-0.105f, 0.050f, -0.178f), V(-0.140f, 0.060f, -0.183f),
        V(-0.175f, 0.036f, -0.190f), V(-0.215f, 0.022f, -0.196f),
        V(-0.248f, 0.026f, -0.200f)
    };
    m.st = S(0x34312e, M_METAL, 0.64f, 0.0f, 0.50f);
    m.tube(tie, 0.010f, 8);

    vec3 q0 = lerp(tie[3], tie[4], 0.18f);
    vec3 q1 = lerp(tie[3], tie[4], 0.86f);
    m.st = S(0x51443a, M_METAL, 0.70f, 0.0f, 0.40f);
    m.cyl(q0, q1, 0.015f, 0.015f, 8, true);
    m.st = S(0x7d776e, M_METAL, 0.56f, 0.0f, 0.65f);
    m.cyl(q0, lerp(q0, q1, 0.13f), 0.017f, 0.017f, 6, true);
    m.cyl(lerp(q0, q1, 0.87f), q1, 0.017f, 0.017f, 6, true);

    vec3 e = V(-0.260f, 0.021f, -0.203f);
    m.st = S(0x1d1d1f, M_RUBBER, 0.86f, 0.0f, 0.0f);
    m.cyl(V(-0.244f, 0.026f, -0.198f), V(-0.254f, 0.023f, -0.202f), 0.011f, 0.021f, 8, true);
    m.st = S(0x474644, M_METAL, 0.62f, 0.0f, 0.55f);
    m.ball(e, V(0.021f, 0.021f, 0.021f), 8, 5);
    m.cyl(V(-0.262f, 0.027f, -0.204f), V(-0.268f, 0.050f, -0.210f), 0.008f, 0.006f, 6, true);

    m.X = X0;
}

static void dsBrickClump(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsBrickClump>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);
    const float yaw = 0.5235988f;
    const float tilt = 0.3676f;
    const float st = 0.359375f;
    const float ct = 0.933193f;
    const float ox = 0.0f;
    const float oz = 0.002f;
    const float py = 0.016f * ct + 0.16f * st;
    const float z0 = -0.1245f, z1 = -0.0415f, z2 = 0.0415f, z3 = 0.1245f;
    const mat4 T = mTrans(vec3{ox, py, oz}) * mQuat(qaxis(vec3{0,1,0}, yaw)) * mQuat(qaxis(vec3{1,0,0}, tilt));

    auto brickTone = [&](int t) {
        float ro = r.r(0.82f, 0.93f);
        if (t == 0) m.st = S(0x9A4B33, M_STONE, ro);
        else if (t == 1) m.st = S(0x8A3E2B, M_STONE, ro);
        else if (t == 2) m.st = S(0xA6573B, M_STONE, ro);
        else if (t == 3) m.st = S(0x7C3726, M_STONE, ro);
        else if (t == 4) m.st = S(0x6E3326, M_STONE, ro);
        else m.st = S(0x93452E, M_STONE, ro);
    };
    auto mortarTone = [&]() {
        float ro = r.r(0.91f, 0.98f);
        int k = r.i(4);
        if (k == 0) m.st = S(0xA9A498, M_STONE, ro);
        else if (k == 1) m.st = S(0x989489, M_STONE, ro);
        else if (k == 2) m.st = S(0xB6B0A2, M_STONE, ro);
        else m.st = S(0x87847B, M_STONE, ro);
    };
    auto plasterTone = [&]() {
        float ro = r.r(0.88f, 0.95f);
        int k = r.i(4);
        if (k == 0) m.st = S(0xD0C8B6, M_PLAIN, ro);
        else if (k == 1) m.st = S(0xC4BCA9, M_PLAIN, ro);
        else if (k == 2) m.st = S(0xBDB5A4, M_STONE, ro);
        else m.st = S(0x9A9488, M_PLAIN, ro);
    };

    auto prism = [&](float ax, float az, float bx, float bz, float cx, float cz, float dx, float dz, float yt, float yb) {
        m.X = X0 * T;
        vec3 A{ax, yt, az}, B{bx, yt, bz}, C{cx, yt, cz}, D{dx, yt, dz};
        vec3 dn{0.0f, yb - yt, 0.0f};
        m.quad(A, B, C, D);
        m.quad(D + dn, C + dn, B + dn, A + dn);
        m.quad(B, A, A + dn, B + dn);
        m.quad(C, B, B + dn, C + dn);
        m.quad(D, C, C + dn, D + dn);
        m.quad(A, D, D + dn, A + dn);
    };

    auto lbox = [&](float cx, float cy, float cz, float hx, float hy, float hz, float rot) {
        m.X = X0 * T * mTrans(vec3{cx, cy, cz}) * mQuat(qaxis(vec3{0,1,0}, rot));
        m.box(vec3{0,0,0}, vec3{hx, hy, hz});
    };

    auto brick = [&](float xa, float xb, float zc, int tone, int brk) {
        float len = xb - xa;
        float hx = len * 0.5f - 0.0012f + r.r(-0.0012f, 0.0008f);
        float hy = 0.0572f - r.r(0.0f, 0.0012f);
        float hz = 0.0355f - r.r(0.0002f, 0.0013f);
        float cx = (xa + xb) * 0.5f + r.r(-0.0012f, 0.0012f);
        float cz = zc + r.r(-0.0010f, 0.0010f);
        float rot = r.r(-0.014f, 0.014f);
        float fil = r.r(0.0055f, 0.0095f);
        brickTone(tone);
        mat4 Xb = X0 * T * mTrans(vec3{cx, hy, cz}) * mQuat(qaxis(vec3{0,1,0}, rot));
        m.X = Xb;
        m.roundBox(vec3{0,0,0}, vec3{hx, hy, hz}, fil);
        if (brk != 0) {
            int n = 1 + r.i(2);
            for (int k = 0; k < n; ++k) {
                float chx = r.r(0.006f, 0.012f);
                float chy = r.r(0.011f, 0.022f);
                float chz = r.r(0.009f, 0.020f);
                float px = (float)brk * (hx + chx - 0.009f);
                float pyc = r.r(-hy + chy + 0.004f, hy - chy - 0.003f);
                float pz = r.r(-(hz - chz * 0.55f), hz - chz * 0.55f);
                if (r.chance(0.5f)) m.st = S(0x6B3125, M_ROCK, 0.94f);
                else m.st = S(0x7A3A28, M_STONE, 0.92f);
                m.X = Xb * mTrans(vec3{px, pyc, pz}) * mQuat(qaxis(vec3{0,1,0}, r.r(-0.35f, 0.35f))) * mQuat(qaxis(vec3{0,0,1}, r.r(-0.22f, 0.22f)));
                m.box(vec3{0,0,0}, vec3{chx, chy, chz});
            }
        }
    };

    auto mortarBox = [&](float cx, float cz, float hx, float hz, float topY, float rot) {
        mortarTone();
        float yb = -0.002f;
        float hy = (topY - yb) * 0.5f;
        float yc = (topY + yb) * 0.5f;
        m.X = X0 * T * mTrans(vec3{cx, yc, cz}) * mQuat(qaxis(vec3{0,1,0}, rot));
        m.box(vec3{0,0,0}, vec3{hx, hy, hz});
    };

    plasterTone();
    prism(-0.345f, 0.004f, 0.352f, 0.002f, 0.354f, -0.160f, -0.338f, -0.160f, 0.0f, -0.016f);
    plasterTone();
    prism(-0.360f, 0.160f, 0.354f, 0.160f, 0.348f, 0.006f, -0.352f, 0.008f, 0.0f, -0.016f);
    plasterTone();
    prism(-0.374f, 0.148f, -0.324f, 0.155f, -0.320f, 0.092f, -0.366f, 0.096f, 0.010f, -0.016f);
    plasterTone();
    prism(0.294f, -0.016f, 0.371f, -0.026f, 0.362f, -0.082f, 0.286f, -0.073f, 0.009f, -0.016f);
    plasterTone();
    prism(-0.374f, -0.112f, -0.304f, -0.120f, -0.312f, -0.168f, -0.368f, -0.161f, 0.008f, -0.016f);
    plasterTone();
    prism(-0.318f, 0.150f, -0.252f, 0.144f, -0.246f, 0.104f, -0.306f, 0.110f, 0.006f, -0.004f);
    plasterTone();
    prism(0.280f, -0.028f, 0.334f, -0.032f, 0.330f, -0.070f, 0.278f, -0.066f, 0.005f, -0.004f);
    plasterTone();
    prism(0.300f, -0.110f, 0.360f, -0.118f, 0.352f, -0.164f, 0.306f, -0.161f, 0.008f, -0.016f);
    plasterTone();
    prism(0.322f, 0.158f, 0.372f, 0.150f, 0.366f, 0.106f, 0.318f, 0.112f, 0.007f, -0.016f);

    brick(-0.350f, -0.256f, z0, 0, -1);
    brick(-0.244f, -0.004f, z0, 1, 0);
    brick( 0.008f,  0.248f, z0, 2, 0);
    brick( 0.260f,  0.350f, z0, 3, 1);
    brick(-0.350f, -0.234f, z1, 4, -1);
    brick(-0.222f,  0.018f, z1, 0, 0);
    brick( 0.030f,  0.270f, z1, 5, 0);
    brick(-0.350f, -0.260f, z2, 1, -1);
    brick(-0.248f, -0.008f, z2, 2, 0);
    brick( 0.004f,  0.244f, z2, 3, 0);
    brick( 0.256f,  0.350f, z2, 0, 1);
    brick(-0.222f,  0.018f, z3, 5, 0);
    brick( 0.030f,  0.270f, z3, 1, 0);
    brick( 0.282f,  0.350f, z3, 4, 1);

    m.st = S(0x33251F, M_PLAIN, 0.97f);
    lbox(-0.195f, 0.1132f, -0.118f, 0.027f, 0.0024f, 0.0022f, 0.45f);
    lbox(-0.150f, 0.1132f, -0.125f, 0.024f, 0.0024f, 0.0022f, -0.38f);
    lbox(-0.105f, 0.1132f, -0.131f, 0.018f, 0.0024f, 0.0022f, 0.28f);
    lbox( 0.115f, 0.1132f, -0.041f, 0.030f, 0.0024f, 0.0022f, -0.32f);
    lbox( 0.162f, 0.1132f, -0.047f, 0.025f, 0.0024f, 0.0022f, 0.42f);
    lbox( 0.202f, 0.1132f, -0.036f, 0.018f, 0.0024f, 0.0022f, -0.22f);
    lbox( 0.085f, 0.1132f, 0.047f, 0.026f, 0.0024f, 0.0022f, 0.35f);
    lbox( 0.132f, 0.1132f, 0.039f, 0.026f, 0.0024f, 0.0022f, -0.45f);
    lbox( 0.172f, 0.1132f, 0.043f, 0.016f, 0.0024f, 0.0022f, 0.20f);
    lbox( 0.132f, 0.1132f, 0.125f, 0.026f, 0.0024f, 0.0022f, 0.22f);
    lbox( 0.176f, 0.1132f, 0.131f, 0.020f, 0.0024f, 0.0022f, -0.30f);

    mortarBox(-0.024f, -0.083f, 0.324f, 0.0105f, r.r(0.098f, 0.103f), r.r(-0.006f, 0.006f));
    mortarBox( 0.305f, -0.081f, 0.020f, 0.0080f, r.r(0.092f, 0.097f), 0.28f);
    mortarBox(-0.036f,  0.000f, 0.312f, 0.0105f, r.r(0.098f, 0.103f), r.r(-0.006f, 0.006f));
    mortarBox( 0.282f,  0.001f, 0.015f, 0.0080f, r.r(0.092f, 0.097f), 0.30f);
    mortarBox( 0.063f,  0.083f, 0.289f, 0.0105f, r.r(0.098f, 0.103f), r.r(-0.006f, 0.006f));
    mortarBox(-0.236f,  0.081f, 0.014f, 0.0080f, r.r(0.092f, 0.097f), -0.35f);

    mortarBox(-0.250f, z0, 0.0105f, 0.0368f, r.r(0.098f, 0.103f), r.r(-0.010f, 0.010f));
    mortarBox( 0.002f, z0, 0.0105f, 0.0368f, r.r(0.098f, 0.103f), r.r(-0.010f, 0.010f));
    mortarBox( 0.254f, z0, 0.0105f, 0.0368f, r.r(0.098f, 0.103f), r.r(-0.010f, 0.010f));
    mortarBox(-0.228f, z1, 0.0105f, 0.0368f, r.r(0.098f, 0.103f), r.r(-0.010f, 0.010f));
    mortarBox( 0.024f, z1, 0.0105f, 0.0368f, r.r(0.098f, 0.103f), r.r(-0.010f, 0.010f));
    mortarBox(-0.254f, z2, 0.0105f, 0.0368f, r.r(0.098f, 0.103f), r.r(-0.010f, 0.010f));
    mortarBox(-0.002f, z2, 0.0105f, 0.0368f, r.r(0.098f, 0.103f), r.r(-0.010f, 0.010f));
    mortarBox( 0.250f, z2, 0.0105f, 0.0368f, r.r(0.098f, 0.103f), r.r(-0.010f, 0.010f));
    mortarBox( 0.024f, z3, 0.0105f, 0.0368f, r.r(0.098f, 0.103f), r.r(-0.010f, 0.010f));
    mortarBox( 0.276f, z3, 0.0105f, 0.0368f, r.r(0.098f, 0.103f), r.r(-0.010f, 0.010f));
    mortarBox( 0.272f, z1, 0.0070f, 0.0210f, r.r(0.084f, 0.095f), 0.10f);
    mortarBox(-0.224f, z3, 0.0070f, 0.0200f, r.r(0.084f, 0.095f), -0.12f);

    mortarTone(); lbox(-0.070f, 0.1105f, -0.083f, 0.022f, 0.005f, 0.010f, 0.12f);
    mortarTone(); lbox( 0.060f, 0.1105f,  0.000f, 0.018f, 0.0045f, 0.009f, -0.18f);
    mortarTone(); lbox( 0.140f, 0.1095f,  0.083f, 0.024f, 0.005f, 0.010f, 0.15f);
    mortarTone(); lbox( 0.002f, 0.1105f, -0.1245f, 0.010f, 0.005f, 0.015f, 0.35f);
    mortarTone(); lbox(-0.002f, 0.1100f,  0.0415f, 0.011f, 0.0045f, 0.013f, -0.40f);
    mortarTone(); lbox( 0.024f, 0.1105f,  0.1245f, 0.010f, 0.005f, 0.014f, 0.30f);
    mortarTone(); lbox( 0.270f, 0.1080f, -0.0415f, 0.012f, 0.005f, 0.012f, -0.25f);

    brickTone(3); lbox(-0.282f, 0.012f, 0.128f, 0.014f, 0.006f, 0.010f, 0.55f);
    mortarTone(); lbox(-0.237f, 0.006f, 0.102f, 0.008f, 0.006f, 0.010f, 0.25f);
    mortarTone(); lbox(-0.343f, 0.015f, 0.134f, 0.011f, 0.005f, 0.008f, 0.30f);
    brickTone(1); lbox( 0.306f, 0.010f, -0.050f, 0.010f, 0.005f, 0.008f, 0.40f);
    mortarTone(); lbox( 0.336f, 0.015f, -0.058f, 0.012f, 0.006f, 0.008f, -0.30f);

    m.st = S(0x8C3F2C, M_STONE, r.r(0.84f, 0.92f));
    m.X = X0 * mTrans(vec3{-0.24817f, 0.0575f, -0.06784f}) * mQuat(qaxis(vec3{0,1,0}, yaw));
    m.roundBox(vec3{0,0,0}, vec3{0.060f, 0.0575f, 0.0355f}, 0.006f);
    m.st = S(0x9D5037, M_STONE, r.r(0.84f, 0.92f));
    m.X = X0 * mTrans(vec3{0.04195f, 0.0575f, -0.23534f}) * mQuat(qaxis(vec3{0,1,0}, yaw));
    m.roundBox(vec3{0,0,0}, vec3{0.055f, 0.0575f, 0.0352f}, 0.006f);

    mortarTone(); m.X = X0 * mTrans(vec3{0.020f, 0.008f, 0.190f}) * mQuat(qaxis(vec3{0,1,0}, 0.60f));
    m.box(vec3{0,0,0}, vec3{0.018f, 0.008f, 0.012f});
    brickTone(4); m.X = X0 * mTrans(vec3{0.112f, 0.006f, 0.116f}) * mQuat(qaxis(vec3{0,1,0}, -0.40f));
    m.box(vec3{0,0,0}, vec3{0.014f, 0.006f, 0.010f});
    plasterTone(); m.X = X0 * mTrans(vec3{-0.112f, 0.007f, 0.266f}) * mQuat(qaxis(vec3{0,1,0}, 0.25f));
    m.box(vec3{0,0,0}, vec3{0.016f, 0.007f, 0.011f});
    mortarTone(); m.X = X0 * mTrans(vec3{0.225f, 0.006f, 0.088f}) * mQuat(qaxis(vec3{0,1,0}, -0.55f));
    m.box(vec3{0,0,0}, vec3{0.013f, 0.006f, 0.009f});
    mortarTone(); m.X = X0 * mTrans(vec3{0.300f, 0.005f, 0.004f}) * mQuat(qaxis(vec3{0,1,0}, 0.30f));
    m.box(vec3{0,0,0}, vec3{0.010f, 0.005f, 0.008f});

    m.X = X0;
}

static void dsBurstTyre(MB &m, int seed){
  if (NightMesh::append<grid_placed_dsBurstTyre>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;
    const float gapA = 0.72f, gapB = 1.68f;

    auto pol = [](float ang, float rad, float y){ return vec3{cosf(ang) * rad, y, sinf(ang) * rad}; };
    auto lathe = [&](const std::vector<vec2> &pr, float a0, float a1, int segs){
        float step = (a1 - a0) / (float)segs;
        for (int i = 0; i < segs; ++i){
            float t0 = a0 + step * i, t1 = t0 + step;
            float c0 = cosf(t0), s0 = sinf(t0), c1 = cosf(t1), s1 = sinf(t1);
            for (int k = 0; k + 1 < (int)pr.size(); ++k){
                vec3 A{pr[k].x * c0, pr[k].y, pr[k].x * s0};
                vec3 B{pr[k].x * c1, pr[k].y, pr[k].x * s1};
                vec3 C{pr[k + 1].x * c1, pr[k + 1].y, pr[k + 1].x * s1};
                vec3 D{pr[k + 1].x * c0, pr[k + 1].y, pr[k + 1].x * s0};
                m.quad(A, D, C, B);
            }
        }
    };

    // tyre carcass (rests on its lower sidewall bulge at Y = 0)
    m.st = S(0x151515, M_RUBBER, 0.88f);
    std::vector<vec2> carc = {
        {0.200f,0.028f},{0.230f,0.010f},{0.262f,0.000f},{0.288f,0.018f},
        {0.297f,0.038f},{0.301f,0.052f},{0.301f,0.148f},{0.297f,0.162f},
        {0.288f,0.182f},{0.262f,0.200f},{0.230f,0.190f},{0.200f,0.172f}
    };
    lathe(carc, 0.f, TAU, 26);

    // remaining tread band with circumferential grooves, missing sector
    m.st = S(0x1A1A1A, M_RUBBER, 0.84f);
    std::vector<vec2> trd = {
        {0.298f,0.040f},{0.308f,0.050f},{0.310f,0.058f},{0.310f,0.072f},
        {0.3025f,0.076f},{0.310f,0.080f},{0.310f,0.097f},{0.3025f,0.101f},
        {0.310f,0.105f},{0.310f,0.122f},{0.3025f,0.127f},{0.310f,0.132f},
        {0.310f,0.146f},{0.308f,0.154f},{0.298f,0.162f}
    };
    lathe(trd, gapB, gapA + TAU, 24);

    // lateral sipes on the ribs
    m.st = S(0x0C0C0C, M_RUBBER, 0.92f);
    const float ribY[4] = {0.065f, 0.0885f, 0.1135f, 0.139f};
    const float ribH[4] = {0.0065f, 0.0080f, 0.0080f, 0.0065f};
    for (int k = 0; k < 10; ++k){
        int ri = k % 4;
        float ang = r.r(gapB + 0.10f, gapA + TAU - 0.10f);
        vec3 c{cosf(ang) * 0.3102f, ribY[ri] + r.r(-0.001f, 0.001f), sinf(ang) * 0.3102f};
        m.X = X0 * mTrans(c) * mQuat(qaxis(vec3{0,1,0}, -ang));
        m.box(vec3{0,0,0}, vec3{0.0006f, ribH[ri] * r.r(0.85f, 1.0f), r.r(0.0016f, 0.0024f)});
    }
    m.X = X0;

    // peeled-back tread flap curling up over the shoulder
    const float fth[7] = {1.68f,1.588f,1.50f,1.405f,1.315f,1.22f,1.13f};
    const float fLr[7] = {0.303f,0.309f,0.309f,0.306f,0.299f,0.286f,0.264f};
    const float fLy[7] = {0.040f,0.060f,0.086f,0.116f,0.148f,0.186f,0.202f};
    const float fUr[7] = {0.303f,0.302f,0.299f,0.291f,0.277f,0.254f,0.226f};
    const float fUy[7] = {0.162f,0.176f,0.198f,0.222f,0.250f,0.274f,0.296f};
    vec3 opL[7], opU[7], ipL[7], ipU[7];
    for (int i = 0; i < 7; ++i){
        float dr = fUr[i] - fLr[i], dy = fUy[i] - fLy[i];
        float ln = sqrtf(dr * dr + dy * dy);
        vec3 er{cosf(fth[i]), 0.f, sinf(fth[i])};
        vec3 nrm = er * (dy / ln) + vec3{0.f, -dr / ln, 0.f};
        vec3 pl = er * fLr[i] + vec3{0.f, fLy[i], 0.f};
        vec3 pu = er * fUr[i] + vec3{0.f, fUy[i], 0.f};
        opL[i] = pl + nrm * 0.0032f; ipL[i] = pl - nrm * 0.0032f;
        opU[i] = pu + nrm * 0.0032f; ipU[i] = pu - nrm * 0.0032f;
    }
    m.st = S(0x181818, M_RUBBER, 0.86f);
    for (int i = 0; i < 6; ++i) m.quad(opL[i], opL[i + 1], opU[i + 1], opU[i]);
    m.st = S(0x2C2A27, M_RUBBER, 0.92f);
    for (int i = 0; i < 6; ++i) m.quad(ipL[i], ipU[i], ipU[i + 1], ipL[i + 1]);
    m.st = S(0x1B1B1B, M_RUBBER, 0.88f);
    for (int i = 0; i < 6; ++i){
        m.quad(opL[i], opL[i + 1], ipL[i + 1], ipL[i]);
        m.quad(opL[i], ipL[i], ipL[i + 1], opL[i + 1]);
        m.quad(opU[i], opU[i + 1], ipU[i + 1], ipU[i]);
        m.quad(opU[i], ipU[i], ipU[i + 1], opU[i + 1]);
    }
    m.quad(opL[6], opU[6], ipU[6], ipL[6]);
    m.quad(opL[6], ipL[6], ipU[6], opU[6]);

    // steel wires splaying out of the torn flap tip
    m.st = S(0xA8ABAE, M_METAL, 0.48f, 0.0f, 0.9f);
    for (int k = 0; k < 5; ++k){
        vec3 b0 = lerp(opL[6], opU[6], r.r(0.08f, 0.92f));
        vec3 dir = norm(vec3{sinf(fth[6]), r.r(0.5f, 1.0f), -cosf(fth[6])});
        m.cyl(b0 - dir * 0.002f, b0 + dir * r.r(0.014f, 0.030f), 0.0017f, 0.0011f, 4, false);
    }
    for (int k = 0; k < 2; ++k){
        vec3 b0 = lerp(opL[6], opU[6], r.r(0.2f, 0.8f));
        vec3 t6{sinf(fth[6]), 0.f, -cosf(fth[6])};
        vec3 p1 = b0 + t6 * 0.014f + vec3{0.f, 0.010f, 0.f};
        vec3 p2 = p1 + t6 * 0.012f + vec3{0.f, 0.018f, 0.f} - vec3{cosf(fth[6]), 0.f, sinf(fth[6])} * 0.004f;
        m.tube({b0, p1, p2}, 0.0016f, 4);
    }

    // exposed steel belt wires on the bare carcass in the gap
    const float wy[4] = {0.070f, 0.091f, 0.112f, 0.133f};
    for (int j = 0; j < 4; ++j){
        std::vector<vec3> pts;
        for (int i = 0; i < 6; ++i) pts.push_back(pol(0.78f + 0.85f * i / 5.f, 0.3028f, wy[j]));
        m.tube(pts, 0.0022f, 5);
    }
    for (int k = 0; k < 5; ++k){
        float a1 = 0.80f + k * 0.158f, a2 = a1 + 0.115f;
        m.cyl(pol(a1, 0.3028f, 0.070f), pol(a2, 0.3028f, 0.133f), 0.0016f, 0.0016f, 4, false);
        m.cyl(pol(a1, 0.3028f, 0.133f), pol(a2, 0.3028f, 0.070f), 0.0016f, 0.0016f, 4, false);
    }
    for (int k = 0; k < 3; ++k){
        float ang = r.r(0.82f, 1.45f), yy = r.r(0.076f, 0.125f);
        vec3 er{cosf(ang), 0.f, sinf(ang)}, et{-sinf(ang), 0.f, cosf(ang)};
        vec3 p0 = er * 0.3005f + vec3{0.f, yy, 0.f};
        vec3 p1 = er * 0.3068f + et * r.r(-0.01f, 0.01f) + vec3{0.f, yy + r.r(0.012f, 0.022f), 0.f};
        vec3 p2 = er * 0.3045f + et * r.r(-0.02f, 0.02f) + vec3{0.f, yy + r.r(0.030f, 0.046f), 0.f};
        m.tube({p0, p1, p2}, 0.0016f, 4);
    }
    for (int k = 0; k < 4; ++k){
        float yy = r.r(0.068f, 0.132f);
        m.cyl(pol(gapA + 0.003f, 0.3045f, yy), pol(gapA - 0.030f, 0.3035f, yy + r.r(-0.003f, 0.008f)), 0.0015f, 0.0011f, 4, false);
    }

    // torn rubber crumbs caught in the wire zone
    m.st = S(0x202020, M_RUBBER, 0.92f);
    for (int k = 0; k < 5; ++k){
        float ang = r.r(0.80f, 1.60f), yy = r.r(0.062f, 0.140f);
        vec3 c = pol(ang, 0.3035f, yy);
        m.X = X0 * mTrans(c) * mQuat(qaxis(vec3{0,1,0}, -ang)) * mQuat(qaxis(vec3{0,0,1}, r.r(-0.6f, 0.6f)));
        m.box(vec3{0,0,0}, vec3{r.r(0.002f, 0.004f), r.r(0.004f, 0.008f), r.r(0.004f, 0.009f)});
    }
    m.X = X0;

    // steel rim barrel + flange lip
    m.st = S(0x8A8E93, M_METAL, 0.58f, 0.0f, 0.75f);
    std::vector<vec2> bar = {
        {0.203f,0.030f},{0.204f,0.150f},{0.2075f,0.168f},{0.208f,0.176f},
        {0.2045f,0.183f},{0.198f,0.183f},{0.196f,0.176f},{0.196f,0.045f}
    };
    lathe(bar, 0.f, TAU, 24);

    // dished wheel disc
    std::vector<vec2> dsc = {
        {0.196f,0.118f},{0.180f,0.132f},{0.150f,0.143f},{0.112f,0.151f},
        {0.090f,0.155f},{0.086f,0.157f},{0.050f,0.157f},{0.047f,0.161f},
        {0.030f,0.161f},{0.030f,0.150f}
    };
    lathe(dsc, 0.f, TAU, 24);

    // dark hub bore plug
    m.st = S(0x111214, M_PLAIN, 0.9f);
    m.cyl(vec3{0.f,0.1495f,0.f}, vec3{0.f,0.152f,0.f}, 0.0308f, 0.0308f, 14, true);

    // five wheel nuts and protruding studs
    m.st = S(0x6C7075, M_METAL, 0.56f, 0.0f, 0.85f);
    for (int k = 0; k < 5; ++k){
        vec3 c = pol(0.32f + k * TAU / 5.f, 0.068f, 0.f);
        m.cyl(vec3{c.x, 0.1565f, c.z}, vec3{c.x, 0.1745f, c.z}, 0.0126f, 0.0122f, 6, true);
    }
    m.st = S(0x505459, M_METAL, 0.55f, 0.0f, 0.9f);
    for (int k = 0; k < 5; ++k){
        vec3 c = pol(0.32f + k * TAU / 5.f, 0.068f, 0.f);
        m.cyl(vec3{c.x, 0.1735f, c.z}, vec3{c.x, 0.1835f, c.z}, 0.0052f, 0.0050f, 6, true);
    }

    auto dsurfY = [](float rr){
        const float R0[6] = {0.196f,0.180f,0.150f,0.112f,0.090f,0.086f};
        const float Y0[6] = {0.118f,0.132f,0.143f,0.151f,0.155f,0.157f};
        for (int k = 0; k < 5; ++k)
            if (rr <= R0[k] && rr >= R0[k + 1]){
                float t = (R0[k] - rr) / (R0[k] - R0[k + 1]);
                return Y0[k] + (Y0[k + 1] - Y0[k]) * t;
            }
        return 0.157f;
    };

    // rust blooms on the rim face
    m.st = S(0x7A4525, M_PLAIN, 0.92f);
    for (int k = 0; k < 8; ++k){
        int bi = r.i(3);
        float hi = (bi == 0) ? 0.196f : (bi == 1) ? 0.180f : 0.150f;
        float lo = (bi == 0) ? 0.180f : (bi == 1) ? 0.150f : 0.112f;
        float hr = r.r(0.0025f, 0.0055f);
        float rc = r.r(lo + hr + 0.0008f, hi - hr - 0.0008f);
        float ac = r.r(0.f, TAU), dth = r.r(0.005f, 0.013f) / rc;
        m.quad(pol(ac - dth, rc - hr, dsurfY(rc - hr) + 0.0007f), pol(ac + dth, rc - hr, dsurfY(rc - hr) + 0.0007f),
               pol(ac + dth, rc + hr, dsurfY(rc + hr) + 0.0007f), pol(ac - dth, rc + hr, dsurfY(rc + hr) + 0.0007f));
    }

    // bright scratches through the paint
    m.st = S(0xC6CACE, M_METAL, 0.47f, 0.0f, 0.92f);
    for (int k = 0; k < 18; ++k){
        int bi = r.i(3);
        float hi = (bi == 0) ? 0.196f : (bi == 1) ? 0.180f : 0.150f;
        float lo = (bi == 0) ? 0.180f : (bi == 1) ? 0.150f : 0.112f;
        float ra = r.r(lo + 0.003f, hi - 0.003f), rb = r.r(lo + 0.003f, hi - 0.003f);
        float ac = r.r(0.f, TAU);
        float da = (r.chance(0.5f) ? 1.f : -1.f) * r.r(0.012f, 0.030f) / ((ra + rb) * 0.5f);
        vec3 p1 = pol(ac, ra, 0.f), p2 = pol(ac + da, rb, 0.f);
        vec3 d2{p2.x - p1.x, 0.f, p2.z - p1.z};
        vec3 w = norm(vec3{-d2.z, 0.f, d2.x}) * r.r(0.0006f, 0.0015f);
        vec3 c1 = p1 - w, c2 = p1 + w, c3 = p2 + w, c4 = p2 - w;
        c1.y = dsurfY(sqrtf(c1.x * c1.x + c1.z * c1.z)) + 0.0012f;
        c2.y = dsurfY(sqrtf(c2.x * c2.x + c2.z * c2.z)) + 0.0012f;
        c3.y = dsurfY(sqrtf(c3.x * c3.x + c3.z * c3.z)) + 0.0012f;
        c4.y = dsurfY(sqrtf(c4.x * c4.x + c4.z * c4.z)) + 0.0012f;
        m.quad(c1, c2, c3, c4);
    }

    // tyre valve
    float vang = 3.45f;
    vec3 ver{cosf(vang), 0.f, sinf(vang)};
    float vr = 0.158f;
    vec3 vn = norm(vec3{ver.x * 0.3667f, 1.f, ver.z * 0.3667f});
    vec3 vb = ver * vr + vec3{0.f, dsurfY(vr), 0.f} - vn * 0.002f;
    m.st = S(0x151515, M_RUBBER, 0.86f);
    vec3 v1 = vb + vn * 0.022f;
    m.cyl(vb, v1, 0.0075f, 0.0066f, 8, true);
    m.st = S(0x9A9DA0, M_METAL, 0.5f, 0.0f, 0.85f);
    vec3 v2 = v1 + vn * 0.026f;
    m.cyl(v1 - vn * 0.002f, v2, 0.0042f, 0.0042f, 8, true);
    m.st = S(0x8B7442, M_METAL, 0.5f, 0.0f, 0.8f);
    vec3 v3 = v2 + vn * 0.007f;
    m.cyl(v2 - vn * 0.001f, v3, 0.0049f, 0.0049f, 8, true);
    m.st = S(0x1C1C1C, M_RUBBER, 0.8f);
    vec3 v4 = v3 + vn * 0.013f;
    m.cyl(v3 - vn * 0.001f, v4, 0.0058f, 0.0051f, 8, true);

    // clip-on balance weight on the flange lip
    float wang = 5.05f;
    m.st = S(0x7F8387, M_METAL, 0.62f, 0.0f, 0.7f);
    vec3 wc = pol(wang, 0.2115f, 0.176f);
    m.X = X0 * mTrans(wc) * mQuat(qaxis(vec3{0,1,0}, -wang));
    m.box(vec3{0,0,0}, vec3{0.0060f, 0.0105f, 0.0135f});
    m.box(vec3{-0.0075f, 0.001f, 0.f}, vec3{0.0020f, 0.0080f, 0.0075f});
    m.X = X0;

    auto sideY = [](float rr){
        if (rr >= 0.262f){ float t = (rr - 0.262f) / 0.026f; return 0.200f + (0.182f - 0.200f) * t; }
        float t = (rr - 0.230f) / 0.032f; return 0.190f + (0.200f - 0.190f) * t;
    };
    auto sidePt = [&](float ang, float rr, float off){
        float slope = (rr >= 0.262f) ? (0.182f - 0.200f) / 0.026f : (0.200f - 0.190f) / 0.032f;
        float nr = -slope, ny = 1.f, ln = sqrtf(nr * nr + ny * ny);
        nr /= ln; ny /= ln;
        vec3 er{cosf(ang), 0.f, sinf(ang)};
        return er * (rr + nr * off) + vec3{0.f, sideY(rr) + ny * off, 0.f};
    };

    // rubber moulding whiskers
    m.st = S(0x141414, M_RUBBER, 0.9f);
    for (int k = 0; k < 10; ++k){
        int sg = r.i(2);
        float lo = (sg == 0) ? 0.264f : 0.234f, hi = (sg == 0) ? 0.286f : 0.258f;
        float rr = r.r(lo, hi), ang = r.r(0.f, TAU);
        m.cyl(sidePt(ang, rr, -0.001f), sidePt(ang, rr, r.r(0.006f, 0.012f)), 0.0014f, 0.0006f, 4, false);
    }

    // dusty scuffs on the sidewall
    m.st = S(0x33302C, M_RUBBER, 0.95f);
    for (int k = 0; k < 5; ++k){
        int sg = r.i(2);
        float lo = (sg == 0) ? 0.268f : 0.234f, hi = (sg == 0) ? 0.284f : 0.258f;
        float rc = r.r(lo + 0.004f, hi - 0.004f), hr = r.r(0.002f, 0.004f);
        float ac = r.r(0.f, TAU), dth = r.r(0.006f, 0.012f) / rc;
        m.quad(sidePt(ac - dth, rc - hr, 0.0008f), sidePt(ac + dth, rc - hr, 0.0008f),
               sidePt(ac + dth, rc + hr, 0.0008f), sidePt(ac - dth, rc + hr, 0.0008f));
    }

    m.X = X0;
}

static void dsDriveShaft(MB &m)
{
  if (NightMesh::append<grid_placed_dsDriveShaft>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(0x51A7);
    const float CY = 0.082f, HX = 0.434f, SAG = 0.010f, BOW = 0.008f, TUBE_R = 0.048f;

    auto tubePt = [&](float t) {
        float w = 1.f - t * t;
        return vec3{HX * t, CY - SAG * w, BOW * w};
    };
    auto tubeTan = [&](float t) {
        return norm(vec3{HX, 2.f * SAG * t, -2.f * BOW * t});
    };

    // Flansche an beiden Enden
    m.st = S(0x45444A, M_METAL, 0.62f, 0.0f, 0.85f);
    for (int k = 0; k < 2; ++k) {
        float sd = k ? 1.f : -1.f;
        m.cyl(vec3{sd * 0.650f, CY, 0.f}, vec3{sd * 0.632f, CY, 0.f}, 0.084f, 0.0815f, 16, true);
    }

    // Rost am Flanschrand
    m.st = S(0x7E3F1A, M_METAL, 0.92f, 0.0f, 0.15f);
    for (int k = 0; k < 2; ++k) {
        float sd = k ? 1.f : -1.f;
        m.cyl(vec3{sd * 0.647f, CY, 0.f}, vec3{sd * 0.643f, CY, 0.f}, 0.0800f, 0.0848f, 12, false);
        m.cyl(vec3{sd * 0.643f, CY, 0.f}, vec3{sd * 0.639f, CY, 0.f}, 0.0848f, 0.0800f, 12, false);
    }

    // Flanschseitige Gabelnocken-Huelse
    m.st = S(0x49484E, M_METAL, 0.68f, 0.0f, 0.78f);
    for (int k = 0; k < 2; ++k) {
        float sd = k ? 1.f : -1.f;
        m.cyl(vec3{sd * 0.634f, CY, 0.f}, vec3{sd * 0.592f, CY, 0.f}, 0.043f, 0.036f, 12, true);
    }

    // Rohrseitige Gabelnocken-Huelse
    m.st = S(0x4C4B51, M_METAL, 0.66f, 0.0f, 0.75f);
    for (int k = 0; k < 2; ++k) {
        float sd = k ? 1.f : -1.f;
        m.cyl(vec3{sd * 0.470f, CY, 0.f}, vec3{sd * 0.425f, CY, 0.f}, 0.049f, 0.049f, 12, true);
    }

    // Gabelarme der beiden Kreuzgelenke
    m.st = S(0x48474D, M_METAL, 0.70f, 0.0f, 0.76f);
    for (int k = 0; k < 2; ++k) {
        float sd = k ? 1.f : -1.f;
        for (int j = 0; j < 2; ++j) {
            float q = j ? 1.f : -1.f;
            m.roundBox(vec3{sd * 0.5525f, CY + q * 0.0365f, 0.f}, vec3{0.0435f, 0.0075f, 0.019f}, 0.003f);
            m.roundBox(vec3{sd * 0.5075f, CY, q * 0.0365f}, vec3{0.0415f, 0.019f, 0.0075f}, 0.003f);
        }
    }

    // Verbogenes Rohr
    m.st = S(0x535259, M_METAL, 0.58f, 0.0f, 0.82f);
    std::vector<vec3> tp;
    for (int i = 0; i < 9; ++i) {
        float t = -1.f + 0.25f * float(i);
        tp.push_back(tubePt(t));
    }
    m.tube(tp, TUBE_R, 12);

    // Laengs laufende Schweissnaht
    m.st = S(0x5D4B3E, M_METAL, 0.85f, 0.0f, 0.45f);
    std::vector<vec3> ws;
    for (int i = 0; i < 6; ++i) {
        float t = -0.92f + 1.84f * float(i) / 5.f;
        vec3 tg = tubeTan(t);
        vec3 up = norm(cross(vec3{0.f, 0.f, 1.f}, tg));
        vec3 side = norm(cross(tg, up));
        vec3 dir = norm(up * 0.8f + side * 0.6f);
        ws.push_back(tubePt(t) + dir * 0.0465f);
    }
    m.tube(ws, 0.0034f, 6);

    // Ringfoermige Schweissnaehte an den Huelse-Rohr-Uebergaengen und in der Mitte
    m.st = S(0x59463A, M_METAL, 0.84f, 0.0f, 0.42f);
    for (int k = 0; k < 2; ++k) {
        float sd = k ? 1.f : -1.f;
        m.cyl(vec3{sd * 0.436f, CY, 0.f}, vec3{sd * 0.428f, CY, 0.f}, 0.0445f, 0.0525f, 12, false);
        m.cyl(vec3{sd * 0.428f, CY, 0.f}, vec3{sd * 0.420f, CY, 0.f}, 0.0525f, 0.0445f, 12, false);
    }
    m.cyl(vec3{-0.008f, CY - SAG, BOW}, vec3{0.f, CY - SAG, BOW}, 0.0445f, 0.0515f, 12, false);
    m.cyl(vec3{0.f, CY - SAG, BOW}, vec3{0.008f, CY - SAG, BOW}, 0.0515f, 0.0445f, 12, false);

    // Rostbaender auf dem Rohr
    float bandT[4] = {-0.84f, -0.44f, 0.14f, 0.63f};
    for (int i = 0; i < 4; ++i) {
        float w = rng.r(0.018f, 0.030f);
        float dt = w / (2.f * HX);
        float tc = bandT[i];
        vec3 pA = tubePt(tc - dt), pM = tubePt(tc), pB = tubePt(tc + dt);
        if (i == 1) m.st = S(0x975427, M_METAL, 0.90f, 0.0f, 0.12f);
        else if (i == 3) m.st = S(0x78401A, M_METAL, 0.94f, 0.0f, 0.10f);
        else m.st = S(0x86441C, M_METAL, 0.93f, 0.0f, 0.14f);
        m.cyl(pA, pM, 0.0445f, 0.050f, 12, false);
        m.cyl(pM, pB, 0.050f, 0.0445f, 12, false);
    }

    // Kreuze der beiden Kardangelenke
    m.st = S(0x74747C, M_METAL, 0.50f, 0.0f, 0.92f);
    for (int k = 0; k < 2; ++k) {
        float sd = k ? 1.f : -1.f;
        float xc = sd * 0.529f;
        m.cyl(vec3{xc, CY - 0.048f, 0.f}, vec3{xc, CY + 0.048f, 0.f}, 0.0115f, 0.0115f, 8, false);
        m.cyl(vec3{xc, CY, -0.048f}, vec3{xc, CY, 0.048f}, 0.0115f, 0.0115f, 8, false);
        m.box(vec3{xc, CY, 0.f}, vec3{0.018f, 0.015f, 0.015f});
    }

    // Lagerdeckel
    m.st = S(0x37363D, M_METAL, 0.56f, 0.0f, 0.80f);
    for (int k = 0; k < 2; ++k) {
        float sd = k ? 1.f : -1.f;
        float xc = sd * 0.529f;
        for (int j = 0; j < 2; ++j) {
            float q = j ? 1.f : -1.f;
            m.cyl(vec3{xc, CY + q * 0.043f, 0.f}, vec3{xc, CY + q * 0.056f, 0.f}, 0.0155f, 0.0145f, 10, true);
            m.cyl(vec3{xc, CY, q * 0.043f}, vec3{xc, CY, q * 0.056f}, 0.0155f, 0.0145f, 10, true);
        }
    }

    // Fett an den Zapfendurchtritten
    m.st = S(0x221A13, M_PLAIN, 0.45f, 0.0f, 0.0f);
    for (int k = 0; k < 2; ++k) {
        float sd = k ? 1.f : -1.f;
        float xc = sd * 0.529f;
        for (int j = 0; j < 2; ++j) {
            float q = j ? 1.f : -1.f;
            m.cyl(vec3{xc, CY + q * 0.026f, 0.f}, vec3{xc, CY + q * 0.0305f, 0.f}, 0.0110f, 0.0158f, 8, false);
            m.cyl(vec3{xc, CY, q * 0.026f}, vec3{xc, CY, q * 0.0305f}, 0.0110f, 0.0158f, 8, false);
        }
    }

    // Flanschschrauben (teils verrostet)
    for (int k = 0; k < 2; ++k) {
        float sd = k ? 1.f : -1.f;
        float xf = sd * 0.632f;
        float inw = (sd < 0.f) ? 1.f : -1.f;
        float base = 0.7854f + (k ? 0.38f : 0.f);
        for (int b = 0; b < 4; ++b) {
            float ang = base + float(b) * 1.5708f + rng.r(-0.05f, 0.05f);
            if (rng.chance(0.35f)) m.st = S(0x89471F, M_METAL, 0.90f, 0.0f, 0.20f);
            else m.st = S(0x6C6C74, M_METAL, 0.54f, 0.0f, 0.86f);
            m.X = X0 * mTrans(vec3{xf, CY, 0.f}) * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, ang));
            m.cyl(vec3{0.f, 0.062f, 0.f}, vec3{inw * 0.0025f, 0.062f, 0.f}, 0.0145f, 0.0145f, 8, true);
            m.cyl(vec3{inw * 0.0015f, 0.062f, 0.f}, vec3{inw * 0.0145f, 0.062f, 0.f}, 0.011f, 0.011f, 6, true);
        }
    }
    m.X = X0;

    // Auswuchtgewichte
    m.st = S(0x59422E, M_METAL, 0.82f, 0.0f, 0.45f);
    float wt[2] = {-0.55f, 0.36f};
    for (int i = 0; i < 2; ++i) {
        float t = wt[i] + rng.r(-0.02f, 0.02f);
        vec3 p = tubePt(t);
        vec3 up = norm(cross(vec3{0.f, 0.f, 1.f}, tubeTan(t)));
        m.box(p + up * 0.0465f, vec3{0.022f, 0.0035f, 0.010f});
    }

    // Schmiernippel mit Fettkappe
    m.st = S(0x6E6E76, M_METAL, 0.50f, 0.0f, 0.90f);
    for (int k = 0; k < 2; ++k) {
        float sd = k ? 1.f : -1.f;
        m.cyl(vec3{sd * 0.448f, CY + 0.046f, 0.f}, vec3{sd * 0.448f, CY + 0.060f, 0.f}, 0.0045f, 0.0035f, 6, true);
    }
    m.st = S(0x241B14, M_PLAIN, 0.45f, 0.0f, 0.0f);
    for (int k = 0; k < 2; ++k) {
        float sd = k ? 1.f : -1.f;
        m.ball(vec3{sd * 0.448f, CY + 0.061f, 0.f}, vec3{0.006f, 0.005f, 0.006f}, 6, 4);
    }

    m.X = X0;
}

static void dsInlineFour(MB &m) {
  if (NightMesh::append<grid_placed_dsInlineFour>(m, 123u)) return;
    const mat4 X0 = m.X;

    m.st = S(0x2A2C2F, M_METAL, 0.58f, 0.0f, 0.65f);
    m.roundBox(vec3{0.0f, 0.055f, 0.0f}, vec3{0.095f, 0.055f, 0.21f}, 0.018f);
    m.box(vec3{0.0f, 0.108f, 0.0f}, vec3{0.105f, 0.008f, 0.225f});
    m.st = S(0x3B3E41, M_METAL, 0.6f, 0.0f, 0.6f);
    m.cyl(vec3{-0.094f, 0.05f, 0.10f}, vec3{-0.108f, 0.05f, 0.10f}, 0.013f, 0.013f, 6);

    m.st = S(0x4A4E52, M_METAL, 0.62f, 0.0f, 0.5f);
    m.roundBox(vec3{0.0f, 0.2425f, 0.0f}, vec3{0.10f, 0.1325f, 0.215f}, 0.012f);
    m.st = S(0x45494D, M_METAL, 0.64f, 0.0f, 0.5f);
    m.box(vec3{-0.104f, 0.16f, 0.0f}, vec3{0.006f, 0.008f, 0.19f});
    m.box(vec3{-0.104f, 0.325f, 0.0f}, vec3{0.006f, 0.008f, 0.19f});
    m.box(vec3{0.104f, 0.16f, 0.0f}, vec3{0.006f, 0.008f, 0.19f});
    m.st = S(0x35383B, M_METAL, 0.55f, 0.0f, 0.7f);
    for (int i = 0; i < 3; ++i) {
        float z = -0.14f + 0.14f * i;
        m.cyl(vec3{-0.098f, 0.25f, z}, vec3{-0.107f, 0.25f, z}, 0.021f, 0.021f, 12);
    }

    m.st = S(0x6A5D4E, M_METAL, 0.6f, 0.0f, 0.5f);
    m.box(vec3{0.0f, 0.375f, 0.0f}, vec3{0.108f, 0.003f, 0.223f});
    m.st = S(0x9BA1A7, M_METAL, 0.5f, 0.0f, 0.75f);
    m.roundBox(vec3{0.0f, 0.4075f, 0.0f}, vec3{0.105f, 0.0325f, 0.22f}, 0.01f);

    m.st = S(0x24282C, M_PLAIN, 0.58f, 0.0f, 0.0f);
    m.roundBox(vec3{0.0f, 0.475f, 0.0f}, vec3{0.092f, 0.035f, 0.205f}, 0.012f);
    m.st = S(0x2A2E33, M_PLAIN, 0.56f, 0.0f, 0.0f);
    for (int i = -1; i <= 1; ++i) m.box(vec3{0.0f, 0.513f, 0.08f * i}, vec3{0.048f, 0.006f, 0.010f});
    m.st = S(0x7D8288, M_METAL, 0.5f, 0.0f, 0.8f);
    for (int i = 0; i < 3; ++i) for (int sx = -1; sx <= 1; sx += 2) {
        float z = -0.16f + 0.16f * i;
        m.cyl(vec3{0.07f * sx, 0.505f, z}, vec3{0.07f * sx, 0.52f, z}, 0.007f, 0.007f, 6);
    }

    m.st = S(0x1B1D1F, M_PLAIN, 0.55f, 0.0f, 0.0f);
    m.cyl(vec3{0.0f, 0.505f, 0.135f}, vec3{0.0f, 0.528f, 0.135f}, 0.026f, 0.026f, 12);
    m.st = S(0x2E3236, M_PLAIN, 0.5f, 0.0f, 0.0f);
    m.cyl(vec3{0.0f, 0.527f, 0.135f}, vec3{0.0f, 0.538f, 0.135f}, 0.031f, 0.031f, 14);
    m.box(vec3{0.0f, 0.543f, 0.135f}, vec3{0.026f, 0.006f, 0.007f});

    m.st = S(0x6E7378, M_METAL, 0.5f, 0.0f, 0.7f);
    m.cyl(vec3{-0.035f, 0.505f, -0.145f}, vec3{-0.035f, 0.528f, -0.145f}, 0.011f, 0.011f, 8);

    m.st = S(0x8E949A, M_METAL, 0.52f, 0.0f, 0.7f);
    m.box(vec3{0.108f, 0.405f, 0.0f}, vec3{0.006f, 0.032f, 0.19f});
    m.st = S(0x9BA1A7, M_METAL, 0.5f, 0.0f, 0.75f);
    m.cyl(vec3{0.168f, 0.39f, -0.195f}, vec3{0.168f, 0.39f, 0.195f}, 0.032f, 0.032f, 16);
    for (int i = 0; i < 4; ++i) {
        float z = -0.165f + 0.11f * i;
        std::vector<vec3> p = {vec3{0.11f, 0.405f, z}, vec3{0.14f, 0.415f, z}, vec3{0.175f, 0.398f, z}};
        m.tube(p, 0.016f, 8);
    }

    m.st = S(0x26292C, M_RUBBER, 0.7f, 0.0f, 0.0f);
    for (int i = -1; i <= 1; i += 2)
        m.cyl(vec3{0.17f, 0.42f, 0.09f * i}, vec3{0.17f, 0.445f, 0.09f * i}, 0.008f, 0.008f, 8);

    m.st = S(0x8A9096, M_METAL, 0.5f, 0.0f, 0.7f);
    m.cyl(vec3{0.168f, 0.39f, 0.19f}, vec3{0.168f, 0.39f, 0.222f}, 0.038f, 0.038f, 16);
    m.st = S(0x2D3135, M_PLAIN, 0.55f, 0.0f, 0.0f);
    m.box(vec3{0.208f, 0.39f, 0.207f}, vec3{0.008f, 0.012f, 0.012f});

    m.st = S(0x212428, M_PLAIN, 0.6f, 0.0f, 0.0f);
    m.box(vec3{0.155f, 0.487f, 0.0f}, vec3{0.055f, 0.045f, 0.115f});
    m.st = S(0x2B2F34, M_PLAIN, 0.58f, 0.0f, 0.0f);
    m.box(vec3{0.155f, 0.537f, 0.0f}, vec3{0.052f, 0.008f, 0.108f});
    m.st = S(0x787D82, M_METAL, 0.5f, 0.0f, 0.8f);
    for (int sx = -1; sx <= 1; sx += 2) for (int sz = -1; sz <= 1; sz += 2)
        m.box(vec3{0.155f + 0.055f * sx, 0.532f, 0.065f * sz}, vec3{0.006f, 0.012f, 0.012f});
    m.st = S(0x202326, M_PLAIN, 0.6f, 0.0f, 0.0f);
    m.cyl(vec3{0.17f, 0.50f, 0.108f}, vec3{0.17f, 0.50f, 0.142f}, 0.026f, 0.026f, 10);

    m.st = S(0x17181A, M_RUBBER, 0.72f, 0.0f, 0.0f);
    std::vector<vec3> hose = {vec3{0.17f, 0.50f, 0.132f}, vec3{0.17f, 0.50f, 0.188f},
                              vec3{0.17f, 0.468f, 0.225f}, vec3{0.168f, 0.435f, 0.212f},
                              vec3{0.168f, 0.405f, 0.207f}};
    m.tube(hose, 0.024f, 10);
    m.st = S(0x8C9197, M_METAL, 0.5f, 0.0f, 0.8f);
    m.cyl(vec3{0.17f, 0.50f, 0.134f}, vec3{0.17f, 0.50f, 0.143f}, 0.029f, 0.029f, 10);
    m.cyl(vec3{0.168f, 0.43f, 0.212f}, vec3{0.168f, 0.441f, 0.215f}, 0.028f, 0.028f, 10);

    m.st = S(0x2A2D30, M_METAL, 0.55f, 0.0f, 0.6f);
    m.box(vec3{0.104f, 0.325f, -0.02f}, vec3{0.010f, 0.015f, 0.015f});
    m.st = S(0x6E2B25, M_RUBBER, 0.7f, 0.0f, 0.0f);
    std::vector<vec3> cab1 = {vec3{0.16f, 0.34f, 0.12f}, vec3{0.148f, 0.352f, 0.07f},
                              vec3{0.126f, 0.335f, 0.015f}, vec3{0.106f, 0.328f, -0.018f}};
    m.tube(cab1, 0.006f, 8);
    m.st = S(0x1C1E20, M_RUBBER, 0.72f, 0.0f, 0.0f);
    std::vector<vec3> cab2 = {vec3{0.106f, 0.33f, -0.015f}, vec3{0.12f, 0.365f, 0.03f},
                              vec3{0.165f, 0.38f, 0.075f}, vec3{0.206f, 0.372f, 0.14f},
                              vec3{0.211f, 0.378f, 0.193f}, vec3{0.208f, 0.39f, 0.207f}};
    m.tube(cab2, 0.005f, 8);

    m.st = S(0x7A7F84, M_METAL, 0.5f, 0.0f, 0.75f);
    m.box(vec3{0.126f, 0.30f, 0.16f}, vec3{0.028f, 0.032f, 0.038f});
    m.st = S(0x8F959B, M_METAL, 0.5f, 0.0f, 0.75f);
    m.cyl(vec3{0.16f, 0.30f, 0.10f}, vec3{0.16f, 0.30f, 0.248f}, 0.055f, 0.055f, 16);
    m.st = S(0x55595D, M_METAL, 0.48f, 0.0f, 0.85f);
    m.cyl(vec3{0.16f, 0.30f, 0.248f}, vec3{0.16f, 0.30f, 0.288f}, 0.036f, 0.036f, 16);
    m.st = S(0x777C81, M_METAL, 0.5f, 0.0f, 0.8f);
    m.cyl(vec3{0.16f, 0.30f, 0.288f}, vec3{0.16f, 0.30f, 0.298f}, 0.012f, 0.012f, 6);

    m.st = S(0x505458, M_METAL, 0.5f, 0.0f, 0.8f);
    m.cyl(vec3{0.0f, 0.17f, 0.205f}, vec3{0.0f, 0.17f, 0.232f}, 0.024f, 0.024f, 10);
    m.st = S(0x5C6064, M_METAL, 0.5f, 0.0f, 0.8f);
    m.cyl(vec3{0.0f, 0.17f, 0.225f}, vec3{0.0f, 0.17f, 0.276f}, 0.055f, 0.055f, 16);
    m.cyl(vec3{0.0f, 0.17f, 0.225f}, vec3{0.0f, 0.17f, 0.231f}, 0.060f, 0.060f, 16);
    m.cyl(vec3{0.0f, 0.17f, 0.270f}, vec3{0.0f, 0.17f, 0.276f}, 0.060f, 0.060f, 16);
    m.st = S(0x7E8388, M_METAL, 0.5f, 0.0f, 0.8f);
    m.cyl(vec3{0.0f, 0.17f, 0.275f}, vec3{0.0f, 0.17f, 0.283f}, 0.014f, 0.014f, 6);

    const float cax = 0.0f, cay = 0.17f, cbx = 0.16f, cby = 0.30f;
    const float r1 = 0.055f, r2 = 0.036f;
    const float bdx = cbx - cax, bdy = cby - cay;
    const float bd = std::sqrt(bdx * bdx + bdy * bdy);
    const float th = std::atan2(bdy, bdx);
    const float de = std::acos((r1 - r2) / bd);
    const float hiA = th + de, loA = th - de;
    auto loopPts = [&](float off) {
        float R1 = r1 + off, R2 = r2 + off;
        std::vector<vec2> p;
        auto add = [&](float cx, float cy, float rr, float ang) {
            p.push_back(vec2{cx + rr * std::cos(ang), cy + rr * std::sin(ang)});
        };
        add(cax, cay, R1, hiA);
        add(cbx, cby, R2, hiA);
        for (int k = 1; k <= 2; ++k) add(cbx, cby, R2, hiA + (loA - hiA) * (k / 3.0f));
        add(cbx, cby, R2, loA);
        add(cax, cay, R1, loA);
        float sweep = 2.0f * PI - 2.0f * de;
        for (int k = 1; k <= 3; ++k) add(cax, cay, R1, loA - sweep * (k / 4.0f));
        return p;
    };
    std::vector<vec2> po = loopPts(0.005f), pi = loopPts(0.0f);
    const float zb0 = 0.250f, zb1 = 0.268f;
    int bn = (int)po.size();
    m.st = S(0x18191B, M_RUBBER, 0.72f, 0.0f, 0.0f);
    for (int i = 0; i < bn; ++i) {
        int j = (i + 1) % bn;
        vec3 oi0{po[i].x, po[i].y, zb0}, oi1{po[i].x, po[i].y, zb1};
        vec3 oj0{po[j].x, po[j].y, zb0}, oj1{po[j].x, po[j].y, zb1};
        vec3 ii0{pi[i].x, pi[i].y, zb0}, ii1{pi[i].x, pi[i].y, zb1};
        vec3 ij0{pi[j].x, pi[j].y, zb0}, ij1{pi[j].x, pi[j].y, zb1};
        m.quad(oi0, oi1, oj1, oj0);
        m.quad(ij0, ij1, ii1, ii0);
        m.quad(oi0, oj0, ij0, ii0);
        m.quad(ii1, ij1, oj1, oi1);
    }

    m.st = S(0x202327, M_PLAIN, 0.62f, 0.0f, 0.0f);
    m.roundBox(vec3{0.0f, 0.265f, -0.247f}, vec3{0.10f, 0.155f, 0.038f}, 0.012f);
    m.st = S(0x272B30, M_PLAIN, 0.6f, 0.0f, 0.0f);
    m.cyl(vec3{0.0f, 0.39f, -0.282f}, vec3{0.0f, 0.39f, -0.302f}, 0.050f, 0.050f, 16);
    for (int sx = -1; sx <= 1; sx += 2)
        m.box(vec3{0.045f * sx, 0.23f, -0.287f}, vec3{0.010f, 0.070f, 0.006f});
    m.st = S(0x7A7F84, M_METAL, 0.5f, 0.0f, 0.8f);
    for (int sx = -1; sx <= 1; sx += 2) for (int sy = 0; sy < 2; ++sy) {
        float y = 0.16f + 0.205f * sy;
        m.cyl(vec3{0.075f * sx, y, -0.282f}, vec3{0.075f * sx, y, -0.290f}, 0.007f, 0.007f, 6);
    }

    m.st = S(0x7C8186, M_METAL, 0.5f, 0.0f, 0.8f);
    std::vector<vec3> dip = {vec3{-0.097f, 0.14f, 0.175f}, vec3{-0.122f, 0.23f, 0.185f},
                             vec3{-0.134f, 0.35f, 0.19f}, vec3{-0.132f, 0.46f, 0.185f},
                             vec3{-0.125f, 0.518f, 0.18f}};
    m.tube(dip, 0.006f, 8);
    m.st = S(0x4A4E52, M_METAL, 0.55f, 0.0f, 0.6f);
    m.box(vec3{-0.122f, 0.40f, 0.188f}, vec3{0.018f, 0.008f, 0.011f});
    m.st = S(0xB08A2E, M_PLAIN, 0.6f, 0.0f, 0.0f);
    std::vector<vec3> ring;
    for (int i = 0; i <= 8; ++i) {
        float a = TAU * i / 8.0f;
        ring.push_back(vec3{-0.125f + 0.013f * std::cos(a), 0.528f + 0.013f * std::sin(a), 0.18f});
    }
    m.tube(ring, 0.0045f, 6);

    m.st = S(0x181A1C, M_RUBBER, 0.72f, 0.0f, 0.0f);
    std::vector<vec3> pcv = {vec3{-0.035f, 0.524f, -0.145f}, vec3{-0.045f, 0.532f, -0.195f},
                             vec3{-0.03f, 0.52f, -0.225f}, vec3{0.04f, 0.47f, -0.235f},
                             vec3{0.12f, 0.43f, -0.215f}, vec3{0.155f, 0.405f, -0.19f}};
    m.tube(pcv, 0.008f, 8);

    m.X = X0;
}

static void dsRadiatorSmashed(MB &m){
  if (NightMesh::append<grid_placed_dsRadiatorSmashed>(m, 123u)) return;
    const mat4 X0 = m.X;
    auto fx = [](float z){
        float t = clampf(fabsf(z) / 0.375f, 0.0f, 1.0f);
        const float k = 0.07f;
        float u = (t < k) ? (t * t) / (2.0f * k) : (t - 0.5f * k);
        u /= (1.0f - 0.5f * k);
        return -0.12f * (1.0f - u);
    };
    const float zb[13] = {-0.342f,-0.26f,-0.18f,-0.12f,-0.07f,-0.035f,0.0f,0.035f,0.07f,0.12f,0.18f,0.26f,0.342f};
    auto bentBox = [&](float yc, float xoff, float hy, float hx, float z0, float z1, float jit){
        float x0 = fx(z0) + xoff, x1 = fx(z1) + xoff;
        float dx = x1 - x0, dz = z1 - z0;
        float len = sqrtf(dx * dx + dz * dz);
        float ang = atan2f(dx, dz);
        vec3 c{(x0 + x1) * 0.5f, yc + jit, (z0 + z1) * 0.5f};
        m.X = X0 * mTrans(c) * mQuat(qaxis(vec3{0, 1, 0}, ang));
        m.box(vec3{0, 0, 0}, vec3{hx, hy, len * 0.5f + 0.0015f});
        m.X = X0;
    };
    auto dblQuad = [&](vec3 a, vec3 b, vec3 c, vec3 d){
        m.quad(a, b, c, d);
        m.quad(d, c, b, a);
    };
    Rng r(731);

    // Rippennetz: waagerechte flache Rohre, weich zur V-Falte gebogen
    m.st = S(0x8C9195, M_METAL, 0.55f, 0.0f, 0.7f);
    for(int i = 0; i < 14; ++i){
        float y = 0.040f + 0.02846f * (float)i + r.r(-0.0008f, 0.0008f);
        for(int s = 0; s < 12; ++s){
            bentBox(y, 0.0f, 0.0045f, 0.0095f, zb[s], zb[s + 1], r.r(-0.0005f, 0.0005f));
        }
    }

    // feine senkrechte Lamellen
    m.st = S(0x53575B, M_METAL, 0.62f, 0.0f, 0.45f);
    for(int i = 0; i < 17; ++i){
        float z = -0.32f + 0.04f * (float)i;
        float x = fx(z) + r.r(-0.0008f, 0.0008f);
        m.X = X0 * mTrans(vec3{x, 0.223f + r.r(-0.001f, 0.001f), z});
        m.box(vec3{0, 0, 0}, vec3{0.0080f, 0.205f, 0.0012f});
        m.X = X0;
    }

    // oberer und unterer Rahmen, mitgebogen
    m.st = S(0x2B2F33, M_METAL, 0.6f, 0.0f, 0.35f);
    for(int s = 0; s < 12; ++s){
        bentBox(0.428f, 0.0f, 0.0075f, 0.018f, zb[s], zb[s + 1], 0.0f);
        bentBox(0.016f, 0.0f, 0.0075f, 0.018f, zb[s], zb[s + 1], 0.0f);
    }

    // linke Kunststoff-Wasserkaesten (heil)
    m.st = S(0x24272A, M_PLAIN, 0.68f);
    m.X = X0 * mTrans(vec3{0.0f, 0.216f, -0.357f});
    m.roundBox(vec3{0, 0, 0}, vec3{0.028f, 0.216f, 0.018f}, 0.007f);
    m.X = X0;
    // Versteifungsrippen vorn
    m.st = S(0x24272A, M_PLAIN, 0.64f);
    const float ribY[4] = {0.09f, 0.16f, 0.28f, 0.38f};
    for(int i = 0; i < 4; ++i){
        m.X = X0 * mTrans(vec3{0.028f, ribY[i], -0.357f});
        m.box(vec3{0, 0, 0}, vec3{0.002f, 0.006f, 0.012f});
        m.X = X0;
    }
    // Einfuellstutzen und Deckel
    m.st = S(0xA2A7AC, M_METAL, 0.5f, 0.0f, 0.75f);
    m.cyl(vec3{0.0f, 0.426f, -0.357f}, vec3{0.0f, 0.439f, -0.357f}, 0.020f, 0.020f, 14, true);
    m.cyl(vec3{0.0f, 0.435f, -0.357f}, vec3{0.0f, 0.446f, -0.357f}, 0.025f, 0.025f, 16, true);
    m.X = X0 * mTrans(vec3{0.0f, 0.446f, -0.357f});
    m.box(vec3{0, 0, 0}, vec3{0.014f, 0.002f, 0.005f});
    m.X = X0;

    // rechte Wasserkaesten: gerissen, in zwei Teilen mit dunklem Spalt
    m.st = S(0x24272A, M_PLAIN, 0.68f);
    m.X = X0 * mTrans(vec3{-0.001f, 0.0925f, 0.357f});
    m.roundBox(vec3{0, 0, 0}, vec3{0.028f, 0.0925f, 0.018f}, 0.006f);
    m.X = X0;
    m.X = X0 * mTrans(vec3{-0.004f, 0.316f, 0.357f});
    m.roundBox(vec3{0, 0, 0}, vec3{0.028f, 0.116f, 0.018f}, 0.006f);
    m.X = X0;
    m.st = S(0x0A0B0C, M_RUBBER, 0.9f);
    m.X = X0 * mTrans(vec3{-0.002f, 0.192f, 0.357f});
    m.box(vec3{0, 0, 0}, vec3{0.022f, 0.012f, 0.016f});
    m.X = X0;
    // Rippen am gerissenen Kasten
    m.st = S(0x24272A, M_PLAIN, 0.64f);
    const float ribYr[4] = {0.09f, 0.16f, 0.29f, 0.39f};
    for(int i = 0; i < 4; ++i){
        float rx = (i < 2) ? 0.028f : 0.025f;
        float ry = (i < 2) ? ribYr[i] : (ribYr[i] - 0.003f);
        m.X = X0 * mTrans(vec3{rx, ry, 0.357f});
        m.box(vec3{0, 0, 0}, vec3{0.002f, 0.006f, 0.012f});
        m.X = X0;
    }
    // dunkler Rissverlauf auf der Frontflaeche + abstehende Splitter
    m.st = S(0x0B0C0D, M_RUBBER, 0.9f);
    const float cr[5][2] = {{0.135f, 0.350f},{0.17f, 0.356f},{0.20f, 0.349f},{0.23f, 0.358f},{0.265f, 0.353f}};
    for(int i = 0; i < 4; ++i){
        float x = (i < 2) ? 0.0282f : 0.0242f;
        float y0 = cr[i][0], z0 = cr[i][1], y1 = cr[i + 1][0], z1 = cr[i + 1][1];
        m.quad(vec3{x, y0, z0 - 0.003f}, vec3{x, y1, z1 - 0.003f}, vec3{x, y1, z1 + 0.003f}, vec3{x, y0, z0 + 0.003f});
    }
    m.st = S(0x2A2D31, M_PLAIN, 0.7f);
    dblQuad(vec3{0.028f, 0.238f, 0.349f}, vec3{0.027f, 0.302f, 0.352f}, vec3{0.031f, 0.296f, 0.360f}, vec3{0.028f, 0.246f, 0.357f});
    dblQuad(vec3{0.026f, 0.20f, 0.344f}, vec3{0.026f, 0.176f, 0.348f}, vec3{0.030f, 0.181f, 0.356f}, vec3{0.029f, 0.201f, 0.352f});
    dblQuad(vec3{0.024f, 0.193f, 0.366f}, vec3{0.024f, 0.206f, 0.369f}, vec3{0.031f, 0.203f, 0.373f}, vec3{0.031f, 0.190f, 0.371f});

    // oberer Kuehlerschlauch: Metallstutzen, gerissener Gummischlauch, Schellen
    m.st = S(0x9DA2A7, M_METAL, 0.48f, 0.0f, 0.8f);
    m.cyl(vec3{-0.020f, 0.385f, -0.350f}, vec3{-0.070f, 0.385f, -0.350f}, 0.019f, 0.019f, 12, true);
    std::vector<vec3> hose;
    hose.push_back(vec3{-0.062f, 0.385f, -0.350f});
    hose.push_back(vec3{-0.086f, 0.393f, -0.349f});
    hose.push_back(vec3{-0.112f, 0.398f, -0.342f});
    hose.push_back(vec3{-0.139f, 0.397f, -0.328f});
    hose.push_back(vec3{-0.160f, 0.391f, -0.312f});
    hose.push_back(vec3{-0.176f, 0.382f, -0.296f});
    m.st = S(0x121315, M_RUBBER, 0.88f);
    m.tube(hose, 0.021f, 10);
    // ausgefranstes Schlauchende
    vec3 pe = hose[5], pd = hose[4];
    vec3 tt = norm(pe - pd);
    vec3 s1 = norm(cross(tt, vec3{0, 1, 0}));
    vec3 s2 = cross(tt, s1);
    for(int i = 0; i < 6; ++i){
        float a0 = TAU * (float)i / 6.0f, a1 = TAU * (float)(i + 1) / 6.0f;
        vec3 d0 = s1 * cosf(a0) + s2 * sinf(a0);
        vec3 d1 = s1 * cosf(a1) + s2 * sinf(a1);
        float l0 = r.r(0.005f, 0.014f), l1 = r.r(0.005f, 0.014f);
        dblQuad(pe + d0 * 0.021f, pe + d1 * 0.021f, pe + d1 * 0.026f + tt * l1, pe + d0 * 0.026f + tt * l0);
    }
    // Schelle am Stutzen
    m.st = S(0xA8ADB2, M_METAL, 0.5f, 0.0f, 0.8f);
    m.cyl(vec3{-0.058f, 0.386f, -0.350f}, vec3{-0.042f, 0.386f, -0.350f}, 0.0245f, 0.0245f, 14, false);
    m.X = X0 * mTrans(vec3{-0.050f, 0.411f, -0.350f});
    m.box(vec3{0, 0, 0}, vec3{0.007f, 0.004f, 0.007f});
    m.X = X0;
    // Schelle kurz vor dem Riss
    vec3 ct = norm(hose[5] - hose[3]);
    vec3 c0 = vec3{-0.170f, 0.3855f, -0.3025f};
    m.cyl(c0 - ct * 0.009f, c0 + ct * 0.009f, 0.0245f, 0.0245f, 14, false);
    m.X = X0 * mTrans(vec3{-0.170f, 0.410f, -0.3025f});
    m.box(vec3{0, 0, 0}, vec3{0.006f, 0.004f, 0.008f});
    m.X = X0;

    // unterer Kuehlerschlauch-Stutzen (kurzes Stueck)
    m.st = S(0x9DA2A7, M_METAL, 0.48f, 0.0f, 0.8f);
    m.cyl(vec3{-0.020f, 0.075f, -0.350f}, vec3{-0.058f, 0.075f, -0.350f}, 0.016f, 0.016f, 10, true);
    std::vector<vec3> lh;
    lh.push_back(vec3{-0.052f, 0.075f, -0.350f});
    lh.push_back(vec3{-0.078f, 0.066f, -0.350f});
    lh.push_back(vec3{-0.100f, 0.052f, -0.348f});
    lh.push_back(vec3{-0.114f, 0.040f, -0.346f});
    m.st = S(0x121315, M_RUBBER, 0.88f);
    m.tube(lh, 0.017f, 8);
    m.st = S(0xA8ADB2, M_METAL, 0.5f, 0.0f, 0.8f);
    m.cyl(vec3{-0.062f, 0.072f, -0.350f}, vec3{-0.048f, 0.072f, -0.350f}, 0.0205f, 0.0205f, 12, false);

    // Luefterzarge dahinter
    m.st = S(0x1B1D20, M_PLAIN, 0.72f);
    m.cyl(vec3{-0.158f, 0.22f, 0.0f}, vec3{-0.198f, 0.22f, 0.0f}, 0.192f, 0.180f, 24, false);
    std::vector<vec3> lip;
    for(int i = 0; i < 24; ++i){
        float a = TAU * (float)i / 24.0f;
        lip.push_back(vec3{-0.158f, 0.22f + 0.194f * cosf(a), 0.194f * sinf(a)});
    }
    lip.push_back(lip[0]);
    m.tube(lip, 0.013f, 8);
    // Halterungen von der Zarge zum Rippennetz
    m.st = S(0x26292D, M_METAL, 0.62f, 0.0f, 0.35f);
    for(int i = 0; i < 4; ++i){
        float sy = (i < 2) ? 0.316f : 0.124f;
        float sz = (i % 2 == 0) ? 0.166f : -0.166f;
        m.cyl(vec3{-0.175f, sy, sz}, vec3{-0.070f, sy, sz}, 0.011f, 0.011f, 10, true);
    }

    // Luefterrad: Nabe, drei ganze und zwei gebrochene Fluegel
    m.st = S(0x6E7377, M_METAL, 0.55f, 0.0f, 0.65f);
    m.cyl(vec3{-0.126f, 0.22f, 0.0f}, vec3{-0.186f, 0.22f, 0.0f}, 0.048f, 0.044f, 16, true);
    m.st = S(0x191C1F, M_PLAIN, 0.62f);
    auto bp = [&](float ang, float rad, float tang, float xc){
        vec3 u{0.0f, cosf(ang), sinf(ang)};
        vec3 v{0.0f, -sinf(ang), cosf(ang)};
        return vec3{xc + tang * 0.55f, 0.22f + u.y * rad + v.y * tang, u.z * rad + v.z * tang};
    };
    auto blade = [&](float ang, bool broken, float rEnd){
        float xr = -0.176f;
        float c0 = 0.023f;
        float r1 = broken ? rEnd : 0.168f;
        float c1 = broken ? 0.018f : 0.018f;
        float x1 = broken ? -0.178f : -0.184f;
        dblQuad(bp(ang, 0.032f, -c0, xr), bp(ang, 0.032f, c0, xr),
                bp(ang, r1, c0 * 0.9f, x1 - 0.006f), bp(ang, r1, -c0 * 0.9f, x1 - 0.006f));
        if(broken){
            dblQuad(bp(ang, r1, -c0 * 0.9f, x1 - 0.006f), bp(ang, r1, c0 * 0.9f, x1 - 0.006f),
                    bp(ang, r1 + r.r(0.010f, 0.024f), 0.004f, x1), bp(ang, r1 + r.r(0.001f, 0.008f), -0.010f, x1));
        } else {
            dblQuad(bp(ang, 0.032f, -0.030f, -0.180f), bp(ang, 0.032f, 0.030f, -0.180f),
                    bp(ang, 0.100f, c1 * 0.9f, x1 - 0.005f), bp(ang, 0.100f, -c1 * 0.9f, x1 - 0.005f));
            dblQuad(bp(ang, 0.100f, -c1 * 0.9f, x1 - 0.005f), bp(ang, 0.100f, c1 * 0.9f, x1 - 0.005f),
                    bp(ang, r1, c1, x1), bp(ang, r1, -c1, x1));
        }
    };
    blade(0.35f, false, 0.0f);
    blade(1.61f, false, 0.0f);
    blade(2.87f, false, 0.0f);
    blade(4.13f, true, 0.088f);
    blade(5.39f, true, 0.058f);

    m.X = X0;
}

static void dsCrashBeam(MB &m)
{
  if (NightMesh::append<grid_placed_dsCrashBeam>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(0x51A7);
    const float YC = 0.45f, HW = 0.675f, TH = 0.0025f;
    const float dentZ = rng.r(0.32f, 0.40f), dentA = rng.r(0.005f, 0.008f);
    const float phW = rng.r(0.f, (float)TAU), phY = rng.r(0.f, (float)TAU);

    auto cxRaw = [&](float z) -> float {
        if (z <= 0.f) { float u = z / HW; return -0.18f * (1.f - u * u); }
        const float zk = 0.28f, bk = 1.15f;
        float xk = -0.18f + bk * zk * zk;
        if (z <= zk) return -0.18f + bk * z * z;
        return xk + (z - zk) * ((0.f - xk) / (HW - zk));
    };
    auto pinch = [&](float z) -> float {
        float u = (z - 0.28f) / 0.038f;
        return std::exp(-u * u);
    };
    auto bendDx = [&](float z, float dx) -> float {
        float w = clampf((dx - 0.016f) / 0.049f, 0.f, 1.f);
        float d1 = dentA * std::exp(-((z - dentZ) * (z - dentZ)) / 0.0049f);
        return dx - 0.016f * pinch(z) * w - d1 * w + 0.0012f * std::sin(z * 11.f + phW) * w;
    };
    auto yscl = [&](float z) -> float {
        return (1.f - 0.055f * pinch(z)) * (1.f + 0.006f * std::sin(z * 7.f + phY));
    };
    auto P = [&](float z, float dx, float dy) -> vec3 {
        return vec3{cxRaw(z) + bendDx(z, dx), YC + dy * yscl(z), z};
    };

    const int NP = 21;
    const float PR[NP][2] = {
        {-0.030f, 0.055f}, {-0.019f, 0.055f}, {-0.011f, 0.0505f}, {-0.003f, 0.055f}, {0.008f, 0.055f},
        {0.022f, 0.046f}, {0.037f, 0.035f}, {0.049f, 0.025f}, {0.058f, 0.016f}, {0.064f, 0.007f},
        {0.065f, 0.000f},
        {0.064f, -0.007f}, {0.058f, -0.016f}, {0.049f, -0.025f}, {0.037f, -0.035f}, {0.022f, -0.046f},
        {0.008f, -0.055f}, {-0.003f, -0.055f}, {-0.011f, -0.0505f}, {-0.019f, -0.055f}, {-0.030f, -0.055f}
    };
    float PIN[NP][2];
    for (int j = 0; j < NP; ++j) {
        int j0 = (j == 0) ? 0 : j - 1, j1 = (j == NP - 1) ? j : j + 1;
        float tx = PR[j1][0] - PR[j0][0], ty = PR[j1][1] - PR[j0][1];
        float l = std::sqrt(tx * tx + ty * ty);
        tx /= l; ty /= l;
        PIN[j][0] = PR[j][0] + ty * TH;
        PIN[j][1] = PR[j][1] - tx * TH;
    }

    auto steel = S(0x9AA2A8, M_METAL, 0.56f, 0.f, 0.85f);
    auto steelIn = S(0x8A9299, M_METAL, 0.70f, 0.f, 0.78f);
    auto rust = S(0x6B3A21, M_PLAIN, 0.93f, 0.f, 0.04f);
    auto rust2 = S(0x7E4B28, M_STONE, 0.90f, 0.f, 0.00f);
    auto dark = S(0x101112, M_PLAIN, 0.90f, 0.f, 0.00f);
    auto weld = S(0x4A4846, M_METAL, 0.78f, 0.f, 0.55f);

    std::vector<float> zs;
    for (int i = 0; i <= 12; ++i) zs.push_back(-HW + i * (HW / 12.f));
    for (int i = 1; i <= 6; ++i) zs.push_back(0.28f * i / 6.f);
    const float zpos[9] = {0.305f, 0.345f, 0.39f, 0.435f, 0.48f, 0.525f, 0.57f, 0.615f, 0.675f};
    for (float z : zpos) zs.push_back(z);
    int NSW = (int)zs.size() - 1;

    auto crownSpot = [&](float z, float dy, vec3 &ps, vec3 &nr) {
        int i = 0;
        while (i + 2 < (int)zs.size() && zs[i + 1] < z) ++i;
        float tt = clampf((z - zs[i]) / (zs[i + 1] - zs[i]), 0.f, 1.f);
        float dxE = 0.065f - std::fabs(dy) * 0.143f;
        vec3 a = P(zs[i], dxE, dy), b = P(zs[i + 1], dxE, dy);
        ps = lerp(a, b, tt);
        vec3 tg = norm(b - a);
        nr = norm(vec3{tg.z, 0.f, -tg.x});
    };

    m.st = steel;
    for (int i = 0; i < NSW; ++i) {
        float z0 = zs[i], z1 = zs[i + 1];
        for (int j = 0; j + 1 < NP; ++j) {
            vec3 a = P(z0, PR[j][0], PR[j][1]);
            vec3 b = P(z1, PR[j][0], PR[j][1]);
            vec3 c = P(z1, PR[j + 1][0], PR[j + 1][1]);
            vec3 d = P(z0, PR[j + 1][0], PR[j + 1][1]);
            m.quad(a, b, c, d);
        }
    }
    m.st = steelIn;
    for (int i = 0; i < NSW; ++i) {
        float z0 = zs[i], z1 = zs[i + 1];
        for (int j = 0; j + 1 < NP; ++j) {
            vec3 a = P(z0, PIN[j][0], PIN[j][1]);
            vec3 b = P(z0, PIN[j + 1][0], PIN[j + 1][1]);
            vec3 c = P(z1, PIN[j + 1][0], PIN[j + 1][1]);
            vec3 d = P(z1, PIN[j][0], PIN[j][1]);
            m.quad(a, b, c, d);
        }
    }
    m.st = steel;
    for (int e = 0; e < 2; ++e) {
        float ze = e ? HW : -HW;
        for (int j = 0; j + 1 < NP; ++j) {
            vec3 o0 = P(ze, PR[j][0], PR[j][1]), o1 = P(ze, PR[j + 1][0], PR[j + 1][1]);
            vec3 i0 = P(ze, PIN[j][0], PIN[j][1]), i1 = P(ze, PIN[j + 1][0], PIN[j + 1][1]);
            if (e) m.quad(o0, i0, i1, o1);
            else   m.quad(o0, o1, i1, i0);
        }
    }

    auto slab = [&](const vec3 &ps, const vec3 &nr, const vec3 &rad, float off, auto fin, int seg, int rings) {
        float ang = std::atan2(-nr.z, nr.x);
        m.st = fin;
        m.X = X0 * mTrans(ps - nr * off) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, ang));
        m.ball(vec3{0.f, 0.f, 0.f}, rad, seg, rings);
        m.X = X0;
    };
    const float holeZ[5] = {-0.55f, -0.36f, -0.17f, 0.02f, 0.56f};
    for (float hz : holeZ) {
        vec3 ps, nr;
        crownSpot(hz, 0.f, ps, nr);
        slab(ps, nr, vec3{0.0026f, 0.0078f, 0.0105f}, 0.0014f, dark, 10, 4);
    }
    auto blob = [&](float z, float dy, const vec3 &rad, auto fin) {
        vec3 ps, nr;
        crownSpot(z, dy, ps, nr);
        slab(ps, nr, rad, 0.0013f, fin, 8, 3);
    };
    blob(0.305f, -0.003f, vec3{0.0017f, 0.0046f, 0.011f}, rust);
    blob(0.345f, 0.003f, vec3{0.0018f, 0.0050f, 0.013f}, rust);
    blob(0.39f, -0.002f, vec3{0.0015f, 0.0040f, 0.008f}, rust2);
    blob(dentZ + 0.025f, 0.002f, vec3{0.0018f, 0.0048f, 0.012f}, rust);
    blob(dentZ - 0.030f, -0.002f, vec3{0.0014f, 0.0036f, 0.007f}, rust2);
    blob(-0.60f, 0.002f, vec3{0.0017f, 0.0046f, 0.011f}, rust);

    auto flangeBlob = [&](float z, const vec3 &rad, auto fin) {
        vec3 ps = P(z, -0.0245f, -0.055f);
        vec3 pt = P(z + 0.004f, -0.0245f, -0.055f);
        vec3 tg = norm(pt - ps);
        float ang = std::atan2(-tg.z, tg.x);
        m.st = fin;
        m.X = X0 * mTrans(ps + vec3{0.f, 0.0009f, 0.f}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, ang)) * mQuat(qaxis(vec3{0.f, 0.f, 1.f}, -PI * 0.5f));
        m.ball(vec3{0.f, 0.f, 0.f}, rad, 8, 3);
        m.X = X0;
    };
    flangeBlob(-0.58f, vec3{0.0014f, 0.0070f, 0.0040f}, rust);
    flangeBlob(0.57f, vec3{0.0013f, 0.0060f, 0.0036f}, rust2);

    const float zcLong[2] = {-0.48f, 0.48f};
    for (int si = 0; si < 2; ++si) {
        float zc = zcLong[si];
        float px = cxRaw(zc) - 0.028f;
        m.st = steel;
        m.box(vec3{px, YC, zc}, vec3{0.003f, 0.0545f, 0.08f});
        m.st = weld;
        for (int b = 0; b < 2; ++b) {
            float sg = b ? -1.f : 1.f;
            vec3 p0{px - 0.0032f, YC + sg * 0.044f, zc + sg * 0.066f};
            m.cyl(p0, p0 + vec3{-0.0038f, 0.f, 0.f}, 0.0072f, 0.0056f, 5, true);
        }
    }

    auto longBeam = [&](bool hang, float zc) {
        float x0 = cxRaw(zc) - 0.031f;
        const float hyA[11] = {0.036f, 0.049f, 0.026f, 0.050f, 0.027f, 0.049f, 0.025f, 0.050f, 0.028f, 0.049f, 0.033f};
        const float hzA[11] = {0.036f, 0.043f, 0.034f, 0.045f, 0.033f, 0.044f, 0.034f, 0.045f, 0.034f, 0.043f, 0.035f};
        vec3 ctr[11];
        for (int i = 0; i <= 10; ++i) {
            float x = x0 - 0.025f * i, y = YC;
            if (hang && i > 3) {
                float f = (i - 3) / 7.f;
                y = YC * (1.f - f * f);
                x = x0 - 0.075f - (i - 3) * 0.0202857f;
            }
            ctr[i] = vec3{x, y, zc};
        }
        vec3 O[11][4], I[11][4];
        for (int i = 0; i <= 10; ++i) {
            vec3 tv = (i == 0) ? ctr[1] - ctr[0] : (i == 10) ? ctr[10] - ctr[9] : ctr[i + 1] - ctr[i - 1];
            tv = norm(tv);
            vec3 u = (hang && i == 10) ? vec3{1.f, 0.f, 0.f} : norm(vec3{-tv.y, tv.x, 0.f});
            vec3 ez{0.f, 0.f, 1.f};
            vec3 c = ctr[i];
            float hy = hyA[i], hz = hzA[i], roll = 0.f;
            if (i > 0 && !(hang && i == 10)) {
                c.y += rng.r(-0.0015f, 0.0015f) * (hang ? 0.4f : 1.f);
                c.z += rng.r(-0.003f, 0.003f);
                hy = clampf(hy + rng.r(-0.0012f, 0.0012f), 0.02f, 0.0505f);
                hz = clampf(hz + rng.r(-0.0012f, 0.0012f), 0.02f, 0.046f);
                roll = rng.r(-0.05f, 0.05f);
            }
            float cr = std::cos(roll), sr = std::sin(roll);
            vec3 u2 = norm(u * cr + ez * sr), e2 = norm(ez * cr - u * sr);
            for (int k = 0; k < 4; ++k) {
                bool pa = (k < 2), pb = (k == 0 || k == 3);
                float sa = pa ? hy : -hy, sb = pb ? hz : -hz;
                float ia = pa ? (hy - TH) : -(hy - TH), ib = pb ? (hz - TH) : -(hz - TH);
                O[i][k] = c + u2 * sa + e2 * sb;
                I[i][k] = c + u2 * ia + e2 * ib;
            }
        }
        for (int i = 0; i < 10; ++i) {
            for (int k = 0; k < 4; ++k) {
                int k2 = (k + 1) & 3;
                m.st = steel;
                m.quad(O[i][k], O[i + 1][k], O[i + 1][k2], O[i][k2]);
                m.st = steelIn;
                m.quad(I[i][k], I[i][k2], I[i + 1][k2], I[i + 1][k]);
            }
        }
        m.st = steel;
        for (int k = 0; k < 4; ++k) {
            int k2 = (k + 1) & 3;
            m.quad(O[10][k], I[10][k], I[10][k2], O[10][k2]);
        }
        vec3 eDir = norm(ctr[10] - ctr[9]);
        for (int k = 0; k < 4; ++k) {
            int k2 = (k + 1) & 3;
            vec3 mid = (O[10][k] + O[10][k2]) * 0.5f;
            vec3 outc = norm(mid - ctr[10]);
            vec3 p = mid + outc * 0.0015f - eDir * 0.004f;
            if (k == 1 || k == 3) m.st = rust; else m.st = weld;
            m.cyl(p - eDir * 0.0035f, p + eDir * 0.002f, 0.0042f, 0.0032f, 5, true);
        }
        for (int t = 0; t < 2; ++t) {
            int k = t ? 3 : 1, k2 = (k + 1) & 3;
            vec3 edge = O[10][k2] - O[10][k];
            vec3 mid = (O[10][k] + O[10][k2]) * 0.5f;
            vec3 outc = norm(mid - ctr[10]);
            vec3 a = O[10][k] + edge * 0.30f;
            vec3 b = O[10][k] + edge * 0.72f;
            vec3 tip = outc * rng.r(0.010f, 0.016f);
            if (hang) tip += vec3{0.f, rng.r(0.002f, 0.005f), 0.f};
            else tip += eDir * rng.r(0.003f, 0.006f);
            vec3 c1 = a + tip, c2 = b + tip * 0.88f;
            if (t) m.st = steel; else m.st = rust2;
            m.quad(a, b, c2, c1);
            m.quad(a, c1, c2, b);
        }
    };
    longBeam(false, -0.48f);
    longBeam(true, 0.48f);
    m.X = X0;
}

static void dsHeadlampBroken(MB &m) {
  if (NightMesh::append<grid_placed_dsHeadlampBroken>(m, 123u)) return;
    const mat4 X0 = m.X;
    const float cy = 0.090f;
    Rng rng(24317);

    auto rimYZ = [](float s, float ry, float rz, float rc) -> vec2 {
        float lq = (ry - rc) + (rz - rc) + (PI * 0.5f) * rc;
        float f = s * 4.0f;
        int q = (int)floorf(f);
        if (q < 0) q = 0;
        q = q & 3;
        float u = f - floorf(f);
        float d = u * lq;
        if (q == 1 || q == 3) d = lq - d;
        float zt, yt;
        float la = ry - rc;
        float lb = la + (PI * 0.5f) * rc;
        if (d <= la) {
            zt = rz;
            yt = d;
        } else if (d <= lb) {
            float a = (d - la) / rc;
            zt = (rz - rc) + rc * cosf(a);
            yt = (ry - rc) + rc * sinf(a);
        } else {
            zt = (rz - rc) - (d - lb);
            yt = ry;
        }
        float sz = (q == 1 || q == 2) ? -1.0f : 1.0f;
        float sy = (q == 2 || q == 3) ? -1.0f : 1.0f;
        return vec2{zt * sz, yt * sy};
    };

    const float bowlApexX = -0.036f;
    const float bowlRimX = 0.060f;
    const float ryB = 0.063f, rzB = 0.147f, crB = 0.008f;
    const float ringT[7] = {0.14f, 0.30f, 0.46f, 0.62f, 0.77f, 0.90f, 1.00f};
    const int bowlSeg = 32;

    auto bowlP = [&](float s, float t) -> vec3 {
        vec2 q = rimYZ(s, ryB, rzB, crB);
        float x = bowlApexX + (bowlRimX - bowlApexX) * t * t;
        return vec3{x, cy + t * q.y, t * q.x};
    };

    m.st = S(0xE8EEF3, M_METAL, 0.06f, 0.0f, 1.0f);
    for (int i = 0; i < 6; ++i) {
        for (int j = 0; j < bowlSeg; ++j) {
            float s0 = (float)j / (float)bowlSeg;
            float s1 = (float)(j + 1) / (float)bowlSeg;
            vec3 a = bowlP(s0, ringT[i]);
            vec3 b = bowlP(s1, ringT[i]);
            vec3 c = bowlP(s1, ringT[i + 1]);
            vec3 d = bowlP(s0, ringT[i + 1]);
            m.quad(a, b, c, d);
        }
    }

    m.st = S(0x666D75, M_METAL, 0.50f, 0.0f, 0.85f);
    m.cyl(vec3{-0.036f, cy, 0.0f}, vec3{-0.008f, cy, 0.0f}, 0.024f, 0.020f, 14, true);
    m.cyl(vec3{-0.015f, cy, 0.0f}, vec3{-0.004f, cy, 0.0f}, 0.0185f, 0.0185f, 12, true);

    m.st = S(0xFFF4D8, M_PLAIN, 0.09f, 0.25f, 0.0f);
    m.ball(vec3{0.006f, cy, 0.0f}, vec3{0.023f, 0.016f, 0.016f}, 14, 9);

    m.st = S(0x1B1D20, M_PLAIN, 0.60f, 0.0f, 0.0f);
    m.roundBox(vec3{-0.072f, 0.093f, 0.0f}, vec3{0.036f, 0.093f, 0.162f}, 0.012f);

    m.st = S(0x15171A, M_PLAIN, 0.56f, 0.0f, 0.0f);
    m.roundBox(vec3{0.042f, 0.165f, 0.0f}, vec3{0.020f, 0.017f, 0.172f}, 0.006f);
    m.roundBox(vec3{0.042f, 0.016f, 0.0f}, vec3{0.020f, 0.016f, 0.172f}, 0.006f);
    m.roundBox(vec3{0.042f, 0.090f, -0.157f}, vec3{0.020f, 0.058f, 0.015f}, 0.006f);
    m.roundBox(vec3{0.042f, 0.090f, 0.157f}, vec3{0.020f, 0.058f, 0.015f}, 0.006f);

    m.st = S(0x1F2225, M_PLAIN, 0.68f, 0.0f, 0.0f);
    m.box(vec3{-0.009f, 0.1735f, 0.0f}, vec3{0.041f, 0.0095f, 0.168f});
    m.box(vec3{-0.009f, 0.011f, 0.0f}, vec3{0.041f, 0.011f, 0.168f});
    m.box(vec3{-0.009f, 0.095f, -0.163f}, vec3{0.041f, 0.085f, 0.009f});
    m.box(vec3{-0.009f, 0.095f, 0.163f}, vec3{0.041f, 0.085f, 0.009f});

    m.st = S(0x1B1D20, M_PLAIN, 0.60f, 0.0f, 0.0f);
    m.box(vec3{-0.110f, 0.018f, 0.0f}, vec3{0.0025f, 0.007f, 0.135f});
    m.box(vec3{-0.110f, 0.118f, 0.0f}, vec3{0.0025f, 0.007f, 0.135f});
    m.box(vec3{-0.110f, 0.165f, 0.0f}, vec3{0.0025f, 0.007f, 0.135f});
    m.box(vec3{-0.1095f, 0.105f, 0.115f}, vec3{0.002f, 0.060f, 0.006f});
    m.box(vec3{-0.1095f, 0.105f, 0.045f}, vec3{0.002f, 0.060f, 0.006f});

    m.roundBox(vec3{-0.052f, 0.128f, -0.190f}, vec3{0.026f, 0.028f, 0.020f}, 0.006f);
    m.roundBox(vec3{-0.062f, 0.190f, 0.078f}, vec3{0.026f, 0.008f, 0.022f}, 0.005f);

    m.st = S(0x70777E, M_METAL, 0.50f, 0.0f, 0.85f);
    m.cyl(vec3{-0.027f, 0.128f, -0.190f}, vec3{-0.0225f, 0.128f, -0.190f}, 0.012f, 0.012f, 12, true);
    m.cyl(vec3{-0.027f, 0.128f, -0.190f}, vec3{-0.017f, 0.128f, -0.190f}, 0.007f, 0.007f, 6, true);
    m.cyl(vec3{-0.062f, 0.1965f, 0.078f}, vec3{-0.062f, 0.1995f, 0.078f}, 0.011f, 0.011f, 12, true);
    m.cyl(vec3{-0.062f, 0.1965f, 0.078f}, vec3{-0.062f, 0.200f, 0.078f}, 0.007f, 0.007f, 6, true);

    m.st = S(0x1B1D20, M_PLAIN, 0.60f, 0.0f, 0.0f);
    m.box(vec3{-0.055f, 0.128f, 0.1815f}, vec3{0.025f, 0.028f, 0.0125f});
    float tilt1 = 0.26f + rng.r(0.0f, 0.07f);
    float tilt2 = -0.40f - rng.r(0.0f, 0.07f);
    float tilt3 = 0.20f + rng.r(0.0f, 0.06f);
    m.X = X0 * mTrans(vec3{-0.061f, 0.109f, 0.196f}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, tilt1));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.011f, 0.008f, 0.011f});
    m.X = X0 * mTrans(vec3{-0.050f, 0.134f, 0.195f}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, tilt2));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.008f, 0.007f, 0.010f});
    m.X = X0 * mTrans(vec3{-0.067f, 0.149f, 0.194f}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, tilt3));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.008f, 0.006f, 0.009f});
    m.X = X0;

    m.st = S(0x70777E, M_METAL, 0.50f, 0.0f, 0.85f);
    m.cyl(vec3{0.0605f, 0.166f, -0.160f}, vec3{0.066f, 0.166f, -0.160f}, 0.0055f, 0.0055f, 8, true);
    m.cyl(vec3{0.0605f, 0.166f, 0.160f}, vec3{0.066f, 0.166f, 0.160f}, 0.0055f, 0.0055f, 8, true);
    m.cyl(vec3{0.0605f, 0.016f, -0.160f}, vec3{0.066f, 0.016f, -0.160f}, 0.0055f, 0.0055f, 8, true);
    m.cyl(vec3{0.0605f, 0.016f, 0.160f}, vec3{0.066f, 0.016f, 0.160f}, 0.0055f, 0.0055f, 8, true);

    m.st = S(0x282B2F, M_PLAIN, 0.62f, 0.0f, 0.0f);
    m.box(vec3{-0.1125f, 0.058f, -0.090f}, vec3{0.0055f, 0.024f, 0.030f});
    m.box(vec3{-0.111f, 0.086f, -0.090f}, vec3{0.005f, 0.004f, 0.014f});

    m.st = S(0x70777E, M_METAL, 0.50f, 0.0f, 0.85f);
    m.cyl(vec3{-0.120f, 0.058f, -0.078f}, vec3{-0.116f, 0.058f, -0.078f}, 0.003f, 0.003f, 8, true);
    m.cyl(vec3{-0.120f, 0.058f, -0.102f}, vec3{-0.116f, 0.058f, -0.102f}, 0.003f, 0.003f, 8, true);

    m.st = S(0x131416, M_RUBBER, 0.86f, 0.0f, 0.0f);
    m.cyl(vec3{-0.114f, 0.026f, -0.078f}, vec3{-0.114f, 0.036f, -0.078f}, 0.006f, 0.006f, 8, true);
    m.cyl(vec3{-0.114f, 0.026f, -0.102f}, vec3{-0.114f, 0.036f, -0.102f}, 0.006f, 0.006f, 8, true);

    m.st = S(0x111213, M_RUBBER, 0.82f, 0.0f, 0.0f);
    std::vector<vec3> c1 = {
        vec3{-0.114f, 0.033f, -0.078f},
        vec3{-0.114f, 0.021f, -0.076f},
        vec3{-0.114f, 0.011f, -0.070f},
        vec3{-0.114f, 0.006f, -0.058f},
        vec3{-0.114f, 0.006f, -0.041f},
        vec3{-0.1135f, 0.009f, -0.029f}
    };
    m.tube(c1, 0.0045f, 8);

    m.st = S(0x7C2E22, M_RUBBER, 0.78f, 0.0f, 0.0f);
    std::vector<vec3> c2 = {
        vec3{-0.114f, 0.033f, -0.102f},
        vec3{-0.114f, 0.020f, -0.104f},
        vec3{-0.1135f, 0.010f, -0.108f},
        vec3{-0.1135f, 0.006f, -0.116f},
        vec3{-0.113f, 0.007f, -0.128f},
        vec3{-0.113f, 0.011f, -0.136f}
    };
    m.tube(c2, 0.0045f, 8);

    m.st = S(0xD9EEF4, M_PLAIN, 0.08f, 0.0f, 0.0f);
    const float ryL = 0.062f, rzL = 0.146f, crL = 0.002f;
    const float xL = 0.060f, bulge = 0.070f;

    auto lensP = [&](float s, float rr) -> vec3 {
        vec2 q = rimYZ(s, ryL, rzL, crL);
        float x = xL + bulge * (1.0f - rr * rr);
        return vec3{x, cy + rr * q.y, rr * q.x};
    };

    const float shA[17] = {0.015f, 0.095f, 0.138f, 0.214f, 0.255f, 0.320f, 0.362f, 0.430f, 0.480f, 0.545f, 0.585f, 0.660f, 0.715f, 0.780f, 0.822f, 0.900f, 0.943f};
    const float shB[17] = {0.085f, 0.130f, 0.205f, 0.245f, 0.310f, 0.352f, 0.420f, 0.470f, 0.535f, 0.575f, 0.650f, 0.705f, 0.770f, 0.812f, 0.890f, 0.935f, 0.985f};
    const float shR[17] = {0.62f, 0.86f, 0.44f, 0.78f, 0.55f, 0.88f, 0.38f, 0.76f, 0.58f, 0.90f, 0.45f, 0.80f, 0.64f, 0.87f, 0.42f, 0.84f, 0.68f};

    for (int i = 0; i < 17; ++i) {
        float a0 = shA[i];
        float a1 = shB[i];
        float sk = (i % 3 == 0) ? 0.42f : ((i % 3 == 1) ? 0.50f : 0.58f);
        float am = a0 + (a1 - a0) * sk;
        float e0 = 0.962f + rng.r(0.0f, 0.032f);
        float e1 = 0.962f + rng.r(0.0f, 0.032f);
        float sv[3] = {a0, am, a1};
        float rv[3] = {e0, shR[i], e1};
        vec3 P[3][3];
        for (int j = 0; j < 3; ++j) {
            for (int k = 0; k < 3; ++k) {
                float rr = 1.0f + (rv[j] - 1.0f) * ((float)k / 2.0f);
                P[j][k] = lensP(sv[j], rr);
            }
        }
        for (int j = 0; j < 2; ++j) {
            for (int k = 0; k < 2; ++k) {
                vec3 a = P[j][k];
                vec3 b = P[j + 1][k];
                vec3 c = P[j + 1][k + 1];
                vec3 d = P[j][k + 1];
                m.quad(a, b, c, d);
                m.quad(d, c, b, a);
            }
        }
    }

    m.X = X0;
}

static void dsAirIntake(MB &m)
{
  if (NightMesh::append<grid_placed_dsAirIntake>(m, 123u)) return;
    const mat4 X0 = m.X;
    const Finish fBox = S(0x141518, M_PLAIN, 0.70f, 0.0f, 0.0f);
    const Finish fRub = S(0x101112, M_RUBBER, 0.88f, 0.0f, 0.0f);
    const Finish fCast = S(0xA7ABAE, M_METAL, 0.55f, 0.0f, 0.75f);
    const Finish fAlu = S(0xB2B5B8, M_METAL, 0.50f, 0.0f, 0.85f);
    const Finish fSteel = S(0x898C8F, M_METAL, 0.55f, 0.0f, 0.70f);
    const Finish fConn = S(0x2B2E33, M_PLAIN, 0.62f, 0.0f, 0.0f);
    const Finish fInj = S(0x18191B, M_PLAIN, 0.66f, 0.0f, 0.0f);
    const Finish fPort = S(0x0C0D0E, M_PLAIN, 0.80f, 0.0f, 0.0f);

    m.X = X0;
    m.st = fBox;
    m.roundBox(vec3{-0.290f, 0.070f, 0.0f}, vec3{0.146f, 0.070f, 0.100f}, 0.010f);
    m.roundBox(vec3{-0.290f, 0.160f, 0.0f}, vec3{0.146f, 0.015f, 0.100f}, 0.006f);
    m.box(vec3{-0.290f, 0.142f, 0.0f}, vec3{0.150f, 0.005f, 0.104f});
    for (int i = 0; i < 6; ++i) {
        const float x = -0.421f + 0.050f * (float)i;
        m.box(vec3{x, 0.1765f, 0.0f}, vec3{0.007f, 0.0035f, 0.095f});
    }
    for (int i = 0; i < 3; ++i) {
        const float x = -0.400f + 0.110f * (float)i;
        m.box(vec3{x, 0.070f, 0.101f}, vec3{0.012f, 0.050f, 0.003f});
        m.box(vec3{x, 0.070f, -0.101f}, vec3{0.012f, 0.050f, 0.003f});
    }
    m.cyl(vec3{-0.160f, 0.105f, 0.0f}, vec3{-0.090f, 0.105f, 0.0f}, 0.032f, 0.032f, 16, true);
    m.cyl(vec3{-0.155f, 0.105f, 0.0f}, vec3{-0.138f, 0.105f, 0.0f}, 0.042f, 0.042f, 16, true);

    m.st = fSteel;
    for (int sd = -1; sd <= 1; sd += 2) {
        for (int c = 0; c < 2; ++c) {
            const float cx = -0.395f + 0.210f * (float)c;
            const float zs = 0.105f * (float)sd;
            m.box(vec3{cx, 0.143f, zs}, vec3{0.016f, 0.016f, 0.003f});
            m.cyl(vec3{cx, 0.143f, 0.102f * (float)sd}, vec3{cx, 0.143f, 0.110f * (float)sd}, 0.005f, 0.005f, 8, true);
            m.X = X0 * mTrans(vec3{cx, 0.153f, 0.1085f * (float)sd}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, 0.30f * (float)sd));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.013f, 0.0035f, 0.0015f});
            m.X = X0;
        }
    }

    m.st = fRub;
    const vec3 W[7] = {
        vec3{-0.110f, 0.105f, 0.000f},
        vec3{-0.060f, 0.105f, 0.000f},
        vec3{-0.010f, 0.130f, 0.030f},
        vec3{0.005f, 0.205f, 0.068f},
        vec3{0.045f, 0.280f, 0.055f},
        vec3{0.085f, 0.325f, 0.005f},
        vec3{0.120f, 0.325f, 0.000f}
    };
    std::vector<vec3> hp;
    const int sub = 4;
    for (int sg = 0; sg < 6; ++sg) {
        const vec3 p0 = W[sg > 0 ? sg - 1 : 0];
        const vec3 p1 = W[sg];
        const vec3 p2 = W[sg + 1];
        const vec3 p3 = W[sg + 2 <= 6 ? sg + 2 : 6];
        for (int k = 0; k < sub; ++k) {
            const float t = (float)k / (float)sub;
            const float t2 = t * t;
            const float t3 = t2 * t;
            const vec3 q = (p1 * 2.0f + (p2 - p0) * t + (p0 * 2.0f - p1 * 5.0f + p2 * 4.0f - p3) * t2 + (p1 * 3.0f - p0 - p2 * 3.0f + p3) * t3) * 0.5f;
            hp.push_back(q);
        }
    }
    hp.push_back(W[6]);
    for (int i = 0; i + 1 < (int)hp.size(); ++i) {
        const float ra = 0.042f + (i % 2 == 0 ? 0.004f : -0.004f);
        const float rb = 0.042f + ((i + 1) % 2 == 0 ? 0.004f : -0.004f);
        m.cyl(hp[i], hp[i + 1], ra, rb, 16, false);
    }

    m.st = fSteel;
    const vec3 t0 = norm(hp[1] - hp[0]);
    const vec3 t1 = norm(hp[hp.size() - 1] - hp[hp.size() - 2]);
    m.cyl(hp[0] - t0 * 0.002f, hp[0] + t0 * 0.014f, 0.050f, 0.050f, 16, true);
    m.cyl(hp.back() - t1 * 0.020f, hp.back() - t1 * 0.009f, 0.050f, 0.050f, 16, true);
    m.box(vec3{hp[0].x + 0.004f, hp[0].y + 0.055f, 0.0f}, vec3{0.008f, 0.006f, 0.010f});
    m.box(vec3{hp.back().x - 0.015f, hp.back().y + 0.055f, 0.0f}, vec3{0.008f, 0.006f, 0.010f});

    m.st = fAlu;
    m.cyl(vec3{0.114f, 0.325f, 0.0f}, vec3{0.132f, 0.325f, 0.0f}, 0.058f, 0.058f, 18, true);
    m.cyl(vec3{0.132f, 0.325f, 0.0f}, vec3{0.232f, 0.325f, 0.0f}, 0.044f, 0.044f, 16, false);
    m.cyl(vec3{0.165f, 0.325f, 0.0f}, vec3{0.195f, 0.325f, 0.0f}, 0.050f, 0.050f, 16, true);
    m.cyl(vec3{0.232f, 0.325f, 0.0f}, vec3{0.250f, 0.325f, 0.0f}, 0.060f, 0.060f, 18, true);
    m.cyl(vec3{0.200f, 0.305f, -0.038f}, vec3{0.200f, 0.305f, -0.070f}, 0.008f, 0.008f, 8, true);
    m.cyl(vec3{0.150f, 0.300f, -0.030f}, vec3{0.150f, 0.300f, -0.070f}, 0.008f, 0.008f, 8, true);

    m.st = fInj;
    m.box(vec3{0.178f, 0.371f, -0.020f}, vec3{0.024f, 0.016f, 0.020f});
    m.st = fConn;
    m.box(vec3{0.178f, 0.3935f, -0.020f}, vec3{0.014f, 0.008f, 0.016f});

    m.st = fCast;
    m.cyl(vec3{0.300f, 0.325f, -0.185f}, vec3{0.300f, 0.325f, 0.185f}, 0.060f, 0.060f, 18, false);
    m.ball(vec3{0.300f, 0.325f, -0.185f}, vec3{0.060f, 0.060f, 0.035f}, 14, 7);
    m.ball(vec3{0.300f, 0.325f, 0.185f}, vec3{0.060f, 0.060f, 0.035f}, 14, 7);
    for (int ri = 0; ri < 4; ++ri) {
        const float zi = -0.150f + 0.100f * (float)ri;
        std::vector<vec3> rp;
        for (int j = 0; j <= 10; ++j) {
            const float th = (PI * 0.5f) * (float)j / 10.0f;
            rp.push_back(vec3{0.300f + 0.146f * (1.0f - std::cos(th)), 0.275f - 0.155f * std::sin(th), zi});
        }
        m.tube(rp, 0.028f, 14);
    }
    m.box(vec3{0.444f, 0.120f, 0.0f}, vec3{0.008f, 0.060f, 0.210f});
    for (int ri = 0; ri < 4; ++ri) {
        const float zi = -0.150f + 0.100f * (float)ri;
        m.cyl(vec3{0.448f, 0.120f, zi}, vec3{0.458f, 0.120f, zi}, 0.036f, 0.036f, 16, true);
    }
    m.st = fPort;
    for (int ri = 0; ri < 4; ++ri) {
        const float zi = -0.150f + 0.100f * (float)ri;
        m.cyl(vec3{0.456f, 0.120f, zi}, vec3{0.4595f, 0.120f, zi}, 0.024f, 0.024f, 12, true);
    }
    m.st = fSteel;
    const float bz[4] = {-0.200f, -0.100f, 0.100f, 0.200f};
    for (int row = 0; row < 2; ++row) {
        const float by = row == 0 ? 0.069f : 0.171f;
        for (int bi = 0; bi < 4; ++bi) {
            m.cyl(vec3{0.450f, by, bz[bi]}, vec3{0.460f, by, bz[bi]}, 0.006f, 0.006f, 6, true);
        }
    }

    m.st = fAlu;
    m.cyl(vec3{0.335f, 0.245f, -0.190f}, vec3{0.335f, 0.245f, 0.190f}, 0.016f, 0.016f, 14, true);
    m.cyl(vec3{0.335f, 0.245f, -0.205f}, vec3{0.335f, 0.245f, -0.190f}, 0.019f, 0.019f, 6, true);
    m.cyl(vec3{0.335f, 0.245f, 0.190f}, vec3{0.335f, 0.245f, 0.205f}, 0.019f, 0.019f, 6, true);
    m.box(vec3{0.335f, 0.270f, -0.095f}, vec3{0.012f, 0.022f, 0.010f});
    m.box(vec3{0.335f, 0.270f, 0.095f}, vec3{0.012f, 0.022f, 0.010f});
    for (int ri = 0; ri < 4; ++ri) {
        const float zi = -0.150f + 0.100f * (float)ri;
        m.st = fInj;
        m.cyl(vec3{0.336f, 0.243f, zi}, vec3{0.338f, 0.196f, zi}, 0.012f, 0.012f, 10, false);
        m.st = fSteel;
        m.cyl(vec3{0.338f, 0.200f, zi}, vec3{0.339f, 0.182f, zi}, 0.007f, 0.007f, 8, false);
        m.st = fConn;
        m.box(vec3{0.350f, 0.232f, zi}, vec3{0.012f, 0.009f, 0.009f});
    }

    m.st = fConn;
    m.box(vec3{0.335f, 0.273f, -0.198f}, vec3{0.012f, 0.010f, 0.014f});
    m.box(vec3{0.300f, 0.325f, 0.220f}, vec3{0.022f, 0.016f, 0.010f});
    m.st = fRub;
    std::vector<vec3> trunk = {
        vec3{0.335f, 0.267f, -0.198f},
        vec3{0.335f, 0.267f, -0.150f},
        vec3{0.337f, 0.268f, -0.100f},
        vec3{0.334f, 0.267f, -0.050f},
        vec3{0.336f, 0.267f, 0.000f},
        vec3{0.334f, 0.267f, 0.050f},
        vec3{0.337f, 0.268f, 0.100f},
        vec3{0.335f, 0.267f, 0.150f},
        vec3{0.335f, 0.267f, 0.170f},
        vec3{0.350f, 0.288f, 0.192f},
        vec3{0.333f, 0.313f, 0.216f},
        vec3{0.300f, 0.325f, 0.220f}
    };
    m.tube(trunk, 0.008f, 8);
    std::vector<vec3> tb = {
        vec3{0.337f, 0.268f, -0.100f},
        vec3{0.352f, 0.282f, -0.095f},
        vec3{0.363f, 0.310f, -0.080f},
        vec3{0.360f, 0.352f, -0.065f},
        vec3{0.330f, 0.3835f, -0.050f},
        vec3{0.300f, 0.3905f, -0.040f},
        vec3{0.290f, 0.3895f, -0.030f},
        vec3{0.238f, 0.387f, -0.020f},
        vec3{0.178f, 0.401f, -0.020f}
    };
    m.tube(tb, 0.006f, 8);
    for (int ri = 0; ri < 4; ++ri) {
        const float zi = -0.150f + 0.100f * (float)ri;
        const vec3 s = ri == 0 ? vec3{0.335f, 0.267f, -0.150f} :
                       ri == 1 ? vec3{0.334f, 0.267f, -0.050f} :
                       ri == 2 ? vec3{0.334f, 0.267f, 0.050f} :
                                 vec3{0.335f, 0.267f, 0.150f};
        std::vector<vec3> ib = {s, vec3{0.344f, 0.252f, zi}, vec3{0.350f, 0.238f, zi}};
        m.tube(ib, 0.0045f, 6);
    }
    m.X = X0;
}
