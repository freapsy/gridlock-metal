// What people wear on head and back, seen from close by: cap, felt hat, backpack. Made in one grey at the origin; people.h dyes them per person.
static void dsBaseballCap(MB &m, unsigned farbe) {
  if (NightMesh::append<grid_placed_dsBaseballCap>(m, 123u, farbe)) return;
    const mat4 X0 = m.X;
    const float RX = 0.1085f, RY = 0.112f, RZ = 0.1085f;
    const float IRX = 0.104f, IRY = 0.1075f, IRZ = 0.104f;
    const float PHIT = 0.055f, BD = 0.004f, TH = 0.004f;

    auto shade = [](unsigned c, float f) -> unsigned {
        int r = (int)clampf((float)((c >> 16) & 255u) * f, 0.f, 255.f);
        int g = (int)clampf((float)((c >> 8) & 255u) * f, 0.f, 255.f);
        int b = (int)clampf((float)(c & 255u) * f, 0.f, 255.f);
        return ((unsigned)r << 16) | ((unsigned)g << 8) | (unsigned)b;
    };
    auto mixc = [](unsigned a, unsigned b, float t) -> unsigned {
        int ar = (a >> 16) & 255, ag = (a >> 8) & 255, ab = a & 255;
        int br = (b >> 16) & 255, bg = (b >> 8) & 255, bb = b & 255;
        int r = (int)(ar + (br - ar) * t + 0.5f);
        int g = (int)(ag + (bg - ag) * t + 0.5f);
        int bl = (int)(ab + (bb - ab) * t + 0.5f);
        return ((unsigned)r << 16) | ((unsigned)g << 8) | (unsigned)bl;
    };
    auto edgeY = [&](float th) -> float {
        float d = fabsf(th - PI);
        float t = clampf((0.52f - d) / 0.18f, 0.f, 1.f);
        float bump = 0.036f * (t * t * (3.f - 2.f * t));
        return 0.004f + 0.026f * cosf(th) + bump;
    };
    auto ellP = [](float th, float phi, float rx, float ry, float rz) -> vec3 {
        float s = sinf(phi), c = cosf(phi);
        return vec3{rx * s * cosf(th), ry * c, rz * s * sinf(th)};
    };
    auto crownP = [&](float th, float t, float ul, float amp) -> vec3 {
        float phib = acosf(clampf(edgeY(th) / RY, -1.f, 1.f));
        float phi = phib + (PHIT - phib) * t;
        vec3 p = ellP(th, phi, RX, RY, RZ);
        float bul = 1.f + amp * sinf(PI * ul) * sinf(PI * t);
        p.x *= bul;
        p.z *= bul;
        return p;
    };
    auto innerP = [&](float th, float t) -> vec3 {
        float phib = acosf(clampf((edgeY(th) - BD) / IRY, -1.f, 1.f));
        float phi = phib + (PHIT - phib) * t;
        return ellP(th, phi, IRX, IRY, IRZ);
    };
    auto ellN = [&](vec3 p) -> vec3 {
        return norm(vec3{p.x / (RX * RX), p.y / (RY * RY), p.z / (RZ * RZ)});
    };
    float cp0 = clampf(edgeY(0.f) / RY, -1.f, 1.f);
    float xtip = RX * sqrtf(1.f - cp0 * cp0) + 0.075f;
    auto brimP = [&](float v, float u) -> vec3 {
        float th = v * (PI / 3.f);
        float yb = edgeY(th);
        float cp = clampf(yb / RY, -1.f, 1.f);
        float sp = sqrtf(1.f - cp * cp);
        vec3 base{RX * sp * cosf(th), yb, RZ * sp * sinf(th)};
        float av = fabsf(v);
        float xf = xtip - 0.056f * powf(av, 2.4f);
        float zf = 0.084f * v * (1.f - 0.05f * v * v);
        float x = base.x + (xf - base.x) * u;
        float z = base.z + (zf - base.z) * u + (v >= 0.f ? 1.f : -1.f) * 0.0055f * sinf(PI * u) * (1.f - v * v);
        float y = base.y - 0.030f * powf(u, 1.55f) - 0.014f * v * v * u;
        return vec3{x, y, z};
    };
    auto brimB = [&](float v, float u) -> vec3 {
        vec3 p = brimP(v, u);
        p.y -= TH;
        return p;
    };

    Rng rng(123);
    float pf[6];
    for (int k = 0; k < 6; ++k) pf[k] = rng.r(0.016f, 0.026f);

    const int NP = 6, NC = 5, NR = 6;
    for (int k = 0; k < NP; ++k) {
        m.st = S(farbe, M_CLOTH, 0.84f);
        float th0 = k * (PI / 3.f), th1 = th0 + PI / 3.f;
        for (int i = 0; i < NC; ++i) {
            float u0 = (float)i / NC, u1 = (float)(i + 1) / NC;
            float thA = th0 + (th1 - th0) * u0, thB = th0 + (th1 - th0) * u1;
            for (int j = 0; j < NR; ++j) {
                float t0 = (float)j / NR, t1 = (float)(j + 1) / NR;
                m.quad(crownP(thA, t0, u0, pf[k]), crownP(thA, t1, u0, pf[k]),
                       crownP(thB, t1, u1, pf[k]), crownP(thB, t0, u1, pf[k]));
            }
        }
    }

    m.st = S(shade(farbe, 0.30f), M_CLOTH, 0.90f);
    for (int i = 0; i < 24; ++i) {
        float th0 = TAU * (float)i / 24.f, th1 = TAU * (float)(i + 1) / 24.f;
        for (int j = 0; j < 4; ++j) {
            float t0 = (float)j / 4.f, t1 = (float)(j + 1) / 4.f;
            m.quad(innerP(th0, t0), innerP(th1, t0), innerP(th1, t1), innerP(th0, t1));
        }
    }
    m.cyl(vec3{0.f, 0.1068f, 0.f}, vec3{0.f, 0.1092f, 0.f}, 0.0086f, 0.0086f, 10, true);

    m.st = S(shade(farbe, 0.60f), M_CLOTH, 0.80f);
    for (int k = 0; k < NP; ++k) {
        float th = k * (PI / 3.f);
        std::vector<vec3> pts;
        for (int j = 0; j < 6; ++j) {
            float t = (float)j / 5.f;
            vec3 p = crownP(th, t, 0.f, pf[k]);
            pts.push_back(p + ellN(p) * 0.0006f);
        }
        m.tube(pts, 0.0016f, 6);
    }

    m.st = S(shade(farbe, 0.88f), M_CLOTH, 0.82f);
    const int NB = 24;
    for (int i = 0; i < NB; ++i) {
        float th0 = TAU * (float)i / NB, th1 = TAU * (float)(i + 1) / NB;
        vec3 pe0 = crownP(th0, 0.f, 0.f, 0.f), pe1 = crownP(th1, 0.f, 0.f, 0.f);
        vec3 pb0{pe0.x * 1.008f, edgeY(th0) - BD, pe0.z * 1.008f};
        vec3 pb1{pe1.x * 1.008f, edgeY(th1) - BD, pe1.z * 1.008f};
        vec3 ib0 = innerP(th0, 0.f), ib1 = innerP(th1, 0.f);
        m.quad(pb0, pe0, pe1, pb1);
        m.quad(pb0, pb1, ib1, ib0);
    }

    const int NV = 16, NU = 5;
    m.st = S(farbe, M_CLOTH, 0.80f);
    for (int i = 0; i < NV; ++i) {
        float v0 = -1.f + 2.f * (float)i / NV, v1 = -1.f + 2.f * (float)(i + 1) / NV;
        for (int j = 0; j < NU; ++j) {
            float u0 = (float)j / NU, u1 = (float)(j + 1) / NU;
            m.quad(brimP(v0, u0), brimP(v1, u0), brimP(v1, u1), brimP(v0, u1));
        }
    }
    m.st = S(shade(farbe, 0.75f), M_CLOTH, 0.88f);
    for (int i = 0; i < NV; ++i) {
        float v0 = -1.f + 2.f * (float)i / NV, v1 = -1.f + 2.f * (float)(i + 1) / NV;
        for (int j = 0; j < NU; ++j) {
            float u0 = (float)j / NU, u1 = (float)(j + 1) / NU;
            m.quad(brimB(v0, u0), brimB(v0, u1), brimB(v1, u1), brimB(v1, u0));
        }
    }
    m.st = S(shade(farbe, 0.70f), M_CLOTH, 0.82f);
    for (int i = 0; i < NV; ++i) {
        float v0 = -1.f + 2.f * (float)i / NV, v1 = -1.f + 2.f * (float)(i + 1) / NV;
        m.quad(brimP(v0, 1.f), brimP(v1, 1.f), brimB(v1, 1.f), brimB(v0, 1.f));
    }
    for (int j = 0; j < NU; ++j) {
        float u0 = (float)j / NU, u1 = (float)(j + 1) / NU;
        m.quad(brimP(1.f, u0), brimB(1.f, u0), brimB(1.f, u1), brimP(1.f, u1));
        m.quad(brimP(-1.f, u0), brimP(-1.f, u1), brimB(-1.f, u1), brimB(-1.f, u0));
    }

    int lum = (int)((((farbe >> 16) & 255u) * 3u + ((farbe >> 8) & 255u) * 6u + (farbe & 255u)) / 10u);
    unsigned threadCol = (lum > 150) ? mixc(farbe, 0x2A2521u, 0.55f) : mixc(farbe, 0xEFE9D6u, 0.60f);
    m.st = S(threadCol, M_CLOTH, 0.70f);
    const float srows[3] = {0.66f, 0.78f, 0.88f};
    for (int row = 0; row < 3; ++row) {
        float u = srows[row];
        for (int k = 0; k < 16; ++k) {
            float vc = -0.86f + 1.72f * (k + 0.5f) / 16.f;
            vec3 c0 = brimP(vc, u);
            vec3 tv = norm(brimP(vc + 0.02f, u) - brimP(vc - 0.02f, u));
            vec3 tu = norm(brimP(vc, u + 0.02f) - brimP(vc, u - 0.02f));
            vec3 n = norm(cross(tv, tu));
            vec3 c = c0 + n * 0.0005f;
            float hl = 0.0024f + 0.0006f * rng.r(0.f, 1.f);
            vec3 a = c - tv * hl - tu * 0.00045f;
            vec3 b = c + tv * hl - tu * 0.00045f;
            vec3 cc = c + tv * hl + tu * 0.00045f;
            vec3 d = c - tv * hl + tu * 0.00045f;
            m.quad(a, b, cc, d);
        }
    }

    m.st = S(0x1B1512u, M_METAL, 0.50f, 0.f, 0.65f);
    for (int k = 0; k < 6; ++k) {
        for (int e = 0; e < 2; ++e) {
            float ul = (e == 0) ? 0.30f : 0.70f;
            float th = (k + ul) * (PI / 3.f);
            vec3 p = crownP(th, 0.36f, ul, pf[k]);
            vec3 n = ellN(p);
            m.cyl(p - n * 0.0006f, p + n * 0.0015f, 0.0040f, 0.0033f, 8, true);
        }
    }

    m.st = S(shade(farbe, 0.80f), M_CLOTH, 0.82f);
    m.ball(vec3{0.f, 0.1152f, 0.f}, vec3{0.0092f, 0.0052f, 0.0092f}, 10, 5);

    const int NS = 10;
    const float sA0 = PI - 0.43f, sA1 = PI + 0.43f;
    const float ysT = 0.003f, ysB = -0.012f;
    const float rO = 0.1120f, rI = 0.1090f;
    m.st = S(shade(farbe, 0.80f), M_CLOTH, 0.78f);
    for (int i = 0; i < NS; ++i) {
        float aa = sA0 + (sA1 - sA0) * (float)i / NS;
        float ab = sA0 + (sA1 - sA0) * (float)(i + 1) / NS;
        vec3 obA{rO * cosf(aa), ysB, rO * sinf(aa)}, otA{rO * cosf(aa), ysT, rO * sinf(aa)};
        vec3 obB{rO * cosf(ab), ysB, rO * sinf(ab)}, otB{rO * cosf(ab), ysT, rO * sinf(ab)};
        vec3 ibA{rI * cosf(aa), ysB, rI * sinf(aa)}, itA{rI * cosf(aa), ysT, rI * sinf(aa)};
        vec3 ibB{rI * cosf(ab), ysB, rI * sinf(ab)}, itB{rI * cosf(ab), ysT, rI * sinf(ab)};
        m.quad(obA, otA, otB, obB);
        m.quad(otA, itA, itB, otB);
        m.quad(obA, obB, ibB, ibA);
        if (i == 0) m.quad(obA, ibA, itA, otA);
        if (i == NS - 1) m.quad(obB, otB, itB, ibB);
    }

    const int NT = 4;
    float ta0 = PI - 0.29f, ta1 = PI - 0.06f;
    float rT = rO + 0.0022f, rTi = rO - 0.0008f;
    float tyT = ysT - 0.0008f, tyB = ysB + 0.0008f;
    m.st = S(shade(farbe, 0.86f), M_CLOTH, 0.78f);
    for (int i = 0; i < NT; ++i) {
        float aa = ta0 + (ta1 - ta0) * (float)i / NT;
        float ab = ta0 + (ta1 - ta0) * (float)(i + 1) / NT;
        vec3 obA{rT * cosf(aa), tyB, rT * sinf(aa)}, otA{rT * cosf(aa), tyT, rT * sinf(aa)};
        vec3 obB{rT * cosf(ab), tyB, rT * sinf(ab)}, otB{rT * cosf(ab), tyT, rT * sinf(ab)};
        vec3 ibA{rTi * cosf(aa), tyB, rTi * sinf(aa)}, itA{rTi * cosf(aa), tyT, rTi * sinf(aa)};
        vec3 ibB{rTi * cosf(ab), tyB, rTi * sinf(ab)}, itB{rTi * cosf(ab), tyT, rTi * sinf(ab)};
        m.quad(obA, otA, otB, obB);
        m.quad(otA, itA, itB, otB);
        m.quad(obA, obB, ibB, ibA);
        if (i == 0) m.quad(obA, ibA, itA, otA);
        if (i == NT - 1) m.quad(obB, otB, itB, ibB);
    }

    m.st = S(0x6C665Cu, M_METAL, 0.50f, 0.f, 0.88f);
    m.roundBox(vec3{-0.1132f, -0.0045f, 0.f}, vec3{0.0026f, 0.0085f, 0.0115f}, 0.0016f);
    m.st = S(shade(farbe, 0.55f), M_CLOTH, 0.86f);
    m.box(vec3{-0.1160f, -0.0045f, 0.f}, vec3{0.0006f, 0.0042f, 0.0074f});

    float sa = PI - 0.21f;
    vec3 sn{cosf(sa), 0.f, sinf(sa)};
    float rSB = rT - 0.0010f, rST = rT + 0.0014f;
    m.st = S(0x7C7569u, M_METAL, 0.50f, 0.f, 0.85f);
    m.cyl(vec3{sn.x * rSB, -0.0045f, sn.z * rSB}, vec3{sn.x * rST, -0.0045f, sn.z * rST}, 0.0023f, 0.0018f, 8, true);

    m.X = X0;
}
static void dsFedora(MB &m, unsigned farbe) {
  if (NightMesh::append<grid_placed_dsFedora>(m, 123u, farbe)) return;
    const mat4 X0 = m.X;
    m.X = mat4();
    Rng rng(123);
    const int N = 48;
    const float ax = 1.04f, az = 0.99f;
    const float ph1 = rng.r(0.f, TAU), ph2 = rng.r(0.f, TAU), ph3 = rng.r(0.f, TAU);
    const float wobA = rng.r(0.0005f, 0.0011f);
    const float brimA = rng.r(0.0008f, 0.0016f);
    const float thP = 0.72f + rng.r(-0.02f, 0.02f);
    unsigned br = ((((farbe >> 16) & 255u) * 40u + 30u) / 100u) + 16u;
    unsigned bg = ((((farbe >> 8) & 255u) * 35u + 20u) / 100u) + 10u;
    unsigned bb = (((farbe & 255u) * 30u + 16u) / 100u) + 6u;
    const unsigned bandCol = (br << 16) | (bg << 8) | bb;
    auto smooth = [](float a, float b, float x) {
        float t = clampf((x - a) / (b - a), 0.f, 1.f);
        return t * t * (3.f - 2.f * t);
    };
    const int NS = 6;
    const float yS[NS] = {0.055f, 0.075f, 0.095f, 0.113f, 0.132f, 0.150f};
    const float rS[NS] = {0.102f, 0.1023f, 0.101f, 0.099f, 0.0965f, 0.0945f};
    auto crownR = [&](float y) {
        if (y <= yS[0]) return rS[0];
        for (int i = 1; i < NS; ++i) {
            if (y <= yS[i]) {
                float t = (y - yS[i - 1]) / (yS[i] - yS[i - 1]);
                return rS[i - 1] + (rS[i] - rS[i - 1]) * t;
            }
        }
        return rS[NS - 1];
    };
    auto topY = [&](float R) {
        return 0.150f + 0.020f * (1.f - smooth(0.072f, 0.0945f, R));
    };
    auto crownPt = [&](float th, float Rn, float yB, bool crease) {
        float d1 = fabsf(th - thP), d2 = fabsf(th - (TAU - thP));
        float dt = d1 < d2 ? d1 : d2;
        float pinchTheta = expf(-(dt * dt) / (0.33f * 0.33f));
        float vw = smooth(0.085f, 0.108f, yB) * (1.f - 0.32f * smooth(0.150f, 0.172f, yB));
        float pinch = 1.f - 0.105f * pinchTheta * vw;
        float wob = 1.f + wobA * sinf(2.f * th + ph1) * smooth(0.075f, 0.125f, yB);
        float x = Rn * ax * cosf(th) * pinch * wob;
        float z = Rn * az * sinf(th) * pinch * wob;
        float y = yB;
        if (crease) {
            float cf = 1.f - smooth(0.070f, 0.0945f, Rn);
            float zq = z / 0.0245f;
            y -= 0.020f * cf * expf(-zq * zq);
        }
        return vec3{x, y, z};
    };

    m.st = S(farbe, M_CLOTH, 0.86f);
    std::vector<std::vector<vec3>> rg;
    for (int j = 0; j < NS; ++j) {
        std::vector<vec3> row(N);
        for (int i = 0; i < N; ++i) row[i] = crownPt(i * TAU / N, rS[j], yS[j], false);
        rg.push_back(row);
    }
    const float capR[4] = {0.0860f, 0.0671f, 0.0428f, 0.0198f};
    for (int k = 0; k < 4; ++k) {
        float R = capR[k], yB = topY(R);
        std::vector<vec3> row(N);
        for (int i = 0; i < N; ++i) row[i] = crownPt(i * TAU / N, R, yB, true);
        rg.push_back(row);
    }
    vec3 pole{0.f, 0.150f, 0.f};
    for (int j = 0; j + 1 < (int)rg.size(); ++j) {
        for (int i = 0; i < N; ++i) {
            int i1 = (i + 1) % N;
            m.quad(rg[j][i], rg[j + 1][i], rg[j + 1][i1], rg[j][i1]);
        }
    }
    vec3 ctrBot{0.f, 0.055f, 0.f};
    for (int i = 0; i < N; ++i) {
        int i1 = (i + 1) % N;
        m.quad(rg.back()[i], pole, pole, rg.back()[i1]);
        m.quad(ctrBot, rg[0][i], rg[0][i1], ctrBot);
    }

    const float rr[3] = {0.096f, 0.127f, 0.155f};
    const float yIn = 0.0605f, thk = 0.0055f;
    std::vector<std::vector<vec3>> bt(3, std::vector<vec3>(N)), bbv(3, std::vector<vec3>(N));
    for (int i = 0; i < N; ++i) {
        float th = i * TAU / N;
        float yOut = yIn - 0.016f * cosf(th) + 0.009f * sinf(th) * sinf(th);
        yOut += brimA * sinf(3.f * th + ph2) + 0.0006f * sinf(5.f * th + ph3);
        for (int k = 0; k < 3; ++k) {
            float f = k == 0 ? 0.f : (k == 1 ? 0.42f : 1.f);
            float y = yIn + (yOut - yIn) * f;
            bt[k][i] = vec3{rr[k] * cosf(th), y, rr[k] * sinf(th)};
            bbv[k][i] = vec3{rr[k] * cosf(th), y - thk, rr[k] * sinf(th)};
        }
    }
    for (int k = 0; k < 2; ++k) {
        for (int i = 0; i < N; ++i) {
            int i1 = (i + 1) % N;
            m.quad(bt[k][i], bt[k][i1], bt[k + 1][i1], bt[k + 1][i]);
            m.quad(bbv[k][i], bbv[k + 1][i], bbv[k + 1][i1], bbv[k][i1]);
        }
    }

    m.st = S(bandCol, M_CLOTH, 0.56f);
    for (int i = 0; i < N; ++i) {
        int i1 = (i + 1) % N;
        m.quad(bbv[2][i], bt[2][i], bt[2][i1], bbv[2][i1]);
    }

    std::vector<vec3> bLo(N), bHi(N), cLo(N), cHi(N);
    for (int i = 0; i < N; ++i) {
        float th = i * TAU / N;
        cLo[i] = crownPt(th, crownR(0.060f), 0.060f, false);
        cHi[i] = crownPt(th, crownR(0.089f), 0.089f, false);
        bLo[i] = crownPt(th, crownR(0.060f) + 0.0017f, 0.060f, false);
        bHi[i] = crownPt(th, crownR(0.089f) + 0.0017f, 0.089f, false);
    }
    for (int i = 0; i < N; ++i) {
        int i1 = (i + 1) % N;
        m.quad(bLo[i], bHi[i], bHi[i1], bLo[i1]);
        m.quad(cHi[i], cHi[i1], bHi[i1], bHi[i]);
        m.quad(cLo[i], bLo[i], bLo[i1], cLo[i1]);
    }

    const float thB = 1.45f;
    const float Rbow = crownR(0.0745f) + 0.0016f;
    const float bx = Rbow * ax * cosf(thB);
    const float bz = Rbow * az * sinf(thB);
    const float thn = atan2f(sinf(thB) / az, cosf(thB) / ax);
    m.X = m.X * mTrans(vec3{bx, 0.0745f, bz}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, -thn));
    const mat4 XB = m.X;
    m.roundBox(vec3{0.0060f, 0.f, 0.f}, vec3{0.0065f, 0.0096f, 0.0076f}, 0.0022f);
    m.box(vec3{0.0100f, 0.0002f, 0.f}, vec3{0.0042f, 0.0102f, 0.0032f});
    for (int s = -1; s <= 1; s += 2) {
        m.X = XB * mTrans(vec3{0.0062f, 0.0008f, s * 0.0210f})
            * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, -s * 0.20f))
            * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, s * 0.11f));
        m.roundBox(vec3{0.f, 0.f, 0.f}, vec3{0.0056f, 0.0072f, 0.0146f}, 0.0022f);
    }
    for (int s = -1; s <= 1; s += 2) {
        m.X = XB * mTrans(vec3{0.0048f, -0.0068f, s * 0.0058f})
            * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, s * 0.28f))
            * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, -s * 0.08f));
        m.box(vec3{0.f, 0.f, 0.f}, vec3{0.0022f, 0.0066f, 0.0046f});
    }
    m.X = X0;
}
static void dsHardHat(MB &m, unsigned farbe) {
  if (NightMesh::append<grid_placed_dsHardHat>(m, 123u, farbe)) return;
    const mat4 X0 = m.X;
    const int NSEG = 56;
    const int NROW = 20;
    const int ISEG = 20;
    const int IROW = 5;
    const float RX = 0.112f;
    const float RY = 0.145f;
    const float RI = 0.105f;
    const float RYI = 0.138f;
    const float PHIMAX = PI * 0.5f - 0.018f;
    const float PHIIN = PI * 0.5f - 0.012f;

    auto Nrm = [&](float th, float ph, float rad, float ry) -> vec3 {
        const float cp = std::cos(ph), sp = std::sin(ph);
        const float ct = std::cos(th), st = std::sin(th);
        return norm(vec3{cp * ct / rad, sp / ry, cp * st / rad});
    };
    auto Pt = [&](float th, float ph, float off, float rad, float ry) -> vec3 {
        const float cp = std::cos(ph), sp = std::sin(ph);
        const float ct = std::cos(th), st = std::sin(th);
        const vec3 n = Nrm(th, ph, rad, ry);
        return vec3{rad * cp * ct + n.x * off, ry * sp + n.y * off, rad * cp * st + n.z * off};
    };

    m.st = S(farbe, M_PLAIN, 0.45f);
    for (int j = 0; j < NROW; ++j) {
        const float p0 = PHIMAX * (float)j / (float)NROW;
        const float p1 = PHIMAX * (float)(j + 1) / (float)NROW;
        for (int i = 0; i < NSEG; ++i) {
            const float t0 = TAU * (float)i / (float)NSEG;
            const float t1 = TAU * (float)(i + 1) / (float)NSEG;
            m.quad(Pt(t0, p0, 0.0f, RX, RY), Pt(t0, p1, 0.0f, RX, RY),
                   Pt(t1, p1, 0.0f, RX, RY), Pt(t1, p0, 0.0f, RX, RY));
        }
    }

    m.st = S(farbe, M_PLAIN, 0.45f);
    for (int j = 0; j < IROW; ++j) {
        const float p0 = PHIIN * (float)j / (float)IROW;
        const float p1 = PHIIN * (float)(j + 1) / (float)IROW;
        for (int i = 0; i < ISEG; ++i) {
            const float t0 = TAU * (float)i / (float)ISEG;
            const float t1 = TAU * (float)(i + 1) / (float)ISEG;
            m.quad(Pt(t0, p0, 0.0f, RI, RYI), Pt(t1, p0, 0.0f, RI, RYI),
                   Pt(t1, p1, 0.0f, RI, RYI), Pt(t0, p1, 0.0f, RI, RYI));
        }
    }

    std::vector<vec3> edge;
    for (int i = 0; i < 28; ++i) {
        const float a = TAU * (float)i / 28.0f;
        edge.push_back(vec3{0.1085f * std::cos(a), 0.0075f, 0.1085f * std::sin(a)});
    }
    edge.push_back(edge.front());
    m.st = S(0x1C1D1Fu, M_RUBBER, 0.72f);
    m.tube(edge, 0.0075f, 6);

    m.st = S(farbe, M_PLAIN, 0.50f);
    m.X = X0 * mTrans(vec3{0.092f, 0.015f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, -0.09f));
    m.ball(vec3{0.0f, 0.0f, 0.0f}, vec3{0.064f, 0.0062f, 0.086f}, 18, 5);
    m.X = X0;

    m.st = S(farbe, M_PLAIN, 0.45f);
    auto addRib = [&](float z0, float xmax) {
        std::vector<vec3> pts;
        for (int k = 0; k < 8; ++k) {
            const float x = -xmax + (2.0f * xmax) * (float)k / 7.0f;
            const float q = clampf(1.0f - (x * x + z0 * z0) / (RX * RX), 0.0f, 1.0f);
            const float y = RY * std::sqrt(q);
            const float bump = (k == 0 || k == 7) ? -0.0035f : 0.00045f;
            pts.push_back(vec3{x, y + bump, z0});
        }
        m.tube(pts, 0.0055f, 6);
    };
    addRib(0.0f, 0.090f);
    addRib(0.048f, 0.080f);
    addRib(-0.048f, 0.080f);

    const float aPhi = 0.14f;
    for (int s = -1; s <= 1; s += 2) {
        for (int k = -1; k <= 1; k += 2) {
            const float th = (float)s * (PI * 0.5f + (float)k * 0.38f);
            const vec3 Pa = Pt(th, aPhi, 0.0f, RX, RY);
            m.X = X0 * mTrans(Pa) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, -th))
                     * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, 0.10f));
            m.st = S(0x26282Cu, M_METAL, 0.55f, 0.0f, 0.35f);
            m.box(vec3{0.004f, 0.0f, 0.0f}, vec3{0.006f, 0.015f, 0.011f});
            m.st = S(0x4B4F54u, M_METAL, 0.50f, 0.0f, 0.45f);
            m.cyl(vec3{0.009f, -0.012f, 0.0f}, vec3{0.009f, 0.012f, 0.0f},
                  0.0042f, 0.0042f, 6, true);
        }
    }
    m.X = X0;

    const float sth = 0.52f;
    const float sph = 0.37f;
    const float rh = RX * std::cos(sph);
    const float dm = std::sqrt(RX * RX * std::sin(sph) * std::sin(sph) + RY * RY * std::cos(sph) * std::cos(sph));
    auto patch = [&](float th0, float th1, float ph0, float ph1, float off,
                     unsigned col, float rough, int nu, int nv) {
        m.st = S(col, M_PLAIN, rough);
        for (int j = 0; j < nv; ++j) {
            const float pa = ph0 + (ph1 - ph0) * (float)j / (float)nv;
            const float pb = ph0 + (ph1 - ph0) * (float)(j + 1) / (float)nv;
            for (int i = 0; i < nu; ++i) {
                const float ta = th0 + (th1 - th0) * (float)i / (float)nu;
                const float tb = th0 + (th1 - th0) * (float)(i + 1) / (float)nu;
                m.quad(Pt(ta, pa, off, RX, RY), Pt(ta, pb, off, RX, RY),
                       Pt(tb, pb, off, RX, RY), Pt(tb, pa, off, RX, RY));
            }
        }
    };
    const float dthb = 0.024f / rh;
    const float dphb = 0.016f / dm;
    const float dthl = 0.0215f / rh;
    const float dphl = 0.013f / dm;
    patch(sth - dthb, sth + dthb, sph - dphb, sph + dphb, 0.0010f, 0x202328u, 0.62f, 3, 2);
    patch(sth - dthl, sth + dthl, sph - dphl, sph + dphl, 0.00125f, 0xEFE7D4u, 0.50f, 3, 2);
    const float sphi = sph - 0.0062f / dm;
    const float dphs = 0.0038f / dm;
    patch(sth - dthl, sth + dthl, sphi - dphs, sphi + dphs, 0.0015f, 0xC8342Cu, 0.50f, 3, 1);

    auto scratch = [&](float th, float ph, float ang, float hl, float hw, unsigned col) {
        const vec3 n = Nrm(th, ph, RX, RY);
        const vec3 t = norm(vec3{-std::sin(th), 0.0f, std::cos(th)});
        const vec3 b = norm(cross(t, n));
        const vec3 u = norm(t * std::cos(ang) + b * std::sin(ang));
        const vec3 v = cross(n, u);
        const vec3 c = Pt(th, ph, 0.0008f, RX, RY);
        m.st = S(col, M_PLAIN, 0.78f);
        m.quad(c - u * hl - v * hw, c + u * hl - v * hw,
               c + u * hl + v * hw, c - u * hl + v * hw);
    };
    Rng rng(0x48A7);
    for (int i = 0; i < 8; ++i) {
        const float th = rng.r(-PI, PI);
        const float ph = rng.r(0.10f, 0.55f);
        const float ang = rng.r(0.0f, TAU);
        const float hl = rng.r(0.007f, 0.0115f);
        const float hw = rng.r(0.0005f, 0.0011f);
        const unsigned col = (i & 1) ? 0xD8D0BCu : 0x2F3134u;
        scratch(th, ph, ang, hl, hw, col);
    }
    m.X = X0;
}

