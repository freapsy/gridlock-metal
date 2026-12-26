// What stays in the pavement of street furniture that a car has knocked down.
#pragma once
static void dsLampStump(MB &m) {
  if (NightMesh::append<grid_placed_dsLampStump>(m, 123u)) return;
  const mat4 X0 = m.X;
  Rng r(4109);
  const float yaw = 0.24f;
  const mat4 mImp = X0 * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, -yaw));

  const auto matSidewalk     = S(0xb0aa9e, M_STONE,    0.87f, 0.f, 0.00f);
  const auto matSidewalkEdge = S(0x9d978b, M_ROCK,     0.93f, 0.f, 0.00f);
  const auto matCrack        = S(0x4c4842, M_ROCK,     0.96f, 0.f, 0.00f);
  const auto matSoil         = S(0x43372b, M_ROCK,     0.97f, 0.f, 0.00f);
  const auto matConcrete     = S(0xa09a8e, M_STONE,    0.89f, 0.f, 0.00f);
  const auto matConcreteRaw  = S(0xb5afa3, M_ROCK,     0.93f, 0.f, 0.00f);
  const auto matConcreteDark = S(0x7c776e, M_STONE,    0.92f, 0.f, 0.00f);
  const auto matRebar        = S(0x693d27, M_METAL,    0.86f, 0.f, 0.36f);
  const auto matBolt         = S(0x787671, M_METAL,    0.55f, 0.f, 0.72f);
  const auto matBoltRust     = S(0x6d452b, M_METAL,    0.78f, 0.f, 0.45f);
  const auto matBoltBreak    = S(0x9b9892, M_METAL,    0.45f, 0.f, 0.85f);
  const auto matSteelGalv    = S(0x82888e, M_METAL,    0.55f, 0.f, 0.74f);
  const auto matSteelInner   = S(0x2a2421, M_METAL,    0.90f, 0.f, 0.28f);
  const auto matSteelRim     = S(0x96928c, M_METAL,    0.45f, 0.f, 0.86f);
  const auto matCoatDark     = S(0x3b4146, M_CARPAINT, 0.64f, 0.f, 0.22f);
  const auto matRust         = S(0x6a3c22, M_METAL,    0.85f, 0.f, 0.32f);
  const auto matConduit      = S(0x45484b, M_RUBBER,   0.72f, 0.f, 0.00f);
  const auto matCableBlk     = S(0x1f2225, M_RUBBER,   0.58f, 0.f, 0.00f);
  const auto matWireBrn      = S(0x6f3d23, M_RUBBER,   0.55f, 0.f, 0.00f);
  const auto matWireBlu      = S(0x2b5885, M_RUBBER,   0.55f, 0.f, 0.00f);
  const auto matWireYgn      = S(0x8b9e30, M_RUBBER,   0.55f, 0.f, 0.00f);
  const auto matWireGry      = S(0x70757a, M_RUBBER,   0.55f, 0.f, 0.00f);
  const auto matCopper       = S(0xba6e3c, M_METAL,    0.46f, 0.f, 0.86f);
  const auto matPlastic      = S(0xb8b2a5, M_PLAIN,    0.68f, 0.f, 0.00f);

  const vec3 pierOrig = vec3{0.01f, -0.045f, 0.0f};
  const float pierTilt = 0.18f;
  const float pierTopY = 0.085f;
  const float plateExtra = 0.17f;
  const vec3 hingeLocal = vec3{0.145f, pierTopY, 0.0f};

  const mat4 mPier = mImp * mTrans(pierOrig) * mQuat(qaxis(vec3{0.f, 0.f, 1.f}, -pierTilt));
  const mat4 mPlate = mPier * mTrans(hingeLocal)
                    * mQuat(qaxis(vec3{0.f, 0.f, 1.f}, -plateExtra))
                    * mTrans(vec3{-hingeLocal.x, 0.0f, 0.0f});

  auto rotZneg = [](vec3 p, float a) -> vec3 {
    float c = std::cos(a), s = std::sin(a);
    return vec3{p.x * c + p.y * s, -p.x * s + p.y * c, p.z};
  };
  auto pierToImp = [&](vec3 p) -> vec3 { return pierOrig + rotZneg(p, pierTilt); };
  auto plateToPier = [&](vec3 p) -> vec3 {
    return hingeLocal + rotZneg(vec3{p.x - hingeLocal.x, p.y, p.z}, plateExtra);
  };
  auto plateToImp = [&](vec3 p) -> vec3 { return pierToImp(plateToPier(p)); };

  auto soilY = [](float x, float z) -> float {
    float d = std::sqrt(x * x + z * z);
    float t = clampf(d / 0.25f, 0.0f, 1.0f);
    return -0.095f + 0.080f * t * t;
  };
  auto surfY = [&](float x, float z) -> float {
    float d = std::sqrt(x * x + z * z);
    if (d < 0.205f) return soilY(x, z);
    if (d < 0.315f) return 0.015f;
    return 0.002f;
  };

  auto addChunk = [&](vec3 c, vec3 rad, float rx, float ry, float rz, const decltype(matConcrete) &mat) {
    m.X = mImp * mTrans(c) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, ry))
               * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, rx))
               * mQuat(qaxis(vec3{0.f, 0.f, 1.f}, rz));
    m.st = mat;
    const int N = 6;
    vec3 ring[3][6];
    float ys[3] = {-rad.y * r.r(0.82f, 1.0f), rad.y * r.r(-0.18f, 0.22f), rad.y * r.r(0.75f, 1.02f)};
    float rs[3] = {r.r(0.68f, 0.88f), r.r(0.92f, 1.12f), r.r(0.62f, 0.86f)};
    for (int j = 0; j < 3; ++j) {
      for (int i = 0; i < N; ++i) {
        float a = float(i) * TAU / float(N) + r.r(-0.18f, 0.18f);
        float kr = rs[j] * r.r(0.82f, 1.18f);
        ring[j][i] = vec3{std::cos(a) * rad.x * kr, ys[j] + r.r(-0.16f, 0.16f) * rad.y,
                          std::sin(a) * rad.z * kr};
      }
    }
    for (int j = 0; j < 2; ++j) {
      for (int i = 0; i < N; ++i) {
        int ni = (i + 1) % N;
        m.quad(ring[j][i], ring[j + 1][i], ring[j + 1][ni], ring[j][ni]);
      }
    }
    m.quad(ring[2][0], ring[2][3], ring[2][2], ring[2][1]);
    m.quad(ring[2][0], ring[2][5], ring[2][4], ring[2][3]);
    m.quad(ring[0][0], ring[0][1], ring[0][2], ring[0][3]);
    m.quad(ring[0][0], ring[0][3], ring[0][4], ring[0][5]);
  };

  // 1. Soil crater pit + sealed center floor (tucked inside sidewalk collar)
  m.X = mImp;
  m.st = matSoil;
  {
    const int NA = 18, NR = 3;
    float rVals[4] = {0.245f, 0.185f, 0.115f, 0.040f};
    vec3 g[4][18];
    for (int ir = 0; ir <= NR; ++ir) {
      for (int ia = 0; ia < NA; ++ia) {
        float a = float(ia) * TAU / float(NA);
        float rr = rVals[ir] * (1.0f + 0.06f * std::sin(a * 3.0f + 0.5f));
        float x = std::cos(a) * rr, z = std::sin(a) * rr;
        float y = (ir == 0) ? -0.010f : soilY(x, z) + r.r(-0.005f, 0.005f);
        g[ir][ia] = vec3{x, y, z};
      }
    }
    for (int ir = 0; ir < NR; ++ir) {
      for (int ia = 0; ia < NA; ++ia) {
        int na = (ia + 1) % NA;
        m.quad(g[ir][ia], g[ir + 1][ia], g[ir + 1][na], g[ir][na]);
      }
    }
    m.cyl(vec3{0.0f, -0.106f, 0.0f}, vec3{0.0f, -0.090f, 0.0f}, 0.046f, 0.046f, 10, true);
  }

  // 2. Continuous broken NY sidewalk concrete collar (32 edges, r = 0.24..0.36 m, 3 cracks)
  {
    const int NS = 32;
    vec3 oTop[32], iTop[32], oBot[32], iBot[32];
    for (int i = 0; i < NS; ++i) {
      float a = float(i) * TAU / float(NS);
      float ca = std::cos(a), sa = std::sin(a);
      float wave = 0.032f * std::sin(a * 3.0f + 0.4f) + 0.022f * std::cos(a * 5.0f - 0.8f)
                 + 0.014f * std::sin(a * 9.0f + 1.3f) + r.r(-0.014f, 0.014f);
      float rOut = clampf(0.302f + wave, 0.24f, 0.36f);
      float rIn = clampf(0.194f + (ca < 0.0f ? -ca * 0.020f : -0.008f) + r.r(-0.006f, 0.006f), 0.165f, rOut - 0.042f);
      float heave = std::max(0.0f, ca) * 0.022f;
      float yIn = 0.012f + heave + 0.003f * std::sin(a * 4.0f + 0.2f);
      float yOut = 0.006f + heave * 0.18f + 0.003f * std::cos(a * 3.0f - 0.5f);
      oTop[i] = vec3{ca * rOut, yOut, sa * rOut};
      iTop[i] = vec3{ca * rIn,  yIn,  sa * rIn};
      oBot[i] = vec3{ca * rOut, -0.024f, sa * rOut};
      iBot[i] = vec3{ca * rIn,  -0.028f, sa * rIn};
    }
    m.st = matSidewalk;
    for (int i = 0; i < NS; ++i) {
      int ni = (i + 1) % NS;
      m.quad(oTop[i], iTop[i], iTop[ni], oTop[ni]);
    }
    m.st = matSidewalkEdge;
    for (int i = 0; i < NS; ++i) {
      int ni = (i + 1) % NS;
      m.quad(oBot[i], oTop[i], oTop[ni], oBot[ni]);
      m.quad(iBot[i], iBot[ni], iTop[ni], iTop[i]);
    }
    // 3 fine dark hairline cracks running outward from crater rim to broken outer edge
    m.st = matCrack;
    const int cIdx[3] = {2, 13, 23};
    const float zig[3][4] = {
      {0.25f, 0.72f, 0.35f, 0.62f},
      {0.68f, 0.28f, 0.64f, 0.38f},
      {0.32f, 0.78f, 0.42f, 0.70f}
    };
    for (int c = 0; c < 3; ++c) {
      int i0 = cIdx[c], i1 = (i0 + 1) % NS;
      std::vector<vec3> pts;
      for (int s = 0; s < 4; ++s) {
        float t = float(s) / 3.0f;
        float u = zig[c][s];
        vec3 pIn  = lerp(iTop[i0], iTop[i1], u);
        vec3 pOut = lerp(oTop[i0], oTop[i1], u);
        vec3 p = lerp(pIn, pOut, t);
        p.y += 0.0014f;
        pts.push_back(p);
      }
      m.tube(pts, 0.0030f, 4);
    }
  }

  // 3. Tilted concrete foundation pier with chipped -X/+Z corner
  m.X = mPier;
  {
    const int NP = 18, NY = 3;
    float pY[4] = {-0.125f, -0.030f, 0.055f, pierTopY};
    float pR[4] = {0.236f, 0.224f, 0.214f, 0.198f};
    vec3 pg[4][18];
    for (int j = 0; j <= NY; ++j) {
      for (int i = 0; i < NP; ++i) {
        float a = float(i) * TAU / float(NP);
        float ca = std::cos(a), sa = std::sin(a);
        float spall = (j >= 2 && ca < -0.35f && sa > 0.25f) ? 0.036f * (-ca - 0.3f) : 0.0f;
        float rearChip = (j == 3 && ca < -0.55f) ? 0.015f * (-ca - 0.5f) : 0.0f;
        float rr = pR[j] - spall + r.r(-0.008f, 0.008f);
        float yy = pY[j] - rearChip * 0.8f - spall * 0.45f + (j == 3 ? r.r(-0.003f, 0.002f) : 0.0f);
        pg[j][i] = vec3{ca * rr, yy, sa * rr};
      }
    }
    for (int j = 0; j < NY; ++j) {
      for (int i = 0; i < NP; ++i) {
        int ni = (i + 1) % NP;
        float midA = float(i) * TAU / float(NP);
        bool rawFace = (j >= 1 && std::cos(midA) < -0.3f && std::sin(midA) > 0.15f);
        m.st = rawFace ? matConcreteRaw : matConcrete;
        m.quad(pg[j][i], pg[j + 1][i], pg[j + 1][ni], pg[j][ni]);
      }
    }
    m.st = matConcrete;
    for (int i = 0; i < NP; ++i) {
      int ni = (i + 1) % NP;
      float a0 = float(i) * TAU / float(NP), a1 = float(ni) * TAU / float(NP);
      vec3 c0 = vec3{std::cos(a0) * 0.028f, pierTopY - 0.004f, std::sin(a0) * 0.028f};
      vec3 c1 = vec3{std::cos(a1) * 0.028f, pierTopY - 0.004f, std::sin(a1) * 0.028f};
      m.quad(pg[3][i], c0, c1, pg[3][ni]);
    }
  }

  // 4. Concrete chunks (Betonbrocken) & small rubble, all strictly within 0.42 m radius
  const float cx[8]  = {-0.24f, -0.28f, -0.18f,  0.22f,  0.26f,  0.04f, -0.30f,  0.31f};
  const float cz[8]  = { 0.14f, -0.04f, -0.22f,  0.19f, -0.15f, -0.27f,  0.19f,  0.05f};
  const float crx[8] = {0.072f, 0.068f, 0.066f, 0.064f, 0.066f, 0.062f, 0.056f, 0.058f};
  const float cry[8] = {0.048f, 0.046f, 0.044f, 0.040f, 0.044f, 0.038f, 0.036f, 0.034f};
  const float crz[8] = {0.060f, 0.062f, 0.056f, 0.054f, 0.056f, 0.052f, 0.048f, 0.046f};
  const int cMat[8]  = {1, 0, 1, 2, 0, 2, 1, 0};
  for (int i = 0; i < 8; ++i) {
    float gy = surfY(cx[i], cz[i]);
    const auto &cm = cMat[i] == 0 ? matConcrete : (cMat[i] == 1 ? matConcreteRaw : matConcreteDark);
    addChunk(vec3{cx[i], gy + cry[i] * 0.36f, cz[i]}, vec3{crx[i], cry[i], crz[i]},
             r.r(-0.30f, 0.30f), r.r(0.0f, TAU), r.r(-0.30f, 0.30f), cm);
  }
  for (int i = 0; i < 10; ++i) {
    float a = float(i) * TAU / 10.0f + r.r(-0.22f, 0.22f);
    float d = r.r(0.20f, 0.355f);
    float x = std::cos(a) * d, z = std::sin(a) * d, s = r.r(0.020f, 0.036f);
    addChunk(vec3{x, surfY(x, z) + s * 0.28f, z}, vec3{s * r.r(0.9f, 1.25f), s * 0.65f, s * r.r(0.8f, 1.15f)},
             r.r(-0.45f, 0.45f), r.r(0.0f, TAU), r.r(-0.45f, 0.45f),
             i % 3 == 0 ? matConcreteRaw : matConcreteDark);
  }

  // 5. Exposed rusty rebar stubs from torn -X pier side
  m.X = mPier;
  m.st = matRebar;
  m.tube({vec3{-0.14f, 0.00f,  0.12f}, vec3{-0.22f, 0.03f,  0.15f}, vec3{-0.28f, 0.05f,  0.14f},
          vec3{-0.33f, 0.04f,  0.11f}, vec3{-0.36f, 0.02f,  0.09f}}, 0.0065f, 5);
  m.tube({vec3{-0.16f, -0.02f, 0.02f}, vec3{-0.23f, 0.01f,  0.03f}, vec3{-0.29f, 0.04f,  0.00f},
          vec3{-0.33f, 0.06f, -0.03f}, vec3{-0.35f, 0.05f, -0.05f}}, 0.0060f, 5);
  m.tube({vec3{-0.14f, 0.01f, -0.11f}, vec3{-0.20f, 0.03f, -0.15f}, vec3{-0.26f, 0.04f, -0.18f},
          vec3{-0.30f, 0.02f, -0.20f}, vec3{-0.32f, 0.00f, -0.21f}}, 0.0060f, 5);

  // 6. Anchor bolts (2 front intact, 1 rear bent/stretched, 1 rear sheared + loose nut)
  vec2 bPos[4] = {vec2{0.112f, -0.112f}, vec2{0.112f, 0.112f}, vec2{-0.112f, -0.112f}, vec2{-0.112f, 0.112f}};
  const float plateThick = 0.020f;
  for (int i = 0; i < 3; ++i) {
    vec3 pBase = vec3{bPos[i].x, pierTopY - 0.055f, bPos[i].y};
    vec3 pTopPlate = plateToPier(vec3{bPos[i].x, plateThick, bPos[i].y});
    vec3 pTip = plateToPier(vec3{bPos[i].x, plateThick + 0.038f, bPos[i].y});
    vec3 pWash = plateToPier(vec3{bPos[i].x, plateThick + 0.005f, bPos[i].y});
    vec3 pNut1 = plateToPier(vec3{bPos[i].x, plateThick + 0.024f, bPos[i].y});
    if (i == 2) {
      vec3 pMid = vec3{bPos[i].x + 0.006f, pierTopY + 0.020f, bPos[i].y};
      m.st = matBoltRust; m.cyl(pBase, pMid, 0.0105f, 0.0105f, 8, false);
      m.st = matBolt;     m.cyl(pMid, pTip, 0.0102f, 0.0102f, 8, true);
    } else {
      m.st = matBolt;     m.cyl(pBase, pTip, 0.0105f, 0.0105f, 8, true);
    }
    m.st = (i == 2) ? matBoltRust : matBolt;
    m.cyl(pTopPlate, pWash, 0.021f, 0.020f, 8, true);
    m.st = matBoltRust;
    m.cyl(pWash, pNut1, 0.017f, 0.017f, 6, true);
  }
  {
    vec3 s0 = vec3{bPos[3].x, pierTopY - 0.055f, bPos[3].y};
    vec3 s1 = vec3{bPos[3].x + 0.005f, pierTopY + 0.002f, bPos[3].y - 0.003f};
    vec3 s2 = vec3{bPos[3].x + 0.020f, pierTopY + 0.024f, bPos[3].y - 0.006f};
    m.st = matBoltRust;  m.tube({s0, s1, s2}, 0.0102f, 6);
    m.st = matBoltBreak; m.cyl(s2 - vec3{0.002f, 0.003f, 0.0f}, s2 + vec3{0.002f, 0.003f, 0.0f}, 0.010f, 0.009f, 6, true);
    m.X = mImp;
    float lx = -0.22f, lz = 0.22f, ly = surfY(lx, lz) + 0.006f;
    m.st = matBolt;      m.cyl(vec3{lx, ly, lz}, vec3{lx + 0.022f, ly + 0.005f, lz - 0.010f}, 0.020f, 0.020f, 8, true);
    m.st = matBoltRust;  m.cyl(vec3{lx + 0.004f, ly + 0.003f, lz - 0.002f}, vec3{lx + 0.021f, ly + 0.012f, lz - 0.009f}, 0.016f, 0.016f, 6, true);
    m.st = matBoltBreak; m.cyl(vec3{lx - 0.012f, ly - 0.002f, lz + 0.005f}, vec3{lx + 0.026f, ly + 0.010f, lz - 0.012f}, 0.010f, 0.010f, 6, true);
  }

  // 7. Steel octagonal flange plate, stepped collar, 4 gussets & welds
  m.X = mPlate;
  m.st = matCoatDark;
  {
    const int NF = 16;
    const float rIn = 0.060f;
    vec3 oT[16], oB[16], iT[16], iB[16];
    for (int i = 0; i < NF; ++i) {
      float a = float(i) * TAU / float(NF) + PI / 16.0f;
      float ca = std::cos(a), sa = std::sin(a);
      float rOut = std::min(0.174f / std::max(std::fabs(ca), std::fabs(sa)), 0.214f);
      float bend = (ca < -0.25f) ? 0.006f * (-ca - 0.25f) : 0.0f;
      oT[i] = vec3{ca * rOut, plateThick + bend, sa * rOut};
      oB[i] = vec3{ca * rOut, bend, sa * rOut};
      iT[i] = vec3{ca * rIn, plateThick, sa * rIn};
      iB[i] = vec3{ca * rIn, 0.0f, sa * rIn};
    }
    for (int i = 0; i < NF; ++i) {
      int ni = (i + 1) % NF;
      m.quad(oT[i], iT[i], iT[ni], oT[ni]);
      m.quad(oB[i], oB[ni], iB[ni], iB[i]);
      m.quad(oB[i], oT[i], oT[ni], oB[ni]);
      m.quad(iB[i], iB[ni], iT[ni], iT[i]);
    }
  }
  m.st = matCoatDark; m.cyl(vec3{0.0f, 0.016f, 0.0f}, vec3{0.0f, 0.118f, 0.0f}, 0.077f, 0.072f, 16, true);
  m.st = matRust;     m.cyl(vec3{0.0f, 0.019f, 0.0f}, vec3{0.0f, 0.032f, 0.0f}, 0.083f, 0.080f, 16, false);
  for (int k = 0; k < 4; ++k) {
    m.X = mPlate * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, float(k) * PI * 0.5f));
    float hw = 0.0055f, x0 = 0.058f, x1 = 0.146f, y0 = 0.018f, yToe = 0.038f, y1 = 0.132f;
    float bk = (k == 0) ? 0.012f : 0.0f;
    vec3 p0{x0, y0, hw}, p1{x1, y0, hw}, p2{x1, yToe, hw + bk * 0.35f}, p3{x0 + 0.014f, y1 - bk * 0.5f, hw + bk};
    vec3 q0{x0, y0, -hw}, q1{x1, y0, -hw}, q2{x1, yToe, -hw + bk * 0.35f}, q3{x0 + 0.014f, y1 - bk * 0.5f, -hw + bk};
    m.st = matCoatDark;
    m.quad(p0, p1, p2, p3); m.quad(q0, q3, q2, q1);
    m.quad(p1, q1, q2, p2); m.quad(p2, q2, q3, p3);
    m.quad(p3, q3, vec3{x0, y1, -hw}, vec3{x0, y1, hw});
    m.st = matRust;
    m.cyl(vec3{0.068f, 0.022f, 0.0f}, vec3{0.144f, 0.022f, 0.0f}, 0.008f, 0.008f, 6, true);
  }

  // 8. Kinked double-walled torn steel lamp pole (~0.60 m total height)
  m.X = mPlate;
  const int NC = 22, NRINGS = 18, NINN = 6;
  const float Lpole = 0.65f, wall = 0.0048f;
  auto poleSample = [&](float s, float phi, float rOff) -> vec3 {
    const int steps = 16;
    float ds = s / float(steps), ang = 0.0f, lat = 0.0f;
    vec3 c = vec3{0.0f, 0.016f, 0.0f};
    for (int j = 0; j < steps; ++j) {
      float sj = (float(j) + 0.5f) / float(steps) * s;
      float u = clampf((sj - 0.28f) / 0.20f, 0.0f, 1.0f);
      float sm = u * u * (3.0f - 2.0f * u);
      ang = 0.03f * clampf(sj / 0.28f, 0.0f, 1.0f) + 0.45f * sm + 0.05f * clampf((sj - 0.48f) / 0.52f, 0.0f, 1.0f);
      lat = -0.028f * sm;
      c += norm(vec3{std::sin(ang), std::cos(ang), lat}) * (Lpole * ds);
    }
    vec3 T = norm(vec3{std::sin(ang), std::cos(ang), lat});
    vec3 B = norm(vec3{0.0f, -T.z, T.y});
    vec3 N = norm(cross(T, B));
    float d1 = (s - 0.38f) / 0.075f, d2 = (s - 0.44f) / 0.050f;
    float kink = std::exp(-d1 * d1), kink2 = std::exp(-d2 * d2);
    float rBase = lerp(0.066f, 0.060f, s);
    float rN = rBase * (1.0f - 0.26f * kink - 0.07f * kink2);
    float rB = rBase * (1.0f + 0.18f * kink + 0.05f * kink2);
    float cp = std::cos(phi), sp = std::sin(phi);
    float fold = (cp > 0.0f ? cp * cp : 0.0f) * (0.017f * kink - 0.004f * kink2);
    float ripple = 0.0018f * std::sin(phi * 3.0f + s * 8.0f) * clampf(s - 0.18f, 0.0f, 1.0f);
    float flareU = clampf((s - 0.78f) / 0.18f, 0.0f, 1.0f);
    float flare = flareU * flareU * std::max(0.0f, -std::cos(phi - 0.5f)) * 0.022f;
    return c + N * ((rN + rOff - fold + ripple + flare) * cp)
             + B * ((rB + rOff + ripple + flare * 0.6f) * sp);
  };
  auto sCut = [](float phi) -> float {
    return 0.90f + 0.052f * std::sin(phi * 2.0f + 0.8f) + 0.040f * std::cos(phi * 3.0f - 0.4f)
         + 0.028f * std::cos(phi * 5.0f + 1.1f) - 0.042f * std::max(0.0f, std::cos(phi));
  };
  vec3 outer[18][22], inner[6][22];
  for (int ic = 0; ic < NC; ++ic) {
    float phi = float(ic) * TAU / float(NC), sc = sCut(phi);
    for (int ir = 0; ir < NRINGS; ++ir) outer[ir][ic] = poleSample(sc * (float(ir) / float(NRINGS - 1)), phi, 0.0f);
    for (int ir = 0; ir < NINN; ++ir)   inner[ir][ic] = poleSample(sc * (0.62f + 0.38f * (float(ir) / float(NINN - 1))), phi, -wall);
  }
  for (int ir = 0; ir < NRINGS - 1; ++ir) {
    m.st = (ir < 2) ? matCoatDark : matSteelGalv;
    for (int ic = 0; ic < NC; ++ic) { int nc = (ic + 1) % NC; m.quad(outer[ir][ic], outer[ir + 1][ic], outer[ir + 1][nc], outer[ir][nc]); }
  }
  m.st = matSteelInner;
  for (int ir = 0; ir < NINN - 1; ++ir)
    for (int ic = 0; ic < NC; ++ic) { int nc = (ic + 1) % NC; m.quad(inner[ir][ic], inner[ir][nc], inner[ir + 1][nc], inner[ir + 1][ic]); }
  m.st = matSteelRim;
  for (int ic = 0; ic < NC; ++ic) { int nc = (ic + 1) % NC; m.quad(outer[NRINGS - 1][ic], inner[NINN - 1][ic], inner[NINN - 1][nc], outer[NRINGS - 1][nc]); }

  // Torn service hatch frame on +Z side & internal terminal block
  m.st = matCoatDark;
  m.tube({poleSample(0.54f, 1.32f, 0.002f), poleSample(0.72f, 1.32f, 0.005f), poleSample(0.84f, 1.36f, 0.011f)}, 0.0045f, 5);
  m.tube({poleSample(0.54f, 1.84f, 0.002f), poleSample(0.72f, 1.84f, 0.004f), poleSample(0.82f, 1.80f, 0.008f)}, 0.0045f, 5);
  m.st = matRust;
  m.tube({poleSample(0.54f, 1.32f, 0.003f), poleSample(0.54f, 1.58f, 0.003f), poleSample(0.54f, 1.84f, 0.003f)}, 0.0045f, 5);
  m.X = mPlate * mTrans(poleSample(0.83f, 2.2f, -0.025f)) * mQuat(qaxis(vec3{0.f, 0.f, 1.f}, -0.55f)) * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, 0.25f));
  m.st = matPlastic; m.box(vec3{0.f, 0.f, 0.f}, vec3{0.018f, 0.026f, 0.012f});
  m.st = matBolt;
  m.cyl(vec3{-0.008f, 0.010f, 0.010f}, vec3{-0.008f, 0.010f, 0.015f}, 0.0035f, 0.0035f, 6, true);
  m.cyl(vec3{ 0.008f, 0.010f, 0.010f}, vec3{ 0.008f, 0.010f, 0.015f}, 0.0035f, 0.0035f, 6, true);

  // 9. Corrugated conduit & rubber sealing grommet rising out of pier
  m.X = mPier;
  m.st = matCableBlk; m.cyl(vec3{0.0f, 0.080f, 0.0f}, vec3{0.0f, 0.088f, 0.0f}, 0.036f, 0.033f, 12, true);
  m.st = matConduit;  m.cyl(vec3{0.0f, 0.015f, 0.0f}, vec3{0.0f, 0.125f, 0.0f}, 0.027f, 0.027f, 12, false);
  for (int i = 0; i < 4; ++i) {
    float cy = 0.088f + float(i) * 0.008f;
    m.cyl(vec3{0.0f, cy, 0.0f}, vec3{0.0f, cy + 0.0045f, 0.0f}, 0.031f, 0.031f, 10, true);
  }

  // 10. Main armored cable, drooping loop, conductors, copper strands & earthing strap
  m.X = mImp;
  vec3 cMouth = plateToImp(poleSample(0.84f, 0.0f, -0.055f));
  vec3 cTip   = cMouth + vec3{0.105f, 0.015f, 0.028f};
  m.st = matCableBlk;
  m.tube({
    pierToImp(vec3{0.0f, 0.02f, 0.0f}), pierToImp(vec3{0.0f, 0.095f, 0.0f}),
    plateToImp(poleSample(0.18f, 0.0f, -0.045f)), plateToImp(poleSample(0.42f, 0.0f, -0.032f)),
    plateToImp(poleSample(0.68f, 0.0f, -0.050f)), cMouth,
    cMouth + vec3{0.055f, 0.022f, 0.012f}, cTip
  }, 0.0105f, 7);
  m.cyl(cTip - vec3{0.018f, 0.003f, 0.005f}, cTip + vec3{0.003f, 0.0f, 0.001f}, 0.0122f, 0.0118f, 10, true);
  m.tube({
    plateToImp(poleSample(0.85f, 0.7f, -0.028f)), plateToImp(poleSample(0.95f, 0.7f, 0.016f)),
    vec3{0.40f, 0.34f, 0.15f}, vec3{0.35f, 0.14f, 0.18f},
    vec3{0.29f, 0.020f, 0.17f}, vec3{0.26f, 0.017f, 0.21f}
  }, 0.0072f, 6);

  auto wireEnd = [&](const std::vector<vec3> &pts, const decltype(matWireBrn) &mat, bool copper) {
    m.st = mat;
    m.tube(pts, 0.0038f, 5);
    if (copper) {
      vec3 e = pts.back(), d = norm(e - pts[pts.size() - 2]);
      vec3 s1 = norm(cross(d, vec3{0.f, 1.f, 0.f})), s2 = norm(cross(d, s1));
      m.st = matCopper;
      m.tube({e, e + d * 0.018f + s1 * 0.007f, e + d * 0.034f + s1 * 0.012f}, 0.0014f, 4);
      m.tube({e, e + d * 0.016f - s2 * 0.008f, e + d * 0.030f - s2 * 0.015f}, 0.0014f, 4);
    }
  };
  wireEnd({cTip, cTip + vec3{0.040f, 0.018f, -0.020f}, cTip + vec3{0.082f, 0.006f, -0.046f}, cTip + vec3{0.115f, -0.026f, -0.068f}}, matWireBrn, true);
  wireEnd({cTip, cTip + vec3{0.046f, -0.008f, 0.022f}, cTip + vec3{0.088f, -0.040f, 0.056f}, cTip + vec3{0.112f, -0.082f, 0.080f}}, matWireBlu, true);
  wireEnd({cTip, cTip + vec3{0.036f, 0.038f, 0.028f}, cTip + vec3{0.068f, 0.062f, 0.062f}, cTip + vec3{0.095f, 0.052f, 0.094f}}, matWireYgn, true);
  wireEnd({cTip, cTip + vec3{0.042f, -0.022f, -0.014f}, cTip + vec3{0.072f, -0.066f, -0.022f}, cTip + vec3{0.084f, -0.105f, -0.010f}}, matWireGry, false);
  wireEnd({cTip, cTip + vec3{0.032f, 0.014f, -0.045f}, cTip + vec3{0.052f, -0.010f, -0.085f}, cTip + vec3{0.058f, -0.048f, -0.108f}}, matCableBlk, false);
  wireEnd({plateToImp(poleSample(0.68f, 1.58f, -0.022f)), plateToImp(poleSample(0.70f, 1.58f, 0.020f)),
           plateToImp(poleSample(0.66f, 1.62f, 0.056f)), plateToImp(poleSample(0.60f, 1.66f, 0.072f))}, matWireBlu, false);

  m.st = matCopper;
  vec3 ePts[5] = {
    plateToImp(vec3{-0.065f, 0.002f, -0.055f}), pierToImp(vec3{-0.095f, 0.088f, -0.072f}),
    vec3{-0.18f, 0.048f, -0.11f}, vec3{-0.22f, -0.005f, -0.14f},
    vec3{-0.24f, soilY(-0.24f, -0.16f) + 0.003f, -0.16f}
  };
  vec3 eSide = vec3{0.0f, 0.0f, 0.0085f};
  for (int i = 0; i < 4; ++i) {
    m.quad(ePts[i] - eSide, ePts[i + 1] - eSide, ePts[i + 1] + eSide, ePts[i] + eSide);
    m.quad(ePts[i] + eSide, ePts[i + 1] + eSide, ePts[i + 1] - eSide, ePts[i] - eSide);
  }

  m.X = X0;
}

