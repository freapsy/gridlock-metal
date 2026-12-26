// What stands about on the land around the small map's houses: tractor, shed, field wall, jetty, fallen tree.
static void dsTractor(MB &m) {
  if (NightMesh::append<grid_placed_dsTractor>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(1954);
    auto at = [&](vec3 p, quat q) { m.X = X0 * mTrans(p) * mQuat(q); };

    auto wheel = [&](vec3 c, float R, float hw, int lugs, float rimR, int segs) {
        m.X = X0 * mTrans(c);
        m.st = S(0x1C1C1C, M_RUBBER, 0.92f);
        std::vector<vec3> tp;
        for (int i = 0; i <= segs; i++) {
            float a = TAU * (float)i / (float)segs;
            tp.push_back(vec3{cosf(a) * (R - hw), sinf(a) * (R - hw), 0});
        }
        m.tube(tp, hw, 12);
        for (int i = 0; i < lugs; i++) {
            float a = TAU * (float)i / (float)lugs;
            m.X = X0 * mTrans(c) * mQuat(qaxis(vec3{0, 0, 1}, a));
            m.st = S(0x151515, M_RUBBER, 0.95f);
            m.box(vec3{R * 0.93f, 0, 0}, vec3{R * 0.07f, R * 0.07f, hw * 0.92f});
        }
        m.X = X0 * mTrans(c);
        m.st = S(0xD6C6A4, M_CARPAINT, 0.62f, 0, 0.1f);
        m.cyl(vec3{0, 0, -hw * 0.86f}, vec3{0, 0, hw * 0.86f}, rimR, rimR, 20, true);
        m.st = S(0x8E241C, M_CARPAINT, 0.64f, 0, 0.15f);
        m.cyl(vec3{0, 0, -hw * 0.92f}, vec3{0, 0, hw * 0.92f}, rimR * 0.42f, rimR * 0.42f, 14, true);
        m.st = S(0x4A4A4C, M_METAL, 0.55f, 0, 0.7f);
        for (int i = 0; i < 6; i++) {
            float a = TAU * (float)i / 6.0f;
            float bx = cosf(a) * rimR * 0.68f, by = sinf(a) * rimR * 0.68f;
            m.cyl(vec3{bx, by, -hw * 0.95f}, vec3{bx, by, hw * 0.95f}, 0.018f, 0.018f, 6, true);
        }
        m.st = S(0x3A3A3C, M_METAL, 0.6f, 0, 0.6f);
        m.cyl(vec3{0, 0, -hw}, vec3{0, 0, hw}, rimR * 0.16f, rimR * 0.16f, 10, true);
        m.X = X0;
    };

    auto fender = [&](float zc) {
        vec3 c = vec3{-0.85f, 0.68f, zc};
        float hw = 0.135f, ri = 0.735f, ro = 0.775f, a0 = 0.35f, a1 = 2.60f;
        float fz = zc > 0 ? 0.27f : -0.27f;
        int N = 10;
        m.st = S(0x9E2A20, M_CARPAINT, 0.68f, 0, 0.1f);
        for (int i = 0; i < N; i++) {
            float t0 = a0 + (a1 - a0) * (float)i / (float)N;
            float t1 = a0 + (a1 - a0) * (float)(i + 1) / (float)N;
            vec3 p00 = vec3{c.x + cosf(t0) * ro, c.y + sinf(t0) * ro, zc - hw};
            vec3 p01 = vec3{c.x + cosf(t0) * ro, c.y + sinf(t0) * ro, zc + hw};
            vec3 p10 = vec3{c.x + cosf(t1) * ro, c.y + sinf(t1) * ro, zc - hw};
            vec3 p11 = vec3{c.x + cosf(t1) * ro, c.y + sinf(t1) * ro, zc + hw};
            vec3 q00 = vec3{c.x + cosf(t0) * ri, c.y + sinf(t0) * ri, zc - hw};
            vec3 q01 = vec3{c.x + cosf(t0) * ri, c.y + sinf(t0) * ri, zc + hw};
            vec3 q10 = vec3{c.x + cosf(t1) * ri, c.y + sinf(t1) * ri, zc - hw};
            vec3 q11 = vec3{c.x + cosf(t1) * ri, c.y + sinf(t1) * ri, zc + hw};
            m.quad(p00, p10, p11, p01);
            m.quad(p01, p11, p10, p00);
            m.quad(q00, q01, q11, q10);
            m.quad(q10, q11, q01, q00);
            m.quad(p00, q00, q10, p10);
            m.quad(p10, q10, q00, p00);
            m.quad(p01, p11, q11, q01);
            m.quad(q01, q11, p11, p01);
        }
        m.st = S(0x8E241C, M_CARPAINT, 0.72f, 0, 0.15f);
        for (int s = -1; s <= 1; s += 2) {
            std::vector<vec3> pts;
            for (int i = 0; i <= 12; i++) {
                float t = a0 + (a1 - a0) * (float)i / 12.0f;
                pts.push_back(vec3{c.x + cosf(t) * (ro + 0.004f), c.y + sinf(t) * (ro + 0.004f), zc + s * hw});
            }
            m.tube(pts, 0.022f, 6);
        }
        m.st = S(0x3A3A3C, M_METAL, 0.65f, 0, 0.5f);
        float zz = zc - (zc > 0 ? hw * 0.9f : -hw * 0.9f);
        m.tube(std::vector<vec3>{vec3{c.x + cosf(0.55f) * ro, c.y + sinf(0.55f) * ro, zz}, vec3{-0.45f, 0.62f, fz}}, 0.018f, 6);
        m.tube(std::vector<vec3>{vec3{c.x + cosf(2.50f) * ro, c.y + sinf(2.50f) * ro, zz}, vec3{-1.18f, 0.62f, fz}}, 0.018f, 6);
    };

    wheel(vec3{-0.85f, 0.68f, 0.69f}, 0.68f, 0.16f, 16, 0.40f, 24);
    wheel(vec3{-0.85f, 0.68f, -0.69f}, 0.68f, 0.16f, 16, 0.40f, 24);
    wheel(vec3{0.95f, 0.36f, 0.60f}, 0.36f, 0.085f, 12, 0.21f, 20);
    wheel(vec3{0.95f, 0.36f, -0.60f}, 0.36f, 0.085f, 12, 0.21f, 20);
    fender(0.69f);
    fender(-0.69f);

    m.st = S(0x9E2A20, M_CARPAINT, 0.62f, 0, 0.15f);
    m.roundBox(vec3{0.50f, 0.98f, 0}, vec3{0.60f, 0.20f, 0.27f}, 0.06f);
    m.roundBox(vec3{1.16f, 0.96f, 0}, vec3{0.12f, 0.17f, 0.24f}, 0.05f);
    m.roundBox(vec3{0.50f, 1.19f, 0}, vec3{0.50f, 0.025f, 0.10f}, 0.02f);
    m.st = S(0x7A1E18, M_CARPAINT, 0.78f, 0, 0.1f);
    for (int s = -1; s <= 1; s += 2) {
        m.box(vec3{0.52f, 0.96f, s * 0.272f}, vec3{0.26f, 0.10f, 0.008f});
    }
    m.st = S(0x3A1410, M_METAL, 0.72f, 0, 0.3f);
    for (int s = -1; s <= 1; s += 2) {
        for (int i = 0; i < 8; i++) {
            float x = 0.30f + 0.063f * (float)i;
            m.box(vec3{x, 0.96f, s * 0.282f}, vec3{0.010f, 0.085f, 0.010f});
        }
    }
    m.st = S(0xC0C4C8, M_METAL, 0.3f, 0, 0.9f);
    for (int s = -1; s <= 1; s += 2) {
        m.box(vec3{0.50f, 0.80f, s * 0.278f}, vec3{0.56f, 0.012f, 0.008f});
        m.cyl(vec3{1.00f, 0.90f, s * 0.272f}, vec3{1.00f, 0.90f, s * 0.300f}, 0.015f, 0.015f, 8, true);
        m.box(vec3{1.00f, 0.87f, s * 0.295f}, vec3{0.012f, 0.035f, 0.010f});
    }
    m.st = S(0x4A4A4C, M_METAL, 0.55f, 0, 0.7f);
    for (int s = -1; s <= 1; s += 2) {
        for (int i = 0; i < 7; i++) {
            float x = 0.166f * (float)i;
            m.cyl(vec3{x, 1.14f, s * 0.262f}, vec3{x, 1.14f, s * 0.280f}, 0.012f, 0.012f, 6, true);
        }
    }
    m.st = S(0x6B3A1E, M_METAL, 0.9f, 0, 0.2f);
    for (int i = 0; i < 4; i++) {
        float x = -0.02f + 0.28f * (float)i + r.r(-0.03f, 0.03f);
        float s = (i % 2 == 0) ? 1.0f : -1.0f;
        m.box(vec3{x, 0.86f, s * 0.274f}, vec3{0.045f, 0.018f, 0.004f});
    }
    m.st = S(0xC4B4A4, M_CARPAINT, 0.82f, 0, 0.05f);
    for (int i = 0; i < 3; i++) {
        float x = 0.15f + 0.30f * (float)i + r.r(-0.04f, 0.04f);
        float s = (i % 2 == 0) ? -1.0f : 1.0f;
        m.box(vec3{x, 1.02f + r.r(-0.03f, 0.03f), s * 0.276f}, vec3{0.055f, 0.006f, 0.003f});
    }

    m.st = S(0x8E241C, M_CARPAINT, 0.65f, 0, 0.15f);
    m.box(vec3{1.31f, 1.12f, 0}, vec3{0.04f, 0.035f, 0.25f});
    m.box(vec3{1.31f, 0.80f, 0}, vec3{0.04f, 0.035f, 0.25f});
    m.box(vec3{1.31f, 0.96f, 0.22f}, vec3{0.04f, 0.16f, 0.035f});
    m.box(vec3{1.31f, 0.96f, -0.22f}, vec3{0.04f, 0.16f, 0.035f});
    m.st = S(0x2E2E30, M_METAL, 0.55f, 0, 0.7f);
    for (int i = 0; i < 9; i++) {
        float z = -0.18f + 0.045f * (float)i;
        m.box(vec3{1.325f, 0.96f, z}, vec3{0.015f, 0.15f, 0.008f});
    }
    m.box(vec3{1.33f, 0.90f, 0}, vec3{0.018f, 0.010f, 0.20f});
    m.box(vec3{1.33f, 1.02f, 0}, vec3{0.018f, 0.010f, 0.20f});
    m.st = S(0xC8CCD0, M_METAL, 0.25f, 0, 1.0f);
    m.cyl(vec3{0.95f, 1.18f, 0}, vec3{0.95f, 1.24f, 0}, 0.035f, 0.030f, 12, true);

    for (int s = -1; s <= 1; s += 2) {
        m.st = S(0xC8CCD0, M_METAL, 0.25f, 0, 1.0f);
        m.cyl(vec3{1.22f, 1.02f, s * 0.30f}, vec3{1.36f, 1.02f, s * 0.30f}, 0.085f, 0.095f, 16, true);
        m.st = S(0xFFF4D2, M_PLAIN, 0.18f, 0.6f, 0.0f);
        m.ball(vec3{1.365f, 1.02f, s * 0.30f}, vec3{0.03f, 0.075f, 0.075f}, 14, 8);
        m.st = S(0x8E241C, M_CARPAINT, 0.65f, 0, 0.15f);
        m.cyl(vec3{1.20f, 1.02f, s * 0.30f}, vec3{1.23f, 1.02f, s * 0.30f}, 0.06f, 0.085f, 14, true);
        m.st = S(0x3A3A3C, M_METAL, 0.6f, 0, 0.5f);
        m.tube(std::vector<vec3>{vec3{1.22f, 0.94f, s * 0.23f}, vec3{1.26f, 0.98f, s * 0.29f}, vec3{1.27f, 1.02f, s * 0.30f}}, 0.014f, 6);
    }

    m.st = S(0x3C3C3E, M_METAL, 0.72f, 0, 0.45f);
    m.roundBox(vec3{0.55f, 0.48f, 0}, vec3{0.34f, 0.09f, 0.17f}, 0.03f);
    m.box(vec3{0.55f, 0.64f, 0}, vec3{0.36f, 0.10f, 0.20f});
    m.st = S(0x4A4A4C, M_METAL, 0.68f, 0, 0.5f);
    m.box(vec3{0.55f, 0.76f, 0}, vec3{0.38f, 0.035f, 0.22f});
    for (int s = -1; s <= 1; s += 2) {
        m.st = S(0x353537, M_METAL, 0.75f, 0, 0.4f);
        m.box(vec3{0.55f, 0.64f, s * 0.205f}, vec3{0.28f, 0.07f, 0.012f});
        m.st = S(0x6A6A6C, M_METAL, 0.55f, 0, 0.7f);
        for (int i = 0; i < 5; i++) {
            float x = 0.30f + 0.125f * (float)i;
            m.cyl(vec3{x, 0.64f, s * 0.215f}, vec3{x, 0.64f, s * 0.228f}, 0.016f, 0.016f, 6, true);
        }
    }

    m.st = S(0x5A3A24, M_METAL, 0.88f, 0, 0.25f);
    for (int i = 0; i < 4; i++) {
        float x = 0.30f + 0.13f * (float)i;
        m.tube(std::vector<vec3>{vec3{x, 0.70f, 0.20f}, vec3{x, 0.72f, 0.27f}, vec3{0.72f, 0.76f, 0.30f}}, 0.022f, 7);
    }
    m.cyl(vec3{0.72f, 0.72f, 0.30f}, vec3{0.72f, 0.84f, 0.30f}, 0.035f, 0.035f, 10, true);
    m.tube(std::vector<vec3>{vec3{0.72f, 0.82f, 0.30f}, vec3{0.78f, 0.96f, 0.34f}, vec3{0.80f, 1.12f, 0.34f}, vec3{0.80f, 1.38f, 0.34f}, vec3{0.86f, 1.50f, 0.34f}}, 0.028f, 8);
    m.cyl(vec3{0.80f, 1.12f, 0.34f}, vec3{0.80f, 1.38f, 0.34f}, 0.060f, 0.060f, 16, true);
    m.st = S(0x2A2A2C, M_METAL, 0.8f, 0, 0.3f);
    m.cyl(vec3{0.80f, 1.38f, 0.34f}, vec3{0.80f, 1.40f, 0.34f}, 0.065f, 0.050f, 12, true);
    m.st = S(0x3A3A3C, M_METAL, 0.65f, 0, 0.5f);
    m.box(vec3{0.80f, 1.25f, 0.285f}, vec3{0.02f, 0.02f, 0.025f});

    m.st = S(0x3A3A3C, M_METAL, 0.7f, 0, 0.5f);
    m.tube(std::vector<vec3>{vec3{0.35f, 0.72f, -0.20f}, vec3{0.35f, 0.74f, -0.28f}, vec3{0.78f, 0.78f, -0.30f}, vec3{0.82f, 0.80f, -0.32f}}, 0.026f, 8);
    m.cyl(vec3{0.82f, 0.80f, -0.32f}, vec3{0.82f, 0.96f, -0.32f}, 0.085f, 0.085f, 16, true);
    m.st = S(0x4A4A4C, M_METAL, 0.6f, 0, 0.6f);
    m.cyl(vec3{0.82f, 0.96f, -0.32f}, vec3{0.82f, 0.99f, -0.32f}, 0.095f, 0.085f, 16, true);
    m.st = S(0x5A3A24, M_METAL, 0.85f, 0, 0.3f);
    m.cyl(vec3{0.82f, 0.99f, -0.32f}, vec3{0.82f, 1.02f, -0.32f}, 0.022f, 0.018f, 8, true);

    m.st = S(0x3A3A3C, M_METAL, 0.65f, 0, 0.5f);
    m.cyl(vec3{1.06f, 0.78f, 0}, vec3{1.14f, 0.78f, 0}, 0.04f, 0.04f, 10, true);
    for (int i = 0; i < 4; i++) {
        at(vec3{1.10f, 0.78f, 0}, qaxis(vec3{1, 0, 0}, 0.6f + PI * 0.5f * (float)i));
        m.box(vec3{0, 0.085f, 0}, vec3{0.008f, 0.065f, 0.035f});
    }
    m.X = X0;
    m.st = S(0x2E2E30, M_METAL, 0.6f, 0, 0.6f);
    m.cyl(vec3{0.98f, 0.62f, 0}, vec3{1.06f, 0.62f, 0}, 0.10f, 0.10f, 16, true);
    m.cyl(vec3{0.98f, 0.78f, 0}, vec3{1.06f, 0.78f, 0}, 0.055f, 0.055f, 12, true);
    m.st = S(0x1A1A1A, M_RUBBER, 0.85f);
    m.box(vec3{1.02f, 0.70f, 0}, vec3{0.012f, 0.12f, 0.03f});
    m.st = S(0x3A3A3C, M_METAL, 0.65f, 0, 0.5f);
    m.cyl(vec3{1.06f, 0.62f, 0}, vec3{1.36f, 0.62f, 0}, 0.016f, 0.016f, 8, true);
    m.cyl(vec3{1.36f, 0.62f, 0}, vec3{1.46f, 0.62f, 0}, 0.020f, 0.020f, 8, true);
    m.cyl(vec3{1.46f, 0.62f, -0.09f}, vec3{1.46f, 0.62f, 0.09f}, 0.018f, 0.018f, 8, true);

    m.st = S(0x333335, M_METAL, 0.75f, 0, 0.45f);
    for (int s = -1; s <= 1; s += 2) {
        m.box(vec3{-0.05f, 0.58f, s * 0.26f}, vec3{1.20f, 0.055f, 0.045f});
    }
    m.box(vec3{1.05f, 0.58f, 0}, vec3{0.05f, 0.05f, 0.30f});
    m.box(vec3{-1.15f, 0.58f, 0}, vec3{0.05f, 0.05f, 0.30f});
    m.box(vec3{0.10f, 0.58f, 0}, vec3{0.05f, 0.05f, 0.30f});
    m.roundBox(vec3{0.10f, 0.64f, 0}, vec3{0.10f, 0.16f, 0.20f}, 0.04f);
    m.roundBox(vec3{-0.33f, 0.64f, 0}, vec3{0.34f, 0.14f, 0.17f}, 0.04f);
    m.ball(vec3{-0.85f, 0.68f, 0}, vec3{0.20f, 0.20f, 0.22f}, 14, 9);
    for (int s = -1; s <= 1; s += 2) {
        m.cyl(vec3{-0.85f, 0.68f, s * 0.18f}, vec3{-0.85f, 0.68f, s * 0.56f}, 0.075f, 0.075f, 12, true);
        m.cyl(vec3{-0.85f, 0.68f, s * 0.52f}, vec3{-0.85f, 0.68f, s * 0.70f}, 0.13f, 0.13f, 14, true);
    }

    m.st = S(0x3A3A3C, M_METAL, 0.7f, 0, 0.5f);
    m.box(vec3{0.95f, 0.36f, 0}, vec3{0.045f, 0.05f, 0.56f});
    m.roundBox(vec3{0.95f, 0.43f, 0}, vec3{0.07f, 0.06f, 0.09f}, 0.02f);
    for (int s = -1; s <= 1; s += 2) {
        m.cyl(vec3{0.95f, 0.28f, s * 0.52f}, vec3{0.95f, 0.46f, s * 0.52f}, 0.05f, 0.05f, 10, true);
        m.cyl(vec3{0.95f, 0.36f, s * 0.52f}, vec3{0.95f, 0.36f, s * 0.61f}, 0.04f, 0.04f, 10, true);
        m.tube(std::vector<vec3>{vec3{0.95f, 0.34f, s * 0.52f}, vec3{1.02f, 0.30f, s * 0.48f}}, 0.015f, 6);
    }
    m.tube(std::vector<vec3>{vec3{1.02f, 0.30f, -0.48f}, vec3{1.02f, 0.30f, 0.48f}}, 0.018f, 6);
    m.ball(vec3{1.02f, 0.30f, -0.48f}, vec3{0.03f, 0.03f, 0.03f}, 10, 6);
    m.ball(vec3{1.02f, 0.30f, 0.48f}, vec3{0.03f, 0.03f, 0.03f}, 10, 6);
    m.roundBox(vec3{0.06f, 0.78f, 0}, vec3{0.06f, 0.07f, 0.06f}, 0.02f);
    m.tube(std::vector<vec3>{vec3{0.06f, 0.74f, -0.08f}, vec3{0.55f, 0.50f, -0.32f}, vec3{1.02f, 0.30f, -0.48f}}, 0.016f, 6);

    vec3 sc = vec3{-0.16f, 1.20f, 0};
    vec3 sd = norm(vec3{-0.22f, 0.40f, 0});
    vec3 se2 = vec3{sd.y, -sd.x, 0};
    m.st = S(0x1E1A18, M_RUBBER, 0.65f, 0, 0.0f);
    std::vector<vec3> sw;
    for (int i = 0; i < 20; i++) {
        float a = TAU * (float)i / 20.0f;
        sw.push_back(vec3{sc.x + se2.x * sinf(a) * 0.17f, sc.y + se2.y * sinf(a) * 0.17f, cosf(a) * 0.17f});
    }
    sw.push_back(sw[0]);
    m.tube(sw, 0.022f, 8);
    m.st = S(0x3A3A3C, M_METAL, 0.6f, 0, 0.6f);
    for (int k = 0; k < 3; k++) {
        float a = 0.4f + TAU * (float)k / 3.0f;
        vec3 p = vec3{sc.x + se2.x * sinf(a) * 0.15f, sc.y + se2.y * sinf(a) * 0.15f, cosf(a) * 0.15f};
        m.cyl(sc, p, 0.013f, 0.013f, 6, true);
    }
    m.cyl(vec3{sc.x - sd.x * 0.03f, sc.y - sd.y * 0.03f, 0}, vec3{sc.x + sd.x * 0.035f, sc.y + sd.y * 0.035f, 0}, 0.035f, 0.035f, 10, true);
    m.tube(std::vector<vec3>{vec3{0.06f, 0.80f, 0}, vec3{sc.x - sd.x * 0.03f, sc.y - sd.y * 0.03f, 0}}, 0.024f, 8);

    m.st = S(0x3A3A3C, M_METAL, 0.7f, 0, 0.5f);
    m.cyl(vec3{-0.55f, 0.68f, 0}, vec3{-0.55f, 0.94f, 0}, 0.055f, 0.055f, 10, true);
    m.roundBox(vec3{-0.55f, 0.96f, 0}, vec3{0.24f, 0.035f, 0.26f}, 0.03f);
    m.st = S(0x4A3222, M_CLOTH, 0.88f, 0, 0.0f);
    m.roundBox(vec3{-0.55f, 1.01f, 0}, vec3{0.22f, 0.045f, 0.24f}, 0.04f);
    at(vec3{-0.80f, 1.20f, 0}, qaxis(vec3{0, 0, 1}, 0.14f));
    m.st = S(0x3A3A3C, M_METAL, 0.7f, 0, 0.5f);
    m.roundBox(vec3{0, 0, 0}, vec3{0.04f, 0.23f, 0.26f}, 0.03f);
    m.st = S(0x4A3222, M_CLOTH, 0.88f, 0, 0.0f);
    m.roundBox(vec3{0.035f, 0, 0}, vec3{0.04f, 0.21f, 0.24f}, 0.035f);
    m.X = X0;

    m.st = S(0x3A3A3C, M_METAL, 0.6f, 0, 0.6f);
    m.tube(std::vector<vec3>{vec3{-0.18f, 0.76f, 0.14f}, vec3{-0.24f, 0.90f, 0.22f}, vec3{-0.28f, 1.02f, 0.28f}}, 0.016f, 6);
    m.st = S(0x1A1A1A, M_RUBBER, 0.7f);
    m.ball(vec3{-0.28f, 1.04f, 0.28f}, vec3{0.035f, 0.035f, 0.035f}, 12, 7);
    m.st = S(0x3A3A3C, M_METAL, 0.6f, 0, 0.6f);
    m.tube(std::vector<vec3>{vec3{-0.42f, 0.76f, -0.14f}, vec3{-0.52f, 0.90f, -0.26f}, vec3{-0.56f, 1.00f, -0.30f}}, 0.015f, 6);
    m.st = S(0x1A1A1A, M_RUBBER, 0.7f);
    m.cyl(vec3{-0.555f, 0.99f, -0.30f}, vec3{-0.565f, 1.03f, -0.30f}, 0.022f, 0.022f, 8, true);

    m.st = S(0x333335, M_METAL, 0.75f, 0, 0.45f);
    m.box(vec3{-1.38f, 0.50f, 0}, vec3{0.10f, 0.035f, 0.06f});
    m.cyl(vec3{-1.42f, 0.46f, 0}, vec3{-1.42f, 0.56f, 0}, 0.015f, 0.015f, 8, true);
    for (int s = -1; s <= 1; s += 2) {
        m.tube(std::vector<vec3>{vec3{-1.15f, 0.58f, s * 0.20f}, vec3{-1.30f, 0.52f, s * 0.04f}}, 0.022f, 6);
    }
    m.cyl(vec3{-1.05f, 0.62f, 0}, vec3{-1.16f, 0.62f, 0}, 0.030f, 0.030f, 10, true);
    m.cyl(vec3{-1.30f, 0.62f, 0}, vec3{-1.16f, 0.62f, 0}, 0.035f, 0.035f, 10, true);

    for (int s = -1; s <= 1; s += 2) {
        m.st = S(0x3A3A3C, M_METAL, 0.7f, 0, 0.5f);
        m.box(vec3{-0.20f, 0.40f, s * 0.44f}, vec3{0.12f, 0.02f, 0.07f});
        m.tube(std::vector<vec3>{vec3{-0.20f, 0.55f, s * 0.26f}, vec3{-0.20f, 0.42f, s * 0.44f}}, 0.018f, 6);
    }

    m.st = S(0x6B3A1E, M_METAL, 0.9f, 0, 0.2f);
    for (int s = -1; s <= 1; s += 2) {
        for (int i = 0; i < 2; i++) {
            float x = -0.9f + 1.2f * (float)i + r.r(-0.1f, 0.1f);
            m.box(vec3{x, 0.58f, s * 0.306f}, vec3{0.07f, 0.025f, 0.004f});
        }
    }
    m.X = X0;
}
static void dsGardenShed(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsGardenShed>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);
    const float BM = 0.12f, EY = 1.885f, RY = 2.31f;
    const float RA = 0.4636476f, RL = 1.118034f;
    auto woodC = [&]() -> int {
        int k = r.i(6);
        const int c[6] = {0x8a7458, 0x7e674b, 0x947c5c, 0x766148, 0x887155, 0x826b50};
        return c[k];
    };
    auto shC = [&]() -> int {
        int k = r.i(12);
        if (k == 0) return 0x5d674e;
        if (k < 4) return 0x585048;
        if (k < 7) return 0x62584d;
        if (k < 10) return 0x50473f;
        return 0x695e52;
    };

    // Bodenplatte und Trittstufe
    m.st = S(0x8c8a83, M_STONE, 0.92f, 0.f, 0.f);
    m.roundBox(vec3{-0.01f, 0.06f, 0.f}, vec3{1.00f, 0.06f, 0.90f}, 0.012f);
    m.roundBox(vec3{1.085f, 0.045f, 0.f}, vec3{0.095f, 0.045f, 0.89f}, 0.010f);

    // Giebelfaecher mit schraegem oberen Abschluss
    auto gslant = [&](float xO, float z0, float z1, float yb) {
        float sg = xO > 0.f ? 1.f : -1.f;
        float xI = xO - sg * 0.03f;
        float t0 = RY - 0.5f * (z0 < 0.f ? -z0 : z0);
        float t1 = RY - 0.5f * (z1 < 0.f ? -z1 : z1);
        if (sg > 0.f) {
            m.quad(vec3{xO, yb, z1}, vec3{xO, yb, z0}, vec3{xO, t0, z0}, vec3{xO, t1, z1});
            m.quad(vec3{xI, yb, z0}, vec3{xI, yb, z1}, vec3{xI, t1, z1}, vec3{xI, t0, z0});
            m.quad(vec3{xI, t0, z0}, vec3{xO, t0, z0}, vec3{xO, yb, z0}, vec3{xI, yb, z0});
            m.quad(vec3{xI, yb, z1}, vec3{xO, yb, z1}, vec3{xO, t1, z1}, vec3{xI, t1, z1});
        } else {
            m.quad(vec3{xO, yb, z0}, vec3{xO, yb, z1}, vec3{xO, t1, z1}, vec3{xO, t0, z0});
            m.quad(vec3{xI, yb, z1}, vec3{xI, yb, z0}, vec3{xI, t0, z0}, vec3{xI, t1, z1});
            m.quad(vec3{xI, yb, z0}, vec3{xO, yb, z0}, vec3{xO, t0, z0}, vec3{xI, t0, z0});
            m.quad(vec3{xI, t1, z1}, vec3{xO, t1, z1}, vec3{xO, yb, z1}, vec3{xI, yb, z1});
        }
    };

    // Senkrechte Bretter fuer Vorder- und Rueckwand
    auto fwall = [&](float xO, float z0, float z1, float yb, float yt, bool gable) {
        float len = z1 - z0;
        int n = (int)(len / 0.14f + 0.5f);
        if (n < 1) n = 1;
        float base = len / n;
        float z = z0;
        for (int k = 0; k < n; ++k) {
            float rem = z1 - z;
            float w = (k == n - 1) ? rem : base * r.r(0.88f, 1.12f);
            if (k < n - 1) {
                float lim = rem - (n - 1 - k) * base * 0.60f;
                if (w > lim) w = lim;
            }
            float dw = (k == n - 1) ? w : w - 0.0025f;
            if (dw < 0.02f) dw = w;
            m.st = S(woodC(), M_WOOD, r.r(0.80f, 0.88f), 0.f, 0.f);
            if (gable) {
                gslant(xO, z, z + dw, yb);
            } else {
                float sg = xO > 0.f ? 1.f : -1.f;
                m.box(vec3{xO - sg * 0.015f, (yb + yt) * 0.5f, z + dw * 0.5f},
                      vec3{0.015f, (yt - yb) * 0.5f, dw * 0.5f});
            }
            z += w;
        }
    };

    // Seitenwaende
    auto swall = [&](float zc) {
        float x0 = -0.92f, x1 = 0.92f;
        int n = 13;
        float base = (x1 - x0) / n;
        float x = x0;
        for (int k = 0; k < n; ++k) {
            float rem = x1 - x;
            float w = (k == n - 1) ? rem : base * r.r(0.88f, 1.12f);
            if (k < n - 1) {
                float lim = rem - (n - 1 - k) * base * 0.60f;
                if (w > lim) w = lim;
            }
            float dw = (k == n - 1) ? w : w - 0.0025f;
            if (dw < 0.02f) dw = w;
            m.st = S(woodC(), M_WOOD, r.r(0.80f, 0.88f), 0.f, 0.f);
            m.box(vec3{x + dw * 0.5f, (BM + EY) * 0.5f, zc},
                  vec3{dw * 0.5f, (EY - BM) * 0.5f, 0.015f});
            x += w;
        }
    };

    fwall(0.95f, -0.85f, -0.78f, BM, 0.f, true);
    fwall(0.95f, -0.08f, 0.f, BM, 0.f, true);
    fwall(0.95f, 0.f, 0.10f, BM, 0.f, true);
    fwall(0.95f, 0.58f, 0.85f, BM, 0.f, true);
    fwall(0.95f, -0.78f, -0.08f, 1.78f, 0.f, true);
    fwall(0.95f, 0.10f, 0.58f, BM, 1.06f, false);
    fwall(0.95f, 0.10f, 0.58f, 1.50f, 0.f, true);
    fwall(-0.95f, -0.85f, 0.f, BM, 0.f, true);
    fwall(-0.95f, 0.f, 0.85f, BM, 0.f, true);
    swall(0.835f);
    swall(-0.835f);

    // Tuerrahmen
    m.st = S(0x6b5843, M_WOOD, 0.80f, 0.f, 0.f);
    m.box(vec3{0.94f, 0.95f, -0.765f}, vec3{0.03f, 0.83f, 0.015f});
    m.box(vec3{0.94f, 0.95f, -0.095f}, vec3{0.03f, 0.83f, 0.015f});
    m.box(vec3{0.94f, 1.765f, -0.43f}, vec3{0.03f, 0.015f, 0.35f});

    // Tuer aus fuenf senkrechten Brettern
    const int dc[4] = {0x5e7059, 0x61745c, 0x586a53, 0x63765e};
    for (int k = 0; k < 5; ++k) {
        m.st = S(dc[r.i(4)], M_WOOD, r.r(0.76f, 0.84f), 0.f, 0.f);
        m.box(vec3{0.946f, 0.935f, -0.684f + k * 0.127f}, vec3{0.013f, 0.81f, 0.0625f});
    }
    // Quer- und Diagonalstreben
    m.st = S(0x566750, M_WOOD, 0.82f, 0.f, 0.f);
    m.box(vec3{0.966f, 0.30f, -0.43f}, vec3{0.011f, 0.055f, 0.30f});
    m.box(vec3{0.966f, 1.58f, -0.43f}, vec3{0.011f, 0.055f, 0.30f});
    m.X = X0 * mTrans(vec3{0.966f, 0.94f, -0.43f}) * mQuat(qaxis(vec3{1, 0, 0}, 0.4556f));
    m.box(vec3{0.f, 0.f, 0.f}, vec3{0.011f, 0.6125f, 0.040f});
    m.X = X0;

    // Baender
    m.st = S(0x4f5254, M_METAL, 0.55f, 0.f, 0.75f);
    for (int h = 0; h < 2; ++h) {
        float hy = h == 0 ? 0.50f : 1.40f;
        m.box(vec3{0.966f, hy, -0.665f}, vec3{0.011f, 0.022f, 0.08f});
        m.cyl(vec3{0.958f, hy - 0.05f, -0.748f}, vec3{0.958f, hy + 0.05f, -0.748f},
              0.013f, 0.013f, 8, true);
    }

    // Riegel
    m.st = S(0x55585b, M_METAL, 0.50f, 0.f, 0.80f);
    m.box(vec3{0.968f, 1.16f, -0.145f}, vec3{0.010f, 0.016f, 0.095f});
    m.box(vec3{0.970f, 1.16f, -0.22f}, vec3{0.018f, 0.028f, 0.011f});
    m.box(vec3{0.970f, 1.16f, -0.14f}, vec3{0.018f, 0.028f, 0.011f});
    m.box(vec3{0.972f, 1.16f, -0.092f}, vec3{0.012f, 0.034f, 0.016f});
    m.cyl(vec3{0.970f, 1.16f, -0.068f}, vec3{0.992f, 1.16f, -0.068f}, 0.011f, 0.011f, 8, true);

    // Naehte/Nieten
    auto nail = [&](vec3 p, vec3 d, float len) {
        m.st = S(0x55575a, M_METAL, 0.55f, 0.f, 0.70f);
        m.cyl(p, vec3{p.x + d.x * len, p.y + d.y * len, p.z + d.z * len},
              0.0065f, 0.0065f, 5, true);
    };
    for (int k = 0; k < 5; ++k) {
        float zc = -0.684f + k * 0.127f;
        nail(vec3{0.970f, 0.30f, zc}, vec3{1.f, 0.f, 0.f}, 0.012f);
        nail(vec3{0.970f, 1.58f, zc}, vec3{1.f, 0.f, 0.f}, 0.012f);
    }
    nail(vec3{0.970f, 0.42f, -0.685f}, vec3{1.f, 0.f, 0.f}, 0.012f);
    nail(vec3{0.970f, 1.46f, -0.175f}, vec3{1.f, 0.f, 0.f}, 0.012f);
    nail(vec3{0.968f, 1.15f, 0.115f}, vec3{1.f, 0.f, 0.f}, 0.012f);
    nail(vec3{0.968f, 1.15f, 0.565f}, vec3{1.f, 0.f, 0.f}, 0.012f);
    nail(vec3{0.968f, 1.42f, 0.115f}, vec3{1.f, 0.f, 0.f}, 0.012f);
    nail(vec3{0.968f, 1.42f, 0.565f}, vec3{1.f, 0.f, 0.f}, 0.012f);

    // Fenster
    m.st = S(0x9fb7b5, M_PLAIN, 0.46f, 0.f, 0.f);
    m.box(vec3{0.935f, 1.28f, 0.34f}, vec3{0.004f, 0.21f, 0.235f});
    m.st = S(0x6f5d47, M_WOOD, 0.82f, 0.f, 0.f);
    m.box(vec3{0.945f, 1.28f, 0.115f}, vec3{0.028f, 0.235f, 0.015f});
    m.box(vec3{0.945f, 1.28f, 0.565f}, vec3{0.028f, 0.235f, 0.015f});
    m.box(vec3{0.945f, 1.075f, 0.34f}, vec3{0.028f, 0.015f, 0.24f});
    m.box(vec3{0.945f, 1.485f, 0.34f}, vec3{0.028f, 0.015f, 0.24f});
    m.box(vec3{0.948f, 1.28f, 0.34f}, vec3{0.012f, 0.19f, 0.010f});
    m.box(vec3{0.948f, 1.28f, 0.34f}, vec3{0.012f, 0.010f, 0.20f});
    m.box(vec3{0.958f, 1.055f, 0.34f}, vec3{0.045f, 0.018f, 0.27f});

    // Dach mit Schindeln
    for (int s = -1; s <= 1; s += 2) {
        if (s > 0) m.X = X0 * mTrans(vec3{0.f, RY, 0.f}) * mQuat(qaxis(vec3{1, 0, 0}, RA));
        else m.X = X0 * mTrans(vec3{0.f, RY, 0.f}) * mQuat(qaxis(vec3{0, 1, 0}, PI)) *
                   mQuat(qaxis(vec3{1, 0, 0}, RA));
        m.st = S(0x5a4e42, M_WOOD, 0.90f, 0.f, 0.f);
        m.box(vec3{0.f, 0.0225f, RL * 0.5f}, vec3{1.20f, 0.0225f, RL * 0.5f});
        const mat4 slope = m.X;
        for (int row = 0; row < 8; ++row) {
            float zc0 = 0.04f + row * 0.128f + 0.085f;
            int n = 9;
            float base = 2.4f / n;
            float x = -1.20f;
            for (int k = 0; k < n; ++k) {
                float rem = 1.20f - x;
                float w = (k == n - 1) ? rem : base * r.r(0.88f, 1.12f);
                if (k < n - 1) {
                    float lim = rem - (n - 1 - k) * base * 0.60f;
                    if (w > lim) w = lim;
                }
                float dw = (k == n - 1) ? w : w - 0.004f;
                if (dw < 0.02f) dw = w;
                float xc = x + dw * 0.5f;
                float zc = zc0 + r.r(-0.004f, 0.004f);
                float tl = r.r(-0.10f, -0.04f);
                m.st = S(shC(), M_WOOD, 0.90f, 0.f, 0.f);
                m.X = slope * mTrans(vec3{xc, 0.056f, zc}) * mQuat(qaxis(vec3{1, 0, 0}, tl));
                m.box(vec3{0.f, 0.f, 0.f}, vec3{dw * 0.5f, 0.009f, 0.085f});
                x += w;
            }
        }
        m.X = X0;
    }
    // Firstziegel und Traufbretter
    m.st = S(0x4c443c, M_WOOD, 0.90f, 0.f, 0.f);
    m.box(vec3{0.f, 2.357f, 0.f}, vec3{1.20f, 0.034f, 0.082f});
    m.st = S(0x5c4e3f, M_WOOD, 0.86f, 0.f, 0.f);
    m.box(vec3{0.f, 1.833f, 0.988f}, vec3{1.20f, 0.032f, 0.012f});
    m.box(vec3{0.f, 1.833f, -0.988f}, vec3{1.20f, 0.032f, 0.012f});

    // Stuetzen unter dem Vordachueberstand
    m.st = S(0x6b5843, M_WOOD, 0.82f, 0.f, 0.f);
    for (int s = -1; s <= 1; s += 2) {
        m.X = X0 * mTrans(vec3{1.05f, 1.81f, s * 0.72f}) * mQuat(qaxis(vec3{0, 0, 1}, -0.62f));
        m.box(vec3{0.f, 0.f, 0.f}, vec3{0.024f, 0.165f, 0.038f});
        m.X = X0;
    }

    // Angelehnte Harke
    m.st = S(0x4f5254, M_METAL, 0.52f, 0.f, 0.70f);
    m.cyl(vec3{0.21f, 0.045f, 0.972f}, vec3{0.63f, 0.045f, 0.972f}, 0.016f, 0.016f, 10, true);
    for (int i = 0; i < 9; ++i) {
        float x = 0.22f + i * 0.05f;
        m.cyl(vec3{x, 0.055f, 0.972f}, vec3{x, 0.0f, 0.972f}, 0.0045f, 0.0045f, 5, false);
    }
    m.st = S(0x987a52, M_WOOD, 0.72f, 0.f, 0.f);
    m.cyl(vec3{0.42f, 0.045f, 0.972f}, vec3{0.42f, 1.60f, 0.866f}, 0.016f, 0.016f, 10, true);
    m.st = S(0x4f5254, M_METAL, 0.52f, 0.f, 0.70f);
    m.cyl(vec3{0.42f, 0.055f, 0.971f}, vec3{0.42f, 0.16f, 0.964f}, 0.021f, 0.021f, 10, true);

    // Angelehnte Schaufel
    m.st = S(0x8f6d46, M_WOOD, 0.72f, 0.f, 0.f);
    m.cyl(vec3{0.78f, 0.26f, 0.958f}, vec3{0.78f, 1.50f, 0.866f}, 0.016f, 0.016f, 10, true);
    m.cyl(vec3{0.735f, 1.505f, 0.868f}, vec3{0.825f, 1.505f, 0.868f}, 0.015f, 0.015f, 10, true);
    m.st = S(0x5b5e62, M_METAL, 0.50f, 0.f, 0.75f);
    m.cyl(vec3{0.78f, 0.21f, 0.9617f}, vec3{0.78f, 0.36f, 0.9506f}, 0.025f, 0.019f, 10, true);
    m.st = S(0x595c60, M_METAL, 0.52f, 0.f, 0.70f);
    for (int s = -1; s <= 1; s += 2) {
        m.X = X0 * mTrans(vec3{0.78f, 0.1325f, 0.965f}) * mQuat(qaxis(vec3{1, 0, 0}, -0.074f)) *
              mTrans(vec3{s * 0.0551f, 0.f, 0.0066f}) * mQuat(qaxis(vec3{0, 1, 0}, -s * 0.12f));
        m.box(vec3{0.f, 0.f, 0.f}, vec3{0.056f, 0.132f, 0.010f});
        m.X = X0;
    }

    // Giesskanne auf der Trittstufe
    m.st = S(0x7f9296, M_METAL, 0.50f, 0.f, 0.55f);
    m.cyl(vec3{1.085f, 0.09f, 0.70f}, vec3{1.085f, 0.30f, 0.70f}, 0.075f, 0.086f, 16, true);
    m.cyl(vec3{1.085f, 0.09f, 0.70f}, vec3{1.085f, 0.108f, 0.70f}, 0.080f, 0.080f, 16, true);
    m.cyl(vec3{1.085f, 0.27f, 0.70f}, vec3{1.085f, 0.30f, 0.70f}, 0.089f, 0.090f, 16, true);
    m.st = S(0x6d8084, M_METAL, 0.50f, 0.f, 0.55f);
    m.cyl(vec3{1.085f, 0.30f, 0.70f}, vec3{1.085f, 0.308f, 0.70f}, 0.030f, 0.030f, 10, true);
    m.cyl(vec3{1.085f, 0.145f, 0.63f}, vec3{1.125f, 0.33f, 0.54f}, 0.024f, 0.013f, 10, false);
    m.cyl(vec3{1.125f, 0.33f, 0.54f}, vec3{1.131f, 0.358f, 0.526f}, 0.012f, 0.038f, 12, true);
    std::vector<vec3> h1 = {
        vec3{1.085f, 0.285f, 0.775f}, vec3{1.085f, 0.385f, 0.765f},
        vec3{1.085f, 0.435f, 0.715f}, vec3{1.085f, 0.415f, 0.655f},
        vec3{1.085f, 0.290f, 0.625f}
    };
    std::vector<vec3> h2 = {
        vec3{1.085f, 0.275f, 0.775f}, vec3{1.085f, 0.27f, 0.835f},
        vec3{1.085f, 0.175f, 0.84f}, vec3{1.085f, 0.13f, 0.775f}
    };
    m.st = S(0x73868a, M_METAL, 0.50f, 0.f, 0.50f);
    m.tube(h1, 0.012f, 6);
    m.tube(h2, 0.011f, 6);

    m.X = X0;
}
static void dsFieldWall(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsFieldWall>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    m.X = X0;
    Rng r(seed);

    const float halfLen = 1.487f;
    const float yb[6] = {0.0f, 0.165f, 0.325f, 0.475f, 0.600f, 0.700f};
    const int counts[5] = {9, 10, 11, 11, 12};
    std::vector<float> seams[5];

    const int rockCols[14] = {
        0x7C7A72, 0x6E6E69, 0x8A857B, 0x767369, 0x8D887F, 0x686963, 0x80796E,
        0x716D64, 0x928C80, 0x60615D, 0x897F71, 0x747770, 0x7A7468, 0x6A6A63
    };
    const int capCols[6] = {0x77756E, 0x858176, 0x6C6C67, 0x807B70, 0x8B867C, 0x727068};
    const int mossCols[6] = {0x45602B, 0x526E31, 0x3B5426, 0x5C7437, 0x4A6530, 0x60783B};

    int ballsLeft = 5;
    for (int c = 0; c < 5; ++c) {
        const int n = counts[c];
        std::vector<float> w(n);
        float sum = 0.f;
        for (int i = 0; i < n; ++i) {
            w[i] = r.r(0.80f, 1.28f);
            sum += w[i];
        }
        float zc = -halfLen;
        for (int i = 0; i < n; ++i) {
            const float len = 2.f * halfLen * w[i] / sum;
            const float z0 = zc;
            const float z1 = zc + len;
            zc = z1;
            if (i < n - 1) seams[c].push_back(z1);

            const float cz = (z0 + z1) * 0.5f;
            float hz = (z1 - z0) * 0.5f + 0.004f;
            const float bot = (c == 0) ? 0.f : yb[c] - r.r(0.008f, 0.016f);
            const float top = (c == 4) ? yb[5] + r.r(-0.002f, 0.006f) : yb[c + 1] + r.r(-0.002f, 0.011f);
            const float hy = (top - bot) * 0.5f;
            const float cy = (top + bot) * 0.5f;
            const float hx = r.r(0.192f, 0.210f);
            const float cx = r.r(-0.003f, 0.003f);
            const float yaw = r.r(-0.022f, 0.022f);

            const bool roundStone = (c < 4 && ballsLeft > 0 && r.chance(0.18f));
            m.st = S(rockCols[r.i(14)], M_ROCK, r.r(0.78f, 0.96f));
            m.X = X0 * mTrans(vec3{cx, cy, cz}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, yaw));
            if (roundStone) {
                --ballsLeft;
                hz += 0.002f;
                const float hyb = hy + (c > 0 ? 0.003f : 0.f);
                m.ball(vec3{0.f, 0.f, 0.f}, vec3{hx, hyb, hz}, 8, 5);
            } else {
                const float bev = std::min(r.r(0.026f, 0.054f), 0.44f * std::min(hy, hz));
                m.roundBox(vec3{0.f, 0.f, 0.f}, vec3{hx, hy, hz}, bev);
            }
            m.X = X0;
        }
    }

    const int capN = 9;
    std::vector<float> cw(capN);
    float csum = 0.f;
    for (int i = 0; i < capN; ++i) {
        cw[i] = r.r(0.82f, 1.22f);
        csum += cw[i];
    }
    std::vector<float> capTops;
    std::vector<float> capSeams;
    capTops.reserve(capN);
    capSeams.reserve(capN - 1);
    float czc = -1.485f;
    for (int i = 0; i < capN; ++i) {
        const float len = 2.f * 1.485f * cw[i] / csum;
        const float z0 = czc;
        const float z1 = czc + len;
        czc = z1;
        if (i < capN - 1) capSeams.push_back(z1);

        const float cz = (z0 + z1) * 0.5f;
        const float hz = (z1 - z0) * 0.5f + 0.004f;
        const float bot = r.r(0.678f, 0.686f);
        const float top = std::min(bot + r.r(0.146f, 0.160f), 0.845f);
        const float hy = (top - bot) * 0.5f;
        const float cy = (top + bot) * 0.5f;
        const float hx = r.r(0.209f, 0.217f);
        const float cx = r.r(-0.0015f, 0.0015f);
        const float yaw = r.r(-0.014f, 0.014f);
        const float bev = std::min(r.r(0.022f, 0.036f), 0.40f * std::min(hy, hz));

        m.st = S(capCols[r.i(6)], M_ROCK, r.r(0.74f, 0.90f));
        m.X = X0 * mTrans(vec3{cx, cy, cz}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, yaw));
        m.roundBox(vec3{0.f, 0.f, 0.f}, vec3{hx, hy, hz}, bev);
        m.X = X0;
        capTops.push_back(top);
    }

    int mossLeft = 50;
    auto moss = [&](vec3 p, vec3 s) {
        if (mossLeft <= 0) return;
        --mossLeft;
        m.st = S(mossCols[r.i(6)], M_PLAIN, r.r(0.88f, 0.98f));
        m.X = X0;
        m.ball(p, s, 6, 3);
    };

    int topMoss = 12;
    for (int j = 0; j + 1 < (int)capTops.size() && topMoss > 0 && mossLeft > 0; ++j) {
        if (!r.chance(0.68f)) continue;
        const float zs = capSeams[j];
        const float tmin = std::min(capTops[j], capTops[j + 1]);
        const int nb = 2 + r.i(2);
        for (int k = 0; k < nb && topMoss > 0 && mossLeft > 0; ++k) {
            const float hx = r.r(0.026f, 0.050f);
            const float hy = r.r(0.011f, 0.019f);
            const float hz = r.r(0.016f, 0.032f);
            float cx = r.r(-0.160f, 0.160f);
            cx = clampf(cx, -0.221f + hx, 0.221f - hx);
            float cy = tmin - 0.002f + r.r(-0.006f, 0.002f);
            cy = std::min(cy, 0.848f - hy);
            float cz = zs + r.r(-0.018f, 0.018f);
            cz = clampf(cz, -1.495f + hz, 1.495f - hz);
            moss(vec3{cx, cy, cz}, vec3{hx, hy, hz});
            --topMoss;
        }
    }

    int seamMoss = 12;
    for (int c = 1; c < 5 && seamMoss > 0 && mossLeft > 0; ++c) {
        for (float zs : seams[c]) {
            if (seamMoss <= 0 || mossLeft <= 0) break;
            if (!r.chance(0.30f)) continue;
            const float side = r.chance(0.5f) ? 1.f : -1.f;
            const float hx = r.r(0.018f, 0.026f);
            const float hy = r.r(0.016f, 0.029f);
            const float hz = r.r(0.026f, 0.055f);
            const float cx = side * r.r(0.184f, 0.193f);
            float cy = yb[c] + r.r(-0.020f, 0.010f);
            cy = clampf(cy, hy, 0.696f - hy);
            const float cz = zs + r.r(-0.028f, 0.028f);
            moss(vec3{cx, cy, cz}, vec3{hx, hy, hz});
            --seamMoss;
        }
    }
    for (float zs : seams[4]) {
        if (seamMoss <= 0 || mossLeft <= 0) break;
        if (!r.chance(0.34f)) continue;
        const float side = r.chance(0.5f) ? 1.f : -1.f;
        const float hx = r.r(0.018f, 0.026f);
        const float hy = r.r(0.015f, 0.026f);
        const float hz = r.r(0.028f, 0.058f);
        const float cx = side * r.r(0.184f, 0.193f);
        float cy = r.r(0.675f, 0.690f);
        cy = clampf(cy, hy, 0.848f - hy);
        const float cz = zs + r.r(-0.025f, 0.025f);
        moss(vec3{cx, cy, cz}, vec3{hx, hy, hz});
        --seamMoss;
    }

    for (int c = 0; c < 5 && mossLeft > 0; ++c) {
        const int cnt = 4 + r.i(3);
        for (int k = 0; k < cnt && mossLeft > 0; ++k) {
            if (seams[c].empty()) break;
            const float zs = seams[c][r.i((int)seams[c].size())];
            const float side = r.chance(0.5f) ? 1.f : -1.f;
            const float hx = r.r(0.018f, 0.026f);
            const float hy = r.r(0.017f, 0.031f);
            const float hz = r.r(0.018f, 0.040f);
            const float cx = side * r.r(0.184f, 0.193f);
            const float lo = (c == 0) ? hy : yb[c] + 0.006f + hy * 0.55f;
            const float hi = yb[c + 1] - 0.006f - hy * 0.55f;
            const float cy = clampf(r.r(yb[c], yb[c + 1]) + r.r(-0.020f, 0.020f), lo, std::max(lo, hi));
            const float cz = zs + r.r(-0.018f, 0.018f);
            moss(vec3{cx, cy, cz}, vec3{hx, hy, hz});
        }
    }

    int chinkLeft = 6;
    for (int t = 0; t < 24 && chinkLeft > 0; ++t) {
        const int c = r.i(4);
        if (seams[c].empty()) continue;
        const float zs = seams[c][r.i((int)seams[c].size())];
        const float side = r.chance(0.5f) ? 1.f : -1.f;
        const float hx = r.r(0.017f, 0.029f);
        const float hy = r.r(0.020f, 0.036f);
        const float hz = r.r(0.022f, 0.042f);
        const float lo = yb[c] + hy + 0.004f;
        const float hi = yb[c + 1] - hy - 0.004f;
        if (hi <= lo) continue;
        const float cx = side * r.r(0.181f, 0.190f);
        const float cy = r.r(lo, hi);
        const float cz = zs + r.r(-0.014f, 0.014f);
        const float yaw = r.r(-0.04f, 0.04f);
        const float bev = std::min(hx, std::min(hy, hz)) * 0.38f;
        m.st = S(rockCols[r.i(14)], M_ROCK, r.r(0.80f, 0.96f));
        m.X = X0 * mTrans(vec3{cx, cy, cz}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, yaw));
        m.roundBox(vec3{0.f, 0.f, 0.f}, vec3{hx, hy, hz}, bev);
        m.X = X0;
        --chinkLeft;
    }

    m.X = X0;
}
static void dsJetty(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsJetty>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);
    const float wy = 1.50f;

    const int NP = 14;
    const float xb = -2.99f, xe = 2.99f, gap = 0.018f;
    const float pl = ((xe - xb) - (NP - 1) * gap) / NP;
    const float ph = 0.025f;
    const int pal[6] = {0x8c7256, 0x7d654b, 0x947a5f, 0x6f5942, 0x856d54, 0x9a8268};
    for (int i = 0; i < NP; ++i) {
        float cx = xb + pl * 0.5f + i * (pl + gap);
        float top = 0.6f + r.r(-0.004f, 0.004f);
        float hz = r.r(0.766f, 0.786f);
        float cz = r.r(-0.008f, 0.008f);
        float yaw = r.r(-0.004f, 0.004f);
        int col = pal[r.i(6)];
        if (r.chance(0.16f)) col = 0x56493a;
        m.st = S(col, M_WOOD, r.r(0.78f, 0.92f));
        m.X = X0 * mTrans(vec3{cx, top - ph, cz}) * mQuat(qaxis(vec3{0, 1, 0}, yaw));
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{pl * 0.5f, ph, hz}, 0.009f);
        for (int k = 0; k < 2; ++k) {
            m.st = S(r.chance(0.35f) ? 0x6a4e39 : 0x453e39, M_METAL, 0.7f, 0.0f, 0.5f);
            float nz = (k == 0 ? -0.62f : 0.62f) + r.r(-0.02f, 0.02f);
            m.box(vec3{r.r(-0.09f, 0.09f), ph + 0.001f, nz}, vec3{0.013f, 0.004f, 0.013f});
        }
    }

    m.X = X0;
    m.st = S(0x514334, M_WOOD, 0.9f);
    m.box(vec3{0.0f, 0.476f, -0.62f}, vec3{2.93f, 0.08f, 0.065f});
    m.st = S(0x4a3d2f, M_WOOD, 0.9f);
    m.box(vec3{0.0f, 0.476f, 0.0f}, vec3{2.93f, 0.08f, 0.06f});
    m.box(vec3{0.0f, 0.476f, 0.62f}, vec3{2.93f, 0.08f, 0.065f});

    m.st = S(0x44382c, M_WOOD, 0.9f);
    const float jx[7] = {-2.86f, -1.90f, -0.95f, 0.0f, 0.95f, 1.90f, 2.86f};
    for (int i = 0; i < 7; ++i) {
        m.X = X0 * mTrans(vec3{jx[i], 0.346f, 0.0f}) * mQuat(qaxis(vec3{0, 1, 0}, r.r(-0.01f, 0.01f)));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.045f, 0.05f, 0.77f});
    }

    const float postX[4] = {-2.86f, -0.95f, 0.95f, 2.86f};
    const float sideZ[2] = {-0.69f, 0.69f};
    m.st = S(0x4c3f30, M_WOOD, 0.88f);
    for (int s = 0; s < 2; ++s) {
        for (int i = 0; i < 3; ++i) {
            bool fl = (i == 1);
            vec3 A = vec3{postX[i] + 0.02f, fl ? 0.35f : 0.20f, sideZ[s]};
            vec3 B = vec3{postX[i + 1] - 0.02f, fl ? 0.20f : 0.35f, sideZ[s]};
            vec3 vd = B - A;
            vec3 mid = (A + B) * 0.5f;
            float L = len(vd);
            m.X = X0 * mTrans(mid) * mQuat(qaxis(vec3{0, 0, 1}, std::atan2(vd.y, vd.x)));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{L * 0.5f + 0.02f, 0.034f, 0.034f});
        }
    }

    float plx[8], plz[8], ptop[8], whx[8], whz[8];
    for (int s = 0; s < 2; ++s) {
        for (int i = 0; i < 4; ++i) {
            int k = s * 4 + i;
            float x = postX[i], z = sideZ[s];
            vec3 d = r.dir();
            float lx = d.x * 0.013f, lz = d.z * 0.012f;
            float top = r.r(1.84f, 1.94f);
            plx[k] = lx; plz[k] = lz; ptop[k] = top;
            m.st = S(r.chance(0.3f) ? 0x62503b : 0x584634, M_WOOD, r.r(0.82f, 0.93f));
            m.X = X0;
            m.cyl(vec3{x, 0.0f, z}, vec3{x + lx, top, z + lz}, 0.092f, 0.078f, 10, true);
            float f1 = 0.61f / top;
            m.st = S(r.chance(0.5f) ? 0x4b4037 : 0x574a3d, M_METAL, 0.68f, 0.0f, 0.45f);
            m.cyl(vec3{x + lx * f1, 0.588f, z + lz * f1}, vec3{x + lx * f1, 0.652f, z + lz * f1}, 0.104f, 0.104f, 10, true);
            float f2 = wy / top;
            float wx = x + lx * f2, wz = z + lz * f2;
            whx[k] = wx; whz[k] = wz;
            m.st = S(0xb39a6b, M_CLOTH, 0.92f);
            m.cyl(vec3{wx, wy - 0.032f, wz}, vec3{wx, wy + 0.032f, wz}, 0.094f, 0.094f, 8, false);
        }
    }

    for (int s = 0; s < 2; ++s) {
        for (int i = 0; i < 3; ++i) {
            int a = s * 4 + i, b = a + 1;
            float sag = r.r(0.11f, 0.16f);
            m.st = S(r.chance(0.5f) ? 0xb39a6b : 0xa88f60, M_CLOTH, 0.93f);
            std::vector<vec3> pts;
            for (int j = 0; j < 6; ++j) {
                float t = j / 5.0f;
                float y = wy - sag * 4.0f * t * (1.0f - t);
                if (j > 0 && j < 5) y += r.r(-0.004f, 0.004f);
                pts.push_back(vec3{whx[a] + (whx[b] - whx[a]) * t, y, whz[a] + (whz[b] - whz[a]) * t});
            }
            m.X = X0;
            m.tube(pts, 0.021f, 6);
        }
    }

    const float rx = 2.59f, ry = 1.17f, rz = 0.565f, RR = 0.27f;
    m.X = X0;
    std::vector<vec3> ring;
    for (int j = 0; j <= 18; ++j) {
        float a = j * TAU / 18.0f;
        ring.push_back(vec3{rx + RR * std::cos(a), ry + RR * std::sin(a), rz});
    }
    m.st = S(0xe23b2a, M_RUBBER, 0.62f);
    m.tube(ring, 0.048f, 8);
    m.st = S(0xf0ece0, M_PLAIN, 0.55f);
    for (int q = 0; q < 4; ++q) {
        float a0 = 0.42f + q * (PI * 0.5f) - 0.25f;
        std::vector<vec3> band;
        for (int j = 0; j < 4; ++j) {
            float a = a0 + j * 0.17f;
            band.push_back(vec3{rx + RR * std::cos(a), ry + RR * std::sin(a), rz});
        }
        m.tube(band, 0.052f, 8);
    }
    m.st = S(0x4c4035, M_METAL, 0.68f, 0.0f, 0.45f);
    m.box(vec3{2.86f, 1.625f, 0.616f}, vec3{0.032f, 0.045f, 0.014f});
    m.st = S(0xb39a6b, M_CLOTH, 0.92f);
    std::vector<vec3> hr = {vec3{2.59f, 1.46f, 0.565f}, vec3{2.65f, 1.52f, 0.577f}, vec3{2.72f, 1.57f, 0.592f}, vec3{2.79f, 1.605f, 0.607f}, vec3{2.845f, 1.625f, 0.618f}};
    m.tube(hr, 0.017f, 6);

    float lt0 = ptop[0];
    float larmX = -2.86f + plx[0] * (1.72f / lt0);
    m.st = S(0x5b4835, M_WOOD, 0.82f);
    m.X = X0 * mTrans(vec3{larmX, 1.72f, -0.43f}) * mQuat(qaxis(vec3{0, 1, 0}, 0.02f));
    m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.030f, 0.032f, 0.26f}, 0.008f);
    float lbx = -2.86f + plx[0] * (1.36f / lt0);
    float lbz = -0.69f + plz[0] * (1.36f / lt0);
    m.st = S(0x3d3833, M_METAL, 0.6f, 0.0f, 0.55f);
    m.X = X0;
    m.cyl(vec3{lbx, 1.36f, lbz}, vec3{larmX, 1.692f, -0.285f}, 0.016f, 0.016f, 6, true);

    const float hx = larmX, hz = -0.26f;
    m.st = S(0x39342f, M_METAL, 0.58f, 0.0f, 0.6f);
    m.cyl(vec3{hx, 1.694f, hz}, vec3{hx, 1.636f, hz}, 0.009f, 0.009f, 6, true);
    m.cyl(vec3{hx, 1.640f, hz}, vec3{hx, 1.555f, hz}, 0.022f, 0.114f, 12, true);
    m.st = S(0xffd98a, M_PLAIN, 0.12f, 1.0f);
    m.cyl(vec3{hx, 1.556f, hz}, vec3{hx, 1.325f, hz}, 0.088f, 0.083f, 12, true);
    m.st = S(0x38322d, M_METAL, 0.58f, 0.0f, 0.55f);
    m.cyl(vec3{hx, 1.327f, hz}, vec3{hx, 1.283f, hz}, 0.108f, 0.096f, 12, true);
    m.cyl(vec3{hx, 1.285f, hz}, vec3{hx, 1.245f, hz}, 0.036f, 0.022f, 8, true);
    m.cyl(vec3{hx, 1.526f, hz}, vec3{hx, 1.539f, hz}, 0.094f, 0.094f, 12, false);
    m.cyl(vec3{hx, 1.373f, hz}, vec3{hx, 1.386f, hz}, 0.094f, 0.094f, 12, false);
    for (int j = 0; j < 4; ++j) {
        float a = j * PI * 0.5f;
        m.box(vec3{hx + 0.093f * std::cos(a), 1.438f, hz + 0.093f * std::sin(a)}, vec3{0.008f, 0.122f, 0.008f});
    }

    const float qx[4] = {-2.86f, 2.86f, -0.95f, 0.95f};
    const float qz[4] = {-0.69f, 0.69f, 0.69f, -0.69f};
    const float ox[4] = {0.13f, -0.13f, 0.12f, 0.10f};
    const float oz[4] = {0.10f, -0.11f, -0.12f, 0.12f};
    for (int i = 0; i < 4; ++i) {
        float hxr = r.r(0.11f, 0.145f), hyr = r.r(0.06f, 0.085f), hzr = r.r(0.085f, 0.115f);
        m.st = S(r.chance(0.5f) ? 0x52544c : 0x474a44, M_ROCK, r.r(0.78f, 0.88f));
        m.X = X0 * mTrans(vec3{qx[i] + ox[i], hyr, qz[i] + oz[i]}) * mQuat(qaxis(vec3{0, 1, 0}, r.r(0.0f, TAU)));
        m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{hxr, hyr, hzr}, 8, 5);
    }

    m.st = S(0x3e3832, M_METAL, 0.56f, 0.0f, 0.65f);
    m.X = X0 * mTrans(vec3{2.25f, 0.602f, -0.30f}) * mQuat(qaxis(vec3{0, 1, 0}, 0.35f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.15f, 0.013f, 0.055f});
    m.cyl(vec3{-0.075f, 0.01f, 0.0f}, vec3{-0.075f, 0.095f, 0.0f}, 0.031f, 0.026f, 8, true);
    m.cyl(vec3{0.075f, 0.01f, 0.0f}, vec3{0.075f, 0.095f, 0.0f}, 0.031f, 0.026f, 8, true);
    m.cyl(vec3{-0.165f, 0.085f, 0.0f}, vec3{0.165f, 0.085f, 0.0f}, 0.026f, 0.024f, 8, true);

    m.X = X0;
}
static void dsFallenTree(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsFallenTree>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;
    const mat4 XB = X0 * mTrans(vec3{-0.25f, 0.0f, 0.0f});

    const vec3 P[8] = {
        vec3{-2.00f, 0.284f, 0.000f},
        vec3{-1.30f, 0.291f, -0.016f},
        vec3{-0.50f, 0.288f, 0.022f},
        vec3{0.30f, 0.276f, 0.006f},
        vec3{1.05f, 0.256f, -0.024f},
        vec3{1.78f, 0.214f, -0.012f},
        vec3{2.30f, 0.168f, 0.014f},
        vec3{2.44f, 0.138f, 0.018f}
    };
    const float R[8] = {0.280f, 0.280f, 0.279f, 0.270f, 0.250f, 0.214f, 0.166f, 0.102f};

    auto at = [&](float x, float &rad) -> vec3 {
        for (int i = 0; i < 7; ++i) {
            if (x <= P[i + 1].x || i == 6) {
                float t = clampf((x - P[i].x) / (P[i + 1].x - P[i].x), 0.f, 1.f);
                rad = lerp(R[i], R[i + 1], t);
                return lerp(P[i], P[i + 1], t);
            }
        }
        rad = R[7];
        return P[7];
    };

    const int BC[6] = {0x493728, 0x56422f, 0x604b36, 0x4f3d2c, 0x6a543c, 0x423224};

    m.X = XB;
    for (int i = 0; i < 7; ++i) {
        m.st = S(0x544232 + r.i(3) * 0x070503, M_WOOD, r.r(0.86f, 0.95f));
        m.cyl(P[i], P[i + 1], R[i], R[i + 1], 12, true);
    }

    for (int k = 0; k < 7; ++k) {
        float xa = r.r(-1.80f, 1.30f);
        float xb = xa + r.r(0.40f, 0.95f);
        if (xb > 2.36f) xb = 2.36f;
        float a0 = r.r(-1.35f, 1.35f);
        std::vector<vec3> pts;
        for (int j = 0; j < 4; ++j) {
            float x = lerp(xa, xb, j / 3.f);
            float rad;
            vec3 c = at(x, rad);
            float a = a0 + 0.10f * sinf(j * 1.9f + k * 1.3f);
            vec3 d = vec3{0.f, cosf(a), sinf(a)};
            pts.push_back(c + d * (rad * (0.945f + 0.015f * ((k + j) % 2))));
        }
        m.st = S(BC[r.i(6)], M_WOOD, r.r(0.84f, 0.96f));
        m.tube(pts, r.r(0.020f, 0.034f), 5);
    }

    for (int k = 0; k < 6; ++k) {
        float a = r.r(0.f, TAU);
        float rr = r.r(0.012f, 0.060f);
        vec3 s = vec3{2.36f + r.r(-0.03f, 0.03f), 0.140f + cosf(a) * rr * 0.4f, 0.018f + sinf(a) * rr * 0.4f};
        vec3 e = vec3{2.50f, 0.140f + cosf(a) * rr * 1.8f, 0.018f + sinf(a) * rr * 1.8f};
        m.st = S(k % 2 ? 0x9a8058 : 0x8a7250, M_WOOD, r.r(0.78f, 0.86f));
        m.cyl(s, e, r.r(0.022f, 0.036f), 0.006f, 5, true);
    }

    for (int k = 0; k < 3; ++k) {
        float x = k == 0 ? -1.45f : (k == 1 ? -0.15f : 1.22f);
        float a = k == 0 ? 0.65f : (k == 1 ? -0.45f : 0.35f);
        float rad;
        vec3 c = at(x, rad);
        vec3 d = vec3{0.f, cosf(a), sinf(a)};
        m.X = XB * mTrans(c + d * (rad + 0.006f)) * mQuat(qaxis(vec3{1,0,0}, a));
        m.st = S(k % 2 ? 0x3e2f21 : 0x4a3828, M_WOOD, r.r(0.91f, 0.96f));
        m.ball(vec3{0,0,0}, vec3{r.r(0.14f, 0.22f), 0.034f, r.r(0.06f, 0.10f)}, 6, 4);
    }
    m.X = XB;

    m.st = S(0x4c3a2a, M_WOOD, 0.92f);
    m.cyl(vec3{-1.99f, 0.56f, 0.0f}, vec3{-1.87f, 0.56f, 0.0f}, 0.50f, 0.56f, 12, true);

    const float RA[8] = {-2.52f, -1.88f, -1.18f, -0.48f, 0.18f, 0.82f, 1.62f, 2.38f};
    for (int k = 0; k < 8; ++k) {
        float a = RA[k] + r.r(-0.10f, 0.10f);
        float L = k % 3 == 0 ? r.r(0.56f, 0.66f) : r.r(0.62f, 0.74f);
        vec3 d = vec3{0.f, cosf(a), sinf(a)};
        vec3 s = vec3{-1.93f + r.r(-0.02f, 0.02f), 0.56f + d.y * 0.22f, d.z * 0.22f};
        vec3 e = vec3{-1.92f + r.r(-0.03f, 0.02f), 0.56f + d.y * L, d.z * L};
        m.st = S(0x4a3829 + r.i(3) * 0x060504, M_WOOD, r.r(0.86f, 0.96f));
        m.cyl(s, e, r.r(0.075f, 0.112f), r.r(0.020f, 0.042f), 7, true);
        if (k == 1 || k == 5) {
            vec3 dir = norm(e - s);
            for (int j = 0; j < 2; ++j) {
                float a2 = a + (j ? -0.12f : 0.12f);
                vec3 off = vec3{0.f, cosf(a2), sinf(a2)} * 0.025f;
                m.st = S(0x9c8258, M_WOOD, 0.80f);
                m.cyl(e - dir * 0.07f + off * 0.3f, e + off + dir * r.r(0.05f, 0.10f), 0.018f, 0.005f, 5, true);
            }
        }
    }

    for (int k = 0; k < 3; ++k) {
        float a = k == 0 ? 1.92f : (k == 1 ? -1.78f : 0.92f);
        float rr = k == 2 ? 0.45f : 0.40f;
        vec3 d = vec3{0.f, cosf(a), sinf(a)};
        vec3 s = vec3{-1.89f, 0.56f + d.y * rr, d.z * rr};
        vec3 e = vec3{-1.74f + r.r(-0.02f, 0.0f), 0.56f + d.y * (rr + 0.07f) + r.r(-0.02f, 0.02f), d.z * (rr + 0.07f)};
        m.st = S(0x4d3a2a, M_WOOD, 0.90f);
        m.cyl(s, e, r.r(0.055f, 0.075f), r.r(0.022f, 0.035f), 7, true);
        vec3 dir = norm(e - s);
        m.st = S(0x9d8259, M_WOOD, 0.80f);
        m.cyl(e - dir * 0.05f, e + dir * r.r(0.04f, 0.07f) + d * 0.012f, 0.016f, 0.005f, 5, true);
    }

    for (int k = 0; k < 4; ++k) {
        float a0 = r.r(-2.25f, 2.25f);
        std::vector<vec3> pts;
        for (int j = 0; j < 3; ++j) {
            float rr = 0.16f + 0.16f * j + r.r(-0.02f, 0.02f);
            float a = a0 + r.r(-0.12f, 0.12f);
            pts.push_back(vec3{r.r(-1.876f, -1.866f), 0.56f + cosf(a) * rr, sinf(a) * rr});
        }
        m.st = S(BC[(k * 2 + 1) % 6], M_WOOD, r.r(0.84f, 0.94f));
        m.tube(pts, r.r(0.024f, 0.036f), 5);
    }

    const vec3 EC[6] = {
        vec3{-1.86f, 0.44f, 0.22f},
        vec3{-1.85f, 0.72f, -0.26f},
        vec3{-1.86f, 0.94f, 0.16f},
        vec3{-1.85f, 0.13f, -0.22f},
        vec3{-1.84f, 0.30f, 0.36f},
        vec3{-1.86f, 1.02f, -0.10f}
    };
    for (int k = 0; k < 6; ++k) {
        m.st = S(k % 3 == 0 ? 0x33251a : 0x3c2d1f, M_ROCK, r.r(0.90f, 0.98f));
        m.ball(EC[k], vec3{r.r(0.055f, 0.08f), r.r(0.07f, 0.11f), r.r(0.08f, 0.13f)}, 6, 4);
    }
    const vec3 ES[3] = {
        vec3{-1.845f, 0.86f, 0.26f},
        vec3{-1.84f, 0.21f, 0.15f},
        vec3{-1.74f, 0.045f, 0.10f}
    };
    for (int k = 0; k < 3; ++k) {
        m.st = S(k == 1 ? 0x443324 : 0x37291c, M_ROCK, r.r(0.92f, 0.98f));
        m.ball(ES[k], vec3{r.r(0.04f, 0.055f), k == 2 ? 0.050f : r.r(0.045f, 0.065f), r.r(0.05f, 0.075f)}, 6, 4);
    }

    const float MP[5][5] = {
        {-1.55f, 0.10f, 0.30f, 0.055f, 0.17f},
        {-0.90f, -0.45f, 0.27f, 0.050f, 0.16f},
        {-0.25f, 0.40f, 0.32f, 0.058f, 0.18f},
        {0.55f, 0.12f, 0.30f, 0.052f, 0.18f},
        {1.35f, -0.25f, 0.28f, 0.050f, 0.16f}
    };
    for (int k = 0; k < 5; ++k) {
        float rad;
        vec3 c = at(MP[k][0], rad);
        float a = MP[k][1];
        vec3 d = vec3{0.f, cosf(a), sinf(a)};
        m.X = XB * mTrans(c + d * (rad + 0.008f)) * mQuat(qaxis(vec3{1,0,0}, a));
        m.st = S(0x222b17 + (k % 3) * 0x040803, M_CLOTH, r.r(0.90f, 0.97f));
        m.ball(vec3{0,0,0}, vec3{MP[k][2], MP[k][3], MP[k][4]}, 8, 4);
    }
    const float MT[3][3] = {
        {-1.22f, 0.22f, 0.12f},
        {0.38f, -0.36f, 0.11f},
        {1.18f, 0.42f, 0.10f}
    };
    for (int k = 0; k < 3; ++k) {
        float rad;
        vec3 c = at(MT[k][0], rad);
        float a = MT[k][1];
        vec3 d = vec3{0.f, cosf(a), sinf(a)};
        float sc = MT[k][2];
        m.X = XB * mTrans(c + d * (rad + 0.020f)) * mQuat(qaxis(vec3{1,0,0}, a));
        m.st = S(k == 1 ? 0x2c3520 : 0x28311c, M_CLOTH, r.r(0.91f, 0.96f));
        m.ball(vec3{0,0,0}, vec3{sc * 1.2f, 0.040f, sc * 0.85f}, 6, 4);
    }
    m.X = XB;

    m.st = S(0x232c18, M_CLOTH, 0.94f);
    m.ball(vec3{-1.83f, 0.97f, 0.10f}, vec3{0.07f, 0.10f, 0.13f}, 7, 4);
    m.st = S(0x27301b, M_CLOTH, 0.93f);
    m.ball(vec3{-1.84f, 0.26f, -0.28f}, vec3{0.06f, 0.085f, 0.11f}, 7, 4);
    m.st = S(0x212a16, M_CLOTH, 0.96f);
    m.ball(vec3{-1.78f, 0.035f, 0.33f}, vec3{0.19f, 0.045f, 0.13f}, 7, 4);
    m.st = S(0x252e1a, M_CLOTH, 0.95f);
    m.ball(vec3{-1.74f, 0.030f, -0.31f}, vec3{0.16f, 0.040f, 0.11f}, 7, 4);

    const vec3 BS[4] = {
        vec3{-0.85f, 0.32f, 0.06f},
        vec3{0.60f, 0.32f, 0.05f},
        vec3{1.30f, 0.30f, -0.06f},
        vec3{1.72f, 0.23f, -0.06f}
    };
    const vec3 BT[4] = {
        vec3{-1.02f, 0.86f, 0.16f},
        vec3{0.70f, 0.70f, 0.54f},
        vec3{1.36f, 0.55f, -0.10f},
        vec3{1.86f, 0.36f, -0.52f}
    };
    const float BR0[4] = {0.105f, 0.085f, 0.085f, 0.070f};
    const float BR1[4] = {0.060f, 0.050f, 0.068f, 0.040f};
    const int SPL[4] = {5, 4, 3, 2};
    for (int k = 0; k < 4; ++k) {
        m.st = S(0x4f3c2b + (k % 2) * 0x080604, M_WOOD, r.r(0.88f, 0.95f));
        m.cyl(BS[k], BT[k], BR0[k], BR1[k], 8, true);
        vec3 dir = norm(BT[k] - BS[k]);
        for (int j = 0; j < SPL[k]; ++j) {
            float sa = r.r(0.f, TAU);
            vec3 side = vec3{0.f, cosf(sa), sinf(sa)};
            vec3 tdir = norm(dir + vec3{r.r(-0.28f, 0.28f), r.r(-0.28f, 0.28f), r.r(-0.28f, 0.28f)});
            vec3 s0 = BT[k] - dir * r.r(0.05f, 0.09f) + side * (BR1[k] * r.r(0.10f, 0.55f));
            vec3 s1 = BT[k] + tdir * r.r(0.07f, 0.17f) + side * (BR1[k] * r.r(0.20f, 0.90f));
            m.st = S(j % 2 ? 0xa88d61 : 0x93784f, M_WOOD, r.r(0.76f, 0.86f));
            m.cyl(s0, s1, r.r(0.014f, 0.026f), 0.005f, 5, true);
        }
    }
    const vec3 CP[4] = {
        vec3{-0.90f, 0.53f, 0.10f},
        vec3{0.64f, 0.42f, 0.22f},
        vec3{1.32f, 0.47f, -0.07f},
        vec3{1.76f, 0.235f, -0.20f}
    };
    const vec3 CH[4] = {
        vec3{0.13f, 0.11f, 0.12f},
        vec3{0.12f, 0.13f, 0.12f},
        vec3{0.12f, 0.055f, 0.10f},
        vec3{0.10f, 0.09f, 0.10f}
    };
    for (int k = 0; k < 4; ++k) {
        m.st = S(0x433123 + (k % 2) * 0x060504, M_WOOD, r.r(0.91f, 0.96f));
        m.ball(CP[k], CH[k], 6, 4);
    }

    m.st = S(0x51402e, M_WOOD, 0.92f);
    m.cyl(vec3{1.86f, 0.068f, 0.60f}, vec3{1.28f, 0.30f, 0.42f}, 0.074f, 0.058f, 8, true);
    m.st = S(0x4b3a29, M_WOOD, 0.90f);
    m.cyl(vec3{1.28f, 0.30f, 0.42f}, vec3{0.72f, 0.458f, 0.174f}, 0.058f, 0.042f, 8, true);
    m.st = S(0x5a4632, M_WOOD, 0.90f);
    m.cyl(vec3{1.25f, 0.31f, 0.424f}, vec3{1.18f, 0.47f, 0.56f}, 0.027f, 0.010f, 6, true);
    m.cyl(vec3{1.55f, 0.188f, 0.505f}, vec3{1.58f, 0.33f, 0.575f}, 0.025f, 0.009f, 6, true);
    for (int j = 0; j < 2; ++j) {
        m.st = S(0x9b8057, M_WOOD, r.r(0.78f, 0.85f));
        m.cyl(vec3{1.83f, 0.072f + r.r(-0.02f, 0.02f), 0.585f},
              vec3{1.94f + r.r(0.f, 0.04f), 0.045f + j * 0.02f, 0.63f + r.r(-0.02f, 0.03f)},
              r.r(0.016f, 0.024f), 0.005f, 5, true);
    }
    m.st = S(0x5d4935, M_WOOD, 0.90f);
    m.cyl(vec3{-0.35f, 0.016f, 0.52f}, vec3{-0.15f, 0.40f, 0.255f}, 0.032f, 0.026f, 7, true);
    m.st = S(0xa58a5e, M_WOOD, 0.80f);
    m.cyl(vec3{-0.345f, 0.033f, 0.525f}, vec3{-0.43f, 0.032f, 0.565f}, 0.015f, 0.005f, 5, true);

    for (int k = 0; k < 4; ++k) {
        float x = r.r(-1.55f, 2.05f);
        float z = (k % 2 ? 1.f : -1.f) * r.r(0.36f, 0.52f);
        float yaw = r.r(0.f, TAU);
        m.X = XB * mTrans(vec3{x, 0.013f, z}) * mQuat(qaxis(vec3{0,1,0}, yaw));
        m.st = S(BC[k % 4], M_WOOD, r.r(0.92f, 0.97f));
        m.box(vec3{0,0,0}, vec3{r.r(0.06f, 0.11f), 0.013f, r.r(0.025f, 0.045f)});
    }
    m.X = XB;

    const float SFX[4] = {-1.42f, -0.55f, 0.18f, 1.02f};
    const float SFA[4] = {1.25f, 1.38f, -1.36f, -1.05f};
    for (int k = 0; k < 4; ++k) {
        float rad;
        vec3 c = at(SFX[k], rad);
        float a = SFA[k];
        vec3 d = vec3{0.f, cosf(a), sinf(a)};
        m.X = XB * mTrans(c + d * (rad * 0.97f + 0.032f)) * mQuat(qaxis(vec3{1,0,0}, a));
        m.st = S(k % 2 ? 0xc28b52 : 0xb47a42, M_PLAIN, r.r(0.66f, 0.82f));
        m.ball(vec3{0,0,0}, vec3{r.r(0.11f, 0.16f), r.r(0.052f, 0.062f), r.r(0.075f, 0.095f)}, 8, 4);
    }
    m.X = XB;

    const float GMX[4] = {-1.22f, -1.06f, 0.95f, 1.08f};
    const float GMZ[4] = {-0.43f, -0.55f, 0.48f, 0.60f};
    for (int k = 0; k < 4; ++k) {
        float bx = GMX[k];
        float bz = GMZ[k];
        float h = r.r(0.065f, 0.13f);
        vec3 top = vec3{bx + r.r(-0.025f, 0.025f), h, bz + r.r(-0.025f, 0.025f)};
        m.st = S(k % 2 ? 0xd3c3a8 : 0xc9b89c, M_PLAIN, r.r(0.78f, 0.86f));
        m.cyl(vec3{bx, 0.0f, bz}, top, r.r(0.018f, 0.024f), r.r(0.011f, 0.016f), 6, true);
        float cr = r.r(0.05f, 0.08f);
        m.st = S(k == 0 ? 0xb5603a : (k == 1 ? 0xc97f4b : (k == 2 ? 0xa04a30 : 0xd8b584)), M_PLAIN, r.r(0.68f, 0.80f));
        m.ball(vec3{top.x, top.y + r.r(0.0f, 0.008f), top.z}, vec3{cr, r.r(0.022f, 0.028f), cr * r.r(0.82f, 0.98f)}, 7, 4);
    }
    m.st = S(0xb87348, M_PLAIN, 0.78f);
    m.ball(vec3{-1.31f, 0.024f, -0.35f}, vec3{0.035f, 0.028f, 0.030f}, 6, 4);

    m.st = S(0xd1bda0, M_PLAIN, 0.84f);
    m.cyl(vec3{0.18f, 0.50f, 0.04f}, vec3{0.20f, 0.66f, 0.05f}, 0.017f, 0.011f, 6, true);
    m.cyl(vec3{0.38f, 0.49f, -0.08f}, vec3{0.36f, 0.63f, -0.10f}, 0.015f, 0.010f, 6, true);
    m.st = S(0xc0764a, M_PLAIN, 0.74f);
    m.ball(vec3{0.20f, 0.664f, 0.05f}, vec3{0.062f, 0.026f, 0.052f}, 7, 4);
    m.st = S(0xd19a63, M_PLAIN, 0.72f);
    m.ball(vec3{0.36f, 0.634f, -0.10f}, vec3{0.052f, 0.023f, 0.046f}, 7, 4);

    m.X = X0;
}
static void dsReeds(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsReeds>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);
    const int greens[6] = {0x6E8C3C, 0x7B9A42, 0x67843A, 0x88A24A, 0x77913F, 0x93A254};
    const int drys[3] = {0xA39A5C, 0x9A8B4F, 0xB0A368};
    const int leafCols[5] = {0x5C8830, 0x6B9938, 0x7AA443, 0x88AE4E, 0x4F7A2C};
    const int leafDry[3] = {0xA79A4E, 0x9C8F4A, 0xB3A45C};
    const int browns[4] = {0x53351E, 0x5E3D24, 0x4A2E19, 0x684428};

    auto blade = [&](vec3 root, float ang, float len, float w, int col) {
        vec3 d{cosf(ang), 0.f, sinf(ang)};
        vec3 s{-d.z, 0.f, d.x};
        m.st = S(col, M_CLOTH, r.r(0.76f, 0.90f), 0.f, 0.f);
        const float ts[4] = {0.f, 0.34f, 0.70f, 1.f};
        vec3 ctr[4];
        float hw[4];
        for (int k = 0; k < 4; ++k) {
            float t = ts[k];
            float hx = len * (0.55f * t + 0.30f * t * t);
            float hy = len * (1.00f * t - 0.92f * t * t * t);
            ctr[k] = vec3{root.x + d.x * hx, root.y + hy, root.z + d.z * hx};
            hw[k] = w * (0.45f + 0.55f * sinf(PI * t)) * (1.f - 0.80f * t * t);
        }
        hw[3] = w * 0.04f;
        for (int k = 0; k < 3; ++k) {
            vec3 a{ctr[k].x - s.x * hw[k], ctr[k].y, ctr[k].z - s.z * hw[k]};
            vec3 b{ctr[k].x + s.x * hw[k], ctr[k].y, ctr[k].z + s.z * hw[k]};
            vec3 c{ctr[k + 1].x + s.x * hw[k + 1], ctr[k + 1].y, ctr[k + 1].z + s.z * hw[k + 1]};
            vec3 e{ctr[k + 1].x - s.x * hw[k + 1], ctr[k + 1].y, ctr[k + 1].z - s.z * hw[k + 1]};
            m.quad(a, b, c, e);
            m.quad(a, e, c, b);
        }
    };

    auto sprout = [&](vec3 rb, float maxLen, float w, int col) {
        float ang = r.r(0.f, TAU);
        float ca = cosf(ang), sa = sinf(ang);
        auto room = [&](float c, float s) {
            float rx = (c > 0.f ? 0.675f - rb.x : rb.x + 0.675f) / (fabsf(c) > 1e-4f ? fabsf(c) : 1.f);
            float rz = (s > 0.f ? 0.475f - rb.z : rb.z + 0.475f) / (fabsf(s) > 1e-4f ? fabsf(s) : 1.f);
            return (rx < rz ? rx : rz) / 0.85f;
        };
        float lim = room(ca, sa);
        if (lim < 0.18f) {
            ang += PI;
            ca = cosf(ang);
            sa = sinf(ang);
            lim = room(ca, sa);
        }
        float len = r.r(0.22f, maxLen);
        if (len > lim) len = lim;
        if (len < 0.05f) len = 0.05f;
        blade(vec3{rb.x + ca * 0.003f, rb.y, rb.z + sa * 0.003f}, ang, len, w, col);
    };

    for (int i = 0; i < 60; ++i) {
        const bool cat = (i < 9);
        float bx = cat ? r.r(-0.50f, 0.50f) : r.r(-0.57f, 0.57f);
        float bz = cat ? r.r(-0.34f, 0.34f) : r.r(-0.40f, 0.40f);
        float lx = r.r(-1.f, 1.f) * (cat ? 0.040f : 0.055f);
        float lz = r.r(-1.f, 1.f) * (cat ? 0.030f : 0.040f);
        float topY, h1 = 0.f, h2 = 0.f, hMid = 0.f;
        if (cat) {
            float hl = r.r(0.16f, 0.23f);
            h2 = r.r(1.50f, 1.77f);
            h1 = h2 - hl;
            hMid = h1 + hl * r.r(0.45f, 0.60f);
            topY = h1 + 0.025f;
        } else {
            topY = r.r(0.95f, 1.86f);
        }
        auto ax = [&](float y) -> vec3 {
            float t = y / topY;
            return vec3{bx + lx * t * t, y, bz + lz * t * t};
        };
        bool dry = r.chance(0.18f);
        int sc = dry ? drys[r.i(3)] : greens[r.i(6)];
        m.st = S(sc, M_CLOTH, r.r(0.78f, 0.90f), 0.f, 0.f);
        std::vector<vec3> pts;
        pts.reserve(4);
        for (int k = 0; k < 4; ++k) pts.push_back(ax(topY * (k / 3.f)));
        m.tube(pts, cat ? r.r(0.0062f, 0.0078f) : r.r(0.0068f, 0.0095f), 5);
        if (cat) {
            float hr = r.r(0.0145f, 0.0205f);
            m.st = S(browns[r.i(4)], M_CLOTH, r.r(0.88f, 0.96f), 0.f, 0.f);
            m.cyl(ax(h1), ax(hMid), hr * 0.86f, hr, 8, true);
            m.cyl(ax(hMid - 0.004f), ax(h2), hr, hr * 0.80f, 8, true);
            float sy = h2 + r.r(0.07f, 0.11f);
            if (sy > 1.895f) sy = 1.895f;
            m.cyl(ax(h2 - 0.012f), ax(sy), 0.0075f, 0.0016f, 5, true);
        }
        int nl = 1 + r.i(2);
        for (int j = 0; j < nl; ++j) {
            float tt = r.r(0.14f, cat ? 0.84f : 0.78f);
            vec3 rb = ax(topY * tt);
            int lc = r.chance(0.14f) ? leafDry[r.i(3)] : leafCols[r.i(5)];
            sprout(rb, cat ? 0.44f : 0.40f, r.r(0.011f, 0.017f), lc);
        }
    }

    for (int i = 0; i < 12; ++i) {
        vec3 rb{r.r(-0.50f, 0.50f), 0.f, r.r(-0.34f, 0.34f)};
        int lc = r.chance(0.50f) ? leafDry[r.i(3)] : leafCols[r.i(5)];
        sprout(rb, 0.30f, r.r(0.012f, 0.017f), lc);
    }
    m.X = X0;
}

static void dsMeadow(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsMeadow>(m, uint32_t(seed))) return;
  const mat4 X0 = m.X;
  Rng r(seed);
  auto dsq = [&](vec3 a, vec3 b, vec3 c, vec3 d) {
    m.quad(a, b, c, d);
    m.quad(d, c, b, a);
  };
  auto face = [&](vec3 c, vec3 u, vec3 v) {
    dsq(c - u - v, c + u - v, c + u + v, c - u + v);
  };
  auto leafQ = [&](vec3 base, vec3 out, float len, float w0, float w1, float lift) {
    vec3 o = norm(out);
    vec3 sd = norm(cross(o, vec3{0.0f, 1.0f, 0.0f}));
    vec3 tip = base + o * len + vec3{0.0f, lift, 0.0f};
    dsq(base - sd * w0, base + sd * w0, tip + sd * w1, tip - sd * w1);
  };
  int gcol[9] = {0x6d783b, 0x7c8444, 0x8b8948, 0x9a8d4c, 0xa38a44, 0x8d7340, 0x958658, 0x697237, 0x8f7e4e};
  vec3 gcl[8];
  int gci[8];
  for (int i = 0; i < 8; ++i) {
    gcl[i] = vec3{r.r(-0.54f, 0.54f), 0.0f, r.r(-0.54f, 0.54f)};
    gci[i] = r.i(9);
  }
  for (int i = 0; i < 160; ++i) {
    float bx, bz;
    int cidx = -1;
    if (r.chance(0.72f)) {
      cidx = r.i(8);
      float rad = r.r(0.10f, 0.26f);
      float ox = (r.r(-1.0f, 1.0f) + r.r(-1.0f, 1.0f) + r.r(-1.0f, 1.0f)) * 0.5f * rad;
      float oz = (r.r(-1.0f, 1.0f) + r.r(-1.0f, 1.0f) + r.r(-1.0f, 1.0f)) * 0.5f * rad;
      bx = gcl[cidx].x + ox;
      bz = gcl[cidx].z + oz;
    } else {
      bx = r.r(-0.66f, 0.66f);
      bz = r.r(-0.66f, 0.66f);
    }
    bx = clampf(bx, -0.64f, 0.64f);
    bz = clampf(bz, -0.64f, 0.64f);
    float u = r.r(0.0f, 1.0f);
    float h = 0.11f + 0.33f * (0.4f * u + 0.6f * u * u);
    float yaw = r.r(0.0f, TAU);
    float lean = clampf(h * r.r(0.06f, 0.34f), 0.012f, 0.12f);
    float wob = r.r(-0.012f, 0.012f);
    float w0 = r.r(0.0055f, 0.0105f);
    float tw = r.r(-0.8f, 0.8f);
    int ci = (cidx >= 0) ? gci[cidx] : r.i(9);
    if (r.chance(0.28f)) ci = r.i(9);
    m.st = S(gcol[ci], M_CLOTH, r.r(0.74f, 0.92f));
    vec3 dir{std::cos(yaw), 0.0f, std::sin(yaw)};
    vec3 p[4], sd[4];
    for (int k = 0; k < 4; ++k) {
      float s = k / 3.0f;
      float y = h * (s + 0.33f * s * (1.0f - s));
      float lat = lean * s * s;
      float wb = wob * std::sin(s * PI);
      float a = yaw + tw * s;
      float sa = std::sin(a), ca = std::cos(a);
      p[k] = vec3{bx + dir.x * lat - sa * wb, y, bz + dir.z * lat + ca * wb};
      float wk = w0 * (1.0f - 0.88f * s);
      sd[k] = vec3{-sa * wk, 0.0f, ca * wk};
    }
    for (int k = 0; k < 3; ++k) {
      dsq(p[k] - sd[k], p[k] + sd[k], p[k + 1] + sd[k + 1], p[k + 1] - sd[k + 1]);
    }
  }
  auto pickPos = [&](vec3 cp, float rad) {
    float ox = (r.r(-1.0f, 1.0f) + r.r(-1.0f, 1.0f)) * 0.5f * rad;
    float oz = (r.r(-1.0f, 1.0f) + r.r(-1.0f, 1.0f)) * 0.5f * rad;
    return vec3{clampf(cp.x + ox, -0.63f, 0.63f), 0.0f, clampf(cp.z + oz, -0.63f, 0.63f)};
  };
  vec3 acl[5], ycl[5], dcl[5];
  for (int i = 0; i < 5; ++i) {
    acl[i] = vec3{r.r(-0.54f, 0.54f), 0.0f, r.r(-0.54f, 0.54f)};
    ycl[i] = vec3{r.r(-0.54f, 0.54f), 0.0f, r.r(-0.54f, 0.54f)};
    dcl[i] = vec3{r.r(-0.54f, 0.54f), 0.0f, r.r(-0.54f, 0.54f)};
  }
  int astCol[6] = {0x8759a6, 0x9c70b7, 0x7a529f, 0xae80c5, 0x8d62ad, 0xb18cc8};
  int stemCol[4] = {0x5b6b36, 0x6d7440, 0x7c7442, 0x66593a};
  int leafCol[6] = {0x5c6b37, 0x6a713e, 0x777443, 0x6d5f3a, 0x586436, 0x7e7a48};
  int yumCol[4] = {0xe2d6b4, 0xddd0aa, 0xe8dec0, 0xd7c89e};
  int yflCol[4] = {0xf1ead8, 0xeee4cc, 0xf4efe1, 0xe9dfc5};
  int gdCol[5] = {0xd7a62b, 0xe0b23b, 0xc99322, 0xd9ae47, 0xc18d1f};
  for (int i = 0; i < 11; ++i) {
    m.X = X0;
    vec3 root = pickPos(acl[r.i(5)], r.r(0.06f, 0.20f));
    float h = r.r(0.26f, 0.39f);
    float la = r.r(0.0f, TAU);
    float lr = r.r(0.02f, 0.10f);
    vec3 top{root.x + std::cos(la) * lr, h, root.z + std::sin(la) * lr};
    top.x = clampf(top.x, -0.70f, 0.70f);
    top.z = clampf(top.z, -0.70f, 0.70f);
    vec3 bow = vec3{std::cos(la + 1.3f), 0.0f, std::sin(la + 1.3f)} * r.r(0.01f, 0.032f);
    vec3 mid = lerp(root, top, 0.55f) + bow + vec3{0.0f, 0.012f, 0.0f};
    float sr = r.r(0.0028f, 0.0038f);
    m.st = S(stemCol[r.i(4)], M_CLOTH, r.r(0.76f, 0.9f));
    m.tube(std::vector<vec3>{root, mid, top}, sr, 5);
    for (int l = 0; l < 2; ++l) {
      float t = 0.12f + 0.38f * l + r.r(-0.04f, 0.06f);
      vec3 ap = (t < 0.55f) ? lerp(root, mid, t / 0.55f) : lerp(mid, top, (t - 0.55f) / 0.45f);
      float da = r.r(0.0f, TAU);
      vec3 out{std::cos(da) * 0.85f, r.r(0.18f, 0.5f), std::sin(da) * 0.85f};
      m.st = S(leafCol[r.i(6)], M_CLOTH, r.r(0.75f, 0.9f));
      leafQ(ap, out, r.r(0.05f, 0.075f), r.r(0.005f, 0.007f), r.r(0.0018f, 0.003f), r.r(-0.004f, 0.01f));
    }
    float phi = r.r(0.0f, TAU);
    float tau = r.r(0.12f, 0.72f);
    m.X = X0 * mTrans(top) * mQuat(qaxis(vec3{std::sin(phi), 0.0f, -std::cos(phi)}, tau));
    m.st = S(astCol[r.i(6)], M_CLOTH, r.r(0.68f, 0.86f));
    for (int k = 0; k < 8; ++k) {
      float al = k * TAU / 8.0f + r.r(-0.09f, 0.09f);
      vec3 rd{std::cos(al), 0.0f, std::sin(al)};
      vec3 sdv{-std::sin(al), 0.0f, std::cos(al)};
      float r0 = r.r(0.0065f, 0.0085f);
      float r1 = r0 + r.r(0.016f, 0.028f);
      float wi = r.r(0.0016f, 0.0024f);
      float wo = r.r(0.0030f, 0.0048f);
      float cup = r.r(-0.0025f, 0.005f);
      vec3 pin = rd * r0 + vec3{0.0f, 0.0012f, 0.0f};
      vec3 pout = rd * r1 + vec3{0.0f, cup, 0.0f};
      dsq(pin - sdv * wi, pin + sdv * wi, pout + sdv * wo, pout - sdv * wo);
    }
    m.st = S(0xd0a034, M_CLOTH, r.r(0.78f, 0.9f));
    m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{0.012f, 0.007f, 0.012f}, 5, 3);
    m.X = X0;
  }
  for (int i = 0; i < 11; ++i) {
    m.X = X0;
    vec3 root = pickPos(ycl[r.i(5)], r.r(0.05f, 0.18f));
    float h = r.r(0.28f, 0.40f);
    float la = r.r(0.0f, TAU);
    float lr = r.r(0.015f, 0.09f);
    vec3 top{root.x + std::cos(la) * lr, h, root.z + std::sin(la) * lr};
    top.x = clampf(top.x, -0.70f, 0.70f);
    top.z = clampf(top.z, -0.70f, 0.70f);
    vec3 bow = vec3{std::cos(la + 1.4f), 0.0f, std::sin(la + 1.4f)} * r.r(0.008f, 0.03f);
    vec3 mid = lerp(root, top, 0.55f) + bow + vec3{0.0f, 0.01f, 0.0f};
    float sr = r.r(0.0027f, 0.0038f);
    m.st = S(stemCol[r.i(4)], M_CLOTH, r.r(0.78f, 0.9f));
    m.tube(std::vector<vec3>{root, mid, top}, sr, 5);
    for (int l = 0; l < 2; ++l) {
      float t = 0.10f + 0.28f * l + r.r(-0.03f, 0.05f);
      vec3 ap = (t < 0.55f) ? lerp(root, mid, t / 0.55f) : lerp(mid, top, (t - 0.55f) / 0.45f);
      float da = r.r(0.0f, TAU);
      vec3 out{std::cos(da) * 0.8f, r.r(0.2f, 0.55f), std::sin(da) * 0.8f};
      m.st = S(leafCol[r.i(6)], M_CLOTH, r.r(0.78f, 0.92f));
      leafQ(ap, out, r.r(0.055f, 0.085f), r.r(0.0055f, 0.0075f), r.r(0.0015f, 0.0025f), r.r(0.004f, 0.016f));
    }
    float hw = r.r(0.040f, 0.058f);
    float hh = r.r(0.013f, 0.019f);
    vec3 bc{top.x, top.y + hh * 0.55f, top.z};
    m.st = S(yumCol[r.i(4)], M_CLOTH, r.r(0.78f, 0.92f));
    m.ball(bc, vec3{hw, hh, hw}, 6, 3);
    for (int f = 0; f < 5; ++f) {
      float fr = r.r(0.0f, 0.62f) * hw;
      float fa = r.r(0.0f, TAU);
      float q = fr / hw;
      float fy = bc.y + hh * std::sqrt(1.0f - q * q) * 0.88f;
      vec3 fc{bc.x + std::cos(fa) * fr, fy, bc.z + std::sin(fa) * fr};
      float ny = r.r(0.0f, TAU);
      float nt = r.r(0.10f, 0.80f);
      vec3 nrm{std::sin(nt) * std::cos(ny), std::cos(nt), std::sin(nt) * std::sin(ny)};
      vec3 u{-std::sin(ny), 0.0f, std::cos(ny)};
      vec3 w = norm(cross(nrm, u));
      float hs = r.r(0.005f, 0.008f);
      m.st = S(yflCol[r.i(4)], M_CLOTH, r.r(0.78f, 0.92f));
      face(fc, u * hs, w * (hs * r.r(0.8f, 1.0f)));
    }
  }
  for (int i = 0; i < 9; ++i) {
    m.X = X0;
    vec3 root = pickPos(dcl[r.i(5)], r.r(0.05f, 0.17f));
    float h = r.r(0.33f, 0.42f);
    float la = r.r(0.0f, TAU);
    float arch = r.r(0.055f, 0.13f);
    vec3 da{std::cos(la), 0.0f, std::sin(la)};
    vec3 p0 = root;
    vec3 p1{root.x + da.x * arch * 0.15f, h * 0.42f, root.z + da.z * arch * 0.15f};
    vec3 p2{root.x + da.x * arch * 0.55f, h * 0.78f, root.z + da.z * arch * 0.55f};
    vec3 p3{root.x + da.x * arch, h, root.z + da.z * arch};
    p1.x = clampf(p1.x, -0.71f, 0.71f);
    p1.z = clampf(p1.z, -0.71f, 0.71f);
    p2.x = clampf(p2.x, -0.71f, 0.71f);
    p2.z = clampf(p2.z, -0.71f, 0.71f);
    p3.x = clampf(p3.x, -0.73f, 0.73f);
    p3.z = clampf(p3.z, -0.73f, 0.73f);
    auto atStem = [&](float t) {
      if (t < 0.42f) return lerp(p0, p1, t / 0.42f);
      if (t < 0.78f) return lerp(p1, p2, (t - 0.42f) / 0.36f);
      return lerp(p2, p3, (t - 0.78f) / 0.22f);
    };
    m.st = S(stemCol[r.i(4)], M_CLOTH, r.r(0.76f, 0.9f));
    m.tube(std::vector<vec3>{p0, p1, p2, p3}, r.r(0.0032f, 0.0042f), 5);
    for (int l = 0; l < 2; ++l) {
      float t = 0.13f + 0.30f * l + r.r(-0.03f, 0.05f);
      vec3 ap = atStem(t);
      float dya = r.r(0.0f, TAU);
      vec3 out{std::cos(dya) * 0.82f, r.r(0.2f, 0.5f), std::sin(dya) * 0.82f};
      m.st = S(leafCol[r.i(6)], M_CLOTH, r.r(0.76f, 0.9f));
      leafQ(ap, out, r.r(0.055f, 0.085f), r.r(0.005f, 0.007f), r.r(0.0015f, 0.0025f), r.r(0.0f, 0.012f));
    }
    for (int f = 0; f < 9; ++f) {
      float t = 0.55f + 0.45f * (f + r.r(0.0f, 1.0f)) / 9.0f;
      vec3 sp = atStem(t);
      float fa = r.r(0.0f, TAU);
      float off = r.r(0.0f, 0.002f);
      vec3 fc{sp.x + std::cos(fa) * off, sp.y + r.r(-0.0015f, 0.0015f), sp.z + std::sin(fa) * off};
      float ny = fa + r.r(-0.9f, 0.9f);
      float nt = r.r(0.55f, 1.15f);
      vec3 nrm{std::sin(nt) * std::cos(ny), std::cos(nt), std::sin(nt) * std::sin(ny)};
      vec3 u{-std::sin(ny), 0.0f, std::cos(ny)};
      vec3 w = norm(cross(nrm, u));
      m.st = S(gdCol[r.i(5)], M_CLOTH, r.r(0.72f, 0.88f));
      face(fc, u * r.r(0.0065f, 0.0105f), w * r.r(0.004f, 0.007f));
    }
  }
  m.X = X0;
}

static void dsFern(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsFern>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);
    auto mixc = [](int a, int b, float t) {
        int ar = (a >> 16) & 255, ag = (a >> 8) & 255, ab = a & 255;
        int br = (b >> 16) & 255, bg = (b >> 8) & 255, bb = b & 255;
        int cr = (int)(ar + (br - ar) * t + 0.5f);
        int cg = (int)(ag + (bg - ag) * t + 0.5f);
        int cb = (int)(ab + (bb - ab) * t + 0.5f);
        return (cr << 16) | (cg << 8) | cb;
    };
    const vec3 up{0.f, 1.f, 0.f};
    m.st = S(0x5A4526, M_CLOTH, 0.9f);
    m.ball(vec3{0.f, 0.045f, 0.f}, vec3{0.06f, 0.045f, 0.06f}, 10, 6);
    const int fronds = 9 + r.i(4);
    for (int f = 0; f < fronds; f++) {
        const float ang = TAU * (float)f / (float)fronds + r.r(-0.22f, 0.22f);
        const vec3 dir{std::cos(ang), 0.f, std::sin(ang)};
        const vec3 side{-std::sin(ang), 0.f, std::cos(ang)};
        const vec3 base = dir * 0.03f + vec3{0.f, 0.05f, 0.f};
        const float L = r.r(0.50f, 0.70f);
        const float th0 = r.r(1.02f, 1.36f);
        const float tip = r.r(-0.48f, 0.10f);
        const float span = th0 - tip;
        const float sway = r.r(-0.07f, 0.07f);
        const bool brown = r.chance(0.4f);
        const float autumn = brown ? r.r(0.62f, 1.f) : r.r(0.f, 0.30f);
        const int gcol = mixc(0x3E6A23, 0x6E9634, r.r(0.f, 1.f));
        const int acol = mixc(0x8B5620, 0xA77C2E, r.r(0.f, 1.f));
        auto P_at = [&](float s) {
            float th = th0 - span * s;
            float h = L * (std::sin(th0) - std::sin(th)) / span;
            float v = L * (std::cos(th) - std::cos(th0)) / span;
            return base + dir * h + up * v + side * (sway * s * s);
        };
        auto T_at = [&](float s) {
            float th = th0 - span * s;
            return norm(dir * (std::cos(th) * L) + up * (std::sin(th) * L) + side * (2.f * sway * s));
        };
        int stemCol = mixc(gcol, 0x7B5B2C, clampf(autumn * 0.8f + 0.15f, 0.f, 1.f));
        m.st = S(stemCol, M_CLOTH, r.r(0.78f, 0.90f));
        std::vector<vec3> pts;
        for (int i = 0; i < 10; i++) pts.push_back(P_at((float)i / 9.f));
        m.tube(pts, r.r(0.004f, 0.006f), 6);
        const int pairs = 12 + r.i(4);
        const float lpMax = r.r(0.10f, 0.135f);
        for (int k = 0; k < pairs; k++) {
            float s = 0.11f + 0.86f * ((float)k + 0.5f) / (float)pairs;
            float env = std::pow(std::sin(PI * std::pow(s, 0.75f)), 0.8f);
            float len0 = lpMax * env;
            vec3 P = P_at(s);
            vec3 T = T_at(s);
            vec3 U = norm(cross(up, T));
            for (int sd = -1; sd <= 1; sd += 2) {
                if (r.chance(0.05f)) continue;
                float len = len0 * r.r(0.90f, 1.08f);
                if (len < 0.018f) continue;
                vec3 out = U * (float)sd;
                float w = len * 0.115f;
                float droop = r.r(0.8f, 1.7f);
                float lift = len * 0.055f;
                float dr2 = droop * 0.25f * len * len;
                float dr1 = droop * len * len;
                vec3 A = P + T * 0.002f;
                vec3 B = P + out * (0.5f * len) + T * (0.15f * w) - up * dr2;
                vec3 C = P + out * len + T * (0.55f * w) - up * dr1;
                vec3 Lp = P + out * (0.5f * len) + T * (1.15f * w) + up * (lift - dr2);
                vec3 Rp = P + out * (0.5f * len) + T * (-0.85f * w) + up * (lift - dr2);
                float tt = clampf(autumn * 0.85f + s * 0.35f + r.r(-0.18f, 0.18f), 0.f, 1.f);
                m.st = S(mixc(gcol, acol, tt), M_CLOTH, r.r(0.72f, 0.92f));
                m.quad(A, Lp, C, B);
                m.quad(B, C, Lp, A);
                m.quad(A, B, C, Rp);
                m.quad(Rp, C, B, A);
            }
        }
    }
    m.X = X0;
}

static void dsRowBoat(MB &m) {
  if (NightMesh::append<grid_placed_dsRowBoat>(m, 123u)) return;
    Rng r(7319);
    const float L = 1.7f;
    const float HB = 0.608f;
    const float botY = 0.060f;
    const float thick = 0.013f;
    const float xs[13] = {-1.68f,-1.55f,-1.38f,-1.10f,-0.75f,-0.35f,0.05f,0.45f,0.85f,1.20f,1.45f,1.60f,1.68f};
    const int sides[2] = {-1, 1};

    auto q2 = [&](vec3 a, vec3 b, vec3 c, vec3 d) {
        m.quad(a, b, c, d);
        m.quad(d, c, b, a);
    };
    auto hw = [&](float x) {
        float u = clampf(std::fabs(x) / L, 0.0f, 1.0f);
        float b = HB * std::pow(std::max(0.0f, 1.0f - std::pow(u, 2.7f)), 0.52f);
        if (x < -1.45f) {
            float s = clampf((-1.45f - x) / 0.25f, 0.0f, 1.0f);
            float e = s * s * (3.0f - 2.0f * s);
            float b0 = HB * std::pow(std::max(0.0f, 1.0f - std::pow(1.45f / L, 2.7f)), 0.52f);
            return lerp(b0, 0.175f, e);
        }
        if (x > 1.50f) {
            float s = clampf((x - 1.50f) / 0.20f, 0.0f, 1.0f);
            float e = s * s * (3.0f - 2.0f * s);
            float b0 = HB * std::pow(std::max(0.0f, 1.0f - std::pow(1.50f / L, 2.7f)), 0.52f);
            return lerp(b0, 0.028f, e);
        }
        return b;
    };
    auto topY = [&](float x) {
        float u = std::fabs(x) / L;
        return 0.455f + 0.025f * u * u;
    };
    auto w0 = [&](float x) {
        return 0.020f + 0.052f * (hw(x) / HB);
    };
    auto widthAt = [&](float x, float t) {
        return w0(x) + (hw(x) - w0(x)) * std::pow(clampf(t, 0.0f, 1.0f), 0.68f);
    };
    auto outerP = [&](float x, float t, float off, int s) {
        return vec3{x, botY + (topY(x) - botY) * t, s * (widthAt(x, t) + off)};
    };
    auto innerP = [&](float x, float t, int s) {
        return vec3{x, botY + thick + (topY(x) - botY - thick) * t, s * (widthAt(x, t) - thick)};
    };
    auto faceOut = [&](vec3 a, vec3 b, vec3 c, vec3 d, int s) {
        if (s > 0) m.quad(a, b, c, d);
        else m.quad(a, d, c, b);
    };
    auto faceIn = [&](vec3 a, vec3 b, vec3 c, vec3 d, int s) {
        if (s > 0) m.quad(a, d, c, b);
        else m.quad(a, b, c, d);
    };
    auto innerHalf = [&](float x, float y) {
        float ty = clampf((y - botY) / (topY(x) - botY), 0.0f, 1.0f);
        return widthAt(x, ty) - thick;
    };
    auto floorY = [&](float x, float z) {
        float az = std::fabs(z);
        float w0i = w0(x) - thick;
        if (az <= w0i) return botY + thick;
        float f = clampf((az + thick - w0(x)) / (hw(x) - w0(x)), 0.0f, 1.0f);
        float t = std::pow(f, 1.0f / 0.68f);
        return botY + thick + (topY(x) - botY - thick) * t;
    };

    const unsigned pcol[5] = {0x6C3B2E, 0x7E4935, 0x54786F, 0x78968A, 0xB7AE90};
    const float prough[5] = {0.80f, 0.79f, 0.76f, 0.75f, 0.73f};
    for (int si = 0; si < 2; ++si) {
        int s = sides[si];
        for (int i = 0; i < 5; ++i) {
            float t0 = 0.2f * i;
            float t1 = 0.2f * (i + 1);
            float lo = 0.016f;
            float hi = 0.004f;
            for (int k = 0; k < 12; ++k) {
                float x0 = xs[k];
                float x1 = xs[k + 1];
                float bareChance = i == 0 ? 0.34f : (i == 1 ? 0.38f : (i == 2 ? 0.31f : (i == 3 ? 0.27f : 0.22f)));
                bool bare = r.chance(bareChance);
                if (bare) m.st = S(r.chance(0.5f) ? 0x886846 : 0x70563B, M_WOOD, 0.88f);
                else m.st = S(pcol[i], M_WOOD, prough[i]);
                vec3 a = outerP(x0, t0, lo, s);
                vec3 b = outerP(x1, t0, lo, s);
                vec3 c = outerP(x1, t1, hi, s);
                vec3 d = outerP(x0, t1, hi, s);
                faceOut(a, b, c, d, s);
                if (bare && r.chance(0.55f)) {
                    float xl = lerp(x0, x1, r.r(0.10f, 0.38f));
                    float xr = lerp(x0, x1, r.r(0.52f, 0.90f));
                    float tb0 = t0 + (t1 - t0) * r.r(0.08f, 0.28f);
                    float tb1 = t0 + (t1 - t0) * r.r(0.07f, 0.28f);
                    float tt0 = t0 + (t1 - t0) * r.r(0.62f, 0.90f);
                    float tt1 = t0 + (t1 - t0) * r.r(0.62f, 0.90f);
                    float o0 = lerp(lo, hi, (tb0 - t0) / (t1 - t0)) + 0.0012f;
                    float o1 = lerp(lo, hi, (tb1 - t0) / (t1 - t0)) + 0.0012f;
                    float o2 = lerp(lo, hi, (tt1 - t0) / (t1 - t0)) + 0.0012f;
                    float o3 = lerp(lo, hi, (tt0 - t0) / (t1 - t0)) + 0.0012f;
                    m.st = S(pcol[i], M_WOOD, prough[i]);
                    vec3 p0 = outerP(xl, tb0, o0, s);
                    vec3 p1 = outerP(xr, tb1, o1, s);
                    vec3 p2 = outerP(xr, tt1, o2, s);
                    vec3 p3 = outerP(xl, tt0, o3, s);
                    faceOut(p0, p1, p2, p3, s);
                }
            }
        }
    }

    for (int si = 0; si < 2; ++si) {
        int s = sides[si];
        for (int i = 0; i < 5; ++i) {
            float t0 = 0.2f * i;
            float t1 = 0.2f * (i + 1);
            for (int k = 0; k < 12; ++k) {
                float x0 = xs[k];
                float x1 = xs[k + 1];
                m.st = S(r.chance(0.5f) ? 0x8A6B49 : 0x765B3E, M_WOOD, 0.79f + 0.05f * r.r(0.0f, 1.0f));
                vec3 a = innerP(x0, t0, s);
                vec3 b = innerP(x1, t0, s);
                vec3 c = innerP(x1, t1, s);
                vec3 d = innerP(x0, t1, s);
                faceIn(a, b, c, d, s);
            }
        }
    }

    m.st = S(0x6A3B2E, M_WOOD, 0.82f);
    for (int k = 0; k < 12; ++k) {
        float x0 = xs[k];
        float x1 = xs[k + 1];
        float wa = w0(x0) + 0.016f;
        float wb = w0(x1) + 0.016f;
        m.quad(vec3{x0, botY, -wa}, vec3{x1, botY, -wb}, vec3{x1, botY, wb}, vec3{x0, botY, wa});
    }
    for (int k = 0; k < 12; ++k) {
        float x0 = xs[k];
        float x1 = xs[k + 1];
        float wa = w0(x0) - thick;
        float wb = w0(x1) - thick;
        m.st = S(r.chance(0.5f) ? 0x816344 : 0x6C5338, M_WOOD, 0.83f);
        m.quad(vec3{x0, botY + thick, wa}, vec3{x1, botY + thick, wb}, vec3{x1, botY + thick, -wb}, vec3{x0, botY + thick, -wa});
    }

    m.st = S(0x594534, M_WOOD, 0.88f);
    for (int si = 0; si < 2; ++si) {
        int s = sides[si];
        for (int b = 1; b < 5; ++b) {
            float tb = 0.2f * b;
            for (int k = 0; k < 12; ++k) {
                float x0 = xs[k];
                float x1 = xs[k + 1];
                vec3 p0 = outerP(x0, tb, 0.004f, s);
                vec3 p1 = outerP(x1, tb, 0.004f, s);
                vec3 p2 = outerP(x1, tb, 0.016f, s);
                vec3 p3 = outerP(x0, tb, 0.016f, s);
                q2(p0, p1, p2, p3);
            }
        }
    }

    m.st = S(0x5D4631, M_WOOD, 0.64f);
    for (int si = 0; si < 2; ++si) {
        int s = sides[si];
        std::vector<vec3> gw;
        gw.reserve(13);
        for (int k = 0; k < 13; ++k) {
            float x = xs[k];
            gw.push_back(vec3{x, topY(x) - 0.002f, s * (hw(x) - 0.006f)});
        }
        m.tube(gw, 0.018f, 8);
    }

    m.st = S(0x55402D, M_WOOD, 0.82f);
    m.roundBox(vec3{-0.010f, 0.034f, 0.0f}, vec3{1.660f, 0.034f, 0.036f}, 0.015f);
    m.st = S(0x3F3A36, M_METAL, 0.62f);
    m.box(vec3{0.0f, 0.006f, 0.0f}, vec3{1.180f, 0.006f, 0.038f});

    m.st = S(0x5A4432, M_WOOD, 0.80f);
    const float bxo = 1.682f;
    const float bxi = 1.650f;
    const float bwb = 0.041f;
    const float bwt = 0.044f;
    const float byb = 0.060f;
    const float byt = 0.472f;
    q2(vec3{bxo, byb, -bwb}, vec3{bxo, byb, bwb}, vec3{bxo, byt, bwt}, vec3{bxo, byt, -bwt});
    q2(vec3{bxi, byb, -bwb}, vec3{bxi, byb, bwb}, vec3{bxi, byt, bwt}, vec3{bxi, byt, -bwt});
    q2(vec3{bxo, byb, -bwb}, vec3{bxo, byb, bwb}, vec3{bxi, byb, bwb}, vec3{bxi, byb, -bwb});
    q2(vec3{bxo, byt, -bwt}, vec3{bxo, byt, bwt}, vec3{bxi, byt, bwt}, vec3{bxi, byt, -bwt});
    q2(vec3{bxo, byb, -bwb}, vec3{bxo, byt, -bwt}, vec3{bxi, byt, -bwt}, vec3{bxi, byb, -bwb});
    q2(vec3{bxo, byb, bwb}, vec3{bxo, byt, bwt}, vec3{bxi, byt, bwt}, vec3{bxi, byb, bwb});
    std::vector<vec3> stem = {
        vec3{1.646f, 0.060f, 0.0f}, vec3{1.660f, 0.150f, 0.0f},
        vec3{1.669f, 0.270f, 0.0f}, vec3{1.674f, 0.380f, 0.0f},
        vec3{1.674f, 0.470f, 0.0f}
    };
    m.tube(stem, 0.019f, 8);

    const float xo = -1.695f;
    const float xi = -1.668f;
    auto transW = [&](float y) {
        float sy = clampf((y - botY) / (topY(-1.68f) - botY), 0.0f, 1.0f);
        return widthAt(-1.68f, sy) + 0.007f;
    };
    const float ty[5] = {0.060f, 0.168f, 0.281f, 0.394f, 0.470f};
    const unsigned tcol[4] = {0x6C3B2E, 0x886947, 0x78968A, 0xB7AE90};
    const float trough[4] = {0.80f, 0.87f, 0.76f, 0.73f};
    for (int i = 0; i < 4; ++i) {
        float yb = ty[i];
        float yt = ty[i + 1];
        float wb = transW(yb);
        float wt = transW(yt);
        m.st = S(tcol[i], M_WOOD, trough[i]);
        q2(vec3{xo, yb, -wb}, vec3{xo, yb, wb}, vec3{xo, yt, wt}, vec3{xo, yt, -wt});
        q2(vec3{xi, yb, -wb}, vec3{xi, yb, wb}, vec3{xi, yt, wt}, vec3{xi, yt, -wt});
        q2(vec3{xo, yb, -wb}, vec3{xo, yb, wb}, vec3{xi, yb, wb}, vec3{xi, yb, -wb});
        q2(vec3{xo, yt, -wt}, vec3{xo, yt, wt}, vec3{xi, yt, wt}, vec3{xi, yt, -wt});
        q2(vec3{xo, yb, -wb}, vec3{xo, yt, -wt}, vec3{xi, yt, -wt}, vec3{xi, yb, -wb});
        q2(vec3{xo, yb, wb}, vec3{xo, yt, wt}, vec3{xi, yt, wt}, vec3{xi, yb, wb});
    }
    m.st = S(0x57412E, M_WOOD, 0.78f);
    m.box(vec3{-1.692f, 0.270f, 0.0f}, vec3{0.007f, 0.170f, 0.030f});
    m.box(vec3{-1.653f, 0.270f, 0.0f}, vec3{0.015f, 0.170f, 0.032f});
    m.st = S(0x5D4631, M_WOOD, 0.64f);
    m.box(vec3{-1.675f, 0.477f, 0.0f}, vec3{0.024f, 0.018f, 0.184f});
    m.st = S(0x5A4432, M_WOOD, 0.80f);
    for (int si = 0; si < 2; ++si) {
        int s = sides[si];
        m.box(vec3{-1.646f, 0.400f, s * 0.135f}, vec3{0.024f, 0.035f, 0.033f});
    }

    const float ribX[7] = {-1.30f, -0.96f, -0.62f, -0.03f, 0.62f, 0.96f, 1.30f};
    const float ribT[6] = {0.98f, 0.82f, 0.64f, 0.46f, 0.28f, 0.10f};
    const float rr = 0.0135f;
    for (int q = 0; q < 7; ++q) {
        float x = ribX[q];
        float w0i = w0(x) - thick;
        float yc = botY + thick + rr * 0.9f;
        std::vector<vec3> pts;
        pts.reserve(15);
        for (int j = 0; j < 6; ++j) {
            float t = ribT[j];
            float y = botY + thick + (topY(x) - botY - thick) * t - 0.004f;
            float z = -(widthAt(x, t) - thick) + 0.010f;
            pts.push_back(vec3{x, y, z});
        }
        pts.push_back(vec3{x, yc, -w0i + rr * 0.75f});
        pts.push_back(vec3{x, yc, 0.0f});
        pts.push_back(vec3{x, yc, w0i - rr * 0.75f});
        for (int j = 5; j >= 0; --j) {
            float t = ribT[j];
            float y = botY + thick + (topY(x) - botY - thick) * t - 0.004f;
            float z = (widthAt(x, t) - thick) - 0.010f;
            pts.push_back(vec3{x, y, z});
        }
        m.st = S(r.chance(0.5f) ? 0x93724C : 0x836541, M_WOOD, 0.75f + 0.06f * r.r(0.0f, 1.0f));
        m.tube(pts, rr, 6);
    }

    auto thwart = [&](float xc) {
        const float hx = 0.110f;
        const float yt = 0.355f;
        const float th = 0.036f;
        const float c = 0.012f;
        float yb = yt - th;
        float ym = yt - c;
        float wt = innerHalf(xc, yt) + 0.006f;
        float wm = innerHalf(xc, ym) + 0.006f;
        float wb = innerHalf(xc, yb) + 0.006f;
        float x0 = xc - hx;
        float x1 = xc + hx;
        float xa = x0 + c;
        float xb = x1 - c;
        m.st = S(r.chance(0.5f) ? 0x876843 : 0x7B5D3F, M_WOOD, 0.68f);
        q2(vec3{xa, yt, -wt}, vec3{xa, yt, wt}, vec3{xb, yt, wt}, vec3{xb, yt, -wt});
        q2(vec3{x0, ym, -wm}, vec3{x0, ym, wm}, vec3{xa, yt, wt}, vec3{xa, yt, -wt});
        q2(vec3{x1, ym, wm}, vec3{x1, ym, -wm}, vec3{xb, yt, -wt}, vec3{xb, yt, wt});
        q2(vec3{x0, ym, -wm}, vec3{x1, ym, -wm}, vec3{xb, yt, -wt}, vec3{xa, yt, -wt});
        q2(vec3{x0, ym, wm}, vec3{x1, ym, wm}, vec3{xb, yt, wt}, vec3{xa, yt, wt});
        q2(vec3{x0, yb, -wb}, vec3{x1, yb, -wb}, vec3{x1, yb, wb}, vec3{x0, yb, wb});
        q2(vec3{x0, yb, -wb}, vec3{x1, yb, -wb}, vec3{x1, ym, -wm}, vec3{x0, ym, -wm});
        q2(vec3{x0, yb, wb}, vec3{x1, yb, wb}, vec3{x1, ym, wm}, vec3{x0, ym, wm});
        q2(vec3{x0, yb, -wb}, vec3{x0, yb, wb}, vec3{x0, ym, wm}, vec3{x0, ym, -wm});
        q2(vec3{x1, yb, -wb}, vec3{x1, yb, wb}, vec3{x1, ym, wm}, vec3{x1, ym, -wm});
        m.st = S(0x5C4733, M_WOOD, 0.82f);
        for (int si = 0; si < 2; ++si) {
            int s = sides[si];
            m.box(vec3{xc, 0.298f, s * (wt - 0.065f)}, vec3{0.082f, 0.021f, 0.026f});
        }
    };
    thwart(-0.62f);
    thwart(0.62f);

    const float oy = 0.378f;
    const float oz = 0.295f;
    for (int si = 0; si < 2; ++si) {
        int s = sides[si];
        float z = s * oz;
        m.st = S(0x9D7B51, M_WOOD, 0.62f);
        m.cyl(vec3{-0.70f, oy, z}, vec3{1.33f, oy, z}, 0.023f, 0.023f, 10, true);
        m.st = S(0x694A30, M_WOOD, 0.68f);
        m.cyl(vec3{0.99f, oy, z}, vec3{1.33f, oy, z}, 0.027f, 0.028f, 10, true);
        m.st = S(0x493728, M_CLOTH, 0.86f);
        m.cyl(vec3{-0.10f, oy, z}, vec3{0.14f, oy, z}, 0.0255f, 0.0255f, 8, true);
        m.st = S(0xB4A780, M_WOOD, 0.68f);
        m.ball(vec3{-0.89f, 0.3675f, z}, vec3{0.360f, 0.0125f, 0.070f}, 12, 6);
    }

    m.st = S(0x46413C, M_METAL, 0.56f);
    for (int si = 0; si < 2; ++si) {
        int s = sides[si];
        float z = s * (hw(0.10f) - 0.006f);
        std::vector<vec3> lock = {
            vec3{0.068f, 0.460f, z}, vec3{0.068f, 0.487f, z},
            vec3{0.132f, 0.487f, z}, vec3{0.132f, 0.460f, z}
        };
        m.tube(lock, 0.0065f, 6);
    }

    m.st = S(0xB49A6C, M_CLOTH, 0.90f);
    std::vector<vec3> rope;
    rope.reserve(36);
    const int rn = 23;
    for (int i = 0; i <= rn; ++i) {
        float f = (float)i / (float)rn;
        float a = TAU * 2.2f * f;
        float rad = 0.052f + 0.055f * f;
        float px = 1.02f + rad * std::cos(a);
        float pz = rad * std::sin(a);
        rope.push_back(vec3{px, floorY(px, pz) + 0.011f, pz});
    }
    const float lx[4] = {1.16f, 1.30f, 1.42f, 1.50f};
    const float lz[4] = {0.082f, 0.050f, 0.020f, 0.0f};
    for (int i = 0; i < 4; ++i) {
        rope.push_back(vec3{lx[i], floorY(lx[i], lz[i]) + 0.011f, lz[i]});
    }
    rope.push_back(vec3{1.585f, floorY(1.585f, 0.0f) + 0.011f, 0.0f});
    rope.push_back(vec3{1.630f, 0.150f, 0.0f});
    rope.push_back(vec3{1.638f, 0.280f, 0.0f});
    rope.push_back(vec3{1.643f, 0.405f, 0.0f});
    rope.push_back(vec3{1.655f, 0.478f, 0.0f});
    rope.push_back(vec3{1.676f, 0.467f, 0.0f});
    rope.push_back(vec3{1.687f, 0.450f, 0.0f});
    m.tube(rope, 0.011f, 8);

    m.st = S(0x443E38, M_METAL, 0.55f);
    std::vector<vec3> ring;
    ring.reserve(14);
    for (int i = 0; i <= 12; ++i) {
        float a = TAU * (float)i / 12.0f;
        ring.push_back(vec3{1.693f, 0.430f + 0.025f * std::cos(a), 0.025f * std::sin(a)});
    }
    m.tube(ring, 0.005f, 6);
}

static void dsPicnic(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsPicnic>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;

    const Finish clothRed = S(0xC84036, M_CLOTH, 0.93f);
    const Finish clothCream = S(0xEFE3C8, M_CLOTH, 0.90f);
    const Finish wicker = S(0xAD7742, M_WOOD, 0.86f);
    const Finish wickerDark = S(0x86572A, M_WOOD, 0.90f);
    const Finish wickerLight = S(0xCA9B5E, M_WOOD, 0.82f);
    const Finish leather = S(0x6B4428, M_WOOD, 0.88f);
    const Finish steel = S(0xC2C7CC, M_METAL, 0.45f, 0.0f, 0.85f);
    const Finish darkSteel = S(0x4F555A, M_METAL, 0.50f, 0.0f, 0.75f);
    const Finish whiteCeramic = S(0xF0ECE2, M_PLAIN, 0.50f);
    const Finish woodBoard = S(0x8E5F39, M_WOOD, 0.82f);
    const Finish crust = S(0xBA7030, M_PLAIN, 0.86f);
    const Finish score = S(0x6A3F1F, M_PLAIN, 0.90f);
    const Finish stemMat = S(0x5B3D24, M_WOOD, 0.90f);
    const Finish leafMat = S(0x507B2E, M_PLAIN, 0.80f);
    const Finish appleRed = S(0xC33A2F, M_PLAIN, 0.48f);
    const Finish appleGreen = S(0x9CB33E, M_PLAIN, 0.50f);
    const Finish grassMat = S(0x5F8A36, M_PLAIN, 0.90f);
    const Finish grassDark = S(0x4B7330, M_PLAIN, 0.92f);
    const Finish thermosGreen = S(0x2D5945, M_CARPAINT, 0.50f);
    const Finish rubber = S(0x2B2E30, M_RUBBER, 0.82f);
    const Finish glassGreen = S(0x2F5C3E, M_PLAIN, 0.16f);
    const Finish labelCream = S(0xE9DCC0, M_PLAIN, 0.78f);
    const Finish labelBand = S(0x8A2F2A, M_PLAIN, 0.80f);
    const Finish corkMat = S(0xB58A5C, M_WOOD, 0.90f);

    auto clothH = [](float x, float z) {
        float a = 0.5f + 0.5f * std::sin(x * 5.6f + z * 2.1f + 0.6f * std::sin(z * 4.6f - x * 1.3f));
        float b = 0.5f + 0.5f * std::sin(z * 6.4f - x * 1.8f + 0.8f * std::sin(x * 3.5f + z * 2.2f));
        float h = 0.008f * a * a + 0.006f * b * b;
        float ex = clampf((0.8f - std::fabs(x)) / 0.16f, 0.0f, 1.0f);
        float ez = clampf((0.7f - std::fabs(z)) / 0.16f, 0.0f, 1.0f);
        float e = ex < ez ? ex : ez;
        return 0.0035f + h * e;
    };

    // Blanket 1.6 x 1.4 m with folds and a stitched-looking border
    m.X = X0;
    const int NX = 14;
    const int NZ = 12;
    vec3 gp[NX + 1][NZ + 1];
    for (int i = 0; i <= NX; ++i) {
        for (int j = 0; j <= NZ; ++j) {
            float x = -0.8f + 1.6f * float(i) / float(NX);
            float z = -0.7f + 1.4f * float(j) / float(NZ);
            float px = x;
            float pz = z;
            float y;
            if (i == 0 || i == NX || j == 0 || j == NZ) {
                y = 0.002f;
            } else {
                px += r.r(-0.012f, 0.012f);
                pz += r.r(-0.012f, 0.012f);
                y = clothH(px, pz) + r.r(-0.0015f, 0.0015f);
                y = clampf(y, 0.0035f, 0.019f);
            }
            gp[i][j] = vec3{px, y, pz};
        }
    }
    for (int i = 0; i < NX; ++i) {
        for (int j = 0; j < NZ; ++j) {
            if (i == 0 || i == NX - 1 || j == 0 || j == NZ - 1) m.st = clothCream;
            else m.st = clothRed;
            m.quad(gp[i][j], gp[i][j + 1], gp[i + 1][j + 1], gp[i + 1][j]);
        }
    }

    // Grass tufts around the blanket edge
    m.X = X0;
    float tufts[6][2] = {
        {-0.87f, -0.76f}, {0.86f, -0.76f}, {-0.86f, 0.76f},
        {0.87f, 0.76f}, {-0.21f, -0.79f}, {0.24f, 0.79f}
    };
    for (int t = 0; t < 6; ++t) {
        for (int b = 0; b < 4; ++b) {
            m.st = (b & 1) ? grassDark : grassMat;
            float bx = tufts[t][0] + r.r(-0.025f, 0.025f);
            float bz = tufts[t][1] + r.r(-0.025f, 0.025f);
            float th = r.r(0.0f, TAU);
            float h = r.r(0.06f, 0.15f);
            float lean = r.r(0.02f, 0.055f);
            vec3 dir{std::cos(th), 0.0f, std::sin(th)};
            vec3 bend{-std::sin(th) * lean, 0.0f, std::cos(th) * lean};
            vec3 base{bx, 0.0f, bz};
            vec3 bl = base - dir * 0.009f;
            vec3 br = base + dir * 0.009f;
            vec3 tl = base + dir * 0.002f + bend + vec3{0.0f, h, 0.0f};
            vec3 tr = base - dir * 0.002f + bend + vec3{0.0f, h, 0.0f};
            m.quad(bl, br, tr, tl);
            m.quad(tl, tr, br, bl);
        }
    }

    // Picnic basket with lid, handle, bands, ribs and hardware
    {
        m.X = X0 * mTrans(vec3{-0.38f, 0.001f, -0.25f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.35f));

        m.st = wicker;
        m.roundBox(vec3{0.0f, 0.115f, 0.0f}, vec3{0.235f, 0.115f, 0.165f}, 0.028f);

        m.st = wickerDark;
        for (int k = 0; k < 2; ++k) {
            float y = k == 0 ? 0.065f : 0.165f;
            for (int s = -1; s <= 1; s += 2) {
                m.box(vec3{0.0f, y, s * 0.163f}, vec3{0.192f, 0.010f, 0.008f});
                m.box(vec3{s * 0.233f, y, 0.0f}, vec3{0.008f, 0.010f, 0.125f});
            }
        }

        m.st = wickerLight;
        for (int k = -1; k <= 1; ++k) {
            float x = 0.13f * float(k);
            for (int s = -1; s <= 1; s += 2) {
                m.box(vec3{x, 0.115f, s * 0.162f}, vec3{0.011f, 0.102f, 0.007f});
            }
        }
        for (int k = -1; k <= 1; k += 2) {
            float z = 0.065f * float(k);
            for (int s = -1; s <= 1; s += 2) {
                m.box(vec3{s * 0.232f, 0.115f, z}, vec3{0.007f, 0.102f, 0.011f});
            }
        }

        std::vector<vec3> rim;
        const float ry = 0.233f;
        const float aa = 0.238f;
        const float bb = 0.168f;
        const float rr = 0.045f;
        const float cx = aa - rr;
        const float cz = bb - rr;
        const float cc = rr * 0.7071f;
        rim.push_back(vec3{aa, ry, cz});
        rim.push_back(vec3{cx + cc, ry, cz + cc});
        rim.push_back(vec3{cx, ry, bb});
        rim.push_back(vec3{-cx, ry, bb});
        rim.push_back(vec3{-cx - cc, ry, cz + cc});
        rim.push_back(vec3{-aa, ry, cz});
        rim.push_back(vec3{-aa, ry, -cz});
        rim.push_back(vec3{-cx - cc, ry, -cz - cc});
        rim.push_back(vec3{-cx, ry, -bb});
        rim.push_back(vec3{cx, ry, -bb});
        rim.push_back(vec3{cx + cc, ry, -cz - cc});
        rim.push_back(vec3{aa, ry, -cz});
        rim.push_back(vec3{aa, ry, cz});
        m.st = wickerLight;
        m.tube(rim, 0.013f, 6);

        std::vector<vec3> handle;
        handle.push_back(vec3{-0.242f, 0.200f, 0.0f});
        for (int k = 0; k <= 8; ++k) {
            float t = PI * float(k) / 8.0f;
            handle.push_back(vec3{-0.262f * std::cos(t), 0.252f + 0.248f * std::sin(t), 0.0f});
        }
        handle.push_back(vec3{0.242f, 0.200f, 0.0f});
        m.st = wickerDark;
        m.tube(handle, 0.0115f, 6);
        m.st = leather;
        m.cyl(vec3{-0.055f, 0.499f, 0.0f}, vec3{0.055f, 0.499f, 0.0f}, 0.019f, 0.019f, 10, true);

        m.st = wickerDark;
        for (int s = -1; s <= 1; s += 2) {
            m.box(vec3{s * 0.242f, 0.200f, 0.0f}, vec3{0.016f, 0.032f, 0.024f});
        }

        m.st = wicker;
        m.roundBox(vec3{0.0f, 0.269f, 0.0f}, vec3{0.246f, 0.026f, 0.176f}, 0.018f);
        m.st = wickerLight;
        m.roundBox(vec3{0.0f, 0.302f, 0.0f}, vec3{0.185f, 0.014f, 0.120f}, 0.012f);

        m.st = darkSteel;
        for (int s = -1; s <= 1; s += 2) {
            m.cyl(vec3{s * 0.155f, 0.247f, -0.179f}, vec3{s * 0.105f, 0.247f, -0.179f}, 0.008f, 0.008f, 8, true);
        }
        m.box(vec3{0.0f, 0.252f, 0.178f}, vec3{0.030f, 0.021f, 0.006f});
        m.box(vec3{0.0f, 0.213f, 0.170f}, vec3{0.019f, 0.022f, 0.007f});
    }

    // Thermos
    {
        const float tx = 0.30f;
        const float tz = -0.30f;
        float ty = clothH(tx, tz) - 0.006f;
        m.X = X0 * mTrans(vec3{tx, ty, tz}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.75f));
        m.st = rubber;
        m.cyl(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0f, 0.018f, 0.0f}, 0.060f, 0.059f, 14, true);
        m.st = thermosGreen;
        m.cyl(vec3{0.0f, 0.016f, 0.0f}, vec3{0.0f, 0.182f, 0.0f}, 0.056f, 0.056f, 14, true);
        m.st = steel;
        m.cyl(vec3{0.0f, 0.180f, 0.0f}, vec3{0.0f, 0.226f, 0.0f}, 0.057f, 0.044f, 14, true);
        m.cyl(vec3{0.0f, 0.224f, 0.0f}, vec3{0.0f, 0.286f, 0.0f}, 0.047f, 0.045f, 14, true);
        m.st = rubber;
        m.cyl(vec3{0.0f, 0.282f, 0.0f}, vec3{0.0f, 0.292f, 0.0f}, 0.0485f, 0.0485f, 14, true);
    }

    // Ceramic plate
    {
        m.X = X0 * mTrans(vec3{0.04f, 0.004f, 0.34f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.4f));
        m.st = whiteCeramic;
        m.cyl(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0f, 0.022f, 0.0f}, 0.092f, 0.128f, 16, true);
        std::vector<vec3> pr;
        for (int k = 0; k <= 16; ++k) {
            float t = TAU * float(k) / 16.0f;
            pr.push_back(vec3{0.124f * std::cos(t), 0.023f, 0.124f * std::sin(t)});
        }
        m.tube(pr, 0.009f, 5);
    }

    // Bread board and scored loaf
    {
        const float bx = -0.36f;
        const float bz = 0.38f;
        float by = clothH(bx, bz) - 0.008f;
        m.X = X0 * mTrans(vec3{bx, by, bz}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.22f));
        const mat4 XB = m.X;
        m.st = woodBoard;
        m.roundBox(vec3{0.0f, 0.012f, 0.0f}, vec3{0.175f, 0.012f, 0.115f}, 0.008f);
        m.st = crust;
        m.ball(vec3{0.0f, 0.080f, 0.0f}, vec3{0.150f, 0.066f, 0.092f}, 14, 8);
        m.st = score;
        for (int k = 0; k < 3; ++k) {
            float sx = -0.078f + 0.078f * float(k);
            float u = sx / 0.150f;
            float topY = 0.080f + 0.066f * std::sqrt(1.0f - u * u);
            m.X = XB * mTrans(vec3{sx, topY - 0.006f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.45f + r.r(-0.08f, 0.08f)));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.010f, 0.016f, 0.052f});
        }
        m.X = XB;
    }

    // Apples: one on the plate, two on the blanket
    auto addApple = [&](vec3 c, const Finish &skin, float ang, bool leaf) {
        m.X = X0 * mTrans(c) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, ang));
        m.st = skin;
        m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{0.047f, 0.043f, 0.047f}, 12, 7);
        m.st = stemMat;
        m.cyl(vec3{0.0f, 0.034f, 0.0f}, vec3{0.008f, 0.061f, 0.004f}, 0.0035f, 0.0025f, 6, true);
        if (leaf) {
            m.st = leafMat;
            vec3 p0{0.006f, 0.056f, 0.002f};
            vec3 p1{0.018f, 0.064f, -0.004f};
            vec3 p2{0.041f, 0.061f, 0.012f};
            vec3 p3{0.024f, 0.054f, 0.016f};
            m.quad(p0, p1, p2, p3);
            m.quad(p3, p2, p1, p0);
        }
    };
    addApple(vec3{0.04f, 0.062f, 0.34f}, appleRed, r.r(0.0f, TAU), true);
    addApple(vec3{0.36f, clothH(0.36f, 0.52f) + 0.036f, 0.52f}, appleGreen, r.r(0.0f, TAU), true);
    addApple(vec3{-0.58f, clothH(-0.58f, 0.12f) + 0.036f, 0.12f}, appleRed, r.r(0.0f, TAU), true);

    // Bottle with label, neck ring and cork
    {
        const float bx = 0.50f;
        const float bz = 0.10f;
        float by = clothH(bx, bz) - 0.006f;
        m.X = X0 * mTrans(vec3{bx, by, bz}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 1.1f));
        m.st = glassGreen;
        m.cyl(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0f, 0.188f, 0.0f}, 0.050f, 0.047f, 14, true);
        m.cyl(vec3{0.0f, 0.186f, 0.0f}, vec3{0.0f, 0.252f, 0.0f}, 0.047f, 0.018f, 14, true);
        m.cyl(vec3{0.0f, 0.250f, 0.0f}, vec3{0.0f, 0.290f, 0.0f}, 0.018f, 0.016f, 12, true);
        m.cyl(vec3{0.0f, 0.286f, 0.0f}, vec3{0.0f, 0.302f, 0.0f}, 0.0205f, 0.0205f, 12, true);
        m.st = labelCream;
        m.cyl(vec3{0.0f, 0.070f, 0.0f}, vec3{0.0f, 0.142f, 0.0f}, 0.0495f, 0.0495f, 12, true);
        m.st = labelBand;
        m.cyl(vec3{0.0f, 0.098f, 0.0f}, vec3{0.0f, 0.112f, 0.0f}, 0.0502f, 0.0502f, 12, true);
        m.st = corkMat;
        m.cyl(vec3{0.0f, 0.300f, 0.0f}, vec3{0.0f, 0.316f, 0.0f}, 0.014f, 0.015f, 10, true);
    }

    m.X = X0;
}

static void dsParkSign(MB &m) {
  if (NightMesh::append<grid_placed_dsParkSign>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(4711);
    const float ang = std::atan2(0.26f, 0.27f);
    const float ca = std::cos(ang), sa = std::sin(ang);
    const int postCols[4] = {0x6c5540, 0x77604a, 0x604a36, 0x806a53};
    const int boardCols[4] = {0x7c5a3a, 0x876542, 0x72512f, 0x8f6b45};
    const int shingleCols[5] = {0x6b4d35, 0x7b5d41, 0x5e442d, 0x846247, 0x6e674d};
    const int stoneCols[5] = {0x858279, 0x74716a, 0x8f8c82, 0x6b6861, 0x7d8174};

    const float segY[3] = {0.275f, 0.770f, 1.160f};
    const float segH[3] = {0.275f, 0.230f, 0.170f};
    for (int s = -1; s <= 1; s += 2) {
        const float pz = 0.62f * s;
        for (int i = 0; i < 3; ++i) {
            m.st = S(postCols[r.i(4)], M_WOOD, 0.86f + r.r(0.0f, 0.08f));
            m.X = X0 * mTrans(vec3{-0.005f, segY[i], pz + r.r(-0.004f, 0.004f)}) * mQuat(qaxis(vec3{0, 1, 0}, r.r(-0.02f, 0.02f)));
            m.roundBox(vec3{0, 0, 0}, vec3{0.057f, segH[i], 0.066f + r.r(-0.003f, 0.003f)}, 0.012f);
        }
        m.st = S(postCols[r.i(4)], M_WOOD, 0.86f);
        m.X = X0 * mTrans(vec3{-0.005f, 1.350f, pz});
        m.roundBox(vec3{0, 0, 0}, vec3{0.064f, 0.035f, 0.075f}, 0.010f);
        m.st = S(postCols[r.i(4)], M_WOOD, 0.88f);
        m.X = X0 * mTrans(vec3{-0.005f, 1.446f, pz});
        m.box(vec3{0, 0, 0}, vec3{0.024f, 0.076f, 0.050f});
        m.st = S(0x2c231b, M_WOOD, 0.95f);
        m.X = X0 * mTrans(vec3{0.053f, 0.30f, pz + r.r(-0.015f, 0.015f)}) * mQuat(qaxis(vec3{1, 0, 0}, r.r(-0.18f, 0.18f)));
        m.box(vec3{0, 0, 0}, vec3{0.004f, 0.10f, 0.004f});
    }

    for (int s = -1; s <= 1; s += 2) {
        m.st = S(boardCols[r.i(4)], M_WOOD, 0.87f);
        m.X = X0 * mTrans(vec3{0.060f, 0.5025f, 0.51f * s}) * mQuat(qaxis(vec3{1, 0, 0}, -0.82f * s));
        m.roundBox(vec3{0, 0, 0}, vec3{0.026f, 0.158f, 0.024f}, 0.006f);
    }

    for (int s = -1; s <= 1; s += 2) {
        for (int b = 0; b < 2; ++b) {
            const float by = (b == 0) ? 0.28f : 1.25f;
            m.st = S(0x3b3734, M_METAL, 0.56f, 0.0f, 0.7f);
            m.X = X0 * mTrans(vec3{-0.005f, by, 0.62f * s});
            m.box(vec3{0, 0, 0}, vec3{0.064f, 0.018f, 0.073f});
            m.st = S(0x6a4f38, M_METAL, 0.6f, 0.0f, 0.4f);
            m.X = X0 * mTrans(vec3{0.058f, by, 0.62f * s}) * mQuat(qaxis(vec3{1, 0, 0}, 0.785f));
            m.box(vec3{0, 0, 0}, vec3{0.006f, 0.008f, 0.008f});
        }
    }

    const float plankY[4] = {0.6775f, 0.8325f, 0.9875f, 1.1425f};
    for (int i = 0; i < 4; ++i) {
        m.st = S(boardCols[r.i(4)], M_WOOD, 0.84f + r.r(0.0f, 0.06f));
        m.X = X0 * mTrans(vec3{0.080f, plankY[i], r.r(-0.003f, 0.003f)});
        m.roundBox(vec3{0, 0, 0}, vec3{0.032f, 0.0775f, 0.765f + r.r(-0.004f, 0.004f)}, 0.006f);
    }
    m.st = S(0x2b2018, M_WOOD, 0.95f);
    for (int i = 0; i < 3; ++i) {
        for (int s = -1; s <= 1; s += 2) {
            m.X = X0 * mTrans(vec3{0.1105f, 0.755f + 0.155f * i, 0.65f * s});
            m.box(vec3{0, 0, 0}, vec3{0.003f, 0.0035f, 0.10f});
        }
    }

    for (int s = -1; s <= 1; s += 2) {
        for (int b = 0; b < 2; ++b) {
            const float by = (b == 0) ? 0.672f : 1.148f;
            const float bz = 0.632f * s;
            m.st = S(0x6e5844, M_METAL, 0.6f, 0.0f, 0.45f);
            m.X = X0 * mTrans(vec3{0.1135f, by, bz}) * mQuat(qaxis(vec3{1, 0, 0}, 0.785f));
            m.box(vec3{0, 0, 0}, vec3{0.003f, 0.027f, 0.027f});
            m.st = S(0x38352f, M_METAL, 0.5f, 0.0f, 0.72f);
            m.X = X0;
            m.cyl(vec3{0.108f, by, bz}, vec3{0.127f, by, bz}, 0.018f, 0.014f, 6, true);
        }
    }

    for (int s = -1; s <= 1; s += 2) {
        m.st = S(0x4a3425, M_WOOD, 0.76f + r.r(0.0f, 0.06f));
        m.X = X0 * mTrans(vec3{0.130f, (s > 0) ? 1.150f : 0.650f, 0.0f});
        m.roundBox(vec3{0, 0, 0}, vec3{0.021f, 0.025f, 0.530f}, 0.006f);
        m.X = X0 * mTrans(vec3{0.130f, 0.900f, 0.505f * s});
        m.roundBox(vec3{0, 0, 0}, vec3{0.021f, 0.225f, 0.025f}, 0.006f);
        m.st = S(0x3a3632, M_METAL, 0.52f, 0.0f, 0.7f);
        m.X = X0 * mTrans(vec3{0.1505f, 1.150f, 0.505f * s}) * mQuat(qaxis(vec3{1, 0, 0}, 0.785f));
        m.box(vec3{0, 0, 0}, vec3{0.0035f, 0.008f, 0.008f});
        m.X = X0 * mTrans(vec3{0.1505f, 0.650f, 0.505f * s}) * mQuat(qaxis(vec3{1, 0, 0}, 0.785f));
        m.box(vec3{0, 0, 0}, vec3{0.0035f, 0.008f, 0.008f});
    }

    m.st = S(0xe6d7b0, M_PLAIN, 0.9f);
    m.X = X0;
    m.quad(vec3{0.1122f, 0.676f, 0.478f}, vec3{0.1122f, 0.676f, -0.478f}, vec3{0.1122f, 1.124f, -0.478f}, vec3{0.1122f, 1.124f, 0.478f});
    m.st = S(0xc7b489, M_PLAIN, 0.9f);
    for (int s = -1; s <= 1; s += 2) {
        m.X = X0 * mTrans(vec3{0.1130f, 0.900f, 0.16f * s});
        m.box(vec3{0, 0, 0}, vec3{0.001f, 0.222f, 0.002f});
    }

    auto mapBlob = [&](float y, float z, float ry, float rz, int col, int seg, int rings, float rough) {
        const float jx = r.r(0.0f, 0.0005f);
        m.st = S(col, M_PLAIN, rough);
        m.X = X0 * mTrans(vec3{0.1136f + jx, y, z}) * mQuat(qaxis(vec3{1, 0, 0}, r.r(-0.18f, 0.18f)));
        m.ball(vec3{0, 0, 0}, vec3{0.0014f + jx, ry, rz}, seg, rings);
    };
    mapBlob(0.890f, 0.200f, 0.075f, 0.115f, 0x668fa0, 10, 4, 0.55f);
    mapBlob(0.830f, 0.105f, 0.045f, 0.060f, 0x668fa0, 8, 3, 0.55f);
    mapBlob(1.045f, -0.310f, 0.057f, 0.105f, 0x789455, 8, 3, 0.85f);
    mapBlob(0.965f, -0.385f, 0.046f, 0.068f, 0x6b8a50, 7, 3, 0.85f);
    mapBlob(0.775f, -0.285f, 0.052f, 0.095f, 0x83a060, 8, 3, 0.85f);
    mapBlob(1.055f, 0.365f, 0.044f, 0.085f, 0x789455, 7, 3, 0.85f);

    m.st = S(0xe6d7b0, M_PLAIN, 0.9f);
    m.X = X0 * mTrans(vec3{0.1150f, 0.905f, 0.215f}) * mQuat(qaxis(vec3{1, 0, 0}, 0.15f));
    m.ball(vec3{0, 0, 0}, vec3{0.0016f, 0.020f, 0.030f}, 7, 3);

    auto mapStrip = [&](float x, float y0, float z0, float y1, float z1, float w, float th, int col, float rough) {
        const float dy = y1 - y0, dz = z1 - z0;
        const float len = std::sqrt(dy * dy + dz * dz);
        m.st = S(col, M_PLAIN, rough);
        m.X = X0 * mTrans(vec3{x, (y0 + y1) * 0.5f, (z0 + z1) * 0.5f}) * mQuat(qaxis(vec3{1, 0, 0}, std::atan2(dz, dy)));
        m.box(vec3{0, 0, 0}, vec3{th * 0.5f, len * 0.5f + w * 0.35f, w * 0.5f});
    };
    mapStrip(0.1162f, 0.676f, 0.060f, 0.755f, 0.000f, 0.020f, 0.008f, 0xc49b5c, 0.78f);
    mapStrip(0.1162f, 0.755f, 0.000f, 0.845f, -0.075f, 0.020f, 0.008f, 0xc49b5c, 0.78f);
    mapStrip(0.1162f, 0.845f, -0.075f, 0.955f, -0.180f, 0.018f, 0.008f, 0xc49b5c, 0.78f);
    mapStrip(0.1162f, 0.955f, -0.180f, 1.035f, -0.270f, 0.018f, 0.008f, 0xc49b5c, 0.78f);
    mapStrip(0.1162f, 0.755f, 0.000f, 0.835f, 0.075f, 0.017f, 0.008f, 0xc49b5c, 0.78f);
    mapStrip(0.1162f, 0.845f, -0.075f, 0.930f, 0.020f, 0.017f, 0.008f, 0xc49b5c, 0.78f);
    mapStrip(0.1162f, 0.930f, 0.020f, 0.960f, 0.115f, 0.017f, 0.008f, 0xc49b5c, 0.78f);
    mapStrip(0.1162f, 0.960f, 0.115f, 1.050f, 0.320f, 0.017f, 0.008f, 0xc49b5c, 0.78f);
    mapStrip(0.1162f, 0.870f, 0.290f, 0.780f, 0.375f, 0.028f, 0.008f, 0x668fa0, 0.55f);
    mapStrip(0.1162f, 0.780f, 0.375f, 0.685f, 0.450f, 0.028f, 0.008f, 0x668fa0, 0.55f);
    mapStrip(0.1208f, 0.683f, 0.013f, 0.727f, 0.057f, 0.013f, 0.004f, 0xb2392d, 0.62f);
    mapStrip(0.1208f, 0.683f, 0.057f, 0.727f, 0.013f, 0.013f, 0.004f, 0xb2392d, 0.62f);
    mapStrip(0.1162f, 1.033f, -0.415f, 1.117f, -0.415f, 0.011f, 0.008f, 0x4a3a2a, 0.75f);
    mapStrip(0.1162f, 1.075f, -0.459f, 1.075f, -0.371f, 0.011f, 0.008f, 0x4a3a2a, 0.75f);
    mapStrip(0.1162f, 1.049f, -0.441f, 1.101f, -0.389f, 0.009f, 0.008f, 0x4a3a2a, 0.75f);
    mapStrip(0.1162f, 1.049f, -0.389f, 1.101f, -0.441f, 0.009f, 0.008f, 0x4a3a2a, 0.75f);
    m.st = S(0xb2392d, M_PLAIN, 0.62f);
    m.X = X0 * mTrans(vec3{0.1210f, 1.075f, -0.415f});
    m.ball(vec3{0, 0, 0}, vec3{0.0025f, 0.008f, 0.008f}, 6, 3);

    m.st = S(0xa9cfc7, M_PLAIN, 0.07f, 0.0f, 0.0f);
    m.X = X0 * mTrans(vec3{0.140f, 1.116f, 0.0f});
    m.box(vec3{0, 0, 0}, vec3{0.004f, 0.009f, 0.480f});
    m.X = X0 * mTrans(vec3{0.140f, 0.684f, 0.0f});
    m.box(vec3{0, 0, 0}, vec3{0.004f, 0.009f, 0.480f});
    for (int s = -1; s <= 1; s += 2) {
        m.X = X0 * mTrans(vec3{0.140f, 0.900f, 0.471f * s});
        m.box(vec3{0, 0, 0}, vec3{0.004f, 0.216f, 0.009f});
    }
    m.st = S(0xd8eeea, M_PLAIN, 0.05f, 0.0f, 0.0f);
    m.X = X0;
    m.quad(vec3{0.1408f, 1.000f, 0.345f}, vec3{0.1408f, 1.000f, 0.300f}, vec3{0.1408f, 1.118f, 0.210f}, vec3{0.1408f, 1.118f, 0.255f});
    m.quad(vec3{0.1408f, 1.030f, 0.145f}, vec3{0.1408f, 1.030f, 0.100f}, vec3{0.1408f, 1.118f, 0.035f}, vec3{0.1408f, 1.118f, 0.080f});

    m.st = S(0x4a3525, M_WOOD, 0.9f);
    for (int s = -1; s <= 1; s += 2) {
        m.X = X0 * mTrans(vec3{0.1246f * s, 1.3942f, 0.0f}) * mQuat(qaxis(vec3{0, 0, 1}, (s > 0) ? -ang : PI + ang));
        m.box(vec3{0, 0, 0}, vec3{0.190f, 0.015f, 0.895f});
    }

    const float sRow[4] = {0.060f, 0.148f, 0.236f, 0.324f};
    const float liftRow[4] = {0.024f, 0.017f, 0.011f, 0.006f};
    for (int side = -1; side <= 1; side += 2) {
        const float sx = (float)side;
        for (int row = 0; row < 4; ++row) {
            for (int j = 0; j < 7; ++j) {
                const bool edge = (j == 0 || j == 6);
                const float hw = edge ? 0.1285f : 0.1350f + r.r(-0.001f, 0.001f);
                float zc = -0.77143f + 0.25714f * (float)j;
                if (!edge) zc += r.r(-0.0015f, 0.0015f);
                const float s = sRow[row] + r.r(-0.004f, 0.004f);
                const float lift = liftRow[row] + r.r(-0.001f, 0.001f);
                const float tilt = r.r(0.02f, 0.065f);
                const float len = r.r(0.068f, 0.074f);
                const float yaw = r.r(-0.018f, 0.018f);
                const vec3 pos{sx * (s * ca + lift * sa), 1.535f - s * sa + lift * ca, zc};
                const float rot = (side > 0) ? (-ang + tilt) : (PI + ang - tilt);
                m.st = S(shingleCols[r.i(5)], M_WOOD, 0.82f + r.r(0.0f, 0.12f));
                m.X = X0 * mTrans(pos) * mQuat(qaxis(vec3{0, 0, 1}, rot)) * mQuat(qaxis(vec3{0, 1, 0}, yaw));
                m.box(vec3{0, 0, 0}, vec3{len, 0.008f, hw});
            }
        }
    }

    m.st = S(0x5e4430, M_WOOD, 0.88f);
    m.X = X0;
    m.tube(std::vector<vec3>{vec3{-0.002f, 1.548f, -0.89f}, vec3{0.002f, 1.550f, 0.0f}, vec3{-0.002f, 1.548f, 0.89f}}, 0.034f, 8);
    for (int s = -1; s <= 1; s += 2) {
        m.st = S(0x654a34, M_WOOD, 0.86f);
        m.X = X0 * mTrans(vec3{0.0f, 1.548f, 0.862f * s}) * mQuat(qaxis(vec3{0, 1, 0}, r.r(-0.1f, 0.1f)));
        m.ball(vec3{0, 0, 0}, vec3{0.040f, 0.040f, 0.036f}, 7, 4);
        m.st = S(0x3a3632, M_METAL, 0.55f, 0.0f, 0.7f);
        m.X = X0 * mTrans(vec3{0.0f, 1.572f, 0.30f * s});
        m.box(vec3{0, 0, 0}, vec3{0.030f, 0.016f, 0.022f});
    }

    auto stone = [&](float x, float y, float z, float rx, float ry, float rz, int col, int seg, int rings, float yaw, float tilt) {
        m.st = S(col, M_STONE, 0.84f + r.r(0.0f, 0.1f));
        m.X = X0 * mTrans(vec3{x, y, z}) * mQuat(qaxis(vec3{0, 1, 0}, yaw)) * mQuat(qaxis(vec3{1, 0, 0}, tilt));
        m.ball(vec3{0, 0, 0}, vec3{rx, ry, rz}, seg, rings);
    };
    stone(0.135f, 0.064f, 0.735f, 0.105f, 0.082f, 0.115f, stoneCols[r.i(5)], 8, 4, 0.5f, 0.15f);
    stone(-0.118f, 0.066f, 0.720f, 0.108f, 0.085f, 0.100f, stoneCols[r.i(5)], 8, 4, -0.6f, 0.18f);
    stone(0.112f, 0.058f, 0.565f, 0.082f, 0.070f, 0.072f, stoneCols[r.i(5)], 7, 4, 1.1f, -0.15f);
    stone(0.128f, 0.068f, -0.725f, 0.100f, 0.088f, 0.105f, stoneCols[r.i(5)], 8, 4, -0.4f, 0.18f);
    stone(-0.118f, 0.062f, -0.730f, 0.106f, 0.080f, 0.112f, stoneCols[r.i(5)], 8, 4, 0.8f, -0.18f);
    stone(0.105f, 0.050f, -0.575f, 0.078f, 0.062f, 0.075f, stoneCols[r.i(5)], 7, 4, -1.0f, 0.15f);
    stone(0.100f, 0.042f, 0.015f, 0.072f, 0.052f, 0.085f, stoneCols[r.i(5)], 7, 4, 0.3f, 0.12f);
    stone(0.045f, 0.023f, 0.815f, 0.034f, 0.028f, 0.038f, stoneCols[r.i(5)], 6, 3, 0.6f, 0.10f);
    stone(-0.205f, 0.024f, 0.700f, 0.030f, 0.027f, 0.034f, stoneCols[r.i(5)], 6, 3, -0.4f, 0.12f);
    stone(-0.030f, 0.022f, -0.805f, 0.035f, 0.025f, 0.038f, stoneCols[r.i(5)], 6, 3, 0.9f, 0.10f);
    stone(0.222f, 0.020f, -0.680f, 0.030f, 0.023f, 0.032f, stoneCols[r.i(5)], 6, 3, -0.7f, 0.12f);
    m.X = X0;
}

static void dsWell(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsWell>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);
    const unsigned sc[4] = {0x706B62u, 0x7C766Bu, 0x625E57u, 0x686B5Du};
    for (int c = 0; c < 3; ++c) {
        for (int i = 0; i < 12; ++i) {
            const float a = (i + (c == 1 ? 0.5f : 0.0f) + r.r(-0.004f, 0.004f)) * (TAU / 12.0f);
            const float rad = 0.518f + r.r(-0.003f, 0.003f);
            const float hw = 0.172f + r.r(-0.002f, 0.002f);
            const float hh = c == 0 ? r.r(0.131f, 0.136f) : (c == 1 ? r.r(0.136f, 0.139f) : r.r(0.132f, 0.1355f));
            const float y = c == 0 ? hh : (c == 1 ? 0.396f : 0.662f);
            const float hr = 0.103f + r.r(-0.002f, 0.002f);
            m.st = S(sc[(i * 3 + c + r.i(4)) & 3], ((i + c) & 1) ? M_ROCK : M_STONE, 0.84f + r.r(0.0f, 0.11f));
            m.X = X0 * mTrans(vec3{std::cos(a) * rad, y, std::sin(a) * rad})
                    * mQuat(qaxis(vec3{0, 1, 0}, -a))
                    * mQuat(qaxis(vec3{0, 0, 1}, r.r(-0.008f, 0.008f)));
            m.box(vec3{0, 0, 0}, vec3{hr, hh, hw});
        }
    }
    for (int i = 0; i < 8; ++i) {
        const float a = (i + 0.35f + r.r(-0.05f, 0.05f)) * (TAU / 8.0f);
        m.st = S(sc[(i + 1) & 3], M_ROCK, 0.88f + r.r(0.0f, 0.08f));
        m.X = X0 * mTrans(vec3{std::cos(a) * 0.592f, 0.066f, std::sin(a) * 0.592f})
                * mQuat(qaxis(vec3{0, 1, 0}, -a));
        m.box(vec3{0, 0, 0}, vec3{0.043f + r.r(-0.002f, 0.002f), 0.068f, 0.078f + r.r(-0.004f, 0.004f)});
    }
    for (int s = -1; s <= 1; s += 2) {
        const float pz = s * 0.50f;
        m.st = S(0x5F5B54, M_STONE, 0.87f);
        m.X = X0 * mTrans(vec3{0.0f, 0.822f, pz});
        m.box(vec3{0, 0, 0}, vec3{0.086f, 0.032f, 0.086f});
        m.st = S(0x6B4A2F, M_WOOD, 0.77f);
        m.X = X0 * mTrans(vec3{0.0f, 1.205f, pz});
        m.box(vec3{0, 0, 0}, vec3{0.066f, 0.365f, 0.066f});
        m.X = X0 * mTrans(vec3{0.0f, 1.8475f, pz});
        m.box(vec3{0, 0, 0}, vec3{0.058f, 0.2875f, 0.058f});
        m.st = S(0x5A3E27, M_WOOD, 0.82f);
        m.X = X0 * mTrans(vec3{0.0f, 0.868f, pz});
        m.box(vec3{0, 0, 0}, vec3{0.083f, 0.036f, 0.083f});
        m.X = X0 * mTrans(vec3{0.0f, 1.572f, pz});
        m.box(vec3{0, 0, 0}, vec3{0.077f, 0.026f, 0.077f});
        m.st = S(0x3E3C39, M_METAL, 0.55f, 0.0f, 0.82f);
        m.X = X0 * mTrans(vec3{0.0f, 1.12f, pz});
        m.box(vec3{0, 0, 0}, vec3{0.071f, 0.018f, 0.071f});
        m.X = X0 * mTrans(vec3{0.0f, 1.77f, pz});
        m.box(vec3{0, 0, 0}, vec3{0.063f, 0.018f, 0.063f});
        m.st = S(0x4A4743, M_METAL, 0.58f, 0.0f, 0.80f);
        m.X = X0 * mTrans(vec3{0.071f, 1.12f, pz});
        m.box(vec3{0, 0, 0}, vec3{0.008f, 0.012f, 0.012f});
        m.X = X0 * mTrans(vec3{0.0f, 1.12f, pz + s * 0.071f});
        m.box(vec3{0, 0, 0}, vec3{0.012f, 0.012f, 0.008f});
        m.X = X0 * mTrans(vec3{0.063f, 1.77f, pz});
        m.box(vec3{0, 0, 0}, vec3{0.008f, 0.012f, 0.012f});
        m.X = X0 * mTrans(vec3{0.0f, 1.77f, pz + s * 0.063f});
        m.box(vec3{0, 0, 0}, vec3{0.012f, 0.012f, 0.008f});
    }
    m.st = S(0x573C25, M_WOOD, 0.80f);
    m.X = X0 * mTrans(vec3{0.0f, 2.180f, 0.0f});
    m.box(vec3{0, 0, 0}, vec3{0.055f, 0.050f, 0.680f});
    for (int s = -1; s <= 1; s += 2) {
        m.st = S(0x5E422A, M_WOOD, 0.82f);
        m.X = X0 * mTrans(vec3{0.0f, 2.02f, s * 0.565f}) * mQuat(qaxis(vec3{1, 0, 0}, s * 0.60f));
        m.box(vec3{0, 0, 0}, vec3{0.032f, 0.126f, 0.024f});
    }
    m.X = X0 * mTrans(vec3{0.0f, 1.36f, 0.0f});
    m.st = S(0x6A492D, M_WOOD, 0.74f);
    m.cyl(vec3{0, 0, -0.605f}, vec3{0, 0, 0.610f}, 0.054f, 0.054f, 14, true);
    m.st = S(0x44423F, M_METAL, 0.55f, 0.0f, 0.85f);
    m.cyl(vec3{0, 0, -0.352f}, vec3{0, 0, -0.318f}, 0.059f, 0.059f, 12, true);
    m.cyl(vec3{0, 0, 0.318f}, vec3{0, 0, 0.352f}, 0.059f, 0.059f, 12, true);
    for (int s = -1; s <= 1; s += 2) {
        m.st = S(0x513925, M_WOOD, 0.82f);
        m.X = X0 * mTrans(vec3{0.0f, 1.36f, s * 0.584f});
        m.box(vec3{0, 0, 0}, vec3{0.095f, 0.082f, 0.022f});
        m.st = S(0x403E3B, M_METAL, 0.56f, 0.0f, 0.82f);
        m.X = X0 * mTrans(vec3{0.0f, 1.452f, s * 0.584f});
        m.box(vec3{0, 0, 0}, vec3{0.085f, 0.010f, 0.026f});
        for (int k = -1; k <= 1; k += 2) {
            m.X = X0 * mTrans(vec3{0.095f, 1.36f + k * 0.042f, s * 0.584f});
            m.box(vec3{0, 0, 0}, vec3{0.007f, 0.010f, 0.010f});
        }
    }
    m.X = X0 * mTrans(vec3{0.0f, 1.36f, 0.0f});
    m.st = S(0x3E3C39, M_METAL, 0.54f, 0.0f, 0.85f);
    m.cyl(vec3{0, 0, -0.622f}, vec3{0, 0, -0.598f}, 0.068f, 0.068f, 12, true);
    m.cyl(vec3{0, 0, 0.602f}, vec3{0, 0, 0.638f}, 0.075f, 0.075f, 12, true);
    m.X = X0 * mTrans(vec3{0.0f, 1.36f, -0.630f});
    m.box(vec3{0, 0, 0}, vec3{0.026f, 0.026f, 0.008f});
    const float cb = 0.25f;
    const float cc = std::cos(cb), ss = std::sin(cb);
    m.st = S(0x454340, M_METAL, 0.55f, 0.0f, 0.86f);
    m.X = X0 * mTrans(vec3{0.145f * cc, 1.36f + 0.145f * ss, 0.644f}) * mQuat(qaxis(vec3{0, 0, 1}, cb));
    m.box(vec3{0, 0, 0}, vec3{0.160f, 0.023f, 0.016f});
    m.X = X0 * mTrans(vec3{0.050f * cc, 1.36f + 0.050f * ss, 0.644f}) * mQuat(qaxis(vec3{0, 0, 1}, cb));
    m.box(vec3{0, 0, 0}, vec3{0.015f, 0.032f, 0.020f});
    m.X = X0 * mTrans(vec3{0.296f, 1.435f, 0.0f});
    m.st = S(0x4A4744, M_METAL, 0.58f, 0.0f, 0.82f);
    m.cyl(vec3{0, 0, 0.635f}, vec3{0, 0, 0.672f}, 0.028f, 0.027f, 10, true);
    m.st = S(0x7A5A38, M_WOOD, 0.70f);
    m.cyl(vec3{0, 0, 0.668f}, vec3{0, 0, 0.800f}, 0.024f, 0.025f, 10, true);
    m.st = S(0x4A4744, M_METAL, 0.56f, 0.0f, 0.84f);
    m.cyl(vec3{0, 0, 0.797f}, vec3{0, 0, 0.815f}, 0.029f, 0.027f, 10, true);
    std::vector<vec3> coil;
    for (int i = 0; i < 26; ++i) {
        const float u = (float)i / 25.0f;
        const float a = -PI * 0.5f - 3.5f * TAU * (1.0f - u);
        const float zz = -0.064f + 0.128f * u;
        coil.push_back(vec3{std::cos(a) * 0.066f, 1.36f + std::sin(a) * 0.066f, zz});
    }
    m.st = S(0x8B7956, M_CLOTH, 0.93f);
    m.X = X0;
    m.tube(coil, 0.014f, 6);
    std::vector<vec3> hang;
    hang.push_back(vec3{0.0f, 1.294f, 0.064f});
    hang.push_back(vec3{0.0f, 1.250f, 0.046f});
    hang.push_back(vec3{0.0f, 1.190f, 0.020f});
    hang.push_back(vec3{0.0f, 1.110f, 0.006f});
    hang.push_back(vec3{0.0f, 1.022f, 0.0f});
    m.tube(hang, 0.0135f, 6);
    m.st = S(0x827251, M_CLOTH, 0.94f);
    m.X = X0 * mTrans(vec3{0.0f, 1.025f, 0.0f});
    m.ball(vec3{0, 0, 0}, vec3{0.028f, 0.024f, 0.028f}, 8, 5);
    m.st = S(0x59402A, M_WOOD, 0.81f);
    m.X = X0 * mTrans(vec3{0.0f, 0.633f, 0.0f});
    m.cyl(vec3{0, -0.015f, 0}, vec3{0, 0.015f, 0}, 0.131f, 0.130f, 14, true);
    const unsigned wc[3] = {0x7B5836u, 0x6C4C2Fu, 0x87633Du};
    for (int i = 0; i < 10; ++i) {
        const float a = (i + 0.5f) * (TAU / 10.0f);
        m.st = S(wc[r.i(3)], M_WOOD, 0.74f + r.r(0.0f, 0.07f));
        m.X = X0 * mTrans(vec3{std::cos(a) * 0.138f, 0.760f, std::sin(a) * 0.138f})
                * mQuat(qaxis(vec3{0, 1, 0}, -a))
                * mQuat(qaxis(vec3{0, 0, 1}, -0.10f));
        m.box(vec3{0, 0, 0}, vec3{0.015f, 0.142f, 0.046f});
    }
    m.st = S(0x403E3B, M_METAL, 0.56f, 0.0f, 0.84f);
    m.X = X0 * mTrans(vec3{0.0f, 0.692f, 0.0f});
    m.cyl(vec3{0, -0.017f, 0}, vec3{0, 0.017f, 0}, 0.146f, 0.149f, 14, false);
    m.X = X0 * mTrans(vec3{0.0f, 0.862f, 0.0f});
    m.cyl(vec3{0, -0.017f, 0}, vec3{0, 0.017f, 0}, 0.163f, 0.1665f, 14, false);
    for (int k = 0; k < 2; ++k) {
        const float hy = k == 0 ? 0.692f : 0.862f;
        const float hr = k == 0 ? 0.149f : 0.166f;
        for (int j = 0; j < 5; ++j) {
            const float a = (j + 0.35f) * (TAU / 5.0f);
            m.X = X0 * mTrans(vec3{std::cos(a) * hr, hy, std::sin(a) * hr})
                    * mQuat(qaxis(vec3{0, 1, 0}, -a));
            m.box(vec3{0, 0, 0}, vec3{0.007f, 0.011f, 0.011f});
        }
    }
    for (int s = -1; s <= 1; s += 2) {
        m.X = X0 * mTrans(vec3{s * 0.166f, 0.882f, 0.0f});
        m.box(vec3{0, 0, 0}, vec3{0.016f, 0.038f, 0.020f});
        m.X = X0 * mTrans(vec3{s * 0.181f, 0.885f, 0.0f});
        m.box(vec3{0, 0, 0}, vec3{0.008f, 0.010f, 0.010f});
    }
    std::vector<vec3> bail;
    bail.push_back(vec3{-0.166f, 0.893f, 0.0f});
    bail.push_back(vec3{-0.152f, 0.942f, 0.0f});
    bail.push_back(vec3{-0.092f, 0.996f, 0.0f});
    bail.push_back(vec3{0.0f, 1.022f, 0.0f});
    bail.push_back(vec3{0.092f, 0.996f, 0.0f});
    bail.push_back(vec3{0.152f, 0.942f, 0.0f});
    bail.push_back(vec3{0.166f, 0.893f, 0.0f});
    m.tube(bail, 0.010f, 6);
    const float ro = 0.56f;
    const float rca = std::cos(ro), rsa = std::sin(ro);
    const vec3 apex{0.0f, 2.225f, 0.0f};
    const unsigned rc[5] = {0x6C5B49u, 0x78654Eu, 0x5E5141u, 0x6E5E4Cu, 0x62614Cu};
    for (int sd = -1; sd <= 1; sd += 2) {
        const float phi = sd > 0 ? -ro : (PI + ro);
        const vec3 dv{rca * sd, -rsa, 0.0f};
        const vec3 nv{rsa * sd, rca, 0.0f};
        m.st = S(0x5B3F28, M_WOOD, 0.80f);
        for (int k = 0; k < 3; ++k) {
            const float z = -0.50f + 0.50f * k;
            m.X = X0 * mTrans(vec3{apex.x + dv.x * 0.40f - nv.x * 0.026f,
                                   apex.y + dv.y * 0.40f - nv.y * 0.026f, z})
                    * mQuat(qaxis(vec3{0, 0, 1}, phi));
            m.box(vec3{0, 0, 0}, vec3{0.415f, 0.026f, 0.024f});
        }
        for (int k = 0; k < 3; ++k) {
            const float t = 0.20f + 0.25f * k;
            m.X = X0 * mTrans(vec3{apex.x + dv.x * t + nv.x * 0.015f,
                                   apex.y + dv.y * t + nv.y * 0.015f, 0.0f})
                    * mQuat(qaxis(vec3{0, 0, 1}, phi));
            m.box(vec3{0, 0, 0}, vec3{0.022f, 0.015f, 0.673f});
        }
        m.X = X0 * mTrans(vec3{apex.x + dv.x * 0.80f - nv.x * 0.022f,
                               apex.y + dv.y * 0.80f - nv.y * 0.022f, 0.0f})
                * mQuat(qaxis(vec3{0, 0, 1}, phi));
        m.box(vec3{0, 0, 0}, vec3{0.022f, 0.045f, 0.675f});
        for (int g = -1; g <= 1; g += 2) {
            m.X = X0 * mTrans(vec3{apex.x + dv.x * 0.39f - nv.x * 0.014f,
                                   apex.y + dv.y * 0.39f - nv.y * 0.014f, g * 0.676f})
                    * mQuat(qaxis(vec3{0, 0, 1}, phi));
            m.box(vec3{0, 0, 0}, vec3{0.405f, 0.045f, 0.012f});
        }
        for (int k = 0; k < 4; ++k) {
            const float off = 0.052f - 0.004f * k;
            const float tb = 0.115f + 0.19f * k;
            for (int j = 0; j < 8; ++j) {
                const float tt = tb + r.r(-0.004f, 0.004f);
                const float zz = -0.595f + 0.17f * j + r.r(-0.006f, 0.006f);
                m.st = S(rc[r.i(5)], M_WOOD, 0.84f + r.r(0.0f, 0.08f));
                m.X = X0 * mTrans(vec3{apex.x + dv.x * tt + nv.x * off,
                                       apex.y + dv.y * tt + nv.y * off, zz})
                        * mQuat(qaxis(vec3{0, 0, 1}, phi))
                        * mQuat(qaxis(vec3{0, 1, 0}, r.r(-0.025f, 0.025f)))
                        * mQuat(qaxis(vec3{1, 0, 0}, r.r(-0.028f, 0.028f)));
                m.box(vec3{0, 0, 0}, vec3{0.118f + r.r(-0.004f, 0.004f), 0.010f, 0.087f + r.r(-0.004f, 0.006f)});
            }
        }
        for (int j = 0; j < 7; ++j) {
            const float zz = -0.68f + (j + 0.5f) * (1.36f / 7.0f);
            const float tt = 0.064f + r.r(-0.003f, 0.003f);
            const float off = 0.060f + r.r(-0.001f, 0.001f);
            m.st = S(rc[(j + (sd > 0 ? 1 : 2)) % 5], M_WOOD, 0.86f + r.r(0.0f, 0.05f));
            m.X = X0 * mTrans(vec3{apex.x + dv.x * tt + nv.x * off,
                                   apex.y + dv.y * tt + nv.y * off, zz})
                    * mQuat(qaxis(vec3{0, 0, 1}, phi))
                    * mQuat(qaxis(vec3{0, 1, 0}, r.r(-0.015f, 0.015f)));
            m.box(vec3{0, 0, 0}, vec3{0.066f + r.r(-0.004f, 0.004f), 0.012f, 0.100f});
        }
    }
    m.st = S(0x4E3724, M_WOOD, 0.82f);
    m.X = X0 * mTrans(vec3{0.0f, 2.281f, 0.0f});
    m.box(vec3{0, 0, 0}, vec3{0.038f, 0.012f, 0.672f});
    m.X = X0;
}

static void dsSwingSet(MB &m)
{
  if (NightMesh::append<grid_placed_dsSwingSet>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(123);

    const float zFrame = 1.14f;
    const float footX = 0.88f;
    const float footY = 0.05f;
    const float apexY = 1.985f;
    const float beamY = 2.03f;
    const float seatY = 0.54f;

    m.st = S(0x3C7A63, M_CARPAINT, 0.52f, 0.f, 0.25f);
    m.cyl(vec3{0.f, beamY, -1.265f}, vec3{0.f, beamY, 1.265f}, 0.048f, 0.048f, 12, true);

    m.st = S(0x5C6467, M_METAL, 0.55f, 0.f, 0.65f);
    for (int s = -1; s <= 1; s += 2)
        m.cyl(vec3{0.f, beamY, (float)s * 1.262f}, vec3{0.f, beamY, (float)s * 1.296f}, 0.057f, 0.050f, 10, true);

    for (int sz = -1; sz <= 1; sz += 2) {
        float zf = (float)sz * zFrame;
        vec3 apex{0.f, apexY, zf};

        m.st = S(0x4A5357, M_METAL, 0.60f, 0.f, 0.40f);
        m.cyl(vec3{-footX, 0.045f, zf}, vec3{footX, 0.045f, zf}, 0.026f, 0.026f, 8, true);

        m.st = S(0x33695A, M_CARPAINT, 0.62f, 0.f, 0.12f);
        for (int bi = 0; bi < 2; ++bi) {
            float y = bi == 0 ? 0.50f : 1.00f;
            float t = (y - footY) / (apexY - footY);
            float xb = footX * (1.f - t) + 0.01f;
            float br = bi == 0 ? 0.028f : 0.024f;
            m.cyl(vec3{-xb, y, zf}, vec3{xb, y, zf}, br, br, 8, true);
        }

        for (int sx = -1; sx <= 1; sx += 2) {
            vec3 foot{(float)sx * footX, footY, zf};
            m.st = S(0x3C7A63, M_CARPAINT, 0.52f, 0.f, 0.25f);
            m.cyl(foot, apex, 0.046f, 0.038f, 10, true);

            m.st = S(0x26282A, M_RUBBER, 0.88f, 0.f, 0.f);
            float pr = 0.070f + r.r(-0.004f, 0.004f);
            m.cyl(vec3{foot.x, 0.f, zf}, vec3{foot.x, 0.06f, zf}, pr, pr * 0.93f, 8, true);

            m.st = S(0x7A4A2C, M_METAL, 0.82f, 0.f, 0.25f);
            float tb = r.r(0.06f, 0.22f);
            vec3 pa = lerp(foot, apex, tb);
            vec3 pb = lerp(foot, apex, tb + 0.03f);
            float rb = lerp(0.046f, 0.038f, tb) + 0.005f;
            m.cyl(pa, pb, rb, rb, 8, true);
        }

        m.st = S(0x4E585B, M_METAL, 0.58f, 0.f, 0.55f);
        m.cyl(vec3{0.f, beamY, zf - 0.058f}, vec3{0.f, beamY, zf + 0.058f}, 0.064f, 0.064f, 10, true);

        m.st = S(0x3F4548, M_METAL, 0.60f, 0.f, 0.60f);
        m.cyl(vec3{-0.072f, beamY, zf}, vec3{0.072f, beamY, zf}, 0.011f, 0.011f, 6, true);
    }

    float cz[4] = {-0.83f, -0.41f, 0.41f, 0.83f};

    for (int i = 0; i < 4; ++i) {
        float zc = cz[i];
        float hl = 0.05f + r.r(-0.004f, 0.004f);
        m.st = S(0x7E868B, M_METAL, 0.52f, 0.f, 0.72f);
        m.cyl(vec3{0.f, beamY, zc - hl}, vec3{0.f, beamY, zc + hl}, 0.058f, 0.058f, 8, true);
        m.st = S(0x3F4548, M_METAL, 0.60f, 0.f, 0.60f);
        m.cyl(vec3{-0.064f, beamY, zc}, vec3{0.064f, beamY, zc}, 0.011f, 0.011f, 6, true);
    }

    m.st = S(0x80888D, M_METAL, 0.50f, 0.f, 0.75f);
    for (int ci = 0; ci < 4; ++ci) {
        float zc = cz[ci];
        for (int li = 0; li < 9; ++li) {
            float cy = 1.896f - (float)li * 0.155f;
            bool alongX = (li % 2 == 0);
            std::vector<vec3> pts;
            pts.reserve(7);
            for (int k = 0; k <= 6; ++k) {
                float a = (float)k * (float)TAU / 6.f;
                float ly = 0.0695f * std::cos(a);
                float lw = 0.022f * std::sin(a);
                if (alongX) pts.push_back(vec3{lw, cy + ly, zc});
                else pts.push_back(vec3{0.f, cy + ly, zc + lw});
            }
            m.tube(pts, 0.0105f, 5);
        }
    }

    for (int s = -1; s <= 1; s += 2) {
        float sZ = (float)s * 0.62f;
        m.st = S(0x9A6B40, M_WOOD, 0.70f, 0.f, 0.f);
        for (int j = -1; j <= 1; ++j) {
            float pz = sZ + (float)j * 0.14f;
            float hw = 0.068f + r.r(-0.003f, 0.003f);
            float hx = 0.115f + r.r(-0.004f, 0.004f);
            float py = seatY + r.r(-0.002f, 0.002f);
            m.box(vec3{0.f, py, pz}, vec3{hx, 0.018f, hw});
        }
        m.st = S(0x7E868B, M_METAL, 0.52f, 0.f, 0.72f);
        for (int j = -1; j <= 1; j += 2)
            m.box(vec3{0.f, 0.545f, sZ + (float)j * 0.215f}, vec3{0.118f, 0.012f, 0.022f});
        m.st = S(0x4A5154, M_METAL, 0.58f, 0.f, 0.60f);
        for (int j = -1; j <= 1; j += 2) {
            float bz = sZ + (float)j * 0.21f;
            m.cyl(vec3{-0.036f, 0.563f, bz}, vec3{0.036f, 0.563f, bz}, 0.015f, 0.015f, 6, true);
        }
    }

    m.X = X0;
}

static void dsLawnMower(MB &m) {
  if (NightMesh::append<grid_placed_dsLawnMower>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(123);
    const float wy = 0.112f;

    m.st = S(0xB01E1E, M_CARPAINT, 0.50f, 0.0f, 0.25f);
    m.roundBox(vec3{0.40f, 0.155f, 0.0f}, vec3{0.32f, 0.048f, 0.205f}, 0.030f);
    m.st = S(0xA51B1B, M_CARPAINT, 0.54f, 0.0f, 0.25f);
    m.roundBox(vec3{0.40f, 0.098f, 0.0f}, vec3{0.305f, 0.058f, 0.198f}, 0.014f);
    m.st = S(0x585B5F, M_METAL, 0.62f, 0.0f, 0.65f);
    m.box(vec3{0.40f, 0.044f, 0.0f}, vec3{0.309f, 0.006f, 0.200f});
    m.st = S(0x8E1717, M_CARPAINT, 0.52f, 0.0f, 0.25f);
    m.roundBox(vec3{0.37f, 0.207f, 0.158f}, vec3{0.20f, 0.008f, 0.022f}, 0.006f);
    m.roundBox(vec3{0.37f, 0.207f, -0.158f}, vec3{0.20f, 0.008f, 0.022f}, 0.006f);

    m.st = S(0x9EA2A6, M_METAL, 0.50f, 0.0f, 0.80f);
    for (int i = 0; i < 4; ++i) {
        float bx = (i < 2) ? 0.17f : 0.68f;
        float bz = (i % 2 == 0) ? -0.17f : 0.17f;
        m.cyl(vec3{bx, 0.201f, bz}, vec3{bx, 0.214f, bz}, 0.008f, 0.007f, 8, true);
    }

    m.st = S(0x7B4A2C, M_METAL, 0.90f, 0.0f, 0.20f);
    for (int i = 0; i < 7; ++i) {
        float sx = r.r(0.14f, 0.66f);
        float sy = r.r(0.07f, 0.125f);
        float hx = r.r(0.010f, 0.030f);
        float hy = r.r(0.008f, 0.018f);
        float side = r.chance(0.5f) ? 1.0f : -1.0f;
        m.box(vec3{sx, sy, side * 0.1995f}, vec3{hx, hy, 0.003f});
    }
    for (int i = 0; i < 3; ++i) {
        float sx = r.r(0.59f, 0.67f);
        float sz = (r.chance(0.5f) ? 1.0f : -1.0f) * r.r(0.135f, 0.165f);
        m.box(vec3{sx, 0.2045f, sz}, vec3{r.r(0.010f, 0.020f), 0.003f, r.r(0.006f, 0.010f)});
    }

    m.st = S(0x8A1616, M_CARPAINT, 0.55f, 0.0f, 0.20f);
    m.roundBox(vec3{0.005f, 0.220f, 0.0f}, vec3{0.100f, 0.070f, 0.085f}, 0.018f);

    m.st = S(0x303236, M_METAL, 0.60f, 0.0f, 0.70f);
    m.box(vec3{0.40f, 0.210f, 0.0f}, vec3{0.13f, 0.014f, 0.13f});
    m.cyl(vec3{0.40f, 0.218f, 0.0f}, vec3{0.40f, 0.30f, 0.0f}, 0.105f, 0.105f, 16, true);
    m.st = S(0x3A3C40, M_METAL, 0.58f, 0.0f, 0.72f);
    m.cyl(vec3{0.40f, 0.28f, 0.0f}, vec3{0.40f, 0.45f, 0.0f}, 0.094f, 0.094f, 16, true);
    for (int i = 0; i < 8; ++i) {
        float fy = 0.285f + float(i) * 0.022f;
        float fr = r.r(0.120f, 0.127f);
        m.cyl(vec3{0.40f, fy - 0.0035f, 0.0f}, vec3{0.40f, fy + 0.0035f, 0.0f}, fr, fr, 12, true);
    }
    m.st = S(0x484B50, M_METAL, 0.55f, 0.0f, 0.75f);
    m.roundBox(vec3{0.40f, 0.455f, 0.0f}, vec3{0.090f, 0.026f, 0.090f}, 0.014f);

    m.st = S(0x24262B, M_PLAIN, 0.58f, 0.0f, 0.0f);
    m.cyl(vec3{0.40f, 0.472f, 0.0f}, vec3{0.40f, 0.512f, 0.0f}, 0.084f, 0.084f, 18, true);
    m.ball(vec3{0.40f, 0.512f, 0.0f}, vec3{0.070f, 0.021f, 0.070f}, 14, 7);
    m.st = S(0x1B1D21, M_PLAIN, 0.62f, 0.0f, 0.0f);
    for (int i = 0; i < 4; ++i) {
        float a = 0.35f + float(i) * (TAU / 4.0f);
        m.X = X0 * mTrans(vec3{0.40f, 0.533f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, a));
        m.box(vec3{0.045f, 0.0f, 0.0f}, vec3{0.018f, 0.005f, 0.006f});
    }
    m.X = X0;
    m.st = S(0x8E9196, M_METAL, 0.50f, 0.0f, 0.80f);
    m.cyl(vec3{0.40f, 0.530f, 0.0f}, vec3{0.40f, 0.552f, 0.0f}, 0.023f, 0.021f, 10, true);

    m.st = S(0x7C7F84, M_METAL, 0.50f, 0.0f, 0.80f);
    m.cyl(vec3{0.478f, 0.455f, 0.066f}, vec3{0.478f, 0.494f, 0.066f}, 0.011f, 0.011f, 8, true);
    m.st = S(0xE2DCCD, M_PLAIN, 0.50f, 0.0f, 0.0f);
    m.cyl(vec3{0.478f, 0.492f, 0.066f}, vec3{0.478f, 0.523f, 0.066f}, 0.0095f, 0.0095f, 8, true);
    m.st = S(0x1E1F22, M_RUBBER, 0.88f, 0.0f, 0.0f);
    m.cyl(vec3{0.478f, 0.520f, 0.066f}, vec3{0.478f, 0.536f, 0.066f}, 0.0115f, 0.0105f, 8, true);
    m.tube(std::vector<vec3>{vec3{0.478f, 0.532f, 0.066f}, vec3{0.470f, 0.545f, 0.050f}, vec3{0.450f, 0.523f, 0.030f}}, 0.0045f, 6);

    m.st = S(0xC7B688, M_CLOTH, 0.92f, 0.0f, 0.0f);
    m.tube(std::vector<vec3>{vec3{0.341f, 0.502f, 0.060f}, vec3{0.315f, 0.521f, 0.086f}, vec3{0.278f, 0.531f, 0.105f}, vec3{0.245f, 0.532f, 0.115f}}, 0.005f, 8);
    m.st = S(0x25262A, M_PLAIN, 0.78f, 0.0f, 0.0f);
    m.cyl(vec3{0.245f, 0.532f, 0.062f}, vec3{0.245f, 0.532f, 0.168f}, 0.009f, 0.009f, 8, true);

    m.st = S(0x2B2D31, M_PLAIN, 0.56f, 0.0f, 0.12f);
    m.roundBox(vec3{0.62f, 0.265f, 0.0f}, vec3{0.09f, 0.062f, 0.10f}, 0.026f);
    m.st = S(0x4A4D52, M_METAL, 0.55f, 0.0f, 0.80f);
    m.box(vec3{0.555f, 0.265f, 0.0f}, vec3{0.008f, 0.064f, 0.102f});
    m.box(vec3{0.685f, 0.265f, 0.0f}, vec3{0.008f, 0.064f, 0.102f});
    m.st = S(0xD3A126, M_PLAIN, 0.50f, 0.0f, 0.10f);
    m.cyl(vec3{0.62f, 0.322f, 0.0f}, vec3{0.62f, 0.352f, 0.0f}, 0.032f, 0.030f, 14, true);
    m.box(vec3{0.62f, 0.356f, 0.0f}, vec3{0.024f, 0.006f, 0.010f});
    m.st = S(0x1E1F22, M_RUBBER, 0.90f, 0.0f, 0.0f);
    m.tube(std::vector<vec3>{vec3{0.537f, 0.286f, 0.050f}, vec3{0.522f, 0.302f, 0.082f}, vec3{0.505f, 0.322f, 0.110f}, vec3{0.494f, 0.338f, 0.138f}}, 0.006f, 6);

    m.st = S(0x2A2B2E, M_PLAIN, 0.68f, 0.0f, 0.0f);
    m.roundBox(vec3{0.43f, 0.360f, 0.155f}, vec3{0.070f, 0.055f, 0.040f}, 0.016f);
    m.st = S(0x3B3D41, M_PLAIN, 0.62f, 0.0f, 0.0f);
    m.box(vec3{0.43f, 0.418f, 0.157f}, vec3{0.062f, 0.007f, 0.033f});
    m.st = S(0x8E9196, M_METAL, 0.50f, 0.0f, 0.80f);
    m.cyl(vec3{0.43f, 0.420f, 0.158f}, vec3{0.43f, 0.443f, 0.158f}, 0.008f, 0.007f, 8, true);
    m.box(vec3{0.43f, 0.437f, 0.158f}, vec3{0.026f, 0.004f, 0.006f});

    m.st = S(0x5B3F31, M_METAL, 0.84f, 0.0f, 0.45f);
    m.cyl(vec3{0.44f, 0.30f, -0.092f}, vec3{0.44f, 0.30f, -0.160f}, 0.014f, 0.014f, 10, true);
    m.roundBox(vec3{0.47f, 0.295f, -0.162f}, vec3{0.075f, 0.038f, 0.032f}, 0.012f);
    m.st = S(0x483E36, M_METAL, 0.80f, 0.0f, 0.55f);
    m.cyl(vec3{0.541f, 0.286f, -0.163f}, vec3{0.578f, 0.258f, -0.178f}, 0.012f, 0.011f, 10, true);
    m.st = S(0x8B8E92, M_METAL, 0.50f, 0.0f, 0.85f);
    m.box(vec3{0.47f, 0.339f, -0.162f}, vec3{0.060f, 0.006f, 0.028f});
    m.cyl(vec3{0.425f, 0.344f, -0.162f}, vec3{0.425f, 0.353f, -0.162f}, 0.005f, 0.005f, 6, true);
    m.cyl(vec3{0.515f, 0.344f, -0.162f}, vec3{0.515f, 0.353f, -0.162f}, 0.005f, 0.005f, 6, true);

    m.st = S(0x3D5B34, M_CLOTH, 0.92f, 0.0f, 0.0f);
    m.roundBox(vec3{-0.285f, 0.400f, 0.0f}, vec3{0.210f, 0.185f, 0.185f}, 0.055f);
    m.st = S(0x314A2A, M_CLOTH, 0.94f, 0.0f, 0.0f);
    m.roundBox(vec3{-0.330f, 0.586f, 0.0f}, vec3{0.120f, 0.012f, 0.125f}, 0.010f);
    m.box(vec3{-0.285f, 0.470f, 0.186f}, vec3{0.150f, 0.007f, 0.006f});
    m.box(vec3{-0.285f, 0.470f, -0.186f}, vec3{0.150f, 0.007f, 0.006f});
    m.box(vec3{-0.285f, 0.340f, 0.186f}, vec3{0.150f, 0.007f, 0.006f});
    m.box(vec3{-0.285f, 0.340f, -0.186f}, vec3{0.150f, 0.007f, 0.006f});
    m.tube(std::vector<vec3>{vec3{-0.330f, 0.594f, -0.060f}, vec3{-0.330f, 0.622f, -0.030f}, vec3{-0.330f, 0.625f, 0.030f}, vec3{-0.330f, 0.594f, 0.060f}}, 0.006f, 6);

    m.st = S(0x9BA0A4, M_METAL, 0.50f, 0.0f, 0.85f);
    m.tube(std::vector<vec3>{vec3{-0.44f, 0.235f, -0.155f}, vec3{-0.50f, 0.28f, -0.15f}, vec3{-0.50f, 0.52f, -0.15f}, vec3{-0.465f, 0.58f, -0.12f}, vec3{-0.465f, 0.58f, 0.12f}, vec3{-0.50f, 0.52f, 0.15f}, vec3{-0.50f, 0.28f, 0.15f}, vec3{-0.44f, 0.235f, 0.155f}}, 0.010f, 8);
    for (int s = -1; s <= 1; s += 2) {
        float sf = float(s);
        m.tube(std::vector<vec3>{vec3{-0.465f, 0.585f, sf * 0.118f}, vec3{-0.460f, 0.640f, sf * 0.170f}, vec3{-0.455f, 0.695f, sf * 0.225f}}, 0.008f, 6);
    }

    m.st = S(0x9A9EA2, M_METAL, 0.50f, 0.0f, 0.85f);
    for (int s = -1; s <= 1; s += 2) {
        float sf = float(s);
        m.tube(std::vector<vec3>{vec3{0.12f, 0.20f, sf * 0.185f}, vec3{-0.12f, 0.36f, sf * 0.225f}, vec3{-0.52f, 0.76f, sf * 0.225f}, vec3{-0.705f, 0.962f, sf * 0.215f}, vec3{-0.755f, 1.005f, sf * 0.225f}}, 0.015f, 10);
    }
    m.st = S(0x8C9094, M_METAL, 0.50f, 0.0f, 0.85f);
    m.cyl(vec3{-0.22f, 0.46f, -0.227f}, vec3{-0.22f, 0.46f, 0.227f}, 0.012f, 0.012f, 10, true);
    m.cyl(vec3{-0.755f, 1.005f, -0.225f}, vec3{-0.755f, 1.005f, 0.225f}, 0.016f, 0.016f, 12, true);
    m.st = S(0x232326, M_GRIP, 0.95f, 0.0f, 0.0f);
    m.cyl(vec3{-0.755f, 1.005f, -0.145f}, vec3{-0.755f, 1.005f, 0.145f}, 0.021f, 0.021f, 14, true);
    m.st = S(0x3A3C40, M_PLAIN, 0.65f, 0.0f, 0.0f);
    m.cyl(vec3{-0.755f, 1.005f, -0.158f}, vec3{-0.755f, 1.005f, -0.143f}, 0.023f, 0.023f, 10, true);
    m.cyl(vec3{-0.755f, 1.005f, 0.143f}, vec3{-0.755f, 1.005f, 0.158f}, 0.023f, 0.023f, 10, true);
    m.st = S(0x8C9094, M_METAL, 0.50f, 0.0f, 0.85f);
    m.cyl(vec3{-0.735f, 1.034f, -0.16f}, vec3{-0.735f, 1.034f, 0.16f}, 0.009f, 0.009f, 10, true);
    for (int s = -1; s <= 1; s += 2) {
        float sf = float(s);
        m.cyl(vec3{-0.727f, 0.981f, sf * 0.219f}, vec3{-0.735f, 1.034f, sf * 0.16f}, 0.007f, 0.007f, 8, true);
    }

    m.st = S(0x63676C, M_METAL, 0.50f, 0.0f, 0.80f);
    for (int s = -1; s <= 1; s += 2) {
        float sf = float(s);
        m.roundBox(vec3{0.115f, 0.208f, sf * 0.185f}, vec3{0.032f, 0.018f, 0.018f}, 0.007f);
    }
    m.st = S(0xA2A6AA, M_METAL, 0.50f, 0.0f, 0.85f);
    for (int s = -1; s <= 1; s += 2) {
        float sf = float(s);
        m.cyl(vec3{0.115f, 0.208f, sf * 0.200f}, vec3{0.115f, 0.208f, sf * 0.214f}, 0.010f, 0.009f, 8, true);
    }

    for (int ax = 0; ax < 2; ++ax) {
        float wx = (ax == 0) ? 0.175f : 0.605f;
        m.st = S(0x55585C, M_METAL, 0.60f, 0.0f, 0.75f);
        m.cyl(vec3{wx, wy, -0.245f}, vec3{wx, wy, 0.245f}, 0.012f, 0.012f, 10, true);
        for (int s = -1; s <= 1; s += 2) {
            float sf = float(s);
            m.st = S(0x4B4E52, M_METAL, 0.58f, 0.0f, 0.75f);
            m.cyl(vec3{wx, wy, sf * 0.196f}, vec3{wx, wy, sf * 0.212f}, 0.032f, 0.028f, 12, true);
            m.st = S(0x1C1C1E, M_RUBBER, 0.92f, 0.0f, 0.0f);
            m.cyl(vec3{wx, wy, sf * 0.207f}, vec3{wx, wy, sf * 0.263f}, 0.103f, 0.103f, 18, true);
            m.st = S(0x161618, M_RUBBER, 0.94f, 0.0f, 0.0f);
            for (int k = 0; k < 8; ++k) {
                float a = float(k) * (TAU / 8.0f) + 0.18f + r.r(-0.035f, 0.035f);
                m.X = X0 * mTrans(vec3{wx, wy, sf * 0.235f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, a));
                m.box(vec3{0.101f, 0.0f, 0.0f}, vec3{0.011f, 0.016f, 0.024f});
            }
            m.X = X0;
            m.st = S(0xA6AAAE, M_PLAIN, 0.55f, 0.0f, 0.20f);
            m.cyl(vec3{wx, wy, sf * 0.258f}, vec3{wx, wy, sf * 0.268f}, 0.060f, 0.060f, 14, true);
            m.st = S(0x34373C, M_PLAIN, 0.60f, 0.0f, 0.10f);
            m.cyl(vec3{wx, wy, sf * 0.266f}, vec3{wx, wy, sf * 0.274f}, 0.022f, 0.020f, 10, true);
            m.st = S(0x9DA1A5, M_METAL, 0.50f, 0.0f, 0.80f);
            for (int k = 0; k < 4; ++k) {
                float a = float(k) * (TAU / 4.0f) + 0.5f + r.r(-0.05f, 0.05f);
                float bx = wx + 0.040f * std::cos(a);
                float by = wy + 0.040f * std::sin(a);
                m.cyl(vec3{bx, by, sf * 0.267f}, vec3{bx, by, sf * 0.274f}, 0.0055f, 0.0055f, 6, true);
            }
        }
    }

    m.X = X0;
}

static void dsWheelbarrow(MB &m){
  if (NightMesh::append<grid_placed_dsWheelbarrow>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(5147);
    const float wx = 0.535f, wy = 0.190f;

    m.st = S(0x1A1A1D, M_RUBBER, 0.92f);
    {
        std::vector<vec3> t;
        for(int k = 0; k <= 32; k++){
            float a = TAU * k / 32.f;
            t.push_back(vec3{wx + cosf(a) * 0.14f, wy + sinf(a) * 0.14f, 0.f});
        }
        m.tube(t, 0.050f, 10);
    }
    m.st = S(0x232326, M_RUBBER, 0.88f);
    for(int k = 0; k < 24; k++){
        float a = TAU * k / 24.f;
        vec3 c{wx + cosf(a) * 0.171f, wy + sinf(a) * 0.171f, ((k & 1) ? 0.013f : -0.013f)};
        m.X = X0 * mTrans(c) * mQuat(qaxis(vec3{0.f, 0.f, 1.f}, a));
        m.box(vec3{0.f, 0.f, 0.f}, vec3{0.019f, 0.017f, 0.026f});
    }
    m.X = X0;

    m.st = S(0x989DA1, M_METAL, 0.52f, 0.f, 0.85f);
    {
        std::vector<vec3> rp;
        for(int k = 0; k <= 24; k++){
            float a = TAU * k / 24.f;
            rp.push_back(vec3{wx + cosf(a) * 0.10f, wy + sinf(a) * 0.10f, 0.f});
        }
        m.tube(rp, 0.016f, 8);
    }
    m.cyl(vec3{wx, wy, -0.052f}, vec3{wx, wy, 0.052f}, 0.036f, 0.036f, 12);
    m.cyl(vec3{wx, wy, -0.042f}, vec3{wx, wy, -0.030f}, 0.052f, 0.052f, 10);
    m.cyl(vec3{wx, wy, 0.030f}, vec3{wx, wy, 0.042f}, 0.052f, 0.052f, 10);
    for(int k = 0; k < 10; k++){
        float a = TAU * k / 10.f;
        float zs = ((k & 1) ? 1.f : -1.f);
        vec3 p0{wx + cosf(a) * 0.032f, wy + sinf(a) * 0.032f, zs * 0.036f};
        vec3 p1{wx + cosf(a) * 0.100f, wy + sinf(a) * 0.100f, zs * 0.005f};
        m.cyl(p0, p1, 0.0055f, 0.0055f, 6);
    }
    m.cyl(vec3{wx, wy, -0.116f}, vec3{wx, wy, 0.116f}, 0.012f, 0.012f, 10);
    for(int s = -1; s <= 1; s += 2){
        m.cyl(vec3{wx, wy, 0.089f * s}, vec3{wx, wy, 0.098f * s}, 0.023f, 0.023f, 10);
        m.cyl(vec3{wx, wy, 0.098f * s}, vec3{wx, wy, 0.114f * s}, 0.018f, 0.018f, 6);
    }
    {
        float av = 0.55f;
        vec3 pv{wx + cosf(av) * 0.100f, wy + sinf(av) * 0.100f, 0.010f};
        vec3 qv{wx + cosf(av) * 0.070f, wy + sinf(av) * 0.070f, 0.013f};
        m.cyl(pv, qv, 0.0045f, 0.0045f, 6);
    }

    m.st = S(0x6E7478, M_METAL, 0.58f, 0.f, 0.75f);
    for(int s = -1; s <= 1; s += 2){
        std::vector<vec3> q;
        q.push_back(vec3{0.535f, 0.190f, 0.075f * s});
        q.push_back(vec3{0.455f, 0.295f, 0.100f * s});
        q.push_back(vec3{0.120f, 0.340f, 0.135f * s});
        q.push_back(vec3{-0.220f, 0.385f, 0.168f * s});
        q.push_back(vec3{-0.500f, 0.485f, 0.168f * s});
        m.tube(q, 0.016f, 10);
        m.box(vec3{wx, 0.195f, 0.081f * s}, vec3{0.030f, 0.032f, 0.007f});
    }

    const vec3 hd = norm(vec3{-0.28f, 0.10f, 0.f});
    m.st = S(0x8B6339, M_WOOD, 0.72f);
    for(int s = -1; s <= 1; s += 2){
        vec3 p4{-0.500f, 0.485f, 0.168f * s};
        vec3 hs = p4 - hd * 0.015f;
        vec3 he = p4 + hd * 0.208f;
        vec3 ht = p4 + hd * 0.234f;
        m.cyl(hs, he, 0.023f, 0.0205f, 10);
        m.cyl(he, ht, 0.0205f, 0.011f, 10);
    }
    m.st = S(0x8C9196, M_METAL, 0.55f, 0.f, 0.8f);
    for(int s = -1; s <= 1; s += 2){
        vec3 p4{-0.500f, 0.485f, 0.168f * s};
        m.cyl(p4 - hd * 0.024f, p4 + hd * 0.024f, 0.027f, 0.026f, 10);
    }

    m.st = S(0x63696D, M_METAL, 0.60f, 0.f, 0.72f);
    for(int s = -1; s <= 1; s += 2){
        vec3 top{-0.255f, 0.3975f, 0.168f * s};
        vec3 bot{-0.300f, 0.022f, 0.182f * s};
        m.cyl(top, bot, 0.015f, 0.014f, 10);
    }
    m.cyl(vec3{-0.281f, 0.180f, -0.176f}, vec3{-0.281f, 0.180f, 0.176f}, 0.012f, 0.012f, 8);
    for(int s = -1; s <= 1; s += 2){
        m.box(vec3{-0.262f, 0.394f, 0.176f * s}, vec3{0.030f, 0.036f, 0.008f});
    }
    m.st = S(0x8A8F93, M_METAL, 0.55f, 0.f, 0.8f);
    for(int s = -1; s <= 1; s += 2){
        m.cyl(vec3{-0.262f, 0.399f, 0.178f * s}, vec3{-0.262f, 0.399f, 0.194f * s}, 0.010f, 0.010f, 6);
    }
    m.st = S(0x222224, M_RUBBER, 0.88f);
    for(int s = -1; s <= 1; s += 2){
        m.cyl(vec3{-0.300f, 0.f, 0.182f * s}, vec3{-0.300f, 0.044f, 0.182f * s}, 0.037f, 0.030f, 12);
    }

    m.st = S(0xA23A26, M_CARPAINT, 0.58f, 0.f, 0.20f);
    vec3 rim[14] = {
        vec3{-0.085f, 0.585f, -0.250f}, vec3{0.020f, 0.585f, -0.288f}, vec3{0.150f, 0.585f, -0.296f},
        vec3{0.300f, 0.585f, -0.283f}, vec3{0.440f, 0.585f, -0.225f}, vec3{0.515f, 0.585f, -0.090f},
        vec3{0.530f, 0.585f, 0.000f}, vec3{0.515f, 0.585f, 0.090f}, vec3{0.440f, 0.585f, 0.225f},
        vec3{0.300f, 0.585f, 0.283f}, vec3{0.150f, 0.585f, 0.296f}, vec3{0.020f, 0.585f, 0.288f},
        vec3{-0.085f, 0.585f, 0.250f}, vec3{-0.092f, 0.585f, 0.000f}
    };
    vec3 bot[14] = {
        vec3{0.014f, 0.372f, -0.172f}, vec3{0.075f, 0.371f, -0.184f}, vec3{0.155f, 0.372f, -0.188f},
        vec3{0.300f, 0.376f, -0.172f}, vec3{0.408f, 0.381f, -0.136f}, vec3{0.430f, 0.384f, -0.058f},
        vec3{0.438f, 0.385f, 0.000f}, vec3{0.430f, 0.384f, 0.058f}, vec3{0.408f, 0.381f, 0.136f},
        vec3{0.300f, 0.376f, 0.172f}, vec3{0.155f, 0.372f, 0.188f}, vec3{0.075f, 0.371f, 0.184f},
        vec3{0.014f, 0.372f, 0.172f}, vec3{0.004f, 0.372f, 0.000f}
    };
    vec3 mid[14];
    for(int i = 0; i < 14; i++){
        bot[i].x += r.r(-0.003f, 0.003f);
        bot[i].y += r.r(-0.002f, 0.002f);
        bot[i].z += r.r(-0.003f, 0.003f);
        vec3 mp = (rim[i] + bot[i]) * 0.5f;
        float dx = mp.x - 0.235f, dz = mp.z;
        float dl = sqrtf(dx * dx + dz * dz) + 1e-4f;
        mp.x += dx / dl * 0.012f + r.r(-0.008f, 0.008f);
        mp.z += dz / dl * 0.012f + r.r(-0.008f, 0.008f);
        mp.y += r.r(-0.010f, 0.008f);
        mid[i] = mp;
    }
    for(int i = 0; i < 14; i++){
        int j = (i + 1) % 14;
        m.quad(rim[i], rim[j], mid[j], mid[i]);
        m.quad(mid[i], mid[j], rim[j], rim[i]);
        m.quad(mid[i], mid[j], bot[j], bot[i]);
        m.quad(bot[i], bot[j], mid[j], mid[i]);
    }
    vec3 cb{0.232f, 0.3735f, 0.f};
    vec3 ib[14], jb[14];
    for(int i = 0; i < 14; i++){
        ib[i] = lerp(bot[i], cb, 0.55f);
        jb[i] = lerp(bot[i], cb, 0.82f);
    }
    for(int i = 0; i < 14; i++){
        int j = (i + 1) % 14;
        m.quad(bot[i], bot[j], ib[j], ib[i]);
        m.quad(ib[i], ib[j], bot[j], bot[i]);
        m.quad(ib[i], ib[j], jb[j], jb[i]);
        m.quad(jb[i], jb[j], ib[j], ib[i]);
    }
    m.box(vec3{0.232f, 0.371f, 0.f}, vec3{0.060f, 0.003f, 0.050f});

    m.st = S(0x8E6D57, M_METAL, 0.72f, 0.f, 0.35f);
    std::vector<vec3> path;
    for(int i = 0; i < 14; i++){
        vec3 a = rim[i], b = rim[(i + 1) % 14];
        path.push_back(a);
        path.push_back((a + b) * 0.5f);
    }
    path.push_back(rim[0]);
    m.tube(path, 0.0125f, 8);

    m.st = S(0x5E6468, M_METAL, 0.62f, 0.f, 0.70f);
    m.box(vec3{0.040f, 0.354f, 0.f}, vec3{0.018f, 0.020f, 0.150f});
    m.box(vec3{0.340f, 0.349f, 0.f}, vec3{0.016f, 0.033f, 0.126f});
    for(int s = -1; s <= 1; s += 2){
        std::vector<vec3> sp;
        sp.push_back(vec3{0.452f, 0.297f, 0.099f * s});
        sp.push_back(vec3{0.402f, 0.374f, 0.128f * s});
        m.tube(sp, 0.011f, 8);
    }
    m.st = S(0x8A8F93, M_METAL, 0.55f, 0.f, 0.80f);
    for(int s = -1; s <= 1; s += 2){
        m.cyl(vec3{0.040f, 0.355f, 0.146f * s}, vec3{0.040f, 0.355f, 0.166f * s}, 0.010f, 0.010f, 6);
        m.cyl(vec3{0.340f, 0.320f, 0.120f * s}, vec3{0.340f, 0.320f, 0.140f * s}, 0.009f, 0.009f, 6);
    }

    m.st = S(0x4A3A28, M_STONE, 0.95f);
    m.X = X0 * mTrans(vec3{0.160f, 0.415f, 0.020f}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, 0.55f));
    m.ball(vec3{0.f, 0.f, 0.f}, vec3{0.095f, 0.045f, 0.075f}, 10, 6);
    m.X = X0 * mTrans(vec3{0.285f, 0.411f, -0.030f}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, -0.45f));
    m.ball(vec3{0.f, 0.f, 0.f}, vec3{0.100f, 0.038f, 0.080f}, 10, 6);
    m.X = X0 * mTrans(vec3{0.205f, 0.432f, 0.035f}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, 0.90f));
    m.ball(vec3{0.f, 0.f, 0.f}, vec3{0.072f, 0.031f, 0.062f}, 10, 6);
    m.st = S(0x3C2F20, M_STONE, 0.95f);
    m.X = X0 * mTrans(vec3{0.105f, 0.390f, -0.075f}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, -0.70f));
    m.ball(vec3{0.f, 0.f, 0.f}, vec3{0.036f, 0.021f, 0.031f}, 7, 4);
    m.X = X0 * mTrans(vec3{0.345f, 0.402f, 0.065f}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, 0.30f));
    m.ball(vec3{0.f, 0.f, 0.f}, vec3{0.046f, 0.024f, 0.040f}, 7, 4);
    m.X = X0;
}

static void dsColdFrame(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsColdFrame>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;
    const int woodCols[5] = {0x7C5B3B, 0x6C4C30, 0x896744, 0x735338, 0x80603F};
    const int soilCols[4] = {0x3A281B, 0x463222, 0x302116, 0x4B3624};
    const int leafCols[5] = {0x4C8A32, 0x5B9E3D, 0x3E7529, 0x69AD4A, 0x447F2E};
    const int tagCols[4] = {0xE9E1C8, 0xE3D7B0, 0xD9E0C4, 0xEADFC8};
    const int bandCols[4] = {0xB8553B, 0x6C8C3A, 0xC79A35, 0x775A8E};

    for (int i = 0; i < 3; ++i) {
        float z = -0.76f + 0.76f * i;
        m.st = S(woodCols[(i + 1) % 5], M_WOOD, r.r(0.78f, 0.90f), 0.0f, 0.0f);
        m.roundBox(vec3{0.0f, 0.021f, z}, vec3{0.424f, 0.021f, 0.034f}, 0.007f);
    }
    for (int i = -1; i <= 1; i += 2) {
        m.st = S(woodCols[i > 0 ? 0 : 3], M_WOOD, r.r(0.80f, 0.90f), 0.0f, 0.0f);
        m.box(vec3{0.424f * i, 0.057f, 0.0f}, vec3{0.026f, 0.015f, 0.800f});
        m.box(vec3{0.0f, 0.057f, 0.773f * i}, vec3{0.398f, 0.015f, 0.026f});
    }
    for (int i = 0; i < 5; ++i) {
        m.st = S(woodCols[(i + 2) % 5], M_WOOD, 0.88f, 0.0f, 0.0f);
        m.box(vec3{-0.318f + 0.159f * i, 0.055f, 0.0f}, vec3{0.079f, 0.013f, 0.768f});
    }
    for (int ix = -1; ix <= 1; ix += 2) {
        for (int iz = -1; iz <= 1; iz += 2) {
            m.st = S(woodCols[(ix > 0 ? 0 : 2) + (iz > 0 ? 1 : 0)], M_WOOD, r.r(0.78f, 0.88f), 0.0f, 0.0f);
            m.roundBox(vec3{0.422f * ix, 0.261f, 0.772f * iz}, vec3{0.025f, 0.189f, 0.025f}, 0.006f);
        }
    }
    const float py[3] = {0.129f, 0.2485f, 0.368f};
    for (int ix = -1; ix <= 1; ix += 2) {
        for (int row = 0; row < 3; ++row) {
            float yc = py[row] + r.r(-0.0006f, 0.0006f);
            m.st = S(woodCols[(row + (ix > 0 ? 0 : 2)) % 5], M_WOOD, r.r(0.74f, 0.89f), 0.0f, 0.0f);
            m.box(vec3{ix * (0.433f + r.r(-0.001f, 0.001f)), yc, r.r(-0.0015f, 0.0015f)}, vec3{0.012f, 0.0575f, 0.756f});
        }
    }
    for (int iz = -1; iz <= 1; iz += 2) {
        for (int row = 0; row < 3; ++row) {
            float yc = py[row] + r.r(-0.0006f, 0.0006f);
            m.st = S(woodCols[(row + (iz > 0 ? 3 : 1)) % 5], M_WOOD, r.r(0.74f, 0.89f), 0.0f, 0.0f);
            m.box(vec3{r.r(-0.002f, 0.002f), yc, iz * (0.783f + r.r(-0.001f, 0.001f))}, vec3{0.402f, 0.0575f, 0.012f});
        }
    }
    for (int ix = -1; ix <= 1; ix += 2) {
        m.st = S(woodCols[ix > 0 ? 4 : 2], M_WOOD, r.r(0.78f, 0.86f), 0.0f, 0.0f);
        m.roundBox(vec3{0.428f * ix, 0.4375f, 0.0f}, vec3{0.022f, 0.0125f, 0.800f}, 0.004f);
    }
    for (int iz = -1; iz <= 1; iz += 2) {
        m.st = S(woodCols[iz > 0 ? 0 : 3], M_WOOD, r.r(0.78f, 0.86f), 0.0f, 0.0f);
        m.roundBox(vec3{0.0f, 0.4375f, 0.778f * iz}, vec3{0.406f, 0.0125f, 0.022f}, 0.004f);
    }
    for (int ix = -1; ix <= 1; ix += 2) {
        m.st = S(woodCols[ix > 0 ? 1 : 0], M_WOOD, r.r(0.80f, 0.90f), 0.0f, 0.0f);
        m.box(vec3{0.4425f * ix, 0.247f, 0.0f}, vec3{0.0045f, 0.178f, 0.030f});
    }
    for (int iz = -1; iz <= 1; iz += 2) {
        m.st = S(woodCols[iz > 0 ? 3 : 1], M_WOOD, r.r(0.80f, 0.90f), 0.0f, 0.0f);
        m.box(vec3{0.0f, 0.247f, 0.793f * iz}, vec3{0.030f, 0.178f, 0.0045f});
    }

    m.st = S(0x50565A, M_METAL, 0.62f, 0.0f, 0.78f);
    auto nailX = [&](vec3 p) {
        m.X = X0 * mTrans(p) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, r.r(0.35f, 0.75f)));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0024f, 0.0062f, 0.0062f});
    };
    auto nailZ = [&](vec3 p) {
        m.X = X0 * mTrans(p) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, r.r(0.35f, 0.75f)));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0062f, 0.0062f, 0.0024f});
    };
    for (int ix = -1; ix <= 1; ix += 2) {
        for (int iz = -1; iz <= 1; iz += 2) {
            for (int k = 0; k < 3; ++k) {
                nailX(vec3{0.4475f * ix, 0.118f + 0.100f * k, 0.772f * iz});
            }
        }
    }
    for (int ix = -1; ix <= 1; ix += 2) {
        for (int k = 0; k < 3; ++k) {
            nailX(vec3{0.4475f * ix, 0.12f + 0.13f * k, 0.0f});
        }
    }
    for (int iz = -1; iz <= 1; iz += 2) {
        nailZ(vec3{0.0f, 0.15f, 0.7975f * iz});
        nailZ(vec3{0.0f, 0.34f, 0.7975f * iz});
    }
    m.X = X0;

    for (int ix = -1; ix <= 1; ix += 2) {
        for (int iz = -1; iz <= 1; iz += 2) {
            m.st = S(0x858A8C, M_METAL, 0.55f, 0.0f, 0.85f);
            m.box(vec3{0.4475f * ix, 0.380f, 0.772f * iz}, vec3{0.002f, 0.038f, 0.024f});
            m.box(vec3{0.424f * ix, 0.380f, 0.7965f * iz}, vec3{0.024f, 0.038f, 0.002f});
            m.st = S(0x5A5F62, M_METAL, 0.60f, 0.0f, 0.80f);
            m.box(vec3{0.4490f * ix, 0.385f, 0.772f * iz}, vec3{0.001f, 0.005f, 0.005f});
            m.box(vec3{0.424f * ix, 0.385f, 0.7988f * iz}, vec3{0.005f, 0.005f, 0.001f});
        }
    }

    for (int k = 0; k < 2; ++k) {
        float hz = (k == 0 ? -0.51f : 0.51f);
        m.st = S(0x7C8285, M_METAL, 0.55f, 0.0f, 0.86f);
        m.box(vec3{-0.428f, 0.4522f, hz}, vec3{0.020f, 0.0022f, 0.036f});
        m.st = S(0x754128, M_METAL, 0.86f, 0.0f, 0.25f);
        m.box(vec3{-0.439f, 0.4541f, hz + 0.022f}, vec3{0.007f, 0.0008f, 0.010f});
        m.st = S(0x565C5F, M_METAL, 0.60f, 0.0f, 0.80f);
        m.box(vec3{-0.428f, 0.4550f, hz - 0.021f}, vec3{0.0052f, 0.0012f, 0.0052f});
        m.box(vec3{-0.428f, 0.4550f, hz + 0.014f}, vec3{0.0052f, 0.0012f, 0.0052f});
    }

    const float ang = 0.50f;
    const float cs = std::cos(ang), sn = std::sin(ang);
    const mat4 Xs = X0 * mTrans(vec3{-0.430f, 0.455f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, ang));
    const int cream[3] = {0xDDD3B8, 0xD6CBB0, 0xD0C5A8};
    m.X = Xs;
    m.st = S(cream[0], M_WOOD, r.r(0.66f, 0.76f), 0.0f, 0.0f);
    m.roundBox(vec3{0.035f, 0.0f, 0.0f}, vec3{0.035f, 0.020f, 0.790f}, 0.0045f);
    m.st = S(cream[1], M_WOOD, r.r(0.66f, 0.76f), 0.0f, 0.0f);
    m.roundBox(vec3{0.845f, 0.0f, 0.0f}, vec3{0.035f, 0.020f, 0.790f}, 0.0045f);
    for (int iz = -1; iz <= 1; iz += 2) {
        m.st = S(cream[iz > 0 ? 2 : 1], M_WOOD, r.r(0.68f, 0.78f), 0.0f, 0.0f);
        m.roundBox(vec3{0.440f, 0.0f, 0.755f * iz}, vec3{0.370f, 0.020f, 0.035f}, 0.0045f);
    }
    m.st = S(cream[0], M_WOOD, 0.72f, 0.0f, 0.0f);
    for (int iz = -1; iz <= 1; iz += 2) {
        m.box(vec3{0.440f, -0.002f, 0.263f * iz}, vec3{0.370f, 0.018f, 0.014f});
    }
    m.st = S(0xB9DEE6, M_PLAIN, 0.10f, 0.0f, 0.0f);
    m.box(vec3{0.440f, -0.004f, 0.0f}, vec3{0.370f, 0.003f, 0.249f});
    for (int iz = -1; iz <= 1; iz += 2) {
        m.box(vec3{0.440f, -0.004f, 0.4985f * iz}, vec3{0.370f, 0.003f, 0.2215f});
    }
    m.st = S(0xD8CEB3, M_WOOD, 0.74f, 0.0f, 0.0f);
    for (int iz = -1; iz <= 1; iz += 2) {
        m.box(vec3{0.440f, 0.0055f, 0.708f * iz}, vec3{0.370f, 0.0065f, 0.014f});
    }
    m.box(vec3{0.084f, 0.0055f, 0.0f}, vec3{0.014f, 0.0065f, 0.694f});
    m.box(vec3{0.796f, 0.0055f, 0.0f}, vec3{0.014f, 0.0065f, 0.694f});
    m.st = S(0x8B6A46, M_WOOD, 0.86f, 0.0f, 0.0f);
    m.box(vec3{0.630f, 0.0205f, 0.744f}, vec3{0.042f, 0.0015f, 0.014f});
    m.box(vec3{0.846f, 0.0205f, 0.540f}, vec3{0.022f, 0.0015f, 0.032f});
    m.st = S(0x858A8D, M_METAL, 0.55f, 0.0f, 0.85f);
    m.box(vec3{0.845f, 0.022f, 0.0f}, vec3{0.020f, 0.002f, 0.045f});
    m.tube(std::vector<vec3>{vec3{0.845f, 0.024f, -0.030f}, vec3{0.845f, 0.052f, -0.030f}, vec3{0.845f, 0.052f, 0.030f}, vec3{0.845f, 0.024f, 0.030f}}, 0.005f, 6);
    m.st = S(0x8F6E4B, M_WOOD, 0.82f, 0.0f, 0.0f);
    m.box(vec3{0.715f, -0.019f, 0.420f}, vec3{0.032f, 0.012f, 0.050f});

    for (int k = 0; k < 2; ++k) {
        float z0 = (k == 0 ? -0.51f : 0.51f);
        m.st = S(0x7C8285, M_METAL, 0.55f, 0.0f, 0.86f);
        m.box(vec3{0.004f, 0.0f, z0}, vec3{0.006f, 0.020f, 0.034f});
        m.box(vec3{0.036f, 0.0215f, z0}, vec3{0.032f, 0.0023f, 0.032f});
        m.cyl(vec3{0.0f, 0.0f, z0 - 0.040f}, vec3{0.0f, 0.0f, z0 + 0.040f}, 0.008f, 0.008f, 8, true);
        m.st = S(0x565C5F, M_METAL, 0.60f, 0.0f, 0.80f);
        m.box(vec3{0.024f, 0.0248f, z0}, vec3{0.0052f, 0.0012f, 0.0052f});
        m.box(vec3{0.050f, 0.0248f, z0}, vec3{0.0052f, 0.0012f, 0.0052f});
        m.st = S(0x754128, M_METAL, 0.86f, 0.0f, 0.25f);
        m.box(vec3{0.010f, 0.0240f, z0 + 0.018f}, vec3{0.007f, 0.0008f, 0.009f});
    }
    m.X = X0;

    const float sx0 = 0.430f, sy0 = 0.444f;
    const float tx = -0.430f + 0.715f * cs + 0.031f * sn;
    const float ty = 0.455f + 0.715f * sn - 0.031f * cs;
    std::vector<vec3> stickPts;
    stickPts.push_back(vec3{sx0, sy0, 0.420f});
    stickPts.push_back(vec3{sx0 + (tx - sx0) * 0.34f + 0.008f, sy0 + (ty - sy0) * 0.34f, 0.415f});
    stickPts.push_back(vec3{sx0 + (tx - sx0) * 0.67f - 0.004f, sy0 + (ty - sy0) * 0.67f, 0.424f});
    stickPts.push_back(vec3{tx + 0.002f, ty + 0.003f, 0.420f});
    m.st = S(0x9B7A50, M_WOOD, r.r(0.74f, 0.84f), 0.0f, 0.0f);
    m.tube(stickPts, 0.011f, 8);
    m.st = S(woodCols[0], M_WOOD, 0.82f, 0.0f, 0.0f);
    m.roundBox(vec3{0.430f, 0.455f, 0.420f}, vec3{0.020f, 0.006f, 0.024f}, 0.003f);

    m.st = S(0x3A281B, M_PLAIN, 0.95f, 0.0f, 0.0f);
    m.box(vec3{0.0f, 0.198f, 0.0f}, vec3{0.4215f, 0.132f, 0.7715f});
    for (int ix = 0; ix < 3; ++ix) {
        for (int iz = 0; iz < 3; ++iz) {
            float hx = r.r(0.105f, 0.150f);
            float hz = r.r(0.170f, 0.220f);
            float cx = -0.28f + 0.28f * ix + r.r(-0.025f, 0.025f);
            float cz = -0.52f + 0.52f * iz + r.r(-0.03f, 0.03f);
            cx = clampf(cx, -0.402f + hx, 0.402f - hx);
            cz = clampf(cz, -0.740f + hz, 0.740f - hz);
            m.st = S(soilCols[(ix + iz) % 4], M_PLAIN, r.r(0.90f, 0.97f), 0.0f, 0.0f);
            m.ball(vec3{cx, 0.329f + r.r(-0.003f, 0.006f), cz}, vec3{hx, r.r(0.020f, 0.034f), hz}, 9, 5);
        }
    }
    for (int i = 0; i < 12; ++i) {
        float h = r.r(0.018f, 0.042f);
        float cx = clampf(r.r(-0.35f, 0.35f), -0.385f + h, 0.385f - h);
        float cz = clampf(r.r(-0.68f, 0.68f), -0.715f + h * 1.25f, 0.715f - h * 1.25f);
        m.st = S(soilCols[(i + 1) % 4], M_PLAIN, r.r(0.89f, 0.97f), 0.0f, 0.0f);
        m.ball(vec3{cx, 0.336f + r.r(0.0f, 0.014f), cz}, vec3{h, h * r.r(0.50f, 0.78f), h * r.r(0.80f, 1.22f)}, 6, 4);
    }

    auto leaf = [&](vec3 base, vec3 dir, vec3 side, float L, float W, float lift, float droop) {
        float w0 = W * 0.16f;
        vec3 mid = base + dir * (L * 0.55f) + vec3{0.0f, lift * 0.85f, 0.0f};
        vec3 tip = base + dir * L + vec3{0.0f, lift - droop, 0.0f};
        vec3 bL = base - side * w0;
        vec3 bR = base + side * w0;
        vec3 mL = mid - side * W;
        vec3 mR = mid + side * W;
        vec3 tL = tip - side * (W * 0.20f);
        vec3 tR = tip + side * (W * 0.20f);
        m.quad(bL, bR, mR, mL);
        m.quad(mL, mR, tR, tL);
        m.quad(mL, mR, bR, bL);
        m.quad(tL, tR, mR, mL);
    };
    auto plant = [&](vec3 base, float h, int nLeaf, float size, int ci) {
        float lx = r.r(-0.022f, 0.022f);
        float lz = r.r(-0.022f, 0.022f);
        vec3 p0 = base;
        vec3 p2 = base + vec3{lx, h, lz};
        m.st = S(0x7FA458, M_PLAIN, r.r(0.66f, 0.80f), 0.0f, 0.0f);
        m.cyl(p0, p2, r.r(0.0055f, 0.0075f), r.r(0.0030f, 0.0045f), 5, false);
        float az0 = r.r(0.0f, TAU);
        for (int k = 0; k < nLeaf; ++k) {
            float t = 0.30f + 0.66f * (float)k / (float)(nLeaf - 1);
            vec3 pn = lerp(p0, p2, t);
            float az = az0 + (TAU / (float)nLeaf) * k + r.r(-0.22f, 0.22f);
            vec3 dir{std::cos(az), 0.0f, std::sin(az)};
            vec3 side{-std::sin(az), 0.0f, std::cos(az)};
            float L = size * r.r(0.78f, 1.16f);
            m.st = S(leafCols[(ci + k) % 5], M_PLAIN, r.r(0.62f, 0.82f), 0.0f, 0.0f);
            leaf(pn, dir, side, L, L * r.r(0.25f, 0.33f), r.r(0.022f, 0.048f), r.r(0.004f, 0.028f));
        }
    };
    for (int row = 0; row < 3; ++row) {
        float rx = -0.270f + row * 0.240f;
        int nl = (row == 0 ? 6 : (row == 1 ? 5 : 4));
        float sz = (row == 0 ? 0.108f : (row == 1 ? 0.100f : 0.088f));
        for (int col = 0; col < 5; ++col) {
            float pz = -0.620f + col * 0.310f + r.r(-0.015f, 0.015f);
            float px = rx + r.r(-0.018f, 0.018f);
            float h = r.r(0.052f, 0.078f) + (row == 2 ? 0.015f : 0.0f);
            plant(vec3{px, 0.318f, pz}, h, nl, sz * r.r(0.92f, 1.08f), (row * 2 + col) % 5);
        }
    }
    for (int i = 0; i < 4; ++i) {
        float px = (i < 2 ? -0.345f : 0.060f) + r.r(-0.015f, 0.015f);
        float pz = (i % 2 == 0 ? -0.520f : 0.500f) + r.r(-0.03f, 0.03f);
        plant(vec3{px, 0.322f, pz}, r.r(0.026f, 0.038f), 2, 0.045f, i + 1);
    }

    m.st = S(0x4A3321, M_WOOD, 0.90f, 0.0f, 0.0f);
    for (int i = 0; i < 4; ++i) {
        float kz = -0.580f + 0.360f * i + r.r(-0.04f, 0.04f);
        float ky = 0.150f + 0.080f * (i % 3) + r.r(-0.01f, 0.01f);
        m.ball(vec3{0.4455f, ky, kz}, vec3{0.0045f, r.r(0.006f, 0.011f), r.r(0.010f, 0.018f)}, 6, 3);
    }

    for (int i = 0; i < 4; ++i) {
        float lz = -0.45f + 0.30f * i;
        float lean = r.r(-0.13f, 0.11f);
        float roll = r.r(-0.10f, 0.10f);
        float yaw = r.r(-0.22f, 0.22f);
        vec3 bp{0.365f + r.r(-0.008f, 0.008f), 0.322f, lz + r.r(-0.012f, 0.012f)};
        m.X = X0 * mTrans(bp) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, lean)) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, roll)) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw));
        m.st = S(0x9A7B53, M_WOOD, r.r(0.74f, 0.86f), 0.0f, 0.0f);
        m.box(vec3{0.0f, 0.055f, 0.0f}, vec3{0.0042f, 0.061f, 0.011f});
        m.st = S(tagCols[i], M_PLAIN, r.r(0.58f, 0.70f), 0.0f, 0.0f);
        m.box(vec3{0.001f, 0.097f, 0.0f}, vec3{0.0046f, 0.024f, 0.036f});
        m.st = S(0x2B2B28, M_PLAIN, 0.70f, 0.0f, 0.0f);
        m.box(vec3{0.0060f, 0.104f, 0.0f}, vec3{0.0008f, 0.0032f, 0.026f});
        m.box(vec3{0.0060f, 0.092f, 0.004f}, vec3{0.0008f, 0.0032f, 0.020f});
        m.st = S(bandCols[i], M_PLAIN, r.r(0.55f, 0.68f), 0.0f, 0.0f);
        m.box(vec3{0.0060f, 0.080f, 0.0f}, vec3{0.0009f, 0.0028f, 0.027f});
    }
    m.X = X0;
}

static void dsPropaneTank(MB &m){
  if (NightMesh::append<grid_placed_dsPropaneTank>(m, 123u)) return;
    const mat4 X0 = m.X;
    const float R = 0.475f, Cy = 1.20f, xc = 0.0f;
    Rng rr(0x5EED17);
    auto quad2 = [&](vec3 a, vec3 b, vec3 c, vec3 d){
        m.quad(a,b,c,d);
        m.quad(d,c,b,a);
    };

    m.st = S(0xE8E5DC, M_CARPAINT, 0.55f, 0.0f, 0.05f);
    m.cyl(vec3{-0.82f, Cy, 0.0f}, vec3{0.82f, Cy, 0.0f}, R, R, 36, false);
    m.ball(vec3{-0.82f, Cy, 0.0f}, vec3{0.28f, R, R}, 18, 8);
    m.ball(vec3{0.82f, Cy, 0.0f}, vec3{0.28f, R, R}, 18, 8);

    m.st = S(0xD4D0C5, M_CARPAINT, 0.60f, 0.0f, 0.05f);
    auto rp = [&](float xs, float dx, float rad, float ang){
        return vec3{xs + dx, Cy + rad*std::cos(ang), rad*std::sin(ang)};
    };
    auto seam = [&](float xs){
        const int NS = 24;
        float b[NS];
        for(int i=0;i<NS;i++) b[i] = rr.r(-0.0035f, 0.0035f);
        const float ox[4] = {-0.030f, -0.011f, 0.011f, 0.030f};
        for(int i=0;i<NS;i++){
            float a0 = TAU*i/NS, a1 = TAU*(i+1)/NS;
            float rad[4] = {R - 0.006f, R + 0.013f + b[i], R + 0.013f + b[(i+1)%NS], R - 0.006f};
            for(int k=0;k<3;k++){
                m.quad(rp(xs, ox[k], rad[k], a0), rp(xs, ox[k], rad[k], a1),
                       rp(xs, ox[k+1], rad[k+1], a1), rp(xs, ox[k+1], rad[k+1], a0));
            }
        }
    };
    seam(-0.82f);
    seam(0.0f);
    seam(0.82f);

    std::vector<vec3> lw;
    const float la = 0.62f;
    for(int i=0;i<=10;i++){
        float x = -0.80f + 1.60f*i/10.0f;
        float rad = R + 0.002f + rr.r(-0.001f, 0.001f);
        lw.push_back(vec3{x, Cy + rad*std::cos(la), rad*std::sin(la)});
    }
    m.tube(lw, 0.011f, 6);

    const float Ri = 0.175f, Ro = 0.205f, y0 = 1.612f, y1 = 1.735f;
    const int CS = 24;
    m.st = S(0xE3DFD5, M_CARPAINT, 0.55f, 0.0f, 0.05f);
    auto cp = [&](float rad, float y, float a){
        return vec3{xc + rad*std::cos(a), y, rad*std::sin(a)};
    };
    for(int i=0;i<CS;i++){
        float a0 = TAU*i/CS, a1 = TAU*(i+1)/CS;
        m.quad(cp(Ro, y0, a0), cp(Ro, y1, a0), cp(Ro, y1, a1), cp(Ro, y0, a1));
        m.quad(cp(Ri, y0, a0), cp(Ri, y0, a1), cp(Ri, y1, a1), cp(Ri, y1, a0));
        m.quad(cp(Ri, y1, a0), cp(Ri, y1, a1), cp(Ro, y1, a1), cp(Ro, y1, a0));
    }
    m.st = S(0xD4D0C5, M_CARPAINT, 0.60f, 0.0f, 0.05f);
    std::vector<vec3> cw;
    for(int i=0;i<=14;i++){
        float a = TAU*i/14.0f;
        cw.push_back(vec3{xc + 0.213f*std::cos(a), 1.629f, 0.213f*std::sin(a)});
    }
    m.tube(cw, 0.018f, 6);

    const vec3 H{xc, 1.752f, -0.245f};
    m.X = X0 * mTrans(H) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, -1.75f))
             * mTrans(vec3{-H.x, -H.y, -H.z});
    m.st = S(0xE3DFD5, M_CARPAINT, 0.55f, 0.0f, 0.05f);
    m.cyl(vec3{xc, 1.728f, 0.0f}, vec3{xc, 1.754f, 0.0f}, 0.236f, 0.236f, 20, true);
    m.ball(vec3{xc, 1.746f, 0.0f}, vec3{0.225f, 0.112f, 0.225f}, 18, 7);
    m.st = S(0x555A5E, M_METAL, 0.55f, 0.0f, 0.65f);
    std::vector<vec3> hd = {
        vec3{xc - 0.055f, 1.842f, 0.0f}, vec3{xc - 0.055f, 1.905f, 0.0f},
        vec3{xc + 0.055f, 1.905f, 0.0f}, vec3{xc + 0.055f, 1.842f, 0.0f}
    };
    m.tube(hd, 0.012f, 6);
    m.box(vec3{xc, 1.746f, -0.228f}, vec3{0.088f, 0.016f, 0.032f});
    m.st = S(0x8D9194, M_METAL, 0.48f, 0.0f, 0.85f);
    m.box(vec3{xc, 1.748f, 0.232f}, vec3{0.030f, 0.022f, 0.012f});
    m.X = X0;

    m.st = S(0x555A5E, M_METAL, 0.55f, 0.0f, 0.65f);
    m.box(vec3{xc, 1.725f, -0.224f}, vec3{0.034f, 0.030f, 0.026f});
    m.cyl(vec3{-0.090f, 1.752f, -0.245f}, vec3{-0.035f, 1.752f, -0.245f}, 0.021f, 0.021f, 8, true);
    m.cyl(vec3{ 0.035f, 1.752f, -0.245f}, vec3{ 0.090f, 1.752f, -0.245f}, 0.021f, 0.021f, 8, true);
    m.cyl(vec3{-0.025f, 1.752f, -0.245f}, vec3{ 0.025f, 1.752f, -0.245f}, 0.021f, 0.021f, 8, true);
    m.st = S(0xD8DCE0, M_METAL, 0.20f, 0.0f, 1.0f);
    m.cyl(vec3{-0.105f, 1.752f, -0.245f}, vec3{0.105f, 1.752f, -0.245f}, 0.009f, 0.009f, 8, true);
    m.st = S(0x555A5E, M_METAL, 0.55f, 0.0f, 0.65f);
    m.box(vec3{xc, 1.725f, 0.214f}, vec3{0.036f, 0.012f, 0.018f});

    const float SF[2] = {-0.62f, 0.62f};
    m.st = S(0x9A978E, M_STONE, 0.90f);
    for(int si=0;si<2;si++)
        m.roundBox(vec3{SF[si], 0.09f, 0.0f}, vec3{0.27f, 0.09f, 0.31f}, 0.022f);
    m.st = S(0x4A4F53, M_METAL, 0.60f, 0.0f, 0.55f);
    for(int si=0;si<2;si++)
        m.box(vec3{SF[si], 0.196f, 0.0f}, vec3{0.20f, 0.016f, 0.26f});

    m.st = S(0x555A5E, M_METAL, 0.56f, 0.0f, 0.60f);
    for(int si=0;si<2;si++){
        float xs = SF[si], hx = 0.085f, ro = R + 0.024f, ri = R - 0.002f, tm = 0.78f;
        const int SN = 8;
        auto sp = [&](float x, float t, float rad){
            return vec3{x, Cy - rad*std::cos(t), -rad*std::sin(t)};
        };
        for(int k=0;k<SN;k++){
            float t0 = -tm + 2.0f*tm*k/SN, t1 = -tm + 2.0f*tm*(k+1)/SN;
            m.quad(sp(xs - hx, t0, ro), sp(xs - hx, t1, ro), sp(xs + hx, t1, ro), sp(xs + hx, t0, ro));
            m.quad(sp(xs + hx, t0, ro), sp(xs + hx, t1, ro), sp(xs + hx, t1, ri), sp(xs + hx, t0, ri));
            m.quad(sp(xs - hx, t0, ro), sp(xs - hx, t0, ri), sp(xs - hx, t1, ri), sp(xs - hx, t1, ro));
        }
        quad2(sp(xs - hx, -tm, ro), sp(xs - hx, -tm, ri), sp(xs + hx, -tm, ri), sp(xs + hx, -tm, ro));
        quad2(sp(xs - hx,  tm, ro), sp(xs - hx,  tm, ri), sp(xs + hx,  tm, ri), sp(xs + hx,  tm, ro));
    }

    m.st = S(0x4A4F53, M_METAL, 0.60f, 0.0f, 0.55f);
    for(int si=0;si<2;si++){
        float xs = SF[si];
        for(int s=-1;s<=1;s+=2){
            m.box(vec3{xs, 0.531f, s*0.355f}, vec3{0.075f, 0.320f, 0.035f});
            m.cyl(vec3{xs, 0.250f, s*0.360f}, vec3{xs, 0.740f, -s*0.360f}, 0.022f, 0.022f, 6, false);
        }
        m.box(vec3{xs, 0.310f, 0.0f}, vec3{0.032f, 0.022f, 0.33f});
    }

    m.st = S(0x8D9194, M_METAL, 0.48f, 0.0f, 0.85f);
    for(int si=0;si<2;si++){
        for(int ax=-1;ax<=1;ax+=2){
            for(int az=-1;az<=1;az+=2){
                float bx = SF[si] + ax*0.155f, bz = az*0.225f;
                m.cyl(vec3{bx, 0.210f, bz}, vec3{bx, 0.247f, bz}, 0.019f, 0.019f, 6, true);
            }
        }
    }

    m.st = S(0xCFA62A, M_METAL, 0.55f, 0.0f, 0.35f);
    m.cyl(vec3{0.95f, 0.005f, 0.16f}, vec3{0.95f, 0.835f, 0.16f}, 0.032f, 0.032f, 10, false);
    m.st = S(0x767A7C, M_STONE, 0.86f);
    m.cyl(vec3{0.95f, 0.0f, 0.16f}, vec3{0.95f, 0.085f, 0.16f}, 0.098f, 0.092f, 12, true);
    m.st = S(0x555A5E, M_METAL, 0.56f, 0.0f, 0.60f);
    m.cyl(vec3{0.95f, 0.755f, 0.16f}, vec3{0.95f, 0.870f, 0.16f}, 0.062f, 0.058f, 12, true);
    m.st = S(0x4A4F53, M_METAL, 0.60f, 0.0f, 0.55f);
    m.cyl(vec3{0.95f, 0.300f, 0.16f}, vec3{0.95f, 0.385f, 0.16f}, 0.058f, 0.058f, 10, true);
    m.st = S(0x8D9194, M_METAL, 0.48f, 0.0f, 0.85f);
    m.cyl(vec3{0.95f, 0.380f, 0.16f}, vec3{0.95f, 0.420f, 0.16f}, 0.014f, 0.014f, 8, false);
    m.st = S(0xB02A20, M_PLAIN, 0.55f);
    m.box(vec3{0.995f, 0.425f, 0.16f}, vec3{0.085f, 0.011f, 0.016f});

    m.st = S(0x555A5E, M_METAL, 0.56f, 0.0f, 0.60f);
    m.cyl(vec3{-0.070f, 1.630f, 0.000f}, vec3{-0.070f, 1.696f, 0.000f}, 0.066f, 0.060f, 12, true);
    m.cyl(vec3{ 0.085f, 1.635f, 0.020f}, vec3{ 0.085f, 1.692f, 0.020f}, 0.060f, 0.055f, 10, true);
    m.st = S(0xBF9A38, M_METAL, 0.50f, 0.0f, 0.85f);
    m.cyl(vec3{-0.070f, 1.688f, 0.000f}, vec3{-0.070f, 1.788f, 0.000f}, 0.046f, 0.046f, 12, true);
    m.cyl(vec3{-0.070f, 1.752f, 0.022f}, vec3{-0.070f, 1.752f, 0.106f}, 0.034f, 0.034f, 10, false);
    m.cyl(vec3{ 0.085f, 1.686f, 0.020f}, vec3{ 0.085f, 1.775f, 0.020f}, 0.050f, 0.050f, 12, true);
    m.cyl(vec3{ 0.085f, 1.770f, 0.020f}, vec3{ 0.085f, 1.792f, 0.020f}, 0.034f, 0.034f, 10, true);
    m.cyl(vec3{-0.030f, 1.650f, -0.100f}, vec3{-0.030f, 1.742f, -0.100f}, 0.028f, 0.024f, 8, true);
    m.st = S(0x9A792C, M_METAL, 0.52f, 0.0f, 0.80f);
    m.cyl(vec3{-0.070f, 1.782f, 0.000f}, vec3{-0.070f, 1.806f, 0.000f}, 0.054f, 0.054f, 6, true);
    m.cyl(vec3{-0.070f, 1.752f, 0.098f}, vec3{-0.070f, 1.752f, 0.132f}, 0.038f, 0.038f, 6, true);
    m.st = S(0x222426, M_PLAIN, 0.62f);
    m.cyl(vec3{0.085f, 1.788f, 0.020f}, vec3{0.085f, 1.818f, 0.020f}, 0.042f, 0.038f, 10, true);
    m.st = S(0xD8DCE0, M_METAL, 0.20f, 0.0f, 1.0f);
    m.cyl(vec3{-0.070f, 1.802f, 0.000f}, vec3{-0.070f, 1.842f, 0.000f}, 0.014f, 0.014f, 8, false);
    m.cyl(vec3{-0.030f, 1.735f, -0.100f}, vec3{-0.030f, 1.760f, -0.100f}, 0.032f, 0.026f, 8, true);
    m.box(vec3{-0.005f, 1.763f, -0.100f}, vec3{0.040f, 0.012f, 0.012f});
    m.st = S(0xB02A20, M_PLAIN, 0.55f);
    m.cyl(vec3{-0.070f, 1.828f, 0.000f}, vec3{-0.070f, 1.853f, 0.000f}, 0.027f, 0.024f, 8, true);
    m.box(vec3{-0.070f, 1.840f, 0.000f}, vec3{0.070f, 0.007f, 0.009f});
    m.box(vec3{-0.070f, 1.840f, 0.000f}, vec3{0.009f, 0.007f, 0.070f});
    std::vector<vec3> wh;
    for(int i=0;i<=12;i++){
        float a = TAU*i/12.0f;
        wh.push_back(vec3{-0.070f + 0.074f*std::cos(a), 1.840f, 0.074f*std::sin(a)});
    }
    m.tube(wh, 0.0115f, 6);

    const float rs = R + 0.009f, ris = R - 0.001f;
    auto P = [&](float x, float u, float rad){
        return vec3{x, Cy - rad*std::sin(u), rad*std::cos(u)};
    };
    const float EU[5] = {-0.34f, -0.17f, 0.0f, 0.17f, 0.34f};
    const float xs0 = 0.33f, xs1 = 0.65f;
    auto wq = [&](float xa, float xb, float ua, float ub, float rad){
        m.quad(P(xa, ua, rad), P(xa, ub, rad), P(xb, ub, rad), P(xb, ua, rad));
    };
    m.st = S(0xF0EEE8, M_PLAIN, 0.55f);
    for(int r=1;r<4;r++){
        for(int c=0;c<4;c++){
            float xa = xs0 + (xs1 - xs0)*c/4.0f, xb = xs0 + (xs1 - xs0)*(c+1)/4.0f;
            wq(xa, xb, EU[r], EU[r+1], rs);
        }
    }
    m.st = S(0xB4261C, M_PLAIN, 0.55f);
    for(int c=0;c<4;c++){
        float xa = xs0 + (xs1 - xs0)*c/4.0f, xb = xs0 + (xs1 - xs0)*(c+1)/4.0f;
        wq(xa, xb, EU[0], EU[1], rs);
    }
    quad2(P(xs0, EU[0], rs), P(xs1, EU[0], rs), P(xs1, EU[0], ris), P(xs0, EU[0], ris));
    quad2(P(xs0, EU[4], rs), P(xs1, EU[4], rs), P(xs1, EU[4], ris), P(xs0, EU[4], ris));
    for(int r=0;r<4;r++){
        quad2(P(xs0, EU[r], rs), P(xs0, EU[r+1], rs), P(xs0, EU[r+1], ris), P(xs0, EU[r], ris));
        quad2(P(xs1, EU[r], rs), P(xs1, EU[r+1], rs), P(xs1, EU[r+1], ris), P(xs1, EU[r], ris));
    }
    m.quad(P(0.460f, 0.085f, rs + 0.001f), P(0.405f, -0.029f, rs + 0.001f),
           P(0.350f, 0.085f, rs + 0.001f), P(0.405f, 0.199f, rs + 0.001f));
    m.st = S(0xF0EEE8, M_PLAIN, 0.55f);
    wq(0.370f, 0.570f, -0.300f, -0.262f, rs + 0.001f);
    wq(0.370f, 0.500f, -0.245f, -0.207f, rs + 0.001f);
    wq(0.398f, 0.412f,  0.035f,  0.125f, rs + 0.002f);
    wq(0.398f, 0.412f,  0.150f,  0.172f, rs + 0.002f);
    m.st = S(0x1F2124, M_PLAIN, 0.60f);
    wq(0.500f, 0.635f, -0.105f, -0.055f, rs + 0.001f);
    wq(0.500f, 0.615f,  0.000f,  0.050f, rs + 0.001f);
    wq(0.500f, 0.590f,  0.105f,  0.155f, rs + 0.001f);

    m.X = X0;
}

static void dsTrampoline(MB &m) {
  if (NightMesh::append<grid_placed_dsTrampoline>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(123);
    const int SEC = 32;
    const float RR = 1.455f, YR = 0.675f, RM = 1.29f, YM = 0.705f;
    auto wp = [&](float rho, float t, float y, float a) -> vec3 {
        float c = std::cos(a), s = std::sin(a);
        return vec3{c * rho - s * t, y, s * rho + c * t};
    };
    auto matY = [&](float rho) -> float {
        float q = rho / RM;
        return YM - 0.047f * (1.0f - q * q);
    };
    auto l2w = [&](vec3 p, float a) -> vec3 { return wp(p.y, p.x, p.z, a); };

    m.X = X0;
    m.st = S(0x121316, M_CLOTH, 0.92f);
    const float mr[4] = {0.26f, 0.62f, 0.97f, 1.29f};
    for (int i = 0; i < SEC; i++) {
        float a1 = TAU * i / SEC, a2 = TAU * (i + 1) / SEC;
        for (int k = 0; k < 3; k++) {
            float r1 = mr[k], r2 = mr[k + 1];
            float y1 = matY(r1), y2 = matY(r2);
            vec3 i1 = wp(r1, 0.0f, y1, a1), i2 = wp(r1, 0.0f, y1, a2);
            vec3 o1 = wp(r2, 0.0f, y2, a1), o2 = wp(r2, 0.0f, y2, a2);
            m.quad(i1, i2, o2, o1);
            vec3 bi1{i1.x, y1 - 0.012f, i1.z}, bi2{i2.x, y1 - 0.012f, i2.z};
            vec3 bo1{o1.x, y2 - 0.012f, o1.z}, bo2{o2.x, y2 - 0.012f, o2.z};
            m.quad(bi1, bo1, bo2, bi2);
        }
        vec3 t1 = wp(RM, 0.0f, YM, a1), t2 = wp(RM, 0.0f, YM, a2);
        m.quad(t1, t2, vec3{t2.x, YM - 0.012f, t2.z}, vec3{t1.x, YM - 0.012f, t1.z});
    }
    m.cyl(vec3{0.0f, 0.640f, 0.0f}, vec3{0.0f, 0.660f, 0.0f}, 0.265f, 0.265f, 20, true);

    float ny[SEC];
    for (int i = 0; i < SEC; i++) ny[i] = r.r(-0.0015f, 0.0015f);
    m.X = X0;
    m.st = S(0x2357B0, M_CLOTH, 0.80f);
    const int NP = 7;
    const float pr[NP] = {1.370f, 1.366f, 1.395f, 1.440f, 1.478f, 1.497f, 1.462f};
    const float py[NP] = {0.698f, 0.717f, 0.736f, 0.743f, 0.733f, 0.712f, 0.694f};
    auto padY = [&](int k, int idx) -> float {
        return py[k] + ((k >= 2 && k <= 4) ? ny[idx % SEC] : 0.0f);
    };
    for (int i = 0; i < SEC; i++) {
        float a1 = TAU * i / SEC, a2 = TAU * (i + 1) / SEC;
        for (int k = 0; k < NP; k++) {
            int k2 = (k + 1) % NP;
            vec3 a = wp(pr[k], 0.0f, padY(k, i), a1);
            vec3 b = wp(pr[k], 0.0f, padY(k, i + 1), a2);
            vec3 c = wp(pr[k2], 0.0f, padY(k2, i + 1), a2);
            vec3 d = wp(pr[k2], 0.0f, padY(k2, i), a1);
            m.quad(a, b, c, d);
        }
    }

    m.st = S(0x184080, M_CLOTH, 0.85f);
    for (int i = 0; i < 16; i++) {
        float a = TAU * i / 16.0f + r.r(-0.012f, 0.012f);
        std::vector<vec3> seamPts;
        seamPts.push_back(wp(1.386f, 0.0f, 0.7315f + r.r(-0.0008f, 0.0008f), a));
        seamPts.push_back(wp(1.432f, 0.0f, 0.743f + r.r(-0.0008f, 0.0008f), a));
        seamPts.push_back(wp(1.480f, 0.0f, 0.7325f + r.r(-0.0008f, 0.0008f), a));
        m.tube(seamPts, 0.0065f, 3);
    }
    m.X = X0;

    m.st = S(0xB0B6BE, M_METAL, 0.50f, 0, 0.85f);
    std::vector<vec3> ringPts;
    for (int i = 0; i <= 32; i++) ringPts.push_back(wp(RR, 0.0f, YR, TAU * i / 32.0f));
    m.tube(ringPts, 0.030f, 8);

    m.st = S(0x8F969E, M_METAL, 0.55f, 0, 0.85f);
    for (int i = 0; i < 44; i++) {
        float a = TAU * i / 44.0f + r.r(-0.010f, 0.010f);
        vec3 A = wp(1.284f + r.r(-0.002f, 0.002f), 0.0f, 0.696f, a);
        vec3 B = wp(1.438f + r.r(-0.002f, 0.002f), 0.0f, 0.680f, a);
        vec3 ax = norm(B - A);
        vec3 up{0.0f, 1.0f, 0.0f};
        vec3 n1 = norm(up - ax * dot(up, ax));
        vec3 n2 = cross(ax, n1);
        float rad = 0.0118f + r.r(-0.0012f, 0.0012f);
        const float ts[4] = {0.16f, 0.37f, 0.60f, 0.82f};
        std::vector<vec3> sp;
        sp.push_back(A);
        for (int k = 0; k < 4; k++) {
            vec3 off;
            if (k == 0) off = n1 * rad;
            else if (k == 1) off = n2 * rad;
            else if (k == 2) off = n1 * (-rad);
            else off = n2 * (-rad);
            sp.push_back(lerp(A, B, ts[k]) + off);
        }
        sp.push_back(B);
        m.tube(sp, 0.0055f, 3);
    }

    const float DEL = 0.40f;
    auto rnd = [&](vec3 B, vec3 A, vec3 C, float cut, std::vector<vec3> &out) {
        vec3 u = norm(A - B);
        vec3 w = norm(C - B);
        vec3 c1 = B + u * cut;
        vec3 c2 = B + w * cut;
        out.push_back(c1);
        out.push_back(B * 0.5f + c1 * 0.25f + c2 * 0.25f);
        out.push_back(c2);
    };
    for (int li = 0; li < 4; li++) {
        float th = PI * 0.25f + PI * 0.5f * li;
        vec3 f1{-0.283f + r.r(-0.008f, 0.008f), 1.21f + r.r(-0.006f, 0.006f), 0.075f};
        vec3 f2{0.283f + r.r(-0.008f, 0.008f), 1.21f + r.r(-0.006f, 0.006f), 0.075f};
        m.st = S(0x151618, M_RUBBER, 0.90f);
        for (int fi = 0; fi < 2; fi++) {
            vec3 f = (fi == 0) ? f1 : f2;
            vec3 fp = wp(f.y, f.x, 0.0f, th);
            m.cyl(vec3{fp.x, 0.0f, fp.z}, vec3{fp.x, 0.088f, fp.z}, 0.052f, 0.038f, 8, true);
        }
        vec3 tl{-RR * std::sin(DEL), RR * std::cos(DEL), YR};
        vec3 tr{RR * std::sin(DEL), RR * std::cos(DEL), YR};
        vec3 tm{0.0f, RR, YR};
        std::vector<vec3> lp;
        lp.push_back(tl);
        rnd(f1, tl, tm, 0.07f, lp);
        rnd(tm, f1, f2, 0.07f, lp);
        rnd(f2, tm, tr, 0.07f, lp);
        lp.push_back(tr);
        std::vector<vec3> lw;
        for (size_t q = 0; q < lp.size(); q++) lw.push_back(l2w(lp[q], th));
        m.st = S(0x4C535C, M_METAL, 0.55f, 0, 0.65f);
        m.tube(lw, 0.028f, 8);
    }

    for (int li = 0; li < 4; li++) {
        float th = PI * 0.25f + PI * 0.5f * li;
        for (int j = 0; j < 3; j++) {
            float a = th + (j == 0 ? -DEL : (j == 1 ? 0.0f : DEL));
            vec3 cp = wp(RR, 0.0f, 0.668f, a);
            m.X = X0 * mTrans(cp) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, -a));
            m.st = S(0x6E757D, M_METAL, 0.50f, 0, 0.70f);
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.034f, 0.038f, 0.033f});
            m.st = S(0x6B5343, M_METAL, 0.72f, 0, 0.50f);
            m.box(vec3{0.0355f, -0.015f, 0.0f}, vec3{0.007f, 0.011f, 0.011f});
        }
    }
    m.X = X0;
}

static void dsKidBike(MB &m) {
  if (NightMesh::append<grid_placed_dsKidBike>(m, 123u)) return;
    const mat4 X0 = m.X;
    const float lean = 0.13f;
    const mat4 B = X0 * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, -lean));
    Rng r(123);
    const float wy = 0.16f;
    const float xr = -0.36f, xf = 0.35f, xb = -0.05f, yb = 0.21f;

    auto wheel = [&](float cx, bool front) {
        m.X = B;
        float a0 = r.r(0.0f, TAU);
        m.st = S(0x1c1c1e, M_RUBBER, 0.9f);
        std::vector<vec3> p;
        for (int i = 0; i <= 18; ++i) {
            float a = a0 + TAU * i / 18.0f;
            p.push_back(vec3{cx + 0.136f * std::cos(a), wy + 0.136f * std::sin(a), 0.0f});
        }
        m.tube(p, 0.024f, 7);
        m.st = S(0xcfd3d6, M_METAL, 0.48f, 0.0f, 0.9f);
        p.clear();
        for (int i = 0; i <= 14; ++i) {
            float a = a0 + TAU * i / 14.0f;
            p.push_back(vec3{cx + 0.104f * std::cos(a), wy + 0.104f * std::sin(a), 0.0f});
        }
        m.tube(p, 0.008f, 6);
        m.st = S(0xb8bcc0, M_METAL, 0.5f, 0.0f, 0.85f);
        for (int k = 0; k < 12; ++k) {
            float a = a0 + TAU * (k + 0.06f * r.r(-1.0f, 1.0f)) / 12.0f;
            float sgn = (k & 1) ? 1.0f : -1.0f;
            vec3 pa{cx + 0.016f * std::cos(a + 0.4f * sgn), wy + 0.016f * std::sin(a + 0.4f * sgn), sgn * 0.023f};
            vec3 pb{cx + 0.103f * std::cos(a), wy + 0.103f * std::sin(a), sgn * 0.004f};
            m.cyl(pa, pb, 0.0022f, 0.0022f, 4, false);
        }
        m.st = S(0xd2d6d9, M_METAL, 0.47f, 0.0f, 0.9f);
        m.cyl(vec3{cx, wy, -0.036f}, vec3{cx, wy, front ? 0.036f : 0.045f}, 0.019f, 0.019f, 10);
        m.cyl(vec3{cx, wy, 0.020f}, vec3{cx, wy, 0.026f}, 0.029f, 0.029f, 8);
        m.cyl(vec3{cx, wy, -0.026f}, vec3{cx, wy, -0.020f}, 0.029f, 0.029f, 8);
        m.st = S(0x9aa0a4, M_METAL, 0.55f, 0.0f, 0.8f);
        float az = front ? 0.066f : 0.054f;
        m.cyl(vec3{cx, wy, -az}, vec3{cx, wy, az}, 0.0065f, 0.0065f, 6);
        float nz = front ? 0.054f : 0.041f;
        m.cyl(vec3{cx, wy, nz}, vec3{cx, wy, nz + 0.010f}, 0.011f, 0.011f, 6);
        m.cyl(vec3{cx, wy, -nz - 0.010f}, vec3{cx, wy, -nz}, 0.011f, 0.011f, 6);
    };
    wheel(xr, false);
    wheel(xf, true);

    m.X = B;
    m.st = S(0xe0452c, M_CARPAINT, 0.5f, 0.0f, 0.2f);
    m.cyl(vec3{0.27f, 0.46f, 0.0f}, vec3{0.225f, 0.575f, 0.0f}, 0.024f, 0.024f, 10);
    m.cyl(vec3{0.265f, 0.458f, 0.0f}, vec3{-0.048f, 0.212f, 0.0f}, 0.021f, 0.018f, 8);
    m.cyl(vec3{0.232f, 0.556f, 0.0f}, vec3{-0.135f, 0.472f, 0.0f}, 0.017f, 0.015f, 8);
    m.cyl(vec3{xb, yb, 0.0f}, vec3{-0.143f, 0.51f, 0.0f}, 0.019f, 0.018f, 8);
    for (int s = -1; s <= 1; s += 2) {
        float sz = (float)s;
        m.cyl(vec3{xb, yb, sz * 0.03f}, vec3{xr, wy, sz * 0.038f}, 0.013f, 0.009f, 8);
        m.cyl(vec3{-0.136f, 0.485f, sz * 0.013f}, vec3{xr, wy, sz * 0.036f}, 0.010f, 0.008f, 8);
    }
    m.cyl(vec3{-0.2883f, 0.264f, -0.03f}, vec3{-0.2883f, 0.264f, 0.03f}, 0.007f, 0.007f, 6);
    m.box(vec3{0.272f, 0.450f, 0.0f}, vec3{0.026f, 0.016f, 0.064f});
    for (int s = -1; s <= 1; s += 2) {
        float sz = (float)s;
        std::vector<vec3> pf;
        pf.push_back(vec3{0.272f, 0.452f, sz * 0.048f});
        pf.push_back(vec3{0.298f, 0.35f, sz * 0.048f});
        pf.push_back(vec3{0.33f, 0.235f, sz * 0.048f});
        pf.push_back(vec3{0.35f, 0.168f, sz * 0.048f});
        m.tube(pf, 0.013f, 6);
    }

    m.st = S(0xc9cdd1, M_METAL, 0.48f, 0.0f, 0.9f);
    m.cyl(vec3{0.2729f, 0.4526f, 0.0f}, vec3{0.2671f, 0.4674f, 0.0f}, 0.028f, 0.028f, 8);
    m.cyl(vec3{0.2279f, 0.5676f, 0.0f}, vec3{0.2221f, 0.5824f, 0.0f}, 0.028f, 0.028f, 8);
    m.cyl(vec3{xb, yb, -0.045f}, vec3{xb, yb, 0.045f}, 0.03f, 0.03f, 10);
    m.cyl(vec3{-0.1381f, 0.4944f, 0.0f}, vec3{-0.1435f, 0.5116f, 0.0f}, 0.0235f, 0.0235f, 8);
    m.cyl(vec3{-0.14f, 0.505f, 0.0f}, vec3{-0.164f, 0.578f, 0.0f}, 0.0135f, 0.0135f, 8);
    for (int s = -1; s <= 1; s += 2) {
        float sz = (float)s;
        m.box(vec3{xr, wy, sz * 0.036f}, vec3{0.022f, 0.026f, 0.005f});
        m.box(vec3{xf, wy, sz * 0.048f}, vec3{0.016f, 0.022f, 0.006f});
    }
    m.cyl(vec3{0.224f, 0.573f, 0.0f}, vec3{0.1995f, 0.64f, 0.0f}, 0.014f, 0.014f, 8);
    m.cyl(vec3{0.1995f, 0.64f, 0.0f}, vec3{0.245f, 0.668f, 0.0f}, 0.013f, 0.013f, 8);
    m.cyl(vec3{0.245f, 0.668f, -0.032f}, vec3{0.245f, 0.668f, 0.032f}, 0.019f, 0.019f, 8);
    m.cyl(vec3{-0.1548f, 0.55f, 0.0f}, vec3{-0.172f, 0.55f, 0.0f}, 0.005f, 0.005f, 6);
    m.st = S(0x8d9296, M_METAL, 0.5f, 0.0f, 0.85f);
    m.cyl(vec3{xb, yb, -0.09f}, vec3{xb, yb, 0.09f}, 0.011f, 0.011f, 8);

    m.st = S(0xc9cdd1, M_METAL, 0.48f, 0.0f, 0.9f);
    {
        std::vector<vec3> hb;
        hb.push_back(vec3{0.17f, 0.688f, -0.218f});
        hb.push_back(vec3{0.206f, 0.681f, -0.155f});
        hb.push_back(vec3{0.238f, 0.670f, -0.072f});
        hb.push_back(vec3{0.245f, 0.668f, 0.0f});
        hb.push_back(vec3{0.238f, 0.670f, 0.072f});
        hb.push_back(vec3{0.206f, 0.681f, 0.155f});
        hb.push_back(vec3{0.17f, 0.688f, 0.218f});
        m.tube(hb, 0.0115f, 8);
    }
    m.st = S(0x2c2826, M_GRIP, 0.85f);
    for (int s = -1; s <= 1; s += 2) {
        float sz = (float)s;
        m.cyl(vec3{0.175f, 0.688f, sz * 0.2185f}, vec3{0.088f, 0.686f, sz * 0.233f}, 0.018f, 0.018f, 8);
        m.cyl(vec3{0.180f, 0.688f, sz * 0.2176f}, vec3{0.172f, 0.688f, sz * 0.2194f}, 0.0235f, 0.0235f, 8);
        m.cyl(vec3{0.096f, 0.686f, sz * 0.2316f}, vec3{0.084f, 0.686f, sz * 0.2336f}, 0.0205f, 0.0205f, 8);
    }
    m.st = S(0xd8dcdf, M_METAL, 0.46f, 0.0f, 0.95f);
    m.ball(vec3{0.232f, 0.696f, 0.098f}, vec3{0.023f, 0.017f, 0.023f}, 8, 5);
    m.box(vec3{0.232f, 0.692f, 0.123f}, vec3{0.007f, 0.004f, 0.010f});

    m.X = B * mTrans(vec3{-0.185f, 0.602f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.04f));
    m.st = S(0x3b2b22, M_RUBBER, 0.75f);
    m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{0.075f, 0.026f, 0.075f}, 12, 7);
    m.ball(vec3{0.065f, -0.004f, 0.0f}, vec3{0.058f, 0.022f, 0.044f}, 12, 7);
    m.X = B;
    m.st = S(0xc9cdd1, M_METAL, 0.5f, 0.0f, 0.85f);
    m.box(vec3{-0.166f, 0.572f, 0.0f}, vec3{0.02f, 0.007f, 0.03f});
    for (int s = -1; s <= 1; s += 2)
        m.cyl(vec3{-0.145f, 0.578f, s * 0.026f}, vec3{-0.235f, 0.578f, s * 0.026f}, 0.004f, 0.004f, 5);
    m.st = S(0xc8201c, M_PLAIN, 0.5f);
    m.box(vec3{-0.179f, 0.55f, 0.0f}, vec3{0.009f, 0.022f, 0.026f});

    m.X = B;
    m.st = S(0x6d7175, M_METAL, 0.55f, 0.0f, 0.85f);
    m.cyl(vec3{xb, yb, 0.044f}, vec3{xb, yb, 0.056f}, 0.064f, 0.064f, 12);
    m.cyl(vec3{xr, wy, 0.044f}, vec3{xr, wy, 0.056f}, 0.032f, 0.032f, 10);
    auto chain = [&](vec3 p0, vec3 p1) {
        float ang = std::atan2(p1.y - p0.y, p1.x - p0.x);
        for (int i = 0; i < 8; ++i) {
            float t = (i + 0.5f) / 8.0f;
            vec3 c = p0 + (p1 - p0) * t;
            m.X = B * mTrans(c) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, ang + 0.012f * r.r(-1.0f, 1.0f)));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0185f, 0.0055f, 0.006f});
        }
    };
    chain(vec3{xb, yb + 0.064f, 0.05f}, vec3{xr, wy + 0.032f, 0.05f});
    chain(vec3{xb, yb - 0.064f, 0.05f}, vec3{xr, wy - 0.032f, 0.05f});
    m.X = B;
    m.st = S(0xf0ead8, M_PLAIN, 0.5f);
    m.cyl(vec3{xb, yb, 0.065f}, vec3{xb, yb, 0.073f}, 0.088f, 0.088f, 14);
    m.X = B * mTrans(vec3{-0.205f, 0.233f, 0.05f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, 0.2587f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.160f, 0.014f, 0.018f});

    auto crank = [&](float ang, float side) {
        m.st = S(0xc9cdd1, M_METAL, 0.5f, 0.0f, 0.85f);
        vec3 c{xb + 0.0425f * std::cos(ang), yb + 0.0425f * std::sin(ang), side * 0.080f};
        m.X = B * mTrans(c) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, ang));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.048f, 0.013f, 0.007f});
        m.X = B;
        vec3 tip{xb + 0.085f * std::cos(ang), yb + 0.085f * std::sin(ang), side * 0.080f};
        m.cyl(vec3{xb, yb, side * 0.087f}, vec3{xb, yb, side * 0.094f}, 0.010f, 0.010f, 6);
        m.st = S(0x9aa0a4, M_METAL, 0.55f, 0.0f, 0.8f);
        m.cyl(vec3{tip.x, tip.y, side * 0.086f}, vec3{tip.x, tip.y, side * 0.128f}, 0.006f, 0.006f, 6);
        m.st = S(0x2c2c30, M_PLAIN, 0.65f);
        m.box(vec3{tip.x, tip.y, side * 0.118f}, vec3{0.046f, 0.011f, 0.030f});
        m.st = S(0xff8c1a, M_PLAIN, 0.5f);
        m.box(vec3{tip.x + 0.044f, tip.y, side * 0.118f}, vec3{0.004f, 0.008f, 0.022f});
        m.box(vec3{tip.x - 0.044f, tip.y, side * 0.118f}, vec3{0.004f, 0.008f, 0.022f});
    };
    crank(-0.62f, 1.0f);
    crank(-0.62f + PI, -1.0f);

    m.X = B;
    m.st = S(0xd6d9dc, M_METAL, 0.5f, 0.0f, 0.8f);
    auto wire = [&](vec3 a, vec3 b) { m.cyl(a, b, 0.0038f, 0.0038f, 5, false); };
    const float bx0 = 0.285f, bx1 = 0.455f, bzT = 0.115f, bzB = 0.098f, byT = 0.66f, byB = 0.515f;
    for (int s = -1; s <= 1; s += 2) {
        float sz = (float)s;
        m.cyl(vec3{bx0, byT, sz * bzT}, vec3{bx1, byT, sz * bzT}, 0.006f, 0.006f, 6, false);
        m.cyl(vec3{0.30f, byB, sz * bzB}, vec3{0.44f, byB, sz * bzB}, 0.005f, 0.005f, 6, false);
        m.cyl(vec3{0.2922f, 0.59f, sz * 0.1068f}, vec3{0.4478f, 0.59f, sz * 0.1068f}, 0.004f, 0.004f, 5, false);
        for (int j = -1; j <= 1; ++j) {
            float u = j * 0.62f;
            wire(vec3{0.37f + u * 0.070f, byB, sz * bzB}, vec3{0.37f + u * 0.085f, byT, sz * bzT});
        }
    }
    m.cyl(vec3{bx0, byT, -bzT}, vec3{bx0, byT, bzT}, 0.006f, 0.006f, 6, false);
    m.cyl(vec3{bx1, byT, -bzT}, vec3{bx1, byT, bzT}, 0.006f, 0.006f, 6, false);
    m.cyl(vec3{0.30f, byB, -bzB}, vec3{0.30f, byB, bzB}, 0.005f, 0.005f, 6, false);
    m.cyl(vec3{0.44f, byB, -bzB}, vec3{0.44f, byB, bzB}, 0.005f, 0.005f, 6, false);
    m.cyl(vec3{0.2922f, 0.59f, -0.1068f}, vec3{0.2922f, 0.59f, 0.1068f}, 0.004f, 0.004f, 5, false);
    m.cyl(vec3{0.4478f, 0.59f, -0.1068f}, vec3{0.4478f, 0.59f, 0.1068f}, 0.004f, 0.004f, 5, false);
    for (int s = -1; s <= 1; s += 2) {
        float xt = s > 0 ? bx1 : bx0, xbt = s > 0 ? 0.44f : 0.30f;
        for (int k = 0; k < 5; ++k) {
            float t = (k - 2) * 0.42f;
            wire(vec3{xbt, byB, t * bzB}, vec3{xt, byT, t * bzT});
        }
    }
    for (int k = -1; k <= 1; ++k) {
        wire(vec3{0.37f + k * 0.035f, byB, -bzB}, vec3{0.37f + k * 0.035f, byB, bzB});
        wire(vec3{0.30f, byB, k * 0.05f}, vec3{0.44f, byB, k * 0.05f});
    }
    m.st = S(0xc9cdd1, M_METAL, 0.5f, 0.0f, 0.85f);
    m.cyl(vec3{0.288f, 0.66f, 0.0f}, vec3{0.247f, 0.667f, 0.0f}, 0.007f, 0.007f, 6);
    for (int s = -1; s <= 1; s += 2)
        m.cyl(vec3{0.30f, 0.515f, s * 0.075f}, vec3{0.272f, 0.452f, s * 0.058f}, 0.005f, 0.005f, 6);

    m.st = S(0xc6cacd, M_METAL, 0.46f, 0.0f, 0.9f);
    auto fender = [&](float cx, float cy, float a0, float a1, int n) {
        std::vector<vec3> pl, pr;
        for (int i = 0; i <= n; ++i) {
            float a = a0 + (a1 - a0) * i / n;
            float rr = 0.173f + 0.0015f * r.r(-1.0f, 1.0f);
            pl.push_back(vec3{cx + rr * std::cos(a), cy + rr * std::sin(a), -0.028f});
            pr.push_back(vec3{cx + rr * std::cos(a), cy + rr * std::sin(a), 0.028f});
        }
        for (int i = 0; i < n; ++i) {
            m.quad(pl[i], pl[i + 1], pr[i + 1], pr[i]);
            m.quad(pr[i], pr[i + 1], pl[i + 1], pl[i]);
        }
    };
    fender(xf, wy, 0.91f, 2.65f, 6);
    fender(xr, wy, 0.875f, 3.108f, 6);
    m.st = S(0xb8bcc0, M_METAL, 0.5f, 0.0f, 0.85f);
    for (int s = -1; s <= 1; s += 2) {
        float sz = (float)s;
        m.cyl(vec3{xf, wy, sz * 0.050f}, vec3{xf + 0.173f * std::cos(1.22f), wy + 0.173f * std::sin(1.22f), sz * 0.028f}, 0.004f, 0.004f, 5, false);
        m.cyl(vec3{xr, wy, sz * 0.036f}, vec3{xr + 0.173f * std::cos(2.76f), wy + 0.173f * std::sin(2.76f), sz * 0.028f}, 0.004f, 0.004f, 5, false);
    }
    m.cyl(vec3{0.272f, 0.455f, 0.0f}, vec3{xf + 0.173f * std::cos(1.66f), wy + 0.173f * std::sin(1.66f), 0.0f}, 0.005f, 0.005f, 6);
    m.cyl(vec3{-0.2883f, 0.262f, 0.0f}, vec3{xr + 0.173f * std::cos(0.91f), wy + 0.173f * std::sin(0.91f), 0.0f}, 0.005f, 0.005f, 6);

    m.X = X0;
    m.st = S(0x8e9296, M_METAL, 0.6f, 0.0f, 0.75f);
    m.box(vec3{-0.100f, 0.191f, -0.058f}, vec3{0.024f, 0.020f, 0.018f});
    m.cyl(vec3{-0.100f, 0.191f, -0.080f}, vec3{-0.100f, 0.191f, -0.074f}, 0.013f, 0.013f, 6);
    m.cyl(vec3{-0.105f, 0.188f, -0.066f}, vec3{-0.133f, 0.014f, -0.248f}, 0.0085f, 0.0075f, 8);
    m.st = S(0x2c2c30, M_RUBBER, 0.85f);
    m.box(vec3{-0.136f, 0.009f, -0.255f}, vec3{0.030f, 0.009f, 0.022f});
    m.X = X0;
}

static void dsPoleTop(MB &m) {
  if (NightMesh::append<grid_placed_dsPoleTop>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(123);

    m.X = X0;
    m.st = S(0x6B5843, M_WOOD, 0.86f);
    m.cyl(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0f, 2.04f, 0.0f}, 0.132f, 0.105f, 14, true);

    m.st = S(0x4C443C, M_METAL, 0.65f, 0.0f, 0.35f);
    m.cyl(vec3{0.0f, 2.02f, 0.0f}, vec3{0.0f, 2.062f, 0.0f}, 0.112f, 0.088f, 12, true);

    m.st = S(0x463E36, M_METAL, 0.70f, 0.0f, 0.20f);
    auto band = [&](float yc, float rad) {
        m.X = X0;
        m.cyl(vec3{0.0f, yc - 0.021f, 0.0f}, vec3{0.0f, yc + 0.021f, 0.0f}, rad, rad, 12, true);
    };
    band(0.08f, 0.136f);
    band(0.295f, 0.133f);
    band(0.625f, 0.129f);
    band(1.02f, 0.1235f);
    band(1.42f, 0.118f);
    band(1.83f, 0.1125f);

    auto arm = [&](float y) {
        m.X = X0 * mTrans(vec3{0.22f, y, 0.0f});
        m.st = S(0x655038, M_WOOD, 0.84f);
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.055f, 0.062f, 1.19f});
        for (int ix = -1; ix <= 1; ix += 2) {
            for (int iy = -1; iy <= 1; iy += 2) {
                m.X = X0 * mTrans(vec3{0.22f + ix * 0.050f, y + iy * 0.057f, 0.0f})
                    * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, PI * 0.25f));
                m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.011f, 0.011f, 1.19f});
            }
        }
        m.st = S(0x473D35, M_METAL, 0.72f, 0.0f, 0.25f);
        for (int iz = -1; iz <= 1; iz += 2) {
            float dj = rng.r(-0.002f, 0.002f);
            m.X = X0 * mTrans(vec3{0.22f, y, iz * 1.186f});
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.068f, 0.075f + dj, 0.011f});
        }
    };
    arm(1.02f);
    arm(1.84f);

    m.st = S(0x4B433B, M_METAL, 0.68f, 0.0f, 0.30f);
    auto armMount = [&](float y) {
        m.X = X0;
        m.box(vec3{0.124f, y, 0.0f}, vec3{0.049f, 0.052f, 0.075f});
        m.box(vec3{0.281f, y, 0.0f}, vec3{0.012f, 0.074f, 0.100f});
        for (int sz = -1; sz <= 1; sz += 2) {
            m.cyl(vec3{0.287f, y, sz * 0.055f}, vec3{0.309f, y, sz * 0.055f}, 0.015f, 0.014f, 6, true);
        }
    };
    armMount(1.02f);
    armMount(1.84f);

    m.st = S(0x51483F, M_METAL, 0.65f, 0.0f, 0.35f);
    auto strut = [&](vec3 a, vec3 b) {
        m.X = X0;
        m.cyl(a, b, 0.013f, 0.012f, 6, true);
    };
    for (int s = -1; s <= 1; s += 2) {
        strut(vec3{0.100f, 0.62f, s * 0.055f}, vec3{0.20f, 0.962f, s * 0.66f});
        strut(vec3{0.090f, 1.44f, s * 0.055f}, vec3{0.20f, 1.782f, s * 0.66f});
    }

    m.st = S(0x4B433B, M_METAL, 0.70f, 0.0f, 0.25f);
    for (int s = -1; s <= 1; s += 2) {
        m.X = X0;
        m.box(vec3{0.20f, 0.953f, s * 0.66f}, vec3{0.030f, 0.013f, 0.036f});
        m.box(vec3{0.20f, 1.773f, s * 0.66f}, vec3{0.030f, 0.013f, 0.036f});
    }

    auto insulator = [&](float ax, float ay, float az) {
        m.X = X0 * mTrans(vec3{ax, ay, az});
        m.st = S(0x4F4842, M_METAL, 0.60f, 0.0f, 0.40f);
        m.cyl(vec3{0.0f, -0.045f, 0.0f}, vec3{0.0f, 0.045f, 0.0f}, 0.026f, 0.020f, 8, true);
        m.st = S(0xE2DCCD, M_PLAIN, 0.52f);
        float dj = rng.r(-0.0018f, 0.0018f);
        m.cyl(vec3{0.0f, -0.004f, 0.0f}, vec3{0.0f, 0.210f, 0.0f}, 0.050f, 0.036f, 8, true);
        m.cyl(vec3{0.0f, 0.055f, 0.0f}, vec3{0.0f, 0.115f + dj, 0.0f}, 0.084f, 0.048f, 10, true);
        m.cyl(vec3{0.0f, 0.130f, 0.0f}, vec3{0.0f, 0.200f, 0.0f}, 0.076f, 0.044f, 10, true);
        m.st = S(0x57504A, M_METAL, 0.56f, 0.0f, 0.45f);
        m.cyl(vec3{0.0f, 0.200f, 0.0f}, vec3{0.0f, 0.258f, 0.0f}, 0.020f, 0.015f, 6, true);
    };
    for (int s = -1; s <= 1; s += 2) insulator(0.22f, 1.082f, s * 0.95f);
    insulator(0.22f, 1.082f, 0.0f);
    for (int s = -1; s <= 1; s += 2) insulator(0.22f, 1.902f, s * 0.95f);
    insulator(0.22f, 1.902f, 0.0f);

    m.X = X0;
    m.st = S(0x59655C, M_CARPAINT, 0.58f);
    m.cyl(vec3{0.40f, 0.16f, 0.0f}, vec3{0.40f, 0.74f, 0.0f}, 0.20f, 0.20f, 16, true);
    m.cyl(vec3{0.40f, 0.735f, 0.0f}, vec3{0.40f, 0.795f, 0.0f}, 0.212f, 0.212f, 16, true);
    m.st = S(0x4C554E, M_METAL, 0.64f, 0.0f, 0.20f);
    m.cyl(vec3{0.40f, 0.145f, 0.0f}, vec3{0.40f, 0.185f, 0.0f}, 0.208f, 0.208f, 16, true);
    m.st = S(0x4A443D, M_METAL, 0.70f, 0.0f, 0.25f);
    m.cyl(vec3{0.40f, 0.225f, 0.0f}, vec3{0.40f, 0.265f, 0.0f}, 0.205f, 0.205f, 12, true);
    m.cyl(vec3{0.40f, 0.645f, 0.0f}, vec3{0.40f, 0.685f, 0.0f}, 0.205f, 0.205f, 12, true);

    m.st = S(0x56514B, M_METAL, 0.60f, 0.0f, 0.40f);
    m.cyl(vec3{0.585f, 0.205f, 0.0f}, vec3{0.635f, 0.205f, 0.0f}, 0.020f, 0.018f, 6, true);

    m.st = S(0x515C54, M_METAL, 0.62f, 0.0f, 0.18f);
    for (int k = 0; k < 13; ++k) {
        float a = (-145.0f + 290.0f * k / 12.0f) * PI / 180.0f;
        float len = 0.034f + rng.r(0.0f, 0.004f);
        float yo = rng.r(-0.004f, 0.004f);
        m.X = X0 * mTrans(vec3{0.40f, 0.45f + yo, 0.0f})
            * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, a)) * mTrans(vec3{0.216f, 0.0f, 0.0f});
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{len, 0.165f, 0.007f});
    }

    m.st = S(0x473F38, M_METAL, 0.72f, 0.0f, 0.25f);
    for (int s = -1; s <= 1; s += 2) {
        m.X = X0;
        m.box(vec3{0.1725f, 0.30f, s * 0.075f}, vec3{0.0785f, 0.028f, 0.038f});
        m.box(vec3{0.1725f, 0.625f, s * 0.075f}, vec3{0.0785f, 0.028f, 0.038f});
    }

    m.X = X0;
    m.st = S(0x5A524A, M_METAL, 0.55f, 0.0f, 0.45f);
    for (int k = 0; k < 6; ++k) {
        float a = k * PI / 3.0f + 0.3f;
        float bx = 0.40f + 0.175f * std::cos(a);
        float bz = 0.175f * std::sin(a);
        m.cyl(vec3{bx, 0.783f, bz}, vec3{bx, 0.815f, bz}, 0.017f, 0.015f, 6, true);
    }

    auto bushing = [&](vec3 base) {
        m.X = X0 * mTrans(base);
        m.st = S(0xE2DCCD, M_PLAIN, 0.50f);
        m.cyl(vec3{0.0f, -0.005f, 0.0f}, vec3{0.0f, 0.058f, 0.0f}, 0.055f, 0.046f, 8, true);
        m.cyl(vec3{0.0f, 0.045f, 0.0f}, vec3{0.0f, 0.240f, 0.0f}, 0.038f, 0.028f, 8, true);
        m.cyl(vec3{0.0f, 0.075f, 0.0f}, vec3{0.0f, 0.140f, 0.0f}, 0.072f, 0.042f, 8, true);
        m.cyl(vec3{0.0f, 0.155f, 0.0f}, vec3{0.0f, 0.215f, 0.0f}, 0.064f, 0.036f, 8, true);
        m.st = S(0x57504A, M_METAL, 0.56f, 0.0f, 0.45f);
        m.cyl(vec3{0.0f, 0.200f, 0.0f}, vec3{0.0f, 0.270f, 0.0f}, 0.022f, 0.016f, 6, true);
    };
    bushing(vec3{0.40f, 0.795f, -0.085f});
    bushing(vec3{0.40f, 0.795f, 0.085f});

    m.X = X0;
    m.st = S(0x4A423B, M_METAL, 0.70f, 0.0f, 0.25f);
    m.box(vec3{0.265f, 1.42f, 0.0f}, vec3{0.033f, 0.022f, 0.66f});
    for (int s = -1; s <= 1; s += 2) {
        m.box(vec3{0.155f, 1.42f, s * 0.065f}, vec3{0.105f, 0.024f, 0.032f});
        m.cyl(vec3{0.095f, 1.24f, s * 0.045f}, vec3{0.265f, 1.405f, s * 0.45f}, 0.011f, 0.011f, 6, true);
    }

    for (int k = -1; k <= 1; ++k) {
        float z = k * 0.60f;
        m.st = S(0x4A423B, M_METAL, 0.68f, 0.0f, 0.30f);
        m.X = X0;
        m.box(vec3{0.265f, 1.452f, z}, vec3{0.048f, 0.014f, 0.045f});
        m.st = S(0xE2DCCD, M_PLAIN, 0.52f);
        m.X = X0 * mTrans(vec3{0.265f, 0.0f, z});
        float dj = rng.r(-0.002f, 0.002f);
        m.cyl(vec3{0.0f, 1.45f, 0.0f}, vec3{0.0f, 1.69f, 0.0f}, 0.034f, 0.030f, 8, true);
        m.cyl(vec3{0.0f, 1.535f, 0.0f}, vec3{0.0f, 1.60f + dj, 0.0f}, 0.060f, 0.038f, 8, true);
        m.cyl(vec3{0.0f, 1.615f, 0.0f}, vec3{0.0f, 1.675f, 0.0f}, 0.054f, 0.033f, 8, true);
        m.st = S(0x56514B, M_METAL, 0.55f, 0.0f, 0.50f);
        m.X = X0 * mTrans(vec3{0.320f, 0.0f, z});
        m.cyl(vec3{0.0f, 1.49f, 0.0f}, vec3{0.0f, 1.77f, 0.0f}, 0.018f, 0.017f, 6, true);
        m.st = S(0x4F4841, M_METAL, 0.60f, 0.0f, 0.40f);
        m.X = X0;
        m.box(vec3{0.295f, 1.665f, z}, vec3{0.036f, 0.020f, 0.020f});
        m.box(vec3{0.295f, 1.515f, z}, vec3{0.036f, 0.016f, 0.018f});
    }

    auto cable = [&](vec3 a, vec3 b, float sag, float bowX, float bowZ) {
        m.X = X0;
        m.st = S(0x1E1E20, M_RUBBER, 0.80f);
        std::vector<vec3> pts;
        float sj = sag + rng.r(-0.008f, 0.008f);
        for (int i = 0; i <= 5; ++i) {
            float t = i / 5.0f;
            vec3 p = lerp(a, b, t);
            float w = 4.0f * t * (1.0f - t);
            p.y -= sj * w;
            p.x += bowX * w;
            p.z += bowZ * w;
            pts.push_back(p);
        }
        m.tube(pts, 0.013f, 6);
    };

    cable(vec3{0.40f, 1.050f, -0.085f}, vec3{0.22f, 1.327f, -0.95f}, 0.11f, 0.03f, 0.0f);
    cable(vec3{0.40f, 1.050f, 0.085f}, vec3{0.22f, 1.327f, 0.95f}, 0.11f, 0.03f, 0.0f);
    cable(vec3{0.22f, 1.327f, -0.95f}, vec3{0.22f, 1.327f, 0.0f}, 0.13f, 0.0f, 0.0f);
    cable(vec3{0.22f, 1.327f, 0.0f}, vec3{0.22f, 1.327f, 0.95f}, 0.13f, 0.0f, 0.0f);
    cable(vec3{0.320f, 1.760f, -0.60f}, vec3{0.22f, 2.147f, -0.95f}, 0.06f, 0.08f, 0.0f);
    cable(vec3{0.320f, 1.760f, 0.0f}, vec3{0.22f, 2.147f, 0.0f}, 0.06f, 0.08f, 0.0f);
    cable(vec3{0.320f, 1.760f, 0.60f}, vec3{0.22f, 2.147f, 0.95f}, 0.06f, 0.08f, 0.0f);

    m.X = X0;
}

static void dsCondenser(MB &m)
{
  if (NightMesh::append<grid_placed_dsCondenser>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(20261225);

    const Finish fPaint = S(0xCFCBC0, M_CARPAINT, 0.52f, 0.0f, 0.15f);
    const Finish fPaint2 = S(0xC9C5BA, M_CARPAINT, 0.55f, 0.0f, 0.12f);
    const Finish fDark = S(0x25292C, M_METAL, 0.60f, 0.0f, 0.35f);
    const Finish fBlack = S(0x141618, M_METAL, 0.66f, 0.0f, 0.20f);
    const Finish fBlade = S(0x1C1F22, M_PLAIN, 0.55f, 0.0f, 0.0f);
    const Finish fRubber = S(0x1A1A1C, M_RUBBER, 0.92f, 0.0f, 0.0f);
    const Finish fStone = S(0x8B8A82, M_STONE, 0.93f, 0.0f, 0.0f);
    const Finish fGalv = S(0x8E9294, M_METAL, 0.56f, 0.0f, 0.50f);
    const Finish fSteel = S(0xB6B7B5, M_METAL, 0.52f, 0.0f, 0.80f);
    const Finish fCopper = S(0xB87333, M_METAL, 0.48f, 0.0f, 0.90f);
    const Finish fFoam = S(0xE3E0D6, M_PLAIN, 0.88f, 0.0f, 0.0f);
    const Finish fRust = S(0x7A4B2B, M_METAL, 0.92f, 0.0f, 0.08f);
    const Finish fName = S(0xAEB0AE, M_METAL, 0.50f, 0.0f, 0.85f);
    const Finish fEtch = S(0x5D6265, M_METAL, 0.58f, 0.0f, 0.40f);

    m.st = fStone;
    m.X = X0 * mTrans(vec3{0.0f, 0.0325f, 0.0f});
    m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.4f, 0.0325f, 0.4f}, 0.010f);

    m.st = fRubber;
    for (int sx = -1; sx <= 1; sx += 2) for (int sz = -1; sz <= 1; sz += 2) {
        m.X = X0;
        m.cyl(vec3{0.285f * sx, 0.065f, 0.285f * sz}, vec3{0.285f * sx, 0.085f, 0.285f * sz}, 0.045f, 0.040f, 8, true);
    }

    m.st = fDark;
    m.X = X0 * mTrans(vec3{0.0f, 0.100f, 0.0f});
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.340f, 0.015f, 0.340f});

    m.st = fPaint;
    for (int sx = -1; sx <= 1; sx += 2) for (int sz = -1; sz <= 1; sz += 2) {
        m.X = X0;
        m.cyl(vec3{0.340f * sx, 0.090f, 0.340f * sz}, vec3{0.340f * sx, 0.790f, 0.340f * sz}, 0.020f, 0.020f, 10, true);
    }

    m.st = fDark;
    m.X = X0 * mTrans(vec3{0.0f, 0.385f, 0.0f});
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.315f, 0.275f, 0.315f});

    for (int s = 0; s < 4; ++s) {
        const mat4 R = X0 * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, s * PI * 0.5f));
        m.st = fPaint;
        m.X = R * mTrans(vec3{0.0f, 0.695f, 0.350f});
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.322f, 0.070f, 0.010f});
        m.X = R * mTrans(vec3{0.0f, 0.135f, 0.350f});
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.322f, 0.020f, 0.011f});
        m.X = R * mTrans(vec3{0.0f, 0.608f, 0.350f});
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.322f, 0.020f, 0.011f});
        m.st = fDark;
        for (int j = -1; j <= 1; j += 2) {
            m.X = R * mTrans(vec3{0.105f * j, 0.380f, 0.320f});
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.011f, 0.245f, 0.007f});
        }
        m.st = fPaint;
        for (int i = 0; i < 11; ++i) {
            const float y = 0.167f + i * 0.0410f;
            m.X = R * mTrans(vec3{0.0f, y, 0.342f}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, 0.56f + rng.r(-0.025f, 0.025f)));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.322f, 0.0016f, 0.020f});
        }
        m.st = fGalv;
        m.X = R;
        for (int j = -1; j <= 1; j += 2)
            m.cyl(vec3{0.260f * j, 0.735f, 0.359f}, vec3{0.260f * j, 0.735f, 0.365f}, 0.0055f, 0.0055f, 6, true);
    }

    m.st = fPaint2;
    m.X = X0 * mTrans(vec3{0.0f, 0.780f, 0.0f});
    m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.360f, 0.015f, 0.360f}, 0.008f);

    m.st = fPaint;
    m.X = X0;
    m.cyl(vec3{0.0f, 0.790f, 0.0f}, vec3{0.0f, 0.808f, 0.0f}, 0.300f, 0.288f, 28, true);

    m.st = fBlack;
    m.cyl(vec3{0.0f, 0.808f, 0.0f}, vec3{0.0f, 0.811f, 0.0f}, 0.264f, 0.264f, 20, true);

    m.st = fDark;
    m.cyl(vec3{0.0f, 0.807f, 0.0f}, vec3{0.0f, 0.846f, 0.0f}, 0.043f, 0.034f, 14, true);

    m.st = fBlade;
    for (int b = 0; b < 5; ++b) {
        const float ya = 0.35f + b * TAU / 5.0f;
        m.X = X0 * mTrans(vec3{0.0f, 0.827f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, ya)) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, 0.20f)) * mTrans(vec3{0.072f, 0.0f, 0.0f});
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.042f, 0.0022f, 0.040f});
        m.X = X0 * mTrans(vec3{0.0f, 0.827f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, ya)) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, 0.28f)) * mTrans(vec3{0.175f, 0.0f, 0.0f});
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.070f, 0.0020f, 0.040f});
    }

    m.st = fGalv;
    m.X = X0;
    std::vector<vec3> ring;
    ring.reserve(19);
    for (int i = 0; i < 18; ++i) {
        const float a = i * TAU / 18.0f;
        ring.push_back(vec3{std::cos(a) * 0.286f, 0.8425f, std::sin(a) * 0.286f});
    }
    ring.push_back(ring[0]);
    m.tube(ring, 0.0045f, 5);
    ring.clear();
    for (int i = 0; i < 14; ++i) {
        const float a = i * TAU / 14.0f;
        ring.push_back(vec3{std::cos(a) * 0.175f, 0.8455f, std::sin(a) * 0.175f});
    }
    ring.push_back(ring[0]);
    m.tube(ring, 0.0032f, 5);
    for (int i = 0; i < 10; ++i) {
        const float a = (i + 0.5f) * TAU / 10.0f;
        m.X = X0 * mTrans(vec3{0.0f, 0.8455f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, a));
        m.box(vec3{0.166f, 0.0f, 0.0f}, vec3{0.122f, 0.0025f, 0.0035f});
    }
    m.st = fDark;
    m.X = X0;
    m.cyl(vec3{0.0f, 0.845f, 0.0f}, vec3{0.0f, 0.8495f, 0.0f}, 0.049f, 0.040f, 14, true);

    m.st = fGalv;
    m.X = X0 * mTrans(vec3{0.160f, 0.380f, 0.355f});
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.120f, 0.075f, 0.005f});
    m.X = X0 * mTrans(vec3{0.160f, 0.380f, 0.361f});
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.085f, 0.048f, 0.0015f});
    m.st = fSteel;
    m.X = X0;
    for (int ix = -1; ix <= 1; ix += 2) for (int iy = -1; iy <= 1; iy += 2)
        m.cyl(vec3{0.160f + 0.095f * ix, 0.380f + 0.055f * iy, 0.358f}, vec3{0.160f + 0.095f * ix, 0.380f + 0.055f * iy, 0.364f}, 0.0045f, 0.0045f, 6, true);

    auto pipeLine = [&](float px, float py0, float rcu, float rins, float rboot) {
        std::vector<vec3> path;
        for (int i = 0; i <= 4; ++i) {
            const float a = i * (PI * 0.5f) / 4.0f;
            path.push_back(vec3{px, py0 - 0.008f + 0.008f * std::cos(a), 0.372f + 0.008f * std::sin(a)});
        }
        path.push_back(vec3{px, py0 - 0.030f, 0.380f});
        path.push_back(vec3{px, py0 - 0.080f, 0.380f});
        m.st = fCopper;
        m.X = X0;
        m.tube(path, rcu, 8);
        m.st = fFoam;
        m.cyl(vec3{px, py0 - 0.075f, 0.380f}, vec3{px, 0.095f, 0.380f}, rins, rins, 10, true);
        m.st = fRubber;
        m.cyl(vec3{px, py0 - 0.079f, 0.380f}, vec3{px, py0 - 0.062f, 0.380f}, rins + 0.003f, rins + 0.003f, 10, true);
        m.cyl(vec3{px, 0.055f, 0.380f}, vec3{px, 0.112f, 0.380f}, rboot, rboot * 0.85f, 10, true);
        m.st = fCopper;
        m.cyl(vec3{px, py0, 0.356f}, vec3{px, py0, 0.374f}, rcu + 0.007f, rcu + 0.007f, 8, true);
    };
    pipeLine(0.225f, 0.425f, 0.0075f, 0.016f, 0.019f);
    pipeLine(0.155f, 0.365f, 0.0055f, 0.012f, 0.016f);

    m.st = fDark;
    m.X = X0;
    for (int c = 0; c < 2; ++c) {
        const float yy = c == 0 ? 0.215f : 0.555f;
        for (int p = 0; p < 2; ++p) {
            const float px = p == 0 ? 0.225f : 0.155f;
            m.X = X0 * mTrans(vec3{px, yy, 0.360f});
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.023f, 0.0075f, 0.010f});
        }
    }

    m.st = fName;
    m.X = X0 * mTrans(vec3{0.362f, 0.705f, -0.060f});
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.003f, 0.033f, 0.072f});
    m.st = fSteel;
    m.X = X0;
    for (int iy = -1; iy <= 1; iy += 2) for (int iz = -1; iz <= 1; iz += 2)
        m.cyl(vec3{0.363f, 0.705f + 0.024f * iy, -0.060f + 0.055f * iz}, vec3{0.368f, 0.705f + 0.024f * iy, -0.060f + 0.055f * iz}, 0.0045f, 0.0045f, 6, true);
    m.st = fEtch;
    m.X = X0;
    m.box(vec3{0.3655f, 0.718f, -0.060f}, vec3{0.0010f, 0.003f, 0.050f});
    m.box(vec3{0.3655f, 0.706f, -0.068f}, vec3{0.0010f, 0.0022f, 0.040f});
    m.box(vec3{0.3655f, 0.696f, -0.064f}, vec3{0.0010f, 0.0022f, 0.044f});

    m.st = fPaint;
    m.X = X0 * mTrans(vec3{0.353f, 0.712f, 0.160f});
    m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{0.013f, 0.034f + rng.r(-0.004f, 0.004f), 0.052f}, 10, 6);
    m.X = X0 * mTrans(vec3{-0.170f, 0.700f, 0.353f});
    m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{0.058f, 0.030f, 0.012f + rng.r(0.0f, 0.003f)}, 10, 6);
    m.st = fPaint2;
    m.X = X0 * mTrans(vec3{-0.285f, 0.787f, -0.275f});
    m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{0.050f, 0.013f, 0.042f}, 10, 6);

    m.st = fRust;
    m.X = X0 * mTrans(vec3{0.339f + rng.r(-0.002f, 0.002f), 0.098f, -0.275f});
    m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{0.006f, 0.014f, 0.045f}, 8, 5);
    m.X = X0 * mTrans(vec3{0.356f + rng.r(-0.003f, 0.003f), 0.135f, -0.210f + rng.r(-0.01f, 0.01f)});
    m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{0.008f, 0.012f, 0.038f}, 8, 5);
    m.X = X0 * mTrans(vec3{0.376f, 0.063f, 0.120f + rng.r(-0.02f, 0.02f)});
    m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{0.017f, 0.0035f, 0.040f}, 8, 5);

    m.X = X0;
}

static void dsToolChest(MB &m) {
  if (NightMesh::append<grid_placed_dsToolChest>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(123);
    auto red = S(0xB41E16, M_CARPAINT, 0.48f, 0.0f, 0.25f);
    auto redDark = S(0x6E130F, M_CARPAINT, 0.65f, 0.0f, 0.15f);
    auto shadow = S(0x160C0A, M_PLAIN, 0.92f, 0.0f, 0.0f);
    auto rubber = S(0x141619, M_RUBBER, 0.88f, 0.0f, 0.0f);
    auto chrome = S(0xDDE2E5, M_METAL, 0.19f, 0.0f, 1.0f);
    auto steel = S(0x7C8388, M_METAL, 0.52f, 0.0f, 0.65f);
    auto iron = S(0x2B3035, M_METAL, 0.62f, 0.0f, 0.55f);
    auto rust = S(0x5A3625, M_METAL, 0.86f, 0.0f, 0.25f);
    auto cloth = S(0x3E7C8A, M_CLOTH, 0.96f, 0.0f, 0.0f);

    m.X = X0;
    m.st = red;
    m.roundBox(vec3{0.0f, 0.4525f, 0.0f}, vec3{0.210f, 0.3475f, 0.322f}, 0.010f);
    m.st = shadow;
    m.box(vec3{0.2105f, 0.4520f, 0.0f}, vec3{0.0015f, 0.3400f, 0.3040f});

    m.st = red;
    m.roundBox(vec3{0.0f, 0.819f, 0.0f}, vec3{0.230f, 0.019f, 0.350f}, 0.008f);
    m.st = steel;
    m.box(vec3{0.231f, 0.819f, 0.0f}, vec3{0.004f, 0.012f, 0.342f});
    m.st = rubber;
    m.box(vec3{-0.002f, 0.841f, 0.0f}, vec3{0.200f, 0.003f, 0.320f});

    const float yb[6] = {0.117f, 0.249f, 0.381f, 0.513f, 0.620f, 0.717f};
    const float yt[6] = {0.242f, 0.374f, 0.506f, 0.613f, 0.710f, 0.787f};
    const float sl[6] = {0.0f, 0.0f, 0.220f, 0.0f, 0.0f, 0.0f};
    for (int i = 0; i < 6; ++i) {
        float yc = 0.5f * (yb[i] + yt[i]);
        float hy = 0.5f * (yt[i] - yb[i]) - 0.0015f;
        m.st = red;
        m.roundBox(vec3{0.222f + sl[i], yc, 0.0f}, vec3{0.012f, hy, 0.305f}, 0.006f);
        float xf = 0.234f + sl[i];
        float xb = 0.270f + sl[i];
        float yh = yt[i] - 0.023f;
        m.st = chrome;
        m.cyl(vec3{xb, yh, -0.235f}, vec3{xb, yh, 0.235f}, 0.008f, 0.008f, 8, true);
        for (int k = -1; k <= 1; k += 2) {
            m.cyl(vec3{xf - 0.004f, yh, 0.215f * k}, vec3{xb, yh, 0.215f * k}, 0.009f, 0.009f, 6, true);
        }
    }
    m.st = chrome;
    m.cyl(vec3{0.233f, 0.764f, 0.268f}, vec3{0.247f, 0.764f, 0.268f}, 0.011f, 0.011f, 10, true);
    m.st = shadow;
    m.box(vec3{0.2475f, 0.764f, 0.268f}, vec3{0.001f, 0.0055f, 0.0018f});

    m.st = redDark;
    m.box(vec3{0.312f, 0.395f, 0.0f}, vec3{0.120f, 0.009f, 0.300f});
    m.box(vec3{0.312f, 0.429f, -0.294f}, vec3{0.120f, 0.041f, 0.006f});
    m.box(vec3{0.312f, 0.429f, 0.294f}, vec3{0.120f, 0.041f, 0.006f});
    m.st = rubber;
    m.box(vec3{0.322f, 0.4055f, 0.0f}, vec3{0.104f, 0.0015f, 0.282f});
    m.st = steel;
    m.box(vec3{0.315f, 0.435f, -0.304f}, vec3{0.118f, 0.010f, 0.004f});
    m.box(vec3{0.315f, 0.435f, 0.304f}, vec3{0.118f, 0.010f, 0.004f});

    for (int i = 0; i < 5; ++i) {
        float L = 0.135f + 0.014f * i;
        float cz = -0.200f + 0.100f * i;
        float cx = 0.320f + r.r(-0.004f, 0.004f);
        float ang = r.r(-0.07f, 0.07f);
        m.X = X0 * mTrans(vec3{cx, 0.407f, cz}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, ang));
        float ox = -0.5f * L;
        float rr = 0.015f + 0.02f * L;
        float xr = 0.5f * L - 0.014f;
        m.st = chrome;
        m.box(vec3{0.0f, 0.0055f, 0.0f}, vec3{0.5f * L - 0.030f, 0.0055f, 0.0065f});
        m.cyl(vec3{xr, 0.0f, 0.0f}, vec3{xr, 0.011f, 0.0f}, rr, rr, 10, true);
        m.st = shadow;
        m.cyl(vec3{xr, 0.011f, 0.0f}, vec3{xr, 0.0122f, 0.0f}, rr * 0.48f, rr * 0.48f, 8, true);
        m.st = chrome;
        m.box(vec3{ox + 0.030f, 0.0055f, 0.0f}, vec3{0.008f, 0.0055f, 0.0135f});
        m.box(vec3{ox + 0.018f, 0.0055f, 0.0095f}, vec3{0.014f, 0.0055f, 0.004f});
        m.box(vec3{ox + 0.018f, 0.0055f, -0.0095f}, vec3{0.014f, 0.0055f, 0.004f});
    }
    m.X = X0;

    auto caster = [&](float cx, float cz, float ang) {
        m.X = X0 * mTrans(vec3{cx, 0.0f, cz}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, ang));
        m.st = rubber;
        m.cyl(vec3{0.012f, 0.042f, -0.014f}, vec3{0.012f, 0.042f, 0.014f}, 0.042f, 0.042f, 12, true);
        m.st = steel;
        m.cyl(vec3{0.012f, 0.042f, -0.017f}, vec3{0.012f, 0.042f, 0.017f}, 0.016f, 0.016f, 8, true);
        m.st = chrome;
        m.cyl(vec3{0.012f, 0.042f, -0.028f}, vec3{0.012f, 0.042f, 0.028f}, 0.0065f, 0.0065f, 6, true);
        m.st = iron;
        m.box(vec3{0.012f, 0.068f, -0.020f}, vec3{0.022f, 0.024f, 0.004f});
        m.box(vec3{0.012f, 0.068f, 0.020f}, vec3{0.022f, 0.024f, 0.004f});
        m.st = rust;
        m.box(vec3{0.0f, 0.100f, 0.0f}, vec3{0.050f, 0.011f, 0.044f});
    };
    caster(-0.140f, -0.255f, r.r(-0.22f, 0.22f));
    caster(0.140f, -0.255f, r.r(-0.22f, 0.22f));
    caster(-0.140f, 0.255f, r.r(-0.22f, 0.22f));
    caster(0.140f, 0.255f, r.r(-0.22f, 0.22f));
    m.X = X0;

    for (int side = -1; side <= 1; side += 2) {
        m.st = chrome;
        m.cyl(vec3{-0.105f, 0.695f, 0.340f * side}, vec3{0.125f, 0.695f, 0.340f * side}, 0.009f, 0.009f, 8, true);
        for (int k = -1; k <= 1; k += 2) {
            float x = (k < 0 ? -0.075f : 0.095f);
            m.cyl(vec3{x, 0.695f, 0.318f * side}, vec3{x, 0.695f, 0.340f * side}, 0.008f, 0.008f, 6, true);
        }
        m.st = steel;
        for (int ix = -1; ix <= 1; ix += 2) {
            for (int iy = 0; iy < 2; ++iy) {
                float x = 0.160f * ix;
                float y = (iy == 0 ? 0.200f : 0.755f);
                m.cyl(vec3{x, y, 0.320f * side}, vec3{x, y, 0.326f * side}, 0.006f, 0.006f, 6, true);
            }
        }
    }
    m.X = X0;

    m.X = X0 * mTrans(vec3{-0.060f, 0.844f, -0.170f});
    m.st = iron;
    m.cyl(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0f, 0.020f, 0.0f}, 0.072f, 0.072f, 14, true);
    m.st = chrome;
    for (int k = -1; k <= 1; k += 2) {
        m.cyl(vec3{0.0f, 0.020f, 0.054f * k}, vec3{0.0f, 0.028f, 0.054f * k}, 0.0085f, 0.0085f, 6, true);
    }
    m.st = iron;
    m.roundBox(vec3{-0.035f, 0.0825f, 0.0f}, vec3{0.023f, 0.0625f, 0.043f}, 0.006f);
    m.roundBox(vec3{0.031f, 0.0725f, 0.0f}, vec3{0.019f, 0.0525f, 0.040f}, 0.006f);
    m.box(vec3{-0.003f, 0.041f, 0.0f}, vec3{0.057f, 0.014f, 0.025f});
    m.st = chrome;
    m.box(vec3{-0.008f, 0.108f, 0.0f}, vec3{0.005f, 0.028f, 0.040f});
    m.box(vec3{0.008f, 0.100f, 0.0f}, vec3{0.005f, 0.024f, 0.038f});
    m.cyl(vec3{-0.058f, 0.061f, 0.0f}, vec3{0.105f, 0.061f, 0.0f}, 0.009f, 0.009f, 10, true);
    m.cyl(vec3{0.095f, 0.061f, -0.100f}, vec3{0.095f, 0.061f, 0.100f}, 0.0065f, 0.0065f, 8, true);
    m.ball(vec3{0.095f, 0.061f, -0.100f}, vec3{0.011f, 0.011f, 0.011f}, 8, 5);
    m.ball(vec3{0.095f, 0.061f, 0.100f}, vec3{0.011f, 0.011f, 0.011f}, 8, 5);
    m.st = iron;
    m.cyl(vec3{0.046f, 0.061f, 0.0f}, vec3{0.072f, 0.061f, 0.0f}, 0.018f, 0.018f, 10, true);
    m.cyl(vec3{0.086f, 0.061f, 0.0f}, vec3{0.110f, 0.061f, 0.0f}, 0.016f, 0.016f, 10, true);
    m.st = steel;
    m.box(vec3{-0.035f, 0.146f, 0.0f}, vec3{0.018f, 0.004f, 0.028f});
    m.X = X0;

    m.X = X0 * mTrans(vec3{0.030f, 0.844f, 0.200f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, -0.20f));
    m.st = chrome;
    m.cyl(vec3{0.085f, 0.0f, 0.0f}, vec3{0.085f, 0.026f, 0.0f}, 0.026f, 0.026f, 14, true);
    m.roundBox(vec3{0.050f, 0.013f, 0.0f}, vec3{0.038f, 0.013f, 0.012f}, 0.004f);
    m.cyl(vec3{-0.060f, 0.014f, 0.0f}, vec3{0.050f, 0.014f, 0.0f}, 0.008f, 0.008f, 8, true);
    m.cyl(vec3{0.085f, 0.026f, 0.0f}, vec3{0.085f, 0.050f, 0.0f}, 0.013f, 0.013f, 10, true);
    m.st = shadow;
    m.cyl(vec3{0.085f, 0.050f, 0.0f}, vec3{0.085f, 0.0512f, 0.0f}, 0.0065f, 0.0065f, 8, true);
    m.st = rubber;
    m.cyl(vec3{-0.148f, 0.015f, 0.0f}, vec3{-0.050f, 0.015f, 0.0f}, 0.015f, 0.013f, 12, true);
    m.st = chrome;
    m.cyl(vec3{-0.157f, 0.015f, 0.0f}, vec3{-0.145f, 0.015f, 0.0f}, 0.015f, 0.015f, 8, true);
    m.cyl(vec3{-0.054f, 0.015f, 0.0f}, vec3{-0.040f, 0.015f, 0.0f}, 0.0145f, 0.0145f, 8, true);
    m.st = steel;
    m.cyl(vec3{0.085f, 0.026f, 0.019f}, vec3{0.085f, 0.032f, 0.019f}, 0.006f, 0.006f, 6, true);
    m.X = X0;

    m.X = X0 * mTrans(vec3{0.105f, 0.844f, 0.020f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.10f));
    vec3 p[4][5];
    for (int j = 0; j < 4; ++j) {
        for (int i = 0; i < 5; ++i) {
            float u = i / 4.0f;
            float v = j / 3.0f;
            float h = 0.0f;
            if (i > 0 && i < 4 && j > 0 && j < 3) {
                h = 0.009f + 0.006f * std::sin(u * PI * 1.3f + 0.5f) * std::sin(v * PI)
                    + 0.004f * std::sin(u * PI * 2.0f + v * PI * 1.7f);
                h = clampf(h, 0.002f, 0.024f) + r.r(0.0f, 0.002f);
            }
            p[j][i] = vec3{-0.075f + 0.150f * u, h, -0.060f + 0.120f * v};
        }
    }
    m.st = cloth;
    for (int j = 0; j < 3; ++j) {
        for (int i = 0; i < 4; ++i) {
            m.quad(p[j][i], p[j][i + 1], p[j + 1][i + 1], p[j + 1][i]);
            m.quad(p[j + 1][i], p[j + 1][i + 1], p[j][i + 1], p[j][i]);
        }
    }
    std::vector<vec3> fold;
    for (int i = 0; i < 5; ++i) {
        float t = i / 4.0f;
        fold.push_back(vec3{-0.065f + 0.130f * t, 0.007f, 0.040f + 0.007f * std::sin(t * TAU * 0.75f + 0.4f)});
    }
    m.tube(fold, 0.007f, 6);
    m.X = X0;
}

static void dsVerandah(MB &m)
{
  if (NightMesh::append<grid_placed_dsVerandah>(m, 123u)) return;
    const mat4 X0 = m.X;
    const float DECK = 0.16f;
    Rng r(123);

    for (int i = 0; i < 25; ++i) {
        float zc = -1.92f + i * 0.16f;
        float hw = 0.073f - r.r(0.0f, 0.0015f);
        int col = r.i(3) == 0 ? 0x9A7650 : (r.i(2) == 0 ? 0x886545 : 0x7C5C3E);
        m.st = S(col, M_WOOD, r.r(0.74f, 0.85f));
        m.box(vec3{0.0f, 0.14f, zc + r.r(-0.001f, 0.001f)}, vec3{0.85f, 0.02f, hw});
    }

    m.st = S(0x5C4029, M_WOOD, 0.78f);
    m.box(vec3{0.835f, 0.10f, 0.0f}, vec3{0.015f, 0.06f, 2.0f});
    for (int s = -1; s <= 1; s += 2) {
        m.box(vec3{0.0f, 0.10f, 1.985f * s}, vec3{0.85f, 0.06f, 0.015f});
        m.box(vec3{0.72f * s, 0.085f, 0.0f}, vec3{0.05f, 0.035f, 1.98f});
    }
    for (int i = -2; i <= 2; ++i)
        m.box(vec3{0.0f, 0.09f, i * 0.9f}, vec3{0.80f, 0.03f, 0.045f});

    m.st = S(0x8A847B, M_STONE, 0.93f);
    for (int s = -1; s <= 1; s += 2)
        for (int i = -1; i <= 1; ++i)
            m.box(vec3{0.72f * s, 0.025f, i * 1.8f}, vec3{0.10f, 0.025f, 0.17f});

    auto addPost = [&](float px, float pz, float topY) {
        m.X = X0;
        m.st = S(0x5A3E27, M_WOOD, 0.72f);
        m.box(vec3{px, DECK + 0.055f, pz}, vec3{0.095f, 0.055f, 0.095f});
        float yB = DECK + 0.11f;
        float yT = topY - 0.11f;
        float h = yT - yB;
        float ya[8] = {0.0f, 0.05f, 0.10f, 0.16f, h - 0.24f, h - 0.19f, h - 0.15f, h - 0.10f};
        float yb[8] = {0.05f, 0.10f, 0.16f, h - 0.24f, h - 0.19f, h - 0.15f, h - 0.10f, h};
        float ra[8] = {0.092f, 0.104f, 0.074f, 0.070f, 0.062f, 0.086f, 0.090f, 0.068f};
        float rb[8] = {0.104f, 0.074f, 0.070f, 0.062f, 0.086f, 0.090f, 0.068f, 0.096f};
        m.st = S(0xD9CCB6, M_WOOD, 0.62f);
        for (int i = 0; i < 8; ++i)
            m.cyl(vec3{px, yB + ya[i], pz}, vec3{px, yB + yb[i], pz}, ra[i], rb[i], 10, true);
        m.st = S(0x5A3E27, M_WOOD, 0.72f);
        m.box(vec3{px, yT + 0.055f, pz}, vec3{0.095f, 0.055f, 0.095f});
        m.st = S(0x2F3236, M_METAL, 0.55f, 0.0f, 0.5f);
        for (int s = -1; s <= 1; s += 2)
            m.cyl(vec3{px + 0.095f, DECK + 0.05f, pz + 0.045f * s},
                  vec3{px + 0.108f, DECK + 0.05f, pz + 0.045f * s}, 0.012f, 0.012f, 6, true);
    };

    addPost(0.70f, -1.86f, 2.197f);
    addPost(0.70f, 1.86f, 2.197f);
    addPost(-0.70f, -1.86f, 2.581f);
    addPost(-0.70f, 1.86f, 2.581f);

    auto addBracket = [&](float px, float topY, float pz, float sgn, float W, float H) {
        m.X = X0;
        m.st = S(0x5A3E27, M_WOOD, 0.70f);
        const int SE = 6;
        const float tx = 0.035f;
        float az[7], ay[7], pzA[8], pyA[8];
        for (int i = 0; i <= SE; ++i) {
            float a = (float)i / (float)SE * 1.5707963f;
            az[i] = pz + sgn * W * (1.0f - std::sin(a));
            ay[i] = topY - H * (1.0f - std::cos(a));
        }
        pzA[0] = pz; pyA[0] = topY;
        for (int i = 0; i <= SE; ++i) {
            int idx = (sgn > 0.0f) ? (1 + i) : (1 + SE - i);
            pzA[idx] = az[i]; pyA[idx] = ay[i];
        }
        float xp = px + tx, xm = px - tx;
        for (int k = 1; k <= 5; k += 2) {
            m.quad(vec3{xp, pyA[0], pzA[0]}, vec3{xp, pyA[k], pzA[k]},
                   vec3{xp, pyA[k + 1], pzA[k + 1]}, vec3{xp, pyA[k + 2], pzA[k + 2]});
            m.quad(vec3{xm, pyA[0], pzA[0]}, vec3{xm, pyA[k + 2], pzA[k + 2]},
                   vec3{xm, pyA[k + 1], pzA[k + 1]}, vec3{xm, pyA[k], pzA[k]});
        }
        for (int i = 0; i < SE; ++i) {
            vec3 a0{xp, ay[i], az[i]}, b0{xm, ay[i], az[i]};
            vec3 c0{xm, ay[i + 1], az[i + 1]}, d0{xp, ay[i + 1], az[i + 1]};
            if (sgn > 0.0f) m.quad(a0, b0, c0, d0);
            else m.quad(b0, a0, d0, c0);
        }
    };

    for (int s = -1; s <= 1; s += 2) {
        addBracket(0.70f, 2.197f, 1.86f * s, (float)(-s), 0.34f, 0.36f);
        addBracket(0.70f, 2.197f, 1.86f * s, (float)s, 0.115f, 0.18f);
        addBracket(-0.70f, 2.581f, 1.86f * s, (float)(-s), 0.34f, 0.36f);
        addBracket(-0.70f, 2.581f, 1.86f * s, (float)s, 0.115f, 0.18f);
    }

    m.X = X0;
    m.st = S(0x523821, M_WOOD, 0.72f);
    m.box(vec3{0.70f, 2.257f, 0.0f}, vec3{0.04f, 0.06f, 1.98f});
    m.box(vec3{-0.70f, 2.646f, 0.0f}, vec3{0.04f, 0.065f, 1.98f});

    m.st = S(0x2F3236, M_METAL, 0.55f, 0.0f, 0.5f);
    for (int i = -4; i <= 4; ++i) {
        float z = i * 0.475f;
        m.box(vec3{0.662f, 2.29f, z}, vec3{0.006f, 0.055f, 0.026f});
        m.box(vec3{-0.662f, 2.68f, z}, vec3{0.006f, 0.055f, 0.026f});
    }

    const float rAng = 0.275f;
    const float rL = 1.70f;
    m.X = X0 * mTrans(vec3{-0.82f, 2.88f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, -rAng));
    m.st = S(0x3B3027, M_WOOD, 0.86f);
    m.box(vec3{rL * 0.5f, -0.0225f, 0.0f}, vec3{rL * 0.5f, 0.0225f, 1.97f});
    m.st = S(0x463222, M_WOOD, 0.74f);
    m.box(vec3{rL + 0.015f, -0.045f, 0.0f}, vec3{0.015f, 0.055f, 1.985f});
    for (int s = -1; s <= 1; s += 2)
        m.box(vec3{rL * 0.5f + 0.015f, -0.045f, 1.985f * s},
              vec3{rL * 0.5f + 0.015f, 0.055f, 0.015f});
    m.st = S(0x4C3420, M_WOOD, 0.82f);
    for (int i = -4; i <= 4; ++i)
        m.box(vec3{rL * 0.5f, -0.095f, i * 0.475f}, vec3{rL * 0.5f - 0.02f, 0.05f, 0.032f});

    const mat4 XRoof = m.X;
    const float zp = 0.28f, zlim = 1.96f;
    for (int rw = 0; rw < 6; ++rw) {
        float off = (rw & 1) ? 0.14f : 0.0f;
        for (int j = -1; j <= 14; ++j) {
            float lo = -zlim + off + j * zp;
            float hi = lo + zp;
            float clo = std::max(lo, -zlim) + 0.0025f;
            float chi = std::min(hi, zlim) - 0.0025f;
            if (chi - clo < 0.05f) continue;
            int col = r.i(4) == 0 ? 0x5A4B3C : (r.i(3) == 0 ? 0x4A4036 : (r.i(2) == 0 ? 0x62523F : 0x463C33));
            m.st = S(col, M_WOOD, r.r(0.80f, 0.92f));
            float len = r.r(0.315f, 0.34f);
            float th = r.r(0.008f, 0.011f);
            float hw = 0.5f * (chi - clo) - r.r(0.0f, 0.002f);
            float tilt = r.r(0.035f, 0.060f);
            float yaw = r.r(-0.028f, 0.028f);
            float cx = rw * 0.274f + len * 0.5f + r.r(-0.006f, 0.006f);
            float cy = th * std::cos(tilt) + len * 0.5f * std::sin(tilt) - 0.0006f;
            float cz = 0.5f * (clo + chi) + r.r(-0.004f, 0.004f);
            m.X = XRoof * mTrans(vec3{cx, cy, cz})
                 * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, tilt))
                 * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{len * 0.5f, th, hw});
        }
    }
    m.X = X0;

    m.st = S(0x4B5157, M_METAL, 0.55f, 0.0f, 0.65f);
    m.cyl(vec3{0.795f, 2.28f, -1.965f}, vec3{0.795f, 2.28f, 1.965f}, 0.05f, 0.05f, 10, true);
    m.st = S(0x2F3236, M_METAL, 0.55f, 0.0f, 0.5f);
    for (int i = -2; i <= 2; ++i)
        m.box(vec3{0.812f, 2.318f, i * 0.78f}, vec3{0.03f, 0.012f, 0.022f});
    m.st = S(0x4B5157, M_METAL, 0.55f, 0.0f, 0.65f);
    m.cyl(vec3{0.822f, 0.04f, 1.945f}, vec3{0.822f, 2.25f, 1.945f}, 0.026f, 0.026f, 8, true);
    m.st = S(0x2F3236, M_METAL, 0.55f, 0.0f, 0.5f);
    m.box(vec3{0.762f, 1.50f, 1.915f}, vec3{0.058f, 0.012f, 0.042f});
    m.st = S(0x7D786F, M_STONE, 0.93f);
    m.box(vec3{0.822f, 0.02f, 1.93f}, vec3{0.026f, 0.02f, 0.055f});

    m.st = S(0xD9CCB6, M_WOOD, 0.62f);
    for (int s = -1; s <= 1; s += 2) {
        float zc = 1.251f * s;
        m.box(vec3{0.70f, 1.08f, zc}, vec3{0.045f, 0.03f, 0.609f});
        m.box(vec3{0.70f, 0.28f, zc}, vec3{0.036f, 0.03f, 0.609f});
        m.box(vec3{0.0f, 1.08f, 1.86f * s}, vec3{0.70f, 0.03f, 0.045f});
        m.box(vec3{0.0f, 0.28f, 1.86f * s}, vec3{0.70f, 0.03f, 0.036f});
    }

    for (int s = -1; s <= 1; s += 2) {
        m.st = S(0xD9CCB6, M_WOOD, 0.62f);
        m.box(vec3{0.70f, 0.66f, 0.642f * s}, vec3{0.042f, 0.50f, 0.042f});
        m.st = S(0x5A3E27, M_WOOD, 0.72f);
        m.box(vec3{0.70f, 1.175f, 0.642f * s}, vec3{0.052f, 0.018f, 0.052f});
        m.st = S(0x3A332B, M_METAL, 0.50f, 0.0f, 0.6f);
        m.ball(vec3{0.70f, 1.229f, 0.642f * s}, vec3{0.036f, 0.036f, 0.036f}, 8, 5);
    }

    m.st = S(0xD9CCB6, M_WOOD, 0.62f);
    for (int s = -1; s <= 1; s += 2) {
        float lo = 0.642f + 0.055f;
        float hi = 1.86f - 0.09f;
        for (int i = 0; i < 9; ++i) {
            float z = (lo + (i + 0.5f) * (hi - lo) / 9.0f) * s;
            float rm = r.r(0.021f, 0.026f);
            m.cyl(vec3{0.70f, 0.31f, z}, vec3{0.70f, 0.60f, z}, 0.014f, rm, 6, false);
            m.cyl(vec3{0.70f, 0.60f, z}, vec3{0.70f, 1.05f, z}, rm, 0.014f, 6, false);
        }
        float slo = -0.70f + 0.085f;
        float shi = 0.70f - 0.085f;
        for (int i = 0; i < 11; ++i) {
            float x = slo + (i + 0.5f) * (shi - slo) / 11.0f;
            float rm = r.r(0.021f, 0.026f);
            m.cyl(vec3{x, 0.31f, 1.86f * s}, vec3{x, 0.60f, 1.86f * s}, 0.014f, rm, 6, false);
            m.cyl(vec3{x, 0.60f, 1.86f * s}, vec3{x, 1.05f, 1.86f * s}, rm, 0.014f, 6, false);
        }
    }

    m.X = X0;
}

static void dsRockingChair(MB &m) {
  if (NightMesh::append<grid_placed_dsRockingChair>(m, 123u)) return;
    const mat4 X0 = m.X;
    const float zr = 0.282f;
    auto oak = S(0x8A5A32, M_WOOD, 0.64f, 0.0f, 0.0f);
    auto walnut = S(0x5C3820, M_WOOD, 0.58f, 0.0f, 0.0f);
    auto cloth = S(0x874638, M_CLOTH, 0.92f, 0.0f, 0.0f);
    auto piping = S(0x562B21, M_CLOTH, 0.90f, 0.0f, 0.0f);
    auto button = S(0x3E2119, M_CLOTH, 0.86f, 0.0f, 0.0f);
    Rng rg(917);
    auto rockY = [](float x) {
        float u = x / 0.47f;
        float u2 = u * u;
        return 0.022f + 0.13f * u2 * u2;
    };
    auto backX = [](float y) {
        return -0.235f - 0.125f * (y - 0.455f) / 0.607f;
    };
    auto turned = [&](vec3 a, vec3 b, const std::vector<float> &ts, const std::vector<float> &rs, int seg) {
        for (int i = 0; i + 1 < (int)ts.size(); ++i)
            m.cyl(lerp(a, b, ts[i]), lerp(a, b, ts[i + 1]), rs[i], rs[i + 1], seg, true);
    };
    auto pegZ = [&](float x, float y, int side, float inner, float len) {
        float z0 = side * (zr + inner);
        float z1 = side * (zr + inner + len);
        m.cyl(vec3{x, y, z0}, vec3{x, y, z1}, 0.008f, 0.008f, 6, true);
    };
    m.X = X0;
    m.st = walnut;
    for (int side = -1; side <= 1; side += 2) {
        std::vector<vec3> p;
        for (int i = 0; i < 13; ++i) {
            float t = -1.f + i / 6.f;
            float t2 = t * t;
            p.push_back(vec3{0.47f * t, 0.022f + 0.13f * t2 * t2, side * zr});
        }
        m.tube(p, 0.022f, 8);
    }
    m.st = oak;
    for (int side = -1; side <= 1; side += 2) {
        float z = side * zr;
        turned(vec3{0.255f, rockY(0.255f) + 0.018f, z}, vec3{0.255f, 0.474f, z},
               {0.f, 0.15f, 0.32f, 0.52f, 1.f}, {0.035f, 0.037f, 0.025f, 0.032f, 0.029f}, 8);
        turned(vec3{-0.235f, rockY(-0.235f) + 0.018f, z}, vec3{-0.235f, 0.474f, z},
               {0.f, 0.15f, 0.32f, 0.52f, 1.f}, {0.036f, 0.038f, 0.026f, 0.032f, 0.030f}, 8);
        turned(vec3{0.255f, 0.456f, z}, vec3{0.255f, 0.704f, z},
               {0.f, 0.14f, 0.34f, 0.58f, 1.f}, {0.032f, 0.024f, 0.029f, 0.020f, 0.028f}, 8);
        turned(vec3{-0.235f, 0.455f, z}, vec3{-0.36f, 1.062f, z},
               {0.f, 0.12f, 0.26f, 0.40f, 0.58f, 1.f}, {0.031f, 0.033f, 0.024f, 0.031f, 0.022f, 0.025f}, 8);
    }
    m.st = oak;
    for (int side = -1; side <= 1; side += 2) {
        m.roundBox(vec3{0.f, 0.446f, side * 0.236f}, vec3{0.255f, 0.026f, 0.018f}, 0.007f);
        m.roundBox(vec3{side * 0.247f, 0.446f, 0.f}, vec3{0.020f, 0.026f, 0.235f}, 0.007f);
    }
    m.st = walnut;
    for (int sx = -1; sx <= 1; sx += 2)
        for (int sz = -1; sz <= 1; sz += 2)
            m.box(vec3{sx * 0.236f, 0.419f, sz * 0.231f}, vec3{0.022f, 0.012f, 0.013f});
    for (int side = -1; side <= 1; side += 2) {
        float z = side * zr;
        m.cyl(vec3{-0.235f, 0.195f, z}, vec3{0.255f, 0.207f, z}, 0.016f, 0.016f, 8, true);
        m.cyl(vec3{-0.020f, 0.201f, z}, vec3{0.040f, 0.201f, z}, 0.021f, 0.021f, 8, true);
    }
    m.cyl(vec3{-0.04f, 0.200f, -zr}, vec3{-0.04f, 0.200f, zr}, 0.014f, 0.014f, 8, true);
    m.cyl(vec3{-0.04f, 0.200f, -0.034f}, vec3{-0.04f, 0.200f, 0.034f}, 0.021f, 0.021f, 8, true);
    m.st = cloth;
    m.roundBox(vec3{0.f, 0.522f, 0.f}, vec3{0.255f, 0.052f, 0.245f}, 0.032f);
    std::vector<vec3> seam;
    for (int i = 0; i < 20; ++i) {
        float a = TAU * i / 20.f;
        float cs = std::cos(a);
        float sn = std::sin(a);
        float xs = std::pow(std::fabs(cs), 0.42f);
        float zs = std::pow(std::fabs(sn), 0.42f);
        seam.push_back(vec3{(cs < 0.f ? -xs : xs) * 0.253f, 0.522f, (sn < 0.f ? -zs : zs) * 0.243f});
    }
    m.st = piping;
    m.tube(seam, 0.007f, 6);
    m.st = button;
    for (int sx = -1; sx <= 1; sx += 2)
        for (int sz = -1; sz <= 1; sz += 2)
            m.ball(vec3{sx * 0.115f + rg.r(-0.003f, 0.003f), 0.574f, sz * 0.105f + rg.r(-0.003f, 0.003f)},
                   vec3{0.018f, 0.006f, 0.018f}, 8, 4);
    m.st = walnut;
    for (int side = -1; side <= 1; side += 2) {
        std::vector<vec3> arm;
        for (int i = 0; i <= 8; ++i) {
            float t = i / 8.f;
            float x = -0.31f + 0.645f * t;
            float d = (x - 0.01f) / 0.33f;
            arm.push_back(vec3{x, 0.708f + 0.018f * d * d, side * zr});
        }
        m.tube(arm, 0.025f, 8);
        m.ball(arm.back(), vec3{0.028f, 0.027f, 0.026f}, 8, 4);
    }
    m.st = oak;
    m.cyl(vec3{backX(0.636f), 0.636f, -0.262f}, vec3{backX(0.636f), 0.636f, 0.262f}, 0.017f, 0.017f, 8, true);
    for (int k = -2; k <= 2; ++k) {
        float z = 0.10f * k;
        float tc = z / 0.302f;
        vec3 top{-0.36f + 0.008f * tc * tc, 1.055f + 0.016f * (1.f - tc * tc), z};
        vec3 bot{backX(0.636f), 0.636f, z};
        vec3 mid{backX(0.800f), 0.800f, z};
        m.cyl(bot, mid, 0.014f, 0.0085f, 8, false);
        m.cyl(mid, top, 0.0085f, 0.012f, 8, false);
        m.ball(mid, vec3{0.017f, 0.021f, 0.017f}, 8, 4);
    }
    m.st = walnut;
    std::vector<vec3> crest;
    for (int i = 0; i <= 10; ++i) {
        float t = -1.f + 0.2f * i;
        crest.push_back(vec3{-0.36f + 0.008f * t * t, 1.055f + 0.016f * (1.f - t * t), 0.302f * t});
    }
    m.tube(crest, 0.023f, 8);
    for (int side = -1; side <= 1; side += 2)
        m.ball(vec3{-0.352f, 1.055f, side * 0.303f}, vec3{0.020f, 0.026f, 0.019f}, 8, 4);
    m.st = walnut;
    for (int side = -1; side <= 1; side += 2) {
        pegZ(0.255f, 0.418f + rg.r(-0.002f, 0.002f), side, 0.016f, 0.020f);
        pegZ(-0.235f, 0.418f + rg.r(-0.002f, 0.002f), side, 0.016f, 0.020f);
        pegZ(0.255f, 0.594f, side, 0.012f, 0.018f);
        pegZ(backX(0.86f), 0.86f, side, 0.014f, 0.018f);
    }
    for (int side = -1; side <= 1; side += 2)
        m.cyl(vec3{0.256f, 0.446f, side * 0.132f}, vec3{0.275f, 0.446f, side * 0.132f}, 0.008f, 0.008f, 6, true);
    m.X = X0;
}

static void dsMailPost(MB &m){
  if (NightMesh::append<grid_placed_dsMailPost>(m, 123u)) return;
    const mat4 X0 = m.X;
    const float YS = 1.028f, HA = 0.100f, HB = 0.082f;
    Rng r(123);

    m.st = S(0x98968e, M_STONE, 0.90f, 0.0f, 0.0f);
    m.roundBox(vec3{0.0f, 0.028f, 0.0f}, vec3{0.085f, 0.028f, 0.085f}, 0.012f);
    m.st = S(0x7c6448, M_WOOD, 0.86f, 0.0f, 0.0f);
    m.roundBox(vec3{0.0f, 0.452f, 0.0f}, vec3{0.048f, 0.428f, 0.048f}, 0.006f);
    m.st = S(0x6e583f, M_WOOD, 0.90f, 0.0f, 0.0f);
    m.roundBox(vec3{0.0f, 0.896f, 0.0f}, vec3{0.065f, 0.019f, 0.190f}, 0.006f);
    m.st = S(0x776147, M_WOOD, 0.88f, 0.0f, 0.0f);
    {
        const float dy = 0.185f, dz = 0.120f;
        const float len = sqrtf(dy*dy + dz*dz);
        const float ang = atan2f(dz, dy);
        for(int s = -1; s <= 1; s += 2){
            m.X = X0 * mTrans(vec3{0.0f, 0.8075f, s*0.096f}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, s*ang));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.026f, len*0.5f + 0.002f, 0.011f});
        }
        m.X = X0;
    }
    m.st = S(0x4a3826, M_WOOD, 0.90f, 0.0f, 0.0f);
    for(int s = -1; s <= 1; s += 2){
        m.ball(vec3{s*0.0465f, r.r(0.30f, 0.62f), r.r(-0.022f, 0.022f)},
               vec3{0.004f, r.r(0.009f, 0.013f), r.r(0.006f, 0.009f)}, 6, 4);
    }
    m.st = S(0x7f7b72, M_STONE, 0.92f, 0.0f, 0.0f);
    for(int i = 0; i < 3; i++){
        float a = r.r(0.0f, TAU), rad = r.r(0.105f, 0.150f), hy = r.r(0.006f, 0.010f);
        m.ball(vec3{cosf(a)*rad, hy - 0.002f, sinf(a)*rad},
               vec3{r.r(0.012f, 0.024f), hy, r.r(0.010f, 0.018f)}, 6, 3);
    }
    m.st = S(0x3a3d40, M_METAL, 0.55f, 0.0f, 0.80f);
    for(int sz = -1; sz <= 1; sz += 2){
        float z = sz*0.030f;
        m.cyl(vec3{0.063f, 0.896f, z}, vec3{0.0685f, 0.896f, z}, 0.0115f, 0.0115f, 8, true);
        m.cyl(vec3{0.067f, 0.896f, z}, vec3{0.077f, 0.896f, z}, 0.0075f, 0.0075f, 6, true);
        m.cyl(vec3{-0.063f, 0.896f, z}, vec3{-0.073f, 0.896f, z}, 0.0075f, 0.0075f, 6, true);
    }

    m.st = S(0x9ba3a7, M_METAL, 0.60f, 0.0f, 0.62f);
    m.box(vec3{0.0f, 0.91725f, 0.0f}, vec3{0.251f, 0.00325f, 0.0996f});
    m.st = S(0x989fa3, M_METAL, 0.57f, 0.0f, 0.65f);
    m.box(vec3{0.0f, 0.9715f, 0.0975f}, vec3{0.250f, 0.0565f, 0.0025f});
    m.box(vec3{0.0f, 0.9715f, -0.0975f}, vec3{0.250f, 0.0565f, 0.0025f});
    m.st = S(0x949ca1, M_METAL, 0.58f, 0.0f, 0.62f);
    m.roundBox(vec3{-0.2515f, 0.9715f, 0.0f}, vec3{0.0035f, 0.0565f, 0.102f}, 0.0025f);
    for(int i = 0; i < 12; i++){
        float t0 = PI - PI*(float)i/12.0f, t1 = PI - PI*(float)(i+1)/12.0f;
        float z0 = 0.102f*cosf(t0), z1 = 0.102f*cosf(t1);
        float y0 = YS + 0.084f*sinf(t0), y1 = YS + 0.084f*sinf(t1);
        m.quad(vec3{-0.255f, YS, z0}, vec3{-0.255f, YS, z1}, vec3{-0.255f, y1, z1}, vec3{-0.255f, y0, z0});
    }
    m.st = S(0x8a9296, M_METAL, 0.54f, 0.0f, 0.68f);
    {
        std::vector<vec3> bp;
        for(int i = 0; i <= 10; i++){
            float t = PI*(float)i/10.0f;
            bp.push_back(vec3{-0.255f, YS + 0.084f*sinf(t), 0.102f*cosf(t)});
        }
        m.tube(bp, 0.0034f, 8);
    }
    m.st = S(0xa0a8ac, M_METAL, 0.55f, 0.0f, 0.65f);
    for(int i = 0; i < 14; i++){
        float t0 = PI*(float)i/14.0f, t1 = PI*(float)(i+1)/14.0f;
        float z0 = HA*cosf(t0), y0 = YS + HB*sinf(t0);
        float z1 = HA*cosf(t1), y1 = YS + HB*sinf(t1);
        m.quad(vec3{-0.2545f, y0, z0}, vec3{0.2525f, y0, z0}, vec3{0.2525f, y1, z1}, vec3{-0.2545f, y1, z1});
        m.quad(vec3{-0.2545f, y1, z1}, vec3{0.2525f, y1, z1}, vec3{0.2525f, y0, z0}, vec3{-0.2545f, y0, z0});
    }
    m.st = S(0x8f979b, M_METAL, 0.52f, 0.0f, 0.70f);
    for(int k = -1; k <= 1; k++){
        float t = PI*0.5f + k*0.62f;
        float ny = sinf(t)/HB, nz = cosf(t)/HA;
        float nl = sqrtf(ny*ny + nz*nz);
        ny /= nl; nz /= nl;
        float y = YS + HB*sinf(t) + ny*0.0015f, z = HA*cosf(t) + nz*0.0015f;
        float xa = -0.236f + r.r(-0.004f, 0.002f), xb = 0.238f + r.r(-0.002f, 0.004f);
        m.cyl(vec3{xa, y, z}, vec3{xb, y, z}, 0.0042f, 0.0042f, 6, true);
    }
    for(int s = -1; s <= 1; s += 2)
        m.cyl(vec3{-0.242f, YS, s*0.100f}, vec3{0.243f, YS, s*0.100f}, 0.004f, 0.004f, 8, true);
    m.st = S(0x897868, M_METAL, 0.83f, 0.0f, 0.35f);
    for(int s = -1; s <= 1; s += 2)
        m.cyl(vec3{-0.236f, 0.926f, s*0.100f}, vec3{0.236f, 0.926f, s*0.100f}, 0.003f, 0.003f, 6, true);
    m.st = S(0x3f4346, M_METAL, 0.56f, 0.0f, 0.78f);
    for(int sx = -1; sx <= 1; sx += 2){
        float xr = sx*0.232f + r.r(-0.002f, 0.002f);
        for(int s = -1; s <= 1; s += 2)
            m.cyl(vec3{xr, 0.974f, s*0.098f}, vec3{xr, 0.974f, s*0.1055f}, 0.0044f, 0.0044f, 6, true);
    }
    for(int s = -1; s <= 1; s += 2)
        m.cyl(vec3{-0.253f, 0.962f, s*0.075f}, vec3{-0.2605f, 0.962f, s*0.075f}, 0.0044f, 0.0044f, 6, true);

    m.st = S(0x26282b, M_METAL, 0.50f, 0.0f, 0.75f);
    {
        const float y0 = 0.948f, y1 = 1.016f, ym = 0.982f, dx = 0.017f;
        auto H = [&](float xc, float y){ m.box(vec3{xc, y, -0.102f}, vec3{0.021f, 0.004f, 0.0025f}); };
        auto V = [&](float x, float yc){ m.box(vec3{x, yc, -0.102f}, vec3{0.004f, 0.013f, 0.0025f}); };
        float c4 = 0.136f, c2 = 0.066f;
        V(c4 - dx, 0.999f); V(c4 + dx, 0.999f); H(c4, ym); V(c4 + dx, 0.965f);
        H(c2, y1); V(c2 + dx, 0.999f); H(c2, ym); V(c2 - dx, 0.965f); H(c2, y0);
    }
    {
        const float px = -0.135f, py = 0.985f, ang = -0.09f;
        m.st = S(0x8d9599, M_METAL, 0.64f, 0.0f, 0.60f);
        m.X = X0 * mTrans(vec3{px, py, -0.102f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, ang));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.034f, 0.018f, 0.0025f});
        m.X = X0;
        m.st = S(0x3f4346, M_METAL, 0.56f, 0.0f, 0.78f);
        float ca = cosf(ang), sa = sinf(ang);
        for(int ix = -1; ix <= 1; ix += 2){
            for(int iy = -1; iy <= 1; iy += 2){
                float lx = ix*0.026f, ly = iy*0.0115f;
                float wx = px + lx*ca - ly*sa, wy = py + lx*sa + ly*ca;
                m.cyl(vec3{wx, wy, -0.1005f}, vec3{wx, wy, -0.1065f}, 0.0032f, 0.0032f, 6, true);
            }
        }
    }
    m.st = S(0x784a2c, M_METAL, 0.93f, 0.0f, 0.12f);
    for(int s = -1; s <= 1; s += 2){
        for(int k = 0; k < 2; k++){
            float x = (k == 0) ? r.r(-0.205f, -0.10f) : r.r(0.06f, 0.205f);
            m.ball(vec3{x, r.r(0.930f, 0.932f), s*0.0995f},
                   vec3{r.r(0.016f, 0.028f), r.r(0.006f, 0.009f), r.r(0.0038f, 0.0048f)}, 6, 4);
        }
    }

    m.st = S(0x959da1, M_METAL, 0.52f, 0.0f, 0.66f);
    m.roundBox(vec3{0.25325f, 0.9695f, 0.0f}, vec3{0.00375f, 0.0585f, 0.106f}, 0.0022f);
    for(int i = 0; i < 14; i++){
        float t0 = PI*(float)i/14.0f, t1 = PI*(float)(i+1)/14.0f;
        float z0 = 0.106f*cosf(t0), z1 = 0.106f*cosf(t1);
        float y0 = YS + 0.086f*sinf(t0), y1 = YS + 0.086f*sinf(t1);
        m.quad(vec3{0.257f, YS, z0}, vec3{0.257f, YS, z1}, vec3{0.257f, y1, z1}, vec3{0.257f, y0, z0});
    }
    m.st = S(0x8a9296, M_METAL, 0.54f, 0.0f, 0.68f);
    {
        std::vector<vec3> dp;
        for(int i = 0; i <= 12; i++){
            float t = PI*(float)i/12.0f;
            dp.push_back(vec3{0.25325f, YS + 0.086f*sinf(t), 0.106f*cosf(t)});
        }
        m.tube(dp, 0.0045f, 8);
    }
    m.st = S(0x8f979b, M_METAL, 0.50f, 0.0f, 0.70f);
    {
        std::vector<vec3> de;
        for(int i = 0; i <= 8; i++){
            float t = PI*(float)i/8.0f;
            de.push_back(vec3{0.258f, YS + 0.074f*sinf(t), 0.094f*cosf(t)});
        }
        m.tube(de, 0.003f, 6);
        m.cyl(vec3{0.2585f, 0.936f, -0.092f}, vec3{0.2585f, 0.936f, 0.092f}, 0.003f, 0.003f, 8, true);
    }
    m.st = S(0x7a4a2c, M_METAL, 0.90f, 0.0f, 0.18f);
    m.cyl(vec3{0.2505f, 0.9092f, 0.040f}, vec3{0.2505f, 0.9092f, 0.084f}, 0.0072f, 0.0072f, 8, true);
    m.cyl(vec3{0.2505f, 0.9092f, -0.084f}, vec3{0.2505f, 0.9092f, -0.040f}, 0.0072f, 0.0072f, 8, true);
    m.st = S(0x6f4228, M_METAL, 0.93f, 0.0f, 0.15f);
    m.cyl(vec3{0.2505f, 0.9092f, -0.099f}, vec3{0.2505f, 0.9092f, 0.099f}, 0.0032f, 0.0032f, 6, true);
    m.st = S(0x3a3d40, M_METAL, 0.55f, 0.0f, 0.80f);
    m.roundBox(vec3{0.2605f, 1.068f, 0.0f}, vec3{0.0045f, 0.026f, 0.013f}, 0.003f);
    m.cyl(vec3{0.2665f, 1.086f, -0.016f}, vec3{0.2665f, 1.086f, 0.016f}, 0.0042f, 0.0042f, 8, true);
    m.cyl(vec3{0.263f, 1.050f, 0.0f}, vec3{0.2685f, 1.050f, 0.0f}, 0.0042f, 0.0042f, 6, true);

    m.roundBox(vec3{0.165f, 0.985f, 0.1025f}, vec3{0.028f, 0.026f, 0.004f}, 0.003f);
    m.roundBox(vec3{0.165f, 0.945f, 0.1025f}, vec3{0.010f, 0.006f, 0.004f}, 0.002f);
    m.cyl(vec3{0.165f, 0.985f, 0.1035f}, vec3{0.165f, 0.985f, 0.114f}, 0.016f, 0.016f, 12, true);
    m.cyl(vec3{0.165f, 0.985f, 0.114f}, vec3{0.165f, 0.985f, 0.1198f}, 0.0075f, 0.0075f, 8, true);
    m.st = S(0xb52b1f, M_CARPAINT, 0.50f, 0.0f, 0.25f);
    m.cyl(vec3{0.165f, 0.984f, 0.113f}, vec3{0.165f, 1.176f, 0.113f}, 0.0052f, 0.0052f, 10, true);
    m.ball(vec3{0.165f, 1.178f, 0.113f}, vec3{0.0062f, 0.0062f, 0.0062f}, 8, 4);
    m.roundBox(vec3{0.112f, 1.132f, 0.1196f}, vec3{0.060f, 0.036f, 0.0025f}, 0.0022f);
    m.cyl(vec3{0.052f, 1.132f, 0.1176f}, vec3{0.052f, 1.132f, 0.1216f}, 0.036f, 0.036f, 12, true);
    m.st = S(0xc23628, M_CARPAINT, 0.48f, 0.0f, 0.25f);
    m.roundBox(vec3{0.112f, 1.132f, 0.1223f}, vec3{0.043f, 0.025f, 0.0009f}, 0.0008f);
    m.st = S(0x3a3d40, M_METAL, 0.55f, 0.0f, 0.80f);
    m.cyl(vec3{0.162f, 1.108f, 0.1216f}, vec3{0.162f, 1.108f, 0.1252f}, 0.0036f, 0.0036f, 6, true);
    m.cyl(vec3{0.162f, 1.156f, 0.1216f}, vec3{0.162f, 1.156f, 0.1252f}, 0.0036f, 0.0036f, 6, true);
    m.X = X0;
}

static void dsPicketFence(MB &m, int seed) {
  if (NightMesh::append<grid_placed_dsPicketFence>(m, uint32_t(seed))) return;
    Rng r(seed);
    const mat4 X0 = m.X;

    for (int i = 0; i < 2; ++i) {
        const float ry = (i == 0 ? 0.30f : 0.76f) + r.r(-0.004f, 0.004f);
        m.st = S(i == 0 ? 0xE6E1D5 : 0xE9E5DA, M_WOOD, 0.70f);
        m.X = X0 * mTrans(vec3{-0.005f, ry, 0.0f});
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.020f, 0.045f, 1.14f}, 0.006f);
    }

    for (int side = -1; side <= 1; side += 2) {
        const float pz = 1.144f * (float)side;
        const float footH = r.r(0.10f, 0.17f);
        m.X = X0 * mTrans(vec3{0.0f, 0.0f, pz});
        m.st = S(side < 0 ? 0x857C6D : 0x7F7768, M_WOOD, 0.90f);
        m.roundBox(vec3{0.0f, footH * 0.5f, 0.0f}, vec3{0.045f, footH * 0.5f, 0.045f}, 0.008f);
        m.st = S(0xEDE9DE, M_WOOD, 0.62f);
        m.roundBox(vec3{0.0f, (footH + 0.92f) * 0.5f, 0.0f},
                   vec3{0.045f, (0.92f - footH) * 0.5f, 0.045f}, 0.008f);
        m.st = S(0xE8E3D6, M_WOOD, 0.65f);
        m.box(vec3{0.0f, 0.925f, 0.0f}, vec3{0.054f, 0.015f, 0.054f});
        m.st = S(0xF0ECE2, M_PLAIN, 0.55f);
        m.cyl(vec3{0.0f, 0.998f, 0.0f}, vec3{0.0f, 0.938f, 0.0f}, 0.005f, 0.054f, 4, true);

        m.st = S(0x6E6A62, M_METAL, 0.62f);
        for (int ri = 0; ri < 2; ++ri) {
            const float by = (ri == 0 ? 0.30f : 0.76f);
            m.X = X0 * mTrans(vec3{0.0f, 0.0f, pz});
            m.cyl(vec3{0.040f, by, 0.0f}, vec3{0.052f, by, 0.0f}, 0.008f, 0.007f, 6, true);
        }

        m.st = S(0xE2DDD0, M_WOOD, 0.72f);
        const float sgn = (float)-side;
        const float inner = 1.099f * (float)side;
        for (int ri = 0; ri < 2; ++ri) {
            const float ry = (ri == 0 ? 0.30f : 0.76f);
            m.X = X0 * mTrans(vec3{-0.005f, ry - 0.072f, inner + sgn * 0.03f})
                    * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, 0.6435f * sgn));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.014f, 0.05f, 0.012f});
        }
    }

    const int nP = 16;
    for (int i = 0; i < nP; ++i) {
        float pz = ((float)i - 7.5f) * 0.141f + r.r(-0.0015f, 0.0015f);
        float tilt = r.r(-0.007f, 0.007f);
        float yaw = r.r(-0.015f, 0.015f);
        float py = -0.002f;
        if (i == 10) {
            tilt = 0.062f;
            yaw = -0.012f;
            py = -0.005f;
        }
        const mat4 pickX = X0 * mTrans(vec3{0.022f, py, pz})
                            * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, tilt))
                            * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw));

        const float topH = 0.88f + r.r(-0.006f, 0.006f);
        const float h1 = r.r(0.10f, 0.20f);
        const float d = r.r(0.025f, 0.075f);
        const float h2 = clampf(r.chance(0.5f) ? h1 + d : h1 - d, 0.085f, 0.24f);
        const float hMax = h1 > h2 ? h1 : h2;
        const int woodCol = r.chance(0.5f) ? 0x847B6C : 0x7C7465;
        const int whiteCol = r.chance(0.3f) ? 0xEFEBE1 : 0xF3F0E6;

        m.X = pickX;
        m.st = S(woodCol, M_WOOD, 0.88f);
        m.box(vec3{0.0f, h1 * 0.5f, -0.0225f}, vec3{0.011f, h1 * 0.5f, 0.0225f});
        m.box(vec3{0.0f, h2 * 0.5f, 0.0225f}, vec3{0.011f, h2 * 0.5f, 0.0225f});

        m.st = S(whiteCol, M_WOOD, 0.58f);
        if (h1 < h2) {
            m.box(vec3{0.0f, (h1 + hMax) * 0.5f, -0.0225f},
                  vec3{0.011f, (hMax - h1) * 0.5f, 0.0225f});
        } else {
            m.box(vec3{0.0f, (h2 + hMax) * 0.5f, 0.0225f},
                  vec3{0.011f, (hMax - h2) * 0.5f, 0.0225f});
        }
        m.box(vec3{0.0f, (hMax + topH) * 0.5f, 0.0f},
              vec3{0.011f, (topH - hMax) * 0.5f, 0.045f});

        for (int s = -1; s <= 1; s += 2) {
            m.X = pickX * mTrans(vec3{0.0f, topH + 0.045f, 0.0225f * (float)s})
                    * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, -0.4636f * (float)s));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0112f, 0.0533f, 0.0095f});
        }

        m.st = S(0x6E6A62, M_METAL, 0.65f);
        for (int ri = 0; ri < 2; ++ri) {
            const float ny = (ri == 0 ? 0.30f : 0.76f) + r.r(-0.002f, 0.002f);
            m.X = pickX * mTrans(vec3{0.0f, ny, 0.0f});
            m.cyl(vec3{-0.010f, 0.0f, 0.0f}, vec3{0.019f, 0.0f, 0.0f}, 0.0068f, 0.0058f, 6, true);
        }
    }

    m.X = X0;
}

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

static void dsPicnicTable(MB &m) {
  if (NightMesh::append<grid_placed_dsPicnicTable>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(9187);
    const float zEnd = 0.72f;
    const int wTop[4] = {0x9b7c54, 0x94754e, 0x8c6d48, 0x9e7f57};
    const int wSeat[4] = {0x8e6f4a, 0x876843, 0x957650, 0x8a6b46};
    const int wFrame[3] = {0x6e563b, 0x674f35, 0x745b3e};

    auto topPlank = [&](float cx, float zShift, float yaw, int col, float rough) {
        const float yTop = 0.75f - r.r(0.0012f, 0.0026f);
        m.st = S(col, M_WOOD, rough);
        m.X = X0 * mTrans(vec3{cx, yTop - 0.0225f, zShift}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yaw));
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.11f, 0.0225f, 0.895f}, 0.006f);
        m.X = X0;
    };

    auto seatPlank = [&](float cx, float zShift, int col, float rough) {
        const float yTop = 0.45f - r.r(0.0010f, 0.0022f);
        m.st = S(col, M_WOOD, rough);
        m.X = X0 * mTrans(vec3{cx, yTop - 0.02f, zShift});
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.065f, 0.02f, 0.895f}, 0.005f);
        m.X = X0;
    };

    auto screw = [&](float x, float yHead, float z) {
        if (r.chance(0.30f))
            m.st = S(0x6b5845, M_METAL, 0.66f, 0.0f, 0.40f);
        else
            m.st = S(0x4d5153, M_METAL, 0.55f, 0.0f, 0.80f);
        m.X = X0;
        m.cyl(vec3{x, yHead - 0.0075f, z}, vec3{x, yHead, z}, 0.0092f, 0.0086f, 8, true);
    };

    const float topX[3] = {-0.25f, 0.0f, 0.25f};
    for (int i = 0; i < 3; ++i) {
        topPlank(topX[i], r.r(-0.0018f, 0.0018f), r.r(-0.003f, 0.003f), wTop[r.i(4)], r.r(0.76f, 0.84f));
        screw(topX[i], 0.75f, -0.72f);
        if (i == 1) {
            screw(topX[i], 0.75f, -0.42f);
            screw(topX[i], 0.75f, 0.0f);
            screw(topX[i], 0.75f, 0.42f);
        }
        screw(topX[i], 0.75f, 0.72f);
    }

    const float seatX[4] = {-0.685f, -0.525f, 0.525f, 0.685f};
    for (int i = 0; i < 4; ++i) {
        seatPlank(seatX[i], r.r(-0.0018f, 0.0018f), wSeat[r.i(4)], r.r(0.76f, 0.84f));
        const bool left = seatX[i] < 0.0f;
        screw(seatX[i], 0.45f, left ? -0.755f : -0.685f);
        screw(seatX[i], 0.45f, left ? 0.685f : 0.755f);
    }

    auto leg = [&](float xb, float xt, float za, float zb) {
        const float hx = 0.09f, yt = 0.70f;
        vec3 b0{xb - hx, 0.0f, za}, b1{xb + hx, 0.0f, za}, b2{xb + hx, 0.0f, zb}, b3{xb - hx, 0.0f, zb};
        vec3 t0{xt - hx, yt, za}, t1{xt + hx, yt, za}, t2{xt + hx, yt, zb}, t3{xt - hx, yt, zb};
        m.quad(b0, b1, b2, b3);
        m.quad(t0, t3, t2, t1);
        m.quad(b1, b0, t0, t1);
        m.quad(b3, b2, t2, t3);
        m.quad(b0, b3, t3, t0);
        m.quad(b1, t1, t2, b2);
    };

    for (int e = -1; e <= 1; e += 2) {
        const float zc = e * zEnd;
        m.X = X0;
        m.st = S(wFrame[r.i(3)], M_WOOD, r.r(0.74f, 0.80f));
        leg(-0.57f, 0.22f, zc - 0.07f, zc);
        m.st = S(wFrame[r.i(3)], M_WOOD, r.r(0.74f, 0.80f));
        leg(0.57f, -0.22f, zc, zc + 0.07f);

        m.st = S(0x6c5338, M_WOOD, 0.78f);
        m.roundBox(vec3{0.0f, 0.655f, zc}, vec3{0.34f, 0.05f, 0.085f}, 0.008f);

        m.st = S(0x72593c, M_WOOD, 0.77f);
        m.box(vec3{-0.405f, 0.37f, zc - 0.035f}, vec3{0.305f, 0.04f, 0.030f});
        m.box(vec3{0.405f, 0.37f, zc + 0.035f}, vec3{0.305f, 0.04f, 0.030f});

        m.st = S(0x7c8083, M_METAL, 0.52f, 0.0f, 0.85f);
        m.cyl(vec3{0.0f, 0.505f, zc - 0.076f}, vec3{0.0f, 0.505f, zc - 0.070f}, 0.024f, 0.024f, 8, true);
        m.cyl(vec3{0.0f, 0.505f, zc + 0.070f}, vec3{0.0f, 0.505f, zc + 0.076f}, 0.024f, 0.024f, 8, true);
        m.cyl(vec3{-0.152f, 0.37f, zc - 0.076f}, vec3{-0.152f, 0.37f, zc - 0.070f}, 0.022f, 0.022f, 8, true);
        m.cyl(vec3{0.152f, 0.37f, zc + 0.070f}, vec3{0.152f, 0.37f, zc + 0.076f}, 0.022f, 0.022f, 8, true);
        m.st = S(0x4c4f52, M_METAL, 0.55f, 0.0f, 0.80f);
        m.cyl(vec3{0.0f, 0.505f, zc - 0.088f}, vec3{0.0f, 0.505f, zc - 0.076f}, 0.013f, 0.013f, 6, true);
        m.cyl(vec3{0.0f, 0.505f, zc + 0.076f}, vec3{0.0f, 0.505f, zc + 0.088f}, 0.013f, 0.013f, 6, true);
        m.cyl(vec3{-0.152f, 0.37f, zc - 0.088f}, vec3{-0.152f, 0.37f, zc - 0.076f}, 0.012f, 0.012f, 6, true);
        m.cyl(vec3{0.152f, 0.37f, zc + 0.076f}, vec3{0.152f, 0.37f, zc + 0.088f}, 0.012f, 0.012f, 6, true);
    }

    m.X = X0;
    m.st = S(0x6a5137, M_WOOD, 0.78f);
    m.box(vec3{0.0f, 0.656f, 0.0f}, vec3{0.055f, 0.049f, 0.68f});
    m.X = X0;
}

static void dsHoseReel(MB &m) {
  if (NightMesh::append<grid_placed_dsHoseReel>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(4711);

    m.st = S(0x1C1C1C, M_RUBBER, 0.88f, 0.0f, 0.0f);
    for (int side = -1; side <= 1; side += 2) {
        float s = float(side);
        m.X = X0;
        m.cyl(vec3{0.0f, 0.17f, s*0.23f}, vec3{0.0f, 0.17f, s*0.285f}, 0.164f, 0.164f, 18, true);
        for (int k = 0; k < 8; ++k) {
            float a = float(k) * TAU / 8.0f + r.r(-0.02f, 0.02f);
            m.X = X0 * mTrans(vec3{0.0f, 0.17f, s*0.2575f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, a)) * mTrans(vec3{0.158f, 0.0f, 0.0f});
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.012f, 0.022f, 0.028f});
        }
    }

    m.st = S(0x8E9499, M_METAL, 0.5f, 0.0f, 0.85f);
    for (int side = -1; side <= 1; side += 2) {
        float s = float(side);
        m.X = X0;
        m.cyl(vec3{0.0f, 0.17f, s*0.20f}, vec3{0.0f, 0.17f, s*0.29f}, 0.055f, 0.055f, 12, true);
        for (int k = 0; k < 5; ++k) {
            float a = float(k) * TAU / 5.0f + r.r(-0.04f, 0.04f);
            m.X = X0 * mTrans(vec3{0.0f, 0.17f, s*0.287f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, a));
            m.box(vec3{0.105f, 0.0f, 0.0f}, vec3{0.065f, 0.012f, 0.006f});
        }
    }
    m.X = X0;
    m.cyl(vec3{0.0f, 0.17f, -0.295f}, vec3{0.0f, 0.17f, 0.295f}, 0.018f, 0.018f, 10, true);

    m.st = S(0x3A6B4A, M_CARPAINT, 0.55f, 0.0f, 0.25f);
    for (int side = -1; side <= 1; side += 2) {
        float s = float(side);
        m.X = X0;
        m.tube(std::vector<vec3>{vec3{0.24f, 0.035f, s*0.195f}, vec3{0.14f, 0.42f, s*0.195f}, vec3{0.02f, 0.86f, s*0.195f}, vec3{-0.24f, 0.035f, s*0.195f}}, 0.016f, 8);
        m.st = S(0x1C1C1C, M_RUBBER, 0.88f, 0.0f, 0.0f);
        m.box(vec3{0.24f, 0.02f, s*0.195f}, vec3{0.035f, 0.02f, 0.03f});
        m.box(vec3{-0.24f, 0.02f, s*0.195f}, vec3{0.035f, 0.02f, 0.03f});
        m.st = S(0x3A6B4A, M_CARPAINT, 0.55f, 0.0f, 0.25f);
    }
    m.X = X0;
    m.cyl(vec3{0.02f, 0.86f, -0.215f}, vec3{0.02f, 0.86f, 0.215f}, 0.018f, 0.018f, 10, true);
    m.st = S(0x222222, M_GRIP, 0.85f, 0.0f, 0.0f);
    m.cyl(vec3{0.02f, 0.86f, -0.09f}, vec3{0.02f, 0.86f, 0.09f}, 0.025f, 0.025f, 10, true);
    m.st = S(0x3A6B4A, M_CARPAINT, 0.55f, 0.0f, 0.25f);
    m.cyl(vec3{0.14f, 0.42f, -0.195f}, vec3{0.14f, 0.42f, 0.195f}, 0.014f, 0.014f, 8, true);
    m.cyl(vec3{-0.119f, 0.42f, -0.195f}, vec3{-0.119f, 0.42f, 0.195f}, 0.014f, 0.014f, 8, true);
    for (int side = -1; side <= 1; side += 2) {
        float s = float(side);
        m.X = X0;
        m.cyl(vec3{-0.20f, 0.17f, s*0.195f}, vec3{0.20f, 0.17f, s*0.195f}, 0.014f, 0.014f, 8, true);
        m.cyl(vec3{-0.12f, 0.52f, s*0.195f}, vec3{0.12f, 0.52f, s*0.195f}, 0.014f, 0.014f, 8, true);
    }

    m.st = S(0x2B2F2C, M_PLAIN, 0.7f, 0.0f, 0.1f);
    m.X = X0;
    m.cyl(vec3{0.0f, 0.52f, -0.165f}, vec3{0.0f, 0.52f, 0.165f}, 0.092f, 0.092f, 14, true);
    m.st = S(0x4A6B55, M_CARPAINT, 0.6f, 0.0f, 0.2f);
    m.cyl(vec3{0.0f, 0.52f, -0.175f}, vec3{0.0f, 0.52f, -0.16f}, 0.215f, 0.215f, 20, true);
    m.cyl(vec3{0.0f, 0.52f, 0.16f}, vec3{0.0f, 0.52f, 0.175f}, 0.215f, 0.215f, 20, true);
    m.st = S(0x4A4F54, M_METAL, 0.55f, 0.0f, 0.8f);
    m.cyl(vec3{0.0f, 0.52f, -0.205f}, vec3{0.0f, 0.52f, -0.170f}, 0.032f, 0.032f, 10, true);
    m.cyl(vec3{0.0f, 0.52f, 0.170f}, vec3{0.0f, 0.52f, 0.205f}, 0.032f, 0.032f, 10, true);
    m.st = S(0x8E9499, M_METAL, 0.5f, 0.0f, 0.85f);
    m.cyl(vec3{0.0f, 0.52f, -0.22f}, vec3{0.0f, 0.52f, 0.255f}, 0.018f, 0.018f, 10, true);
    m.st = S(0x4A4F54, M_METAL, 0.55f, 0.0f, 0.8f);
    for (int side = -1; side <= 1; side += 2) {
        float s = float(side);
        m.X = X0;
        m.box(vec3{0.0f, 0.715f, s*0.177f}, vec3{0.008f, 0.008f, 0.006f});
        m.box(vec3{0.0f, 0.325f, s*0.177f}, vec3{0.008f, 0.008f, 0.006f});
    }

    m.st = S(0x2E7D32, M_RUBBER, 0.72f, 0.0f, 0.0f);
    std::vector<vec3> coil;
    coil.reserve(100);
    const int segPerTurn = 11;
    const int turns1 = 5;
    const int turns2 = 4;
    const int n1 = turns1 * segPerTurn;
    const int n2 = turns2 * segPerTurn;
    for (int i = 0; i <= n1; ++i) {
        float u = float(i) / float(n1);
        float a = u * float(turns1) * TAU;
        float z = 0.135f - 0.27f * u;
        float rad = 0.110f;
        coil.push_back(vec3{rad * std::cos(a), 0.52f + rad * std::sin(a), z});
    }
    for (int i = 1; i <= n2; ++i) {
        float u = float(i) / float(n2);
        float a = float(turns1) * TAU + u * float(turns2) * TAU;
        float z = -0.135f + 0.27f * u;
        float rad = 0.146f;
        coil.push_back(vec3{rad * std::cos(a), 0.52f + rad * std::sin(a), z});
    }
    m.X = X0;
    m.tube(coil, 0.018f, 6);
    std::vector<vec3> tail = {
        vec3{0.146f, 0.52f, 0.135f},
        vec3{0.18f, 0.545f, 0.135f},
        vec3{0.235f, 0.52f, 0.135f},
        vec3{0.235f, 0.52f, 0.23f},
        vec3{0.16f, 0.52f, 0.23f},
        vec3{0.10f, 0.53f, 0.23f}
    };
    m.tube(tail, 0.018f, 6);

    m.st = S(0x8E9499, M_METAL, 0.5f, 0.0f, 0.85f);
    m.X = X0;
    m.cyl(vec3{0.0f, 0.52f, 0.200f}, vec3{0.0f, 0.52f, 0.26f}, 0.035f, 0.035f, 10, true);
    const float ca = 0.45f;
    const float cs = std::cos(ca);
    const float sn = std::sin(ca);
    m.X = X0 * mTrans(vec3{0.0f, 0.52f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, ca)) * mTrans(vec3{0.0f, 0.055f, 0.264f});
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.016f, 0.065f, 0.006f});
    m.X = X0;
    m.cyl(vec3{-0.11f*sn, 0.52f + 0.11f*cs, 0.268f}, vec3{-0.11f*sn, 0.52f + 0.11f*cs, 0.282f}, 0.010f, 0.010f, 8, true);
    m.st = S(0x222222, M_GRIP, 0.85f, 0.0f, 0.0f);
    m.cyl(vec3{-0.11f*sn, 0.52f + 0.11f*cs, 0.280f}, vec3{-0.11f*sn, 0.52f + 0.11f*cs, 0.298f}, 0.016f, 0.016f, 10, true);

    m.st = S(0xB5893D, M_METAL, 0.45f, 0.0f, 1.0f);
    m.X = X0;
    m.cyl(vec3{0.08f, 0.66f, 0.23f}, vec3{0.20f, 0.66f, 0.23f}, 0.016f, 0.016f, 12, true);
    m.cyl(vec3{0.195f, 0.66f, 0.23f}, vec3{0.24f, 0.66f, 0.23f}, 0.016f, 0.007f, 12, true);
    m.box(vec3{0.10f, 0.615f, 0.23f}, vec3{0.014f, 0.045f, 0.014f});
    m.cyl(vec3{0.10f, 0.52f, 0.23f}, vec3{0.10f, 0.575f, 0.23f}, 0.014f, 0.014f, 10, true);
    m.st = S(0x4A4F54, M_METAL, 0.55f, 0.0f, 0.8f);
    m.box(vec3{0.118f, 0.63f, 0.23f}, vec3{0.008f, 0.022f, 0.010f});
    m.box(vec3{0.0855f, 0.66f, 0.2125f}, vec3{0.012f, 0.022f, 0.0225f});

    m.X = X0;
}

static void dsPallets(MB &m, int seed)
{
  if (NightMesh::append<grid_placed_dsPallets>(m, uint32_t(seed))) return;
    const mat4 X0 = m.X;
    Rng r(seed);
    const int cols[8] = {
        0x9C7C4F, 0xA98B5E, 0x8B6B41, 0xB09160,
        0x957345, 0x7F6038, 0x9F8054, 0x876A46
    };
    auto wood = [&](int c, float rough) {
        m.st = S(c, M_WOOD, rough, 0.0f, 0.0f);
    };
    auto rustNail = [&]() {
        int c = r.chance(0.42f) ? 0x6A4A34 : 0x56483A;
        m.st = S(c, M_METAL, r.r(0.62f, 0.78f), 0.0f, r.r(0.32f, 0.58f));
    };
    auto nailHead = [&](float x, float yTop, float z, float rad, float proud) {
        rustNail();
        m.cyl(vec3{x, yTop - 0.0015f, z}, vec3{x, yTop + proud, z},
              rad, rad * 0.86f, 6, true);
    };

    const float px[4] = {0.000f, 0.006f, -0.006f, 0.004f};
    const float pz[4] = {0.000f, 0.005f, -0.004f, 0.005f};
    const float bx[3] = {-0.50f, 0.0f, 0.50f};
    const float bz[3] = {-0.39f, 0.0f, 0.39f};
    const float zc[6] = {-0.413f, -0.2478f, -0.0826f, 0.0826f, 0.2478f, 0.413f};

    for (int L = 0; L < 4; ++L) {
        const float ox = px[L];
        const float oz = pz[L];
        const float y0 = L * 0.144f;
        const mat4 P = mTrans(vec3{ox, y0, oz});
        float rz[3] = {
            bz[0] + r.r(-0.001f, 0.001f),
            bz[1] + r.r(-0.001f, 0.001f),
            bz[2] + r.r(-0.001f, 0.001f)
        };

        for (int k = 0; k < 3; ++k) {
            float hx = r.r(0.580f, 0.590f);
            float hz = r.r(0.053f, 0.057f);
            float ax = r.r(-0.0015f, 0.0015f);
            float yw = r.r(-0.004f, 0.004f);
            wood(cols[r.i(8)], r.r(0.78f, 0.92f));
            m.X = X0 * P * mTrans(vec3{ax, 0.011f, rz[k]}) *
                  mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yw));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{hx, 0.011f, hz});
        }

        for (int j = 0; j < 3; ++j) {
            for (int k = 0; k < 3; ++k) {
                float hx = r.r(0.061f, 0.067f);
                float hz = r.r(0.048f, 0.051f);
                float yw = r.r(-0.025f, 0.025f);
                int ci[4] = {2, 5, 7, 0};
                wood(cols[ci[r.i(4)]], r.r(0.82f, 0.94f));
                m.X = X0 * P *
                      mTrans(vec3{bx[j] + r.r(-0.002f, 0.002f), 0.061f,
                                  rz[k] + r.r(-0.001f, 0.001f)}) *
                      mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yw));
                if (L >= 2) {
                    m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{hx, 0.039f, hz}, 0.004f);
                } else {
                    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{hx, 0.039f, hz});
                }
                if ((j == 0 && k == 0) || (j == 2 && k == 2)) {
                    float sgn = (k == 0) ? -1.0f : 1.0f;
                    float nx = r.r(-0.020f, 0.020f);
                    float ny = r.r(-0.012f, 0.012f);
                    rustNail();
                    m.cyl(vec3{nx, ny, sgn * (hz - 0.001f)},
                          vec3{nx, ny, sgn * (hz + 0.0025f)},
                          0.0048f, 0.0042f, 6, true);
                }
            }
        }

        for (int j = 0; j < 3; ++j) {
            float hx = r.r(0.049f, 0.052f);
            float hzl = r.r(0.478f, 0.485f);
            float zj = r.r(-0.001f, 0.001f);
            wood(cols[r.i(8)], r.r(0.80f, 0.92f));
            m.X = X0 * P * mTrans(vec3{bx[j], 0.111f, zj});
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{hx, 0.011f, hzl});
        }

        for (int j = 0; j < 6; ++j) {
            if (L == 3 && j == 3) {
                int bcol = cols[r.i(8)];
                float brough = r.r(0.76f, 0.90f);
                float bhz = r.r(0.071f, 0.073f);
                float zpos = zc[j] + r.r(-0.001f, 0.001f);
                float byaw = r.r(-0.006f, 0.006f);

                wood(bcol, brough);
                m.X = X0 * P * mTrans(vec3{-0.2775f, 0.133f, zpos}) *
                      mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, byaw));
                m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.3125f, 0.011f, bhz});
                nailHead(-0.2225f, 0.011f, r.r(-0.030f, 0.030f), 0.0052f, 0.0024f);
                nailHead(0.2775f, 0.011f, r.r(-0.030f, 0.030f), 0.0052f, 0.0024f);
                for (int t = 0; t < 3; ++t) {
                    wood(0xBFA06A, r.r(0.82f, 0.92f));
                    float tl = r.r(0.030f, 0.052f);
                    float tw = r.r(0.007f, 0.013f);
                    float th = r.r(0.0035f, 0.006f);
                    float ty = r.r(-0.003f, 0.003f);
                    float tz = r.r(-bhz * 0.72f, bhz * 0.72f);
                    m.box(vec3{0.3125f + tl * 0.5f - 0.012f, ty, tz},
                          vec3{tl * 0.5f + 0.012f, th, tw});
                }

                float tilt = r.r(0.012f, 0.020f);
                float zsh = r.r(-0.003f, 0.003f);
                wood(bcol, brough);
                m.X = X0 * P * mTrans(vec3{0.50f, 0.122f, zpos + zsh}) *
                      mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, tilt)) *
                      mTrans(vec3{-0.12f, 0.011f, 0.0f});
                m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.21f, 0.011f, bhz});
                nailHead(0.12f, 0.011f, r.r(-0.032f, -0.015f), 0.0050f, 0.0024f);
                nailHead(0.12f, 0.011f, r.r(0.015f, 0.032f), 0.0050f, 0.0024f);
                for (int t = 0; t < 2; ++t) {
                    wood(0xBFA06A, r.r(0.82f, 0.92f));
                    float tl = r.r(0.030f, 0.048f);
                    float tw = r.r(0.008f, 0.014f);
                    float th = r.r(0.0035f, 0.006f);
                    float ty = r.r(-0.003f, 0.003f);
                    float tz = r.r(-bhz * 0.68f, bhz * 0.68f);
                    m.box(vec3{-0.21f - tl * 0.5f + 0.012f, ty, tz},
                          vec3{tl * 0.5f + 0.012f, th, tw});
                }
                continue;
            }

            float hx = r.r(0.580f, 0.590f);
            float hz = r.r(0.070f, 0.073f);
            float ax = r.r(-0.0015f, 0.0015f);
            float az = r.r(-0.001f, 0.001f);
            float yw = r.r(-0.005f, 0.005f);
            wood(cols[r.i(8)], r.r(0.74f, 0.90f));
            m.X = X0 * P * mTrans(vec3{ax, 0.133f, zc[j] + az}) *
                  mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, yw));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{hx, 0.011f, hz});

            if (L == 3) {
                nailHead(-0.50f - ax, 0.011f, r.r(-0.032f, 0.032f), 0.0052f, 0.0024f);
                nailHead(0.50f - ax, 0.011f, r.r(-0.032f, 0.032f), 0.0052f, 0.0024f);
                if (j == 1 || j == 5) {
                    nailHead(-ax, 0.011f, r.r(-0.030f, 0.030f), 0.0050f, 0.0022f);
                }
                if (j == 1 || j == 4) {
                    wood(0x3D2D1D, 0.95f);
                    float cx = (j == 1) ? r.r(-0.33f, -0.22f) : r.r(0.18f, 0.32f);
                    m.box(vec3{cx, 0.0112f, r.r(-0.040f, 0.040f)},
                          vec3{r.r(0.050f, 0.100f), 0.0007f, 0.0018f});
                }
            }
        }
    }

    wood(0xC2A06C, r.r(0.82f, 0.92f));
    m.X = X0 * mTrans(vec3{0.125f, 0.576f, 0.240f}) *
          mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, r.r(-0.5f, 0.5f)));
    m.box(vec3{0.0f, 0.0016f, 0.0f}, vec3{0.045f, 0.0016f, 0.0060f});

    wood(0xB99562, r.r(0.84f, 0.94f));
    m.X = X0 * mTrans(vec3{0.060f, 0.576f, 0.268f}) *
          mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, r.r(-0.9f, 0.9f)));
    m.box(vec3{0.0f, 0.0012f, 0.0f}, vec3{0.028f, 0.0012f, 0.0045f});

    m.X = X0;
}

static void dsRoofAerial(MB &m)
{
  if (NightMesh::append<grid_placed_dsRoofAerial>(m, 123u)) return;
    Rng r(123);

    m.st = S(0x5E6368, M_METAL, 0.62f, 0.0f, 0.65f);
    m.cyl(vec3{0.0f, 0.395f, 0.0f}, vec3{0.0f, 0.475f, 0.0f}, 0.042f, 0.040f, 14, true);
    m.cyl(vec3{0.0f, 0.395f, 0.0f}, vec3{0.0f, 0.428f, 0.0f}, 0.052f, 0.052f, 14, true);

    m.st = S(0x9BA1A6, M_METAL, 0.56f, 0.0f, 0.75f);
    m.cyl(vec3{0.0f, 0.415f, 0.0f}, vec3{0.0f, 1.18f, 0.0f}, 0.019f, 0.018f, 12, true);

    m.st = S(0x5E6368, M_METAL, 0.62f, 0.0f, 0.65f);
    m.cyl(vec3{0.0f, 1.155f, 0.0f}, vec3{0.0f, 1.205f, 0.0f}, 0.024f, 0.024f, 12, true);

    m.st = S(0x9BA1A6, M_METAL, 0.56f, 0.0f, 0.75f);
    m.cyl(vec3{0.0f, 1.165f, 0.0f}, vec3{0.0f, 1.80f, 0.0f}, 0.015f, 0.0135f, 12, true);

    m.st = S(0xE0DCD2, M_PLAIN, 0.64f, 0.0f, 0.0f);
    m.cyl(vec3{0.0f, 1.772f, 0.0f}, vec3{0.0f, 1.80f, 0.0f}, 0.017f, 0.015f, 12, true);

    vec3 knee[3];
    for (int i = 0; i < 3; ++i) {
        const float a = PI * (0.5f + (float)i * (2.0f / 3.0f));
        vec3 d{std::cos(a), 0.0f, std::sin(a)};
        vec3 p0{d.x * 0.036f, 0.44f, d.z * 0.036f};
        vec3 p1{d.x * 0.50f, 0.022f, d.z * 0.50f};
        knee[i] = p0 + (p1 - p0) * 0.48f;
        m.st = S(0x5E6368, M_METAL, 0.62f, 0.0f, 0.65f);
        m.cyl(p0, p1, 0.015f, 0.011f, 10, true);
        m.st = S(0x2A2B2D, M_RUBBER, 0.86f, 0.0f, 0.0f);
        m.cyl(vec3{d.x * 0.50f, 0.0f, d.z * 0.50f}, vec3{d.x * 0.50f, 0.028f, d.z * 0.50f}, 0.040f, 0.034f, 12, true);
    }
    m.st = S(0x5E6368, M_METAL, 0.62f, 0.0f, 0.65f);
    for (int i = 0; i < 3; ++i)
        m.cyl(knee[i], knee[(i + 1) % 3], 0.0075f, 0.0075f, 8, false);

    m.st = S(0xB9BEC3, M_METAL, 0.52f, 0.0f, 0.80f);
    m.cyl(vec3{-0.68f, 1.60f, 0.0f}, vec3{0.86f, 1.60f, 0.0f}, 0.011f, 0.010f, 8, true);

    m.st = S(0xE0DCD2, M_PLAIN, 0.64f, 0.0f, 0.0f);
    m.cyl(vec3{-0.70f, 1.60f, 0.0f}, vec3{-0.675f, 1.60f, 0.0f}, 0.0125f, 0.0125f, 8, true);
    m.cyl(vec3{0.855f, 1.60f, 0.0f}, vec3{0.88f, 1.60f, 0.0f}, 0.0118f, 0.0115f, 8, true);

    m.st = S(0x5E6368, M_METAL, 0.62f, 0.0f, 0.65f);
    m.cyl(vec3{0.0f, 1.565f, 0.0f}, vec3{0.0f, 1.635f, 0.0f}, 0.0235f, 0.0235f, 12, true);
    m.box(vec3{0.0f, 1.617f, 0.0f}, vec3{0.034f, 0.010f, 0.022f});
    m.box(vec3{0.0f, 1.583f, 0.0f}, vec3{0.034f, 0.010f, 0.022f});
    m.st = S(0x9BA1A6, M_METAL, 0.55f, 0.0f, 0.70f);
    for (int ix = -1; ix <= 1; ix += 2)
        for (int iz = -1; iz <= 1; iz += 2)
            m.cyl(vec3{(float)ix * 0.022f, 1.568f, (float)iz * 0.012f},
                  vec3{(float)ix * 0.022f, 1.632f, (float)iz * 0.012f},
                  0.0035f, 0.0035f, 6, true);

    m.st = S(0x5E6368, M_METAL, 0.62f, 0.0f, 0.65f);
    m.cyl(vec3{0.0f, 1.322f, 0.0f}, vec3{0.0f, 1.358f, 0.0f}, 0.0215f, 0.0215f, 12, true);
    m.box(vec3{0.32f, 1.60f, 0.0f}, vec3{0.015f, 0.015f, 0.015f});
    m.st = S(0x9BA1A6, M_METAL, 0.56f, 0.0f, 0.75f);
    m.cyl(vec3{0.0f, 1.34f, 0.0f}, vec3{0.32f, 1.596f, 0.0f}, 0.0075f, 0.0065f, 8, true);

    const float ex[8] = {-0.60f, -0.10f, 0.10f, 0.28f, 0.44f, 0.58f, 0.70f, 0.80f};
    const float eh[8] = {0.39f, 0.31f, 0.29f, 0.27f, 0.24f, 0.22f, 0.20f, 0.18f};
    for (int i = 0; i < 8; ++i) {
        const float yaw = r.r(-0.018f, 0.018f);
        const float h = eh[i] * r.r(0.975f, 1.025f);
        const float rad = (i == 0) ? 0.0058f : (0.0042f + r.r(0.0f, 0.0005f));
        vec3 dir{std::sin(yaw), 0.0f, std::cos(yaw)};
        vec3 c{ex[i], 1.630f, 0.0f};
        m.st = S(0xB9BEC3, M_METAL, 0.52f, 0.0f, 0.80f);
        m.cyl(c - dir * h, c + dir * h, rad, rad, 8, true);
        m.st = S(0x5E6368, M_METAL, 0.62f, 0.0f, 0.65f);
        m.box(vec3{ex[i], 1.617f, 0.0f}, vec3{0.010f, 0.013f, 0.013f});
        m.st = S(0x9BA1A6, M_METAL, 0.55f, 0.0f, 0.70f);
        m.box(vec3{ex[i], 1.618f, 0.016f}, vec3{0.0038f, 0.0038f, 0.0038f});
    }

    m.st = S(0xB9BEC3, M_METAL, 0.52f, 0.0f, 0.80f);
    m.cyl(vec3{-0.34f, 1.630f, 0.025f}, vec3{-0.34f, 1.630f, 0.32f}, 0.0046f, 0.0046f, 8, true);
    m.cyl(vec3{-0.34f, 1.630f, -0.025f}, vec3{-0.34f, 1.630f, -0.32f}, 0.0046f, 0.0046f, 8, true);
    m.st = S(0xE0DCD2, M_PLAIN, 0.64f, 0.0f, 0.0f);
    m.box(vec3{-0.34f, 1.630f, 0.0f}, vec3{0.013f, 0.011f, 0.028f});
    m.st = S(0x5E6368, M_METAL, 0.62f, 0.0f, 0.65f);
    m.box(vec3{-0.34f, 1.617f, 0.0f}, vec3{0.012f, 0.013f, 0.013f});
    m.st = S(0x9BA1A6, M_METAL, 0.55f, 0.0f, 0.70f);
    m.box(vec3{-0.34f, 1.618f, 0.016f}, vec3{0.0038f, 0.0038f, 0.0038f});

    m.st = S(0x17181A, M_RUBBER, 0.80f, 0.0f, 0.0f);
    std::vector<vec3> cab{
        vec3{-0.34f, 1.621f, 0.018f},
        vec3{-0.34f, 1.592f, 0.014f},
        vec3{-0.10f, 1.592f, 0.014f},
        vec3{0.00f, 1.592f, 0.014f},
        vec3{0.00f, 1.55f, 0.019f},
        vec3{0.00f, 1.20f, 0.019f},
        vec3{0.00f, 1.15f, 0.023f},
        vec3{0.00f, 0.48f, 0.023f},
        vec3{0.00f, 0.45f, 0.031f}
    };
    m.tube(cab, 0.0058f, 6);
    m.st = S(0x2C2D30, M_PLAIN, 0.70f, 0.0f, 0.0f);
    m.box(vec3{0.0f, 0.62f, 0.014f}, vec3{0.024f, 0.012f, 0.020f});
    m.box(vec3{0.0f, 0.90f, 0.014f}, vec3{0.024f, 0.012f, 0.020f});
    m.box(vec3{0.0f, 1.10f, 0.014f}, vec3{0.024f, 0.012f, 0.020f});

    m.st = S(0x5E6368, M_METAL, 0.62f, 0.0f, 0.65f);
    m.cyl(vec3{0.0f, 1.68f, 0.0f}, vec3{0.0f, 1.735f, 0.0f}, 0.023f, 0.023f, 12, true);
    for (int i = 0; i < 3; ++i) {
        const float a = PI * (1.0f / 6.0f + (float)i * (2.0f / 3.0f));
        vec3 d{std::cos(a), 0.0f, std::sin(a)};
        vec3 T{d.x * 0.038f, 1.708f, d.z * 0.038f};
        vec3 B{d.x * 0.68f, 0.072f, d.z * 0.68f};
        m.st = S(0x5E6368, M_METAL, 0.62f, 0.0f, 0.65f);
        m.box(vec3{d.x * 0.033f, 1.708f, d.z * 0.033f}, vec3{0.012f, 0.018f, 0.012f});
        m.st = S(0x8E949A, M_METAL, 0.55f, 0.0f, 0.70f);
        m.cyl(T, B, 0.0035f, 0.0035f, 5, false);
        m.st = S(0x6D7277, M_METAL, 0.65f, 0.0f, 0.50f);
        m.cyl(vec3{d.x * 0.68f, 0.0f, d.z * 0.68f}, vec3{d.x * 0.68f, 0.018f, d.z * 0.68f}, 0.045f, 0.042f, 10, true);
        m.st = S(0x5E6368, M_METAL, 0.62f, 0.0f, 0.65f);
        m.box(vec3{d.x * 0.68f, 0.048f, d.z * 0.68f}, vec3{0.018f, 0.034f, 0.018f});
        vec3 w = B - T;
        vec3 wd = w / len(w);
        m.st = S(0x9BA1A6, M_METAL, 0.55f, 0.0f, 0.70f);
        m.cyl(T + w * 0.86f, T + w * 0.94f, 0.0085f, 0.0085f, 8, true);
        m.cyl(T + w * 0.856f - wd * 0.010f, T + w * 0.856f + wd * 0.010f, 0.012f, 0.012f, 6, true);
        m.cyl(T + w * 0.944f - wd * 0.010f, T + w * 0.944f + wd * 0.010f, 0.012f, 0.012f, 6, true);
    }
}