static void dsBeanie(MB &m, unsigned farbe) {
  if (NightMesh::append<grid_placed_dsBeanie>(m, 123u, farbe)) return;
    const mat4 X0 = m.X;
    Rng r(741852);
    const int SEG = 60, NRIB = 20, NR = 18;
    const float Y[NR]  = {0.0980f, 0.0500f, 0.0010f, 0.0000f, 0.0080f, 0.0220f, 0.0440f, 0.0630f, 0.0720f, 0.0785f, 0.0810f, 0.0990f, 0.1220f, 0.1440f, 0.1630f, 0.1770f, 0.1860f, 0.1880f};
    const float RB[NR] = {0.0835f, 0.0898f, 0.0930f, 0.0968f, 0.0978f, 0.0980f, 0.0982f, 0.0976f, 0.0968f, 0.0928f, 0.0918f, 0.0922f, 0.0902f, 0.0840f, 0.0736f, 0.0578f, 0.0358f, 0.0060f};
    const float CX[NR] = {-0.0020f, 0.0000f, 0.0000f, 0.0000f, 0.0000f, 0.0000f, 0.0000f, 0.0000f, 0.0000f, -0.0005f, -0.0010f, -0.0030f, -0.0080f, -0.0160f, -0.0260f, -0.0350f, -0.0430f, -0.0470f};
    const float CZ[NR] = {0.0000f, 0.0000f, 0.0000f, 0.0000f, 0.0000f, 0.0000f, 0.0000f, 0.0000f, 0.0000f, 0.0005f, 0.0010f, 0.0010f, 0.0020f, 0.0040f, 0.0060f, 0.0070f, 0.0080f, 0.0080f};
    const float AM[NR] = {0.00f, 0.15f, 0.25f, 0.30f, 0.80f, 1.00f, 1.00f, 1.00f, 1.05f, 0.55f, 0.45f, 1.00f, 1.00f, 1.00f, 1.05f, 1.05f, 1.00f, 0.40f};
    const float YW[NR] = {0.00f, 0.00f, 0.00f, 0.15f, 0.40f, 0.70f, 1.00f, 1.00f, 0.80f, 0.50f, 0.40f, 0.70f, 0.80f, 0.80f, 0.80f, 0.70f, 0.50f, 0.10f};
    const float ph1 = r.r(0.0f, TAU), ph2 = r.r(0.0f, TAU), ph3 = r.r(0.0f, TAU), ph4 = r.r(0.0f, TAU);
    std::vector<vec3> P(NR * SEG);
    for (int k = 0; k < NR; ++k) {
        for (int j = 0; j < SEG; ++j) {
            const float th = TAU * (float)j / (float)SEG;
            const float rib = std::cos((float)NRIB * th);
            float rad = RB[k] + AM[k] * 0.0028f * rib;
            float yy = Y[k];
            if (k >= 3) {
                rad += 0.0008f * std::sin(3.0f * th + ph1) + 0.0003f * std::sin(5.0f * th + ph2);
                rad += YW[k] * r.r(-0.0004f, 0.0004f);
                yy += YW[k] * (0.0012f * std::sin(2.0f * th + ph3) + 0.0005f * std::sin(3.0f * th + ph4));
            }
            P[k * SEG + j] = vec3{CX[k] + rad * std::cos(th), yy, CZ[k] + rad * std::sin(th)};
        }
    }
    auto dimc = [](unsigned c, float f) -> unsigned {
        const unsigned rr = (unsigned)(((c >> 16) & 255u) * f);
        const unsigned gg = (unsigned)(((c >> 8) & 255u) * f);
        const unsigned bb = (unsigned)((c & 255u) * f);
        return (rr << 16) | (gg << 8) | bb;
    };
    const unsigned wool = farbe;
    m.st = S(dimc(wool, 0.30f), M_CLOTH, 0.95f);
    for (int j = 0; j < SEG; ++j) {
        const int j1 = (j + 1) % SEG;
        m.quad(P[SEG + j], P[SEG + j1], P[j1], P[j]);
        m.quad(P[2 * SEG + j], P[2 * SEG + j1], P[SEG + j1], P[SEG + j]);
    }
    m.st = S(dimc(wool, 0.45f), M_CLOTH, 0.93f);
    for (int j = 0; j < SEG; ++j) {
        const int j1 = (j + 1) % SEG;
        m.quad(P[2 * SEG + j], P[3 * SEG + j], P[3 * SEG + j1], P[2 * SEG + j1]);
    }
    m.st = S(dimc(wool, 0.84f), M_CLOTH, 0.91f);
    for (int k = 3; k < 10; ++k) {
        for (int j = 0; j < SEG; ++j) {
            const int j1 = (j + 1) % SEG;
            m.quad(P[k * SEG + j], P[(k + 1) * SEG + j], P[(k + 1) * SEG + j1], P[k * SEG + j1]);
        }
    }
    m.st = S(wool, M_CLOTH, 0.90f);
    for (int k = 10; k < NR - 1; ++k) {
        for (int j = 0; j < SEG; ++j) {
            const int j1 = (j + 1) % SEG;
            m.quad(P[k * SEG + j], P[(k + 1) * SEG + j], P[(k + 1) * SEG + j1], P[k * SEG + j1]);
        }
    }
    m.st = S(dimc(wool, 0.30f), M_CLOTH, 0.95f);
    m.cyl(vec3{-0.002f, 0.098f, 0.0f}, vec3{-0.003f, 0.128f, 0.0f}, 0.0835f, 0.034f, 20, true);
    auto at = [&](float kf, float jf, float off) -> vec3 {
        kf = clampf(kf, 0.0f, (float)(NR - 2));
        const int k0 = (int)kf;
        const float tk = kf - (float)k0;
        int ji = (int)std::floor(jf);
        const float tj = jf - (float)ji;
        ji = ((ji % SEG) + SEG) % SEG;
        const int ji1 = (ji + 1) % SEG;
        const vec3 b0 = lerp(P[k0 * SEG + ji], P[k0 * SEG + ji1], tj);
        const vec3 b1 = lerp(P[(k0 + 1) * SEG + ji], P[(k0 + 1) * SEG + ji1], tj);
        const vec3 p = lerp(b0, b1, tk);
        const float cx = CX[k0] + (CX[k0 + 1] - CX[k0]) * tk;
        const float cz = CZ[k0] + (CZ[k0 + 1] - CZ[k0]) * tk;
        return p + norm(vec3{p.x - cx, 0.0f, p.z - cz}) * off;
    };
    auto patch = [&](float kA, float kB, float jA, float jB, int nk, int nj, float oT, float oB) {
        for (int a = 0; a < nk; ++a) {
            const float k0 = kA + (kB - kA) * (float)a / (float)nk;
            const float k1 = kA + (kB - kA) * (float)(a + 1) / (float)nk;
            for (int b = 0; b < nj; ++b) {
                const float j0 = jA + (jB - jA) * (float)b / (float)nj;
                const float j1 = jA + (jB - jA) * (float)(b + 1) / (float)nj;
                m.quad(at(k0, j0, oT), at(k1, j0, oT), at(k1, j1, oT), at(k0, j1, oT));
            }
        }
        for (int b = 0; b < nj; ++b) {
            const float j0 = jA + (jB - jA) * (float)b / (float)nj;
            const float j1 = jA + (jB - jA) * (float)(b + 1) / (float)nj;
            m.quad(at(kA, j0, oB), at(kA, j0, oT), at(kA, j1, oT), at(kA, j1, oB));
            m.quad(at(kB, j0, oB), at(kB, j1, oB), at(kB, j1, oT), at(kB, j0, oT));
        }
        for (int a = 0; a < nk; ++a) {
            const float k0 = kA + (kB - kA) * (float)a / (float)nk;
            const float k1 = kA + (kB - kA) * (float)(a + 1) / (float)nk;
            m.quad(at(k0, jA, oB), at(k1, jA, oB), at(k1, jA, oT), at(k0, jA, oT));
            m.quad(at(k0, jB, oB), at(k0, jB, oT), at(k1, jB, oT), at(k1, jB, oB));
        }
    };
    m.st = S(0x3A2A1E, M_CLOTH, 0.88f);
    patch(5.60f, 6.80f, 55.00f, 58.00f, 1, 3, 0.0018f, -0.0016f);
    m.st = S(0xE6D7B8, M_CLOTH, 0.84f);
    patch(5.78f, 6.62f, 55.28f, 57.72f, 1, 3, 0.0024f, 0.0004f);
    m.st = S(0x33251B, M_CLOTH, 0.86f);
    patch(5.86f, 6.56f, 56.35f, 56.65f, 1, 1, 0.0029f, 0.0012f);
    m.st = S(0x3A2A1E, M_CLOTH, 0.88f);
    patch(5.55f, 6.75f, 28.50f, 31.50f, 1, 4, 0.0016f, -0.0016f);
    m.st = S(0xE3D4B4, M_CLOTH, 0.85f);
    patch(5.72f, 6.58f, 28.80f, 31.20f, 1, 4, 0.0021f, 0.0002f);
    m.st = S(0x3B2E24, M_CLOTH, 0.86f);
    patch(5.88f, 5.98f, 29.40f, 30.60f, 1, 2, 0.0026f, 0.0010f);
    patch(6.16f, 6.26f, 29.40f, 30.60f, 1, 2, 0.0026f, 0.0010f);
    m.st = S(wool, M_CLOTH, 0.88f);
    m.ball(vec3{-0.048f, 0.1840f, 0.008f}, vec3{0.0180f, 0.0060f, 0.0160f}, 12, 6);
    m.st = S(dimc(wool, 0.90f), M_CLOTH, 0.90f);
    m.ball(vec3{-0.0345f, 0.1845f, 0.0145f}, vec3{0.0085f, 0.0050f, 0.0080f}, 10, 5);
    m.ball(vec3{-0.0580f, 0.1835f, 0.0020f}, vec3{0.0090f, 0.0055f, 0.0080f}, 10, 5);
    m.ball(vec3{-0.0450f, 0.1845f, -0.0040f}, vec3{0.0075f, 0.0045f, 0.0070f}, 8, 4);
    m.st = S(wool, M_CLOTH, 0.90f);
    m.X = X0;
}