static void dsHydrantStump(MB &m) {
  if (NightMesh::append<grid_placed_dsHydrantStump>(m, 123u)) return;
    const mat4 X0 = m.X;
    Rng r(4173);

    auto quadOut = [&](vec3 a, vec3 b, vec3 c, vec3 d, vec3 refN) {
        if (dot(cross(b - a, c - a), refN) < 0.0f) m.quad(a, d, c, b);
        else m.quad(a, b, c, d);
    };
    auto wrapDiff = [&](float a, float b) {
        float d = std::fmod(a - b + PI, TAU);
        if (d < 0.0f) d += TAU;
        return d - PI;
    };

    const auto stConc    = S(0x8E8B83, M_STONE,  0.90f, 0.0f, 0.0f);
    const auto stConcDk  = S(0x6D6960, M_STONE,  0.89f, 0.0f, 0.0f);
    const auto stConcLt  = S(0xA4A096, M_STONE,  0.92f, 0.0f, 0.0f);
    const auto stSoil    = S(0x3B3126, M_ROCK,   0.95f, 0.0f, 0.0f);
    const auto stStain   = S(0x6B482E, M_STONE,  0.91f, 0.0f, 0.0f);
    const auto stIron    = S(0x4C4D50, M_METAL,  0.72f, 0.0f, 0.65f);
    const auto stIronDk  = S(0x2B2522, M_METAL,  0.82f, 0.0f, 0.45f);
    const auto stFresh   = S(0x84878A, M_METAL,  0.46f, 0.0f, 0.82f);
    const auto stRustDk  = S(0x522716, M_METAL,  0.90f, 0.0f, 0.18f);
    const auto stRust    = S(0x7D3D1B, M_METAL,  0.86f, 0.0f, 0.20f);
    const auto stRustLt  = S(0x9A5425, M_METAL,  0.92f, 0.0f, 0.10f);
    const auto stRed     = S(0x882B24, M_PLAIN,  0.60f, 0.0f, 0.12f);
    const auto stRedDk   = S(0x5D211D, M_PLAIN,  0.76f, 0.0f, 0.08f);
    const auto stRubber  = S(0x242220, M_RUBBER, 0.86f, 0.0f, 0.0f);
    const auto stBrass   = S(0x8B703B, M_METAL,  0.56f, 0.0f, 0.75f);
    const auto stSludge  = S(0x1C1814, M_ROCK,   0.54f, 0.0f, 0.05f);

    auto concOuterR = [&](float a) {
        float w = 0.268f + 0.022f * std::sin(a * 3.0f + 0.4f) + 0.015f * std::cos(a * 5.0f - 0.9f);
        float d = wrapDiff(a, 0.18f);
        w += 0.020f * std::exp(-(d * d) / 0.85f);
        return clampf(w, 0.232f, 0.318f);
    };
    auto concTopY = [&](float a, float rad) {
        float rO = concOuterR(a);
        float t = clampf((rad - 0.086f) / std::max(0.05f, rO - 0.086f), 0.0f, 1.0f);
        float base = lerp(0.043f, 0.013f, t * 0.85f + t * t * 0.15f);
        float wob = 0.0045f * std::sin(a * 4.0f - 0.5f) * (1.0f - t * 0.5f);
        float d = wrapDiff(a, 0.15f);
        float dip = -0.006f * std::exp(-(d * d) / 0.55f) * (1.0f - t * 0.4f);
        return clampf(base + wob + dip, 0.008f, 0.050f);
    };

    // 1. Dark sub-base soil/gravel bed under cracked sidewalk collar
    m.X = X0;
    m.st = stSoil;
    m.cyl(vec3{0.0f, -0.016f, 0.0f}, vec3{0.0f, 0.013f, 0.0f}, 0.292f, 0.278f, 20, true);

    // 2. Four cracked concrete sidewalk collar wedges with recessed crack gaps
    const float slabStarts[4] = {0.10f, 1.62f, 3.16f, 4.74f};
    const float slabEnds[4]   = {1.57f, 3.11f, 4.68f, TAU + 0.04f};
    const float slabShiftY[4] = {-0.002f, 0.0025f, 0.001f, -0.001f};
    for (int s = 0; s < 4; ++s) {
        const int sub = 6;
        const float yOff = slabShiftY[s];
        m.st = (s == 0) ? stConcDk : ((s == 2) ? stConcLt : stConc);
        std::vector<vec3> iB, iT, mT, oT, oB;
        std::vector<float> angs;
        for (int i = 0; i <= sub; ++i) {
            float a = lerp(slabStarts[s], slabEnds[s], float(i) / float(sub));
            float ca = std::cos(a), sa = std::sin(a);
            float rI = 0.085f;
            float rO = clampf(concOuterR(a) + r.r(-0.006f, 0.006f), 0.228f, 0.322f);
            float rM = lerp(rI, rO, 0.52f);
            float yI = clampf(concTopY(a, rI) + yOff, 0.028f, 0.050f);
            float yM = clampf(concTopY(a, rM) + yOff + r.r(-0.002f, 0.0025f), 0.018f, 0.046f);
            float yO = clampf(concTopY(a, rO) + yOff + r.r(-0.002f, 0.002f), 0.006f, 0.024f);
            angs.push_back(a);
            iB.push_back(vec3{ca * rI, -0.012f, sa * rI});
            iT.push_back(vec3{ca * rI, yI, sa * rI});
            mT.push_back(vec3{ca * rM, yM, sa * rM});
            oT.push_back(vec3{ca * rO, yO, sa * rO});
            oB.push_back(vec3{ca * (rO + 0.006f), -0.012f, sa * (rO + 0.006f)});
        }
        for (int i = 0; i < sub; ++i) {
            float aM = (angs[i] + angs[i + 1]) * 0.5f;
            vec3 outN{std::cos(aM), 0.0f, std::sin(aM)};
            m.st = (s == 0 && i < 3) ? stConcDk : ((s == 2) ? stConcLt : stConc);
            quadOut(iT[i], mT[i], mT[i + 1], iT[i + 1], vec3{0.0f, 1.0f, 0.0f});
            m.st = (i % 2 == 0) ? stConc : stConcDk;
            quadOut(mT[i], oT[i], oT[i + 1], mT[i + 1], vec3{0.0f, 1.0f, 0.0f});
            m.st = stConcDk;
            quadOut(oB[i], oB[i + 1], oT[i + 1], oT[i], outN);
            quadOut(iB[i], iT[i], iT[i + 1], iB[i + 1], outN * (-1.0f));
        }
        m.st = stConcLt;
        vec3 n0{std::sin(angs[0]), 0.0f, -std::cos(angs[0])};
        quadOut(iB[0], iT[0], mT[0], vec3{mT[0].x, -0.012f, mT[0].z}, n0);
        quadOut(vec3{mT[0].x, -0.012f, mT[0].z}, mT[0], oT[0], oB[0], n0);
        vec3 n1{-std::sin(angs[sub]), 0.0f, std::cos(angs[sub])};
        quadOut(iB[sub], vec3{mT[sub].x, -0.012f, mT[sub].z}, mT[sub], iT[sub], n1);
        quadOut(vec3{mT[sub].x, -0.012f, mT[sub].z}, oB[sub], oT[sub], mT[sub], n1);
    }

    // Rust runoff stain wedges on concrete around base flange
    m.st = stStain;
    const float stainA[3] = {0.28f, 2.05f, 4.95f};
    for (int i = 0; i < 3; ++i) {
        float a0 = stainA[i], a1 = stainA[i] + 0.55f;
        float r0 = 0.136f, r1 = 0.215f + r.r(-0.01f, 0.02f);
        vec3 p0{std::cos(a0) * r0, concTopY(a0, r0) + 0.0025f, std::sin(a0) * r0};
        vec3 p1{std::cos(a1) * r0, concTopY(a1, r0) + 0.0025f, std::sin(a1) * r0};
        vec3 p2{std::cos(a1) * r1, concTopY(a1, r1) + 0.0022f, std::sin(a1) * r1};
        vec3 p3{std::cos(a0) * r1, concTopY(a0, r1) + 0.0022f, std::sin(a0) * r1};
        quadOut(p0, p1, p2, p3, vec3{0.0f, 1.0f, 0.0f});
    }

    // Angular fractured concrete rubble chunks seated on slab/ground
    auto makeChunk = [&](float ang, float rad, float rSz, float h, int style) {
        float cx = std::cos(ang) * rad, cz = std::sin(ang) * rad;
        m.st = (style == 0) ? stConcLt : ((style == 1) ? stConc : stConcDk);
        vec3 bot[6], top[6];
        for (int k = 0; k < 6; ++k) {
            float ka = ang + float(k) * (TAU / 6.0f) + r.r(-0.18f, 0.18f);
            float kr = rSz * r.r(0.76f, 1.15f);
            float rx = cx + std::cos(ka) * kr, rz = cz + std::sin(ka) * kr;
            float lenXZ = std::sqrt(rx * rx + rz * rz);
            if (lenXZ > 0.332f) { float sc = 0.332f / lenXZ; rx *= sc; rz *= sc; }
            bot[k] = vec3{rx, -0.002f, rz};
            float tx = lerp(cx, rx, r.r(0.68f, 0.94f));
            float tz = lerp(cz, rz, r.r(0.68f, 0.94f));
            top[k] = vec3{tx, clampf(h * r.r(0.74f, 1.12f), 0.012f, 0.049f), tz};
        }
        for (int k = 0; k < 6; ++k) {
            int kn = (k + 1) % 6;
            vec3 mid = (bot[k] + bot[kn]) * 0.5f - vec3{cx, 0.0f, cz};
            quadOut(bot[k], bot[kn], top[kn], top[k], vec3{mid.x, 0.0f, mid.z});
        }
        quadOut(top[0], top[1], top[2], top[3], vec3{0.0f, 1.0f, 0.0f});
        quadOut(top[0], top[3], top[4], top[5], vec3{0.0f, 1.0f, 0.0f});
    };
    const float chAng[7] = {0.10f, 0.58f, 1.59f, 2.52f, 3.14f, 4.71f, 5.75f};
    const float chRad[7] = {0.260f, 0.285f, 0.240f, 0.275f, 0.248f, 0.258f, 0.278f};
    const float chSz[7]  = {0.036f, 0.028f, 0.030f, 0.026f, 0.028f, 0.032f, 0.029f};
    const float chH[7]   = {0.036f, 0.024f, 0.032f, 0.025f, 0.028f, 0.030f, 0.026f};
    for (int i = 0; i < 7; ++i) makeChunk(chAng[i], chRad[i], chSz[i], chH[i], i % 3);

    // Small aggregate pebbles & spalled rubble resting on concrete top
    for (int i = 0; i < 10; ++i) {
        float a = r.r(0.0f, TAU);
        float rad = r.r(0.160f, 0.295f);
        float y = concTopY(a, rad);
        float sx = r.r(0.008f, 0.017f), sy = r.r(0.004f, 0.010f), sz = r.r(0.007f, 0.015f);
        m.st = (i % 3 == 0) ? stConcLt : ((i % 3 == 1) ? stConcDk : stSoil);
        m.X = X0 * mTrans(vec3{std::cos(a) * rad, y + sy * 0.45f, std::sin(a) * rad})
                 * mQuat(qaxis(r.dir(), r.r(0.0f, 1.4f)));
        m.box(vec3{0.0f, 0.0f, 0.0f}, vec3{sx, sy, sz});
    }

    // Short bent rusted rebar stub emerging from impact-side crack
    m.X = X0;
    m.st = stRustDk;
    m.tube({vec3{0.168f, 0.006f, 0.028f}, vec3{0.195f, 0.026f, 0.022f},
            vec3{0.226f, 0.039f, 0.010f}, vec3{0.258f, 0.044f, -0.004f},
            vec3{0.282f, 0.041f, -0.014f}}, 0.0046f, 6);

    // 3. Buried riser pipe stub anchored into concrete (Y = -0.02..0.048)
    m.st = stIronDk;
    m.cyl(vec3{0.0f, -0.020f, 0.0f}, vec3{0.0f, 0.048f, 0.0f}, 0.090f, 0.090f, 24, false);

    // Impact-tilted flange & sheared hydrant stump frame
    const mat4 XF = X0 * mTrans(vec3{0.003f, 0.0f, -0.002f})
                       * mQuat(qaxis(vec3{0.18f, 0.0f, -0.98f}, 0.032f));
    m.X = XF;

    // Lower cast-iron neck fillet seated deep into concrete collar
    m.st = stRustDk;
    m.cyl(vec3{0.0f, 0.010f, 0.0f}, vec3{0.0f, 0.036f, 0.0f}, 0.095f, 0.106f, 24, false);

    // 4. Heavy cast-iron breakaway flange ring (chipped on +X impact side)
    const int fSeg = 32;
    auto flangeOuterR = [&](float a) {
        float d = wrapDiff(a, 0.08f);
        float chip = 0.012f * std::exp(-(d * d) / 0.12f);
        return 0.146f - chip + 0.0015f * std::sin(a * 7.0f);
    };
    for (int i = 0; i < fSeg; ++i) {
        float a0 = float(i) * TAU / float(fSeg), a1 = float(i + 1) * TAU / float(fSeg);
        float aM = (a0 + a1) * 0.5f;
        float c0 = std::cos(a0), s0 = std::sin(a0), c1 = std::cos(a1), s1 = std::sin(a1);
        float r0 = flangeOuterR(a0), r1 = flangeOuterR(a1);
        float rb0 = r0 - 0.006f, rb1 = r1 - 0.006f, rIn = 0.072f;
        vec3 outN{std::cos(aM), 0.0f, std::sin(aM)};
        bool isImpact = std::fabs(wrapDiff(aM, 0.08f)) < 0.42f;
        bool backPaint = std::fabs(wrapDiff(aM, PI)) < 1.15f;
        m.st = backPaint ? ((i % 3 == 0) ? stRedDk : stRed) : (isImpact ? stIron : stRustDk);
        quadOut(vec3{c0 * r0, 0.034f, s0 * r0}, vec3{c1 * r1, 0.034f, s1 * r1},
                vec3{c1 * r1, 0.055f, s1 * r1}, vec3{c0 * r0, 0.055f, s0 * r0}, outN);
        m.st = isImpact ? stFresh : ((i % 2 == 0) ? stIron : stRust);
        quadOut(vec3{c0 * r0, 0.055f, s0 * r0}, vec3{c1 * r1, 0.055f, s1 * r1},
                vec3{c1 * rb1, 0.060f, s1 * rb1}, vec3{c0 * rb0, 0.060f, s0 * rb0},
                vec3{outN.x * 0.7f, 0.7f, outN.z * 0.7f});
        m.st = (i % 3 == 0) ? stRust : (isImpact ? stIron : stRustDk);
        quadOut(vec3{c0 * rb0, 0.060f, s0 * rb0}, vec3{c1 * rb1, 0.060f, s1 * rb1},
                vec3{c1 * rIn, 0.060f, s1 * rIn}, vec3{c0 * rIn, 0.060f, s0 * rIn},
                vec3{0.0f, 1.0f, 0.0f});
        m.st = stIronDk;
        quadOut(vec3{c0 * rIn, 0.034f, s0 * rIn}, vec3{c0 * rIn, 0.060f, s0 * rIn},
                vec3{c1 * rIn, 0.060f, s1 * rIn}, vec3{c1 * rIn, 0.034f, s1 * rIn},
                outN * (-1.0f));
    }

    // Small faded paint flakes still adhering along flange outer rim
    for (int i = 0; i < 6; ++i) {
        float a0 = 2.0f + float(i) * 0.38f, a1 = a0 + 0.24f;
        float r0 = flangeOuterR(a0) + 0.0012f, r1 = flangeOuterR(a1) + 0.0012f;
        m.st = (i % 2 == 0) ? stRed : stRedDk;
        vec3 n{std::cos((a0 + a1) * 0.5f), 0.0f, std::sin((a0 + a1) * 0.5f)};
        quadOut(vec3{std::cos(a0) * r0, 0.038f, std::sin(a0) * r0},
                vec3{std::cos(a1) * r1, 0.038f, std::sin(a1) * r1},
                vec3{std::cos(a1) * r1, 0.052f, std::sin(a1) * r1},
                vec3{std::cos(a0) * r0, 0.052f, std::sin(a0) * r0}, n);
    }

    // 5. Torn black rubber flange gasket (missing on +X tear zone)
    m.st = stRubber;
    const int gSeg = 22;
    const float gStart = 0.44f, gEnd = TAU - 0.32f;
    for (int i = 0; i < gSeg; ++i) {
        float a0 = lerp(gStart, gEnd, float(i) / float(gSeg));
        float a1 = lerp(gStart, gEnd, float(i + 1) / float(gSeg));
        float c0 = std::cos(a0), s0 = std::sin(a0), c1 = std::cos(a1), s1 = std::sin(a1);
        float rI = 0.086f, rO = 0.136f + 0.002f * std::sin(a0 * 9.0f);
        vec3 outN{std::cos((a0 + a1) * 0.5f), 0.0f, std::sin((a0 + a1) * 0.5f)};
        quadOut(vec3{c0 * rO, 0.059f, s0 * rO}, vec3{c1 * rO, 0.059f, s1 * rO},
                vec3{c1 * rO, 0.066f, s1 * rO}, vec3{c0 * rO, 0.066f, s0 * rO}, outN);
        quadOut(vec3{c0 * rI, 0.059f, s0 * rI}, vec3{c0 * rI, 0.066f, s0 * rI},
                vec3{c1 * rI, 0.066f, s1 * rI}, vec3{c1 * rI, 0.059f, s1 * rI}, outN * (-1.0f));
        quadOut(vec3{c0 * rO, 0.066f, s0 * rO}, vec3{c1 * rO, 0.066f, s1 * rO},
                vec3{c1 * rI, 0.066f, s1 * rI}, vec3{c0 * rI, 0.066f, s0 * rI},
                vec3{0.0f, 1.0f, 0.0f});
    }
    vec3 gN0{std::sin(gStart), 0.0f, -std::cos(gStart)};
    quadOut(vec3{std::cos(gStart) * 0.086f, 0.059f, std::sin(gStart) * 0.086f},
            vec3{std::cos(gStart) * 0.136f, 0.059f, std::sin(gStart) * 0.136f},
            vec3{std::cos(gStart) * 0.136f, 0.066f, std::sin(gStart) * 0.136f},
            vec3{std::cos(gStart) * 0.086f, 0.066f, std::sin(gStart) * 0.086f}, gN0);
    vec3 gN1{-std::sin(gEnd), 0.0f, std::cos(gEnd)};
    quadOut(vec3{std::cos(gEnd) * 0.136f, 0.059f, std::sin(gEnd) * 0.136f},
            vec3{std::cos(gEnd) * 0.086f, 0.059f, std::sin(gEnd) * 0.086f},
            vec3{std::cos(gEnd) * 0.086f, 0.066f, std::sin(gEnd) * 0.086f},
            vec3{std::cos(gEnd) * 0.136f, 0.066f, std::sin(gEnd) * 0.136f}, gN1);
    // Curled torn rubber flap anchored at gStart
    for (int i = 0; i < 3; ++i) {
        float t0 = float(i) / 3.0f, t1 = float(i + 1) / 3.0f;
        float a0 = gStart - t0 * 0.24f, a1 = gStart - t1 * 0.24f;
        float y0 = 0.0655f + t0 * t0 * 0.009f, y1 = 0.0655f + t1 * t1 * 0.009f;
        vec3 p0{std::cos(a0) * 0.104f, y0, std::sin(a0) * 0.104f};
        vec3 p1{std::cos(a0) * 0.132f, y0 + t0 * 0.003f, std::sin(a0) * 0.132f};
        vec3 p2{std::cos(a1) * 0.130f, y1 + t1 * 0.003f, std::sin(a1) * 0.130f};
        vec3 p3{std::cos(a1) * 0.106f, y1, std::sin(a1) * 0.106f};
        m.quad(p0, p1, p2, p3);
        m.quad(p0, p3, p2, p1);
    }

    // 6. Eight breakaway bolt studs (snapped hole, bent studs, sheared nuts)
    const float bR = 0.120f;
    const float bLen[8]   = {0.0f, 0.024f, 0.036f, 0.018f, 0.030f, 0.040f, 0.022f, 0.032f};
    const float bBend[8]  = {0.0f, 0.28f,  0.14f,  0.04f,  0.08f,  0.06f,  0.16f,  0.34f};
    const bool  hasNut[8] = {false, true,  true,   false,  true,   true,   true,   true};
    for (int i = 0; i < 8; ++i) {
        float a = float(i) * (TAU / 8.0f) + 0.14f;
        vec3 base{std::cos(a) * bR, 0.059f, std::sin(a) * bR};
        if (i == 0) {
            m.st = stIronDk;
            m.cyl(base + vec3{0.0f, -0.001f, 0.0f}, base + vec3{0.0f, 0.003f, 0.0f},
                  0.0082f, 0.0082f, 8, true);
            m.st = stRustDk;
            m.cyl(base, base + vec3{0.0f, 0.005f, 0.0f}, 0.0135f, 0.0110f, 8, false);
            continue;
        }
        m.st = (i % 2 == 0) ? stRustDk : stRust;
        m.cyl(base, base + vec3{0.0f, 0.006f, 0.0f}, 0.0148f, 0.0142f, 8, true);
        if (hasNut[i]) {
            m.st = (i % 3 == 0) ? stIron : stRustDk;
            m.cyl(base + vec3{0.0f, 0.005f, 0.0f}, base + vec3{0.0f, 0.017f, 0.0f},
                  0.0116f, 0.0112f, 6, true);
        }
        vec3 dir = norm(vec3{bBend[i] * 0.96f, 1.0f, -bBend[i] * 0.28f});
        vec3 s0 = base + vec3{0.0f, 0.004f, 0.0f};
        vec3 s1 = s0 + dir * bLen[i];
        m.st = (i % 2 == 1) ? stRust : stIron;
        m.cyl(s0, s1, 0.0068f, 0.0066f, 8, true);
        if (bLen[i] > 0.025f) {
            m.st = stRustDk;
            vec3 tc = lerp(s0, s1, 0.72f);
            m.cyl(tc, tc + dir * 0.0022f, 0.0074f, 0.0074f, 8, false);
        }
        m.st = (i == 1 || i == 7 || i == 2) ? stFresh : stRustLt;
        m.cyl(s1 - dir * 0.0018f, s1 + dir * 0.0014f, 0.0065f, 0.0059f, 8, true);
    }

    // 7. Open sheared cast-iron riser pipe (jagged top, slight +X dent)
    const int pSeg = 32;
    auto pipeTopY = [&](float a) {
        float backBias = 0.020f * (0.5f - 0.5f * std::cos(a - 0.08f));
        float jag = 0.007f * std::sin(a * 5.0f + 0.6f)
                  + 0.0045f * std::cos(a * 11.0f - 0.3f)
                  + 0.003f * std::sin(a * 17.0f + 1.1f);
        return clampf(0.106f + backBias * 1.45f + jag, 0.086f, 0.149f);
    };
    auto pipeOuterR = [&](float a, float hT) {
        float d = wrapDiff(a, 0.06f);
        float dent = 0.0085f * std::exp(-(d * d) / 0.28f) * (hT * hT);
        return 0.088f - dent + 0.001f * std::cos(a * 6.0f);
    };
    for (int i = 0; i < pSeg; ++i) {
        float a0 = float(i) * TAU / float(pSeg), a1 = float(i + 1) * TAU / float(pSeg);
        float aM = (a0 + a1) * 0.5f;
        float c0 = std::cos(a0), s0 = std::sin(a0), c1 = std::cos(a1), s1 = std::sin(a1);
        float yT0 = pipeTopY(a0), yT1 = pipeTopY(a1);
        float yM0 = lerp(0.054f, yT0, 0.54f), yM1 = lerp(0.054f, yT1, 0.54f);
        float rB0 = pipeOuterR(a0, 0.0f), rB1 = pipeOuterR(a1, 0.0f);
        float rM0 = pipeOuterR(a0, 0.54f), rM1 = pipeOuterR(a1, 0.54f);
        float rT0 = pipeOuterR(a0, 1.0f), rT1 = pipeOuterR(a1, 1.0f);
        float rI0 = rT0 - 0.017f, rI1 = rT1 - 0.017f;
        float rIB0 = rB0 - 0.017f, rIB1 = rB1 - 0.017f;
        vec3 outN{std::cos(aM), 0.0f, std::sin(aM)};
        bool onBack = std::fabs(wrapDiff(aM, PI)) < 1.25f;
        bool onImpact = std::fabs(wrapDiff(aM, 0.06f)) < 0.55f;
        m.st = onBack ? ((i % 2 == 0) ? stRed : stRedDk) : (onImpact ? stIron : stRustDk);
        quadOut(vec3{c0 * rB0, 0.054f, s0 * rB0}, vec3{c1 * rB1, 0.054f, s1 * rB1},
                vec3{c1 * rM1, yM1, s1 * rM1}, vec3{c0 * rM0, yM0, s0 * rM0}, outN);
        m.st = onBack ? ((i % 3 == 0) ? stRedDk : stRust) : (onImpact ? stIron : stRust);
        quadOut(vec3{c0 * rM0, yM0, s0 * rM0}, vec3{c1 * rM1, yM1, s1 * rM1},
                vec3{c1 * rT1, yT1 - 0.005f, s1 * rT1}, vec3{c0 * rT0, yT0 - 0.005f, s0 * rT0}, outN);
        m.st = onImpact ? stFresh : ((i % 3 == 0) ? stRustLt : stIron);
        quadOut(vec3{c0 * rT0, yT0 - 0.005f, s0 * rT0}, vec3{c1 * rT1, yT1 - 0.005f, s1 * rT1},
                vec3{c1 * (rT1 - 0.004f), yT1, s1 * (rT1 - 0.004f)},
                vec3{c0 * (rT0 - 0.004f), yT0, s0 * (rT0 - 0.004f)},
                vec3{outN.x * 0.65f, 0.76f, outN.z * 0.65f});
        m.st = onImpact ? stFresh : ((i % 2 == 0) ? stIron : stRust);
        quadOut(vec3{c0 * (rT0 - 0.004f), yT0, s0 * (rT0 - 0.004f)},
                vec3{c1 * (rT1 - 0.004f), yT1, s1 * (rT1 - 0.004f)},
                vec3{c1 * rI1, yT1 - 0.0025f, s1 * rI1},
                vec3{c0 * rI0, yT0 - 0.0025f, s0 * rI0}, vec3{0.0f, 1.0f, 0.0f});
        m.st = (i % 3 == 0) ? stRustDk : stIronDk;
        quadOut(vec3{c0 * rIB0, 0.024f, s0 * rIB0}, vec3{c0 * rI0, yT0 - 0.0025f, s0 * rI0},
                vec3{c1 * rI1, yT1 - 0.0025f, s1 * rI1}, vec3{c1 * rIB1, 0.024f, s1 * rIB1},
                outN * (-1.0f));
    }

    // Faded peeling red paint patches on outer barrel
    const float patchA[3] = {1.50f, 2.75f, 4.30f};
    for (int p = 0; p < 3; ++p) {
        m.st = (p == 1) ? stRed : stRedDk;
        for (int k = 0; k < 3; ++k) {
            float a0 = patchA[p] + float(k) * 0.14f, a1 = a0 + 0.14f;
            float y0 = 0.064f + float(k) * 0.004f, y1 = y0 + 0.024f;
            float r0 = pipeOuterR(a0, 0.35f) + 0.0014f, r1 = pipeOuterR(a1, 0.35f) + 0.0014f;
            vec3 n{std::cos((a0 + a1) * 0.5f), 0.0f, std::sin((a0 + a1) * 0.5f)};
            quadOut(vec3{std::cos(a0) * r0, y0, std::sin(a0) * r0},
                    vec3{std::cos(a1) * r1, y0, std::sin(a1) * r1},
                    vec3{std::cos(a1) * r1, y1, std::sin(a1) * r1},
                    vec3{std::cos(a0) * r0, y1, std::sin(a0) * r0}, n);
        }
    }
    // Dark sediment/sludge floor inside open bore
    m.st = stSludge;
    m.cyl(vec3{0.0f, 0.024f, 0.0f}, vec3{0.0f, 0.034f, 0.0f}, 0.073f, 0.072f, 20, true);

    // 8. Internal cast-iron cross-spider guide & central hub
    m.st = stIronDk;
    m.cyl(vec3{0.0f, 0.030f, 0.0f}, vec3{0.0f, 0.075f, 0.0f}, 0.023f, 0.021f, 12, true);
    for (int i = 0; i < 3; ++i) {
        float a = float(i) * (TAU / 3.0f) + 0.45f;
        m.X = XF * mQuat(qaxis(vec3{0.0f, 1.0f, 0.0f}, a));
        m.st = (i == 0) ? stRustDk : stIronDk;
        m.box(vec3{0.045f, 0.056f, 0.0f}, vec3{0.029f, 0.011f, 0.008f});
        m.st = stRust;
        m.box(vec3{0.044f, 0.068f, 0.0f}, vec3{0.026f, 0.003f, 0.005f});
    }

    // Bent central operating stem & breakaway coupling sleeve
    const mat4 XS = XF * mTrans(vec3{0.0f, 0.068f, 0.0f})
                       * mQuat(qaxis(vec3{0.15f, 0.0f, -0.99f}, 0.065f));
    m.X = XS;
    m.st = stBrass;
    m.cyl(vec3{0.0f, 0.003f, 0.0f}, vec3{0.0f, 0.016f, 0.0f}, 0.0155f, 0.0148f, 12, false);
    m.st = stIron;
    m.cyl(vec3{0.0f, -0.006f, 0.0f}, vec3{0.0f, 0.088f, 0.0f}, 0.0102f, 0.0098f, 8, true);
    for (int t = 0; t < 3; ++t) {
        float ty = 0.020f + float(t) * 0.006f;
        m.st = (t == 1) ? stRustDk : stIronDk;
        m.cyl(vec3{0.0f, ty, 0.0f}, vec3{0.0f, ty + 0.0024f, 0.0f}, 0.0118f, 0.0118f, 10, false);
    }
    m.st = stRustDk;
    m.cyl(vec3{0.0f, 0.036f, 0.0f}, vec3{0.0f, 0.074f, 0.0f}, 0.0185f, 0.0180f, 12, true);
    m.st = stBrass;
    m.cyl(vec3{-0.022f, 0.047f, 0.0f}, vec3{0.022f, 0.047f, 0.0f}, 0.0036f, 0.0036f, 8, true);
    m.st = stFresh;
    m.cyl(vec3{0.0f, 0.063f, -0.021f}, vec3{0.0f, 0.063f, 0.021f}, 0.0034f, 0.0034f, 8, true);
    m.cyl(vec3{0.0f, 0.083f, 0.0f}, vec3{0.0f, 0.092f, 0.0f}, 0.0096f, 0.0080f, 8, true);

    // 9. Rust scale nodules tucked into flange/pipe joint & bolts
    for (int i = 0; i < 12; ++i) {
        float a = r.r(0.0f, TAU);
        float rad = (i < 6) ? 0.090f : r.r(0.100f, 0.138f);
        float y = (i < 6) ? r.r(0.059f, 0.072f) : 0.061f;
        m.st = (i % 3 == 0) ? stRustLt : ((i % 2 == 0) ? stRust : stRustDk);
        m.X = XF * mTrans(vec3{std::cos(a) * rad, y, std::sin(a) * rad})
                 * mQuat(qaxis(r.dir(), r.r(0.0f, 1.5f)));
        m.box(vec3{0.0f, 0.0f, 0.0f},
              vec3{r.r(0.005f, 0.011f), r.r(0.002f, 0.005f), r.r(0.004f, 0.009f)});
    }

    // Fallen sheared nut & red paint chips seated on concrete collar
    m.X = X0 * mTrans(vec3{0.194f, concTopY(0.32f, 0.198f) + 0.004f, 0.062f})
             * mQuat(qaxis(vec3{0.3f, 0.1f, 0.9f}, 1.48f));
    m.st = stRustDk;
    m.cyl(vec3{0.0f, -0.005f, 0.0f}, vec3{0.0f, 0.006f, 0.0f}, 0.0108f, 0.0108f, 6, true);

    m.X = X0;
    const float flA[4] = {0.42f, 0.92f, 2.35f, 5.45f};
    const float flR[4] = {0.185f, 0.228f, 0.205f, 0.214f};
    for (int i = 0; i < 4; ++i) {
        float cx = std::cos(flA[i]) * flR[i], cz = std::sin(flA[i]) * flR[i];
        float y = concTopY(flA[i], flR[i]) + 0.0028f;
        float w = 0.012f + r.r(0.0f, 0.008f), d = 0.008f + r.r(0.0f, 0.006f);
        m.st = (i == 3) ? stFresh : ((i % 2 == 0) ? stRed : stRedDk);
        vec3 p0{cx - w, y, cz - d * 0.6f}, p1{cx + w * 0.8f, y, cz - d};
        vec3 p2{cx + w, y + 0.0012f, cz + d * 0.7f}, p3{cx - w * 0.7f, y + 0.001f, cz + d};
        m.quad(p0, p1, p2, p3);
        m.quad(p0, p3, p2, p1);
    }

    m.X = X0;
}

