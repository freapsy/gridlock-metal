// What stands about on the battlefield besides cover (Kit::warProp). Drafted by DeepSeek V4.1 Flash, one function a piece: metres, +x ahead, ground at 0.
#pragma once
static void dsFlak(MB &m)
{
  if (NightMesh::append<grid_placed_dsFlak>(m, 123u)) return;
    const mat4 X0 = m.X;
    const auto st0 = m.st;
    Rng r(123);

    auto bx = [&](float x0, float x1, float y0, float y1, float z0, float z1)
    {
        m.bbox(vec3{x0, y0, z0}, vec3{x1, y1, z1});
    };

    // --- Sockel und Drehkranz ---
    m.st = S(0x3f423d, M_METAL, 0.62f);
    m.cyl(vec3{0, 0, 0}, vec3{0, 0.085f, 0}, 0.56f, 0.55f, 20);

    m.st = S(0x6b5038, M_METAL, 0.88f);
    for (int i = 0; i < 6; ++i)
    {
        float a = 0.35f + i * TAU / 6.0f;
        float px = std::cos(a) * 0.48f;
        float pz = std::sin(a) * 0.48f;
        m.cyl(vec3{px, 0.07f, pz}, vec3{px, 0.125f, pz}, 0.036f, 0.032f, 5);
    }

    m.st = S(0x565b46, M_PLAIN, 0.58f);
    m.cyl(vec3{0, 0.085f, 0}, vec3{0, 0.155f, 0}, 0.47f, 0.44f, 18);
    m.cyl(vec3{0, 0.15f, 0}, vec3{0, 0.44f, 0}, 0.40f, 0.335f, 16);

    for (int i = 0; i < 4; ++i)
    {
        m.X = X0 * mQuat(qaxis(vec3{0, 1, 0}, PI * 0.25f + i * PI * 0.5f));
        bx(0.31f, 0.445f, 0.165f, 0.445f, -0.022f, 0.022f);
    }
    m.X = X0;

    m.st = S(0x33363a, M_METAL, 0.45f);
    m.cyl(vec3{0, 0.44f, 0}, vec3{0, 0.545f, 0}, 0.46f, 0.44f, 18);
    for (int i = 0; i < 8; ++i)
    {
        m.X = X0 * mQuat(qaxis(vec3{0, 1, 0}, i * TAU / 8.0f + 0.1f));
        m.box(vec3{0.472f, 0.492f, 0}, vec3{0.030f, 0.040f, 0.030f});
    }
    m.X = X0;

    m.st = S(0x4f5442, M_PLAIN, 0.58f);
    m.cyl(vec3{0, 0.54f, 0}, vec3{0, 0.615f, 0}, 0.43f, 0.42f, 18);
    m.cyl(vec3{0, 0.61f, 0}, vec3{0, 0.675f, 0}, 0.36f, 0.34f, 16);

    // --- Vier Ausleger mit Tellerfuessen ---
    auto arm = [&](float ang)
    {
        const mat4 XA = X0 * mQuat(qaxis(vec3{0, 1, 0}, ang));
        m.X = XA;

        m.st = S(0x4e5340, M_PLAIN, 0.6f);
        bx(0.30f, 0.55f, 0.08f, 0.42f, -0.165f, 0.165f);
        bx(0.50f, 0.88f, 0.095f, 0.315f, -0.125f, 0.125f);
        bx(0.83f, 1.22f, 0.075f, 0.27f, -0.105f, 0.105f);
        bx(1.17f, 1.565f, 0.058f, 0.205f, -0.088f, 0.088f);

        m.st = S(0x454939, M_PLAIN, 0.64f);
        for (int s = -1; s <= 1; s += 2)
        {
            m.cyl(vec3{0.24f, 0.40f, s * 0.11f}, vec3{0.95f, 0.235f, s * 0.065f}, 0.034f, 0.028f, 8);
        }

        m.st = S(0x6b5038, M_METAL, 0.86f);
        m.cyl(vec3{0.68f, 0.295f, 0}, vec3{0.68f, 0.343f, 0}, 0.028f, 0.025f, 5);
        m.cyl(vec3{1.03f, 0.255f, 0}, vec3{1.03f, 0.298f, 0}, 0.026f, 0.023f, 5);

        m.st = S(0x3c403c, M_METAL, 0.56f);
        m.cyl(vec3{1.58f, 0, 0}, vec3{1.58f, 0.075f, 0}, 0.27f, 0.255f, 18);

        m.st = S(0x4d523f, M_PLAIN, 0.6f);
        m.cyl(vec3{1.58f, 0.06f, 0}, vec3{1.58f, 0.235f, 0}, 0.132f, 0.075f, 10);

        for (int i = 0; i < 3; ++i)
        {
            m.X = XA * mTrans(vec3{1.58f, 0, 0}) * mQuat(qaxis(vec3{0, 1, 0}, 0.52f + i * TAU / 3.0f));
            bx(0.10f, 0.25f, 0.065f, 0.145f, -0.018f, 0.018f);
        }

        m.X = XA;
        m.st = S(0x6b5038, M_METAL, 0.86f);
        for (int i = 0; i < 3; ++i)
        {
            float a = 1.57f + i * TAU / 3.0f;
            float px = 1.58f + std::cos(a) * 0.20f;
            float pz = std::sin(a) * 0.20f;
            m.cyl(vec3{px, 0.07f, pz}, vec3{px, 0.112f, pz}, 0.027f, 0.024f, 5);
        }
    };
    arm(0.0f);
    arm(-PI * 0.5f);
    arm(PI);
    arm(PI * 0.5f);
    m.X = X0;

    // --- Oberlafette ---
    m.st = S(0x565b46, M_PLAIN, 0.58f);
    bx(-0.28f, 0.32f, 0.67f, 0.88f, -0.34f, 0.34f);

    m.st = S(0x4b503c, M_PLAIN, 0.6f);
    bx(-0.47f, -0.21f, 0.82f, 1.06f, -0.22f, 0.22f);

    m.st = S(0x565b46, M_PLAIN, 0.58f);
    for (int s = -1; s <= 1; s += 2)
    {
        float z0 = (s > 0) ? 0.26f : -0.31f;
        float z1 = (s > 0) ? 0.31f : -0.26f;
        m.bbox(vec3{-0.24f, 0.86f, z0}, vec3{0.36f, 1.10f, z1});
        m.bbox(vec3{-0.08f, 1.06f, z0}, vec3{0.32f, 1.34f, z1});
    }

    m.st = S(0x3a3d3b, M_METAL, 0.48f);
    for (int s = -1; s <= 1; s += 2)
    {
        float za = (s > 0) ? 0.255f : -0.335f;
        float zb = (s > 0) ? 0.335f : -0.255f;
        m.cyl(vec3{0.10f, 1.18f, za}, vec3{0.10f, 1.18f, zb}, 0.13f, 0.13f, 10);
    }
    m.cyl(vec3{0.10f, 1.18f, -0.40f}, vec3{0.10f, 1.18f, 0.40f}, 0.055f, 0.055f, 8);

    m.st = S(0x6b5038, M_METAL, 0.85f);
    m.cyl(vec3{0.10f, 1.18f, 0.36f}, vec3{0.10f, 1.18f, 0.41f}, 0.078f, 0.074f, 6);
    m.cyl(vec3{0.10f, 1.18f, -0.41f}, vec3{0.10f, 1.18f, -0.36f}, 0.074f, 0.078f, 6);

    // Handrad-Antriebe
    m.st = S(0x3a3d3b, M_METAL, 0.5f);
    m.cyl(vec3{-0.36f, 1.02f, -0.20f}, vec3{-0.36f, 1.02f, -0.50f}, 0.028f, 0.026f, 8);
    m.cyl(vec3{-0.36f, 0.88f, 0.20f}, vec3{-0.36f, 0.88f, 0.50f}, 0.028f, 0.026f, 8);

    auto handwheel = [&](vec3 c)
    {
        std::vector<vec3> pts;
        pts.reserve(13);
        for (int i = 0; i <= 12; ++i)
        {
            float a = i * TAU / 12.0f;
            pts.push_back(c + vec3{std::cos(a) * 0.165f, std::sin(a) * 0.165f, 0.0f});
        }
        m.st = S(0x2b2d2b, M_PLAIN, 0.52f);
        m.tube(pts, 0.021f, 6);
        for (int i = 0; i < 3; ++i)
        {
            float a = i * TAU / 3.0f + 0.3f;
            m.cyl(c, c + vec3{std::cos(a) * 0.155f, std::sin(a) * 0.155f, 0.0f}, 0.013f, 0.011f, 5);
        }
        m.st = S(0x3a3d3b, M_METAL, 0.5f);
        m.cyl(c + vec3{0, 0, -0.035f}, c + vec3{0, 0, 0.035f}, 0.048f, 0.042f, 6);
    };
    handwheel(vec3{-0.36f, 1.02f, -0.52f});
    handwheel(vec3{-0.36f, 0.88f, 0.52f});

    // Sitz
    m.st = S(0x4b503c, M_PLAIN, 0.6f);
    bx(-0.80f, -0.30f, 0.66f, 0.78f, -0.09f, 0.09f);

    m.st = S(0x3a3d3b, M_METAL, 0.5f);
    m.cyl(vec3{-0.78f, 0.72f, 0}, vec3{-0.78f, 0.94f, 0}, 0.055f, 0.048f, 8);

    m.st = S(0x454939, M_PLAIN, 0.58f);
    m.cyl(vec3{-0.78f, 0.925f, 0}, vec3{-0.78f, 0.965f, 0}, 0.21f, 0.20f, 16);

    m.st = S(0x2b2925, M_RUBBER, 0.85f);
    m.ball(vec3{-0.78f, 0.995f, 0}, vec3{0.205f, 0.060f, 0.19f}, 9, 5);

    m.st = S(0x3a3d3b, M_METAL, 0.5f);
    bx(-0.92f, -0.80f, 0.89f, 0.98f, -0.065f, 0.065f);

    m.X = X0 * mTrans(vec3{-0.86f, 0.97f, 0}) * mQuat(qaxis(vec3{0, 0, 1}, 0.22f));
    m.st = S(0x454939, M_PLAIN, 0.58f);
    bx(-0.035f, 0.035f, 0.0f, 0.42f, -0.20f, 0.20f);
    m.st = S(0x2b2925, M_RUBBER, 0.85f);
    bx(0.030f, 0.085f, 0.06f, 0.36f, -0.16f, 0.16f);
    m.X = X0;

    // Zielring
    m.st = S(0x33363a, M_METAL, 0.5f);
    m.cyl(vec3{0.60f, 1.78f, -0.24f}, vec3{0.60f, 2.08f, -0.24f}, 0.018f, 0.016f, 6);
    {
        std::vector<vec3> ring;
        ring.reserve(11);
        for (int i = 0; i <= 10; ++i)
        {
            float a = i * TAU / 10.0f;
            ring.push_back(vec3{0.60f, 2.17f + std::cos(a) * 0.10f, -0.24f + std::sin(a) * 0.10f});
        }
        m.tube(ring, 0.013f, 6);
    }

    // --- Schutzschild mit Sehschlitz ---
    m.st = S(0x5d624c, M_PLAIN, 0.62f);
    bx(0.58f, 0.625f, 0.84f, 1.29f, -0.60f, 0.60f);
    bx(0.58f, 0.625f, 1.29f, 1.82f, -0.60f, -0.49f);
    bx(0.58f, 0.625f, 1.29f, 1.82f, 0.49f, 0.60f);
    bx(0.58f, 0.625f, 1.82f, 1.94f, -0.60f, 0.60f);
    bx(0.585f, 0.62f, 1.29f, 1.82f, -0.13f, -0.07f);
    bx(0.585f, 0.62f, 1.29f, 1.82f, 0.07f, 0.13f);

    for (int s = -1; s <= 1; s += 2)
    {
        float a = (s > 0) ? -0.44f : 0.44f;
        m.X = X0 * mTrans(vec3{0.60f, 0, s * 0.60f}) * mQuat(qaxis(vec3{0, 1, 0}, a));
        m.st = S(0x5d624c, M_PLAIN, 0.62f);
        if (s > 0)
            bx(-0.022f, 0.022f, 0.84f, 1.88f, 0.0f, 0.48f);
        else
            bx(-0.022f, 0.022f, 0.84f, 1.88f, -0.48f, 0.0f);
    }
    m.X = X0;

    m.st = S(0x6b5038, M_METAL, 0.85f);
    auto rivet = [&](float y, float z)
    {
        m.cyl(vec3{0.625f, y, z}, vec3{0.651f, y, z}, 0.017f, 0.014f, 5);
    };
    rivet(0.90f, -0.52f);
    rivet(0.90f, 0.52f);
    rivet(1.50f, -0.545f);
    rivet(1.50f, 0.545f);
    rivet(1.84f, -0.54f);
    rivet(1.84f, 0.54f);

    for (int s = -1; s <= 1; s += 2)
    {
        float a = (s > 0) ? -0.44f : 0.44f;
        m.X = X0 * mTrans(vec3{0.60f, 0, s * 0.60f}) * mQuat(qaxis(vec3{0, 1, 0}, a));
        m.st = S(0x6b5038, M_METAL, 0.85f);
        float zr = (s > 0) ? 0.40f : -0.40f;
        m.cyl(vec3{0.022f, 0.96f, zr}, vec3{0.048f, 0.96f, zr}, 0.017f, 0.014f, 5);
        m.cyl(vec3{0.022f, 1.72f, zr}, vec3{0.048f, 1.72f, zr}, 0.017f, 0.014f, 5);
    }
    m.X = X0;

    m.st = S(0x43473a, M_PLAIN, 0.62f);
    m.cyl(vec3{0.59f, 0.90f, 0.36f}, vec3{0.14f, 0.78f, 0.30f}, 0.030f, 0.026f, 8);
    m.cyl(vec3{0.59f, 0.90f, -0.36f}, vec3{0.14f, 0.78f, -0.30f}, 0.030f, 0.026f, 8);
    m.cyl(vec3{0.59f, 1.60f, 0.54f}, vec3{0.22f, 1.28f, 0.30f}, 0.028f, 0.024f, 8);
    m.cyl(vec3{0.59f, 1.60f, -0.54f}, vec3{0.22f, 1.28f, -0.30f}, 0.028f, 0.024f, 8);

    // --- Magazine mit Zufuehrung ---
    for (int s = -1; s <= 1; s += 2)
    {
        float za = (s > 0) ? 0.42f : -0.60f;
        float zb = (s > 0) ? 0.60f : -0.42f;
        m.st = S(0x4a4f3b, M_PLAIN, 0.6f);
        m.bbox(vec3{0.00f, 0.70f, za}, vec3{0.38f, 1.03f, zb});

        float lza = (s > 0) ? 0.405f : -0.615f;
        float lzb = (s > 0) ? 0.615f : -0.405f;
        m.st = S(0x555a44, M_PLAIN, 0.58f);
        m.bbox(vec3{-0.01f, 1.03f, lza}, vec3{0.39f, 1.062f, lzb});

        float rza = (s > 0) ? 0.595f : -0.625f;
        float rzb = (s > 0) ? 0.625f : -0.595f;
        m.bbox(vec3{0.04f, 0.79f, rza}, vec3{0.34f, 0.825f, rzb});
        m.bbox(vec3{0.04f, 0.90f, rza}, vec3{0.34f, 0.935f, rzb});

        float bza = (s > 0) ? 0.31f : -0.44f;
        float bzb = (s > 0) ? 0.44f : -0.31f;
        m.st = S(0x3a3d3b, M_METAL, 0.5f);
        m.bbox(vec3{0.06f, 0.70f, bza}, vec3{0.34f, 0.845f, bzb});

        m.st = S(0x32353a, M_METAL, 0.5f);
        float hz = s * 0.51f;
        m.cyl(vec3{0.12f, 1.055f, hz}, vec3{0.12f, 1.115f, hz}, 0.017f, 0.015f, 4);
        m.cyl(vec3{0.27f, 1.055f, hz}, vec3{0.27f, 1.115f, hz}, 0.017f, 0.015f, 4);
        m.cyl(vec3{0.12f, 1.115f, hz}, vec3{0.27f, 1.115f, hz}, 0.019f, 0.017f, 5);

        m.st = S(0x3a3d3b, M_METAL, 0.52f);
        std::vector<vec3> ch;
        ch.reserve(5);
        ch.push_back(vec3{0.22f, 1.00f, s * 0.50f});
        ch.push_back(vec3{0.215f, 1.22f, s * 0.48f});
        ch.push_back(vec3{0.20f, 1.40f, s * 0.42f});
        ch.push_back(vec3{0.17f, 1.44f, s * 0.33f});
        ch.push_back(vec3{0.15f, 1.38f, s * 0.22f});
        m.tube(ch, 0.052f, 8);
    }

    // --- Rohrwiege und Zwillingsrohre, 40 Grad ---
    const mat4 XG = X0 * mTrans(vec3{0.10f, 1.18f, 0.0f}) * mQuat(qaxis(vec3{0, 0, 1}, 0.6981317f));
    m.X = XG;

    m.st = S(0x4b503c, M_PLAIN, 0.58f);
    bx(-0.30f, 0.42f, -0.14f, 0.14f, -0.25f, 0.25f);

    m.st = S(0x454939, M_PLAIN, 0.6f);
    bx(-0.24f, 0.36f, 0.14f, 0.185f, -0.14f, -0.06f);
    bx(-0.24f, 0.36f, 0.14f, 0.185f, 0.06f, 0.14f);

    m.st = S(0x3a3d3b, M_METAL, 0.5f);
    bx(0.42f, 0.455f, -0.14f, 0.14f, -0.38f, 0.38f);

    m.st = S(0x3a3d3b, M_METAL, 0.5f);
    m.cyl(vec3{0, 0, -0.275f}, vec3{0, 0, -0.235f}, 0.105f, 0.105f, 8);
    m.cyl(vec3{0, 0, 0.235f}, vec3{0, 0, 0.275f}, 0.105f, 0.105f, 8);

    // Hoehenrichtbogen
    m.st = S(0x34373a, M_METAL, 0.48f);
    m.cyl(vec3{0, 0, 0.245f}, vec3{0, 0, 0.36f}, 0.10f, 0.088f, 8);

    m.st = S(0x3a3d3b, M_METAL, 0.5f);
    {
        std::vector<vec3> arc;
        arc.reserve(9);
        for (int i = 0; i <= 8; ++i)
        {
            float ph = 3.578f + (5.760f - 3.578f) * i / 8.0f;
            arc.push_back(vec3{std::cos(ph) * 0.42f, std::sin(ph) * 0.42f, 0.35f});
        }
        m.tube(arc, 0.026f, 6);
    }
    for (int k = 0; k < 2; ++k)
    {
        float ph = (k == 0) ? 3.66f : 5.68f;
        vec3 A{std::cos(ph) * 0.09f, std::sin(ph) * 0.09f, 0.35f};
        vec3 B{std::cos(ph) * 0.42f, std::sin(ph) * 0.42f, 0.35f};
        m.cyl(A, B, 0.024f, 0.022f, 6);
    }
    m.st = S(0x33363a, M_METAL, 0.48f);
    for (int i = 0; i < 4; ++i)
    {
        float ph = 3.70f + i * 0.50f;
        m.X = XG * mQuat(qaxis(vec3{0, 0, 1}, ph));
        m.cyl(vec3{0.42f, 0.0f, 0.35f}, vec3{0.49f, 0.0f, 0.35f}, 0.022f, 0.018f, 5);
    }
    m.X = XG;

    // Rohre
    for (int s = -1; s <= 1; s += 2)
    {
        float zs = s * 0.27f;

        m.st = S(0x3a3e41, M_METAL, 0.45f);
        m.cyl(vec3{0.40f, 0, zs}, vec3{0.56f, 0, zs}, 0.095f, 0.082f, 12);
        m.cyl(vec3{0.56f, 0, zs}, vec3{1.05f, 0, zs}, 0.072f, 0.062f, 12);

        m.st = S(0x34383b, M_METAL, 0.48f);
        for (int i = 0; i < 5; ++i)
        {
            float fx = 0.63f + i * 0.085f;
            m.cyl(vec3{fx - 0.017f, 0, zs}, vec3{fx + 0.017f, 0, zs}, 0.110f, 0.110f, 10);
        }

        m.st = S(0x3a3e41, M_METAL, 0.45f);
        m.cyl(vec3{1.05f, 0, zs}, vec3{2.30f, 0, zs}, 0.062f, 0.052f, 12);
        m.cyl(vec3{2.30f, 0, zs}, vec3{2.90f, 0, zs}, 0.052f, 0.046f, 12);
        m.cyl(vec3{2.90f, 0, zs}, vec3{2.95f, 0, zs}, 0.046f, 0.086f, 12);

        m.st = S(0x303334, M_METAL, 0.5f);
        m.cyl(vec3{2.95f, 0, zs}, vec3{3.03f, 0, zs}, 0.086f, 0.086f, 12);
        m.cyl(vec3{3.03f, 0, zs}, vec3{3.09f, 0, zs}, 0.052f, 0.052f, 8);
        m.cyl(vec3{3.09f, 0, zs}, vec3{3.17f, 0, zs}, 0.086f, 0.086f, 12);
        m.cyl(vec3{3.17f, 0, zs}, vec3{3.23f, 0, zs}, 0.052f, 0.052f, 8);
        m.cyl(vec3{3.23f, 0, zs}, vec3{3.30f, 0, zs}, 0.080f, 0.070f, 12);

        m.st = S(0x151515, M_PLAIN, 0.75f);
        m.cyl(vec3{3.30f, 0, zs}, vec3{3.306f, 0, zs}, 0.036f, 0.036f, 8);

        m.st = S(0x3a3e41, M_METAL, 0.46f);
        m.cyl(vec3{0.28f, -0.165f, zs}, vec3{0.74f, -0.165f, zs}, 0.048f, 0.044f, 8);

        m.st = S(0x34373a, M_METAL, 0.5f);
        m.bbox(vec3{0.66f, -0.125f, zs - 0.048f}, vec3{0.78f, -0.05f, zs + 0.048f});
    }
    m.X = X0;

    // --- Sandsackring, Oeffnung nach hinten ---
    const float R = 2.00f;
    const float gap = 0.60f;
    const float span = TAU - 2.0f * gap;
    const float start = PI + gap;
    const float dA = span / 13.0f;

    auto bag = [&](float theta, float yc)
    {
        int cr = (int)clampf(143.0f + r.r(-7.0f, 7.0f), 0.0f, 255.0f);
        int cg = (int)clampf(125.0f + r.r(-6.0f, 6.0f), 0.0f, 255.0f);
        int cb = (int)clampf(88.0f + r.r(-6.0f, 6.0f), 0.0f, 255.0f);
        int col = (cr << 16) | (cg << 8) | cb;
        m.st = S(col, M_CLOTH, 0.95f);

        float hh = r.r(0.125f, 0.142f);
        float hl = r.r(0.415f, 0.445f);
        float hd = r.r(0.175f, 0.195f);
        float rx = R + r.r(-0.02f, 0.02f);
        float jit = r.r(-0.04f, 0.04f);
        float tilt = r.r(-0.07f, 0.07f);

        vec3 c{std::cos(theta) * rx, yc, std::sin(theta) * rx};
        m.X = X0 * mTrans(c) * mQuat(qaxis(vec3{0, 1, 0}, -theta + jit)) * mQuat(qaxis(vec3{1, 0, 0}, tilt));
        m.ball(vec3{0, 0, 0}, vec3{hd, hh, hl}, 8, 4);
    };

    for (int i = 0; i < 13; ++i)
    {
        bag(start + (i + 0.5f) * dA, 0.146f);
    }
    for (int i = 0; i < 12; ++i)
    {
        bag(start + (i + 1.0f) * dA, 0.372f + r.r(-0.006f, 0.006f));
    }
    for (int i = 0; i < 13; ++i)
    {
        float th = start + (i + 0.5f) * dA + r.r(-0.006f, 0.006f);
        bag(th, 0.598f + r.r(-0.006f, 0.006f));
    }

    m.X = X0;
    m.st = st0;
}
static void dsTowerBeam(MB &m, vec3 a, vec3 b, float w, float h) {
  if (NightMesh::append<grid_placed_dsTowerBeam>(m, 123u, a.x, a.y, a.z, b.x, b.y, b.z, w, h)) return;
    vec3 d = b - a;
    float L = len(d);
    if (L < 1e-4f) return;
    vec3 n = d / L;
    vec3 ax = cross(vec3{0.0f, 1.0f, 0.0f}, n);
    float sl = len(ax);
    const mat4 X0 = m.X;
    if (sl < 1e-3f) {
        m.X = X0 * mTrans((a + b) * 0.5f);
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{w * 0.5f, L * 0.5f, h * 0.5f});
    } else {
        float ang = std::acos(clampf(n.y, -1.0f, 1.0f));
        m.X = X0 * mTrans(a) * mQuat(qaxis(ax / sl, ang)) * mTrans(vec3{0.0f, L * 0.5f, 0.0f});
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{w * 0.5f, L * 0.5f, h * 0.5f});
    }
    m.X = X0;
}

static void dsTower(MB &m) {
  if (NightMesh::append<grid_placed_dsTower>(m, 123u)) return;
    const mat4 X0 = m.X;
    const Finish st0 = m.st;
    Rng r(0x51A7);
    const vec3 up{0.0f, 1.0f, 0.0f};

    const Finish wPost   = S(0x5F4A32, M_PLAIN, 0.86f, 0.0f, 0.0f);
    const Finish wDark   = S(0x6B5437, M_PLAIN, 0.84f, 0.0f, 0.0f);
    const Finish wMid    = S(0x7C6344, M_PLAIN, 0.86f, 0.0f, 0.0f);
    const Finish wGray   = S(0x766A55, M_PLAIN, 0.90f, 0.0f, 0.0f);
    const Finish wFresh  = S(0x9B7C52, M_PLAIN, 0.80f, 0.0f, 0.0f);
    const Finish steel   = S(0x3E4640, M_METAL, 0.48f, 0.0f, 0.85f);
    const Finish steelW  = S(0x6F746C, M_METAL, 0.42f, 0.0f, 0.88f);
    const Finish rust    = S(0x7B5133, M_METAL, 0.85f, 0.0f, 0.30f);
    const Finish iron    = S(0x2D302C, M_METAL, 0.55f, 0.0f, 0.70f);
    const Finish zinc    = S(0x6C746C, M_METAL, 0.56f, 0.0f, 0.62f);
    const Finish zinc2   = S(0x7E857B, M_METAL, 0.50f, 0.0f, 0.68f);
    const Finish roofRust= S(0x795B43, M_METAL, 0.82f, 0.0f, 0.32f);
    const Finish stone   = S(0x898578, M_STONE, 0.93f, 0.0f, 0.0f);
    const Finish stone2  = S(0x7B7568, M_ROCK, 0.95f, 0.0f, 0.0f);
    const Finish cloth1  = S(0xB39C72, M_CLOTH, 0.97f, 0.0f, 0.0f);
    const Finish cloth2  = S(0xA48B62, M_CLOTH, 0.96f, 0.0f, 0.0f);
    const Finish cloth3  = S(0xC1AD84, M_CLOTH, 0.95f, 0.0f, 0.0f);
    const Finish lampBody= S(0x46513F, M_CARPAINT, 0.42f, 0.0f, 0.30f);
    const Finish lens    = S(0xFFF0B0, M_PLAIN, 0.12f, 1.0f, 0.0f);

    auto kAt = [](float y) -> float {
        return 1.42f - 0.40f * (clampf(y, 0.22f, 6.55f) - 0.22f) / 6.33f;
    };
    auto postPt = [&](float sx, float sz, float y) -> vec3 {
        float k = kAt(y);
        return vec3{sx * k, y, sz * k};
    };
    auto roofY = [](float x) -> float {
        return 7.95f - (x + 1.65f) * (0.70f / 3.30f);
    };
    auto rotBox = [&](vec3 c, vec3 half, vec3 axis, float ang) {
        m.X = X0 * mTrans(c) * mQuat(qaxis(axis, ang));
        m.box(vec3{0.0f, 0.0f, 0.0f}, half);
        m.X = X0;
    };
    auto bag = [&](vec3 c, vec3 half, float yaw, float roll) {
        m.X = X0 * mTrans(c) * mQuat(qaxis(up, yaw)) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, roll));
        m.ball(vec3{0.0f, 0.0f, 0.0f}, half, 10, 6);
        m.X = X0;
    };
    auto bagFinish = [&]() -> Finish {
        float q = r.r(0.0f, 1.0f);
        if (q < 0.34f) return cloth1;
        if (q < 0.67f) return cloth2;
        return cloth3;
    };

    for (int ix = 0; ix < 2; ++ix) {
        for (int iz = 0; iz < 2; ++iz) {
            float sx = ix ? 1.0f : -1.0f;
            float sz = iz ? 1.0f : -1.0f;
            m.st = r.chance(0.35f) ? stone2 : stone;
            vec3 c{sx * 1.42f, 0.16f, sz * 1.42f};
            float yaw = r.r(-0.11f, 0.11f);
            m.X = X0 * mTrans(c) * mQuat(qaxis(up, yaw));
            m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.26f, 0.16f, 0.26f}, 0.035f);
        }
    }
    m.X = X0;

    for (int ix = 0; ix < 2; ++ix) {
        for (int iz = 0; iz < 2; ++iz) {
            float sx = ix ? 1.0f : -1.0f;
            float sz = iz ? 1.0f : -1.0f;
            m.st = r.chance(0.35f) ? wPost : wDark;
            dsTowerBeam(m, postPt(sx, sz, 0.22f), postPt(sx, sz, 6.55f), 0.20f, 0.20f);
        }
    }

    m.st = steel;
    for (int s = -1; s <= 1; s += 2) {
        float sf = (float)s;
        float kc = kAt(0.37f);
        m.box(vec3{sf * kc, 0.37f, sf * kc}, vec3{0.115f, 0.075f, 0.115f});
        m.box(vec3{sf * 1.02f, 6.56f, sf * 1.02f}, vec3{0.135f, 0.095f, 0.135f});
    }

    const float by1 = 0.70f, by2 = 4.90f;
    const float bk1 = kAt(by1), bk2 = kAt(by2);
    const float yc = by1 + (by2 - by1) * (bk1 / (bk1 + bk2));
    const float km = kAt(yc);
    for (int s = -1; s <= 1; s += 2) {
        float sf = (float)s;
        m.st = steel;
        dsTowerBeam(m, vec3{-bk1, by1, sf * (bk1 + 0.1175f)}, vec3{bk2, by2, sf * (bk2 + 0.1175f)}, 0.11f, 0.035f);
        dsTowerBeam(m, vec3{bk1, by1, sf * (bk1 + 0.1550f)}, vec3{-bk2, by2, sf * (bk2 + 0.1550f)}, 0.11f, 0.035f);
        m.st = steelW;
        m.box(vec3{-bk1, by1, sf * (bk1 + 0.140f)}, vec3{0.043f, 0.043f, 0.046f});
        m.box(vec3{bk1, by1, sf * (bk1 + 0.140f)}, vec3{0.043f, 0.043f, 0.046f});
        m.box(vec3{-bk2, by2, sf * (bk2 + 0.140f)}, vec3{0.043f, 0.043f, 0.046f});
        m.box(vec3{bk2, by2, sf * (bk2 + 0.140f)}, vec3{0.043f, 0.043f, 0.046f});
        m.st = iron;
        m.box(vec3{0.0f, yc, sf * (km + 0.136f)}, vec3{0.100f, 0.115f, 0.050f});
    }
    for (int s = -1; s <= 1; s += 2) {
        float sf = (float)s;
        m.st = steel;
        dsTowerBeam(m, vec3{sf * (bk1 + 0.1175f), by1, -bk1}, vec3{sf * (bk2 + 0.1175f), by2, bk2}, 0.035f, 0.11f);
        dsTowerBeam(m, vec3{sf * (bk1 + 0.1550f), by1, bk1}, vec3{sf * (bk2 + 0.1550f), by2, -bk2}, 0.035f, 0.11f);
        m.st = steelW;
        m.box(vec3{sf * (bk1 + 0.140f), by1, -bk1}, vec3{0.046f, 0.043f, 0.043f});
        m.box(vec3{sf * (bk1 + 0.140f), by1, bk1}, vec3{0.046f, 0.043f, 0.043f});
        m.box(vec3{sf * (bk2 + 0.140f), by2, -bk2}, vec3{0.046f, 0.043f, 0.043f});
        m.box(vec3{sf * (bk2 + 0.140f), by2, bk2}, vec3{0.046f, 0.043f, 0.043f});
        m.st = iron;
        m.box(vec3{sf * (km + 0.136f), yc, 0.0f}, vec3{0.050f, 0.115f, 0.100f});
    }

    const float yG = 3.55f, kG = kAt(yG);
    m.st = wMid;
    for (int s = -1; s <= 1; s += 2) {
        float sf = (float)s;
        dsTowerBeam(m, vec3{-kG, yG, sf * (kG + 0.13f)}, vec3{kG, yG, sf * (kG + 0.13f)}, 0.10f, 0.06f);
        dsTowerBeam(m, vec3{sf * (kG + 0.13f), yG, -kG}, vec3{sf * (kG + 0.13f), yG, kG}, 0.06f, 0.10f);
    }

    m.st = wDark;
    m.box(vec3{0.0f, 5.19f, 0.0f}, vec3{1.35f, 0.085f, 0.06f});
    for (int s = -1; s <= 1; s += 2) {
        float sf = (float)s;
        float zf = sf * kAt(5.19f);
        m.box(vec3{0.0f, 5.19f, zf}, vec3{1.35f, 0.085f, 0.06f});
        m.box(vec3{sf * 1.29f, 5.19f, 0.0f}, vec3{0.06f, 0.085f, 1.35f});
    }

    const float pitch = 2.72f / 13.0f;
    for (int i = 0; i < 13; ++i) {
        float cx = -1.36f + (i + 0.5f) * pitch;
        float hz = r.r(1.31f, 1.36f);
        float cy = 5.30f + r.r(-0.006f, 0.003f);
        float cz = r.r(-0.015f, 0.015f);
        float yaw = r.r(-0.02f, 0.02f);
        float pick = r.r(0.0f, 1.0f);
        if (pick < 0.30f) m.st = wMid;
        else if (pick < 0.55f) m.st = wGray;
        else if (pick < 0.78f) m.st = wDark;
        else m.st = wPost;
        m.X = X0 * mTrans(vec3{cx, cy, cz}) * mQuat(qaxis(up, yaw));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.092f, 0.03f, hz});
    }
    m.X = X0;

    const float R = 1.29f;
    const float rpBot = 5.29f, rpTop = 6.34f;
    auto railPost = [&](float x, float z) {
        m.box(vec3{x, 0.5f * (rpBot + rpTop), z}, vec3{0.04f, 0.5f * (rpTop - rpBot), 0.04f});
    };
    m.st = wMid;
    railPost(-R, -R); railPost(-R, R); railPost(R, -R); railPost(R, R);
    for (int s = -1; s <= 1; s += 2) {
        float sf = (float)s;
        railPost(sf * 0.43f, -R);
        railPost(sf * 0.43f, R);
        railPost(R, sf * 0.43f);
        railPost(-R, sf * 0.46f);
    }
    for (int s = -1; s <= 1; s += 2) {
        float sf = (float)s;
        float z = sf * R;
        dsTowerBeam(m, vec3{-R, 6.25f, z}, vec3{R, 6.25f, z}, 0.07f, 0.07f);
        dsTowerBeam(m, vec3{-R, 5.80f, z}, vec3{R, 5.80f, z}, 0.054f, 0.05f);
    }
    dsTowerBeam(m, vec3{R, 6.25f, -R}, vec3{R, 6.25f, R}, 0.07f, 0.07f);
    dsTowerBeam(m, vec3{R, 5.80f, -R}, vec3{R, 5.80f, R}, 0.05f, 0.054f);
    for (int s = -1; s <= 1; s += 2) {
        float z0 = (s < 0) ? -R : 0.46f;
        float z1 = (s < 0) ? -0.46f : R;
        dsTowerBeam(m, vec3{-R, 6.25f, z0}, vec3{-R, 6.25f, z1}, 0.07f, 0.07f);
        dsTowerBeam(m, vec3{-R, 5.80f, z0}, vec3{-R, 5.80f, z1}, 0.05f, 0.054f);
    }

    auto lx = [](float y) -> float {
        return -1.84f + 0.48f * y / 6.20f;
    };
    m.st = wDark;
    for (int s = -1; s <= 1; s += 2) {
        float z = (float)s * 0.30f;
        dsTowerBeam(m, vec3{-1.84f, 0.0f, z}, vec3{-1.36f, 6.20f, z}, 0.085f, 0.08f);
    }
    const int nR = 15;
    for (int i = 0; i < nR; ++i) {
        float y = 0.38f + i * (5.12f - 0.38f) / (float)(nR - 1);
        float x = lx(y);
        m.st = r.chance(0.22f) ? rust : steelW;
        m.cyl(vec3{x, y, -0.30f}, vec3{x, y, 0.30f}, 0.021f, 0.021f, 6, true);
    }
    m.st = steel;
    for (int s = -1; s <= 1; s += 2) {
        float z = (float)s * 0.30f;
        m.box(vec3{-1.39f, 5.28f, z}, vec3{0.10f, 0.05f, 0.036f});
    }

    m.st = wPost;
    for (int ix = 0; ix < 2; ++ix) {
        for (int iz = 0; iz < 2; ++iz) {
            float sx = ix ? 1.0f : -1.0f;
            float sz = iz ? 1.0f : -1.0f;
            float x = sx * 1.02f, z = sz * 1.02f;
            float bot = 6.48f;
            float top = roofY(x) - 0.216f + 0.025f;
            m.box(vec3{x, 0.5f * (bot + top), z}, vec3{0.07f, 0.5f * (top - bot), 0.07f});
        }
    }
    m.st = wDark;
    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            float fx = (float)sx, fz = (float)sz;
            dsTowerBeam(m, vec3{fx * 1.29f, 6.20f, fz * 1.29f}, vec3{fx * 1.02f, 6.86f, fz * 1.02f}, 0.06f, 0.06f);
        }
    }
    m.st = wMid;
    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            float fx = (float)sx, fz = (float)sz;
            vec3 a{fx * 1.02f, 6.82f, fz * 1.10f};
            vec3 b{fx * 0.48f, roofY(fx * 0.48f) - 0.216f + 0.012f, fz * 1.10f};
            dsTowerBeam(m, a, b, 0.07f, 0.07f);
        }
    }
    m.st = wDark;
    for (int s = -1; s <= 1; s += 2) {
        float z = (float)s * 1.02f;
        dsTowerBeam(m, vec3{-1.58f, roofY(-1.58f) - 0.171f, z}, vec3{1.58f, roofY(1.58f) - 0.171f, z}, 0.09f, 0.10f);
    }
    m.st = wMid;
    const float px[4] = {-1.20f, -0.40f, 0.40f, 1.20f};
    for (int i = 0; i < 4; ++i) {
        float x = px[i];
        vec3 a{x - 0.05f, roofY(x - 0.05f) - 0.076f, -1.60f};
        vec3 b{x + 0.05f, roofY(x + 0.05f) - 0.076f, 1.60f};
        dsTowerBeam(m, a, b, 0.10f, 0.10f);
    }

    const int cols = 72;
    const float z0r = -1.62f, z1r = 1.62f;
    const float dz = (z1r - z0r) / (float)cols;
    const float amp = 0.026f;
    const float xa = -1.65f, xb = 1.65f;
    for (int i = 0; i < cols; ++i) {
        float za = z0r + i * dz;
        float zb = za + dz;
        float oa = (i & 1) ? -amp : amp;
        float ob = (i & 1) ? amp : -amp;
        if ((i & 1) == 0) {
            float q = r.r(0.0f, 1.0f);
            if (q < 0.16f) m.st = roofRust;
            else if (q < 0.48f) m.st = zinc2;
            else m.st = zinc;
        }
        vec3 qa{xa, roofY(xa) + oa, za};
        vec3 qb{xa, roofY(xa) + ob, zb};
        vec3 qc{xb, roofY(xb) + ob, zb};
        vec3 qd{xb, roofY(xb) + oa, za};
        m.quad(qa, qb, qc, qd);
        m.quad(qd, qc, qb, qa);
    }

    float kb0 = kAt(4.50f);
    vec3 p0{kb0, 4.50f, kb0};
    vec3 p1{2.02f, 4.92f, 1.72f};
    vec3 bd = norm(p1 - p0);
    m.st = wMid;
    dsTowerBeam(m, p0, p1, 0.17f, 0.17f);
    m.st = steel;
    vec3 rp = p0 + bd * 0.30f;
    dsTowerBeam(m, rp - bd * 0.035f, rp + bd * 0.04f, 0.20f, 0.20f);
    vec3 sd1 = norm(bd + vec3{0.30f, 0.32f, -0.18f});
    vec3 sd2 = norm(bd + vec3{-0.22f, 0.40f, 0.28f});
    vec3 sd3 = norm(bd + vec3{0.18f, -0.34f, 0.36f});
    m.st = wFresh;
    dsTowerBeam(m, p1 - bd * 0.16f, p1 + sd1 * 0.30f, 0.075f, 0.085f);
    dsTowerBeam(m, p1 - bd * 0.14f, p1 + sd2 * 0.36f, 0.065f, 0.075f);
    m.st = wMid;
    dsTowerBeam(m, p1 - bd * 0.12f, p1 + sd3 * 0.24f, 0.06f, 0.065f);

    vec3 P{0.55f, 6.17f, 0.55f};
    vec3 dirL = norm(vec3{0.84f, -0.05f, -0.42f});
    vec3 sL = norm(cross(dirL, up));
    m.st = steel;
    m.cyl(vec3{P.x, 5.325f, P.z}, vec3{P.x, 5.395f, P.z}, 0.21f, 0.19f, 12, true);
    m.cyl(vec3{P.x, 5.39f, P.z}, vec3{P.x, 6.02f, P.z}, 0.058f, 0.045f, 8, true);
    dsTowerBeam(m, vec3{P.x - sL.x * 0.235f, 6.00f, P.z - sL.z * 0.235f},
                   vec3{P.x + sL.x * 0.235f, 6.00f, P.z + sL.z * 0.235f}, 0.07f, 0.07f);
    float angArm = -std::atan2(sL.z, sL.x);
    for (int s = -1; s <= 1; s += 2) {
        float sf = (float)s;
        vec3 c{P.x + sf * sL.x * 0.205f, 6.135f, P.z + sf * sL.z * 0.205f};
        rotBox(c, vec3{0.030f, 0.145f, 0.036f}, up, angArm);
    }
    m.cyl(P - sL * 0.245f, P + sL * 0.245f, 0.032f, 0.032f, 8, true);
    m.st = lampBody;
    m.cyl(P - dirL * 0.16f, P + dirL * 0.20f, 0.155f, 0.205f, 14, true);
    m.st = steel;
    m.cyl(P - dirL * 0.05f, P - dirL * 0.015f, 0.212f, 0.212f, 14, true);
    m.cyl(P - dirL * 0.215f, P - dirL * 0.15f, 0.135f, 0.155f, 12, true);
    vec3 bf = P + dirL * 0.20f;
    m.cyl(bf - dirL * 0.03f, bf + dirL * 0.016f, 0.222f, 0.222f, 16, true);
    m.st = lens;
    m.cyl(bf + dirL * 0.012f, bf + dirL * 0.030f, 0.178f, 0.178f, 16, true);
    m.st = iron;
    std::vector<vec3> cab;
    cab.push_back(P - dirL * 0.10f + vec3{0.0f, -0.165f, 0.0f});
    cab.push_back(vec3{P.x - 0.05f, 5.72f, P.z + 0.06f});
    cab.push_back(vec3{P.x, 5.52f, P.z + 0.03f});
    cab.push_back(vec3{P.x + 0.03f, 5.40f, P.z});
    m.tube(cab, 0.017f, 6);

    const float bz[4] = {-0.80f, -0.22f, 0.36f, 0.92f};
    for (int i = 0; i < 4; ++i) {
        m.st = bagFinish();
        vec3 c{1.00f + r.r(-0.015f, 0.015f), 5.43f, bz[i] + r.r(-0.02f, 0.02f)};
        bag(c, vec3{0.25f, 0.105f, 0.165f}, r.r(-0.16f, 0.16f), r.r(-0.04f, 0.04f));
    }
    const float tz[3] = {-0.51f, 0.07f, 0.65f};
    for (int i = 0; i < 3; ++i) {
        m.st = bagFinish();
        vec3 c{1.00f + r.r(-0.02f, 0.02f), 5.585f, tz[i] + r.r(-0.02f, 0.02f)};
        bag(c, vec3{0.225f, 0.10f, 0.16f}, r.r(-0.20f, 0.20f), r.r(-0.04f, 0.04f));
    }
    const float bxz[2] = {0.22f, -0.52f};
    for (int i = 0; i < 2; ++i) {
        m.st = bagFinish();
        bag(vec3{bxz[i] + r.r(-0.02f, 0.02f), 5.43f, 1.09f + r.r(-0.015f, 0.015f)},
            vec3{0.24f, 0.105f, 0.155f}, r.r(-0.22f, 0.22f), r.r(-0.03f, 0.03f));
    }
    const float bxz2[2] = {0.62f, -0.28f};
    for (int i = 0; i < 2; ++i) {
        m.st = bagFinish();
        bag(vec3{bxz2[i] + r.r(-0.02f, 0.02f), 5.43f, -1.09f + r.r(-0.015f, 0.015f)},
            vec3{0.24f, 0.105f, 0.155f}, r.r(-0.22f, 0.22f), r.r(-0.03f, 0.03f));
    }

    m.X = X0;
    m.st = st0;
}
static void dsTent(MB &m){
  if (NightMesh::append<grid_placed_dsTent>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(123);
    auto mix = [](float a, float b, float t){ return a + (b - a) * t; };
    auto quad2 = [&](vec3 a, vec3 b, vec3 c, vec3 d){
        m.quad(a, b, c, d);
        m.quad(d, c, b, a);
    };
    auto roofY = [](float x, int side, float s)->float{
        float t = clampf((x + 3.0f) / 6.0f, 0.0f, 1.0f);
        float ry = 2.60f - 0.11f * sinf(PI * t);
        float ey = 1.87f - 0.05f * sinf(PI * t);
        s = clampf(s, 0.0f, 1.0f);
        float base = ry + (ey - ry) * s;
        float env = sinf(PI * s);
        float droop = 0.055f * env * (0.65f + 0.35f * sinf(PI * t + 0.4f));
        float fold = 0.030f * env * (sinf(3.7f * x + 0.8f * (float)side) +
            0.55f * sinf(6.4f * x + 2.1f * (float)side + 1.0f) *
            (0.5f + 0.5f * sinf(1.9f * x + 0.5f)));
        float hem = 0.014f * s * s * sinf(3.3f * x + 1.7f * (float)side);
        return base - droop + fold + hem;
    };

    m.X = X0;

    // roof cloth
    m.st = S(0x636246, M_CLOTH, 0.92f);
    const int NX = 14, NS = 5;
    for(int sgn = -1; sgn <= 1; sgn += 2){
        for(int ix = 0; ix < NX; ++ix){
            float x0 = mix(-3.06f, 3.10f, (float)ix / NX);
            float x1 = mix(-3.06f, 3.10f, (float)(ix + 1) / NX);
            for(int is = 0; is < NS; ++is){
                float s0 = (float)is / NS, s1 = (float)(is + 1) / NS;
                float z0 = (float)sgn * s0 * 2.72f;
                float z1 = (float)sgn * s1 * 2.72f;
                vec3 a{x0, roofY(x0, sgn, s0), z0};
                vec3 b{x1, roofY(x1, sgn, s0), z0};
                vec3 c{x1, roofY(x1, sgn, s1), z1};
                vec3 d{x0, roofY(x0, sgn, s1), z1};
                quad2(a, b, c, d);
            }
        }
    }

    // ridge sleeve
    m.st = S(0x4E4E36, M_CLOTH, 0.90f);
    {
        std::vector<vec3> rid;
        for(int i = 0; i <= 6; ++i){
            float x = mix(-3.06f, 3.10f, (float)i / 6.0f);
            rid.push_back(vec3{x, roofY(x, 1, 0.0f) + 0.018f, 0.0f});
        }
        m.tube(rid, 0.055f, 7);
    }

    // side walls
    const float sWall = 2.5f / 2.72f;
    m.st = S(0x636246, M_CLOTH, 0.92f);
    for(int sgn = -1; sgn <= 1; sgn += 2){
        for(int iu = 0; iu < 12; ++iu){
            float u0 = (float)iu / 12.0f, u1 = (float)(iu + 1) / 12.0f;
            float x0 = mix(-3.0f, 3.0f, u0);
            float x1 = mix(-3.0f, 3.0f, u1);
            for(int iv = 0; iv < 4; ++iv){
                float v0 = (float)iv / 4.0f, v1 = (float)(iv + 1) / 4.0f;
                auto wp = [&](float x, float u, float v)->vec3{
                    float vb = sinf(PI * u) * sinf(PI * v);
                    float d = vb * (0.035f + 0.020f * sinf(6.0f * PI * u + 1.3f) +
                                    0.015f * sinf(2.0f * PI * v + 2.0f * PI * u));
                    float z = (float)sgn * (2.5f + d);
                    float topY = roofY(x, sgn, sWall);
                    return vec3{x, topY * v, z};
                };
                vec3 a = wp(x0, u0, v0), b = wp(x1, u1, v0);
                vec3 c = wp(x1, u1, v1), d = wp(x0, u0, v1);
                quad2(a, b, c, d);
            }
        }
    }

    // back wall (gable)
    {
        const int nBU = 10, nBV = 4;
        for(int iu = 0; iu < nBU; ++iu){
            float u0 = (float)iu / nBU, u1 = (float)(iu + 1) / nBU;
            float z0 = mix(-2.5f, 2.5f, u0);
            float z1 = mix(-2.5f, 2.5f, u1);
            for(int iv = 0; iv < nBV; ++iv){
                float v0 = (float)iv / nBV, v1 = (float)(iv + 1) / nBV;
                auto bp = [&](float z, float u, float v)->vec3{
                    int sd = (z >= 0.0f) ? 1 : -1;
                    float topY = roofY(-3.0f, sd, fabsf(z) / 2.72f);
                    float vb = sinf(PI * u) * sinf(PI * v);
                    float d = vb * (0.035f + 0.018f * sinf(5.0f * PI * u + 0.7f) +
                                    0.012f * sinf(2.0f * PI * v + 3.0f * PI * u));
                    return vec3{-3.0f - d, topY * v, z};
                };
                vec3 a = bp(z0, u0, v0), b = bp(z1, u1, v0);
                vec3 c = bp(z1, u1, v1), d = bp(z0, u0, v1);
                quad2(a, b, c, d);
            }
        }
    }

    // floor tarp
    m.st = S(0x434834, M_CLOTH, 0.95f);
    {
        float fy = 0.004f;
        quad2(vec3{-2.96f, fy, -2.46f}, vec3{-2.96f, fy, 2.46f},
              vec3{2.96f, fy, 2.46f}, vec3{2.96f, fy, -2.46f});
        m.st = S(0x3A3F2D, M_CLOTH, 0.95f);
        float sy = fy + 0.001f;
        quad2(vec3{-2.9f, sy, -0.82f}, vec3{-2.9f, sy, -0.76f},
              vec3{2.9f, sy, -0.76f}, vec3{2.9f, sy, -0.82f});
        quad2(vec3{-2.9f, sy, 0.76f}, vec3{-2.9f, sy, 0.82f},
              vec3{2.9f, sy, 0.82f}, vec3{2.9f, sy, 0.76f});
    }

    // rolled front flaps
    for(int sgn = -1; sgn <= 1; sgn += 2){
        float cz = (float)sgn * 2.43f;
        m.st = S(0x5A5940, M_CLOTH, 0.92f);
        m.cyl(vec3{2.90f, 0.06f, cz}, vec3{2.90f, 1.63f, cz}, 0.072f, 0.078f, 10, true);
        m.st = S(0x3D392B, M_CLOTH, 0.85f);
        m.cyl(vec3{2.90f, 0.53f, cz}, vec3{2.90f, 0.57f, cz}, 0.086f, 0.086f, 10, true);
        m.cyl(vec3{2.90f, 1.22f, cz}, vec3{2.90f, 1.26f, cz}, 0.088f, 0.088f, 10, true);
    }

    // poles and base plates
    auto addBasePlate = [&](float x, float z){
        m.st = S(0x3A3B35, M_METAL, 0.60f, 0.0f, 0.6f);
        m.box(vec3{x, 0.015f, z}, vec3{0.075f, 0.015f, 0.075f});
    };
    for(int sx = -1; sx <= 1; sx += 2){
        float px = (float)sx * 2.86f;
        addBasePlate(px, 0.0f);
        m.st = S(0x55584A, M_METAL, 0.55f, 0.0f, 0.6f);
        float top = roofY(px, 1, 0.0f) - 0.035f;
        m.cyl(vec3{px, 0.02f, 0.0f}, vec3{px, top, 0.0f}, 0.036f, 0.036f, 8, true);
    }
    const float sCorner = 2.466f / 2.72f;
    for(int sx = -1; sx <= 1; sx += 2){
        for(int sz = -1; sz <= 1; sz += 2){
            float px = (float)sx * 2.86f;
            float pz = (float)sz * 2.466f;
            addBasePlate(px, pz);
            m.st = S(0x55584A, M_METAL, 0.55f, 0.0f, 0.6f);
            float top = roofY(px, sz, sCorner) + 0.006f;
            m.cyl(vec3{px, 0.02f, pz}, vec3{px, top, pz}, 0.034f, 0.034f, 8, true);
        }
    }
    m.st = S(0x505347, M_METAL, 0.55f, 0.0f, 0.6f);
    {
        std::vector<vec3> bar;
        for(int i = 0; i <= 6; ++i){
            float x = mix(-3.0f, 3.04f, (float)i / 6.0f);
            bar.push_back(vec3{x, roofY(x, 1, 0.0f) - 0.035f, 0.0f});
        }
        m.tube(bar, 0.032f, 6);
    }

    // guy ropes with stakes
    auto addStake = [&](vec3 ground, vec3 dir)->vec3{
        vec3 d = norm(vec3{dir.x, 0.0f, dir.z});
        vec3 top = ground + d * 0.07f + vec3{0.0f, 0.18f, 0.0f};
        vec3 tip = ground - d * 0.07f + vec3{0.0f, -0.09f, 0.0f};
        m.st = S(0x3C3C39, M_METAL, 0.45f, 0.0f, 0.7f);
        m.cyl(tip, top, 0.007f, 0.018f, 6, true);
        m.box(top + vec3{0.0f, 0.006f, 0.0f}, vec3{0.034f, 0.018f, 0.034f});
        return top;
    };
    auto addGuy = [&](vec3 anchor, vec3 ground, vec3 dir){
        vec3 st = addStake(ground, dir);
        vec3 end = st + vec3{0.0f, 0.018f, 0.0f};
        m.st = S(0x9A8A68, M_CLOTH, 0.95f);
        std::vector<vec3> pts;
        for(int i = 0; i <= 5; ++i){
            float t = (float)i / 5.0f;
            vec3 p{mix(anchor.x, end.x, t),
                   mix(anchor.y, end.y, t) - 0.10f * sinf(PI * t),
                   mix(anchor.z, end.z, t)};
            pts.push_back(p);
        }
        m.tube(pts, 0.012f, 5);
    };
    for(int sx = -1; sx <= 1; sx += 2){
        float px = (float)sx * 2.86f;
        vec3 anchor{(float)sx * 2.893f, roofY(px, 1, 0.0f) - 0.18f, 0.0f};
        vec3 ground{(float)sx * 4.02f, 0.0f, 0.0f};
        addGuy(anchor, ground, vec3{(float)sx, 0.0f, 0.0f});
    }
    for(int sx = -1; sx <= 1; sx += 2){
        for(int sz = -1; sz <= 1; sz += 2){
            float ax = (float)sx * 3.02f;
            float az = (float)sz * 2.70f;
            vec3 anchor{ax, roofY(ax, sz, 2.70f / 2.72f) - 0.005f, az};
            vec3 dir{(float)sx * 0.70710678f, 0.0f, (float)sz * 0.70710678f};
            vec3 ground{ax + dir.x * 0.95f, 0.0f, az + dir.z * 0.95f};
            addGuy(anchor, ground, dir);
        }
    }

    // camo net on -Z roof slope, grid of strips
    {
        unsigned cols[4] = {0x3E4A2F, 0x544C33, 0x2B3324, 0x665A3F};
        auto netOff = [](float s)->float{
            return -0.003f + 0.060f * sinf(PI * clampf(s, 0.0f, 1.0f));
        };
        auto netP = [&](float x, float s, float extra)->vec3{
            return vec3{x, roofY(x, -1, s) + netOff(s) + extra, -s * 2.72f};
        };
        const int nLong = 9;
        for(int k = 0; k < nLong; ++k){
            float xc = -2.72f + (float)k * (5.44f / (float)(nLong - 1));
            float hw = 0.038f;
            m.st = S(cols[r.i(4)], M_CLOTH, 0.95f);
            for(int is = 0; is < 6; ++is){
                if(r.chance(0.22f)) m.st = S(cols[r.i(4)], M_CLOTH, 0.95f);
                float s0 = (float)is / 6.0f, s1 = (float)(is + 1) / 6.0f;
                vec3 a = netP(xc - hw, s0, 0.0f);
                vec3 b = netP(xc + hw, s0, 0.0f);
                vec3 c = netP(xc + hw, s1, 0.0f);
                vec3 d = netP(xc - hw, s1, 0.0f);
                quad2(a, b, c, d);
            }
        }
        const int nCross = 7, nCX = 10;
        for(int j = 0; j < nCross; ++j){
            float sj = mix(0.08f, 0.92f, (float)j / (float)(nCross - 1));
            float ds = 0.016f;
            float extra = (j % 2 == 0) ? 0.002f : -0.001f;
            m.st = S(cols[r.i(4)], M_CLOTH, 0.95f);
            for(int ix = 0; ix < nCX; ++ix){
                if(r.chance(0.20f)) m.st = S(cols[r.i(4)], M_CLOTH, 0.95f);
                float x0 = mix(-2.95f, 2.95f, (float)ix / (float)nCX);
                float x1 = mix(-2.95f, 2.95f, (float)(ix + 1) / (float)nCX);
                vec3 a = netP(x0, sj - ds, extra);
                vec3 b = netP(x0, sj + ds, extra);
                vec3 c = netP(x1, sj + ds, extra);
                vec3 d = netP(x1, sj - ds, extra);
                quad2(a, b, c, d);
            }
        }
    }

    // folding table
    m.X = X0;
    m.st = S(0x565240, M_PLAIN, 0.75f, 0.0f, 0.05f);
    m.roundBox(vec3{-1.35f, 0.775f, -0.985f}, vec3{0.36f, 0.02f, 0.435f}, 0.01f);
    m.roundBox(vec3{-1.35f, 0.775f, -0.115f}, vec3{0.36f, 0.02f, 0.435f}, 0.01f);
    m.st = S(0x3A3A35, M_METAL, 0.50f, 0.0f, 0.6f);
    m.cyl(vec3{-1.63f, 0.752f, -0.55f}, vec3{-1.07f, 0.752f, -0.55f}, 0.013f, 0.013f, 6, true);
    m.st = S(0x5A5C54, M_METAL, 0.50f, 0.0f, 0.65f);
    {
        float tz[2] = {-1.30f, 0.20f};
        for(int k = 0; k < 2; ++k){
            float z = tz[k];
            m.cyl(vec3{-1.64f, 0.755f, z}, vec3{-1.06f, 0.02f, z}, 0.016f, 0.016f, 6, true);
            m.cyl(vec3{-1.06f, 0.755f, z}, vec3{-1.64f, 0.02f, z}, 0.016f, 0.016f, 6, true);
        }
        m.cyl(vec3{-1.35f, 0.3875f, -1.30f}, vec3{-1.35f, 0.3875f, 0.20f}, 0.014f, 0.014f, 6, true);
        m.st = S(0x1F1F1D, M_RUBBER, 0.85f);
        for(int k = 0; k < 2; ++k){
            float z = tz[k];
            m.box(vec3{-1.06f, 0.01f, z}, vec3{0.026f, 0.01f, 0.026f});
            m.box(vec3{-1.64f, 0.01f, z}, vec3{0.026f, 0.01f, 0.026f});
        }
    }

    // map and markings
    auto mapUp = [&](float x0, float z0, float x1, float z1, float y){
        quad2(vec3{x0, y, z0}, vec3{x0, y, z1}, vec3{x1, y, z1}, vec3{x1, y, z0});
    };
    auto mapRot = [&](float cx, float cz, float hx, float hz, float ang, float y){
        float c = cosf(ang), s = sinf(ang);
        float ax = cx - c * hx + s * hz, az = cz - s * hx - c * hz;
        float bx = cx - c * hx - s * hz, bz = cz - s * hx + c * hz;
        float ex = cx + c * hx - s * hz, ez = cz + s * hx + c * hz;
        float dx = cx + c * hx + s * hz, dz = cz + s * hx - c * hz;
        quad2(vec3{ax, y, az}, vec3{bx, y, bz}, vec3{ex, y, ez}, vec3{dx, y, dz});
    };
    m.st = S(0xD6CCAD, M_PLAIN, 0.86f);
    mapUp(-1.62f, -1.28f, -1.08f, -0.05f, 0.7954f);

    m.st = S(0x5A7343, M_PLAIN, 0.88f);
    mapRot(-1.44f, -0.98f, 0.10f, 0.16f, 0.35f, 0.7962f);
    m.st = S(0x46613B, M_PLAIN, 0.88f);
    mapRot(-1.30f, -0.60f, 0.09f, 0.14f, -0.45f, 0.7963f);
    m.st = S(0x8B7048, M_PLAIN, 0.88f);
    mapRot(-1.47f, -0.60f, 0.075f, 0.12f, 0.60f, 0.7965f);
    m.st = S(0x526B40, M_PLAIN, 0.88f);
    mapRot(-1.28f, -1.08f, 0.085f, 0.11f, 0.20f, 0.7966f);
    m.st = S(0xA2925D, M_PLAIN, 0.88f);
    mapRot(-1.525f, -0.22f, 0.06f, 0.10f, -0.35f, 0.7964f);
    m.st = S(0x3F5837, M_PLAIN, 0.88f);
    mapRot(-1.18f, -0.85f, 0.06f, 0.085f, 0.50f, 0.7967f);

    m.st = S(0x6F7460, M_PLAIN, 0.88f);
    {
        float vx[5] = {-1.57f, -1.46f, -1.35f, -1.24f, -1.13f};
        for(int i = 0; i < 5; ++i)
            mapUp(vx[i] - 0.0015f, -1.27f, vx[i] + 0.0015f, -0.06f, 0.7972f);
        float hz[6] = {-1.18f, -0.98f, -0.78f, -0.58f, -0.38f, -0.18f};
        for(int i = 0; i < 6; ++i)
            mapUp(-1.61f, hz[i] - 0.0015f, -1.09f, hz[i] + 0.0015f, 0.7973f);
    }

    m.st = S(0x3D6F8F, M_PLAIN, 0.85f);
    mapRot(-1.47f, -1.13f, 0.035f, 0.095f, 0.30f, 0.7975f);
    mapRot(-1.42f, -0.94f, 0.038f, 0.100f, 0.55f, 0.7975f);
    mapRot(-1.35f, -0.76f, 0.040f, 0.105f, -0.35f, 0.7975f);
    mapRot(-1.30f, -0.58f, 0.038f, 0.100f, 0.25f, 0.7975f);
    mapRot(-1.24f, -0.40f, 0.038f, 0.100f, 0.40f, 0.7975f);
    mapRot(-1.19f, -0.20f, 0.035f, 0.090f, 0.15f, 0.7975f);

    m.st = S(0xA43A2B, M_PLAIN, 0.85f);
    mapRot(-1.52f, -0.85f, 0.050f, 0.010f, -0.35f, 0.7979f);
    mapRot(-1.43f, -0.73f, 0.050f, 0.010f, -0.55f, 0.7979f);
    mapRot(-1.36f, -0.60f, 0.050f, 0.010f, -0.45f, 0.7979f);
    mapRot(-1.38f, -0.45f, 0.050f, 0.010f, 1.30f, 0.7979f);
    mapRot(-1.34f, -0.30f, 0.050f, 0.010f, 0.90f, 0.7979f);
    mapRot(-1.27f, -0.17f, 0.050f, 0.010f, 1.00f, 0.7979f);

    m.st = S(0x2B2B26, M_PLAIN, 0.85f);
    mapRot(-1.46f, -1.18f, 0.018f, 0.018f, 0.78f, 0.7983f);
    mapRot(-1.35f, -0.66f, 0.015f, 0.015f, 0.78f, 0.7983f);
    mapRot(-1.41f, -0.42f, 0.016f, 0.016f, 0.78f, 0.7983f);
    mapRot(-1.20f, -0.33f, 0.014f, 0.014f, 0.78f, 0.7983f);

    // radio set
    m.X = X0;
    m.st = S(0x4B5439, M_METAL, 0.55f, 0.0f, 0.40f);
    m.roundBox(vec3{-1.32f, 0.900f, 0.13f}, vec3{0.085f, 0.105f, 0.12f}, 0.012f);
    m.st = S(0x222722, M_METAL, 0.60f, 0.0f, 0.3f);
    m.box(vec3{-1.232f, 0.905f, 0.13f}, vec3{0.006f, 0.085f, 0.10f});

    m.st = S(0x9FAF64, M_PLAIN, 0.40f, 0.7f);
    m.box(vec3{-1.223f, 0.958f, 0.13f}, vec3{0.004f, 0.026f, 0.06f});
    m.st = S(0x161A17, M_METAL, 0.70f);
    m.box(vec3{-1.225f, 0.885f, 0.13f}, vec3{0.0035f, 0.03f, 0.055f});
    m.st = S(0x6D7164, M_METAL, 0.50f, 0.0f, 0.5f);
    m.box(vec3{-1.220f, 0.865f, 0.13f}, vec3{0.002f, 0.004f, 0.047f});
    m.box(vec3{-1.220f, 0.885f, 0.13f}, vec3{0.002f, 0.004f, 0.047f});
    m.box(vec3{-1.220f, 0.905f, 0.13f}, vec3{0.002f, 0.004f, 0.047f});

    m.st = S(0x1F211D, M_RUBBER, 0.85f);
    m.cyl(vec3{-1.230f, 0.835f, 0.062f}, vec3{-1.188f, 0.835f, 0.062f}, 0.016f, 0.020f, 8, true);
    m.cyl(vec3{-1.230f, 0.835f, 0.198f}, vec3{-1.188f, 0.835f, 0.198f}, 0.016f, 0.020f, 8, true);
    m.st = S(0x9A9C8C, M_METAL, 0.45f, 0.0f, 0.5f);
    m.box(vec3{-1.215f, 0.835f, 0.13f}, vec3{0.012f, 0.006f, 0.008f});
    m.st = S(0xB23B2B, M_PLAIN, 0.40f, 1.0f);
    m.box(vec3{-1.223f, 0.935f, 0.062f}, vec3{0.004f, 0.008f, 0.008f});

    m.st = S(0x2B2D28, M_METAL, 0.40f, 0.0f, 0.6f);
    m.cyl(vec3{-1.36f, 1.002f, 0.205f}, vec3{-1.36f, 1.065f, 0.205f}, 0.020f, 0.016f, 8, true);
    m.cyl(vec3{-1.36f, 1.060f, 0.205f}, vec3{-1.372f, 1.580f, 0.212f}, 0.006f, 0.004f, 6, true);
    m.cyl(vec3{-1.372f, 1.580f, 0.212f}, vec3{-1.398f, 1.950f, 0.220f}, 0.004f, 0.002f, 6, true);
    {
        std::vector<vec3> hp;
        hp.push_back(vec3{-1.365f, 1.008f, 0.055f});
        hp.push_back(vec3{-1.365f, 1.055f, 0.055f});
        hp.push_back(vec3{-1.365f, 1.055f, 0.200f});
        hp.push_back(vec3{-1.365f, 1.008f, 0.200f});
        m.tube(hp, 0.009f, 5);
    }

    m.st = S(0x24251F, M_RUBBER, 0.85f);
    m.box(vec3{-1.315f, 0.890f, 0.268f}, vec3{0.032f, 0.068f, 0.022f});
    {
        std::vector<vec3> cd;
        cd.push_back(vec3{-1.315f, 0.825f, 0.268f});
        cd.push_back(vec3{-1.325f, 0.805f, 0.282f});
        cd.push_back(vec3{-1.360f, 0.810f, 0.262f});
        cd.push_back(vec3{-1.375f, 0.860f, 0.252f});
        m.tube(cd, 0.007f, 4);
    }

    // folding chairs
    auto buildChair = [&](vec3 base, float yaw){
        m.X = X0 * mTrans(base) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw));
        m.st = S(0x55553C, M_CLOTH, 0.93f);
        const int N = 3;
        for(int iu = 0; iu < N; ++iu){
            for(int iv = 0; iv < N; ++iv){
                float u0 = (float)iu / N, u1 = (float)(iu + 1) / N;
                float v0 = (float)iv / N, v1 = (float)(iv + 1) / N;
                auto sp = [&](float u, float v)->vec3{
                    float x = mix(-0.21f, 0.21f, u);
                    float z = mix(-0.225f, 0.225f, v);
                    float y = 0.455f - 0.032f * sinf(PI * u) * sinf(PI * v);
                    return vec3{x, y, z};
                };
                quad2(sp(u0, v0), sp(u1, v0), sp(u1, v1), sp(u0, v1));
            }
        }
        m.st = S(0x595B54, M_METAL, 0.50f, 0.0f, 0.6f);
        m.cyl(vec3{0.21f, 0.445f, -0.225f}, vec3{0.21f, 0.445f, 0.225f}, 0.014f, 0.014f, 6, true);
        m.cyl(vec3{-0.21f, 0.445f, -0.225f}, vec3{-0.21f, 0.445f, 0.225f}, 0.014f, 0.014f, 6, true);
        m.cyl(vec3{-0.21f, 0.445f, -0.225f}, vec3{0.21f, 0.445f, -0.225f}, 0.014f, 0.014f, 6, true);
        m.cyl(vec3{-0.21f, 0.445f, 0.225f}, vec3{0.21f, 0.445f, 0.225f}, 0.014f, 0.014f, 6, true);
        for(int sgn = -1; sgn <= 1; sgn += 2){
            float z = (float)sgn * 0.212f;
            m.cyl(vec3{0.205f, 0.020f, z}, vec3{-0.210f, 0.445f, z}, 0.013f, 0.013f, 6, true);
            m.cyl(vec3{-0.205f, 0.020f, z}, vec3{0.210f, 0.445f, z}, 0.013f, 0.013f, 6, true);
            m.cyl(vec3{-0.210f, 0.445f, z}, vec3{-0.295f, 0.875f, z}, 0.014f, 0.014f, 6, true);
        }
        m.cyl(vec3{0.0f, 0.230f, -0.212f}, vec3{0.0f, 0.230f, 0.212f}, 0.011f, 0.011f, 6, true);
        m.st = S(0x1F1F1D, M_RUBBER, 0.85f);
        for(int sgn = -1; sgn <= 1; sgn += 2){
            float z = (float)sgn * 0.212f;
            m.box(vec3{0.205f, 0.01f, z}, vec3{0.024f, 0.01f, 0.02f});
            m.box(vec3{-0.205f, 0.01f, z}, vec3{0.024f, 0.01f, 0.02f});
        }
        m.st = S(0x55553C, M_CLOTH, 0.93f);
        const int BZ = 3, BY = 2;
        for(int iu = 0; iu < BZ; ++iu){
            for(int iv = 0; iv < BY; ++iv){
                float u0 = (float)iu / BZ, u1 = (float)(iu + 1) / BZ;
                float v0 = (float)iv / BY, v1 = (float)(iv + 1) / BY;
                auto bkp = [&](float u, float v)->vec3{
                    float z = mix(-0.21f, 0.21f, u);
                    float y = mix(0.59f, 0.855f, v);
                    float xb = -0.21f - 0.085f * (y - 0.445f) / (0.875f - 0.445f);
                    float x = xb - 0.020f * sinf(PI * u) * sinf(PI * v);
                    return vec3{x, y, z};
                };
                quad2(bkp(u0, v0), bkp(u1, v0), bkp(u1, v1), bkp(u0, v1));
            }
        }
        m.X = X0;
    };
    buildChair(vec3{-2.28f, 0.0f, -0.55f}, 0.0f);
    buildChair(vec3{-0.42f, 0.0f, -0.55f}, PI);

    // stacked ammo crates
    auto buildCrate = [&](vec3 base, float yaw){
        m.X = X0 * mTrans(base) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw));
        m.st = S(0x495233, M_PLAIN, 0.74f, 0.0f, 0.12f);
        m.roundBox(vec3{0.0f, 0.125f, 0.0f}, vec3{0.31f, 0.125f, 0.18f}, 0.012f);
        m.st = S(0x505838, M_PLAIN, 0.72f, 0.0f, 0.12f);
        m.box(vec3{0.0f, 0.255f, 0.0f}, vec3{0.318f, 0.022f, 0.188f});

        m.st = S(0x2F2E29, M_METAL, 0.60f, 0.0f, 0.55f);
        for(int sx = -1; sx <= 1; sx += 2){
            for(int sz = -1; sz <= 1; sz += 2){
                m.box(vec3{(float)sx * 0.304f, 0.13f, (float)sz * 0.174f},
                      vec3{0.018f, 0.105f, 0.018f});
            }
        }
        m.box(vec3{0.318f, 0.235f, 0.10f}, vec3{0.012f, 0.042f, 0.026f});
        m.box(vec3{0.318f, 0.235f, -0.10f}, vec3{0.012f, 0.042f, 0.026f});
        m.box(vec3{-0.318f, 0.245f, 0.10f}, vec3{0.012f, 0.022f, 0.045f});
        m.box(vec3{-0.318f, 0.245f, -0.10f}, vec3{0.012f, 0.022f, 0.045f});

        for(int sz = -1; sz <= 1; sz += 2){
            float s = (float)sz;
            std::vector<vec3> h;
            h.push_back(vec3{-0.095f, 0.165f, s * 0.175f});
            h.push_back(vec3{-0.072f, 0.215f, s * 0.230f});
            h.push_back(vec3{0.072f, 0.215f, s * 0.230f});
            h.push_back(vec3{0.095f, 0.165f, s * 0.175f});
            m.tube(h, 0.011f, 5);
        }

        m.st = S(0xC4A63C, M_PLAIN, 0.80f);
        m.box(vec3{0.312f, 0.085f, 0.0f}, vec3{0.0025f, 0.018f, 0.095f});
        m.st = S(0xD1CCB4, M_PLAIN, 0.85f);
        m.box(vec3{0.312f, 0.155f, -0.05f}, vec3{0.0025f, 0.011f, 0.04f});
        m.box(vec3{0.312f, 0.155f, 0.045f}, vec3{0.0025f, 0.011f, 0.04f});
        m.st = S(0x70432B, M_PLAIN, 0.92f, 0.0f, 0.15f);
        m.box(vec3{0.12f, 0.055f, 0.181f}, vec3{0.07f, 0.025f, 0.002f});
        m.box(vec3{0.311f, 0.06f, -0.12f}, vec3{0.002f, 0.03f, 0.055f});
        m.X = X0;
    };
    buildCrate(vec3{-2.24f, 0.0f, 1.58f}, 0.0f);
    buildCrate(vec3{-2.24f, 0.0f, 1.94f}, 0.0f);
    buildCrate(vec3{-2.24f, 0.277f, 1.76f}, r.r(0.07f, 0.13f));

    // fuel barrels
    auto buildBarrel = [&](float bx, float bz, bool red, bool band){
        auto setBody = [&](){
            if(red) m.st = S(0x743C2C, M_METAL, 0.68f, 0.0f, 0.40f);
            else m.st = S(0x4C5538, M_METAL, 0.62f, 0.0f, 0.45f);
        };
        setBody();
        m.cyl(vec3{bx + 0.004f, 0.0f, bz - 0.003f}, vec3{bx + 0.004f, 0.34f, bz - 0.003f},
              0.286f, 0.283f, 14, true);
        m.cyl(vec3{bx - 0.004f, 0.32f, bz + 0.002f}, vec3{bx - 0.004f, 0.60f, bz + 0.002f},
              0.276f, 0.279f, 14, true);
        m.cyl(vec3{bx + 0.002f, 0.58f, bz - 0.001f}, vec3{bx + 0.002f, 0.86f, bz - 0.001f},
              0.282f, 0.286f, 14, true);
        m.cyl(vec3{bx, 0.0f, bz}, vec3{bx, 0.035f, bz}, 0.294f, 0.294f, 12, true);
        m.cyl(vec3{bx, 0.305f, bz}, vec3{bx, 0.350f, bz}, 0.294f, 0.294f, 12, true);
        m.cyl(vec3{bx, 0.575f, bz}, vec3{bx, 0.620f, bz}, 0.294f, 0.294f, 12, true);
        m.cyl(vec3{bx, 0.842f, bz}, vec3{bx, 0.884f, bz}, 0.293f, 0.293f, 14, true);
        m.cyl(vec3{bx, 0.862f, bz}, vec3{bx, 0.876f, bz}, 0.266f, 0.266f, 14, true);
        if(band){
            m.st = S(0x9C8C3E, M_PLAIN, 0.80f, 0.0f, 0.10f);
            m.cyl(vec3{bx, 0.70f, bz}, vec3{bx, 0.76f, bz}, 0.289f, 0.289f, 14, true);
        }
        m.st = S(0x262623, M_METAL, 0.50f, 0.0f, 0.60f);
        m.cyl(vec3{bx + 0.11f, 0.874f, bz + 0.05f}, vec3{bx + 0.11f, 0.896f, bz + 0.05f},
              0.030f, 0.030f, 8, true);
        m.cyl(vec3{bx - 0.10f, 0.874f, bz - 0.06f}, vec3{bx - 0.10f, 0.896f, bz - 0.06f},
              0.024f, 0.024f, 8, true);

        auto rustP = [&](float ang, float y0, float y1, float halfAng, float rad){
            m.st = S(0x71452C, M_PLAIN, 0.92f, 0.0f, 0.15f);
            for(int iu = 0; iu < 2; ++iu){
                for(int iv = 0; iv < 2; ++iv){
                    float a0 = ang - halfAng + 2.0f * halfAng * ((float)iu / 2.0f);
                    float a1 = ang - halfAng + 2.0f * halfAng * ((float)(iu + 1) / 2.0f);
                    float ya = y0 + (y1 - y0) * ((float)iv / 2.0f);
                    float yb = y0 + (y1 - y0) * ((float)(iv + 1) / 2.0f);
                    vec3 p00{bx + rad * cosf(a0), ya, bz + rad * sinf(a0)};
                    vec3 p10{bx + rad * cosf(a1), ya, bz + rad * sinf(a1)};
                    vec3 p11{bx + rad * cosf(a1), yb, bz + rad * sinf(a1)};
                    vec3 p01{bx + rad * cosf(a0), yb, bz + rad * sinf(a0)};
                    quad2(p00, p10, p11, p01);
                }
            }
        };
        rustP(r.r(0.0f, TAU), 0.07f, 0.24f, 0.20f, 0.293f);
        rustP(r.r(0.0f, TAU), 0.38f, 0.54f, 0.22f, 0.285f);
        rustP(r.r(0.0f, TAU), 0.66f, 0.80f, 0.16f, 0.291f);
    };
    buildBarrel(-2.47f, -1.88f, false, true);
    buildBarrel(-2.47f, -1.30f, true, false);

    m.X = X0;
}
static void dsHeli(MB &m) {
  if (NightMesh::append<grid_placed_dsHeli>(m, 123u)) return;
    const mat4 X0 = m.X;
    const float D = PI / 180.f;
    auto V = [](float x, float y, float z) -> vec3 {
        vec3 v;
        v.x = x; v.y = y; v.z = z;
        return v;
    };
    const float roll = 25.f * D, pitch = -5.f * D;
    const mat4 HX = X0 * mTrans(V(0.f, 1.44f, 0.f))
                  * mQuat(qaxis(V(0.f, 0.f, 1.f), pitch))
                  * mQuat(qaxis(V(1.f, 0.f, 0.f), roll));

    Rng r(4711);

    const Finish fOlive0   = S(0x4f5a34, M_CARPAINT, 0.60f, 0.f, 0.22f);
    const Finish fOlive1   = S(0x46502e, M_CARPAINT, 0.68f, 0.f, 0.16f);
    const Finish fOliveD   = S(0x394026, M_CARPAINT, 0.76f, 0.f, 0.10f);
    const Finish fSoot     = S(0x161513, M_PLAIN,   0.97f, 0.f, 0.05f);
    const Finish fScorch   = S(0x27241f, M_PLAIN,   0.90f, 0.f, 0.08f);
    const Finish fRust     = S(0x6c3c1e, M_METAL,   0.88f, 0.f, 0.25f);
    const Finish fRustD    = S(0x4a2917, M_METAL,   0.94f, 0.f, 0.18f);
    const Finish fSteel    = S(0x777a76, M_METAL,   0.42f, 0.f, 0.85f);
    const Finish fDark     = S(0x2b2d2c, M_METAL,   0.58f, 0.f, 0.70f);
    const Finish fDarker   = S(0x1c1d1c, M_METAL,   0.72f, 0.f, 0.55f);
    const Finish fRubber   = S(0x121212, M_RUBBER,  0.95f, 0.f, 0.00f);
    const Finish fGlass    = S(0x9db4b8, M_PLAIN,   0.10f, 0.f, 0.25f);
    const Finish fInterior = S(0x1d2018, M_PLAIN,   0.94f, 0.f, 0.00f);
    const Finish fCloth    = S(0x5f5b42, M_CLOTH,   0.96f, 0.f, 0.00f);
    const Finish fClothD   = S(0x474533, M_CLOTH,   0.97f, 0.f, 0.00f);
    const Finish fBlade    = S(0x34362f, M_METAL,   0.55f, 0.f, 0.35f);
    const Finish fYellow   = S(0xbe9b2a, M_CARPAINT,0.58f, 0.f, 0.10f);
    const Finish fTank     = S(0x5c633c, M_CARPAINT,0.66f, 0.f, 0.15f);
    const Finish fDirt     = S(0x44392a, M_STONE,   0.98f, 0.f, 0.00f);

    auto quad2 = [&](vec3 a, vec3 b, vec3 c, vec3 d) {
        m.quad(a, b, c, d);
        m.quad(d, c, b, a);
    };
    auto slab = [&](vec3 a, vec3 b, vec3 c, vec3 d, vec3 off) {
        vec3 h = off * 0.5f;
        vec3 a0 = a - h, b0 = b - h, c0 = c - h, d0 = d - h;
        vec3 a1 = a + h, b1 = b + h, c1 = c + h, d1 = d + h;
        m.quad(a1, b1, c1, d1);
        m.quad(d0, c0, b0, a0);
        m.quad(a1, a0, b0, b1);
        m.quad(b1, b0, c0, c1);
        m.quad(c1, c0, d0, d1);
        m.quad(d1, d0, a0, a1);
    };
    auto pickOlive = [&]() -> Finish {
        float q = r.r(0.f, 1.f);
        if (q < 0.45f) return fOlive0;
        if (q < 0.82f) return fOlive1;
        return fOliveD;
    };
    auto ring = [&](float x, float w, float h, float cy, float j) {
        std::vector<vec3> v;
        v.reserve(10);
        float d0 = r.r(-j, j), d1 = r.r(-j, j), d2 = r.r(-j, j), d3 = r.r(-j, j);
        float d4 = r.r(-j, j), d5 = r.r(-j, j), d6 = r.r(-j, j), d7 = r.r(-j, j);
        v.push_back(V(x, cy - 0.55f * h,  w + d0));
        v.push_back(V(x, cy - 0.10f * h + d1 * 0.5f,  w + d1 * 0.4f));
        v.push_back(V(x, cy + 0.38f * h,  w + d2));
        v.push_back(V(x, cy + h + d3 * 0.6f,  0.58f * w + d3 * 0.2f));
        v.push_back(V(x, cy + h + d4 * 0.6f, -0.58f * w + d4 * 0.2f));
        v.push_back(V(x, cy + 0.38f * h, -w + d5));
        v.push_back(V(x, cy - 0.10f * h + d6 * 0.5f, -w + d6 * 0.4f));
        v.push_back(V(x, cy - 0.55f * h, -w + d7));
        v.push_back(V(x, cy - h + j * 0.2f, -0.62f * w));
        v.push_back(V(x, cy - h + j * 0.2f,  0.62f * w));
        return v;
    };

    // ---------------- main cabin ----------------
    m.X = HX;
    {
        const std::vector<float> xs = {-2.50f, -1.90f, -1.00f, -0.55f, 0.05f, 0.65f, 1.30f, 1.90f, 2.45f};
        const std::vector<float> ws = {0.98f, 1.10f, 1.18f, 1.19f, 1.20f, 1.19f, 1.16f, 1.11f, 1.04f};
        const std::vector<float> hs = {0.92f, 1.04f, 1.12f, 1.13f, 1.15f, 1.14f, 1.10f, 1.05f, 0.97f};
        const std::vector<float> cs = {0.04f, 0.00f, 0.00f, 0.01f, 0.02f, 0.00f, -0.01f, -0.03f, -0.05f};
        const std::vector<float> js = {0.03f, 0.04f, 0.06f, 0.05f, 0.03f, 0.04f, 0.05f, 0.06f, 0.03f};
        std::vector<std::vector<vec3>> rings;
        for (int i = 0; i < (int)xs.size(); ++i)
            rings.push_back(ring(xs[i], ws[i], hs[i], cs[i], js[i]));
        for (int i = 0; i < (int)xs.size() - 1; ++i) {
            bool doorSpan = (i == 3 || i == 4);
            for (int k = 0; k < 10; ++k) {
                if (doorSpan && (k == 0 || k == 1)) continue;
                vec3 a = rings[i][k], b = rings[i + 1][k];
                vec3 c = rings[i + 1][(k + 1) % 10], d = rings[i][(k + 1) % 10];
                Finish f = pickOlive();
                float mx = 0.5f * (xs[i] + xs[i + 1]);
                if (mx > 1.2f && (k >= 1 && k <= 4) && r.chance(0.55f)) f = fSoot;
                if (mx > 2.0f && (k == 3 || k == 2 || k == 4) && r.chance(0.6f)) f = fScorch;
                if (k >= 6 && k != 8 && r.chance(0.18f)) f = fRust;
                if (k == 9 && r.chance(0.22f)) f = fRustD;
                if (mx < -0.6f && r.chance(0.20f)) f = fOliveD;
                m.st = f;
                m.quad(a, b, c, d);
            }
        }
        // rear bulkhead
        m.st = fInterior;
        for (int k = 1; k < 8; ++k) m.quad(rings[0][k], rings[0][k + 1], V(-2.45f, 0.02f, 0.f), V(-2.45f, 0.02f, 0.f));
        // cabin floor and inner wall (visible through door)
        m.st = fInterior;
        m.quad(V(-2.2f, -0.62f, -0.95f), V(2.2f, -0.62f, -0.95f), V(2.2f, -0.62f, 0.95f), V(-2.2f, -0.62f, 0.95f));
        m.quad(V(-2.2f, -0.62f, -0.98f), V(-2.2f, 0.62f, -0.98f), V(2.2f, 0.62f, -0.98f), V(2.2f, -0.62f, -0.98f));
        // floor ribs
        m.st = fDark;
        for (int i = 0; i < 7; ++i) {
            float x = -1.8f + i * 0.6f;
            m.box(V(x, -0.66f, 0.f), V(0.035f, 0.045f, 0.92f));
        }
        // door sill and rails
        m.st = fDark;
        m.box(V(0.05f, -0.58f, 1.19f), V(0.62f, 0.045f, 0.055f));
        m.cyl(V(-0.35f, 0.47f, 1.235f), V(0.82f, 0.47f, 1.235f), 0.035f, 0.035f, 8, true);
        m.cyl(V(-0.55f, 0.62f, 1.17f), V(1.0f, 0.62f, 1.17f), 0.028f, 0.028f, 8, true);
        // door frame posts and crushed edges
        m.st = fOliveD;
        m.box(V(-0.57f, -0.06f, 1.19f), V(0.045f, 0.50f, 0.05f));
        m.box(V(0.67f, -0.06f, 1.19f), V(0.045f, 0.50f, 0.05f));
        m.box(V(0.05f, 0.46f, 1.17f), V(0.62f, 0.04f, 0.05f));
        // sliding door hanging open
        {
            m.X = HX * mTrans(V(0.66f, -0.06f, 1.25f)) * mQuat(qaxis(V(0.f, 1.f, 0.f), 68.f * D))
                  * mQuat(qaxis(V(1.f, 0.f, 0.f), -9.f * D)) * mQuat(qaxis(V(0.f, 0.f, 1.f), 6.f * D));
            m.st = fOlive1;
            m.box(V(-0.55f, 0.0f, 0.0f), V(0.55f, 0.46f, 0.03f));
            m.st = fOliveD;
            m.box(V(-0.55f, 0.38f, 0.0f), V(0.55f, 0.06f, 0.045f));
            m.box(V(-0.55f, -0.38f, 0.0f), V(0.55f, 0.06f, 0.045f));
            m.box(V(-1.04f, 0.0f, 0.0f), V(0.05f, 0.44f, 0.045f));
            m.box(V(-0.08f, 0.0f, 0.0f), V(0.05f, 0.44f, 0.045f));
            m.st = fSoot;
            quad2(V(-0.92f, -0.27f, 0.045f), V(-0.22f, -0.27f, 0.045f), V(-0.22f, 0.29f, 0.045f), V(-0.92f, 0.29f, 0.045f));
            m.st = fGlass;
            quad2(V(-0.88f, -0.23f, 0.055f), V(-0.26f, -0.23f, 0.055f), V(-0.26f, 0.25f, 0.055f), V(-0.88f, 0.25f, 0.055f));
            m.st = fBlade;
            m.box(V(-0.85f, -0.05f, 0.07f), V(0.10f, 0.025f, 0.025f));
            m.st = fRust;
            slab(V(-1.09f, -0.46f, 0.f), V(-0.02f, -0.47f, 0.f), V(-0.03f, -0.38f, 0.f), V(-1.10f, -0.36f, 0.f), V(0.f, 0.f, 0.075f));
        }
        // interior seats
        m.X = HX;
        auto seat = [&](float x, float z, float rot, bool torn) {
            m.X = HX * mTrans(V(x, -0.40f, z)) * mQuat(qaxis(V(0.f, 1.f, 0.f), rot)) * mQuat(qaxis(V(0.f, 0.f, 1.f), torn ? 11.f * D : 0.f));
            m.st = fCloth;
            m.box(V(0.f, 0.05f, 0.f), V(0.24f, 0.05f, 0.21f));
            m.st = fClothD;
            m.box(V(-0.255f, 0.32f, 0.f), V(0.035f, 0.27f, 0.21f));
            m.st = fDark;
            m.box(V(0.f, -0.06f, 0.f), V(0.20f, 0.03f, 0.03f));
            m.cyl(V(-0.18f, -0.28f, -0.16f), V(-0.18f, 0.0f, -0.16f), 0.018f, 0.018f, 6, false);
            m.cyl(V(0.18f, -0.28f, -0.16f), V(0.18f, 0.0f, -0.16f), 0.018f, 0.018f, 6, false);
            m.cyl(V(-0.18f, -0.28f, 0.16f), V(-0.18f, 0.0f, 0.16f), 0.018f, 0.018f, 6, false);
            m.cyl(V(0.18f, -0.28f, 0.16f), V(0.18f, 0.0f, 0.16f), 0.018f, 0.018f, 6, false);
            if (torn) {
                m.st = fRust;
                slab(V(-0.30f, 0.05f, -0.19f), V(-0.02f, 0.05f, -0.19f), V(0.10f, 0.12f, -0.33f), V(-0.18f, 0.10f, -0.38f), V(0.f, 0.035f, 0.f));
            }
        };
        seat(-1.45f, -0.66f, 4.f, false);
        seat(-0.55f, -0.68f, -3.f, false);
        seat(0.45f, -0.65f, 7.f, true);
        seat(1.35f, -0.63f, -6.f, false);
        // dangling seat belt
        m.st = fClothD;
        m.tube(std::vector<vec3>{V(0.30f, 0.32f, -0.60f), V(0.46f, 0.08f, -0.48f), V(0.55f, -0.24f, -0.35f), V(0.48f, -0.44f, -0.20f)}, 0.021f, 5);
    }

    // ---------------- nose / broken cockpit ----------------
    {
        const mat4 NP = HX * mTrans(V(2.45f, -0.05f, 0.f)) * mQuat(qaxis(V(0.f, 0.f, 1.f), -8.f * D));
        m.X = NP;
        const std::vector<float> xs = {0.00f, 0.72f, 1.50f, 2.20f, 2.86f, 3.24f};
        const std::vector<float> ws = {1.04f, 0.97f, 0.86f, 0.74f, 0.60f, 0.44f};
        const std::vector<float> hs = {0.97f, 0.90f, 0.78f, 0.66f, 0.52f, 0.36f};
        const std::vector<float> cs = {0.00f, -0.02f, -0.08f, -0.14f, -0.20f, -0.24f};
        std::vector<std::vector<vec3>> rg;
        for (int i = 0; i < (int)xs.size(); ++i)
            rg.push_back(ring(xs[i], ws[i], hs[i], cs[i], 0.045f));
        for (int i = 0; i < (int)xs.size() - 1; ++i) {
            for (int k = 0; k < 10; ++k) {
                bool skip = false;
                if (i >= 1 && i <= 3 && k >= 1 && k <= 4) skip = true;
                if (i == 4 && k >= 1 && k <= 5) skip = true;
                if (i == 0 && (k == 2 || k == 3)) { if (r.chance(0.35f)) skip = true; }
                if (skip) continue;
                vec3 a = rg[i][k], b = rg[i + 1][k];
                vec3 c = rg[i + 1][(k + 1) % 10], d = rg[i][(k + 1) % 10];
                Finish f = pickOlive();
                if (i >= 3 && r.chance(0.45f)) f = fScorch;
                if ((k == 8 || k == 9) && r.chance(0.30f)) f = fSoot;
                if ((k == 6 || k == 7) && r.chance(0.22f)) f = fRust;
                if (i == 0 && r.chance(0.35f)) f = fSoot;
                m.st = f;
                m.quad(a, b, c, d);
            }
        }
        // dark interior fill
        m.st = fInterior;
        m.box(V(1.78f, -0.34f, -0.02f), V(0.98f, 0.34f, 0.52f));
        m.st = fSoot;
        quad2(V(1.1f, -0.12f, -0.44f), V(2.45f, -0.22f, -0.34f), V(2.42f, 0.20f, -0.32f), V(1.1f, 0.26f, -0.46f));
        // instrument panel and yoke
        m.st = fDark;
        slab(V(1.86f, 0.00f, -0.42f), V(2.24f, 0.02f, -0.38f), V(2.18f, 0.30f, -0.36f), V(1.84f, 0.31f, -0.41f), V(0.f, 0.f, 0.08f));
        m.st = fRustD;
        m.box(V(1.98f, 0.15f, -0.33f), V(0.04f, 0.10f, 0.035f));
        m.st = fSteel;
        m.tube(std::vector<vec3>{V(1.22f, -0.24f, -0.30f), V(1.40f, 0.08f, -0.26f), V(1.32f, 0.24f, -0.20f)}, 0.018f, 5);
        m.cyl(V(1.32f, 0.24f, -0.20f), V(1.32f, 0.24f, -0.02f), 0.04f, 0.04f, 7, true);
        // frame ribs around the torn canopy
        m.st = fDarker;
        m.tube(std::vector<vec3>{V(0.74f, -0.52f, 0.96f), V(0.80f, -0.16f, 1.02f), V(0.92f, 0.32f, 0.78f), V(1.02f, 0.56f, 0.18f)}, 0.045f, 6);
        m.tube(std::vector<vec3>{V(2.24f, -0.34f, 0.71f), V(2.30f, 0.02f, 0.82f), V(2.38f, 0.28f, 0.50f), V(2.44f, 0.40f, 0.05f)}, 0.04f, 6);
        m.tube(std::vector<vec3>{V(0.86f, 0.54f, 0.42f), V(1.56f, 0.78f, 0.33f), V(2.28f, 0.62f, 0.22f), V(2.78f, 0.36f, 0.16f)}, 0.038f, 6);
        m.tube(std::vector<vec3>{V(0.92f, 0.56f, -0.12f), V(1.60f, 0.80f, -0.10f), V(2.30f, 0.66f, -0.14f)}, 0.034f, 6);
        // bent windshield pillar sticking out
        m.st = fSteel;
        m.cyl(V(2.86f, 0.25f, 0.42f), V(3.28f, 0.62f, 0.78f), 0.032f, 0.026f, 7, true);
        m.st = fDarker;
        m.cyl(V(2.86f, 0.25f, -0.42f), V(3.10f, 0.54f, -0.52f), 0.03f, 0.025f, 7, true);
        // torn hull petals at cockpit opening
        m.st = fScorch;
        slab(V(1.52f, 0.58f, 0.50f), V(2.24f, 0.40f, 0.38f), V(2.38f, 0.66f, 0.24f), V(1.86f, 0.88f, 0.32f), V(0.40f, 0.02f, -0.02f));
        m.st = fOliveD;
        slab(V(0.76f, 0.72f, -0.18f), V(1.30f, 0.86f, -0.28f), V(1.48f, 0.70f, -0.44f), V(0.82f, 0.64f, -0.38f), V(0.20f, 0.04f, -0.12f));
        m.st = fRust;
        slab(V(2.55f, -0.38f, 0.48f), V(3.02f, -0.32f, 0.33f), V(3.10f, 0.06f, 0.22f), V(2.62f, 0.22f, 0.40f), V(0.12f, 0.02f, -0.34f));
        // glass shards in the cockpit frame
        m.st = fGlass;
        quad2(V(0.84f, 0.50f, 0.86f), V(1.22f, 0.70f, 0.78f), V(1.10f, 0.40f, 0.90f), V(0.88f, 0.34f, 0.96f));
        quad2(V(2.36f, 0.34f, 0.54f), V(2.72f, 0.52f, 0.42f), V(2.66f, 0.18f, 0.52f), V(2.40f, 0.10f, 0.66f));
        quad2(V(1.60f, 0.66f, 0.30f), V(2.02f, 0.80f, 0.20f), V(1.94f, 0.48f, 0.34f), V(1.62f, 0.42f, 0.44f));
        quad2(V(1.26f, 0.44f, -0.26f), V(1.62f, 0.60f, -0.32f), V(1.52f, 0.22f, -0.30f), V(1.30f, 0.16f, -0.24f));
        quad2(V(2.44f, -0.06f, 0.56f), V(2.86f, 0.12f, 0.36f), V(2.76f, -0.14f, 0.44f), V(2.50f, -0.26f, 0.56f));
        // crushed nose tip plates
        m.st = fScorch;
        slab(V(2.88f, -0.56f, 0.26f), V(3.36f, -0.44f, 0.14f), V(3.22f, -0.16f, 0.04f), V(2.90f, -0.24f, 0.18f), V(0.10f, -0.02f, 0.28f));
        m.st = fOliveD;
        slab(V(2.86f, -0.60f, -0.26f), V(3.18f, -0.50f, -0.16f), V(3.10f, -0.26f, -0.08f), V(2.90f, -0.34f, -0.18f), V(0.08f, 0.02f, -0.24f));
        // soot smear on nose
        m.st = fSoot;
        quad2(V(2.10f, -0.58f, 0.74f), V(2.80f, -0.40f, 0.56f), V(2.68f, -0.06f, 0.66f), V(2.08f, -0.24f, 0.84f));
    }

    // ---------------- engine cowling, intakes, mast ----------------
    m.X = HX;
    {
        const std::vector<float> xs = {0.62f, 1.10f, 1.62f, 2.08f, 2.36f};
        const std::vector<float> ws = {0.50f, 0.66f, 0.70f, 0.62f, 0.44f};
        const std::vector<float> hs = {0.18f, 0.30f, 0.34f, 0.28f, 0.14f};
        const std::vector<float> cs = {1.20f, 1.28f, 1.32f, 1.28f, 1.18f};
        std::vector<std::vector<vec3>> rg;
        for (int i = 0; i < (int)xs.size(); ++i)
            rg.push_back(ring(xs[i], ws[i], hs[i], cs[i], 0.025f));
        for (int i = 0; i < (int)xs.size() - 1; ++i) {
            for (int k = 0; k < 10; ++k) {
                if (k == 7 || k == 8) continue;
                vec3 a = rg[i][k], b = rg[i + 1][k];
                vec3 c = rg[i + 1][(k + 1) % 10], d = rg[i][(k + 1) % 10];
                Finish f = pickOlive();
                if ((k == 3 || k == 4 || k == 2 || k == 5) && r.chance(0.55f)) f = fSoot;
                if (i == 3 && r.chance(0.5f)) f = fScorch;
                m.st = f;
                m.quad(a, b, c, d);
            }
        }
        // intakes
        for (int s = -1; s <= 1; s += 2) {
            m.st = fSoot;
            m.cyl(V(2.02f, 1.34f, 0.40f * s), V(2.40f, 1.42f, 0.45f * s), 0.20f, 0.17f, 10, false);
            m.st = fDark;
            m.cyl(V(2.02f, 1.34f, 0.40f * s), V(2.28f, 1.39f, 0.43f * s), 0.205f, 0.19f, 10, false);
            m.st = fSoot;
            quad2(V(2.41f, 1.25f, 0.30f * s + 0.12f), V(2.41f, 1.25f, 0.30f * s - 0.12f),
                  V(2.41f, 1.55f, 0.45f * s), V(2.41f, 1.55f, 0.45f * s));
        }
        // exhausts
        for (int s = -1; s <= 1; s += 2) {
            m.st = fScorch;
            m.cyl(V(0.88f, 1.40f, 0.62f * s), V(0.56f, 1.52f, 0.86f * s), 0.115f, 0.135f, 9, false);
            m.st = fSoot;
            m.cyl(V(0.56f, 1.52f, 0.86f * s), V(0.48f, 1.55f, 0.94f * s), 0.14f, 0.15f, 9, false);
        }
        // mast and gearbox
        m.st = fDarker;
        m.cyl(V(0.35f, 1.15f, 0.f), V(0.35f, 1.62f, 0.f), 0.36f, 0.24f, 12, false);
        m.cyl(V(0.35f, 1.58f, 0.f), V(0.35f, 1.82f, 0.f), 0.16f, 0.13f, 10, false);
        m.st = fSteel;
        m.cyl(V(0.35f, 1.50f, 0.f), V(0.35f, 1.555f, 0.f), 0.44f, 0.44f, 12, true);
        m.st = fRustD;
        m.cyl(V(0.35f, 1.60f, 0.f), V(0.35f, 1.645f, 0.f), 0.30f, 0.30f, 10, true);
        m.st = fDark;
        m.ball(V(0.35f, 1.90f, 0.f), V(0.26f, 0.16f, 0.26f), 12, 7);
        m.st = fSteel;
        for (int i = 0; i < 5; ++i) {
            float a = i * TAU / 5.f + 0.33f;
            vec3 p0 = V(0.35f + std::cos(a) * 0.20f, 1.95f, std::sin(a) * 0.20f);
            vec3 p1 = V(0.35f + std::cos(a) * 0.42f, 1.93f, std::sin(a) * 0.42f);
            m.cyl(p0, p1, 0.075f, 0.06f, 8, true);
        }
    }

    // ---------------- main rotor blades ----------------
    m.X = HX;
    auto rotorBlade = [&](float az, bool full, bool bentDown, bool brokenTip) {
        m.X = HX * mTrans(V(0.35f, 1.96f, 0.f)) * mQuat(qaxis(V(0.f, 1.f, 0.f), az));
        float pos = 0.42f;
        float chord = 0.20f;
        float thick = 0.055f;
        m.st = fBlade;
        int segs = full ? (bentDown ? 5 : 4) : 2;
        for (int i = 0; i < segs; ++i) {
            float sl = full ? (bentDown ? 1.08f : 1.28f) : 0.34f;
            if (i == segs - 1) sl *= bentDown ? 0.90f : 1.0f;
            if (brokenTip && i == segs - 1) sl *= 0.45f;
            float bend = 0.f, tw = 0.f;
            if (bentDown) {
                if (i == 2) bend = 14.f * D;
                if (i == 3) bend = 28.f * D;
                if (i == 4) bend = 34.f * D;
                tw = (i >= 3) ? 9.f * D : 4.f * D;
            } else if (full) {
                if (i == 1) bend = -10.f * D;
                if (i == 2) bend = -24.f * D;
                if (i == 3) bend = 18.f * D;
                tw = (i == 1) ? -10.f * D : (i == 2 ? -16.f * D : 6.f * D);
            } else {
                bend = (i == 1) ? 9.f * D : -6.f * D;
            }
            m.X = m.X * mTrans(V(pos, 0.f, 0.f)) * mQuat(qaxis(V(0.f, 0.f, 1.f), bend))
                  * mQuat(qaxis(V(1.f, 0.f, 0.f), tw + (i % 2 ? 2.f : -2.f) * D));
            float c2 = chord * (brokenTip ? (i == segs - 1 ? 0.62f : 1.0f) : 1.0f);
            if (i == 2) c2 *= 1.18f;
            if (i == segs - 1) c2 *= 0.82f;
            float t2 = thick * (i == segs - 1 ? 0.75f : 1.0f);
            vec3 a = V(0.f, -t2 * 0.5f,  c2);
            vec3 b = V(sl, -t2 * 0.32f, c2 * 0.92f);
            vec3 c = V(sl,  t2 * 0.32f, c2 * 0.92f);
            vec3 d = V(0.f,  t2 * 0.5f,  c2);
            vec3 e = V(sl,  t2 * 0.32f, -c2 * 0.90f);
            vec3 g = V(sl, -t2 * 0.32f, -c2 * 0.90f);
            vec3 h = V(0.f, -t2 * 0.5f, -c2);
            vec3 k = V(0.f,  t2 * 0.5f, -c2);
            m.st = fBlade;
            m.quad(a, b, c, d);
            m.quad(g, h, k, e);
            m.quad(a, h, g, b);
            m.quad(d, c, e, k);
            if (i == segs - 1) {
                m.st = fYellow;
                m.quad(b, g, e, c);
            }
            if (i == 0) {
                m.st = fSteel;
                m.quad(h, a, d, k);
            }
            pos = 0.f;
            chord *= 0.955f;
        }
    };
    rotorBlade(36.f * D, true, true, false);
    rotorBlade(204.f * D, true, false, false);
    rotorBlade(101.f * D, false, false, true);
    rotorBlade(287.f * D, false, false, true);
    m.X = HX;
    m.st = fRust;
    m.ball(V(0.35f, 1.97f, 0.f), V(0.29f, 0.10f, 0.29f), 10, 6);
    m.st = fSteel;
    m.box(V(0.35f, 2.08f, 0.f), V(0.10f, 0.05f, 0.10f));

    // ---------------- tail boom (kinked) ----------------
    m.X = HX;
    {
        const std::vector<vec3> p = {
            V(-2.32f, 0.30f, 0.00f),
            V(-3.12f, 0.28f, 0.02f),
            V(-3.92f, 0.22f, 0.06f),
            V(-4.42f, 0.10f, 0.18f),
            V(-5.12f, -0.42f, 0.50f),
            V(-5.88f, -0.98f, 0.84f),
            V(-6.58f, -1.42f, 1.10f)
        };
        const std::vector<float> rad = {0.64f, 0.55f, 0.46f, 0.40f, 0.36f, 0.30f, 0.25f};
        const std::vector<Finish> mats = {fOlive0, fOliveD, fOlive1, fScorch, fRustD, fOliveD};
        for (int i = 0; i < 6; ++i) {
            m.st = mats[i];
            m.cyl(p[i], p[i + 1], rad[i], rad[i + 1], 11, i == 5);
        }
        m.st = fRust;
        m.cyl(p[3] * 0.82f + p[2] * 0.18f, p[3] * 0.70f + p[4] * 0.30f, 0.445f, 0.455f, 11, false);
        m.st = fSoot;
        m.cyl(p[3] * 0.60f + p[4] * 0.40f, p[3] * 0.48f + p[4] * 0.52f, 0.43f, 0.42f, 11, false);
        m.st = fRustD;
        m.cyl(p[1] * 0.94f + p[2] * 0.06f, p[1] * 0.88f + p[2] * 0.12f, 0.555f, 0.54f, 11, false);
        m.st = fSoot;
        m.cyl(p[5] * 0.90f + p[4] * 0.10f, p[5] * 0.76f + p[4] * 0.24f, 0.31f, 0.29f, 11, false);
        m.st = fOliveD;
        slab(p[3] + V(0.10f, 0.24f, 0.34f), p[4] + V(0.26f, 0.26f, 0.42f),
             p[4] + V(0.38f, 0.46f, 0.22f), p[3] + V(0.22f, 0.50f, 0.14f), V(0.02f, 0.26f, 0.06f));
        m.st = fScorch;
        slab(p[3] + V(-0.14f, -0.30f, -0.30f), p[4] + V(-0.30f, -0.24f, -0.36f),
             p[4] + V(-0.20f, -0.42f, -0.20f), p[3] + V(-0.06f, -0.45f, -0.16f), V(0.0f, -0.16f, 0.2f));
        m.st = fDarker;
        m.tube(std::vector<vec3>{p[1] + V(0.0f, -0.42f, -0.22f), p[2] + V(0.0f, -0.36f, -0.18f),
                                 p[3] + V(0.02f, -0.28f, -0.16f), p[4] + V(0.06f, -0.26f, -0.10f),
                                 p[5] + V(0.02f, -0.20f, -0.08f)}, 0.022f, 5);
        m.st = fRubber;
        m.tube(std::vector<vec3>{p[3] + V(0.05f, -0.38f, 0.10f), V(-4.55f, -0.95f, 0.55f),
                                 V(-4.70f, -1.34f, 0.86f), V(-4.92f, -1.68f, 1.18f),
                                 V(-5.18f, -1.78f, 1.45f)}, 0.018f, 5);
    }

    // tail fin, stabilizer, tail rotor
    m.X = HX;
    {
        m.st = fOliveD;
        vec3 A = V(-6.06f, -1.02f, 0.98f);
        vec3 B = V(-6.84f, -1.50f, 1.16f);
        vec3 C = V(-7.24f, -0.28f, 1.13f);
        vec3 Dd = V(-6.72f, -0.06f, 0.98f);
        slab(A, Dd, C, B, V(0.02f, -0.02f, 0.10f));
        m.st = fSoot;
        slab(V(-6.64f, -0.42f, 1.08f), V(-6.98f, -0.34f, 1.13f), V(-7.00f, -0.74f, 1.15f), V(-6.70f, -0.76f, 1.08f), V(0.02f, 0.f, 0.035f));
        m.st = fRust;
        slab(V(-6.32f, -1.12f, 1.01f), V(-6.72f, -1.32f, 1.10f), V(-6.82f, -1.02f, 1.11f), V(-6.42f, -0.88f, 1.02f), V(0.02f, 0.f, 0.035f));
        m.st = fOlive1;
        vec3 s0 = V(-6.02f, -0.86f, 0.88f);
        vec3 s1 = V(-6.44f, -1.02f, 0.90f);
        vec3 s2 = V(-6.34f, -0.98f, -0.12f);
        vec3 s3 = V(-5.94f, -0.82f, -0.08f);
        slab(s0, s1, s2, s3, V(0.f, 0.07f, 0.f));
        m.st = fRust;
        vec3 t0 = V(-6.08f, -0.94f, 1.36f);
        vec3 t1 = V(-6.48f, -1.12f, 1.42f);
        vec3 t2 = V(-6.36f, -0.98f, 2.02f);
        vec3 t3 = V(-5.98f, -0.86f, 1.95f);
        slab(t0, t1, t2, t3, V(0.f, 0.06f, 0.f));
        m.st = fDark;
        m.tube(std::vector<vec3>{V(-6.42f, -1.58f, 1.06f), V(-6.58f, -1.78f, 1.10f), V(-6.70f, -1.92f, 1.02f), V(-6.52f, -1.99f, 0.86f)}, 0.055f, 6);
        m.st = fRubber;
        m.ball(V(-6.52f, -1.99f, 0.86f), V(0.10f, 0.055f, 0.10f), 8, 5);
        vec3 th = V(-6.84f, -0.56f, 1.31f);
        m.st = fSteel;
        m.cyl(th + V(0.f, 0.f, -0.12f), th + V(0.f, 0.f, 0.16f), 0.13f, 0.10f, 10, true);
        m.st = fRustD;
        m.cyl(th + V(0.f, 0.f, 0.14f), th + V(0.f, 0.f, 0.24f), 0.075f, 0.06f, 8, true);
        auto tailBlade = [&](float ang, float len, float bend1, float bend2, bool snap) {
            m.X = HX * mTrans(th + V(0.f, 0.f, 0.20f)) * mQuat(qaxis(V(0.f, 0.f, 1.f), ang));
            float segLen = len * (snap ? 0.55f : 0.5f);
            for (int i = 0; i < 2; ++i) {
                m.X = m.X * mTrans(V(i == 0 ? 0.14f : segLen, 0.f, 0.f))
                      * mQuat(qaxis(V(0.f, 0.f, 1.f), i == 0 ? bend1 : bend2))
                      * mQuat(qaxis(V(1.f, 0.f, 0.f), (i == 0 ? 8.f : -10.f) * D));
                m.st = fBlade;
                float sl = segLen * (i == 1 ? (snap ? 0.55f : 0.90f) : 1.0f);
                float ch = 0.15f * (i == 1 ? 0.82f : 1.0f);
                float tk = 0.035f;
                slab(V(0.f, -tk, ch), V(sl, -tk * 0.7f, ch * 0.88f),
                     V(sl, tk * 0.7f, ch * 0.88f), V(0.f, tk, ch), V(0.f, 0.f, -2.f * ch));
                if (i == 1) {
                    m.st = fYellow;
                    slab(V(sl - 0.10f, -tk * 0.66f, ch * 0.86f), V(sl, -tk * 0.62f, ch * 0.84f),
                         V(sl, tk * 0.62f, ch * 0.84f), V(sl - 0.10f, tk * 0.66f, ch * 0.86f), V(0.f, 0.f, -2.f * ch));
                }
            }
        };
        tailBlade(205.f * D, 1.12f, -8.f * D, 28.f * D, false);
        tailBlade(85.f * D, 1.12f, 7.f * D, -12.f * D, false);
        tailBlade(325.f * D, 1.0f, -22.f * D, 55.f * D, true);
    }

    // ---------------- external tanks ----------------
    m.X = HX;
    {
        m.st = fTank;
        m.cyl(V(-1.42f, -0.52f, 1.36f), V(-0.26f, -0.57f, 1.43f), 0.25f, 0.31f, 10, true);
        m.st = fScorch;
        m.cyl(V(-0.26f, -0.57f, 1.43f), V(0.42f, -0.60f, 1.46f), 0.31f, 0.25f, 10, true);
        m.st = fOliveD;
        m.cyl(V(0.42f, -0.60f, 1.46f), V(1.30f, -0.52f, 1.36f), 0.25f, 0.20f, 10, true);
        m.st = fSoot;
        m.cyl(V(-0.30f, -0.57f, 1.43f), V(0.46f, -0.60f, 1.46f), 0.325f, 0.262f, 10, false);
        m.st = fDark;
        m.cyl(V(-1.10f, -0.54f, 1.38f), V(-1.02f, -0.54f, 1.39f), 0.275f, 0.29f, 10, true);
        m.cyl(V(0.88f, -0.55f, 1.40f), V(0.96f, -0.54f, 1.39f), 0.235f, 0.255f, 10, true);
        m.st = fSteel;
        m.box(V(-0.80f, -0.28f, 1.36f), V(0.035f, 0.12f, 0.035f));
        m.box(V(0.20f, -0.34f, 1.42f), V(0.035f, 0.12f, 0.035f));
        m.st = fTank;
        m.cyl(V(-1.36f, -0.46f, -1.34f), V(-0.10f, -0.50f, -1.40f), 0.23f, 0.30f, 10, true);
        m.st = fOliveD;
        m.cyl(V(-0.10f, -0.50f, -1.40f), V(0.62f, -0.42f, -1.42f), 0.30f, 0.24f, 10, true);
        m.st = fRustD;
        m.cyl(V(0.62f, -0.42f, -1.42f), V(1.32f, -0.22f, -1.30f), 0.24f, 0.17f, 10, true);
        m.st = fSoot;
        m.cyl(V(0.58f, -0.43f, -1.42f), V(0.74f, -0.39f, -1.41f), 0.255f, 0.235f, 10, true);
        m.st = fDark;
        m.cyl(V(-1.02f, -0.47f, -1.36f), V(-0.94f, -0.47f, -1.37f), 0.26f, 0.275f, 10, true);
    }

    // ---------------- skids ----------------
    m.X = HX;
    {
        m.st = fDark;
        m.tube(std::vector<vec3>{V(-1.62f, -1.16f, 0.94f), V(-1.10f, -1.10f, 1.08f), V(-0.20f, -1.02f, 1.20f),
                                 V(0.70f, -1.00f, 1.26f), V(1.40f, -0.98f, 1.28f), V(1.92f, -0.80f, 1.14f)}, 0.082f, 8);
        m.st = fRust;
        m.cyl(V(1.42f, -0.98f, 1.28f), V(1.88f, -0.82f, 1.15f), 0.082f, 0.070f, 8, true);
        m.st = fDark;
        m.cyl(V(-0.86f, -0.92f, 0.64f), V(-0.92f, -1.06f, 1.08f), 0.075f, 0.07f, 8, false);
        m.cyl(V(0.98f, -0.92f, 0.64f), V(1.02f, -1.00f, 1.20f), 0.075f, 0.07f, 8, false);
        m.st = fSteel;
        m.box(V(-0.86f, -0.90f, 0.60f), V(0.11f, 0.05f, 0.11f));
        m.box(V(0.98f, -0.90f, 0.60f), V(0.11f, 0.05f, 0.11f));
        m.st = fRustD;
        m.tube(std::vector<vec3>{V(1.55f, -1.00f, 1.30f), V(2.05f, -0.96f, 1.42f), V(2.35f, -0.88f, 1.62f)}, 0.075f, 7);
        m.st = fDark;
        m.tube(std::vector<vec3>{V(-2.06f, -1.82f, -1.06f), V(-1.60f, -1.96f, -1.12f), V(-0.70f, -1.94f, -1.16f),
                                 V(0.40f, -1.98f, -1.16f), V(1.36f, -2.00f, -1.12f), V(1.98f, -2.00f, -1.04f),
                                 V(2.22f, -1.88f, -0.94f)}, 0.085f, 8);
        m.st = fRust;
        m.cyl(V(1.34f, -2.00f, -1.12f), V(1.60f, -2.00f, -1.09f), 0.088f, 0.088f, 8, true);
        m.st = fSteel;
        m.box(V(0.40f, -2.055f, -1.16f), V(0.34f, 0.035f, 0.095f));
        m.box(V(-1.10f, -2.035f, -1.14f), V(0.30f, 0.035f, 0.095f));
        m.st = fDark;
        m.cyl(V(-0.82f, -0.94f, -0.66f), V(-1.12f, -1.94f, -1.14f), 0.078f, 0.07f, 8, false);
        m.cyl(V(1.00f, -0.94f, -0.66f), V(1.20f, -1.98f, -1.12f), 0.078f, 0.07f, 8, false);
        m.st = fSteel;
        m.box(V(-0.82f, -0.90f, -0.60f), V(0.11f, 0.05f, 0.11f));
        m.box(V(1.00f, -0.90f, -0.60f), V(0.11f, 0.05f, 0.11f));
        m.box(V(-1.12f, -1.94f, -1.12f), V(0.09f, 0.06f, 0.10f));
        m.box(V(1.20f, -1.98f, -1.10f), V(0.09f, 0.06f, 0.10f));
    }

    // ---------------- patches and small details on hull ----------------
    m.X = HX;
    {
        m.st = fRust;
        quad2(V(-1.62f, 0.10f, 1.225f), V(-0.92f, 0.16f, 1.215f), V(-1.02f, 0.48f, 1.175f), V(-1.68f, 0.36f, 1.18f));
        quad2(V(0.92f, -0.42f, 1.19f), V(1.56f, -0.34f, 1.16f), V(1.50f, 0.02f, 1.15f), V(0.94f, -0.08f, 1.175f));
        m.st = fSoot;
        quad2(V(0.74f, 0.52f, 1.10f), V(1.28f, 0.42f, 1.06f), V(1.34f, 0.72f, 0.94f), V(0.78f, 0.80f, 0.98f));
        quad2(V(1.86f, 0.18f, 1.02f), V(2.34f, 0.10f, 0.90f), V(2.30f, 0.44f, 0.82f), V(1.84f, 0.50f, 0.94f));
        m.st = fRustD;
        quad2(V(-2.16f, -0.22f, 1.08f), V(-1.72f, -0.16f, 1.13f), V(-1.78f, 0.24f, 1.08f), V(-2.24f, 0.12f, 1.02f));
        m.st = fSoot;
        quad2(V(0.82f, 1.40f, 0.20f), V(1.48f, 1.44f, 0.12f), V(1.52f, 1.40f, -0.20f), V(0.84f, 1.36f, -0.16f));
        quad2(V(1.62f, 1.38f, 0.34f), V(2.02f, 1.34f, 0.28f), V(2.02f, 1.32f, -0.06f), V(1.62f, 1.34f, -0.04f));
        m.st = fRust;
        quad2(V(-1.52f, -0.28f, -1.21f), V(-0.82f, -0.20f, -1.22f), V(-0.90f, 0.18f, -1.18f), V(-1.58f, 0.06f, -1.17f));
        quad2(V(0.94f, 0.06f, -1.18f), V(1.56f, 0.12f, -1.14f), V(1.50f, 0.46f, -1.08f), V(0.90f, 0.42f, -1.12f));
        m.st = fSoot;
        quad2(V(1.46f, -0.78f, -1.00f), V(2.08f, -0.62f, -0.92f), V(2.02f, -0.22f, -0.98f), V(1.42f, -0.38f, -1.06f));
        m.st = fDarker;
        m.cyl(V(-1.82f, 0.98f, -0.22f), V(-2.02f, 1.62f, -0.32f), 0.028f, 0.012f, 6, true);
        m.cyl(V(0.02f, 1.13f, 0.38f), V(0.12f, 1.70f, 0.58f), 0.026f, 0.010f, 6, true);
        m.st = fSteel;
        m.box(V(-1.82f, 0.96f, -0.22f), V(0.10f, 0.04f, 0.10f));
        m.st = fOliveD;
        slab(V(-2.02f, 0.56f, 0.95f), V(-1.56f, 0.58f, 1.01f), V(-1.54f, 0.84f, 0.93f), V(-2.00f, 0.80f, 0.88f), V(0.f, 0.f, 0.035f));
        m.st = fSteel;
        m.cyl(V(-1.98f, 0.42f, 1.075f), V(-1.52f, 0.42f, 1.115f), 0.018f, 0.018f, 6, true);
        m.st = fRustD;
        m.box(V(-1.78f, 0.02f, 1.19f), V(0.04f, 0.06f, 0.015f));
    }

    // ================= WORLD-SPACE DEBRIS =================
    m.X = X0;

    m.st = fSoot;
    quad2(V(0.4f, 0.012f, -0.4f), V(0.6f, 0.016f, 2.2f), V(4.6f, 0.014f, 2.8f), V(5.2f, 0.010f, 0.2f));
    m.st = fDirt;
    quad2(V(1.2f, 0.020f, 2.4f), V(2.0f, 0.024f, 3.6f), V(4.4f, 0.018f, 3.2f), V(3.8f, 0.015f, 1.9f));

    // broken rotor blade stuck in the ground
    {
        vec3 base = V(2.35f, -0.14f, 4.05f);
        m.X = X0 * mTrans(base) * mQuat(qaxis(V(0.f, 0.f, 1.f), 64.f * D))
              * mQuat(qaxis(V(0.f, 1.f, 0.f), -38.f * D));
        float pos = 0.f, chord = 0.52f, thick = 0.075f;
        for (int i = 0; i < 5; ++i) {
            float len = 0.94f;
            float bend = (i == 0 ? 4.f : (i == 1 ? -8.f : (i == 2 ? 16.f : (i == 3 ? 26.f : 18.f)))) * D;
            float twist = (i == 0 ? 6.f : (i == 1 ? 12.f : (i == 2 ? -10.f : -18.f))) * D;
            m.X = m.X * mTrans(V(pos, 0.f, 0.f)) * mQuat(qaxis(V(0.f, 0.f, 1.f), bend))
                  * mQuat(qaxis(V(1.f, 0.f, 0.f), twist));
            float c = chord * (1.f - 0.11f * i);
            float t = thick * (1.f - 0.12f * i);
            vec3 a = V(0.f, -t * 0.5f, c);
            vec3 b = V(len, -t * 0.32f, c * 0.94f);
            vec3 c1 = V(len, t * 0.32f, c * 0.94f);
            vec3 d = V(0.f, t * 0.5f, c);
            vec3 e = V(len, t * 0.32f, -c * 0.92f);
            vec3 g = V(len, -t * 0.32f, -c * 0.92f);
            vec3 h = V(0.f, -t * 0.5f, -c);
            vec3 k = V(0.f, t * 0.5f, -c);
            m.st = (i == 0 ? fScorch : (i == 1 ? fRustD : fBlade));
            m.quad(a, b, c1, d);
            m.quad(g, h, k, e);
            m.quad(a, h, g, b);
            m.quad(d, c1, e, k);
            if (i == 4) {
                m.st = fYellow;
                m.quad(b, g, e, c1);
                m.quad(V(len - 0.16f, -t * 0.34f, c * 0.95f), V(len, -t * 0.32f, c * 0.94f),
                       V(len, t * 0.32f, c * 0.94f), V(len - 0.16f, t * 0.34f, c * 0.95f));
            }
            if (i == 0) {
                m.st = fRust;
                m.quad(h, a, d, k);
                m.quad(a, V(-0.14f, t * 0.2f, c * 0.3f), V(-0.05f, -t * 0.3f, -c * 0.2f), h);
            }
            pos = 0.f;
            chord = c;
        }
        m.st = fDirt;
        m.ball(V(2.18f, 0.01f, 3.96f), V(0.42f, 0.12f, 0.34f), 9, 5);
        m.ball(V(2.62f, 0.00f, 4.16f), V(0.28f, 0.09f, 0.24f), 8, 5);
        m.st = fDarker;
        slab(V(2.02f, 0.06f, 3.90f), V(2.38f, 0.18f, 4.02f), V(2.44f, 0.10f, 4.34f), V(2.12f, 0.09f, 4.22f), V(0.f, 0.05f, 0.f));
    }

    // torn hull skin panels lying around
    m.st = fOlive1;
    slab(V(2.72f, 0.045f, 2.36f), V(3.66f, 0.030f, 2.20f), V(3.88f, 0.070f, 3.06f), V(2.94f, 0.055f, 3.16f), V(0.f, 0.055f, 0.f));
    m.st = fScorch;
    slab(V(2.98f, 0.060f, 3.04f), V(3.70f, 0.045f, 2.74f), V(3.92f, 0.32f, 2.96f), V(3.26f, 0.36f, 3.30f), V(0.0f, 0.05f, 0.02f));
    m.st = fRust;
    slab(V(3.62f, 0.060f, 4.22f), V(4.42f, 0.050f, 3.96f), V(4.62f, 0.24f, 4.24f), V(3.86f, 0.28f, 4.56f), V(0.02f, 0.05f, 0.02f));
    m.st = fOliveD;
    slab(V(-2.72f, 0.045f, 2.22f), V(-1.94f, 0.030f, 2.44f), V(-1.78f, 0.10f, 3.08f), V(-2.58f, 0.08f, 2.94f), V(0.f, 0.05f, 0.f));
    m.st = fRustD;
    slab(V(-1.30f, 0.045f, 3.10f), V(-0.54f, 0.035f, 2.86f), V(-0.36f, 0.14f, 3.46f), V(-1.02f, 0.16f, 3.72f), V(0.f, 0.05f, 0.f));
    m.st = fSoot;
    slab(V(-4.08f, 0.040f, 2.56f), V(-3.28f, 0.030f, 2.42f), V(-3.14f, 0.12f, 3.02f), V(-3.94f, 0.10f, 3.10f), V(0.f, 0.05f, 0.f));

    // scattered glass
    vec3 gpos[6] = {V(3.86f, 0.055f, 1.46f), V(4.24f, 0.070f, 1.80f), V(3.60f, 0.050f, 1.06f),
                    V(4.52f, 0.060f, 1.36f), V(3.02f, 0.048f, 1.62f), V(4.10f, 0.046f, 0.72f)};
    m.st = fGlass;
    for (int i = 0; i < 6; ++i) {
        vec3 p = gpos[i];
        float s = 0.14f + 0.05f * (i % 3);
        quad2(p, p + V(s, 0.01f, s * 0.35f), p + V(s * 0.45f, 0.03f + 0.02f * i, s * 0.95f), p + V(-s * 0.15f, 0.012f, s * 0.50f));
    }

    // thrown troop seat near the door
    {
        m.X = X0 * mTrans(V(0.95f, 0.10f, 2.42f)) * mQuat(qaxis(V(1.f, 0.f, 0.f), 62.f * D))
              * mQuat(qaxis(V(0.f, 1.f, 0.f), 28.f * D)) * mQuat(qaxis(V(0.f, 0.f, 1.f), 8.f * D));
        m.st = fCloth;
        m.box(V(0.f, 0.06f, 0.f), V(0.26f, 0.05f, 0.22f));
        m.st = fClothD;
        m.box(V(-0.27f, 0.36f, 0.0f), V(0.035f, 0.30f, 0.22f));
        m.st = fDark;
        m.cyl(V(-0.20f, -0.26f, -0.17f), V(-0.20f, 0.0f, -0.17f), 0.018f, 0.018f, 6, false);
        m.cyl(V(0.20f, -0.26f, -0.17f), V(0.20f, 0.0f, -0.17f), 0.018f, 0.018f, 6, false);
        m.cyl(V(-0.20f, -0.26f, 0.17f), V(-0.20f, 0.0f, 0.17f), 0.018f, 0.018f, 6, false);
        m.cyl(V(0.20f, -0.26f, 0.17f), V(0.20f, 0.0f, 0.17f), 0.018f, 0.018f, 6, false);
        m.st = fRust;
        slab(V(-0.24f, 0.22f, -0.20f), V(0.02f, 0.26f, -0.18f), V(0.12f, 0.40f, -0.34f), V(-0.16f, 0.36f, -0.38f), V(0.f, 0.03f, 0.f));
    }

    // broken skid/strut fragment and engine debris
    {
        m.st = fDark;
        m.tube(std::vector<vec3>{V(-1.10f, 0.09f, 3.06f), V(-0.52f, 0.08f, 3.44f), V(0.16f, 0.10f, 3.50f), V(0.62f, 0.24f, 3.30f)}, 0.075f, 8);
        m.st = fSteel;
        m.box(V(-1.14f, 0.08f, 3.02f), V(0.12f, 0.07f, 0.10f));
        m.st = fRust;
        m.cyl(V(0.34f, 0.08f, 3.62f), V(0.84f, 0.10f, 3.84f), 0.062f, 0.055f, 7, true);
        m.st = fScorch;
        m.tube(std::vector<vec3>{V(-0.62f, 0.10f, 4.22f), V(-0.14f, 0.16f, 4.46f), V(0.38f, 0.12f, 4.40f),
                                 V(0.66f, 0.09f, 4.06f), V(0.40f, 0.07f, 3.74f)}, 0.060f, 7);
        m.st = fDark;
        m.tube(std::vector<vec3>{V(-0.46f, 0.08f, 4.28f), V(0.04f, 0.13f, 4.36f), V(0.36f, 0.10f, 4.14f)}, 0.045f, 6);
        m.st = fRustD;
        m.tube(std::vector<vec3>{V(4.66f, 0.08f, 2.52f), V(4.96f, 0.12f, 2.14f), V(5.28f, 0.08f, 2.24f), V(5.42f, 0.06f, 2.62f)}, 0.045f, 6);
        m.st = fDarker;
        m.tube(std::vector<vec3>{V(4.74f, 0.07f, 2.64f), V(5.04f, 0.16f, 2.36f), V(5.32f, 0.07f, 2.42f)}, 0.035f, 6);
    }

    // loose fuselage chunks and soot clods
    {
        m.st = fOliveD;
        slab(V(4.86f, 0.14f, 3.24f), V(5.58f, 0.10f, 3.02f), V(5.74f, 0.34f, 3.34f), V(5.08f, 0.40f, 3.56f), V(0.02f, 0.07f, 0.02f));
        m.st = fScorch;
        slab(V(1.28f, 0.06f, 4.62f), V(2.02f, 0.05f, 4.90f), V(2.18f, 0.18f, 4.50f), V(1.50f, 0.22f, 4.30f), V(0.f, 0.06f, 0.f));
        m.st = fRust;
        slab(V(-3.42f, 0.06f, 3.92f), V(-2.72f, 0.05f, 4.14f), V(-2.58f, 0.20f, 3.74f), V(-3.26f, 0.24f, 3.54f), V(0.f, 0.06f, 0.02f));
        m.st = fOlive0;
        slab(V(5.32f, 0.05f, 1.74f), V(5.86f, 0.04f, 1.58f), V(5.98f, 0.12f, 1.94f), V(5.44f, 0.14f, 2.08f), V(0.f, 0.04f, 0.f));
        m.st = fDirt;
        m.ball(V(2.86f, 0.05f, 4.62f), V(0.26f, 0.10f, 0.20f), 8, 5);
        m.ball(V(3.42f, 0.04f, 4.88f), V(0.20f, 0.08f, 0.24f), 8, 5);
        m.ball(V(1.66f, 0.04f, 4.16f), V(0.22f, 0.08f, 0.16f), 8, 5);
        m.ball(V(4.16f, 0.03f, 4.66f), V(0.16f, 0.06f, 0.20f), 7, 4);
        m.st = fSoot;
        m.ball(V(3.94f, 0.10f, 2.26f), V(0.22f, 0.10f, 0.26f), 8, 5);
        m.ball(V(1.92f, 0.06f, 2.92f), V(0.16f, 0.07f, 0.18f), 7, 4);
        m.st = fRubber;
        m.tube(std::vector<vec3>{V(3.34f, 0.04f, 2.66f), V(3.70f, 0.03f, 2.94f), V(4.06f, 0.04f, 2.88f),
                                 V(4.30f, 0.05f, 3.16f), V(4.62f, 0.03f, 3.10f)}, 0.026f, 5);
    }

    m.X = X0;
}
static void dsPlayground(MB &m) {
  if (NightMesh::append<grid_placed_dsPlayground>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(7741);

    auto mkRing = [](float x, float hw, float belt, float rh, float rw, float yb) {
        std::vector<vec3> p(18);
        p[0] = vec3{x, yb, 0.0f};
        p[1] = vec3{x, yb + 0.02f, hw * 0.62f};
        p[2] = vec3{x, yb + 0.09f, hw * 0.93f};
        p[3] = vec3{x, yb + 0.22f, hw};
        p[4] = vec3{x, belt - 0.13f, hw * 0.995f};
        p[5] = vec3{x, belt - 0.02f, hw * 0.95f};
        p[6] = vec3{x, belt + (rh - belt) * 0.5f, hw * 0.86f};
        p[7] = vec3{x, rh - 0.02f, rw};
        p[8] = vec3{x, rh, rw * 0.55f};
        p[9] = vec3{x, rh + 0.025f, 0.0f};
        for (int i = 8; i >= 1; --i) p[18 - i] = vec3{p[i].x, p[i].y, -p[i].z};
        return p;
    };
    auto mkRoof = [](float x, float rh, float rw, float sag) {
        std::vector<vec3> p(5);
        p[0] = vec3{x, rh - 0.035f + sag, rw};
        p[1] = vec3{x, rh - 0.002f + sag * 0.6f, rw * 0.58f};
        p[2] = vec3{x, rh + 0.022f + sag * 0.3f, 0.0f};
        p[3] = vec3{x, rh - 0.002f + sag * 0.6f, -rw * 0.58f};
        p[4] = vec3{x, rh - 0.035f + sag, -rw};
        return p;
    };
    auto emitFull = [&](const std::vector<vec3> &A, const std::vector<vec3> &B) {
        for (int i = 1; i <= 16; ++i) m.quad(A[i], B[i], B[i + 1], A[i + 1]);
    };
    auto emitCabin = [&](const std::vector<vec3> &A, const std::vector<vec3> &B, bool doorRight) {
        m.quad(A[1], B[1], B[2], A[2]);
        if (!doorRight) {
            for (int i = 2; i <= 4; ++i) m.quad(A[i], B[i], B[i + 1], A[i + 1]);
        }
        for (int i = 13; i <= 16; ++i) m.quad(A[i], B[i], B[i + 1], A[i + 1]);
    };
    auto emitFront = [&](const std::vector<vec3> &A, const std::vector<vec3> &B) {
        for (int i = 1; i <= 6; ++i) m.quad(A[i], B[i], B[i + 1], A[i + 1]);
        for (int i = 11; i <= 16; ++i) m.quad(A[i], B[i], B[i + 1], A[i + 1]);
        for (int k = 0; k < 4; ++k) {
            int i = (k == 0 ? 5 : (k == 1 ? 6 : (k == 2 ? 11 : 12)));
            m.quad(A[i + 1], B[i + 1], B[i], A[i]);
        }
    };

    auto setPaint = [&]() { m.st = S(0x6d2b24, M_CARPAINT, 0.74f, 0.0f, 0.28f); };
    auto setBurn = [&]() { m.st = S(0x231d1a, M_CARPAINT, 0.96f, 0.0f, 0.05f); };
    auto setRust = [&]() { m.st = S(0x7c4524, M_METAL, 0.93f, 0.0f, 0.12f); };
    auto setDarkMetal = [&]() { m.st = S(0x2c2824, M_METAL, 0.88f, 0.0f, 0.35f); };

    m.st = S(0x6d2b24, M_CARPAINT, 0.74f, 0.0f, 0.28f);

    std::vector<std::vector<vec3>> rear;
    rear.push_back(mkRing(-2.28f, 0.74f, 0.81f, 0.83f, 0.61f, 0.47f));
    rear.push_back(mkRing(-2.12f, 0.85f, 0.855f, 0.875f, 0.73f, 0.37f));
    rear.push_back(mkRing(-1.83f, 0.875f, 0.875f, 0.895f, 0.75f, 0.34f));
    rear.push_back(mkRing(-1.58f, 0.875f, 0.88f, 0.90f, 0.74f, 0.34f));

    setBurn(); emitFull(rear[0], rear[1]);
    setPaint(); emitFull(rear[1], rear[2]);
    setPaint(); emitFull(rear[2], rear[3]);

    std::vector<std::vector<vec3>> cab;
    cab.push_back(rear[3]);
    cab.push_back(mkRing(-1.22f, 0.875f, 0.885f, 0.885f, 0.72f, 0.34f));
    cab.push_back(mkRing(-0.84f, 0.875f, 0.89f, 0.89f, 0.72f, 0.34f));
    cab.push_back(mkRing(-0.42f, 0.875f, 0.895f, 0.895f, 0.72f, 0.34f));
    cab.push_back(mkRing(-0.06f, 0.875f, 0.90f, 0.90f, 0.72f, 0.34f));
    cab.push_back(mkRing(0.20f, 0.875f, 0.90f, 0.90f, 0.72f, 0.34f));
    cab.push_back(mkRing(0.58f, 0.875f, 0.91f, 0.91f, 0.72f, 0.34f));
    cab.push_back(mkRing(0.94f, 0.875f, 0.915f, 0.965f, 0.74f, 0.34f));

    for (int i = 0; i < 7; ++i) {
        if (i == 1) setBurn(); else setPaint();
        emitCabin(cab[i], cab[i + 1], i >= 5);
    }

    std::vector<std::vector<vec3>> fr;
    fr.push_back(cab[7]);
    fr.push_back(mkRing(1.38f, 0.875f, 0.875f, 0.93f, 0.735f, 0.34f));
    fr.push_back(mkRing(1.82f, 0.855f, 0.845f, 0.895f, 0.70f, 0.35f));
    fr.push_back(mkRing(2.16f, 0.815f, 0.80f, 0.85f, 0.66f, 0.38f));
    fr.push_back(mkRing(2.26f, 0.73f, 0.735f, 0.785f, 0.58f, 0.45f));

    setPaint(); emitFront(fr[0], fr[1]);
    setPaint(); emitFront(fr[1], fr[2]);
    setRust();  emitFront(fr[2], fr[3]);
    setBurn();  emitFront(fr[3], fr[4]);

    std::vector<std::vector<vec3>> rf;
    rf.push_back(mkRoof(-1.18f, 1.30f, 0.63f, -0.005f));
    rf.push_back(mkRoof(-0.78f, 1.36f, 0.70f, -0.02f));
    rf.push_back(mkRoof(-0.30f, 1.39f, 0.72f, -0.04f));
    rf.push_back(mkRoof(0.14f, 1.39f, 0.715f, -0.015f));
    rf.push_back(mkRoof(0.53f, 1.35f, 0.66f, 0.0f));
    for (int i = 0; i < 4; ++i) {
        if (i == 2) setBurn(); else setPaint();
        for (int j = 0; j < 4; ++j) {
            if (i == 2 && j == 1) continue;
            m.quad(rf[i][j], rf[i + 1][j], rf[i + 1][j + 1], rf[i][j + 1]);
        }
    }

    setDarkMetal();
    m.box({0.0f, 0.365f, 0.0f}, {2.10f, 0.05f, 0.685f});
    m.box({1.08f, 0.56f, 0.0f}, {0.11f, 0.10f, 0.17f});
    m.box({1.55f, 0.46f, 0.62f}, {0.62f, 0.05f, 0.045f});
    m.box({1.55f, 0.46f, -0.62f}, {0.62f, 0.05f, 0.045f});
    m.box({2.17f, 0.58f, 0.60f}, {0.03f, 0.14f, 0.04f});
    m.box({2.17f, 0.58f, -0.60f}, {0.03f, 0.14f, 0.04f});

    setBurn();
    m.box({0.955f, 0.68f, 0.0f}, {0.03f, 0.245f, 0.74f});
    m.box({1.50f, 0.63f, 0.735f}, {0.56f, 0.21f, 0.018f});
    m.box({1.50f, 0.63f, -0.735f}, {0.56f, 0.21f, 0.018f});

    m.st = S(0x30251f, M_METAL, 0.9f, 0.0f, 0.2f);
    m.box({-0.29f, 0.455f, 0.0f}, {1.27f, 0.028f, 0.72f});
    m.box({-1.555f, 0.66f, 0.0f}, {0.02f, 0.20f, 0.79f});

    m.st = S(0x1f1c1a, M_RUBBER, 0.9f, 0.0f, 0.0f);
    m.box({-0.31f, 0.885f, 0.82f}, {1.27f, 0.012f, 0.055f});
    m.box({-0.31f, 0.885f, -0.82f}, {1.27f, 0.012f, 0.055f});

    m.st = S(0x2b2622, M_PLAIN, 0.95f, 0.0f, 0.0f);
    m.box({-0.30f, 0.67f, -0.79f}, {1.26f, 0.20f, 0.02f});
    m.box({-0.69f, 0.67f, 0.79f}, {0.87f, 0.20f, 0.02f});
    m.box({-1.41f, 0.795f, 0.0f}, {0.14f, 0.018f, 0.68f});

    m.st = S(0x2a2521, M_CLOTH, 0.95f, 0.0f, 0.0f);
    m.quad(vec3{-1.08f, 1.25f, -0.52f}, vec3{0.40f, 1.25f, -0.52f},
           vec3{0.40f, 1.25f, 0.52f}, vec3{-1.08f, 1.25f, 0.52f});

    m.st = S(0x1c1917, M_RUBBER, 0.9f, 0.0f, 0.0f);
    m.box({0.94f, 0.89f, 0.0f}, {0.04f, 0.028f, 0.80f});
    m.tube({vec3{0.91f, 0.915f, 0.20f}, vec3{0.86f, 0.965f, 0.24f}, vec3{0.80f, 0.975f, 0.27f}}, 0.011f, 5);

    m.st = S(0x33241f, M_CARPAINT, 0.9f, 0.0f, 0.1f);
    for (int si = 0; si < 2; ++si) {
        float s = si == 0 ? -1.0f : 1.0f;
        m.tube({vec3{0.93f, 0.90f, s * 0.80f}, vec3{0.77f, 1.12f, s * 0.73f}, vec3{0.56f, 1.275f, s * 0.66f}}, 0.033f, 7);
        m.tube({vec3{0.09f, 0.895f, s * 0.82f}, vec3{0.08f, 1.10f, s * 0.77f}, vec3{0.08f, 1.30f, s * 0.71f}}, 0.042f, 7);
        m.tube({vec3{-1.56f, 0.885f, s * 0.80f}, vec3{-1.40f, 1.04f, s * 0.72f}, vec3{-1.16f, 1.20f, s * 0.62f}}, 0.056f, 8);
    }
    m.cyl(vec3{0.545f, 1.305f, -0.65f}, vec3{0.545f, 1.305f, 0.65f}, 0.028f, 0.028f, 8, true);
    m.cyl(vec3{-1.17f, 1.258f, -0.625f}, vec3{-1.17f, 1.258f, 0.625f}, 0.028f, 0.028f, 8, true);

    setDarkMetal();
    m.box({0.89f, 0.90f, -0.845f}, {0.035f, 0.02f, 0.025f});
    m.box({0.925f, 0.66f, 0.85f}, {0.025f, 0.24f, 0.035f});
    m.box({0.215f, 0.66f, 0.85f}, {0.025f, 0.24f, 0.035f});
    m.cyl(vec3{0.92f, 0.53f, 0.86f}, vec3{0.92f, 0.91f, 0.86f}, 0.026f, 0.026f, 8, true);

    m.st = S(0x161514, M_RUBBER, 0.85f, 0.0f, 0.0f);
    m.box({-1.95f * 0.5f - 0.47f, 0.62f, -0.878f}, {1.48f, 0.028f, 0.012f});
    m.box({-0.875f, 0.62f, 0.878f}, {1.075f, 0.028f, 0.012f});

    setDarkMetal();
    m.box({0.22f, 0.79f, -0.872f}, {0.06f, 0.013f, 0.012f});
    m.box({-0.46f, 0.79f, -0.872f}, {0.06f, 0.013f, 0.012f});
    m.box({-0.46f, 0.79f, 0.872f}, {0.06f, 0.013f, 0.012f});
    m.cyl(vec3{-1.78f, 0.82f, -0.845f}, vec3{-1.78f, 0.82f, -0.895f}, 0.058f, 0.058f, 10, true);
    m.tube({vec3{-1.95f, 0.88f, -0.78f}, vec3{-1.91f, 1.05f, -0.79f}, vec3{-1.87f, 1.13f, -0.76f}}, 0.006f, 5);

    auto patchRust = [&](float x0, float x1, float y0, float y1, float z, bool right) {
        if (right) m.quad(vec3{x0, y0, z}, vec3{x1, y0, z}, vec3{x1, y1, z}, vec3{x0, y1, z});
        else m.quad(vec3{x1, y0, z}, vec3{x0, y0, z}, vec3{x0, y1, z}, vec3{x1, y1, z});
    };
    setRust();
    for (int k = 0; k < 7; ++k) {
        float x0 = r.r(-1.92f, -0.32f), w = r.r(0.10f, 0.28f);
        float y0 = r.r(0.56f, 0.65f), h = r.r(0.05f, 0.10f);
        patchRust(x0, x0 + w, y0, y0 + h, 0.882f, true);
    }
    for (int k = 0; k < 4; ++k) {
        float x0 = r.r(0.99f, 1.28f), w = r.r(0.10f, 0.22f);
        float y0 = r.r(0.56f, 0.65f), h = r.r(0.05f, 0.09f);
        patchRust(x0, x0 + w, y0, y0 + h, 0.882f, true);
    }
    for (int k = 0; k < 12; ++k) {
        float x0 = r.r(-1.92f, 1.28f), w = r.r(0.10f, 0.26f);
        float y0 = r.r(0.56f, 0.65f), h = r.r(0.05f, 0.10f);
        patchRust(x0, x0 + w, y0, y0 + h, -0.882f, false);
    }
    m.st = S(0x1b1715, M_CARPAINT, 0.97f, 0.0f, 0.05f);
    patchRust(-1.42f, -1.05f, 0.57f, 0.72f, 0.883f, true);
    patchRust(-0.85f, -0.50f, 0.58f, 0.70f, -0.883f, false);
    patchRust(1.05f, 1.35f, 0.57f, 0.70f, -0.883f, false);
    setRust();
    m.box({-2.02f, 0.905f, 0.16f}, {0.16f, 0.007f, 0.10f});
    m.box({-1.78f, 0.914f, -0.18f}, {0.13f, 0.007f, 0.09f});
    m.box({-1.68f, 0.916f, 0.22f}, {0.10f, 0.007f, 0.08f});

    setBurn();
    m.box({-2.27f, 0.65f, 0.0f}, {0.025f, 0.17f, 0.66f});

    m.st = S(0x6d2b24, M_CARPAINT, 0.80f, 0.0f, 0.25f);
    m.X = X0 * mTrans(vec3{0.92f, 0.90f, 0.845f}) * mQuat(qaxis(vec3{0, 1, 0}, 1.16f));
    m.box(vec3{-0.34f, -0.25f, 0.0f}, {0.34f, 0.25f, 0.025f});
    setRust();
    m.box(vec3{-0.50f, -0.13f, 0.028f}, {0.13f, 0.075f, 0.006f});
    m.box(vec3{-0.15f, -0.33f, 0.028f}, {0.11f, 0.06f, 0.006f});
    m.st = S(0x2c2723, M_CLOTH, 0.95f, 0.0f, 0.0f);
    m.box(vec3{-0.34f, -0.23f, -0.031f}, {0.30f, 0.19f, 0.008f});
    m.box(vec3{-0.30f, -0.13f, -0.055f}, {0.18f, 0.032f, 0.022f});
    setDarkMetal();
    m.box(vec3{-0.60f, -0.07f, 0.035f}, {0.055f, 0.014f, 0.012f});
    m.st = S(0x2a2420, M_CARPAINT, 0.90f, 0.0f, 0.1f);
    m.box(vec3{-0.345f, 0.44f, 0.0f}, {0.355f, 0.022f, 0.022f});
    m.box(vec3{-0.015f, 0.23f, 0.0f}, {0.022f, 0.23f, 0.022f});
    m.box(vec3{-0.675f, 0.23f, 0.0f}, {0.022f, 0.23f, 0.022f});
    setDarkMetal();
    m.box(vec3{-0.03f, 0.02f, 0.10f}, {0.045f, 0.028f, 0.035f});
    m.st = S(0x8b8a80, M_PLAIN, 0.2f, 0.0f, 0.0f);
    m.box(vec3{-0.03f, 0.03f, 0.137f}, {0.035f, 0.02f, 0.004f});
    m.X = X0;

    auto mkSeat = [&](float sx, float sz) {
        m.X = X0;
        m.st = S(0x2e2925, M_CLOTH, 0.95f, 0.0f, 0.0f);
        m.box(vec3{sx, 0.555f, sz}, {0.24f, 0.085f, 0.21f});
        m.X = X0 * mTrans(vec3{sx - 0.21f, 0.63f, sz}) * mQuat(qaxis(vec3{0, 0, 1}, 0.24f));
        m.box(vec3{0.0f, 0.23f, 0.0f}, {0.07f, 0.23f, 0.21f});
        m.box(vec3{0.0f, 0.525f, 0.0f}, {0.055f, 0.062f, 0.095f});
        m.st = S(0x8d816c, M_CLOTH, 0.92f, 0.0f, 0.0f);
        m.box(vec3{0.05f, 0.36f, r.r(-0.13f, 0.13f)}, {0.04f, 0.06f, 0.055f});
        m.box(vec3{-0.04f, 0.14f, r.r(-0.16f, 0.16f)}, {0.045f, 0.045f, 0.065f});
        m.st = S(0x3a332d, M_CLOTH, 0.95f, 0.0f, 0.0f);
        m.box(vec3{-0.05f, -0.02f, r.r(-0.15f, 0.15f)}, {0.03f, 0.09f, 0.045f});
        m.X = X0;
        m.st = S(0x8d816c, M_CLOTH, 0.92f, 0.0f, 0.0f);
        for (int k = 0; k < 4; ++k) {
            m.box(vec3{sx + r.r(-0.18f, 0.18f), 0.642f + r.r(-0.005f, 0.02f), sz + r.r(-0.14f, 0.14f)},
                  {r.r(0.035f, 0.07f), r.r(0.02f, 0.045f), r.r(0.035f, 0.065f)});
        }
        m.st = S(0x5a4a3a, M_METAL, 0.7f, 0.0f, 0.6f);
        m.cyl(vec3{sx + 0.18f, 0.48f, sz - 0.12f}, vec3{sx + 0.17f, 0.66f, sz - 0.13f}, 0.016f, 0.016f, 6, false);
        m.tube({vec3{sx + 0.14f, 0.60f, sz + 0.13f}, vec3{sx + 0.18f, 0.70f, sz + 0.17f}, vec3{sx + 0.15f, 0.74f, sz + 0.10f}}, 0.008f, 5);
    };
    mkSeat(0.18f, -0.36f);
    mkSeat(0.18f, 0.36f);

    m.X = X0;
    m.st = S(0x2e2925, M_CLOTH, 0.95f, 0.0f, 0.0f);
    m.box(vec3{-0.86f, 0.555f, 0.0f}, {0.29f, 0.085f, 0.68f});
    m.X = X0 * mTrans(vec3{-1.18f, 0.63f, 0.0f}) * mQuat(qaxis(vec3{0, 0, 1}, 0.22f));
    m.box(vec3{0.0f, 0.23f, 0.0f}, {0.07f, 0.23f, 0.68f});
    m.st = S(0x8d816c, M_CLOTH, 0.92f, 0.0f, 0.0f);
    m.box(vec3{-0.05f, 0.36f, 0.30f}, {0.04f, 0.06f, 0.10f});
    m.box(vec3{-0.04f, 0.12f, -0.34f}, {0.045f, 0.05f, 0.12f});
    m.X = X0;
    for (int k = 0; k < 5; ++k) {
        m.box(vec3{-0.90f + r.r(-0.14f, 0.14f), 0.642f + r.r(-0.005f, 0.02f), r.r(-0.58f, 0.58f)},
              {r.r(0.045f, 0.09f), r.r(0.025f, 0.05f), r.r(0.04f, 0.08f)});
    }
    m.st = S(0x5a4a3a, M_METAL, 0.7f, 0.0f, 0.6f);
    for (int k = 0; k < 4; ++k) {
        float z = -0.48f + 0.32f * k;
        m.cyl(vec3{-0.60f, 0.48f, z}, vec3{-0.61f, 0.66f, z + 0.03f}, 0.017f, 0.017f, 6, false);
    }
    m.X = X0;

    m.st = S(0x1b1918, M_RUBBER, 0.78f, 0.0f, 0.0f);
    vec3 swc = vec3{0.60f, 0.84f, -0.36f};
    vec3 nrm = norm(vec3{-1.0f, 0.40f, 0.0f});
    vec3 u2 = vec3{0.0f, 0.0f, 1.0f};
    vec3 v2 = norm(cross(nrm, u2));
    std::vector<vec3> sw;
    for (int k = 0; k < 18; ++k) {
        float a = TAU * k / 18.0f;
        sw.push_back(swc + u2 * (std::cos(a) * 0.185f) + v2 * (std::sin(a) * 0.185f));
    }
    sw.push_back(sw[0]);
    m.tube(sw, 0.022f, 6);
    setDarkMetal();
    for (int k = 0; k < 3; ++k) {
        float a = (k == 0 ? 0.0f : (k == 1 ? PI : TAU * 0.75f));
        vec3 e = swc + (u2 * std::cos(a) + v2 * std::sin(a)) * 0.17f;
        m.cyl(swc, e, 0.015f, 0.015f, 6, false);
    }
    m.cyl(swc - nrm * 0.02f, swc + nrm * 0.025f, 0.045f, 0.04f, 8, true);
    m.cyl(swc, swc - nrm * 0.38f, 0.032f, 0.038f, 8, true);

    m.st = S(0x24201d, M_PLAIN, 0.9f, 0.0f, 0.0f);
    m.box(vec3{0.83f, 0.80f, 0.0f}, {0.11f, 0.09f, 0.70f});
    m.st = S(0x1e1b19, M_RUBBER, 0.9f, 0.0f, 0.0f);
    m.box(vec3{0.83f, 0.895f, 0.0f}, {0.095f, 0.018f, 0.68f});
    m.st = S(0x1a1817, M_PLAIN, 0.9f, 0.0f, 0.0f);
    m.box(vec3{0.725f, 0.855f, -0.37f}, {0.02f, 0.05f, 0.11f});
    m.st = S(0x8c8a7e, M_PLAIN, 0.35f, 0.0f, 0.0f);
    m.cyl(vec3{0.70f, 0.86f, -0.42f}, vec3{0.708f, 0.86f, -0.42f}, 0.035f, 0.035f, 10, true);
    m.cyl(vec3{0.70f, 0.86f, -0.32f}, vec3{0.708f, 0.86f, -0.32f}, 0.035f, 0.035f, 10, true);
    m.st = S(0x2a2522, M_PLAIN, 0.9f, 0.0f, 0.0f);
    m.box(vec3{0.715f, 0.79f, 0.38f}, {0.02f, 0.075f, 0.16f});
    setDarkMetal();
    m.box(vec3{0.695f, 0.75f, 0.38f}, {0.012f, 0.012f, 0.05f});
    m.box(vec3{0.36f, 0.53f, 0.0f}, {0.26f, 0.08f, 0.10f});
    m.cyl(vec3{0.32f, 0.58f, 0.0f}, vec3{0.28f, 0.73f, 0.01f}, 0.011f, 0.011f, 6, true);
    m.cyl(vec3{0.46f, 0.60f, 0.06f}, vec3{0.52f, 0.66f, 0.06f}, 0.014f, 0.014f, 6, true);
    m.st = S(0x151413, M_RUBBER, 0.6f, 0.0f, 0.0f);
    m.ball(vec3{0.28f, 0.74f, 0.01f}, {0.03f, 0.03f, 0.03f}, 8, 6);

    setDarkMetal();
    m.box(vec3{1.50f, 0.64f, 0.0f}, {0.34f, 0.145f, 0.24f});
    m.box(vec3{1.86f, 0.66f, 0.0f}, {0.03f, 0.13f, 0.17f});
    m.st = S(0x7c4526, M_METAL, 0.9f, 0.0f, 0.3f);
    m.box(vec3{1.50f, 0.81f, 0.0f}, {0.33f, 0.045f, 0.20f});
    for (int k = 0; k < 3; ++k) {
        m.box(vec3{1.50f, 0.86f, -0.10f + 0.10f * k}, {0.30f, 0.006f, 0.015f});
    }
    setDarkMetal();
    for (int k = 0; k < 4; ++k) {
        m.cyl(vec3{1.20f + 0.20f * k, 0.855f, 0.15f}, vec3{1.20f + 0.20f * k, 0.868f, 0.15f}, 0.012f, 0.012f, 6, true);
    }
    m.st = S(0x2d241e, M_METAL, 0.9f, 0.0f, 0.2f);
    m.box(vec3{1.50f, 0.455f, 0.0f}, {0.28f, 0.055f, 0.17f});
    setDarkMetal();
    m.cyl(vec3{1.89f, 0.62f, 0.0f}, vec3{1.96f, 0.62f, 0.0f}, 0.105f, 0.09f, 12, true);
    m.cyl(vec3{1.96f, 0.62f, 0.0f}, vec3{1.99f, 0.62f, 0.0f}, 0.045f, 0.045f, 8, true);
    m.cyl(vec3{1.88f, 0.74f, 0.13f}, vec3{1.94f, 0.74f, 0.13f}, 0.075f, 0.075f, 10, true);
    m.cyl(vec3{1.84f, 0.78f, -0.16f}, vec3{1.92f, 0.78f, -0.16f}, 0.07f, 0.07f, 10, true);
    m.cyl(vec3{1.87f, 0.78f, -0.14f}, vec3{1.93f, 0.78f, -0.14f}, 0.06f, 0.06f, 10, true);
    m.st = S(0x161514, M_RUBBER, 0.85f, 0.0f, 0.0f);
    m.tube({vec3{1.95f, 0.74f, 0.13f}, vec3{1.93f, 0.66f, 0.22f}, vec3{1.88f, 0.52f, 0.26f}}, 0.012f, 6);
    setDarkMetal();
    m.cyl(vec3{1.24f, 0.74f, 0.31f}, vec3{1.78f, 0.74f, 0.31f}, 0.045f, 0.05f, 8, true);
    for (int k = 0; k < 4; ++k) {
        float x = 1.30f + 0.14f * k;
        m.cyl(vec3{x, 0.72f, 0.22f}, vec3{x, 0.75f, 0.31f}, 0.022f, 0.022f, 6, true);
    }
    m.st = S(0x2c2a28, M_PLAIN, 0.8f, 0.0f, 0.0f);
    m.box(vec3{1.42f, 0.87f, 0.27f}, {0.13f, 0.05f, 0.09f});
    m.st = S(0x161514, M_RUBBER, 0.85f, 0.0f, 0.0f);
    m.tube({vec3{1.42f, 0.86f, 0.27f}, vec3{1.58f, 0.80f, 0.34f}, vec3{1.70f, 0.78f, 0.33f}}, 0.035f, 7);
    m.st = S(0x6a3a20, M_METAL, 0.92f, 0.0f, 0.2f);
    for (int k = 0; k < 4; ++k) {
        float x = 1.28f + 0.14f * k;
        m.tube({vec3{x, 0.73f, -0.22f}, vec3{x, 0.62f, -0.33f}, vec3{x - 0.02f, 0.50f, -0.32f}}, 0.022f, 6);
    }
    m.tube({vec3{1.70f, 0.50f, -0.32f}, vec3{1.55f, 0.44f, -0.32f}, vec3{1.30f, 0.44f, -0.30f}}, 0.03f, 6);
    m.st = S(0x3a3633, M_METAL, 0.85f, 0.0f, 0.4f);
    m.box(vec3{2.14f, 0.62f, 0.0f}, {0.025f, 0.17f, 0.38f});
    m.cyl(vec3{2.14f, 0.79f, -0.36f}, vec3{2.14f, 0.79f, 0.36f}, 0.028f, 0.028f, 8, true);
    m.cyl(vec3{2.14f, 0.46f, -0.36f}, vec3{2.14f, 0.46f, 0.36f}, 0.028f, 0.028f, 8, true);
    m.st = S(0x2a201c, M_METAL, 0.9f, 0.0f, 0.35f);
    m.box(vec3{2.19f, 0.70f, 0.0f}, {0.035f, 0.045f, 0.68f});
    m.box(vec3{1.42f, 0.50f, 0.43f}, {0.10f, 0.04f, 0.19f});
    m.box(vec3{1.42f, 0.50f, -0.43f}, {0.10f, 0.04f, 0.19f});
    m.st = S(0x161514, M_RUBBER, 0.85f, 0.0f, 0.0f);
    m.tube({vec3{2.12f, 0.79f, 0.20f}, vec3{1.95f, 0.82f, 0.18f}, vec3{1.82f, 0.80f, 0.10f}}, 0.026f, 7);
    m.tube({vec3{2.13f, 0.47f, -0.20f}, vec3{1.98f, 0.42f, -0.15f}, vec3{1.90f, 0.34f, -0.12f}}, 0.028f, 7);
    setDarkMetal();
    m.cyl(vec3{2.06f, 0.64f, 0.0f}, vec3{2.10f, 0.64f, 0.0f}, 0.04f, 0.04f, 8, true);
    m.X = X0 * mTrans(vec3{2.09f, 0.72f, 0.02f}) * mQuat(qaxis(vec3{1, 0, 0}, 0.45f));
    m.box(vec3{0, 0, 0}, {0.006f, 0.075f, 0.028f});
    m.X = X0;
    m.st = S(0x2a2420, M_METAL, 0.9f, 0.0f, 0.25f);
    m.box(vec3{2.20f, 0.70f, 0.58f}, {0.05f, 0.065f, 0.11f});
    m.box(vec3{2.20f, 0.70f, -0.58f}, {0.05f, 0.065f, 0.11f});
    m.st = S(0xb0a98a, M_PLAIN, 0.2f, 0.0f, 0.0f);
    m.box(vec3{2.252f, 0.70f, 0.58f}, {0.006f, 0.05f, 0.09f});
    m.st = S(0x121110, M_PLAIN, 0.9f, 0.0f, 0.0f);
    m.box(vec3{2.252f, 0.70f, -0.58f}, {0.008f, 0.05f, 0.09f});
    setDarkMetal();
    for (int k = 0; k < 3; ++k) {
        m.box(vec3{2.22f, 0.60f + 0.045f * k, 0.0f}, {0.012f, 0.01f, 0.30f});
    }

    m.st = S(0x6e665c, M_METAL, 0.85f, 0.0f, 0.45f);
    m.X = X0 * mTrans(vec3{2.24f, 0.53f, 0.0f}) * mQuat(qaxis(vec3{1, 0, 0}, 0.05f));
    m.roundBox(vec3{0, 0, 0}, {0.055f, 0.10f, 0.82f}, 0.035f);
    m.X = X0;
    m.st = S(0x584438, M_METAL, 0.9f, 0.0f, 0.3f);
    m.X = X0 * mTrans(vec3{-2.26f, 0.52f, 0.0f}) * mQuat(qaxis(vec3{1, 0, 0}, -0.07f));
    m.roundBox(vec3{0, 0, 0}, {0.055f, 0.10f, 0.83f}, 0.035f);
    m.X = X0;
    m.st = S(0x5a1410, M_PLAIN, 0.35f, 0.0f, 0.0f);
    m.box(vec3{-2.30f, 0.73f, 0.52f}, {0.025f, 0.045f, 0.13f});
    m.st = S(0x1b1614, M_PLAIN, 0.8f, 0.0f, 0.0f);
    m.box(vec3{-2.30f, 0.73f, -0.52f}, {0.025f, 0.045f, 0.13f});
    m.st = S(0xb8ad8a, M_PLAIN, 0.75f, 0.0f, 0.0f);
    m.box(vec3{-2.31f, 0.58f, 0.0f}, {0.008f, 0.06f, 0.17f});

    auto mkBrick = [&](float cx, float cy, float cz, float rotY, float tiltZ) {
        int ci = r.i(4);
        int col = 0x8f4a35;
        if (ci == 1) col = 0x9c5c44;
        else if (ci == 2) col = 0x7a4636;
        else if (ci == 3) col = 0x8a5a4a;
        m.st = S(col, M_STONE, 0.92f, 0.0f, 0.0f);
        m.X = X0 * mTrans(vec3{cx, cy, cz}) * mQuat(qaxis(vec3{0, 0, 1}, tiltZ)) * mQuat(qaxis(vec3{0, 1, 0}, rotY));
        m.box(vec3{0, 0, 0}, {0.12f, 0.0425f, 0.0575f});
    };
    float bx[4] = {1.48f, 1.48f, -1.42f, -1.42f};
    float bz[4] = {0.67f, -0.67f, 0.67f, -0.67f};
    for (int si = 0; si < 4; ++si) {
        for (int layer = 0; layer < 4; ++layer) {
            float y = 0.0425f + layer * 0.085f;
            if (layer % 2 == 0) {
                for (int k = 0; k < 2; ++k) {
                    float off = (k == 0 ? -0.062f : 0.062f);
                    mkBrick(bx[si] + r.r(-0.004f, 0.004f), y, bz[si] + off + r.r(-0.006f, 0.006f), r.r(-0.05f, 0.05f), r.r(-0.012f, 0.012f));
                }
            } else {
                for (int k = 0; k < 2; ++k) {
                    float off = (k == 0 ? -0.062f : 0.062f);
                    mkBrick(bx[si] + off + r.r(-0.006f, 0.006f), y, bz[si] + r.r(-0.004f, 0.004f), 1.5708f + r.r(-0.05f, 0.05f), r.r(-0.012f, 0.012f));
                }
            }
        }
    }
    mkBrick(1.85f, 0.05f, 1.05f, 0.6f, 0.02f);
    mkBrick(1.95f, 0.05f, 0.95f, 1.2f, -0.02f);
    mkBrick(-1.85f, 0.05f, 1.15f, 0.4f, 0.02f);
    mkBrick(-1.55f, 0.05f, 1.25f, 2.2f, 0.0f);
    mkBrick(1.15f, 0.05f, 1.20f, 1.0f, -0.02f);
    mkBrick(-0.25f, 0.05f, 1.55f, 0.2f, 0.02f);
    m.X = X0;

    auto mkBag = [&](float x, float z, float sc, int col) {
        m.X = X0;
        m.st = S(col, M_PLAIN, 0.55f, 0.0f, 0.0f);
        float a = r.r(0.18f, 0.24f) * sc, b = r.r(0.14f, 0.18f) * sc, c = r.r(0.16f, 0.22f) * sc;
        m.ball(vec3{x, b, z}, vec3{a, b, c}, 10, 7);
        m.cyl(vec3{x, b * 1.95f, z}, vec3{x + r.r(-0.03f, 0.03f), b * 1.95f + 0.09f * sc, z + r.r(-0.03f, 0.03f)}, 0.045f * sc, 0.018f * sc, 6, true);
    };
    mkBag(-0.35f, 1.95f, 1.18f, 0x1a1b1f);
    mkBag(0.10f, 2.16f, 0.98f, 0x223026);
    mkBag(0.62f, 1.93f, 1.05f, 0x25272d);
    mkBag(1.12f, 2.22f, 0.88f, 0x2f2620);
    mkBag(-1.95f, -1.35f, 1.10f, 0x1c1d21);

    m.X = X0;
    m.st = S(0x777d7a, M_METAL, 0.6f, 0.0f, 0.7f);
    vec3 ca = vec3{0.70f, 0.235f, 1.90f};
    vec3 cb = vec3{1.20f, 0.20f, 1.80f};
    m.cyl(ca, cb, 0.225f, 0.19f, 12, true);
    vec3 cdir = norm(cb - ca);
    m.st = S(0x0e0e0e, M_PLAIN, 1.0f, 0.0f, 0.0f);
    m.cyl(ca - cdir * 0.012f, ca + cdir * 0.005f, 0.207f, 0.207f, 12, true);
    m.st = S(0x777d7a, M_METAL, 0.6f, 0.0f, 0.7f);
    vec3 cu = norm(cross(cdir, vec3{0, 1, 0}));
    vec3 cv = norm(cross(cdir, cu));
    std::vector<vec3> rim;
    for (int k = 0; k < 12; ++k) {
        float a = TAU * k / 12.0f;
        rim.push_back(ca - cdir * 0.006f + cu * (std::cos(a) * 0.222f) + cv * (std::sin(a) * 0.222f));
    }
    rim.push_back(rim[0]);
    m.tube(rim, 0.012f, 5);
    m.cyl(vec3{0.60f, 0.006f, 2.10f}, vec3{0.60f, 0.032f, 2.10f}, 0.225f, 0.235f, 12, true);
    m.st = S(0x2c2b29, M_PLAIN, 0.7f, 0.0f, 0.0f);
    m.box(vec3{0.60f, 0.04f, 2.10f}, {0.04f, 0.012f, 0.03f});

    m.st = S(0x9a7448, M_PLAIN, 0.9f, 0.0f, 0.0f);
    m.X = X0 * mTrans(vec3{-0.82f, 0.135f, 1.78f}) * mQuat(qaxis(vec3{0, 1, 0}, 0.5f)) * mQuat(qaxis(vec3{0, 0, 1}, 0.06f));
    m.box(vec3{0, 0, 0}, {0.19f, 0.135f, 0.16f});
    m.st = S(0x6e5a3e, M_PLAIN, 0.8f, 0.0f, 0.0f);
    m.box(vec3{0, 0.137f, 0}, {0.19f, 0.004f, 0.035f});

    m.X = X0 * mTrans(vec3{0.36f, 0.0f, 2.33f}) * mQuat(qaxis(vec3{0, 1, 0}, -0.3f));
    m.st = S(0x9a7448, M_PLAIN, 0.9f, 0.0f, 0.0f);
    m.box(vec3{0, 0.105f, 0}, {0.19f, 0.105f, 0.15f});
    m.st = S(0x3a2f22, M_PLAIN, 0.95f, 0.0f, 0.0f);
    m.box(vec3{0, 0.20f, 0}, {0.17f, 0.012f, 0.13f});
    m.st = S(0xd6d0c2, M_PLAIN, 0.95f, 0.0f, 0.0f);
    m.ball(vec3{0.02f, 0.215f, 0.01f}, {0.075f, 0.035f, 0.06f}, 8, 5);
    m.st = S(0x9a7448, M_PLAIN, 0.9f, 0.0f, 0.0f);
    m.X = X0 * mTrans(vec3{0.36f, 0.0f, 2.33f}) * mQuat(qaxis(vec3{0, 1, 0}, -0.3f)) * mTrans(vec3{0.19f, 0.21f, 0}) * mQuat(qaxis(vec3{0, 0, 1}, -0.85f));
    m.box(vec3{0.09f, 0, 0}, {0.09f, 0.008f, 0.15f});
    m.X = X0 * mTrans(vec3{0.36f, 0.0f, 2.33f}) * mQuat(qaxis(vec3{0, 1, 0}, -0.3f)) * mTrans(vec3{-0.19f, 0.21f, 0}) * mQuat(qaxis(vec3{0, 0, 1}, 0.85f));
    m.box(vec3{-0.09f, 0, 0}, {0.09f, 0.008f, 0.15f});
    m.X = X0 * mTrans(vec3{0.36f, 0.0f, 2.33f}) * mQuat(qaxis(vec3{0, 1, 0}, -0.3f)) * mTrans(vec3{0, 0.21f, 0.15f}) * mQuat(qaxis(vec3{1, 0, 0}, 0.75f));
    m.box(vec3{0, 0, 0.07f}, {0.188f, 0.008f, 0.07f});
    m.X = X0 * mTrans(vec3{0.36f, 0.0f, 2.33f}) * mQuat(qaxis(vec3{0, 1, 0}, -0.3f)) * mTrans(vec3{0, 0.21f, -0.15f}) * mQuat(qaxis(vec3{1, 0, 0}, -0.75f));
    m.box(vec3{0, 0, -0.07f}, {0.188f, 0.008f, 0.07f});
    m.X = X0;

    auto mkBottle = [&](float x, float z, float rotY, bool lying, int col) {
        m.st = S(col, M_PLAIN, 0.18f, 0.0f, 0.0f);
        if (!lying) m.X = X0 * mTrans(vec3{x, 0.0f, z}) * mQuat(qaxis(vec3{0, 1, 0}, rotY));
        else m.X = X0 * mTrans(vec3{x, 0.038f, z}) * mQuat(qaxis(vec3{0, 1, 0}, rotY)) * mQuat(qaxis(vec3{1, 0, 0}, 1.5708f));
        m.cyl(vec3{0, 0, 0}, vec3{0, 0.19f, 0}, 0.037f, 0.037f, 10, true);
        m.cyl(vec3{0, 0.19f, 0}, vec3{0, 0.255f, 0}, 0.037f, 0.016f, 10, true);
        m.cyl(vec3{0, 0.255f, 0}, vec3{0, 0.315f, 0}, 0.016f, 0.014f, 8, true);
        m.st = S(0xb0a890, M_METAL, 0.4f, 0.0f, 0.6f);
        m.cyl(vec3{0, 0.315f, 0}, vec3{0, 0.335f, 0}, 0.018f, 0.018f, 8, true);
    };
    mkBottle(1.42f, 2.08f, 0.3f, false, 0x2d5a38);
    mkBottle(1.50f, 1.98f, 0.9f, false, 0x5a3a1c);
    mkBottle(0.78f, 2.20f, 0.5f, true, 0x5a3a1c);
    mkBottle(-0.15f, 2.05f, 1.1f, true, 0x2d5a38);
    mkBottle(-1.65f, -1.55f, -0.4f, true, 0x2d5a38);
    m.X = X0;

    m.st = S(0xb0382c, M_METAL, 0.45f, 0.0f, 0.65f);
    m.cyl(vec3{1.05f, 0.0f, 2.05f}, vec3{1.05f, 0.115f, 2.05f}, 0.033f, 0.033f, 10, true);
    m.st = S(0xb8bcc0, M_METAL, 0.35f, 0.0f, 0.8f);
    m.cyl(vec3{1.08f, 0.0f, 2.10f}, vec3{1.08f, 0.115f, 2.10f}, 0.033f, 0.033f, 10, true);
    m.st = S(0x3d5a78, M_METAL, 0.45f, 0.0f, 0.65f);
    m.cyl(vec3{0.55f, 0.033f, 2.22f}, vec3{0.665f, 0.033f, 2.24f}, 0.033f, 0.033f, 10, true);
    m.st = S(0xa03028, M_METAL, 0.5f, 0.0f, 0.55f);
    m.ball(vec3{-0.55f, 0.032f, 1.62f}, {0.055f, 0.03f, 0.036f}, 8, 5);
    m.ball(vec3{-1.70f, 0.03f, -1.20f}, {0.05f, 0.028f, 0.035f}, 8, 5);

    m.st = S(0xc9c4b6, M_PLAIN, 0.95f, 0.0f, 0.0f);
    m.X = X0 * mTrans(vec3{0.25f, 0.004f, 1.62f}) * mQuat(qaxis(vec3{0, 1, 0}, 0.35f));
    m.quad(vec3{-0.16f, 0, -0.11f}, vec3{-0.16f, 0, 0.11f}, vec3{0.16f, 0, 0.11f}, vec3{0.16f, 0, -0.11f});
    m.X = X0 * mTrans(vec3{-0.50f, 0.004f, 1.55f}) * mQuat(qaxis(vec3{0, 1, 0}, -0.7f));
    m.quad(vec3{-0.14f, 0, -0.10f}, vec3{-0.14f, 0, 0.10f}, vec3{0.14f, 0, 0.10f}, vec3{0.14f, 0, -0.10f});
    m.X = X0;
    m.st = S(0xd2ccbd, M_PLAIN, 0.95f, 0.0f, 0.0f);
    m.ball(vec3{1.25f, 0.045f, 1.70f}, {0.07f, 0.045f, 0.06f}, 8, 5);
    m.ball(vec3{-1.55f, 0.04f, -1.25f}, {0.06f, 0.04f, 0.07f}, 8, 5);

    m.st = S(0x1b1b1c, M_RUBBER, 0.92f, 0.0f, 0.0f);
    std::vector<vec3> tire;
    for (int k = 0; k < 18; ++k) {
        float a = TAU * k / 18.0f;
        tire.push_back(vec3{1.85f + std::cos(a) * 0.27f, 0.075f, 1.42f + std::sin(a) * 0.27f});
    }
    tire.push_back(tire[0]);
    m.tube(tire, 0.075f, 8);

    m.st = S(0x8fa39a, M_PLAIN, 0.1f, 0.0f, 0.0f);
    for (int k = 0; k < 12; ++k) {
        float x0 = r.r(0.22f, 1.05f), z0 = r.r(0.98f, 1.42f);
        float w = r.r(0.02f, 0.055f), l = r.r(0.02f, 0.07f);
        m.quad(vec3{x0, 0.005f, z0}, vec3{x0, 0.005f, z0 + l}, vec3{x0 + w, 0.005f, z0 + l}, vec3{x0 + w, 0.005f, z0});
    }
    m.st = S(0x356a44, M_PLAIN, 0.08f, 0.0f, 0.0f);
    for (int k = 0; k < 4; ++k) {
        float x0 = r.r(0.85f, 1.6f), z0 = r.r(1.85f, 2.25f);
        float w = r.r(0.025f, 0.05f), l = r.r(0.025f, 0.06f);
        m.quad(vec3{x0, 0.005f, z0}, vec3{x0, 0.005f, z0 + l}, vec3{x0 + w, 0.005f, z0 + l}, vec3{x0 + w, 0.005f, z0});
    }
    m.X = X0;
}
static void dsRuin(MB &m) {
  if (NightMesh::append<grid_placed_dsRuin>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(123);

    struct Seg { float a, b, h; };
    struct Lid { float a, b, y0, y1; };
    struct Iv { float a, b; };

    auto darken = [](int c, float f) -> int {
        int r = (c >> 16) & 255;
        int g = (c >> 8) & 255;
        int b = c & 255;
        r = (int)(r * f);
        g = (int)(g * f);
        b = (int)(b * f);
        if (r < 0) r = 0;
        if (g < 0) g = 0;
        if (b < 0) b = 0;
        return (r << 16) | (g << 8) | b;
    };

    std::vector<Seg> tops[4];
    std::vector<Lid> lids[4];

    tops[0] = {
        {-3.50f, -2.75f, 2.25f}, {-2.75f, -2.15f, 2.50f}, {-2.15f, -1.45f, 3.00f},
        {-1.45f, -0.65f, 3.25f}, {-0.65f,  0.00f, 3.00f}, { 0.00f,  0.62f, 3.50f},
        { 0.62f,  1.30f, 4.00f}, { 1.30f,  1.95f, 3.75f}, { 1.95f,  2.55f, 4.25f},
        { 2.55f,  3.05f, 4.75f}, { 3.05f,  3.50f, 5.00f}
    };
    lids[0] = {
        {-2.08f, -1.12f, 0.00f, 2.25f},
        { 0.38f,  1.58f, 1.00f, 2.25f}
    };

    tops[1] = {
        {-4.50f, -3.85f, 1.75f}, {-3.85f, -3.20f, 2.25f}, {-3.20f, -2.55f, 2.50f},
        {-2.55f, -1.90f, 3.00f}, {-1.90f, -1.15f, 3.25f}, {-1.15f, -0.48f, 3.00f},
        {-0.48f,  0.20f, 3.50f}, { 0.20f,  0.90f, 4.00f}, { 0.90f,  1.60f, 3.75f},
        { 1.60f,  2.30f, 4.25f}, { 2.30f,  3.00f, 4.50f}, { 3.00f,  3.70f, 4.75f},
        { 3.70f,  4.50f, 5.00f}
    };
    lids[1] = {
        {-2.55f, -2.20f, 0.50f, 2.00f},
        {-2.20f, -1.85f, 0.25f, 2.25f},
        {-1.85f, -1.15f, 0.25f, 2.50f},
        {-1.15f, -0.80f, 0.50f, 2.25f},
        {-0.80f, -0.48f, 0.75f, 2.00f}
    };

    tops[2] = {
        {-3.50f, -2.85f, 1.75f}, {-2.85f, -2.20f, 2.00f}, {-2.20f, -1.55f, 2.25f},
        {-1.55f, -0.85f, 2.00f}, {-0.85f, -0.15f, 2.50f}, {-0.15f,  0.55f, 2.75f},
        { 0.55f,  1.25f, 2.50f}, { 1.25f,  1.95f, 2.25f}, { 1.95f,  2.65f, 2.50f},
        { 2.65f,  3.50f, 2.00f}
    };

    tops[3] = {
        {-4.50f, -3.75f, 2.00f}, {-3.75f, -3.05f, 2.25f}, {-3.05f, -2.35f, 2.75f},
        {-2.35f, -1.65f, 2.50f}, {-1.65f, -0.95f, 3.00f}, {-0.95f, -0.25f, 3.25f},
        {-0.25f,  0.45f, 3.00f}, { 0.45f,  1.15f, 3.50f}, { 1.15f,  1.85f, 3.25f},
        { 1.85f,  2.55f, 3.50f}, { 2.55f,  3.25f, 3.75f}, { 3.25f,  3.90f, 3.50f},
        { 3.90f,  4.50f, 3.75f}
    };
    lids[3] = {
        {-0.60f, 0.60f, 1.00f, 2.25f}
    };

    auto pt = [](int w, float u, float y, float n) -> vec3 {
        if (w == 0) return vec3{4.5f + n, y, u};
        if (w == 1) return vec3{u, y, 3.5f + n};
        if (w == 2) return vec3{-4.5f - n, y, u};
        return vec3{u, y, -3.5f - n};
    };

    auto topAt = [&](int w, float u) -> float {
        const std::vector<Seg> &v = tops[w];
        for (size_t i = 0; i < v.size(); ++i) {
            if (u >= v[i].a - 0.001f && u < v[i].b + 0.001f) return v[i].h;
        }
        return v.back().h;
    };

    auto emitQuad = [&](int w, float u0, float u1, float y0, float y1, float n, int col, bool outer, float rough) {
        bool rev = (w == 0 || w == 3);
        if (!outer) rev = !rev;
        vec3 a, b, c, d;
        if (rev) {
            a = pt(w, u1, y0, n); b = pt(w, u0, y0, n);
            c = pt(w, u0, y1, n); d = pt(w, u1, y1, n);
        } else {
            a = pt(w, u0, y0, n); b = pt(w, u1, y0, n);
            c = pt(w, u1, y1, n); d = pt(w, u0, y1, n);
        }
        m.st = S(col, M_STONE, rough, 0.0f, 0.0f);
        m.quad(a, b, c, d);
    };

    const int brickCols[10] = {
        0x8B3D2B, 0x954632, 0x7A3226, 0x6C2C24, 0xA05238,
        0x5E2D26, 0x8E4632, 0x73382B, 0x9A4E36, 0x642D26
    };
    const int innerCols[8] = {
        0x5C352C, 0x4D2E28, 0x693D31, 0x432B26,
        0x754333, 0x52302A, 0x3E2723, 0x684136
    };

    auto buildBase = [&](int w) {
        m.X = X0;
        m.st = S(0x665F55, M_STONE, 0.96f, 0.0f, 0.0f);
        std::vector<float> cuts;
        cuts.push_back(tops[w].front().a);
        cuts.push_back(tops[w].back().b);
        for (size_t i = 0; i < tops[w].size(); ++i) {
            cuts.push_back(tops[w][i].a);
            cuts.push_back(tops[w][i].b);
        }
        for (size_t i = 0; i < lids[w].size(); ++i) {
            cuts.push_back(lids[w][i].a);
            cuts.push_back(lids[w][i].b);
        }
        std::sort(cuts.begin(), cuts.end());
        std::vector<float> uc;
        for (size_t i = 0; i < cuts.size(); ++i) {
            if (uc.empty() || cuts[i] - uc.back() > 0.008f) uc.push_back(cuts[i]);
        }
        for (size_t s = 0; s + 1 < uc.size(); ++s) {
            float a = uc[s], b = uc[s + 1];
            if (b - a < 0.01f) continue;
            float mid = (a + b) * 0.5f;
            float top = topAt(w, mid);
            std::vector<Iv> sol;
            Iv whole;
            whole.a = 0.0f; whole.b = top;
            sol.push_back(whole);
            for (size_t i = 0; i < lids[w].size(); ++i) {
                const Lid &o = lids[w][i];
                if (o.a < b - 0.001f && o.b > a + 0.001f) {
                    std::vector<Iv> ns;
                    for (size_t j = 0; j < sol.size(); ++j) {
                        Iv q = sol[j];
                        if (o.y1 <= q.a || o.y0 >= q.b) { ns.push_back(q); continue; }
                        if (o.y0 > q.a + 0.005f) {
                            Iv lo; lo.a = q.a; lo.b = o.y0; ns.push_back(lo);
                        }
                        if (o.y1 < q.b - 0.005f) {
                            Iv hi; hi.a = o.y1; hi.b = q.b; ns.push_back(hi);
                        }
                    }
                    sol.swap(ns);
                }
            }
            for (size_t j = 0; j < sol.size(); ++j) {
                if (sol[j].b - sol[j].a < 0.015f) continue;
                float uMid = (a + b) * 0.5f;
                float yMid = (sol[j].a + sol[j].b) * 0.5f;
                float hu = (b - a) * 0.5f;
                float hy = (sol[j].b - sol[j].a) * 0.5f;
                vec3 c = pt(w, uMid, yMid, -0.15f);
                vec3 half;
                if (w == 0 || w == 2) half = vec3{0.135f, hy, hu};
                else half = vec3{hu, hy, 0.135f};
                m.box(c, half);
            }
        }
    };

    auto subtractIv = [](std::vector<Iv> &v, float a, float b) {
        std::vector<Iv> ns;
        for (size_t i = 0; i < v.size(); ++i) {
            Iv q = v[i];
            if (b <= q.a + 0.001f || a >= q.b - 0.001f) { ns.push_back(q); continue; }
            if (a > q.a + 0.004f) {
                Iv lo; lo.a = q.a; lo.b = a; ns.push_back(lo);
            }
            if (b < q.b - 0.004f) {
                Iv hi; hi.a = b; hi.b = q.b; ns.push_back(hi);
            }
        }
        v.swap(ns);
    };

    auto solidU = [&](int w, float ya, float yb) -> std::vector<Iv> {
        std::vector<Iv> out;
        for (size_t i = 0; i < tops[w].size(); ++i) {
            if (tops[w][i].h > yb - 0.002f) {
                Iv q; q.a = tops[w][i].a; q.b = tops[w][i].b;
                out.push_back(q);
            }
        }
        for (size_t i = 0; i < lids[w].size(); ++i) {
            const Lid &o = lids[w][i];
            if (o.y0 < yb - 0.002f && o.y1 > ya + 0.002f) {
                subtractIv(out, o.a, o.b);
            }
        }
        return out;
    };

    auto buildBrickLayer = [&](int w, bool outer, float bw, float ch, float gapU, float gapY, float baseN, const int *cols, int ncols, float rough) {
        int rows = (int)(5.0f / ch + 0.5f);
        for (int r = 0; r < rows; ++r) {
            float ya = r * ch;
            float yb = (r + 1) * ch;
            float y0 = ya + gapY;
            float y1 = yb;
            std::vector<Iv> ints = solidU(w, ya, yb);
            for (size_t ii = 0; ii < ints.size(); ++ii) {
                float a = ints[ii].a, b = ints[ii].b;
                if (b - a < 0.025f) continue;
                float off = (r & 1) ? (bw * 0.5f) : 0.0f;
                int k0 = (int)std::floor((a - off) / bw) - 1;
                int k1 = (int)std::ceil((b - off) / bw) + 1;
                for (int k = k0; k <= k1; ++k) {
                    float n0 = off + k * bw + gapU * 0.5f;
                    float n1 = off + (k + 1) * bw - gapU * 0.5f;
                    float u0 = std::max(a, n0);
                    float u1 = std::min(b, n1);
                    if (u1 - u0 < 0.045f) continue;
                    float jitter = rng.r(0.0f, 0.006f);
                    float n;
                    if (outer) n = baseN + jitter;
                    else n = baseN - jitter;
                    int col = cols[rng.i(ncols)];
                    if (rng.chance(0.16f)) col = darken(col, rng.r(0.72f, 0.9f));
                    if (rng.chance(0.05f)) col = 0x3B2925;
                    emitQuad(w, u0, u1, y0, y1, n, col, outer, rough);
                }
            }
        }
    };

    for (int w = 0; w < 4; ++w) buildBase(w);

    for (int w = 0; w < 4; ++w) {
        buildBrickLayer(w, true, 0.40f, 0.125f, 0.010f, 0.010f, 0.0f, brickCols, 10, 0.90f);
        buildBrickLayer(w, false, 0.72f, 0.250f, 0.014f, 0.014f, -0.30f, innerCols, 8, 0.94f);
    }

    auto addCapBrick = [&](int w, float uc, float yTop, float len, int col, float yaw, float nOff) {
        vec3 c = pt(w, uc, yTop - 0.060f, -0.15f + nOff);
        vec3 half;
        if (w == 0 || w == 2) half = vec3{0.155f, 0.060f, len * 0.5f};
        else half = vec3{len * 0.5f, 0.060f, 0.155f};
        m.X = X0 * mTrans(c) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw));
        m.st = S(col, M_STONE, 0.92f, 0.0f, 0.0f);
        m.box(vec3{0.0f, 0.0f, 0.0f}, half);
        m.X = X0;
    };

    for (int w = 0; w < 4; ++w) {
        for (size_t i = 0; i < tops[w].size(); ++i) {
            const Seg &sg = tops[w][i];
            float L = sg.b - sg.a;
            int cnt = (L > 0.68f) ? 2 : 1;
            for (int j = 0; j < cnt; ++j) {
                if (rng.chance(0.12f)) continue;
                float uc = sg.a + L * ((float)(j + 1) / (float)(cnt + 1)) + rng.r(-0.07f, 0.07f);
                uc = clampf(uc, sg.a + 0.14f, sg.b - 0.14f);
                float len = rng.r(0.24f, 0.34f);
                if (uc - len * 0.5f < sg.a - 0.05f) len = (uc - sg.a + 0.05f) * 2.0f;
                if (uc + len * 0.5f > sg.b + 0.05f) len = (sg.b + 0.05f - uc) * 2.0f;
                len = clampf(len, 0.16f, 0.36f);
                int col = brickCols[rng.i(10)];
                if (rng.chance(0.25f)) col = darken(col, rng.r(0.7f, 0.88f));
                addCapBrick(w, uc, sg.h, len, col, rng.r(-0.07f, 0.07f), rng.r(-0.006f, 0.012f));
            }
        }
    }

    auto looseBrick = [&](vec3 p, float yaw, float pitch, float roll, float sc, int col, bool half = false) {
        float len = half ? 0.125f * sc : 0.240f * sc;
        vec3 halfExt = vec3{len, 0.048f * sc, 0.070f * sc};
        m.X = X0 * mTrans(p) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw))
                    * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, pitch))
                    * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, roll));
        m.st = S(col, M_STONE, 0.93f, 0.0f, 0.0f);
        m.box(vec3{0.0f, 0.0f, 0.0f}, halfExt);
        m.X = X0;
    };

    for (int i = 0; i < 16; ++i) {
        int w = i & 1;
        float h = (w == 0) ? 2.10f : 1.30f;
        float u = -3.25f + i * 0.42f + rng.r(-0.07f, 0.07f);
        float y = rng.r(0.35f, h);
        vec3 p = pt(w, u, y, rng.r(0.06f, 0.13f));
        float yaw = rng.r(-0.5f, 0.5f) + (w == 0 ? 0.0f : 0.4f);
        float tilt = rng.r(-0.25f, 0.25f);
        int col = brickCols[rng.i(10)];
        m.X = X0 * mTrans(p) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw))
                    * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, tilt))
                    * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, rng.r(-0.12f, 0.12f)));
        m.st = S(col, M_STONE, 0.92f, 0.0f, 0.0f);
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.13f, 0.045f, 0.072f});
        m.X = X0;
    }

    for (int i = 0; i < 14; ++i) {
        int w = (i & 1) ? 1 : 3;
        float u = rng.r(-3.5f, 3.5f);
        float top = topAt(w, u);
        if (top < 1.2f) top = 1.6f;
        float y = rng.r(0.25f, top - 0.15f);
        vec3 p = pt(w, u, y, rng.r(0.04f, 0.12f));
        int col = brickCols[rng.i(10)];
        m.X = X0 * mTrans(p) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, rng.r(-0.8f, 0.8f)))
                    * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, rng.r(-0.35f, 0.35f)))
                    * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, rng.r(-0.3f, 0.3f)));
        m.st = S(col, M_STONE, 0.93f, 0.0f, 0.0f);
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.105f, 0.05f, 0.07f});
        m.X = X0;
    }

    auto juttingBrick = [&](int w, float u0, float u1, float y0, float y1, float nOut, float ang, float len, int col) {
        float um = (u0 + u1) * 0.5f;
        float ym = (y0 + y1) * 0.5f;
        vec3 c = pt(w, um, ym, nOut);
        float yaw = 0.0f;
        if (w == 0 || w == 2) yaw = 0.5f * PI;
        yaw += ang;
        m.X = X0 * mTrans(c) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw))
                    * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, rng.r(-0.12f, 0.12f)));
        vec3 half;
        if (w == 0 || w == 2) half = vec3{0.075f, 0.055f, len * 0.5f};
        else half = vec3{len * 0.5f, 0.055f, 0.075f};
        m.st = S(col, M_STONE, 0.93f, 0.0f, 0.0f);
        m.box(vec3{0.0f, 0.0f, 0.0f}, half);
        m.X = X0;
    };

    juttingBrick(1, -2.58f, -2.20f, 0.50f, 0.62f, 0.02f, 0.08f, 0.36f, 0x8B3D2B);
    juttingBrick(1, -2.22f, -1.86f, 0.25f, 0.38f, 0.04f, -0.12f, 0.30f, 0x743328);
    juttingBrick(1, -1.88f, -1.50f, 0.25f, 0.36f, 0.02f, 0.18f, 0.27f, 0x9A4E36);
    juttingBrick(1, -1.18f, -0.80f, 0.50f, 0.61f, 0.03f, -0.10f, 0.34f, 0x6C2C24);
    juttingBrick(1, -0.82f, -0.46f, 0.75f, 0.86f, 0.02f, 0.16f, 0.32f, 0x8E4632);
    juttingBrick(1, -2.22f, -1.85f, 2.12f, 2.26f, 0.04f, -0.15f, 0.28f, 0x7A3226);
    juttingBrick(1, -1.16f, -0.79f, 2.12f, 2.25f, 0.03f, 0.11f, 0.30f, 0xA05238);

    juttingBrick(0, 0.37f, 0.62f, 1.00f, 1.08f, 0.02f, 0.03f, 0.20f, 0x73382B);
    juttingBrick(0, 1.40f, 1.60f, 2.20f, 2.28f, 0.02f, -0.06f, 0.18f, 0x954632);
    juttingBrick(0, -2.10f, -1.90f, 2.20f, 2.30f, 0.02f, 0.07f, 0.20f, 0x5E2D26);
    juttingBrick(0, -1.34f, -1.10f, 2.20f, 2.30f, 0.02f, -0.04f, 0.18f, 0x8B3D2B);
    juttingBrick(3, -0.58f, -0.38f, 2.20f, 2.30f, 0.02f, 0.08f, 0.20f, 0x7A3226);

    auto sillBox = [&](vec3 c, vec3 half, int col) {
        m.X = X0;
        m.st = S(col, M_STONE, 0.88f, 0.0f, 0.0f);
        m.box(c, half);
    };
    sillBox(vec3{4.57f, 0.96f, 0.98f}, vec3{0.105f, 0.040f, 0.68f}, 0x8F887B);
    sillBox(vec3{0.00f, 0.96f, -3.57f}, vec3{0.68f, 0.040f, 0.105f}, 0x8A8376);

    m.X = X0 * mTrans(vec3{4.58f, 2.32f, 1.40f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.02f))
              * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, -0.05f));
    m.st = S(0x4A3526, M_PLAIN, 0.90f, 0.0f, 0.0f);
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.085f, 0.055f, 0.48f});
    m.X = X0;

    auto bulletHole = [&](int w, float u, float y, float rad) {
        vec3 n = (w == 0) ? vec3{1.0f, 0.0f, 0.0f} :
                 (w == 1) ? vec3{0.0f, 0.0f, 1.0f} :
                 (w == 2) ? vec3{-1.0f, 0.0f, 0.0f} : vec3{0.0f, 0.0f, -1.0f};
        vec3 c = pt(w, u, y, 0.004f);
        m.X = X0;
        m.st = S(0x1A1412, M_STONE, 0.98f, 0.0f, 0.0f);
        m.cyl(c - n * 0.07f, c + n * 0.012f, rad, rad * 0.72f, 6, true);
        float u0 = u - rad * 2.1f, u1 = u + rad * 2.1f;
        float y0 = y - rad * 2.1f, y1 = y + rad * 2.1f;
        int chip = 0x5A4338;
        emitQuad(w, u0, u1, y0, y1, 0.0075f, chip, true, 0.96f);
        emitQuad(w, u - rad * 1.15f, u + rad * 1.15f, y - rad * 1.15f, y + rad * 1.15f, 0.009f, 0x181311, true, 0.99f);
    };

    bulletHole(0, -0.15f, 2.55f, 0.040f); bulletHole(0, 0.03f, 2.78f, 0.035f);
    bulletHole(0, 2.28f, 3.15f, 0.045f); bulletHole(0, 2.42f, 3.45f, 0.038f);
    bulletHole(0, 3.20f, 3.82f, 0.040f); bulletHole(0, 2.10f, 1.18f, 0.042f);
    bulletHole(1, -3.45f, 1.20f, 0.040f); bulletHole(1, -3.25f, 1.55f, 0.036f);
    bulletHole(1, 0.48f, 1.35f, 0.042f); bulletHole(1, 0.74f, 1.68f, 0.038f);
    bulletHole(1, 2.70f, 2.20f, 0.044f); bulletHole(1, 3.22f, 2.55f, 0.040f);
    bulletHole(2, -1.85f, 1.30f, 0.042f); bulletHole(2, -1.62f, 1.55f, 0.036f);
    bulletHole(2, 1.50f, 1.25f, 0.040f); bulletHole(3, -2.60f, 1.55f, 0.040f);
    bulletHole(3, 2.08f, 1.75f, 0.042f); bulletHole(3, 3.38f, 1.48f, 0.038f);

    auto addBeam = [&](vec3 a, vec3 b, float hgt, float wid, int col, float rough) {
        vec3 d = b - a;
        float L = len(d);
        if (L < 0.05f) return;
        vec3 dir = d / L;
        vec3 c = (a + b) * 0.5f;
        vec3 xax = vec3{1.0f, 0.0f, 0.0f};
        vec3 ax = cross(xax, dir);
        float al = len(ax);
        m.X = X0 * mTrans(c);
        if (al > 0.0001f) {
            ax = ax / al;
            float ang = std::atan2(al, dot(xax, dir));
            m.X = m.X * mQuat(qaxis(ax, ang));
        } else if (dot(xax, dir) < 0.0f) {
            m.X = m.X * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, PI));
        }
        m.st = S(col, M_PLAIN, rough, 0.0f, 0.0f);
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{L * 0.5f, hgt * 0.5f, wid * 0.5f});
        m.X = X0;
    };

    auto rubbleChunk = [&](vec3 p, vec3 half, float yaw, float pitch, float roll, int col, float rough) {
        m.X = X0 * mTrans(p) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw))
                    * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, pitch))
                    * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, roll));
        m.st = S(col, M_STONE, rough, 0.0f, 0.0f);
        m.box(vec3{0.0f, 0.0f, 0.0f}, half);
        m.X = X0;
    };

    auto rubbleBall = [&](vec3 p, vec3 ha, int seg, int ring, int col, float rough) {
        m.X = X0 * mTrans(p) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, rng.r(-1.0f, 1.0f)))
                    * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, rng.r(-0.4f, 0.4f)));
        m.st = S(col, M_STONE, rough, 0.0f, 0.0f);
        m.ball(vec3{0.0f, 0.0f, 0.0f}, ha, seg, ring);
        m.X = X0;
    };

    auto rebar = [&](vec3 a, vec3 b, float rad, int col) {
        m.X = X0;
        m.st = S(col, M_METAL, 0.72f, 0.0f, 0.65f);
        m.cyl(a, b, rad, rad * rng.r(0.72f, 0.95f), 5, true);
    };

    auto bentRebar = [&](std::vector<vec3> p, float rad, int col) {
        m.X = X0;
        m.st = S(col, M_METAL, 0.74f, 0.0f, 0.65f);
        m.tube(p, rad, 5);
    };

    const int concreteCols[6] = {0x8A857B, 0x77736B, 0x938C80, 0x6C6961, 0x817B70, 0x9B9385};

    auto brickPile = [&](vec3 center, float rx, float rz, float hgt, int count, float baseY) {
        for (int i = 0; i < count; ++i) {
            float ang = rng.r(0.0f, TAU);
            float rr = std::sqrt(rng.r(0.0f, 1.0f));
            float px = center.x + std::cos(ang) * rr * rx;
            float pz = center.z + std::sin(ang) * rr * rz;
            float mound = hgt * (1.0f - rr * rr);
            float y = baseY + 0.055f + mound * rng.r(0.25f, 1.0f);
            if (rng.chance(0.30f)) y = baseY + 0.05f + rng.r(0.0f, 0.22f);
            int col = brickCols[rng.i(10)];
            if (rng.chance(0.28f)) col = darken(col, rng.r(0.68f, 0.9f));
            bool half = rng.chance(0.18f);
            looseBrick(vec3{px, y, pz}, rng.r(0.0f, TAU), rng.r(-0.45f, 0.45f), rng.r(-0.45f, 0.45f), rng.r(0.88f, 1.12f), col, half);
        }
    };

    brickPile(vec3{-1.35f, 0.0f, 2.70f}, 1.05f, 0.48f, 0.62f, 34, 0.0f);
    brickPile(vec3{-1.55f, 0.0f, 3.95f}, 0.95f, 0.48f, 0.46f, 24, 0.0f);
    brickPile(vec3{3.55f, 0.0f, -2.25f}, 0.58f, 0.55f, 0.34f, 16, 0.0f);
    brickPile(vec3{-3.55f, 0.0f, -2.35f}, 0.52f, 0.50f, 0.32f, 14, 0.0f);
    brickPile(vec3{1.25f, 0.0f, 3.05f}, 0.50f, 0.35f, 0.26f, 10, 0.0f);

    rubbleChunk(vec3{-1.45f, 0.26f, 2.78f}, vec3{0.48f, 0.25f, 0.34f}, 0.35f, 0.05f, 0.12f, concreteCols[0], 0.96f);
    rubbleChunk(vec3{-0.62f, 0.22f, 2.92f}, vec3{0.34f, 0.20f, 0.29f}, -0.55f, -0.08f, 0.20f, concreteCols[1], 0.96f);
    rubbleChunk(vec3{-2.25f, 0.20f, 2.85f}, vec3{0.31f, 0.18f, 0.25f}, 0.90f, 0.10f, -0.15f, concreteCols[2], 0.95f);
    rubbleChunk(vec3{-1.68f, 0.18f, 4.02f}, vec3{0.46f, 0.17f, 0.27f}, -0.25f, 0.08f, -0.14f, concreteCols[3], 0.97f);
    rubbleChunk(vec3{-0.82f, 0.18f, 3.93f}, vec3{0.29f, 0.17f, 0.24f}, 0.62f, -0.06f, 0.18f, concreteCols[4], 0.96f);
    rubbleChunk(vec3{-2.42f, 0.16f, 3.92f}, vec3{0.24f, 0.15f, 0.21f}, -0.78f, 0.12f, 0.08f, concreteCols[5], 0.95f);
    rubbleChunk(vec3{3.72f, 0.15f, -2.22f}, vec3{0.34f, 0.14f, 0.27f}, 0.45f, 0.05f, 0.10f, concreteCols[1], 0.96f);
    rubbleChunk(vec3{3.28f, 0.14f, -2.54f}, vec3{0.24f, 0.13f, 0.22f}, -0.38f, -0.06f, 0.12f, concreteCols[3], 0.97f);
    rubbleChunk(vec3{-3.48f, 0.14f, -2.30f}, vec3{0.32f, 0.13f, 0.25f}, 0.70f, 0.06f, 0.15f, concreteCols[0], 0.96f);
    rubbleChunk(vec3{1.28f, 0.13f, 3.02f}, vec3{0.30f, 0.12f, 0.22f}, -0.48f, -0.04f, 0.08f, concreteCols[2], 0.96f);

    rubbleBall(vec3{-1.05f, 0.10f, 2.46f}, vec3{0.26f, 0.15f, 0.21f}, 7, 4, concreteCols[2], 0.97f);
    rubbleBall(vec3{-1.96f, 0.09f, 3.70f}, vec3{0.24f, 0.14f, 0.20f}, 7, 4, concreteCols[1], 0.97f);
    rubbleBall(vec3{0.06f, 0.09f, 2.92f}, vec3{0.22f, 0.13f, 0.18f}, 6, 4, concreteCols[4], 0.96f);
    rubbleBall(vec3{3.35f, 0.10f, -2.00f}, vec3{0.21f, 0.13f, 0.19f}, 6, 4, concreteCols[0], 0.96f);

    rebar(vec3{-1.42f, 0.28f, 2.80f}, vec3{-1.66f, 0.86f, 3.06f}, 0.013f, 0x5A3B2C);
    rebar(vec3{-1.25f, 0.30f, 2.68f}, vec3{-1.12f, 0.92f, 2.46f}, 0.012f, 0x6A4632);
    rebar(vec3{-0.64f, 0.23f, 2.90f}, vec3{-0.48f, 0.74f, 2.72f}, 0.013f, 0x523528);
    rebar(vec3{-0.80f, 0.22f, 3.02f}, vec3{-0.96f, 0.63f, 3.28f}, 0.011f, 0x684432);
    rebar(vec3{-2.30f, 0.22f, 2.84f}, vec3{-2.52f, 0.70f, 2.68f}, 0.012f, 0x5E3C2D);
    rebar(vec3{-2.16f, 0.20f, 2.96f}, vec3{-2.02f, 0.58f, 3.18f}, 0.011f, 0x6E4835);
    rebar(vec3{-1.76f, 0.18f, 4.00f}, vec3{-2.02f, 0.68f, 4.22f}, 0.013f, 0x5A3B2C);
    rebar(vec3{-1.55f, 0.19f, 4.12f}, vec3{-1.38f, 0.76f, 4.34f}, 0.012f, 0x634130);
    rebar(vec3{-0.84f, 0.18f, 3.92f}, vec3{-0.68f, 0.60f, 3.68f}, 0.012f, 0x523528);
    rebar(vec3{3.74f, 0.16f, -2.20f}, vec3{3.98f, 0.62f, -2.42f}, 0.012f, 0x603E2F);
    rebar(vec3{3.60f, 0.16f, -2.36f}, vec3{3.48f, 0.56f, -2.10f}, 0.011f, 0x6A4632);
    rebar(vec3{-3.52f, 0.15f, -2.28f}, vec3{-3.82f, 0.55f, -2.10f}, 0.012f, 0x5A3B2C);
    rebar(vec3{1.28f, 0.14f, 3.00f}, vec3{1.40f, 0.54f, 3.22f}, 0.011f, 0x5E3C2D);

    bentRebar(std::vector<vec3>{vec3{-0.68f, 0.22f, 2.84f}, vec3{-0.54f, 0.50f, 2.62f}, vec3{-0.38f, 0.72f, 2.72f}, vec3{-0.30f, 0.92f, 2.60f}}, 0.012f, 0x5C3C2E);
    bentRebar(std::vector<vec3>{vec3{-1.50f, 0.28f, 2.62f}, vec3{-1.78f, 0.58f, 2.42f}, vec3{-1.92f, 0.76f, 2.54f}}, 0.012f, 0x664231);

    addBeam(vec3{0.45f, 0.16f, -0.35f}, vec3{4.16f, 2.82f, 0.10f}, 0.17f, 0.15f, 0x3E2B20, 0.88f);
    addBeam(vec3{-2.70f, 0.10f, 2.30f}, vec3{1.02f, 2.60f, 3.16f}, 0.16f, 0.14f, 0x35251D, 0.90f);
    addBeam(vec3{-1.46f, 0.80f, 1.82f}, vec3{-1.66f, 0.07f, 4.98f}, 0.18f, 0.15f, 0x3B2A20, 0.88f);
    addBeam(vec3{-3.18f, 0.13f, -1.72f}, vec3{-4.14f, 2.46f, -1.10f}, 0.16f, 0.14f, 0x33241D, 0.90f);
    addBeam(vec3{-2.86f, 0.12f, -2.42f}, vec3{0.72f, 0.56f, -0.62f}, 0.15f, 0.13f, 0x3F2D22, 0.89f);
    addBeam(vec3{1.64f, 0.49f, 0.92f}, vec3{3.68f, 0.09f, 1.70f}, 0.14f, 0.13f, 0x37271F, 0.91f);
    addBeam(vec3{-4.65f, 0.34f, -2.70f}, vec3{-5.28f, 0.08f, -0.94f}, 0.15f, 0.13f, 0x3C2B21, 0.90f);

    addBeam(vec3{-3.60f, 0.09f, 0.20f}, vec3{-2.12f, 0.56f, 1.48f}, 0.11f, 0.18f, 0x2F231D, 0.92f);
    addBeam(vec3{0.90f, 0.08f, 2.42f}, vec3{2.36f, 0.38f, 1.62f}, 0.10f, 0.17f, 0x35271F, 0.91f);
    addBeam(vec3{-0.62f, 1.01f, 2.88f}, vec3{-0.12f, 0.72f, 3.68f}, 0.11f, 0.16f, 0x30231C, 0.92f);
    addBeam(vec3{-3.02f, 0.11f, 1.90f}, vec3{-2.32f, 0.42f, 3.02f}, 0.12f, 0.16f, 0x3A2920, 0.90f);

    rubbleChunk(vec3{1.02f, 0.20f, 2.02f}, vec3{0.27f, 0.15f, 0.25f}, 0.32f, 0.08f, 0.15f, concreteCols[2], 0.96f);
    rubbleChunk(vec3{2.42f, 0.15f, 1.94f}, vec3{0.25f, 0.12f, 0.22f}, -0.42f, -0.05f, 0.10f, concreteCols[4], 0.96f);
    rubbleChunk(vec3{-2.80f, 0.16f, 2.68f}, vec3{0.25f, 0.13f, 0.24f}, 0.55f, 0.06f, -0.12f, concreteCols[0], 0.97f);

    for (int i = 0; i < 12; ++i) {
        float px = rng.r(-3.0f, 2.4f);
        float pz = rng.r(1.7f, 3.0f);
        float py = 0.055f + rng.r(0.0f, 0.16f);
        int col = brickCols[rng.i(10)];
        looseBrick(vec3{px, py, pz}, rng.r(0.0f, TAU), rng.r(-0.16f, 0.16f), rng.r(-0.16f, 0.16f), rng.r(0.86f, 1.05f), col, rng.chance(0.2f));
    }

    m.X = X0;
}
static void dsHowitzer(MB &m) {
  if (NightMesh::append<grid_placed_dsHowitzer>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(123);
    const float E = 25.0f * PI / 180.0f;
    const vec3 D{std::cos(E), std::sin(E), 0.0f};
    const vec3 B{0.12f, 1.20f, 0.0f};

    auto at = [&](float t) -> vec3 { return B + D * t; };
    auto aimX = [&](const vec3 &p, const vec3 &d) {
        float yaw = (float)std::atan2(-d.z, d.x);
        float pit = (float)std::atan2(d.y, std::sqrt(d.x * d.x + d.z * d.z));
        m.X = X0 * mTrans(p) *
              mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw)) *
              mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, pit));
    };
    auto yawX = [&](const vec3 &p, float yaw) {
        m.X = X0 * mTrans(p) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw));
    };
    auto beamX = [&](const vec3 &a, const vec3 &b) -> float {
        vec3 d = b - a;
        float L = len(d);
        aimX((a + b) * 0.5f, d);
        return L;
    };

    m.X = X0;
    m.st = S(0x30353A, M_METAL, 0.33f, 0.0f, 0.88f);
    m.cyl(at(-0.26f), at(0.06f), 0.215f, 0.205f, 16, true);
    for (int i = 0; i < 9; ++i) {
        float t0 = 0.05f + 0.385f * (float)i;
        float t1 = 0.05f + 0.385f * (float)(i + 1) + 0.012f;
        float u0 = (float)i / 9.0f;
        float u1 = (float)(i + 1) / 9.0f;
        float r0 = 0.154f - 0.054f * u0;
        float r1 = 0.154f - 0.054f * u1;
        m.cyl(at(t0), at(t1), r0, r1, 14, false);
    }
    for (int i = 0; i < 3; ++i) {
        float c = 0.85f + 0.70f * (float)i;
        float rr = 0.158f - 0.012f * (float)i;
        m.cyl(at(c - 0.055f), at(c + 0.055f), rr, rr - 0.003f, 12, true);
    }

    m.st = S(0x3A4044, M_METAL, 0.36f, 0.0f, 0.85f);
    aimX(at(-0.32f), D);
    m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.18f, 0.17f, 0.21f}, 0.03f);
    m.st = S(0x76482E, M_METAL, 0.62f, 0.0f, 0.45f);
    m.cyl(vec3{0.02f, 0.01f, 0.20f}, vec3{0.02f, 0.01f, 0.34f}, 0.045f, 0.045f, 8, true);
    m.cyl(vec3{0.02f, 0.01f, 0.34f}, vec3{-0.18f, -0.14f, 0.47f}, 0.028f, 0.028f, 8, true);
    m.cyl(vec3{-0.18f, -0.14f, 0.47f}, vec3{-0.27f, -0.14f, 0.47f}, 0.042f, 0.042f, 8, true);

    aimX(at(0.92f), D);
    m.st = S(0x4C5636, M_METAL, 0.58f, 0.0f, 0.16f);
    m.roundBox(vec3{0.10f, -0.20f, 0.0f}, vec3{0.68f, 0.07f, 0.27f}, 0.025f);
    m.box(vec3{0.10f, -0.06f, 0.225f}, vec3{0.68f, 0.15f, 0.05f});
    m.box(vec3{0.10f, -0.06f, -0.225f}, vec3{0.68f, 0.15f, 0.05f});
    m.box(vec3{0.10f, -0.09f, 0.13f}, vec3{0.45f, 0.055f, 0.06f});
    m.box(vec3{0.10f, -0.09f, -0.13f}, vec3{0.45f, 0.055f, 0.06f});
    m.box(vec3{0.745f, -0.21f, 0.0f}, vec3{0.055f, 0.09f, 0.35f});
    m.box(vec3{-0.50f, -0.21f, 0.0f}, vec3{0.055f, 0.09f, 0.35f});
    m.st = S(0x575C60, M_METAL, 0.38f, 0.0f, 0.84f);
    m.cyl(vec3{-0.46f, -0.155f, 0.32f}, vec3{0.28f, -0.155f, 0.32f}, 0.07f, 0.07f, 10, true);
    m.cyl(vec3{-0.46f, -0.155f, -0.32f}, vec3{0.28f, -0.155f, -0.32f}, 0.07f, 0.07f, 10, true);
    m.st = S(0xA2A8AC, M_METAL, 0.24f, 0.0f, 0.96f);
    m.cyl(vec3{0.28f, -0.155f, 0.32f}, vec3{0.75f, -0.155f, 0.32f}, 0.038f, 0.038f, 8, true);
    m.cyl(vec3{0.28f, -0.155f, -0.32f}, vec3{0.75f, -0.155f, -0.32f}, 0.038f, 0.038f, 8, true);
    m.st = S(0x3B4246, M_METAL, 0.34f, 0.0f, 0.90f);
    m.cyl(vec3{-0.36f, 0.0f, -0.40f}, vec3{-0.36f, 0.0f, 0.40f}, 0.09f, 0.09f, 12, true);

    const vec3 T = B + D * 0.56f;
    m.X = X0;
    m.cyl(vec3{T.x, T.y, -0.46f}, vec3{T.x, T.y, -0.34f}, 0.10f, 0.10f, 10, true);
    m.cyl(vec3{T.x, T.y, 0.34f}, vec3{T.x, T.y, 0.46f}, 0.10f, 0.10f, 10, true);

    m.st = S(0x30353A, M_METAL, 0.33f, 0.0f, 0.88f);
    m.cyl(at(3.50f), at(3.93f), 0.105f, 0.112f, 14, true);
    m.cyl(at(3.55f), at(3.61f), 0.185f, 0.185f, 14, true);
    m.cyl(at(3.66f), at(3.72f), 0.190f, 0.190f, 14, true);
    m.cyl(at(3.77f), at(3.83f), 0.180f, 0.180f, 14, true);
    m.cyl(at(3.88f), at(3.95f), 0.150f, 0.145f, 14, true);
    m.st = S(0x101314, M_PLAIN, 0.75f, 0.0f, 0.15f);
    aimX(at(3.635f), D);
    m.box(vec3{0.0f, 0.0f, 0.135f}, vec3{0.03f, 0.055f, 0.05f});
    m.box(vec3{0.0f, 0.0f, -0.135f}, vec3{0.03f, 0.055f, 0.05f});
    aimX(at(3.745f), D);
    m.box(vec3{0.0f, 0.0f, 0.135f}, vec3{0.03f, 0.055f, 0.05f});
    m.box(vec3{0.0f, 0.0f, -0.135f}, vec3{0.03f, 0.055f, 0.05f});

    m.X = X0;
    m.st = S(0x4C5636, M_METAL, 0.56f, 0.0f, 0.18f);
    m.box(vec3{0.955f, 0.80f, 0.0f}, vec3{0.035f, 0.42f, 0.78f});
    m.box(vec3{0.955f, 1.57f, 0.55f}, vec3{0.035f, 0.37f, 0.24f});
    m.box(vec3{0.955f, 1.57f, -0.55f}, vec3{0.035f, 0.37f, 0.24f});
    m.box(vec3{0.955f, 2.01f, 0.0f}, vec3{0.035f, 0.09f, 0.79f});
    yawX(vec3{0.90f, 1.22f, 0.985f}, -0.26f);
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.035f, 0.78f, 0.21f});
    yawX(vec3{0.90f, 1.22f, -0.985f}, 0.26f);
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.035f, 0.78f, 0.21f});

    m.X = X0;
    m.st = S(0x404A33, M_METAL, 0.60f, 0.0f, 0.20f);
    m.box(vec3{0.995f, 0.72f, 0.0f}, vec3{0.018f, 0.025f, 0.72f});
    m.box(vec3{0.995f, 1.04f, 0.0f}, vec3{0.018f, 0.025f, 0.72f});
    m.box(vec3{0.995f, 1.57f, 0.66f}, vec3{0.018f, 0.31f, 0.022f});
    m.box(vec3{0.995f, 1.57f, -0.66f}, vec3{0.018f, 0.31f, 0.022f});
    m.st = S(0x1B2428, M_PLAIN, 0.25f, 0.0f, 0.40f);
    m.box(vec3{1.005f, 1.70f, 0.51f}, vec3{0.020f, 0.08f, 0.11f});
    m.box(vec3{1.005f, 1.70f, -0.51f}, vec3{0.020f, 0.08f, 0.11f});

    m.st = S(0x7A7E7E, M_METAL, 0.45f, 0.0f, 0.80f);
    m.cyl(vec3{0.985f, 0.56f, 0.66f}, vec3{1.018f, 0.56f, 0.66f}, 0.022f, 0.022f, 6, true);
    m.cyl(vec3{0.985f, 0.56f, -0.66f}, vec3{1.018f, 0.56f, -0.66f}, 0.022f, 0.022f, 6, true);
    m.cyl(vec3{0.985f, 1.08f, 0.66f}, vec3{1.018f, 1.08f, 0.66f}, 0.022f, 0.022f, 6, true);
    m.cyl(vec3{0.985f, 1.08f, -0.66f}, vec3{1.018f, 1.08f, -0.66f}, 0.022f, 0.022f, 6, true);
    m.cyl(vec3{0.985f, 1.80f, 0.37f}, vec3{1.018f, 1.80f, 0.37f}, 0.022f, 0.022f, 6, true);
    m.cyl(vec3{0.985f, 1.80f, -0.37f}, vec3{1.018f, 1.80f, -0.37f}, 0.022f, 0.022f, 6, true);
    m.cyl(vec3{0.985f, 1.34f, 0.73f}, vec3{1.018f, 1.34f, 0.73f}, 0.022f, 0.022f, 6, true);
    m.cyl(vec3{0.985f, 1.34f, -0.73f}, vec3{1.018f, 1.34f, -0.73f}, 0.022f, 0.022f, 6, true);
    m.cyl(vec3{0.985f, 2.01f, 0.40f}, vec3{1.018f, 2.01f, 0.40f}, 0.022f, 0.022f, 6, true);
    m.cyl(vec3{0.985f, 2.01f, -0.40f}, vec3{1.018f, 2.01f, -0.40f}, 0.022f, 0.022f, 6, true);
    yawX(vec3{0.90f, 1.22f, 0.985f}, -0.26f);
    m.cyl(vec3{0.03f, 0.45f, 0.0f}, vec3{0.06f, 0.45f, 0.0f}, 0.022f, 0.022f, 6, true);
    m.cyl(vec3{0.03f, -0.35f, 0.0f}, vec3{0.06f, -0.35f, 0.0f}, 0.022f, 0.022f, 6, true);
    yawX(vec3{0.90f, 1.22f, -0.985f}, 0.26f);
    m.cyl(vec3{0.03f, 0.45f, 0.0f}, vec3{0.06f, 0.45f, 0.0f}, 0.022f, 0.022f, 6, true);
    m.cyl(vec3{0.03f, -0.35f, 0.0f}, vec3{0.06f, -0.35f, 0.0f}, 0.022f, 0.022f, 6, true);

    m.X = X0;
    m.st = S(0x424C38, M_METAL, 0.58f, 0.0f, 0.20f);
    m.box(vec3{0.885f, 0.62f, 0.0f}, vec3{0.04f, 0.06f, 0.70f});
    float Lsr = beamX(vec3{0.54f, 0.80f, 0.30f}, vec3{0.86f, 0.66f, 0.56f});
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{Lsr * 0.5f, 0.055f, 0.045f});
    float Lsl = beamX(vec3{0.54f, 0.80f, -0.30f}, vec3{0.86f, 0.66f, -0.56f});
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{Lsl * 0.5f, 0.055f, 0.045f});
    m.X = X0;
    m.st = S(0x555B5E, M_METAL, 0.40f, 0.0f, 0.80f);
    m.cyl(vec3{0.56f, 1.06f, 0.29f}, vec3{0.935f, 1.60f, 0.50f}, 0.032f, 0.032f, 8, true);
    m.cyl(vec3{0.56f, 1.06f, -0.29f}, vec3{0.935f, 1.60f, -0.50f}, 0.032f, 0.032f, 8, true);

    m.X = X0;
    m.st = S(0x4B5437, M_METAL, 0.60f, 0.0f, 0.16f);
    m.roundBox(vec3{0.26f, 0.77f, 0.0f}, vec3{0.36f, 0.115f, 0.34f}, 0.035f);
    m.st = S(0x3B4144, M_METAL, 0.42f, 0.0f, 0.80f);
    m.box(vec3{0.28f, 0.68f, 0.0f}, vec3{0.20f, 0.11f, 0.22f});
    m.cyl(vec3{0.28f, 0.60f, -0.80f}, vec3{0.28f, 0.60f, 0.80f}, 0.085f, 0.085f, 12, true);
    m.box(vec3{0.28f, 0.64f, 0.37f}, vec3{0.12f, 0.12f, 0.055f});
    m.box(vec3{0.28f, 0.64f, -0.37f}, vec3{0.12f, 0.12f, 0.055f});
    m.st = S(0x444E36, M_METAL, 0.55f, 0.0f, 0.20f);
    m.cyl(vec3{0.28f, 0.86f, 0.0f}, vec3{0.28f, 1.00f, 0.0f}, 0.40f, 0.40f, 16, true);
    m.st = S(0x2C3134, M_METAL, 0.45f, 0.0f, 0.75f);
    for (int k = 0; k < 3; ++k) {
        float a = PI + (float)(k - 1) * 0.55f;
        float bx = 0.28f + 0.35f * std::cos(a);
        float bz = 0.35f * std::sin(a);
        m.box(vec3{bx, 1.015f, bz}, vec3{0.032f, 0.015f, 0.032f});
    }
    m.st = S(0x495235, M_METAL, 0.58f, 0.0f, 0.17f);
    m.box(vec3{0.45f, 1.047f, 0.0f}, vec3{0.21f, 0.047f, 0.34f});
    m.box(vec3{T.x, 1.275f, 0.30f}, vec3{0.11f, 0.205f, 0.06f});
    m.box(vec3{T.x, 1.275f, -0.30f}, vec3{0.11f, 0.205f, 0.06f});

    for (int s = -1; s <= 1; s += 2) {
        float zc = 0.92f * (float)s;
        m.X = X0;
        m.st = S(0x151515, M_RUBBER, 0.90f, 0.0f, 0.0f);
        std::vector<vec3> pp;
        const int N = 18;
        for (int i = 0; i <= N + 1; ++i) {
            float a = ((float)i - 0.5f) * TAU / (float)N;
            pp.push_back(vec3{0.28f + 0.46f * std::cos(a), 0.60f + 0.46f * std::sin(a), zc});
        }
        m.tube(pp, 0.14f, 7);
        for (int k = 0; k < 12; ++k) {
            float a = (float)k * TAU / 12.0f + rng.r(-0.02f, 0.02f);
            vec3 rd{std::cos(a), std::sin(a), 0.0f};
            vec3 cp = vec3{0.28f, 0.60f, zc} + rd * 0.585f;
            aimX(cp, rd);
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.025f, 0.045f, 0.115f});
        }
        m.X = X0;
        m.st = S(0x3B4145, M_METAL, 0.42f, 0.0f, 0.82f);
        m.cyl(vec3{0.28f, 0.60f, zc - 0.13f}, vec3{0.28f, 0.60f, zc + 0.13f}, 0.335f, 0.335f, 14, true);
        m.cyl(vec3{0.28f, 0.60f, zc - 0.20f}, vec3{0.28f, 0.60f, zc + 0.20f}, 0.13f, 0.13f, 10, true);
        m.st = S(0x4D5A38, M_METAL, 0.55f, 0.0f, 0.25f);
        m.cyl(vec3{0.28f, 0.60f, zc + (float)s * 0.20f},
              vec3{0.28f, 0.60f, zc + (float)s * 0.28f}, 0.095f, 0.075f, 10, true);
        m.st = S(0x686D6F, M_METAL, 0.40f, 0.0f, 0.80f);
        for (int k = 0; k < 4; ++k) {
            float a = (float)k * TAU / 4.0f + 0.4f;
            float bx = 0.28f + 0.24f * std::cos(a);
            float by = 0.60f + 0.24f * std::sin(a);
            m.cyl(vec3{bx, by, zc + (float)s * 0.12f},
                  vec3{bx, by, zc + (float)s * 0.165f}, 0.028f, 0.028f, 6, true);
        }
    }

    m.X = X0;
    for (int s = -1; s <= 1; s += 2) {
        vec3 a0{-0.12f, 0.72f, 0.30f * (float)s};
        vec3 mid{-1.62f, 0.43f, 0.82f * (float)s};
        vec3 end{-3.16f, 0.21f, 1.38f * (float)s};

        m.st = S(0x3E4447, M_METAL, 0.45f, 0.0f, 0.78f);
        m.cyl(vec3{-0.12f, 0.57f, 0.31f * (float)s},
              vec3{-0.12f, 0.93f, 0.31f * (float)s}, 0.09f, 0.09f, 10, true);

        m.st = S(0x4A5336, M_METAL, 0.63f, 0.0f, 0.16f);
        float Li = beamX(a0, mid);
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{Li * 0.5f, 0.085f, 0.105f});
        m.box(vec3{0.0f, 0.093f, 0.0f}, vec3{Li * 0.5f, 0.018f, 0.12f});
        m.st = S(0x6B442D, M_METAL, 0.70f, 0.0f, 0.30f);
        m.box(vec3{0.0f, -0.093f, 0.0f}, vec3{Li * 0.5f, 0.018f, 0.12f});

        m.st = S(0x4A5336, M_METAL, 0.63f, 0.0f, 0.16f);
        float Lo = beamX(mid, end);
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{Lo * 0.5f, 0.07f, 0.085f});
        m.box(vec3{0.0f, 0.078f, 0.0f}, vec3{Lo * 0.5f, 0.016f, 0.098f});
        m.st = S(0x6B442D, M_METAL, 0.70f, 0.0f, 0.30f);
        m.box(vec3{0.0f, -0.078f, 0.0f}, vec3{Lo * 0.5f, 0.016f, 0.098f});

        m.X = X0;
        m.st = S(0x3E4447, M_METAL, 0.45f, 0.0f, 0.78f);
        m.cyl(vec3{mid.x, 0.27f, mid.z}, vec3{mid.x, 0.59f, mid.z}, 0.08f, 0.08f, 10, true);

        beamX(a0, mid);
        std::vector<vec3> hp;
        hp.push_back(vec3{-0.10f, 0.10f, 0.0f});
        hp.push_back(vec3{-0.10f, 0.175f, 0.0f});
        hp.push_back(vec3{0.10f, 0.175f, 0.0f});
        hp.push_back(vec3{0.10f, 0.10f, 0.0f});
        m.tube(hp, 0.018f, 6);

        float yaw = (float)std::atan2(-(end.z - mid.z), end.x - mid.x);
        yawX(vec3{end.x, 0.19f, end.z}, yaw);
        m.st = S(0x4A5336, M_METAL, 0.62f, 0.0f, 0.18f);
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.06f, 0.19f, 0.34f}, 0.025f);
        m.st = S(0x62402C, M_METAL, 0.72f, 0.0f, 0.35f);
        m.box(vec3{-0.075f, -0.02f, 0.17f}, vec3{0.035f, 0.14f, 0.035f});
        m.box(vec3{-0.075f, -0.02f, -0.17f}, vec3{0.035f, 0.14f, 0.035f});
        m.box(vec3{-0.06f, -0.13f, 0.0f}, vec3{0.09f, 0.06f, 0.26f});
        m.st = S(0x3E4447, M_METAL, 0.45f, 0.0f, 0.78f);
        m.cyl(vec3{0.0f, 0.02f, -0.23f}, vec3{0.0f, 0.02f, 0.23f}, 0.06f, 0.06f, 10, true);
    }

    m.X = X0;
    m.st = S(0x3B4043, M_METAL, 0.48f, 0.0f, 0.78f);
    m.cyl(vec3{-0.945f, 0.54f, -0.59f}, vec3{-0.945f, 0.54f, 0.59f}, 0.035f, 0.035f, 8, false);
    m.cyl(vec3{-0.69f, 0.61f, -0.50f}, vec3{-1.14f, 0.52f, 0.65f}, 0.025f, 0.025f, 6, false);
    m.cyl(vec3{-0.69f, 0.61f, 0.50f}, vec3{-1.14f, 0.52f, -0.65f}, 0.025f, 0.025f, 6, false);

    m.st = S(0x3F4649, M_METAL, 0.46f, 0.0f, 0.76f);
    m.box(vec3{0.46f, 1.05f, -0.42f}, vec3{0.11f, 0.12f, 0.07f});
    m.cyl(vec3{0.46f, 1.05f, -0.49f}, vec3{0.46f, 1.05f, -0.73f}, 0.022f, 0.022f, 8, true);
    m.st = S(0x3A4132, M_METAL, 0.55f, 0.0f, 0.25f);
    {
        std::vector<vec3> rp;
        const int N = 10;
        for (int i = 0; i <= N + 1; ++i) {
            float a = ((float)i - 0.5f) * TAU / (float)N;
            rp.push_back(vec3{0.46f + 0.19f * std::cos(a), 1.05f + 0.19f * std::sin(a), -0.74f});
        }
        m.tube(rp, 0.020f, 6);
    }
    m.st = S(0x30363A, M_METAL, 0.40f, 0.0f, 0.80f);
    m.cyl(vec3{0.46f, 1.05f, -0.78f}, vec3{0.46f, 1.05f, -0.70f}, 0.055f, 0.055f, 8, true);
    for (int k = 0; k < 3; ++k) {
        float a = 0.35f + (float)k * TAU / 3.0f;
        m.cyl(vec3{0.46f, 1.05f, -0.74f},
              vec3{0.46f + 0.19f * std::cos(a), 1.05f + 0.19f * std::sin(a), -0.74f},
              0.013f, 0.013f, 6, false);
    }
    float ga = 0.8f;
    float gx = 0.46f + 0.19f * std::cos(ga);
    float gy = 1.05f + 0.19f * std::sin(ga);
    m.st = S(0x151515, M_GRIP, 0.85f, 0.0f, 0.0f);
    m.cyl(vec3{gx, gy, -0.74f}, vec3{gx, gy, -0.89f}, 0.022f, 0.022f, 8, true);

    m.st = S(0x3F4649, M_METAL, 0.46f, 0.0f, 0.76f);
    m.box(vec3{-0.04f, 0.97f, 0.40f}, vec3{0.12f, 0.12f, 0.09f});
    m.cyl(vec3{-0.04f, 0.97f, 0.49f}, vec3{-0.04f, 0.97f, 0.73f}, 0.022f, 0.022f, 8, true);
    m.st = S(0x3A4132, M_METAL, 0.55f, 0.0f, 0.25f);
    {
        std::vector<vec3> rp;
        const int N = 10;
        for (int i = 0; i <= N + 1; ++i) {
            float a = ((float)i - 0.5f) * TAU / (float)N;
            rp.push_back(vec3{-0.04f + 0.21f * std::cos(a), 0.97f + 0.21f * std::sin(a), 0.74f});
        }
        m.tube(rp, 0.020f, 6);
    }
    m.st = S(0x30363A, M_METAL, 0.40f, 0.0f, 0.80f);
    m.cyl(vec3{-0.04f, 0.97f, 0.70f}, vec3{-0.04f, 0.97f, 0.78f}, 0.055f, 0.055f, 8, true);
    for (int k = 0; k < 3; ++k) {
        float a = -0.2f + (float)k * TAU / 3.0f;
        m.cyl(vec3{-0.04f, 0.97f, 0.74f},
              vec3{-0.04f + 0.21f * std::cos(a), 0.97f + 0.21f * std::sin(a), 0.74f},
              0.013f, 0.013f, 6, false);
    }
    float ta = -0.6f;
    float tx = -0.04f + 0.21f * std::cos(ta);
    float ty = 0.97f + 0.21f * std::sin(ta);
    m.st = S(0x151515, M_GRIP, 0.85f, 0.0f, 0.0f);
    m.cyl(vec3{tx, ty, 0.74f}, vec3{tx, ty, 0.89f}, 0.022f, 0.022f, 8, true);

    auto lieShell = [&](float y, float z) {
        float x0 = -1.66f;
        m.st = S(0xB58A3C, M_METAL, 0.38f, 0.0f, 0.80f);
        m.cyl(vec3{x0, y, z}, vec3{x0 + 0.38f, y, z}, 0.085f, 0.085f, 10, true);
        m.st = S(0xB36B36, M_METAL, 0.42f, 0.0f, 0.65f);
        m.cyl(vec3{x0 + 0.36f, y, z}, vec3{x0 + 0.40f, y, z}, 0.092f, 0.092f, 10, false);
        m.st = S(0x5D6040, M_METAL, 0.58f, 0.0f, 0.20f);
        m.cyl(vec3{x0 + 0.38f, y, z}, vec3{x0 + 0.64f, y, z}, 0.090f, 0.090f, 10, false);
        m.cyl(vec3{x0 + 0.63f, y, z}, vec3{x0 + 0.74f, y, z}, 0.090f, 0.062f, 10, false);
        m.cyl(vec3{x0 + 0.73f, y, z}, vec3{x0 + 0.82f, y, z}, 0.062f, 0.020f, 10, true);
    };
    float dy = 0.176f * 0.8660254f;
    lieShell(0.09f, 1.680f);
    lieShell(0.09f, 1.856f);
    lieShell(0.09f, 2.032f);
    lieShell(0.09f + dy, 1.768f);
    lieShell(0.09f + dy, 1.944f);
    lieShell(0.09f + 2.0f * dy, 1.856f);

    auto openCrate = [&](const vec3 &pos, float yaw) {
        yawX(pos, yaw);
        m.st = S(0x8A6A44, M_PLAIN, 0.82f, 0.0f, 0.0f);
        m.box(vec3{0.0f, 0.06f, 0.0f}, vec3{0.37f, 0.03f, 0.23f});
        m.box(vec3{0.0f, 0.03f, 0.16f}, vec3{0.38f, 0.03f, 0.035f});
        m.box(vec3{0.0f, 0.03f, -0.16f}, vec3{0.38f, 0.03f, 0.035f});
        for (int s = -1; s <= 1; s += 2) {
            float zz = 0.225f * (float)s;
            m.box(vec3{0.0f, 0.155f, zz}, vec3{0.37f, 0.07f, 0.02f});
            m.box(vec3{0.0f, 0.29f, zz}, vec3{0.37f, 0.055f, 0.02f});
        }
        for (int s = -1; s <= 1; s += 2) {
            float xx = 0.355f * (float)s;
            m.box(vec3{xx, 0.155f, 0.0f}, vec3{0.02f, 0.07f, 0.205f});
            m.box(vec3{xx, 0.29f, 0.0f}, vec3{0.02f, 0.055f, 0.205f});
        }
        for (int sx = -1; sx <= 1; sx += 2) {
            for (int sz = -1; sz <= 1; sz += 2) {
                m.box(vec3{0.345f * (float)sx, 0.21f, 0.215f * (float)sz},
                      vec3{0.025f, 0.155f, 0.025f});
            }
        }
        m.box(vec3{0.0f, 0.36f, 0.225f}, vec3{0.38f, 0.02f, 0.025f});
        m.box(vec3{0.0f, 0.36f, -0.225f}, vec3{0.38f, 0.02f, 0.025f});
        m.box(vec3{0.36f, 0.36f, 0.0f}, vec3{0.02f, 0.02f, 0.23f});
        m.box(vec3{-0.36f, 0.36f, 0.0f}, vec3{0.02f, 0.02f, 0.23f});
        m.st = S(0x555B5E, M_METAL, 0.50f, 0.0f, 0.70f);
        for (int sx = -1; sx <= 1; sx += 2) {
            for (int sz = -1; sz <= 1; sz += 2) {
                m.box(vec3{0.20f * (float)sx, 0.30f, 0.238f * (float)sz},
                      vec3{0.035f, 0.045f, 0.009f});
            }
        }
        m.st = S(0xD8D0AE, M_PLAIN, 0.80f, 0.0f, 0.0f);
        m.box(vec3{0.0f, 0.16f, 0.241f}, vec3{0.13f, 0.04f, 0.006f});
        m.box(vec3{0.0f, 0.16f, -0.241f}, vec3{0.13f, 0.04f, 0.006f});
        for (int k = -1; k <= 1; ++k) {
            float sx = 0.24f * (float)k;
            m.st = S(0xB58A3C, M_METAL, 0.38f, 0.0f, 0.80f);
            m.cyl(vec3{sx, 0.086f, 0.0f}, vec3{sx, 0.44f, 0.0f}, 0.085f, 0.085f, 8, false);
            m.st = S(0xB36B36, M_METAL, 0.42f, 0.0f, 0.65f);
            m.cyl(vec3{sx, 0.43f, 0.0f}, vec3{sx, 0.47f, 0.0f}, 0.091f, 0.091f, 8, false);
            m.st = S(0x5D6040, M_METAL, 0.58f, 0.0f, 0.20f);
            m.cyl(vec3{sx, 0.46f, 0.0f}, vec3{sx, 0.66f, 0.0f}, 0.089f, 0.089f, 8, false);
            m.cyl(vec3{sx, 0.65f, 0.0f}, vec3{sx, 0.77f, 0.0f}, 0.089f, 0.060f, 8, false);
            m.cyl(vec3{sx, 0.76f, 0.0f}, vec3{sx, 0.855f, 0.0f}, 0.060f, 0.018f, 8, true);
        }
    };
    openCrate(vec3{-2.34f, 0.0f, 1.75f}, -0.18f);
    openCrate(vec3{0.42f, 0.0f, 1.78f}, 0.22f);

    m.X = X0;
}
static void dsBunker(MB &m) {
  if (NightMesh::append<grid_placed_dsBunker>(m, 123u)) return;
    Rng r(123);
    const mat4 X0 = m.X;
    m.X = X0;

    auto form = [&](vec3 c, vec3 h, int col) {
        m.X = X0;
        m.st = S(col, M_STONE, 0.98f, 0.0f, 0.0f);
        m.box(c, h);
    };
    auto rockChunk = [&](vec3 c, vec3 h, vec3 axis, float ang, int col) {
        m.st = S(col, M_ROCK, 0.98f, 0.0f, 0.0f);
        m.X = X0 * mTrans(c) * mQuat(qaxis(axis, ang));
        m.box(vec3{0.0f, 0.0f, 0.0f}, h);
        m.X = X0;
    };
    auto rod = [&](std::vector<vec3> pts, float rad) {
        m.X = X0;
        m.st = S(0x74412a, M_METAL, 0.82f, 0.0f, 0.35f);
        m.tube(pts, rad, 6);
    };

    m.st = S(0x8b867a, M_STONE, 0.96f, 0.0f, 0.0f);

    m.box(vec3{0.0f, 1.125f, 3.225f}, vec3{2.45f, 1.125f, 0.275f});
    m.box(vec3{0.0f, 1.125f, -3.225f}, vec3{2.45f, 1.125f, 0.275f});

    m.box(vec3{2.585f, 0.58f, 0.0f}, vec3{0.135f, 0.58f, 3.50f});
    m.box(vec3{2.86f, 0.58f, -0.21f}, vec3{0.14f, 0.58f, 3.29f});
    m.box(vec3{2.86f, 0.175f, 3.29f}, vec3{0.14f, 0.175f, 0.21f});
    m.box(vec3{2.86f, 1.055f, 3.29f}, vec3{0.14f, 0.105f, 0.21f});

    m.box(vec3{2.725f, 1.38f, -2.825f}, vec3{0.275f, 0.22f, 0.675f});
    m.box(vec3{2.725f, 1.38f, 2.825f}, vec3{0.275f, 0.22f, 0.675f});
    m.box(vec3{2.725f, 1.925f, 0.0f}, vec3{0.275f, 0.325f, 3.50f});

    m.box(vec3{-2.575f, 1.125f, -2.16f}, vec3{0.125f, 1.125f, 1.34f});
    m.box(vec3{-2.85f, 1.125f, -1.95f}, vec3{0.15f, 1.125f, 1.13f});
    m.box(vec3{-2.85f, 0.775f, -3.29f}, vec3{0.15f, 0.775f, 0.21f});
    m.box(vec3{-2.85f, 2.185f, -3.29f}, vec3{0.15f, 0.065f, 0.21f});
    m.box(vec3{-2.725f, 1.125f, 2.16f}, vec3{0.275f, 1.125f, 1.34f});
    m.box(vec3{-2.725f, 2.135f, 0.0f}, vec3{0.275f, 0.115f, 0.82f});

    m.st = S(0x807b70, M_STONE, 0.95f, 0.0f, 0.0f);
    m.roundBox(vec3{0.0f, 2.425f, 0.0f}, vec3{3.0f, 0.175f, 3.5f}, 0.07f);

    m.st = S(0x6e695f, M_STONE, 0.97f, 0.0f, 0.0f);
    m.roundBox(vec3{0.0f, 0.07f, 0.0f}, vec3{3.05f, 0.07f, 3.55f}, 0.04f);
    m.box(vec3{-3.16f, 0.07f, -0.18f}, vec3{0.14f, 0.07f, 1.0f});

    form(vec3{3.006f, 0.30f, 0.0f}, vec3{0.006f, 0.016f, 3.40f}, 0x625d54);
    form(vec3{3.006f, 0.62f, -0.19f}, vec3{0.006f, 0.016f, 3.21f}, 0x625d54);
    form(vec3{3.006f, 1.04f, 0.0f}, vec3{0.006f, 0.016f, 3.40f}, 0x625d54);
    for (int k = 0; k < 7; k++) {
        float z = -2.9f + 1.0f * (float)k;
        form(vec3{3.008f, 0.645f, z}, vec3{0.007f, 0.495f, 0.016f}, 0x6f695f);
    }
    form(vec3{3.006f, 1.38f, -2.825f}, vec3{0.006f, 0.016f, 0.575f}, 0x625d54);
    form(vec3{3.006f, 1.38f, 2.825f}, vec3{0.006f, 0.016f, 0.575f}, 0x625d54);
    form(vec3{3.006f, 1.80f, 0.0f}, vec3{0.006f, 0.016f, 3.40f}, 0x625d54);
    form(vec3{3.006f, 2.10f, 0.0f}, vec3{0.006f, 0.016f, 3.40f}, 0x625d54);
    form(vec3{3.008f, 1.70f, -2.90f}, vec3{0.007f, 0.50f, 0.016f}, 0x6f695f);
    form(vec3{3.008f, 1.70f, 2.90f}, vec3{0.007f, 0.50f, 0.016f}, 0x6f695f);
    for (int k = -2; k <= 2; k++) {
        float z = 0.95f * (float)k;
        form(vec3{3.008f, 1.94f, z}, vec3{0.007f, 0.26f, 0.016f}, 0x6f695f);
    }

    for (int side = -1; side <= 1; side += 2) {
        float sf = (float)side;
        for (int k = 0; k < 4; k++) {
            float y = 0.58f + 0.48f * (float)k;
            form(vec3{0.0f, y, sf * 3.5f + sf * 0.006f},
                 vec3{2.65f, 0.016f, 0.006f}, (k & 1) ? 0x6c665c : 0x625d54);
        }
        for (int k = 0; k < 4; k++) {
            float x = -1.95f + 1.30f * (float)k;
            form(vec3{x, 1.18f, sf * 3.5f + sf * 0.008f},
                 vec3{0.016f, 1.03f, 0.007f}, 0x6f695f);
        }
    }

    for (int k = 0; k < 3; k++) {
        float y = 0.42f + 0.46f * (float)k;
        int col = (k & 1) ? 0x6c665c : 0x625d54;
        form(vec3{-3.006f, y, -2.19f}, vec3{0.006f, 0.016f, 1.21f}, col);
        form(vec3{-3.006f, y, 2.19f}, vec3{0.006f, 0.016f, 1.21f}, col);
    }
    form(vec3{-3.006f, 1.80f, -2.00f}, vec3{0.006f, 0.016f, 1.02f}, 0x625d54);
    form(vec3{-3.006f, 1.80f, 2.19f}, vec3{0.006f, 0.016f, 1.21f}, 0x625d54);
    form(vec3{-3.006f, 2.15f, 0.0f}, vec3{0.006f, 0.016f, 3.40f}, 0x625d54);
    {
        const float rz[4] = {-2.60f, -1.25f, 1.25f, 2.60f};
        for (int k = 0; k < 4; k++) {
            form(vec3{-3.008f, 1.18f, rz[k]}, vec3{0.007f, 1.03f, 0.016f}, 0x6f695f);
        }
    }

    m.st = S(0x777267, M_STONE, 0.95f, 0.0f, 0.0f);
    m.roundBox(vec3{3.025f, 1.14f, 0.0f}, vec3{0.055f, 0.045f, 2.30f}, 0.025f);
    m.roundBox(vec3{3.025f, 1.625f, 0.0f}, vec3{0.045f, 0.035f, 2.30f}, 0.020f);

    form(vec3{3.004f, 0.52f, 1.45f}, vec3{0.005f, 0.17f, 0.20f}, 0x696359);
    form(vec3{3.004f, 0.88f, -2.55f}, vec3{0.005f, 0.13f, 0.12f}, 0x696359);
    form(vec3{3.004f, 0.98f, 0.62f}, vec3{0.005f, 0.10f, 0.09f}, 0x696359);
    form(vec3{1.85f, 1.58f, 3.504f}, vec3{0.065f, 0.23f, 0.006f}, 0x676259);
    form(vec3{-1.72f, 1.72f, -3.504f}, vec3{0.055f, 0.20f, 0.006f}, 0x676259);

    form(vec3{3.004f, 0.17f, 3.20f}, vec3{0.006f, 0.14f, 0.055f}, 0x7a4c32);
    form(vec3{3.004f, 0.14f, 3.38f}, vec3{0.006f, 0.11f, 0.035f}, 0x7a4c32);
    form(vec3{-3.004f, 1.20f, -3.25f}, vec3{0.006f, 0.22f, 0.055f}, 0x784a31);
    form(vec3{-3.004f, 1.16f, -3.39f}, vec3{0.006f, 0.18f, 0.035f}, 0x784a31);
    form(vec3{-2.84f, 1.25f, -3.504f}, vec3{0.06f, 0.22f, 0.006f}, 0x784a31);
    form(vec3{1.63f, 2.603f, -1.72f}, vec3{0.20f, 0.004f, 0.05f}, 0x704a33);
    form(vec3{-1.90f, 2.603f, 2.44f}, vec3{0.06f, 0.004f, 0.22f}, 0x704a33);

    rockChunk(vec3{2.78f, 0.62f, 3.13f}, vec3{0.055f, 0.09f, 0.06f},
              vec3{0.0f, 1.0f, 0.0f}, 0.25f, 0x9a9488);
    rockChunk(vec3{2.80f, 0.405f, 3.30f}, vec3{0.075f, 0.06f, 0.09f},
              vec3{0.0f, 1.0f, 0.0f}, 0.30f, 0x8f897d);
    rockChunk(vec3{2.82f, 0.895f, 3.34f}, vec3{0.07f, 0.055f, 0.085f},
              vec3{0.0f, 1.0f, 0.0f}, -0.20f, 0x9a9488);
    rockChunk(vec3{2.77f, 0.82f, 3.23f}, vec3{0.05f, 0.07f, 0.08f},
              vec3{0.0f, 1.0f, 0.0f}, -0.25f, 0x8f897d);

    rockChunk(vec3{-2.86f, 1.61f, -3.24f}, vec3{0.08f, 0.07f, 0.09f},
              vec3{0.0f, 1.0f, 0.0f}, 0.30f, 0x9a9488);
    rockChunk(vec3{-2.84f, 2.065f, -3.30f}, vec3{0.07f, 0.06f, 0.085f},
              vec3{0.0f, 1.0f, 0.0f}, -0.25f, 0x8f897d);
    rockChunk(vec3{-2.735f, 1.83f, -3.20f}, vec3{0.045f, 0.08f, 0.075f},
              vec3{0.0f, 1.0f, 0.0f}, 0.20f, 0x9a9488);
    rockChunk(vec3{-2.88f, 1.95f, -3.10f}, vec3{0.08f, 0.07f, 0.055f},
              vec3{0.0f, 1.0f, 0.0f}, 0.15f, 0x8f897d);

    rod(std::vector<vec3>{
        vec3{2.68f, 0.48f, 3.18f}, vec3{3.02f, 0.48f, 3.18f},
        vec3{3.12f, 0.55f, 3.22f}, vec3{3.20f, 0.68f, 3.22f}}, 0.018f);
    rod(std::vector<vec3>{
        vec3{2.68f, 0.62f, 3.34f}, vec3{3.04f, 0.62f, 3.34f},
        vec3{3.13f, 0.60f, 3.38f}, vec3{3.16f, 0.74f, 3.42f}}, 0.017f);
    rod(std::vector<vec3>{
        vec3{2.68f, 0.42f, 3.42f}, vec3{2.86f, 0.42f, 3.42f},
        vec3{2.98f, 0.50f, 3.42f}, vec3{3.08f, 0.66f, 3.44f},
        vec3{3.08f, 0.86f, 3.44f}}, 0.017f);
    rod(std::vector<vec3>{
        vec3{2.68f, 0.86f, 3.20f}, vec3{3.05f, 0.86f, 3.20f},
        vec3{3.16f, 0.92f, 3.24f}, vec3{3.20f, 1.02f, 3.28f}}, 0.016f);

    rod(std::vector<vec3>{
        vec3{-2.66f, 1.72f, -3.20f}, vec3{-3.04f, 1.72f, -3.20f},
        vec3{-3.14f, 1.66f, -3.24f}, vec3{-3.18f, 1.54f, -3.26f}}, 0.018f);
    rod(std::vector<vec3>{
        vec3{-2.66f, 1.94f, -3.35f}, vec3{-3.02f, 1.94f, -3.35f},
        vec3{-3.10f, 1.99f, -3.30f}, vec3{-3.12f, 2.10f, -3.28f}}, 0.017f);
    rod(std::vector<vec3>{
        vec3{-2.88f, 1.84f, -3.04f}, vec3{-2.88f, 1.84f, -3.34f},
        vec3{-2.94f, 1.80f, -3.46f}, vec3{-2.98f, 1.68f, -3.52f}}, 0.017f);
    rod(std::vector<vec3>{
        vec3{-2.82f, 2.02f, -3.04f}, vec3{-2.82f, 2.02f, -3.34f},
        vec3{-2.78f, 2.07f, -3.44f}}, 0.016f);

    auto craterX = [&](float x, float sgn, float y, float z, float rad) {
        m.X = X0;
        m.st = S(0x6d675c, M_STONE, 0.98f, 0.0f, 0.0f);
        m.cyl(vec3{x, y, z}, vec3{x + sgn * 0.018f, y, z},
              rad * 0.98f, rad * 0.78f, 12, true);
        m.st = S(0x2f2c27, M_STONE, 0.99f, 0.0f, 0.0f);
        m.cyl(vec3{x + sgn * 0.017f, y, z}, vec3{x + sgn * 0.025f, y, z},
              rad * 0.62f, rad * 0.42f, 10, true);
        for (int i = 0; i < 6; i++) {
            float a = TAU * ((float)i / 6.0f) + r.r(-0.25f, 0.25f);
            float rr = rad * 0.98f;
            vec3 c{x + sgn * 0.014f, y + sinf(a) * rr, z + cosf(a) * rr};
            m.st = S((i & 1) ? 0x9a9488 : 0x8f897d, M_ROCK, 0.98f, 0.0f, 0.0f);
            m.X = X0 * mTrans(c) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, a));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.014f, rad * 0.15f, rad * 0.24f});
        }
        m.X = X0;
        m.st = S(0x4b463f, M_STONE, 0.99f, 0.0f, 0.0f);
        for (int i = 0; i < 4; i++) {
            float a = TAU * ((float)i / 4.0f) + r.r(-0.30f, 0.30f);
            float len = rad * 0.55f + r.r(0.02f, 0.12f);
            float mid = rad * 1.25f + len * 0.5f;
            vec3 c{x + sgn * 0.003f, y + sinf(a) * mid, z + cosf(a) * mid};
            m.X = X0 * mTrans(c) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, a));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.004f, 0.011f, len * 0.5f});
        }
        m.X = X0;
    };

    auto craterZ = [&](float z, float sgn, float x, float y, float rad) {
        m.X = X0;
        m.st = S(0x6d675c, M_STONE, 0.98f, 0.0f, 0.0f);
        m.cyl(vec3{x, y, z}, vec3{x, y, z + sgn * 0.018f},
              rad * 0.98f, rad * 0.78f, 12, true);
        m.st = S(0x2f2c27, M_STONE, 0.99f, 0.0f, 0.0f);
        m.cyl(vec3{x, y, z + sgn * 0.017f}, vec3{x, y, z + sgn * 0.025f},
              rad * 0.62f, rad * 0.42f, 10, true);
        for (int i = 0; i < 6; i++) {
            float a = TAU * ((float)i / 6.0f) + r.r(-0.25f, 0.25f);
            float rr = rad * 0.98f;
            vec3 c{x + cosf(a) * rr, y + sinf(a) * rr, z + sgn * 0.014f};
            m.st = S((i & 1) ? 0x9a9488 : 0x8f897d, M_ROCK, 0.98f, 0.0f, 0.0f);
            m.X = X0 * mTrans(c) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, a));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{rad * 0.24f, rad * 0.15f, 0.014f});
        }
        m.X = X0;
        m.st = S(0x4b463f, M_STONE, 0.99f, 0.0f, 0.0f);
        for (int i = 0; i < 4; i++) {
            float a = TAU * ((float)i / 4.0f) + r.r(-0.30f, 0.30f);
            float len = rad * 0.55f + r.r(0.02f, 0.12f);
            float mid = rad * 1.25f + len * 0.5f;
            vec3 c{x + cosf(a) * mid, y + sinf(a) * mid, z + sgn * 0.003f};
            m.X = X0 * mTrans(c) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, a));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{len * 0.5f, 0.011f, 0.004f});
        }
        m.X = X0;
    };

    craterX(3.0f, 1.0f, 0.66f, -1.35f, 0.15f);
    craterX(3.0f, 1.0f, 1.82f, 2.82f, 0.15f);
    craterZ(3.5f, 1.0f, -0.55f, 1.32f, 0.19f);
    craterZ(-3.5f, -1.0f, 1.05f, 1.65f, 0.16f);

    m.st = S(0x3f4542, M_METAL, 0.68f, 0.0f, 0.55f);
    m.box(vec3{-3.03f, 1.01f, -0.86f}, vec3{0.05f, 1.01f, 0.06f});
    m.box(vec3{-3.03f, 1.01f, 0.86f}, vec3{0.05f, 1.01f, 0.06f});
    m.box(vec3{-3.03f, 2.01f, 0.0f}, vec3{0.05f, 0.055f, 0.92f});

    m.st = S(0x65594d, M_METAL, 0.78f, 0.0f, 0.45f);
    for (int a = -1; a <= 1; a += 2) {
        float by[3] = {0.35f, 1.0f, 1.65f};
        for (int k = 0; k < 3; k++) {
            float z = 0.86f * (float)a;
            m.cyl(vec3{-3.095f, by[k], z}, vec3{-3.075f, by[k], z},
                  0.023f, 0.023f, 6, true);
        }
    }

    m.st = S(0x4c4740, M_METAL, 0.60f, 0.0f, 0.65f);
    {
        float hy[3] = {0.55f, 1.10f, 1.65f};
        for (int k = 0; k < 3; k++) {
            m.cyl(vec3{-3.055f, hy[k] - 0.11f, -0.82f},
                  vec3{-3.055f, hy[k] + 0.11f, -0.82f},
                  0.045f, 0.045f, 8, true);
        }
    }

    const vec3 hinge{-3.055f, 0.14f, -0.82f};
    m.X = X0 * mTrans(hinge) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, -1.15f));

    m.st = S(0x4a514d, M_METAL, 0.62f, 0.0f, 0.55f);
    m.box(vec3{0.0f, 0.90f, 0.78f}, vec3{0.045f, 0.90f, 0.775f});

    m.st = S(0x373d3a, M_METAL, 0.64f, 0.0f, 0.50f);
    m.box(vec3{-0.065f, 0.38f, 0.78f}, vec3{0.02f, 0.04f, 0.76f});
    m.box(vec3{-0.065f, 1.42f, 0.78f}, vec3{0.02f, 0.04f, 0.76f});
    m.box(vec3{-0.065f, 0.90f, 0.25f}, vec3{0.02f, 0.86f, 0.04f});
    m.box(vec3{-0.065f, 0.90f, 1.31f}, vec3{0.02f, 0.86f, 0.04f});
    m.box(vec3{0.065f, 0.55f, 0.78f}, vec3{0.02f, 0.035f, 0.75f});
    m.box(vec3{0.065f, 1.25f, 0.78f}, vec3{0.02f, 0.035f, 0.75f});
    m.box(vec3{0.065f, 0.90f, 0.78f}, vec3{0.02f, 0.82f, 0.04f});

    m.st = S(0x6a5e50, M_METAL, 0.78f, 0.0f, 0.45f);
    {
        float ry[2] = {0.18f, 1.66f};
        float rz[4] = {0.15f, 0.62f, 1.02f, 1.42f};
        for (int a = 0; a < 2; a++) {
            for (int b = 0; b < 4; b++) {
                m.cyl(vec3{-0.062f, ry[a], rz[b]},
                      vec3{-0.038f, ry[a], rz[b]},
                      0.023f, 0.023f, 6, true);
            }
        }
    }

    m.st = S(0x744633, M_METAL, 0.55f, 0.0f, 0.35f);
    m.cyl(vec3{-0.035f, 0.98f, 0.58f}, vec3{-0.135f, 0.98f, 0.58f},
          0.04f, 0.038f, 8, true);
    {
        std::vector<vec3> wp;
        for (int i = 0; i <= 14; i++) {
            float a = TAU * ((float)i / 14.0f);
            wp.push_back(vec3{-0.12f, 0.98f + sinf(a) * 0.14f, 0.58f + cosf(a) * 0.14f});
        }
        m.tube(wp, 0.018f, 6);
        for (int k = 0; k < 3; k++) {
            float a = TAU * ((float)k / 3.0f) + 0.5f;
            vec3 p{-0.12f, 0.98f + sinf(a) * 0.14f, 0.58f + cosf(a) * 0.14f};
            m.cyl(vec3{-0.12f, 0.98f, 0.58f}, p, 0.012f, 0.012f, 5, true);
        }
    }
    m.X = X0;

    m.st = S(0x565d58, M_METAL, 0.60f, 0.0f, 0.60f);
    m.box(vec3{-2.0f, 2.63f, 2.2f}, vec3{0.18f, 0.03f, 0.18f});
    m.cyl(vec3{-2.0f, 2.66f, 2.2f}, vec3{-2.0f, 2.78f, 2.2f},
          0.07f, 0.055f, 8, true);
    m.cyl(vec3{-2.0f, 2.66f, 2.2f}, vec3{-2.0f, 5.05f, 2.2f},
          0.035f, 0.016f, 8, true);
    m.cyl(vec3{-2.0f, 4.30f, 1.75f}, vec3{-2.0f, 4.30f, 2.65f},
          0.014f, 0.014f, 6, true);
    m.cyl(vec3{-2.45f, 4.60f, 2.2f}, vec3{-1.55f, 4.60f, 2.2f},
          0.014f, 0.014f, 6, true);
    m.cyl(vec3{-2.0f, 3.45f, 2.2f}, vec3{-2.38f, 2.61f, 1.88f},
          0.012f, 0.012f, 5, true);
    m.cyl(vec3{-2.0f, 3.45f, 2.2f}, vec3{-1.62f, 2.61f, 2.52f},
          0.012f, 0.012f, 5, true);
    m.st = S(0x6a5e50, M_METAL, 0.78f, 0.0f, 0.45f);
    {
        float bx[4] = {-2.14f, -1.86f, -2.14f, -1.86f};
        float bz[4] = {2.06f, 2.06f, 2.34f, 2.34f};
        for (int k = 0; k < 4; k++) {
            m.cyl(vec3{bx[k], 2.66f, bz[k]}, vec3{bx[k], 2.69f, bz[k]},
                  0.022f, 0.022f, 6, true);
        }
    }
    m.st = S(0x1c1b19, M_RUBBER, 0.90f, 0.0f, 0.0f);
    m.tube(std::vector<vec3>{
        vec3{-1.98f, 2.72f, 2.18f}, vec3{-1.72f, 2.61f, 2.26f},
        vec3{-1.10f, 2.61f, 2.32f}, vec3{-0.35f, 2.61f, 2.50f}}, 0.014f, 5);

    m.st = S(0x59615b, M_METAL, 0.55f, 0.0f, 0.65f);
    m.cyl(vec3{1.25f, 2.60f, -1.65f}, vec3{1.25f, 2.70f, -1.65f},
          0.17f, 0.15f, 12, true);
    m.cyl(vec3{1.25f, 2.68f, -1.65f}, vec3{1.25f, 3.38f, -1.65f},
          0.105f, 0.095f, 12, true);
    m.st = S(0x6f4a35, M_METAL, 0.75f, 0.0f, 0.40f);
    m.cyl(vec3{1.25f, 3.05f, -1.65f}, vec3{1.25f, 3.09f, -1.65f},
          0.112f, 0.112f, 12, true);
    m.st = S(0x4f5752, M_METAL, 0.60f, 0.0f, 0.60f);
    m.cyl(vec3{1.25f, 3.50f, -1.65f}, vec3{1.25f, 3.58f, -1.65f},
          0.26f, 0.04f, 12, true);
    m.st = S(0x65594d, M_METAL, 0.75f, 0.0f, 0.45f);
    for (int k = 0; k < 3; k++) {
        float a = TAU * ((float)k / 3.0f);
        float ux = cosf(a);
        float uz = sinf(a);
        m.cyl(vec3{1.25f + ux * 0.085f, 3.37f, -1.65f + uz * 0.085f},
              vec3{1.25f + ux * 0.15f, 3.505f, -1.65f + uz * 0.15f},
              0.014f, 0.014f, 6, true);
    }
    m.st = S(0x171614, M_RUBBER, 0.95f, 0.0f, 0.0f);
    m.cyl(vec3{1.25f, 3.375f, -1.65f}, vec3{1.25f, 3.385f, -1.65f},
          0.075f, 0.075f, 10, true);

    form(vec3{-1.05f, 2.603f, 0.0f}, vec3{0.018f, 0.004f, 3.20f}, 0x5e594f);
    form(vec3{0.72f, 2.603f, 0.0f}, vec3{0.018f, 0.004f, 3.20f}, 0x5e594f);

    m.st = S(0x5b4a36, M_ROCK, 0.99f, 0.0f, 0.0f);
    m.roundBox(vec3{0.0f, 0.56f, 3.92f}, vec3{2.65f, 0.56f, 0.42f}, 0.24f);
    m.roundBox(vec3{0.0f, 0.56f, -3.92f}, vec3{2.65f, 0.56f, 0.42f}, 0.24f);

    const int bagCols[4] = {0x9b8a68, 0x8b7959, 0xa39170, 0x7e6d51};
    auto bag = [&](vec3 c, float ang, int col) {
        m.st = S(col, M_CLOTH, 0.96f, 0.0f, 0.0f);
        m.X = X0 * mTrans(c) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, ang));
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.39f, 0.105f, 0.17f}, 0.07f);
        m.X = X0;
    };

    const int cntA[4] = {7, 6, 5, 4};
    const float offA[4] = {-2.34f, -1.95f, -1.68f, -1.26f};
    const float stepA[4] = {0.78f, 0.78f, 0.84f, 0.84f};
    const int cntB[2] = {6, 4};
    const float offB[2] = {-1.95f, -1.26f};
    const float stepB[2] = {0.78f, 0.84f};

    for (int side = -1; side <= 1; side += 2) {
        float sf = (float)side;
        for (int l = 0; l < 4; l++) {
            float y = 0.105f + 0.20f * (float)l;
            for (int i = 0; i < cntA[l]; i++) {
                float x = offA[l] + stepA[l] * (float)i;
                float ang = r.r(-0.10f, 0.10f) + (((i + l) & 1) ? 0.05f : -0.04f);
                bag(vec3{x, y, sf * 3.68f}, ang, bagCols[r.i(4)]);
            }
        }
        for (int l = 0; l < 2; l++) {
            float y = 0.105f + 0.20f * (float)l;
            for (int i = 0; i < cntB[l]; i++) {
                float x = offB[l] + stepB[l] * (float)i;
                float ang = r.r(-0.10f, 0.10f) + (((i + l) & 1) ? 0.05f : -0.04f);
                bag(vec3{x, y, sf * 4.02f}, ang, bagCols[r.i(4)]);
            }
        }
        for (int i = 0; i < 3; i++) {
            float x = -0.84f + 0.84f * (float)i;
            float ang = r.r(-0.10f, 0.10f) + ((i & 1) ? 0.05f : -0.04f);
            bag(vec3{x, 0.105f, sf * 4.22f}, ang, bagCols[r.i(4)]);
        }
    }

    rockChunk(vec3{3.24f, 0.055f, 3.14f}, vec3{0.09f, 0.055f, 0.07f},
              vec3{0.0f, 1.0f, 0.0f}, 0.40f, 0x8f897d);
    rockChunk(vec3{3.38f, 0.045f, 3.42f}, vec3{0.07f, 0.045f, 0.085f},
              vec3{0.0f, 1.0f, 0.0f}, -0.28f, 0x9a9488);
    rockChunk(vec3{3.16f, 0.04f, 3.72f}, vec3{0.06f, 0.04f, 0.05f},
              vec3{0.0f, 1.0f, 0.0f}, 0.55f, 0x8f897d);
    rockChunk(vec3{-3.20f, 0.05f, -3.30f}, vec3{0.08f, 0.05f, 0.07f},
              vec3{0.0f, 1.0f, 0.0f}, -0.35f, 0x9a9488);
    rockChunk(vec3{3.12f, 0.035f, -1.55f}, vec3{0.07f, 0.035f, 0.055f},
              vec3{0.0f, 1.0f, 0.0f}, 0.22f, 0x8f897d);
    rockChunk(vec3{3.28f, 0.045f, -1.22f}, vec3{0.06f, 0.045f, 0.08f},
              vec3{0.0f, 1.0f, 0.0f}, -0.50f, 0x9a9488);

    m.X = X0;
}
static void dsTankWreck(MB &m)
{
  if (NightMesh::append<grid_placed_dsTankWreck>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rnd(123);

    const auto matSoot   = S(0x161514, M_PLAIN, 0.95f, 0.0f, 0.0f);
    const auto matChar   = S(0x241f1c, M_METAL, 0.85f, 0.0f, 0.35f);
    const auto matRust   = S(0x6a3518, M_METAL, 0.92f, 0.0f, 0.15f);
    const auto matRust2  = S(0x8a5024, M_STONE, 0.96f, 0.0f, 0.05f);
    const auto matPaint  = S(0x40462f, M_CARPAINT, 0.72f, 0.0f, 0.12f);
    const auto matPaint2 = S(0x353b2a, M_CARPAINT, 0.80f, 0.0f, 0.10f);
    const auto matBare   = S(0x777a7e, M_METAL, 0.35f, 0.0f, 0.90f);
    const auto matHeat   = S(0x5a4a44, M_METAL, 0.55f, 0.0f, 0.70f);
    const auto matTrack  = S(0x2b2622, M_METAL, 0.82f, 0.0f, 0.45f);
    const auto matRubber = S(0x111111, M_RUBBER, 0.90f, 0.0f, 0.00f);
    const auto matEmber  = S(0xff4a10, M_PLAIN, 0.80f, 1.5f, 0.00f);

    // Brandflecken auf dem Boden
    m.X = X0;
    m.st = matSoot;
    m.bbox(vec3{-2.10f, 0.0f, -3.05f}, vec3{1.90f, 0.006f, -1.72f});
    m.bbox(vec3{-1.60f, 0.0f, 1.85f}, vec3{1.05f, 0.006f, 3.95f});
    m.bbox(vec3{-3.95f, 0.0f, -1.35f}, vec3{-2.55f, 0.005f, 0.55f});
    for (int i = 0; i < 5; ++i) {
        float a = rnd.r(0.0f, TAU);
        float px = rnd.r(-3.2f, 2.6f);
        float pz = rnd.r(-3.0f, -1.80f);
        m.X = X0 * mTrans(vec3{px, 0.003f, pz}) * mQuat(qaxis(vec3{0, 1, 0}, a));
        m.st = matSoot;
        m.box(vec3{0, 0, 0}, vec3{rnd.r(0.22f, 0.50f), 0.003f, rnd.r(0.16f, 0.36f)});
    }

    // Wanne
    m.X = X0;
    m.st = matPaint2;
    m.bbox(vec3{-3.30f, 0.42f, -1.03f}, vec3{3.30f, 1.02f, 1.03f});
    m.st = matPaint;
    m.bbox(vec3{-3.15f, 1.02f, -1.12f}, vec3{3.15f, 1.46f, 1.12f});

    // Schweißnähte auf dem Oberdeck
    m.st = matChar;
    {
        std::vector<vec3> wl = {vec3{-3.08f, 1.462f, 1.10f}, vec3{2.36f, 1.462f, 1.10f}};
        std::vector<vec3> wr = {vec3{-3.08f, 1.462f, -1.10f}, vec3{2.36f, 1.462f, -1.10f}};
        m.tube(wl, 0.012f, 5);
        m.tube(wr, 0.012f, 5);
    }

    // Bugwanne unter der Frontschräge
    m.X = X0;
    m.st = matPaint2;
    m.bbox(vec3{2.95f, 0.42f, -1.03f}, vec3{3.42f, 0.80f, 1.03f});
    m.st = matChar;
    m.box(vec3{3.44f, 0.62f, -0.65f}, vec3{0.07f, 0.07f, 0.09f});
    m.box(vec3{3.44f, 0.62f, 0.65f}, vec3{0.07f, 0.07f, 0.09f});

    // Frontschräge mit Ersatzkettenlinks und Brandspuren
    m.X = X0 * mTrans(vec3{2.93f, 1.03f, 0.0f}) * mQuat(qaxis(vec3{0, 0, 1}, -0.725f));
    m.st = matPaint;
    m.box(vec3{0, 0, 0}, vec3{0.66f, 0.07f, 1.10f});
    m.st = matTrack;
    for (int i = 0; i < 4; ++i) {
        float lx = -0.36f + 0.24f * i;
        m.box(vec3{lx, 0.115f, 0.52f}, vec3{0.10f, 0.045f, 0.25f});
        m.box(vec3{lx, 0.115f, -0.52f}, vec3{0.10f, 0.045f, 0.25f});
    }
    m.st = matChar;
    m.cyl(vec3{0.0f, 0.175f, -0.80f}, vec3{0.0f, 0.175f, 0.80f}, 0.022f, 0.022f, 6, true);
    m.st = matRust;
    m.box(vec3{0.15f, 0.076f, -0.90f}, vec3{0.20f, 0.008f, 0.12f});
    m.st = matSoot;
    m.box(vec3{0.55f, 0.076f, 0.05f}, vec3{0.06f, 0.008f, 0.30f});
    m.st = matRust2;
    m.box(vec3{-0.50f, 0.076f, 0.85f}, vec3{0.14f, 0.008f, 0.18f});

    // Heckplatte
    m.X = X0 * mTrans(vec3{-3.22f, 0.95f, 0.0f}) * mQuat(qaxis(vec3{0, 0, 1}, 1.3f));
    m.st = matPaint2;
    m.box(vec3{0, 0, 0}, vec3{0.55f, 0.07f, 1.10f});
    m.st = matChar;
    m.box(vec3{0.0f, 0.10f, 0.0f}, vec3{0.45f, 0.03f, 0.35f});
    m.st = matRust;
    m.box(vec3{0.18f, 0.076f, 0.55f}, vec3{0.14f, 0.008f, 0.20f});
    m.st = matSoot;
    m.box(vec3{-0.30f, 0.076f, -0.35f}, vec3{0.12f, 0.008f, 0.26f});

    // Auspuffrohre
    m.X = X0;
    m.st = matChar;
    m.cyl(vec3{-3.48f, 1.14f, 0.68f}, vec3{-3.00f, 1.14f, 0.68f}, 0.085f, 0.085f, 8, true);
    m.cyl(vec3{-3.48f, 1.14f, -0.68f}, vec3{-3.00f, 1.14f, -0.68f}, 0.085f, 0.085f, 8, true);
    m.st = matSoot;
    m.cyl(vec3{-3.50f, 1.14f, 0.68f}, vec3{-3.45f, 1.14f, 0.68f}, 0.10f, 0.10f, 8, true);
    m.cyl(vec3{-3.50f, 1.14f, -0.68f}, vec3{-3.45f, 1.14f, -0.68f}, 0.10f, 0.10f, 8, true);

    // Motorabdeckung mit Lüftungsschlitzen
    m.st = matPaint2;
    m.bbox(vec3{-3.02f, 1.44f, -1.02f}, vec3{-1.40f, 1.53f, 1.02f});
    m.st = matSoot;
    m.bbox(vec3{-2.88f, 1.525f, -0.86f}, vec3{-1.54f, 1.535f, 0.86f});
    m.st = matChar;
    for (int i = 0; i < 9; ++i) {
        float gx = -2.80f + 0.155f * i;
        m.box(vec3{gx, 1.545f, 0.0f}, vec3{0.045f, 0.018f, 0.82f});
    }
    m.st = matRust;
    m.box(vec3{-2.21f, 1.545f, 0.95f}, vec3{0.60f, 0.015f, 0.05f});
    m.box(vec3{-2.21f, 1.545f, -0.95f}, vec3{0.60f, 0.015f, 0.05f});

    // Nieten an den Wannenseiten
    m.st = matChar;
    for (int i = 0; i < 10; ++i) {
        float bx = -2.60f + 0.55f * i + rnd.r(-0.06f, 0.06f);
        m.box(vec3{bx, 1.36f, 1.128f}, vec3{0.025f, 0.025f, 0.012f});
        m.box(vec3{bx, 1.36f, -1.128f}, vec3{0.025f, 0.025f, 0.012f});
    }

    // Rost- und Rußflecken an den Seiten
    {
        float patchX[6] = {-2.50f, -1.40f, -0.30f, 0.80f, 1.90f, 2.60f};
        for (int i = 0; i < 6; ++i) {
            float px = patchX[i] + rnd.r(-0.08f, 0.08f);
            float py = rnd.r(1.12f, 1.34f);
            float hw = rnd.r(0.10f, 0.22f);
            float hh = rnd.r(0.05f, 0.12f);
            m.X = X0;
            m.st = (i % 2) ? matRust : matRust2;
            m.box(vec3{px, py, 1.126f}, vec3{hw, hh, 0.008f});
            if (i % 3 != 0) m.box(vec3{px - 0.10f, py - 0.05f, -1.126f}, vec3{hw * 0.8f, hh, 0.008f});
        }
        float lowX[4] = {2.55f, 2.92f, -3.02f, -2.78f};
        for (int i = 0; i < 4; ++i) {
            m.X = X0;
            m.st = (i % 2) ? matRust : matSoot;
            float hw = rnd.r(0.10f, 0.16f);
            float hh = rnd.r(0.10f, 0.20f);
            m.box(vec3{lowX[i], rnd.r(0.58f, 0.88f), 1.034f}, vec3{hw, hh, 0.008f});
            m.box(vec3{lowX[i], rnd.r(0.58f, 0.88f), -1.034f}, vec3{hw, hh, 0.008f});
        }
    }

    // Deckflecken
    m.X = X0;
    m.st = matRust;
    m.box(vec3{1.55f, 1.463f, -0.55f}, vec3{0.28f, 0.008f, 0.20f});
    m.st = matRust2;
    m.box(vec3{-1.18f, 1.463f, 0.60f}, vec3{0.18f, 0.008f, 0.28f});
    m.st = matSoot;
    m.box(vec3{1.25f, 1.464f, 0.35f}, vec3{0.32f, 0.008f, 0.42f});
    m.box(vec3{0.15f, 1.464f, 0.95f}, vec3{0.45f, 0.008f, 0.12f});
    m.box(vec3{0.10f, 1.464f, -0.93f}, vec3{0.50f, 0.008f, 0.14f});
    m.box(vec3{-0.88f, 1.464f, 0.25f}, vec3{0.14f, 0.008f, 0.45f});
    m.box(vec3{0.55f, 1.464f, -0.55f}, vec3{0.30f, 0.008f, 0.22f});

    // Kotflügel
    m.st = matPaint2;
    m.bbox(vec3{-3.35f, 1.04f, 1.06f}, vec3{3.35f, 1.10f, 1.72f});
    m.bbox(vec3{-3.35f, 1.04f, -1.72f}, vec3{-1.75f, 1.10f, -1.06f});
    m.bbox(vec3{-1.70f, 1.04f, -1.70f}, vec3{-0.45f, 1.10f, -1.06f});
    m.bbox(vec3{0.65f, 1.04f, -1.72f}, vec3{3.35f, 1.10f, -1.06f});
    m.st = matRust;
    m.box(vec3{1.50f, 1.103f, 1.40f}, vec3{0.60f, 0.006f, 0.18f});
    m.st = matSoot;
    m.box(vec3{-2.20f, 1.103f, -1.40f}, vec3{0.50f, 0.006f, 0.20f});
    m.st = matRust2;
    m.box(vec3{2.60f, 1.103f, -1.42f}, vec3{0.40f, 0.006f, 0.16f});

    // Seitenbleche
    m.X = X0;
    m.st = matPaint;
    m.box(vec3{-2.15f, 0.80f, 1.745f}, vec3{0.95f, 0.24f, 0.025f});
    m.X = X0 * mTrans(vec3{0.0f, 1.05f, 1.735f}) * mQuat(qaxis(vec3{1, 0, 0}, 0.14f));
    m.box(vec3{0.0f, -0.25f, 0.0f}, vec3{1.05f, 0.25f, 0.022f});
    m.X = X0;
    m.box(vec3{2.15f, 0.80f, 1.745f}, vec3{0.95f, 0.24f, 0.025f});
    m.box(vec3{-2.55f, 0.80f, -1.745f}, vec3{0.78f, 0.24f, 0.022f});
    m.X = X0 * mTrans(vec3{1.20f, 1.05f, -1.735f}) * mQuat(qaxis(vec3{1, 0, 0}, 0.55f));
    m.box(vec3{0.0f, -0.24f, 0.0f}, vec3{0.46f, 0.24f, 0.022f});
    m.X = X0;
    m.st = matRubber;
    m.box(vec3{3.36f, 0.93f, 1.40f}, vec3{0.02f, 0.11f, 0.28f});

    // Fahrerluke auf dem Deck
    m.X = X0;
    m.st = matSoot;
    m.cyl(vec3{2.05f, 1.455f, 0.45f}, vec3{2.05f, 1.505f, 0.45f}, 0.24f, 0.24f, 12, true);
    m.X = X0 * mTrans(vec3{1.80f, 1.49f, 0.45f}) * mQuat(qaxis(vec3{0, 0, 1}, 1.55f));
    m.st = matPaint2;
    m.cyl(vec3{0.25f, -0.018f, 0.0f}, vec3{0.25f, 0.018f, 0.0f}, 0.24f, 0.24f, 12, true);
    m.X = X0 * mTrans(vec3{1.80f, 1.49f, 0.45f});
    m.st = matChar;
    m.box(vec3{0, 0, 0}, vec3{0.05f, 0.035f, 0.17f});

    // Winkelspiegel
    m.X = X0;
    for (int i = 0; i < 3; ++i) {
        m.st = matChar;
        m.box(vec3{1.50f, 1.487f, 0.20f + 0.25f * i}, vec3{0.055f, 0.03f, 0.06f});
        m.st = matBare;
        m.box(vec3{1.555f, 1.492f, 0.20f + 0.25f * i}, vec3{0.012f, 0.02f, 0.05f});
    }

    // Scheinwerfer
    m.st = matChar;
    m.box(vec3{2.85f, 1.16f, 1.42f}, vec3{0.05f, 0.06f, 0.06f});
    m.st = matBare;
    m.cyl(vec3{2.85f, 1.22f, 1.42f}, vec3{3.13f, 1.22f, 1.42f}, 0.085f, 0.09f, 8, true);
    m.st = matSoot;
    m.cyl(vec3{3.13f, 1.22f, 1.42f}, vec3{3.145f, 1.22f, 1.42f}, 0.07f, 0.07f, 8, true);
    // abgerissener Scheinwerfer am Boden
    m.st = matChar;
    m.cyl(vec3{2.85f, 0.09f, 2.55f}, vec3{3.13f, 0.09f, 2.55f}, 0.09f, 0.09f, 8, true);
    m.box(vec3{2.82f, 0.04f, 2.55f}, vec3{0.05f, 0.04f, 0.05f});

    // Turmdrehkranz-Loch
    const float ringX = 0.15f;
    const float ringZ = 0.0f;
    m.X = X0;
    for (int i = 0; i < 14; ++i) {
        float a = TAU * i / 14.0f;
        float ca = cosf(a), sa = sinf(a);
        m.X = X0 * mTrans(vec3{ringX + ca * 0.95f, 1.37f, ringZ - sa * 0.95f}) * mQuat(qaxis(vec3{0, 1, 0}, a));
        m.st = (i % 2) ? matSoot : matChar;
        m.box(vec3{0, 0, 0}, vec3{0.04f, 0.10f, 0.215f});
    }
    m.X = X0;
    m.st = matSoot;
    m.cyl(vec3{ringX, 1.24f, ringZ}, vec3{ringX, 1.30f, ringZ}, 0.96f, 0.96f, 14, true);
    m.st = matEmber;
    for (int i = 0; i < 4; ++i) {
        float a = TAU * (i + 0.3f) / 4.0f;
        float rr = (i == 0) ? 0.0f : 0.35f;
        m.ball(vec3{ringX + cosf(a) * rr, 1.325f, ringZ + sinf(a) * rr}, vec3{0.05f, 0.035f, 0.06f}, 6, 4);
    }
    m.X = X0 * mTrans(vec3{ringX - 0.25f, 1.335f, ringZ + 0.18f}) * mQuat(qaxis(vec3{0, 1, 0}, 0.6f));
    m.st = matChar;
    m.box(vec3{0, 0, 0}, vec3{0.22f, 0.035f, 0.10f});
    m.X = X0;
    for (int i = 0; i < 14; ++i) {
        float a = TAU * i / 14.0f;
        float ca = cosf(a), sa = sinf(a);
        m.X = X0 * mTrans(vec3{ringX + ca * 1.03f, 1.51f, ringZ - sa * 1.03f}) * mQuat(qaxis(vec3{0, 1, 0}, a));
        m.st = (i % 3 == 0) ? matRust : matChar;
        m.box(vec3{0, 0, 0}, vec3{0.10f, 0.085f, 0.235f});
    }
    for (int i = 0; i < 6; ++i) {
        float a = rnd.r(0.0f, TAU);
        float rr = 1.12f + rnd.r(-0.02f, 0.05f);
        m.X = X0 * mTrans(vec3{ringX + cosf(a) * rr, 1.52f, ringZ - sinf(a) * rr})
                * mQuat(qaxis(vec3{0, 1, 0}, a)) * mQuat(qaxis(vec3{0, 0, 1}, rnd.r(0.3f, 0.7f)));
        m.st = matChar;
        m.box(vec3{0.0f, 0.11f, 0.0f}, vec3{0.018f, 0.13f, 0.06f});
    }

    // Laufrollen, Achsen, Schwingen
    const float roadX[6] = {-2.25f, -1.45f, -0.65f, 0.15f, 0.95f, 1.75f};
    for (int s = 0; s < 2; ++s) {
        float sz = (s == 0) ? 1.35f : -1.35f;
        float out = (s == 0) ? 1.0f : -1.0f;
        for (int i = 0; i < 6; ++i) {
            float wx = roadX[i] + rnd.r(-0.02f, 0.02f);
            float wy = 0.39f + rnd.r(-0.01f, 0.01f);
            m.X = X0;
            m.st = matRubber;
            m.cyl(vec3{wx, wy, sz - 0.255f}, vec3{wx, wy, sz + 0.255f}, 0.30f, 0.29f, 12, true);
            m.st = matChar;
            m.cyl(vec3{wx, wy, sz - 0.265f}, vec3{wx, wy, sz + 0.265f}, 0.20f, 0.20f, 10, true);
            m.st = matRust;
            m.cyl(vec3{wx, wy, sz + out * 0.265f}, vec3{wx, wy, sz + out * 0.325f}, 0.095f, 0.085f, 8, true);
            m.st = matChar;
            m.cyl(vec3{wx - 0.10f, wy + 0.16f, sz * 0.76f}, vec3{wx, wy, sz * 0.98f}, 0.055f, 0.055f, 6, true);
        }

        // Kettenrad vorne
        m.X = X0;
        m.st = matChar;
        m.cyl(vec3{2.72f, 0.58f, sz - 0.25f}, vec3{2.72f, 0.58f, sz + 0.25f}, 0.29f, 0.30f, 12, true);
        for (int t = 0; t < 10; ++t) {
            float a = TAU * t / 10.0f;
            m.X = X0 * mTrans(vec3{2.72f + cosf(a) * 0.33f, 0.58f + sinf(a) * 0.33f, sz})
                    * mQuat(qaxis(vec3{0, 0, 1}, a));
            m.box(vec3{0, 0, 0}, vec3{0.07f, 0.035f, 0.25f});
        }
        m.X = X0;
        m.st = matRust;
        m.cyl(vec3{2.72f, 0.58f, sz + out * 0.25f}, vec3{2.72f, 0.58f, sz + out * 0.31f}, 0.10f, 0.09f, 8, true);
        m.st = matChar;
        m.cyl(vec3{2.72f, 0.58f, sz * 0.75f}, vec3{2.72f, 0.58f, sz * 0.93f}, 0.075f, 0.075f, 8, true);
        m.box(vec3{2.72f, 0.58f, out * 1.055f}, vec3{0.12f, 0.12f, 0.05f});

        // Leitrad hinten
        m.st = matChar;
        m.cyl(vec3{-2.95f, 0.50f, sz - 0.25f}, vec3{-2.95f, 0.50f, sz + 0.25f}, 0.30f, 0.30f, 12, true);
        m.st = matRust;
        m.cyl(vec3{-2.95f, 0.50f, sz + out * 0.25f}, vec3{-2.95f, 0.50f, sz + out * 0.31f}, 0.095f, 0.085f, 8, true);
        m.st = matChar;
        m.cyl(vec3{-2.95f, 0.50f, sz * 0.75f}, vec3{-2.95f, 0.50f, sz * 0.93f}, 0.07f, 0.07f, 8, true);
        m.box(vec3{-2.95f, 0.50f, out * 1.055f}, vec3{0.11f, 0.11f, 0.05f});
    }

    // Stützrollen auf der intakten Seite
    {
        float rx[2] = {-1.80f, 0.60f};
        float ry[2] = {0.701f, 0.746f};
        for (int i = 0; i < 2; ++i) {
            m.X = X0;
            m.st = matRubber;
            m.cyl(vec3{rx[i], ry[i], 1.22f}, vec3{rx[i], ry[i], 1.49f}, 0.12f, 0.12f, 8, true);
            m.st = matChar;
            m.cyl(vec3{rx[i], ry[i], 1.00f}, vec3{rx[i], ry[i], 1.25f}, 0.05f, 0.05f, 6, true);
        }
    }

    // Intakte Kette (Seite +Z)
    auto linkSeg = [&](float x0, float y0, float x1, float y1, float z, int n) {
        float dx = x1 - x0, dy = y1 - y0;
        float L = sqrtf(dx * dx + dy * dy);
        if (L < 1e-4f) return;
        float ang = atan2f(dy, dx);
        for (int i = 0; i < n; ++i) {
            float t = (i + 0.5f) / n;
            m.X = X0 * mTrans(vec3{x0 + dx * t, y0 + dy * t, z}) * mQuat(qaxis(vec3{0, 0, 1}, ang));
            m.box(vec3{0, 0, 0}, vec3{0.105f, 0.045f, 0.28f});
        }
    };
    auto linkArc = [&](float cx, float cy, float rad, float a0, float a1, float z, int n) {
        float span = a1 - a0;
        for (int i = 0; i < n; ++i) {
            float t = (i + 0.5f) / n;
            float a = a0 + span * t;
            m.X = X0 * mTrans(vec3{cx + cosf(a) * rad, cy + sinf(a) * rad, z})
                    * mQuat(qaxis(vec3{0, 0, 1}, a + PI * 0.5f));
            m.box(vec3{0, 0, 0}, vec3{0.105f, 0.045f, 0.28f});
        }
    };
    m.X = X0;
    m.st = matTrack;
    linkSeg(-2.45f, 0.045f, 2.35f, 0.045f, 1.35f, 23);
    linkSeg(2.35f, 0.045f, 2.656f, 0.216f, 1.35f, 3);
    linkArc(2.72f, 0.58f, 0.37f, -1.745f, 1.571f, 1.35f, 6);
    linkSeg(2.72f, 0.95f, -2.95f, 0.845f, 1.35f, 27);
    linkArc(-2.95f, 0.50f, 0.345f, 1.571f, 4.712f, 1.35f, 5);
    linkSeg(-2.95f, 0.155f, -2.45f, 0.045f, 1.35f, 2);

    // Abgerissene Kette: Reststück vom Kettenrad zum Boden
    {
        vec3 A{2.70f, 0.26f, -1.42f};
        vec3 B{2.52f, 0.05f, -1.86f};
        vec3 d{B.x - A.x, B.y - A.y, B.z - A.z};
        float hl = sqrtf(d.x * d.x + d.z * d.z);
        float yaw = atan2f(-d.z, d.x);
        float pitch = atan2f(d.y, hl);
        m.st = matTrack;
        for (int i = 0; i < 3; ++i) {
            float t = 0.22f + 0.30f * i;
            vec3 p{A.x + d.x * t, A.y + d.y * t, A.z + d.z * t};
            m.X = X0 * mTrans(p) * mQuat(qaxis(vec3{0, 1, 0}, yaw)) * mQuat(qaxis(vec3{0, 0, 1}, pitch));
            m.box(vec3{0, 0, 0}, vec3{0.105f, 0.045f, 0.28f});
        }
    }

    // Ausgerollte Kette auf dem Boden (Seite -Z)
    {
        std::vector<vec2> path = {
            vec2{2.55f, -1.85f}, vec2{2.50f, -2.25f}, vec2{1.80f, -2.35f},
            vec2{0.80f, -2.25f}, vec2{-0.20f, -2.20f}, vec2{-1.20f, -2.25f},
            vec2{-2.10f, -2.45f}, vec2{-2.40f, -2.60f}, vec2{-3.20f, -2.30f},
            vec2{-3.90f, -1.60f}, vec2{-4.20f, -0.80f}
        };
        std::vector<float> sl;
        float total = 0.0f;
        for (size_t i = 0; i + 1 < path.size(); ++i) {
            float dx = path[i + 1].x - path[i].x;
            float dz = path[i + 1].y - path[i].y;
            float l = sqrtf(dx * dx + dz * dz);
            sl.push_back(l);
            total += l;
        }
        int n = (int)(total / 0.21f + 0.5f);
        if (n < 2) n = 2;
        float step = total / n;
        int seg = 0;
        float segStart = 0.0f;
        m.st = matTrack;
        for (int i = 0; i < n; ++i) {
            float s = (i + 0.5f) * step;
            while (seg < (int)sl.size() - 1 && s > segStart + sl[seg]) {
                segStart += sl[seg];
                ++seg;
            }
            float t = (s - segStart) / sl[seg];
            float x0 = path[seg].x, z0 = path[seg].y;
            float x1 = path[seg + 1].x, z1 = path[seg + 1].y;
            float dx = x1 - x0, dz = z1 - z0;
            float px = x0 + dx * t;
            float pz = z0 + dz * t;
            float yaw = atan2f(-dz, dx) + rnd.r(-0.04f, 0.04f);
            m.X = X0 * mTrans(vec3{px + rnd.r(-0.015f, 0.015f), 0.045f, pz + rnd.r(-0.02f, 0.02f)})
                    * mQuat(qaxis(vec3{0, 1, 0}, yaw));
            m.box(vec3{0, 0, 0}, vec3{0.105f, 0.045f, 0.28f});
        }
        // lose aufliegende Kettenglieder am Ende
        for (int i = 0; i < 4; ++i) {
            float ox = rnd.r(-0.07f, 0.07f);
            float oz = rnd.r(-0.07f, 0.07f);
            m.X = X0 * mTrans(vec3{-4.08f + ox, 0.135f, -0.88f + oz})
                    * mQuat(qaxis(vec3{0, 1, 0}, rnd.r(0.0f, TAU)));
            m.st = (i % 2) ? matTrack : matChar;
            m.box(vec3{0, 0, 0}, vec3{0.105f, 0.045f, 0.28f});
        }
    }

    // Abgesprengter Turm
    const float tYaw = -0.25f;
    const float tTilt = 1.25f;
    const float tPitch = -0.24f;
    const vec3 tp{-0.55f, 0.996f, 2.95f};
    const mat4 TM = X0 * mTrans(tp) * mQuat(qaxis(vec3{0, 1, 0}, tYaw))
                       * mQuat(qaxis(vec3{1, 0, 0}, tTilt)) * mQuat(qaxis(vec3{0, 1, 0}, tPitch));

    // Turmring
    m.X = TM;
    m.st = matChar;
    m.cyl(vec3{0, 0, 0}, vec3{0, 0.30f, 0}, 1.07f, 1.02f, 16, true);
    for (int i = 0; i < 8; ++i) {
        float a = TAU * (i + 0.2f) / 8.0f;
        m.X = TM * mTrans(vec3{cosf(a) * 1.045f, 0.16f, -sinf(a) * 1.045f})
                * mQuat(qaxis(vec3{0, 1, 0}, a));
        m.st = (i % 2) ? matRust : matRust2;
        m.box(vec3{0, 0, 0}, vec3{0.012f, 0.065f, 0.13f});
    }

    // Turmwanne
    m.X = TM;
    m.st = matPaint;
    m.ball(vec3{0, 0.42f, 0}, vec3{1.02f, 0.46f, 0.94f}, 12, 7);

    // Aufgeschweißte Flickbleche auf dem Turmdach
    m.st = matRust2;
    m.box(vec3{0.05f, 0.866f, 0.20f}, vec3{0.16f, 0.018f, 0.10f});
    m.st = matRust;
    m.box(vec3{-0.35f, 0.840f, -0.25f}, vec3{0.12f, 0.02f, 0.12f});

    // Rost-/Rußflecken an den Turmseiten
    for (int i = 0; i < 4; ++i) {
        float a = 0.85f + 1.45f * i;
        float py = 0.44f + (i % 2) * 0.11f;
        float dy = py - 0.42f;
        float f = sqrtf(1.0f - (dy * dy) / (0.46f * 0.46f));
        if (f < 0.05f) f = 0.05f;
        float sx = 1.02f * f * 0.96f;
        float sz = 0.94f * f * 0.96f;
        m.X = TM * mTrans(vec3{cosf(a) * sx, py, -sinf(a) * sz}) * mQuat(qaxis(vec3{0, 1, 0}, a));
        m.st = (i % 2) ? matRust : matChar;
        m.box(vec3{0, 0, 0}, vec3{0.05f, 0.07f, 0.11f});
    }

    // Blende und Rohr
    m.X = TM;
    m.st = matChar;
    m.roundBox(vec3{0.99f, 0.40f, 0}, vec3{0.16f, 0.25f, 0.33f}, 0.05f);
    m.cyl(vec3{1.05f, 0.38f, 0}, vec3{1.95f, 0.38f, 0}, 0.115f, 0.098f, 10, true);
    m.st = matHeat;
    m.cyl(vec3{1.95f, 0.38f, 0}, vec3{4.35f, 0.38f, 0}, 0.085f, 0.078f, 10, true);
    m.st = matChar;
    m.cyl(vec3{2.40f, 0.38f, 0}, vec3{2.78f, 0.38f, 0}, 0.13f, 0.13f, 10, true);
    m.st = matRust;
    m.cyl(vec3{3.05f, 0.38f, 0}, vec3{3.10f, 0.38f, 0}, 0.093f, 0.093f, 10, true);
    m.cyl(vec3{3.55f, 0.38f, 0}, vec3{3.60f, 0.38f, 0}, 0.090f, 0.090f, 10, true);
    m.st = matChar;
    m.cyl(vec3{4.28f, 0.38f, 0}, vec3{4.36f, 0.38f, 0}, 0.095f, 0.112f, 10, true);
    m.cyl(vec3{4.36f, 0.38f, 0}, vec3{4.55f, 0.38f, 0}, 0.115f, 0.112f, 10, true);
    m.st = matSoot;
    m.cyl(vec3{4.55f, 0.38f, 0}, vec3{4.565f, 0.38f, 0}, 0.06f, 0.06f, 8, true);

    // Kommandantenkuppel mit offener Luke
    const float cupX = -0.30f, cupZ = 0.15f;
    m.X = TM;
    m.st = matPaint2;
    m.cyl(vec3{cupX, 0.74f, cupZ}, vec3{cupX, 1.02f, cupZ}, 0.30f, 0.27f, 12, true);
    m.st = matSoot;
    m.cyl(vec3{cupX, 1.015f, cupZ}, vec3{cupX, 1.045f, cupZ}, 0.23f, 0.23f, 12, true);
    for (int i = 0; i < 3; ++i) {
        float a = TAU * i / 3.0f + 0.4f;
        m.X = TM * mTrans(vec3{cupX + cosf(a) * 0.285f, 0.94f, cupZ - sinf(a) * 0.285f})
                * mQuat(qaxis(vec3{0, 1, 0}, a));
        m.st = matChar;
        m.box(vec3{0, 0, 0}, vec3{0.025f, 0.03f, 0.06f});
    }
    m.X = TM * mTrans(vec3{cupX, 1.045f, cupZ + 0.25f}) * mQuat(qaxis(vec3{1, 0, 0}, 1.45f));
    m.st = matPaint2;
    m.cyl(vec3{0, -0.018f, -0.25f}, vec3{0, 0.018f, -0.25f}, 0.25f, 0.25f, 12, true);
    m.X = TM * mTrans(vec3{cupX, 1.045f, cupZ + 0.25f});
    m.st = matChar;
    m.box(vec3{0, 0, 0}, vec3{0.10f, 0.035f, 0.04f});

    // Laderluke offen
    m.X = TM;
    m.st = matSoot;
    m.cyl(vec3{-0.12f, 0.815f, -0.22f}, vec3{-0.12f, 0.875f, -0.22f}, 0.21f, 0.21f, 12, true);
    m.X = TM * mTrans(vec3{-0.12f, 0.875f, -0.44f}) * mQuat(qaxis(vec3{1, 0, 0}, -1.35f));
    m.st = matPaint2;
    m.cyl(vec3{0, -0.018f, 0.22f}, vec3{0, 0.018f, 0.22f}, 0.21f, 0.21f, 12, true);
    m.X = TM * mTrans(vec3{-0.12f, 0.875f, -0.44f});
    m.st = matChar;
    m.box(vec3{0, 0, 0}, vec3{0.10f, 0.035f, 0.04f});

    // Nebelwurfbecher
    m.X = TM;
    for (int side = 0; side < 2; ++side) {
        float sgn = (side == 0) ? 1.0f : -1.0f;
        float bx[3] = {0.45f, 0.60f, 0.72f};
        float bz[3] = {0.78f, 0.72f, 0.63f};
        for (int i = 0; i < 3; ++i) {
            m.st = (i % 2) ? matChar : matRust;
            m.cyl(vec3{bx[i], 0.50f, sgn * bz[i]}, vec3{bx[i] + 0.15f, 0.62f, sgn * (bz[i] + 0.19f)},
                  0.045f, 0.05f, 6, true);
        }
    }

    // Korbgestänge am Heck
    m.X = TM;
    m.st = matRust;
    {
        std::vector<vec3> rail = {
            vec3{-0.72f, 0.62f, 0.50f}, vec3{-1.06f, 0.62f, 0.42f}, vec3{-1.16f, 0.52f, 0.0f},
            vec3{-1.06f, 0.62f, -0.42f}, vec3{-0.72f, 0.62f, -0.50f}
        };
        m.tube(rail, 0.025f, 5);
    }

    // Antenne
    m.X = TM;
    m.st = matChar;
    m.cyl(vec3{-0.55f, 0.74f, 0.35f}, vec3{-0.55f, 0.92f, 0.35f}, 0.055f, 0.045f, 8, true);
    m.st = matRust;
    {
        std::vector<vec3> wh = {vec3{-0.55f, 0.92f, 0.35f}, vec3{-0.60f, 1.12f, 0.40f}, vec3{-0.72f, 1.22f, 0.30f}};
        m.tube(wh, 0.012f, 5);
    }

    // Trümmer auf dem Boden
    m.X = X0;
    m.st = matRust;
    m.X = X0 * mTrans(vec3{1.20f, 0.035f, -2.95f}) * mQuat(qaxis(vec3{0, 1, 0}, 0.4f));
    m.box(vec3{0, 0, 0}, vec3{0.50f, 0.035f, 0.26f});
    m.X = X0;
    m.st = matPaint2;
    m.box(vec3{1.80f, 0.03f, -3.15f}, vec3{0.22f, 0.03f, 0.18f});
    m.st = matPaint2;
    m.cyl(vec3{2.35f, 0.0f, 2.15f}, vec3{2.35f, 0.045f, 2.15f}, 0.29f, 0.27f, 12, true);
    m.st = matChar;
    m.box(vec3{2.08f, 0.03f, 2.15f}, vec3{0.05f, 0.03f, 0.10f});
    // herumliegendes Laufrad
    m.st = matRubber;
    m.cyl(vec3{-4.05f, 0.0f, 0.35f}, vec3{-4.05f, 0.52f, 0.35f}, 0.30f, 0.29f, 12, true);
    m.st = matChar;
    m.cyl(vec3{-4.05f, 0.50f, 0.35f}, vec3{-4.05f, 0.545f, 0.35f}, 0.19f, 0.17f, 10, true);
    m.st = matBare;
    m.cyl(vec3{-4.05f, 0.54f, 0.35f}, vec3{-4.05f, 0.585f, 0.35f}, 0.09f, 0.085f, 8, true);

    // Kleine Trümmerstücke
    {
        vec3 dp[5] = {
            vec3{3.55f, 2.72f, 0.0f}, vec3{1.95f, -3.05f, 0.0f}, vec3{-3.35f, 2.35f, 0.0f},
            vec3{2.20f, 3.60f, 0.0f}, vec3{-1.20f, -3.25f, 0.0f}
        };
        float dh[5] = {0.07f, 0.05f, 0.06f, 0.045f, 0.05f};
        for (int i = 0; i < 5; ++i) {
            float yaw = rnd.r(0.0f, TAU);
            m.X = X0 * mTrans(vec3{dp[i].x, dh[i], dp[i].y}) * mQuat(qaxis(vec3{0, 1, 0}, yaw));
            if (i == 0) m.st = matRust;
            else if (i == 1) m.st = matChar;
            else if (i == 2) m.st = matRust2;
            else if (i == 3) m.st = matSoot;
            else m.st = matPaint2;
            m.box(vec3{0, 0, 0}, vec3{rnd.r(0.10f, 0.18f), dh[i], rnd.r(0.08f, 0.13f)});
        }
    }

    m.X = X0;
}
#pragma once
static void dsHouse(MB &m) {
  if (NightMesh::append<grid_placed_dsHouse>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rg(7731);

    const unsigned WALLC = 0x9b8c7c, WOODR = 0x6b4a2c, CONCC = 0x8d8c84, RUSTC = 0x4a3226;
    const unsigned GLASSC = 0x6d8b90, FRAMEC = 0x5f4128, DOORC = 0x6b5a45;

    auto bx = [&](float cx, float cy, float cz, float hx, float hy, float hz, unsigned col, auto mat, float rough, float metal = 0.0f) {
        m.X = X0;
        m.st = S(col, mat, rough, 0.0f, metal);
        m.box(vec3{cx, cy, cz}, vec3{hx, hy, hz});
    };
    auto bxr = [&](vec3 c, vec3 h, vec3 ax, float ang, unsigned col, auto mat, float rough, float metal = 0.0f) {
        m.X = X0 * mTrans(c) * mQuat(qaxis(ax, ang));
        m.st = S(col, mat, rough, 0.0f, metal);
        m.box(vec3{0.0f, 0.0f, 0.0f}, h);
    };
    auto cyl = [&](vec3 a, vec3 b, float ra, float rb, int seg, unsigned col, auto mat, float rough, float metal = 0.0f, bool cap = true) {
        m.X = X0;
        m.st = S(col, mat, rough, 0.0f, metal);
        m.cyl(a, b, ra, rb, seg, cap);
    };
    auto tube = [&](std::vector<vec3> pts, float rad, int seg, unsigned col, auto mat, float rough, float metal = 0.0f) {
        m.X = X0;
        m.st = S(col, mat, rough, 0.0f, metal);
        m.tube(pts, rad, seg);
    };

    // ---- Waende ----
    // -X Wand, EG
    bx(-5.35f, 1.45f, -3.0f, 0.15f, 1.45f, 1.0f, WALLC, M_STONE, 0.9f);
    bx(-5.35f, 0.50f, -1.3f, 0.15f, 0.50f, 0.7f, WALLC, M_STONE, 0.9f);
    bx(-5.35f, 2.55f, -1.3f, 0.15f, 0.35f, 0.7f, WALLC, M_STONE, 0.9f);
    bx(-5.35f, 1.45f, 0.3f, 0.15f, 1.45f, 0.9f, WALLC, M_STONE, 0.9f);
    bx(-5.35f, 0.50f, 1.9f, 0.15f, 0.50f, 0.7f, WALLC, M_STONE, 0.9f);
    bx(-5.35f, 2.55f, 1.9f, 0.15f, 0.35f, 0.7f, WALLC, M_STONE, 0.9f);
    bx(-5.35f, 1.45f, 3.3f, 0.15f, 1.45f, 0.7f, WALLC, M_STONE, 0.9f);
    // -X Wand, OG
    bx(-5.35f, 4.40f, -3.0f, 0.15f, 1.20f, 1.0f, WALLC, M_STONE, 0.9f);
    bx(-5.35f, 3.55f, -1.3f, 0.15f, 0.35f, 0.7f, WALLC, M_STONE, 0.9f);
    bx(-5.35f, 5.30f, -1.3f, 0.15f, 0.30f, 0.7f, WALLC, M_STONE, 0.9f);
    bx(-5.35f, 4.40f, 0.15f, 0.15f, 1.20f, 0.75f, WALLC, M_STONE, 0.9f);
    bx(-5.35f, 3.55f, 1.6f, 0.15f, 0.35f, 0.7f, WALLC, M_STONE, 0.9f);
    bx(-5.35f, 5.30f, 1.6f, 0.15f, 0.30f, 0.7f, WALLC, M_STONE, 0.9f);
    bx(-5.35f, 4.40f, 3.15f, 0.15f, 1.20f, 0.85f, WALLC, M_STONE, 0.9f);
    // -X Giebel
    for (int i = 0; i < 8; i++) {
        float hh = 1.9f / 8.0f;
        float cy = 5.6f + (i + 0.5f) * hh;
        float hw = 4.0f * (7.5f - cy) / 1.9f;
        bx(-5.35f, cy, 0.0f, 0.15f, hh * 0.5f, hw, WALLC, M_STONE, 0.9f);
    }

    // -Z Wand, EG
    bx(-4.65f, 1.45f, -3.85f, 0.85f, 1.45f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(-3.10f, 0.50f, -3.85f, 0.70f, 0.50f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(-3.10f, 2.55f, -3.85f, 0.70f, 0.35f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(-1.60f, 1.45f, -3.85f, 0.80f, 1.45f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(-0.10f, 0.50f, -3.85f, 0.70f, 0.50f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(-0.10f, 2.55f, -3.85f, 0.70f, 0.35f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(3.05f, 1.45f, -3.85f, 2.45f, 1.45f, 0.15f, WALLC, M_STONE, 0.9f);
    // -Z Wand, OG
    bx(-4.65f, 4.40f, -3.85f, 0.85f, 1.20f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(-3.10f, 3.55f, -3.85f, 0.70f, 0.35f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(-3.10f, 5.30f, -3.85f, 0.70f, 0.30f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(-1.60f, 4.40f, -3.85f, 0.80f, 1.20f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(-0.10f, 3.55f, -3.85f, 0.70f, 0.35f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(-0.10f, 5.30f, -3.85f, 0.70f, 0.30f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(1.70f, 4.40f, -3.85f, 1.10f, 1.20f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(3.50f, 3.55f, -3.85f, 0.70f, 0.35f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(3.50f, 5.30f, -3.85f, 0.70f, 0.30f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(4.85f, 4.40f, -3.85f, 0.65f, 1.20f, 0.15f, WALLC, M_STONE, 0.9f);

    // +Z Wand, EG
    bx(-4.85f, 1.45f, 3.85f, 0.65f, 1.45f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(-3.50f, 0.50f, 3.85f, 0.70f, 0.50f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(-3.50f, 2.55f, 3.85f, 0.70f, 0.35f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(-1.55f, 1.45f, 3.85f, 1.25f, 1.45f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(-0.05f, 0.475f, 3.85f, 0.25f, 0.475f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(0.41f, 0.275f, 3.85f, 0.21f, 0.275f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(0.785f, 0.13f, 3.85f, 0.165f, 0.13f, 0.15f, WALLC, M_STONE, 0.9f);
    // +Z Wand, OG
    bx(-4.85f, 4.40f, 3.85f, 0.65f, 1.20f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(-3.50f, 3.55f, 3.85f, 0.70f, 0.35f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(-3.50f, 5.30f, 3.85f, 0.70f, 0.30f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(-1.55f, 4.40f, 3.85f, 1.25f, 1.20f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(-0.14f, 3.875f, 3.85f, 0.16f, 0.675f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(-0.21f, 4.75f, 3.85f, 0.09f, 0.20f, 0.15f, WALLC, M_STONE, 0.9f);
    bx(0.16f, 3.35f, 3.85f, 0.14f, 0.15f, 0.15f, WALLC, M_STONE, 0.9f);

    // +X Wand, EG
    bx(5.35f, 1.45f, -3.6f, 0.15f, 1.45f, 0.40f, WALLC, M_STONE, 0.9f);
    bx(5.35f, 0.50f, -2.5f, 0.15f, 0.50f, 0.70f, WALLC, M_STONE, 0.9f);
    bx(5.35f, 2.55f, -2.5f, 0.15f, 0.35f, 0.70f, WALLC, M_STONE, 0.9f);
    bx(5.35f, 1.45f, -1.3f, 0.15f, 1.45f, 0.50f, WALLC, M_STONE, 0.9f);
    bx(5.35f, 0.44f, -0.55f, 0.15f, 0.44f, 0.25f, WALLC, M_STONE, 0.9f);
    bx(5.35f, 0.25f, -0.125f, 0.15f, 0.25f, 0.175f, WALLC, M_STONE, 0.9f);
    bx(5.35f, 0.12f, 0.175f, 0.15f, 0.12f, 0.125f, WALLC, M_STONE, 0.9f);
    // +X Wand, OG
    bx(5.35f, 4.40f, -3.6f, 0.15f, 1.20f, 0.40f, WALLC, M_STONE, 0.9f);
    bx(5.35f, 3.55f, -2.5f, 0.15f, 0.35f, 0.70f, WALLC, M_STONE, 0.9f);
    bx(5.35f, 5.30f, -2.5f, 0.15f, 0.30f, 0.70f, WALLC, M_STONE, 0.9f);
    bx(5.35f, 4.40f, -1.3f, 0.15f, 1.20f, 0.50f, WALLC, M_STONE, 0.9f);
    bx(5.35f, 4.075f, -0.66f, 0.15f, 0.875f, 0.14f, WALLC, M_STONE, 0.9f);
    bx(5.35f, 3.475f, -0.385f, 0.15f, 0.275f, 0.135f, WALLC, M_STONE, 0.9f);
    bx(5.35f, 3.30f, -0.125f, 0.15f, 0.10f, 0.125f, WALLC, M_STONE, 0.9f);
    // +X Giebelrest
    bx(5.35f, 5.80f, -2.325f, 0.15f, 0.20f, 1.275f, WALLC, M_STONE, 0.9f);
    bx(5.35f, 6.20f, -1.825f, 0.15f, 0.20f, 0.625f, WALLC, M_STONE, 0.9f);
    bx(5.35f, 6.575f, -1.5f, 0.15f, 0.175f, 0.25f, WALLC, M_STONE, 0.9f);

    // ---- Fensterrahmen (ohne Glas, gebrochen) ----
    auto winX = [&](float xw, float zc, float yc, float wz, float wy) {
        bx(xw, yc, zc - (wz - 0.04f), 0.18f, wy, 0.04f, FRAMEC, M_PLAIN, 0.85f);
        bx(xw, yc, zc + (wz - 0.04f), 0.18f, wy, 0.04f, FRAMEC, M_PLAIN, 0.85f);
        bx(xw, yc - wy + 0.04f, zc, 0.20f, 0.04f, wz, FRAMEC, M_PLAIN, 0.85f);
        bx(xw, yc + wy - 0.04f, zc, 0.20f, 0.04f, wz, FRAMEC, M_PLAIN, 0.85f);
        float mh = wy * 0.55f;
        bxr(vec3{xw, yc - wy + 0.07f + mh * 0.5f, zc + rg.r(-0.05f, 0.05f)},
            vec3{0.03f, mh * 0.5f, 0.03f}, vec3{1.0f, 0.0f, 0.0f}, rg.r(-0.22f, 0.22f), FRAMEC, M_PLAIN, 0.85f);
        bxr(vec3{xw, yc - wy + 0.13f, zc - wz + 0.06f},
            vec3{0.012f, 0.085f, 0.06f}, vec3{1.0f, 0.0f, 0.0f}, rg.r(-0.35f, 0.35f), GLASSC, M_PLAIN, 0.12f, 0.2f);
        bxr(vec3{xw, yc + wy - 0.12f, zc + wz - 0.06f},
            vec3{0.012f, 0.065f, 0.05f}, vec3{1.0f, 0.0f, 0.0f}, rg.r(-0.4f, 0.4f), GLASSC, M_PLAIN, 0.12f, 0.2f);
    };
    auto winZ = [&](float zw, float xc, float yc, float wx, float wy) {
        bx(xc - (wx - 0.04f), yc, zw, 0.04f, wy, 0.18f, FRAMEC, M_PLAIN, 0.85f);
        bx(xc + (wx - 0.04f), yc, zw, 0.04f, wy, 0.18f, FRAMEC, M_PLAIN, 0.85f);
        bx(xc, yc - wy + 0.04f, zw, wx, 0.04f, 0.20f, FRAMEC, M_PLAIN, 0.85f);
        bx(xc, yc + wy - 0.04f, zw, wx, 0.04f, 0.20f, FRAMEC, M_PLAIN, 0.85f);
        float mh = wy * 0.55f;
        bxr(vec3{xc + rg.r(-0.05f, 0.05f), yc - wy + 0.07f + mh * 0.5f, zw},
            vec3{0.03f, mh * 0.5f, 0.03f}, vec3{0.0f, 0.0f, 1.0f}, rg.r(-0.22f, 0.22f), FRAMEC, M_PLAIN, 0.85f);
        bxr(vec3{xc - wx + 0.06f, yc - wy + 0.13f, zw},
            vec3{0.06f, 0.085f, 0.012f}, vec3{0.0f, 0.0f, 1.0f}, rg.r(-0.35f, 0.35f), GLASSC, M_PLAIN, 0.12f, 0.2f);
        bxr(vec3{xc + wx - 0.06f, yc + wy - 0.12f, zw},
            vec3{0.05f, 0.065f, 0.012f}, vec3{0.0f, 0.0f, 1.0f}, rg.r(-0.4f, 0.4f), GLASSC, M_PLAIN, 0.12f, 0.2f);
    };
    winX(-5.35f, -1.3f, 1.60f, 0.70f, 0.60f);
    winX(-5.35f, 1.9f, 1.60f, 0.70f, 0.60f);
    winX(-5.35f, -1.3f, 4.45f, 0.70f, 0.55f);
    winX(-5.35f, 1.6f, 4.45f, 0.70f, 0.55f);
    winZ(-3.85f, -3.1f, 1.60f, 0.70f, 0.60f);
    winZ(-3.85f, -0.1f, 1.60f, 0.70f, 0.60f);
    winZ(-3.85f, -3.1f, 4.45f, 0.70f, 0.55f);
    winZ(-3.85f, -0.1f, 4.45f, 0.70f, 0.55f);
    winZ(-3.85f, 3.5f, 4.45f, 0.70f, 0.55f);
    winZ(3.85f, -3.5f, 1.60f, 0.70f, 0.60f);
    winZ(3.85f, -3.5f, 4.45f, 0.70f, 0.55f);
    winX(5.35f, -2.5f, 1.60f, 0.70f, 0.60f);
    winX(5.35f, -2.5f, 4.45f, 0.70f, 0.55f);

    // ---- Decke / Treppenauge ----
    const float HX0 = -1.571f, HX1 = 2.095f, HZ0 = 1.40f, HZ1 = 2.40f;
    bx((-5.5f + HX0) * 0.5f, 3.05f, 0.0f, (HX0 + 5.5f) * 0.5f, 0.15f, 4.0f, CONCC, M_STONE, 0.95f);
    bx((HX0 + 3.4f) * 0.5f, 3.05f, (-4.0f + HZ0) * 0.5f, (3.4f - HX0) * 0.5f, 0.15f, (HZ0 + 4.0f) * 0.5f, CONCC, M_STONE, 0.95f);
    bx((HX0 + HX1) * 0.5f, 3.05f, (HZ1 + 4.0f) * 0.5f, (HX1 - HX0) * 0.5f, 0.15f, (4.0f - HZ1) * 0.5f, CONCC, M_STONE, 0.95f);
    bx((HX1 + 3.4f) * 0.5f, 3.05f, (HZ0 + 4.0f) * 0.5f, (3.4f - HX1) * 0.5f, 0.15f, (4.0f - HZ0) * 0.5f, CONCC, M_STONE, 0.95f);
    bx(4.45f, 3.05f, -1.2f, 1.05f, 0.15f, 2.80f, CONCC, M_STONE, 0.95f);
    // abgebrochene Betonkanten
    bxr(vec3{3.55f, 3.02f, 1.65f}, vec3{0.16f, 0.10f, 0.14f}, vec3{0,1,0}, 0.30f, CONCC, M_STONE, 0.95f);
    bxr(vec3{4.02f, 3.12f, 1.66f}, vec3{0.12f, 0.07f, 0.12f}, vec3{0,1,0}, -0.20f, CONCC, M_STONE, 0.95f);
    bxr(vec3{4.55f, 3.04f, 1.67f}, vec3{0.18f, 0.09f, 0.13f}, vec3{0,1,0}, 0.25f, CONCC, M_STONE, 0.95f);
    bxr(vec3{5.12f, 3.08f, 1.65f}, vec3{0.12f, 0.08f, 0.12f}, vec3{0,1,0}, -0.35f, CONCC, M_STONE, 0.95f);
    bxr(vec3{3.45f, 3.05f, 2.15f}, vec3{0.14f, 0.09f, 0.18f}, vec3{0,1,0}, 0.40f, CONCC, M_STONE, 0.95f);
    bxr(vec3{3.46f, 3.11f, 2.62f}, vec3{0.12f, 0.07f, 0.13f}, vec3{0,1,0}, -0.30f, CONCC, M_STONE, 0.95f);
    bxr(vec3{3.45f, 3.00f, 3.10f}, vec3{0.16f, 0.08f, 0.16f}, vec3{0,1,0}, 0.20f, CONCC, M_STONE, 0.95f);
    bxr(vec3{3.46f, 3.09f, 3.55f}, vec3{0.11f, 0.08f, 0.12f}, vec3{0,1,0}, -0.25f, CONCC, M_STONE, 0.95f);
    bxr(vec3{4.12f, 2.82f, 1.60f}, vec3{0.16f, 0.10f, 0.10f}, vec3{0,1,0}, 0.20f, CONCC, M_STONE, 0.95f);
    bxr(vec3{3.38f, 2.84f, 2.70f}, vec3{0.10f, 0.12f, 0.16f}, vec3{0,1,0}, -0.20f, CONCC, M_STONE, 0.95f);
    // Bewehrung an der Deckenkante
    float rxs[6] = {3.58f, 3.88f, 4.18f, 4.48f, 4.78f, 5.06f};
    for (int k = 0; k < 6; k++) {
        float x = rxs[k], y = (k % 2) ? 3.09f : 3.00f;
        float sgn = (k % 2) ? 1.0f : -1.0f;
        std::vector<vec3> p;
        p.push_back(vec3{x, y, 1.42f});
        p.push_back(vec3{x, y, 1.78f});
        p.push_back(vec3{x + 0.03f * sgn, y - 0.10f, 1.97f});
        p.push_back(vec3{x + 0.05f * sgn, y - 0.38f - 0.04f * k, 2.01f});
        tube(p, 0.020f, 6, RUSTC, M_METAL, 0.62f, 0.6f);
    }
    float rzs[5] = {1.92f, 2.28f, 2.64f, 3.00f, 3.36f};
    for (int k = 0; k < 5; k++) {
        float z = rzs[k], y = (k % 2) ? 3.10f : 3.01f;
        std::vector<vec3> p;
        p.push_back(vec3{3.22f, y, z});
        p.push_back(vec3{3.62f, y, z});
        p.push_back(vec3{3.82f, y - 0.10f, z + 0.04f});
        p.push_back(vec3{3.86f, y - 0.36f, z + 0.06f});
        tube(p, 0.020f, 6, RUSTC, M_METAL, 0.62f, 0.6f);
    }
    tube(std::vector<vec3>{vec3{-0.22f, 4.42f, 3.76f}, vec3{-0.05f, 4.36f, 3.94f}, vec3{0.08f, 4.16f, 3.98f}}, 0.015f, 6, RUSTC, M_METAL, 0.62f, 0.6f);
    tube(std::vector<vec3>{vec3{5.19f, 4.80f, -0.84f}, vec3{5.42f, 4.74f, -0.70f}, vec3{5.47f, 4.48f, -0.66f}}, 0.015f, 6, RUSTC, M_METAL, 0.62f, 0.6f);

    // ---- Dielen ----
    const float BW = 11.0f / 42.0f;
    for (int i = 0; i < 42; i++) {
        float xc = -5.5f + (i + 0.5f) * BW;
        float hx = BW * 0.5f - 0.004f;
        unsigned col = (i % 3 == 0) ? 0x8a5a34u : ((i % 3 == 1) ? 0x7e5230u : 0x94633au);
        bx(xc, 0.019f + rg.r(-0.0015f, 0.0015f), 0.0f, hx, 0.021f, 4.0f, col, M_PLAIN, 0.80f);
    }
    for (int i = 0; i < 42; i++) {
        float xc = -5.5f + (i + 0.5f) * BW;
        float hx = BW * 0.5f - 0.004f;
        unsigned col = (i % 3 == 0) ? 0x8f603a : ((i % 3 == 1) ? 0x7a4f2e : 0x96673e);
        if (i >= 15 && i <= 28) {
            bx(xc, 3.219f, (-4.0f + HZ0) * 0.5f, hx, 0.021f, (HZ0 + 4.0f) * 0.5f, col, M_PLAIN, 0.80f);
            bx(xc, 3.219f, (HZ1 + 4.0f) * 0.5f, hx, 0.021f, (4.0f - HZ1) * 0.5f, col, M_PLAIN, 0.80f);
        } else if (xc + hx > 3.4f) {
            if (i == 38) continue;
            float ze = 1.6f - rg.r(0.05f, 0.38f);
            bx(xc, 3.219f, (-4.0f + ze) * 0.5f, hx, 0.021f, (ze + 4.0f) * 0.5f, col, M_PLAIN, 0.80f);
        } else {
            bx(xc, 3.219f, 0.0f, hx, 0.021f, 3.995f, col, M_PLAIN, 0.80f);
        }
    }

    // ---- Treppe ----
    const int NS = 13;
    const float RISE = 3.24f / 13.0f, RUN = 0.26f;
    const float topx = -1.48f;
    for (int i = 0; i < NS; i++) {
        float ty = RISE * (i + 1);
        float cx = topx + (NS - 1 - i) * RUN;
        unsigned tc = (i % 2) ? 0x7a5230 : 0x825a35;
        bx(cx, ty - 0.03f, 1.90f, 0.14f, 0.03f, 0.50f, tc, M_PLAIN, 0.80f);
        bx(cx + 0.13f, ty - RISE * 0.5f, 1.90f, 0.025f, RISE * 0.5f, 0.50f, 0x65401f, M_PLAIN, 0.85f);
    }
    float sAng = atan2f(RISE, RUN);
    float phi = PI - sAng;
    bxr(vec3{0.08f, 1.60f, 1.38f}, vec3{2.35f, 0.10f, 0.055f}, vec3{0.0f, 0.0f, 1.0f}, phi, 0x5d3c22, M_PLAIN, 0.85f);
    bxr(vec3{0.08f, 1.60f, 2.42f}, vec3{2.35f, 0.10f, 0.055f}, vec3{0.0f, 0.0f, 1.0f}, phi, 0x5d3c22, M_PLAIN, 0.85f);
    int pidx[5] = {0, 3, 6, 9, 12};
    for (int k = 0; k < 5; k++) {
        int i = pidx[k];
        float ty = RISE * (i + 1);
        float cx = topx + (NS - 1 - i) * RUN;
        bx(cx, ty + 0.42f, 2.42f, 0.045f, 0.42f, 0.045f, 0x5d3c22, M_PLAIN, 0.85f);
    }
    bxr(vec3{0.08f, 2.5845f, 2.42f}, vec3{2.161f, 0.05f, 0.055f}, vec3{0.0f, 0.0f, 1.0f}, phi, WOODR, M_PLAIN, 0.85f);

    // ---- Badewanne am Abgrund ----
    mat4 tubX = X0 * mTrans(vec3{4.35f, 3.24f, 0.98f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, -0.22f));
    m.X = tubX;
    m.st = S(0xe6e4dc, M_PLAIN, 0.28f);
    m.roundBox(vec3{0.0f, 0.36f, 0.0f}, vec3{0.80f, 0.24f, 0.36f}, 0.07f);
    m.box(vec3{0.0f, 0.64f, 0.31f}, vec3{0.82f, 0.04f, 0.06f});
    m.box(vec3{0.0f, 0.64f, -0.31f}, vec3{0.82f, 0.04f, 0.06f});
    m.box(vec3{0.76f, 0.64f, 0.0f}, vec3{0.06f, 0.04f, 0.25f});
    m.box(vec3{-0.76f, 0.64f, 0.0f}, vec3{0.06f, 0.04f, 0.25f});
    m.st = S(0x4d4a44, M_PLAIN, 0.55f);
    m.box(vec3{0.0f, 0.612f, 0.0f}, vec3{0.70f, 0.014f, 0.25f});
    m.st = S(0x8a7a4a, M_METAL, 0.42f, 0.0f, 0.8f);
    m.cyl(vec3{0.60f, 0.0f, 0.26f}, vec3{0.60f, 0.17f, 0.26f}, 0.065f, 0.038f, 8, true);
    m.cyl(vec3{0.60f, 0.0f, -0.26f}, vec3{0.60f, 0.17f, -0.26f}, 0.065f, 0.038f, 8, true);
    m.cyl(vec3{-0.60f, 0.0f, 0.26f}, vec3{-0.60f, 0.17f, 0.26f}, 0.065f, 0.038f, 8, true);
    m.cyl(vec3{-0.60f, 0.0f, -0.26f}, vec3{-0.60f, 0.17f, -0.26f}, 0.065f, 0.038f, 8, true);
    m.st = S(0x9a8455, M_METAL, 0.32f, 0.0f, 0.85f);
    m.cyl(vec3{-0.76f, 0.67f, 0.16f}, vec3{-0.76f, 0.78f, 0.16f}, 0.035f, 0.028f, 8, true);
    m.cyl(vec3{-0.76f, 0.67f, -0.16f}, vec3{-0.76f, 0.78f, -0.16f}, 0.035f, 0.028f, 8, true);
    std::vector<vec3> fp;
    fp.push_back(vec3{-0.78f, 0.64f, 0.0f});
    fp.push_back(vec3{-0.78f, 0.86f, 0.0f});
    fp.push_back(vec3{-0.70f, 0.94f, 0.0f});
    fp.push_back(vec3{-0.58f, 0.92f, 0.0f});
    fp.push_back(vec3{-0.55f, 0.85f, 0.0f});
    m.tube(fp, 0.028f, 6);

    // ---- Bettgestell ----
    const unsigned BEDC = 0x3e3c38;
    float legX[2] = {0.15f, 2.15f};
    float legZ[2] = {-0.40f, 0.90f};
    for (int a = 0; a < 2; a++) for (int b = 0; b < 2; b++)
        bx(legX[a], 3.49f, legZ[b], 0.04f, 0.25f, 0.04f, BEDC, M_METAL, 0.55f, 0.7f);
    bx(1.15f, 3.70f, -0.40f, 0.98f, 0.045f, 0.025f, BEDC, M_METAL, 0.55f, 0.7f);
    bx(1.15f, 3.70f, 0.90f, 0.98f, 0.045f, 0.025f, BEDC, M_METAL, 0.55f, 0.7f);
    bx(0.15f, 3.70f, 0.25f, 0.025f, 0.045f, 0.65f, BEDC, M_METAL, 0.55f, 0.7f);
    bx(2.15f, 3.70f, 0.25f, 0.025f, 0.045f, 0.65f, BEDC, M_METAL, 0.55f, 0.7f);
    bx(0.10f, 3.795f, -0.40f, 0.04f, 0.555f, 0.04f, BEDC, M_METAL, 0.55f, 0.7f);
    bx(0.10f, 3.795f, 0.90f, 0.04f, 0.555f, 0.04f, BEDC, M_METAL, 0.55f, 0.7f);
    bx(0.10f, 4.30f, 0.25f, 0.035f, 0.05f, 0.65f, BEDC, M_METAL, 0.55f, 0.7f);
    bx(0.10f, 3.70f, 0.25f, 0.03f, 0.045f, 0.65f, BEDC, M_METAL, 0.55f, 0.7f);
    float spz[4] = {-0.15f, 0.15f, 0.45f, 0.75f};
    for (int k = 0; k < 4; k++)
        bx(0.10f, 4.00f, spz[k], 0.02f, 0.26f, 0.02f, BEDC, M_METAL, 0.55f, 0.7f);
    bx(2.17f, 3.595f, -0.40f, 0.04f, 0.355f, 0.04f, BEDC, M_METAL, 0.55f, 0.7f);
    bx(2.17f, 3.595f, 0.90f, 0.04f, 0.355f, 0.04f, BEDC, M_METAL, 0.55f, 0.7f);
    bx(2.17f, 3.90f, 0.25f, 0.03f, 0.05f, 0.65f, BEDC, M_METAL, 0.55f, 0.7f);
    float slx[4] = {0.55f, 1.00f, 1.45f, 1.85f};
    for (int k = 0; k < 4; k++)
        bx(slx[k], 3.76f, 0.25f, 0.04f, 0.015f, 0.63f, 0x7a5a3a, M_PLAIN, 0.85f);
    bxr(vec3{1.55f, 3.83f, 0.55f}, vec3{0.45f, 0.06f, 0.33f}, vec3{0.0f, 1.0f, 0.0f}, 0.12f, 0x948a72, M_CLOTH, 0.95f);

    // ---- Innenwaende / Tuerrahmen ----
    bx(-2.42f, 1.45f, -2.425f, 0.075f, 1.45f, 1.275f, 0xa49786, M_STONE, 0.88f);
    bx(-2.42f, 1.45f, 0.975f, 0.075f, 1.45f, 0.925f, 0xa49786, M_STONE, 0.88f);
    bx(-2.42f, 2.525f, -0.55f, 0.075f, 0.375f, 0.60f, 0xa49786, M_STONE, 0.88f);
    bx(-2.42f, 1.10f, -1.10f, 0.09f, 1.10f, 0.05f, 0x5a3b22, M_PLAIN, 0.85f);
    bx(-2.42f, 1.10f, 0.00f, 0.09f, 1.10f, 0.05f, 0x5a3b22, M_PLAIN, 0.85f);
    bx(-2.42f, 2.20f, -0.55f, 0.09f, 0.05f, 0.60f, 0x5a3b22, M_PLAIN, 0.85f);
    float th = 0.9f;
    bxr(vec3{-2.42f + 0.5f * sinf(th), 1.06f, -1.05f + 0.5f * cosf(th)},
        vec3{0.03f, 1.02f, 0.50f}, vec3{0.0f, 1.0f, 0.0f}, th, DOORC, M_PLAIN, 0.85f);

    bx(2.625f, 4.20f, 0.05f, 0.275f, 1.00f, 0.06f, 0xa49786, M_STONE, 0.88f);
    bx(3.40f, 5.075f, 0.05f, 0.50f, 0.125f, 0.06f, 0xa49786, M_STONE, 0.88f);
    bx(4.175f, 4.20f, 0.05f, 0.275f, 1.00f, 0.06f, 0xa49786, M_STONE, 0.88f);
    bx(4.925f, 3.65f, 0.05f, 0.475f, 0.45f, 0.06f, 0xa49786, M_STONE, 0.88f);
    bx(2.95f, 4.095f, 0.05f, 0.05f, 0.855f, 0.085f, 0x5a3b22, M_PLAIN, 0.85f);
    bx(3.85f, 4.095f, 0.05f, 0.05f, 0.855f, 0.085f, 0x5a3b22, M_PLAIN, 0.85f);
    bx(3.40f, 4.95f, 0.05f, 0.50f, 0.05f, 0.085f, 0x5a3b22, M_PLAIN, 0.85f);
    float th2 = 0.35f;
    bxr(vec3{3.80f - 0.40f * cosf(th2), 4.06f, 0.05f + 0.40f * sinf(th2)},
        vec3{0.40f, 0.82f, 0.03f}, vec3{0.0f, 1.0f, 0.0f}, th2, DOORC, M_PLAIN, 0.85f);

    // ---- Tapetenreste ----
    auto peelX = [&](float xw, float sgn, float z0, float yc, float w, float h, float ang, unsigned col) {
        float cx = xw + sgn * 0.5f * w * sinf(ang);
        float cz = z0 + 0.5f * w * cosf(ang);
        bxr(vec3{cx, yc, cz}, vec3{0.006f, h * 0.5f, w * 0.5f}, vec3{0.0f, 1.0f, 0.0f}, sgn * ang, col, M_PLAIN, 0.92f);
    };
    auto peelZ = [&](float zw, float sgn, float x0, float yc, float w, float h, float ang, unsigned col) {
        float cx = x0 + 0.5f * w * cosf(ang);
        float cz = zw + sgn * 0.5f * w * sinf(ang);
        bxr(vec3{cx, yc, cz}, vec3{w * 0.5f, h * 0.5f, 0.006f}, vec3{0.0f, 1.0f, 0.0f}, -sgn * ang, col, M_PLAIN, 0.92f);
    };
    bx(-5.197f, 1.50f, 0.30f, 0.006f, 1.00f, 0.70f, 0x7d8a74, M_PLAIN, 0.92f);
    bx(-5.189f, 1.90f, 0.55f, 0.006f, 0.45f, 0.30f, 0x9a8670, M_PLAIN, 0.92f);
    bx(-5.197f, 1.50f, -2.90f, 0.006f, 0.90f, 0.70f, 0x8a7f6e, M_PLAIN, 0.92f);
    peelX(-5.2f, 1.0f, 0.85f, 1.90f, 0.30f, 0.60f, 0.65f, 0x7d8a74);
    peelX(-5.2f, 1.0f, -3.40f, 1.20f, 0.25f, 0.70f, 0.55f, 0x8a7f6e);
    bx(-5.197f, 4.40f, 0.15f, 0.006f, 0.90f, 0.65f, 0x9a7f70, M_PLAIN, 0.92f);
    bx(-5.197f, 4.30f, 3.15f, 0.006f, 0.85f, 0.55f, 0x8a8a70, M_PLAIN, 0.92f);
    peelX(-5.2f, 1.0f, 0.55f, 4.50f, 0.32f, 0.60f, 0.60f, 0x9a7f70);
    peelX(-5.2f, 1.0f, 3.45f, 4.00f, 0.22f, 0.70f, 0.50f, 0x8a8a70);

    bx(-1.55f, 1.55f, -3.697f, 0.65f, 1.00f, 0.006f, 0x7b858a, M_PLAIN, 0.92f);
    bx(1.60f, 1.50f, -3.697f, 0.80f, 1.00f, 0.006f, 0x8f7d6a, M_PLAIN, 0.92f);
    bx(3.45f, 1.50f, -3.697f, 0.65f, 0.95f, 0.006f, 0x7f8a7a, M_PLAIN, 0.92f);
    peelZ(-3.7f, 1.0f, -2.05f, 1.35f, 0.28f, 0.70f, 0.55f, 0x7b858a);
    peelZ(-3.7f, 1.0f, 1.95f, 1.70f, 0.30f, 0.60f, 0.60f, 0x8f7d6a);
    bx(-1.55f, 4.35f, -3.697f, 0.70f, 0.85f, 0.006f, 0x8f7f70, M_PLAIN, 0.92f);
    bx(1.75f, 4.35f, -3.697f, 1.00f, 0.85f, 0.006f, 0x77857a, M_PLAIN, 0.92f);
    bx(4.75f, 4.30f, -3.697f, 0.45f, 0.80f, 0.006f, 0x9a8a72, M_PLAIN, 0.92f);
    peelZ(-3.7f, 1.0f, 2.35f, 4.45f, 0.28f, 0.60f, 0.55f, 0x77857a);

    bx(-1.50f, 1.55f, 3.697f, 1.00f, 1.00f, 0.006f, 0x8a7f6a, M_PLAIN, 0.92f);
    bx(-4.85f, 1.50f, 3.697f, 0.55f, 0.95f, 0.006f, 0x7f8a7a, M_PLAIN, 0.92f);
    peelZ(3.7f, -1.0f, -1.00f, 1.50f, 0.28f, 0.60f, 0.55f, 0x8a7f6a);
    bx(-1.50f, 4.30f, 3.697f, 0.98f, 0.85f, 0.006f, 0x8a6f66, M_PLAIN, 0.92f);
    bx(-4.85f, 4.30f, 3.697f, 0.55f, 0.85f, 0.006f, 0x77857f, M_PLAIN, 0.92f);
    peelZ(3.7f, -1.0f, -1.05f, 4.40f, 0.28f, 0.60f, 0.55f, 0x8a6f66);

    bx(5.197f, 1.50f, -1.20f, 0.006f, 0.95f, 0.35f, 0x7f8a7a, M_PLAIN, 0.92f);
    bx(5.197f, 1.50f, -3.65f, 0.006f, 0.95f, 0.30f, 0x8a7f6a, M_PLAIN, 0.92f);
    peelX(5.2f, -1.0f, -1.50f, 1.40f, 0.26f, 0.60f, 0.55f, 0x7f8a7a);
    bx(5.197f, 4.30f, -1.25f, 0.006f, 0.82f, 0.32f, 0x9a8670, M_PLAIN, 0.92f);
    bx(5.197f, 4.30f, -3.65f, 0.006f, 0.82f, 0.30f, 0x7f858a, M_PLAIN, 0.92f);
    peelX(5.2f, -1.0f, -1.45f, 4.45f, 0.24f, 0.55f, 0.50f, 0x9a8670);

    // ---- abgeplatzte Mauerecken ----
    bxr(vec3{-0.05f, 0.98f, 3.85f}, vec3{0.16f, 0.07f, 0.14f}, vec3{0,1,0}, 0.20f, 0x8a5443, M_STONE, 0.92f);
    bxr(vec3{0.85f, 0.29f, 3.85f}, vec3{0.15f, 0.06f, 0.13f}, vec3{0,1,0}, 0.25f, WALLC, M_STONE, 0.92f);
    bxr(vec3{-0.13f, 4.58f, 3.85f}, vec3{0.13f, 0.07f, 0.13f}, vec3{0,1,0}, -0.20f, 0x8a5443, M_STONE, 0.92f);
    bxr(vec3{0.10f, 3.54f, 3.85f}, vec3{0.17f, 0.06f, 0.12f}, vec3{0,1,0}, 0.40f, WALLC, M_STONE, 0.92f);
    bxr(vec3{5.35f, 0.90f, -0.42f}, vec3{0.14f, 0.08f, 0.16f}, vec3{0,1,0}, 0.30f, 0x8a5443, M_STONE, 0.92f);
    bxr(vec3{5.35f, 0.52f, -0.05f}, vec3{0.13f, 0.06f, 0.14f}, vec3{0,1,0}, -0.25f, WALLC, M_STONE, 0.92f);
    bxr(vec3{5.35f, 5.00f, -0.64f}, vec3{0.12f, 0.08f, 0.13f}, vec3{0,1,0}, 0.25f, 0x8a5443, M_STONE, 0.92f);
    bxr(vec3{5.35f, 3.78f, -0.30f}, vec3{0.14f, 0.07f, 0.12f}, vec3{0,1,0}, -0.30f, WALLC, M_STONE, 0.92f);

    // ---- Dach ----
    const float sA = sinf(atan2f(1.82f, 4.2f)), cA = cosf(atan2f(1.82f, 4.2f));
    const float slAng = atan2f(1.82f, 4.2f);
    const float phiNeg = PI - slAng, phiPos = slAng;
    const float RA = 2.2885f;
    const float cyR = 7.38f - sA * RA;
    const float czN = 0.05f - cA * RA;
    const float czP = -0.05f + cA * RA;
    for (int i = 0; i < 13; i++) {
        float x = -5.1f + 0.85f * i;
        if (i <= 10) {
            bxr(vec3{x, cyR, czN}, vec3{0.07f, 0.10f, RA}, vec3{1.0f, 0.0f, 0.0f}, phiNeg, WOODR, M_PLAIN, 0.85f);
        } else if (i == 11) {
            float L = 1.5f;
            bxr(vec3{x, 7.38f - sA * L, 0.05f - cA * L}, vec3{0.07f, 0.10f, L}, vec3{1.0f, 0.0f, 0.0f}, phiNeg, WOODR, M_PLAIN, 0.85f);
        } else {
            float L = 0.75f;
            bxr(vec3{x, 7.38f - sA * L, 0.05f - cA * L}, vec3{0.07f, 0.10f, L}, vec3{1.0f, 0.0f, 0.0f}, phiNeg, WOODR, M_PLAIN, 0.85f);
        }
    }
    float posFull[3] = {-5.1f, -4.25f, -3.4f};
    for (int k = 0; k < 3; k++)
        bxr(vec3{posFull[k], cyR, czP}, vec3{0.07f, 0.10f, RA}, vec3{1.0f, 0.0f, 0.0f}, phiPos, WOODR, M_PLAIN, 0.85f);
    float posStub[4] = {-2.55f, -1.7f, -0.85f, 0.0f};
    float posLen[4] = {1.4f, 0.9f, 0.6f, 0.4f};
    for (int k = 0; k < 4; k++) {
        float L = posLen[k];
        bxr(vec3{posStub[k], 7.38f - sA * L, -0.05f + cA * L}, vec3{0.07f, 0.10f, L}, vec3{1.0f, 0.0f, 0.0f}, phiPos, WOODR, M_PLAIN, 0.85f);
    }
    bx(0.0f, 7.40f, 0.0f, 5.45f, 0.11f, 0.11f, WOODR, M_PLAIN, 0.85f);
    // Dachflaechen -Z
    float pcy = cyR + cA * 0.148f, pcz = czN - sA * 0.148f;
    bxr(vec3{-3.875f, pcy, pcz}, vec3{1.575f, 0.05f, 2.30f}, vec3{1.0f, 0.0f, 0.0f}, phiNeg, 0x6a3f35, M_STONE, 0.85f);
    bxr(vec3{-0.75f, pcy, pcz}, vec3{1.55f, 0.05f, 2.30f}, vec3{1.0f, 0.0f, 0.0f}, phiNeg, 0x70443a, M_STONE, 0.85f);
    bxr(vec3{1.225f, pcy + sA * 1.10f, pcz + cA * 1.10f}, vec3{0.425f, 0.05f, 1.20f}, vec3{1.0f, 0.0f, 0.0f}, phiNeg, 0x66403a, M_STONE, 0.85f);
    bxr(vec3{2.00f, pcy + sA * 1.70f, pcz + cA * 1.70f}, vec3{0.35f, 0.05f, 0.60f}, vec3{1.0f, 0.0f, 0.0f}, phiNeg, 0x5e3a32, M_STONE, 0.85f);
    bxr(vec3{1.25f, pcy - sA * 1.85f, pcz - cA * 1.85f}, vec3{0.25f, 0.05f, 0.45f}, vec3{1.0f, 0.0f, 0.0f}, phiNeg, 0x66403a, M_STONE, 0.85f);
    // Dachlattenreihen
    float bcn = cyR + cA * 0.218f, bcz = czN - sA * 0.218f;
    for (int k = -2; k <= 2; k++) {
        float s = 0.85f * k;
        bxr(vec3{-2.35f, bcn - sA * s, bcz - cA * s}, vec3{3.10f, 0.024f, 0.035f}, vec3{1.0f, 0.0f, 0.0f}, phiNeg, 0x5d3730, M_STONE, 0.85f);
    }
    bx(-2.35f, 7.55f, 0.0f, 3.15f, 0.07f, 0.14f, 0x5a3630, M_STONE, 0.85f);
    // Pfetten
    float pcyN = cyR - cA * 0.185f, pczN = czN + sA * 0.185f;
    float ps[3] = {-1.2f, 0.2f, 1.6f};
    for (int k = 0; k < 3; k++)
        bx(0.0f, pcyN - sA * ps[k], pczN - cA * ps[k], 5.45f, 0.08f, 0.085f, WOODR, M_PLAIN, 0.85f);
    float pcyP = cyR - cA * 0.185f, pczP = czP - sA * 0.185f;
    bx(-3.325f, pcyP - sA * (-0.6f), pczP + cA * (-0.6f), 2.125f, 0.08f, 0.085f, WOODR, M_PLAIN, 0.85f);
    bx(-3.325f, pcyP - sA * 0.8f, pczP + cA * 0.8f, 2.125f, 0.08f, 0.085f, WOODR, M_PLAIN, 0.85f);
    // Deckenbalken
    bx(-4.5f, 5.52f, 0.0f, 0.06f, 0.06f, 3.70f, WOODR, M_PLAIN, 0.85f);
    bx(-2.9f, 5.52f, 0.0f, 0.06f, 0.06f, 3.70f, WOODR, M_PLAIN, 0.85f);
    bx(-1.3f, 5.52f, 0.0f, 0.06f, 0.06f, 3.70f, WOODR, M_PLAIN, 0.85f);
    bx(0.3f, 5.52f, -1.25f, 0.06f, 0.06f, 2.45f, WOODR, M_PLAIN, 0.85f);
    bx(1.9f, 5.52f, -1.80f, 0.06f, 0.06f, 1.90f, WOODR, M_PLAIN, 0.85f);
    bx(3.5f, 5.52f, -2.35f, 0.06f, 0.06f, 1.35f, WOODR, M_PLAIN, 0.85f);

    // ---- Schutt ----
    auto rchunk = [&](vec3 c, vec3 h, float yaw) {
        int kind = rg.i(5);
        if (kind == 0) bxr(c, h, vec3{0,1,0}, yaw, CONCC, M_STONE, 0.95f);
        else if (kind == 1) bxr(c, h, vec3{0,1,0}, yaw, 0x8a5443, M_STONE, 0.92f);
        else if (kind == 2) bxr(c, h, vec3{0,1,0}, yaw, 0xb0a894, M_PLAIN, 0.92f);
        else if (kind == 3) bxr(c, h, vec3{0,1,0}, yaw, 0x6f4a2c, M_PLAIN, 0.85f);
        else bxr(c, h, vec3{0,1,0}, yaw, 0x7c7a73, M_STONE, 0.95f);
    };
    auto heap = [&](float cx, float cz, float fy, float rad, int n0, int n1, int n2) {
        for (int k = 0; k < n0; k++) {
            float a = rg.r(0.0f, TAU), d = rg.r(0.0f, rad);
            float hx = rg.r(0.12f, 0.32f), hy = rg.r(0.06f, 0.15f), hz = rg.r(0.10f, 0.27f);
            rchunk(vec3{cx + d * cosf(a), fy + hy - 0.012f, cz + d * sinf(a)}, vec3{hx, hy, hz}, rg.r(0.0f, TAU));
        }
        for (int k = 0; k < n1; k++) {
            float a = rg.r(0.0f, TAU), d = rg.r(0.0f, rad * 0.68f);
            float hx = rg.r(0.10f, 0.25f), hy = rg.r(0.06f, 0.12f), hz = rg.r(0.09f, 0.21f);
            float yb = fy + 0.10f + rg.r(0.0f, 0.12f);
            rchunk(vec3{cx + d * cosf(a), yb + hy, cz + d * sinf(a)}, vec3{hx, hy, hz}, rg.r(0.0f, TAU));
        }
        for (int k = 0; k < n2; k++) {
            float a = rg.r(0.0f, TAU), d = rg.r(0.0f, rad * 0.38f);
            float hx = rg.r(0.10f, 0.22f), hy = rg.r(0.055f, 0.10f), hz = rg.r(0.09f, 0.18f);
            float yb = fy + 0.36f + rg.r(0.0f, 0.10f);
            rchunk(vec3{cx + d * cosf(a), yb + hy, cz + d * sinf(a)}, vec3{hx, hy, hz}, rg.r(0.0f, TAU));
        }
    };
    heap(3.75f, 2.75f, 0.025f, 0.65f, 6, 4, 2);
    heap(4.55f, 0.45f, 0.025f, 0.50f, 5, 3, 1);
    heap(2.30f, 1.00f, 0.025f, 0.42f, 4, 2, 1);
    heap(5.15f, 1.25f, 0.025f, 0.42f, 4, 2, 0);
    heap(4.75f, 3.15f, 0.0f, 0.85f, 8, 5, 3);
    heap(3.30f, 3.45f, 0.0f, 0.60f, 5, 3, 2);
    cyl(vec3{2.5f, 0.08f, 2.1f}, vec3{4.0f, 0.08f, 3.1f}, 0.075f, 0.075f, 8, 0x6b4526, M_PLAIN, 0.85f);
    cyl(vec3{3.5f, 0.08f, 2.4f}, vec3{4.9f, 0.08f, 2.9f}, 0.07f, 0.07f, 8, 0x5d3c22, M_PLAIN, 0.85f);
    cyl(vec3{4.2f, 0.08f, 0.1f}, vec3{5.0f, 0.08f, 1.5f}, 0.06f, 0.06f, 8, 0x6b4526, M_PLAIN, 0.85f);
    bxr(vec3{4.90f, 0.145f, 3.55f}, vec3{0.42f, 0.09f, 0.30f}, vec3{0.0f, 0.0f, 1.0f}, 0.10f, CONCC, M_STONE, 0.95f);
    bxr(vec3{3.40f, 0.11f, 3.50f}, vec3{0.28f, 0.07f, 0.22f}, vec3{0.0f, 0.0f, 1.0f}, -0.08f, CONCC, M_STONE, 0.95f);
    bxr(vec3{4.50f, 0.07f, 3.30f}, vec3{0.05f, 0.06f, 0.90f}, vec3{0.0f, 1.0f, 0.0f}, 0.70f, WOODR, M_PLAIN, 0.85f);
    tube(std::vector<vec3>{vec3{3.2f, 0.06f, 2.4f}, vec3{3.7f, 0.10f, 2.7f}, vec3{4.1f, 0.06f, 3.0f}}, 0.018f, 6, RUSTC, M_METAL, 0.65f, 0.6f);

    m.X = X0;
}
static void dsWire(MB &m) {
  if (NightMesh::append<grid_placed_dsWire>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(123);

    const float R = 0.45f;
    const float wr = 0.006f;
    const int TURNS = 16;
    const int PTS = 10;
    const float cxB = 0.456f;
    const float cyB = 0.456f;
    const float cyU = 0.456f + std::sqrt(0.912f * 0.912f - 0.456f * 0.456f);

    auto helix = [&](float cx, float cy, float z) -> vec3 {
        float th = -PI * 0.5f + TAU * (float)TURNS * (z + 6.0f) / 12.0f;
        return vec3{cx + R * std::cos(th), cy + R * std::sin(th), z};
    };

    vec3 centers[3] = {
        vec3{cxB, cyB, 0.0f},
        vec3{-cxB, cyB, 0.0f},
        vec3{0.0f, cyU, 0.0f}
    };

    m.st = S(0x70767B, M_METAL, 0.50f, 0.0f, 0.85f);

    const int NSEG = TURNS * PTS;
    for (int c = 0; c < 3; c++) {
        std::vector<vec3> pts;
        pts.reserve(NSEG + 1);
        for (int i = 0; i <= NSEG; i++) {
            float z = -6.0f + 12.0f * (float)i / (float)NSEG;
            pts.push_back(helix(centers[c].x, centers[c].y, z));
        }
        m.tube(pts, wr, 5);
    }

    for (int c = 0; c < 3; c++) {
        for (int i = 2; i <= 158; i += 4) {
            if (!r.chance(0.88f)) continue;
            float th = -PI * 0.5f + TAU * (float)i / (float)PTS;
            float z = -6.0f + 12.0f * (float)i / (float)NSEG;
            vec3 P{
                centers[c].x + R * std::cos(th),
                centers[c].y + R * std::sin(th),
                z
            };
            vec3 Tn = norm(vec3{
                -R * std::sin(th),
                R * std::cos(th),
                12.0f / (TAU * (float)TURNS)
            });
            vec3 D = cross(Tn, r.dir());
            if (len(D) < 0.05f) D = cross(Tn, vec3{0.0f, 0.0f, 1.0f});
            D = norm(D);
            if (D.y < 0.0f) D = vec3{D.x, -D.y, D.z};
            float L = r.r(0.055f, 0.090f);
            m.cyl(P - D * 0.004f, P + D * L, 0.0042f, 0.0008f, 4, false);
        }
    }

    const float baseX = 1.1316f;
    const float topX = 0.0924f;
    const float pLowY = 0.34494f;
    const float pUpY = 1.13476f;
    const float pLowXr = 0.93247f;
    const float pUpXr = 0.47647f;

    float zR[3] = {-3.60f, 0.15f, 3.90f};
    float zL[3] = {-3.15f, 0.60f, 4.35f};

    for (int s = 0; s < 2; s++) {
        float sx = s ? -1.0f : 1.0f;
        for (int i = 0; i < 3; i++) {
            float z = s ? zL[i] : zR[i];
            m.st = (r.i(2) == 0)
                ? S(0x6C4E35, M_PLAIN, 0.92f, 0.0f, 0.0f)
                : S(0x5E5344, M_PLAIN, 0.95f, 0.0f, 0.0f);
            m.cyl(vec3{sx * baseX, 0.0f, z}, vec3{sx * topX, 1.80f, z}, 0.056f, 0.048f, 8, true);
        }
    }

    m.st = S(0x6E442F, M_METAL, 0.82f, 0.0f, 0.45f);
    for (int s = 0; s < 2; s++) {
        float sx = s ? -1.0f : 1.0f;
        vec3 dir{sx * 0.5f, 0.866025f, 0.0f};
        for (int i = 0; i < 3; i++) {
            float z = s ? zL[i] : zR[i];
            vec3 pL{sx * pLowXr, pLowY, z};
            vec3 pU{sx * pUpXr, pUpY, z};
            m.cyl(pL - dir * 0.032f, pL + dir * 0.032f, 0.0552f, 0.0552f, 8, false);
            m.cyl(pU - dir * 0.032f, pU + dir * 0.032f, 0.0515f, 0.0515f, 8, false);
        }
    }

    float zBs[2] = {-4.875f, 4.875f};
    for (int b = 0; b < 2; b++) {
        float zb = zBs[b];

        m.st = S(0x565B60, M_METAL, 0.50f, 0.0f, 0.90f);
        m.X = X0 * mTrans(vec3{0.366f, 1.062f, zb})
                 * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, 2.094395f));
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{1.192f, 0.030f, 0.026f}, 0.006f);

        m.X = X0 * mTrans(vec3{-0.366f, 1.062f, zb})
                 * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, 1.047198f));
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{1.192f, 0.030f, 0.026f}, 0.006f);
        m.X = X0;

        m.st = S(0x4E5357, M_METAL, 0.62f, 0.0f, 0.85f);
        m.roundBox(vec3{0.974f, 0.020f, zb}, vec3{0.085f, 0.020f, 0.070f}, 0.005f);
        m.roundBox(vec3{-0.974f, 0.020f, zb}, vec3{0.085f, 0.020f, 0.070f}, 0.005f);

        m.st = S(0x42464A, M_METAL, 0.55f, 0.0f, 0.90f);
        m.cyl(vec3{0.0f, 1.6958f, zb - 0.062f}, vec3{0.0f, 1.6958f, zb + 0.062f}, 0.032f, 0.032f, 8, true);
        m.cyl(vec3{0.456f, 0.906f, zb - 0.048f}, vec3{0.456f, 0.906f, zb + 0.048f}, 0.024f, 0.024f, 6, true);
        m.cyl(vec3{-0.456f, 0.906f, zb - 0.048f}, vec3{-0.456f, 0.906f, zb + 0.048f}, 0.024f, 0.024f, 6, true);

        for (int s = -1; s <= 1; s += 2) {
            float sx = (float)s;
            m.cyl(vec3{sx * 1.015f, 0.036f, zb + 0.042f}, vec3{sx * 1.015f, 0.062f, zb + 0.042f}, 0.012f, 0.010f, 6, true);
            m.cyl(vec3{sx * 1.015f, 0.036f, zb - 0.042f}, vec3{sx * 1.015f, 0.062f, zb - 0.042f}, 0.012f, 0.010f, 6, true);
        }
    }

    auto sheet = [&](vec3 a, vec3 b, vec3 c, vec3 d) {
        m.quad(a, b, c, d);
        m.quad(d, c, b, a);
    };

    const float sgnCX = -0.06f;
    const float sgnCY = 1.30f;
    const float sgnCZ = -4.99f;
    const float ang = -0.12f;
    const float cA = std::cos(ang);
    const float sA = std::sin(ang);
    auto smap = [&](float u, float v, float w) -> vec3 {
        return vec3{
            sgnCX + u * cA - v * sA,
            sgnCY + u * sA + v * cA,
            sgnCZ + w
        };
    };

    const float uL = -0.255f, uC = 0.025f, uR = 0.260f;
    const float vB = -0.185f, vT = 0.195f;
    const float wLt = -0.045f, wLb = -0.065f;
    const float wRt = 0.022f, wRb = -0.060f;

    auto addPlate = [&](float u0, float u1, float u2, float vb, float vt, float dz) {
        auto P = [&](float u, float v, float w) -> vec3 { return smap(u, v, w + dz); };
        sheet(P(u0, vt, wLt), P(u1, vt, 0.0f), P(u1, vb, 0.0f), P(u0, vb, wLb));
        sheet(P(u1, vt, 0.0f), P(u2, vt, wRt), P(u2, vb, wRb), P(u1, vb, 0.0f));
    };
    auto leftW = [&](float u, float v) -> float {
        float fu = (uC - u) / (uC - uL);
        float fv = (v - vB) / (vT - vB);
        return fu * (wLb + (wLt - wLb) * fv);
    };
    auto rightW = [&](float u, float v) -> float {
        float fu = (u - uC) / (uR - uC);
        float fv = (v - vB) / (vT - vB);
        return fu * (wRb + (wRt - wRb) * fv);
    };

    m.st = S(0xD9A21F, M_PLAIN, 0.55f, 0.0f, 0.25f);
    addPlate(uL, uC, uR, vB, vT, 0.0f);
    addPlate(uL, uC, uR, vB, vT, 0.016f);

    m.st = S(0x1B1B1D, M_PLAIN, 0.65f, 0.0f, 0.20f);
    addPlate(-0.278f, uC, 0.282f, -0.208f, 0.218f, 0.008f);

    m.st = S(0x6E3A22, M_METAL, 0.85f, 0.0f, 0.20f);
    sheet(
        smap(-0.215f, -0.100f, leftW(-0.215f, -0.100f) - 0.003f),
        smap(-0.135f, -0.115f, leftW(-0.135f, -0.115f) - 0.003f),
        smap(-0.130f, -0.165f, leftW(-0.130f, -0.165f) - 0.003f),
        smap(-0.205f, -0.155f, leftW(-0.205f, -0.155f) - 0.003f)
    );

    m.st = S(0x4A4E52, M_METAL, 0.55f, 0.0f, 0.90f);

    vec3 rv1 = smap(-0.195f, 0.150f, leftW(-0.195f, 0.150f));
    vec3 rv2 = smap(0.195f, 0.155f, rightW(0.195f, 0.155f));
    m.cyl(vec3{rv1.x, rv1.y, rv1.z - 0.016f}, vec3{rv1.x, rv1.y, rv1.z + 0.004f}, 0.011f, 0.011f, 6, true);
    m.cyl(vec3{rv2.x, rv2.y, rv2.z - 0.016f}, vec3{rv2.x, rv2.y, rv2.z + 0.004f}, 0.011f, 0.011f, 6, true);

    vec3 st1 = smap(-0.195f, 0.150f, leftW(-0.195f, 0.150f) - 0.012f);
    vec3 st2 = smap(0.195f, 0.155f, rightW(0.195f, 0.155f) - 0.012f);
    m.cyl(st1, vec3{-0.018f, 1.682f, -4.905f}, 0.007f, 0.007f, 5, false);
    m.cyl(st2, vec3{0.018f, 1.682f, -4.905f}, 0.007f, 0.007f, 5, false);

    auto cloth = [&](float cx, float cy, float z, float width, float length, float phase, int col) {
        float th = -PI * 0.5f + TAU * (float)TURNS * (z + 6.0f) / 12.0f;
        vec3 P{cx + R * std::cos(th), cy + R * std::sin(th), z};
        vec3 T = norm(vec3{
            -R * std::sin(th),
            R * std::cos(th),
            12.0f / (TAU * (float)TURNS)
        });
        vec3 out{std::cos(th), std::sin(th), 0.0f};
        m.st = S(col, M_CLOTH, 0.95f, 0.0f, 0.0f);
        vec3 g[3][3];
        for (int j = 0; j < 3; j++) {
            float s = (float)j * 0.5f;
            for (int c = 0; c < 3; c++) {
                float cc = (float)(c - 1);
                float wid = width * 0.5f * (1.0f - 0.12f * s);
                float drop = length * s * (1.0f + 0.08f * std::sin(phase + cc * 1.7f) * s);
                if (j == 2) drop *= (1.0f + 0.12f * std::sin(phase * 1.7f + cc * 2.1f));
                g[j][c] = P + T * (cc * wid) + vec3{0.0f, -drop, 0.0f}
                        + out * (0.040f * s * s)
                        + vec3{0.0f, 0.0f, 0.035f * std::sin(phase + cc * 1.3f + 2.2f * s) * s};
            }
        }
        for (int j = 0; j < 2; j++) {
            for (int c = 0; c < 2; c++) {
                m.quad(g[j][c], g[j][c + 1], g[j + 1][c + 1], g[j + 1][c]);
                m.quad(g[j + 1][c], g[j + 1][c + 1], g[j][c + 1], g[j][c]);
            }
        }
    };

    cloth(0.0f, cyU, 1.125f, 0.18f, 0.60f, 0.7f, 0x8E3C34);
    cloth(0.0f, cyU, -2.625f, 0.16f, 0.44f, 2.1f, 0xB6AC92);
    cloth(cxB, cyB, -0.45f, 0.15f, 0.40f, 4.2f, 0x5A6142);
    cloth(-cxB, cyB, 2.7f, 0.16f, 0.38f, 5.3f, 0x3F4A55);

    m.X = X0;
}
static void dsAmmo(MB &m) {
  if (NightMesh::append<grid_placed_dsAmmo>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(91827);

    auto dquad = [&](vec3 a, vec3 b, vec3 c, vec3 d) {
        m.quad(a, b, c, d);
        m.quad(a, d, c, b);
    };

    auto pallet = [&](vec3 pos, float yaw) {
        m.X = X0 * mTrans(pos) * mQuat(qaxis({0,1,0}, yaw));
        float t = r.r(0,1);
        int col = (t < 0.35f) ? 0x8E7148 : ((t < 0.7f) ? 0x9A7C50 : 0x7E6440);
        m.st = S(col, M_PLAIN, 0.88f);
        for (int i = 0; i < 3; i++)
            m.box({0, 0.012f, -0.49f + 0.49f * i}, {0.50f, 0.012f, 0.055f});
        m.st = S(col, M_PLAIN, 0.85f);
        for (int ix = 0; ix < 2; ix++)
            for (int iz = 0; iz < 3; iz++)
                m.box({ix ? 0.39f : -0.39f, 0.065f, -0.49f + 0.49f * iz}, {0.06f, 0.041f, 0.05f});
        m.st = S(col, M_PLAIN, 0.90f);
        for (int i = 0; i < 5; i++)
            m.box({0, 0.123f, -0.50f + 0.25f * i}, {0.50f, 0.017f, 0.048f});
    };

    auto crate = [&](vec3 base, float yaw, float sx, float sy, float sz) {
        m.X = X0 * mTrans(base) * mQuat(qaxis({0,1,0}, yaw));
        float hx = sx * 0.5f, hy = sy * 0.5f, hz = sz * 0.5f;
        float t = r.r(0,1);
        int wood = (t < 0.34f) ? 0xA08052 : ((t < 0.67f) ? 0x927148 : 0xAD8A5B);
        m.st = S(wood, M_PLAIN, 0.82f);
        m.box({0, hy, 0}, {hx - 0.016f, hy - 0.014f, hz - 0.016f});
        m.box({0, sy - 0.012f, 0}, {hx - 0.03f, 0.012f, hz - 0.03f});
        for (int ix = 0; ix < 2; ix++)
            for (int iz = 0; iz < 2; iz++)
                m.box({ix ? hx - 0.032f : -(hx - 0.032f), hy, iz ? hz - 0.036f : -(hz - 0.036f)},
                      {0.032f, hy, 0.036f});
        for (int ix = 0; ix < 2; ix++) {
            float px = (ix ? 1.f : -1.f) * (hx - 0.022f);
            m.box({px, 0.045f, 0}, {0.022f, 0.026f, hz - 0.065f});
            m.box({px, sy - 0.045f, 0}, {0.022f, 0.026f, hz - 0.065f});
        }
        for (int b = 0; b < 2; b++) {
            float by = (b == 0) ? sy * 0.31f : sy * 0.69f;
            float tt = r.r(0,1);
            int bc = (tt < 0.68f) ? 0x585D63 : 0x6C4930;
            m.st = S(bc, M_METAL, 0.55f, 0.f, 0.65f);
            m.box({0, by, 0}, {hx + 0.004f, 0.019f, hz + 0.004f});
        }
        m.st = S(0x53575B, M_METAL, 0.50f, 0.f, 0.70f);
        float yh = sy * 0.60f;
        for (int s = 0; s < 2; s++) {
            float sg = s ? 1.f : -1.f;
            m.box({sg * (hx + 0.042f), yh, 0}, {0.014f, 0.014f, 0.112f});
            for (int e = 0; e < 2; e++) {
                float ez = (e ? 1.f : -1.f) * 0.102f;
                m.box({sg * (hx + 0.020f), yh, ez}, {0.034f, 0.016f, 0.020f});
            }
        }
    };

    auto bag = [&](float px, float py, float pz, float yaw, float len, float hh, float roll) {
        m.X = X0 * mTrans({px, py, pz}) * mQuat(qaxis({0,1,0}, yaw)) * mQuat(qaxis({1,0,0}, roll));
        float t = r.r(0,1);
        int col = (t < 0.25f) ? 0xA18F63 : ((t < 0.50f) ? 0x8C7A52 : ((t < 0.78f) ? 0x9B8960 : 0x7B6A49));
        m.st = S(col, M_CLOTH, 0.93f, 0.f, 0.f);
        m.ball({0,0,0}, {len, hh, 0.17f + r.r(-0.012f, 0.012f)}, 7, 4);
    };

    auto jerry = [&](vec3 pos, float yaw, bool lying, int colorIdx) {
        if (!lying)
            m.X = X0 * mTrans(pos) * mQuat(qaxis({0,1,0}, yaw));
        else
            m.X = X0 * mTrans(pos) * mQuat(qaxis({0,1,0}, yaw)) * mQuat(qaxis({1,0,0}, PI * 0.5f));
        int col = (colorIdx == 0) ? 0x4C5A38 : ((colorIdx == 1) ? 0x8C3A2C : ((colorIdx == 2) ? 0x3A4D58 : 0x6B5B33));
        m.st = S(col, M_METAL, 0.56f, 0.f, 0.45f);
        m.box({0, 0.17f, 0}, {0.172f, 0.17f, 0.082f});
        m.box({0, 0.405f, 0}, {0.155f, 0.065f, 0.074f});
        m.st = S(col, M_METAL, 0.62f, 0.f, 0.40f);
        m.box({0, 0.185f, 0.084f}, {0.118f, 0.108f, 0.006f});
        m.box({0, 0.185f, -0.084f}, {0.118f, 0.108f, 0.006f});
        m.st = S(col, M_METAL, 0.52f, 0.f, 0.50f);
        m.box({-0.086f, 0.486f, 0}, {0.016f, 0.016f, 0.080f});
        m.box({0.004f, 0.486f, 0}, {0.016f, 0.016f, 0.080f});
        m.box({0.094f, 0.486f, 0}, {0.016f, 0.016f, 0.080f});
        m.st = S(0x3C3F42, M_METAL, 0.45f, 0.f, 0.80f);
        m.cyl({0.134f, 0.465f, 0.036f}, {0.134f, 0.505f, 0.036f}, 0.023f, 0.023f, 6, true);
    };

    auto drumStand = [&](float px, float pz, float yaw, int colorIdx, bool rust) {
        m.X = X0 * mTrans({px, 0.f, pz}) * mQuat(qaxis({0,1,0}, yaw));
        int col = (colorIdx == 0) ? 0x54643B : ((colorIdx == 1) ? 0x7A4B33 :
                  ((colorIdx == 2) ? 0x3F5663 : ((colorIdx == 3) ? 0x8A3E2C : 0x4C5038)));
        m.st = S(col, M_METAL, 0.58f, 0.f, 0.60f);
        m.cyl({0,0,0}, {0,0.88f,0}, 0.29f, 0.29f, 12, true);
        m.st = S(col, M_METAL, 0.50f, 0.f, 0.70f);
        m.cyl({0,0.28f,0}, {0,0.32f,0}, 0.302f, 0.302f, 12, false);
        m.cyl({0,0.56f,0}, {0,0.60f,0}, 0.302f, 0.302f, 12, false);
        if (rust) {
            m.st = S(0x74492B, M_METAL, 0.86f, 0.f, 0.15f);
            m.cyl({0,0.09f,0}, {0,0.21f,0}, 0.292f, 0.292f, 12, false);
        }
        m.st = S(0x3F4347, M_METAL, 0.48f, 0.f, 0.80f);
        m.cyl({0.17f, 0.878f, 0.06f}, {0.17f, 0.915f, 0.06f}, 0.027f, 0.027f, 6, true);
    };

    auto drumLying = [&](vec3 c, float yawZ, int colorIdx, bool rust) {
        m.X = X0 * mTrans(c) * mQuat(qaxis({0,1,0}, yawZ));
        int col = (colorIdx == 0) ? 0x54643B : ((colorIdx == 1) ? 0x7A4B33 :
                  ((colorIdx == 2) ? 0x3F5663 : ((colorIdx == 3) ? 0x8A3E2C : 0x4C5038)));
        m.st = S(col, M_METAL, 0.58f, 0.f, 0.60f);
        m.cyl({-0.44f,0,0}, {0.44f,0,0}, 0.29f, 0.29f, 12, true);
        m.st = S(col, M_METAL, 0.50f, 0.f, 0.70f);
        m.cyl({-0.17f,0,0}, {-0.13f,0,0}, 0.302f, 0.302f, 12, false);
        m.cyl({0.13f,0,0}, {0.17f,0,0}, 0.302f, 0.302f, 12, false);
        if (rust) {
            m.st = S(0x74492B, M_METAL, 0.86f, 0.f, 0.15f);
            m.cyl({-0.35f,0,0}, {-0.23f,0,0}, 0.292f, 0.292f, 12, false);
        }
        m.st = S(0x3F4347, M_METAL, 0.48f, 0.f, 0.80f);
        m.cyl({0.432f, 0.16f, 0.06f}, {0.468f, 0.16f, 0.06f}, 0.024f, 0.024f, 6, true);
    };

    // Holzkisten auf Palette + halb zurueckgeschlagene Plane
    pallet({-2.35f, 0.f, -1.30f}, 0.f);
    crate({-2.35f, 0.14f, -1.575f}, 0.032f, 0.50f, 0.44f, 0.54f);
    crate({-2.35f, 0.14f, -1.025f}, -0.022f, 0.50f, 0.44f, 0.54f);
    crate({-2.36f, 0.58f, -1.570f}, -0.040f, 0.50f, 0.44f, 0.54f);
    crate({-2.34f, 0.58f, -1.025f}, 0.036f, 0.50f, 0.44f, 0.54f);
    crate({-2.36f, 1.02f, -1.30f}, 0.f, 0.46f, 0.44f, 0.50f);

    m.X = X0;
    m.st = S(0x596142, M_CLOTH, 0.94f, 0.f, 0.f);
    auto tarpPt = [&](int i, int j) -> vec3 {
        float u = i / 4.0f, v = j / 6.0f;
        float x = lerp(-2.598f, -2.326f, u);
        float z = lerp(-1.525f, -1.075f, v) + 0.012f * std::sin(u * 5.5f + v * 2.6f);
        float y = 1.466f + 0.006f * std::sin(v * 11.0f + u * 2.2f)
                + 0.0045f * std::sin(u * 9.0f - v * 5.0f);
        return {x, y, z};
    };
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 6; j++)
            dquad(tarpPt(i,j), tarpPt(i+1,j), tarpPt(i+1,j+1), tarpPt(i,j+1));
    vec3 sk[4][7];
    for (int j = 0; j < 7; j++) {
        vec3 top = tarpPt(0, j);
        float v = j / 6.0f;
        for (int s = 0; s < 4; s++) {
            float u = s / 3.0f;
            float yy = lerp(top.y, 0.96f, u);
            float xx = top.x - 0.030f * u + 0.010f * std::sin(v * 8.0f + u * 3.0f) * u;
            float zz = top.z + 0.020f * u * std::sin(v * 7.0f + 1.0f);
            sk[s][j] = {xx, yy, zz};
        }
    }
    for (int s = 0; s < 3; s++)
        for (int j = 0; j < 6; j++)
            dquad(sk[s][j], sk[s+1][j], sk[s+1][j+1], sk[s][j+1]);
    m.st = S(0x596142, M_CLOTH, 0.94f, 0.f, 0.f);
    m.cyl({-2.30f, 1.535f, -1.535f}, {-2.30f, 1.535f, -1.065f}, 0.075f, 0.075f, 10, true);
    m.st = S(0x3A3A32, M_CLOTH, 0.90f, 0.f, 0.f);
    m.cyl({-2.30f, 1.535f, -1.465f}, {-2.30f, 1.535f, -1.435f}, 0.079f, 0.079f, 10, true);
    m.cyl({-2.30f, 1.535f, -1.175f}, {-2.30f, 1.535f, -1.145f}, 0.079f, 0.079f, 10, true);

    // Granatenstapel auf Palette
    pallet({-1.15f, 0.f, -1.35f}, 0.f);
    auto shell = [&](float x, float y, float z) {
        m.X = X0 * mTrans({x, y, z});
        m.st = S(0x4F5B37, M_METAL, 0.60f, 0.f, 0.35f);
        m.cyl({-0.26f,0,0}, {0.12f,0,0}, 0.045f, 0.045f, 8, true);
        m.st = S(0x8B7645, M_METAL, 0.45f, 0.f, 0.60f);
        m.cyl({0.12f,0,0}, {0.26f,0,0}, 0.045f, 0.012f, 8, true);
    };
    for (int k = 0; k < 5; k++) shell(-1.12f, 0.185f, -1.36f + (k - 2) * 0.091f);
    for (int k = 0; k < 4; k++) shell(-1.12f, 0.2638f, -1.36f + (k - 1.5f) * 0.091f);
    for (int k = 0; k < 3; k++) shell(-1.12f, 0.3426f, -1.36f + (k - 1) * 0.091f);

    // Leerer Palettenstapel mit liegendem Kanister
    pallet({1.35f, 0.f, -1.55f}, 0.10f);
    pallet({1.36f, 0.14f, -1.56f}, -0.07f);

    // Jerrykanister (4 stehend, 1 liegend auf Palette)
    jerry({2.23f, 0.f, -1.63f}, 0.05f, false, 0);
    jerry({2.585f, 0.f, -1.63f}, -0.04f, false, 1);
    jerry({2.94f, 0.f, -1.63f}, 0.07f, false, 2);
    jerry({2.26f, 0.f, -1.22f}, 1.52f, false, 0);
    jerry({1.306f, 0.370f, -1.762f}, 0.26f, true, 1);

    // 5 stehende Benzinfässer
    drumStand(-2.55f, 1.84f, 0.06f, 1, true);
    drumStand(-1.94f, 1.84f, -0.04f, 0, false);
    drumStand(-1.33f, 1.84f, 0.05f, 2, true);
    drumStand(-0.72f, 1.84f, -0.06f, 0, false);
    drumStand(-0.11f, 1.84f, 0.03f, 3, true);
    // 3 liegende Fässer (zwei unten, eines oben) + eines längs
    drumLying({1.52f, 0.29f, 0.94f}, 0.f, 0, false);
    drumLying({1.52f, 0.29f, 1.52f}, 0.f, 1, true);
    drumLying({1.52f, 0.7923f, 1.23f}, 0.f, 2, false);
    drumLying({0.72f, 0.29f, 1.30f}, PI * 0.5f, 3, false);

    // Handhubwagen
    m.X = X0;
    m.st = S(0x5E6469, M_METAL, 0.50f, 0.f, 0.75f);
    m.box({2.52f, 0.095f, 0.17f}, {0.53f, 0.024f, 0.075f});
    m.box({2.52f, 0.095f, 0.53f}, {0.53f, 0.024f, 0.075f});
    m.box({2.02f, 0.095f, 0.35f}, {0.04f, 0.028f, 0.235f});
    m.st = S(0x1C1D1E, M_RUBBER, 0.85f, 0.f, 0.f);
    m.cyl({2.99f, 0.045f, 0.138f}, {2.99f, 0.045f, 0.202f}, 0.045f, 0.045f, 8, true);
    m.cyl({2.99f, 0.045f, 0.498f}, {2.99f, 0.045f, 0.562f}, 0.045f, 0.045f, 8, true);
    m.cyl({1.95f, 0.07f, 0.250f}, {1.95f, 0.07f, 0.300f}, 0.07f, 0.07f, 8, true);
    m.cyl({1.95f, 0.07f, 0.400f}, {1.95f, 0.07f, 0.450f}, 0.07f, 0.07f, 8, true);
    m.st = S(0xCC5522, M_CARPAINT, 0.42f, 0.f, 0.25f);
    m.box({1.94f, 0.21f, 0.35f}, {0.075f, 0.11f, 0.10f});
    m.st = S(0x484C50, M_METAL, 0.50f, 0.f, 0.80f);
    m.cyl({1.86f, 0.29f, 0.288f}, {1.86f, 0.29f, 0.412f}, 0.042f, 0.042f, 8, true);
    m.st = S(0xCC5522, M_CARPAINT, 0.42f, 0.f, 0.25f);
    std::vector<vec3> pts = { vec3{1.90f,0.30f,0.35f}, vec3{1.82f,0.48f,0.35f},
                              vec3{1.73f,0.74f,0.35f}, vec3{1.66f,0.98f,0.35f} };
    m.tube(pts, 0.022f, 6);
    m.st = S(0x1D1E1F, M_RUBBER, 0.85f, 0.f, 0.f);
    m.cyl({1.66f, 0.98f, 0.14f}, {1.66f, 0.98f, 0.56f}, 0.026f, 0.026f, 8, true);
    m.st = S(0x33363A, M_METAL, 0.50f, 0.f, 0.80f);
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            m.box({2.017f, 0.15f + 0.12f * i, 0.29f + 0.12f * j}, {0.006f, 0.012f, 0.012f});

    // Sandsackumrandung mit Eingang vorne (Z -0.36 .. 1.55)
    // Rückwand
    for (int k = 0; k < 7; k++) {
        float z = -2.115f + 0.705f * k + r.r(-0.012f, 0.012f);
        float hh = 0.10f + r.r(-0.005f, 0.005f);
        bag(-3.32f + r.r(-0.008f, 0.008f), hh, z, PI * 0.5f + r.r(-0.045f, 0.045f),
            0.355f + r.r(-0.018f, 0.020f), hh, 0.f);
    }
    for (int k = 0; k < 7; k++) {
        float z = -2.115f + 0.705f * k + r.r(-0.04f, 0.04f);
        bag(-3.315f + r.r(-0.01f, 0.01f), 0.292f, z, PI * 0.5f + r.r(-0.07f, 0.07f),
            0.355f + r.r(-0.02f, 0.02f), 0.10f, r.r(-0.055f, 0.055f));
    }
    float bz[4] = {-1.93f, -0.56f, 0.74f, 2.00f};
    for (int k = 0; k < 4; k++)
        bag(-3.31f + r.r(-0.015f, 0.015f), 0.485f, bz[k] + r.r(-0.04f, 0.04f),
            PI * 0.5f + r.r(-0.09f, 0.09f), 0.35f + r.r(-0.02f, 0.02f), 0.10f, r.r(-0.05f, 0.05f));

    // Linke Wand
    for (int k = 0; k < 9; k++) {
        float x = -2.80f + 0.70f * k + r.r(-0.015f, 0.015f);
        float hh = 0.10f + r.r(-0.005f, 0.005f);
        bag(x, hh, -2.32f + r.r(-0.008f, 0.008f), r.r(-0.045f, 0.045f),
            0.35f + r.r(-0.015f, 0.020f), hh, 0.f);
    }
    for (int k = 0; k < 9; k++) {
        float x = -2.79f + 0.70f * k + r.r(-0.05f, 0.05f);
        bag(x, 0.292f, -2.315f + r.r(-0.01f, 0.01f), r.r(-0.07f, 0.07f),
            0.35f + r.r(-0.02f, 0.02f), 0.10f, r.r(-0.055f, 0.055f));
    }
    float lx[2] = {-2.28f, 1.72f};
    for (int k = 0; k < 2; k++)
        bag(lx[k] + r.r(-0.04f, 0.04f), 0.485f, -2.31f + r.r(-0.015f, 0.015f),
            r.r(-0.09f, 0.09f), 0.35f + r.r(-0.02f, 0.02f), 0.10f, r.r(-0.05f, 0.05f));

    // Rechte Wand
    for (int k = 0; k < 9; k++) {
        float x = -2.80f + 0.70f * k + r.r(-0.015f, 0.015f);
        float hh = 0.10f + r.r(-0.005f, 0.005f);
        bag(x, hh, 2.32f + r.r(-0.008f, 0.008f), r.r(-0.045f, 0.045f),
            0.35f + r.r(-0.015f, 0.020f), hh, 0.f);
    }
    for (int k = 0; k < 9; k++) {
        float x = -2.79f + 0.70f * k + r.r(-0.05f, 0.05f);
        bag(x, 0.292f, 2.315f + r.r(-0.01f, 0.01f), r.r(-0.07f, 0.07f),
            0.35f + r.r(-0.02f, 0.02f), 0.10f, r.r(-0.055f, 0.055f));
    }
    float rx[2] = {-2.05f, 0.90f};
    for (int k = 0; k < 2; k++)
        bag(rx[k] + r.r(-0.04f, 0.04f), 0.485f, 2.31f + r.r(-0.015f, 0.015f),
            r.r(-0.09f, 0.09f), 0.35f + r.r(-0.02f, 0.02f), 0.10f, r.r(-0.05f, 0.05f));

    // Vordere linke Wandseite
    float flz[3] = {-2.13f, -1.42f, -0.71f};
    for (int k = 0; k < 3; k++) {
        float z = flz[k] + r.r(-0.015f, 0.015f);
        float hh = 0.10f + r.r(-0.005f, 0.005f);
        bag(3.32f + r.r(-0.008f, 0.008f), hh, z, PI * 0.5f + r.r(-0.045f, 0.045f),
            0.35f + r.r(-0.015f, 0.020f), hh, 0.f);
    }
    for (int k = 0; k < 3; k++) {
        float z = flz[k] + r.r(-0.04f, 0.04f);
        bag(3.315f + r.r(-0.01f, 0.01f), 0.292f, z, PI * 0.5f + r.r(-0.07f, 0.07f),
            0.35f + r.r(-0.02f, 0.02f), 0.10f, r.r(-0.055f, 0.055f));
    }
    bag(3.31f + r.r(-0.015f, 0.015f), 0.485f, -1.42f + r.r(-0.04f, 0.04f),
        PI * 0.5f + r.r(-0.09f, 0.09f), 0.35f + r.r(-0.02f, 0.02f), 0.10f, r.r(-0.05f, 0.05f));

    // Vordere rechte Wandseite (laengerer Sack)
    bag(3.32f, 0.10f, 2.02f, PI * 0.5f + 0.02f, 0.465f, 0.10f, 0.f);
    bag(3.315f, 0.292f, 2.015f, PI * 0.5f - 0.03f, 0.46f, 0.10f, 0.03f);

    m.X = X0;
}
static void dsApc(MB &m)
{
  if (NightMesh::append<grid_placed_dsApc>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(0x5EED17);

    auto V = [](float x, float y, float z) { vec3 v; v.x = x; v.y = y; v.z = z; return v; };

    const auto oliv  = S(0x4E5A38, M_PLAIN, 0.74f, 0.0f, 0.12f);
    const auto olivL = S(0x57633F, M_PLAIN, 0.78f, 0.0f, 0.10f);
    const auto olivD = S(0x3D482D, M_PLAIN, 0.80f, 0.0f, 0.16f);
    const auto dust  = S(0x9B8A68, M_PLAIN, 0.96f, 0.0f, 0.0f);
    const auto dust2 = S(0x877756, M_PLAIN, 0.95f, 0.0f, 0.0f);
    const auto steel = S(0x3B3E3C, M_METAL, 0.48f, 0.0f, 0.65f);
    const auto dark  = S(0x242725, M_METAL, 0.60f, 0.0f, 0.55f);
    const auto tire  = S(0x1D1E1B, M_RUBBER, 0.90f, 0.0f, 0.0f);
    const auto tireD = S(0x3A372E, M_RUBBER, 0.95f, 0.0f, 0.0f);
    const auto hub   = S(0x5A5C4A, M_METAL, 0.58f, 0.0f, 0.45f);
    const auto rope  = S(0x9C8C69, M_CLOTH, 0.95f, 0.0f, 0.0f);
    const auto cloth = S(0x6E6B4A, M_CLOTH, 0.95f, 0.0f, 0.0f);
    const auto glass = S(0x0E1A20, M_PLAIN, 0.12f, 0.0f, 0.35f);
    const auto lamp  = S(0xFFF1C4, M_PLAIN, 0.18f, 1.6f, 0.0f);
    const auto wood  = S(0x6B5233, M_PLAIN, 0.85f, 0.0f, 0.0f);

    const float hb = 1.00f, ht = 0.92f, yb = 0.68f, yt = 1.62f;
    auto hw = [&](float y) { return hb - (hb - ht) * (y - yb) / (yt - yb); };
    vec3 q0 = V(-3.45f, 0.68f, 0.0f);
    vec3 q1 = V( 3.35f, 0.68f, 0.0f);
    vec3 q2 = V( 3.60f, 0.94f, 0.0f);
    vec3 q3 = V( 2.30f, 1.62f, 0.0f);
    vec3 q4 = V(-3.36f, 1.62f, 0.0f);
    vec3 q5 = V(-3.60f, 1.05f, 0.0f);
    auto HP = [&](vec3 p, float s) { return V(p.x, p.y, s * hw(p.y)); };

    m.st = oliv;
    m.quad(HP(q0, 1), HP(q1, 1), HP(q2, 1), HP(q3, 1));
    m.quad(HP(q0, 1), HP(q3, 1), HP(q4, 1), HP(q5, 1));
    m.quad(HP(q3, -1), HP(q2, -1), HP(q1, -1), HP(q0, -1));
    m.quad(HP(q5, -1), HP(q4, -1), HP(q3, -1), HP(q0, -1));
    m.quad(HP(q0, 1), HP(q0, -1), HP(q1, -1), HP(q1, 1));
    m.quad(HP(q1, 1), HP(q1, -1), HP(q2, -1), HP(q2, 1));
    m.quad(HP(q2, 1), HP(q2, -1), HP(q3, -1), HP(q3, 1));
    m.quad(HP(q3, 1), HP(q3, -1), HP(q4, -1), HP(q4, 1));
    m.quad(HP(q4, 1), HP(q4, -1), HP(q5, -1), HP(q5, 1));
    m.quad(HP(q5, 1), HP(q5, -1), HP(q0, -1), HP(q0, 1));

    const float glAng = -std::atan2(0.68f, 1.30f);
    m.X = X0 * mTrans(V(2.962f, 1.303f, 0.0f)) * mQuat(qaxis(V(0, 0, 1), glAng));
    m.st = olivL;
    m.box(V(0, 0, 0), V(0.52f, 0.027f, 0.74f));
    m.st = olivD;
    for (int k = 0; k < 4; ++k) {
        float rz = -0.50f + 0.3333f * (float)k;
        m.box(V(0.0f, 0.038f, rz), V(0.43f, 0.016f, 0.022f));
    }
    m.st = steel;
    for (int ix = -1; ix <= 1; ix += 2) {
        for (int iz = -1; iz <= 1; iz += 2) {
            m.box(V((float)ix * 0.43f, 0.04f, (float)iz * 0.62f), V(0.028f, 0.02f, 0.028f));
        }
    }
    m.box(V(0.0f, 0.04f, -0.62f), V(0.028f, 0.02f, 0.028f));
    m.box(V(0.0f, 0.04f,  0.62f), V(0.028f, 0.02f, 0.028f));
    m.cyl(V(0.47f, 0.0f, -0.56f), V(0.47f, 0.0f, -0.40f), 0.035f, 0.035f, 8, true);
    m.cyl(V(0.47f, 0.0f,  0.40f), V(0.47f, 0.0f,  0.56f), 0.035f, 0.035f, 8, true);
    m.X = X0;

    for (int side = -1; side <= 1; side += 2) {
        float hz = (float)side * 0.44f;
        m.st = olivL;
        m.cyl(V(1.95f, 1.62f, hz), V(1.95f, 1.655f, hz), 0.275f, 0.27f, 10, true);
        m.st = oliv;
        m.cyl(V(1.95f, 1.65f, hz), V(1.95f, 1.70f, hz), 0.235f, 0.23f, 10, true);
        m.st = dark;
        m.box(V(1.95f, 1.715f, hz), V(0.10f, 0.014f, 0.032f));
        m.box(V(1.95f, 1.70f, hz), V(0.028f, 0.02f, 0.028f));
        m.box(V(1.70f, 1.675f, hz), V(0.035f, 0.032f, 0.055f));
        for (int p = -1; p <= 1; ++p) {
            float pz = hz + (float)p * 0.13f;
            m.st = olivD;
            m.box(V(2.16f, 1.685f, pz), V(0.075f, 0.065f, 0.048f));
            m.st = glass;
            float xg = 2.237f;
            m.quad(V(xg, 1.635f, pz + 0.035f), V(xg, 1.635f, pz - 0.035f),
                   V(xg, 1.725f, pz - 0.035f), V(xg, 1.725f, pz + 0.035f));
        }
    }

    m.st = olivD;
    m.box(V(-2.68f, 1.632f, 0.0f), V(0.42f, 0.022f, 0.56f));
    m.st = dark;
    for (int k = 0; k < 5; ++k) {
        float gx = -2.98f + 0.16f * (float)k;
        m.box(V(gx, 1.658f, 0.0f), V(0.045f, 0.014f, 0.50f));
    }

    const float rearAng = std::atan2(0.57f, 0.24f);
    m.X = X0 * mTrans(V(-3.500f, 1.344f, 0.0f)) * mQuat(qaxis(V(0, 0, 1), rearAng));
    m.st = olivL;
    m.box(V(0, 0, 0), V(0.20f, 0.024f, 0.42f));
    m.st = dark;
    m.box(V(-0.12f, 0.040f, 0.0f), V(0.022f, 0.016f, 0.11f));
    m.box(V(-0.12f, 0.034f, -0.09f), V(0.024f, 0.02f, 0.022f));
    m.box(V(-0.12f, 0.034f,  0.09f), V(0.024f, 0.02f, 0.022f));
    for (int s = -1; s <= 1; s += 2) {
        m.box(V(0.17f, 0.022f, (float)s * 0.31f), V(0.032f, 0.026f, 0.055f));
    }
    m.X = X0;

    m.st = dark;
    m.cyl(V(-3.12f, 1.731f, 0.68f), V(-2.38f, 1.731f, 0.68f), 0.11f, 0.11f, 10, true);
    m.st = steel;
    m.box(V(-3.00f, 1.731f, 0.68f), V(0.026f, 0.12f, 0.12f));
    m.box(V(-2.53f, 1.731f, 0.68f), V(0.026f, 0.12f, 0.12f));
    m.st = dark;
    {
        std::vector<vec3> ep;
        ep.push_back(V(-3.10f, 1.72f, 0.68f));
        ep.push_back(V(-3.22f, 1.66f, 0.68f));
        ep.push_back(V(-3.38f, 1.54f, 0.68f));
        ep.push_back(V(-3.50f, 1.35f, 0.68f));
        ep.push_back(V(-3.545f, 1.20f, 0.68f));
        m.tube(ep, 0.052f, 8);
    }

    for (int side = -1; side <= 1; side += 2) {
        float s = (float)side;
        m.st = oliv;
        m.roundBox(V(-0.20f, 1.17f, s * 1.20f), V(3.05f, 0.03f, 0.25f), 0.018f);
        m.st = olivD;
        for (int k = 0; k < 4; ++k) {
            float bx = -2.00f + 1.30f * (float)k;
            m.box(V(bx, 1.11f, s * 1.02f), V(0.075f, 0.04f, 0.11f));
        }
        m.st = olivL;
        m.box(V(-0.125f, 1.22f, s * 1.20f), V(0.975f, 0.02f, 0.18f));
        m.st = tireD;
        for (int k = 0; k < 5; ++k) {
            float rx = -0.95f + 0.41f * (float)k;
            m.box(V(rx, 1.246f, s * 1.20f), V(0.035f, 0.018f, 0.165f));
        }
        m.st = dust;
        m.box(V(-0.16f, 1.205f, s * 1.34f), V(2.87f, 0.012f, 0.10f));

        m.st = olivL;
        m.box(V(-1.75f, 1.41f, s * 0.947f), V(1.15f, 0.16f, 0.033f));
        m.box(V( 0.85f, 1.41f, s * 0.947f), V(1.25f, 0.16f, 0.033f));
        m.st = steel;
        for (int pl = 0; pl < 2; ++pl) {
            float cx = (pl == 0) ? -1.75f : 0.85f;
            float hx = (pl == 0) ? 1.15f : 1.25f;
            for (int a = -1; a <= 1; a += 2) {
                for (int b = -1; b <= 1; b += 2) {
                    m.box(V(cx + (float)a * (hx - 0.14f), 1.41f + (float)b * 0.11f, s * 0.984f),
                          V(0.03f, 0.03f, 0.014f));
                }
            }
        }
        for (int k = 0; k < 4; ++k) {
            float px = (k % 2 == 0) ? rng.r(-2.6f, -0.9f) : rng.r(-0.15f, 1.75f);
            float py = rng.r(1.33f, 1.49f);
            float hxp = rng.r(0.10f, 0.24f);
            float hyp = rng.r(0.03f, 0.065f);
            m.st = (k % 2 == 0) ? dust : dust2;
            m.box(V(px, py, s * 0.978f), V(hxp, hyp, 0.018f));
        }
        m.st = dust2;
        m.box(V(-0.10f, 0.77f, s * 0.995f), V(3.20f, 0.09f, 0.014f));
    }

    m.st = wood;
    m.tube(std::vector<vec3>{V(-2.72f, 1.42f, -1.02f), V(-1.90f, 1.42f, -1.02f)}, 0.026f, 6);
    m.st = steel;
    m.box(V(-1.74f, 1.42f, -1.005f), V(0.17f, 0.14f, 0.022f));
    m.box(V(-1.74f, 1.48f, -1.033f), V(0.15f, 0.012f, 0.012f));
    m.box(V(-1.74f, 1.36f, -1.033f), V(0.15f, 0.012f, 0.012f));
    m.box(V(-2.735f, 1.42f, -1.02f), V(0.022f, 0.085f, 0.022f));
    m.st = dark;
    m.box(V(-2.42f, 1.42f, -1.00f), V(0.04f, 0.055f, 0.045f));
    m.box(V(-2.02f, 1.42f, -1.00f), V(0.04f, 0.055f, 0.045f));

    m.st = rope;
    {
        std::vector<vec3> rp;
        for (int k = 0; k < 16; ++k) {
            float t = (float)k / 15.0f;
            float a = t * TAU * 1.75f;
            float rad = 0.09f + 0.03f * t;
            rp.push_back(V(-1.62f + rad * std::cos(a), 1.41f + rad * std::sin(a), 1.010f + 0.003f * t));
        }
        m.tube(rp, 0.034f, 6);
    }
    m.st = dark;
    m.box(V(-1.70f, 1.545f, 0.995f), V(0.04f, 0.028f, 0.045f));
    m.box(V(-1.54f, 1.545f, 0.995f), V(0.04f, 0.028f, 0.045f));

    const float wx[4] = {-2.65f, -1.35f, -0.05f, 1.25f};
    for (int side = -1; side <= 1; side += 2) {
        float s = (float)side;
        float wz = s * 1.17f;
        for (int w = 0; w < 4; ++w) {
            float cx = wx[w];
            m.st = tire;
            m.cyl(V(cx, 0.55f, wz - 0.23f), V(cx, 0.55f, wz + 0.23f), 0.52f, 0.52f, 16, true);
            m.st = dust2;
            float zf = wz + s * 0.23f;
            m.cyl(V(cx, 0.55f, zf - s * 0.012f), V(cx, 0.55f, zf + s * 0.015f), 0.47f, 0.47f, 12, true);
            m.st = tireD;
            float ph = rng.r(0.0f, TAU);
            for (int k = 0; k < 12; ++k) {
                float ang = ph + TAU * (float)k / 12.0f;
                float lw = rng.r(0.19f, 0.215f);
                m.X = X0 * mTrans(V(cx, 0.55f, wz)) * mQuat(qaxis(V(0, 0, 1), ang));
                m.box(V(0.51f, 0.0f, 0.0f), V(0.04f, 0.083f, lw));
            }
            m.X = X0;
            m.st = hub;
            m.cyl(V(cx, 0.55f, wz + s * 0.20f), V(cx, 0.55f, wz + s * 0.25f), 0.24f, 0.235f, 10, true);
            m.st = steel;
            m.cyl(V(cx, 0.55f, wz + s * 0.25f), V(cx, 0.55f, wz + s * 0.28f), 0.09f, 0.085f, 8, true);
            m.st = dark;
            for (int b = 0; b < 6; ++b) {
                float ba = TAU * (float)b / 6.0f;
                m.X = X0 * mTrans(V(cx, 0.55f, wz)) * mQuat(qaxis(V(0, 0, 1), ba));
                m.box(V(0.16f, 0.0f, s * 0.258f), V(0.026f, 0.026f, 0.012f));
            }
            m.X = X0;
        }
    }

    for (int side = -1; side <= 1; side += 2) {
        float s = (float)side;
        float hz = s * 0.68f;
        m.st = olivD;
        m.box(V(2.84f, 1.34f, hz), V(0.20f, 0.12f, 0.11f));
        m.cyl(V(2.98f, 1.33f, hz), V(3.20f, 1.33f, hz), 0.13f, 0.125f, 10, true);
        m.st = steel;
        m.cyl(V(3.19f, 1.33f, hz), V(3.25f, 1.33f, hz), 0.15f, 0.145f, 10, true);
        m.st = lamp;
        m.cyl(V(3.24f, 1.33f, hz), V(3.265f, 1.33f, hz), 0.11f, 0.105f, 10, true);
        m.st = dark;
        m.box(V(3.264f, 1.405f, hz), V(0.016f, 0.012f, 0.155f));
        m.box(V(3.264f, 1.255f, hz), V(0.016f, 0.012f, 0.155f));
        m.box(V(3.264f, 1.33f, hz - 0.075f), V(0.016f, 0.145f, 0.012f));
        m.box(V(3.264f, 1.33f, hz),         V(0.016f, 0.145f, 0.012f));
        m.box(V(3.264f, 1.33f, hz + 0.075f), V(0.016f, 0.145f, 0.012f));
    }

    m.st = steel;
    m.box(V(3.43f, 0.75f, 0.55f), V(0.09f, 0.05f, 0.045f));
    m.box(V(3.43f, 0.75f, -0.55f), V(0.09f, 0.05f, 0.045f));

    const float tx = 0.25f;
    m.st = olivD;
    m.cyl(V(tx, 1.62f, 0.0f), V(tx, 1.685f, 0.0f), 0.74f, 0.72f, 14, true);

    vec3 tb[8], tt[8];
    for (int k = 0; k < 8; ++k) {
        float a = (float)k * (TAU / 8.0f) + TAU / 16.0f;
        tb[k] = V(tx + 0.72f * std::cos(a), 1.665f, 0.60f * std::sin(a));
        tt[k] = V(tx + 0.56f * std::cos(a), 2.06f, 0.50f * std::sin(a));
    }
    m.st = oliv;
    for (int k = 0; k < 8; ++k) {
        int n = (k + 1) % 8;
        m.quad(tb[n], tb[k], tt[k], tt[n]);
    }
    m.quad(tt[3], tt[2], tt[1], tt[0]);
    m.quad(tt[3], tt[0], tt[7], tt[6]);
    m.quad(tt[3], tt[6], tt[5], tt[4]);

    m.st = olivD;
    m.cyl(V(tx, 2.06f, 0.0f), V(tx, 2.095f, 0.0f), 0.48f, 0.47f, 12, true);

    for (int side = -1; side <= 1; side += 2) {
        float hz = (float)side * 0.22f;
        m.st = olivL;
        m.cyl(V(0.08f, 2.09f, hz), V(0.08f, 2.115f, hz), 0.205f, 0.20f, 10, true);
        m.st = oliv;
        m.cyl(V(0.08f, 2.11f, hz), V(0.08f, 2.155f, hz), 0.18f, 0.175f, 10, true);
        m.st = dark;
        m.box(V(0.08f, 2.165f, hz), V(0.10f, 0.012f, 0.03f));
        m.box(V(0.08f, 2.152f, hz), V(0.025f, 0.018f, 0.025f));
        m.box(V(-0.12f, 2.13f, hz), V(0.035f, 0.03f, 0.06f));
    }

    const float pAng[4] = {0.5236f, -0.5236f, 1.3963f, -1.3963f};
    for (int k = 0; k < 4; ++k) {
        float a = pAng[k];
        float px = tx + 0.56f * 0.85f * std::cos(a);
        float pz = 0.50f * 0.85f * std::sin(a);
        m.X = X0 * mTrans(V(px, 2.06f, pz)) * mQuat(qaxis(V(0, 1, 0), -a));
        m.st = olivD;
        m.box(V(0, 0.07f, 0), V(0.06f, 0.07f, 0.085f));
        m.st = glass;
        m.quad(V(0.061f, 0.01f, 0.075f), V(0.061f, 0.01f, -0.075f),
               V(0.061f, 0.13f, -0.075f), V(0.061f, 0.13f, 0.075f));
    }
    m.X = X0;

    m.st = olivL;
    m.box(V(0.56f, 2.165f, 0.0f), V(0.10f, 0.105f, 0.085f));
    m.st = glass;
    m.quad(V(0.662f, 2.10f, 0.06f), V(0.662f, 2.10f, -0.06f),
           V(0.662f, 2.225f, -0.06f), V(0.662f, 2.225f, 0.06f));
    m.st = dark;
    m.box(V(0.56f, 2.28f, 0.0f), V(0.06f, 0.016f, 0.06f));

    m.st = steel;
    m.cyl(V(-0.18f, 2.06f, 0.15f), V(-0.18f, 2.15f, 0.15f), 0.036f, 0.028f, 8, true);
    m.st = dark;
    {
        std::vector<vec3> ap;
        ap.push_back(V(-0.18f, 2.10f, 0.15f));
        ap.push_back(V(-0.21f, 2.34f, 0.16f));
        ap.push_back(V(-0.25f, 2.60f, 0.18f));
        m.tube(ap, 0.011f, 5);
    }

    m.st = olivD;
    m.roundBox(V(0.98f, 1.86f, 0.0f), V(0.21f, 0.17f, 0.23f), 0.035f);
    m.st = dark;
    m.cyl(V(1.16f, 1.86f, 0.0f), V(1.58f, 1.86f, 0.0f), 0.075f, 0.06f, 10, true);
    m.cyl(V(1.54f, 1.86f, 0.0f), V(2.92f, 1.86f, 0.0f), 0.05f, 0.042f, 10, true);
    m.st = steel;
    m.cyl(V(2.90f, 1.86f, 0.0f), V(3.10f, 1.86f, 0.0f), 0.085f, 0.08f, 10, true);
    m.st = dark;
    m.box(V(3.00f, 1.86f, 0.078f), V(0.045f, 0.026f, 0.022f));
    m.box(V(3.00f, 1.86f, -0.078f), V(0.045f, 0.026f, 0.022f));
    m.cyl(V(1.16f, 1.96f, 0.13f), V(1.78f, 1.96f, 0.13f), 0.022f, 0.02f, 6, true);

    for (int side = -1; side <= 1; side += 2) {
        float s = (float)side;
        m.st = olivD;
        m.box(V(0.64f, 1.90f, s * 0.44f), V(0.14f, 0.15f, 0.06f));
        vec3 d = norm(V(0.72f, 0.34f, s * 0.62f));
        m.st = steel;
        for (int k = -1; k <= 1; ++k) {
            vec3 b0 = V(0.66f, 1.90f + (float)k * 0.105f, s * 0.44f);
            vec3 b1 = b0 + d * 0.30f;
            m.cyl(b0, b1, 0.052f, 0.055f, 8, true);
        }
    }

    m.st = olivD;
    m.roundBox(V(-0.48f, 1.86f, 0.0f), V(0.16f, 0.14f, 0.40f), 0.025f);
    m.st = dark;
    m.box(V(-0.31f, 1.94f, 0.24f), V(0.06f, 0.045f, 0.045f));
    m.box(V(-0.31f, 1.94f, -0.24f), V(0.06f, 0.045f, 0.045f));
    m.st = cloth;
    m.cyl(V(-0.48f, 2.04f, -0.33f), V(-0.48f, 2.04f, 0.33f), 0.065f, 0.065f, 8, true);
    m.st = dark;
    m.box(V(-0.48f, 2.04f, 0.17f), V(0.072f, 0.072f, 0.018f));
    m.box(V(-0.48f, 2.04f, -0.17f), V(0.072f, 0.072f, 0.018f));

    m.X = X0;
    m.st = oliv;
}
static void dsRadio(MB &m) {
  if (NightMesh::append<grid_placed_dsRadio>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(123);
    auto rad = [](float d) { return d * PI / 180.0f; };

    const int cSteel = 0x8B9096;
    const int cDark = 0x4A4F55;
    const int cGalv = 0x9AA1A8;
    const int cRust = 0x7A4A2A;
    const int cConcrete = 0x9A9890;
    const int cContainer = 0x4E6B4A;
    const int cContainerD = 0x3A5238;
    const int cRubber = 0x1E1E20;
    const int cYellow = 0xC9A227;
    const int cRed = 0xA83228;
    const int cWhite = 0xD8D8D2;
    const int cBlack = 0x222426;
    const int cGlass = 0x1A2A30;
    const int cInterior = 0x6A6E66;
    const int cDesk = 0x5A5E58;

    m.X = X0;
    m.st = S(cConcrete, M_STONE, 0.9f);
    m.roundBox(vec3{0.0f, 0.15f, 0.0f}, vec3{0.72f, 0.15f, 0.72f}, 0.04f);

    const float baseY = 0.30f;
    const float topY = 11.0f;
    const float wBot = 0.46f;
    const float wTop = 0.16f;
    auto mastW = [&](float y) {
        float t = clampf((y - baseY) / (topY - baseY), 0.0f, 1.0f);
        return lerp(wBot, wTop, t);
    };
    auto corner = [&](int i, float y) {
        float w = mastW(y);
        float sx = (i == 0 || i == 1) ? 1.0f : -1.0f;
        float sz = (i == 0 || i == 3) ? 1.0f : -1.0f;
        return vec3{sx * w, y, sz * w};
    };

    m.st = S(cDark, M_METAL, 0.5f, 0.0f, 0.8f);
    for (int i = 0; i < 4; ++i) {
        vec3 c = corner(i, baseY);
        m.box(vec3{c.x, baseY + 0.015f, c.z}, vec3{0.10f, 0.015f, 0.10f});
    }
    m.st = S(cGalv, M_METAL, 0.45f, 0.0f, 0.85f);
    for (int i = 0; i < 4; ++i) {
        vec3 c = corner(i, baseY);
        for (int bx = -1; bx <= 1; bx += 2) {
            for (int bz = -1; bz <= 1; bz += 2) {
                vec3 p{c.x + bx * 0.07f, baseY + 0.03f, c.z + bz * 0.07f};
                m.cyl(p, vec3{p.x, p.y + 0.025f, p.z}, 0.012f, 0.012f, 5, true);
            }
        }
    }

    m.st = S(cGalv, M_METAL, 0.5f, 0.0f, 0.8f);
    for (int i = 0; i < 4; ++i) {
        m.cyl(corner(i, baseY), corner(i, topY), 0.045f, 0.028f, 6, true);
    }
    m.st = S(cRust, M_METAL, 0.85f, 0.0f, 0.3f);
    for (int i = 0; i < 4; ++i) {
        m.cyl(corner(i, baseY), corner(i, baseY + 0.25f), 0.055f, 0.05f, 6, false);
    }

    m.st = S(cSteel, M_METAL, 0.55f, 0.0f, 0.75f);
    for (int k = 0; k <= 10; ++k) {
        float y = baseY + (topY - baseY) * (float)k / 10.0f;
        for (int i = 0; i < 4; ++i) {
            m.cyl(corner(i, y), corner((i + 1) % 4, y), 0.018f, 0.018f, 5, false);
        }
    }
    for (int k = 0; k < 10; ++k) {
        float y0 = baseY + (topY - baseY) * (float)k / 10.0f;
        float y1 = baseY + (topY - baseY) * (float)(k + 1) / 10.0f;
        for (int i = 0; i < 4; ++i) {
            vec3 a, b;
            if (k % 2 == 0) {
                a = corner(i, y0);
                b = corner((i + 1) % 4, y1);
            } else {
                a = corner((i + 1) % 4, y0);
                b = corner(i, y1);
            }
            m.cyl(a, b, 0.014f, 0.014f, 5, false);
        }
    }

    m.st = S(cDark, M_METAL, 0.5f, 0.0f, 0.8f);
    m.box(vec3{0.0f, topY + 0.02f, 0.0f}, vec3{0.22f, 0.02f, 0.22f});
    m.st = S(cGalv, M_METAL, 0.4f, 0.0f, 0.9f);
    m.cyl(vec3{0.0f, topY, 0.0f}, vec3{0.0f, topY + 0.95f, 0.0f}, 0.012f, 0.004f, 5, true);
    m.st = S(0xFF3020, M_PLAIN, 0.3f, 1.0f, 0.0f);
    m.ball(vec3{0.0f, topY + 0.98f, 0.0f}, vec3{0.04f, 0.04f, 0.04f}, 8, 6);

    for (int i = 0; i < 4; ++i) {
        float sx = (i == 0 || i == 1) ? 1.0f : -1.0f;
        float sz = (i == 0 || i == 3) ? 1.0f : -1.0f;
        vec3 anchor{3.9f * sx, 0.0f, 3.9f * sz};
        m.X = X0;
        m.st = S(cConcrete, M_STONE, 0.9f);
        m.roundBox(vec3{anchor.x, 0.12f, anchor.z}, vec3{0.28f, 0.12f, 0.28f}, 0.03f);
        m.st = S(cRust, M_METAL, 0.8f, 0.0f, 0.4f);
        m.cyl(vec3{anchor.x, 0.24f, anchor.z}, vec3{anchor.x, 0.38f, anchor.z}, 0.03f, 0.025f, 6, true);
        vec3 p0 = corner(i, 8.6f);
        vec3 p1{anchor.x, 0.36f, anchor.z};
        m.st = S(cDark, M_METAL, 0.6f, 0.0f, 0.7f);
        m.tube(std::vector<vec3>{p0, p1}, 0.016f, 5);
        vec3 d = norm(p1 - p0);
        vec3 q = lerp(p0, p1, 0.86f);
        m.st = S(cGalv, M_METAL, 0.5f, 0.0f, 0.85f);
        m.cyl(q - d * 0.14f, q + d * 0.14f, 0.035f, 0.035f, 6, true);
    }

    for (int a = 0; a < 2; ++a) {
        float y = (a == 0) ? 8.3f : 9.3f;
        float tilt = r.r(-2.0f, 2.0f);
        m.X = X0 * mTrans(vec3{0.0f, y, 0.0f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, rad(tilt)));
        m.st = S(cDark, M_METAL, 0.5f, 0.0f, 0.8f);
        m.cyl(vec3{0.15f, 0.0f, 0.0f}, vec3{0.32f, 0.0f, 0.0f}, 0.045f, 0.045f, 6, true);
        m.box(vec3{0.30f, 0.0f, 0.0f}, vec3{0.06f, 0.07f, 0.07f});
        m.st = S(cGalv, M_METAL, 0.45f, 0.0f, 0.85f);
        m.cyl(vec3{0.25f, 0.0f, 0.0f}, vec3{1.95f, 0.0f, 0.0f}, 0.025f, 0.022f, 6, true);
        float xs[7] = {0.45f, 0.70f, 0.95f, 1.20f, 1.45f, 1.70f, 1.90f};
        float hs[7] = {0.60f, 0.55f, 0.50f, 0.45f, 0.40f, 0.35f, 0.30f};
        for (int e = 0; e < 7; ++e) {
            m.cyl(vec3{xs[e], 0.0f, -hs[e]}, vec3{xs[e], 0.0f, hs[e]}, 0.012f, 0.012f, 5, false);
        }
        m.st = S(cBlack, M_PLAIN, 0.6f, 0.0f, 0.2f);
        m.box(vec3{0.36f, 0.0f, 0.0f}, vec3{0.06f, 0.05f, 0.05f});
    }
    m.X = X0;

    m.st = S(cDark, M_METAL, 0.5f, 0.0f, 0.8f);
    m.cyl(vec3{0.27f, 6.0f, 0.0f}, vec3{0.75f, 6.0f, 0.0f}, 0.045f, 0.04f, 8, true);
    m.box(vec3{0.30f, 6.0f, 0.0f}, vec3{0.07f, 0.12f, 0.12f});
    m.st = S(cGalv, M_METAL, 0.45f, 0.0f, 0.85f);
    m.cyl(vec3{0.73f, 6.0f, 0.0f}, vec3{0.79f, 6.0f, 0.0f}, 0.11f, 0.10f, 12, true);
    m.st = S(cWhite, M_PLAIN, 0.35f, 0.0f, 0.1f);
    const float R = 0.64f;
    const float depth = 0.22f;
    const float cx = 0.75f;
    const float cy = 6.0f;
    const float cz = 0.0f;
    float radii[4] = {0.10f, 0.28f, 0.46f, 0.64f};
    const int seg = 12;
    for (int j = 0; j < 3; ++j) {
        float r0 = radii[j], r1 = radii[j + 1];
        float x0 = cx + depth * (r0 / R) * (r0 / R);
        float x1 = cx + depth * (r1 / R) * (r1 / R);
        for (int s = 0; s < seg; ++s) {
            float a0 = TAU * (float)s / (float)seg;
            float a1 = TAU * (float)(s + 1) / (float)seg;
            vec3 p00{x0, cy + r0 * cosf(a0), cz + r0 * sinf(a0)};
            vec3 p01{x0, cy + r0 * cosf(a1), cz + r0 * sinf(a1)};
            vec3 p10{x1, cy + r1 * cosf(a0), cz + r1 * sinf(a0)};
            vec3 p11{x1, cy + r1 * cosf(a1), cz + r1 * sinf(a1)};
            m.quad(p00, p10, p11, p01);
            m.quad(p01, p11, p10, p00);
        }
    }
    m.st = S(cGalv, M_METAL, 0.45f, 0.0f, 0.85f);
    std::vector<vec3> rim;
    for (int s = 0; s <= seg; ++s) {
        float a = TAU * (float)s / (float)seg;
        rim.push_back(vec3{cx + depth, cy + R * cosf(a), cz + R * sinf(a)});
    }
    m.tube(rim, 0.022f, 5);
    m.st = S(cDark, M_METAL, 0.5f, 0.0f, 0.8f);
    vec3 focus{cx + depth + 0.45f, cy, cz};
    for (int s = 0; s < 3; ++s) {
        float a = TAU * (float)s / 3.0f + 0.3f;
        vec3 rimP{cx + depth, cy + R * cosf(a), cz + R * sinf(a)};
        m.cyl(rimP, focus, 0.012f, 0.012f, 5, false);
    }
    m.st = S(cBlack, M_PLAIN, 0.5f, 0.0f, 0.2f);
    m.cyl(vec3{focus.x - 0.06f, focus.y, focus.z}, vec3{focus.x + 0.06f, focus.y, focus.z}, 0.055f, 0.035f, 8, true);

    const float cz0 = 3.2f;
    const float halfL = 2.0f;
    const float halfWc = 1.1f;
    const float wallT = 0.05f;
    const float innerRoof = 2.90f;
    const float opZ0 = 2.75f;
    const float opZ1 = 3.65f;
    const float opY0 = 0.86f;
    const float opY1 = 2.71f;

    m.X = X0;
    m.st = S(cDark, M_METAL, 0.6f, 0.0f, 0.7f);
    for (int sz = -1; sz <= 1; sz += 2) {
        m.box(vec3{0.0f, 0.72f, cz0 + sz * 0.75f}, vec3{2.0f, 0.06f, 0.06f});
    }
    for (int ix = -1; ix <= 1; ++ix) {
        m.box(vec3{ix * 1.35f, 0.72f, cz0}, vec3{0.06f, 0.06f, 0.85f});
    }
    for (int ix = -1; ix <= 1; ix += 2) {
        m.st = S(cSteel, M_METAL, 0.55f, 0.0f, 0.8f);
        m.cyl(vec3{ix * 1.35f, 0.36f, cz0 - 0.95f}, vec3{ix * 1.35f, 0.36f, cz0 + 0.95f}, 0.05f, 0.05f, 8, true);
        m.st = S(cDark, M_METAL, 0.6f, 0.0f, 0.7f);
        for (int sz = -1; sz <= 1; sz += 2) {
            m.box(vec3{ix * 1.35f, 0.52f, cz0 + sz * 0.75f}, vec3{0.08f, 0.14f, 0.05f});
        }
    }
    for (int ix = -1; ix <= 1; ix += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            float wx = ix * 1.35f;
            float wz = cz0 + sz * 0.95f;
            m.st = S(cRubber, M_RUBBER, 0.9f);
            m.cyl(vec3{wx, 0.36f, wz - 0.12f}, vec3{wx, 0.36f, wz + 0.12f}, 0.36f, 0.36f, 14, true);
            m.st = S(cGalv, M_METAL, 0.45f, 0.0f, 0.85f);
            m.cyl(vec3{wx, 0.36f, wz - 0.13f}, vec3{wx, 0.36f, wz + 0.13f}, 0.15f, 0.15f, 10, true);
            float oz = wz + sz * 0.14f;
            m.cyl(vec3{wx, 0.36f, oz}, vec3{wx, 0.36f, oz + sz * 0.03f}, 0.06f, 0.05f, 8, true);
        }
    }
    m.st = S(cContainerD, M_METAL, 0.7f, 0.0f, 0.3f);
    for (int ix = -1; ix <= 1; ix += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            m.box(vec3{ix * 1.35f, 0.76f, cz0 + sz * 0.95f}, vec3{0.42f, 0.025f, 0.14f});
        }
    }

    m.st = S(cContainer, M_METAL, 0.55f, 0.0f, 0.3f);
    m.box(vec3{0.0f, 0.82f, cz0}, vec3{halfL, 0.04f, halfWc});
    m.box(vec3{0.0f, 2.94f, cz0}, vec3{halfL + 0.02f, 0.04f, halfWc + 0.02f});
    for (int sz = -1; sz <= 1; sz += 2) {
        m.box(vec3{0.0f, 1.88f, cz0 + sz * (halfWc - wallT * 0.5f)}, vec3{halfL, 1.02f, wallT * 0.5f});
    }
    m.box(vec3{-halfL + wallT * 0.5f, 1.88f, cz0}, vec3{wallT * 0.5f, 1.02f, halfWc});
    m.box(vec3{halfL - wallT * 0.5f, 1.88f, (2.1f + opZ0) * 0.5f}, vec3{wallT * 0.5f, 1.02f, (opZ0 - 2.1f) * 0.5f});
    m.box(vec3{halfL - wallT * 0.5f, 1.88f, (opZ1 + 4.3f) * 0.5f}, vec3{wallT * 0.5f, 1.02f, (4.3f - opZ1) * 0.5f});
    m.box(vec3{halfL - wallT * 0.5f, (opY1 + innerRoof) * 0.5f, cz0}, vec3{wallT * 0.5f, (innerRoof - opY1) * 0.5f, (opZ1 - opZ0) * 0.5f});
    m.box(vec3{halfL - wallT * 0.5f, 0.82f, cz0}, vec3{wallT * 0.5f, 0.04f, (opZ1 - opZ0) * 0.5f});

    m.st = S(cDark, M_METAL, 0.55f, 0.0f, 0.75f);
    for (int ix = -1; ix <= 1; ix += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            for (int iy = 0; iy < 2; ++iy) {
                float y = (iy == 0) ? 0.85f : 2.91f;
                m.box(vec3{ix * 1.95f, y, cz0 + sz * 1.05f}, vec3{0.07f, 0.07f, 0.07f});
            }
        }
    }

    for (int sz = -1; sz <= 1; sz += 2) {
        for (int k = 0; k < 10; ++k) {
            float x = -1.8f + 0.4f * (float)k;
            int col = r.chance(0.18f) ? cRust : cContainerD;
            m.st = S(col, M_METAL, 0.7f, 0.0f, 0.25f);
            m.box(vec3{x, 1.88f, cz0 + sz * (halfWc + 0.015f)}, vec3{0.025f, 0.98f, 0.015f});
        }
    }
    m.st = S(cContainerD, M_METAL, 0.65f, 0.0f, 0.3f);
    for (int sz = -1; sz <= 1; sz += 2) {
        m.box(vec3{0.0f, 0.90f, cz0 + sz * (halfWc + 0.02f)}, vec3{halfL, 0.04f, 0.02f});
        m.box(vec3{0.0f, 2.86f, cz0 + sz * (halfWc + 0.02f)}, vec3{halfL, 0.04f, 0.02f});
    }
    for (int k = -1; k <= 1; ++k) {
        m.box(vec3{(float)k * 1.2f, 2.985f, cz0}, vec3{0.03f, 0.015f, halfWc});
    }
    m.st = S(cGalv, M_METAL, 0.5f, 0.0f, 0.7f);
    m.box(vec3{1.2f, 3.10f, cz0}, vec3{0.35f, 0.12f, 0.30f});
    m.st = S(cDark, M_METAL, 0.6f, 0.0f, 0.6f);
    m.cyl(vec3{1.2f, 3.22f, cz0}, vec3{1.2f, 3.27f, cz0}, 0.20f, 0.20f, 12, true);

    m.st = S(cDark, M_METAL, 0.55f, 0.0f, 0.75f);
    m.box(vec3{2.01f, 1.785f, opZ0}, vec3{0.015f, 0.925f, 0.03f});
    m.box(vec3{2.01f, 1.785f, opZ1}, vec3{0.015f, 0.925f, 0.03f});
    m.box(vec3{2.01f, opY1, cz0}, vec3{0.015f, 0.03f, 0.45f});
    m.box(vec3{2.01f, opY0, cz0}, vec3{0.015f, 0.02f, 0.45f});
    m.st = S(cGalv, M_METAL, 0.45f, 0.0f, 0.85f);
    m.cyl(vec3{2.0f, 1.10f, opZ0}, vec3{2.0f, 1.26f, opZ0}, 0.035f, 0.035f, 6, true);
    m.cyl(vec3{2.0f, 2.30f, opZ0}, vec3{2.0f, 2.46f, opZ0}, 0.035f, 0.035f, 6, true);
    m.X = X0 * mTrans(vec3{2.0f, 0.0f, opZ0}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, rad(100.0f)));
    m.st = S(cContainer, M_METAL, 0.55f, 0.0f, 0.3f);
    m.box(vec3{0.025f, 1.785f, 0.45f}, vec3{0.025f, 0.925f, 0.45f});
    m.st = S(cDark, M_METAL, 0.55f, 0.0f, 0.75f);
    m.box(vec3{0.052f, 1.90f, 0.45f}, vec3{0.006f, 0.25f, 0.25f});
    m.st = S(cGlass, M_PLAIN, 0.15f, 0.0f, 0.2f);
    m.box(vec3{0.058f, 1.90f, 0.45f}, vec3{0.006f, 0.21f, 0.21f});
    m.st = S(cGalv, M_METAL, 0.45f, 0.0f, 0.85f);
    m.box(vec3{0.065f, 1.45f, 0.80f}, vec3{0.02f, 0.12f, 0.025f});
    m.box(vec3{0.085f, 1.45f, 0.80f}, vec3{0.015f, 0.03f, 0.08f});
    m.st = S(cContainerD, M_METAL, 0.7f, 0.0f, 0.25f);
    m.box(vec3{0.052f, 1.25f, 0.45f}, vec3{0.006f, 0.03f, 0.40f});
    m.box(vec3{0.052f, 2.45f, 0.45f}, vec3{0.006f, 0.03f, 0.40f});
    m.X = X0;

    m.st = S(cInterior, M_PLAIN, 0.8f);
    m.box(vec3{0.0f, 0.865f, cz0}, vec3{1.94f, 0.005f, 1.04f});

    m.st = S(0x2E3238, M_METAL, 0.6f, 0.0f, 0.4f);
    m.box(vec3{-1.73f, 1.76f, cz0}, vec3{0.22f, 0.90f, 0.60f});
    for (int u = 0; u < 4; ++u) {
        float uy = 1.25f + 0.35f * (float)u;
        int col = (u % 2 == 0) ? 0x2A2E33 : 0x3A3F45;
        m.st = S(col, M_METAL, 0.55f, 0.0f, 0.5f);
        m.box(vec3{-1.49f, uy, cz0}, vec3{0.03f, 0.14f, 0.52f});
        m.st = S(cBlack, M_PLAIN, 0.5f, 0.0f, 0.2f);
        m.cyl(vec3{-1.46f, uy, cz0 - 0.30f}, vec3{-1.43f, uy, cz0 - 0.30f}, 0.03f, 0.03f, 8, true);
        m.cyl(vec3{-1.46f, uy, cz0 + 0.30f}, vec3{-1.43f, uy, cz0 + 0.30f}, 0.03f, 0.03f, 8, true);
        m.st = S((u % 2 == 0) ? 0x30FF60 : 0xFF4020, M_PLAIN, 0.3f, 1.0f, 0.0f);
        m.box(vec3{-1.46f, uy + 0.07f, cz0 - 0.10f}, vec3{0.01f, 0.015f, 0.015f});
        m.box(vec3{-1.46f, uy + 0.07f, cz0 + 0.10f}, vec3{0.01f, 0.015f, 0.015f});
    }
    m.st = S(0x1A3A2A, M_PLAIN, 0.3f, 0.5f, 0.0f);
    m.box(vec3{-1.46f, 1.95f, cz0}, vec3{0.01f, 0.08f, 0.18f});

    m.st = S(cDesk, M_PLAIN, 0.7f, 0.0f, 0.1f);
    m.box(vec3{0.5f, 1.55f, 3.97f}, vec3{0.8f, 0.03f, 0.28f});
    for (int ix = -1; ix <= 1; ix += 2) {
        for (int iz = -1; iz <= 1; iz += 2) {
            m.box(vec3{0.5f + ix * 0.72f, 1.19f, 3.97f + iz * 0.22f}, vec3{0.03f, 0.33f, 0.03f});
        }
    }
    m.st = S(0x4A4E48, M_PLAIN, 0.7f, 0.0f, 0.1f);
    m.box(vec3{0.95f, 1.19f, 3.97f}, vec3{0.25f, 0.33f, 0.25f});

    m.st = S(0x2E3238, M_METAL, 0.55f, 0.0f, 0.4f);
    m.box(vec3{0.35f, 1.67f, 3.97f}, vec3{0.22f, 0.09f, 0.22f});
    m.st = S(cBlack, M_PLAIN, 0.5f, 0.0f, 0.2f);
    for (int k = -1; k <= 1; ++k) {
        m.cyl(vec3{0.35f + k * 0.10f, 1.67f, 3.75f}, vec3{0.35f + k * 0.10f, 1.67f, 3.72f}, 0.025f, 0.025f, 8, true);
    }
    m.st = S(0x30FF80, M_PLAIN, 0.3f, 0.6f, 0.0f);
    m.box(vec3{0.35f, 1.72f, 3.745f}, vec3{0.12f, 0.035f, 0.01f});

    m.X = X0 * mTrans(vec3{0.85f, 1.58f, 4.0f}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, rad(10.0f)));
    m.st = S(cBlack, M_PLAIN, 0.5f, 0.0f, 0.2f);
    m.box(vec3{0.0f, 0.05f, 0.02f}, vec3{0.08f, 0.05f, 0.06f});
    m.st = S(0x2A2E33, M_METAL, 0.55f, 0.0f, 0.4f);
    m.box(vec3{0.0f, 0.28f, 0.0f}, vec3{0.28f, 0.18f, 0.025f});
    m.st = S(0x1A4A5A, M_PLAIN, 0.2f, 0.6f, 0.0f);
    m.box(vec3{0.0f, 0.28f, -0.03f}, vec3{0.24f, 0.14f, 0.008f});
    m.X = X0;

    m.st = S(cBlack, M_RUBBER, 0.8f);
    m.tube(std::vector<vec3>{
        vec3{-1.51f, 0.90f, 3.20f},
        vec3{-1.00f, 0.88f, 3.50f},
        vec3{-0.30f, 0.88f, 3.80f},
        vec3{0.30f, 0.88f, 3.90f},
        vec3{0.95f, 0.90f, 3.97f}
    }, 0.02f, 5);

    m.st = S(0xFFF2D0, M_PLAIN, 0.4f, 1.0f, 0.0f);
    m.box(vec3{0.0f, 2.88f, cz0}, vec3{0.30f, 0.02f, 0.08f});

    m.st = S(cYellow, M_PLAIN, 0.6f, 0.0f, 0.1f);
    m.box(vec3{0.6f, 2.2f, 2.09f}, vec3{0.20f, 0.12f, 0.01f});
    m.st = S(cRed, M_PLAIN, 0.6f, 0.0f, 0.1f);
    m.box(vec3{0.6f, 2.2f, 2.075f}, vec3{0.16f, 0.03f, 0.005f});

    m.st = S(cDark, M_METAL, 0.6f, 0.0f, 0.6f);
    m.box(vec3{1.2f, 0.95f, 2.08f}, vec3{0.12f, 0.12f, 0.04f});

    const float gx = -3.0f;
    const float gz = 1.6f;
    m.st = S(cDark, M_METAL, 0.65f, 0.0f, 0.6f);
    for (int sz = -1; sz <= 1; sz += 2) {
        m.cyl(vec3{gx - 0.55f, 0.04f, gz + sz * 0.32f}, vec3{gx + 0.55f, 0.04f, gz + sz * 0.32f}, 0.04f, 0.04f, 6, true);
    }
    for (int ix = -1; ix <= 1; ix += 2) {
        m.cyl(vec3{gx + ix * 0.55f, 0.04f, gz - 0.32f}, vec3{gx + ix * 0.55f, 0.04f, gz + 0.32f}, 0.04f, 0.04f, 6, true);
    }
    m.st = S(cSteel, M_METAL, 0.6f, 0.0f, 0.7f);
    m.box(vec3{gx, 0.12f, gz}, vec3{0.50f, 0.04f, 0.30f});
    m.st = S(0x3A3E42, M_METAL, 0.6f, 0.0f, 0.5f);
    m.box(vec3{gx - 0.15f, 0.38f, gz}, vec3{0.28f, 0.22f, 0.24f});
    m.st = S(cDark, M_METAL, 0.65f, 0.0f, 0.5f);
    for (int k = 0; k < 5; ++k) {
        float rx = gx - 0.35f + 0.10f * (float)k;
        m.box(vec3{rx, 0.38f, gz + 0.245f}, vec3{0.015f, 0.18f, 0.02f});
    }
    m.st = S(0x4A4E52, M_METAL, 0.55f, 0.0f, 0.6f);
    m.box(vec3{gx - 0.15f, 0.62f, gz}, vec3{0.22f, 0.04f, 0.20f});
    m.st = S(0x5A6066, M_METAL, 0.5f, 0.0f, 0.7f);
    m.cyl(vec3{gx + 0.13f, 0.38f, gz}, vec3{gx + 0.55f, 0.38f, gz}, 0.22f, 0.22f, 12, true);
    m.st = S(cGalv, M_METAL, 0.45f, 0.0f, 0.85f);
    m.cyl(vec3{gx + 0.55f, 0.38f, gz}, vec3{gx + 0.58f, 0.38f, gz}, 0.12f, 0.12f, 10, true);
    m.st = S(cDark, M_METAL, 0.6f, 0.0f, 0.6f);
    m.box(vec3{gx - 0.15f, 0.64f, gz}, vec3{0.04f, 0.04f, 0.22f});
    m.box(vec3{gx + 0.30f, 0.64f, gz}, vec3{0.04f, 0.04f, 0.22f});
    m.st = S(cRed, M_METAL, 0.55f, 0.0f, 0.4f);
    m.roundBox(vec3{gx, 0.78f, gz}, vec3{0.42f, 0.14f, 0.28f}, 0.05f);
    m.st = S(cBlack, M_PLAIN, 0.5f, 0.0f, 0.2f);
    m.cyl(vec3{gx - 0.25f, 0.92f, gz}, vec3{gx - 0.25f, 0.96f, gz}, 0.05f, 0.05f, 8, true);
    m.st = S(cRust, M_METAL, 0.8f, 0.0f, 0.4f);
    m.cyl(vec3{gx - 0.20f, 0.60f, gz + 0.18f}, vec3{gx - 0.20f, 0.85f, gz + 0.22f}, 0.03f, 0.03f, 6, true);
    m.cyl(vec3{gx - 0.20f, 0.85f, gz + 0.22f}, vec3{gx - 0.20f, 0.98f, gz + 0.12f}, 0.03f, 0.03f, 6, true);
    m.st = S(cDark, M_METAL, 0.55f, 0.0f, 0.6f);
    m.box(vec3{gx + 0.58f, 0.55f, gz}, vec3{0.03f, 0.16f, 0.20f});
    m.st = S(cBlack, M_PLAIN, 0.5f, 0.0f, 0.2f);
    for (int k = -1; k <= 1; ++k) {
        m.cyl(vec3{gx + 0.61f, 0.55f, gz + k * 0.12f}, vec3{gx + 0.64f, 0.55f, gz + k * 0.12f}, 0.025f, 0.025f, 6, true);
    }
    m.st = S(0x30FF60, M_PLAIN, 0.3f, 0.6f, 0.0f);
    m.box(vec3{gx + 0.615f, 0.64f, gz}, vec3{0.01f, 0.035f, 0.08f});
    for (int sz = -1; sz <= 1; sz += 2) {
        float wz = gz + sz * 0.36f;
        m.st = S(cRubber, M_RUBBER, 0.9f);
        m.cyl(vec3{gx - 0.35f, 0.16f, wz - 0.04f}, vec3{gx - 0.35f, 0.16f, wz + 0.04f}, 0.16f, 0.16f, 12, true);
        m.st = S(cGalv, M_METAL, 0.45f, 0.0f, 0.85f);
        m.cyl(vec3{gx - 0.35f, 0.16f, wz - 0.05f}, vec3{gx - 0.35f, 0.16f, wz + 0.05f}, 0.06f, 0.06f, 8, true);
    }
    m.st = S(cSteel, M_METAL, 0.55f, 0.0f, 0.8f);
    m.cyl(vec3{gx - 0.35f, 0.16f, gz - 0.40f}, vec3{gx - 0.35f, 0.16f, gz + 0.40f}, 0.03f, 0.03f, 6, true);
    m.st = S(cDark, M_METAL, 0.6f, 0.0f, 0.6f);
    for (int sz = -1; sz <= 1; sz += 2) {
        m.box(vec3{gx - 0.35f, 0.105f, gz + sz * 0.32f}, vec3{0.04f, 0.025f, 0.04f});
    }
    m.cyl(vec3{gx + 0.55f, 0.08f, gz - 0.32f}, vec3{gx + 0.55f, 0.85f, gz - 0.32f}, 0.025f, 0.025f, 6, true);
    m.cyl(vec3{gx + 0.55f, 0.08f, gz + 0.32f}, vec3{gx + 0.55f, 0.85f, gz + 0.32f}, 0.025f, 0.025f, 6, true);
    m.cyl(vec3{gx + 0.55f, 0.85f, gz - 0.32f}, vec3{gx + 0.55f, 0.85f, gz + 0.32f}, 0.025f, 0.025f, 6, true);

    m.st = S(cBlack, M_RUBBER, 0.85f);
    m.tube(std::vector<vec3>{
        vec3{gx + 0.61f, 0.45f, gz},
        vec3{gx + 0.72f, 0.06f, gz + 0.05f},
        vec3{gx + 1.10f, 0.025f, gz + 0.35f},
        vec3{gx + 1.80f, 0.025f, gz + 0.45f},
        vec3{gx + 2.60f, 0.025f, gz + 0.42f},
        vec3{gx + 3.40f, 0.025f, gz + 0.40f},
        vec3{gx + 4.00f, 0.025f, gz + 0.42f},
        vec3{gx + 4.20f, 0.30f, gz + 0.48f},
        vec3{gx + 4.20f, 0.95f, gz + 0.48f}
    }, 0.025f, 6);
    m.tube(std::vector<vec3>{
        vec3{gx + 0.61f, 0.45f, gz - 0.05f},
        vec3{gx + 0.75f, 0.05f, gz - 0.25f},
        vec3{gx + 1.30f, 0.022f, gz - 0.60f},
        vec3{gx + 1.90f, 0.022f, gz - 0.90f},
        vec3{gx + 2.15f, 0.022f, gz - 1.02f},
        vec3{gx + 2.26f, 0.10f, gz - 1.05f},
        vec3{gx + 2.30f, 0.28f, gz - 1.05f},
        vec3{gx + 2.45f, 0.36f, gz - 1.05f}
    }, 0.022f, 6);
    m.st = S(cDark, M_METAL, 0.6f, 0.0f, 0.6f);
    m.box(vec3{-0.55f, 0.36f, 0.55f}, vec3{0.10f, 0.06f, 0.10f});

    m.X = X0 * mTrans(vec3{3.0f, 0.0f, 1.4f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, rad(-120.0f)));
    m.st = S(0x2E4A5A, M_CLOTH, 0.85f);
    m.box(vec3{0.0f, 0.45f, 0.0f}, vec3{0.22f, 0.025f, 0.22f});
    m.X = X0 * mTrans(vec3{3.0f, 0.0f, 1.4f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, rad(-120.0f))) * mTrans(vec3{-0.22f, 0.47f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, rad(12.0f)));
    m.box(vec3{0.0f, 0.20f, 0.0f}, vec3{0.025f, 0.20f, 0.22f});
    m.X = X0 * mTrans(vec3{3.0f, 0.0f, 1.4f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, rad(-120.0f)));
    m.st = S(cDark, M_METAL, 0.55f, 0.0f, 0.8f);
    for (int sz = -1; sz <= 1; sz += 2) {
        float z = sz * 0.22f;
        m.cyl(vec3{0.28f, 0.015f, z}, vec3{-0.25f, 0.48f, z}, 0.015f, 0.015f, 5, true);
        m.cyl(vec3{-0.28f, 0.015f, z}, vec3{0.25f, 0.48f, z}, 0.015f, 0.015f, 5, true);
        m.cyl(vec3{-0.22f, 0.44f, z}, vec3{0.22f, 0.44f, z}, 0.015f, 0.015f, 5, true);
        m.cyl(vec3{-0.22f, 0.45f, z}, vec3{-0.28f, 0.85f, z}, 0.015f, 0.015f, 5, true);
    }
    m.cyl(vec3{0.0f, 0.24f, -0.22f}, vec3{0.0f, 0.24f, 0.22f}, 0.012f, 0.012f, 5, true);
    m.X = X0;
}
static void dsHospital(MB &m) {
  if (NightMesh::append<grid_placed_dsHospital>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(123);

    m.X = X0;
    m.st = S(0x9A8866, M_STONE, 0.95f);
    m.box(vec3{0.0f, -0.04f, 0.0f}, vec3{5.05f, 0.04f, 3.35f});
    m.st = S(0x7E745F, M_ROCK, 0.90f);
    m.ball(vec3{-4.62f, 0.05f, 2.15f}, vec3{0.16f, 0.075f, 0.11f}, 8, 5);
    m.ball(vec3{4.60f, 0.04f, -2.20f}, vec3{0.13f, 0.06f, 0.16f}, 8, 5);

    const int NX = 10, NZ = 6;
    float gx[NX + 1], gz[NZ + 1], hh[NX + 1][NZ + 1];
    for (int i = 0; i <= NX; ++i) gx[i] = -4.0f + 8.0f * (float)i / (float)NX;
    for (int j = 0; j <= NZ; ++j) gz[j] = -2.5f + 5.0f * (float)j / (float)NZ;
    for (int i = 0; i <= NX; ++i) {
        for (int j = 0; j <= NZ; ++j) {
            float u = gx[i] / 4.0f, v = gz[j] / 2.5f;
            float u2 = u * u, v2 = v * v;
            float h = 3.12f - 0.17f * u2
                      - 0.40f * (1.0f - u2) * (1.0f - v2)
                      - 0.11f * u2 * (1.0f - v2)
                      - 0.28f * u2 * (1.0f - u2);
            if (i > 0 && i < NX && j > 0 && j < NZ) h += r.r(-0.02f, 0.02f);
            hh[i][j] = h;
        }
    }

    m.X = X0;
    m.st = S(0xD9C89F, M_CLOTH, 0.88f);
    for (int i = 0; i < NX; ++i) {
        for (int j = 0; j < NZ; ++j) {
            vec3 a{gx[i], hh[i][j], gz[j]};
            vec3 b{gx[i], hh[i][j + 1], gz[j + 1]};
            vec3 c{gx[i + 1], hh[i + 1][j + 1], gz[j + 1]};
            vec3 d{gx[i + 1], hh[i + 1][j], gz[j]};
            m.quad(a, b, c, d);
        }
    }
    m.st = S(0xB3A27A, M_CLOTH, 0.92f);
    for (int i = 0; i < NX; ++i) {
        for (int j = 0; j < NZ; ++j) {
            vec3 a{gx[i], hh[i][j], gz[j]};
            vec3 b{gx[i], hh[i][j + 1], gz[j + 1]};
            vec3 c{gx[i + 1], hh[i + 1][j + 1], gz[j + 1]};
            vec3 d{gx[i + 1], hh[i + 1][j], gz[j]};
            m.quad(a, d, c, b);
        }
    }

    m.st = S(0x8F7E5A, M_CLOTH, 0.95f);
    std::vector<vec3> hem;
    for (int i = 0; i <= NX; ++i) hem.push_back(vec3{gx[i], hh[i][0] - 0.006f, gz[0]});
    for (int j = 1; j <= NZ; ++j) hem.push_back(vec3{gx[NX], hh[NX][j] - 0.006f, gz[j]});
    for (int i = NX - 1; i >= 0; --i) hem.push_back(vec3{gx[i], hh[i][NZ] - 0.006f, gz[NZ]});
    for (int j = NZ - 1; j >= 1; --j) hem.push_back(vec3{gx[0], hh[0][j] - 0.006f, gz[j]});
    hem.push_back(hem.front());
    m.tube(hem, 0.016f, 4);

    float ppx[6] = {-4.0f, 4.0f, -4.0f, 4.0f, 0.0f, 0.0f};
    float ppz[6] = {-2.5f, -2.5f, 2.5f, 2.5f, -2.5f, 2.5f};
    float pph[6] = {hh[0][0], hh[NX][0], hh[0][NZ], hh[NX][NZ], hh[5][0], hh[5][NZ]};
    for (int k = 0; k < 6; ++k) {
        float x = ppx[k], z = ppz[k], h = pph[k];
        m.X = X0;
        m.st = S(0x6F7573, M_METAL, 0.48f, 0.0f, 0.55f);
        m.cyl(vec3{x, 0.0f, z}, vec3{x, h + 0.05f, z}, 0.050f, 0.043f, 8, true);
        m.cyl(vec3{x, h - 0.09f, z}, vec3{x, h + 0.025f, z}, 0.062f, 0.060f, 8, true);
        m.st = S(0x555A58, M_METAL, 0.55f, 0.0f, 0.50f);
        m.box(vec3{x, 0.018f, z}, vec3{0.13f, 0.018f, 0.13f});
    }

    auto guy = [&](vec3 anchor, vec3 pegBase, vec3 out) {
        m.X = X0;
        vec3 pTop{pegBase.x + out.x * 0.07f, 0.17f, pegBase.z + out.z * 0.07f};
        m.st = S(0x6E5A3C, M_PLAIN, 0.85f);
        m.cyl(vec3{pegBase.x, 0.0f, pegBase.z}, pTop, 0.030f, 0.024f, 6, true);
        vec3 rEnd{pegBase.x + out.x * 0.045f, 0.150f, pegBase.z + out.z * 0.045f};
        vec3 mid = (anchor + rEnd) * 0.5f;
        mid.y -= 0.07f;
        m.st = S(0x8F7D58, M_CLOTH, 0.95f);
        m.tube(std::vector<vec3>{anchor, mid, rEnd}, 0.012f, 4);
    };

    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            float px = 4.0f * (float)sx, pz = 2.5f * (float)sz;
            float h = hh[(sx > 0) ? NX : 0][(sz > 0) ? NZ : 0];
            guy(vec3{px, h - 0.07f, pz},
                vec3{4.70f * (float)sx, 0.0f, 2.72f * (float)sz},
                norm(vec3{0.70f * (float)sx, 0.0f, 0.22f * (float)sz}));
            guy(vec3{px, h - 0.07f, pz},
                vec3{4.32f * (float)sx, 0.0f, 3.06f * (float)sz},
                norm(vec3{0.32f * (float)sx, 0.0f, 0.56f * (float)sz}));
        }
    }
    for (int sz = -1; sz <= 1; sz += 2) {
        float h = hh[5][(sz > 0) ? NZ : 0];
        guy(vec3{-0.03f, h - 0.06f, 2.5f * (float)sz},
            vec3{-0.30f, 0.0f, 3.12f * (float)sz},
            norm(vec3{-0.30f, 0.0f, 0.62f * (float)sz}));
        guy(vec3{0.03f, h - 0.06f, 2.5f * (float)sz},
            vec3{0.30f, 0.0f, 3.12f * (float)sz},
            norm(vec3{0.30f, 0.0f, 0.62f * (float)sz}));
    }

    m.st = S(0xB3A17D, M_CLOTH, 0.95f);
    m.X = X0 * mTrans(vec3{0.34f, 0.10f, 2.44f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.25f));
    m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.26f, 0.10f, 0.16f}, 0.075f);
    m.st = S(0xA6926E, M_CLOTH, 0.95f);
    m.X = X0 * mTrans(vec3{0.34f, 0.10f, -2.44f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, -0.18f));
    m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.26f, 0.10f, 0.16f}, 0.075f);

    auto sheet = [&](vec3 a, vec3 b, vec3 c, vec3 d) {
        m.quad(a, b, c, d);
        m.quad(a, d, c, b);
    };

    auto bed = [&](float cx, float cz, float yaw, int bcol, int bcol2) {
        m.X = X0 * mTrans(vec3{cx, 0.0f, cz}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw));
        m.st = S(0x575E4C, M_METAL, 0.55f, 0.0f, 0.50f);
        for (int ix = -1; ix <= 1; ix += 2) {
            for (int iz = -1; iz <= 1; iz += 2) {
                m.cyl(vec3{0.80f * (float)ix, 0.0f, 0.31f * (float)iz},
                      vec3{0.80f * (float)ix, 0.30f, 0.31f * (float)iz},
                      0.022f, 0.022f, 8, true);
            }
        }
        m.cyl(vec3{-0.88f, 0.32f, -0.33f}, vec3{0.88f, 0.32f, -0.33f}, 0.026f, 0.026f, 8, true);
        m.cyl(vec3{-0.88f, 0.32f, 0.33f}, vec3{0.88f, 0.32f, 0.33f}, 0.026f, 0.026f, 8, true);
        m.cyl(vec3{-0.88f, 0.32f, -0.33f}, vec3{-0.88f, 0.32f, 0.33f}, 0.023f, 0.023f, 8, true);
        m.cyl(vec3{0.88f, 0.32f, -0.33f}, vec3{0.88f, 0.32f, 0.33f}, 0.023f, 0.023f, 8, true);
        m.st = S(0x4D5445, M_METAL, 0.55f, 0.0f, 0.50f);
        m.cyl(vec3{-0.80f, 0.04f, -0.31f}, vec3{-0.80f, 0.30f, 0.31f}, 0.012f, 0.012f, 6, true);
        m.cyl(vec3{0.80f, 0.04f, 0.31f}, vec3{0.80f, 0.30f, -0.31f}, 0.012f, 0.012f, 6, true);
        m.st = S(0x9C947A, M_CLOTH, 0.95f);
        m.roundBox(vec3{0.0f, 0.40f, 0.0f}, vec3{0.92f, 0.055f, 0.345f}, 0.025f);
        m.st = S(bcol, M_CLOTH, 0.92f);
        m.roundBox(vec3{0.30f, 0.468f, 0.0f}, vec3{0.56f, 0.034f, 0.365f}, 0.028f);
        m.st = S(bcol2, M_CLOTH, 0.92f);
        m.cyl(vec3{-0.255f, 0.474f, -0.35f}, vec3{-0.255f, 0.474f, 0.35f}, 0.032f, 0.032f, 8, true);
        m.st = S(bcol, M_CLOTH, 0.92f);
        sheet(vec3{-0.24f, 0.468f, 0.362f}, vec3{0.86f, 0.468f, 0.362f},
              vec3{0.875f, 0.30f, 0.378f}, vec3{-0.25f, 0.315f, 0.376f});
        sheet(vec3{-0.24f, 0.468f, -0.362f}, vec3{-0.25f, 0.315f, -0.376f},
              vec3{0.875f, 0.30f, -0.378f}, vec3{0.86f, 0.468f, -0.362f});
        sheet(vec3{0.85f, 0.468f, -0.36f}, vec3{0.85f, 0.468f, 0.36f},
              vec3{0.888f, 0.305f, 0.335f}, vec3{0.882f, 0.315f, -0.335f});
        m.st = S(0xCFC6AE, M_CLOTH, 0.95f);
        m.X = X0 * mTrans(vec3{cx, 0.0f, cz}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw))
              * mTrans(vec3{-0.68f, 0.488f, 0.0f})
              * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.10f));
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.19f, 0.055f, 0.23f}, 0.05f);
    };

    bed(-2.70f, -1.75f, 0.04f, 0x6C7250, 0x5D6345);
    bed(-0.60f, -1.75f, -0.03f, 0x8A7250, 0x776043);
    bed(-2.70f, 1.75f, -0.05f, 0x76837E, 0x66736E);
    bed(-0.60f, 1.75f, 0.03f, 0x7A7350, 0x696346);

    auto crate = [&](float cx, float cz, float baseY, float hx, float hy, float hz,
                     float yaw, int cw, int cd, bool cross) {
        m.X = X0 * mTrans(vec3{cx, baseY, cz}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw));
        m.st = S(cw, M_PLAIN, 0.85f);
        m.box(vec3{0.0f, hy, 0.0f}, vec3{hx - 0.03f, hy - 0.02f, hz - 0.03f});
        m.st = S(cd, M_PLAIN, 0.88f);
        for (int sx = -1; sx <= 1; sx += 2) {
            for (int sz = -1; sz <= 1; sz += 2) {
                m.box(vec3{(float)sx * (hx - 0.032f), hy, (float)sz * (hz - 0.032f)},
                      vec3{0.032f, hy, 0.032f});
            }
        }
        m.box(vec3{0.0f, 2.0f * hy - 0.022f, 0.0f},
              vec3{hx + 0.012f, 0.022f, hz + 0.012f});
        m.st = S(cw, M_PLAIN, 0.86f);
        for (int sz = -1; sz <= 1; sz += 2) {
            m.box(vec3{0.0f, 2.0f * hy * 0.32f, (float)sz * (hz - 0.012f)},
                  vec3{hx - 0.015f, 0.032f, 0.014f});
            m.box(vec3{0.0f, 2.0f * hy * 0.78f, (float)sz * (hz - 0.012f)},
                  vec3{hx - 0.015f, 0.032f, 0.014f});
        }
        m.st = S(0x6A6F72, M_METAL, 0.45f, 0.0f, 0.60f);
        for (int sx = -1; sx <= 1; sx += 2) {
            m.box(vec3{(float)sx * (hx + 0.004f), 2.0f * hy - 0.05f, 0.0f},
                  vec3{0.006f, 0.035f, 0.028f});
        }
        m.st = S(0x7D6A4A, M_CLOTH, 0.95f);
        float y0 = 2.0f * hy * 0.62f;
        for (int sz = -1; sz <= 1; sz += 2) {
            float zf = (float)sz * (hz - 0.01f);
            float zo = (float)sz * (hz + 0.06f);
            m.tube(std::vector<vec3>{
                vec3{-0.12f, y0, zf},
                vec3{-0.12f, y0 + 0.065f, zo - (float)sz * 0.005f},
                vec3{0.0f, y0 + 0.085f, zo},
                vec3{0.12f, y0 + 0.065f, zo - (float)sz * 0.005f},
                vec3{0.12f, y0, zf}}, 0.013f, 4);
        }
        if (cross) {
            float pxp = -hx - 0.004f;
            float pyp = hy * 1.32f;
            m.st = S(0xD8D3C4, M_PLAIN, 0.80f);
            m.box(vec3{pxp, pyp, 0.0f}, vec3{0.006f, 0.11f, 0.11f});
            m.st = S(0xB02A24, M_PLAIN, 0.70f);
            m.box(vec3{pxp - 0.010f, pyp, 0.0f}, vec3{0.004f, 0.075f, 0.026f});
            m.box(vec3{pxp - 0.010f, pyp, 0.0f}, vec3{0.004f, 0.026f, 0.075f});
        }
    };

    crate(3.35f, -1.62f, 0.0f, 0.43f, 0.36f, 0.46f, 0.0f, 0xA08254, 0x7C6038, false);
    crate(3.55f, 1.82f, 0.0f, 0.33f, 0.27f, 0.30f, 0.10f, 0x94764A, 0x6E5432, true);
    crate(3.54f, 1.83f, 0.54f, 0.24f, 0.17f, 0.225f, -0.16f, 0xA78B5E, 0x836B44, false);

    m.X = X0 * mTrans(vec3{3.024f, 0.9154f, -1.64f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, 1.0821f));
    m.st = S(0x9B7C52, M_PLAIN, 0.72f);
    m.cyl(vec3{-1.025f, 0.0f, -0.235f}, vec3{1.025f, 0.0f, -0.235f}, 0.022f, 0.022f, 8, true);
    m.cyl(vec3{-1.025f, 0.0f, 0.235f}, vec3{1.025f, 0.0f, 0.235f}, 0.022f, 0.022f, 8, true);
    m.st = S(0x383836, M_RUBBER, 0.90f);
    for (int iz = -1; iz <= 1; iz += 2) {
        float z = 0.235f * (float)iz;
        m.cyl(vec3{-1.02f, 0.0f, z}, vec3{-0.86f, 0.0f, z}, 0.027f, 0.027f, 6, true);
        m.cyl(vec3{0.86f, 0.0f, z}, vec3{1.02f, 0.0f, z}, 0.027f, 0.027f, 6, true);
    }
    m.st = S(0x6C6F6E, M_METAL, 0.50f, 0.0f, 0.55f);
    m.cyl(vec3{-0.55f, 0.0f, -0.235f}, vec3{-0.55f, 0.0f, 0.235f}, 0.016f, 0.016f, 6, true);
    m.cyl(vec3{0.55f, 0.0f, -0.235f}, vec3{0.55f, 0.0f, 0.235f}, 0.016f, 0.016f, 6, true);
    m.st = S(0xB5A77F, M_CLOTH, 0.93f);
    m.roundBox(vec3{0.0f, 0.044f, 0.0f}, vec3{0.78f, 0.022f, 0.245f}, 0.018f);
    m.st = S(0x6E5F42, M_CLOTH, 0.95f);
    for (int s = -1; s <= 1; ++s) {
        float x = 0.40f * (float)s;
        m.box(vec3{x, 0.073f, 0.0f}, vec3{0.02f, 0.007f, 0.26f});
    }

    const mat4 TX = X0 * mTrans(vec3{2.82f, 0.0f, 0.45f});
    m.X = TX;
    m.st = S(0x8F9A86, M_METAL, 0.50f, 0.0f, 0.45f);
    for (int ix = -1; ix <= 1; ix += 2) {
        for (int iz = -1; iz <= 1; iz += 2) {
            m.cyl(vec3{0.30f * (float)ix, 0.0f, 0.74f * (float)iz},
                  vec3{0.30f * (float)ix, 0.76f, 0.74f * (float)iz},
                  0.022f, 0.022f, 8, true);
        }
    }
    m.cyl(vec3{-0.30f, 0.26f, -0.74f}, vec3{-0.30f, 0.26f, 0.74f}, 0.014f, 0.014f, 6, true);
    m.cyl(vec3{0.30f, 0.26f, -0.74f}, vec3{0.30f, 0.26f, 0.74f}, 0.014f, 0.014f, 6, true);
    m.cyl(vec3{-0.30f, 0.26f, -0.74f}, vec3{0.30f, 0.26f, -0.74f}, 0.012f, 0.012f, 6, true);
    m.cyl(vec3{-0.30f, 0.26f, 0.74f}, vec3{0.30f, 0.26f, 0.74f}, 0.012f, 0.012f, 6, true);
    m.st = S(0xC3BCA6, M_PLAIN, 0.65f);
    m.roundBox(vec3{0.0f, 0.785f, 0.0f}, vec3{0.36f, 0.025f, 0.85f}, 0.015f);

    m.st = S(0xB2B9BD, M_METAL, 0.30f, 0.0f, 0.80f);
    m.roundBox(vec3{0.03f, 0.821f, -0.38f}, vec3{0.21f, 0.011f, 0.30f}, 0.008f);

    m.X = TX * mTrans(vec3{-0.09f, 0.836f, -0.30f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.6f));
    m.st = S(0xC4CACD, M_METAL, 0.28f, 0.0f, 0.85f);
    m.box(vec3{-0.015f, 0.0f, 0.0f}, vec3{0.055f, 0.004f, 0.007f});
    m.st = S(0xD5D9DB, M_METAL, 0.20f, 0.0f, 0.90f);
    m.box(vec3{0.062f, 0.0f, 0.0f}, vec3{0.025f, 0.002f, 0.005f});
    m.X = TX;

    m.X = TX * mTrans(vec3{0.03f, 0.836f, -0.53f});
    m.st = S(0xBFC6CA, M_METAL, 0.25f, 0.0f, 0.85f);
    m.cyl(vec3{-0.065f, 0.0f, -0.018f}, vec3{0.065f, 0.0f, 0.018f}, 0.004f, 0.004f, 5, true);
    m.cyl(vec3{-0.065f, 0.0f, 0.018f}, vec3{0.065f, 0.0f, -0.018f}, 0.004f, 0.004f, 5, true);
    m.X = TX;

    m.st = S(0xC9D8DC, M_PLAIN, 0.30f);
    m.cyl(vec3{0.14f, 0.844f, -0.62f}, vec3{0.14f, 0.844f, -0.50f}, 0.012f, 0.012f, 8, true);
    m.st = S(0x9BA6A8, M_PLAIN, 0.40f);
    m.cyl(vec3{0.14f, 0.844f, -0.50f}, vec3{0.14f, 0.844f, -0.46f}, 0.006f, 0.006f, 6, true);
    m.st = S(0xC0C5C8, M_METAL, 0.30f, 0.0f, 0.80f);
    m.cyl(vec3{0.14f, 0.844f, -0.62f}, vec3{0.14f, 0.844f, -0.675f}, 0.0025f, 0.0018f, 4, true);

    m.st = S(0xAFB6BA, M_METAL, 0.32f, 0.0f, 0.80f);
    m.cyl(vec3{-0.12f, 0.805f, 0.12f}, vec3{-0.12f, 0.862f, 0.12f}, 0.055f, 0.078f, 10, true);
    m.st = S(0xE0D9C8, M_CLOTH, 0.95f);
    m.ball(vec3{-0.12f, 0.86f, 0.12f}, vec3{0.062f, 0.032f, 0.062f}, 8, 5);

    auto bottle = [&](float lx, float lz, int col, int capCol, float rad, float hgt) {
        m.st = S(col, M_PLAIN, 0.35f);
        m.cyl(vec3{lx, 0.805f, lz}, vec3{lx, 0.805f + hgt, lz}, rad, rad, 8, true);
        m.cyl(vec3{lx, 0.805f + hgt, lz}, vec3{lx, 0.805f + hgt + 0.03f, lz},
              rad * 0.55f, rad * 0.50f, 6, true);
        m.st = S(capCol, M_PLAIN, 0.50f);
        m.cyl(vec3{lx, 0.805f + hgt + 0.03f, lz}, vec3{lx, 0.805f + hgt + 0.05f, lz},
              rad * 0.62f, rad * 0.62f, 6, true);
    };
    bottle(-0.14f, 0.48f, 0xA9682A, 0x3E3A32, 0.028f, 0.10f);
    bottle(0.03f, 0.62f, 0xBFD2D4, 0x3E3A32, 0.028f, 0.10f);
    bottle(0.17f, 0.44f, 0xD7D2C2, 0x8A8F8E, 0.018f, 0.065f);

    m.st = S(0xDAD3BE, M_CLOTH, 0.95f);
    m.cyl(vec3{0.04f, 0.846f, 0.74f}, vec3{0.15f, 0.846f, 0.74f}, 0.036f, 0.036f, 10, true);

    m.X = X0 * mTrans(vec3{0.68f, 0.0f, -1.90f});
    for (int k = 0; k < 4; ++k) {
        float a = PI * 0.25f + (float)k * PI * 0.5f;
        float dx = cosf(a), dz = sinf(a);
        float tx = -dz, tz = dx;
        m.st = S(0x9BA0A2, M_METAL, 0.35f, 0.0f, 0.75f);
        m.cyl(vec3{0.0f, 0.065f, 0.0f}, vec3{dx * 0.235f, 0.058f, dz * 0.235f},
              0.018f, 0.015f, 6, true);
        m.st = S(0x333333, M_RUBBER, 0.85f);
        m.cyl(vec3{dx * 0.245f - tx * 0.011f, 0.032f, dz * 0.245f - tz * 0.011f},
              vec3{dx * 0.245f + tx * 0.011f, 0.032f, dz * 0.245f + tz * 0.011f},
              0.032f, 0.032f, 8, true);
    }
    m.st = S(0x9BA0A2, M_METAL, 0.35f, 0.0f, 0.75f);
    m.cyl(vec3{0.0f, 0.055f, 0.0f}, vec3{0.0f, 0.125f, 0.0f}, 0.038f, 0.034f, 8, true);
    m.cyl(vec3{0.0f, 0.10f, 0.0f}, vec3{0.0f, 1.22f, 0.0f}, 0.024f, 0.021f, 8, true);
    m.cyl(vec3{0.0f, 1.18f, 0.0f}, vec3{0.0f, 1.245f, 0.0f}, 0.031f, 0.031f, 8, true);
    m.cyl(vec3{0.0f, 1.22f, 0.0f}, vec3{0.0f, 1.96f, 0.0f}, 0.019f, 0.016f, 8, true);

    m.st = S(0x9BA0A2, M_METAL, 0.35f, 0.0f, 0.80f);
    for (int sb = -1; sb <= 1; sb += 2) {
        m.tube(std::vector<vec3>{
            vec3{0.0f, 1.90f, 0.0f}, vec3{0.0f, 1.98f, 0.05f * (float)sb},
            vec3{0.0f, 1.975f, 0.11f * (float)sb}, vec3{0.0f, 1.93f, 0.125f * (float)sb}},
            0.009f, 5);
    }
    for (int sb = -1; sb <= 1; sb += 2) {
        float z = 0.12f * (float)sb;
        m.st = S(0x8C9194, M_METAL, 0.50f, 0.0f, 0.60f);
        m.cyl(vec3{0.0f, 1.916f, z}, vec3{0.0f, 1.975f, z}, 0.006f, 0.006f, 5, true);
        if (sb < 0) m.st = S(0xD2E2DE, M_PLAIN, 0.25f);
        else        m.st = S(0xE4D8A9, M_PLAIN, 0.30f);
        m.roundBox(vec3{0.0f, 1.775f, z}, vec3{0.085f, 0.15f, 0.030f}, 0.022f);
        m.st = S(0xEBE6D8, M_PLAIN, 0.80f);
        for (int sl = -1; sl <= 1; sl += 2) {
            m.box(vec3{0.0f, 1.79f, z + 0.033f * (float)sl},
                  vec3{0.055f, 0.05f, 0.004f});
        }
        m.st = S(0xCBD8D6, M_PLAIN, 0.25f);
        m.cyl(vec3{0.0f, 1.632f, z}, vec3{0.0f, 1.54f, z}, 0.013f, 0.011f, 6, true);
        float clipY = (sb < 0) ? 1.05f : 0.90f;
        m.st = S(0xB0B4B6, M_METAL, 0.40f, 0.0f, 0.70f);
        m.cyl(vec3{0.0f, clipY - 0.018f, 0.0f}, vec3{0.0f, clipY + 0.018f, 0.0f},
              0.026f, 0.026f, 6, true);
        m.st = S(0xCBD8D6, M_PLAIN, 0.30f);
        m.tube(std::vector<vec3>{
            vec3{0.0f, 1.545f, z}, vec3{0.0f, 1.30f, z * 0.6f},
            vec3{0.0f, clipY + 0.10f, 0.04f * (float)sb},
            vec3{0.012f * (float)sb, clipY, 0.018f}}, 0.005f, 4);
    }

    m.X = X0 * mTrans(vec3{2.55f, 0.0f, 1.72f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.26f));
    m.st = S(0x3F6F94, M_PLAIN, 0.55f);
    m.roundBox(vec3{0.0f, 0.20f, 0.0f}, vec3{0.16f, 0.20f, 0.115f}, 0.035f);
    m.st = S(0x345F82, M_PLAIN, 0.60f);
    m.box(vec3{0.0f, 0.29f, 0.0f}, vec3{0.162f, 0.012f, 0.117f});
    m.box(vec3{0.0f, 0.11f, 0.0f}, vec3{0.162f, 0.012f, 0.117f});
    m.st = S(0x2C3540, M_PLAIN, 0.60f);
    m.cyl(vec3{0.105f, 0.385f, 0.0f}, vec3{0.105f, 0.445f, 0.0f}, 0.036f, 0.036f, 8, true);
    m.st = S(0xD6D0BE, M_PLAIN, 0.60f);
    m.cyl(vec3{0.105f, 0.445f, 0.0f}, vec3{0.105f, 0.478f, 0.0f}, 0.042f, 0.041f, 8, true);
    m.st = S(0x345F82, M_PLAIN, 0.55f);
    m.tube(std::vector<vec3>{
        vec3{-0.135f, 0.385f, 0.0f}, vec3{-0.12f, 0.455f, 0.0f},
        vec3{-0.06f, 0.478f, 0.0f}, vec3{0.0f, 0.455f, 0.0f},
        vec3{0.02f, 0.385f, 0.0f}}, 0.014f, 6);
    m.st = S(0xD6D0BE, M_PLAIN, 0.60f);
    m.cyl(vec3{0.0f, 0.10f, 0.10f}, vec3{0.0f, 0.10f, 0.165f}, 0.020f, 0.018f, 6, true);
    m.cyl(vec3{0.0f, 0.10f, 0.155f}, vec3{0.0f, 0.135f, 0.155f}, 0.012f, 0.010f, 6, true);

    const mat4 BX = X0 * mTrans(vec3{1.95f, 0.0f, -0.45f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.35f));
    m.X = BX;
    m.st = S(0x6F7474, M_METAL, 0.50f, 0.0f, 0.55f);
    m.cyl(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0f, 0.018f, 0.0f}, 0.135f, 0.135f, 12, true);
    m.cyl(vec3{0.0f, 0.012f, 0.0f}, vec3{0.0f, 0.30f, 0.0f}, 0.132f, 0.185f, 12, false);
    m.st = S(0x4C1412, M_PLAIN, 0.35f);
    m.cyl(vec3{0.0f, 0.235f, 0.0f}, vec3{0.0f, 0.25f, 0.0f}, 0.171f, 0.174f, 12, true);
    m.st = S(0x7E8383, M_METAL, 0.40f, 0.0f, 0.60f);
    std::vector<vec3> rim;
    for (int k = 0; k < 12; ++k) {
        float a = TAU * (float)k / 12.0f;
        rim.push_back(vec3{cosf(a) * 0.185f, 0.30f, sinf(a) * 0.185f});
    }
    rim.push_back(rim.front());
    m.tube(rim, 0.012f, 5);
    m.st = S(0x8A8F90, M_METAL, 0.45f, 0.0f, 0.60f);
    m.tube(std::vector<vec3>{
        vec3{0.0f, 0.288f, -0.185f}, vec3{0.0f, 0.445f, -0.155f},
        vec3{0.0f, 0.492f, 0.0f}, vec3{0.0f, 0.445f, 0.155f},
        vec3{0.0f, 0.288f, 0.185f}}, 0.009f, 5);
    m.st = S(0x7A1C18, M_CLOTH, 0.80f);
    m.roundBox(vec3{0.03f, 0.268f, 0.015f}, vec3{0.105f, 0.055f, 0.095f}, 0.04f);
    m.X = BX * mTrans(vec3{-0.06f, 0.285f, -0.03f})
          * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.6f));
    m.st = S(0xC8BEA7, M_CLOTH, 0.90f);
    m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.085f, 0.045f, 0.08f}, 0.035f);
    m.X = BX * mTrans(vec3{-0.05f, 0.33f, -0.035f})
          * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.2f));
    m.st = S(0x8E221C, M_CLOTH, 0.80f);
    m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.045f, 0.014f, 0.04f}, 0.010f);
    m.X = BX * mTrans(vec3{0.20f, 0.255f, 0.025f})
          * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, 0.25f));
    m.st = S(0x6E1714, M_CLOTH, 0.85f);
    m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.030f, 0.085f, 0.06f}, 0.025f);

    float lxh = gx[6], lzh = gz[3];
    float ltop = hh[6][3];
    m.X = X0;
    m.st = S(0x2D2D2B, M_RUBBER, 0.80f);
    m.tube(std::vector<vec3>{
        vec3{lxh, ltop - 0.02f, lzh},
        vec3{lxh + 0.012f, (ltop + 2.28f) * 0.5f, lzh + 0.012f},
        vec3{lxh, 2.27f, lzh}}, 0.008f, 4);
    m.st = S(0x9DA2A0, M_METAL, 0.40f, 0.0f, 0.60f);
    m.cyl(vec3{lxh, 2.285f, lzh}, vec3{lxh, 2.225f, lzh}, 0.030f, 0.048f, 8, true);
    m.st = S(0xCFCEC2, M_PLAIN, 0.50f, 0.0f, 0.15f);
    m.cyl(vec3{lxh, 2.225f, lzh}, vec3{lxh, 2.065f, lzh}, 0.058f, 0.235f, 14, true);
    m.st = S(0xFFE2AE, M_PLAIN, 0.35f, 1.50f);
    m.cyl(vec3{lxh, 2.068f, lzh}, vec3{lxh, 2.025f, lzh}, 0.212f, 0.105f, 14, true);
    m.st = S(0xFFF0CE, M_PLAIN, 0.30f, 2.00f);
    m.ball(vec3{lxh, 2.00f, lzh}, vec3{0.065f, 0.06f, 0.065f}, 10, 6);

    m.X = X0;
}
static void dsBridge(MB &m) {
  if (NightMesh::append<grid_placed_dsBridge>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(123);

    auto fSteel  = S(0x3E524E, M_METAL, 0.60f, 0.0f, 0.70f);
    auto fSteel2 = S(0x344544, M_METAL, 0.52f, 0.0f, 0.78f);
    auto fRust   = S(0x7B4726, M_METAL, 0.92f, 0.0f, 0.15f);
    auto fRust2  = S(0x5B3520, M_METAL, 0.95f, 0.0f, 0.10f);
    auto fRivet  = S(0x2C3338, M_METAL, 0.45f, 0.0f, 0.85f);
    auto fConc   = S(0x8A877D, M_STONE, 0.90f, 0.0f, 0.0f);
    auto fConcL  = S(0x9D998D, M_STONE, 0.86f, 0.0f, 0.0f);
    auto fConcD  = S(0x6A675F, M_STONE, 0.96f, 0.0f, 0.0f);
    auto fMoss   = S(0x56624B, M_STONE, 0.97f, 0.0f, 0.0f);
    auto fRebar  = S(0x5C3A24, M_METAL, 0.85f, 0.0f, 0.20f);
    auto fWoodA  = S(0x6E543B, M_PLAIN, 0.84f, 0.0f, 0.0f);
    auto fWoodB  = S(0x7C6A54, M_PLAIN, 0.90f, 0.0f, 0.0f);
    auto fWoodC  = S(0x54422F, M_PLAIN, 0.80f, 0.0f, 0.0f);
    auto fWoodD  = S(0x413429, M_PLAIN, 0.88f, 0.0f, 0.0f);

    auto beamYZ = [&](vec3 a, vec3 b, float hw, float ht, float ext) {
        vec3 d = b - a;
        float L = len(d);
        float ang = std::atan2(-d.y, d.z);
        m.X = X0 * mTrans((a + b) * 0.5f) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, ang));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{hw, ht, L * 0.5f + ext});
    };
    auto rod = [&](vec3 a, vec3 b, float ra, float rb, int seg, bool cap) {
        m.X = X0;
        m.cyl(a, b, ra, rb, seg, cap);
    };
    auto rivetAt = [&](float x, float y, float z, float s, float ang) {
        m.X = X0 * mTrans(vec3{x, y, z}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, ang));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{s * 0.8f, s, s});
    };
    auto wood = [&](int idx) {
        if (idx == 0) m.st = fWoodA;
        else if (idx == 1) m.st = fWoodB;
        else if (idx == 2) m.st = fWoodC;
        else m.st = fWoodD;
    };

    float zs[6] = {-9.0f, -6.0f, -3.0f, 0.0f, 3.0f, 6.0f};
    float yt[6] = {2.84f, 2.87f, 2.86f, 2.88f, 2.84f, 2.80f};
    float yb[6] = {0.55f, 0.55f, 0.55f, 0.55f, 0.55f, 0.55f};

    for (int s = 0; s < 2; ++s) {
        float sx = (s == 0) ? -1.0f : 1.0f;
        for (int k = 0; k < 5; ++k) {
            m.st = r.chance(0.18f) ? fRust : fSteel2;
            beamYZ(vec3{sx * 1.85f, yb[k], zs[k]}, vec3{sx * 1.85f, yb[k + 1], zs[k + 1]}, 0.10f, 0.125f, 0.06f);
            m.st = r.chance(0.30f) ? fRust2 : fSteel;
            beamYZ(vec3{sx * 1.85f, yb[k] - 0.135f, zs[k]}, vec3{sx * 1.85f, yb[k + 1] - 0.135f, zs[k + 1]}, 0.145f, 0.022f, 0.05f);
            m.st = r.chance(0.22f) ? fRust : fSteel;
            beamYZ(vec3{sx * 1.85f, yt[k], zs[k]}, vec3{sx * 1.85f, yt[k + 1], zs[k + 1]}, 0.10f, 0.115f, 0.06f);
            m.st = r.chance(0.35f) ? fRust2 : fSteel2;
            beamYZ(vec3{sx * 1.85f, yt[k] + 0.132f, zs[k]}, vec3{sx * 1.85f, yt[k + 1] + 0.132f, zs[k + 1]}, 0.14f, 0.022f, 0.05f);
        }
        for (int k = 0; k < 6; ++k) {
            m.st = r.chance(0.25f) ? fRust : fSteel;
            if (k == 3 && s == 1) {
                vec3 mid{sx * 1.85f, (yb[k] + yt[k]) * 0.5f, zs[k] + 0.16f};
                beamYZ(vec3{sx * 1.85f, yb[k], zs[k]}, mid, 0.075f, 0.085f, 0.05f);
                beamYZ(mid, vec3{sx * 1.85f, yt[k], zs[k]}, 0.075f, 0.085f, 0.05f);
            } else {
                float w = (k == 0 || k == 5) ? 0.095f : 0.075f;
                beamYZ(vec3{sx * 1.85f, yb[k], zs[k]}, vec3{sx * 1.85f, yt[k], zs[k]}, w, 0.09f, 0.04f);
            }
        }
        for (int k = 0; k < 5; ++k) {
            m.st = r.chance(0.28f) ? fRust : fSteel;
            vec3 a{sx * 1.85f, yb[k], zs[k]};
            vec3 b{sx * 1.85f, yt[k + 1], zs[k + 1]};
            if (k == 4) {
                vec3 mid = (a + b) * 0.5f + vec3{sx * 0.05f, -0.22f, 0.12f};
                beamYZ(a, mid, 0.062f, 0.05f, 0.04f);
                beamYZ(mid, b, 0.062f, 0.05f, 0.04f);
            } else if (s == 0 && k == 1) {
                m.st = fRust2;
                beamYZ(b, vec3{sx * 1.85f, 1.78f, zs[k + 1] - 0.80f}, 0.06f, 0.048f, 0.03f);
            } else {
                beamYZ(a, b, 0.064f, 0.052f, 0.04f);
            }
            if (k == 2 || k == 3) {
                m.st = fSteel2;
                beamYZ(vec3{sx * 1.85f, yt[k], zs[k]}, vec3{sx * 1.85f, yb[k + 1], zs[k + 1]}, 0.045f, 0.04f, 0.03f);
            }
        }
        for (int k = 0; k < 6; ++k) {
            for (int lvl = 0; lvl < 2; ++lvl) {
                float hy = r.r(0.36f, 0.45f);
                float hz = r.r(0.40f, 0.50f);
                float yc = (lvl == 0) ? (yb[k] + hy * 0.72f) : (yt[k] - hy * 0.72f);
                m.st = r.chance(0.30f) ? fRust : fSteel;
                float ang = r.r(-0.05f, 0.05f);
                m.X = X0 * mTrans(vec3{sx * 1.96f, yc, zs[k]}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, ang));
                m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.025f, hy, hz});
                m.st = fRivet;
                float rx = sx * 1.975f;
                rivetAt(rx, yc + hy * 0.55f, zs[k] + hz * 0.60f, 0.030f, r.r(0.0f, 1.0f));
                rivetAt(rx, yc + hy * 0.55f, zs[k] - hz * 0.60f, 0.030f, r.r(0.0f, 1.0f));
                rivetAt(rx, yc - hy * 0.52f, zs[k] + hz * 0.56f, 0.030f, r.r(0.0f, 1.0f));
                rivetAt(rx, yc - hy * 0.52f, zs[k] - hz * 0.56f, 0.030f, r.r(0.0f, 1.0f));
            }
        }
    }

    for (int k = 0; k < 6; ++k) {
        m.st = r.chance(0.25f) ? fRust : fSteel;
        m.X = X0;
        m.box(vec3{0.0f, yt[k] - 0.055f, zs[k]}, vec3{1.86f, 0.048f, 0.06f});
    }
    for (int k = 0; k < 5; ++k) {
        if (k == 1) continue;
        m.st = fSteel2;
        if (k != 4) rod(vec3{1.85f, yt[k] - 0.10f, zs[k]}, vec3{-1.85f, yt[k + 1] - 0.10f, zs[k + 1]}, 0.032f, 0.032f, 6, false);
        rod(vec3{-1.85f, yt[k] - 0.10f, zs[k]}, vec3{1.85f, yt[k + 1] - 0.10f, zs[k + 1]}, 0.032f, 0.032f, 6, false);
    }

    for (int k = 0; k < 6; ++k) {
        m.st = r.chance(0.4f) ? fRust2 : fSteel2;
        m.X = X0;
        m.box(vec3{0.0f, 0.76f, zs[k]}, vec3{1.98f, 0.085f, 0.09f});
    }
    for (int i = 0; i < 4; ++i) {
        float x = -1.35f + 0.90f * i;
        m.st = r.chance(0.3f) ? fRust : fSteel;
        m.X = X0;
        m.box(vec3{x, 0.885f, -1.5f}, vec3{0.075f, 0.07f, 7.51f});
    }

    for (int i = 0; i < 50; ++i) {
        float zc = -8.86f + 0.30f * i;
        if (i == 5 || i == 6 || i == 16 || i == 17 || i == 25 || i == 26 || i == 27 || i == 37 || i == 44) continue;
        if (r.chance(0.07f)) continue;
        wood(r.i(4));
        float hx = r.r(1.70f, 1.76f);
        float hz = r.r(0.125f, 0.150f);
        m.X = X0 * mTrans(vec3{r.r(-0.03f, 0.03f), 0.985f + r.r(-0.004f, 0.004f), zc})
                  * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, r.r(-0.03f, 0.03f)))
                  * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, r.r(-0.02f, 0.02f)));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{hx, 0.034f, hz});
    }
    wood(2);
    m.X = X0 * mTrans(vec3{0.0f, 1.043f, 2.24f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.30f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{1.60f, 0.034f, 0.15f});
    wood(1);
    m.X = X0 * mTrans(vec3{-0.10f, 1.040f, 4.34f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, -0.35f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{1.50f, 0.034f, 0.15f});

    m.st = fRust2;
    rod(vec3{-1.85f, 0.55f, 6.0f}, vec3{-1.82f, 1.22f, 6.18f}, 0.115f, 0.09f, 8, true);
    rod(vec3{1.85f, 0.55f, 6.0f}, vec3{1.82f, 1.22f, 6.18f}, 0.115f, 0.09f, 8, true);
    m.st = fSteel;
    rod(vec3{-1.85f, 2.80f, 6.0f}, vec3{-1.82f, 2.68f, 6.28f}, 0.10f, 0.085f, 8, true);
    rod(vec3{1.85f, 2.80f, 6.0f}, vec3{1.82f, 2.68f, 6.28f}, 0.10f, 0.085f, 8, true);

    vec3 N0{0.0f, 1.22f, 6.18f};
    vec3 F0{0.0f, 0.085f, 8.93f};
    vec3 bd = F0 - N0;
    float bl = len(bd);
    vec3 bu = bd / bl;
    vec3 bn{0.0f, bu.z, -bu.y};
    float pitch = std::atan2(-bu.y, bu.z);

    vec3 cL[6] = {
        vec3{-1.82f, 1.22f, 6.18f}, vec3{-1.82f, 2.68f, 6.28f},
        vec3{-1.82f, 0.63f, 7.55f}, vec3{-1.82f, 2.00f, 7.55f},
        vec3{-1.82f, 0.085f, 8.92f}, vec3{-1.82f, 1.40f, 8.80f}
    };
    vec3 cR[6] = {
        vec3{1.82f, 1.22f, 6.18f}, vec3{1.82f, 2.68f, 6.28f},
        vec3{1.82f, 0.635f, 7.57f}, vec3{1.82f, 2.06f, 7.57f},
        vec3{1.82f, 0.085f, 8.97f}, vec3{1.82f, 1.52f, 8.84f}
    };

    for (int s = 0; s < 2; ++s) {
        vec3 *P = (s == 0) ? cL : cR;
        float sx = (s == 0) ? -1.0f : 1.0f;
        m.st = fSteel2;
        beamYZ(P[0], P[2], 0.10f, 0.09f, 0.06f);
        beamYZ(P[2], P[4], 0.10f, 0.09f, 0.06f);
        m.st = fSteel;
        beamYZ(P[1], P[3], 0.10f, 0.085f, 0.06f);
        beamYZ(P[3], P[5], 0.10f, 0.085f, 0.06f);
        m.st = r.chance(0.4f) ? fRust : fSteel;
        beamYZ(P[0], P[1], 0.075f, 0.075f, 0.05f);
        beamYZ(P[2], P[3], 0.065f, 0.07f, 0.05f);
        beamYZ(P[4], P[5], 0.075f, 0.075f, 0.05f);
        m.st = fSteel;
        beamYZ(P[0], P[3], 0.06f, 0.055f, 0.04f);
        if (s == 0) {
            vec3 mB = (P[2] + P[5]) * 0.5f + vec3{0.0f, 0.06f, -0.06f};
            beamYZ(P[2], mB, 0.058f, 0.05f, 0.04f);
            beamYZ(mB, P[5], 0.058f, 0.05f, 0.04f);
        } else {
            beamYZ(P[2], P[5], 0.058f, 0.05f, 0.04f);
        }
        for (int k = 0; k < 6; ++k) {
            float hy = (k % 2 == 0) ? 0.30f : 0.28f;
            float hz = (k % 2 == 0) ? 0.36f : 0.34f;
            m.st = r.chance(0.35f) ? fRust : fSteel;
            m.X = X0 * mTrans(vec3{sx * 1.93f, P[k].y, P[k].z})
                      * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, pitch + r.r(-0.05f, 0.05f)));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.025f, hy, hz});
            m.st = fRivet;
            float rx = sx * 1.972f;
            float dn = 0.16f, ds = 0.18f;
            rivetAt(rx, P[k].y + bn.y * dn + bu.y * ds, P[k].z + bn.z * dn + bu.z * ds, 0.029f, r.r(0.0f, 1.0f));
            rivetAt(rx, P[k].y + bn.y * dn - bu.y * ds, P[k].z + bn.z * dn - bu.z * ds, 0.029f, r.r(0.0f, 1.0f));
            rivetAt(rx, P[k].y - bn.y * 0.15f + bu.y * 0.15f, P[k].z - bn.z * 0.15f + bu.z * 0.15f, 0.029f, r.r(0.0f, 1.0f));
        }
    }

    for (int j = 0; j < 7; ++j) {
        float sdist = 0.20f + 0.45f * j;
        vec3 c = N0 + bu * sdist + bn * 0.10f;
        m.st = r.chance(0.35f) ? fRust : fSteel2;
        m.X = X0 * mTrans(c) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, pitch));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{1.87f, 0.06f, 0.062f});
    }
    for (int i = 0; i < 10; ++i) {
        float sdist = 0.24f + 0.27f * i;
        if (i == 3 || i == 7) continue;
        if (r.chance(0.12f)) continue;
        wood(r.i(4));
        vec3 c = N0 + bu * sdist + bn * (0.19f + r.r(-0.003f, 0.003f));
        c.x = r.r(-0.04f, 0.04f);
        m.X = X0 * mTrans(c)
                  * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, pitch + r.r(-0.03f, 0.03f)))
                  * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, r.r(-0.07f, 0.07f)));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{r.r(1.66f, 1.76f), 0.034f, r.r(0.125f, 0.148f)});
    }

    m.st = fSteel;
    m.X = X0;
    m.box(vec3{0.0f, 2.60f, 6.28f}, vec3{1.86f, 0.055f, 0.06f});
    m.box(vec3{0.0f, 1.98f, 7.56f}, vec3{1.86f, 0.055f, 0.06f});
    m.box(vec3{0.0f, 1.42f, 8.82f}, vec3{1.86f, 0.055f, 0.06f});
    m.st = fSteel2;
    rod(vec3{-1.82f, 2.58f, 6.32f}, vec3{1.82f, 1.95f, 7.56f}, 0.032f, 0.032f, 6, false);
    rod(vec3{1.82f, 2.58f, 6.32f}, vec3{-1.82f, 1.95f, 7.56f}, 0.032f, 0.032f, 6, false);

    wood(1);
    m.X = X0 * mTrans(vec3{0.55f, 0.035f, 7.35f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.35f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{1.48f, 0.034f, 0.145f});
    wood(2);
    m.X = X0 * mTrans(vec3{-0.80f, 0.035f, 8.00f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, -0.70f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{1.38f, 0.034f, 0.14f});
    wood(3);
    m.X = X0 * mTrans(vec3{0.35f, 0.035f, 8.32f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.90f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.56f, 0.034f, 0.13f});
    wood(0);
    m.X = X0 * mTrans(vec3{-1.22f, 0.035f, 6.72f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, -0.22f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.74f, 0.034f, 0.14f});

    m.st = fRust2;
    rod(vec3{1.10f, 0.025f, 6.42f}, vec3{0.95f, 0.040f, 6.78f}, 0.030f, 0.026f, 5, true);
    rod(vec3{0.95f, 0.040f, 6.78f}, vec3{1.12f, 0.032f, 6.95f}, 0.026f, 0.022f, 5, true);
    m.st = fSteel2;
    m.X = X0 * mTrans(vec3{0.60f, 0.022f, 6.55f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.5f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.16f, 0.022f, 0.20f});

    m.st = fConcD;
    m.X = X0;
    m.box(vec3{0.0f, 0.09f, -6.0f}, vec3{2.0f, 0.09f, 1.02f});
    m.st = fConc;
    m.roundBox(vec3{0.0f, 0.265f, -6.0f}, vec3{1.94f, 0.095f, 0.86f}, 0.04f);
    m.st = fConcL;
    m.box(vec3{0.0f, 0.37f, -6.0f}, vec3{2.0f, 0.06f, 0.96f});
    m.st = fMoss;
    m.box(vec3{0.6f, 0.25f, -5.145f}, vec3{0.85f, 0.07f, 0.02f});
    m.st = fConcD;
    m.box(vec3{-0.9f, 0.07f, -4.975f}, vec3{1.1f, 0.06f, 0.01f});
    m.box(vec3{-1.25f, 0.26f, -5.14f}, vec3{0.045f, 0.09f, 0.012f});
    m.st = fRust2;
    m.box(vec3{-1.85f, 0.425f, -6.0f}, vec3{0.14f, 0.018f, 0.50f});
    m.box(vec3{1.85f, 0.425f, -6.0f}, vec3{0.14f, 0.018f, 0.50f});
    m.st = fConcL;
    m.X = X0 * mTrans(vec3{1.62f, 0.10f, -4.55f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.5f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.26f, 0.10f, 0.20f});
    m.X = X0 * mTrans(vec3{-1.45f, 0.07f, -4.62f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, -0.35f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.18f, 0.07f, 0.26f});

    m.st = fConcD;
    m.X = X0;
    m.box(vec3{0.0f, 0.09f, 6.0f}, vec3{1.98f, 0.09f, 1.02f});
    m.st = fConc;
    m.box(vec3{-0.49f, 0.31f, 6.0f}, vec3{1.44f, 0.135f, 0.80f});
    m.box(vec3{1.30f, 0.26f, 6.0f}, vec3{0.62f, 0.085f, 0.76f});
    m.st = fConcL;
    m.X = X0 * mTrans(vec3{0.82f, 0.42f, 6.18f})
              * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, 0.22f))
              * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.3f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.20f, 0.13f, 0.22f});
    m.X = X0 * mTrans(vec3{-0.25f, 0.44f, 5.52f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, -0.18f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.28f, 0.07f, 0.16f});
    m.X = X0 * mTrans(vec3{0.35f, 0.39f, 6.55f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, 0.35f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.22f, 0.11f, 0.18f});

    m.st = fConc;
    m.X = X0 * mTrans(vec3{1.44f, 0.645f, 6.06f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, -0.28f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.36f, 0.58f, 0.30f});

    m.st = fRebar;
    m.X = X0;
    m.tube(std::vector<vec3>{
        vec3{0.72f, 0.40f, 6.14f}, vec3{0.75f, 0.72f, 6.16f}, vec3{0.66f, 0.84f, 6.26f}
    }, 0.022f, 6);
    m.tube(std::vector<vec3>{
        vec3{0.86f, 0.35f, 5.86f}, vec3{0.88f, 0.58f, 5.82f}, vec3{0.98f, 0.66f, 5.70f}
    }, 0.020f, 6);
    m.tube(std::vector<vec3>{
        vec3{-0.30f, 0.42f, 5.44f}, vec3{-0.35f, 0.62f, 5.36f}, vec3{-0.28f, 0.70f, 5.28f}
    }, 0.020f, 6);
    m.tube(std::vector<vec3>{
        vec3{0.55f, 0.43f, 6.62f}, vec3{0.52f, 0.60f, 6.72f}, vec3{0.60f, 0.64f, 6.82f}
    }, 0.018f, 6);

    m.st = fConcD;
    m.box(vec3{-0.75f, 0.31f, 5.19f}, vec3{0.04f, 0.13f, 0.014f});
    m.box(vec3{-1.32f, 0.30f, 6.79f}, vec3{0.04f, 0.12f, 0.014f});
    m.st = fMoss;
    m.box(vec3{-1.2f, 0.27f, 5.195f}, vec3{0.55f, 0.06f, 0.014f});

    m.st = fConcL;
    m.X = X0 * mTrans(vec3{1.58f, 0.11f, 6.92f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.5f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.30f, 0.11f, 0.24f});
    m.X = X0 * mTrans(vec3{-1.45f, 0.09f, 5.42f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, -0.4f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.26f, 0.09f, 0.34f});
    m.X = X0 * mTrans(vec3{0.32f, 0.08f, 7.32f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.9f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.22f, 0.08f, 0.28f});
    m.st = fConcD;
    m.X = X0 * mTrans(vec3{-0.95f, 0.10f, 7.30f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, -0.2f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.24f, 0.10f, 0.20f});

    m.X = X0;
}
static void dsBurntPine(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsBurntPine>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);

    const Finish fChar  = S(0x1B1917, M_WOOD, 0.93f, 0.0f, 0.0f);
    const Finish fChar2 = S(0x121110, M_WOOD, 0.96f, 0.0f, 0.0f);
    const Finish fAshD  = S(0x514D47, M_WOOD, 0.94f, 0.0f, 0.0f);
    const Finish fAsh   = S(0x76716A, M_WOOD, 0.97f, 0.0f, 0.0f);

    const int NR = 22;
    const float ys[NR] = {
        0.00f, 0.05f, 0.12f, 0.22f, 0.36f, 0.58f,
        0.88f, 1.22f, 1.60f, 2.00f, 2.42f, 2.86f,
        3.30f, 3.74f, 4.17f, 4.60f, 5.02f, 5.42f,
        5.79f, 6.13f, 6.40f, 6.56f
    };
    const float rs[NR] = {
        0.170f, 0.176f, 0.181f, 0.178f, 0.172f, 0.168f,
        0.164f, 0.159f, 0.154f, 0.148f, 0.142f, 0.136f,
        0.130f, 0.124f, 0.118f, 0.111f, 0.104f, 0.097f,
        0.089f, 0.079f, 0.064f, 0.049f
    };

    auto rprof = [&](float y) -> float {
        if (y <= ys[0]) return rs[0];
        for (int i = 0; i < NR - 1; ++i) {
            if (y <= ys[i + 1]) {
                const float t = (y - ys[i]) / (ys[i + 1] - ys[i]);
                return rs[i] + (rs[i + 1] - rs[i]) * t;
            }
        }
        return rs[NR - 1];
    };

    const float ph1 = r.r(0.0f, TAU);
    const float ph2 = r.r(0.0f, TAU);
    const float ph3 = r.r(0.0f, TAU);
    const float ph4 = r.r(0.0f, TAU);

    auto ctr = [&](float y) -> vec3 {
        const float s = clampf(y / 0.55f, 0.0f, 1.0f);
        const float q = y / 6.55f;
        const float x = (0.115f * std::sin(y * 0.82f + 0.35f) - 0.115f * std::sin(0.35f)
                       + 0.038f * std::sin(y * 2.05f + 0.80f) * q * q) * s;
        const float z = (0.085f * std::sin(y * 0.66f + 1.55f) - 0.085f * std::sin(1.55f)
                       + 0.030f * std::sin(y * 1.80f + 0.20f) * q * q) * s;
        return vec3{x, y, z};
    };

    const int NA = 30;
    vec3 G[NR][NA];
    auto barkP = [&](int i, int j) -> vec3 {
        const float y = ys[i];
        const float th = TAU * (float)j / (float)NA;
        const float base = rprof(y);
        const float fade = clampf(y / 0.22f, 0.0f, 1.0f);
        const float warp = 0.55f * std::sin(y * 1.55f + ph1)
                         + 0.25f * std::sin(y * 3.15f + ph2);
        float crack = clampf((std::cos(6.0f * th + warp) - 0.55f) / 0.45f, 0.0f, 1.0f);
        crack = crack * crack * (3.0f - 2.0f * crack);
        const float ridge = 0.5f + 0.5f * std::sin(3.0f * th + y * 1.15f + ph3);
        const float fine = 0.5f + 0.5f * std::sin(10.0f * th + y * 3.60f + ph4);
        const float wob = 0.022f * std::sin(2.0f * th + y * 0.75f + ph2)
                        + 0.012f * std::sin(5.0f * th - y * 1.85f + ph1);
        float rad = base + base * (-0.145f * crack + 0.055f * ridge + 0.020f * fine + wob) * fade;
        rad = std::max(base * 0.72f, rad);
        float dy = 0.0f;
        if (i > 0) {
            dy = 0.018f * std::sin(4.0f * th + y * 1.30f + ph4)
               + 0.008f * std::sin(9.0f * th - y * 2.10f + ph2);
            if (i == NR - 1) dy += 0.034f * (0.5f + 0.5f * std::sin(3.0f * th + 0.50f));
        }
        const float thw = th + 0.045f * std::sin(2.0f * th + y * 0.90f + ph2) * fade;
        const vec3 c = ctr(y);
        return vec3{c.x + std::cos(thw) * rad, y + dy, c.z + std::sin(thw) * rad};
    };

    for (int i = 0; i < NR; ++i) {
        for (int j = 0; j < NA; ++j) {
            G[i][j] = barkP(i, j);
        }
    }
    m.st = fChar;
    for (int i = 0; i < NR - 1; ++i) {
        for (int j = 0; j < NA; ++j) {
            const int j2 = (j + 1) % NA;
            m.quad(G[i][j], G[i + 1][j], G[i + 1][j2], G[i][j2]);
        }
    }

    for (int k = 0; k < 8; ++k) {
        const float ang = (float)k * (TAU / 8.0f) + 0.36f + r.r(-0.16f, 0.16f);
        const float dx = std::cos(ang);
        const float dz = std::sin(ang);
        const float sx = -dz;
        const float sz = dx;
        const float rr = r.r(0.042f, 0.060f);
        const float rl = r.r(0.48f, 0.86f);
        const float wig = r.r(-0.10f, 0.10f);
        const vec3 b0 = ctr(0.18f);
        const vec3 b1 = ctr(0.11f);
        const vec3 p0{b0.x, 0.18f, b0.z};
        const vec3 p1{b1.x + dx * 0.15f, 0.115f, b1.z + dz * 0.15f};
        const vec3 p2{b1.x + dx * (rl * 0.40f) + sx * wig * 0.45f, rr + 0.020f,
                      b1.z + dz * (rl * 0.40f) + sz * wig * 0.45f};
        const vec3 p3{b1.x + dx * (rl * 0.69f) + sx * wig * 0.85f, rr * 0.995f,
                      b1.z + dz * (rl * 0.69f) + sz * wig * 0.85f};
        const vec3 p4{b1.x + dx * (rl - 0.10f) + sx * wig, rr * 0.94f,
                      b1.z + dz * (rl - 0.10f) + sz * wig};
        std::vector<vec3> pts;
        pts.push_back(p0);
        pts.push_back(p1);
        pts.push_back(p2);
        pts.push_back(p3);
        pts.push_back(p4);
        m.st = fChar;
        m.tube(pts, rr, 7);
        const vec3 p5{b1.x + dx * rl + sx * wig * 1.05f, 0.010f,
                      b1.z + dz * rl + sz * wig * 1.05f};
        m.st = fAshD;
        m.cyl(p4, p5, rr * 0.75f, 0.016f, 7, true);
    }

    const int NB = 6;
    for (int i = 0; i < 25; ++i) {
        const float u = (float)i / 24.0f;
        const float y0 = clampf(2.26f + u * 3.76f + r.r(-0.10f, 0.10f), 2.18f, 6.08f);
        const vec3 c0 = ctr(y0);
        const float ang = (float)i * 2.3999632f + 0.55f + r.r(-0.28f, 0.28f);
        const float dx = std::cos(ang);
        const float dz = std::sin(ang);
        const float sx = -dz;
        const float sz = dx;
        const float R0 = rprof(y0);
        const float bl = r.r(0.52f, 1.12f) * (1.0f - 0.18f * u);
        const float droop = r.r(0.24f, 0.54f) * (0.92f + 0.16f * bl);
        const float lift = r.r(0.015f, 0.055f);
        const float sideBend = r.r(-0.22f, 0.22f);
        const float rb = r.r(0.015f, 0.027f) * (1.0f - 0.16f * u);
        std::vector<vec3> pts;
        pts.reserve(NB);
        for (int k = 0; k < NB; ++k) {
            const float t = (float)k / (float)(NB - 1);
            const float rad = (k == 0) ? 0.0f : (R0 * 0.35f + bl * t);
            const float lat = sideBend * std::sin(t * PI * 0.85f);
            const float yy = y0 + lift * std::sin(t * PI) - droop * t * t;
            pts.push_back(vec3{c0.x + dx * rad + sx * lat, yy, c0.z + dz * rad + sz * lat});
        }
        m.st = (i % 7 == 4) ? fAshD : fChar2;
        m.tube(pts, rb, 6);
    }

    {
        const vec3 ca = ctr(6.30f);
        const vec3 cb = ctr(6.66f);
        m.st = fAsh;
        m.cyl(ca, cb, 0.058f, 0.036f, 10, true);
    }

    for (int k = 0; k < 12; ++k) {
        const bool outer = (k < 9);
        const float ang = outer
            ? ((float)k * (TAU / 9.0f) + 0.42f + r.r(-0.14f, 0.14f))
            : ((float)(k - 9) * 2.15f + 0.95f + r.r(-0.35f, 0.35f));
        const float off = outer ? r.r(0.020f, 0.034f) : r.r(0.005f, 0.016f);
        const float yb = outer ? r.r(6.38f, 6.47f) : r.r(6.42f, 6.50f);
        const vec3 cbase = ctr(yb);
        const float dx = std::cos(ang);
        const float dz = std::sin(ang);
        const vec3 base{cbase.x + dx * off, yb, cbase.z + dz * off};
        float tipY = outer ? (6.63f + r.r(0.0f, 0.27f)) : (6.76f + r.r(0.0f, 0.20f));
        if (k == 0) tipY = 6.985f;
        if (k == 9) tipY = 6.955f;
        if (k == 4) tipY = 6.920f;
        const float lean = outer ? r.r(0.018f, 0.080f) : r.r(0.008f, 0.045f);
        const float toff = r.r(-0.045f, 0.045f);
        const vec3 ct = ctr(tipY);
        const vec3 tip{ct.x + dx * (off + lean) - dz * toff, tipY,
                       ct.z + dz * (off + lean) + dx * toff};
        const float rb = outer ? r.r(0.019f, 0.031f) : r.r(0.014f, 0.022f);
        if (outer) m.st = (k == 2 || k == 6) ? fAshD : fChar2;
        else m.st = fAsh;
        m.cyl(base, tip, rb, 0.0f, 5, true);
    }

    m.X = X0;
}

static void dsJunkRoom(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsJunkRoom>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;

    // verbogenes Metallbettgestell
    m.X = X0 * mTrans(vec3{-0.22f, 0.f, 0.05f}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, -0.10f));
    m.st = S(0x55606B, M_METAL, 0.58f, 0.f, 0.65f);
    {
        std::vector<vec3> a = { vec3{-0.90f,0.100f,-0.40f}, vec3{-0.45f,0.102f,-0.40f}, vec3{0.00f,0.112f,-0.40f}, vec3{0.45f,0.102f,-0.40f}, vec3{0.90f,0.100f,-0.40f} };
        m.tube(a, 0.022f, 8);
        std::vector<vec3> b = { vec3{-0.90f,0.100f,0.40f}, vec3{-0.45f,0.108f,0.40f}, vec3{0.05f,0.098f,0.40f}, vec3{0.50f,0.106f,0.40f}, vec3{0.90f,0.100f,0.40f} };
        m.tube(b, 0.022f, 8);
    }
    for (int i = 0; i < 4; ++i) {
        float sx = (i & 1) ? 1.f : -1.f;
        float sz = (i & 2) ? 1.f : -1.f;
        float dx = r.r(-0.03f, 0.03f), dz = r.r(-0.03f, 0.03f);
        std::vector<vec3> leg = { vec3{sx*0.90f, 0.100f, sz*0.40f}, vec3{sx*0.90f + dx, 0.05f, sz*0.40f + dz}, vec3{sx*0.90f + dx, 0.0f, sz*0.40f + dz} };
        m.tube(leg, 0.018f, 6);
    }
    for (int s = -1; s <= 1; s += 2) {
        std::vector<vec3> hp = { vec3{-0.90f, 0.10f, s*0.40f}, vec3{-0.915f, 0.36f, s*0.40f}, vec3{-0.90f, 0.62f, s*0.40f} };
        m.tube(hp, 0.018f, 6);
        std::vector<vec3> fp = { vec3{0.90f, 0.10f, s*0.40f}, vec3{0.91f, 0.26f, s*0.40f}, vec3{0.90f, 0.42f, s*0.40f} };
        m.tube(fp, 0.018f, 6);
    }
    {
        std::vector<vec3> ht = { vec3{-0.90f,0.62f,-0.40f}, vec3{-0.93f,0.655f,-0.12f}, vec3{-0.905f,0.60f,0.14f}, vec3{-0.90f,0.62f,0.40f} };
        m.tube(ht, 0.018f, 6);
        std::vector<vec3> hm = { vec3{-0.90f,0.40f,-0.40f}, vec3{-0.912f,0.415f,0.0f}, vec3{-0.90f,0.40f,0.40f} };
        m.tube(hm, 0.014f, 6);
        std::vector<vec3> ft = { vec3{0.90f,0.42f,-0.40f}, vec3{0.945f,0.455f,0.0f}, vec3{0.90f,0.42f,0.40f} };
        m.tube(ft, 0.016f, 6);
    }
    m.st = S(0x4A545E, M_METAL, 0.60f, 0.f, 0.60f);
    for (int s = -1; s <= 1; s += 2) {
        std::vector<vec3> cb = { vec3{s*0.30f, 0.090f, -0.39f}, vec3{s*0.30f, 0.085f, 0.0f}, vec3{s*0.30f, 0.090f, 0.39f} };
        m.tube(cb, 0.012f, 6);
    }
    m.st = S(0x6E7882, M_METAL, 0.55f, 0.f, 0.75f);
    for (int i = 0; i < 4; ++i) {
        float sx = (i & 1) ? 1.f : -1.f;
        float sz = (i & 2) ? 1.f : -1.f;
        m.cyl(vec3{sx*0.85f, 0.118f, sz*0.40f}, vec3{sx*0.85f, 0.128f, sz*0.40f}, 0.007f, 0.007f, 6, true);
    }
    m.st = S(0x8A8F94, M_METAL, 0.50f, 0.f, 0.90f);
    for (int i = 0; i < 10; ++i) {
        if (i == 5) continue;
        float x = -0.75f + 0.16f * i;
        float sag = r.r(0.012f, 0.030f);
        float jx = r.r(-0.015f, 0.015f);
        std::vector<vec3> sp = { vec3{x, 0.100f, -0.39f}, vec3{x + jx, 0.100f - sag, 0.0f}, vec3{x, 0.100f, 0.39f} };
        m.tube(sp, 0.006f, 5);
    }
    m.X = X0;
    m.st = S(0x8A8F94, M_METAL, 0.52f, 0.f, 0.90f);
    {
        std::vector<vec3> bs = { vec3{-0.47f,0.006f,0.53f}, vec3{-0.42f,0.006f,0.585f}, vec3{-0.38f,0.006f,0.55f}, vec3{-0.355f,0.006f,0.60f} };
        m.tube(bs, 0.006f, 5);
    }

    // umgekippte Palette an der Rueckwand
    m.X = X0 * mTrans(vec3{0.55f, 0.4015f, -0.702f}) * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, -0.33f));
    m.st = S(0x8A6A45, M_WOOD, 0.85f);
    for (int i = -1; i <= 1; ++i) m.box(vec3{i * 0.45f, 0.f, 0.f}, vec3{0.05f, 0.40f, 0.05f});
    m.st = S(0x7A5C3C, M_WOOD, 0.88f);
    for (int i = -1; i <= 1; ++i) m.box(vec3{0.f, i * 0.35f, -0.061f}, vec3{0.50f, 0.05f, 0.011f});
    for (int i = 0; i < 5; ++i) {
        float y = -0.35f + 0.175f * i;
        m.st = S(r.chance(0.5f) ? 0x94744C : 0x8C6E48, M_WOOD, 0.82f);
        if (i == 3) {
            m.roundBox(vec3{-0.30f, y, 0.061f}, vec3{0.20f, 0.05f, 0.011f}, 0.004f);
            m.X = X0 * mTrans(vec3{0.55f, 0.4015f, -0.702f}) * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, -0.33f)) * mTrans(vec3{0.275f, y, 0.061f}) * mQuat(qaxis(vec3{0.f, 0.f, 1.f}, 0.05f));
            m.roundBox(vec3{0.f, 0.f, 0.f}, vec3{0.225f, 0.05f, 0.011f}, 0.004f);
            m.X = X0 * mTrans(vec3{0.55f, 0.4015f, -0.702f}) * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, -0.33f));
        } else {
            m.roundBox(vec3{0.f, y, 0.061f}, vec3{0.50f, 0.05f, 0.011f}, 0.004f);
        }
    }
    m.st = S(0x6A6A6A, M_METAL, 0.55f, 0.f, 0.80f);
    for (int i = 0; i < 4; ++i) {
        float x = (i & 1) ? 0.45f : -0.45f;
        float y = (i & 2) ? 0.35f : -0.35f;
        m.cyl(vec3{x, y, 0.069f}, vec3{x, y, 0.076f}, 0.007f, 0.007f, 6, true);
    }

    // abgefallene Putzplatten
    m.X = X0 * mTrans(vec3{-0.85f, 0.015f, -0.62f}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, 0.30f));
    m.st = S(0xD6D0C2, M_STONE, 0.90f);
    m.roundBox(vec3{0.f, 0.f, 0.f}, vec3{0.22f, 0.015f, 0.16f}, 0.006f);
    m.X = X0 * mTrans(vec3{-0.45f, 0.014f, -0.72f}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, -0.20f));
    m.st = S(0xD2CCBE, M_STONE, 0.90f);
    m.roundBox(vec3{0.f, 0.f, 0.f}, vec3{0.20f, 0.014f, 0.15f}, 0.006f);
    m.X = X0 * mTrans(vec3{-0.42f, 0.040f, -0.70f}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, 0.50f));
    m.st = S(0xCEC8BA, M_STONE, 0.90f);
    m.box(vec3{0.f, 0.f, 0.f}, vec3{0.15f, 0.012f, 0.12f});
    m.X = X0 * mTrans(vec3{-1.00f, 0.016f, 0.72f}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, 0.15f));
    m.st = S(0xD6D0C2, M_STONE, 0.90f);
    m.roundBox(vec3{0.f, 0.f, 0.f}, vec3{0.18f, 0.016f, 0.14f}, 0.006f);
    m.X = X0 * mTrans(vec3{0.25f, 0.015f, 0.71f}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, -0.30f));
    m.st = S(0xD0CABC, M_STONE, 0.90f);
    m.box(vec3{0.f, 0.f, 0.f}, vec3{0.20f, 0.015f, 0.12f});
    m.X = X0 * mTrans(vec3{-1.125f, 0.198f, -0.55f}) * mQuat(qaxis(vec3{0.f, 0.f, 1.f}, 0.28f));
    m.st = S(0xCFC8B8, M_STONE, 0.90f);
    m.box(vec3{0.f, 0.f, 0.f}, vec3{0.02f, 0.20f, 0.16f});
    m.X = X0 * mTrans(vec3{-0.25f, 0.199f, -0.831f}) * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, -0.25f));
    m.st = S(0xCAC4B4, M_STONE, 0.90f);
    m.box(vec3{0.f, 0.f, 0.f}, vec3{0.16f, 0.20f, 0.02f});
    m.st = S(0xC9C2B2, M_STONE, 0.92f);
    {
        vec3 cp[6] = { vec3{-0.60f,0.f,-0.42f}, vec3{-0.15f,0.f,-0.60f}, vec3{-1.05f,0.f,-0.35f}, vec3{-0.08f,0.f,-0.55f}, vec3{-0.72f,0.f,0.60f}, vec3{0.50f,0.f,0.45f} };
        vec3 ch[6] = { vec3{0.04f,0.015f,0.025f}, vec3{0.06f,0.018f,0.05f}, vec3{0.05f,0.014f,0.04f}, vec3{0.05f,0.016f,0.05f}, vec3{0.045f,0.015f,0.04f}, vec3{0.05f,0.017f,0.04f} };
        for (int i = 0; i < 6; ++i) {
            m.X = X0 * mTrans(vec3{cp[i].x, ch[i].y, cp[i].z}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, r.r(0.f, TAU)));
            m.box(vec3{0.f, 0.f, 0.f}, ch[i]);
        }
    }

    // Dosen
    auto can = [&](vec3 p, float yaw, bool lying, float h, float rad, int col) {
        m.X = X0 * mTrans(p) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, yaw));
        if (lying) m.X = m.X * mTrans(vec3{0.f, rad, 0.f}) * mQuat(qaxis(vec3{0.f, 0.f, 1.f}, PI * 0.5f));
        m.st = S(col, M_METAL, 0.52f, 0.f, 0.85f);
        m.cyl(vec3{0.f, 0.f, 0.f}, vec3{0.f, h, 0.f}, rad, rad, 10, true);
        m.st = S(0x9A9A96, M_METAL, 0.48f, 0.f, 0.90f);
        m.cyl(vec3{0.f, h - 0.008f, 0.f}, vec3{0.f, h + 0.002f, 0.f}, rad * 1.05f, rad * 1.05f, 10, true);
    };
    can(vec3{-0.35f, 0.f, 0.78f}, 0.4f, false, 0.115f, 0.033f, 0x9A3B32);
    can(vec3{-0.15f, 0.f, 0.72f}, 0.3f, true, 0.115f, 0.033f, 0x3F5A72);
    can(vec3{0.55f, 0.f, 0.78f}, 1.1f, false, 0.115f, 0.033f, 0x4F6B4A);
    can(vec3{0.65f, 0.f, 0.72f}, -0.5f, true, 0.115f, 0.033f, 0x8C8A84);
    can(vec3{-0.68f, 0.f, 0.80f}, 0.2f, true, 0.050f, 0.045f, 0x9A3B32);
    can(vec3{0.15f, 0.f, -0.45f}, 0.8f, false, 0.115f, 0.033f, 0x4F6B4A);
    can(vec3{0.85f, 0.f, -0.35f}, 1.4f, true, 0.115f, 0.033f, 0x3F5A72);
    can(vec3{0.30f, 0.f, 0.48f}, 0.6f, false, 0.115f, 0.033f, 0x9A8A3A);

    // Kabel
    m.X = X0;
    m.st = S(0x1E1E20, M_RUBBER, 0.85f);
    {
        std::vector<vec3> c1 = { vec3{-1.15f,0.012f,-0.55f}, vec3{-0.95f,0.012f,-0.42f}, vec3{-0.75f,0.012f,-0.15f}, vec3{-0.55f,0.012f,0.10f}, vec3{-0.35f,0.012f,0.35f}, vec3{-0.20f,0.012f,0.55f}, vec3{-0.05f,0.012f,0.72f}, vec3{0.05f,0.012f,0.85f} };
        m.tube(c1, 0.012f, 6);
    }
    m.st = S(0x2A2A2E, M_RUBBER, 0.88f);
    {
        std::vector<vec3> c2;
        for (int i = 0; i < 10; ++i) {
            float a = 0.62f * i;
            float rr = 0.05f + 0.007f * i;
            c2.push_back(vec3{-0.55f + cosf(a) * rr, 0.012f, 0.68f + sinf(a) * rr});
        }
        m.tube(c2, 0.012f, 6);
    }
    m.st = S(0x26262A, M_RUBBER, 0.86f);
    {
        std::vector<vec3> c3 = { vec3{0.00f,0.012f,0.62f}, vec3{0.02f,0.070f,0.54f}, vec3{0.039f,0.125f,0.478f}, vec3{0.06f,0.070f,0.42f}, vec3{0.08f,0.012f,0.34f} };
        m.tube(c3, 0.012f, 6);
    }

    // Stuhl mit gebrochenem Bein
    m.X = X0 * mTrans(vec3{0.92f, 0.f, 0.58f}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, 0.5f));
    m.st = S(0x5E4630, M_WOOD, 0.80f);
    m.roundBox(vec3{0.f, 0.45f, 0.f}, vec3{0.20f, 0.02f, 0.20f}, 0.008f);
    for (int i = 0; i < 4; ++i) {
        float sx = (i & 1) ? 1.f : -1.f;
        float sz = (i & 2) ? 1.f : -1.f;
        if (sx > 0.f && sz > 0.f) m.box(vec3{0.17f, 0.285f, 0.17f}, vec3{0.018f, 0.145f, 0.018f});
        else m.box(vec3{sx * 0.17f, 0.215f, sz * 0.17f}, vec3{0.018f, 0.215f, 0.018f});
    }
    m.st = S(0x58422C, M_WOOD, 0.82f);
    for (int s = -1; s <= 1; s += 2) m.box(vec3{s * 0.17f, 0.64f, -0.17f}, vec3{0.018f, 0.21f, 0.018f});
    m.box(vec3{0.f, 0.62f, -0.17f}, vec3{0.17f, 0.035f, 0.012f});
    m.box(vec3{0.f, 0.78f, -0.17f}, vec3{0.17f, 0.035f, 0.012f});
    m.st = S(0x523E2A, M_WOOD, 0.84f);
    for (int s = -1; s <= 1; s += 2) {
        m.box(vec3{s * 0.17f, 0.15f, 0.f}, vec3{0.012f, 0.012f, 0.17f});
        m.box(vec3{0.f, 0.15f, s * 0.17f}, vec3{0.17f, 0.012f, 0.012f});
    }
    m.X = X0 * mTrans(vec3{1.10f, 0.018f, 0.82f}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, 1.1f));
    m.st = S(0x5E4630, M_WOOD, 0.80f);
    m.box(vec3{0.f, 0.f, 0.f}, vec3{0.018f, 0.018f, 0.07f});

    m.X = X0;
}

static void dsBurntTank(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsBurntTank>(m, uint32_t(seed))) return;
  Rng r(seed);
  const mat4 X0 = m.X;
  const float z0 = -0.15f;
  const vec3 pv{0.0f, 0.0f, -1.30f};
  const mat4 XB = X0 * mTrans(pv) * mQuat(qaxis(vec3{1, 0, 0}, 0.028f)) * mTrans(vec3{-pv.x, -pv.y, -pv.z});

  m.X = XB;
  m.st = S(0x2f2a25, M_METAL, 0.88f, 0.0f, 0.25f);
  m.roundBox(vec3{-0.32f, 0.61f, z0}, vec3{2.78f, 0.19f, 0.90f}, 0.06f);
  m.st = S(0x4b4032, M_CARPAINT, 0.80f, 0.0f, 0.20f);
  m.roundBox(vec3{-0.575f, 0.94f, z0}, vec3{2.525f, 0.14f, 0.88f}, 0.045f);

  m.st = S(0x3d372b, M_CARPAINT, 0.82f, 0.0f, 0.18f);
  const mat4 XG = XB * mTrans(vec3{2.225f, 0.92f, z0}) * mQuat(qaxis(vec3{0, 0, 1}, -0.527f));
  m.X = XG;
  m.roundBox(vec3{0, 0, 0}, vec3{0.32f, 0.055f, 0.885f}, 0.03f);
  m.st = S(0x6e4026, M_METAL, 0.88f, 0.0f, 0.15f);
  m.ball(vec3{0.08f, 0.056f, 0.40f}, vec3{0.15f, 0.012f, 0.20f}, 8, 4);
  m.st = S(0x0c0b0a, M_METAL, 0.94f, 0.0f, 0.0f);
  m.ball(vec3{-0.02f, 0.045f, -0.42f}, vec3{0.17f, 0.06f, 0.20f}, 12, 6);
  m.ball(vec3{-0.16f, 0.058f, -0.44f}, vec3{0.10f, 0.02f, 0.16f}, 8, 4);
  m.st = S(0x2a221c, M_METAL, 0.80f, 0.0f, 0.35f);
  for (int i = 0; i < 5; i++) {
    float a = TAU * i / 5.0f + 0.4f;
    float ca = cos(a), sa = sin(a);
    vec3 b1{-0.02f + 0.11f * ca - 0.035f * sa, 0.035f, -0.42f + 0.14f * sa + 0.035f * ca};
    vec3 b2{-0.02f + 0.11f * ca + 0.035f * sa, 0.035f, -0.42f + 0.14f * sa - 0.035f * ca};
    float v = 0.06f + r.r(0.0f, 0.07f);
    vec3 t1{-0.02f + 0.27f * ca - 0.012f * sa, v, -0.42f + 0.32f * sa + 0.012f * ca};
    vec3 t2{-0.02f + 0.27f * ca + 0.012f * sa, v, -0.42f + 0.32f * sa - 0.012f * ca};
    m.quad(b1, b2, t2, t1);
    m.quad(t1, t2, b2, b1);
  }
  m.st = S(0x2d2822, M_METAL, 0.82f, 0.0f, 0.35f);
  m.box(vec3{0.10f, 0.10f, -0.47f}, vec3{0.06f, 0.05f, 0.04f});
  m.box(vec3{0.10f, 0.10f, 0.37f}, vec3{0.05f, 0.05f, 0.04f});

  m.X = XB;
  m.st = S(0x3a3329, M_METAL, 0.84f, 0.0f, 0.28f);
  m.roundBox(vec3{2.48f, 0.605f, z0}, vec3{0.04f, 0.195f, 0.875f}, 0.03f);
  m.st = S(0x4e4234, M_METAL, 0.74f, 0.0f, 0.45f);
  m.cyl(vec3{2.36f, 1.02f, -0.62f}, vec3{2.50f, 1.02f, -0.62f}, 0.08f, 0.08f, 12, true);
  m.cyl(vec3{2.36f, 1.01f, 0.22f}, vec3{2.47f, 0.88f, 0.27f}, 0.075f, 0.075f, 12, true);
  m.st = S(0x12171a, M_PLAIN, 0.20f, 0.0f, 0.0f);
  m.cyl(vec3{2.495f, 1.02f, -0.62f}, vec3{2.508f, 1.02f, -0.62f}, 0.062f, 0.062f, 12, true);

  m.st = S(0x3b342b, M_METAL, 0.85f, 0.0f, 0.25f);
  m.box(vec3{-0.42f, 0.895f, -1.29f}, vec3{2.58f, 0.025f, 0.255f});
  m.box(vec3{-0.42f, 0.895f, 0.985f}, vec3{2.58f, 0.025f, 0.255f});
  m.X = XB * mTrans(vec3{2.38f, 0.885f, -1.29f}) * mQuat(qaxis(vec3{0, 0, 1}, -0.16f));
  m.box(vec3{0, 0, 0}, vec3{0.29f, 0.02f, 0.25f});
  m.X = XB * mTrans(vec3{2.22f, 0.875f, 0.985f}) * mQuat(qaxis(vec3{0, 0, 1}, -0.35f));
  m.box(vec3{0, 0, 0}, vec3{0.12f, 0.02f, 0.23f});
  m.X = XB;
  m.st = S(0x2f2a24, M_METAL, 0.86f, 0.0f, 0.30f);
  for (int i = 0; i < 6; i++) {
    float x = -2.6f + 0.8f * i;
    m.X = XB * mTrans(vec3{x, 0.845f, -1.535f}) * mQuat(qaxis(vec3{0, 1, 0}, r.r(-0.25f, 0.25f)));
    m.box(vec3{0, 0, 0}, vec3{0.045f, 0.06f, 0.012f});
    if (r.chance(0.8f)) {
      m.X = XB * mTrans(vec3{x + 0.04f, 0.845f, 1.23f}) * mQuat(qaxis(vec3{0, 1, 0}, r.r(-0.25f, 0.25f)));
      m.box(vec3{0, 0, 0}, vec3{0.045f, 0.06f, 0.012f});
    }
  }
  m.st = S(0x342e27, M_METAL, 0.88f, 0.0f, 0.22f);
  m.X = XB * mTrans(vec3{-1.25f, 0.80f, -1.535f}) * mQuat(qaxis(vec3{0, 1, 0}, 0.10f));
  m.box(vec3{0, 0, 0}, vec3{0.16f, 0.11f, 0.013f});
  m.X = XB * mTrans(vec3{0.95f, 0.79f, -1.535f}) * mQuat(qaxis(vec3{0, 1, 0}, -0.08f));
  m.box(vec3{0, 0, 0}, vec3{0.14f, 0.10f, 0.013f});
  m.X = XB * mTrans(vec3{-0.55f, 0.79f, 1.23f}) * mQuat(qaxis(vec3{0, 1, 0}, 0.12f));
  m.box(vec3{0, 0, 0}, vec3{0.15f, 0.10f, 0.012f});
  m.X = XB;

  m.st = S(0x7a4a2c, M_METAL, 0.88f, 0.0f, 0.15f);
  m.ball(vec3{1.55f, 0.62f, 0.748f}, vec3{0.38f, 0.12f, 0.02f}, 8, 4);
  m.ball(vec3{-2.25f, 0.93f, 0.732f}, vec3{0.35f, 0.09f, 0.016f}, 8, 4);
  m.ball(vec3{-2.35f, 0.93f, -1.032f}, vec3{0.30f, 0.08f, 0.016f}, 8, 4);
  m.st = S(0x2c2620, M_METAL, 0.80f, 0.0f, 0.40f);
  for (int i = 0; i < 7; i++) {
    float x = -2.85f + 0.76f * i;
    m.cyl(vec3{x, 1.02f, -1.05f}, vec3{x, 1.02f, -1.01f}, 0.024f, 0.024f, 6, true);
    m.cyl(vec3{x, 1.02f, 0.71f}, vec3{x, 1.02f, 0.75f}, 0.024f, 0.024f, 6, true);
  }
  m.st = S(0x352e26, M_METAL, 0.80f, 0.0f, 0.40f);
  m.tube(std::vector<vec3>{vec3{-2.30f, 1.01f, -1.02f}, vec3{-2.30f, 1.01f, -1.10f}, vec3{-1.55f, 1.01f, -1.10f}, vec3{-1.55f, 1.01f, -1.02f}}, 0.018f, 6);
  m.tube(std::vector<vec3>{vec3{0.75f, 1.01f, 0.72f}, vec3{0.75f, 1.01f, 0.80f}, vec3{1.45f, 1.01f, 0.80f}, vec3{1.45f, 1.01f, 0.72f}}, 0.018f, 6);

  m.st = S(0x3e352b, M_METAL, 0.82f, 0.0f, 0.35f);
  for (int i = 0; i < 2; i++) {
    float zc = i == 0 ? -0.55f : 0.22f;
    m.cyl(vec3{-3.19f, 1.238f, zc}, vec3{-2.52f, 1.238f, zc}, 0.16f, 0.16f, 14, true);
  }
  m.st = S(0x241f1a, M_METAL, 0.84f, 0.0f, 0.30f);
  for (int i = 0; i < 2; i++) {
    float zc = i == 0 ? -0.55f : 0.22f;
    m.cyl(vec3{-3.02f, 1.238f, zc}, vec3{-2.98f, 1.238f, zc}, 0.168f, 0.168f, 14, false);
    m.cyl(vec3{-2.72f, 1.238f, zc}, vec3{-2.68f, 1.238f, zc}, 0.168f, 0.168f, 14, false);
  }
  m.st = S(0x16120f, M_METAL, 0.93f, 0.0f, 0.05f);
  m.box(vec3{-1.985f, 1.084f, -0.46f}, vec3{0.435f, 0.009f, 0.29f});
  m.box(vec3{-1.985f, 1.084f, 0.12f}, vec3{0.435f, 0.009f, 0.29f});
  m.st = S(0x2c2620, M_METAL, 0.80f, 0.0f, 0.45f);
  for (int k = 0; k < 2; k++) {
    float zc = k == 0 ? -0.46f : 0.12f;
    for (int j = 0; j < 6; j++) {
      m.X = XB * mTrans(vec3{-2.34f + 0.14f * j, 1.125f, zc}) * mQuat(qaxis(vec3{0, 0, 1}, 0.55f));
      m.box(vec3{0, 0, 0}, vec3{0.045f, 0.012f, 0.255f});
    }
  }
  m.X = XB;
  m.st = S(0x4a3f31, M_CARPAINT, 0.82f, 0.0f, 0.20f);
  m.box(vec3{-1.01f, 1.093f, 0.025f}, vec3{0.41f, 0.017f, 0.375f});
  m.st = S(0x3e362c, M_METAL, 0.84f, 0.0f, 0.30f);
  m.cyl(vec3{-0.98f, 1.11f, 0.12f}, vec3{-0.98f, 1.15f, 0.12f}, 0.21f, 0.21f, 12, true);
  m.tube(std::vector<vec3>{vec3{-1.08f, 1.155f, 0.12f}, vec3{-1.08f, 1.20f, 0.12f}, vec3{-0.88f, 1.20f, 0.12f}, vec3{-0.88f, 1.155f, 0.12f}}, 0.016f, 6);

  m.st = S(0x2a241f, M_METAL, 0.82f, 0.0f, 0.40f);
  m.cyl(vec3{-3.05f, 0.68f, -0.70f}, vec3{-3.19f, 0.68f, -0.70f}, 0.075f, 0.075f, 10, true);
  m.cyl(vec3{-3.05f, 0.68f, 0.20f}, vec3{-3.19f, 0.68f, 0.20f}, 0.075f, 0.075f, 10, true);
  m.st = S(0x0b0a09, M_METAL, 0.95f, 0.0f, 0.0f);
  m.cyl(vec3{-3.19f, 0.68f, -0.70f}, vec3{-3.197f, 0.68f, -0.70f}, 0.05f, 0.05f, 10, true);
  m.cyl(vec3{-3.19f, 0.68f, 0.20f}, vec3{-3.197f, 0.68f, 0.20f}, 0.05f, 0.05f, 10, true);
  m.st = S(0x302a24, M_METAL, 0.80f, 0.0f, 0.45f);
  for (int k = 0; k < 2; k++) {
    float zc = k == 0 ? -0.85f : 0.55f;
    m.tube(std::vector<vec3>{vec3{-3.06f, 0.55f, zc - 0.05f}, vec3{-3.17f, 0.55f, zc - 0.05f}, vec3{-3.17f, 0.55f, zc + 0.05f}, vec3{-3.06f, 0.55f, zc + 0.05f}}, 0.024f, 6);
  }
  m.st = S(0x3d342a, M_METAL, 0.84f, 0.0f, 0.45f);
  for (int i = 0; i < 3; i++) {
    float zc = -0.50f + 0.40f * i;
    m.box(vec3{2.545f, 0.60f, zc}, vec3{0.045f, 0.095f, 0.18f});
  }
  m.st = S(0x302a24, M_METAL, 0.80f, 0.0f, 0.45f);
  for (int k = 0; k < 2; k++) {
    float zc = k == 0 ? -0.85f : 0.62f;
    m.tube(std::vector<vec3>{vec3{2.50f, 0.49f, zc - 0.05f}, vec3{2.62f, 0.49f, zc - 0.05f}, vec3{2.62f, 0.49f, zc + 0.05f}, vec3{2.50f, 0.49f, zc + 0.05f}}, 0.024f, 6);
  }

  const float wx[8] = {-2.75f, -1.97f, -1.19f, -0.41f, 0.37f, 1.15f, 1.93f, 2.70f};
  for (int side = -1; side <= 1; side += 2) {
    float zc = side < 0 ? -1.30f : 0.98f;
    m.st = S(0x292521, M_RUBBER, 0.90f, 0.0f, 0.05f);
    for (int i = 0; i < 8; i++) m.cyl(vec3{wx[i], 0.44f, zc - 0.155f}, vec3{wx[i], 0.44f, zc + 0.155f}, 0.36f, 0.36f, 12, true);
    m.st = S(0x59422f, M_METAL, 0.80f, 0.0f, 0.40f);
    for (int i = 0; i < 8; i++) m.cyl(vec3{wx[i], 0.44f, zc - 0.172f}, vec3{wx[i], 0.44f, zc + 0.172f}, 0.145f, 0.145f, 8, true);
    m.st = S(0x3a3028, M_METAL, 0.84f, 0.0f, 0.45f);
    float zIn = side < 0 ? -1.01f : 0.71f;
    for (int i = 0; i < 8; i++) m.cyl(vec3{wx[i], 0.62f, zIn}, vec3{wx[i], 0.46f, zc - side * 0.10f}, 0.05f, 0.05f, 6, true);
  }

  m.st = S(0x352c25, M_METAL, 0.85f, 0.0f, 0.45f);
  const float rp = 0.385f, BL = 5.45f, AL = PI * rp, TL = 2.0f * BL + 2.0f * AL;
  auto loopAt = [&](float s, vec3 &p, float &a) {
    if (s < BL) { p = vec3{-2.75f + s, 0.44f - rp, -1.30f}; a = 0.0f; }
    else if (s < BL + AL) { float th = -PI * 0.5f + (s - BL) / rp; p = vec3{2.70f + rp * cos(th), 0.44f + rp * sin(th), -1.30f}; a = th + PI * 0.5f; }
    else if (s < 2.0f * BL + AL) { float t = s - (BL + AL); p = vec3{2.70f - t, 0.44f + rp, -1.30f}; a = PI; }
    else { float th = PI * 0.5f + (s - 2.0f * BL - AL) / rp; p = vec3{-2.75f + rp * cos(th), 0.44f + rp * sin(th), -1.30f}; a = th + PI * 0.5f; }
  };
  for (int i = 0; i < 52; i++) {
    vec3 p; float a;
    loopAt((i + 0.5f) * TL / 52.0f, p, a);
    m.X = XB * mTrans(p) * mQuat(qaxis(vec3{0, 0, 1}, a + r.r(-0.018f, 0.018f)));
    m.box(vec3{0, 0, 0}, vec3{0.132f, 0.031f, 0.24f});
    m.box(vec3{0.0f, -0.040f, 0.0f}, vec3{0.036f, 0.011f, 0.17f});
  }
  for (int i = 0; i < 4; i++) {
    float th = 0.35f + 0.42f * i;
    vec3 p{2.70f + rp * cos(th), 0.44f + rp * sin(th), 0.98f};
    m.X = XB * mTrans(p) * mQuat(qaxis(vec3{0, 0, 1}, th + PI * 0.5f + r.r(-0.02f, 0.02f)));
    m.box(vec3{0, 0, 0}, vec3{0.10f, 0.031f, 0.24f});
    m.box(vec3{0.0f, -0.040f, 0.0f}, vec3{0.036f, 0.011f, 0.17f});
  }

  std::vector<vec3> tp = {vec3{-2.30f, 0.032f, 1.37f}, vec3{-1.40f, 0.032f, 1.37f}, vec3{-0.50f, 0.032f, 1.37f}, vec3{0.40f, 0.032f, 1.37f}, vec3{1.30f, 0.032f, 1.37f}, vec3{2.05f, 0.032f, 1.35f}, vec3{2.60f, 0.032f, 1.28f}, vec3{2.95f, 0.032f, 1.18f}};
  float tlen = 0.0f;
  for (size_t i = 0; i + 1 < tp.size(); i++) tlen += len(tp[i + 1] - tp[i]);
  auto pathAt = [&](float s, vec3 &p, float &a) {
    float acc = 0.0f;
    for (size_t i = 0; i + 1 < tp.size(); i++) {
      vec3 d = tp[i + 1] - tp[i];
      float l = len(d);
      if (s <= acc + l || i + 2 == tp.size()) {
        float t = clampf((s - acc) / l, 0.0f, 1.0f);
        p = lerp(tp[i], tp[i + 1], t);
        a = atan2(d.z, d.x);
        return;
      }
      acc += l;
    }
  };
  m.st = S(0x392f28, M_METAL, 0.86f, 0.0f, 0.42f);
  for (int i = 0; i < 28; i++) {
    vec3 p; float a;
    pathAt((i + 0.5f) * tlen / 28.0f, p, a);
    m.X = X0 * mTrans(p) * mQuat(qaxis(vec3{0, 1, 0}, -a + r.r(-0.03f, 0.03f)));
    m.box(vec3{0, 0, 0}, vec3{0.10f, 0.032f, 0.21f});
    m.box(vec3{0.0f, 0.043f, 0.0f}, vec3{0.036f, 0.011f, 0.16f});
  }
  m.X = X0 * mTrans(vec3{3.01f, 0.032f, 1.12f}) * mQuat(qaxis(vec3{0, 1, 0}, 0.22f));
  m.box(vec3{0, 0, 0}, vec3{0.10f, 0.032f, 0.21f});
  m.box(vec3{0.0f, 0.043f, 0.0f}, vec3{0.036f, 0.011f, 0.16f});
  m.X = X0 * mTrans(vec3{0.50f, 0.135f, 1.32f}) * mQuat(qaxis(vec3{0, 1, 0}, 0.35f)) * mQuat(qaxis(vec3{1, 0, 0}, 0.18f));
  m.box(vec3{0, 0, 0}, vec3{0.10f, 0.032f, 0.21f});
  m.box(vec3{0.0f, 0.043f, 0.0f}, vec3{0.036f, 0.011f, 0.16f});

  m.X = XB;
  m.st = S(0x2f2822, M_METAL, 0.86f, 0.0f, 0.30f);
  m.cyl(vec3{0.86f, 1.06f, -0.15f}, vec3{0.86f, 1.17f, -0.15f}, 0.87f, 0.87f, 20, true);
  const mat4 XT = XB * mTrans(vec3{0.86f, 1.155f, -0.15f}) * mQuat(qaxis(vec3{0, 1, 0}, -0.35f)) * mQuat(qaxis(vec3{1, 0, 0}, -0.085f));
  m.X = XT;
  m.st = S(0x3a332a, M_METAL, 0.86f, 0.0f, 0.25f);
  m.cyl(vec3{0, 0, 0}, vec3{0, 0.12f, 0}, 1.01f, 0.99f, 20, true);
  m.st = S(0x2c2620, M_METAL, 0.78f, 0.0f, 0.40f);
  {
    std::vector<vec3> ring;
    for (int i = 0; i < 16; i++) { float a = TAU * i / 16.0f; ring.push_back(vec3{1.005f * cos(a), 0.125f, 1.005f * sin(a)}); }
    m.tube(ring, 0.017f, 5);
  }
  m.st = S(0x4c4334, M_CARPAINT, 0.80f, 0.0f, 0.20f);
  m.cyl(vec3{0, 0.12f, 0}, vec3{0, 0.36f, 0}, 0.99f, 0.86f, 20, false);
  m.st = S(0x453d30, M_CARPAINT, 0.82f, 0.0f, 0.18f);
  m.cyl(vec3{0, 0.36f, 0}, vec3{0, 0.54f, 0}, 0.86f, 0.66f, 20, false);
  m.ball(vec3{0, 0.54f, 0}, vec3{0.66f, 0.16f, 0.66f}, 18, 8);
  m.st = S(0x2f2923, M_METAL, 0.78f, 0.0f, 0.45f);
  m.roundBox(vec3{0.93f, 0.30f, 0.0f}, vec3{0.15f, 0.15f, 0.29f}, 0.05f);
  m.st = S(0x11161a, M_PLAIN, 0.20f, 0.0f, 0.0f);
  m.box(vec3{0.40f, 0.66f, 0.14f}, vec3{0.055f, 0.04f, 0.045f});
  m.box(vec3{0.40f, 0.66f, -0.14f}, vec3{0.055f, 0.04f, 0.045f});
  m.st = S(0x16120f, M_METAL, 0.90f, 0.0f, 0.10f);
  m.box(vec3{0.88f, 0.468f, 0.11f}, vec3{0.045f, 0.045f, 0.045f});
  m.st = S(0x4a3d31, M_METAL, 0.74f, 0.0f, 0.50f);
  vec3 bp[7] = {vec3{0.90f, 0.30f, 0.0f}, vec3{1.20f, 0.30f, 0.0f}, vec3{1.50f, 0.20f, 0.0f}, vec3{1.77f, 0.02f, 0.0f}, vec3{2.00f, -0.30f, 0.0f}, vec3{2.17f, -0.58f, 0.0f}, vec3{2.28f, -0.82f, 0.0f}};
  float br[7] = {0.115f, 0.108f, 0.098f, 0.088f, 0.079f, 0.073f, 0.070f};
  for (int i = 0; i < 6; i++) m.cyl(bp[i], bp[i + 1], br[i], br[i + 1], 12, false);
  vec3 sd = bp[5] - bp[4];
  m.st = S(0x332b24, M_METAL, 0.78f, 0.0f, 0.45f);
  m.cyl(bp[4] + sd * 0.25f, bp[4] + sd * 0.75f, 0.102f, 0.102f, 12, true);
  vec3 bd = bp[6] - bp[5];
  bd = bd / len(bd);
  vec3 mb0 = bp[6] - bd * 0.02f;
  vec3 mb1 = bp[6] + bd * 0.16f;
  m.st = S(0x352d26, M_METAL, 0.76f, 0.0f, 0.50f);
  m.cyl(mb0, mb1, 0.115f, 0.115f, 12, true);
  m.st = S(0x0b0a09, M_METAL, 0.95f, 0.0f, 0.0f);
  m.cyl(mb1 - bd * 0.004f, mb1 + bd * 0.010f, 0.062f, 0.062f, 12, true);

  m.st = S(0x100e0c, M_METAL, 0.93f, 0.0f, 0.0f);
  m.cyl(vec3{-0.15f, 0.65f, 0.10f}, vec3{-0.15f, 0.710f, 0.10f}, 0.27f, 0.27f, 16, true);
  m.st = S(0x3a3229, M_METAL, 0.80f, 0.0f, 0.35f);
  {
    std::vector<vec3> hr;
    for (int i = 0; i < 14; i++) { float a = TAU * i / 14.0f; hr.push_back(vec3{-0.15f + 0.295f * cos(a), 0.688f, 0.10f + 0.295f * sin(a)}); }
    m.tube(hr, 0.036f, 5);
  }
  m.st = S(0x2d2721, M_METAL, 0.82f, 0.0f, 0.40f);
  m.cyl(vec3{0.15f, 0.706f, 0.02f}, vec3{0.15f, 0.706f, 0.18f}, 0.028f, 0.028f, 8, true);
  m.st = S(0x4a3f31, M_CARPAINT, 0.82f, 0.0f, 0.20f);
  m.X = XT * mTrans(vec3{0.15f, 0.710f, 0.10f}) * mQuat(qaxis(vec3{0, 0, 1}, -0.66f)) * mTrans(vec3{-0.29f, 0.0f, 0.0f});
  m.cyl(vec3{0.0f, -0.024f, 0.0f}, vec3{0.0f, 0.024f, 0.0f}, 0.28f, 0.28f, 14, true);
  m.st = S(0x2a241f, M_METAL, 0.80f, 0.0f, 0.40f);
  m.tube(std::vector<vec3>{vec3{-0.12f, 0.01f, 0.0f}, vec3{-0.12f, 0.065f, 0.0f}, vec3{0.12f, 0.065f, 0.0f}, vec3{0.12f, 0.01f, 0.0f}}, 0.016f, 6);
  m.X = XT;
  m.st = S(0x100e0c, M_METAL, 0.93f, 0.0f, 0.0f);
  m.cyl(vec3{0.31f, 0.64f, -0.22f}, vec3{0.31f, 0.69f, -0.22f}, 0.175f, 0.175f, 14, true);
  m.st = S(0x3a3229, M_METAL, 0.80f, 0.0f, 0.35f);
  {
    std::vector<vec3> hr2;
    for (int i = 0; i < 12; i++) { float a = TAU * i / 12.0f; hr2.push_back(vec3{0.31f + 0.20f * cos(a), 0.665f, -0.22f + 0.20f * sin(a)}); }
    m.tube(hr2, 0.045f, 5);
  }

  m.st = S(0x0d0c0b, M_METAL, 0.94f, 0.0f, 0.0f);
  m.ball(vec3{0.10f, 0.28f, 0.895f}, vec3{0.21f, 0.185f, 0.075f}, 12, 6);
  m.st = S(0x2b241e, M_METAL, 0.80f, 0.0f, 0.35f);
  for (int i = 0; i < 5; i++) {
    float a = TAU * i / 5.0f + 0.35f;
    float ca = cos(a), sa = sin(a);
    float dz = 0.09f + r.r(0.0f, 0.05f);
    vec3 b1{0.10f + 0.13f * ca - 0.05f * sa, 0.28f + 0.13f * sa + 0.05f * ca, 0.94f};
    vec3 b2{0.10f + 0.13f * ca + 0.05f * sa, 0.28f + 0.13f * sa - 0.05f * ca, 0.94f};
    vec3 t1{0.10f + 0.29f * ca - 0.015f * sa, 0.28f + 0.29f * sa + 0.015f * ca, 0.94f + dz};
    vec3 t2{0.10f + 0.29f * ca + 0.015f * sa, 0.28f + 0.29f * sa - 0.015f * ca, 0.94f + dz};
    m.quad(b1, b2, t2, t1);
    m.quad(t1, t2, b2, b1);
  }
  m.st = S(0x100e0c, M_METAL, 0.93f, 0.0f, 0.0f);
  m.ball(vec3{0.08f, 0.45f, 0.78f}, vec3{0.10f, 0.11f, 0.055f}, 8, 4);
  m.st = S(0x3f3429, M_METAL, 0.84f, 0.0f, 0.45f);
  m.X = XT * mTrans(vec3{-0.925f, 0.24f, 0.0f}) * mQuat(qaxis(vec3{0, 0, 1}, -0.497f));
  m.box(vec3{0.0f, 0.0f, -0.09f}, vec3{0.035f, 0.075f, 0.08f});
  m.box(vec3{0.0f, 0.0f, 0.09f}, vec3{0.035f, 0.075f, 0.08f});
  m.X = XT;
  m.st = S(0x2e2822, M_METAL, 0.82f, 0.0f, 0.40f);
  m.tube(std::vector<vec3>{vec3{-0.22f, 0.42f, -0.74f}, vec3{-0.22f, 0.42f, -0.86f}, vec3{0.22f, 0.42f, -0.86f}, vec3{0.22f, 0.42f, -0.74f}}, 0.018f, 6);

  m.X = X0;
}

static void dsBrokenSlab(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsBrokenSlab>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;
    const int nx = 18, nz = 14;
    const float phA = r.r(0.0f, TAU), phB = r.r(0.0f, TAU), phC = r.r(0.0f, TAU), phD = r.r(0.0f, TAU);
    const float nzC = r.r(-0.22f, 0.22f), nxC = r.r(-0.28f, 0.28f);

    auto cutXP = [&](float z) {
        float c = 0.085f + 0.075f * std::fabs(std::sin(z * 9.5f + phA)) + 0.05f * std::sin(z * 23.0f + phB);
        float d = 1.0f - std::fabs(z - nzC) / 0.24f;
        if (d > 0.0f) c += 0.20f * d * d;
        return std::max(0.004f, c);
    };
    auto cutXN = [&](float z) {
        float c = 0.012f + 0.045f * std::fabs(std::sin(z * 11.0f + phC)) + 0.03f * std::sin(z * 27.0f + phD);
        return std::max(0.003f, c);
    };
    auto cutZP = [&](float x) {
        float c = 0.075f + 0.065f * std::fabs(std::sin(x * 7.5f + phD)) + 0.05f * std::sin(x * 19.0f + phA);
        float d = 1.0f - std::fabs(x - nxC) / 0.26f;
        if (d > 0.0f) c += 0.18f * d * d;
        return std::max(0.004f, c);
    };
    auto cutZN = [&](float x) {
        float c = 0.035f + 0.055f * std::fabs(std::sin(x * 8.5f + phB)) + 0.04f * std::sin(x * 21.0f + phC);
        return std::max(0.004f, c);
    };

    auto P = [&](float u, float v) -> vec2 {
        float zb = -0.65f + 1.3f * v;
        float xb = -0.9f + 1.8f * u;
        float wu = 1.0f - u, wv = 1.0f - v;
        float x = xb - (u * u * u) * cutXP(zb) + (wu * wu * wu) * cutXN(zb);
        float z = zb - (v * v * v) * cutZP(xb) + (wv * wv * wv) * cutZN(xb);
        return vec2{x, z};
    };
    auto HT = [&](float u, float v) {
        return 0.18f + 0.0055f * std::sin(u * 11.0f + phA) * std::cos(v * 9.0f + 0.5f)
                      + 0.0030f * std::sin(u * 27.0f + v * 31.0f + phB);
    };
    auto HB = [&](float u, float v) {
        return 0.0055f * std::sin(u * 13.0f + phC) * std::sin(v * 10.0f + phD)
             + 0.0032f * std::sin(u * 23.0f - v * 29.0f + phA);
    };

    const float roll = 0.21f, pitch = -0.09f;
    const float cr = std::cos(roll), sr = std::sin(roll), cp = std::cos(pitch), sp = std::sin(pitch);
    auto rotL = [&](vec3 p) -> vec3 {
        float x1 = p.x * cp - p.y * sp;
        float y1 = p.x * sp + p.y * cp;
        return vec3{x1, y1 * cr - p.z * sr, y1 * sr + p.z * cr};
    };
    float minY = 1e9f, minX = 1e9f, maxX = -1e9f, minZ = 1e9f, maxZ = -1e9f;
    for (int i = 0; i <= nx; ++i) for (int j = 0; j <= nz; ++j) {
        float u = i / (float)nx, v = j / (float)nz;
        vec2 p = P(u, v);
        for (int k = 0; k < 2; ++k) {
            vec3 w = rotL(vec3{p.x, k ? HT(u, v) : HB(u, v), p.y});
            minY = std::min(minY, w.y); minX = std::min(minX, w.x); maxX = std::max(maxX, w.x);
            minZ = std::min(minZ, w.z); maxZ = std::max(maxZ, w.z);
        }
    }
    vec3 T{-0.5f * (minX + maxX), -minY, -0.5f * (minZ + maxZ)};
    auto W = [&](vec3 p) -> vec3 { vec3 q = rotL(p); return vec3{q.x + T.x, q.y + T.y, q.z + T.z}; };

    m.X = X0 * mTrans(T) * mQuat(qaxis(vec3{1, 0, 0}, roll)) * mQuat(qaxis(vec3{0, 0, 1}, pitch));
    m.st = S(0x98948C, M_STONE, 0.90f, 0.0f, 0.0f);
    for (int i = 0; i < nx; ++i) for (int j = 0; j < nz; ++j) {
        float u0 = i / (float)nx, u1 = (i + 1) / (float)nx, v0 = j / (float)nz, v1 = (j + 1) / (float)nz;
        vec2 p00 = P(u0, v0), p01 = P(u0, v1), p11 = P(u1, v1), p10 = P(u1, v0);
        m.quad(vec3{p00.x, HT(u0, v0), p00.y}, vec3{p01.x, HT(u0, v1), p01.y},
               vec3{p11.x, HT(u1, v1), p11.y}, vec3{p10.x, HT(u1, v0), p10.y});
        m.quad(vec3{p00.x, HB(u0, v0), p00.y}, vec3{p10.x, HB(u1, v0), p10.y},
               vec3{p11.x, HB(u1, v1), p11.y}, vec3{p01.x, HB(u0, v1), p01.y});
    }

    auto bnd = [&](int side, float s, vec3 &B, vec3 &M, vec3 &Tp, vec3 &O) {
        float u, v;
        vec2 q, qi;
        if (side == 0) { u = 1.0f; v = s; q = P(1.0f, s); qi = P(0.88f, s); }
        else if (side == 1) { u = s; v = 1.0f; q = P(s, 1.0f); qi = P(s, 0.88f); }
        else if (side == 2) { u = s; v = 0.0f; q = P(s, 0.0f); qi = P(s, 0.12f); }
        else { u = 0.0f; v = s; q = P(0.0f, s); qi = P(0.12f, s); }
        vec2 d{q.x - qi.x, q.y - qi.y};
        float dl = std::sqrt(d.x * d.x + d.y * d.y);
        if (dl < 1e-5f) { d.x = 0.0f; d.y = 1.0f; dl = 1.0f; }
        d.x /= dl; d.y /= dl;
        float yb = HB(u, v), yt = HT(u, v);
        float bump = (0.010f + 0.016f * std::sin(s * 37.0f + phC)) * std::sin(PI * s);
        B = vec3{q.x, yb, q.y};
        Tp = vec3{q.x, yt, q.y};
        M = vec3{q.x + d.x * bump, 0.5f * (yb + yt), q.y + d.y * bump};
        O = vec3{d.x, 0.0f, d.y};
    };
    for (int side = 0; side < 4; ++side) {
        int nseg = (side == 0 || side == 3) ? nz : nx;
        bool fw = (side == 0 || side == 2);
        for (int k = 0; k < nseg; ++k) {
            vec3 B0, M0, T0, O0, B1, M1, T1, O1;
            bnd(side, k / (float)nseg, B0, M0, T0, O0);
            bnd(side, (k + 1) / (float)nseg, B1, M1, T1, O1);
            if (fw) { m.quad(B0, M0, M1, B1); m.quad(M0, T0, T1, M1); }
            else { m.quad(B1, M1, M0, B0); m.quad(M1, T1, T0, M0); }
        }
    }

    m.st = S(0xD8D2C5, M_STONE, 0.88f);
    auto plaster = [&](float uc, float vc, float hu, float hv, float ph) {
        const int n = 4;
        auto mapUV = [&](float s, float t) -> vec2 {
            float cu = std::max(0.02f, 0.10f + 0.14f * std::fabs(std::sin(t * 9.0f + ph)) + 0.06f * std::sin(t * 17.0f + ph * 1.6f));
            float ct = std::max(0.02f, 0.10f + 0.13f * std::fabs(std::sin(s * 8.0f + ph * 2.3f)) + 0.06f * std::sin(s * 15.0f + ph * 0.7f));
            float u = uc + hu * (2.0f * s - 1.0f) * (1.0f - 0.45f * cu);
            float v = vc + hv * (2.0f * t - 1.0f) * (1.0f - 0.45f * ct);
            return vec2{u, v};
        };
        auto pt = [&](float s, float t) -> vec3 {
            vec2 uv = mapUV(s, t);
            vec2 q = P(uv.x, uv.y);
            bool edge = (s <= 0.0001f || s >= 0.9999f || t <= 0.0001f || t >= 0.9999f);
            float y;
            if (edge) y = HB(uv.x, uv.y) + 0.006f;
            else {
                float th = 0.010f + 0.0035f * std::sin(s * 13.0f + ph) * std::cos(t * 11.0f + ph)
                         + 0.0020f * std::sin((s + t) * 23.0f + ph);
                y = HB(uv.x, uv.y) - std::max(0.004f, th);
            }
            return vec3{q.x, y, q.y};
        };
        for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) {
            float s0 = i / (float)n, s1 = (i + 1) / (float)n, t0 = j / (float)n, t1 = (j + 1) / (float)n;
            m.quad(pt(s0, t0), pt(s1, t0), pt(s1, t1), pt(s0, t1));
        }
    };
    plaster(0.30f, 0.60f, 0.19f, 0.21f, 1.3f);
    plaster(0.66f, 0.34f, 0.16f, 0.17f, 2.1f);
    plaster(0.56f, 0.76f, 0.13f, 0.12f, 0.6f);
    plaster(0.16f, 0.28f, 0.10f, 0.12f, 3.0f);

    m.st = S(0x3C3833, M_STONE, 0.95f);
    auto crack = [&](float u0, float v0, float u1, float v1, int n, float w, float ph) {
        vec2 d{u1 - u0, v1 - v0};
        float l = std::sqrt(d.x * d.x + d.y * d.y);
        if (l < 1e-5f) l = 1.0f;
        vec2 pr{-d.y / l, d.x / l};
        vec3 prevA{}, prevB{};
        for (int k = 0; k <= n; ++k) {
            float t = k / (float)n;
            float amp = std::sin(PI * t);
            float jt = 0.030f * std::sin(t * 12.0f + ph) * std::sin(t * 23.0f + ph * 1.7f) * amp;
            vec2 uv{u0 + d.x * t + pr.x * jt, v0 + d.y * t + pr.y * jt};
            float ww = w * (0.30f + 0.70f * std::sin(PI * t));
            vec2 uA{uv.x + pr.x * ww, uv.y + pr.y * ww};
            vec2 uB{uv.x - pr.x * ww, uv.y - pr.y * ww};
            vec2 qA = P(uA.x, uA.y), qB = P(uB.x, uB.y);
            vec3 A{qA.x, HT(uA.x, uA.y) + 0.003f, qA.y};
            vec3 B{qB.x, HT(uB.x, uB.y) + 0.003f, qB.y};
            if (k > 0) m.quad(prevB, prevA, A, B);
            prevA = A; prevB = B;
        }
    };
    crack(0.90f, 0.70f, 0.62f, 0.76f, 6, 0.0030f, 0.4f);
    crack(0.62f, 0.76f, 0.48f, 0.62f, 5, 0.0026f, 1.2f);
    crack(0.62f, 0.76f, 0.70f, 0.88f, 4, 0.0023f, 2.2f);
    crack(0.82f, 0.16f, 0.52f, 0.28f, 6, 0.0028f, 2.8f);
    crack(0.52f, 0.28f, 0.38f, 0.14f, 4, 0.0024f, 0.9f);
    crack(0.10f, 0.50f, 0.28f, 0.34f, 5, 0.0026f, 1.7f);
    crack(0.28f, 0.34f, 0.36f, 0.08f, 5, 0.0023f, 3.1f);
    crack(0.58f, 0.60f, 0.74f, 0.48f, 5, 0.0025f, 0.2f);
    crack(0.74f, 0.48f, 0.88f, 0.54f, 3, 0.0020f, 1.5f);
    crack(0.46f, 0.92f, 0.30f, 0.74f, 5, 0.0025f, 2.0f);

    m.st = S(0x6A3A25, M_METAL, 0.78f, 0.0f, 0.30f);
    auto addRod = [&](int side, float s) {
        vec3 B, M, Tp, O;
        bnd(side, s, B, M, Tp, O);
        float iu, iv;
        if (side == 0) { iu = 0.93f; iv = s; }
        else if (side == 1) { iu = s; iv = 0.93f; }
        else if (side == 2) { iu = s; iv = 0.07f; }
        else { iu = 0.07f; iv = s; }
        vec2 pin = P(iu, iv);
        float y0 = clampf(0.048f + r.r(0.0f, 0.026f), 0.03f, 0.09f);
        vec3 p0{pin.x, y0, pin.y};
        vec3 p1{B.x + O.x * 0.038f, y0 + r.r(-0.004f, 0.008f), B.z + O.z * 0.038f};
        vec3 lat{-O.z, 0.0f, O.x};
        vec3 p2 = p1 + O * r.r(0.09f, 0.15f) + lat * r.r(-0.05f, 0.05f) + vec3{0.0f, r.r(-0.015f, 0.035f), 0.0f};
        vec3 p3 = p2 + O * r.r(0.06f, 0.13f) + lat * r.r(-0.11f, 0.11f) + vec3{0.0f, r.r(-0.085f, 0.085f), 0.0f};
        vec3 p4 = p3 + O * r.r(0.03f, 0.09f) + lat * r.r(-0.08f, 0.08f) + vec3{0.0f, r.r(-0.075f, 0.10f), 0.0f};
        auto cl = [&](vec3 p) -> vec3 { p.y = clampf(p.y, 0.020f, 0.26f); return p; };
        p2 = cl(p2); p3 = cl(p3); p4 = cl(p4);
        std::vector<vec3> pts{p0, p1, p2, p3, p4};
        m.tube(pts, 0.0085f, 7);
        auto rib = [&](vec3 a, vec3 b, float t) {
            vec3 c = a + (b - a) * t;
            vec3 dd = b - a;
            float l = std::sqrt(dd.x * dd.x + dd.y * dd.y + dd.z * dd.z);
            if (l < 1e-4f) return;
            dd = dd * (1.0f / l);
            m.cyl(c - dd * 0.007f, c + dd * 0.007f, 0.0115f, 0.0115f, 6, false);
        };
        rib(p1, p2, 0.25f); rib(p1, p2, 0.55f); rib(p1, p2, 0.85f); rib(p2, p3, 0.45f);
        m.ball(p4, vec3{0.0095f, 0.0095f, 0.0095f}, 6, 4);
    };
    addRod(0, 0.18f); addRod(0, 0.42f); addRod(0, 0.63f); addRod(0, 0.82f);
    addRod(1, 0.30f); addRod(1, 0.68f);
    addRod(2, 0.25f); addRod(2, 0.75f);
    addRod(3, 0.55f);

    m.st = S(0x7B746A, M_ROCK, 0.88f);
    auto pebble = [&](int side, float s) {
        vec3 B, M, Tp, O;
        bnd(side, s, B, M, Tp, O);
        vec3 c = M + O * r.r(-0.002f, 0.012f) + vec3{0.0f, r.r(-0.028f, 0.022f), 0.0f};
        m.ball(c, vec3{r.r(0.016f, 0.025f), r.r(0.013f, 0.020f), r.r(0.016f, 0.024f)}, 9, 6);
    };
    pebble(0, 4.0f / 14.0f); pebble(0, 7.0f / 14.0f); pebble(0, 10.0f / 14.0f);
    pebble(1, 7.0f / 18.0f); pebble(1, 13.0f / 18.0f);
    pebble(2, 9.0f / 18.0f);

    m.X = X0;
    m.st = S(0x8C8780, M_STONE, 0.93f);
    auto wUnder = [&](float u, float v) -> vec3 {
        vec2 p = P(u, v);
        return W(vec3{p.x, HB(u, v), p.y});
    };
    auto support = [&](float u, float v, float hx, float hz, float pen, float yaw) {
        vec3 w = wUnder(u, v);
        float hy = 0.5f * (w.y + pen);
        m.X = X0 * mTrans(vec3{w.x, hy, w.z}) * mQuat(qaxis(vec3{0, 1, 0}, yaw));
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{hx, hy, hz}, 0.028f);
        for (int k = 0; k < 2; ++k) {
            float lx = (k == 0 ? 0.92f : -0.62f) * hx * r.r(0.9f, 1.05f);
            float lz = (k == 0 ? 0.55f : -0.88f) * hz * r.r(0.9f, 1.05f);
            float xr = lx * std::cos(yaw) - lz * std::sin(yaw);
            float zr = lx * std::sin(yaw) + lz * std::cos(yaw);
            float sx = r.r(0.07f, 0.11f), sz = r.r(0.06f, 0.10f), sy = r.r(0.05f, 0.085f);
            m.X = X0 * mTrans(vec3{w.x + xr, sy, w.z + zr}) * mQuat(qaxis(vec3{0, 1, 0}, yaw + r.r(-0.5f, 0.5f)));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{sx, sy, sz});
        }
    };
    support(0.26f, 0.22f, 0.21f, 0.16f, 0.028f, r.r(0.2f, 1.0f));
    support(0.72f, 0.50f, 0.15f, 0.12f, 0.024f, r.r(0.2f, 1.0f));
    m.X = X0;
}

static void dsBrokenWall(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsBrokenWall>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;
    const float P = 0.0885f, BH = 0.076f, HL = 0.119f;
    float R[25];
    const float base[25] = {1.5f,1.5f,1.5f,1.5f,1.5f,1.5f, 1.375f,1.25f,1.25f,1.125f,1.0f,
                            1.0f,0.875f,0.75f,0.75f,0.625f, 0.5f,0.5f,0.375f,0.25f,0.25f,
                            -0.125f,-0.375f,-0.5f,-0.625f};
    for (int j = 0; j < 25; j++) {
        R[j] = base[j];
        if (j >= 6 && j <= 20) R[j] += r.r(-0.045f, 0.045f);
        if (j == 21) R[j] = -0.125f - r.r(0.0f, 0.02f);
        if (j >= 22) R[j] += r.r(-0.03f, 0.03f);
        if (j > 0) R[j] = std::min(R[j], R[j - 1]);
    }
    auto intervals = [&](int j, float &a0, float &a1, float &b0, float &b1) {
        if (j >= 10 && j <= 18) { a0 = -1.5f; a1 = -1.0f; b0 = -0.25f; b1 = R[j]; }
        else if (j == 19 || j == 20) { a0 = -1.5f; a1 = -1.125f; b0 = -0.125f; b1 = R[j]; }
        else { a0 = -1.5f; a1 = R[j]; b0 = 1.0f; b1 = 0.0f; }
    };
    const unsigned brickCol[6] = {0x9C4A33u,0x8A3E2Bu,0xA65238u,0x914630u,0x7F3B2Bu,0xA9573Du};
    for (int j = 0; j < 25; j++) {
        float y0 = j * P, yc = y0 + BH * 0.5f;
        float a0, a1, b0, b1; intervals(j, a0, a1, b0, b1);
        float seg0[2] = {a0, b0}, seg1[2] = {a1, b1}; int ns = (b1 > b0) ? 2 : 1;
        for (int s = 0; s < ns; s++) {
            float i0 = seg0[s], i1 = seg1[s];
            for (int side = 0; side < 2; side++) {
                if (side == 1) { i0 = a0; i1 = a1; if (ns == 1) break; }
                float cs[13]; float hs[13]; int nb = 0;
                if ((j & 1) == 0) {
                    cs[nb] = -1.5f + HL * 0.5f; hs[nb++] = HL * 0.5f;
                    for (int k = 0; k < 11; k++) { cs[nb] = -1.25f + 0.25f * k; hs[nb++] = HL; }
                    cs[nb] = 1.5f - HL * 0.5f; hs[nb++] = HL * 0.5f;
                } else {
                    for (int k = 0; k < 12; k++) { cs[nb] = -1.375f + 0.25f * k; hs[nb++] = HL; }
                    hs[0] = 0.122f; cs[0] = -1.378f; hs[11] = 0.122f; cs[11] = 1.378f;
                }
                float rj = r.r(-0.012f, 0.012f);
                for (int k = 0; k < nb; k++) {
                    float lo = std::max(cs[k] - hs[k], i0), hi = std::min(cs[k] + hs[k], i1);
                    if (hi - lo < 0.055f) continue;
                    bool cut = (hi - lo < (cs[k] + hs[k]) - (cs[k] - hs[k]) - 0.004f);
                    bool topedge = (i1 > 0.0f && i1 < 1.49f && hi >= i1 - 0.001f && cut);
                    bool jamb = (i1 < -0.9f && i1 > -1.01f) || (i0 > -0.26f && i0 < -0.24f && cut);
                    float c = (lo + hi) * 0.5f, h = (hi - lo) * 0.5f;
                    float zc = -0.005f + r.r(0.0f, 0.006f), zh = 0.12f;
                    if (cut && topedge) { c -= r.r(0.0f, 0.012f); h -= r.r(0.0f, 0.01f); zc += r.r(-0.012f, 0.012f); zh -= r.r(0.0f, 0.012f); }
                    if (jamb) { zc += r.r(-0.004f, 0.004f); }
                    unsigned col = cut ? (r.chance(0.5f) ? 0xB06848u : brickCol[r.i(6)]) : brickCol[r.i(6)];
                    m.st = S(col, M_PLAIN, 0.84f + r.r(0.0f, 0.08f), 0.0f, 0.0f);
                    m.X = X0 * mTrans(vec3{c, yc + rj * 0.15f, zc});
                    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{h, BH * 0.5f - r.r(0.0f, 0.0015f), zh});
                }
            }
        }
    }
    // mortar core behind bricks (recessed in Z, follows profile, open at window)
    m.st = S(0x8E897F, M_STONE, 0.93f, 0.0f, 0.0f);
    for (int j = 0; j < 25; j++) {
        float a0, a1, b0, b1; intervals(j, a0, a1, b0, b1);
        float ya = std::max(0.0f, j * P - 0.0125f), yb = j * P + BH;
        if (j == 9) yb = 10.0f * P;
        float xa[2] = {a0, b0}, xb[2] = {a1, b1}; int ns = (b1 > b0) ? 2 : 1;
        for (int s = 0; s < ns; s++) {
            float lo = xa[s], hi = xb[s];
            if (hi > 1.45f) hi = 1.47f;
            bool edge = (s == ns - 1 && j >= 6);
            if (edge) hi = std::min(hi, R[j] - 0.035f);
            if (ns == 2) { if (s == 0) hi = std::min(hi, a1 - 0.004f); else lo = std::max(lo, b0 + 0.004f); }
            if (hi - lo < 0.05f) continue;
            m.X = X0 * mTrans(vec3{(lo + hi) * 0.5f, (ya + yb) * 0.5f, -0.002f});
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{(hi - lo) * 0.5f, (yb - ya) * 0.5f, 0.105f});
        }
    }
    // concrete lintel over the empty window
    m.st = S(0xA6A49D, M_STONE, 0.88f, 0.0f, 0.0f);
    m.X = X0 * mTrans(vec3{-0.625f, 1.7575f, -0.002f});
    m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.5f, 0.0885f, 0.123f}, 0.011f);
    m.st = S(0x8B8882, M_STONE, 0.9f, 0.0f, 0.0f);
    m.X = X0 * mTrans(vec3{-0.625f, 1.748f, 0.100f});
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.42f, 0.004f, 0.008f});
    m.X = X0 * mTrans(vec3{-0.625f, 1.690f, 0.114f});
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.30f, 0.006f, 0.006f});
    // loose half bricks sticking out along the break edge
    for (int j = 6; j <= 23; j++) {
        if (!r.chance(0.42f)) continue;
        float hl2 = r.r(0.10f, 0.125f) * 0.5f;
        float cx = R[j] - 0.025f + hl2;
        float ang = r.r(-0.16f, 0.16f);
        unsigned col = r.chance(0.6f) ? 0xB06848u : brickCol[r.i(6)];
        m.st = S(col, M_PLAIN, 0.88f, 0.0f, 0.0f);
        m.X = X0 * mTrans(vec3{cx, j * P + BH * 0.5f + r.r(-0.004f, 0.002f), r.r(-0.055f, 0.03f)})
                  * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, ang));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{hl2, BH * 0.5f - r.r(0.0f, 0.003f), r.r(0.055f, 0.115f)});
    }
    // ragged mortar lumps at the broken edge
    m.st = S(0x8E897F, M_STONE, 0.93f, 0.0f, 0.0f);
    for (int j = 7; j <= 22; j++) {
        if (!r.chance(0.36f)) continue;
        float xe = R[j] - 0.035f;
        float w = r.r(0.025f, 0.055f);
        m.X = X0 * mTrans(vec3{xe + w * 0.5f, j * P - 0.0062f, r.r(-0.05f, 0.03f)});
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{w, 0.0075f, r.r(0.045f, 0.085f)});
    }
    // plaster remnants on the +Z face (ragged blobs of thin overlapping patches)
    auto plasterBlob = [&](float cx, float cy, float rx, float ry, float xmin, float xmax, float ymin, float ymax, int n) {
        for (int k = 0; k < n; k++) {
            float a = r.r(0.0f, TAU), d = std::sqrt(r.r(0.0f, 1.0f));
            float px = cx + std::cos(a) * d * rx, py = cy + std::sin(a) * d * ry;
            float hw = r.r(0.045f, 0.095f), hh = r.r(0.03f, 0.048f);
            px = clampf(px, xmin + hw, xmax - hw);
            py = clampf(py, ymin + hh, ymax - hh);
            float zc = 0.118f - r.r(0.0f, 0.003f), zh = 0.0075f + r.r(0.0f, 0.0025f);
            m.st = S(r.chance(0.25f) ? 0xBFB6A2u : 0xCBC3B0u, M_STONE, 0.9f, 0.0f, 0.0f);
            m.X = X0 * mTrans(vec3{px, py, zc}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, r.r(-0.12f, 0.12f)));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{hw, hh, zh});
        }
    };
    plasterBlob(-1.26f, 0.42f, 0.19f, 0.30f, -1.47f, -1.03f, 0.05f, 0.80f, 15);
    plasterBlob(-1.08f, 2.03f, 0.34f, 0.11f, -1.47f, -0.70f, 1.90f, 2.17f, 15);
    plasterBlob(-0.06f, 1.30f, 0.15f, 0.25f, -0.225f, 0.12f, 1.02f, 1.62f, 12);
    plasterBlob(-0.55f, 0.20f, 0.28f, 0.13f, -0.86f, -0.26f, 0.03f, 0.38f, 12);
    // scattered broken plaster chips in front of the wall base
    for (int k = 0; k < 6; k++) {
        float px = r.r(-1.1f, 1.1f), pz = r.r(0.19f, 0.36f);
        float hw = r.r(0.03f, 0.07f), hh = r.r(0.012f, 0.022f), hd = r.r(0.025f, 0.05f);
        m.st = S(0xC6BEA9, M_STONE, 0.92f, 0.0f, 0.0f);
        m.X = X0 * mTrans(vec3{px, hh * 0.9f, pz}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, r.r(0.0f, TAU)))
                  * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, r.r(-0.1f, 0.1f)));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{hw, hh, hd});
    }
    // fallen half bricks resting on the ground in front of the wall
    const float rub[5][3] = {{0.22f, 0.20f, 0.52f}, {0.70f, 0.23f, -0.35f}, {1.08f, 0.19f, 0.21f},
                             {1.34f, 0.26f, -0.60f}, {0.46f, 0.31f, 0.85f}};
    for (int k = 0; k < 5; k++) {
        m.st = S(k < 3 ? 0xA65238u : 0xB06848u, M_PLAIN, 0.9f, 0.0f, 0.0f);
        m.X = X0 * mTrans(vec3{rub[k][0], 0.038f, rub[k][1]}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, rub[k][2]));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.058f, 0.038f, 0.062f});
    }
    m.st = S(0x914630, M_PLAIN, 0.9f, 0.0f, 0.0f);
    m.X = X0 * mTrans(vec3{0.705f, 0.114f, 0.235f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.15f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.055f, 0.038f, 0.06f});
    m.X = X0;
}

static void dsBurntVan(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsBurntVan>(m, uint32_t(seed))) return;
  const mat4 X0 = m.X;
  Rng r(seed);
  auto cFloor = S(0x26221E, M_METAL, 0.95f, 0.f, 0.10f);
  auto cRail  = S(0x3A2A20, M_METAL, 0.88f, 0.f, 0.25f);
  auto cIron  = S(0x3B332C, M_METAL, 0.72f, 0.f, 0.45f);
  auto cRim   = S(0x6E4A34, M_METAL, 0.82f, 0.f, 0.35f);
  auto cLug   = S(0x8A5133, M_METAL, 0.80f, 0.f, 0.40f);
  auto cEng   = S(0x2D2723, M_METAL, 0.86f, 0.f, 0.40f);
  auto cRust  = S(0x6B3B24, M_METAL, 0.86f, 0.f, 0.20f);
  auto cRustD = S(0x4C2C1D, M_METAL, 0.90f, 0.f, 0.15f);
  auto cRustL = S(0x83492A, M_METAL, 0.84f, 0.f, 0.20f);
  auto cDoor  = S(0x7A4226, M_METAL, 0.87f, 0.f, 0.20f);
  auto cSoot  = S(0x1D1B19, M_METAL, 0.95f, 0.f, 0.08f);
  auto cSootP = S(0x24201D, M_PLAIN, 0.93f, 0.f, 0.00f);
  auto cRoof  = S(0x3F3028, M_METAL, 0.88f, 0.f, 0.22f);
  auto cAsh   = S(0xCFC8BA, M_STONE, 0.95f, 0.f, 0.00f);
  auto cAshD  = S(0xB3AB9C, M_STONE, 0.94f, 0.f, 0.00f);
  auto cSeat  = S(0x5B4231, M_METAL, 0.78f, 0.f, 0.35f);
  auto cCloth = S(0x1A1817, M_CLOTH, 0.97f, 0.f, 0.00f);
  auto cBump  = S(0x4C4239, M_METAL, 0.58f, 0.f, 0.65f);
  auto cDark  = S(0x1A1715, M_METAL, 0.75f, 0.f, 0.15f);
  auto cDash  = S(0x231F1C, M_PLAIN, 0.93f, 0.f, 0.05f);
  auto cWheel = S(0x262220, M_PLAIN, 0.90f, 0.f, 0.00f);

  auto zs = [&](float y) { float t = clampf((y - 0.44f) / 1.545f, 0.f, 1.f); return 0.900f + 0.060f * std::sin(PI * t); };
  auto ybot = [&](float x) {
    auto arch = [&](float dx) { return 0.29f + std::sqrt(std::max(0.f, 0.1764f - dx * dx)); };
    float d1 = x + 1.52f; if (std::fabs(d1) < 0.39f) return arch(d1);
    float d2 = x - 1.88f; if (std::fabs(d2) < 0.39f) return arch(d2);
    return 0.445f;
  };
  auto wb = [&](float t) { t = clampf(std::fabs(t), 0.f, 1.f); float q = 1.f - t * t; return q * q; };
  auto roofY = [&](float x, float z) { float zz = z / 0.895f; return 1.99f + 0.06f * (1.f - zz * zz) - 0.21f * wb((x + 0.25f) / 1.60f) * wb(z / 0.80f); };
  auto xA = [&](float y) { return 2.13f - 0.2342f * (y - 1.17f); };
  auto G = [&](auto f, int nu, int nv, bool flip) {
    for (int i = 0; i < nu; ++i) for (int j = 0; j < nv; ++j) {
      float u0 = i / (float)nu, u1 = (i + 1) / (float)nu, v0 = j / (float)nv, v1 = (j + 1) / (float)nv;
      vec3 a = f(u0, v0), b = f(u1, v0), c = f(u1, v1), d = f(u0, v1);
      if (flip) m.quad(a, d, c, b); else m.quad(a, b, c, d);
    }
  };
  m.X = X0;

  m.st = cFloor;
  m.box(vec3{-0.17f, 0.42f, 0.f}, vec3{2.39f, 0.025f, 0.89f});
  m.st = cRail;
  for (int k = -1; k <= 1; ++k) m.box(vec3{-0.25f, 0.457f, k * 0.45f}, vec3{2.10f, 0.012f, 0.035f});
  for (int k = -1; k <= 1; k += 2) m.box(vec3{0.02f, 0.40f, k * 0.45f}, vec3{2.42f, 0.05f, 0.05f});
  m.box(vec3{2.46f, 0.44f, 0.f}, vec3{0.07f, 0.05f, 0.84f});
  m.st = cIron;
  m.cyl(vec3{-1.52f, 0.29f, -0.78f}, vec3{-1.52f, 0.29f, 0.78f}, 0.035f, 0.035f, 8, true);
  m.cyl(vec3{1.88f, 0.29f, -0.78f}, vec3{1.88f, 0.29f, 0.78f}, 0.035f, 0.035f, 8, true);
  m.st = cRail;
  for (int k = -1; k <= 1; k += 2) {
    m.box(vec3{-1.52f, 0.355f, k * 0.42f}, vec3{0.06f, 0.065f, 0.05f});
    m.box(vec3{1.88f, 0.355f, k * 0.42f}, vec3{0.06f, 0.065f, 0.05f});
  }
  m.st = cEng;
  m.box(vec3{2.32f, 0.555f, 0.f}, vec3{0.20f, 0.115f, 0.46f});
  m.cyl(vec3{2.14f, 0.70f, 0.f}, vec3{2.48f, 0.70f, 0.f}, 0.115f, 0.115f, 10, true);

  for (int wi = 0; wi < 4; ++wi) {
    float xw = (wi < 2) ? -1.52f : 1.88f;
    float s = ((wi & 1) == 0) ? -1.f : 1.f;
    m.X = X0 * mTrans(vec3{xw, 0.29f, 0.f});
    m.st = cIron;
    m.cyl(vec3{0.f, 0.f, s * 0.68f}, vec3{0.f, 0.f, s * 0.845f}, 0.29f, 0.29f, 14, true);
    m.st = cRim;
    m.cyl(vec3{0.f, 0.f, s * 0.845f}, vec3{0.f, 0.f, s * 0.90f}, 0.285f, 0.10f, 14, true);
    m.st = cIron;
    m.cyl(vec3{0.f, 0.f, s * 0.90f}, vec3{0.f, 0.f, s * 0.925f}, 0.055f, 0.045f, 8, true);
    m.st = cLug;
    for (int k = 0; k < 5; ++k) {
      float a = 0.4f + k * TAU / 5.f;
      float lx = 0.125f * std::cos(a), ly = 0.125f * std::sin(a);
      m.cyl(vec3{lx, ly, s * 0.885f}, vec3{lx, ly, s * 0.905f}, 0.012f, 0.012f, 5, true);
    }
    m.X = X0;
  }

  for (int si = 0; si < 2; ++si) {
    float s = si == 0 ? -1.f : 1.f;
    auto sidePanel = [&](float x0, float x1, float yt, int nu, int nv, float zoff, bool flip) {
      G([&](float u, float v) {
        float x = lerp(x0, x1, u), yb = ybot(x), y = yb + (yt - yb) * v;
        return vec3{x, y, s * (zs(y) + zoff)};
      }, nu, nv, flip);
    };
    auto fendPanel = [&](float x0, float x1, int nu, int nv, float zoff, bool flip) {
      G([&](float u, float v) {
        float x = lerp(x0, x1, u), yb = ybot(x);
        float yt = lerp(1.16f, 0.905f, (x - 2.14f) / 0.36f);
        float y = yb + (yt - yb) * v;
        float zi = lerp(zs(yb), 0.875f, v);
        return vec3{x, y, s * (zi + zoff)};
      }, nu, nv, flip);
    };
    auto shPanel = [&](int nu, int nv, float zoff, bool flip) {
      G([&](float u, float v) {
        float y = lerp(1.74f, 1.985f, v), x = lerp(0.98f, xA(y), u);
        return vec3{x, y, s * (zs(y) + zoff)};
      }, nu, nv, flip);
    };
    bool fo = s < 0.f, fi = s > 0.f;
    m.st = cRust;
    sidePanel(-2.56f, -1.92f, 1.985f, 2, 4, 0.f, fo);
    sidePanel(-1.92f, -1.14f, 1.985f, 6, 4, 0.f, fo);
    sidePanel(-1.14f, 0.98f, 1.985f, 5, 4, 0.f, fo);
    m.st = cDoor;
    sidePanel(0.98f, 1.49f, 1.16f, 2, 3, 0.f, fo);
    sidePanel(1.49f, 2.14f, 1.16f, 5, 3, 0.f, fo);
    m.st = cRustD;
    fendPanel(2.14f, 2.27f, 2, 3, 0.f, fo);
    fendPanel(2.27f, 2.50f, 2, 3, 0.f, fo);
    m.st = cRust;
    shPanel(4, 2, 0.f, fo);
    m.st = cSoot;
    sidePanel(-2.56f, -1.92f, 1.985f, 2, 4, -0.02f, fi);
    sidePanel(-1.92f, -1.14f, 1.985f, 6, 4, -0.02f, fi);
    sidePanel(-1.14f, 0.98f, 1.985f, 5, 4, -0.02f, fi);
    sidePanel(0.98f, 1.49f, 1.16f, 2, 3, -0.02f, fi);
    sidePanel(1.49f, 2.14f, 1.16f, 5, 3, -0.02f, fi);
    fendPanel(2.14f, 2.27f, 2, 3, -0.02f, fi);
    fendPanel(2.27f, 2.50f, 2, 3, -0.02f, fi);
    shPanel(4, 2, -0.02f, fi);
    m.st = cRustL;
    m.tube({vec3{0.99f, 1.16f, s * (zs(1.16f) - 0.02f)}, vec3{0.99f, 1.57f, s * (zs(1.57f) - 0.02f)}, vec3{0.99f, 1.985f, s * 0.895f}}, 0.032f, 6);
    m.tube({vec3{2.13f, 1.17f, s * (zs(1.17f) - 0.03f)}, vec3{2.04f, 1.57f, s * (zs(1.57f) - 0.03f)}, vec3{1.945f, 1.96f, s * 0.89f}}, 0.036f, 6);
    m.tube({vec3{0.99f, 1.16f, s * (zs(1.16f) - 0.018f)}, vec3{1.275f, 1.16f, s * (zs(1.16f) - 0.018f)}, vec3{1.56f, 1.16f, s * (zs(1.16f) - 0.018f)}, vec3{1.845f, 1.16f, s * (zs(1.16f) - 0.018f)}, vec3{2.13f, 1.16f, s * (zs(1.16f) - 0.018f)}}, 0.028f, 6);
    m.tube({vec3{0.99f, 1.74f, s * (zs(1.74f) - 0.02f)}, vec3{1.325f, 1.74f, s * (zs(1.74f) - 0.02f)}, vec3{1.66f, 1.74f, s * (zs(1.74f) - 0.02f)}, vec3{1.995f, 1.74f, s * (zs(1.74f) - 0.02f)}}, 0.026f, 5);
    m.tube({vec3{0.99f, 0.46f, s * (zs(0.46f) - 0.02f)}, vec3{0.99f, 0.81f, s * (zs(0.81f) - 0.02f)}, vec3{0.99f, 1.16f, s * (zs(1.16f) - 0.02f)}}, 0.022f, 5);
    m.tube({vec3{-2.545f, 0.50f, s * 0.885f}, vec3{-2.545f, 1.20f, s * 0.930f}, vec3{-2.545f, 1.93f, s * 0.885f}}, 0.036f, 6);
    m.tube({vec3{-2.54f, 1.975f, s * 0.903f}, vec3{-1.65f, 1.975f, s * 0.903f}, vec3{-0.75f, 1.975f, s * 0.903f}, vec3{0.15f, 1.975f, s * 0.903f}, vec3{1.05f, 1.975f, s * 0.903f}, vec3{1.935f, 1.975f, s * 0.903f}}, 0.026f, 6);
    for (int aw = 0; aw < 2; ++aw) {
      float xw = aw == 0 ? -1.52f : 1.88f;
      std::vector<vec3> ap;
      for (int k = 0; k < 7; ++k) {
        float th = 0.378f + 2.3855f * k / 6.f;
        float px = xw + 0.42f * std::cos(th), py = 0.29f + 0.42f * std::sin(th);
        ap.push_back(vec3{px, py, s * (zs(py) - 0.004f)});
      }
      m.tube(ap, 0.026f, 6);
    }
    m.st = cRustD;
    for (int k = 0; k < 2; ++k) {
      float y = 0.82f + 0.20f * k;
      m.box(vec3{-0.80f, y, s * (zs(y) + 0.003f)}, vec3{1.66f, 0.014f, 0.008f});
    }
    m.st = cDark;
    m.box(vec3{1.28f, 0.98f, s * (zs(0.98f) + 0.002f)}, vec3{0.065f, 0.015f, 0.010f});
    m.st = cRustL;
    for (int k = 0; k < 5; ++k)
      m.box(vec3{-2.30f + 0.79f * k, 1.66f, s * (zs(1.66f) + 0.004f)}, vec3{0.014f, 0.014f, 0.008f});
  }

  m.st = cRoof;
  int hu = 2 + r.i(2), hv = 3 + r.i(2);
  for (int pass = 0; pass < 2; ++pass) {
    if (pass == 1) m.st = cSoot;
    float dy = pass == 0 ? 0.f : -0.018f;
    for (int i = 0; i < 8; ++i) for (int j = 0; j < 10; ++j) {
      if (i == hu && j == hv) continue;
      float u0 = i / 8.f, u1 = (i + 1) / 8.f, v0 = j / 10.f, v1 = (j + 1) / 10.f;
      auto P = [&](float u, float v) { float z = lerp(-0.895f, 0.895f, u), x = lerp(-2.56f, 1.93f, v); return vec3{x, roofY(x, z) + dy, z}; };
      vec3 a = P(u0, v0), b = P(u1, v0), c = P(u1, v1), d = P(u0, v1);
      if (pass == 0) m.quad(a, b, c, d); else m.quad(a, d, c, b);
    }
  }
  m.st = cRustD;
  for (int k = 0; k < 3; ++k) {
    float xr = k == 0 ? -1.70f : (k == 1 ? -0.30f : 1.10f);
    std::vector<vec3> rp;
    for (int q = 0; q < 7; ++q) { float z = lerp(-0.84f, 0.84f, q / 6.f); rp.push_back(vec3{xr, roofY(xr, z) - 0.03f, z}); }
    m.tube(rp, 0.018f, 6);
  }
  {
    std::vector<vec3> rp;
    for (int q = 0; q < 8; ++q) { float x = lerp(-2.45f, 1.85f, q / 7.f); rp.push_back(vec3{x, roofY(x, 0.40f) - 0.03f, 0.40f}); }
    m.tube(rp, 0.018f, 6);
  }

  m.st = cRust;
  auto hoodP = [&](float u, float v, float dy) {
    float x = lerp(2.145f, 2.505f, u), z = lerp(-0.875f, 0.875f, v), zq = z / 0.875f;
    float y = lerp(1.16f, 0.905f, u) + 0.030f * (1.f - zq * zq) * (1.f - 0.45f * u)
            - 0.028f * wb((x - 2.34f) / 0.16f) * wb(z / 0.38f);
    return vec3{x, y + dy, z};
  };
  G([&](float u, float v) { return hoodP(u, v, 0.f); }, 4, 6, true);
  m.st = cSoot;
  G([&](float u, float v) { return hoodP(u, v, -0.018f); }, 4, 6, false);
  m.st = cRustD;
  auto frontP = [&](float u, float v, float dx) {
    float z = lerp(-0.88f, 0.88f, v), zq = z / 0.875f, s2 = zq * zq;
    float bump = 1.f - s2; if (bump < 0.f) bump = 0.f;
    float yt = 0.905f + 0.0165f * bump, y = lerp(0.475f, yt, u);
    float x = 2.505f + 0.035f * (1.f - u) * (1.f - 0.35f * s2);
    return vec3{x + dx, y, z};
  };
  G([&](float u, float v) { return frontP(u, v, 0.f); }, 3, 8, false);
  m.st = cSoot;
  G([&](float u, float v) { return frontP(u, v, -0.018f); }, 3, 8, true);
  m.st = cDark;
  for (int k = 0; k < 3; ++k) m.box(vec3{2.522f, 0.64f + 0.08f * k, 0.f}, vec3{0.020f, 0.016f, 0.40f});
  for (int k = -1; k <= 1; k += 2) {
    m.st = cRustD;
    m.cyl(vec3{2.495f, 0.78f, k * 0.64f}, vec3{2.545f, 0.78f, k * 0.64f}, 0.115f, 0.095f, 12, true);
    m.st = cDark;
    m.cyl(vec3{2.545f, 0.78f, k * 0.64f}, vec3{2.556f, 0.78f, k * 0.64f}, 0.075f, 0.075f, 10, true);
  }
  m.st = cBump;
  m.roundBox(vec3{2.565f, 0.545f, 0.f}, vec3{0.035f, 0.065f, 0.90f}, 0.018f);
  m.st = cRail;
  for (int k = -1; k <= 1; k += 2) m.box(vec3{2.525f, 0.545f, k * 0.55f}, vec3{0.040f, 0.035f, 0.050f});
  m.st = cRustL;
  m.tube({vec3{2.145f, 1.15f, -0.925f}, vec3{2.145f, 1.15f, -0.4625f}, vec3{2.145f, 1.15f, 0.f}, vec3{2.145f, 1.15f, 0.4625f}, vec3{2.145f, 1.15f, 0.925f}}, 0.04f, 6);
  {
    std::vector<vec3> hp;
    for (int k = 0; k < 5; ++k) { float z = lerp(-0.86f, 0.86f, k / 4.f); hp.push_back(vec3{1.945f, roofY(1.93f, z) - 0.024f, z}); }
    m.tube(hp, 0.03f, 6);
  }
  m.st = cDark;
  for (int k = -1; k <= 1; k += 2) m.tube({vec3{2.17f, 1.18f, k * 0.28f}, vec3{2.24f, 1.11f, k * 0.08f}}, 0.011f, 4);

  m.st = cDash;
  auto dashP = [&](float u, float v, float dx) {
    float z = lerp(-0.86f, 0.86f, u), zq = z / 0.86f;
    float yt = 1.14f - 0.05f * zq * zq, y = lerp(0.78f, yt, v);
    float x = 2.135f - 0.03f * (1.f - v) - 0.012f * zq * zq * v;
    return vec3{x + dx, y, z};
  };
  G([&](float u, float v) { return dashP(u, v, 0.f); }, 6, 3, false);
  m.st = cSoot;
  G([&](float u, float v) { return dashP(u, v, 0.02f); }, 6, 3, true);
  m.st = cRail;
  for (int k = -1; k <= 1; k += 2) m.box(vec3{2.09f, 0.61f, k * 0.55f}, vec3{0.025f, 0.17f, 0.025f});
  m.st = cDash;
  m.box(vec3{2.06f, 1.075f, -0.42f}, vec3{0.07f, 0.035f, 0.16f});
  m.st = cAsh;
  m.ball(vec3{2.055f, 1.12f, -0.32f}, vec3{0.10f, 0.022f, 0.09f}, 8, 4);
  m.st = cWheel;
  vec3 sc{1.90f, 1.00f, -0.42f};
  m.cyl(vec3{1.88f, 0.994f, -0.42f}, vec3{1.943f, 1.013f, -0.42f}, 0.045f, 0.035f, 8, true);
  m.cyl(sc, vec3{2.149f, 1.075f, -0.42f}, 0.028f, 0.024f, 8, true);
  {
    std::vector<vec3> wp;
    for (int k = 0; k <= 10; ++k) {
      float a = k * TAU / 10.f;
      wp.push_back(vec3{sc.x + 0.17f * std::sin(a) * 0.287f, sc.y - 0.17f * std::sin(a) * 0.958f, sc.z + 0.17f * std::cos(a)});
    }
    m.tube(wp, 0.016f, 5);
    for (int k = 0; k < 3; ++k) {
      float a = k * TAU / 3.f;
      vec3 ep{sc.x + 0.17f * std::sin(a) * 0.287f, sc.y - 0.17f * std::sin(a) * 0.958f, sc.z + 0.17f * std::cos(a)};
      m.tube({sc, ep}, 0.012f, 4);
    }
  }
  for (int si = -1; si <= 1; si += 2) {
    float z0 = si * 0.42f;
    m.st = cSeat;
    m.tube({vec3{1.30f, 0.70f, z0 - 0.26f}, vec3{1.70f, 0.70f, z0 - 0.26f}, vec3{1.70f, 0.70f, z0 + 0.26f}, vec3{1.30f, 0.70f, z0 + 0.26f}, vec3{1.30f, 0.70f, z0 - 0.26f}}, 0.02f, 6);
    for (int a = 0; a < 2; ++a) for (int b = -1; b <= 1; b += 2)
      m.box(vec3{a == 0 ? 1.32f : 1.68f, 0.575f, z0 + b * 0.24f}, vec3{0.02f, 0.13f, 0.02f});
    for (int b = -1; b <= 1; b += 2)
      m.tube({vec3{1.30f, 0.70f, z0 + b * 0.25f}, vec3{1.20f, 1.17f, z0 + b * 0.25f}}, 0.02f, 5);
    m.tube({vec3{1.20f, 1.17f, z0 - 0.25f}, vec3{1.20f, 1.17f, z0}, vec3{1.20f, 1.17f, z0 + 0.25f}}, 0.018f, 5);
    m.tube({vec3{1.247f, 0.95f, z0 - 0.25f}, vec3{1.247f, 0.95f, z0}, vec3{1.247f, 0.95f, z0 + 0.25f}}, 0.018f, 5);
    m.st = cCloth;
    m.ball(vec3{1.50f, 0.725f, z0}, vec3{0.20f, 0.035f, 0.23f}, 10, 6);
    m.ball(vec3{1.248f, 0.95f, z0}, vec3{0.03f, 0.19f, 0.21f}, 10, 6);
  }
  m.st = cAsh;
  m.ball(vec3{-1.30f, 0.475f, 0.30f}, vec3{0.42f, 0.045f, 0.28f}, 10, 5);
  m.st = cAshD;
  m.ball(vec3{0.25f, 0.470f, -0.35f}, vec3{0.50f, 0.04f, 0.30f}, 10, 5);
  m.st = cAsh;
  m.ball(vec3{-0.50f, 0.462f, -0.12f}, vec3{0.30f, 0.03f, 0.22f}, 8, 4);

  m.st = cRustD;
  auto rdP = [&](float u, float v, float dx, float y0, float y1) {
    float z = lerp(-0.86f, -0.02f, u), q = (z + 0.44f) / 0.42f;
    float x = -2.575f - 0.012f * (1.f - q * q) + dx;
    return vec3{x, lerp(y0, y1, v), z};
  };
  G([&](float u, float v) { return rdP(u, v, 0.f, 0.50f, 1.32f); }, 4, 3, false);
  G([&](float u, float v) { return rdP(u, v, 0.f, 1.80f, 1.93f); }, 4, 1, false);
  m.st = cSoot;
  G([&](float u, float v) { return rdP(u, v, 0.016f, 0.50f, 1.32f); }, 4, 3, true);
  G([&](float u, float v) { return rdP(u, v, 0.016f, 1.80f, 1.93f); }, 4, 1, true);
  m.st = cRustL;
  m.tube({vec3{-2.575f, 1.32f, -0.86f}, vec3{-2.586f, 1.32f, -0.44f}, vec3{-2.575f, 1.32f, -0.02f}}, 0.024f, 5);
  m.tube({vec3{-2.575f, 1.80f, -0.86f}, vec3{-2.586f, 1.80f, -0.44f}, vec3{-2.575f, 1.80f, -0.02f}}, 0.024f, 5);
  {
    std::vector<vec3> hp;
    for (int k = 0; k < 5; ++k) { float z = lerp(-0.86f, 0.86f, k / 4.f); hp.push_back(vec3{-2.55f, roofY(-2.56f, z) - 0.026f, z}); }
    m.tube(hp, 0.03f, 6);
  }
  m.tube({vec3{-2.55f, 0.49f, -0.86f}, vec3{-2.555f, 0.49f, 0.f}, vec3{-2.55f, 0.49f, 0.86f}}, 0.045f, 6);
  m.tube({vec3{-2.548f, 0.50f, 0.f}, vec3{-2.56f, 1.20f, 0.f}, vec3{-2.555f, 1.985f, 0.f}}, 0.035f, 6);

  float ang = r.r(10.f, 15.f) * PI / 180.f;
  float ca = std::cos(ang), sa = std::sin(ang);
  auto TD = [&](float u, float v) {
    return vec3{-2.555f + 0.12f * (v / 1.34f) + 0.015f * u, 1.84f - v * ca + u * sa, 0.86f - v * sa - u * ca};
  };
  m.st = cDoor;
  G([&](float u, float v) { return TD(0.01f + 0.80f * u, 0.86f + 0.48f * v); }, 3, 2, false);
  G([&](float u, float v) { return TD(0.01f + 0.80f * u, 0.12f * v); }, 3, 1, false);
  m.st = cSoot;
  G([&](float u, float v) { vec3 p = TD(0.01f + 0.80f * u, 0.86f + 0.48f * v); return vec3{p.x + 0.016f, p.y, p.z}; }, 3, 2, true);
  G([&](float u, float v) { vec3 p = TD(0.01f + 0.80f * u, 0.12f * v); return vec3{p.x + 0.016f, p.y, p.z}; }, 3, 1, true);
  m.st = cRustL;
  m.tube({TD(0.012f, 0.f), TD(0.012f, 0.67f), TD(0.012f, 1.34f)}, 0.024f, 5);
  m.tube({TD(0.808f, 0.f), TD(0.808f, 0.67f), TD(0.808f, 1.34f)}, 0.024f, 5);
  m.tube({TD(0.02f, 0.12f), TD(0.41f, 0.12f), TD(0.80f, 0.12f)}, 0.022f, 5);
  m.tube({TD(0.02f, 0.86f), TD(0.41f, 0.86f), TD(0.80f, 0.86f)}, 0.022f, 5);
  m.st = cIron;
  m.cyl(vec3{-2.585f, 1.855f, 0.86f}, vec3{-2.515f, 1.855f, 0.86f}, 0.03f, 0.03f, 8, true);
  m.st = cDark;
  vec3 dh = TD(0.62f, 0.55f);
  m.box(vec3{dh.x - 0.02f, dh.y, dh.z}, vec3{0.03f, 0.018f, 0.055f});
  m.box(vec3{-2.582f, 1.12f, -0.10f}, vec3{0.014f, 0.03f, 0.075f});
  m.X = X0;
}

static void dsFieldRadio(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsFieldRadio>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;

    // Klapptisch
    m.st = S(0x8A6B45, M_WOOD, 0.78f, 0.0f, 0.0f);
    for (int i = 0; i < 5; ++i) {
        float xc = -0.304f + i * 0.152f + r.r(-0.0015f, 0.0015f);
        m.roundBox(vec3{xc, 0.725f + r.r(0.0f, 0.0012f), 0.0f},
                   vec3{0.072f, 0.016f, 0.555f + r.r(-0.004f, 0.004f)}, 0.005f);
    }
    m.st = S(0x6B5A44, M_WOOD, 0.8f, 0.0f, 0.0f);
    m.box(vec3{-0.31f, 0.692f, 0.0f}, vec3{0.022f, 0.017f, 0.48f});
    m.box(vec3{0.31f, 0.692f, 0.0f}, vec3{0.022f, 0.017f, 0.48f});
    m.box(vec3{0.0f, 692.0f * 0.001f, -0.42f}, vec3{0.33f, 0.017f, 0.022f});
    m.box(vec3{0.0f, 0.692f, 0.42f}, vec3{0.33f, 0.017f, 0.022f});
    m.st = S(0x3E4238, M_METAL, 0.55f, 0.0f, 0.55f);
    for (int sz = -1; sz <= 1; sz += 2) {
        float z = sz * 0.42f;
        m.cyl(vec3{-0.26f, 0.685f, z - 0.028f}, vec3{0.34f, 0.02f, z - 0.028f}, 0.018f, 0.018f, 10, true);
        m.cyl(vec3{0.26f, 0.685f, z + 0.028f}, vec3{-0.34f, 0.02f, z + 0.028f}, 0.018f, 0.018f, 10, true);
        m.cyl(vec3{0.0f, 0.398f, z - 0.065f}, vec3{0.0f, 0.398f, z + 0.065f}, 0.024f, 0.024f, 10, true);
        m.box(vec3{-0.26f, 0.678f, z}, vec3{0.034f, 0.012f, 0.04f});
        m.box(vec3{0.26f, 0.678f, z}, vec3{0.034f, 0.012f, 0.04f});
    }
    m.st = S(0x1C1C1A, M_RUBBER, 0.85f, 0.0f, 0.0f);
    for (int sz = -1; sz <= 1; sz += 2) {
        float z = sz * 0.42f;
        m.cyl(vec3{0.34f, 0.0f, z - 0.028f}, vec3{0.34f, 0.045f, z - 0.028f}, 0.027f, 0.025f, 10, true);
        m.cyl(vec3{-0.34f, 0.0f, z + 0.028f}, vec3{-0.34f, 0.045f, z + 0.028f}, 0.027f, 0.025f, 10, true);
    }

    // Funkgeraet
    {
        const float cx = 0.02f, cz = -0.28f, cy = 0.883f;
        m.st = S(0x1C1C1A, M_RUBBER, 0.85f, 0.0f, 0.0f);
        for (int sx = -1; sx <= 1; sx += 2)
            for (int sz = -1; sz <= 1; sz += 2)
                m.cyl(vec3{cx + sx * 0.08f, 0.741f, cz + sz * 0.135f},
                      vec3{cx + sx * 0.08f, 0.757f, cz + sz * 0.135f}, 0.016f, 0.016f, 8, true);
        m.st = S(0x4B5232, M_METAL, 0.62f, 0.0f, 0.18f);
        m.roundBox(vec3{cx, cy, cz}, vec3{0.11f, 0.13f, 0.17f}, 0.012f);
        m.st = S(0x3A4128, M_METAL, 0.58f, 0.0f, 0.2f);
        m.box(vec3{0.142f, cy, cz}, vec3{0.013f, 0.118f, 0.158f});
        m.st = S(0x93B07C, M_PLAIN, 0.12f, 0.45f, 0.0f);
        m.box(vec3{0.157f, 0.950f, -0.370f}, vec3{0.004f, 0.036f, 0.062f});
        m.st = S(0x23261C, M_PLAIN, 0.55f, 0.0f, 0.0f);
        m.cyl(vec3{0.153f, 0.855f, -0.375f}, vec3{0.185f, 0.855f, -0.375f}, 0.034f, 0.030f, 14, true);
        m.cyl(vec3{0.153f, 0.855f, -0.272f}, vec3{0.177f, 0.855f, -0.272f}, 0.022f, 0.019f, 12, true);
        m.cyl(vec3{0.153f, 0.945f, -0.212f}, vec3{0.173f, 0.945f, -0.212f}, 0.018f, 0.016f, 12, true);
        m.cyl(vec3{0.153f, 0.845f, -0.212f}, vec3{0.179f, 0.845f, -0.212f}, 0.024f, 0.021f, 12, true);
        m.st = S(0x24281D, M_METAL, 0.52f, 0.0f, 0.35f);
        for (int i = 0; i < 5; ++i)
            m.box(vec3{0.157f, 0.795f + i * 0.018f, -0.163f}, vec3{0.0035f, 0.005f, 0.022f});
        m.st = S(0xE8A040, M_PLAIN, 0.5f, 0.75f, 0.0f);
        m.ball(vec3{0.160f, 0.975f, -0.150f}, vec3{0.008f, 0.008f, 0.008f}, 8, 6);
        m.st = S(0x3E4238, M_METAL, 0.55f, 0.0f, 0.5f);
        m.cyl(vec3{cx, 1.005f, -0.345f}, vec3{cx, 1.046f, -0.345f}, 0.008f, 0.008f, 8, true);
        m.cyl(vec3{cx, 1.005f, -0.215f}, vec3{cx, 1.046f, -0.215f}, 0.008f, 0.008f, 8, true);
        m.cyl(vec3{-0.05f, 1.008f, -0.405f}, vec3{-0.05f, 1.036f, -0.405f}, 0.011f, 0.013f, 10, true);
        m.st = S(0x1E1E1C, M_RUBBER, 0.8f, 0.0f, 0.0f);
        m.cyl(vec3{cx, 1.048f, -0.352f}, vec3{cx, 1.048f, -0.208f}, 0.012f, 0.012f, 10, true);
        m.st = S(0x3A4128, M_METAL, 0.55f, 0.0f, 0.4f);
        m.cyl(vec3{0.03f, 0.795f, -0.112f}, vec3{0.03f, 0.795f, -0.060f}, 0.010f, 0.007f, 10, true);
    }

    // Hoerer mit Spiralkabel
    {
        float hx = 0.13f;
        m.st = S(0x363B25, M_PLAIN, 0.7f, 0.0f, 0.0f);
        m.cyl(vec3{hx, 0.741f, 0.145f}, vec3{hx, 0.776f, 0.145f}, 0.036f, 0.034f, 14, true);
        m.cyl(vec3{hx, 0.741f, 0.295f}, vec3{hx, 0.776f, 0.295f}, 0.036f, 0.034f, 14, true);
        m.roundBox(vec3{hx, 0.769f, 0.22f}, vec3{0.020f, 0.012f, 0.060f}, 0.008f);
        m.st = S(0x1B1B18, M_RUBBER, 0.85f, 0.0f, 0.0f);
        m.cyl(vec3{hx, 0.775f, 0.145f}, vec3{hx, 0.781f, 0.145f}, 0.027f, 0.025f, 12, true);
        m.cyl(vec3{hx, 0.775f, 0.295f}, vec3{hx, 0.781f, 0.295f}, 0.027f, 0.025f, 12, true);
        vec3 A = vec3{0.030f, 0.795f, -0.058f}, B = vec3{0.118f, 0.762f, 0.120f};
        vec3 u = norm(B - A);
        vec3 v = norm(cross(u, vec3{0.0f, 1.0f, 0.0f}));
        vec3 w = cross(u, v);
        float L = len(B - A);
        std::vector<vec3> pts;
        pts.push_back(A);
        const int turns = 7, per = 8;
        for (int i = 0; i <= turns * per; ++i) {
            float t = (float)i / (float)(turns * per);
            float ang = TAU * (float)turns * t;
            pts.push_back(A + u * (L * t) +
                          (v * std::cos(ang) + w * std::sin(ang)) * (0.010f * (0.55f + 0.45f * std::sin(PI * t))));
        }
        pts.push_back(B);
        m.st = S(0x1E1E1C, M_RUBBER, 0.8f, 0.0f, 0.0f);
        m.tube(pts, 0.0035f, 5);
    }

    // Karte mit Falten
    {
        m.st = S(0xCDBD90, M_PLAIN, 0.88f, 0.0f, 0.0f);
        const int NX = 5, NZ = 11;
        vec3 P[NX][NZ];
        for (int j = 0; j < NX; ++j) {
            float fx = (float)j / (float)(NX - 1);
            float x = -0.31f + 0.30f * fx;
            for (int i = 0; i < NZ; ++i) {
                float fz = (float)i / (float)(NZ - 1);
                float z = 0.10f + 0.41f * fz;
                float f = std::fabs(std::sin(PI * (float)i * 0.5f));
                float y = 0.741f + (0.006f + 0.004f * std::sin(PI * fx)) * f +
                          0.008f * fx * fx * fx * fx * fz * fz * fz * fz;
                P[j][i] = vec3{x, y, z};
            }
        }
        for (int j = 0; j < NX - 1; ++j)
            for (int i = 0; i < NZ - 1; ++i)
                m.quad(P[j][i], P[j][i + 1], P[j + 1][i + 1], P[j + 1][i]);
    }

    // Kompass
    {
        vec3 c = vec3{-0.16f, 0.741f, 0.264f};
        m.st = S(0xA8893F, M_METAL, 0.5f, 0.0f, 0.75f);
        m.cyl(c, c + vec3{0.0f, 0.015f, 0.0f}, 0.031f, 0.030f, 16, true);
        m.st = S(0xD9D2B6, M_PLAIN, 0.6f, 0.0f, 0.0f);
        m.cyl(c + vec3{0.0f, 0.013f, 0.0f}, c + vec3{0.0f, 0.018f, 0.0f}, 0.026f, 0.026f, 14, true);
        m.X = X0 * mTrans(c + vec3{0.0f, 0.0185f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.85f));
        m.st = S(0xA83226, M_PLAIN, 0.5f, 0.0f, 0.0f);
        m.box(vec3{0.0115f, 0.0f, 0.0f}, vec3{0.0115f, 0.0018f, 0.0042f});
        m.st = S(0x2C2E2A, M_PLAIN, 0.5f, 0.0f, 0.0f);
        m.box(vec3{-0.0115f, 0.0f, 0.0f}, vec3{0.0115f, 0.0018f, 0.0042f});
        m.X = X0;
        m.st = S(0xA8893F, M_METAL, 0.5f, 0.0f, 0.75f);
        m.cyl(c + vec3{0.0f, 0.018f, 0.0f}, c + vec3{0.0f, 0.023f, 0.0f}, 0.0055f, 0.0045f, 8, true);
        m.cyl(c + vec3{0.030f, 0.006f, 0.0f}, c + vec3{0.041f, 0.006f, 0.0f}, 0.005f, 0.005f, 8, true);
    }

    // Blechtasse
    {
        vec3 c = vec3{0.22f, 0.741f, -0.025f};
        m.st = S(0xE3DFD3, M_PLAIN, 0.48f, 0.0f, 0.0f);
        m.cyl(c, c + vec3{0.0f, 0.085f, 0.0f}, 0.040f, 0.047f, 16, true);
        m.st = S(0x2B1C12, M_PLAIN, 0.45f, 0.0f, 0.0f);
        m.cyl(c + vec3{0.0f, 0.085f, 0.0f}, c + vec3{0.0f, 0.088f, 0.0f}, 0.041f, 0.041f, 14, true);
        m.st = S(0x2E4C72, M_PLAIN, 0.45f, 0.0f, 0.0f);
        std::vector<vec3> rim;
        for (int i = 0; i < 16; ++i) {
            float a = TAU * (float)i / 16.0f;
            rim.push_back(c + vec3{std::cos(a) * 0.0475f, 0.0855f, std::sin(a) * 0.0475f});
        }
        vec3 first = rim[0];
        rim.push_back(first);
        m.tube(rim, 0.0032f, 6);
        m.st = S(0x9EA29A, M_METAL, 0.5f, 0.0f, 0.7f);
        std::vector<vec3> hd;
        hd.push_back(vec3{0.210f, 0.797f, -0.060f});
        hd.push_back(vec3{0.202f, 0.802f, -0.098f});
        hd.push_back(vec3{0.220f, 0.788f, -0.118f});
        hd.push_back(vec3{0.238f, 0.772f, -0.098f});
        hd.push_back(vec3{0.230f, 0.758f, -0.060f});
        m.tube(hd, 0.0042f, 6);
    }

    // Klappstuhl
    {
        const float sw = 0.185f, bw = 0.162f;
        m.st = S(0x3E4238, M_METAL, 0.55f, 0.0f, 0.55f);
        for (int s = -1; s <= 1; s += 2) {
            float za = s * sw, zb = s * bw;
            m.cyl(vec3{0.77f, 0.87f, za}, vec3{0.39f, 0.02f, za}, 0.013f, 0.013f, 10, true);
            m.cyl(vec3{0.47f, 0.432f, zb}, vec3{0.705f, 0.02f, zb}, 0.013f, 0.013f, 10, true);
            m.cyl(vec3{0.5284f, 0.3296f, s * 0.135f}, vec3{0.5284f, 0.3296f, s * 0.215f}, 0.0135f, 0.0135f, 10, true);
        }
        m.cyl(vec3{0.47f, 0.432f, -0.192f}, vec3{0.47f, 0.432f, 0.192f}, 0.012f, 0.012f, 10, true);
        m.cyl(vec3{0.574f, 0.432f, -0.192f}, vec3{0.574f, 0.432f, 0.192f}, 0.012f, 0.012f, 10, true);
        m.st = S(0x1C1C1A, M_RUBBER, 0.85f, 0.0f, 0.0f);
        for (int s = -1; s <= 1; s += 2) {
            m.cyl(vec3{0.39f, 0.0f, s * sw}, vec3{0.39f, 0.042f, s * sw}, 0.019f, 0.018f, 10, true);
            m.cyl(vec3{0.705f, 0.0f, s * bw}, vec3{0.705f, 0.042f, s * bw}, 0.019f, 0.018f, 10, true);
        }
        m.st = S(0x866744, M_WOOD, 0.78f, 0.0f, 0.0f);
        m.roundBox(vec3{0.4955f, 0.452f, 0.0f}, vec3{0.049f, 0.008f, 0.176f}, 0.005f);
        m.roundBox(vec3{0.6025f, 0.452f, 0.0f}, vec3{0.049f, 0.008f, 0.176f}, 0.005f);
        m.X = X0 * mTrans(vec3{0.703f, 0.726f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, -0.42f));
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.008f, 0.036f, 0.184f}, 0.006f);
        m.X = X0 * mTrans(vec3{0.735f, 0.798f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, -0.42f));
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.008f, 0.036f, 0.184f}, 0.006f);
        m.X = X0;
    }

    // 2.5-m-Antenne mit Abspannung
    {
        m.st = S(0x353B2D, M_METAL, 0.55f, 0.0f, 0.35f);
        m.cyl(vec3{-0.52f, 0.0f, -0.10f}, vec3{-0.52f, 0.028f, -0.10f}, 0.058f, 0.052f, 14, true);
        m.st = S(0x4A5136, M_METAL, 0.58f, 0.0f, 0.25f);
        m.cyl(vec3{-0.52f, 0.02f, -0.10f}, vec3{-0.52f, 0.94f, -0.10f}, 0.023f, 0.019f, 12, true);
        m.st = S(0x2E3228, M_METAL, 0.5f, 0.0f, 0.5f);
        m.cyl(vec3{-0.52f, 0.925f, -0.10f}, vec3{-0.52f, 0.965f, -0.10f}, 0.028f, 0.028f, 12, true);
        m.st = S(0x4A5136, M_METAL, 0.58f, 0.0f, 0.25f);
        m.cyl(vec3{-0.52f, 0.96f, -0.10f}, vec3{-0.52f, 1.71f, -0.10f}, 0.017f, 0.013f, 12, true);
        m.st = S(0x2E3228, M_METAL, 0.5f, 0.0f, 0.5f);
        m.cyl(vec3{-0.52f, 1.685f, -0.10f}, vec3{-0.52f, 1.725f, -0.10f}, 0.024f, 0.024f, 12, true);
        m.st = S(0x4A5136, M_METAL, 0.58f, 0.0f, 0.25f);
        m.cyl(vec3{-0.52f, 1.72f, -0.10f}, vec3{-0.52f, 2.20f, -0.095f}, 0.011f, 0.008f, 10, true);
        std::vector<vec3> whip;
        whip.push_back(vec3{-0.52f, 2.19f, -0.095f});
        whip.push_back(vec3{-0.518f, 2.32f, -0.082f});
        whip.push_back(vec3{-0.514f, 2.42f, -0.060f});
        whip.push_back(vec3{-0.508f, 2.48f, -0.035f});
        whip.push_back(vec3{-0.504f, 2.50f, -0.020f});
        m.tube(whip, 0.0065f, 8);
        m.st = S(0x27271F, M_PLAIN, 0.7f, 0.0f, 0.0f);
        vec3 top = vec3{-0.52f, 1.70f, -0.10f};
        vec3 pegs[3] = { vec3{-0.66f, 0.0f, 0.50f}, vec3{-0.66f, 0.0f, -0.62f}, vec3{-0.33f, 0.0f, -0.68f} };
        for (int i = 0; i < 3; ++i) {
            vec3 g = vec3{pegs[i].x, 0.075f, pegs[i].z};
            vec3 mid = (top + g) * 0.5f - vec3{0.0f, 0.012f, 0.0f};
            std::vector<vec3> gw = { top, mid, g };
            m.tube(gw, 0.0032f, 5);
        }
        m.st = S(0x8E9088, M_METAL, 0.5f, 0.0f, 0.75f);
        for (int i = 0; i < 3; ++i) {
            vec3 p = pegs[i];
            m.cyl(vec3{p.x, -0.02f, p.z}, vec3{p.x, 0.10f, p.z}, 0.011f, 0.007f, 10, true);
        }
        m.st = S(0x40462F, M_METAL, 0.6f, 0.0f, 0.2f);
        m.roundBox(vec3{-0.512f, 1.06f, -0.10f}, vec3{0.030f, 0.045f, 0.032f}, 0.006f);
    }

    m.X = X0;
}

static void dsJerrycan(MB &m, int seed)
{
  if (NightMesh::append<grid_placed_dsJerrycan>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;

    auto olive = S(0x4F5A2A, M_METAL, 0.58f, 0.0f, 0.25f);
    auto rustA = S(0x7A3B1B, M_METAL, 0.88f, 0.0f, 0.05f);
    auto rustB = S(0x5C2D14, M_METAL, 0.92f, 0.0f, 0.0f);
    auto steel = S(0x8C8F8A, M_METAL, 0.50f, 0.0f, 0.85f);
    auto rubber = S(0x181815, M_RUBBER, 0.90f, 0.0f, 0.0f);

    m.st = olive;
    m.roundBox(vec3{0.0f, 0.212f, 0.0f}, vec3{0.079f, 0.212f, 0.165f}, 0.024f);

    for (int si = 0; si < 2; ++si) {
        float sz = si ? 1.0f : -1.0f;
        m.box(vec3{0.0f, 0.212f, sz * 0.1675f}, vec3{0.011f, 0.188f, 0.006f});
    }
    m.box(vec3{0.0f, 0.424f, 0.0f}, vec3{0.010f, 0.006f, 0.150f});
    m.box(vec3{0.0f, 0.0065f, 0.0f}, vec3{0.011f, 0.0065f, 0.160f});

    for (int si = 0; si < 2; ++si) {
        float sz = si ? 1.0f : -1.0f;
        for (int k = 0; k < 3; ++k) {
            float y = 0.075f + 0.1375f * (float)k;
            m.cyl(vec3{0.0f, y, sz * 0.1730f}, vec3{0.0f, y, sz * 0.1750f}, 0.0044f, 0.0030f, 8, true);
        }
    }
    {
        float tz[4] = {-0.115f, -0.040f, 0.040f, 0.115f};
        for (int k = 0; k < 4; ++k) {
            m.cyl(vec3{0.0f, 0.4292f, tz[k]}, vec3{0.0f, 0.4330f, tz[k]}, 0.0044f, 0.0030f, 8, true);
        }
    }

    for (int si = 0; si < 2; ++si) {
        float sx = si ? 1.0f : -1.0f;
        for (int ai = 0; ai < 2; ++ai) {
            float ang = ai ? -PI * 0.25f : PI * 0.25f;
            float thick = ai ? 0.0071f : 0.0075f;
            float ha = 0.192f + r.r(-0.004f, 0.003f);
            float hb = 0.025f + r.r(-0.002f, 0.002f);
            m.X = X0 * mTrans(vec3{sx * 0.0775f, 0.2125f, 0.0f}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, ang));
            m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{thick, ha, hb}, 12, 8);
        }
    }
    m.X = X0;

    m.X = X0 * mTrans(vec3{0.079f, 0.085f, -0.050f}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, r.r(-0.3f, 0.3f)));
    m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{0.004f, 0.048f, 0.034f}, 10, 6);
    m.X = X0 * mTrans(vec3{-0.079f, 0.335f, 0.045f}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, r.r(-0.3f, 0.3f)));
    m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{0.004f, 0.042f, 0.030f}, 10, 6);
    m.X = X0;

    float hx[3] = {-0.062f, -0.032f, -0.002f};
    for (int i = 0; i < 3; ++i) {
        for (int si = 0; si < 2; ++si) {
            float sz = si ? 1.0f : -1.0f;
            m.cyl(vec3{hx[i], 0.413f, sz * 0.136f}, vec3{hx[i], 0.431f, sz * 0.136f}, 0.010f, 0.010f, 8, true);
        }
    }
    for (int i = 0; i < 3; ++i) {
        float x = hx[i];
        std::vector<vec3> pts;
        pts.push_back(vec3{x, 0.419f, -0.136f});
        pts.push_back(vec3{x, 0.441f, -0.140f});
        pts.push_back(vec3{x, 0.4565f, -0.137f});
        pts.push_back(vec3{x, 0.4625f, -0.124f});
        pts.push_back(vec3{x, 0.4625f, 0.124f});
        pts.push_back(vec3{x, 0.4565f, 0.137f});
        pts.push_back(vec3{x, 0.441f, 0.140f});
        pts.push_back(vec3{x, 0.419f, 0.136f});
        m.tube(pts, 0.0075f, 8);
    }

    m.st = olive;
    m.cyl(vec3{0.044f, 0.408f, 0.0f}, vec3{0.044f, 0.431f, 0.0f}, 0.030f, 0.030f, 16, true);
    m.cyl(vec3{0.044f, 0.430f, 0.0f}, vec3{0.044f, 0.444f, 0.0f}, 0.020f, 0.020f, 16, false);
    m.st = rubber;
    m.cyl(vec3{0.044f, 0.443f, 0.0f}, vec3{0.044f, 0.4465f, 0.0f}, 0.026f, 0.026f, 16, true);
    m.st = olive;
    m.cyl(vec3{0.044f, 0.446f, 0.0f}, vec3{0.044f, 0.456f, 0.0f}, 0.0255f, 0.0235f, 16, true);

    m.box(vec3{0.0355f, 0.4445f, -0.024f}, vec3{0.003f, 0.0175f, 0.0028f});
    m.box(vec3{0.0525f, 0.4445f, -0.024f}, vec3{0.003f, 0.0175f, 0.0028f});
    m.box(vec3{0.044f, 0.437f, 0.026f}, vec3{0.0085f, 0.010f, 0.0026f});

    m.st = steel;
    m.cyl(vec3{0.0315f, 0.459f, -0.024f}, vec3{0.0565f, 0.459f, -0.024f}, 0.003f, 0.003f, 10, true);
    m.box(vec3{0.044f, 0.460f, 0.002f}, vec3{0.0075f, 0.0045f, 0.031f});
    m.box(vec3{0.044f, 0.4495f, 0.030f}, vec3{0.0065f, 0.0065f, 0.0027f});
    m.cyl(vec3{0.035f, 0.4615f, 0.032f}, vec3{0.053f, 0.4615f, 0.032f}, 0.0032f, 0.0032f, 10, true);

    for (int si = 0; si < 2; ++si) {
        float sx = si ? 1.0f : -1.0f;
        {
            float py = 0.046f + r.r(0.0f, 0.006f);
            float pz = r.r(-0.105f, 0.105f);
            float ry = 0.008f + r.r(0.0f, 0.009f);
            float rz = 0.007f + r.r(0.0f, 0.010f);
            float ang = r.r(-0.8f, 0.8f);
            m.st = r.chance(0.5f) ? rustA : rustB;
            m.X = X0 * mTrans(vec3{sx * 0.079f, py, pz}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, ang));
            m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0028f, ry, rz}, 8, 4);
        }
        {
            float py = 0.373f + r.r(0.0f, 0.005f);
            float pz = r.r(-0.110f, 0.110f);
            float ry = 0.008f + r.r(0.0f, 0.010f);
            float rz = 0.007f + r.r(0.0f, 0.009f);
            float ang = r.r(-0.8f, 0.8f);
            m.st = r.chance(0.5f) ? rustA : rustB;
            m.X = X0 * mTrans(vec3{sx * 0.079f, py, pz}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, ang));
            m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0028f, ry, rz}, 8, 4);
        }
        {
            float py = 0.2125f + r.r(-0.015f, 0.015f);
            float pz = (si == 0 ? -1.0f : 1.0f) * (0.117f + r.r(0.0f, 0.006f));
            float ry = 0.032f + r.r(0.0f, 0.013f);
            float rz = 0.004f + r.r(0.0f, 0.003f);
            float ang = r.r(-0.15f, 0.15f);
            m.st = r.chance(0.5f) ? rustA : rustB;
            m.X = X0 * mTrans(vec3{sx * 0.079f, py, pz}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, ang));
            m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0028f, ry, rz}, 8, 4);
        }
    }
    for (int si = 0; si < 2; ++si) {
        float sz = si ? 1.0f : -1.0f;
        float nx = (r.i(2) ? 1.0f : -1.0f) * (0.030f + r.r(0.0f, 0.006f));
        float ny = 0.060f + r.r(0.0f, 0.010f);
        float ax = 0.011f + r.r(0.0f, 0.003f);
        float ay = 0.009f + r.r(0.0f, 0.008f);
        float ang = r.r(-0.6f, 0.6f);
        m.st = r.chance(0.5f) ? rustA : rustB;
        m.X = X0 * mTrans(vec3{nx, ny, sz * 0.165f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, ang));
        m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{ax, ay, 0.0028f}, 8, 4);
    }
    m.X = X0;
}

static void dsDuffel(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsDuffel>(m, uint32_t(seed))) return;
  Rng r(seed);
  const mat4 X0 = m.X;
  const float HL = 0.335f, YC = 0.128f, HY = 0.128f, HZ = 0.150f;
  const float p1 = r.r(0.0f, TAU), p2 = r.r(0.0f, TAU), p3 = r.r(0.0f, TAU);
  const float fA = r.r(0.0060f, 0.0074f), fB = r.r(0.0026f, 0.0034f);
  const float sagK = r.r(0.040f, 0.048f);

  auto surf = [&](float u, float th) -> vec3 {
    u = clampf(u, -1.0f, 1.0f);
    float au = std::fabs(u);
    float R = std::sqrt(std::max(0.0f, 1.0f - au * au * au * au));
    float mid = 1.0f - u * u;
    float cs = std::cos(th), sn = std::sin(th);
    float ysb = (cs >= 0.0f ? 1.0f : -1.0f) * std::pow(std::fabs(cs), cs >= 0.0f ? 0.78f : 0.66f);
    float zsb = (sn >= 0.0f ? 1.0f : -1.0f) * std::pow(std::fabs(sn), 0.76f);
    float zipW = clampf((std::fabs(th) - 0.085f) / 0.14f, 0.0f, 1.0f);
    float dU = std::fabs(au - 0.40f), dT = std::fabs(std::fabs(th) - 0.38f);
    float ancM = clampf(std::sqrt(dU * dU + 0.16f * dT * dT) / 0.12f, 0.0f, 1.0f);
    float dPkU = std::max(std::fabs(u) - 0.44f, 0.0f);
    float dPkT = std::max(std::fabs(std::fabs(th) - PI * 0.5f) - 0.63f, 0.0f);
    float pkM = clampf(std::sqrt(dPkU * dPkU + 0.10f * dPkT * dPkT) / 0.12f, 0.0f, 1.0f);
    float wrF = (0.16f + 0.84f * zipW) * (0.16f + 0.84f * ancM) * (0.16f + 0.84f * pkM);
    wrF *= 0.35f + 0.65f * (0.5f + 0.5f * ysb);
    float wr = fA * std::sin(7.0f * PI * u + 0.9f * std::sin(2.0f * th + p1) + p2);
    wr += fB * std::sin(10.0f * PI * u + 1.3f * std::cos(th + p3));
    wr += 0.0020f * std::sin(4.0f * th + 9.0f * u + p1) * std::cos(3.0f * th - 7.0f * u + p2);
    float gEnd = std::exp(-std::pow((au - 0.84f) / 0.13f, 2.0f));
    wr += 0.0042f * gEnd * std::sin(5.0f * th + 6.0f * u + p3);
    wr *= wrF * (0.35f + 0.65f * R);
    float rl = std::sqrt(ysb * ysb + zsb * zsb) + 1e-5f;
    float sag = sagK * std::pow(std::max(mid, 0.0f), 1.5f);
    float yy = YC + ysb * HY * R - sag * std::max(ysb, 0.0f) + wr * (ysb / rl);
    float zz = zsb * HZ * R * (1.0f + 0.07f * mid) + wr * (zsb / rl);
    return vec3{HL * u, std::max(yy, 0.0f), zz};
  };
  auto frame = [&](float u, float th, vec3 &p, vec3 &n) {
    p = surf(u, th);
    vec3 tu = surf(u + 0.008f, th) - surf(u - 0.008f, th);
    vec3 tt = surf(u, th + 0.01f) - surf(u, th - 0.01f);
    vec3 cr = cross(tt, tu);
    n = (len(cr) > 1e-7f) ? norm(cr) : vec3{0.0f, 1.0f, 0.0f};
  };

  m.st = S(0x4B4A36, M_CLOTH, 0.90f);
  const int NU = 32, NT = 26, CW = NT + 1;
  std::vector<vec3> pg((NU + 1) * CW);
  for (int i = 0; i <= NU; i++) {
    float u = -1.0f + 2.0f * (float)i / (float)NU;
    for (int j = 0; j <= NT; j++)
      pg[i * CW + j] = surf(u, TAU * (float)j / (float)NT);
  }
  for (int i = 0; i < NU; i++)
    for (int j = 0; j < NT; j++)
      m.quad(pg[i * CW + j], pg[i * CW + j + 1],
             pg[(i + 1) * CW + j + 1], pg[(i + 1) * CW + j]);

  m.st = S(0x3E3D2B, M_CLOTH, 0.85f);
  for (int e = -1; e <= 1; e += 2) {
    std::vector<vec3> lp;
    const int NS = 10;
    for (int i = 0; i <= NS; i++) {
      float th = TAU * (float)(i % NS) / (float)NS;
      vec3 p, n;
      frame((float)e * 0.80f, th, p, n);
      lp.push_back(p + n * 0.0012f);
    }
    m.tube(lp, 0.0045f, 5);
  }

  const float ZU = 0.62f;
  const int ZN = 15, ZC = 5;
  m.st = S(0x3A392A, M_CLOTH, 0.85f);
  std::vector<vec3> zp((ZN + 1) * ZC);
  for (int i = 0; i <= ZN; i++) {
    float u = -ZU + 2.0f * ZU * (float)i / (float)ZN;
    for (int c = 0; c < ZC; c++) {
      float th = -0.075f + 0.15f * (float)c / (float)(ZC - 1);
      float q = th / 0.075f;
      float off = 0.0040f * (1.0f - q * q) - 0.0010f;
      zp[i * ZC + c] = surf(u, th) + vec3{0.0f, off, 0.0f};
    }
  }
  for (int i = 0; i < ZN; i++)
    for (int c = 0; c < ZC - 1; c++)
      m.quad(zp[i * ZC + c], zp[i * ZC + c + 1],
             zp[(i + 1) * ZC + c + 1], zp[(i + 1) * ZC + c]);

  m.st = S(0xA88B4A, M_METAL, 0.5f, 0.0f, 0.9f);
  std::vector<vec3> tth;
  for (int i = 0; i <= 15; i++) {
    float u = -ZU + 2.0f * ZU * (float)i / 15.0f;
    vec3 p = surf(u, 0.0f);
    tth.push_back(p + vec3{0.0f, 0.0070f, 0.0f});
  }
  m.tube(tth, 0.0055f, 5);

  for (int sg = -1; sg <= 1; sg += 2) {
    float x = 0.036f * (float)sg;
    vec3 tp = surf(x / HL, 0.0f);
    m.st = S(0x4C4A42, M_METAL, 0.55f, 0.0f, 0.85f);
    m.roundBox(vec3{x, tp.y + 0.0115f, 0.0f}, vec3{0.015f, 0.0085f, 0.011f}, 0.0045f);
    float xp = 0.064f * (float)sg;
    vec3 tq = surf(xp / HL, 0.0f);
    m.box(vec3{xp, tq.y + 0.0062f, 0.0f}, vec3{0.016f, 0.0038f, 0.0072f});
  }

  const float UH = 0.40f, THH = 0.38f;
  const float lifts[2] = { 0.0635f + r.r(0.0f, 0.0025f), 0.0605f + r.r(0.0f, 0.0025f) };
  const float bows[2] = { -0.0065f + r.r(-0.001f, 0.001f), 0.0045f + r.r(-0.001f, 0.001f) };
  const int HN = 14;
  for (int h = 0; h < 2; h++) {
    float thh = (h == 0) ? -THH : THH;
    vec3 A = surf(-UH, thh), B = surf(UH, thh);
    std::vector<vec3> hp;
    hp.reserve(HN + 1);
    for (int i = 0; i <= HN; i++) {
      float t = (float)i / (float)HN;
      float st = std::sin(PI * t);
      float x = A.x + (B.x - A.x) * t;
      float y = A.y + (B.y - A.y) * t + lifts[h] * std::pow(std::max(st, 0.0f), 0.85f);
      float z = A.z + (B.z - A.z) * t + bows[h] * st;
      hp.push_back(vec3{x, y, z});
    }
    m.st = S(0x44422F, M_CLOTH, 0.8f);
    m.tube(hp, 0.0115f, 7);
    std::vector<vec3> gp;
    for (int i = 4; i <= HN - 4; i++) gp.push_back(hp[i]);
    m.st = S(0x38372A, M_CLOTH, 0.82f);
    m.tube(gp, 0.0150f, 7);
  }

  for (int su = -1; su <= 1; su += 2) {
    for (int st2 = -1; st2 <= 1; st2 += 2) {
      vec3 g[3][3], nrm[3][3];
      for (int a = 0; a < 3; a++) {
        float u = (float)su * UH + ((float)a - 1.0f) * 0.075f;
        for (int b = 0; b < 3; b++) {
          float th = (float)st2 * THH + ((float)b - 1.0f) * 0.075f;
          vec3 p, n;
          frame(u, th, p, n);
          float off = 0.0006f + 0.0040f * (1.0f - std::max(std::fabs((float)a - 1.0f), std::fabs((float)b - 1.0f)));
          g[a][b] = p + n * off;
          nrm[a][b] = n;
        }
      }
      m.st = S(0x454430, M_CLOTH, 0.82f);
      for (int a = 0; a < 2; a++)
        for (int b = 0; b < 2; b++)
          m.quad(g[a][b], g[a][b + 1], g[a + 1][b + 1], g[a + 1][b]);
      int ao = (su > 0) ? 2 : 0;
      m.st = S(0xA88B4A, M_METAL, 0.5f, 0.0f, 0.9f);
      m.ball(g[ao][1] + nrm[ao][1] * 0.0030f, vec3{0.0042f, 0.0042f, 0.0042f}, 6, 4);
    }
  }

  auto addPocket = [&](float thc) {
    const int PU = 8, PT = 5, PW = PT + 1;
    const float uhl = 0.36f, halfw = 0.55f;
    std::vector<vec3> pp((PU + 1) * PW);
    for (int i = 0; i <= PU; i++) {
      float a = 2.0f * (float)i / (float)PU - 1.0f;
      for (int j = 0; j <= PT; j++) {
        float b = 2.0f * (float)j / (float)PT - 1.0f;
        float s = std::pow(std::fabs(a), 4.0f) + std::pow(std::fabs(b), 4.0f);
        float sc = (s > 1.0f) ? std::pow(s, -0.25f) : 1.0f;
        float aa = a * sc, bb = b * sc;
        float ss = std::pow(std::fabs(aa), 4.0f) + std::pow(std::fabs(bb), 4.0f);
        vec3 p, n;
        frame(uhl * aa, thc + halfw * bb, p, n);
        float off = 0.0042f * std::pow(std::max(0.0f, 1.0f - ss), 0.6f);
        pp[i * PW + j] = p + n * off;
      }
    }
    m.st = S(0x474631, M_CLOTH, 0.88f);
    for (int i = 0; i < PU; i++)
      for (int j = 0; j < PT; j++)
        m.quad(pp[i * PW + j], pp[i * PW + j + 1],
               pp[(i + 1) * PW + j + 1], pp[(i + 1) * PW + j]);
    m.st = S(0x3E3D2B, M_CLOTH, 0.85f);
    std::vector<vec3> ol;
    const int OK = 18;
    for (int k = 0; k <= OK; k++) {
      float t = TAU * (float)(k % OK) / (float)OK;
      float c = std::cos(t), s2 = std::sin(t);
      float a = (c >= 0.0f ? 1.0f : -1.0f) * std::sqrt(std::fabs(c));
      float b = (s2 >= 0.0f ? 1.0f : -1.0f) * std::sqrt(std::fabs(s2));
      vec3 p, n;
      frame(uhl * a, thc + halfw * b, p, n);
      ol.push_back(p + n * 0.0012f);
    }
    m.tube(ol, 0.0022f, 4);
    std::vector<vec3> fl;
    float dir = (thc > 0.0f) ? 1.0f : -1.0f;
    for (int k = 0; k <= 8; k++) {
      float aa = -0.78f + 1.56f * (float)k / 8.0f;
      float bb = -0.35f * dir;
      float ss = std::pow(std::fabs(aa), 4.0f) + std::pow(std::fabs(bb), 4.0f);
      vec3 p, n;
      frame(uhl * aa, thc + halfw * bb, p, n);
      float off = 0.0042f * std::pow(std::max(0.0f, 1.0f - ss), 0.6f) + 0.0007f;
      fl.push_back(p + n * off);
    }
    m.tube(fl, 0.0018f, 4);
  };
  addPocket(PI * 0.5f);
  addPocket(-PI * 0.5f);

  m.st = S(0xA88B4A, M_METAL, 0.5f, 0.0f, 0.9f);
  vec3 att[2];
  for (int e = -1; e <= 1; e += 2) {
    vec3 p, n;
    frame((float)e * 0.975f, 0.0f, p, n);
    vec3 t1 = norm(cross(n, vec3{0.0f, 1.0f, 0.0f}));
    vec3 t2 = norm(cross(n, t1));
    vec3 c = p + n * 0.001f;
    std::vector<vec3> ring;
    for (int i = 0; i < 10; i++) {
      float a = TAU * (float)i / 10.0f;
      ring.push_back(c + (t1 * std::cos(a) + t2 * std::sin(a)) * 0.016f);
    }
    ring.push_back(ring[0]);
    m.tube(ring, 0.0036f, 5);
    att[e < 0 ? 0 : 1] = c + t2 * 0.0192f;
  }

  std::vector<vec3> ctrl;
  ctrl.reserve(16);
  ctrl.push_back(att[0]);
  ctrl.push_back(vec3{-0.342f, 0.112f, 0.020f});
  ctrl.push_back(vec3{-0.347f, 0.072f, 0.052f});
  ctrl.push_back(vec3{-0.346f, 0.034f, 0.088f});
  ctrl.push_back(vec3{-0.330f, 0.006f, 0.125f});
  ctrl.push_back(vec3{-0.235f, 0.0015f, 0.145f});
  ctrl.push_back(vec3{-0.110f, 0.0015f, 0.147f});
  for (int k = (int)ctrl.size() - 1; k >= 1; k--) {
    vec3 q = ctrl[k];
    ctrl.push_back(vec3{-q.x, q.y, q.z});
  }
  ctrl.push_back(att[1]);

  auto smoothPath = [&](std::vector<vec3> p, int it) {
    for (int k = 0; k < it; k++) {
      std::vector<vec3> q;
      q.reserve(p.size() * 2);
      q.push_back(p.front());
      for (size_t i = 0; i + 1 < p.size(); i++) {
        q.push_back(lerp(p[i], p[i + 1], 0.25f));
        q.push_back(lerp(p[i], p[i + 1], 0.75f));
      }
      q.push_back(p.back());
      p.swap(q);
    }
    return p;
  };
  std::vector<vec3> sp = smoothPath(ctrl, 2);
  m.st = S(0x44422F, M_CLOTH, 0.8f);
  for (size_t i = 0; i + 1 < sp.size(); i++) {
    vec3 a0 = sp[i] - vec3{0.0f, 0.0f, 0.015f};
    vec3 b0 = sp[i] + vec3{0.0f, 0.0f, 0.015f};
    vec3 a1 = sp[i + 1] - vec3{0.0f, 0.0f, 0.015f};
    vec3 b1 = sp[i + 1] + vec3{0.0f, 0.0f, 0.015f};
    m.quad(a0, b0, b1, a1);
    m.quad(a1, b1, b0, a0);
  }

  m.st = S(0x38372A, M_CLOTH, 0.82f);
  m.roundBox(vec3{0.0f, 0.014f, 0.147f}, vec3{0.078f, 0.014f, 0.023f}, 0.009f);
  m.st = S(0x54524A, M_METAL, 0.55f, 0.0f, 0.75f);
  m.roundBox(vec3{0.190f, 0.0085f, 0.1455f}, vec3{0.020f, 0.0085f, 0.021f}, 0.006f);

  m.X = X0;
}

static void dsBrokenColumn(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsBrokenColumn>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;

    const Finish cCol = S(0xa9a69e, M_STONE, 0.88f);
    const Finish cDark = S(0x8f8b83, M_STONE, 0.92f);
    const Finish cSlab = S(0x96938c, M_STONE, 0.90f);
    const Finish cChunk = S(0x9f9b93, M_STONE, 0.90f);
    const Finish cAgg = S(0x7e766b, M_STONE, 0.90f);
    const Finish cSteel = S(0x5b4a3d, M_METAL, 0.62f, 0.0f, 0.65f);
    const Finish cSteel2 = S(0x6a5c50, M_METAL, 0.56f, 0.0f, 0.55f);

    auto T = [&](vec3 p, vec3 ax, float a) {
        m.X = X0 * mTrans(p) * mQuat(qaxis(ax, a));
    };
    auto TB = [&](vec3 p, vec3 h, vec3 ax, float a) {
        T(p, ax, a);
        m.box(vec3{0, 0, 0}, h);
    };

    // Fundamentplatte und Sockel
    m.st = cSlab;
    m.roundBox(vec3{0, 0.08f, 0}, vec3{0.68f, 0.08f, 0.68f}, 0.03f);
    m.roundBox(vec3{0, 0.21f, 0}, vec3{0.30f, 0.05f, 0.30f}, 0.018f);

    // Schaft 0.4 x 0.4 m von 0.26 bis 1.08
    m.st = cCol;
    m.box(vec3{0, 0.67f, 0}, vec3{0.2f, 0.41f, 0.2f});
    m.box(vec3{0, 0.60f, 0}, vec3{0.202f, 0.011f, 0.202f});
    m.box(vec3{0, 0.80f, 0}, vec3{0.202f, 0.011f, 0.202f});
    m.box(vec3{0, 1.00f, 0}, vec3{0.202f, 0.011f, 0.202f});

    // Schraeg und grob gezackt gebrochener Kopf (Hoehenfeld 4x4)
    const float yb = 1.08f;
    float xs[4], zs[4], H[4][4];
    for (int i = 0; i < 4; ++i) {
        xs[i] = -0.2f + 0.4f * (float)i / 3.0f;
        zs[i] = xs[i];
    }
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            H[i][j] = clampf(1.22f + 0.62f * (xs[i] + 0.2f) + 0.14f * zs[j] + r.r(-0.07f, 0.07f),
                             1.12f, 1.60f);

    auto hTri = [&](float x, float z) -> float {
        int i = 0, j = 0;
        while (i < 2 && x > xs[i + 1]) ++i;
        while (j < 2 && z > zs[j + 1]) ++j;
        float u = clampf((x - xs[i]) / (xs[i + 1] - xs[i]), 0.0f, 1.0f);
        float v = clampf((z - zs[j]) / (zs[j + 1] - zs[j]), 0.0f, 1.0f);
        float Ha = H[i][j], Hb = H[i][j + 1], Hc = H[i + 1][j + 1], Hd = H[i + 1][j];
        if (v >= u) return Ha + (Hc - Hb) * u + (Hb - Ha) * v;
        return Ha + (Hd - Ha) * u + (Hc - Hd) * v;
    };

    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) {
            vec3 a{xs[i], H[i][j], zs[j]};
            vec3 b{xs[i], H[i][j + 1], zs[j + 1]};
            vec3 c{xs[i + 1], H[i + 1][j + 1], zs[j + 1]};
            vec3 d{xs[i + 1], H[i + 1][j], zs[j]};
            m.quad(a, b, c, d);
        }
    for (int k = 0; k < 3; ++k) {
        m.quad(vec3{-0.2f, yb, zs[k]}, vec3{-0.2f, yb, zs[k + 1]},
               vec3{-0.2f, H[0][k + 1], zs[k + 1]}, vec3{-0.2f, H[0][k], zs[k]});
        m.quad(vec3{xs[k], yb, 0.2f}, vec3{xs[k + 1], yb, 0.2f},
               vec3{xs[k + 1], H[k + 1][3], 0.2f}, vec3{xs[k], H[k][3], 0.2f});
        m.quad(vec3{0.2f, yb, zs[k + 1]}, vec3{0.2f, yb, zs[k]},
               vec3{0.2f, H[3][k], zs[k]}, vec3{0.2f, H[3][k + 1], zs[k + 1]});
        m.quad(vec3{xs[k + 1], yb, -0.2f}, vec3{xs[k], yb, -0.2f},
               vec3{xs[k], H[k][0], -0.2f}, vec3{xs[k + 1], H[k + 1][0], -0.2f});
    }

    // Lose Bruchstuecke auf der Bruchflaeche und Zuschlagskoerner
    m.st = cDark;
    int vi[3] = {2, 2, 1}, vj[3] = {1, 2, 2};
    for (int k = 0; k < 3; ++k) {
        vec3 p{xs[vi[k]], H[vi[k]][vj[k]] + 0.012f, zs[vj[k]]};
        TB(p, vec3{r.r(0.04f, 0.06f), r.r(0.03f, 0.045f), r.r(0.035f, 0.055f)},
           vec3{r.r(-0.5f, 0.5f), 1, r.r(-0.5f, 0.5f)}, r.r(0.3f, 0.7f));
    }
    m.st = cAgg;
    int ai[6] = {0, 1, 1, 2, 3, 2}, aj[6] = {1, 0, 3, 1, 2, 2};
    for (int k = 0; k < 6; ++k) {
        TB(vec3{xs[ai[k]], H[ai[k]][aj[k]] + 0.002f, zs[aj[k]]},
           vec3{r.r(0.01f, 0.016f), r.r(0.008f, 0.014f), r.r(0.01f, 0.016f)},
           vec3{0, 1, 0}, r.r(0.0f, 3.0f));
    }

    // 8 Bewehrungsstaebe: beginnen 10 cm unter der Bruchflaeche, ragen <= 45 cm heraus, biegen nach aussen
    m.X = X0;
    m.st = cSteel;
    float bxp[8] = {-0.13f, 0.13f, -0.13f, 0.13f, 0.13f, -0.13f, 0.0f, 0.0f};
    float bzp[8] = {-0.13f, -0.13f, 0.13f, 0.13f, 0.0f, 0.0f, -0.13f, 0.13f};
    float bh[8], bP[8], bB[8];
    vec3 bdir[8], bsd[8];
    for (int k = 0; k < 8; ++k) {
        float bx = bxp[k], bz = bzp[k];
        float h = hTri(bx, bz);
        float P = r.r(0.33f, 0.41f);
        float yt = h + P;
        if (yt > 1.88f) { yt = 1.88f; P = yt - h; }
        bh[k] = h; bP[k] = P;
        vec3 d = norm(vec3{bx + r.r(-0.05f, 0.05f), 0, bz + r.r(-0.05f, 0.05f)});
        bdir[k] = d;
        bB[k] = r.r(0.80f, 1.15f);
        bsd[k] = norm(vec3{-d.z, 0, d.x}) * r.r(-1.0f, 1.0f);
    }
    auto barPos = [&](int k, float y) -> vec3 {
        float f = clampf((y - bh[k]) / bP[k], 0.0f, 1.0f);
        float o, s;
        if (f < 0.35f) { float t = f / 0.35f; o = 0.015f * t * t; s = 0.0f; }
        else if (f < 0.70f) { float t = (f - 0.35f) / 0.35f; o = 0.015f + 0.035f * t; s = 0.010f * t; }
        else { float t = (f - 0.70f) / 0.30f; o = 0.050f + 0.115f * t; s = 0.010f + 0.020f * t; }
        o *= bB[k]; s *= bB[k];
        return vec3{bxp[k] + bdir[k].x * o + bsd[k].x * s, y,
                    bzp[k] + bdir[k].z * o + bsd[k].z * s};
    };
    for (int k = 0; k < 8; ++k) {
        float bx = bxp[k], bz = bzp[k];
        float h = bh[k], P = bP[k];
        std::vector<vec3> pts;
        pts.push_back(vec3{bx, h - 0.10f, bz});
        pts.push_back(vec3{bx, h + 0.01f, bz});
        pts.push_back(barPos(k, h + 0.35f * P));
        pts.push_back(barPos(k, h + 0.58f * P));
        pts.push_back(barPos(k, h + 0.78f * P));
        pts.push_back(barPos(k, h + 0.92f * P));
        pts.push_back(barPos(k, h + P));
        m.tube(pts, 0.0095f, 8);
    }

    // Drei Buegel: laufen exakt durch die Staebe und stecken im Beton der Hochseite
    m.st = cSteel2;
    const int ord[9] = {0, 6, 1, 4, 3, 7, 2, 5, 0};
    float yh[3] = {1.28f, 1.36f, 1.44f};
    for (int s = 0; s < 3; ++s) {
        std::vector<vec3> ring;
        for (int k = 0; k < 9; ++k)
            ring.push_back(barPos(ord[k], yh[s] + r.r(-0.006f, 0.006f)));
        m.tube(ring, 0.0065f, 8);
    }

    // Abgeplatzte Kanten mit freiliegendem Stahl: 4 Stellen, je unterhalb der lokalen Bruchkante
    const int csx[4] = {1, -1, 1, -1};
    const int csz[4] = {1, 1, -1, -1};
    for (int s = 0; s < 4; ++s) {
        int sx = csx[s], sz = csz[s];
        float yc = H[sx > 0 ? 3 : 0][sz > 0 ? 3 : 0] - r.r(0.30f, 0.38f);
        m.st = cDark;
        for (int f = 0; f < 2; ++f)
            for (int q = 0; q < 2; ++q) {
                float yy = yc + (q == 0 ? -0.055f : 0.055f) + r.r(-0.015f, 0.015f);
                float inw = r.r(0.035f, 0.075f);
                float hy = r.r(0.05f, 0.085f);
                float hw = r.r(0.03f, 0.055f);
                if (f == 0) {
                    vec3 c{sx * 0.2f, yy, sz * (0.2f - inw)};
                    T(c, vec3{1, 0, 0}, r.r(-0.35f, 0.35f));
                    m.box(vec3{0, 0, 0}, vec3{0.004f, hy, hw});
                } else {
                    vec3 c{sx * (0.2f - inw), yy, sz * 0.2f};
                    T(c, vec3{0, 0, 1}, r.r(-0.35f, 0.35f));
                    m.box(vec3{0, 0, 0}, vec3{hw, hy, 0.004f});
                }
            }
        m.st = cSteel;
        T(vec3{sx * 0.196f, yc, sz * 0.196f}, vec3{1, 0.2f, 0.7f}, r.r(-0.20f, 0.20f));
        m.box(vec3{0, 0, 0}, vec3{0.012f, 0.16f, 0.012f});
        m.st = cDark;
        TB(vec3{sx * 0.195f, yc + r.r(-0.06f, 0.06f), sz * 0.195f},
           vec3{0.024f, r.r(0.03f, 0.05f), 0.024f}, vec3{0.3f, 1, 0.5f}, r.r(0.3f, 0.8f));
        m.st = cAgg;
        for (int q = 0; q < 2; ++q) {
            float yy = yc + r.r(-0.11f, 0.11f);
            float inw = r.r(0.03f, 0.09f);
            if (q == 0) {
                TB(vec3{sx * 0.2f, yy, sz * (0.2f - inw)},
                   vec3{0.006f, 0.011f, 0.008f}, vec3{0, 1, 0}, r.r(0.0f, 3.0f));
            } else {
                TB(vec3{sx * (0.2f - inw), yy, sz * 0.2f},
                   vec3{0.008f, 0.011f, 0.006f}, vec3{0, 1, 0}, r.r(0.0f, 3.0f));
            }
        }
    }

    // Drei grosse Brocken
    m.st = cChunk;
    TB(vec3{0.46f, 0.265f, 0.32f}, vec3{0.165f, 0.105f, 0.125f}, vec3{0, 1, 0}, 0.55f);
    TB(vec3{0.45f, 0.36f, 0.30f}, vec3{0.10f, 0.065f, 0.095f}, vec3{0.35f, 1, 0.2f}, 0.45f);
    TB(vec3{0.38f, 0.23f, 0.39f}, vec3{0.075f, 0.07f, 0.06f}, vec3{0, 1, 0}, 1.0f);

    TB(vec3{-0.90f, 0.10f, 0.24f}, vec3{0.175f, 0.10f, 0.135f}, vec3{0, 1, 0}, -0.35f);
    TB(vec3{-0.89f, 0.185f, 0.19f}, vec3{0.11f, 0.06f, 0.095f}, vec3{1, 0.4f, 0.3f}, 0.35f);
    TB(vec3{-0.70f, 0.045f, 0.42f}, vec3{0.065f, 0.045f, 0.05f}, vec3{0, 1, 0}, 0.6f);

    TB(vec3{0.22f, 0.245f, -0.47f}, vec3{0.155f, 0.085f, 0.115f}, vec3{0, 1, 0}, 0.45f);
    TB(vec3{0.20f, 0.33f, -0.45f}, vec3{0.095f, 0.06f, 0.08f}, vec3{0.5f, 1, 0.3f}, 0.55f);
    TB(vec3{0.32f, 0.22f, -0.55f}, vec3{0.06f, 0.06f, 0.05f}, vec3{0, 1, 0}, -0.3f);

    // Kleine Splitter auf der Platte
    m.st = cChunk;
    TB(vec3{0.36f, 0.182f, 0.06f}, vec3{0.045f, 0.022f, 0.035f}, vec3{0, 1, 0}, 0.8f);
    TB(vec3{-0.30f, 0.178f, 0.42f}, vec3{0.04f, 0.018f, 0.03f}, vec3{0, 1, 0}, 1.9f);
    TB(vec3{0.30f, 0.175f, -0.28f}, vec3{0.035f, 0.015f, 0.045f}, vec3{0, 1, 0}, 0.2f);
    TB(vec3{-0.42f, 0.18f, -0.25f}, vec3{0.04f, 0.02f, 0.03f}, vec3{0, 1, 0}, 2.5f);
    TB(vec3{0.55f, 0.176f, -0.30f}, vec3{0.03f, 0.016f, 0.035f}, vec3{0, 1, 0}, 1.2f);

    // Zuschlagskoerner auf der Plattenoberflaeche
    const float peb[8][2] = {{0.38f, 0.40f}, {-0.35f, 0.12f}, {-0.42f, -0.40f}, {0.10f, 0.52f},
                             {-0.12f, -0.52f}, {0.48f, -0.62f}, {0.58f, 0.10f}, {-0.55f, -0.10f}};
    for (int k = 0; k < 8; ++k) {
        m.st = (k & 1) ? cAgg : cDark;
        float hx = r.r(0.012f, 0.022f), hy = r.r(0.009f, 0.014f), hz = r.r(0.012f, 0.022f);
        TB(vec3{peb[k][0], 0.16f + hy - 0.006f, peb[k][1]}, vec3{hx, hy, hz},
           vec3{0, 1, 0}, r.r(0.0f, 3.0f));
    }

    m.X = X0;
}

static void dsPillar(MB &m) {
  if (NightMesh::append<grid_placed_dsPillar>(m, 123u)) return; dsBrokenColumn(m, 3); }
static void dsVan(MB &m) {
  if (NightMesh::append<grid_placed_dsVan>(m, 123u)) return; dsBurntVan(m, 3); }
static void dsPost(MB &m) {
  if (NightMesh::append<grid_placed_dsPost>(m, 123u)) return;  // a table with a radio on it, petrol cans beside it
  const mat4 X = m.X;
  dsFieldRadio(m, 3);
  m.X = X * mTrans({.2f, 0, 1.3f}) * mQuat(qaxis({0, 1, 0}, .7f)), dsDuffel(m, 3);
  for (int i = 0; i < 2; i++) m.X = X * mTrans({-1.25f, 0, i * .55f - .2f}) * mQuat(qaxis({0, 1, 0}, i * 2.f + .4f)), dsJerrycan(m, 3 + i);
  m.X = X;
}
// Drafted by Gemini 4 Helium High.
static void dsSlabBroken(MB &m, unsigned seed) {
  if (NightMesh::append<grid_placed_dsSlabBroken>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;
    const float L = 2.2f, W = 1.4f, T = 0.18f;
    const float hx = L * 0.5f, hz = W * 0.5f;
    const float tilt = asinf(0.7f / L);
    const float cosT = cosf(tilt), sinT = sinf(tilt), tanT = sinT / cosT;
    const mat4 Xslab = X0 * mTrans(vec3{0.0f, hx * sinT, 0.0f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, tilt));
    const float slabBotAt = 0.0f;
    auto botYWorld = [&](float wx) { return wx * tanT + hx * sinT; };

    const int NX = 16, NZ = 10, NY = 3;
    // Jagged perimeter profiles
    float xMinP[NZ + 1][NY + 1], xMaxP[NZ + 1][NY + 1];
    float zMinP[NX + 1][NY + 1], zMaxP[NX + 1][NY + 1];
    float phA = r.r(0.0f, TAU), phB = r.r(0.0f, TAU), phC = r.r(0.0f, TAU);
    for (int k = 0; k <= NZ; ++k) {
        float v = float(k) / float(NZ);
        float z = lerp(-hz, hz, v);
        float backChip = (k > 1 && k < NZ - 1 && r.chance(0.45f)) ? r.r(0.01f, 0.042f) : 0.0f;
        if (k == 0 || k == NZ) backChip = r.r(0.03f, 0.075f);
        float frontSaw = -0.09f + 0.085f * sinf(v * 9.5f + phA) + 0.055f * cosf(v * 18.0f + phB) + r.r(-0.055f, 0.045f);
        float fBase = clampf(hx + frontSaw, hx - 0.25f, hx - 0.01f);
        if (k == 2 || k == 6) fBase = hx - r.r(0.0f, 0.012f);
        if (k == 4) fBase = clampf(fBase - 0.09f, hx - 0.26f, hx - 0.08f);
        for (int j = 0; j <= NY; ++j) {
            float jf = float(j) / float(NY);
            float bOff = (j == 0) ? 0.0f : r.r(-0.005f, 0.022f) + 0.014f * sinf(v * 12.0f + float(j));
            xMinP[k][j] = clampf(-hx + backChip + bOff, -hx, -hx + 0.12f);
            float fOff = (j == 0) ? 0.0f : (j == NY ? r.r(-0.035f, 0.028f) : r.r(-0.048f, 0.036f));
            xMaxP[k][j] = clampf(fBase + fOff + (jf * 0.012f - 0.006f), hx - 0.27f, hx);
        }
        (void)z;
    }
    for (int i = 0; i <= NX; ++i) {
        float u = float(i) / float(NX);
        float frontBias = u * u * 0.055f;
        float sL = 0.025f + frontBias + 0.032f * fabsf(sinf(u * 8.2f + phC)) + r.r(0.0f, 0.03f);
        float sR = 0.025f + frontBias + 0.032f * fabsf(cosf(u * 7.6f + phA)) + r.r(0.0f, 0.03f);
        if (i == 3 || i == 9) sL = 0.004f;
        if (i == 4 || i == 10) sR = 0.004f;
        for (int j = 0; j <= NY; ++j) {
            float jitter = (j == 0) ? 0.0f : r.r(-0.016f, 0.024f);
            zMinP[i][j] = clampf(-hz + sL + jitter, -hz, -hz + 0.14f);
            zMaxP[i][j] = clampf(hz - sR - jitter, hz - 0.14f, hz);
        }
    }

    // Build watertight slab vertex grid
    vec3 P[NX + 1][NZ + 1][NY + 1];
    float crackDip = 0.0f;
    auto evalCrack = [&](float x, float z) {
        float d1 = fabsf((z + 0.16f) - 0.38f * (x - 0.05f) - 0.06f * sinf(x * 6.0f));
        float d2 = fabsf((z - 0.24f) + 0.62f * (x - 0.28f) - 0.04f * cosf(x * 7.5f));
        float dip = 0.0f;
        if (x > -0.35f && d1 < 0.045f) dip = std::max(dip, (1.0f - d1 / 0.045f) * 0.010f);
        if (x > -0.05f && x < 0.85f && d2 < 0.038f) dip = std::max(dip, (1.0f - d2 / 0.038f) * 0.008f);
        return dip;
    };
    const float yRow[NY + 1] = {0.0f, 0.058f, 0.124f, T};
    for (int i = 0; i <= NX; ++i) {
        float u = float(i) / float(NX);
        for (int k = 0; k <= NZ; ++k) {
            float v = float(k) / float(NZ);
            for (int j = 0; j <= NY; ++j) {
                float x = lerp(xMinP[k][j], xMaxP[k][j], u);
                float z = lerp(zMinP[i][j], zMaxP[i][j], v);
                float y = yRow[j];
                if (j == NY) {
                    crackDip = evalCrack(x, z);
                    y += r.r(-0.004f, 0.004f) - crackDip;
                } else if (j == 0) {
                    if (i > 0) y += r.r(0.0f, 0.006f);
                } else {
                    y += r.r(-0.007f, 0.007f);
                }
                P[i][k][j] = vec3{x, y, z};
            }
        }
    }

    auto capPoly = [&](const vec3 *pts, int n, bool up) {
        if (n == 4) {
            if (up) m.quad(pts[0], pts[1], pts[2], pts[3]);
            else m.quad(pts[0], pts[3], pts[2], pts[1]);
        } else if (n == 6) {
            if (up) { m.quad(pts[0], pts[1], pts[2], pts[3]); m.quad(pts[0], pts[3], pts[4], pts[5]); }
            else { m.quad(pts[0], pts[3], pts[2], pts[1]); m.quad(pts[0], pts[5], pts[4], pts[3]); }
        } else if (n == 8) {
            if (up) {
                m.quad(pts[0], pts[1], pts[2], pts[3]);
                m.quad(pts[0], pts[3], pts[4], pts[5]);
                m.quad(pts[0], pts[5], pts[6], pts[7]);
            } else {
                m.quad(pts[0], pts[3], pts[2], pts[1]);
                m.quad(pts[0], pts[5], pts[4], pts[3]);
                m.quad(pts[0], pts[7], pts[6], pts[5]);
            }
        }
    };

    auto addChunk = [&](float cx, float cz, float baseY, float topY, float rx, float rz, int ns, bool threeRing, bool clampSlab) {
        vec3 b[8], md[8], t[8];
        float a0 = r.r(0.0f, TAU);
        float midF = r.r(0.38f, 0.62f);
        auto clampV = [&](vec3 &v, bool forceTop) {
            if (!clampSlab) return;
            float lim = botYWorld(v.x) + 0.014f;
            if (forceTop) v.y = std::min(std::max(topY, baseY + 0.02f), lim);
            else if (v.y > lim) v.y = lim;
            if (v.y < baseY) v.y = baseY;
        };
        for (int i = 0; i < ns; ++i) {
            float a = a0 + (float(i) + r.r(-0.18f, 0.18f)) * TAU / float(ns);
            float dx = cosf(a), dz = -sinf(a);
            float rb = r.r(0.76f, 1.06f), rm = r.r(0.90f, 1.16f), rt = r.r(0.64f, 0.96f);
            b[i] = vec3{cx + dx * rx * rb, baseY, cz + dz * rz * rb};
            md[i] = vec3{cx + dx * rx * rm, lerp(baseY, topY, midF) + r.r(-0.01f, 0.01f), cz + dz * rz * rm};
            t[i] = vec3{cx + dx * rx * rt, topY + r.r(-0.012f, 0.010f), cz + dz * rz * rt};
            clampV(md[i], false);
            clampV(t[i], true);
        }
        capPoly(b, ns, false);
        capPoly(t, ns, true);
        for (int i = 0; i < ns; ++i) {
            int n = (i + 1) % ns;
            if (threeRing) {
                m.quad(b[i], b[n], md[n], md[i]);
                m.quad(md[i], md[n], t[n], t[i]);
            } else {
                m.quad(b[i], b[n], t[n], t[i]);
            }
        }
    };

    // Draw concrete slab in tilted local frame
    m.X = Xslab;
    const auto stConc = S(0x8c8982, M_STONE, 0.89f);
    const auto stConcDark = S(0x737069, M_STONE, 0.92f);
    const auto stFracture = S(0x9f9a8f, M_STONE, 0.95f);
    const auto stCrack = S(0x47443f, M_STONE, 0.96f);

    for (int i = 0; i < NX; ++i) {
        for (int k = 0; k < NZ; ++k) {
            float xc = (P[i][k][NY].x + P[i + 1][k + 1][NY].x) * 0.5f;
            float zc = (P[i][k][NY].z + P[i + 1][k + 1][NY].z) * 0.5f;
            float cd = evalCrack(xc, zc);
            m.st = (cd > 0.004f) ? stCrack : ((i > NX - 4 || r.chance(0.22f)) ? stFracture : stConc);
            m.quad(P[i][k][NY], P[i][k + 1][NY], P[i + 1][k + 1][NY], P[i + 1][k][NY]);
            m.st = (i < 3 || r.chance(0.25f)) ? stConcDark : stConc;
            m.quad(P[i][k][0], P[i + 1][k][0], P[i + 1][k + 1][0], P[i][k + 1][0]);
        }
    }
    m.st = stFracture;
    for (int j = 0; j < NY; ++j) {
        for (int k = 0; k < NZ; ++k) {
            // Front (+X) and Rear (-X)
            m.quad(P[NX][k][j], P[NX][k][j + 1], P[NX][k + 1][j + 1], P[NX][k + 1][j]);
            m.quad(P[0][k][j], P[0][k + 1][j], P[0][k + 1][j + 1], P[0][k][j + 1]);
        }
        for (int i = 0; i < NX; ++i) {
            // Right (+Z) and Left (-Z)
            m.quad(P[i][NZ][j], P[i + 1][NZ][j], P[i + 1][NZ][j + 1], P[i][NZ][j + 1]);
            m.quad(P[i][0][j], P[i][0][j + 1], P[i + 1][0][j + 1], P[i + 1][0][j]);
        }
    }

    // Embedded aggregate pebbles along jagged fracture edges
    const unsigned aggCols[3] = {0x6d6962, 0x857f74, 0xaaa295};
    for (int a = 0; a < 16; ++a) {
        m.st = S(aggCols[a % 3], M_ROCK, r.r(0.89f, 0.96f));
        float py = r.r(0.025f, T - 0.035f);
        float px, pz;
        if (a < 10) {
            int kk = clampf(int(r.r(0.5f, float(NZ) - 0.5f)), 0, NZ);
            px = lerp(xMaxP[kk][1], xMaxP[kk][2], r.r(0.0f, 1.0f)) - 0.005f;
            pz = lerp(-hz + 0.08f, hz - 0.08f, float(kk) / float(NZ));
        } else if (a < 13) {
            int ii = clampf(int(r.r(3.0f, float(NX) - 1.0f)), 0, NX);
            px = lerp(-hx + 0.25f, hx - 0.1f, float(ii) / float(NX));
            pz = zMinP[ii][1] + 0.006f;
        } else {
            int ii = clampf(int(r.r(3.0f, float(NX) - 1.0f)), 0, NX);
            px = lerp(-hx + 0.25f, hx - 0.1f, float(ii) / float(NX));
            pz = zMaxP[ii][1] - 0.006f;
        }
        float rr = r.r(0.012f, 0.026f);
        addChunk(px, pz, py - rr * 0.55f, py + rr * 0.55f, rr * 1.1f, rr, 6, false, false);
    }

    // 10 protruding bent deformed rebar bars (8 front, 2 side)
    const unsigned rustCols[4] = {0x5a3e2f, 0x7a4227, 0x4f423b, 0x6b3e26};
    auto addRebar = [&](const std::vector<vec3> &pts, float rad, int idx) {
        m.st = S(rustCols[idx % 4], M_METAL, r.r(0.78f, 0.88f), 0.0f, r.r(0.32f, 0.52f));
        m.tube(pts, rad, 8);
        // 3 raised deformed ribs on the exposed portion
        for (int ri = 2; ri <= 4; ++ri) {
            vec3 c = pts[ri];
            vec3 dir = norm(pts[ri + 1] - pts[ri - 1]);
            m.cyl(c - dir * 0.0045f, c + dir * 0.0045f, rad * 1.24f, rad * 1.24f, 6, true);
        }
        // Sheared bar tip
        vec3 endDir = norm(pts[pts.size() - 1] - pts[pts.size() - 2]);
        m.cyl(pts[pts.size() - 1], pts[pts.size() - 1] + endDir * 0.009f, rad * 0.96f, rad * 0.65f, 8, true);
        // Concrete collar lump at exit point
        m.st = stFracture;
        vec3 ex = pts[1];
        float cl = rad * 2.1f;
        addChunk(ex.x, ex.z, ex.y - cl * 0.55f, ex.y + cl * 0.55f, cl, cl * 0.95f, 6, false, false);
    };

    for (int b = 0; b < 8; ++b) {
        float bz = lerp(-0.54f, 0.54f, float(b) / 7.0f) + r.r(-0.022f, 0.022f);
        int kk = int(clampf(((bz + hz) / W) * float(NZ) + 0.5f, 0.0f, float(NZ)));
        float exX = (xMaxP[kk][1] + xMaxP[kk][2]) * 0.5f;
        bool upper = (b == 2 || b == 5);
        float ey = upper ? r.r(0.120f, 0.136f) : r.r(0.048f, 0.064f);
        float rad = r.r(0.0085f, 0.011f);
        float extLen = r.r(0.32f, 0.54f);
        float droop = r.r(0.07f, 0.24f);
        float sway = r.r(-0.11f, 0.11f);
        float kick = (b == 1 || b == 5) ? r.r(0.03f, 0.065f) : 0.0f;
        std::vector<vec3> pts;
        pts.push_back(vec3{exX - 0.18f, ey, bz});
        pts.push_back(vec3{exX, ey, bz});
        for (int s = 1; s <= 5; ++s) {
            float t = float(s) / 5.0f;
            float dx = t * extLen;
            float dy = sinf(t * PI) * kick - t * t * droop;
            if (b == 3 && s == 5) { dy -= 0.055f; dx -= 0.032f; }
            float dz = t * t * sway;
            pts.push_back(vec3{exX + dx, ey + dy, bz + dz});
        }
        addRebar(pts, rad, b);
    }
    for (int sb = 0; sb < 2; ++sb) {
        float sgn = (sb == 0) ? -1.0f : 1.0f;
        float exX = (sb == 0) ? r.r(0.42f, 0.58f) : r.r(0.56f, 0.72f);
        int ii = int(clampf(((exX + hx) / L) * float(NX) + 0.5f, 0.0f, float(NX)));
        float exZ = (sb == 0) ? zMinP[ii][1] : zMaxP[ii][2];
        float ey = (sb == 0) ? r.r(0.056f, 0.072f) : r.r(0.112f, 0.128f);
        float rad = r.r(0.0085f, 0.010f);
        float extLen = r.r(0.28f, 0.36f);
        float droop = r.r(0.09f, 0.16f);
        float fwd = r.r(0.06f, 0.12f);
        std::vector<vec3> pts;
        pts.push_back(vec3{exX, ey, exZ - sgn * 0.16f});
        pts.push_back(vec3{exX, ey, exZ});
        for (int s = 1; s <= 5; ++s) {
            float t = float(s) / 5.0f;
            pts.push_back(vec3{exX + t * t * fwd, ey - t * t * droop, exZ + sgn * t * extLen});
        }
        addRebar(pts, rad, 8 + sb);
    }

    // Tile surface height query helper
    auto sampleTopY = [&](float lx, float lz) {
        float u = clampf((lx + hx) / L, 0.0f, 1.0f) * float(NX);
        float v = clampf((lz + hz) / W, 0.0f, 1.0f) * float(NZ);
        int i0 = std::min(int(u), NX - 1), k0 = std::min(int(v), NZ - 1);
        float fu = u - float(i0), fv = v - float(k0);
        float y0 = lerp(P[i0][k0][NY].y, P[i0 + 1][k0][NY].y, fu);
        float y1 = lerp(P[i0][k0 + 1][NY].y, P[i0 + 1][k0 + 1][NY].y, fu);
        return lerp(y0, y1, fv);
    };

    const auto stMortar = S(0xa49c8d, M_STONE, 0.95f);
    const auto stTileEdge = S(0x9b7c63, M_STONE, 0.88f);
    const unsigned tileCols[5] = {0xc8beaa, 0xc1b6a1, 0xd0c6b3, 0xbeb49f, 0xccc2af};

    auto addTilePoly = [&](const float *xs, const float *zs, int n, float th, float lift, unsigned col, bool bevel) {
        vec3 bot[6], top[6], inner[6];
        float cx = 0.0f, cz = 0.0f;
        for (int i = 0; i < n; ++i) { cx += xs[i]; cz += zs[i]; }
        cx /= float(n); cz /= float(n);
        for (int i = 0; i < n; ++i) {
            float gy = sampleTopY(xs[i], zs[i]) + lift;
            bot[i] = vec3{xs[i], gy - 0.002f, zs[i]};
            top[i] = vec3{xs[i], gy + th - (bevel ? 0.002f : 0.0f), zs[i]};
            inner[i] = vec3{lerp(xs[i], cx, 0.035f), gy + th, lerp(zs[i], cz, 0.035f)};
        }
        m.st = stTileEdge;
        for (int i = 0; i < n; ++i) {
            int j = (i + 1) % n;
            m.quad(bot[i], bot[j], top[j], top[i]);
        }
        m.st = S(col, M_STONE, r.r(0.50f, 0.60f));
        if (bevel) {
            for (int i = 0; i < n; ++i) {
                int j = (i + 1) % n;
                m.quad(top[i], top[j], inner[j], inner[i]);
            }
            capPoly(inner, n, true);
        } else {
            capPoly(top, n, true);
        }
    };

    // Thinset mortar bed & trowel-combed ridges
    m.st = stMortar;
    const float mX0 = -0.98f, mX1 = 0.24f, mZ0 = -0.60f, mZ1 = 0.50f;
    m.box(vec3{(mX0 + mX1) * 0.5f, T + 0.001f, (mZ0 + mZ1) * 0.5f}, vec3{(mX1 - mX0) * 0.5f, 0.003f, (mZ1 - mZ0) * 0.5f});
    for (int ri = 0; ri < 7; ++ri) {
        float rz = -0.44f + float(ri) * 0.026f;
        float gy = sampleTopY(0.10f, rz);
        m.box(vec3{0.08f, gy + 0.0045f, rz}, vec3{0.14f, 0.0022f, 0.0045f});
    }
    for (int ri = 0; ri < 5; ++ri) {
        float rx = -0.14f + float(ri) * 0.026f;
        float gy = sampleTopY(rx, 0.34f);
        m.box(vec3{rx, gy + 0.0045f, 0.35f}, vec3{0.0045f, 0.0022f, 0.12f});
    }

    // Intact ceramic tile remnants (9 tiles in coherent partial cluster)
    const float tp = 0.265f, ts = 0.254f, ox = -0.96f, oz = -0.58f;
    const int intact[9][2] = {{0,0},{0,1},{0,2},{1,0},{1,1},{1,2},{1,3},{2,1},{2,2}};
    for (int t = 0; t < 9; ++t) {
        int ic = intact[t][0], ir = intact[t][1];
        float x0 = ox + float(ic) * tp, z0 = oz + float(ir) * tp;
        float x1 = x0 + ts, z1 = z0 + ts;
        float xs[4] = {x0, x0, x1, x1}, zs[4] = {z0, z1, z1, z0};
        addTilePoly(xs, zs, 4, 0.011f, 0.004f + r.r(0.0f, 0.002f), tileCols[r.i(5)], true);
    }
    // 5 broken partial tiles along transition edge (showing bisque ceramic edges)
    {
        float x0 = ox, z0 = oz + 3.0f * tp;
        float xs[4] = {x0, x0, x0 + 0.18f, x0 + 0.09f}, zs[4] = {z0, z0 + 0.23f, z0 + 0.16f, z0};
        addTilePoly(xs, zs, 4, 0.011f, 0.004f, tileCols[1], false);
    }
    {
        float x0 = ox + 2.0f * tp, z0 = oz;
        float xs[4] = {x0, x0, x0 + 0.14f, x0 + 0.23f}, zs[4] = {z0, z0 + 0.24f, z0 + 0.17f, z0};
        addTilePoly(xs, zs, 4, 0.011f, 0.004f, tileCols[2], false);
    }
    {
        float x0 = ox + 2.0f * tp, z0 = oz + 3.0f * tp;
        float xs[4] = {x0, x0, x0 + 0.17f, x0 + 0.11f}, zs[4] = {z0, z0 + 0.16f, z0 + 0.05f, z0};
        addTilePoly(xs, zs, 4, 0.011f, 0.004f, tileCols[0], false);
    }
    {
        float x0 = ox + 3.0f * tp, z0 = oz + 1.0f * tp;
        float xs[4] = {x0, x0, x0 + 0.14f, x0 + 0.08f}, zs[4] = {z0 + 0.02f, z0 + 0.21f, z0 + 0.14f, z0 + 0.03f};
        addTilePoly(xs, zs, 4, 0.011f, 0.004f, tileCols[3], false);
    }
    {
        float x0 = ox + 3.0f * tp, z0 = oz + 2.0f * tp;
        float xs[4] = {x0, x0, x0 + 0.19f, x0 + 0.10f}, zs[4] = {z0 + 0.03f, z0 + 0.22f, z0 + 0.09f, z0};
        addTilePoly(xs, zs, 4, 0.011f, 0.004f, tileCols[4], false);
    }

    // World space: supporting rubble, broken hollow bricks, gravel & fallen shards
    m.X = X0;
    const unsigned rockCols[4] = {0x8e8b82, 0x7d7a72, 0x9b968c, 0x726f67};
    const auto stDust = S(0x888276, M_ROCK, 0.97f);
    // Low rubble dust bed beneath the slab
    m.st = stDust;
    addChunk(0.42f, 0.02f, slabBotAt, 0.055f, 0.78f, 0.74f, 8, false, true);
    addChunk(-0.32f, 0.0f, slabBotAt, 0.030f, 0.62f, 0.64f, 8, false, true);

    // Primary load-bearing pier A (front-right)
    m.st = S(rockCols[0], M_ROCK, 0.92f);
    addChunk(0.76f, 0.27f, 0.0f, 0.26f, 0.29f, 0.25f, 8, true, true);
    m.st = S(rockCols[2], M_ROCK, 0.94f);
    addChunk(0.74f, 0.24f, 0.22f, 0.46f, 0.25f, 0.21f, 8, true, true);
    m.st = S(rockCols[1], M_ROCK, 0.93f);
    addChunk(0.77f, 0.22f, 0.42f, botYWorld(0.77f) + 0.015f, 0.23f, 0.19f, 8, true, true);
    m.st = S(rockCols[3], M_ROCK, 0.95f);
    addChunk(0.97f, 0.44f, 0.0f, 0.31f, 0.18f, 0.17f, 8, true, true);

    // Secondary load-bearing pier B (front-left)
    m.st = S(rockCols[1], M_ROCK, 0.92f);
    addChunk(0.68f, -0.32f, 0.0f, 0.23f, 0.27f, 0.23f, 8, true, true);
    m.st = S(rockCols[0], M_ROCK, 0.94f);
    addChunk(0.67f, -0.30f, 0.20f, 0.41f, 0.22f, 0.19f, 8, true, true);
    m.st = S(rockCols[2], M_ROCK, 0.93f);
    addChunk(0.70f, -0.28f, 0.37f, botYWorld(0.70f) + 0.015f, 0.21f, 0.18f, 8, true, true);

    // Slanted broken concrete beam propping up the center-front underside
    {
        vec3 pA{0.34f, 0.06f, -0.02f}, pB{0.84f, botYWorld(0.84f) - 0.048f, 0.06f};
        vec3 dv = pB - pA;
        float bLen = len(dv);
        vec3 dir = norm(dv);
        vec3 ax = cross(vec3{1, 0, 0}, dir);
        float ang = acosf(clampf(dir.x, -1.0f, 1.0f));
        m.X = X0 * mTrans((pA + pB) * 0.5f) * mQuat(qaxis(norm(ax), ang));
        m.st = S(0x88847a, M_STONE, 0.91f);
        m.box(vec3{0, 0, 0}, vec3{bLen * 0.5f, 0.056f, 0.072f});
        m.st = stFracture;
        m.box(vec3{bLen * 0.46f, 0.01f, 0.02f}, vec3{0.04f, 0.042f, 0.055f});
        m.X = X0;
    }

    // Broken red hollow masonry bricks mixed into the rubble
    auto addHollowBrick = [&](vec3 pos, vec3 sz, float yaw) {
        m.X = X0 * mTrans(pos) * mQuat(qaxis(vec3{0, 1, 0}, yaw));
        m.st = S(r.chance(0.5f) ? 0x8c4f3b : 0x7a4433, M_STONE, 0.91f);
        m.box(vec3{0, 0, 0}, sz * 0.5f);
        m.st = S(0x2a2420, M_STONE, 0.96f);
        for (int h = -1; h <= 1; ++h) {
            m.box(vec3{sz.x * 0.5f + 0.001f, 0.0f, float(h) * sz.z * 0.27f}, vec3{0.002f, sz.y * 0.28f, sz.z * 0.11f});
        }
        m.X = X0;
    };
    addHollowBrick(vec3{0.92f, 0.038f, -0.52f}, vec3{0.18f, 0.076f, 0.115f}, 0.42f);
    addHollowBrick(vec3{0.84f, 0.268f, -0.22f}, vec3{0.16f, 0.072f, 0.11f}, -0.35f);
    addHollowBrick(vec3{0.58f, 0.038f, 0.56f}, vec3{0.19f, 0.076f, 0.115f}, 1.15f);
    addHollowBrick(vec3{0.16f, 0.038f, -0.58f}, vec3{0.15f, 0.076f, 0.11f}, -0.82f);

    // Medium filler rubble chunks bridging ground to slab underside
    const float medPos[12][5] = {
        {0.34f, 0.22f, 0.0f, 0.21f, 0.17f}, {0.30f, 0.18f, 0.18f, 0.18f, 0.16f},
        {0.24f, -0.30f, 0.0f, 0.20f, 0.18f}, {0.20f, -0.26f, 0.16f, 0.17f, 0.15f},
        {0.02f, 0.04f, 0.0f, 0.19f, 0.16f}, {-0.24f, -0.34f, 0.0f, 0.16f, 0.15f},
        {-0.32f, 0.34f, 0.0f, 0.15f, 0.14f}, {0.98f, -0.04f, 0.0f, 0.19f, 0.17f},
        {0.52f, 0.62f, 0.0f, 0.16f, 0.14f}, {0.48f, -0.60f, 0.0f, 0.15f, 0.14f},
        {0.96f, 0.18f, 0.0f, 0.17f, 0.15f}, {-0.08f, 0.42f, 0.0f, 0.14f, 0.13f}
    };
    for (int i = 0; i < 12; ++i) {
        m.st = S(rockCols[i % 4], M_ROCK, r.r(0.89f, 0.96f));
        float cx = medPos[i][0], cz = medPos[i][1], by = medPos[i][2];
        float top = (by > 0.01f) ? (botYWorld(cx) + 0.014f) : std::min(botYWorld(cx) + 0.012f, r.r(0.22f, 0.38f));
        if (i == 4 || i == 5 || i == 6 || i == 11) top = botYWorld(cx) + 0.014f;
        addChunk(cx, cz, by, top, medPos[i][3], medPos[i][4], 6, true, true);
    }

    // 24 small gravel / concrete rubble fragments around the perimeter
    for (int i = 0; i < 24; ++i) {
        m.st = S(rockCols[r.i(4)], M_ROCK, r.r(0.90f, 0.97f));
        float a = (float(i) + r.r(-0.3f, 0.3f)) * TAU / 24.0f;
        float gx = cosf(a) * r.r(0.95f, 1.24f);
        float gz = sinf(a) * r.r(0.68f, 0.86f);
        float gr = r.r(0.025f, 0.062f);
        bool under = (gx > -1.04f && gx < 1.04f && gz > -0.68f && gz < 0.68f);
        addChunk(gx, gz, 0.0f, gr * r.r(0.8f, 1.4f), gr * 1.2f, gr, 6, false, under);
    }

    // 5 fallen ceramic tile shards resting on the ground near the front/side edge
    for (int i = 0; i < 5; ++i) {
        float sx = r.r(0.35f, 1.20f), sz = r.r(-0.80f, 0.82f);
        if (fabsf(sz) < 0.66f && sx < 1.02f) sz = (i % 2 == 0 ? 1.0f : -1.0f) * r.r(0.72f, 0.84f);
        float yBase = 0.0f, ang = r.r(0.0f, TAU), szT = r.r(0.055f, 0.095f);
        vec3 p[4];
        for (int k = 0; k < 4; ++k) {
            float ka = ang + float(k) * (TAU / 4.0f) + r.r(-0.2f, 0.2f);
            float rad = szT * r.r(0.65f, 1.05f);
            p[k] = vec3{sx + cosf(ka) * rad, yBase, sz - sinf(ka) * rad};
        }
        vec3 pt[4];
        for (int k = 0; k < 4; ++k) pt[k] = vec3{p[k].x, yBase + 0.011f, p[k].z};
        m.st = stTileEdge;
        for (int k = 0; k < 4; ++k) { int n = (k + 1) % 4; m.quad(p[k], p[n], pt[n], pt[k]); }
        m.st = S(tileCols[i % 5], M_STONE, r.r(0.50f, 0.60f));
        capPoly(pt, 4, true);
    }
    m.X = X0;
}
static void dsChimneyFallen(MB &m, unsigned seed) {
  if (NightMesh::append<grid_placed_dsChimneyFallen>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);

    auto rotAxis = [](vec3 v, vec3 ax, float a) -> vec3 {
        float c = cosf(a), s = sinf(a);
        return v * c + cross(ax, v) * s + ax * (dot(ax, v) * (1.0f - c));
    };
    auto rotYPR = [&](vec3 v, float yaw, float pitch, float roll) -> vec3 {
        v = rotAxis(v, vec3{1.0f, 0.0f, 0.0f}, roll);
        v = rotAxis(v, vec3{0.0f, 0.0f, 1.0f}, pitch);
        v = rotAxis(v, vec3{0.0f, 1.0f, 0.0f}, yaw);
        return v;
    };
    auto minCornerY = [&](float hx, float hy, float hz, float yaw, float pitch, float roll) -> float {
        float lo = 1e9f;
        for (int ix = -1; ix <= 1; ix += 2)
            for (int iy = -1; iy <= 1; iy += 2)
                for (int iz = -1; iz <= 1; iz += 2)
                    lo = fminf(lo, rotYPR(vec3{ix * hx, iy * hy, iz * hz}, yaw, pitch, roll).y);
        return lo;
    };
    auto eQuad = [&](vec3 a, vec3 b, vec3 c, vec3 d, vec3 n) {
        if (dot(cross(b - a, c - a), n) < 0.0f) m.quad(a, d, c, b);
        else m.quad(a, b, c, d);
    };
    auto eTri = [&](vec3 a, vec3 b, vec3 c, vec3 n) {
        if (dot(cross(b - a, c - a), n) < 0.0f) m.quad(a, c, b, b);
        else m.quad(a, b, c, c);
    };
    auto chBox = [&](float hx, float hy, float hz, float bv) {
        bv = clampf(bv, 0.002f, fminf(hx, fminf(hy, hz)) * 0.40f);
        float x = hx - bv, y = hy - bv, z = hz - bv;
        eQuad({hx,-y,-z}, {hx,y,-z}, {hx,y,z}, {hx,-y,z}, {1,0,0});
        eQuad({-hx,-y,z}, {-hx,y,z}, {-hx,y,-z}, {-hx,-y,-z}, {-1,0,0});
        eQuad({-x,hy,-z}, {-x,hy,z}, {x,hy,z}, {x,hy,-z}, {0,1,0});
        eQuad({-x,-hy,z}, {-x,-hy,-z}, {x,-hy,-z}, {x,-hy,z}, {0,-1,0});
        eQuad({-x,-y,hz}, {x,-y,hz}, {x,y,hz}, {-x,y,hz}, {0,0,1});
        eQuad({x,-y,-hz}, {-x,-y,-hz}, {-x,y,-hz}, {x,y,-hz}, {0,0,-1});
        for (int sy = -1; sy <= 1; sy += 2)
            for (int sz = -1; sz <= 1; sz += 2)
                eQuad({-x,sy*hy,sz*z}, {x,sy*hy,sz*z}, {x,sy*y,sz*hz}, {-x,sy*y,sz*hz}, {0,(float)sy,(float)sz});
        for (int sx = -1; sx <= 1; sx += 2)
            for (int sz = -1; sz <= 1; sz += 2)
                eQuad({sx*hx,-y,sz*z}, {sx*hx,y,sz*z}, {sx*x,y,sz*hz}, {sx*x,-y,sz*hz}, {(float)sx,0,(float)sz});
        for (int sx = -1; sx <= 1; sx += 2)
            for (int sy = -1; sy <= 1; sy += 2)
                eQuad({sx*hx,sy*y,-z}, {sx*hx,sy*y,z}, {sx*x,sy*hy,z}, {sx*x,sy*hy,-z}, {(float)sx,(float)sy,0});
        for (int sx = -1; sx <= 1; sx += 2)
            for (int sy = -1; sy <= 1; sy += 2)
                for (int sz = -1; sz <= 1; sz += 2)
                    eTri({sx*hx,sy*y,sz*z}, {sx*x,sy*hy,sz*z}, {sx*x,sy*y,sz*hz}, {(float)sx,(float)sy,(float)sz});
    };

    const unsigned brickPal[8] = {
        0x8F4030, 0x84382A, 0x9A4834, 0x7A3428,
        0x914D3A, 0x6E3228, 0xA0543B, 0x7D3D31
    };
    const unsigned sootPal[4] = {0x5A352C, 0x4E2F28, 0x653A2F, 0x452C26};
    const unsigned mortarPal[3] = {0x9E9588, 0x928A7E, 0xAAA193};

    auto setBrick = [&](float soot) {
        unsigned c = (soot > 0.35f && r.chance(soot)) ? sootPal[r.i(4)] : brickPal[r.i(8)];
        m.st = S(c, M_STONE, r.r(0.84f, 0.94f));
    };
    auto setMortar = [&](bool dark) {
        m.st = S(dark ? 0x777066u : mortarPal[r.i(3)], M_ROCK, r.r(0.92f, 0.97f));
    };

    const float BH = 0.066f;
    const float PITCH = 0.078f;
    const float WALL_C = 0.243f;
    const float WALL_HALF = 0.057f;
    const float JNT = 0.012f;

    struct BrickSpec { float c0, len; int wall; };
    auto emitCourse = [&](const mat4 &XP, float cx, int cIdx, int edgeDir, float soot) {
        // edgeDir: 0 = intact, -1 = broken -X face, +1 = broken +X face
        bool rot = (cIdx & 1) != 0;
        bool altFull = ((cIdx / 2) & 1) != 0;
        bool flipIn = ((cIdx / 2) & 1) != 0;
        BrickSpec list[10];
        int n = 0;
        for (int s = -1; s <= 1; s += 2) {
            int wFull = rot ? (s > 0 ? 2 : 3) : (s > 0 ? 0 : 1);
            if (!altFull) {
                list[n++] = {-0.184f, 0.116f, wFull};
                list[n++] = { 0.000f, 0.056f, wFull};
                list[n++] = { 0.184f, 0.116f, wFull};
            } else {
                list[n++] = {-0.214f, 0.086f, wFull};
                list[n++] = { 0.000f, 0.116f, wFull};
                list[n++] = { 0.214f, 0.086f, wFull};
            }
            int wIn = rot ? (s > 0 ? 0 : 1) : (s > 0 ? 2 : 3);
            if (!flipIn) {
                list[n++] = {-0.118f, 0.056f, wIn};
                list[n++] = { 0.062f, 0.112f, wIn};
            } else {
                list[n++] = {-0.062f, 0.112f, wIn};
                list[n++] = { 0.118f, 0.056f, wIn};
            }
        }
        int bevelLeft = (edgeDir != 0) ? 2 : 0;
        for (int i = 0; i < n; ++i) {
            if (edgeDir != 0 && r.chance(0.28f)) continue;
            float hx = BH * 0.5f;
            float c0 = list[i].c0;
            float hl = list[i].len;
            float dx = r.r(-0.0014f, 0.0014f);
            float dOut = r.r(-0.0022f, 0.0026f);
            bool tooth = false;
            if (edgeDir != 0) {
                if (r.chance(0.32f)) hl *= r.r(0.55f, 0.85f);
                if (r.chance(0.40f)) {
                    dx += edgeDir * r.r(0.004f, 0.018f);
                    tooth = true;
                }
            }
            vec3 pos, hsz;
            int w = list[i].wall;
            if (w == 0) { pos = {cx + dx,  WALL_C + dOut, c0}; hsz = {hx, WALL_HALF, hl}; }
            else if (w == 1) { pos = {cx + dx, -WALL_C - dOut, c0}; hsz = {hx, WALL_HALF, hl}; }
            else if (w == 2) { pos = {cx + dx, c0,  WALL_C + dOut}; hsz = {hx, hl, WALL_HALF}; }
            else { pos = {cx + dx, c0, -WALL_C - dOut}; hsz = {hx, hl, WALL_HALF}; }

            setBrick(soot);
            m.X = XP * mTrans(pos) * mQuat(qaxis(vec3{1,0,0}, r.r(-0.010f, 0.010f)))
                     * mQuat(qaxis(vec3{0,1,0}, r.r(-0.010f, 0.010f)));
            if (tooth && bevelLeft > 0) {
                chBox(hsz.x, hsz.y, hsz.z, 0.008f);
                --bevelLeft;
            } else {
                m.box(vec3{0,0,0}, hsz);
            }
            if (edgeDir != 0) {
                setMortar(false);
                m.X = XP * mTrans(pos + vec3{-edgeDir * (hx + JNT * 0.42f), 0.0f, 0.0f});
                m.box(vec3{0,0,0}, vec3{JNT * 0.44f, hsz.y * 0.90f, hsz.z * 0.90f});
            }
        }
        m.X = XP;
    };

    auto emitMortarCore = [&](const mat4 &XP, float xA, float xB) {
        float cx = (xA + xB) * 0.5f;
        float hl = (xB - xA) * 0.5f;
        const float o = 0.293f, in = 0.193f;
        float t = (o - in) * 0.5f, wc = (o + in) * 0.5f;
        setMortar(false);
        m.X = XP;
        m.box({cx,  wc, 0.0f}, {hl, t, o});
        m.box({cx, -wc, 0.0f}, {hl, t, o});
        m.box({cx, 0.0f,  wc}, {hl, in, t});
        m.box({cx, 0.0f, -wc}, {hl, in, t});
    };

    auto emitClumps = [&](const mat4 &XP, float xEdge, float dir, int count) {
        for (int i = 0; i < count; ++i) {
            int w = r.i(4);
            float s = r.r(-0.22f, 0.22f);
            float d = WALL_C + r.r(-0.032f, 0.030f);
            vec3 p = (w == 0) ? vec3{xEdge, d, s} : (w == 1) ? vec3{xEdge, -d, s}
                   : (w == 2) ? vec3{xEdge, s, d} : vec3{xEdge, s, -d};
            p.x += dir * r.r(0.002f, 0.015f);
            setMortar(r.chance(0.35f));
            m.X = XP * mTrans(p) * mQuat(qaxis(r.dir(), r.r(0.0f, PI)));
            m.box({0,0,0}, {r.r(0.010f, 0.022f), r.r(0.010f, 0.024f), r.r(0.014f, 0.030f)});
        }
        m.X = XP;
    };

    auto emitFlue = [&](const mat4 &XP, float xA, float xB, bool jagA, bool jagB, bool collarB) {
        const int N = 18;
        const float rOut = 0.132f, rIn = 0.109f;
        float xsA[N], xsB[N];
        float smA = xA, smB = xB;
        float pA = r.r(0, TAU), pB = r.r(0, TAU);
        for (int i = 0; i < N; ++i) {
            float a = i * TAU / N;
            float j0 = jagA ? (0.018f + 0.014f * sinf(a * 3.0f + pA) + 0.010f * r.r(-1.0f, 1.0f)) : 0.0f;
            float j1 = jagB ? (0.018f + 0.014f * sinf(a * 3.0f + pB) + 0.010f * r.r(-1.0f, 1.0f)) : 0.0f;
            xsA[i] = xA - clampf(j0, 0.0f, 0.042f);
            xsB[i] = xB + clampf(j1, 0.0f, 0.042f);
        }
        m.X = XP;
        m.st = S(0xB35E3A, M_STONE, 0.78f);
        m.cyl({smA, 0, 0}, {smB, 0, 0}, rOut, rOut, N, false);
        if (collarB) {
            m.st = S(0xA45333, M_STONE, 0.80f);
            m.cyl({smB - 0.034f, 0, 0}, {smB - 0.004f, 0, 0}, rOut + 0.013f, rOut + 0.011f, N, false);
        }
        for (int i = 0; i < N; ++i) {
            int j = (i + 1) % N;
            float a0 = i * TAU / N, a1 = j * TAU / N;
            float sa0 = sinf(a0), ca0 = cosf(a0), sa1 = sinf(a1), ca1 = cosf(a1);
            vec3 nOut = norm(vec3{0, sa0 + sa1, ca0 + ca1});
            vec3 nIn = nOut * -1.0f;
            if (jagA) {
                m.st = S(0xA85735, M_STONE, 0.82f);
                eQuad({xsA[i], rOut*sa0, rOut*ca0}, {smA, rOut*sa0, rOut*ca0},
                      {smA, rOut*sa1, rOut*ca1}, {xsA[j], rOut*sa1, rOut*ca1}, nOut);
            }
            if (jagB) {
                m.st = S(0xA85735, M_STONE, 0.82f);
                eQuad({smB, rOut*sa0, rOut*ca0}, {xsB[i], rOut*sa0, rOut*ca0},
                      {xsB[j], rOut*sa1, rOut*ca1}, {smB, rOut*sa1, rOut*ca1}, nOut);
            }
            m.st = S(0x261E1A, M_ROCK, 0.95f);
            eQuad({xsA[i], rIn*sa0, rIn*ca0}, {xsA[j], rIn*sa1, rIn*ca1},
                  {xsB[j], rIn*sa1, rIn*ca1}, {xsB[i], rIn*sa0, rIn*ca0}, nIn);
            m.st = S(jagA ? 0xC67B56u : 0xB86A45u, M_STONE, 0.88f);
            eQuad({xsA[i], rOut*sa0, rOut*ca0}, {xsA[j], rOut*sa1, rOut*ca1},
                  {xsA[j], rIn*sa1, rIn*ca1}, {xsA[i], rIn*sa0, rIn*ca0}, {-1,0,0});
            m.st = S(jagB ? 0xC67B56u : 0xB86A45u, M_STONE, 0.88f);
            eQuad({xsB[i], rOut*sa0, rOut*ca0}, {xsB[i], rIn*sa0, rIn*ca0},
                  {xsB[j], rIn*sa1, rIn*ca1}, {xsB[j], rOut*sa1, rOut*ca1}, {1,0,0});
        }
        float xm = (xA + xB) * 0.5f;
        m.st = S(0x181311, M_ROCK, 0.96f);
        m.cyl({xm - 0.025f, 0, 0}, {xm + 0.025f, 0, 0}, rIn - 0.002f, rIn - 0.002f, 14, true);

        setMortar(true);
        for (int k = 0; k < 4; ++k) {
            float ang = k * PI * 0.5f;
            float sy = sinf(ang), cz = cosf(ang);
            float mid = (rOut + 0.193f) * 0.5f;
            float hr = (0.193f - rOut) * 0.52f;
            m.X = XP * mTrans({xm, sy * mid, cz * mid});
            m.box({0,0,0}, {(xB - xA) * 0.24f, fabsf(sy) > 0.5f ? hr : 0.045f, fabsf(cz) > 0.5f ? hr : 0.045f});
        }
        m.X = XP;
    };

    // Piece 0: Base (-X), 10 courses, world X ~ [-1.10, -0.32]
    float p0Yaw = r.r(-0.032f, 0.032f), p0Pitch = r.r(-0.010f, 0.010f), p0Roll = r.r(-0.022f, 0.022f);
    float p0Z = r.r(-0.025f, 0.025f);
    float p0Y = -minCornerY(0.390f, 0.300f, 0.300f, p0Yaw, p0Pitch, p0Roll) - 0.006f;
    vec3 p0Pos = {-0.710f, p0Y, p0Z};
    mat4 XP0 = X0 * mTrans(p0Pos) * mQuat(qaxis({0,1,0}, p0Yaw))
                  * mQuat(qaxis({0,0,1}, p0Pitch)) * mQuat(qaxis({1,0,0}, p0Roll));
    for (int c = 0; c < 10; ++c)
        emitCourse(XP0, -0.390f + (c + 0.5f) * PITCH, c, (c == 9) ? 1 : 0, 0.10f);
    emitMortarCore(XP0, -0.386f, 0.312f);
    emitClumps(XP0, 0.318f, 1.0f, 6);
    emitFlue(XP0, -0.375f, 0.422f, false, true, false);
    // Rusty flashing strap near base
    {
        float sx = -0.215f, bw = 0.024f, bt = 0.005f, hw = 0.306f;
        m.st = S(0x5C3A29, M_METAL, 0.70f, 0.0f, 0.48f);
        m.X = XP0;
        m.box({sx,  hw, 0}, {bw, bt, hw + bt});
        m.box({sx, -hw, 0}, {bw, bt, hw + bt});
        m.box({sx, 0,  hw}, {bw, hw + bt, bt});
        m.box({sx, 0, -hw}, {bw, hw + bt, bt});
        m.box({sx, 0.08f,  hw + 0.016f}, {0.014f, 0.018f, 0.016f});
        m.box({sx, 0.04f,  hw + 0.016f}, {0.014f, 0.018f, 0.016f});
        m.st = S(0x463126, M_METAL, 0.65f, 0.0f, 0.58f);
        m.cyl({sx, 0.012f, hw + 0.020f}, {sx, 0.108f, hw + 0.020f}, 0.006f, 0.006f, 8, true);
    }

    // Piece 1: Middle, 8 courses, world X ~ [-0.23, +0.39]
    float p1Yaw = r.r(-0.065f, 0.065f), p1Pitch = r.r(-0.014f, 0.014f), p1Roll = r.r(-0.036f, 0.036f);
    float p1Z = (r.chance(0.5f) ? 1.0f : -1.0f) * r.r(0.026f, 0.056f);
    float p1Y = -minCornerY(0.312f, 0.300f, 0.300f, p1Yaw, p1Pitch, p1Roll) - 0.006f;
    mat4 XP1 = X0 * mTrans({0.082f, p1Y, p1Z}) * mQuat(qaxis({0,1,0}, p1Yaw))
                  * mQuat(qaxis({0,0,1}, p1Pitch)) * mQuat(qaxis({1,0,0}, p1Roll));
    for (int c = 0; c < 8; ++c)
        emitCourse(XP1, -0.312f + (c + 0.5f) * PITCH, c + 11, (c == 0) ? -1 : ((c == 7) ? 1 : 0), 0.25f);
    emitMortarCore(XP1, -0.234f, 0.234f);
    emitClumps(XP1, -0.240f, -1.0f, 4);
    emitClumps(XP1,  0.240f,  1.0f, 4);
    emitFlue(XP1, -0.326f, 0.326f, true, true, false);

    // Piece 2: Top / Crown (+X), 6 courses + concrete cap + flue pot, world X ~ [+0.48, +1.10]
    float p2Yaw = r.r(-0.048f, 0.048f), p2Pitch = 0.036f, p2Roll = r.r(-0.025f, 0.025f);
    float p2Z = r.r(-0.035f, 0.035f);
    float p2Y = -minCornerY(0.226f, 0.320f, 0.320f, p2Yaw, p2Pitch, p2Roll) - 0.006f;
    mat4 XP2 = X0 * mTrans({0.790f, p2Y, p2Z}) * mQuat(qaxis({0,1,0}, p2Yaw))
                  * mQuat(qaxis({0,0,1}, p2Pitch)) * mQuat(qaxis({1,0,0}, p2Roll));
    for (int c = 0; c < 6; ++c)
        emitCourse(XP2, -0.310f + (c + 0.5f) * PITCH, c + 20, (c == 0) ? -1 : 0, 0.45f);
    emitMortarCore(XP2, -0.232f, 0.158f);
    emitClumps(XP2, -0.238f, -1.0f, 5);
    // Beveled concrete coping slab (4 framing beams)
    {
        float cx = 0.192f, hx = 0.034f, o = 0.320f, in = 0.165f;
        float t = (o - in) * 0.5f, wc = (o + in) * 0.5f;
        m.st = S(0x88837A, M_STONE, 0.87f);
        m.X = XP2 * mTrans({cx,  wc, 0}); chBox(hx, t, o, 0.010f);
        m.X = XP2 * mTrans({cx, -wc, 0}); chBox(hx, t, o, 0.010f);
        m.X = XP2 * mTrans({cx, 0,  wc}); chBox(hx, in, t, 0.010f);
        m.X = XP2 * mTrans({cx, 0, -wc}); chBox(hx, in, t, 0.010f);
        m.st = S(0x69625B, M_ROCK, 0.91f);
        m.X = XP2;
        m.cyl({0.224f, 0, 0}, {0.272f, 0, 0}, 0.212f, 0.143f, 16, false);
    }
    emitFlue(XP2, -0.324f, 0.308f, true, false, true);

    // 25 loose bricks around the fallen chimney
    std::vector<vec2> used;
    auto canPlace = [&](float x, float z, float minD) -> bool {
        if (fabsf(x) < 1.18f && fabsf(z) < 0.44f) return false;
        for (const auto &u : used) {
            float dx = x - u.x, dz = z - u.y;
            if (dx * dx + dz * dz < minD * minD) return false;
        }
        return true;
    };
    auto drawLooseBrick = [&](float x, float z, float yOff, float yaw, float pitch, float roll, bool broken, bool useBevel) {
        float hx = broken ? r.r(0.056f, 0.088f) : 0.116f;
        float hy = 0.033f, hz = 0.057f;
        float my = minCornerY(hx, hy, hz, yaw, pitch, roll);
        float y = (yOff >= 0.0f) ? (yOff - my) : (-my - 0.003f);
        mat4 XB = X0 * mTrans({x, y, z}) * mQuat(qaxis({0,1,0}, yaw))
                     * mQuat(qaxis({0,0,1}, pitch)) * mQuat(qaxis({1,0,0}, roll));
        setBrick(r.r(0.0f, 0.30f));
        m.X = XB;
        if (useBevel) chBox(hx, hy, hz, 0.007f);
        else m.box({0,0,0}, {hx, hy, hz});
        if (broken) {
            setMortar(false);
            m.X = XB * mTrans({hx + 0.005f, r.r(-0.006f, 0.006f), r.r(-0.010f, 0.010f)})
                     * mQuat(qaxis({0,1,0}, r.r(-0.14f, 0.14f)));
            m.box({0,0,0}, {0.009f, hy * 0.78f, hz * 0.78f});
        }
        m.X = X0;
    };

    // Brick 1 & 2: stacked pair near Gap 2
    float stSide = r.chance(0.5f) ? 1.0f : -1.0f;
    float stX = 0.45f + r.r(-0.08f, 0.08f), stZ = stSide * r.r(0.52f, 0.64f);
    float stYaw = r.r(0, TAU);
    drawLooseBrick(stX, stZ, -1.0f, stYaw, 0.0f, 0.0f, false, true);
    drawLooseBrick(stX + r.r(-0.025f, 0.025f), stZ + r.r(-0.020f, 0.020f), 0.061f,
                   stYaw + r.r(-0.65f, 0.65f), 0.0f, 0.0f, true, true);
    used.push_back({stX, stZ});

    // Brick 3: leaning against Piece 0 outer side wall
    float lnSide = -stSide;
    float lnLX = r.r(-0.18f, 0.18f);
    vec3 wallPt = p0Pos + rotYPR({lnLX, 0.0f, lnSide * 0.300f}, p0Yaw, p0Pitch, p0Roll);
    float lnPitch = 0.62f;
    float lnOff = 0.116f * cosf(lnPitch) - 0.033f * sinf(lnPitch);
    float lnYaw = (lnSide > 0.0f ? PI * 0.5f : -PI * 0.5f) + p0Yaw;
    float lnX = wallPt.x + sinf(p0Yaw) * (lnSide * lnOff);
    float lnZ = wallPt.z + cosf(p0Yaw) * (lnSide * lnOff);
    drawLooseBrick(lnX, lnZ, -1.0f, lnYaw, lnPitch, 0.0f, false, true);
    used.push_back({lnX, lnZ});

    // Remaining 22 scattered bricks (7 Gap1, 7 Gap2, 4 ends, 4 flanks)
    for (int i = 0; i < 22; ++i) {
        float px = 0.0f, pz = 0.0f;
        bool ok = false;
        for (int tries = 0; tries < 24; ++tries) {
            float s = r.chance(0.5f) ? 1.0f : -1.0f;
            if (i < 7)      { px = r.r(-0.56f, 0.02f);  pz = s * r.r(0.46f, 0.96f); }
            else if (i < 14){ px = r.r(0.18f, 0.76f);   pz = s * r.r(0.46f, 0.98f); }
            else if (i < 18){ px = (i < 16 ? -1.0f : 1.0f) * r.r(1.24f, 1.50f); pz = r.r(-0.58f, 0.58f); }
            else            { px = r.r(-0.98f, 0.95f);  pz = s * r.r(0.58f, 1.16f); }
            if (canPlace(px, pz, 0.22f)) { ok = true; break; }
        }
        if (!ok) {
            float s = (i & 1) ? 1.0f : -1.0f;
            px = -1.1f + (i / 2) * 0.22f;
            pz = s * (0.98f + (i % 3) * 0.14f);
        }
        used.push_back({px, pz});
        bool broken = (i % 3 == 1);
        float roll = (i % 5 == 0) ? (r.chance(0.5f) ? 1.57f : -1.57f) : 0.0f;
        drawLooseBrick(px, pz, -1.0f, r.r(0, TAU), r.r(-0.02f, 0.02f), roll, broken, !broken || i < 12);
    }

    // Small mortar & brick rubble crumbs around gaps and ends
    for (int i = 0; i < 18; ++i) {
        float x = (i < 7) ? r.r(-0.46f, -0.10f) : (i < 14) ? r.r(0.28f, 0.62f)
                : (i < 16) ? r.r(-1.26f, -1.05f) : r.r(1.04f, 1.28f);
        float z = (i < 14) ? (r.chance(0.5f) ? 1.0f : -1.0f) * r.r(0.32f, 0.72f) : r.r(-0.42f, 0.42f);
        float hx = r.r(0.014f, 0.036f), hy = r.r(0.009f, 0.022f), hz = r.r(0.014f, 0.034f);
        float yaw = r.r(0, TAU), pit = r.r(-0.25f, 0.25f), rol = r.r(-0.25f, 0.25f);
        float y = -minCornerY(hx, hy, hz, yaw, pit, rol) - 0.002f;
        if (r.chance(0.35f)) setBrick(0.15f);
        else setMortar(r.chance(0.3f));
        m.X = X0 * mTrans({x, y, z}) * mQuat(qaxis({0,1,0}, yaw))
                 * mQuat(qaxis({0,0,1}, pit)) * mQuat(qaxis({1,0,0}, rol));
        m.box({0,0,0}, {hx, hy, hz});
    }

    m.X = X0;
}
static void dsCouchBurst(MB &m, unsigned seed) {
  if (NightMesh::append<grid_placed_dsCouchBurst>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);

    const auto fabricMain = S(0x6D655C, M_CLOTH, 0.93f);
    const auto fabricWelt = S(0x554D45, M_CLOTH, 0.94f);
    const auto fabricLining = S(0x88765A, M_CLOTH, 0.97f);
    const auto fabricDark = S(0x3B342B, M_CLOTH, 0.96f);
    const auto fabricPillow = S(0x495863, M_CLOTH, 0.93f);
    const auto foamHi = S(0xC6AE6A, M_CLOTH, 0.97f);
    const auto foamLo = S(0xAA904E, M_CLOTH, 0.98f);
    const auto battingMat = S(0xCBC3B4, M_CLOTH, 0.96f);
    const auto woodRaw = S(0xA47E52, M_WOOD, 0.87f);
    const auto woodDark = S(0x85623C, M_WOOD, 0.89f);
    const auto woodLeg = S(0x443020, M_WOOD, 0.62f);
    const auto woodChar = S(0x2A231E, M_WOOD, 0.95f);
    const auto brassMat = S(0x9E8248, M_METAL, 0.48f, 0.0f, 0.82f);
    const auto ironDark = S(0x3C3835, M_METAL, 0.68f, 0.0f, 0.70f);
    const auto rustHi = S(0x70452D, M_METAL, 0.78f, 0.0f, 0.45f);
    const auto rustLo = S(0x523424, M_METAL, 0.84f, 0.0f, 0.38f);
    const auto sootCore = S(0x1F1B18, M_CLOTH, 0.98f);
    const auto sootHaze = S(0x3B3530, M_CLOTH, 0.97f);

    auto quadOut = [&](vec3 a, vec3 b, vec3 c, vec3 d, vec3 n) {
        if (dot(cross(b - a, c - a), n) >= 0.0f) m.quad(a, b, c, d);
        else m.quad(a, d, c, b);
    };
    auto quad2 = [&](vec3 a, vec3 b, vec3 c, vec3 d) {
        m.quad(a, b, c, d);
        m.quad(a, d, c, b);
    };
    auto edgeProf = [](float t) {
        float c = std::cos(t * PI * 0.5f);
        float s = std::sin(t * PI * 0.5f);
        return vec2{s, c};
    };

    // Soft pillow/cushion mesh with optional folds, tuft dimples, and torn cutout
    auto emitPillow = [&](vec3 half, int nu, int nv, float puff, float foldAmt,
                          float ph, bool dimples, bool burstTop, bool skipBackDetail) {
        auto surfPt = [&](int face, float u, float v) -> vec3 {
            // u, v in [-1, 1]
            float ex = 1.0f - std::pow(std::abs(u), 3.6f) * 0.14f;
            float ez = 1.0f - std::pow(std::abs(v), 3.6f) * 0.14f;
            float r2 = std::min(1.0f, std::pow(std::abs(u), 4.2f) + std::pow(std::abs(v), 4.2f));
            float dome = std::pow(std::max(0.0f, 1.0f - r2), 0.36f);
            float wr = std::sin(u * 6.5f + ph) * std::cos(v * 4.2f - ph * 0.6f) * foldAmt;
            float foldBand = std::sin(v * 11.0f + u * 2.2f + ph) * std::exp(-std::pow(v + 0.58f, 2.0f) * 14.0f) * foldAmt * 1.4f;
            float dmp = 0.0f;
            if (dimples) {
                float d1 = (u + 0.40f) * (u + 0.40f) * 14.0f + (v - 0.10f) * (v - 0.10f) * 12.0f;
                float d2 = (u - 0.40f) * (u - 0.40f) * 14.0f + (v - 0.10f) * (v - 0.10f) * 12.0f;
                dmp = 0.032f * (std::exp(-d1) + std::exp(-d2));
            }
            float slump = (v < 0.0f ? (0.0f - v) * 0.012f * foldAmt * 35.0f : 0.0f);
            float x = u * half.x * ez;
            float z = v * half.z * ex;
            float y = 0.0f;
            if (face == 0) { // +Y top
                y = half.y * (0.76f + 0.24f * dome + puff * dome) + wr + foldBand - dmp;
                z += slump * 0.35f;
                if (burstTop) {
                    float du = (u - 0.04f) / 0.58f;
                    float dv = (v - 0.30f) / 0.58f;
                    float ang = std::atan2(dv, du);
                    float rad = std::sqrt(du * du + dv * dv) + 0.14f * std::sin(ang * 3.0f + ph) + 0.07f * std::cos(ang * 5.0f - ph);
                    if (rad >= 0.85f && rad <= 1.38f) {
                        float curl = std::max(0.0f, 1.0f - (rad - 0.85f) / 0.53f);
                        y += curl * (0.038f + 0.016f * std::sin(ang * 4.0f + ph));
                        x += std::cos(ang) * curl * 0.018f;
                        z += std::sin(ang) * curl * 0.022f;
                    }
                    if (v > 0.65f && std::abs(u) < 0.52f) {
                        y -= 0.026f * (v - 0.65f) / 0.35f * (1.0f - std::abs(u) / 0.52f);
                    }
                }
            } else { // -Y bottom
                y = (0.0f - half.y) * (0.82f + 0.18f * dome) - wr * 0.3f;
            }
            return vec3{x, y, z};
        };

        auto tearDist = [&](float u, float v) {
            float du = (u - 0.04f) / 0.58f;
            float dv = (v - 0.30f) / 0.58f;
            float ang = std::atan2(dv, du);
            return std::sqrt(du * du + dv * dv) + 0.14f * std::sin(ang * 3.0f + ph) + 0.07f * std::cos(ang * 5.0f - ph);
        };

        // Top face
        for (int i = 0; i < nu; ++i) {
            float u0 = -1.0f + 2.0f * i / nu, u1 = -1.0f + 2.0f * (i + 1) / nu;
            for (int j = 0; j < nv; ++j) {
                float v0 = -1.0f + 2.0f * j / nv, v1 = -1.0f + 2.0f * (j + 1) / nv;
                float uc = (u0 + u1) * 0.5f, vc = (v0 + v1) * 0.5f;
                if (burstTop && tearDist(uc, vc) < 0.96f) continue;
                vec3 a = surfPt(0, u0, v0), b = surfPt(0, u1, v0);
                vec3 c = surfPt(0, u1, v1), d = surfPt(0, u0, v1);
                if (burstTop && tearDist(uc, vc) < 1.38f) quad2(a, b, c, d);
                else quadOut(a, b, c, d, vec3{0.0f, 1.0f, 0.0f});
            }
        }
        // Bottom face
        int bnu = skipBackDetail ? 4 : std::max(4, nu - 2);
        int bnv = skipBackDetail ? 3 : std::max(3, nv - 2);
        for (int i = 0; i < bnu; ++i) {
            float u0 = -1.0f + 2.0f * i / bnu, u1 = -1.0f + 2.0f * (i + 1) / bnu;
            for (int j = 0; j < bnv; ++j) {
                float v0 = -1.0f + 2.0f * j / bnv, v1 = -1.0f + 2.0f * (j + 1) / bnv;
                quadOut(surfPt(1, u0, v0), surfPt(1, u1, v0), surfPt(1, u1, v1), surfPt(1, u0, v1), vec3{0.0f, -1.0f, 0.0f});
            }
        }
        // Rounded perimeter skirt joining top seam to bottom seam
        auto sideRing = [&](int side, int segs) {
            for (int i = 0; i < segs; ++i) {
                float t0 = -1.0f + 2.0f * i / segs;
                float t1 = -1.0f + 2.0f * (i + 1) / segs;
                float u0 = 0, v0 = 0, u1 = 0, v1 = 0;
                vec3 outN{0, 0, 0};
                if (side == 0) { u0 = t0; u1 = t1; v0 = v1 = 1.0f; outN = vec3{0, 0, 1}; }
                else if (side == 1) { u0 = t0; u1 = t1; v0 = v1 = -1.0f; outN = vec3{0, 0, -1}; }
                else if (side == 2) { v0 = t0; v1 = t1; u0 = u1 = 1.0f; outN = vec3{1, 0, 0}; }
                else { v0 = t0; v1 = t1; u0 = u1 = -1.0f; outN = vec3{-1, 0, 0}; }
                vec3 top0 = surfPt(0, u0, v0), top1 = surfPt(0, u1, v1);
                vec3 bot0 = surfPt(1, u0, v0), bot1 = surfPt(1, u1, v1);
                vec3 mid0 = lerp(top0, bot0, 0.5f) + outN * (std::min(half.x, half.z) * 0.08f + 0.012f);
                vec3 mid1 = lerp(top1, bot1, 0.5f) + outN * (std::min(half.x, half.z) * 0.08f + 0.012f);
                if (burstTop && side == 0 && std::abs((t0 + t1) * 0.5f) < 0.42f) {
                    top0.y -= 0.022f;
                    top1.y -= 0.022f;
                    quad2(top0, top1, mid1, mid0);
                } else {
                    quadOut(top0, top1, mid1, mid0, outN);
                }
                quadOut(mid0, mid1, bot1, bot0, outN);
            }
        };
        sideRing(0, nu);
        sideRing(1, nu);
        sideRing(2, nv);
        sideRing(3, nv);
    };

    // Contoured organic soot patch (outer ash haze + inner deep char)
    auto emitSoot = [&](vec3 c, vec3 n, vec3 t1, vec3 t2, float rx, float rz, float ph, bool twoLayer) {
        const int segs = 10;
        auto drawDisc = [&](float sc, float off) {
            vec3 center = c + n * off;
            std::vector<vec3> ring(segs);
            for (int i = 0; i < segs; ++i) {
                float a = TAU * i / segs;
                float wob = 1.0f + 0.24f * std::sin(a * 3.0f + ph) + 0.14f * std::cos(a * 5.0f - ph * 1.3f);
                ring[i] = center + t1 * (std::cos(a) * rx * sc * wob) + t2 * (std::sin(a) * rz * sc * wob);
            }
            for (int i = 0; i < segs; ++i) {
                int j = (i + 1) % segs;
                int k = (i + 2) % segs;
                vec3 p = lerp(center, ring[j], 0.5f);
                if (i % 2 == 0) quadOut(center, ring[i], ring[j], ring[k], n);
                else (void)p;
            }
        };
        m.st = sootHaze;
        drawDisc(1.0f, 0.0025f);
        if (twoLayer) {
            m.st = sootCore;
            drawDisc(0.56f, 0.0040f);
        }
    };

    // Helical coil spring
    auto emitCoil = [&](vec3 base, vec3 top, float rad, float turns, float ph, float wireR) {
        const int pts = 20;
        std::vector<vec3> path;
        path.reserve(pts);
        vec3 axis = norm(top - base);
        vec3 ref = std::abs(axis.x) < 0.8f ? vec3{1, 0, 0} : vec3{0, 0, 1};
        vec3 u = norm(cross(axis, ref));
        vec3 v = norm(cross(axis, u));
        for (int i = 0; i < pts; ++i) {
            float t = (float)i / (pts - 1);
            float ang = ph + t * turns * TAU;
            float rr = rad * (0.80f + 0.28f * std::sin(t * PI) + 0.10f * t);
            vec3 p = lerp(base, top, t) + u * (std::cos(ang) * rr) + v * (std::sin(ang) * rr);
            // slight outward wild bend near top
            p.z += t * t * 0.025f * std::sin(ph);
            p.x += t * t * 0.015f * std::cos(ph * 1.7f);
            path.push_back(p);
        }
        m.st = (r.chance(0.5f) ? rustHi : rustLo);
        m.tube(path, wireR, 4);
    };

    // 1. Legs (4 tapered outer + 1 center support) + brass ferrules + plates
    auto addLeg = [&](vec3 bot, vec3 top, float rb, float rt, bool ferrule) {
        m.st = woodLeg;
        m.cyl(bot, top, rb, rt, 8, true);
        if (ferrule) {
            vec3 fTop = lerp(bot, top, 0.18f);
            m.st = brassMat;
            m.cyl(bot, fTop, rb + 0.0018f, lerp(rb, rt, 0.18f) + 0.0015f, 8, true);
        }
        m.st = ironDark;
        m.box(vec3{top.x, 0.138f, top.z}, vec3{0.036f, 0.005f, 0.036f});
    };
    addLeg(vec3{-0.82f, 0.0f,  0.30f}, vec3{-0.82f, 0.145f,  0.30f}, 0.017f, 0.028f, true);
    addLeg(vec3{-0.82f, 0.0f, -0.31f}, vec3{-0.82f, 0.145f, -0.31f}, 0.017f, 0.028f, true);
    addLeg(vec3{ 0.835f, 0.0f, 0.31f}, vec3{ 0.805f, 0.145f, 0.29f}, 0.017f, 0.028f, true); // canted
    addLeg(vec3{ 0.82f, 0.0f, -0.31f}, vec3{ 0.82f, 0.145f, -0.31f}, 0.017f, 0.028f, true);
    addLeg(vec3{ 0.00f, 0.0f,  0.02f}, vec3{ 0.00f, 0.145f,  0.02f}, 0.014f, 0.020f, false);

    // 2. Lower base plinth, recessed wooden frame & jute webbing under center bay
    m.st = woodLeg;
    m.bbox(vec3{-0.90f, 0.135f, -0.355f}, vec3{0.90f, 0.155f, 0.365f});
    m.st = fabricDark;
    m.bbox(vec3{-0.76f, 0.150f, -0.34f}, vec3{0.76f, 0.162f, 0.34f}); // dust cover floor
    m.st = woodDark;
    m.bbox(vec3{-0.76f, 0.155f,  0.315f}, vec3{ 0.76f, 0.252f,  0.350f}); // front rail
    m.bbox(vec3{-0.76f, 0.155f, -0.335f}, vec3{ 0.76f, 0.252f, -0.275f}); // back rail
    m.bbox(vec3{-0.265f, 0.155f, -0.30f}, vec3{-0.235f, 0.252f,  0.33f}); // left bay rail
    m.bbox(vec3{ 0.235f, 0.155f, -0.30f}, vec3{ 0.265f, 0.252f,  0.33f}); // right bay rail
    m.st = fabricLining;
    m.bbox(vec3{-0.76f, 0.238f, -0.30f}, vec3{-0.25f, 0.256f, 0.345f});   // left deck
    m.bbox(vec3{ 0.25f, 0.238f, -0.30f}, vec3{ 0.76f, 0.256f, 0.345f});   // right deck
    // Jute webbing criss-cross inside open center cavity
    m.st = fabricDark;
    for (int i = 0; i < 3; ++i) {
        float wx = -0.14f + 0.14f * i;
        m.bbox(vec3{wx - 0.028f, 0.242f, -0.29f}, vec3{wx + 0.028f, 0.250f, 0.33f});
    }
    m.bbox(vec3{-0.25f, 0.239f, -0.09f}, vec3{0.25f, 0.247f, -0.03f});
    m.bbox(vec3{-0.25f, 0.239f,  0.11f}, vec3{0.25f, 0.247f,  0.17f});

    // Upholstered front apron with rounded curve + welt piping
    m.st = fabricMain;
    m.bbox(vec3{-0.76f, 0.155f, 0.345f}, vec3{0.76f, 0.260f, 0.398f});
    {
        const int nx = 10, ny = 4;
        for (int i = 0; i < nx; ++i) {
            float x0 = -0.76f + 1.52f * i / nx, x1 = -0.76f + 1.52f * (i + 1) / nx;
            for (int j = 0; j < ny; ++j) {
                float t0 = (float)j / ny, t1 = (float)(j + 1) / ny;
                float y0 = lerp(0.155f, 0.260f, t0), y1 = lerp(0.155f, 0.260f, t1);
                float z0 = 0.398f + 0.014f * std::sin(t0 * PI), z1 = 0.398f + 0.014f * std::sin(t1 * PI);
                quadOut(vec3{x0, y0, z0}, vec3{x1, y0, z0}, vec3{x1, y1, z1}, vec3{x0, y1, z1}, vec3{0, 0, 1});
            }
        }
        m.st = fabricWelt;
        std::vector<vec3> welt;
        for (int i = 0; i <= 10; ++i) welt.push_back(vec3{-0.76f + 1.52f * i / 10.0f, 0.258f, 0.401f});
        m.tube(welt, 0.006f, 4);
    }

    // 3. Backrest shell (tilted slightly backward around bottom pivot)
    m.X = X0 * mTrans(vec3{0.0f, 0.15f, -0.29f}) * mQuat(qaxis(vec3{1, 0, 0}, -0.125f));
    m.st = fabricMain;
    m.bbox(vec3{-0.90f, 0.00f, -0.050f}, vec3{0.90f, 0.545f, 0.050f});
    {
        const int nx = 9, ny = 3;
        for (int i = 0; i < nx; ++i) {
            float x0 = -0.90f + 1.80f * i / nx, x1 = -0.90f + 1.80f * (i + 1) / nx;
            for (int j = 0; j < ny; ++j) {
                float t0 = (float)j / ny, t1 = (float)(j + 1) / ny;
                float y0 = lerp(0.540f, 0.568f, t0), y1 = lerp(0.540f, 0.568f, t1);
                vec2 p0 = edgeProf(t0), p1 = edgeProf(t1);
                quadOut(vec3{x0, y0, p0.y * 0.050f}, vec3{x1, y0, p0.y * 0.050f},
                        vec3{x1, y1, p1.y * 0.050f}, vec3{x0, y1, p1.y * 0.050f}, vec3{0, 1, 0.2f});
                quadOut(vec3{x0, y0, -p0.y * 0.050f}, vec3{x1, y0, -p0.y * 0.050f},
                        vec3{x1, y1, -p1.y * 0.050f}, vec3{x0, y1, -p1.y * 0.050f}, vec3{0, 1, -0.2f});
            }
        }
    }
    m.st = fabricWelt;
    {
        std::vector<vec3> crest;
        for (int i = 0; i <= 10; ++i) crest.push_back(vec3{-0.88f + 1.76f * i / 10.0f, 0.566f, 0.0f});
        m.tube(crest, 0.0055f, 4);
    }
    m.X = X0;

    // 4. Left armrest (INTACT, smoothly rolled top + U-piping + brass nailheads)
    m.st = fabricMain;
    m.bbox(vec3{-0.935f, 0.140f, -0.355f}, vec3{-0.762f, 0.520f, 0.378f});
    {
        const int segs = 10, nz = 5;
        for (int i = 0; i < segs; ++i) {
            float a0 = PI * i / segs, a1 = PI * (i + 1) / segs;
            float x0 = -0.8485f - std::cos(a0) * 0.095f, y0 = 0.516f + std::sin(a0) * 0.084f;
            float x1 = -0.8485f - std::cos(a1) * 0.095f, y1 = 0.516f + std::sin(a1) * 0.084f;
            vec3 nrm = vec3{-std::cos((a0 + a1) * 0.5f), std::sin((a0 + a1) * 0.5f), 0.0f};
            for (int j = 0; j < nz; ++j) {
                float z0 = lerp(-0.355f, 0.382f, (float)j / nz);
                float z1 = lerp(-0.355f, 0.382f, (float)(j + 1) / nz);
                float w0 = 0.003f * std::sin(z0 * 17.0f + i * 0.9f);
                float w1 = 0.003f * std::sin(z1 * 17.0f + i * 0.9f);
                quadOut(vec3{x0, y0 + w0, z0}, vec3{x1, y1 + w0, z0},
                        vec3{x1, y1 + w1, z1}, vec3{x0, y0 + w1, z1}, nrm);
            }
            // Front cap of arm roll
            vec3 fc{-0.8485f, 0.516f, 0.386f};
            quadOut(fc, vec3{x0, y0, 0.382f}, vec3{x1, y1, 0.382f}, fc, vec3{0, 0, 1});
            // Back cap
            vec3 bc{-0.8485f, 0.516f, -0.355f};
            quadOut(bc, vec3{x1, y1, -0.355f}, vec3{x0, y0, -0.355f}, bc, vec3{0, 0, -1});
        }
        m.st = fabricWelt;
        std::vector<vec3> armPipe;
        armPipe.push_back(vec3{-0.935f, 0.155f, 0.381f});
        armPipe.push_back(vec3{-0.935f, 0.515f, 0.384f});
        for (int i = 0; i <= 8; ++i) {
            float a = PI * i / 8.0f;
            armPipe.push_back(vec3{-0.8485f - std::cos(a) * 0.095f, 0.516f + std::sin(a) * 0.084f, 0.384f});
        }
        armPipe.push_back(vec3{-0.762f, 0.515f, 0.384f});
        armPipe.push_back(vec3{-0.762f, 0.255f, 0.381f});
        m.tube(armPipe, 0.0055f, 4);

        m.st = brassMat;
        for (int i = 0; i < 6; ++i) {
            float ty = 0.20f + 0.058f * i;
            m.cyl(vec3{-0.922f, ty, 0.376f}, vec3{-0.922f, ty, 0.386f}, 0.0055f, 0.005f, 5, true);
        }
    }

    // 5. Right armrest (BROKEN with exposed wooden frame, splinters, torn fabric & foam)
    m.st = fabricMain;
    m.bbox(vec3{0.760f, 0.140f, -0.355f}, vec3{0.932f, 0.335f, 0.365f}); // intact lower box
    // Exposed wooden skeleton
    m.st = woodRaw;
    m.bbox(vec3{0.782f, 0.155f, -0.328f}, vec3{0.834f, 0.562f, -0.270f}); // rear inner post
    m.bbox(vec3{0.870f, 0.155f, -0.328f}, vec3{0.918f, 0.558f, -0.270f}); // rear outer post
    m.bbox(vec3{0.782f, 0.155f,  0.288f}, vec3{0.834f, 0.440f,  0.342f}); // snapped front inner post
    m.bbox(vec3{0.870f, 0.155f,  0.288f}, vec3{0.914f, 0.392f,  0.340f}); // snapped front outer post
    m.bbox(vec3{0.772f, 0.322f, -0.320f}, vec3{0.822f, 0.365f,  0.338f}); // lower inner rail
    m.bbox(vec3{0.880f, 0.312f, -0.320f}, vec3{0.918f, 0.352f,  0.332f}); // lower outer rail
    m.bbox(vec3{0.782f, 0.525f, -0.328f}, vec3{0.912f, 0.568f, -0.025f}); // rear top rail stub
    // Charred tip at break
    m.st = woodChar;
    m.bbox(vec3{0.782f, 0.525f, -0.030f}, vec3{0.912f, 0.568f, -0.008f});
    // Diagonal inner brace plank
    m.st = woodDark;
    m.cyl(vec3{0.840f, 0.350f, -0.295f}, vec3{0.840f, 0.535f, -0.075f}, 0.020f, 0.020f, 4, true);
    // Cracked inner plywood backing slat
    m.bbox(vec3{0.764f, 0.250f, -0.340f}, vec3{0.780f, 0.515f, -0.060f});
    m.bbox(vec3{0.764f, 0.250f, -0.060f}, vec3{0.780f, 0.395f,  0.240f});
    // Collapsed broken front top rail resting on front snapped post
    m.X = X0 * mTrans(vec3{0.845f, 0.486f, 0.145f}) * mQuat(qaxis(vec3{1, 0, 0}, 0.32f));
    m.st = woodRaw;
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.056f, 0.020f, 0.190f});
    m.X = X0;
    // Loose snapped plank wedged across inner frame rails
    m.X = X0 * mTrans(vec3{0.835f, 0.368f, 0.155f}) * mQuat(qaxis(vec3{0, 1, 0}, -0.45f)) * mQuat(qaxis(vec3{0, 0, 1}, 0.16f));
    m.st = woodDark;
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.022f, 0.010f, 0.135f});
    m.X = X0;
    // Wood splinters on snapped posts & top rail
    auto addSplinter = [&](vec3 a, vec3 b, float ra) {
        m.st = (r.chance(0.3f) ? woodChar : woodRaw);
        m.cyl(a, b, ra, 0.002f, 5, true);
    };
    addSplinter(vec3{0.796f, 0.435f, 0.308f}, vec3{0.790f, 0.488f, 0.320f}, 0.010f);
    addSplinter(vec3{0.822f, 0.432f, 0.328f}, vec3{0.830f, 0.476f, 0.338f}, 0.008f);
    addSplinter(vec3{0.884f, 0.388f, 0.308f}, vec3{0.892f, 0.434f, 0.302f}, 0.009f);
    addSplinter(vec3{0.905f, 0.388f, 0.330f}, vec3{0.912f, 0.422f, 0.342f}, 0.007f);
    addSplinter(vec3{0.805f, 0.548f, -0.015f}, vec3{0.798f, 0.556f, 0.048f}, 0.011f);
    addSplinter(vec3{0.875f, 0.540f, -0.015f}, vec3{0.888f, 0.530f, 0.040f}, 0.010f);
    addSplinter(vec3{0.840f, 0.558f, -0.015f}, vec3{0.836f, 0.570f, 0.032f}, 0.008f);
    // Bent rusty nails/staples
    m.st = rustLo;
    for (int i = 0; i < 5; ++i) {
        float nz = -0.26f + 0.055f * i;
        m.cyl(vec3{0.80f + (i % 2) * 0.08f, 0.566f, nz}, vec3{0.81f + (i % 2) * 0.075f, 0.588f, nz + r.r(-0.012f, 0.012f)}, 0.0022f, 0.0018f, 4, true);
    }
    // Torn foam clinging to rear half of broken arm rail
    m.st = foamHi;
    m.ball(vec3{0.848f, 0.576f, -0.22f}, vec3{0.068f, 0.022f, 0.085f}, 6, 4);
    m.st = foamLo;
    m.ball(vec3{0.865f, 0.570f, -0.10f}, vec3{0.056f, 0.020f, 0.068f}, 6, 4);
    m.st = foamHi;
    m.ball(vec3{0.842f, 0.365f, 0.04f}, vec3{0.044f, 0.018f, 0.052f}, 6, 4);
    // Peeled outer cloth flap curling down (double-sided)
    m.st = fabricMain;
    {
        const int nu = 6, nv = 4;
        auto flapPt = [&](int i, int j) -> vec3 {
            float u = (float)i / nu, v = (float)j / nv;
            float z = lerp(-0.352f, 0.240f, u);
            float y = lerp(0.285f, 0.545f - u * 0.24f, v);
            float curl = u * v * 0.018f + 0.006f * std::sin(u * 9.0f + v * 5.0f);
            float x = 0.928f + std::min(0.018f, curl);
            return vec3{x, y, z};
        };
        for (int i = 0; i < nu; ++i)
            for (int j = 0; j < nv; ++j)
                quad2(flapPt(i, j), flapPt(i + 1, j), flapPt(i + 1, j + 1), flapPt(i, j + 1));
    }
    // Torn front drooping flap
    {
        const int nu = 4, nv = 2;
        auto fp = [&](int i, int j) -> vec3 {
            float u = (float)i / nu, v = (float)j / nv;
            float x = lerp(0.768f, 0.925f, u);
            float y = lerp(0.215f + 0.04f * std::sin(u * PI), 0.340f - u * 0.03f, v);
            float z = 0.366f + (1.0f - v) * 0.024f + 0.005f * std::cos(u * 8.0f);
            return vec3{x, y, z};
        };
        for (int i = 0; i < nu; ++i)
            for (int j = 0; j < nv; ++j)
                quad2(fp(i, j), fp(i + 1, j), fp(i + 1, j + 1), fp(i, j + 1));
    }

    // 6. Seat Cushions: Left intact, Right slightly shifted/tilted, Center BURST
    m.st = fabricMain;
    m.X = X0 * mTrans(vec3{-0.505f, 0.328f, 0.075f}) * mQuat(qaxis(vec3{0, 1, 0}, -0.02f));
    emitPillow(vec3{0.248f, 0.074f, 0.335f}, 8, 6, 0.14f, 0.007f, r.r(0, TAU), false, false, true);
    m.X = X0;

    m.X = X0 * mTrans(vec3{0.502f, 0.326f, 0.098f}) * mQuat(qaxis(vec3{0, 1, 0}, 0.04f)) * mQuat(qaxis(vec3{0, 0, 1}, -0.04f));
    emitPillow(vec3{0.245f, 0.073f, 0.318f}, 8, 6, 0.13f, 0.008f, r.r(0, TAU), false, false, true);
    m.X = X0;

    // Center BURST cushion shell with torn cutout
    m.X = X0 * mTrans(vec3{0.00f, 0.328f, 0.078f});
    emitPillow(vec3{0.252f, 0.076f, 0.334f}, 10, 8, 0.10f, 0.009f, r.r(0, TAU), false, true, true);
    m.X = X0;

    // Inner dark cavity lining under burst center cushion
    m.st = fabricDark;
    m.bbox(vec3{-0.18f, 0.252f, -0.06f}, vec3{0.19f, 0.268f, 0.31f});
    // Torn foam bed & spilling jagged chunks
    m.st = foamHi;
    m.ball(vec3{-0.04f, 0.305f, 0.08f}, vec3{0.135f, 0.048f, 0.125f}, 7, 4);
    m.st = foamLo;
    m.ball(vec3{ 0.08f, 0.315f, 0.14f}, vec3{0.110f, 0.052f, 0.108f}, 7, 4);
    m.st = foamHi;
    m.ball(vec3{-0.02f, 0.345f, 0.28f}, vec3{0.088f, 0.046f, 0.078f}, 6, 4);
    m.ball(vec3{ 0.09f, 0.365f, 0.25f}, vec3{0.068f, 0.044f, 0.065f}, 6, 4);
    m.st = foamLo;
    m.ball(vec3{-0.11f, 0.372f, 0.19f}, vec3{0.062f, 0.040f, 0.058f}, 6, 4);
    m.st = foamHi;
    m.ball(vec3{ 0.01f, 0.398f, 0.16f}, vec3{0.055f, 0.036f, 0.052f}, 6, 4);
    // White batting / stuffing tufts bursting around coils
    m.st = battingMat;
    m.ball(vec3{-0.07f, 0.405f, 0.06f}, vec3{0.048f, 0.032f, 0.045f}, 6, 4);
    m.ball(vec3{ 0.05f, 0.415f, 0.12f}, vec3{0.054f, 0.030f, 0.046f}, 6, 4);
    m.ball(vec3{-0.01f, 0.388f, 0.33f}, vec3{0.044f, 0.026f, 0.042f}, 6, 4);
    m.ball(vec3{ 0.12f, 0.390f, 0.02f}, vec3{0.040f, 0.028f, 0.038f}, 6, 4);
    // Tiny crumbled foam bits resting on front apron / neighboring cushions
    m.st = foamHi;
    m.ball(vec3{-0.29f, 0.408f, 0.22f}, vec3{0.018f, 0.012f, 0.016f}, 5, 3);
    m.ball(vec3{ 0.28f, 0.402f, 0.28f}, vec3{0.016f, 0.011f, 0.015f}, 5, 3);
    m.st = foamLo;
    m.ball(vec3{-0.08f, 0.270f, 0.39f}, vec3{0.019f, 0.012f, 0.014f}, 5, 3);
    m.ball(vec3{ 0.06f, 0.268f, 0.392f}, vec3{0.015f, 0.010f, 0.014f}, 5, 3);
    m.ball(vec3{-0.18f, 0.398f, 0.32f}, vec3{0.017f, 0.012f, 0.015f}, 5, 3);

    // 4 rusted helical coil springs anchored on webbing inside burst seat
    emitCoil(vec3{-0.085f, 0.248f,  0.04f}, vec3{-0.125f, 0.505f, 0.095f}, 0.044f, 3.2f, r.r(0, TAU), 0.0045f);
    emitCoil(vec3{ 0.015f, 0.248f,  0.11f}, vec3{ 0.042f, 0.548f, 0.195f}, 0.048f, 3.5f, r.r(0, TAU), 0.0046f);
    emitCoil(vec3{ 0.105f, 0.248f, -0.02f}, vec3{ 0.145f, 0.460f, 0.010f}, 0.042f, 2.8f, r.r(0, TAU), 0.0043f);
    emitCoil(vec3{-0.035f, 0.248f,  0.22f}, vec3{-0.055f, 0.422f, 0.358f}, 0.040f, 2.6f, r.r(0, TAU), 0.0042f);
    // Bent steel tie wire linking coils loosely
    m.st = ironDark;
    std::vector<vec3> tie = {
        {-0.095f, 0.365f, 0.05f}, {-0.045f, 0.392f, 0.09f}, {0.015f, 0.415f, 0.13f},
        { 0.080f, 0.388f, 0.08f}, { 0.120f, 0.365f, 0.00f}
    };
    m.tube(tie, 0.0028f, 4);

    // 7. Three Soft Back Cushions (tilted back against backrest, folded & tufted)
    auto addBackCushion = [&](vec3 pos, vec3 half, float rx, float ry, float rz, float ph, bool tornCorner) {
        // Local pillow has +Y pointing outward as cushion front face, rotated by ~+PI/2 around X
        mat4 B = X0 * mTrans(pos) * mQuat(qaxis(vec3{0, 0, 1}, rz)) * mQuat(qaxis(vec3{0, 1, 0}, ry))
                 * mQuat(qaxis(vec3{1, 0, 0}, PI * 0.5f + rx));
        m.X = B;
        m.st = fabricMain;
        emitPillow(half, 8, 6, 0.22f, 0.009f, ph, true, false, true);
        // 2 fabric-covered tuft buttons seated in the dimples
        m.st = fabricWelt;
        float bx = half.x * 0.40f;
        float bz = half.z * 0.10f;
        float by = half.y * 0.72f;
        m.ball(vec3{-bx, by, bz}, vec3{0.015f, 0.010f, 0.015f}, 6, 3);
        m.ball(vec3{ bx, by, bz}, vec3{0.015f, 0.010f, 0.015f}, 6, 3);
        if (tornCorner) {
            m.st = foamHi;
            m.ball(vec3{half.x * 0.58f, half.y * 0.62f, half.z * 0.56f}, vec3{0.028f, 0.022f, 0.024f}, 5, 3);
            m.st = battingMat;
            m.ball(vec3{half.x * 0.64f, half.y * 0.68f, half.z * 0.62f}, vec3{0.022f, 0.018f, 0.020f}, 5, 3);
        }
        m.X = X0;
    };
    addBackCushion(vec3{-0.505f, 0.560f, -0.225f}, vec3{0.246f, 0.080f, 0.215f}, -0.145f, 0.02f,  0.04f, r.r(0, TAU), false);
    addBackCushion(vec3{ 0.000f, 0.528f, -0.220f}, vec3{0.248f, 0.078f, 0.205f}, -0.165f, 0.04f, -0.04f, r.r(0, TAU), true);
    addBackCushion(vec3{ 0.502f, 0.554f, -0.216f}, vec3{0.244f, 0.078f, 0.210f}, -0.140f, -0.03f, -0.11f, r.r(0, TAU), false);

    // 8. Accent throw pillow tucked against intact left armrest
    m.X = X0 * mTrans(vec3{-0.635f, 0.500f, -0.055f}) * mQuat(qaxis(vec3{0, 1, 0}, 0.55f))
          * mQuat(qaxis(vec3{0, 0, 1}, 0.26f)) * mQuat(qaxis(vec3{1, 0, 0}, PI * 0.5f - 0.34f));
    m.st = fabricPillow;
    emitPillow(vec3{0.155f, 0.056f, 0.148f}, 6, 5, 0.28f, 0.008f, r.r(0, TAU), false, false, false);
    m.X = X0;

    // 9. Contoured Organic Soot / Scorch Marks (Russflecken)
    // Center back cushion lower-right & lower-center scorch blast zone
    emitSoot(vec3{0.08f, 0.485f, -0.145f}, vec3{0.0f, 0.16f, 0.987f}, vec3{1, 0, 0}, vec3{0, 0.987f, -0.16f}, 0.125f, 0.105f, 1.2f, true);
    emitSoot(vec3{-0.06f, 0.435f, -0.138f}, vec3{0.0f, 0.16f, 0.987f}, vec3{1, 0, 0}, vec3{0, 0.987f, -0.16f}, 0.085f, 0.072f, 2.7f, true);
    // Left seat cushion inner smoke drift
    emitSoot(vec3{-0.33f, 0.402f, 0.09f}, vec3{0, 1, 0}, vec3{1, 0, 0}, vec3{0, 0, 1}, 0.075f, 0.110f, 0.8f, false);
    // Right seat cushion inner smudge
    emitSoot(vec3{0.34f, 0.401f, 0.05f}, vec3{0, 1, 0}, vec3{1, 0, 0}, vec3{0, 0, 1}, 0.080f, 0.095f, 3.4f, true);
    // Center burst cushion rear rim char
    emitSoot(vec3{-0.15f, 0.404f, -0.12f}, vec3{0, 1, 0}, vec3{1, 0, 0}, vec3{0, 0, 1}, 0.070f, 0.068f, 4.1f, true);
    // Left armrest inner wall smoke mark
    emitSoot(vec3{-0.761f, 0.445f, 0.08f}, vec3{1, 0, 0}, vec3{0, 1, 0}, vec3{0, 0, 1}, 0.075f, 0.105f, 1.9f, false);
    // Front apron faint scorch drip below burst edge
    emitSoot(vec3{0.02f, 0.228f, 0.411f}, vec3{0, 0, 1}, vec3{1, 0, 0}, vec3{0, 1, 0}, 0.115f, 0.036f, 2.2f, false);

    m.X = X0;
}
static void dsFridgeWreck(MB &m, unsigned seed) {
  if (NightMesh::append<grid_placed_dsFridgeWreck>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);

    const auto paint = S(0xd9d6cc, M_CARPAINT, 0.52f, 0.0f, 0.06f);
    const auto liner = S(0xcbc5b5, M_PLAIN, 0.52f, 0.0f, 0.0f);
    const auto linerGrime = S(0x8a7e64, M_PLAIN, 0.80f, 0.0f, 0.0f);
    const auto rust = S(0x6c381f, M_METAL, 0.90f, 0.0f, 0.14f);
    const auto rustDark = S(0x472414, M_METAL, 0.94f, 0.0f, 0.10f);
    const auto steel = S(0x767b80, M_METAL, 0.48f, 0.0f, 0.84f);
    const auto chrome = S(0xb8bec3, M_METAL, 0.24f, 0.0f, 0.92f);
    const auto darkIron = S(0x232528, M_METAL, 0.64f, 0.0f, 0.68f);
    const auto copper = S(0x9c5936, M_METAL, 0.47f, 0.0f, 0.84f);
    const auto rubber = S(0x202124, M_RUBBER, 0.87f, 0.0f, 0.0f);
    const auto glassGreen = S(0x364e26, M_PLAIN, 0.14f, 0.0f, 0.06f);
    const auto glassAmber = S(0x6a4318, M_PLAIN, 0.14f, 0.0f, 0.06f);
    const auto glassClear = S(0x9eb2b6, M_PLAIN, 0.15f, 0.0f, 0.08f);
    const auto labelCol = S(0xc8bc9d, M_PLAIN, 0.86f, 0.0f, 0.0f);
    const auto labelAlt = S(0x475966, M_PLAIN, 0.86f, 0.0f, 0.0f);
    const auto alu = S(0xa4aab0, M_METAL, 0.46f, 0.0f, 0.80f);
    const auto canRed = S(0x8a302a, M_METAL, 0.47f, 0.0f, 0.46f);
    const auto canBlue = S(0x32506a, M_METAL, 0.48f, 0.0f, 0.48f);

    // Upright dimensions: 0.75 m wide (X), 1.75 m tall (Y), 0.70 m deep (Z), doors at +Z
    const float HW = 0.375f, R = 0.030f, WT = 0.048f;
    const float YB = 0.045f, YT = 1.750f, YIN = 0.093f;
    const float ZB = -0.316f, ZF = 0.288f, ZIN = -0.268f;
    const float DT = 0.062f;
    const float BAYY = 0.305f, BAYZ = -0.055f;

    auto emitGrid = [&](int nu, int nv, auto pt, vec3 wantDir) {
        std::vector<vec3> g((nu + 1) * (nv + 1));
        for (int j = 0; j <= nv; ++j)
            for (int i = 0; i <= nu; ++i)
                g[j * (nu + 1) + i] = pt((float)i / (float)nu, (float)j / (float)nv);
        for (int j = 0; j < nv; ++j) {
            for (int i = 0; i < nu; ++i) {
                vec3 a = g[j * (nu + 1) + i], b = g[j * (nu + 1) + i + 1];
                vec3 c = g[(j + 1) * (nu + 1) + i + 1], d = g[(j + 1) * (nu + 1) + i];
                if (dot(cross(b - a, c - a), wantDir) >= 0.0f) m.quad(a, b, c, d);
                else m.quad(d, c, b, a);
            }
        }
    };
    auto arcStrip = [&](int seg, auto pt, vec3 wantDir) {
        emitGrid(1, seg, [&](float u, float v) { return pt(u, v * PI * 0.5f); }, wantDir);
    };
    auto softDent = [](float da, float db, float rad, float depth) {
        float d = std::sqrt(da * da + db * db);
        if (d >= rad) return 0.0f;
        float w = 0.5f * (1.0f + std::cos(PI * d / rad));
        return -depth * w * w;
    };
    auto edgeFadeM = [](float a, float a0, float a1, float b, float b0, float b1, float margin) {
        float d = std::min(std::min(a - a0, a1 - a), std::min(b - b0, b1 - b));
        float t = clampf(d / margin, 0.0f, 1.0f);
        return t * t;
    };
    auto rustSeam = [&](vec3 a, vec3 b, float w, float h, bool dark) {
        m.st = dark ? rustDark : rust;
        vec3 c = (a + b) * 0.5f, d = b - a;
        m.box(c, vec3{std::max(std::fabs(d.x) * 0.5f, w), std::max(std::fabs(d.y) * 0.5f, h),
                      std::max(std::fabs(d.z) * 0.5f, w)});
    };

    // Adjustable leveling feet (y = 0.000 .. 0.048)
    const float fxX[4] = {-0.315f, 0.315f, -0.315f, 0.315f};
    const float fxZ[4] = {-0.255f, -0.255f, 0.235f, 0.235f};
    for (int i = 0; i < 4; ++i) {
        m.st = rubber;
        m.cyl(vec3{fxX[i], 0.0f, fxZ[i]}, vec3{fxX[i], 0.024f, fxZ[i]}, 0.026f, 0.024f, 8, true);
        m.st = steel;
        m.cyl(vec3{fxX[i], 0.024f, fxZ[i]}, vec3{fxX[i], YB + 0.006f, fxZ[i]}, 0.009f, 0.009f, 6, false);
    }

    // Upright cabinet shell: single paint color 0xd9d6cc, 3 cm rounded edges, deep soft dent on +X
    m.st = paint;
    emitGrid(18, 8, [&](float u, float v) {
        float y = lerp(YB + R, YT - R, u), z = lerp(ZB + R, ZF, v);
        float dent = softDent(y - 0.86f, z - 0.02f, 0.28f, 0.040f)
                   * edgeFadeM(y, YB + R, YT - R, z, ZB + R, ZF, 0.06f);
        return vec3{HW + dent, y, z};
    }, vec3{1.0f, 0.0f, 0.0f});
    m.quad(vec3{-HW, YB + R, ZB + R}, vec3{-HW, YT - R, ZB + R}, vec3{-HW, YT - R, ZF}, vec3{-HW, YB + R, ZF});
    m.quad(vec3{-HW + R, YT, ZB + R}, vec3{HW - R, YT, ZB + R}, vec3{HW - R, YT, ZF}, vec3{-HW + R, YT, ZF});
    m.quad(vec3{-HW + R, YB, BAYZ}, vec3{-HW + R, YB, ZF}, vec3{HW - R, YB, ZF}, vec3{HW - R, YB, BAYZ});
    m.quad(vec3{-HW + R, BAYY, ZB}, vec3{-HW + R, YT - R, ZB}, vec3{HW - R, YT - R, ZB}, vec3{HW - R, BAYY, ZB});

    // 3 cm rounded cabinet edge fillets and top corners
    arcStrip(5, [&](float u, float a) {
        return vec3{-HW + R - R * std::sin(a), lerp(YB + R, YT - R, u), ZB + R - R * std::cos(a)};
    }, vec3{-1.0f, 0.0f, -1.0f});
    arcStrip(5, [&](float u, float a) {
        return vec3{HW - R + R * std::sin(a), lerp(YB + R, YT - R, u), ZB + R - R * std::cos(a)};
    }, vec3{1.0f, 0.0f, -1.0f});
    arcStrip(5, [&](float u, float a) {
        return vec3{-HW + R - R * std::sin(a), YT - R + R * std::cos(a), lerp(ZB + R, ZF, u)};
    }, vec3{-1.0f, 1.0f, 0.0f});
    arcStrip(5, [&](float u, float a) {
        return vec3{HW - R + R * std::sin(a), YT - R + R * std::cos(a), lerp(ZB + R, ZF, u)};
    }, vec3{1.0f, 1.0f, 0.0f});
    arcStrip(5, [&](float u, float a) {
        return vec3{lerp(-HW + R, HW - R, u), YT - R + R * std::cos(a), ZB + R - R * std::sin(a)};
    }, vec3{0.0f, 1.0f, -1.0f});
    arcStrip(5, [&](float u, float a) {
        return vec3{-HW + R - R * std::sin(a), YB + R - R * std::cos(a), lerp(BAYZ, ZF, u)};
    }, vec3{-1.0f, -1.0f, 0.0f});
    arcStrip(5, [&](float u, float a) {
        return vec3{HW - R + R * std::sin(a), YB + R - R * std::cos(a), lerp(BAYZ, ZF, u)};
    }, vec3{1.0f, -1.0f, 0.0f});
    m.ball(vec3{-HW + R, YT - R, ZB + R}, vec3{R, R, R}, 6, 4);
    m.ball(vec3{HW - R, YT - R, ZB + R}, vec3{R, R, R}, 6, 4);
    m.ball(vec3{-HW + R, YB + R, BAYZ}, vec3{R, R, R}, 6, 4);
    m.ball(vec3{HW - R, YB + R, BAYZ}, vec3{R, R, R}, 6, 4);

    // Narrow edge-only rust seams
    rustSeam(vec3{-0.33f, YB + 0.008f, ZF - 0.004f}, vec3{0.31f, YB + 0.008f, ZF - 0.004f}, 0.004f, 0.004f, true);
    rustSeam(vec3{HW - 0.003f, 0.08f, ZF - 0.004f}, vec3{HW - 0.003f, 0.56f, ZF - 0.004f}, 0.003f, 0.003f, false);
    rustSeam(vec3{HW - 0.003f, 0.14f, ZB + 0.008f}, vec3{HW - 0.003f, 0.42f, ZB + 0.008f}, 0.003f, 0.003f, true);
    rustSeam(vec3{-HW + 0.003f, 0.07f, ZF - 0.004f}, vec3{-HW + 0.003f, 0.28f, ZF - 0.004f}, 0.003f, 0.003f, false);
    rustSeam(vec3{-0.30f, BAYY + 0.004f, ZB + 0.003f}, vec3{0.28f, BAYY + 0.004f, ZB + 0.003f}, 0.003f, 0.004f, false);
    rustSeam(vec3{-0.28f, YT - 0.004f, ZF - 0.004f}, vec3{0.18f, YT - 0.004f, ZF - 0.004f}, 0.003f, 0.003f, true);

    // Front rim & upright two-compartment interior liner
    const float XI0 = -HW + WT, XI1 = HW - WT;
    m.st = liner;
    m.bbox(vec3{-HW, YB, ZF - 0.014f}, vec3{XI0, YT, ZF});
    m.bbox(vec3{XI1, YB, ZF - 0.014f}, vec3{HW, YT, ZF});
    m.bbox(vec3{-HW, YT - WT, ZF - 0.014f}, vec3{HW, YT, ZF});
    m.bbox(vec3{-HW, YB, ZF - 0.014f}, vec3{HW, YIN, ZF});
    m.bbox(vec3{XI0 - 0.008f, YIN, ZIN}, vec3{XI0 + 0.004f, YT - WT, ZF - 0.010f});
    m.bbox(vec3{XI1 - 0.004f, YIN, ZIN}, vec3{XI1 + 0.008f, YT - WT, ZF - 0.010f});
    m.bbox(vec3{XI0, YB, BAYZ}, vec3{XI1, YIN, ZF - 0.010f});
    m.bbox(vec3{XI0, YIN, ZIN - 0.008f}, vec3{XI1, BAYY, BAYZ});
    m.cyl(vec3{XI0, BAYY - 0.020f, BAYZ - 0.020f}, vec3{XI1, BAYY - 0.020f, BAYZ - 0.020f}, 0.020f, 0.020f, 6, false);
    m.bbox(vec3{XI0, BAYY - 0.010f, ZIN - 0.008f}, vec3{XI1, YT - WT, ZIN + 0.004f});
    m.bbox(vec3{XI0, YT - WT - 0.004f, ZIN}, vec3{XI1, YT - WT + 0.008f, ZF - 0.010f});
    // Insulated horizontal divider between freezer (top) & fridge (bottom)
    m.bbox(vec3{-HW, 1.205f, ZIN}, vec3{HW, 1.245f, ZF});
    m.st = alu;
    m.bbox(vec3{XI0 + 0.004f, 1.245f, ZIN + 0.004f}, vec3{XI1 - 0.004f, 1.260f, ZF - 0.020f});
    m.st = linerGrime;
    m.cyl(vec3{0.0f, 0.34f, ZIN + 0.006f}, vec3{0.0f, 0.34f, ZIN + 0.012f}, 0.014f, 0.014f, 6, true);

    // Thermostat & light housing on right interior wall
    m.st = liner;
    m.box(vec3{XI1 - 0.024f, 1.11f, 0.04f}, vec3{0.022f, 0.075f, 0.048f});
    m.st = glassClear;
    m.box(vec3{XI1 - 0.046f, 1.07f, 0.04f}, vec3{0.007f, 0.032f, 0.034f});
    m.st = darkIron;
    m.cyl(vec3{XI1 - 0.044f, 1.15f, 0.04f}, vec3{XI1 - 0.056f, 1.15f, 0.04f}, 0.015f, 0.013f, 8, true);

    // Interior shelf support ribs & 3 wire shelves (middle one broken loose!)
    const float shelfY[3] = {0.380f, 0.655f, 0.940f};
    m.st = liner;
    for (int i = 0; i < 3; ++i) {
        m.box(vec3{XI0 + 0.008f, shelfY[i] - 0.010f, 0.005f}, vec3{0.009f, 0.008f, 0.255f});
        m.box(vec3{XI1 - 0.008f, shelfY[i] - 0.010f, 0.005f}, vec3{0.009f, 0.008f, 0.255f});
    }
    auto drawWireShelf = [&](float yPos) {
        m.st = chrome;
        m.cyl(vec3{-0.318f, yPos, -0.250f}, vec3{0.318f, yPos, -0.250f}, 0.0055f, 0.0055f, 6, false);
        m.cyl(vec3{-0.318f, yPos, 0.245f}, vec3{0.318f, yPos, 0.245f}, 0.0062f, 0.0062f, 6, false);
        for (int i = 0; i < 9; ++i) {
            float xw = lerp(-0.295f, 0.295f, (float)i / 8.0f);
            m.cyl(vec3{xw, yPos, -0.250f}, vec3{xw, yPos, 0.245f}, 0.0030f, 0.0030f, 4, false);
        }
        m.cyl(vec3{-0.318f, yPos - 0.004f, -0.09f}, vec3{0.318f, yPos - 0.004f, -0.09f}, 0.0034f, 0.0034f, 4, false);
        m.cyl(vec3{-0.318f, yPos - 0.004f, 0.09f}, vec3{0.318f, yPos - 0.004f, 0.09f}, 0.0034f, 0.0034f, 4, false);
    };
    drawWireShelf(0.380f);
    drawWireShelf(0.940f);
    m.X = X0 * mTrans(vec3{-0.316f, 0.655f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, -0.44f))
             * mTrans(vec3{0.316f, -0.655f, 0.0f});
    drawWireShelf(0.655f);
    m.X = X0;

    // Rear full-height condenser grille (Kuehlgitter) at z = -0.342
    m.st = darkIron;
    for (int sx = -1; sx <= 1; sx += 2)
        for (int sy = 0; sy < 2; ++sy)
            m.box(vec3{sx * 0.295f, sy == 0 ? 0.42f : 1.56f, -0.329f}, vec3{0.009f, 0.012f, 0.014f});
    std::vector<vec3> coil;
    for (int i = 0; i < 14; ++i) {
        float yc = lerp(0.36f, 1.66f, (float)i / 13.0f);
        float xA = (i % 2 == 0) ? -0.305f : 0.305f;
        coil.push_back(vec3{xA, yc, -0.342f});
        coil.push_back(vec3{-xA, yc, -0.342f});
    }
    m.tube(coil, 0.0052f, 5);
    for (int i = 0; i < 8; ++i) {
        float xf = lerp(-0.27f, 0.27f, (float)i / 7.0f);
        m.cyl(vec3{xf, 0.345f, -0.336f}, vec3{xf, 1.675f, -0.336f}, 0.0023f, 0.0023f, 4, false);
    }

    // Rear bottom motor bay (y = 0.045 .. 0.305, z = -0.316 .. -0.055)
    m.st = paint;
    m.bbox(vec3{-HW, YB, ZB + R}, vec3{-0.332f, BAYY, BAYZ});
    m.bbox(vec3{0.332f, YB, ZB + R}, vec3{HW, BAYY, BAYZ});
    m.bbox(vec3{-HW, BAYY - 0.012f, ZB}, vec3{HW, BAYY, BAYZ});
    m.st = darkIron;
    m.bbox(vec3{-0.332f, YB, ZB}, vec3{0.332f, YB + 0.013f, BAYZ});
    m.bbox(vec3{-0.332f, YB, BAYZ - 0.012f}, vec3{0.332f, BAYY, BAYZ});

    const vec3 cmpC = {-0.06f, 0.0f, -0.185f};
    m.st = rubber;
    for (int sx = -1; sx <= 1; sx += 2)
        for (int sz = -1; sz <= 1; sz += 2)
            m.cyl(vec3{cmpC.x + sx * 0.065f, YB + 0.013f, cmpC.z + sz * 0.065f},
                  vec3{cmpC.x + sx * 0.065f, YB + 0.034f, cmpC.z + sz * 0.065f}, 0.014f, 0.012f, 6, true);
    m.st = darkIron;
    m.cyl(vec3{cmpC.x, 0.095f, cmpC.z}, vec3{cmpC.x, 0.205f, cmpC.z}, 0.082f, 0.082f, 10, false);
    m.ball(vec3{cmpC.x, 0.095f, cmpC.z}, vec3{0.082f, 0.034f, 0.082f}, 10, 3);
    m.ball(vec3{cmpC.x, 0.205f, cmpC.z}, vec3{0.082f, 0.042f, 0.082f}, 10, 3);
    m.cyl(vec3{cmpC.x, 0.145f, cmpC.z}, vec3{cmpC.x, 0.155f, cmpC.z}, 0.088f, 0.088f, 10, false);
    m.box(vec3{cmpC.x + 0.088f, 0.130f, cmpC.z - 0.01f}, vec3{0.022f, 0.032f, 0.028f});
    m.st = linerGrime;
    m.bbox(vec3{0.125f, YB + 0.013f, -0.255f}, vec3{0.295f, YB + 0.072f, -0.115f});

    m.st = copper;
    m.tube({vec3{cmpC.x - 0.06f, 0.185f, cmpC.z - 0.045f}, vec3{-0.22f, 0.195f, -0.28f},
            vec3{-0.28f, 0.27f, -0.335f}, vec3{-0.305f, 0.36f, -0.342f}}, 0.0058f, 5);
    m.tube({vec3{cmpC.x + 0.04f, 0.225f, cmpC.z + 0.03f}, vec3{0.08f, 0.255f, -0.12f},
            vec3{0.14f, 0.255f, -0.07f}, vec3{0.14f, 0.20f, -0.055f}}, 0.0055f, 5);

    // Protective rear motor-bay louver grille (slightly skewed open on one screw)
    m.st = steel;
    m.X = X0 * mTrans(vec3{-0.32f, 0.28f, ZB - 0.005f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.16f));
    for (int i = 0; i < 5; ++i)
        m.box(vec3{0.31f, -0.035f - i * 0.042f, 0.0f}, vec3{0.31f, 0.011f, 0.004f});
    m.box(vec3{0.01f, -0.12f, 0.0f}, vec3{0.009f, 0.115f, 0.006f});
    m.box(vec3{0.61f, -0.12f, 0.0f}, vec3{0.009f, 0.115f, 0.006f});
    m.X = X0;

    // Power cord & plug behind right corner
    m.st = rubber;
    m.tube({vec3{cmpC.x + 0.105f, 0.12f, cmpC.z - 0.01f}, vec3{0.24f, 0.075f, -0.29f},
            vec3{0.34f, 0.045f, -0.33f}, vec3{0.40f, 0.009f, -0.34f},
            vec3{0.46f, 0.008f, -0.26f}, vec3{0.44f, 0.014f, -0.16f}}, 0.0065f, 5);
    m.roundBox(vec3{0.43f, 0.016f, -0.135f}, vec3{0.019f, 0.015f, 0.024f}, 0.004f);
    m.st = steel;
    m.box(vec3{0.422f, 0.016f, -0.102f}, vec3{0.0025f, 0.0025f, 0.010f});
    m.box(vec3{0.438f, 0.016f, -0.102f}, vec3{0.0025f, 0.0025f, 0.010f});

    // Helper: upright door (local x in [x0,x1], y in [y0,y1], z in [0, DT]), 3 cm rounded front edges
    auto drawRoundedDoor = [&](float x0, float x1, float y0, float y1, bool dented) {
        m.st = paint;
        if (dented) {
            emitGrid(16, 8, [&](float u, float v) {
                float x = lerp(x0 + R, x1 - R, u), y = lerp(y0 + R, y1 - R, v);
                float d = softDent(x - 0.42f, y + 0.56f, 0.27f, 0.036f)
                        * edgeFadeM(x, x0 + R, x1 - R, y, y0 + R, y1 - R, 0.055f);
                return vec3{x, y, DT + d};
            }, vec3{0.0f, 0.0f, 1.0f});
        } else {
            m.quad(vec3{x0 + R, y0 + R, DT}, vec3{x1 - R, y0 + R, DT}, vec3{x1 - R, y1 - R, DT}, vec3{x0 + R, y1 - R, DT});
        }
        float zS = DT - R;
        m.bbox(vec3{x0, y0 + R, 0.0f}, vec3{x0 + 0.012f, y1 - R, zS});
        m.bbox(vec3{x1 - 0.012f, y0 + R, 0.0f}, vec3{x1, y1 - R, zS});
        m.bbox(vec3{x0 + R, y0, 0.0f}, vec3{x1 - R, y0 + 0.012f, zS});
        m.bbox(vec3{x0 + R, y1 - 0.012f, 0.0f}, vec3{x1 - R, y1, zS});
        m.bbox(vec3{x0 + 0.012f, y0 + 0.012f, 0.0f}, vec3{x1 - 0.012f, y1 - 0.012f, zS});
        arcStrip(4, [&](float u, float a) {
            return vec3{x0 + R - R * std::sin(a), lerp(y0 + R, y1 - R, u), zS + R * std::cos(a)};
        }, vec3{-1.0f, 0.0f, 1.0f});
        arcStrip(4, [&](float u, float a) {
            return vec3{x1 - R + R * std::sin(a), lerp(y0 + R, y1 - R, u), zS + R * std::cos(a)};
        }, vec3{1.0f, 0.0f, 1.0f});
        arcStrip(4, [&](float u, float a) {
            return vec3{lerp(x0 + R, x1 - R, u), y0 + R - R * std::sin(a), zS + R * std::cos(a)};
        }, vec3{0.0f, -1.0f, 1.0f});
        arcStrip(4, [&](float u, float a) {
            return vec3{lerp(x0 + R, x1 - R, u), y1 - R + R * std::sin(a), zS + R * std::cos(a)};
        }, vec3{0.0f, 1.0f, 1.0f});
        m.ball(vec3{x0 + R, y0 + R, zS}, vec3{R, R, R}, 6, 4);
        m.ball(vec3{x0 + R, y1 - R, zS}, vec3{R, R, R}, 6, 4);
        m.ball(vec3{x1 - R, y0 + R, zS}, vec3{R, R, R}, 6, 4);
        m.ball(vec3{x1 - R, y1 - R, zS}, vec3{R, R, R}, 6, 4);
        m.st = liner;
        m.bbox(vec3{x0 + 0.014f, y0 + 0.014f, -0.004f}, vec3{x1 - 0.014f, y1 - 0.014f, 0.006f});
    };

    auto drawHandle = [&](float xH, float yA, float yB) {
        float ym = (yA + yB) * 0.5f;
        m.st = darkIron;
        m.cyl(vec3{xH, yA, DT + 0.002f}, vec3{xH, yA, DT + 0.042f}, 0.014f, 0.012f, 6, true);
        m.cyl(vec3{xH, yB, DT + 0.002f}, vec3{xH, yB, DT + 0.042f}, 0.014f, 0.012f, 6, true);
        m.st = chrome;
        m.tube({vec3{xH, yA - 0.016f, DT + 0.038f}, vec3{xH, yA + 0.032f, DT + 0.056f},
                vec3{xH, ym, DT + 0.062f}, vec3{xH, yB - 0.032f, DT + 0.056f},
                vec3{xH, yB + 0.016f, DT + 0.038f}}, 0.010f, 6);
    };

    // Hinges on LEFT side (x = -HW): 2 intact for freezer door, 1 intact upper + 1 broken lower for main door
    m.st = steel;
    auto drawCabHinge = [&](float yh, bool broken) {
        m.box(vec3{-HW - 0.004f, yh, 0.258f}, vec3{0.004f, 0.022f, 0.032f});
        m.box(vec3{-HW + 0.008f, yh, 0.288f}, vec3{0.016f, 0.022f, 0.004f});
        if (broken) m.cyl(vec3{-HW, yh - 0.010f, 0.297f}, vec3{-HW - 0.006f, yh + 0.008f, 0.302f}, 0.008f, 0.007f, 6, true);
        else m.cyl(vec3{-HW, yh - 0.024f, 0.295f}, vec3{-HW, yh + 0.024f, 0.295f}, 0.009f, 0.009f, 6, true);
    };
    drawCabHinge(1.695f, false);
    drawCabHinge(1.290f, false);
    drawCabHinge(1.175f, false);
    drawCabHinge(0.095f, true);

    // 1) Small TOP freezer door (0.50 m tall: y in [1.245, 1.745]), slightly ajar 5 deg
    m.X = X0 * mTrans(vec3{-HW, 1.495f, 0.295f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, -0.09f));
    drawRoundedDoor(0.0f, 0.750f, -0.250f, 0.250f, false);
    drawHandle(0.688f, -0.155f, 0.145f);
    m.st = steel;
    m.box(vec3{0.024f, 0.200f, DT - 0.016f}, vec3{0.028f, 0.020f, 0.005f});
    m.box(vec3{0.024f, -0.205f, DT - 0.016f}, vec3{0.028f, 0.020f, 0.005f});
    rustSeam(vec3{0.04f, -0.246f, DT - 0.006f}, vec3{0.68f, -0.246f, DT - 0.006f}, 0.003f, 0.003f, false);
    m.st = rubber;
    m.bbox(vec3{0.026f, -0.224f, -0.015f}, vec3{0.046f, 0.224f, 0.0f});
    m.bbox(vec3{0.704f, -0.224f, -0.015f}, vec3{0.724f, 0.224f, 0.0f});
    m.bbox(vec3{0.026f, -0.224f, -0.015f}, vec3{0.724f, -0.204f, 0.0f});
    m.bbox(vec3{0.026f, 0.204f, -0.015f}, vec3{0.724f, 0.224f, 0.0f});
    m.X = X0;

    // 2) Big LOWER main door (1.15 m tall: y in [0.060, 1.210]): 25 deg open, sagging crooked on top hinge!
    m.X = X0 * mTrans(vec3{-HW, 1.175f, 0.295f})
             * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, -25.0f * PI / 180.0f))
             * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, -0.065f));
    drawRoundedDoor(0.0f, 0.750f, -1.115f, 0.035f, true);
    drawHandle(0.688f, -0.58f, -0.06f);
    m.st = steel;
    m.box(vec3{0.024f, 0.0f, DT - 0.016f}, vec3{0.028f, 0.022f, 0.005f});
    m.box(vec3{0.024f, -1.080f, DT - 0.016f}, vec3{0.028f, 0.022f, 0.005f});
    m.st = alu;
    m.box(vec3{0.375f, -0.085f, DT + 0.003f}, vec3{0.10f, 0.012f, 0.003f});
    rustSeam(vec3{0.04f, -1.111f, DT - 0.006f}, vec3{0.70f, -1.111f, DT - 0.006f}, 0.003f, 0.003f, true);
    rustSeam(vec3{0.745f, -1.04f, DT - 0.014f}, vec3{0.745f, -0.10f, DT - 0.014f}, 0.003f, 0.003f, false);

    m.st = rubber;
    m.bbox(vec3{0.026f, -0.92f, -0.015f}, vec3{0.046f, 0.012f, 0.0f});
    m.bbox(vec3{0.704f, -1.090f, -0.015f}, vec3{0.724f, 0.012f, 0.0f});
    m.bbox(vec3{0.026f, -0.008f, -0.015f}, vec3{0.724f, 0.012f, 0.0f});
    m.bbox(vec3{0.20f, -1.090f, -0.015f}, vec3{0.724f, -1.070f, 0.0f});
    m.tube({vec3{0.036f, -0.92f, -0.008f}, vec3{0.024f, -1.03f, -0.026f},
            vec3{0.055f, -1.095f, -0.034f}, vec3{0.20f, -1.080f, -0.008f}}, 0.009f, 5);

    // Door racks (Faecher) with 2 upright glass bottles in bottom rack
    const float DX0 = 0.125f, DX1 = 0.655f;
    auto drawDoorBin = [&](float yBot, float yTop, float depth, bool twoRails) {
        m.st = liner;
        m.bbox(vec3{DX0, yBot, -depth}, vec3{DX1, yBot + 0.012f, 0.0f});
        m.bbox(vec3{DX0, yBot, -depth}, vec3{DX0 + 0.012f, yTop, 0.0f});
        m.bbox(vec3{DX1 - 0.012f, yBot, -depth}, vec3{DX1, yTop, 0.0f});
        m.bbox(vec3{DX0, yBot, -depth}, vec3{DX1, yBot + 0.040f, -depth + 0.011f});
        m.st = chrome;
        m.cyl(vec3{DX0 + 0.008f, yTop - 0.022f, -depth + 0.006f},
              vec3{DX1 - 0.008f, yTop - 0.022f, -depth + 0.006f}, 0.0042f, 0.0042f, 5, false);
        if (twoRails)
            m.cyl(vec3{DX0 + 0.008f, yTop + 0.036f, -depth + 0.006f},
                  vec3{DX1 - 0.008f, yTop + 0.036f, -depth + 0.006f}, 0.0042f, 0.0042f, 5, false);
    };
    drawDoorBin(-0.260f, -0.175f, 0.092f, false);
    drawDoorBin(-0.610f, -0.520f, 0.098f, false);
    drawDoorBin(-0.985f, -0.875f, 0.110f, true);

    auto drawBottle = [&](vec3 base, float h, float rad, float tilt, auto gCol, auto lCol) {
        m.X = m.X * mTrans(base) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, tilt));
        float s = h / 0.255f;
        m.st = gCol;
        m.cyl(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0f, 0.008f * s, 0.0f}, rad * 0.85f, rad, 10, true);
        m.cyl(vec3{0.0f, 0.008f * s, 0.0f}, vec3{0.0f, 0.136f * s, 0.0f}, rad, rad, 10, false);
        m.cyl(vec3{0.0f, 0.136f * s, 0.0f}, vec3{0.0f, 0.178f * s, 0.0f}, rad, rad * 0.65f, 10, false);
        m.cyl(vec3{0.0f, 0.178f * s, 0.0f}, vec3{0.0f, 0.208f * s, 0.0f}, rad * 0.65f, rad * 0.40f, 10, false);
        m.cyl(vec3{0.0f, 0.208f * s, 0.0f}, vec3{0.0f, 0.246f * s, 0.0f}, rad * 0.40f, rad * 0.37f, 10, false);
        m.cyl(vec3{0.0f, 0.246f * s, 0.0f}, vec3{0.0f, 0.255f * s, 0.0f}, rad * 0.44f, rad * 0.42f, 10, true);
        m.st = lCol;
        m.cyl(vec3{0.0f, 0.048f * s, 0.0f}, vec3{0.0f, 0.112f * s, 0.0f}, rad * 1.02f, rad * 1.02f, 10, false);
        m.st = rust;
        m.cyl(vec3{0.0f, 0.253f * s, 0.0f}, vec3{0.0f, 0.261f * s, 0.0f}, rad * 0.42f, rad * 0.40f, 8, true);
    };
    const mat4 Xdoor = m.X;
    drawBottle(vec3{0.27f, -0.973f, -0.056f}, 0.255f, 0.036f, 0.0f, glassGreen, labelCol);
    m.X = Xdoor;
    drawBottle(vec3{0.48f, -0.973f, -0.056f}, 0.235f, 0.034f, -0.07f, glassAmber, labelAlt);
    m.X = X0;

    // Two spilled cans on floor near front right corner
    auto drawCan = [&](vec3 pos, float yaw, bool lying, bool dented, auto col) {
        mat4 T = X0 * mTrans(pos) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw));
        if (lying) T = T * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, PI * 0.5f)) * mTrans(vec3{0.0f, -0.059f, 0.0f});
        m.X = T;
        m.st = alu;
        m.cyl(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0f, 0.012f, 0.0f}, 0.026f, 0.033f, 10, true);
        m.st = col;
        if (dented) {
            m.cyl(vec3{0.0f, 0.012f, 0.0f}, vec3{0.004f, 0.058f, -0.002f}, 0.033f, 0.0285f, 10, false);
            m.cyl(vec3{0.004f, 0.058f, -0.002f}, vec3{0.0f, 0.102f, 0.0f}, 0.0285f, 0.033f, 10, false);
        } else {
            m.cyl(vec3{0.0f, 0.012f, 0.0f}, vec3{0.0f, 0.102f, 0.0f}, 0.033f, 0.033f, 10, false);
        }
        m.st = alu;
        m.cyl(vec3{0.0f, 0.102f, 0.0f}, vec3{0.0f, 0.114f, 0.0f}, 0.033f, 0.027f, 10, false);
        m.cyl(vec3{0.0f, 0.114f, 0.0f}, vec3{0.0f, 0.119f, 0.0f}, 0.0285f, 0.0285f, 10, true);
        m.st = chrome;
        m.box(vec3{0.006f, 0.120f, 0.0f}, vec3{0.010f, 0.0015f, 0.006f});
        m.X = X0;
    };
    drawCan(vec3{0.46f, 0.033f, 0.44f}, 0.55f, true, true, canRed);
    drawCan(vec3{0.56f, 0.0f, 0.34f}, 1.1f, false, false, canBlue);
}
static void dsBathWreck(MB &m, unsigned seed) {
  if (NightMesh::append<grid_placed_dsBathWreck>(m, uint32_t(seed))) return;
  const mat4 X0 = m.X;
  Rng r(seed);

  const Finish fEnam = S(0xe6e2d6, M_PLAIN, 0.45f, 0.f, 0.04f);
  const Finish fIron = S(0x23262a, M_METAL, 0.68f, 0.f, 0.54f);
  const Finish fIronChip = S(0x2f2520, M_METAL, 0.86f, 0.f, 0.44f);
  const Finish fRust = S(0x6e391f, M_METAL, 0.90f, 0.f, 0.22f);
  const Finish fRustLt = S(0x884926, M_PLAIN, 0.93f, 0.f, 0.06f);
  const Finish fClaw = S(0x292521, M_METAL, 0.64f, 0.f, 0.62f);
  const Finish fChrome = S(0xb2b7bc, M_METAL, 0.28f, 0.f, 0.90f);
  const Finish fBrass = S(0x8c7046, M_METAL, 0.52f, 0.f, 0.78f);
  const Finish fPatina = S(0x5d6e5a, M_METAL, 0.80f, 0.f, 0.28f);
  const Finish fDark = S(0x111214, M_PLAIN, 0.96f, 0.f, 0.f);
  const Finish fRubber = S(0x1c1c1e, M_RUBBER, 0.88f, 0.f, 0.02f);
  const Finish fMortar = S(0x9a948a, M_STONE, 0.93f, 0.f, 0.02f);
  const Finish fRockA = S(0x807970, M_ROCK, 0.95f, 0.f, 0.02f);
  const Finish fRockB = S(0xaba498, M_STONE, 0.91f, 0.f, 0.02f);
  const Finish fBrick = S(0x8c4b39, M_STONE, 0.92f, 0.f, 0.02f);
  const Finish fClay = S(0x9c7458, M_STONE, 0.90f, 0.f, 0.02f);
  const Finish fTile[3] = {
    S(0xdcd7cb, M_PLAIN, 0.45f, 0.f, 0.04f),
    S(0x8ea298, M_PLAIN, 0.47f, 0.f, 0.04f),
    S(0x798a92, M_PLAIN, 0.48f, 0.f, 0.04f)
  };
  const Finish fPipeOld = S(0x633b27, M_METAL, 0.82f, 0.f, 0.48f);

  auto spow = [](float x, float e) {
    return (x < 0.f ? -1.f : 1.f) * powf(fabsf(x), e);
  };
  auto smstep = [](float a, float b, float x) {
    float t = clampf((x - a) / (b - a), 0.f, 1.f);
    return t * t * (3.f - 2.f * t);
  };
  auto thWrap = [](float a) {
    while (a > PI) a -= TAU;
    while (a < -PI) a += TAU;
    return a;
  };
  auto quadOut = [&](vec3 a, vec3 b, vec3 c, vec3 d, vec3 nOut) {
    if (dot(cross(b - a, c - a), nOut) >= 0.f) m.quad(a, b, c, d);
    else m.quad(a, d, c, b);
  };
  auto floorY = [](float x) { return 0.156f - 0.015f * x; };
  auto rimCY = [&](float th) {
    float ct = cosf(th);
    float bl = smstep(0.f, 1.f, clampf((-ct + 0.15f) * 0.55f, 0.f, 1.f));
    return 0.506f + 0.056f * bl;
  };

  const int NU = 32;
  const int NK = 10;
  const int NP = 8;
  const float R_RIM = 0.030f;
  const float profR[NK] = {0.00f,0.38f,0.72f,0.84f,0.91f,0.955f,0.98f,0.992f,1.00f,1.00f};
  const float profH[NK] = {0.00f,0.002f,0.008f,0.042f,0.125f,0.26f,0.45f,0.68f,0.88f,1.00f};
  const float offR[NK]  = {0.00f,0.00f,0.00f,0.008f,0.015f,0.018f,0.019f,0.019f,0.019f,0.019f};
  const float offY[NK]  = {-0.022f,-0.022f,-0.022f,-0.020f,-0.015f,-0.009f,-0.004f,-0.002f,-0.001f,-0.016f};

  auto hOutDir = [&](float th) {
    auto bp = [&](float a) {
      float e = 2.f / 3.0f;
      return vec3{0.736f * spow(cosf(a), e), 0.f, 0.312f * spow(sinf(a), e)};
    };
    vec3 tg = bp(th + 0.012f) - bp(th - 0.012f);
    return norm(vec3{tg.z, 0.f, -tg.x});
  };
  auto tubPt = [&](float th, int k, bool outer) {
    float rf = profR[k], h = profH[k];
    float ct = cosf(th), st = sinf(th);
    float e = 2.f / (2.65f + 0.35f * h);
    float ex = spow(ct, e), ez = spow(st, e);
    float tEnd = smstep(-0.35f, 0.35f, ct);
    float rx = lerp(lerp(0.555f, 0.675f, tEnd), 0.736f, rf);
    float rz = lerp(0.242f, 0.312f, rf);
    float x = ex * rx, z = ez * rz;
    float y = lerp(floorY(x), rimCY(th), h);
    vec3 p{x, y, z};
    if (outer) {
      vec3 hn = hOutDir(th);
      p += hn * offR[k];
      p.y += offY[k];
    }
    return p;
  };

  std::vector<std::vector<vec3>> inG(NU, std::vector<vec3>(NK));
  std::vector<std::vector<vec3>> outG(NU, std::vector<vec3>(NK));
  for (int i = 0; i < NU; ++i) {
    float th = (float)i * TAU / (float)NU;
    for (int k = 0; k < NK; ++k) {
      inG[i][k] = tubPt(th, k, false);
      outG[i][k] = tubPt(th, k, true);
    }
  }

  // 1. Inner enamel shell and outer dark cast-iron shell
  m.st = fEnam;
  for (int i = 0; i < NU; ++i) {
    int in = (i + 1) % NU;
    float thm = ((float)i + 0.5f) * TAU / (float)NU;
    vec3 hn = hOutDir(thm);
    for (int k = 0; k < NK - 1; ++k) {
      vec3 nIn = (k < 2) ? vec3{0.f, 1.f, 0.f} : norm(vec3{-hn.x * 0.9f, (k < 5 ? 0.55f : 0.08f), -hn.z * 0.9f});
      quadOut(inG[i][k], inG[in][k], inG[in][k + 1], inG[i][k + 1], nIn);
    }
  }
  m.st = fIron;
  for (int i = 0; i < NU; ++i) {
    int in = (i + 1) % NU;
    float thm = ((float)i + 0.5f) * TAU / (float)NU;
    vec3 hn = hOutDir(thm);
    for (int k = 0; k < NK - 1; ++k) {
      vec3 nOut = (k < 2) ? vec3{0.f, -1.f, 0.f} : norm(vec3{hn.x * 0.9f, (k < 5 ? -0.55f : -0.08f), hn.z * 0.9f});
      quadOut(outG[i][k], outG[in][k], outG[in][k + 1], outG[i][k + 1], nOut);
    }
  }
  // Moulded iron beading under the rolled rim
  for (int i = 0; i < NU; ++i) {
    int in = (i + 1) % NU;
    vec3 hn = hOutDir(((float)i + 0.5f) * TAU / (float)NU);
    vec3 a = outG[i][NK - 1] + vec3{0.f, -0.014f, 0.f};
    vec3 b = outG[in][NK - 1] + vec3{0.f, -0.014f, 0.f};
    vec3 c = outG[in][NK - 1] + hOutDir((float)in * TAU / (float)NU) * 0.008f + vec3{0.f, -0.004f, 0.f};
    vec3 d = outG[i][NK - 1] + hOutDir((float)i * TAU / (float)NU) * 0.008f + vec3{0.f, -0.004f, 0.f};
    quadOut(a, b, c, d, norm(hn + vec3{0.f, -0.4f, 0.f}));
  }

  // 2. Rolled enamel rim with chipped front-head corner
  const float thChip = 2.48f;
  const float jagSeed = r.r(0.f, 10.f);
  auto chipDist = [&](float th, float phi) {
    float dth = thWrap(th - thChip) / 0.21f;
    float dph = (phi - 0.34f * PI) / (0.44f * PI);
    float jag = 0.14f * sinf(th * 43.f + jagSeed) + 0.08f * cosf(phi * 19.f + th * 17.f);
    return sqrtf(dth * dth + dph * dph) + jag;
  };
  auto rimPt = [&](float th, float phi, float off) {
    vec3 hn = hOutDir(th);
    vec3 c = tubPt(th, NK - 1, false) + hn * R_RIM;
    float rr = R_RIM + off;
    return c + hn * (cosf(phi) * rr) + vec3{0.f, sinf(phi) * rr, 0.f};
  };

  std::vector<std::vector<vec3>> rimG(NU, std::vector<vec3>(NP));
  std::vector<std::vector<float>> rimCD(NU, std::vector<float>(NP));
  for (int i = 0; i < NU; ++i) {
    float th = (float)i * TAU / (float)NU;
    for (int j = 0; j < NP; ++j) {
      float phi = lerp(PI, -0.84f * PI, (float)j / (float)(NP - 1));
      float cd = chipDist(th, phi);
      rimCD[i][j] = cd;
      float indent = (cd < 1.f) ? -0.0085f * clampf((1.f - cd) * 3.0f, 0.f, 1.f) : 0.f;
      rimG[i][j] = rimPt(th, phi, indent);
    }
  }
  m.st = fEnam;
  for (int i = 0; i < NU; ++i) {
    int in = (i + 1) % NU;
    float thm = ((float)i + 0.5f) * TAU / (float)NU;
    vec3 hn = hOutDir(thm);
    for (int j = 0; j < NP - 1; ++j) {
      float pm = lerp(PI, -0.84f * PI, ((float)j + 0.5f) / (float)(NP - 1));
      vec3 n = hn * cosf(pm) + vec3{0.f, sinf(pm), 0.f};
      quadOut(rimG[i][j], rimG[in][j], rimG[in][j + 1], rimG[i][j + 1], n);
    }
  }
  // Exposed cast-iron chip core & rust halo on chipped corner
  const int CI = 6, CJ = 5;
  for (int i = 0; i < CI; ++i) {
    for (int j = 0; j < CJ; ++j) {
      float t0 = thChip - 0.24f + 0.48f * (float)i / (float)CI;
      float t1 = thChip - 0.24f + 0.48f * (float)(i + 1) / (float)CI;
      float p0 = lerp(0.84f * PI, -0.18f * PI, (float)j / (float)CJ);
      float p1 = lerp(0.84f * PI, -0.18f * PI, (float)(j + 1) / (float)CJ);
      float cdm = chipDist((t0 + t1) * 0.5f, (p0 + p1) * 0.5f);
      if (cdm > 1.08f) continue;
      m.st = (cdm < 0.78f) ? fIronChip : fRust;
      float lift = (cdm < 0.78f) ? -0.0052f : 0.0014f;
      vec3 n = hOutDir((t0 + t1) * 0.5f) * cosf((p0 + p1) * 0.5f) + vec3{0.f, sinf((p0 + p1) * 0.5f), 0.f};
      quadOut(rimPt(t0, p0, lift), rimPt(t1, p0, lift), rimPt(t1, p1, lift), rimPt(t0, p1, lift), n);
    }
  }
  // Hairline cracks radiating from chipped corner
  m.st = fRustLt;
  m.tube({rimPt(thChip - 0.16f, 0.76f * PI, 0.0015f), rimPt(thChip - 0.24f, 0.90f * PI, 0.0015f),
          tubPt(thChip - 0.28f, 8, false) + hOutDir(thChip - 0.28f) * (-0.0015f)}, 0.0018f, 4);
  m.tube({rimPt(thChip + 0.14f, 0.02f * PI, 0.0015f), rimPt(thChip + 0.23f, -0.22f * PI, 0.0015f),
          tubPt(thChip + 0.26f, 8, true) + hOutDir(thChip + 0.26f) * 0.0015f}, 0.0016f, 4);

  // Subtle rust patches under the rim near the feet mounts and belly
  const float rustTh[4] = {0.62f, -0.62f, PI - 0.62f, -(PI - 0.62f)};
  m.st = fRust;
  for (int i = 0; i < 4; ++i) {
    float a = rustTh[i] + r.r(-0.08f, 0.08f);
    vec3 pA = tubPt(a, 5, true) + hOutDir(a) * 0.002f;
    m.ball(pA, vec3{0.020f, 0.024f, 0.012f}, 6, 3);
  }

  // 3. Four ornate cast-iron lion claw feet anchored to tub shell
  for (int i = 0; i < 4; ++i) {
    float th = rustTh[i];
    vec3 hn = hOutDir(th);
    vec3 tg = norm(vec3{-hn.z, 0.f, hn.x});
    vec3 pUp = tubPt(th, 5, true);
    vec3 pMid = tubPt(th, 4, true);
    vec3 pLow = tubPt(th, 3, true);
    vec3 pBall{pMid.x + hn.x * 0.072f, 0.025f, pMid.z + hn.z * 0.072f};
    vec3 pAnk{pBall.x, 0.056f, pBall.z};

    m.st = fClaw;
    // Upper scroll mounting lug hugging tub belly
    m.tube({pUp + tg * 0.028f, pMid + tg * 0.024f + hn * 0.006f, pLow + tg * 0.018f + hn * 0.004f}, 0.010f, 5);
    m.tube({pUp - tg * 0.028f, pMid - tg * 0.024f + hn * 0.006f, pLow - tg * 0.018f + hn * 0.004f}, 0.010f, 5);
    m.X = X0 * mTrans(pUp + hn * 0.003f) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, atan2f(-hn.z, hn.x)));
    m.box(vec3{0.f, 0.f, 0.f}, vec3{0.012f, 0.024f, 0.030f});
    m.cyl(vec3{0.006f, 0.010f, 0.020f}, vec3{0.018f, 0.010f, 0.020f}, 0.006f, 0.006f, 6, true);
    m.cyl(vec3{0.006f, 0.010f, -0.020f}, vec3{0.018f, 0.010f, -0.020f}, 0.006f, 0.006f, 6, true);
    m.X = X0;

    // Curved cabriole leg from tub mount down to claw ankle
    vec3 l0 = pUp + hn * 0.008f;
    vec3 l1 = pMid + hn * 0.046f + vec3{0.f, -0.004f, 0.f};
    vec3 l2 = lerp(l1, pAnk, 0.42f) + hn * 0.028f;
    vec3 l3 = lerp(l1, pAnk, 0.78f) + hn * 0.010f;
    m.cyl(l0, l1, 0.021f, 0.024f, 6, false);
    m.cyl(l1, l2, 0.024f, 0.019f, 6, false);
    m.cyl(l2, l3, 0.019f, 0.015f, 6, false);
    m.cyl(l3, pAnk, 0.015f, 0.018f, 6, false);
    // Knee cuff ring
    m.cyl(pAnk + vec3{0.f, 0.006f, 0.f}, pAnk + vec3{0.f, -0.008f, 0.f}, 0.022f, 0.020f, 7, true);
    // Gripped ball resting on Y = 0
    m.ball(pBall, vec3{0.025f, 0.025f, 0.025f}, 7, 4);
    // 4 sculpted lion claws gripping the ball down to Y = 0
    const float clawAng[4] = {-0.88f, -0.30f, 0.30f, 0.88f};
    for (int c = 0; c < 4; ++c) {
      float ca = clawAng[c];
      vec3 cd = norm(hn * cosf(ca) + tg * sinf(ca));
      vec3 c0 = pAnk + cd * 0.013f + vec3{0.f, -0.004f, 0.f};
      vec3 c1 = pBall + cd * 0.029f + vec3{0.f, 0.008f, 0.f};
      vec3 c2 = vec3{pBall.x + cd.x * 0.036f, 0.006f, pBall.z + cd.z * 0.036f};
      m.cyl(c0, c1, 0.0075f, 0.0065f, 5, false);
      m.cyl(c1, c2, 0.0065f, 0.0055f, 5, true);
    }
  }

  // 4. Drain, overflow plate, rubber stopper and drooping chain
  const float xDr = 0.51f;
  const float yDr = floorY(xDr);
  m.st = fChrome;
  m.cyl(vec3{xDr, yDr - 0.002f, 0.f}, vec3{xDr, yDr + 0.004f, 0.f}, 0.036f, 0.034f, 10, true);
  m.st = fDark;
  m.cyl(vec3{xDr, yDr + 0.002f, 0.f}, vec3{xDr, yDr + 0.0046f, 0.f}, 0.022f, 0.022f, 10, true);
  m.st = fChrome;
  m.box(vec3{xDr, yDr + 0.0048f, 0.f}, vec3{0.022f, 0.0018f, 0.0022f});
  m.box(vec3{xDr, yDr + 0.0048f, 0.f}, vec3{0.0022f, 0.0018f, 0.022f});

  // Overflow plate on inner foot end wall
  vec3 pOv = tubPt(0.f, 7, false);
  m.st = fChrome;
  m.cyl(pOv + vec3{0.003f, 0.f, 0.f}, pOv + vec3{-0.008f, 0.f, 0.f}, 0.034f, 0.030f, 10, true);
  m.st = fDark;
  m.box(pOv + vec3{-0.009f, -0.014f, 0.f}, vec3{0.002f, 0.005f, 0.014f});
  m.st = fBrass;
  m.cyl(pOv + vec3{-0.008f, 0.004f, 0.f}, pOv + vec3{-0.014f, 0.004f, 0.f}, 0.004f, 0.004f, 6, true);
  vec3 pRingTop = pOv + vec3{-0.016f, -0.004f, 0.f};
  m.st = fChrome;
  m.tube({pRingTop + vec3{0.f, 0.008f, 0.f}, pRingTop + vec3{-0.008f, 0.002f, 0.f},
          pRingTop + vec3{0.f, -0.009f, 0.f}, pRingTop + vec3{0.006f, 0.f, 0.f}}, 0.0020f, 5);

  // Rubber stopper resting tilted next to the drain
  vec3 pStop{0.438f, floorY(0.438f) + 0.010f, 0.072f};
  m.X = X0 * mTrans(pStop) * mQuat(qaxis(norm(vec3{0.4f, 0.f, 1.f}), 0.19f));
  m.st = fRubber;
  m.cyl(vec3{0.f, -0.009f, 0.f}, vec3{0.f, 0.010f, 0.f}, 0.020f, 0.024f, 10, true);
  m.st = fChrome;
  m.cyl(vec3{0.f, 0.009f, 0.f}, vec3{0.f, 0.013f, 0.f}, 0.009f, 0.009f, 8, true);
  m.tube({vec3{0.f, 0.013f, -0.005f}, vec3{0.f, 0.021f, 0.f}, vec3{0.f, 0.013f, 0.005f}}, 0.002f, 4);
  m.X = X0;

  // Chain from overflow ring down wall and across floor into stopper ring
  vec3 pRingBot = pStop + vec3{-0.002f, 0.019f, 0.f};
  std::vector<vec3> ch = {
    pRingTop + vec3{0.f, -0.008f, 0.f},
    vec3{0.710f, 0.340f, 0.010f},
    vec3{0.702f, 0.285f, 0.018f},
    vec3{0.686f, 0.232f, 0.026f},
    vec3{0.654f, 0.188f, 0.036f},
    vec3{0.612f, floorY(0.612f) + 0.005f, 0.048f},
    vec3{0.562f, floorY(0.562f) + 0.004f, 0.068f},
    vec3{0.512f, floorY(0.512f) + 0.004f, 0.082f},
    vec3{0.468f, floorY(0.468f) + 0.006f, 0.079f},
    pRingBot
  };
  m.st = fChrome;
  m.tube(ch, 0.0018f, 4);
  for (int i = 1; i < (int)ch.size() - 1; ++i) {
    vec3 d = norm(ch[i + 1] - ch[i - 1]);
    m.cyl(ch[i] - d * 0.004f, ch[i] + d * 0.004f, 0.0036f, 0.0036f, 5, false);
  }

  // 5. Wall-mounted bridge faucet with snapped spout and broken supply pipes
  vec3 pFW = tubPt(0.f, 8, false);
  const float yF = pFW.y;
  const float xBridge = 0.665f;
  const float xWallIn = pFW.x;
  const float xWallOut = tubPt(0.f, 8, true).x;
  const float zV = 0.068f;

  // Mixer bridge & mounting shanks through foot end wall
  m.st = fChrome;
  m.cyl(vec3{xBridge, yF, -zV}, vec3{xBridge, yF, zV}, 0.011f, 0.011f, 8, true);
  m.cyl(vec3{xBridge, yF, 0.f}, vec3{xBridge - 0.022f, yF, 0.f}, 0.016f, 0.014f, 8, true);
  for (int sgn = -1; sgn <= 1; sgn += 2) {
    float zv = (float)sgn * zV;
    m.st = fChrome;
    m.cyl(vec3{xBridge, yF, zv}, vec3{xWallOut + 0.012f, yF, zv}, 0.010f, 0.010f, 7, true);
    m.cyl(vec3{xWallIn - 0.010f, yF, zv}, vec3{xWallIn + 0.004f, yF, zv}, 0.021f, 0.024f, 8, true);
    m.st = fBrass;
    m.cyl(vec3{xWallOut - 0.002f, yF, zv}, vec3{xWallOut + 0.014f, yF, zv}, 0.018f, 0.018f, 6, true);
  }

  // Left valve handle (tilted cross handle) & right handle (one arm snapped off)
  m.X = X0 * mTrans(vec3{xBridge, yF, -zV}) * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, 0.08f));
  m.st = fChrome;
  m.cyl(vec3{0.f, 0.f, 0.f}, vec3{0.f, 0.090f, 0.f}, 0.012f, 0.009f, 7, true);
  m.st = fBrass;
  m.cyl(vec3{0.f, 0.036f, 0.f}, vec3{0.f, 0.052f, 0.f}, 0.015f, 0.015f, 6, true);
  m.st = fChrome;
  m.cyl(vec3{-0.030f, 0.088f, 0.f}, vec3{0.030f, 0.088f, 0.f}, 0.0055f, 0.0055f, 6, true);
  m.cyl(vec3{0.f, 0.088f, -0.028f}, vec3{0.f, 0.088f, 0.028f}, 0.0055f, 0.0055f, 6, true);
  m.X = X0;

  m.X = X0 * mTrans(vec3{xBridge, yF, zV}) * mQuat(qaxis(vec3{0.f, 0.f, 1.f}, -0.14f));
  m.st = fChrome;
  m.cyl(vec3{0.f, 0.f, 0.f}, vec3{0.f, 0.086f, 0.f}, 0.012f, 0.009f, 7, true);
  m.st = fPatina;
  m.cyl(vec3{0.f, 0.036f, 0.f}, vec3{0.f, 0.052f, 0.f}, 0.015f, 0.015f, 6, true);
  m.st = fChrome;
  m.cyl(vec3{-0.010f, 0.084f, 0.f}, vec3{0.028f, 0.084f, 0.f}, 0.0055f, 0.0055f, 6, true);
  m.cyl(vec3{0.f, 0.084f, -0.026f}, vec3{0.f, 0.084f, 0.026f}, 0.0055f, 0.0055f, 6, true);
  m.X = X0;

  // Snapped central faucet spout with hollow dark bore & jagged rim
  m.st = fChrome;
  vec3 spEnd{xBridge - 0.092f, yF - 0.034f, 0.003f};
  m.tube({vec3{xBridge - 0.016f, yF, 0.f}, vec3{xBridge - 0.052f, yF + 0.004f, 0.f},
          vec3{xBridge - 0.078f, yF - 0.012f, 0.001f}, spEnd}, 0.0105f, 8);
  m.st = fDark;
  m.cyl(spEnd + vec3{0.006f, 0.003f, 0.f}, spEnd + vec3{-0.002f, -0.002f, 0.f}, 0.007f, 0.007f, 6, true);
  m.st = fRust;
  for (int i = 0; i < 3; ++i) {
    float a = (float)i * 2.1f;
    m.cyl(spEnd + vec3{0.f, sinf(a) * 0.008f, cosf(a) * 0.008f},
          spEnd + vec3{-0.008f, sinf(a) * 0.007f, cosf(a) * 0.007f}, 0.0035f, 0.0012f, 4, true);
  }

  // Outer broken supply pipes behind foot end (left bent down, right snapped up)
  vec3 pL0{xWallOut + 0.012f, yF, -zV};
  vec3 pL1{xWallOut + 0.024f, yF - 0.020f, -zV - 0.006f};
  vec3 pL2{xWallOut + 0.028f, yF - 0.140f, -zV - 0.016f};
  vec3 pL3{xWallOut + 0.032f, yF - 0.228f, -zV - 0.024f};
  m.st = fPipeOld;
  m.tube({pL0, pL1, pL2, pL3}, 0.0095f, 7);
  m.st = fDark;
  m.cyl(pL3 + vec3{0.f, 0.004f, 0.f}, pL3 + vec3{0.f, -0.002f, 0.f}, 0.0065f, 0.0065f, 6, true);

  vec3 pR0{xWallOut + 0.012f, yF, zV};
  vec3 pR1{xWallOut + 0.025f, yF + 0.028f, zV + 0.003f};
  vec3 pR2{xWallOut + 0.028f, yF + 0.104f, zV + 0.005f};
  m.st = fBrass;
  m.tube({pR0, pR1, pR2}, 0.0095f, 7);
  m.st = fDark;
  m.cyl(pR2 + vec3{0.f, -0.004f, 0.f}, pR2 + vec3{0.f, 0.002f, 0.f}, 0.0065f, 0.0065f, 6, true);

  // 6. Rubble mound, concrete chunks, broken brick, tile shards & fallen pipe
  const float mx = -0.08f, mz = -0.02f, mrx = 0.29f, mrz = 0.145f;
  auto moundH = [&](float x, float z) {
    float dx = (x - mx) / mrx, dz = (z - mz) / mrz;
    float d2 = dx * dx + dz * dz;
    if (d2 >= 1.f) return 0.f;
    float w = 1.f - d2;
    float bump = 0.85f + 0.15f * sinf(x * 19.f + jagSeed) * cosf(z * 23.f);
    return 0.068f * w * w * bump;
  };
  m.st = fMortar;
  const int MR = 10, MS = 3;
  for (int i = 0; i < MR; ++i) {
    float a0 = (float)i * TAU / (float)MR;
    float a1 = (float)(i + 1) * TAU / (float)MR;
    for (int s = 0; s < MS; ++s) {
      float f0 = (float)s / (float)MS;
      float f1 = (float)(s + 1) / (float)MS;
      auto mp = [&](float a, float f) {
        float x = mx + cosf(a) * mrx * f;
        float z = mz + sinf(a) * mrz * f;
        float y = floorY(x) + moundH(x, z) - (f > 0.9f ? 0.004f : 0.f);
        return vec3{x, y, z};
      };
      quadOut(mp(a0, f0), mp(a1, f0), mp(a1, f1), mp(a0, f1), vec3{0.f, 1.f, 0.f});
    }
  }

  // Irregular plaster/concrete rubble chunks embedded into mound/floor
  for (int i = 0; i < 8; ++i) {
    float ang = (float)i * 0.78f + r.r(-0.25f, 0.25f);
    float rad = r.r(0.08f, 0.90f);
    float x = mx + cosf(ang) * mrx * rad;
    float z = mz + sinf(ang) * mrz * rad;
    float sx = r.r(0.022f, 0.048f), sy = r.r(0.016f, 0.032f), sz = r.r(0.020f, 0.042f);
    float y = floorY(x) + moundH(x, z) + sy * 0.35f;
    m.st = (i % 3 == 0) ? fRockA : ((i % 3 == 1) ? fRockB : fMortar);
    m.X = X0 * mTrans(vec3{x, y, z}) * mQuat(qaxis(r.dir(), r.r(0.f, TAU)));
    m.ball(vec3{0.f, 0.f, 0.f}, vec3{sx, sy, sz}, 6, 3);
  }
  m.X = X0;

  // Broken red-clay brick fragment resting in rubble
  float bx = -0.17f, bz = 0.035f;
  m.st = fBrick;
  m.X = X0 * mTrans(vec3{bx, floorY(bx) + moundH(bx, bz) + 0.020f, bz})
           * mQuat(qaxis(norm(vec3{0.2f, 1.f, 0.15f}), 0.65f));
  m.box(vec3{0.f, 0.f, 0.f}, vec3{0.056f, 0.026f, 0.036f});
  m.X = X0;

  // Shattered glazed ceramic tile shards with terracotta backing/edges
  for (int i = 0; i < 11; ++i) {
    float x, z, tilt;
    if (i < 7) {
      float a = r.r(0.f, TAU), d = r.r(0.15f, 0.92f);
      x = mx + cosf(a) * mrx * d;
      z = mz + sinf(a) * mrz * d;
      tilt = r.r(-0.38f, 0.38f);
    } else {
      x = r.r(0.18f, 0.36f);
      z = r.r(-0.14f, 0.11f);
      tilt = r.r(-0.08f, 0.08f);
    }
    float y = floorY(x) + moundH(x, z) + 0.004f;
    float w = r.r(0.022f, 0.046f), l = r.r(0.024f, 0.050f), thk = 0.0036f;
    m.X = X0 * mTrans(vec3{x, y, z}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, r.r(0.f, TAU)))
             * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, tilt));
    vec3 v0{-w, 0.f, -l * 0.7f}, v1{w * 0.85f, 0.f, -l}, v2{w, 0.f, l * 0.65f}, v3{-w * 0.5f, 0.f, l};
    vec3 up{0.f, thk * 2.f, 0.f};
    m.st = fTile[i % 3];
    quadOut(v0 + up, v1 + up, v2 + up, v3 + up, vec3{0.f, 1.f, 0.f});
    m.st = fClay;
    quadOut(v0, v3, v2, v1, vec3{0.f, -1.f, 0.f});
    quadOut(v0, v1, v1 + up, v0 + up, vec3{0.f, 0.f, -1.f});
    quadOut(v1, v2, v2 + up, v1 + up, vec3{1.f, 0.f, 0.f});
    quadOut(v2, v3, v3 + up, v2 + up, vec3{0.f, 0.f, 1.f});
    quadOut(v3, v0, v0 + up, v3 + up, vec3{-1.f, 0.f, 0.f});
  }
  m.X = X0;

  // Fallen snapped section of rusty pipe lying on the rubble edge
  m.st = fPipeOld;
  vec3 fp0{0.08f, floorY(0.08f) + moundH(0.08f, -0.05f) + 0.011f, -0.05f};
  vec3 fp1{0.17f, floorY(0.17f) + moundH(0.17f, -0.01f) + 0.011f, -0.01f};
  vec3 fp2{0.25f, floorY(0.25f) + 0.010f, 0.04f};
  m.tube({fp0, fp1, fp2}, 0.0095f, 6);
  m.st = fDark;
  m.cyl(fp0 + vec3{0.004f, 0.f, 0.f}, fp0 - vec3{0.002f, 0.f, 0.f}, 0.0065f, 0.0065f, 5, true);
  m.cyl(fp2 - vec3{0.004f, 0.f, 0.f}, fp2 + vec3{0.002f, 0.f, 0.f}, 0.0065f, 0.0065f, 5, true);

  // Small fallen enamel chips on the floor under the chipped corner
  m.st = fEnam;
  for (int i = 0; i < 4; ++i) {
    float cx = -0.58f + r.r(-0.07f, 0.07f);
    float cz = 0.28f + r.r(-0.06f, 0.06f);
    m.X = X0 * mTrans(vec3{cx, 0.003f, cz}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, r.r(0.f, TAU)));
    m.box(vec3{0.f, 0.f, 0.f}, vec3{r.r(0.008f, 0.018f), 0.003f, r.r(0.006f, 0.014f)});
  }
  m.X = X0;
}
static void dsStairsBroken(MB &m, unsigned seed) {
  if (NightMesh::append<grid_placed_dsStairsBroken>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);

    auto qOut = [&](vec3 a, vec3 b, vec3 c, vec3 d, vec3 nHint) {
        if (dot(cross(b - a, c - a), nHint) >= 0.0f) m.quad(a, b, c, d);
        else m.quad(a, d, c, b);
    };
    auto tintHex = [&](unsigned col, float k) -> unsigned {
        auto ch = [&](int s) -> unsigned {
            float v = float((col >> s) & 255u) * k;
            return unsigned(clampf(v, 0.0f, 255.0f));
        };
        return (ch(16) << 16) | (ch(8) << 8) | ch(0);
    };
    auto obox = [&](vec3 a, vec3 b, vec3 sideDir, float hw, float hh) {
        vec3 d = b - a;
        float L = len(d);
        if (L < 1e-5f) return;
        vec3 ax = d / L;
        vec3 s = norm(sideDir - ax * dot(sideDir, ax));
        if (len(s) < 1e-4f) s = norm(cross(ax, vec3{0, 1, 0}));
        vec3 u = norm(cross(s, ax));
        vec3 p[8];
        for (int i = 0; i < 2; ++i) {
            vec3 c = (i == 0) ? a : b;
            p[i * 4 + 0] = c - s * hw - u * hh;
            p[i * 4 + 1] = c + s * hw - u * hh;
            p[i * 4 + 2] = c + s * hw + u * hh;
            p[i * 4 + 3] = c - s * hw + u * hh;
        }
        qOut(p[0], p[1], p[5], p[4], u * -1.0f);
        qOut(p[3], p[7], p[6], p[2], u);
        qOut(p[1], p[2], p[6], p[5], s);
        qOut(p[0], p[4], p[7], p[3], s * -1.0f);
        qOut(p[0], p[3], p[2], p[1], ax * -1.0f);
        qOut(p[4], p[5], p[6], p[7], ax);
    };
    auto splinter = [&](vec3 root, vec3 dir, vec3 side, vec3 up, float length, float w0, float h0, float bendY, bool twoSeg) {
        vec3 d = norm(dir);
        vec3 s = norm(side - d * dot(side, d));
        vec3 u = norm(cross(s, d));
        vec3 r0 = root - d * 0.012f;
        vec3 b0 = r0 - s * (w0 * 0.5f) - u * (h0 * 0.5f);
        vec3 b1 = r0 + s * (w0 * 0.5f) - u * (h0 * 0.5f);
        vec3 b2 = r0 + s * (w0 * 0.5f) + u * (h0 * 0.5f);
        vec3 b3 = r0 - s * (w0 * 0.5f) + u * (h0 * 0.5f);
        vec3 tip = root + d * length + up * bendY;
        if (!twoSeg) {
            vec3 t0 = tip - s * (w0 * 0.08f);
            vec3 t1 = tip + s * (w0 * 0.08f);
            qOut(b0, b1, t1, t0, u * -1.0f);
            qOut(b3, t0, t1, b2, u);
            qOut(b1, b2, t1, t1, s);
            qOut(b0, t0, b3, b3, s * -1.0f);
            qOut(b0, b3, b2, b1, d * -1.0f);
        } else {
            vec3 mid = root + d * (length * 0.52f) + up * (bendY * 0.30f);
            float wm = w0 * 0.52f, hm = h0 * 0.55f;
            vec3 m0 = mid - s * (wm * 0.5f) - u * (hm * 0.5f);
            vec3 m1 = mid + s * (wm * 0.5f) - u * (hm * 0.5f);
            vec3 m2 = mid + s * (wm * 0.5f) + u * (hm * 0.5f);
            vec3 m3 = mid - s * (wm * 0.5f) + u * (hm * 0.5f);
            qOut(b0, b1, m1, m0, u * -1.0f);
            qOut(b3, m3, m2, b2, u);
            qOut(b1, b2, m2, m1, s);
            qOut(b0, m0, m3, b3, s * -1.0f);
            vec3 t0 = tip - s * (w0 * 0.07f);
            vec3 t1 = tip + s * (w0 * 0.07f);
            qOut(m0, m1, t1, t0, u * -1.0f);
            qOut(m3, t0, t1, m2, u);
            qOut(m1, m2, t1, t1, s);
            qOut(m0, t0, m3, m3, s * -1.0f);
            qOut(b0, b3, b2, b1, d * -1.0f);
        }
    };
    auto latheRing = [&](vec3 c, float y0, float y1, float r0, float r1, int segs) {
        if (std::abs(y1 - y0) < 1e-4f) return;
        m.cyl({c.x, y0, c.z}, {c.x, y1, c.z}, r0, r1, segs, false);
    };

    const int nSteps = 6;
    const float H = 1.30f;
    const float rh = H / float(nSteps);
    const float rg = 0.252f;
    const float mSlope = rh / rg;
    const float rx0 = 0.740f;
    const float tt = 0.036f;
    const float rt = 0.020f;
    const float nose = 0.026f;
    const float zInner = 0.430f;
    const float sw = 0.048f;
    const float zStr = zInner + sw * 0.5f; // 0.454
    const float zEmbed = zInner + 0.018f;  // 0.448

    auto yLine = [&](float x) { return (rx0 - x) * mSlope; };
    auto yStrTop = [&](float x) { return clampf(yLine(x) + rh + 0.056f, 0.273f, H); };
    auto yStrBot = [&](float x) { return clampf(yLine(x) - 0.110f, 0.0f, 1.140f); };
    auto yRail = [&](float x) { return yStrTop(x) + 0.780f; };

    const unsigned cStringer = 0x4E3523;
    const unsigned cTrim     = 0x412C1C;
    const unsigned cTread    = 0x62432B;
    const unsigned cRiser    = 0x47301F;
    const unsigned cRail     = 0x563520;
    const unsigned cBal      = 0x5D3B24;
    const unsigned cNewel    = 0x4B2F1D;
    const unsigned cSplintA  = 0xB68D5B;
    const unsigned cSplintB  = 0x906B40;
    const unsigned cSocket   = 0x1E140E;
    const unsigned cIron     = 0x3A3632;
    const unsigned cRust     = 0x5D3623;
    const unsigned cPeg      = 0x352214;

    // 1. Zwei Wangen (geschlossene Seitenwangen mit Deckleiste und Zierprofil)
    const float xs[5] = { 0.768f, 0.612f, -0.455f, -0.714f, -0.775f };
    for (int side = -1; side <= 1; side += 2) {
        float sf = float(side);
        float z0 = sf * zInner;
        float z1 = sf * (zInner + sw);
        float zMin = std::min(z0, z1), zMax = std::max(z0, z1);
        m.st = S(tintHex(cStringer, r.r(0.96f, 1.04f)), M_WOOD, 0.82f);
        for (int i = 0; i < 4; ++i) {
            float xa = xs[i], xb = xs[i + 1];
            float yaB = yStrBot(xa), yaT = yStrTop(xa);
            float ybB = yStrBot(xb), ybT = yStrTop(xb);
            qOut({xa, yaB, zMax}, {xb, ybB, zMax}, {xb, ybT, zMax}, {xa, yaT, zMax}, {0, 0, 1});
            qOut({xa, yaB, zMin}, {xb, ybB, zMin}, {xb, ybT, zMin}, {xa, yaT, zMin}, {0, 0, -1});
            qOut({xa, yaT, zMin}, {xa, yaT, zMax}, {xb, ybT, zMax}, {xb, ybT, zMin}, {0, 1, 0});
            qOut({xa, yaB, zMin}, {xa, yaB, zMax}, {xb, ybB, zMax}, {xb, ybB, zMin}, {0, -1, 0});
        }
        qOut({xs[0], yStrBot(xs[0]), zMin}, {xs[0], yStrTop(xs[0]), zMin},
             {xs[0], yStrTop(xs[0]), zMax}, {xs[0], yStrBot(xs[0]), zMax}, {1, 0, 0});
        qOut({xs[4], yStrBot(xs[4]), zMin}, {xs[4], yStrTop(xs[4]), zMin},
             {xs[4], yStrTop(xs[4]), zMax}, {xs[4], yStrBot(xs[4]), zMax}, {-1, 0, 0});

        // Deckleiste & unteres Schattenprofil
        m.st = S(tintHex(cTrim, r.r(0.95f, 1.05f)), M_WOOD, 0.79f);
        for (int i = 0; i < 4; ++i) {
            vec3 a = {xs[i], yStrTop(xs[i]) + 0.005f, sf * zStr};
            vec3 b = {xs[i + 1], yStrTop(xs[i + 1]) + 0.005f, sf * zStr};
            obox(a, b, {0, 0, 1}, sw * 0.5f + 0.008f, 0.010f);
            vec3 la = {xs[i], yStrBot(xs[i]) + 0.022f, sf * (zInner + sw + 0.003f)};
            vec3 lb = {xs[i + 1], yStrBot(xs[i + 1]) + 0.022f, sf * (zInner + sw + 0.003f)};
            obox(la, lb, {0, 0, 1}, 0.005f, 0.014f);
        }
        // Kleine Holzduebel an den Wangen-Aussenseiten (Stufen-Zapfen)
        m.st = S(cPeg, M_WOOD, 0.85f);
        float zOutFace = sf * (zInner + sw);
        for (int s = 0; s < nSteps; ++s) {
            float sx = rx0 - float(s) * rg - 0.110f;
            float sy = float(s + 1) * rh - tt * 0.5f;
            m.cyl({sx - 0.04f, sy, zOutFace - sf * 0.002f}, {sx - 0.04f, sy, zOutFace + sf * 0.005f}, 0.006f, 0.0055f, 6, true);
            m.cyl({sx + 0.04f, sy, zOutFace - sf * 0.002f}, {sx + 0.04f, sy, zOutFace + sf * 0.005f}, 0.006f, 0.0055f, 6, true);
        }
    }

    // 2. Hinteres Traggestell (damit die untere Treppenhaelfte stabil auf Y=0 steht)
    const float xPost = -0.739f;
    m.st = S(cStringer, M_WOOD, 0.82f);
    // Linker Stuetzpfosten (-Z) bis Unterkante obere Wange
    m.bbox({xPost - 0.036f, 0.0f, -zStr - 0.036f}, {xPost + 0.036f, H, -zStr + 0.036f});
    m.st = S(cTrim, M_WOOD, 0.80f);
    m.bbox({xPost - 0.042f, 0.0f, -zStr - 0.042f}, {xPost + 0.042f, 0.110f, -zStr + 0.042f});
    m.bbox({xPost - 0.041f, H - 0.025f, -zStr - 0.041f}, {xPost + 0.041f, H + 0.005f, -zStr + 0.041f});
    // Oberer Auflagerbalken (direkt unter Stufe 5) und unterer Querriegel
    m.st = S(tintHex(cStringer, 0.94f), M_WOOD, 0.84f);
    m.bbox({-0.768f, 1.140f, -zInner}, {-0.706f, H - tt + 0.002f, zInner});
    m.bbox({-0.762f, 0.125f, -zInner}, {-0.716f, 0.195f, zInner});
    // Zwei diagonale Kopfbänder gegen Kippen
    for (int side = -1; side <= 1; side += 2) {
        float sz = float(side) * zStr;
        obox({-0.712f, 0.640f, sz}, {-0.410f, yStrBot(-0.410f) + 0.015f, sz}, {0, 0, 1}, 0.022f, 0.026f);
    }
    // Geschmiedete Eisenwinkel & Bolzen (Fussplatte & Auflager)
    for (int side = -1; side <= 1; side += 2) {
        float sf = float(side);
        m.st = S(cIron, M_METAL, 0.64f, 0.0f, 0.78f);
        m.bbox({0.625f, 0.0f, sf * (zInner - 0.006f) - 0.004f}, {0.725f, 0.072f, sf * (zInner - 0.006f) + 0.004f});
        m.bbox({0.625f, 0.0f, sf * (zInner - 0.048f)}, {0.725f, 0.008f, sf * zInner});
        m.st = S(cRust, M_METAL, 0.86f, 0.0f, 0.35f);
        for (int b = 0; b < 2; ++b) {
            float bx = 0.648f + float(b) * 0.054f;
            m.cyl({bx, 0.036f, sf * (zInner - 0.015f)}, {bx, 0.036f, sf * (zInner + 0.002f)}, 0.007f, 0.007f, 6, true);
        }
        // Oberer Winkel am Auflagerbalken
        m.st = S(cIron, M_METAL, 0.62f, 0.0f, 0.76f);
        m.bbox({-0.706f, 1.160f, sf * (zInner - 0.060f)}, {-0.698f, 1.240f, sf * zInner});
        m.bbox({-0.706f, 1.160f, sf * (zInner - 0.008f)}, {-0.625f, 1.240f, sf * zInner});
        m.cyl({-0.665f, 1.200f, sf * (zInner - 0.014f)}, {-0.665f, 1.200f, sf * (zInner + 0.002f)}, 0.007f, 0.007f, 6, true);
    }

    // 3. Sechs Stufen mit Setzstufen (Stufe 2 und 4 durchgebrochen mit faserigen Splittern)
    auto drawBrokenTread = [&](int idx, float xR, float yTop, float holeL, float holeR, bool dropFlap) {
        float yBot = yTop - tt;
        float xFront = xR + nose - tt * 0.5f;
        float xBack = xR - rg - 0.022f;
        float bullR = tt * 0.5f;
        float yMid = yTop - bullR;
        const int nStrips = 4;
        float dx = (xFront - xBack) / float(nStrips);
        float zLeftMax = holeL, zRightMin = holeR;

        // Linker & rechter Stumpf in gezackten Fasersegmenten
        for (int s = 0; s < nStrips; ++s) {
            float xa = xBack + float(s) * dx;
            float xb = xa + dx;
            float jL = holeL + r.r(-0.045f, 0.055f);
            float jR = holeR + r.r(-0.055f, 0.045f);
            if (s == nStrips - 1) { zLeftMax = jL; zRightMin = jR; }
            m.st = S(tintHex(cTread, r.r(0.92f, 1.04f)), M_WOOD, 0.80f);
            m.bbox({xa, yBot, -zEmbed}, {xb, yTop, jL});
            m.bbox({xa, yBot, jR}, {xb, yTop, zEmbed});
            // Helle Bruchkante an der Stirnseite
            m.st = S(cSplintA, M_WOOD, 0.92f);
            m.bbox({xa + 0.001f, yBot + 0.001f, jL - 0.006f}, {xb - 0.001f, yTop - 0.001f, jL + 0.002f});
            m.bbox({xa + 0.001f, yBot + 0.001f, jR - 0.002f}, {xb - 0.001f, yTop - 0.001f, jR + 0.006f});
        }
        // Gerundete Vorderkanten (Bullnose) auf den Stümpfen
        m.st = S(tintHex(cTread, 0.96f), M_WOOD, 0.77f);
        m.cyl({xFront, yMid, -zEmbed}, {xFront, yMid, zLeftMax}, bullR, bullR, 10, true);
        m.cyl({xFront, yMid, zRightMin}, {xFront, yMid, zEmbed}, bullR, bullR, 10, true);

        // Viele faserige Splitter aus beiden Bruchkanten
        for (int side = -1; side <= 1; side += 2) {
            float dirZ = (side < 0) ? 1.0f : -1.0f;
            float baseZ = (side < 0) ? holeL : holeR;
            int nSp = 9;
            for (int k = 0; k < nSp; ++k) {
                float u = (float(k) + r.r(0.15f, 0.85f)) / float(nSp);
                float sx = lerp(xBack + 0.015f, xFront + 0.005f, u);
                float sy = lerp(yBot + 0.006f, yTop - 0.005f, r.r(0.0f, 1.0f));
                float sLen = r.r(0.055f, 0.175f);
                float sW = r.r(0.009f, 0.024f);
                float sH = r.r(0.005f, 0.013f);
                float bend = r.r(-0.075f, -0.006f);
                vec3 dir = norm(vec3{r.r(-0.18f, 0.18f), r.r(-0.34f, -0.04f), dirZ});
                m.st = S(r.chance(0.65f) ? tintHex(cSplintA, r.r(0.92f, 1.08f)) : cSplintB, M_WOOD, 0.92f);
                splinter({sx, sy, baseZ}, dir, {1, 0, 0}, {0, 1, 0}, sLen, sW, sH, bend, sLen > 0.12f);
            }
        }
        // Nägel an den Stumpfenden
        m.st = S(cIron, M_METAL, 0.68f, 0.0f, 0.72f);
        for (int side = -1; side <= 1; side += 2) {
            float nz = float(side) * (zInner - 0.032f);
            m.cyl({xR - 0.06f, yTop - 0.002f, nz}, {xR - 0.06f, yTop + 0.002f, nz}, 0.004f, 0.004f, 6, true);
            m.cyl({xR - 0.18f, yTop - 0.002f, nz}, {xR - 0.18f, yTop + 0.002f, nz}, 0.004f, 0.004f, 6, true);
        }
        if (dropFlap) {
            // Am linken Stumpf noch hängendes, bis auf die Stufe darunter abgestütztes Brettstück
            float yBelow = float(idx) * rh;
            vec3 pTop = {xR - 0.11f, yTop - 0.015f, holeL - 0.02f};
            vec3 pBot = {xR - 0.03f, yBelow + 0.014f, holeL + 0.155f};
            m.st = S(tintHex(cTread, 0.90f), M_WOOD, 0.84f);
            obox(pTop, pBot, {1, 0, 0}, 0.068f, 0.014f);
            m.st = S(cSplintA, M_WOOD, 0.92f);
            for (int k = 0; k < 4; ++k) {
                float ox = r.r(-0.055f, 0.055f);
                splinter(pBot + vec3{ox, 0.0f, 0.0f}, norm(vec3{r.r(-0.2f, 0.2f), -0.35f, 1.0f}), {1, 0, 0}, {0, 1, 0}, r.r(0.05f, 0.11f), 0.016f, 0.009f, -0.01f, false);
            }
        }
    };

    for (int i = 0; i < nSteps; ++i) {
        float xR = rx0 - float(i) * rg;
        float yBase = float(i) * rh;
        float yTop = float(i + 1) * rh;
        float yBot = yTop - tt;
        bool isBroken = (i == 2 || i == 4);

        // Setzstufe (bei gebrochener Stufe oben teilweise eingerissen)
        if (!isBroken) {
            m.st = S(tintHex(cRiser, r.r(0.95f, 1.05f)), M_WOOD, 0.86f);
            m.bbox({xR - rt, (i == 0 ? 0.0f : yBase - 0.004f), -zEmbed}, {xR, yBot + 0.004f, zEmbed});
            // Hohlkehlen-Leiste direkt unter der Treppennase
            m.st = S(tintHex(cTrim, 0.96f), M_WOOD, 0.82f);
            m.cyl({xR + 0.003f, yBot - 0.003f, -zInner}, {xR + 0.003f, yBot - 0.003f, zInner}, 0.007f, 0.007f, 6, false);
        } else {
            float nL = (i == 2) ? -0.11f : -0.06f;
            float nR = (i == 2) ?  0.09f :  0.17f;
            float nDeep = (i == 2) ? 0.072f : 0.048f;
            m.st = S(tintHex(cRiser, r.r(0.94f, 1.04f)), M_WOOD, 0.87f);
            m.bbox({xR - rt, yBase - 0.004f, -zEmbed}, {xR, yBot + 0.004f, nL});
            m.bbox({xR - rt, yBase - 0.004f, nR}, {xR, yBot + 0.004f, zEmbed});
            m.bbox({xR - rt, yBase - 0.004f, nL}, {xR, yBot - nDeep, nR});
            m.st = S(cSplintA, M_WOOD, 0.92f);
            for (int k = 0; k < 4; ++k) {
                float sz = lerp(nL, nR, (float(k) + 0.5f) / 4.0f);
                splinter({xR - rt * 0.5f, yBot - nDeep, sz}, norm(vec3{r.r(-0.15f, 0.15f), 0.9f, r.r(-0.4f, 0.4f)}), {1, 0, 0}, {0, 0, 1}, r.r(0.025f, 0.060f), 0.014f, 0.008f, 0.0f, false);
            }
            m.st = S(cTrim, M_WOOD, 0.82f);
            m.cyl({xR + 0.003f, yBot - 0.003f, -zInner}, {xR + 0.003f, yBot - 0.003f, nL}, 0.007f, 0.007f, 6, false);
            m.cyl({xR + 0.003f, yBot - 0.003f, nR}, {xR + 0.003f, yBot - 0.003f, zInner}, 0.007f, 0.007f, 6, false);
        }

        // Trittstufe
        if (!isBroken) {
            float xFront = xR + nose - tt * 0.5f;
            float xBack = (i == 5) ? -0.772f : (xR - rg - 0.022f);
            m.st = S(tintHex(cTread, r.r(0.95f, 1.05f)), M_WOOD, 0.78f);
            m.bbox({xBack, yBot, -zEmbed}, {xFront, yTop, zEmbed});
            m.cyl({xFront, yTop - tt * 0.5f, -zEmbed}, {xFront, yTop - tt * 0.5f, zEmbed}, tt * 0.5f, tt * 0.5f, 10, true);
            // Kleine Trittbrett-Stützwinkel unten hinten (sichtbar von unten/durch Löcher)
            m.st = S(cTrim, M_WOOD, 0.85f);
            m.bbox({xR - rg + 0.008f, yBot - 0.022f, -zInner}, {xR - rg + 0.030f, yBot, zInner});
            m.st = S(cIron, M_METAL, 0.68f, 0.0f, 0.72f);
            for (int side = -1; side <= 1; side += 2) {
                float nz = float(side) * (zInner - 0.032f);
                m.cyl({xR - 0.06f, yTop - 0.002f, nz}, {xR - 0.06f, yTop + 0.002f, nz}, 0.004f, 0.004f, 6, true);
                m.cyl({xR - 0.18f, yTop - 0.002f, nz}, {xR - 0.18f, yTop + 0.002f, nz}, 0.004f, 0.004f, 6, true);
            }
        } else if (i == 2) {
            drawBrokenTread(2, xR, yTop, -0.19f, 0.18f, true);
        } else {
            drawBrokenTread(4, xR, yTop, -0.16f, 0.22f, false);
        }
    }

    // Heruntergefallene Bruchstuecke buendig auf Stufe 3 und Stufe 1 (nichts schwebt)
    {
        float y3 = 4.0f * rh;
        m.st = S(tintHex(cTread, 0.91f), M_WOOD, 0.83f);
        vec3 ca = {-0.23f, y3 + 0.015f, 0.03f};
        vec3 cb = {-0.06f, y3 + 0.015f, 0.19f};
        obox(ca, cb, norm(vec3{0.16f, 0.0f, -0.17f}), 0.055f, 0.015f);
        m.st = S(cSplintA, M_WOOD, 0.92f);
        splinter(cb, norm(vec3{0.6f, 0.05f, 0.8f}), {0, 1, 0}, {0, 1, 0}, 0.08f, 0.016f, 0.012f, 0.0f, false);
        splinter(ca, norm(vec3{-0.8f, 0.04f, -0.5f}), {0, 1, 0}, {0, 1, 0}, 0.07f, 0.014f, 0.011f, 0.0f, false);

        float y1 = 2.0f * rh;
        for (int d = 0; d < 4; ++d) {
            float dx = r.r(0.28f, 0.46f);
            float dz = r.r(-0.24f, 0.26f);
            float ang = r.r(0.0f, TAU);
            float lenC = r.r(0.07f, 0.15f);
            m.st = S(d % 2 == 0 ? cSplintA : tintHex(cTread, 0.92f), M_WOOD, 0.90f);
            obox({dx, y1 + 0.005f, dz}, {dx + std::cos(ang) * lenC, y1 + 0.005f, dz + std::sin(ang) * lenC}, {0, 1, 0}, 0.005f, r.r(0.009f, 0.018f));
        }
    }

    // 4. Gelaender (+Z-Seite): Unterer & oberer Pfosten, profilierter Handlauf, gedrechselte Staebe
    // Unterer Antrittspfosten (x = +0.715, z = +0.454, komplett innerhalb X<=0.80, Z<=0.50)
    const float xNB = 0.715f;
    m.st = S(cNewel, M_WOOD, 0.66f);
    m.bbox({xNB - 0.043f, 0.0f, zStr - 0.043f}, {xNB + 0.043f, 0.145f, zStr + 0.043f});
    m.bbox({xNB - 0.039f, 0.145f, zStr - 0.039f}, {xNB + 0.039f, 0.175f, zStr + 0.039f});
    m.bbox({xNB - 0.033f, 0.175f, zStr - 0.033f}, {xNB + 0.033f, 0.960f, zStr + 0.033f});
    // Eingelassene Zierleisten am Pfostenschaft
    m.st = S(tintHex(cNewel, 0.88f), M_WOOD, 0.70f);
    m.bbox({xNB - 0.020f, 0.240f, zStr - 0.036f}, {xNB + 0.020f, 0.890f, zStr + 0.036f});
    m.bbox({xNB - 0.036f, 0.240f, zStr - 0.020f}, {xNB + 0.036f, 0.890f, zStr + 0.020f});
    m.st = S(cNewel, M_WOOD, 0.64f);
    m.cyl({xNB, 0.955f, zStr}, {xNB, 0.985f, zStr}, 0.041f, 0.036f, 12, true);
    m.cyl({xNB, 0.985f, zStr}, {xNB, 1.015f, zStr}, 0.036f, 0.043f, 12, true);
    m.bbox({xNB - 0.038f, 1.015f, zStr - 0.038f}, {xNB + 0.038f, 1.155f, zStr + 0.038f});
    m.bbox({xNB - 0.044f, 1.155f, zStr - 0.044f}, {xNB + 0.044f, 1.182f, zStr + 0.044f});
    m.cyl({xNB, 1.182f, zStr}, {xNB, 1.202f, zStr}, 0.030f, 0.021f, 12, true);
    m.ball({xNB, 1.236f, zStr}, {0.034f, 0.040f, 0.034f}, 14, 9);
    m.ball({xNB, 1.278f, zStr}, {0.011f, 0.014f, 0.011f}, 8, 6);

    // Oberer durchgehender Pfosten (x = -0.739, z = +0.454, bis Y=0)
    m.st = S(cNewel, M_WOOD, 0.68f);
    m.bbox({xPost - 0.042f, 0.0f, zStr - 0.042f}, {xPost + 0.042f, 0.140f, zStr + 0.042f});
    m.bbox({xPost - 0.034f, 0.140f, zStr - 0.034f}, {xPost + 0.034f, 1.995f, zStr + 0.034f});
    m.cyl({xPost, 1.300f, zStr}, {xPost, 1.330f, zStr}, 0.042f, 0.037f, 12, true);
    m.cyl({xPost, 1.965f, zStr}, {xPost, 1.995f, zStr}, 0.040f, 0.043f, 12, true);
    m.bbox({xPost - 0.038f, 1.995f, zStr - 0.038f}, {xPost + 0.038f, 2.135f, zStr + 0.038f});
    m.bbox({xPost - 0.044f, 2.135f, zStr - 0.044f}, {xPost + 0.044f, 2.162f, zStr + 0.044f});
    m.bbox({xPost - 0.030f, 2.162f, zStr - 0.030f}, {xPost + 0.030f, 2.186f, zStr + 0.030f});

    // Profilierter Handlauf mit weichem Übergang am oberen Knie
    const float rPtsX[6] = { 0.700f, -0.415f, -0.455f, -0.495f, -0.720f };
    m.st = S(cRail, M_WOOD, 0.54f);
    for (int i = 0; i < 4; ++i) {
        vec3 pa = {rPtsX[i], yRail(rPtsX[i]), zStr};
        vec3 pb = {rPtsX[i + 1], yRail(rPtsX[i + 1]), zStr};
        obox(pa - vec3{0, 0.015f, 0}, pb - vec3{0, 0.015f, 0}, {0, 0, 1}, 0.025f, 0.013f);
        obox(pa + vec3{0, 0.004f, 0}, pb + vec3{0, 0.004f, 0}, {0, 0, 1}, 0.031f, 0.011f);
        m.cyl(pa + vec3{0, 0.018f, 0}, pb + vec3{0, 0.018f, 0}, 0.029f, 0.029f, 10, true);
        if (i < 3) m.ball(pb + vec3{0, 0.018f, 0}, {0.029f, 0.029f, 0.029f}, 10, 6);
    }

    // 11 Positionen fuer gedrechselte Staebe; 3 Staebe fehlen (k = 2, 5, 8)
    const int nBal = 11;
    const float balProf[11][2] = {
        {0.00f, 0.014f}, {0.06f, 0.018f}, {0.11f, 0.011f},
        {0.22f, 0.0195f},{0.35f, 0.0175f},{0.44f, 0.0115f},
        {0.49f, 0.016f}, {0.54f, 0.011f}, {0.74f, 0.0155f},
        {0.89f, 0.0105f},{1.00f, 0.015f}
    };
    for (int k = 0; k < nBal; ++k) {
        float bx = lerp(0.600f, -0.600f, float(k) / float(nBal - 1));
        float yCapTop = yStrTop(bx) + 0.014f;
        float yRailBot = yRail(bx) - 0.026f;

        if (k == 2 || k == 5 || k == 8) {
            // Leeres dunkles Zapfenloch im Handlauf
            m.st = S(cSocket, M_WOOD, 0.95f);
            m.bbox({bx - 0.013f, yRailBot - 0.003f, zStr - 0.013f}, {bx + 0.013f, yRailBot + 0.012f, zStr + 0.013f});
            if (k == 5) {
                // Komplett fehlender Stab: dunkles Loch in der Deckleiste
                m.bbox({bx - 0.013f, yCapTop - 0.012f, zStr - 0.013f}, {bx + 0.013f, yCapTop + 0.003f, zStr + 0.013f});
            } else if (k == 2) {
                // Abgebrochener kurzer Splitterstumpf unten
                m.st = S(cBal, M_WOOD, 0.70f);
                m.bbox({bx - 0.017f, yCapTop - 0.022f, zStr - 0.017f}, {bx + 0.017f, yCapTop + 0.042f, zStr + 0.017f});
                m.st = S(cSplintA, M_WOOD, 0.92f);
                for (int s = 0; s < 4; ++s) {
                    float a = float(s) * (TAU / 4.0f) + r.r(-0.3f, 0.3f);
                    splinter({bx + std::cos(a) * 0.008f, yCapTop + 0.038f, zStr + std::sin(a) * 0.008f},
                             norm(vec3{std::cos(a) * 0.14f, 1.0f, std::sin(a) * 0.14f}), {1, 0, 0}, {0, 0, 1},
                             r.r(0.025f, 0.055f), 0.009f, 0.007f, 0.0f, false);
                }
            } else {
                // k == 8: Kurzer abgebrochener Stumpf oben am Handlauf + Restsockel unten
                m.st = S(cBal, M_WOOD, 0.70f);
                m.bbox({bx - 0.017f, yRailBot - 0.052f, zStr - 0.017f}, {bx + 0.017f, yRailBot + 0.016f, zStr + 0.017f});
                m.bbox({bx - 0.017f, yCapTop - 0.022f, zStr - 0.017f}, {bx + 0.017f, yCapTop + 0.020f, zStr + 0.017f});
                m.st = S(cSplintA, M_WOOD, 0.92f);
                for (int s = 0; s < 3; ++s) {
                    float a = float(s) * (TAU / 3.0f) + r.r(-0.2f, 0.2f);
                    splinter({bx + std::cos(a) * 0.008f, yRailBot - 0.048f, zStr + std::sin(a) * 0.008f},
                             norm(vec3{std::cos(a) * 0.12f, -1.0f, std::sin(a) * 0.12f}), {1, 0, 0}, {0, 0, 1},
                             r.r(0.028f, 0.058f), 0.009f, 0.007f, 0.0f, false);
                }
            }
            continue;
        }

        // Ein leicht gelockerter, minimal schief stehender Stab neben der Luecke (k==6)
        float tilt = (k == 6) ? 0.038f : r.r(-0.006f, 0.006f);
        vec3 baseCenter = {bx, (yCapTop + yRailBot) * 0.5f, zStr};
        m.X = X0 * mTrans(baseCenter) * mQuat(qaxis({0, 0, 1}, tilt)) * mTrans(baseCenter * -1.0f);

        float yPlinthBot = yCapTop - 0.024f;
        float yTurn0 = yCapTop + 0.098f;
        float yTurn1 = yRailBot - 0.092f;
        float yPlinthTop = yRailBot + 0.024f;
        m.st = S(tintHex(cBal, r.r(0.95f, 1.05f)), M_WOOD, 0.68f);
        m.bbox({bx - 0.017f, yPlinthBot, zStr - 0.017f}, {bx + 0.017f, yTurn0, zStr + 0.017f});
        m.bbox({bx - 0.016f, yTurn1, zStr - 0.016f}, {bx + 0.016f, yPlinthTop, zStr + 0.016f});
        for (int p = 0; p < 10; ++p) {
            float ya = lerp(yTurn0, yTurn1, balProf[p][0]);
            float yb = lerp(yTurn0, yTurn1, balProf[p + 1][0]);
            latheRing({bx, 0.0f, zStr}, ya, yb, balProf[p][1], balProf[p + 1][1], 10);
        }
        m.X = X0;
    }

    m.X = X0;
}
static void dsPipesTorn(MB &m, unsigned seed) {
  if (NightMesh::append<grid_placed_dsPipesTorn>(m, uint32_t(seed))) return;
  const mat4 X0 = m.X;
  Rng r(seed);

  // Palette (all roughness >= 0.45 except small chrome valve collar)
  const auto stDrain   = S(0x6C7278, M_PLAIN,  0.56f, 0.0f, 0.05f);
  const auto stMuffe   = S(0x63696F, M_PLAIN,  0.54f, 0.0f, 0.06f);
  const auto stRubber  = S(0x222528, M_RUBBER, 0.82f, 0.0f, 0.00f);
  const auto stBore    = S(0x141618, M_PLAIN,  0.92f, 0.0f, 0.00f);
  const auto stCu1     = S(0xA46241, M_METAL,  0.46f, 0.0f, 0.86f);
  const auto stCu2     = S(0x94583B, M_METAL,  0.49f, 0.0f, 0.82f);
  const auto stSolder  = S(0x6F4632, M_METAL,  0.54f, 0.0f, 0.78f);
  const auto stPatina  = S(0x587B6C, M_STONE,  0.84f, 0.0f, 0.04f);
  const auto stBrass   = S(0x9E8043, M_METAL,  0.46f, 0.0f, 0.85f);
  const auto stChrome  = S(0xBCC2C7, M_METAL,  0.34f, 0.0f, 0.92f);
  const auto stThHead  = S(0xCFC8B6, M_PLAIN,  0.56f, 0.0f, 0.00f);
  const auto stThRing  = S(0x46494D, M_PLAIN,  0.64f, 0.0f, 0.05f);
  const auto stThRed   = S(0xA83B29, M_PLAIN,  0.60f, 0.0f, 0.00f);
  const auto stRail    = S(0x6B7075, M_METAL,  0.58f, 0.0f, 0.72f);
  const auto stClamp   = S(0x7C8186, M_METAL,  0.52f, 0.0f, 0.78f);
  const auto stRust    = S(0x6D452F, M_METAL,  0.78f, 0.0f, 0.32f);
  const auto stDowel   = S(0x9A4E40, M_PLAIN,  0.74f, 0.0f, 0.00f);
  const auto stPlastA  = S(0xBEB9AD, M_STONE,  0.90f, 0.0f, 0.00f);
  const auto stPlastB  = S(0xA59E92, M_STONE,  0.93f, 0.0f, 0.00f);
  const auto stBrick   = S(0x8B5542, M_STONE,  0.92f, 0.0f, 0.00f);
  const auto stCabBlk  = S(0x23262A, M_RUBBER, 0.72f, 0.0f, 0.00f);
  const auto stCabGry  = S(0x787D82, M_RUBBER, 0.66f, 0.0f, 0.00f);
  const auto stWireBr  = S(0x653B22, M_RUBBER, 0.66f, 0.0f, 0.00f);
  const auto stWireBl  = S(0x254B85, M_RUBBER, 0.66f, 0.0f, 0.00f);
  const auto stWireYg  = S(0x758534, M_RUBBER, 0.66f, 0.0f, 0.00f);
  const auto stCuBare  = S(0xC67C4C, M_METAL,  0.45f, 0.0f, 0.92f);

  auto clampBox = [](vec3 p) {
    return vec3{clampf(p.x, -0.58f, 0.58f), clampf(p.y, 0.0f, 1.38f), clampf(p.z, -0.142f, 0.142f)};
  };
  auto sampleAtY = [](const std::vector<vec3> &pts, float y, vec3 &outDir) {
    for (size_t i = 0; i + 1 < pts.size(); ++i) {
      float y0 = pts[i].y, y1 = pts[i + 1].y;
      if ((y >= y0 && y <= y1) || i + 2 == pts.size()) {
        float d = y1 - y0;
        float t = (std::fabs(d) > 1e-5f) ? clampf((y - y0) / d, 0.0f, 1.0f) : 0.0f;
        outDir = norm(pts[i + 1] - pts[i]);
        return lerp(pts[i], pts[i + 1], t);
      }
    }
    outDir = vec3{0, 1, 0};
    return pts.back();
  };
  auto sampleAtX = [](const std::vector<vec3> &pts, float x) {
    for (size_t i = 0; i + 1 < pts.size(); ++i) {
      float x0 = pts[i].x, x1 = pts[i + 1].x;
      if ((x >= x0 && x <= x1) || i + 2 == pts.size()) {
        float d = x1 - x0;
        float t = (std::fabs(d) > 1e-5f) ? clampf((x - x0) / d, 0.0f, 1.0f) : 0.0f;
        return lerp(pts[i], pts[i + 1], t);
      }
    }
    return pts.back();
  };
  auto basisFromDir = [](vec3 d, vec3 &u, vec3 &v) {
    vec3 ref = (std::fabs(d.y) < 0.85f) ? vec3{0, 1, 0} : vec3{1, 0, 0};
    u = norm(cross(ref, d));
    v = norm(cross(d, u));
  };
  auto yawFromDir = [](vec3 d) {
    return std::atan2(-d.z, d.x);
  };
  auto drawJaggedRim = [&](vec3 c, vec3 d, float rad, float hMax, int segs) {
    vec3 u, v;
    basisFromDir(d, u, v);
    m.st = stBore;
    m.cyl(c - d * 0.022f, c - d * 0.008f, rad * 0.85f, rad * 0.85f, 10, true);
    m.st = stDrain;
    for (int i = 0; i < segs; ++i) {
      float a0 = (TAU * i) / segs;
      float a1 = (TAU * (i + 1)) / segs;
      vec3 r0 = u * std::cos(a0) + v * std::sin(a0);
      vec3 r1 = u * std::cos(a1) + v * std::sin(a1);
      float h0 = r.r(0.004f, hMax);
      float h1 = r.r(0.004f, hMax);
      float flare0 = r.r(0.96f, 1.06f);
      float flare1 = r.r(0.96f, 1.06f);
      vec3 p0 = c - d * 0.006f + r0 * rad;
      vec3 p1 = c - d * 0.006f + r1 * rad;
      vec3 p2 = c + d * h1 + r1 * (rad * flare1);
      vec3 p3 = c + d * h0 + r0 * (rad * flare0);
      p2.y = std::min(p2.y, 1.39f);
      p3.y = std::min(p3.y, 1.39f);
      m.quad(p0, p1, p2, p3);
      m.quad(p3, p2, p1, p0);
    }
  };
  auto plasterChunk = [&](vec3 pos, vec3 hs, bool dark, bool grounded) {
    if (grounded) pos.y = std::max(pos.y, hs.y * 0.96f);
    pos.z = clampf(pos.z, -0.144f + hs.z, 0.144f - hs.z);
    m.st = dark ? stPlastB : stPlastA;
    m.X = X0 * mTrans(pos) * mQuat(qaxis(vec3{0, 1, 0}, r.r(0.0f, TAU)))
             * mQuat(qaxis(vec3{1, 0, 0}, grounded ? 0.0f : r.r(-0.35f, 0.35f)));
    m.ball(vec3{0, 0, 0}, hs, 6, 4);
    m.X = X0;
  };
  auto plasterChip = [&](vec3 pos, vec3 hs, bool brick, bool flat) {
    if (flat) pos.y = hs.y;
    m.st = brick ? stBrick : (r.chance(0.5f) ? stPlastA : stPlastB);
    m.X = X0 * mTrans(pos) * mQuat(qaxis(vec3{0, 1, 0}, r.r(0.0f, TAU)))
             * mQuat(qaxis(vec3{1, 0, 0}, flat ? 0.0f : r.r(-0.6f, 0.6f)));
    m.box(vec3{0, 0, 0}, hs);
    m.X = X0;
  };
  auto drawCableEnd = [&](vec3 p, vec3 d, bool isGrey) {
    vec3 u, v;
    basisFromDir(d, u, v);
    m.st = isGrey ? stCabGry : stCabBlk;
    m.cyl(p - d * 0.012f, p + d * 0.004f, isGrey ? 0.0070f : 0.0084f, isGrey ? 0.0066f : 0.0078f, 8, true);
    const decltype(stWireBr) cols[3] = {stWireBr, stWireBl, stWireYg};
    for (int i = 0; i < 3; ++i) {
      float ang = (TAU * i) / 3.0f + r.r(-0.35f, 0.35f);
      vec3 splay = u * std::cos(ang) + v * std::sin(ang);
      vec3 w0 = p + splay * 0.0022f;
      vec3 w1 = clampBox(p + d * r.r(0.030f, 0.046f) + splay * r.r(0.009f, 0.017f));
      vec3 w2 = clampBox(w1 + norm(d + splay * r.r(0.1f, 0.9f) + vec3{0, -0.3f, 0}) * r.r(0.022f, 0.034f));
      m.st = cols[i];
      m.cyl(w0, w1, 0.0023f, 0.0022f, 5, false);
      m.st = stCuBare;
      m.cyl(w1, w2, 0.0014f, 0.0012f, 5, true);
    }
  };
  auto drawRail = [&](const std::vector<vec3> &rp, bool rustyEnd) {
    for (size_t i = 0; i + 1 < rp.size(); ++i) {
      vec3 a = rp[i], b = rp[i + 1];
      vec3 dv = b - a;
      float L = len(dv);
      if (L < 1e-4f) continue;
      vec3 dir = dv / L;
      float yaw = yawFromDir(dir);
      float pitch = std::atan2(dir.y, std::sqrt(dir.x * dir.x + dir.z * dir.z));
      m.st = (rustyEnd && i == 0) ? stRust : stRail;
      m.X = X0 * mTrans((a + b) * 0.5f)
               * mQuat(qaxis(vec3{0, 1, 0}, yaw))
               * mQuat(qaxis(vec3{0, 0, 1}, pitch));
      float hl = L * 0.5f + 0.003f;
      m.box(vec3{0, 0, -0.006f}, vec3{hl, 0.015f, 0.003f});
      m.box(vec3{0,  0.013f, 0.002f}, vec3{hl, 0.0028f, 0.009f});
      m.box(vec3{0, -0.013f, 0.002f}, vec3{hl, 0.0028f, 0.009f});
      m.X = X0;
    }
  };
  auto drawPipeClamp = [&](vec3 p, vec3 pipeDir, float rad, float halfW, vec3 railPt, int seg, bool rusty) {
    vec3 hVec = vec3{railPt.x - p.x, 0.0f, railPt.z - p.z};
    vec3 backDir = (len(hVec) > 1e-4f) ? norm(hVec) : vec3{0, 0, -1};
    vec3 sideDir = norm(cross(vec3{0, 1, 0}, backDir));
    float yaw = yawFromDir(backDir);
    // Rubber liner & steel strap
    m.st = stRubber;
    m.cyl(p - pipeDir * (halfW + 0.002f), p + pipeDir * (halfW + 0.002f), rad + 0.0032f, rad + 0.0032f, seg, false);
    m.st = rusty ? stRust : stClamp;
    m.cyl(p - pipeDir * halfW, p + pipeDir * halfW, rad + 0.0062f, rad + 0.0062f, seg, false);
    // Side ear flanges & hex bolts
    for (int s = -1; s <= 1; s += 2) {
      vec3 ep = p + sideDir * ((rad + 0.012f) * float(s));
      m.st = rusty ? stRust : stClamp;
      m.X = X0 * mTrans(ep) * mQuat(qaxis(vec3{0, 1, 0}, yaw));
      m.box(vec3{0, 0, 0}, vec3{0.009f, 0.009f, 0.0065f});
      m.X = X0;
      vec3 b0 = ep - backDir * 0.011f;
      vec3 b1 = ep + backDir * 0.012f;
      m.st = stRail;
      m.cyl(b0, b1, 0.0035f, 0.0035f, 6, true);
    }
    // Threaded rod to rail + lock nut + rear wall plug
    vec3 rStart = p + backDir * (rad + 0.004f);
    vec3 rEnd = vec3{railPt.x, p.y, railPt.z - 0.004f};
    m.st = rusty ? stRust : stRail;
    m.cyl(rStart, rEnd, 0.0042f, 0.0042f, 6, false);
    m.cyl(rStart + backDir * 0.002f, rStart + backDir * 0.010f, 0.0075f, 0.0075f, 6, true);
    m.X = X0 * mTrans(vec3{railPt.x, p.y, railPt.z + 0.006f}) * mQuat(qaxis(vec3{0, 1, 0}, yaw));
    m.box(vec3{0, 0, 0}, vec3{0.003f, 0.014f, 0.012f});
    m.X = X0;
    m.st = stDowel;
    m.cyl(vec3{railPt.x, p.y, railPt.z - 0.008f}, vec3{railPt.x, p.y, std::max(-0.138f, railPt.z - 0.028f)}, 0.006f, 0.005f, 6, true);
  };

  // 1. Thick grey drain pipe (HT DN110) pulled forward near the top
  const float rDrain = 0.052f;
  float jx = r.r(-0.012f, 0.012f);
  std::vector<vec3> drainPts = {
    {-0.26f, 0.00f, -0.028f},
    {-0.26f, 0.16f, -0.028f},
    {-0.26f, 0.30f, -0.028f},
    {-0.258f, 0.44f, -0.026f},
    {-0.255f, 0.58f, -0.022f},
    {-0.252f, 0.72f, -0.016f},
    {-0.246f, 0.88f, -0.002f},
    {-0.238f, 1.01f,  0.018f},
    {-0.228f + jx * 0.4f, 1.13f,  0.042f},
    {-0.214f + jx * 0.7f, 1.24f,  0.064f},
    {-0.200f + jx,        1.33f,  0.076f}
  };
  m.st = stDrain;
  m.tube(drainPts, rDrain, 14);

  // Drain pipe Muffe (socket collar with rubber seal lip)
  vec3 md0, md1, md2, md3, md4, md5;
  vec3 mp0 = sampleAtY(drainPts, 0.590f, md0);
  vec3 mp1 = sampleAtY(drainPts, 0.625f, md1);
  vec3 mp2 = sampleAtY(drainPts, 0.706f, md2);
  vec3 mp3 = sampleAtY(drainPts, 0.722f, md3);
  vec3 mp4 = sampleAtY(drainPts, 0.748f, md4);
  vec3 mp5 = sampleAtY(drainPts, 0.760f, md5);
  m.st = stMuffe;
  m.cyl(mp0, mp1, rDrain, 0.062f, 14, false);
  m.cyl(mp1, mp2, 0.062f, 0.062f, 14, false);
  m.cyl(mp2, mp3, 0.062f, 0.067f, 14, true);
  m.cyl(mp3, mp4, 0.067f, 0.067f, 14, true);
  m.cyl(mp4, mp5, 0.066f, 0.059f, 14, false);
  m.st = stRubber;
  m.cyl(mp4 - md4 * 0.004f, mp5 + md5 * 0.002f, 0.057f, 0.056f, 14, false);

  // Jagged torn open top of drain pipe
  vec3 dTopDir = norm(drainPts.back() - drainPts[drainPts.size() - 2]);
  drawJaggedRim(drainPts.back(), dTopDir, rDrain * 0.99f, 0.036f, 7);

  // 45-degree drain Y-branch stub going left
  vec3 bd;
  vec3 yRoot = sampleAtY(drainPts, 0.44f, bd);
  std::vector<vec3> yBranch = {
    yRoot + vec3{-0.01f, -0.01f, 0.0f},
    {-0.33f, 0.47f, -0.020f},
    {-0.40f, 0.52f, -0.008f},
    {-0.47f, 0.57f,  0.010f},
    {-0.525f, 0.61f, 0.024f}
  };
  m.st = stDrain;
  m.tube(yBranch, 0.034f, 12);
  vec3 ybDir = norm(yBranch.back() - yBranch[yBranch.size() - 2]);
  m.st = stMuffe;
  m.cyl(yBranch[0], yBranch[1], 0.042f, 0.038f, 12, false);
  m.cyl(yBranch[3], yBranch[4] - ybDir * 0.012f, 0.038f, 0.042f, 12, false);
  m.cyl(yBranch[4] - ybDir * 0.014f, yBranch[4] + ybDir * 0.004f, 0.042f, 0.041f, 12, true);
  m.st = stRubber;
  m.cyl(yBranch[4] - ybDir * 0.002f, yBranch[4] + ybDir * 0.005f, 0.036f, 0.035f, 12, false);
  drawJaggedRim(yBranch[4], ybDir, 0.034f, 0.022f, 5);

  // 2. Copper Pipe 1 (Vorlauf, thicker)
  const float rCu1 = 0.0155f;
  std::vector<vec3> cu1Pts = {
    {-0.020f, 0.00f, -0.056f},
    {-0.020f, 0.16f, -0.056f},
    {-0.020f, 0.30f, -0.056f},
    {-0.018f, 0.50f, -0.054f},
    {-0.012f, 0.68f, -0.046f},
    { 0.002f, 0.80f, -0.032f},
    { 0.018f, 0.92f, -0.016f},
    { 0.030f, 1.01f, -0.004f},
    { 0.044f, 1.12f,  0.028f},
    { 0.068f + r.r(-0.01f, 0.01f), 1.21f, 0.068f},
    { 0.098f + r.r(-0.01f, 0.01f), 1.27f, 0.094f}
  };
  m.st = stCu1;
  m.tube(cu1Pts, rCu1, 10);
  // Solder sleeves, patina & torn upper crimp
  for (float sy : {0.20f, 0.58f, 1.09f}) {
    vec3 sd;
    vec3 sp = sampleAtY(cu1Pts, sy, sd);
    m.st = stSolder;
    m.cyl(sp - sd * 0.022f, sp + sd * 0.022f, rCu1 + 0.003f, rCu1 + 0.003f, 10, false);
    if (sy < 0.8f) {
      m.st = stPatina;
      m.cyl(sp + sd * 0.020f, sp + sd * 0.038f, rCu1 + 0.0012f, rCu1 + 0.0008f, 10, false);
    }
  }
  vec3 c1End = norm(cu1Pts.back() - cu1Pts[cu1Pts.size() - 2]);
  m.st = stCu1;
  m.cyl(cu1Pts.back() - c1End * 0.008f, cu1Pts.back() + c1End * 0.018f, rCu1, rCu1 * 0.72f, 10, true);
  m.st = stBore;
  m.cyl(cu1Pts.back() + c1End * 0.006f, cu1Pts.back() + c1End * 0.019f, rCu1 * 0.50f, rCu1 * 0.50f, 8, true);

  // Horizontal branch to radiator valve
  vec3 t1d;
  vec3 tJ1 = sampleAtY(cu1Pts, 0.80f, t1d);
  std::vector<vec3> valBranch = {
    tJ1,
    {0.10f, 0.805f, -0.022f},
    {0.20f, 0.802f, -0.004f},
    {0.29f, 0.794f,  0.018f},
    {0.36f, 0.788f,  0.032f}
  };
  m.st = stCu1;
  m.tube(valBranch, 0.013f, 10);
  m.st = stSolder;
  m.cyl(tJ1 - t1d * 0.026f, tJ1 + t1d * 0.026f, rCu1 + 0.0032f, rCu1 + 0.0032f, 10, false);
  m.cyl(tJ1, tJ1 + norm(valBranch[1] - tJ1) * 0.026f, 0.0165f, 0.0165f, 10, false);

  // 3. Copper Pipe 2 (Ruecklauf, slightly thinner)
  const float rCu2 = 0.0135f;
  std::vector<vec3> cu2Pts = {
    {0.110f, 0.00f, -0.062f},
    {0.110f, 0.16f, -0.062f},
    {0.110f, 0.30f, -0.062f},
    {0.112f, 0.38f, -0.060f},
    {0.118f, 0.54f, -0.058f},
    {0.128f, 0.72f, -0.056f},
    {0.138f, 0.84f, -0.054f},
    {0.146f, 0.96f, -0.036f},
    {0.150f, 1.01f, -0.020f},
    {0.172f, 1.11f,  0.016f},
    {0.228f + r.r(-0.01f, 0.01f), 1.19f, 0.070f}
  };
  m.st = stCu2;
  m.tube(cu2Pts, rCu2, 10);
  for (float sy : {0.22f, 0.68f}) {
    vec3 sd;
    vec3 sp = sampleAtY(cu2Pts, sy, sd);
    m.st = stSolder;
    m.cyl(sp - sd * 0.019f, sp + sd * 0.019f, rCu2 + 0.0028f, rCu2 + 0.0028f, 10, false);
    if (sy > 0.5f) {
      m.st = stPatina;
      m.cyl(sp - sd * 0.034f, sp - sd * 0.019f, rCu2 + 0.0012f, rCu2 + 0.0010f, 10, false);
    }
  }
  vec3 c2End = norm(cu2Pts.back() - cu2Pts[cu2Pts.size() - 2]);
  m.st = stCu2;
  m.cyl(cu2Pts.back() - c2End * 0.008f, cu2Pts.back() + c2End * 0.018f, rCu2, rCu2 * 0.70f, 10, true);
  m.st = stBore;
  m.cyl(cu2Pts.back() + c2End * 0.006f, cu2Pts.back() + c2End * 0.019f, rCu2 * 0.48f, rCu2 * 0.48f, 8, true);

  // Lower return branch stub with brass compression nut
  vec3 t2d;
  vec3 tJ2 = sampleAtY(cu2Pts, 0.38f, t2d);
  std::vector<vec3> retBranch = {
    tJ2,
    {0.21f, 0.375f, -0.048f},
    {0.31f, 0.362f, -0.026f},
    {0.39f, 0.350f, -0.006f},
    {0.44f, 0.345f,  0.010f}
  };
  m.st = stCu2;
  m.tube(retBranch, 0.012f, 10);
  m.st = stSolder;
  m.cyl(tJ2 - t2d * 0.022f, tJ2 + t2d * 0.022f, rCu2 + 0.0028f, rCu2 + 0.0028f, 10, false);
  vec3 rEndDir = norm(retBranch.back() - retBranch[retBranch.size() - 2]);
  m.st = stBrass;
  m.cyl(retBranch.back() - rEndDir * 0.022f, retBranch.back() - rEndDir * 0.002f, 0.019f, 0.019f, 6, true);
  m.cyl(retBranch.back() - rEndDir * 0.004f, retBranch.back() + rEndDir * 0.014f, 0.014f, 0.013f, 8, false);
  m.st = stBore;
  m.cyl(retBranch.back() + rEndDir * 0.004f, retBranch.back() + rEndDir * 0.015f, 0.009f, 0.009f, 8, true);

  // 4. Radiator valve (Heizkoerperventil) with thermostatic head
  {
    vec3 vPos = valBranch.back();
    m.X = X0 * mTrans(vPos) * mQuat(qaxis(vec3{0, 1, 0}, -0.30f));
    m.st = stBrass;
    m.cyl(vec3{-0.012f, 0, 0}, vec3{0.010f, 0, 0}, 0.020f, 0.020f, 6, true);
    m.cyl(vec3{ 0.008f, 0, 0}, vec3{0.068f, 0, 0}, 0.017f, 0.017f, 10, true);
    m.cyl(vec3{ 0.068f, 0, 0}, vec3{0.090f, 0, 0}, 0.021f, 0.021f, 6, true);
    m.cyl(vec3{ 0.088f, 0, 0}, vec3{0.106f, 0, 0}, 0.0145f, 0.0135f, 8, true);
    m.st = stBore;
    m.cyl(vec3{ 0.096f, 0, 0}, vec3{0.107f, 0, 0}, 0.0095f, 0.0095f, 8, true);
    // Vertical bonnet & chrome ring
    m.st = stBrass;
    m.cyl(vec3{0.038f, 0.000f, 0}, vec3{0.038f, 0.052f, 0}, 0.014f, 0.014f, 10, true);
    m.cyl(vec3{0.038f, 0.038f, 0}, vec3{0.038f, 0.050f, 0}, 0.017f, 0.017f, 6, true);
    m.st = stChrome;
    m.cyl(vec3{0.038f, 0.050f, 0}, vec3{0.038f, 0.068f, 0}, 0.0155f, 0.0155f, 10, false);
    // Thermostat head
    m.st = stThRing;
    m.cyl(vec3{0.038f, 0.066f, 0}, vec3{0.038f, 0.077f, 0}, 0.021f, 0.021f, 12, true);
    m.st = stThHead;
    m.cyl(vec3{0.038f, 0.077f, 0}, vec3{0.038f, 0.095f, 0}, 0.020f, 0.0245f, 12, true);
    m.cyl(vec3{0.038f, 0.095f, 0}, vec3{0.038f, 0.144f, 0}, 0.0245f, 0.0245f, 14, true);
    m.cyl(vec3{0.038f, 0.144f, 0}, vec3{0.038f, 0.155f, 0}, 0.0238f, 0.0165f, 12, true);
    for (int i = 0; i < 8; ++i) {
      float a = (TAU * i) / 8.0f;
      vec3 rp = vec3{0.038f + std::cos(a) * 0.0242f, 0.119f, std::sin(a) * 0.0242f};
      m.X = X0 * mTrans(vPos) * mQuat(qaxis(vec3{0, 1, 0}, -0.30f))
               * mTrans(rp) * mQuat(qaxis(vec3{0, 1, 0}, -a));
      m.box(vec3{0, 0, 0}, vec3{0.0022f, 0.021f, 0.0032f});
    }
    m.X = X0 * mTrans(vPos) * mQuat(qaxis(vec3{0, 1, 0}, -0.30f));
    m.st = stThRed;
    m.box(vec3{0.038f, 0.072f, 0.021f}, vec3{0.0032f, 0.0042f, 0.0018f});
    m.X = X0;
  }

  // 5. Bent galvanized steel mounting rails
  std::vector<vec3> lowRail = {
    {-0.43f, 0.308f + r.r(-0.008f, 0.008f), -0.112f},
    {-0.26f, 0.300f, -0.105f},
    {-0.02f, 0.296f, -0.102f},
    { 0.21f, 0.290f + r.r(-0.008f, 0.008f), -0.108f}
  };
  std::vector<vec3> upRail = {
    {-0.36f, 1.022f + r.r(-0.008f, 0.008f), -0.106f},
    {-0.238f, 1.012f, -0.090f},
    { 0.090f, 1.005f, -0.082f},
    { 0.36f, 0.992f + r.r(-0.008f, 0.008f), -0.102f}
  };
  drawRail(lowRail, true);
  drawRail(upRail, false);

  // 6. Pipe clamps with rubber liners, threaded rods & wall plugs
  vec3 dLowDir, dUpDir, c1LowDir, c2LowDir, c1UpDir, c2UpDir;
  vec3 dLow = sampleAtY(drainPts, 0.300f, dLowDir);
  vec3 dUp  = sampleAtY(drainPts, 1.012f, dUpDir);
  drawPipeClamp(dLow, dLowDir, rDrain, 0.011f, sampleAtX(lowRail, dLow.x), 12, true);
  drawPipeClamp(dUp,  dUpDir,  rDrain, 0.011f, sampleAtX(upRail,  dUp.x),  12, false);

  vec3 c1L = sampleAtY(cu1Pts, 0.296f, c1LowDir);
  vec3 c2L = sampleAtY(cu2Pts, 0.294f, c2LowDir);
  vec3 c1U = sampleAtY(cu1Pts, 1.006f, c1UpDir);
  vec3 c2U = sampleAtY(cu2Pts, 1.004f, c2UpDir);
  drawPipeClamp(c1L, c1LowDir, rCu1, 0.008f, sampleAtX(lowRail, c1L.x), 8, false);
  drawPipeClamp(c2L, c2LowDir, rCu2, 0.008f, sampleAtX(lowRail, c2L.x), 8, true);
  drawPipeClamp(c1U, c1UpDir,  rCu1, 0.008f, sampleAtX(upRail,  c1U.x), 8, false);
  drawPipeClamp(c2U, c2UpDir,  rCu2, 0.008f, sampleAtX(upRail,  c2U.x), 8, false);

  // Extra clamp on drain Y-branch connected down to left end of lower rail
  vec3 ybClampP = lerp(yBranch[2], yBranch[3], 0.25f);
  m.st = stRubber;
  m.cyl(ybClampP - ybDir * 0.010f, ybClampP + ybDir * 0.010f, 0.0365f, 0.0365f, 10, false);
  m.st = stClamp;
  m.cyl(ybClampP - ybDir * 0.008f, ybClampP + ybDir * 0.008f, 0.0392f, 0.0392f, 10, false);
  m.st = stRail;
  m.cyl(ybClampP + vec3{0, -0.036f, -0.014f}, lowRail[0] + vec3{0.015f, 0.012f, 0.004f}, 0.0045f, 0.0045f, 6, false);

  // 7. Two hanging cables clamped to upper rail with bare stripped ends
  vec3 clip1 = sampleAtX(upRail, -0.105f);
  vec3 clip2 = sampleAtX(upRail,  0.310f);
  for (vec3 cp : {clip1, clip2}) {
    m.st = stClamp;
    m.box(cp + vec3{0, 0.002f, 0.012f}, vec3{0.012f, 0.012f, 0.008f});
    m.st = stRail;
    m.cyl(cp + vec3{0, 0.002f, 0.004f}, cp + vec3{0, 0.002f, 0.023f}, 0.0032f, 0.0032f, 6, true);
  }
  std::vector<vec3> cab1 = {
    clip1 + vec3{0, 0.002f, 0.012f},
    {-0.118f, 1.09f, -0.064f},
    {-0.135f, 1.14f, -0.024f},
    {-0.128f, 1.01f,  0.026f},
    {-0.110f, 0.84f,  0.044f},
    {-0.098f, 0.66f,  0.034f},
    {-0.126f, 0.50f,  0.044f},
    {-0.142f, 0.36f,  0.058f},
    {-0.122f + r.r(-0.01f, 0.01f), 0.24f, 0.050f}
  };
  m.st = stCabBlk;
  m.tube(cab1, 0.0076f, 8);
  drawCableEnd(cab1.back(), norm(cab1.back() - cab1[cab1.size() - 2]), false);

  std::vector<vec3> cab2 = {
    clip2 + vec3{0, 0.002f, 0.012f},
    {0.375f, 1.06f, -0.068f},
    {0.460f, 1.02f, -0.016f},
    {0.504f, 0.88f,  0.028f},
    {0.514f, 0.72f,  0.052f},
    {0.495f, 0.56f,  0.044f},
    {0.478f, 0.43f,  0.054f},
    {0.468f + r.r(-0.01f, 0.01f), 0.35f, 0.058f}
  };
  m.st = stCabGry;
  m.tube(cab2, 0.0062f, 8);
  drawCableEnd(cab2.back(), norm(cab2.back() - cab2[cab2.size() - 2]), true);

  // 8. Broken plaster remnants around rail anchors & grounded floor base
  plasterChunk(lowRail[0] + vec3{ 0.02f, -0.006f, -0.018f}, vec3{0.056f, 0.044f, 0.022f}, false, false);
  plasterChunk(lowRail[1] + vec3{ 0.01f,  0.008f, -0.018f}, vec3{0.066f, 0.048f, 0.024f}, true,  false);
  plasterChunk(lowRail[2] + vec3{ 0.03f, -0.004f, -0.020f}, vec3{0.062f, 0.044f, 0.022f}, false, false);
  plasterChunk(upRail[1]  + vec3{-0.01f,  0.010f, -0.022f}, vec3{0.072f, 0.054f, 0.026f}, false, false);
  plasterChunk(upRail[2]  + vec3{ 0.02f, -0.006f, -0.022f}, vec3{0.068f, 0.048f, 0.024f}, true,  false);
  plasterChunk(upRail[3]  + vec3{-0.02f,  0.004f, -0.020f}, vec3{0.054f, 0.042f, 0.022f}, false, false);
  // Grounded plaster & rubble base tying all three pipe bottoms cleanly to Y=0
  plasterChunk(vec3{-0.26f, 0.024f, -0.028f}, vec3{0.095f, 0.026f, 0.078f}, true,  true);
  plasterChunk(vec3{-0.13f, 0.020f, -0.046f}, vec3{0.092f, 0.022f, 0.060f}, false, true);
  plasterChunk(vec3{ 0.04f, 0.022f, -0.058f}, vec3{0.105f, 0.024f, 0.056f}, true,  true);
  plasterChunk(vec3{ 0.14f, 0.016f, -0.052f}, vec3{0.056f, 0.018f, 0.044f}, false, true);
  // Small angular mortar & brick crumbs on anchors and floor
  const vec3 chipPts[10] = {
    {-0.33f, 0.00f,  0.02f}, {-0.18f, 0.00f,  0.03f}, {-0.05f, 0.00f,  0.01f},
    { 0.08f, 0.00f, -0.01f}, { 0.19f, 0.00f, -0.02f}, {-0.38f, 0.31f, -0.10f},
    {-0.20f, 1.03f, -0.08f}, { 0.01f, 0.99f, -0.08f}, { 0.18f, 0.29f, -0.10f},
    { 0.32f, 1.01f, -0.09f}
  };
  for (int i = 0; i < 10; ++i) {
    bool flat = (i < 5);
    vec3 hs = flat ? vec3{r.r(0.014f, 0.032f), r.r(0.006f, 0.013f), r.r(0.012f, 0.026f)}
                   : vec3{r.r(0.012f, 0.026f), r.r(0.010f, 0.020f), r.r(0.008f, 0.016f)};
    plasterChip(chipPts[i], hs, (i == 1 || i == 6), flat);
  }
  m.X = X0;
}
static void dsSandbagNest(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsSandbagNest>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;
    const int NR = 8, NC = 10;
    const float ringT[NR] = {-1.f, -0.88f, -0.62f, -0.22f, 0.22f, 0.62f, 0.88f, 1.f};
    const float L = 0.50f, HD = 0.14f, HH = 0.0685f, PITCH = 0.136f;
    const vec3 UP{0.f, 1.f, 0.f};
    const int cols[5] = {0x8d7d5e, 0x89795a, 0x928160, 0x877758, 0x8e7e5e};

    float cosA[NC], sinA[NC];
    for (int j = 0; j < NC; ++j) {
        float a = TAU * j / NC;
        cosA[j] = std::cos(a);
        sinA[j] = std::sin(a);
    }

    auto safeNorm = [](vec3 v, vec3 fb) -> vec3 {
        float l = len(v);
        return (l > 1e-5f) ? (v / l) : fb;
    };

    auto sOf = [](float t) -> float {
        float at = clampf(std::fabs(t), 0.f, 1.f);
        float t2 = at * at;
        float t6 = t2 * t2 * t2;
        float b = clampf(1.f - t6, 0.f, 1.f);
        float s = std::pow(std::max(b, 1e-4f), 0.35f);
        return std::max(0.28f, s);
    };

    for (int layer = 0; layer < 7; ++layer) {
        bool even = (layer % 2 == 0);
        int n = even ? 8 : 7;
        float Rc = 1.15f - 0.005f * layer;
        float baseY = layer * PITCH;
        float stepDeg = even ? 22.f : (0.494f / Rc) * 180.f / PI;

        for (int bi = 0; bi < n; ++bi) {
            float ang = even ? (-77.f + bi * 22.f) : ((bi - 3.f) * stepDeg);
            ang += r.r(-0.08f, 0.08f);
            float th = ang * PI / 180.f;
            bool torn = (layer == 6 && even && bi == 3);

            float tw = (even ? 1.f : -1.f) * r.r(0.008f, 0.032f);
            float cw = std::cos(tw), sw = std::sin(tw);
            float droop = (layer == 0) ? 0.f : (0.0045f + r.r(-0.0003f, 0.0003f));
            int col = cols[r.i(5)];
            float rough = 0.87f + r.r(0.f, 0.06f);

            auto frame = [&](float t, vec3 &C, vec3 &dirv, vec3 &side, vec3 &upv) {
                float u = t * L * 0.5f;
                float phi0 = th + (u * cw) / Rc;
                float rad0 = Rc + u * sw;
                vec3 nr{std::cos(phi0), 0.f, std::sin(phi0)};
                vec3 tg{-std::sin(phi0), 0.f, std::cos(phi0)};
                float dydu = 2.f * droop * t / (L * 0.5f);
                vec3 d = safeNorm(nr * sw + tg * (rad0 * cw / Rc) + vec3{0.f, dydu, 0.f}, tg);
                dirv = d;
                side = safeNorm(cross(UP, d), nr);
                upv = safeNorm(cross(d, side), UP);
                float drift = droop * (1.f - t * t);
                C = vec3{rad0 * std::cos(phi0), baseY + HH - drift, rad0 * std::sin(phi0)};
            };

            auto SPt = [&](float t, float a) -> vec3 {
                vec3 C, d, sd, uv;
                frame(t, C, d, sd, uv);
                float s = sOf(t);
                vec3 p = C + sd * (HD * s * std::cos(a)) + uv * (HH * s * std::sin(a));
                p.y = clampf(p.y, 0.f, 0.9495f);
                return p;
            };

            vec3 P[NR][NC];
            for (int k = 0; k < NR; ++k) {
                float t = ringT[k];
                float s = sOf(t);
                vec3 C, d, sd, uv;
                frame(t, C, d, sd, uv);
                for (int j = 0; j < NC; ++j) {
                    vec3 p = C + sd * (HD * s * cosA[j]) + uv * (HH * s * sinA[j]);
                    p.y = clampf(p.y, 0.f, 0.9495f);
                    P[k][j] = p;
                }
            }

            m.X = X0;
            m.st = S(col, M_CLOTH, rough);

            // Top check (d=+Z, sd=+X, uv=+Y, j=2 at 72 deg -> jn=3 at 108 deg):
            // b-a = (-0.618*HD, 0, 0), c-a = (-0.618*HD, 0, +dz)
            // cross(b-a, c-a) = (0, +0.618*HD*dz, 0) -> +Y (outward CCW)
            for (int k = 0; k < NR - 1; ++k) {
                for (int j = 0; j < NC; ++j) {
                    int jn = (j + 1) % NC;
                    m.quad(P[k][j], P[k][jn], P[k + 1][jn], P[k + 1][j]);
                }
            }

            // End cap at k = NR - 1 (normal +d)
            m.quad(P[NR - 1][9], P[NR - 1][0], P[NR - 1][1], P[NR - 1][2]);
            m.quad(P[NR - 1][8], P[NR - 1][9], P[NR - 1][2], P[NR - 1][3]);
            m.quad(P[NR - 1][7], P[NR - 1][8], P[NR - 1][3], P[NR - 1][4]);
            m.quad(P[NR - 1][6], P[NR - 1][7], P[NR - 1][4], P[NR - 1][5]);

            // Start cap at k = 0 (normal -d)
            m.quad(P[0][2], P[0][1], P[0][0], P[0][9]);
            m.quad(P[0][3], P[0][2], P[0][9], P[0][8]);
            m.quad(P[0][4], P[0][3], P[0][8], P[0][7]);
            m.quad(P[0][5], P[0][4], P[0][7], P[0][6]);

            const float seamT[3] = {-0.62f, 0.f, 0.62f};
            vec3 sp[3][2];
            for (int k = 0; k < 3; ++k) {
                sp[k][0] = SPt(seamT[k], PI * 0.5f + 0.22f);
                sp[k][1] = SPt(seamT[k], PI * 0.5f - 0.22f);
                sp[k][0].y = std::min(sp[k][0].y + 0.0018f, 0.9495f);
                sp[k][1].y = std::min(sp[k][1].y + 0.0018f, 0.9495f);
            }
            m.st = S(0x75664b, M_CLOTH, 0.90f);
            for (int k = 0; k < 2; ++k) {
                m.quad(sp[k][0], sp[k + 1][0], sp[k + 1][1], sp[k][1]);
            }

            if (torn) {
                vec3 C0, d0, sd0, uv0;
                frame(0.f, C0, d0, sd0, uv0);
                float aS = 0.95f;
                vec3 Pt = C0 + sd0 * (HD * std::cos(aS)) + uv0 * (HH * std::sin(aS));
                vec3 rdir = safeNorm(vec3{sd0.x, 0.f, sd0.z}, vec3{1.f, 0.f, 0.f});

                m.st = S(0xcbb48c, M_PLAIN, 0.94f);
                vec3 moundC = Pt + vec3{0.f, -0.003f, 0.f};
                m.ball(moundC, vec3{0.070f, 0.016f, 0.070f}, 8, 4);

                vec3 Qt = C0 + sd0 * (HD * std::cos(-0.35f)) + uv0 * (HH * std::sin(-0.35f));
                vec3 flowC = Qt + rdir * 0.018f + vec3{0.f, 0.014f, 0.f};
                m.ball(flowC, vec3{0.045f, 0.055f, 0.045f}, 8, 4);

                vec3 pileC{
                    C0.x + rdir.x * 0.105f,
                    baseY - PITCH + 2.f * HH - droop + 0.008f,
                    C0.z + rdir.z * 0.105f
                };
                m.ball(pileC, vec3{0.055f, 0.016f, 0.055f}, 6, 4);

                for (int g = 0; g < 4; ++g) {
                    vec3 gp = pileC + vec3{r.r(-0.028f, 0.028f), r.r(0.005f, 0.012f), r.r(-0.028f, 0.028f)};
                    m.box(gp, vec3{r.r(0.006f, 0.010f), r.r(0.005f, 0.008f), r.r(0.006f, 0.010f)});
                }

                m.st = S(0x9c8b6a, M_CLOTH, 0.92f);
                vec3 lift = sd0 * 0.016f + uv0 * 0.010f;
                auto flap = [&](float a0) {
                    vec3 A = SPt(-0.10f, a0);
                    vec3 B = SPt(0.10f, a0);
                    vec3 M = (A + B) * 0.5f;
                    vec3 E = B - A;
                    vec3 T1 = M + lift - E * 0.10f;
                    vec3 T2 = M + lift + E * 0.10f;
                    T1.y = std::min(T1.y, 0.9495f);
                    T2.y = std::min(T2.y, 0.9495f);
                    m.quad(A, B, T2, T1);
                    m.quad(T1, T2, B, A);
                };
                flap(aS - 0.18f);
                flap(aS + 0.16f);
            }
        }
    }
    m.X = X0;
}
static void dsSlab(MB &m) {
  if (NightMesh::append<grid_placed_dsSlab>(m, 123u)) return; dsBrokenSlab(m, 3); }
static void dsWallRest(MB &m) {
  if (NightMesh::append<grid_placed_dsWallRest>(m, 123u)) return; dsBrokenWall(m, 3); }
static void dsHulk(MB &m) {
  if (NightMesh::append<grid_placed_dsHulk>(m, 123u)) return; dsBurntTank(m, 3); }
static void dsPine(MB &m) {
  if (NightMesh::append<grid_placed_dsPine>(m, 123u)) return; dsBurntPine(m, 3); }
static void dsJunk(MB &m) {
  if (NightMesh::append<grid_placed_dsJunk>(m, 123u)) return; dsJunkRoom(m, 3); }
static void dsDeck(MB &m) {
  if (NightMesh::append<grid_placed_dsDeck>(m, 123u)) return; dsSlabBroken(m, 3); }
static void dsStackDown(MB &m) {
  if (NightMesh::append<grid_placed_dsStackDown>(m, 123u)) return; dsChimneyFallen(m, 3); }
static void dsCouch(MB &m) {
  if (NightMesh::append<grid_placed_dsCouch>(m, 123u)) return; dsCouchBurst(m, 3); }
static void dsIcebox(MB &m) {
  if (NightMesh::append<grid_placed_dsIcebox>(m, 123u)) return; dsFridgeWreck(m, 3); }
static void dsTubLeft(MB &m) {
  if (NightMesh::append<grid_placed_dsTubLeft>(m, 123u)) return; dsBathWreck(m, 3); }
static void dsRockShelf(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsRockShelf>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);

    auto mixCol = [](float t) -> int {
        t = clampf(t, 0.0f, 1.0f);
        int cr = (int)lerp(117.0f, 154.0f, t);
        int cg = (int)lerp(98.0f, 132.0f, t);
        int cb = (int)lerp(76.0f, 104.0f, t);
        return (cr << 16) | (cg << 8) | cb;
    };

    auto clampWorld = [](vec3 &p) {
        p.x = clampf(p.x, -1.60f, 1.60f);
        p.y = clampf(p.y, -0.20f, 0.70f);
        p.z = clampf(p.z, -0.70f, 0.70f);
    };

    const float shelfBend = r.r(-0.07f, 0.07f);
    const float shelfSkew = r.r(-0.05f, 0.05f);
    const float fx[3] = {
        r.r(-0.92f, -0.50f),
        r.r(-0.18f, 0.22f),
        r.r(0.48f, 0.96f)
    };
    const float fw[3] = {
        r.r(0.11f, 0.17f),
        r.r(0.10f, 0.16f),
        r.r(0.11f, 0.17f)
    };

    struct Stratum {
        float cx, cz, hx, hz;
        float yBot, yTop;
        float dipX, dipZ;
        float bevelW, bevelH;
        float footInset, midOffset;
        float notchAmp, cornerRound, bumpAmp;
        float bend, skew;
        float colT, rough;
        int nx, nz, sideRings;
        bool flatBottom, bottomCap, worldClamp, endTaper;
    };

    auto addStratum = [&](const Stratum &st) {
        m.st = S(mixCol(st.colT), M_ROCK, clampf(st.rough, 0.80f, 0.97f), 0.0f, 0.0f);
        const int nx = st.nx;
        const int nz = st.nz;
        const int stride = nx + 1;
        const float ph1 = r.r(0.0f, TAU);
        const float ph2 = r.r(0.0f, TAU);
        const float ph3 = r.r(0.0f, TAU);
        const float fDepth = r.r(0.04f, 0.09f) * st.notchAmp;
        const float bDepth = r.r(0.02f, 0.05f) * st.notchAmp;

        std::vector<vec3> top((size_t)(nx + 1) * (nz + 1));
        std::vector<float> botY((size_t)(nx + 1) * (nz + 1));

        for (int iz = 0; iz <= nz; ++iz) {
            const float v = -1.0f + 2.0f * (float)iz / (float)nz;
            const float v2 = v * v;
            for (int ix = 0; ix <= nx; ++ix) {
                const float u = -1.0f + 2.0f * (float)ix / (float)nx;
                const float u2 = u * u;
                const float u4 = u2 * u2;

                float x = st.cx + u * st.hx * (1.0f - 0.12f * v2);
                float z = st.cz + v * st.hz * (1.0f - st.cornerRound * u4);
                z += st.bend * (1.0f - u2) + st.skew * u;

                float wFront = 0.0f;
                if (v > 0.25f) {
                    float fW = (v - 0.25f) / 0.75f;
                    wFront = std::sin(u * 4.3f + ph1) * 0.032f * st.notchAmp
                           + std::sin(u * 11.2f + ph2) * 0.016f * st.notchAmp;
                    for (int k = 0; k < 3; ++k) {
                        float d = std::fabs(x - fx[k]);
                        if (d < fw[k]) {
                            float n = 1.0f - d / fw[k];
                            wFront -= n * n * fDepth * (0.75f + 0.25f * st.notchAmp);
                        }
                    }
                    z += wFront * fW;
                } else if (v < -0.25f) {
                    float bW = (-0.25f - v) / 0.75f;
                    float wBack = std::sin(u * 3.7f + ph3) * 0.028f * st.notchAmp
                                + std::cos(u * 8.1f + ph1) * bDepth * 0.45f;
                    z -= wBack * bW;
                }

                if (u2 > 0.65f) {
                    float eW = (u2 - 0.65f) / 0.35f;
                    x += std::sin(v * 3.1f + ph2) * 0.022f * st.notchAmp * eW;
                }

                float lx = x - st.cx;
                float lz = z - st.cz;
                float bump = std::sin(x * 3.8f + ph1) * std::cos(z * 5.2f + ph2) * st.bumpAmp
                           + std::sin(x * 8.5f - z * 7.3f + ph3) * st.bumpAmp * 0.38f;
                if (v > 0.75f) bump -= 0.008f;

                float yT = st.yTop + lx * st.dipX + lz * st.dipZ + bump;
                if (st.endTaper) {
                    yT -= 0.095f * u4;
                }

                float yB = st.flatBottom
                    ? st.yBot
                    : (st.yBot + lx * st.dipX * 0.85f + lz * st.dipZ * 0.85f);
                if (yT < yB + 0.032f) yT = yB + 0.032f;

                vec3 p{x, yT, z};
                if (st.worldClamp) {
                    clampWorld(p);
                    yB = clampf(yB, -0.20f, p.y - 0.028f);
                }
                const size_t idx = (size_t)iz * stride + ix;
                top[idx] = p;
                botY[idx] = yB;
            }
        }

        // Top surface (CCW seen from +Y)
        for (int iz = 0; iz < nz; ++iz) {
            for (int ix = 0; ix < nx; ++ix) {
                const size_t i00 = (size_t)iz * stride + ix;
                const size_t i10 = i00 + 1;
                const size_t i01 = i00 + stride;
                const size_t i11 = i01 + 1;
                m.quad(top[i00], top[i01], top[i11], top[i10]);
            }
        }

        // CCW perimeter loop seen from +Y: front -> right -> back -> left
        std::vector<int> pIdx;
        pIdx.reserve((size_t)(2 * (nx + nz)));
        for (int ix = 0; ix <= nx; ++ix) pIdx.push_back(nz * stride + ix);
        for (int iz = nz - 1; iz >= 0; --iz) pIdx.push_back(iz * stride + nx);
        for (int ix = nx - 1; ix >= 0; --ix) pIdx.push_back(ix);
        for (int iz = 1; iz < nz; ++iz) pIdx.push_back(iz * stride);

        const int N = (int)pIdx.size();
        std::vector<vec2> outN((size_t)N);
        for (int i = 0; i < N; ++i) {
            const vec3 &a = top[pIdx[(i + N - 1) % N]];
            const vec3 &b = top[pIdx[(i + 1) % N]];
            float dx = b.x - a.x;
            float dz = b.z - a.z;
            float L = std::sqrt(dx * dx + dz * dz);
            if (L > 1e-5f) {
                outN[i] = vec2{-dz / L, dx / L};
            } else {
                outN[i] = vec2{0.0f, 1.0f};
            }
        }

        const int R = st.sideRings; // 2 or 3 vertical bands -> R+1 rings
        std::vector<std::vector<vec3>> rings((size_t)(R + 1), std::vector<vec3>((size_t)N));
        for (int i = 0; i < N; ++i) {
            const vec3 tp = top[pIdx[i]];
            const float by = botY[pIdx[i]];
            const float h = std::max(0.028f, tp.y - by);
            const vec2 nm = outN[i];
            const float jit = std::sin((float)i * 2.13f + ph2) * 0.012f * st.notchAmp;
            const float jit2 = std::cos((float)i * 3.47f + ph1) * 0.010f * st.notchAmp;

            rings[R][i] = tp; // top lip ring
            if (R == 3) {
                float oLip = st.bevelW + jit * 0.5f;
                float oMid = st.bevelW + st.midOffset + jit2;
                float oBot = st.footInset + jit * 0.7f;
                rings[2][i] = vec3{tp.x + nm.x * oLip, tp.y - std::min(st.bevelH, h * 0.28f), tp.z + nm.y * oLip};
                rings[1][i] = vec3{tp.x + nm.x * oMid, by + h * 0.44f, tp.z + nm.y * oMid};
                rings[0][i] = vec3{tp.x + nm.x * oBot, by, tp.z + nm.y * oBot};
            } else {
                float oMid = st.bevelW + st.midOffset * 0.6f + jit * 0.6f;
                float oBot = st.footInset + jit2 * 0.6f;
                rings[1][i] = vec3{tp.x + nm.x * oMid, tp.y - std::min(st.bevelH, h * 0.34f), tp.z + nm.y * oMid};
                rings[0][i] = vec3{tp.x + nm.x * oBot, by, tp.z + nm.y * oBot};
            }

            if (st.worldClamp) {
                for (int k = 0; k < R; ++k) clampWorld(rings[k][i]);
            }
        }

        for (int k = 0; k < R; ++k) {
            for (int i = 0; i < N; ++i) {
                int j = (i + 1) % N;
                m.quad(rings[k][i], rings[k][j], rings[k + 1][j], rings[k + 1][i]);
            }
        }

        if (st.bottomCap) {
            std::vector<vec3> bot((size_t)(nx + 1) * (nz + 1));
            for (int iz = 0; iz <= nz; ++iz) {
                for (int ix = 0; ix <= nx; ++ix) {
                    const size_t idx = (size_t)iz * stride + ix;
                    bot[idx] = vec3{top[idx].x, botY[idx], top[idx].z};
                }
            }
            for (int i = 0; i < N; ++i) {
                bot[pIdx[i]] = rings[0][i];
            }
            for (int iz = 0; iz < nz; ++iz) {
                for (int ix = 0; ix < nx; ++ix) {
                    const size_t i00 = (size_t)iz * stride + ix;
                    const size_t i10 = i00 + 1;
                    const size_t i01 = i00 + stride;
                    const size_t i11 = i01 + 1;
                    m.quad(bot[i00], bot[i10], bot[i11], bot[i01]);
                }
            }
        }
    };

    auto addChip = [&](vec3 pos, float rx, float rz, float h, float yaw, float pitch, float roll, float colT) {
        const float rMax = std::sqrt(rx * rx + rz * rz + h * h * 0.25f);
        pos.x = clampf(pos.x, -1.58f + rMax, 1.58f - rMax);
        pos.z = clampf(pos.z, -0.68f + rMax, 0.68f - rMax);
        pos.y = clampf(pos.y, -0.18f + rMax, 0.68f - rMax);

        m.st = S(mixCol(colT), M_ROCK, r.r(0.84f, 0.96f), 0.0f, 0.0f);
        m.X = X0 * mTrans(pos) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw))
                 * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, pitch))
                 * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, roll));

        vec3 ring[3][8];
        for (int i = 0; i < 8; ++i) {
            float a = (float)i * (TAU / 8.0f) + r.r(-0.18f, 0.18f);
            float s = r.r(0.74f, 1.0f);
            float bx = std::sin(a) * rx * s;
            float bz = std::cos(a) * rz * s;
            float yTop = h * r.r(0.36f, 0.52f);
            float yBot = -h * r.r(0.42f, 0.54f);
            float mSc = r.r(0.95f, 1.06f);
            float tSc = r.r(0.72f, 0.88f);
            float bSc = r.r(0.78f, 0.92f);
            ring[0][i] = vec3{bx * bSc, yBot, bz * bSc};
            ring[1][i] = vec3{bx * mSc, h * r.r(-0.08f, 0.12f), bz * mSc};
            ring[2][i] = vec3{bx * tSc, yTop, bz * tSc};
        }
        for (int k = 0; k < 2; ++k) {
            for (int i = 0; i < 8; ++i) {
                int j = (i + 1) % 8;
                m.quad(ring[k][i], ring[k][j], ring[k + 1][j], ring[k + 1][i]);
            }
        }
        m.quad(ring[2][0], ring[2][1], ring[2][2], ring[2][3]);
        m.quad(ring[2][0], ring[2][3], ring[2][4], ring[2][5]);
        m.quad(ring[2][0], ring[2][5], ring[2][6], ring[2][7]);
        m.quad(ring[0][0], ring[0][3], ring[0][2], ring[0][1]);
        m.quad(ring[0][0], ring[0][5], ring[0][4], ring[0][3]);
        m.quad(ring[0][0], ring[0][7], ring[0][6], ring[0][5]);
        m.X = X0;
    };

    // Main stratified sandstone shelf (anchored 0.20 m below Y=0)
    const float dipX = r.r(-0.025f, 0.025f);
    addStratum({0.00f, -0.11f, 1.55f, 0.55f, -0.20f, 0.10f, dipX, 0.14f, 0.032f, 0.038f, 0.025f, 0.015f, 1.0f, 0.38f, 0.020f, shelfBend, shelfSkew, 0.20f, 0.94f, 16, 5, 2, true, false, true, true});
    addStratum({-0.02f, -0.11f, 1.41f, 0.47f, -0.02f, 0.19f, dipX, 0.15f, 0.020f, 0.025f, -0.018f, -0.010f, 0.9f, 0.36f, 0.014f, shelfBend, shelfSkew, 0.07f, 0.96f, 14, 4, 2, false, false, true, true});
    addStratum({0.02f, -0.08f, 1.34f, 0.49f, 0.08f, 0.31f, dipX, 0.16f, 0.034f, 0.030f, -0.015f, 0.018f, 1.25f, 0.33f, 0.020f, shelfBend, shelfSkew, 0.64f, 0.87f, 15, 5, 3, false, false, true, true});
    addStratum({-0.05f, -0.10f, 1.12f, 0.40f, 0.18f, 0.39f, dipX, 0.16f, 0.018f, 0.022f, -0.020f, -0.010f, 0.95f, 0.34f, 0.012f, shelfBend * 0.9f, shelfSkew, 0.11f, 0.95f, 12, 4, 2, false, false, true, false});

    // Upper split shelf (orthogonal vertical joint crack around x = 0.19)
    addStratum({-0.43f, -0.06f, 0.60f, 0.40f, 0.27f, 0.49f, dipX + 0.012f, 0.17f, 0.030f, 0.028f, -0.010f, 0.016f, 1.15f, 0.28f, 0.018f, shelfBend * 0.5f, shelfSkew * 0.5f, 0.78f, 0.85f, 10, 4, 3, false, false, true, false});
    addStratum({0.59f, -0.06f, 0.38f, 0.38f, 0.27f, 0.46f, dipX - 0.018f, 0.16f, 0.028f, 0.026f, -0.012f, 0.014f, 1.10f, 0.30f, 0.017f, shelfBend * 0.4f, shelfSkew * 0.4f, 0.68f, 0.88f, 9, 4, 3, false, false, true, false});

    // Thin dark bedding seam under the main crown cap
    addStratum({-0.34f, -0.07f, 0.44f, 0.32f, 0.41f, 0.55f, dipX, 0.15f, 0.016f, 0.018f, -0.018f, -0.008f, 0.85f, 0.30f, 0.010f, shelfBend * 0.3f, 0.0f, 0.12f, 0.95f, 9, 3, 2, false, false, true, false});

    // Crown cap slab (reaches ~0.69 m above sand) & east shoulder cap
    addStratum({-0.35f, -0.05f, 0.40f, 0.33f, 0.48f, 0.635f, dipX + 0.010f, 0.16f, 0.026f, 0.024f, -0.006f, 0.012f, 1.05f, 0.30f, 0.015f, shelfBend * 0.3f, 0.0f, 0.92f, 0.83f, 10, 4, 3, false, false, true, false});
    addStratum({0.57f, -0.06f, 0.29f, 0.29f, 0.39f, 0.54f, dipX - 0.012f, 0.16f, 0.022f, 0.022f, -0.008f, 0.010f, 0.95f, 0.32f, 0.014f, shelfBend * 0.2f, 0.0f, 0.84f, 0.84f, 7, 3, 3, false, false, true, false});

    // Low outer flanking sandstone wings emerging from the sand
    addStratum({-1.21f, -0.12f, 0.32f, 0.35f, -0.19f, 0.22f, 0.07f, 0.14f, 0.024f, 0.026f, 0.015f, 0.010f, 0.9f, 0.38f, 0.016f, shelfBend * 0.3f, 0.0f, 0.49f, 0.90f, 7, 3, 2, true, false, true, true});
    addStratum({1.26f, -0.10f, 0.29f, 0.31f, -0.19f, 0.20f, -0.08f, 0.13f, 0.022f, 0.024f, 0.015f, 0.008f, 0.85f, 0.40f, 0.015f, shelfBend * 0.3f, 0.0f, 0.43f, 0.91f, 7, 3, 2, true, false, true, true});

    // Back-slope secondary rock ribs for 360-degree silhouette detail
    addStratum({-0.55f, -0.45f, 0.38f, 0.18f, -0.18f, 0.16f, 0.03f, 0.14f, 0.020f, 0.020f, 0.012f, 0.008f, 0.8f, 0.40f, 0.012f, 0.0f, 0.0f, 0.34f, 0.92f, 6, 2, 2, true, false, true, true});
    addStratum({0.48f, -0.44f, 0.32f, 0.17f, -0.18f, 0.15f, -0.03f, 0.14f, 0.018f, 0.020f, 0.012f, 0.008f, 0.8f, 0.40f, 0.012f, 0.0f, 0.0f, 0.30f, 0.93f, 6, 2, 2, true, false, true, true});

    // Partially spalled wedges clinging right to the fractured front face (+Z)
    for (int i = 0; i < 4; ++i) {
        float wx = (i < 3) ? (fx[i] + r.r(-0.10f, 0.10f)) : r.r(-1.18f, 1.10f);
        float wz = r.r(0.30f, 0.39f);
        float hw = r.r(0.11f, 0.19f);
        float hd = r.r(0.06f, 0.09f);
        float wy = r.r(0.14f, 0.25f);
        m.X = X0 * mTrans(vec3{wx, wy, wz})
                 * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, r.r(-0.22f, 0.22f)))
                 * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, r.r(0.12f, 0.30f)));
        addStratum({0.0f, 0.0f, hw, hd, -0.16f, r.r(0.04f, 0.12f), 0.0f, 0.05f, 0.014f, 0.016f, -0.008f, 0.006f, 0.7f, 0.28f, 0.008f, 0.0f, 0.0f, r.r(0.50f, 0.86f), r.r(0.84f, 0.92f), 4, 2, 2, true, true, false, false});
        m.X = X0;
    }

    // Detached tilted spalled sandstone slabs resting in front of the fracture notches
    const float slabX[7] = {
        fx[0] + r.r(-0.08f, 0.08f),
        fx[1] + r.r(-0.09f, 0.09f),
        fx[2] + r.r(-0.08f, 0.08f),
        r.r(-1.26f, -0.96f),
        r.r(-0.46f, -0.24f),
        r.r(0.24f, 0.44f),
        r.r(0.98f, 1.24f)
    };
    for (int i = 0; i < 7; ++i) {
        float hx = r.r(0.10f, 0.21f);
        float hz = r.r(0.065f, 0.105f);
        float th = r.r(0.055f, 0.095f);
        float yaw = r.r(-0.42f, 0.42f);
        float tiltX = r.r(0.18f, 0.42f);
        float tiltZ = r.r(-0.14f, 0.14f);
        float maxZOff = hz * std::cos(tiltX) + th * 0.5f * std::sin(tiltX) + hx * std::fabs(std::sin(yaw)) * 0.6f;
        float zCenter = clampf(r.r(0.41f, 0.53f), 0.39f, 0.67f - maxZOff);
        float xCenter = clampf(slabX[i], -1.55f + hx, 1.55f - hx);
        float yCenter = r.r(0.00f, 0.032f);

        m.X = X0 * mTrans(vec3{xCenter, yCenter, zCenter})
                 * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw))
                 * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, tiltX))
                 * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, tiltZ));
        addStratum({0.0f, 0.0f, hx, hz, -th * 0.62f, th * 0.50f, r.r(-0.04f, 0.04f), r.r(-0.04f, 0.04f), 0.012f, 0.014f, -0.008f, 0.005f, 0.8f, 0.24f, 0.006f, 0.0f, 0.0f, r.r(0.44f, 0.90f), r.r(0.84f, 0.94f), 5, 2, 2, true, true, false, false});
        m.X = X0;
    }

    // Angular broken sandstone scree chips (front talus + sparse sides/back)
    for (int i = 0; i < 16; ++i) {
        vec3 p;
        if (i < 11) {
            p.x = (i < 3) ? (fx[i] + r.r(-0.18f, 0.18f)) : r.r(-1.38f, 1.38f);
            p.z = r.r(0.36f, 0.62f);
        } else if (i < 14) {
            float side = (i % 2 == 0) ? -1.0f : 1.0f;
            p.x = side * r.r(1.24f, 1.50f);
            p.z = r.r(-0.26f, 0.34f);
        } else {
            p.x = r.r(-0.95f, 0.95f);
            p.z = r.r(-0.62f, -0.50f);
        }
        float rx = r.r(0.036f, 0.082f);
        float rz = r.r(0.030f, 0.068f);
        float hh = r.r(0.026f, 0.056f);
        p.y = hh * r.r(0.02f, 0.24f);
        addChip(p, rx, rz, hh, r.r(0.0f, TAU), r.r(-0.30f, 0.30f), r.r(-0.28f, 0.28f), r.r(0.10f, 0.92f));
    }

    // Smooth wind-rounded sandstone pebbles/cobbles grounded in sand
    for (int i = 0; i < 10; ++i) {
        float rx = r.r(0.028f, 0.062f);
        float rz = r.r(0.024f, 0.054f);
        float ry = r.r(0.016f, 0.036f);
        float rMax = std::max(rx, rz);
        vec3 p;
        if (i < 7) {
            p.x = r.r(-1.34f, 1.34f);
            p.z = clampf(r.r(0.40f, 0.64f), 0.38f, 0.67f - rMax);
        } else {
            p.x = r.r(-1.05f, 1.05f);
            p.z = clampf(r.r(-0.63f, -0.52f), -0.67f + rMax, -0.48f);
        }
        p.x = clampf(p.x, -1.56f + rMax, 1.56f - rMax);
        p.y = ry * r.r(0.12f, 0.36f);

        m.st = S(mixCol(r.r(0.18f, 0.88f)), M_ROCK, r.r(0.84f, 0.96f), 0.0f, 0.0f);
        m.X = X0 * mTrans(p) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, r.r(0.0f, TAU)))
                 * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, r.r(-0.20f, 0.20f)));
        m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{rx, ry, rz}, 8, 5);
        m.X = X0;
    }

    m.X = X0;
}

static void dsDryGrass(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsDryGrass>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);

    auto makeCol = [](float mixT, float shade) -> int {
        const float cr = clampf(lerp(125.0f, 184.0f, mixT) * shade, 0.0f, 255.0f);
        const float cg = clampf(lerp(127.0f, 162.0f, mixT) * shade, 0.0f, 255.0f);
        const float cb = clampf(lerp(78.0f, 106.0f, mixT) * shade, 0.0f, 255.0f);
        return ((int)cr << 16) | ((int)cg << 8) | (int)cb;
    };

    struct SubClump { float x, z; };
    const int nClumps = 4;
    SubClump clumps[nClumps];
    clumps[0] = {r.r(-0.025f, 0.025f), r.r(-0.025f, 0.025f)};
    const float clumpBaseAz = r.r(0.0f, TAU);
    for (int c = 1; c < nClumps; ++c) {
        const float ca = clumpBaseAz + (float)(c - 1) * (TAU / 3.0f) + r.r(-0.45f, 0.45f);
        const float cd = r.r(0.052f, 0.092f);
        clumps[c] = {std::cos(ca) * cd, std::sin(ca) * cd};
    }

    const float windAz = r.r(0.0f, TAU);
    const vec3 windDir = {std::cos(windAz), 0.0f, std::sin(windAz)};
    const float windPull = r.r(0.035f, 0.085f);

    const int tierCount[3] = {56, 72, 52};
    const int tierSegs[3] = {4, 5, 5};
    const float maxR = 0.440f;
    const float maxY = 0.596f;
    int seedHeadsUsed = 0;

    for (int tier = 0; tier < 3; ++tier) {
        const int count = tierCount[tier];
        const int nSeg = tierSegs[tier];

        for (int b = 0; b < count; ++b) {
            const SubClump &cl = clumps[r.i(nClumps)];
            const float localAz = r.r(0.0f, TAU);
            float localR = 0.0f;
            float bladeLen = 0.0f;
            float tilt0 = 0.0f;
            float droopBase = 0.0f;
            float droopGain = 0.0f;
            float baseHW = 0.0f;
            float kinkChance = 0.0f;
            float colorMix = 0.0f;
            float shade = 1.0f;

            if (tier == 0) {
                localR = std::sqrt(r.r(0.04f, 1.0f)) * 0.115f;
                bladeLen = r.r(0.19f, 0.33f);
                tilt0 = r.r(0.46f, 1.10f);
                droopBase = r.r(0.08f, 0.18f);
                droopGain = r.r(0.04f, 0.09f);
                baseHW = r.r(0.0048f, 0.0082f);
                kinkChance = 0.20f;
                colorMix = r.r(0.0f, 0.72f);
                shade = r.r(0.78f, 0.94f);
            } else if (tier == 1) {
                localR = std::sqrt(r.r(0.02f, 1.0f)) * 0.095f;
                bladeLen = r.r(0.34f, 0.50f);
                tilt0 = r.r(0.24f, 0.64f);
                droopBase = r.r(0.06f, 0.15f);
                droopGain = r.r(0.04f, 0.08f);
                baseHW = r.r(0.0058f, 0.0096f);
                kinkChance = 0.30f;
                colorMix = r.r(0.08f, 0.94f);
                shade = r.r(0.86f, 1.00f);
            } else {
                localR = std::sqrt(r.r(0.0f, 1.0f)) * 0.072f;
                bladeLen = r.r(0.50f, 0.64f);
                tilt0 = r.r(0.08f, 0.34f);
                droopBase = r.r(0.04f, 0.11f);
                droopGain = r.r(0.03f, 0.07f);
                baseHW = r.r(0.0064f, 0.0102f);
                kinkChance = 0.36f;
                colorMix = r.r(0.28f, 1.00f);
                shade = r.r(0.92f, 1.04f);
            }

            vec3 root = {cl.x + std::cos(localAz) * localR, -0.005f, cl.z + std::sin(localAz) * localR};
            const float rootLen = std::sqrt(root.x * root.x + root.z * root.z);
            if (rootLen > 0.165f) {
                const float rs = 0.165f / rootLen;
                root.x *= rs;
                root.z *= rs;
            }

            float azim = (rootLen > 0.006f) ? std::atan2(root.z, root.x) : r.r(0.0f, TAU);
            azim += r.r(-0.62f, 0.62f);

            const bool kinked = r.chance(kinkChance);
            const int kinkSeg = kinked ? (1 + r.i(nSeg - 2)) : -1;
            const float roll0 = r.r(-0.85f, 0.85f);
            const float twistRate = r.r(-0.65f, 0.65f);
            const float segLen = bladeLen / (float)nSeg;
            const float rough = r.r(0.76f, 0.94f);
            const int col = makeCol(colorMix, shade);

            std::vector<vec3> pts(nSeg + 1);
            std::vector<vec3> dirs(nSeg + 1);
            std::vector<vec3> lPts(nSeg + 1);
            std::vector<vec3> rPts(nSeg + 1);

            vec3 pos = root;
            float tilt = tilt0;
            vec3 prevSide = {-std::sin(azim), 0.0f, std::cos(azim)};

            for (int i = 0; i <= nSeg; ++i) {
                const float u = (float)i / (float)nSeg;
                vec3 dir = {
                    std::sin(tilt) * std::cos(azim),
                    std::cos(tilt),
                    std::sin(tilt) * std::sin(azim)
                };
                if (i > 0) {
                    dir = norm(dir + windDir * (windPull * u));
                }

                vec3 side0 = {-std::sin(azim), 0.0f, std::cos(azim)};
                vec3 fwd0 = cross(side0, dir);
                const float fl = len(fwd0);
                fwd0 = (fl > 1e-4f) ? (fwd0 / fl) : vec3{1.0f, 0.0f, 0.0f};
                const float ang = roll0 + twistRate * u;
                vec3 side = norm(side0 * std::cos(ang) + fwd0 * std::sin(ang));
                if (i > 0 && dot(side, prevSide) < 0.0f) {
                    side = side * -1.0f;
                }
                prevSide = side;

                float taper = (1.0f - u * u) * 0.72f + (1.0f - u) * 0.28f;
                if (i == kinkSeg) {
                    taper *= 0.62f;
                }
                const float hw = std::max(0.0007f, baseHW * taper);

                vec3 clPos = pos;
                if (i > 0) {
                    clPos.y = clampf(clPos.y, 0.003f, maxY);
                    const float pr = std::sqrt(clPos.x * clPos.x + clPos.z * clPos.z);
                    if (pr > maxR) {
                        const float ps = maxR / pr;
                        clPos.x *= ps;
                        clPos.z *= ps;
                    }
                }

                pts[i] = clPos;
                dirs[i] = dir;
                lPts[i] = clPos - side * hw;
                rPts[i] = clPos + side * hw;

                if (i < nSeg) {
                    if (i == kinkSeg) {
                        tilt = std::min(tilt + r.r(0.75f, 1.38f), 2.30f);
                        azim += r.r(-0.55f, 0.55f);
                        dir = {
                            std::sin(tilt) * std::cos(azim),
                            std::cos(tilt),
                            std::sin(tilt) * std::sin(azim)
                        };
                    }
                    const float stepScale = (kinked && i >= kinkSeg) ? r.r(0.85f, 1.05f) : 1.0f;
                    pos = clPos + dir * (segLen * stepScale);
                    tilt = std::min(tilt + droopBase + droopGain * (float)i, 2.28f);
                }
            }

            m.st = S(col, M_PLAIN, rough, 0.0f, 0.0f);
            for (int i = 0; i < nSeg; ++i) {
                m.quad(lPts[i], rPts[i], rPts[i + 1], lPts[i + 1]);
                m.quad(lPts[i + 1], rPts[i + 1], rPts[i], lPts[i]);
            }

            if (tier == 2 && !kinked && seedHeadsUsed < 16 && r.chance(0.45f)) {
                ++seedHeadsUsed;
                const int seedCol = makeCol(clampf(colorMix + r.r(0.10f, 0.25f), 0.55f, 1.0f), r.r(0.95f, 1.03f));
                m.st = S(seedCol, M_PLAIN, r.r(0.80f, 0.94f), 0.0f, 0.0f);
                for (int s = 0; s < 2; ++s) {
                    const int node = nSeg - 2 + s;
                    const float sign = (s == 0) ? 1.0f : -1.0f;
                    const vec3 anchor = pts[node];
                    vec3 hSide = norm(rPts[node] - lPts[node]);
                    vec3 hDir = norm(dirs[node] + hSide * (sign * r.r(0.32f, 0.55f)) + vec3{0.0f, 0.08f, 0.0f});
                    vec3 hTip = anchor + hDir * r.r(0.032f, 0.050f);
                    hTip.y = clampf(hTip.y, 0.01f, maxY);
                    const float tr = std::sqrt(hTip.x * hTip.x + hTip.z * hTip.z);
                    if (tr > maxR) {
                        const float ts = maxR / tr;
                        hTip.x *= ts;
                        hTip.z *= ts;
                    }
                    const vec3 wVec = norm(cross(hDir, hSide));
                    const float wBase = r.r(0.0028f, 0.0044f);
                    const float wTip = 0.0007f;
                    const vec3 bL = anchor - wVec * wBase;
                    const vec3 bR = anchor + wVec * wBase;
                    const vec3 tL = hTip - wVec * wTip;
                    const vec3 tR = hTip + wVec * wTip;
                    m.quad(bL, bR, tR, tL);
                    m.quad(tL, tR, bR, bL);
                }
            }
        }
    }

    m.X = X0;
}

static void dsTrackLinks(MB &m) {
  if (NightMesh::append<grid_placed_dsTrackLinks>(m, 123u)) return;
  const mat4 X0 = m.X;
  Rng r(74291);

  auto mixCol = [](int a, int b, float t) -> int {
    t = clampf(t, 0.0f, 1.0f);
    int ar = (a >> 16) & 255, ag = (a >> 8) & 255, ab = a & 255;
    int br = (b >> 16) & 255, bg = (b >> 8) & 255, bb = b & 255;
    int rr = (int)(ar + (br - ar) * t + 0.5f);
    int rg = (int)(ag + (bg - ag) * t + 0.5f);
    int rb = (int)(ab + (bb - ab) * t + 0.5f);
    return (rr << 16) | (rg << 8) | rb;
  };

  auto rotYP = [](vec3 v, float yaw, float pitch) -> vec3 {
    float cp = std::cos(pitch), sp = std::sin(pitch);
    float cy = std::cos(yaw), sy = std::sin(yaw);
    float x1 = v.x * cp - v.y * sp;
    float y1 = v.x * sp + v.y * cp;
    return {x1 * cy + v.z * sy, y1, -x1 * sy + v.z * cy};
  };

  auto extrudeZChamfer = [&](float hx, float hy, float ch, float z0, float z1,
                             int bodyCol, float bodyR, float bodyM,
                             int edgeCol, float edgeR, float edgeM) {
    vec2 p[8] = {
      { hx - ch, -hy}, { hx, -hy + ch}, { hx, hy - ch}, { hx - ch, hy},
      {-hx + ch,  hy}, {-hx,  hy - ch}, {-hx, -hy + ch}, {-hx + ch, -hy}
    };
    for (int i = 0; i < 8; ++i) {
      int j = (i + 1) & 7;
      bool isBevel = (i % 2 == 0);
      m.st = isBevel ? S(edgeCol, M_METAL, edgeR, 0.0f, edgeM)
                     : S(bodyCol, M_METAL, bodyR, 0.0f, bodyM);
      m.quad({p[i].x, p[i].y, z0}, {p[j].x, p[j].y, z0},
             {p[j].x, p[j].y, z1}, {p[i].x, p[i].y, z1});
    }
    m.st = S(bodyCol, M_METAL, bodyR, 0.0f, bodyM);
    auto v = [&](int k, float z) -> vec3 { return {p[k].x, p[k].y, z}; };
    m.quad(v(7, z1), v(0, z1), v(1, z1), v(6, z1));
    m.quad(v(6, z1), v(1, z1), v(2, z1), v(5, z1));
    m.quad(v(5, z1), v(2, z1), v(3, z1), v(4, z1));
    m.quad(v(6, z0), v(1, z0), v(0, z0), v(7, z0));
    m.quad(v(5, z0), v(2, z0), v(1, z0), v(6, z0));
    m.quad(v(4, z0), v(3, z0), v(2, z0), v(5, z0));
  };

  auto frust4 = [&](float cx, float cz, float hx0, float hz0, float hx1, float hz1,
                    float y0, float y1, bool drawTop, bool drawBot) {
    vec3 b[4] = {
      {cx - hx0, y0, cz - hz0}, {cx - hx0, y0, cz + hz0},
      {cx + hx0, y0, cz + hz0}, {cx + hx0, y0, cz - hz0}
    };
    vec3 t[4] = {
      {cx - hx1, y1, cz - hz1}, {cx - hx1, y1, cz + hz1},
      {cx + hx1, y1, cz + hz1}, {cx + hx1, y1, cz - hz1}
    };
    for (int i = 0; i < 4; ++i) {
      int j = (i + 1) & 3;
      m.quad(b[i], b[j], t[j], t[i]);
    }
    if (drawTop) m.quad(t[0], t[1], t[2], t[3]);
    if (drawBot) m.quad(b[3], b[2], b[1], b[0]);
  };

  auto octPad = [&](float cx, float cz, float hx, float hz, float ch,
                    float yBot, float yTop, float shrink) {
    float bx = hx - shrink, bz = hz - shrink, bc = std::max(0.004f, ch - shrink * 0.4f);
    vec3 b[8] = {
      {cx - bx,      yBot, cz - bz + bc}, {cx - bx,      yBot, cz + bz - bc},
      {cx - bx + bc, yBot, cz + bz},      {cx + bx - bc, yBot, cz + bz},
      {cx + bx,      yBot, cz + bz - bc}, {cx + bx,      yBot, cz - bz + bc},
      {cx + bx - bc, yBot, cz - bz},      {cx - bx + bc, yBot, cz - bz}
    };
    vec3 t[8] = {
      {cx - hx,      yTop, cz - hz + ch}, {cx - hx,      yTop, cz + hz - ch},
      {cx - hx + ch, yTop, cz + hz},      {cx + hx - ch, yTop, cz + hz},
      {cx + hx,      yTop, cz + hz - ch}, {cx + hx,      yTop, cz - hz + ch},
      {cx + hx - ch, yTop, cz - hz},      {cx - hx + ch, yTop, cz - hz}
    };
    for (int i = 0; i < 8; ++i) {
      int j = (i + 1) & 7;
      m.quad(b[i], b[j], t[j], t[i]);
    }
    m.quad(b[5], b[4], b[1], b[0]);
    m.quad(b[4], b[3], b[2], b[1]);
    m.quad(b[6], b[5], b[0], b[7]);
  };

  auto guideHorn = [&](float tiltX, float hScale, int baseCol, int rustCol, int bareCol) {
    m.st = S(baseCol, M_METAL, 0.72f, 0.0f, 0.48f);
    frust4(0.0f, 0.0f, 0.051f, 0.036f, 0.044f, 0.025f, 0.015f, 0.034f, true, false);
    float y0 = 0.028f, y1 = 0.118f * hScale;
    float bx = 0.044f, bz = 0.025f, bcx = 0.010f, bcz = 0.007f;
    float tx = 0.021f, tz = 0.0095f, tcx = 0.005f, tcz = 0.003f;
    vec3 b[8] = {
      {-bx,       y0, -bz + bcz}, {-bx,       y0,  bz - bcz},
      {-bx + bcx, y0,  bz},       { bx - bcx, y0,  bz},
      { bx,       y0,  bz - bcz}, { bx,       y0, -bz + bcz},
      { bx - bcx, y0, -bz},       {-bx + bcx, y0, -bz}
    };
    vec3 t[8] = {
      {tiltX - tx,       y1, -tz + tcz}, {tiltX - tx,       y1,  tz - tcz},
      {tiltX - tx + tcx, y1,  tz},       {tiltX + tx - tcx, y1,  tz},
      {tiltX + tx,       y1,  tz - tcz}, {tiltX + tx,       y1, -tz + tcz},
      {tiltX + tx - tcx, y1, -tz},       {tiltX - tx + tcx, y1, -tz}
    };
    for (int i = 0; i < 8; ++i) {
      int j = (i + 1) & 7;
      if (i == 2 || i == 6) {
        m.st = S(bareCol, M_METAL, 0.46f, 0.0f, 0.87f);
      } else if (i == 0 || i == 4) {
        m.st = S(rustCol, M_METAL, 0.84f, 0.0f, 0.18f);
      } else {
        m.st = S(mixCol(baseCol, bareCol, 0.55f), M_METAL, 0.52f, 0.0f, 0.78f);
      }
      m.quad(b[i], b[j], t[j], t[i]);
    }
    m.st = S(bareCol, M_METAL, 0.45f, 0.0f, 0.90f);
    m.cyl({tiltX - 0.0205f, y1, 0.0f}, {tiltX + 0.0205f, y1, 0.0f},
          0.0098f, 0.0098f, 6, true);
  };

  const int N = 16;
  const float L = 0.155f;
  const float HL = L * 0.5f;
  const float alphaDeg[N] = {
    -2.0f, 0.5f, 5.5f, 9.5f, 7.5f, 1.5f, -5.0f, -9.5f,
    -6.0f, -0.5f, 7.5f, 17.5f, 30.0f, 46.0f, 64.0f, 82.0f
  };

  std::vector<vec3> pins(N + 1);
  pins[0] = {0.0f, 0.0f, 0.0f};
  std::vector<float> yaw(N), pitch(N);
  std::vector<float> padDepthL(N), padDepthR(N);
  for (int i = 0; i < N; ++i) {
    pitch[i] = (alphaDeg[i] + r.r(-0.7f, 0.7f)) * (PI / 180.0f);
    yaw[i] = 0.018f * std::sin(i * 0.44f) + r.r(-0.002f, 0.002f);
    vec3 d = rotYP({1.0f, 0.0f, 0.0f}, yaw[i], pitch[i]);
    pins[i + 1] = pins[i] + d * L;
    padDepthL[i] = 0.026f + r.r(-0.004f, 0.002f);
    padDepthR[i] = 0.026f + r.r(-0.004f, 0.002f);
  }
  padDepthL[4] = 0.019f;
  padDepthR[11] = 0.020f;

  // Ground and center from actual link extremes
  float minX = 1e9f, maxX = -1e9f, minY = 1e9f, minZ = 1e9f, maxZ = -1e9f;
  for (int i = 0; i < N; ++i) {
    vec3 c = (pins[i] + pins[i + 1]) * 0.5f;
    float xs[2] = {-0.0775f, 0.0775f};
    float ys[4] = {-0.019f - padDepthL[i], -0.019f - padDepthR[i], -0.027f, 0.022f};
    float zs[2] = {-0.268f, 0.268f};
    for (int ix = 0; ix < 2; ++ix)
      for (int iy = 0; iy < 4; ++iy)
        for (int iz = 0; iz < 2; ++iz) {
          float lx = (iy >= 2) ? xs[ix] : (xs[ix] * 0.70f);
          float lz = (iy >= 2) ? zs[iz] : (zs[iz] * 0.76f);
          vec3 w = c + rotYP({lx, ys[iy], lz}, yaw[i], pitch[i]);
          minX = std::min(minX, w.x); maxX = std::max(maxX, w.x);
          minY = std::min(minY, w.y);
          minZ = std::min(minZ, w.z); maxZ = std::max(maxZ, w.z);
        }
  }
  vec3 shift = {-(minX + maxX) * 0.5f, -minY, -(minZ + maxZ) * 0.5f};
  for (int k = 0; k <= N; ++k) pins[k] += shift;

  // Knuckle Z intervals (3 rear, 2 front, alternating interlock)
  const float rBands[3][2] = {{-0.240f, -0.156f}, {-0.053f, 0.053f}, {0.156f, 0.240f}};
  const float fBands[2][2] = {{-0.153f, -0.056f}, {0.056f, 0.153f}};

  for (int i = 0; i < N; ++i) {
    vec3 c = (pins[i] + pins[i + 1]) * 0.5f;
    m.X = X0 * mTrans(c) * mQuat(qaxis({0, 1, 0}, yaw[i])) * mQuat(qaxis({0, 0, 1}, pitch[i]));

    float rustT = clampf(0.18f + 0.55f * r.r(0.0f, 1.0f) + (i > 11 ? 0.15f : 0.0f), 0.0f, 1.0f);
    int steelDark = mixCol(0x3D3936, 0x4E4842, r.r(0.0f, 1.0f));
    int rustMid = mixCol(0x5B3624, 0x7E4B2E, rustT);
    int bodyCol = mixCol(steelDark, rustMid, 0.35f + 0.35f * rustT);
    int bareCol = mixCol(0x76736E, 0x8F8B83, r.r(0.0f, 1.0f));
    int rubColL = mixCol(0x232220, 0x35302B, r.r(0.0f, 1.0f));
    int rubColR = mixCol(0x232220, 0x35302B, r.r(0.0f, 1.0f));

    // Main chamfered cast-steel shoe plate
    extrudeZChamfer(0.068f, 0.019f, 0.0055f, -0.238f, 0.238f,
                    bodyCol, clampf(0.68f + rustT * 0.16f, 0.45f, 0.94f),
                    clampf(0.54f - rustT * 0.28f, 0.16f, 0.72f),
                    mixCol(bodyCol, bareCol, 0.62f), 0.48f, 0.78f);

    // Interlocking cylindrical hinge knuckles (cap exposed broken-end knuckles)
    for (int k = 0; k < 3; ++k) {
      int kCol = mixCol(steelDark, rustMid, r.r(0.25f, 0.80f));
      m.st = S(kCol, M_METAL, r.r(0.68f, 0.88f), 0.0f, r.r(0.20f, 0.48f));
      m.cyl({-HL, 0.0f, rBands[k][0]}, {-HL, 0.0f, rBands[k][1]},
            0.0205f, 0.0205f, 8, (i == 0));
    }
    for (int k = 0; k < 2; ++k) {
      int kCol = mixCol(steelDark, rustMid, r.r(0.25f, 0.80f));
      m.st = S(kCol, M_METAL, r.r(0.68f, 0.88f), 0.0f, r.r(0.20f, 0.48f));
      m.cyl({HL, 0.0f, fBands[k][0]}, {HL, 0.0f, fBands[k][1]},
            0.0205f, 0.0205f, 8, (i == N - 1));
    }

    // Two worn bare-metal roadwheel trackway strips
    for (int s = -1; s <= 1; s += 2) {
      float zc = s * 0.114f;
      m.st = S(mixCol(bareCol, rustMid, 0.12f), M_METAL, 0.46f, 0.0f, 0.86f);
      frust4(0.0f, zc, 0.056f, 0.065f, 0.049f, 0.059f, 0.017f, 0.0255f, true, false);
    }

    // Two outer shoulder ribs + forged bolt heads
    for (int s = -1; s <= 1; s += 2) {
      float zc = s * 0.214f;
      m.st = S(mixCol(bodyCol, rustMid, 0.48f), M_METAL, 0.78f, 0.0f, 0.34f);
      frust4(0.0f, zc, 0.052f, 0.020f, 0.045f, 0.015f, 0.017f, 0.028f, true, false);
      m.st = S(mixCol(steelDark, bareCol, 0.45f), M_METAL, 0.50f, 0.0f, 0.78f);
      frust4(r.r(-0.008f, 0.008f), zc, 0.012f, 0.010f, 0.009f, 0.008f, 0.025f, 0.036f, true, false);
    }

    // Central guide horn (Fuehrungszahn)
    guideHorn(r.r(-0.002f, 0.002f), r.r(0.96f, 1.03f), bodyCol, rustMid, bareCol);

    // Dual vulcanized rubber pads (Gummipolster) on underside
    m.st = S(rubColL, M_RUBBER, r.r(0.87f, 0.94f), 0.0f, 0.0f);
    octPad(0.0f, -0.125f, 0.048f, 0.078f, 0.014f, -0.019f - padDepthL[i], -0.015f,
           (i == 4) ? 0.010f : 0.006f);
    m.st = S(rubColR, M_RUBBER, r.r(0.87f, 0.94f), 0.0f, 0.0f);
    octPad(0.0f, 0.125f, 0.048f, 0.078f, 0.014f, -0.019f - padDepthR[i], -0.015f,
           (i == 11) ? 0.010f : 0.006f);

    // Underside front/back forged steel grouser cleat bars
    for (int s = -1; s <= 1; s += 2) {
      float xc = s * 0.056f;
      m.st = S(mixCol(bodyCol, bareCol, 0.50f), M_METAL, 0.52f, 0.0f, 0.72f);
      frust4(xc, 0.0f, 0.010f, 0.228f, 0.008f, 0.222f, -0.027f, -0.015f, false, true);
    }
  }

  // Hinge pins (Bolzen) and outer end-connector clamping collars
  for (int k = 0; k <= N; ++k) {
    float pyaw = (k == 0) ? yaw[0] : (k == N ? yaw[N - 1] : 0.5f * (yaw[k - 1] + yaw[k]));
    m.X = X0 * mTrans(pins[k]) * mQuat(qaxis({0, 1, 0}, pyaw));

    float zOff = (k == N) ? 0.010f : r.r(-0.0018f, 0.0018f);
    int pinCol = mixCol(0x464340, 0x7E7A73, (k == 0 || k == N) ? 0.55f : r.r(0.15f, 0.45f));
    m.st = S(pinCol, M_METAL, 0.47f, 0.0f, 0.84f);
    m.cyl({0.0f, 0.0f, -0.268f + zOff}, {0.0f, 0.0f, 0.268f + zOff},
          0.0115f, 0.0115f, 8, true);

    for (int side = -1; side <= 1; side += 2) {
      if (k == N && side == -1) continue; // snapped-off missing end collar
      int cCol = mixCol(0x4A3A30, 0x72452B, r.r(0.25f, 0.85f));
      m.st = S(cCol, M_METAL, r.r(0.68f, 0.86f), 0.0f, r.r(0.22f, 0.50f));
      float zc = side * 0.2525f + zOff * 0.35f;
      frust4(0.0f, zc, 0.0195f, 0.0115f, 0.0170f, 0.0105f, -0.019f, 0.019f, true, true);
    }
  }

  m.X = X0;
}

static void dsHeavyGun(MB &m) {
  if (NightMesh::append<grid_placed_dsHeavyGun>(m, 123u)) return;
  const mat4 X0 = m.X;
  Rng r(1942);
  const float yb = 0.518f;

  // Materialpalette (Rauheit >= 0.45)
  auto gunDark  = S(0x2c3031, M_METAL,  0.52f, 0.0f, 0.72f);
  auto gunPark  = S(0x3a3f3a, M_METAL,  0.56f, 0.0f, 0.58f);
  auto gunWorn  = S(0x525758, M_METAL,  0.46f, 0.0f, 0.84f);
  auto gunHeat  = S(0x2f2b2d, M_METAL,  0.50f, 0.0f, 0.82f);
  auto boreBlk  = S(0x111214, M_PLAIN,  0.94f, 0.0f, 0.05f);
  auto odPaint  = S(0x444b36, M_METAL,  0.68f, 0.0f, 0.24f);
  auto odDark   = S(0x353b2b, M_METAL,  0.72f, 0.0f, 0.20f);
  auto odBox    = S(0x3d4430, M_METAL,  0.66f, 0.0f, 0.26f);
  auto rustCol  = S(0x5a3724, M_METAL,  0.88f, 0.0f, 0.18f);
  auto dirtCol  = S(0x5c4f3d, M_STONE,  0.90f, 0.0f, 0.04f);
  auto woodGrip = S(0x4e301d, M_WOOD,   0.68f, 0.0f, 0.04f);
  auto woodDark = S(0x3a2315, M_WOOD,   0.74f, 0.0f, 0.03f);
  auto brassCol = S(0xc9a34a, M_METAL,  0.45f, 0.0f, 0.88f);
  auto coppCol  = S(0xb56d3c, M_METAL,  0.46f, 0.0f, 0.85f);
  auto linkBlk  = S(0x26282c, M_METAL,  0.60f, 0.0f, 0.68f);
  auto screwStl = S(0x74797e, M_METAL,  0.45f, 0.0f, 0.88f);
  auto gripRub  = S(0x232426, M_RUBBER, 0.86f, 0.0f, 0.04f);

  // Geometrie-Helfer fuer echte Wandstaerke an Rohren/Ringen
  auto cPt = [&](float x, float ang, float rad) {
    return vec3{x, yb + rad * std::sin(ang), rad * std::cos(ang)};
  };
  auto qOut = [&](float x0, float x1, float a0, float a1, float rad) {
    m.quad(cPt(x0, a0, rad), cPt(x1, a0, rad), cPt(x1, a1, rad), cPt(x0, a1, rad));
  };
  auto qIn = [&](float x0, float x1, float a0, float a1, float rad) {
    m.quad(cPt(x0, a0, rad), cPt(x0, a1, rad), cPt(x1, a1, rad), cPt(x1, a0, rad));
  };
  auto qCapX = [&](float x, float a0, float a1, float r0, float r1, bool posX) {
    if (posX) m.quad(cPt(x, a0, r0), cPt(x, a1, r0), cPt(x, a1, r1), cPt(x, a0, r1));
    else      m.quad(cPt(x, a0, r0), cPt(x, a0, r1), cPt(x, a1, r1), cPt(x, a1, r0));
  };
  auto qWallA = [&](float x0, float x1, float a, float r0, float r1, bool posA) {
    if (posA) m.quad(cPt(x0, a, r0), cPt(x0, a, r1), cPt(x1, a, r1), cPt(x1, a, r0));
    else      m.quad(cPt(x0, a, r0), cPt(x1, a, r0), cPt(x1, a, r1), cPt(x0, a, r1));
  };
  auto rivet = [&](vec3 p, vec3 n, float rad, float h) {
    float jitter = r.r(-0.0004f, 0.0005f);
    m.cyl(p - n * 0.0012f, p + n * (h + jitter), rad, rad * 0.68f, 6, true);
  };
  auto roundAt = [&](vec3 base, bool fullLink) {
    // .50 BMG Patrone entlang +X, Gesamtlänge 0.136 m
    m.st = brassCol;
    m.cyl(base + vec3{-0.068f, 0.0f, 0.0f}, base + vec3{-0.064f, 0.0f, 0.0f}, 0.0098f, 0.0098f, 7, true);
    m.cyl(base + vec3{-0.062f, 0.0f, 0.0f}, base + vec3{ 0.015f, 0.0f, 0.0f}, 0.0099f, 0.0090f, 7, true);
    m.cyl(base + vec3{ 0.015f, 0.0f, 0.0f}, base + vec3{ 0.030f, 0.0f, 0.0f}, 0.0090f, 0.0067f, 7, false);
    m.st = coppCol;
    m.cyl(base + vec3{ 0.030f, 0.0f, 0.0f}, base + vec3{ 0.052f, 0.0f, 0.0f}, 0.0065f, 0.0044f, 7, false);
    m.cyl(base + vec3{ 0.052f, 0.0f, 0.0f}, base + vec3{ 0.068f, 0.0f, 0.0f}, 0.0044f, 0.0008f, 7, true);
    if (fullLink) {
      m.st = linkBlk;
      m.cyl(base + vec3{-0.034f, 0.0f, 0.0f}, base + vec3{-0.014f, 0.0f, 0.0f}, 0.0114f, 0.0114f, 7, false);
      m.cyl(base + vec3{-0.006f, 0.0f, 0.0f}, base + vec3{ 0.012f, 0.0f, 0.0f}, 0.0110f, 0.0110f, 7, false);
    }
  };

  // =========================================================================
  // 1. M3-DREIBEIN MIT TELLERFUESSEN, QUERBUEGEL & T&E-RICHTMECHANIK
  // =========================================================================
  const vec3 hub{ -0.22f, 0.340f, 0.0f };
  const vec3 feet[3] = {
    vec3{ 0.36f, 0.0f,  0.00f},
    vec3{-0.64f, 0.0f, -0.44f},
    vec3{-0.64f, 0.0f,  0.44f}
  };

  // Nabe / Zentralkopf
  m.st = odDark;
  m.cyl(vec3{-0.22f, 0.285f, 0.0f}, vec3{-0.22f, 0.305f, 0.0f}, 0.044f, 0.056f, 14, true);
  m.cyl(vec3{-0.22f, 0.305f, 0.0f}, vec3{-0.22f, 0.362f, 0.0f}, 0.058f, 0.055f, 14, true);
  m.st = gunWorn;
  m.cyl(vec3{-0.22f, 0.362f, 0.0f}, vec3{-0.22f, 0.376f, 0.0f}, 0.051f, 0.046f, 12, true);
  m.st = gunDark;
  m.cyl(vec3{-0.22f, 0.376f, 0.0f}, vec3{-0.22f, 0.422f, 0.0f}, 0.026f, 0.026f, 12, true);
  m.cyl(vec3{-0.22f, 0.394f, 0.0f}, vec3{-0.22f, 0.404f, 0.0f}, 0.032f, 0.032f, 10, true);

  // Beine + Tellerfuesse
  for (int i = 0; i < 3; ++i) {
    vec3 f = feet[i];
    vec3 hOff = norm(vec3{f.x - hub.x, 0.0f, f.z - hub.z});
    vec3 legTop = vec3{hub.x, 0.324f, hub.z} + hOff * 0.050f;
    vec3 legBot = vec3{f.x, 0.052f, f.z};
    vec3 legMid = lerp(legTop, legBot, 0.56f);
    vec3 side = norm(cross(vec3{0.0f, 1.0f, 0.0f}, hOff));

    // Gelenklasche an der Nabe
    m.st = odDark;
    m.cyl(legTop + side * (-0.026f), legTop + side * 0.026f, 0.023f, 0.023f, 10, true);
    m.st = gunWorn;
    m.cyl(legTop + side * (-0.031f), legTop + side * 0.031f, 0.009f, 0.009f, 8, true);

    // Teleskop-Bein (oberes Hüllrohr, Klemmschelle, unteres Innenrohr)
    m.st = odPaint;
    m.cyl(legTop, legMid, 0.0215f, 0.0205f, 10, true);
    m.st = gunDark;
    m.cyl(lerp(legTop, legBot, 0.52f), lerp(legTop, legBot, 0.60f), 0.0265f, 0.0255f, 10, true);
    m.cyl(legMid + side * 0.018f, legMid + side * 0.044f, 0.006f, 0.005f, 6, true);
    m.st = odDark;
    m.cyl(legMid, legBot, 0.0155f, 0.0150f, 10, true);

    // Knöchelgelenk & Tellerfuss (Unterkante exakt Y = 0.000)
    m.st = gunDark;
    m.cyl(legBot + side * (-0.018f), legBot + side * 0.018f, 0.015f, 0.015f, 8, true);
    m.st = odDark;
    m.cyl(vec3{f.x, 0.038f, f.z}, vec3{f.x, 0.056f, f.z}, 0.024f, 0.018f, 10, true);
    m.st = dirtCol;
    m.cyl(vec3{f.x, 0.000f, f.z}, vec3{f.x, 0.019f, f.z}, 0.074f, 0.069f, 14, true);
    m.st = odPaint;
    m.cyl(vec3{f.x, 0.019f, f.z}, vec3{f.x, 0.042f, f.z}, 0.069f, 0.028f, 14, true);
    m.st = rustCol;
    for (int rib = 0; rib < 3; ++rib) {
      float ra = rib * (TAU / 3.0f) + i * 0.7f + r.r(-0.08f, 0.08f);
      vec3 rd{std::cos(ra), 0.0f, std::sin(ra)};
      m.cyl(vec3{f.x, 0.037f, f.z} + rd * 0.022f, vec3{f.x, 0.019f, f.z} + rd * 0.064f, 0.0065f, 0.0045f, 6, true);
    }
  }

  // Gebogene Querschiene zwischen den Hinterbeinen
  const float tbT = 0.54f;
  vec3 lTop = vec3{hub.x, 0.324f, hub.z} + norm(vec3{feet[1].x - hub.x, 0.0f, feet[1].z - hub.z}) * 0.050f;
  vec3 rTop = vec3{hub.x, 0.324f, hub.z} + norm(vec3{feet[2].x - hub.x, 0.0f, feet[2].z - hub.z}) * 0.050f;
  vec3 lBar = lerp(lTop, vec3{feet[1].x, 0.052f, feet[1].z}, tbT);
  vec3 rBar = lerp(rTop, vec3{feet[2].x, 0.052f, feet[2].z}, tbT);
  std::vector<vec3> barPts;
  for (int i = 0; i <= 10; ++i) {
    float u = i / 10.0f;
    vec3 p = lerp(lBar, rBar, u);
    float arch = std::sin(u * PI);
    p.x -= arch * 0.058f;
    p.y -= arch * 0.006f;
    barPts.push_back(p);
  }
  m.st = odDark;
  m.tube(barPts, 0.0125f, 8);
  // Klemmschellen an beiden Hinterbeinen
  m.st = gunDark;
  m.cyl(lBar + vec3{0.0f, -0.018f, 0.0f}, lBar + vec3{0.0f, 0.018f, 0.0f}, 0.025f, 0.025f, 8, true);
  m.cyl(rBar + vec3{0.0f, -0.018f, 0.0f}, rBar + vec3{0.0f, 0.018f, 0.0f}, 0.025f, 0.025f, 8, true);

  // T&E Richtmechanik (Schlitten, Gewindespindel, Handraeder, Gabel)
  const float teX = barPts[5].x;
  const float teY = barPts[5].y;
  m.st = gunDark;
  m.roundBox(vec3{teX, teY, 0.0f}, vec3{0.026f, 0.024f, 0.032f}, 0.004f);
  m.cyl(vec3{teX, teY + 0.012f, 0.0f}, vec3{teX, 0.286f, 0.0f}, 0.018f, 0.018f, 10, true);
  m.st = screwStl;
  m.cyl(vec3{teX, 0.286f, 0.0f}, vec3{teX, 0.410f, 0.0f}, 0.0095f, 0.0095f, 10, true);
  // Handraeder
  m.st = gunWorn;
  m.cyl(vec3{teX, 0.242f, 0.0f}, vec3{teX, 0.258f, 0.0f}, 0.034f, 0.034f, 12, true);
  m.st = gripRub;
  m.cyl(vec3{teX, 0.246f, 0.0f}, vec3{teX, 0.254f, 0.0f}, 0.0365f, 0.0365f, 12, true);
  m.st = gunWorn;
  m.cyl(vec3{teX, 0.348f, 0.0f}, vec3{teX, 0.362f, 0.0f}, 0.028f, 0.028f, 12, true);
  // Traversing-Raendelschraube seitlich
  m.st = screwStl;
  m.cyl(vec3{teX, teY, 0.028f}, vec3{teX, teY, 0.062f}, 0.008f, 0.008f, 8, true);
  m.st = gunDark;
  m.cyl(vec3{teX, teY, 0.056f}, vec3{teX, teY, 0.068f}, 0.018f, 0.018f, 10, true);
  // Obere Gabel greift hintere Gehaeuselasche
  m.st = gunDark;
  m.box(vec3{teX, 0.412f, 0.0f}, vec3{0.018f, 0.007f, 0.022f});
  m.box(vec3{teX, 0.427f, -0.017f}, vec3{0.016f, 0.018f, 0.005f});
  m.box(vec3{teX, 0.427f,  0.017f}, vec3{0.016f, 0.018f, 0.005f});
  m.st = screwStl;
  m.cyl(vec3{teX, 0.426f, -0.026f}, vec3{teX, 0.426f, 0.026f}, 0.006f, 0.006f, 8, true);

  // Wiege / Pintle-Gabel unter dem Gehaeuse
  m.st = odDark;
  m.roundBox(vec3{-0.22f, 0.426f, 0.0f}, vec3{0.078f, 0.012f, 0.070f}, 0.003f);
  m.box(vec3{-0.22f, 0.464f, -0.062f}, vec3{0.052f, 0.036f, 0.008f});
  m.box(vec3{-0.22f, 0.464f,  0.062f}, vec3{0.052f, 0.036f, 0.008f});
  m.st = gunWorn;
  m.cyl(vec3{-0.22f, 0.468f, -0.080f}, vec3{-0.22f, 0.468f, 0.080f}, 0.010f, 0.010f, 8, true);
  m.cyl(vec3{-0.22f, 0.468f,  0.074f}, vec3{-0.22f, 0.440f, 0.084f}, 0.005f, 0.004f, 6, true);

  // =========================================================================
  // 2. GEHAEUSE, DECKEL, NIETEN, LADEHEBEL & SPATENGRIFFE
  // =========================================================================
  // Hauptgehaeuse (-0.630 .. -0.160)
  m.st = gunPark;
  m.roundBox(vec3{-0.395f, 0.504f, 0.0f}, vec3{0.235f, 0.064f, 0.054f}, 0.006f);
  // Verstaerkungs-Seitenplatten (leicht aufgesetzt)
  m.st = gunDark;
  m.box(vec3{-0.415f, 0.502f, -0.055f}, vec3{0.195f, 0.051f, 0.003f});
  m.box(vec3{-0.415f, 0.502f,  0.055f}, vec3{0.195f, 0.051f, 0.003f});
  // Untere Haltelaschen fuer Wiege & T&E
  m.box(vec3{-0.22f, 0.440f, 0.0f}, vec3{0.042f, 0.010f, 0.056f});
  m.box(vec3{teX, 0.428f, 0.0f}, vec3{0.020f, 0.020f, 0.011f});

  // Gehaeusedeckel (Scharnier vorn, Riegel hinten, Versteifungssicken)
  m.st = gunPark;
  m.roundBox(vec3{-0.392f, 0.580f, 0.0f}, vec3{0.218f, 0.016f, 0.053f}, 0.005f);
  m.st = gunDark;
  m.box(vec3{-0.390f, 0.597f, -0.028f}, vec3{0.155f, 0.003f, 0.006f});
  m.box(vec3{-0.390f, 0.597f,  0.028f}, vec3{0.155f, 0.003f, 0.006f});
  m.cyl(vec3{-0.180f, 0.576f, -0.058f}, vec3{-0.180f, 0.576f, 0.058f}, 0.0085f, 0.0085f, 8, true);
  m.st = gunWorn;
  m.box(vec3{-0.608f, 0.586f, 0.0f}, vec3{0.010f, 0.012f, 0.022f});
  m.cyl(vec3{-0.618f, 0.588f, -0.016f}, vec3{-0.618f, 0.588f, 0.016f}, 0.005f, 0.005f, 6, true);

  // Links: Patronengurt-Zufuhrschacht (Feedway)
  m.st = boreBlk;
  m.box(vec3{-0.280f, 0.553f, -0.054f}, vec3{0.084f, 0.015f, 0.006f});
  m.st = gunDark;
  m.box(vec3{-0.280f, 0.572f, -0.064f}, vec3{0.088f, 0.005f, 0.013f});
  m.box(vec3{-0.280f, 0.533f, -0.064f}, vec3{0.088f, 0.005f, 0.013f});
  m.box(vec3{-0.367f, 0.552f, -0.062f}, vec3{0.006f, 0.022f, 0.011f});
  m.box(vec3{-0.193f, 0.552f, -0.062f}, vec3{0.006f, 0.022f, 0.011f});

  // Rechts: Durchladeschlitz, Ladehebel & Auswurf-Lippe
  m.st = boreBlk;
  m.box(vec3{-0.390f, 0.518f, 0.056f}, vec3{0.145f, 0.009f, 0.003f});
  m.st = gunWorn;
  m.cyl(vec3{-0.355f, 0.518f, 0.052f}, vec3{-0.378f, 0.518f, 0.104f}, 0.0085f, 0.0075f, 8, true);
  m.st = gunDark;
  m.cyl(vec3{-0.378f, 0.488f, 0.104f}, vec3{-0.378f, 0.548f, 0.104f}, 0.0135f, 0.0135f, 10, true);
  m.st = gripRub;
  m.cyl(vec3{-0.378f, 0.496f, 0.104f}, vec3{-0.378f, 0.540f, 0.104f}, 0.0148f, 0.0148f, 10, true);
  m.st = gunDark;
  m.box(vec3{-0.305f, 0.438f, 0.018f}, vec3{0.048f, 0.008f, 0.022f});

  // Nieten an Gehaeuseseiten & Deckel
  m.st = gunWorn;
  const float rivX[6] = {-0.59f, -0.51f, -0.43f, -0.35f, -0.27f, -0.20f};
  for (int i = 0; i < 6; ++i) {
    rivet(vec3{rivX[i], 0.544f,  0.057f}, vec3{0.0f, 0.0f,  1.0f}, 0.0046f, 0.0034f);
    rivet(vec3{rivX[i], 0.460f,  0.057f}, vec3{0.0f, 0.0f,  1.0f}, 0.0046f, 0.0034f);
    rivet(vec3{rivX[i], 0.460f, -0.057f}, vec3{0.0f, 0.0f, -1.0f}, 0.0046f, 0.0034f);
    if (i < 2 || i > 4) {
      rivet(vec3{rivX[i], 0.544f, -0.057f}, vec3{0.0f, 0.0f, -1.0f}, 0.0046f, 0.0034f);
    }
  }
  for (int i = 0; i < 3; ++i) {
    float ry = 0.478f + i * 0.036f;
    rivet(vec3{-0.172f, ry,  0.057f}, vec3{0.0f, 0.0f,  1.0f}, 0.0052f, 0.0038f);
    rivet(vec3{-0.172f, ry, -0.057f}, vec3{0.0f, 0.0f, -1.0f}, 0.0052f, 0.0038f);
  }
  // Nieten auf dem Deckelrand
  const float trX[3] = {-0.55f, -0.39f, -0.23f};
  for (int i = 0; i < 3; ++i) {
    rivet(vec3{trX[i], 0.596f,  0.044f}, vec3{0.0f, 1.0f, 0.0f}, 0.0042f, 0.0028f);
    rivet(vec3{trX[i], 0.596f, -0.044f}, vec3{0.0f, 1.0f, 0.0f}, 0.0042f, 0.0028f);
  }

  // Hintere Rueckplatte & Pufferrohr
  m.st = gunDark;
  m.roundBox(vec3{-0.642f, 0.504f, 0.0f}, vec3{0.015f, 0.068f, 0.057f}, 0.004f);
  m.cyl(vec3{-0.655f, yb, 0.0f}, vec3{-0.692f, yb, 0.0f}, 0.023f, 0.020f, 12, true);
  m.st = gunWorn;
  m.cyl(vec3{-0.688f, yb, 0.0f}, vec3{-0.700f, yb, 0.0f}, 0.016f, 0.014f, 10, true);

  // Spatengriffe (beidseitige Gabelbuegel + konturierte Holzgriffe + Daumenabzug)
  for (int s = -1; s <= 1; s += 2) {
    float zBase = s * 0.044f;
    float zGrip = s * 0.098f;
    m.st = gunDark;
    m.tube({
      vec3{-0.652f, 0.554f, zBase},
      vec3{-0.695f, 0.558f, zGrip * 0.82f},
      vec3{-0.778f, 0.556f, zGrip}
    }, 0.0085f, 8);
    m.tube({
      vec3{-0.652f, 0.452f, zBase},
      vec3{-0.695f, 0.448f, zGrip * 0.82f},
      vec3{-0.778f, 0.448f, zGrip}
    }, 0.0085f, 8);
    // Stahl-Zwingen oben/unten + Holz-Griffhuelse
    m.st = gunWorn;
    m.cyl(vec3{-0.778f, 0.542f, zGrip}, vec3{-0.778f, 0.562f, zGrip}, 0.0145f, 0.0135f, 10, true);
    m.cyl(vec3{-0.778f, 0.442f, zGrip}, vec3{-0.778f, 0.462f, zGrip}, 0.0135f, 0.0145f, 10, true);
    m.st = (s < 0) ? woodGrip : woodDark;
    m.cyl(vec3{-0.778f, 0.460f, zGrip}, vec3{-0.778f, 0.502f, zGrip}, 0.0150f, 0.0195f, 10, true);
    m.cyl(vec3{-0.778f, 0.502f, zGrip}, vec3{-0.778f, 0.544f, zGrip}, 0.0195f, 0.0150f, 10, true);
  }
  // Schmetterlings-Daumenabzug & Sicherungsriegel
  m.st = gunWorn;
  m.cyl(vec3{-0.698f, 0.496f, -0.056f}, vec3{-0.698f, 0.496f, 0.056f}, 0.0055f, 0.0055f, 8, true);
  m.box(vec3{-0.706f, 0.518f, 0.0f}, vec3{0.006f, 0.022f, 0.038f});
  m.st = gunDark;
  m.box(vec3{-0.712f, 0.538f, 0.0f}, vec3{0.008f, 0.005f, 0.042f});
  m.box(vec3{-0.694f, 0.478f, 0.0f}, vec3{0.014f, 0.007f, 0.026f});

  // =========================================================================
  // 3. LAUF, GELOCHTER KUEHLMANTEL, MUENDUNGSFEUERDAEMPFER & TRAGEGRIFF
  // =========================================================================
  // Vorderes Laufstuetz-Gehaeuse (-0.165 .. -0.080)
  m.st = gunDark;
  m.roundBox(vec3{-0.145f, 0.512f, 0.0f}, vec3{0.022f, 0.052f, 0.048f}, 0.005f);
  m.cyl(vec3{-0.128f, yb, 0.0f}, vec3{-0.072f, yb, 0.0f}, 0.045f, 0.042f, 16, true);
  m.st = gunWorn;
  m.cyl(vec3{-0.086f, yb, 0.0f}, vec3{-0.072f, yb, 0.0f}, 0.044f, 0.044f, 12, true);

  // Schwerer innerer & freiliegender Lauf (-0.16 .. +0.680)
  m.st = gunDark;
  m.cyl(vec3{-0.160f, yb, 0.0f}, vec3{0.355f, yb, 0.0f}, 0.0195f, 0.0188f, 14, true);
  m.st = gunHeat;
  m.cyl(vec3{ 0.355f, yb, 0.0f}, vec3{0.505f, yb, 0.0f}, 0.0182f, 0.0168f, 14, true);
  m.cyl(vec3{ 0.505f, yb, 0.0f}, vec3{0.672f, yb, 0.0f}, 0.0166f, 0.0154f, 14, true);
  m.st = gunWorn;
  m.cyl(vec3{ 0.496f, yb, 0.0f}, vec3{0.510f, yb, 0.0f}, 0.0185f, 0.0180f, 12, true);
  m.cyl(vec3{ 0.665f, yb, 0.0f}, vec3{0.682f, yb, 0.0f}, 0.0195f, 0.0195f, 12, true);

  // Gelochter Kuehlmantel (-0.072 .. +0.340) mit echten 3D-Durchbruechen
  const float jRin = 0.0315f, jRout = 0.0365f;
  const int jSeg = 20;
  const float dA = TAU / jSeg;
  const float ringX[6][2] = {
    {-0.072f, -0.040f}, {0.008f, 0.028f}, {0.076f, 0.096f},
    { 0.144f,  0.164f}, {0.212f, 0.232f}, {0.280f, 0.326f}
  };
  m.st = gunPark;
  for (int k = 0; k < 6; ++k) {
    for (int s = 0; s < jSeg; ++s) {
      float a0 = s * dA, a1 = (s + 1) * dA;
      qOut(ringX[k][0], ringX[k][1], a0, a1, jRout);
      qIn (ringX[k][0], ringX[k][1], a0, a1, jRin);
    }
  }
  // 5 versetzte Lochreihen (je 5 laengliche Kuehlschlitze mit Wandstaerke)
  for (int b = 0; b < 5; ++b) {
    float x0 = ringX[b][1], x1 = ringX[b + 1][0];
    int off = (b % 2) * 2;
    auto isHole = [&](int idx) { return ((idx + off) % 4) < 2; };
    for (int s = 0; s < jSeg; ++s) {
      float a0 = s * dA, a1 = (s + 1) * dA;
      if (!isHole(s)) {
        qOut(x0, x1, a0, a1, jRout);
        qIn (x0, x1, a0, a1, jRin);
      } else {
        qCapX(x0, a0, a1, jRin, jRout, true);
        qCapX(x1, a0, a1, jRin, jRout, false);
        if (!isHole((s + jSeg - 1) % jSeg)) qWallA(x0, x1, a0, jRin, jRout, true);
        if (!isHole((s + 1) % jSeg))        qWallA(x0, x1, a1, jRin, jRout, false);
      }
    }
  }
  // Vorderer Abschlusskonus des Kuehlmantels
  m.st = gunDark;
  m.cyl(vec3{0.322f, yb, 0.0f}, vec3{0.352f, yb, 0.0f}, 0.0385f, 0.0255f, 16, true);
  m.st = gunWorn;
  m.cyl(vec3{0.350f, yb, 0.0f}, vec3{0.362f, yb, 0.0f}, 0.0235f, 0.0215f, 12, true);

  // Geschlitzter konischer Muendungsfeuerdaempfer (+0.680 .. +0.800)
  m.st = gunHeat;
  m.cyl(vec3{0.680f, yb, 0.0f}, vec3{0.706f, yb, 0.0f}, 0.022f, 0.022f, 6, true);
  m.cyl(vec3{0.704f, yb, 0.0f}, vec3{0.718f, yb, 0.0f}, 0.0205f, 0.0210f, 14, true);
  m.st = boreBlk;
  m.cyl(vec3{0.682f, yb, 0.0f}, vec3{0.728f, yb, 0.0f}, 0.0110f, 0.0110f, 10, true);
  m.st = gunHeat;
  for (int i = 0; i < 6; ++i) {
    float a = i * (TAU / 6.0f);
    vec3 rad{0.0f, std::sin(a), std::cos(a)};
    m.cyl(vec3{0.714f, yb, 0.0f} + rad * 0.0185f, vec3{0.790f, yb, 0.0f} + rad * 0.0280f, 0.0046f, 0.0042f, 6, true);
  }
  const int fSeg = 18;
  const float fdA = TAU / fSeg;
  for (int s = 0; s < fSeg; ++s) {
    float a0 = s * fdA, a1 = (s + 1) * fdA;
    qOut(0.784f, 0.800f, a0, a1, 0.0315f);
    qIn (0.784f, 0.800f, a0, a1, 0.0245f);
    qCapX(0.784f, a0, a1, 0.0245f, 0.0315f, false);
    qCapX(0.800f, a0, a1, 0.0245f, 0.0315f, true);
  }

  // Tragegriff (rechts versetzt am Laufstuetzring)
  m.st = gunDark;
  m.tube({
    vec3{-0.095f, yb + 0.036f, 0.020f},
    vec3{-0.095f, 0.602f, 0.052f},
    vec3{-0.072f, 0.614f, 0.056f}
  }, 0.0065f, 8);
  m.st = woodGrip;
  m.cyl(vec3{-0.076f, 0.614f, 0.056f}, vec3{0.016f, 0.614f, 0.056f}, 0.0125f, 0.0120f, 10, true);
  m.st = gunWorn;
  m.cyl(vec3{ 0.015f, 0.614f, 0.056f}, vec3{0.023f, 0.614f, 0.056f}, 0.0105f, 0.0090f, 8, true);

  // =========================================================================
  // 4. VISIER (RAHMENKIMME HINTEN BIS Y=0.747m, KORN MIT SCHUTZBACKEN VORN)
  // =========================================================================
  m.st = gunDark;
  m.box(vec3{-0.548f, 0.604f, 0.0f}, vec3{0.028f, 0.014f, 0.024f});
  m.box(vec3{-0.548f, 0.678f, -0.018f}, vec3{0.008f, 0.064f, 0.0045f});
  m.box(vec3{-0.548f, 0.678f,  0.018f}, vec3{0.008f, 0.064f, 0.0045f});
  m.cyl(vec3{-0.548f, 0.742f, -0.023f}, vec3{-0.548f, 0.742f, 0.023f}, 0.0055f, 0.0055f, 8, true);
  m.st = gunWorn;
  m.box(vec3{-0.548f, 0.674f, 0.0f}, vec3{0.011f, 0.012f, 0.024f});
  m.cyl(vec3{-0.548f, 0.674f, 0.022f}, vec3{-0.548f, 0.674f, 0.044f}, 0.006f, 0.006f, 8, true);
  m.cyl(vec3{-0.548f, 0.674f, 0.036f}, vec3{-0.548f, 0.674f, 0.048f}, 0.012f, 0.012f, 10, true);
  m.st = screwStl;
  m.cyl(vec3{-0.548f, 0.618f, -0.030f}, vec3{-0.548f, 0.618f, 0.030f}, 0.006f, 0.006f, 8, true);

  // Korn mit seitlichen Schutzfluegeln auf dem vorderen Kuehlmantelring
  m.st = gunDark;
  m.box(vec3{0.304f, 0.560f, 0.0f}, vec3{0.020f, 0.016f, 0.016f});
  m.box(vec3{0.304f, 0.596f, -0.014f}, vec3{0.012f, 0.026f, 0.003f});
  m.box(vec3{0.304f, 0.596f,  0.014f}, vec3{0.012f, 0.026f, 0.003f});
  m.st = gunWorn;
  m.box(vec3{0.304f, 0.592f, 0.0f}, vec3{0.004f, 0.020f, 0.002f});

  // =========================================================================
  // 5. MUNITIONSKASTEN (LINKS), HALTERUNG, OFFENER DECKEL & PATRONENGURT
  // =========================================================================
  // Stahl-Haltetraeger von der Wiege unter den Munitionskasten
  m.st = odDark;
  m.box(vec3{-0.280f, 0.292f, -0.244f}, vec3{0.092f, 0.008f, 0.118f});
  m.box(vec3{-0.280f, 0.312f, -0.358f}, vec3{0.088f, 0.022f, 0.005f});
  m.cyl(vec3{-0.220f, 0.422f, -0.066f}, vec3{-0.220f, 0.294f, -0.140f}, 0.009f, 0.009f, 6, true);
  m.cyl(vec3{-0.280f, 0.422f, -0.066f}, vec3{-0.280f, 0.294f, -0.340f}, 0.009f, 0.009f, 6, true);
  m.cyl(vec3{-0.220f, 0.422f, -0.066f}, vec3{-0.220f, 0.294f, -0.340f}, 0.008f, 0.008f, 6, true);

  // Offener Munitionskasten (X=-0.365..-0.195, Z=-0.355..-0.135, Y=0.300..0.478)
  m.st = odBox;
  m.roundBox(vec3{-0.280f, 0.386f, -0.245f}, vec3{0.085f, 0.086f, 0.110f}, 0.004f);
  m.st = boreBlk;
  m.box(vec3{-0.280f, 0.466f, -0.245f}, vec3{0.077f, 0.012f, 0.102f});
  // Gepraegte Versteifungssicken & Randfalz
  m.st = odDark;
  m.box(vec3{-0.280f, 0.474f, -0.133f}, vec3{0.087f, 0.006f, 0.004f});
  m.box(vec3{-0.280f, 0.474f, -0.357f}, vec3{0.087f, 0.006f, 0.004f});
  m.box(vec3{-0.193f, 0.386f, -0.245f}, vec3{0.004f, 0.056f, 0.010f});
  m.box(vec3{-0.367f, 0.386f, -0.245f}, vec3{0.004f, 0.056f, 0.010f});

  // Aufgeklappter Deckel (Scharnier an Aussenkante Z=-0.355, Y=0.478)
  m.X = X0 * mTrans(vec3{-0.280f, 0.478f, -0.355f}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, -1.92f));
  m.st = odBox;
  m.roundBox(vec3{0.0f, 0.008f, 0.112f}, vec3{0.089f, 0.009f, 0.115f}, 0.003f);
  m.st = odDark;
  m.box(vec3{0.0f, 0.020f, 0.112f}, vec3{0.052f, 0.004f, 0.068f});
  m.st = gunWorn;
  m.tube({
    vec3{-0.036f, 0.022f, 0.112f}, vec3{-0.036f, 0.044f, 0.112f},
    vec3{ 0.036f, 0.044f, 0.112f}, vec3{ 0.036f, 0.022f, 0.112f}
  }, 0.004f, 6);
  m.X = X0;
  m.st = gunWorn;
  m.cyl(vec3{-0.340f, 0.478f, -0.358f}, vec3{-0.220f, 0.478f, -0.358f}, 0.0055f, 0.0055f, 6, true);

  // Gestapelte Reservepatronen in der offenen Kiste
  roundAt(vec3{-0.280f, 0.464f, -0.320f}, false);
  roundAt(vec3{-0.280f, 0.464f, -0.294f}, false);
  roundAt(vec3{-0.280f, 0.464f, -0.268f}, false);

  // Geschwungener Patronengurt aus 12 einzelnen Messingpatronen mit Stahlgliedern
  std::vector<vec3> beltPts;
  const int nRnd = 12;
  for (int i = 0; i < nRnd; ++i) {
    float t = i / float(nRnd - 1);
    float bz = lerp(-0.242f, -0.058f, t);
    float by = 0.466f + 0.092f * std::sin(t * PI * 0.52f) + 0.020f * std::sin(t * PI);
    float bx = -0.280f + r.r(-0.0015f, 0.0015f);
    vec3 p{bx, by, bz};
    roundAt(p, true);
    beltPts.push_back(p + vec3{-0.024f, 0.0f, 0.0f});
  }
  m.st = linkBlk;
  m.tube(beltPts, 0.0042f, 6);

  m.X = X0;
}

static void dsWireCoil(MB &m) {
  if (NightMesh::append<grid_placed_dsWireCoil>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(7429);

    auto alignX = [](vec3 d) -> quat {
        const vec3 ax{1.0f, 0.0f, 0.0f};
        float c = clampf(dot(ax, d), -1.0f, 1.0f);
        if (c > 0.9995f) return qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.0f);
        if (c < -0.9995f) return qaxis(vec3{0.0f, 1.0f, 0.0f}, PI);
        return qaxis(norm(cross(ax, d)), std::acos(c));
    };

    const Finish stGalv     = S(0x767873, M_METAL, 0.56f, 0.0f, 0.66f);
    const Finish stGalvDull = S(0x696862, M_METAL, 0.62f, 0.0f, 0.56f);
    const Finish stOxid     = S(0x5e4c3f, M_METAL, 0.72f, 0.0f, 0.42f);
    const Finish stRustDark = S(0x59301b, M_METAL, 0.85f, 0.0f, 0.24f);
    const Finish stRustMid  = S(0x7a4122, M_METAL, 0.86f, 0.0f, 0.16f);
    const Finish stBladeStl = S(0x8d918e, M_METAL, 0.48f, 0.0f, 0.78f);
    const Finish stBladeOx  = S(0x645549, M_METAL, 0.66f, 0.0f, 0.48f);
    const Finish stBladeRst = S(0x7d4323, M_METAL, 0.82f, 0.0f, 0.22f);
    const Finish stWoodA    = S(0x62503e, M_WOOD,  0.89f, 0.0f, 0.0f);
    const Finish stWoodB    = S(0x544435, M_WOOD,  0.90f, 0.0f, 0.0f);
    const Finish stWoodSoil = S(0x3f3328, M_WOOD,  0.94f, 0.0f, 0.0f);
    const Finish stWoodTop  = S(0x7d6850, M_WOOD,  0.88f, 0.0f, 0.0f);

    const int turns = 14;
    const int segPerTurn = 18;
    const int totalPts = turns * segPerTurn + 1;
    const float pitch = 0.164f;
    const float waveAmp = 0.072f;
    const float wireR = 0.0052f;

    std::vector<vec3> pts;
    pts.reserve(totalPts);
    for (int i = 0; i < totalPts; ++i) {
        float u = float(i) / float(segPerTurn);
        float th = u * TAU;
        float rz = 0.382f + 0.009f * std::sin(u * 1.35f + 0.4f);
        float ry = 0.366f + 0.007f * std::cos(u * 1.15f - 0.3f);
        float yRaw = std::sin(th);
        float zRaw = std::cos(th);
        float centerY = wireR + ry * 0.96f;
        float yOff = ry * yRaw;
        if (yRaw < -0.60f) {
            float t = (-yRaw - 0.60f) / 0.40f;
            yOff += ry * 0.04f * t * t;
        }
        float sag = 0.012f * (std::abs(u - 7.0f) / 7.0f) * std::max(0.0f, yRaw);
        float y = std::max(wireR, centerY + yOff + sag);
        float z = rz * zRaw;
        float xJit = 0.003f * std::sin(u * 2.7f + 1.1f);
        float x = (u - 7.0f) * pitch - waveAmp * std::sin(3.0f * PI * (u - 7.0f)) + xJit;
        pts.push_back(vec3{x, y, z});
    }

    auto emitChunk = [&](int i0, int i1, const Finish &fin) {
        std::vector<vec3> sub;
        sub.reserve(i1 - i0 + 1);
        for (int i = i0; i <= i1; ++i) sub.push_back(pts[i]);
        m.st = fin;
        m.tube(sub, wireR, 5);
    };
    emitChunk(0, 84, stGalvDull);
    emitChunk(83, 168, stOxid);
    emitChunk(167, totalPts - 1, stGalv);

    const vec3 leftTiePt  = pts[0];
    const vec3 rightTiePt = pts[243];

    float nextBladeDist = 0.045f;
    float accumDist = 0.0f;
    int bladeCount = 0;
    const int maxBlades = 390;

    for (int i = 0; i < totalPts - 1 && bladeCount < maxBlades; ++i) {
        vec3 a = pts[i];
        vec3 b = pts[i + 1];
        vec3 seg = b - a;
        float segLen = len(seg);
        if (segLen < 1e-5f) continue;
        vec3 tang = seg / segLen;

        while (accumDist + segLen >= nextBladeDist && bladeCount < maxBlades) {
            float t = (nextBladeDist - accumDist) / segLen;
            vec3 pos = lerp(a, b, clampf(t, 0.0f, 1.0f));
            nextBladeDist += 0.09f;

            if (len(pos - leftTiePt) < 0.042f || len(pos - rightTiePt) < 0.042f) {
                continue;
            }

            vec3 radRaw{0.0f, pos.y - 0.365f, pos.z};
            vec3 nrm = radRaw - tang * dot(radRaw, tang);
            if (len(nrm) < 1e-4f) nrm = vec3{0.0f, 1.0f, 0.0f};
            nrm = norm(nrm);
            vec3 bin = norm(cross(tang, nrm));

            float roll = rng.r(0.0f, TAU);
            float cr = std::cos(roll), sr = std::sin(roll);
            vec3 wDir = nrm * cr + bin * sr;
            vec3 fDir = bin * cr - nrm * sr;

            float halfL = rng.r(0.0175f, 0.0230f);
            float halfW = rng.r(0.0085f, 0.0112f);
            float flare = rng.r(0.0018f, 0.0036f);
            float bend = rng.r(-0.0022f, 0.0022f);

            vec3 p0 = pos + tang * halfL + nrm * flare + fDir * bend;
            vec3 p1 = pos + wDir * halfW;
            vec3 p2 = pos - tang * halfL + nrm * flare - fDir * bend;
            vec3 p3 = pos - wDir * halfW;
            p0.y = std::max(p0.y, 0.001f);
            p1.y = std::max(p1.y, 0.001f);
            p2.y = std::max(p2.y, 0.001f);
            p3.y = std::max(p3.y, 0.001f);

            float rv = rng.r(0.0f, 1.0f);
            if (pos.y < 0.22f) {
                if (rv < 0.34f)      m.st = stRustDark;
                else if (rv < 0.62f) m.st = stBladeRst;
                else if (rv < 0.86f) m.st = stBladeOx;
                else                 m.st = stBladeStl;
            } else {
                if (rv < 0.20f)      m.st = stBladeRst;
                else if (rv < 0.30f) m.st = stRustDark;
                else if (rv < 0.62f) m.st = stBladeOx;
                else                 m.st = stBladeStl;
            }

            m.quad(p0, p1, p2, p3);
            m.quad(p3, p2, p1, p0);
            ++bladeCount;
        }
        accumDist += segLen;
    }

    for (int k = 0; k < 20; ++k) {
        int iA = 3 + k * 12;
        int iB = iA + segPerTurn;
        if (iB >= totalPts) break;
        vec3 pA = pts[iA];
        vec3 pB = pts[iB];
        vec3 chord = pB - pA;
        float d = len(chord);
        if (d < 1e-4f) continue;
        vec3 dir = chord / d;

        m.st = (pA.y < 0.26f || rng.chance(0.55f)) ? stRustDark : stOxid;
        m.X = X0 * mTrans((pA + pB) * 0.5f) * mQuat(alignX(dir)) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, rng.r(-0.28f, 0.28f)));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{d * 0.5f + 0.008f, 0.0092f, 0.0110f});
    }
    m.X = X0;

    auto addStake = [&](vec3 tiePt, float outSignX, float leanX, float leanZ,
                        float rBot, float rTop, float aboveLen, float bowAmt, const Finish &woodFin) {
        vec3 axisDir = norm(vec3{leanX, 1.0f, leanZ});
        float rMid = lerp(rBot, rTop, 0.60f);
        float zIn = (tiePt.z >= 0.0f) ? -0.010f : 0.010f;
        vec3 postAtTie = tiePt + vec3{-outSignX * (rMid + wireR * 0.35f), 0.0f, zIn};

        float tDown = (tiePt.y - (-0.14f)) / axisDir.y;
        vec3 basePos = postAtTie - axisDir * tDown;
        vec3 topPos  = postAtTie + axisDir * aboveLen;
        vec3 soilPos = basePos + axisDir * ((0.12f - basePos.y) / axisDir.y);

        vec3 toWire = tiePt - postAtTie;
        vec3 nVec = toWire - axisDir * dot(toWire, axisDir);
        if (len(nVec) < 1e-4f) nVec = vec3{outSignX, 0.0f, 0.0f};
        nVec = norm(nVec);
        vec3 bVec = norm(cross(axisDir, nVec));

        vec3 soilBow = soilPos + bVec * (bowAmt * 0.45f);
        vec3 topBow  = topPos + bVec * bowAmt;
        vec3 neckPos = topBow - axisDir * 0.028f;
        float rSoil = lerp(rBot, rTop, 0.25f);
        float rNeck = rTop * 1.01f;

        m.st = stWoodSoil;
        m.cyl(basePos, soilBow, rBot, rSoil, 7, false);

        m.st = woodFin;
        m.cyl(soilBow, postAtTie, rSoil, rMid, 7, false);
        m.cyl(postAtTie, neckPos, rMid, rNeck, 7, false);

        m.st = stWoodTop;
        m.cyl(neckPos, topBow, rNeck, rTop * 0.80f, 7, true);

        vec3 bandLo = neckPos - axisDir * 0.036f;
        vec3 bandHi = neckPos - axisDir * 0.008f;
        m.st = stRustDark;
        m.cyl(bandLo, bandHi, rTop * 1.05f, rTop * 1.04f, 8, false);

        m.st = stWoodSoil;
        vec3 chipPos = lerp(soilBow, neckPos, rng.r(0.28f, 0.68f)) - nVec * (rMid * 0.82f) + bVec * (rMid * 0.35f);
        m.X = X0 * mTrans(chipPos) * mQuat(alignX(axisDir));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.075f, 0.0055f, 0.009f});
        m.X = X0;

        float rWrap = rMid + 0.0045f;
        float wireDist = dot(tiePt - postAtTie, nVec) + wireR + 0.0035f;
        std::vector<vec3> wrapPts;
        wrapPts.reserve(11);
        for (int i = 0; i < 11; ++i) {
            float t = float(i) / 10.0f;
            float ang = t * 1.85f * TAU;
            float ca = std::cos(ang), sa = std::sin(ang);
            float f = std::max(0.0f, ca);
            float rad = rWrap + (wireDist - rWrap) * f * f * std::sqrt(f);
            float uOff = (t - 0.5f) * 0.022f;
            wrapPts.push_back(postAtTie + axisDir * uOff + nVec * (rad * ca) + bVec * (rad * sa));
        }
        m.st = stRustMid;
        m.tube(wrapPts, 0.0032f, 4);

        m.st = stRustDark;
        vec3 staplePos = postAtTie + nVec * (rMid * 0.92f + wireR * 0.6f);
        m.X = X0 * mTrans(staplePos) * mQuat(alignX(nVec));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.011f, 0.0038f, 0.010f});
        m.X = X0;
    };

    addStake(leftTiePt,  -1.0f, -0.32f,  0.05f, 0.032f, 0.026f, 0.32f,  0.007f, stWoodA);
    addStake(rightTiePt,  1.0f,  0.35f, -0.06f, 0.034f, 0.027f, 0.34f, -0.008f, stWoodB);

    m.X = X0;
}

static void dsShellCases(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsShellCases>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);

    const float L = 0.550f;
    const float rRim = 0.0655f;
    const float rChamfer = 0.0615f;
    const float rGroove = 0.0578f;
    const float rBody0 = 0.0602f;
    const float rBody1 = 0.0548f;
    const float rLipOut = 0.0530f;
    const float rLipIn = 0.0488f;
    const float rInnerBack = 0.0500f;
    const int nOuter = 14;
    const int nPrimer = 8;

    auto shellRad = [&](float t) -> float {
        t = clampf(t, 0.0f, 1.0f);
        if (t < 0.030f) return rRim;
        if (t < 0.052f) return lerp(rRim, rBody0, (t - 0.030f) / 0.022f);
        return lerp(rBody0, rBody1, (t - 0.052f) / 0.948f);
    };

    auto tintHex = [](int hex, float kr, float kg, float kb) -> int {
        int cr = (int)clampf(((hex >> 16) & 255) * kr, 0.0f, 255.0f);
        int cg = (int)clampf(((hex >> 8) & 255) * kg, 0.0f, 255.0f);
        int cb = (int)clampf((hex & 255) * kb, 0.0f, 255.0f);
        return (cr << 16) | (cg << 8) | cb;
    };

    auto quadAnnulusPosX = [&](float x, float rIn, float rOut, int seg) {
        for (int i = 0; i < seg; ++i) {
            float a0 = TAU * (float)i / (float)seg;
            float a1 = TAU * (float)(i + 1) / (float)seg;
            float c0 = std::cos(a0), s0 = std::sin(a0);
            float c1 = std::cos(a1), s1 = std::sin(a1);
            m.quad(
                vec3{x, rIn * c0, rIn * s0},
                vec3{x, rOut * c0, rOut * s0},
                vec3{x, rOut * c1, rOut * s1},
                vec3{x, rIn * c1, rIn * s1}
            );
        }
    };

    auto quadAnnulusNegX = [&](float x, float rIn, float rOut, int seg) {
        for (int i = 0; i < seg; ++i) {
            float a0 = TAU * (float)i / (float)seg;
            float a1 = TAU * (float)(i + 1) / (float)seg;
            float c0 = std::cos(a0), s0 = std::sin(a0);
            float c1 = std::cos(a1), s1 = std::sin(a1);
            m.quad(
                vec3{x, rIn * c0, rIn * s0},
                vec3{x, rIn * c1, rIn * s1},
                vec3{x, rOut * c1, rOut * s1},
                vec3{x, rOut * c0, rOut * s0}
            );
        }
    };

    auto quadInnerTube = [&](float x0, float x1, float r0, float r1, int seg) {
        for (int i = 0; i < seg; ++i) {
            float a0 = TAU * (float)i / (float)seg;
            float a1 = TAU * (float)(i + 1) / (float)seg;
            float c0 = std::cos(a0), s0 = std::sin(a0);
            float c1 = std::cos(a1), s1 = std::sin(a1);
            m.quad(
                vec3{x0, r0 * c0, r0 * s0},
                vec3{x1, r1 * c0, r1 * s0},
                vec3{x1, r1 * c1, r1 * s1},
                vec3{x0, r0 * c1, r0 * s1}
            );
        }
    };

    struct LayoutSpec { float cx, cz, yaw; };
    const LayoutSpec specs[11] = {
        // Layer 0 (6 shells resting directly on ground Y=0)
        { -0.25f, -0.26f,  0.22f },
        { -0.26f, -0.05f,  3.04f },
        { -0.18f,  0.16f, -0.18f },
        {  0.34f, -0.05f,  1.48f },
        {  0.14f,  0.43f,  2.92f },
        {  0.16f, -0.44f, -0.18f },
        // Layer 1 (4 shells criss-crossing on Layer 0)
        { -0.24f, -0.02f,  1.18f },
        {  0.26f,  0.04f, -0.52f },
        {  0.06f, -0.36f, -0.78f },
        {  0.335f, 0.31f, -1.05f },
        // Layer 1 tilted hero shell leaning from ground over Shell 4 (~0.28 m high)
        { -0.20f,  0.44f,  0.24f }
    };

    struct Placed {
        vec3 a, b;
        float roll;
    };
    std::vector<Placed> placed;
    placed.reserve(11);

    const int nT = 28;
    const int nU = 16;
    const float tCm = 0.40f;
    float fH[29];

    for (int idx = 0; idx < 11; ++idx) {
        float cx = specs[idx].cx + r.r(-0.012f, 0.012f);
        float cz = specs[idx].cz + r.r(-0.012f, 0.012f);
        float ang = specs[idx].yaw + r.r(-0.040f, 0.040f);
        float dxDir = std::cos(ang) * (L * 0.5f);
        float dzDir = std::sin(ang) * (L * 0.5f);
        float ax = cx - dxDir, az = cz - dzDir;
        float bx = cx + dxDir, bz = cz + dzDir;

        for (int i = 0; i <= nT; ++i) {
            float t = (float)i / (float)nT;
            float px = lerp(ax, bx, t);
            float pz = lerp(az, bz, t);
            float rt = shellRad(t);
            float best = rt;

            for (const Placed &p : placed) {
                for (int j = 0; j <= nU; ++j) {
                    float u = (float)j / (float)nU;
                    float qx = lerp(p.a.x, p.b.x, u);
                    float qy = lerp(p.a.y, p.b.y, u);
                    float qz = lerp(p.a.z, p.b.z, u);
                    float dx = px - qx;
                    float dz = pz - qz;
                    float d2 = dx * dx + dz * dz;
                    float rs = rt + shellRad(u);
                    if (d2 < rs * rs) {
                        float yr = qy + std::sqrt(rs * rs - d2);
                        if (yr > best) best = yr;
                    }
                }
            }
            fH[i] = best;
        }

        // Balanced resting line (upper supporting tangent over tCm)
        float ya = fH[0], yb = fH[nT];
        float bestMid = 1e9f;
        for (int i = 0; i <= nT; ++i) {
            float ti = (float)i / (float)nT;
            if (ti > tCm) break;
            for (int j = i + 1; j <= nT; ++j) {
                float tj = (float)j / (float)nT;
                if (tj < tCm) continue;
                float slope = (fH[j] - fH[i]) / (tj - ti);
                bool ok = true;
                for (int k = 0; k <= nT; ++k) {
                    float tk = (float)k / (float)nT;
                    float yk = fH[i] + slope * (tk - ti);
                    if (yk < fH[k] - 0.0005f) {
                        ok = false;
                        break;
                    }
                }
                if (ok) {
                    float yMid = fH[i] + slope * (tCm - ti);
                    if (yMid < bestMid) {
                        bestMid = yMid;
                        ya = fH[i] - slope * ti;
                        yb = fH[i] + slope * (1.0f - ti);
                    }
                }
            }
        }

        placed.push_back(Placed{ vec3{ax, ya, az}, vec3{bx, yb, bz}, r.r(0.0f, TAU) });
    }

    const float pileYaw = r.r(0.0f, TAU);
    const mat4 XPile = X0 * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, pileYaw));

    for (size_t idx = 0; idx < placed.size(); ++idx) {
        const Placed &p = placed[idx];
        vec3 dir = norm(p.b - p.a);
        float yaw = std::atan2(-dir.z, dir.x);
        float pitch = std::asin(clampf(dir.y, -1.0f, 1.0f));
        m.X = XPile
            * mTrans(p.a)
            * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw))
            * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, pitch))
            * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, p.roll));

        float pat = r.r(0.84f, 1.12f);
        float warm = r.r(0.95f, 1.05f);
        float rough = r.r(0.45f, 0.54f);
        float metal = r.r(0.82f, 0.90f);

        int cBrass = tintHex(0xB89138, pat * warm, pat, pat * (2.0f - warm) * 0.96f);
        int cRim = tintHex(0x9E7B30, pat * warm, pat, pat * 0.95f);
        int cTarnish = tintHex(0x76592B, pat * 0.95f, pat * 0.92f, pat * 0.88f);
        int cScorch = tintHex(0x403324, r.r(0.86f, 1.10f), r.r(0.85f, 1.08f), r.r(0.84f, 1.06f));
        int cLip = tintHex(0xC9A44B, r.r(0.92f, 1.06f), r.r(0.92f, 1.04f), r.r(0.90f, 1.04f));
        int cPrimer = r.chance(0.45f)
            ? tintHex(0x8D5A3D, r.r(0.90f, 1.10f), r.r(0.90f, 1.06f), r.r(0.88f, 1.05f))
            : tintHex(0x7C7362, r.r(0.88f, 1.10f), r.r(0.88f, 1.10f), r.r(0.86f, 1.08f));

        float scorchLen = r.r(0.050f, 0.072f);
        float tarnishLen = r.r(0.048f, 0.078f);
        float xScorch = L - scorchLen;
        float xTarnish = xScorch - tarnishLen;

        auto bodyR = [&](float x) -> float {
            return lerp(rBody0, rBody1, (x - 0.028f) / (L - 0.028f));
        };

        // Extractor rim & solid base plate face
        m.st = S(cRim, M_METAL, clampf(rough + 0.05f, 0.46f, 0.62f), 0.0f, clampf(metal - 0.04f, 0.72f, 0.86f));
        m.cyl(vec3{0.000f, 0.0f, 0.0f}, vec3{0.0035f, 0.0f, 0.0f}, rChamfer, rRim, nOuter, true);
        m.cyl(vec3{0.0035f, 0.0f, 0.0f}, vec3{0.0140f, 0.0f, 0.0f}, rRim, rRim, nOuter, false);

        // Extractor groove
        m.st = S(cTarnish, M_METAL, clampf(rough + 0.14f, 0.56f, 0.70f), 0.0f, clampf(metal - 0.18f, 0.55f, 0.74f));
        m.cyl(vec3{0.0140f, 0.0f, 0.0f}, vec3{0.0190f, 0.0f, 0.0f}, rRim, rGroove, nOuter, false);
        m.cyl(vec3{0.0190f, 0.0f, 0.0f}, vec3{0.0280f, 0.0f, 0.0f}, rGroove, rBody0, nOuter, false);

        // Main brass body
        m.st = S(cBrass, M_METAL, rough, 0.0f, metal);
        m.cyl(vec3{0.0280f, 0.0f, 0.0f}, vec3{xTarnish, 0.0f, 0.0f}, rBody0, bodyR(xTarnish), nOuter, false);

        // Heat-tarnish transition band
        m.st = S(cTarnish, M_METAL, r.r(0.56f, 0.66f), 0.0f, r.r(0.62f, 0.72f));
        m.cyl(vec3{xTarnish, 0.0f, 0.0f}, vec3{xScorch, 0.0f, 0.0f}, bodyR(xTarnish), bodyR(xScorch), nOuter, false);

        // Scorched muzzle/mouth band
        m.st = S(cScorch, M_METAL, r.r(0.72f, 0.84f), 0.0f, r.r(0.30f, 0.42f));
        m.cyl(vec3{xScorch, 0.0f, 0.0f}, vec3{L, 0.0f, 0.0f}, bodyR(xScorch), rBody1, nOuter, false);

        // Bright mouth lip annulus (recessed 0.6 mm to avoid phase gaps)
        m.st = S(cLip, M_METAL, 0.46f, 0.0f, 0.88f);
        quadAnnulusPosX(L - 0.0006f, rLipIn, rLipOut, nOuter);

        // Hollow sooty interior wall
        m.st = S(0x1E1915, M_PLAIN, 0.94f, 0.0f, 0.04f);
        quadInnerTube(L - 0.0006f, 0.058f, rLipIn, rInnerBack, nOuter);

        // Deep soot interior bottom disc + backing quad
        m.st = S(0x100E0C, M_PLAIN, 0.97f, 0.0f, 0.02f);
        quadAnnulusPosX(0.058f, 0.0040f, rInnerBack, nOuter);
        m.quad(
            vec3{0.056f, -0.007f, -0.007f},
            vec3{0.056f,  0.007f, -0.007f},
            vec3{0.056f,  0.007f,  0.007f},
            vec3{0.056f, -0.007f,  0.007f}
        );

        // Base plate primer sealing groove
        m.st = S(0x211B15, M_PLAIN, 0.90f, 0.0f, 0.08f);
        quadAnnulusNegX(-0.0008f, 0.0138f, 0.0200f, nPrimer);

        // Primer collar & face with central firing-pin hole
        m.st = S(cPrimer, M_METAL, r.r(0.48f, 0.58f), 0.0f, r.r(0.72f, 0.82f));
        m.cyl(vec3{-0.0022f, 0.0f, 0.0f}, vec3{-0.0008f, 0.0f, 0.0f}, 0.0156f, 0.0156f, nPrimer, false);
        quadAnnulusNegX(-0.0022f, 0.0050f, 0.0142f, nPrimer);

        // Recessed black firing-pin hole backing quad
        m.st = S(0x0E0C0A, M_PLAIN, 0.96f, 0.0f, 0.02f);
        m.quad(
            vec3{-0.0014f, -0.007f, -0.007f},
            vec3{-0.0014f, -0.007f,  0.007f},
            vec3{-0.0014f,  0.007f,  0.007f},
            vec3{-0.0014f,  0.007f, -0.007f}
        );
    }

    m.X = X0;
}

static void dsBoulders(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsBoulders>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);

    struct Plane {
        vec3 n;
        float d;
    };
    struct Wave {
        vec3 dir;
        float freq;
        float phase;
        float amp;
        bool ridge;
    };
    struct RockDef {
        vec3 pos;
        vec3 half;
        float pitch, roll, yaw;
        float pNorm;
        float targetMinY;
        float targetMaxY;
        bool clampTop;
        int seg;
        int nOblique;
        int nWaves;
        int col;
        float rough;
        float noiseAmp;
    };
    struct RockMesh {
        std::vector<vec3> verts;
        int seg;
        int col;
        float rough;
        vec3 lo, hi, center;
    };

    const vec3 fNorm[6] = {
        { 1.0f,  0.0f,  0.0f}, {-1.0f,  0.0f,  0.0f},
        { 0.0f,  1.0f,  0.0f}, { 0.0f, -1.0f,  0.0f},
        { 0.0f,  0.0f,  1.0f}, { 0.0f,  0.0f, -1.0f}
    };
    const vec3 fU[6] = {
        { 0.0f,  0.0f, -1.0f}, { 0.0f,  0.0f,  1.0f},
        { 1.0f,  0.0f,  0.0f}, { 1.0f,  0.0f,  0.0f},
        { 1.0f,  0.0f,  0.0f}, {-1.0f,  0.0f,  0.0f}
    };
    const vec3 fV[6] = {
        { 0.0f,  1.0f,  0.0f}, { 0.0f,  1.0f,  0.0f},
        { 0.0f,  0.0f, -1.0f}, { 0.0f,  0.0f,  1.0f},
        { 0.0f,  1.0f,  0.0f}, { 0.0f,  1.0f,  0.0f}
    };

    auto mixHex = [](int a, int b, float t) -> int {
        const float u = clampf(t, 0.0f, 1.0f);
        const int ar = (a >> 16) & 255, ag = (a >> 8) & 255, ab = a & 255;
        const int br = (b >> 16) & 255, bg = (b >> 8) & 255, bb = b & 255;
        const int cr = (int)std::lround(lerp((float)ar, (float)br, u));
        const int cg = (int)std::lround(lerp((float)ag, (float)bg, u));
        const int cb = (int)std::lround(lerp((float)ab, (float)bb, u));
        return (cr << 16) | (cg << 8) | cb;
    };

    auto rotAxis = [](const vec3 &v, const vec3 &ax, float ang) -> vec3 {
        const float c = std::cos(ang), s = std::sin(ang);
        return v * c + cross(ax, v) * s + ax * (dot(ax, v) * (1.0f - c));
    };

    auto rotEuler = [&](const vec3 &v, float pitch, float roll, float yaw) -> vec3 {
        vec3 p = rotAxis(v, vec3{1.0f, 0.0f, 0.0f}, pitch);
        p = rotAxis(p, vec3{0.0f, 0.0f, 1.0f}, roll);
        return rotAxis(p, vec3{0.0f, 1.0f, 0.0f}, yaw);
    };

    auto updateBounds = [](RockMesh &rm) {
        rm.lo = rm.verts[0];
        rm.hi = rm.verts[0];
        for (const vec3 &p : rm.verts) {
            if (p.x < rm.lo.x) rm.lo.x = p.x;
            if (p.y < rm.lo.y) rm.lo.y = p.y;
            if (p.z < rm.lo.z) rm.lo.z = p.z;
            if (p.x > rm.hi.x) rm.hi.x = p.x;
            if (p.y > rm.hi.y) rm.hi.y = p.y;
            if (p.z > rm.hi.z) rm.hi.z = p.z;
        }
        rm.center = (rm.lo + rm.hi) * 0.5f;
    };

    auto makeRock = [&](const RockDef &rd) -> RockMesh {
        std::vector<Plane> planes;
        planes.reserve(6 + rd.nOblique);
        for (int i = 0; i < 6; ++i) {
            const float loD = (i == 2) ? 0.84f : 0.90f;
            planes.push_back(Plane{fNorm[i], r.r(loD, 1.02f)});
        }
        for (int i = 0; i < rd.nOblique; ++i) {
            vec3 n = r.dir();
            if (i < 2 && n.y < 0.25f) n = norm(vec3{n.x, std::abs(n.y) + 0.35f, n.z});
            const float d = (i < 2) ? r.r(0.75f, 0.92f) : r.r(0.70f, 0.95f);
            planes.push_back(Plane{n, d});
        }

        std::vector<Wave> waves;
        waves.reserve(rd.nWaves);
        for (int i = 0; i < rd.nWaves; ++i) {
            const int band = (i < 3) ? 0 : (i < 6 ? 1 : 2);
            const float freq = (band == 0) ? r.r(1.9f, 3.3f) :
                               (band == 1) ? r.r(3.9f, 6.6f) : r.r(7.0f, 9.5f);
            const float amp = (band == 0) ? r.r(0.024f, 0.044f) :
                              (band == 1) ? r.r(0.014f, 0.026f) : r.r(0.006f, 0.012f);
            waves.push_back(Wave{r.dir(), freq, r.r(0.0f, TAU), amp, band == 1});
        }
        const vec3 bedDir = r.dir();
        const float bedShift = r.r(-1.2f, 1.2f);
        const float bedAmp = r.r(0.012f, 0.026f);

        const int n = rd.seg;
        const int side = n + 1;
        RockMesh rm;
        rm.seg = n;
        rm.col = rd.col;
        rm.rough = rd.rough;
        rm.verts.reserve(6 * side * side);

        const float refR = (rd.half.x + rd.half.y + rd.half.z) * (1.0f / 3.0f);
        for (int f = 0; f < 6; ++f) {
            for (int j = 0; j <= n; ++j) {
                const float fv = ((float)j / (float)n) * 2.0f - 1.0f;
                for (int i = 0; i <= n; ++i) {
                    const float fu = ((float)i / (float)n) * 2.0f - 1.0f;
                    const vec3 dir = norm(fNorm[f] + fU[f] * fu + fV[f] * fv);

                    float smax = 0.0f;
                    for (const Plane &pl : planes) {
                        const float proj = dot(dir, pl.n);
                        if (proj > 0.0f) {
                            const float val = proj / pl.d;
                            if (val > smax) smax = val;
                        }
                    }
                    if (smax < 1e-6f) smax = 1.0f;
                    float sum = 0.0f;
                    for (const Plane &pl : planes) {
                        const float proj = dot(dir, pl.n);
                        if (proj > 0.0f) {
                            const float t = (proj / pl.d) / smax;
                            if (t > 1e-6f) sum += std::pow(t, rd.pNorm);
                        }
                    }
                    if (sum < 1e-6f) sum = 1.0f;
                    const float rBase = 1.0f / (smax * std::pow(sum, 1.0f / rd.pNorm));
                    vec3 uPt = dir * rBase;

                    float disp = 0.0f;
                    for (const Wave &w : waves) {
                        const float ph = dot(uPt, w.dir) * w.freq + w.phase;
                        const float v = w.ridge ? (0.6366f - std::abs(std::sin(ph))) : std::sin(ph);
                        disp += v * w.amp;
                    }
                    disp += std::tanh(dot(uPt, bedDir) * 4.5f - bedShift) * bedAmp;
                    disp = clampf(disp, -0.09f, 0.09f);

                    vec3 p = vec3{uPt.x * rd.half.x, uPt.y * rd.half.y, uPt.z * rd.half.z};
                    const vec3 nApprox = norm(vec3{
                        dir.x / rd.half.x, dir.y / rd.half.y, dir.z / rd.half.z
                    });
                    p += nApprox * (disp * rd.noiseAmp * refR);
                    rm.verts.push_back(rotEuler(p, rd.pitch, rd.roll, rd.yaw));
                }
            }
        }

        updateBounds(rm);
        const vec3 rawSpan = rm.hi - rm.lo;
        const float maxHalf = std::max(rd.half.x, std::max(rd.half.y, rd.half.z));
        const float rawMax = std::max(rawSpan.x, std::max(rawSpan.y, rawSpan.z));
        const float uScale = clampf((2.0f * maxHalf) / std::max(rawMax, 1e-4f), 0.78f, 1.55f);
        const vec3 rawC = rm.center;

        for (vec3 &p : rm.verts) p = (p - rawC) * uScale;
        updateBounds(rm);
        const float shiftY = rd.targetMinY - rm.lo.y;
        const float curTop = rm.hi.y + shiftY;
        const float yScale = (rd.clampTop && curTop > rd.targetMaxY)
            ? (rd.targetMaxY - rd.targetMinY) / std::max(rm.hi.y - rm.lo.y, 1e-4f)
            : 1.0f;
        const float loY0 = rm.lo.y;
        for (vec3 &p : rm.verts) {
            p.x += rd.pos.x;
            p.y = rd.targetMinY + (p.y - loY0) * yScale;
            p.z += rd.pos.z;
        }
        updateBounds(rm);
        return rm;
    };

    auto emitRock = [&](const RockMesh &rm) {
        m.st = S(rm.col, M_ROCK, rm.rough);
        const int n = rm.seg;
        const int side = n + 1;
        for (int f = 0; f < 6; ++f) {
            const int base = f * side * side;
            for (int j = 0; j < n; ++j) {
                for (int i = 0; i < n; ++i) {
                    const vec3 &a = rm.verts[base + j * side + i];
                    const vec3 &b = rm.verts[base + j * side + i + 1];
                    const vec3 &c = rm.verts[base + (j + 1) * side + i + 1];
                    const vec3 &d = rm.verts[base + (j + 1) * side + i];
                    const vec3 qN = cross(b - a, c - a);
                    const vec3 qC = (a + b + c + d) * 0.25f;
                    if (dot(qN, qC - rm.center) >= 0.0f) m.quad(a, b, c, d);
                    else m.quad(a, d, c, b);
                }
            }
        }
    };

    const int colDark = 0x6b6258;
    const int colLight = 0x8a8074;
    const float flip = r.chance(0.5f) ? 1.0f : -1.0f;

    const RockDef defs[5] = {
        {vec3{-0.22f * flip + r.r(-0.04f, 0.04f), 0.0f, -0.06f + r.r(-0.04f, 0.04f)},
         vec3{0.58f * r.r(0.95f, 1.03f), 0.65f, 0.50f * r.r(0.94f, 1.04f)},
         r.r(-0.16f, 0.16f), r.r(-0.16f, 0.16f), r.r(0.0f, TAU),
         r.r(8.6f, 11.8f), -0.15f, r.r(1.15f, 1.20f), true, 9, 9, 8,
         mixHex(colDark, colLight, r.r(0.62f, 0.86f)), r.r(0.95f, 1.18f)},
        {vec3{0.62f * flip + r.r(-0.04f, 0.04f), 0.0f, 0.08f + r.r(-0.05f, 0.05f)},
         vec3{0.50f * r.r(0.94f, 1.04f), 0.53f, 0.44f * r.r(0.94f, 1.05f)},
         r.r(-0.20f, 0.20f), r.r(-0.18f, 0.18f), r.r(0.0f, TAU),
         r.r(8.4f, 12.0f), -0.15f, 0.96f, true, 8, 8, 8,
         mixHex(colDark, colLight, r.r(0.14f, 0.38f)), r.r(0.95f, 1.20f)},
        {vec3{-0.87f * flip + r.r(-0.03f, 0.03f), 0.0f, 0.12f + r.r(-0.05f, 0.05f)},
         vec3{0.43f * r.r(0.94f, 1.05f), 0.44f, 0.37f * r.r(0.94f, 1.05f)},
         r.r(-0.22f, 0.22f), r.r(-0.20f, 0.20f), r.r(0.0f, TAU),
         r.r(8.0f, 11.6f), -0.15f, 0.78f, true, 7, 8, 8,
         mixHex(colDark, colLight, r.r(0.42f, 0.62f)), r.r(0.92f, 1.18f)},
        {vec3{0.18f * flip + r.r(-0.05f, 0.05f), 0.0f, 0.44f + r.r(-0.04f, 0.04f)},
         vec3{0.31f * r.r(0.94f, 1.06f), 0.31f, 0.27f * r.r(0.94f, 1.06f)},
         r.r(-0.24f, 0.24f), r.r(-0.24f, 0.24f), r.r(0.0f, TAU),
         r.r(7.8f, 11.4f), -0.15f, 0.54f, true, 6, 7, 7,
         mixHex(colDark, colLight, r.r(0.74f, 0.96f)), r.r(0.90f, 1.15f)},
        {vec3{1.09f * flip + r.r(-0.03f, 0.03f), 0.0f, -0.05f + r.r(-0.05f, 0.05f)},
         vec3{0.19f * r.r(0.92f, 1.08f), 0.20f, 0.18f * r.r(0.92f, 1.08f)},
         r.r(-0.26f, 0.26f), r.r(-0.26f, 0.26f), r.r(0.0f, TAU),
         r.r(7.5f, 11.2f), -0.15f, 0.36f, true, 5, 7, 6,
         mixHex(colDark, colLight, r.r(0.06f, 0.28f)), r.r(0.90f, 1.15f)}
    };

    RockMesh mains[5];
    float gLoX = 1e9f, gHiX = -1e9f, gLoZ = 1e9f, gHiZ = -1e9f;
    for (int i = 0; i < 5; ++i) {
        mains[i] = makeRock(defs[i]);
        if (mains[i].lo.x < gLoX) gLoX = mains[i].lo.x;
        if (mains[i].hi.x > gHiX) gHiX = mains[i].hi.x;
        if (mains[i].lo.z < gLoZ) gLoZ = mains[i].lo.z;
        if (mains[i].hi.z > gHiZ) gHiZ = mains[i].hi.z;
    }

    const float cX = 0.5f * (gLoX + gHiX);
    const float cZ = 0.5f * (gLoZ + gHiZ);
    const float rawW = std::max(gHiX - gLoX, 1e-4f);
    const float xFit = clampf(2.60f / rawW, 0.90f, 1.10f);
    const float heroGoalY = r.r(1.15f, 1.19f);
    const float heroCurY = mains[0].hi.y;
    const float heroYScale = (heroCurY < 1.13f || heroCurY > 1.20f)
        ? (heroGoalY + 0.15f) / std::max(heroCurY + 0.15f, 1e-4f)
        : 1.0f;

    for (int i = 0; i < 5; ++i) {
        for (vec3 &p : mains[i].verts) {
            p.x = (p.x - cX) * xFit;
            p.z -= cZ;
            if (i == 0) p.y = -0.15f + (p.y + 0.15f) * heroYScale;
        }
        updateBounds(mains[i]);
        emitRock(mains[i]);
    }

    struct Seam {
        int a, b;
        float zSign;
    };
    const Seam seams[7] = {
        {0, 2,  1.0f}, {0, 2, -1.0f}, {0, 1, -1.0f},
        {0, 3, -0.5f}, {1, 3,  1.0f}, {1, 4,  1.0f}, {1, 4, -1.0f}
    };
    for (int i = 0; i < 7; ++i) {
        const RockMesh &ma = mains[seams[i].a];
        const RockMesh &mb = mains[seams[i].b];
        const vec3 mid = (ma.center + mb.center) * 0.5f;
        vec3 ab = vec3{mb.center.x - ma.center.x, 0.0f, mb.center.z - ma.center.z};
        if (len(ab) < 1e-4f) ab = vec3{1.0f, 0.0f, 0.0f};
        vec3 perp = norm(vec3{ab.z * -1.0f, 0.0f, ab.x});
        if (perp.z * seams[i].zSign < 0.0f) perp = perp * -1.0f;
        const float reachA = std::abs(perp.x) * (ma.hi.x - ma.lo.x) * 0.38f +
                             std::abs(perp.z) * (ma.hi.z - ma.lo.z) * 0.38f;
        const float reachB = std::abs(perp.x) * (mb.hi.x - mb.lo.x) * 0.38f +
                             std::abs(perp.z) * (mb.hi.z - mb.lo.z) * 0.38f;
        const float push = std::min(reachA, reachB) * r.r(0.72f, 0.96f);
        vec3 cp = vec3{
            clampf(mid.x + perp.x * push + r.r(-0.04f, 0.04f), -1.20f, 1.20f),
            0.0f,
            mid.z + perp.z * push + r.r(-0.04f, 0.04f)
        };
        const float sz = r.r(0.085f, 0.135f);
        RockDef cd = {
            cp,
            vec3{sz * r.r(0.9f, 1.25f), sz * r.r(0.68f, 1.05f), sz * r.r(0.85f, 1.18f)},
            r.r(-0.5f, 0.5f), r.r(-0.5f, 0.5f), r.r(0.0f, TAU),
            r.r(6.8f, 10.6f), r.r(-0.075f, -0.03f), 0.35f, false, 3, 6, 5,
            mixHex(colDark, colLight, r.r(0.0f, 1.0f)), r.r(0.85f, 1.12f)
        };
        emitRock(makeRock(cd));
    }

    const int screeOwners[14] = {0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4};
    for (int i = 0; i < 14; ++i) {
        const RockMesh &mp = mains[screeOwners[i]];
        const float rx = (mp.hi.x - mp.lo.x) * 0.5f;
        const float rz = (mp.hi.z - mp.lo.z) * 0.5f;
        float ang = r.r(0.0f, TAU);
        vec3 d = vec3{std::cos(ang), 0.0f, std::sin(ang)};
        if (mp.center.x < -0.55f && d.x < -0.35f) d.x = std::abs(d.x);
        if (mp.center.x > 0.55f && d.x > 0.35f) d.x = std::abs(d.x) * -1.0f;
        d = norm(d);
        const float baseR = 1.0f / std::sqrt((d.x * d.x) / (rx * rx) + (d.z * d.z) / (rz * rz));
        const float dist = baseR * r.r(0.80f, 0.96f);
        vec3 sp = vec3{
            clampf(mp.center.x + d.x * dist, -1.26f, 1.26f),
            0.0f,
            mp.center.z + d.z * dist
        };
        const float sz = r.r(0.042f, 0.078f);
        RockDef sd = {
            sp,
            vec3{sz * r.r(0.85f, 1.35f), sz * r.r(0.55f, 0.95f), sz * r.r(0.80f, 1.25f)},
            r.r(-0.6f, 0.6f), r.r(-0.6f, 0.6f), r.r(0.0f, TAU),
            r.r(6.2f, 10.2f), r.r(-0.045f, -0.015f), 0.25f, false, 2, 5, 4,
            mixHex(colDark, colLight, r.r(0.0f, 1.0f)), r.r(0.85f, 1.10f)
        };
        emitRock(makeRock(sd));
    }

    for (int i = 0; i < 5; ++i) {
        const RockMesh &mp = mains[i];
        const float rx = (mp.hi.x - mp.lo.x) * 0.5f;
        const float rz = (mp.hi.z - mp.lo.z) * 0.5f;
        float ang = r.r(0.15f * PI, 0.85f * PI);
        if (i == 0 && r.chance(0.5f)) ang += PI;
        vec3 d = vec3{std::cos(ang), 0.0f, std::sin(ang)};
        if (mp.center.x < -0.55f && d.x < -0.25f) d.x = std::abs(d.x);
        if (mp.center.x > 0.55f && d.x > 0.25f) d.x = std::abs(d.x) * -1.0f;
        d = norm(d);
        const float baseR = 1.0f / std::sqrt((d.x * d.x) / (rx * rx) + (d.z * d.z) / (rz * rz));
        vec3 fp = vec3{
            clampf(mp.center.x + d.x * baseR * r.r(0.84f, 0.98f), -1.25f, 1.25f),
            0.0f,
            mp.center.z + d.z * baseR * r.r(0.84f, 0.98f)
        };
        const float w = r.r(0.055f, 0.095f);
        RockDef fd = {
            fp,
            vec3{w * r.r(0.95f, 1.35f), w * r.r(0.24f, 0.38f), w * r.r(0.80f, 1.20f)},
            r.r(-0.28f, 0.28f), r.r(-0.28f, 0.28f), r.r(0.0f, TAU),
            r.r(7.5f, 11.5f), r.r(-0.032f, -0.015f), 0.20f, false, 2, 5, 4,
            mixHex(colDark, colLight, r.r(0.05f, 0.95f)), r.r(0.80f, 1.05f)
        };
        emitRock(makeRock(fd));
    }

    m.X = X0;
}

static void dsFuelDrums(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsFuelDrums>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;
    const float Rb = 0.281f, Rh = 0.290f, H = 0.880f, HL = 0.440f;

    auto tint = [&](int hex, float f) {
        int cr = (int)clampf(((hex >> 16) & 255) * f, 0.0f, 255.0f);
        int cg = (int)clampf(((hex >> 8) & 255) * f, 0.0f, 255.0f);
        int cb = (int)clampf((hex & 255) * f, 0.0f, 255.0f);
        return (cr << 16) | (cg << 8) | cb;
    };

    auto discY = [&](float y, float rad, int seg, bool up) {
        vec3 c{0.0f, y, 0.0f};
        for (int i = 0; i < seg; i += 2) {
            float a0 = i * TAU / seg, a1 = (i + 1) * TAU / seg, a2 = (i + 2) * TAU / seg;
            vec3 p0{rad * std::cos(a0), y, rad * std::sin(a0)};
            vec3 p1{rad * std::cos(a1), y, rad * std::sin(a1)};
            vec3 p2{rad * std::cos(a2), y, rad * std::sin(a2)};
            if (up) m.quad(c, p2, p1, p0);
            else m.quad(c, p0, p1, p2);
        }
    };

    auto ringIn = [&](float r0, float y0, float r1, float y1, int seg) {
        for (int i = 0; i < seg; ++i) {
            float a0 = i * TAU / seg, a1 = (i + 1) * TAU / seg;
            vec3 p00{r0 * std::cos(a0), y0, r0 * std::sin(a0)};
            vec3 p10{r0 * std::cos(a1), y0, r0 * std::sin(a1)};
            vec3 p11{r1 * std::cos(a1), y1, r1 * std::sin(a1)};
            vec3 p01{r1 * std::cos(a0), y1, r1 * std::sin(a0)};
            m.quad(p00, p10, p11, p01);
        }
    };

    auto hoopR = [&](float y) {
        auto hump = [&](float c) {
            float d = std::fabs(y - c) / 0.036f;
            if (d >= 1.0f) return 0.0f;
            float t = 1.0f - d * d;
            return (Rh - Rb) * t * t;
        };
        return Rb + std::max(hump(0.296f), hump(0.584f));
    };

    auto drawHoop = [&](float cy, int seg, int baseCol, int wearCol) {
        m.st = S(baseCol, M_METAL, 0.72f, 0.0f, 0.28f);
        m.cyl({0.0f, cy - 0.034f, 0.0f}, {0.0f, cy - 0.012f, 0.0f}, Rb, Rh, seg, false);
        m.cyl({0.0f, cy + 0.012f, 0.0f}, {0.0f, cy + 0.034f, 0.0f}, Rh, Rb, seg, false);
        m.st = S(wearCol, M_METAL, 0.86f, 0.0f, 0.24f);
        m.cyl({0.0f, cy - 0.012f, 0.0f}, {0.0f, cy + 0.012f, 0.0f}, Rh, Rh, seg, false);
    };

    auto drawBung = [&](float x, float z, float yTop, float rad, bool brass, bool oily) {
        if (oily) {
            m.st = S(0x18130F, M_METAL, 0.48f, 0.0f, 0.18f);
            const mat4 Xb = m.X;
            m.X = Xb * mTrans({x, 0.0f, z});
            discY(yTop + 0.0014f, rad * 1.48f, 8, true);
            m.X = Xb;
        }
        m.st = S(0x494540, M_METAL, 0.74f, 0.0f, 0.45f);
        m.cyl({x, yTop, z}, {x, yTop + 0.011f, z}, rad * 1.16f, rad * 1.06f, 8, false);
        const mat4 Xb = m.X;
        m.X = Xb * mTrans({x, 0.0f, z});
        discY(yTop + 0.011f, rad * 1.06f, 8, true);
        m.st = S(brass ? 0x8A7138 : 0x737572, M_METAL, brass ? 0.54f : 0.58f, 0.0f, brass ? 0.70f : 0.62f);
        m.cyl({0.0f, yTop + 0.011f, 0.0f}, {0.0f, yTop + 0.022f, 0.0f}, rad * 0.72f, rad * 0.66f, 6, false);
        discY(yTop + 0.022f, rad * 0.66f, 6, true);
        m.st = S(0x3B3835, M_METAL, 0.72f, 0.0f, 0.50f);
        m.box({0.0f, yTop + 0.024f, 0.0f}, {rad * 0.46f, 0.003f, rad * 0.14f});
        m.X = Xb;
    };

    auto drawChime = [&](bool isTop, int seg, int col, float rough, float metal, bool inner) {
        m.st = S(col, M_METAL, rough, 0.0f, metal);
        if (isTop) {
            m.cyl({0.0f, H - 0.024f, 0.0f}, {0.0f, H - 0.005f, 0.0f}, Rh, Rh, seg, false);
            m.cyl({0.0f, H - 0.005f, 0.0f}, {0.0f, H, 0.0f}, Rh, Rb - 0.003f, seg, false);
            if (inner) ringIn(Rb - 0.003f, H - 0.022f, Rb - 0.003f, H, seg);
        } else {
            m.cyl({0.0f, 0.005f, 0.0f}, {0.0f, 0.024f, 0.0f}, Rh, Rh, seg, false);
            m.cyl({0.0f, 0.0f, 0.0f}, {0.0f, 0.005f, 0.0f}, Rb - 0.003f, Rh, seg, false);
            if (inner) ringIn(Rb - 0.003f, 0.0f, Rb - 0.003f, 0.022f, seg);
        }
    };

    auto peelPatch = [&](float y0, float a0, float rY, float rA, float ph, bool rust, float radOff) {
        m.st = S(rust ? 0x66371F : 0x5E5B55, M_METAL, rust ? 0.92f : 0.78f, 0.0f, rust ? 0.10f : 0.36f);
        float rc = Rb + radOff;
        vec3 c{rc * std::cos(a0), y0, rc * std::sin(a0)};
        vec3 pts[8];
        for (int i = 0; i < 8; ++i) {
            float t = i * TAU / 8.0f;
            float lr = 0.78f + 0.24f * std::sin(t * 3.0f + ph) + 0.12f * std::cos(t * 2.0f - ph * 1.4f);
            float a = a0 - rA * lr * std::cos(t);
            float y = clampf(y0 + rY * lr * std::sin(t), 0.030f, H - 0.030f);
            pts[i] = {rc * std::cos(a), y, rc * std::sin(a)};
        }
        for (int i = 0; i < 8; i += 2) m.quad(c, pts[i], pts[(i + 1) & 7], pts[(i + 2) & 7]);
    };

    auto drawRustWave = [&](int seg, float baseH, float ph) {
        auto hAt = [&](float a) {
            float h = baseH + 0.042f * std::sin(a * 2.0f + ph) + 0.026f * std::sin(a * 5.0f + ph * 1.7f)
                    + 0.015f * std::cos(a * 8.0f - ph * 0.8f);
            return clampf(h, 0.048f, 0.252f);
        };
        for (int i = 0; i < seg; ++i) {
            float a0 = i * TAU / seg, a1 = (i + 1) * TAU / seg;
            float h0 = hAt(a0), h1 = hAt(a1);
            float c0 = std::cos(a0), s0 = std::sin(a0), c1 = std::cos(a1), s1 = std::sin(a1);
            m.st = S(0x463026, M_METAL, 0.91f, 0.0f, 0.12f);
            float rt = Rb + 0.0010f;
            m.quad({rt * c0, h0, rt * s0}, {rt * c0, h0 + 0.018f, rt * s0},
                   {rt * c1, h1 + 0.018f, rt * s1}, {rt * c1, h1, rt * s1});
            m.st = S(0x6E3B21, M_METAL, 0.94f, 0.0f, 0.08f);
            float rm = Rb + 0.0017f;
            m.quad({rm * c0, 0.020f, rm * s0}, {rm * c0, h0, rm * s0},
                   {rm * c1, h1, rm * s1}, {rm * c1, 0.020f, rm * s1});
            m.st = S(0x4E2818, M_METAL, 0.96f, 0.0f, 0.08f);
            float rb = Rb + 0.0024f, l0 = h0 * 0.48f + 0.020f, l1 = h1 * 0.48f + 0.020f;
            m.quad({rb * c0, 0.020f, rb * s0}, {rb * c0, l0, rb * s0},
                   {rb * c1, l1, rb * s1}, {rb * c1, 0.020f, rb * s1});
        }
    };

    auto drawIntactDrum = [&](int paintHex, int bandHex, bool lying, float roll, bool oilyLeak) {
        const int seg = 20;
        const float ph = r.r(0.0f, TAU);
        m.st = S(paintHex, M_METAL, 0.68f, 0.0f, 0.26f);
        if (bandHex >= 0) {
            m.cyl({0.0f, 0.020f, 0.0f}, {0.0f, 0.340f, 0.0f}, Rb, Rb, seg, false);
            m.cyl({0.0f, 0.540f, 0.0f}, {0.0f, H - 0.022f, 0.0f}, Rb, Rb, seg, false);
            m.st = S(bandHex, M_METAL, 0.72f, 0.0f, 0.16f);
            m.cyl({0.0f, 0.340f, 0.0f}, {0.0f, 0.540f, 0.0f}, Rb + 0.0005f, Rb + 0.0005f, seg, false);
        } else {
            m.cyl({0.0f, 0.020f, 0.0f}, {0.0f, H - 0.022f, 0.0f}, Rb, Rb, seg, false);
        }
        int wear = tint(paintHex, 0.64f);
        drawHoop(0.296f, seg, paintHex, r.chance(0.6f) ? 0x563928 : wear);
        drawHoop(0.584f, seg, paintHex, wear);
        drawChime(true, seg, 0x4A382C, 0.85f, 0.26f, true);
        drawChime(false, seg, 0x4D2A1A, 0.94f, 0.10f, lying);
        m.st = S(tint(paintHex, 0.88f), M_METAL, 0.72f, 0.0f, 0.24f);
        discY(H - 0.022f, Rb - 0.002f, seg, true);
        m.st = S(lying ? tint(paintHex, 0.82f) : 0x462819, M_METAL, lying ? 0.78f : 0.95f, 0.0f, 0.12f);
        discY(0.022f, Rb - 0.002f, seg, false);
        drawBung(0.175f, 0.0f, H - 0.022f, 0.027f, false, oilyLeak);
        drawBung(-0.192f, 0.0f, H - 0.022f, 0.015f, r.chance(0.5f), false);

        if (lying) {
            m.st = S(0x5E3520, M_METAL, 0.93f, 0.0f, 0.10f);
            float rm = Rb + 0.0017f;
            m.cyl({0.0f, 0.022f, 0.0f}, {0.0f, 0.066f, 0.0f}, rm, rm, seg, false);
            m.cyl({0.0f, H - 0.068f, 0.0f}, {0.0f, H - 0.024f, 0.0f}, rm, rm, seg, false);
            const float panels[3][2] = {{0.064f, 0.258f}, {0.336f, 0.544f}, {0.622f, 0.814f}};
            for (int p = 0; p < 3; ++p) {
                float y0 = panels[p][0], y1 = panels[p][1];
                for (int i = 0; i < 6; ++i) {
                    float a0 = roll - 0.82f + i * (1.64f / 6.0f);
                    float a1 = roll - 0.82f + (i + 1) * (1.64f / 6.0f);
                    float rL = Rb + 0.0020f;
                    m.st = S((i == 2 || i == 3) ? 0x4E2818 : 0x6B3A21, M_METAL, 0.95f, 0.0f, 0.08f);
                    m.quad({rL * std::cos(a0), y0, rL * std::sin(a0)}, {rL * std::cos(a0), y1, rL * std::sin(a0)},
                           {rL * std::cos(a1), y1, rL * std::sin(a1)}, {rL * std::cos(a1), y0, rL * std::sin(a1)});
                }
            }
            if (oilyLeak) {
                m.st = S(0x16110D, M_METAL, 0.46f, 0.0f, 0.22f);
                float ca = std::cos(roll), sa = std::sin(roll);
                float tx = -sa, tz = ca, ys = H - 0.0205f;
                vec3 p0{0.175f - 0.022f * tx, ys, -0.022f * tz};
                vec3 p1{0.175f + 0.022f * tx, ys, 0.022f * tz};
                vec3 p2{0.270f * ca + 0.017f * tx, ys, 0.270f * sa + 0.017f * tz};
                vec3 p3{0.270f * ca - 0.017f * tx, ys, 0.270f * sa - 0.017f * tz};
                m.quad(p0, p1, p2, p3);
            }
            peelPatch(0.44f, roll + 2.35f, 0.048f, 0.22f, ph, true, 0.0020f);
            peelPatch(0.71f, roll - 2.10f, 0.036f, 0.17f, ph + 2.1f, false, 0.0020f);
        } else {
            drawRustWave(seg, r.r(0.11f, 0.16f), ph);
            peelPatch(0.43f, r.r(0.0f, TAU), 0.046f, 0.21f, ph, true, 0.0020f);
            peelPatch(0.71f, r.r(0.0f, TAU), 0.038f, 0.18f, ph + 1.9f, false, 0.0020f);
        }
    };

    auto drawDentedDrum = [&](int paintHex) {
        const int seg = 24, nY = 17;
        const float ys[nY] = {0.020f, 0.095f, 0.175f, 0.260f, 0.286f, 0.310f, 0.336f, 0.388f,
                              0.440f, 0.492f, 0.544f, 0.570f, 0.596f, 0.620f, 0.705f, 0.785f, H - 0.022f};
        const float ph = r.r(0.0f, TAU);
        auto angDiff = [](float a, float b) {
            float d = a - b;
            while (d > PI) d -= TAU;
            while (d < -PI) d += TAU;
            return d;
        };
        auto pt = [&](int i, int j) {
            float a = i * TAU / seg, y = ys[j];
            float rad = hoopR(y);
            float da1 = angDiff(a, 1.57f) / 0.44f, dy1 = (y - 0.455f) / 0.145f;
            float d1 = da1 * da1 + dy1 * dy1;
            rad -= 0.088f * std::exp(-d1);
            if (d1 > 0.7f && d1 < 3.5f) rad += 0.011f * std::exp(-(d1 - 1.75f) * (d1 - 1.75f));
            float da2 = angDiff(a, 0.96f) / 0.26f, dy2 = (y - 0.225f) / 0.078f;
            rad -= 0.036f * std::exp(-(da2 * da2 + dy2 * dy2));
            return vec3{rad * std::cos(a), y, rad * std::sin(a)};
        };
        const int holes[3][2] = {{6, 8}, {5, 7}, {7, 13}};
        auto isHole = [&](int i, int j) {
            for (int k = 0; k < 3; ++k) if (holes[k][0] == i && holes[k][1] == j) return true;
            return false;
        };
        for (int j = 0; j < nY - 1; ++j) {
            float ym = 0.5f * (ys[j] + ys[j + 1]);
            bool isCrest = (j == 4 || j == 11);
            for (int i = 0; i < seg; ++i) {
                float a = (i + 0.5f) * TAU / seg;
                if (isHole(i, j)) continue;
                vec3 p00 = pt(i, j), p01 = pt(i, j + 1), p11 = pt(i + 1, j + 1), p10 = pt(i + 1, j);
                float hRust = 0.135f + 0.045f * std::sin(a * 2.0f + ph) + 0.024f * std::sin(a * 5.0f - ph);
                if (ym < hRust * 0.58f) m.st = S(0x4E2818, M_METAL, 0.96f, 0.0f, 0.08f);
                else if (ym < hRust) m.st = S(0x6E3B21, M_METAL, 0.94f, 0.0f, 0.08f);
                else if (isCrest) m.st = S(0x523B2E, M_METAL, 0.86f, 0.0f, 0.28f);
                else m.st = S(paintHex, M_METAL, 0.70f, 0.0f, 0.26f);
                m.quad(p00, p01, p11, p10);
            }
        }
        for (int k = 0; k < 3; ++k) {
            int i = holes[k][0], j = holes[k][1];
            vec3 p00 = pt(i, j), p01 = pt(i, j + 1), p11 = pt(i + 1, j + 1), p10 = pt(i + 1, j);
            vec3 ctr = (p00 + p01 + p11 + p10) * 0.25f;
            vec3 inDir = norm({-ctr.x, 0.0f, -ctr.z});
            vec3 q00 = p00 + inDir * 0.036f, q01 = p01 + inDir * 0.036f;
            vec3 q11 = p11 + inDir * 0.036f, q10 = p10 + inDir * 0.036f;
            m.st = S(0x14100F, M_METAL, 0.94f, 0.0f, 0.12f);
            m.quad(q00, q01, q11, q10);
            m.quad(p00, q00, q01, p01);
            m.quad(p01, q01, q11, p11);
            m.quad(p11, q11, q10, p10);
            m.quad(p10, q10, q00, p00);
            m.st = S(0x74706B, M_METAL, 0.56f, 0.0f, 0.65f);
            vec3 outDir = inDir * -1.0f;
            vec3 e0 = lerp(p00, p01, 0.5f), e1 = lerp(p01, p11, 0.5f);
            vec3 e2 = lerp(p11, p10, 0.5f), e3 = lerp(p10, p00, 0.5f);
            m.quad(p00, p01, e0 + inDir * 0.014f, lerp(p00, ctr, 0.28f) + inDir * 0.012f);
            m.quad(p01, p11, e1 + inDir * 0.015f, lerp(p01, ctr, 0.28f) + outDir * 0.004f);
            m.quad(p11, p10, e2 + inDir * 0.014f, lerp(p11, ctr, 0.28f) + inDir * 0.012f);
            m.quad(p10, p00, e3 + inDir * 0.015f, lerp(p10, ctr, 0.28f) + outDir * 0.004f);
            m.st = S(0x4E2B19, M_METAL, 0.92f, 0.0f, 0.12f);
            for (int s = 0; s < 2; ++s) {
                float yA = ys[j - s], yB = (s == 0) ? ys[j] : ys[j - 1];
                if (s == 0) { yA = ys[j]; yB = ys[j] - 0.045f; }
                else { yA = ys[j] - 0.045f; yB = ys[j] - 0.105f; }
                float w = (s == 0) ? 0.020f : 0.012f;
                vec3 tang = norm({-ctr.z, 0.0f, ctr.x});
                vec3 baseA = {ctr.x, yA, ctr.z}, baseB = {ctr.x, yB, ctr.z};
                vec3 sO = outDir * 0.008f;
                if (k == 0) { baseA = ctr + outDir * 0.004f; baseB = ctr + outDir * 0.002f; baseA.y = yA; baseB.y = yB; }
                m.quad(baseA - tang * w + sO, baseB - tang * (w * 0.7f) + sO,
                       baseB + tang * (w * 0.7f) + sO, baseA + tang * w + sO);
            }
        }
        drawChime(true, seg, 0x4E3426, 0.86f, 0.26f, true);
        drawChime(false, seg, 0x4D2A1A, 0.94f, 0.10f, false);
        m.st = S(tint(paintHex, 0.85f), M_METAL, 0.74f, 0.0f, 0.24f);
        discY(H - 0.022f, Rb - 0.002f, seg, true);
        m.st = S(0x462819, M_METAL, 0.95f, 0.0f, 0.10f);
        discY(0.022f, Rb - 0.002f, seg, false);
        drawBung(0.175f, 0.0f, H - 0.022f, 0.027f, false, true);
        drawBung(-0.192f, 0.0f, H - 0.022f, 0.015f, true, false);
        peelPatch(0.71f, 2.28f, 0.044f, 0.20f, ph, true, 0.0022f);
        peelPatch(0.41f, -0.55f, 0.042f, 0.20f, ph + 1.5f, false, 0.0022f);
    };

    auto drawChock = [&](float xc, float sideSign) {
        const mat4 Xc = m.X;
        m.X = Xc * mQuat(qaxis({0.0f, 1.0f, 0.0f}, sideSign < 0.0f ? PI : 0.0f));
        m.st = S(0x5B4733, M_WOOD, 0.90f, 0.0f, 0.0f);
        float x0 = xc - 0.052f, x1 = xc + 0.052f;
        float z0 = 0.075f, z1 = 0.215f, z2 = 0.190f, y2 = 0.066f;
        m.quad({x0, 0.0f, z0}, {x1, 0.0f, z0}, {x1, 0.0f, z1}, {x0, 0.0f, z1});
        m.quad({x0, 0.0f, z1}, {x1, 0.0f, z1}, {x1, y2, z2}, {x0, y2, z2});
        m.quad({x1, 0.0f, z0}, {x0, 0.0f, z0}, {x0, y2, z2}, {x1, y2, z2});
        m.quad({x1, 0.0f, z0}, {x1, 0.0f, z1}, {x1, y2, z2}, {x1, y2 * 0.5f, 0.5f * (z0 + z2)});
        m.quad({x0, 0.0f, z0}, {x0, y2 * 0.5f, 0.5f * (z0 + z2)}, {x0, y2, z2}, {x0, 0.0f, z1});
        m.X = Xc;
    };

    auto drawPuddle = [&](float cx, float cz, float rx, float rz, float y0, float y1, int seg, float ph, int col, float rough, float metal) {
        m.st = S(col, M_METAL, rough, 0.0f, metal);
        vec3 ct{cx, y1, cz};
        std::vector<vec3> top(seg), bot(seg);
        for (int i = 0; i < seg; ++i) {
            float a = i * TAU / seg;
            float lobe = 0.88f + 0.12f * std::sin(a * 3.0f + ph) + 0.07f * std::cos(a * 5.0f - ph * 1.2f);
            float dx = rx * lobe * std::cos(a), dz = rz * lobe * std::sin(a);
            top[i] = {cx + dx, y1, cz + dz};
            bot[i] = {cx + dx * 1.04f, y0, cz + dz * 1.04f};
        }
        for (int i = 0; i < seg; i += 2) m.quad(ct, top[(i + 2) % seg], top[i + 1], top[i]);
        for (int i = 0; i < seg; ++i) {
            int n = (i + 1) % seg;
            m.quad(bot[i], top[i], top[n], bot[n]);
        }
    };

    auto placeStanding = [&](float px, float pz, float yaw, int col, int band, bool hero) {
        m.X = X0 * mTrans({px, 0.0f, pz}) * mQuat(qaxis({0.0f, 1.0f, 0.0f}, yaw));
        if (hero) drawDentedDrum(col);
        else drawIntactDrum(col, band, false, 0.0f, false);
    };

    auto placeLying = [&](float px, float pz, float phi, float roll, int col, int band, bool leak) {
        m.X = X0 * mTrans({px, 0.0f, pz}) * mQuat(qaxis({0.0f, 1.0f, 0.0f}, phi));
        drawChock(-0.144f, 1.0f);
        drawChock(0.144f, -1.0f);
        m.X = X0 * mTrans({px, Rh, pz}) * mQuat(qaxis({0.0f, 1.0f, 0.0f}, phi))
            * mQuat(qaxis({0.0f, 0.0f, 1.0f}, -PI * 0.5f))
            * mTrans({0.0f, -HL, 0.0f})
            * mQuat(qaxis({0.0f, 1.0f, 0.0f}, roll));
        drawIntactDrum(col, band, true, roll, leak);
    };

    float dr = r.r(0.92f, 1.06f);
    placeStanding(-0.34f, -0.35f, r.r(0.0f, TAU), tint(0x4A523B, dr), -1, false);
    placeStanding(0.30f, -0.39f, r.r(0.0f, TAU), tint(0x384F60, r.r(0.92f, 1.06f)), tint(0x9A9282, 0.96f), false);
    placeStanding(0.00f, 0.21f, 0.24f + r.r(-0.14f, 0.14f), tint(0x7A3229, r.r(0.94f, 1.06f)), -1, true);

    float l3x = -0.82f, l3z = 0.17f, l3phi = -1.25f, l3roll = 0.42f;
    placeLying(l3x, l3z, l3phi, l3roll, tint(0x9B7830, r.r(0.92f, 1.06f)), tint(0x3A3733, 1.0f), true);
    placeLying(0.74f, 0.11f, 1.10f, r.r(-0.5f, 0.5f), tint(0x3A5450, r.r(0.92f, 1.06f)), -1, false);

    m.X = X0;
    float pOff = r.r(0.0f, TAU);
    drawPuddle(-0.38f, 0.48f, 0.58f, 0.42f, 0.0f, 0.0022f, 20, pOff, 0x221C16, 0.86f, 0.04f);
    drawPuddle(-0.56f, 0.55f, 0.34f, 0.25f, 0.0018f, 0.0038f, 18, pOff + 1.4f, 0x12100E, 0.45f, 0.24f);
    drawPuddle(-0.62f, 0.55f, 0.15f, 0.12f, 0.0034f, 0.0050f, 14, pOff + 2.7f, 0x0C0B0A, 0.45f, 0.28f);
    drawPuddle(0.08f, 0.54f, 0.055f, 0.045f, 0.0f, 0.0028f, 8, pOff + 0.5f, 0x16120E, 0.46f, 0.22f);
    drawPuddle(0.24f, 0.49f, 0.038f, 0.032f, 0.0f, 0.0026f, 8, pOff + 2.1f, 0x1A1511, 0.48f, 0.20f);
    drawPuddle(-0.14f, 0.72f, 0.042f, 0.035f, 0.0f, 0.0026f, 8, pOff + 3.4f, 0x18130F, 0.48f, 0.20f);

    float bx = l3x + 0.418f * std::cos(l3phi) - 0.175f * std::sin(l3roll) * std::sin(l3phi);
    float by = Rh - 0.175f * std::cos(l3roll);
    float bz = l3z - 0.418f * std::sin(l3phi) - 0.175f * std::sin(l3roll) * std::cos(l3phi);
    m.st = S(0x14100C, M_METAL, 0.45f, 0.0f, 0.25f);
    m.cyl({bx, by - 0.014f, bz}, {bx, 0.004f, bz}, 0.005f, 0.0035f, 6, false);

    m.X = X0;
}

static void dsRadioPost(MB &m) {
  if (NightMesh::append<grid_placed_dsRadioPost>(m, 123u)) return;
  const mat4 X0 = m.X;
  Rng r(1234);

  auto xfP = [](vec3 o, float yaw, vec3 p) {
    float cs = std::cos(yaw), sn = std::sin(yaw);
    return vec3{o.x + p.x * cs + p.z * sn, o.y + p.y, o.z - p.x * sn + p.z * cs};
  };
  auto drawRibbon = [&](const std::vector<vec3> &pts, float w, vec3 up) {
    for (size_t i = 0; i + 1 < pts.size(); ++i) {
      vec3 d = pts[i + 1] - pts[i];
      if (len(d) < 1e-5f) continue;
      vec3 sd = norm(cross(d, up)) * (w * 0.5f);
      vec3 a = pts[i] - sd, b = pts[i] + sd, c = pts[i + 1] + sd, e = pts[i + 1] - sd;
      m.quad(a, b, c, e);
      m.quad(e, c, b, a);
    }
  };
  auto rotToUp = [](vec3 up) {
    vec3 ax = cross(vec3{0, 1, 0}, up);
    float al = len(ax);
    if (al < 1e-4f) return up.y < 0 ? qaxis(vec3{1, 0, 0}, float(PI)) : qaxis(vec3{0, 1, 0}, 0.f);
    return qaxis(ax / al, std::acos(clampf(up.y, -1.f, 1.f)));
  };

  // Palette (roughness >= 0.45 except chrome & glass)
  const Finish woodTop = S(0x7A5E3E, M_WOOD, 0.64f, 0, 0.0f);
  const Finish olive = S(0x454E37, M_CARPAINT, 0.56f, 0, 0.16f);
  const Finish oliveDk = S(0x2F3626, M_METAL, 0.54f, 0, 0.34f);
  const Finish oliveLt = S(0x5B6246, M_PLAIN, 0.66f, 0, 0.05f);
  const Finish steelDk = S(0x3A3D40, M_METAL, 0.48f, 0, 0.78f);
  const Finish steelMd = S(0x7C8284, M_METAL, 0.46f, 0, 0.82f);
  const Finish chrome = S(0xC6CACD, M_METAL, 0.22f, 0, 0.95f);
  const Finish brass = S(0x9E8242, M_METAL, 0.46f, 0, 0.84f);
  const Finish rubber = S(0x202224, M_RUBBER, 0.84f, 0, 0.0f);
  const Finish bakelite = S(0x292826, M_PLAIN, 0.48f, 0, 0.05f);
  const Finish canvas = S(0x6B654B, M_CLOTH, 0.90f, 0, 0.0f);
  const Finish sandbag = S(0x7B6B4F, M_CLOTH, 0.92f, 0, 0.0f);
  const Finish rust = S(0x683E26, M_ROCK, 0.86f, 0, 0.12f);
  const Finish mapPap = S(0xC9BEA0, M_PLAIN, 0.85f, 0, 0.0f);
  const Finish mapInk = S(0x887C62, M_PLAIN, 0.86f, 0, 0.0f);
  const Finish routeRd = S(0x9E3D2F, M_PLAIN, 0.72f, 0, 0.0f);
  const Finish dialGl = S(0x8FA878, M_PLAIN, 0.18f, 0.75f, 0.0f);
  const Finish ledRed = S(0xD94228, M_PLAIN, 0.22f, 1.35f, 0.0f);
  const Finish bulbGl = S(0xFFD690, M_PLAIN, 0.15f, 2.60f, 0.0f);
  const Finish shadeIn = S(0xDACDB0, M_PLAIN, 0.50f, 0.20f, 0.0f);
  const Finish pinR = S(0xA63529, M_PLAIN, 0.52f, 0, 0.0f);
  const Finish pinB = S(0x2F567E, M_PLAIN, 0.52f, 0, 0.0f);
  const Finish pinY = S(0xC29A34, M_PLAIN, 0.52f, 0, 0.0f);
  const Finish penYel = S(0xBE9432, M_PLAIN, 0.58f, 0, 0.0f);
  const Finish penWd = S(0xC6A672, M_WOOD, 0.70f, 0, 0.0f);

  const float TY = 0.740f;
  const float PIf = float(PI);
  const float TAUf = float(TAU);

  // 1. Folding table (1.20 m x 0.64 m, top at Y = 0.740 m)
  m.X = X0;
  m.st = woodTop;
  m.roundBox(vec3{0, TY - 0.014f, 0}, vec3{0.314f, 0.014f, 0.594f}, 0.004f);

  m.st = olive;
  m.box(vec3{0.318f, TY - 0.016f, 0}, vec3{0.004f, 0.016f, 0.594f});
  m.box(vec3{-0.318f, TY - 0.016f, 0}, vec3{0.004f, 0.016f, 0.594f});
  m.box(vec3{0, TY - 0.016f, 0.598f}, vec3{0.314f, 0.016f, 0.004f});
  m.box(vec3{0, TY - 0.016f, -0.598f}, vec3{0.314f, 0.016f, 0.004f});
  for (int sx : {-1, 1}) for (int sz : {-1, 1}) {
    m.st = steelDk;
    m.cyl(vec3{sx * 0.314f, TY - 0.032f, sz * 0.594f}, vec3{sx * 0.314f, TY, sz * 0.594f}, 0.010f, 0.010f, 6, true);
    m.st = steelMd;
    m.box(vec3{sx * 0.304f, TY + 0.0005f, sz * 0.584f}, vec3{0.004f, 0.0012f, 0.004f});
  }

  // Under-table apron frame
  m.st = oliveDk;
  for (int sx : {-1, 1})
    m.box(vec3{sx * 0.264f, TY - 0.045f, 0}, vec3{0.012f, 0.017f, 0.545f});
  for (int sz : {-1, 1})
    m.box(vec3{0, TY - 0.045f, sz * 0.540f}, vec3{0.258f, 0.017f, 0.012f});
  m.box(vec3{0, TY - 0.042f, 0}, vec3{0.258f, 0.014f, 0.012f});

  // Folding H-frame legs, rubber feet, crossbars & lock braces
  for (int sz : {-1, 1}) {
    float topZ = sz * 0.495f, botZ = sz * 0.535f;
    float topY = 0.688f, botY = 0.026f;
    for (int sx : {-1, 1}) {
      vec3 a{sx * 0.245f, topY, topZ};
      vec3 b{sx * 0.268f, botY, botZ};
      m.st = olive;
      m.cyl(a, b, 0.013f, 0.013f, 7, false);
      m.st = rubber;
      m.cyl(vec3{b.x, 0.0f, b.z}, vec3{b.x, 0.036f, b.z}, 0.021f, 0.017f, 6, true);
      m.st = steelDk;
      m.box(vec3{sx * 0.248f, topY + 0.008f, topZ}, vec3{0.018f, 0.016f, 0.022f});
      float t = (0.43f - botY) / (topY - botY);
      vec3 bl = lerp(b, a, t);
      vec3 ba{sx * 0.254f, 0.686f, sz * 0.285f};
      m.st = r.chance(0.35f) ? rust : steelMd;
      m.cyl(bl, ba, 0.006f, 0.006f, 5, false);
      m.st = steelDk;
      m.box(lerp(bl, ba, 0.5f), vec3{0.009f, 0.010f, 0.012f});
    }
    float tc = (0.21f - botY) / (topY - botY);
    float cx = lerp(0.268f, 0.245f, tc), cz = lerp(botZ, topZ, tc);
    m.st = oliveDk;
    m.cyl(vec3{-cx, 0.21f, cz}, vec3{cx, 0.21f, cz}, 0.010f, 0.010f, 6, false);
  }

  // 2. Field radio transceiver (angled toward operator at +X,+Z)
  const vec3 rPos{-0.04f, TY, -0.26f};
  const float rYaw = -0.18f;
  m.X = X0 * mTrans(rPos) * mQuat(qaxis(vec3{0, 1, 0}, rYaw));

  // Rubber shock feet
  m.st = rubber;
  for (int sx : {-1, 1}) for (int sz : {-1, 1})
    m.cyl(vec3{sx * 0.102f, 0.0f, sz * 0.158f}, vec3{sx * 0.102f, 0.016f, sz * 0.158f}, 0.014f, 0.012f, 5, true);
  // Chassis & protective front bezel
  m.st = olive;
  m.roundBox(vec3{0, 0.116f, 0}, vec3{0.125f, 0.102f, 0.185f}, 0.008f);
  m.st = oliveDk;
  m.box(vec3{0.124f, 0.116f, 0}, vec3{0.004f, 0.090f, 0.172f});
  m.box(vec3{0.130f, 0.210f, 0}, vec3{0.008f, 0.006f, 0.178f});
  m.box(vec3{0.130f, 0.022f, 0}, vec3{0.008f, 0.006f, 0.178f});
  m.box(vec3{0.130f, 0.116f, 0.174f}, vec3{0.008f, 0.096f, 0.006f});
  m.box(vec3{0.130f, 0.116f, -0.174f}, vec3{0.008f, 0.096f, 0.006f});

  // Protective steel grab handles
  m.st = steelDk;
  for (int sz : {-1, 1}) {
    float hz = sz * 0.168f;
    m.tube({vec3{0.124f, 0.042f, hz}, vec3{0.158f, 0.048f, hz}, vec3{0.158f, 0.184f, hz}, vec3{0.124f, 0.190f, hz}}, 0.0065f, 4);
  }
  // Backlit dial & frequency drum window
  m.st = bakelite;
  m.box(vec3{0.129f, 0.156f, 0.078f}, vec3{0.005f, 0.024f, 0.060f});
  m.st = dialGl;
  m.box(vec3{0.132f, 0.156f, 0.078f}, vec3{0.003f, 0.017f, 0.052f});
  m.st = routeRd;
  m.box(vec3{0.135f, 0.156f, 0.088f}, vec3{0.001f, 0.014f, 0.0018f});
  m.st = bakelite;
  m.box(vec3{0.129f, 0.160f, -0.028f}, vec3{0.005f, 0.017f, 0.038f});
  m.st = mapPap;
  for (int i = -1; i <= 1; ++i)
    m.box(vec3{0.133f, 0.160f, -0.028f + i * 0.020f}, vec3{0.002f, 0.009f, 0.007f});

  // Power indicator & toggle switches
  m.st = brass;
  m.cyl(vec3{0.127f, 0.165f, -0.090f}, vec3{0.134f, 0.165f, -0.090f}, 0.007f, 0.006f, 6, true);
  m.st = ledRed;
  m.ball(vec3{0.135f, 0.165f, -0.090f}, vec3{0.0045f, 0.0045f, 0.0045f}, 6, 3);
  for (int i = 0; i < 2; ++i) {
    float tz = -0.118f - i * 0.024f;
    m.st = steelMd;
    m.cyl(vec3{0.127f, 0.164f, tz}, vec3{0.133f, 0.164f, tz}, 0.0055f, 0.0045f, 5, true);
    m.st = chrome;
    m.cyl(vec3{0.132f, 0.164f, tz}, vec3{0.148f, 0.164f + (i == 0 ? 0.008f : -0.007f), tz}, 0.0024f, 0.0020f, 5, true);
  }
  // Knobs
  m.st = rubber;
  m.cyl(vec3{0.127f, 0.080f, 0.082f}, vec3{0.134f, 0.080f, 0.082f}, 0.026f, 0.024f, 8, true);
  m.cyl(vec3{0.134f, 0.080f, 0.082f}, vec3{0.156f, 0.080f, 0.082f}, 0.019f, 0.017f, 8, true);
  m.st = chrome;
  m.box(vec3{0.156f, 0.089f, 0.082f}, vec3{0.003f, 0.004f, 0.0025f});
  m.st = bakelite;
  m.cyl(vec3{0.127f, 0.080f, 0.014f}, vec3{0.149f, 0.080f, 0.014f}, 0.017f, 0.014f, 7, true);
  m.box(vec3{0.150f, 0.083f, 0.014f}, vec3{0.003f, 0.012f, 0.003f});
  for (float ky : {0.060f, 0.104f}) {
    m.st = rubber;
    m.cyl(vec3{0.127f, ky, -0.036f}, vec3{0.146f, ky, -0.036f}, 0.0115f, 0.010f, 6, true);
  }
  // Handset bayonet socket
  m.st = brass;
  m.cyl(vec3{0.126f, 0.064f, 0.132f}, vec3{0.146f, 0.064f, 0.132f}, 0.0105f, 0.0095f, 6, true);
  // Speaker grille with horizontal louvers
  m.st = rubber;
  m.box(vec3{0.127f, 0.082f, -0.112f}, vec3{0.003f, 0.036f, 0.042f});
  m.st = oliveLt;
  for (int i = 0; i < 4; ++i)
    m.box(vec3{0.130f, 0.056f + i * 0.017f, -0.112f}, vec3{0.003f, 0.0035f, 0.040f});

  // Rear cooling fins, antenna & power jacks
  m.st = steelDk;
  for (int i = 0; i < 5; ++i)
    m.box(vec3{-0.136f, 0.116f, -0.060f + i * 0.032f}, vec3{0.012f, 0.072f, 0.0035f});
  m.st = brass;
  m.cyl(vec3{-0.124f, 0.184f, -0.115f}, vec3{-0.148f, 0.184f, -0.115f}, 0.009f, 0.0075f, 6, true);
  m.st = steelDk;
  m.cyl(vec3{-0.124f, 0.068f, 0.105f}, vec3{-0.144f, 0.068f, 0.105f}, 0.010f, 0.0085f, 6, true);
  // Side latches & top carrying strap
  m.st = steelMd;
  for (int sz : {-1, 1}) for (float lx : {-0.065f, 0.065f})
    m.box(vec3{lx, 0.145f, sz * 0.187f}, vec3{0.012f, 0.024f, 0.004f});
  for (int sz : {-1, 1})
    m.box(vec3{-0.01f, 0.222f, sz * 0.115f}, vec3{0.012f, 0.008f, 0.010f});
  m.st = rubber;
  m.tube({vec3{-0.01f, 0.224f, -0.115f}, vec3{-0.01f, 0.242f, -0.075f}, vec3{-0.01f, 0.246f, 0.0f},
          vec3{-0.01f, 0.242f, 0.075f}, vec3{-0.01f, 0.224f, 0.115f}}, 0.0065f, 4);

  // 3. Handset + coiled cord
  const vec3 hPos{0.205f, TY, -0.245f};
  const float hYaw = -0.32f;
  m.X = X0 * mTrans(hPos) * mQuat(qaxis(vec3{0, 1, 0}, hYaw));
  m.st = bakelite;
  m.tube({vec3{0, 0.024f, -0.088f}, vec3{0, 0.044f, -0.064f}, vec3{0, 0.056f, -0.025f},
          vec3{0, 0.056f, 0.025f}, vec3{0, 0.044f, 0.064f}, vec3{0, 0.024f, 0.088f}}, 0.013f, 5);
  for (int sz : {-1, 1}) {
    m.cyl(vec3{0, 0.008f, sz * 0.088f}, vec3{0, 0.032f, sz * 0.088f}, 0.024f, 0.017f, 7, true);
    m.st = rubber;
    m.cyl(vec3{0, 0.0f, sz * 0.088f}, vec3{0, 0.009f, sz * 0.088f}, 0.026f, 0.024f, 7, true);
    m.st = bakelite;
  }
  m.st = rubber;
  m.box(vec3{0.014f, 0.055f, 0.0f}, vec3{0.004f, 0.006f, 0.020f});
  m.cyl(vec3{0, 0.021f, -0.098f}, vec3{0, 0.021f, -0.128f}, 0.0075f, 0.0055f, 5, true);
  m.st = steelDk;
  m.box(vec3{-0.002f, 0.070f, 0.012f}, vec3{0.009f, 0.0025f, 0.022f});

  // Coiled cord linking exact radio socket & handset strain relief
  m.X = X0;
  vec3 cordA = xfP(rPos, rYaw, vec3{0.146f, 0.064f, 0.132f});
  vec3 cordB = xfP(hPos, hYaw, vec3{0.0f, 0.021f, -0.128f});
  std::vector<vec3> coil;
  const int nPts = 50;
  const float turns = 10.0f;
  for (int i = 0; i < nPts; ++i) {
    float t = float(i) / float(nPts - 1);
    float s = 1.f - t;
    vec3 p0 = cordA, p1 = vec3{cordA.x + 0.055f, TY + 0.014f, cordA.z + 0.03f};
    vec3 p2 = vec3{cordB.x - 0.02f, TY + 0.010f, cordB.z - 0.055f}, p3 = cordB;
    vec3 c = p0 * (s*s*s) + p1 * (3*s*s*t) + p2 * (3*s*t*t) + p3 * (t*t*t);
    vec3 tg = norm((p1 - p0) * (3*s*s) + (p2 - p1) * (6*s*t) + (p3 - p2) * (3*t*t));
    vec3 u = norm(cross(tg, vec3{0, 1, 0}));
    if (len(u) < 1e-4f) u = vec3{1, 0, 0};
    vec3 v = norm(cross(tg, u));
    float env = std::sin(t * PIf);
    float hr = 0.0078f * clampf(env * 3.0f, 0.f, 1.f);
    float ang = t * turns * TAUf;
    vec3 pt = c + u * (std::cos(ang) * hr) + v * (std::sin(ang) * hr);
    if (pt.y < TY + 0.0024f) pt.y = TY + 0.0024f;
    coil.push_back(pt);
  }
  m.st = rubber;
  m.tube(coil, 0.0024f, 4);

  // 4. Topographic map with pushpins, compass, ruler & pencil
  const vec3 mPos{0.07f, TY, 0.30f};
  const float mYaw = 0.06f;
  const float mW = 0.38f, mD = 0.44f;
  auto mapH = [&](float u, float v) {
    float fold = 0.0014f * std::exp(-std::fabs(u) * 18.f) + 0.0012f * std::exp(-std::fabs(v) * 16.f);
    float curl = 0.007f * std::pow(clampf((u + v + 0.45f) * 0.7f, 0.f, 1.f), 3.f);
    float wave = 0.0010f * std::sin(u * 9.f + 0.6f) * std::cos(v * 7.f);
    return 0.0020f + fold + curl + std::max(0.f, wave);
  };
  m.X = X0 * mTrans(mPos) * mQuat(qaxis(vec3{0, 1, 0}, mYaw));
  m.st = mapPap;
  const int nx = 5, nz = 4;
  for (int ix = 0; ix < nx; ++ix) for (int iz = 0; iz < nz; ++iz) {
    float u0 = -0.5f + float(ix) / nx, u1 = -0.5f + float(ix + 1) / nx;
    float v0 = -0.5f + float(iz) / nz, v1 = -0.5f + float(iz + 1) / nz;
    vec3 a{u0 * mW, mapH(u0, v0), v0 * mD};
    vec3 b{u0 * mW, mapH(u0, v1), v1 * mD};
    vec3 c{u1 * mW, mapH(u1, v1), v1 * mD};
    vec3 d{u1 * mW, mapH(u1, v0), v0 * mD};
    m.quad(a, b, c, d);
    m.quad(d, c, b, a);
  }
  // Subtle contour ribbons & route line
  m.st = mapInk;
  drawRibbon({vec3{-0.16f, mapH(-0.42f, -0.35f) + 0.0008f, -0.15f},
              vec3{-0.06f, mapH(-0.16f, -0.22f) + 0.0008f, -0.09f},
              vec3{0.05f, mapH(0.13f, -0.10f) + 0.0008f, -0.04f},
              vec3{0.15f, mapH(0.39f, 0.14f) + 0.0008f, 0.06f}}, 0.0030f, vec3{0, 1, 0});
  drawRibbon({vec3{-0.14f, mapH(-0.37f, 0.20f) + 0.0008f, 0.09f},
              vec3{-0.02f, mapH(-0.05f, 0.12f) + 0.0008f, 0.05f},
              vec3{0.08f, mapH(0.21f, 0.28f) + 0.0008f, 0.12f},
              vec3{0.16f, mapH(0.42f, 0.36f) + 0.0008f, 0.16f}}, 0.0028f, vec3{0, 1, 0});
  // Pushpins (stuck into paper)
  const float pinUV[5][2] = {{-0.24f, -0.22f}, {0.06f, -0.05f}, {0.26f, 0.18f}, {-0.12f, 0.24f}, {0.22f, -0.28f}};
  const Finish pinSt[5] = {pinR, pinR, pinB, pinY, pinR};
  m.st = routeRd;
  drawRibbon({vec3{pinUV[0][0]*mW, mapH(pinUV[0][0], pinUV[0][1]) + 0.0012f, pinUV[0][1]*mD},
              vec3{pinUV[1][0]*mW, mapH(pinUV[1][0], pinUV[1][1]) + 0.0012f, pinUV[1][1]*mD},
              vec3{pinUV[2][0]*mW, mapH(pinUV[2][0], pinUV[2][1]) + 0.0012f, pinUV[2][1]*mD}}, 0.0026f, vec3{0, 1, 0});
  for (int i = 0; i < 5; ++i) {
    float pu = pinUV[i][0], pv = pinUV[i][1];
    float px = pu * mW, pz = pv * mD, py = mapH(pu, pv);
    m.st = chrome;
    m.cyl(vec3{px, 0.0f, pz}, vec3{px, py + 0.014f, pz}, 0.0011f, 0.0011f, 4, false);
    m.st = pinSt[i];
    m.cyl(vec3{px, py + 0.011f, pz}, vec3{px, py + 0.023f, pz}, 0.0055f, 0.0038f, 5, true);
  }
  // Wooden pencil & plotting ruler
  float ry = mapH(0.10f, 0.36f);
  m.st = steelMd;
  m.box(vec3{0.03f, ry + 0.002f, 0.16f}, vec3{0.125f, 0.0018f, 0.016f});
  vec3 pa{-0.11f, mapH(-0.29f, 0.34f) + 0.0042f, 0.15f};
  vec3 pb{0.045f, mapH(0.12f, 0.25f) + 0.0042f, 0.11f};
  vec3 pd = norm(pb - pa);
  m.st = penYel;
  m.cyl(pa, pb, 0.0040f, 0.0040f, 6, true);
  m.st = penWd;
  m.cyl(pb, pb + pd * 0.020f, 0.0039f, 0.0008f, 6, true);
  m.st = chrome;
  m.cyl(pa - pd * 0.010f, pa, 0.0042f, 0.0042f, 6, true);
  // Brass field compass weighing map corner
  vec3 cp{-0.12f, mapH(-0.32f, -0.34f), -0.15f};
  m.st = brass;
  m.cyl(cp, cp + vec3{0, 0.015f, 0}, 0.026f, 0.025f, 8, true);
  m.st = dialGl;
  m.cyl(cp + vec3{0, 0.014f, 0}, cp + vec3{0, 0.0165f, 0}, 0.021f, 0.021f, 7, true);
  m.st = routeRd;
  m.box(cp + vec3{0.004f, 0.0175f, 0.002f}, vec3{0.014f, 0.001f, 0.0018f});
  m.st = brass;
  m.cyl(cp + vec3{-0.028f, 0.008f, 0}, cp + vec3{-0.036f, 0.008f, 0}, 0.005f, 0.005f, 5, true);

  // 5. Adjustable gooseneck field lamp
  const vec3 lPos{-0.215f, TY, 0.47f};
  m.X = X0 * mTrans(lPos);
  m.st = oliveDk;
  m.cyl(vec3{0, 0.0f, 0}, vec3{0, 0.022f, 0}, 0.068f, 0.062f, 10, true);
  m.st = olive;
  m.cyl(vec3{0, 0.020f, 0}, vec3{0, 0.042f, 0}, 0.048f, 0.024f, 8, true);
  m.st = chrome;
  m.cyl(vec3{0.036f, 0.022f, -0.020f}, vec3{0.042f, 0.036f, -0.020f}, 0.003f, 0.0025f, 5, true);
  m.st = rubber;
  m.cyl(vec3{-0.056f, 0.011f, 0}, vec3{-0.072f, 0.011f, 0}, 0.006f, 0.005f, 5, true);

  std::vector<vec3> neck = {
    {0.0f, 0.036f, 0.0f}, {0.0f, 0.115f, -0.005f}, {0.018f, 0.215f, -0.025f},
    {0.052f, 0.305f, -0.058f}, {0.105f, 0.365f, -0.095f}, {0.165f, 0.376f, -0.128f},
    {0.205f, 0.352f, -0.150f}, {0.228f, 0.312f, -0.164f}
  };
  m.st = steelDk;
  m.tube(neck, 0.0075f, 5);
  vec3 nEnd = neck.back();
  vec3 aim = norm(vec3{0.34f, -0.88f, -0.26f});
  m.X = X0 * mTrans(lPos + nEnd) * mQuat(rotToUp(vec3{-aim.x, -aim.y, -aim.z}));
  m.st = brass;
  m.cyl(vec3{0, -0.024f, 0}, vec3{0, 0.014f, 0}, 0.019f, 0.015f, 7, true);
  // Smooth lathed bell shade (outer olive, inner cream reflector)
  const int sSeg = 10, sRing = 4;
  const float sR[5] = {0.018f, 0.036f, 0.062f, 0.086f, 0.096f};
  const float sY[5] = {-0.010f, -0.022f, -0.050f, -0.088f, -0.108f};
  for (int ir = 0; ir < sRing; ++ir) for (int ia = 0; ia < sSeg; ++ia) {
    float a0 = TAUf * float(ia) / sSeg, a1 = TAUf * float(ia + 1) / sSeg;
    vec3 p00{std::cos(a0)*sR[ir], sY[ir], std::sin(a0)*sR[ir]};
    vec3 p01{std::cos(a1)*sR[ir], sY[ir], std::sin(a1)*sR[ir]};
    vec3 p11{std::cos(a1)*sR[ir+1], sY[ir+1], std::sin(a1)*sR[ir+1]};
    vec3 p10{std::cos(a0)*sR[ir+1], sY[ir+1], std::sin(a0)*sR[ir+1]};
    m.st = olive;
    m.quad(p00, p01, p11, p10);
    m.st = shadeIn;
    m.quad(p10, p11, p01, p00);
  }
  m.st = bulbGl;
  m.ball(vec3{0, -0.054f, 0}, vec3{0.021f, 0.023f, 0.021f}, 7, 4);

  // 6. Folding stool (Klapphocker) in front of table
  const vec3 sPos{0.58f, 0.0f, 0.06f};
  const float sYaw = -0.28f;
  m.X = X0 * mTrans(sPos) * mQuat(qaxis(vec3{0, 1, 0}, sYaw));
  for (int sz : {-1, 1}) {
    float zA = sz * 0.142f, zB = sz * 0.120f;
    m.st = woodTop;
    m.cyl(vec3{-0.155f, 0.020f, zA}, vec3{0.135f, 0.432f, zA}, 0.012f, 0.012f, 7, false);
    m.cyl(vec3{0.155f, 0.020f, zB}, vec3{-0.135f, 0.432f, zB}, 0.012f, 0.012f, 7, false);
    m.st = rubber;
    m.cyl(vec3{-0.155f, 0.0f, zA}, vec3{-0.155f, 0.030f, zA}, 0.015f, 0.013f, 6, true);
    m.cyl(vec3{0.155f, 0.0f, zB}, vec3{0.155f, 0.030f, zB}, 0.015f, 0.013f, 6, true);
    m.st = steelMd;
    m.cyl(vec3{-0.010f, 0.226f, sz * 0.106f}, vec3{-0.010f, 0.226f, sz * 0.156f}, 0.006f, 0.006f, 6, true);
  }
  m.st = oliveDk;
  m.cyl(vec3{-0.080f, 0.127f, -0.144f}, vec3{-0.080f, 0.127f, 0.144f}, 0.009f, 0.009f, 6, false);
  m.cyl(vec3{0.080f, 0.127f, -0.122f}, vec3{0.080f, 0.127f, 0.122f}, 0.009f, 0.009f, 6, false);
  m.cyl(vec3{0.135f, 0.432f, -0.150f}, vec3{0.135f, 0.432f, 0.150f}, 0.011f, 0.011f, 6, false);
  m.cyl(vec3{-0.135f, 0.432f, -0.150f}, vec3{-0.135f, 0.432f, 0.150f}, 0.011f, 0.011f, 6, false);
  // Canvas seat with natural hammock sag
  m.st = canvas;
  const int sxN = 6, szN = 3;
  auto seatY = [](float u) {
    float x = u * 0.148f;
    if (std::fabs(x) > 0.135f) return 0.436f - (std::fabs(x) - 0.135f) * 1.4f;
    float f = x / 0.135f;
    return 0.422f + 0.022f * f * f;
  };
  for (int ix = 0; ix < sxN; ++ix) for (int iz = 0; iz < szN; ++iz) {
    float u0 = -1.f + 2.f * ix / sxN, u1 = -1.f + 2.f * (ix + 1) / sxN;
    float z0 = -0.130f + 0.260f * iz / szN, z1 = -0.130f + 0.260f * (iz + 1) / szN;
    vec3 a{u0 * 0.148f, seatY(u0), z0}, b{u0 * 0.148f, seatY(u0), z1};
    vec3 c{u1 * 0.148f, seatY(u1), z1}, d{u1 * 0.148f, seatY(u1), z0};
    m.quad(a, b, c, d);
    m.quad(d, c, b, a);
  }

  // 7. 3 m telescoping antenna mast + guy wires + sandbags
  const vec3 aPos{-0.20f, 0.0f, -0.92f};
  m.X = X0;
  m.st = oliveDk;
  m.box(vec3{aPos.x, 0.008f, aPos.z}, vec3{0.115f, 0.008f, 0.115f});
  m.cyl(vec3{aPos.x, 0.016f, aPos.z}, vec3{aPos.x, 0.180f, aPos.z}, 0.036f, 0.032f, 8, true);
  m.st = rust;
  for (int sx : {-1, 1}) for (int sz : {-1, 1})
    m.box(vec3{aPos.x + sx * 0.095f, -0.015f, aPos.z + sz * 0.095f}, vec3{0.008f, 0.038f, 0.008f});

  // 3 Tripod stabilizer legs
  m.st = olive;
  m.cyl(vec3{aPos.x, 0.33f, aPos.z}, vec3{aPos.x, 0.37f, aPos.z}, 0.035f, 0.035f, 7, true);
  for (int i = 0; i < 3; ++i) {
    float ang = 2.0f + i * (TAUf / 3.0f);
    vec3 foot{aPos.x + std::cos(ang) * 0.30f, 0.010f, aPos.z + std::sin(ang) * 0.30f};
    m.st = olive;
    m.cyl(vec3{aPos.x + std::cos(ang) * 0.030f, 0.35f, aPos.z + std::sin(ang) * 0.030f}, foot, 0.012f, 0.011f, 5, false);
    m.st = steelDk;
    m.box(vec3{foot.x, 0.007f, foot.z}, vec3{0.026f, 0.007f, 0.026f});
  }
  // 2 burlap sandbags weighing base
  m.st = sandbag;
  m.X = X0 * mTrans(vec3{aPos.x - 0.14f, 0.036f, aPos.z + 0.05f}) * mQuat(qaxis(vec3{0, 1, 0}, 0.65f));
  m.ball(vec3{0, 0, 0}, vec3{0.145f, 0.044f, 0.088f}, 7, 4);
  m.X = X0 * mTrans(vec3{aPos.x + 0.11f, 0.036f, aPos.z - 0.11f}) * mQuat(qaxis(vec3{0, 1, 0}, -0.82f));
  m.ball(vec3{0, 0, 0}, vec3{0.140f, 0.042f, 0.085f}, 7, 4);
  m.X = X0;

  // Mast sections up to exactly Y = 3.00 m
  const float secY[5] = {0.016f, 0.95f, 1.72f, 2.38f, 2.98f};
  const float secR[4] = {0.026f, 0.021f, 0.016f, 0.011f};
  for (int i = 0; i < 4; ++i) {
    m.st = (i < 2) ? olive : (i == 2 ? oliveDk : steelMd);
    m.cyl(vec3{aPos.x, secY[i], aPos.z}, vec3{aPos.x, secY[i + 1], aPos.z}, secR[i], i == 3 ? 0.006f : secR[i], 8, false);
    if (i < 3) {
      m.st = steelDk;
      m.cyl(vec3{aPos.x, secY[i + 1] - 0.032f, aPos.z}, vec3{aPos.x, secY[i + 1] + 0.026f, aPos.z}, secR[i] + 0.007f, secR[i] + 0.007f, 8, true);
      m.st = steelMd;
      m.box(vec3{aPos.x + secR[i] + 0.012f, secY[i + 1] - 0.004f, aPos.z}, vec3{0.007f, 0.014f, 0.009f});
    }
  }
  // Top insulator finial (total height = 3.00 m) & ground-plane radials
  m.st = bakelite;
  m.cyl(vec3{aPos.x, 2.86f, aPos.z}, vec3{aPos.x, 2.91f, aPos.z}, 0.017f, 0.015f, 7, true);
  m.st = steelMd;
  m.ball(vec3{aPos.x, 2.985f, aPos.z}, vec3{0.014f, 0.015f, 0.014f}, 6, 3);
  for (int i = 0; i < 3; ++i) {
    float ang = 0.4f + i * (TAUf / 3.0f);
    vec3 rs{aPos.x + std::cos(ang) * 0.014f, 2.885f, aPos.z + std::sin(ang) * 0.014f};
    vec3 re{aPos.x + std::cos(ang) * 0.30f, 2.66f, aPos.z + std::sin(ang) * 0.30f};
    m.cyl(rs, re, 0.0038f, 0.0022f, 4, false);
  }

  // Guy rings, 2-tier guy wires, turnbuckles & angled stakes
  const float ringY[2] = {1.56f, 2.42f};
  const float ringR[2] = {0.028f, 0.021f};
  for (int k = 0; k < 2; ++k) {
    m.st = steelMd;
    m.cyl(vec3{aPos.x, ringY[k] - 0.012f, aPos.z}, vec3{aPos.x, ringY[k] + 0.012f, aPos.z}, ringR[k], ringR[k], 8, true);
  }
  const vec3 stakes[3] = {{-0.98f, 0, -1.36f}, {0.62f, 0, -1.32f}, {-1.02f, 0, -0.44f}};
  for (int i = 0; i < 3; ++i) {
    vec3 rad = norm(vec3{stakes[i].x - aPos.x, 0, stakes[i].z - aPos.z});
    vec3 stBot{stakes[i].x - rad.x * 0.05f, -0.10f, stakes[i].z - rad.z * 0.05f};
    vec3 stTop{stakes[i].x + rad.x * 0.06f, 0.16f, stakes[i].z + rad.z * 0.06f};
    vec3 stEye = lerp(stBot, stTop, 0.78f);
    m.st = rust;
    m.cyl(stBot, stTop, 0.012f, 0.010f, 5, true);
    for (int k = 0; k < 2; ++k) {
      vec3 lug{aPos.x + rad.x * ringR[k], ringY[k], aPos.z + rad.z * ringR[k]};
      m.st = steelMd;
      m.cyl(lug, stEye, 0.0022f, 0.0022f, 4, false);
      m.st = brass;
      m.cyl(lerp(stEye, lug, 0.14f), lerp(stEye, lug, 0.21f), 0.0055f, 0.0055f, 4, true);
    }
  }

  // Mast coax feedbox + coax cable running to radio antenna jack
  m.st = oliveDk;
  m.box(vec3{aPos.x + 0.032f, 0.62f, aPos.z + 0.034f}, vec3{0.022f, 0.042f, 0.024f});
  vec3 antJack = xfP(rPos, rYaw, vec3{-0.148f, 0.184f, -0.115f});
  m.st = rubber;
  m.tube({vec3{aPos.x + 0.034f, 0.58f, aPos.z + 0.042f},
          vec3{aPos.x + 0.01f, 0.38f, aPos.z + 0.14f},
          vec3{-0.26f, 0.44f, -0.68f},
          vec3{-0.32f, 0.68f, -0.56f},
          vec3{-0.31f, TY - 0.004f, -0.45f},
          vec3{-0.26f, TY + 0.04f, -0.37f},
          vec3{antJack.x - 0.055f, antJack.y - 0.02f, antJack.z - 0.02f},
          antJack}, 0.0052f, 4);

  // Under-table 24 V battery box & power cables to radio and lamp
  const vec3 bPos{-0.10f, 0.0f, -0.18f};
  m.X = X0 * mTrans(bPos) * mQuat(qaxis(vec3{0, 1, 0}, 0.10f));
  m.st = olive;
  m.roundBox(vec3{0, 0.098f, 0}, vec3{0.125f, 0.098f, 0.095f}, 0.006f);
  m.st = oliveDk;
  m.box(vec3{0, 0.198f, 0}, vec3{0.130f, 0.009f, 0.100f});
  m.st = steelDk;
  m.cyl(vec3{-0.06f, 0.218f, 0}, vec3{0.06f, 0.218f, 0}, 0.006f, 0.006f, 5, true);
  m.box(vec3{-0.06f, 0.208f, 0}, vec3{0.006f, 0.012f, 0.008f});
  m.box(vec3{0.06f, 0.208f, 0}, vec3{0.006f, 0.012f, 0.008f});
  m.st = brass;
  m.cyl(vec3{-0.08f, 0.206f, -0.055f}, vec3{-0.08f, 0.228f, -0.055f}, 0.007f, 0.006f, 5, true);
  m.st = routeRd;
  m.cyl(vec3{-0.08f, 0.206f, 0.055f}, vec3{-0.08f, 0.228f, 0.055f}, 0.007f, 0.006f, 5, true);

  m.X = X0;
  vec3 batA = xfP(bPos, 0.10f, vec3{-0.08f, 0.222f, -0.055f});
  vec3 batB = xfP(bPos, 0.10f, vec3{-0.08f, 0.222f, 0.055f});
  vec3 pwrJack = xfP(rPos, rYaw, vec3{-0.144f, 0.068f, 0.105f});
  vec3 lampCord = lPos + vec3{-0.070f, 0.011f, 0.0f};
  m.st = rubber;
  m.tube({batA, vec3{-0.29f, 0.28f, -0.22f}, vec3{-0.33f, 0.52f, -0.18f},
          vec3{-0.32f, 0.72f, -0.14f}, vec3{pwrJack.x - 0.05f, pwrJack.y, pwrJack.z}, pwrJack}, 0.0040f, 4);
  m.tube({batB, vec3{-0.28f, 0.24f, 0.06f}, vec3{-0.33f, 0.48f, 0.26f},
          vec3{-0.33f, 0.69f, 0.44f}, vec3{-0.31f, TY + 0.006f, 0.47f}, lampCord}, 0.0036f, 4);

  m.X = X0;
}

static void dsAmmoPallet(MB &m) {
  if (NightMesh::append<grid_placed_dsAmmoPallet>(m, 123u)) return;
  const mat4 X0 = m.X;
  Rng rng(4077);

  auto varyCol = [](int hex, float f) -> int {
    int r = clampf(((hex >> 16) & 0xFF) * f, 0.0f, 255.0f);
    int g = clampf(((hex >> 8) & 0xFF) * f, 0.0f, 255.0f);
    int b = clampf((hex & 0xFF) * f, 0.0f, 255.0f);
    return (r << 16) | (g << 8) | b;
  };

  auto orientSeg = [](vec3 a, vec3 b) -> mat4 {
    vec3 d = b - a;
    float L = len(d);
    vec3 u = L > 1e-5f ? d / L : vec3{1, 0, 0};
    vec3 up = std::fabs(u.y) < 0.9f ? vec3{0, 1, 0} : vec3{0, 0, 1};
    vec3 ax = cross(vec3{0, 1, 0}, u);
    float al = len(ax);
    quat q = al > 1e-5f ? qaxis(ax / al, std::acos(clampf(u.y, -1.0f, 1.0f)))
                        : (u.y < 0.0f ? qaxis(up, PI) : qaxis({0, 1, 0}, 0.0f));
    return mTrans((a + b) * 0.5f) * mQuat(q);
  };

  auto addRibbonQuad = [&](vec3 a, vec3 b, vec3 c, vec3 d) {
    m.quad(a, b, c, d);
    m.quad(d, c, b, a);
  };

  // --- 1. Europalette 1.20 x 0.80 m, H = 0.144 m ---
  const float pL = 1.200f, pW = 0.800f;
  const float botH = 0.022f, blkH = 0.078f, strH = 0.022f, topH = 0.022f;
  const float blkY = botH + blkH * 0.5f;
  const float strY = botH + blkH + strH * 0.5f;
  const float topY = botH + blkH + strH + topH * 0.5f;
  const float deckTop = botH + blkH + strH + topH; // 0.144 m

  const float bxPos[3] = {-0.5275f, 0.0f, 0.5275f};
  const float bzPos[3] = {-0.350f, 0.0f, 0.350f};
  const float bzWid[3] = {0.100f, 0.145f, 0.100f};

  m.X = X0;
  for (int i = 0; i < 3; ++i) {
    m.st = S(varyCol(0x7B6851, rng.r(0.90f, 1.08f)), M_WOOD, rng.r(0.86f, 0.94f), 0.0f, 0.0f);
    m.box({0.0f, botH * 0.5f, bzPos[i]}, {pL * 0.5f, botH * 0.5f, bzWid[i] * 0.5f});
  }

  for (int ix = 0; ix < 3; ++ix) {
    for (int iz = 0; iz < 3; ++iz) {
      m.st = S(varyCol(0x705E49, rng.r(0.88f, 1.06f)), M_WOOD, rng.r(0.88f, 0.95f), 0.0f, 0.0f);
      m.box({bxPos[ix], blkY, bzPos[iz]}, {0.0725f, blkH * 0.5f, bzWid[iz] * 0.5f});
    }
  }

  for (int ix = 0; ix < 3; ++ix) {
    m.st = S(varyCol(0x7D6A52, rng.r(0.90f, 1.08f)), M_WOOD, rng.r(0.86f, 0.93f), 0.0f, 0.0f);
    m.box({bxPos[ix], strY, 0.0f}, {0.0725f, strH * 0.5f, pW * 0.5f});
  }

  const float dzPos[5] = {-0.3275f, -0.16375f, 0.0f, 0.16375f, 0.3275f};
  const float dzWid[5] = {0.145f, 0.100f, 0.145f, 0.100f, 0.145f};
  for (int iz = 0; iz < 5; ++iz) {
    m.st = S(varyCol(0x88745A, rng.r(0.90f, 1.08f)), M_WOOD, rng.r(0.84f, 0.92f), 0.0f, 0.0f);
    m.roundBox({0.0f, topY, dzPos[iz]}, {pL * 0.5f, topH * 0.5f, dzWid[iz] * 0.5f}, 0.003f);
  }

  // Subtle rusted nail heads on deck boards over outer/center stringers
  m.st = S(0x4A3A2E, M_METAL, 0.78f, 0.0f, 0.42f);
  for (int ix = 0; ix < 3; ++ix) {
    for (int iz = 0; iz < 5; iz += 2) {
      float ox = rng.r(-0.004f, 0.004f);
      float oz = (iz == 0 ? -0.025f : (iz == 4 ? 0.025f : 0.0f)) + rng.r(-0.005f, 0.005f);
      m.box({bxPos[ix] + ox, deckTop + 0.0008f, dzPos[iz] + oz}, {0.0045f, 0.0014f, 0.0045f});
    }
  }

  // --- 2. Ammo crate builder ---
  const float lidOvh = 0.009f;
  const float lidPlateT = 0.016f;
  const float lidBatT = 0.012f;
  const float skidH = 0.016f;

  auto drawCrate = [&](vec3 pos, float yaw, vec3 dim, int baseCol, int trimCol,
                       bool isOpen, float lidAngle) {
    const float L = dim.x, H = dim.y, W = dim.z;
    const float bodyTop = H - lidPlateT - lidBatT;
    const float bodyH = bodyTop - skidH;
    const float skidOff = L * 0.5f - 0.075f;
    const mat4 C = X0 * mTrans(pos) * mQuat(qaxis({0, 1, 0}, yaw));
    const int hwCol = rng.chance(0.32f) ? 0x563D2C : 0x3A3D37;
    const float hwRough = hwCol == 0x563D2C ? 0.76f : 0.56f;
    const float hwMetal = hwCol == 0x563D2C ? 0.38f : 0.80f;

    m.X = C;
    // Bottom skids
    m.st = S(varyCol(trimCol, 0.86f), M_WOOD, 0.88f, 0.0f, 0.0f);
    for (int sx = -1; sx <= 1; sx += 2) {
      m.box({sx * skidOff, skidH * 0.5f, 0.0f}, {0.024f, skidH * 0.5f, W * 0.5f - 0.004f});
    }

    // Main body
    if (!isOpen) {
      m.st = S(varyCol(baseCol, rng.r(0.94f, 1.05f)), M_WOOD, rng.r(0.79f, 0.87f), 0.0f, 0.0f);
      m.box({0.0f, skidH + bodyH * 0.5f, 0.0f}, {L * 0.5f, bodyH * 0.5f, W * 0.5f});
    } else {
      const float wt = 0.018f;
      m.st = S(varyCol(baseCol, 0.98f), M_WOOD, 0.82f, 0.0f, 0.0f);
      m.box({0.0f, skidH + wt * 0.5f, 0.0f}, {L * 0.5f, wt * 0.5f, W * 0.5f});
      m.box({0.0f, skidH + bodyH * 0.5f, W * 0.5f - wt * 0.5f}, {L * 0.5f, bodyH * 0.5f, wt * 0.5f});
      m.box({0.0f, skidH + bodyH * 0.5f, -W * 0.5f + wt * 0.5f}, {L * 0.5f, bodyH * 0.5f, wt * 0.5f});
      m.box({L * 0.5f - wt * 0.5f, skidH + bodyH * 0.5f, 0.0f}, {wt * 0.5f, bodyH * 0.5f, W * 0.5f - wt});
      m.box({-L * 0.5f + wt * 0.5f, skidH + bodyH * 0.5f, 0.0f}, {wt * 0.5f, bodyH * 0.5f, W * 0.5f - wt});
      // Dark interior liner tray supporting the brass ammo belts
      m.st = S(0x373B2E, M_METAL, 0.64f, 0.0f, 0.60f);
      m.box({0.0f, skidH + wt + 0.064f, 0.0f}, {L * 0.5f - wt - 0.002f, 0.064f, W * 0.5f - wt - 0.002f});
    }

    // End reinforcing wooden cleats (mount blocks for rope handles)
    m.st = S(varyCol(trimCol, rng.r(0.92f, 1.04f)), M_WOOD, 0.85f, 0.0f, 0.0f);
    for (int sx = -1; sx <= 1; sx += 2) {
      m.box({sx * (L * 0.5f + 0.005f), bodyTop - 0.022f, 0.0f}, {0.006f, 0.016f, W * 0.5f - 0.008f});
    }

    // 8 steel corner bracket caps
    m.st = S(hwCol, M_METAL, hwRough, 0.0f, hwMetal);
    for (int sx = -1; sx <= 1; sx += 2) {
      for (int sz = -1; sz <= 1; sz += 2) {
        m.box({sx * (L * 0.5f - 0.014f), skidH + 0.016f, sz * (W * 0.5f - 0.014f)},
              {0.0165f, 0.015f, 0.0165f});
        m.box({sx * (L * 0.5f - 0.014f), bodyTop - 0.016f, sz * (W * 0.5f - 0.014f)},
              {0.0165f, 0.015f, 0.0165f});
      }
    }

    // Rope handles on ±X ends
    const int ropeCol = varyCol(0x96835F, rng.r(0.92f, 1.06f));
    m.st = S(ropeCol, M_CLOTH, 0.94f, 0.0f, 0.0f);
    for (int sx = -1; sx <= 1; sx += 2) {
      float fx = sx * (L * 0.5f + 0.005f);
      float ox = sx * (L * 0.5f + 0.026f);
      float ry = bodyTop - 0.022f;
      std::vector<vec3> pts = {
        {fx, ry, -0.068f},
        {ox, ry - 0.028f, -0.056f},
        {ox + sx * 0.004f, ry - 0.050f, 0.0f},
        {ox, ry - 0.028f, 0.056f},
        {fx, ry, 0.068f}
      };
      m.tube(pts, 0.0085f, 6);
    }

    // Rear hinges (-Z)
    m.st = S(0x363933, M_METAL, 0.58f, 0.0f, 0.78f);
    const float hx[2] = {-0.140f, 0.140f};
    for (int i = 0; i < 2; ++i) {
      m.box({hx[i], bodyTop - 0.018f, -W * 0.5f - 0.002f}, {0.016f, 0.022f, 0.003f});
      m.box({hx[i], bodyTop + 0.002f, -W * 0.5f - lidOvh - 0.002f}, {0.019f, 0.005f, 0.005f});
    }

    // Front lower latch catch plates (+Z)
    for (int i = 0; i < 2; ++i) {
      m.box({hx[i], bodyTop - 0.026f, W * 0.5f + 0.002f}, {0.014f, 0.020f, 0.003f});
      m.box({hx[i], bodyTop - 0.014f, W * 0.5f + 0.007f}, {0.009f, 0.004f, 0.006f});
    }

    // Lid (pivoted around hinge line at back top edge)
    const vec3 hingeP = {0.0f, bodyTop, -W * 0.5f - lidOvh};
    const mat4 LM = C * mTrans(hingeP) * mQuat(qaxis({1, 0, 0}, -lidAngle));
    m.X = LM;
    m.st = S(varyCol(baseCol, rng.r(0.95f, 1.07f)), M_WOOD, rng.r(0.77f, 0.85f), 0.0f, 0.0f);
    m.roundBox({0.0f, lidPlateT * 0.5f, (W + lidOvh * 2.0f) * 0.5f},
               {L * 0.5f + lidOvh, lidPlateT * 0.5f, W * 0.5f + lidOvh}, 0.0025f);

    // Top cross battens aligned directly with skids
    m.st = S(varyCol(trimCol, rng.r(0.94f, 1.04f)), M_WOOD, 0.84f, 0.0f, 0.0f);
    for (int sx = -1; sx <= 1; sx += 2) {
      m.box({sx * skidOff, lidPlateT + lidBatT * 0.5f, (W + lidOvh * 2.0f) * 0.5f},
            {0.036f, lidBatT * 0.5f, W * 0.5f + lidOvh - 0.002f});
    }

    // Upper latch hasps on lid front lip
    m.st = S(0x363933, M_METAL, 0.56f, 0.0f, 0.80f);
    for (int i = 0; i < 2; ++i) {
      float zFront = W + lidOvh * 2.0f + 0.002f;
      m.box({hx[i], isOpen ? -0.012f : -0.016f, zFront}, {0.012f, 0.022f, 0.003f});
      m.box({hx[i], 0.004f, zFront - 0.002f}, {0.012f, 0.004f, 0.005f});
    }

    if (isOpen) {
      // Recessed wooden sealing rim on underside of open lid
      m.st = S(0x463B2C, M_WOOD, 0.90f, 0.0f, 0.0f);
      float zMid = (W + lidOvh * 2.0f) * 0.5f;
      float rW = W * 0.5f - 0.016f;
      float rL = L * 0.5f - 0.016f;
      m.box({0.0f, -0.004f, zMid + rW}, {rL, 0.004f, 0.009f});
      m.box({0.0f, -0.004f, zMid - rW}, {rL, 0.004f, 0.009f});
      m.box({-rL, -0.004f, zMid}, {0.009f, 0.004f, rW});
      m.box({rL, -0.004f, zMid}, {0.009f, 0.004f, rW});

      // Metal lid stay brace connecting left inner wall to underside of lid
      m.X = C;
      m.st = S(0x3E413B, M_METAL, 0.54f, 0.0f, 0.82f);
      vec3 stayA = {-L * 0.5f + 0.024f, bodyTop - 0.036f, -0.045f};
      float stayLen = 0.145f;
      vec3 stayB = {
        -L * 0.5f + 0.024f,
        hingeP.y + stayLen * std::sin(lidAngle),
        hingeP.z + stayLen * std::cos(lidAngle)
      };
      m.cyl(stayA, stayB, 0.004f, 0.004f, 5, true);
    }

    // --- Visible brass cartridge belts inside the open crate ---
    if (isOpen) {
      auto addCartridge = [&](vec3 p, vec3 dir) {
        vec3 u = norm(dir);
        vec3 a = p - u * 0.064f;
        vec3 b = p + u * 0.026f;
        vec3 c = p + u * 0.066f;
        m.st = S(0xC29A45, M_METAL, 0.45f, 0.0f, 0.88f);
        m.cyl(a, b, 0.0098f, 0.0086f, 8, true);
        m.st = S(0xAE673B, M_METAL, 0.46f, 0.0f, 0.85f);
        m.cyl(b, c, 0.0066f, 0.0010f, 8, false);
      };

      const float trayTop = skidH + 0.018f + 0.128f; // 0.162 m
      // Dark riser strip tilting interior belt slightly forward
      m.X = C;
      m.st = S(0x313428, M_METAL, 0.68f, 0.0f, 0.55f);
      m.box({0.0f, trayTop + 0.008f, -0.095f}, {0.205f, 0.008f, 0.022f});

      // Belt 1: 10 cartridges lying across the crate bed, bullets facing +Z
      const int n1 = 10;
      vec3 prevL1 = {0, 0, 0}, prevR1 = {0, 0, 0};
      for (int i = 0; i < n1; ++i) {
        float t = i / float(n1 - 1);
        float cx = lerp(-0.188f, 0.182f, t);
        float cz = -0.058f + std::sin(t * PI) * 0.018f;
        float cy = trayTop + 0.019f + (i % 2 == 0 ? 0.0f : 0.001f);
        vec3 dir = {rng.r(-0.025f, 0.025f), -0.11f, 0.994f};
        vec3 p = {cx, cy, cz};
        addCartridge(p, dir);
        vec3 linkA = p - norm(dir) * 0.018f + vec3{0, 0.009f, 0};
        vec3 linkB = p + norm(dir) * 0.008f + vec3{0, 0.008f, 0};
        if (i > 0) {
          m.st = S(0x2C2F2C, M_METAL, 0.58f, 0.0f, 0.78f);
          addRibbonQuad(prevL1, linkA, linkB, prevR1);
        }
        prevL1 = linkA;
        prevR1 = linkB;
      }

      // Belt 2: 8 cartridges spilling over the +Z (world +X) front rim!
      const vec3 path[8] = {
        {0.00f, trayTop + 0.018f, 0.042f},
        {0.00f, trayTop + 0.021f, 0.075f},
        {0.00f, trayTop + 0.032f, 0.110f},
        {0.00f, bodyTop + 0.007f, 0.145f},
        {0.00f, bodyTop + 0.011f, 0.180f},
        {0.00f, bodyTop - 0.006f, 0.194f},
        {0.00f, bodyTop - 0.040f, 0.195f},
        {0.00f, bodyTop - 0.074f, 0.194f}
      };
      vec3 pL2 = {0, 0, 0}, pR2 = {0, 0, 0};
      for (int i = 0; i < 8; ++i) {
        vec3 p = path[i];
        vec3 dir = {1.0f, rng.r(-0.02f, 0.02f), rng.r(-0.03f, 0.03f)};
        addCartridge(p, dir);
        vec3 nOff = (i < 5) ? vec3{0, 0.010f, 0} : vec3{0, 0, 0.010f};
        vec3 a = p + vec3{-0.016f, 0, 0} + nOff;
        vec3 b = p + vec3{0.016f, 0, 0} + nOff;
        if (i > 0) {
          m.st = S(0x2C2F2C, M_METAL, 0.58f, 0.0f, 0.78f);
          addRibbonQuad(pL2, a, b, pR2);
        }
        pL2 = a;
        pR2 = b;
      }
    }
  };

  // --- 3. Six stacked crates (4 bottom + 2 top) ---
  const float botH_crate = 0.240f;
  const float topY_botLayer = deckTop + botH_crate; // 0.384 m
  const float topH_crate = 0.236f;

  // Bottom row (2x2 on pallet)
  drawCrate({-0.305f, deckTop, -0.195f}, 0.004f,  {0.500f, botH_crate, 0.350f}, 0x555E44, 0x4A523B, false, 0.0f);
  drawCrate({ 0.305f, deckTop, -0.195f}, -0.012f, {0.500f, botH_crate, 0.350f}, 0x91724E, 0x7C6141, false, 0.0f);
  drawCrate({-0.305f, deckTop,  0.195f}, -0.003f, {0.500f, botH_crate, 0.350f}, 0x947651, 0x7B6040, false, 0.0f);
  drawCrate({ 0.305f, deckTop,  0.195f}, 0.014f,  {0.500f, botH_crate, 0.350f}, 0x4F583F, 0x454D37, false, 0.0f);

  // Top-left closed crate (bridges back-left & front-left, strapped down)
  drawCrate({-0.305f, topY_botLayer, 0.0f}, 0.002f, {0.500f, topH_crate, 0.350f}, 0x5A6248, 0x4B533C, false, 0.0f);

  // Top-right open crate facing +X (world front!) with propped lid & brass ammo belts
  drawCrate({ 0.305f, topY_botLayer, 0.0f}, PI * 0.5f, {0.500f, topH_crate, 0.360f}, 0x8F704C, 0x7A5E3E, true, 1.8326f);

  // --- 4. Heavy ratchet tie-down strap (Spanngurt) around left stack at X = -0.305 ---
  const float sx = -0.305f;
  const float sw = 0.048f, st = 0.005f;
  const float zPalletOut = pW * 0.5f + 0.0035f;   // 0.4035 m
  const float zBotOut = 0.195f + 0.175f + lidOvh + 0.0035f; // 0.3825 m
  const float zTopOut = 0.175f + lidOvh + 0.0035f;          // 0.1875 m
  const float yUnder = botH + blkH + strH - 0.0025f;        // 0.1195 m
  const float yDeckC = deckTop + 0.0025f;                   // 0.1465 m
  const float yMidC = topY_botLayer + 0.003f;               // 0.3870 m
  const float yTopC = topY_botLayer + topH_crate + 0.003f;  // 0.6230 m

  auto addStrapSpan = [&](vec3 a, vec3 b) {
    float L = len(b - a);
    m.X = X0 * orientSeg(a, b);
    m.box({0.0f, 0.0f, 0.0f}, {sw * 0.5f, L * 0.5f, st * 0.5f});
  };

  m.st = S(0x6E6648, M_CLOTH, 0.92f, 0.0f, 0.0f);
  addStrapSpan({sx, yUnder, -zPalletOut}, {sx, yUnder, zPalletOut});
  for (int sz = -1; sz <= 1; sz += 2) {
    addStrapSpan({sx, yUnder, sz * zPalletOut}, {sx, yDeckC, sz * zPalletOut});
    addStrapSpan({sx, yDeckC, sz * zPalletOut}, {sx, yDeckC + 0.014f, sz * zBotOut});
    addStrapSpan({sx, yDeckC + 0.014f, sz * zBotOut}, {sx, yMidC, sz * zBotOut});
    addStrapSpan({sx, yMidC, sz * zBotOut}, {sx, yMidC, sz * zTopOut});
    addStrapSpan({sx, yMidC, sz * zTopOut}, {sx, yTopC, sz * zTopOut});
  }
  addStrapSpan({sx, yTopC, -zTopOut}, {sx, yTopC, zTopOut});

  // Loose strap tail hanging down slightly beside ratchet
  addStrapSpan({sx, 0.240f, zBotOut + 0.008f}, {sx, 0.165f, zBotOut + 0.014f});

  // Ratchet tensioner buckle on front-left outer strap (+Z side)
  m.X = X0 * mTrans({sx, 0.278f, zBotOut + 0.010f});
  m.st = S(0x565955, M_METAL, 0.52f, 0.0f, 0.82f);
  m.box({0.0f, 0.0f, -0.005f}, {0.030f, 0.044f, 0.004f});
  m.box({-0.028f, 0.0f, 0.010f}, {0.004f, 0.040f, 0.014f});
  m.box({ 0.028f, 0.0f, 0.010f}, {0.004f, 0.040f, 0.014f});
  m.cyl({-0.030f, 0.008f, 0.010f}, {0.030f, 0.008f, 0.010f}, 0.013f, 0.013f, 8, true);
  // Ratchet crank handle (worn painted dull amber/rust)
  m.X = X0 * mTrans({sx, 0.268f, zBotOut + 0.024f}) * mQuat(qaxis({1, 0, 0}, -0.32f));
  m.st = S(0x7E522D, M_METAL, 0.62f, 0.0f, 0.45f);
  m.box({0.0f, -0.026f, 0.008f}, {0.024f, 0.030f, 0.006f});

  m.X = X0;
}

static void dsFieldTent(MB &m) {
  if (NightMesh::append<grid_placed_dsFieldTent>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(194406);

    const auto sOut   = S(0x5a5a3c, M_CLOTH,    0.92f, 0.0f,  0.0f);
    const auto sDark  = S(0x4b4b31, M_CLOTH,    0.94f, 0.0f,  0.0f);
    const auto sIn    = S(0x4d4d34, M_CLOTH,    0.95f, 0.0f,  0.0f);
    const auto sCot   = S(0x6b674b, M_CLOTH,    0.94f, 0.0f,  0.0f);
    const auto sBlk   = S(0x484a3f, M_CLOTH,    0.98f, 0.0f,  0.0f);
    const auto sPil   = S(0xa9a18b, M_CLOTH,    0.95f, 0.0f,  0.0f);
    const auto sRope  = S(0x9b8a69, M_CLOTH,    0.96f, 0.0f,  0.0f);
    const auto sWood  = S(0x6e5539, M_WOOD,     0.80f, 0.0f,  0.0f);
    const auto sCotW  = S(0x7a5f3e, M_WOOD,     0.78f, 0.0f,  0.0f);
    const auto sDuck  = S(0x61523f, M_WOOD,     0.89f, 0.0f,  0.0f);
    const auto sCrate = S(0x584933, M_WOOD,     0.85f, 0.0f,  0.0f);
    const auto sIron  = S(0x373834, M_METAL,    0.56f, 0.0f,  0.78f);
    const auto sRust  = S(0x66402b, M_METAL,    0.78f, 0.0f,  0.35f);
    const auto sBrass = S(0x8e7542, M_METAL,    0.48f, 0.0f,  0.72f);
    const auto sTin   = S(0xc0bab0, M_METAL,    0.48f, 0.0f,  0.22f);
    const auto sCross = S(0x7c2f2a, M_CARPAINT, 0.56f, 0.0f,  0.0f);
    const auto sGlow  = S(0xffd28c, M_PLAIN,    0.18f, 0.88f, 0.0f);

    const float px[4] = {-2.35f, -0.78f, 0.78f, 2.35f};
    const float bayVar[3] = {rng.r(0.92f, 1.08f), rng.r(0.94f, 1.12f), rng.r(0.90f, 1.06f)};
    const float rx0 = -2.48f, rx1 = 2.48f;
    const float eaveZ = 1.92f, wallZ = 1.885f, poleZ = 1.855f;
    const float ridgeY = 2.60f, eaveY = 1.62f;
    const float alpha = atan2f(ridgeY - eaveY, eaveZ);
    const float cosA = cosf(alpha), sinA = sinf(alpha);

    auto qf = [&](vec3 a, vec3 b, vec3 c, vec3 d, vec3 nrm) {
        if (dot(cross(b - a, c - a), nrm) >= 0.0f) m.quad(a, b, c, d);
        else m.quad(d, c, b, a);
    };
    auto alignY = [&](const mat4 &base, vec3 pos, vec3 dir) {
        vec3 u = norm(dir);
        vec3 ax = cross(vec3{0.0f, 1.0f, 0.0f}, u);
        float la = len(ax);
        quat q = la > 1e-4f ? qaxis(ax / la, acosf(clampf(u.y, -1.0f, 1.0f)))
                            : (u.y >= 0.0f ? qaxis(vec3{1.0f, 0.0f, 0.0f}, 0.0f) : qaxis(vec3{1.0f, 0.0f, 0.0f}, PI));
        m.X = base * mTrans(pos) * mQuat(q);
    };
    auto bayInfo = [&](float x, float &sag, float &wrinkle) {
        if (x <= px[0]) {
            float d = clampf((px[0] - x) / 0.13f, 0.0f, 1.0f);
            sag = 0.22f * d * d;
            wrinkle = 0.0f;
            return;
        }
        if (x >= px[3]) {
            float d = clampf((x - px[3]) / 0.13f, 0.0f, 1.0f);
            sag = 0.22f * d * d;
            wrinkle = 0.0f;
            return;
        }
        int k = (x < px[1]) ? 0 : (x < px[2] ? 1 : 2);
        float t = (x - px[k]) / (px[k + 1] - px[k]);
        float s = sinf(t * PI);
        sag = s * bayVar[k];
        wrinkle = sinf(t * PI * 3.0f) * s * 0.011f;
    };
    auto roofPt = [&](float x, float sgn, float u, float thick) {
        float sag = 0.0f, wrk = 0.0f;
        bayInfo(x, sag, wrk);
        float su = sinf(u * PI);
        float drop = sag * (0.014f + 0.068f * su + 0.010f * u) - wrk * (0.3f + 0.7f * su);
        if (u > 0.85f) drop += 0.008f * sinf((x - rx0) * 8.2f + sgn) * ((u - 0.85f) / 0.15f);
        float y = lerp(ridgeY, eaveY, u) - drop;
        float z = sgn * (u * eaveZ);
        vec3 n{0.0f, cosA, sgn * sinA};
        return vec3{x, y, z} + n * thick;
    };

    const int NX = 24, NZ = 5;
    for (int side = -1; side <= 1; side += 2) {
        float sgn = (float)side;
        vec3 nOut{0.0f, cosA, sgn * sinA};
        for (int face = 0; face < 2; ++face) {
            float off = face == 0 ? 0.0f : -0.007f;
            m.st = face == 0 ? sOut : sIn;
            vec3 nrm = face == 0 ? nOut : nOut * -1.0f;
            for (int i = 0; i < NX; ++i) {
                float x0 = lerp(rx0, rx1, (float)i / NX);
                float x1 = lerp(rx0, rx1, (float)(i + 1) / NX);
                for (int j = 0; j < NZ; ++j) {
                    float u0 = (float)j / NZ;
                    float u1 = (float)(j + 1) / NZ;
                    qf(roofPt(x0, sgn, u0, off), roofPt(x1, sgn, u0, off),
                       roofPt(x1, sgn, u1, off), roofPt(x0, sgn, u1, off), nrm);
                }
            }
        }
    }

    m.st = sDark;
    for (int i = 0; i < NX; ++i) {
        float x0 = lerp(rx0, rx1, (float)i / NX);
        float x1 = lerp(rx0, rx1, (float)(i + 1) / NX);
        vec3 a = roofPt(x0, -1.0f, 0.06f, 0.008f), b = roofPt(x1, -1.0f, 0.06f, 0.008f);
        vec3 c{x1, roofPt(x1, 1.0f, 0.0f, 0.0f).y + 0.009f, 0.0f};
        vec3 d{x0, roofPt(x0, 1.0f, 0.0f, 0.0f).y + 0.009f, 0.0f};
        vec3 e = roofPt(x1,  1.0f, 0.06f, 0.008f), f = roofPt(x0,  1.0f, 0.06f, 0.008f);
        qf(a, b, c, d, vec3{0.0f, cosA, -sinA});
        qf(d, c, e, f, vec3{0.0f, cosA,  sinA});
    }

    auto valDrop = [&](float x) {
        return 0.105f + 0.026f * (0.5f + 0.5f * cosf((x - px[0]) / 1.5667f * TAU * 4.0f));
    };
    for (int side = -1; side <= 1; side += 2) {
        float sgn = (float)side;
        for (int face = 0; face < 2; ++face) {
            float off = face == 0 ? 0.004f : -0.002f;
            m.st = face == 0 ? sDark : sIn;
            vec3 nrm{0.0f, 0.0f, face == 0 ? sgn : -sgn};
            for (int i = 0; i < NX; ++i) {
                float x0 = lerp(rx0, rx1, (float)i / NX);
                float x1 = lerp(rx0, rx1, (float)(i + 1) / NX);
                vec3 t0 = roofPt(x0, sgn, 1.0f, 0.0f) + vec3{0.0f, 0.0f, sgn * off};
                vec3 t1 = roofPt(x1, sgn, 1.0f, 0.0f) + vec3{0.0f, 0.0f, sgn * off};
                vec3 b0{x0, t0.y - valDrop(x0), t0.z + sgn * 0.012f};
                vec3 b1{x1, t1.y - valDrop(x1), t1.z + sgn * 0.012f};
                qf(t0, t1, b1, b0, nrm);
            }
        }
    }

    const int WY = 3;
    const float wv[4] = {0.0f, 0.06f, 0.52f, 1.0f};
    auto wallPt = [&](float x, float sgn, float v, float thick) {
        float sag = 0.0f, wrk = 0.0f;
        bayInfo(x, sag, wrk);
        float topY = roofPt(x, sgn, 0.98f, 0.0f).y + 0.005f;
        float y = lerp(0.004f, topY, v);
        float flare = (v < 0.06f) ? (1.0f - v / 0.06f) * 0.055f : 0.0f;
        float billow = -0.032f * sag * sinf(v * PI) + 0.009f * sinf(x * 7.2f + sgn * 1.3f) * (1.0f - v * 0.4f);
        return vec3{x, y, sgn * (wallZ + flare + billow + thick)};
    };
    for (int side = -1; side <= 1; side += 2) {
        float sgn = (float)side;
        for (int face = 0; face < 2; ++face) {
            float off = face == 0 ? 0.0f : -0.006f;
            m.st = face == 0 ? sOut : sIn;
            vec3 nrm{0.0f, 0.0f, face == 0 ? sgn : -sgn};
            for (int i = 0; i < NX; ++i) {
                float x0 = lerp(-2.44f, 2.44f, (float)i / NX);
                float x1 = lerp(-2.44f, 2.44f, (float)(i + 1) / NX);
                for (int j = 0; j < WY; ++j) {
                    qf(wallPt(x0, sgn, wv[j], off), wallPt(x1, sgn, wv[j], off),
                       wallPt(x1, sgn, wv[j + 1], off), wallPt(x0, sgn, wv[j + 1], off), nrm);
                }
            }
        }
        m.st = sDark;
        for (int b = 0; b < 2; ++b) {
            float cx = b == 0 ? -1.56f : 1.56f;
            m.cyl(vec3{cx - 0.36f, 1.30f, sgn * (wallZ + 0.036f)},
                  vec3{cx + 0.36f, 1.30f, sgn * (wallZ + 0.036f)}, 0.036f, 0.036f, 6, true);
            for (int k = -1; k <= 1; k += 2)
                m.box(vec3{cx + k * 0.22f, 1.39f, sgn * (wallZ + 0.044f)}, vec3{0.015f, 0.11f, 0.038f});
        }
    }

    const int BZ = 12, BY = 4;
    const float bx = -2.42f;
    auto backPt = [&](float z, float v, float thick) {
        float u = fabsf(z) / eaveZ;
        float sgn = z < 0.0f ? -1.0f : 1.0f;
        float topY = roofPt(bx, sgn, clampf(u, 0.0f, 1.0f), -0.004f).y;
        float y = lerp(0.004f, topY, v);
        float flare = v < 0.06f ? (1.0f - v / 0.06f) * 0.045f : 0.0f;
        float sag = 0.026f * sinf(u * PI) * sinf(v * PI) + 0.007f * sinf(z * 6.5f) * (1.0f - v * 0.3f);
        return vec3{bx - flare + sag - thick, y, z};
    };
    for (int face = 0; face < 2; ++face) {
        float off = face == 0 ? 0.0f : -0.007f;
        m.st = face == 0 ? sOut : sIn;
        vec3 nrm{face == 0 ? -1.0f : 1.0f, 0.0f, 0.0f};
        for (int i = 0; i < BZ; ++i) {
            float z0 = lerp(-wallZ, wallZ, (float)i / BZ);
            float z1 = lerp(-wallZ, wallZ, (float)(i + 1) / BZ);
            for (int j = 0; j < BY; ++j) {
                float v0 = (float)j / BY, v1 = (float)(j + 1) / BY;
                qf(backPt(z0, v0, off), backPt(z1, v0, off),
                   backPt(z1, v1, off), backPt(z0, v1, off), nrm);
            }
        }
    }
    m.st = sDark;
    m.box(vec3{bx - 0.012f, 1.15f, 0.0f}, vec3{0.010f, 1.14f, 0.042f});
    for (int k = 0; k < 3; ++k) {
        float ty = 0.45f + k * 0.56f;
        m.box(vec3{bx - 0.022f, ty, 0.0f}, vec3{0.008f, 0.018f, 0.075f});
    }

    const float fx = 2.41f;
    for (int face = 0; face < 2; ++face) {
        float off = face == 0 ? 0.004f : -0.003f;
        m.st = face == 0 ? sDark : sIn;
        vec3 nrm{face == 0 ? 1.0f : -1.0f, 0.0f, 0.0f};
        for (int i = 0; i < 12; ++i) {
            float z0 = lerp(-wallZ, wallZ, (float)i / 12.0f);
            float z1 = lerp(-wallZ, wallZ, (float)(i + 1) / 12.0f);
            float y0 = roofPt(fx, z0 < 0 ? -1.0f : 1.0f, fabsf(z0) / eaveZ, 0.0f).y;
            float y1 = roofPt(fx, z1 < 0 ? -1.0f : 1.0f, fabsf(z1) / eaveZ, 0.0f).y;
            qf(vec3{fx + off, y0, z0}, vec3{fx + off, y1, z1},
               vec3{fx + off, y1 - 0.11f, z1}, vec3{fx + off, y0 - 0.11f, z0}, nrm);
        }
    }

    for (int side = -1; side <= 1; side += 2) {
        float sgn = (float)side;
        auto curtPt = [&](float s, float t, float off) {
            float zOut = sgn * lerp(1.86f, 1.80f, s);
            float yOut = lerp(1.56f, 0.06f, s);
            float zIn  = sgn * lerp(0.14f, 1.66f, powf(s, 0.62f));
            float yIn  = lerp(2.48f, 0.06f, s) - 0.10f * sinf(s * PI);
            float fold = 0.032f * sinf(t * PI * 2.0f) * (1.0f - s * 0.4f);
            return vec3{fx - 0.02f + fold + off, lerp(yIn, yOut, t), lerp(zIn, zOut, t)};
        };
        for (int face = 0; face < 2; ++face) {
            float off = face == 0 ? 0.005f : -0.005f;
            m.st = face == 0 ? sOut : sIn;
            vec3 nrm{face == 0 ? 1.0f : -1.0f, 0.0f, 0.0f};
            for (int i = 0; i < 5; ++i) {
                float s0 = i / 5.0f, s1 = (i + 1) / 5.0f;
                for (int j = 0; j < 3; ++j) {
                    float t0 = j / 3.0f, t1 = (j + 1) / 3.0f;
                    qf(curtPt(s0, t0, off), curtPt(s0, t1, off),
                       curtPt(s1, t1, off), curtPt(s1, t0, off), nrm);
                }
            }
        }
        m.st = sDark;
        m.cyl(vec3{fx - 0.04f, 0.04f, sgn * 1.72f}, vec3{fx - 0.04f, 1.56f, sgn * 1.78f},
              0.082f, 0.064f, 7, false);
        for (int k = 0; k < 2; ++k) {
            float ty = k == 0 ? 0.62f : 1.18f;
            m.box(vec3{fx - 0.05f, ty, sgn * 1.77f}, vec3{0.095f, 0.022f, 0.105f});
        }
    }

    const float rOff = 0.036f;
    m.st = sWood;
    m.cyl(vec3{-2.43f, ridgeY - rOff, 0.0f}, vec3{2.43f, ridgeY - rOff, 0.0f}, 0.034f, 0.034f, 8, true);
    for (int side = -1; side <= 1; side += 2)
        m.cyl(vec3{-2.42f, eaveY - 0.050f, side * poleZ}, vec3{2.42f, eaveY - 0.050f, side * poleZ}, 0.024f, 0.024f, 6, true);
    m.cyl(vec3{px[0], 0.022f, 0.0f}, vec3{px[0], ridgeY - rOff, 0.0f}, 0.036f, 0.036f, 8, false);
    m.st = sIron;
    m.box(vec3{px[0], 0.011f, 0.0f}, vec3{0.075f, 0.011f, 0.075f});

    for (int k = 0; k < 4; ++k) {
        float x = px[k];
        float yTop = ridgeY - rOff;
        float yEav = eaveY - 0.050f + (1.0f - poleZ / eaveZ) * (ridgeY - eaveY);
        for (int side = -1; side <= 1; side += 2) {
            float sgn = (float)side;
            m.st = sWood;
            m.cyl(vec3{x, 0.022f, sgn * poleZ}, vec3{x, yEav, sgn * poleZ}, 0.026f, 0.025f, 8, false);
            m.cyl(vec3{x, yEav, sgn * poleZ}, vec3{x, yTop, 0.0f}, 0.025f, 0.025f, 8, false);
            m.st = k % 2 == 0 ? sRust : sIron;
            m.box(vec3{x, 0.011f, sgn * poleZ}, vec3{0.062f, 0.011f, 0.062f});
            m.st = sIron;
            m.box(vec3{x, yEav - 0.008f, sgn * (poleZ - 0.006f)}, vec3{0.034f, 0.044f, 0.038f});
        }
        m.st = sIron;
        m.box(vec3{x, yTop - 0.022f, 0.0f}, vec3{0.040f, 0.046f, 0.052f});
        float tz = (yTop - 2.18f) / ((ridgeY - eaveY) / eaveZ);
        m.st = sWood;
        m.cyl(vec3{x, 2.18f, -tz}, vec3{x, 2.18f, tz}, 0.021f, 0.021f, 6, false);
    }

    auto addGuy = [&](vec3 gPos, vec3 sBase) {
        vec3 dXZ = norm(vec3{sBase.x - gPos.x, 0.0f, sBase.z - gPos.z});
        vec3 sBot = sBase - dXZ * 0.040f + vec3{0.0f, -0.09f, 0.0f};
        vec3 sTop = sBase + dXZ * 0.088f + vec3{0.0f,  0.22f, 0.0f};
        vec3 rEnd = sBase + dXZ * 0.052f + vec3{0.0f,  0.135f, 0.0f};

        m.st = sBrass;
        m.cyl(gPos - dXZ * 0.012f, gPos + dXZ * 0.012f, 0.018f, 0.018f, 6, false);

        m.st = sRope;
        std::vector<vec3> pts(4);
        for (int i = 0; i < 4; ++i) {
            float t = i / 3.0f;
            pts[i] = lerp(gPos, rEnd, t) - vec3{0.0f, 0.026f * sinf(t * PI), 0.0f};
        }
        m.tube(pts, 0.0075f, 4);

        vec3 rDir = norm(rEnd - gPos);
        m.st = sCotW;
        alignY(X0, lerp(gPos, rEnd, 0.62f), rDir);
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.016f, 0.044f, 0.012f});
        m.X = X0;

        m.st = sRust;
        m.cyl(sBot, sTop, 0.011f, 0.015f, 5, true);
        m.st = sIron;
        alignY(X0, sTop - dXZ * 0.01f, dXZ + vec3{0.0f, 0.25f, 0.0f});
        m.box(vec3{0.0f, 0.02f, 0.0f}, vec3{0.014f, 0.028f, 0.010f});
        m.X = X0;
    };

    for (int side = -1; side <= 1; side += 2) {
        float sgn = (float)side;
        for (int k = 0; k < 4; ++k) {
            float gx = px[k];
            vec3 gPos = roofPt(gx, sgn, 1.0f, 0.0f) + vec3{0.0f, -0.018f, -sgn * 0.005f};
            vec3 sBase{gx + rng.r(-0.03f, 0.03f), 0.0f, sgn * (2.56f + rng.r(-0.04f, 0.04f))};
            addGuy(gPos, sBase);
        }
    }
    addGuy(vec3{-2.46f, ridgeY - 0.03f, 0.0f}, vec3{-3.18f, 0.0f, 0.0f});

    auto drawCot = [&](float cx, float cz, float yaw, float bShift) {
        mat4 XC = X0 * mTrans(vec3{cx, 0.0f, cz}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw));
        m.X = XC;
        const float lx[3] = {-0.80f, 0.0f, 0.80f};
        const float legAng = atan2f(0.66f, 0.388f);
        for (int i = 0; i < 3; ++i) {
            for (int l = 0; l < 2; ++l) {
                float ox = lx[i] + (l == 0 ? -0.016f : 0.016f);
                float sg = l == 0 ? 1.0f : -1.0f;
                m.st = sCotW;
                m.X = XC * mTrans(vec3{ox, 0.212f, -0.01f}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, sg * legAng));
                m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.013f, 0.383f, 0.017f});
                m.X = XC;
                m.st = sIron;
                m.box(vec3{ox, 0.016f, -sg * 0.34f}, vec3{0.020f, 0.016f, 0.024f});
            }
            m.st = sIron;
            m.cyl(vec3{lx[i] - 0.034f, 0.212f, -0.01f}, vec3{lx[i] + 0.034f, 0.212f, -0.01f}, 0.010f, 0.010f, 5, false);
        }
        m.st = sCotW;
        for (int s = -1; s <= 1; s += 2)
            m.box(vec3{0.0f, 0.425f, s * 0.33f}, vec3{0.98f, 0.021f, 0.017f});
        for (int e = -1; e <= 1; e += 2)
            m.box(vec3{e * 0.96f, 0.428f, 0.0f}, vec3{0.016f, 0.018f, 0.35f});
        m.st = sIron;
        for (int e = -1; e <= 1; e += 2)
            for (int s = -1; s <= 1; s += 2)
                m.box(vec3{e * 0.96f, 0.426f, s * 0.33f}, vec3{0.032f, 0.026f, 0.025f});

        auto deckPt = [&](float u, float v, float off) {
            float x = lerp(-0.94f, 0.94f, u);
            float z = lerp(-0.342f, 0.342f, v);
            float sag = 0.020f * sinf(v * PI) * (0.35f + 0.65f * sinf(u * PI));
            return vec3{x, 0.448f - sag + off, z};
        };
        for (int f = 0; f < 2; ++f) {
            float off = f == 0 ? 0.0f : -0.005f;
            m.st = f == 0 ? sCot : sDark;
            vec3 nrm{0.0f, f == 0 ? 1.0f : -1.0f, 0.0f};
            for (int i = 0; i < 6; ++i)
                for (int j = 0; j < 3; ++j)
                    qf(deckPt(i / 6.0f, j / 3.0f, off), deckPt((i + 1) / 6.0f, j / 3.0f, off),
                       deckPt((i + 1) / 6.0f, (j + 1) / 3.0f, off), deckPt(i / 6.0f, (j + 1) / 3.0f, off), nrm);
        }

        auto blkPt = [&](float u, float v, float off) {
            float x = lerp(-0.88f + bShift, -0.18f + bShift, u);
            float a = lerp(-0.46f, 0.46f, v);
            float z = v < 0.15f ? -0.362f : (v > 0.85f ? 0.362f : lerp(-0.345f, 0.345f, (v - 0.15f) / 0.70f));
            float drape = v < 0.15f ? (1.0f - v / 0.15f) * 0.070f : (v > 0.85f ? ((v - 0.85f) / 0.15f) * 0.070f : 0.0f);
            float fold = 0.008f * sinf(u * PI * 3.0f + a * 2.0f) * sinf(v * PI);
            float y = 0.470f - 0.014f * sinf(v * PI) - drape + fold + off;
            return vec3{x, y, z};
        };
        for (int f = 0; f < 2; ++f) {
            float off = f == 0 ? 0.0f : -0.006f;
            m.st = sBlk;
            vec3 nrm{0.0f, f == 0 ? 1.0f : -1.0f, 0.0f};
            for (int i = 0; i < 4; ++i)
                for (int j = 0; j < 4; ++j)
                    qf(blkPt(i / 4.0f, j / 4.0f, off), blkPt((i + 1) / 4.0f, j / 4.0f, off),
                       blkPt((i + 1) / 4.0f, (j + 1) / 4.0f, off), blkPt(i / 4.0f, (j + 1) / 4.0f, off), nrm);
        }
        m.st = sPil;
        m.X = XC * mTrans(vec3{0.73f, 0.480f, rng.r(-0.02f, 0.02f)}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, rng.r(-0.09f, 0.09f)));
        m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{0.165f, 0.058f, 0.245f}, 8, 5);
        m.X = X0;
    };
    drawCot(-0.32f, -1.09f,  0.030f, 0.00f);
    drawCot(-0.14f,  1.09f, -0.026f, 0.06f);

    m.st = sDuck;
    for (int s = -1; s <= 1; s += 2)
        m.box(vec3{0.36f, 0.009f, s * 0.34f}, vec3{1.88f, 0.009f, 0.038f});
    for (int i = 0; i < 14; ++i) {
        float sx = lerp(-1.46f, 2.18f, i / 13.0f);
        m.X = X0 * mTrans(vec3{sx, 0.027f, rng.r(-0.012f, 0.012f)}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, rng.r(-0.018f, 0.018f)));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.105f, 0.009f, 0.46f});
    }
    m.X = X0;

    const float crX = -1.88f, crZ = 0.0f;
    m.st = sCrate;
    for (int s = -1; s <= 1; s += 2)
        m.box(vec3{crX, 0.015f, crZ + s * 0.26f}, vec3{0.22f, 0.015f, 0.035f});
    m.box(vec3{crX, 0.225f, crZ}, vec3{0.21f, 0.195f, 0.33f});
    m.box(vec3{crX, 0.432f, crZ}, vec3{0.225f, 0.013f, 0.348f});
    for (int a = -1; a <= 1; a += 2)
        for (int b = -1; b <= 1; b += 2)
            m.box(vec3{crX + a * 0.212f, 0.225f, crZ + b * 0.332f}, vec3{0.018f, 0.198f, 0.018f});
    m.st = sIron;
    for (int b = -1; b <= 1; b += 2)
        m.box(vec3{crX + 0.220f, 0.408f, crZ + b * 0.18f}, vec3{0.012f, 0.036f, 0.018f});
    m.st = sRope;
    for (int b = -1; b <= 1; b += 2) {
        std::vector<vec3> hp = {
            vec3{crX - 0.08f, 0.34f, crZ + b * 0.340f}, vec3{crX - 0.05f, 0.29f, crZ + b * 0.365f},
            vec3{crX + 0.05f, 0.29f, crZ + b * 0.365f}, vec3{crX + 0.08f, 0.34f, crZ + b * 0.340f}
        };
        m.tube(hp, 0.009f, 4);
    }

    mat4 XT = X0 * mTrans(vec3{crX, 0.445f, crZ + 0.06f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.09f));
    m.X = XT;
    m.st = sTin;
    m.box(vec3{0.0f, 0.052f, 0.0f}, vec3{0.105f, 0.052f, 0.145f});
    m.box(vec3{0.0f, 0.106f, 0.0f}, vec3{0.110f, 0.008f, 0.150f});
    m.st = sCross;
    m.box(vec3{0.0f, 0.115f, 0.0f}, vec3{0.042f, 0.002f, 0.014f});
    m.box(vec3{0.0f, 0.115f, 0.0f}, vec3{0.014f, 0.002f, 0.042f});
    m.box(vec3{0.106f, 0.052f, 0.0f}, vec3{0.002f, 0.030f, 0.010f});
    m.box(vec3{0.106f, 0.052f, 0.0f}, vec3{0.002f, 0.010f, 0.030f});
    m.st = sIron;
    m.box(vec3{0.0f, 0.122f, 0.0f}, vec3{0.010f, 0.010f, 0.045f});
    m.X = X0;

    m.st = sIron;
    m.cyl(vec3{0.0f, ridgeY - rOff - 0.018f, 0.0f}, vec3{0.0f, 2.22f, 0.0f}, 0.006f, 0.006f, 5, false);
    m.st = sBrass;
    m.cyl(vec3{0.0f, 2.135f, 0.0f}, vec3{0.0f, 2.215f, 0.0f}, 0.092f, 0.044f, 7, true);
    m.cyl(vec3{0.0f, 1.930f, 0.0f}, vec3{0.0f, 2.005f, 0.0f}, 0.088f, 0.072f, 7, true);
    m.st = sGlow;
    m.ball(vec3{0.0f, 2.070f, 0.0f}, vec3{0.064f, 0.072f, 0.064f}, 7, 4);
    m.st = sIron;
    for (int k = 0; k < 2; ++k) {
        float ang = k * PI * 0.5f;
        float ca = cosf(ang), sa = sinf(ang);
        for (int s = -1; s <= 1; s += 2) {
            std::vector<vec3> guard = {
                vec3{s * ca * 0.072f, 2.000f, s * sa * 0.072f},
                vec3{s * ca * 0.082f, 2.045f, s * sa * 0.082f},
                vec3{s * ca * 0.082f, 2.095f, s * sa * 0.082f},
                vec3{s * ca * 0.076f, 2.140f, s * sa * 0.076f}
            };
            m.tube(guard, 0.0045f, 4);
        }
    }

    m.X = X0;
}

static void dsStairLeft(MB &m) {
  if (NightMesh::append<grid_placed_dsStairLeft>(m, 123u)) return; dsStairsBroken(m, 3); }
static void dsPipes(MB &m) {
  if (NightMesh::append<grid_placed_dsPipes>(m, 123u)) return; dsPipesTorn(m, 3); }
static void dsNest(MB &m) {
  if (NightMesh::append<grid_placed_dsNest>(m, 123u)) return; dsSandbagNest(m, 3); }
static void dsRocksA(MB &m) {
  if (NightMesh::append<grid_placed_dsRocksA>(m, 123u)) return; dsRockShelf(m, 3); }
static void dsRocksB(MB &m) {
  if (NightMesh::append<grid_placed_dsRocksB>(m, 123u)) return; dsRockShelf(m, 8); }
static void dsGrassA(MB &m) {
  if (NightMesh::append<grid_placed_dsGrassA>(m, 123u)) return; dsDryGrass(m, 3); }
static void dsGrassB(MB &m) {
  if (NightMesh::append<grid_placed_dsGrassB>(m, 123u)) return; dsDryGrass(m, 11); }
static void dsShells(MB &m) {
  if (NightMesh::append<grid_placed_dsShells>(m, 123u)) return; dsShellCases(m, 3); }
static void dsBouldersA(MB &m) {
  if (NightMesh::append<grid_placed_dsBouldersA>(m, 123u)) return; dsBoulders(m, 3); }
static void dsBouldersB(MB &m) {
  if (NightMesh::append<grid_placed_dsBouldersB>(m, 123u)) return; dsBoulders(m, 9); }
static void dsDrums(MB &m) {
  if (NightMesh::append<grid_placed_dsDrums>(m, 123u)) return; dsFuelDrums(m, 3); }
static void (*const warMake[])(MB &) = {dsFlak, dsTower, dsTent, dsHeli, dsPlayground, dsRuin, dsHowitzer, dsBunker, dsTankWreck, dsHouse, dsWire, dsAmmo, dsApc, dsRadio, dsHospital, dsBridge, dsPine, dsJunk, dsHulk, dsSlab, dsWallRest, dsVan, dsPost, dsPillar, dsDeck, dsStackDown, dsCouch, dsIcebox, dsTubLeft, dsStairLeft, dsPipes, dsNest, dsRocksA, dsRocksB, dsGrassA, dsGrassB, dsTrackLinks,
                                           dsHeavyGun, dsWireCoil, dsShells, dsBouldersA, dsBouldersB,
                                           dsDrums, dsRadioPost, dsAmmoPallet, dsFieldTent};