static void dsBriefcase(MB &m, unsigned farbe) {
  if (NightMesh::append<grid_placed_dsBriefcase>(m, 123u, farbe)) return;
    const mat4 X0 = m.X;
    auto sh = [](unsigned c, float k) -> unsigned {
        unsigned r = (c >> 16) & 255u, g = (c >> 8) & 255u, b = c & 255u;
        r = (unsigned)((float)r * k + 0.5f); if (r > 255u) r = 255u;
        g = (unsigned)((float)g * k + 0.5f); if (g > 255u) g = 255u;
        b = (unsigned)((float)b * k + 0.5f); if (b > 255u) b = 255u;
        return (r << 16) | (g << 8) | b;
    };
    auto chrome = S(0xCED2D7u, M_METAL, 0.26f, 0.0f, 1.0f);
    auto dark = S(sh(farbe, 0.70f), M_PLAIN, 0.60f);

    m.st = S(farbe, M_PLAIN, 0.58f);
    m.roundBox(vec3{0.0f, -0.153f, 0.0f}, vec3{0.194f, 0.145f, 0.037f}, 0.008f);
    m.st = S(sh(farbe, 1.07f), M_PLAIN, 0.55f);
    for (int sz = -1; sz <= 1; sz += 2)
        m.roundBox(vec3{0.0f, -0.153f, 0.0345f * (float)sz}, vec3{0.170f, 0.126f, 0.0045f}, 0.004f);

    m.st = S(sh(farbe, 0.68f), M_PLAIN, 0.62f);
    for (int sx = -1; sx <= 1; sx += 2) for (int sy = 0; sy < 2; ++sy) for (int sz = -1; sz <= 1; sz += 2)
        m.roundBox(vec3{0.183f * (float)sx, sy == 0 ? -0.281f : -0.025f, 0.033f * (float)sz},
                   vec3{0.016f, 0.017f, 0.009f}, 0.006f);

    m.st = S(sh(farbe, 0.78f), M_PLAIN, 0.60f);
    for (int sz = -1; sz <= 1; sz += 2) {
        float z = 0.0365f * (float)sz;
        m.cyl(vec3{-0.174f, -0.021f, z}, vec3{0.174f, -0.021f, z}, 0.0048f, 0.0048f, 8, true);
        m.cyl(vec3{-0.174f, -0.285f, z}, vec3{0.174f, -0.285f, z}, 0.0048f, 0.0048f, 8, true);
        m.cyl(vec3{-0.174f, -0.021f, z}, vec3{-0.174f, -0.285f, z}, 0.0048f, 0.0048f, 8, true);
        m.cyl(vec3{0.174f, -0.021f, z}, vec3{0.174f, -0.285f, z}, 0.0048f, 0.0048f, 8, true);
    }

    m.st = S(sh(farbe, 0.85f), M_PLAIN, 0.60f);
    for (int sx = -1; sx <= 1; sx += 2) for (int k = -1; k <= 1; k += 2)
        m.cyl(vec3{0.1965f * (float)sx, -0.287f, 0.015f * (float)k},
              vec3{0.1965f * (float)sx, -0.019f, 0.015f * (float)k}, 0.003f, 0.003f, 6, true);

    m.st = S(0xE7D8B6u, M_PLAIN, 0.85f);
    for (int sz = -1; sz <= 1; sz += 2) {
        float z = 0.0395f * (float)sz;
        for (int i = 0; i < 6; ++i) {
            float x = -0.150f + 0.060f * (float)i;
            m.box(vec3{x, -0.043f, z}, vec3{0.009f, 0.0012f, 0.0010f});
            m.box(vec3{x, -0.263f, z}, vec3{0.009f, 0.0012f, 0.0010f});
        }
        for (int j = 0; j < 5; ++j) {
            float y = -0.062f - 0.049f * (float)j;
            m.box(vec3{-0.158f, y, z}, vec3{0.0012f, 0.009f, 0.0010f});
            m.box(vec3{0.158f, y, z}, vec3{0.0012f, 0.009f, 0.0010f});
        }
    }

    m.st = S(sh(farbe, 0.62f), M_PLAIN, 0.62f);
    m.box(vec3{0.0f, -0.008f, 0.020f}, vec3{0.170f, 0.0015f, 0.0025f});

    m.st = S(sh(farbe, 0.80f), M_PLAIN, 0.60f);
    for (int sx = -1; sx <= 1; sx += 2) {
        float x = 0.105f * (float)sx;
        m.box(vec3{x, -0.0062f, 0.0f}, vec3{0.011f, 0.0028f, 0.032f});
        m.box(vec3{x, -0.038f, 0.0375f}, vec3{0.011f, 0.024f, 0.0025f});
        m.box(vec3{x, -0.038f, -0.0375f}, vec3{0.011f, 0.024f, 0.0025f});
        m.cyl(vec3{x - 0.011f, -0.0115f, 0.032f}, vec3{x + 0.011f, -0.0115f, 0.032f}, 0.0055f, 0.0055f, 8, true);
        m.cyl(vec3{x - 0.011f, -0.0115f, -0.032f}, vec3{x + 0.011f, -0.0115f, -0.032f}, 0.0055f, 0.0055f, 8, true);
    }

    m.st = chrome;
    for (int sx = -1; sx <= 1; sx += 2) {
        float x = 0.105f * (float)sx;
        m.box(vec3{x, -0.058f, 0.0415f}, vec3{0.013f, 0.007f, 0.0025f});
        m.box(vec3{x, -0.058f, -0.0415f}, vec3{0.013f, 0.007f, 0.0025f});
    }

    for (int sx = -1; sx <= 1; sx += 2) {
        float x = 0.105f * (float)sx;
        m.st = chrome;
        m.roundBox(vec3{x, -0.080f, 0.0395f}, vec3{0.028f, 0.0175f, 0.0030f}, 0.0025f);
        m.cyl(vec3{x, -0.0915f, 0.0415f}, vec3{x, -0.0915f, 0.0446f}, 0.0032f, 0.0032f, 8, true);
        for (int k = -1; k <= 1; k += 2)
            m.cyl(vec3{x + 0.022f * (float)k, -0.069f, 0.0415f},
                  vec3{x + 0.022f * (float)k, -0.069f, 0.0444f}, 0.0022f, 0.0022f, 6, true);
        m.st = S(0x2B2D31u, M_METAL, 0.50f, 0.0f, 0.7f);
        for (int k = -1; k <= 1; ++k) {
            float cx = x + 0.0155f * (float)k;
            m.cyl(vec3{cx - 0.0038f, -0.078f, 0.0378f}, vec3{cx + 0.0038f, -0.078f, 0.0378f}, 0.0068f, 0.0068f, 10, true);
        }
        m.st = S(0xEDE6D8u, M_PLAIN, 0.75f);
        for (int k = -1; k <= 1; ++k) {
            float cx = x + 0.0155f * (float)k;
            m.box(vec3{cx, -0.0665f, 0.0432f}, vec3{0.0016f, 0.0018f, 0.0008f});
        }
    }

    m.st = dark;
    for (int sx = -1; sx <= 1; sx += 2) {
        float s = (float)sx;
        m.box(vec3{0.069f * s, -0.0062f, 0.0f}, vec3{0.015f, 0.0042f, 0.013f});
    }
    m.st = chrome;
    for (int sx = -1; sx <= 1; sx += 2) {
        float x = 0.069f * (float)sx;
        m.cyl(vec3{x, -0.0015f, -0.014f}, vec3{x, -0.0015f, 0.014f}, 0.0036f, 0.0036f, 8, true);
    }
    m.st = dark;
    for (int sx = -1; sx <= 1; sx += 2) {
        float s = (float)sx;
        std::vector<vec3> pts;
        pts.push_back(vec3{0.069f * s, -0.001f, 0.0f});
        pts.push_back(vec3{0.0675f * s, 0.003f, 0.0f});
        pts.push_back(vec3{0.061f * s, 0.006f, 0.0f});
        pts.push_back(vec3{0.046f * s, 0.003f, 0.0f});
        m.tube(pts, 0.0055f, 8);
    }
    m.cyl(vec3{-0.048f, 0.003f, 0.0f}, vec3{0.048f, 0.003f, 0.0f}, 0.0068f, 0.0068f, 12, true);

    m.st = S(0x3E4043u, M_METAL, 0.50f, 0.0f, 0.8f);
    for (int sx = -1; sx <= 1; sx += 2) for (int sz = -1; sz <= 1; sz += 2)
        m.cyl(vec3{0.150f * (float)sx, -0.290f, 0.026f * (float)sz},
              vec3{0.150f * (float)sx, -0.2994f, 0.026f * (float)sz}, 0.0055f, 0.0042f, 8, true);
    m.X = X0;
}