static void dsSignStump(MB &m) {
  if (NightMesh::append<grid_placed_dsSignStump>(m, 123u)) return;
  const mat4 X0 = m.X;
  Rng rng(7319);

  struct Frame { vec3 p, f, r, u; };
  auto quadN = [&](vec3 a, vec3 b, vec3 c, vec3 d, vec3 wn) {
    if (dot(cross(b - a, c - a), wn) < 0.0f) m.quad(a, d, c, b);
    else m.quad(a, b, c, d);
  };
  auto edgeCap = [&](vec3 a0, vec3 a1, vec3 nA, vec3 b0, vec3 b1, vec3 nB, float t, vec3 wn) {
    float ht = t * 0.5f;
    quadN(a0 - nA * ht, a1 - nB * ht, b1 - nB * ht, b0 - nA * ht, wn);
    // Use proper positive/negative offsets matching faces
    (void)0;
  };
  auto stripCap = [&](vec3 p0, vec3 n0, vec3 p1, vec3 n1, float t, vec3 wn) {
    float ht = t * 0.5f;
    quadN(p0 + n0 * ht, p1 + n1 * ht, p1 - n1 * ht, p0 - n0 * ht, wn);
  };
  auto thickQuad = [&](vec3 a, vec3 b, vec3 c, vec3 d, vec3 n, float t) {
    float ht = t * 0.5f;
    quadN(a + n * ht, b + n * ht, c + n * ht, d + n * ht, n);
    quadN(a - n * ht, b - n * ht, c - n * ht, d - n * ht, n * -1.0f);
  };
  (void)edgeCap;

  const auto stConcMain = S(0x8e8c85, M_STONE, 0.90f, 0.0f, 0.0f);
  const auto stConcTop  = S(0x9a9890, M_STONE, 0.88f, 0.0f, 0.0f);
  const auto stConcDark = S(0x74726b, M_ROCK,  0.94f, 0.0f, 0.0f);
  const auto stConcCore = S(0x49453e, M_ROCK,  0.96f, 0.0f, 0.0f);
  const auto stDirt     = S(0x5b4432, M_ROCK,  0.94f, 0.0f, 0.06f);
  const auto stGalv     = S(0x7d8389, M_METAL, 0.56f, 0.0f, 0.78f);
  const auto stGalvDark = S(0x676d73, M_METAL, 0.62f, 0.0f, 0.72f);
  const auto stRust     = S(0x633c23, M_METAL, 0.84f, 0.0f, 0.28f);
  const auto stRustLite = S(0x7b4c2b, M_METAL, 0.78f, 0.0f, 0.35f);
  const auto stShear    = S(0xa2a8ae, M_METAL, 0.46f, 0.0f, 0.88f);
  const auto stBolt     = S(0x6d7277, M_METAL, 0.52f, 0.0f, 0.80f);

  const float impactYaw = 0.22f;
  const float T = 0.0040f;
  const float halfW = 0.028f;
  const float holeBoxW = 0.012f;
  const float holeRad = 0.0056f;
  const float flangeD = 0.038f;
  const float lipW = 0.010f;
  const float sMin = 0.004f;
  const float sMax = 0.246f;

  auto rotY = [](vec3 v, float a) {
    float c = std::cos(a), s = std::sin(a);
    return vec3{v.x * c + v.z * s, v.y, -v.x * s + v.z * c};
  };

  // Precompute bent U-profile spine LUT (arc-length s from 0.004 to 0.246)
  const int LUT_N = 64;
  std::vector<Frame> lut(LUT_N + 1);
  {
    vec3 pos = rotY(vec3{-0.015f, sMin, 0.0f}, impactYaw);
    float ds = (sMax - sMin) / float(LUT_N);
    for (int i = 0; i <= LUT_N; ++i) {
      float s = sMin + ds * float(i);
      float u = clampf((s - 0.042f) / 0.195f, 0.0f, 1.0f);
      float sm = u * u * (3.0f - 2.0f * u);
      float bend = 0.04f + 0.70f * (sm * 0.65f + u * 0.35f);
      float yaw = impactYaw + 0.24f * u * u;
      vec3 u0{std::sin(bend), std::cos(bend), 0.0f};
      vec3 f0{std::cos(bend), -std::sin(bend), 0.0f};
      vec3 r0{0.0f, 0.0f, 1.0f};
      lut[i] = {pos, norm(rotY(f0, yaw)), norm(rotY(r0, yaw)), norm(rotY(u0, yaw))};
      if (i < LUT_N) pos += lut[i].u * ds;
    }
  }
  auto evalFrame = [&](float s) {
    float t = clampf((s - sMin) / (sMax - sMin), 0.0f, 1.0f) * float(LUT_N);
    int i0 = clampf(std::floor(t), 0.0f, float(LUT_N - 1));
    int i1 = i0 + 1;
    float f = t - float(i0);
    vec3 u = norm(lerp(lut[i0].u, lut[i1].u, f));
    vec3 r = norm(lerp(lut[i0].r, lut[i1].r, f));
    vec3 fwd = norm(cross(u, r));
    r = norm(cross(fwd, u));
    return Frame{lerp(lut[i0].p, lut[i1].p, f), fwd, r, u};
  };
  auto webPos = [&](float s, float rOff) {
    Frame fr = evalFrame(s);
    float nr = rOff / halfW;
    float dent = 0.0018f * std::exp(-((s - 0.115f) * (s - 0.115f)) / 0.0018f) * (1.0f - nr * nr);
    return fr.p + fr.r * rOff + fr.f * dent;
  };
  auto webSteel = [&](float s, bool inner) {
    if (s < 0.064f) return stRust;
    if (s < 0.078f) return inner ? stRustLite : stGalv;
    if (s > 0.105f && s < 0.132f && !inner) return stRustLite;
    return inner ? stGalvDark : stGalv;
  };

  // --- Concrete collar (Betonkranz) with impact cracks & rubble ---
  m.st = stConcCore;
  m.cyl(vec3{0.0f, -0.012f, 0.0f}, vec3{0.0f, 0.022f, 0.0f}, 0.106f, 0.088f, 12, true);

  // Concrete plug poured inside the U-channel at ground exit
  {
    Frame fb0 = evalFrame(0.006f), fb1 = evalFrame(0.044f);
    vec3 pA0 = fb0.p + fb0.r * -0.025f + fb0.f * 0.003f;
    vec3 pA1 = fb0.p + fb0.r *  0.025f + fb0.f * 0.003f;
    vec3 pA2 = fb0.p + fb0.r *  0.025f + fb0.f * 0.036f;
    vec3 pA3 = fb0.p + fb0.r * -0.025f + fb0.f * 0.036f;
    vec3 pB0 = fb1.p + fb1.r * -0.025f + fb1.f * 0.003f;
    vec3 pB1 = fb1.p + fb1.r *  0.025f + fb1.f * 0.003f;
    vec3 pB2 = fb1.p + fb1.r *  0.024f + fb1.f * 0.033f;
    vec3 pB3 = fb1.p + fb1.r * -0.024f + fb1.f * 0.033f;
    m.st = stConcDark;
    quadN(pB0, pB1, pB2, pB3, fb1.u);
    quadN(pA2, pA3, pB3, pB2, fb0.f);
    (void)pA0; (void)pA1;
  }

  auto collarRad = [&](float a) {
    return 0.126f + 0.011f * std::sin(a * 3.0f + 0.4f) + 0.007f * std::cos(a * 5.0f - 0.8f);
  };
  auto collarTopY = [&](float a, float rad) {
    float rOut = collarRad(a);
    float t = clampf((rad - 0.028f) / (rOut - 0.028f), 0.0f, 1.0f);
    float bump = 0.0025f * std::sin(a * 4.0f + 1.1f);
    return lerp(0.047f, 0.024f, t) + bump;
  };

  struct Wedge { float a0, a1, push, lift; };
  const Wedge wedges[5] = {
    {0.05f, 1.29f, 0.007f, 0.003f},
    {1.34f, 2.63f, 0.002f, 0.000f},
    {2.67f, 3.86f, 0.000f, 0.000f},
    {3.90f, 5.06f, 0.002f, 0.000f},
    {5.14f, 6.23f, 0.006f, 0.002f}
  };
  for (int wi = 0; wi < 5; ++wi) {
    const Wedge &w = wedges[wi];
    const int segs = 3;
    float midA = (w.a0 + w.a1) * 0.5f + impactYaw;
    vec3 shift{std::cos(midA) * w.push, w.lift, -std::sin(midA) * w.push};
    auto wpt = [&](float a, float r, float y) {
      return vec3{std::cos(a + impactYaw) * r, y, -std::sin(a + impactYaw) * r} + shift;
    };
    const float rIn = 0.018f;
    const float yBot = -0.006f;
    for (int k = 0; k < segs; ++k) {
      float aA = lerp(w.a0, w.a1, float(k) / float(segs));
      float aB = lerp(w.a0, w.a1, float(k + 1) / float(segs));
      float rOutA = collarRad(aA), rOutB = collarRad(aB);
      float rMidA = rOutA - 0.016f, rMidB = rOutB - 0.016f;
      vec3 iA = wpt(aA, rIn, collarTopY(aA, rIn));
      vec3 iB = wpt(aB, rIn, collarTopY(aB, rIn));
      vec3 mA = wpt(aA, rMidA, collarTopY(aA, rMidA));
      vec3 mB = wpt(aB, rMidB, collarTopY(aB, rMidB));
      vec3 oA = wpt(aA, rOutA, collarTopY(aA, rOutA) - 0.008f);
      vec3 oB = wpt(aB, rOutB, collarTopY(aB, rOutB) - 0.008f);
      vec3 bA = wpt(aA, rOutA + 0.004f, yBot);
      vec3 bB = wpt(aB, rOutB + 0.004f, yBot);
      vec3 biA = wpt(aA, rIn, yBot);
      vec3 biB = wpt(aB, rIn, yBot);
      float am = (aA + aB) * 0.5f + impactYaw;
      vec3 radN{std::cos(am), 0.0f, -std::sin(am)};
      m.st = (wi == 0 || wi == 4) ? stConcMain : stConcTop;
      quadN(iA, iB, mB, mA, vec3{0.0f, 1.0f, 0.0f});
      m.st = stConcMain;
      quadN(mA, mB, oB, oA, norm(radN * 0.7f + vec3{0.0f, 0.7f, 0.0f}));
      m.st = stConcDark;
      quadN(oA, oB, bB, bA, radN);
      if (k == 0) {
        vec3 wn{std::sin(aA + impactYaw), 0.0f, std::cos(aA + impactYaw)};
        m.st = stConcCore;
        quadN(biA, iA, mA, wpt(aA, rMidA, yBot), wn);
        quadN(wpt(aA, rMidA, yBot), mA, oA, bA, wn);
      }
      if (k == segs - 1) {
        vec3 wn{-std::sin(aB + impactYaw), 0.0f, -std::cos(aB + impactYaw)};
        m.st = stConcCore;
        quadN(biB, iB, mB, wpt(aB, rMidB, yBot), wn);
        quadN(wpt(aB, rMidB, yBot), mB, oB, bB, wn);
      }
    }
  }

  // Irregular fractured concrete rubble chips & flakes resting on ground
  auto emitChip = [&](vec3 c, float rx, float ry, float rz, float yaw) {
    vec3 bt[6], tp[6];
    for (int i = 0; i < 6; ++i) {
      float a = float(i) * (TAU / 6.0f) + rng.r(-0.18f, 0.18f);
      float sc = rng.r(0.76f, 1.18f);
      float lx = std::cos(a) * rx * sc;
      float lz = std::sin(a) * rz * sc;
      bt[i] = c + rotY(vec3{lx, -0.002f, lz}, yaw);
      tp[i] = c + rotY(vec3{lx * rng.r(0.58f, 0.86f), ry * rng.r(0.72f, 1.10f), lz * rng.r(0.58f, 0.86f)}, yaw);
    }
    vec3 topC = c + vec3{0.0f, ry * 1.05f, 0.0f};
    for (int i = 0; i < 6; ++i) {
      int j = (i + 1) % 6;
      vec3 nm = norm((bt[i] + bt[j]) * 0.5f - c);
      quadN(bt[i], bt[j], tp[j], tp[i], nm);
      quadN(tp[i], tp[j], topC, topC, vec3{0.0f, 1.0f, 0.0f});
    }
  };
  m.st = stConcDark;
  const float chipAng[6] = {0.18f, -0.25f, 0.65f, -0.78f, 2.05f, 4.35f};
  const float chipDist[6] = {0.148f, 0.156f, 0.142f, 0.165f, 0.144f, 0.149f};
  for (int i = 0; i < 6; ++i) {
    float a = chipAng[i] + impactYaw;
    vec3 cp{std::cos(a) * chipDist[i], 0.0f, -std::sin(a) * chipDist[i]};
    m.st = (i < 2) ? stConcMain : stConcDark;
    emitChip(cp, rng.r(0.012f, 0.022f), rng.r(0.011f, 0.019f), rng.r(0.009f, 0.016f), rng.r(0.0f, TAU));
  }
  // Rust-stained grit flakes right at the collar-to-steel seam
  m.st = stDirt;
  emitChip(rotY(vec3{0.044f, 0.032f, 0.016f}, impactYaw), 0.016f, 0.011f, 0.012f, 0.5f);
  emitChip(rotY(vec3{0.042f, 0.031f, -0.018f}, impactYaw), 0.015f, 0.010f, 0.012f, 1.8f);
  emitChip(rotY(vec3{-0.038f, 0.036f, 0.010f}, impactYaw), 0.013f, 0.009f, 0.015f, 2.4f);

  // Loose galvanized washer lying flush on concrete Wedge 1 top slope
  {
    float wa = 1.92f;
    float wr = 0.072f;
    float wShift = wedges[1].push;
    float midA1 = (wedges[1].a0 + wedges[1].a1) * 0.5f + impactYaw;
    vec3 sh{std::cos(midA1) * wShift, wedges[1].lift, -std::sin(midA1) * wShift};
    vec3 wc{std::cos(wa + impactYaw) * wr, collarTopY(wa, wr), -std::sin(wa + impactYaw) * wr};
    wc += sh;
    vec3 radDir{std::cos(wa + impactYaw), 0.0f, -std::sin(wa + impactYaw)};
    vec3 wn = norm(vec3{0.0f, 1.0f, 0.0f} + radDir * 0.22f);
    vec3 wu = norm(cross(vec3{0.0f, 1.0f, 0.0f}, wn));
    vec3 wv = norm(cross(wn, wu));
    const int ws = 10;
    const float rO = 0.0105f, rI = 0.0052f, wT = 0.0020f;
    m.st = stBolt;
    for (int i = 0; i < ws; ++i) {
      float a0 = float(i) * (TAU / float(ws)), a1 = float(i + 1) * (TAU / float(ws));
      vec3 d0 = wu * std::cos(a0) + wv * std::sin(a0);
      vec3 d1 = wu * std::cos(a1) + wv * std::sin(a1);
      vec3 o0 = wc + d0 * rO, o1 = wc + d1 * rO, i0 = wc + d0 * rI, i1 = wc + d1 * rI;
      vec3 t0 = wn * wT;
      quadN(o0 + t0, o1 + t0, i1 + t0, i0 + t0, wn);
      quadN(o0, o1, o1 + t0, o0 + t0, norm(d0 + d1));
      quadN(i0, i1, i1 + t0, i0 + t0, norm(d0 + d1) * -1.0f);
    }
  }

  // --- Bent U-profile steel post: web with punched hole row ---
  auto drawSolidBand = [&](float s0, float s1) {
    float sm = (s0 + s1) * 0.5f;
    Frame f0 = evalFrame(s0), f1 = evalFrame(s1);
    vec3 wn = norm((f0.f + f1.f) * 0.5f);
    float rStops[4] = {-halfW, -holeBoxW, holeBoxW, halfW};
    for (int k = 0; k < 3; ++k) {
      vec3 a = webPos(s0, rStops[k]), b = webPos(s0, rStops[k + 1]);
      vec3 c = webPos(s1, rStops[k + 1]), d = webPos(s1, rStops[k]);
      m.st = webSteel(sm, false);
      quadN(a + f0.f * (T * 0.5f), b + f0.f * (T * 0.5f), c + f1.f * (T * 0.5f), d + f1.f * (T * 0.5f), wn);
      m.st = webSteel(sm, true);
      quadN(a - f0.f * (T * 0.5f), b - f0.f * (T * 0.5f), c - f1.f * (T * 0.5f), d - f1.f * (T * 0.5f), wn * -1.0f);
    }
  };

  auto drawHoleBand = [&](float s0, float s1, float stretchY, bool tornTop) {
    float sMid = (s0 + s1) * 0.5f;
    float hH = (s1 - s0) * 0.5f;
    Frame fM = evalFrame(sMid);
    // Side cheeks matching hole band height
    for (int side = -1; side <= 1; side += 2) {
      float ra = (side < 0) ? -halfW : holeBoxW;
      float rb = (side < 0) ? -holeBoxW : halfW;
      float sTopA = s1, sTopB = s1;
      if (tornTop) {
        if (side < 0) { sTopA = 0.232f; sTopB = 0.222f; }
        else          { sTopA = 0.214f; sTopB = 0.200f; }
      }
      if (!tornTop) {
        Frame f0 = evalFrame(s0), f1 = evalFrame(s1);
        m.st = webSteel(sMid, false);
        quadN(webPos(s0, ra) + f0.f * (T * 0.5f), webPos(s0, rb) + f0.f * (T * 0.5f),
              webPos(s1, rb) + f1.f * (T * 0.5f), webPos(s1, ra) + f1.f * (T * 0.5f), fM.f);
        m.st = webSteel(sMid, true);
        quadN(webPos(s0, ra) - f0.f * (T * 0.5f), webPos(s0, rb) - f0.f * (T * 0.5f),
              webPos(s1, rb) - f1.f * (T * 0.5f), webPos(s1, ra) - f1.f * (T * 0.5f), fM.f * -1.0f);
      } else {
        // Split jagged cheeks at top tear
        float rMid = (ra + rb) * 0.5f;
        float sTopM = (side < 0) ? 0.239f : 0.208f;
        float rs[3] = {ra, rMid, rb};
        float stp[3] = {sTopA, sTopM, sTopB};
        for (int q = 0; q < 2; ++q) {
          Frame f0 = evalFrame(s0);
          Frame fA = evalFrame(stp[q]), fB = evalFrame(stp[q + 1]);
          vec3 p0 = webPos(s0, rs[q]), p1 = webPos(s0, rs[q + 1]);
          vec3 p2 = webPos(stp[q + 1], rs[q + 1]), p3 = webPos(stp[q], rs[q]);
          m.st = stGalv;
          quadN(p0 + f0.f * (T * 0.5f), p1 + f0.f * (T * 0.5f), p2 + fB.f * (T * 0.5f), p3 + fA.f * (T * 0.5f), fM.f);
          m.st = stGalvDark;
          quadN(p0 - f0.f * (T * 0.5f), p1 - f0.f * (T * 0.5f), p2 - fB.f * (T * 0.5f), p3 - fA.f * (T * 0.5f), fM.f * -1.0f);
          m.st = stShear;
          stripCap(p3, fA.f, p2, fB.f, T, (fA.u + fB.u) * 0.5f);
        }
      }
    }

    // Center punched hole (16 segments aligned to box corners)
    const int NS = 16;
    int kStart = tornTop ? 7 : 0;
    int kEnd   = tornTop ? 16 : 16;
    for (int k = kStart; k < kEnd; ++k) {
      float a0 = float(k % NS) * (TAU / float(NS));
      float a1 = float((k + 1) % NS) * (TAU / float(NS));
      float c0 = std::cos(a0), sn0 = std::sin(a0), c1 = std::cos(a1), sn1 = std::sin(a1);
      float d0 = std::max(std::fabs(c0), std::fabs(sn0));
      float d1 = std::max(std::fabs(c1), std::fabs(sn1));
      float sO0 = sMid + (sn0 / d0) * hH, rO0 = (c0 / d0) * holeBoxW;
      float sO1 = sMid + (sn1 / d1) * hH, rO1 = (c1 / d1) * holeBoxW;
      float sI0 = sMid + sn0 * holeRad * stretchY, rI0 = c0 * holeRad;
      float sI1 = sMid + sn1 * holeRad * stretchY, rI1 = c1 * holeRad;
      if (tornTop && k == 7) sO0 = 0.222f;
      if (tornTop && k == 15) sO1 = 0.214f;
      Frame fo0 = evalFrame(sO0), fo1 = evalFrame(sO1), fi0 = evalFrame(sI0), fi1 = evalFrame(sI1);
      vec3 o0 = webPos(sO0, rO0), o1 = webPos(sO1, rO1);
      vec3 i0 = webPos(sI0, rI0), i1 = webPos(sI1, rI1);
      m.st = webSteel(sMid, false);
      quadN(o0 + fo0.f * (T * 0.5f), o1 + fo1.f * (T * 0.5f), i1 + fi1.f * (T * 0.5f), i0 + fi0.f * (T * 0.5f), fM.f);
      m.st = webSteel(sMid, true);
      quadN(o0 - fo0.f * (T * 0.5f), o1 - fo1.f * (T * 0.5f), i1 - fi1.f * (T * 0.5f), i0 - fi0.f * (T * 0.5f), fM.f * -1.0f);
      // Inner hole thickness wall
      vec3 rimN = norm((fM.r * (c0 + c1) + fM.u * (sn0 + sn1)) * -1.0f);
      m.st = tornTop ? stShear : stRustLite;
      quadN(i0 + fi0.f * (T * 0.5f), i1 + fi1.f * (T * 0.5f), i1 - fi1.f * (T * 0.5f), i0 - fi0.f * (T * 0.5f), rimN);
      // Torn open top teeth thickness edges
      if (tornTop && k == 7) {
        m.st = stShear;
        stripCap(o0, fo0.f, i0, fi0.f, T, fM.u);
      }
      if (tornTop && k == 15) {
        m.st = stShear;
        stripCap(i1, fi1.f, o1, fo1.f, T, fM.u);
      }
    }
  };

  drawSolidBand(0.004f, 0.036f);
  drawSolidBand(0.036f, 0.052f);
  drawSolidBand(0.052f, 0.062f);
  drawHoleBand(0.062f, 0.078f, 1.00f, false);
  drawSolidBand(0.078f, 0.088f);
  drawSolidBand(0.088f, 0.098f);
  drawHoleBand(0.098f, 0.114f, 1.02f, false);
  drawSolidBand(0.114f, 0.124f);
  drawSolidBand(0.124f, 0.134f);
  drawHoleBand(0.134f, 0.150f, 1.18f, false);
  drawSolidBand(0.150f, 0.160f);
  drawSolidBand(0.160f, 0.170f);
  drawHoleBand(0.170f, 0.186f, 1.06f, false);
  drawSolidBand(0.186f, 0.196f);
  drawSolidBand(0.196f, 0.206f);
  drawHoleBand(0.206f, 0.222f, 1.04f, true);

  // --- Side flanges & outer return lips (buckled & asymmetrically torn) ---
  for (int si = 0; si < 2; ++si) {
    float sd = (si == 0) ? -1.0f : 1.0f;
    float sTear = (si == 0) ? 0.148f : 0.172f;
    float sTopBase = (si == 0) ? 0.228f : 0.200f;
    float jTop[4] = {
      sTopBase,
      sTopBase - 0.004f,
      sTopBase - (si == 0 ? 0.016f : 0.014f),
      sTopBase - (si == 0 ? 0.028f : 0.024f)
    };
    const int NB = 14;
    auto flangeNode = [&](float s, int j, vec3 &outP, vec3 &outN) {
      Frame fr = evalFrame(s);
      float tearT = clampf((s - sTear) / (sTopBase - sTear), 0.0f, 1.0f);
      float buckle = ((si == 0) ? 0.0055f : 0.0042f) *
                     std::exp(-((s - (si == 0 ? 0.108f : 0.118f)) * (s - (si == 0 ? 0.108f : 0.118f))) / 0.0009f);
      float peel = ((si == 0) ? 0.88f : 0.44f) * tearT * tearT;
      float gap  = ((si == 0) ? 0.011f : 0.006f) * tearT * tearT;
      float lr[4] = {0.0f, 0.0032f, 0.0032f + buckle, 0.0032f + buckle + lipW};
      float lf[4] = {0.0f, 0.0032f, flangeD, flangeD};
      float lnr[4] = {0.0f, sd * 0.72f, sd * 0.82f, sd * 0.18f};
      float lnf[4] = {-1.0f, -0.69f, -0.57f, -0.98f};
      float rRel = lr[j] * sd;
      float fRel = lf[j];
      float cp = std::cos(peel), sp = std::sin(peel);
      float rr = rRel * cp + fRel * sd * sp;
      float ff = -rRel * sd * sp + fRel * cp;
      float nr = lnr[j] * cp + lnf[j] * sd * sp;
      float nf = -lnr[j] * sd * sp + lnf[j] * cp;
      outP = fr.p + fr.r * (sd * (halfW + gap) + rr) + fr.f * ff;
      outN = norm(fr.r * nr + fr.f * nf);
    };

    for (int j = 0; j < 3; ++j) {
      float sEnd = std::min(jTop[j], jTop[j + 1]);
      float sEndMax = std::max(jTop[j], jTop[j + 1]);
      for (int bi = 0; bi < NB; ++bi) {
        float s0 = lerp(sMin, sEndMax, float(bi) / float(NB));
        float s1 = lerp(sMin, sEndMax, float(bi + 1) / float(NB));
        float sm = (s0 + s1) * 0.5f;
        vec3 pA0, nA0, pB0, nB0, pA1, nA1, pB1, nB1;
        float sA1 = std::min(s1, jTop[j]);
        float sB1 = std::min(s1, jTop[j + 1]);
        float sA0 = std::min(s0, jTop[j]);
        float sB0 = std::min(s0, jTop[j + 1]);
        if (sA1 <= sA0 && sB1 <= sB0) continue;
        flangeNode(sA0, j, pA0, nA0);
        flangeNode(sB0, j + 1, pB0, nB0);
        flangeNode(sA1, j, pA1, nA1);
        flangeNode(sB1, j + 1, pB1, nB1);
        vec3 wn = norm(nA0 + nB0 + nA1 + nB1);
        m.st = (sm < 0.064f) ? stRust : ((j == 0 && sm > sTear) ? stRustLite : stGalv);
        quadN(pA0 + nA0 * (T * 0.5f), pB0 + nB0 * (T * 0.5f), pB1 + nB1 * (T * 0.5f), pA1 + nA1 * (T * 0.5f), wn);
        m.st = (sm < 0.064f) ? stRust : stGalvDark;
        quadN(pA0 - nA0 * (T * 0.5f), pB0 - nB0 * (T * 0.5f), pB1 - nB1 * (T * 0.5f), pA1 - nA1 * (T * 0.5f), wn * -1.0f);
        // Outer lip rim edge
        if (j == 2) {
          Frame fm = evalFrame(sm);
          m.st = stGalvDark;
          stripCap(pB0, nB0, pB1, nB1, T, fm.r * sd);
        }
        // Torn seam exposed raw steel edges (both flange root & web edge)
        if (j == 0 && sm >= sTear) {
          Frame fm = evalFrame(sm);
          m.st = stShear;
          stripCap(pA0, nA0, pA1, nA1, T, fm.r * -sd);
          vec3 w0 = webPos(s0, sd * halfW), w1 = webPos(s1, sd * halfW);
          Frame f0 = evalFrame(s0), f1 = evalFrame(s1);
          stripCap(w0, f0.f, w1, f1.f, T, fm.r * sd);
        }
      }
      // Top sheared edge cap of flange strip
      vec3 tA, ntA, tB, ntB;
      flangeNode(jTop[j], j, tA, ntA);
      flangeNode(jTop[j + 1], j + 1, tB, ntB);
      m.st = stShear;
      stripCap(tA, ntA, tB, ntB, T, evalFrame(sEnd).u);
    }
  }

  // Curled jagged metal tongue peeling forward at the top left peak
  {
    Frame ft0 = evalFrame(0.228f), ft1 = evalFrame(0.244f);
    vec3 c0 = webPos(0.228f, -0.025f), c1 = webPos(0.228f, -0.013f);
    vec3 c2 = ft1.p + ft1.r * -0.016f + ft1.f * 0.008f;
    vec3 c3 = ft1.p + ft1.r * -0.027f + ft1.f * 0.011f;
    m.st = stShear;
    thickQuad(c0, c1, c2, c3, norm(ft0.f * 0.85f + ft0.u * 0.52f), T * 0.9f);
  }

  // Small torn steel burrs at the flange rip roots
  m.st = stShear;
  {
    Frame fl = evalFrame(0.150f);
    vec3 bp = fl.p + fl.r * -0.030f + fl.f * 0.002f;
    thickQuad(bp, bp + fl.u * 0.011f, bp + fl.u * 0.014f + fl.r * -0.009f + fl.f * 0.006f, bp + fl.r * -0.004f + fl.f * 0.004f, fl.f, 0.0022f);
    Frame fr = evalFrame(0.175f);
    vec3 br = fr.p + fr.r * 0.030f + fr.f * 0.002f;
    thickQuad(br, br + fr.u * 0.008f, br + fr.u * 0.010f + fr.r * 0.007f + fr.f * 0.005f, br + fr.r * 0.003f + fr.f * 0.003f, fr.f, 0.0022f);
  }

  // --- Corroded M10 bolt, washers & hex nut remaining in Hole 1 ---
  {
    Frame fb = evalFrame(0.106f);
    vec3 hc = webPos(0.106f, 0.0f);
    vec3 ax = norm(fb.f + fb.r * 0.08f);
    m.st = stBolt;
    m.cyl(hc - ax * 0.009f, hc + ax * 0.013f, 0.0042f, 0.0042f, 8, true);   // shaft
    m.cyl(hc - ax * 0.0042f, hc - ax * 0.0020f, 0.0105f, 0.0105f, 10, true); // rear washer
    m.cyl(hc - ax * 0.0098f, hc - ax * 0.0042f, 0.0080f, 0.0078f, 6, true);  // hex head
    m.cyl(hc + ax * 0.0020f, hc + ax * 0.0042f, 0.0105f, 0.0105f, 10, true); // front washer
    m.st = stRustLite;
    m.cyl(hc + ax * 0.0042f, hc + ax * 0.0110f, 0.0082f, 0.0082f, 6, true);  // hex nut
  }

  m.X = X0;
}

