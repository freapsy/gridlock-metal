// Tank, jet and kit of the soldiers. Drafted by DeepSeek V4.1 Flash, one function a piece: metres, +x ahead, ground at 0.
#pragma once
static void dsTankHull(MB &m, unsigned paint, unsigned dark)
{
  if (NightMesh::append<grid_placed_dsTankHull>(m, 123u, paint, dark)) return;
    const mat4 X0 = m.X;
    const auto st0 = m.st;
    Rng r(0x5A17);

    auto setM = [&](unsigned c, auto mt, float rough, float metal) {
        m.st = S(c, mt, rough, 0.f, metal);
    };
    auto setE = [&](unsigned c, auto mt, float rough, float metal, float emit) {
        m.st = S(c, mt, rough, emit, metal);
    };
    auto vary = [](unsigned c, float f) -> unsigned {
        int rr = (int)(((c >> 16) & 255) * f);
        int gg = (int)(((c >> 8) & 255) * f);
        int bb = (int)((c & 255) * f);
        if (rr > 255) rr = 255;
        if (gg > 255) gg = 255;
        if (bb > 255) bb = 255;
        return ((unsigned)rr << 16) | ((unsigned)gg << 8) | (unsigned)bb;
    };
    auto mixf = [](float a, float b, float t) { return a + (b - a) * t; };
    auto at = [&](vec3 p) { m.X = X0 * mTrans(p); };
    auto atR = [&](vec3 p, float a) { m.X = X0 * mTrans(p) * mQuat(qaxis(vec3{0.f, 0.f, 1.f}, a)); };

    const unsigned cSteel = 0x6E6F68u;
    const unsigned cTrack = 0x3D3B36u;
    const unsigned cRubber = 0x1C1B19u;
    const unsigned cDark = 0x232421u;
    const unsigned cRust = 0x6B4428u;
    const unsigned cDirt = 0x5C4C38u;
    const unsigned cWood = 0x7A5A36u;

    /* ---------------- HULL ---------------- */
    setM(vary(paint, 0.96f), M_CARPAINT, 0.62f, 0.30f);
    at(vec3{-0.11f, 0.83f, 0.f});
    m.box(vec3{0.f, 0.f, 0.f}, vec3{3.09f, 0.41f, 1.22f});

    setM(vary(paint, 1.02f), M_CARPAINT, 0.60f, 0.32f);
    at(vec3{-0.45f, 1.43f, 0.f});
    m.box(vec3{0.f, 0.f, 0.f}, vec3{2.75f, 0.19f, 1.60f});

    at(vec3{-3.35f, 1.30f, 0.f});
    m.box(vec3{0.f, 0.f, 0.f}, vec3{0.15f, 0.32f, 1.58f});

    setM(vary(paint, 0.90f), M_CARPAINT, 0.66f, 0.28f);
    for (int s = -1; s <= 1; s += 2) {
        m.X = X0 * mTrans(vec3{-0.11f, 0.45f, s * 1.185f}) * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, 0.785f));
        m.box(vec3{0.f, 0.f, 0.f}, vec3{3.07f, 0.05f, 0.05f});
        m.X = X0 * mTrans(vec3{-0.015f, 1.615f, s * 1.598f}) * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, 0.785f));
        m.box(vec3{0.f, 0.f, 0.f}, vec3{2.285f, 0.03f, 0.03f});
    }

    /* ---------------- UPPER FRONT GLACIS ---------------- */
    {
        const vec2 A{2.30f, 1.60f}, B{3.42f, 1.10f};
        const float dx = B.x - A.x;
        const float dy = B.y - A.y;
        const float plen = std::sqrt(dx * dx + dy * dy);
        const float ang = std::atan2(dy, dx);
        const vec3 mid{(A.x + B.x) * 0.5f, (A.y + B.y) * 0.5f, 0.f};
        atR(mid, ang);
        setM(vary(paint, 1.0f), M_CARPAINT, 0.60f, 0.30f);
        m.box(vec3{0.f, 0.f, 0.f}, vec3{plen * 0.5f + 0.015f, 0.055f, 1.60f});

        setM(vary(dark, 1.25f), M_CARPAINT, 0.68f, 0.25f);
        for (int i = -3; i <= 3; ++i) {
            if (i == 0) continue;
            const float zo = i * 0.42f;
            const float xo = (i & 1) ? 0.02f : -0.02f;
            m.box(vec3{-0.145f + xo, 0.065f, zo}, vec3{0.24f, 0.022f, 0.18f});
        }
        setM(cSteel, M_METAL, 0.55f, 0.9f);
        for (int i = -3; i <= 3; ++i) {
            if (i == 0) continue;
            const float zo = i * 0.42f;
            const float xo = (i & 1) ? 0.02f : -0.02f;
            for (int k = -1; k <= 1; k += 2) {
                m.cyl(vec3{-0.145f + xo, 0.080f, zo + k * 0.12f},
                      vec3{-0.145f + xo, 0.115f, zo + k * 0.12f},
                      0.022f, 0.022f, 6, true);
            }
        }
        setM(vary(cTrack, 0.98f), M_METAL, 0.72f, 0.55f);
        m.box(vec3{-0.145f, 0.089f, 0.f}, vec3{0.085f, 0.034f, 0.21f});
        setM(vary(cRubber, 1.0f), M_RUBBER, 0.95f, 0.02f);
        m.box(vec3{-0.145f, 0.131f, 0.f}, vec3{0.062f, 0.008f, 0.185f});
        setM(cSteel, M_METAL, 0.55f, 0.85f);
        for (int k = -1; k <= 1; k += 2) {
            m.box(vec3{-0.145f, 0.089f, k * 0.224f}, vec3{0.10f, 0.034f, 0.014f});
        }
    }

    /* ---------------- LOWER FRONT GLACIS ---------------- */
    {
        const vec2 A{2.98f, 0.42f}, B{3.42f, 0.95f};
        const float dx = B.x - A.x;
        const float dy = B.y - A.y;
        const float plen = std::sqrt(dx * dx + dy * dy);
        const float ang = std::atan2(dy, dx);
        const vec3 mid{(A.x + B.x) * 0.5f, (A.y + B.y) * 0.5f, 0.f};
        atR(mid, ang);
        setM(vary(paint, 0.95f), M_CARPAINT, 0.63f, 0.30f);
        m.box(vec3{0.f, 0.f, 0.f}, vec3{plen * 0.5f + 0.015f, 0.055f, 1.22f});

        const vec3 org{mid.x + dy / plen * 0.055f, mid.y - dx / plen * 0.055f, 0.f};
        atR(org, ang);
        for (int k = -1; k <= 1; k += 2) {
            const float zc = k * 0.55f;
            setM(vary(cTrack, 0.95f), M_METAL, 0.72f, 0.55f);
            m.box(vec3{0.f, -0.089f, zc}, vec3{0.085f, 0.034f, 0.21f});
            setM(vary(cRubber, 1.0f), M_RUBBER, 0.95f, 0.02f);
            m.box(vec3{0.f, -0.131f, zc}, vec3{0.062f, 0.008f, 0.185f});
            setM(cSteel, M_METAL, 0.55f, 0.85f);
            for (int e = -1; e <= 1; e += 2) {
                m.box(vec3{0.f, -0.089f, zc + e * 0.224f}, vec3{0.10f, 0.034f, 0.014f});
            }
        }
    }

    /* ---------------- NOSE, REAR, FENDERS ---------------- */
    setM(vary(paint, 0.92f), M_CARPAINT, 0.62f, 0.30f);
    at(vec3{3.42f, 1.03f, 0.f});
    m.box(vec3{0.f, 0.f, 0.f}, vec3{0.05f, 0.13f, 1.22f});

    for (int s = -1; s <= 1; s += 2) {
        setM(vary(dark, 1.05f), M_METAL, 0.65f, 0.55f);
        at(vec3{3.46f, 1.10f, s * 0.98f});
        m.box(vec3{0.f, 0.f, 0.f}, vec3{0.035f, 0.045f, 0.09f});
        setE(0xFFC44Au, M_PLAIN, 0.25f, 0.1f, 0.9f);
        at(vec3{3.492f, 1.10f, s * 0.98f});
        m.box(vec3{0.f, 0.f, 0.f}, vec3{0.007f, 0.03f, 0.07f});
    }

    setM(cSteel, M_METAL, 0.5f, 0.9f);
    for (int i = -1; i <= 1; ++i) {
        const float z = i * 0.55f;
        m.cyl(vec3{3.46f, 1.02f, z}, vec3{3.489f, 1.02f, z}, 0.024f, 0.022f, 6, true);
    }

    {
        const vec2 A{-3.18f, 0.42f}, B{-3.44f, 0.99f};
        const float dx = B.x - A.x;
        const float dy = B.y - A.y;
        const float plen = std::sqrt(dx * dx + dy * dy);
        const float ang = std::atan2(dy, dx);
        const vec3 mid{(A.x + B.x) * 0.5f, (A.y + B.y) * 0.5f, 0.f};
        atR(mid, ang);
        setM(vary(paint, 0.93f), M_CARPAINT, 0.64f, 0.28f);
        m.box(vec3{0.f, 0.f, 0.f}, vec3{plen * 0.5f + 0.015f, 0.055f, 1.22f});
    }

    setM(vary(paint, 0.9f), M_CARPAINT, 0.64f, 0.28f);
    at(vec3{-3.465f, 1.585f, 0.f});
    m.box(vec3{0.f, 0.f, 0.f}, vec3{0.035f, 0.035f, 1.58f});

    setM(vary(paint, 0.88f), M_CARPAINT, 0.68f, 0.25f);
    for (int s = -1; s <= 1; s += 2) {
        at(vec3{2.34f, 1.52f, s * 1.58f});
        m.box(vec3{0.f, 0.f, 0.f}, vec3{0.06f, 0.10f, 0.03f});
        at(vec3{-3.22f, 1.54f, s * 1.58f});
        m.box(vec3{0.f, 0.f, 0.f}, vec3{0.05f, 0.08f, 0.03f});
        at(vec3{2.80f, 1.34f, s * 1.45f});
        m.box(vec3{0.f, 0.f, 0.f}, vec3{0.50f, 0.025f, 0.235f});
    }

    /* ---------------- DRIVER HATCH + DECK ---------------- */
    at(vec3{0.f, 0.f, 0.f});
    setM(vary(paint, 1.04f), M_CARPAINT, 0.60f, 0.30f);
    m.cyl(vec3{1.52f, 1.61f, 0.f}, vec3{1.52f, 1.67f, 0.f}, 0.32f, 0.30f, 16, true);
    m.cyl(vec3{1.52f, 1.665f, 0.f}, vec3{1.52f, 1.70f, 0.f}, 0.25f, 0.24f, 14, true);

    setM(cSteel, M_METAL, 0.55f, 0.85f);
    m.cyl(vec3{1.79f, 1.69f, -0.16f}, vec3{1.79f, 1.69f, 0.16f}, 0.035f, 0.035f, 8, true);
    m.box(vec3{1.52f, 1.715f, 0.f}, vec3{0.11f, 0.015f, 0.015f});

    setM(cDark, M_METAL, 0.35f, 0.4f);
    for (int i = -1; i <= 1; ++i) {
        m.box(vec3{1.86f, 1.66f, i * 0.16f}, vec3{0.055f, 0.05f, 0.06f});
    }
    setM(0x2A3A45u, M_PLAIN, 0.15f, 0.2f);
    for (int i = -1; i <= 1; ++i) {
        m.box(vec3{1.916f, 1.685f, i * 0.16f}, vec3{0.006f, 0.028f, 0.048f});
    }

    setM(cSteel, M_METAL, 0.55f, 0.9f);
    for (int i = 0; i < 8; ++i) {
        const float a = i * (TAU / 8.0f) + 0.2f;
        m.box(vec3{1.52f + std::cos(a) * 0.215f, 1.708f, std::sin(a) * 0.215f}, vec3{0.022f, 0.012f, 0.022f});
    }

    setM(vary(paint, 0.9f), M_CARPAINT, 0.7f, 0.25f);
    for (int i = 0; i < 4; ++i) {
        m.box(vec3{2.02f + i * 0.09f, 1.624f, 0.f}, vec3{0.022f, 0.008f, 1.34f});
    }

    /* ---------------- TURRET RING ---------------- */
    at(vec3{0.f, 0.f, 0.f});
    setM(dark, M_METAL, 0.55f, 0.85f);
    m.cyl(vec3{0.f, 1.61f, 0.f}, vec3{0.f, 1.665f, 0.f}, 0.95f, 0.95f, 24, true);
    setM(cDark, M_METAL, 0.8f, 0.4f);
    m.cyl(vec3{0.f, 1.66f, 0.f}, vec3{0.f, 1.69f, 0.f}, 0.82f, 0.82f, 24, true);
    setM(vary(dark, 1.25f), M_METAL, 0.45f, 0.9f);
    {
        std::vector<vec3> ring;
        const int n = 16;
        for (int i = 0; i <= n; ++i) {
            const float a = i * (TAU / n);
            ring.push_back(vec3{std::cos(a) * 0.95f, 1.675f, std::sin(a) * 0.95f});
        }
        m.tube(ring, 0.035f, 6);
    }
    setM(cSteel, M_METAL, 0.5f, 0.9f);
    for (int i = 0; i < 12; ++i) {
        const float a = i * (TAU / 12.0f) + 0.1f;
        const float bx = std::cos(a) * 0.885f;
        const float bz = std::sin(a) * 0.885f;
        m.cyl(vec3{bx, 1.655f, bz}, vec3{bx, 1.695f, bz}, 0.032f, 0.028f, 6, true);
    }

    /* ---------------- SIDE SKIRTS ---------------- */
    {
        const int nP = 7;
        const float len = 0.88f, gap = 0.05f;
        const float x0 = -3.25f;
        for (int s = -1; s <= 1; s += 2) {
            setM(vary(dark, 1.15f), M_CARPAINT, 0.68f, 0.3f);
            at(vec3{-0.025f, 1.49f, s * 1.675f});
            m.box(vec3{0.f, 0.f, 0.f}, vec3{3.25f, 0.035f, 0.075f});
            for (int i = 0; i < nP; ++i) {
                const float cx = x0 + len * 0.5f + i * (len + gap);
                const float sh = 0.90f + r.r(-0.05f, 0.07f);
                unsigned pc = vary(paint, sh);
                if (r.chance(0.25f)) pc = vary(paint, sh * 0.82f);
                setM(pc, M_CARPAINT, 0.64f, 0.30f);
                at(vec3{cx, 1.02f, s * 1.7125f});
                m.box(vec3{0.f, 0.f, 0.f}, vec3{len * 0.5f, 0.44f, 0.025f});
                setM(vary(dark, 1.2f), M_CARPAINT, 0.7f, 0.3f);
                at(vec3{cx, 0.605f, s * 1.7325f});
                m.box(vec3{0.f, 0.f, 0.f}, vec3{len * 0.5f - 0.02f, 0.035f, 0.0125f});
                setM(cSteel, M_METAL, 0.55f, 0.9f);
                for (int k = -1; k <= 1; k += 2) {
                    at(vec3{cx + k * 0.30f, 1.492f, s * 1.712f});
                    m.box(vec3{0.f, 0.f, 0.f}, vec3{0.065f, 0.05f, 0.032f});
                }
                for (int a = -1; a <= 1; a += 2) {
                    for (int b = -1; b <= 1; b += 2) {
                        const float bx = cx + a * 0.33f;
                        const float by = (b < 0) ? 1.36f : 0.68f;
                        at(vec3{bx, by + r.r(-0.01f, 0.01f), s * 1.7415f});
                        m.box(vec3{0.f, 0.f, 0.f}, vec3{0.028f, 0.028f, 0.008f});
                    }
                }
            }
        }
    }

    /* ---------------- ROAD WHEELS ---------------- */
    {
        const float wheelX[6] = { -2.16f, -1.30f, -0.44f, 0.44f, 1.30f, 2.16f };
        for (int s = -1; s <= 1; s += 2) {
            const float zc = s * 1.46f;
            for (int wi = 0; wi < 6; ++wi) {
                const float wx = wheelX[wi];
                at(vec3{wx, 0.42f, zc});
                setM(vary(cRubber, r.r(0.9f, 1.15f)), M_RUBBER, 0.95f, 0.02f);
                m.cyl(vec3{0.f, 0.f, -0.21f}, vec3{0.f, 0.f, -0.05f}, 0.37f, 0.37f, 10, true);
                m.cyl(vec3{0.f, 0.f, 0.05f}, vec3{0.f, 0.f, 0.21f}, 0.37f, 0.37f, 10, true);
                setM(vary(dark, 1.25f), M_METAL, 0.6f, 0.7f);
                m.cyl(vec3{0.f, 0.f, -0.215f}, vec3{0.f, 0.f, 0.215f}, 0.30f, 0.30f, 10, true);
                setM(vary(dark, 1.1f), M_METAL, 0.6f, 0.75f);
                m.cyl(vec3{0.f, 0.f, -0.22f}, vec3{0.f, 0.f, 0.22f}, 0.115f, 0.115f, 8, true);
                setM(cSteel, M_METAL, 0.5f, 0.9f);
                for (int b = 0; b < 4; ++b) {
                    const float a = b * (TAU / 4.0f) + 0.4f;
                    m.box(vec3{std::cos(a) * 0.19f, std::sin(a) * 0.19f, s * 0.212f}, vec3{0.026f, 0.026f, 0.012f});
                }
                setM(vary(dark, 0.95f), M_METAL, 0.7f, 0.55f);
                m.box(vec3{0.14f, 0.09f, -s * 0.14f}, vec3{0.075f, 0.07f, 0.12f});
                m.box(vec3{0.f, 0.16f, -s * 0.20f}, vec3{0.125f, 0.125f, 0.14f});
            }
        }
    }

    /* ---------------- IDLER ---------------- */
    for (int s = -1; s <= 1; s += 2) {
        const vec3 sc{-2.95f, 0.68f, s * 1.46f};
        at(sc);
        setM(vary(dark, 1.2f), M_METAL, 0.6f, 0.7f);
        m.cyl(vec3{0.f, 0.f, -0.22f}, vec3{0.f, 0.f, 0.17f}, 0.33f, 0.33f, 12, true);
        setM(vary(cTrack, 1.1f), M_METAL, 0.7f, 0.65f);
        m.cyl(vec3{0.f, 0.f, -0.22f}, vec3{0.f, 0.f, 0.19f}, 0.125f, 0.125f, 8, true);
        setM(vary(dark, 1.35f), M_METAL, 0.55f, 0.75f);
        for (int k = 0; k < 6; ++k) {
            const float a = k * (TAU / 6.0f);
            const float c = std::cos(a), sn = std::sin(a);
            m.X = X0 * mTrans(vec3{sc.x + c * 0.19f, sc.y + sn * 0.19f, s * 1.655f}) * mQuat(qaxis(vec3{0.f, 0.f, 1.f}, a));
            m.box(vec3{0.f, 0.f, 0.f}, vec3{0.115f, 0.038f, 0.022f});
        }
        setM(cSteel, M_METAL, 0.5f, 0.9f);
        at(sc);
        m.cyl(vec3{0.f, 0.f, s * 0.19f}, vec3{0.f, 0.f, s * 0.225f}, 0.075f, 0.055f, 8, true);
        setM(vary(dark, 1.0f), M_METAL, 0.65f, 0.6f);
        m.box(vec3{0.f, 0.f, -s * 0.20f}, vec3{0.15f, 0.10f, 0.14f});
    }

    /* ---------------- SPROCKET ---------------- */
    for (int s = -1; s <= 1; s += 2) {
        at(vec3{2.85f, 0.72f, s * 1.46f});
        setM(vary(dark, 1.1f), M_METAL, 0.6f, 0.75f);
        m.cyl(vec3{0.f, 0.f, -0.20f}, vec3{0.f, 0.f, 0.20f}, 0.30f, 0.30f, 12, true);
        setM(vary(cTrack, 1.15f), M_METAL, 0.68f, 0.65f);
        m.cyl(vec3{0.f, 0.f, -0.21f}, vec3{0.f, 0.f, 0.21f}, 0.14f, 0.14f, 10, true);
        setM(vary(dark, 1.3f), M_METAL, 0.55f, 0.8f);
        m.cyl(vec3{0.f, 0.f, s * 0.205f}, vec3{0.f, 0.f, s * 0.227f}, 0.09f, 0.07f, 8, true);
        setM(vary(cTrack, 1.3f), M_METAL, 0.62f, 0.8f);
        const int nT = 11;
        for (int k = 0; k < nT; ++k) {
            const float a = k * (TAU / nT);
            const float c = std::cos(a), sn = std::sin(a);
            for (int zr = -1; zr <= 1; zr += 2) {
                m.X = X0 * mTrans(vec3{2.85f + c * 0.335f, 0.72f + sn * 0.335f, s * 1.46f + zr * 0.125f}) * mQuat(qaxis(vec3{0.f, 0.f, 1.f}, a));
                m.box(vec3{0.f, 0.f, 0.f}, vec3{0.052f, 0.048f, 0.05f});
            }
        }
        setM(cSteel, M_METAL, 0.5f, 0.9f);
        at(vec3{2.85f, 0.72f, s * 1.46f});
        for (int b = 0; b < 6; ++b) {
            const float a = b * (TAU / 6.0f) + 0.25f;
            m.box(vec3{std::cos(a) * 0.205f, std::sin(a) * 0.205f, s * 0.204f}, vec3{0.026f, 0.026f, 0.011f});
        }
        setM(vary(dark, 0.95f), M_METAL, 0.65f, 0.6f);
        m.cyl(vec3{0.f, 0.f, -s * 0.28f}, vec3{0.f, 0.f, -s * 0.12f}, 0.17f, 0.17f, 8, true);
    }

    /* ---------------- TRACK ---------------- */
    for (int s = -1; s <= 1; s += 2) {
        const float zc = s * 1.46f;
        std::vector<vec2> path;
        {
            const int n = 14;
            for (int i = 0; i <= n; ++i) {
                const float t = i / (float)n;
                const float x = mixf(-2.95f, 2.85f, t);
                const float y = mixf(1.035f, 1.08f, t) - 0.093f * std::sin(PI * t) + 0.012f * std::sin(PI * 3.f * t);
                path.push_back(vec2{x, y});
            }
        }
        const int nArc = 12;
        for (int i = 1; i <= nArc; ++i) {
            const float a = PI * 0.5f - i * (PI / nArc);
            path.push_back(vec2{2.85f + std::cos(a) * 0.36f, 0.72f + std::sin(a) * 0.36f});
        }
        for (int i = 1; i <= 4; ++i) {
            const float t = i / 4.f;
            path.push_back(vec2{mixf(2.85f, 2.48f, t), mixf(0.36f, 0.03f, t)});
        }
        for (int i = 1; i <= 10; ++i) {
            const float t = i / 10.f;
            path.push_back(vec2{mixf(2.48f, -2.48f, t), 0.03f});
        }
        for (int i = 1; i <= 4; ++i) {
            const float t = i / 4.f;
            path.push_back(vec2{mixf(-2.48f, -2.95f, t), mixf(0.03f, 0.325f, t)});
        }
        for (int i = 1; i <= nArc; ++i) {
            const float a = -PI * 0.5f - i * (PI / nArc);
            path.push_back(vec2{-2.95f + std::cos(a) * 0.355f, 0.68f + std::sin(a) * 0.355f});
        }

        std::vector<float> cum;
        cum.push_back(0.f);
        for (int i = 1; i < (int)path.size(); ++i) {
            const float dx = path[i].x - path[i - 1].x;
            const float dy = path[i].y - path[i - 1].y;
            cum.push_back(cum.back() + std::sqrt(dx * dx + dy * dy));
        }
        const float total = cum.back();
        const int N = (int)(total / 0.20f + 0.5f);
        const float spacing = total / (float)N;
        int seg = 0;
        for (int i = 0; i < N; ++i) {
            const float target = (i + 0.5f) * spacing;
            while (seg + 1 < (int)path.size() && cum[seg + 1] < target) ++seg;
            const float t0c = cum[seg], t1c = cum[seg + 1];
            const float t = (t1c > t0c) ? (target - t0c) / (t1c - t0c) : 0.f;
            const float px = mixf(path[seg].x, path[seg + 1].x, t);
            const float py = mixf(path[seg].y, path[seg + 1].y, t);
            const float ang = std::atan2(path[seg + 1].y - path[seg].y, path[seg + 1].x - path[seg].x);
            unsigned lc = vary(cTrack, r.r(0.88f, 1.12f));
            if (r.chance(0.10f)) lc = vary(cRust, 0.75f);
            setM(lc, M_METAL, 0.72f, 0.55f);
            m.X = X0 * mTrans(vec3{px, py, zc}) * mQuat(qaxis(vec3{0.f, 0.f, 1.f}, ang));
            m.box(vec3{0.f, 0.f, 0.f}, vec3{0.082f, 0.028f, 0.22f});
            setM(vary(cRubber, r.r(0.85f, 1.12f)), M_RUBBER, 0.95f, 0.02f);
            m.quad(vec3{-0.062f, 0.0295f, 0.185f}, vec3{0.062f, 0.0295f, 0.185f},
                   vec3{0.062f, 0.0295f, -0.185f}, vec3{-0.062f, 0.0295f, -0.185f});
        }
        m.X = X0;
    }

    /* ---------------- ENGINE GRILLE ---------------- */
    at(vec3{0.f, 0.f, 0.f});
    setM(cDark, M_METAL, 0.75f, 0.45f);
    m.box(vec3{-2.30f, 1.625f, 0.f}, vec3{0.68f, 0.012f, 0.86f});
    setM(vary(dark, 1.3f), M_METAL, 0.62f, 0.6f);
    m.box(vec3{-2.98f, 1.65f, 0.f}, vec3{0.045f, 0.028f, 0.90f});
    m.box(vec3{-1.62f, 1.65f, 0.f}, vec3{0.045f, 0.028f, 0.90f});
    for (int k = -1; k <= 1; k += 2) {
        m.box(vec3{-2.30f, 1.65f, k * 0.86f}, vec3{0.70f, 0.028f, 0.045f});
        m.box(vec3{-2.30f, 1.648f, k * 0.43f}, vec3{0.68f, 0.022f, 0.02f});
    }
    setM(vary(dark, 1.55f), M_METAL, 0.55f, 0.7f);
    for (int i = 0; i < 12; ++i) {
        const float x = -2.92f + i * 0.112f;
        for (int k = -1; k <= 1; k += 2) {
            m.box(vec3{x, 1.655f, k * 0.215f}, vec3{0.018f, 0.022f, 0.39f});
        }
    }
    setM(cSteel, M_METAL, 0.5f, 0.9f);
    for (int i = 0; i < 5; ++i) {
        const float x = -2.94f + i * 0.33f;
        for (int k = -1; k <= 1; k += 2) {
            m.box(vec3{x, 1.684f, k * 0.88f}, vec3{0.026f, 0.012f, 0.026f});
        }
    }
    setM(cDark, M_METAL, 0.7f, 0.5f);
    m.box(vec3{-1.28f, 1.628f, 0.85f}, vec3{0.26f, 0.012f, 0.42f});
    setM(vary(dark, 1.4f), M_METAL, 0.6f, 0.65f);
    for (int i = 0; i < 6; ++i) {
        m.box(vec3{-1.48f + i * 0.08f, 1.65f, 0.85f}, vec3{0.016f, 0.02f, 0.38f});
    }
    m.box(vec3{-1.28f, 1.645f, 0.85f}, vec3{0.26f, 0.018f, 0.022f});

    /* ---------------- EXHAUST ---------------- */
    for (int s = -1; s <= 1; s += 2) {
        setM(vary(dark, 0.95f), M_METAL, 0.72f, 0.5f);
        m.box(vec3{-2.75f, 1.52f, s * 1.63f}, vec3{0.42f, 0.09f, 0.055f});
        setM(vary(cRust, 0.9f), M_METAL, 0.9f, 0.25f);
        for (int i = 0; i < 5; ++i) {
            m.box(vec3{-3.08f + i * 0.17f, 1.615f, s * 1.63f}, vec3{0.02f, 0.018f, 0.045f});
        }
        setM(vary(cRust, 0.8f), M_METAL, 0.92f, 0.2f);
        m.cyl(vec3{-3.10f, 1.52f, s * 1.625f}, vec3{-3.45f, 1.56f, s * 1.625f}, 0.06f, 0.055f, 8, true);
        setM(cDark, M_METAL, 0.9f, 0.2f);
        m.cyl(vec3{-3.44f, 1.559f, s * 1.625f}, vec3{-3.454f, 1.561f, s * 1.625f}, 0.042f, 0.042f, 8, true);
    }

    /* ---------------- HEADLIGHTS ---------------- */
    for (int s = -1; s <= 1; s += 2) {
        const float z = s * 1.02f;
        setM(vary(dark, 1.05f), M_METAL, 0.65f, 0.55f);
        m.box(vec3{3.10f, 1.20f, z}, vec3{0.06f, 0.09f, 0.05f});
        setM(vary(paint, 1.05f), M_CARPAINT, 0.6f, 0.35f);
        m.cyl(vec3{3.05f, 1.34f, z}, vec3{3.27f, 1.34f, z}, 0.105f, 0.125f, 10, true);
        setE(0xFFE9B0u, M_PLAIN, 0.15f, 0.1f, 1.4f);
        m.cyl(vec3{3.27f, 1.34f, z}, vec3{3.30f, 1.34f, z}, 0.108f, 0.098f, 10, true);
        setM(cSteel, M_METAL, 0.55f, 0.85f);
        m.cyl(vec3{3.295f, 1.34f, z}, vec3{3.32f, 1.34f, z}, 0.135f, 0.135f, 10, false);
        for (int k = -1; k <= 1; ++k) {
            m.box(vec3{3.332f, 1.34f, z + k * 0.062f}, vec3{0.012f, 0.122f, 0.012f});
        }
        m.box(vec3{3.332f, 1.34f, z}, vec3{0.012f, 0.012f, 0.125f});
    }

    /* ---------------- TOW HOOKS ---------------- */
    for (int s = -1; s <= 1; s += 2) {
        const float z = s * 0.95f;
        setM(vary(dark, 1.0f), M_METAL, 0.68f, 0.6f);
        m.box(vec3{3.06f, 0.46f, z}, vec3{0.09f, 0.06f, 0.10f});
        for (int k = -1; k <= 1; k += 2) {
            m.box(vec3{3.17f, 0.44f, z + k * 0.055f}, vec3{0.06f, 0.075f, 0.018f});
        }
        setM(cSteel, M_METAL, 0.5f, 0.9f);
        m.cyl(vec3{3.16f, 0.385f, z - 0.09f}, vec3{3.16f, 0.385f, z + 0.09f}, 0.028f, 0.028f, 6, true);
        setM(vary(cRust, 0.95f), M_METAL, 0.8f, 0.5f);
        std::vector<vec3> lp;
        for (int i = 0; i <= 8; ++i) {
            const float a = i * (TAU / 8.0f);
            lp.push_back(vec3{3.145f + std::cos(a) * 0.055f, 0.305f + std::sin(a) * 0.075f, z});
        }
        m.tube(lp, 0.02f, 6);

        setM(vary(dark, 1.0f), M_METAL, 0.68f, 0.6f);
        m.box(vec3{-3.40f, 0.86f, z}, vec3{0.10f, 0.12f, 0.10f});
        for (int k = -1; k <= 1; k += 2) {
            m.box(vec3{-3.46f, 0.68f, z + k * 0.055f}, vec3{0.04f, 0.075f, 0.018f});
        }
        setM(cSteel, M_METAL, 0.5f, 0.9f);
        m.cyl(vec3{-3.45f, 0.635f, z - 0.09f}, vec3{-3.45f, 0.635f, z + 0.09f}, 0.028f, 0.028f, 6, true);
        setM(vary(cRust, 0.95f), M_METAL, 0.8f, 0.5f);
        std::vector<vec3> lq;
        for (int i = 0; i <= 8; ++i) {
            const float a = i * (TAU / 8.0f);
            lq.push_back(vec3{-3.42f + std::cos(a) * 0.055f, 0.55f + std::sin(a) * 0.070f, z});
        }
        m.tube(lq, 0.02f, 6);
    }

    /* ---------------- STEEL CABLE ---------------- */
    {
        std::vector<vec3> cp;
        cp.push_back(vec3{1.98f, 1.681f, 1.40f});
        cp.push_back(vec3{1.90f, 1.652f, 1.408f});
        for (int i = 0; i <= 14; ++i) {
            const float t = i / 14.0f;
            const float x = mixf(1.78f, -2.90f, t);
            const float y = 1.648f + 0.008f * std::sin(t * 9.0f);
            const float z = 1.40f + 0.015f * std::sin(t * 13.0f + 0.4f);
            cp.push_back(vec3{x, y, z});
        }
        cp.push_back(vec3{-2.96f, 1.652f, 1.412f});
        cp.push_back(vec3{-3.01f, 1.681f, 1.40f});
        setM(0x5A5B55u, M_METAL, 0.55f, 0.85f);
        m.tube(cp, 0.023f, 6);
        for (int e = 0; e < 2; ++e) {
            const float ex = (e == 0) ? 2.02f : -3.05f;
            std::vector<vec3> ey;
            for (int i = 0; i <= 8; ++i) {
                const float a = i * (TAU / 8.0f);
                ey.push_back(vec3{ex + std::cos(a) * 0.04f, 1.681f + std::sin(a) * 0.04f, 1.40f});
            }
            m.tube(ey, 0.02f, 6);
            setM(vary(dark, 1.1f), M_METAL, 0.6f, 0.6f);
            m.box(vec3{ex, 1.645f, 1.40f}, vec3{0.05f, 0.025f, 0.06f});
            setM(0x5A5B55u, M_METAL, 0.55f, 0.85f);
        }
        setM(vary(dark, 1.1f), M_METAL, 0.65f, 0.55f);
        for (int i = 0; i < 4; ++i) {
            const float x = 1.30f - i * 1.12f;
            m.box(vec3{x, 1.645f, 1.40f}, vec3{0.04f, 0.03f, 0.055f});
        }
    }

    /* ---------------- TOOLS ---------------- */
    {
        setM(cWood, M_WOOD, 0.82f, 0.02f);
        at(vec3{-1.41f, 1.649f, -1.33f});
        m.cyl(vec3{-0.53f, 0.f, 0.f}, vec3{0.53f, 0.f, 0.f}, 0.024f, 0.022f, 6, true);
        setM(cSteel, M_METAL, 0.6f, 0.85f);
        at(vec3{-1.80f, 1.634f, -1.33f});
        m.box(vec3{0.f, 0.f, 0.f}, vec3{0.14f, 0.014f, 0.095f});
        setM(cWood, M_WOOD, 0.82f, 0.02f);
        at(vec3{-1.94f, 1.649f, -1.33f});
        m.cyl(vec3{0.f, 0.f, -0.09f}, vec3{0.f, 0.f, 0.09f}, 0.02f, 0.02f, 6, true);

        setM(vary(cRust, 0.9f), M_METAL, 0.7f, 0.7f);
        at(vec3{-0.10f, 1.642f, -1.42f});
        m.cyl(vec3{-0.55f, 0.f, 0.f}, vec3{0.55f, 0.f, 0.f}, 0.019f, 0.019f, 6, true);
        m.cyl(vec3{0.55f, 0.f, 0.f}, vec3{0.68f, 0.f, 0.04f}, 0.019f, 0.014f, 6, true);

        setM(cWood, M_WOOD, 0.82f, 0.02f);
        at(vec3{-2.45f, 1.649f, -1.30f});
        m.cyl(vec3{-0.34f, 0.f, 0.f}, vec3{0.34f, 0.f, 0.f}, 0.024f, 0.022f, 6, true);
        setM(cSteel, M_METAL, 0.58f, 0.9f);
        at(vec3{-2.72f, 1.663f, -1.30f});
        m.box(vec3{0.f, 0.f, 0.f}, vec3{0.055f, 0.045f, 0.10f});

        setM(vary(dark, 1.1f), M_METAL, 0.68f, 0.55f);
        const float cxs[4] = { -1.80f, -1.05f, -0.55f, -2.20f };
        for (int i = 0; i < 4; ++i) {
            at(vec3{cxs[i], 1.645f, -1.36f});
            m.box(vec3{0.f, 0.f, 0.f}, vec3{0.035f, 0.032f, 0.11f});
        }
    }

    /* ---------------- DIRT ---------------- */
    {
        for (int s = -1; s <= 1; s += 2) {
            const float xs[4] = { -2.55f, -1.15f, 0.35f, 1.95f };
            for (int i = 0; i < 4; ++i) {
                const float x = xs[i] + r.r(-0.15f, 0.15f);
                const float y = 0.555f + r.r(-0.015f, 0.03f);
                setM(vary(cDirt, r.r(0.78f, 1.18f)), M_STONE, 1.0f, 0.0f);
                at(vec3{x, y, s * 1.70f});
                m.ball(vec3{0.f, 0.f, 0.f}, vec3{r.r(0.10f, 0.19f), r.r(0.045f, 0.07f), r.r(0.035f, 0.045f)}, 6, 3);
            }
            const float xs2[3] = { -1.73f, 0.0f, 1.73f };
            for (int i = 0; i < 3; ++i) {
                const float x = xs2[i] + r.r(-0.12f, 0.12f);
                const float y = 0.445f + r.r(-0.01f, 0.04f);
                setM(vary(cDirt, r.r(0.75f, 1.1f)), M_STONE, 1.0f, 0.0f);
                at(vec3{x, y, s * 1.19f});
                m.ball(vec3{0.f, 0.f, 0.f}, vec3{r.r(0.10f, 0.17f), r.r(0.05f, 0.08f), r.r(0.045f, 0.07f)}, 6, 3);
            }
            setM(vary(cDirt, 0.95f), M_STONE, 1.0f, 0.0f);
            at(vec3{2.62f, 0.31f, s * 1.48f});
            m.ball(vec3{0.f, 0.f, 0.f}, vec3{0.18f, 0.10f, 0.10f}, 6, 3);
            at(vec3{-2.85f, 0.27f, s * 1.48f});
            m.ball(vec3{0.f, 0.f, 0.f}, vec3{0.16f, 0.09f, 0.10f}, 6, 3);
        }
        setM(vary(cDirt, 0.95f), M_STONE, 1.0f, 0.0f);
        at(vec3{3.04f, 0.455f, 0.f});
        m.ball(vec3{0.f, 0.f, 0.f}, vec3{0.18f, 0.06f, 0.28f}, 6, 3);
        at(vec3{-3.30f, 0.47f, 0.30f});
        m.ball(vec3{0.f, 0.f, 0.f}, vec3{0.16f, 0.07f, 0.34f}, 6, 3);
    }

    /* ---------------- RIVETS / BOLTS ---------------- */
    setM(cSteel, M_METAL, 0.55f, 0.85f);
    for (int s = -1; s <= 1; s += 2) {
        for (int i = 0; i < 9; ++i) {
            const float x = -2.16f + i * 0.52f;
            m.box(vec3{x, 1.55f, s * 1.603f}, vec3{0.024f, 0.022f, 0.012f});
        }
        for (int i = 0; i < 3; ++i) {
            const float x = -3.44f + i * 0.11f;
            m.box(vec3{x, 1.55f, s * 1.585f}, vec3{0.024f, 0.024f, 0.012f});
        }
    }

    m.X = X0;
    m.st = st0;
}
static void dsTankTurret(MB &m, unsigned paint, unsigned dark)
{
  if (NightMesh::append<grid_placed_dsTankTurret>(m, 123u, paint, dark)) return;
    const mat4 X0 = m.X;
    Rng r(123);

    auto ch = [](unsigned c, int s) -> float { return (float)((c >> (s * 8)) & 255u); };
    auto mkC = [](float R, float G, float B) -> unsigned {
        unsigned rr = (unsigned)clampf(R, 0.f, 255.f);
        unsigned gg = (unsigned)clampf(G, 0.f, 255.f);
        unsigned bb = (unsigned)clampf(B, 0.f, 255.f);
        return (rr << 16) | (gg << 8) | bb;
    };
    auto shade = [&](unsigned c, float f) -> unsigned {
        return mkC(ch(c, 2) * f, ch(c, 1) * f, ch(c, 0) * f);
    };
    auto mixc = [&](unsigned a, unsigned b, float t) -> unsigned {
        return mkC(lerp(ch(a, 2), ch(b, 2), t), lerp(ch(a, 1), ch(b, 1), t), lerp(ch(a, 0), ch(b, 0), t));
    };

    const unsigned cMain = paint;
    const unsigned cMainD = shade(paint, 0.70f);
    const unsigned cMainW = shade(paint, 0.86f);
    const unsigned cSteel = 0x35383C;
    const unsigned cFerro = 0x23262A;
    const unsigned cCloth = 0x4E5238;
    const unsigned cClothD = 0x3B3F2B;
    const unsigned cNet = 0x5A5E42;
    const unsigned cGlass = 0x0B131B;
    const unsigned cRub = 0x18191B;
    const unsigned cFrame = mixc(shade(paint, 0.6f), 0x3A4032, 0.5f);

    auto V = [](float x, float y, float z) -> vec3 { return vec3{ x, y, z }; };
    auto quad2 = [&](vec3 a, vec3 b, vec3 c, vec3 d) { m.quad(a, b, c, d); m.quad(d, c, b, a); };
    auto slab = [&](vec3 a, vec3 b, vec3 c, vec3 d, float th) {
        vec3 n = norm(cross(b - a, c - a));
        vec3 o = n * th;
        vec3 a2 = a - o, b2 = b - o, c2 = c - o, d2 = d - o;
        m.quad(a, b, c, d);
        m.quad(d2, c2, b2, a2);
        m.quad(a2, b2, b, a);
        m.quad(b2, c2, c, b);
        m.quad(c2, d2, d, c);
        m.quad(d2, a2, a, d);
    };
    auto bolt = [&](vec3 p, vec3 dir, float rad, float h) {
        vec3 d = norm(dir);
        m.cyl(p, p + d * h, rad, rad * 0.9f, 6, true);
    };
    auto eye = [&](vec3 base, vec3 along, vec3 up, float w, float h, float rad) {
        std::vector<vec3> pts;
        for(int i = 0; i <= 6; i++){
            float a = PI * (float)i / 6.0f;
            pts.push_back(base + along * (cosf(a) * w) + up * (sinf(a) * h));
        }
        m.tube(pts, rad, 6);
    };
    auto weld = [&](std::vector<vec3> pts, float rad) {
        m.st = S(cMainW, M_CARPAINT, 0.74f, 0.0f, 0.35f);
        for(size_t i = 0; i < pts.size(); i++){
            pts[i].x += r.r(-0.003f, 0.003f);
            pts[i].y += r.r(-0.0015f, 0.0015f);
            pts[i].z += r.r(-0.003f, 0.003f);
        }
        m.tube(pts, rad, 5);
    };

    const float ys[4] = { 0.05f, 0.42f, 0.66f, 0.82f };
    const float P[4][13][2] = {
        { {-1.54f,0.00f},{-1.53f,0.42f},{-1.47f,0.80f},{-1.33f,1.10f},{-1.08f,1.30f},{-0.62f,1.39f},{ 0.10f,1.40f},{ 0.66f,1.38f},{ 0.96f,1.24f},{ 1.28f,1.04f},{ 1.70f,0.60f},{ 1.52f,0.46f},{ 1.40f,0.00f} },
        { {-1.52f,0.00f},{-1.51f,0.40f},{-1.45f,0.78f},{-1.31f,1.08f},{-1.06f,1.28f},{-0.60f,1.37f},{ 0.10f,1.39f},{ 0.64f,1.36f},{ 0.92f,1.22f},{ 1.20f,1.02f},{ 1.46f,0.64f},{ 1.38f,0.47f},{ 1.28f,0.00f} },
        { {-1.46f,0.00f},{-1.45f,0.37f},{-1.40f,0.72f},{-1.27f,1.00f},{-1.02f,1.19f},{-0.58f,1.28f},{ 0.08f,1.30f},{ 0.60f,1.27f},{ 0.85f,1.13f},{ 1.08f,0.94f},{ 1.24f,0.62f},{ 1.19f,0.48f},{ 1.13f,0.00f} },
        { {-1.38f,0.00f},{-1.37f,0.34f},{-1.33f,0.65f},{-1.21f,0.90f},{-0.98f,1.06f},{-0.56f,1.15f},{ 0.05f,1.17f},{ 0.54f,1.14f},{ 0.78f,1.01f},{ 0.98f,0.83f},{ 1.07f,0.58f},{ 1.05f,0.46f},{ 1.01f,0.00f} }
    };

    std::vector<vec3> ring[4];
    for(int l = 0; l < 4; l++){
        ring[l].reserve(24);
        for(int i = 0; i < 13; i++) ring[l].push_back(V(P[l][i][0], ys[l], P[l][i][1]));
        for(int i = 11; i >= 1; i--) ring[l].push_back(V(P[l][i][0], ys[l], -P[l][i][1]));
    }

    m.st = S(cMain, M_CARPAINT, 0.58f, 0.0f, 0.22f);
    for(int l = 0; l < 3; l++)
        for(int i = 0; i < 24; i++){
            int j = (i + 1) % 24;
            m.quad(ring[l][i], ring[l][j], ring[l + 1][j], ring[l + 1][i]);
        }
    for(int i = 0; i < 24; i += 2)
        m.quad(V(0, ys[3], 0), ring[3][i], ring[3][(i + 1) % 24], ring[3][(i + 2) % 24]);

    m.st = S(shade(dark, 0.8f), M_METAL, 0.7f, 0.0f, 0.5f);
    for(int i = 0; i < 24; i += 2)
        m.quad(V(0, ys[0], 0), ring[0][(i + 2) % 24], ring[0][(i + 1) % 24], ring[0][i]);

    m.st = S(shade(dark, 0.9f), M_METAL, 0.62f, 0.0f, 0.75f);
    m.cyl(V(0, 0.0f, 0), V(0, 0.11f, 0), 1.05f, 1.05f, 30, true);

    {
        std::vector<vec3> p;
        for(int i = 1; i <= 23; i++) p.push_back(V(ring[3][i].x * 1.006f, 0.826f, ring[3][i].z * 1.006f));
        weld(p, 0.013f);
    }
    {
        std::vector<vec3> p;
        for(int i = 7; i <= 17; i++) p.push_back(V(ring[1][i].x * 1.008f, 0.425f, ring[1][i].z * 1.008f));
        weld(p, 0.012f);
    }
    for(int sgn = -1; sgn <= 1; sgn += 2){
        std::vector<vec3> p, q;
        for(int l = 0; l < 4; l++){
            p.push_back(V(P[l][10][0] + 0.006f, ys[l], sgn * (P[l][10][1] + 0.008f)));
            q.push_back(V(P[l][11][0] + 0.004f, ys[l], sgn * (P[l][11][1] + 0.006f)));
        }
        weld(p, 0.012f);
        weld(q, 0.011f);
    }
    {
        std::vector<vec3> p;
        for(int l = 0; l < 4; l++) p.push_back(V(P[l][0][0] - 0.006f, ys[l], 0.0f));
        weld(p, 0.012f);
    }

    m.st = S(cMain, M_CARPAINT, 0.55f, 0.0f, 0.25f);
    m.roundBox(V(1.34f, 0.42f, 0), V(0.10f, 0.27f, 0.44f), 0.028f);
    m.st = S(shade(cFerro, 0.6f), M_METAL, 0.75f, 0.0f, 0.55f);
    m.cyl(V(1.355f, 0.42f, 0), V(1.445f, 0.42f, 0), 0.18f, 0.18f, 18, true);
    m.st = S(cClothD, M_CLOTH, 0.95f, 0.0f, 0.0f);
    m.cyl(V(1.445f, 0.42f, 0), V(1.495f, 0.42f, 0), 0.235f, 0.170f, 20, false);
    m.st = S(shade(cMainD, 0.85f), M_METAL, 0.62f, 0.0f, 0.5f);
    m.cyl(V(1.44f, 0.42f, 0), V(1.47f, 0.42f, 0), 0.252f, 0.248f, 20, false);
    {
        float by[4] = { 0.62f, 0.62f, 0.22f, 0.22f };
        float bz[4] = { 0.35f, -0.35f, 0.35f, -0.35f };
        m.st = S(shade(cMainD, 0.8f), M_METAL, 0.55f, 0.0f, 0.6f);
        for(int i = 0; i < 4; i++)
            bolt(V(1.437f, by[i] + r.r(-0.004f, 0.004f), bz[i] + r.r(-0.004f, 0.004f)), V(1, 0, 0), 0.019f, 0.02f);
    }
    m.st = S(cSteel, M_METAL, 0.5f, 0.0f, 0.8f);
    m.cyl(V(1.42f, 0.52f, 0.37f), V(1.462f, 0.52f, 0.37f), 0.036f, 0.032f, 10, true);
    m.st = S(cFerro, M_METAL, 0.8f, 0.0f, 0.4f);
    m.cyl(V(1.45f, 0.52f, 0.37f), V(1.468f, 0.52f, 0.37f), 0.02f, 0.02f, 8, true);
    m.st = S(cGlass, M_PLAIN, 0.08f, 0.0f, 0.4f);
    m.box(V(1.447f, 0.52f, -0.37f), V(0.006f, 0.045f, 0.075f));

    const float cx = -0.35f, cz = 0.42f;
    m.st = S(cMainD, M_CARPAINT, 0.62f, 0.0f, 0.25f);
    m.cyl(V(cx, 0.79f, cz), V(cx, 0.862f, cz), 0.385f, 0.375f, 26, true);
    m.st = S(cMain, M_CARPAINT, 0.55f, 0.0f, 0.22f);
    m.cyl(V(cx, 0.855f, cz), V(cx, 0.995f, cz), 0.34f, 0.33f, 24, true);
    m.st = S(shade(cMain, 0.92f), M_CARPAINT, 0.56f, 0.0f, 0.25f);
    m.cyl(V(cx, 0.995f, cz), V(cx, 1.032f, cz), 0.26f, 0.255f, 22, true);
    m.st = S(cSteel, M_METAL, 0.55f, 0.0f, 0.8f);
    m.box(V(cx - 0.285f, 1.015f, cz), V(0.045f, 0.032f, 0.085f));
    m.cyl(V(cx - 0.285f, 1.032f, cz - 0.10f), V(cx - 0.285f, 1.032f, cz + 0.10f), 0.021f, 0.021f, 8, true);
    m.box(V(cx + 0.245f, 1.022f, cz), V(0.025f, 0.026f, 0.05f));
    m.st = S(shade(cMainD, 0.85f), M_METAL, 0.5f, 0.0f, 0.7f);
    eye(V(cx + 0.06f, 1.028f, cz), V(1, 0, 0), V(0, 1, 0), 0.06f, 0.055f, 0.013f);

    for(int k = 0; k < 8; k++){
        float a = (float)k * TAU / 8.0f + PI / 8.0f;
        vec3 rd = V(cosf(a), 0, sinf(a));
        vec3 td = V(rd.z, 0, -rd.x);
        float R = 0.392f, hw = 0.095f, y0 = 0.898f, y1 = 0.978f;
        vec3 a0 = V(cx + rd.x * R - td.x * hw, y0, cz + rd.z * R - td.z * hw);
        vec3 b0 = V(cx + rd.x * R + td.x * hw, y0, cz + rd.z * R + td.z * hw);
        vec3 c0 = V(cx + rd.x * R + td.x * hw, y1, cz + rd.z * R + td.z * hw);
        vec3 d0 = V(cx + rd.x * R - td.x * hw, y1, cz + rd.z * R - td.z * hw);
        m.st = S(shade(cMainD, 0.95f), M_CARPAINT, 0.6f, 0.0f, 0.3f);
        slab(a0, b0, c0, d0, 0.06f);
        m.st = S(cGlass, M_PLAIN, 0.08f, 0.0f, 0.35f);
        float Rh = R + 0.002f, gw = 0.072f, gy0 = 0.918f, gy1 = 0.958f;
        vec3 g0 = V(cx + rd.x * Rh - td.x * gw, gy0, cz + rd.z * Rh - td.z * gw);
        vec3 g1 = V(cx + rd.x * Rh + td.x * gw, gy0, cz + rd.z * Rh + td.z * gw);
        vec3 g2 = V(cx + rd.x * Rh + td.x * gw, gy1, cz + rd.z * Rh + td.z * gw);
        vec3 g3 = V(cx + rd.x * Rh - td.x * gw, gy1, cz + rd.z * Rh - td.z * gw);
        m.quad(g0, g1, g2, g3);
    }
    m.st = S(shade(cMainD, 0.8f), M_METAL, 0.6f, 0.0f, 0.55f);
    for(int k = 0; k < 12; k++){
        float a = (float)k * TAU / 12.0f;
        float bx = cx + cosf(a) * 0.357f, bz = cz + sinf(a) * 0.357f;
        m.cyl(V(bx, 0.860f, bz), V(bx, 0.878f, bz), 0.014f, 0.012f, 6, true);
    }
    {
        std::vector<vec3> p;
        for(int k = 0; k <= 14; k++){
            float a = (float)k * TAU / 14.0f;
            p.push_back(V(cx + cosf(a) * 0.384f, 0.846f, cz + sinf(a) * 0.384f));
        }
        weld(p, 0.011f);
    }

    const float hx = 0.15f, hz = -0.52f;
    m.st = S(cMainD, M_CARPAINT, 0.62f, 0.0f, 0.25f);
    m.cyl(V(hx, 0.815f, hz), V(hx, 0.846f, hz), 0.315f, 0.305f, 22, true);
    m.st = S(shade(cMain, 0.95f), M_CARPAINT, 0.56f, 0.0f, 0.25f);
    m.cyl(V(hx, 0.842f, hz), V(hx, 0.878f, hz), 0.285f, 0.280f, 22, true);
    m.st = S(cSteel, M_METAL, 0.55f, 0.0f, 0.8f);
    m.box(V(hx - 0.30f, 0.858f, hz), V(0.042f, 0.03f, 0.075f));
    m.cyl(V(hx - 0.30f, 0.875f, hz - 0.09f), V(hx - 0.30f, 0.875f, hz + 0.09f), 0.019f, 0.019f, 8, true);
    m.st = S(shade(cMainD, 0.85f), M_METAL, 0.5f, 0.0f, 0.7f);
    eye(V(hx + 0.04f, 0.874f, hz), V(1, 0, 0), V(0, 1, 0), 0.062f, 0.055f, 0.013f);
    m.st = S(cSteel, M_METAL, 0.6f, 0.0f, 0.8f);
    for(int k = 0; k < 6; k++){
        float a = (float)k * TAU / 6.0f + 0.3f;
        float bx = hx + cosf(a) * 0.235f, bz = hz + sinf(a) * 0.235f;
        m.cyl(V(bx, 0.876f, bz), V(bx, 0.89f, bz), 0.013f, 0.011f, 6, true);
    }
    m.st = S(cMainD, M_CARPAINT, 0.6f, 0.0f, 0.3f);
    m.box(V(0.56f, 0.855f, -0.55f), V(0.055f, 0.045f, 0.10f));
    m.st = S(cGlass, M_PLAIN, 0.08f, 0.0f, 0.35f);
    m.box(V(0.618f, 0.862f, -0.55f), V(0.006f, 0.028f, 0.078f));

    m.st = S(cMain, M_CARPAINT, 0.52f, 0.0f, 0.28f);
    m.roundBox(V(0.74f, 0.895f, 0.46f), V(0.19f, 0.085f, 0.13f), 0.02f);
    m.box(V(0.945f, 0.977f, 0.46f), V(0.05f, 0.014f, 0.135f));
    m.box(V(0.925f, 0.90f, 0.598f), V(0.022f, 0.06f, 0.015f));
    m.box(V(0.925f, 0.90f, 0.322f), V(0.022f, 0.06f, 0.015f));
    m.st = S(cGlass, M_PLAIN, 0.06f, 0.0f, 0.45f);
    m.box(V(0.932f, 0.90f, 0.46f), V(0.007f, 0.05f, 0.092f));
    m.st = S(shade(cMainD, 0.8f), M_METAL, 0.6f, 0.0f, 0.55f);
    for(int i = 0; i < 4; i++){
        float bx = (i & 1) ? 0.88f : 0.60f;
        float bz = (i & 2) ? 0.545f : 0.375f;
        m.cyl(V(bx, 0.978f, bz), V(bx, 0.992f, bz), 0.015f, 0.013f, 6, true);
    }

    const float vx = -0.88f, vz = -0.55f;
    m.st = S(cMainD, M_CARPAINT, 0.62f, 0.0f, 0.25f);
    m.cyl(V(vx, 0.815f, vz), V(vx, 0.848f, vz), 0.125f, 0.115f, 16, true);
    m.st = S(shade(cMain, 0.95f), M_CARPAINT, 0.55f, 0.0f, 0.25f);
    m.ball(V(vx, 0.845f, vz), V(0.10f, 0.062f, 0.10f), 10, 6);
    m.st = S(shade(cMainD, 0.8f), M_METAL, 0.6f, 0.0f, 0.5f);
    m.cyl(V(vx, 0.900f, vz), V(vx, 0.922f, vz), 0.045f, 0.038f, 10, true);

    auto antenna = [&](vec3 base, float bend) {
        m.st = S(cMainD, M_CARPAINT, 0.62f, 0.0f, 0.3f);
        m.cyl(base, base + V(0, 0.06f, 0), 0.052f, 0.040f, 12, true);
        m.st = S(cSteel, M_METAL, 0.5f, 0.0f, 0.8f);
        m.cyl(base + V(0, 0.055f, 0), base + V(0, 0.075f, 0), 0.042f, 0.042f, 12, true);
        std::vector<vec3> spring;
        for(int i = 0; i <= 9; i++){
            float t = (float)i / 9.0f;
            float a = t * TAU * 1.25f;
            spring.push_back(base + V(cosf(a) * 0.024f, 0.075f + t * 0.085f, sinf(a) * 0.024f));
        }
        m.tube(spring, 0.0095f, 5);
        vec3 p0 = base + V(0, 0.16f, 0);
        vec3 p1 = p0 + V(-0.015f + bend * 0.06f, 0.30f, bend * 0.10f);
        vec3 p2 = p1 + V(-0.03f + bend * 0.06f, 0.34f, bend * 0.10f);
        vec3 p3 = p2 + V(-0.05f + bend * 0.06f, 0.36f, bend * 0.12f);
        m.st = S(0x1E2022, M_RUBBER, 0.75f, 0.0f, 0.2f);
        m.cyl(p0, p1, 0.013f, 0.009f, 6, true);
        m.cyl(p1, p2, 0.009f, 0.0065f, 6, true);
        m.cyl(p2, p3, 0.0065f, 0.004f, 6, true);
        m.st = S(cSteel, M_METAL, 0.5f, 0.0f, 0.8f);
        m.ball(p3, V(0.009f, 0.009f, 0.009f), 6, 4);
    };
    antenna(V(-1.10f, 0.818f, 0.72f), 0.25f);
    antenna(V(-1.10f, 0.818f, -0.72f), -0.18f);

    m.st = S(shade(cMainD, 0.9f), M_METAL, 0.55f, 0.0f, 0.6f);
    eye(V(-0.95f, 0.812f, 0.92f), V(1, 0, 0), V(0, 1, 0), 0.048f, 0.075f, 0.014f);
    eye(V(-0.95f, 0.812f, -0.92f), V(1, 0, 0), V(0, 1, 0), 0.048f, 0.075f, 0.014f);
    eye(V(0.28f, 0.812f, 0.95f), V(1, 0, 0), V(0, 1, 0), 0.048f, 0.075f, 0.014f);
    eye(V(0.28f, 0.812f, -0.95f), V(1, 0, 0), V(0, 1, 0), 0.048f, 0.075f, 0.014f);
    eye(V(-1.28f, 0.812f, 0.28f), V(1, 0, 0), V(0, 1, 0), 0.045f, 0.070f, 0.013f);
    eye(V(-1.28f, 0.812f, -0.28f), V(1, 0, 0), V(0, 1, 0), 0.045f, 0.070f, 0.013f);

    for(int s = -1; s <= 1; s += 2){
        vec3 al = norm(V(1, 0, s * 0.204f));
        eye(V(-0.85f, 0.725f, s * 1.182f), al, V(0, 1, 0), 0.058f, 0.058f, 0.013f);
    }

    m.st = S(shade(cMain, 0.93f), M_CARPAINT, 0.6f, 0.0f, 0.25f);
    {
        vec3 A = V(-0.4525f, 0.458f, 1.388f);
        vec3 B = V(-0.0525f, 0.458f, 1.3945f);
        vec3 C = V(-0.0675f, 0.638f, 1.327f);
        vec3 D = V(-0.4675f, 0.638f, 1.3156f);
        slab(A, B, C, D, 0.022f);
        vec3 n = norm(cross(B - A, C - A));
        vec3 bp[4] = { V(-0.39f, 0.483f, 1.376f), V(-0.12f, 0.483f, 1.384f), V(-0.12f, 0.613f, 1.335f), V(-0.39f, 0.613f, 1.327f) };
        m.st = S(shade(cMainD, 0.8f), M_METAL, 0.55f, 0.0f, 0.6f);
        for(int i = 0; i < 4; i++) bolt(bp[i] - n * 0.005f, n, 0.017f, 0.022f);
    }
    m.st = S(shade(cMain, 0.93f), M_CARPAINT, 0.6f, 0.0f, 0.25f);
    {
        vec3 Am = V(-0.4525f, 0.458f, -1.388f);
        vec3 Bm = V(-0.0525f, 0.458f, -1.3945f);
        vec3 Cm = V(-0.0675f, 0.638f, -1.327f);
        vec3 Dm = V(-0.4675f, 0.638f, -1.3156f);
        slab(Bm, Am, Dm, Cm, 0.022f);
        vec3 n = norm(cross(Am - Bm, Dm - Bm));
        vec3 bp[4] = { V(-0.39f, 0.483f, -1.376f), V(-0.12f, 0.483f, -1.384f), V(-0.12f, 0.613f, -1.335f), V(-0.39f, 0.613f, -1.327f) };
        m.st = S(shade(cMainD, 0.8f), M_METAL, 0.55f, 0.0f, 0.6f);
        for(int i = 0; i < 4; i++) bolt(bp[i] - n * 0.005f, n, 0.017f, 0.022f);
    }

    auto smoke = [&](vec3 p, vec3 dir) {
        vec3 d = norm(dir);
        vec3 q = p + d * 0.255f;
        m.st = S(cMainD, M_CARPAINT, 0.5f, 0.0f, 0.35f);
        m.cyl(p - d * 0.055f, q, 0.050f, 0.050f, 10, true);
        m.st = S(shade(dark, 0.7f), M_METAL, 0.6f, 0.0f, 0.6f);
        m.cyl(q, q + d * 0.032f, 0.055f, 0.055f, 10, true);
        m.st = S(shade(cMainD, 0.85f), M_METAL, 0.55f, 0.0f, 0.55f);
        m.cyl(p - d * 0.05f, p + d * 0.015f, 0.062f, 0.058f, 10, true);
    };
    {
        vec3 basesA[3] = { V(0.40f, 0.60f, 1.297f), V(0.56f, 0.60f, 1.289f), V(0.72f, 0.60f, 1.226f) };
        vec3 basesB[3] = { V(0.34f, 0.72f, 1.228f), V(0.50f, 0.72f, 1.218f), V(0.66f, 0.72f, 1.168f) };
        for(int s = -1; s <= 1; s += 2){
            vec3 d = V(0.82f, 0.47f, s * 0.18f);
            for(int i = 0; i < 3; i++){
                smoke(V(basesA[i].x, basesA[i].y, s * basesA[i].z), d);
                smoke(V(basesB[i].x, basesB[i].y, s * basesB[i].z), d);
            }
        }
    }

    const int NU = 11;
    const float U[11][2] = {
        {-1.40f, 0.95f}, {-1.62f, 1.02f}, {-1.86f, 1.00f}, {-2.02f, 0.80f}, {-2.06f, 0.45f}, {-2.07f, 0.00f},
        {-2.06f,-0.45f}, {-2.02f,-0.80f}, {-1.86f,-1.00f}, {-1.62f,-1.02f}, {-1.40f,-0.95f}
    };
    {
        std::vector<vec3> top, bot;
        for(int i = 0; i < NU; i++){
            top.push_back(V(U[i][0], 0.80f, U[i][1]));
            bot.push_back(V(U[i][0], 0.26f, U[i][1]));
        }
        m.st = S(cFrame, M_METAL, 0.62f, 0.0f, 0.55f);
        m.tube(top, 0.024f, 6);
        m.tube(bot, 0.024f, 6);
        for(int i = 1; i < NU - 1; i++)
            m.cyl(V(U[i][0], 0.26f, U[i][1]), V(U[i][0], 0.80f, U[i][1]), 0.017f, 0.017f, 6, true);
        for(int s = -1; s <= 1; s += 2){
            m.cyl(V(-1.33f, 0.80f, s * 0.58f), V(-1.62f, 0.80f, s * 0.98f), 0.023f, 0.023f, 6, true);
            m.cyl(V(-1.44f, 0.30f, s * 0.76f), V(-1.64f, 0.26f, s * 1.01f), 0.021f, 0.021f, 6, true);
        }
        m.st = S(shade(cFrame, 0.55f), M_METAL, 0.78f, 0.0f, 0.35f);
        quad2(V(-1.44f, 0.245f, 0.94f), V(-2.03f, 0.245f, 0.94f), V(-2.03f, 0.245f, -0.94f), V(-1.44f, 0.245f, -0.94f));
    }
    m.st = S(cCloth, M_CLOTH, 0.96f, 0.0f, 0.0f);
    m.roundBox(V(-1.74f, 0.40f, 0.66f), V(0.27f, 0.14f, 0.28f), 0.055f);
    m.roundBox(V(-1.78f, 0.38f, -0.20f), V(0.22f, 0.12f, 0.24f), 0.05f);
    m.st = S(cClothD, M_CLOTH, 0.96f, 0.0f, 0.0f);
    m.roundBox(V(-1.76f, 0.38f, -0.70f), V(0.24f, 0.12f, 0.19f), 0.05f);
    m.st = S(0x2A2B20, M_CLOTH, 0.9f, 0.0f, 0.0f);
    m.box(V(-1.88f, 0.545f, 0.66f), V(0.024f, 0.012f, 0.285f));
    m.box(V(-1.60f, 0.545f, 0.66f), V(0.024f, 0.012f, 0.285f));
    m.box(V(-1.78f, 0.504f, -0.20f), V(0.024f, 0.012f, 0.245f));
    m.st = S(cMainD, M_CARPAINT, 0.68f, 0.0f, 0.3f);
    m.box(V(-1.66f, 0.36f, 0.22f), V(0.14f, 0.10f, 0.13f));
    m.st = S(cFrame, M_METAL, 0.6f, 0.0f, 0.5f);
    m.box(V(-1.66f, 0.465f, 0.22f), V(0.145f, 0.012f, 0.135f));
    m.st = S(cNet, M_CLOTH, 1.0f, 0.0f, 0.0f);
    m.cyl(V(-1.80f, 0.625f, -0.72f), V(-1.80f, 0.625f, 0.52f), 0.125f, 0.115f, 12, true);
    m.cyl(V(-1.80f, 0.628f, -0.70f), V(-1.80f, 0.625f, -0.35f), 0.132f, 0.130f, 12, true);
    m.cyl(V(-1.79f, 0.626f, 0.05f), V(-1.81f, 0.624f, 0.42f), 0.131f, 0.126f, 12, true);
    m.st = S(0x2B2C21, M_CLOTH, 0.9f, 0.0f, 0.0f);
    m.cyl(V(-1.80f, 0.625f, -0.575f), V(-1.80f, 0.625f, -0.525f), 0.134f, 0.134f, 12, true);
    m.cyl(V(-1.80f, 0.625f, -0.075f), V(-1.80f, 0.625f, -0.025f), 0.134f, 0.134f, 12, true);
    m.cyl(V(-1.80f, 0.625f, 0.325f), V(-1.80f, 0.625f, 0.375f), 0.134f, 0.134f, 12, true);

    m.st = S(shade(dark, 0.85f), M_METAL, 0.62f, 0.0f, 0.7f);
    m.box(V(-0.55f, 0.832f, 0.88f), V(0.08f, 0.014f, 0.08f));
    m.cyl(V(-0.55f, 0.84f, 0.88f), V(-0.55f, 1.085f, 0.88f), 0.034f, 0.028f, 10, true);
    m.box(V(-0.55f, 1.10f, 0.835f), V(0.036f, 0.045f, 0.012f));
    m.box(V(-0.55f, 1.10f, 0.925f), V(0.036f, 0.045f, 0.012f));
    m.cyl(V(-0.55f, 1.122f, 0.82f), V(-0.55f, 1.122f, 0.94f), 0.014f, 0.014f, 8, true);
    m.st = S(cSteel, M_METAL, 0.5f, 0.0f, 0.8f);
    m.box(V(-0.48f, 1.13f, 0.88f), V(0.33f, 0.048f, 0.036f));
    m.box(V(-0.44f, 1.182f, 0.88f), V(0.22f, 0.012f, 0.032f));
    m.box(V(-0.875f, 1.125f, 0.88f), V(0.075f, 0.042f, 0.024f));
    m.box(V(-0.775f, 1.062f, 0.88f), V(0.022f, 0.045f, 0.02f));
    m.cyl(V(-0.15f, 1.13f, 0.88f), V(0.44f, 1.13f, 0.88f), 0.021f, 0.017f, 10, true);
    m.cyl(V(0.44f, 1.13f, 0.88f), V(0.51f, 1.13f, 0.88f), 0.028f, 0.026f, 10, true);
    m.box(V(0.36f, 1.162f, 0.88f), V(0.012f, 0.024f, 0.008f));
    m.box(V(-0.28f, 1.186f, 0.88f), V(0.02f, 0.014f, 0.02f));
    m.st = S(cRub, M_RUBBER, 0.85f, 0.0f, 0.0f);
    m.box(V(-0.965f, 1.122f, 0.88f), V(0.022f, 0.05f, 0.028f));
    m.st = S(cSteel, M_METAL, 0.55f, 0.0f, 0.8f);
    m.cyl(V(0.30f, 1.112f, 0.88f), V(0.10f, 1.066f, 0.83f), 0.011f, 0.009f, 6, true);
    m.cyl(V(0.30f, 1.112f, 0.88f), V(0.10f, 1.066f, 0.93f), 0.011f, 0.009f, 6, true);
    m.st = S(shade(cMainD, 0.9f), M_CARPAINT, 0.66f, 0.0f, 0.3f);
    m.box(V(-0.62f, 1.085f, 0.745f), V(0.13f, 0.095f, 0.058f));
    m.st = S(shade(cSteel, 0.8f), M_METAL, 0.6f, 0.0f, 0.7f);
    m.box(V(-0.60f, 1.115f, 0.812f), V(0.07f, 0.012f, 0.03f));
    m.st = S(0x8A6A2E, M_METAL, 0.45f, 0.0f, 0.85f);
    {
        std::vector<vec3> b;
        b.push_back(V(-0.58f, 1.172f, 0.782f));
        b.push_back(V(-0.575f, 1.16f, 0.805f));
        b.push_back(V(-0.565f, 1.14f, 0.842f));
        m.tube(b, 0.017f, 5);
    }

    m.X = X0;
}
static void dsTankGun(MB &m, unsigned paint, unsigned dark)
{
  if (NightMesh::append<grid_placed_dsTankGun>(m, 123u, paint, dark)) return;
    const mat4 X0 = m.X;
    Rng r(123);

    const auto paintF = S(paint, M_CARPAINT, 0.58f, 0.0f, 0.18f);
    const auto paintPanel = S(paint, M_CARPAINT, 0.50f, 0.0f, 0.24f);
    const auto paintSleeve = S(paint, M_CARPAINT, 0.68f, 0.0f, 0.08f);
    const auto darkMetal = S(dark, M_METAL, 0.50f, 0.0f, 0.66f);
    const auto darkPaint = S(dark, M_CARPAINT, 0.62f, 0.0f, 0.14f);
    const auto bareSteel = S(0x838A8F, M_METAL, 0.36f, 0.0f, 0.85f);
    const auto boreSteel = S(0x202325, M_METAL, 0.55f, 0.0f, 0.55f);
    const auto blackHole = S(0x050505, M_METAL, 0.96f, 0.0f, 0.0f);
    const auto mirrorF = S(0xD8E6EE, M_METAL, 0.02f, 0.05f, 1.0f);

    auto octPrism = [&](float x0, float x1, float H, float W, float c, float yOff) {
        const float cx = 0.5f * (x0 + x1);
        const float hx = 0.5f * (x1 - x0);
        const float ct = 0.030f;
        m.X = X0;
        m.box(vec3{cx, yOff, 0.0f}, vec3{hx, H - c, W});
        m.box(vec3{cx, yOff + H - 0.5f * c, 0.0f}, vec3{hx, 0.5f * c, W - c});
        m.box(vec3{cx, yOff - H + 0.5f * c, 0.0f}, vec3{hx, 0.5f * c, W - c});
        for (int i = 0; i < 4; ++i) {
            const float sy = (i & 1) ? -1.0f : 1.0f;
            const float sz = (i & 2) ? -1.0f : 1.0f;
            const float ang = (sy > 0.0f) ? (sz > 0.0f ? PI * 0.25f : -PI * 0.25f)
                                          : (sz > 0.0f ? PI * 0.75f : -PI * 0.75f);
            const float ny = sy * (H - 0.5f * c - ct * 0.70710678f);
            const float nz = sz * (W - 0.5f * c - ct * 0.70710678f);
            m.X = X0 * mTrans(vec3{cx, yOff + ny, nz})
                       * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, ang));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{hx, ct, c * 0.70710678f + 0.002f});
        }
        m.X = X0;
    };

    m.st = paintF;
    octPrism(-0.20f, 0.39f, 0.232f, 0.282f, 0.055f, 0.0f);
    m.st = paintPanel;
    octPrism(0.36f, 0.45f, 0.250f, 0.300f, 0.070f, 0.0f);

    m.st = bareSteel;
    const float boltY[8] = {0.215f, -0.215f, 0.0f, 0.0f, 0.17f, 0.17f, -0.17f, -0.17f};
    const float boltZ[8] = {0.0f, 0.0f, 0.265f, -0.265f, 0.21f, -0.21f, 0.21f, -0.21f};
    for (int i = 0; i < 8; ++i) {
        m.cyl(vec3{0.438f, boltY[i], boltZ[i]},
              vec3{0.466f, boltY[i], boltZ[i]}, 0.019f, 0.017f, 6, true);
    }

    m.st = darkMetal;
    m.cyl(vec3{0.0f, 0.0f, -0.318f}, vec3{0.0f, 0.0f, 0.318f}, 0.094f, 0.094f, 16, true);
    m.cyl(vec3{0.0f, 0.0f, -0.335f}, vec3{0.0f, 0.0f, -0.300f}, 0.108f, 0.108f, 16, true);
    m.cyl(vec3{0.0f, 0.0f, 0.300f}, vec3{0.0f, 0.0f, 0.335f}, 0.108f, 0.108f, 16, true);

    m.st = bareSteel;
    m.cyl(vec3{0.0f, 0.0f, -0.354f}, vec3{0.0f, 0.0f, -0.330f}, 0.018f, 0.020f, 8, true);
    m.cyl(vec3{0.0f, 0.0f, 0.330f}, vec3{0.0f, 0.0f, 0.354f}, 0.020f, 0.018f, 8, true);
    for (int i = 0; i < 4; ++i) {
        const float bx = (i & 1) ? -0.053f : 0.053f;
        const float by = (i & 2) ? -0.053f : 0.053f;
        m.cyl(vec3{bx, by, -0.351f}, vec3{bx, by, -0.332f}, 0.012f, 0.014f, 6, true);
        m.cyl(vec3{bx, by, 0.332f}, vec3{bx, by, 0.351f}, 0.014f, 0.012f, 6, true);
    }

    m.st = darkMetal;
    m.cyl(vec3{0.43f, 0.0f, 0.0f}, vec3{0.545f, 0.0f, 0.0f}, 0.138f, 0.114f, 18, true);
    m.cyl(vec3{0.525f, 0.0f, 0.0f}, vec3{0.575f, 0.0f, 0.0f}, 0.121f, 0.121f, 16, true);
    m.st = paintF;
    m.cyl(vec3{0.43f, 0.0f, 0.0f}, vec3{4.60f, 0.0f, 0.0f}, 0.094f, 0.066f, 16, true);

    m.st = bareSteel;
    for (int i = 0; i < 6; ++i) {
        const float a = TAU * (float)i / 6.0f + 0.35f;
        const float cy = 0.105f * std::cos(a);
        const float cz = 0.105f * std::sin(a);
        m.cyl(vec3{0.566f, cy, cz}, vec3{0.589f, cy, cz}, 0.012f, 0.010f, 6, true);
    }

    const float segX[6][2] = {
        {0.80f, 1.17f}, {1.20f, 1.57f}, {1.60f, 1.96f},
        {2.64f, 3.20f}, {3.23f, 3.82f}, {3.85f, 4.40f}
    };
    m.st = paintSleeve;
    for (int i = 0; i < 6; ++i) {
        const float ra = 0.104f + r.r(-0.0025f, 0.0035f);
        const float rb = 0.104f + r.r(-0.0025f, 0.0035f);
        m.cyl(vec3{segX[i][0], 0.0f, 0.0f}, vec3{segX[i][1], 0.0f, 0.0f}, ra, rb, 16, true);
    }

    const float clampX[8] = {0.79f, 1.185f, 1.585f, 1.982f, 2.628f, 3.215f, 3.825f, 4.405f};
    for (int i = 0; i < 8; ++i) {
        const float x = clampX[i] + r.r(-0.002f, 0.002f);
        const float cr = 0.1165f + r.r(-0.001f, 0.0015f);
        m.st = darkMetal;
        m.cyl(vec3{x - 0.030f, 0.0f, 0.0f}, vec3{x + 0.030f, 0.0f, 0.0f}, cr, cr, 16, true);
        const float phi = r.r(-0.28f, 0.28f);
        m.X = X0 * mTrans(vec3{x, 0.0f, 0.0f}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, phi));
        m.st = darkPaint;
        m.box(vec3{0.0f, cr + 0.012f, 0.0f}, vec3{0.025f, 0.018f, 0.040f});
        m.st = bareSteel;
        m.cyl(vec3{0.0f, cr + 0.020f, 0.0f}, vec3{0.0f, cr + 0.042f, 0.0f}, 0.010f, 0.008f, 6, true);
        m.X = X0;
    }

    m.st = paintF;
    m.cyl(vec3{2.0f, 0.0f, 0.0f}, vec3{2.09f, 0.0f, 0.0f}, 0.108f, 0.150f, 18, true);
    m.cyl(vec3{2.085f, 0.0f, 0.0f}, vec3{2.515f, 0.0f, 0.0f}, 0.150f, 0.150f, 18, true);
    m.cyl(vec3{2.51f, 0.0f, 0.0f}, vec3{2.60f, 0.0f, 0.0f}, 0.150f, 0.108f, 18, true);
    m.st = darkMetal;
    m.cyl(vec3{2.045f, 0.0f, 0.0f}, vec3{2.081f, 0.0f, 0.0f}, 0.158f, 0.158f, 18, true);
    m.cyl(vec3{2.519f, 0.0f, 0.0f}, vec3{2.555f, 0.0f, 0.0f}, 0.158f, 0.158f, 18, true);

    m.st = blackHole;
    for (int i = 0; i < 8; ++i) {
        const float a = TAU * (float)i / 8.0f;
        m.X = X0 * mTrans(vec3{2.40f, 0.0f, 0.0f}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, a));
        m.box(vec3{0.0f, 0.150f, 0.0f}, vec3{0.052f, 0.006f, 0.024f});
    }
    m.X = X0;

    for (int s = -1; s <= 1; s += 2) {
        const float bx = (s < 0) ? 2.063f : 2.537f;
        m.st = darkPaint;
        m.box(vec3{bx, 0.166f, 0.0f}, vec3{0.019f, 0.016f, 0.036f});
        m.st = bareSteel;
        m.cyl(vec3{bx, 0.176f, 0.0f}, vec3{bx, 0.198f, 0.0f}, 0.011f, 0.009f, 6, true);
    }

    m.st = darkMetal;
    m.cyl(vec3{4.545f, 0.0f, 0.0f}, vec3{4.705f, 0.0f, 0.0f}, 0.080f, 0.094f, 18, true);
    m.cyl(vec3{4.695f, 0.0f, 0.0f}, vec3{4.728f, 0.0f, 0.0f}, 0.096f, 0.092f, 18, true);
    m.st = boreSteel;
    m.cyl(vec3{4.720f, 0.0f, 0.0f}, vec3{4.746f, 0.0f, 0.0f}, 0.073f, 0.058f, 16, true);
    m.st = blackHole;
    m.cyl(vec3{4.740f, 0.0f, 0.0f}, vec3{4.750f, 0.0f, 0.0f}, 0.052f, 0.050f, 16, true);

    m.st = darkMetal;
    m.box(vec3{4.635f, 0.094f, 0.0f}, vec3{0.034f, 0.014f, 0.030f});
    m.cyl(vec3{4.635f, 0.092f, 0.0f}, vec3{4.635f, 0.166f, 0.0f}, 0.013f, 0.011f, 8, true);
    m.box(vec3{4.635f, 0.165f, 0.0f}, vec3{0.024f, 0.014f, 0.028f});
    m.X = X0 * mTrans(vec3{4.660f, 0.205f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, -PI * 0.25f));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.014f, 0.052f, 0.066f});
    m.box(vec3{0.0f, 0.056f, 0.0f}, vec3{0.020f, 0.004f, 0.069f});
    m.st = mirrorF;
    m.box(vec3{-0.016f, 0.0f, 0.0f}, vec3{0.0035f, 0.043f, 0.057f});
    m.X = X0;

    m.st = darkMetal;
    m.cyl(vec3{0.442f, 0.075f, 0.205f}, vec3{0.480f, 0.075f, 0.205f}, 0.050f, 0.046f, 12, true);
    m.cyl(vec3{0.472f, 0.075f, 0.205f}, vec3{0.524f, 0.075f, 0.205f}, 0.028f, 0.026f, 12, true);
    m.st = blackHole;
    m.cyl(vec3{0.520f, 0.075f, 0.205f}, vec3{0.529f, 0.075f, 0.205f}, 0.017f, 0.015f, 10, true);

    m.st = darkMetal;
    m.cyl(vec3{0.444f, 0.075f, -0.205f}, vec3{0.472f, 0.075f, -0.205f}, 0.042f, 0.038f, 10, true);
    m.st = blackHole;
    m.cyl(vec3{0.468f, 0.075f, -0.205f}, vec3{0.478f, 0.075f, -0.205f}, 0.023f, 0.021f, 10, true);

    m.X = X0;
}
static void dsJet(MB &m, unsigned paint, unsigned belly){
  if (NightMesh::append<grid_placed_dsJet>(m, 123u, paint, belly)) return;
    const mat4 X0 = m.X;
    const auto st0 = m.st;
    Rng rg(4711);

    auto dk = [](unsigned c, float f)->unsigned{
        unsigned r = (unsigned)((float)((c >> 16) & 255u) * f);
        unsigned g = (unsigned)((float)((c >> 8) & 255u) * f);
        unsigned b = (unsigned)((float)(c & 255u) * f);
        return (r << 16) | (g << 8) | b;
    };

    auto paintF    = S(paint, M_CARPAINT, 0.42f, 0.f, 0.28f);
    auto bellyF    = S(belly, M_CARPAINT, 0.48f, 0.f, 0.18f);
    auto panelF    = S(dk(paint, 0.82f), M_CARPAINT, 0.50f, 0.f, 0.22f);
    auto seamF     = S(dk(paint, 0.55f), M_CARPAINT, 0.55f, 0.f, 0.20f);
    auto canopyF   = S(0x1a2630, M_METAL, 0.08f, 0.f, 0.6f);
    auto frameF    = S(0x23282d, M_METAL, 0.38f, 0.f, 0.75f);
    auto gunF      = S(0x35383b, M_METAL, 0.35f, 0.f, 0.85f);
    auto darkM     = S(0x2b2825, M_METAL, 0.50f, 0.f, 0.80f);
    auto nozzleF   = S(0x262320, M_METAL, 0.50f, 0.f, 0.78f);
    auto plugF     = S(0x08090a, M_PLAIN, 0.75f, 0.f, 0.f);
    auto bladeF    = S(0x6d7276, M_METAL, 0.35f, 0.f, 0.85f);
    auto hubF      = S(0x5a5f63, M_METAL, 0.40f, 0.f, 0.85f);
    auto spinnerF  = S(0x8a8e92, M_METAL, 0.32f, 0.f, 0.90f);
    auto lipM      = S(0x3a3530, M_METAL, 0.50f, 0.f, 0.70f);
    auto ductF     = S(0x262a2e, M_PLAIN, 0.55f, 0.f, 0.20f);
    auto faceF     = S(0x171a1d, M_PLAIN, 0.60f, 0.f, 0.30f);
    auto antF      = S(0x2b2e31, M_PLAIN, 0.50f, 0.f, 0.20f);
    auto rivF      = S(0x55585b, M_METAL, 0.40f, 0.f, 0.65f);
    auto olivF     = S(0x4c513d, M_CARPAINT, 0.62f, 0.f, 0.08f);
    auto yelF      = S(0xc3a93f, M_CARPAINT, 0.50f, 0.f, 0.10f);
    auto podTubeF  = S(0x121417, M_PLAIN, 0.70f, 0.f, 0.20f);
    auto rocketNoseF = S(0x7c807c, M_METAL, 0.38f, 0.f, 0.50f);
    auto rocketFinF  = S(0x3c3f37, M_PLAIN, 0.55f, 0.f, 0.15f);
    auto railF     = S(0x3c4043, M_METAL, 0.45f, 0.f, 0.65f);
    auto lightR    = S(0xe0362c, M_PLAIN, 0.25f, 1.20f, 0.f);
    auto lightG    = S(0x2fd16a, M_PLAIN, 0.25f, 1.20f, 0.f);
    auto lightW    = S(0xffffff, M_PLAIN, 0.30f, 1.00f, 0.f);

    const int FSN = 14;
    float fxx[FSN] = {-7.15f,-6.50f,-5.80f,-4.80f,-3.60f,-2.00f,-0.40f,1.20f,2.60f,3.70f,4.60f,5.40f,6.10f,6.60f};
    float frr[FSN] = { 0.42f, 0.60f, 0.78f, 0.96f, 1.10f, 1.19f, 1.23f,1.23f,1.18f,1.08f,0.96f,0.82f,0.66f,0.45f};

    auto fusR = [&](float x)->float{
        if(x <= fxx[0]) return frr[0];
        for(int i=0;i<FSN-1;i++){
            if(x <= fxx[i+1]){
                float t = (x - fxx[i]) / (fxx[i+1] - fxx[i]);
                return frr[i] + (frr[i+1] - frr[i]) * t;
            }
        }
        return frr[FSN-1];
    };
    auto ringPt = [](float x, float r, float a)->vec3{
        return vec3{x, r * std::cos(a), r * std::sin(a)};
    };

    m.st = paintF; m.X = X0;
    for(int i=0;i<FSN-1;i++){
        m.cyl(vec3{fxx[i],0.f,0.f}, vec3{fxx[i+1],0.f,0.f}, frr[i], frr[i+1], 18, false);
    }
    m.ball(vec3{-7.15f,0.f,0.f}, vec3{0.35f,0.42f,0.42f}, 14, 8);
    m.ball(vec3{ 6.60f,0.f,0.f}, vec3{0.90f,0.45f,0.45f}, 16, 10);

    m.st = bellyF;
    float ba[6] = {1.74533f, 2.30383f, 2.86234f, 3.42085f, 3.97935f, 4.53786f};
    for(int i=0;i<FSN-1;i++){
        float r0 = frr[i] + 0.014f;
        float r1 = frr[i+1] + 0.014f;
        for(int j=0;j<5;j++){
            vec3 A = ringPt(fxx[i],   r0, ba[j]);
            vec3 B = ringPt(fxx[i],   r0, ba[j+1]);
            vec3 C = ringPt(fxx[i+1], r1, ba[j+1]);
            vec3 D = ringPt(fxx[i+1], r1, ba[j]);
            m.quad(A,B,C,D);
        }
    }

    m.st = seamF;
    for(int s=-1;s<=1;s+=2){
        std::vector<vec3> pts;
        float ang = s * 1.39626f;
        for(int i=1;i<=12;i++){
            float r = fusR(fxx[i]) + 0.012f;
            pts.push_back(ringPt(fxx[i], r, ang));
        }
        m.tube(pts, 0.016f, 5);
    }
    float bxs[4] = {5.35f, 2.90f, -0.60f, -6.85f};
    for(int k=0;k<4;k++){
        float x = bxs[k];
        float r = fusR(x) + 0.014f;
        m.cyl(vec3{x-0.022f,0.f,0.f}, vec3{x+0.022f,0.f,0.f}, r, r, 18, false);
    }

    m.st = rivF;
    for(int k=0;k<12;k++){
        float a = k * TAU / 12.f + 0.26f + rg.r(-0.015f, 0.015f);
        float r = fusR(5.0f) + 0.016f;
        m.ball(ringPt(5.0f, r, a), vec3{0.018f,0.018f,0.018f}, 5, 3);
    }
    for(int k=0;k<8;k++){
        float a = -1.2f + (2.4f * k) / 7.f + rg.r(-0.015f, 0.015f);
        float r = fusR(-1.4f) + 0.016f;
        m.ball(ringPt(-1.4f, r, a), vec3{0.018f,0.018f,0.018f}, 5, 3);
    }

    m.st = bellyF; m.X = X0;
    m.roundBox(vec3{6.32f,-0.46f,0.f}, vec3{0.58f,0.22f,0.30f}, 0.10f);

    m.st = gunF; m.X = X0;
    float gy = -0.46f;
    for(int k=0;k<7;k++){
        float a = k * TAU / 7.f + 0.15f;
        float y = gy + 0.095f * std::cos(a);
        float z = 0.095f * std::sin(a);
        m.cyl(vec3{6.45f,y,z}, vec3{7.46f,y,z}, 0.032f, 0.030f, 8, true);
    }
    m.st = darkM;
    m.cyl(vec3{6.86f,gy,0.f}, vec3{6.92f,gy,0.f}, 0.155f, 0.155f, 12, true);
    m.cyl(vec3{7.24f,gy,0.f}, vec3{7.29f,gy,0.f}, 0.145f, 0.145f, 12, true);

    const float ccx = 3.20f, ccy = 0.95f, ccA = 1.70f, ccB = 0.80f, ccC = 0.56f;
    m.st = canopyF; m.X = X0;
    m.ball(vec3{ccx,ccy,0.f}, vec3{ccA,ccB,ccC}, 14, 9);

    m.st = frameF; m.X = X0;
    {
        std::vector<vec3> p;
        for(int k=0;k<8;k++){
            float t = 0.18f + (PI - 0.36f) * k / 7.f;
            p.push_back(vec3{ccx + ccA * std::cos(t), ccy + ccB * std::sin(t), 0.f});
        }
        m.tube(p, 0.028f, 6);
    }
    for(int s=-1;s<=1;s+=2){
        float zf = s * 0.40f;
        float q = std::sqrt(1.f - (0.40f / ccC) * (0.40f / ccC));
        float Ar = ccA * q, Br = ccB * q;
        std::vector<vec3> p;
        for(int k=0;k<7;k++){
            float t = 0.30f + (PI - 0.60f) * k / 6.f;
            p.push_back(vec3{ccx + Ar * std::cos(t), ccy + Br * std::sin(t), zf});
        }
        m.tube(p, 0.024f, 6);
    }
    float hdx[3] = {0.90f, 0.0f, -0.85f};
    for(int h=0;h<3;h++){
        float dx = hdx[h];
        float f = std::sqrt(1.f - (dx / ccA) * (dx / ccA));
        float Bf = ccB * f, Cf = ccC * f;
        std::vector<vec3> p;
        for(int k=0;k<8;k++){
            float ph = -0.30f + (PI + 0.60f) * k / 7.f;
            p.push_back(vec3{ccx + dx, ccy + Bf * std::sin(ph), Cf * std::cos(ph)});
        }
        m.tube(p, 0.026f, 6);
    }

    m.st = paintF; m.X = X0;
    m.roundBox(vec3{-0.15f,1.20f,0.f}, vec3{1.55f,0.13f,0.30f}, 0.08f);

    auto foilPts = [](float le, float chord, float t, float yc, float z, vec3 P[14]){
        P[0]  = vec3{le - chord,        yc + 0.06f * t, z};
        P[1]  = vec3{le - 0.80f * chord, yc + 0.36f * t, z};
        P[2]  = vec3{le - 0.55f * chord, yc + 0.72f * t, z};
        P[3]  = vec3{le - 0.30f * chord, yc + 0.95f * t, z};
        P[4]  = vec3{le - 0.10f * chord, yc + 0.80f * t, z};
        P[5]  = vec3{le - 0.025f * chord, yc + 0.45f * t, z};
        P[6]  = vec3{le + 0.015f * chord, yc, z};
        P[7]  = vec3{le - 0.025f * chord, yc - 0.40f * t, z};
        P[8]  = vec3{le - 0.10f * chord, yc - 0.68f * t, z};
        P[9]  = vec3{le - 0.30f * chord, yc - 0.82f * t, z};
        P[10] = vec3{le - 0.55f * chord, yc - 0.70f * t, z};
        P[11] = vec3{le - 0.80f * chord, yc - 0.34f * t, z};
        P[12] = vec3{le - chord,        yc - 0.06f * t, z};
        P[13] = vec3{le - 1.01f * chord, yc, z};
    };

    auto qs = [&](vec3 a, vec3 b, vec3 c, vec3 d, int side){
        vec3 A = a, B = b, C = c, D = d;
        A.z *= (float)side; B.z *= (float)side; C.z *= (float)side; D.z *= (float)side;
        if(side < 0) m.quad(A,D,C,B);
        else m.quad(A,B,C,D);
    };

    auto loftZ = [&](int side, int n, float zs[], float les[], float chs[], float ts[], float ycs[]){
        vec3 P[14], Q[14];
        for(int i=0;i<n-1;i++){
            foilPts(les[i], chs[i], ts[i], ycs[i], zs[i], P);
            foilPts(les[i+1], chs[i+1], ts[i+1], ycs[i+1], zs[i+1], Q);
            for(int j=0;j<14;j++){
                int j1 = (j + 1) % 14;
                if(j >= 7 && j <= 11) m.st = bellyF;
                else m.st = paintF;
                qs(P[j], Q[j], Q[j1], P[j1], side);
            }
        }
        foilPts(les[n-1], chs[n-1], ts[n-1], ycs[n-1], zs[n-1], P);
        vec3 camp{les[n-1] - 0.5f * chs[n-1], ycs[n-1], zs[n-1]};
        m.st = paintF;
        for(int k=0;k<7;k++){
            int i0 = 2 * k;
            int i1 = 2 * k + 1;
            int i2 = (2 * k + 2) % 14;
            qs(camp, P[i0], P[i1], P[i2], side);
        }
    };

    const int WN = 9;
    float wz[WN]  = {1.00f, 2.30f, 3.60f, 4.90f, 6.20f, 7.20f, 7.36f, 7.46f, 7.50f};
    float wle[WN] = {1.150f,1.150f,1.150f,1.150f,1.150f,1.150f,0.850f,0.475f,0.250f};
    float wch[WN] = {3.300f,3.006f,2.713f,2.420f,2.126f,1.900f,1.300f,0.550f,0.100f};
    float wt[WN]  = {0.270f,0.238f,0.207f,0.176f,0.144f,0.120f,0.075f,0.030f,0.007f};
    float wy[WN]  = {-0.150f,-0.255f,-0.361f,-0.466f,-0.571f,-0.652f,-0.665f,-0.673f,-0.676f};
    for(int s=-1;s<=1;s+=2) loftZ(s, WN, wz, wle, wch, wt, wy);

    for(int s=-1;s<=1;s+=2){
        m.st = panelF;
        m.X = X0 * mTrans(vec3{-0.056f,-0.120f,s*2.90f}) * mQuat(qaxis(vec3{0,0,1}, 0.10f)) * mQuat(qaxis(vec3{1,0,0}, s*0.081f));
        m.box(vec3{0,0,0}, vec3{0.22f,0.008f,0.21f});
        m.X = X0 * mTrans(vec3{0.124f,-0.312f,s*4.80f}) * mQuat(qaxis(vec3{0,0,1}, 0.08f)) * mQuat(qaxis(vec3{1,0,0}, s*0.081f));
        m.box(vec3{0,0,0}, vec3{0.22f,0.008f,0.21f});

        m.st = paintF;
        m.X = X0 * mTrans(vec3{-1.629f,-0.415f,s*2.42f}) * mQuat(qaxis(vec3{0,1,0}, s*0.20f)) * mQuat(qaxis(vec3{1,0,0}, s*0.081f)) * mQuat(qaxis(vec3{0,0,1}, 0.34f));
        m.box(vec3{0,0,0}, vec3{0.45f,0.045f,1.10f});
        m.X = X0 * mTrans(vec3{-1.079f,-0.568f,s*5.30f}) * mQuat(qaxis(vec3{0,1,0}, s*0.20f)) * mQuat(qaxis(vec3{1,0,0}, s*0.081f)) * mQuat(qaxis(vec3{0,0,1}, 0.10f));
        m.box(vec3{0,0,0}, vec3{0.30f,0.035f,1.35f});

        if(s > 0) m.st = lightG; else m.st = lightR;
        m.X = X0;
        m.ball(vec3{0.20f,-0.676f,s*7.45f}, vec3{0.045f,0.045f,0.045f}, 6, 4);
    }

    const int HN = 6;
    float hz[HN]  = {0.25f, 1.35f, 2.45f, 2.63f, 2.72f, 2.75f};
    float hle[HN] = {-6.100f,-6.250f,-6.400f,-6.545f,-6.695f,-6.795f};
    float hch[HN] = {1.15f, 1.00f, 0.85f, 0.56f, 0.26f, 0.06f};
    float ht[HN]  = {0.072f,0.060f,0.047f,0.032f,0.015f,0.005f};
    float hy[HN]  = {0.160f,0.190f,0.220f,0.228f,0.233f,0.235f};
    for(int s=-1;s<=1;s+=2) loftZ(s, HN, hz, hle, hch, ht, hy);

    float fy[6]  = {1.10f, 1.95f, 2.75f, 3.30f, 3.44f, 3.49f};
    float fle[6] = {-4.15f,-4.72f,-5.26f,-5.64f,-5.83f,-6.16f};
    float fch[6] = {2.55f, 2.25f, 1.97f, 1.76f, 1.40f, 0.72f};
    float ft[6]  = {0.165f,0.135f,0.105f,0.080f,0.048f,0.022f};

    auto finPts = [&](float y, float le, float chord, float t, float zc, vec3 P[14]){
        vec3 W[14];
        foilPts(le, chord, t, 0.f, 0.f, W);
        for(int j=0;j<14;j++) P[j] = vec3{W[j].x, y, zc - W[j].y};
    };

    for(int s=-1;s<=1;s+=2){
        float zc = s * 1.55f;
        vec3 P[14], Q[14];
        m.st = paintF;
        for(int i=0;i<5;i++){
            finPts(fy[i], fle[i], fch[i], ft[i], zc, P);
            finPts(fy[i+1], fle[i+1], fch[i+1], ft[i+1], zc, Q);
            for(int j=0;j<14;j++){
                int j1 = (j + 1) % 14;
                m.quad(P[j], Q[j], Q[j1], P[j1]);
            }
        }
        finPts(fy[5], fle[5], fch[5], ft[5], zc, P);
        vec3 camp{fle[5] - 0.5f * fch[5], fy[5], zc};
        for(int k=0;k<7;k++){
            int i0 = 2 * k;
            int i1 = 2 * k + 1;
            int i2 = (2 * k + 2) % 14;
            m.quad(camp, P[i2], P[i1], P[i0]);
        }

        m.st = seamF;
        for(int s2=-1;s2<=1;s2+=2){
            std::vector<vec3> p;
            for(int k=0;k<5;k++){
                float y = 1.55f + (3.25f - 1.55f) * k / 4.f;
                float le = -4.15f - 0.6773f * (y - 1.10f);
                float ch =  2.55f - 0.3591f * (y - 1.10f);
                float tt =  0.165f - 0.0386f * (y - 1.10f);
                float xh = le - 0.68f * ch;
                p.push_back(vec3{xh, y, zc + s2 * (0.52f * tt + 0.004f)});
            }
            m.tube(p, 0.018f, 5);
        }

        m.st = panelF; m.X = X0;
        for(int s2=-1;s2<=1;s2+=2){
            m.box(vec3{-5.730f,2.15f,zc + s2 * (0.87f * 0.124f - 0.002f)}, vec3{0.40f,0.16f,0.008f});
            m.box(vec3{-6.104f,2.85f,zc + s2 * (0.87f * 0.0974f - 0.002f)}, vec3{0.35f,0.14f,0.008f});
        }

        m.st = lightW;
        m.ball(vec3{-6.78f,3.50f,zc}, vec3{0.05f,0.05f,0.05f}, 6, 4);
    }

    const float ecy = 0.74f;
    for(int s=-1;s<=1;s+=2){
        float ez = s * 1.55f;
        float ex[7] = {-2.25f,-2.70f,-3.50f,-4.50f,-5.30f,-5.90f,-6.10f};
        float er[7] = { 0.74f, 0.80f, 0.82f, 0.80f, 0.73f, 0.63f, 0.57f};

        m.st = paintF; m.X = X0;
        for(int i=0;i<6;i++){
            m.cyl(vec3{ex[i],ecy,ez}, vec3{ex[i+1],ecy,ez}, er[i], er[i+1], 16, false);
        }

        std::vector<vec3> lip;
        for(int k=0;k<12;k++){
            float a = k * TAU / 12.f;
            lip.push_back(vec3{-2.22f, ecy + 0.66f * std::cos(a), ez + 0.66f * std::sin(a)});
        }
        lip.push_back(lip[0]);
        m.tube(lip, 0.085f, 6);

        m.st = ductF;
        for(int k=0;k<16;k++){
            float a = k * TAU / 16.f;
            float b = (k + 1) * TAU / 16.f;
            vec3 A = vec3{-2.20f, ecy + 0.600f * std::cos(a), ez + 0.600f * std::sin(a)};
            vec3 B = vec3{-2.96f, ecy + 0.540f * std::cos(a), ez + 0.540f * std::sin(a)};
            vec3 C = vec3{-2.96f, ecy + 0.540f * std::cos(b), ez + 0.540f * std::sin(b)};
            vec3 D = vec3{-2.20f, ecy + 0.600f * std::cos(b), ez + 0.600f * std::sin(b)};
            m.quad(A,B,C,D);
        }

        m.st = faceF;
        m.cyl(vec3{-3.12f,ecy,ez}, vec3{-2.96f,ecy,ez}, 0.545f, 0.545f, 16, true);

        m.st = hubF;
        m.cyl(vec3{-2.96f,ecy,ez}, vec3{-2.55f,ecy,ez}, 0.20f, 0.19f, 12, true);

        m.st = spinnerF;
        m.cyl(vec3{-2.60f,ecy,ez}, vec3{-2.34f,ecy,ez}, 0.185f, 0.028f, 12, true);

        m.st = bladeF;
        for(int k=0;k<12;k++){
            float ang = k * TAU / 12.f + 0.12f;
            m.X = X0 * mTrans(vec3{-2.68f,ecy,ez}) * mQuat(qaxis(vec3{1,0,0}, ang)) * mQuat(qaxis(vec3{0,1,0}, 0.55f * s));
            m.box(vec3{0.f,0.36f,0.f}, vec3{0.026f,0.19f,0.050f});
        }
        for(int k=0;k<8;k++){
            float ang = k * TAU / 8.f + 0.35f;
            m.X = X0 * mTrans(vec3{-2.85f,ecy,ez}) * mQuat(qaxis(vec3{1,0,0}, ang)) * mQuat(qaxis(vec3{0,1,0}, -0.45f * s));
            m.box(vec3{0.f,0.30f,0.f}, vec3{0.024f,0.19f,0.045f});
        }

        m.st = nozzleF;
        m.cyl(vec3{-6.10f,ecy,ez}, vec3{-6.72f,ecy,ez}, 0.55f, 0.44f, 16, false);
        m.st = plugF;
        m.cyl(vec3{-6.745f,ecy,ez}, vec3{-6.70f,ecy,ez}, 0.445f, 0.445f, 16, true);

        m.st = lipM;
        std::vector<vec3> nlip;
        for(int k=0;k<12;k++){
            float a = k * TAU / 12.f;
            nlip.push_back(vec3{-6.72f, ecy + 0.44f * std::cos(a), ez + 0.44f * std::sin(a)});
        }
        nlip.push_back(nlip[0]);
        m.tube(nlip, 0.035f, 5);

        m.st = seamF;
        float cbx[2] = {-2.95f, -4.85f};
        float cbr[2] = { 0.806f, 0.775f};
        for(int k=0;k<2;k++){
            m.cyl(vec3{cbx[k]-0.022f,ecy,ez}, vec3{cbx[k]+0.022f,ecy,ez}, cbr[k]+0.012f, cbr[k]+0.012f, 16, false);
        }

        m.st = paintF; m.X = X0;
        m.roundBox(vec3{-4.35f,0.55f,s*1.12f}, vec3{1.15f,0.27f,0.48f}, 0.11f);
    }

    auto wingYc = [](float za)->float{ return -0.15f - 0.081f * (za - 1.0f); };
    auto wingCh = [](float za)->float{ return  3.30f - 0.2258f * (za - 1.0f); };
    auto wingTt = [](float za)->float{ return  0.270f - 0.02419f * (za - 1.0f); };

    float pza[3] = {2.25f, 3.90f, 5.45f};
    for(int s=-1;s<=1;s+=2){
        for(int pi=0;pi<3;pi++){
            float za = pza[pi];
            float zc = s * za;
            float yc = wingYc(za);
            float tt = wingTt(za);
            float ch = wingCh(za);
            float yb = yc - tt;
            float px = 1.15f - 0.45f * ch;
            float py = yb - 0.20f;

            m.st = paintF;
            m.X = X0 * mTrans(vec3{px,py,zc}) * mQuat(qaxis(vec3{1,0,0}, s*0.081f));
            m.ball(vec3{0,0,0}, vec3{0.48f,0.26f,0.075f}, 10, 6);

            if(pi == 0){
                float sx = px + 0.05f;
                float sy = yb - 0.60f;
                float sz = zc;
                m.st = olivF;
                m.X = X0 * mTrans(vec3{sx,sy,sz});
                m.cyl(vec3{-0.85f,0,0}, vec3{0.45f,0,0}, 0.27f, 0.27f, 16, false);
                m.ball(vec3{0.45f,0,0}, vec3{0.56f,0.27f,0.27f}, 12, 7);
                m.cyl(vec3{-0.85f,0,0}, vec3{-1.22f,0,0}, 0.27f, 0.08f, 16, true);
                m.st = yelF;
                m.cyl(vec3{0.05f,0,0}, vec3{0.12f,0,0}, 0.276f, 0.276f, 16, false);
                m.st = darkM;
                m.cyl(vec3{-0.48f,0,0}, vec3{-0.43f,0,0}, 0.275f, 0.275f, 16, false);
                m.cyl(vec3{-0.18f,0,0}, vec3{-0.13f,0,0}, 0.275f, 0.275f, 16, false);
                m.ball(vec3{1.0f,0,0}, vec3{0.045f,0.045f,0.045f}, 6, 4);
                for(int k=0;k<4;k++){
                    float ang = 0.785398f + k * 1.570796f + rg.r(-0.03f, 0.03f);
                    m.st = olivF;
                    m.X = X0 * mTrans(vec3{sx,sy,sz}) * mQuat(qaxis(vec3{1,0,0}, ang));
                    m.box(vec3{-1.04f,0.24f,0.f}, vec3{0.18f,0.16f,0.012f});
                }
            } else if(pi == 1){
                float sx = px;
                float sy = yb - 0.60f;
                float sz = zc;
                m.st = olivF;
                m.X = X0 * mTrans(vec3{sx,sy,sz});
                m.cyl(vec3{-0.85f,0,0}, vec3{0.85f,0,0}, 0.31f, 0.31f, 18, true);
                m.st = darkM;
                m.cyl(vec3{-0.86f,0,0}, vec3{-0.80f,0,0}, 0.318f, 0.318f, 18, false);
                m.cyl(vec3{ 0.80f,0,0}, vec3{ 0.86f,0,0}, 0.318f, 0.318f, 18, false);
                m.st = podTubeF;
                for(int k=0;k<7;k++){
                    float yo = 0.f, zo = 0.f;
                    if(k > 0){
                        float a = (k - 1) * TAU / 6.f + 0.20f;
                        yo = 0.20f * std::cos(a);
                        zo = 0.20f * std::sin(a);
                    }
                    m.cyl(vec3{0.84f,yo,zo}, vec3{0.965f,yo,zo}, 0.080f, 0.076f, 8, true);
                }
            } else {
                float rx = px + 0.05f;
                m.st = railF; m.X = X0;
                m.box(vec3{px, yb - 0.435f, zc}, vec3{0.55f, 0.055f, 0.30f});
                for(int ri=-1;ri<=1;ri+=2){
                    float rz = zc + ri * 0.17f;
                    float ry = yb - 0.562f;
                    m.st = olivF;
                    m.X = X0 * mTrans(vec3{rx,ry,rz});
                    m.cyl(vec3{-0.45f,0,0}, vec3{0.40f,0,0}, 0.065f, 0.065f, 10, true);
                    m.st = rocketNoseF;
                    m.cyl(vec3{0.40f,0,0}, vec3{0.75f,0,0}, 0.065f, 0.008f, 10, true);
                    m.st = yelF;
                    m.cyl(vec3{0.18f,0,0}, vec3{0.23f,0,0}, 0.067f, 0.067f, 10, false);
                    m.st = darkM;
                    m.cyl(vec3{-0.50f,0,0}, vec3{-0.45f,0,0}, 0.048f, 0.052f, 10, true);
                    m.st = rocketFinF;
                    for(int k=0;k<4;k++){
                        float ang = 0.785398f + k * 1.570796f + rg.r(-0.03f, 0.03f);
                        m.X = X0 * mTrans(vec3{rx,ry,rz}) * mQuat(qaxis(vec3{1,0,0}, ang));
                        m.box(vec3{-0.34f,0.12f,0.f}, vec3{0.14f,0.075f,0.007f});
                    }
                }
            }
        }
    }

    m.st = antF; m.X = X0;
    m.box(vec3{0.35f,1.42f,0.f}, vec3{0.11f,0.11f,0.012f});
    m.box(vec3{-2.80f,-1.24f,0.f}, vec3{0.10f,0.12f,0.012f});
    {
        std::vector<vec3> p;
        vec3 a{-1.00f,1.30f,0.f}, b{-1.35f,2.05f,0.f};
        p.push_back(a); p.push_back(lerp(a,b,0.5f)); p.push_back(b);
        m.tube(p, 0.011f, 5);
    }
    {
        std::vector<vec3> p;
        vec3 a{-4.60f,0.90f,0.f}, b{-5.00f,1.65f,0.f};
        p.push_back(a); p.push_back(lerp(a,b,0.5f)); p.push_back(b);
        m.tube(p, 0.011f, 5);
    }
    m.st = darkM; m.X = X0;
    for(int s=-1;s<=1;s+=2){
        m.cyl(vec3{6.95f,0.18f,s*0.31f}, vec3{7.48f,0.18f,s*0.31f}, 0.018f, 0.014f, 6, true);
    }

    m.X = X0;
    m.st = st0;
}
static void dsVest(MB &m, unsigned cloth, unsigned dark)
{
  if (NightMesh::append<grid_placed_dsVest>(m, 123u, cloth, dark)) return;
    const mat4 X0 = m.X;
    Rng rng(123);

    auto belly = [](float y) -> float {
        float f = clampf((y + 0.015f) / 0.25f, -1.0f, 1.0f);
        return std::cos(f * 1.35f);
    };
    auto rxO = [&](float y) -> float { return 0.166f + 0.006f * belly(y); };
    auto rzO = [&](float y) -> float { return 0.226f + 0.006f * belly(y); };
    auto rxI = [&](float y) -> float { return 0.150f + 0.004f * belly(y); };
    auto rzI = [&](float y) -> float { return 0.210f + 0.004f * belly(y); };

    auto POut = [&](float th, float y) -> vec3 {
        return vec3{rxO(y) * std::cos(th), y, rzO(y) * std::sin(th)};
    };
    auto PIn = [&](float th, float y) -> vec3 {
        return vec3{rxI(y) * std::cos(th), y, rzI(y) * std::sin(th)};
    };
    auto tangX = [&](float th, float y, float rx, float rz, float off, float twist) -> mat4 {
        float c = std::cos(th);
        float s = std::sin(th);
        vec3 n = norm(vec3{c / rx, 0.0f, s / rz});
        vec3 p = vec3{rx * c, y, rz * s} + n * off;
        float ang = -std::atan2(n.z, n.x) + twist;
        return X0 * mTrans(p) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, ang));
    };

    m.st = S(cloth, M_CLOTH, 0.86f);
    m.X = X0;
    auto panel = [&](float t0, float t1, float y0, float y1, int nc, int nr) {
        for (int i = 0; i < nc; ++i) {
            float ta = t0 + (t1 - t0) * (float)i / (float)nc;
            float tb = t0 + (t1 - t0) * (float)(i + 1) / (float)nc;
            for (int j = 0; j < nr; ++j) {
                float ya = y0 + (y1 - y0) * (float)j / (float)nr;
                float yb = y0 + (y1 - y0) * (float)(j + 1) / (float)nr;
                vec3 oa = POut(ta, ya);
                vec3 ob = POut(ta, yb);
                vec3 oc = POut(tb, yb);
                vec3 od = POut(tb, ya);
                m.quad(oa, ob, oc, od);
                vec3 ia = PIn(ta, ya);
                vec3 ib = PIn(ta, yb);
                vec3 ic = PIn(tb, yb);
                vec3 id = PIn(tb, ya);
                m.quad(ia, id, ic, ib);
            }
        }
        for (int i = 0; i < nc; ++i) {
            float ta = t0 + (t1 - t0) * (float)i / (float)nc;
            float tb = t0 + (t1 - t0) * (float)(i + 1) / (float)nc;
            vec3 o0 = POut(ta, y1);
            vec3 o1 = POut(tb, y1);
            vec3 i0 = PIn(ta, y1);
            vec3 i1 = PIn(tb, y1);
            m.quad(o0, i0, i1, o1);
            vec3 b0 = POut(ta, y0);
            vec3 b1 = POut(tb, y0);
            vec3 j0 = PIn(ta, y0);
            vec3 j1 = PIn(tb, y0);
            m.quad(b0, b1, j1, j0);
        }
        for (int j = 0; j < nr; ++j) {
            float ya = y0 + (y1 - y0) * (float)j / (float)nr;
            float yb = y0 + (y1 - y0) * (float)(j + 1) / (float)nr;
            vec3 olo = POut(t0, ya);
            vec3 ohi = POut(t0, yb);
            vec3 ilo = PIn(t0, ya);
            vec3 ihi = PIn(t0, yb);
            m.quad(olo, ilo, ihi, ohi);
            vec3 o2lo = POut(t1, ya);
            vec3 o2hi = POut(t1, yb);
            vec3 i2lo = PIn(t1, ya);
            vec3 i2hi = PIn(t1, yb);
            m.quad(o2lo, o2hi, i2hi, i2lo);
        }
    };
    panel(-0.72f, 0.72f, -0.289f, 0.178f, 8, 7);
    panel(PI - 0.72f, PI + 0.72f, -0.289f, 0.178f, 8, 7);

    m.st = S(dark, M_CLOTH, 0.90f);
    m.X = X0;
    auto sideBand = [&](float t0, float t1, float yc, float hh, int nc) {
        float y0 = yc - hh;
        float y1 = yc + hh;
        for (int i = 0; i < nc; ++i) {
            float ta = t0 + (t1 - t0) * (float)i / (float)nc;
            float tb = t0 + (t1 - t0) * (float)(i + 1) / (float)nc;
            vec3 oa = POut(ta, y0);
            vec3 ob = POut(ta, y1);
            vec3 oc = POut(tb, y1);
            vec3 od = POut(tb, y0);
            m.quad(oa, ob, oc, od);
            vec3 ia = PIn(ta, y0);
            vec3 ib = PIn(ta, y1);
            vec3 ic = PIn(tb, y1);
            vec3 id = PIn(tb, y0);
            m.quad(ia, id, ic, ib);
            vec3 o0 = POut(ta, y1);
            vec3 o1 = POut(tb, y1);
            vec3 i0 = PIn(ta, y1);
            vec3 i1 = PIn(tb, y1);
            m.quad(o0, i0, i1, o1);
            vec3 b0 = POut(ta, y0);
            vec3 b1 = POut(tb, y0);
            vec3 j0 = PIn(ta, y0);
            vec3 j1 = PIn(tb, y0);
            m.quad(b0, b1, j1, j0);
        }
    };
    sideBand(0.72f, PI - 0.72f, -0.238f, 0.018f, 4);
    sideBand(0.72f, PI - 0.72f, -0.150f, 0.016f, 4);
    sideBand(-PI + 0.72f, -0.72f, -0.238f, 0.018f, 4);
    sideBand(-PI + 0.72f, -0.72f, -0.150f, 0.016f, 4);

    m.st = S(cloth, M_CLOTH, 0.87f);
    for (int side = 0; side < 2; ++side) {
        float zc = (side == 0) ? -0.114f : 0.114f;
        for (int k = 0; k < 7; ++k) {
            float s = ((float)k + 0.5f) * PI / 7.0f;
            float x = 0.140f * std::cos(s);
            float y = 0.170f + 0.048f * std::sin(s);
            m.X = X0 * mTrans(vec3{x, y, zc}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, s + PI * 0.5f));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.026f, 0.009f, 0.035f});
        }
        m.st = S(dark, M_CLOTH, 0.92f);
        for (int k = 0; k < 2; ++k) {
            float s = (k == 0) ? 0.48f : (PI - 0.48f);
            float x = 0.140f * std::cos(s);
            float y = 0.170f + 0.048f * std::sin(s);
            m.X = X0 * mTrans(vec3{x, y, zc}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, s + PI * 0.5f));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.011f, 0.011f, 0.0365f});
        }
        m.st = S(cloth, M_CLOTH, 0.90f);
        m.X = X0 * mTrans(vec3{0.0f, 0.2185f, zc});
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.044f, 0.012f, 0.037f}, 0.006f);
    }

    for (int side = 0; side < 2; ++side) {
        float zc = (side == 0) ? -0.114f : 0.114f;
        float yy = 0.154f;
        float thF = std::asin(clampf(zc / rzO(yy), -0.85f, 0.85f));
        m.st = S(dark, M_CLOTH, 0.92f);
        m.X = tangX(thF, yy, rxO(yy), rzO(yy), 0.003f, 0.0f);
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0035f, 0.023f, 0.030f});
        m.st = S(0x7F8589, M_METAL, 0.38f, 0.0f, 0.82f);
        m.cyl(vec3{0.0035f, -0.010f, 0.0f}, vec3{0.0065f, -0.010f, 0.0f}, 0.0038f, 0.0032f, 6, true);

        float thB = PI - thF;
        m.st = S(dark, M_CLOTH, 0.92f);
        m.X = tangX(thB, yy, rxO(yy), rzO(yy), 0.003f, 0.0f);
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0035f, 0.023f, 0.030f});
        m.st = S(0x7F8589, M_METAL, 0.38f, 0.0f, 0.82f);
        m.cyl(vec3{0.0035f, -0.010f, 0.0f}, vec3{0.0065f, -0.010f, 0.0f}, 0.0038f, 0.0032f, 6, true);
    }

    auto magPouch = [&](float zt) {
        float yc = -0.172f + rng.r(-0.002f, 0.002f);
        float th = std::asin(clampf(zt / rzO(yc), -0.85f, 0.85f));
        m.X = tangX(th, yc, rxO(yc), rzO(yc), 0.018f, rng.r(-0.008f, 0.008f));
        m.st = S(cloth, M_CLOTH, 0.89f);
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.019f, 0.070f, 0.030f}, 0.006f);
        m.st = S(dark, M_CLOTH, 0.92f);
        m.box(vec3{0.0215f, -0.040f, 0.0f}, vec3{0.003f, 0.010f, 0.031f});
        m.st = S(cloth, M_CLOTH, 0.88f);
        m.roundBox(vec3{0.020f, 0.042f, 0.0f}, vec3{0.007f, 0.030f, 0.031f}, 0.005f);
        m.st = S(dark, M_CLOTH, 0.92f);
        m.box(vec3{0.028f, 0.015f, 0.0f}, vec3{0.003f, 0.005f, 0.029f});
        m.box(vec3{0.029f, 0.046f, 0.0f}, vec3{0.003f, 0.013f, 0.007f});
        m.st = S(0x8C9296, M_METAL, 0.34f, 0.0f, 0.82f);
        m.cyl(vec3{0.026f, 0.026f, 0.0f}, vec3{0.032f, 0.026f, 0.0f}, 0.0045f, 0.0034f, 6, true);
    };
    magPouch(-0.066f);
    magPouch(0.0f);
    magPouch(0.066f);

    float yr = -0.005f;
    float zr = -0.104f;
    float thr = std::asin(clampf(zr / rzO(yr), -0.85f, 0.85f));
    m.X = tangX(thr, yr, rxO(yr), rzO(yr), 0.017f, rng.r(-0.004f, 0.004f));
    m.st = S(dark, M_CLOTH, 0.92f);
    m.box(vec3{-0.016f, 0.0f, 0.0f}, vec3{0.004f, 0.054f, 0.028f});
    m.st = S(0x202428, M_PLAIN, 0.58f, 0.0f, 0.08f);
    m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.016f, 0.052f, 0.026f}, 0.005f);
    m.st = S(0x111315, M_GRIP, 0.78f);
    for (int i = 0; i < 4; ++i) {
        m.box(vec3{0.018f, 0.024f + 0.007f * (float)i, -0.004f}, vec3{0.0022f, 0.0022f, 0.016f});
    }
    m.st = S(0x1E2023, M_RUBBER, 0.75f);
    m.box(vec3{0.001f, 0.015f, 0.0275f}, vec3{0.006f, 0.013f, 0.003f});
    m.st = S(0x34383C, M_PLAIN, 0.45f, 0.0f, 0.05f);
    m.box(vec3{0.017f, -0.018f, 0.0f}, vec3{0.002f, 0.010f, 0.014f});
    m.st = S(0x17191B, M_RUBBER, 0.75f);
    m.cyl(vec3{0.002f, 0.050f, -0.011f}, vec3{0.002f, 0.060f, -0.011f}, 0.006f, 0.0048f, 8, true);
    m.st = S(0x0D0E10, M_RUBBER, 0.68f);
    m.cyl(vec3{0.002f, 0.059f, -0.011f}, vec3{0.002f, 0.148f, -0.011f}, 0.0034f, 0.0022f, 8, true);
    m.st = S(0x8B9195, M_METAL, 0.35f, 0.0f, 0.85f);
    m.cyl(vec3{0.0f, 0.052f, 0.012f}, vec3{0.0f, 0.060f, 0.012f}, 0.0048f, 0.0042f, 6, true);

    float ym = -0.186f;
    float zm = 0.128f;
    float thm = std::asin(clampf(zm / rzO(ym), -0.85f, 0.85f));
    m.X = tangX(thm, ym, rxO(ym), rzO(ym), 0.0135f, rng.r(-0.008f, 0.008f));
    m.st = S(dark, M_CLOTH, 0.90f);
    m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.014f, 0.047f, 0.021f}, 0.006f);
    m.st = S(dark, M_CLOTH, 0.88f);
    m.roundBox(vec3{0.017f, 0.028f, 0.0f}, vec3{0.006f, 0.022f, 0.022f}, 0.005f);
    m.st = S(0xC9C1B0, M_CLOTH, 0.92f);
    m.box(vec3{0.0164f, -0.012f, 0.0f}, vec3{0.002f, 0.014f, 0.0045f});
    m.box(vec3{0.0158f, -0.012f, 0.0f}, vec3{0.002f, 0.0045f, 0.014f});
    m.st = S(dark, M_CLOTH, 0.92f);
    m.box(vec3{0.0160f, -0.037f, 0.0f}, vec3{0.0025f, 0.0045f, 0.0215f});
    m.box(vec3{0.0235f, 0.010f, 0.0f}, vec3{0.0025f, 0.0035f, 0.021f});
    m.st = S(0x8D9397, M_METAL, 0.32f, 0.0f, 0.85f);
    m.cyl(vec3{0.023f, 0.020f, 0.0f}, vec3{0.027f, 0.020f, 0.0f}, 0.0032f, 0.0026f, 6, true);

    m.st = S(dark, M_CLOTH, 0.92f);
    auto loopRow = [&](float yc, float base, int n) {
        for (int i = 0; i < n; ++i) {
            float t = -0.48f + 0.96f * (float)i / (float)(n - 1);
            float yy = yc + rng.r(-0.0015f, 0.0015f);
            float th = base + t;
            m.X = tangX(th, yy, rxO(yy), rzO(yy), 0.0035f, rng.r(-0.003f, 0.003f));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0035f, 0.0085f, 0.0140f});
        }
    };
    loopRow(-0.078f, 0.0f, 6);
    loopRow(-0.028f, 0.0f, 6);
    loopRow(0.022f, 0.0f, 6);
    loopRow(-0.078f, PI, 6);
    loopRow(-0.030f, PI, 6);
    loopRow(0.020f, PI, 6);

    auto buckle = [&](float th, float yc) {
        m.X = tangX(th, yc, rxO(yc), rzO(yc), 0.006f, 0.0f);
        m.st = S(0x24272B, M_PLAIN, 0.46f, 0.0f, 0.04f);
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.006f, 0.016f, 0.014f});
        m.st = S(0x1B1D20, M_PLAIN, 0.52f, 0.0f, 0.02f);
        m.box(vec3{0.007f, 0.0f, 0.0f}, vec3{0.004f, 0.008f, 0.010f});
        m.st = S(0x83898D, M_METAL, 0.38f, 0.0f, 0.82f);
        m.box(vec3{0.011f, 0.004f, 0.0f}, vec3{0.0025f, 0.0025f, 0.009f});
    };
    buckle(PI * 0.5f, -0.238f);
    buckle(PI * 0.5f, -0.150f);
    buckle(-PI * 0.5f, -0.238f);
    buckle(-PI * 0.5f, -0.150f);

    float yh = 0.148f;
    m.X = tangX(PI, yh, rxO(yh), rzO(yh), 0.006f, 0.0f);
    m.st = S(dark, M_CLOTH, 0.92f);
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.006f, 0.011f, 0.054f});
    m.box(vec3{0.0f, 0.008f, -0.050f}, vec3{0.008f, 0.021f, 0.010f});
    m.box(vec3{0.0f, 0.008f, 0.050f}, vec3{0.008f, 0.021f, 0.010f});
    m.X = X0;
}
static void dsHelmet(MB &m, unsigned cloth, unsigned dark)
{
  if (NightMesh::append<grid_placed_dsHelmet>(m, 123u, cloth, dark)) return;
    const mat4 X0 = m.X;
    Rng r(123);
    const float ox = 0.116f, oy = 0.141f, oz = 0.098f;
    const float ix = 0.112f, iy = 0.137f, iz = 0.094f;
    const int N = 24, K = 8;
    const float latMax = 1.45f;
    const float rimDrop = 0.004f;

    const float ph1 = r.r(0.0f, TAU), ph2 = r.r(0.0f, TAU), ph3 = r.r(0.0f, TAU);

    auto baseAt = [&](float phi, float lat, float ax, float ay, float az) -> vec3 {
        return vec3{ax * cosf(lat) * cosf(phi), ay * sinf(lat), az * cosf(lat) * sinf(phi)};
    };
    auto nrmAt = [&](vec3 p, float ax, float ay, float az) -> vec3 {
        return norm(vec3{p.x / (ax * ax), p.y / (ay * ay), p.z / (az * az)});
    };
    auto foldVal = [&](float phi, float lat) -> float {
        return 0.55f * sinf(5.0f * phi + ph1 + 1.4f * lat)
             + 0.30f * sinf(3.0f * phi + ph2 - 1.9f * lat)
             + 0.15f * sinf(9.0f * phi + ph3 + 2.0f * lat);
    };
    auto clothP = [&](float phi, float lat, float fw, float extra, float ax, float ay, float az) -> vec3 {
        vec3 p0 = baseAt(phi, lat, ax, ay, az);
        float f = 0.026f * fw * foldVal(phi, lat);
        vec3 p{p0.x * (1.0f + f), p0.y, p0.z * (1.0f + f)};
        return p + nrmAt(p0, ax, ay, az) * extra;
    };
    auto yCut = [&](float phi) -> float {
        float t = cosf(phi);
        return (t >= 0.0f) ? lerp(-0.030f, 0.055f, t) : lerp(-0.030f, -0.035f, -t);
    };
    auto latMinOf = [&](float phi) -> float {
        return asinf(clampf(yCut(phi) / oy, -0.90f, 0.90f));
    };

    vec3 out[9][25], inn[9][25], lip[25];
    float latOArr[25];
    for (int i = 0; i <= N; ++i) {
        float phi = TAU * (float)(i % N) / (float)N;
        float latO = latMinOf(phi);
        latOArr[i] = latO;
        float latI = asinf(clampf((yCut(phi) - rimDrop) / iy, -0.90f, 0.90f));
        for (int k = 0; k <= K; ++k) {
            float fr = (float)k / (float)K;
            float lo = latO + (latMax - latO) * fr;
            float li = latI + (latMax - latI) * fr;
            float w = 0.45f + 0.55f * (1.0f - fr);
            out[k][i] = clothP(phi, lo, w, 0.0f, ox, oy, oz);
            inn[k][i] = clothP(phi, li, w * 0.65f, 0.0f, ix, iy, iz);
        }
        vec3 b = out[0][i];
        lip[i] = vec3{b.x * 1.04f, yCut(phi) - rimDrop, b.z * 1.04f};
    }

    m.st = S(cloth, M_CLOTH, 0.78f);
    for (int i = 0; i < N; ++i) {
        for (int k = 0; k < K; ++k) {
            m.quad(out[k][i], out[k + 1][i], out[k + 1][i + 1], out[k][i + 1]);
        }
        m.quad(lip[i], out[0][i], out[0][i + 1], lip[i + 1]);
    }
    vec3 poleO{0.0f, oy, 0.0f};
    for (int i = 0; i < N; i += 2) {
        m.quad(poleO, out[K][i + 2], out[K][i + 1], out[K][i]);
    }

    m.st = S(dark, M_CLOTH, 0.86f);
    for (int i = 0; i < N; ++i) {
        for (int k = 0; k < K; ++k) {
            m.quad(inn[k][i], inn[k][i + 1], inn[k + 1][i + 1], inn[k + 1][i]);
        }
        m.quad(lip[i], lip[i + 1], inn[0][i + 1], inn[0][i]);
    }
    vec3 poleI{0.0f, iy, 0.0f};
    for (int i = 0; i < N; i += 2) {
        m.quad(poleI, inn[K][i], inn[K][i + 1], inn[K][i + 2]);
    }

    m.st = S(dark, M_RUBBER, 0.78f);
    const float hemD[3] = {0.022f, 0.062f, 0.105f};
    const float hemR[3] = {0.001f, 0.006f, 0.001f};
    vec3 hem[3][25];
    for (int i = 0; i <= N; ++i) {
        float phi = TAU * (float)(i % N) / (float)N;
        for (int q = 0; q < 3; ++q) {
            hem[q][i] = clothP(phi, latOArr[i] + hemD[q], 0.95f, hemR[q], ox, oy, oz);
        }
    }
    for (int i = 0; i < N; ++i) {
        for (int q = 0; q < 2; ++q) {
            m.quad(hem[q][i], hem[q + 1][i], hem[q + 1][i + 1], hem[q][i + 1]);
        }
    }

    const float railD[3] = {0.135f, 0.205f, 0.275f};
    const float railR[3] = {0.001f, 0.0055f, 0.001f};
    m.st = S(dark, M_PLAIN, 0.56f);
    for (int s = 0; s < 2; ++s) {
        float ra = (s == 0) ? 0.78f : -1.86f;
        float rb = (s == 0) ? 1.86f : -0.78f;
        vec3 rail[3][6];
        for (int j = 0; j <= 5; ++j) {
            float phi = lerp(ra, rb, (float)j / 5.0f);
            float lm = latMinOf(phi);
            for (int q = 0; q < 3; ++q) {
                rail[q][j] = clothP(phi, lm + railD[q], 0.93f, railR[q], ox, oy, oz);
            }
        }
        for (int j = 0; j < 5; ++j) {
            for (int q = 0; q < 2; ++q) {
                m.quad(rail[q][j], rail[q + 1][j], rail[q + 1][j + 1], rail[q][j + 1]);
            }
        }
        m.st = S(0x9aa1a6, M_METAL, 0.34f, 0.0f, 0.85f);
        for (int b = 0; b < 3; ++b) {
            int j = (b == 0) ? 1 : ((b == 1) ? 3 : 5);
            float phi = lerp(ra, rb, (float)j / 5.0f);
            float lat = latMinOf(phi) + railD[1];
            vec3 p = rail[1][j];
            vec3 n = nrmAt(baseAt(phi, lat, ox, oy, oz), ox, oy, oz);
            m.cyl(p - n * 0.0008f, p + n * 0.0042f, 0.0026f, 0.0026f, 6, true);
        }
        m.st = S(dark, M_PLAIN, 0.56f);
    }

    m.st = S(0x9aa1a6, M_METAL, 0.36f, 0.0f, 0.82f);
    const float rivPhi[4] = {2.45f, 2.95f, -2.45f, -2.95f};
    for (int q = 0; q < 4; ++q) {
        float phi = rivPhi[q];
        float lat = latMinOf(phi) + 0.185f;
        vec3 p = clothP(phi, lat, 0.92f, 0.003f, ox, oy, oz);
        vec3 n = nrmAt(baseAt(phi, lat, ox, oy, oz), ox, oy, oz);
        m.cyl(p - n * 0.001f, p + n * 0.004f, 0.0030f, 0.0030f, 6, true);
    }

    auto gogP = [&](float phi, float lat, float extra) -> vec3 {
        vec3 p0 = baseAt(phi, lat, ox, oy, oz);
        return p0 + nrmAt(p0, ox, oy, oz) * extra;
    };

    m.st = S(dark, M_PLAIN, 0.48f);
    const float gLat[3] = {0.70f, 0.88f, 1.06f};
    vec3 gf[3][9], gb[3][9];
    for (int q = 0; q < 3; ++q) {
        for (int j = 0; j <= 8; ++j) {
            float phi = lerp(-1.10f, 1.10f, (float)j / 8.0f);
            gf[q][j] = gogP(phi, gLat[q], 0.019f);
            gb[q][j] = gogP(phi, gLat[q], 0.0005f);
        }
    }
    for (int q = 0; q < 2; ++q) {
        for (int j = 0; j < 8; ++j) {
            m.quad(gf[q][j], gf[q + 1][j], gf[q + 1][j + 1], gf[q][j + 1]);
        }
    }
    for (int j = 0; j < 8; ++j) {
        m.quad(gf[0][j], gf[0][j + 1], gb[0][j + 1], gb[0][j]);
        m.quad(gf[2][j], gb[2][j], gb[2][j + 1], gf[2][j + 1]);
    }
    for (int q = 0; q < 2; ++q) {
        m.quad(gf[q][0], gb[q][0], gb[q + 1][0], gf[q + 1][0]);
        m.quad(gf[q][8], gf[q + 1][8], gb[q + 1][8], gb[q][8]);
    }

    m.st = S(0x20343f, M_PLAIN, 0.09f, 0.0f, 0.25f);
    const float lensLat[3] = {0.75f, 0.88f, 1.01f};
    for (int s = -1; s <= 1; s += 2) {
        float la = (s < 0) ? -0.98f : 0.16f;
        float lb = (s < 0) ? -0.16f : 0.98f;
        vec3 lf[3][4], lback[3][4];
        for (int q = 0; q < 3; ++q) {
            for (int j = 0; j <= 3; ++j) {
                float phi = lerp(la, lb, (float)j / 3.0f);
                lf[q][j] = gogP(phi, lensLat[q], 0.022f);
                lback[q][j] = gogP(phi, lensLat[q], 0.019f);
            }
        }
        for (int q = 0; q < 2; ++q) {
            for (int j = 0; j < 3; ++j) {
                m.quad(lf[q][j], lf[q + 1][j], lf[q + 1][j + 1], lf[q][j + 1]);
            }
        }
        for (int j = 0; j < 3; ++j) {
            m.quad(lf[0][j], lf[0][j + 1], lback[0][j + 1], lback[0][j]);
            m.quad(lf[2][j], lback[2][j], lback[2][j + 1], lf[2][j + 1]);
        }
        for (int q = 0; q < 2; ++q) {
            m.quad(lf[q][0], lback[q][0], lback[q + 1][0], lf[q + 1][0]);
            m.quad(lf[q][3], lf[q + 1][3], lback[q + 1][3], lback[q][3]);
        }
    }

    m.st = S(dark, M_RUBBER, 0.80f);
    const float strapLat[3] = {0.80f, 0.88f, 0.96f};
    const float strapR[3] = {0.001f, 0.006f, 0.001f};
    vec3 gs[3][17];
    float gsA = 1.06f, gsB = TAU - 1.06f;
    for (int j = 0; j <= 16; ++j) {
        float phi = lerp(gsA, gsB, (float)j / 16.0f);
        for (int q = 0; q < 3; ++q) {
            gs[q][j] = clothP(phi, strapLat[q], 0.65f, strapR[q], ox, oy, oz);
        }
    }
    for (int j = 0; j < 16; ++j) {
        for (int q = 0; q < 2; ++q) {
            m.quad(gs[q][j], gs[q + 1][j], gs[q + 1][j + 1], gs[q][j + 1]);
        }
    }

    vec3 adjBase = baseAt(PI, 0.88f, ox, oy, oz);
    vec3 adjN = nrmAt(adjBase, ox, oy, oz);
    vec3 adjC = adjBase + adjN * 0.0105f + vec3{r.r(-0.0006f, 0.0006f), r.r(-0.0006f, 0.0006f), 0.0f};
    float adjAng = atan2f(adjN.y, adjN.x);
    m.st = S(dark, M_PLAIN, 0.52f);
    m.X = X0 * mTrans(adjC) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, adjAng));
    m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0050f, 0.0095f, 0.0150f});
    m.X = X0;

    float mntLat = asinf(clampf(0.076f / oy, -0.90f, 0.90f));
    vec3 mBase = baseAt(0.0f, mntLat, ox, oy, oz);
    vec3 mN = nrmAt(mBase, ox, oy, oz);
    float mAng = atan2f(mN.y, mN.x);
    m.st = S(dark, M_METAL, 0.42f, 0.0f, 0.55f);
    m.X = X0 * mTrans(mBase) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, mAng));
    m.cyl(vec3{0.0015f, 0.0f, 0.0f}, vec3{0.0105f, 0.0f, 0.0f}, 0.0235f, 0.0205f, 10, true);
    m.box(vec3{0.0145f, -0.002f, 0.0f}, vec3{0.0040f, 0.0100f, 0.0165f});
    m.box(vec3{0.0145f, -0.004f, 0.0210f}, vec3{0.0035f, 0.0090f, 0.0045f});
    m.cyl(vec3{0.0135f, -0.014f, 0.0225f}, vec3{0.0135f, 0.002f, 0.0225f}, 0.0020f, 0.0020f, 6, true);
    m.st = S(0x9aa1a6, M_METAL, 0.34f, 0.0f, 0.85f);
    for (int sy = -1; sy <= 1; sy += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            float yy = (float)sy * 0.0145f;
            float zz = (float)sz * 0.0135f;
            m.cyl(vec3{0.0090f, yy, zz}, vec3{0.0128f, yy, zz}, 0.0027f, 0.0027f, 6, true);
        }
    }
    m.X = X0;

    auto strapRibbon = [&](vec3 a, vec3 b, vec3 c, vec3 d) {
        vec3 p[4] = {a, b, c, d};
        vec3 t[4], nn[4], w[4];
        t[0] = norm(p[1] - p[0]);
        t[1] = norm(norm(p[2] - p[1]) + norm(p[1] - p[0]));
        t[2] = norm(norm(p[3] - p[2]) + norm(p[2] - p[1]));
        t[3] = norm(p[3] - p[2]);
        for (int k = 0; k < 4; ++k) {
            vec3 nr = norm(vec3{p[k].x / 0.0100f, p[k].y / 0.015625f, p[k].z / 0.006724f});
            vec3 q = nr - t[k] * dot(nr, t[k]);
            nn[k] = norm(q);
            w[k] = norm(cross(nn[k], t[k]));
        }
        const float hw = 0.0080f, ht = 0.0016f;
        vec3 Ao[4], Bo[4], Ai[4], Bi[4];
        for (int k = 0; k < 4; ++k) {
            vec3 po = p[k] + nn[k] * ht;
            vec3 pi = p[k] - nn[k] * ht;
            Ao[k] = po - w[k] * hw;
            Bo[k] = po + w[k] * hw;
            Ai[k] = pi - w[k] * hw;
            Bi[k] = pi + w[k] * hw;
        }
        for (int k = 0; k < 3; ++k) {
            m.quad(Ao[k], Ao[k + 1], Bo[k + 1], Bo[k]);
            m.quad(Ai[k], Bi[k], Bi[k + 1], Ai[k + 1]);
            m.quad(Ao[k], Ai[k], Ai[k + 1], Ao[k + 1]);
            m.quad(Bo[k], Bo[k + 1], Bi[k + 1], Bi[k]);
        }
    };

    for (int s = -1; s <= 1; s += 2) {
        float phi = (s > 0) ? 1.32f : -1.32f;
        float lat = latMinOf(phi) + 0.035f;
        vec3 cp = clothP(phi, lat, 0.95f, 0.004f, ox, oy, oz);
        vec3 cn = nrmAt(baseAt(phi, lat, ox, oy, oz), ox, oy, oz);
        m.X = X0;
        m.st = S(dark, M_METAL, 0.48f, 0.0f, 0.45f);
        m.box(cp, vec3{0.0105f, 0.0055f, 0.0105f});
        m.st = S(0x9aa1a6, M_METAL, 0.34f, 0.0f, 0.85f);
        m.cyl(cp + cn * 0.0070f, cp + cn * 0.0115f, 0.0028f, 0.0028f, 6, true);
        vec3 A = cp + vec3{0.0015f, -0.0055f, (float)s * 0.0010f};
        float sl = r.r(-0.0012f, 0.0012f);
        vec3 B{0.046f + sl, -0.055f, (float)s * 0.0725f};
        vec3 C{0.0635f - sl * 0.5f, -0.0905f, (float)s * 0.0370f};
        vec3 D{0.075f, -0.115f, 0.0f};
        m.st = S(dark, M_CLOTH, 0.84f);
        strapRibbon(A, B, C, D);
    }

    m.st = S(dark, M_METAL, 0.42f, 0.0f, 0.50f);
    m.box(vec3{0.075f, -0.114f, 0.0f}, vec3{0.0075f, 0.0050f, 0.0110f});
    m.st = S(dark, M_RUBBER, 0.86f);
    m.box(vec3{0.074f, -0.1205f, 0.0f}, vec3{0.0160f, 0.0055f, 0.0210f});

    m.st = S(cloth, M_CLOTH, 0.80f);
    for (int s = -1; s <= 1; s += 2) {
        float phi = (s > 0) ? 2.35f : -2.35f;
        float lm = latMinOf(phi);
        vec3 tp[4];
        for (int k = 0; k < 4; ++k) {
            float lat = lm + 0.24f + (float)k * 0.16f;
            tp[k] = clothP(phi, lat, 0.85f, 0.0035f, ox, oy, oz);
        }
        m.tube(std::vector<vec3>{tp[0], tp[1], tp[2], tp[3]}, 0.0022f, 5);
    }

    m.X = X0;
}
static void dsPack(MB &m, unsigned cloth, unsigned dark) {
  if (NightMesh::append<grid_placed_dsPack>(m, 123u, cloth, dark)) return;
    const mat4 X0 = m.X;
    auto V = [](float x, float y, float z) -> vec3 { return vec3{x, y, z}; };
    const vec3 Z3 = V(0.0f, 0.0f, 0.0f);
    Rng rng(7331);

    auto shade = [](unsigned c, float f) -> unsigned {
        float r = (float)((c >> 16) & 255) * f;
        float g = (float)((c >> 8) & 255) * f;
        float b = (float)(c & 255) * f;
        r = clampf(r, 0.0f, 255.0f);
        g = clampf(g, 0.0f, 255.0f);
        b = clampf(b, 0.0f, 255.0f);
        return ((unsigned)r << 16) | ((unsigned)g << 8) | (unsigned)b;
    };

    const unsigned C2 = shade(cloth, 0.86f);
    const unsigned C3 = shade(cloth, 0.78f);
    const unsigned C4 = shade(cloth, 1.10f);
    const unsigned D2 = shade(dark, 1.30f);
    const unsigned PLA = 0x262a2c;
    const unsigned MET = 0x767b7e;

    auto qz = [&](float a) { return qaxis(V(0.0f, 0.0f, 1.0f), a); };
    auto qx = [&](float a) { return qaxis(V(1.0f, 0.0f, 0.0f), a); };

    auto ribbon = [&](const std::vector<vec3> &P, float hw, float ht) {
        for (size_t i = 0; i + 1 < P.size(); ++i) {
            vec3 p = P[i], q = P[i + 1];
            vec3 d = q - p;
            vec3 t2 = norm(V(d.x, d.y, 0.0f));
            vec3 n = V(-t2.y, t2.x, 0.0f);
            vec3 W = V(0.0f, 0.0f, hw);
            vec3 N = n * ht;
            m.quad(p - W + N, p + W + N, q + W + N, q - W + N);
            m.quad(q - W - N, q + W - N, p + W - N, p - W - N);
            m.quad(p + W + N, p + W - N, q + W - N, q + W + N);
            m.quad(p - W - N, p - W + N, q - W + N, q - W - N);
        }
    };

    struct Sl { float y, hy, hx, hz; };
    const Sl sl[6] = {
        { -0.245f, 0.050f, 0.076f, 0.130f },
        { -0.170f, 0.046f, 0.090f, 0.150f },
        { -0.092f, 0.046f, 0.102f, 0.162f },
        { -0.012f, 0.046f, 0.104f, 0.163f },
        {  0.066f, 0.046f, 0.095f, 0.153f },
        {  0.138f, 0.042f, 0.078f, 0.136f }
    };
    m.X = X0;
    for (int i = 0; i < 6; ++i) {
        float jy = rng.r(-0.003f, 0.003f);
        float jz = rng.r(-0.0025f, 0.0025f);
        float jw = rng.r(-0.003f, 0.002f);
        float jx = rng.r(-0.002f, 0.002f);
        m.st = S(shade(cloth, (i % 2) ? 0.93f : 0.96f), M_CLOTH, 0.93f);
        m.roundBox(V(-0.16f - sl[i].hx + 0.008f + jx, sl[i].y + jy, jz),
                   V(sl[i].hx, sl[i].hy, sl[i].hz + jw), 0.036f);
    }

    m.st = S(C2, M_CLOTH, 0.95f);
    m.X = X0;
    m.roundBox(V(-0.165f, -0.020f, 0.0f), V(0.014f, 0.235f, 0.132f), 0.010f);
    m.st = S(C3, M_CLOTH, 0.94f);
    m.X = X0;
    m.box(V(-0.154f, -0.010f, 0.075f), V(0.008f, 0.195f, 0.036f));
    m.box(V(-0.154f, -0.010f, -0.075f), V(0.008f, 0.195f, 0.036f));

    m.st = S(C2, M_CLOTH, 0.90f);
    m.X = X0;
    m.roundBox(V(-0.265f, 0.193f, 0.0f), V(0.105f, 0.035f, 0.150f), 0.028f);
    m.st = S(C3, M_CLOTH, 0.88f);
    m.X = X0 * mTrans(V(-0.295f, 0.2286f, 0.0f));
    m.box(Z3, V(0.022f, 0.002f, 0.038f));

    m.st = S(C2, M_CLOTH, 0.90f);
    m.X = X0 * mTrans(V(-0.364f, 0.115f, 0.0f)) * mQuat(qz(0.10f));
    m.roundBox(Z3, V(0.015f, 0.088f, 0.142f), 0.012f);

    m.st = S(dark, M_CLOTH, 0.88f);
    for (int s = -1; s <= 1; s += 2) {
        float z = 0.072f * (float)s;
        std::vector<vec3> P = {
            V(-0.225f, 0.2305f, z), V(-0.315f, 0.2310f, z),
            V(-0.350f, 0.2265f, z), V(-0.372f, 0.2140f, z),
            V(-0.388f, 0.1960f, z), V(-0.390f, 0.1700f, z),
            V(-0.385f, 0.1250f, z), V(-0.379f, 0.0700f, z),
            V(-0.3745f, 0.0260f, z)
        };
        m.X = X0;
        ribbon(P, 0.014f, 0.0035f);
        m.st = S(PLA, M_PLAIN, 0.55f);
        m.X = X0 * mTrans(V(-0.364f, 0.115f, 0.0f)) * mQuat(qz(0.10f));
        m.box(V(-0.023f, -0.040f, z), V(0.009f, 0.014f, 0.019f));
        m.st = S(MET, M_METAL, 0.42f, 0.0f, 0.8f);
        m.box(V(-0.031f, -0.040f, z), V(0.003f, 0.009f, 0.011f));
        m.st = S(dark, M_CLOTH, 0.88f);
    }

    m.st = S(C2, M_CLOTH, 0.92f);
    m.X = X0;
    m.roundBox(V(-0.338f, -0.100f, 0.0f), V(0.040f, 0.105f, 0.122f), 0.030f);

    m.st = S(C3, M_CLOTH, 0.90f);
    m.X = X0 * mTrans(V(-0.376f, -0.008f, 0.0f)) * mQuat(qz(-0.42f));
    m.box(Z3, V(0.011f, 0.022f, 0.124f));

    for (int s = -1; s <= 1; s += 2) {
        float z = 0.070f * (float)s;
        m.st = S(dark, M_CLOTH, 0.88f);
        m.X = X0;
        m.box(V(-0.380f, -0.060f, z), V(0.005f, 0.055f, 0.011f));
        m.st = S(PLA, M_PLAIN, 0.55f);
        m.box(V(-0.388f, -0.045f, z), V(0.008f, 0.014f, 0.016f));
        m.st = S(MET, M_METAL, 0.42f, 0.0f, 0.8f);
        m.box(V(-0.395f, -0.045f, z), V(0.0025f, 0.009f, 0.010f));
    }

    m.st = S(dark, M_CLOTH, 0.88f);
    m.X = X0;
    m.box(V(-0.379f, -0.135f, 0.0f), V(0.005f, 0.009f, 0.085f));
    m.box(V(-0.379f, -0.165f, 0.0f), V(0.005f, 0.009f, 0.085f));

    for (int s = -1; s <= 1; s += 2) {
        m.st = S(C2, M_CLOTH, 0.92f);
        m.X = X0;
        m.roundBox(V(-0.262f, -0.128f, (float)s * 0.142f),
                   V(0.072f, 0.082f, 0.030f), 0.022f);
    }

    m.st = S(C3, M_CLOTH, 0.90f);
    m.X = X0 * mTrans(V(-0.262f, -0.040f, 0.143f)) * mQuat(qx(0.12f));
    m.box(Z3, V(0.074f, 0.013f, 0.030f));
    m.st = S(dark, M_CLOTH, 0.88f);
    m.X = X0;
    m.box(V(-0.262f, -0.085f, 0.171f), V(0.010f, 0.050f, 0.005f));
    m.st = S(PLA, M_PLAIN, 0.55f);
    m.box(V(-0.262f, -0.062f, 0.175f), V(0.015f, 0.012f, 0.007f));

    m.st = S(C4, M_CLOTH, 0.90f);
    m.X = X0;
    m.cyl(V(-0.264f, -0.200f, -0.146f), V(-0.264f, -0.025f, -0.146f), 0.030f, 0.030f, 12, true);
    m.cyl(V(-0.264f, -0.025f, -0.146f), V(-0.264f, -0.008f, -0.146f), 0.030f, 0.016f, 12, false);
    m.cyl(V(-0.264f, -0.010f, -0.146f), V(-0.264f, 0.008f, -0.146f), 0.012f, 0.012f, 8, false);
    m.st = S(PLA, M_PLAIN, 0.55f);
    m.cyl(V(-0.264f, 0.006f, -0.146f), V(-0.264f, 0.022f, -0.146f), 0.017f, 0.017f, 10, true);
    m.st = S(dark, M_CLOTH, 0.88f);
    m.cyl(V(-0.264f, -0.044f, -0.146f), V(-0.264f, -0.034f, -0.146f), 0.0325f, 0.0325f, 12, false);
    m.st = S(PLA, M_PLAIN, 0.55f);
    m.X = X0;
    m.box(V(-0.264f, -0.039f, -0.181f), V(0.012f, 0.008f, 0.006f));

    m.st = S(shade(cloth, 0.74f), M_RUBBER, 0.82f);
    m.X = X0;
    m.cyl(V(-0.275f, -0.293f, -0.158f), V(-0.275f, -0.293f, 0.158f), 0.046f, 0.046f, 16, true);
    m.st = S(C4, M_CLOTH, 0.90f);
    m.cyl(V(-0.275f, -0.293f, 0.158f), V(-0.275f, -0.293f, 0.165f), 0.034f, 0.034f, 12, true);
    m.cyl(V(-0.275f, -0.293f, -0.158f), V(-0.275f, -0.293f, -0.165f), 0.034f, 0.034f, 12, true);
    m.st = S(C3, M_CLOTH, 0.92f);
    m.cyl(V(-0.275f, -0.293f, 0.165f), V(-0.275f, -0.293f, 0.169f), 0.017f, 0.017f, 10, true);
    m.cyl(V(-0.275f, -0.293f, -0.165f), V(-0.275f, -0.293f, -0.169f), 0.017f, 0.017f, 10, true);
    for (int s = 1; s >= -1; s -= 2) {
        float az = 0.070f * (float)s, bz = az + 0.015f * (float)s;
        m.st = S(dark, M_CLOTH, 0.88f);
        m.cyl(V(-0.275f, -0.293f, az), V(-0.275f, -0.293f, bz), 0.0488f, 0.0488f, 16, false);
        m.st = S(PLA, M_PLAIN, 0.55f);
        m.X = X0;
        m.box(V(-0.326f, -0.286f, 0.0775f * (float)s), V(0.007f, 0.012f, 0.010f));
    }

    for (int s = -1; s <= 1; s += 2) {
        m.st = S(dark, M_CLOTH, 0.88f);
        m.X = X0;
        m.box(V(-0.268f, 0.028f, (float)s * 0.160f), V(0.064f, 0.011f, 0.006f));
        m.st = S(PLA, M_PLAIN, 0.55f);
        m.box(V(-0.330f, 0.028f, (float)s * 0.163f), V(0.013f, 0.016f, 0.008f));
    }

    for (int s = -1; s <= 1; s += 2) {
        float sg = (float)s;
        std::vector<vec3> P = {
            V(-0.155f, 0.152f, sg * 0.085f), V(-0.112f, 0.210f, sg * 0.096f),
            V(-0.050f, 0.230f, sg * 0.103f), V(0.015f, 0.228f, sg * 0.108f),
            V(0.072f, 0.186f, sg * 0.111f), V(0.106f, 0.122f, sg * 0.112f),
            V(0.123f, 0.050f, sg * 0.111f), V(0.130f, -0.020f, sg * 0.110f)
        };
        m.st = S(dark, M_CLOTH, 0.88f);
        m.X = X0;
        ribbon(P, 0.024f, 0.007f);

        m.st = S(D2, M_CLOTH, 0.86f);
        m.X = X0;
        m.box(V(-0.162f, 0.150f, sg * 0.086f), V(0.020f, 0.034f, 0.030f));
        m.st = S(MET, M_METAL, 0.42f, 0.0f, 0.8f);
        m.box(V(-0.141f, 0.163f, sg * 0.086f), V(0.004f, 0.005f, 0.005f));

        m.st = S(PLA, M_PLAIN, 0.55f);
        m.X = X0 * mTrans(V(0.132f, 0.004f, sg * 0.110f)) * mQuat(qz(-0.10f));
        m.box(Z3, V(0.010f, 0.024f, 0.028f));
        m.st = S(MET, M_METAL, 0.42f, 0.0f, 0.8f);
        m.box(V(0.009f, 0.0f, 0.0f), V(0.004f, 0.017f, 0.019f));

        m.st = S(dark, M_CLOTH, 0.90f);
        m.X = X0 * mTrans(V(0.132f, -0.045f, sg * 0.110f)) * mQuat(qz(0.05f));
        m.box(Z3, V(0.005f, 0.030f, 0.019f));
    }

    m.st = S(dark, M_CLOTH, 0.88f);
    m.X = X0;
    m.box(V(0.127f, 0.060f, 0.0f), V(0.004f, 0.011f, 0.102f));
    m.st = S(PLA, M_PLAIN, 0.55f);
    m.box(V(0.133f, 0.060f, 0.0f), V(0.006f, 0.015f, 0.017f));

    m.st = S(dark, M_CLOTH, 0.88f);
    m.X = X0;
    m.tube(std::vector<vec3>{
        V(-0.198f, 0.216f, -0.060f), V(-0.198f, 0.226f, -0.038f),
        V(-0.198f, 0.229f, 0.0f), V(-0.198f, 0.226f, 0.038f),
        V(-0.198f, 0.216f, 0.060f)
    }, 0.010f, 8);

    m.X = X0;
}