static void dsHeadphones(MB &m)
{
  if (NightMesh::append<grid_placed_dsHeadphones>(m, 123u)) return;
    const mat4 X0 = m.X;
    const float cy = -0.002f;
    const float Rp = 0.0940f, Rb = 0.1040f;

    m.st = S(0x1e1c1b, M_CLOTH, 0.88f);
    for (int i = 0; i < 7; ++i) {
        float ph = (-50.0f + (i + 0.5f) * 100.0f / 7.0f) * PI / 180.0f;
        float hl = 0.0142f + 0.002f * ((i & 1) ? 1.0f : 0.0f);
        m.X = X0 * mTrans(vec3{0.0f, Rp * cosf(ph), Rp * sinf(ph)}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, ph));
        m.roundBox(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0175f, 0.0090f, hl}, 0.0035f);
    }
    m.X = X0;

    m.st = S(0x2b3036, M_METAL, 0.46f, 0.0f, 0.85f);
    for (int i = 0; i < 9; ++i) {
        float ph = (-53.0f + (i + 0.5f) * 106.0f / 9.0f) * PI / 180.0f;
        m.X = X0 * mTrans(vec3{0.0f, Rb * cosf(ph), Rb * sinf(ph)}) * mQuat(qaxis(vec3{1.0f, 0.0f, 0.0f}, ph));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0120f, 0.0022f, 0.0108f});
    }
    m.X = X0;

    for (int s = -1; s <= 1; s += 2) {
        float sg = float(s);
        vec3 A{0.011f, 0.065f, sg * 0.083f};
        vec3 B{0.011f, 0.057f, sg * 0.104f};
        vec3 D = B - A;
        float L = len(D);
        float al = acosf(clampf(D.y / L, -1.0f, 1.0f));
        if (D.z < 0.0f) al = -al;
        quat qs = qaxis(vec3{1.0f, 0.0f, 0.0f}, al);

        m.st = S(0x8a9098, M_METAL, 0.45f, 0.0f, 0.9f);
        for (int k = -1; k <= 1; k += 2) {
            float kx = float(k) * 0.011f;
            m.X = X0 * mTrans(vec3{kx, (A.y + B.y) * 0.5f, (A.z + B.z) * 0.5f}) * mQuat(qs);
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0024f, L * 0.5f, 0.0048f});
        }
        m.X = X0;

        m.st = S(0x4d535b, M_METAL, 0.47f);
        m.X = X0 * mTrans(vec3{0.0f, 0.0625f, sg * 0.0838f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, PI * 0.5f));
        m.cyl(vec3{-0.018f, 0.0f, 0.0f}, vec3{0.018f, 0.0f, 0.0f}, 0.0128f, 0.0128f, 12, true);
        m.X = X0;

        vec3 mid = A + D * 0.55f;
        m.st = S(0x26292e, M_RUBBER, 0.85f);
        m.X = X0 * mTrans(vec3{0.0f, mid.y, mid.z}) * mQuat(qs);
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.019f, 0.0032f, 0.0055f});
        m.X = X0;
    }

    for (int s = -1; s <= 1; s += 2) {
        float sg = float(s);
        float cz = sg * 0.0875f;

        m.st = S(0x1e1c1b, M_CLOTH, 0.86f);
        std::vector<vec3> pad;
        for (int i = 0; i <= 14; ++i) {
            float a = TAU * float(i) / 14.0f;
            pad.push_back(vec3{0.0410f * cosf(a), cy + 0.0460f * sinf(a), cz});
        }
        m.tube(pad, 0.0125f, 8);

        m.st = S(0x8a5a3a, M_CLOTH, 0.88f);
        std::vector<vec3> seam;
        for (int i = 0; i <= 10; ++i) {
            float a = TAU * float(i) / 10.0f;
            seam.push_back(vec3{0.0535f * cosf(a), cy + 0.0585f * sinf(a), cz});
        }
        m.tube(seam, 0.0018f, 4);

        m.st = S(0x20242a, M_CARPAINT, 0.50f, 0.0f, 0.20f);
        m.cyl(vec3{0.0f, cy, sg * 0.0980f}, vec3{0.0f, cy, sg * 0.1095f}, 0.0475f, 0.0505f, 16, true);
        m.cyl(vec3{0.0f, cy, sg * 0.1095f}, vec3{0.0f, cy, sg * 0.1210f}, 0.0505f, 0.0435f, 16, true);

        m.st = S(0x9c6b4a, M_METAL, 0.48f, 0.0f, 0.85f);
        m.cyl(vec3{0.0f, cy, sg * 0.1210f}, vec3{0.0f, cy, sg * 0.1260f}, 0.0440f, 0.0365f, 16, true);

        m.st = S(0x121417, M_PLAIN, 0.82f);
        m.cyl(vec3{0.0f, cy, sg * 0.1255f}, vec3{0.0f, cy, sg * 0.1280f}, 0.0295f, 0.0295f, 14, true);

        m.st = S(0x4b5058, M_METAL, 0.45f, 0.0f, 0.9f);
        for (int i = 0; i < 6; ++i) {
            float a = float(i) * TAU / 6.0f + 0.3f;
            m.X = X0 * mTrans(vec3{0.0152f * cosf(a), cy + 0.0152f * sinf(a), sg * 0.1288f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, a));
            m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0150f, 0.0016f, 0.0016f});
        }
        m.X = X0;
        m.cyl(vec3{0.0f, cy, sg * 0.1272f}, vec3{0.0f, cy, sg * 0.1314f}, 0.0068f, 0.0052f, 8, true);

        m.st = S(0x33373d, M_METAL, 0.47f, 0.0f, 0.85f);
        for (int i = 0; i < 2; ++i) {
            float a = (35.0f + 110.0f * float(i)) * PI / 180.0f;
            float sx = 0.0332f * cosf(a), sy = cy + 0.0332f * sinf(a);
            m.cyl(vec3{sx, sy, sg * 0.1255f}, vec3{sx, sy, sg * 0.1282f}, 0.0022f, 0.0022f, 6, true);
        }

        m.st = S(0x4b4f55, M_CLOTH, 0.92f);
        m.cyl(vec3{0.0f, cy, sg * 0.0950f}, vec3{0.0f, cy, sg * 0.0985f}, 0.0305f, 0.0305f, 12, true);

        m.st = S(0x5b616a, M_METAL, 0.46f, 0.0f, 0.85f);
        for (int i = -1; i <= 1; ++i) {
            m.box(vec3{0.0f, cy + 0.0130f * float(i), sg * 0.0938f}, vec3{0.0265f, 0.0015f, 0.0016f});
        }
        m.box(vec3{0.0f, cy, sg * 0.0938f}, vec3{0.0015f, 0.0265f, 0.0016f});

        m.st = S(0x3f444c, M_METAL, 0.46f, 0.0f, 0.85f);
        std::vector<vec3> arch;
        for (int i = 0; i < 5; ++i) {
            float a = (158.0f - 136.0f * float(i) / 4.0f) * PI / 180.0f;
            arch.push_back(vec3{0.0520f * cosf(a), cy + 0.0520f * sinf(a), sg * 0.1070f});
        }
        m.tube(arch, 0.0028f, 6);

        m.st = S(0x444a52, M_METAL, 0.47f);
        m.X = X0 * mTrans(vec3{0.0f, 0.0560f, sg * 0.1080f}) * mQuat(qaxis(vec3{0.0f, 0.0f, 1.0f}, PI * 0.5f));
        m.cyl(vec3{-0.017f, 0.0f, 0.0f}, vec3{0.017f, 0.0f, 0.0f}, 0.0105f, 0.0105f, 12, true);
        m.X = X0;
    }

    m.st = S(0x26292e, M_RUBBER, 0.86f);
    m.box(vec3{0.016f, -0.0508f, 0.1130f}, vec3{0.012f, 0.0040f, 0.0060f});
    m.box(vec3{-0.018f, -0.0508f, 0.1130f}, vec3{0.005f, 0.0040f, 0.0060f});

    m.st = S(0x23262b, M_RUBBER, 0.88f);
    m.cyl(vec3{0.0f, -0.047f, -0.108f}, vec3{0.0f, -0.073f, -0.108f}, 0.0072f, 0.0042f, 8, true);

    m.st = S(0x16181b, M_RUBBER, 0.82f);
    std::vector<vec3> cab;
    cab.push_back(vec3{0.000f, -0.068f, -0.108f});
    cab.push_back(vec3{0.010f, -0.104f, -0.104f});
    cab.push_back(vec3{0.016f, -0.128f, -0.097f});
    cab.push_back(vec3{0.010f, -0.153f, -0.090f});
    cab.push_back(vec3{-0.005f, -0.177f, -0.093f});
    cab.push_back(vec3{-0.014f, -0.202f, -0.101f});
    cab.push_back(vec3{-0.011f, -0.227f, -0.110f});
    cab.push_back(vec3{-0.001f, -0.250f, -0.112f});
    cab.push_back(vec3{0.004f, -0.268f, -0.100f});
    m.tube(cab, 0.0024f, 6);

    m.st = S(0x7d848c, M_METAL, 0.45f, 0.0f, 0.9f);
    m.cyl(vec3{0.004f, -0.262f, -0.100f}, vec3{0.004f, -0.279f, -0.100f}, 0.0034f, 0.0034f, 8, true);

    m.st = S(0x23262b, M_RUBBER, 0.88f);
    m.cyl(vec3{0.004f, -0.279f, -0.100f}, vec3{0.004f, -0.287f, -0.100f}, 0.0048f, 0.0048f, 6, true);

    m.st = S(0xb8bdc4, M_METAL, 0.45f, 0.0f, 0.95f);
    m.cyl(vec3{0.004f, -0.287f, -0.100f}, vec3{0.004f, -0.295f, -0.100f}, 0.0026f, 0.0020f, 6, true);

    m.X = X0;
}