static void dsMeterStump(MB &m) {
  if (NightMesh::append<grid_placed_dsMeterStump>(m, 123u)) return;
  const mat4 X0 = m.X;
  m.X = X0 * mQuat(qaxis({0.0f, 1.0f, 0.0f}, 0.22f));
  Rng r(4079);

  auto ss = [](float x) {
    x = clampf(x, 0.0f, 1.0f);
    return x * x * (3.0f - 2.0f * x);
  };
  auto emitChunk = [&](vec3 c, float rad, float h, float yaw, float tx, float tz) {
    const int n = 6;
    vec3 b[6], t[6];
    float ca = std::cos(yaw), sa = std::sin(yaw);
    float ct = std::cos(tx), st = std::sin(tx);
    float cz = std::cos(tz), sz = std::sin(tz);
    for (int i = 0; i < n; ++i) {
      float a = float(i) * (TAU / float(n)) + r.r(-0.18f, 0.18f);
      float rr = rad * r.r(0.76f, 1.16f);
      float lx = rr * std::cos(a), lz = rr * std::sin(a);
      float ht = h * r.r(0.58f, 1.12f);
      auto rot = [&](float px, float py, float pz) {
        float y1 = py * ct - pz * st, z1 = py * st + pz * ct;
        float x2 = px * cz - y1 * sz, y2 = px * sz + y1 * cz;
        return vec3{c.x + x2 * ca - z1 * sa, c.y + y2, c.z + x2 * sa + z1 * ca};
      };
      b[i] = rot(lx * 1.12f, -0.004f, lz * 1.12f);
      t[i] = rot(lx * r.r(0.68f, 0.94f), ht, lz * r.r(0.68f, 0.94f));
    }
    for (int i = 0; i < n; ++i) {
      int j = (i + 1) % n;
      m.quad(b[i], t[i], t[j], b[j]);
    }
    m.quad(t[0], t[3], t[2], t[1]);
    m.quad(t[0], t[5], t[4], t[3]);
  };

  // Sub-base dark crack filler so cracks have real depth and no void
  m.st = S(0x3B3833, M_ROCK, 0.97f, 0.0f, 0.0f);
  m.cyl({0.0f, -0.025f, 0.0f}, {0.0f, 0.023f, 0.0f}, 0.116f, 0.111f, 14, true);

  // Thin weathered grit/dust apron fading the collar into Y=0
  m.st = S(0x6D6962, M_ROCK, 0.96f, 0.0f, 0.0f);
  const int aprN = 16;
  vec3 aIn[16], aOut[16];
  for (int i = 0; i < aprN; ++i) {
    float th = float(i) * (TAU / float(aprN));
    float rip = 0.007f * std::sin(th * 3.0f + 0.5f) + 0.005f * std::cos(th * 5.0f - 0.8f);
    float r0 = 0.106f, r1 = 0.148f + rip;
    aIn[i] = {r0 * std::cos(th), 0.007f, r0 * std::sin(th)};
    aOut[i] = {r1 * std::cos(th), -0.002f, r1 * std::sin(th)};
  }
  for (int i = 0; i < aprN; ++i) {
    int j = (i + 1) % aprN;
    m.quad(aIn[i], aIn[j], aOut[j], aOut[i]);
  }

  // Cracked concrete collar in 6 wedge segments with real physical crack gaps
  const float sp[7] = {0.16f, 1.12f, 2.28f, 3.06f, 4.02f, 5.26f, TAU + 0.16f};
  const float gapLo[6] = {0.026f, 0.022f, 0.036f, 0.046f, 0.030f, 0.024f};
  const float gapHi[6] = {0.044f, 0.038f, 0.062f, 0.078f, 0.052f, 0.040f};
  const float wLift[6] = {-0.0025f, 0.0005f, 0.0038f, 0.0045f, 0.0018f, -0.0018f};
  const unsigned int wCol[6] = {0x85847F, 0x8E8D87, 0x92908A, 0x8A8983, 0x908E88, 0x86857F};

  auto collarR = [](float th) {
    float base = 0.123f + 0.007f * std::sin(th * 2.0f + 0.4f)
               + 0.005f * std::cos(th * 5.0f - 0.6f)
               + 0.003f * std::sin(th * 7.0f + 1.1f);
    float chip = std::exp(-std::pow(std::sin(th * 0.5f), 2.0f) * 18.0f); // impact side chip (+X)
    return base - 0.011f * chip;
  };
  auto cylPt = [](float rad, float y, float th) {
    return vec3{rad * std::cos(th), y, rad * std::sin(th)};
  };

  for (int w = 0; w < 6; ++w) {
    const int segs = 5;
    float t0 = sp[w] + gapLo[w];
    float t1 = sp[w + 1] - gapLo[(w + 1) % 6];
    float o0 = sp[w] + gapHi[w];
    float o1 = sp[w + 1] - gapHi[(w + 1) % 6];
    float lift = wLift[w];
    vec3 pInB[6], pInT[6], pMdT[6], pBvT[6], pOuT[6], pOuB[6];

    for (int k = 0; k <= segs; ++k) {
      float u = float(k) / float(segs);
      float thi = lerp(t0, t1, u);
      float tho = lerp(o0, o1, u);
      float pull = clampf(-std::cos(thi), 0.0f, 1.0f);
      float rIn = 0.0315f + 0.0050f * pull * pull;
      float rOut = collarR(tho);
      float rBev = rOut - 0.012f;
      float rMid = lerp(rIn, rBev, 0.54f);
      float bump = r.r(-0.0012f, 0.0012f);
      float yIn = 0.039f + lift + 0.003f * pull + bump;
      float yMid = 0.035f + lift + 0.001f * pull + bump * 0.8f;
      float yBev = 0.027f + lift * 0.6f + bump * 0.6f;
      float yOuT = 0.014f + lift * 0.2f;
      pInB[k] = cylPt(rIn, -0.025f, thi);
      pInT[k] = cylPt(rIn, yIn, thi);
      pMdT[k] = cylPt(rMid, yMid, lerp(thi, tho, 0.5f));
      pBvT[k] = cylPt(rBev, yBev, tho);
      pOuT[k] = cylPt(rOut, yOuT, tho);
      pOuB[k] = cylPt(rOut + 0.002f, -0.025f, tho);
    }

    m.st = S(wCol[w], M_STONE, 0.92f, 0.0f, 0.0f);
    for (int k = 0; k < segs; ++k) {
      m.quad(pInT[k], pInT[k + 1], pMdT[k + 1], pMdT[k]);
      m.quad(pMdT[k], pMdT[k + 1], pBvT[k + 1], pBvT[k]);
      m.quad(pBvT[k], pBvT[k + 1], pOuT[k + 1], pOuT[k]);
      m.quad(pOuB[k], pOuT[k], pOuT[k + 1], pOuB[k + 1]);
      m.quad(pInB[k], pInB[k + 1], pInT[k + 1], pInT[k]);
    }
    // Exposed dark fracture crack side walls
    m.st = S(0x5E5B55, M_ROCK, 0.96f, 0.0f, 0.0f);
    vec3 mB0 = {pMdT[0].x, -0.025f, pMdT[0].z};
    vec3 bB0 = {pBvT[0].x, -0.025f, pBvT[0].z};
    m.quad(pInB[0], pInT[0], pMdT[0], mB0);
    m.quad(mB0, pMdT[0], pBvT[0], bB0);
    m.quad(bB0, pBvT[0], pOuT[0], pOuB[0]);
    vec3 mB1 = {pMdT[segs].x, -0.025f, pMdT[segs].z};
    vec3 bB1 = {pBvT[segs].x, -0.025f, pBvT[segs].z};
    m.quad(pInB[segs], mB1, pMdT[segs], pInT[segs]);
    m.quad(mB1, bB1, pBvT[segs], pMdT[segs]);
    m.quad(bB1, pOuB[segs], pOuT[segs], pBvT[segs]);
  }

  // Broken mortar/grout fillet sealing the post entry into the collar
  const float gArc[5][2] = {{0.24f, 1.06f}, {1.20f, 2.18f}, {2.40f, 2.94f}, {3.22f, 3.92f}, {4.12f, 5.18f}};
  for (int g = 0; g < 5; ++g) {
    bool rusty = (g == 0 || g == 4);
    m.st = S(rusty ? 0x6A4E3C : 0x6E685F, M_STONE, 0.94f, 0.0f, 0.0f);
    vec3 giT[4], goT[4], goB[4], giB[4];
    for (int k = 0; k <= 3; ++k) {
      float th = lerp(gArc[g][0], gArc[g][1], float(k) / 3.0f);
      float pull = clampf(-std::cos(th), 0.0f, 1.0f);
      float ri = 0.0298f + 0.0020f * pull;
      float ro = 0.050f + r.r(-0.003f, 0.004f);
      giT[k] = cylPt(ri, 0.050f + r.r(-0.002f, 0.003f), th);
      goT[k] = cylPt(ro - 0.006f, 0.041f + r.r(-0.002f, 0.002f), th);
      goB[k] = cylPt(ro, 0.031f, th);
      giB[k] = cylPt(ri, 0.030f, th);
    }
    for (int k = 0; k < 3; ++k) {
      m.quad(giT[k], giT[k + 1], goT[k + 1], goT[k]);
      m.quad(goB[k], goT[k], goT[k + 1], goB[k + 1]);
    }
    m.quad(giB[0], giT[0], goT[0], goB[0]);
    m.quad(giB[3], goB[3], goT[3], giT[3]);
  }

  // Swollen corrosion rust-scale collar right above mortar seam
  m.st = S(0x593623, M_METAL, 0.89f, 0.0f, 0.22f);
  const int rsN = 16;
  vec3 rsB[16], rsM[16], rsT[16];
  for (int i = 0; i < rsN; ++i) {
    float th = float(i) * (TAU / float(rsN));
    float lump = r.r(0.0010f, 0.0028f);
    rsB[i] = cylPt(0.0302f + lump, 0.042f, th);
    rsM[i] = cylPt(0.0298f + lump * 0.9f, 0.056f + r.r(-0.004f, 0.005f), th);
    rsT[i] = cylPt(0.0295f, 0.062f + r.r(-0.003f, 0.004f), th);
  }
  for (int i = 0; i < rsN; ++i) {
    int j = (i + 1) % rsN;
    m.quad(rsB[i], rsM[i], rsM[j], rsB[j]);
    m.quad(rsM[i], rsT[i], rsT[j], rsM[j]);
  }

  // Centerline arc-length lookup table for bent pipe (kink at L ~ 0.089m, ~31.5 deg lean toward +X)
  const int LUT_N = 48;
  const float LUT_MAX = 0.264f;
  const float dLut = LUT_MAX / float(LUT_N);
  vec3 lutC[49];
  float lutA[49], lutZ[49];
  lutC[0] = {0.0f, -0.015f, 0.0f};
  lutA[0] = 0.0f;
  lutZ[0] = 0.0f;
  for (int i = 1; i <= LUT_N; ++i) {
    float L = float(i) * dLut;
    float a = 0.55f * ss((L - 0.060f) / 0.058f);
    float az = 0.045f * ss((L - 0.072f) / 0.060f);
    float am = 0.5f * (lutA[i - 1] + a);
    lutA[i] = a;
    lutZ[i] = az;
    lutC[i] = lutC[i - 1] + vec3{std::sin(am) * dLut, std::cos(am) * dLut, std::sin(az) * dLut};
  }

  auto evalPipe = [&](float L, float th, float rOff, vec3 &outPos, vec3 &outRad) {
    float f = clampf(L / dLut, 0.0f, float(LUT_N) - 0.0001f);
    int idx = int(f);
    float t = f - float(idx);
    vec3 C = lerp(lutC[idx], lutC[idx + 1], t);
    float a = lerp(lutA[idx], lutA[idx + 1], t);
    vec3 N = {std::cos(a), -std::sin(a), 0.0f};
    vec3 B = {0.0f, 0.0f, 1.0f};
    float dk = (L - 0.089f) / 0.019f;
    float k = std::exp(-dk * dk);
    float d1 = (L - 0.072f) / 0.009f;
    float d2 = (L - 0.107f) / 0.009f;
    float cs = std::cos(th), sn = std::sin(th);
    float cPos = std::max(0.0f, cs);
    float crease = -0.0062f * k * cPos * cPos * cPos
                 + 0.0022f * (std::exp(-d1 * d1) + std::exp(-d2 * d2)) * cPos * cPos;
    float rx = 0.0300f * (1.0f - 0.22f * k) + crease + rOff;
    float rz = 0.0300f * (1.0f + 0.16f * k) + rOff;
    outRad = norm(N * cs + B * sn);
    outPos = C + N * (rx * cs) + B * (rz * sn);
  };

  auto topLen = [](float th) {
    float spine = std::cos(th); // tallest near +X compression spine, torn lower near -X
    return 0.212f + 0.024f * spine
         + 0.011f * std::sin(th * 3.0f + 0.4f)
         + 0.008f * std::cos(th * 5.0f - 0.7f)
         + 0.005f * std::sin(th * 7.0f + 1.3f);
  };

  // Hollow bent/buckled/torn steel pipe (OD 0.06m, wall ~4.0mm, open V-gash on -X tension side)
  const int N_SEG = 24, N_ROW = 11, I_GASH = 6;
  vec3 oP[12][25], iP[12][25];
  float gGapL[12], gGapR[12];
  for (int i = 0; i <= N_ROW; ++i) {
    float s = float(i) / float(N_ROW);
    float ot = (i <= I_GASH) ? 0.0f : float(i - I_GASH) / float(N_ROW - I_GASH);
    gGapL[i] = 0.54f * std::pow(ot, 0.85f);
    gGapR[i] = 0.62f * std::pow(ot, 0.92f);
    float th0 = PI + gGapL[i];
    float th1 = 3.0f * PI - gGapR[i];
    for (int j = 0; j <= N_SEG; ++j) {
      float u = float(j) / float(N_SEG);
      float th = lerp(th0, th1, u);
      float L = s * topLen(th);
      float dEdge = float(std::min(j, N_SEG - j));
      float edge = clampf(1.0f - dEdge / 4.2f, 0.0f, 1.0f);
      float flare = 0.0110f * ot * edge * edge;
      float dent = 0.0018f * ss((s - 0.70f) / 0.30f) * std::sin(th * 4.0f - s * 3.0f);
      vec3 rDir, po, pi;
      evalPipe(L, th, flare + dent, po, rDir);
      evalPipe(L, th, flare + dent - 0.0040f, pi, rDir);
      oP[i][j] = po;
      iP[i][j] = pi;
    }
  }

  // Outer galvanized weathered steel shell
  m.st = S(0x757A7E, M_METAL, 0.56f, 0.0f, 0.70f);
  for (int i = 0; i < N_ROW; ++i) {
    for (int j = 0; j < N_SEG; ++j) {
      m.quad(oP[i][j], oP[i + 1][j], oP[i + 1][j + 1], oP[i][j + 1]);
    }
  }

  // Inner dark oxidized pipe cavity (starts above concrete floor)
  m.st = S(0x32261F, M_METAL, 0.92f, 0.0f, 0.22f);
  for (int i = 2; i < N_ROW; ++i) {
    for (int j = 0; j < N_SEG; ++j) {
      m.quad(iP[i][j], iP[i][j + 1], iP[i + 1][j + 1], iP[i + 1][j]);
    }
  }

  // Freshly sheared bright steel rim & torn V-gash edges
  m.st = S(0xBCC1C6, M_METAL, 0.45f, 0.0f, 0.88f);
  for (int j = 0; j < N_SEG; ++j) {
    m.quad(oP[N_ROW][j], iP[N_ROW][j], iP[N_ROW][j + 1], oP[N_ROW][j + 1]);
  }
  for (int i = I_GASH; i < N_ROW; ++i) {
    m.quad(oP[i][0], iP[i][0], iP[i + 1][0], oP[i + 1][0]);
    m.quad(oP[i][N_SEG], oP[i + 1][N_SEG], iP[i + 1][N_SEG], iP[i][N_SEG]);
  }

  // Two peeled/curled steel flaps continuing cleanly off the torn V-gash lips
  auto emitFlap = [&](int jStart, int jStep, float curlSign, float lenScale) {
    vec3 fO[4][3], fI[4][3];
    for (int c = 0; c <= 2; ++c) {
      int j = jStart + c * jStep;
      fO[0][c] = oP[N_ROW][j];
      fI[0][c] = iP[N_ROW][j];
      vec3 outDir = norm(fO[0][c] - fI[0][c]);
      vec3 upDir = norm(oP[N_ROW][j] - oP[N_ROW - 1][j]);
      float wFade = (c == 0) ? 1.0f : (c == 1 ? 0.80f : 0.48f);
      for (int k = 1; k <= 3; ++k) {
        float fk = float(k) / 3.0f;
        float ang = fk * 1.45f * curlSign;
        vec3 step = norm(upDir * std::cos(ang) + outDir * std::sin(ang)) * (0.011f * lenScale * wFade);
        vec3 mid = (fO[k - 1][c] + fI[k - 1][c]) * 0.5f + step;
        vec3 nrm = norm(outDir * std::cos(ang) - upDir * std::sin(ang));
        fO[k][c] = mid + nrm * 0.0018f;
        fI[k][c] = mid - nrm * 0.0018f;
      }
    }
    m.st = S(0x757A7E, M_METAL, 0.58f, 0.0f, 0.68f);
    for (int k = 0; k < 3; ++k) {
      for (int c = 0; c < 2; ++c) {
        if (jStep > 0) m.quad(fO[k][c], fO[k + 1][c], fO[k + 1][c + 1], fO[k][c + 1]);
        else m.quad(fO[k][c], fO[k][c + 1], fO[k + 1][c + 1], fO[k + 1][c]);
      }
    }
    m.st = S(0x403128, M_METAL, 0.90f, 0.0f, 0.25f);
    for (int k = 0; k < 3; ++k) {
      for (int c = 0; c < 2; ++c) {
        if (jStep > 0) m.quad(fI[k][c], fI[k][c + 1], fI[k + 1][c + 1], fI[k + 1][c]);
        else m.quad(fI[k][c], fI[k + 1][c], fI[k + 1][c + 1], fI[k][c + 1]);
      }
    }
    m.st = S(0xBCC1C6, M_METAL, 0.45f, 0.0f, 0.88f);
    for (int k = 0; k < 3; ++k) {
      if (jStep > 0) {
        m.quad(fO[k][0], fI[k][0], fI[k + 1][0], fO[k + 1][0]);
        m.quad(fO[k][2], fO[k + 1][2], fI[k + 1][2], fI[k][2]);
      } else {
        m.quad(fO[k][0], fO[k + 1][0], fI[k + 1][0], fI[k][0]);
        m.quad(fO[k][2], fI[k][2], fI[k + 1][2], fO[k + 1][2]);
      }
    }
    for (int c = 0; c < 2; ++c) {
      if (jStep > 0) m.quad(fO[3][c], fI[3][c], fI[3][c + 1], fO[3][c + 1]);
      else m.quad(fO[3][c], fO[3][c + 1], fI[3][c + 1], fI[3][c]);
    }
  };
  emitFlap(0, 1, 1.0f, 1.05f);
  emitFlap(N_SEG, -1, 0.88f, 0.82f);

  // Subtle flaking rust scab nestled cleanly inside the +X compression crease
  m.st = S(0x5B3724, M_METAL, 0.88f, 0.0f, 0.24f);
  vec3 scP[4][6];
  for (int i = 0; i <= 3; ++i) {
    float L = lerp(0.075f, 0.104f, float(i) / 3.0f);
    for (int j = 0; j <= 5; ++j) {
      float th = lerp(-0.68f, 0.68f, float(j) / 5.0f);
      vec3 rDir;
      evalPipe(L, th, 0.0008f, scP[i][j], rDir);
    }
  }
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 5; ++j) {
      m.quad(scP[i][j], scP[i + 1][j], scP[i + 1][j + 1], scP[i][j + 1]);
    }
  }

  // Internal compacted dark debris plug at bottom of visible hollow cavity
  m.st = S(0x2F2A25, M_ROCK, 0.96f, 0.0f, 0.0f);
  m.cyl({0.0f, 0.036f, 0.0f}, {0.0f, 0.048f, 0.0f}, 0.0255f, 0.0246f, 10, true);

  // Corroded meter-head lock-pin / set-screw stud protruding through upper +Z wall
  vec3 pinIn, pinOut, pinDir;
  evalPipe(0.156f, 1.48f, -0.008f, pinIn, pinDir);
  evalPipe(0.156f, 1.48f, 0.0065f, pinOut, pinDir);
  m.st = S(0x543828, M_METAL, 0.84f, 0.0f, 0.42f);
  m.cyl(pinIn, pinOut, 0.0036f, 0.0034f, 8, true);
  m.cyl(pinOut - pinDir * 0.0040f, pinOut + pinDir * 0.0020f, 0.0062f, 0.0058f, 6, true);

  // Fractured concrete spall chunks grounded around impact side (+X) & tension crack (-X)
  const float chData[9][5] = {
    { 0.132f,  0.000f,  0.026f, 0.017f, 0.013f}, // x, y, z, rad, h
    { 0.144f,  0.000f, -0.028f, 0.019f, 0.012f},
    { 0.118f,  0.000f,  0.072f, 0.014f, 0.010f},
    { 0.106f,  0.000f, -0.088f, 0.016f, 0.011f},
    {-0.134f,  0.000f,  0.040f, 0.015f, 0.011f},
    {-0.084f,  0.032f,  0.022f, 0.012f, 0.009f}, // resting on lifted -X collar
    {-0.076f,  0.031f, -0.036f, 0.010f, 0.008f},
    { 0.056f,  0.034f, -0.022f, 0.009f, 0.008f},
    { 0.048f,  0.036f,  0.042f, 0.010f, 0.008f}
  };
  for (int i = 0; i < 9; ++i) {
    bool fresh = (i == 0 || i == 5 || i == 7);
    m.st = S(fresh ? 0xA9A69D : 0x8B8982, fresh ? M_ROCK : M_STONE, 0.94f, 0.0f, 0.0f);
    emitChunk({chData[i][0], chData[i][1], chData[i][2]},
              chData[i][3], chData[i][4],
              r.r(0.0f, TAU), r.r(-0.18f, 0.18f), r.r(-0.18f, 0.18f));
  }

  m.X = X0;
}

