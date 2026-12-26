// Generated part by part by DeepSeek V4.1 Flash, checked and fitted here: what stands in the rooms of the small map. Front is +x, metres.
#pragma once
static void dsKitchen(MB &m)
{
  if (NightMesh::append<grid_placed_dsKitchen>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(123);

    m.st = S(0x1F2022, M_RUBBER, 0.70f);
    const float ftX[2] = {0.10f, 0.46f};
    const float ftZ[2] = {-1.28f, -0.70f};
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j)
            m.box(vec3{ftX[i], 0.02f, ftZ[j]}, vec3{0.026f, 0.02f, 0.026f});

    m.st = S(0xB7BBBE, M_METAL, 0.45f, 0.0f, 0.75f);
    m.roundBox(vec3{0.28f, 0.91f, -0.99f}, vec3{0.28f, 0.87f, 0.36f}, 0.02f);
    m.st = S(0xBEC2C5, M_METAL, 0.45f, 0.0f, 0.80f);
    m.roundBox(vec3{0.577f, 0.63f, -0.99f}, vec3{0.017f, 0.54f, 0.35f}, 0.012f);
    m.roundBox(vec3{0.577f, 1.46f, -0.99f}, vec3{0.017f, 0.27f, 0.35f}, 0.012f);

    m.st = S(0x191A1C, M_RUBBER, 0.65f);
    m.box(vec3{0.57f, 1.18f, -0.99f}, vec3{0.012f, 0.010f, 0.34f});

    m.st = S(0xC6CBD0, M_METAL, 0.45f, 0.0f, 0.85f);
    const float fhz = -0.70f;
    m.cyl(vec3{0.608f, 0.52f, fhz}, vec3{0.608f, 0.96f, fhz}, 0.010f, 0.010f, 8, true);
    m.box(vec3{0.601f, 0.535f, fhz}, vec3{0.007f, 0.012f, 0.010f});
    m.box(vec3{0.601f, 0.945f, fhz}, vec3{0.007f, 0.012f, 0.010f});
    m.cyl(vec3{0.608f, 1.27f, fhz}, vec3{0.608f, 1.62f, fhz}, 0.010f, 0.010f, 8, true);
    m.box(vec3{0.601f, 1.285f, fhz}, vec3{0.007f, 0.012f, 0.010f});
    m.box(vec3{0.601f, 1.605f, fhz}, vec3{0.007f, 0.012f, 0.010f});

    m.st = S(0xF3F0E5, M_PLAIN, 0.70f);
    m.X = X0 * mTrans(vec3{0.5955f, 0.80f, -0.98f}) * mQuat(qaxis(vec3{1, 0, 0}, 0.09f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0015f, 0.105f, 0.075f});
    m.X = X0;

    const int magCol[6] = {0xC23B2E, 0x2E64A8, 0xE2B93B, 0x3E8E4F, 0xE07A2A, 0xE8E4DC};
    for (int i = 0; i < 11; ++i)
    {
        const float my = r.r(0.34f, 1.02f);
        const float mz = r.r(-1.26f, -0.80f);
        const float ang = r.r(-0.55f, 0.55f);
        const float hh = r.r(0.016f, 0.032f);
        const float hw = r.r(0.013f, 0.028f);
        m.st = S(magCol[r.i(6)], M_PLAIN, 0.58f);
        m.X = X0 * mTrans(vec3{0.5965f, my, mz}) * mQuat(qaxis(vec3{1, 0, 0}, ang));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.003f, hh, hw});
    }
    m.X = X0;
    m.st = S(0xE2B93B, M_PLAIN, 0.58f);
    m.box(vec3{0.5985f, 0.887f, -1.012f}, vec3{0.0025f, 0.020f, 0.016f});
    m.st = S(0x2E64A8, M_PLAIN, 0.58f);
    m.box(vec3{0.5985f, 0.882f, -0.940f}, vec3{0.0025f, 0.018f, 0.014f});

    auto upperCab = [&](float z0, float z1, float y0, float y1)
    {
        const float cz = (z0 + z1) * 0.5f;
        const float hz = (z1 - z0) * 0.5f;
        const float yt = y1 - 0.02f;
        const float cy = (y0 + yt) * 0.5f;
        const float hy = (yt - y0) * 0.5f;
        m.st = S(0xE3DCCB, M_PLAIN, 0.50f, 0, .44f);
        m.box(vec3{0.165f, cy, cz}, vec3{0.165f, hy, hz});
        m.st = S(0xDAD2C0, M_PLAIN, 0.50f, 0, .44f);
        m.box(vec3{0.341f, cy, cz}, vec3{0.011f, hy, hz});
        m.st = S(0xE7E0D2, M_PLAIN, 0.50f, 0, .44f);
        m.box(vec3{0.3525f, y1 - 0.01f, cz}, vec3{0.0225f, 0.01f, hz});
    };

    auto shaker = [&](float x0, float y0, float y1, float z0, float z1, float rw, float d)
    {
        const float cy = (y0 + y1) * 0.5f;
        const float cz = (z0 + z1) * 0.5f;
        const float hy = (y1 - y0) * 0.5f;
        const float hz = (z1 - z0) * 0.5f;
        m.st = S(0xE7E0D2, M_PLAIN, 0.50f, 0, .44f);
        const float xf = x0 + d * 0.5f;
        m.box(vec3{xf, cy, z0 + rw * 0.5f}, vec3{d * 0.5f, hy, rw * 0.5f});
        m.box(vec3{xf, cy, z1 - rw * 0.5f}, vec3{d * 0.5f, hy, rw * 0.5f});
        m.box(vec3{xf, y0 + rw * 0.5f, cz}, vec3{d * 0.5f, rw * 0.5f, hz - rw});
        m.box(vec3{xf, y1 - rw * 0.5f, cz}, vec3{d * 0.5f, rw * 0.5f, hz - rw});
        m.st = S(0xDBD3C2, M_PLAIN, 0.50f, 0, .44f);
        const float pd = 0.009f;
        m.box(vec3{x0 + pd * 0.5f, cy, cz}, vec3{pd * 0.5f, hy - rw, hz - rw});
    };

    auto pullV = [&](float xd, float yc, float z, float h)
    {
        m.st = S(0xC6CBD0, M_METAL, 0.45f, 0.0f, 0.85f);
        const float xb = xd + 0.024f;
        m.cyl(vec3{xb, yc - h * 0.5f, z}, vec3{xb, yc + h * 0.5f, z}, 0.007f, 0.007f, 8, true);
        m.box(vec3{(xd + xb) * 0.5f, yc - h * 0.5f + 0.014f, z}, vec3{0.012f, 0.010f, 0.008f});
        m.box(vec3{(xd + xb) * 0.5f, yc + h * 0.5f - 0.014f, z}, vec3{0.012f, 0.010f, 0.008f});
    };

    auto pullH = [&](float xd, float y, float z0, float z1)
    {
        m.st = S(0xC6CBD0, M_METAL, 0.45f, 0.0f, 0.85f);
        const float xb = xd + 0.024f;
        m.cyl(vec3{xb, y, z0}, vec3{xb, y, z1}, 0.007f, 0.007f, 8, true);
        m.box(vec3{(xd + xb) * 0.5f, y, z0 + 0.014f}, vec3{0.012f, 0.008f, 0.010f});
        m.box(vec3{(xd + xb) * 0.5f, y, z1 - 0.014f}, vec3{0.012f, 0.008f, 0.010f});
    };

    upperCab(-0.63f, 0.27f, 1.45f, 2.10f);
    shaker(0.352f, 1.468f, 2.055f, -0.616f, -0.190f, 0.045f, 0.022f);
    pullV(0.374f, 1.63f, -0.215f, 0.16f);
    shaker(0.352f, 1.468f, 2.055f, -0.168f, 0.255f, 0.045f, 0.022f);
    pullV(0.374f, 1.63f, -0.143f, 0.16f);

    upperCab(0.99f, 1.35f, 1.45f, 2.10f);
    shaker(0.352f, 1.468f, 2.055f, 1.006f, 1.334f, 0.045f, 0.022f);
    pullV(0.374f, 1.63f, 1.030f, 0.16f);

    upperCab(-1.35f, -0.63f, 1.78f, 2.10f);
    shaker(0.352f, 1.792f, 2.055f, -1.336f, -1.000f, 0.040f, 0.022f);
    pullV(0.374f, 1.925f, -1.022f, 0.10f);
    shaker(0.352f, 1.792f, 2.055f, -0.980f, -0.646f, 0.040f, 0.022f);
    pullV(0.374f, 1.925f, -0.958f, 0.10f);

    upperCab(0.27f, 0.99f, 1.88f, 2.10f);
    shaker(0.352f, 1.892f, 2.050f, 0.284f, 0.615f, 0.036f, 0.022f);
    pullV(0.374f, 1.960f, 0.590f, 0.10f);
    shaker(0.352f, 1.892f, 2.050f, 0.645f, 0.975f, 0.036f, 0.022f);
    pullV(0.374f, 1.960f, 0.670f, 0.10f);

    auto baseBody = [&](float z0, float z1)
    {
        const float cz = (z0 + z1) * 0.5f;
        const float hz = (z1 - z0) * 0.5f;
        m.st = S(0x2B2824, M_WOOD, 0.65f);
        m.box(vec3{0.25f, 0.05f, cz}, vec3{0.23f, 0.05f, hz});
        m.st = S(0xE3DCCB, M_PLAIN, 0.50f, 0, .44f);
        m.box(vec3{0.28f, 0.49f, cz}, vec3{0.26f, 0.39f, hz});
        m.st = S(0xDAD2C0, M_PLAIN, 0.50f, 0, .44f);
        m.box(vec3{0.5525f, 0.49f, cz}, vec3{0.0125f, 0.39f, hz});
    };

    baseBody(-0.63f, 0.25f);
    shaker(0.565f, 0.125f, 0.845f, -0.616f, -0.200f, 0.050f, 0.022f);
    pullV(0.587f, 0.71f, -0.225f, 0.18f);
    shaker(0.565f, 0.125f, 0.845f, -0.172f, 0.236f, 0.050f, 0.022f);
    pullV(0.587f, 0.71f, -0.147f, 0.18f);

    baseBody(1.01f, 1.35f);
    shaker(0.565f, 0.125f, 0.360f, 1.026f, 1.334f, 0.040f, 0.022f);
    pullH(0.587f, 0.2425f, 1.080f, 1.280f);
    shaker(0.565f, 0.385f, 0.610f, 1.026f, 1.334f, 0.040f, 0.022f);
    pullH(0.587f, 0.4975f, 1.080f, 1.280f);
    shaker(0.565f, 0.635f, 0.858f, 1.026f, 1.334f, 0.040f, 0.022f);
    pullH(0.587f, 0.7465f, 1.080f, 1.280f);

    m.st = S(0x5B5853, M_STONE, 0.55f);
    m.box(vec3{0.065f, 0.90f, -0.19f}, vec3{0.065f, 0.02f, 0.44f});
    m.st = S(0x5E5B56, M_STONE, 0.52f);
    m.roundBox(vec3{0.555f, 0.90f, -0.19f}, vec3{0.065f, 0.02f, 0.44f}, 0.012f);
    m.st = S(0x5B5853, M_STONE, 0.55f);
    m.box(vec3{0.31f, 0.90f, -0.56f}, vec3{0.18f, 0.02f, 0.07f});
    m.box(vec3{0.31f, 0.90f, 0.20f}, vec3{0.18f, 0.02f, 0.05f});
    m.roundBox(vec3{0.31f, 0.90f, 1.18f}, vec3{0.31f, 0.02f, 0.17f}, 0.012f);

    m.st = S(0xC8CDD2, M_METAL, 0.45f, 0.0f, 0.90f);
    m.box(vec3{0.130f, 0.923f, -0.17f}, vec3{0.015f, 0.003f, 0.335f});
    m.box(vec3{0.490f, 0.923f, -0.17f}, vec3{0.015f, 0.003f, 0.335f});
    m.box(vec3{0.31f, 0.923f, -0.490f}, vec3{0.165f, 0.003f, 0.015f});
    m.box(vec3{0.31f, 0.923f, 0.150f}, vec3{0.165f, 0.003f, 0.015f});

    m.st = S(0xBFC4C8, M_METAL, 0.45f, 0.0f, 0.85f);
    m.box(vec3{0.31f, 0.7275f, -0.17f}, vec3{0.18f, 0.0075f, 0.32f});
    m.box(vec3{0.1375f, 0.8275f, -0.17f}, vec3{0.0075f, 0.0925f, 0.32f});
    m.box(vec3{0.4825f, 0.8275f, -0.17f}, vec3{0.0075f, 0.0925f, 0.32f});
    m.box(vec3{0.31f, 0.8275f, -0.4825f}, vec3{0.165f, 0.0925f, 0.0075f});
    m.box(vec3{0.31f, 0.8275f, 0.1425f}, vec3{0.165f, 0.0925f, 0.0075f});
    m.box(vec3{0.31f, 0.8275f, -0.1675f}, vec3{0.165f, 0.0925f, 0.0075f});

    m.st = S(0x202224, M_METAL, 0.50f, 0.0f, 0.50f);
    m.cyl(vec3{0.31f, 0.735f, -0.325f}, vec3{0.31f, 0.738f, -0.325f}, 0.032f, 0.032f, 10, true);
    m.cyl(vec3{0.31f, 0.735f, -0.0125f}, vec3{0.31f, 0.738f, -0.0125f}, 0.032f, 0.032f, 10, true);

    m.st = S(0xD5D9DD, M_METAL, 0.18f, 0.0f, 1.0f);
    m.cyl(vec3{0.065f, 0.92f, -0.17f}, vec3{0.065f, 0.932f, -0.17f}, 0.036f, 0.036f, 12, true);
    m.cyl(vec3{0.065f, 0.932f, -0.17f}, vec3{0.065f, 1.19f, -0.17f}, 0.020f, 0.020f, 12, true);
    const std::vector<vec3> spout = {
        vec3{0.065f, 1.19f, -0.17f}, vec3{0.095f, 1.27f, -0.17f},
        vec3{0.165f, 1.315f, -0.17f}, vec3{0.255f, 1.31f, -0.17f},
        vec3{0.325f, 1.25f, -0.17f}, vec3{0.36f, 1.16f, -0.17f},
        vec3{0.365f, 1.10f, -0.17f}
    };
    m.tube(spout, 0.016f, 8);
    m.cyl(vec3{0.365f, 1.10f, -0.17f}, vec3{0.365f, 1.075f, -0.17f}, 0.016f, 0.019f, 10, true);
    for (int i = 0; i < 2; ++i)
    {
        const float zc = (i == 0) ? -0.25f : -0.09f;
        m.cyl(vec3{0.065f, 0.92f, zc}, vec3{0.065f, 0.945f, zc}, 0.018f, 0.018f, 8, true);
        m.box(vec3{0.100f, 0.952f, zc}, vec3{0.040f, 0.008f, 0.008f});
    }

    m.st = S(0x9C968C, M_STONE, 0.70f);
    m.box(vec3{0.010f, 1.21f, 0.36f}, vec3{0.010f, 0.29f, 0.99f});
    const float zp0 = -0.63f, zp1 = 1.35f;
    const float wt = 0.11775f, wp = 0.12375f;
    const float ytPitch = 0.58f / 9.0f;
    const float th = 0.058f;
    for (int row = 0; row < 9; ++row)
    {
        const float y0t = 0.92f + row * ytPitch + (ytPitch - th) * 0.5f;
        const float y1t = y0t + th;
        const int ncol = (row % 2 == 0) ? 16 : 17;
        for (int c = 0; c < ncol; ++c)
        {
            const float zs = (row % 2 == 0)
                ? (zp0 + c * wp + (wp - wt) * 0.5f)
                : (zp0 - wp * 0.5f + c * wp + (wp - wt) * 0.5f);
            const float z0t = std::max(zs, zp0);
            const float z1t = std::min(zs + wt, zp1);
            if (z1t - z0t < 0.025f) continue;
            if (((c * 3 + row * 5) % 11) == 0 && row > 0 && row < 8)
            {
                m.st = S(0x4C6661, M_STONE, 0.46f + r.r(0.0f, 0.06f));
            }
            else
            {
                int rr = 242 + (int)r.r(-6.0f, 6.0f);
                int gg = 238 + (int)r.r(-6.0f, 6.0f);
                int bb = 229 + (int)r.r(-7.0f, 5.0f);
                if (rr < 0) rr = 0;
                if (rr > 255) rr = 255;
                if (gg < 0) gg = 0;
                if (gg > 255) gg = 255;
                if (bb < 0) bb = 0;
                if (bb > 255) bb = 255;
                const int colv = (rr << 16) | (gg << 8) | bb;
                m.st = S((unsigned)colv, M_STONE, 0.48f + r.r(0.0f, 0.12f));
            }
            m.quad(vec3{0.0215f, y0t, z0t}, vec3{0.0215f, y1t, z0t},
                   vec3{0.0215f, y1t, z1t}, vec3{0.0215f, y0t, z1t});
        }
    }

    m.st = S(0x1F2022, M_RUBBER, 0.70f);
    for (int i = 0; i < 2; ++i)
    {
        const float fx = (i == 0) ? 0.09f : 0.49f;
        m.box(vec3{fx, 0.04f, 0.31f}, vec3{0.026f, 0.04f, 0.026f});
        m.box(vec3{fx, 0.04f, 0.95f}, vec3{0.026f, 0.04f, 0.026f});
    }

    m.st = S(0x3B3D3F, M_METAL, 0.50f, 0.0f, 0.60f);
    m.box(vec3{0.28f, 0.48f, 0.63f}, vec3{0.28f, 0.40f, 0.38f});
    m.st = S(0x232426, M_METAL, 0.55f, 0.0f, 0.40f);
    m.box(vec3{0.2925f, 0.90f, 0.63f}, vec3{0.2925f, 0.02f, 0.38f});
    m.st = S(0x3B3D3F, M_METAL, 0.50f, 0.0f, 0.60f);
    m.box(vec3{0.065f, 1.02f, 0.63f}, vec3{0.065f, 0.10f, 0.36f});
    m.st = S(0xAEB3B8, M_METAL, 0.45f, 0.0f, 0.80f);
    m.box(vec3{0.135f, 1.02f, 0.63f}, vec3{0.005f, 0.08f, 0.34f});

    m.st = S(0x0D1316, M_PLAIN, 0.12f, 0.0f, 0.0f);
    m.box(vec3{0.143f, 1.0775f, 0.63f}, vec3{0.003f, 0.0125f, 0.13f});
    m.st = S(0x57C98B, M_PLAIN, 0.50f, 0.8f, 0.0f);
    m.box(vec3{0.1465f, 1.076f, 0.58f}, vec3{0.0010f, 0.007f, 0.010f});
    m.box(vec3{0.1465f, 1.076f, 0.615f}, vec3{0.0010f, 0.007f, 0.010f});

    auto rangeKnob = [&](float ky, float kz, float ang)
    {
        m.X = X0 * mTrans(vec3{0.168f, ky, kz}) * mQuat(qaxis(vec3{1, 0, 0}, ang));
        m.st = S(0x1B1C1E, M_PLAIN, 0.50f);
        m.cyl(vec3{-0.028f, 0.0f, 0.0f}, vec3{0.0f, 0.0f, 0.0f}, 0.028f, 0.028f, 10, true);
        m.st = S(0xEAE5D8, M_PLAIN, 0.55f);
        m.box(vec3{0.0015f, 0.016f, 0.0f}, vec3{0.0015f, 0.010f, 0.003f});
        m.X = X0;
    };
    for (int i = 0; i < 5; ++i)
        rangeKnob(1.005f, 0.36f + i * 0.12f, r.r(-0.9f, 0.9f));

    m.st = S(0xAEB3B8, M_METAL, 0.45f, 0.0f, 0.80f);
    m.box(vec3{0.5725f, 0.47f, 0.63f}, vec3{0.0125f, 0.32f, 0.35f});
    m.st = S(0x0A0E10, M_PLAIN, 0.12f, 0.0f, 0.0f);
    m.box(vec3{0.586f, 0.47f, 0.63f}, vec3{0.004f, 0.13f, 0.22f});
    m.st = S(0x3B3D3F, M_METAL, 0.50f, 0.0f, 0.60f);
    m.box(vec3{0.5725f, 0.115f, 0.63f}, vec3{0.0125f, 0.035f, 0.35f});
    m.st = S(0xC6CBD0, M_METAL, 0.45f, 0.0f, 0.85f);
    m.cyl(vec3{0.607f, 0.735f, 0.34f}, vec3{0.607f, 0.735f, 0.92f}, 0.011f, 0.011f, 10, true);
    m.box(vec3{0.596f, 0.735f, 0.37f}, vec3{0.011f, 0.012f, 0.012f});
    m.box(vec3{0.596f, 0.735f, 0.89f}, vec3{0.011f, 0.012f, 0.012f});

    auto burner = [&](float bx, float bz)
    {
        m.st = S(0x2A2B2D, M_METAL, 0.50f, 0.0f, 0.50f);
        m.cyl(vec3{bx, 0.92f, bz}, vec3{bx, 0.926f, bz}, 0.075f, 0.075f, 10, true);
        m.st = S(0x151617, M_PLAIN, 0.55f);
        m.cyl(vec3{bx, 0.926f, bz}, vec3{bx, 0.940f, bz}, 0.042f, 0.042f, 10, true);
        m.st = S(0x1B1B1C, M_METAL, 0.60f, 0.0f, 0.40f);
        m.box(vec3{bx - 0.111f, 0.954f, bz}, vec3{0.009f, 0.006f, 0.120f});
        m.box(vec3{bx + 0.111f, 0.954f, bz}, vec3{0.009f, 0.006f, 0.120f});
        m.box(vec3{bx, 0.954f, bz - 0.111f}, vec3{0.102f, 0.006f, 0.009f});
        m.box(vec3{bx, 0.954f, bz + 0.111f}, vec3{0.102f, 0.006f, 0.009f});
        m.box(vec3{bx - 0.111f, 0.934f, bz - 0.104f}, vec3{0.009f, 0.014f, 0.010f});
        m.box(vec3{bx - 0.111f, 0.934f, bz + 0.104f}, vec3{0.009f, 0.014f, 0.010f});
        m.box(vec3{bx + 0.111f, 0.934f, bz - 0.104f}, vec3{0.009f, 0.014f, 0.010f});
        m.box(vec3{bx + 0.111f, 0.934f, bz + 0.104f}, vec3{0.009f, 0.014f, 0.010f});
    };
    burner(0.17f, 0.44f);
    burner(0.17f, 0.82f);
    burner(0.42f, 0.44f);
    burner(0.42f, 0.82f);

    m.st = S(0xA8322A, M_CARPAINT, 0.50f, 0.0f, 0.20f);
    m.cyl(vec3{0.17f, 0.96f, 0.44f}, vec3{0.17f, 1.07f, 0.44f}, 0.105f, 0.092f, 12, true);
    m.st = S(0xB9BDC2, M_METAL, 0.45f, 0.0f, 0.80f);
    m.cyl(vec3{0.17f, 1.07f, 0.44f}, vec3{0.17f, 1.09f, 0.44f}, 0.075f, 0.045f, 12, true);
    m.cyl(vec3{0.17f, 1.09f, 0.44f}, vec3{0.17f, 1.11f, 0.44f}, 0.022f, 0.022f, 8, true);
    m.st = S(0xA8322A, M_CARPAINT, 0.50f, 0.0f, 0.20f);
    m.cyl(vec3{0.255f, 1.02f, 0.44f}, vec3{0.315f, 1.08f, 0.44f}, 0.026f, 0.012f, 10, true);
    m.st = S(0x1A1B1C, M_RUBBER, 0.60f);
    const std::vector<vec3> khandle = {
        vec3{0.17f, 1.05f, 0.348f}, vec3{0.17f, 1.14f, 0.36f},
        vec3{0.17f, 1.18f, 0.44f}, vec3{0.17f, 1.14f, 0.52f},
        vec3{0.17f, 1.05f, 0.532f}
    };
    m.tube(khandle, 0.011f, 8);

    m.st = S(0xB4B8BD, M_METAL, 0.45f, 0.0f, 0.80f);
    m.box(vec3{0.18f, 1.69f, 0.63f}, vec3{0.18f, 0.19f, 0.36f});
    const float dfx = 0.3725f;
    m.box(vec3{dfx, 1.69f, 0.3025f}, vec3{0.0125f, 0.15f, 0.0175f});
    m.box(vec3{dfx, 1.69f, 0.7625f}, vec3{0.0125f, 0.15f, 0.0175f});
    m.box(vec3{dfx, 1.8225f, 0.5325f}, vec3{0.0125f, 0.0175f, 0.2125f});
    m.box(vec3{dfx, 1.5575f, 0.5325f}, vec3{0.0125f, 0.0175f, 0.2125f});
    m.st = S(0x0C1013, M_PLAIN, 0.12f, 0.0f, 0.0f);
    m.box(vec3{0.37f, 1.69f, 0.5325f}, vec3{0.010f, 0.115f, 0.2125f});

    m.st = S(0x18191B, M_PLAIN, 0.50f);
    m.box(vec3{0.3725f, 1.69f, 0.880f}, vec3{0.0125f, 0.15f, 0.095f});
    m.st = S(0x0D1316, M_PLAIN, 0.12f, 0.0f, 0.0f);
    m.box(vec3{0.386f, 1.775f, 0.8775f}, vec3{0.0015f, 0.025f, 0.0775f});
    m.st = S(0x57C98B, M_PLAIN, 0.50f, 0.8f, 0.0f);
    m.box(vec3{0.3875f, 1.775f, 0.835f}, vec3{0.0010f, 0.007f, 0.010f});
    m.box(vec3{0.3875f, 1.775f, 0.875f}, vec3{0.0010f, 0.007f, 0.010f});
    m.st = S(0xB9BDC1, M_PLAIN, 0.55f);
    for (int i = 0; i < 3; ++i)
    {
        const float by = 1.58f + i * 0.06f;
        m.box(vec3{0.387f, by, 0.840f}, vec3{0.002f, 0.014f, 0.022f});
        m.box(vec3{0.387f, by, 0.915f}, vec3{0.002f, 0.014f, 0.022f});
    }
    m.st = S(0xC6CBD0, M_METAL, 0.45f, 0.0f, 0.85f);
    m.cyl(vec3{0.409f, 1.58f, 0.755f}, vec3{0.409f, 1.80f, 0.755f}, 0.010f, 0.010f, 8, true);
    m.box(vec3{0.397f, 1.594f, 0.755f}, vec3{0.012f, 0.010f, 0.009f});
    m.box(vec3{0.397f, 1.786f, 0.755f}, vec3{0.012f, 0.010f, 0.009f});
    m.st = S(0x2B2C2E, M_METAL, 0.50f, 0.0f, 0.50f);
    m.box(vec3{0.20f, 1.494f, 0.63f}, vec3{0.16f, 0.006f, 0.33f});

    m.st = S(0xB9BDC2, M_METAL, 0.45f, 0.0f, 0.80f);
    m.roundBox(vec3{0.16f, 1.007f, 1.17f}, vec3{0.075f, 0.075f, 0.115f}, 0.018f);
    m.st = S(0x1E1F21, M_RUBBER, 0.70f);
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j)
        {
            const float tx = (i == 0) ? 0.105f : 0.215f;
            const float tz = (j == 0) ? 1.075f : 1.265f;
            m.box(vec3{tx, 0.926f, tz}, vec3{0.012f, 0.006f, 0.012f});
        }
    m.st = S(0x151617, M_PLAIN, 0.50f);
    m.box(vec3{0.135f, 1.083f, 1.17f}, vec3{0.013f, 0.004f, 0.095f});
    m.box(vec3{0.185f, 1.083f, 1.17f}, vec3{0.013f, 0.004f, 0.095f});
    m.box(vec3{0.2365f, 1.0125f, 1.222f}, vec3{0.0015f, 0.0375f, 0.007f});
    m.box(vec3{0.249f, 1.022f, 1.222f}, vec3{0.011f, 0.012f, 0.014f});
    m.box(vec3{0.2365f, 0.945f, 1.17f}, vec3{0.0015f, 0.008f, 0.090f});

    for (int i = 0; i < 5; ++i)
    {
        m.st = S((i == 4) ? 0xE1E7E9 : 0xEFEBE1, M_STONE, 0.50f);
        const float px = 0.45f + r.r(-0.003f, 0.003f);
        const float pz = 1.20f + r.r(-0.003f, 0.003f);
        const float pr = 0.112f + r.r(-0.004f, 0.004f);
        const float yb = 0.92f + i * 0.011f;
        m.cyl(vec3{px, yb, pz}, vec3{px, yb + 0.011f, pz}, pr, pr, 14, true);
    }

    auto bottle = [&](float bx, float bz, float bh, float br, int col, int lcol)
    {
        m.st = S(col, M_PLAIN, 0.24f, 0.0f, 0.0f);
        m.cyl(vec3{bx, 0.92f, bz}, vec3{bx, 0.92f + bh * 0.62f, bz}, br, br, 10, true);
        m.cyl(vec3{bx, 0.92f + bh * 0.62f, bz}, vec3{bx, 0.92f + bh * 0.83f, bz}, br, br * 0.36f, 10, true);
        m.cyl(vec3{bx, 0.92f + bh * 0.83f, bz}, vec3{bx, 0.92f + bh * 0.96f, bz}, br * 0.36f, br * 0.36f, 8, true);
        m.st = S(0x2B2A28, M_METAL, 0.50f, 0.0f, 0.60f);
        m.cyl(vec3{bx, 0.92f + bh * 0.96f, bz}, vec3{bx, 0.92f + bh, bz}, br * 0.42f, br * 0.42f, 8, true);
        m.st = S(lcol, M_PLAIN, 0.62f);
        m.cyl(vec3{bx, 0.92f + bh * 0.10f, bz}, vec3{bx, 0.92f + bh * 0.36f, bz}, br + 0.0018f, br + 0.0018f, 10, false);
    };
    bottle(0.065f, -0.58f, 0.30f, 0.033f, 0x21402A, 0xE9E1C9);
    bottle(0.065f, -0.47f, 0.34f, 0.030f, 0x6E4215, 0xD8C48A);
    bottle(0.065f, -0.36f, 0.24f, 0.035f, 0x3B6E80, 0xF0EDE3);

    m.X = X0;
}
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

static void dsWorkbench(MB &m)
{
  if (NightMesh::append<grid_placed_dsWorkbench>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(7319);

    const auto matWood = S(0xa27444, M_WOOD, 0.72f);
    const auto matWoodDark = S(0x6b4526, M_WOOD, 0.80f);
    const auto matFrame = S(0x3d4348, M_METAL, 0.62f, 0.0f, 0.35f);
    const auto matSteel = S(0x9aa1a7, M_METAL, 0.52f, 0.0f, 0.75f);
    const auto matSteelDark = S(0x33383d, M_METAL, 0.60f, 0.0f, 0.45f);
    const auto matChrome = S(0xc6ccd1, M_METAL, 0.28f, 0.0f, 0.90f);
    const auto matBlue = S(0x2d5b7e, M_CARPAINT, 0.52f, 0.0f, 0.25f);
    const auto matRed = S(0x9d3028, M_CARPAINT, 0.52f, 0.0f, 0.20f);
    const auto matGreen = S(0x2c6350, M_CARPAINT, 0.55f, 0.0f, 0.20f);
    const auto matYellow = S(0xd1a81f, M_CARPAINT, 0.55f, 0.0f, 0.10f);
    const auto matRubber = S(0x27292b, M_RUBBER, 0.90f);
    const auto matRubberRed = S(0x7e2d25, M_RUBBER, 0.86f);
    const auto matClothRed = S(0xa44a3d, M_CLOTH, 0.94f);
    const auto matClothLight = S(0xc0b59c, M_CLOTH, 0.95f);
    const auto matBoard = S(0xbfae8a, M_PLAIN, 0.86f);
    const auto matHole = S(0x2a2622, M_PLAIN, 0.92f);
    const auto matSil = S(0x22262a, M_PLAIN, 0.90f);
    const auto matGlass = S(0xa9cfcb, M_PLAIN, 0.12f, 0.05f, 0.0f);
    const auto matVial = S(0x86b866, M_PLAIN, 0.15f);
    const auto matBrass = S(0xb17a36, M_METAL, 0.50f, 0.0f, 0.65f);
    const auto matCream = S(0xdcd0b0, M_PLAIN, 0.82f);
    const auto matBulb = S(0xfff0c6, M_PLAIN, 0.45f, 1.3f);
    const auto matOil = S(0x40362a, M_PLAIN, 0.85f);

    auto at = [&](vec3 p) { m.X = X0 * mTrans(p); };
    auto atR = [&](vec3 p, vec3 ax, float a) { m.X = X0 * mTrans(p) * mQuat(qaxis(ax, a)); };
    auto qx = [&](float x, float y0, float y1, float z0, float z1) {
        m.quad(vec3{x, y0, z1}, vec3{x, y0, z0}, vec3{x, y1, z0}, vec3{x, y1, z1});
    };

    m.X = X0;
    m.st = matBoard;
    m.bbox(vec3{0.018f, 0.90f, -1.18f}, vec3{0.032f, 2.06f, 1.18f});
    m.st = matHole;
    for (int iy = 0; iy < 8; ++iy) {
        float y = 1.005f + 0.135f * (float)iy;
        for (int iz = 0; iz < 17; ++iz) {
            float z = -1.08f + 0.135f * (float)iz;
            qx(0.0327f, y - 0.0065f, y + 0.0065f, z - 0.0065f, z + 0.0065f);
        }
    }

    m.st = matFrame;
    m.bbox(vec3{0.010f, 0.0f, -1.195f}, vec3{0.060f, 2.06f, -1.135f});
    m.bbox(vec3{0.010f, 0.0f, 1.135f}, vec3{0.060f, 2.06f, 1.195f});
    m.bbox(vec3{0.012f, 2.06f, -1.20f}, vec3{0.058f, 2.10f, 1.20f});

    m.st = matWoodDark;
    m.bbox(vec3{0.032f, 0.900f, -1.18f}, vec3{0.066f, 0.926f, 1.18f});
    m.bbox(vec3{0.020f, 0.22f, -1.14f}, vec3{0.046f, 0.846f, 1.14f});

    m.st = matWood;
    m.bbox(vec3{0.040f, 0.846f, -1.20f}, vec3{0.742f, 0.900f, 1.20f});

    m.st = matWoodDark;
    m.bbox(vec3{0.660f, 0.790f, -1.16f}, vec3{0.705f, 0.846f, 1.16f});

    m.st = matFrame;
    m.bbox(vec3{0.655f, 0.0f, -1.150f}, vec3{0.715f, 0.846f, -1.090f});
    m.bbox(vec3{0.655f, 0.0f, 1.090f}, vec3{0.715f, 0.846f, 1.150f});
    m.bbox(vec3{0.060f, 0.0f, -1.150f}, vec3{0.120f, 0.846f, -1.090f});
    m.bbox(vec3{0.060f, 0.0f, 1.090f}, vec3{0.120f, 0.846f, 1.150f});
    m.bbox(vec3{0.080f, 0.180f, -1.12f}, vec3{0.105f, 0.220f, 1.12f});
    m.bbox(vec3{0.120f, 0.200f, -1.085f}, vec3{0.660f, 0.245f, -1.025f});
    m.bbox(vec3{0.120f, 0.200f, 0.035f}, vec3{0.660f, 0.245f, 0.095f});

    m.st = matWoodDark;
    m.bbox(vec3{0.125f, 0.245f, -1.090f}, vec3{0.655f, 0.280f, 0.100f});
    m.bbox(vec3{0.650f, 0.280f, -1.090f}, vec3{0.672f, 0.315f, 0.100f});

    m.st = matRed;
    m.box(vec3{0.390f, 0.355f, -0.550f}, vec3{0.130f, 0.075f, 0.190f});
    m.box(vec3{0.390f, 0.442f, -0.550f}, vec3{0.135f, 0.018f, 0.195f});
    m.st = matSteel;
    m.box(vec3{0.390f, 0.475f, -0.550f}, vec3{0.012f, 0.008f, 0.075f});
    m.box(vec3{0.390f, 0.462f, -0.630f}, vec3{0.012f, 0.012f, 0.012f});
    m.box(vec3{0.390f, 0.462f, -0.470f}, vec3{0.012f, 0.012f, 0.012f});
    m.box(vec3{0.530f, 0.450f, -0.620f}, vec3{0.006f, 0.022f, 0.012f});
    m.box(vec3{0.530f, 0.450f, -0.480f}, vec3{0.006f, 0.022f, 0.012f});

    at(vec3{0.48f, 0.90f, -0.70f});
    m.st = matBlue;
    m.box(vec3{0.0f, 0.012f, 0.0f}, vec3{0.115f, 0.012f, 0.105f});
    m.st = matSteel;
    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            m.cyl(vec3{0.09f * sx, 0.024f, 0.082f * sz}, vec3{0.09f * sx, 0.041f, 0.082f * sz}, 0.011f, 0.011f, 6, true);
        }
    }
    m.st = matBlue;
    m.cyl(vec3{0.0f, 0.024f, 0.0f}, vec3{0.0f, 0.058f, 0.0f}, 0.088f, 0.086f, 12, true);
    m.box(vec3{-0.025f, 0.105f, 0.0f}, vec3{0.075f, 0.055f, 0.058f});
    m.box(vec3{-0.072f, 0.185f, 0.0f}, vec3{0.028f, 0.075f, 0.080f});
    m.box(vec3{0.060f, 0.185f, 0.0f}, vec3{0.028f, 0.075f, 0.080f});
    m.box(vec3{0.030f, 0.135f, 0.0f}, vec3{0.100f, 0.032f, 0.040f});
    m.box(vec3{-0.108f, 0.190f, 0.0f}, vec3{0.022f, 0.018f, 0.055f});
    m.st = matSteel;
    m.box(vec3{-0.040f, 0.185f, 0.0f}, vec3{0.004f, 0.062f, 0.062f});
    m.box(vec3{0.028f, 0.185f, 0.0f}, vec3{0.004f, 0.062f, 0.062f});
    m.cyl(vec3{0.088f, 0.155f, 0.0f}, vec3{0.112f, 0.155f, 0.0f}, 0.033f, 0.030f, 10, true);
    m.cyl(vec3{0.112f, 0.155f, 0.0f}, vec3{0.225f, 0.155f, 0.0f}, 0.017f, 0.017f, 8, true);
    m.cyl(vec3{0.220f, 0.155f, 0.0f}, vec3{0.242f, 0.155f, 0.0f}, 0.024f, 0.024f, 8, true);
    m.st = matSteelDark;
    m.cyl(vec3{0.233f, 0.155f, -0.115f}, vec3{0.233f, 0.155f, 0.115f}, 0.010f, 0.010f, 8, true);
    m.st = matSteel;
    m.ball(vec3{0.233f, 0.155f, -0.115f}, vec3{0.018f, 0.018f, 0.018f}, 7, 4);
    m.ball(vec3{0.233f, 0.155f, 0.115f}, vec3{0.018f, 0.018f, 0.018f}, 7, 4);

    m.X = X0;
    m.st = matRed;
    m.box(vec3{0.405f, 0.400f, 0.520f}, vec3{0.260f, 0.300f, 0.340f});
    m.st = matRubber;
    m.box(vec3{0.405f, 0.702f, 0.520f}, vec3{0.243f, 0.004f, 0.323f});
    m.st = matRed;
    m.box(vec3{0.656f, 0.7175f, 0.520f}, vec3{0.009f, 0.0175f, 0.340f});
    m.box(vec3{0.154f, 0.7175f, 0.520f}, vec3{0.009f, 0.0175f, 0.340f});
    m.box(vec3{0.405f, 0.7175f, 0.851f}, vec3{0.251f, 0.0175f, 0.009f});
    m.box(vec3{0.405f, 0.7175f, 0.189f}, vec3{0.251f, 0.0175f, 0.009f});

    const float dy0[4] = {0.118f, 0.284f, 0.452f, 0.588f};
    const float dh[4] = {0.152f, 0.154f, 0.120f, 0.100f};
    for (int i = 0; i < 4; ++i) {
        float yc = dy0[i] + dh[i] * 0.5f;
        m.st = matRed;
        m.box(vec3{0.6735f, yc, 0.520f}, vec3{0.0085f, dh[i] * 0.5f, 0.320f});
        float hy = dy0[i] + dh[i] - 0.025f;
        m.st = matSteel;
        m.box(vec3{0.705f, hy, 0.520f}, vec3{0.008f, 0.007f, 0.150f});
        m.box(vec3{0.691f, hy, 0.395f}, vec3{0.008f, 0.007f, 0.007f});
        m.box(vec3{0.691f, hy, 0.645f}, vec3{0.008f, 0.007f, 0.007f});
    }
    m.st = matSteelDark;
    m.cyl(vec3{0.682f, 0.606f, 0.520f}, vec3{0.696f, 0.606f, 0.520f}, 0.013f, 0.013f, 8, true);

    m.st = matSteel;
    m.cyl(vec3{0.260f, 0.640f, 0.895f}, vec3{0.600f, 0.640f, 0.895f}, 0.012f, 0.012f, 8, true);
    m.box(vec3{0.280f, 0.640f, 0.880f}, vec3{0.010f, 0.010f, 0.025f});
    m.box(vec3{0.580f, 0.640f, 0.880f}, vec3{0.010f, 0.010f, 0.025f});

    for (int ix = 0; ix < 2; ++ix) {
        for (int iz = 0; iz < 2; ++iz) {
            float px = ix ? 0.590f : 0.220f;
            float pz = iz ? 0.780f : 0.260f;
            m.st = matRubber;
            m.cyl(vec3{px, 0.036f, pz - 0.016f}, vec3{px, 0.036f, pz + 0.016f}, 0.036f, 0.036f, 8, true);
            m.st = matFrame;
            m.box(vec3{px, 0.082f, pz}, vec3{0.024f, 0.018f, 0.028f});
            m.box(vec3{px, 0.103f, pz}, vec3{0.032f, 0.006f, 0.032f});
        }
    }

    at(vec3{0.34f, 0.90f, 0.78f});
    m.st = matGreen;
    m.box(vec3{0.0f, 0.014f, 0.0f}, vec3{0.150f, 0.014f, 0.160f});
    m.st = matSteel;
    m.cyl(vec3{0.11f, 0.028f, 0.13f}, vec3{0.11f, 0.042f, 0.13f}, 0.010f, 0.010f, 6, true);
    m.cyl(vec3{0.11f, 0.028f, -0.13f}, vec3{0.11f, 0.040f, -0.13f}, 0.010f, 0.010f, 6, true);
    m.st = matGreen;
    m.cyl(vec3{-0.05f, 0.028f, 0.0f}, vec3{-0.05f, 0.065f, 0.0f}, 0.044f, 0.042f, 10, true);
    m.st = matSteel;
    m.cyl(vec3{-0.05f, 0.028f, 0.0f}, vec3{-0.05f, 0.600f, 0.0f}, 0.030f, 0.030f, 12, true);
    m.st = matSteelDark;
    m.box(vec3{-0.017f, 0.340f, 0.0f}, vec3{0.004f, 0.250f, 0.012f});
    m.st = matGreen;
    m.cyl(vec3{-0.05f, 0.260f, 0.0f}, vec3{-0.05f, 0.300f, 0.0f}, 0.042f, 0.042f, 12, true);
    m.box(vec3{-0.005f, 0.285f, 0.0f}, vec3{0.045f, 0.020f, 0.040f});
    m.box(vec3{0.035f, 0.315f, 0.0f}, vec3{0.115f, 0.014f, 0.130f});
    m.st = matSteel;
    m.box(vec3{0.035f, 0.333f, 0.0f}, vec3{0.100f, 0.004f, 0.115f});
    m.st = matHole;
    m.box(vec3{0.035f, 0.338f, 0.040f}, vec3{0.095f, 0.001f, 0.006f});
    m.box(vec3{0.035f, 0.338f, -0.040f}, vec3{0.095f, 0.001f, 0.006f});
    m.st = matSteel;
    m.cyl(vec3{-0.02f, 0.280f, 0.045f}, vec3{-0.02f, 0.280f, 0.072f}, 0.012f, 0.012f, 6, true);
    m.box(vec3{0.008f, 0.280f, 0.062f}, vec3{0.030f, 0.010f, 0.010f});
    m.st = matRubber;
    m.cyl(vec3{0.036f, 0.247f, 0.062f}, vec3{0.036f, 0.287f, 0.062f}, 0.011f, 0.010f, 6, true);
    m.st = matGreen;
    m.box(vec3{0.020f, 0.585f, 0.0f}, vec3{0.115f, 0.060f, 0.062f});
    m.box(vec3{0.020f, 0.665f, 0.0f}, vec3{0.085f, 0.022f, 0.052f});
    m.st = matSteelDark;
    m.cyl(vec3{-0.200f, 0.590f, 0.0f}, vec3{-0.085f, 0.590f, 0.0f}, 0.056f, 0.056f, 12, true);
    m.cyl(vec3{-0.165f, 0.590f, 0.0f}, vec3{-0.150f, 0.590f, 0.0f}, 0.059f, 0.059f, 12, false);
    m.cyl(vec3{-0.125f, 0.590f, 0.0f}, vec3{-0.110f, 0.590f, 0.0f}, 0.059f, 0.059f, 12, false);
    m.cyl(vec3{0.055f, 0.575f, 0.062f}, vec3{0.055f, 0.575f, 0.098f}, 0.022f, 0.022f, 10, true);
    for (int i = 0; i < 3; ++i) {
        float a = 0.6f + (float)i * (2.0f * PI / 3.0f);
        float dx = std::cos(a);
        float dy = std::sin(a);
        vec3 p0{0.055f, 0.575f, 0.080f};
        vec3 p1{0.055f + dx * 0.080f, 0.575f + dy * 0.080f, 0.080f};
        m.st = matSteel;
        m.cyl(p0, p1, 0.006f, 0.006f, 6, true);
        m.st = matRubberRed;
        m.cyl(vec3{p1.x, p1.y, 0.070f}, vec3{p1.x, p1.y, 0.092f}, 0.015f, 0.015f, 8, true);
    }
    m.st = matSteel;
    m.cyl(vec3{0.095f, 0.500f, 0.0f}, vec3{0.095f, 0.560f, 0.0f}, 0.024f, 0.024f, 8, true);
    m.st = matSteelDark;
    m.cyl(vec3{0.095f, 0.435f, 0.0f}, vec3{0.095f, 0.500f, 0.0f}, 0.024f, 0.032f, 10, true);
    m.st = matSteel;
    m.cyl(vec3{0.095f, 0.345f, 0.0f}, vec3{0.095f, 0.440f, 0.0f}, 0.007f, 0.007f, 6, true);
    m.st = matSteelDark;
    m.box(vec3{0.138f, 0.605f, 0.0f}, vec3{0.012f, 0.022f, 0.018f});
    m.st = matGreen;
    m.box(vec3{0.152f, 0.605f, 0.0f}, vec3{0.003f, 0.010f, 0.008f});

    m.X = X0;
    float jx = 0.145f;
    m.st = matGlass;
    m.cyl(vec3{jx, 0.900f, -0.100f}, vec3{jx, 0.985f, -0.100f}, 0.060f, 0.058f, 12, false);
    m.cyl(vec3{jx, 0.900f, -0.100f}, vec3{jx, 0.906f, -0.100f}, 0.060f, 0.060f, 12, true);
    m.st = matSteelDark;
    m.cyl(vec3{jx, 0.906f, -0.100f}, vec3{jx, 0.968f, -0.100f}, 0.052f, 0.050f, 10, true);
    m.st = matCream;
    qx(jx + 0.0590f, 0.925f, 0.965f, -0.126f, -0.074f);
    for (int i = 0; i < 3; ++i) {
        float sz = -0.125f + 0.025f * (float)i;
        vec3 p{jx + rng.r(-0.020f, 0.020f), 0.962f + rng.r(0.0f, 0.010f), sz};
        vec3 ax = norm(vec3{rng.r(-0.5f, 0.5f), 0.2f, rng.r(-0.4f, 0.4f)});
        atR(p, ax, rng.r(0.15f, 0.65f));
        m.st = (i == 1) ? matBrass : matSteel;
        m.cyl(vec3{0.0f, -0.022f, 0.0f}, vec3{0.0f, 0.022f, 0.0f}, 0.0045f, 0.0045f, 5, true);
        m.cyl(vec3{0.0f, 0.022f, 0.0f}, vec3{0.0f, 0.030f, 0.0f}, 0.009f, 0.009f, 6, true);
    }

    m.X = X0;
    m.st = matGlass;
    m.cyl(vec3{jx, 0.900f, 0.070f}, vec3{jx, 0.972f, 0.070f}, 0.054f, 0.052f, 12, false);
    m.cyl(vec3{jx, 0.900f, 0.070f}, vec3{jx, 0.905f, 0.070f}, 0.054f, 0.054f, 12, true);
    m.st = matSteelDark;
    m.cyl(vec3{jx, 0.905f, 0.070f}, vec3{jx, 0.955f, 0.070f}, 0.046f, 0.044f, 10, true);
    m.st = matCream;
    qx(jx + 0.0525f, 0.922f, 0.958f, 0.044f, 0.096f);
    for (int i = 0; i < 2; ++i) {
        float sz = 0.045f + 0.050f * (float)i;
        vec3 p{jx + rng.r(-0.015f, 0.015f), 0.950f + rng.r(0.0f, 0.006f), sz};
        vec3 ax = norm(vec3{rng.r(-0.4f, 0.4f), 0.3f, rng.r(-0.4f, 0.4f)});
        atR(p, ax, rng.r(0.10f, 0.50f));
        m.st = (i == 0) ? matSteel : matBrass;
        m.cyl(vec3{0.0f, -0.020f, 0.0f}, vec3{0.0f, 0.020f, 0.0f}, 0.0042f, 0.0042f, 5, true);
        m.cyl(vec3{0.0f, 0.020f, 0.0f}, vec3{0.0f, 0.027f, 0.0f}, 0.0085f, 0.0085f, 6, true);
    }

    m.X = X0;
    m.st = matGlass;
    m.cyl(vec3{jx, 0.900f, 0.235f}, vec3{jx, 1.010f, 0.235f}, 0.062f, 0.060f, 12, false);
    m.cyl(vec3{jx, 0.900f, 0.235f}, vec3{jx, 0.907f, 0.235f}, 0.062f, 0.062f, 12, true);
    m.st = matSteel;
    m.cyl(vec3{jx, 1.010f, 0.235f}, vec3{jx, 1.034f, 0.235f}, 0.064f, 0.062f, 12, true);
    m.cyl(vec3{jx, 1.034f, 0.235f}, vec3{jx, 1.050f, 0.235f}, 0.018f, 0.015f, 8, true);
    m.st = matCream;
    qx(jx + 0.0605f, 0.925f, 0.965f, 0.209f, 0.261f);

    m.st = matSteel;
    m.box(vec3{0.530f, 0.906f, -0.350f}, vec3{0.115f, 0.006f, 0.165f});
    m.box(vec3{0.641f, 0.916f, -0.350f}, vec3{0.006f, 0.014f, 0.165f});
    m.box(vec3{0.419f, 0.916f, -0.350f}, vec3{0.006f, 0.014f, 0.165f});
    m.box(vec3{0.530f, 0.916f, -0.512f}, vec3{0.115f, 0.014f, 0.006f});
    m.box(vec3{0.530f, 0.916f, -0.188f}, vec3{0.115f, 0.014f, 0.006f});

    at(vec3{0.54f, 0.912f, -0.415f});
    m.st = matRed;
    m.cyl(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0f, 0.014f, 0.0f}, 0.066f, 0.064f, 12, false);
    m.cyl(vec3{0.0f, 0.010f, 0.0f}, vec3{0.0f, 0.115f, 0.0f}, 0.062f, 0.036f, 12, true);
    m.cyl(vec3{0.0f, 0.115f, 0.0f}, vec3{0.0f, 0.140f, 0.0f}, 0.022f, 0.020f, 8, true);
    m.st = matBrass;
    m.cyl(vec3{0.0f, 0.140f, 0.0f}, vec3{0.075f, 0.210f, 0.015f}, 0.011f, 0.006f, 8, true);
    m.cyl(vec3{0.075f, 0.210f, 0.015f}, vec3{0.155f, 0.245f, 0.035f}, 0.006f, 0.003f, 8, true);
    std::vector<vec3> hp;
    hp.push_back(vec3{-0.048f, 0.030f, 0.0f});
    hp.push_back(vec3{-0.100f, 0.060f, 0.015f});
    hp.push_back(vec3{-0.092f, 0.108f, 0.015f});
    hp.push_back(vec3{-0.020f, 0.122f, 0.0f});
    m.tube(hp, 0.007f, 5);

    at(vec3{0.50f, 0.912f, -0.275f});
    m.st = matBrass;
    m.cyl(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0f, 0.012f, 0.0f}, 0.049f, 0.048f, 10, false);
    m.cyl(vec3{0.0f, 0.008f, 0.0f}, vec3{0.0f, 0.092f, 0.0f}, 0.046f, 0.028f, 10, true);
    m.cyl(vec3{0.0f, 0.092f, 0.0f}, vec3{0.0f, 0.112f, 0.0f}, 0.018f, 0.016f, 8, true);
    m.st = matSteel;
    m.cyl(vec3{0.0f, 0.112f, 0.0f}, vec3{0.062f, 0.168f, 0.012f}, 0.009f, 0.005f, 6, true);
    m.cyl(vec3{0.062f, 0.168f, 0.012f}, vec3{0.128f, 0.200f, 0.026f}, 0.005f, 0.0025f, 6, true);
    std::vector<vec3> hp2;
    hp2.push_back(vec3{-0.038f, 0.025f, 0.0f});
    hp2.push_back(vec3{-0.080f, 0.050f, 0.012f});
    hp2.push_back(vec3{-0.074f, 0.090f, 0.012f});
    hp2.push_back(vec3{-0.018f, 0.098f, 0.0f});
    m.tube(hp2, 0.006f, 5);

    m.X = X0;
    m.st = matClothLight;
    vec3 grid[7][5];
    for (int it = 0; it < 7; ++it) {
        for (int is = 0; is < 5; ++is) {
            float u = (float)is / 4.0f;
            float z = 0.10f + 0.20f * u;
            float vz = 0.012f * std::sin(u * 6.0f + 1.0f);
            float x, y;
            if (it == 0) { x = 0.600f; y = 0.9030f + vz; }
            else if (it == 1) { x = 0.672f; y = 0.9040f + vz; }
            else if (it == 2) { x = 0.735f; y = 0.9035f + vz; }
            else if (it == 3) { x = 0.7445f; y = 0.8950f; }
            else if (it == 4) { x = 0.7470f; y = 0.8600f - 0.006f * std::sin(u * 7.0f); }
            else if (it == 5) { x = 0.7470f; y = 0.8000f - 0.010f * std::sin(u * 7.0f + 0.8f); }
            else { x = 0.7475f; y = 0.7300f - 0.018f * std::sin(u * 6.0f + 0.3f); }
            float wav = 0.0022f * std::sin(u * 9.5f + (float)it * 1.15f);
            if (it >= 3) x = clampf(x + wav, 0.7445f, 0.7495f);
            z += 0.008f * std::sin((float)it * 1.3f + u * 3.0f) * (it >= 3 ? 1.6f : 0.5f);
            grid[it][is] = vec3{x, y, z};
        }
    }
    for (int it = 0; it < 6; ++it) {
        for (int is = 0; is < 4; ++is) {
            vec3 a = grid[it][is];
            vec3 b = grid[it][is + 1];
            vec3 c = grid[it + 1][is + 1];
            vec3 d = grid[it + 1][is];
            m.quad(a, b, c, d);
            m.quad(d, c, b, a);
        }
    }

    m.st = matClothRed;
    m.box(vec3{0.505f, 0.906f, 0.350f}, vec3{0.085f, 0.006f, 0.075f});
    m.ball(vec3{0.495f, 0.930f, 0.335f}, vec3{0.085f, 0.030f, 0.072f}, 8, 5);
    m.ball(vec3{0.535f, 0.946f, 0.370f}, vec3{0.068f, 0.028f, 0.062f}, 8, 5);

    m.st = matSteelDark;
    m.cyl(vec3{0.150f, 0.900f, 0.440f}, vec3{0.150f, 0.924f, 0.440f}, 0.072f, 0.066f, 12, true);
    m.st = matSteel;
    m.cyl(vec3{0.150f, 0.924f, 0.440f}, vec3{0.150f, 0.985f, 0.440f}, 0.020f, 0.018f, 8, true);
    m.st = matSteelDark;
    m.cyl(vec3{0.150f, 0.985f, 0.412f}, vec3{0.150f, 0.985f, 0.468f}, 0.028f, 0.028f, 10, true);
    vec3 P0{0.150f, 0.985f, 0.440f};
    vec3 P1{0.185f, 1.300f, 0.395f};
    vec3 P2{0.400f, 1.455f, 0.330f};
    m.st = matSteelDark;
    m.cyl(P0, P1, 0.013f, 0.012f, 8, true);
    m.cyl(P1, P2, 0.012f, 0.011f, 8, true);
    vec3 ua = norm(P1 - P0);
    vec3 va = norm(cross(ua, vec3{0.0f, 0.0f, 1.0f}));
    vec3 wa = cross(ua, va);
    std::vector<vec3> sp;
    for (int i = 0; i < 9; ++i) {
        float t = 0.26f + 0.50f * (float)i / 8.0f;
        float th = (float)i * (TAU * 2.0f / 8.0f) + 0.5f;
        vec3 c = lerp(P0, P1, t);
        sp.push_back(c + va * (0.022f * std::cos(th)) + wa * (0.022f * std::sin(th)));
    }
    m.st = matSteel;
    m.tube(sp, 0.0035f, 4);
    m.st = matSteelDark;
    m.cyl(vec3{P1.x, P1.y, P1.z - 0.030f}, vec3{P1.x, P1.y, P1.z + 0.030f}, 0.028f, 0.028f, 10, true);
    m.cyl(vec3{P2.x, P2.y, P2.z - 0.028f}, vec3{P2.x, P2.y, P2.z + 0.028f}, 0.024f, 0.024f, 10, true);
    vec3 A{0.435f, 1.395f, 0.325f};
    vec3 B{0.475f, 1.285f, 0.310f};
    vec3 ax = norm(B - A);
    m.cyl(P2, A, 0.012f, 0.012f, 8, true);
    m.st = matRed;
    m.cyl(A, B, 0.024f, 0.098f, 14, false);
    m.st = matBrass;
    m.cyl(B - ax * 0.010f, B + ax * 0.002f, 0.101f, 0.098f, 14, false);
    m.st = matCream;
    m.cyl(B - ax * 0.004f, A - ax * 0.002f, 0.094f, 0.021f, 14, false);
    m.st = matSteelDark;
    m.cyl(A - ax * 0.010f, A + ax * 0.045f, 0.020f, 0.018f, 8, true);
    m.st = matBulb;
    m.ball(B - ax * 0.055f, vec3{0.034f, 0.036f, 0.034f}, 10, 6);

    m.st = matCream;
    m.box(vec3{0.045f, 1.060f, 0.500f}, vec3{0.013f, 0.040f, 0.030f});
    m.st = matHole;
    qx(0.0584f, 1.046f, 1.074f, 0.482f, 0.496f);
    qx(0.0584f, 1.046f, 1.074f, 0.504f, 0.518f);
    m.st = matRubber;
    m.box(vec3{0.063f, 1.060f, 0.489f}, vec3{0.006f, 0.018f, 0.010f});
    m.box(vec3{0.063f, 1.060f, 0.511f}, vec3{0.006f, 0.018f, 0.010f});
    std::vector<vec3> cord1;
    cord1.push_back(vec3{0.145f, 0.975f, 0.462f});
    cord1.push_back(vec3{0.090f, 0.975f, 0.480f});
    cord1.push_back(vec3{0.060f, 1.020f, 0.489f});
    cord1.push_back(vec3{0.058f, 1.060f, 0.489f});
    m.tube(cord1, 0.005f, 5);
    std::vector<vec3> cord2;
    cord2.push_back(vec3{0.155f, 1.475f, 0.785f});
    cord2.push_back(vec3{0.105f, 1.400f, 0.800f});
    cord2.push_back(vec3{0.075f, 1.220f, 0.780f});
    cord2.push_back(vec3{0.060f, 1.095f, 0.600f});
    cord2.push_back(vec3{0.056f, 1.080f, 0.525f});
    cord2.push_back(vec3{0.058f, 1.060f, 0.511f});
    m.tube(cord2, 0.005f, 5);

    m.st = matOil;
    m.quad(vec3{0.700f, 0.9012f, -0.300f}, vec3{0.630f, 0.9012f, -0.300f}, vec3{0.630f, 0.9012f, -0.200f}, vec3{0.700f, 0.9012f, -0.200f});
    m.quad(vec3{0.570f, 0.9012f, -0.520f}, vec3{0.490f, 0.9012f, -0.520f}, vec3{0.500f, 0.9012f, -0.450f}, vec3{0.580f, 0.9012f, -0.460f});

    auto wrench = [&](float cy, float cz, float L, float ang, float rr) {
        atR(vec3{0.0f, cy, cz}, vec3{1.0f, 0.0f, 0.0f}, ang);
        m.st = matSil;
        qx(0.0334f, -L * 0.50f - 0.010f, L * 0.50f - 0.050f, -0.022f, 0.022f);
        float ry = L * 0.50f - 0.052f;
        qx(0.0334f, ry - rr - 0.007f, ry + rr + 0.007f, -rr - 0.008f, rr + 0.008f);
        qx(0.0334f, -L * 0.50f - 0.014f, -L * 0.50f + 0.085f, -0.034f, 0.034f);
        m.st = matChrome;
        float hy0 = -L * 0.50f + 0.050f;
        float hy1 = L * 0.50f - 0.080f;
        m.box(vec3{0.044f, (hy0 + hy1) * 0.5f, 0.0f}, vec3{0.007f, (hy1 - hy0) * 0.5f, 0.014f});
        m.cyl(vec3{0.035f, ry, 0.0f}, vec3{0.049f, ry, 0.0f}, rr, rr, 10, true);
        m.st = matHole;
        qx(0.0494f, ry - rr * 0.50f, ry + rr * 0.50f, -rr * 0.50f, rr * 0.50f);
        m.st = matChrome;
        float jy = -L * 0.50f;
        m.box(vec3{0.044f, jy + 0.063f, 0.0f}, vec3{0.007f, 0.020f, 0.026f});
        m.box(vec3{0.044f, jy + 0.027f, 0.018f}, vec3{0.007f, 0.025f, 0.008f});
        m.box(vec3{0.044f, jy + 0.027f, -0.018f}, vec3{0.007f, 0.025f, 0.008f});
    };
    float tilts[3] = {0.10f + rng.r(-0.03f, 0.03f), -0.05f + rng.r(-0.03f, 0.03f), 0.06f + rng.r(-0.03f, 0.03f)};
    wrench(1.540f, -1.05f, 0.36f, tilts[0], 0.037f);
    wrench(1.555f, -0.93f, 0.31f, tilts[1], 0.032f);
    wrench(1.545f, -0.81f, 0.26f, tilts[2], 0.028f);

    atR(vec3{0.0f, 1.62f, -0.60f}, vec3{1.0f, 0.0f, 0.0f}, rng.r(-0.04f, 0.04f));
    m.st = matSil;
    qx(0.0334f, -0.255f, 0.120f, -0.030f, 0.030f);
    qx(0.0334f, 0.115f, 0.210f, -0.105f, 0.120f);
    m.st = matWood;
    m.cyl(vec3{0.050f, -0.235f, 0.0f}, vec3{0.050f, 0.145f, 0.0f}, 0.017f, 0.015f, 8, true);
    m.st = matRubberRed;
    m.cyl(vec3{0.050f, -0.235f, 0.0f}, vec3{0.050f, -0.135f, 0.0f}, 0.019f, 0.019f, 8, true);
    m.st = matSteel;
    m.box(vec3{0.060f, 0.155f, 0.0f}, vec3{0.026f, 0.024f, 0.070f});
    m.cyl(vec3{0.060f, 0.155f, -0.070f}, vec3{0.060f, 0.155f, -0.098f}, 0.028f, 0.027f, 10, true);
    m.box(vec3{0.060f, 0.148f, 0.085f}, vec3{0.022f, 0.018f, 0.022f});
    m.box(vec3{0.060f, 0.130f, 0.100f}, vec3{0.018f, 0.012f, 0.014f});

    auto screwdriver = [&](float cy, float cz, float L, float ang, int style, bool flip) {
        atR(vec3{0.0f, cy, cz}, vec3{1.0f, 0.0f, 0.0f}, ang + (flip ? PI : 0.0f));
        m.st = matSil;
        qx(0.0334f, L * 0.50f - 0.115f, L * 0.50f + 0.018f, -0.026f, 0.026f);
        qx(0.0334f, -L * 0.50f + 0.020f, L * 0.50f - 0.100f, -0.014f, 0.014f);
        qx(0.0334f, -L * 0.50f - 0.008f, -L * 0.50f + 0.032f, -0.020f, 0.020f);
        float top = L * 0.50f;
        float bot = -L * 0.50f;
        if (style == 0) m.st = matRed;
        else if (style == 1) m.st = matYellow;
        else if (style == 2) m.st = matBlue;
        else m.st = matRubberRed;
        m.cyl(vec3{0.050f, top - 0.100f, 0.0f}, vec3{0.050f, top, 0.0f}, 0.016f, 0.018f, 8, true);
        m.st = matSteel;
        m.cyl(vec3{0.049f, bot + 0.020f, 0.0f}, vec3{0.049f, top - 0.095f, 0.0f}, 0.0048f, 0.0048f, 6, true);
        m.box(vec3{0.049f, bot + 0.013f, 0.0f}, vec3{0.003f, 0.016f, 0.007f});
    };
    screwdriver(1.640f, -0.44f, 0.26f, rng.r(-0.03f, 0.03f), 0, false);
    screwdriver(1.610f, -0.36f, 0.21f, 0.03f + rng.r(-0.03f, 0.03f), 1, false);
    screwdriver(1.670f, -0.28f, 0.30f, -0.02f + rng.r(-0.03f, 0.03f), 2, true);
    screwdriver(1.630f, -0.20f, 0.23f, 0.04f + rng.r(-0.03f, 0.03f), 3, false);

    auto pliers = [&](float cy, float cz, float ang) {
        atR(vec3{0.0f, cy, cz}, vec3{1.0f, 0.0f, 0.0f}, ang);
        m.st = matSil;
        qx(0.0334f, -0.175f, 0.050f, -0.050f, 0.050f);
        qx(0.0334f, 0.050f, 0.175f, -0.034f, 0.034f);
        m.st = matSteel;
        m.box(vec3{0.042f, 0.115f, 0.011f}, vec3{0.006f, 0.045f, 0.010f});
        m.box(vec3{0.042f, 0.115f, -0.011f}, vec3{0.006f, 0.045f, 0.010f});
        m.box(vec3{0.042f, 0.062f, 0.0f}, vec3{0.006f, 0.022f, 0.022f});
        m.cyl(vec3{0.034f, 0.055f, 0.0f}, vec3{0.050f, 0.055f, 0.0f}, 0.012f, 0.012f, 6, true);
        m.box(vec3{0.042f, -0.050f, -0.013f}, vec3{0.007f, 0.110f, 0.013f});
        m.box(vec3{0.042f, -0.050f, 0.013f}, vec3{0.007f, 0.110f, 0.013f});
        m.st = matRubberRed;
        m.box(vec3{0.042f, -0.110f, -0.013f}, vec3{0.009f, 0.050f, 0.015f});
        m.box(vec3{0.042f, -0.110f, 0.013f}, vec3{0.009f, 0.050f, 0.015f});
    };
    pliers(1.620f, -0.08f, 0.07f);
    pliers(1.590f, 0.05f, -0.08f);

    atR(vec3{0.0f, 1.93f, -0.78f}, vec3{1.0f, 0.0f, 0.0f}, rng.r(-0.02f, 0.02f));
    m.st = matSil;
    qx(0.0334f, 0.038f, 0.088f, -0.228f, 0.145f);
    qx(0.0334f, -0.078f, -0.028f, -0.228f, 0.175f);
    qx(0.0334f, -0.068f, 0.018f, 0.108f, 0.268f);
    m.st = matSteel;
    m.box(vec3{0.0435f, -0.045f, -0.015f}, vec3{0.0035f, 0.010f, 0.170f});
    m.st = matSteelDark;
    m.cyl(vec3{0.046f, 0.060f, -0.190f}, vec3{0.046f, 0.060f, 0.115f}, 0.010f, 0.010f, 6, true);
    m.cyl(vec3{0.046f, 0.060f, -0.190f}, vec3{0.046f, -0.045f, -0.190f}, 0.010f, 0.010f, 6, true);
    m.cyl(vec3{0.046f, 0.060f, 0.115f}, vec3{0.046f, -0.030f, 0.125f}, 0.010f, 0.010f, 6, true);
    m.st = matWood;
    m.cyl(vec3{0.056f, -0.030f, 0.125f}, vec3{0.056f, -0.030f, 0.235f}, 0.022f, 0.020f, 8, true);
    m.st = matBrass;
    m.cyl(vec3{0.046f, -0.045f, -0.208f}, vec3{0.046f, -0.045f, -0.182f}, 0.015f, 0.015f, 6, true);

    atR(vec3{0.0f, 1.95f, -0.15f}, vec3{1.0f, 0.0f, 0.0f}, rng.r(-0.015f, 0.015f));
    m.st = matSil;
    qx(0.0334f, -0.034f, 0.034f, -0.305f, 0.305f);
    m.st = matYellow;
    m.box(vec3{0.046f, 0.0f, 0.0f}, vec3{0.009f, 0.024f, 0.272f});
    m.st = matRubber;
    m.box(vec3{0.046f, 0.0f, -0.281f}, vec3{0.011f, 0.027f, 0.014f});
    m.box(vec3{0.046f, 0.0f, 0.281f}, vec3{0.011f, 0.027f, 0.014f});
    m.st = matVial;
    m.box(vec3{0.056f, 0.0f, 0.0f}, vec3{0.002f, 0.009f, 0.055f});
    m.box(vec3{0.056f, 0.0f, -0.225f}, vec3{0.002f, 0.013f, 0.010f});
    m.box(vec3{0.056f, 0.0f, 0.225f}, vec3{0.002f, 0.013f, 0.010f});

    atR(vec3{0.0f, 1.65f, 0.20f}, vec3{1.0f, 0.0f, 0.0f}, rng.r(-0.05f, 0.05f));
    m.st = matSil;
    qx(0.0334f, 0.052f, 0.146f, -0.086f, 0.086f);
    qx(0.0334f, -0.215f, 0.060f, -0.024f, 0.024f);
    m.st = matRubber;
    m.cyl(vec3{0.070f, 0.098f, -0.078f}, vec3{0.070f, 0.098f, 0.078f}, 0.036f, 0.036f, 10, true);
    m.st = matWood;
    m.cyl(vec3{0.050f, -0.205f, 0.0f}, vec3{0.050f, 0.105f, 0.0f}, 0.016f, 0.015f, 8, true);

    auto fileTool = [&](float cy, float cz, float L, float ang, float wide) {
        atR(vec3{0.0f, cy, cz}, vec3{1.0f, 0.0f, 0.0f}, ang);
        m.st = matSil;
        qx(0.0334f, L * 0.50f - 0.100f, L * 0.50f + 0.014f, -0.026f, 0.026f);
        qx(0.0334f, -L * 0.50f - 0.008f, L * 0.50f - 0.090f, -(wide + 0.010f), wide + 0.010f);
        float top = L * 0.50f;
        float bot = -L * 0.50f;
        m.st = matWoodDark;
        m.cyl(vec3{0.050f, top - 0.092f, 0.0f}, vec3{0.050f, top, 0.0f}, 0.015f, 0.017f, 8, true);
        m.st = matSteel;
        m.box(vec3{0.048f, (bot + top - 0.100f) * 0.5f, 0.0f}, vec3{0.004f, (top - 0.100f - bot) * 0.5f, wide});
    };
    fileTool(1.570f, 0.45f, 0.30f, 0.03f, 0.011f);
    fileTool(1.610f, 0.53f, 0.26f, -0.02f, 0.009f);
    fileTool(1.550f, 0.61f, 0.34f, 0.05f, 0.016f);

    auto clampTool = [&](float cy, float cz, float ang) {
        atR(vec3{0.0f, cy, cz}, vec3{1.0f, 0.0f, 0.0f}, ang);
        m.st = matSil;
        qx(0.0334f, -0.175f, 0.175f, -0.022f, 0.106f);
        m.st = matSteel;
        m.box(vec3{0.042f, 0.0f, 0.0f}, vec3{0.006f, 0.155f, 0.011f});
        m.st = matSteelDark;
        m.box(vec3{0.048f, 0.120f, 0.036f}, vec3{0.011f, 0.020f, 0.044f});
        m.box(vec3{0.048f, 0.015f, 0.040f}, vec3{0.011f, 0.024f, 0.046f});
        m.st = matRubber;
        m.box(vec3{0.048f, 0.094f, 0.058f}, vec3{0.010f, 0.006f, 0.022f});
        m.box(vec3{0.048f, 0.044f, 0.058f}, vec3{0.010f, 0.006f, 0.022f});
        m.st = matYellow;
        m.box(vec3{0.042f, -0.100f, 0.035f}, vec3{0.010f, 0.042f, 0.015f});
        m.st = matSteelDark;
        m.box(vec3{0.042f, -0.052f, 0.020f}, vec3{0.008f, 0.014f, 0.012f});
    };
    clampTool(1.780f, 0.73f, rng.r(-0.03f, 0.03f));
    clampTool(1.670f, 0.84f, rng.r(-0.03f, 0.03f));

    atR(vec3{0.0f, 1.45f, 1.07f}, vec3{1.0f, 0.0f, 0.0f}, rng.r(-0.03f, 0.03f));
    m.st = matSil;
    m.quad(vec3{0.0334f, -0.275f, -0.005f}, vec3{0.0334f, -0.275f, -0.055f}, vec3{0.0334f, 0.165f, -0.075f}, vec3{0.0334f, 0.165f, 0.055f});
    qx(0.0334f, 0.120f, 0.300f, -0.062f, 0.062f);
    m.st = matSteel;
    m.quad(vec3{0.0490f, -0.260f, -0.004f}, vec3{0.0490f, -0.260f, -0.042f}, vec3{0.0490f, 0.155f, -0.064f}, vec3{0.0490f, 0.155f, 0.044f});
    m.quad(vec3{0.0455f, 0.155f, 0.044f}, vec3{0.0455f, 0.155f, -0.064f}, vec3{0.0455f, -0.260f, -0.042f}, vec3{0.0455f, -0.260f, -0.004f});
    m.st = matSteelDark;
    m.box(vec3{0.0473f, 0.158f, -0.010f}, vec3{0.006f, 0.010f, 0.058f});
    m.st = matWoodDark;
    m.box(vec3{0.048f, 0.215f, -0.005f}, vec3{0.012f, 0.075f, 0.042f});
    m.st = matHole;
    qx(0.0604f, 0.200f, 0.255f, -0.028f, 0.012f);

    m.X = X0;
}
static void dsTv(MB &m) {
  if (NightMesh::append<grid_placed_dsTv>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(123);

    auto qx = [&](float x, float y0, float y1, float z0, float z1) {
        m.quad({x, y0, z1}, {x, y0, z0}, {x, y1, z0}, {x, y1, z1});
    };
    auto qy = [&](float y, float x0, float x1, float z0, float z1) {
        m.quad({x0, y, z1}, {x1, y, z1}, {x1, y, z0}, {x0, y, z0});
    };

    m.st = S(0x77512E, M_WOOD, 0.60f);
    m.roundBox({0, 0.484f, 0}, {0.225f, 0.016f, 0.60f}, 0.006f);
    m.st = S(0x6A4628, M_WOOD, 0.58f);
    m.box({0, 0.155f, 0}, {0.225f, 0.015f, 0.60f});
    m.box({-0.005f, 0.319f, 0.5875f}, {0.205f, 0.149f, 0.0125f});
    m.box({-0.005f, 0.319f, -0.5875f}, {0.205f, 0.149f, 0.0125f});
    m.st = S(0x523820, M_WOOD, 0.65f);
    m.box({-0.208f, 0.319f, 0}, {0.010f, 0.149f, 0.575f});
    m.st = S(0x1A120C, M_WOOD, 0.80f);
    m.box({0.204f, 0.319f, 0}, {0.006f, 0.149f, 0.575f});

    const int wcol[5] = {0x6E4A2A, 0x75502D, 0x684526, 0x7A5430, 0x6C4829};
    for (int d = 0; d < 2; ++d) {
        for (int k = 0; k < 5; ++k) {
            float zc = (k - 2) * 0.1136f + (d == 0 ? -0.295f : 0.295f);
            m.st = S(wcol[(k + d) % 5], M_WOOD, clampf(0.60f + r.r(-0.05f, 0.08f), 0.52f, 0.72f));
            m.box({0.2158f + r.r(-0.0004f, 0.0004f), 0.319f + r.r(-0.0008f, 0.0008f), zc},
                  {0.0060f, 0.1455f + r.r(-0.0012f, 0.0012f), 0.0528f});
        }
    }

    m.st = S(0xC09645, M_METAL, 0.46f, 0.0f, 0.85f);
    m.cyl({0.2205f, 0.330f, -0.1814f}, {0.2410f, 0.330f, -0.1814f}, 0.0115f, 0.0095f, 8);
    m.cyl({0.2205f, 0.330f,  0.1814f}, {0.2410f, 0.330f,  0.1814f}, 0.0115f, 0.0095f, 8);

    for (int i = 0; i < 4; ++i) {
        float lx = (i < 2 ? 0.155f : -0.155f);
        float lz = ((i & 1) ? 0.530f : -0.530f);
        m.st = S(0x51351D, M_WOOD, 0.60f);
        m.cyl({lx, 0.030f, lz}, {lx, 0.145f, lz}, 0.018f, 0.024f, 8);
        m.st = S(0xC09645, M_METAL, 0.46f, 0.0f, 0.85f);
        m.cyl({lx, 0.000f, lz}, {lx, 0.036f, lz}, 0.015f, 0.019f, 6);
    }

    const float tzc = -0.365f;
    m.st = S(0xE8DFC9, M_CLOTH, 0.90f);
    m.cyl({0.020f, 0.500f, tzc}, {0.020f, 0.5035f, tzc}, 0.175f, 0.175f, 10);
    m.st = S(0x2B2723, M_PLAIN, 0.55f);
    m.box({0.030f, 0.510f, tzc}, {0.115f, 0.007f, 0.130f});
    m.st = S(0xC8BFA9, M_PLAIN, 0.55f);
    m.roundBox({0.095f, 0.695f, tzc}, {0.065f, 0.180f, 0.210f}, 0.012f);

    const float xF = 0.030f, xB = -0.160f;
    const float yF0 = 0.527f, yF1 = 0.863f, zF0 = tzc - 0.198f, zF1 = tzc + 0.198f;
    const float yB0 = 0.585f, yB1 = 0.805f, zB0 = tzc - 0.140f, zB1 = tzc + 0.140f;
    m.st = S(0xAFA793, M_PLAIN, 0.62f);
    m.quad({xF, yF1, zF1}, {xF, yF1, zF0}, {xB, yB1, zB0}, {xB, yB1, zB1});
    m.quad({xF, yF0, zF0}, {xF, yF0, zF1}, {xB, yB0, zB1}, {xB, yB0, zB0});
    m.quad({xF, yF0, zF1}, {xF, yF1, zF1}, {xB, yB1, zB1}, {xB, yB0, zB1});
    m.quad({xF, yF0, zF0}, {xB, yB0, zB0}, {xB, yB1, zB0}, {xF, yF1, zF0});
    m.quad({xB, yB0, zB0}, {xB, yB0, zB1}, {xB, yB1, zB1}, {xB, yB1, zB0});

    const float syc = 0.695f;
    auto scr = [&](float u, float v) -> vec3 {
        return {0.163f + 0.021f * (1.0f - 0.55f * (u * u + v * v)),
                syc + 0.120f * v * (1.0f - 0.10f * u * u * u * u),
                tzc + 0.150f * u * (1.0f - 0.10f * v * v * v * v)};
    };
    m.st = S(0x131512, M_PLAIN, 0.68f);
    qx(0.1603f, syc - 0.128f, syc + 0.128f, tzc - 0.158f, tzc + 0.158f);
    m.st = S(0x2B3530, M_PLAIN, 0.62f);
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 4; ++j) {
            float u0 = -1.0f + 0.4f * i, u1 = u0 + 0.4f;
            float v0 = -1.0f + 0.5f * j, v1 = v0 + 0.5f;
            m.quad(scr(u1, v0), scr(u0, v0), scr(u0, v1), scr(u1, v1));
        }
    }

    m.st = S(0x242220, M_PLAIN, 0.56f);
    m.box({0.170f, syc + 0.131f, tzc}, {0.011f, 0.011f, 0.172f});
    m.box({0.170f, syc - 0.131f, tzc}, {0.011f, 0.011f, 0.172f});
    m.box({0.170f, syc, tzc + 0.161f}, {0.011f, 0.120f, 0.011f});
    m.box({0.170f, syc, tzc - 0.161f}, {0.011f, 0.120f, 0.011f});

    m.st = S(0x2B2824, M_PLAIN, 0.60f);
    m.box({0.155f, 0.536f, tzc}, {0.009f, 0.016f, 0.185f});
    m.st = S(0xE8402F, M_PLAIN, 0.50f, 1.0f);
    qx(0.1646f, 0.532f, 0.541f, tzc - 0.173f, tzc - 0.159f);
    m.st = S(0x8D867A, M_PLAIN, 0.55f, 0.0f, 0.15f);
    m.box({0.1665f, 0.536f, tzc - 0.140f}, {0.0035f, 0.008f, 0.0115f});
    m.box({0.1665f, 0.536f, tzc - 0.103f}, {0.0035f, 0.008f, 0.0115f});
    m.st = S(0x3E3A35, M_PLAIN, 0.52f);
    m.cyl({0.1635f, 0.536f, tzc - 0.040f}, {0.1790f, 0.536f, tzc - 0.040f}, 0.0145f, 0.0130f, 8);
    m.st = S(0xB9B3A4, M_METAL, 0.45f, 0.0f, 0.60f);
    qx(0.1646f, 0.530f, 0.542f, tzc + 0.075f, tzc + 0.145f);
    m.st = S(0x1E1C1A, M_PLAIN, 0.65f);
    for (int i = 0; i < 4; ++i) {
        float yc = 0.650f + 0.040f * i;
        qx(0.1605f, yc - 0.006f, yc + 0.006f, tzc + 0.176f, tzc + 0.194f);
    }

    m.st = S(0x2A2724, M_PLAIN, 0.55f);
    m.box({0.085f, 0.886f, tzc}, {0.035f, 0.011f, 0.065f});
    m.st = S(0xBEC2C6, M_METAL, 0.38f, 0.0f, 0.90f);
    m.cyl({0.085f, 0.895f, tzc}, {0.075f, 0.925f, tzc}, 0.007f, 0.006f, 6);
    {
        std::vector<vec3> lp;
        for (int i = 0; i <= 8; ++i) {
            float a = (float)i * TAU / 8.0f;
            lp.push_back({0.075f, 1.005f + 0.085f * std::sin(a), tzc + 0.070f * std::cos(a)});
        }
        m.tube(lp, 0.0045f, 4);
    }
    for (int s = -1; s <= 1; s += 2) {
        m.cyl({0.085f, 0.893f, tzc + 0.045f * s}, {0.000f, 1.300f, tzc + 0.235f * s}, 0.006f, 0.0025f, 6);
    }

    const float vz = 0.320f;
    m.st = S(0x121214, M_RUBBER, 0.85f);
    m.box({0, 0.503f, vz}, {0.145f, 0.003f, 0.205f});
    m.st = S(0x2A2A2D, M_PLAIN, 0.55f);
    m.box({0, 0.546f, vz}, {0.155f, 0.040f, 0.215f});
    m.st = S(0x3B3B40, M_PLAIN, 0.50f);
    m.box({0.158f, 0.5465f, vz}, {0.006f, 0.0405f, 0.215f});
    m.st = S(0x08080A, M_PLAIN, 0.55f);
    qx(0.1645f, 0.540f, 0.566f, 0.150f, 0.350f);
    m.st = S(0x6E6E72, M_METAL, 0.50f, 0.0f, 0.40f);
    qx(0.1647f, 0.535f, 0.539f, 0.145f, 0.355f);
    m.st = S(0x0B1618, M_PLAIN, 0.45f);
    qx(0.1645f, 0.566f, 0.582f, 0.400f, 0.515f);
    m.st = S(0x3FF2D6, M_PLAIN, 0.50f, 1.0f);
    for (int i = 0; i < 4; ++i) {
        float dz = 0.423f + 0.018f * i;
        qx(0.1648f, 0.569f, 0.579f, dz, dz + 0.009f);
    }
    m.st = S(0x8B8B8F, M_PLAIN, 0.50f, 0.0f, 0.25f);
    for (int i = 0; i < 3; ++i) {
        m.box({0.167f, 0.527f, 0.440f + 0.030f * i}, {0.004f, 0.007f, 0.011f});
    }
    m.st = S(0x44444A, M_PLAIN, 0.50f);
    m.cyl({0.1635f, 0.528f, 0.378f}, {0.1780f, 0.528f, 0.378f}, 0.0145f, 0.0130f, 8);

    const float vTop = 0.586f;
    const float ty[3] = {vTop + 0.0125f, vTop + 0.0375f, vTop + 0.0625f};
    const float tx[3] = {0.000f, 0.004f, -0.003f};
    const float tzp[3] = {0.415f, 0.418f, 0.412f};
    const int lcol[3] = {0xE7DDC0, 0xD9C27A, 0x9FB7C9};
    for (int i = 0; i < 3; ++i) {
        float ang = r.r(-0.09f, 0.09f);
        m.X = X0 * mTrans({tx[i], ty[i], tzp[i]}) * mQuat(qaxis({0, 1, 0}, ang));
        m.st = S(0x1D1D1F, M_PLAIN, 0.55f);
        m.box({0, 0, 0}, {0.052f, 0.0125f, 0.094f});
        m.st = S(lcol[i], M_CLOTH, 0.88f);
        qy(0.0129f, -0.045f, 0.020f, -0.086f, 0.086f);
        m.st = S(0x0B0B0C, M_PLAIN, 0.50f);
        qy(0.0129f, 0.022f, 0.047f, -0.060f, 0.060f);
        m.st = S(0xD8D2C2, M_PLAIN, 0.60f);
        qy(0.0131f, 0.026f, 0.043f, -0.046f, -0.022f);
        qy(0.0131f, 0.026f, 0.043f, 0.022f, 0.046f);
        m.st = S(lcol[i], M_CLOTH, 0.88f);
        qx(0.0524f, -0.010f, 0.005f, -0.085f, 0.085f);
    }
    m.X = X0;

    {
        float ca = r.r(0.20f, 0.45f);
        m.X = X0 * mTrans({0.020f, 0.592f, 0.200f}) * mQuat(qaxis({0, 1, 0}, ca));
        m.st = S(0x1C1C1E, M_PLAIN, 0.55f);
        m.box({0, 0, 0}, {0.032f, 0.006f, 0.050f});
        m.st = S(0xE9E1CC, M_CLOTH, 0.88f);
        qy(0.0064f, -0.027f, 0.010f, -0.043f, 0.043f);
        m.st = S(0x0B0B0C, M_PLAIN, 0.50f);
        qy(0.0064f, 0.013f, 0.028f, -0.026f, 0.026f);
        m.st = S(0xD8D2C2, M_PLAIN, 0.60f);
        qy(0.0066f, 0.016f, 0.025f, -0.018f, -0.004f);
        qy(0.0066f, 0.016f, 0.025f, 0.004f, 0.018f);
        m.st = S(0xC86A4A, M_CLOTH, 0.88f);
        qx(0.0324f, -0.0045f, 0.0045f, -0.043f, 0.043f);
    }
    m.X = X0;

    const float kz = -0.025f;
    m.st = S(0x141416, M_RUBBER, 0.85f);
    m.box({0.015f, 0.5025f, kz}, {0.082f, 0.0025f, 0.105f});
    m.st = S(0xA6A39B, M_PLAIN, 0.58f);
    m.box({0.015f, 0.535f, kz}, {0.085f, 0.030f, 0.108f});
    m.st = S(0x1F1F22, M_PLAIN, 0.55f);
    qy(0.5655f, -0.045f, 0.045f, kz - 0.070f, kz + 0.070f);
    m.st = S(0x060607, M_PLAIN, 0.60f);
    qy(0.5658f, -0.036f, -0.004f, kz - 0.061f, kz + 0.061f);
    m.st = S(0x4B4B50, M_PLAIN, 0.58f);
    m.box({-0.020f, 0.600f, kz}, {0.009f, 0.045f, 0.058f});
    m.st = S(0xE5DEC9, M_CLOTH, 0.88f);
    qx(-0.0106f, 0.578f, 0.632f, kz - 0.048f, kz + 0.048f);
    m.st = S(0xB2372C, M_CLOTH, 0.88f);
    qx(-0.0103f, 0.578f, 0.588f, kz - 0.048f, kz + 0.048f);
    m.st = S(0x67676C, M_PLAIN, 0.55f);
    qy(0.5665f, 0.050f, 0.074f, -0.080f, -0.060f);
    qy(0.5665f, 0.050f, 0.074f, 0.005f, 0.025f);
    m.st = S(0x1F1F22, M_PLAIN, 0.55f);
    qx(0.1005f, 0.518f, 0.548f, kz - 0.103f, kz + 0.103f);
    m.st = S(0x08080A, M_PLAIN, 0.55f);
    qx(0.1008f, 0.523f, 0.542f, kz - 0.065f, kz - 0.035f);
    qx(0.1008f, 0.523f, 0.542f, kz - 0.005f, kz + 0.025f);
    m.st = S(0xF03A2C, M_PLAIN, 0.50f, 1.0f);
    qx(0.1006f, 0.552f, 0.558f, kz + 0.070f, kz + 0.083f);

    m.X = X0 * mTrans({0.170f, 0.506f, 0.005f}) * mQuat(qaxis({0, 1, 0}, 0.38f));
    m.st = S(0xA6A39B, M_PLAIN, 0.58f);
    m.box({0, 0, 0}, {0.027f, 0.006f, 0.061f});
    m.st = S(0x1C1C1E, M_PLAIN, 0.55f);
    m.box({0.006f, 0.0074f, -0.038f}, {0.010f, 0.0014f, 0.0035f});
    m.box({0.006f, 0.0076f, -0.038f}, {0.0035f, 0.0016f, 0.010f});
    m.st = S(0xB22E28, M_PLAIN, 0.50f);
    qy(0.0068f, 0.000f, 0.013f, 0.018f, 0.032f);
    qy(0.0068f, 0.000f, 0.013f, 0.038f, 0.052f);
    m.st = S(0x1C1C1E, M_PLAIN, 0.55f);
    qy(0.0068f, -0.008f, 0.000f, -0.002f, 0.006f);
    qy(0.0068f, -0.008f, 0.000f, 0.010f, 0.018f);
    m.X = X0;

    std::vector<vec3> cord = {
        {0.147f, 0.509f, -0.052f},
        {0.139f, 0.5035f, -0.058f},
        {0.122f, 0.5035f, -0.048f},
        {0.112f, 0.5045f, -0.028f},
        {0.114f, 0.516f, -0.017f},
        {0.1125f, 0.532f, -0.015f}
    };
    m.st = S(0x18181A, M_RUBBER, 0.85f);
    m.tube(cord, 0.0035f, 5);
    m.st = S(0x2A2A2C, M_PLAIN, 0.55f);
    m.box({0.105f, 0.532f, -0.015f}, {0.007f, 0.006f, 0.008f});

    m.X = X0;
}
static void dsCounter(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsCounter>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;
    const float YT = 0.786f;

    m.st = S(0x1B1C1E, M_RUBBER, 0.85f);
    m.box({-0.01f, 0.035f, 0.f}, {0.30f, 0.035f, 1.27f});
    m.st = S(0x7A5636, M_WOOD, 0.62f);
    m.box({-0.009f, 0.405f, 0.f}, {0.321f, 0.335f, 1.285f});

    m.st = S(0xB28E4A, M_METAL, 0.5f, 0.f, 0.85f);
    m.box({0.318f, 0.086f, 0.f}, {0.010f, 0.016f, 1.27f});
    for (int i = 0; i < 4; i++)
        m.box({0.329f, 0.086f, (i & 1 ? 1.f : -1.f) * (i & 2 ? 1.12f : 0.42f)}, {0.0025f, 0.004f, 0.004f});
    m.st = S(0x684528, M_WOOD, 0.6f);
    m.box({0.320f, 0.122f, 0.f}, {0.011f, 0.022f, 1.285f});
    m.box({0.320f, 0.705f, 0.f}, {0.011f, 0.033f, 1.285f});
    m.box({0.320f, 0.408f, -1.258f}, {0.011f, 0.264f, 0.028f});
    m.box({0.320f, 0.408f, 1.258f}, {0.011f, 0.264f, 0.028f});
    const int wcol[3] = {0x9C6D3F, 0x916337, 0xA5744A};
    for (int i = 0; i < 12; i++) {
        float z = -1.1275f + i * 0.205f;
        m.st = S(wcol[r.i(3)], M_WOOD, 0.58f + r.r(0.f, 0.08f));
        m.box({0.316f + r.r(0.f, 0.005f), 0.408f, z}, {0.009f, 0.264f, 0.101f});
    }
    m.st = S(0xB28E4A, M_METAL, 0.5f, 0.f, 0.85f);
    for (int i = 0; i < 3; i++) {
        float z = (i - 1) * 0.9f;
        m.box({0.330f, 0.122f, z}, {0.0025f, 0.006f, 0.006f});
        m.box({0.330f, 0.705f, z}, {0.0025f, 0.006f, 0.006f});
    }

    for (int s = -1; s <= 1; s += 2) {
        float z = 1.291f * s;
        m.st = S(0x684528, M_WOOD, 0.6f);
        m.box({-0.009f, 0.122f, z}, {0.321f, 0.022f, 0.007f});
        m.box({-0.009f, 0.705f, z}, {0.321f, 0.033f, 0.007f});
        m.st = S(wcol[s > 0 ? 2 : 0], M_WOOD, 0.62f);
        m.box({-0.175f, 0.408f, z}, {0.14f, 0.264f, 0.007f});
        m.st = S(wcol[s > 0 ? 2 : 1], M_WOOD, 0.62f);
        m.box({0.155f, 0.408f, z}, {0.14f, 0.264f, 0.007f});
    }

    m.st = S(0x8C5F36, M_WOOD, 0.62f);
    m.box({-0.336f, 0.408f, -0.63f}, {0.008f, 0.264f, 0.58f});
    m.box({-0.336f, 0.408f, 0.63f}, {0.008f, 0.264f, 0.58f});
    m.st = S(0xD6D9DA, M_METAL, 0.16f, 0.f, 1.0f);
    m.box({-0.3465f, 0.50f, -0.10f}, {0.003f, 0.05f, 0.007f});
    m.box({-0.3465f, 0.50f, 0.10f}, {0.003f, 0.05f, 0.007f});

    m.st = S(0xB4854E, M_WOOD, 0.55f);
    m.roundBox({0.f, 0.762f, 0.f}, {0.348f, 0.024f, 1.298f}, 0.012f);

    const float vz = 0.28f;
    m.st = S(0x7A5330, M_WOOD, 0.62f);
    m.box({0.185f, 0.8005f, vz}, {0.155f, 0.0145f, 0.60f});
    m.st = S(0xD9DDDE, M_METAL, 0.15f, 0.f, 1.0f);
    m.box({0.045f, 0.817f, vz}, {0.008f, 0.010f, 0.60f});
    m.box({0.332f, 0.817f, vz}, {0.009f, 0.010f, 0.60f});
    m.box({0.045f, 1.020f, vz}, {0.008f, 0.008f, 0.60f});
    m.box({0.248f, 1.020f, vz}, {0.009f, 0.008f, 0.60f});
    m.box({0.1465f, 1.020f, vz - 0.592f}, {0.102f, 0.008f, 0.008f});
    m.box({0.1465f, 1.020f, vz + 0.592f}, {0.102f, 0.008f, 0.008f});
    m.box({0.045f, 0.9175f, vz - 0.592f}, {0.008f, 0.105f, 0.008f});
    m.box({0.045f, 0.9175f, vz + 0.592f}, {0.008f, 0.105f, 0.008f});
    m.X = X0 * mTrans(vec3{0.290f, 0.9155f, vz}) * mQuat(qaxis(vec3{0, 0, 1}, 0.396f));
    m.box({0.f, 0.f, -0.592f}, {0.009f, 0.111f, 0.008f});
    m.box({0.f, 0.f, 0.592f}, {0.009f, 0.111f, 0.008f});
    m.X = X0;

    m.st = S(0xCFE6E6, M_PLAIN, 0.06f);
    m.box({0.045f, 0.9155f, vz}, {0.002f, 0.1005f, 0.585f});
    m.box({0.1465f, 1.016f, vz}, {0.1015f, 0.002f, 0.585f});
    m.X = X0 * mTrans(vec3{0.290f, 0.9155f, vz}) * mQuat(qaxis(vec3{0, 0, 1}, 0.396f));
    m.box({0.f, 0.f, 0.f}, {0.002f, 0.109f, 0.585f});
    m.X = X0;
    for (int s = -1; s <= 1; s += 2) {
        float z = vz + 0.585f * s;
        vec3 A{0.332f, 0.815f, z}, D{0.248f, 1.016f, z}, C{0.045f, 1.016f, z}, B{0.045f, 0.815f, z};
        m.quad(A, D, C, B);
        m.quad(A, B, C, D);
    }
    m.st = S(0xD9DDDE, M_METAL, 0.15f, 0.f, 1.0f);
    m.box({0.037f, 0.925f, 0.60f}, {0.006f, 0.055f, 0.007f});

    m.st = S(0xB78A54, M_WOOD, 0.6f);
    m.box({0.195f, 0.818f, vz}, {0.115f, 0.010f, 0.55f});
    m.st = S(0xF1EDE2, M_PLAIN, 0.85f);
    m.box({0.195f, 0.830f, vz}, {0.105f, 0.0025f, 0.535f});

    const int crust[3] = {0xB57C3E, 0xA97035, 0xBC8748};
    const int filling[2] = {0xE4B447, 0xD8836F};
    for (int i = 0; i < 4; i++) {
        float sz = -0.15f + i * 0.27f + r.r(-0.012f, 0.012f);
        float sx = 0.193f + r.r(-0.018f, 0.018f);
        m.X = X0 * mTrans(vec3{sx, 0.8325f, sz}) * mQuat(qaxis(vec3{0, 1, 0}, r.r(-0.22f, 0.22f)));
        m.st = S(crust[i % 3], M_PLAIN, 0.75f);
        m.box({0.f, 0.015f, 0.f}, {0.045f, 0.015f, 0.055f});
        m.roundBox({0.f, 0.056f, 0.f}, {0.045f, 0.015f, 0.055f}, 0.008f);
        m.st = S(0x5E9B3F, M_PLAIN, 0.8f);
        m.box({0.005f, 0.033f, 0.f}, {0.046f, 0.0045f, 0.056f});
        m.box({-0.014f, 0.036f, 0.04f}, {0.022f, 0.003f, 0.022f});
        m.st = S(filling[r.i(2)], M_PLAIN, 0.6f);
        m.box({0.f, 0.040f, 0.f}, {0.044f, 0.0035f, 0.053f});
        m.st = S(0xEFE0BC, M_PLAIN, 0.8f);
        m.box({0.008f, 0.0715f, 0.012f}, {0.008f, 0.0015f, 0.004f});
        m.X = X0;
    }
    for (int i = 0; i < 4; i++) {
        float cz = -0.15f + i * 0.27f;
        m.X = X0 * mTrans(vec3{0.285f, 0.8545f, cz}) * mQuat(qaxis(vec3{0, 0, 1}, -0.45f));
        m.st = S(0xF3EFE4, M_PLAIN, 0.85f);
        m.box({0.f, 0.f, 0.f}, {0.0015f, 0.024f, 0.032f});
        m.st = S((i & 1) ? 0x3A7DB5 : 0xC64A3B, M_PLAIN, 0.7f);
        m.box({0.0012f, 0.013f, 0.f}, {0.0018f, 0.007f, 0.032f});
        m.X = X0;
    }

    m.st = S(0xD8D2C0, M_PLAIN, 0.55f);
    m.box({-0.155f, 0.822f, -1.05f}, {0.115f, 0.036f, 0.135f});
    m.st = S(0xCFC8B2, M_PLAIN, 0.55f);
    m.box({-0.155f, 0.863f, -1.05f}, {0.108f, 0.007f, 0.128f});
    m.st = S(0xD9DDDE, M_METAL, 0.15f, 0.f, 1.0f);
    m.cyl({-0.175f, 0.866f, -1.05f}, {-0.175f, 0.930f, -1.05f}, 0.022f, 0.022f, 10, true);
    m.cyl({-0.175f, 0.922f, -1.05f}, {-0.175f, 0.946f, -1.05f}, 0.10f, 0.14f, 16, true);
    m.cyl({-0.088f, 0.868f, -1.05f}, {-0.048f, 0.868f, -1.05f}, 0.049f, 0.049f, 14, true);
    m.st = S(0xF2EFE6, M_PLAIN, 0.5f);
    m.cyl({-0.049f, 0.868f, -1.05f}, {-0.042f, 0.868f, -1.05f}, 0.040f, 0.040f, 14, true);
    m.st = S(0xC23129, M_PLAIN, 0.55f);
    m.X = X0 * mTrans(vec3{-0.041f, 0.868f, -1.05f}) * mQuat(qaxis(vec3{1, 0, 0}, 0.5f));
    m.box({0.f, 0.012f, 0.f}, {0.002f, 0.022f, 0.0035f});
    m.X = X0;
    m.st = S(0xA9322C, M_PLAIN, 0.55f);
    m.ball({-0.198f, 0.974f, -1.075f}, {0.031f, 0.029f, 0.031f}, 10, 5);
    m.st = S(0x8FA83B, M_PLAIN, 0.55f);
    m.ball({-0.158f, 0.974f, -1.020f}, {0.031f, 0.029f, 0.031f}, 10, 5);
    m.st = S(0x5A3A22, M_PLAIN, 0.8f);
    m.box({-0.196f, 1.006f, -1.073f}, {0.004f, 0.007f, 0.004f});
    m.box({-0.156f, 1.006f, -1.018f}, {0.004f, 0.007f, 0.004f});

    const int flv[3] = {0xE08A2E, 0xC23B33, 0xD9B93A};
    const int sww[3] = {0xF2C14E, 0xE86A5C, 0x8FC35A};
    for (int i = 0; i < 3; i++) {
        float jz = -0.82f + i * 0.18f;
        m.X = X0 * mTrans(vec3{0.20f, YT, jz});
        m.st = S(0xD2E8E8, M_PLAIN, 0.07f);
        m.cyl({0.f, 0.f, 0.f}, {0.f, 0.165f, 0.f}, 0.073f, 0.070f, 12, true);
        m.ball({0.f, 0.176f, 0.f}, {0.062f, 0.024f, 0.062f}, 10, 4);
        m.ball({0.f, 0.210f, 0.f}, {0.017f, 0.014f, 0.017f}, 6, 3);
        m.st = S(flv[i], M_PLAIN, 0.6f);
        m.cyl({0.f, 0.f, 0.f}, {0.f, 0.085f, 0.f}, 0.058f, 0.058f, 10, true);
        m.st = S(0xF0EBDD, M_PLAIN, 0.8f);
        m.box({0.073f, 0.085f, 0.f}, {0.004f, 0.032f, 0.030f});
        m.st = S(flv[i], M_PLAIN, 0.7f);
        m.box({0.0745f, 0.108f, 0.f}, {0.004f, 0.008f, 0.031f});
        m.st = S(sww[i], M_PLAIN, 0.6f);
        m.ball({r.r(-0.024f, 0.024f), 0.092f, r.r(-0.028f, 0.028f)}, {0.018f, 0.018f, 0.018f}, 6, 4);
        m.ball({r.r(-0.024f, 0.024f), 0.092f, r.r(-0.028f, 0.028f)}, {0.018f, 0.018f, 0.018f}, 6, 4);
        m.X = X0;
    }

    mat4 Treg = X0 * mTrans(vec3{-0.13f, YT, 1.10f});
    m.X = Treg;
    m.st = S(0x354247, M_PLAIN, 0.5f);
    m.roundBox({0.f, 0.075f, 0.f}, {0.155f, 0.075f, 0.17f}, 0.012f);
    m.st = S(0x2B3539, M_PLAIN, 0.55f);
    m.box({-0.160f, 0.070f, 0.f}, {0.008f, 0.055f, 0.155f});
    m.st = S(0xD9DDDE, M_METAL, 0.15f, 0.f, 1.0f);
    m.box({-0.170f, 0.075f, 0.f}, {0.006f, 0.012f, 0.075f});
    m.cyl({-0.172f, 0.10f, 0.10f}, {-0.164f, 0.10f, 0.10f}, 0.011f, 0.011f, 8, true);
    m.st = S(0x2B3539, M_PLAIN, 0.55f);
    m.X = Treg * mTrans(vec3{-0.04f, 0.176f, 0.f}) * mQuat(qaxis(vec3{0, 0, 1}, 0.30f));
    m.box({0.f, 0.f, 0.f}, {0.075f, 0.026f, 0.145f});
    for (int i = 0; i < 12; i++) {
        int row = i / 4, col = i % 4;
        m.st = S(i == 11 ? 0xC23B33 : (i == 7 ? 0xD2782E : (i == 3 ? 0x5E8B4B : 0xE7E0CA)), M_PLAIN, 0.6f);
        m.box({-0.045f + row * 0.045f, 0.030f, -0.072f + col * 0.048f}, {0.012f, 0.005f, 0.016f});
    }
    m.X = Treg;
    m.st = S(0x2F3B40, M_PLAIN, 0.55f);
    m.box({0.085f, 0.182f, 0.f}, {0.052f, 0.036f, 0.13f});
    m.st = S(0xF2EFE6, M_PLAIN, 0.85f);
    m.cyl({0.085f, 0.236f, -0.06f}, {0.085f, 0.236f, 0.06f}, 0.020f, 0.020f, 12, true);
    m.box({0.138f, 0.185f, 0.05f}, {0.002f, 0.030f, 0.020f});
    m.st = S(0xD9DDDE, M_METAL, 0.15f, 0.f, 1.0f);
    m.cyl({0.085f, 0.236f, -0.068f}, {0.085f, 0.236f, 0.068f}, 0.006f, 0.006f, 8, true);
    m.cyl({0.148f, 0.145f, 0.f}, {0.148f, 0.238f, 0.f}, 0.011f, 0.011f, 10, true);
    m.st = S(0x2B3539, M_PLAIN, 0.55f);
    m.box({0.148f, 0.245f, 0.f}, {0.024f, 0.017f, 0.075f});
    m.st = S(0x9FE8A8, M_PLAIN, 0.5f, 0.6f);
    m.box({0.171f, 0.245f, 0.f}, {0.002f, 0.010f, 0.060f});
    m.X = X0;

    mat4 Tlot = X0 * mTrans(vec3{0.215f, YT, 1.11f});
    m.X = Tlot;
    m.st = S(0x6A482C, M_WOOD, 0.6f);
    m.box({0.f, 0.008f, 0.f}, {0.105f, 0.008f, 0.155f});
    m.X = Tlot * mTrans(vec3{-0.015f, 0.095f, 0.f}) * mQuat(qaxis(vec3{0, 0, 1}, 0.25f));
    m.box({0.f, 0.f, 0.f}, {0.006f, 0.085f, 0.145f});
    const int lcol[6] = {0x2F6FB0, 0xC6483C, 0xE0B23B, 0x4E9A52, 0x8A57A0, 0xD9762B};
    for (int i = 0; i < 6; i++) {
        int row = i / 2, col = i % 2;
        float ty = -0.052f + row * 0.052f;
        float tz = col == 0 ? -0.054f : 0.054f;
        m.st = S(0xF2EEE3, M_PLAIN, 0.85f);
        m.box({0.008f, ty, tz}, {0.0028f, 0.024f, 0.048f});
        m.st = S(lcol[i], M_PLAIN, 0.75f);
        m.box({0.0092f, ty + 0.014f, tz}, {0.0028f, 0.007f, 0.049f});
    }
    m.st = S(0xE5B93B, M_PLAIN, 0.75f);
    m.box({0.008f, 0.098f, 0.f}, {0.003f, 0.017f, 0.08f});
    m.st = S(0xB2342A, M_PLAIN, 0.75f);
    m.box({0.010f, 0.098f, 0.f}, {0.0028f, 0.006f, 0.060f});
    m.X = X0;

    mat4 Tn = X0 * mTrans(vec3{0.21f, YT, -1.10f});
    m.X = Tn;
    m.st = S(0x6F4C2E, M_WOOD, 0.62f);
    m.box({0.f, 0.006f, 0.f}, {0.10f, 0.006f, 0.155f});
    m.st = S(0x634329, M_WOOD, 0.62f);
    m.box({-0.096f, 0.018f, 0.f}, {0.004f, 0.008f, 0.155f});
    m.box({0.096f, 0.018f, 0.f}, {0.004f, 0.008f, 0.155f});
    m.box({0.f, 0.018f, -0.151f}, {0.096f, 0.008f, 0.004f});
    m.box({0.f, 0.018f, 0.151f}, {0.096f, 0.008f, 0.004f});
    const int pcol[5] = {0xECE8DC, 0xE6E1D2, 0xF1EEE4, 0xDFDACB, 0xEAE5D7};
    for (int i = 0; i < 5; i++) {
        float cy = 0.0165f + i * 0.009f;
        m.X = Tn * mTrans(vec3{r.r(-0.004f, 0.004f), cy, r.r(-0.004f, 0.004f)}) * mQuat(qaxis(vec3{0, 1, 0}, r.r(-0.05f, 0.05f)));
        m.st = S(pcol[i], M_PLAIN, 0.85f);
        m.box({0.f, 0.f, 0.f}, {0.08f, 0.0045f, 0.135f});
        if (i == 4) {
            m.st = S(0x24262A, M_PLAIN, 0.8f);
            m.box({0.052f, 0.0053f, 0.f}, {0.020f, 0.0008f, 0.105f});
            m.st = S(0x8B7F72, M_PLAIN, 0.8f);
            m.box({-0.025f, 0.0053f, -0.065f}, {0.028f, 0.0008f, 0.040f});
            m.st = S(0x2E3033, M_PLAIN, 0.8f);
            m.box({0.010f, 0.0053f, 0.060f}, {0.004f, 0.0008f, 0.055f});
        }
    }
    m.X = X0;
}
static void dsBike(MB &m, unsigned paint) {
  if (NightMesh::append<grid_placed_dsBike>(m, 123u, paint)) return;
    const mat4 X0 = m.X;
    const float cxR = -0.515f, cxF = 0.510f, cy = 0.355f;
    const vec3 BB{-0.060f, 0.285f, 0.0f};
    const vec3 HB{0.385f, 0.735f, 0.0f}, HT{0.330f, 0.920f, 0.0f};
    const vec3 ST{-0.185f, 0.850f, 0.0f};
    const vec3 RR{-0.515f, 0.355f, 0.0f}, RF{0.510f, 0.355f, 0.0f};
    const vec3 TU0{-0.177f, 0.815f, 0.0f}, TU1{0.339f, 0.890f, 0.0f};
    const vec3 DT1{0.375f, 0.768f, 0.0f};
    const float chainZ = 0.050f;

    auto wheel = [&](float cx, float hw) {
        std::vector<vec3> p;
        const int N = 24;
        m.st = S(0x15171A, M_RUBBER, 0.86f);
        for (int i = 0; i <= N; ++i) {
            float a = -PI * 0.5f + TAU * float(i) / N;
            p.push_back(vec3{cx + 0.335f * cosf(a), cy + 0.335f * sinf(a), 0.0f});
        }
        m.tube(p, 0.020f, 8);

        m.st = S(0x2A2C2F, M_METAL, 0.55f, 0.0f, 0.75f);
        p.clear();
        for (int i = 0; i <= N; ++i) {
            float a = -PI * 0.5f + TAU * float(i) / N;
            p.push_back(vec3{cx + 0.305f * cosf(a), cy + 0.305f * sinf(a), 0.0f});
        }
        m.tube(p, 0.011f, 6);

        m.st = S(0x8D9298, M_METAL, 0.50f, 0.0f, 0.9f);
        m.cyl(vec3{cx, cy, -hw}, vec3{cx, cy, hw}, 0.020f, 0.020f, 10, true);
        for (int s = -1; s <= 1; s += 2) {
            m.cyl(vec3{cx, cy, s * 0.028f - 0.0025f},
                  vec3{cx, cy, s * 0.028f + 0.0025f},
                  0.032f, 0.032f, 10, true);
        }

        m.st = S(0xB4B9BF, M_METAL, 0.45f, 0.0f, 1.0f);
        for (int i = 0; i < 20; ++i) {
            float a = TAU * float(i) / 20.0f + 0.15f;
            float ah = a + ((i % 4 < 2) ? 0.28f : -0.28f);
            int s = (i & 1) ? 1 : -1;
            vec3 a0{cx + 0.021f * cosf(ah), cy + 0.021f * sinf(ah), s * 0.030f};
            vec3 a1{cx + 0.303f * cosf(a), cy + 0.303f * sinf(a), 0.0f};
            m.cyl(a0, a1, 0.0022f, 0.0022f, 4, false);
        }
    };

    wheel(cxR, 0.065f);
    wheel(cxF, 0.050f);

    m.st = S(0x9AA0A6, M_METAL, 0.52f, 0.0f, 0.85f);
    for (int s = -1; s <= 1; s += 2) {
        m.cyl(vec3{BB.x - 0.062f, BB.y + 0.056f, s * 0.038f},
              vec3{RR.x, RR.y, s * 0.062f},
              0.011f, 0.008f, 8, true);
        m.cyl(vec3{-0.174f, 0.800f, s * 0.018f},
              vec3{RR.x, RR.y, s * 0.062f},
              0.010f, 0.007f, 8, true);
        m.box(vec3{RR.x, RR.y, s * 0.064f}, vec3{0.022f, 0.026f, 0.006f});
        m.box(vec3{RF.x, RF.y, s * 0.052f}, vec3{0.018f, 0.022f, 0.006f});
    }
    m.cyl(vec3{-0.270f, 0.675f, -0.033f},
          vec3{-0.270f, 0.675f, 0.033f},
          0.007f, 0.007f, 6, true);

    m.st = S(paint, M_CARPAINT, 0.52f, 0.0f, 0.15f);
    m.cyl(BB, ST, 0.017f, 0.017f, 12, true);
    m.cyl(TU0, TU1, 0.017f, 0.017f, 12, true);
    m.cyl(BB, DT1, 0.018f, 0.018f, 12, true);
    m.cyl(HB, HT, 0.022f, 0.022f, 12, true);

    m.st = S(0x3A3D41, M_METAL, 0.55f, 0.0f, 0.8f);
    m.cyl(vec3{BB.x, BB.y, -0.040f}, vec3{BB.x, BB.y, 0.040f},
          0.026f, 0.026f, 12, true);

    m.st = S(0x676C72, M_METAL, 0.50f, 0.0f, 0.9f);
    m.cyl(vec3{HB.x, HB.y, 0.0f}, vec3{HT.x, HT.y, 0.0f}, 0.014f, 0.014f, 8, true);
    m.cyl(vec3{HT.x, HT.y, 0.0f}, vec3{0.310f, 0.984f, 0.0f}, 0.014f, 0.014f, 8, true);
    m.cyl(vec3{0.310f, 0.984f, 0.0f}, vec3{0.402f, 0.995f, 0.0f}, 0.015f, 0.014f, 8, true);
    m.st = S(0x2B2D30, M_METAL, 0.55f, 0.0f, 0.7f);
    m.box(vec3{0.404f, 0.995f, 0.0f}, vec3{0.016f, 0.020f, 0.028f});
    m.box(vec3{0.396f, 0.708f, 0.0f}, vec3{0.014f, 0.012f, 0.022f});
    m.cyl(vec3{0.390f, 0.712f, -0.035f}, vec3{0.390f, 0.712f, 0.035f},
          0.017f, 0.017f, 8, true);
    m.cyl(vec3{0.388f, 0.712f, 0.0f}, vec3{HB.x, HB.y, 0.0f},
          0.016f, 0.016f, 8, true);

    for (int s = -1; s <= 1; s += 2) {
        std::vector<vec3> leg = {
            vec3{0.390f, 0.712f, s * 0.022f},
            vec3{0.408f, 0.635f, s * 0.034f},
            vec3{0.445f, 0.525f, s * 0.043f},
            vec3{0.485f, 0.415f, s * 0.048f},
            vec3{0.510f, 0.355f, s * 0.050f}
        };
        m.st = S(paint, M_CARPAINT, 0.52f, 0.0f, 0.15f);
        m.tube(leg, 0.012f, 8);
    }

    m.st = S(0x8D9298, M_METAL, 0.50f, 0.0f, 0.9f);
    m.cyl(vec3{0.385f, 0.735f, 0.0f}, vec3{0.385f - 0.002f, 0.735f + 0.002f, 0.0f},
          0.026f, 0.026f, 10, true);
    m.cyl(vec3{HT.x - 0.004f, HT.y - 0.004f, 0.0f}, vec3{HT.x + 0.004f, HT.y + 0.004f, 0.0f},
          0.026f, 0.026f, 10, true);
    m.cyl(ST, vec3{-0.185f, 0.858f, 0.0f}, 0.021f, 0.021f, 10, true);

    m.st = S(0x84898F, M_METAL, 0.52f, 0.0f, 0.9f);
    m.cyl(ST, vec3{-0.220f, 0.975f, 0.0f}, 0.0115f, 0.0115f, 8, true);
    m.box(vec3{-0.220f, 0.975f, 0.0f}, vec3{0.028f, 0.013f, 0.036f});

    m.st = S(0x1D1B19, M_CLOTH, 0.82f);
    m.ball(vec3{-0.290f, 1.000f, 0.0f}, vec3{0.095f, 0.023f, 0.070f}, 12, 6);
    m.ball(vec3{-0.185f, 0.998f, 0.0f}, vec3{0.105f, 0.017f, 0.036f}, 10, 5);

    m.st = S(0x9AA0A6, M_METAL, 0.50f, 0.0f, 0.9f);
    for (int s = -1; s <= 1; s += 2) {
        m.cyl(vec3{-0.305f, 0.976f, s * 0.032f},
              vec3{-0.125f, 0.978f, s * 0.024f},
              0.005f, 0.005f, 5, true);
    }

    m.st = S(0x3B3D40, M_METAL, 0.55f, 0.0f, 0.85f);
    m.cyl(vec3{BB.x, BB.y, -0.062f}, vec3{BB.x, BB.y, 0.062f},
          0.011f, 0.011f, 8, true);

    m.st = S(0x2E3033, M_METAL, 0.52f, 0.0f, 0.8f);
    m.cyl(vec3{BB.x, BB.y, chainZ - 0.003f},
          vec3{BB.x, BB.y, chainZ + 0.003f},
          0.095f, 0.095f, 20, true);
    for (int i = 0; i < 12; ++i) {
        float a = TAU * float(i) / 12.0f;
        m.X = X0 * mTrans(vec3{BB.x + 0.098f * cosf(a), BB.y + 0.098f * sinf(a), chainZ})
                  * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, a));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.008f, 0.006f, 0.004f});
    }
    for (int i = 0; i < 5; ++i) {
        float a = TAU * float(i) / 5.0f + 0.3f;
        m.X = X0 * mTrans(vec3{BB.x + 0.055f * cosf(a), BB.y + 0.055f * sinf(a), chainZ + 0.004f})
                  * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, a));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.032f, 0.006f, 0.0025f});
    }
    m.X = X0;

    m.st = S(0x4A4D50, M_METAL, 0.55f, 0.0f, 0.8f);
    m.cyl(vec3{RR.x, RR.y, chainZ - 0.0025f},
          vec3{RR.x, RR.y, chainZ + 0.0025f},
          0.048f, 0.048f, 14, true);
    m.cyl(vec3{RR.x, RR.y, chainZ + 0.008f},
          vec3{RR.x, RR.y, chainZ + 0.012f},
          0.040f, 0.040f, 14, true);

    const vec3 ct0{-0.0456f, 0.3790f, chainZ}, ct1{-0.5077f, 0.4025f, chainZ};
    const vec3 cb0{-0.0744f, 0.1910f, chainZ}, cb1{-0.5223f, 0.3075f, chainZ};
    m.st = S(0x35383B, M_METAL, 0.58f, 0.0f, 0.75f);
    m.cyl(ct0, ct1, 0.0055f, 0.0055f, 6, false);
    m.cyl(cb0, cb1, 0.0055f, 0.0055f, 6, false);

    m.st = S(0x5B5F63, M_METAL, 0.50f, 0.0f, 0.85f);
    for (int r = 0; r < 2; ++r) {
        vec3 a = (r == 0) ? ct0 : cb0;
        vec3 b = (r == 0) ? ct1 : cb1;
        vec3 d = b - a;
        float ang = atan2(d.y, d.x);
        for (int i = 0; i < 6; ++i) {
            float t = (float(i) + 0.5f) / 6.0f;
            vec3 q = lerp(a, b, t);
            m.X = X0 * mTrans(q) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, ang));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.008f, 0.0065f, 0.007f});
        }
    }
    m.X = X0;

    m.st = S(0x2B2D30, M_METAL, 0.50f, 0.0f, 0.85f);
    const float crankAng = atan2f(-0.0975f, 0.139f);
    const vec3 pedR{0.079f, 0.1875f, 0.058f};
    const vec3 pedL{-0.199f, 0.3825f, -0.058f};
    for (int s = -1; s <= 1; s += 2) {
        vec3 ped = (s > 0) ? pedR : pedL;
        vec3 mid = (BB + ped) * 0.5f;
        float ang = (s > 0) ? crankAng : (crankAng + PI);
        m.X = X0 * mTrans(mid) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, ang));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.085f, 0.012f, 0.007f});
    }
    m.X = X0;

    m.st = S(0x3A3D41, M_METAL, 0.58f, 0.0f, 0.85f);
    for (int s = -1; s <= 1; s += 2) {
        vec3 ped = (s > 0) ? pedR : pedL;
        m.cyl(vec3{ped.x, ped.y, ped.z},
              vec3{ped.x, ped.y, s * 0.078f},
              0.007f, 0.007f, 6, false);
    }
    m.st = S(0x202226, M_RUBBER, 0.82f);
    for (int s = -1; s <= 1; s += 2) {
        vec3 ped = (s > 0) ? pedR : pedL;
        m.box(vec3{ped.x, ped.y, s * 0.105f}, vec3{0.048f, 0.009f, 0.036f});
    }

    m.st = S(0x18191B, M_CLOTH, 0.85f);
    m.cyl(vec3{0.405f, 0.995f, -0.145f},
          vec3{0.405f, 0.995f, 0.145f},
          0.011f, 0.011f, 8, true);
    for (int s = -1; s <= 1; s += 2) {
        std::vector<vec3> bar = {
            vec3{0.405f, 0.995f, s * 0.145f},
            vec3{0.445f, 0.985f, s * 0.195f},
            vec3{0.455f, 0.925f, s * 0.210f},
            vec3{0.425f, 0.875f, s * 0.210f},
            vec3{0.365f, 0.865f, s * 0.210f},
            vec3{0.335f, 0.878f, s * 0.210f}
        };
        m.tube(bar, 0.0125f, 7);
        m.ball(vec3{0.332f, 0.881f, s * 0.210f}, vec3{0.014f, 0.014f, 0.014f}, 6, 4);
    }

    m.st = S(0x222428, M_RUBBER, 0.85f);
    for (int s = -1; s <= 1; s += 2) {
        m.box(vec3{0.456f, 0.958f, s * 0.207f}, vec3{0.021f, 0.018f, 0.015f});
    }
    m.st = S(0x8C9197, M_METAL, 0.50f, 0.0f, 0.9f);
    for (int s = -1; s <= 1; s += 2) {
        std::vector<vec3> lv = {
            vec3{0.468f, 0.952f, s * 0.208f},
            vec3{0.495f, 0.925f, s * 0.210f},
            vec3{0.503f, 0.885f, s * 0.210f}
        };
        m.tube(lv, 0.006f, 5);
    }

    m.st = S(0x3A3D41, M_METAL, 0.55f, 0.0f, 0.8f);
    for (int s = -1; s <= 1; s += 2) {
        m.cyl(vec3{0.396f, 0.700f, s * 0.010f},
              vec3{0.350f, 0.617f, s * 0.022f},
              0.006f, 0.006f, 5, false);
        m.cyl(vec3{-0.272f, 0.675f, s * 0.010f},
              vec3{-0.340f, 0.614f, s * 0.022f},
              0.006f, 0.006f, 5, false);
    }
    m.st = S(0x1C1C1E, M_RUBBER, 0.90f);
    for (int s = -1; s <= 1; s += 2) {
        m.box(vec3{0.350f, 0.615f, s * 0.022f}, vec3{0.020f, 0.010f, 0.011f});
        m.box(vec3{-0.340f, 0.614f, s * 0.022f}, vec3{0.020f, 0.010f, 0.011f});
    }

    m.st = S(0x2C2F36, M_PLAIN, 0.60f, 0.0f, 0.3f);
    m.box(vec3{-0.100f, 0.820f, 0.0f}, vec3{0.026f, 0.020f, 0.052f});
    std::vector<vec3> sh = {
        vec3{-0.100f, 0.825f, -0.043f},
        vec3{-0.100f, 0.875f, -0.043f},
        vec3{-0.100f, 0.893f, -0.032f},
        vec3{-0.100f, 0.898f, 0.000f},
        vec3{-0.100f, 0.893f, 0.032f},
        vec3{-0.100f, 0.875f, 0.043f},
        vec3{-0.100f, 0.825f, 0.043f}
    };
    m.st = S(0x9AA0A6, M_METAL, 0.50f, 0.0f, 0.9f);
    m.tube(sh, 0.008f, 5);
    m.cyl(vec3{-0.0745f, 0.820f, 0.0f}, vec3{-0.070f, 0.820f, 0.0f},
          0.007f, 0.007f, 6, true);

    m.st = S(0x151618, M_RUBBER, 0.86f);
    std::vector<vec3> rc = {
        vec3{0.380f, 0.920f, 0.035f},
        vec3{0.200f, 0.915f, 0.010f},
        vec3{-0.100f, 0.870f, 0.006f},
        vec3{-0.250f, 0.800f, 0.004f},
        vec3{-0.285f, 0.690f, 0.004f}
    };
    m.tube(rc, 0.0035f, 4);
    std::vector<vec3> fc = {
        vec3{0.468f, 0.948f, -0.208f},
        vec3{0.512f, 0.905f, -0.112f},
        vec3{0.480f, 0.820f, -0.040f},
        vec3{0.420f, 0.750f, -0.012f},
        vec3{0.398f, 0.712f, 0.0f}
    };
    m.tube(fc, 0.0035f, 4);

    m.X = X0;
}
static void dsBed(MB &m, unsigned cloth){
  if (NightMesh::append<grid_placed_dsBed>(m, 123u, cloth)) return;
    const mat4 X0 = m.X;
    Rng r(417);
    const float MT = 0.630f;
    auto sm = [](float t){ t = clampf(t, 0.f, 1.f); return t*t*(3.f - 2.f*t); };
    auto rectMask = [&](float d, float a, float b){ return 1.f - sm((d - a)/(b - a)); };

    std::vector<float> ph(28);
    for(int i=0;i<28;++i) ph[i] = r.r(0.f, TAU);

    int duvetCol = 0x2f5368, shamCol = 0xcfd8db;
    switch(cloth & 3u){
        case 0u: duvetCol = 0x2f5368; shamCol = 0xcfd8db; break;
        case 1u: duvetCol = 0x964a36; shamCol = 0xe6d2c5; break;
        case 2u: duvetCol = 0x566e57; shamCol = 0xdfe2d0; break;
        default: duvetCol = 0xad8337; shamCol = 0xe9dec7; break;
    }

    m.X = X0;
    m.st = S(0x553725, M_WOOD, 0.72f);
    m.box(vec3{-0.985f, 0.035f, -0.705f}, vec3{0.040f, 0.035f, 0.043f});
    m.box(vec3{-0.985f, 0.035f,  0.705f}, vec3{0.040f, 0.035f, 0.043f});

    m.st = S(0x6b462c, M_WOOD, 0.66f);
    m.roundBox(vec3{-0.985f, 0.520f, -0.705f}, vec3{0.040f, 0.480f, 0.036f}, 0.010f);
    m.roundBox(vec3{-0.985f, 0.520f,  0.705f}, vec3{0.040f, 0.480f, 0.036f}, 0.010f);

    m.st = S(0x70492d, M_WOOD, 0.61f);
    m.ball(vec3{-0.985f, 1.011f, -0.705f}, vec3{0.036f, 0.039f, 0.036f}, 8, 5);
    m.ball(vec3{-0.985f, 1.011f,  0.705f}, vec3{0.036f, 0.039f, 0.036f}, 8, 5);

    m.st = S(0x8a5c37, M_WOOD, 0.62f);
    m.cyl(vec3{-0.947f, 0.795f, -0.705f}, vec3{-0.916f, 0.795f, -0.705f}, 0.012f, 0.009f, 6, true);
    m.cyl(vec3{-0.947f, 0.795f,  0.705f}, vec3{-0.916f, 0.795f,  0.705f}, 0.012f, 0.009f, 6, true);
    m.cyl(vec3{-0.947f, 0.160f, -0.705f}, vec3{-0.916f, 0.160f, -0.705f}, 0.012f, 0.009f, 6, true);
    m.cyl(vec3{-0.947f, 0.160f,  0.705f}, vec3{-0.916f, 0.160f,  0.705f}, 0.012f, 0.009f, 6, true);

    m.st = S(0x2e1d13, M_WOOD, 0.78f);
    m.box(vec3{-1.000f, 0.490f, 0.f}, vec3{0.010f, 0.244f, 0.672f});

    const int plankCols[5] = {0x744b2e, 0x694127, 0x7a5030, 0x70472b, 0x674028};
    for(int k=0;k<5;++k){
        float zc = -0.5408f + 0.2704f*(float)k;
        float xo = (k % 2 == 1) ? 0.0015f : -0.0010f;
        float yo = (k == 2) ? -0.0015f : ((k == 3) ? 0.0020f : 0.f);
        m.st = S(plankCols[k], M_WOOD, 0.66f);
        m.box(vec3{-0.978f + xo, 0.490f + yo, zc}, vec3{0.018f, 0.238f, 0.1312f});
    }

    m.st = S(0x80583a, M_WOOD, 0.62f);
    for(int k=-3;k<=3;++k){
        float zc = 0.2f*(float)k;
        float xo = (k % 2 != 0) ? 0.0020f : -0.0010f;
        m.box(vec3{-0.976f + xo, 0.846f, zc}, vec3{0.014f, 0.118f, 0.032f});
    }

    m.st = S(0x5f3e27, M_WOOD, 0.66f);
    m.box(vec3{-0.977f, 0.722f, 0.f}, vec3{0.023f, 0.020f, 0.672f});
    m.st = S(0x553724, M_WOOD, 0.70f);
    m.box(vec3{-0.977f, 0.248f, 0.f}, vec3{0.023f, 0.020f, 0.672f});

    m.st = S(0x6e482d, M_WOOD, 0.62f);
    std::vector<vec3> tr;
    for(int i=0;i<9;++i){
        float u = (float)i/8.f;
        float z = -0.675f + 1.350f*u;
        float t = z/0.675f;
        float y = 0.976f + 0.040f*(1.f - t*t);
        tr.push_back(vec3{-0.975f, y, z});
    }
    m.tube(tr, 0.028f, 8);

    m.X = X0;
    m.st = S(0x5b3b26, M_WOOD, 0.68f);
    m.roundBox(vec3{0.014f, 0.315f, -0.711f}, vec3{0.965f, 0.085f, 0.026f}, 0.018f);
    m.roundBox(vec3{0.014f, 0.315f,  0.711f}, vec3{0.965f, 0.085f, 0.026f}, 0.018f);

    m.st = S(0x64412a, M_WOOD, 0.66f);
    m.roundBox(vec3{0.975f, 0.310f, 0.f}, vec3{0.020f, 0.065f, 0.690f}, 0.012f);

    m.st = S(0x473023, M_WOOD, 0.78f);
    m.box(vec3{0.012f, 0.300f, 0.f}, vec3{0.955f, 0.060f, 0.680f});

    m.st = S(0x4d3120, M_WOOD, 0.72f);
    m.cyl(vec3{0.952f, 0.f, -0.711f}, vec3{0.952f, 0.242f, -0.711f}, 0.020f, 0.033f, 10, true);
    m.cyl(vec3{0.952f, 0.f,  0.711f}, vec3{0.952f, 0.242f,  0.711f}, 0.020f, 0.033f, 10, true);
    m.st = S(0x4a2f1e, M_WOOD, 0.74f);
    m.cyl(vec3{0.020f, 0.f, -0.711f}, vec3{0.020f, 0.242f, -0.711f}, 0.024f, 0.030f, 8, true);
    m.cyl(vec3{0.020f, 0.f,  0.711f}, vec3{0.020f, 0.242f,  0.711f}, 0.024f, 0.030f, 8, true);

    m.st = S(0xb38c4b, M_METAL, 0.50f, 0.f, 0.82f);
    m.box(vec3{-0.922f, 0.315f, -0.7415f}, vec3{0.060f, 0.052f, 0.006f});
    m.box(vec3{-0.922f, 0.315f,  0.7415f}, vec3{0.060f, 0.052f, 0.006f});
    m.box(vec3{ 0.925f, 0.315f, -0.7415f}, vec3{0.055f, 0.052f, 0.006f});
    m.box(vec3{ 0.925f, 0.315f,  0.7415f}, vec3{0.055f, 0.052f, 0.006f});

    m.st = S(0xcaa45c, M_METAL, 0.46f, 0.f, 0.88f);
    const float rivx[4] = {-0.962f, -0.882f, 0.887f, 0.963f};
    for(int i=0;i<4;++i){
        m.box(vec3{rivx[i], 0.315f, -0.747f}, vec3{0.006f, 0.006f, 0.003f});
        m.box(vec3{rivx[i], 0.315f,  0.747f}, vec3{0.006f, 0.006f, 0.003f});
    }

    m.st = S(0xe6dfd1, M_CLOTH, 0.92f);
    m.roundBox(vec3{0.010f, 0.495f, 0.f}, vec3{0.955f, 0.135f, 0.680f}, 0.032f);

    m.st = S(0xd0c7b5, M_CLOTH, 0.90f);
    m.cyl(vec3{-0.905f, 0.604f, -0.678f}, vec3{-0.365f, 0.604f, -0.678f}, 0.010f, 0.010f, 8, true);
    m.cyl(vec3{-0.905f, 0.604f,  0.678f}, vec3{-0.365f, 0.604f,  0.678f}, 0.010f, 0.010f, 8, true);

    m.st = S(0xe9e2d5, M_CLOTH, 0.91f);
    const float sx0 = -0.910f, sx1 = -0.335f, szh = 0.642f;
    const int SNX = 8, SNZ = 9;
    auto sheetH = [&](float x, float z){
        float mx = rectMask(std::fabs(x + 0.690f), 0.200f, 0.290f);
        float mz1 = rectMask(std::fabs(z + 0.325f), 0.300f, 0.420f);
        float mz2 = rectMask(std::fabs(z - 0.325f), 0.300f, 0.420f);
        float pm = mx * std::max(mz1, mz2);
        float amp = 0.010f * (1.f - 0.90f*pm);
        float wv = 0.50f + 0.24f*std::sin(10.5f*x + 2.7f*z + ph[0])
                        + 0.18f*std::sin(7.2f*z - 5.3f*x + ph[1])
                        + 0.08f*std::sin(21.0f*x + 13.0f*z + ph[2]);
        return 0.6335f + amp*wv;
    };
    for(int i=0;i<SNX;++i){
        float x0 = sx0 + (sx1 - sx0)*(float)i/SNX;
        float x1 = sx0 + (sx1 - sx0)*(float)(i+1)/SNX;
        for(int j=0;j<SNZ;++j){
            float z0 = -szh + 2.f*szh*(float)j/SNZ;
            float z1 = -szh + 2.f*szh*(float)(j+1)/SNZ;
            m.quad(vec3{x0, sheetH(x0,z0), z0}, vec3{x0, sheetH(x0,z1), z1},
                   vec3{x1, sheetH(x1,z1), z1}, vec3{x1, sheetH(x1,z0), z0});
        }
    }

    const int PNX = 7, PNZ = 11;
    auto pillowH = [&](float u, float v, int id){
        float eu = std::max(0.f, 1.f - u*u);
        float ev = std::max(0.f, 1.f - v*v);
        float dome = std::pow(eu, 0.36f) * std::pow(ev, 0.42f);
        float h = 0.0030f + 0.105f*dome;
        float dent = std::exp(-(u*u*3.2f + v*v*1.9f + ((id == 0) ? 0.35f : -0.25f)*u));
        h -= 0.016f*dent*dome;
        float au = std::fabs(u) - 0.93f;
        float av = std::fabs(v) - 0.93f;
        h += 0.020f*std::exp(-(au*au)/0.018f - (av*av)/0.030f);
        float cr = std::sin(5.4f*u + 2.7f*v + ph[5 + id*2]) * std::sin(4.2f*v - 2.6f*u + ph[6 + id*2]);
        h += 0.009f*cr*eu*ev;
        h += 0.005f*std::sin(8.0f*u - 3.0f*v + ph[9])*std::sqrt(eu*ev);
        return std::max(h, 0.0028f);
    };
    for(int id=0;id<2;++id){
        float pz = (id == 0) ? -0.325f : 0.325f;
        float yaw = (id == 0) ? -0.075f : 0.110f;
        m.X = X0 * mTrans(vec3{-0.688f, 0.633f, pz}) * mQuat(qaxis(vec3{0.f,1.f,0.f}, yaw));
        m.st = S(shamCol, M_CLOTH, 0.90f);
        const float hx = 0.198f, hz = 0.305f;
        for(int i=0;i<PNX;++i){
            float u0 = -1.f + 2.f*(float)i/PNX;
            float u1 = -1.f + 2.f*(float)(i+1)/PNX;
            for(int j=0;j<PNZ;++j){
                float v0 = -1.f + 2.f*(float)j/PNZ;
                float v1 = -1.f + 2.f*(float)(j+1)/PNZ;
                vec3 a{u0*hx, pillowH(u0,v0,id), v0*hz};
                vec3 b{u0*hx, pillowH(u0,v1,id), v1*hz};
                vec3 c{u1*hx, pillowH(u1,v1,id), v1*hz};
                vec3 d{u1*hx, pillowH(u1,v0,id), v0*hz};
                m.quad(a,b,c,d);
            }
        }
    }
    m.X = X0;
    m.st = S(duvetCol, M_CLOTH, 0.88f);

    const float xH = -0.405f, xF = 0.945f, xMx = 1.023f;
    const float zS = 0.660f, zMx = 0.748f;
    auto headWave = [&](float z){
        return 0.026f*std::sin(4.1f*z + ph[10]) + 0.012f*std::sin(9.7f*z + ph[11]);
    };
    auto duvetTop = [&](float x, float z){
        float h = 0.664f;
        h += 0.032f*(0.5f + 0.5f*std::sin(6.6f*x + 2.1f*std::sin(2.4f*z + ph[12]) + ph[13]));
        h += 0.026f*(0.5f + 0.5f*std::sin(9.2f*z + 3.0f*x + ph[14]));
        h += 0.019f*(0.5f + 0.5f*std::sin(16.5f*x - 5.2f*z + ph[15]));
        h += 0.010f*(0.5f + 0.5f*std::sin(27.0f*x + 12.0f*z + ph[16]));
        float bx = (x + 0.100f)/0.240f;
        float bunch = std::exp(-bx*bx)*(0.55f + 0.45f*std::sin(10.0f*z + 5.0f*x + ph[17]));
        h += 0.036f*bunch;
        float dd = z - 0.36f*std::sin(2.6f*x + ph[18]) - 0.060f;
        h += 0.042f*std::exp(-(dd*dd)/(0.11f*0.11f))*(0.30f + 0.70f*(0.50f + 0.50f*std::sin(9.0f*x + ph[19])));
        return h;
    };

    const int DXI = 12, DXD = 3, DZI = 11, DZD = 3;
    std::vector<float> xs, zs;
    for(int i=0;i<=DXI;++i) xs.push_back(xH + (xF - xH)*(float)i/DXI);
    for(int i=1;i<=DXD;++i) xs.push_back(xF + (xMx - xF)*(float)i/DXD);
    for(int i=DZD;i>=1;--i) zs.push_back(-(zS + (zMx - zS)*(float)i/DZD));
    for(int i=0;i<=DZI;++i) zs.push_back(-zS + 2.f*zS*(float)i/DZI);
    for(int i=1;i<=DZD;++i) zs.push_back(zS + (zMx - zS)*(float)i/DZD);

    std::vector<std::vector<vec3>> dg(xs.size(), std::vector<vec3>(zs.size()));
    for(size_t i=0;i<xs.size();++i){
        for(size_t j=0;j<zs.size();++j){
            float x0 = xs[i], z0 = zs[j];
            float dx = clampf((x0 - xF)/(xMx - xF), 0.f, 1.f);
            float dz = clampf((std::fabs(z0) - zS)/(zMx - zS), 0.f, 1.f);
            float xw;
            if(dx > 1e-5f){
                float qv = std::pow(1.f - dx, 1.6f);
                xw = xF + (xMx - xF)*(1.f - qv);
                xw += 0.007f*std::sin(18.0f*z0 + ph[20])*std::sin(PI*dx);
                xw = std::min(xw, 1.024f);
            } else {
                xw = x0 + headWave(z0)*std::exp(-std::max(0.f, x0 - xH)/0.22f);
            }
            float zw;
            if(dz > 1e-5f){
                float sgz = (z0 < 0.f) ? -1.f : 1.f;
                float qv = std::pow(1.f - dz, 1.6f);
                float za = zS + (zMx - zS)*(1.f - qv);
                za += 0.0065f*std::sin(17.0f*x0 + ph[21])*std::sin(PI*dz);
                za = std::min(za, 0.749f);
                zw = sgz*za;
            } else {
                zw = z0;
            }
            float H = duvetTop(xw, zw);
            float y;
            if(dx <= 1e-5f && dz <= 1e-5f){
                y = H + r.r(-0.004f, 0.004f);
            } else {
                float d = std::max(dx, dz);
                float s = sm(d);
                float hemS = 0.392f + 0.030f*std::sin(4.4f*x0 + ph[22])
                           + 0.013f*std::sin(11.0f*x0 + ph[23])
                           + 0.006f*std::sin(23.0f*x0 + ph[24]);
                float hemF = 0.405f + 0.025f*std::sin(5.8f*z0 + ph[25])
                           + 0.012f*std::sin(13.0f*z0 + ph[26]);
                float wsum = dx + dz + 1e-5f;
                float hem = (dx*hemF + dz*hemS)/wsum;
                y = H + (hem - H)*s;
                y += 0.011f*std::sin(14.0f*x0 + 8.0f*z0 + ph[27])*std::sin(PI*d);
                y = clampf(y, 0.335f, 0.860f);
            }
            dg[i][j] = vec3{xw, y, zw};
        }
    }
    for(size_t i=0;i+1<xs.size();++i){
        for(size_t j=0;j+1<zs.size();++j){
            m.quad(dg[i][j], dg[i][j+1], dg[i+1][j+1], dg[i+1][j]);
        }
    }

    std::vector<vec3> edge;
    for(int k=0;k<9;++k){
        float z = -zS + 2.f*zS*(float)k/8.f;
        float xw = xH + headWave(z);
        float yt = duvetTop(xw, z);
        edge.push_back(vec3{xw, yt - 0.014f, z});
    }
    m.tube(edge, 0.022f, 8);

    m.X = X0;
    m.st = S(0x4b3121, M_WOOD, 0.74f);
    m.box(vec3{-0.795f, 0.112f, 0.987f}, vec3{0.160f, 0.011f, 0.172f});

    m.st = S(0x533723, M_WOOD, 0.72f);
    m.cyl(vec3{-0.955f, 0.f, 0.820f}, vec3{-0.955f, 0.215f, 0.820f}, 0.016f, 0.027f, 8, true);
    m.cyl(vec3{-0.955f, 0.f, 1.154f}, vec3{-0.955f, 0.215f, 1.154f}, 0.016f, 0.027f, 8, true);
    m.cyl(vec3{-0.635f, 0.f, 0.820f}, vec3{-0.635f, 0.215f, 0.820f}, 0.016f, 0.027f, 8, true);
    m.cyl(vec3{-0.635f, 0.f, 1.154f}, vec3{-0.635f, 0.215f, 1.154f}, 0.016f, 0.027f, 8, true);

    m.st = S(0x5d3d27, M_WOOD, 0.67f);
    m.roundBox(vec3{-0.795f, 0.356f, 0.987f}, vec3{0.185f, 0.147f, 0.200f}, 0.010f);
    m.st = S(0x6d472d, M_WOOD, 0.62f);
    m.roundBox(vec3{-0.795f, 0.523f, 0.987f}, vec3{0.205f, 0.022f, 0.225f}, 0.012f);
    m.st = S(0x7a5234, M_WOOD, 0.64f);
    m.roundBox(vec3{-0.602f, 0.360f, 0.987f}, vec3{0.011f, 0.102f, 0.166f}, 0.007f);
    m.st = S(0xb28b4d, M_METAL, 0.47f, 0.f, 0.85f);
    m.cyl(vec3{-0.592f, 0.360f, 0.987f}, vec3{-0.563f, 0.360f, 0.987f}, 0.022f, 0.016f, 10, true);

    const float lx = -0.872f, lz = 1.086f;
    m.st = S(0xba9555, M_METAL, 0.46f, 0.f, 0.86f);
    m.cyl(vec3{lx, 0.545f, lz}, vec3{lx, 0.562f, lz}, 0.083f, 0.068f, 12, true);

    m.st = S(0x35574f, M_PLAIN, 0.48f, 0.f, 0.08f);
    m.cyl(vec3{lx, 0.560f, lz}, vec3{lx, 0.615f, lz}, 0.048f, 0.065f, 10, true);
    m.cyl(vec3{lx, 0.614f, lz}, vec3{lx, 0.690f, lz}, 0.065f, 0.032f, 10, true);

    m.st = S(0xba9555, M_METAL, 0.46f, 0.f, 0.86f);
    m.cyl(vec3{lx, 0.688f, lz}, vec3{lx, 0.712f, lz}, 0.030f, 0.023f, 8, true);
    m.cyl(vec3{lx, 0.710f, lz}, vec3{lx, 0.842f, lz}, 0.0105f, 0.0105f, 8, true);
    m.st = S(0x5c5146, M_METAL, 0.55f, 0.f, 0.55f);
    m.cyl(vec3{lx, 0.800f, lz}, vec3{lx, 0.848f, lz}, 0.020f, 0.026f, 10, true);

    m.st = S(0xfff0c8, M_PLAIN, 0.50f, 1.0f);
    m.ball(vec3{lx, 0.892f, lz}, vec3{0.034f, 0.047f, 0.034f}, 8, 5);

    m.st = S(0xba9555, M_METAL, 0.50f, 0.f, 0.82f);
    for(int k=0;k<3;++k){
        float a = TAU*(float)k/3.f + 0.35f;
        vec3 pa{lx + 0.024f*std::cos(a), 0.842f, lz + 0.024f*std::sin(a)};
        vec3 pb{lx + 0.132f*std::cos(a), 0.866f, lz + 0.132f*std::sin(a)};
        m.cyl(pa, pb, 0.0035f, 0.0035f, 5, true);
    }

    const int SEG = 16;
    const float sy0 = 0.830f, sy1 = 1.000f;
    const float ro0 = 0.142f, ro1 = 0.092f, ri0 = 0.1375f, ri1 = 0.0875f;
    m.st = S(0xf1e1c2, M_CLOTH, 0.78f, 0.55f);
    for(int i=0;i<SEG;++i){
        float a0 = TAU*(float)i/SEG, a1 = TAU*(float)(i+1)/SEG;
        vec3 oB0{lx + ro0*std::cos(a0), sy0, lz + ro0*std::sin(a0)};
        vec3 oB1{lx + ro0*std::cos(a1), sy0, lz + ro0*std::sin(a1)};
        vec3 oT0{lx + ro1*std::cos(a0), sy1, lz + ro1*std::sin(a0)};
        vec3 oT1{lx + ro1*std::cos(a1), sy1, lz + ro1*std::sin(a1)};
        m.quad(oB0, oT0, oT1, oB1);
    }
    m.st = S(0xffe4ad, M_CLOTH, 0.80f, 0.95f);
    for(int i=0;i<SEG;++i){
        float a0 = TAU*(float)i/SEG, a1 = TAU*(float)(i+1)/SEG;
        vec3 iB0{lx + ri0*std::cos(a0), sy0, lz + ri0*std::sin(a0)};
        vec3 iB1{lx + ri0*std::cos(a1), sy0, lz + ri0*std::sin(a1)};
        vec3 iT0{lx + ri1*std::cos(a0), sy1, lz + ri1*std::sin(a0)};
        vec3 iT1{lx + ri1*std::cos(a1), sy1, lz + ri1*std::sin(a1)};
        m.quad(iB0, iB1, iT1, iT0);
    }
    m.st = S(0xba9555, M_METAL, 0.46f, 0.f, 0.86f);
    for(int i=0;i<SEG;++i){
        float a0 = TAU*(float)i/SEG, a1 = TAU*(float)(i+1)/SEG;
        vec3 oB0{lx + ro0*std::cos(a0), sy0, lz + ro0*std::sin(a0)};
        vec3 oB1{lx + ro0*std::cos(a1), sy0, lz + ro0*std::sin(a1)};
        vec3 oT0{lx + ro1*std::cos(a0), sy1, lz + ro1*std::sin(a0)};
        vec3 oT1{lx + ro1*std::cos(a1), sy1, lz + ro1*std::sin(a1)};
        vec3 iB0{lx + ri0*std::cos(a0), sy0, lz + ri0*std::sin(a0)};
        vec3 iB1{lx + ri0*std::cos(a1), sy0, lz + ri0*std::sin(a1)};
        vec3 iT0{lx + ri1*std::cos(a0), sy1, lz + ri1*std::sin(a0)};
        vec3 iT1{lx + ri1*std::cos(a1), sy1, lz + ri1*std::sin(a1)};
        m.quad(oB0, oB1, iB1, iB0);
        m.quad(oT0, iT0, iT1, oT1);
    }

    m.st = S(0xba9555, M_METAL, 0.50f, 0.f, 0.82f);
    for(int k=0;k<3;++k){
        float a = TAU*(float)k/3.f + 0.90f;
        vec3 pa{lx + 0.091f*std::cos(a), 0.997f, lz + 0.091f*std::sin(a)};
        vec3 pb{lx + 0.011f*std::cos(a), 1.003f, lz + 0.011f*std::sin(a)};
        m.cyl(pa, pb, 0.0032f, 0.0032f, 5, true);
    }
    m.st = S(0xba9555, M_METAL, 0.46f, 0.f, 0.86f);
    m.cyl(vec3{lx, 0.995f, lz}, vec3{lx, 1.038f, lz}, 0.017f, 0.008f, 8, true);

    m.X = X0 * mTrans(vec3{-0.710f, 0.545f, 0.895f}) * mQuat(qaxis(vec3{0.f,1.f,0.f}, 0.30f));
    m.st = S(0x6a2730, M_CLOTH, 0.72f);
    m.box(vec3{0.f, 0.002f, 0.f}, vec3{0.075f, 0.002f, 0.108f});
    m.box(vec3{0.f, 0.032f, 0.f}, vec3{0.075f, 0.002f, 0.108f});
    m.st = S(0x5b2128, M_CLOTH, 0.75f);
    m.cyl(vec3{-0.075f, 0.0165f, -0.108f}, vec3{-0.075f, 0.0165f, 0.108f}, 0.0165f, 0.0165f, 8, true);
    m.st = S(0xe5dbc4, M_PLAIN, 0.90f);
    m.box(vec3{0.0005f, 0.017f, 0.f}, vec3{0.0705f, 0.013f, 0.104f});
    m.st = S(0xc7a252, M_METAL, 0.46f, 0.f, 0.80f);
    m.box(vec3{-0.006f, 0.0343f, 0.f}, vec3{0.038f, 0.0013f, 0.056f});

    m.X = X0;
}
static void dsBookcase(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsBookcase>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;

    const int pal[16] = {
        0x3F566A, 0x5B6B55, 0x6E3D3A, 0x9A7B45,
        0xB7A789, 0x4A5560, 0x4E5940, 0x8A503B,
        0x30414F, 0xA28C62, 0x35595A, 0x5A4357,
        0x6B6B67, 0x8B6E4E, 0x7C4A3F, 0x536873
    };

    Finish wood = S(0x6B4A2E, M_WOOD, 0.72f);
    Finish woodDark = S(0x4A3320, M_WOOD, 0.80f);
    Finish woodLight = S(0x7D5A37, M_WOOD, 0.66f);
    Finish backWood = S(0x45301E, M_WOOD, 0.82f);
    Finish iron = S(0x3D3832, M_METAL, 0.55f, 0.0f, 0.60f);
    Finish brass = S(0x9A8148, M_METAL, 0.50f, 0.0f, 0.65f);

    m.X = X0;
    m.st = wood;
    m.box(vec3{0.170f, 0.985f, -0.588f}, vec3{0.158f, 0.985f, 0.012f});
    m.box(vec3{0.170f, 0.985f,  0.588f}, vec3{0.158f, 0.985f, 0.012f});
    m.st = backWood;
    m.box(vec3{0.006f, 0.985f, 0.000f}, vec3{0.006f, 0.985f, 0.600f});
    m.st = woodDark;
    for (int i = -1; i <= 1; ++i) {
        float bz = (float)i * 0.30f;
        m.box(vec3{0.015f, 1.035f, bz}, vec3{0.003f, 0.935f, 0.018f});
    }
    m.st = woodLight;
    m.box(vec3{0.333f, 1.020f, -0.588f}, vec3{0.005f, 0.950f, 0.012f});
    m.box(vec3{0.333f, 1.020f,  0.588f}, vec3{0.005f, 0.950f, 0.012f});

    m.st = iron;
    for (int i = 0; i < 5; ++i) {
        float ry = 0.085f + 0.38f * (float)i;
        m.cyl(vec3{0.334f, ry, -0.588f}, vec3{0.340f, ry, -0.588f}, 0.0042f, 0.0042f, 6, true);
        m.cyl(vec3{0.334f, ry,  0.588f}, vec3{0.340f, ry,  0.588f}, 0.0042f, 0.0042f, 6, true);
    }

    m.X = X0;
    m.st = woodDark;
    m.box(vec3{0.170f, 0.035f, 0.000f}, vec3{0.148f, 0.035f, 0.566f});
    m.st = wood;
    m.box(vec3{0.171f, 0.085f, 0.000f}, vec3{0.159f, 0.015f, 0.576f});
    m.st = woodLight;
    m.box(vec3{0.334f, 0.0885f, 0.000f}, vec3{0.004f, 0.0185f, 0.576f});

    for (int i = 0; i < 4; ++i) {
        float top = 0.48f + 0.38f * (float)i;
        m.st = wood;
        m.X = X0;
        m.box(vec3{0.171f, top - 0.015f, 0.000f}, vec3{0.159f, 0.015f, 0.576f});
        m.st = woodLight;
        m.box(vec3{0.334f, top - 0.0115f, 0.000f}, vec3{0.004f, 0.0185f, 0.576f});
    }

    m.X = X0;
    m.st = wood;
    m.roundBox(vec3{0.170f, 1.985f, 0.000f}, vec3{0.170f, 0.015f, 0.600f}, 0.006f);
    m.st = woodLight;
    m.box(vec3{0.331f, 1.957f, 0.000f}, vec3{0.005f, 0.013f, 0.576f});
    m.st = brass;
    m.box(vec3{0.339f, 0.8485f, -0.34f}, vec3{0.001f, 0.010f, 0.045f});

    auto addSpineLabel = [&](float d2, float h2, float w2, int kind) {
        if (kind == 1) {
            m.st = S((r.i(3) == 0) ? 0xCDBE96 : 0xC2B086, M_PLAIN, 0.82f);
            float lh = h2 * 0.20f;
            if (lh < 0.010f) lh = 0.010f;
            if (lh > 0.032f) lh = 0.032f;
            m.box(vec3{d2 + 0.0010f, h2 * 0.30f, 0.0f}, vec3{0.0012f, lh, w2 * 0.55f});
        } else if (kind == 2) {
            m.st = S(0x9A804A, M_PLAIN, 0.60f);
            float by = h2 - 0.020f;
            if (by > 0.012f) {
                m.box(vec3{d2 + 0.0008f, by, 0.0f}, vec3{0.0010f, 0.0055f, w2 * 0.72f});
                m.box(vec3{d2 + 0.0008f, -by, 0.0f}, vec3{0.0010f, 0.0055f, w2 * 0.72f});
            }
        }
    };

    auto addUprightBook = [&](float &z, float zEnd, float baseY, float hmin, float hmax, bool allowThick) -> bool {
        float w = r.r(0.020f, 0.048f);
        if (allowThick && r.chance(0.14f)) w = r.r(0.052f, 0.068f);
        if (z + w > zEnd) return false;
        float h = r.r(hmin, hmax);
        if (r.chance(0.16f) && h > 0.21f) h = r.r(0.155f, 0.195f);
        float d = r.r(0.145f, 0.225f);
        if (r.chance(0.22f)) d = r.r(0.115f, 0.150f);
        float xBack = 0.042f + r.r(0.0f, 0.014f);
        float xc = xBack + d * 0.5f;
        float zc = z + w * 0.5f;
        float yc = baseY + h * 0.5f - 0.0005f;
        int ci = r.i(16);
        float rough = r.r(0.62f, 0.86f);
        bool cloth = r.chance(0.62f);
        m.st = S(pal[ci], cloth ? M_CLOTH : M_PLAIN, rough);
        m.X = X0 * mTrans(vec3{xc, yc, zc});
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{d * 0.5f, h * 0.5f, w * 0.5f});
        int lk = r.i(100);
        int kind = (lk < 42) ? 1 : ((lk < 52) ? 2 : 0);
        addSpineLabel(d * 0.5f, h * 0.5f, w * 0.5f, kind);
        z += w + r.r(0.0015f, 0.0065f);
        return true;
    };

    auto addTiltGroup = [&](float &z, float zEnd, float baseY, float hmin, float hmax, int dir) -> bool {
        float phi = r.r(0.10f, 0.20f);
        float sn = std::sin(phi);
        float cs = std::cos(phi);
        float wt = r.r(0.022f, 0.042f);
        float ht = r.r(hmin, hmax - 0.025f);
        if (ht < 0.195f) ht = 0.195f;
        float foot = ht * sn + wt * cs;
        float ws = r.r(0.026f, 0.045f);
        float needed = foot + ws + 0.012f;
        if (z + needed > zEnd) return false;
        float hsNeed = ht * cs + 0.018f;
        float hsMin = (hmin > hsNeed) ? hmin : hsNeed;
        if (hsMin > hmax) hsMin = hmax;
        float hs = r.r(hsMin, hmax);
        if (hs < hsNeed) hs = hsNeed;

        float dt = r.r(0.150f, 0.215f);
        float xBackT = 0.044f + r.r(0.0f, 0.012f);
        float xcT = xBackT + dt * 0.5f;
        float h2 = ht * 0.5f;
        float w2 = wt * 0.5f;
        float ycT = baseY + h2 * cs + w2 * sn - 0.0005f;

        float zTilt = 0.0f;
        float zcSup = 0.0f;
        float endZ = z;
        if (dir > 0) {
            float supZ = z + foot + 0.005f;
            zTilt = supZ - (h2 * sn + w2 * cs);
            zcSup = supZ + ws * 0.5f;
            endZ = supZ + ws;
        } else {
            float supZ = z + ws;
            zTilt = supZ + (h2 * sn + w2 * cs);
            zcSup = supZ - ws * 0.5f;
            endZ = supZ + foot;
        }

        int ciT = r.i(16);
        float roughT = r.r(0.62f, 0.86f);
        m.st = S(pal[ciT], r.chance(0.60f) ? M_CLOTH : M_PLAIN, roughT);
        float ang = (dir > 0) ? phi : -phi;
        m.X = X0 * mTrans(vec3{xcT, ycT, zTilt}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, ang));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{dt * 0.5f, h2, w2});
        int lkT = r.i(100);
        addSpineLabel(dt * 0.5f, h2, w2, (lkT < 42) ? 1 : ((lkT < 52) ? 2 : 0));

        float ds = r.r(0.150f, 0.220f);
        float xBackS = 0.044f + r.r(0.0f, 0.012f);
        float xcS = xBackS + ds * 0.5f;
        float ycS = baseY + hs * 0.5f - 0.0005f;
        int ciS = r.i(16);
        m.st = S(pal[ciS], r.chance(0.60f) ? M_CLOTH : M_PLAIN, r.r(0.62f, 0.86f));
        m.X = X0 * mTrans(vec3{xcS, ycS, zcSup});
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{ds * 0.5f, hs * 0.5f, ws * 0.5f});
        int lkS = r.i(100);
        addSpineLabel(ds * 0.5f, hs * 0.5f, ws * 0.5f, (lkS < 42) ? 1 : ((lkS < 52) ? 2 : 0));

        z = endZ + r.r(0.002f, 0.005f);
        return true;
    };

    auto fillRow = [&](float zStart, float zEnd, float baseY, float hmin, float hmax, float tiltChance, bool allowThick) {
        float z = zStart;
        while (z < zEnd) {
            if (r.chance(tiltChance)) {
                int dir = r.chance(0.62f) ? 1 : -1;
                if (addTiltGroup(z, zEnd, baseY, hmin, hmax, dir)) continue;
            }
            if (!addUprightBook(z, zEnd, baseY, hmin, hmax, allowThick)) break;
        }
    };

    fillRow(-0.555f, 0.245f, 0.10f, 0.215f, 0.300f, 0.13f, true);
    fillRow( 0.470f, 0.560f, 0.10f, 0.200f, 0.270f, 0.00f, false);
    fillRow(-0.555f, 0.165f, 0.48f, 0.200f, 0.290f, 0.14f, true);
    fillRow(-0.555f, 0.235f, 0.86f, 0.190f, 0.285f, 0.13f, false);
    fillRow( 0.480f, 0.565f, 0.86f, 0.190f, 0.260f, 0.00f, false);
    fillRow(-0.555f, 0.215f, 1.24f, 0.210f, 0.295f, 0.15f, true);
    fillRow( 0.500f, 0.565f, 1.24f, 0.200f, 0.260f, 0.00f, false);
    fillRow(-0.555f, 0.070f, 1.62f, 0.200f, 0.290f, 0.16f, true);
    fillRow( 0.395f, 0.560f, 1.62f, 0.200f, 0.270f, 0.00f, false);

    float stackY = 1.62f;
    for (int i = 0; i < 3; ++i) {
        float wY = r.r(0.028f, 0.040f);
        float hZ = r.r(0.215f, 0.250f);
        float dX = r.r(0.155f, 0.215f);
        float yaw = r.r(-0.045f, 0.045f);
        float xBack = 0.050f + r.r(0.0f, 0.012f);
        float zc = 0.232f + r.r(-0.008f, 0.008f);
        float xc = xBack + dX * 0.5f;
        float yc = stackY + wY * 0.5f - 0.0005f;
        int ci = r.i(16);
        m.st = S(pal[ci], r.chance(0.65f) ? M_CLOTH : M_PLAIN, r.r(0.62f, 0.84f));
        m.X = X0 * mTrans(vec3{xc, yc, zc}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{dX * 0.5f, wY * 0.5f, hZ * 0.5f});
        if (r.chance(0.70f)) {
            m.st = S(0xCDBE96, M_PLAIN, 0.82f);
            float lz = r.r(-0.35f, 0.35f) * hZ;
            m.box(vec3{dX * 0.5f + 0.0010f, 0.0f, lz}, vec3{0.0012f, wY * 0.30f, hZ * 0.13f});
        }
        stackY += wY;
    }
    m.X = X0;

    auto addFrame = [&](float baseY, float zc, float wZ, float hY, float lean, float xf, bool gold) {
        Finish frameMat = gold ? S(0x9A824C, M_METAL, 0.50f, 0.0f, 0.62f) : S(0x4C3524, M_WOOD, 0.62f);
        Finish backMat = S(0x3A2A1C, M_WOOD, 0.78f);
        Finish photoMat = gold ? S(0x8B968E, M_PLAIN, 0.78f) : S(0xB8A98A, M_PLAIN, 0.80f);
        Finish motifMat = gold ? S(0x566350, M_PLAIN, 0.82f) : S(0x6E6652, M_PLAIN, 0.82f);
        float snL = std::sin(lean);
        float csL = std::cos(lean);
        float yf = baseY + hY * 0.5f * csL + 0.012f * snL - 0.0005f;
        m.X = X0 * mTrans(vec3{xf, yf, zc}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, lean));

        m.st = backMat;
        m.box(vec3{-0.004f, 0.0f, 0.0f}, vec3{0.008f, hY * 0.5f, wZ * 0.5f});
        m.st = frameMat;
        m.box(vec3{0.011f,  (hY * 0.5f - 0.014f), 0.0f}, vec3{0.007f, 0.014f, wZ * 0.5f});
        m.box(vec3{0.011f, -(hY * 0.5f - 0.014f), 0.0f}, vec3{0.007f, 0.014f, wZ * 0.5f});
        float sideH = hY * 0.5f - 0.028f;
        if (sideH > 0.01f) {
            m.box(vec3{0.011f, 0.0f,  (wZ * 0.5f - 0.012f)}, vec3{0.007f, sideH, 0.012f});
            m.box(vec3{0.011f, 0.0f, -(wZ * 0.5f - 0.012f)}, vec3{0.007f, sideH, 0.012f});
        }
        m.st = photoMat;
        float phY = hY * 0.5f - 0.024f;
        float phZ = wZ * 0.5f - 0.020f;
        m.box(vec3{0.0055f, 0.0f, 0.0f}, vec3{0.0015f, phY, phZ});
        m.st = motifMat;
        m.box(vec3{0.0076f, -phY * 0.28f,  phZ * 0.10f}, vec3{0.0008f, phY * 0.40f, phZ * 0.40f});
        if (gold) {
            m.box(vec3{0.0076f, phY * 0.56f, -phZ * 0.20f}, vec3{0.0008f, phY * 0.18f, phZ * 0.24f});
        } else {
            m.box(vec3{0.0076f, phY * 0.56f,  phZ * 0.25f}, vec3{0.0008f, phY * 0.18f, phZ * 0.20f});
        }

        float lx = -0.012f;
        float ly = hY * 0.18f;
        float ax = xf + lx * csL - ly * snL;
        float ay = yf + lx * snL + ly * csL;
        float fxp = xf - 0.062f;
        float fyp = baseY + 0.002f;
        float vx = fxp - ax;
        float vy = fyp - ay;
        float len = std::sqrt(vx * vx + vy * vy);
        if (len > 0.01f) {
            float ang = std::atan2(vy, vx);
            m.st = backMat;
            m.X = X0 * mTrans(vec3{(ax + fxp) * 0.5f, (ay + fyp) * 0.5f, zc})
                * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, ang));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{len * 0.5f + 0.004f, 0.0035f, 0.016f});
        }
        m.X = X0;
    };

    addFrame(0.10f, 0.365f, 0.15f, 0.19f, 0.080f, 0.205f, false);
    addFrame(1.24f, 0.370f, 0.20f, 0.25f, 0.085f, 0.205f, true);

    float rX = 0.205f;
    float rZ = 0.380f;
    m.X = X0;
    m.st = S(0x5A3B26, M_WOOD, 0.60f);
    m.roundBox(vec3{rX, 0.600f, rZ}, vec3{0.080f, 0.102f, 0.175f}, 0.014f);

    m.st = S(0x2E2A26, M_RUBBER, 0.78f);
    float fxr[2] = {0.165f, 0.245f};
    float fzr[2] = {0.245f, 0.515f};
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            m.box(vec3{fxr[i], 0.4930f, fzr[j]}, vec3{0.016f, 0.0135f, 0.016f});
        }
    }

    m.st = brass;
    m.box(vec3{rX, 0.704f, rZ - 0.115f}, vec3{0.012f, 0.006f, 0.014f});
    m.box(vec3{rX, 0.704f, rZ + 0.115f}, vec3{0.012f, 0.006f, 0.014f});
    m.st = S(0x4A3222, M_WOOD, 0.62f);
    m.tube(std::vector<vec3>{
        vec3{rX, 0.700f, rZ - 0.115f},
        vec3{rX, 0.741f, rZ - 0.090f},
        vec3{rX, 0.751f, rZ},
        vec3{rX, 0.741f, rZ + 0.090f},
        vec3{rX, 0.700f, rZ + 0.115f}
    }, 0.0070f, 6);

    m.st = S(0xB3A17D, M_CLOTH, 0.92f);
    m.cyl(vec3{0.283f, 0.607f, 0.307f}, vec3{0.291f, 0.607f, 0.307f}, 0.057f, 0.057f, 12, true);
    m.st = brass;
    float gy[3] = {0.577f, 0.607f, 0.637f};
    for (int i = 0; i < 3; ++i) {
        m.box(vec3{0.2928f, gy[i], 0.307f}, vec3{0.0022f, 0.0025f, 0.043f});
    }

    m.box(vec3{0.2865f, 0.632f, 0.467f}, vec3{0.0035f, 0.043f, 0.058f});
    m.st = S(0xD8C8A2, M_PLAIN, 0.72f);
    m.box(vec3{0.2915f, 0.632f, 0.467f}, vec3{0.0018f, 0.035f, 0.050f});
    m.st = S(0x8A3A32, M_PLAIN, 0.70f);
    m.X = X0 * mTrans(vec3{0.2941f, 0.632f, 0.467f}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, 0.55f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0010f, 0.0018f, 0.030f});

    m.X = X0;
    m.st = S(0x2E2A26, M_RUBBER, 0.78f);
    m.cyl(vec3{0.283f, 0.553f, 0.440f}, vec3{0.304f, 0.553f, 0.440f}, 0.014f, 0.014f, 10, true);
    m.cyl(vec3{0.283f, 0.553f, 0.500f}, vec3{0.304f, 0.553f, 0.500f}, 0.014f, 0.014f, 10, true);

    float vx0 = 0.185f;
    float vz0 = 0.370f;
    float vy0 = 0.860f;
    m.X = X0;
    m.st = S(0x7E8D82, M_PLAIN, 0.48f);
    m.cyl(vec3{vx0, vy0 - 0.0005f, vz0}, vec3{vx0, vy0 + 0.035f, vz0}, 0.048f, 0.058f, 12, true);
    m.ball(vec3{vx0, vy0 + 0.100f, vz0}, vec3{0.076f, 0.085f, 0.076f}, 12, 8);
    m.cyl(vec3{vx0, vy0 + 0.165f, vz0}, vec3{vx0, vy0 + 0.225f, vz0}, 0.042f, 0.030f, 10, true);
    m.cyl(vec3{vx0, vy0 + 0.220f, vz0}, vec3{vx0, vy0 + 0.245f, vz0}, 0.030f, 0.040f, 10, true);
    m.st = S(0xC6B892, M_PLAIN, 0.62f);
    m.cyl(vec3{vx0, vy0 + 0.130f, vz0}, vec3{vx0, vy0 + 0.142f, vz0}, 0.0735f, 0.0695f, 12, true);
    m.st = S(0x2C3230, M_PLAIN, 0.75f);
    m.cyl(vec3{vx0, vy0 + 0.2435f, vz0}, vec3{vx0, vy0 + 0.2455f, vz0}, 0.027f, 0.027f, 10, true);

    m.st = S(0x5E6B4A, M_PLAIN, 0.86f);
    m.X = X0;
    m.tube(std::vector<vec3>{
        vec3{vx0 - 0.012f, vy0 + 0.200f, vz0 - 0.008f},
        vec3{vx0 - 0.020f, vy0 + 0.252f, vz0 - 0.014f},
        vec3{vx0 - 0.048f, vy0 + 0.278f, vz0 - 0.042f},
        vec3{vx0 - 0.057f, vy0 + 0.287f, vz0 - 0.054f}
    }, 0.0034f, 5);
    m.tube(std::vector<vec3>{
        vec3{vx0 + 0.006f, vy0 + 0.200f, vz0 + 0.004f},
        vec3{vx0 + 0.009f, vy0 + 0.258f, vz0 + 0.008f},
        vec3{vx0 + 0.008f, vy0 + 0.288f, vz0 + 0.014f},
        vec3{vx0 + 0.010f, vy0 + 0.298f, vz0 + 0.018f}
    }, 0.0034f, 5);
    m.tube(std::vector<vec3>{
        vec3{vx0 + 0.014f, vy0 + 0.200f, vz0 + 0.009f},
        vec3{vx0 + 0.018f, vy0 + 0.250f, vz0 + 0.016f},
        vec3{vx0 + 0.044f, vy0 + 0.276f, vz0 + 0.044f},
        vec3{vx0 + 0.053f, vy0 + 0.285f, vz0 + 0.056f}
    }, 0.0034f, 5);

    m.st = S(0xA36C6A, M_CLOTH, 0.82f);
    m.ball(vec3{vx0 - 0.058f, vy0 + 0.291f, vz0 - 0.055f}, vec3{0.015f, 0.015f, 0.015f}, 7, 5);
    m.st = S(0xC8B78E, M_CLOTH, 0.84f);
    m.ball(vec3{vx0 + 0.010f, vy0 + 0.303f, vz0 + 0.018f}, vec3{0.017f, 0.016f, 0.017f}, 7, 5);
    m.st = S(0xB38E4A, M_CLOTH, 0.80f);
    m.ball(vec3{vx0 + 0.053f, vy0 + 0.290f, vz0 + 0.056f}, vec3{0.014f, 0.014f, 0.014f}, 7, 5);

    m.X = X0;
}
static void dsDresser(MB &m){
  if (NightMesh::append<grid_placed_dsDresser>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(0xD5E5);
    const float PI2 = PI * 0.5f;

    auto bx=[&](vec3 c,vec3 h){ m.box(c,h); };
    auto cyl=[&](vec3 a,vec3 b,float ra,float rb,int s=12,bool cap=true){ m.cyl(a,b,ra,rb,s,cap); };
    auto at=[&](vec3 t,float yaw=0.f,float roll=0.f){
        mat4 M = X0 * mTrans(t);
        if(yaw!=0.f) M = M * mQuat(qaxis(vec3{0,1,0},yaw));
        if(roll!=0.f) M = M * mQuat(qaxis(vec3{0,0,1},roll));
        m.X = M;
    };
    auto book=[&](vec3 p,float D,float T,float W,float yaw,unsigned col,bool band,bool label){
        at(p,yaw,0.f);
        m.st = S(col,M_CLOTH,0.82f);
        bx(vec3{0,0.003f,0},vec3{D*0.5f,0.003f,W*0.5f});
        bx(vec3{0,T-0.003f,0},vec3{D*0.5f,0.003f,W*0.5f});
        bx(vec3{D*0.5f-0.007f,T*0.5f,0},vec3{0.007f,T*0.5f-0.0005f,W*0.5f});
        m.st = S(0xDCCBAA,M_PLAIN,0.9f);
        bx(vec3{-0.002f,T*0.5f,0},vec3{D*0.5f-0.006f,T*0.5f-0.006f,W*0.5f-0.006f});
        if(band){
            m.st = S(col,M_CLOTH,0.82f);
            bx(vec3{D*0.5f+0.0008f,T*0.30f,0},vec3{0.0018f,0.0028f,W*0.5f+0.001f});
            bx(vec3{D*0.5f+0.0008f,T*0.70f,0},vec3{0.0018f,0.0028f,W*0.5f+0.001f});
        }
        if(label){
            m.st = S(0xC8A55A,M_METAL,0.5f,0.f,0.65f);
            bx(vec3{D*0.5f+0.0008f,T*0.50f,0},vec3{0.0018f,T*0.14f,W*0.20f});
        }
        m.X = X0;
    };
    auto pull=[&](float yc,float zc,float xf){
        float w=0.033f;
        m.st = S(0xB4904F,M_METAL,0.5f,0.f,0.8f);
        for(int s=-1;s<=1;s+=2){
            float z = zc + s*w;
            cyl(vec3{xf,yc+0.012f,z},vec3{xf+0.003f,yc+0.012f,z},0.010f,0.010f,8,true);
            cyl(vec3{xf+0.0025f,yc+0.012f,z},vec3{xf+0.0075f,yc+0.012f,z},0.0042f,0.0042f,5,false);
        }
        std::vector<vec3> p = {
            {xf+0.0085f,yc+0.010f,zc-w},
            {xf+0.0085f,yc-0.014f,zc-w*0.55f},
            {xf+0.0085f,yc-0.022f,zc},
            {xf+0.0085f,yc-0.014f,zc+w*0.55f},
            {xf+0.0085f,yc+0.010f,zc+w}
        };
        m.tube(p,0.0030f,6);
    };
    auto drawer=[&](float yc,float xf){
        float W=0.475f, H=0.070f, T=0.020f;
        float rh=0.026f, sw=0.040f;
        m.st = S(0x6E4529,M_WOOD,0.62f);
        bx(vec3{xf-0.01f,yc+H-rh*0.5f,0},vec3{0.010f,rh*0.5f,W});
        bx(vec3{xf-0.01f,yc-H+rh*0.5f,0},vec3{0.010f,rh*0.5f,W});
        for(int s=-1;s<=1;s+=2)
            bx(vec3{xf-0.01f,yc,s*(W-sw*0.5f)},vec3{0.010f,H-rh,sw*0.5f});
        float xp = xf-0.011f;
        m.st = S(0x7C5030,M_WOOD,0.66f);
        bx(vec3{xp,yc,0},vec3{0.007f,H-rh,W-sw});
        m.st = S(0x4B2F1C,M_WOOD,0.64f);
        bx(vec3{xf+0.0006f,yc-0.030f,0},vec3{0.0022f,0.0022f,W-sw-0.008f});
        float xfld = xf-0.004f;
        m.st = S(0xB4904F,M_METAL,0.5f,0.f,0.8f);
        cyl(vec3{xfld,yc,0},vec3{xfld+0.0020f,yc,0},0.0115f,0.0115f,8,true);
        m.st = S(0x1A120B,M_PLAIN,0.9f);
        bx(vec3{xfld+0.0024f,yc+0.001f,0},vec3{0.0006f,0.0055f,0.0016f});
        cyl(vec3{xfld+0.0024f,yc+0.0065f,0},vec3{xfld+0.0030f,yc+0.0065f,0},0.0022f,0.0022f,6,true);
        pull(yc,-0.245f,xfld);
        pull(yc, 0.245f,xfld);
    };

    // ---- Fuesse ----
    for(int ix=-1;ix<=1;ix+=2) for(int iz=-1;iz<=1;iz+=2){
        float x = ix<0 ? -0.158f : 0.138f;
        float z = iz*0.455f;
        m.st = S(0x51331F,M_WOOD,0.68f);
        cyl(vec3{x,0.0f,z},vec3{x,0.014f,z},0.039f,0.041f,10,true);
        cyl(vec3{x,0.014f,z},vec3{x,0.052f,z},0.044f,0.052f,10,false);
        cyl(vec3{x,0.052f,z},vec3{x,0.086f,z},0.052f,0.044f,10,false);
        cyl(vec3{x,0.086f,z},vec3{x,0.103f,z},0.044f,0.036f,10,false);
    }

    // ---- Sockel / Plinthe ----
    m.st = S(0x5C3A24,M_WOOD,0.68f);
    bx(vec3{0.2075f,0.116f,0},vec3{0.0125f,0.016f,0.535f});
    for(int s=-1;s<=1;s+=2)
        bx(vec3{-0.005f,0.116f,s*0.538f},vec3{0.212f,0.016f,0.010f});
    m.st = S(0x4A2D1B,M_WOOD,0.64f);
    cyl(vec3{0.219f,0.128f,-0.534f},vec3{0.219f,0.128f,0.534f},0.010f,0.010f,10,true);
    for(int s=-1;s<=1;s+=2)
        cyl(vec3{-0.207f,0.128f,s*0.540f},vec3{0.199f,0.128f,s*0.540f},0.008f,0.008f,8,true);
    for(int k=-1;k<=1;k++){
        float z = k*0.285f;
        m.st = S(0x5C3A24,M_WOOD,0.67f);
        cyl(vec3{0.214f,0.101f,z},vec3{0.214f,0.083f,z},0.010f,0.018f,8,false);
        m.st = S(0x4A2D1B,M_WOOD,0.64f);
        cyl(vec3{0.214f,0.083f,z},vec3{0.214f,0.069f,z},0.018f,0.005f,8,true);
    }

    // ---- Korpus ----
    m.st = S(0x6A4227,M_WOOD,0.64f);
    for(int s=-1;s<=1;s+=2)
        bx(vec3{-0.010f,0.4525f,s*0.515f},vec3{0.205f,0.3525f,0.015f});
    bx(vec3{-0.005f,0.115f,0},vec3{0.205f,0.015f,0.530f});
    bx(vec3{-0.005f,0.790f,0},vec3{0.205f,0.015f,0.530f});
    m.st = S(0x4F3220,M_WOOD,0.72f);
    bx(vec3{-0.206f,0.4525f,0},vec3{0.009f,0.3225f,0.530f});
    for(int k=0;k<4;k++){
        float y = 0.18f + k*0.172f;
        m.st = S(0x5C3A24,M_WOOD,0.7f);
        bx(vec3{-0.219f,y,0},vec3{0.004f,0.020f,0.500f});
    }
    for(int k=0;k<3;k++){
        float y = 0.2915f + k*0.163f;
        m.st = S(0x4A2E1D,M_WOOD,0.72f);
        bx(vec3{-0.030f,y,0},vec3{0.165f,0.006f,0.474f});
    }

    // ---- Frontrahmen ----
    m.st = S(0x5E3A23,M_WOOD,0.66f);
    for(int s=-1;s<=1;s+=2)
        bx(vec3{0.186f,0.4525f,s*0.504f},vec3{0.009f,0.3525f,0.026f});
    bx(vec3{0.186f,0.11875f,0},vec3{0.009f,0.01875f,0.530f});
    bx(vec3{0.186f,0.79075f,0},vec3{0.009f,0.01425f,0.530f});
    for(int k=0;k<3;k++){
        float y = 0.2915f + k*0.163f;
        bx(vec3{0.186f,y,0},vec3{0.009f,0.009f,0.478f});
    }

    // ---- Seitliche Rahmen und Felder ----
    for(int s=-1;s<=1;s+=2){
        float zf = s*0.537f;
        m.st = S(0x5E3A23,M_WOOD,0.67f);
        bx(vec3{-0.010f,0.765f,zf},vec3{0.205f,0.022f,0.007f});
        bx(vec3{-0.010f,0.135f,zf},vec3{0.205f,0.022f,0.007f});
        bx(vec3{ 0.174f,0.450f,zf},vec3{0.021f,0.315f,0.007f});
        bx(vec3{-0.184f,0.450f,zf},vec3{0.021f,0.315f,0.007f});
        m.st = S(0x754A2C,M_WOOD,0.68f);
        bx(vec3{-0.005f,0.450f,s*0.533f},vec3{0.158f,0.294f,0.004f});
        m.st = S(0x9A6B3F,M_WOOD,0.66f);
        at(vec3{-0.005f,0.450f,s*0.538f},0.f,PI/4.f);
        bx(vec3{0,0,0},vec3{0.048f,0.048f,0.0022f});
        m.X = X0;
    }

    // ---- Deckplatte ----
    m.st = S(0x6A4227,M_WOOD,0.62f);
    bx(vec3{0,0.820f,0},vec3{0.232f,0.022f,0.546f});
    m.st = S(0x7E5231,M_WOOD,0.58f);
    bx(vec3{0,0.846f,0},vec3{0.240f,0.004f,0.550f});

    // ---- Schubkaesten ----
    float yc[4] = {0.2125f,0.3725f,0.5325f,0.6925f};
    for(int i=0;i<4;i++){
        bool open = (i==2);
        float xf = open ? 0.232f : 0.217f;
        drawer(yc[i],xf);
    }

    // ---- Offener Schubkasten: Kasten, Laufleisten, Waesche ----
    m.st = S(0x4A2E1D,M_WOOD,0.74f);
    float xc = 0.081f, hx = 0.131f;
    bx(vec3{xc,0.475f,0},vec3{hx,0.005f,0.454f});
    for(int s=-1;s<=1;s+=2)
        bx(vec3{xc,0.534f,s*0.460f},vec3{hx,0.054f,0.006f});
    bx(vec3{-0.044f,0.534f,0},vec3{0.006f,0.054f,0.454f});
    for(int s=-1;s<=1;s+=2)
        bx(vec3{0.156f,0.469f,s*0.425f},vec3{0.056f,0.006f,0.012f});
    struct Cl{vec3 c,h; unsigned col; float yaw;};
    Cl cl[4] = {
        {{0.075f,0.500f,0}, {0.105f,0.020f,0.340f}, 0xE7DCC4, 0.025f},
        {{0.082f,0.540f,0}, {0.102f,0.020f,0.332f}, 0x8C9C93, -0.030f},
        {{0.078f,0.580f,0}, {0.104f,0.020f,0.338f}, 0xEFE6D2, 0.018f},
        {{0.086f,0.600f,0}, {0.086f,0.007f,0.250f}, 0xDDD0B6, -0.022f}
    };
    for(int i=0;i<4;i++){
        at(vec3{cl[i].c.x,cl[i].c.y,cl[i].c.z},cl[i].yaw,0.f);
        m.st = S(cl[i].col,M_CLOTH,0.92f);
        bx(vec3{0,0,0},cl[i].h);
        m.X = X0;
    }

    // ---- Tischlaeufer ----
    m.st = S(0xE9DFCA,M_CLOTH,0.94f);
    bx(vec3{0.0f,0.8515f,0.020f},vec3{0.095f,0.0015f,0.115f});
    m.st = S(0xCDBFA3,M_CLOTH,0.94f);
    bx(vec3{0.094f,0.8515f,0.020f},vec3{0.003f,0.0018f,0.118f});
    bx(vec3{-0.094f,0.8515f,0.020f},vec3{0.003f,0.0018f,0.118f});
    bx(vec3{0.0f,0.8515f,0.133f},vec3{0.098f,0.0018f,0.004f});
    bx(vec3{0.0f,0.8515f,-0.093f},vec3{0.098f,0.0018f,0.004f});

    // ---- Lampe ----
    {
        float lx=0.0f, lz=0.020f, y0=0.853f;
        m.st = S(0xE2D2B4,M_PLAIN,0.55f);
        cyl(vec3{lx,y0,lz},vec3{lx,y0+0.014f,lz},0.063f,0.058f,12,true);
        cyl(vec3{lx,y0+0.014f,lz},vec3{lx,y0+0.050f,lz},0.032f,0.052f,12,false);
        cyl(vec3{lx,y0+0.050f,lz},vec3{lx,y0+0.086f,lz},0.052f,0.028f,12,false);
        cyl(vec3{lx,y0+0.086f,lz},vec3{lx,y0+0.104f,lz},0.028f,0.023f,10,false);
        m.st = S(0x2E3B34,M_PLAIN,0.5f);
        cyl(vec3{lx,y0+0.043f,lz},vec3{lx,y0+0.053f,lz},0.053f,0.053f,12,false);
        m.st = S(0xB4904F,M_METAL,0.5f,0.f,0.8f);
        cyl(vec3{lx,y0+0.104f,lz},vec3{lx,y0+0.116f,lz},0.030f,0.024f,10,true);
        cyl(vec3{lx,y0+0.116f,lz},vec3{lx,y0+0.225f,lz},0.009f,0.007f,8,false);
        cyl(vec3{lx,y0+0.140f,lz},vec3{lx,y0+0.153f,lz},0.009f,0.017f,8,false);
        cyl(vec3{lx,y0+0.153f,lz},vec3{lx,y0+0.166f,lz},0.017f,0.009f,8,false);
        cyl(vec3{lx,y0+0.218f,lz},vec3{lx,y0+0.256f,lz},0.015f,0.019f,10,true);
        cyl(vec3{lx,y0+0.256f,lz},vec3{lx,y0+0.398f,lz},0.004f,0.004f,6,false);
        cyl(vec3{lx,y0+0.398f,lz},vec3{lx,y0+0.422f,lz},0.009f,0.004f,8,true);

        float sb=y0+0.238f, stp=y0+0.392f;
        m.st = S(0xE3B177,M_CLOTH,0.86f,0.22f,0.f);
        cyl(vec3{lx,sb,lz},vec3{lx,stp,lz},0.110f,0.058f,20,false);
        m.st = S(0x6B3226,M_CLOTH,0.9f);
        cyl(vec3{lx,sb-0.006f,lz},vec3{lx,sb+0.006f,lz},0.113f,0.112f,20,false);
        cyl(vec3{lx,stp-0.006f,lz},vec3{lx,stp+0.006f,lz},0.060f,0.059f,20,false);
        for(int k=0;k<12;k++){
            float a = k * (TAU/12.f) + 0.13f;
            float fx = lx + cosf(a)*0.108f;
            float fz = lz + sinf(a)*0.108f;
            cyl(vec3{fx,sb-0.004f,fz},vec3{fx,sb-0.030f,fz},0.0042f,0.0020f,4,false);
        }
        m.st = S(0xB4904F,M_METAL,0.5f,0.f,0.8f);
        for(int k=0;k<3;k++){
            float a = k*(TAU/3.f)+0.4f;
            float fx = lx + cosf(a)*0.092f;
            float fz = lz + sinf(a)*0.092f;
            cyl(vec3{fx,sb-0.010f,fz},vec3{fx,sb-0.038f,fz},0.0032f,0.0014f,5,true);
        }
    }

    // ---- Bilderrahmen ----
    {
        float px=-0.046f, pz=-0.315f, lean=0.15f;
        at(vec3{px,0.850f,pz},0.f,lean);
        m.st = S(0x4A2D1B,M_WOOD,0.58f);
        bx(vec3{0,0.018f,0},vec3{0.010f,0.018f,0.135f});
        bx(vec3{0,0.312f,0},vec3{0.010f,0.018f,0.135f});
        for(int s=-1;s<=1;s+=2)
            bx(vec3{0,0.165f,s*0.117f},vec3{0.010f,0.129f,0.018f});
        m.st = S(0xD6C3A0,M_CLOTH,0.92f);
        bx(vec3{-0.002f,0.165f,0},vec3{0.003f,0.129f,0.099f});
        m.st = S(0x7E8B70,M_PLAIN,0.86f);
        cyl(vec3{-0.001f,0.080f,0.036f},vec3{0.0018f,0.080f,0.036f},0.060f,0.060f,8,true);
        m.st = S(0x8A6A4D,M_PLAIN,0.86f);
        cyl(vec3{-0.001f,0.098f,-0.040f},vec3{0.0018f,0.098f,-0.040f},0.045f,0.045f,8,true);
        m.st = S(0xE0BD7A,M_PLAIN,0.8f);
        cyl(vec3{-0.001f,0.238f,0.050f},vec3{0.0018f,0.238f,0.050f},0.018f,0.018f,8,true);
        m.st = S(0xB4904F,M_METAL,0.5f,0.f,0.8f);
        bx(vec3{0.011f,0.291f,0},vec3{0.002f,0.006f,0.099f});
        bx(vec3{0.011f,0.039f,0},vec3{0.002f,0.006f,0.099f});
        for(int s=-1;s<=1;s+=2)
            bx(vec3{0.011f,0.165f,s*0.096f},vec3{0.002f,0.093f,0.006f});
        m.st = S(0x6B452B,M_WOOD,0.6f);
        cyl(vec3{0.000f,0.330f,0},vec3{0.012f,0.330f,0},0.042f,0.042f,10,true);
        m.st = S(0x4A2D1B,M_WOOD,0.62f);
        bx(vec3{-0.014f,0.220f,0},vec3{0.006f,0.015f,0.018f});
        m.X = X0;

        float c=cosf(lean), s=sinf(lean);
        float ax = px + (-0.012f*c - 0.220f*s);
        float ay = 0.850f + (-0.012f*s + 0.220f*c);
        m.st = S(0x4A2D1B,M_WOOD,0.64f);
        bx(vec3{px-0.125f,0.8518f,pz},vec3{0.018f,0.0018f,0.022f});
        cyl(vec3{px-0.125f,0.853f,pz},vec3{ax,ay,pz},0.0055f,0.0038f,6,true);
    }

    // ---- Buecher ----
    book(vec3{0.018f,0.850f,0.325f},0.180f,0.040f,0.135f, 0.045f,0x6B2E2A,true,true);
    book(vec3{0.010f,0.892f,0.318f},0.170f,0.034f,0.128f,-0.060f,0x2F4A3C,true,false);
    book(vec3{0.020f,0.928f,0.330f},0.182f,0.038f,0.132f, 0.080f,0x5B4630,true,true);
    book(vec3{0.012f,0.968f,0.322f},0.155f,0.028f,0.118f,-0.320f,0x7A3F32,false,true);

    m.X = X0;
}
static void dsFridge(MB &m) {
  if (NightMesh::append<grid_placed_dsFridge>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(123);

    const int rustCols[4] = {0x7A3A1B, 0x8B4A24, 0x5F2C15, 0x9A5A2C};
    auto setRust = [&]() {
        m.st = S(rustCols[r.i(4)], M_METAL, r.r(0.84f, 0.94f), 0.f, 0.12f);
    };

    m.st = S(0xE8E1CB, M_CARPAINT, 0.55f, 0.f, 0.12f);
    m.roundBox(vec3{-0.03f, 0.90f, 0.f}, vec3{0.305f, 0.85f, 0.357f}, 0.05f);

    m.st = S(0x6E4A30, M_METAL, 0.88f, 0.f, 0.10f);
    m.roundBox(vec3{-0.03f, 0.073f, 0.f}, vec3{0.306f, 0.026f, 0.358f}, 0.018f);

    for (int ix = 0; ix < 2; ++ix) {
        for (int iz = 0; iz < 2; ++iz) {
            float x = ix ? 0.19f : -0.24f;
            float z = iz ? 0.27f : -0.27f;
            m.st = S(0x1B1B1B, M_RUBBER, 0.90f);
            m.cyl(vec3{x, 0.f, z}, vec3{x, 0.032f, z}, 0.034f, 0.031f, 10, true);
            m.st = S(0x5C3B24, M_METAL, 0.86f, 0.f, 0.10f);
            m.cyl(vec3{x, 0.028f, z}, vec3{x, 0.07f, z}, 0.026f, 0.031f, 8, true);
        }
    }

    m.st = S(0xDED6BE, M_CARPAINT, 0.60f, 0.f, 0.08f);
    m.roundBox(vec3{-0.035f, 0.90f, 0.3535f}, vec3{0.23f, 0.70f, 0.005f}, 0.0022f);
    m.roundBox(vec3{-0.035f, 0.90f, -0.3535f}, vec3{0.23f, 0.70f, 0.005f}, 0.0022f);

    m.st = S(0x242424, M_RUBBER, 0.86f);
    m.box(vec3{0.245f, 0.6025f, 0.f}, vec3{0.045f, 0.5175f, 0.35f});
    m.box(vec3{0.245f, 1.4425f, 0.f}, vec3{0.045f, 0.2975f, 0.35f});

    m.st = S(0xE7DFC6, M_CARPAINT, 0.56f, 0.f, 0.12f);
    m.roundBox(vec3{0.298f, 0.6025f, 0.f}, vec3{0.027f, 0.5125f, 0.345f}, 0.022f);
    m.st = S(0xE3DBC0, M_CARPAINT, 0.57f, 0.f, 0.12f);
    m.roundBox(vec3{0.298f, 1.4425f, 0.f}, vec3{0.027f, 0.2925f, 0.345f}, 0.022f);

    m.st = S(0x1F1F1F, M_RUBBER, 0.86f);
    m.box(vec3{0.283f, 1.1325f, 0.f}, vec3{0.009f, 0.0175f, 0.345f});

    m.st = S(0xC9CDD2, M_METAL, 0.24f, 0.f, 1.f);
    m.cyl(vec3{0.317f, 0.145f, -0.345f}, vec3{0.317f, 0.205f, -0.345f}, 0.012f, 0.012f, 8, true);
    m.cyl(vec3{0.317f, 1.104f, -0.345f}, vec3{0.317f, 1.160f, -0.345f}, 0.013f, 0.013f, 8, true);
    m.cyl(vec3{0.317f, 1.665f, -0.345f}, vec3{0.317f, 1.722f, -0.345f}, 0.012f, 0.012f, 8, true);

    m.st = S(0xCDD1D5, M_METAL, 0.22f, 0.f, 1.f);
    m.cyl(vec3{0.339f, 0.63f, 0.28f}, vec3{0.339f, 1.00f, 0.28f}, 0.0105f, 0.0105f, 10, true);
    m.cyl(vec3{0.339f, 1.27f, 0.28f}, vec3{0.339f, 1.60f, 0.28f}, 0.0105f, 0.0105f, 10, true);
    const float hy[4] = {0.65f, 0.98f, 1.29f, 1.58f};
    for (int i = 0; i < 4; ++i) {
        m.cyl(vec3{0.320f, hy[i], 0.28f}, vec3{0.3295f, hy[i], 0.28f}, 0.018f, 0.016f, 10, true);
        m.cyl(vec3{0.326f, hy[i], 0.28f}, vec3{0.3395f, hy[i], 0.28f}, 0.007f, 0.007f, 8, true);
    }

    m.st = S(0x35393C, M_METAL, 0.72f, 0.f, 0.45f);
    m.box(vec3{-0.336f, 0.93f, 0.f}, vec3{0.005f, 0.73f, 0.30f});
    m.st = S(0x4A4F52, M_METAL, 0.62f, 0.f, 0.60f);
    for (int i = 0; i < 8; ++i) {
        float y = 0.30f + i * 0.17f;
        m.cyl(vec3{-0.341f, y, -0.265f}, vec3{-0.341f, y, 0.265f}, 0.0075f, 0.0075f, 6, true);
    }
    m.cyl(vec3{-0.341f, 0.25f, -0.272f}, vec3{-0.341f, 1.54f, -0.272f}, 0.007f, 0.007f, 6, true);
    m.cyl(vec3{-0.341f, 0.25f, 0.272f}, vec3{-0.341f, 1.54f, 0.272f}, 0.007f, 0.007f, 6, true);

    m.st = S(0x1B1B1B, M_RUBBER, 0.90f);
    m.cyl(vec3{-0.331f, 0.44f, 0.20f}, vec3{-0.343f, 0.44f, 0.20f}, 0.016f, 0.014f, 8, true);
    m.tube(std::vector<vec3>{
        vec3{-0.341f, 0.440f, 0.200f},
        vec3{-0.342f, 0.350f, 0.222f},
        vec3{-0.342f, 0.225f, 0.244f},
        vec3{-0.341f, 0.105f, 0.268f},
        vec3{-0.335f, 0.036f, 0.286f},
        vec3{-0.315f, 0.008f, 0.298f},
        vec3{-0.285f, 0.008f, 0.300f},
        vec3{-0.262f, 0.008f, 0.302f}
    }, 0.008f, 6);
    m.st = S(0x232323, M_PLAIN, 0.55f, 0.f, 0.f);
    m.box(vec3{-0.245f, 0.012f, 0.302f}, vec3{0.027f, 0.012f, 0.016f});
    m.st = S(0xC9CDD2, M_METAL, 0.24f, 0.f, 1.f);
    for (int s = -1; s <= 1; s += 2)
        m.box(vec3{-0.211f, 0.010f, 0.302f + s * 0.007f}, vec3{0.008f, 0.0035f, 0.0022f});

    for (int i = 0; i < 3; ++i) {
        setRust();
        m.box(vec3{0.2745f, 0.073f + r.r(-0.008f, 0.008f), -0.20f + i * 0.17f + r.r(-0.02f, 0.02f)},
              vec3{0.0035f, r.r(0.008f, 0.016f), r.r(0.03f, 0.062f)});
    }
    for (int s = -1; s <= 1; s += 2) {
        for (int i = 0; i < 2; ++i) {
            setRust();
            m.box(vec3{-0.17f + i * 0.27f + r.r(-0.03f, 0.03f), 0.073f + r.r(-0.006f, 0.006f), s * 0.356f},
                  vec3{r.r(0.04f, 0.065f), r.r(0.006f, 0.010f), 0.0035f});
        }
    }
    for (int i = 0; i < 4; ++i) {
        setRust();
        m.box(vec3{0.3245f, 0.165f + r.r(0.f, 0.045f), -0.24f + i * 0.12f + r.r(-0.02f, 0.02f)},
              vec3{0.0025f, r.r(0.012f, 0.028f), r.r(0.022f, 0.05f)});
    }
    for (int s = -1; s <= 1; s += 2) {
        setRust();
        m.box(vec3{r.r(-0.18f, 0.10f), 0.185f + r.r(-0.015f, 0.03f), s * 0.3565f},
              vec3{r.r(0.055f, 0.095f), r.r(0.02f, 0.04f), 0.0035f});
        setRust();
        m.box(vec3{r.r(-0.18f, 0.10f), 0.235f + r.r(-0.01f, 0.025f), s * 0.3573f},
              vec3{r.r(0.035f, 0.07f), r.r(0.025f, 0.045f), 0.0027f});
    }
    for (int i = 0; i < 2; ++i) {
        setRust();
        m.box(vec3{-0.3395f, 0.26f + i * 0.09f + r.r(-0.01f, 0.01f), r.r(-0.22f, 0.22f)},
              vec3{0.003f, r.r(0.012f, 0.024f), r.r(0.03f, 0.065f)});
    }

    auto note = [&](float y, float z, float hw, float hh, float ang, int col, int nLines, int mcA, int mcB) {
        m.X = X0 * mTrans(vec3{0.325f, y, z}) * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, ang));
        const float px = 0.0009f;
        m.st = S(col, M_PLAIN, 0.85f, 0.f, 0.f);
        m.quad(vec3{px, -hh, hw}, vec3{px, -hh, -hw}, vec3{px, hh, -hw}, vec3{px, hh, hw});
        m.st = S(0x3C4450, M_PLAIN, 0.86f, 0.f, 0.f);
        const float lwv[4] = {0.62f, 0.48f, 0.68f, 0.40f};
        float lx = px + 0.0012f, th = 0.003f;
        for (int i = 0; i < nLines; ++i) {
            float ly = hh * (0.44f - i * 0.28f);
            float lw = hw * lwv[i & 3];
            m.quad(vec3{lx, ly - th, lw}, vec3{lx, ly - th, -lw}, vec3{lx, ly + th, -lw}, vec3{lx, ly + th, lw});
        }
        float mr = clampf(hw * 0.2f, 0.010f, 0.016f);
        float my = hh - mr * 1.18f;
        float mz = hw - mr * 1.28f;
        m.st = S(mcA, M_PLAIN, 0.52f, 0.f, 0.f);
        m.cyl(vec3{0.0004f, my, mz}, vec3{0.0105f, my, mz}, mr, mr * 0.86f, 8, true);
        m.st = S(mcB, M_PLAIN, 0.52f, 0.f, 0.f);
        m.cyl(vec3{0.0004f, my, -mz}, vec3{0.0105f, my, -mz}, mr * 0.92f, mr * 0.80f, 8, true);
        m.X = X0;
    };
    note(0.96f, -0.13f, 0.075f, 0.095f, -0.06f, 0xF5F1E3, 4, 0xC0392B, 0x2E6FB2);
    note(0.79f, 0.04f, 0.045f, 0.045f, 0.09f, 0xF2D35A, 2, 0x2F8F5B, 0xD35400);
    note(1.49f, -0.16f, 0.070f, 0.090f, 0.05f, 0xF1EDDD, 3, 0x2E6FB2, 0xC0392B);
    note(1.35f, 0.10f, 0.045f, 0.045f, -0.07f, 0xF2D35A, 2, 0xD35400, 0x2F8F5B);

    m.X = X0 * mTrans(vec3{0.325f, 0.60f, 0.04f}) * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, -0.04f));
    m.st = S(0xF6F3E8, M_PLAIN, 0.86f, 0.f, 0.f);
    m.quad(vec3{0.0010f, -0.070f, 0.055f}, vec3{0.0010f, -0.070f, -0.055f},
           vec3{0.0010f, 0.070f, -0.055f}, vec3{0.0010f, 0.070f, 0.055f});
    m.st = S(0x6C5F55, M_PLAIN, 0.82f, 0.f, 0.f);
    m.quad(vec3{0.0022f, -0.050f, 0.042f}, vec3{0.0022f, -0.050f, -0.042f},
           vec3{0.0022f, 0.056f, -0.042f}, vec3{0.0022f, 0.056f, 0.042f});
    m.st = S(0xC0392B, M_PLAIN, 0.52f, 0.f, 0.f);
    m.cyl(vec3{0.0004f, 0.052f, 0.f}, vec3{0.011f, 0.052f, 0.f}, 0.015f, 0.013f, 10, true);
    m.X = X0;

    m.st = S(0xC0392B, M_PLAIN, 0.50f, 0.f, 0.f);
    m.cyl(vec3{0.325f, 0.845f, 0.155f}, vec3{0.337f, 0.845f, 0.155f}, 0.020f, 0.017f, 10, true);
    m.st = S(0x2F8F5B, M_PLAIN, 0.50f, 0.f, 0.f);
    m.cyl(vec3{0.325f, 1.30f, -0.265f}, vec3{0.335f, 1.30f, -0.265f}, 0.014f, 0.012f, 10, true);
    m.st = S(0xE3B23C, M_PLAIN, 0.50f, 0.f, 0.f);
    m.ball(vec3{0.331f, 0.305f, 0.155f}, vec3{0.007f, 0.018f, 0.021f}, 10, 6);
    m.st = S(0x2F6FB5, M_PLAIN, 0.50f, 0.f, 0.f);
    m.X = X0 * mTrans(vec3{0.325f, 1.655f, 0.20f}) * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, 0.5f));
    m.box(vec3{0.005f, 0.f, 0.f}, vec3{0.006f, 0.017f, 0.028f});
    m.X = X0;

    m.st = S(0xCBD0D4, M_METAL, 0.22f, 0.f, 1.f);
    m.box(vec3{0.3265f, 1.673f, -0.22f}, vec3{0.0022f, 0.013f, 0.060f});
    m.st = S(0x24282C, M_PLAIN, 0.55f, 0.f, 0.f);
    const float bz[4] = {-0.261f, -0.241f, -0.224f, -0.205f};
    const float bw[4] = {0.008f, 0.0055f, 0.008f, 0.009f};
    for (int i = 0; i < 4; ++i)
        m.box(vec3{0.3290f, 1.673f, bz[i]}, vec3{0.0009f, 0.0042f, bw[i]});

    m.X = X0;
}
static void dsFloorLamp(MB &m){
  if (NightMesh::append<grid_placed_dsFloorLamp>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(123);

    auto q2 = [&](vec3 a, vec3 b, vec3 c, vec3 d){
        m.quad(a, b, c, d);
        m.quad(d, c, b, a);
    };
    auto band = [&](float y0, float y1, float rad, int seg){
        for(int i = 0; i < seg; i++){
            float a0 = TAU * i / seg, a1 = TAU * (i + 1) / seg;
            vec3 p0{cosf(a0) * rad, y0, sinf(a0) * rad};
            vec3 p1{cosf(a0) * rad, y1, sinf(a0) * rad};
            vec3 p2{cosf(a1) * rad, y1, sinf(a1) * rad};
            vec3 p3{cosf(a1) * rad, y0, sinf(a1) * rad};
            q2(p0, p1, p2, p3);
        }
    };

    // rubber feet
    m.st = S(0x161616, M_RUBBER, 0.9f);
    for(int k = 0; k < 3; k++){
        float a = TAU * (k / 3.0f) + 0.6f;
        float x = cosf(a) * 0.132f, z = sinf(a) * 0.132f;
        m.cyl(vec3{x, 0.0f, z}, vec3{x, 0.016f, z}, 0.024f, 0.022f, 10, true);
    }

    // weighted brass base
    m.st = S(0xB08A3E, M_METAL, 0.47f, 0.0f, 0.85f);
    m.cyl(vec3{0, 0.016f, 0}, vec3{0, 0.036f, 0}, 0.192f, 0.199f, 28, true);
    m.cyl(vec3{0, 0.036f, 0}, vec3{0, 0.058f, 0}, 0.199f, 0.186f, 28, true);
    m.st = S(0x8C6A2E, M_METAL, 0.55f, 0.0f, 0.8f);
    m.cyl(vec3{0, 0.056f, 0}, vec3{0, 0.064f, 0}, 0.152f, 0.144f, 24, true);
    m.cyl(vec3{0, 0.064f, 0}, vec3{0, 0.084f, 0}, 0.144f, 0.118f, 24, true);

    // pole collar
    m.st = S(0xB08A3E, M_METAL, 0.47f, 0.0f, 0.85f);
    m.cyl(vec3{0, 0.082f, 0}, vec3{0, 0.106f, 0}, 0.048f, 0.039f, 16, true);
    m.cyl(vec3{0, 0.106f, 0}, vec3{0, 0.134f, 0}, 0.039f, 0.028f, 16, true);
    m.st = S(0x8C6A2E, M_METAL, 0.55f, 0.0f, 0.8f);
    m.cyl(vec3{0, 0.128f, 0}, vec3{0, 0.142f, 0}, 0.031f, 0.026f, 14, true);

    // brass pole
    m.st = S(0xB08A3E, M_METAL, 0.47f, 0.0f, 0.85f);
    m.cyl(vec3{0, 0.135f, 0}, vec3{0, 1.345f, 0}, 0.0175f, 0.013f, 12, true);
    m.st = S(0x8C6A2E, M_METAL, 0.55f, 0.0f, 0.8f);
    {
        const float kys[2] = {0.52f, 0.98f};
        for(int q = 0; q < 2; q++){
            float ky = kys[q];
            m.cyl(vec3{0, ky - 0.021f, 0}, vec3{0, ky - 0.007f, 0}, 0.0140f, 0.0245f, 12, true);
            m.cyl(vec3{0, ky - 0.007f, 0}, vec3{0, ky + 0.007f, 0}, 0.0255f, 0.0255f, 12, true);
            m.cyl(vec3{0, ky + 0.007f, 0}, vec3{0, ky + 0.021f, 0}, 0.0245f, 0.0140f, 12, true);
        }
    }

    // socket
    m.st = S(0xB08A3E, M_METAL, 0.47f, 0.0f, 0.85f);
    m.cyl(vec3{0, 1.338f, 0}, vec3{0, 1.354f, 0}, 0.023f, 0.031f, 16, true);
    m.cyl(vec3{0, 1.354f, 0}, vec3{0, 1.398f, 0}, 0.031f, 0.029f, 16, true);
    m.st = S(0x1E1B18, M_PLAIN, 0.6f);
    m.cyl(vec3{0, 1.398f, 0}, vec3{0, 1.426f, 0}, 0.0315f, 0.028f, 16, true);
    m.cyl(vec3{0, 1.426f, 0}, vec3{0, 1.452f, 0}, 0.019f, 0.018f, 12, true);

    // bulb
    m.st = S(0xFFE7B2, M_PLAIN, 0.45f, 0.35f);
    m.ball(vec3{0, 1.497f, 0}, vec3{0.037f, 0.051f, 0.037f}, 14, 8);

    // pleated fabric shade
    m.st = S(0xE8D7B7, M_CLOTH, 0.92f);
    const int N = 40;
    const float yBot = 1.235f, yTop = 1.590f;
    const float ts[4] = {0.0f, 0.34f, 0.70f, 1.0f};
    float jit[40];
    for(int i = 0; i < N; i++) jit[i] = 0.95f + 0.10f * r.r(0.0f, 1.0f);
    auto shadePt = [&](int i, int l){
        float t = ts[l];
        float ang = TAU * i / N;
        float rad = 0.182f * (1.0f - t) + 0.156f * t + 0.011f * sinf(PI * t);
        float pa = 0.0125f * (1.0f - 0.22f * t);
        float rr = rad + ((i % 2 == 0) ? 1.0f : -0.72f) * pa * jit[i % N];
        float y = yBot + (yTop - yBot) * t;
        if(l == 0) y += 0.004f * sinf(ang * 3.0f + 0.7f);
        return vec3{cosf(ang) * rr, y, sinf(ang) * rr};
    };
    for(int l = 0; l < 3; l++)
        for(int i = 0; i < N; i++)
            q2(shadePt(i, l), shadePt(i, l + 1), shadePt(i + 1, l + 1), shadePt(i + 1, l));

    // brass trim rings top and bottom
    m.st = S(0x8C6A2E, M_METAL, 0.55f, 0.0f, 0.8f);
    band(1.226f, 1.247f, 0.1965f, N);
    band(1.578f, 1.600f, 0.1665f, N);

    // shade carrier arms from socket to top ring
    for(int k = 0; k < 3; k++){
        float a = TAU * (k / 3.0f) + 0.35f;
        float ca = cosf(a), sa = sinf(a);
        std::vector<vec3> p;
        p.push_back(vec3{ca * 0.028f, 1.412f, sa * 0.028f});
        p.push_back(vec3{ca * 0.072f, 1.454f, sa * 0.072f});
        p.push_back(vec3{ca * 0.122f, 1.522f, sa * 0.122f});
        p.push_back(vec3{ca * 0.166f, 1.585f, sa * 0.166f});
        m.tube(p, 0.0036f, 5);
    }

    // pull chain
    {
        std::vector<vec3> p;
        p.push_back(vec3{0.030f, 1.405f, 0.004f});
        p.push_back(vec3{0.044f, 1.320f, 0.010f});
        p.push_back(vec3{0.050f, 1.240f, 0.012f});
        p.push_back(vec3{0.050f, 1.160f, 0.012f});
        m.tube(p, 0.0024f, 5);
        m.ball(vec3{0.050f, 1.150f, 0.012f}, vec3{0.008f, 0.010f, 0.008f}, 7, 5);
    }

    // braided cord spiralling down the pole and coiled on the base
    m.st = S(0x2C2622, M_CLOTH, 0.9f);
    {
        auto poleR = [&](float y){
            float t = clampf((y - 0.135f) / (1.345f - 0.135f), 0.0f, 1.0f);
            return 0.0175f + (0.013f - 0.0175f) * t;
        };
        auto knuckleBulge = [&](float y){
            float b = 0.0f;
            const float kys[2] = {0.52f, 0.98f};
            for(int q = 0; q < 2; q++){
                float d = 1.0f - clampf(fabsf(y - kys[q]) / 0.05f, 0.0f, 1.0f);
                b += 0.012f * d * d * (3.0f - 2.0f * d);
            }
            return b;
        };
        std::vector<vec3> p;
        const int HN = 28;
        const float yA = 1.332f, yB = 0.175f, turns = 4.5f, aOff = 0.15f;
        for(int i = 0; i <= HN; i++){
            float u = (float)i / HN;
            float y = yA + (yB - yA) * u;
            float a = turns * TAU * u + aOff;
            float rr = poleR(y) + 0.0044f + knuckleBulge(y);
            if(i == 0){ y = 1.340f; rr = 0.027f; }
            p.push_back(vec3{cosf(a) * rr, y, sinf(a) * rr});
        }
        float aEnd = turns * TAU + aOff;
        float dx = cosf(aEnd), dz = sinf(aEnd);
        p.push_back(vec3{dx * 0.058f, 0.118f, dz * 0.058f});
        const int CN = 9;
        const float coilR = 0.086f, turns2 = 0.85f;
        for(int i = 1; i <= CN; i++){
            float u = (float)i / CN;
            float a = aEnd + turns2 * TAU * u;
            p.push_back(vec3{cosf(a) * coilR, 0.085f, sinf(a) * coilR});
        }
        m.tube(p, 0.0046f, 5);

        float ga = aEnd + turns2 * TAU;
        m.st = S(0x181818, M_RUBBER, 0.85f);
        m.cyl(vec3{cosf(ga) * coilR, 0.080f, sinf(ga) * coilR},
              vec3{cosf(ga) * coilR, 0.094f, sinf(ga) * coilR}, 0.014f, 0.011f, 10, true);
    }

    m.X = X0;
}
static void dsBath(MB &m) {
  if (NightMesh::append<grid_placed_dsBath>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(123);
    auto dquad = [&](vec3 a, vec3 b, vec3 c, vec3 d) {
        m.quad(a, b, c, d);
        m.quad(a, d, c, b);
    };

    m.st = S(0x2A211B, M_WOOD, 0.75f);
    m.box(vec3{-0.02f, 0.0375f, 0.0f}, vec3{0.20f, 0.0375f, 0.27f});

    m.st = S(0x5E432F, M_WOOD, 0.62f);
    m.box(vec3{-0.025f, 0.4475f, 0.0f}, vec3{0.225f, 0.3725f, 0.30f});

    for (int s = -1; s <= 1; s += 2) {
        const float zc = 0.1495f * s;
        m.st = S(0x5E432F, M_WOOD, 0.62f);
        m.box(vec3{0.208f, 0.45f, zc}, vec3{0.008f, 0.365f, 0.1455f});
        m.st = S(0x6B4E37, M_WOOD, 0.60f);
        m.box(vec3{0.2195f, 0.45f, zc - 0.1255f}, vec3{0.0035f, 0.365f, 0.020f});
        m.box(vec3{0.2195f, 0.45f, zc + 0.1255f}, vec3{0.0035f, 0.365f, 0.020f});
        m.box(vec3{0.2195f, 0.795f, zc}, vec3{0.0035f, 0.020f, 0.1055f});
        m.box(vec3{0.2195f, 0.105f, zc}, vec3{0.0035f, 0.020f, 0.1055f});
        const float zh = zc - s * 0.1255f;
        m.st = S(0xB9BCBE, M_METAL, 0.45f, 0.0f, 1.0f);
        m.cyl(vec3{0.234f, 0.42f, zh}, vec3{0.234f, 0.52f, zh}, 0.006f, 0.006f, 8, true);
        m.cyl(vec3{0.223f, 0.435f, zh}, vec3{0.234f, 0.435f, zh}, 0.004f, 0.004f, 6, true);
        m.cyl(vec3{0.223f, 0.505f, zh}, vec3{0.234f, 0.505f, zh}, 0.004f, 0.004f, 6, true);
    }

    m.st = S(0xD8D3C8, M_STONE, 0.55f);
    m.box(vec3{-0.21f, 0.835f, 0.0f}, vec3{0.04f, 0.015f, 0.30f});
    m.box(vec3{0.20f, 0.835f, 0.0f}, vec3{0.05f, 0.015f, 0.30f});
    m.box(vec3{-0.01f, 0.835f, 0.25f}, vec3{0.16f, 0.015f, 0.05f});
    m.box(vec3{-0.01f, 0.835f, -0.25f}, vec3{0.16f, 0.015f, 0.05f});

    m.st = S(0xF3F1EA, M_PLAIN, 0.50f);
    const float ry = 0.85f, by = 0.70f;
    dquad(vec3{-0.17f, ry, -0.20f}, vec3{-0.17f, ry, 0.20f}, vec3{-0.09f, by, 0.118f}, vec3{-0.09f, by, -0.118f});
    dquad(vec3{0.15f, ry, -0.20f}, vec3{0.15f, ry, 0.20f}, vec3{0.07f, by, 0.118f}, vec3{0.07f, by, -0.118f});
    dquad(vec3{-0.17f, ry, -0.20f}, vec3{0.15f, ry, -0.20f}, vec3{0.07f, by, -0.118f}, vec3{-0.09f, by, -0.118f});
    dquad(vec3{-0.17f, ry, 0.20f}, vec3{0.15f, ry, 0.20f}, vec3{0.07f, by, 0.118f}, vec3{-0.09f, by, 0.118f});
    dquad(vec3{-0.09f, by, -0.118f}, vec3{0.07f, by, -0.118f}, vec3{0.07f, by, 0.118f}, vec3{-0.09f, by, 0.118f});

    m.st = S(0xB9BCBE, M_METAL, 0.45f, 0.0f, 1.0f);
    m.cyl(vec3{-0.01f, 0.70f, 0.0f}, vec3{-0.01f, 0.704f, 0.0f}, 0.020f, 0.020f, 12, true);
    m.st = S(0x171615, M_RUBBER, 0.90f);
    m.cyl(vec3{-0.01f, 0.704f, 0.0f}, vec3{-0.01f, 0.705f, 0.0f}, 0.011f, 0.011f, 10, true);

    m.st = S(0x7D776D, M_STONE, 0.60f);
    m.box(vec3{-0.245f, 0.90f, 0.0f}, vec3{0.005f, 0.05f, 0.30f});

    m.st = S(0xC9CDD0, M_METAL, 0.22f, 0.0f, 1.0f);
    m.cyl(vec3{-0.21f, 0.85f, 0.0f}, vec3{-0.21f, 0.857f, 0.0f}, 0.028f, 0.027f, 16, true);
    m.cyl(vec3{-0.21f, 0.857f, 0.0f}, vec3{-0.21f, 0.895f, 0.0f}, 0.017f, 0.015f, 14, true);
    m.tube(std::vector<vec3>{
        vec3{-0.21f, 0.885f, 0.0f}, vec3{-0.21f, 0.93f, 0.0f}, vec3{-0.21f, 0.975f, 0.0f},
        vec3{-0.207f, 1.012f, 0.0f}, vec3{-0.192f, 1.042f, 0.0f}, vec3{-0.165f, 1.060f, 0.0f},
        vec3{-0.136f, 1.064f, 0.0f}, vec3{-0.112f, 1.050f, 0.0f}, vec3{-0.094f, 1.023f, 0.0f},
        vec3{-0.085f, 0.995f, 0.0f}, vec3{-0.085f, 0.955f, 0.0f}
    }, 0.0125f, 12);
    m.cyl(vec3{-0.085f, 0.956f, 0.0f}, vec3{-0.085f, 0.972f, 0.0f}, 0.0155f, 0.0155f, 12, true);
    m.cyl(vec3{-0.21f, 0.872f, 0.0f}, vec3{-0.21f, 0.872f, 0.052f}, 0.013f, 0.012f, 10, true);
    m.cyl(vec3{-0.21f, 0.878f, 0.05f}, vec3{-0.166f, 0.908f, 0.068f}, 0.0065f, 0.0055f, 8, true);
    m.ball(vec3{-0.164f, 0.909f, 0.069f}, vec3{0.008f, 0.008f, 0.008f}, 8, 5);

    const float sx = -0.09f + r.r(-0.004f, 0.004f);
    const float sz = -0.245f + r.r(-0.003f, 0.003f);
    m.st = S(0xE7E1D4, M_PLAIN, 0.50f);
    m.cyl(vec3{sx, 0.85f, sz}, vec3{sx, 0.962f, sz}, 0.033f, 0.033f, 16, true);
    m.cyl(vec3{sx, 0.962f, sz}, vec3{sx, 0.984f, sz}, 0.033f, 0.018f, 16, true);
    m.cyl(vec3{sx, 0.984f, sz}, vec3{sx, 1.008f, sz}, 0.018f, 0.018f, 14, true);
    m.st = S(0x7A4E2A, M_PLAIN, 0.55f);
    m.cyl(vec3{sx, 0.875f, sz}, vec3{sx, 0.925f, sz}, 0.0336f, 0.0336f, 16, true);
    const float sw = r.r(-0.55f, 0.55f);
    m.X = X0 * mTrans(vec3{sx, 0.0f, sz}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, sw));
    m.st = S(0xB9BCBE, M_METAL, 0.45f, 0.0f, 1.0f);
    m.cyl(vec3{0.0f, 1.005f, 0.0f}, vec3{0.0f, 1.032f, 0.0f}, 0.015f, 0.014f, 12, true);
    m.cyl(vec3{0.0f, 1.032f, 0.0f}, vec3{0.0f, 1.044f, 0.0f}, 0.021f, 0.020f, 12, true);
    m.box(vec3{0.033f, 1.038f, 0.0f}, vec3{0.028f, 0.006f, 0.007f});
    m.box(vec3{0.061f, 1.026f, 0.0f}, vec3{0.006f, 0.014f, 0.006f});
    m.X = X0;

    const float cx = -0.03f + r.r(-0.004f, 0.004f);
    const float cz = 0.245f + r.r(-0.003f, 0.003f);
    m.st = S(0x6C8A7D, M_PLAIN, 0.55f);
    m.cyl(vec3{cx, 0.85f, cz}, vec3{cx, 0.955f, cz}, 0.030f, 0.037f, 16, true);
    m.st = S(0x35322E, M_RUBBER, 0.85f);
    m.cyl(vec3{cx, 0.955f, cz}, vec3{cx, 0.957f, cz}, 0.030f, 0.030f, 16, true);
    for (int i = 0; i < 2; ++i) {
        const float sgn = (i == 0) ? 1.0f : -1.0f;
        const float az = sgn * r.r(0.29f, 0.35f);
        const float ax = r.r(-0.18f, 0.18f);
        m.X = X0 * mTrans(vec3{cx, 0.855f, cz}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, az)) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, ax));
        m.st = (i == 0) ? S(0x2F6F72, M_PLAIN, 0.55f) : S(0xC96A55, M_PLAIN, 0.55f);
        m.cyl(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0f, 0.135f, 0.0f}, 0.0055f, 0.0045f, 8, true);
        m.cyl(vec3{0.0f, 0.135f, 0.0f}, vec3{0.0f, 0.158f, 0.0f}, 0.0045f, 0.0032f, 8, true);
        m.box(vec3{0.001f, 0.172f, 0.0f}, vec3{0.0045f, 0.018f, 0.0065f});
        m.st = S(0xEFEEE8, M_PLAIN, 0.70f);
        m.box(vec3{0.0075f, 0.174f, 0.0f}, vec3{0.0030f, 0.013f, 0.0055f});
    }
    m.X = X0;

    m.st = S(0x5E432F, M_WOOD, 0.62f);
    m.box(vec3{-0.19f, 1.535f, 0.0f}, vec3{0.06f, 0.415f, 0.28f});
    for (int s = -1; s <= 1; s += 2) {
        const float zc = 0.14f * s;
        m.st = S(0x5E432F, M_WOOD, 0.62f);
        m.box(vec3{-0.124f, 1.535f, zc}, vec3{0.006f, 0.405f, 0.136f});
        m.st = S(0xDDE8EE, M_METAL, 0.05f, 0.0f, 1.0f);
        m.box(vec3{-0.1155f, 1.535f, zc}, vec3{0.0025f, 0.385f, 0.116f});
        m.st = S(0x6B4E37, M_WOOD, 0.60f);
        m.box(vec3{-0.109f, 1.535f, zc - 0.126f}, vec3{0.009f, 0.405f, 0.010f});
        m.box(vec3{-0.109f, 1.535f, zc + 0.126f}, vec3{0.009f, 0.405f, 0.010f});
        m.box(vec3{-0.109f, 1.14f, zc}, vec3{0.009f, 0.010f, 0.116f});
        m.box(vec3{-0.109f, 1.93f, zc}, vec3{0.009f, 0.010f, 0.116f});
        const float zh = 0.045f * s;
        m.st = S(0xB9BCBE, M_METAL, 0.45f, 0.0f, 1.0f);
        m.cyl(vec3{-0.105f, 1.30f, zh}, vec3{-0.105f, 1.40f, zh}, 0.005f, 0.005f, 8, true);
        m.cyl(vec3{-0.113f, 1.315f, zh}, vec3{-0.105f, 1.315f, zh}, 0.0035f, 0.0035f, 6, true);
        m.cyl(vec3{-0.113f, 1.385f, zh}, vec3{-0.105f, 1.385f, zh}, 0.0035f, 0.0035f, 6, true);
    }
    m.st = S(0xFFF2D5, M_PLAIN, 0.50f, 1.0f);
    m.box(vec3{-0.16f, 1.115f, 0.0f}, vec3{0.035f, 0.005f, 0.22f});

    m.X = X0;
}
static void dsChimney(MB &m) {
  if (NightMesh::append<grid_placed_dsChimney>(m, 123u)) return;
    const mat4 X0 = m.X;
    m.X = X0;
    Rng rng(0x51A7C0DE);

    const float HX = 0.415f;
    const float HZ = 0.315f;
    const float CX = 0.392f;
    const float CZ = 0.292f;
    const float T = 0.026f;
    const float YB = 0.100f;
    const float BH = 0.178f;
    const float BG = 0.017f;
    const int NC = 9;

    const int brickCols[7] = {0x8C4833, 0x9A523A, 0x7A3C2A, 0xA25B40, 0x6E3726, 0x92503A, 0x83442F};
    const int darkCols[4] = {0x4A2C24, 0x3B2A24, 0x5A3529, 0x2E2622};

    auto pickBrickCol = [&](float darkChance, float &rough) -> int {
        rough = 0.80f + rng.r(0.0f, 0.13f);
        if (rng.chance(clampf(darkChance, 0.0f, 0.95f))) return darkCols[rng.i(4)];
        return brickCols[rng.i(7)];
    };

    auto emitBrick = [&](vec3 lo, vec3 hi, int col, float rough) {
        m.st = S(col, M_BRICK, rough);
        if (rng.chance(0.075f)) {
            vec3 c = (lo + hi) * 0.5f;
            vec3 h = (hi - lo) * 0.5f;
            float rx = rng.r(-0.012f, 0.012f);
            float rz = rng.r(-0.010f, 0.010f);
            float ry = rng.r(-0.010f, 0.010f);
            m.X = X0 * mTrans(c) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, rx))
                          * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, rz))
                          * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, ry));
            m.bbox(h * -1.0f, h);
            m.X = X0;
        } else {
            m.bbox(lo, hi);
        }
    };

    auto faceRun = [&](int face, float faceCoord, float thick, float a, float b, int n,
                       float y0, float y1, float darkBias, bool mortar) {
        std::vector<float> gaps;
        std::vector<float> w;
        float gsum = 0.0f;
        for (int i = 0; i < n - 1; ++i) {
            float g = 0.011f + rng.r(0.0f, 0.0065f);
            gaps.push_back(g);
            gsum += g;
        }
        float total = (b - a) - gsum;
        float wsum = 0.0f;
        for (int i = 0; i < n; ++i) {
            float wi = 0.78f + rng.r(0.0f, 0.42f);
            w.push_back(wi);
            wsum += wi;
        }
        float cur = a;
        for (int i = 0; i < n; ++i) {
            float t0 = cur;
            float t1 = cur + total * w[i] / wsum;
            float outer = faceCoord - rng.r(0.0f, 0.0032f);
            if (rng.chance(0.08f)) outer += rng.r(0.0005f, 0.0013f);
            outer = clampf(outer, faceCoord - 0.004f, faceCoord + 0.001f);
            float inner = outer - thick;
            float yy0 = y0 + rng.r(-0.0012f, 0.0010f);
            float yy1 = y1 + rng.r(-0.0012f, 0.0015f);
            float rough = 0.8f;
            int col = pickBrickCol(darkBias + (rng.chance(0.08f) ? 0.30f : 0.0f), rough);
            vec3 lo, hi;
            if (face == 0) {
                lo = vec3{inner, yy0, t0};
                hi = vec3{outer, yy1, t1};
            } else if (face == 1) {
                lo = vec3{-outer, yy0, t0};
                hi = vec3{-inner, yy1, t1};
            } else if (face == 2) {
                lo = vec3{t0, yy0, inner};
                hi = vec3{t1, yy1, outer};
            } else {
                lo = vec3{t0, yy0, -outer};
                hi = vec3{t1, yy1, -inner};
            }
            emitBrick(lo, hi, col, rough);

            if (i < n - 1) {
                float g = gaps[i];
                float gm = t1 + g * 0.5f;
                if (mortar && rng.chance(0.48f)) {
                    float rA = rng.r(0.03f, 0.55f);
                    float rB = rng.r(0.35f, 0.97f);
                    if (rB < rA + 0.12f) rB = rA + 0.12f;
                    if (rB > 1.0f) rB = 1.0f;
                    float yA = y0 + rA * (y1 - y0);
                    float yB = y0 + rB * (y1 - y0);
                    float hw = g * 0.56f;
                    float dOff = 0.0068f;
                    int mc = (rng.chance(0.5f) ? 0x8E8578 : 0x9A9083);
                    m.st = S(mc, M_STONE, 0.92f);
                    if (face == 0) {
                        float x = faceCoord - dOff;
                        m.quad(vec3{x, yA, gm + hw}, vec3{x, yA, gm - hw},
                               vec3{x, yB, gm - hw}, vec3{x, yB, gm + hw});
                    } else if (face == 1) {
                        float x = -(faceCoord - dOff);
                        m.quad(vec3{x, yA, gm - hw}, vec3{x, yA, gm + hw},
                               vec3{x, yB, gm + hw}, vec3{x, yB, gm - hw});
                    } else if (face == 2) {
                        float z = faceCoord - dOff;
                        m.quad(vec3{gm - hw, yA, z}, vec3{gm + hw, yA, z},
                               vec3{gm + hw, yB, z}, vec3{gm - hw, yB, z});
                    } else {
                        float z = -(faceCoord - dOff);
                        m.quad(vec3{gm + hw, yA, z}, vec3{gm - hw, yA, z},
                               vec3{gm - hw, yB, z}, vec3{gm + hw, yB, z});
                    }
                }
                cur = t1 + g;
            } else {
                cur = t1;
            }
        }
    };

    m.st = S(0x6B655C, M_STONE, 0.90f);
    m.roundBox(vec3{0.0f, 0.050f, 0.0f}, vec3{0.432f, 0.050f, 0.332f}, 0.012f);

    m.st = S(0x2E2823, M_PLAIN, 0.96f);
    m.bbox(vec3{-CX, 0.090f, -CZ}, vec3{CX, 1.845f, CZ});

    for (int c = 0; c < NC; ++c) {
        float y0 = YB + (float)c * (BH + BG);
        float y1 = y0 + BH;
        float bias = 0.06f + (c >= 6 ? 0.16f + 0.04f * (float)(c - 6) : 0.0f);
        if ((c & 1) == 0) {
            faceRun(0, HX, T, -HZ, HZ, 3, y0, y1, bias, true);
            faceRun(1, HX, T, -HZ, HZ, 3, y0, y1, bias, true);
            faceRun(2, HZ, T, -(HX - T), HX - T, 2, y0, y1, bias, true);
            faceRun(3, HZ, T, -(HX - T), HX - T, 2, y0, y1, bias, true);
        } else {
            faceRun(0, HX, T, -(HZ - T), HZ - T, 3, y0, y1, bias, true);
            faceRun(1, HX, T, -(HZ - T), HZ - T, 3, y0, y1, bias, true);
            faceRun(2, HZ, T, -HX, HX, 3, y0, y1, bias, true);
            faceRun(3, HZ, T, -HX, HX, 3, y0, y1, bias, true);
        }
    }

    for (int c = 0; c < NC - 1; ++c) {
        float yGap = YB + (float)c * (BH + BG) + BH + BG * 0.5f;
        for (int f = 0; f < 4; ++f) {
            int count = (f < 2 ? 2 : 1);
            for (int k = 0; k < count; ++k) {
                if (!rng.chance(0.60f)) continue;
                float center, halfW;
                if (f < 2) {
                    center = rng.r(-HZ * 0.82f, HZ * 0.82f);
                    halfW = rng.r(0.018f, 0.045f);
                } else {
                    center = rng.r(-(HX - T) * 0.80f, (HX - T) * 0.80f);
                    halfW = rng.r(0.018f, 0.045f);
                }
                float hh = BG * 0.58f;
                float yy = yGap + rng.r(-0.002f, 0.002f);
                float dOff = 0.0068f;
                int mc = (rng.chance(0.5f) ? 0x8E8578 : 0x9A9083);
                m.st = S(mc, M_STONE, 0.92f);
                if (f == 0) {
                    float x = HX - dOff;
                    m.quad(vec3{x, yy - hh, center + halfW}, vec3{x, yy - hh, center - halfW},
                           vec3{x, yy + hh, center - halfW}, vec3{x, yy + hh, center + halfW});
                } else if (f == 1) {
                    float x = -(HX - dOff);
                    m.quad(vec3{x, yy - hh, center - halfW}, vec3{x, yy - hh, center + halfW},
                           vec3{x, yy + hh, center + halfW}, vec3{x, yy + hh, center - halfW});
                } else if (f == 2) {
                    float z = HZ - dOff;
                    m.quad(vec3{center - halfW, yy - hh, z}, vec3{center + halfW, yy - hh, z},
                           vec3{center + halfW, yy + hh, z}, vec3{center - halfW, yy + hh, z});
                } else {
                    float z = -(HZ - dOff);
                    m.quad(vec3{center + halfW, yy - hh, z}, vec3{center - halfW, yy - hh, z},
                           vec3{center - halfW, yy + hh, z}, vec3{center + halfW, yy + hh, z});
                }
            }
        }
    }

    m.st = S(0x2B2521, M_PLAIN, 0.96f);
    m.bbox(vec3{-0.422f, 1.824f, -0.322f}, vec3{0.422f, 1.892f, 0.322f});
    faceRun(0, 0.434f, 0.028f, -0.334f, 0.334f, 3, 1.830f, 1.892f, 0.28f, true);
    faceRun(1, 0.434f, 0.028f, -0.334f, 0.334f, 3, 1.830f, 1.892f, 0.28f, true);
    faceRun(2, 0.334f, 0.028f, -0.406f, 0.406f, 2, 1.830f, 1.892f, 0.28f, true);
    faceRun(3, 0.334f, 0.028f, -0.406f, 0.406f, 2, 1.830f, 1.892f, 0.28f, true);

    m.st = S(0x2A2420, M_PLAIN, 0.96f);
    m.bbox(vec3{-0.434f, 1.888f, -0.334f}, vec3{0.434f, 2.024f, 0.334f});
    faceRun(0, 0.446f, 0.028f, -0.346f, 0.346f, 4, 1.892f, 2.014f, 0.42f, true);
    faceRun(1, 0.446f, 0.028f, -0.346f, 0.346f, 4, 1.892f, 2.014f, 0.42f, true);
    faceRun(2, 0.346f, 0.028f, -0.418f, 0.418f, 3, 1.892f, 2.014f, 0.42f, true);
    faceRun(3, 0.346f, 0.028f, -0.418f, 0.418f, 3, 1.892f, 2.014f, 0.42f, true);

    m.st = S(0x6B665E, M_STONE, 0.90f);
    m.roundBox(vec3{0.0f, 2.028f, 0.0f}, vec3{0.449f, 0.018f, 0.349f}, 0.008f);

    for (int p = 0; p < 2; ++p) {
        float pcx = 0.0f;
        float pcz = (p == 0 ? -0.16f : 0.16f);

        m.st = S(p == 0 ? 0xA95A3B : 0x9E5236, M_STONE, 0.82f);
        m.cyl(vec3{pcx, 2.002f, pcz}, vec3{pcx, 2.166f, pcz}, 0.098f, 0.109f, 16, false);

        m.st = S(0x8F4B33, M_STONE, 0.86f);
        m.cyl(vec3{pcx, 2.160f, pcz}, vec3{pcx, 2.196f, pcz}, 0.112f, 0.126f, 16, false);

        const int SEG = 16;
        m.st = S(0xA25A3D, M_STONE, 0.84f);
        for (int i = 0; i < SEG; ++i) {
            float th0 = TAU * (float)i / (float)SEG;
            float th1 = TAU * (float)(i + 1) / (float)SEG;
            float rIn = 0.080f;
            float rOut = 0.126f;
            vec3 a{pcx + rIn * std::cos(th0), 2.196f, pcz + rIn * std::sin(th0)};
            vec3 b{pcx + rIn * std::cos(th1), 2.196f, pcz + rIn * std::sin(th1)};
            vec3 c{pcx + rOut * std::cos(th1), 2.196f, pcz + rOut * std::sin(th1)};
            vec3 d{pcx + rOut * std::cos(th0), 2.196f, pcz + rOut * std::sin(th0)};
            m.quad(a, b, c, d);
        }

        m.st = S(0x1B1817, M_PLAIN, 0.96f);
        for (int i = 0; i < SEG; ++i) {
            float th0 = TAU * (float)i / (float)SEG;
            float th1 = TAU * (float)(i + 1) / (float)SEG;
            float rIn = 0.080f;
            vec3 a{pcx + rIn * std::cos(th0), 2.120f, pcz + rIn * std::sin(th0)};
            vec3 b{pcx + rIn * std::cos(th1), 2.120f, pcz + rIn * std::sin(th1)};
            vec3 c{pcx + rIn * std::cos(th1), 2.196f, pcz + rIn * std::sin(th1)};
            vec3 d{pcx + rIn * std::cos(th0), 2.196f, pcz + rIn * std::sin(th0)};
            m.quad(a, b, c, d);
        }

        m.st = S(0x161413, M_PLAIN, 0.97f);
        m.cyl(vec3{pcx, 2.060f, pcz}, vec3{pcx, 2.125f, pcz}, 0.085f, 0.084f, 12, true);

        m.st = S(0x1E1A18, M_PLAIN, 0.97f);
        for (int k = 0; k < 2; ++k) {
            float thC = (k == 0 ? -0.25f : 0.30f) + rng.r(-0.05f, 0.05f);
            float hw = rng.r(0.05f, 0.085f);
            float yLo = 2.160f + rng.r(0.0f, 0.010f);
            float rLo = 0.112f + (yLo - 2.160f) * (0.014f / 0.036f) + 0.002f;
            float rHi = 0.126f + 0.002f;
            float th0 = thC - hw;
            float th1 = thC + hw;
            vec3 a{pcx + rLo * std::cos(th1), yLo, pcz + rLo * std::sin(th1)};
            vec3 b{pcx + rLo * std::cos(th0), yLo, pcz + rLo * std::sin(th0)};
            vec3 c{pcx + rHi * std::cos(th0), 2.1955f, pcz + rHi * std::sin(th0)};
            vec3 d{pcx + rHi * std::cos(th1), 2.1955f, pcz + rHi * std::sin(th1)};
            m.quad(a, b, c, d);
        }

        m.st = S(0x1C1917, M_PLAIN, 0.96f);
        const int SR = 10;
        float a0 = rng.r(0.0f, TAU);
        for (int s = 0; s < SR; ++s) {
            if (rng.chance(0.12f)) continue;
            float th0 = a0 + TAU * (float)s / (float)SR;
            float th1 = a0 + TAU * (float)(s + 1) / (float)SR - 0.025f;
            float rIn = 0.096f + rng.r(0.0f, 0.004f);
            float rOut = rIn + rng.r(0.018f, 0.070f);
            rOut = clampf(rOut, rIn + 0.012f, 0.172f);
            float yS = 2.04665f;
            vec3 a{pcx + rIn * std::cos(th0), yS, pcz + rIn * std::sin(th0)};
            vec3 b{pcx + rIn * std::cos(th1), yS, pcz + rIn * std::sin(th1)};
            vec3 c{pcx + rOut * std::cos(th1), yS, pcz + rOut * std::sin(th1)};
            vec3 d{pcx + rOut * std::cos(th0), yS, pcz + rOut * std::sin(th0)};
            m.quad(a, b, c, d);
        }
    }

    m.st = S(0x1F1B18, M_PLAIN, 0.97f);
    for (int i = 0; i < 5; ++i) {
        float cx = rng.r(-0.26f, 0.26f);
        float cz = rng.r(-0.30f, 0.30f);
        if (std::fabs(cz) < 0.24f) cz += (cz < 0.0f ? -0.07f : 0.07f);
        float hx = rng.r(0.025f, 0.075f);
        float hz = rng.r(0.018f, 0.055f);
        cx = clampf(cx, -0.40f + hx, 0.40f - hx);
        cz = clampf(cz, -0.31f + hz, 0.31f - hz);
        float yS = 2.04625f;
        vec3 a{cx - hx, yS, cz - hz};
        vec3 b{cx - hx * 0.85f, yS, cz + hz};
        vec3 c{cx + hx, yS, cz + hz * 0.80f};
        vec3 d{cx + hx * 0.92f, yS, cz - hz * 0.90f};
        m.quad(a, b, c, d);
    }

    m.st = S(0x1D1916, M_PLAIN, 0.97f);
    for (int i = 0; i < 5; ++i) {
        float zc = rng.r(-0.28f, 0.28f);
        float wTop = rng.r(0.018f, 0.052f);
        float wBot = rng.r(0.008f, 0.030f);
        float yTop = 2.008f + rng.r(-0.006f, 0.004f);
        float yBot = rng.r(1.905f, 1.965f);
        float x = 0.4474f;
        float yMid = (yTop + yBot) * 0.5f + rng.r(-0.012f, 0.012f);
        float zMid = zc + rng.r(-0.02f, 0.02f);
        float wMid = (wTop + wBot) * 0.5f;
        m.quad(vec3{x, yBot, zc + wBot}, vec3{x, yBot, zc - wBot},
               vec3{x, yMid, zMid - wMid}, vec3{x, yMid, zMid + wMid});
        m.quad(vec3{x, yMid, zMid + wMid}, vec3{x, yMid, zMid - wMid},
               vec3{x, yTop, zc - wTop}, vec3{x, yTop, zc + wTop});
    }

    for (int i = 0; i < 3; ++i) {
        float zc = rng.r(-0.27f, 0.27f);
        float w0 = rng.r(0.012f, 0.030f);
        float w1 = rng.r(0.008f, 0.022f);
        float x = 0.4353f;
        float y0 = 1.890f - rng.r(0.0f, 0.012f);
        float y1 = 1.835f + rng.r(0.0f, 0.012f);
        m.quad(vec3{x, y1, zc + w0}, vec3{x, y1, zc - w0},
               vec3{x, y0, zc - w1}, vec3{x, y0, zc + w1});
    }

    {
        float xc = rng.r(-0.25f, 0.25f);
        float z = 0.3474f;
        float yb = 1.93f, yt = 2.006f, w0 = 0.03f, w1 = 0.018f;
        m.quad(vec3{xc - w0, yb, z}, vec3{xc + w0, yb, z},
               vec3{xc + w1, yt, z}, vec3{xc - w1, yt, z});
    }

    m.st = S(0x2E2823, M_STONE, 0.95f);
    for (int i = 0; i < 3; ++i) {
        float cx = rng.r(-0.30f, 0.30f);
        float cz = rng.r(-0.27f, 0.27f);
        float len = rng.r(0.04f, 0.11f);
        float ang = rng.r(0.0f, TAU);
        float dx = std::cos(ang), dz = std::sin(ang);
        float px = -dz, pz = dx;
        float w = 0.0025f + rng.r(0.0f, 0.002f);
        float y = 2.04645f;
        float lh = len * 0.5f;
        vec3 a{cx - dx * lh + px * w, y, cz - dz * lh + pz * w};
        vec3 b{cx + dx * lh + px * w, y, cz + dz * lh + pz * w};
        vec3 c{cx + dx * lh - px * w, y, cz + dz * lh - pz * w};
        vec3 d{cx - dx * lh - px * w, y, cz - dz * lh - pz * w};
        m.quad(a, b, c, d);
    }

    auto dsq = [&](vec3 a, vec3 b, vec3 c, vec3 d) {
        m.quad(a, b, c, d);
        m.quad(d, c, b, a);
    };

    m.st = S(0x6F7573, M_METAL, 0.60f, 0.0f, 0.82f);
    m.bbox(vec3{0.408f, 0.235f, -0.324f}, vec3{0.424f, 0.405f, 0.324f});
    m.bbox(vec3{-0.424f, 0.235f, -0.324f}, vec3{-0.408f, 0.405f, 0.324f});
    m.bbox(vec3{-0.408f, 0.235f, 0.308f}, vec3{0.408f, 0.405f, 0.324f});
    m.bbox(vec3{-0.408f, 0.235f, -0.324f}, vec3{0.408f, 0.405f, -0.308f});

    const float xb = 0.447f, zb = 0.347f;
    const float xu = 0.4235f, zu = 0.3235f;
    const float yu = 0.252f;

    auto PbF = [&](float t) -> vec3 { return vec3{xb, 0.0f, t * zb}; };
    auto PtF = [&](float t) -> vec3 { return vec3{xu, yu, t * zu}; };
    auto PbB = [&](float t) -> vec3 { return vec3{-xb, 0.0f, t * zb}; };
    auto PtB = [&](float t) -> vec3 { return vec3{-xu, yu, t * zu}; };
    auto PbR = [&](float t) -> vec3 { return vec3{t * xb, 0.0f, zb}; };
    auto PtR = [&](float t) -> vec3 { return vec3{t * xu, yu, zu}; };
    auto PbL = [&](float t) -> vec3 { return vec3{t * xb, 0.0f, -zb}; };
    auto PtL = [&](float t) -> vec3 { return vec3{t * xu, yu, -zu}; };

    float fts[4] = {-1.0f, -0.34f + rng.r(-0.03f, 0.03f), 0.36f + rng.r(-0.03f, 0.03f), 1.0f};
    for (int i = 0; i < 3; ++i) {
        if (i == 1) m.st = S(0x74462F, M_METAL, 0.82f, 0.0f, 0.30f);
        else m.st = S(i == 0 ? 0x707674 : 0x646B69, M_METAL, 0.60f, 0.0f, 0.82f);
        float t0 = fts[i], t1 = fts[i + 1];
        dsq(PbF(t1), PbF(t0), PtF(t0), PtF(t1));
    }

    float bts[3] = {-1.0f, rng.r(-0.08f, 0.08f), 1.0f};
    for (int i = 0; i < 2; ++i) {
        m.st = S(i == 0 ? 0x626967 : 0x6B7270, M_METAL, 0.63f, 0.0f, 0.78f);
        float t0 = bts[i], t1 = bts[i + 1];
        dsq(PbB(t0), PbB(t1), PtB(t1), PtB(t0));
    }

    float rts[3] = {-1.0f, 0.06f + rng.r(-0.05f, 0.05f), 1.0f};
    for (int i = 0; i < 2; ++i) {
        if (i == 1) m.st = S(0x6D4A35, M_METAL, 0.80f, 0.0f, 0.32f);
        else m.st = S(0x6D7472, M_METAL, 0.61f, 0.0f, 0.80f);
        float t0 = rts[i], t1 = rts[i + 1];
        dsq(PbR(t0), PbR(t1), PtR(t1), PtR(t0));
    }

    float lts[3] = {-1.0f, -0.07f + rng.r(-0.05f, 0.05f), 1.0f};
    for (int i = 0; i < 2; ++i) {
        if (i == 0) m.st = S(0x655F58, M_METAL, 0.76f, 0.0f, 0.45f);
        else m.st = S(0x6F7674, M_METAL, 0.60f, 0.0f, 0.82f);
        float t0 = lts[i], t1 = lts[i + 1];
        dsq(PbL(t1), PbL(t0), PtL(t0), PtL(t1));
    }

    vec3 nF = norm(vec3{0.252f, 0.0235f, 0.0f});
    vec3 nB = norm(vec3{-0.252f, 0.0235f, 0.0f});
    vec3 nR = norm(vec3{0.0f, 0.0235f, 0.252f});
    vec3 nL = norm(vec3{0.0f, 0.0235f, -0.252f});

    m.st = S(0x59605E, M_METAL, 0.65f, 0.0f, 0.78f);
    for (int s = 1; s <= 2; ++s) {
        float tc = fts[s];
        float dt = 0.020f / zb;
        float ta = tc - dt, tb = tc + dt;
        dsq(PbF(tb) + nF * 0.0025f, PbF(ta) + nF * 0.0025f,
            PtF(ta) + nF * 0.0025f, PtF(tb) + nF * 0.0025f);
    }
    {
        float tc = bts[1];
        float dt = 0.020f / zb;
        float ta = tc - dt, tb = tc + dt;
        dsq(PbB(ta) + nB * 0.0025f, PbB(tb) + nB * 0.0025f,
            PtB(tb) + nB * 0.0025f, PtB(ta) + nB * 0.0025f);
    }
    {
        float tc = rts[1];
        float dt = 0.020f / xb;
        float ta = tc - dt, tb = tc + dt;
        dsq(PbR(ta) + nR * 0.0025f, PbR(tb) + nR * 0.0025f,
            PtR(tb) + nR * 0.0025f, PtR(ta) + nR * 0.0025f);
    }
    {
        float tc = lts[1];
        float dt = 0.020f / xb;
        float ta = tc - dt, tb = tc + dt;
        dsq(PbL(tb) + nL * 0.0025f, PbL(ta) + nL * 0.0025f,
            PtL(ta) + nL * 0.0025f, PtL(tb) + nL * 0.0025f);
    }

    const float yU = 0.405f, yL = 0.388f;
    const float xU = 0.424f, zU = 0.324f;
    const float xL = 0.444f, zL = 0.344f;
    m.st = S(0x646A68, M_METAL, 0.62f, 0.0f, 0.82f);
    dsq(vec3{xU, yU, -zU}, vec3{xU, yU, zU}, vec3{xL, yL, zL}, vec3{xL, yL, -zL});
    dsq(vec3{-xU, yU, zU}, vec3{-xU, yU, -zU}, vec3{-xL, yL, -zL}, vec3{-xL, yL, zL});
    dsq(vec3{xU, yU, zU}, vec3{-xU, yU, zU}, vec3{-xL, yL, zL}, vec3{xL, yL, zL});
    dsq(vec3{-xU, yU, -zU}, vec3{xU, yU, -zU}, vec3{xL, yL, -zL}, vec3{-xL, yL, -zL});

    m.st = S(0x555B59, M_METAL, 0.55f, 0.0f, 0.86f);
    for (int i = 0; i < 4; ++i) {
        float z = -0.25f + 0.166f * (float)i;
        float yy = 0.336f + (i == 1 || i == 2 ? 0.012f : 0.0f);
        m.cyl(vec3{0.422f, yy, z}, vec3{0.4305f, yy, z}, 0.011f, 0.0085f, 6, true);
    }
    m.cyl(vec3{-0.422f, 0.340f, -0.20f}, vec3{-0.4305f, 0.340f, -0.20f}, 0.011f, 0.0085f, 6, true);
    m.cyl(vec3{-0.422f, 0.340f, 0.20f}, vec3{-0.4305f, 0.340f, 0.20f}, 0.011f, 0.0085f, 6, true);
    m.cyl(vec3{-0.25f, 0.340f, 0.322f}, vec3{-0.25f, 0.340f, 0.3305f}, 0.011f, 0.0085f, 6, true);
    m.cyl(vec3{0.25f, 0.340f, 0.322f}, vec3{0.25f, 0.340f, 0.3305f}, 0.011f, 0.0085f, 6, true);
    m.cyl(vec3{-0.25f, 0.340f, -0.322f}, vec3{-0.25f, 0.340f, -0.3305f}, 0.011f, 0.0085f, 6, true);
    m.cyl(vec3{0.25f, 0.340f, -0.322f}, vec3{0.25f, 0.340f, -0.3305f}, 0.011f, 0.0085f, 6, true);

    auto pAppF = [&](float t, float s) -> vec3 {
        float x = xb + (xu - xb) * s;
        float z = t * (zb + (zu - zb) * s);
        return vec3{x, s * yu, z};
    };
    auto pAppB = [&](float t, float s) -> vec3 {
        float x = -(xb + (xu - xb) * s);
        float z = t * (zb + (zu - zb) * s);
        return vec3{x, s * yu, z};
    };
    auto pAppR = [&](float t, float s) -> vec3 {
        float x = t * (xb + (xu - xb) * s);
        float z = zb + (zu - zb) * s;
        return vec3{x, s * yu, z};
    };
    auto pAppL = [&](float t, float s) -> vec3 {
        float x = t * (xb + (xu - xb) * s);
        float z = -(zb + (zu - zb) * s);
        return vec3{x, s * yu, z};
    };

    m.st = S(0x525856, M_METAL, 0.56f, 0.0f, 0.86f);
    const float rivOff = 0.007f;
    {
        vec3 p = pAppF(-0.55f, 0.70f);
        m.cyl(p - nF * 0.001f, p + nF * rivOff, 0.010f, 0.0075f, 6, true);
        p = pAppF(0.18f, 0.58f);
        m.cyl(p - nF * 0.001f, p + nF * rivOff, 0.010f, 0.0075f, 6, true);
        p = pAppB(0.35f, 0.64f);
        m.cyl(p - nB * 0.001f, p + nB * rivOff, 0.010f, 0.0075f, 6, true);
        p = pAppR(0.22f, 0.66f);
        m.cyl(p - nR * 0.001f, p + nR * rivOff, 0.010f, 0.0075f, 6, true);
        p = pAppL(-0.30f, 0.60f);
        m.cyl(p - nL * 0.001f, p + nL * rivOff, 0.010f, 0.0075f, 6, true);
    }

    m.st = S(0x70482F, M_METAL, 0.85f, 0.0f, 0.25f);
    for (int i = 0; i < 4; ++i) {
        float zc = rng.r(-0.24f, 0.24f);
        float w = rng.r(0.020f, 0.050f);
        float y0 = rng.r(0.255f, 0.325f);
        float h = rng.r(0.016f, 0.038f);
        float x = 0.42445f;
        m.quad(vec3{x, y0, zc + w * 0.8f}, vec3{x, y0 + h * 0.12f, zc - w},
               vec3{x, y0 + h, zc - w * 0.75f}, vec3{x, y0 + h * 0.9f, zc + w});
    }
    {
        float xc = rng.r(-0.20f, 0.20f);
        float w = rng.r(0.022f, 0.055f);
        float y0 = rng.r(0.260f, 0.320f);
        float h = rng.r(0.018f, 0.042f);
        float z = 0.32445f;
        m.quad(vec3{xc - w * 0.8f, y0, z}, vec3{xc + w, y0 + h * 0.1f, z},
               vec3{xc + w * 0.8f, y0 + h, z}, vec3{xc - w, y0 + h * 0.9f, z});
    }

    m.X = X0;
}
static void dsBarbecue(MB &m) {
  if (NightMesh::append<grid_placed_dsBarbecue>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rnd(7319);
    auto rot3 = [](float ry, float rx, float rz) {
        return mQuat(qaxis({0,1,0}, ry)) * mQuat(qaxis({1,0,0}, rx)) * mQuat(qaxis({0,0,1}, rz));
    };
    auto putBox = [&](const mat4 &B, vec3 c, vec3 h, float ry, float rx, float rz, int col, auto mtrl, float rough, float metal = 0.f) {
        m.st = S(col, mtrl, rough, 0.f, metal);
        m.X = B * mTrans(c) * rot3(ry, rx, rz);
        m.box({0,0,0}, h);
    };
    auto putRBox = [&](const mat4 &B, vec3 c, vec3 h, float ph, float ry, float rx, float rz, int col, auto mtrl, float rough) {
        m.st = S(col, mtrl, rough, 0.f, 0.f);
        m.X = B * mTrans(c) * rot3(ry, rx, rz);
        m.roundBox({0,0,0}, h, ph);
    };
    auto putCyl = [&](const mat4 &B, vec3 a, vec3 b, float ra, float rb, int seg, bool cap, int col, auto mtrl, float rough, float metal = 0.f) {
        m.st = S(col, mtrl, rough, 0.f, metal);
        m.X = B;
        m.cyl(a, b, ra, rb, seg, cap);
    };
    auto putBall = [&](const mat4 &B, vec3 c, vec3 rad, int seg, int rings, int col, auto mtrl, float rough, float metal = 0.f) {
        m.st = S(col, mtrl, rough, 0.f, metal);
        m.X = B * mTrans(c);
        m.ball({0,0,0}, rad, seg, rings);
    };
    auto putTube = [&](const mat4 &B, std::vector<vec3> pts, float rad, int seg, int col, auto mtrl, float rough, float metal = 0.f) {
        m.st = S(col, mtrl, rough, 0.f, metal);
        m.X = B;
        m.tube(pts, rad, seg);
    };

    int wc[6] = {0x7d6a54, 0x6d5c49, 0x897660, 0x5f5142, 0x93816a, 0x75624e};
    auto wd = [&]() { return wc[rnd.i(6)]; };

    const float tx = .25f, tz = .05f;
    for (int i = 0; i < 6; ++i) {
        float x = tx - .2775f + i * .111f;
        float yw = rnd.r(-.005f, .005f);
        float ph = .0045f + rnd.r(0.f, .0015f);
        float ln = .540f + rnd.r(-.0025f, .0025f);
        putRBox(X0, {x, .705f, tz}, {.0525f, .0175f, ln}, ph, yw, 0.f, 0.f, wd(), M_WOOD, .82f + rnd.r(0.f, .09f));
    }
    for (int i = 0; i < 4; ++i) {
        int slat = rnd.i(6);
        float xb = tx - .2775f + slat * .111f + rnd.r(-.032f, .032f);
        float zc = tz + rnd.r(-.40f, .40f);
        float hl = rnd.r(.022f, .065f);
        int cc = rnd.chance(.7f) ? 0x3d3128 : 0x9b8975;
        putBox(X0, {xb, .7230f, zc}, {rnd.r(.002f, .0045f), .0009f, hl}, rnd.r(-.012f, .012f), 0.f, 0.f, cc, M_WOOD, .95f);
    }
    putBox(X0, {tx - .285f, .655f, tz}, {.023f, .036f, .50f}, 0.f, 0.f, 0.f, wd(), M_WOOD, .86f);
    putBox(X0, {tx + .285f, .655f, tz}, {.023f, .036f, .50f}, 0.f, 0.f, 0.f, wd(), M_WOOD, .86f);
    putBox(X0, {tx, .655f, tz - .49f}, {.262f, .036f, .022f}, 0.f, 0.f, 0.f, wd(), M_WOOD, .86f);
    putBox(X0, {tx, .655f, tz + .49f}, {.262f, .036f, .022f}, 0.f, 0.f, 0.f, wd(), M_WOOD, .86f);
    putBox(X0, {tx, .680f, tz - .34f}, {.31f, .020f, .022f}, 0.f, 0.f, 0.f, wd(), M_WOOD, .88f);
    putBox(X0, {tx, .680f, tz}, {.31f, .020f, .022f}, 0.f, 0.f, 0.f, wd(), M_WOOD, .88f);
    putBox(X0, {tx, .680f, tz + .34f}, {.31f, .020f, .022f}, 0.f, 0.f, 0.f, wd(), M_WOOD, .88f);

    for (int ix = -1; ix <= 1; ix += 2) {
        for (int iz = -1; iz <= 1; iz += 2) {
            float lx = tx + ix * .262f;
            float lz = tz + iz * .465f;
            int fc = rnd.chance(.4f) ? 0x6e4027 : 0x2e3132;
            putBox(X0, {lx, .011f, lz}, {.036f, .011f, .036f}, 0.f, 0.f, 0.f, fc, M_METAL, .78f, .4f);
            putRBox(X0, {lx, .3205f, lz}, {.031f, .2985f, .031f}, .008f, rnd.r(-.02f, .02f), 0.f, 0.f, wd(), M_WOOD, .86f);
        }
    }
    putCyl(X0, {tx - .262f, .205f, tz - .465f}, {tx - .262f, .205f, tz + .465f}, .022f, .021f, 8, true, wd(), M_WOOD, .87f);
    putCyl(X0, {tx + .262f, .205f, tz - .465f}, {tx + .262f, .205f, tz + .465f}, .021f, .022f, 8, true, wd(), M_WOOD, .87f);
    putCyl(X0, {tx - .262f, .205f, tz}, {tx + .262f, .205f, tz}, .021f, .021f, 8, true, wd(), M_WOOD, .87f);

    for (int sx2 = -1; sx2 <= 1; sx2 += 2) {
        float bx = tx + sx2 * .283f;
        for (int sz2 = -1; sz2 <= 1; sz2 += 2) {
            putCyl(X0, {bx, .575f, tz + sz2 * .438f}, {bx, .223f, tz + sz2 * .175f}, .015f, .015f, 8, true, wd(), M_WOOD, .90f);
        }
    }
    for (int sx3 = -1; sx3 <= 1; sx3 += 2) {
        for (int sz3 = -1; sz3 <= 1; sz3 += 2) {
            float x0 = tx + sx3 * .308f;
            float x1 = x0 + sx3 * .012f;
            int bc = rnd.chance(.35f) ? 0x6e4027 : 0x4a4d50;
            putCyl(X0, {x0, .655f, tz + sz3 * .465f}, {x1, .655f, tz + sz3 * .465f}, .011f, .010f, 6, true, bc, M_METAL, .58f, .75f);
        }
    }

    auto chair = [&](vec3 o, float yaw) {
        mat4 B = X0 * mTrans(o) * mQuat(qaxis({0,1,0}, yaw));
        for (int s = -1; s <= 1; s += 2) {
            putBox(B, {.168f, .011f, s * .172f}, {.030f, .011f, .030f}, 0.f, 0.f, 0.f, 0x2b2d2e, M_RUBBER, .88f);
            putBox(B, {.168f, .202f, s * .172f}, {.023f, .180f, .023f}, rnd.r(-.02f, .02f), 0.f, 0.f, wd(), M_WOOD, .87f);
            putBox(B, {-.185f, .011f, s * .182f}, {.031f, .011f, .031f}, 0.f, 0.f, 0.f, 0x2b2d2e, M_RUBBER, .88f);
            putBox(B, {-.185f, .4335f, s * .182f}, {.025f, .4115f, .025f}, rnd.r(-.015f, .015f), 0.f, 0.f, wd(), M_WOOD, .87f);
        }
        putBox(B, {.168f, .402f, 0.f}, {.020f, .020f, .170f}, 0.f, 0.f, 0.f, wd(), M_WOOD, .88f);
        putBox(B, {-.172f, .402f, 0.f}, {.020f, .020f, .170f}, 0.f, 0.f, 0.f, wd(), M_WOOD, .88f);
        for (int s = -1; s <= 1; s += 2) {
            putBox(B, {0.f, .402f, s * .172f}, {.180f, .020f, .020f}, 0.f, 0.f, 0.f, wd(), M_WOOD, .88f);
        }
        for (int i = 0; i < 5; ++i) {
            float z = -.16f + i * .08f;
            putBox(B, {.010f + rnd.r(-.003f, .003f), .435f, z}, {.195f, .015f, .034f}, rnd.r(-.006f, .006f), 0.f, rnd.r(-.004f, .004f), wd(), M_WOOD, .84f + rnd.r(0.f, .06f));
        }
        for (int i = 0; i < 3; ++i) {
            float y = .545f + i * .10f;
            putBox(B, {-.183f + rnd.r(-.002f, .002f), y, 0.f}, {.015f, .036f, .159f}, rnd.r(-.01f, .01f), 0.f, 0.f, wd(), M_WOOD, .86f);
        }
        putRBox(B, {-.185f, .812f, 0.f}, {.024f, .040f, .208f}, .010f, rnd.r(-.01f, .01f), 0.f, 0.f, wd(), M_WOOD, .85f);
        for (int s = -1; s <= 1; s += 2) {
            putBox(B, {-.0125f, .625f, s * .190f}, {.175f, .018f, .030f}, rnd.r(-.008f, .008f), 0.f, 0.f, wd(), M_WOOD, .83f);
            putBox(B, {.135f, .5135f, s * .180f}, {.018f, .0935f, .018f}, 0.f, 0.f, 0.f, wd(), M_WOOD, .87f);
            float z0 = s * .219f;
            float z1 = s * .232f;
            int bc = rnd.chance(.35f) ? 0x6e4027 : 0x4a4d50;
            putCyl(B, {.135f, .618f, z0}, {.135f, .618f, z1}, .010f, .009f, 6, true, bc, M_METAL, .58f, .75f);
        }
    };
    chair({-.44f, 0.f, -.08f}, .035f);
    chair({.86f, 0.f, .30f}, PI - .04f);

    auto plate = [&](vec3 p) {
        putCyl(X0, {p.x, .7225f, p.z}, {p.x, .7285f, p.z}, .061f, .064f, 12, true, 0xe8e0d2, M_PLAIN, .48f);
        putCyl(X0, {p.x, .7260f, p.z}, {p.x, .7345f, p.z}, .084f, .108f, 16, true, 0xe8e0d2, M_PLAIN, .46f);
        putCyl(X0, {p.x, .7345f, p.z}, {p.x, .7365f, p.z}, .078f, .080f, 14, true, 0xcfc4b0, M_PLAIN, .52f);
    };
    plate({.06f, 0.f, -.08f});
    plate({.44f, 0.f, .285f});

    auto bottle = [&](vec3 b, float s, int glass, int label, int cap) {
        float y = .7225f;
        putCyl(X0, {b.x, y, b.z}, {b.x, y + .085f * s, b.z}, .031f * s, .032f * s, 12, true, glass, M_PLAIN, .14f);
        putCyl(X0, {b.x, y + .082f * s, b.z}, {b.x, y + .118f * s, b.z}, .032f * s, .014f * s, 12, true, glass, M_PLAIN, .14f);
        putCyl(X0, {b.x, y + .116f * s, b.z}, {b.x, y + .188f * s, b.z}, .013f * s, .013f * s, 10, true, glass, M_PLAIN, .14f);
        putCyl(X0, {b.x, y + .183f * s, b.z}, {b.x, y + .193f * s, b.z}, .0155f * s, .0155f * s, 8, true, glass, M_PLAIN, .16f);
        putCyl(X0, {b.x, y + .193f * s, b.z}, {b.x, y + .204f * s, b.z}, .0165f * s, .016f * s, 8, true, cap, M_METAL, .55f, .6f);
        putCyl(X0, {b.x, y + .030f * s, b.z}, {b.x, y + .078f * s, b.z}, .0328f * s, .0328f * s, 12, false, label, M_PLAIN, .78f);
    };
    bottle({.215f, 0.f, -.335f}, 1.04f, 0x2b4a34, 0xd7c7a2, 0x8b6a34);
    bottle({.275f, 0.f, .495f}, 1.07f, 0x482b18, 0xe0d2b4, 0x6d1f20);

    const float gx = -.72f, gz = -.535f, gy = .685f;
    const int steel = 0x3b4043;
    putBall(X0, {gx, gy, gz}, {.208f, .175f, .208f}, 18, 9, 0x22272a, M_CARPAINT, .55f, .15f);
    std::vector<vec3> band;
    for (int i = 0; i <= 18; ++i) {
        float a = TAU * (float)i / 18.f;
        band.push_back(vec3{gx + std::cos(a) * .210f, .685f, gz + std::sin(a) * .210f});
    }
    putTube(X0, band, .011f, 5, steel, M_METAL, .56f, .65f);
    putBox(X0, {gx - .198f, .692f, gz}, {.014f, .035f, .065f}, 0.f, 0.f, 0.f, steel, M_METAL, .58f, .7f);
    putCyl(X0, {gx - .209f, .700f, gz - .070f}, {gx - .209f, .700f, gz - .020f}, .013f, .013f, 8, true, steel, M_METAL, .58f, .7f);
    putCyl(X0, {gx - .209f, .700f, gz + .020f}, {gx - .209f, .700f, gz + .070f}, .013f, .013f, 8, true, steel, M_METAL, .58f, .7f);

    std::vector<vec3> hp = {
        vec3{gx - .060f, .851f, gz}, vec3{gx - .050f, .878f, gz}, vec3{gx, .892f, gz},
        vec3{gx + .050f, .878f, gz}, vec3{gx + .060f, .851f, gz}
    };
    putTube(X0, hp, .011f, 6, 0x503728, M_WOOD, .68f);
    for (int s = -1; s <= 1; s += 2) {
        std::vector<vec3> q = {
            vec3{gx - .045f, .692f, gz + s * .202f}, vec3{gx - .040f, .702f, gz + s * .236f},
            vec3{gx, .706f, gz + s * .246f}, vec3{gx + .040f, .702f, gz + s * .236f},
            vec3{gx + .045f, .692f, gz + s * .202f}
        };
        putTube(X0, q, .009f, 6, 0x34383a, M_METAL, .58f, .7f);
    }
    putCyl(X0, {gx + .178f, .772f, gz}, {gx + .200f, .772f, gz}, .034f, .032f, 12, true, steel, M_METAL, .55f, .7f);
    putCyl(X0, {gx + .199f, .772f, gz}, {gx + .204f, .772f, gz}, .027f, .027f, 12, true, 0xe6dcc4, M_PLAIN, .50f);
    putBox(X0, {gx + .2055f, .775f, gz}, {.0018f, .013f, .0018f}, 0.f, .5f, 0.f, 0x2a1f19, M_PLAIN, .60f);
    putCyl(X0, {gx + .060f, .832f, gz - .075f}, {gx + .060f, .850f, gz - .075f}, .039f, .037f, 10, true, steel, M_METAL, .58f, .6f);
    putBox(X0, {gx + .060f, .8512f, gz - .086f}, {.023f, .0012f, .003f}, 0.f, 0.f, 0.f, 0x101214, M_PLAIN, .85f);
    putBox(X0, {gx + .060f, .8512f, gz - .064f}, {.023f, .0012f, .003f}, 0.f, 0.f, 0.f, 0x101214, M_PLAIN, .85f);

    float wx = gx + .155f;
    float wzL = gz - .190f, wzR = gz + .190f;
    for (int s = -1; s <= 1; s += 2) {
        float wz = gz + s * .190f;
        putCyl(X0, {gx + .085f, .585f, gz + s * .130f}, {wx, .072f, wz}, .013f, .012f, 8, true, steel, M_METAL, .58f, .75f);
        putCyl(X0, {wx, .072f, wz - .024f}, {wx, .072f, wz + .024f}, .072f, .072f, 14, true, 0x191b1c, M_RUBBER, .90f);
        float zh0 = wz + s * .024f;
        float zh1 = wz + s * .034f;
        int hc = rnd.chance(.5f) ? 0x6e4027 : 0x4a4d50;
        putCyl(X0, {wx, .072f, zh0}, {wx, .072f, zh1}, .025f, .022f, 8, true, hc, M_METAL, .62f, .5f);
    }
    putCyl(X0, {wx, .072f, wzL}, {wx, .072f, wzR}, .010f, .010f, 6, true, steel, M_METAL, .60f, .7f);
    putCyl(X0, {gx + .124f, .300f, gz - .163f}, {gx + .124f, .300f, gz + .163f}, .008f, .008f, 6, true, steel, M_METAL, .60f, .7f);
    putCyl(X0, {gx - .100f, .590f, gz}, {gx - .190f, .018f, gz}, .012f, .012f, 8, true, steel, M_METAL, .58f, .75f);
    putCyl(X0, {gx - .190f, .000f, gz}, {gx - .190f, .026f, gz}, .019f, .017f, 8, true, 0x242628, M_RUBBER, .90f);
    putCyl(X0, {gx, .392f, gz}, {gx, .438f, gz}, .085f, .135f, 12, true, 0x4b4037, M_METAL, .84f, .35f);
    putCyl(X0, {gx + .128f, .435f, gz}, {gx + .095f, .535f, gz}, .006f, .006f, 6, true, steel, M_METAL, .60f, .7f);
    putCyl(X0, {gx - .064f, .435f, gz - .111f}, {gx - .048f, .535f, gz - .083f}, .006f, .006f, 6, true, steel, M_METAL, .60f, .7f);
    putCyl(X0, {gx - .064f, .435f, gz + .111f}, {gx - .048f, .535f, gz + .083f}, .006f, .006f, 6, true, steel, M_METAL, .60f, .7f);

    const float sx = -.875f, sz = .525f;
    putBall(X0, {sx, .185f, sz}, {.148f, .185f, .158f}, 14, 8, 0x6c5941, M_CLOTH, .95f);
    putCyl(X0, {sx, .328f, sz}, {sx, .385f, sz}, .092f, .145f, 14, true, 0x6c5941, M_CLOTH, .95f);
    putCyl(X0, {sx, .384f, sz}, {sx, .395f, sz}, .132f, .132f, 12, true, 0x1a1816, M_STONE, .95f);
    std::vector<vec3> rim;
    for (int i = 0; i <= 14; ++i) {
        float a = TAU * (float)i / 14.f;
        rim.push_back(vec3{sx + std::cos(a) * .143f, .391f, sz + std::sin(a) * .143f});
    }
    putTube(X0, rim, .016f, 5, 0x7e684c, M_CLOTH, .95f);
    putRBox(X0, {sx - .055f, .409f, sz + .018f}, {.035f, .018f, .026f}, .010f, rnd.r(-.6f, .6f), rnd.r(-.25f, .25f), rnd.r(-.4f, .4f), 0x19191a, M_STONE, .95f);
    putRBox(X0, {sx - .018f, .413f, sz - .042f}, {.034f, .018f, .025f}, .010f, rnd.r(-.6f, .6f), rnd.r(-.25f, .25f), rnd.r(-.4f, .4f), 0x1d1b19, M_STONE, .95f);
    putRBox(X0, {sx + .028f, .410f, sz + .032f}, {.036f, .018f, .026f}, .010f, rnd.r(-.6f, .6f), rnd.r(-.25f, .25f), rnd.r(-.4f, .4f), 0x19191a, M_STONE, .95f);
    putRBox(X0, {sx + .060f, .408f, sz - .012f}, {.034f, .017f, .025f}, .010f, rnd.r(-.6f, .6f), rnd.r(-.25f, .25f), rnd.r(-.4f, .4f), 0x1d1b19, M_STONE, .95f);
    putRBox(X0, {sx + .175f, .017f, sz + .085f}, {.036f, .017f, .026f}, .010f, .28f, 0.f, 0.f, 0x1a1a1a, M_STONE, .95f);
    putRBox(X0, {sx + .225f, .017f, sz + .135f}, {.034f, .017f, .025f}, .010f, -.48f, 0.f, 0.f, 0x1c1a18, M_STONE, .95f);

    m.X = X0;
}
static void dsSwing(MB &m) {
  if (NightMesh::append<grid_placed_dsSwing>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(0x51A7);

    Finish paint = S(0x2E7C74, M_METAL, 0.62f, 0.0f, 0.18f);
    Finish paintWorn = S(0x7EAAA1, M_METAL, 0.72f, 0.0f, 0.10f);
    Finish primer = S(0x9B9183, M_METAL, 0.82f, 0.0f, 0.05f);
    Finish rustA = S(0x8A4A25, M_METAL, 0.92f, 0.0f, 0.05f);
    Finish rustB = S(0x5E3420, M_METAL, 0.90f, 0.0f, 0.05f);
    Finish rustC = S(0xA8622E, M_METAL, 0.95f, 0.0f, 0.02f);
    Finish steel = S(0x858C8F, M_METAL, 0.56f, 0.0f, 0.65f);
    Finish dark = S(0x34383B, M_METAL, 0.64f, 0.0f, 0.45f);
    Finish bolt = S(0x9EA4A6, M_METAL, 0.58f, 0.0f, 0.72f);
    Finish rubber = S(0x1E2021, M_RUBBER, 0.92f);
    Finish boardPaint = S(0xB24A35, M_PLAIN, 0.68f, 0.0f, 0.0f);
    Finish woodA = S(0xBE8A55, M_WOOD, 0.78f);
    Finish woodB = S(0x8C5B34, M_WOOD, 0.82f);
    Finish chainA = S(0x5A6064, M_METAL, 0.58f, 0.0f, 0.55f);
    Finish chainB = S(0x3D4245, M_METAL, 0.66f, 0.0f, 0.45f);

    auto sleeve = [&](vec3 a, vec3 b, float ra, float rb, float t0, float t1, float extra, const Finish &f) {
        vec3 p0 = lerp(a, b, t0);
        vec3 p1 = lerp(a, b, t1);
        float r0 = ra + (rb - ra) * t0 + extra;
        float r1 = ra + (rb - ra) * t1 + extra;
        m.st = f;
        m.cyl(p0, p1, r0, r1, 8, false);
    };

    const float HY = 2.02f;
    m.st = paint;
    m.cyl(vec3{0, HY, -1.27f}, vec3{0, HY, 1.27f}, 0.05f, 0.05f, 14, true);
    for (int s = -1; s <= 1; s += 2) {
        m.st = dark;
        m.cyl(vec3{0, HY, s * 1.242f}, vec3{0, HY, s * 1.282f}, 0.061f, 0.058f, 12, true);
        m.st = bolt;
        m.cyl(vec3{0, HY, s * 1.282f}, vec3{0, HY, s * 1.294f}, 0.020f, 0.016f, 8, true);
    }

    float rz[5] = {-1.08f, -0.68f, -0.15f, 0.10f, 1.06f};
    float rl[5] = {0.070f, 0.105f, 0.060f, 0.085f, 0.055f};
    for (int i = 0; i < 5; ++i) {
        m.st = (i % 3 == 0) ? rustA : ((i % 3 == 1) ? rustB : rustC);
        m.cyl(vec3{0, HY, rz[i] - rl[i]}, vec3{0, HY, rz[i] + rl[i]}, 0.0528f, 0.0528f, 10, false);
    }
    float wz[4] = {-0.93f, -0.29f, 0.27f, 0.94f};
    float wl[4] = {0.045f, 0.035f, 0.050f, 0.035f};
    for (int i = 0; i < 4; ++i) {
        m.st = (i % 2 == 0) ? paintWorn : primer;
        m.cyl(vec3{0, HY, wz[i] - wl[i]}, vec3{0, HY, wz[i] + wl[i]}, 0.0518f, 0.0518f, 10, false);
    }

    for (int sz = -1; sz <= 1; sz += 2) {
        float z = sz * 1.20f;
        m.st = paint;
        m.ball(vec3{0, 2.005f, z}, vec3{0.068f, 0.068f, 0.060f}, 10, 6);
        for (int sx = -1; sx <= 1; sx += 2) {
            vec3 foot{sx * 0.68f, 0.045f, z};
            vec3 top{0.0f, 1.995f, z};
            m.st = paint;
            m.cyl(foot, top, 0.038f, 0.034f, 10, true);
            m.st = rubber;
            m.cyl(vec3{sx * 0.68f, 0.0f, z}, vec3{sx * 0.68f, 0.062f, z}, 0.090f, 0.075f, 12, true);
            m.st = dark;
            m.cyl(vec3{sx * 0.68f, 0.055f, z}, vec3{sx * 0.68f, 0.080f, z}, 0.064f, 0.060f, 8, true);
            float t0 = r.r(0.06f, 0.10f);
            float t1 = t0 + r.r(0.08f, 0.14f);
            const Finish &rf = r.chance(0.5f) ? rustA : rustB;
            sleeve(foot, top, 0.038f, 0.034f, t0, t1, 0.0035f, rf);
            float tm = r.r(0.32f, 0.62f);
            float te = tm + r.r(0.05f, 0.09f);
            const Finish &rf2 = r.chance(0.5f) ? rustC : rustA;
            sleeve(foot, top, 0.038f, 0.034f, tm, te, 0.0030f, rf2);
            float tw = r.r(0.65f, 0.82f);
            const Finish &rw = r.chance(0.5f) ? paintWorn : primer;
            sleeve(foot, top, 0.038f, 0.034f, tw, tw + 0.05f, 0.0025f, rw);
        }
        float xl = 0.4935f, xu = 0.2635f;
        m.st = paint;
        m.cyl(vec3{-xl, 0.58f, z}, vec3{xl, 0.58f, z}, 0.026f, 0.026f, 8, true);
        m.cyl(vec3{-xu, 1.24f, z}, vec3{xu, 1.24f, z}, 0.024f, 0.024f, 8, true);
        m.st = rustB;
        m.cyl(vec3{-0.16f, 0.58f, z}, vec3{0.04f, 0.58f, z}, 0.0285f, 0.0285f, 8, false);
        m.st = bolt;
        for (int sx = -1; sx <= 1; sx += 2) {
            m.cyl(vec3{sx * xl, 0.58f, z + sz * 0.015f}, vec3{sx * xl, 0.58f, z + sz * 0.060f}, 0.017f, 0.016f, 6, true);
            m.cyl(vec3{sx * xu, 1.24f, z + sz * 0.015f}, vec3{sx * xu, 1.24f, z + sz * 0.060f}, 0.015f, 0.014f, 6, true);
        }
    }

    float swingZ[2] = {-0.62f, 0.62f};
    const float L = 0.072f, W = 0.024f, y0 = 1.823f, pitch = 0.1279f;
    float ys[7] = {L, L * 0.55f, -L * 0.55f, -L, -L * 0.55f, L * 0.55f, L};
    float us[7] = {0.0f, W, W, 0.0f, -W, -W, 0.0f};
    for (int si = 0; si < 2; ++si) {
        float zc = swingZ[si];
        m.st = boardPaint;
        m.roundBox(vec3{0, 0.56f, zc}, vec3{0.105f, 0.024f, 0.235f}, 0.012f);
        for (int k = 0; k < 4; ++k) {
            float px = r.r(-0.055f, 0.055f);
            float pz = zc + r.r(-0.17f, 0.17f);
            m.st = r.chance(0.55f) ? woodA : woodB;
            m.box(vec3{px, 0.5842f, pz}, vec3{r.r(0.016f, 0.040f), 0.0017f, r.r(0.025f, 0.060f)});
        }
        for (int k = 0; k < 2; ++k) {
            float sx = (k == 0) ? -1.0f : 1.0f;
            float pz = zc + r.r(-0.16f, 0.16f);
            m.st = r.chance(0.5f) ? woodA : woodB;
            m.box(vec3{sx * 0.1052f, 0.56f + r.r(-0.006f, 0.006f), pz}, vec3{0.0032f, r.r(0.012f, 0.018f), r.r(0.03f, 0.055f)});
        }
        for (int sd = -1; sd <= 1; sd += 2) {
            float cz = zc + sd * 0.205f;
            m.st = dark;
            m.cyl(vec3{0, HY, cz - 0.036f}, vec3{0, HY, cz + 0.036f}, 0.064f, 0.064f, 10, true);
            m.st = steel;
            m.box(vec3{-0.027f, 1.930f, cz}, vec3{0.005f, 0.065f, 0.018f});
            m.box(vec3{ 0.027f, 1.930f, cz}, vec3{0.005f, 0.065f, 0.018f});
            m.st = bolt;
            m.cyl(vec3{-0.042f, 1.881f, cz}, vec3{0.042f, 1.881f, cz}, 0.007f, 0.007f, 6, true);
            for (int i = 0; i < 10; ++i) {
                float cy = y0 - i * pitch;
                bool zy = (i % 2 == 0);
                if (r.chance(0.14f)) m.st = r.chance(0.5f) ? rustA : rustB;
                else m.st = (i % 3 == 0) ? chainA : chainB;
                std::vector<vec3> pts;
                pts.reserve(7);
                for (int k = 0; k < 7; ++k) {
                    if (zy) pts.push_back(vec3{0.0f, cy + ys[k], cz + us[k]});
                    else pts.push_back(vec3{us[k], cy + ys[k], cz});
                }
                m.tube(pts, 0.0065f, 4);
            }
            m.st = dark;
            m.box(vec3{0, 0.56f, cz}, vec3{0.113f, 0.030f, 0.016f});
            m.st = bolt;
            m.cyl(vec3{-0.060f, 0.586f, cz}, vec3{-0.060f, 0.604f, cz}, 0.010f, 0.009f, 6, true);
            m.cyl(vec3{ 0.060f, 0.586f, cz}, vec3{ 0.060f, 0.604f, cz}, 0.010f, 0.009f, 6, true);
            m.st = steel;
            m.box(vec3{0, 0.608f, cz - 0.016f}, vec3{0.016f, 0.024f, 0.004f});
            m.box(vec3{0, 0.608f, cz + 0.016f}, vec3{0.016f, 0.024f, 0.004f});
            m.st = bolt;
            m.cyl(vec3{0, 0.614f, cz - 0.030f}, vec3{0, 0.614f, cz + 0.030f}, 0.007f, 0.007f, 6, true);
        }
    }
    m.X = X0;
}
static void dsWardrobe(MB &m) {
  if (NightMesh::append<grid_placed_dsWardrobe>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(123);
    const float zr = -0.385f;
    const float ry = 1.595f;
    const int woodD = 0x4B301C, woodM = 0x7A4E2C;

    m.st = S(woodD, M_WOOD, 0.64f);
    const float lx[2] = {-0.245f, 0.205f};
    const float lz[2] = {-0.565f, 0.565f};
    for (int ix = 0; ix < 2; ++ix) {
        for (int iz = 0; iz < 2; ++iz) {
            float x = lx[ix], z = lz[iz];
            m.cyl(vec3{x, 0.f, z}, vec3{x, 0.085f, z}, 0.024f, 0.031f, 8, true);
        }
    }
    m.st = S(0x8C6D38, M_METAL, 0.52f, 0.f, 0.75f);
    for (int ix = 0; ix < 2; ++ix) {
        for (int iz = 0; iz < 2; ++iz) {
            float x = lx[ix], z = lz[iz];
            m.cyl(vec3{x, 0.f, z}, vec3{x, 0.013f, z}, 0.026f, 0.027f, 6, true);
        }
    }

    m.st = S(0x583820, M_WOOD, 0.62f);
    m.box(vec3{0.209f, 0.062f, 0.f}, vec3{0.022f, 0.018f, 0.59f});
    m.box(vec3{-0.026f, 0.062f, 0.585f}, vec3{0.25f, 0.018f, 0.012f});
    m.box(vec3{-0.026f, 0.062f, -0.585f}, vec3{0.25f, 0.018f, 0.012f});

    m.st = S(0x6B4326, M_WOOD, 0.60f);
    m.roundBox(vec3{-0.026f, 0.095f, 0.f}, vec3{0.274f, 0.015f, 0.65f}, 0.006f);

    m.st = S(0xB88B5A, M_WOOD, 0.68f);
    m.box(vec3{-0.015f, 0.116f, 0.f}, vec3{0.254f, 0.007f, 0.61f});

    m.st = S(0x3D2818, M_WOOD, 0.68f);
    m.box(vec3{-0.294f, 0.975f, 0.f}, vec3{0.006f, 0.855f, 0.62f});

    const int bp[5] = {0xB88B5A, 0xC19563, 0xAC8152, 0xC59B6B, 0xB08657};
    for (int i = 0; i < 5; ++i) {
        m.st = S(bp[i], M_WOOD, 0.66f + 0.02f * (i % 2));
        m.box(vec3{-0.283f, 0.975f, -0.496f + i * 0.248f}, vec3{0.005f, 0.852f, 0.122f});
    }

    m.st = S(0xA97C4E, M_WOOD, 0.67f);
    m.box(vec3{-0.015f, 0.969f, -0.612f}, vec3{0.254f, 0.846f, 0.004f});

    m.st = S(woodM, M_WOOD, 0.58f);
    m.roundBox(vec3{-0.026f, 0.9525f, 0.629f}, vec3{0.274f, 0.8725f, 0.013f}, 0.005f);
    m.roundBox(vec3{-0.026f, 0.9525f, -0.629f}, vec3{0.274f, 0.8725f, 0.013f}, 0.005f);

    m.st = S(0x5E3C22, M_WOOD, 0.60f);
    for (int s = -1; s <= 1; s += 2) {
        float zc = (float)s * 0.646f;
        m.box(vec3{-0.230f, 0.96f, zc}, vec3{0.022f, 0.70f, 0.004f});
        m.box(vec3{0.175f, 0.96f, zc}, vec3{0.022f, 0.70f, 0.004f});
        m.box(vec3{-0.0275f, 0.30f, zc}, vec3{0.181f, 0.022f, 0.004f});
        m.box(vec3{-0.0275f, 1.62f, zc}, vec3{0.181f, 0.022f, 0.004f});
    }

    m.st = S(woodM, M_WOOD, 0.56f);
    m.roundBox(vec3{-0.001f, 1.8375f, 0.f}, vec3{0.299f, 0.0125f, 0.65f}, 0.006f);

    m.st = S(0x5C3B21, M_WOOD, 0.60f);
    m.box(vec3{0.270f, 1.8125f, 0.f}, vec3{0.022f, 0.0125f, 0.635f});

    m.st = S(0x34302C, M_METAL, 0.55f, 0.f, 0.55f);
    m.box(vec3{0.272f, 1.785f, 0.f}, vec3{0.024f, 0.015f, 0.642f});
    m.box(vec3{0.271f, 0.1225f, 0.f}, vec3{0.025f, 0.0125f, 0.642f});

    m.st = S(0x996B42, M_WOOD, 0.62f);
    m.box(vec3{0.239f, 0.955f, -0.604f}, vec3{0.008f, 0.825f, 0.008f});

    m.st = S(0xA87B4E, M_WOOD, 0.66f);
    m.box(vec3{-0.025f, 0.963f, -0.135f}, vec3{0.253f, 0.862f, 0.009f});

    m.st = S(0xB28455, M_WOOD, 0.68f);
    m.box(vec3{-0.023f, 1.686f, -0.3775f}, vec3{0.257f, 0.011f, 0.2335f});
    m.box(vec3{0.231f, 1.674f, -0.3775f}, vec3{0.006f, 0.024f, 0.2335f});

    m.st = S(0xCED3D8, M_METAL, 0.22f, 0.f, 0.92f);
    m.cyl(vec3{-0.245f, ry, zr}, vec3{0.232f, ry, zr}, 0.013f, 0.013f, 12, true);
    m.st = S(0x9C824F, M_METAL, 0.50f, 0.f, 0.70f);
    m.roundBox(vec3{-0.262f, ry, zr}, vec3{0.018f, 0.034f, 0.022f}, 0.005f);
    m.box(vec3{0.226f, 1.632f, zr}, vec3{0.006f, 0.046f, 0.010f});

    const int swCols[3] = {0xA9863F, 0x868A88, 0x6E3C3E};
    for (int k = 0; k < 3; ++k) {
        float ox = r.r(-0.007f, 0.007f), oz = r.r(-0.006f, 0.006f);
        m.st = S(swCols[k], M_CLOTH, 0.92f);
        m.roundBox(vec3{-0.155f + ox, 1.717f + k * 0.040f, -0.44f + oz},
                   vec3{0.105f, 0.020f, 0.145f}, 0.010f);
    }

    m.st = S(0xE2D4BA, M_PLAIN, 0.70f);
    m.cyl(vec3{0.090f, 1.697f, -0.420f}, vec3{0.090f, 1.766f, -0.420f}, 0.108f, 0.110f, 12, true);
    m.st = S(0xD2BFA0, M_PLAIN, 0.70f);
    m.cyl(vec3{0.090f, 1.766f, -0.420f}, vec3{0.090f, 1.782f, -0.420f}, 0.116f, 0.115f, 12, true);
    m.st = S(0x8F4B52, M_CLOTH, 0.80f);
    m.cyl(vec3{0.090f, 1.728f, -0.420f}, vec3{0.090f, 1.754f, -0.420f}, 0.112f, 0.112f, 12, true);

    const int pal[6] = {0x8A5A35, 0x95653F, 0x7D4F2D, 0x8F603A, 0x845632, 0x9A6B44};
    auto door = [&](float zc, float xc, bool handle) {
        m.st = S(0x543620, M_WOOD, 0.62f);
        m.roundBox(vec3{xc, 0.955f, zc}, vec3{0.005f, 0.825f, 0.3225f}, 0.0025f);
        float fx = xc + 0.008f;
        float hw = 0.3225f;
        m.st = S(0x603D23, M_WOOD, 0.58f);
        m.box(vec3{fx, 0.955f, zc - hw + 0.033f}, vec3{0.003f, 0.818f, 0.033f});
        m.box(vec3{fx, 0.955f, zc + hw - 0.033f}, vec3{0.003f, 0.818f, 0.033f});
        m.box(vec3{fx, 1.739f, zc}, vec3{0.003f, 0.039f, hw - 0.066f});
        m.box(vec3{fx, 0.171f, zc}, vec3{0.003f, 0.039f, hw - 0.066f});
        for (int k = 0; k < 5; ++k) {
            float zk = zc - 0.2052f + k * 0.1026f;
            float px = xc + 0.006f + r.r(-0.0004f, 0.0005f);
            m.st = S(pal[r.i(6)], M_WOOD, 0.60f + r.r(-0.04f, 0.04f));
            m.box(vec3{px, 0.955f, zk}, vec3{0.002f, 0.749f, 0.0506f});
        }
        if (handle) {
            m.st = S(0xC6AA62, M_METAL, 0.45f, 0.f, 0.80f);
            float hz = zc + hw - 0.033f;
            m.cyl(vec3{0.2905f, 0.93f, hz}, vec3{0.2905f, 1.25f, hz}, 0.007f, 0.007f, 8, true);
            m.box(vec3{0.286f, 0.97f, hz}, vec3{0.0045f, 0.012f, 0.010f});
            m.box(vec3{0.286f, 1.21f, hz}, vec3{0.0045f, 0.012f, 0.010f});
        }
    };
    door(0.3175f, 0.2545f, false);
    door(0.0225f, 0.2705f, true);

    auto hangerLocal = [&]() {
        m.st = S(0xC5CACE, M_METAL, 0.28f, 0.f, 0.90f);
        m.tube(std::vector<vec3>{
            vec3{0.f, 1.552f, 0.f},
            vec3{0.f, ry - 0.024f, -0.013f},
            vec3{0.f, ry - 0.002f, -0.0175f},
            vec3{0.f, ry + 0.017f, 0.002f},
            vec3{0.f, ry - 0.006f, 0.0175f}
        }, 0.0045f, 5);
        m.st = S(0xC49B66, M_WOOD, 0.55f);
        m.cyl(vec3{0.f, 1.552f, 0.f}, vec3{0.f, 1.500f, -0.178f}, 0.0115f, 0.0075f, 6, true);
        m.cyl(vec3{0.f, 1.552f, 0.f}, vec3{0.f, 1.500f, 0.178f}, 0.0115f, 0.0075f, 6, true);
    };

    auto shirt = [&](float xh, int col, int colD, int colL, int colBtn, float sway, float len) {
        const mat4 Xg = m.X;
        m.X = Xg * mTrans(vec3{xh, ry, zr}) * mQuat(qaxis(vec3{1, 0, 0}, sway)) *
              mTrans(vec3{0.f, -ry, 0.f});
        hangerLocal();
        const float top = 1.525f, bot = top - len;
        const float cy = (top + bot) * 0.5f, hy = (top - bot) * 0.5f;
        m.st = S(col, M_CLOTH, 0.93f);
        m.roundBox(vec3{0.f, cy, 0.f}, vec3{0.022f, hy, 0.182f}, 0.014f);
        m.st = S(colD, M_CLOTH, 0.90f);
        m.box(vec3{0.008f, top + 0.006f, 0.f}, vec3{0.020f, 0.014f, 0.056f});
        for (int s = -1; s <= 1; s += 2) {
            const mat4 Xc = m.X;
            m.X = Xc * mTrans(vec3{0.024f, top + 0.004f, (float)s * 0.057f}) *
                  mQuat(qaxis(vec3{1, 0, 0}, (float)(-s) * 0.52f));
            m.box(vec3{0.f, 0.f, 0.f}, vec3{0.012f, 0.046f, 0.028f});
            m.X = Xc;
        }
        m.st = S(colL, M_CLOTH, 0.90f);
        m.box(vec3{0.023f, cy + 0.01f, 0.f}, vec3{0.004f, hy * 0.86f, 0.011f});
        m.st = S(colBtn, M_PLAIN, 0.55f);
        for (int k = 0; k < 3; ++k) {
            float by = bot + 0.14f + (len - 0.26f) * (0.5f * k) + r.r(-0.008f, 0.008f);
            m.box(vec3{0.0305f, by, 0.f}, vec3{0.0025f, 0.0085f, 0.0085f});
        }
        m.st = S(colD, M_CLOTH, 0.90f);
        m.box(vec3{0.024f, top - 0.205f, -0.105f}, vec3{0.0035f, 0.052f, 0.050f});
        m.st = S(colL, M_CLOTH, 0.95f);
        m.box(vec3{0.023f, cy - 0.09f, -0.055f}, vec3{0.003f, hy * 0.52f, 0.012f});
        float sy = top - 0.60f + r.r(-0.012f, 0.012f);
        for (int s = -1; s <= 1; s += 2) {
            float sf = (float)s;
            m.st = S(col, M_CLOTH, 0.93f);
            m.cyl(vec3{0.f, top - 0.068f, sf * 0.160f}, vec3{0.012f, sy, sf * 0.166f},
                  0.044f, 0.034f, 8, true);
            m.st = S(colD, M_CLOTH, 0.90f);
            m.cyl(vec3{0.012f, sy, sf * 0.166f}, vec3{0.015f, sy - 0.047f, sf * 0.167f},
                  0.038f, 0.036f, 6, true);
        }
        m.X = Xg;
    };

    auto coat = [&](float xh, int col, int colD, int colBtn, float sway, float len) {
        const mat4 Xg = m.X;
        m.X = Xg * mTrans(vec3{xh, ry, zr}) * mQuat(qaxis(vec3{1, 0, 0}, sway)) *
              mTrans(vec3{0.f, -ry, 0.f});
        hangerLocal();
        const float top = 1.530f, bot = top - len;
        const float cy = (top + bot) * 0.5f, hy = (top - bot) * 0.5f;
        m.st = S(col, M_CLOTH, 0.87f);
        m.roundBox(vec3{0.f, cy, 0.f}, vec3{0.032f, hy, 0.188f}, 0.022f);
        m.st = S(colD, M_CLOTH, 0.84f);
        m.box(vec3{0.008f, top + 0.006f, 0.f}, vec3{0.030f, 0.019f, 0.070f});
        for (int s = -1; s <= 1; s += 2) {
            const mat4 Xc = m.X;
            m.X = Xc * mTrans(vec3{0.038f, top - 0.135f, (float)s * 0.070f}) *
                  mQuat(qaxis(vec3{1, 0, 0}, (float)(-s) * 0.42f));
            m.box(vec3{0.f, 0.f, 0.f}, vec3{0.007f, 0.095f, 0.045f});
            m.X = Xc;
        }
        m.box(vec3{0.034f, cy - 0.06f, -0.035f}, vec3{0.004f, hy - 0.14f, 0.018f});
        float yb = bot + 0.54f;
        m.st = S(colBtn, M_PLAIN, 0.55f);
        const float bys[4] = {yb + 0.25f, yb + 0.12f, yb - 0.14f, yb - 0.27f};
        for (int k = 0; k < 4; ++k) {
            m.box(vec3{0.0415f, bys[k] + r.r(-0.006f, 0.006f), -0.035f},
                  vec3{0.0025f, 0.011f, 0.011f});
        }
        m.st = S(colD, M_CLOTH, 0.86f);
        m.box(vec3{0.038f, yb, 0.f}, vec3{0.005f, 0.022f, 0.186f});
        m.st = S(0xB08A44, M_METAL, 0.48f, 0.f, 0.80f);
        m.box(vec3{0.046f, yb, -0.060f}, vec3{0.006f, 0.030f, 0.034f});
        m.st = S(colD, M_CLOTH, 0.86f);
        for (int s = -1; s <= 1; s += 2)
            m.box(vec3{0.035f, bot + 0.26f, (float)s * 0.112f}, vec3{0.005f, 0.020f, 0.050f});
        float sy = bot + 0.31f;
        for (int s = -1; s <= 1; s += 2) {
            float sf = (float)s;
            m.st = S(col, M_CLOTH, 0.87f);
            m.cyl(vec3{0.f, top - 0.07f, sf * 0.158f}, vec3{0.014f, sy, sf * 0.166f},
                  0.048f, 0.036f, 8, true);
            m.st = S(colD, M_CLOTH, 0.84f);
            m.cyl(vec3{0.014f, sy, sf * 0.166f}, vec3{0.017f, sy - 0.055f, sf * 0.166f},
                  0.041f, 0.039f, 6, true);
        }
        m.X = Xg;
    };

    float sw1 = r.r(-0.012f, 0.012f), sw2 = r.r(-0.012f, 0.012f);
    float sw3 = r.r(-0.012f, 0.012f), sw4 = r.r(-0.012f, 0.012f);
    coat(-0.165f, 0xA98252, 0x87653D, 0x3A2A20, sw1, 1.010f);
    shirt(-0.060f, 0xA9BCD0, 0x91A7BE, 0xC2D1E0, 0xEDE7DB, sw2, 0.750f);
    coat(0.045f, 0x344152, 0x27313F, 0xB6934C, sw3, 1.075f);
    shirt(0.155f, 0xEDE4D1, 0xD7C9AC, 0xF6F0E3, 0x4A3D31, sw4, 0.730f);

    const float shz[2] = {-0.47f, -0.36f};
    for (int i = 0; i < 2; ++i) {
        float z = shz[i];
        m.st = S(0x282420, M_RUBBER, 0.80f);
        m.box(vec3{0.11f, 0.131f, z}, vec3{0.125f, 0.008f, 0.043f});
        m.st = S(0x5B3A24, M_PLAIN, 0.60f);
        m.roundBox(vec3{0.115f, 0.158f, z}, vec3{0.112f, 0.028f, 0.038f}, 0.018f);
        m.st = S(0x2B211A, M_PLAIN, 0.70f);
        m.box(vec3{0.050f, 0.184f, z}, vec3{0.045f, 0.004f, 0.024f});
    }

    const mat4 Xs = m.X;
    float yaw = -0.085f + r.r(-0.015f, 0.015f);
    m.X = Xs * mTrans(vec3{-0.015f, 1.850f, 0.095f}) * mQuat(qaxis(vec3{0, 1, 0}, yaw));

    m.st = S(0x2E585E, M_CARPAINT, 0.52f);
    m.roundBox(vec3{0.f, 0.065f, 0.f}, vec3{0.18f, 0.065f, 0.31f}, 0.018f);

    m.st = S(0x3E2D1F, M_PLAIN, 0.62f);
    m.box(vec3{0.180f, 0.096f, 0.f}, vec3{0.003f, 0.003f, 0.285f});

    const float zs[2] = {-0.185f, 0.185f};
    m.st = S(0x6A4528, M_PLAIN, 0.66f);
    for (int s = 0; s < 2; ++s) {
        float z = zs[s];
        m.box(vec3{0.f, 0.134f, z}, vec3{0.186f, 0.006f, 0.028f});
        m.box(vec3{0.184f, 0.067f, z}, vec3{0.006f, 0.065f, 0.028f});
        m.box(vec3{-0.184f, 0.067f, z}, vec3{0.006f, 0.065f, 0.028f});
    }
    for (int s = 0; s < 2; ++s) {
        float z = zs[s];
        m.st = S(0x9E7F42, M_METAL, 0.50f, 0.f, 0.80f);
        m.box(vec3{0.193f, 0.072f, z}, vec3{0.005f, 0.024f, 0.026f});
        m.st = S(0x2B2218, M_PLAIN, 0.60f);
        m.box(vec3{0.1965f, 0.072f, z}, vec3{0.0025f, 0.011f, 0.013f});
    }

    m.st = S(0x51341F, M_PLAIN, 0.66f);
    m.tube(std::vector<vec3>{
        vec3{0.186f, 0.064f, -0.092f},
        vec3{0.208f, 0.060f, -0.078f},
        vec3{0.218f, 0.058f, 0.f},
        vec3{0.208f, 0.060f, 0.078f},
        vec3{0.186f, 0.064f, 0.092f}
    }, 0.009f, 6);
    m.box(vec3{0.184f, 0.064f, -0.094f}, vec3{0.006f, 0.020f, 0.012f});
    m.box(vec3{0.184f, 0.064f, 0.094f}, vec3{0.006f, 0.020f, 0.012f});

    for (int s = -1; s <= 1; s += 2) {
        float z = (float)s * 0.235f;
        m.st = S(0xA07F42, M_METAL, 0.50f, 0.f, 0.80f);
        m.box(vec3{0.185f, 0.094f, z}, vec3{0.006f, 0.022f, 0.022f});
        m.st = S(0x2B2218, M_PLAIN, 0.60f);
        m.box(vec3{0.1905f, 0.088f, z}, vec3{0.003f, 0.010f, 0.012f});
    }

    m.st = S(0x4C3220, M_PLAIN, 0.66f);
    for (int sz = -1; sz <= 1; sz += 2) {
        for (int k = 0; k < 2; ++k) {
            float yy = (k == 0) ? 0.020f : 0.110f;
            m.box(vec3{0.180f, yy, (float)sz * 0.292f}, vec3{0.008f, 0.020f, 0.026f});
        }
    }

    m.st = S(0xD9CCB0, M_PLAIN, 0.70f);
    m.box(vec3{-0.050f + r.r(-0.008f, 0.008f), 0.1315f, 0.070f + r.r(-0.008f, 0.008f)},
          vec3{0.050f, 0.0015f, 0.035f});
    m.st = S(0xA85A45, M_PLAIN, 0.70f);
    m.box(vec3{0.180f, 0.026f, 0.045f}, vec3{0.002f, 0.015f, 0.030f});
    m.st = S(0xC9A24E, M_PLAIN, 0.70f);
    m.box(vec3{0.180f, 0.026f, -0.045f}, vec3{0.002f, 0.012f, 0.022f});

    m.X = Xs;
    m.X = X0;
}
static void dsWasher(MB &m) {
  if (NightMesh::append<grid_placed_dsWasher>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(123);

    for (int ix = 0; ix < 2; ++ix) {
        for (int iz = 0; iz < 2; ++iz) {
            float fx = ix ? 0.205f : -0.215f;
            float fz = iz ? 0.225f : -0.225f;
            m.X = X0 * mTrans(vec3{fx, 0.0f, fz}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, r.r(0.0f, TAU)));
            m.st = S(0x1B1B1D, M_RUBBER, 0.85f);
            m.cyl(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0f, 0.012f, 0.0f}, 0.030f, 0.030f, 10, true);
            m.st = S(0x4C5157, M_METAL, 0.5f, 0.0f, 0.6f);
            m.cyl(vec3{0.0f, 0.010f, 0.0f}, vec3{0.0f, 0.048f, 0.0f}, 0.021f, 0.021f, 8, true);
            m.st = S(0xB9BEC3, M_METAL, 0.45f, 0.0f, 0.8f);
            m.cyl(vec3{0.0f, 0.026f, 0.0f}, vec3{0.0f, 0.042f, 0.0f}, 0.029f, 0.029f, 6, true);
        }
    }
    m.X = X0;

    m.st = S(0xE9E9E4, M_CARPAINT, 0.55f);
    m.roundBox(vec3{-0.025f, 0.445f, 0.0f}, vec3{0.275f, 0.405f, 0.295f}, 0.015f);

    m.st = S(0xEFEFEA, M_CARPAINT, 0.5f);
    m.roundBox(vec3{-0.0175f, 0.865f, 0.0f}, vec3{0.2825f, 0.015f, 0.300f}, 0.010f);

    m.st = S(0xB8BDC2, M_METAL, 0.45f, 0.0f, 0.9f);
    for (int ix = 0; ix < 2; ++ix) {
        for (int iz = 0; iz < 2; ++iz) {
            float sx = ix ? 0.235f : -0.245f;
            float sz = iz ? 0.255f : -0.255f;
            m.cyl(vec3{sx, 0.878f, sz}, vec3{sx, 0.883f, sz}, 0.006f, 0.006f, 6, true);
        }
    }

    m.st = S(0x8C939A, M_METAL, 0.5f, 0.0f, 0.6f);
    m.roundBox(vec3{0.257f, 0.782f, 0.0f}, vec3{0.024f, 0.065f, 0.283f}, 0.010f);

    m.st = S(0x2A2D31, M_PLAIN, 0.62f);
    m.box(vec3{0.282f, 0.782f, 0.168f}, vec3{0.003f, 0.043f, 0.090f});
    m.st = S(0xF0EFEA, M_PLAIN, 0.5f);
    m.roundBox(vec3{0.282f, 0.782f, 0.168f}, vec3{0.012f, 0.038f, 0.082f}, 0.006f);
    m.st = S(0xDDE1E6, M_METAL, 0.25f, 0.0f, 1.0f);
    m.cyl(vec3{0.292f, 0.802f, 0.125f}, vec3{0.292f, 0.802f, 0.211f}, 0.007f, 0.007f, 8, true);

    m.st = S(0xDDE1E6, M_METAL, 0.22f, 0.0f, 1.0f);
    m.cyl(vec3{0.276f, 0.780f, -0.178f}, vec3{0.288f, 0.780f, -0.178f}, 0.046f, 0.046f, 18, true);
    m.st = S(0x272A2E, M_PLAIN, 0.55f);
    m.cyl(vec3{0.287f, 0.780f, -0.178f}, vec3{0.298f, 0.780f, -0.178f}, 0.036f, 0.031f, 16, true);
    m.st = S(0xF4F4F0, M_PLAIN, 0.5f);
    m.box(vec3{0.2985f, 0.798f, -0.178f}, vec3{0.0015f, 0.010f, 0.003f});

    m.st = S(0x26292D, M_PLAIN, 0.6f);
    for (int i = 0; i < 5; ++i) {
        float a = -0.9f + 0.45f * float(i);
        float ty = 0.780f + 0.052f * cosf(a);
        float tz = -0.178f + 0.052f * sinf(a);
        m.box(vec3{0.2818f, ty, tz}, vec3{0.0018f, 0.004f, 0.0015f});
    }

    m.st = S(0x0A1016, M_PLAIN, 0.1f, 0.0f, 0.0f);
    m.box(vec3{0.2825f, 0.800f, -0.025f}, vec3{0.0025f, 0.026f, 0.058f});
    m.st = S(0x76FFC2, M_PLAIN, 0.5f, 1.5f, 0.0f);
    auto hseg = [&](float zc, float yy) {
        m.box(vec3{0.2855f, yy, zc}, vec3{0.0012f, 0.0015f, 0.006f});
    };
    auto vseg = [&](float zc, float yy, float dz) {
        m.box(vec3{0.2855f, yy, zc + dz}, vec3{0.0012f, 0.0055f, 0.0015f});
    };
    float zc4 = -0.040f;
    vseg(zc4, 0.8055f, -0.006f);
    vseg(zc4, 0.8055f, 0.006f);
    hseg(zc4, 0.800f);
    vseg(zc4, 0.7945f, 0.006f);
    float zc2 = -0.010f;
    hseg(zc2, 0.811f);
    vseg(zc2, 0.8055f, 0.006f);
    hseg(zc2, 0.800f);
    vseg(zc2, 0.7945f, -0.006f);
    hseg(zc2, 0.789f);

    m.st = S(0x30343A, M_PLAIN, 0.55f);
    m.cyl(vec3{0.279f, 0.745f, -0.060f}, vec3{0.288f, 0.745f, -0.060f}, 0.010f, 0.010f, 10, true);
    m.cyl(vec3{0.279f, 0.745f, -0.025f}, vec3{0.288f, 0.745f, -0.025f}, 0.010f, 0.010f, 10, true);
    m.st = S(0xE06A20, M_PLAIN, 0.55f);
    m.cyl(vec3{0.279f, 0.745f, 0.010f}, vec3{0.288f, 0.745f, 0.010f}, 0.010f, 0.010f, 10, true);

    m.st = S(0xDDE1E6, M_METAL, 0.25f, 0.0f, 1.0f);
    m.box(vec3{0.2515f, 0.655f, 0.0f}, vec3{0.003f, 0.010f, 0.050f});

    m.st = S(0x7B828A, M_METAL, 0.5f, 0.0f, 0.6f);
    m.cyl(vec3{0.240f, 0.380f, 0.0f}, vec3{0.280f, 0.380f, 0.0f}, 0.202f, 0.202f, 26, true);

    std::vector<vec3> ring;
    for (int i = 0; i < 18; ++i) {
        float a = TAU * float(i) / 18.0f;
        ring.push_back(vec3{0.283f, 0.380f + 0.186f * cosf(a), 0.186f * sinf(a)});
    }
    ring.push_back(ring[0]);
    m.st = S(0xDDE1E6, M_METAL, 0.2f, 0.0f, 1.0f);
    m.tube(ring, 0.016f, 8);

    m.st = S(0x0B141C, M_PLAIN, 0.08f, 0.0f, 0.0f);
    m.ball(vec3{0.276f, 0.380f, 0.0f}, vec3{0.022f, 0.175f, 0.175f}, 18, 8);

    m.st = S(0xDDE1E6, M_METAL, 0.22f, 0.0f, 1.0f);
    m.cyl(vec3{0.291f, 0.355f, -0.196f}, vec3{0.291f, 0.415f, -0.196f}, 0.008f, 0.008f, 8, true);

    m.st = S(0x585E65, M_METAL, 0.5f, 0.0f, 0.6f);
    m.box(vec3{0.261f, 0.380f, 0.196f}, vec3{0.014f, 0.055f, 0.008f});
    m.cyl(vec3{0.273f, 0.327f, 0.196f}, vec3{0.273f, 0.433f, 0.196f}, 0.010f, 0.010f, 8, true);

    m.st = S(0xC6CACE, M_PLAIN, 0.55f);
    m.box(vec3{0.252f, 0.105f, -0.175f}, vec3{0.006f, 0.045f, 0.065f});
    m.st = S(0x24262A, M_PLAIN, 0.6f);
    m.box(vec3{0.2585f, 0.125f, -0.175f}, vec3{0.0015f, 0.005f, 0.022f});
    m.st = S(0xA9AEB3, M_METAL, 0.45f, 0.0f, 0.8f);
    m.cyl(vec3{0.257f, 0.085f, -0.228f}, vec3{0.261f, 0.085f, -0.228f}, 0.0045f, 0.0045f, 6, true);
    m.cyl(vec3{0.257f, 0.085f, -0.122f}, vec3{0.261f, 0.085f, -0.122f}, 0.0045f, 0.0045f, 6, true);

    float ba = r.r(-0.18f, 0.18f);
    m.X = X0 * mTrans(vec3{0.100f, 0.880f, -0.160f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, ba));
    m.st = S(0xE2621B, M_PLAIN, 0.5f);
    m.roundBox(vec3{0.0f, 0.078f, 0.0f}, vec3{0.048f, 0.078f, 0.034f}, 0.014f);
    m.cyl(vec3{0.0f, 0.150f, 0.0f}, vec3{0.0f, 0.186f, 0.0f}, 0.033f, 0.018f, 14, true);
    std::vector<vec3> bh;
    bh.push_back(vec3{0.0f, 0.142f, -0.028f});
    bh.push_back(vec3{0.0f, 0.156f, -0.049f});
    bh.push_back(vec3{0.0f, 0.146f, -0.060f});
    bh.push_back(vec3{0.0f, 0.100f, -0.060f});
    bh.push_back(vec3{0.0f, 0.078f, -0.046f});
    bh.push_back(vec3{0.0f, 0.070f, -0.028f});
    m.tube(bh, 0.009f, 6);
    m.st = S(0x1F3A67, M_PLAIN, 0.55f);
    m.cyl(vec3{0.0f, 0.180f, 0.0f}, vec3{0.0f, 0.195f, 0.0f}, 0.021f, 0.021f, 12, true);
    m.cyl(vec3{0.0f, 0.194f, 0.0f}, vec3{0.0f, 0.220f, 0.0f}, 0.024f, 0.023f, 12, true);
    m.st = S(0xF1EADF, M_PLAIN, 0.6f);
    m.box(vec3{0.0495f, 0.085f, 0.0f}, vec3{0.0025f, 0.045f, 0.026f});
    m.st = S(0x1F3A67, M_PLAIN, 0.55f);
    m.box(vec3{0.0525f, 0.110f, 0.0f}, vec3{0.0012f, 0.008f, 0.022f});
    m.X = X0;

    int cols[3] = {0xE7DFD0, 0xB9CDD2, 0xD3B29E};
    float cys[3] = {0.895f, 0.924f, 0.9525f};
    float hys[3] = {0.015f, 0.015f, 0.014f};
    float hxs[3] = {0.086f, 0.083f, 0.075f};
    float hzs[3] = {0.125f, 0.122f, 0.112f};
    float cxs[3] = {-0.105f, -0.095f, -0.100f};
    float czs[3] = {0.095f, 0.105f, 0.100f};
    for (int i = 0; i < 3; ++i) {
        float cx = cxs[i] + r.r(-0.004f, 0.004f);
        float cz = czs[i] + r.r(-0.005f, 0.005f);
        float ang = r.r(-0.09f, 0.09f);
        m.X = X0 * mTrans(vec3{cx, cys[i], cz}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, ang));
        m.st = S(cols[i], M_CLOTH, 0.85f);
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{hxs[i], hys[i], hzs[i]}, 0.010f);
        if (i == 2) {
            m.st = S(0xF2EDE2, M_CLOTH, 0.85f);
            m.box(vec3{0.045f, 0.013f, 0.0f}, vec3{0.014f, 0.0015f, 0.095f});
        }
    }
    m.X = X0;
}
static void dsPiano(MB &m) {
  if (NightMesh::append<grid_placed_dsPiano>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(123);

    m.st = S(0x3F2416, M_WOOD, 0.5f);
    m.box(vec3{-0.105f, 0.6275f, -0.66f}, vec3{0.195f, 0.5425f, 0.015f});
    m.box(vec3{-0.105f, 0.6275f, 0.66f}, vec3{0.195f, 0.5425f, 0.015f});
    m.box(vec3{-0.105f, 0.10f, 0.f}, vec3{0.19f, 0.015f, 0.645f});
    m.box(vec3{0.075f, 0.975f, 0.f}, vec3{0.015f, 0.195f, 0.645f});

    m.st = S(0x35200F, M_WOOD, 0.55f);
    m.box(vec3{-0.283f, 0.63f, 0.f}, vec3{0.013f, 0.545f, 0.645f});
    for (int s = -1; s <= 1; s += 2)
        m.box(vec3{-0.29f, 0.63f, 0.40f * s}, vec3{0.010f, 0.53f, 0.025f});

    m.st = S(0x482B1A, M_WOOD, 0.5f);
    for (int s = -1; s <= 1; s += 2)
        m.box(vec3{-0.11f, 0.64f, 0.678f * s}, vec3{0.13f, 0.45f, 0.003f});

    m.st = S(0x2C180F, M_WOOD, 0.55f);
    for (int s = -1; s <= 1; s += 2) {
        m.box(vec3{-0.11f, 1.105f, 0.679f * s}, vec3{0.15f, 0.015f, 0.006f});
        m.box(vec3{-0.11f, 0.175f, 0.679f * s}, vec3{0.15f, 0.015f, 0.006f});
        m.box(vec3{-0.245f, 0.64f, 0.679f * s}, vec3{0.015f, 0.48f, 0.006f});
        m.box(vec3{0.025f, 0.64f, 0.679f * s}, vec3{0.015f, 0.48f, 0.006f});
    }

    const float zb[5] = {-0.516f, -0.258f, 0.f, 0.258f, 0.516f};
    const int cb[5] = {0x4A2A18, 0x462616, 0x4E2D1B, 0x482817, 0x50301D};
    for (int i = 0; i < 5; ++i) {
        m.st = S(cb[i], M_WOOD, 0.50f + 0.03f * (i % 2));
        m.box(vec3{0.075f, 0.405f, zb[i]}, vec3{0.015f, 0.295f, 0.129f});
    }

    m.st = S(0x2E1A10, M_WOOD, 0.55f);
    m.box(vec3{0.098f, 0.395f, -0.595f}, vec3{0.008f, 0.26f, 0.02f});
    m.box(vec3{0.098f, 0.395f, 0.595f}, vec3{0.008f, 0.26f, 0.02f});
    m.box(vec3{0.098f, 0.645f, 0.f}, vec3{0.008f, 0.015f, 0.575f});
    m.box(vec3{0.098f, 0.15f, 0.f}, vec3{0.008f, 0.015f, 0.575f});
    m.box(vec3{0.0925f, 0.1075f, 0.f}, vec3{0.0125f, 0.0225f, 0.648f});

    m.st = S(0xB18B4E, M_METAL, 0.45f, 0.f, 0.9f);
    m.cyl(vec3{0.087f, 0.56f, 0.f}, vec3{0.098f, 0.56f, 0.f}, 0.016f, 0.016f, 10, true);
    m.st = S(0x0B0B0B, M_PLAIN, 0.6f);
    m.box(vec3{0.0985f, 0.5615f, 0.f}, vec3{0.0008f, 0.0065f, 0.0022f});
    m.box(vec3{0.0985f, 0.5535f, 0.f}, vec3{0.0008f, 0.0032f, 0.0042f});

    m.st = S(0x3B2114, M_WOOD, 0.5f);
    m.box(vec3{0.101f, 0.975f, -0.605f}, vec3{0.011f, 0.175f, 0.022f});
    m.box(vec3{0.101f, 0.975f, 0.605f}, vec3{0.011f, 0.175f, 0.022f});
    m.box(vec3{0.097f, 1.15f, 0.f}, vec3{0.007f, 0.02f, 0.58f});
    m.st = S(0x2E1A10, M_WOOD, 0.55f);
    for (int s = -1; s <= 1; s += 2) {
        m.box(vec3{0.104f, 0.8125f, 0.605f * s}, vec3{0.017f, 0.0125f, 0.030f});
        m.box(vec3{0.104f, 1.1375f, 0.605f * s}, vec3{0.017f, 0.0125f, 0.030f});
    }

    m.st = S(0x3F2416, M_WOOD, 0.5f);
    m.box(vec3{-0.0425f, 1.183f, 0.f}, vec3{0.2575f, 0.020f, 0.70f});
    m.cyl(vec3{0.215f, 1.183f, -0.70f}, vec3{0.215f, 1.183f, 0.70f}, 0.020f, 0.020f, 10, true);
    m.st = S(0x482B1A, M_WOOD, 0.5f);
    m.box(vec3{-0.04f, 1.209f, 0.f}, vec3{0.235f, 0.011f, 0.645f});
    m.st = S(0xB18B4E, M_METAL, 0.45f, 0.f, 0.9f);
    for (int s = -1; s <= 1; s += 2)
        m.box(vec3{-0.282f, 1.204f, 0.32f * s}, vec3{0.012f, 0.005f, 0.04f});

    m.st = S(0x2B170E, M_WOOD, 0.55f);
    m.box(vec3{0.166f, 0.698f, 0.f}, vec3{0.126f, 0.026f, 0.645f});
    m.box(vec3{0.290f, 0.698f, 0.f}, vec3{0.010f, 0.026f, 0.628f});
    m.st = S(0x3B2114, M_WOOD, 0.5f);
    m.box(vec3{0.17f, 0.7275f, -0.674f}, vec3{0.13f, 0.0555f, 0.051f});
    m.box(vec3{0.17f, 0.7275f, 0.674f}, vec3{0.13f, 0.0555f, 0.051f});
    m.cyl(vec3{0.278f, 0.783f, -0.725f}, vec3{0.278f, 0.783f, -0.623f}, 0.022f, 0.022f, 10, true);
    m.cyl(vec3{0.278f, 0.783f, 0.623f}, vec3{0.278f, 0.783f, 0.725f}, 0.022f, 0.022f, 10, true);
    m.box(vec3{0.076f, 0.7625f, 0.f}, vec3{0.021f, 0.0625f, 0.623f});

    m.st = S(0x7A1C22, M_CLOTH, 0.92f);
    m.box(vec3{0.098f, 0.766f, 0.f}, vec3{0.008f, 0.010f, 0.616f});

    m.st = S(0xB18B4E, M_METAL, 0.45f, 0.f, 0.9f);
    m.box(vec3{0.1005f, 0.789f, 0.f}, vec3{0.0035f, 0.011f, 0.13f});
    for (int s = -1; s <= 1; s += 2)
        m.cyl(vec3{0.104f, 0.789f, 0.115f * s}, vec3{0.1065f, 0.789f, 0.115f * s}, 0.0035f, 0.0035f, 6, true);

    for (int i = 0; i < 52; ++i) {
        float z = (i - 25.5f) * 0.0236f;
        float dh = r.r(-0.0004f, 0.0006f);
        int tone = r.i(4);
        float rr = r.r(0.50f, 0.56f);
        float hy = (0.043f + dh) * 0.5f;
        m.st = S(0xEFEAE0 + tone * 0x00040404, M_PLAIN, rr);
        m.box(vec3{0.1975f, 0.722f + hy, z}, vec3{0.1025f, hy, 0.0112f});
    }
    auto blackKey = [&](int idx) {
        float z = (idx + 0.5f - 25.5f) * 0.0236f;
        float dh = r.r(-0.0004f, 0.0005f);
        float hy = (0.070f + dh) * 0.5f;
        m.st = S(0x141414 + r.i(2) * 0x020202, M_CARPAINT, 0.48f);
        m.box(vec3{0.190f, 0.722f + hy, z}, vec3{0.085f, hy, 0.0066f});
    };
    blackKey(0);
    for (int o = 0; o < 7; ++o) {
        int b = 2 + 7 * o;
        blackKey(b);
        blackKey(b + 1);
        blackKey(b + 3);
        blackKey(b + 4);
        blackKey(b + 5);
    }

    m.st = S(0x362015, M_WOOD, 0.5f);
    m.box(vec3{0.105f, 0.3815f, -0.105f}, vec3{0.016f, 0.3035f, 0.014f});
    m.box(vec3{0.105f, 0.3815f, 0.105f}, vec3{0.016f, 0.3035f, 0.014f});
    m.box(vec3{0.105f, 0.655f, 0.f}, vec3{0.022f, 0.02f, 0.15f});
    m.box(vec3{0.105f, 0.061f, 0.f}, vec3{0.028f, 0.026f, 0.15f});

    m.st = S(0xB18B4E, M_METAL, 0.45f, 0.f, 0.9f);
    for (int p = -1; p <= 1; ++p) {
        float pz = 0.085f * p;
        m.box(vec3{0.20f, 0.066f, pz}, vec3{0.09f, 0.008f, 0.021f});
        m.cyl(vec3{0.288f, 0.066f, pz - 0.021f}, vec3{0.288f, 0.066f, pz + 0.021f}, 0.0105f, 0.0105f, 8, true);
        m.cyl(vec3{0.128f, 0.066f, pz - 0.024f}, vec3{0.128f, 0.066f, pz + 0.024f}, 0.011f, 0.011f, 8, true);
        m.cyl(vec3{0.0955f, 0.084f, pz}, vec3{0.0955f, 0.655f, pz}, 0.006f, 0.006f, 6, true);
    }

    for (int ix = 0; ix < 2; ++ix) {
        for (int sz = -1; sz <= 1; sz += 2) {
            float x = (ix == 0) ? 0.02f : -0.23f;
            float z = 0.55f * sz;
            m.st = S(0x4B5055, M_METAL, 0.5f, 0.f, 0.8f);
            m.box(vec3{x, 0.08f, z}, vec3{0.034f, 0.016f, 0.024f});
            m.box(vec3{x, 0.052f, z - 0.0205f}, vec3{0.018f, 0.024f, 0.0035f});
            m.box(vec3{x, 0.052f, z + 0.0205f}, vec3{0.018f, 0.024f, 0.0035f});
            m.st = S(0x171717, M_RUBBER, 0.9f);
            m.cyl(vec3{x, 0.036f, z - 0.014f}, vec3{x, 0.036f, z + 0.014f}, 0.036f, 0.036f, 12, true);
            m.st = S(0x777B7E, M_METAL, 0.45f, 0.f, 0.9f);
            m.cyl(vec3{x, 0.036f, z - 0.017f}, vec3{x, 0.036f, z + 0.017f}, 0.018f, 0.018f, 8, true);
        }
    }

    const vec3 pivot{0.16f, 0.83f, 0.f};
    const float tilt = 0.15f;
    m.X = X0 * mTrans(pivot) * mQuat(qaxis(vec3{0.f, 0.f, 1.f}, tilt));

    m.st = S(0x3B2114, M_WOOD, 0.5f);
    m.box(vec3{0.f, 0.155f, 0.f}, vec3{0.012f, 0.155f, 0.40f});
    m.box(vec3{0.030f, -0.004f, 0.f}, vec3{0.022f, 0.010f, 0.42f});
    m.st = S(0xB18B4E, M_METAL, 0.45f, 0.f, 0.9f);
    m.cyl(vec3{0.f, 0.055f, -0.44f}, vec3{0.f, 0.055f, -0.40f}, 0.016f, 0.016f, 8, true);
    m.cyl(vec3{0.f, 0.055f, 0.40f}, vec3{0.f, 0.055f, 0.44f}, 0.016f, 0.016f, 8, true);
    m.st = S(0x2C3A2A, M_CLOTH, 0.9f);
    m.box(vec3{0.0135f, 0.142f, 0.f}, vec3{0.0015f, 0.14f, 0.215f});
    m.st = S(0xF3EEE2, M_PLAIN, 0.85f);
    m.box(vec3{0.0165f, 0.141f, -0.108f}, vec3{0.0015f, 0.135f, 0.095f});
    m.st = S(0xF5F0E4, M_PLAIN, 0.85f);
    m.box(vec3{0.0165f, 0.141f, 0.108f}, vec3{0.0015f, 0.135f, 0.095f});
    m.st = S(0x9A1C26, M_CLOTH, 0.9f);
    m.box(vec3{0.0155f, 0.13f, 0.f}, vec3{0.0007f, 0.115f, 0.006f});
    m.st = S(0xC79A2B, M_PLAIN, 0.55f);
    m.cyl(vec3{0.032f, 0.0105f, -0.24f}, vec3{0.032f, 0.0105f, -0.05f}, 0.0045f, 0.0045f, 6, true);
    m.st = S(0x242424, M_PLAIN, 0.6f);
    m.cyl(vec3{0.032f, 0.0105f, -0.05f}, vec3{0.032f, 0.0105f, -0.035f}, 0.0045f, 0.0008f, 6, true);
    m.st = S(0x4A4A4A, M_PLAIN, 0.85f);
    for (int pg = -1; pg <= 1; pg += 2) {
        float pz = 0.108f * pg;
        for (int k = 0; k < 5; ++k)
            m.box(vec3{0.0184f, 0.170f + 0.011f * k, pz}, vec3{0.0006f, 0.0006f, 0.085f});
    }
    const float ny[6] = {0.181f, 0.203f, 0.192f, 0.192f, 0.181f, 0.214f};
    const float nz[6] = {-0.163f, -0.103f, -0.053f, 0.053f, 0.108f, 0.163f};
    m.st = S(0x1F1F1F, M_PLAIN, 0.85f);
    for (int i = 0; i < 6; ++i) {
        m.box(vec3{0.0192f, ny[i], nz[i]}, vec3{0.0008f, 0.0028f, 0.0044f});
        m.box(vec3{0.0192f, ny[i] + 0.013f, nz[i] + 0.0045f}, vec3{0.0008f, 0.013f, 0.0007f});
    }

    m.X = X0;

    m.st = S(0x2E1A10, M_WOOD, 0.55f);
    for (int s = -1; s <= 1; s += 2)
        m.box(vec3{0.125f, 0.83f, 0.30f * s}, vec3{0.04f, 0.018f, 0.022f});

    m.st = S(0x3B2013, M_WOOD, 0.5f);
    m.box(vec3{0.90f, 0.43f, 0.f}, vec3{0.182f, 0.02f, 0.365f});
    m.st = S(0x321A10, M_WOOD, 0.55f);
    m.box(vec3{0.733f, 0.375f, 0.f}, vec3{0.016f, 0.035f, 0.345f});
    m.box(vec3{1.067f, 0.375f, 0.f}, vec3{0.016f, 0.035f, 0.345f});
    m.box(vec3{0.90f, 0.375f, -0.332f}, vec3{0.165f, 0.035f, 0.013f});
    m.box(vec3{0.90f, 0.375f, 0.332f}, vec3{0.165f, 0.035f, 0.013f});

    const float lx[2] = {0.742f, 1.058f};
    m.st = S(0x3B2013, M_WOOD, 0.5f);
    for (int ix = 0; ix < 2; ++ix)
        for (int sz = -1; sz <= 1; sz += 2)
            m.cyl(vec3{lx[ix], 0.022f, 0.332f * sz}, vec3{lx[ix], 0.355f, 0.332f * sz}, 0.018f, 0.027f, 10, true);
    m.st = S(0x2A160E, M_WOOD, 0.55f);
    for (int ix = 0; ix < 2; ++ix)
        for (int sz = -1; sz <= 1; sz += 2)
            m.cyl(vec3{lx[ix], 0.085f, 0.332f * sz}, vec3{lx[ix], 0.105f, 0.332f * sz}, 0.031f, 0.031f, 10, true);
    m.st = S(0xB18B4E, M_METAL, 0.45f, 0.f, 0.9f);
    for (int ix = 0; ix < 2; ++ix)
        for (int sz = -1; sz <= 1; sz += 2)
            m.cyl(vec3{lx[ix], 0.f, 0.332f * sz}, vec3{lx[ix], 0.028f, 0.332f * sz}, 0.021f, 0.026f, 10, true);

    m.st = S(0x2F1A11, M_WOOD, 0.55f);
    m.box(vec3{0.90f, 0.13f, -0.332f}, vec3{0.158f, 0.012f, 0.013f});
    m.box(vec3{0.90f, 0.13f, 0.332f}, vec3{0.158f, 0.012f, 0.013f});
    m.box(vec3{0.90f, 0.13f, 0.f}, vec3{0.013f, 0.012f, 0.332f});

    m.st = S(0xB18B4E, M_METAL, 0.45f, 0.f, 0.9f);
    m.cyl(vec3{1.082f, 0.375f, 0.f}, vec3{1.091f, 0.375f, 0.f}, 0.012f, 0.012f, 8, true);
    m.cyl(vec3{0.718f, 0.375f, 0.f}, vec3{0.709f, 0.375f, 0.f}, 0.012f, 0.012f, 8, true);

    m.st = S(0x5A1E22, M_CLOTH, 0.92f);
    m.ball(vec3{0.90f, 0.465f, 0.f}, vec3{0.194f, 0.055f, 0.385f}, 16, 8);
    m.st = S(0x351014, M_CLOTH, 0.9f);
    std::vector<vec3> pts;
    for (int i = 0; i <= 24; ++i) {
        float a = TAU * (float)i / 24.f;
        pts.push_back(vec3{0.90f + 0.193f * (float)std::cos(a), 0.465f, 0.384f * (float)std::sin(a)});
    }
    m.tube(pts, 0.006f, 6);

    m.st = S(0x40131A, M_CLOTH, 0.9f);
    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            float bx = 0.90f + 0.085f * sx;
            float bz = 0.160f * sz;
            float h = 0.055f * (float)std::sqrt(1.f - (0.085f / 0.194f) * (0.085f / 0.194f) - (0.160f / 0.385f) * (0.160f / 0.385f));
            m.cyl(vec3{bx, 0.465f + h - 0.004f, bz}, vec3{bx, 0.465f + h + 0.006f, bz}, 0.011f, 0.009f, 8, true);
        }
    }

    m.X = X0;
}
static void dsRoofTank(MB &m) {
  if (NightMesh::append<grid_placed_dsRoofTank>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(9173);
    auto V = [](float x, float y, float z) -> vec3 {
        vec3 v; v.x = x; v.y = y; v.z = z; return v;
    };

    const int NST = 24, NH = 24, NR = 24, NLEG = 6;
    const float R_TANK = 1.0f;
    const float Y_FOOT = 0.20f;
    const float Y_TANK = 1.60f;
    const float Y_TOP = 3.60f;
    const float R_LEG = 0.84f;

    auto woodTone = [&](int k) -> unsigned {
        static const unsigned pal[5] = {0x7C5638u, 0x86603Fu, 0x704B31u, 0x8C6645u, 0x785235u};
        return pal[(k + rng.i(5)) % 5];
    };
    auto roofTone = [&](int k) -> unsigned {
        static const unsigned pal[4] = {0x543A2Au, 0x5D4130u, 0x4B3325u, 0x614534u};
        return pal[(k + rng.i(4)) % 4];
    };

    const Finish stSteel = S(0x353C3E, M_METAL, 0.56f, 0.0f, 0.65f);
    const Finish stSteelLt = S(0x555D5F, M_METAL, 0.52f, 0.0f, 0.72f);
    const Finish stIron = S(0x2B2826, M_METAL, 0.64f, 0.0f, 0.55f);
    const Finish stRust = S(0x5E3B2A, M_METAL, 0.82f, 0.0f, 0.22f);
    const Finish stStone = S(0x88837A, M_STONE, 0.90f, 0.0f, 0.0f);
    const Finish stDeck = S(0x584431, M_WOOD, 0.82f, 0.0f, 0.0f);
    const Finish stRoofMetal = S(0x313638, M_METAL, 0.58f, 0.0f, 0.55f);
    const Finish stCopper = S(0x597667, M_METAL, 0.66f, 0.0f, 0.32f);
    const Finish stRubber = S(0x1E1E1D, M_RUBBER, 0.90f, 0.0f, 0.0f);
    const Finish stRed = S(0x8D3327, M_METAL, 0.60f, 0.0f, 0.25f);
    const Finish stPipe = S(0x60686A, M_METAL, 0.50f, 0.0f, 0.72f);
    const Finish stLadder = S(0x70766F, M_METAL, 0.50f, 0.0f, 0.75f);
    const Finish stGauge = S(0xE3DCCB, M_PLAIN, 0.52f, 0.0f, 0.0f);

    for (int i = 0; i < NLEG; ++i) {
        const float a = (float)(30 + i * 60) * PI / 180.0f;
        const float ca = cosf(a), sa = sinf(a);
        const float px = ca * R_LEG, pz = sa * R_LEG;
        const float yaw = -a;

        m.X = X0 * mTrans(V(px, 0.05f, pz)) * mQuat(qaxis(V(0.0f, 1.0f, 0.0f), yaw));
        m.st = stStone;
        m.box(V(0, 0, 0), V(0.18f, 0.05f, 0.18f));
        m.X = X0 * mTrans(V(px, 0.15f, pz)) * mQuat(qaxis(V(0.0f, 1.0f, 0.0f), yaw));
        m.box(V(0, 0, 0), V(0.13f, 0.05f, 0.13f));

        m.st = stSteel;
        m.X = X0 * mTrans(V(px, 0.2125f, pz)) * mQuat(qaxis(V(0.0f, 1.0f, 0.0f), yaw));
        m.box(V(0, 0, 0), V(0.115f, 0.0125f, 0.115f));

        m.st = stSteelLt;
        for (int s = -1; s <= 1; s += 2) {
            m.X = X0 * mTrans(V(px, 0.24f, pz)) * mQuat(qaxis(V(0.0f, 1.0f, 0.0f), yaw));
            m.box(V(0, 0, s * 0.085f), V(0.017f, 0.025f, 0.017f));
        }

        m.st = stSteel;
        const float hh = (1.56f - 0.225f) * 0.5f;
        const float cy = (1.56f + 0.225f) * 0.5f;
        m.X = X0 * mTrans(V(px, cy, pz)) * mQuat(qaxis(V(0.0f, 1.0f, 0.0f), yaw));
        m.box(V(0.038f, 0, 0), V(0.012f, hh, 0.050f));
        m.box(V(-0.038f, 0, 0), V(0.012f, hh, 0.050f));
        m.box(V(0, 0, 0), V(0.026f, hh, 0.008f));
    }

    auto ringBeam = [&](float y, float hh, float ww) {
        m.st = stSteel;
        const float ap = R_LEG * 0.8660254f;
        for (int i = 0; i < NLEG; ++i) {
            const float a = (float)(60 + i * 60) * PI / 180.0f;
            m.X = X0 * mTrans(V(cosf(a) * ap, y, sinf(a) * ap))
                    * mQuat(qaxis(V(0.0f, 1.0f, 0.0f), -a + PI * 0.5f));
            m.box(V(0, 0, 0), V(R_LEG * 0.5f + 0.04f, hh, ww));
        }
    };
    ringBeam(0.30f, 0.045f, 0.038f);
    ringBeam(0.90f, 0.045f, 0.038f);
    ringBeam(1.50f, 0.060f, 0.050f);

    auto legAt = [&](int i, float y) -> vec3 {
        const float a = (float)(30 + i * 60) * PI / 180.0f;
        return V(cosf(a) * R_LEG, y, sinf(a) * R_LEG);
    };
    auto brace = [&](vec3 a, vec3 b, float rad, int seg, bool caps) {
        m.X = X0;
        m.cyl(a, b, rad, rad, seg, caps);
    };

    for (int i = 0; i < NLEG; ++i) {
        if (i == 5) continue;
        const int j = (i + 1) % NLEG;
        const float yl[2] = {0.36f, 0.97f};
        const float yh[2] = {0.82f, 1.42f};
        for (int p = 0; p < 2; ++p) {
            const vec3 a0 = legAt(i, yl[p]), b0 = legAt(j, yh[p]);
            const vec3 a1 = legAt(i, yh[p]), b1 = legAt(j, yl[p]);
            m.st = (p == 0 ? stSteelLt : stRust);
            brace(a0, b0, 0.021f, 8, false);
            brace(a1, b1, 0.021f, 8, false);
            m.st = stIron;
            const vec3 mid = (a0 + b1) * 0.5f;
            const vec3 d = norm(b0 - a0) * 0.085f;
            brace(mid - d, mid + d, 0.036f, 6, false);
        }
    }

    m.st = stDeck;
    m.X = X0;
    m.cyl(V(0, 1.54f, 0), V(0, 1.60f, 0), 1.10f, 1.10f, 24, true);

    m.st = stSteel;
    for (int i = 0; i < NLEG; ++i) {
        const float a = (float)(30 + i * 60) * PI / 180.0f;
        m.X = X0 * mTrans(V(cosf(a) * 0.90f, 1.50f, sinf(a) * 0.90f))
                * mQuat(qaxis(V(0.0f, 1.0f, 0.0f), -a));
        m.box(V(0, 0, 0), V(0.18f, 0.045f, 0.034f));
    }

    const float RC = 0.972f;
    const float halfW = RC * tanf(PI / (float)NST) * 0.985f;
    for (int i = 0; i < NST; ++i) {
        const float a = (float)i * TAU / (float)NST;
        m.st = S(woodTone(i * 2 + (i % 5 == 0 ? 1 : 0)), M_WOOD, 0.80f + 0.04f * (i % 3), 0.0f, 0.0f);
        m.X = X0 * mTrans(V(cosf(a) * RC, Y_TANK + 1.0f, sinf(a) * RC))
                * mQuat(qaxis(V(0.0f, 1.0f, 0.0f), -a));
        m.box(V(0, 0, 0), V(0.028f, 1.0f, halfW));
    }

    const float hy[5] = {1.65f, 2.12f, 2.58f, 3.04f, 3.53f};
    const float hhB[5] = {0.050f, 0.034f, 0.034f, 0.034f, 0.050f};
    for (int k = 0; k < 5; ++k) {
        m.st = (k == 1 || k == 3) ? stRust : stIron;
        m.X = X0;
        const float r = (k == 0 || k == 4) ? 1.038f : 1.032f;
        m.cyl(V(0, hy[k] - hhB[k], 0), V(0, hy[k] + hhB[k], 0), r, r, NH, true);
    }

    const float caCl = cosf(0.68f), saCl = sinf(0.68f);
    for (int k = 0; k < 5; ++k) {
        m.st = (k == 1 || k == 3) ? stRust : stIron;
        m.X = X0 * mTrans(V(caCl * 1.052f, hy[k], saCl * 1.052f))
                * mQuat(qaxis(V(0.0f, 1.0f, 0.0f), -0.68f));
        m.box(V(0, 0, 0), V(0.026f, hhB[k] + 0.020f, 0.036f));
        m.st = stSteelLt;
        for (int s = -1; s <= 1; s += 2) {
            m.X = X0 * mTrans(V(caCl * 1.078f, hy[k] + s * hhB[k] * 0.55f, saCl * 1.078f))
                    * mQuat(qaxis(V(0.0f, 1.0f, 0.0f), -0.68f));
            m.box(V(0, 0, 0), V(0.014f, 0.014f, 0.020f));
        }
    }

    const float yTopIn = 4.26f, yTopOut = 3.548f;
    const float rIn = 0.08f, rOut = 1.15f;
    const float slope = (yTopOut - yTopIn) / (rOut - rIn);
    auto roofTopY = [&](float r) { return yTopIn + slope * (r - rIn); };
    auto roofBotY = [&](float r) { return roofTopY(r) - 0.048f; };

    auto roofP = [&](float r, float a, bool top) -> vec3 {
        return V(cosf(a) * r, (top ? roofTopY(r) : roofBotY(r)), sinf(a) * r);
    };
    for (int i = 0; i < NR; ++i) {
        const float a0 = (float)i * TAU / (float)NR;
        const float a1 = (float)(i + 1) * TAU / (float)NR;
        m.st = S(roofTone(i * 3 + (i % 7 == 0 ? 2 : 0)), M_WOOD, 0.84f, 0.0f, 0.0f);
        m.X = X0;
        m.quad(roofP(rOut, a0, true), roofP(rIn, a0, true), roofP(rIn, a1, true), roofP(rOut, a1, true));
        m.st = stDeck;
        m.quad(roofP(rOut, a1, false), roofP(rIn, a1, false), roofP(rIn, a0, false), roofP(rOut, a0, false));
        m.st = stRoofMetal;
        m.quad(V(cosf(a0) * rOut, roofBotY(rOut), sinf(a0) * rOut),
               V(cosf(a0) * rOut, roofTopY(rOut), sinf(a0) * rOut),
               V(cosf(a1) * rOut, roofTopY(rOut), sinf(a1) * rOut),
               V(cosf(a1) * rOut, roofBotY(rOut), sinf(a1) * rOut));
    }

    for (int i = 0; i < 12; ++i) {
        const float a = (float)(i * 2) * TAU / (float)NR;
        const vec3 p0 = V(cosf(a) * 0.115f, roofTopY(0.115f) + 0.010f, sinf(a) * 0.115f);
        const vec3 p1 = V(cosf(a) * 1.145f, roofTopY(1.145f) + 0.010f, sinf(a) * 1.145f);
        m.st = stIron;
        brace(p0, p1, 0.014f, 6, false);
    }

    m.st = stIron;
    m.X = X0;
    m.cyl(V(0, 4.20f, 0), V(0, 4.29f, 0), 0.140f, 0.130f, 12, true);
    m.cyl(V(0, 4.29f, 0), V(0, 4.45f, 0), 0.086f, 0.078f, 12, true);
    m.st = stCopper;
    m.cyl(V(0, 4.45f, 0), V(0, 4.56f, 0), 0.140f, 0.018f, 12, true);
    m.ball(V(0, 4.61f, 0), V(0.058f, 0.060f, 0.058f), 10, 6);
    m.cyl(V(0, 4.63f, 0), V(0, 4.82f, 0), 0.010f, 0.003f, 6, true);

    const float LX = 1.17f, LHZ = 0.21f;
    m.st = stLadder;
    m.X = X0;
    m.cyl(V(LX, 0.06f, -LHZ), V(LX, 3.78f, -LHZ), 0.024f, 0.024f, 8, true);
    m.cyl(V(LX, 0.06f, LHZ), V(LX, 3.78f, LHZ), 0.024f, 0.024f, 8, true);
    for (int k = 0; k < 13; ++k) {
        const float y = 0.22f + (float)k * 0.285f;
        m.cyl(V(LX, y, -LHZ), V(LX, y, LHZ), 0.018f, 0.018f, 8, false);
    }
    const float brY[3] = {2.12f, 3.04f, 3.53f};
    for (int k = 0; k < 3; ++k) {
        const float hx = sqrtf(1.038f * 1.038f - LHZ * LHZ) - 0.006f;
        m.cyl(V(hx, brY[k], -LHZ), V(LX, brY[k], -LHZ), 0.020f, 0.020f, 6, false);
        m.cyl(V(hx, brY[k], LHZ), V(LX, brY[k], LHZ), 0.020f, 0.020f, 6, false);
    }
    {
        const float dx = sqrtf(1.10f * 1.10f - LHZ * LHZ) - 0.01f;
        m.cyl(V(dx, 1.57f, -LHZ), V(LX, 1.57f, -LHZ), 0.022f, 0.022f, 6, false);
        m.cyl(V(dx, 1.57f, LHZ), V(LX, 1.57f, LHZ), 0.022f, 0.022f, 6, false);
    }
    m.st = stRubber;
    m.cyl(V(LX, 0.0f, -LHZ), V(LX, 0.085f, -LHZ), 0.032f, 0.032f, 8, true);
    m.cyl(V(LX, 0.0f, LHZ), V(LX, 0.085f, LHZ), 0.032f, 0.032f, 8, true);

    m.st = stPipe;
    m.X = X0;
    m.cyl(V(0, 0.055f, 0), V(0, 1.54f, 0), 0.075f, 0.075f, 12, false);

    m.st = stIron;
    m.cyl(V(0, 0.0f, 0), V(0, 0.06f, 0), 0.150f, 0.150f, 12, true);
    m.cyl(V(0, 1.49f, 0), V(0, 1.54f, 0), 0.135f, 0.135f, 12, true);
    m.st = stSteelLt;
    for (int i = 0; i < 4; ++i) {
        const float a = (float)(i * 90 + 45) * PI / 180.0f;
        m.X = X0 * mTrans(V(cosf(a) * 0.115f, 0.075f, sinf(a) * 0.115f))
                * mQuat(qaxis(V(0.0f, 1.0f, 0.0f), -a));
        m.box(V(0, 0, 0), V(0.018f, 0.022f, 0.018f));
    }

    m.st = stIron;
    m.cyl(V(0, 0.78f, 0), V(0, 0.94f, 0), 0.105f, 0.105f, 10, true);
    m.cyl(V(0, 0.75f, 0), V(0, 0.785f, 0), 0.130f, 0.130f, 10, true);
    m.cyl(V(0, 0.935f, 0), V(0, 0.970f, 0), 0.130f, 0.130f, 10, true);

    m.st = stSteelLt;
    m.cyl(V(0.085f, 0.86f, 0), V(0.235f, 0.86f, 0), 0.018f, 0.018f, 8, true);
    m.cyl(V(0.095f, 0.86f, 0), V(0.155f, 0.86f, 0), 0.044f, 0.044f, 8, true);
    m.st = stRed;
    m.cyl(V(0.205f, 0.86f, 0), V(0.255f, 0.86f, 0), 0.040f, 0.040f, 8, true);
    std::vector<vec3> wh;
    for (int i = 0; i < 10; ++i) {
        const float a = (float)i * TAU / 10.0f;
        wh.push_back(V(0.245f, 0.86f + sinf(a) * 0.145f, cosf(a) * 0.145f));
    }
    wh.push_back(wh[0]);
    m.X = X0;
    m.tube(wh, 0.017f, 6);
    for (int i = 0; i < 4; ++i) {
        const float a = (float)i * PI * 0.5f;
        const vec3 sp = V(cosf(a) * 0.135f, sinf(a) * 0.135f, 0.0f);
        m.cyl(V(0.235f, 0.86f, 0), V(0.235f, 0.86f + sp.y, sp.x), 0.011f, 0.011f, 6, false);
    }

    m.st = stIron;
    m.cyl(V(0.062f, 1.27f, 0), V(0.112f, 1.27f, 0), 0.062f, 0.062f, 8, true);
    m.st = stGauge;
    m.cyl(V(0.112f, 1.27f, 0), V(0.122f, 1.27f, 0), 0.050f, 0.050f, 8, true);
    m.st = stRed;
    m.X = X0 * mTrans(V(0.126f, 1.27f, 0.002f)) * mQuat(qaxis(V(1.0f, 0.0f, 0.0f), 0.6f));
    m.box(V(0, 0, 0), V(0.005f, 0.036f, 0.006f));

    m.X = X0;
}
static void dsFabricShelf(MB &m) {
  if (NightMesh::append<grid_placed_dsFabricShelf>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(5);

    auto shade = [](int hx, float f) {
        int cr = (hx >> 16) & 255;
        int cg = (hx >> 8) & 255;
        int cb = hx & 255;
        cr = (int)clampf((float)cr * f, 0.0f, 255.0f);
        cg = (int)clampf((float)cg * f, 0.0f, 255.0f);
        cb = (int)clampf((float)cb * f, 0.0f, 255.0f);
        return (cr << 16) | (cg << 8) | cb;
    };

    m.st = S(0x1A120D, M_WOOD, 0.90f);
    m.box(vec3{-0.2475f, 1.025f, 0.0f}, vec3{0.0025f, 1.025f, 1.200f});

    const int backCol[6] = {0x3B2B20, 0x33251B, 0x3F2F22, 0x2F2219, 0x392A1F, 0x35271D};
    const float pw = (2.4f - 5.0f * 0.003f) / 6.0f;
    for (int i = 0; i < 6; ++i) {
        float zc = -1.2f + pw * 0.5f + (float)i * (pw + 0.003f);
        m.st = S(backCol[i], M_WOOD, r.r(0.80f, 0.88f));
        m.box(vec3{-0.2345f, 1.025f, zc}, vec3{0.0105f, 1.025f, pw * 0.5f});
    }

    m.st = S(0x35261C, M_WOOD, 0.84f);
    for (int s = -1; s <= 1; s += 2) {
        m.box(vec3{-0.005f, 1.025f, (float)s * 1.1775f}, vec3{0.240f, 1.025f, 0.0195f});
    }

    m.st = S(0x3A2A1F, M_WOOD, 0.82f);
    m.box(vec3{-0.020f, 2.0675f, 0.0f}, vec3{0.230f, 0.0175f, 1.196f});
    m.st = S(0x36271C, M_WOOD, 0.80f);
    m.box(vec3{0.225f, 2.080f, 0.0f}, vec3{0.025f, 0.020f, 1.200f});
    m.st = S(0x2E2118, M_WOOD, 0.84f);
    m.box(vec3{0.226f, 2.0395f, 0.0f}, vec3{0.018f, 0.0235f, 1.198f});

    m.st = S(0x2A1E15, M_WOOD, 0.86f);
    for (int i = 0; i < 13; ++i) {
        m.box(vec3{0.227f, 2.0025f, -1.08f + (float)i * 0.18f}, vec3{0.011f, 0.0165f, 0.026f});
    }

    m.st = S(0x33251B, M_WOOD, 0.82f);
    for (int s = -1; s <= 1; s += 2) {
        m.box(vec3{0.228f, 1.008f, (float)s * 1.170f}, vec3{0.022f, 1.008f, 0.030f});
    }

    m.st = S(0x2D2017, M_WOOD, 0.86f);
    m.box(vec3{0.232f, 0.060f, 0.0f}, vec3{0.015f, 0.060f, 1.140f});

    const float H[5] = {0.155f, 0.545f, 0.935f, 1.325f, 1.715f};
    for (int k = 0; k < 5; ++k) {
        float y = H[k];
        m.st = S(0x36281D, M_WOOD, 0.84f);
        m.box(vec3{-0.106f, y - 0.018f, 0.0f}, vec3{0.118f, 0.018f, 1.158f});
        m.st = S(0x3F2E21, M_WOOD, 0.80f);
        m.box(vec3{0.129f, y - 0.018f, 0.0f}, vec3{0.117f, 0.018f, 1.158f});
        m.st = S(0x2C1F16, M_WOOD, 0.82f);
        m.X = X0 * mTrans(vec3{0.2335f, y - 0.018f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, 0.785398f));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0105f, 0.0105f, 1.158f});
        m.X = X0;
    }

    m.st = S(0x2B2B2E, M_METAL, 0.60f, 0.0f, 0.75f);
    for (int k = 1; k < 5; ++k) {
        float y = H[k];
        for (int j = -1; j <= 1; ++j) {
            float zb = (float)j * 0.86f;
            m.box(vec3{-0.212f, y - 0.099f, zb}, vec3{0.012f, 0.066f, 0.026f});
            m.box(vec3{0.0075f, y - 0.054f, zb}, vec3{0.2125f, 0.018f, 0.022f});
            m.X = X0 * mTrans(vec3{-0.015f, y - 0.110f, zb}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, 0.213f));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.192f, 0.012f, 0.018f});
            m.X = X0;
        }
    }

    m.st = S(0x8A7A55, M_METAL, 0.52f, 0.0f, 0.80f);
    for (int k = 1; k < 5; ++k) {
        float y = H[k];
        for (int j = -1; j <= 1; ++j) {
            float zb = (float)j * 0.86f;
            m.cyl(vec3{-0.208f, y - 0.108f, zb}, vec3{-0.187f, y - 0.108f, zb}, 0.011f, 0.011f, 6, true);
        }
    }

    const int pal[16] = {
        0x8E6B6B, 0x6F7B64, 0xA8925E, 0x5F6E7C,
        0x9A6A52, 0xB3A88F, 0x7B5F70, 0x747252,
        0x4E6B68, 0x74494D, 0x857767, 0x566273,
        0x8C7C63, 0x6B5B52, 0x7D8A83, 0xA07A6C
    };
    int last = -1;

    for (int k = 0; k < 5; ++k) {
        float Hk = H[k];
        for (int i = 0; i < 10; ++i) {
            float zc = -1.026f + (float)i * 0.228f + r.r(-0.003f, 0.003f);
            float rad = r.r(0.084f, 0.106f);
            float rF = rad * r.r(0.972f, 0.992f);
            float rc = r.r(0.033f, 0.040f);
            float x0 = -0.224f + r.r(0.0f, 0.010f);
            float x1 = x0 + r.r(0.398f, 0.428f);
            float yc = Hk + rad - 0.003f;
            float out = r.r(0.010f, 0.017f);

            int ci;
            do { ci = r.i(16); } while (ci == last);
            last = ci;
            int col = shade(pal[ci], r.r(0.94f, 1.03f));

            m.st = S(col, M_CLOTH, r.r(0.88f, 0.96f));
            m.cyl(vec3{x0, yc, zc}, vec3{x1, yc, zc}, rad, rF, 14, false);
            for (int s = 0; s < 14; ++s) {
                float a0 = TAU * (float)s / 14.0f;
                float a1 = TAU * (float)(s + 1) / 14.0f;
                vec3 p0{x1, yc + rc * std::cos(a0), zc + rc * std::sin(a0)};
                vec3 p1{x1, yc + rF * std::cos(a0), zc + rF * std::sin(a0)};
                vec3 p2{x1, yc + rF * std::cos(a1), zc + rF * std::sin(a1)};
                vec3 p3{x1, yc + rc * std::cos(a1), zc + rc * std::sin(a1)};
                m.quad(p0, p1, p2, p3);
            }

            m.st = S(0xA8895F, M_PLAIN, 0.86f);
            m.cyl(vec3{x1 - 0.020f, yc, zc}, vec3{x1 + out, yc, zc}, rc, rc, 8, true);
            m.st = S(0x221A14, M_PLAIN, 0.95f);
            m.cyl(vec3{x1 + out, yc, zc}, vec3{x1 + out + 0.002f, yc, zc}, rc * 0.55f, rc * 0.55f, 6, true);

            float w = r.r(0.045f, 0.075f);
            float zo = (r.chance(0.5f) ? -1.0f : 1.0f) * r.r(0.022f, 0.048f);
            float drift = r.r(-0.012f, 0.012f);
            float drop = r.r(0.060f, 0.120f);
            vec2 P[5] = {
                vec2{x1 - 0.030f, Hk + 0.0012f},
                vec2{0.2440f, Hk + 0.0015f},
                vec2{0.2474f, Hk - 0.0010f},
                vec2{0.2495f, Hk - 0.0230f},
                vec2{0.2497f, Hk - drop}
            };
            float zl = zc + zo - w * 0.5f;
            float zr = zc + zo + w * 0.5f;

            m.st = S(shade(pal[ci], 0.82f), M_CLOTH, 0.95f);
            for (int s = 0; s < 4; ++s) {
                float d0 = drift * (float)s / 4.0f;
                float d1 = drift * (float)(s + 1) / 4.0f;
                vec3 a{P[s].x, P[s].y, zl + d0};
                vec3 b{P[s + 1].x, P[s + 1].y, zl + d1};
                vec3 c{P[s + 1].x, P[s + 1].y, zr + d1};
                vec3 d{P[s].x, P[s].y, zr + d0};
                m.quad(a, b, c, d);
                m.quad(d, c, b, a);
            }

            float tz = zc - zo * 1.25f;
            float ty0 = Hk - 0.0335f;
            float ty1 = Hk - 0.0225f;
            float tz0 = tz - 0.018f;
            float tz1 = tz + 0.018f;
            m.st = S(0xD8CDB4, M_PLAIN, 0.88f);
            m.quad(vec3{0.2466f, ty0, tz0}, vec3{0.2466f, ty1, tz0}, vec3{0.2466f, ty1, tz1}, vec3{0.2466f, ty0, tz1});
            m.st = S(0x3A2F28, M_PLAIN, 0.90f);
            m.quad(vec3{0.24675f, Hk - 0.0288f, tz - 0.012f}, vec3{0.24675f, Hk - 0.0272f, tz - 0.012f}, vec3{0.24675f, Hk - 0.0272f, tz + 0.012f}, vec3{0.24675f, Hk - 0.0288f, tz + 0.012f});
        }
    }

    m.X = X0;
}
static void dsClothesRack(MB &m) {
  if (NightMesh::append<grid_placed_dsClothesRack>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(9);
    const int types[22] = {0,1,2,0,2,1,0,1,2,1,0,1,2,0,2,1,0,1,2,0,1,0};
    const int pal[22] = {0x1F2D3D,0x6B1E2A,0x4B5D3A,0xC9A227,0xD9D2C5,0x2B2B2E,0x7A3B2E,0x546A7B,0x8E4A5B,0x3E6B5A,0xA65D32,0x5C5470,0xB8C4D9,0x9C2F2F,0x2F4F4F,0xE0B589,0x44483E,0x737C8C,0x8B5A2B,0x2E5A88,0xBF6B63,0x4A3F35};

    m.st = S(0xD6DADF, M_METAL, 0.13f, 0.0f, 1.0f);
    m.cyl(vec3{0.0f, 1.525f, -0.75f}, vec3{0.0f, 1.525f, 0.75f}, 0.015f, 0.015f, 14, true);

    for (int sz = -1; sz <= 1; sz += 2) {
        float z = 0.732f * sz;
        m.st = S(0xD6DADF, M_METAL, 0.13f, 0.0f, 1.0f);
        m.cyl(vec3{0.0f, 0.16f, z}, vec3{0.0f, 1.525f, z}, 0.017f, 0.017f, 12, true);
        m.cyl(vec3{-0.31f, 0.17f, z}, vec3{0.31f, 0.17f, z}, 0.018f, 0.018f, 10, true);
        m.cyl(vec3{0.0f, 1.525f, z - 0.016f}, vec3{0.0f, 1.525f, z + 0.016f}, 0.0225f, 0.0225f, 10, true);
        m.cyl(vec3{-0.272f, 0.184f, z}, vec3{0.0f, 0.55f, z}, 0.010f, 0.010f, 8, true);
        m.cyl(vec3{0.272f, 0.184f, z}, vec3{0.0f, 0.55f, z}, 0.010f, 0.010f, 8, true);
    }

    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            float x = 0.255f * sx;
            float z = 0.722f * sz;
            m.st = S(0x1B1C1E, M_RUBBER, 0.86f, 0.0f, 0.0f);
            m.cyl(vec3{x, 0.05f, z - 0.017f}, vec3{x, 0.05f, z + 0.017f}, 0.05f, 0.05f, 12, true);
            m.st = S(0x555A60, M_METAL, 0.50f, 0.0f, 1.0f);
            m.cyl(vec3{x, 0.05f, z - 0.021f}, vec3{x, 0.05f, z + 0.021f}, 0.013f, 0.013f, 6, true);
            m.st = S(0x44484D, M_METAL, 0.55f, 0.0f, 0.90f);
            for (int pz = -1; pz <= 1; pz += 2) {
                m.box(vec3{x, 0.092f, z + 0.022f * pz}, vec3{0.022f, 0.036f, 0.005f});
            }
            m.st = S(0xD6DADF, M_METAL, 0.13f, 0.0f, 1.0f);
            m.cyl(vec3{x, 0.115f, z}, vec3{x, 0.17f, z}, 0.0105f, 0.0105f, 6, true);
            m.cyl(vec3{x, 0.125f, z}, vec3{x, 0.145f, z}, 0.019f, 0.019f, 8, true);
        }
    }

    for (int i = 0; i < 22; ++i) {
        float gz = -0.684f + (float)i * (1.368f / 21.0f);
        m.X = X0 * mTrans(vec3{0.0f, 0.0f, gz});
        int type = types[i];
        bool jacket = (type == 0);
        bool shirt = (type == 1);
        bool dress = (type == 2);
        int col = pal[(i * 7 + 3) % 22];
        int dcol = ((col >> 2) & 0x3F3F3F) * 3;
        float rough = 0.80f + r.r(0.0f, 0.14f);
        float wTop = 0.203f + r.r(0.0f, 0.018f);
        float L, flare;
        if (dress) {
            L = 1.02f + r.r(0.0f, 0.12f);
            flare = 0.17f + r.r(0.0f, 0.11f);
        } else if (jacket) {
            L = 0.60f + r.r(0.0f, 0.10f);
            flare = 0.04f + r.r(0.0f, 0.05f);
        } else {
            L = 0.69f + r.r(0.0f, 0.09f);
            flare = 0.05f + r.r(0.0f, 0.04f);
        }
        float yTop = 1.462f;
        float yBot = yTop - L;
        float depth0 = 0.014f + r.r(0.0f, 0.0035f);
        float amp = (dress ? 0.006f : 0.0045f) + r.r(0.0f, 0.0035f);
        float ph = r.r(0.0f, TAU);

        m.st = S(0xD6DADF, M_METAL, 0.13f, 0.0f, 1.0f);
        m.tube(std::vector<vec3>{vec3{0.0f, 1.455f, 0.0f}, vec3{0.0175f, 1.525f, 0.0f}, vec3{0.0f, 1.5425f, 0.0f}, vec3{-0.0175f, 1.525f, 0.0f}}, 0.003f, 6);
        if (r.chance(0.65f)) m.st = S(0x9A6A3C, M_WOOD, 0.64f, 0.0f, 0.0f);
        else m.st = S(0x24262A, M_PLAIN, 0.58f, 0.0f, 0.0f);
        m.box(vec3{0.0f, 1.451f, 0.0f}, vec3{wTop + 0.004f, 0.005f, 0.007f});

        const int NP = 10;
        const int NR = dress ? 6 : 5;
        const float XF[10] = {-1.0f, -0.52f, 0.0f, 0.52f, 1.0f, 1.0f, 0.52f, 0.0f, -0.52f, -1.0f};
        vec3 P[6][10];
        for (int rr = 0; rr < NR; ++rr) {
            float t = (float)rr / (float)(NR - 1);
            float y = yTop - L * t;
            float w = wTop * (1.0f - 0.06f * sinf(PI * t) + flare * t * t);
            float cx = 0.005f * sinf(ph + 2.4f * t) * t * t;
            float d = depth0 * (0.94f + 0.10f * t);
            float zc = 0.002f * sinf(ph * 1.3f + 2.7f * t) * t;
            for (int j = 0; j < NP; ++j) {
                float xn = XF[j];
                bool bk = (j >= 5);
                float fold;
                if (!bk) fold = amp * (0.62f * sinf(2.6f * xn + ph + 1.6f * t) + 0.38f * sinf(4.9f * xn - ph * 0.7f + 2.4f * t));
                else fold = amp * (0.58f * sinf(2.5f * xn - ph * 1.6f + 1.2f * t + 0.9f) + 0.42f * sinf(4.7f * xn + ph * 0.9f + 2.8f * t));
                fold *= (0.35f + 0.65f * fabsf(xn));
                P[rr][j] = vec3{cx + xn * w, y, zc + (bk ? -d : d) + fold};
            }
        }
        m.st = S(col, M_CLOTH, rough, 0.0f, 0.0f);
        for (int rr = 0; rr < NR - 1; ++rr) {
            for (int j = 0; j < NP; ++j) {
                m.quad(P[rr + 1][j], P[rr + 1][(j + 1) % NP], P[rr][(j + 1) % NP], P[rr][j]);
            }
        }
        m.quad(P[NR - 1][9], P[NR - 1][5], P[NR - 1][4], P[NR - 1][0]);

        bool shortS = dress && r.chance(0.35f);
        float sr = jacket ? 0.030f : (shirt ? 0.027f : 0.025f);
        for (int ss = -1; ss <= 1; ss += 2) {
            float z1 = r.r(-0.0015f, 0.0015f);
            float z2 = r.r(-0.0015f, 0.0015f);
            float z3 = r.r(-0.0015f, 0.0015f);
            float wob = r.r(-0.008f, 0.008f);
            vec3 p0 = vec3{ss * (wTop - 0.012f), 1.438f, 0.0f};
            if (shortS) {
                std::vector<vec3> sp = {p0, vec3{ss * (wTop + 0.040f), 1.325f + wob * 0.5f, 0.001f}, vec3{ss * (wTop + 0.030f), 1.255f + wob, z3}};
                m.tube(sp, sr, 8);
            } else {
                float cuffY = (dress ? 0.90f : 0.885f) + r.r(0.0f, 0.055f);
                if (jacket) {
                    std::vector<vec3> sp = {p0, vec3{ss * (wTop + 0.048f), 1.225f + wob, z1}, vec3{ss * (wTop + 0.040f), 1.075f, z2}, vec3{ss * (wTop + 0.028f), cuffY, z3}};
                    m.tube(sp, sr, 8);
                } else {
                    std::vector<vec3> sp = {p0, vec3{ss * (wTop + 0.047f), 1.155f + wob, z1}, vec3{ss * (wTop + 0.028f), cuffY, z3}};
                    m.tube(sp, sr, 8);
                }
            }
        }

        auto wAt = [&](float t) { return wTop * (1.0f - 0.06f * sinf(PI * t) + flare * t * t); };
        auto cxAt = [&](float t) { return 0.005f * sinf(ph + 2.4f * t) * t * t; };
        auto fz = [&](float xn, float y) {
            float t = (yTop - y) / L;
            float d = depth0 * (0.94f + 0.10f * t);
            float zc = 0.002f * sinf(ph * 1.3f + 2.7f * t) * t;
            float fold = amp * (0.62f * sinf(2.6f * xn + ph + 1.6f * t) + 0.38f * sinf(4.9f * xn - ph * 0.7f + 2.4f * t)) * (0.35f + 0.65f * fabsf(xn));
            return zc + d + fold;
        };

        if (jacket) {
            m.st = S(dcol, M_CLOTH, rough, 0.0f, 0.0f);
            m.box(vec3{0.0f, yTop + 0.002f, 0.0f}, vec3{0.058f, 0.013f, depth0 + 0.014f});
            float zipTop = yTop - 0.045f;
            float zipBot = yBot + 0.015f;
            float zLen = zipTop - zipBot;
            float zMid = zipTop - 0.5f * zLen;
            m.st = S(0xC2C6CA, M_METAL, 0.25f, 0.0f, 1.0f);
            m.box(vec3{0.0f, zMid, fz(0.0f, zMid) - 0.001f}, vec3{0.007f, 0.5f * zLen, 0.008f});
            if (r.chance(0.7f)) {
                float yPull = yTop - 0.115f;
                m.box(vec3{0.0f, yPull, fz(0.0f, yPull) + 0.006f}, vec3{0.006f, 0.013f, 0.004f});
            }
            m.st = S(dcol, M_CLOTH, rough, 0.0f, 0.0f);
            float yP = yBot + 0.24f * L;
            float tP = (yTop - yP) / L;
            for (int ss = -1; ss <= 1; ss += 2) {
                float xn = 0.52f * ss;
                m.box(vec3{cxAt(tP) + xn * wAt(tP), yP, fz(xn, yP) - 0.002f}, vec3{0.034f, 0.028f, 0.008f});
            }
        } else if (shirt) {
            m.st = S(dcol, M_CLOTH, rough, 0.0f, 0.0f);
            m.box(vec3{0.0f, yTop + 0.001f, 0.0f}, vec3{0.052f, 0.012f, depth0 + 0.013f});
            float pTop = yTop - 0.038f;
            float pBot = yBot + 0.018f;
            float pLen = pTop - pBot;
            float pMid = pTop - 0.5f * pLen;
            m.box(vec3{0.0f, pMid, fz(0.0f, pMid) - 0.001f}, vec3{0.011f, 0.5f * pLen, 0.007f});
            m.st = S(0xEAE5DA, M_PLAIN, 0.55f, 0.0f, 0.0f);
            for (int bi = 0; bi < 3; ++bi) {
                float yB = yTop - 0.14f - 0.16f * (float)bi;
                m.box(vec3{0.0f, yB, fz(0.0f, yB) + 0.006f}, vec3{0.006f, 0.006f, 0.004f});
            }
            if (r.chance(0.5f)) {
                m.st = S(dcol, M_CLOTH, rough, 0.0f, 0.0f);
                float yC = yTop - 0.235f;
                float tC = (yTop - yC) / L;
                float xn = 0.48f;
                m.box(vec3{cxAt(tC) + xn * wAt(tC), yC, fz(xn, yC) - 0.002f}, vec3{0.030f, 0.026f, 0.007f});
            }
        } else {
            m.st = S(dcol, M_CLOTH, rough, 0.0f, 0.0f);
            m.box(vec3{0.0f, yTop + 0.001f, 0.0f}, vec3{0.046f, 0.009f, depth0 + 0.010f});
            if (r.chance(0.55f)) {
                float tW = 0.43f;
                float yW = yTop - L * tW;
                float cw = cxAt(tW);
                float ww = wAt(tW);
                float dW = depth0 * (0.94f + 0.10f * tW);
                float zcW = 0.002f * sinf(ph * 1.3f + 2.7f * tW) * tW;
                float hz = dW + amp + 0.002f;
                m.st = S(0x2C2723, M_PLAIN, 0.52f, 0.0f, 0.0f);
                m.box(vec3{cw, yW, zcW}, vec3{ww + 0.004f, 0.012f, hz});
                if (r.chance(0.5f)) {
                    m.st = S(0xC6CACE, M_METAL, 0.25f, 0.0f, 1.0f);
                    m.box(vec3{cw, yW, zcW + hz + 0.001f}, vec3{0.015f, 0.013f, 0.003f});
                }
            }
        }
    }
    m.X = X0;
}
static void dsMannequin(MB &m) {
  if (NightMesh::append<grid_placed_dsMannequin>(m, 123u)) return;
    Rng rng(2601);
    m.st = S(0x6E4B2A, M_WOOD, 0.62f);
    m.ball(vec3{0.0f, 0.19f, 0.0f}, vec3{0.060f, 0.056f, 0.060f}, 12, 6);
    const float Lr[10] = {0.02f, 0.065f, 0.105f, 0.135f, 0.162f, 0.215f, 0.250f, 0.278f, 0.296f, 0.310f};
    const float Ly[10] = {0.185f, 0.171f, 0.157f, 0.152f, 0.141f, 0.118f, 0.099f, 0.076f, 0.054f, 0.026f};
    const float Lra[10] = {0.030f, 0.034f, 0.042f, 0.027f, 0.034f, 0.028f, 0.044f, 0.028f, 0.040f, 0.028f};
    for (int k = 0; k < 3; ++k) {
        float a = k * TAU / 3.0f + 0.12f;
        vec3 d{std::cos(a), 0.0f, std::sin(a)};
        for (int i = 0; i < 9; ++i) {
            vec3 p0{d.x * Lr[i], Ly[i], d.z * Lr[i]};
            vec3 p1{d.x * Lr[i + 1], Ly[i + 1], d.z * Lr[i + 1]};
            m.cyl(p0, p1, Lra[i], Lra[i + 1], 10, true);
        }
        vec3 pc{d.x * 0.31f, 0.0f, d.z * 0.31f};
        m.cyl(pc, vec3{pc.x, 0.038f, pc.z}, 0.050f, 0.040f, 12, true);
    }
    const float Cy[14] = {0.185f, 0.225f, 0.255f, 0.32f, 0.345f, 0.375f, 0.44f, 0.47f, 0.50f, 0.55f, 0.585f, 0.615f, 0.66f, 0.72f};
    const float Cra[14] = {0.042f, 0.060f, 0.034f, 0.028f, 0.054f, 0.030f, 0.026f, 0.050f, 0.030f, 0.024f, 0.044f, 0.026f, 0.030f, 0.048f};
    for (int i = 0; i < 13; ++i)
        m.cyl(vec3{0.0f, Cy[i], 0.0f}, vec3{0.0f, Cy[i + 1], 0.0f}, Cra[i], Cra[i + 1], 12, true);
    m.st = S(0xB58A3C, M_METAL, 0.5f, 0.0f, 0.9f);
    m.cyl(vec3{0.0f, 0.612f, 0.0f}, vec3{0.0f, 0.634f, 0.0f}, 0.036f, 0.036f, 14, true);
    m.cyl(vec3{0.02f, 0.497f, 0.0f}, vec3{0.086f, 0.497f, 0.0f}, 0.007f, 0.006f, 8, false);
    m.cyl(vec3{0.086f, 0.497f, -0.028f}, vec3{0.086f, 0.497f, 0.028f}, 0.0075f, 0.0075f, 8, true);
    m.st = S(0xCDB999, M_CLOTH, 0.88f);
    struct Rg { float y, rf, rb, rz; };
    const int NR = 16;
    const Rg rg[NR] = {
        {0.655f, 0.050f, 0.050f, 0.062f}, {0.675f, 0.095f, 0.100f, 0.130f},
        {0.720f, 0.120f, 0.135f, 0.172f}, {0.790f, 0.122f, 0.146f, 0.180f},
        {0.860f, 0.112f, 0.132f, 0.172f}, {0.930f, 0.100f, 0.112f, 0.150f},
        {0.995f, 0.088f, 0.092f, 0.126f}, {1.050f, 0.095f, 0.095f, 0.136f},
        {1.120f, 0.110f, 0.102f, 0.152f}, {1.200f, 0.122f, 0.104f, 0.160f},
        {1.270f, 0.120f, 0.105f, 0.162f}, {1.335f, 0.106f, 0.102f, 0.168f},
        {1.385f, 0.094f, 0.098f, 0.178f}, {1.415f, 0.082f, 0.086f, 0.155f},
        {1.440f, 0.068f, 0.070f, 0.110f}, {1.455f, 0.060f, 0.062f, 0.075f}
    };
    auto ringAt = [&](float y) {
        int i = 0;
        while (i < NR - 2 && y > rg[i + 1].y) ++i;
        float t = clampf((y - rg[i].y) / (rg[i + 1].y - rg[i].y), 0.0f, 1.0f);
        return Rg{y, rg[i].rf + (rg[i + 1].rf - rg[i].rf) * t, rg[i].rb + (rg[i + 1].rb - rg[i].rb) * t, rg[i].rz + (rg[i + 1].rz - rg[i].rz) * t};
    };
    auto torsoP = [&](float y, float th, float off) {
        Rg q = ringAt(y);
        float c = std::cos(th), s = std::sin(th);
        float rm = 0.5f * (q.rf + q.rb), rd = 0.5f * (q.rf - q.rb);
        float x = c * (rm + rd * c);
        float z = q.rz * s;
        if (c > 0.0f) {
            float dy = (y - 1.205f) / 0.072f;
            float b1 = (z - 0.073f) / 0.052f, b2 = (z + 0.073f) / 0.052f;
            x += 0.041f * std::exp(-dy * dy) * (std::exp(-b1 * b1) + std::exp(-b2 * b2)) * c;
            float cg = z / 0.030f;
            x -= 0.006f * std::exp(-cg * cg) * std::exp(-dy * dy) * c;
        } else {
            float dy = (y - 1.30f) / 0.09f;
            float b1 = (z - 0.085f) / 0.065f, b2 = (z + 0.085f) / 0.065f;
            x -= 0.011f * std::exp(-dy * dy) * (std::exp(-b1 * b1) + std::exp(-b2 * b2)) * (-c);
        }
        float wob = 0.0022f * std::sin(y * 41.0f + th * 3.0f) * (0.4f + 0.6f * std::cos(th * 2.0f));
        x += (off + wob) * c;
        z += (off + wob) * s;
        return vec3{x, y, z};
    };
    const int TN = 28;
    for (int i = 0; i < NR - 1; ++i) {
        for (int j = 0; j < TN; ++j) {
            float t0 = j * TAU / TN, t1 = (j + 1) * TAU / TN;
            vec3 a = torsoP(rg[i].y, t0, 0.0f);
            vec3 b = torsoP(rg[i + 1].y, t0, 0.0f);
            vec3 c = torsoP(rg[i + 1].y, t1, 0.0f);
            vec3 d = torsoP(rg[i].y, t1, 0.0f);
            m.quad(a, b, c, d);
        }
    }
    m.ball(vec3{0.0f, 0.652f, 0.0f}, vec3{0.048f, 0.021f, 0.060f}, 12, 5);
    m.cyl(vec3{0.0f, 1.4445f, 0.0f}, vec3{0.0f, 1.5005f, 0.0f}, 0.0615f, 0.0545f, 14, true);
    m.st = S(0x5A3A20, M_WOOD, 0.58f);
    m.cyl(vec3{0.0f, 1.4945f, 0.0f}, vec3{0.0f, 1.508f, 0.0f}, 0.064f, 0.060f, 16, true);
    m.ball(vec3{0.0f, 1.522f, 0.0f}, vec3{0.056f, 0.028f, 0.056f}, 14, 6);
    auto topY = [&](float th) {
        return 1.245f + 0.075f * std::cos(th - 0.85f) + 0.012f * std::sin(2.0f * th + 0.3f);
    };
    auto hemY = [&](float th) {
        return 0.708f + 0.010f * std::sin(3.0f * th + 0.6f) + 0.004f * std::sin(7.0f * th + 1.3f);
    };
    auto dressOff = [&](float u, float th) {
        float uu = u * u;
        float f1 = std::sin(8.0f * th + 0.8f * std::sin(2.0f * th + 1.1f) + 1.6f * u + 0.6f);
        float f2 = std::sin(11.0f * th - 2.1f * u + 0.5f * std::sin(3.0f * th));
        return 0.012f + 0.026f * uu + (0.002f + 0.014f * std::pow(u, 1.7f)) * f1 + 0.004f * uu * f2;
    };
    m.st = S(0x3E7379, M_CLOTH, 0.82f);
    const int DN = 40, DR = 8;
    for (int j = 0; j < DN; ++j) {
        float t0 = j * TAU / DN, t1 = (j + 1) * TAU / DN;
        float yt0 = topY(t0), yt1 = topY(t1), yh0 = hemY(t0), yh1 = hemY(t1);
        for (int k = 0; k < DR; ++k) {
            float u0 = (float)k / (float)DR, u1 = (float)(k + 1) / (float)DR;
            vec3 a0 = torsoP(yt0 + (yh0 - yt0) * u0, t0, dressOff(u0, t0));
            vec3 b0 = torsoP(yt0 + (yh0 - yt0) * u1, t0, dressOff(u1, t0));
            vec3 b1 = torsoP(yt1 + (yh1 - yt1) * u1, t1, dressOff(u1, t1));
            vec3 a1 = torsoP(yt1 + (yh1 - yt1) * u0, t1, dressOff(u0, t1));
            m.quad(a0, b0, b1, a1);
            m.quad(a1, b1, b0, a0);
        }
    }
    m.st = S(0x9E8B6F, M_CLOTH, 0.82f);
    auto seam = [&](float th, float y0, float y1, int n) {
        std::vector<vec3> v;
        for (int i = 0; i < n; ++i) {
            float y = y0 + (y1 - y0) * (float)i / (float)(n - 1);
            v.push_back(torsoP(y, th, 0.0015f));
        }
        m.tube(v, 0.0030f, 5);
    };
    seam(0.0f, topY(0.0f) - 0.03f, 1.448f, 8);
    seam(PI, topY(PI) - 0.03f, 1.448f, 8);
    seam(0.62f, topY(0.62f) - 0.03f, 1.435f, 7);
    seam(-0.62f, topY(-0.62f) - 0.03f, 1.435f, 7);
    std::vector<vec3> nb;
    for (int j = 0; j <= 22; ++j) {
        float th = (float)j * TAU / 22.0f;
        nb.push_back(torsoP(1.451f, th, 0.0025f));
    }
    m.tube(nb, 0.0035f, 5);
    m.st = S(0xD9C9A6, M_CLOTH, 0.8f);
    for (int k = 0; k < 10; ++k) {
        float tc = (float)k * TAU / 10.0f + 0.18f + rng.r(-0.05f, 0.05f);
        float ta = tc - 0.032f, tb = tc + 0.032f;
        float ua = 0.055f / (topY(ta) - hemY(ta)), ub = 0.055f / (topY(tb) - hemY(tb));
        vec3 p0 = torsoP(topY(ta) - 0.055f, ta, dressOff(ua, ta) + 0.002f);
        vec3 p1 = torsoP(topY(tb) - 0.055f, tb, dressOff(ub, tb) + 0.002f);
        std::vector<vec3> bv{p0, p1};
        m.tube(bv, 0.0017f, 4);
    }
    auto torsoN = [&](float y, float th) {
        vec3 dy = torsoP(y + 0.007f, th, 0.0f) - torsoP(y - 0.007f, th, 0.0f);
        vec3 dt = torsoP(y, th + 0.03f, 0.0f) - torsoP(y, th - 0.03f, 0.0f);
        return norm(cross(dy, dt));
    };
    auto zSurf = [&](float y, float zc, float off, bool back, float &thOut) {
        Rg q = ringAt(y);
        float th = std::asin(clampf(zc / q.rz, -0.95f, 0.95f));
        if (back) th = PI - th;
        thOut = th;
        return torsoP(y, th, off);
    };
    const float syF[5] = {1.285f, 1.325f, 1.365f, 1.405f, 1.435f};
    const float szF[5] = {0.114f, 0.117f, 0.113f, 0.104f, 0.092f};
    const float soF[5] = {0.013f, 0.012f, 0.011f, 0.010f, 0.008f};
    const float syB[5] = {1.435f, 1.405f, 1.365f, 1.320f, 1.277f};
    const float szB[5] = {0.092f, 0.102f, 0.112f, 0.117f, 0.111f};
    const float soB[5] = {0.008f, 0.010f, 0.011f, 0.012f, 0.013f};
    std::vector<vec3> sp, sn;
    float sth = 0.0f;
    for (int i = 0; i < 5; ++i) { sp.push_back(zSurf(syF[i], szF[i], soF[i], false, sth)); sn.push_back(torsoN(syF[i], sth)); }
    sp.push_back(torsoP(1.443f, PI * 0.5f, 0.004f));
    sn.push_back(torsoN(1.443f, PI * 0.5f));
    for (int i = 0; i < 5; ++i) { sp.push_back(zSurf(syB[i], szB[i], soB[i], true, sth)); sn.push_back(torsoN(syB[i], sth)); }
    m.st = S(0x3E7379, M_CLOTH, 0.82f);
    for (int i = 0; i + 1 < (int)sp.size(); ++i) {
        vec3 t0 = norm(sp[i + 1] - sp[i == 0 ? 0 : i - 1]);
        vec3 t1 = norm(sp[i + 2 < (int)sp.size() ? i + 2 : i + 1] - sp[i]);
        vec3 l0 = norm(cross(t0, sn[i])) * 0.011f;
        vec3 l1 = norm(cross(t1, sn[i + 1])) * 0.011f;
        vec3 a = sp[i] - l0, b = sp[i + 1] - l1, c = sp[i + 1] + l1, d = sp[i] + l0;
        m.quad(a, b, c, d);
        m.quad(d, c, b, a);
    }
    auto pin = [&](vec3 tip, vec3 head, int col) {
        m.st = S(0xBFC2C6, M_METAL, 0.5f, 0.0f, 0.9f);
        m.cyl(tip, head, 0.0013f, 0.0013f, 5, false);
        vec3 d = norm(head - tip);
        m.st = S(col, M_PLAIN, 0.5f);
        m.ball(head + d * 0.0032f, vec3{0.0042f, 0.0042f, 0.0042f}, 6, 3);
    };
    for (int k = 0; k < 12; ++k) {
        float th = (float)k * TAU / 12.0f + 0.23f + rng.r(-0.06f, 0.06f);
        float yt = topY(th);
        float oe = dressOff(0.0f, th);
        vec3 tip = torsoP(yt - 0.012f, th, oe - 0.004f);
        vec3 head = torsoP(yt + 0.008f, th + rng.r(-0.02f, 0.02f), oe + 0.008f);
        pin(tip, head, rng.chance(0.3f) ? 0xEDE4D2 : 0xC63A30);
    }
    for (int k = 0; k < 2; ++k) {
        float zc = 0.114f + (k == 0 ? -0.004f : 0.004f);
        float th;
        zSurf(1.292f, zc, 0.016f, false, th);
        vec3 tip = torsoP(1.279f, th - 0.055f, 0.008f);
        vec3 head = zSurf(1.311f, zc, 0.023f, false, th);
        pin(tip, head, k == 0 ? 0xEDE4D2 : 0xC63A30);
    }
    {
        float th;
        zSurf(1.288f, 0.112f, 0.016f, true, th);
        vec3 tip = torsoP(1.274f, th + 0.05f, 0.008f);
        vec3 head = zSurf(1.305f, 0.112f, 0.023f, true, th);
        pin(tip, head, 0xC63A30);
    }
    m.st = S(0xE5B82B, M_CLOTH, 0.74f);
    auto bandY = [&](float th) { return 1.476f - 0.006f * (0.5f + 0.5f * std::cos(th - 0.35f)); };
    auto bandR = [&](float th) { return 0.0635f + 0.0009f * std::sin(3.0f * th + 0.8f); };
    const int BN = 20;
    for (int j = 0; j < BN; ++j) {
        float t0 = (float)j * TAU / BN, t1 = (float)(j + 1) * TAU / BN;
        float r0 = bandR(t0), r1 = bandR(t1), ym0 = bandY(t0), ym1 = bandY(t1);
        vec3 a{r0 * std::cos(t0), ym0 - 0.0095f, r0 * std::sin(t0)};
        vec3 b{r0 * std::cos(t0), ym0 + 0.0095f, r0 * std::sin(t0)};
        vec3 c{r1 * std::cos(t1), ym1 + 0.0095f, r1 * std::sin(t1)};
        vec3 d{r1 * std::cos(t1), ym1 - 0.0095f, r1 * std::sin(t1)};
        m.quad(a, b, c, d);
        m.quad(d, c, b, a);
    }
    const int TN2 = 13;
    const float ty[TN2] = {1.473f, 1.448f, 1.415f, 1.375f, 1.335f, 1.305f, 1.272f, 1.232f, 1.184f, 1.136f, 1.096f, 1.068f, 1.046f};
    std::vector<vec3> tp, tl, tt, tn;
    for (int i = 0; i < TN2; ++i) {
        float y = ty[i];
        vec3 p;
        if (i == 0) {
            float r = bandR(0.40f);
            p = vec3{r * std::cos(0.40f), bandY(0.40f) - 0.003f, r * std::sin(0.40f)};
        } else {
            float th = 0.40f + 0.16f * (1.473f - y) + 0.035f * std::sin(y * 23.0f);
            float yt = topY(th), off;
            if (y > yt + 0.004f) off = 0.010f;
            else {
                float u = clampf((yt - y) / (yt - hemY(th)), 0.0f, 1.0f);
                off = dressOff(u, th) + 0.005f;
            }
            p = torsoP(y, th, off);
        }
        tp.push_back(p);
    }
    for (int i = 0; i < TN2; ++i) {
        vec3 T = norm(tp[i + 1 < TN2 ? i + 1 : i] - tp[i > 0 ? i - 1 : i]);
        vec3 N = norm(vec3{tp[i].x, 0.0f, tp[i].z});
        tt.push_back(T);
        tn.push_back(N);
        tl.push_back(norm(cross(T, N)) * 0.011f);
    }
    for (int i = 0; i < TN2 - 1; ++i) {
        if (i == TN2 - 2) m.st = S(0xB58A3C, M_METAL, 0.5f, 0.0f, 0.9f);
        vec3 a = tp[i] - tl[i], b = tp[i + 1] - tl[i + 1], c = tp[i + 1] + tl[i + 1], d = tp[i] + tl[i];
        m.quad(a, b, c, d);
        m.quad(d, c, b, a);
    }
    m.st = S(0x3B2F22, M_CLOTH, 0.8f);
    for (int i = 1; i < 10; i += 2) {
        vec3 o = tn[i] * 0.0009f;
        vec3 a = tp[i] - tl[i] * 0.62f - tt[i] * 0.0026f + o;
        vec3 b = tp[i] + tl[i] * 0.62f - tt[i] * 0.0026f + o;
        vec3 c = tp[i] + tl[i] * 0.62f + tt[i] * 0.0026f + o;
        vec3 d = tp[i] - tl[i] * 0.62f + tt[i] * 0.0026f + o;
        m.quad(a, b, c, d);
        m.quad(d, c, b, a);
    }
    (void)sth;
}
static void dsPawnCase(MB &m) {
  if (NightMesh::append<grid_placed_dsPawnCase>(m, 123u)) return;
    const mat4 X0 = m.X;
    const float FY = 0.768f;
    Rng r(123);
    m.X = X0;
    m.st = S(0x2B1A10, M_WOOD, 0.72f, 0.0f, 0.0f);
    m.box(vec3{0, 0.0375f, 0}, vec3{0.232f, 0.0375f, 0.842f});
    m.st = S(0x3C2618, M_WOOD, 0.66f, 0.0f, 0.0f);
    m.box(vec3{0, 0.082f, 0}, vec3{0.256f, 0.013f, 0.868f});
    m.st = S(0x3A2416, M_WOOD, 0.70f, 0.0f, 0.0f);
    m.box(vec3{0, 0.3975f, 0}, vec3{0.252f, 0.3025f, 0.866f});
    m.st = S(0x4A2E1B, M_WOOD, 0.62f, 0.0f, 0.0f);
    m.box(vec3{0.262f, 0.3975f, -0.848f}, vec3{0.012f, 0.3025f, 0.018f});
    m.box(vec3{0.262f, 0.3975f, 0.848f}, vec3{0.012f, 0.3025f, 0.018f});
    m.box(vec3{0.262f, 0.3975f, -0.292f}, vec3{0.012f, 0.3025f, 0.017f});
    m.box(vec3{0.262f, 0.3975f, 0.292f}, vec3{0.012f, 0.3025f, 0.017f});
    m.box(vec3{0.262f, 0.676f, 0}, vec3{0.012f, 0.024f, 0.830f});
    m.box(vec3{0.262f, 0.115f, 0}, vec3{0.012f, 0.020f, 0.830f});
    const float zp[6] = {-0.70f, -0.44f, -0.138f, 0.138f, 0.44f, 0.70f};
    const float zh[6] = {0.1305f, 0.1305f, 0.1375f, 0.1375f, 0.1305f, 0.1305f};
    const int zc[6] = {0x4C301E, 0x593820, 0x452A18, 0x55341F, 0x472B18, 0x5E3C24};
    for (int i = 0; i < 6; i++) {
        m.st = S(zc[i], M_WOOD, 0.66f, 0.0f, 0.0f);
        m.box(vec3{0.261f + r.r(-0.0015f, 0.0015f), 0.3935f, zp[i]}, vec3{0.0085f, 0.2585f, zh[i]});
    }
    m.st = S(0x4E311E, M_WOOD, 0.66f, 0.0f, 0.0f);
    m.box(vec3{-0.125f, 0.3935f, -0.873f}, vec3{0.1225f, 0.2585f, 0.007f}); m.box(vec3{0.125f, 0.3935f, -0.873f}, vec3{0.1225f, 0.2585f, 0.007f});
    m.box(vec3{-0.125f, 0.3935f, 0.873f}, vec3{0.1225f, 0.2585f, 0.007f}); m.box(vec3{0.125f, 0.3935f, 0.873f}, vec3{0.1225f, 0.2585f, 0.007f});
    m.box(vec3{0, 0.676f, -0.872f}, vec3{0.252f, 0.024f, 0.008f}); m.box(vec3{0, 0.676f, 0.872f}, vec3{0.252f, 0.024f, 0.008f});
    m.box(vec3{0, 0.115f, -0.872f}, vec3{0.252f, 0.020f, 0.008f}); m.box(vec3{0, 0.115f, 0.872f}, vec3{0.252f, 0.020f, 0.008f});
    m.st = S(0x402718, M_WOOD, 0.68f, 0.0f, 0.0f);
    for (int i = 0; i < 4; i++)
        m.box(vec3{-0.259f, 0.3935f, -0.63f + 0.42f * i}, vec3{0.007f, 0.2585f, 0.209f});
    m.box(vec3{-0.260f, 0.676f, 0}, vec3{0.008f, 0.024f, 0.830f}); m.box(vec3{-0.260f, 0.115f, 0}, vec3{0.008f, 0.020f, 0.830f});
    m.st = S(0xB98F3E, M_METAL, 0.48f, 0.0f, 0.88f);
    m.box(vec3{0.266f, 0.3975f, -0.860f}, vec3{0.0075f, 0.3025f, 0.010f}); m.box(vec3{0.266f, 0.3975f, 0.860f}, vec3{0.0075f, 0.3025f, 0.010f});
    m.box(vec3{0.2705f, 0.405f, -0.138f}, vec3{0.0030f, 0.024f, 0.014f}); m.box(vec3{0.2705f, 0.405f, 0.138f}, vec3{0.0030f, 0.024f, 0.014f});
    m.st = S(0x17110B, M_METAL, 0.55f, 0.0f, 0.50f);
    m.box(vec3{0.2730f, 0.400f, -0.138f}, vec3{0.0015f, 0.010f, 0.004f}); m.box(vec3{0.2730f, 0.400f, 0.138f}, vec3{0.0015f, 0.010f, 0.004f});
    m.st = S(0xC49A42, M_METAL, 0.48f, 0.0f, 0.90f);
    for (int i = -2; i <= 2; i++) {
        float z = 0.33f * i + r.r(-0.012f, 0.012f);
        float ya = 0.676f + r.r(-0.003f, 0.003f), yb = 0.115f + r.r(-0.003f, 0.003f);
        m.cyl(vec3{0.269f, ya, z}, vec3{0.275f, ya, z}, 0.0045f, 0.0040f, 8, true);
        m.cyl(vec3{0.269f, yb, z}, vec3{0.275f, yb, z}, 0.0045f, 0.0040f, 8, true);
    }
    m.st = S(0x5A3A24, M_WOOD, 0.60f, 0.0f, 0.0f);
    m.roundBox(vec3{0, 0.730f, 0}, vec3{0.268f, 0.030f, 0.888f}, 0.012f);
    m.st = S(0xB98F3E, M_METAL, 0.48f, 0.0f, 0.88f);
    m.box(vec3{0.270f, 0.737f, 0}, vec3{0.0045f, 0.017f, 0.884f});
    m.box(vec3{0, 0.737f, -0.887f}, vec3{0.266f, 0.017f, 0.0045f}); m.box(vec3{0, 0.737f, 0.887f}, vec3{0.266f, 0.017f, 0.0045f});
    m.st = S(0x24382C, M_CLOTH, 0.88f, 0.0f, 0.0f);
    m.box(vec3{0, 0.764f, 0}, vec3{0.238f, 0.004f, 0.856f});
    m.st = S(0xB98F3E, M_METAL, 0.48f, 0.0f, 0.88f);
    m.box(vec3{0.254f, 0.774f, 0}, vec3{0.010f, 0.014f, 0.858f}); m.box(vec3{-0.254f, 0.774f, 0}, vec3{0.010f, 0.014f, 0.858f});
    m.box(vec3{0, 0.774f, 0.862f}, vec3{0.244f, 0.014f, 0.010f}); m.box(vec3{0, 0.774f, -0.862f}, vec3{0.244f, 0.014f, 0.010f});
    const float PX = 0.257f, PZ = 0.868f;
    for (int sx = -1; sx <= 1; sx += 2) for (int sz = -1; sz <= 1; sz += 2) {
        float x = PX * sx, z = PZ * sz;
        m.st = S(0xB98F3E, M_METAL, 0.48f, 0.0f, 0.88f);
        m.box(vec3{x, 0.782f, z}, vec3{0.016f, 0.022f, 0.016f});
        m.cyl(vec3{x, 0.804f, z}, vec3{x, 1.010f, z}, 0.0115f, 0.0115f, 10, true);
        m.box(vec3{x, 1.022f, z}, vec3{0.015f, 0.012f, 0.015f});
        m.cyl(vec3{x, 1.034f, z}, vec3{x, 1.048f, z}, 0.009f, 0.0035f, 8, true);
    }
    m.st = S(0xC49A42, M_METAL, 0.46f, 0.0f, 0.90f);
    m.box(vec3{0.257f, 1.022f, 0}, vec3{0.008f, 0.010f, 0.868f}); m.box(vec3{-0.257f, 1.022f, 0}, vec3{0.008f, 0.010f, 0.868f});
    m.box(vec3{0, 1.022f, 0.868f}, vec3{0.257f, 0.010f, 0.008f}); m.box(vec3{0, 1.022f, -0.868f}, vec3{0.257f, 0.010f, 0.008f});
    m.st = S(0xB4DED6, M_PLAIN, 0.07f, 0.02f, 0.0f);
    m.box(vec3{0.246f, 1.004f, 0}, vec3{0.005f, 0.008f, 0.850f}); m.box(vec3{-0.246f, 1.004f, 0}, vec3{0.005f, 0.008f, 0.850f});
    m.box(vec3{0, 1.004f, 0.854f}, vec3{0.246f, 0.008f, 0.005f}); m.box(vec3{0, 1.004f, -0.854f}, vec3{0.246f, 0.008f, 0.005f});
    m.box(vec3{0.246f, 0.892f, -0.290f}, vec3{0.004f, 0.104f, 0.007f}); m.box(vec3{0.246f, 0.892f, 0.290f}, vec3{0.004f, 0.104f, 0.007f});
    m.box(vec3{-0.246f, 0.892f, -0.290f}, vec3{0.004f, 0.104f, 0.007f}); m.box(vec3{-0.246f, 0.892f, 0.290f}, vec3{0.004f, 0.104f, 0.007f});
    m.box(vec3{0, 0.892f, -0.854f}, vec3{0.007f, 0.104f, 0.004f}); m.box(vec3{0, 0.892f, 0.854f}, vec3{0.007f, 0.104f, 0.004f});
    m.box(vec3{0.239f, 0.958f, 0}, vec3{0.008f, 0.006f, 0.860f}); m.box(vec3{-0.239f, 0.958f, 0}, vec3{0.008f, 0.006f, 0.860f});
    m.box(vec3{0, 0.958f, 0.851f}, vec3{0.240f, 0.006f, 0.009f}); m.box(vec3{0, 0.958f, -0.851f}, vec3{0.240f, 0.006f, 0.009f});
    auto R = [&](float px, float pz, float yaw) {
        m.X = X0 * mTrans(vec3{px, FY, pz}) * mQuat(qaxis(vec3{0, 1, 0}, yaw));
    };
    auto addWatch = [&](float px, float pz, float yaw, int dial, int strap) {
        R(px, pz, yaw);
        m.st = S(0x2A1A12, M_WOOD, 0.64f, 0.0f, 0.0f);
        m.box(vec3{0, 0.006f, 0}, vec3{0.032f, 0.006f, 0.085f});
        m.st = S(0xB98F3E, M_METAL, 0.48f, 0.0f, 0.88f);
        m.box(vec3{0.0325f, 0.008f, 0}, vec3{0.0025f, 0.004f, 0.080f});
        m.st = S(strap, M_CLOTH, 0.84f, 0.0f, 0.0f);
        m.box(vec3{0, 0.015f, -0.048f}, vec3{0.0105f, 0.003f, 0.032f}); m.box(vec3{0, 0.015f, 0.051f}, vec3{0.0105f, 0.003f, 0.025f});
        m.st = S(0xC49A42, M_METAL, 0.48f, 0.0f, 0.90f);
        m.box(vec3{0, 0.016f, -0.0235f}, vec3{0.0115f, 0.004f, 0.003f}); m.box(vec3{0, 0.016f, 0.0235f}, vec3{0.0115f, 0.004f, 0.003f});
        m.box(vec3{0, 0.016f, 0.079f}, vec3{0.0125f, 0.0045f, 0.0045f});
        m.st = S(0xC8CCD0, M_METAL, 0.38f, 0.0f, 1.0f);
        m.cyl(vec3{0, 0.012f, 0}, vec3{0, 0.024f, 0}, 0.021f, 0.021f, 12, true);
        m.st = S(0xD2A544, M_METAL, 0.46f, 0.0f, 0.95f);
        m.cyl(vec3{0, 0.024f, 0}, vec3{0, 0.0275f, 0}, 0.023f, 0.0215f, 12, true);
        m.st = S(dial, M_PLAIN, 0.50f, 0.0f, 0.0f);
        m.cyl(vec3{0, 0.0275f, 0}, vec3{0, 0.0292f, 0}, 0.019f, 0.019f, 12, true);
        m.st = S(0x1A1A1A, M_METAL, 0.50f, 0.0f, 0.60f);
        m.box(vec3{0, 0.0298f, 0.004f}, vec3{0.0012f, 0.0007f, 0.0065f}); m.box(vec3{0.004f, 0.0298f, 0}, vec3{0.004f, 0.0007f, 0.0012f});
        m.st = S(0xC49A42, M_METAL, 0.48f, 0.0f, 0.90f);
        m.cyl(vec3{0.021f, 0.021f, 0}, vec3{0.030f, 0.021f, 0}, 0.0042f, 0.0042f, 8, true);
        m.st = S(0x14100C, M_PLAIN, 0.84f, 0.0f, 0.0f);
        for (int k = 0; k < 3; k++)
            m.box(vec3{0, 0.0182f, 0.045f + 0.009f * k}, vec3{0.003f, 0.0006f, 0.0012f});
    };
    auto addRing = [&](float px, float pz, float yaw, int cush, int metal, int gem) {
        R(px, pz, yaw);
        m.st = S(cush, M_CLOTH, 0.90f, 0.0f, 0.0f);
        m.roundBox(vec3{0, 0.028f, 0}, vec3{0.042f, 0.028f, 0.050f}, 0.016f);
        m.st = S(metal, M_METAL, 0.48f, 0.0f, 0.90f);
        m.box(vec3{0, 0.033f, 0}, vec3{0.0435f, 0.0035f, 0.0515f});
        m.cyl(vec3{0, 0.054f, 0}, vec3{0, 0.059f, 0}, 0.007f, 0.005f, 8, true);
        std::vector<vec3> pts;
        for (int k = 0; k <= 10; k++) {
            float a = TAU * k / 10.0f;
            pts.push_back(vec3{0.002f, 0.0615f + 0.0145f * std::cos(a), 0.0145f * std::sin(a)});
        }
        m.tube(pts, 0.0026f, 6);
        m.st = S(gem, M_PLAIN, 0.46f, 0.10f, 0.0f);
        m.ball(vec3{0.002f, 0.079f, 0}, vec3{0.0045f, 0.0042f, 0.0042f}, 8, 5);
    };
    auto addTlr = [&](float px, float pz, float yaw) {
        R(px, pz, yaw);
        m.st = S(0x222326, M_METAL, 0.50f, 0.0f, 0.80f);
        m.box(vec3{0, 0.006f, 0}, vec3{0.044f, 0.006f, 0.052f});
        m.st = S(0x1E1C1A, M_CLOTH, 0.86f, 0.0f, 0.0f);
        m.roundBox(vec3{0, 0.064f, 0}, vec3{0.048f, 0.055f, 0.056f}, 0.010f);
        m.st = S(0xC8CCD0, M_METAL, 0.36f, 0.0f, 1.0f);
        m.box(vec3{0, 0.122f, 0}, vec3{0.0495f, 0.0055f, 0.058f});
        m.box(vec3{0, 0.133f, 0}, vec3{0.030f, 0.007f, 0.034f});
        m.st = S(0x12161A, M_PLAIN, 0.08f, 0.0f, 0.0f);
        m.box(vec3{0.0305f, 0.133f, 0}, vec3{0.0015f, 0.0045f, 0.020f});
        m.st = S(0xC8CCD0, M_METAL, 0.36f, 0.0f, 1.0f);
        m.cyl(vec3{-0.018f, 0.1275f, -0.040f}, vec3{-0.018f, 0.145f, -0.040f}, 0.011f, 0.010f, 8, true);
        m.cyl(vec3{-0.018f, 0.1275f, 0.040f}, vec3{-0.018f, 0.140f, 0.040f}, 0.009f, 0.008f, 8, true);
        m.st = S(0x1C1D20, M_METAL, 0.48f, 0.0f, 0.85f);
        m.cyl(vec3{0.046f, 0.091f, 0}, vec3{0.067f, 0.091f, 0}, 0.017f, 0.017f, 12, true);
        m.cyl(vec3{0.046f, 0.043f, 0}, vec3{0.072f, 0.043f, 0}, 0.021f, 0.021f, 12, true);
        m.st = S(0xC8CCD0, M_METAL, 0.36f, 0.0f, 1.0f);
        m.cyl(vec3{0.067f, 0.091f, 0}, vec3{0.070f, 0.091f, 0}, 0.0195f, 0.0195f, 12, true);
        m.cyl(vec3{0.072f, 0.043f, 0}, vec3{0.075f, 0.043f, 0}, 0.0235f, 0.0235f, 12, true);
        m.st = S(0x18242C, M_PLAIN, 0.06f, 0.02f, 0.0f);
        m.cyl(vec3{0.070f, 0.091f, 0}, vec3{0.072f, 0.091f, 0}, 0.0165f, 0.0165f, 12, true);
        m.cyl(vec3{0.075f, 0.043f, 0}, vec3{0.077f, 0.043f, 0}, 0.0205f, 0.0205f, 12, true);
        m.st = S(0xC8CCD0, M_METAL, 0.36f, 0.0f, 1.0f);
        m.cyl(vec3{0.022f, 0.066f, -0.056f}, vec3{0.022f, 0.066f, -0.074f}, 0.013f, 0.011f, 8, true);
        m.box(vec3{-0.005f, 0.082f, -0.059f}, vec3{0.004f, 0.006f, 0.004f});
        m.box(vec3{-0.005f, 0.082f, 0.059f}, vec3{0.004f, 0.006f, 0.004f});
        m.box(vec3{0.0490f, 0.111f, 0.028f}, vec3{0.0015f, 0.007f, 0.011f});
        m.st = S(0x8C1B1B, M_PLAIN, 0.52f, 0.0f, 0.0f);
        m.box(vec3{0.0506f, 0.111f, 0.028f}, vec3{0.0012f, 0.0045f, 0.008f});
        m.st = S(0x1C1D20, M_METAL, 0.48f, 0.0f, 0.85f);
        m.box(vec3{0.050f, 0.074f, -0.034f}, vec3{0.004f, 0.005f, 0.011f});
    };
    auto addRf = [&](float px, float pz, float yaw) {
        R(px, pz, yaw);
        m.st = S(0x6E5328, M_METAL, 0.50f, 0.0f, 0.85f);
        m.box(vec3{0, 0.006f, 0}, vec3{0.036f, 0.006f, 0.064f});
        m.st = S(0x4A2A1A, M_CLOTH, 0.85f, 0.0f, 0.0f);
        m.roundBox(vec3{0, 0.056f, 0}, vec3{0.036f, 0.047f, 0.064f}, 0.009f);
        m.st = S(0xC8CCD0, M_METAL, 0.36f, 0.0f, 1.0f);
        m.box(vec3{0, 0.108f, 0}, vec3{0.038f, 0.006f, 0.066f});
        m.box(vec3{-0.004f, 0.119f, -0.026f}, vec3{0.022f, 0.006f, 0.022f});
        m.st = S(0x12161A, M_PLAIN, 0.08f, 0.0f, 0.0f);
        m.box(vec3{0.0185f, 0.119f, -0.026f}, vec3{0.0015f, 0.004f, 0.014f});
        m.st = S(0xC8CCD0, M_METAL, 0.36f, 0.0f, 1.0f);
        m.cyl(vec3{-0.008f, 0.114f, 0.040f}, vec3{-0.008f, 0.130f, 0.040f}, 0.011f, 0.011f, 8, true);
        m.cyl(vec3{-0.008f, 0.114f, -0.052f}, vec3{-0.008f, 0.124f, -0.052f}, 0.0085f, 0.0085f, 8, true);
        m.cyl(vec3{0.020f, 0.114f, 0.048f}, vec3{0.020f, 0.121f, 0.048f}, 0.005f, 0.005f, 8, true);
        m.st = S(0x1C1D20, M_METAL, 0.48f, 0.0f, 0.85f);
        m.cyl(vec3{0.034f, 0.064f, 0}, vec3{0.058f, 0.064f, 0}, 0.026f, 0.023f, 12, true);
        m.st = S(0xC8CCD0, M_METAL, 0.36f, 0.0f, 1.0f);
        m.cyl(vec3{0.058f, 0.064f, 0}, vec3{0.061f, 0.064f, 0}, 0.024f, 0.024f, 12, true);
        m.st = S(0x18242C, M_PLAIN, 0.06f, 0.02f, 0.0f);
        m.cyl(vec3{0.061f, 0.064f, 0}, vec3{0.063f, 0.064f, 0}, 0.0205f, 0.0205f, 12, true);
        m.st = S(0x12161A, M_PLAIN, 0.08f, 0.0f, 0.0f);
        m.box(vec3{0.0385f, 0.108f, -0.030f}, vec3{0.0018f, 0.004f, 0.010f});
        m.box(vec3{0.0385f, 0.108f, 0.035f}, vec3{0.0018f, 0.0045f, 0.006f});
        m.st = S(0x6E5328, M_METAL, 0.50f, 0.0f, 0.85f);
        m.box(vec3{0.0370f, 0.091f, 0.030f}, vec3{0.0018f, 0.005f, 0.012f});
        m.box(vec3{-0.002f, 0.078f, -0.067f}, vec3{0.004f, 0.006f, 0.004f});
        m.box(vec3{-0.002f, 0.078f, 0.067f}, vec3{0.004f, 0.006f, 0.004f});
    };
    auto addTrumpet = [&](float px, float pz, float yaw) {
        R(px, pz, yaw);
        m.st = S(0x2E1B10, M_WOOD, 0.66f, 0.0f, 0.0f);
        m.box(vec3{0, 0.030f, -0.150f}, vec3{0.028f, 0.030f, 0.014f});
        m.box(vec3{0, 0.026f, 0.135f}, vec3{0.030f, 0.026f, 0.010f});
        m.st = S(0xC49A42, M_METAL, 0.48f, 0.0f, 0.90f);
        m.box(vec3{0, 0.058f, -0.150f}, vec3{0.020f, 0.004f, 0.014f});
        m.box(vec3{0, 0.050f, 0.135f}, vec3{0.022f, 0.004f, 0.010f});
        m.st = S(0xD2A544, M_METAL, 0.47f, 0.0f, 0.92f);
        m.cyl(vec3{0, 0.070f, -0.190f}, vec3{0, 0.070f, 0.085f}, 0.0085f, 0.011f, 10, true);
        m.cyl(vec3{0, 0.070f, -0.215f}, vec3{0, 0.070f, -0.190f}, 0.0095f, 0.0085f, 8, true);
        m.cyl(vec3{0, 0.070f, -0.236f}, vec3{0, 0.070f, -0.215f}, 0.0080f, 0.0060f, 8, true);
        m.cyl(vec3{0, 0.070f, 0.085f}, vec3{0, 0.070f, 0.150f}, 0.012f, 0.020f, 12, true);
        m.cyl(vec3{0, 0.070f, 0.150f}, vec3{0, 0.070f, 0.205f}, 0.020f, 0.058f, 18, true);
        m.cyl(vec3{0, 0.070f, 0.205f}, vec3{0, 0.070f, 0.220f}, 0.058f, 0.0595f, 20, true);
        m.st = S(0x2A1E0E, M_METAL, 0.60f, 0.0f, 0.60f);
        m.cyl(vec3{0, 0.070f, 0.220f}, vec3{0, 0.070f, 0.2215f}, 0.050f, 0.050f, 16, true);
        m.st = S(0xD2A544, M_METAL, 0.47f, 0.0f, 0.92f);
        std::vector<vec3> tp;
        tp.push_back(vec3{0.000f, 0.070f, -0.060f});
        tp.push_back(vec3{0.020f, 0.067f, -0.072f});
        tp.push_back(vec3{0.036f, 0.054f, -0.066f});
        tp.push_back(vec3{0.040f, 0.040f, -0.040f});
        tp.push_back(vec3{0.040f, 0.034f, -0.010f});
        tp.push_back(vec3{0.038f, 0.034f, 0.020f});
        tp.push_back(vec3{0.040f, 0.042f, 0.050f});
        tp.push_back(vec3{0.036f, 0.058f, 0.068f});
        tp.push_back(vec3{0.020f, 0.069f, 0.076f});
        tp.push_back(vec3{0.000f, 0.070f, 0.082f});
        m.tube(tp, 0.009f, 8);
        m.st = S(0xC49A42, M_METAL, 0.50f, 0.0f, 0.90f);
        const float vz[3] = {-0.028f, 0.010f, 0.048f};
        for (int i = 0; i < 3; i++) {
            m.cyl(vec3{0.004f, 0.046f, vz[i]}, vec3{0.004f, 0.106f, vz[i]}, 0.012f, 0.012f, 10, true);
            m.st = S(0xD2A544, M_METAL, 0.47f, 0.0f, 0.92f);
            m.cyl(vec3{0.004f, 0.106f, vz[i]}, vec3{0.004f, 0.110f, vz[i]}, 0.006f, 0.006f, 8, true);
            m.st = S(0xE3D8BE, M_PLAIN, 0.50f, 0.0f, 0.0f);
            m.cyl(vec3{0.004f, 0.110f, vz[i]}, vec3{0.004f, 0.116f, vz[i]}, 0.013f, 0.013f, 10, true);
            m.st = S(0xC49A42, M_METAL, 0.50f, 0.0f, 0.90f);
        }
        m.box(vec3{0.018f, 0.062f, -0.064f}, vec3{0.020f, 0.004f, 0.005f});
        m.box(vec3{0.018f, 0.063f, 0.068f}, vec3{0.020f, 0.004f, 0.004f});
    };
    auto addRevolver = [&](float px, float pz, float yaw) {
        R(px, pz, yaw);
        m.st = S(0x2E1B10, M_WOOD, 0.64f, 0.0f, 0.0f);
        m.box(vec3{0, 0.012f, -0.010f}, vec3{0.019f, 0.012f, 0.085f});
        m.st = S(0xB98F3E, M_METAL, 0.48f, 0.0f, 0.88f);
        m.box(vec3{0.0215f, 0.012f, -0.010f}, vec3{0.003f, 0.007f, 0.035f});
        m.box(vec3{0, 0.033f, -0.010f}, vec3{0.016f, 0.009f, 0.010f});
        m.st = S(0x33363C, M_METAL, 0.46f, 0.0f, 0.85f);
        m.box(vec3{0, 0.072f, 0.005f}, vec3{0.013f, 0.030f, 0.050f});
        m.cyl(vec3{0, 0.077f, 0.008f}, vec3{0, 0.077f, 0.050f}, 0.021f, 0.021f, 14, true);
        m.cyl(vec3{0, 0.091f, 0.050f}, vec3{0, 0.091f, 0.160f}, 0.012f, 0.010f, 12, true);
        m.box(vec3{0, 0.1045f, 0.115f}, vec3{0.0045f, 0.003f, 0.045f});
        m.box(vec3{0, 0.109f, 0.150f}, vec3{0.003f, 0.004f, 0.008f});
        m.box(vec3{0, 0.0785f, 0.1075f}, vec3{0.008f, 0.0065f, 0.0525f});
        m.cyl(vec3{0, 0.069f, 0.055f}, vec3{0, 0.069f, 0.155f}, 0.0045f, 0.0045f, 8, true);
        m.st = S(0x0E0E10, M_METAL, 0.55f, 0.0f, 0.70f);
        m.cyl(vec3{0, 0.091f, 0.160f}, vec3{0, 0.091f, 0.162f}, 0.0055f, 0.0055f, 10, true);
        m.st = S(0x33363C, M_METAL, 0.46f, 0.0f, 0.85f);
        m.box(vec3{0, 0.100f, -0.050f}, vec3{0.005f, 0.010f, 0.008f});
        std::vector<vec3> tg;
        tg.push_back(vec3{0, 0.046f, -0.016f});
        tg.push_back(vec3{0, 0.036f, -0.028f});
        tg.push_back(vec3{0, 0.029f, -0.020f});
        tg.push_back(vec3{0, 0.027f, 0.000f});
        tg.push_back(vec3{0, 0.030f, 0.018f});
        tg.push_back(vec3{0, 0.037f, 0.026f});
        tg.push_back(vec3{0, 0.046f, 0.018f});
        m.tube(tg, 0.0035f, 6);
        m.st = S(0x2A2C31, M_METAL, 0.48f, 0.0f, 0.80f);
        m.box(vec3{0, 0.046f, -0.002f}, vec3{0.0035f, 0.009f, 0.003f});
        const mat4 XR = m.X;
        m.X = XR * mTrans(vec3{0, 0.052f, -0.0625f}) * mQuat(qaxis(vec3{1, 0, 0}, 0.68f));
        m.st = S(0x4C2A17, M_WOOD, 0.58f, 0.0f, 0.0f);
        m.box(vec3{0, 0, 0}, vec3{0.014f, 0.037f, 0.021f});
        m.st = S(0xC49A42, M_METAL, 0.48f, 0.0f, 0.90f);
        m.cyl(vec3{0.014f, 0.004f, 0}, vec3{0.0175f, 0.004f, 0}, 0.007f, 0.007f, 8, true);
        m.X = XR;
    };
    auto addTag = [&](float px, float pz, float yaw) {
        R(px, pz, yaw);
        m.st = S(0xB98F3E, M_METAL, 0.50f, 0.0f, 0.85f);
        m.box(vec3{0, 0.004f, 0}, vec3{0.018f, 0.004f, 0.020f});
        m.box(vec3{0, 0.008f, 0}, vec3{0.004f, 0.004f, 0.018f});
        const mat4 XT = m.X;
        m.X = XT * mTrans(vec3{-0.002f, 0.010f, 0}) * mQuat(qaxis(vec3{0, 0, 1}, 0.22f));
        m.st = S(0xE7DEC8, M_PLAIN, 0.85f, 0.0f, 0.0f);
        m.box(vec3{0, 0.024f, 0}, vec3{0.0012f, 0.024f, 0.016f});
        m.st = S(0x8C1B1B, M_PLAIN, 0.55f, 0.0f, 0.0f);
        m.box(vec3{0.0017f, 0.030f, 0}, vec3{0.0005f, 0.0025f, 0.012f});
        m.st = S(0x2A2622, M_PLAIN, 0.70f, 0.0f, 0.0f);
        m.box(vec3{0.0017f, 0.016f, 0}, vec3{0.0005f, 0.0012f, 0.011f});
        m.box(vec3{0.0017f, 0.021f, 0}, vec3{0.0005f, 0.0012f, 0.009f});
        m.X = XT;
    };
    addWatch(0.155f, -0.740f, -0.35f + r.r(-0.06f, 0.06f), 0xEFE4C8, 0x2A1B12);
    addWatch(0.160f, -0.130f, 0.25f + r.r(-0.06f, 0.06f), 0xF0E8D2, 0x3A2216);
    addWatch(0.155f, 0.370f, -0.20f + r.r(-0.06f, 0.06f), 0xE8DEC2, 0x231710);
    addRing(0.165f, -0.430f, 0.18f + r.r(-0.10f, 0.10f), 0x6B1C2B, 0xD2A544, 0xDCE6EE);
    addRing(0.165f, 0.100f, -0.20f + r.r(-0.10f, 0.10f), 0x263A52, 0xC8CCD0, 0x8A1C2A);
    addRing(0.150f, 0.630f, -0.15f + r.r(-0.10f, 0.10f), 0x1F3B2E, 0xC07A52, 0x1C4E6A);
    addTlr(-0.060f, -0.640f, -0.22f);
    addRf(-0.045f, 0.470f, 0.20f);
    addTrumpet(-0.125f, -0.285f, 0.06f);
    addRevolver(0.020f, 0.170f, 0.12f);
    addTag(0.195f, -0.585f, -0.25f + r.r(-0.10f, 0.10f));
    addTag(0.198f, -0.315f, 0.30f + r.r(-0.10f, 0.10f));
    addTag(0.045f, -0.315f, 0.20f + r.r(-0.10f, 0.10f));
    addTag(0.170f, 0.205f, -0.15f + r.r(-0.10f, 0.10f));
    addTag(0.195f, 0.515f, 0.20f + r.r(-0.10f, 0.10f));
    m.X = X0;
}
static void dsJukebox(MB &m) {
  if (NightMesh::append<grid_placed_dsJukebox>(m, 123u)) return;
    const mat4 X0 = m.X;
    m.X = X0;
    Rng rng(123);

    m.st = S(0x6B3B1E, M_WOOD, 0.75f);
    m.box(vec3{-0.0235f, 0.555f, 0.0f}, vec3{0.3015f, 0.405f, 0.39f});

    float px[4] = {-0.239f, -0.094f, 0.051f, 0.196f};
    for (int i = 0; i < 4; ++i) {
        float f = 0.82f + 0.12f * (float)i + rng.r(-0.02f, 0.02f);
        int cr = (int)(112.0f * f);
        int cg = (int)(62.0f * f);
        int cb = (int)(30.0f * f);
        int wc = (cr << 16) | (cg << 8) | cb;
        m.st = S(wc, M_WOOD, 0.74f);
        for (int s = -1; s <= 1; s += 2) {
            m.box(vec3{px[i], 0.565f, 0.395f * (float)s}, vec3{0.071f, 0.375f, 0.008f});
        }
    }

    m.st = S(0x5E351B, M_WOOD, 0.72f);
    for (int s = -1; s <= 1; s += 2) {
        m.cyl(vec3{0.272f, 0.15f, 0.372f * (float)s}, vec3{0.272f, 0.962f, 0.372f * (float)s}, 0.026f, 0.024f, 14);
    }
    m.st = S(0xD8DDE3, M_METAL, 0.16f, 0.0f, 1.0f);
    for (int s = -1; s <= 1; s += 2) {
        m.cyl(vec3{0.272f, 0.19f, 0.372f * (float)s}, vec3{0.272f, 0.212f, 0.372f * (float)s}, 0.029f, 0.029f, 14);
    }

    m.st = S(0x4C2A15, M_WOOD, 0.8f);
    m.roundBox(vec3{-0.002f, 0.105f, 0.0f}, vec3{0.323f, 0.045f, 0.405f}, 0.014f);
    m.st = S(0xD8DDE3, M_METAL, 0.16f, 0.0f, 1.0f);
    m.box(vec3{-0.0005f, 0.078f, 0.0f}, vec3{0.3235f, 0.011f, 0.407f});
    m.box(vec3{-0.0005f, 0.147f, 0.0f}, vec3{0.3235f, 0.007f, 0.407f});

    m.st = S(0x151515, M_RUBBER, 0.9f);
    for (int ix = -1; ix <= 1; ix += 2) {
        for (int iz = -1; iz <= 1; iz += 2) {
            m.cyl(vec3{0.245f * (float)ix, 0.0f, 0.335f * (float)iz}, vec3{0.245f * (float)ix, 0.016f, 0.335f * (float)iz}, 0.038f, 0.038f, 12);
        }
    }
    m.st = S(0xD8DDE3, M_METAL, 0.17f, 0.0f, 1.0f);
    for (int ix = -1; ix <= 1; ix += 2) {
        for (int iz = -1; iz <= 1; iz += 2) {
            m.cyl(vec3{0.245f * (float)ix, 0.014f, 0.335f * (float)iz}, vec3{0.245f * (float)ix, 0.061f, 0.335f * (float)iz}, 0.034f, 0.028f, 12);
        }
    }

    m.st = S(0x261C18, M_CLOTH, 0.95f);
    m.box(vec3{0.282f, 0.515f, 0.0f}, vec3{0.006f, 0.31f, 0.31f});
    m.st = S(0xD8DDE3, M_METAL, 0.16f, 0.0f, 1.0f);
    m.box(vec3{0.291f, 0.205f, 0.0f}, vec3{0.014f, 0.018f, 0.343f});
    m.box(vec3{0.291f, 0.825f, 0.0f}, vec3{0.014f, 0.018f, 0.343f});
    m.box(vec3{0.291f, 0.515f, 0.325f}, vec3{0.014f, 0.32f, 0.018f});
    m.box(vec3{0.291f, 0.515f, -0.325f}, vec3{0.014f, 0.32f, 0.018f});
    for (int i = 0; i < 11; ++i) {
        float z = -0.25f + 0.05f * (float)i;
        m.cyl(vec3{0.299f, 0.215f, z}, vec3{0.299f, 0.815f, z}, 0.010f, 0.010f, 8);
    }
    m.cyl(vec3{0.311f, 0.435f, -0.318f}, vec3{0.311f, 0.435f, 0.318f}, 0.008f, 0.008f, 8);
    m.cyl(vec3{0.311f, 0.595f, -0.318f}, vec3{0.311f, 0.595f, 0.318f}, 0.008f, 0.008f, 8);
    m.cyl(vec3{0.2875f, 0.515f, 0.0f}, vec3{0.318f, 0.515f, 0.0f}, 0.078f, 0.078f, 20);
    m.st = S(0x8E241A, M_CARPAINT, 0.45f);
    m.cyl(vec3{0.3175f, 0.515f, 0.0f}, vec3{0.322f, 0.515f, 0.0f}, 0.049f, 0.049f, 18);
    m.st = S(0xD8DDE3, M_METAL, 0.16f, 0.0f, 1.0f);
    m.cyl(vec3{0.320f, 0.515f, 0.0f}, vec3{0.3245f, 0.515f, 0.0f}, 0.016f, 0.016f, 12);

    m.st = S(0xD8DDE3, M_METAL, 0.16f, 0.0f, 1.0f);
    m.box(vec3{0.288f, 0.8855f, 0.0f}, vec3{0.012f, 0.0425f, 0.342f});
    int keyCols[10] = {0xC93024, 0xE8D9B8, 0x2BA6A0, 0xE1A22A, 0xE8D9B8, 0xC93024, 0x2BA6A0, 0xE1A22A, 0xE8D9B8, 0xC93024};
    for (int i = 0; i < 10; ++i) {
        float z = -0.252f + 0.056f * (float)i;
        m.st = S(0x17181B, M_RUBBER, 0.8f);
        m.box(vec3{0.301f, 0.879f, z}, vec3{0.004f, 0.021f, 0.024f});
        m.st = S(keyCols[i], M_PLAIN, 0.45f);
        m.roundBox(vec3{0.307f, 0.879f, z}, vec3{0.0065f, 0.017f, 0.021f}, 0.004f);
        m.st = S(0xF1E8D2, M_PLAIN, 0.55f);
        m.box(vec3{0.302f, 0.911f, z}, vec3{0.004f, 0.0055f, 0.018f});
    }
    m.st = S(0xD8DDE3, M_METAL, 0.16f, 0.0f, 1.0f);
    m.box(vec3{0.303f, 0.886f, 0.308f}, vec3{0.008f, 0.026f, 0.018f});
    m.st = S(0x121214, M_RUBBER, 0.8f);
    m.box(vec3{0.3105f, 0.886f, 0.308f}, vec3{0.003f, 0.013f, 0.003f});
    m.st = S(0xD8DDE3, M_METAL, 0.16f, 0.0f, 1.0f);
    m.cyl(vec3{0.298f, 0.886f, -0.308f}, vec3{0.316f, 0.886f, -0.308f}, 0.014f, 0.014f, 12);
    m.st = S(0x1B1B1F, M_RUBBER, 0.8f);
    m.cyl(vec3{0.315f, 0.886f, -0.308f}, vec3{0.3205f, 0.886f, -0.308f}, 0.0075f, 0.0075f, 10);

    m.st = S(0xD8DDE3, M_METAL, 0.16f, 0.0f, 1.0f);
    m.box(vec3{0.288f, 0.944f, 0.0f}, vec3{0.012f, 0.016f, 0.342f});
    m.box(vec3{0.2885f, 0.966f, 0.0f}, vec3{0.0125f, 0.008f, 0.338f});
    for (int i = 0; i < 5; ++i) {
        float z = -0.26f + 0.13f * (float)i;
        m.cyl(vec3{0.298f, 0.944f, z}, vec3{0.3025f, 0.944f, z}, 0.004f, 0.004f, 6);
    }
    for (int i = 0; i < 7; ++i) {
        float z = -0.30f + 0.10f * (float)i;
        float y = 0.078f + rng.r(-0.003f, 0.003f);
        m.cyl(vec3{0.321f, y, z}, vec3{0.3245f, y, z}, 0.0045f, 0.0045f, 6);
    }

    m.st = S(0x703F21, M_WOOD, 0.72f);
    m.cyl(vec3{-0.3245f, 1.075f, 0.0f}, vec3{0.26f, 1.075f, 0.0f}, 0.395f, 0.395f, 40);
    m.st = S(0x1A1618, M_CLOTH, 0.95f);
    m.cyl(vec3{0.254f, 1.075f, 0.0f}, vec3{0.272f, 1.075f, 0.0f}, 0.335f, 0.335f, 36);

    float rz[3] = {-0.215f, 0.0f, 0.215f};
    float ry[3] = {1.105f, 1.17f, 1.105f};
    int labelCols[3] = {0xCB3A2E, 0xE4AE36, 0x2DA7A4};
    for (int i = 0; i < 3; ++i) {
        float y = ry[i], z = rz[i];
        m.st = S(0x0D0D10, M_PLAIN, 0.45f);
        m.cyl(vec3{0.271f, y, z}, vec3{0.282f, y, z}, 0.10f, 0.10f, 30);
        m.st = S(labelCols[i], M_PLAIN, 0.65f);
        m.cyl(vec3{0.2815f, y, z}, vec3{0.2855f, y, z}, 0.036f, 0.036f, 16);
        m.st = S(0xF2E6C8, M_PLAIN, 0.55f);
        m.cyl(vec3{0.285f, y, z}, vec3{0.287f, y, z}, 0.013f, 0.013f, 12);
        float a = rng.r(0.0f, TAU);
        float dy = std::sin(a) * 0.024f;
        float dz = std::cos(a) * 0.024f;
        m.st = S(0x241C1A, M_PLAIN, 0.6f);
        m.cyl(vec3{0.284f, y + dy, z + dz}, vec3{0.288f, y + dy, z + dz}, 0.0045f, 0.0045f, 8);
        m.st = S(0xD8DDE3, M_METAL, 0.16f, 0.0f, 1.0f);
        m.cyl(vec3{0.268f, y, z}, vec3{0.294f, y, z}, 0.0065f, 0.0065f, 10);
    }

    std::vector<vec3> pts;
    pts.reserve(25);
    for (int i = 0; i <= 16; ++i) {
        float a = PI * (float)i / 16.0f;
        pts.push_back(vec3{0.278f, 1.075f + 0.333f * std::sin(a), 0.333f * std::cos(a)});
    }
    m.st = S(0xD8DDE3, M_METAL, 0.16f, 0.0f, 1.0f);
    m.tube(pts, 0.012f, 8);
    pts.clear();
    for (int i = 0; i <= 24; ++i) {
        float a = PI * (float)i / 24.0f;
        pts.push_back(vec3{0.280f, 1.075f + 0.3835f * std::sin(a), 0.3835f * std::cos(a)});
    }
    m.tube(pts, 0.022f, 10);

    int tubeCols[5] = {0xD93426, 0xE8A021, 0x36C8C2, 0xE8A021, 0xD93426};
    for (int k = 0; k < 5; ++k) {
        pts.clear();
        float a0 = (1.5f + 36.0f * (float)k) * (PI / 180.0f);
        float da = (33.0f / 4.0f) * (PI / 180.0f);
        for (int j = 0; j < 5; ++j) {
            float a = a0 + da * (float)j;
            pts.push_back(vec3{0.307f, 1.075f + 0.4085f * std::sin(a), 0.4085f * std::cos(a)});
        }
        m.st = S(tubeCols[k], M_PLAIN, 0.45f, 0.8f);
        m.tube(pts, 0.016f, 10);
    }

    m.st = S(0xD8DDE3, M_METAL, 0.16f, 0.0f, 1.0f);
    m.cyl(vec3{0.270f, 1.355f, 0.0f}, vec3{0.281f, 1.355f, 0.0f}, 0.032f, 0.032f, 16);
    m.st = S(0xA42A1E, M_CARPAINT, 0.45f);
    m.cyl(vec3{0.2805f, 1.355f, 0.0f}, vec3{0.284f, 1.355f, 0.0f}, 0.019f, 0.019f, 12);
    m.st = S(0xD8DDE3, M_METAL, 0.16f, 0.0f, 1.0f);
    m.cyl(vec3{0.2835f, 1.355f, 0.0f}, vec3{0.286f, 1.355f, 0.0f}, 0.006f, 0.006f, 8);

    m.X = X0;
}
static void dsVending(MB &m) {
  if (NightMesh::append<grid_placed_dsVending>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(0x5EED17);

    for (int ix = 0; ix < 2; ++ix) {
        for (int iz = 0; iz < 2; ++iz) {
            float fx = ix ? 0.30f : -0.30f;
            float fz = iz ? 0.36f : -0.36f;
            m.st = S(0x18181A, M_RUBBER, 0.85f, 0.0f, 0.0f);
            m.cyl(vec3{fx, 0.0f, fz}, vec3{fx, 0.05f, fz}, 0.035f, 0.035f, 10, true);
            m.st = S(0x9A9EA2, M_METAL, 0.45f, 0.0f, 0.9f);
            m.cyl(vec3{fx, 0.05f, fz}, vec3{fx, 0.06f, fz}, 0.042f, 0.042f, 10, true);
        }
    }

    m.st = S(0x1E2024, M_METAL, 0.5f, 0.0f, 0.7f);
    m.box(vec3{-0.005f, 0.095f, 0.0f}, vec3{0.385f, 0.035f, 0.47f});
    m.st = S(0x26282C, M_METAL, 0.5f, 0.0f, 0.7f);
    m.box(vec3{0.389f, 0.095f, 0.0f}, vec3{0.009f, 0.035f, 0.47f});
    m.st = S(0x0C0C0E, M_PLAIN, 0.7f, 0.0f, 0.0f);
    for (int i = 0; i < 4; ++i) {
        m.box(vec3{0.3985f, 0.095f, -0.30f + i * 0.20f}, vec3{0.0008f, 0.012f, 0.06f});
    }

    m.st = S(0xB0201C, M_CARPAINT, 0.55f, 0.0f, 0.15f);
    m.box(vec3{-0.005f, 0.975f, 0.0f}, vec3{0.387f, 0.845f, 0.472f});
    m.st = S(0x8A1612, M_CARPAINT, 0.55f, 0.0f, 0.2f);
    m.roundBox(vec3{0.0f, 1.835f, 0.0f}, vec3{0.398f, 0.015f, 0.475f}, 0.008f);
    m.st = S(0xC8CCD0, M_METAL, 0.25f, 0.0f, 1.0f);
    m.box(vec3{0.397f, 1.81f, 0.0f}, vec3{0.003f, 0.01f, 0.47f});

    m.st = S(0xA81E1A, M_CARPAINT, 0.55f, 0.0f, 0.15f);
    m.box(vec3{0.389f, 0.185f, 0.0f}, vec3{0.007f, 0.035f, 0.466f});
    m.box(vec3{0.389f, 0.77f, 0.0f}, vec3{0.007f, 0.33f, 0.466f});
    m.box(vec3{0.389f, 1.76f, 0.0f}, vec3{0.007f, 0.04f, 0.466f});
    m.box(vec3{0.389f, 0.33f, -0.373f}, vec3{0.007f, 0.11f, 0.093f});
    m.box(vec3{0.389f, 0.33f, 0.373f}, vec3{0.007f, 0.11f, 0.093f});
    m.box(vec3{0.389f, 1.41f, -0.428f}, vec3{0.007f, 0.31f, 0.038f});
    m.box(vec3{0.389f, 1.41f, 0.428f}, vec3{0.007f, 0.31f, 0.038f});
    m.st = S(0x141416, M_PLAIN, 0.7f, 0.0f, 0.0f);
    m.box(vec3{0.389f, 0.975f, -0.467f}, vec3{0.007f, 0.825f, 0.001f});
    m.box(vec3{0.389f, 0.975f, 0.467f}, vec3{0.007f, 0.825f, 0.001f});

    m.st = S(0xFFF0D0, M_PLAIN, 0.5f, 0.6f, 0.0f);
    m.box(vec3{0.388f, 1.41f, 0.0f}, vec3{0.002f, 0.31f, 0.39f});
    m.st = S(0x1A1C20, M_METAL, 0.5f, 0.0f, 0.7f);
    m.box(vec3{0.393f, 1.7175f, 0.0f}, vec3{0.003f, 0.0025f, 0.39f});
    m.box(vec3{0.393f, 1.1025f, 0.0f}, vec3{0.003f, 0.0025f, 0.39f});
    m.box(vec3{0.393f, 1.41f, -0.3875f}, vec3{0.003f, 0.31f, 0.0025f});
    m.box(vec3{0.393f, 1.41f, 0.3875f}, vec3{0.003f, 0.31f, 0.0025f});
    m.st = S(0x1E2024, M_METAL, 0.45f, 0.0f, 0.8f);
    m.box(vec3{0.397f, 1.7325f, 0.0f}, vec3{0.001f, 0.0125f, 0.415f});
    m.box(vec3{0.397f, 1.0875f, 0.0f}, vec3{0.001f, 0.0125f, 0.415f});
    m.box(vec3{0.397f, 1.41f, -0.4025f}, vec3{0.001f, 0.31f, 0.0125f});
    m.box(vec3{0.397f, 1.41f, 0.4025f}, vec3{0.001f, 0.31f, 0.0125f});
    m.st = S(0x2A2C30, M_METAL, 0.5f, 0.0f, 0.7f);
    for (int i = 0; i < 3; ++i) {
        m.box(vec3{0.3935f, 1.16f + i * 0.20f, 0.0f}, vec3{0.0035f, 0.006f, 0.38f});
    }
    const int cols[3][5] = {
        {0xD02820, 0xE87818, 0xE8C020, 0x38A040, 0x2868C0},
        {0x2868C0, 0x8038A0, 0xD02820, 0xE87818, 0x38A040},
        {0xE8C020, 0xD02820, 0x2868C0, 0x8038A0, 0xE87818}
    };
    for (int row = 0; row < 3; ++row) {
        float base = 1.166f + row * 0.20f;
        for (int i = 0; i < 5; ++i) {
            float z = -0.28f + i * 0.14f;
            m.st = S(cols[row][i], M_PLAIN, 0.5f, 0.0f, 0.1f);
            m.box(vec3{0.3945f, base + 0.055f, z}, vec3{0.0025f, 0.055f, 0.042f});
            m.st = S(0xE8E4D8, M_PLAIN, 0.55f, 0.0f, 0.0f);
            m.box(vec3{0.39725f, base + 0.055f, z}, vec3{0.00075f, 0.028f, 0.036f});
            m.st = S(0xB8BCC0, M_METAL, 0.45f, 0.0f, 0.8f);
            m.box(vec3{0.3945f, base + 0.114f, z}, vec3{0.0025f, 0.004f, 0.042f});
        }
    }

    m.st = S(0x0C0C0E, M_PLAIN, 0.7f, 0.0f, 0.0f);
    m.box(vec3{0.343f, 0.33f, 0.0f}, vec3{0.003f, 0.11f, 0.28f});
    m.st = S(0x141416, M_PLAIN, 0.65f, 0.0f, 0.0f);
    m.box(vec3{0.371f, 0.33f, -0.2825f}, vec3{0.025f, 0.11f, 0.0025f});
    m.box(vec3{0.371f, 0.33f, 0.2825f}, vec3{0.025f, 0.11f, 0.0025f});
    m.box(vec3{0.371f, 0.4375f, 0.0f}, vec3{0.025f, 0.0025f, 0.28f});
    m.box(vec3{0.371f, 0.2225f, 0.0f}, vec3{0.025f, 0.0025f, 0.28f});
    m.st = S(0x2A2C30, M_METAL, 0.5f, 0.0f, 0.7f);
    m.box(vec3{0.371f, 0.23f, 0.0f}, vec3{0.025f, 0.005f, 0.27f});
    m.st = S(0xC02820, M_METAL, 0.45f, 0.0f, 0.6f);
    m.cyl(vec3{0.370f, 0.259f, -0.12f}, vec3{0.370f, 0.259f, 0.02f}, 0.024f, 0.024f, 12, true);
    m.st = S(0xE8E4D8, M_PLAIN, 0.55f, 0.0f, 0.0f);
    m.cyl(vec3{0.370f, 0.259f, -0.08f}, vec3{0.370f, 0.259f, -0.02f}, 0.025f, 0.025f, 12, true);
    m.st = S(0x1A1E22, M_GRIP, 0.5f, 0.0f, 0.2f);
    m.X = X0 * mTrans(vec3{0.386f, 0.44f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, 0.10f)) * mTrans(vec3{0.0f, -0.04f, 0.0f});
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.002f, 0.04f, 0.26f});
    m.st = S(0xB0B4B8, M_METAL, 0.45f, 0.0f, 0.9f);
    m.box(vec3{0.003f, -0.03f, 0.0f}, vec3{0.003f, 0.005f, 0.18f});
    m.X = X0;
    m.st = S(0x1E2024, M_METAL, 0.45f, 0.0f, 0.8f);
    m.box(vec3{0.397f, 0.4525f, 0.0f}, vec3{0.001f, 0.0125f, 0.305f});
    m.box(vec3{0.397f, 0.2075f, 0.0f}, vec3{0.001f, 0.0125f, 0.305f});
    m.box(vec3{0.397f, 0.33f, -0.2925f}, vec3{0.001f, 0.11f, 0.0125f});
    m.box(vec3{0.397f, 0.33f, 0.2925f}, vec3{0.001f, 0.11f, 0.0125f});

    m.st = S(0x1A1C20, M_METAL, 0.5f, 0.0f, 0.6f);
    m.box(vec3{0.397f, 0.98f, 0.0f}, vec3{0.001f, 0.07f, 0.41f});
    m.st = S(0x0A1014, M_PLAIN, 0.2f, 0.0f, 0.1f);
    m.box(vec3{0.3985f, 1.02f, 0.0f}, vec3{0.0005f, 0.02f, 0.11f});
    m.st = S(0x30FF70, M_PLAIN, 0.5f, 0.6f, 0.0f);
    for (int i = 0; i < 3; ++i) {
        m.box(vec3{0.3995f, 1.02f, -0.06f + i * 0.06f}, vec3{0.0005f, 0.012f, 0.018f});
    }
    const int bcol[8] = {0xE6E2D8, 0xE6E2D8, 0xE6E2D8, 0xE6E2D8, 0xE6E2D8, 0xE6E2D8, 0x30C040, 0xD03028};
    for (int i = 0; i < 8; ++i) {
        float z = -0.35f + i * 0.10f;
        m.st = S(0x101012, M_PLAIN, 0.55f, 0.0f, 0.0f);
        m.cyl(vec3{0.398f, 0.955f, z}, vec3{0.3995f, 0.955f, z}, 0.022f, 0.022f, 10, true);
        m.st = S(bcol[i], M_PLAIN, 0.5f, 0.05f, 0.0f);
        m.cyl(vec3{0.398f, 0.955f, z}, vec3{0.400f, 0.955f, z}, 0.016f, 0.016f, 10, true);
        m.st = S(0xD8D4C8, M_PLAIN, 0.6f, 0.0f, 0.0f);
        m.box(vec3{0.39825f, 0.916f, z}, vec3{0.00025f, 0.004f, 0.025f});
    }

    m.st = S(0xB4B8BC, M_METAL, 0.45f, 0.0f, 0.9f);
    m.box(vec3{0.397f, 0.79f, 0.30f}, vec3{0.001f, 0.09f, 0.08f});
    m.st = S(0x18181A, M_PLAIN, 0.5f, 0.0f, 0.5f);
    m.box(vec3{0.39875f, 0.83f, 0.26f}, vec3{0.00075f, 0.04f, 0.03f});
    m.st = S(0x080808, M_PLAIN, 0.65f, 0.0f, 0.0f);
    m.box(vec3{0.39975f, 0.83f, 0.26f}, vec3{0.00025f, 0.005f, 0.02f});
    m.st = S(0x30FF60, M_PLAIN, 0.5f, 0.6f, 0.0f);
    m.box(vec3{0.39975f, 0.858f, 0.26f}, vec3{0.00025f, 0.003f, 0.006f});
    m.st = S(0x18181A, M_PLAIN, 0.5f, 0.0f, 0.5f);
    m.box(vec3{0.39875f, 0.83f, 0.34f}, vec3{0.00075f, 0.04f, 0.03f});
    m.st = S(0x080808, M_PLAIN, 0.65f, 0.0f, 0.0f);
    m.box(vec3{0.39975f, 0.83f, 0.34f}, vec3{0.00025f, 0.01f, 0.002f});
    m.st = S(0x101012, M_PLAIN, 0.55f, 0.0f, 0.0f);
    m.cyl(vec3{0.398f, 0.735f, 0.30f}, vec3{0.3995f, 0.735f, 0.30f}, 0.020f, 0.020f, 10, true);
    m.st = S(0xC02820, M_PLAIN, 0.5f, 0.0f, 0.0f);
    m.cyl(vec3{0.398f, 0.735f, 0.30f}, vec3{0.400f, 0.735f, 0.30f}, 0.014f, 0.014f, 10, true);
    m.st = S(0x1E2024, M_METAL, 0.45f, 0.0f, 0.8f);
    m.box(vec3{0.398f, 0.674f, 0.30f}, vec3{0.002f, 0.006f, 0.06f});
    m.box(vec3{0.398f, 0.626f, 0.30f}, vec3{0.002f, 0.006f, 0.06f});
    m.box(vec3{0.398f, 0.65f, 0.246f}, vec3{0.002f, 0.018f, 0.006f});
    m.box(vec3{0.398f, 0.65f, 0.354f}, vec3{0.002f, 0.018f, 0.006f});
    m.st = S(0x080808, M_PLAIN, 0.7f, 0.0f, 0.0f);
    m.box(vec3{0.3965f, 0.65f, 0.30f}, vec3{0.0005f, 0.018f, 0.048f});
    m.st = S(0x8A8E92, M_METAL, 0.45f, 0.0f, 0.8f);
    m.box(vec3{0.39775f, 0.659f, 0.30f}, vec3{0.00075f, 0.009f, 0.045f});

    m.st = S(0xE8E0CC, M_CARPAINT, 0.55f, 0.0f, 0.0f);
    m.box(vec3{0.397f, 0.54f, 0.0f}, vec3{0.001f, 0.04f, 0.44f});
    m.st = S(0x7A1410, M_CARPAINT, 0.55f, 0.0f, 0.0f);
    m.box(vec3{0.39825f, 0.5085f, 0.0f}, vec3{0.00025f, 0.0035f, 0.44f});
    m.box(vec3{0.39825f, 0.5715f, 0.0f}, vec3{0.00025f, 0.0035f, 0.44f});
    m.st = S(0x101012, M_PLAIN, 0.65f, 0.0f, 0.0f);
    m.box(vec3{0.39675f, 0.72f, 0.44f}, vec3{0.00075f, 0.12f, 0.015f});
    m.st = S(0xC0C4C8, M_METAL, 0.25f, 0.0f, 1.0f);
    m.cyl(vec3{0.396f, 0.88f, 0.44f}, vec3{0.3995f, 0.88f, 0.44f}, 0.014f, 0.014f, 10, true);
    m.st = S(0x080808, M_PLAIN, 0.65f, 0.0f, 0.0f);
    m.box(vec3{0.39975f, 0.88f, 0.44f}, vec3{0.00025f, 0.008f, 0.003f});
    m.st = S(0x8A8E92, M_METAL, 0.45f, 0.0f, 0.8f);
    for (int i = 0; i < 3; ++i) {
        m.box(vec3{0.393f, 0.30f + i * 0.65f, -0.465f}, vec3{0.005f, 0.03f, 0.005f});
    }
    m.st = S(0xC8CCD0, M_METAL, 0.25f, 0.0f, 1.0f);
    m.box(vec3{0.397f, 1.775f, 0.0f}, vec3{0.001f, 0.012f, 0.28f});

    m.st = S(0x0E0E10, M_PLAIN, 0.7f, 0.0f, 0.0f);
    m.box(vec3{-0.394f, 0.625f, 0.0f}, vec3{0.002f, 0.325f, 0.36f});
    m.st = S(0x222428, M_METAL, 0.5f, 0.0f, 0.7f);
    m.box(vec3{-0.398f, 0.96f, 0.0f}, vec3{0.002f, 0.01f, 0.38f});
    m.box(vec3{-0.398f, 0.29f, 0.0f}, vec3{0.002f, 0.01f, 0.38f});
    m.box(vec3{-0.398f, 0.625f, -0.37f}, vec3{0.002f, 0.325f, 0.01f});
    m.box(vec3{-0.398f, 0.625f, 0.37f}, vec3{0.002f, 0.325f, 0.01f});
    m.st = S(0x2E3034, M_METAL, 0.5f, 0.0f, 0.7f);
    for (int i = 0; i < 9; ++i) {
        m.box(vec3{-0.398f, 0.34f + i * 0.07f, 0.0f}, vec3{0.002f, 0.008f, 0.35f});
    }
    m.st = S(0x0E0E10, M_PLAIN, 0.7f, 0.0f, 0.0f);
    m.box(vec3{-0.394f, 1.40f, 0.0f}, vec3{0.002f, 0.20f, 0.30f});
    m.st = S(0x222428, M_METAL, 0.5f, 0.0f, 0.7f);
    m.box(vec3{-0.398f, 1.61f, 0.0f}, vec3{0.002f, 0.01f, 0.32f});
    m.box(vec3{-0.398f, 1.19f, 0.0f}, vec3{0.002f, 0.01f, 0.32f});
    m.box(vec3{-0.398f, 1.40f, -0.31f}, vec3{0.002f, 0.20f, 0.01f});
    m.box(vec3{-0.398f, 1.40f, 0.31f}, vec3{0.002f, 0.20f, 0.01f});
    m.st = S(0x2E3034, M_METAL, 0.5f, 0.0f, 0.7f);
    for (int i = 0; i < 6; ++i) {
        m.box(vec3{-0.398f, 1.24f + i * 0.06f, 0.0f}, vec3{0.002f, 0.007f, 0.29f});
    }
    m.st = S(0x18181A, M_PLAIN, 0.6f, 0.0f, 0.0f);
    m.box(vec3{-0.396f, 0.18f, -0.30f}, vec3{0.004f, 0.04f, 0.04f});
    m.st = S(0x101012, M_RUBBER, 0.8f, 0.0f, 0.0f);
    m.tube(std::vector<vec3>{vec3{-0.396f, 0.16f, -0.30f}, vec3{-0.396f, 0.04f, -0.30f}, vec3{-0.396f, 0.004f, -0.24f}, vec3{-0.396f, 0.004f, -0.12f}}, 0.004f, 6);

    m.st = S(0x2E3034, M_METAL, 0.5f, 0.0f, 0.7f);
    for (int i = 0; i < 6; ++i) {
        m.box(vec3{-0.20f, 1.30f + i * 0.06f, 0.473f}, vec3{0.10f, 0.007f, 0.001f});
    }
    m.st = S(0xB0B4B8, M_METAL, 0.45f, 0.0f, 0.9f);
    m.box(vec3{-0.15f, 0.875f, -0.473f}, vec3{0.10f, 0.075f, 0.001f});

    auto rivet = [&](float y, float z) {
        m.st = S(0xB8BCC0, M_METAL, 0.45f, 0.0f, 0.9f);
        m.cyl(vec3{0.398f, y, z}, vec3{0.400f, y, z}, 0.006f, 0.005f, 6, true);
    };
    rivet(1.7325f, -0.4025f); rivet(1.7325f, 0.4025f);
    rivet(1.0875f, -0.4025f); rivet(1.0875f, 0.4025f);
    rivet(0.4525f, -0.2925f); rivet(0.4525f, 0.2925f);
    rivet(0.2075f, -0.2925f); rivet(0.2075f, 0.2925f);
    rivet(0.712f, 0.232f); rivet(0.712f, 0.368f);
    rivet(0.92f, -0.40f); rivet(0.92f, 0.40f);
    rivet(1.04f, -0.40f); rivet(1.04f, 0.40f);

    auto scratchSide = [&](float z, float x, float y, float len, float ang, int col, bool metal) {
        m.st = metal ? S(col, M_METAL, 0.45f, 0.0f, 0.8f) : S(col, M_CARPAINT, 0.5f, 0.0f, 0.3f);
        m.X = X0 * mTrans(vec3{x, y, z}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, ang));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{len * 0.5f, 0.0015f, 0.0008f});
    };
    auto scratchFront = [&](float x, float y, float z, float len, float ang, int col, bool metal) {
        m.st = metal ? S(col, M_METAL, 0.45f, 0.0f, 0.8f) : S(col, M_CARPAINT, 0.5f, 0.0f, 0.3f);
        m.X = X0 * mTrans(vec3{x, y, z}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, ang));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0008f, 0.0015f, len * 0.5f});
    };
    const int scCols[3] = {0xD45A50, 0x6E120E, 0x9A9EA2};
    for (int i = 0; i < 6; ++i) {
        float x = rng.r(-0.34f, 0.30f), len = rng.r(0.03f, 0.10f), ang = rng.r(-0.6f, 0.6f);
        float y = (i < 3) ? rng.r(0.20f, 0.72f) : rng.r(1.02f, 1.68f);
        int ci = rng.i(3);
        scratchSide(-0.4724f, x, y, len, ang, scCols[ci], ci == 2);
    }
    for (int i = 0; i < 6; ++i) {
        float x = rng.r(-0.34f, 0.30f), y = rng.r(0.20f, 1.20f), len = rng.r(0.03f, 0.10f), ang = rng.r(-0.6f, 0.6f);
        int ci = rng.i(3);
        scratchSide(0.4724f, x, y, len, ang, scCols[ci], ci == 2);
    }
    for (int i = 0; i < 2; ++i) {
        float z = rng.r(-0.42f, 0.42f), y = rng.r(0.17f, 0.175f), len = rng.r(0.03f, 0.04f), ang = rng.r(-0.2f, 0.2f);
        int ci = rng.i(3);
        scratchFront(0.3964f, y, z, len, ang, scCols[ci], ci == 2);
    }
    {
        float z = rng.r(-0.42f, 0.42f), y = rng.r(0.467f, 0.473f), len = rng.r(0.03f, 0.05f), ang = rng.r(-0.2f, 0.2f);
        int ci = rng.i(3);
        scratchFront(0.3964f, y, z, len, ang, scCols[ci], ci == 2);
    }
    for (int i = 0; i < 2; ++i) {
        float z = (i ? 1.0f : -1.0f) * rng.r(0.34f, 0.44f);
        float y = rng.r(0.26f, 0.40f), len = rng.r(0.03f, 0.08f), ang = rng.r(-0.4f, 0.4f);
        int ci = rng.i(3);
        scratchFront(0.3964f, y, z, len, ang, scCols[ci], ci == 2);
    }
    {
        float z = (rng.i(2) ? 1.0f : -1.0f) * rng.r(0.30f, 0.42f);
        float y = rng.r(1.765f, 1.78f), len = rng.r(0.03f, 0.035f), ang = rng.r(-0.08f, 0.08f);
        int ci = rng.i(3);
        scratchFront(0.3964f, y, z, len, ang, scCols[ci], ci == 2);
    }
    m.X = X0;
}
static void dsToolWall(MB &m) {
  if (NightMesh::append<grid_placed_dsToolWall>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(123);
    auto peg = [&](float xEnd, float y, float z, float rad) {
        m.st = S(0xB7BCC2, M_METAL, 0.52f, 0.f, 0.85f);
        m.cyl(vec3{0.018f, y, z}, vec3{xEnd, y, z}, rad, rad * 1.25f, 8, true);
    };
    auto ringYZ = [&](float x, float cy, float cz, float ry, float rz, float rad, int n, int seg) {
        std::vector<vec3> p;
        for (int i = 0; i <= n; ++i) {
            float a = TAU * (float)i / (float)n;
            p.push_back(vec3{x, cy + ry * std::cos(a), cz + rz * std::sin(a)});
        }
        m.tube(p, rad, seg);
    };
    auto ringXZ = [&](float cx, float y, float cz, float rx, float rz, float rad, int n, int seg) {
        std::vector<vec3> p;
        for (int i = 0; i <= n; ++i) {
            float a = TAU * (float)i / (float)n;
            p.push_back(vec3{cx + rx * std::cos(a), y, cz + rz * std::sin(a)});
        }
        m.tube(p, rad, seg);
    };
    m.st = S(0x7B5231, M_WOOD, 0.82f, 0.f, 0.f);
    m.roundBox(vec3{0.0225f, 0.030f, 0.f}, vec3{0.0225f, 0.030f, 0.800f}, 0.005f);
    m.roundBox(vec3{0.0225f, 1.070f, 0.f}, vec3{0.0225f, 0.030f, 0.800f}, 0.005f);
    m.roundBox(vec3{0.0225f, 0.550f, -0.780f}, vec3{0.0225f, 0.490f, 0.020f}, 0.005f);
    m.roundBox(vec3{0.0225f, 0.550f, 0.780f}, vec3{0.0225f, 0.490f, 0.020f}, 0.005f);
    for (int i = 0; i < 8; ++i) {
        int rr = 166 + rng.i(22), gg = 126 + rng.i(18), bb = 86 + rng.i(15);
        m.st = S((rr << 16) | (gg << 8) | bb, M_WOOD, 0.78f, 0.f, 0.f);
        float z0 = -0.76f + 0.19f * (float)i;
        m.box(vec3{0.009f, 0.550f, z0 + 0.095f}, vec3{0.009f, 0.490f, 0.095f});
    }
    m.st = S(0x181818, M_PLAIN, 0.95f, 0.f, 0.f);
    for (int c = 0; c < 8; ++c) {
        float z = -0.660f + 0.188f * (float)c;
        for (int r = 0; r < 5; ++r) {
            float y = 0.150f + 0.212f * (float)r;
            m.cyl(vec3{0.018f, y, z}, vec3{0.0192f, y, z}, 0.0065f, 0.0065f, 6, true);
        }
    }
    m.st = S(0x6E7378, M_METAL, 0.55f, 0.f, 0.85f);
    for (int i = 0; i < 2; ++i) for (int j = -1; j <= 1; j += 2) {
        float y = (i == 0) ? 0.030f : 1.070f;
        m.cyl(vec3{0.043f, y, 0.780f * (float)j}, vec3{0.050f, y, 0.780f * (float)j}, 0.0075f, 0.0075f, 6, true);
    }
    auto saw = [&](float zc, float hcy, float ry, float rz, float tubeR,
                   float yBot, float zsT, float zsB, float ztT, float ztB,
                   float ytT, float ytB, int teeth) {
        const float yTop = hcy - ry - 0.2f * tubeR;
        m.st = S(0x9A6A3F, M_WOOD, 0.76f, 0.f, 0.f);
        ringYZ(0.058f, hcy, zc, ry, rz, tubeR, 12, 6);
        m.st = S(0x9EA5AD, M_METAL, 0.52f, 0.f, 0.90f);
        m.quad(vec3{0.059f, yTop, zc + ztT}, vec3{0.059f, yBot, zc + ztB}, vec3{0.059f, yBot, zc + zsB}, vec3{0.059f, yTop, zc + zsT});
        m.quad(vec3{0.055f, yTop, zc + zsT}, vec3{0.055f, yBot, zc + zsB}, vec3{0.055f, yBot, zc + ztB}, vec3{0.055f, yTop, zc + ztT});
        float step = (ytT - ytB) / (float)teeth;
        float th = step * 0.80f;
        for (int k = 0; k < teeth; ++k) {
            float y0 = ytT - step * (float)k;
            float y1 = y0 - th;
            float y2 = y0 - th * 0.34f;
            float y3 = y0 - th * 0.68f;
            float z0 = ztT + (ztB - ztT) * (y0 - yTop) / (yBot - yTop);
            float z1 = ztT + (ztB - ztT) * (y1 - yTop) / (yBot - yTop);
            float z2 = ztT + (ztB - ztT) * (y2 - yTop) / (yBot - yTop);
            float z3 = ztT + (ztB - ztT) * (y3 - yTop) / (yBot - yTop);
            vec3 a{0.059f, y0, zc + z0 - 0.003f};
            vec3 b{0.059f, y1, zc + z1 - 0.003f};
            vec3 c{0.059f, y2, zc + z2 + 0.012f};
            vec3 d{0.059f, y3, zc + z3 + 0.012f};
            m.quad(a, c, d, b);
            vec3 ab{0.055f, y0, zc + z0 - 0.003f};
            vec3 bb{0.055f, y1, zc + z1 - 0.003f};
            vec3 cb{0.055f, y2, zc + z2 + 0.012f};
            vec3 db{0.055f, y3, zc + z3 + 0.012f};
            m.quad(ab, bb, db, cb);
        }
        peg(0.088f, hcy + ry - tubeR - 0.0045f, zc, 0.0045f);
        m.st = S(0xB08A3A, M_METAL, 0.48f, 0.f, 0.90f);
        m.cyl(vec3{0.068f, yTop + 0.004f, zc}, vec3{0.075f, yTop + 0.004f, zc}, 0.004f, 0.004f, 6, true);
    };
    saw(-0.665f, 0.962f, 0.032f, 0.036f, 0.011f, 0.455f, 0.050f, 0.030f, 0.052f, 0.008f, 0.900f, 0.485f, 16);
    saw(-0.530f, 0.958f, 0.030f, 0.031f, 0.010f, 0.565f, 0.044f, 0.025f, 0.046f, 0.006f, 0.892f, 0.592f, 12);
    m.st = S(0x8C939B, M_METAL, 0.55f, 0.f, 0.85f);
    m.roundBox(vec3{0.055f, 0.955f, -0.385f}, vec3{0.020f, 0.022f, 0.045f}, 0.006f);
    m.cyl(vec3{0.055f, 0.955f, -0.428f}, vec3{0.055f, 0.955f, -0.454f}, 0.021f, 0.024f, 12, true);
    m.st = S(0x838A92, M_METAL, 0.58f, 0.f, 0.80f);
    for (int s = -1; s <= 1; s += 2) {
        std::vector<vec3> cp = {
            vec3{0.055f + 0.0075f * (float)s, 0.955f, -0.338f},
            vec3{0.055f + 0.0075f * (float)s, 0.951f, -0.316f},
            vec3{0.055f + 0.0085f * (float)s, 0.933f, -0.299f},
            vec3{0.055f + 0.0100f * (float)s, 0.902f + 0.003f * (float)s, -0.288f}
        };
        m.tube(cp, 0.0068f, 6);
    }
    peg(0.100f, 0.9285f, -0.421f, 0.0045f);
    peg(0.100f, 0.9285f, -0.349f, 0.0045f);
    m.st = S(0x9E6B3E, M_WOOD, 0.78f, 0.f, 0.f);
    m.cyl(vec3{0.055f, 0.580f, -0.385f}, vec3{0.055f, 0.938f, -0.385f}, 0.0170f, 0.0145f, 10, true);
    m.st = S(0x2E2C2A, M_RUBBER, 0.88f, 0.f, 0.f);
    m.cyl(vec3{0.055f, 0.580f, -0.385f}, vec3{0.055f, 0.705f, -0.385f}, 0.0195f, 0.0185f, 10, true);
    m.st = S(0x8E959D, M_METAL, 0.54f, 0.f, 0.85f);
    m.roundBox(vec3{0.055f, 0.950f, -0.225f}, vec3{0.018f, 0.019f, 0.042f}, 0.005f);
    m.cyl(vec3{0.055f, 0.950f, -0.265f}, vec3{0.055f, 0.950f, -0.289f}, 0.019f, 0.022f, 12, true);
    m.ball(vec3{0.055f, 0.950f, -0.171f}, vec3{0.0185f, 0.0185f, 0.0185f}, 8, 5);
    peg(0.100f, 0.9270f, -0.255f, 0.0042f);
    peg(0.100f, 0.9270f, -0.195f, 0.0042f);
    m.st = S(0x96653A, M_WOOD, 0.78f, 0.f, 0.f);
    m.cyl(vec3{0.055f, 0.630f, -0.225f}, vec3{0.055f, 0.934f, -0.225f}, 0.0155f, 0.0135f, 10, true);
    m.st = S(0x243B52, M_RUBBER, 0.86f, 0.f, 0.f);
    m.cyl(vec3{0.055f, 0.630f, -0.225f}, vec3{0.055f, 0.735f, -0.225f}, 0.0180f, 0.0172f, 10, true);
    const float wz[5] = {-0.110f, -0.035f, 0.040f, 0.115f, 0.190f};
    const float wl[5] = {0.160f, 0.195f, 0.230f, 0.265f, 0.300f};
    for (int i = 0; i < 5; ++i) {
        float zc = wz[i], L = wl[i];
        float rr = 0.012f + 0.020f * L;
        float tr = 0.0045f + 0.008f * L;
        float cy = 0.899f - rr + tr;
        float hw = 0.005f + 0.020f * L;
        float jb = 0.899f - L;
        float jl = 0.026f + 0.080f * L;
        float jt = jb + jl;
        float stTop = cy - rr + tr * 0.8f;
        m.st = S(0x9CA3AB, M_METAL, 0.52f, 0.f, 0.90f);
        ringYZ(0.050f, cy, zc, rr, rr, tr, 10, 6);
        m.roundBox(vec3{0.050f, (stTop + jt) * 0.5f, zc}, vec3{0.0032f, (stTop - jt) * 0.5f, hw}, 0.0022f);
        float outer = 1.75f * hw;
        m.roundBox(vec3{0.050f, jt - 0.004f, zc}, vec3{0.0032f, 0.006f, outer}, 0.0020f);
        float ph = 0.55f * hw;
        float poff = outer - ph;
        float pTop = jt - 0.008f;
        float pcy = (pTop + jb) * 0.5f;
        float phy = (pTop - jb) * 0.5f;
        m.box(vec3{0.050f, pcy, zc - poff}, vec3{0.0032f, phy, ph});
        m.box(vec3{0.050f, pcy, zc + poff}, vec3{0.0032f, phy, ph});
        peg(0.100f, 0.8952f, zc, 0.0038f);
    }
    auto pliers = [&](float zc, float py, float jy, float hy, float jOff, float hOff,
                      float clipY, float clipRx, float clipRz, int hex) {
        float hr = 0.0044f + 0.16f * jOff;
        m.st = S(0x5A5F65, M_METAL, 0.58f, 0.f, 0.70f);
        m.box(vec3{0.029f, clipY, zc}, vec3{0.011f, 0.009f, 0.014f});
        m.st = S(0xA9AFB6, M_METAL, 0.50f, 0.f, 0.90f);
        ringXZ(0.052f, clipY, zc, clipRx, clipRz, 0.004f, 10, 6);
        m.st = S(0x484C52, M_METAL, 0.58f, 0.f, 0.75f);
        m.cyl(vec3{0.043f, py, zc}, vec3{0.061f, py, zc}, 0.0075f, 0.0075f, 8, true);
        m.st = S(0x9AA1A9, M_METAL, 0.52f, 0.f, 0.90f);
        float jr0 = 0.0045f + 0.36f * jOff;
        float jr1 = 0.0012f + 0.16f * jOff;
        m.cyl(vec3{0.052f, py + 0.002f, zc - 0.003f}, vec3{0.052f, jy, zc - jOff}, jr0, jr1, 8, true);
        m.cyl(vec3{0.052f, py + 0.002f, zc + 0.003f}, vec3{0.052f, jy, zc + jOff}, jr0, jr1, 8, true);
        m.st = S(hex, M_GRIP, 0.82f, 0.f, 0.f);
        float my = 0.5f * (py + hy);
        for (int s = -1; s <= 1; s += 2) {
            std::vector<vec3> hp = {
                vec3{0.052f, py - 0.003f, zc + 0.003f * (float)s},
                vec3{0.052f, my, zc + 0.52f * hOff * (float)s},
                vec3{0.052f, hy, zc + hOff * (float)s}
            };
            m.tube(hp, hr, 6);
            m.ball(vec3{0.052f, hy, zc + hOff * (float)s}, vec3{hr, hr * 1.25f, hr}, 8, 4);
        }
    };
    pliers(0.252f, 0.865f, 0.930f, 0.705f, 0.011f, 0.024f, 0.790f, 0.0100f, 0.0210f, 0xB23A32);
    pliers(0.328f, 0.855f, 0.918f, 0.715f, 0.008f, 0.021f, 0.785f, 0.0090f, 0.0195f, 0xD6A31F);
    m.st = S(0x855833, M_WOOD, 0.78f, 0.f, 0.f);
    m.roundBox(vec3{0.054f, 0.879f, 0.4625f}, vec3{0.036f, 0.012f, 0.0875f}, 0.004f);
    m.st = S(0x686D73, M_METAL, 0.56f, 0.f, 0.85f);
    m.cyl(vec3{0.089f, 0.879f, 0.381f}, vec3{0.094f, 0.879f, 0.381f}, 0.0050f, 0.0055f, 6, true);
    m.cyl(vec3{0.089f, 0.879f, 0.544f}, vec3{0.094f, 0.879f, 0.544f}, 0.0050f, 0.0055f, 6, true);
    auto screwdriver = [&](float z, float ySplit, float yTop, float rMid, float shaftEndY,
                           float shaftR, int tipKind, int hex) {
        float rb = 0.58f * rMid;
        m.st = S(hex, M_GRIP, 0.80f, 0.f, 0.f);
        m.cyl(vec3{0.054f, 0.891f, z}, vec3{0.054f, ySplit, z}, rb, rMid, 10, true);
        m.cyl(vec3{0.054f, ySplit, z}, vec3{0.054f, yTop, z}, rMid, rb, 10, true);
        m.ball(vec3{0.054f, yTop, z}, vec3{rb, rb * 1.10f, rb}, 8, 5);
        m.st = S(0xA5ABB2, M_METAL, 0.50f, 0.f, 0.90f);
        m.cyl(vec3{0.054f, 0.891f, z}, vec3{0.054f, shaftEndY, z}, shaftR, shaftR, 6, false);
        if (tipKind == 0) {
            m.box(vec3{0.054f, shaftEndY - 0.006f, z}, vec3{0.0018f, 0.010f, 0.0065f});
        } else {
            m.cyl(vec3{0.054f, shaftEndY + 0.003f, z}, vec3{0.054f, shaftEndY - 0.012f, z}, shaftR, 0.0009f, 6, true);
        }
    };
    screwdriver(0.405f, 0.958f, 1.012f, 0.019f, 0.705f, 0.0048f, 0, 0xB0302A);
    screwdriver(0.4625f, 0.946f, 0.988f, 0.017f, 0.742f, 0.0042f, 1, 0xD8A61C);
    screwdriver(0.520f, 0.934f, 0.970f, 0.015f, 0.772f, 0.0036f, 0, 0x2E6FA8);
    peg(0.095f, 0.9576f, 0.600f, 0.0045f);
    peg(0.095f, 0.9576f, 0.715f, 0.0045f);
    m.st = S(0x7C4E2B, M_WOOD, 0.76f, 0.f, 0.f);
    m.roundBox(vec3{0.045f, 0.990f, 0.655f}, vec3{0.020f, 0.028f, 0.095f}, 0.005f);
    m.st = S(0xB89A3A, M_METAL, 0.48f, 0.f, 0.90f);
    m.box(vec3{0.0655f, 0.968f, 0.655f}, vec3{0.0015f, 0.006f, 0.094f});
    m.st = S(0xA6ADB5, M_METAL, 0.50f, 0.f, 0.90f);
    m.box(vec3{0.054f, 0.835f, 0.574f}, vec3{0.0025f, 0.135f, 0.014f});
    m.st = S(0x222222, M_PLAIN, 0.86f, 0.f, 0.f);
    for (int i = 0; i < 6; ++i) {
        float y = 0.730f + 0.040f * (float)i;
        float hz = (i % 2 == 0) ? 0.0080f : 0.0045f;
        m.box(vec3{0.0568f, y, 0.560f + hz}, vec3{0.0007f, 0.0010f, hz});
    }
    m.st = S(0x666B70, M_METAL, 0.56f, 0.f, 0.85f);
    m.box(vec3{0.024f, 0.480f, 0.655f}, vec3{0.006f, 0.045f, 0.045f});
    m.cyl(vec3{0.029f, 0.480f, 0.655f}, vec3{0.150f, 0.480f, 0.655f}, 0.011f, 0.011f, 8, true);
    m.st = S(0xD8751E, M_PLAIN, 0.58f, 0.f, 0.f);
    m.cyl(vec3{0.060f, 0.480f, 0.655f}, vec3{0.068f, 0.480f, 0.655f}, 0.086f, 0.086f, 16, true);
    m.cyl(vec3{0.118f, 0.480f, 0.655f}, vec3{0.126f, 0.480f, 0.655f}, 0.086f, 0.086f, 16, true);
    m.st = S(0x43464A, M_PLAIN, 0.72f, 0.f, 0.f);
    m.cyl(vec3{0.068f, 0.480f, 0.655f}, vec3{0.118f, 0.480f, 0.655f}, 0.050f, 0.050f, 14, false);
    m.st = S(0x202020, M_PLAIN, 0.88f, 0.f, 0.f);
    for (int i = 0; i < 4; ++i) {
        float a = PI * 0.5f * (float)i;
        float hy = 0.480f + 0.060f * std::cos(a);
        float hz = 0.655f + 0.060f * std::sin(a);
        m.cyl(vec3{0.126f, hy, hz}, vec3{0.1275f, hy, hz}, 0.008f, 0.008f, 6, true);
    }
    m.st = S(0xA7ADB5, M_METAL, 0.50f, 0.f, 0.90f);
    m.cyl(vec3{0.126f, 0.480f, 0.655f}, vec3{0.143f, 0.480f, 0.655f}, 0.022f, 0.020f, 10, true);
    m.cyl(vec3{0.143f, 0.480f, 0.655f}, vec3{0.158f, 0.480f, 0.655f}, 0.013f, 0.014f, 8, true);
    m.st = S(0x1D1D1D, M_RUBBER, 0.86f, 0.f, 0.f);
    for (int i = 0; i < 3; ++i) {
        float x = 0.076f + 0.014f * (float)i;
        float R = 0.058f + rng.r(-0.0015f, 0.0015f);
        ringYZ(x, 0.480f, 0.655f, R, R, 0.0075f, 12, 6);
    }
    std::vector<vec3> tail = {
        vec3{0.104f, 0.424f, 0.655f},
        vec3{0.108f, 0.392f, 0.657f},
        vec3{0.101f, 0.360f, 0.661f},
        vec3{0.105f, 0.336f, 0.657f}
    };
    m.tube(tail, 0.0075f, 6);
    m.st = S(0xD8751E, M_PLAIN, 0.62f, 0.f, 0.f);
    m.roundBox(vec3{0.105f, 0.320f, 0.657f}, vec3{0.013f, 0.018f, 0.010f}, 0.004f);
    m.st = S(0xB3B8BE, M_METAL, 0.50f, 0.f, 0.90f);
    m.cyl(vec3{0.099f, 0.304f, 0.657f}, vec3{0.099f, 0.290f, 0.657f}, 0.0026f, 0.0022f, 5, true);
    m.cyl(vec3{0.111f, 0.304f, 0.657f}, vec3{0.111f, 0.290f, 0.657f}, 0.0026f, 0.0022f, 5, true);
    m.X = X0;
}
static void dsExtinguisher(MB &m)
{
  if (NightMesh::append<grid_placed_dsExtinguisher>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(271828);
    const float R = 0.083f;
    const auto cRed   = S(0xB01818, M_CARPAINT, 0.47f, 0.0f, 0.30f);
    const auto cRedD  = S(0x8C1212, M_CARPAINT, 0.56f, 0.0f, 0.20f);
    const auto cRedInk= S(0xC02020, M_PLAIN, 0.55f, 0.0f, 0.0f);
    const auto cBrass = S(0xB58A3C, M_METAL, 0.46f, 0.0f, 0.85f);
    const auto cChrome= S(0xD8DADF, M_METAL, 0.16f, 0.0f, 1.0f);
    const auto cSteel = S(0x7E848B, M_METAL, 0.52f, 0.0f, 0.80f);
    const auto cDark  = S(0x17171A, M_RUBBER, 0.78f, 0.0f, 0.0f);
    const auto cGrip  = S(0x151517, M_GRIP, 0.85f, 0.0f, 0.0f);
    const auto cWhite = S(0xF1EEE2, M_PLAIN, 0.55f, 0.0f, 0.0f);
    const auto cInk   = S(0x202024, M_PLAIN, 0.62f, 0.0f, 0.0f);
    const auto cGreen = S(0x2B8A3C, M_PLAIN, 0.55f, 0.0f, 0.0f);
    const auto cYellow= S(0xE2AC22, M_PLAIN, 0.55f, 0.0f, 0.0f);
    const auto cRust  = S(0x6C3A1B, M_ROCK, 0.86f, 0.0f, 0.0f);
    const auto cRust2 = S(0x8B4A22, M_ROCK, 0.92f, 0.0f, 0.0f);

    auto lpt = [](float a, float y, float rr) { return vec3{rr * std::cos(a), y, rr * std::sin(a)}; };
    auto lq = [&](float a0, float a1, float y0, float y1, float rr, bool two) {
        vec3 p0 = lpt(a0, y0, rr), p1 = lpt(a1, y0, rr), p2 = lpt(a1, y1, rr), p3 = lpt(a0, y1, rr);
        m.quad(p0, p3, p2, p1);
        if (two) m.quad(p1, p2, p3, p0);
    };

    // Tank
    m.X = X0;
    m.st = cRed;
    m.cyl(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0f, 0.020f, 0.0f}, 0.0860f, 0.0850f, 24, true);
    m.cyl(vec3{0.0f, 0.018f, 0.0f}, vec3{0.0f, 0.345f, 0.0f}, R, R, 24, false);
    m.st = cRedD;
    m.cyl(vec3{0.0f, 0.058f, 0.0f}, vec3{0.0f, 0.064f, 0.0f}, 0.0846f, 0.0846f, 24, false);
    m.cyl(vec3{0.0f, 0.338f, 0.0f}, vec3{0.0f, 0.344f, 0.0f}, 0.0846f, 0.0846f, 24, false);
    m.st = cRed;
    m.cyl(vec3{0.0f, 0.345f, 0.0f}, vec3{0.0f, 0.368f, 0.0f}, 0.0830f, 0.0795f, 24, false);
    m.cyl(vec3{0.0f, 0.368f, 0.0f}, vec3{0.0f, 0.388f, 0.0f}, 0.0795f, 0.0680f, 24, false);
    m.cyl(vec3{0.0f, 0.388f, 0.0f}, vec3{0.0f, 0.404f, 0.0f}, 0.0680f, 0.0490f, 24, false);
    m.cyl(vec3{0.0f, 0.404f, 0.0f}, vec3{0.0f, 0.414f, 0.0f}, 0.0490f, 0.0340f, 24, false);
    m.st = cBrass;
    m.cyl(vec3{0.0f, 0.409f, 0.0f}, vec3{0.0f, 0.432f, 0.0f}, 0.0330f, 0.0310f, 16, false);

    m.st = cRedD;
    for (int i = 0; i < 8; ++i) {
        float a = TAU * i / 8.0f + r.r(-0.06f, 0.06f);
        float ca = std::cos(a), sa = std::sin(a), y = 0.011f + r.r(-0.0015f, 0.0015f);
        m.cyl(vec3{ca * 0.0846f, y, sa * 0.0846f}, vec3{ca * 0.0880f, y, sa * 0.0880f}, 0.0030f, 0.0023f, 6, true);
    }

    // Valve + hinge + handles
    m.st = cBrass;
    m.roundBox(vec3{0.012f, 0.442f, 0.0f}, vec3{0.036f, 0.020f, 0.025f}, 0.007f);
    m.box(vec3{-0.022f, 0.476f, 0.0f}, vec3{0.008f, 0.018f, 0.019f});
    m.st = cRed;
    m.X = X0 * mTrans(vec3{0.042f, 0.500f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, 0.078f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.072f, 0.0075f, 0.017f});
    m.st = cGrip;
    m.box(vec3{0.022f, 0.0105f, 0.0f}, vec3{0.032f, 0.003f, 0.013f});
    for (int i = 0; i < 3; ++i)
        m.box(vec3{-0.002f + 0.022f * i, 0.0142f, 0.0f}, vec3{0.0018f, 0.0012f, 0.0115f});
    m.st = cRed;
    m.X = X0 * mTrans(vec3{0.048f, 0.478f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, 0.05f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.070f, 0.006f, 0.015f});
    m.st = cChrome; m.X = X0;
    m.cyl(vec3{-0.022f, 0.4905f, -0.024f}, vec3{-0.022f, 0.4905f, 0.024f}, 0.0042f, 0.0042f, 10, true);
    m.cyl(vec3{-0.022f, 0.4745f, -0.024f}, vec3{-0.022f, 0.4745f, 0.024f}, 0.0042f, 0.0042f, 10, true);

    // Safety pin + pull ring + seal tag
    m.cyl(vec3{0.0f, 0.4854f, -0.030f}, vec3{0.0f, 0.4854f, 0.044f}, 0.0038f, 0.0038f, 8, true);
    std::vector<vec3> rp;
    for (int i = 0; i <= 12; ++i) {
        float a = TAU * i / 12.0f;
        rp.push_back(vec3{std::cos(a) * 0.016f, 0.4694f + std::sin(a) * 0.016f, 0.036f});
    }
    m.tube(rp, 0.0020f, 6);
    m.st = cWhite;
    m.box(vec3{0.0f, 0.4360f, 0.036f}, vec3{0.0008f, 0.018f, 0.009f});
    m.st = cRedInk;
    m.box(vec3{0.0f, 0.4410f, 0.036f}, vec3{0.0012f, 0.0035f, 0.009f});

    // Pressure gauge
    m.st = cBrass;
    m.X = X0 * mTrans(vec3{0.030f, 0.435f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, 0.35f));
    m.cyl(vec3{0.000f, 0.0f, 0.0f}, vec3{0.018f, 0.0f, 0.0f}, 0.0130f, 0.0165f, 12, false);
    m.st = cChrome;
    m.cyl(vec3{0.016f, 0.0f, 0.0f}, vec3{0.030f, 0.0f, 0.0f}, 0.0260f, 0.0260f, 20, true);
    m.cyl(vec3{0.030f, 0.0f, 0.0f}, vec3{0.034f, 0.0f, 0.0f}, 0.0260f, 0.0250f, 20, false);
    m.st = cWhite;
    m.cyl(vec3{0.0305f, 0.0f, 0.0f}, vec3{0.0320f, 0.0f, 0.0f}, 0.0222f, 0.0222f, 20, true);
    auto gq = [&](float a0, float a1, float r0, float r1, float x) {
        m.quad(vec3{x, r0 * std::cos(a0), r0 * std::sin(a0)}, vec3{x, r1 * std::cos(a0), r1 * std::sin(a0)},
               vec3{x, r1 * std::cos(a1), r1 * std::sin(a1)}, vec3{x, r0 * std::cos(a1), r0 * std::sin(a1)});
    };
    m.st = cRedInk;
    for (int i = 0; i < 3; ++i) gq(-0.95f + i * 0.14f, -0.95f + (i + 1) * 0.14f, 0.0198f, 0.0220f, 0.0321f);
    m.st = cYellow;
    for (int i = 0; i < 4; ++i) gq(-0.53f + i * 0.16f, -0.53f + (i + 1) * 0.16f, 0.0198f, 0.0220f, 0.0321f);
    m.st = cGreen;
    for (int i = 0; i < 5; ++i) gq(0.11f + i * 0.145f, 0.11f + (i + 1) * 0.145f, 0.0198f, 0.0220f, 0.0321f);
    m.st = cInk;
    for (int i = 0; i < 9; ++i) gq(-1.0f + i * 0.25f - 0.035f, -1.0f + i * 0.25f + 0.035f, 0.0162f, 0.0192f, 0.0323f);
    m.st = cInk;
    m.X = X0 * mTrans(vec3{0.030f, 0.435f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, 0.35f))
             * mTrans(vec3{0.0330f, 0.0f, 0.0f}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, 0.48f))
             * mTrans(vec3{0.0f, 0.006f, 0.0f});
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0006f, 0.0095f, 0.0016f});
    m.st = cChrome;
    m.X = X0 * mTrans(vec3{0.030f, 0.435f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, 0.35f));
    m.cyl(vec3{0.0320f, 0.0f, 0.0f}, vec3{0.0339f, 0.0f, 0.0f}, 0.0040f, 0.0028f, 8, true);

    // Hose, clamps, nozzle
    m.X = X0;
    m.st = cBrass;
    m.cyl(vec3{0.006f, 0.442f, 0.016f}, vec3{0.006f, 0.442f, 0.050f}, 0.0150f, 0.0130f, 12, true);
    m.st = cChrome;
    m.cyl(vec3{0.006f, 0.442f, 0.034f}, vec3{0.006f, 0.442f, 0.043f}, 0.0172f, 0.0172f, 6, true);
    m.st = cDark;
    m.cyl(vec3{0.006f, 0.4415f, 0.045f}, vec3{0.006f, 0.4390f, 0.062f}, 0.0138f, 0.0125f, 12, false);
    std::vector<vec3> hp = {
        vec3{0.006f, 0.440f, 0.048f}, vec3{0.012f, 0.432f, 0.070f}, vec3{0.021f, 0.416f, 0.088f},
        vec3{0.027f, 0.390f, 0.094f}, vec3{0.028f, 0.340f, 0.0945f}, vec3{0.027f, 0.270f, 0.0935f},
        vec3{0.026f, 0.205f, 0.0925f}, vec3{0.028f, 0.148f, 0.0905f}, vec3{0.034f, 0.098f, 0.087f},
        vec3{0.046f, 0.074f, 0.081f}, vec3{0.060f, 0.066f, 0.076f}
    };
    m.tube(hp, 0.0110f, 8);
    m.st = cSteel;
    for (int i = 0; i < 2; ++i) {
        float cy = (i == 0) ? 0.252f : 0.147f;
        float cx = (i == 0) ? 0.0266f : 0.0280f;
        float cz = (i == 0) ? 0.0932f : 0.0905f;
        m.cyl(vec3{cx, cy - 0.010f, cz}, vec3{cx, cy + 0.010f, cz}, 0.0146f, 0.0146f, 12, true);
        float zs = std::sqrt(R * R - cx * cx);
        m.box(vec3{cx, cy, 0.5f * (zs + cz)}, vec3{0.006f, 0.0075f, 0.5f * (cz - zs) + 0.006f});
    }
    m.st = cGrip;
    m.cyl(vec3{0.059f, 0.066f, 0.076f}, vec3{0.067f, 0.054f, 0.074f}, 0.0130f, 0.0155f, 12, true);
    m.cyl(vec3{0.067f, 0.054f, 0.074f}, vec3{0.074f, 0.040f, 0.072f}, 0.0155f, 0.0180f, 12, true);
    m.cyl(vec3{0.074f, 0.040f, 0.072f}, vec3{0.081f, 0.024f, 0.069f}, 0.0180f, 0.0195f, 12, true);
    m.st = cChrome;
    m.cyl(vec3{0.0575f, 0.0685f, 0.0764f}, vec3{0.0615f, 0.0620f, 0.0754f}, 0.0145f, 0.0145f, 12, false);

    // Wall bracket
    m.X = X0;
    m.st = cSteel;
    m.box(vec3{-0.096f, 0.200f, 0.0f}, vec3{0.004f, 0.115f, 0.055f});
    m.box(vec3{-0.081f, 0.100f, 0.0f}, vec3{0.011f, 0.010f, 0.032f});
    m.box(vec3{-0.081f, 0.305f, 0.0f}, vec3{0.011f, 0.010f, 0.032f});
    m.cyl(vec3{0.0f, 0.091f, 0.0f}, vec3{0.0f, 0.109f, 0.0f}, 0.0858f, 0.0858f, 24, false);
    m.cyl(vec3{0.0f, 0.296f, 0.0f}, vec3{0.0f, 0.314f, 0.0f}, 0.0858f, 0.0858f, 24, false);
    for (int i = 0; i < 2; ++i) {
        float by = (i == 0) ? 0.100f : 0.305f;
        m.st = cSteel;
        m.box(vec3{0.087f, by, 0.016f}, vec3{0.004f, 0.011f, 0.011f});
        m.st = cChrome;
        m.cyl(vec3{0.090f, by, 0.016f}, vec3{0.094f, by, 0.016f}, 0.0030f, 0.0026f, 8, true);
    }
    for (int i = 0; i < 4; ++i) {
        float sy = (i < 2) ? 0.097f : 0.303f;
        float sz = (i % 2 == 0) ? -0.042f : 0.042f;
        m.st = cChrome;
        m.cyl(vec3{-0.093f, sy, sz}, vec3{-0.085f, sy, sz}, 0.0055f, 0.0055f, 8, true);
        m.st = cInk;
        m.X = X0 * mTrans(vec3{-0.0847f, sy, sz}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, r.r(0.0f, PI)));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0006f, 0.0048f, 0.0009f});
    }
    m.X = X0;

    // Rust patches
    for (int i = 0; i < 14; ++i) {
        m.st = (i % 3 == 0) ? cRust2 : cRust;
        float y0, hh;
        if (i < 8) { y0 = r.r(0.026f, 0.047f); hh = r.r(0.006f, 0.010f); }
        else { y0 = r.r(0.316f, 0.330f); hh = r.r(0.004f, 0.009f); }
        float a = (i % 2 == 0) ? (r.chance(0.5f) ? r.r(0.85f, 2.45f) : r.r(-2.45f, -0.85f))
                               : r.r(-0.60f, 0.60f);
        float hw = r.r(0.05f, 0.16f);
        lq(a - hw, a + hw, y0, y0 + hh, R + 0.0015f, false);
    }
    for (int i = 0; i < 5; ++i) {
        m.st = (i % 2 == 0) ? cRust : cRust2;
        float a = r.r(0.0f, TAU), hw = r.r(0.07f, 0.16f), y0 = r.r(0.001f, 0.005f);
        lq(a - hw, a + hw, y0, y0 + r.r(0.004f, 0.008f), 0.0861f, false);
    }

    // Label
    const float aL = -0.66f, aR = 0.66f, rB = R + 0.0013f, r1 = R + 0.0021f, r2 = R + 0.0029f;
    m.st = cWhite;
    for (int i = 0; i < 8; ++i)
        lq(aL + (aR - aL) * i / 8.0f, aL + (aR - aL) * (i + 1) / 8.0f, 0.136f, 0.284f, rB, true);
    m.st = cRedInk;
    for (int i = 0; i < 8; ++i)
        lq(aL + (aR - aL) * i / 8.0f, aL + (aR - aL) * (i + 1) / 8.0f, 0.258f, 0.284f, r1, false);
    m.st = cWhite;
    lq(-0.60f, -0.16f, 0.271f, 0.279f, r2, false);
    lq(-0.10f, 0.20f, 0.271f, 0.279f, r2, false);
    lq(-0.60f, -0.02f, 0.261f, 0.266f, r2, false);
    lq(0.04f, 0.22f, 0.261f, 0.266f, r2, false);
    lq(0.36f, 0.54f, 0.260f, 0.270f, r2, false);
    lq(0.39f, 0.51f, 0.270f, 0.279f, r2, false);
    lq(0.43f, 0.48f, 0.279f, 0.2825f, r2, false);
    m.st = cYellow;
    for (int i = 0; i < 3; ++i)
        lq(0.33f + i * 0.09f, 0.33f + (i + 1) * 0.09f, 0.166f, 0.248f, r1, false);
    m.st = cInk;
    lq(0.37f, 0.56f, 0.180f, 0.200f, r2, false);
    lq(0.40f, 0.53f, 0.200f, 0.222f, r2, false);
    lq(0.43f, 0.50f, 0.222f, 0.237f, r2, false);
    lq(0.45f, 0.475f, 0.237f, 0.243f, r2, false);
    lq(0.36f, 0.57f, 0.171f, 0.176f, r2, false);
    lq(0.288f, 0.298f, 0.160f, 0.250f, r2, false);
    for (int i = 0; i < 8; ++i) {
        float y0 = 0.2455f - 0.0115f * i, y1 = y0 + 0.0048f;
        float e = r.r(-0.05f, 0.20f);
        lq(-0.64f, e, y0, y1, r2, false);
        if (r.chance(0.55f)) {
            float g = e + r.r(0.03f, 0.07f);
            if (g < 0.235f) lq(g, 0.255f, y0, y1, r2, false);
        }
    }
    m.st = cGreen;
    for (int i = 0; i < 4; ++i)
        lq(-0.62f + i * 0.13f, -0.62f + (i + 1) * 0.13f, 0.140f, 0.151f, r1, false);
    m.st = cWhite;
    lq(-0.55f, -0.36f, 0.1435f, 0.1475f, r2, false);
    lq(-0.32f, -0.16f, 0.1435f, 0.1475f, r2, false);
    m.st = cRedInk;
    lq(0.37f, 0.57f, 0.139f, 0.157f, r1, false);
    m.st = cWhite;
    lq(0.455f, 0.475f, 0.146f, 0.154f, r2, false);
    lq(0.457f, 0.473f, 0.1412f, 0.1435f, r2, false);

    // Badge above label + inspection sticker
    m.st = cBrass;
    lq(-0.30f, -0.04f, 0.287f, 0.2945f, R + 0.0016f, false);
    m.st = cInk;
    lq(-0.27f, -0.08f, 0.2895f, 0.292f, R + 0.0022f, false);
    m.st = cWhite;
    lq(-0.34f, -0.12f, 0.318f, 0.332f, R + 0.0015f, false);
    m.st = cGreen;
    lq(-0.34f, -0.12f, 0.328f, 0.332f, R + 0.0019f, false);
    m.st = cInk;
    lq(-0.31f, -0.15f, 0.321f, 0.324f, R + 0.0019f, false);

    m.X = X0;
}
static void dsNewspaperPile(MB &m, int seed)
{
  if (NightMesh::append<grid_placed_dsNewspaperPile>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);
    const float yb = 0.067f;

    auto rotAt = [&](vec3 p, float ry, float rx, float rz) {
        return X0 * mTrans(p) * mQuat(qaxis(vec3{0,1,0}, ry)) * mQuat(qaxis(vec3{1,0,0}, rx)) * mQuat(qaxis(vec3{0,0,1}, rz));
    };
    auto two = [&](vec3 a, vec3 b, vec3 c, vec3 d) {
        m.quad(a, b, c, d);
        m.quad(d, c, b, a);
    };

    m.st = S(0x6F5538, M_WOOD, 0.88f);
    for (int i = 0; i < 3; ++i) {
        float z = -0.38f + i * 0.38f;
        m.X = X0 * mTrans(vec3{0.0f, 0.023f, z}) * mQuat(qaxis(vec3{0,1,0}, r.r(-0.015f, 0.015f)));
        m.box(vec3{0,0,0}, vec3{0.204f + r.r(-0.004f, 0.004f), 0.023f, 0.032f});
    }
    const int slatCol[5] = {0x886845, 0x7D5F3F, 0x8F704C, 0x816341, 0x8A6B47};
    for (int i = 0; i < 5; ++i) {
        m.st = S(slatCol[i], M_WOOD, r.r(0.80f, 0.90f));
        float x = -0.18f + i * 0.09f + r.r(-0.002f, 0.002f);
        m.X = X0 * mTrans(vec3{x, 0.056f, r.r(-0.003f, 0.003f)}) * mQuat(qaxis(vec3{0,1,0}, r.r(-0.008f, 0.008f)));
        m.box(vec3{0,0,0}, vec3{0.021f, 0.011f, 0.445f + r.r(-0.003f, 0.003f)});
    }

    auto bundle = [&](vec3 p, float ry, float rx, float rz, float dx, float dz, float h, int layers) {
        mat4 B = rotAt(p, ry, rx, rz);
        const float hx = dx * 0.5f, hz = dz * 0.5f, hh = h * 0.5f, th = h / layers;
        const int pal[4] = {0xE8E3D4, 0xDBD5C4, 0xEFEBDD, 0xD0C9B8};
        for (int i = 0; i < layers; ++i) {
            float yy = -hh + th * (i + 0.5f);
            float ox = r.r(-0.0045f, 0.0045f), oz = r.r(-0.0045f, 0.0045f);
            float a = r.r(-0.035f, 0.035f);
            int ci = r.i(4);
            if (i == 0) ci = 3;
            if (i == layers - 1) ci = 2;
            m.st = S(pal[ci], M_PLAIN, r.r(0.78f, 0.90f));
            mat4 Sx = B * mTrans(vec3{ox, yy, oz}) * mQuat(qaxis(vec3{0,1,0}, a));
            m.X = Sx;
            m.box(vec3{0,0,0}, vec3{hx - th * 0.11f, th * 0.46f, hz - th * 0.11f});
            if (i == layers - 1) {
                m.st = S(0x46423B, M_PLAIN, 0.90f);
                m.X = Sx * mTrans(vec3{-hx * 0.30f, th * 0.46f + 0.0012f, -hz * 0.42f});
                m.box(vec3{0,0,0}, vec3{hx * 0.38f, 0.0012f, hz * 0.12f});
                m.X = Sx * mTrans(vec3{hx * 0.14f, th * 0.46f + 0.0012f, hz * 0.26f});
                m.box(vec3{0,0,0}, vec3{hx * 0.56f, 0.0011f, hz * 0.05f});
            }
        }
        m.st = S(0xC5A76E, M_CLOTH, 0.84f);
        const float tr = 0.0042f, ty = hh + 0.0036f;
        const float zs[2] = {hz * 0.40f, -hz * 0.34f};
        const float xA = -hx * 0.17f;
        m.X = B;
        for (int k = 0; k < 2; ++k) {
            float z0 = zs[k];
            m.cyl(vec3{-hx - 0.004f, ty, z0}, vec3{hx + 0.004f, ty, z0}, tr, tr, 6, false);
            m.cyl(vec3{hx + 0.004f, ty, z0}, vec3{hx + 0.004f, -ty, z0}, tr, tr, 6, false);
            m.cyl(vec3{hx + 0.004f, -ty, z0}, vec3{-hx - 0.004f, -ty, z0}, tr, tr, 6, false);
            m.cyl(vec3{-hx - 0.004f, -ty, z0}, vec3{-hx - 0.004f, ty, z0}, tr, tr, 6, false);
        }
        m.cyl(vec3{xA, ty, -hz - 0.004f}, vec3{xA, ty, hz + 0.004f}, tr, tr, 6, false);
        m.cyl(vec3{xA, ty, hz + 0.004f}, vec3{xA, -ty, hz + 0.004f}, tr, tr, 6, false);
        m.cyl(vec3{xA, -ty, hz + 0.004f}, vec3{xA, -ty, -hz - 0.004f}, tr, tr, 6, false);
        m.cyl(vec3{xA, -ty, -hz - 0.004f}, vec3{xA, ty, -hz - 0.004f}, tr, tr, 6, false);
        m.st = S(0xBD9D64, M_CLOTH, 0.86f);
        m.ball(vec3{xA, hh + 0.0072f, zs[0]}, vec3{tr * 1.9f, tr * 1.5f, tr * 1.9f}, 5, 3);
        m.ball(vec3{xA, hh + 0.0072f, zs[1]}, vec3{tr * 1.8f, tr * 1.4f, tr * 1.8f}, 5, 3);
        m.tube(std::vector<vec3>{
            vec3{xA, hh + 0.0070f, zs[0]},
            vec3{xA + 0.035f, hh + 0.0036f, zs[0] + 0.016f},
            vec3{xA + 0.075f, hh + 0.0030f, zs[0] + 0.004f},
            vec3{xA + 0.110f, hh + 0.0030f, zs[0] + 0.020f}
        }, 0.0032f, 6);
    };

    bundle(vec3{0.006f, yb + 0.051f, -0.292f}, 0.03f, 0.0f, 0.008f, 0.360f, 0.282f, 0.102f, 6);
    bundle(vec3{-0.004f, 0.2195f, -0.291f}, -0.04f, 0.006f, -0.012f, 0.360f, 0.282f, 0.103f, 6);
    bundle(vec3{-0.004f, yb + 0.051f, 0.001f}, -0.03f, 0.0f, 0.008f, 0.360f, 0.285f, 0.102f, 6);
    bundle(vec3{0.005f, 0.2195f, 0.004f}, 0.04f, -0.005f, 0.011f, 0.355f, 0.280f, 0.103f, 6);
    bundle(vec3{0.000f, 0.435f, -0.120f}, 0.16f, -0.010f, 0.016f, 0.300f, 0.265f, 0.103f, 6);
    bundle(vec3{-0.002f, 0.5315f, -0.115f}, -0.18f, 0.016f, -0.026f, 0.270f, 0.240f, 0.098f, 5);

    auto carton = [&](vec3 base, float ry, float dx, float dz, float h, int col) {
        m.X = X0 * mTrans(base) * mQuat(qaxis(vec3{0,1,0}, ry));
        float hx = dx * 0.5f, hz = dz * 0.5f;
        m.st = S(col, M_PLAIN, r.r(0.86f, 0.92f));
        m.roundBox(vec3{0, h * 0.5f, 0}, vec3{hx, h * 0.5f, hz}, 0.007f);
        m.st = S(0x8B6942, M_PLAIN, 0.92f);
        m.box(vec3{0, h + 0.0006f, 0}, vec3{0.003f, 0.0007f, hz * 0.93f});
        m.st = S(0xCDBD92, M_PLAIN, 0.58f);
        m.box(vec3{0, h + 0.0018f, 0}, vec3{0.024f, 0.0012f, hz * 0.965f});
        m.box(vec3{0, h - 0.028f, hz + 0.0014f}, vec3{0.024f, 0.032f, 0.0014f});
        m.box(vec3{0, h - 0.028f, -hz - 0.0014f}, vec3{0.024f, 0.032f, 0.0014f});
        m.st = S(0xDDD5C3, M_PLAIN, 0.84f);
        m.box(vec3{hx + 0.0014f, h * 0.58f, -hz * 0.45f}, vec3{0.0014f, h * 0.16f, hz * 0.22f});
        m.st = S(0x4B453D, M_PLAIN, 0.90f);
        m.box(vec3{hx + 0.0030f, h * 0.64f, -hz * 0.45f}, vec3{0.0008f, h * 0.030f, hz * 0.14f});
        m.box(vec3{hx + 0.0030f, h * 0.54f, -hz * 0.45f}, vec3{0.0008f, h * 0.018f, hz * 0.17f});
    };
    carton(vec3{0.0f, 0.270f, -0.132f}, 0.035f, 0.335f, 0.520f, 0.115f, 0xB08255);

    const mat4 TB = X0 * mTrans(vec3{0.0f, yb, 0.2995f}) * mQuat(qaxis(vec3{0,1,0}, 0.025f));
    const float bx = 0.198f, bz = 0.142f, wt = 0.012f;
    m.X = TB;
    m.st = S(0xA97C50, M_PLAIN, 0.90f);
    m.box(vec3{0, 0.007f, 0}, vec3{bx - 0.004f, 0.007f, bz - 0.004f});
    m.roundBox(vec3{bx - wt * 0.5f, 0.1025f, 0}, vec3{wt * 0.5f, 0.1025f, bz}, 0.0025f);
    m.roundBox(vec3{-bx + wt * 0.5f, 0.075f, 0}, vec3{wt * 0.5f, 0.075f, bz}, 0.0025f);
    m.box(vec3{-bx + wt * 0.5f, 0.206f, -bz * 0.50f}, vec3{wt * 0.5f, 0.056f, bz * 0.27f});
    m.box(vec3{-bx + wt * 0.5f, 0.181f, bz * 0.42f}, vec3{wt * 0.5f, 0.031f, bz * 0.20f});
    m.roundBox(vec3{0, 0.114f, -bz + wt * 0.5f}, vec3{bx, 0.114f, wt * 0.5f}, 0.0025f);
    m.roundBox(vec3{0, 0.084f, bz - wt * 0.5f}, vec3{bx, 0.084f, wt * 0.5f}, 0.0025f);

    const int spal[4] = {0xE9E4D6, 0xDCD6C5, 0xF0ECDE, 0xD2CBB9};
    for (int i = 0; i < 5; ++i) {
        m.st = S(spal[(i + 1) % 4], M_PLAIN, r.r(0.78f, 0.90f));
        m.X = TB * mTrans(vec3{r.r(-0.006f, 0.006f), 0.030f + i * 0.032f, r.r(-0.005f, 0.005f)})
                 * mQuat(qaxis(vec3{0,1,0}, r.r(-0.08f, 0.08f))) * mQuat(qaxis(vec3{1,0,0}, r.r(-0.010f, 0.010f)));
        m.box(vec3{0,0,0}, vec3{0.168f - i * 0.003f, 0.016f, 0.119f - i * 0.002f});
    }
    m.st = S(0xEFEBDD, M_PLAIN, 0.86f);
    m.X = TB * mTrans(vec3{-0.0185f, 0.220f, -0.015f}) * mQuat(qaxis(vec3{0,1,0}, 0.04f))
             * mQuat(qaxis(vec3{1,0,0}, 0.015f)) * mQuat(qaxis(vec3{0,0,1}, -0.175f));
    m.box(vec3{0,0,0}, vec3{0.1725f, 0.011f, 0.102f});

    m.X = TB;
    m.st = S(0xB38556, M_PLAIN, 0.92f);
    two(vec3{0.196f, 0.205f, -0.142f}, vec3{0.196f, 0.205f, 0.004f}, vec3{0.244f, 0.182f, 0.012f}, vec3{0.244f, 0.158f, -0.138f});
    two(vec3{0.196f, 0.205f, 0.004f}, vec3{0.196f, 0.205f, 0.142f}, vec3{0.243f, 0.135f, 0.136f}, vec3{0.244f, 0.182f, 0.012f});
    two(vec3{-0.190f, 0.262f, -0.108f}, vec3{-0.190f, 0.262f, -0.034f}, vec3{-0.241f, 0.322f, -0.020f}, vec3{-0.241f, 0.290f, -0.120f});
    m.st = S(0xAA7D51, M_PLAIN, 0.90f);
    two(vec3{-0.190f, 0.212f, 0.032f}, vec3{-0.190f, 0.212f, 0.087f}, vec3{-0.225f, 0.258f, 0.092f}, vec3{-0.226f, 0.238f, 0.038f});
    m.st = S(0xB08154, M_PLAIN, 0.92f);
    two(vec3{0.185f, 0.168f, 0.137f}, vec3{-0.185f, 0.168f, 0.137f}, vec3{-0.178f, 0.250f, 0.143f}, vec3{0.180f, 0.238f, 0.143f});

    m.st = S(0xDDD6C4, M_PLAIN, 0.84f);
    m.box(vec3{bx + 0.0014f, 0.125f, -0.055f}, vec3{0.0014f, 0.048f, 0.062f});
    m.st = S(0x49433B, M_PLAIN, 0.90f);
    m.box(vec3{bx + 0.0030f, 0.138f, -0.055f}, vec3{0.0008f, 0.012f, 0.042f});
    m.box(vec3{bx + 0.0030f, 0.111f, -0.055f}, vec3{0.0008f, 0.007f, 0.048f});
    m.st = S(0xCDBD92, M_PLAIN, 0.58f);
    m.box(vec3{bx + 0.0014f, 0.176f, 0.085f}, vec3{0.0014f, 0.030f, 0.022f});
    two(vec3{bx + 0.0026f, 0.146f, 0.063f}, vec3{bx + 0.0026f, 0.146f, 0.107f}, vec3{bx + 0.026f, 0.122f, 0.100f}, vec3{bx + 0.026f, 0.126f, 0.068f});

    m.X = TB;
    m.st = S(0xE7E2D3, M_PLAIN, 0.86f);
    two(vec3{0.108f, 0.209f, 0.015f}, vec3{0.108f, 0.207f, 0.088f}, vec3{0.200f, 0.206f, 0.085f}, vec3{0.199f, 0.208f, 0.012f});
    two(vec3{0.199f, 0.208f, 0.012f}, vec3{0.200f, 0.206f, 0.085f}, vec3{0.208f, 0.110f, 0.080f}, vec3{0.207f, 0.113f, 0.018f});

    m.X = X0;
    m.st = S(0xE0DACB, M_PLAIN, 0.90f);
    m.ball(vec3{0.0f, 0.417f, 0.088f}, vec3{0.040f, 0.034f, 0.042f}, 9, 6);

    m.X = X0 * mTrans(vec3{-0.035f, 0.579f, -0.130f}) * mQuat(qaxis(vec3{0,1,0}, 0.55f))
             * mQuat(qaxis(vec3{1,0,0}, 0.020f)) * mQuat(qaxis(vec3{0,0,1}, 0.030f));
    m.st = S(0xE9E4D5, M_PLAIN, 0.84f);
    m.box(vec3{0,0,0}, vec3{0.085f, 0.004f, 0.058f});
    m.st = S(0x45413A, M_PLAIN, 0.90f);
    m.box(vec3{-0.015f, 0.0052f, -0.012f}, vec3{0.045f, 0.0012f, 0.011f});
    m.box(vec3{0.012f, 0.0051f, 0.022f}, vec3{0.050f, 0.0010f, 0.004f});

    m.X = X0;
    m.st = S(0xECE7D9, M_PLAIN, 0.86f);
    two(vec3{0.243f, 0.002f, -0.272f}, vec3{0.239f, 0.002f, -0.048f}, vec3{0.210f, 0.195f, -0.042f}, vec3{0.212f, 0.195f, -0.262f});
    two(vec3{0.212f, 0.195f, -0.262f}, vec3{0.210f, 0.195f, -0.042f}, vec3{0.166f, 0.388f, -0.022f}, vec3{0.168f, 0.388f, -0.242f});
    m.st = S(0xDFD9C8, M_PLAIN, 0.88f);
    two(vec3{0.244f, 0.002f, 0.030f}, vec3{0.241f, 0.002f, 0.215f}, vec3{0.196f, 0.278f, 0.200f}, vec3{0.200f, 0.270f, 0.038f});
    m.st = S(0xE2DDCE, M_PLAIN, 0.88f);
    two(vec3{0.170f, 0.004f, 0.060f}, vec3{0.246f, 0.003f, 0.088f}, vec3{0.240f, 0.014f, 0.300f}, vec3{0.175f, 0.006f, 0.275f});

    m.X = X0;
}
static void dsRug(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsRug>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);
    const float XW = 0.70f, ZL = 0.94f, FX = 0.40f, FZ = 0.64f, FL = 0.30f, SUM = 1.34f;
    const float YT = 0.0190f, YB = 0.0085f, YS = 0.0105f;
    const int cField = 0x743E38, cBack = 0x6B5A47, cFlap = 0x8A7A63;
    const int cEdge = 0x3B3029, cUmber = 0x3B2F28, cNavy = 0x2E3F4F;
    const int cGuard = 0xB6A27C, cOchre = 0x9A7C50, cTeal = 0x3C5958;
    const int cBlue = 0x4B5F70, cCream = 0xC8B692, cCream2 = 0xA8946C;
    const int bcol[3] = {cUmber, cNavy, cGuard};
    const float boff[4] = {0.0f, 0.018f, 0.088f, 0.104f};
    const int fcol[3] = {0xC0AD88, 0xA7936C, 0x8B785B};
    const float ph = r.r(0.0f, TAU);

    auto hTop = [&](float x, float z) -> float {
        float u = x / XW, v = z / ZL;
        float w = 0.00100f * std::sin(2.8f * x + 1.3f * z + ph) * std::cos(1.9f * z - 1.1f * x + ph * 0.6f)
                + 0.00050f * std::sin(5.1f * x + 2.2f * z + ph * 1.4f);
        float ed = clampf(1.0f - 0.50f * (u * u + v * v), 0.38f, 1.0f);
        return clampf(0.0100f + w * ed, 0.0085f, 0.0115f);
    };
    auto tri = [&](vec3 a, vec3 b, vec3 c) { m.quad(a, b, c, c); };
    auto slab = [&](int col, float x0, float x1, float z0, float z1, float y0, float y1) {
        m.st = S(col, M_CLOTH, 0.92f);
        m.box(vec3{(x0 + x1) * 0.5f, (y0 + y1) * 0.5f, (z0 + z1) * 0.5f},
              vec3{(x1 - x0) * 0.5f, (y1 - y0) * 0.5f, (z1 - z0) * 0.5f});
    };
    auto flatDiam = [&](float cx, float cz, float hx, float hz, float y) {
        m.quad(vec3{cx - hx, y, cz}, vec3{cx, y, cz + hz}, vec3{cx + hx, y, cz}, vec3{cx, y, cz - hz});
    };
    auto surfDiam = [&](float cx, float cz, float hx, float hz, float lift) {
        vec3 C{cx, hTop(cx, cz) + lift, cz};
        vec3 L{cx - hx, hTop(cx - hx, cz) + lift, cz};
        vec3 F{cx, hTop(cx, cz + hz) + lift, cz + hz};
        vec3 R{cx + hx, hTop(cx + hx, cz) + lift, cz};
        vec3 B{cx, hTop(cx, cz - hz) + lift, cz - hz};
        tri(C, L, F); tri(C, F, R); tri(C, R, B); tri(C, B, L);
    };

    m.st = S(cField, M_CLOTH, 0.92f);
    auto hq = [&](float x0, float x1, float z0, float z1) {
        m.quad(vec3{x0, hTop(x0, z1), z1}, vec3{x1, hTop(x1, z1), z1},
               vec3{x1, hTop(x1, z0), z0}, vec3{x0, hTop(x0, z0), z0});
    };
    const float L1 = ZL + FZ;
    for (int ix = 0; ix < 14; ++ix) for (int iz = 0; iz < 10; ++iz) {
        float x0 = -XW + 0.1f * ix, z0 = -ZL + L1 * 0.1f * iz;
        hq(x0, x0 + 0.1f, z0, z0 + L1 * 0.1f);
    }
    for (int ix = 0; ix < 11; ++ix) for (int iz = 0; iz < 3; ++iz) {
        float x0 = -XW + 0.1f * ix, z0 = FZ + 0.1f * iz;
        hq(x0, x0 + 0.1f, z0, z0 + 0.1f);
    }
    tri(vec3{FX, YS, FZ}, vec3{FX, YS, ZL}, vec3{XW, YS, FZ});

    m.st = S(cBack, M_CLOTH, 0.95f);
    m.quad(vec3{-XW, 0, -ZL}, vec3{XW, 0, -ZL}, vec3{XW, 0, FZ}, vec3{-XW, 0, FZ});
    m.quad(vec3{-XW, 0, FZ}, vec3{FX, 0, FZ}, vec3{FX, 0, ZL}, vec3{-XW, 0, ZL});
    tri(vec3{FX, 0, FZ}, vec3{XW, 0, FZ}, vec3{FX, 0, ZL});

    m.st = S(cEdge, M_CLOTH, 0.94f);
    for (int ix = 0; ix < 14; ++ix) {
        float x0 = -XW + 0.1f * ix, x1 = x0 + 0.1f;
        m.quad(vec3{x1, 0, -ZL}, vec3{x0, 0, -ZL}, vec3{x0, hTop(x0, -ZL), -ZL}, vec3{x1, hTop(x1, -ZL), -ZL});
    }
    for (int ix = 0; ix < 11; ++ix) {
        float x0 = -XW + 0.1f * ix, x1 = x0 + 0.1f;
        m.quad(vec3{x0, 0, ZL}, vec3{x1, 0, ZL}, vec3{x1, hTop(x1, ZL), ZL}, vec3{x0, hTop(x0, ZL), ZL});
    }
    for (int iz = 0; iz < 13; ++iz) {
        float z0 = (iz < 10) ? (-ZL + L1 * 0.1f * iz) : (FZ + 0.1f * (iz - 10));
        float z1 = z0 + ((iz < 10) ? (L1 * 0.1f) : 0.1f);
        m.quad(vec3{-XW, 0, z0}, vec3{-XW, 0, z1}, vec3{-XW, hTop(-XW, z1), z1}, vec3{-XW, hTop(-XW, z0), z0});
    }
    for (int iz = 0; iz < 10; ++iz) {
        float z0 = -ZL + L1 * 0.1f * iz, z1 = z0 + L1 * 0.1f;
        m.quad(vec3{XW, 0, z1}, vec3{XW, 0, z0}, vec3{XW, hTop(XW, z0), z0}, vec3{XW, hTop(XW, z1), z1});
    }
    for (int k = 0; k < 4; ++k) {
        float t0 = 0.25f * k, t1 = 0.25f * (k + 1);
        float x0 = FX + FL * t0, z0 = ZL - FL * t0, x1 = FX + FL * t1, z1 = ZL - FL * t1;
        m.quad(vec3{x0, 0, z0}, vec3{x1, 0, z1}, vec3{x1, YS, z1}, vec3{x0, YS, z0});
    }

    for (int k = 0; k < 3; ++k) {
        float d0 = boff[k], d1 = boff[k + 1];
        slab(bcol[k], -XW + d0, -XW + d1, -(ZL - d0), ZL - d0, 0.0070f, 0.0121f);
        slab(bcol[k], XW - d1, XW - d0, -(ZL - d0), FZ, 0.0070f, 0.0121f);
        slab(bcol[k], -(XW - d0), XW - d0, -ZL + d0, -ZL + d1, 0.0068f, 0.0120f);
        slab(bcol[k], -(XW - d0), FX, ZL - d1, ZL - d0, 0.0068f, 0.0120f);
    }

    for (int k = 0; k < 11; ++k) {
        m.st = S((k & 1) ? cOchre : cGuard, M_CLOTH, 0.92f);
        flatDiam(-0.58f + 0.116f * k, -0.887f, 0.042f, 0.020f, 0.0124f);
    }
    for (int k = 0; k < 9; ++k) {
        m.st = S((k & 1) ? cOchre : cGuard, M_CLOTH, 0.92f);
        flatDiam(-0.58f + 0.116f * k, 0.887f, 0.042f, 0.020f, 0.0124f);
    }
    for (int k = 0; k < 13; ++k) {
        m.st = S((k & 1) ? cOchre : cGuard, M_CLOTH, 0.92f);
        flatDiam(-0.647f, -0.78f + 0.13f * k, 0.020f, 0.042f, 0.0124f);
    }
    for (int k = 0; k < 11; ++k) {
        m.st = S((k & 1) ? cOchre : cGuard, M_CLOTH, 0.92f);
        flatDiam(0.647f, -0.78f + 0.13f * k, 0.020f, 0.042f, 0.0124f);
    }

    slab(cOchre, -0.522f, -0.488f, -0.80f, 0.80f, 0.0070f, 0.0120f);
    slab(cCream2, -0.475f, -0.461f, -0.80f, 0.80f, 0.0070f, 0.0120f);
    slab(cBlue, -0.566f, -0.546f, -0.80f, 0.80f, 0.0070f, 0.0120f);
    slab(cOchre, 0.488f, 0.522f, -0.80f, 0.60f, 0.0070f, 0.0120f);
    slab(cCream2, 0.461f, 0.475f, -0.80f, 0.60f, 0.0070f, 0.0120f);
    slab(cBlue, 0.546f, 0.566f, -0.80f, 0.60f, 0.0070f, 0.0120f);

    const float zc[5] = {-0.64f, -0.32f, 0.0f, 0.32f, 0.64f};
    for (int i = 0; i < 5; ++i) {
        m.st = S(cOchre, M_CLOTH, 0.92f); surfDiam(0.0f, zc[i], 0.235f, 0.135f, 0.0005f);
        m.st = S(cTeal, M_CLOTH, 0.92f); surfDiam(0.0f, zc[i], 0.165f, 0.096f, 0.0010f);
        m.st = S(cCream, M_CLOTH, 0.92f); surfDiam(0.0f, zc[i], 0.078f, 0.048f, 0.0016f);
    }
    for (int i = 0; i < 4; ++i) {
        float zl = -0.66f + 0.44f * i;
        float zr = (i == 3) ? 0.62f : zl;
        for (int s = -1; s <= 1; s += 2) {
            float xx = 0.36f * s, zz = (s < 0) ? zl : zr;
            m.st = S(cBlue, M_CLOTH, 0.92f); surfDiam(xx, zz, 0.065f, 0.090f, 0.0005f);
            m.st = S(cCream, M_CLOTH, 0.92f); surfDiam(xx, zz, 0.034f, 0.050f, 0.0011f);
        }
    }

    slab(cCream2, -XW, FX, ZL - 0.002f, ZL + 0.006f, 0.0f, 0.0052f);
    slab(cCream2, -XW, XW, -ZL - 0.006f, -ZL + 0.002f, 0.0f, 0.0052f);

    for (int i = 0; i < 32; ++i) {
        float x = -XW + (i + 0.5f) * (2.0f * XW / 32.0f) + r.r(-0.004f, 0.004f);
        float len = r.r(0.056f, 0.062f), ang = r.r(-0.08f, 0.08f);
        int ci = r.i(3); float ro = 0.94f + r.r(0.0f, 0.04f);
        m.st = S(fcol[ci], M_CLOTH, ro);
        m.X = X0 * mTrans(vec3{x, 0.0014f, -(ZL - 0.004f + 0.5f * len)}) * mQuat(qaxis(vec3{0, 1, 0}, ang));
        m.box(vec3{0, 0, 0}, vec3{0.0057f, 0.0014f, 0.5f * len});
        m.X = X0;
    }
    for (int i = 0; i < 25; ++i) {
        float x = -XW + (i + 0.5f) * ((FX + XW) / 25.0f) + r.r(-0.004f, 0.004f);
        float len = r.r(0.056f, 0.062f), ang = r.r(-0.08f, 0.08f);
        int ci = r.i(3); float ro = 0.94f + r.r(0.0f, 0.04f);
        m.st = S(fcol[ci], M_CLOTH, ro);
        m.X = X0 * mTrans(vec3{x, 0.0014f, ZL - 0.004f + 0.5f * len}) * mQuat(qaxis(vec3{0, 1, 0}, ang));
        m.box(vec3{0, 0, 0}, vec3{0.0057f, 0.0014f, 0.5f * len});
        m.X = X0;
    }
    for (int i = 0; i < 8; ++i) {
        float z = 0.664f + 0.036f * i + r.r(-0.002f, 0.002f);
        float len = r.r(0.046f, 0.056f), ang = r.r(-0.06f, 0.06f);
        int ci = r.i(3); float ro = 0.94f + r.r(0.0f, 0.04f);
        m.st = S(fcol[ci], M_CLOTH, ro);
        m.X = X0 * mTrans(vec3{0.402f - 0.5f * len, 0.0102f, z}) * mQuat(qaxis(vec3{0, 1, 0}, ang));
        m.box(vec3{0, 0, 0}, vec3{0.5f * len, 0.0023f, 0.0055f});
        m.X = X0;
    }

    const float xl = FX + boff[3], zl = FZ + boff[3];
    m.st = S(cFlap, M_CLOTH, 0.93f);
    tri(vec3{xl, YT, zl}, vec3{xl, YT, SUM - xl}, vec3{SUM - zl, YT, zl});
    for (int k = 0; k < 3; ++k) {
        m.st = S(bcol[k], M_CLOTH, 0.92f);
        float xa = FX + boff[k], xb = FX + boff[k + 1];
        m.quad(vec3{xa, YT, SUM - xa}, vec3{xb, YT, SUM - xb}, vec3{xb, YT, FZ}, vec3{xa, YT, FZ});
        float za = FZ + boff[k], zb = FZ + boff[k + 1];
        m.quad(vec3{xl, YT, zb}, vec3{SUM - zb, YT, zb}, vec3{SUM - za, YT, za}, vec3{xl, YT, za});
    }
    m.st = S(cField, M_CLOTH, 0.92f);
    flatDiam(0.535f, 0.775f, 0.028f, 0.026f, YT + 0.0004f);
    m.st = S(cCream, M_CLOTH, 0.92f);
    flatDiam(0.535f, 0.775f, 0.014f, 0.013f, YT + 0.0008f);

    m.st = S(cBack, M_CLOTH, 0.95f);
    tri(vec3{FX, YB, FZ}, vec3{XW, YB, FZ}, vec3{FX, YB, ZL});
    m.st = S(cEdge, M_CLOTH, 0.94f);
    m.quad(vec3{FX, YB, FZ}, vec3{FX, YB, ZL}, vec3{FX, YT, ZL}, vec3{FX, YT, FZ});
    m.quad(vec3{XW, YB, FZ}, vec3{FX, YB, FZ}, vec3{FX, YT, FZ}, vec3{XW, YT, FZ});
    m.st = S(cEdge, M_CLOTH, 0.93f);
    m.cyl(vec3{FX, 0.0115f, ZL}, vec3{0.692f, 0.0115f, 0.648f}, 0.0085f, 0.0085f, 12, true);
    m.X = X0;
}
static void dsClothesline(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsClothesline>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);
    const float L = 1.84f;
    auto ropeY = [L](float z) -> float {
        float t = clampf(z / L, -1.0f, 1.0f);
        return 1.84f - 0.24f * (1.0f - t * t);
    };
    auto addCloth = [&](int cols, int rows, auto fn) {
        std::vector<std::vector<vec3>> P(rows + 1, std::vector<vec3>(cols + 1));
        for (int j = 0; j <= rows; j++)
            for (int i = 0; i <= cols; i++)
                P[j][i] = fn((float)i / (float)cols, (float)j / (float)rows);
        for (int j = 0; j < rows; j++)
            for (int i = 0; i < cols; i++) {
                vec3 a = P[j][i], b = P[j][i + 1], c = P[j + 1][i + 1], d = P[j + 1][i];
                m.quad(a, b, c, d);
                m.quad(d, c, b, a);
            }
    };

    const float PZ = 1.92f;
    for (int s = -1; s <= 1; s += 2) {
        float z = (float)s * PZ;
        float fw = r.r(0.10f, 0.12f);
        float fh = r.r(0.072f, 0.085f);
        m.st = S(0x8A8781, M_STONE, 0.93f);
        m.roundBox(vec3{0.0f, fh, z}, vec3{fw, fh, 0.068f}, 0.018f);
        float pw = r.r(0.046f, 0.050f);
        float pb = 2.0f * fh - 0.012f;
        m.st = S(0x6B4C32, M_WOOD, 0.84f);
        m.roundBox(vec3{0.0f, (pb + 1.90f) * 0.5f, z}, vec3{pw, (1.90f - pb) * 0.5f, pw}, 0.012f);

        float zi = (float)s * (PZ - pw);
        m.st = S(0x7C7268, M_METAL, 0.68f, 0.0f, 0.55f);
        m.cyl(vec3{0.0f, 1.84f, zi + (float)s * 0.006f}, vec3{0.0f, 1.84f, zi - (float)s * 0.070f}, 0.013f, 0.011f, 8, true);
        m.st = S(0x847C72, M_METAL, 0.62f, 0.0f, 0.65f);
        m.cyl(vec3{pw - 0.002f, 1.84f, z}, vec3{pw + 0.010f, 1.84f, z}, 0.013f, 0.013f, 8, true);
        m.cyl(vec3{pw - 0.002f, 0.50f, z}, vec3{pw + 0.010f, 0.50f, z}, 0.012f, 0.012f, 8, true);

        m.st = S(0x3C2A1B, M_WOOD, 0.90f);
        for (int k = 0; k < 2; k++) {
            float cy = r.r(0.30f, 1.45f);
            float hl = r.r(0.04f, 0.11f);
            m.box(vec3{pw + 0.0005f, cy, z + r.r(-0.018f, 0.018f)}, vec3{0.0015f, hl, 0.0022f});
        }
        for (int sx = -1; sx <= 1; sx += 2) {
            float ty = r.r(0.48f, 0.56f);
            float fx = (float)sx * r.r(0.35f, 0.41f);
            float fz = z + r.r(-0.012f, 0.012f);
            m.st = S(0x62462D, M_WOOD, 0.87f);
            m.cyl(vec3{(float)sx * 0.038f, ty, z}, vec3{fx, 0.055f, fz}, 0.026f, 0.032f, 6, true);
            m.st = S(0x5A4029, M_WOOD, 0.89f);
            m.box(vec3{fx, 0.035f, fz}, vec3{0.058f, 0.035f, 0.055f});
        }
    }

    m.st = S(0xD2C2A6, M_CLOTH, 0.92f);
    std::vector<vec3> rope;
    for (int i = 0; i <= 20; i++) {
        float t = (float)i / 20.0f;
        float z = lerp(-L, L, t);
        float bow = std::sin(PI * t);
        float y = ropeY(z) + 0.0025f * bow * std::sin(t * TAU * 3.0f + 0.9f);
        float x = 0.0020f * bow * std::sin(t * TAU * 4.0f + 0.3f);
        rope.push_back(vec3{x, y, z});
    }
    m.tube(rope, 0.008f, 6);
    m.ball(vec3{0.0f, 1.84f, -1.845f}, vec3{0.017f, 0.019f, 0.021f}, 8, 5);
    m.ball(vec3{0.0f, 1.84f,  1.845f}, vec3{0.017f, 0.019f, 0.021f}, 8, 5);

    auto addPeg = [&](float zp) {
        float ry = ropeY(zp);
        float slope = 0.48f * zp / (L * L);
        float ang = -std::atan(slope);
        m.st = S(r.chance(0.5f) ? 0xBF9E70 : 0xC7A77B, M_WOOD, r.r(0.70f, 0.80f));
        m.X = X0 * mTrans(vec3{0.0f, ry, zp}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, ang));
        m.box(vec3{ 0.012f, 0.005f, 0.0f}, vec3{0.006f, 0.036f, 0.0075f});
        m.box(vec3{-0.012f, 0.005f, 0.0f}, vec3{0.006f, 0.036f, 0.0075f});
        m.st = S(0x85888B, M_METAL, 0.55f, 0.0f, 0.85f);
        m.cyl(vec3{-0.0195f, 0.030f, 0.0f}, vec3{0.0195f, 0.030f, 0.0f}, 0.0045f, 0.0045f, 6, true);
        m.X = X0;
    };

    const float SZ = 0.10f;
    const float SW = 1.06f;
    float phA = r.r(0.0f, TAU);
    float phB = r.r(0.0f, TAU);
    m.st = S(0xECE8DD, M_CLOTH, 0.91f);
    auto sheetFront = [&](float u, float v) -> vec3 {
        float w = lerp(SW, 1.00f, v);
        float z = SZ + (u - 0.5f) * w;
        float y = ropeY(z) + 0.002f - v * 0.98f - 0.045f * v * v * std::sin(u * TAU * 1.2f + phA);
        float x = 0.006f + v * (0.070f * std::sin(u * TAU * 2.0f + phA + 0.5f * std::sin(v * 4.0f + phA))
                               + 0.028f * std::sin(u * TAU * 1.25f + phA * 0.7f));
        return vec3{x, y, z};
    };
    auto sheetBack = [&](float u, float v) -> vec3 {
        float w = lerp(SW, 1.00f, v);
        float z = SZ + (u - 0.5f) * w;
        float y = ropeY(z) + 0.002f - v * 0.90f - 0.040f * v * v * std::sin(u * TAU * 1.6f + phB);
        float x = -0.006f - v * (0.062f * std::sin(u * TAU * 1.8f + phB + 0.6f * std::sin(v * 4.2f + phB))
                                + 0.026f * std::sin(u * TAU * 1.1f + phB * 0.8f));
        return vec3{x, y, z};
    };
    auto sheetArch = [&](float u, float v) -> vec3 {
        float z = SZ + (u - 0.5f) * SW;
        float ry = ropeY(z);
        float x = lerp(0.006f, -0.006f, v);
        float y = ry + 0.002f + 0.0065f * std::sin(PI * v);
        return vec3{x, y, z};
    };
    addCloth(8, 6, sheetFront);
    addCloth(8, 6, sheetBack);
    addCloth(8, 2, sheetArch);

    auto buildShirt = [&](float zc, float xoff, int cMain, int cTrim, int cBtn, float ph) {
        auto topAt = [&](float z) -> float { return ropeY(z) - 0.004f; };
        auto bodyW = [&](float v) -> float { return lerp(0.46f, 0.45f, v) - 0.026f * std::sin(PI * v); };
        auto bodyX = [&](float u, float v) -> float {
            return xoff + v * (0.038f * std::sin(u * TAU * 1.5f + ph + 0.50f * std::sin(v * 5.0f + ph))
                             + 0.016f * std::sin(u * TAU * 0.75f + ph * 0.6f));
        };
        auto bodyP = [&](float u, float v) -> vec3 {
            float w = bodyW(v);
            float z = zc + (u - 0.5f) * w;
            float y = topAt(z) - v * 0.62f - 0.014f * v * v * std::sin(u * TAU * 1.5f + ph);
            return vec3{bodyX(u, v), y, z};
        };
        m.st = S(cMain, M_CLOTH, 0.88f);
        addCloth(6, 7, bodyP);
        m.st = S(cTrim, M_CLOTH, 0.90f);
        addCloth(6, 1, [&](float u, float v) -> vec3 {
            vec3 p = bodyP(u, 0.94f + 0.06f * v);
            p.x += 0.0025f * std::sin(PI * v);
            return p;
        });
        for (int s = -1; s <= 1; s += 2) {
            float zIn = zc + (float)s * 0.195f;
            float zOut = zc + (float)s * 0.335f;
            float y0 = ropeY(zc + (float)s * 0.21f) - 0.030f;
            float sph = ph + (float)s * 0.9f;
            auto slP = [&, zIn, zOut, y0, s, sph](float u, float v) -> vec3 {
                float zt = lerp(zIn, zOut, u);
                float z = zt + (float)s * 0.022f * v;
                float y = y0 - 0.032f * u - v * 0.265f - 0.012f * v * v * std::sin(u * TAU * 0.8f + sph);
                float x = xoff + v * (0.026f * std::sin(u * TAU * 0.75f + sph + 0.6f * std::sin(v * 5.0f + sph))
                                     + 0.008f * std::sin(u * PI + sph * 0.7f));
                return vec3{x, y, z};
            };
            m.st = S(cMain, M_CLOTH, 0.88f);
            addCloth(2, 4, slP);
            m.st = S(cTrim, M_CLOTH, 0.90f);
            addCloth(2, 1, [&](float u, float v) -> vec3 {
                vec3 p = slP(u, 0.86f + 0.14f * v);
                p.x += 0.0025f * std::sin(PI * v);
                return p;
            });
        }
        m.st = S(cTrim, M_CLOTH, 0.90f);
        for (int s = -1; s <= 1; s += 2) {
            float z1 = zc + (float)s * 0.008f;
            float z2 = zc + (float)s * 0.092f;
            vec3 a{xoff, topAt(z1), z1};
            vec3 b{xoff, topAt(z2), z2};
            vec3 c{xoff + 0.010f, topAt(z2) - 0.085f, zc + (float)s * 0.062f};
            vec3 d{xoff + 0.006f, topAt(z1) - 0.050f, zc + (float)s * 0.020f};
            m.quad(a, b, c, d);
            m.quad(d, c, b, a);
        }
        m.st = S(cBtn, M_PLAIN, 0.62f);
        for (int k = 0; k < 3; k++) {
            float v = 0.16f + 0.15f * (float)k;
            vec3 p = bodyP(0.5f, v);
            float bx = p.x - 0.002f;
            m.cyl(vec3{bx, p.y, p.z}, vec3{bx + 0.008f, p.y, p.z}, 0.0065f, 0.0065f, 6, true);
        }
    };

    auto buildPants = [&](float zc, float xoff, int cMain, int cBand, float ph) {
        auto topAt = [&](float z) -> float { return ropeY(z) - 0.004f; };
        auto waistP = [&](float u, float v) -> vec3 {
            float w = lerp(0.43f, 0.42f, v);
            float z = zc + (u - 0.5f) * w;
            float y = topAt(z) - v * 0.135f;
            float x = xoff + v * 0.003f * std::sin(u * TAU * 1.0f + ph);
            return vec3{x, y, z};
        };
        m.st = S(cBand, M_CLOTH, 0.90f);
        addCloth(5, 1, waistP);
        for (int s = -1; s <= 1; s += 2) {
            float zLeg = zc + (float)s * 0.108f;
            float lph = ph + (float)s * 0.7f;
            auto legP = [&, zLeg, s, lph](float u, float v) -> vec3 {
                float w = lerp(0.195f, 0.175f, v);
                float z = zLeg + (u - 0.5f) * w + (float)s * 0.012f * v;
                float y = topAt(z) - 0.125f - v * 0.72f - 0.014f * v * v * std::sin(u * TAU * 1.2f + lph);
                float x = xoff + (1.0f - 0.65f * v) * 0.004f * std::sin(u * TAU * 1.0f + lph)
                               + v * (0.034f * std::sin(u * TAU * 1.0f + lph + 0.5f * std::sin(v * 5.0f + lph))
                                    + 0.014f * std::sin(u * TAU * 0.5f + lph * 0.5f));
                return vec3{x, y, z};
            };
            m.st = S(cMain, M_CLOTH, 0.90f);
            addCloth(4, 7, legP);
            m.st = S(cBand, M_CLOTH, 0.92f);
            addCloth(4, 1, [&](float u, float v) -> vec3 {
                vec3 p = legP(u, 0.93f + 0.07f * v);
                p.x += 0.0025f * std::sin(PI * v);
                return p;
            });
        }
        m.st = S(cBand, M_CLOTH, 0.92f);
        for (int k = -1; k <= 1; k++) {
            float zl = zc + (float)k * 0.135f;
            float yl = topAt(zl) - 0.065f;
            m.box(vec3{xoff + 0.001f, yl, zl}, vec3{0.004f, 0.022f, 0.007f});
        }
    };

    buildShirt(-1.45f, 0.006f, 0x8FAFC6, 0x7292A8, 0xE7E0CD, r.r(0.0f, TAU));
    buildPants(-0.80f, -0.006f, 0x3E566E, 0x30455A, r.r(0.0f, TAU));
    buildShirt(1.03f, 0.006f, 0xB0604C, 0x8C4A3B, 0xEDE2CC, r.r(0.0f, TAU));
    buildPants(1.64f, -0.006f, 0x7A7355, 0x635C44, r.r(0.0f, TAU));

    addPeg(-1.615f);
    addPeg(-1.285f);
    addPeg(-0.955f);
    addPeg(-0.645f);
    addPeg(-0.300f);
    addPeg(0.000f);
    addPeg(0.280f);
    addPeg(0.540f);
    addPeg(0.865f);
    addPeg(1.195f);
    addPeg(1.485f);
    addPeg(1.795f);

    m.X = X0;
}
static void dsVegetableBed(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsVegetableBed>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);
    auto shade = [](int c, float k) {
        int cr = (c >> 16) & 255, cg = (c >> 8) & 255, cb = c & 255;
        int nr = (int)(cr * k), ng = (int)(cg * k), nb = (int)(cb * k);
        nr = nr < 0 ? 0 : (nr > 255 ? 255 : nr);
        ng = ng < 0 ? 0 : (ng > 255 ? 255 : ng);
        nb = nb < 0 ? 0 : (nb > 255 ? 255 : nb);
        return (nr << 16) | (ng << 8) | nb;
    };
    auto leaf2 = [&](vec3 a, vec3 b, vec3 c, vec3 d) {
        m.quad(a, b, c, d);
        m.quad(a, d, c, b);
    };
    auto leafAt = [&](vec3 base, vec3 d, float L, float W, float droop) {
        vec3 dn = norm(d);
        vec3 side = cross(dn, vec3{0.0f, 1.0f, 0.0f});
        side = len(side) < 0.05f ? vec3{1.0f, 0.0f, 0.0f} : norm(side);
        vec3 tip = base + dn * L + vec3{0.0f, -droop * L, 0.0f};
        vec3 ml = base + dn * (L * 0.55f) + side * (W * 0.5f) + vec3{0.0f, -droop * L * 0.25f, 0.0f};
        vec3 mr = base + dn * (L * 0.55f) - side * (W * 0.5f) + vec3{0.0f, -droop * L * 0.25f, 0.0f};
        leaf2(base, ml, tip, mr);
    };

    const int wcol = 0x8C6B48;
    m.X = X0;
    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            float px = sx * 0.454f, pz = sz * 0.950f;
            float ph = 0.400f + r.r(0.0f, 0.004f);
            m.st = S(shade(wcol, 0.76f + r.r(0.0f, 0.07f)), M_WOOD, 0.82f);
            m.box(vec3{px, ph * 0.5f, pz}, vec3{0.036f, ph * 0.5f, 0.040f});
            m.box(vec3{px, ph + 0.003f, pz}, vec3{0.043f, 0.006f, 0.047f});
        }
    }
    const float rowY[3] = {0.070f, 0.200f, 0.332f};
    for (int sx = -1; sx <= 1; sx += 2) {
        for (int row = 0; row < 3; ++row) {
            float yc = rowY[row] + r.r(-0.002f, 0.003f);
            float hh = 0.057f + r.r(0.0f, 0.003f);
            m.st = S(shade(wcol, 0.80f + row * 0.045f + r.r(-0.05f, 0.07f)), M_WOOD, 0.80f);
            m.box(vec3{sx * 0.483f, yc, 0.0f}, vec3{0.013f, hh, 0.996f});
        }
    }
    for (int sz = -1; sz <= 1; sz += 2) {
        for (int row = 0; row < 3; ++row) {
            float yc = rowY[row] + r.r(-0.002f, 0.003f);
            float hh = 0.057f + r.r(0.0f, 0.003f);
            m.st = S(shade(wcol, 0.80f + row * 0.045f + r.r(-0.05f, 0.07f)), M_WOOD, 0.80f);
            m.box(vec3{0.0f, yc, sz * 0.983f}, vec3{0.470f, hh, 0.013f});
        }
    }
    m.st = S(0x3A3A3E, M_METAL, 0.52f, 0.0f, 0.8f);
    const float boltZ[4] = {-0.78f, -0.26f, 0.26f, 0.78f};
    for (int sx = -1; sx <= 1; sx += 2) {
        for (int row = 0; row < 3; ++row)
            for (int i = 0; i < 4; ++i)
                m.cyl(vec3{sx * 0.476f, rowY[row], boltZ[i]}, vec3{sx * 0.4995f, rowY[row], boltZ[i]},
                      0.0085f, 0.0085f, 6, true);
    }
    for (int sz = -1; sz <= 1; sz += 2) {
        for (int row = 0; row < 3; ++row)
            for (int i = 0; i < 2; ++i) {
                float bx = i == 0 ? -0.27f : 0.27f;
                m.cyl(vec3{bx, rowY[row], sz * 0.974f}, vec3{bx, rowY[row], sz * 0.9995f},
                      0.0085f, 0.0085f, 6, true);
            }
    }

    m.st = S(0x46311F, M_PLAIN, 0.96f);
    m.box(vec3{0.0f, 0.1775f, 0.0f}, vec3{0.468f, 0.1775f, 0.968f});
    for (int i = 0; i < 10; ++i) {
        float cx = r.r(-0.385f, 0.385f), cz = r.r(-0.88f, 0.88f);
        float rx = r.r(0.035f, 0.08f), rz = r.r(0.035f, 0.08f), ry = r.r(0.012f, 0.024f);
        m.st = S(shade(0x47321F, r.r(0.85f, 1.15f)), M_PLAIN, 0.96f);
        m.ball(vec3{cx, 0.355f + ry * 0.3f, cz}, vec3{rx, ry, rz}, 7, 4);
    }
    for (int i = 0; i < 5; ++i) {
        float cx = r.r(-0.42f, 0.42f), cz = r.r(-0.92f, 0.92f);
        float rx = r.r(0.012f, 0.026f), ry = r.r(0.009f, 0.017f), rz = r.r(0.012f, 0.026f);
        m.st = S(shade(0x8B877A, r.r(0.85f, 1.1f)), M_STONE, 0.72f);
        m.ball(vec3{cx, 0.355f + ry * 0.45f, cz}, vec3{rx, ry, rz}, 6, 4);
    }

    auto pumpkin = [&](float cx, float cz, float rad, float hgt, float yaw) {
        float cy = 0.355f + hgt - 0.012f;
        m.X = X0;
        m.st = S(0xCB6A1D, M_PLAIN, 0.62f);
        m.ball(vec3{cx, cy, cz}, vec3{rad * 0.86f, hgt * 0.97f, rad * 0.86f}, 10, 5);
        for (int k = 0; k < 5; ++k) {
            float a = yaw + k * TAU / 5.0f + r.r(-0.05f, 0.05f);
            m.st = S(shade(0xCB6A1D, r.r(0.86f, 1.08f)), M_PLAIN, 0.62f);
            m.X = X0 * mTrans(vec3{cx + cos(a) * rad * 0.45f, cy, cz + sin(a) * rad * 0.45f})
                     * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, -a));
            m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{rad * 0.55f, hgt, rad * 0.34f}, 7, 4);
        }
        m.X = X0;
        m.st = S(shade(0x5E6C2E, r.r(0.9f, 1.1f)), M_PLAIN, 0.8f);
        m.cyl(vec3{cx, cy + hgt * 0.86f, cz},
              vec3{cx + r.r(-0.012f, 0.012f), cy + hgt * 1.32f, cz + r.r(-0.012f, 0.012f)},
              0.021f, 0.012f, 8, true);
    };
    pumpkin(-0.12f, -0.62f, 0.135f, 0.105f, r.r(0.0f, TAU));
    pumpkin(0.23f, -0.79f, 0.105f, 0.082f, r.r(0.0f, TAU));
    pumpkin(0.17f, -0.40f, 0.082f, 0.066f, r.r(0.0f, TAU));

    m.st = S(shade(0x58743A, r.r(0.9f, 1.08f)), M_PLAIN, 0.8f);
    m.tube(std::vector<vec3>{vec3{-0.04f, 0.360f, -0.56f}, vec3{0.03f, 0.366f, -0.48f}, vec3{0.08f, 0.363f, -0.40f}, vec3{0.14f, 0.366f, -0.38f}}, 0.011f, 5);
    m.tube(std::vector<vec3>{vec3{0.28f, 0.360f, -0.74f}, vec3{0.35f, 0.366f, -0.66f}, vec3{0.36f, 0.362f, -0.55f}, vec3{0.29f, 0.364f, -0.47f}}, 0.011f, 5);
    m.tube(std::vector<vec3>{vec3{-0.20f, 0.360f, -0.66f}, vec3{-0.29f, 0.366f, -0.63f}, vec3{-0.36f, 0.362f, -0.56f}, vec3{-0.34f, 0.364f, -0.46f}}, 0.011f, 5);

    const float pcx[3] = {-0.12f, 0.23f, 0.17f};
    const float pcz[3] = {-0.62f, -0.79f, -0.40f};
    const float prad[3] = {0.135f, 0.105f, 0.082f};
    for (int i = 0; i < 3; ++i) {
        for (int k = 0; k < 4; ++k) {
            float a = r.r(0.0f, TAU);
            float dist = prad[i] * r.r(1.08f, 1.4f) + 0.028f;
            float lx = clampf(pcx[i] + cos(a) * dist, -0.305f, 0.305f);
            float lz = clampf(pcz[i] + sin(a) * dist, -0.79f, -0.37f);
            vec3 base = vec3{lx, 0.353f + r.r(0.0f, 0.006f), lz};
            vec3 dv = vec3{cos(a) * r.r(0.8f, 1.15f), r.r(0.25f, 0.55f), sin(a) * r.r(0.8f, 1.15f)};
            m.st = S(shade(0x3F6E2B, r.r(0.85f, 1.12f)), M_PLAIN, 0.76f);
            leafAt(base, dv, r.r(0.085f, 0.125f), r.r(0.075f, 0.11f), r.r(0.05f, 0.18f));
        }
    }
    for (int k = 0; k < 2; ++k) {
        float lx = r.r(-0.28f, 0.28f), lz = r.r(-0.76f, -0.40f);
        vec3 base = vec3{lx, 0.353f + r.r(0.0f, 0.006f), lz};
        float a = r.r(0.0f, TAU);
        vec3 dv = vec3{cos(a), r.r(0.25f, 0.55f), sin(a)};
        m.st = S(shade(0x3F6E2B, r.r(0.85f, 1.12f)), M_PLAIN, 0.76f);
        leafAt(base, dv, r.r(0.085f, 0.12f), r.r(0.075f, 0.105f), r.r(0.05f, 0.18f));
    }
    for (int k = 0; k < 2; ++k) {
        float bx = k == 0 ? 0.29f : -0.34f;
        float bz = k == 0 ? -0.47f : -0.46f;
        m.st = S(0x5A763A, M_PLAIN, 0.8f);
        m.cyl(vec3{bx, 0.350f, bz}, vec3{bx, 0.435f, bz}, 0.007f, 0.0055f, 5, true);
        m.st = S(0xDDB42A, M_PLAIN, 0.6f);
        vec3 t = vec3{bx, 0.435f, bz};
        leaf2(t + vec3{-0.045f, -0.003f, 0.0f}, t + vec3{0.0f, 0.004f, 0.045f},
              t + vec3{0.045f, -0.003f, 0.0f}, t + vec3{0.0f, 0.004f, -0.045f});
        leaf2(t + vec3{-0.032f, -0.004f, -0.032f}, t + vec3{0.032f, -0.004f, -0.032f},
              t + vec3{0.032f, 0.004f, 0.032f}, t + vec3{-0.032f, 0.004f, 0.032f});
    }

    const float lcx[4] = {-0.25f, 0.25f, -0.24f, 0.26f};
    const float lcz[4] = {-0.15f, -0.10f, 0.13f, 0.18f};
    for (int i = 0; i < 4; ++i) {
        float rad = 0.078f + r.r(-0.006f, 0.008f);
        float hgt = 0.066f + r.r(-0.005f, 0.008f);
        float cy = 0.355f + hgt - 0.012f;
        m.X = X0;
        m.st = S(shade(0x5E8C3B, r.r(0.9f, 1.08f)), M_PLAIN, 0.72f);
        m.ball(vec3{lcx[i], cy, lcz[i]}, vec3{rad, hgt, rad}, 10, 5);
        m.st = S(shade(0x9EC161, r.r(0.94f, 1.06f)), M_PLAIN, 0.7f);
        m.ball(vec3{lcx[i] + r.r(-0.01f, 0.01f), cy + hgt * 0.5f, lcz[i] + r.r(-0.01f, 0.01f)},
               vec3{rad * 0.6f, hgt * 0.62f, rad * 0.6f}, 8, 4);
        float a0 = r.r(0.0f, TAU);
        for (int k = 0; k < 12; ++k) {
            float a = a0 + k * TAU / 12.0f + r.r(-0.14f, 0.14f);
            float br = rad * r.r(0.45f, 0.65f);
            vec3 base = vec3{lcx[i] + cos(a) * br, cy + r.r(-0.55f, 0.55f) * hgt, lcz[i] + sin(a) * br};
            vec3 dv = vec3{cos(a) * r.r(0.85f, 1.15f), r.r(0.25f, 0.7f), sin(a) * r.r(0.85f, 1.15f)};
            m.st = S(shade(0x4E7F31, r.r(0.86f, 1.12f)), M_PLAIN, 0.72f);
            leafAt(base, dv, r.r(0.085f, 0.12f), r.r(0.07f, 0.10f), r.r(0.08f, 0.28f));
        }
    }

    const float tcx[4] = {-0.20f, 0.20f, -0.19f, 0.20f};
    const float tcz[4] = {0.44f, 0.52f, 0.74f, 0.79f};
    for (int i = 0; i < 4; ++i) {
        float bx = tcx[i], bz = tcz[i];
        float lx = r.r(-0.026f, 0.026f), lz = r.r(-0.026f, 0.026f);
        m.X = X0;
        m.st = S(shade(0x9C7C50, r.r(0.88f, 1.06f)), M_WOOD, 0.78f);
        m.cyl(vec3{bx, 0.30f, bz}, vec3{bx + lx, 1.02f + r.r(-0.025f, 0.025f), bz + lz}, 0.014f, 0.011f, 7, true);
        std::vector<vec3> sp;
        for (int k = 0; k < 6; ++k) {
            float t = k / 5.0f;
            float wob = 0.022f * (0.4f + t);
            sp.push_back(vec3{bx + lx * t + r.r(-wob, wob), 0.345f + t * 0.64f, bz + lz * t + r.r(-wob, wob)});
        }
        m.st = S(shade(0x4A7230, r.r(0.9f, 1.06f)), M_PLAIN, 0.76f);
        m.tube(sp, 0.011f, 6);
        for (int b = 0; b < 2; ++b) {
            int k = 1 + r.i(4);
            vec3 p = lerp(sp[k], sp[k + 1], r.r(0.1f, 0.9f));
            float a = r.r(0.0f, TAU);
            vec3 q1 = p + norm(vec3{cos(a), r.r(0.15f, 0.45f), sin(a)}) * 0.030f;
            float a2 = a + r.r(-0.5f, 0.5f);
            vec3 q2 = q1 + norm(vec3{cos(a2), r.r(0.05f, 0.4f), sin(a2)}) * 0.045f;
            m.st = S(shade(0x4A7230, r.r(0.9f, 1.06f)), M_PLAIN, 0.76f);
            m.tube(std::vector<vec3>{p, q1, q2}, 0.006f, 5);
            m.st = S(shade(0x3F7A2E, r.r(0.85f, 1.1f)), M_PLAIN, 0.75f);
            leafAt(q2, vec3{cos(a2) * 0.8f, r.r(0.1f, 0.4f), sin(a2) * 0.8f}, r.r(0.075f, 0.095f), r.r(0.04f, 0.055f), r.r(0.12f, 0.32f));
        }
        for (int k = 0; k < 16; ++k) {
            int j = 1 + r.i(4);
            vec3 p = lerp(sp[j], sp[j + 1], r.r(0.05f, 0.95f));
            float a = r.r(0.0f, TAU);
            vec3 out = vec3{cos(a), 0.0f, sin(a)};
            vec3 dv = vec3{cos(a) * r.r(0.75f, 1.1f), r.r(0.0f, 0.45f), sin(a) * r.r(0.75f, 1.1f)};
            m.st = S(shade(0x3F7A2E, r.r(0.85f, 1.1f)), M_PLAIN, 0.75f);
            leafAt(p + out * 0.008f, dv, r.r(0.07f, 0.098f), r.r(0.04f, 0.06f), r.r(0.12f, 0.35f));
        }
        for (int f = 0; f < 3; ++f) {
            int k = 1 + r.i(4);
            vec3 p = lerp(sp[k], sp[k + 1], r.r(0.15f, 0.85f));
            float a = r.r(0.0f, TAU);
            float rad = r.r(0.032f, 0.045f);
            vec3 fc = p + norm(vec3{cos(a), r.r(-0.25f, 0.1f), sin(a)}) * (rad + 0.004f);
            int fcol = r.chance(0.18f) ? 0xDE8626 : (r.chance(0.18f) ? 0x7FA53C : 0xC62A1E);
            m.st = S(shade(fcol, r.r(0.9f, 1.1f)), M_PLAIN, 0.55f);
            m.ball(fc, vec3{rad, rad * 0.9f, rad}, 8, 5);
            vec3 ft = vec3{fc.x, fc.y + rad * 0.84f, fc.z};
            m.st = S(0x4C7A2E, M_PLAIN, 0.75f);
            leaf2(ft + vec3{-rad * 0.42f, 0.0f, 0.0f}, ft + vec3{0.0f, 0.005f, rad * 0.42f},
                  ft + vec3{rad * 0.42f, 0.0f, 0.0f}, ft + vec3{0.0f, 0.005f, -rad * 0.42f});
        }
    }

    const float scx[3] = {-0.37f, 0.40f, -0.375f};
    const float scz[3] = {-0.88f, 0.02f, 0.36f};
    const float syaw[3] = {0.45f, 0.9f, -0.55f};
    for (int i = 0; i < 3; ++i) {
        float sx = scx[i], sz = scz[i];
        float tilt = r.r(-0.05f, 0.05f);
        m.X = X0 * mTrans(vec3{sx, 0.355f, sz}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, syaw[i] + r.r(-0.08f, 0.08f)))
                 * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, tilt));
        m.st = S(shade(0x7A5B3A, r.r(0.9f, 1.08f)), M_WOOD, 0.8f);
        m.box(vec3{0.0f, 0.14f, 0.0f}, vec3{0.011f, 0.18f, 0.011f});
        m.st = S(shade(0xC6A66C, r.r(0.9f, 1.06f)), M_WOOD, 0.7f);
        m.box(vec3{0.0f, 0.265f, 0.0f}, vec3{0.075f, 0.043f, 0.008f});
        m.st = S(0xE6DCC4, M_PLAIN, 0.6f);
        for (int f = -1; f <= 1; f += 2) {
            float zf = f * 0.0092f;
            leaf2(vec3{-0.06f, 0.237f, zf}, vec3{0.06f, 0.237f, zf}, vec3{0.06f, 0.293f, zf}, vec3{-0.06f, 0.293f, zf});
        }
        m.st = S(0x3B4A34, M_PLAIN, 0.62f);
        for (int f = -1; f <= 1; f += 2) {
            float zf = f * 0.0098f;
            leaf2(vec3{-0.046f, 0.276f, zf}, vec3{0.046f, 0.276f, zf}, vec3{0.046f, 0.284f, zf}, vec3{-0.046f, 0.284f, zf});
            leaf2(vec3{-0.036f, 0.256f, zf}, vec3{0.036f, 0.256f, zf}, vec3{0.036f, 0.262f, zf}, vec3{-0.036f, 0.262f, zf});
        }
    }
    m.X = X0;
}
static void dsRoadworks(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsRoadworks>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;
    auto clip = [](std::vector<vec2> poly, int axis, float val, bool keepGreater) {
        std::vector<vec2> out;
        int n = (int)poly.size();
        for (int i = 0; i < n; ++i) {
            vec2 a = poly[i], b = poly[(i + 1) % n];
            float va = (axis == 0 ? a.x : a.y) - val;
            float vb = (axis == 0 ? b.x : b.y) - val;
            bool ina = keepGreater ? (va >= 0.0f) : (va <= 0.0f);
            bool inb = keepGreater ? (vb >= 0.0f) : (vb <= 0.0f);
            if (ina) out.push_back(a);
            if (ina != inb) {
                float t = va / (va - vb);
                out.push_back(vec2{a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t});
            }
        }
        return out;
    };
    const float zmin = -0.245f, zmax = 0.245f, ymin = 0.54f, ymax = 0.94f;
    std::vector<std::vector<vec2>> stripes;
    for (int i = 0; i < 6; ++i) {
        float c0 = 0.33f + i * 0.15f, c1 = c0 + 0.075f;
        std::vector<vec2> p = {
            vec2{zmin - 1.0f, c0 - (zmin - 1.0f)},
            vec2{zmax + 1.0f, c0 - (zmax + 1.0f)},
            vec2{zmax + 1.0f, c1 - (zmax + 1.0f)},
            vec2{zmin - 1.0f, c1 - (zmin - 1.0f)}
        };
        p = clip(p, 0, zmin, true);
        p = clip(p, 0, zmax, false);
        p = clip(p, 1, ymin, true);
        p = clip(p, 1, ymax, false);
        if (p.size() >= 3) stripes.push_back(p);
    }
    auto emitPoly = [&](float x, const std::vector<vec2>& poly, bool front) {
        int n = (int)poly.size();
        if (n < 3) return;
        auto P = [&](int i) -> vec3 {
            vec2 p = poly[front ? (n - 1 - i) : i];
            return vec3{x, p.y, p.x};
        };
        int i = 1;
        for (; i + 2 < n; i += 2) m.quad(P(0), P(i), P(i + 1), P(i + 2));
        if (i < n - 1) {
            vec3 a = P(0), b = P(i), c = P(i + 1);
            m.quad(a, b, (b + c) * 0.5f, c);
        }
    };
    auto beacon = [&](float zc, float yaw) {
        const mat4 XB = X0 * mTrans(vec3{0, 0, zc}) * mQuat(qaxis(vec3{0, 1, 0}, yaw));
        auto bat = [&](vec3 p, float ry = 0.0f, float rx = 0.0f, float rz = 0.0f) {
            m.X = XB * mTrans(p) * mQuat(qaxis(vec3{0, 1, 0}, ry)) * mQuat(qaxis(vec3{1, 0, 0}, rx)) * mQuat(qaxis(vec3{0, 0, 1}, rz));
        };
        Finish wood = S(0x8a6a45, M_WOOD, 0.78f);
        Finish white = S(0xe6e1d6, M_PLAIN, 0.55f);
        Finish red = S(0xb3221e, M_PLAIN, 0.5f);
        Finish metal = S(0x6e7378, M_METAL, 0.55f, 0.0f, 0.6f);
        Finish rust = S(0x7a4a2a, M_METAL, 0.85f, 0.0f, 0.2f);
        Finish amber = S(0xff9a1e, M_PLAIN, 0.45f, 0.7f);
        m.st = wood;
        bat(vec3{0, 0.515f, 0}); m.box(vec3{0, 0, 0}, vec3{0.0225f, 0.0275f, 0.29f});
        bat(vec3{0, 0.965f, 0}); m.box(vec3{0, 0, 0}, vec3{0.0225f, 0.0275f, 0.29f});
        bat(vec3{0, 0.74f, -0.2675f}); m.box(vec3{0, 0, 0}, vec3{0.0225f, 0.225f, 0.0225f});
        bat(vec3{0, 0.74f, 0.2675f}); m.box(vec3{0, 0, 0}, vec3{0.0225f, 0.225f, 0.0225f});
        float th = 0.3029f, L = 0.5029f;
        bat(vec3{0.105f, 0.27f, -0.24f}, 0.0f, 0.0f, th); m.box(vec3{0, 0, 0}, vec3{0.0225f, L * 0.5f, 0.0225f});
        bat(vec3{0.105f, 0.27f, 0.24f}, 0.0f, 0.0f, th); m.box(vec3{0, 0, 0}, vec3{0.0225f, L * 0.5f, 0.0225f});
        bat(vec3{-0.105f, 0.27f, -0.24f}, 0.0f, 0.0f, -th); m.box(vec3{0, 0, 0}, vec3{0.0225f, L * 0.5f, 0.0225f});
        bat(vec3{-0.105f, 0.27f, 0.24f}, 0.0f, 0.0f, -th); m.box(vec3{0, 0, 0}, vec3{0.0225f, L * 0.5f, 0.0225f});
        bat(vec3{0, 0.025f, -0.24f}); m.box(vec3{0, 0, 0}, vec3{0.22f, 0.025f, 0.03f});
        bat(vec3{0, 0.025f, 0.24f}); m.box(vec3{0, 0, 0}, vec3{0.22f, 0.025f, 0.03f});
        bat(vec3{0, 0.30f, -0.24f}); m.box(vec3{0, 0, 0}, vec3{0.11f, 0.02f, 0.0175f});
        bat(vec3{0, 0.30f, 0.24f}); m.box(vec3{0, 0, 0}, vec3{0.11f, 0.02f, 0.0175f});
        bat(vec3{0, 0.30f, 0}); m.box(vec3{0, 0, 0}, vec3{0.0175f, 0.02f, 0.24f});
        m.st = white;
        bat(vec3{0, 0.74f, 0}); m.box(vec3{0, 0, 0}, vec3{0.0175f, 0.20f, 0.245f});
        m.X = XB;
        m.st = red;
        for (const auto &poly : stripes) {
            emitPoly(0.0185f, poly, true);
            emitPoly(-0.0185f, poly, false);
        }
        m.st = metal;
        for (int sx = -1; sx <= 1; sx += 2) for (int sz = -1; sz <= 1; sz += 2) {
            bat(vec3{sx * 0.22f, 0.025f, sz * 0.24f});
            m.box(vec3{0, 0, 0}, vec3{0.008f, 0.025f, 0.033f});
        }
        for (int sy = -1; sy <= 1; sy += 2) for (int sz = -1; sz <= 1; sz += 2) {
            float y = 0.74f + sy * 0.225f, z = sz * 0.2675f;
            bat(vec3{0.024f, y, z}); m.box(vec3{0, 0, 0}, vec3{0.006f, 0.035f, 0.035f});
            bat(vec3{0.032f, y, z}); m.box(vec3{0, 0, 0}, vec3{0.004f, 0.008f, 0.008f});
            bat(vec3{-0.024f, y, z}); m.box(vec3{0, 0, 0}, vec3{0.006f, 0.035f, 0.035f});
            bat(vec3{-0.032f, y, z}); m.box(vec3{0, 0, 0}, vec3{0.004f, 0.008f, 0.008f});
        }
        m.st = rust;
        bat(vec3{0.06f, 0.052f, -0.24f}); m.box(vec3{0, 0, 0}, vec3{0.04f, 0.004f, 0.032f});
        bat(vec3{-0.07f, 0.052f, 0.24f}); m.box(vec3{0, 0, 0}, vec3{0.035f, 0.004f, 0.032f});
        bat(vec3{0, 0.322f, 0.08f}); m.box(vec3{0, 0, 0}, vec3{0.018f, 0.004f, 0.04f});
        m.st = metal;
        bat(vec3{0, 0.9925f, 0}); m.cyl(vec3{0, 0, 0}, vec3{0, 0.0125f, 0}, 0.055f, 0.05f, 10, true);
        bat(vec3{0, 1.085f, 0}); m.cyl(vec3{0, 0, 0}, vec3{0, 0.01f, 0}, 0.025f, 0.02f, 8, true);
        m.st = amber;
        bat(vec3{0, 1.045f, 0}); m.ball(vec3{0, 0, 0}, vec3{0.042f, 0.048f, 0.042f}, 10, 5);
        m.X = X0;
    };
    beacon(-0.87f, 0.06f);
    beacon(0.87f, -0.05f);
    auto cone = [&](vec3 pos, float yaw) {
        m.X = X0 * mTrans(pos) * mQuat(qaxis(vec3{0, 1, 0}, yaw));
        Finish orange = S(0xe85a1a, M_PLAIN, 0.62f);
        Finish orangeDark = S(0xb84412, M_PLAIN, 0.75f);
        Finish white = S(0xf0ede4, M_PLAIN, 0.45f);
        Finish rubber = S(0x222224, M_RUBBER, 0.85f);
        m.st = rubber;
        m.cyl(vec3{0, 0, 0}, vec3{0, 0.03f, 0}, 0.145f, 0.135f, 8, true);
        m.cyl(vec3{0, 0.03f, 0}, vec3{0, 0.055f, 0}, 0.12f, 0.105f, 8, true);
        m.st = orangeDark;
        m.cyl(vec3{0, 0.055f, 0}, vec3{0, 0.10f, 0}, 0.105f, 0.095f, 12, false);
        m.st = orange;
        m.cyl(vec3{0, 0.10f, 0}, vec3{0, 0.17f, 0}, 0.095f, 0.078f, 12, false);
        m.st = white;
        m.cyl(vec3{0, 0.17f, 0}, vec3{0, 0.24f, 0}, 0.078f, 0.061f, 12, false);
        m.st = orange;
        m.cyl(vec3{0, 0.24f, 0}, vec3{0, 0.31f, 0}, 0.061f, 0.046f, 12, false);
        m.st = white;
        m.cyl(vec3{0, 0.31f, 0}, vec3{0, 0.37f, 0}, 0.046f, 0.034f, 12, false);
        m.st = orange;
        m.cyl(vec3{0, 0.37f, 0}, vec3{0, 0.42f, 0}, 0.034f, 0.022f, 12, true);
        m.X = X0;
    };
    cone(vec3{0.33f, 0, -0.45f}, 0.3f);
    cone(vec3{0.34f, 0, -0.03f}, -0.2f);
    cone(vec3{0.32f, 0, 0.32f}, 0.5f);
    {
        const mat4 XS = X0 * mTrans(vec3{0.350f, 0.002f, 0.62f}) * mQuat(qaxis(vec3{0, 0, 1}, 0.30f));
        Finish steel = S(0x9aa0a4, M_METAL, 0.5f, 0.0f, 0.8f);
        Finish wood = S(0xb08a5a, M_WOOD, 0.75f);
        m.st = steel;
        m.X = XS; m.box(vec3{0, 0.14f, 0}, vec3{0.008f, 0.14f, 0.075f});
        m.X = XS * mTrans(vec3{0.015f, 0.14f, -0.095f}) * mQuat(qaxis(vec3{0, 1, 0}, -0.4f));
        m.box(vec3{0, 0, 0}, vec3{0.008f, 0.13f, 0.035f});
        m.X = XS * mTrans(vec3{0.015f, 0.14f, 0.095f}) * mQuat(qaxis(vec3{0, 1, 0}, 0.4f));
        m.box(vec3{0, 0, 0}, vec3{0.008f, 0.13f, 0.035f});
        m.X = XS; m.box(vec3{0, 0.275f, 0}, vec3{0.012f, 0.015f, 0.085f});
        m.cyl(vec3{0, 0.25f, 0}, vec3{0, 0.36f, 0}, 0.026f, 0.022f, 8, true);
        m.st = wood;
        m.cyl(vec3{0, 0.34f, 0}, vec3{0, 1.05f, 0}, 0.019f, 0.016f, 8, false);
        m.st = steel;
        m.cyl(vec3{0, 1.04f, 0}, vec3{0, 1.075f, 0}, 0.022f, 0.022f, 8, true);
        m.st = wood;
        m.cyl(vec3{0, 1.085f, -0.075f}, vec3{0, 1.085f, 0.075f}, 0.017f, 0.017f, 8, true);
        m.X = X0;
    }
    {
        const mat4 XP = X0 * mTrans(vec3{-0.15f, 0.0f, -0.17f});
        Finish asphalt = S(0x2a2a2d, M_STONE, 0.9f);
        m.st = asphalt;
        m.X = XP;
        m.ball(vec3{0, 0.08f, 0}, vec3{0.28f, 0.08f, 0.32f}, 12, 5);
        m.ball(vec3{-0.01f, 0.13f, -0.01f}, vec3{0.22f, 0.13f, 0.25f}, 12, 6);
        m.ball(vec3{-0.09f, 0.10f, 0.13f}, vec3{0.15f, 0.10f, 0.16f}, 10, 5);
        m.ball(vec3{0.09f, 0.09f, -0.15f}, vec3{0.14f, 0.09f, 0.13f}, 10, 5);
        auto surf = [](float x, float z, float cx, float cz, float rx, float rz, float cy, float ry) {
            float q = 1.0f - ((x - cx) * (x - cx)) / (rx * rx) - ((z - cz) * (z - cz)) / (rz * rz);
            return q > 0.0f ? cy + ry * std::sqrt(q) : 0.0f;
        };
        auto pileH = [&](float x, float z) {
            float h = 0.0f;
            h = std::max(h, surf(x, z, 0.0f, 0.0f, 0.28f, 0.32f, 0.08f, 0.08f));
            h = std::max(h, surf(x, z, -0.01f, -0.01f, 0.22f, 0.25f, 0.13f, 0.13f));
            h = std::max(h, surf(x, z, -0.09f, 0.13f, 0.15f, 0.16f, 0.10f, 0.10f));
            h = std::max(h, surf(x, z, 0.09f, -0.15f, 0.14f, 0.13f, 0.09f, 0.09f));
            return h;
        };
        int cols[4] = {0x242426, 0x303033, 0x3a3a3c, 0x26262a};
        auto chunk = [&](vec3 lp, vec3 half, float ry, float rx, float rz, int col) {
            m.st = S(col, M_STONE, 0.86f + r.r(0.0f, 0.1f));
            m.X = XP * mTrans(lp) * mQuat(qaxis(vec3{0, 1, 0}, ry)) * mQuat(qaxis(vec3{1, 0, 0}, rx)) * mQuat(qaxis(vec3{0, 0, 1}, rz));
            m.box(vec3{0, 0, 0}, half);
        };
        for (int i = 0; i < 10; ++i) {
            float x = r.r(-0.26f, 0.22f), z = r.r(-0.30f, 0.22f);
            vec3 half = vec3{r.r(0.035f, 0.075f), r.r(0.025f, 0.055f), r.r(0.035f, 0.08f)};
            float ry = r.r(0.0f, TAU), rx = r.r(-0.3f, 0.3f), rz = r.r(-0.3f, 0.3f);
            float ve = half.y + (std::abs(rx) + std::abs(rz)) * (half.x + half.z) * 0.5f;
            float y = std::max(ve, pileH(x, z) + half.y * 0.35f);
            chunk(vec3{x, y, z}, half, ry, rx, rz, cols[r.i(4)]);
        }
        for (int i = 0; i < 6; ++i) {
            float x = r.r(-0.28f, 0.20f), z = r.r(-0.34f, 0.26f);
            vec3 half = vec3{r.r(0.03f, 0.06f), r.r(0.02f, 0.045f), r.r(0.03f, 0.065f)};
            float ry = r.r(0.0f, TAU), rx = r.r(-0.25f, 0.25f), rz = r.r(-0.25f, 0.25f);
            float ve = half.y + (std::abs(rx) + std::abs(rz)) * (half.x + half.z) * 0.5f;
            float y = std::max(ve, pileH(x, z) + half.y * 0.35f);
            chunk(vec3{x, y, z}, half, ry, rx, rz, cols[r.i(4)]);
        }
        for (int i = 0; i < 4; ++i) {
            float x = r.r(-0.32f, 0.28f), z = r.r(-0.36f, 0.28f);
            vec3 half = vec3{r.r(0.012f, 0.025f), r.r(0.008f, 0.018f), r.r(0.012f, 0.028f)};
            float ry = r.r(0.0f, TAU);
            chunk(vec3{x, half.y, z}, half, ry, 0.0f, 0.0f, cols[r.i(4)]);
        }
        m.X = X0;
    }
    m.X = X0;
}

static void dsLumberStack(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsLumberStack>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);
    const float th = 0.055f;
    const float bw = 0.186f;
    const float pitch = 0.198f;
    const float sp = 0.025f;
    const float yBase = 0.096f;
    const float strapT = 0.004f;

    auto tint = [&](int base, int v) {
        int R = ((base >> 16) & 255) + r.i(2 * v + 1) - v;
        int G = ((base >> 8) & 255) + r.i(2 * v + 1) - v;
        int B = (base & 255) + r.i(2 * v + 1) - v;
        return (R << 16) | (G << 8) | B;
    };
    auto endColor = [](int c) {
        int R = (((c >> 16) & 255) * 80) / 100;
        int G = (((c >> 8) & 255) * 76) / 100;
        int B = ((c & 255) * 70) / 100;
        return (R << 16) | (G << 8) | B;
    };

    for (int i = 0; i < 14; ++i) {
        float yb = yBase + float(i) * th + float(i / 4) * sp;
        float yc = yb + th * 0.5f;
        for (int j = 0; j < 6; ++j) {
            bool outer = (j == 0 || j == 5);
            float dir = (j == 0) ? -1.0f : 1.0f;
            float len = 3.570f + r.r(-0.012f, 0.016f);
            float hx = len * 0.5f;
            float xc = r.r(-0.004f, 0.004f);
            float zc = -0.495f + float(j) * pitch;
            if (outer) zc += dir * r.r(0.0062f, 0.0072f);
            else zc += r.r(-0.003f, 0.003f);
            float yaw = outer ? 0.0f : r.r(-0.0015f, 0.0015f);
            float phase = 0.0045f + r.r(0.0f, 0.0018f);

            int pk = r.i(14);
            int base = 0xC8A36A;
            if (pk == 0) base = 0xD2AC75;
            else if (pk == 1) base = 0xB98F59;
            else if (pk < 4) base = 0xCEA870;
            int col = tint(base, 7);

            m.X = X0 * mTrans(vec3{xc, yc, zc}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, yaw));
            m.st = S(col, M_WOOD, r.r(0.58f, 0.76f), 0.f, 0.f);
            m.roundBox(vec3{0.f, 0.f, 0.f}, vec3{hx, th * 0.5f, bw * 0.5f}, phase);

            float ey = th * 0.5f - phase;
            float ez = bw * 0.5f - phase;
            float ex = hx + 0.0006f;
            m.st = S(endColor(col), M_WOOD, r.r(0.80f, 0.92f), 0.f, 0.f);
            m.quad(vec3{ex, -ey, -ez}, vec3{ex, ey, -ez}, vec3{ex, ey, ez}, vec3{ex, -ey, ez});
            float nx = -hx - 0.0006f;
            m.quad(vec3{nx, -ey, ez}, vec3{nx, ey, ez}, vec3{nx, ey, -ez}, vec3{nx, -ey, -ez});

            if (r.chance(0.20f)) {
                float cw = 0.0022f + r.r(0.f, 0.0018f);
                float ch = ey * r.r(0.9f, 1.65f);
                float yTop = ey;
                float yBot = ey - ch;
                float cz = r.r(-0.75f * ez, 0.75f * ez);
                float cx = hx + 0.0011f;
                m.st = S(0x4A3421, M_WOOD, 0.9f, 0.f, 0.f);
                m.quad(vec3{cx, yBot, cz - cw * 0.5f}, vec3{cx, yTop, cz - cw * 0.5f}, vec3{cx, yTop, cz + cw * 0.5f}, vec3{cx, yBot, cz + cw * 0.5f});
            }
        }
    }

    for (int k = 0; k < 3; ++k) {
        float yc = yBase + float(4 * k + 4) * th + float(k) * sp + sp * 0.5f;
        for (int sx = 0; sx < 3; ++sx) {
            float xc = -1.30f + float(sx) * 1.30f + r.r(-0.018f, 0.018f);
            float hz = 0.582f + r.r(-0.008f, 0.008f);
            float hx = 0.025f + r.r(-0.0025f, 0.0025f);
            float zc = r.r(-0.003f, 0.003f);
            float yaw = r.r(-0.012f, 0.012f);
            float phase = 0.0032f + r.r(0.0f, 0.0012f);
            int base = (r.i(4) == 0) ? 0xD8B680 : 0xCCA56D;
            int col = tint(base, 6);

            m.X = X0 * mTrans(vec3{xc, yc, zc}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, yaw));
            m.st = S(col, M_WOOD, r.r(0.68f, 0.80f), 0.f, 0.f);
            m.roundBox(vec3{0.f, 0.f, 0.f}, vec3{hx, sp * 0.5f, hz}, phase);

            float ex = hx - phase;
            float ey = sp * 0.5f - phase;
            float ez = hz + 0.0005f;
            m.st = S(endColor(col), M_WOOD, r.r(0.80f, 0.92f), 0.f, 0.f);
            m.quad(vec3{-ex, -ey, ez}, vec3{ex, -ey, ez}, vec3{ex, ey, ez}, vec3{-ex, ey, ez});
            m.quad(vec3{ex, -ey, -ez}, vec3{-ex, -ey, -ez}, vec3{-ex, ey, -ez}, vec3{ex, ey, -ez});
        }
    }

    for (int b = 0; b < 3; ++b) {
        float xc = -1.30f + float(b) * 1.30f;
        bool outerB = (b != 1);
        float botY = outerB ? strapT : 0.0f;
        float hy = (yBase - botY) * 0.5f;
        float yc = botY + hy;
        float hx = 0.050f + r.r(-0.002f, 0.002f);
        float hz = 0.5945f + r.r(0.0f, 0.0015f);
        float phase = 0.008f + r.r(0.0f, 0.002f);
        int pk = r.i(6);
        int base = pk < 2 ? 0x866544 : (pk < 4 ? 0x775838 : 0x8C6B48);
        int col = tint(base, 5);

        m.X = X0 * mTrans(vec3{xc, yc, 0.f});
        m.st = S(col, M_WOOD, r.r(0.80f, 0.92f), 0.f, 0.f);
        m.roundBox(vec3{0.f, 0.f, 0.f}, vec3{hx, hy, hz}, phase);

        float ex = hx - phase;
        float ey = hy - phase;
        float ez = hz + 0.0005f;
        m.st = S(endColor(col), M_WOOD, r.r(0.82f, 0.94f), 0.f, 0.f);
        m.quad(vec3{-ex, -ey, ez}, vec3{ex, -ey, ez}, vec3{ex, ey, ez}, vec3{-ex, ey, ez});
        m.quad(vec3{ex, -ey, -ez}, vec3{-ex, -ey, -ez}, vec3{-ex, ey, -ez}, vec3{ex, ey, -ez});
    }

    for (int s = 0; s < 2; ++s) {
        float sx = (s == 0) ? -1.30f : 1.30f;
        int mcol = tint((s == 0) ? 0x8E9497 : 0x878D90, 4);
        m.X = X0;
        m.st = S(mcol, M_METAL, 0.50f + r.r(-0.02f, 0.06f), 0.f, 0.78f);
        m.box(vec3{sx, 0.943f, 0.f}, vec3{0.018f, 0.002f, 0.598f});
        m.box(vec3{sx, 0.002f, 0.f}, vec3{0.018f, 0.002f, 0.598f});
        m.box(vec3{sx, 0.4725f, 0.596f}, vec3{0.018f, 0.4685f, 0.002f});
        m.box(vec3{sx, 0.4725f, -0.596f}, vec3{0.018f, 0.4685f, 0.002f});

        float sealZ = (s == 0 ? 0.24f : -0.19f) + r.r(-0.04f, 0.04f);
        int scol = tint(0x6E7478, 3);
        m.st = S(scol, M_METAL, 0.57f, 0.f, 0.88f);
        m.box(vec3{sx, 0.94675f, sealZ}, vec3{0.022f, 0.00175f, 0.038f});
        for (int k = -1; k <= 1; ++k) {
            m.box(vec3{sx, 0.9491f, sealZ + float(k) * 0.012f}, vec3{0.014f, 0.0006f, 0.0024f});
        }
    }

    m.X = X0;
}

static void dsTarpCar(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsTarpCar>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;
    float ph[10];
    for (int i = 0; i < 10; ++i) ph[i] = r.r(0.f, TAU);

    auto prof = [](const float* xs, const float* ys, int n, float x) -> float {
        if (x <= xs[0]) return ys[0];
        if (x >= xs[n-1]) return ys[n-1];
        int i = 0;
        while (i + 2 < n && x > xs[i+1]) ++i;
        float dx = xs[i+1] - xs[i];
        float t = (x - xs[i]) / dx;
        float m0 = (i > 0) ? (ys[i+1] - ys[i-1]) / (xs[i+1] - xs[i-1]) : (ys[1] - ys[0]) / (xs[1] - xs[0]);
        float m1 = (i + 2 < n) ? (ys[i+2] - ys[i]) / (xs[i+2] - xs[i]) : (ys[n-1] - ys[n-2]) / (xs[n-1] - xs[n-2]);
        float t2 = t*t, t3 = t2*t;
        float y = (2.f*t3 - 3.f*t2 + 1.f)*ys[i] + (t3 - 2.f*t2 + t)*dx*m0
                + (-2.f*t3 + 3.f*t2)*ys[i+1] + (t3 - t2)*dx*m1;
        return clampf(y, std::min(ys[i], ys[i+1]), std::max(ys[i], ys[i+1]));
    };

    const float hcx[] = {-2.30f,-2.12f,-1.85f,-1.50f,-1.22f,-1.02f,-0.74f,-0.40f,-0.10f,0.22f,0.40f,0.62f,0.80f,0.97f,1.25f,1.62f,1.98f,2.14f,2.30f};
    const float hcy[] = {0.700f,0.780f,0.855f,0.915f,0.945f,1.040f,1.298f,1.330f,1.338f,1.336f,1.316f,1.180f,1.040f,0.940f,0.900f,0.848f,0.796f,0.772f,0.700f};
    const float hsx[] = {-2.30f,-2.12f,-1.85f,-1.50f,-1.22f,-0.90f,-0.50f,0.10f,0.50f,0.85f,1.10f,1.50f,1.90f,2.12f,2.30f};
    const float hsy[] = {0.600f,0.685f,0.775f,0.840f,0.885f,0.915f,0.925f,0.925f,0.915f,0.895f,0.855f,0.790f,0.730f,0.685f,0.600f};
    const float wbx[] = {-2.30f,-2.15f,-1.95f,-1.60f,-1.20f,-0.60f,0.00f,0.60f,1.10f,1.60f,1.95f,2.15f,2.30f};
    const float wby[] = {0.690f,0.752f,0.798f,0.830f,0.840f,0.844f,0.846f,0.844f,0.838f,0.826f,0.792f,0.752f,0.690f};
    const float wrx[] = {-2.30f,-2.12f,-1.60f,-1.22f,-0.74f,-0.20f,0.30f,0.42f,0.75f,0.97f,1.50f,2.00f,2.30f};
    const float wry[] = {0.440f,0.500f,0.545f,0.575f,0.600f,0.605f,0.600f,0.592f,0.552f,0.524f,0.500f,0.474f,0.440f};
    const float dcx[] = {-2.30f,-2.12f,-1.60f,-1.22f,-0.80f,-0.30f,0.30f,0.45f,0.85f,1.05f,1.60f,2.00f,2.30f};
    const float dcy[] = {0.015f,0.020f,0.030f,0.040f,0.060f,0.062f,0.062f,0.060f,0.048f,0.035f,0.025f,0.020f,0.015f};

    auto mixf = [](float a, float b, float t) { return a + (b - a)*t; };
    auto hemF = [&](float x, float z) -> float {
        float w1 = 0.5f + 0.5f*std::sin(5.6f*x + 1.5f*std::sin(2.7f*z + ph[4]) + ph[5]);
        float w2 = 0.5f + 0.5f*std::sin(11.3f*x + 1.1f*std::sin(4.9f*z + ph[6]) + ph[7]);
        return 0.002f + 0.026f*w1 + 0.010f*w2;
    };
    auto ridge = [](float x, float z, float ax, float az, float bx, float bz, float amp, float wid) -> float {
        float dx = bx - ax, dz = bz - az;
        float s = clampf(((x-ax)*dx + (z-az)*dz) / (dx*dx + dz*dz), 0.f, 1.f);
        float ex = x - (ax + dx*s), ez = z - (az + dz*s);
        float d2 = ex*ex + ez*ez;
        float env = std::sin(PI*s);
        return amp*env*env*std::exp(-d2 / (wid*wid));
    };
    auto pat = [&](float xx) -> float {
        return 0.56f*std::sin(18.5f*xx + ph[0] + 0.80f*std::sin(3.9f*xx + ph[1]))
             + 0.26f*std::sin(29.0f*xx + ph[2] + 0.55f*std::sin(6.3f*xx + ph[3]))
             + 0.18f*std::sin(11.5f*xx + ph[6]);
    };

    const float L = 2.30f, uc = 0.86f, Vs = 2.f/3.f;
    const float cA = 1.2757f, cB = -0.2757f;
    auto surf = [&](float u, float v) -> vec3 {
        float U = 2.f*u - 1.f;
        float a = std::fabs(U);
        float su = (U < 0.f) ? -1.f : 1.f;
        float x = su * L * (cA*a + cB*a*a*a);
        float hc = prof(hcx, hcy, 19, x);
        float hs = prof(hsx, hsy, 15, x);
        float wb = prof(wbx, wby, 13, x);
        float wr = prof(wrx, wry, 13, x);
        float hr = hc - prof(dcx, dcy, 13, x);
        float V = 2.f*v - 1.f;
        float b = std::fabs(V);
        float sv = (V < 0.f) ? -1.f : 1.f;
        float z, y, hem;
        if (b <= Vs) {
            float q = b / Vs;
            float qr = clampf(wr / wb, 0.30f, 0.92f);
            z = sv * wb * q;
            float ycs;
            if (q <= qr) {
                float t = q / qr;
                ycs = hc - (hc - hr)*t*t;
            } else {
                float t = (q - qr) / (1.f - qr);
                t = t*t*(3.f - 2.f*t);
                ycs = hr + (hs - hr)*t;
            }
            float rz1 = ridge(x, z, 0.42f, 0.59f*sv, 1.98f, 0.65f*sv, 0.013f, 0.10f);
            float rz2 = ridge(x, z, 0.40f, 0.60f*sv, 0.95f, 0.77f*sv, 0.011f, 0.085f);
            float rz3 = ridge(x, z, -0.72f, 0.59f*sv, -1.98f, 0.63f*sv, 0.013f, 0.10f);
            float rz4 = ridge(x, z, -0.70f, 0.60f*sv, -1.22f, 0.77f*sv, 0.011f, 0.085f);
            float wav = 0.0045f*std::sin(7.3f*x + 4.1f*z + ph[8])
                      + 0.0032f*std::sin(13.7f*x - 6.2f*z + ph[9]);
            float fade = 1.f - q*q*q*q;
            y = ycs + (rz1 + rz2 + rz3 + rz4 + wav)*fade;
            hem = hemF(x, z);
            if (y > 1.35f) y = 1.35f;
        } else {
            float t = (b - Vs) / (1.f - Vs);
            float roll = std::sin(clampf(t*2.5f, 0.f, 1.f) * (PI*0.5f));
            float out = 0.009f*roll + 0.005f*t*t;
            float ssT = t*t*(3.f - 2.f*t);
            float env = std::pow(ssT, 0.80f);
            float bias = (sv < 0.f) ? 0.f : 0.47f;
            float mod = 0.86f + 0.14f*std::sin(2.1f*x + ph[7] + (sv < 0.f ? 0.f : 1.3f));
            float amp = 0.043f * env * (0.72f + 0.28f*t) * mod;
            z = sv * clampf(wb + out + amp*pat(x + bias), 0.f, 0.904f);
            hem = hemF(x, z);
            y = hs*(1.f - t) + hem*t;
        }
        if (a > uc) {
            float tau = (a - uc) / (1.f - uc);
            float e = tau*tau*(3.f - 2.f*tau);
            y = (1.f - e)*y + e*hem;
        }
        return vec3{x, y, z};
    };

    auto derivs = [&](float u, float v, vec3 &Pu, vec3 &Pv) {
        float e = 0.004f;
        Pu = (surf(u + e, v) - surf(u - e, v)) * (0.5f / e);
        Pv = (surf(u, v + e) - surf(u, v - e)) * (0.5f / e);
    };
    auto surfN = [&](float u, float v) -> vec3 {
        vec3 Pu, Pv;
        derivs(u, v, Pu, Pv);
        return norm(cross(Pv, Pu));
    };
    auto tape = [&](float u0, float v0, float u1, float v1, float width) {
        float um = 0.5f*(u0 + u1), vm = 0.5f*(v0 + v1);
        vec3 Pu, Pv;
        derivs(um, vm, Pu, Pv);
        float du = u1 - u0, dv = v1 - v0;
        float dl = std::sqrt(du*du + dv*dv);
        float pu = -dv/dl, pv = du/dl;
        vec3 W = Pu*pu + Pv*pv;
        float sc = (width*0.5f) / std::max(0.05f, std::sqrt(W.x*W.x + W.y*W.y + W.z*W.z));
        float ou = pu*sc, ov = pv*sc;
        vec3 A[6], B[6];
        for (int k = 0; k < 6; ++k) {
            float s = k / 5.f;
            float uu = u0 + du*s, vv = v0 + dv*s;
            vec3 pa = surf(uu + ou, vv + ov);
            vec3 pb = surf(uu - ou, vv - ov);
            A[k] = pa + surfN(uu + ou, vv + ov)*0.0018f;
            B[k] = pb + surfN(uu - ou, vv - ov)*0.0018f;
        }
        for (int k = 0; k < 5; ++k) {
            m.quad(A[k], A[k+1], B[k+1], B[k]);
            m.quad(B[k], B[k+1], A[k+1], A[k]);
        }
    };
    auto eyelet = [&](float u, float v) {
        vec3 P = surf(u, v);
        vec3 N = surfN(u, v);
        vec3 Pu, Pv;
        derivs(u, v, Pu, Pv);
        vec3 T1 = norm(Pu);
        vec3 T2 = norm(cross(N, T1));
        vec3 C = P + N*0.0012f;
        const float ro = 0.030f, ri = 0.017f;
        for (int k = 0; k < 8; ++k) {
            float a0 = (k / 8.f)*TAU, a1 = ((k + 1) / 8.f)*TAU;
            vec3 d0 = T1*std::cos(a0) + T2*std::sin(a0);
            vec3 d1 = T1*std::cos(a1) + T2*std::sin(a1);
            m.quad(C + d0*ro, C + d1*ro, C + d1*ri, C + d0*ri);
        }
    };

    const int NX = 120, NV = 30;
    std::vector<vec3> P((NX + 1)*(NV + 1));
    auto idx = [&](int i, int j) { return i*(NV + 1) + j; };
    for (int i = 0; i <= NX; ++i)
        for (int j = 0; j <= NV; ++j)
            P[idx(i, j)] = surf((float)i / NX, (float)j / NV);

    const float Yrope = 0.175f;
    const float uF = 0.5f*(1.f + uc), uR = 1.f - uF;
    const float vL = 0.5f*(1.f - Vs), vR = 1.f - vL;
    auto rootV = [&](float u, bool left) -> float {
        float lo = left ? 0.f : vR, hi = left ? vL : 1.f;
        for (int k = 0; k < 18; ++k) {
            float md = 0.5f*(lo + hi);
            float yy = surf(u, md).y;
            if (left) { if (yy < Yrope) lo = md; else hi = md; }
            else { if (yy > Yrope) lo = md; else hi = md; }
        }
        return 0.5f*(lo + hi);
    };
    auto rootUf = [&](float v) -> float {
        float lo = uF, hi = 1.f;
        for (int k = 0; k < 18; ++k) {
            float md = 0.5f*(lo + hi);
            if (surf(md, v).y > Yrope) lo = md; else hi = md;
        }
        return 0.5f*(lo + hi);
    };
    auto rootUr = [&](float v) -> float {
        float lo = 0.f, hi = uR;
        for (int k = 0; k < 18; ++k) {
            float md = 0.5f*(lo + hi);
            if (surf(md, v).y < Yrope) lo = md; else hi = md;
        }
        return 0.5f*(lo + hi);
    };
    float uFL = rootUf(vL), uFR = rootUf(vR);
    float uRL = rootUr(vL), uRR = rootUr(vR);
    std::vector<vec2> uvs;
    uvs.reserve(50);
    const int NL = 20, NF = 5, NR = 20, NB = 5;
    for (int k = 0; k < NL; ++k) {
        float s = k / (float)NL;
        s = s*s*(3.f - 2.f*s);
        float u = mixf(uRL, uFL, s);
        uvs.push_back(vec2{u, rootV(u, true)});
    }
    for (int k = 0; k < NF; ++k) {
        float v = mixf(vL, vR, k / (float)NF);
        uvs.push_back(vec2{rootUf(v), v});
    }
    for (int k = 0; k < NR; ++k) {
        float s = k / (float)NR;
        s = s*s*(3.f - 2.f*s);
        float u = mixf(uFR, uRR, s);
        uvs.push_back(vec2{u, rootV(u, false)});
    }
    for (int k = 0; k < NB; ++k) {
        float v = mixf(vR, vL, k / (float)NB);
        uvs.push_back(vec2{rootUr(v), v});
    }
    std::vector<vec3> rope;
    rope.reserve(uvs.size() + 1);
    for (const vec2 &q : uvs) {
        vec3 p = surf(q.x, q.y);
        rope.push_back(p + surfN(q.x, q.y)*0.0095f);
    }
    rope.push_back(rope[0]);

    m.X = X0;
    m.st = S(0x4F6C7A, M_CLOTH, 0.86f, 0.f, 0.f);
    for (int i = 0; i < NX; ++i)
        for (int j = 0; j < NV; ++j)
            m.quad(P[idx(i, j)], P[idx(i, j+1)], P[idx(i+1, j+1)], P[idx(i+1, j)]);

    m.st = S(0xE7B62A, M_CLOTH, 0.55f, 0.f, 0.f);
    tape(0.800f, 0.560f, 0.835f, 0.700f, 0.065f);
    tape(0.200f, 0.045f, 0.235f, 0.105f, 0.065f);

    m.st = S(0x666A6E, M_METAL, 0.50f, 0.f, 0.65f);
    const int ei[10] = {3, 8, 13, 17, 22, 27, 32, 37, 41, 47};
    for (int e = 0; e < 10; ++e) {
        vec2 q = uvs[ei[e]];
        eyelet(q.x, q.y);
    }

    m.st = S(0xC2BCAA, M_CLOTH, 0.82f, 0.f, 0.f);
    m.tube(rope, 0.011f, 5);
    m.X = X0;
}

static void dsScaffoldBay(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsScaffoldBay>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);
    const float PX = 1.14f, PZ = 0.37f, PR = 0.025f;
    auto railX = [&](float y, float z, float x0, float x1, float rad) {
        m.cyl(vec3{x0, y, z}, vec3{x1, y, z}, rad, rad, 10, true);
    };
    auto railZ = [&](float x, float y, float z0, float z1, float rad) {
        m.cyl(vec3{x, y, z0}, vec3{x, y, z1}, rad, rad, 10, true);
    };

    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            float x = sx * PX;
            float z = sz * PZ;
            m.st = S(0x475057 + r.i(2) * 0x030405, M_METAL, r.r(0.62f, 0.78f), 0.0f, 0.52f);
            m.box(vec3{x, 0.014f, z}, vec3{0.10f, 0.014f, 0.075f});
            m.st = S(0x7C8388, M_METAL, 0.55f, 0.0f, 0.75f);
            m.cyl(vec3{x - 0.065f, 0.026f, z + sz * 0.047f}, vec3{x - 0.065f, 0.040f, z + sz * 0.047f}, 0.008f, 0.008f, 6, true);
            m.cyl(vec3{x + 0.065f, 0.026f, z + sz * 0.047f}, vec3{x + 0.065f, 0.040f, z + sz * 0.047f}, 0.008f, 0.008f, 6, true);
            m.st = S(0x9A9DA0, M_METAL, 0.50f, 0.0f, 0.68f);
            m.cyl(vec3{x, 0.026f, z}, vec3{x, 0.235f, z}, 0.016f, 0.016f, 10, true);
            m.st = S(0x565C62, M_METAL, 0.58f, 0.0f, 0.66f);
            m.cyl(vec3{x, 0.026f, z}, vec3{x, 0.086f, z}, 0.031f, 0.031f, 10, true);
            m.cyl(vec3{x, 0.115f, z}, vec3{x, 0.155f, z}, 0.023f, 0.023f, 8, true);
            m.st = S(0x72787D, M_METAL, 0.54f, 0.0f, 0.72f);
            m.cyl(vec3{x - 0.092f, 0.178f, z}, vec3{x + 0.092f, 0.178f, z}, 0.007f, 0.007f, 8, true);
            m.st = S(0x8D9499, M_METAL, 0.54f, 0.0f, 0.78f);
            m.cyl(vec3{x, 0.20f, z}, vec3{x, 3.976f, z}, PR, PR, 12, true);
        }
    }

    const float collarY[7] = {0.42f, 1.50f, 2.07f, 2.57f, 2.95f, 3.47f, 3.91f};
    m.st = S(0x596168, M_METAL, 0.56f, 0.0f, 0.68f);
    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            float x = sx * PX;
            float z = sz * PZ;
            for (int j = 0; j < 7; ++j) {
                float y = collarY[j];
                m.cyl(vec3{x, y - 0.048f, z}, vec3{x, y + 0.048f, z}, 0.034f, 0.034f, 8, true);
            }
        }
    }

    m.st = S(0x8F969B, M_METAL, 0.54f, 0.0f, 0.80f);
    const float fullY[3] = {0.42f, 1.50f, 2.95f};
    for (int i = 0; i < 3; ++i) {
        railX(fullY[i], -PZ, -1.15f, 1.15f, 0.024f);
        railX(fullY[i], PZ, -1.15f, 1.15f, 0.024f);
    }
    const float guardY[4] = {2.07f, 2.57f, 3.47f, 3.976f};
    for (int i = 0; i < 4; ++i) {
        railX(guardY[i], -PZ, -1.15f, 1.15f, 0.024f);
        railX(guardY[i], PZ, -1.15f, -0.34f, 0.024f);
        railX(guardY[i], PZ, 0.34f, 1.15f, 0.024f);
    }

    railZ(-PX, 0.42f, -0.395f, 0.395f, 0.024f);
    railZ(PX, 0.42f, -0.395f, 0.395f, 0.024f);
    const float deckY[2] = {1.50f, 2.95f};
    for (int i = 0; i < 2; ++i) {
        railZ(-PX, deckY[i], -0.395f, 0.395f, 0.024f);
        railZ(0.0f, deckY[i], -0.395f, 0.395f, 0.024f);
        railZ(PX, deckY[i], -0.395f, 0.395f, 0.024f);
    }
    for (int i = 0; i < 4; ++i) {
        railZ(-PX, guardY[i], -0.395f, 0.395f, 0.024f);
        railZ(PX, guardY[i], -0.395f, 0.395f, 0.024f);
    }

    m.st = S(0x596168, M_METAL, 0.56f, 0.0f, 0.68f);
    for (int i = 0; i < 2; ++i) {
        for (int sz = -1; sz <= 1; sz += 2) {
            float z = sz * PZ;
            m.cyl(vec3{0.0f, deckY[i] - 0.045f, z}, vec3{0.0f, deckY[i] + 0.045f, z}, 0.033f, 0.033f, 8, true);
        }
    }

    m.st = S(0x8F969B, M_METAL, 0.54f, 0.0f, 0.78f);
    for (int sx = -1; sx <= 1; sx += 2) {
        float x = sx * 0.34f;
        m.cyl(vec3{x, 1.50f, PZ}, vec3{x, 3.976f, PZ}, 0.022f, 0.022f, 10, true);
    }
    m.st = S(0x596168, M_METAL, 0.56f, 0.0f, 0.68f);
    for (int sx = -1; sx <= 1; sx += 2) {
        float x = sx * 0.34f;
        for (int i = 0; i < 2; ++i) {
            float y = deckY[i];
            m.cyl(vec3{x, y - 0.045f, PZ}, vec3{x, y + 0.045f, PZ}, 0.032f, 0.032f, 8, true);
        }
    }

    m.st = S(0x7C6556 + r.i(2) * 0x050403, M_METAL, r.r(0.72f, 0.86f), 0.0f, 0.40f);
    const float bz = -0.428f;
    m.cyl(vec3{-PX, 0.42f, bz}, vec3{PX, 1.50f, bz}, 0.015f, 0.015f, 8, true);
    m.cyl(vec3{PX, 1.50f, bz}, vec3{-PX, 2.95f, bz}, 0.015f, 0.015f, 8, true);
    m.st = S(0x4E555B, M_METAL, 0.58f, 0.0f, 0.62f);
    m.cyl(vec3{-PX, 0.42f, -PZ}, vec3{-PX, 0.42f, bz}, 0.018f, 0.018f, 8, true);
    m.cyl(vec3{PX, 1.50f, -PZ}, vec3{PX, 1.50f, bz}, 0.018f, 0.018f, 8, true);
    m.cyl(vec3{-PX, 2.95f, -PZ}, vec3{-PX, 2.95f, bz}, 0.018f, 0.018f, 8, true);
    m.st = S(0x7C6556 + r.i(2) * 0x050403, M_METAL, r.r(0.72f, 0.86f), 0.0f, 0.40f);
    m.cyl(vec3{-1.177f, 0.42f, -PZ}, vec3{-1.177f, 1.50f, PZ}, 0.015f, 0.015f, 8, true);
    m.cyl(vec3{1.177f, 0.42f, PZ}, vec3{1.177f, 1.50f, -PZ}, 0.015f, 0.015f, 8, true);

    const float zc[4] = {-0.255f, -0.085f, 0.085f, 0.255f};
    for (int lvl = 0; lvl < 2; ++lvl) {
        float ysup = deckY[lvl];
        float yc = ysup + 0.024f + 0.0225f;
        float ytop = ysup + 0.024f + 0.045f;
        for (int i = 0; i < 4; ++i) {
            float ovL = r.r(0.025f, 0.105f);
            float ovR = r.r(0.025f, 0.105f);
            float xl = -PX - ovL;
            float xr = PX + ovR;
            float ox = (xl + xr) * 0.5f;
            float hl = (xr - xl) * 0.5f;
            m.st = S(0x9A7246 + r.i(3) * 0x040302, M_WOOD, r.r(0.72f, 0.86f), 0.0f, 0.0f);
            m.roundBox(vec3{ox, yc, zc[i]}, vec3{hl, 0.0225f, 0.08f}, 0.004f);
            m.st = S(0x3C4145, M_METAL, 0.62f, 0.0f, 0.66f);
            for (int xi = -1; xi <= 1; ++xi) {
                float xn = xi * PX;
                m.cyl(vec3{xn, ytop - 0.003f, zc[i]}, vec3{xn, ytop + 0.008f, zc[i]}, 0.009f, 0.008f, 6, true);
            }
        }
    }

    m.st = S(0x92999D, M_METAL, 0.52f, 0.0f, 0.78f);
    for (int sx = -1; sx <= 1; sx += 2) {
        float x = sx * 0.27f;
        m.cyl(vec3{x, 0.035f, 0.43f}, vec3{x, 3.86f, 0.43f}, 0.014f, 0.014f, 10, true);
    }
    m.st = S(0x1F2021, M_RUBBER, 0.92f, 0.0f, 0.0f);
    for (int sx = -1; sx <= 1; sx += 2) {
        float x = sx * 0.27f;
        m.box(vec3{x, 0.02f, 0.43f}, vec3{0.028f, 0.02f, 0.018f});
    }
    m.st = S(0x8A9195, M_METAL, 0.55f, 0.0f, 0.74f);
    for (int i = 0; i < 13; ++i) {
        float y = 0.30f + i * 0.27f;
        m.cyl(vec3{-0.27f, y, 0.43f}, vec3{0.27f, y, 0.43f}, 0.011f, 0.011f, 8, true);
    }
    m.st = S(0x4F565C, M_METAL, 0.58f, 0.0f, 0.62f);
    for (int sx = -1; sx <= 1; sx += 2) {
        float x = sx * 0.27f;
        for (int i = 0; i < 2; ++i) {
            float y = deckY[i];
            m.cyl(vec3{x, y, 0.365f}, vec3{x, y, 0.43f}, 0.012f, 0.012f, 8, true);
        }
    }
    m.st = S(0x8A9195, M_METAL, 0.55f, 0.0f, 0.74f);
    for (int sx = -1; sx <= 1; sx += 2) {
        float x = sx * 0.27f;
        float xg = sx * 0.34f;
        m.tube(std::vector<vec3>{
            vec3{x, 3.82f, 0.43f},
            vec3{x, 3.92f, 0.43f},
            vec3{xg, 3.94f, 0.40f},
            vec3{xg, 3.95f, 0.37f}
        }, 0.011f, 8);
    }
    m.X = X0;
}

static void dsGenerator(MB &m, int seed)
{
  if (NightMesh::append<grid_placed_dsGenerator>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;

    m.st = S(0x111315, M_RUBBER, .72f, 0.f, 0.f);
    for (int i = 0; i < 4; ++i) {
        float sx = (i & 1) ? 1.f : -1.f;
        float sz = (i & 2) ? 1.f : -1.f;
        float jx = r.r(-0.003f, 0.003f);
        float jz = r.r(-0.002f, 0.002f);
        float rb = 0.036f + r.r(0.f, 0.002f);
        float rt = 0.028f + r.r(0.f, 0.002f);
        m.cyl(vec3{sx * 0.270f + jx, 0.f, sz * 0.205f + jz},
              vec3{sx * 0.270f + jx, 0.036f, sz * 0.205f + jz},
              rb, rt, 12);
    }

    m.st = S(0x24292C, M_METAL, .56f, 0.f, .35f);
    for (int s = -1; s <= 1; s += 2) {
        float z = s * 0.205f;
        m.cyl(vec3{-0.320f, 0.054f, z}, vec3{0.320f, 0.054f, z}, 0.019f, 0.019f, 14);
        m.cyl(vec3{-0.300f, 0.395f, z}, vec3{0.300f, 0.395f, z}, 0.015f, 0.015f, 14);
        m.cyl(vec3{-0.295f, 0.065f, z}, vec3{-0.175f, 0.390f, z}, 0.010f, 0.010f, 10);
        m.cyl(vec3{0.295f, 0.065f, z}, vec3{0.175f, 0.390f, z}, 0.010f, 0.010f, 10);
        for (int sx = -1; sx <= 1; sx += 2) {
            float x = sx * 0.300f;
            m.cyl(vec3{x, 0.054f, z}, vec3{x, 0.395f, z}, 0.014f, 0.014f, 12);
        }
    }
    for (int sx = -1; sx <= 1; sx += 2) {
        float x = sx * 0.300f;
        m.cyl(vec3{x, 0.054f, -0.205f}, vec3{x, 0.054f, 0.205f}, 0.016f, 0.016f, 12);
        m.cyl(vec3{x, 0.395f, -0.205f}, vec3{x, 0.395f, 0.205f}, 0.015f, 0.015f, 12);
    }
    m.cyl(vec3{-0.225f, 0.395f, -0.205f}, vec3{-0.225f, 0.395f, 0.205f}, 0.012f, 0.012f, 12);
    m.cyl(vec3{0.030f, 0.395f, -0.205f}, vec3{0.030f, 0.395f, 0.205f}, 0.012f, 0.012f, 12);
    for (int i = 0; i < 3; ++i) {
        float x = (i == 0) ? -0.240f : ((i == 1) ? -0.020f : 0.170f);
        m.cyl(vec3{x, 0.060f, -0.205f}, vec3{x, 0.060f, 0.205f}, 0.013f, 0.013f, 12);
    }

    m.st = S(0x303538, M_METAL, .58f, 0.f, .35f);
    m.box(vec3{-0.030f, 0.0795f, 0.f}, vec3{0.270f, 0.0075f, 0.155f});
    m.st = S(0x8B9092, M_METAL, .52f, 0.f, .55f);
    for (int i = 0; i < 4; ++i) {
        float bx = ((i & 1) ? 0.225f : -0.285f) + r.r(-0.003f, 0.003f);
        float bz = ((i & 2) ? 0.143f : -0.143f) + r.r(-0.002f, 0.002f);
        m.cyl(vec3{bx, 0.083f, bz}, vec3{bx, 0.097f, bz}, 0.008f, 0.008f, 6);
    }

    m.st = S(0x3E4A4D, M_METAL, .58f, 0.f, .30f);
    m.cyl(vec3{-0.290f, 0.195f, 0.f}, vec3{-0.105f, 0.195f, 0.f}, 0.100f, 0.100f, 20);
    m.st = S(0x2C3538, M_METAL, .55f, 0.f, .30f);
    float ribx[4] = {-0.260f, -0.222f, -0.184f, -0.146f};
    for (int i = 0; i < 4; ++i) {
        float x = ribx[i] + r.r(-0.002f, 0.002f);
        m.cyl(vec3{x - 0.006f, 0.195f, 0.f}, vec3{x + 0.006f, 0.195f, 0.f}, 0.106f, 0.106f, 18);
    }
    m.st = S(0x282D30, M_METAL, .55f, 0.f, .35f);
    m.cyl(vec3{-0.302f, 0.195f, 0.f}, vec3{-0.286f, 0.195f, 0.f}, 0.084f, 0.084f, 16);
    m.cyl(vec3{-0.318f, 0.195f, 0.f}, vec3{-0.300f, 0.195f, 0.f}, 0.034f, 0.034f, 12);
    m.cyl(vec3{-0.115f, 0.195f, 0.f}, vec3{-0.096f, 0.195f, 0.f}, 0.066f, 0.066f, 16);
    m.st = S(0x555B5E, M_METAL, .55f, 0.f, .45f);
    m.cyl(vec3{-0.108f, 0.195f, 0.f}, vec3{-0.050f, 0.195f, 0.f}, 0.030f, 0.030f, 12);
    m.st = S(0x222629, M_METAL, .58f, 0.f, .30f);
    m.cyl(vec3{-0.085f, 0.195f, 0.f}, vec3{-0.052f, 0.195f, 0.f}, 0.040f, 0.040f, 14);
    for (int i = 0; i < 2; ++i) {
        float x = (i == 0) ? -0.270f : -0.125f;
        m.box(vec3{x, 0.1025f, 0.f}, vec3{0.020f, 0.0175f, 0.060f});
    }

    m.st = S(0x111315, M_RUBBER, .75f, 0.f, 0.f);
    for (int i = 0; i < 4; ++i) {
        float mx = ((i & 1) ? 0.135f : -0.015f) + r.r(-0.003f, 0.003f);
        float mz = (i & 2) ? 0.060f : -0.060f;
        float hx = 0.028f + r.r(-0.002f, 0.002f);
        float hz = 0.026f + r.r(-0.002f, 0.002f);
        m.box(vec3{mx, 0.0955f, mz}, vec3{hx, 0.0105f, hz});
    }

    m.st = S(0x6E7578, M_METAL, .60f, 0.f, .35f);
    m.roundBox(vec3{0.060f, 0.178f, 0.f}, vec3{0.115f, 0.073f, 0.090f}, 0.012f);

    m.st = S(0x676E71, M_METAL, .62f, 0.f, .33f);
    m.cyl(vec3{0.035f, 0.246f, 0.f}, vec3{0.035f, 0.352f, 0.f}, 0.054f, 0.054f, 16);
    for (int i = 0; i < 5; ++i) {
        float y = 0.264f + i * 0.017f;
        float fr = 0.081f + r.r(-0.0015f, 0.0015f);
        m.cyl(vec3{0.035f, y - 0.004f, 0.f}, vec3{0.035f, y + 0.004f, 0.f}, fr, fr, 16);
    }
    m.cyl(vec3{0.035f, 0.336f, 0.f}, vec3{0.035f, 0.362f, 0.f}, 0.063f, 0.060f, 16);

    m.st = S(0xD8D2C2, M_PLAIN, .52f, 0.f, 0.f);
    m.cyl(vec3{0.043f, 0.354f, 0.028f}, vec3{0.053f, 0.386f, 0.034f}, 0.008f, 0.006f, 8);
    m.st = S(0x151719, M_RUBBER, .72f, 0.f, 0.f);
    m.cyl(vec3{0.052f, 0.384f, 0.033f}, vec3{0.062f, 0.398f, 0.036f}, 0.011f, 0.008f, 8);
    m.st = S(0x181A1C, M_RUBBER, .70f, 0.f, 0.f);
    m.tube(std::vector<vec3>{
        vec3{0.058f, 0.392f, 0.035f},
        vec3{0.076f, 0.370f, 0.048f},
        vec3{0.104f, 0.330f, 0.062f},
        vec3{0.124f, 0.278f, 0.072f},
        vec3{0.130f, 0.250f, 0.074f}
    }, 0.0045f, 6);

    m.st = S(0x24272A, M_PLAIN, .62f, 0.f, .05f);
    m.box(vec3{0.020f, 0.220f, 0.120f}, vec3{0.052f, 0.036f, 0.036f});
    m.st = S(0x8B9092, M_METAL, .52f, 0.f, .55f);
    m.cyl(vec3{0.020f, 0.220f, 0.154f}, vec3{0.020f, 0.220f, 0.170f}, 0.013f, 0.013f, 10);

    m.st = S(0x8A8E8D, M_METAL, .55f, 0.f, .40f);
    m.box(vec3{0.020f, 0.165f, 0.110f}, vec3{0.028f, 0.025f, 0.025f});
    m.st = S(0x5F6668, M_METAL, .58f, 0.f, .35f);
    m.cyl(vec3{0.020f, 0.110f, 0.114f}, vec3{0.020f, 0.142f, 0.114f}, 0.023f, 0.023f, 12);

    m.st = S(0x1B1D1F, M_PLAIN, .60f, 0.f, .10f);
    m.cyl(vec3{0.135f, 0.160f, 0.088f}, vec3{0.135f, 0.160f, 0.124f}, 0.022f, 0.022f, 12);

    m.st = S(0x2B2E30, M_PLAIN, .60f, 0.f, .10f);
    m.cyl(vec3{0.170f, 0.195f, 0.f}, vec3{0.205f, 0.195f, 0.f}, 0.070f, 0.064f, 16);
    m.st = S(0x4A5053, M_METAL, .56f, 0.f, .30f);
    m.cyl(vec3{0.205f, 0.195f, 0.f}, vec3{0.213f, 0.195f, 0.f}, 0.050f, 0.050f, 16);
    m.st = S(0x8B9092, M_METAL, .52f, 0.f, .55f);
    m.cyl(vec3{0.213f, 0.195f, 0.f}, vec3{0.218f, 0.195f, 0.f}, 0.024f, 0.024f, 12);
    for (int i = 0; i < 4; ++i) {
        float a = i * PI * 0.5f + 0.2f;
        float by = 0.195f + 0.040f * sinf(a);
        float bz = 0.040f * cosf(a);
        m.cyl(vec3{0.212f, by, bz}, vec3{0.219f, by, bz}, 0.006f, 0.006f, 6);
    }
    m.st = S(0x121416, M_RUBBER, .70f, 0.f, 0.f);
    m.tube(std::vector<vec3>{
        vec3{0.200f, 0.258f, 0.000f},
        vec3{0.223f, 0.270f, 0.018f},
        vec3{0.232f, 0.272f, 0.045f}
    }, 0.004f, 6);
    float hz0 = 0.030f + r.r(-0.003f, 0.003f);
    float hz1 = 0.085f + r.r(-0.004f, 0.004f);
    m.cyl(vec3{0.236f, 0.272f, hz0}, vec3{0.236f, 0.272f, hz1}, 0.010f, 0.010f, 10);

    m.st = S(0x6B4C3A, M_METAL, .78f, 0.f, .25f);
    m.roundBox(vec3{0.085f, 0.165f, -0.124f}, vec3{0.075f, 0.038f, 0.035f}, 0.012f);
    m.st = S(0x4E4640, M_METAL, .74f, 0.f, .35f);
    m.tube(std::vector<vec3>{
        vec3{0.035f, 0.350f, -0.040f},
        vec3{0.028f, 0.342f, -0.075f},
        vec3{0.025f, 0.300f, -0.110f},
        vec3{0.060f, 0.250f, -0.130f},
        vec3{0.075f, 0.195f, -0.125f}
    }, 0.012f, 10);
    m.st = S(0x26292B, M_METAL, .58f, 0.f, .35f);
    for (int i = 0; i < 5; ++i) {
        float vx = 0.025f + i * 0.030f + r.r(-0.001f, 0.001f);
        float vy = 0.165f + r.r(-0.001f, 0.001f);
        float hy = 0.026f + r.r(-0.0015f, 0.0015f);
        m.box(vec3{vx, vy, -0.160f}, vec3{0.004f, hy, 0.005f});
    }
    for (int i = 0; i < 3; ++i) {
        float gy = 0.145f + i * 0.020f + r.r(-0.001f, 0.001f);
        float hx = 0.062f + r.r(-0.001f, 0.001f);
        m.box(vec3{0.085f, gy, -0.161f}, vec3{hx, 0.004f, 0.005f});
    }
    m.st = S(0x4E4640, M_METAL, .74f, 0.f, .35f);
    m.cyl(vec3{0.150f, 0.165f, -0.125f}, vec3{0.198f, 0.165f, -0.125f}, 0.016f, 0.016f, 12);
    m.st = S(0x2B2D2F, M_METAL, .62f, 0.f, .35f);
    m.cyl(vec3{0.190f, 0.165f, -0.125f}, vec3{0.212f, 0.165f, -0.125f}, 0.020f, 0.020f, 14);
    m.st = S(0x0C0D0E, M_PLAIN, .80f, 0.f, 0.f);
    m.cyl(vec3{0.211f, 0.165f, -0.125f}, vec3{0.213f, 0.165f, -0.125f}, 0.013f, 0.013f, 12);

    m.st = S(0xA63227, M_CARPAINT, .50f, 0.f, .20f);
    m.roundBox(vec3{-0.100f, 0.445f, 0.f}, vec3{0.190f, 0.040f, 0.160f}, 0.015f);
    m.st = S(0x2B2E30, M_METAL, .55f, 0.f, .35f);
    m.box(vec3{-0.210f, 0.445f, 0.f}, vec3{0.008f, 0.042f, 0.163f});
    m.box(vec3{0.040f, 0.445f, 0.f}, vec3{0.008f, 0.042f, 0.163f});
    m.st = S(0x8B9092, M_METAL, .52f, 0.f, .55f);
    for (int i = 0; i < 2; ++i) {
        float bx = (i == 0) ? -0.210f : 0.040f;
        m.cyl(vec3{bx, 0.484f, 0.f}, vec3{bx, 0.495f + r.r(0.f, 0.0015f), 0.f}, 0.009f, 0.009f, 6);
    }
    m.st = S(0x34383A, M_METAL, .55f, 0.f, .35f);
    m.cyl(vec3{-0.155f, 0.483f, 0.f}, vec3{-0.155f, 0.491f, 0.f}, 0.036f, 0.036f, 14);
    m.st = S(0x1C1E20, M_PLAIN, .58f, 0.f, .05f);
    m.cyl(vec3{-0.155f, 0.490f, 0.f}, vec3{-0.155f, 0.497f, 0.f}, 0.032f, 0.032f, 14);

    m.st = S(0x9A7B3F, M_METAL, .55f, 0.f, .40f);
    m.cyl(vec3{0.086f, 0.435f, 0.070f}, vec3{0.115f, 0.435f, 0.070f}, 0.012f, 0.012f, 10);
    m.st = S(0x121416, M_RUBBER, .70f, 0.f, 0.f);
    m.tube(std::vector<vec3>{
        vec3{0.113f, 0.435f, 0.070f},
        vec3{0.132f, 0.380f, 0.090f},
        vec3{0.110f, 0.300f, 0.115f},
        vec3{0.100f, 0.215f, 0.170f},
        vec3{0.070f, 0.160f, 0.165f},
        vec3{0.040f, 0.155f, 0.125f}
    }, 0.006f, 8);

    m.st = S(0x24292C, M_METAL, .56f, 0.f, .25f);
    m.roundBox(vec3{0.302f, 0.312f, 0.f}, vec3{0.010f, 0.082f, 0.196f}, 0.006f);

    float szs[2] = {-0.095f, 0.095f};
    for (int i = 0; i < 2; ++i) {
        float z = szs[i];
        m.st = S(0x17191B, M_PLAIN, .58f, 0.f, .05f);
        m.cyl(vec3{0.308f, 0.286f, z}, vec3{0.326f, 0.286f, z}, 0.050f, 0.043f, 14);
        m.st = S(0xD6CFBD, M_PLAIN, .55f, 0.f, 0.f);
        m.cyl(vec3{0.325f, 0.286f, z}, vec3{0.329f, 0.286f, z}, 0.037f, 0.037f, 14);
        m.st = S(0x0B0C0D, M_PLAIN, .70f, 0.f, 0.f);
        m.cyl(vec3{0.328f, 0.286f, z - 0.012f}, vec3{0.331f, 0.286f, z - 0.012f}, 0.006f, 0.006f, 8);
        m.cyl(vec3{0.328f, 0.286f, z + 0.012f}, vec3{0.331f, 0.286f, z + 0.012f}, 0.006f, 0.006f, 8);
        m.st = S(0xB8B8B0, M_METAL, .50f, 0.f, .45f);
        m.box(vec3{0.330f, 0.286f - 0.024f, z}, vec3{0.003f, 0.006f, 0.005f});
        m.box(vec3{0.330f, 0.286f + 0.024f, z}, vec3{0.003f, 0.006f, 0.005f});
    }

    m.st = S(0x3A3E40, M_METAL, .50f, 0.f, .45f);
    m.cyl(vec3{0.308f, 0.354f, 0.f}, vec3{0.327f, 0.354f, 0.f}, 0.036f, 0.032f, 16);
    m.st = S(0xD9D3C1, M_PLAIN, .55f, 0.f, 0.f);
    m.cyl(vec3{0.326f, 0.354f, 0.f}, vec3{0.330f, 0.354f, 0.f}, 0.027f, 0.027f, 16);
    m.st = S(0x151719, M_PLAIN, .60f, 0.f, .10f);
    m.X = X0 * mTrans(vec3{0.331f, 0.354f, 0.f}) * mQuat(qaxis(vec3{1, 0, 0}, r.r(0.55f, 0.75f)));
    m.box(vec3{0.f, 0.011f, 0.f}, vec3{0.0025f, 0.015f, 0.002f});
    m.X = X0;
    for (int i = 0; i < 5; ++i) {
        float a = -0.8f + i * 0.4f;
        m.X = X0 * mTrans(vec3{0.3305f, 0.354f, 0.f}) * mQuat(qaxis(vec3{1, 0, 0}, a)) * mTrans(vec3{0.f, 0.022f, 0.f});
        m.box(vec3{0.f, 0.f, 0.f}, vec3{0.002f, 0.004f, 0.0015f});
    }
    m.X = X0;

    m.st = S(0x1B1D1F, M_PLAIN, .58f, 0.f, .05f);
    m.cyl(vec3{0.308f, 0.360f, -0.166f}, vec3{0.322f, 0.360f, -0.166f}, 0.024f, 0.024f, 14);
    m.st = S(0x2C3033, M_PLAIN, .55f, 0.f, .10f);
    m.cyl(vec3{0.321f, 0.360f, -0.166f}, vec3{0.335f, 0.360f, -0.166f}, 0.016f, 0.016f, 12);
    m.box(vec3{0.337f, 0.360f, -0.166f}, vec3{0.004f, 0.004f, 0.014f});
    m.st = S(0x1B1D1F, M_PLAIN, .58f, 0.f, .05f);
    m.cyl(vec3{0.308f, 0.360f, 0.166f}, vec3{0.322f, 0.360f, 0.166f}, 0.022f, 0.022f, 14);
    m.st = S(0x9C2E25, M_PLAIN, .50f, 0.f, .05f);
    m.cyl(vec3{0.321f, 0.360f, 0.166f}, vec3{0.335f, 0.360f, 0.166f}, 0.015f, 0.015f, 12);

    m.st = S(0x8B9092, M_METAL, .52f, 0.f, .55f);
    float scrY[4] = {0.243f, 0.243f, 0.383f, 0.383f};
    float scrZ[4] = {-0.178f, 0.178f, -0.080f, 0.080f};
    for (int i = 0; i < 4; ++i) {
        m.cyl(vec3{0.310f, scrY[i], scrZ[i]}, vec3{0.316f, scrY[i], scrZ[i]}, 0.005f, 0.005f, 6);
    }

    m.st = S(0x181A1C, M_RUBBER, .70f, 0.f, 0.f);
    m.tube(std::vector<vec3>{
        vec3{0.295f, 0.245f, 0.170f},
        vec3{0.268f, 0.200f, 0.176f},
        vec3{0.200f, 0.150f, 0.176f},
        vec3{0.100f, 0.115f, 0.176f},
        vec3{-0.020f, 0.110f, 0.176f},
        vec3{-0.120f, 0.130f, 0.165f},
        vec3{-0.180f, 0.170f, 0.090f}
    }, 0.007f, 8);

    m.X = X0;
}

static void dsRoadworkSet(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsRoadworkSet>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;
    const float PI2 = PI * 0.5f;

    m.st = S(0x2E3134, M_STONE, 0.94f);
    m.box({0.0f, -0.10f, 0.0f}, {1.60f, 0.10f, 0.90f});

    m.st = S(0x8D8B84, M_STONE, 0.88f);
    for (int i = 0; i < 5; ++i) {
        float cx = -1.262f + i * 0.631f;
        m.roundBox({cx, 0.071f, -0.804f}, {0.303f, 0.071f, 0.083f}, 0.014f);
    }
    m.st = S(0x4B443C, M_STONE, 0.95f);
    for (int i = 0; i < 4; ++i)
        m.box({-0.9455f + i * 0.631f, 0.070f, -0.804f}, {0.006f, 0.070f, 0.084f});

    m.st = S(0x26292B, M_STONE, 0.92f);
    for (int i = 0; i < 4; ++i) {
        float cx = -0.35f + r.r(-0.42f, 0.42f);
        float cz = r.r(-0.60f, -0.10f);
        float a = r.r(0.0f, TAU);
        m.X = X0 * mTrans({cx, 0.003f, cz}) * mQuat(qaxis({0, 1, 0}, a));
        m.box({0.0f, 0.0f, 0.0f}, {r.r(0.12f, 0.32f), 0.003f, r.r(0.004f, 0.010f)});
    }
    m.X = X0;

    auto delineator = [&](float px, float pz, float yaw) {
        m.X = X0 * mTrans({px, 0.0f, pz}) * mQuat(qaxis({0, 1, 0}, yaw));
        m.st = S(0x1D1D1E, M_RUBBER, 0.92f);
        m.roundBox({0.0f, 0.038f, 0.0f}, {0.18f, 0.038f, 0.24f}, 0.022f);
        m.roundBox({0.0f, 0.083f, 0.0f}, {0.085f, 0.018f, 0.11f}, 0.014f);
        m.st = S(0x53575A, M_METAL, 0.62f, 0.0f, 0.65f);
        m.box({0.0f, 0.193f, 0.0f}, {0.032f, 0.113f, 0.045f});
        for (int i = 0; i < 7; ++i) {
            m.st = (i % 2 == 0) ? S(0xEE5A18, M_PLAIN, 0.62f) : S(0xE2DCCE, M_PLAIN, 0.72f);
            m.box({0.0f, 0.3465f + i * 0.094f, 0.0f}, {0.018f, 0.0465f, 0.160f});
        }
        m.st = S(0x222223, M_RUBBER, 0.90f);
        m.box({0.0f, 0.971f, 0.0f}, {0.026f, 0.014f, 0.170f});
        m.st = S(0x5B5F62, M_METAL, 0.55f, 0.0f, 0.80f);
        for (int k = 0; k < 2; ++k)
            for (int s = -1; s <= 1; s += 2)
                m.cyl({-0.026f, 0.349f + k * 0.565f, s * 0.116f}, {0.026f, 0.349f + k * 0.565f, s * 0.116f}, 0.013f, 0.013f, 6, true);
        m.X = X0;
    };
    delineator(-1.29f, 0.47f, -0.13f);
    delineator(1.29f, 0.43f, 0.15f);

    const float bx = -0.52f, bz = -0.30f;
    m.st = S(0x85643F, M_WOOD, 0.84f);
    m.box({bx, 0.91f, bz}, {0.56f, 0.13f, 0.028f});
    for (int sx = -1; sx <= 1; sx += 2) {
        float lx = bx + sx * 0.45f;
        for (int sg = -1; sg <= 1; sg += 2) {
            float ang = -sg * atan2(0.245f, 0.99f);
            m.X = X0 * mTrans({lx, 0.495f, bz + sg * 0.1775f}) * mQuat(qaxis({1, 0, 0}, ang));
            m.st = S(0x7B5936, M_WOOD, 0.86f);
            m.box({0.0f, 0.0f, 0.0f}, {0.032f, 0.5099f, 0.032f});
            m.X = X0;
        }
        m.st = S(0x6C4E30, M_WOOD, 0.88f);
        m.box({lx, 0.343f, bz}, {0.034f, 0.165f, 0.060f});
        m.st = S(0x55595C, M_METAL, 0.58f, 0.0f, 0.75f);
        m.cyl({lx, 0.932f, -0.286f}, {lx, 0.932f, -0.258f}, 0.017f, 0.017f, 8, true);
        m.cyl({lx, 0.932f, -0.314f}, {lx, 0.932f, -0.342f}, 0.017f, 0.017f, 8, true);
    }
    m.st = S(0x7B5936, M_WOOD, 0.86f);
    m.box({bx, 0.33f, bz + 0.215f}, {0.45f, 0.036f, 0.027f});
    m.box({bx, 0.33f, bz - 0.215f}, {0.45f, 0.036f, 0.027f});

    const float yb = 0.795f, yt = 1.025f, shear = 0.12f, sw = 0.078f;
    for (int i = 0; i < 8; ++i) {
        float x0 = bx - 0.50f + i * 0.113f;
        m.st = (i % 2 == 0) ? S(0xEB5716, M_WOOD, 0.66f) : S(0xE5DED0, M_WOOD, 0.73f);
        m.quad({x0, yb, bz + 0.0315f}, {x0 + sw, yb, bz + 0.0315f},
               {x0 + sw + shear, yt, bz + 0.0315f}, {x0 + shear, yt, bz + 0.0315f});
        m.quad({x0, yb, bz - 0.0315f}, {x0 + shear, yt, bz - 0.0315f},
               {x0 + sw + shear, yt, bz - 0.0315f}, {x0 + sw, yb, bz - 0.0315f});
    }
    m.st = S(0x505457, M_METAL, 0.60f, 0.0f, 0.70f);
    m.cyl({bx, 1.04f, bz}, {bx, 1.100f, bz}, 0.060f, 0.047f, 12, true);
    m.cyl({bx, 1.098f, bz}, {bx, 1.124f, bz}, 0.083f, 0.079f, 12, true);
    m.st = S(0xFFB21A, M_PLAIN, 0.48f, 0.85f);
    m.ball({bx, 1.188f, bz}, {0.074f, 0.076f, 0.074f}, 14, 8);
    m.st = S(0x4E5255, M_METAL, 0.58f, 0.0f, 0.70f);
    m.cyl({bx, 1.252f, bz}, {bx, 1.272f, bz}, 0.036f, 0.030f, 10, true);

    const float coneSlope = (0.17f - 0.032f) / 0.72f;
    const float coneA = atan2(0.138f, 0.72f);
    auto cone = [&](const mat4 &T) {
        m.X = X0 * T;
        m.st = S(0x1C1C1D, M_RUBBER, 0.92f);
        m.cyl({0.0f, 0.0f, 0.0f}, {0.0f, 0.04f, 0.0f}, 0.170f, 0.17f - coneSlope * 0.04f, 16, true);
        m.st = S(0x6A533B, M_PLAIN, 0.95f);
        m.cyl({0.0f, 0.035f, 0.0f}, {0.0f, 0.092f, 0.0f}, 0.17f - coneSlope * 0.035f, 0.17f - coneSlope * 0.092f, 12, false);
        m.st = S(0xCF521C, M_PLAIN, 0.80f);
        m.cyl({0.0f, 0.09f, 0.0f}, {0.0f, 0.25f, 0.0f}, 0.17f - coneSlope * 0.09f, 0.17f - coneSlope * 0.25f, 12, false);
        m.st = S(0xCEC3AC, M_PLAIN, 0.84f);
        m.cyl({0.0f, 0.25f, 0.0f}, {0.0f, 0.38f, 0.0f}, 0.17f - coneSlope * 0.25f, 0.17f - coneSlope * 0.38f, 12, false);
        m.st = S(0xC64D18, M_PLAIN, 0.82f);
        m.cyl({0.0f, 0.38f, 0.0f}, {0.0f, 0.54f, 0.0f}, 0.17f - coneSlope * 0.38f, 0.17f - coneSlope * 0.54f, 12, false);
        m.st = S(0xBFB39B, M_PLAIN, 0.86f);
        m.cyl({0.0f, 0.54f, 0.0f}, {0.0f, 0.635f, 0.0f}, 0.17f - coneSlope * 0.54f, 0.17f - coneSlope * 0.635f, 12, false);
        m.st = S(0xC64D18, M_PLAIN, 0.82f);
        m.cyl({0.0f, 0.635f, 0.0f}, {0.0f, 0.72f, 0.0f}, 0.17f - coneSlope * 0.635f, 0.032f, 12, false);
        m.ball({0.0f, 0.703f, 0.0f}, {0.031f, 0.031f, 0.031f}, 12, 7);
        m.X = X0;
    };
    cone(mTrans({-0.10f, 0.0f, 0.34f}) * mQuat(qaxis({0, 1, 0}, 0.55f)));
    cone(mTrans({0.62f, 0.0f, 0.56f}) * mQuat(qaxis({0, 1, 0}, -0.35f)));
    float tipY = 0.17f * cos(coneA);
    cone(mTrans({-0.94f, tipY, 0.70f}) * mQuat(qaxis({0, 1, 0}, -0.10f)) *
         mQuat(qaxis({0, 0, 1}, -(PI2 + coneA))));

    m.st = S(0x837A6F, M_STONE, 0.95f);
    m.ball({0.94f, 0.01f, -0.30f}, {0.32f, 0.165f, 0.25f}, 16, 9);
    for (int i = 0; i < 7; ++i) {
        float a = r.r(0.0f, TAU);
        float rad = r.r(0.26f, 0.40f);
        float sx = 0.94f + cos(a) * rad * 0.92f;
        float sz = -0.30f + sin(a) * rad * 0.72f;
        sz = clampf(sz, -0.62f, -0.06f);
        float rr = r.r(0.032f, 0.055f);
        m.st = (i % 2 == 0) ? S(0x8D8579, M_STONE, 0.94f) : S(0x6F675D, M_STONE, 0.96f);
        m.ball({sx, rr * 0.55f, sz}, {rr, rr * r.r(0.65f, 0.9f), rr * r.r(0.8f, 1.15f)}, 6, 4);
    }

    m.st = S(0x463B31, M_STONE, 0.96f);
    m.ball({0.36f, 0.007f, -0.39f}, {0.28f, 0.017f, 0.23f}, 12, 5);
    auto slab = [&](float cx, float cz, float rad, float h, int n, float yaw, float tx, float tz) {
        m.st = S(0x313437, M_STONE, 0.93f);
        m.X = X0 * mTrans({cx, 0.0f, cz}) * mQuat(qaxis({0, 1, 0}, yaw));
        m.cyl({0.0f, -0.012f, 0.0f}, {tx, h, tz}, rad * 1.02f, rad * 0.88f, n, true);
        m.X = X0;
    };
    slab(0.205f, -0.355f, 0.148f, 0.058f, 6, 0.4f, 0.035f, 0.018f);
    slab(0.455f, -0.255f, 0.122f, 0.046f, 5, 1.1f, -0.030f, 0.020f);
    slab(0.505f, -0.475f, 0.145f, 0.062f, 7, 2.0f, 0.012f, -0.040f);
    slab(0.305f, -0.565f, 0.126f, 0.044f, 5, 0.8f, -0.022f, -0.020f);
    slab(0.375f, -0.165f, 0.115f, 0.041f, 6, 2.7f, 0.018f, 0.030f);
    for (int i = 0; i < 5; ++i) {
        float a = r.r(0.0f, TAU), rad = r.r(0.24f, 0.34f);
        float cx = 0.36f + cos(a) * rad;
        float cz = clampf(-0.39f + sin(a) * rad * 0.78f, -0.64f, -0.10f);
        float rr = r.r(0.028f, 0.048f);
        m.st = S(0x2B2E31, M_STONE, 0.94f);
        m.ball({cx, rr * 0.45f, cz}, {rr, rr * 0.62f, rr * r.r(0.8f, 1.2f)}, 5, 3);
    }

    auto toolTransform = [&](float px, float pz, float topZ) {
        float dy = 0.94f, dz = topZ - pz;
        float ang = atan2(dz, dy);
        return qaxis({1, 0, 0}, ang);
    };

    {
        float px = -0.48f, pz = 0.225f, topY = 0.94f, topZ = -0.253f;
        float dy = topY, dz = topZ - pz;
        float L = sqrt(dy * dy + dz * dz);
        vec3 u = {0.0f, dy / L, dz / L};
        vec3 P = {px, 0.0f, pz};
        vec3 T = {px, topY, topZ};
        vec3 Cb = {px, P.y + u.y * 0.14f, pz + u.z * 0.14f};
        m.st = S(0x6B6F72, M_METAL, 0.55f, 0.0f, 0.85f);
        m.X = X0 * mTrans(Cb) * mQuat(qaxis({1, 0, 0}, atan2(dz, dy)));
        m.ball({0.0f, 0.0f, 0.0f}, {0.095f, 0.145f, 0.020f}, 12, 7);
        m.cyl({0.0f, -0.095f, 0.016f}, {0.0f, 0.105f, 0.018f}, 0.010f, 0.014f, 6, true);
        m.X = X0;
        m.st = S(0x505356, M_METAL, 0.58f, 0.0f, 0.75f);
        m.cyl({px, u.y * 0.24f, pz + u.z * 0.24f}, {px, u.y * 0.31f, pz + u.z * 0.31f}, 0.030f, 0.022f, 10, true);
        m.st = S(0x8B6840, M_WOOD, 0.82f);
        m.cyl({px, u.y * 0.27f, pz + u.z * 0.27f}, T, 0.019f, 0.016f, 8, true);
        m.st = S(0x76603E, M_WOOD, 0.84f);
        m.cyl(T + vec3{-0.072f, 0.0f, 0.0f}, T + vec3{0.072f, 0.0f, 0.0f}, 0.017f, 0.017f, 8, true);
        vec3 stem = T - u * 0.050f;
        m.cyl(stem, T + vec3{-0.066f, 0.0f, 0.0f}, 0.012f, 0.012f, 6, true);
        m.cyl(stem, T + vec3{0.066f, 0.0f, 0.0f}, 0.012f, 0.012f, 6, true);
    }

    {
        float px = -0.87f, pz = 0.19f, topY = 0.95f, topZ = -0.252f;
        float dy = topY, dz = topZ - pz;
        float L = sqrt(dy * dy + dz * dz);
        vec3 u = {0.0f, dy / L, dz / L};
        vec3 T = {px, topY, topZ};
        vec3 hc = {px, u.y * 0.11f, pz + u.z * 0.11f};
        m.st = S(0x8B6840, M_WOOD, 0.82f);
        m.cyl({px, u.y * 0.045f, pz + u.z * 0.045f}, T, 0.021f, 0.018f, 8, true);
        m.st = S(0x55595C, M_METAL, 0.56f, 0.0f, 0.80f);
        m.cyl({px, u.y * 0.068f, pz + u.z * 0.068f}, {px, u.y * 0.152f, pz + u.z * 0.152f}, 0.034f, 0.029f, 10, true);
        for (int s = -1; s <= 1; s += 2) {
            vec3 p0 = {hc.x, hc.y, hc.z};
            vec3 p1 = {hc.x + s * 0.078f, hc.y + 0.020f, hc.z};
            vec3 p2 = {hc.x + s * 0.148f, hc.y - 0.034f, hc.z};
            vec3 p3 = {hc.x + s * 0.205f, hc.y - 0.098f, hc.z};
            m.cyl(p0, p1, 0.040f, 0.031f, 8, true);
            m.cyl(p1, p2, 0.031f, 0.021f, 8, true);
            m.cyl(p2, p3, 0.021f, 0.005f, 8, true);
        }
    }

    m.X = X0;
}

static void dsScooterParked(MB &m, int seed)
{
  if (NightMesh::append<grid_placed_dsScooterParked>(m, uint32_t(seed))) return;
    Rng r(seed);
    auto paint = [&](){ m.st = S(0x9FDCC4, M_CARPAINT, 0.52f, 0.0f, 0.05f); };
    auto chrome = [&](){ m.st = S(0xDCE3E6, M_METAL, 0.18f, 0.0f, 1.0f); };
    auto rubber = [&](){ m.st = S(0x202221, M_RUBBER, 0.85f, 0.0f, 0.0f); };
    auto gripMat = [&](){ m.st = S(0x1F2120, M_GRIP, 0.82f, 0.0f, 0.0f); };
    auto dark = [&](){ m.st = S(0x35383A, M_METAL, 0.58f, 0.0f, 0.65f); };
    auto cowlZ = [](float x, float y, int s){
        float dx = (x + 0.405f) / 0.29f, dy = (y - 0.50f) / 0.18f;
        float q = 1.0f - dx * dx - dy * dy;
        return float(s) * (0.17f + 0.115f * std::sqrt(q > 0.0f ? q : 0.0f));
    };
    const vec3 wc[2] = { vec3{0.625f, 0.215f, 0.0f}, vec3{-0.56f, 0.23f, 0.0f} };

    paint();
    m.roundBox(vec3{0.15f, 0.30f, 0.0f}, vec3{0.30f, 0.028f, 0.205f}, 0.015f);
    m.roundBox(vec3{-0.255f, 0.505f, 0.0f}, vec3{0.415f, 0.195f, 0.125f}, 0.075f);

    rubber();
    for (int i = -2; i <= 2; i++) {
        float len = 0.245f + r.r(-0.008f, 0.008f);
        m.box(vec3{0.135f, 0.332f, float(i) * 0.064f}, vec3{len, 0.007f, 0.026f});
    }
    chrome();
    for (int s = -1; s <= 1; s += 2)
        m.cyl(vec3{-0.136f, 0.304f, float(s) * 0.207f}, vec3{0.438f, 0.304f, float(s) * 0.207f}, 0.008f, 0.008f, 6, true);

    paint();
    m.ball(vec3{0.455f, 0.60f, 0.0f}, vec3{0.075f, 0.31f, 0.23f}, 18, 10);
    m.ball(vec3{0.495f, 0.63f, 0.0f}, vec3{0.060f, 0.17f, 0.08f}, 11, 6);
    m.st = S(0x232625, M_METAL, 0.58f, 0.0f, 0.40f);
    m.ball(vec3{0.547f, 0.63f, 0.0f}, vec3{0.016f, 0.105f, 0.045f}, 9, 5);
    chrome();
    for (int k = 0; k < 4; k++) {
        float y = 0.565f + 0.040f * float(k) + r.r(-0.002f, 0.002f);
        m.box(vec3{0.562f, y, 0.0f}, vec3{0.004f, 0.0035f, 0.020f});
    }
    m.ball(vec3{0.514f, 0.82f, 0.0f}, vec3{0.010f, 0.026f, 0.020f}, 7, 4);
    m.st = S(0x25282A, M_METAL, 0.55f, 0.0f, 0.60f);
    m.ball(vec3{0.521f, 0.82f, 0.0f}, vec3{0.004f, 0.013f, 0.010f}, 6, 3);

    rubber();
    for (int w = 0; w < 2; w++)
        m.ball(wc[w], vec3{0.215f, 0.215f, 0.055f}, 16, 8);
    m.st = S(0xB8BEC2, M_METAL, 0.45f, 0.0f, 0.80f);
    for (int w = 0; w < 2; w++)
        m.cyl(vec3{wc[w].x, wc[w].y, -0.060f}, vec3{wc[w].x, wc[w].y, 0.060f}, 0.131f, 0.131f, 18, true);
    chrome();
    for (int w = 0; w < 2; w++) {
        for (int s = -1; s <= 1; s += 2) {
            m.ball(vec3{wc[w].x, wc[w].y, float(s) * 0.060f}, vec3{0.048f, 0.048f, 0.024f}, 9, 5);
            for (int k = 0; k < 4; k++) {
                float ang = PI * 0.25f + float(k) * PI * 0.5f + r.r(-0.05f, 0.05f);
                m.box(vec3{wc[w].x + 0.086f * std::cos(ang), wc[w].y + 0.086f * std::sin(ang), float(s) * 0.063f},
                      vec3{0.009f, 0.009f, 0.007f});
            }
        }
    }

    const vec3 wf{0.625f, 0.215f, 0.0f};
    const float a0 = 3.0f * PI / 180.0f, a1 = 148.0f * PI / 180.0f, hw = 0.084f;
    auto fr = [&](float z){ float q = z / hw; return 0.240f + 0.006f * (1.0f - q * q); };
    auto fpt = [&](float a, float z, float off){
        float R = fr(z) + off;
        return vec3{wf.x + R * std::cos(a), wf.y + R * std::sin(a), z};
    };
    paint();
    const int AN = 40, ZN = 4;
    for (int i = 0; i < AN; i++) {
        float t0 = a0 + (a1 - a0) * float(i) / float(AN);
        float t1 = a0 + (a1 - a0) * float(i + 1) / float(AN);
        for (int j = 0; j < ZN; j++) {
            float z0 = -hw + 2.0f * hw * float(j) / float(ZN);
            float z1 = -hw + 2.0f * hw * float(j + 1) / float(ZN);
            m.quad(fpt(t0, z0, 0.0f), fpt(t1, z0, 0.0f), fpt(t1, z1, 0.0f), fpt(t0, z1, 0.0f));
            m.quad(fpt(t0, z0, -0.014f), fpt(t0, z1, -0.014f), fpt(t1, z1, -0.014f), fpt(t1, z0, -0.014f));
        }
    }
    for (int s = -1; s <= 1; s += 2) {
        std::vector<vec3> edge;
        for (int k = 0; k <= 13; k++) {
            float t = a0 + (a1 - a0) * float(k) / 13.0f;
            edge.push_back(fpt(t, float(s) * hw, -0.007f));
        }
        m.tube(edge, 0.007f, 5);
    }
    m.tube(std::vector<vec3>{fpt(a0, -hw, -0.007f), fpt(a0, -hw * 0.5f, -0.007f), fpt(a0, 0.0f, -0.007f), fpt(a0, hw * 0.5f, -0.007f), fpt(a0, hw, -0.007f)}, 0.007f, 6);
    m.tube(std::vector<vec3>{fpt(a1, -hw, -0.007f), fpt(a1, -hw * 0.5f, -0.007f), fpt(a1, 0.0f, -0.007f), fpt(a1, hw * 0.5f, -0.007f), fpt(a1, hw, -0.007f)}, 0.007f, 6);
    std::vector<vec3> ridge;
    for (int k = 0; k <= 10; k++) {
        float t = 6.0f * PI / 180.0f + (140.0f - 6.0f) * PI / 180.0f * float(k) / 10.0f;
        ridge.push_back(fpt(t, 0.0f, -0.003f));
    }
    m.tube(ridge, 0.006f, 4);

    paint();
    m.tube(std::vector<vec3>{vec3{0.625f, 0.215f, -0.080f}, vec3{0.615f, 0.250f, -0.095f}, vec3{0.575f, 0.370f, -0.095f}, vec3{0.530f, 0.520f, -0.085f}, vec3{0.490f, 0.660f, -0.070f}}, 0.024f, 8);
    chrome();
    m.tube(std::vector<vec3>{vec3{0.585f, 0.370f, -0.090f}, vec3{0.700f, 0.385f, -0.068f}, fpt(40.0f * PI / 180.0f, -0.045f, -0.011f)}, 0.007f, 5);
    m.tube(std::vector<vec3>{vec3{0.625f, 0.215f, 0.078f}, fpt(40.0f * PI / 180.0f, 0.076f, -0.009f)}, 0.006f, 5);

    m.st = S(0x242627, M_METAL, 0.60f, 0.0f, 0.20f);
    m.ball(vec3{-0.25f, 0.703f, 0.0f}, vec3{0.33f, 0.025f, 0.155f}, 9, 4);
    m.st = S(0x4C3526, M_PLAIN, 0.72f, 0.0f, 0.0f);
    m.ball(vec3{-0.27f, 0.77f, 0.0f}, vec3{0.31f, 0.075f, 0.165f}, 14, 8);
    m.ball(vec3{0.015f, 0.755f, 0.0f}, vec3{0.075f, 0.06f, 0.115f}, 9, 5);
    m.st = S(0x7A5A3E, M_CLOTH, 0.80f, 0.0f, 0.0f);
    std::vector<vec3> hem;
    for (int i = 0; i <= 18; i++) {
        float t = TAU * float(i) / 18.0f;
        hem.push_back(vec3{-0.27f + 0.31f * std::cos(t), 0.772f + r.r(-0.001f, 0.001f), 0.165f * std::sin(t)});
    }
    m.tube(hem, 0.0055f, 4);
    std::vector<vec3> seam;
    for (int i = 0; i <= 9; i++) {
        float x = -0.535f + 0.535f * float(i) / 9.0f;
        float dx = (x + 0.27f) / 0.31f;
        float q = 1.0f - dx * dx;
        if (q < 0.0f) q = 0.0f;
        seam.push_back(vec3{x, 0.77f + 0.075f * std::sqrt(q) + 0.001f, r.r(-0.001f, 0.001f)});
    }
    m.tube(seam, 0.0045f, 4);
    chrome();
    m.tube(std::vector<vec3>{vec3{-0.44f, 0.738f, -0.105f}, vec3{-0.53f, 0.765f, -0.130f}, vec3{-0.59f, 0.785f, -0.090f}, vec3{-0.605f, 0.790f, 0.0f}, vec3{-0.59f, 0.785f, 0.090f}, vec3{-0.53f, 0.765f, 0.130f}, vec3{-0.44f, 0.738f, 0.105f}}, 0.008f, 6);

    paint();
    for (int s = -1; s <= 1; s += 2)
        m.ball(vec3{-0.405f, 0.50f, float(s) * 0.17f}, vec3{0.29f, 0.18f, 0.115f}, 16, 8);
    m.ball(vec3{-0.70f, 0.55f, 0.0f}, vec3{0.15f, 0.16f, 0.12f}, 12, 7);
    m.st = S(0x242625, M_METAL, 0.55f, 0.0f, 0.40f);
    for (int s = -1; s <= 1; s += 2) {
        for (int k = 0; k < 4; k++) {
            float y = 0.525f + 0.032f * float(k);
            float xc = -0.405f + r.r(-0.004f, 0.004f);
            float zs = cowlZ(xc, y, s);
            m.box(vec3{xc, y, zs + float(s) * 0.002f}, vec3{0.048f + r.r(-0.006f, 0.006f), 0.007f, 0.010f});
        }
    }
    chrome();
    float bx = -0.25f, by = 0.55f, bz = cowlZ(bx, by, 1);
    m.box(vec3{bx, by, bz + 0.004f}, vec3{0.035f, 0.012f, 0.008f});
    m.st = S(0x25282A, M_METAL, 0.55f, 0.0f, 0.60f);
    m.box(vec3{bx, by, bz + 0.010f}, vec3{0.018f, 0.005f, 0.003f});

    chrome();
    m.ball(vec3{-0.847f, 0.60f, 0.0f}, vec3{0.026f, 0.050f, 0.062f}, 9, 5);
    m.st = S(0xA9241E, M_PLAIN, 0.45f, 0.25f, 0.0f);
    m.ball(vec3{-0.860f, 0.60f, 0.0f}, vec3{0.014f, 0.035f, 0.046f}, 7, 3);
    m.st = S(0x3A3D3F, M_METAL, 0.55f, 0.0f, 0.65f);
    m.box(vec3{-0.824f, 0.43f, 0.0f}, vec3{0.028f, 0.028f, 0.035f});
    m.st = S(0xE7E5DA, M_PLAIN, 0.62f, 0.0f, 0.0f);
    m.box(vec3{-0.855f, 0.43f, 0.0f}, vec3{0.006f, 0.065f, 0.105f});
    m.st = S(0x242424, M_PLAIN, 0.60f, 0.0f, 0.0f);
    for (int k = -1; k <= 1; k++) m.box(vec3{-0.863f, 0.425f, float(k) * 0.054f}, vec3{0.003f, 0.015f, 0.019f});
    for (int s = -1; s <= 1; s += 2) m.box(vec3{-0.862f, 0.477f, float(s) * 0.075f}, vec3{0.003f, 0.008f, 0.012f});

    dark();
    m.ball(vec3{-0.36f, 0.27f, 0.155f}, vec3{0.13f, 0.085f, 0.075f}, 9, 5);
    for (int k = 0; k < 3; k++) {
        float yy = 0.24f + 0.02f * float(k);
        float dy = (yy - 0.27f) / 0.085f;
        float q = 1.0f - dy * dy;
        if (q < 0.0f) q = 0.0f;
        float ez = 0.155f + 0.075f * std::sqrt(q);
        m.box(vec3{-0.36f, yy, ez + 0.001f}, vec3{0.040f, 0.006f, 0.008f});
    }
    m.tube(std::vector<vec3>{vec3{-0.36f, 0.26f, 0.20f}, vec3{-0.48f, 0.235f, 0.232f}, vec3{-0.60f, 0.245f, 0.248f}, vec3{-0.67f, 0.252f, 0.252f}}, 0.016f, 7);
    m.st = S(0x493F38, M_METAL, 0.68f, 0.0f, 0.45f);
    m.cyl(vec3{-0.66f, 0.255f, 0.252f}, vec3{-0.805f, 0.265f, 0.258f}, 0.043f, 0.036f, 10, true);
    chrome();
    m.cyl(vec3{-0.800f, 0.265f, 0.258f}, vec3{-0.832f, 0.268f, 0.259f}, 0.017f, 0.014f, 8, true);
    dark();
    m.tube(std::vector<vec3>{vec3{-0.52f, 0.315f, 0.11f}, vec3{-0.68f, 0.27f, 0.245f}}, 0.010f, 4);

    m.st = S(0x3B3E40, M_METAL, 0.55f, 0.0f, 0.70f);
    for (int s = -1; s <= 1; s += 2)
        m.tube(std::vector<vec3>{vec3{-0.09f, 0.30f, float(s) * 0.16f}, vec3{-0.16f, 0.20f, float(s) * 0.185f}, vec3{-0.24f, 0.08f, float(s) * 0.20f}, vec3{-0.295f, 0.018f, float(s) * 0.205f}, vec3{-0.195f, 0.018f, float(s) * 0.205f}}, 0.014f, 6);
    m.cyl(vec3{-0.207f, 0.13f, -0.194f}, vec3{-0.207f, 0.13f, 0.194f}, 0.011f, 0.011f, 8, true);
    rubber();
    for (int s = -1; s <= 1; s += 2)
        m.cyl(vec3{-0.295f, 0.018f, float(s) * 0.205f}, vec3{-0.195f, 0.018f, float(s) * 0.205f}, 0.018f, 0.018f, 8, true);

    paint();
    m.ball(vec3{0.485f, 0.94f, 0.0f}, vec3{0.11f, 0.085f, 0.205f}, 16, 8);
    chrome();
    m.cyl(vec3{0.535f, 0.94f, 0.0f}, vec3{0.598f, 0.94f, 0.0f}, 0.075f, 0.070f, 16, true);
    m.st = S(0xFFF1B8, M_PLAIN, 0.12f, 0.65f, 0.0f);
    m.cyl(vec3{0.597f, 0.94f, 0.0f}, vec3{0.604f, 0.94f, 0.0f}, 0.058f, 0.056f, 14, true);
    chrome();
    m.cyl(vec3{0.465f, 0.952f, -0.22f}, vec3{0.465f, 0.952f, 0.22f}, 0.014f, 0.014f, 10, true);
    gripMat();
    for (int s = -1; s <= 1; s += 2)
        m.cyl(vec3{0.465f, 0.952f, float(s) * 0.198f}, vec3{0.465f, 0.952f, float(s) * 0.298f}, 0.025f, 0.022f, 10, true);
    chrome();
    for (int s = -1; s <= 1; s += 2)
        m.tube(std::vector<vec3>{vec3{0.468f, 0.955f, float(s) * 0.205f}, vec3{0.505f, 0.955f, float(s) * 0.258f}, vec3{0.558f, 0.946f, float(s) * 0.276f}}, 0.006f, 5);
    m.tube(std::vector<vec3>{vec3{0.460f, 0.965f, 0.245f}, vec3{0.445f, 0.995f, 0.258f}, vec3{0.425f, 1.035f, 0.278f}, vec3{0.414f, 1.050f, 0.292f}}, 0.007f, 6);
    m.ball(vec3{0.405f, 1.053f, 0.297f}, vec3{0.020f, 0.038f, 0.047f}, 10, 6);
    m.st = S(0x7D97A8, M_METAL, 0.08f, 0.0f, 0.90f);
    m.ball(vec3{0.390f, 1.053f, 0.297f}, vec3{0.006f, 0.030f, 0.039f}, 8, 4);
}

static void dsBikeRack(MB &m, int seed){
  if (NightMesh::append<grid_placed_dsBikeRack>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);
    const float th = 16.f*PI/180.f, ct = cosf(th), sn = sinf(th), B = .29f, lift = .001f;
    m.X = X0;
    m.st = S(0xA7AEB3, M_METAL, .56f, 0.f, .82f);
    std::vector<vec3> wp;
    for(int i = 0; i <= 48; i++){
        float x = -1.f + 2.f*i/48.f;
        wp.push_back(vec3{x, .479f - .391f*cosf(4.f*PI*x), 0.f});
    }
    m.tube(wp, .028f, 8);

    m.st = S(0x9EA5AA, M_METAL, .58f, 0.f, .78f);
    m.cyl(vec3{-1.02f, .030f, -.215f}, vec3{1.02f, .030f, -.215f}, .030f, .030f, 8, true);
    m.cyl(vec3{-1.02f, .030f, .215f}, vec3{1.02f, .030f, .215f}, .030f, .030f, 8, true);
    for(int i = 0; i < 5; i++){
        float x = -1.f + .5f*i;
        m.cyl(vec3{x, .030f, -.215f}, vec3{x, .030f, .215f}, .030f, .030f, 8, true);
    }
    m.st = S(0x6F5237, M_METAL, .82f, 0.f, .35f);
    for(int i = 0; i < 5; i++){
        float x = -1.f + .5f*i, rr = .031f + r.r(-.0006f, .0012f);
        m.cyl(vec3{x-.018f, .088f, 0.f}, vec3{x+.018f, .088f, 0.f}, rr, rr, 6, true);
    }
    m.st = S(0x8E959A, M_METAL, .62f, 0.f, .75f);
    for(int k = -1; k <= 1; k++)
        m.roundBox(vec3{1.015f*(float)k, .007f, 0.f}, vec3{.085f, .007f, .29f}, .006f);
    m.st = S(0x5F6569, M_METAL, .55f, 0.f, .76f);
    for(int k = -1; k <= 1; k++)
        for(int a = -1; a <= 1; a += 2)
            for(int b = -1; b <= 1; b += 2){
                float x = 1.015f*(float)k + .055f*(float)a, z = .25f*(float)b;
                m.cyl(vec3{x, .014f, z}, vec3{x, .032f, z}, .012f, .0115f, 6, true);
            }

    auto torusXY = [&](vec3 cc, float R, float tr, int n, int seg){
        std::vector<vec3> p;
        for(int i = 0; i <= n; i++){
            float a = TAU*(float)i/(float)n;
            p.push_back(cc + vec3{cosf(a)*R, sinf(a)*R, 0.f});
        }
        m.tube(p, tr, seg);
    };

    auto addWheel = [&](float ax, float bend){
        vec3 cc{ax, .310f, 0.f};
        const int N = 18;
        auto P = [&](float a, float R){
            float w = sinf(2.f*a + PI);
            float f = 1.f + bend*(.07f*w + .025f*sinf(4.f*a));
            float z = bend*(.05f*w + .018f*sinf(3.f*a + PI*.5f));
            return cc + vec3{cosf(a)*R*f, sinf(a)*R*f, z};
        };
        std::vector<vec3> tire, rim;
        for(int i = 0; i <= N; i++){
            float a = TAU*(float)i/(float)N;
            tire.push_back(P(a, .292f));
            rim.push_back(P(a, .278f));
        }
        m.st = S(0x17181A, M_RUBBER, .86f, 0.f, 0.f);
        m.tube(tire, .018f, 6);
        m.st = S(0xB2B7BC, M_METAL, .50f, 0.f, .85f);
        m.tube(rim, .0075f, 4);
        m.st = S(0x555A5E, M_METAL, .58f, 0.f, .72f);
        m.cyl(cc + vec3{0.f,0.f,-.050f}, cc + vec3{0.f,0.f,.050f}, .0135f, .0135f, 6, true);
        m.st = S(0x9AA0A5, M_METAL, .50f, 0.f, .85f);
        m.cyl(cc + vec3{0.f,0.f,-.065f}, cc + vec3{0.f,0.f,.065f}, .005f, .005f, 4, true);
        for(int i = 0; i < 12; i++){
            float a = TAU*(float)i/12.f + .08f;
            float hz = (i & 1) ? .011f : -.011f;
            m.cyl(cc + vec3{0.f,0.f,hz}, P(a, .272f), .0018f, .0018f, 4, false);
        }
    };

    m.X = X0 * mTrans(vec3{-.255f, lift, B}) * mQuat(qaxis(vec3{1.f,0.f,0.f}, -th));
    addWheel(-.53f, 0.f);
    addWheel(.53f, 0.f);

    m.st = S(0x8E2E26, M_CARPAINT, .50f, 0.f, .18f);
    m.cyl(vec3{-.205f, .733f, 0.f}, vec3{.355f, .742f, 0.f}, .0165f, .0155f, 6, true);
    m.cyl(vec3{.382f, .638f, 0.f}, vec3{-.095f, .285f, 0.f}, .019f, .018f, 6, true);
    m.cyl(vec3{-.100f, .268f, 0.f}, vec3{-.205f, .741f, 0.f}, .018f, .0165f, 6, true);
    m.cyl(vec3{.388f, .622f, 0.f}, vec3{.350f, .762f, 0.f}, .0225f, .0225f, 8, true);
    for(int sd = -1; sd <= 1; sd += 2){
        float z = (float)sd;
        m.tube(std::vector<vec3>{vec3{-.100f,.270f,.032f*z}, vec3{-.320f,.285f,.050f*z}, vec3{-.530f,.310f,.052f*z}}, .0095f, 5);
        m.cyl(vec3{-.530f,.310f,.052f*z}, vec3{-.205f,.705f,.012f*z}, .0085f, .0085f, 5, true);
        m.tube(std::vector<vec3>{vec3{.388f,.607f,.030f*z}, vec3{.435f,.492f,.047f*z}, vec3{.500f,.360f,.052f*z}, vec3{.530f,.310f,.052f*z}}, .0105f, 5);
    }
    m.cyl(vec3{.388f,.607f,-.039f}, vec3{.388f,.607f,.039f}, .015f, .015f, 6, true);

    m.st = S(0xBDC2C6, M_METAL, .48f, 0.f, .85f);
    m.cyl(vec3{-.205f,.738f,0.f}, vec3{-.235f,.840f,0.f}, .0105f, .0105f, 6, true);
    m.cyl(vec3{-.235f,.840f,-.026f}, vec3{-.235f,.840f,.026f}, .014f, .014f, 6, true);
    m.st = S(0x30231D, M_CLOTH, .78f, 0.f, 0.f);
    m.ball(vec3{-.235f,.861f,0.f}, vec3{.135f,.027f,.061f}, 12, 7);

    m.st = S(0xB8BDC1, M_METAL, .48f, 0.f, .85f);
    m.cyl(vec3{.352f,.765f,0.f}, vec3{.402f,.830f,0.f}, .0125f, .011f, 6, true);
    m.tube(std::vector<vec3>{vec3{.375f,.830f,-.25f}, vec3{.390f,.832f,-.13f}, vec3{.402f,.835f,0.f}, vec3{.390f,.832f,.13f}, vec3{.375f,.830f,.25f}}, .0115f, 6);
    for(int sd = -1; sd <= 1; sd += 2)
        m.cyl(vec3{.390f,.821f,.170f*(float)sd}, vec3{.455f,.800f,.170f*(float)sd}, .005f, .004f, 4, true);
    m.st = S(0x18191B, M_RUBBER, .82f, 0.f, 0.f);
    m.cyl(vec3{.375f,.830f,-.255f}, vec3{.375f,.830f,-.170f}, .0148f, .0148f, 6, true);
    m.cyl(vec3{.375f,.830f,.170f}, vec3{.375f,.830f,.255f}, .0148f, .0148f, 6, true);

    vec3 bb{-.100f,.270f,0.f};
    m.st = S(0x71777B, M_METAL, .55f, 0.f, .80f);
    m.cyl(bb + vec3{0.f,0.f,-.080f}, bb + vec3{0.f,0.f,.080f}, .016f, .016f, 8, true);
    m.st = S(0x36393A, M_METAL, .58f, 0.f, .65f);
    torusXY(bb + vec3{0.f,0.f,.062f}, .085f, .007f, 14, 4);
    torusXY(vec3{-.530f,.310f,.062f}, .043f, .006f, 10, 4);
    for(int i = 0; i < 3; i++){
        float a = TAU*(float)i/3.f + .4f;
        m.cyl(bb + vec3{0.f,0.f,.062f}, bb + vec3{cosf(a)*.078f, sinf(a)*.078f, .062f}, .0055f, .004f, 4, false);
    }
    m.cyl(vec3{-.100f,.355f,.062f}, vec3{-.530f,.353f,.062f}, .0045f, .0045f, 4, false);
    m.cyl(vec3{-.100f,.185f,.062f}, vec3{-.530f,.267f,.062f}, .0045f, .0045f, 4, false);
    m.box(vec3{-.530f,.253f,.062f}, vec3{.018f,.029f,.011f});
    m.st = S(0xBDC2C6, M_METAL, .48f, 0.f, .85f);
    vec3 pd[2] = {vec3{bb.x+.105f, bb.y+.105f, .079f}, vec3{bb.x-.105f, bb.y-.105f, -.079f}};
    for(int k = 0; k < 2; k++){
        float z = k ? .079f : -.079f;
        m.cyl(bb + vec3{0.f,0.f,z}, pd[k], .0085f, .0085f, 5, true);
        m.cyl(pd[k], vec3{pd[k].x, pd[k].y, k ? .155f : -.155f}, .006f, .006f, 4, true);
    }
    m.st = S(0x25272A, M_RUBBER, .80f, 0.f, 0.f);
    for(int k = 0; k < 2; k++)
        m.box(vec3{pd[k].x, pd[k].y, k ? .138f : -.138f}, vec3{.046f,.008f,.032f});

    m.X = X0 * mTrans(vec3{-.020f, lift, -B}) * mQuat(qaxis(vec3{1.f,0.f,0.f}, th));
    float bendB = .95f + r.r(0.f, .18f);
    addWheel(-.53f, bendB);

    m.st = S(0x4F625C, M_CARPAINT, .68f, 0.f, .08f);
    m.cyl(vec3{-.205f, .733f, 0.f}, vec3{.355f, .742f, 0.f}, .0165f, .0155f, 6, true);
    m.cyl(vec3{.382f, .638f, 0.f}, vec3{-.095f, .285f, 0.f}, .019f, .018f, 6, true);
    m.cyl(vec3{-.100f, .268f, 0.f}, vec3{-.205f, .741f, 0.f}, .018f, .0165f, 6, true);
    m.cyl(vec3{.388f, .622f, 0.f}, vec3{.350f, .762f, 0.f}, .0225f, .0225f, 8, true);
    for(int sd = -1; sd <= 1; sd += 2){
        float z = (float)sd;
        m.tube(std::vector<vec3>{vec3{-.100f,.270f,.032f*z}, vec3{-.320f,.285f,.050f*z}, vec3{-.530f,.310f,.052f*z}}, .0095f, 5);
        m.cyl(vec3{-.530f,.310f,.052f*z}, vec3{-.205f,.705f,.012f*z}, .0085f, .0085f, 5, true);
        m.tube(std::vector<vec3>{vec3{.388f,.607f,.030f*z}, vec3{.435f,.492f,.047f*z}, vec3{.500f,.360f,.052f*z}, vec3{.530f,.310f,.052f*z}}, .0105f, 5);
    }
    m.cyl(vec3{.388f,.607f,-.039f}, vec3{.388f,.607f,.039f}, .015f, .015f, 6, true);
    m.st = S(0x6B4B31, M_METAL, .86f, 0.f, .25f);
    m.cyl(vec3{.027f,.375f,0.f}, vec3{.069f,.407f,0.f}, .0205f, .0205f, 6, true);
    m.cyl(vec3{-.1532f,.5085f,0.f}, vec3{-.1628f,.5515f,0.f}, .0195f, .0195f, 6, true);
    m.cyl(vec3{-.198f,.716f,0.f}, vec3{-.207f,.748f,0.f}, .020f, .019f, 8, true);
    m.st = S(0x555A5E, M_METAL, .58f, 0.f, .72f);
    m.cyl(bb + vec3{0.f,0.f,-.075f}, bb + vec3{0.f,0.f,.075f}, .016f, .016f, 8, true);
    m.st = S(0xA6ACB1, M_METAL, .52f, 0.f, .82f);
    m.cyl(vec3{.352f,.765f,0.f}, vec3{.402f,.830f,0.f}, .0125f, .011f, 6, true);
    m.tube(std::vector<vec3>{vec3{.375f,.830f,-.25f}, vec3{.390f,.832f,-.13f}, vec3{.402f,.835f,0.f}, vec3{.390f,.832f,.13f}, vec3{.375f,.830f,.25f}}, .0115f, 6);
    m.cyl(vec3{.390f,.821f,.170f}, vec3{.455f,.800f,.170f}, .005f, .004f, 4, true);

    auto addLock = [&](int side, float bx, float xh){
        m.X = X0;
        float sl = .391f*4.f*PI*sinf(4.f*PI*xh);
        vec3 Pr{xh, .479f - .391f*cosf(4.f*PI*xh), 0.f};
        float lx = xh - bx, fr = (lx + .205f)/.56f, yl = .733f + .009f*fr;
        vec3 Pt{xh, lift + yl*ct, (float)side*(B - yl*sn)};
        vec3 C = (Pr + Pt)*.5f;
        C.z -= (float)side*.006f;
        int sg = sl > 0.f ? 1 : -1;
        vec3 u = norm(vec3{-.5f*(float)sg, 1.f, 0.f});
        vec3 nr = cross(u, vec3{0.f,0.f,1.f});
        auto ext = [&](vec3 tv, float rad){
            tv = norm(tv);
            float cc = fabsf(dot(tv, nr));
            if(cc < .2f) cc = .2f;
            if(cc > .97f) cc = .97f;
            float ut = dot(u, tv), ss = 1.f - cc*cc;
            return rad*sqrtf(ut*ut/(cc*cc) + 1.f - ut*ut/ss);
        };
        float qr = dot(Pr - C, u) + ext(vec3{1.f, sl, 0.f}, .028f);
        float qt = dot(Pt - C, u) + ext(vec3{.56f, .009f*ct, -.009f*sn*(float)side}, .016f);
        float qm = qr > qt ? qr : qt;
        const float R = .10f, rf = .009f, L = .145f;
        vec3 O = C + u*(qm - (R - rf));
        m.st = S(0x242629, M_PLAIN, .58f, 0.f, .15f);
        vec3 Ob = O - u*(L + .020f);
        m.cyl(Ob + vec3{0.f,0.f,-(R+.030f)}, Ob + vec3{0.f,0.f,R+.030f}, .023f, .023f, 10, true);
        m.st = S(0xA5ABB0, M_METAL, .50f, 0.f, .85f);
        m.cyl(O - u*(L+.005f) - vec3{0.f,0.f,R}, O - vec3{0.f,0.f,R}, rf, rf, 8, true);
        m.cyl(O - u*(L+.005f) + vec3{0.f,0.f,R}, O + vec3{0.f,0.f,R}, rf, rf, 8, true);
        std::vector<vec3> bp;
        for(int i = 0; i <= 10; i++){
            float ph = -PI*.5f + PI*(float)i/10.f;
            bp.push_back(O + u*(R*cosf(ph)) + vec3{0.f,0.f,R*sinf(ph)});
        }
        m.tube(bp, rf, 8);
    };
    addLock(1, -.255f, -.317f);
    addLock(-1, -.020f, -.175f);
    m.X = X0;
}

static void dsCementMixer(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsCementMixer>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;
    auto v3 = [](float x, float y, float z) -> vec3 {
        vec3 v;
        v.x = x;
        v.y = y;
        v.z = z;
        return v;
    };
    const float tilt = 0.42f;
    const mat4 drum = X0 * mTrans(v3(0.04f, 1.00f, 0.0f)) * mQuat(qaxis(v3(0.0f, 0.0f, 1.0f), tilt));

    const auto fDrum = S(0x2E5B4E, M_CARPAINT, 0.56f, 0.0f, 0.20f);
    const auto fInner = S(0x25272A, M_METAL, 0.86f, 0.0f, 0.25f);
    const auto fSteel = S(0x747A7E, M_METAL, 0.48f, 0.0f, 0.82f);
    const auto fDark = S(0x3B4045, M_METAL, 0.58f, 0.0f, 0.62f);
    const auto fFrame = S(0x3E5664, M_CARPAINT, 0.64f, 0.0f, 0.30f);
    const auto fRubber = S(0x1C1D1F, M_RUBBER, 0.93f, 0.0f, 0.0f);
    const auto fMotor = S(0x35434B, M_METAL, 0.60f, 0.0f, 0.45f);
    const auto fRim = S(0x7B7F80, M_METAL, 0.56f, 0.0f, 0.60f);
    const auto fRed = S(0x9C3D2E, M_CARPAINT, 0.58f, 0.0f, 0.18f);
    const auto fRust = S(0x6E452C, M_METAL, 0.88f, 0.0f, 0.10f);
    const auto fConc = S(0x9B978F, M_STONE, 0.96f, 0.0f, 0.0f);

    auto drumR = [](float x) -> float {
        if (x <= 0.05f) {
            float t = (x + 0.10f) / 0.30f;
            float q = 1.0f - t * t;
            if (q < 0.0f) q = 0.0f;
            return 0.30f * std::sqrt(q);
        }
        return 0.260f + (0.215f - 0.260f) * (x - 0.05f) / 0.31f;
    };

    auto ringYZ = [&](float x, float R, int n) -> std::vector<vec3> {
        std::vector<vec3> p;
        p.reserve(n + 1);
        for (int i = 0; i <= n; ++i) {
            float a = TAU * float(i) / float(n);
            p.push_back(v3(x, R * std::cos(a), R * std::sin(a)));
        }
        return p;
    };

    auto ringXY = [&](float cx, float cy, float z, float R, int n) -> std::vector<vec3> {
        std::vector<vec3> p;
        p.reserve(n + 1);
        for (int i = 0; i <= n; ++i) {
            float a = -PI * 0.5f + TAU * float(i) / float(n);
            p.push_back(v3(cx + R * std::cos(a), cy + R * std::sin(a), z));
        }
        return p;
    };

    m.X = drum;
    m.st = fDrum;
    m.ball(v3(-0.10f, 0.0f, 0.0f), v3(0.30f, 0.30f, 0.30f), 24, 12);
    m.cyl(v3(0.05f, 0.0f, 0.0f), v3(0.36f, 0.0f, 0.0f), 0.260f, 0.215f, 24, false);

    m.st = fDark;
    m.tube(ringYZ(0.05f, 0.266f, 24), 0.022f, 8);
    m.tube(ringYZ(0.36f, 0.213f, 24), 0.014f, 8);

    m.st = fInner;
    m.cyl(v3(0.10f, 0.0f, 0.0f), v3(0.275f, 0.0f, 0.0f), 0.238f, 0.224f, 20, true);

    m.st = fSteel;
    for (int i = 0; i < 6; ++i) {
        float a = TAU * float(i) / 6.0f + 0.22f;
        m.X = drum * mQuat(qaxis(v3(1.0f, 0.0f, 0.0f), a));
        m.box(v3(0.305f, 0.175f, 0.0f), v3(0.035f, 0.043f, 0.011f));
    }

    m.X = drum;
    m.tube(ringYZ(-0.16f, 0.288f, 20), 0.030f, 8);
    for (int i = 0; i < 20; ++i) {
        float a = PI + TAU * float(i) / 20.0f;
        m.X = drum * mTrans(v3(-0.16f, 0.0f, 0.0f)) * mQuat(qaxis(v3(1.0f, 0.0f, 0.0f), a));
        m.box(v3(0.0f, 0.328f, 0.0f), v3(0.030f, 0.020f, 0.019f));
    }

    m.st = fDark;
    for (int i = 0; i < 10; ++i) {
        float a = PI + TAU * (float(i) + 0.5f) / 20.0f;
        m.X = drum * mTrans(v3(-0.16f, 0.0f, 0.0f)) * mQuat(qaxis(v3(1.0f, 0.0f, 0.0f), a));
        m.cyl(v3(0.0f, 0.316f, 0.0f), v3(0.0f, 0.335f, 0.0f), 0.011f, 0.011f, 6, true);
    }

    m.st = fSteel;
    m.X = drum;
    m.cyl(v3(-0.205f, -0.400f, 0.0f), v3(-0.115f, -0.400f, 0.0f), 0.052f, 0.052f, 14, true);

    auto drumSplat = [&](float x, float R, float ang, float sc) {
        float rr = R - 0.004f;
        m.X = drum * mTrans(v3(x, rr * std::cos(ang), rr * std::sin(ang)))
                    * mQuat(qaxis(v3(1.0f, 0.0f, 0.0f), ang));
        m.ball(v3(0.0f, 0.0f, 0.0f), v3(0.030f * sc, 0.022f * sc, 0.026f * sc), 8, 4);
    };

    m.st = fConc;
    const float sax[5] = {-0.135f, 0.140f, 0.245f, -0.275f, 0.325f};
    const float san[5] = {1.10f, 2.45f, 0.55f, -0.60f, 0.20f};
    int sats = 0;
    for (int i = 0; i < 5; ++i) {
        float x = clampf(sax[i] + r.r(-0.018f, 0.018f), -0.34f, 0.34f);
        float ang = san[i] + r.r(-0.16f, 0.16f);
        float sc = r.r(0.80f, 1.18f);
        drumSplat(x, drumR(x), ang, sc);
        if (sats < 3 && r.chance(0.62f)) {
            ++sats;
            float xs = clampf(x + (r.chance(0.5f) ? 1.0f : -1.0f) * r.r(0.032f, 0.055f), -0.34f, 0.345f);
            float ang2 = ang + r.r(-0.32f, 0.32f) + 0.12f;
            drumSplat(xs, drumR(xs), ang2, sc * r.r(0.38f, 0.55f));
        }
    }
    {
        float a = -0.30f;
        float rr = 0.225f;
        m.X = drum * mTrans(v3(0.36f, rr * std::cos(a), rr * std::sin(a)))
                    * mQuat(qaxis(v3(1.0f, 0.0f, 0.0f), a));
        m.ball(v3(0.0f, 0.0f, 0.0f), v3(0.024f, 0.014f, 0.022f), 8, 4);
    }

    m.X = X0;
    m.st = fFrame;
    for (int s = -1; s <= 1; s += 2) {
        float z = float(s);
        m.cyl(v3(-0.36f, 0.24f, 0.275f * z), v3(0.43f, 0.62f, 0.23f * z), 0.024f, 0.024f, 10, true);
        m.cyl(v3(0.56f, 0.03f, 0.24f * z), v3(0.43f, 0.62f, 0.23f * z), 0.026f, 0.026f, 10, true);
        m.cyl(v3(-0.36f, 0.24f, 0.275f * z), v3(-0.58f, 0.28f, 0.27f * z), 0.022f, 0.022f, 10, true);
        m.cyl(v3(0.13f, 0.476f, 0.247f * z), v3(0.13f, 0.68f, 0.205f * z), 0.022f, 0.022f, 8, true);
        m.cyl(v3(-0.22f, 0.307f, 0.267f * z), v3(-0.22f, 0.66f, 0.205f * z), 0.022f, 0.022f, 8, true);
    }
    m.cyl(v3(0.13f, 0.68f, -0.23f), v3(0.13f, 0.68f, 0.23f), 0.026f, 0.026f, 10, true);
    m.cyl(v3(-0.22f, 0.66f, -0.23f), v3(-0.22f, 0.66f, 0.23f), 0.026f, 0.026f, 10, true);
    m.cyl(v3(-0.42f, 0.275f, -0.28f), v3(-0.42f, 0.275f, 0.28f), 0.020f, 0.020f, 8, true);
    m.cyl(v3(-0.55f, 0.275f, -0.28f), v3(-0.55f, 0.275f, 0.28f), 0.020f, 0.020f, 8, true);
    m.cyl(v3(0.496f, 0.32f, -0.245f), v3(0.496f, 0.32f, 0.245f), 0.018f, 0.018f, 8, true);
    m.cyl(v3(0.26f, 0.538f, 0.240f), v3(0.26f, 0.88f, 0.240f), 0.022f, 0.022f, 8, true);
    m.box(v3(-0.48f, 0.30f, 0.0f), v3(0.135f, 0.020f, 0.19f));

    m.st = fRubber;
    m.box(v3(0.13f, 0.7075f, 0.0f), v3(0.050f, 0.0275f, 0.080f));
    m.box(v3(-0.22f, 0.693f, 0.0f), v3(0.050f, 0.030f, 0.075f));
    for (int s = -1; s <= 1; s += 2) {
        float z = float(s);
        m.cyl(v3(0.56f, 0.0f, 0.24f * z), v3(0.56f, 0.045f, 0.24f * z), 0.055f, 0.048f, 12, true);
    }

    m.st = fMotor;
    m.roundBox(v3(-0.47f, 0.46f, 0.0f), v3(0.13f, 0.14f, 0.15f), 0.02f);
    for (int i = -2; i <= 2; ++i)
        m.box(v3(-0.47f, 0.604f, 0.045f * float(i)), v3(0.090f, 0.010f, 0.012f));

    m.st = fDark;
    m.box(v3(-0.44f, 0.52f, 0.163f), v3(0.040f, 0.040f, 0.020f));
    m.box(v3(-0.163f, 0.555f, 0.0f), v3(0.183f, 0.032f, 0.040f));

    m.st = fRust;
    for (int i = 0; i < 4; ++i) {
        float bx = (i < 2) ? -0.585f : -0.365f;
        float bz = (i % 2 == 0) ? -0.172f : 0.172f;
        m.cyl(v3(bx, 0.320f, bz), v3(bx, 0.347f, bz), 0.013f, 0.011f, 6, true);
    }
    m.cyl(v3(-0.36f, 0.24f, -0.34f), v3(-0.36f, 0.24f, 0.34f), 0.025f, 0.025f, 10, true);

    m.st = fDark;
    m.cyl(v3(0.26f, 0.88f, 0.225f), v3(0.26f, 0.88f, 0.335f), 0.024f, 0.024f, 10, true);
    const float hx0 = 0.26f, hy0 = 0.88f, hz0 = 0.335f;
    m.st = fRed;
    m.tube(ringXY(hx0, hy0, hz0, 0.14f, 18), 0.018f, 8);
    for (int i = 0; i < 4; ++i) {
        float a = TAU * float(i) / 4.0f + 0.10f;
        m.cyl(v3(hx0 + 0.038f * std::cos(a), hy0 + 0.038f * std::sin(a), hz0),
              v3(hx0 + 0.128f * std::cos(a), hy0 + 0.128f * std::sin(a), hz0),
              0.011f, 0.011f, 6, true);
    }
    m.st = fDark;
    m.cyl(v3(hx0, hy0, hz0 - 0.050f), v3(hx0, hy0, hz0 + 0.050f), 0.045f, 0.045f, 12, true);
    m.st = fRubber;
    float ka = 0.92f;
    float kx = hx0 + 0.14f * std::cos(ka), ky = hy0 + 0.14f * std::sin(ka);
    m.cyl(v3(kx, ky, hz0), v3(kx, ky, hz0 + 0.070f), 0.016f, 0.016f, 6, true);
    m.ball(v3(kx, ky, hz0 + 0.075f), v3(0.025f, 0.025f, 0.028f), 8, 4);

    for (int s = -1; s <= 1; s += 2) {
        float wx = -0.36f, wy = 0.24f, wz = 0.36f * float(s);
        m.st = fRubber;
        m.tube(ringXY(wx, wy, wz, 0.195f, 20), 0.045f, 8);
        m.ball(v3(wx, 0.024f, wz), v3(0.075f, 0.024f, 0.048f), 8, 4);
        m.st = fRim;
        m.tube(ringXY(wx, wy, wz, 0.152f, 16), 0.018f, 6);
        for (int i = 0; i < 4; ++i) {
            float a = TAU * float(i) / 4.0f + 0.15f;
            m.cyl(v3(wx + 0.036f * std::cos(a), wy + 0.036f * std::sin(a), wz),
                  v3(wx + 0.142f * std::cos(a), wy + 0.142f * std::sin(a), wz),
                  0.012f, 0.012f, 6, true);
        }
        m.st = fDark;
        m.cyl(v3(wx, wy, wz - 0.050f), v3(wx, wy, wz + 0.050f), 0.050f, 0.050f, 10, true);
    }

    m.st = fConc;
    m.ball(v3(-0.445f, 0.606f, 0.025f), v3(0.050f, 0.018f, 0.035f), 8, 4);
    m.ball(v3(-0.405f, 0.405f, 0.153f), v3(0.036f, 0.050f, 0.016f), 8, 4);
    m.ball(v3(0.37f, 0.007f, 0.07f), v3(0.070f, 0.007f, 0.045f), 8, 4);
    m.ball(v3(0.32f, 0.006f, 0.12f), v3(0.045f, 0.006f, 0.030f), 8, 4);
    m.ball(v3(0.405f, 0.005f, 0.125f), v3(0.028f, 0.005f, 0.022f), 8, 4);

    m.X = X0;
}

static void dsBrickPallet(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsBrickPallet>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;

    const auto fWoodA = S(0xB58A56, M_WOOD, 0.84f, 0.0f, 0.0f);
    const auto fWoodB = S(0x966D43, M_WOOD, 0.88f, 0.0f, 0.0f);
    const auto fWoodC = S(0xC19A66, M_WOOD, 0.80f, 0.0f, 0.0f);
    const auto fWoodD = S(0x5D4228, M_WOOD, 0.90f, 0.0f, 0.0f);
    const auto fNail = S(0x494743, M_METAL, 0.58f, 0.0f, 0.75f);
    const auto fBr1 = S(0x9B4A34, M_STONE, 0.86f, 0.0f, 0.0f);
    const auto fBr2 = S(0x7E3A2A, M_STONE, 0.90f, 0.0f, 0.0f);
    const auto fBr3 = S(0xAC5D3F, M_STONE, 0.83f, 0.0f, 0.0f);
    const auto fBr4 = S(0x99543C, M_STONE, 0.88f, 0.0f, 0.0f);
    const auto fStrap = S(0x65737C, M_METAL, 0.50f, 0.0f, 0.82f);
    const auto fClasp = S(0x8B959C, M_METAL, 0.48f, 0.0f, 0.88f);
    const auto fFilm = S(0xB7C8C9, M_PLAIN, 0.52f, 0.0f, 0.0f);

    auto place = [&](vec3 p, float yaw) {
        m.X = X0 * mTrans(p) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw));
    };
    auto putBox = [&](vec3 p, vec3 h, float yaw) {
        place(p, yaw);
        m.box(vec3{0.0f, 0.0f, 0.0f}, h);
    };

    const float palH = 0.144f;

    m.st = fWoodB;
    for (int k = -1; k <= 1; ++k) {
        float xc = r.r(-0.0004f, 0.0004f);
        float yaw = r.r(-0.0005f, 0.0005f);
        putBox(vec3{xc, 0.0375f, 0.42f * k}, vec3{0.475f, 0.0375f, 0.050f}, yaw);
    }

    m.st = fWoodA;
    for (int k = -1; k <= 1; ++k) {
        float xc = 0.36f * k + r.r(-0.001f, 0.001f);
        float zc = r.r(-0.001f, 0.001f);
        float yaw = r.r(-0.001f, 0.001f);
        putBox(vec3{xc, 0.0975f, zc}, vec3{0.055f, 0.0225f, 0.475f}, yaw);
    }

    float zb[7];
    for (int k = 0; k < 7; ++k) zb[k] = -0.432f + 0.144f * k + r.r(-0.0008f, 0.0008f);
    for (int k = 0; k < 7; ++k) {
        int wc = r.i(3);
        if (wc == 0) m.st = fWoodA;
        else if (wc == 1) m.st = fWoodB;
        else m.st = fWoodC;
        float xc = r.r(-0.0008f, 0.0008f);
        float yaw = r.r(-0.0015f, 0.0015f);
        putBox(vec3{xc, 0.132f, zb[k]}, vec3{0.497f, 0.012f, 0.065f}, yaw);
    }

    m.st = fNail;
    for (int k = 0; k < 7; ++k) {
        putBox(vec3{0.489f, 0.1445f, zb[k]}, vec3{0.0055f, 0.002f, 0.0055f}, 0.0f);
        putBox(vec3{-0.489f, 0.1445f, zb[k]}, vec3{0.0055f, 0.002f, 0.0055f}, 0.0f);
    }
    for (int k = -1; k <= 1; ++k) {
        putBox(vec3{0.4765f, 0.050f, 0.42f * k}, vec3{0.0022f, 0.006f, 0.006f}, 0.0f);
    }

    m.st = fWoodD;
    putBox(vec3{-0.24f, 0.038f, 0.4710f}, vec3{0.12f, 0.0045f, 0.0015f}, 0.0f);
    putBox(vec3{0.22f, 0.030f, 0.4710f}, vec3{0.10f, 0.0035f, 0.0015f}, 0.0f);
    putBox(vec3{-0.21f, 0.042f, -0.4710f}, vec3{0.11f, 0.0040f, 0.0015f}, 0.0f);
    putBox(vec3{0.26f, 0.028f, -0.4710f}, vec3{0.09f, 0.0030f, 0.0015f}, 0.0f);
    putBox(vec3{0.4758f, 0.038f, -0.42f}, vec3{0.0015f, 0.008f, 0.008f}, 0.0f);
    putBox(vec3{0.4758f, 0.042f, 0.42f}, vec3{0.0015f, 0.007f, 0.007f}, 0.0f);
    putBox(vec3{0.4905f, 0.1442f, zb[0] + 0.032f}, vec3{0.0012f, 0.0006f, 0.015f}, 0.0f);
    putBox(vec3{0.4905f, 0.1442f, zb[5] - 0.030f}, vec3{0.0012f, 0.0006f, 0.015f}, 0.0f);

    auto pickBrick = [&]() {
        int c = r.i(100);
        if (c < 58) m.st = fBr1;
        else if (c < 78) m.st = fBr2;
        else if (c < 90) m.st = fBr3;
        else m.st = fBr4;
    };

    const float bw = 0.115f;
    const float bl = 0.235f;
    const float bh = 0.071f;
    const float pX = 0.1205f;
    const float pZ = 0.241f;
    const float hh = bh * 0.5f;

    for (int lay = 0; lay < 11; ++lay) {
        bool rot = (lay % 2 == 0);
        float yc = palH + lay * bh + hh;
        for (int i = 0; i < 8; ++i) {
            float xi = -3.5f * pX + i * pX;
            for (int j = 0; j < 4; ++j) {
                float zj = -1.5f * pZ + j * pZ;
                vec3 p, h;
                if (rot) {
                    p = vec3{zj + r.r(-0.0015f, 0.0015f), yc, xi + r.r(-0.0015f, 0.0015f)};
                    h = vec3{bl * 0.5f * (1.0f + r.r(-0.008f, 0.008f)), hh,
                             bw * 0.5f * (1.0f + r.r(-0.020f, 0.008f))};
                } else {
                    p = vec3{xi + r.r(-0.0015f, 0.0015f), yc, zj + r.r(-0.0015f, 0.0015f)};
                    h = vec3{bw * 0.5f * (1.0f + r.r(-0.020f, 0.008f)), hh,
                             bl * 0.5f * (1.0f + r.r(-0.008f, 0.008f))};
                }
                float yaw = r.r(-0.010f, 0.010f);
                pickBrick();
                putBox(p, h, yaw);
            }
        }
    }

    const float topBase = palH + 11.0f * bh;
    const float topYc = topBase + hh;
    for (int i = 0; i < 8; ++i) {
        float xi = -3.5f * pX + i * pX;
        for (int j = 0; j < 4; ++j) {
            float zj = -1.5f * pZ + j * pZ;
            if (j == 3 && i >= 4) continue;
            vec3 p{xi + r.r(-0.0010f, 0.0010f), topYc, zj + r.r(-0.0010f, 0.0010f)};
            vec3 h{bw * 0.5f * (1.0f + r.r(-0.018f, 0.008f)), hh,
                   bl * 0.5f * (1.0f + r.r(-0.012f, 0.004f))};
            float yaw = r.r(-0.008f, 0.008f);
            pickBrick();
            putBox(p, h, yaw);
        }
    }

    m.st = fBr2;
    putBox(vec3{0.032f, topYc, 0.348f}, vec3{0.028f, hh, 0.082f}, r.r(-0.015f, 0.015f));

    const float fb = topBase;
    m.st = fBr2;
    putBox(vec3{0.300f, fb + 0.028f, 0.340f}, vec3{0.090f, 0.028f, 0.055f}, 0.12f);
    m.st = fBr3;
    putBox(vec3{0.440f, fb + 0.032f, 0.278f}, vec3{0.034f, 0.032f, 0.032f}, 0.03f);
    m.st = fBr1;
    putBox(vec3{0.155f, fb + 0.022f, 0.412f}, vec3{0.045f, 0.022f, 0.035f}, 0.08f);
    m.st = fBr4;
    putBox(vec3{0.255f, fb + 0.025f, 0.448f}, vec3{0.045f, 0.025f, 0.025f}, 0.10f);
    m.st = fBr2;
    putBox(vec3{0.435f, fb + 0.030f, 0.440f}, vec3{0.028f, 0.030f, 0.028f}, 0.06f);
    m.st = fBr1;
    putBox(vec3{0.120f, fb + 0.023f, 0.300f}, vec3{0.035f, 0.023f, 0.025f}, 0.07f);
    m.st = fBr3;
    putBox(vec3{0.300f, fb + 0.014f, 0.264f}, vec3{0.030f, 0.014f, 0.015f}, 0.03f);
    m.st = fBr4;
    putBox(vec3{0.110f, fb + 0.017f, 0.352f}, vec3{0.030f, 0.017f, 0.015f}, 0.05f);

    for (int k = -1; k <= 1; k += 2) {
        float zs = 0.205f * k;
        m.st = fStrap;
        putBox(vec3{0.4845f, 0.570f, zs}, vec3{0.0030f, 0.426f, 0.017f}, 0.0f);
        putBox(vec3{-0.4845f, 0.570f, zs}, vec3{0.0030f, 0.426f, 0.017f}, 0.0f);
        putBox(vec3{0.0f, 0.998f, zs}, vec3{0.4875f, 0.002f, 0.017f}, 0.0f);
        m.st = fClasp;
        putBox(vec3{0.4895f, 0.690f, zs}, vec3{0.0045f, 0.034f, 0.022f}, 0.0f);
        m.st = fStrap;
        putBox(vec3{0.4940f, 0.706f, zs}, vec3{0.0014f, 0.004f, 0.014f}, 0.0f);
        putBox(vec3{0.4940f, 0.674f, zs}, vec3{0.0014f, 0.004f, 0.014f}, 0.0f);
    }

    float phs[4];
    for (int f = 0; f < 4; ++f) phs[f] = r.r(0.0f, TAU);

    auto topBand = [&](int f, float along) {
        float ph = phs[f];
        float yt = 0.325f + 0.030f * std::sin(15.0f * along + ph)
                 + 0.016f * std::sin(33.0f * along + ph * 1.7f)
                 + 0.008f * std::sin(57.0f * along - ph * 0.6f);
        if (f == 0 || f == 2) {
            float q = clampf((along - 0.30f) / 0.18f, 0.0f, 1.0f);
            q = q * q * (3.0f - 2.0f * q);
            yt = lerp(yt, 0.240f, q);
        }
        return yt;
    };

    auto tongueTop = [&](int f, float along) {
        const float a0 = 0.105f;
        const float ap = 0.175f;
        const float filmL = 0.483f;
        float t;
        if (along < ap) {
            t = lerp(0.495f, 0.675f, clampf((along - a0) / (ap - a0), 0.0f, 1.0f));
        } else {
            t = lerp(0.675f, 0.255f, clampf((along - ap) / (filmL - ap), 0.0f, 1.0f));
        }
        t += 0.010f * std::sin(73.0f * along + phs[f] * 2.3f)
           + 0.006f * std::sin(131.0f * along + phs[f]);
        float yb = topBand(f, along);
        if (t < yb + 0.006f) t = yb + 0.006f;
        return t;
    };

    auto filmOff = [&](float along, float y, float ph) {
        return 0.4796f + 0.0013f * std::sin(21.0f * along + 7.0f * y + ph)
                       + 0.0005f * std::sin(47.0f * along - 11.0f * y + 1.9f * ph);
    };

    auto filmQuad = [&](vec3 a, vec3 b, vec3 c, vec3 d) {
        m.quad(a, b, c, d);
        m.quad(d, c, b, a);
    };

    m.X = X0;
    m.st = fFilm;

    const vec3 fn[4] = { vec3{1.0f, 0.0f, 0.0f}, vec3{-1.0f, 0.0f, 0.0f},
                         vec3{0.0f, 0.0f, 1.0f}, vec3{0.0f, 0.0f, -1.0f} };
    const vec3 ft[4] = { vec3{0.0f, 0.0f, 1.0f}, vec3{0.0f, 0.0f, 1.0f},
                         vec3{1.0f, 0.0f, 0.0f}, vec3{1.0f, 0.0f, 0.0f} };

    const float filmL = 0.483f;
    const int NU = 6;

    for (int f = 0; f < 4; ++f) {
        auto pf = [&](float u, float v) {
            float along = -filmL + 2.0f * filmL * u;
            float y = lerp(0.1442f, topBand(f, along), v);
            float off = filmOff(along, y, phs[f]);
            return fn[f] * off + vec3{0.0f, y, 0.0f} + ft[f] * along;
        };
        for (int iu = 0; iu < NU; ++iu) {
            for (int iv = 0; iv < 2; ++iv) {
                float u0 = iu / (float)NU, u1 = (iu + 1) / (float)NU;
                float v0 = iv / 2.0f, v1 = (iv + 1) / 2.0f;
                filmQuad(pf(u0, v0), pf(u1, v0), pf(u1, v1), pf(u0, v1));
            }
        }
    }

    for (int side = 0; side < 2; ++side) {
        int f = (side == 0 ? 0 : 2);
        auto pt = [&](float u, float v) {
            float along = lerp(0.105f, filmL, u);
            float yb = topBand(f, along) - 0.004f;
            float yt = tongueTop(f, along) - 0.002f;
            float y = lerp(yb, yt, v);
            float off = filmOff(along, y, phs[f]);
            return fn[f] * off + vec3{0.0f, y, 0.0f} + ft[f] * along;
        };
        for (int iu = 0; iu < NU; ++iu) {
            for (int iv = 0; iv < 3; ++iv) {
                float u0 = iu / (float)NU, u1 = (iu + 1) / (float)NU;
                float v0 = iv / 3.0f, v1 = (iv + 1) / 3.0f;
                filmQuad(pt(u0, v0), pt(u1, v0), pt(u1, v1), pt(u0, v1));
            }
        }
    }

    for (int side = 0; side < 2; ++side) {
        int f = (side == 0 ? 0 : 2);
        auto pflap = [&](float u, float v) {
            float along = lerp(0.205f, 0.365f, u);
            float yt = tongueTop(f, along) - 0.004f;
            float off = filmOff(along, yt, phs[f]);
            vec3 base = fn[f] * off + vec3{0.0f, yt, 0.0f} + ft[f] * along;
            float th = 2.35f * v;
            float out = 0.038f * std::sin(th) / 2.35f;
            float up = 0.038f * (1.0f - std::cos(th)) / 2.35f;
            float ripple = 1.0f + 0.16f * std::sin(11.0f * u + phs[f] * 1.3f);
            float shift = 0.018f * v * (0.3f + 0.7f * u);
            return base + fn[f] * (out * ripple) + vec3{0.0f, up, 0.0f} + ft[f] * shift;
        };
        for (int iu = 0; iu < NU; ++iu) {
            for (int iv = 0; iv < 5; ++iv) {
                float u0 = iu / (float)NU, u1 = (iu + 1) / (float)NU;
                float v0 = iv / 5.0f, v1 = (iv + 1) / 5.0f;
                filmQuad(pflap(u0, v0), pflap(u1, v0), pflap(u1, v1), pflap(u0, v1));
            }
        }
    }

    m.X = X0;
}

static void dsShopPlanters(MB &m, int seed)
{
  if (NightMesh::append<grid_placed_dsShopPlanters>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);
    auto V = [](float x, float y, float z) { return vec3{x, y, z}; };
    auto mixc = [](int a, int b, float t) {
        int ar = (a >> 16) & 255, ag = (a >> 8) & 255, ab = a & 255;
        int br = (b >> 16) & 255, bg = (b >> 8) & 255, bb = b & 255;
        return ((int)(ar + (br - ar) * t) << 16) | ((int)(ag + (bg - ag) * t) << 8) | (int)(ab + (bb - ab) * t);
    };
    const int G1[3] = { 0x3B5630, 0x49653A, 0x567243 };
    const int G2[3] = { 0x3F5D31, 0x4D6C3B, 0x5B7A46 };
    const int G3[3] = { 0x35502C, 0x415F35, 0x4E6C3E };
    const int RD[3] = { 0x9E2F28, 0xB83C30, 0xCC4B3B };
    // double-sided bent leaf: kite quad folded along the midrib (2 tris per side)
    auto leaf = [&](vec3 p, vec3 f0, vec3 n0, float L, float W, float curl, int col, float rough) {
        vec3 f = norm(f0);
        vec3 n = n0 - f * dot(n0, f);
        if (len(n) < 0.01f) n = cross(f, V(0, 0, 1));
        if (len(n) < 0.01f) n = cross(f, V(1, 0, 0));
        n = norm(n);
        vec3 sd = cross(f, n);
        vec3 B = p;
        vec3 T = p + f * L + n * (L * curl);
        vec3 M1 = p + f * (L * 0.45f) + sd * (W * 0.5f) - n * (W * 0.16f);
        vec3 M2 = p + f * (L * 0.45f) - sd * (W * 0.5f) - n * (W * 0.16f);
        m.st = S(col, M_PLAIN, rough);
        m.quad(B, M1, T, M2);
        m.quad(M2, T, M1, B);
    };
    auto ivyOn = [&](const std::vector<vec3> &pts, vec3 nOut, int cnt) {
        vec3 th = norm(cross(V(0, 1, 0), nOut));
        for (int i = 0; i < cnt; i++) {
            float t = (i + r.r(0.15f, 0.85f)) / (float)cnt;
            float fi = t * (float)(pts.size() - 1);
            int k = (int)fi;
            if (k > (int)pts.size() - 2) k = (int)pts.size() - 2;
            vec3 p = lerp(pts[k], pts[k + 1], fi - k) + V(r.r(-0.003f, 0.003f), r.r(-0.003f, 0.003f), r.r(-0.003f, 0.003f));
            vec3 f0 = th * ((r.chance(0.5f) ? 1.0f : -1.0f) * r.r(0.55f, 1.0f)) + V(0, r.r(-0.40f, 0.40f), 0) + nOut * r.r(-0.06f, 0.06f);
            vec3 n0 = nOut * r.r(0.60f, 1.0f) + th * r.r(-0.50f, 0.50f) + V(0, r.r(-0.50f, 0.50f), 0);
            leaf(p, f0, n0, r.r(0.024f, 0.036f), r.r(0.016f, 0.026f), r.r(-0.10f, 0.12f), G3[r.i(3)], r.r(0.60f, 0.74f));
        }
    };

    // 1) Terracotta pot with boxwood
    const float pcx = -0.90f, pcz = 0.0f;
    m.X = X0;
    m.st = S(0xA8533A, M_STONE, 0.86f);
    m.cyl(V(pcx, 0.0f, pcz), V(pcx, 0.045f, pcz), 0.222f, 0.238f, 16, true);
    m.st = S(0xB25A3B, M_STONE, 0.84f);
    m.cyl(V(pcx, 0.02f, pcz), V(pcx, 0.40f, pcz), 0.195f, 0.280f, 24, false);
    m.st = S(0xBE6442, M_STONE, 0.82f);
    m.cyl(V(pcx, 0.38f, pcz), V(pcx, 0.43f, pcz), 0.279f, 0.295f, 24, false);
    m.st = S(0xBA5F3E, M_STONE, 0.83f);
    m.cyl(V(pcx, 0.43f, pcz), V(pcx, 0.48f, pcz), 0.295f, 0.290f, 24, false);
    m.st = S(0x3A281B, M_PLAIN, 0.95f);
    m.ball(V(pcx, 0.482f, pcz), V(0.291f, 0.030f, 0.291f), 14, 5);
    m.st = S(0x8C8377, M_STONE, 0.9f);
    m.ball(V(pcx + 0.17f, 0.505f, pcz - 0.09f), V(0.022f, 0.013f, 0.018f), 5, 3);
    m.st = S(0xA39786, M_STONE, 0.88f);
    m.ball(V(pcx - 0.14f, 0.502f, pcz + 0.12f), V(0.018f, 0.012f, 0.02f), 5, 3);
    m.st = S(0x776F64, M_STONE, 0.9f);
    m.ball(V(pcx - 0.02f, 0.507f, pcz - 0.18f), V(0.016f, 0.011f, 0.017f), 5, 3);

    // boxwood: dark twigs inside, real leaves on the surface
    const vec3 bC = V(pcx, 0.715f, pcz);
    m.X = X0;
    m.st = S(0x2A1E16, M_WOOD, 0.9f);
    m.cyl(V(pcx, 0.50f, pcz), V(pcx + r.r(-0.015f, 0.015f), 0.70f, pcz + r.r(-0.015f, 0.015f)), 0.014f, 0.008f, 6, false);
    for (int i = 0; i < 10; i++) {
        float cy = r.r(-0.60f, 0.95f);
        float ph = r.r(0.0f, TAU);
        float hr = sqrtf(1.0f - cy * cy);
        vec3 d = V(hr * cosf(ph), cy, hr * sinf(ph));
        vec3 a = V(pcx + r.r(-0.006f, 0.006f), r.r(0.545f, 0.695f), pcz + r.r(-0.006f, 0.006f));
        vec3 e = bC + d * r.r(0.15f, 0.215f);
        m.cyl(a, e, 0.007f, 0.003f, 5, false);
        vec3 mid = lerp(a, e, r.r(0.35f, 0.75f));
        vec3 d2 = norm(V(r.r(-1.0f, 1.0f), r.r(0.1f, 1.0f), r.r(-1.0f, 1.0f)));
        m.cyl(mid, mid + d2 * r.r(0.05f, 0.09f), 0.003f, 0.0018f, 4, false);
    }
    const int NB = 560;
    for (int i = 0; i < NB; i++) {
        float t = (i + 0.5f) / (float)NB;
        float dy = 0.98f - 1.74f * t;
        float rad = sqrtf(1.0f - dy * dy);
        float phi = i * 2.39996f + r.r(-0.30f, 0.30f);
        vec3 d = V(rad * cosf(phi), dy, rad * sinf(phi));
        float rr = (i % 5 < 3) ? r.r(0.212f, 0.250f) : r.r(0.160f, 0.205f);
        vec3 p = bC + d * rr;
        vec3 pv = (fabsf(d.y) < 0.93f) ? V(0, 1, 0) : V(1, 0, 0);
        vec3 u = norm(cross(pv, d));
        vec3 wv = cross(d, u);
        float ang = r.r(0.0f, TAU);
        vec3 tg = u * cosf(ang) + wv * sinf(ang);
        vec3 f0 = tg + d * r.r(-0.15f, 0.40f);
        vec3 n0 = d + tg * r.r(-0.5f, 0.5f) + cross(d, tg) * r.r(-0.5f, 0.5f);
        leaf(p, f0, n0, r.r(0.028f, 0.040f), r.r(0.018f, 0.029f), r.r(-0.12f, 0.10f), G1[r.i(3)], r.r(0.60f, 0.76f));
    }

    // 2) Wooden slat box with geraniums
    m.X = X0;
    for (int sx = -1; sx <= 1; sx += 2) for (int sz = -1; sz <= 1; sz += 2) {
        m.st = S(0x6E4A2A, M_WOOD, 0.78f);
        m.X = X0 * mTrans(V(0.455f * sx, 0.26f, 0.252f * sz));
        m.box(V(0, 0, 0), V(0.025f, 0.26f, 0.025f));
    }
    for (int lvl = 0; lvl < 4; lvl++) {
        float y = 0.08f + 0.12f * lvl;
        for (int sz = -1; sz <= 1; sz += 2) {
            m.st = S(mixc(0x8A5A32, 0xA87345, r.r(0.0f, 1.0f)), M_WOOD, 0.72f);
            m.X = X0 * mTrans(V(r.r(-0.006f, 0.006f), y + r.r(-0.004f, 0.004f), 0.264f * sz)) * mQuat(qaxis(V(0, 1, 0), r.r(-0.012f, 0.012f)));
            m.box(V(0, 0, 0), V(0.43f, 0.05f, 0.012f));
        }
        for (int sx = -1; sx <= 1; sx += 2) {
            m.st = S(mixc(0x82532E, 0x9C6A3E, r.r(0.0f, 1.0f)), M_WOOD, 0.74f);
            m.X = X0 * mTrans(V(0.468f * sx, y + r.r(-0.004f, 0.004f), r.r(-0.006f, 0.006f))) * mQuat(qaxis(V(0, 1, 0), r.r(-0.012f, 0.012f)));
            m.box(V(0, 0, 0), V(0.012f, 0.05f, 0.252f));
        }
    }
    for (int sz = -1; sz <= 1; sz += 2) {
        m.X = X0;
        m.st = S(0x5E3F24, M_WOOD, 0.8f);
        m.box(V(0, 0.015f, 0.245f * sz), V(0.44f, 0.015f, 0.025f));
    }
    for (int sx = -1; sx <= 1; sx += 2) {
        m.X = X0 * mTrans(V(0.481f * sx, 0.26f, 0.0f)) * mQuat(qaxis(V(1, 0, 0), 0.58f * sx));
        m.st = S(0x7C522E, M_WOOD, 0.76f);
        m.box(V(0, 0, 0), V(0.008f, 0.21f, 0.022f));
    }
    m.X = X0;
    m.st = S(0x33241A, M_PLAIN, 0.95f);
    m.box(V(0, 0.225f, 0.0f), V(0.44f, 0.225f, 0.252f));
    m.st = S(0x3A281B, M_PLAIN, 0.95f);
    m.ball(V(0, 0.452f, 0.0f), V(0.39f, 0.032f, 0.222f), 14, 5);
    for (int sx = -1; sx <= 1; sx += 2) for (int sz = -1; sz <= 1; sz += 2) {
        m.st = S(0x55585C, M_METAL, 0.55f, 0.0f, 0.7f);
        m.ball(V(0.40f * sx, 0.44f, 0.274f * sz), V(0.008f, 0.008f, 0.005f), 4, 2);
        m.ball(V(0.40f * sx, 0.08f, 0.274f * sz), V(0.008f, 0.008f, 0.005f), 4, 2);
    }
    m.st = S(0x948A7C, M_STONE, 0.9f);
    m.ball(V(-0.03f, 0.483f, 0.15f), V(0.02f, 0.013f, 0.018f), 5, 3);
    m.st = S(0x7A7166, M_STONE, 0.9f);
    m.ball(V(0.30f, 0.462f, -0.12f), V(0.017f, 0.012f, 0.02f), 5, 3);

    // geraniums: leaf rosettes, stalks and single petals
    m.X = X0;
    const float gx[4] = { -0.27f, -0.09f, 0.09f, 0.27f };
    const float gz[4] = { 0.05f, -0.04f, 0.04f, -0.05f };
    for (int c = 0; c < 4; c++) {
        float baseY = (c == 1 || c == 2) ? 0.480f : 0.471f;
        for (int k = 0; k < 20; k++) {
            float a = r.r(0.0f, TAU);
            float el = r.r(0.10f, 0.72f);
            vec3 f0 = V(cosf(el) * cosf(a), sinf(el), cosf(el) * sinf(a));
            vec3 p = V(gx[c] + cosf(a) * r.r(0.0f, 0.028f), baseY + r.r(0.0f, 0.004f), gz[c] + sinf(a) * r.r(0.0f, 0.028f));
            leaf(p, f0, V(r.r(-0.30f, 0.30f), 1.0f, r.r(-0.30f, 0.30f)), r.r(0.030f, 0.042f), r.r(0.024f, 0.036f), r.r(-0.22f, 0.06f), G2[r.i(3)], r.r(0.60f, 0.76f));
        }
    }
    for (int i = 0; i < 8; i++) {
        int c = i % 4;
        float bx = gx[c] + r.r(-0.03f, 0.03f);
        float bz = gz[c] + r.r(-0.03f, 0.03f);
        vec3 hc = V(bx + r.r(-0.02f, 0.02f), r.r(0.585f, 0.665f), bz + r.r(-0.02f, 0.02f));
        vec3 base = V(gx[c] + (bx - gx[c]) * 0.4f, 0.462f, gz[c] + (bz - gz[c]) * 0.4f);
        m.st = S(0x4A5F2C, M_PLAIN, 0.82f);
        m.cyl(base, hc - V(0, 0.008f, 0), 0.0055f, 0.0032f, 5, false);
        float rot = r.r(0.0f, TAU);
        for (int k = 0; k < 7; k++) {
            float a = rot + k * TAU / 7.0f + r.r(-0.12f, 0.12f);
            float el = r.r(0.32f, 0.80f);
            vec3 f0 = V(cosf(el) * cosf(a), sinf(el), cosf(el) * sinf(a));
            vec3 n0 = V(cosf(a) * r.r(0.15f, 0.45f), 1.0f, sinf(a) * r.r(0.15f, 0.45f));
            vec3 pb = hc + V(cosf(a) * 0.0025f, r.r(-0.008f, -0.001f), sinf(a) * 0.0025f);
            leaf(pb, f0, n0, r.r(0.019f, 0.026f), r.r(0.012f, 0.017f), r.r(0.10f, 0.28f), RD[r.i(3)], r.r(0.52f, 0.66f));
        }
    }

    // 3) Zinc bucket with ivy (no bail handle)
    const float bcx = 0.905f, bcz = 0.0f;
    m.X = X0;
    m.st = S(0x8A9396, M_METAL, 0.58f, 0.0f, 0.65f);
    m.cyl(V(bcx, 0.0f, bcz), V(bcx, 0.42f, bcz), 0.195f, 0.250f, 24, true);
    m.st = S(0x9BA4A6, M_METAL, 0.55f, 0.0f, 0.68f);
    m.cyl(V(bcx, 0.0f, bcz), V(bcx, 0.03f, bcz), 0.204f, 0.204f, 24, false);
    m.cyl(V(bcx, 0.42f, bcz), V(bcx, 0.45f, bcz), 0.252f, 0.268f, 24, false);
    m.st = S(0x939C9E, M_METAL, 0.57f, 0.0f, 0.66f);
    m.cyl(V(bcx, 0.45f, bcz), V(bcx, 0.472f, bcz), 0.268f, 0.262f, 24, false);
    m.st = S(0x7E888B, M_METAL, 0.6f, 0.0f, 0.62f);
    m.cyl(V(bcx, 0.12f, bcz), V(bcx, 0.15f, bcz), 0.213f, 0.217f, 24, false);
    m.cyl(V(bcx, 0.27f, bcz), V(bcx, 0.30f, bcz), 0.231f, 0.235f, 24, false);
    m.st = S(0x3A281B, M_PLAIN, 0.95f);
    m.ball(V(bcx, 0.466f, bcz), V(0.268f, 0.030f, 0.268f), 14, 5);
    for (int i = 0; i < 6; i++) {
        float a = (-75.0f + 30.0f * i) * PI / 180.0f;
        m.st = S(0x6F797C, M_METAL, 0.58f, 0.0f, 0.7f);
        m.ball(V(bcx + 0.262f * cosf(a), 0.447f, 0.262f * sinf(a)), V(0.008f, 0.008f, 0.008f), 4, 2);
    }
    m.st = S(0x8E8578, M_STONE, 0.9f);
    m.ball(V(bcx - 0.14f, 0.494f, 0.11f), V(0.018f, 0.012f, 0.02f), 5, 3);
    m.st = S(0x776F64, M_STONE, 0.9f);
    m.ball(V(bcx + 0.12f, 0.492f, -0.13f), V(0.016f, 0.011f, 0.015f), 5, 3);

    // ivy: leafy shoots, hanging vines and small leaves
    m.X = X0;
    const vec3 cr1 = V(bcx - 0.07f, 0.488f, 0.05f);
    const vec3 cr2 = V(bcx + 0.03f, 0.488f, -0.07f);
    for (int i = 0; i < 12; i++) {
        vec3 c0 = (i < 6) ? cr1 : cr2;
        float a = r.r(0.0f, TAU);
        float el = r.r(0.35f, 0.95f);
        vec3 f0 = V(cosf(el) * cosf(a), sinf(el), cosf(el) * sinf(a));
        vec3 p = c0 + V(r.r(-0.02f, 0.02f), r.r(0.0f, 0.005f), r.r(-0.02f, 0.02f));
        leaf(p, f0, V(r.r(-0.3f, 0.3f), 1.0f, r.r(-0.3f, 0.3f)), r.r(0.026f, 0.036f), r.r(0.017f, 0.026f), r.r(-0.05f, 0.15f), G3[r.i(3)], r.r(0.60f, 0.74f));
    }
    std::vector<vec3> vA;
    vA.push_back(V(bcx + 0.05f, 0.478f, 0.04f));
    vA.push_back(V(bcx + 0.14f, 0.482f, 0.04f));
    vA.push_back(V(bcx + 0.21f, 0.478f, 0.038f));
    vA.push_back(V(bcx + 0.256f, 0.476f, 0.035f));
    vA.push_back(V(bcx + 0.268f, 0.462f, 0.032f));
    vA.push_back(V(bcx + 0.270f, 0.38f, 0.026f));
    vA.push_back(V(bcx + 0.263f, 0.22f, 0.014f));
    vA.push_back(V(bcx + 0.266f, 0.075f, 0.028f));
    m.st = S(0x465428, M_PLAIN, 0.8f);
    m.tube(vA, 0.005f, 4);
    ivyOn(vA, V(1, 0, 0), 10);

    std::vector<vec3> vB;
    vB.push_back(V(bcx - 0.04f, 0.480f, 0.10f));
    vB.push_back(V(bcx - 0.045f, 0.482f, 0.19f));
    vB.push_back(V(bcx - 0.045f, 0.470f, 0.245f));
    vB.push_back(V(bcx - 0.045f, 0.474f, 0.258f));
    vB.push_back(V(bcx - 0.045f, 0.462f, 0.268f));
    vB.push_back(V(bcx - 0.045f, 0.38f, 0.266f));
    vB.push_back(V(bcx - 0.040f, 0.22f, 0.262f));
    vB.push_back(V(bcx - 0.045f, 0.075f, 0.259f));
    m.st = S(0x465428, M_PLAIN, 0.8f);
    m.tube(vB, 0.005f, 4);
    ivyOn(vB, V(0, 0, 1), 10);

    std::vector<vec3> vC;
    vC.push_back(V(bcx - 0.02f, 0.480f, -0.10f));
    vC.push_back(V(bcx - 0.025f, 0.482f, -0.185f));
    vC.push_back(V(bcx - 0.025f, 0.470f, -0.245f));
    vC.push_back(V(bcx - 0.025f, 0.474f, -0.258f));
    vC.push_back(V(bcx - 0.025f, 0.462f, -0.268f));
    vC.push_back(V(bcx - 0.025f, 0.38f, -0.266f));
    vC.push_back(V(bcx - 0.020f, 0.22f, -0.262f));
    vC.push_back(V(bcx - 0.025f, 0.075f, -0.259f));
    m.st = S(0x465428, M_PLAIN, 0.8f);
    m.tube(vC, 0.005f, 4);
    ivyOn(vC, V(0, 0, -1), 10);

    std::vector<vec3> vD;
    vD.push_back(V(0.36f, 0.464f, -0.05f));
    vD.push_back(V(0.425f, 0.453f, -0.035f));
    vD.push_back(V(0.462f, 0.490f, -0.015f));
    vD.push_back(V(0.487f, 0.478f, 0.002f));
    vD.push_back(V(0.489f, 0.38f, 0.010f));
    vD.push_back(V(0.486f, 0.22f, 0.008f));
    vD.push_back(V(0.489f, 0.075f, 0.012f));
    m.st = S(0x465428, M_PLAIN, 0.8f);
    m.tube(vD, 0.005f, 4);
    ivyOn(vD, V(1, 0, 0), 8);

    std::vector<vec3> vE;
    vE.push_back(V(-0.20f, 0.462f, -0.12f));
    vE.push_back(V(-0.21f, 0.456f, -0.21f));
    vE.push_back(V(-0.205f, 0.482f, -0.253f));
    vE.push_back(V(-0.20f, 0.492f, -0.268f));
    vE.push_back(V(-0.195f, 0.480f, -0.281f));
    vE.push_back(V(-0.175f, 0.38f, -0.281f));
    vE.push_back(V(-0.18f, 0.22f, -0.281f));
    vE.push_back(V(-0.17f, 0.075f, -0.281f));
    m.st = S(0x465428, M_PLAIN, 0.8f);
    m.tube(vE, 0.005f, 4);
    ivyOn(vE, V(0, 0, -1), 10);

    // ivy leaves lying on visible soil
    const float sX[6] = { 0.06f, -0.11f, 0.04f, -0.03f, 0.12f, -0.12f };
    const float sZ[6] = { 0.06f, 0.03f, -0.12f, -0.07f, 0.07f, -0.10f };
    const float sY[6] = { 0.492f, 0.491f, 0.490f, 0.492f, 0.489f, 0.488f };
    for (int i = 0; i < 6; i++) {
        float a = r.r(0.0f, TAU);
        leaf(V(bcx + sX[i], sY[i], sZ[i]), V(cosf(a), r.r(0.0f, 0.16f), sinf(a)), V(r.r(-0.25f, 0.25f), 1.0f, r.r(-0.25f, 0.25f)),
             r.r(0.026f, 0.036f), r.r(0.017f, 0.025f), r.r(0.02f, 0.13f), G3[r.i(3)], r.r(0.60f, 0.74f));
    }
    const float bX[4] = { -0.10f, 0.06f, 0.18f, -0.22f };
    const float bZ[4] = { 0.10f, -0.12f, 0.08f, -0.09f };
    const float bY[4] = { 0.478f, 0.477f, 0.476f, 0.474f };
    for (int i = 0; i < 4; i++) {
        float a = r.r(0.0f, TAU);
        leaf(V(bX[i], bY[i], bZ[i]), V(cosf(a), r.r(0.0f, 0.16f), sinf(a)), V(r.r(-0.25f, 0.25f), 1.0f, r.r(-0.25f, 0.25f)),
             r.r(0.026f, 0.036f), r.r(0.017f, 0.025f), r.r(0.02f, 0.13f), G3[r.i(3)], r.r(0.60f, 0.74f));
    }

    m.X = X0;
}

static void dsHotdogCart(MB &m) {
  if (NightMesh::append<grid_placed_dsHotdogCart>(m, 123u)) return;
    Rng rng(4711);
    const mat4 X0 = m.X;
    const float R = 0.15f, WZ = 0.40f, WX = -0.28f;

    // Edelstahlgehaeuse mit abgerundeten Kanten, Arbeitsplatte, Eckpfosten
    m.st = S(0xC6CBD0, M_METAL, 0.45f, 0.0f, 0.85f);
    m.roundBox(vec3{0.0f, 0.86f, 0.0f}, vec3{0.62f, 0.24f, 0.36f}, 0.035f);
    m.roundBox(vec3{0.0f, 1.12f, 0.0f}, vec3{0.66f, 0.02f, 0.40f}, 0.012f);
    for (int sx = -1; sx <= 1; sx += 2)
        for (int sz = -1; sz <= 1; sz += 2)
            m.cyl(vec3{sx*0.605f, 0.62f, sz*0.345f}, vec3{sx*0.605f, 1.11f, sz*0.345f},
                  0.022f, 0.022f, 8, true);

    // Fahrgestell und Radaufhaengung
    m.st = S(0x5D646C, M_METAL, 0.58f, 0.0f, 0.65f);
    for (int sz = -1; sz <= 1; sz += 2)
        m.box(vec3{0.0f, 0.60f, sz*0.33f}, vec3{0.58f, 0.025f, 0.025f});
    for (int sx = -1; sx <= 1; sx += 2)
        m.box(vec3{sx*0.55f, 0.60f, 0.0f}, vec3{0.025f, 0.025f, 0.33f});
    for (int sz = -1; sz <= 1; sz += 2)
        m.box(vec3{WX, 0.375f, sz*0.33f}, vec3{0.032f, 0.225f, 0.02f});

    // Kleine Luftreifen mit Kotfluegeln
    for (int sz = -1; sz <= 1; sz += 2) {
        m.st = S(0x18181A, M_RUBBER, 0.86f);
        std::vector<vec3> tp;
        for (int k = 0; k <= 16; ++k) {
            float a = k * TAU / 16.f;
            tp.push_back(vec3{WX + 0.105f*cosf(a), R + 0.105f*sinf(a), sz*WZ});
        }
        m.tube(tp, 0.045f, 8);
        m.st = S(0x9EA5AC, M_METAL, 0.47f, 0.0f, 0.82f);
        m.cyl(vec3{WX, R, sz*0.382f}, vec3{WX, R, sz*0.414f}, 0.095f, 0.095f, 14, true);
        m.st = S(0x70777F, M_METAL, 0.50f, 0.0f, 0.75f);
        m.cyl(vec3{WX, R, sz*0.410f}, vec3{WX, R, sz*0.444f}, 0.030f, 0.030f, 8, true);
        m.st = S(0x5D646C, M_METAL, 0.55f, 0.0f, 0.7f);
        m.cyl(vec3{WX, R, sz*0.30f}, vec3{WX, R, sz*0.412f}, 0.016f, 0.016f, 6, true);
        m.st = S(0xC6CBD0, M_METAL, 0.45f, 0.0f, 0.85f);
        for (int k = 0; k < 6; ++k) {
            float a0 = 0.611f + k * 0.320f, a1 = a0 + 0.320f;
            float c0 = cosf(a0), s0 = sinf(a0), c1 = cosf(a1), s1 = sinf(a1);
            vec3 i0{WX + 0.162f*c0, R + 0.162f*s0, sz*0.345f};
            vec3 i1{WX + 0.162f*c1, R + 0.162f*s1, sz*0.345f};
            vec3 o0{WX + 0.162f*c0, R + 0.162f*s0, sz*0.448f};
            vec3 o1{WX + 0.162f*c1, R + 0.162f*s1, sz*0.448f};
            m.quad(i0, i1, o1, o0);
            m.quad(o0, o1, i1, i0);
        }
    }

    // Stuetzbein am Rahmen
    m.st = S(0x5D646C, M_METAL, 0.55f, 0.0f, 0.7f);
    m.cyl(vec3{0.55f, 0.04f, 0.0f}, vec3{0.55f, 0.60f, 0.0f}, 0.020f, 0.020f, 8, true);
    m.st = S(0x3F454C, M_METAL, 0.60f, 0.0f, 0.6f);
    m.cyl(vec3{0.55f, 0.0f, 0.0f}, vec3{0.55f, 0.05f, 0.0f}, 0.048f, 0.040f, 12, true);
    m.st = S(0xB9C0C6, M_METAL, 0.46f, 0.0f, 0.82f);
    m.cyl(vec3{0.55f, 0.56f, -0.04f}, vec3{0.55f, 0.56f, 0.04f}, 0.009f, 0.009f, 6, true);

    // Deichsel und Kupplung
    m.st = S(0x5D646C, M_METAL, 0.55f, 0.0f, 0.7f);
    m.cyl(vec3{0.60f, 0.78f, 0.26f}, vec3{0.915f, 0.78f, 0.030f}, 0.016f, 0.016f, 8, true);
    m.cyl(vec3{0.60f, 0.78f, -0.26f}, vec3{0.915f, 0.78f, -0.030f}, 0.016f, 0.016f, 8, true);
    m.st = S(0x9EA5AC, M_METAL, 0.46f, 0.0f, 0.85f);
    m.cyl(vec3{0.90f, 0.78f, 0.0f}, vec3{0.946f, 0.78f, 0.0f}, 0.034f, 0.030f, 10, true);
    m.box(vec3{0.925f, 0.814f, 0.0f}, vec3{0.018f, 0.012f, 0.028f});
    m.cyl(vec3{0.925f, 0.80f, 0.0f}, vec3{0.925f, 0.848f, 0.0f}, 0.008f, 0.008f, 6, true);

    // Schiebegriff
    m.st = S(0xB9C0C6, M_METAL, 0.46f, 0.0f, 0.82f);
    std::vector<vec3> ph;
    ph.push_back(vec3{-0.58f, 1.02f, 0.30f});
    ph.push_back(vec3{-0.88f, 1.02f, 0.30f});
    ph.push_back(vec3{-0.925f, 1.02f, 0.275f});
    ph.push_back(vec3{-0.925f, 1.02f, -0.275f});
    ph.push_back(vec3{-0.88f, 1.02f, -0.30f});
    ph.push_back(vec3{-0.58f, 1.02f, -0.30f});
    m.tube(ph, 0.016f, 8);
    m.st = S(0x1B1B1E, M_RUBBER, 0.88f);
    m.cyl(vec3{-0.925f, 1.02f, -0.24f}, vec3{-0.925f, 1.02f, 0.24f}, 0.021f, 0.021f, 8, true);
    m.st = S(0x8A9299, M_METAL, 0.50f, 0.0f, 0.75f);
    for (int sz = -1; sz <= 1; sz += 2)
        m.box(vec3{-0.638f, 1.02f, sz*0.30f}, vec3{0.022f, 0.035f, 0.035f});

    // Seitenklappe (-Z) mit Scharnieren und Griff
    m.st = S(0xCFD4D9, M_METAL, 0.45f, 0.0f, 0.85f);
    m.box(vec3{0.0f, 0.86f, -0.364f}, vec3{0.40f, 0.17f, 0.007f});
    for (int sx = -1; sx <= 1; sx += 2) {
        float hx = sx * 0.24f;
        m.st = S(0xB9C0C6, M_METAL, 0.46f, 0.0f, 0.82f);
        m.cyl(vec3{hx - 0.045f, 1.036f, -0.378f}, vec3{hx + 0.045f, 1.036f, -0.378f},
              0.014f, 0.014f, 8, true);
        m.st = S(0x9EA5AC, M_METAL, 0.48f, 0.0f, 0.8f);
        m.box(vec3{hx, 1.055f, -0.364f}, vec3{0.045f, 0.038f, 0.007f});
    }
    std::vector<vec3> hh;
    hh.push_back(vec3{-0.11f, 0.86f, -0.370f});
    hh.push_back(vec3{-0.11f, 0.86f, -0.405f});
    hh.push_back(vec3{0.11f, 0.86f, -0.405f});
    hh.push_back(vec3{0.11f, 0.86f, -0.370f});
    m.st = S(0xB9C0C6, M_METAL, 0.46f, 0.0f, 0.82f);
    m.tube(hh, 0.010f, 6);

    // Brennerfach (+X)
    m.st = S(0x2B2F34, M_METAL, 0.60f, 0.0f, 0.5f);
    m.box(vec3{0.6215f, 0.82f, 0.0f}, vec3{0.0055f, 0.072f, 0.20f});
    m.st = S(0xBFC5CB, M_METAL, 0.45f, 0.0f, 0.85f);
    m.box(vec3{0.627f, 0.900f, 0.0f}, vec3{0.009f, 0.008f, 0.215f});
    m.box(vec3{0.627f, 0.740f, 0.0f}, vec3{0.009f, 0.008f, 0.215f});
    for (int sz = -1; sz <= 1; sz += 2)
        m.box(vec3{0.627f, 0.82f, sz*0.208f}, vec3{0.009f, 0.080f, 0.008f});
    m.st = S(0x18181A, M_PLAIN, 0.60f, 0.0f, 0.0f);
    for (int sz = -1; sz <= 1; sz += 2)
        m.cyl(vec3{0.620f, 0.85f, sz*0.11f}, vec3{0.655f, 0.85f, sz*0.11f}, 0.021f, 0.019f, 10, true);
    m.st = S(0x141618, M_METAL, 0.65f, 0.0f, 0.2f);
    for (int i = 0; i < 3; ++i)
        m.box(vec3{0.628f, 0.775f + 0.014f * i, 0.0f}, vec3{0.003f, 0.005f, 0.10f});

    // Bunte Preistafel (+Z)
    m.st = S(0xF1E7CF, M_PLAIN, 0.62f);
    m.box(vec3{0.02f, 0.87f, 0.363f}, vec3{0.31f, 0.15f, 0.007f});
    m.st = S(0x1F4C9A, M_PLAIN, 0.50f);
    m.box(vec3{0.02f, 1.028f, 0.370f}, vec3{0.33f, 0.016f, 0.014f});
    m.box(vec3{0.02f, 0.712f, 0.370f}, vec3{0.33f, 0.016f, 0.014f});
    m.box(vec3{-0.298f, 0.87f, 0.370f}, vec3{0.015f, 0.158f, 0.014f});
    m.box(vec3{0.338f, 0.87f, 0.370f}, vec3{0.015f, 0.158f, 0.014f});
    m.st = S(0xC0392B, M_PLAIN, 0.55f);
    m.box(vec3{0.02f, 0.973f, 0.374f}, vec3{0.28f, 0.041f, 0.006f});
    m.st = S(0xE9B924, M_PLAIN, 0.50f);
    for (int i = 0; i < 3; ++i)
        m.box(vec3{-0.15f + 0.17f * i, 0.973f, 0.381f}, vec3{0.045f, 0.012f, 0.003f});
    const int pc[4] = {0xC8352A, 0xE9B924, 0x2B5EA8, 0x2C7A4B};
    for (int i = 0; i < 4; ++i) {
        float ry = 0.885f - 0.040f * i;
        m.st = S(0x3A2A1E, M_PLAIN, 0.60f);
        m.box(vec3{-0.07f, ry, 0.374f}, vec3{0.17f, 0.012f, 0.005f});
        m.st = S(pc[i], M_PLAIN, 0.50f);
        m.box(vec3{0.23f, ry, 0.374f}, vec3{0.055f, 0.016f, 0.006f});
    }

    // Eingelassene Deckel mit Griffen und Scharnieren
    for (int i = 0; i < 2; ++i) {
        float xc = -0.34f + 0.68f * i;
        m.st = S(0xD4D9DE, M_METAL, 0.45f, 0.0f, 0.88f);
        m.box(vec3{xc, 1.140f, -0.22f}, vec3{0.21f, 0.004f, 0.11f});
        m.st = S(0xB4BBC2, M_METAL, 0.47f, 0.0f, 0.82f);
        m.box(vec3{xc, 1.143f, -0.11f}, vec3{0.224f, 0.005f, 0.014f});
        m.box(vec3{xc, 1.143f, -0.33f}, vec3{0.224f, 0.005f, 0.014f});
        m.box(vec3{xc - 0.21f, 1.143f, -0.22f}, vec3{0.014f, 0.005f, 0.124f});
        m.box(vec3{xc + 0.21f, 1.143f, -0.22f}, vec3{0.014f, 0.005f, 0.124f});
        std::vector<vec3> lh;
        lh.push_back(vec3{xc - 0.09f, 1.142f, -0.22f});
        lh.push_back(vec3{xc - 0.09f, 1.188f, -0.22f});
        lh.push_back(vec3{xc + 0.09f, 1.188f, -0.22f});
        lh.push_back(vec3{xc + 0.09f, 1.142f, -0.22f});
        m.st = S(0xB9C0C6, M_METAL, 0.46f, 0.0f, 0.82f);
        m.tube(lh, 0.008f, 6);
        for (int sx = -1; sx <= 1; sx += 2)
            m.cyl(vec3{xc + sx*0.12f - 0.035f, 1.145f, -0.345f},
                  vec3{xc + sx*0.12f + 0.035f, 1.145f, -0.345f},
                  0.009f, 0.009f, 6, true);
    }

    // Serviettenspender
    m.st = S(0xC9CED3, M_METAL, 0.45f, 0.0f, 0.88f);
    m.box(vec3{-0.10f, 1.223f, 0.24f}, vec3{0.06f, 0.085f, 0.065f});
    m.st = S(0x24272B, M_METAL, 0.60f, 0.0f, 0.3f);
    m.box(vec3{-0.10f, 1.275f, 0.302f}, vec3{0.045f, 0.020f, 0.006f});
    m.st = S(0xF2EFE6, M_CLOTH, 0.85f);
    m.box(vec3{-0.10f, 1.300f, 0.235f}, vec3{0.040f, 0.020f, 0.034f});

    // Broetchen in Folie auf Ablage
    m.st = S(0xA7ADB3, M_METAL, 0.50f, 0.0f, 0.85f);
    m.box(vec3{-0.42f, 1.146f, 0.24f}, vec3{0.18f, 0.008f, 0.11f});
    const float bx[4] = {-0.555f, -0.465f, -0.375f, -0.285f};
    for (int i = 0; i < 4; ++i) {
        float bz = 0.24f + rng.r(-0.004f, 0.004f);
        m.st = S(0xD9DCE0, M_METAL, 0.45f, 0.0f, 0.90f);
        m.cyl(vec3{bx[i] - 0.0425f, 1.188f, bz}, vec3{bx[i] + 0.0425f, 1.188f, bz},
              0.036f, 0.036f, 10, true);
        m.cyl(vec3{bx[i] - 0.058f, 1.188f, bz}, vec3{bx[i] - 0.035f, 1.188f, bz},
              0.010f, 0.020f, 8, true);
        m.cyl(vec3{bx[i] + 0.035f, 1.188f, bz}, vec3{bx[i] + 0.058f, 1.188f, bz},
              0.020f, 0.010f, 8, true);
    }

    // Ketchup- und Senfflaschen
    for (int i = 0; i < 3; ++i) {
        float bx = 0.06f + 0.09f * i;
        bool mustard = (i == 1);
        m.st = mustard ? S(0xE0B320, M_PLAIN, 0.50f) : S(0xB5211A, M_PLAIN, 0.50f);
        m.cyl(vec3{bx, 1.138f, 0.22f}, vec3{bx, 1.280f, 0.22f}, 0.032f, 0.032f, 12, true);
        m.cyl(vec3{bx, 1.278f, 0.22f}, vec3{bx, 1.315f, 0.22f}, 0.032f, 0.013f, 12, true);
        m.st = S(0xEDE6D5, M_PLAIN, 0.50f);
        m.cyl(vec3{bx, 1.310f, 0.22f}, vec3{bx, 1.330f, 0.22f}, 0.016f, 0.014f, 10, true);
        m.st = mustard ? S(0xE0B320, M_PLAIN, 0.50f) : S(0xB5211A, M_PLAIN, 0.50f);
        m.cyl(vec3{bx, 1.315f, 0.22f}, vec3{bx, 1.355f, 0.22f}, 0.009f, 0.007f, 8, true);
    }

    // Getraenkedosen in einer Reihe
    const int canCol[5] = {0xC8352A, 0x2C7A4B, 0xDE8A1F, 0x2B5EA8, 0x9AA0A6};
    for (int i = 0; i < 5; ++i) {
        float cx = 0.13f + 0.078f * i;
        m.st = S(canCol[i], M_METAL, 0.45f, 0.0f, 0.75f);
        m.cyl(vec3{cx, 1.138f, 0.345f}, vec3{cx, 1.258f, 0.345f}, 0.033f, 0.033f, 12, true);
        m.st = S(0xC8CCD0, M_METAL, 0.45f, 0.0f, 0.9f);
        m.cyl(vec3{cx, 1.256f, 0.345f}, vec3{cx, 1.266f, 0.345f}, 0.031f, 0.030f, 12, true);
        m.box(vec3{cx + 0.004f + rng.r(-0.002f, 0.002f), 1.2685f, 0.345f},
              vec3{0.012f, 0.0025f, 0.006f});
    }

    // Gasflasche in Halterung hinten
    m.st = S(0x5D646C, M_METAL, 0.55f, 0.0f, 0.7f);
    m.box(vec3{-0.78f, 0.244f, 0.0f}, vec3{0.13f, 0.012f, 0.13f});
    for (int sz = -1; sz <= 1; sz += 2)
        m.box(vec3{-0.64f, 0.244f, sz*0.09f}, vec3{0.03f, 0.012f, 0.022f});
    for (int r = 0; r < 2; ++r) {
        float ry = r ? 0.56f : 0.36f;
        m.st = S(0x5D646C, M_METAL, 0.55f, 0.0f, 0.7f);
        m.box(vec3{-0.695f, ry, 0.0f}, vec3{0.09f, 0.014f, 0.022f});
        std::vector<vec3> ring;
        for (int k = 0; k <= 10; ++k) {
            float a = k * TAU / 10.f;
            ring.push_back(vec3{-0.78f + 0.120f*cosf(a), ry, 0.120f*sinf(a)});
        }
        m.st = S(0x868D95, M_METAL, 0.50f, 0.0f, 0.78f);
        m.tube(ring, 0.008f, 6);
    }
    m.st = S(0x9C2F26, M_CARPAINT, 0.55f, 0.0f, 0.35f);
    m.cyl(vec3{-0.78f, 0.252f, 0.0f}, vec3{-0.78f, 0.286f, 0.0f}, 0.126f, 0.126f, 16, true);
    m.st = S(0xB23A2C, M_CARPAINT, 0.50f, 0.0f, 0.3f);
    m.cyl(vec3{-0.78f, 0.274f, 0.0f}, vec3{-0.78f, 0.672f, 0.0f}, 0.115f, 0.115f, 16, true);
    m.cyl(vec3{-0.78f, 0.670f, 0.0f}, vec3{-0.78f, 0.750f, 0.0f}, 0.115f, 0.052f, 16, true);
    m.st = S(0xA88A45, M_METAL, 0.50f, 0.0f, 0.8f);
    m.cyl(vec3{-0.78f, 0.740f, 0.0f}, vec3{-0.78f, 0.800f, 0.0f}, 0.027f, 0.027f, 10, true);
    m.box(vec3{-0.758f, 0.808f, 0.0f}, vec3{0.042f, 0.022f, 0.028f});
    m.st = S(0x3A4047, M_METAL, 0.55f, 0.0f, 0.6f);
    m.cyl(vec3{-0.745f, 0.827f, 0.0f}, vec3{-0.745f, 0.854f, 0.0f}, 0.036f, 0.036f, 12, true);
    m.st = S(0x1B1B1E, M_RUBBER, 0.85f);
    std::vector<vec3> hose;
    hose.push_back(vec3{-0.735f, 0.808f, 0.0f});
    hose.push_back(vec3{-0.70f, 0.86f, 0.02f});
    hose.push_back(vec3{-0.66f, 0.94f, 0.02f});
    hose.push_back(vec3{-0.62f, 0.95f, 0.02f});
    m.tube(hose, 0.012f, 6);

    // Sonnenschirm: 8 flach gewoelbte Bahnen, 3 cm Randhaenge, kurzer Volant
    m.st = S(0x9EA5AC, M_METAL, 0.46f, 0.0f, 0.85f);
    m.cyl(vec3{0.0f, 1.138f, 0.0f}, vec3{0.0f, 1.32f, 0.0f}, 0.052f, 0.032f, 12, true);
    m.cyl(vec3{0.0f, 1.138f, 0.0f}, vec3{0.0f, 2.30f, 0.0f}, 0.018f, 0.018f, 8, true);
    m.cyl(vec3{0.0f, 1.80f, 0.0f}, vec3{0.0f, 1.88f, 0.0f}, 0.040f, 0.040f, 10, true);
    m.cyl(vec3{0.0f, 2.20f, 0.0f}, vec3{0.0f, 2.27f, 0.0f}, 0.055f, 0.055f, 12, true);
    const float RX = 0.95f, RZ = 0.44f;
    const float fs[8] = {0.02f, 0.14f, 0.27f, 0.41f, 0.56f, 0.72f, 0.87f, 1.0f};
    for (int sec = 0; sec < 8; ++sec) {
        float a0 = sec * TAU / 8.f, a1 = a0 + TAU / 8.f;
        m.st = (sec % 2 == 0) ? S(0xE9B924, M_CLOTH, 0.72f) : S(0x1F4C9A, M_CLOTH, 0.72f);
        vec3 g[8][5];
        for (int j = 0; j < 8; ++j)
            for (int k = 0; k < 5; ++k) {
                float f = fs[j], u = k * 0.25f;
                float ang = a0 + (a1 - a0) * u;
                float y = 2.30f - 0.20f * powf(f, 1.35f) - 0.03f * powf(f, 1.6f) * sinf(PI * u);
                g[j][k] = vec3{RX * f * cosf(ang), y, RZ * f * sinf(ang)};
            }
        for (int j = 0; j < 7; ++j)
            for (int k = 0; k < 4; ++k) {
                m.quad(g[j][k], g[j + 1][k], g[j + 1][k + 1], g[j][k + 1]);
                m.quad(g[j][k + 1], g[j + 1][k + 1], g[j + 1][k], g[j][k]);
            }
        for (int k = 0; k < 4; ++k) {
            vec3 t0 = g[7][k], t1 = g[7][k + 1];
            vec3 b0{t0.x, t0.y - 0.065f, t0.z}, b1{t1.x, t1.y - 0.065f, t1.z};
            m.quad(t0, t1, b1, b0);
            m.quad(b0, b1, t1, t0);
        }
    }
    for (int sec = 0; sec < 8; ++sec) {
        float a = sec * TAU / 8.f;
        m.st = S(0xBFC4C9, M_METAL, 0.45f, 0.0f, 0.8f);
        std::vector<vec3> rb;
        rb.push_back(vec3{0.0f, 2.298f, 0.0f});
        for (int j = 0; j < 8; ++j) {
            float f = fs[j];
            rb.push_back(vec3{RX * f * cosf(a), 2.30f - 0.20f * powf(f, 1.35f) - 0.0015f, RZ * f * sinf(a)});
        }
        m.tube(rb, 0.006f, 4);
        std::vector<vec3> sp;
        sp.push_back(vec3{0.034f * cosf(a), 1.84f, 0.034f * sinf(a)});
        sp.push_back(vec3{RX * 0.56f * cosf(a), 2.207f, RZ * 0.56f * sinf(a)});
        m.st = S(0x8A9299, M_METAL, 0.50f, 0.0f, 0.75f);
        m.tube(sp, 0.0055f, 4);
    }
    m.st = S(0x9EA5AC, M_METAL, 0.46f, 0.0f, 0.85f);
    m.cyl(vec3{0.0f, 2.26f, 0.0f}, vec3{0.0f, 2.342f, 0.0f}, 0.030f, 0.008f, 10, true);
    m.ball(vec3{0.0f, 2.340f, 0.0f}, vec3{0.009f, 0.009f, 0.009f}, 8, 6);

    m.X = X0;
}
static void dsHouseDoor(MB &m) {
  if (NightMesh::append<grid_placed_dsHouseDoor>(m, 123u)) return;
  const mat4 X0 = m.X;
  Rng rng(4242);

  const float W = 0.92f, H = 2.05f, HT = 0.0225f;
  const auto stDoor = S(0x2f4a3c, M_WOOD, 0.48f, 0.0f, 0.0f);
  const auto stRecess = S(0x203429, M_WOOD, 0.58f, 0.0f, 0.0f);
  const auto stPanel = S(0x2b4537, M_WOOD, 0.50f, 0.0f, 0.0f);
  const auto stDrip = S(0x2d473a, M_WOOD, 0.52f, 0.0f, 0.0f);
  const auto stWearFade = S(0x3b5345, M_WOOD, 0.70f, 0.0f, 0.0f);
  const auto stWearPrim = S(0x696559, M_WOOD, 0.80f, 0.0f, 0.0f);
  const auto stWearWood = S(0x785f45, M_WOOD, 0.84f, 0.0f, 0.0f);
  const auto stScuff = S(0x242925, M_WOOD, 0.76f, 0.0f, 0.0f);
  const auto stRubber = S(0x1f2220, M_RUBBER, 0.84f, 0.0f, 0.0f);
  const auto stBrush = S(0x181a19, M_RUBBER, 0.90f, 0.0f, 0.0f);
  const auto stBrass = S(0xb6954c, M_METAL, 0.46f, 0.0f, 0.92f);
  const auto stBrassDk = S(0x8c7036, M_METAL, 0.52f, 0.0f, 0.88f);
  const auto stSteel = S(0x9ea3a6, M_METAL, 0.46f, 0.0f, 0.90f);
  const auto stDark = S(0x1d1f20, M_METAL, 0.72f, 0.0f, 0.35f);
  const auto stChrome = S(0xd2d6d8, M_METAL, 0.22f, 0.0f, 0.98f);
  const auto stGlass = S(0x12232b, M_PLAIN, 0.06f, 0.0f, 0.05f);

  auto qS = [&](vec3 a, vec3 b, vec3 c, vec3 d, bool flip) {
    if (flip) m.quad(d, c, b, a);
    else m.quad(a, b, c, d);
  };

  auto addCapZ = [&](const std::vector<vec2> &pts, vec2 ctr, float z, bool flip) {
    const int n = (int)pts.size();
    for (int i = 0; i < n; i += 2) {
      const vec2 &p0 = pts[i];
      const vec2 &p1 = pts[(i + 1) % n];
      const vec2 &p2 = pts[(i + 2) % n];
      qS({ctr.x, ctr.y, z}, {p0.x, p0.y, z}, {p1.x, p1.y, z}, {p2.x, p2.y, z}, flip);
    }
  };

  auto addPrismZ = [&](const std::vector<vec2> &pts, float z0, float z1, bool cap0, bool cap1) {
    const int n = (int)pts.size();
    vec2 ctr{0.0f, 0.0f};
    for (const auto &p : pts) { ctr.x += p.x; ctr.y += p.y; }
    ctr.x /= (float)n;
    ctr.y /= (float)n;
    for (int i = 0; i < n; ++i) {
      const vec2 &a = pts[i], &b = pts[(i + 1) % n];
      m.quad({a.x, a.y, z0}, {b.x, b.y, z0}, {b.x, b.y, z1}, {a.x, a.y, z1});
    }
    if (cap0) addCapZ(pts, ctr, z0, true);
    if (cap1) addCapZ(pts, ctr, z1, false);
  };

  auto addFrameStep = [&](float x0, float y0, float x1, float y1, float s, vec2 a, vec2 b) {
    const float z0 = s * a.y, z1 = s * b.y;
    const bool f = (s < 0.0f);
    vec3 o0{x0 + a.x, y0 + a.x, z0}, o1{x1 - a.x, y0 + a.x, z0};
    vec3 o2{x1 - a.x, y1 - a.x, z0}, o3{x0 + a.x, y1 - a.x, z0};
    vec3 i0{x0 + b.x, y0 + b.x, z1}, i1{x1 - b.x, y0 + b.x, z1};
    vec3 i2{x1 - b.x, y1 - b.x, z1}, i3{x0 + b.x, y1 - b.x, z1};
    qS(o0, o1, i1, i0, f);
    qS(o1, o2, i2, i1, f);
    qS(o2, o3, i3, i2, f);
    qS(o3, o0, i0, i3, f);
  };

  auto addLatheZ = [&](float cx, float cy, float z0, float s, const std::vector<vec2> &prof, int seg) {
    const bool f = (s < 0.0f);
    std::vector<vec2> ring(seg);
    for (int k = 0; k + 1 < (int)prof.size(); ++k) {
      const float r0 = prof[k].x, r1 = prof[k + 1].x;
      const float za = z0 + s * prof[k].y, zb = z0 + s * prof[k + 1].y;
      for (int i = 0; i < seg; ++i) {
        const float a0 = TAU * (float)i / (float)seg;
        const float a1 = TAU * (float)((i + 1) % seg) / (float)seg;
        const float c0 = std::cos(a0), s0 = std::sin(a0);
        const float c1 = std::cos(a1), s1 = std::sin(a1);
        qS({cx + c0 * r0, cy + s0 * r0, za}, {cx + c1 * r0, cy + s1 * r0, za},
           {cx + c1 * r1, cy + s1 * r1, zb}, {cx + c0 * r1, cy + s0 * r1, zb}, f);
      }
    }
    const float re = prof.back().x, ze = z0 + s * prof.back().y;
    if (re > 0.0005f) {
      for (int i = 0; i < seg; ++i) {
        const float a = TAU * (float)i / (float)seg;
        ring[i] = {cx + std::cos(a) * re, cy + std::sin(a) * re};
      }
      addCapZ(ring, {cx, cy}, ze, f);
    }
  };

  auto stadium = [&](float cx, float cy, float hw, float hh, int halfSeg) {
    std::vector<vec2> pts;
    const float sh = std::max(0.0f, hh - hw);
    for (int i = 0; i < halfSeg; ++i) {
      const float a = PI * (float)i / (float)(halfSeg - 1);
      pts.push_back({cx + std::cos(a) * hw, cy + sh + std::sin(a) * hw});
    }
    for (int i = 0; i < halfSeg; ++i) {
      const float a = PI + PI * (float)i / (float)(halfSeg - 1);
      pts.push_back({cx + std::cos(a) * hw, cy - sh + std::sin(a) * hw});
    }
    return pts;
  };

  auto addEuroLoop = [&](float cx, float cy, float sc) {
    std::vector<vec2> pts;
    const float rT = 0.0086f * sc, rB = 0.0050f * sc, dyB = -0.0195f * sc;
    const float a0 = -0.951f, a1 = 3.763f;
    for (int i = 0; i < 12; ++i) {
      const float a = lerp(a0, a1, (float)i / 11.0f);
      pts.push_back({cx + std::cos(a) * rT, cy + std::sin(a) * rT});
    }
    for (int i = 0; i < 6; ++i) {
      const float a = PI + PI * (float)i / 5.0f;
      pts.push_back({cx + std::cos(a) * rB, cy + dyB + std::sin(a) * rB});
    }
    return pts;
  };

  auto addScrew = [&](vec3 p, vec3 nrm, float r, float h, bool slot) {
    m.st = stBrassDk;
    m.cyl(p, p + nrm * h, r, r * 0.76f, 6, true);
    if (slot) {
      m.st = stDark;
      vec3 t = std::abs(nrm.y) < 0.8f ? norm(cross(nrm, {0, 1, 0})) : norm(cross(nrm, {1, 0, 0}));
      vec3 b = norm(cross(nrm, t));
      vec3 c = p + nrm * (h + 0.00025f);
      const float sl = r * 0.72f, sw = r * 0.14f;
      m.quad(c - t * sl - b * sw, c + t * sl - b * sw, c + t * sl + b * sw, c - t * sl + b * sw);
    }
  };

  // Bottom weatherstrip seal (y = 0..0.011)
  m.st = stRubber;
  m.bbox({0.003f, 0.0f, -0.0175f}, {W - 0.003f, 0.011f, 0.0175f});

  // Main timber door frame (stiles, rails, mullions; exact joinery around mail opening)
  m.st = stRecess;
  m.bbox({0.120f, 0.011f, -0.019f}, {0.130f, H - 0.004f, 0.019f});
  m.bbox({0.790f, 0.011f, -0.019f}, {0.800f, H - 0.004f, 0.019f});

  m.st = stDoor;
  const float bevel = 0.0020f;
  m.roundBox({0.0625f, 1.0295f, 0.0f}, {0.0625f, 1.0205f, HT}, bevel);
  m.roundBox({0.8575f, 1.0295f, 0.0f}, {0.0625f, 1.0205f, HT}, bevel);
  m.roundBox({0.460f, 0.102f, 0.0f}, {0.335f, 0.093f, HT}, bevel);
  m.roundBox({0.460f, 1.620f, 0.0f}, {0.335f, 0.055f, HT}, bevel);
  m.roundBox({0.460f, 1.9875f, 0.0f}, {0.335f, 0.0625f, HT}, bevel);
  // Lock rail split cleanly around mail slot through-hole x[0.338..0.582], y[0.836..0.884]
  m.bbox({0.125f, 0.755f, -HT}, {0.338f, 0.965f, HT});
  m.bbox({0.582f, 0.755f, -HT}, {0.795f, 0.965f, HT});
  m.bbox({0.338f, 0.755f, -HT}, {0.582f, 0.836f, HT});
  m.bbox({0.338f, 0.884f, -HT}, {0.582f, 0.965f, HT});
  // Center mullions
  m.roundBox({0.460f, 0.475f, 0.0f}, {0.055f, 0.280f, HT}, bevel);
  m.roundBox({0.460f, 1.265f, 0.0f}, {0.055f, 0.300f, HT}, bevel);
  m.roundBox({0.460f, 1.800f, 0.0f}, {0.055f, 0.125f, HT}, bevel);

  // Six recessed cassettes on both faces (mitered ogee moulding + shadow channel + raised field)
  const float px[2][2] = {{0.125f, 0.405f}, {0.515f, 0.795f}};
  const float py[3][2] = {{0.195f, 0.755f}, {0.965f, 1.565f}, {1.675f, 1.925f}};
  const vec2 pProf[7] = {
    {0.000f, HT}, {0.006f, HT}, {0.012f, 0.0252f},
    {0.019f, 0.0202f}, {0.026f, 0.0108f}, {0.036f, 0.0108f}, {0.061f, 0.0172f}
  };
  for (int row = 0; row < 3; ++row) {
    for (int col = 0; col < 2; ++col) {
      const float x0 = px[col][0], x1 = px[col][1];
      const float y0 = py[row][0], y1 = py[row][1];
      for (int side = -1; side <= 1; side += 2) {
        const float s = (float)side;
        const bool f = (s < 0.0f);
        m.st = stDoor;
        for (int k = 0; k < 4; ++k) addFrameStep(x0, y0, x1, y1, s, pProf[k], pProf[k + 1]);
        m.st = stRecess;
        addFrameStep(x0, y0, x1, y1, s, pProf[4], pProf[5]);
        m.st = stPanel;
        addFrameStep(x0, y0, x1, y1, s, pProf[5], pProf[6]);
        const float ins = pProf[6].x, zc = s * pProf[6].y;
        qS({x0 + ins, y0 + ins, zc}, {x1 - ins, y0 + ins, zc},
           {x1 - ins, y1 - ins, zc}, {x0 + ins, y1 - ins, zc}, f);
      }
    }
  }

  // Exterior bottom rain drip moulding (Wetterschenkel)
  m.st = stDrip;
  const float dx0 = 0.030f, dx1 = W - 0.030f;
  const vec2 dProf[6] = {
    {0.0220f, 0.074f}, {0.0445f, 0.056f}, {0.0445f, 0.043f},
    {0.0405f, 0.039f}, {0.0320f, 0.042f}, {0.0220f, 0.038f}
  };
  for (int k = 0; k < 5; ++k) {
    const float za = dProf[k].x, ya = dProf[k].y, zb = dProf[k + 1].x, yb = dProf[k + 1].y;
    m.quad({dx0, ya, za}, {dx0, yb, zb}, {dx1, yb, zb}, {dx1, ya, za});
  }
  const vec2 dripCap[6] = {
    {dProf[0].x, dProf[0].y}, {dProf[5].x, dProf[5].y}, {dProf[4].x, dProf[4].y},
    {dProf[3].x, dProf[3].y}, {dProf[2].x, dProf[2].y}, {dProf[1].x, dProf[1].y}
  };
  for (int i = 0; i < 6; i += 2) {
    const vec2 c{0.033f, 0.052f};
    const vec2 &a = dripCap[i], &b = dripCap[(i + 1) % 6], &d = dripCap[(i + 2) % 6];
    m.quad({dx0, c.y, c.x}, {dx0, a.y, a.x}, {dx0, b.y, b.x}, {dx0, d.y, d.x});
    m.quad({dx1, c.y, c.x}, {dx1, d.y, d.x}, {dx1, b.y, b.x}, {dx1, a.y, a.x});
  }
  m.st = stWearFade;
  m.quad({dx0 + 0.01f, 0.0566f, 0.0447f}, {dx1 - 0.01f, 0.0566f, 0.0447f},
         {dx1 - 0.02f, 0.0620f, 0.0382f}, {dx0 + 0.02f, 0.0620f, 0.0382f});

  // Subtle organic bottom wear patches (faded lacquer, primer slivers, bare wood edge, shoe scuffs)
  auto addWearBlob = [&](float cx, float cy, float rx, float ry, float s, float dz, const auto &st) {
    m.st = st;
    std::vector<vec2> pts(8);
    for (int i = 0; i < 8; ++i) {
      const float a = TAU * (float)i / 8.0f;
      const float k = rng.r(0.72f, 1.18f);
      pts[i] = {clampf(cx + std::cos(a) * rx * k, 0.003f, W - 0.003f),
                clampf(cy + std::sin(a) * ry * k, 0.0095f, 0.188f)};
    }
    addCapZ(pts, {cx, cy}, s * (HT + dz), s < 0.0f);
  };
  for (int i = 0; i < 6; ++i)
    addWearBlob(0.08f + i * 0.155f + rng.r(-0.02f, 0.02f), 0.021f, rng.r(0.055f, 0.085f), rng.r(0.009f, 0.014f), 1.0f, 0.00045f, stWearFade);
  for (int i = 0; i < 5; ++i)
    addWearBlob(0.11f + i * 0.175f + rng.r(-0.03f, 0.03f), 0.022f, rng.r(0.050f, 0.080f), rng.r(0.010f, 0.015f), -1.0f, 0.00045f, stWearFade);
  addWearBlob(0.84f, 0.072f, 0.052f, 0.038f, 1.0f, 0.00045f, stWearFade);
  addWearBlob(0.86f, 0.048f, 0.042f, 0.028f, -1.0f, 0.00045f, stWearFade);
  for (int i = 0; i < 4; ++i)
    addWearBlob(0.06f + i * 0.25f + rng.r(-0.02f, 0.02f), 0.015f, rng.r(0.024f, 0.042f), rng.r(0.004f, 0.007f), 1.0f, 0.00070f, stWearPrim);
  addWearBlob(0.89f, 0.022f, 0.026f, 0.011f, 1.0f, 0.00070f, stWearPrim);
  addWearBlob(0.035f, 0.016f, 0.025f, 0.007f, -1.0f, 0.00070f, stWearPrim);
  addWearBlob(0.885f, 0.018f, 0.028f, 0.008f, -1.0f, 0.00070f, stWearPrim);
  addWearBlob(0.898f, 0.013f, 0.018f, 0.0045f, 1.0f, 0.00090f, stWearWood);
  addWearBlob(0.022f, 0.013f, 0.016f, 0.0040f, 1.0f, 0.00090f, stWearWood);
  addWearBlob(0.49f, 0.013f, 0.024f, 0.0038f, 1.0f, 0.00090f, stWearWood);
  addWearBlob(0.66f, 0.112f, 0.055f, 0.008f, 1.0f, 0.00055f, stScuff);
  addWearBlob(0.76f, 0.138f, 0.038f, 0.007f, 1.0f, 0.00055f, stScuff);
  addWearBlob(0.24f, 0.105f, 0.046f, 0.006f, 1.0f, 0.00055f, stScuff);
  // Subtle latch-edge wear from contact (+X outward)
  m.st = stWearWood;
  m.quad({W + 0.0005f, 0.016f, 0.012f}, {W + 0.0005f, 0.088f, 0.010f},
         {W + 0.0005f, 0.092f, 0.020f}, {W + 0.0005f, 0.016f, 0.021f});

  // Three heavy butt/barrel hinges on x = 0 hinge edge
  const float hyList[3] = {0.260f, 1.025f, 1.790f};
  for (int h = 0; h < 3; ++h) {
    const float hy = hyList[h], bx = -0.0068f, bz = -0.0205f, br = 0.0072f;
    m.st = stBrass;
    m.roundBox({-0.0012f, hy, -0.001f}, {0.0016f, 0.052f, 0.0185f}, 0.0005f);
    for (int k = 0; k < 5; ++k) {
      const float ky0 = hy - 0.052f + k * 0.0208f, ky1 = ky0 + 0.0200f;
      m.st = (k % 2 == 0) ? stBrass : stBrassDk;
      m.cyl({bx, ky0, bz}, {bx, ky1, bz}, br, br, 10, true);
      if (k % 2 == 0) m.bbox({bx, ky0 + 0.001f, -0.0226f}, {0.0004f, ky1 - 0.001f, -0.0170f});
    }
    m.st = stSteel;
    m.cyl({bx, hy - 0.056f, bz}, {bx, hy + 0.056f, bz}, 0.0040f, 0.0040f, 8, false);
    for (int e = -1; e <= 1; e += 2) {
      m.st = stBrassDk;
      m.cyl({bx, hy + e * 0.052f, bz}, {bx, hy + e * 0.055f, bz}, 0.0068f, 0.0050f, 10, true);
      m.st = stBrass;
      m.ball({bx, hy + e * 0.0585f, bz}, {0.0054f, 0.0060f, 0.0054f}, 8, 5);
    }
    addScrew({-0.0028f, hy - 0.032f, -0.008f}, {-1, 0, 0}, 0.0033f, 0.0014f, true);
    addScrew({-0.0028f, hy - 0.010f, 0.009f}, {-1, 0, 0}, 0.0033f, 0.0014f, true);
    addScrew({-0.0028f, hy + 0.012f, -0.008f}, {-1, 0, 0}, 0.0033f, 0.0014f, true);
    addScrew({-0.0028f, hy + 0.033f, 0.009f}, {-1, 0, 0}, 0.0033f, 0.0014f, true);
  }

  // Mail slot (Briefschlitz) centered at (0.460, 0.860) through lock rail
  const float mx0 = 0.338f, mx1 = 0.582f, my0 = 0.836f, my1 = 0.884f;
  m.st = stDark;
  m.quad({mx0, my0, HT}, {mx1, my0, HT}, {mx1, my0, -HT}, {mx0, my0, -HT});
  m.quad({mx0, my1, -HT}, {mx1, my1, -HT}, {mx1, my1, HT}, {mx0, my1, HT});
  m.quad({mx0, my0, HT}, {mx0, my0, -HT}, {mx0, my1, -HT}, {mx0, my1, HT});
  m.quad({mx1, my0, -HT}, {mx1, my0, HT}, {mx1, my1, HT}, {mx1, my1, -HT});
  m.st = stBrush;
  m.bbox({mx0 + 0.003f, my0 + 0.001f, -0.007f}, {mx1 - 0.003f, my0 + 0.017f, 0.007f});
  m.bbox({mx0 + 0.003f, my1 - 0.017f, -0.007f}, {mx1 - 0.003f, my1 - 0.001f, 0.007f});
  const vec2 mProf[4] = {{0.000f, 0.0220f}, {0.007f, 0.0308f}, {0.024f, 0.0308f}, {0.028f, 0.0220f}};
  for (int side = -1; side <= 1; side += 2) {
    const float s = (float)side;
    m.st = stBrass;
    for (int k = 0; k < 3; ++k) addFrameStep(mx0 - 0.028f, my0 - 0.022f, mx1 + 0.028f, my1 + 0.022f, s, mProf[k], mProf[k + 1]);
    addScrew({mx0 - 0.014f, 0.860f, s * 0.0308f}, {0, 0, s}, 0.0038f, 0.0020f, true);
    addScrew({mx1 + 0.014f, 0.860f, s * 0.0308f}, {0, 0, s}, 0.0038f, 0.0020f, true);
    const float tilt = (side > 0) ? -0.045f : 0.025f;
    m.X = X0 * mTrans({0.460f, my1 - 0.001f, s * 0.0278f}) * mQuat(qaxis({1, 0, 0}, tilt));
    m.st = stBrass;
    m.roundBox({0.0f, -0.023f, s * 0.0022f}, {0.121f, 0.023f, 0.0026f}, 0.0008f);
    m.st = stBrassDk;
    m.roundBox({0.0f, -0.043f, s * 0.0052f}, {0.118f, 0.0035f, 0.0024f}, 0.0008f);
    if (side < 0) {
      m.st = stBrass;
      m.cyl({0.0f, -0.025f, -0.0045f}, {0.0f, -0.025f, -0.0105f}, 0.0048f, 0.0058f, 10, true);
    }
    m.X = X0;
  }

  // Peephole (Tuerspion) at eye level centered on middle mullion (0.460, 1.500)
  const float pxH = 0.460f, pyH = 1.500f;
  const std::vector<vec2> peExt = {{0.0155f, 0.0f}, {0.0148f, 0.0025f}, {0.0122f, 0.0040f}, {0.0112f, 0.0082f}, {0.0088f, 0.0092f}};
  const std::vector<vec2> peChr = {{0.0088f, 0.0086f}, {0.0082f, 0.0098f}, {0.0072f, 0.0092f}};
  m.st = stBrass;
  addLatheZ(pxH, pyH, 0.0220f, 1.0f, peExt, 14);
  m.st = stChrome;
  addLatheZ(pxH, pyH, 0.0220f, 1.0f, peChr, 12);
  m.st = stGlass;
  m.ball({pxH, pyH, 0.0285f}, {0.0073f, 0.0073f, 0.0045f}, 12, 5);
  const std::vector<vec2> peInt = {{0.0165f, 0.0f}, {0.0158f, 0.0028f}, {0.0126f, 0.0048f}, {0.0118f, 0.0108f}, {0.0094f, 0.0120f}};
  m.st = stBrass;
  addLatheZ(pxH, pyH, -0.0220f, -1.0f, peInt, 14);
  m.st = stChrome;
  addLatheZ(pxH, pyH, -0.0220f, -1.0f, {{0.0094f, 0.0112f}, {0.0085f, 0.0124f}, {0.0070f, 0.0114f}}, 12);
  m.st = stGlass;
  m.cyl({pxH, pyH, -0.0320f}, {pxH, pyH, -0.0332f}, 0.0070f, 0.0068f, 10, true);
  // Hinged teardrop privacy cover swung slightly aside on interior
  m.X = X0 * mTrans({pxH, pyH + 0.0145f, -0.0342f}) * mQuat(qaxis({0, 0, 1}, -0.48f));
  m.st = stBrass;
  addPrismZ(stadium(0.0f, -0.0125f, 0.0112f, 0.0165f, 6), -0.0022f, 0.0005f, true, true);
  addScrew({0.0f, 0.0f, -0.0022f}, {0, 0, -1}, 0.0028f, 0.0018f, false);
  m.X = X0;

  // Handle & Euro-profile lock on both sides (PZ92 spacing: handle y=1.050, lock y=0.958)
  const float lx = 0.858f, hyH = 1.050f, kyH = 0.958f;
  const auto escBase = stadium(lx, 1.004f, 0.026f, 0.124f, 8);
  const auto escFace = stadium(lx, 1.004f, 0.0225f, 0.1205f, 8);
  const auto euroOut = addEuroLoop(lx, kyH, 1.18f);
  const auto euroPlg = addEuroLoop(lx, kyH, 0.98f);
  for (int side = -1; side <= 1; side += 2) {
    const float s = (float)side;
    const bool f = (s < 0.0f);
    m.st = stBrass;
    const float z0 = s * 0.0220f, z1 = s * 0.0290f, z2 = s * 0.0315f;
    for (int i = 0; i < (int)escBase.size(); ++i) {
      const int j = (i + 1) % (int)escBase.size();
      const vec2 &a = escBase[i], &b = escBase[j], &c = escFace[j], &d = escFace[i];
      qS({a.x, a.y, z0}, {b.x, b.y, z0}, {b.x, b.y, z1}, {a.x, a.y, z1}, f);
      qS({a.x, a.y, z1}, {b.x, b.y, z1}, {c.x, c.y, z2}, {d.x, d.y, z2}, f);
    }
    addCapZ(escFace, {lx, 1.004f}, z2, f);
    if (side < 0) {
      addScrew({lx, 1.104f, z2}, {0, 0, -1}, 0.0036f, 0.0018f, true);
      addScrew({lx, 0.904f, z2}, {0, 0, -1}, 0.0036f, 0.0018f, true);
    } else {
      m.st = stBrassDk;
      m.cyl({lx, 1.104f, z2}, {lx, 1.104f, z2 + 0.0008f}, 0.0032f, 0.0028f, 8, true);
      m.cyl({lx, 0.904f, z2}, {lx, 0.904f, z2 + 0.0008f}, 0.0032f, 0.0028f, 8, true);
    }
    // Turned bearing rose & spindle neck
    m.st = stBrass;
    addLatheZ(lx, hyH, z2 - s * 0.001f, s,
              {{0.0178f, 0.0f}, {0.0170f, 0.0045f}, {0.0128f, 0.0082f}, {0.0112f, 0.0125f},
               {0.0092f, 0.0155f}, {0.0088f, 0.0365f}}, 14);
    // Swept ergonomic U-return lever handle
    const vec3 sp[8] = {
      {lx, hyH, s * 0.064f}, {lx - 0.006f, hyH, s * 0.0725f}, {lx - 0.020f, hyH, s * 0.0760f},
      {lx - 0.056f, hyH, s * 0.0768f}, {lx - 0.095f, hyH, s * 0.0762f}, {lx - 0.118f, hyH, s * 0.0750f},
      {lx - 0.132f, hyH, s * 0.0690f}, {lx - 0.136f, hyH, s * 0.0575f}
    };
    const float ry[8] = {0.0092f, 0.0098f, 0.0102f, 0.0112f, 0.0106f, 0.0096f, 0.0088f, 0.0076f};
    const float rz[8] = {0.0076f, 0.0072f, 0.0068f, 0.0070f, 0.0068f, 0.0064f, 0.0060f, 0.0052f};
    vec3 ringPts[8][8];
    const vec3 up{0, 1, 0};
    for (int k = 0; k < 8; ++k) {
      vec3 tan = (k == 0) ? norm(sp[1] - sp[0]) : (k == 7) ? norm(sp[7] - sp[6]) : norm(sp[k + 1] - sp[k - 1]);
      vec3 right = norm(cross(tan, up));
      for (int i = 0; i < 8; ++i) {
        const float a = TAU * (float)i / 8.0f;
        ringPts[k][i] = sp[k] + up * (std::cos(a) * ry[k]) + right * (std::sin(a) * rz[k]);
      }
    }
    for (int k = 0; k < 7; ++k)
      for (int i = 0; i < 8; ++i) {
        const int j = (i + 1) % 8;
        qS(ringPts[k][i], ringPts[k][j], ringPts[k + 1][j], ringPts[k + 1][i], false);
      }
    for (int i = 0; i < 8; i += 2)
      m.quad(sp[7], ringPts[7][i], ringPts[7][(i + 1) % 8], ringPts[7][(i + 2) % 8]);
    // Euro-profile lock cylinder + anti-drill bezel + keyway slot
    const float zp0 = (side > 0) ? 0.0305f : -0.0355f;
    const float zp1 = (side > 0) ? 0.0355f : -0.0305f;
    m.st = (side > 0) ? stSteel : stBrassDk;
    addPrismZ(euroOut, zp0, zp1, side < 0, side > 0);
    const float zc0 = (side > 0) ? 0.0335f : -0.0375f;
    const float zc1 = (side > 0) ? 0.0375f : -0.0335f;
    m.st = stBrassDk;
    addPrismZ(euroPlg, zc0, zc1, side < 0, side > 0);
    m.st = stDark;
    const float zk = s * 0.0378f;
    qS({lx - 0.0010f, kyH - 0.0072f, zk}, {lx + 0.0010f, kyH - 0.0072f, zk},
       {lx + 0.0010f, kyH + 0.0068f, zk}, {lx - 0.0010f, kyH + 0.0068f, zk}, f);
  }

  // Mortise lock faceplate (Stulp), angled spring latch, and stepped deadbolt on latch edge x = 0.920
  m.st = stSteel;
  const auto stulp = stadium(0.0f, 1.004f, 0.012f, 0.123f, 6);
  for (int i = 0; i < (int)stulp.size(); ++i) {
    const vec2 &a = stulp[i], &b = stulp[(i + 1) % (int)stulp.size()];
    m.quad({W - 0.0005f, a.y, -a.x}, {W - 0.0005f, b.y, -b.x}, {W + 0.0024f, b.y, -b.x}, {W + 0.0024f, a.y, -a.x});
  }
  for (int i = 0; i < (int)stulp.size(); i += 2) {
    const vec2 &p0 = stulp[i], &p1 = stulp[(i + 1) % (int)stulp.size()], &p2 = stulp[(i + 2) % (int)stulp.size()];
    m.quad({W + 0.0024f, 1.004f, 0.0f}, {W + 0.0024f, p0.y, -p0.x}, {W + 0.0024f, p1.y, -p1.x}, {W + 0.0024f, p2.y, -p2.x});
  }
  addScrew({W + 0.0024f, 1.112f, 0.0f}, {1, 0, 0}, 0.0036f, 0.0012f, true);
  addScrew({W + 0.0024f, 0.896f, 0.0f}, {1, 0, 0}, 0.0036f, 0.0012f, true);
  // Slanted spring latch (Falle)
  m.st = stSteel;
  const float ly0 = 1.032f, ly1 = 1.058f;
  m.quad({W + 0.002f, ly0, -0.006f}, {W + 0.002f, ly1, -0.006f}, {W + 0.013f, ly1, 0.005f}, {W + 0.013f, ly0, 0.005f});
  m.quad({W + 0.013f, ly0, 0.005f}, {W + 0.013f, ly1, 0.005f}, {W + 0.013f, ly1, 0.007f}, {W + 0.013f, ly0, 0.007f});
  m.quad({W + 0.013f, ly0, 0.007f}, {W + 0.013f, ly1, 0.007f}, {W + 0.002f, ly1, 0.007f}, {W + 0.002f, ly0, 0.007f});
  m.quad({W + 0.002f, ly1, -0.006f}, {W + 0.002f, ly1, 0.007f}, {W + 0.013f, ly1, 0.007f}, {W + 0.013f, ly1, 0.005f});
  m.quad({W + 0.002f, ly0, -0.006f}, {W + 0.013f, ly0, 0.005f}, {W + 0.013f, ly0, 0.007f}, {W + 0.002f, ly0, 0.007f});
  // Stepped deadbolt (Riegel)
  m.roundBox({W + 0.010f, 0.956f, 0.0f}, {0.0085f, 0.017f, 0.0052f}, 0.0012f);
  m.st = stDark;
  m.bbox({W + 0.002f, 0.9553f, -0.0055f}, {W + 0.017f, 0.9567f, 0.0055f});

  m.X = X0;
}
static void dsDoorSplintered(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsDoorSplintered>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;
    const float W = 0.92f, hT = 0.023f, zLS = 0.135f, zRS = 0.785f;
    const float yBR = 0.230f, yMR0 = 0.790f, yMR1 = 1.070f, pH = 0.0115f;
    const auto stOak = S(0x2f4a3c, M_WOOD, 0.74f, 0.0f, 0.0f);
    const auto stOakDk = S(0x203429, M_WOOD, 0.80f, 0.0f, 0.0f);
    const auto stPanel = S(0x2b4537, M_WOOD, 0.76f, 0.0f, 0.0f);
    const auto stMold = S(0x2d473a, M_WOOD, 0.72f, 0.0f, 0.0f);
    const auto stRawA = S(0xC69F6A, M_WOOD, 0.88f, 0.0f, 0.0f);
    const auto stRawB = S(0xB18753, M_WOOD, 0.90f, 0.0f, 0.0f);
    const auto stRawC = S(0x956E40, M_WOOD, 0.92f, 0.0f, 0.0f);
    const auto stCrack = S(0x22160E, M_WOOD, 0.95f, 0.0f, 0.0f);
    const auto stIron = S(0x2C3034, M_METAL, 0.56f, 0.0f, 0.80f);
    const auto stRust = S(0x5E3824, M_METAL, 0.78f, 0.0f, 0.40f);
    const auto stBrass = S(0xA48446, M_METAL, 0.48f, 0.0f, 0.82f);
    const auto stBrassDk = S(0x73592C, M_METAL, 0.56f, 0.0f, 0.74f);
    const auto stSteel = S(0x7B8086, M_METAL, 0.48f, 0.0f, 0.86f);
    const auto stRub = S(0x22201E, M_RUBBER, 0.86f, 0.0f, 0.0f);
    auto rawPick = [&]() { int k = r.i(3); return k == 0 ? stRawA : (k == 1 ? stRawB : stRawC); };
    auto qOut = [&](vec3 a, vec3 b, vec3 c, vec3 d, vec3 n) {
        if (dot(cross(b - a, c - a), n) >= 0.0f) m.quad(a, b, c, d);
        else m.quad(a, d, c, b);
    };
    auto slab = [&](float z0, float z1, float yb0, float yb1, float yt0, float yt1,
                    float x0a, float x1a, float x0b, float x1b,
                    bool capL, bool capR, bool capBot,
                    const auto &fFace, const auto &fSide, const auto &fTop) {
        vec3 p000{x0a, yb0, z0}, p100{x1a, yb0, z0};
        vec3 p001{x0b, yb1, z1}, p101{x1b, yb1, z1};
        vec3 p010{x0a, yt0, z0}, p110{x1a, yt0, z0};
        vec3 p011{x0b, yt1, z1}, p111{x1b, yt1, z1};
        m.st = fFace;
        qOut(p100, p110, p111, p101, vec3{1, 0, 0});
        qOut(p000, p001, p011, p010, vec3{-1, 0, 0});
        m.st = fTop;
        qOut(p010, p011, p111, p110, vec3{0, 1, 0});
        if (capBot) { m.st = fSide; qOut(p000, p100, p101, p001, vec3{0, -1, 0}); }
        if (capL) { m.st = fSide; qOut(p000, p010, p110, p100, vec3{0, 0, -1}); }
        if (capR) { m.st = fSide; qOut(p001, p101, p111, p011, vec3{0, 0, 1}); }
    };
    auto splinter = [&](vec3 base, float wx, float wz, vec3 d1, float l1,
                        vec3 d2, float l2, float t1, float t2) {
        d1 = norm(d1); d2 = norm(d2);
        vec3 mid = base + d1 * l1, tip = mid + d2 * l2;
        float sk = r.r(-0.002f, 0.002f);
        vec3 r0[4] = {
            base + vec3{-wx, 0, -wz}, base + vec3{wx, 0, -wz + sk},
            base + vec3{wx, 0, wz}, base + vec3{-wx, 0, wz - sk}
        };
        float wx1 = wx * t1, wz1 = wz * t1;
        float wx2 = std::max(0.0009f, wx * t2), wz2 = std::max(0.0014f, wz * t2);
        vec3 r1[4] = {
            mid + vec3{-wx1, 0, -wz1}, mid + vec3{wx1, 0, -wz1},
            mid + vec3{wx1, 0, wz1}, mid + vec3{-wx1, 0, wz1}
        };
        vec3 r2[4] = {
            tip + vec3{-wx2, 0, -wz2}, tip + vec3{wx2, 0, -wz2},
            tip + vec3{wx2, 0, wz2}, tip + vec3{-wx2, 0, wz2}
        };
        m.st = rawPick();
        for (int k = 0; k < 4; ++k) {
            int j = (k + 1) & 3;
            vec3 c1 = (r0[k] + r0[j] + r1[k] + r1[j]) * 0.25f;
            qOut(r0[k], r0[j], r1[j], r1[k], c1 - (base + mid) * 0.5f);
            vec3 c2 = (r1[k] + r1[j] + r2[k] + r2[j]) * 0.25f;
            qOut(r1[k], r1[j], r2[j], r2[k], c2 - (mid + tip) * 0.5f);
        }
        qOut(r2[0], r2[1], r2[2], r2[3], d2);
    };
    auto sliver = [&](vec3 base, float wx, float wz, vec3 dir, float len) {
        dir = norm(dir);
        vec3 tip = base + dir * len;
        vec3 ref = std::fabs(dir.x) < 0.8f ? vec3{1, 0, 0} : vec3{0, 0, 1};
        vec3 u = norm(cross(dir, ref));
        vec3 v = cross(dir, u);
        float tw = 0.0005f, tz = 0.0008f;
        vec3 r0[4] = {base - u * wx - v * wz, base + u * wx - v * wz, base + u * wx + v * wz, base - u * wx + v * wz};
        vec3 r1[4] = {tip - u * tw - v * tz, tip + u * tw - v * tz, tip + u * tw + v * tz, tip - u * tw + v * tz};
        m.st = rawPick();
        for (int k = 0; k < 4; ++k) {
            int j = (k + 1) & 3;
            vec3 c = (r0[k] + r0[j] + r1[k] + r1[j]) * 0.25f;
            qOut(r0[k], r0[j], r1[j], r1[k], c - (base + tip) * 0.5f);
        }
        qOut(r1[0], r1[1], r1[2], r1[3], dir);
    };
    // Break profile across width z in [0, W]
    const int N = 32;
    std::vector<float> yB(N + 1);
    for (int i = 0; i <= N; ++i) {
        float z = W * float(i) / float(N);
        float base;
        if (z < zLS) {
            float t = z / zLS;
            base = lerp(1.36f, 1.15f, t) + 0.045f * std::sin(t * PI * 3.0f);
        } else if (z < 0.30f) {
            float t = (z - zLS) / (0.30f - zLS);
            base = lerp(1.16f, 0.96f, t);
        } else if (z < 0.66f) {
            float t = (z - 0.30f) / 0.36f;
            base = 0.93f - 0.06f * std::sin(t * PI) + 0.04f * std::cos(t * TAU * 1.5f);
        } else if (z < zRS) {
            float t = (z - 0.66f) / (zRS - 0.66f);
            base = lerp(0.95f, 1.09f, t);
        } else {
            float t = (z - zRS) / (W - zRS);
            base = lerp(1.11f, 1.15f, t) + 0.03f * std::sin(t * PI);
        }
        float j = (i == 0 || i == N) ? r.r(-0.02f, 0.025f) : r.r(-0.055f, 0.055f);
        yB[i] = clampf(base + j, 0.855f, 1.44f);
    }
    auto breakAt = [&](float z) {
        float u = clampf(z / W, 0.0f, 1.0f) * float(N);
        int i = std::min(N - 1, int(u));
        return lerp(yB[i], yB[i + 1], u - float(i));
    };
    // Bottom rubber weather seal touching floor Y=0
    m.st = stRub;
    m.bbox(vec3{-0.011f, 0.0f, 0.004f}, vec3{0.011f, 0.008f, W - 0.004f});
    // Left hinge stile (z in [0, 0.135])
    const int NL = 6;
    for (int i = 0; i < NL; ++i) {
        float z0 = zLS * float(i) / float(NL), z1 = zLS * float(i + 1) / float(NL);
        float yt0 = breakAt(z0), yt1 = breakAt(z1);
        slab(z0, z1, 0.006f, 0.006f, yt0, yt1,
             -hT, hT, -hT, hT, i == 0, false, false, stOak, stOakDk, stRawB);
        if (i == NL - 1 && yt1 > yMR1) {
            m.st = stRawA;
            qOut(vec3{-hT, yMR1, z1}, vec3{hT, yMR1, z1}, vec3{hT, yt1, z1}, vec3{-hT, yt1, z1}, vec3{0, 0, 1});
        }
    }
    // Bottom rail (y in [0.006, 0.230])
    m.st = stOakDk;
    m.bbox(vec3{-hT, 0.006f, zLS}, vec3{hT, yBR, zRS});
    // Lower recessed panel (y in [0.230, 0.790])
    m.st = stPanel;
    m.bbox(vec3{-pH, yBR, zLS}, vec3{pH, yMR0, zRS});
    for (int sd = -1; sd <= 1; sd += 2) {
        float s = float(sd), xo = s * pH, xi = s * 0.0195f;
        float pz0 = zLS + 0.012f, pz1 = zRS - 0.012f, py0 = yBR + 0.012f, py1 = yMR0 - 0.012f;
        float qz0 = zLS + 0.064f, qz1 = zRS - 0.064f, qy0 = yBR + 0.066f, qy1 = yMR0 - 0.066f;
        m.st = stPanel;
        qOut(vec3{xi, qy0, qz0}, vec3{xi, qy1, qz0}, vec3{xi, qy1, qz1}, vec3{xi, qy0, qz1}, vec3{s, 0, 0});
        m.st = stOak;
        qOut(vec3{xo, py0, pz0}, vec3{xo, py0, pz1}, vec3{xi, qy0, qz1}, vec3{xi, qy0, qz0}, norm(vec3{s, -0.55f, 0}));
        qOut(vec3{xo, py1, pz1}, vec3{xo, py1, pz0}, vec3{xi, qy1, qz0}, vec3{xi, qy1, qz1}, norm(vec3{s, 0.55f, 0}));
        qOut(vec3{xo, py1, pz0}, vec3{xo, py0, pz0}, vec3{xi, qy0, qz0}, vec3{xi, qy1, qz0}, norm(vec3{s, 0, -0.55f}));
        qOut(vec3{xo, py0, pz1}, vec3{xo, py1, pz1}, vec3{xi, qy1, qz1}, vec3{xi, qy0, qz1}, norm(vec3{s, 0, 0.55f}));
        m.st = stMold;
        float mx = s * 0.0265f, xb = s * (hT - 0.002f);
        auto mBar = [&](float y0, float y1, float z0, float z1) {
            m.bbox(vec3{std::min(xb, mx), y0, z0}, vec3{std::max(xb, mx), y1, z1});
        };
        mBar(yBR - 0.011f, yBR + 0.011f, zLS - 0.011f, zRS + 0.011f);
        mBar(yMR0 - 0.011f, yMR0 + 0.011f, zLS - 0.011f, zRS + 0.011f);
        mBar(yBR + 0.009f, yMR0 - 0.009f, zLS - 0.011f, zLS + 0.011f);
        mBar(yBR + 0.009f, yMR0 - 0.009f, zRS - 0.011f, zRS + 0.011f);
    }
    // Middle lock rail (clipped to break profile) + torn upper panel remnant
    const int NM = 22;
    for (int i = 0; i < NM; ++i) {
        float z0 = lerp(zLS, zRS, float(i) / float(NM));
        float z1 = lerp(zLS, zRS, float(i + 1) / float(NM));
        float bt0 = breakAt(z0), bt1 = breakAt(z1);
        float rt0 = std::min(bt0, yMR1), rt1 = std::min(bt1, yMR1);
        slab(z0, z1, yMR0, yMR0, rt0, rt1, -hT, hT, -hT, hT,
             false, false, false, stOak, stOakDk, stRawA);
        if (bt0 > yMR1 + 0.004f || bt1 > yMR1 + 0.004f) {
            float pt0 = std::max(yMR1, bt0), pt1 = std::max(yMR1, bt1);
            slab(z0, z1, yMR1 - 0.004f, yMR1 - 0.004f, pt0, pt1,
                 -pH, pH, -pH, pH, i == 0, i == NM - 1, false, stPanel, stRawB, stRawB);
            m.st = stMold;
            m.bbox(vec3{-0.026f, yMR1 - 0.008f, z0}, vec3{0.026f, yMR1 + 0.012f, z1});
        }
    }
    // Snapped oak tenon in shattered left rail joint
    m.st = stRawC;
    m.box(vec3{0.0f, 1.005f, zLS + 0.018f}, vec3{0.010f, 0.032f, 0.028f});
    // Right latch stile below crack (y in [0.006, 0.795])
    slab(zRS, W, 0.006f, 0.006f, 0.795f, 0.795f,
         -hT, hT, -hT, hT, false, true, false, stOak, stOakDk, stOak);
    // Split latch stile above y=0.795 with diagonal crack into handle (0.852, 1.00)
    const int NC = 8;
    float yc[NC + 1] = {0.795f, 0.840f, 0.892f, 0.946f, 1.000f, 1.045f, 1.088f, 1.132f, 1.210f};
    float zc[NC + 1] = {0.872f, 0.866f, 0.861f, 0.856f, 0.852f, 0.841f, 0.827f, 0.813f, 0.800f};
    float gc[NC + 1] = {0.000f, 0.0020f, 0.0034f, 0.0046f, 0.0056f, 0.0078f, 0.0110f, 0.0155f, 0.0220f};
    for (int k = 1; k < NC; ++k) if (k != 4) zc[k] += r.r(-0.003f, 0.003f);
    auto warpX = [](float y) {
        float t = clampf((y - 0.795f) / 0.35f, 0.0f, 1.0f);
        return 0.0028f * t * t;
    };
    float tlMax = breakAt(zRS + 0.015f), trMax = breakAt(W - 0.015f);
    for (int k = 0; k < NC; ++k) {
        float ya = yc[k], yb = yc[k + 1];
        float zl0 = zc[k] - gc[k] * 0.5f, zl1 = zc[k + 1] - gc[k + 1] * 0.5f;
        float zr0 = zc[k] + gc[k] * 0.5f, zr1 = zc[k + 1] + gc[k + 1] * 0.5f;
        float tl = std::min(yb, tlMax), tr = std::min(yb, trMax);
        if (ya < tl) {
            float u = (tl - ya) / (yb - ya);
            float zt = lerp(zl0, zl1, u);
            m.st = stOak;
            qOut(vec3{hT, ya, zRS}, vec3{hT, tl, zRS}, vec3{hT, tl, zt}, vec3{hT, ya, zl0}, vec3{1, 0, 0});
            qOut(vec3{-hT, ya, zRS}, vec3{-hT, ya, zl0}, vec3{-hT, tl, zt}, vec3{-hT, tl, zRS}, vec3{-1, 0, 0});
            m.st = stRawA;
            qOut(vec3{-hT, ya, zl0}, vec3{hT, ya, zl0}, vec3{hT, tl, zt}, vec3{-hT, tl, zt}, vec3{0, 0, 1});
            if (tl > yMR1) {
                float ybC = std::max(ya, yMR1);
                qOut(vec3{-hT, ybC, zRS}, vec3{-hT, tl, zRS}, vec3{hT, tl, zRS}, vec3{hT, ybC, zRS}, vec3{0, 0, -1});
            }
            if (tl < yb || k == NC - 1)
                qOut(vec3{-hT, tl, zRS}, vec3{-hT, tl, zt}, vec3{hT, tl, zt}, vec3{hT, tl, zRS}, vec3{0, 1, 0});
        }
        if (ya < tr) {
            float u = (tr - ya) / (yb - ya);
            float zt = lerp(zr0, zr1, u), dx0 = warpX(ya), dx1 = warpX(tr);
            m.st = stOak;
            qOut(vec3{hT + dx0, ya, zr0}, vec3{hT + dx1, tr, zt}, vec3{hT + dx1, tr, W}, vec3{hT + dx0, ya, W}, vec3{1, 0, 0});
            qOut(vec3{-hT + dx0, ya, zr0}, vec3{-hT + dx0, ya, W}, vec3{-hT + dx1, tr, W}, vec3{-hT + dx1, tr, zt}, vec3{-1, 0, 0});
            m.st = stOakDk;
            qOut(vec3{-hT + dx0, ya, W}, vec3{hT + dx0, ya, W}, vec3{hT + dx1, tr, W}, vec3{-hT + dx1, tr, W}, vec3{0, 0, 1});
            m.st = stRawB;
            qOut(vec3{-hT + dx0, ya, zr0}, vec3{-hT + dx1, tr, zt}, vec3{hT + dx1, tr, zt}, vec3{hT + dx0, ya, zr0}, vec3{0, 0, -1});
            if (tr < yb || k == NC - 1)
                qOut(vec3{-hT + dx1, tr, zt}, vec3{-hT + dx1, tr, W}, vec3{hT + dx1, tr, W}, vec3{hT + dx1, tr, zt}, vec3{0, 1, 0});
        }
    }
    // Dark recessed shadow inside narrow lower crack (y < 0.99)
    m.st = stCrack;
    for (int k = 0; k < 4; ++k) {
        float y0 = yc[k], y1 = yc[k + 1], z0 = zc[k], z1 = zc[k + 1];
        float g0 = gc[k] * 0.45f, g1 = gc[k + 1] * 0.45f;
        m.box(vec3{0.0f, (y0 + y1) * 0.5f, (z0 + z1) * 0.5f},
              vec3{0.008f, (y1 - y0) * 0.52f, std::max(0.0012f, (g0 + g1) * 0.5f)});
    }
    // Dowel pegs at mortise joints
    m.st = stOakDk;
    float pegY[4] = {0.060f, 0.172f, 0.848f, 0.985f};
    for (int i = 0; i < 4; ++i) {
        float pz = (i < 2) ? 0.108f : 0.112f;
        m.cyl(vec3{-hT - 0.0008f, pegY[i], pz}, vec3{hT + 0.0008f, pegY[i], pz}, 0.0055f, 0.0055f, 8, true);
        if (i < 2) m.cyl(vec3{-hT - 0.0008f, pegY[i], 0.812f}, vec3{hT + 0.0008f, pegY[i], 0.812f}, 0.0055f, 0.0055f, 8, true);
    }
    // Long jagged wood splinters rooted deep below break line
    int nSp = 36;
    for (int i = 0; i < nSp; ++i) {
        float z = lerp(0.012f, W - 0.012f, (float(i) + r.r(0.1f, 0.9f)) / float(nSp));
        if (z > 0.79f && z < 0.845f) continue;
        float yb = breakAt(z) - r.r(0.035f, 0.058f);
        bool onStile = (z < zLS || z > zRS);
        bool onUpperP = (!onStile && yb > yMR1 - 0.06f);
        float maxW = onUpperP ? 0.008f : (onStile ? 0.014f : 0.012f);
        float wx = r.r(0.004f, maxW), wz = r.r(0.008f, onStile ? 0.022f : 0.019f);
        float xo = (r.chance(0.5f) ? 1.0f : -1.0f) * r.r(0.0f, std::max(0.002f, (onUpperP ? pH : hT) - wx - 0.001f));
        float lTot = onStile ? (z < zLS ? r.r(0.18f, 0.34f) : r.r(0.12f, 0.24f)) : r.r(0.09f, 0.28f);
        if (breakAt(z) + lTot > 1.72f) lTot = 1.72f - breakAt(z);
        vec3 d1{r.r(-0.14f, 0.14f), 1.0f, r.r(-0.08f, 0.08f)};
        vec3 d2 = d1 + vec3{r.r(-0.16f, 0.16f), 0.15f, r.r(-0.10f, 0.10f)};
        splinter(vec3{xo, yb, z}, wx, wz, d1, lTot * 0.56f, d2, lTot * 0.44f, r.r(0.45f, 0.68f), r.r(0.08f, 0.16f));
    }
    // Fine hair slivers along fracture rim and crack edges
    for (int i = 0; i < 16; ++i) {
        if (i < 11) {
            float z = r.r(0.02f, W - 0.02f);
            sliver(vec3{r.r(-0.016f, 0.016f), breakAt(z) - 0.025f, z}, 0.0026f, 0.0045f,
                   vec3{r.r(-0.26f, 0.26f), 1.0f, r.r(-0.22f, 0.22f)}, r.r(0.06f, 0.16f));
        } else {
            int k = 4 + r.i(4);
            float sg = r.chance(0.5f) ? 1.0f : -1.0f;
            sliver(vec3{r.r(-0.010f, 0.010f), yc[k], zc[k] - sg * gc[k] * 0.48f}, 0.0022f, 0.0038f,
                   vec3{r.r(-0.18f, 0.18f), 0.6f, sg * 0.55f}, r.r(0.03f, 0.07f));
        }
    }
    // Bottom kick plates + rivets (both faces) + front angled weather drip bar
    m.st = stIron;
    for (int sd = -1; sd <= 1; sd += 2) {
        float s = float(sd);
        m.bbox(vec3{std::min(s * (hT - 0.001f), s * (hT + 0.0032f)), 0.008f, 0.008f},
               vec3{std::max(s * (hT - 0.001f), s * (hT + 0.0032f)), 0.044f, W - 0.008f});
        for (int i = 0; i < 8; ++i) {
            float rz = lerp(0.040f, W - 0.040f, float(i) / 7.0f);
            m.ball(vec3{s * (hT + 0.0032f), 0.026f, rz}, vec3{0.0022f, 0.0038f, 0.0038f}, 6, 3);
        }
    }
    m.st = stOakDk;
    float wz0 = 0.008f, wz1 = W - 0.008f;
    vec2 wp[4] = {{hT - 0.002f, 0.095f}, {hT + 0.026f, 0.070f}, {hT + 0.024f, 0.049f}, {hT - 0.002f, 0.056f}};
    for (int k = 0; k < 4; ++k) {
        int j = (k + 1) & 3;
        vec3 a{wp[k].x, wp[k].y, wz0}, b{wp[j].x, wp[j].y, wz0};
        vec3 c{wp[j].x, wp[j].y, wz1}, d{wp[k].x, wp[k].y, wz1};
        qOut(a, b, c, d, vec3{wp[j].y - wp[k].y, wp[k].x - wp[j].x, 0.0f});
    }
    qOut(vec3{wp[0].x, wp[0].y, wz0}, vec3{wp[1].x, wp[1].y, wz0}, vec3{wp[2].x, wp[2].y, wz0}, vec3{wp[3].x, wp[3].y, wz0}, vec3{0, 0, -1});
    qOut(vec3{wp[0].x, wp[0].y, wz1}, vec3{wp[3].x, wp[3].y, wz1}, vec3{wp[2].x, wp[2].y, wz1}, vec3{wp[1].x, wp[1].y, wz1}, vec3{0, 0, 1});
    // Bottom hinge (y=0.28) INTACT
    m.st = stIron;
    m.bbox(vec3{hT - 0.002f, 0.228f, 0.000f}, vec3{hT + 0.003f, 0.332f, 0.044f});
    m.bbox(vec3{-0.006f, 0.228f, -0.0035f}, vec3{hT + 0.002f, 0.332f, 0.002f});
    m.cyl(vec3{hT + 0.001f, 0.226f, -0.003f}, vec3{hT + 0.001f, 0.258f, -0.003f}, 0.0085f, 0.0085f, 10, true);
    m.cyl(vec3{hT + 0.001f, 0.302f, -0.003f}, vec3{hT + 0.001f, 0.334f, -0.003f}, 0.0085f, 0.0085f, 10, true);
    m.st = stSteel;
    m.cyl(vec3{hT + 0.001f, 0.220f, -0.003f}, vec3{hT + 0.001f, 0.340f, -0.003f}, 0.0052f, 0.0052f, 8, true);
    m.st = stIron;
    m.cyl(vec3{hT + 0.001f, 0.260f, -0.003f}, vec3{hT + 0.001f, 0.300f, -0.003f}, 0.0088f, 0.0088f, 10, true);
    m.ball(vec3{hT + 0.001f, 0.341f, -0.003f}, vec3{0.0082f, 0.0082f, 0.0082f}, 8, 5);
    m.ball(vec3{hT + 0.001f, 0.219f, -0.003f}, vec3{0.0082f, 0.0082f, 0.0082f}, 8, 5);
    m.st = stRust;
    float hsY[3] = {0.246f, 0.280f, 0.314f}, hsZ[3] = {0.016f, 0.032f, 0.016f};
    for (int i = 0; i < 3; ++i)
        m.cyl(vec3{hT + 0.002f, hsY[i], hsZ[i]}, vec3{hT + 0.0055f, hsY[i], hsZ[i]}, 0.0042f, 0.0028f, 8, true);
    // Middle hinge (y=1.00) RIPPED LOOSE, bent outward around bottom screw pivot
    m.st = stRawC;
    m.bbox(vec3{hT - 0.001f, 0.948f, 0.001f}, vec3{hT + 0.0008f, 1.054f, 0.043f});
    m.st = stCrack;
    m.bbox(vec3{hT - 0.0005f, 0.785f, 0.021f}, vec3{hT + 0.0012f, 1.062f, 0.0245f});
    m.cyl(vec3{hT - 0.001f, 1.036f, 0.016f}, vec3{hT + 0.0018f, 1.036f, 0.016f}, 0.0042f, 0.0042f, 8, true);
    m.cyl(vec3{hT - 0.001f, 1.000f, 0.032f}, vec3{hT + 0.0018f, 1.000f, 0.032f}, 0.0042f, 0.0042f, 8, true);
    sliver(vec3{hT - 0.001f, 1.038f, 0.014f}, 0.0025f, 0.0042f, vec3{0.55f, 0.8f, 0.1f}, 0.040f);
    sliver(vec3{hT - 0.001f, 0.996f, 0.034f}, 0.0020f, 0.0036f, vec3{0.6f, -0.5f, 0.2f}, 0.034f);
    vec3 hPiv{hT + 0.002f, 0.962f, 0.026f};
    m.st = stRust;
    m.cyl(vec3{hT - 0.001f, hPiv.y, hPiv.z}, vec3{hT + 0.0065f, hPiv.y, hPiv.z}, 0.0042f, 0.0032f, 8, true);
    m.X = X0 * mTrans(hPiv) * mQuat(qaxis(vec3{0, 0, 1}, -0.40f)) * mQuat(qaxis(vec3{0, 1, 0}, -0.32f)) * mTrans(hPiv * -1.0f);
    m.st = stRust;
    m.bbox(vec3{hT - 0.001f, 0.946f, 0.000f}, vec3{hT + 0.004f, 1.052f, 0.044f});
    m.bbox(vec3{-0.004f, 0.946f, -0.0035f}, vec3{hT + 0.002f, 1.052f, 0.002f});
    m.cyl(vec3{hT + 0.001f, 0.945f, -0.003f}, vec3{hT + 0.001f, 0.986f, -0.003f}, 0.0085f, 0.0085f, 10, true);
    m.cyl(vec3{hT + 0.001f, 1.016f, -0.003f}, vec3{hT + 0.001f, 1.050f, -0.003f}, 0.0085f, 0.0085f, 10, true);
    m.st = stSteel;
    m.cyl(vec3{hT + 0.001f, 0.984f, -0.003f}, vec3{hT + 0.009f, 1.028f, -0.008f}, 0.0048f, 0.0048f, 8, true);
    m.st = stRust;
    m.cyl(vec3{hT + 0.002f, 1.036f, 0.016f}, vec3{hT + 0.016f, 1.033f, 0.018f}, 0.0034f, 0.0024f, 8, true);
    m.X = X0;
    // Mortise lock edge plate (Stulp), beveled latch bolt & deadbolt at z=0.92
    float lDx = warpX(0.98f);
    m.st = stSteel;
    m.bbox(vec3{-0.010f + lDx, 0.858f, W - 0.003f}, vec3{0.010f + lDx, 1.100f, W + 0.0032f});
    m.cyl(vec3{lDx, 0.874f, W + 0.001f}, vec3{lDx, 0.874f, W + 0.0048f}, 0.004f, 0.003f, 8, true);
    m.cyl(vec3{lDx, 1.084f, W + 0.001f}, vec3{lDx, 1.084f, W + 0.0048f}, 0.004f, 0.003f, 8, true);
    vec3 lb0{-0.006f + lDx, 0.985f, W + 0.002f}, lb1{0.006f + lDx, 0.985f, W + 0.002f};
    vec3 lb2{0.006f + lDx, 1.015f, W + 0.002f}, lb3{-0.006f + lDx, 1.015f, W + 0.002f};
    vec3 lt0{-0.005f + lDx, 0.985f, W + 0.008f}, lt1{0.006f + lDx, 0.985f, W + 0.014f};
    vec3 lt2{0.006f + lDx, 1.015f, W + 0.014f}, lt3{-0.005f + lDx, 1.015f, W + 0.008f};
    m.st = stBrass;
    qOut(lb1, lb2, lt2, lt1, vec3{1, 0, 0});
    qOut(lb0, lt0, lt3, lb3, vec3{-1, 0, 0});
    qOut(lb2, lb3, lt3, lt2, vec3{0, 1, 0});
    qOut(lb0, lb1, lt1, lt0, vec3{0, -1, 0});
    qOut(lt0, lt1, lt2, lt3, norm(vec3{-0.5f, 0, 1}));
    m.bbox(vec3{-0.005f + lDx, 0.908f, W + 0.001f}, vec3{0.005f + lDx, 0.938f, W + 0.012f});
    // Lever handles, rosettes & profile cylinder keyholes (front + back)
    const float yH = 1.000f, yK = 0.922f, zH = 0.852f;
    for (int sd = -1; sd <= 1; sd += 2) {
        float s = float(sd), xD = s * hT + (sd > 0 ? warpX(yH) * 0.6f : 0.0f);
        if (sd > 0)
            m.X = X0 * mTrans(vec3{xD, yH, zH}) * mQuat(qaxis(vec3{1, 0, 0}, 0.07f)) * mQuat(qaxis(vec3{0, 0, 1}, -0.02f)) * mTrans(vec3{-xD, -yH, -zH});
        m.st = stBrass;
        m.cyl(vec3{xD - s * 0.004f, yH, zH}, vec3{xD + s * 0.0085f, yH, zH}, 0.027f, 0.025f, 14, true);
        m.st = stBrassDk;
        m.cyl(vec3{xD + s * 0.007f, yH, zH}, vec3{xD + s * 0.011f, yH, zH}, 0.022f, 0.014f, 12, true);
        m.cyl(vec3{xD + s * 0.007f, yH, zH + 0.019f}, vec3{xD + s * 0.0098f, yH, zH + 0.019f}, 0.0028f, 0.0024f, 6, true);
        m.cyl(vec3{xD + s * 0.007f, yH, zH - 0.019f}, vec3{xD + s * 0.0098f, yH, zH - 0.019f}, 0.0028f, 0.0024f, 6, true);
        m.st = stBrass;
        m.cyl(vec3{xD + s * 0.010f, yH, zH}, vec3{xD + s * 0.044f, yH, zH}, 0.011f, 0.0095f, 10, true);
        std::vector<vec3> lv = {
            vec3{xD + s * 0.039f, yH, zH},
            vec3{xD + s * 0.052f, yH, zH - 0.006f},
            vec3{xD + s * 0.056f, yH - 0.001f, zH - 0.024f},
            vec3{xD + s * 0.055f, yH - 0.002f, zH - 0.056f},
            vec3{xD + s * 0.053f, yH - 0.004f, zH - 0.092f},
            vec3{xD + s * 0.049f, yH - 0.006f, zH - 0.118f},
            vec3{xD + s * 0.045f, yH - 0.008f, zH - 0.128f}
        };
        m.tube(lv, 0.0085f, 9);
        m.ball(lv.back(), vec3{0.0085f, 0.0085f, 0.0085f}, 8, 4);
        m.X = X0;
        float xK = s * hT + (sd > 0 ? warpX(yK) * 0.6f : 0.0f);
        m.st = stBrass;
        m.cyl(vec3{xK - s * 0.003f, yK, zH}, vec3{xK + s * 0.008f, yK, zH}, 0.025f, 0.023f, 14, true);
        m.st = stBrassDk;
        m.cyl(vec3{xK + s * 0.006f, yK + 0.004f, zH}, vec3{xK + s * 0.0095f, yK + 0.004f, zH}, 0.0098f, 0.0098f, 10, true);
        m.cyl(vec3{xK + s * 0.006f, yK - 0.006f, zH}, vec3{xK + s * 0.0095f, yK - 0.006f, zH}, 0.0062f, 0.0062f, 8, true);
        m.st = stCrack;
        m.bbox(vec3{std::min(xK + s * 0.008f, xK + s * 0.0102f), yK - 0.009f, zH - 0.0014f},
               vec3{std::max(xK + s * 0.008f, xK + s * 0.0102f), yK + 0.010f, zH + 0.0014f});
    }
    m.X = X0;
}
static void dsYardGate(MB &m) {
  if (NightMesh::append<grid_placed_dsYardGate>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(4127);

    const auto ironDark  = S(0x1d1e21, M_METAL, 0.56f, 0.0f, 0.78f);
    const auto ironWorn  = S(0x28292c, M_METAL, 0.62f, 0.0f, 0.70f);
    const auto ironWarm  = S(0x2e2521, M_METAL, 0.72f, 0.0f, 0.50f);
    const auto rustDark  = S(0x462516, M_METAL, 0.86f, 0.0f, 0.24f);
    const auto rustMid   = S(0x5c2e18, M_METAL, 0.90f, 0.0f, 0.14f);
    const auto rustLight = S(0x6d381b, M_METAL, 0.94f, 0.0f, 0.08f);
    const auto boltSteel = S(0x585b60, M_METAL, 0.48f, 0.0f, 0.84f);

    const float leftCX  = 0.034f;
    const float rightCX = 0.974f;
    const float stileHW = 0.016f;
    const float stileHD = 0.015f;
    const float innerL  = leftCX + stileHW;   // 0.050
    const float innerR  = rightCX - stileHW;  // 0.958
    const float midX    = 0.5f * (innerL + innerR); // 0.504
    const float spanH   = 0.5f * (innerR - innerL); // 0.454

    const float yBot    = 0.060f; // bottom rail [0.045, 0.075]
    const float yMidLow = 0.204f; // lower-mid rail [0.190, 0.218]
    const float yTop    = 0.785f; // upper rail [0.771, 0.799]

    auto archY = [&](float x) {
        float u = clampf((x - midX) / spanH, -1.0f, 1.0f);
        return 0.840f + 0.165f * (1.0f - u * u);
    };

    auto archSlope = [&](float x) {
        float u = clampf((x - midX) / spanH, -1.0f, 1.0f);
        return (-0.330f * u) / spanH;
    };

    auto bez = [](vec3 p0, vec3 p1, vec3 p2, vec3 p3, int n) {
        std::vector<vec3> pts;
        pts.reserve(n);
        for (int i = 0; i < n; ++i) {
            float t = float(i) / float(n - 1);
            float u = 1.0f - t;
            pts.push_back(p0 * (u * u * u) + p1 * (3.0f * u * u * t) +
                          p2 * (3.0f * u * t * t) + p3 * (t * t * t));
        }
        return pts;
    };

    auto addRivet = [&](vec3 c, float zDir, float r, int seg) {
        vec3 a = {c.x, c.y, c.z - zDir * 0.001f};
        vec3 b = {c.x, c.y, c.z + zDir * 0.004f};
        m.cyl(a, b, r, r * 0.62f, seg, true);
    };

    // 7 vertical inner pickets (exact ~10cm clear spacing)
    float px[7];
    const float bayStep = (innerR - innerL) / 8.0f; // 0.1135
    for (int i = 0; i < 7; ++i) px[i] = innerL + float(i + 1) * bayStep;

    // --- 1. Outer stiles, grounded foot shoes, and ball finials ---
    const float stileXs[2] = {leftCX, rightCX};
    for (int s = 0; s < 2; ++s) {
        float sx = stileXs[s];
        m.st = rustDark;
        m.box({sx, 0.007f, 0.0f}, {0.020f, 0.007f, 0.018f});
        m.st = ironDark;
        m.roundBox({sx, 0.454f, 0.0f}, {stileHW, 0.442f, stileHD}, 0.003f);

        // Stile finial (base collar, neck, sphere, cap pip)
        m.st = ironWarm;
        m.cyl({sx, 0.892f, 0.0f}, {sx, 0.908f, 0.0f}, 0.0195f, 0.0165f, 6, true);
        m.st = ironDark;
        m.cyl({sx, 0.906f, 0.0f}, {sx, 0.922f, 0.0f}, 0.009f, 0.011f, 6, true);
        m.st = (s == 0) ? ironWorn : ironWarm;
        m.ball({sx, 0.941f, 0.0f}, {0.021f, 0.020f, 0.021f}, 8, 5);
        m.st = rustDark;
        m.cyl({sx, 0.958f, 0.0f}, {sx, 0.972f, 0.0f}, 0.0065f, 0.0018f, 6, true);
    }

    // --- 2. Three horizontal rails (overlapping into both stiles) ---
    m.st = rustDark;
    m.roundBox({midX, yBot, 0.0f}, {spanH + 0.008f, 0.015f, 0.014f}, 0.0025f);
    m.st = ironWarm;
    m.roundBox({midX, yMidLow, 0.0f}, {spanH + 0.008f, 0.014f, 0.014f}, 0.0025f);
    m.st = ironDark;
    m.roundBox({midX, yTop, 0.0f}, {spanH + 0.008f, 0.014f, 0.014f}, 0.0025f);

    // Subtle organic rust crusts embedded in lower corner seams
    m.st = rustLight;
    m.cyl({innerL + 0.008f, 0.075f, 0.011f}, {innerL + 0.010f, 0.079f, 0.012f}, 0.014f, 0.010f, 6, true);
    m.cyl({innerR - 0.010f, 0.075f, -0.011f}, {innerR - 0.012f, 0.079f, -0.012f}, 0.013f, 0.009f, 6, true);
    m.st = rustMid;
    m.cyl({midX - 0.06f, 0.045f, 0.011f}, {midX - 0.058f, 0.049f, 0.013f}, 0.012f, 0.008f, 6, true);

    // --- 3. Arched top bar + forged stile entry collars ---
    {
        std::vector<vec3> archPts;
        const int nArch = 17;
        archPts.reserve(nArch);
        for (int i = 0; i < nArch; ++i) {
            float x = lerp(leftCX, rightCX, float(i) / float(nArch - 1));
            float zJ = rng.r(-0.0005f, 0.0005f);
            archPts.push_back({x, archY(x), zJ});
        }
        m.st = ironDark;
        m.tube(archPts, 0.0115f, 8);

        for (int s = 0; s < 2; ++s) {
            float x0 = (s == 0) ? innerL - 0.002f : innerR + 0.002f;
            float x1 = (s == 0) ? innerL + 0.014f : innerR - 0.014f;
            float sl = archSlope(0.5f * (x0 + x1));
            vec3 a = {x0, archY(x0), 0.0f};
            vec3 b = {x1, archY(x1), 0.0f};
            if (s == 1) b = {x1, archY(x0) + sl * (x1 - x0), 0.0f};
            m.st = ironWarm;
            m.cyl(a, b, 0.0145f, 0.0130f, 6, true);
        }
    }

    // --- 4. Pickets, forged rail collars, clips, and spearhead finials ---
    auto spearFinial = [&](vec3 base, float h, bool fleur, float tilt) {
        m.X = X0 * mTrans(base) * mQuat(qaxis({0.0f, 0.0f, 1.0f}, tilt));

        m.st = (rng.chance(0.35f)) ? rustDark : ironWarm;
        m.cyl({0.0f, -0.004f, 0.0f}, {0.0f, 0.010f, 0.0f}, 0.0115f, 0.0092f, 6, true);

        float sy = fleur ? 0.032f : 0.026f;
        float bw = 0.0070f, bd = 0.0060f;
        float sw = fleur ? 0.0215f : 0.0185f, sd = 0.0090f;
        float tw = 0.0008f, td = 0.0006f;

        vec3 bR = {bw, 0.006f, 0.0f}, bF = {0.0f, 0.006f, bd};
        vec3 bL = {-bw, 0.006f, 0.0f}, bB = {0.0f, 0.006f, -bd};
        vec3 sR = {sw, sy, 0.0f}, sF = {0.0f, sy, sd};
        vec3 sL = {-sw, sy, 0.0f}, sB = {0.0f, sy, -sd};
        vec3 tR = {tw, h, 0.0f}, tF = {0.0f, h, td};
        vec3 tL = {-tw, h, 0.0f}, tB = {0.0f, h, -td};

        m.st = ironWorn;
        m.quad(bF, bR, sR, sF); m.quad(sF, sR, tR, tF);
        m.quad(bL, bF, sF, sL); m.quad(sL, sF, tF, tL);
        m.quad(bB, bL, sL, sB); m.quad(sB, sL, tL, tB);
        m.quad(bR, bB, sB, sR); m.quad(sR, sB, tB, tR);

        if (fleur) {
            m.st = ironWarm;
            for (int sdSign = -1; sdSign <= 1; sdSign += 2) {
                float sgn = float(sdSign);
                auto curl = bez(
                    {sgn * 0.004f, 0.012f, 0.0f},
                    {sgn * 0.024f, 0.010f, 0.0f},
                    {sgn * 0.036f, 0.048f, 0.0f},
                    {sgn * 0.020f, 0.056f, 0.0f}, 5);
                m.tube(curl, 0.0038f, 4);
            }
        }
        m.X = X0;
    };

    for (int i = 0; i < 7; ++i) {
        float x = px[i];
        float yArch = archY(x);
        float zJ = rng.r(-0.0007f, 0.0007f);
        float tilt = rng.r(-0.003f, 0.003f);
        float pTop = yArch + 0.030f;

        m.st = (i % 3 == 0) ? ironDark : ironWorn;
        m.X = X0 * mTrans({x, 0.5f * (0.052f + pTop), zJ})
                 * mQuat(qaxis({0.0f, 0.0f, 1.0f}, tilt));
        m.box({0.0f, 0.0f, 0.0f}, {0.007f, 0.5f * (pTop - 0.052f), 0.007f});
        m.X = X0;

        // Forged collar above lower-mid rail + flat weld clip at upper rail
        m.st = rng.chance(0.45f) ? rustDark : ironWarm;
        m.cyl({x, yMidLow + 0.012f, zJ}, {x, yMidLow + 0.024f, zJ}, 0.0110f, 0.0105f, 5, true);
        m.st = ironWarm;
        m.box({x, yTop, zJ}, {0.0105f, 0.0165f, 0.0158f});

        // Alternating fleur-de-lis (i=1,3,5) and spearheads (i=0,2,4,6); center peak = 1.150m
        bool isFleur = (i == 1 || i == 3 || i == 5);
        float fh = isFleur ? 0.115f : 0.095f;
        if (i != 3) fh *= rng.r(0.97f, 1.02f);
        spearFinial({x, pTop, zJ}, fh, isFleur, rng.r(-0.018f, 0.018f));
    }

    // --- 5. Lower decorative band: 8 forged oval rings touching all 4 bay edges ---
    for (int b = 0; b < 8; ++b) {
        float xL = (b == 0) ? innerL : (px[b - 1] + 0.007f);
        float xR = (b == 7) ? innerR : (px[b] - 0.007f);
        float cx = 0.5f * (xL + xR);
        float cy = 0.5f * (0.075f + 0.190f); // 0.1325
        float rx = 0.5f * (xR - xL) + 0.002f;
        float ry = 0.5f * (0.190f - 0.075f) + 0.002f;
        std::vector<vec3> rPts;
        rPts.reserve(10);
        for (int k = 0; k < 10; ++k) {
            float a = TAU * float(k) / 9.0f;
            rPts.push_back({cx + std::cos(a) * rx, cy + std::sin(a) * ry, 0.0f});
        }
        m.st = (b == 0 || b == 7 || b == 3) ? rustDark : ironWarm;
        m.tube(rPts, 0.0046f, 5);
    }

    // --- 6. Upper arch frieze scrolls (symmetric across bays 0..7) ---
    for (int b = 0; b < 8; ++b) {
        float xL = (b == 0) ? innerL : (px[b - 1] + 0.007f);
        float xR = (b == 7) ? innerR : (px[b] - 0.007f);
        float cx = 0.5f * (xL + xR);
        float yB = yTop + 0.012f; // 0.797 embedded 2mm inside upper rail
        float yL = archY(xL) - 0.008f;
        float yR = archY(xR) - 0.008f;
        float yC = archY(cx) - 0.008f;
        int sym = (b < 4) ? b : (7 - b);
        int nPts = (sym == 0) ? 7 : (sym == 1) ? 7 : (sym == 2) ? 8 : 9;

        std::vector<vec3> sPts;
        if (sym == 0) {
            float ctrl = yB + (yC - yB) * 1.38f;
            sPts = bez({xL - 0.002f, yB, 0.0f}, {xL + 0.002f, ctrl, 0.0f},
                       {xR - 0.002f, ctrl, 0.0f}, {xR + 0.002f, yB, 0.0f}, nPts);
        } else {
            float dir = (b < 4) ? 1.0f : -1.0f;
            float xA = (dir > 0.0f) ? (xL - 0.002f) : (xR + 0.002f);
            float xB = (dir > 0.0f) ? (xR + 0.002f) : (xL - 0.002f);
            float yA = (dir > 0.0f) ? yL : yR;
            float yEnd = (dir > 0.0f) ? yR : yL;
            float ctrlHi = yB + (yC - yB) * 1.34f;
            sPts = bez({xA, yB, 0.0f},
                       {xA + dir * 0.004f, ctrlHi, 0.0f},
                       {xB - dir * 0.006f, (sym == 3 ? yEnd + 0.015f : ctrlHi * 0.99f), 0.0f},
                       {xB, (sym == 3 ? yB + 0.018f : yB), 0.0f}, nPts);
            if (sym == 1) {
                sPts[nPts / 2].y = std::max(sPts[nPts / 2].y, yC - 0.002f);
            }
            (void)yA;
        }
        for (auto &p : sPts) p.y = std::min(p.y, archY(p.x) - 0.007f);
        m.st = (sym == 3) ? ironWorn : ironDark;
        m.tube(sPts, 0.0046f, 5);
    }

    // --- 7. Middle field centerpiece: lyre-heart scrolls, outer C-arcs & diamond ---
    for (int side = -1; side <= 1; side += 2) {
        float sgn = float(side);
        // Inner lyre half spanning from center picket (px[3]) to px[2]/px[4]
        std::vector<vec3> lyre;
        const int nL = 12;
        lyre.reserve(nL);
        for (int i = 0; i < nL; ++i) {
            float t = float(i) / float(nL - 1);
            float y = lerp(0.315f, 0.685f, t);
            float dx = 0.1095f * std::pow(std::sin(t * PI), 0.72f);
            lyre.push_back({midX + sgn * dx, y, 0.0f});
        }
        m.st = ironWorn;
        m.tube(lyre, 0.0052f, 5);

        // Outer companion C-arc spanning px[2]/px[4] to px[1]/px[5]
        float xIn  = midX + sgn * (bayStep + 0.004f);
        float xOut = midX + sgn * (2.0f * bayStep - 0.003f);
        auto cArc = bez(
            {xIn, 0.390f, 0.0f},
            {xOut + sgn * 0.036f, 0.420f, 0.0f},
            {xOut + sgn * 0.036f, 0.580f, 0.0f},
            {xIn, 0.610f, 0.0f}, 7);
        m.st = ironDark;
        m.tube(cArc, 0.0044f, 5);
    }
    // Forged center diamond rosette
    m.X = X0 * mTrans({midX, 0.500f, 0.0f}) * mQuat(qaxis({0.0f, 0.0f, 1.0f}, PI * 0.25f));
    m.st = ironWarm;
    m.box({0.0f, 0.0f, 0.0f}, {0.025f, 0.025f, 0.0105f});
    m.st = ironWorn;
    m.box({0.0f, 0.0f, 0.0f}, {0.017f, 0.017f, 0.0135f});
    m.X = X0;
    m.st = rustMid;
    m.cyl({midX, 0.500f, -0.016f}, {midX, 0.500f, 0.016f}, 0.0068f, 0.0068f, 6, true);

    // --- 8. Diagonal rear structural brace (Z = -0.011) + rivets ---
    {
        vec3 ba = {innerL - 0.006f, yMidLow + 0.008f, -0.011f};
        vec3 bb = {innerR + 0.006f, yTop - 0.007f, -0.011f};
        vec3 bd = bb - ba;
        float bLen = len(bd);
        float bAng = std::atan2(bd.y, bd.x);
        m.st = ironWarm;
        m.X = X0 * mTrans((ba + bb) * 0.5f) * mQuat(qaxis({0.0f, 0.0f, 1.0f}, bAng));
        m.box({0.0f, 0.0f, 0.0f}, {0.5f * bLen, 0.011f, 0.0045f});
        m.X = X0;

        m.st = rustDark;
        for (int idx = 1; idx <= 5; idx += 2) {
            float t = (px[idx] - ba.x) / bd.x;
            addRivet({px[idx], lerp(ba.y, bb.y, t), -0.015f}, -1.0f, 0.0046f, 5);
        }
    }

    // --- 9. Two wrought-iron hinges centered on origin axis (X=0, Z=0) ---
    const float hingeYs[2] = {yMidLow, yTop};
    for (int h = 0; h < 2; ++h) {
        float hy = hingeYs[h];
        m.st = ironDark;
        m.cyl({0.0f, hy - 0.032f, 0.0f}, {0.0f, hy + 0.032f, 0.0f}, 0.0135f, 0.0135f, 8, true);
        // Solid weld web into left stile
        m.box({0.014f, hy, 0.0f}, {0.014f, 0.022f, 0.009f});
        // Knuckle rings
        m.st = rustDark;
        m.cyl({0.0f, hy - 0.029f, 0.0f}, {0.0f, hy - 0.021f, 0.0f}, 0.0155f, 0.0155f, 6, true);
        m.cyl({0.0f, hy + 0.021f, 0.0f}, {0.0f, hy + 0.029f, 0.0f}, 0.0155f, 0.0155f, 6, true);
        // Pin & forged cap
        m.st = rustMid;
        m.cyl({0.0f, hy - 0.044f, 0.0f}, {0.0f, hy + 0.044f, 0.0f}, 0.0068f, 0.0068f, 6, true);
        m.st = rustLight;
        m.cyl({0.0f, hy + 0.044f, 0.0f}, {0.0f, hy + 0.052f, 0.0f}, 0.0098f, 0.0042f, 5, true);

        // Front & rear forged strap arms
        m.st = ironWarm;
        m.box({0.068f, hy, 0.0175f}, {0.064f, 0.013f, 0.0032f});
        m.box({0.068f, hy, -0.0175f}, {0.064f, 0.013f, 0.0032f});
        // Rivets on straps
        m.st = rustDark;
        addRivet({0.072f, hy, 0.020f}, 1.0f, 0.0048f, 5);
        addRivet({0.114f, hy, 0.020f}, 1.0f, 0.0048f, 5);
        addRivet({0.095f, hy, -0.020f}, -1.0f, 0.0048f, 5);
    }

    // --- 10. Riveted lock plate, sliding bolt (Riegel), handles & padlock eye ---
    {
        const float ly = 0.640f;
        m.st = ironWarm;
        m.roundBox({0.912f, ly, 0.0f}, {0.076f, 0.052f, 0.0165f}, 0.0025f);

        // 4 corner rivets on front lock plate
        m.st = rustDark;
        addRivet({0.850f, ly - 0.038f, 0.016f}, 1.0f, 0.0046f, 5);
        addRivet({0.972f, ly - 0.038f, 0.016f}, 1.0f, 0.0046f, 5);
        addRivet({0.850f, ly + 0.038f, 0.016f}, 1.0f, 0.0046f, 5);
        addRivet({0.972f, ly + 0.038f, 0.016f}, 1.0f, 0.0046f, 5);

        // Sliding steel bolt rod (ends cleanly at X = 0.998)
        m.st = boltSteel;
        m.cyl({0.858f, ly, 0.0245f}, {0.998f, ly, 0.0245f}, 0.0075f, 0.0075f, 8, true);
        m.st = rustMid;
        m.cyl({0.853f, ly, 0.0245f}, {0.863f, ly, 0.0245f}, 0.0102f, 0.0095f, 6, true);
        m.cyl({0.992f, ly, 0.0245f}, {0.999f, ly, 0.0245f}, 0.0080f, 0.0052f, 6, true);

        // Two U-shaped guide staples welded into lock plate over bolt
        m.st = ironDark;
        const float stXs[2] = {0.888f, 0.964f};
        for (int i = 0; i < 2; ++i) {
            float sx = stXs[i];
            std::vector<vec3> stPts = {
                {sx, ly - 0.018f, 0.014f}, {sx, ly - 0.013f, 0.032f},
                {sx, ly, 0.0355f}, {sx, ly + 0.013f, 0.032f},
                {sx, ly + 0.018f, 0.014f}
            };
            m.tube(stPts, 0.0038f, 4);
        }

        // Front drop-latch handle + forged thumb knob
        auto fHandle = bez(
            {0.910f, ly, 0.025f},
            {0.910f, ly + 0.006f, 0.068f},
            {0.910f, ly - 0.022f, 0.072f},
            {0.910f, ly - 0.048f, 0.064f}, 6);
        m.st = ironWorn;
        m.tube(fHandle, 0.0050f, 5);
        m.st = rustMid;
        m.ball({0.910f, ly - 0.050f, 0.064f}, {0.010f, 0.010f, 0.008f}, 6, 3);

        // Rear pull bow welded to back of lock plate
        std::vector<vec3> rHandle = {
            {0.922f, ly + 0.022f, -0.014f}, {0.922f, ly + 0.020f, -0.046f},
            {0.922f, ly, -0.052f}, {0.922f, ly - 0.020f, -0.046f},
            {0.922f, ly - 0.022f, -0.014f}
        };
        m.st = ironDark;
        m.tube(rHandle, 0.0046f, 4);

        // Padlock eye loop under bolt
        std::vector<vec3> eye = {
            {0.936f, ly - 0.026f, 0.014f}, {0.936f, ly - 0.026f, 0.032f},
            {0.936f, ly - 0.017f, 0.035f}, {0.936f, ly - 0.008f, 0.031f},
            {0.936f, ly - 0.007f, 0.014f}
        };
        m.st = rustDark;
        m.tube(eye, 0.0035f, 4);
    }

    m.X = X0;
}