static void dsCoffeeCup(MB &m) {
  if (NightMesh::append<grid_placed_dsCoffeeCup>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(9127);

    auto cupR = [](float y) {
        return 0.027f + (0.039f - 0.027f) * (y / 0.126f);
    };
    auto ring = [](float rad, float y, int n, float cx, float cz) {
        std::vector<vec3> pts;
        for (int i = 0; i <= n; ++i) {
            float a = TAU * (float)i / (float)n;
            pts.push_back(vec3{std::cos(a) * rad + cx, y, std::sin(a) * rad + cz});
        }
        return pts;
    };
    auto oval = [](float cx, float y, float cz, float rx, float rz, int n) {
        std::vector<vec3> pts;
        for (int i = 0; i <= n; ++i) {
            float a = TAU * (float)i / (float)n;
            pts.push_back(vec3{cx + std::cos(a) * rx, y, cz + std::sin(a) * rz});
        }
        return pts;
    };
    auto radial = [](float a, float rad, float y) {
        return vec3{std::cos(a) * rad, y, std::sin(a) * rad};
    };

    m.X = X0;

    m.st = S(0xB98C60, M_PLAIN, 0.87f);
    m.cyl(vec3{0.0f, 0.0f, 0.0f}, vec3{0.0f, 0.126f, 0.0f}, 0.027f, 0.039f, 24, true);

    m.st = S(0xAF8154, M_PLAIN, 0.9f);
    m.tube(ring(0.0264f, 0.0024f, 14, 0.0f, 0.0f), 0.0024f, 5);

    float seamA = 2.28f + r.r(-0.06f, 0.06f);
    std::vector<vec3> seamLo;
    seamLo.push_back(radial(seamA, cupR(0.006f) + 0.00015f, 0.006f));
    seamLo.push_back(radial(seamA, cupR(0.022f) + 0.00015f, 0.022f));
    seamLo.push_back(radial(seamA, cupR(0.0395f) + 0.00015f, 0.0395f));
    std::vector<vec3> seamHi;
    seamHi.push_back(radial(seamA, cupR(0.1112f) + 0.00015f, 0.1112f));
    seamHi.push_back(radial(seamA, cupR(0.1174f) + 0.00015f, 0.1174f));
    seamHi.push_back(radial(seamA, cupR(0.1235f) + 0.00015f, 0.1235f));
    m.st = S(0xAC7F55, M_PLAIN, 0.9f);
    m.tube(seamLo, 0.0007f, 4);
    m.tube(seamHi, 0.0007f, 4);

    m.st = S(0xC09364, M_PLAIN, 0.85f);
    m.tube(ring(0.0372f, 0.126f, 16, 0.0f, 0.0f), 0.0028f, 6);

    m.st = S(0x355443, M_PLAIN, 0.76f);
    m.cyl(vec3{0.0f, 0.1025f, 0.0f}, vec3{0.0f, 0.1105f, 0.0f},
          cupR(0.1025f) + 0.0006f, cupR(0.1105f) + 0.0006f, 24, true);

    const float slY0 = 0.040f;
    const float slY1 = 0.098f;
    const float slR0 = cupR(slY0) + 0.0021f;
    const float slR1 = cupR(slY1) + 0.0021f;
    auto slR = [&](float y) {
        return slR0 + (slR1 - slR0) * ((y - slY0) / (slY1 - slY0));
    };

    m.st = S(0xC9A173, M_PLAIN, 0.9f);
    m.cyl(vec3{0.0f, slY0, 0.0f}, vec3{0.0f, slY1, 0.0f}, slR0, slR1, 28, true);

    m.st = S(0xB58B5D, M_PLAIN, 0.92f);
    const int ribs = 22;
    for (int i = 0; i < ribs; ++i) {
        float a = TAU * ((float)i + 0.5f) / (float)ribs + r.r(-0.012f, 0.012f);
        float rb = r.r(0.0010f, 0.0014f);
        float yb = 0.0417f + r.r(-0.0005f, 0.0005f);
        float yt = 0.0963f + r.r(-0.0005f, 0.0005f);
        float push = 0.0003f + r.r(0.0f, 0.0002f);
        m.cyl(radial(a, slR(yb) + push, yb), radial(a, slR(yt) + push, yt),
              rb * 0.85f, rb, 4, true);
    }

    float bandSeamA = 0.2856f + r.r(-0.015f, 0.015f);
    m.st = S(0xBF9668, M_PLAIN, 0.9f);
    m.cyl(radial(bandSeamA, slR(0.0404f) + 0.0004f, 0.0404f),
          radial(bandSeamA, slR(0.0976f) + 0.0004f, 0.0976f), 0.0015f, 0.0015f, 6, true);

    m.st = S(0x232527, M_PLAIN, 0.56f);
    m.cyl(vec3{0.0f, 0.1270f, 0.0f}, vec3{0.0f, 0.1325f, 0.0f}, 0.0404f, 0.0408f, 24, true);

    auto skirtR = [](float y) {
        return 0.0404f + (0.0408f - 0.0404f) * ((y - 0.1270f) / 0.0055f);
    };

    m.tube(ring(0.0405f, 0.1282f, 16, 0.0f, 0.0f), 0.0013f, 4);
    m.tube(ring(0.0398f, 0.1325f, 16, 0.0f, 0.0f), 0.0018f, 5);

    const int grip = 16;
    for (int i = 0; i < grip; ++i) {
        float a = TAU * (float)i / (float)grip + 0.08f + r.r(-0.01f, 0.01f);
        float y0 = 0.1296f + r.r(-0.0002f, 0.0002f);
        float y1 = 0.1316f + r.r(-0.0002f, 0.0002f);
        float rr = r.r(0.00065f, 0.00085f);
        m.cyl(radial(a, skirtR(y0) + 0.00015f, y0), radial(a, skirtR(y1) + 0.00015f, y1),
              rr * 0.85f, rr, 4, true);
    }

    m.cyl(vec3{0.0f, 0.1325f, 0.0f}, vec3{0.0f, 0.1372f, 0.0f}, 0.0406f, 0.0338f, 24, true);
    m.cyl(vec3{0.0f, 0.1372f, 0.0f}, vec3{0.0f, 0.1380f, 0.0f}, 0.0300f, 0.0300f, 20, true);
    m.tube(ring(0.0315f, 0.1379f, 14, 0.0f, 0.0f), 0.0019f, 5);

    const float hx = 0.0190f + r.r(-0.0005f, 0.0005f);
    const float hz = 0.0008f + r.r(-0.0004f, 0.0004f);
    m.tube(oval(hx, 0.1382f, hz, 0.0090f, 0.0062f, 12), 0.0012f, 5);

    m.st = S(0x060607, M_PLAIN, 0.88f);
    m.ball(vec3{hx, 0.1380f, hz}, vec3{0.0079f, 0.0007f, 0.0051f}, 10, 5);
    m.ball(vec3{-0.0165f, 0.13805f, 0.0085f}, vec3{0.0024f, 0.0005f, 0.0024f}, 8, 4);

    m.X = X0 * mTrans(vec3{0.0f, 0.1165f, 0.0f}) * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.90f));
    m.st = S(0xEDE3CD, M_PLAIN, 0.82f);
    m.box(vec3{cupR(0.1165f) - 0.0040f, 0.0f, 0.0f}, vec3{0.0042f, 0.0038f, 0.0065f});
    m.X = X0;
}