static void dsBoltsLeft(MB &m) {
  if (NightMesh::append<grid_placed_dsBoltsLeft>(m, 123u)) return;
  const mat4 X0 = m.X;
  Rng rng(7391);

  const Finish stMortar = S(0x5B5750, M_STONE, 0.92f, 0.f, 0.f);
  const Finish stMortarD = S(0x47423C, M_STONE, 0.95f, 0.f, 0.f);
  const Finish stPlateA = S(0x4C4742, M_METAL, 0.72f, 0.f, 0.62f);
  const Finish stPlateB = S(0x564B41, M_METAL, 0.78f, 0.f, 0.48f);
  const Finish stRustD = S(0x53311E, M_METAL, 0.88f, 0.f, 0.25f);
  const Finish stRustW = S(0x6D4126, M_METAL, 0.85f, 0.f, 0.20f);
  const Finish stWeld = S(0x352D28, M_METAL, 0.84f, 0.f, 0.42f);
  const Finish stPaintA = S(0x3F515E, M_CARPAINT, 0.65f, 0.f, 0.24f);
  const Finish stPaintB = S(0x495762, M_CARPAINT, 0.71f, 0.f, 0.18f);
  const Finish stTabIn = S(0x553927, M_METAL, 0.83f, 0.f, 0.34f);
  const Finish stShear = S(0x8C8780, M_METAL, 0.47f, 0.f, 0.86f);
  const Finish stBoltA = S(0x58534D, M_METAL, 0.56f, 0.f, 0.80f);
  const Finish stBoltB = S(0x5C3C26, M_METAL, 0.81f, 0.f, 0.40f);
  const Finish stWash = S(0x645C52, M_METAL, 0.65f, 0.f, 0.68f);
  const Finish stNut = S(0x4B3627, M_METAL, 0.77f, 0.f, 0.46f);
  const Finish stDirtD = S(0x3D342B, M_ROCK, 0.95f, 0.f, 0.f);
  const Finish stDirtL = S(0x574C3F, M_STONE, 0.93f, 0.f, 0.f);
  const Finish stMoss = S(0x454A34, M_ROCK, 0.96f, 0.f, 0.f);
  const Finish stSpallA = S(0x6C6861, M_STONE, 0.90f, 0.f, 0.f);
  const Finish stSpallB = S(0x4E4A44, M_STONE, 0.92f, 0.f, 0.f);

  auto oQuad = [&](vec3 a, vec3 b, vec3 c, vec3 d, vec3 want) {
    if (dot(cross(b - a, c - a), want) >= 0.f) m.quad(a, b, c, d);
    else m.quad(d, c, b, a);
  };
  auto dsQuad = [&](vec3 a, vec3 b, vec3 c, vec3 d) {
    m.quad(a, b, c, d);
    m.quad(d, c, b, a);
  };

  auto chamferPlate = [&](float hx, float hz, float y0, float y1, float ch, float bev) {
    const float ix = hx - ch, iz = hz - ch;
    const float bx = hx - bev, bz = hz - bev;
    const float bix = bx - ch * 0.85f, biz = bz - ch * 0.85f;
    vec3 o[8] = {
      {ix, 0, -hz}, {hx, 0, -iz}, {hx, 0, iz}, {ix, 0, hz},
      {-ix, 0, hz}, {-hx, 0, iz}, {-hx, 0, -iz}, {-ix, 0, -hz}
    };
    vec3 in[8] = {
      {bix, 0, -bz}, {bx, 0, -biz}, {bx, 0, biz}, {bix, 0, bz},
      {-bix, 0, bz}, {-bx, 0, biz}, {-bx, 0, -biz}, {-bix, 0, -bz}
    };
    vec3 t[8], md[8], bt[8];
    for (int k = 0; k < 8; ++k) {
      float jy = rng.r(-0.0005f, 0.0005f);
      float jx = rng.r(-0.0008f, 0.0008f);
      float jz = rng.r(-0.0008f, 0.0008f);
      t[k] = vec3{in[k].x + jx, y1 + jy, in[k].z + jz};
      md[k] = vec3{o[k].x + jx, y1 - bev + jy, o[k].z + jz};
      bt[k] = vec3{o[k].x + jx, y0, o[k].z + jz};
    }
    vec3 up{0.f, 1.f, 0.f};
    oQuad(t[0], t[1], t[2], t[3], up);
    oQuad(t[0], t[3], t[4], t[5], up);
    oQuad(t[0], t[5], t[6], t[7], up);
    for (int k = 0; k < 8; ++k) {
      int nk = (k + 1) & 7;
      vec3 edgeOut = norm(vec3{(o[k].x + o[nk].x) * 0.5f, 0.f, (o[k].z + o[nk].z) * 0.5f});
      oQuad(md[k], md[nk], t[nk], t[k], norm(edgeOut + up));
      oQuad(bt[k], bt[nk], md[nk], md[k], edgeOut);
    }
  };

  auto tornTab = [&](vec3 base, vec3 dirXZ, float wBase, float hMax, float bend,
                     float jagBias, const Finish &stOut) {
    vec3 dir = norm(vec3{dirXZ.x, 0.f, dirXZ.z});
    vec3 side{-dir.z, 0.f, dir.x};
    const int segs = 3;
    const float th = 0.0016f;
    vec3 fL[4], fR[4], bL[4], bR[4], nrm[4];
    vec3 tangTop{0.f, 1.f, 0.f};
    for (int k = 0; k <= segs; ++k) {
      float u = float(k) / float(segs);
      float curve = u * u;
      float lean = bend * curve;
      float y = base.y - 0.002f + hMax * (u - 0.14f * curve * curve);
      vec3 c = vec3{base.x, y, base.z} + dir * lean;
      vec3 tang = norm(vec3{dir.x * (2.f * bend * u), hMax * (1.f - 0.5f * u * u), dir.z * (2.f * bend * u)});
      if (k == segs) tangTop = tang;
      vec3 n = norm(cross(tang, side));
      nrm[k] = n;
      float taper = lerp(1.f, 0.42f + rng.r(-0.10f, 0.12f), u);
      float wL = wBase * 0.5f * taper + jagBias * u * 0.005f;
      float wR = wBase * 0.5f * taper - jagBias * u * 0.004f;
      float jyL = (k == segs) ? rng.r(-0.004f, 0.003f) : 0.f;
      float jyR = (k == segs) ? rng.r(-0.004f, 0.004f) : 0.f;
      vec3 pL = c - side * wL + vec3{0.f, jyL, 0.f};
      vec3 pR = c + side * wR + vec3{0.f, jyR, 0.f};
      fL[k] = pL + n * (th * 0.5f);
      fR[k] = pR + n * (th * 0.5f);
      bL[k] = pL - n * (th * 0.5f);
      bR[k] = pR - n * (th * 0.5f);
    }
    for (int k = 0; k < segs; ++k) {
      vec3 nMid = norm(nrm[k] + nrm[k + 1]);
      m.st = stOut;
      oQuad(fL[k], fR[k], fR[k + 1], fL[k + 1], nMid);
      m.st = stTabIn;
      oQuad(bL[k], bR[k], bR[k + 1], bL[k + 1], nMid * -1.f);
    }
    m.st = stShear;
    oQuad(fL[segs], fR[segs], bR[segs], bL[segs], tangTop);
  };

  auto boltAssy = [&](vec3 pos, vec3 leanXZ, float height, float bendAmt,
                      float shaftR, bool hero, bool rusty, int nRings) {
    vec3 lean = norm(vec3{leanXZ.x, 0.f, leanXZ.z});
    float washR = shaftR * 2.05f;
    float nutR = shaftR * 1.56f;
    float nutH = shaftR * 1.42f;
    m.st = stWash;
    m.cyl(vec3{pos.x, pos.y - 0.0008f, pos.z},
          vec3{pos.x, pos.y + 0.0024f, pos.z}, washR, washR * 0.96f, 7, true);
    vec3 nutTilt = lean * (nutH * 0.14f);
    m.st = stNut;
    m.cyl(vec3{pos.x, pos.y + 0.0020f, pos.z},
          vec3{pos.x + nutTilt.x, pos.y + 0.0020f + nutH, pos.z + nutTilt.z},
          nutR, nutR, 6, true);

    std::vector<vec3> pts;
    const int nPts = hero ? 5 : 4;
    for (int k = 0; k < nPts; ++k) {
      float u = float(k) / float(nPts - 1);
      float y0 = pos.y - 0.005f;
      float bend = 0.f;
      float yy = y0 + (height + 0.005f) * u;
      if (u > 0.25f) {
        float bu = (u - 0.25f) / 0.75f;
        bend = bendAmt * bu * bu;
        yy = yy - bendAmt * 0.16f * bu * bu;
      }
      if (yy > 0.059f) yy = 0.059f;
      pts.push_back(vec3{pos.x + lean.x * bend, yy, pos.z + lean.z * bend});
    }
    m.st = rusty ? stBoltB : stBoltA;
    m.tube(pts, shaftR, hero ? 7 : 6);

    for (int k = 0; k < nRings; ++k) {
      float f = 0.42f + float(k) * 0.14f;
      int i0 = clampf(f * float(nPts - 1), 0.f, float(nPts - 2));
      float ft = f * float(nPts - 1) - float(i0);
      vec3 pC = lerp(pts[i0], pts[i0 + 1], ft);
      vec3 tg = norm(pts[i0 + 1] - pts[i0]);
      m.st = rusty ? stRustD : stNut;
      m.cyl(pC - tg * 0.0010f, pC + tg * 0.0010f, shaftR * 1.14f, shaftR * 1.14f, 6, false);
    }

    vec3 pEnd = pts.back();
    vec3 tgEnd = norm(pEnd - pts[nPts - 2]);
    vec3 shearTilt = norm(tgEnd + vec3{rng.r(-0.22f, 0.22f), 0.f, rng.r(-0.22f, 0.22f)});
    m.st = stShear;
    m.cyl(pEnd - shearTilt * 0.0007f, pEnd + shearTilt * 0.0017f,
          shaftR * 1.01f, shaftR * 0.90f, 6, true);
  };

  struct PlateSpec {
    float cx, cz, yaw, tx, tz;
    bool altMetal, front;
  };
  const PlateSpec P[4] = {
    {-0.145f, -0.118f,  0.045f,  0.022f, -0.028f, false, false},
    {-0.140f,  0.118f, -0.050f, -0.026f, -0.024f, true,  false},
    { 0.142f, -0.116f, -0.040f,  0.028f,  0.036f, true,  true },
    { 0.147f,  0.120f,  0.052f, -0.024f,  0.038f, false, true }
  };

  for (int i = 0; i < 4; ++i) {
    const PlateSpec &ps = P[i];
    const float hx = 0.048f, hz = 0.046f;

    m.X = X0 * mTrans(vec3{ps.cx, 0.0005f, ps.cz}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, ps.yaw));
    m.st = (i & 1) ? stMortarD : stMortar;
    m.box(vec3{0.f, 0.f, 0.f}, vec3{hx + 0.007f, 0.0045f, hz + 0.007f});
    if (ps.front) {
      m.st = stMortarD;
      m.box(vec3{-0.036f, 0.0002f, (i == 2) ? -0.038f : 0.038f}, vec3{0.017f, 0.0038f, 0.012f});
    }

    m.X = X0 * mTrans(vec3{ps.cx, 0.0055f, ps.cz})
             * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, ps.yaw))
             * mQuat(qaxis(vec3{0.f, 0.f, 1.f}, ps.tz))
             * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, ps.tx));

    m.st = ps.altMetal ? stPlateB : stPlateA;
    chamferPlate(hx, hz, -0.004f, 0.004f, 0.011f, 0.0020f);

    m.st = (i == 0 || i == 3) ? stRustD : stRustW;
    m.box(vec3{0.f, 0.0044f, 0.f}, vec3{0.024f, 0.0014f, 0.022f});

    m.st = stWeld;
    m.box(vec3{ps.front ? -0.016f : 0.018f, 0.0048f, (i & 1) ? 0.012f : -0.012f},
          vec3{0.011f, 0.0022f, 0.0038f});
    if (i == 0 || i == 3) {
      m.box(vec3{0.004f, 0.0047f, (i == 0) ? -0.018f : 0.018f},
            vec3{0.0040f, 0.0020f, 0.010f});
    }

    if (i == 0) {
      tornTab(vec3{-0.018f, 0.004f, -0.008f}, vec3{0.94f, 0.f, 0.34f}, 0.028f, 0.046f, 0.026f, -0.4f, stPaintA);
      tornTab(vec3{ 0.006f, 0.004f, -0.024f}, vec3{0.82f, 0.f, -0.57f}, 0.022f, 0.032f, 0.017f,  0.5f, stPaintB);
      tornTab(vec3{ 0.022f, 0.004f,  0.006f}, vec3{0.98f, 0.f, 0.20f}, 0.019f, 0.026f, 0.016f, -0.2f, stRustW);
      boltAssy(vec3{-0.022f, 0.004f,  0.021f}, vec3{0.96f, 0.f, 0.28f}, 0.055f, 0.031f, 0.0056f, true,  false, 2);
      boltAssy(vec3{ 0.021f, 0.004f, -0.021f}, vec3{0.92f, 0.f, 0.39f}, 0.029f, 0.013f, 0.0050f, false, true,  0);
    } else if (i == 1) {
      tornTab(vec3{-0.016f, 0.004f,  0.010f}, vec3{0.95f, 0.f, -0.31f}, 0.027f, 0.042f, 0.024f,  0.4f, stPaintB);
      tornTab(vec3{ 0.016f, 0.004f,  0.020f}, vec3{0.88f, 0.f,  0.47f}, 0.021f, 0.028f, 0.015f, -0.3f, stPaintA);
      boltAssy(vec3{-0.020f, 0.004f, -0.022f}, vec3{0.97f, 0.f, 0.24f}, 0.049f, 0.028f, 0.0055f, true,  true,  1);
      boltAssy(vec3{ 0.022f, 0.004f,  0.020f}, vec3{0.94f, 0.f, -0.34f}, 0.033f, 0.015f, 0.0050f, false, false, 0);
    } else if (i == 2) {
      tornTab(vec3{-0.012f, 0.004f, -0.014f}, vec3{0.96f, 0.f, 0.28f}, 0.026f, 0.036f, 0.022f,  0.3f, stPaintA);
      tornTab(vec3{ 0.018f, 0.004f,  0.008f}, vec3{0.98f, 0.f, -0.20f}, 0.020f, 0.025f, 0.014f, -0.5f, stRustD);
      boltAssy(vec3{ 0.014f, 0.004f, -0.021f}, vec3{0.95f, 0.f, 0.31f}, 0.052f, 0.027f, 0.0055f, true,  false, 1);
      boltAssy(vec3{-0.021f, 0.004f,  0.020f}, vec3{0.98f, 0.f, 0.20f}, 0.026f, 0.011f, 0.0049f, false, true,  0);
    } else {
      tornTab(vec3{-0.015f, 0.004f,  0.012f}, vec3{0.94f, 0.f, -0.34f}, 0.028f, 0.044f, 0.025f, -0.4f, stPaintB);
      tornTab(vec3{ 0.018f, 0.004f, -0.008f}, vec3{0.97f, 0.f,  0.24f}, 0.021f, 0.029f, 0.016f,  0.3f, stPaintA);
      boltAssy(vec3{ 0.015f, 0.004f,  0.019f}, vec3{0.96f, 0.f, 0.28f}, 0.054f, 0.029f, 0.0056f, true,  true,  2);
      boltAssy(vec3{-0.021f, 0.004f, -0.021f}, vec3{0.93f, 0.f, 0.37f}, 0.031f, 0.014f, 0.0050f, false, false, 0);
    }
  }

  m.X = X0;

  auto tornSkirt = [&](vec3 a, vec3 b, float hA, float hB, vec3 nOut, const Finish &stOut) {
    vec3 n = norm(nOut);
    const float th = 0.0016f;
    vec3 p0 = a, p1 = lerp(a, b, 0.52f) + n * 0.005f, p2 = b + n * 0.009f;
    vec3 q0 = vec3{p0.x, hA, p0.z} + n * 0.003f;
    vec3 q1 = vec3{p1.x, (hA + hB) * 0.5f + 0.004f, p1.z} + n * 0.008f;
    vec3 q2 = vec3{p2.x, hB, p2.z} + n * 0.013f;
    m.st = stOut;
    oQuad(p0 + n * (th * 0.5f), p1 + n * (th * 0.5f), q1 + n * (th * 0.5f), q0 + n * (th * 0.5f), n);
    oQuad(p1 + n * (th * 0.5f), p2 + n * (th * 0.5f), q2 + n * (th * 0.5f), q1 + n * (th * 0.5f), n);
    m.st = stTabIn;
    oQuad(p0 - n * (th * 0.5f), p1 - n * (th * 0.5f), q1 - n * (th * 0.5f), q0 - n * (th * 0.5f), n * -1.f);
    oQuad(p1 - n * (th * 0.5f), p2 - n * (th * 0.5f), q2 - n * (th * 0.5f), q1 - n * (th * 0.5f), n * -1.f);
    m.st = stShear;
    oQuad(q0 + n * (th * 0.5f), q1 + n * (th * 0.5f), q1 - n * (th * 0.5f), q0 - n * (th * 0.5f), vec3{0.f, 1.f, 0.f});
    oQuad(q1 + n * (th * 0.5f), q2 + n * (th * 0.5f), q2 - n * (th * 0.5f), q1 - n * (th * 0.5f), vec3{0.f, 1.f, 0.f});
  };
  tornSkirt(vec3{-0.175f, -0.001f, -0.078f}, vec3{-0.172f, -0.001f, -0.008f}, 0.019f, 0.010f, vec3{-1.f, 0.f, 0.f}, stPaintA);
  tornSkirt(vec3{-0.104f, -0.001f, -0.154f}, vec3{-0.028f, -0.001f, -0.152f}, 0.015f, 0.009f, vec3{0.f, 0.f, -1.f}, stRustD);

  auto dirtStrip = [&](vec3 a, vec3 b, vec3 outN, float rTube, float yBase, const Finish &st) {
    std::vector<vec3> pts;
    for (int k = 0; k < 5; ++k) {
      float u = float(k) / 4.f;
      vec3 p = lerp(a, b, u);
      float wob = std::sin(u * PI) * rng.r(-0.003f, 0.006f) + rng.r(-0.003f, 0.003f);
      p = p + outN * wob;
      p.y = yBase + rng.r(-0.0012f, 0.0018f);
      pts.push_back(p);
    }
    m.st = st;
    m.tube(pts, rTube, 6);
  };
  dirtStrip(vec3{-0.194f, 0.f, -0.165f}, vec3{-0.190f, 0.f,  0.166f}, vec3{-1.f, 0.f, 0.f}, 0.016f, -0.0065f, stDirtD);
  dirtStrip(vec3{ 0.194f, 0.f, -0.164f}, vec3{ 0.197f, 0.f,  0.166f}, vec3{ 1.f, 0.f, 0.f}, 0.015f, -0.0072f, stDirtL);
  dirtStrip(vec3{-0.191f, 0.f, -0.168f}, vec3{ 0.193f, 0.f, -0.166f}, vec3{ 0.f, 0.f, -1.f}, 0.015f, -0.0068f, stDirtD);
  dirtStrip(vec3{-0.188f, 0.f,  0.168f}, vec3{ 0.195f, 0.f,  0.169f}, vec3{ 0.f, 0.f,  1.f}, 0.015f, -0.0070f, stDirtL);

  std::vector<vec3> mossPts = {
    {-0.186f, -0.0052f, -0.132f}, {-0.189f, -0.0046f, -0.088f},
    {-0.187f, -0.0050f, -0.044f}, {-0.184f, -0.0060f, -0.004f}
  };
  m.st = stMoss;
  m.tube(mossPts, 0.011f, 6);

  const vec3 spalls[6] = {
    { 0.084f, 0.0018f, -0.126f}, { 0.072f, 0.0014f,  0.132f},
    {-0.068f, 0.0015f,  0.140f}, {-0.076f, 0.0018f, -0.118f},
    { 0.172f, 0.0016f, -0.042f}, { 0.168f, 0.0015f,  0.046f}
  };
  for (int k = 0; k < 6; ++k) {
    m.X = X0 * mTrans(spalls[k]) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, rng.r(0.f, TAU)))
             * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, rng.r(-0.22f, 0.22f)));
    m.st = (k & 1) ? stSpallB : stSpallA;
    m.box(vec3{0.f, 0.f, 0.f}, vec3{rng.r(0.006f, 0.012f), rng.r(0.0038f, 0.0056f), rng.r(0.005f, 0.010f)});
  }

  const vec3 flakes[6] = {
    { 0.024f, 0.0010f,  0.042f}, {-0.038f, 0.0009f, -0.036f},
    { 0.056f, 0.0011f, -0.018f}, {-0.014f, 0.0009f,  0.092f},
    { 0.012f, 0.0010f, -0.088f}, { 0.112f, 0.0012f,  0.014f}
  };
  for (int k = 0; k < 6; ++k) {
    m.X = X0 * mTrans(flakes[k]) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, rng.r(0.f, TAU)))
             * mQuat(qaxis(vec3{0.f, 0.f, 1.f}, rng.r(-0.06f, 0.06f)));
    m.st = (k & 1) ? stPaintB : stPaintA;
    float fw = rng.r(0.007f, 0.014f), fd = rng.r(0.005f, 0.010f);
    dsQuad(vec3{-fw, 0.f, -fd}, vec3{fw, 0.f, -fd * 0.7f}, vec3{fw * 0.6f, 0.f, fd}, vec3{-fw * 0.8f, 0.f, fd * 0.8f});
  }

  m.X = X0 * mTrans(vec3{0.080f, 0.0046f, 0.068f}) * mQuat(qaxis(vec3{0.f, 1.f, 0.f}, 0.85f));
  m.st = stNut;
  m.cyl(vec3{-0.0040f, 0.f, 0.f}, vec3{0.0040f, 0.f, 0.f}, 0.0080f, 0.0080f, 6, true);

  m.X = X0 * mTrans(vec3{0.072f, 0.0012f, -0.072f}) * mQuat(qaxis(vec3{1.f, 0.f, 0.f}, 0.09f));
  m.st = stWash;
  m.cyl(vec3{0.f, -0.0014f, 0.f}, vec3{0.f, 0.0014f, 0.f}, 0.0105f, 0.0105f, 7, true);

  m.X = X0;
}