static void dsLeatherBag(MB &m) {
  if (NightMesh::append<grid_placed_dsLeatherBag>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(20261225);
    const float A = 0.135f;
    const float D = 0.0405f;
    const float P = 0.42f;
    auto yBot = [](float u) { return -0.105f + 0.006f * u * u; };
    auto yTop = [](float u) { return 0.105f - 0.016f * u * u; };
    auto bulge = [P](float u, float v) {
        float a = std::max(0.0f, 1.0f - u * u);
        float b = std::max(0.0f, 1.0f - v * v);
        return std::pow(a, P) * std::pow(b, P);
    };
    auto bagPt = [&](float u, float v, float side) -> vec3 {
        float x = A * u;
        float y = lerp(yBot(u), yTop(u), 0.5f * (v + 1.0f));
        float z = side * D * bulge(u, v);
        return vec3{x, y, z};
    };
    auto frontNormal = [&](float u, float v) -> vec3 {
        float e = 0.002f;
        float uc = clampf(u, -0.999f, 0.999f);
        float vc = clampf(v, -0.999f, 0.999f);
        vec3 pu = bagPt(uc + e, vc, 1.0f) - bagPt(uc - e, vc, 1.0f);
        vec3 pv = bagPt(uc, vc + e, 1.0f) - bagPt(uc, vc - e, 1.0f);
        vec3 n = norm(cross(pu, pv));
        if (n.z < 0.0f) n = n * -1.0f;
        return n;
    };
    auto vEnd = [](float u) {
        return -0.32f + 0.035f * std::cos(u * PI * 2.0f) + 0.008f * std::sin(u * PI * 5.0f);
    };

    const int NU = 12, NV = 10;
    vec3 bodyF[NU + 1][NV + 1];
    vec3 bodyB[NU + 1][NV + 1];
    for (int i = 0; i <= NU; ++i) {
        float u = -1.0f + 2.0f * (float)i / (float)NU;
        for (int j = 0; j <= NV; ++j) {
            float v = -1.0f + 2.0f * (float)j / (float)NV;
            vec3 pf = bagPt(u, v, 1.0f);
            vec3 pb = bagPt(u, v, -1.0f);
            if (i > 0 && i < NU && j > 0 && j < NV) {
                float n = rng.r(-0.0012f, 0.0012f);
                pf.z += n;
                pb.z -= n;
            }
            bodyF[i][j] = pf;
            bodyB[i][j] = pb;
        }
    }
    m.st = S(0x6B4226, M_CLOTH, 0.72f, 0.0f, 0.0f);
    for (int i = 0; i < NU; ++i) {
        for (int j = 0; j < NV; ++j) {
            m.quad(bodyF[i][j], bodyF[i + 1][j], bodyF[i + 1][j + 1], bodyF[i][j + 1]);
            m.quad(bodyB[i][j], bodyB[i][j + 1], bodyB[i + 1][j + 1], bodyB[i + 1][j]);
        }
    }

    const int NUF = 12, NT = 8;
    vec3 Pg[NUF + 1][NT + 1];
    vec3 Ng[NUF + 1][NT + 1];
    vec3 FO[NUF + 1][NT + 1];
    vec3 FI[NUF + 1][NT + 1];
    const float vBack[4] = {0.35f, 0.60f, 0.85f, 1.0f};
    for (int i = 0; i <= NUF; ++i) {
        float u = -0.96f + 1.92f * (float)i / (float)NUF;
        for (int j = 0; j <= NT; ++j) {
            float v;
            float side;
            if (j <= 3) {
                v = vBack[j];
                side = -1.0f;
            } else {
                if (j == 4) v = 0.85f;
                else if (j == 5) v = 0.55f;
                else if (j == 6) v = 0.25f;
                else if (j == 7) v = -0.05f;
                else v = vEnd(u);
                side = 1.0f;
            }
            Pg[i][j] = bagPt(u, v, side);
        }
    }
    for (int i = 0; i <= NUF; ++i) {
        for (int j = 0; j <= NT; ++j) {
            vec3 tu;
            if (i == 0) tu = Pg[1][j] - Pg[0][j];
            else if (i == NUF) tu = Pg[NUF][j] - Pg[NUF - 1][j];
            else tu = Pg[i + 1][j] - Pg[i - 1][j];
            vec3 tt;
            if (j == 0) tt = Pg[i][1] - Pg[i][0];
            else if (j == NT) tt = Pg[i][NT] - Pg[i][NT - 1];
            else tt = Pg[i][j + 1] - Pg[i][j - 1];
            vec3 n = norm(cross(tu, tt));
            if (dot(n, Pg[i][j]) < 0.0f) n = n * -1.0f;
            Ng[i][j] = n;
            float bump = 0.0004f * std::sin((float)i * 1.3f + (float)j * 0.8f) + rng.r(-0.0002f, 0.0002f);
            FO[i][j] = Pg[i][j] + n * (0.0035f + bump);
            FI[i][j] = Pg[i][j] + n * 0.0001f;
        }
    }
    m.st = S(0x7A4A2A, M_CLOTH, 0.68f, 0.0f, 0.0f);
    for (int i = 0; i < NUF; ++i) {
        for (int j = 0; j < NT; ++j) {
            m.quad(FO[i][j], FO[i][j + 1], FO[i + 1][j + 1], FO[i + 1][j]);
            m.quad(FI[i][j], FI[i + 1][j], FI[i + 1][j + 1], FI[i][j + 1]);
        }
    }
    for (int i = 0; i < NUF; ++i) {
        m.quad(FO[i][0], FO[i + 1][0], FI[i + 1][0], FI[i][0]);
        m.quad(FO[i][NT], FI[i][NT], FI[i + 1][NT], FO[i + 1][NT]);
    }
    for (int j = 0; j < NT; ++j) {
        m.quad(FO[0][j], FI[0][j], FI[0][j + 1], FO[0][j + 1]);
        m.quad(FO[NUF][j], FO[NUF][j + 1], FI[NUF][j + 1], FI[NUF][j]);
    }

    const int NS = 7;
    const float du = 0.085f;
    for (int s = -1; s <= 1; s += 2) {
        float us = 0.5f * (float)s;
        vec3 SP[2][NS], SN[2][NS], SO[2][NS], SI[2][NS];
        for (int i = 0; i < 2; ++i) {
            float u = us + (i == 0 ? -du : du);
            for (int j = 0; j < NS; ++j) {
                float v = -0.85f + 0.52f * (float)j / (float)(NS - 1);
                SP[i][j] = bagPt(u, v, 1.0f);
                SN[i][j] = frontNormal(u, v);
                SO[i][j] = SP[i][j] + SN[i][j] * 0.0028f;
                SI[i][j] = SP[i][j] + SN[i][j] * 0.0002f;
            }
        }
        m.st = S(0x5A3520, M_CLOTH, 0.75f, 0.0f, 0.0f);
        for (int j = 0; j < NS - 1; ++j) {
            m.quad(SO[0][j], SO[1][j], SO[1][j + 1], SO[0][j + 1]);
            m.quad(SI[0][j], SI[0][j + 1], SI[1][j + 1], SI[1][j]);
        }
        m.quad(SO[0][0], SI[0][0], SI[1][0], SO[1][0]);
        m.quad(SO[0][NS - 1], SO[1][NS - 1], SI[1][NS - 1], SI[0][NS - 1]);
        for (int j = 0; j < NS - 1; ++j) {
            m.quad(SO[0][j], SO[0][j + 1], SI[0][j + 1], SI[0][j]);
            m.quad(SO[1][j], SI[1][j], SI[1][j + 1], SO[1][j + 1]);
        }
    }

    for (int s = -1; s <= 1; s += 2) {
        float us = 0.5f * (float)s;
        float vb = -0.52f;
        vec3 Pb = bagPt(us, vb, 1.0f);
        vec3 Nb = frontNormal(us, vb);
        vec3 center = Pb + Nb * 0.0043f;
        vec3 zAxis{0.0f, 0.0f, 1.0f};
        vec3 ax = cross(zAxis, Nb);
        float al = len(ax);
        quat q = qaxis(vec3{0.0f, 1.0f, 0.0f}, 0.0f);
        if (al >= 1e-6f) q = qaxis(norm(ax), std::acos(clampf(dot(zAxis, Nb), -1.0f, 1.0f)));
        m.X = X0 * mTrans(center) * mQuat(q);
        m.st = S(0x8A7A5A, M_METAL, 0.55f, 0.0f, 0.8f);
        m.box(vec3{-0.015f, 0.0f, 0.0f}, vec3{0.002f, 0.014f, 0.0015f});
        m.box(vec3{ 0.015f, 0.0f, 0.0f}, vec3{0.002f, 0.014f, 0.0015f});
        m.box(vec3{0.0f,  0.012f, 0.0f}, vec3{0.015f, 0.002f, 0.0015f});
        m.box(vec3{0.0f, -0.012f, 0.0f}, vec3{0.015f, 0.002f, 0.0015f});
        m.cyl(vec3{0.0f, 0.011f, 0.002f}, vec3{0.0f, -0.011f, 0.002f}, 0.0018f, 0.0012f, 20, true);
        m.X = X0;
    }

    for (int s = -1; s <= 1; s += 2) {
        float sf = (float)s;
        m.st = S(0x5A3520, M_CLOTH, 0.75f, 0.0f, 0.0f);
        m.box(vec3{sf * 0.1405f, 0.030f, 0.0f}, vec3{0.0065f, 0.010f, 0.005f});
        std::vector<vec3> ring;
        ring.push_back(vec3{sf * 0.144f, 0.010f, 0.0f});
        ring.push_back(vec3{sf * 0.144f, 0.050f, 0.0f});
        for (int k = 1; k <= 6; ++k) {
            float th = PI * (float)k / 6.0f;
            ring.push_back(vec3{sf * 0.144f, 0.030f + 0.020f * std::cos(th), 0.020f * std::sin(th)});
        }
        m.st = S(0x8A7A5A, M_METAL, 0.55f, 0.0f, 0.8f);
        m.tube(ring, 0.003f, 20);
        m.cyl(vec3{sf * 0.146f, 0.030f, 0.0f}, vec3{sf * 0.149f, 0.030f, 0.0f}, 0.003f, 0.003f, 20, true);
    }

    m.st = S(0x4A2A18, M_CLOTH, 0.78f, 0.0f, 0.0f);
    for (int s = -1; s <= 1; s += 2) {
        float sf = (float)s;
        std::vector<vec3> sidePath;
        sidePath.push_back(vec3{sf * A, yBot(1.0f), 0.0f});
        sidePath.push_back(vec3{sf * A, yTop(1.0f), 0.0f});
        m.tube(sidePath, 0.004f, 20);
    }
    std::vector<vec3> bottomPath;
    for (int k = 0; k <= 6; ++k) {
        float u = -1.0f + 2.0f * (float)k / 6.0f;
        bottomPath.push_back(vec3{A * u, yBot(u), 0.0f});
    }
    m.tube(bottomPath, 0.004f, 20);
    std::vector<vec3> flapEdge;
    for (int k = 0; k <= 6; ++k) {
        float u = -0.96f + 1.92f * (float)k / 6.0f;
        float v = vEnd(u);
        vec3 P = bagPt(u, v, 1.0f);
        vec3 N = frontNormal(u, v);
        flapEdge.push_back(P + N * 0.0018f);
    }
    m.tube(flapEdge, 0.0018f, 20);

    m.st = S(0xC8A878, M_CLOTH, 0.85f, 0.0f, 0.0f);
    for (int k = 0; k < 16; ++k) {
        float u = -0.88f + 1.76f * (float)k / 15.0f;
        float v = vEnd(u) + 0.13f;
        vec3 P = bagPt(u, v, 1.0f);
        vec3 N = frontNormal(u, v);
        vec3 Pu = bagPt(u + 0.01f, v, 1.0f) - bagPt(u - 0.01f, v, 1.0f);
        vec3 Pv = bagPt(u, v + 0.01f, 1.0f) - bagPt(u, v - 0.01f, 1.0f);
        vec3 tu = norm(Pu);
        vec3 tv = norm(Pv);
        vec3 C = P + N * 0.0043f;
        vec3 a = C - tu * 0.003f - tv * 0.0008f;
        vec3 b = C + tu * 0.003f - tv * 0.0008f;
        vec3 c = C + tu * 0.003f + tv * 0.0008f;
        vec3 d = C - tu * 0.003f + tv * 0.0008f;
        m.quad(a, b, c, d);
        m.quad(a, d, c, b);
    }

    m.st = S(0x8A7A5A, M_METAL, 0.55f, 0.0f, 0.8f);
    for (int s = -1; s <= 1; s += 2) {
        float us = 0.5f * (float)s;
        vec3 P = bagPt(us, -0.78f, 1.0f);
        vec3 N = frontNormal(us, -0.78f);
        m.cyl(P + N * 0.0023f, P + N * 0.0050f, 0.003f, 0.003f, 20, true);
    }
    for (int s = -1; s <= 1; s += 2) {
        float us = 0.7f * (float)s;
        vec3 P = bagPt(us, 0.35f, -1.0f);
        vec3 N = frontNormal(us, 0.35f) * -1.0f;
        m.cyl(P + N * 0.0030f, P + N * 0.0055f, 0.003f, 0.003f, 20, true);
    }

    m.X = X0;
}

static void dsBackpackSoft(MB &m){
  if (NightMesh::append<grid_placed_dsBackpackSoft>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng rng(123);
    const int RN = 15;
    const float YL[15] = {-0.218f,-0.214f,-0.207f,-0.196f,-0.180f,-0.155f,-0.120f,-0.075f,-0.022f,0.035f,0.092f,0.140f,0.176f,0.196f,0.203f};
    const float WL[15] = {0.039f,0.070f,0.099f,0.122f,0.134f,0.141f,0.142f,0.142f,0.141f,0.138f,0.133f,0.127f,0.120f,0.110f,0.087f};
    const float DL[15] = {0.016f,0.030f,0.043f,0.053f,0.061f,0.066f,0.068f,0.069f,0.069f,0.068f,0.066f,0.063f,0.059f,0.055f,0.043f};
    const float CX = 0.014f;
    auto prof = [&](float y, float &w, float &d){
        int i=0; while(i<13 && y>YL[i+1]) ++i;
        float f=clampf((y-YL[i])/(YL[i+1]-YL[i]),0.f,1.f);
        w=WL[i]+(WL[i+1]-WL[i])*f;
        d=DL[i]+(DL[i+1]-DL[i])*f;
    };
    auto lumpF = [&](float y, float a){ return 0.0018f*std::sin(y*31.f+1.3f)*(1.f-a*a); };
    auto lumpB = [&](float y, float a){ return 0.0013f*std::sin(y*27.f+2.4f)*(1.f-a*a); };
    auto front = [&](float y, float t)->vec3{
        float w,d; prof(y,w,d);
        float tt=clampf(t,-1.f,1.f), a=std::fabs(tt);
        float xf=CX-d, xs=CX-0.56f*d;
        float x=xf+(xs-xf)*std::pow(a,2.2f)-lumpF(y,a);
        return vec3{x,y,w*tt};
    };
    auto back = [&](float y, float t)->vec3{
        float w,d; prof(y,w,d);
        float tt=clampf(t,-1.f,1.f), a=std::fabs(tt);
        float xb=CX+d, xs=CX-0.56f*d;
        float x=xb+(xs-xb)*std::pow(a,2.f)+lumpB(y,a);
        return vec3{x,y,w*tt};
    };
    auto frontZ = [&](float y, float z)->vec3{
        float w,d; prof(y,w,d);
        float t=clampf(z/w,-1.f,1.f), a=std::fabs(t);
        float xf=CX-d, xs=CX-0.56f*d;
        float x=xf+(xs-xf)*std::pow(a,2.2f)-lumpF(y,a);
        return vec3{x,y,z};
    };
    auto backZ = [&](float y, float z)->vec3{
        float w,d; prof(y,w,d);
        float t=clampf(z/w,-1.f,1.f), a=std::fabs(t);
        float xb=CX+d, xs=CX-0.56f*d;
        float x=xb+(xs-xb)*std::pow(a,2.f)+lumpB(y,a);
        return vec3{x,y,z};
    };
    auto sideZ = [&](float y, float x, float sg)->vec3{
        float w,d; prof(y,w,d);
        float xf=CX-d, xb=CX+d, xs=CX-0.56f*d;
        float t;
        if(x>=xs) t=std::pow(clampf((xb-x)/(xb-xs),0.f,1.f),0.5f);
        else t=std::pow(clampf((x-xf)/(xs-xf),0.f,1.f),1.f/2.2f);
        return vec3{x,y,sg*w*t};
    };
    auto pockX = [&](float y, float z)->vec3{
        vec3 b=frontZ(y,z);
        float u=clampf(z/0.095f,-1.f,1.f);
        float v=clampf((y+0.067f)/0.085f,-1.f,1.f);
        float bu=std::pow(std::max(0.f,1.f-u*u),0.55f);
        float bv=std::pow(std::max(0.f,1.f-v*v),0.50f);
        return vec3{b.x-0.003f-0.024f*bu*bv,y,z};
    };
    auto arcBase = [&](float y, int k)->vec3{
        const float tt[7]={0.62f,0.80f,0.94f,1.0f,0.92f,0.78f,0.62f};
        if(k<=3) return front(y,tt[k]);
        return back(y,tt[k]);
    };
    auto arcP = [&](float y, int k, float sg, float off)->vec3{
        vec3 p=arcBase(y,k);
        p.z*=sg;
        float rx=p.x-CX, rz=p.z;
        float l=std::sqrt(rx*rx+rz*rz); if(l<1e-4f) l=1.f;
        p.x+=rx/l*off; p.z+=rz/l*off;
        return p;
    };
    auto mzP = [&](float w, float s, float hw)->vec3{
        float z=0.104f*w, y=0.126f+0.046f*(1.f-w*w);
        float dy=-0.092f*w, dz=0.104f, il=1.f/std::sqrt(dy*dy+dz*dz), h=hw*s;
        return frontZ(y+dz*il*h,z-dy*il*h);
    };
    auto pzP = [&](float w, float s, float hw)->vec3{
        float z=0.090f*w, y=-0.004f+0.009f*(1.f-w*w);
        float dy=-0.018f*w, dz=0.090f, il=1.f/std::sqrt(dy*dy+dz*dz), h=hw*s;
        return pockX(y+dz*il*h,z-dy*il*h);
    };
    auto q4 = [&](vec3 a, vec3 b, vec3 c, vec3 d, float sg){
        if(sg>0.f) m.quad(a,b,c,d); else m.quad(b,a,d,c);
    };
    auto strip = [&](auto fn, int segs, float off){
        for(int i=0;i<segs;i++){
            float w0=-1.f+2.f*i/segs, w1=-1.f+2.f*(i+1)/segs;
            vec3 a=fn(w0,-1.f), b=fn(w1,-1.f), c=fn(w1,1.f), d=fn(w0,1.f);
            a.x-=off; b.x-=off; c.x-=off; d.x-=off;
            m.quad(a,b,c,d);
        }
    };
    const int NC = 16;
    m.st = S(0x586a4e, M_CLOTH, 0.93f);
    for(int j=0;j<RN-1;j++){
        for(int i=0;i<NC;i++){
            float t0=-1.f+2.f*i/NC, t1=-1.f+2.f*(i+1)/NC;
            m.quad(front(YL[j],t0),front(YL[j],t1),front(YL[j+1],t1),front(YL[j+1],t0));
            m.quad(back(YL[j],t1),back(YL[j],t0),back(YL[j+1],t0),back(YL[j+1],t1));
        }
    }
    for(int i=0;i<NC;i++){
        float t0=-1.f+2.f*i/NC, t1=-1.f+2.f*(i+1)/NC;
        m.quad(front(YL[RN-1],t0),front(YL[RN-1],t1),back(YL[RN-1],t1),back(YL[RN-1],t0));
        m.quad(front(YL[0],t1),front(YL[0],t0),back(YL[0],t0),back(YL[0],t1));
    }
    m.st = S(0x3a4a36, M_CLOTH, 0.90f);
    for(int sIdx=-1;sIdx<=1;sIdx+=2){
        float sg=(float)sIdx;
        for(int j=0;j<10;j++){
            float y0=-0.028f+0.0206f*j, y1=y0+0.0206f;
            vec3 f0=front(y0,sg*0.92f), f1=front(y1,sg*0.92f);
            vec3 b0=back(y0,sg*0.92f), b1=back(y1,sg*0.92f);
            float w0,d0,w1,d1; prof(y0,w0,d0); prof(y1,w1,d1);
            vec3 r0=vec3{CX-0.56f*d0,y0,sg*(w0+0.0032f)};
            vec3 r1=vec3{CX-0.56f*d1,y1,sg*(w1+0.0032f)};
            q4(f1,f0,r0,r1,sg);
            q4(r1,r0,b0,b1,sg);
        }
    }
    for(int j=0;j<7;j++){
        float y0=0.026f+0.0183f*j, y1=y0+0.0183f;
        vec3 a=frontZ(y0,-0.0040f), b=frontZ(y0,0.0040f), c=frontZ(y1,0.0040f), d=frontZ(y1,-0.0040f);
        a.x-=0.0014f; b.x-=0.0014f; c.x-=0.0014f; d.x-=0.0014f;
        m.quad(a,b,c,d);
    }
    for(int k=-1;k<=1;k+=2){
        float zc=0.055f*(float)k;
        for(int j=0;j<8;j++){
            float y0=-0.150f+0.0375f*j, y1=y0+0.0375f;
            vec3 a=backZ(y0,zc+0.0032f), b=backZ(y0,zc-0.0032f), c=backZ(y1,zc-0.0032f), d=backZ(y1,zc+0.0032f);
            a.x+=0.0014f; b.x+=0.0014f; c.x+=0.0014f; d.x+=0.0014f;
            m.quad(a,b,c,d);
        }
    }
    m.st = S(0x4d5f45, M_CLOTH, 0.94f);
    const int PC=10, PR=7;
    for(int j=0;j<PR;j++){
        float y0=-0.152f+0.170f*j/PR, y1=-0.152f+0.170f*(j+1)/PR;
        for(int i=0;i<PC;i++){
            float z0=-0.095f+0.190f*i/PC, z1=-0.095f+0.190f*(i+1)/PC;
            m.quad(pockX(y0,z0),pockX(y0,z1),pockX(y1,z1),pockX(y1,z0));
        }
    }
    m.st = S(0x232628, M_CLOTH, 0.85f);
    strip([&](float w, float s){ return mzP(w,s,0.0085f); }, 14, 0.0012f);
    m.st = S(0xb3afa4, M_METAL, 0.48f, 0.f, 0.55f);
    strip([&](float w, float s){ return mzP(w,s,0.0026f); }, 14, 0.0026f);
    const float MW[10] = {-0.92f,-0.74f,-0.56f,-0.20f,-0.02f,0.16f,0.34f,0.52f,0.70f,0.88f};
    for(int i=0;i<10;i++){
        vec3 p=mzP(MW[i],0.f,0.f); p.x-=0.0040f;
        m.box(p,vec3{0.0022f,0.0036f,0.0022f});
    }
    for(int e=0;e<2;e++){
        vec3 p=mzP(e==0?-1.f:1.f,0.f,0.f); p.x-=0.0034f;
        m.box(p,vec3{0.0024f,0.0072f,0.0030f});
    }
    m.st = S(0x7c7f83, M_METAL, 0.50f, 0.f, 0.65f);
    vec3 sp=mzP(-0.40f,0.f,0.f);
    sp.x-=0.0045f; sp.y-=0.0015f;
    m.roundBox(sp,vec3{0.0040f,0.0072f,0.0062f},0.0012f);
    float a1=0.20f+rng.r(-0.05f,0.05f);
    m.st = S(0x6a4526, M_PLAIN, 0.72f);
    m.X = X0*mTrans(vec3{sp.x-0.0005f,sp.y-0.0135f,sp.z-0.001f})*mQuat(qaxis(vec3{1,0,0},a1));
    m.box(vec3{0,0,0},vec3{0.0022f,0.0120f,0.0052f});
    m.st = S(0x909396, M_METAL, 0.50f, 0.f, 0.70f);
    m.box(vec3{0,-0.0125f,0},vec3{0.0024f,0.0038f,0.0055f});
    m.X = X0;
    m.st = S(0x232628, M_CLOTH, 0.85f);
    strip([&](float w, float s){ return pzP(w,s,0.0080f); }, 12, 0.0012f);
    m.st = S(0xb3afa4, M_METAL, 0.48f, 0.f, 0.55f);
    strip([&](float w, float s){ return pzP(w,s,0.0024f); }, 12, 0.0024f);
    const float PW[8] = {-0.90f,-0.70f,-0.50f,-0.10f,0.10f,0.55f,0.75f,0.92f};
    for(int i=0;i<8;i++){
        vec3 p=pzP(PW[i],0.f,0.f); p.x-=0.0036f;
        m.box(p,vec3{0.0018f,0.0032f,0.0018f});
    }
    for(int e=0;e<2;e++){
        vec3 p=pzP(e==0?-1.f:1.f,0.f,0.f); p.x-=0.0030f;
        m.box(p,vec3{0.0020f,0.0062f,0.0028f});
    }
    m.st = S(0x7c7f83, M_METAL, 0.50f, 0.f, 0.65f);
    vec3 pp=pzP(0.34f,0.f,0.f);
    pp.x-=0.0045f; pp.y-=0.0010f;
    m.roundBox(pp,vec3{0.0036f,0.0066f,0.0056f},0.0011f);
    float a2=-0.16f+rng.r(-0.05f,0.05f);
    m.st = S(0x6a4526, M_PLAIN, 0.72f);
    m.X = X0*mTrans(vec3{pp.x-0.0005f,pp.y-0.0125f,pp.z-0.001f})*mQuat(qaxis(vec3{1,0,0},a2));
    m.box(vec3{0,0,0},vec3{0.0020f,0.0110f,0.0046f});
    m.st = S(0x909396, M_METAL, 0.50f, 0.f, 0.70f);
    m.box(vec3{0,-0.0115f,0},vec3{0.0022f,0.0035f,0.0049f});
    m.X = X0;
    m.st = S(0x394138, M_CLOTH, 0.95f);
    auto meshP = [&](float y, float u, float sg)->vec3{
        float x=-0.044f+0.043f*(u+1.f);
        vec3 b=sideZ(y,x,sg);
        float v=clampf((y+0.101f)/0.065f,-1.f,1.f);
        float bu=std::pow(std::max(0.f,1.f-u*u),0.55f);
        float bv=std::pow(std::max(0.f,1.f-v*v),0.50f);
        return vec3{x,y,sg*(std::fabs(b.z)-0.0040f+0.0110f*bu*bv)};
    };
    const int MC=8, MR=5;
    for(int sIdx=-1;sIdx<=1;sIdx+=2){
        float sg=(float)sIdx;
        for(int j=0;j<MR;j++){
            float y0=-0.166f+0.130f*j/MR, y1=-0.166f+0.130f*(j+1)/MR;
            for(int i=0;i<MC;i++){
                float u0=-1.f+2.f*i/MC, u1=-1.f+2.f*(i+1)/MC;
                vec3 a=meshP(y0,u0,sg), b=meshP(y0,u1,sg), c=meshP(y1,u1,sg), d=meshP(y1,u0,sg);
                q4(a,b,c,d,sg);
            }
        }
    }
    m.st = S(0x1c1f20, M_RUBBER, 0.80f);
    for(int sIdx=-1;sIdx<=1;sIdx+=2){
        float sg=(float)sIdx;
        std::vector<vec3> tp;
        for(int k=0;k<7;k++) tp.push_back(arcP(-0.041f,k,sg,0.0020f));
        m.tube(tp,0.0035f,20);
    }
    m.st = S(0x2a2d2c, M_CLOTH, 0.90f);
    const float SY[2]={0.030f,0.105f};
    for(int sIdx=-1;sIdx<=1;sIdx+=2){
        float sg=(float)sIdx;
        for(int h=0;h<2;h++){
            float ys=SY[h];
            for(int k=0;k<6;k++){
                float yl=ys-0.010f, yh=ys+0.010f;
                vec3 A=arcP(yl,k,sg,0.0038f), B=arcP(yl,k+1,sg,0.0038f);
                vec3 C=arcP(yh,k+1,sg,0.0038f), D=arcP(yh,k,sg,0.0038f);
                q4(A,B,C,D,sg);
                vec3 Ai=arcP(yl,k,sg,-0.0040f), Bi=arcP(yl,k+1,sg,-0.0040f);
                vec3 Di=arcP(yh,k,sg,-0.0040f), Ci=arcP(yh,k+1,sg,-0.0040f);
                q4(Ai,Bi,B,A,sg);
                q4(D,C,Ci,Di,sg);
            }
        }
    }
    for(int sIdx=-1;sIdx<=1;sIdx+=2){
        float sg=(float)sIdx;
        for(int h=0;h<2;h++){
            float ys=SY[h], w,d; prof(ys,w,d);
            float xs=CX-0.56f*d, zc=sg*(w+0.0055f);
            m.st = S(0x1f2326, M_PLAIN, 0.58f);
            m.roundBox(vec3{xs,ys,zc},vec3{0.021f,0.0135f,0.0030f},0.0012f);
            m.box(vec3{xs+0.007f,ys,zc},vec3{0.005f,0.009f,0.0033f});
            m.st = S(0x2a2d2c, M_CLOTH, 0.90f);
            m.box(vec3{xs+0.010f,ys-0.025f,sg*(w+0.0050f)},vec3{0.007f,0.014f,0.0026f});
        }
    }
    m.st = S(0x2e3135, M_CLOTH, 0.90f);
    std::vector<vec3> hp = {
        vec3{0.012f,0.196f,-0.052f}, vec3{0.012f,0.2015f,-0.048f},
        vec3{0.012f,0.2065f,-0.034f}, vec3{0.012f,0.2085f,-0.012f},
        vec3{0.012f,0.2085f,0.012f}, vec3{0.012f,0.2065f,0.034f},
        vec3{0.012f,0.2015f,0.048f}, vec3{0.012f,0.196f,0.052f}
    };
    m.tube(hp,0.0085f,20);
    m.st = S(0x464a50, M_RUBBER, 0.82f);
    m.cyl(vec3{0.012f,0.2085f,-0.020f},vec3{0.012f,0.2085f,0.020f},0.0105f,0.0105f,20,true);
    m.st = S(0x3b3e42, M_CLOTH, 0.88f);
    for(int e=-1;e<=1;e+=2){
        m.roundBox(vec3{0.006f,0.2005f,0.052f*(float)e},vec3{0.013f,0.0045f,0.0105f},0.0012f);
    }
    m.X = X0;
}
