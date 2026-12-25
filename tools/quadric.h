struct QuadricMesh {
    static constexpr double kCosCrease = 0.8191520442889918; // cos(35 deg)
    static constexpr double kWeightBoundary = 100.0;
    static constexpr double kWeightMaterial = 80.0;
    static constexpr double kWeightCrease = 40.0;

    struct SymQ {
        double a2, ab, ac, ad;
        double b2, bc, bd;
        double c2, cd;
        double d2;

        static SymQ zero() {
            return {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        }

        static SymQ fromPlane(double a, double b, double c, double d, double w) {
            return {
                w * a * a, w * a * b, w * a * c, w * a * d,
                w * b * b, w * b * c, w * b * d,
                w * c * c, w * c * d,
                w * d * d
            };
        }

        void add(const SymQ &o) {
            a2 += o.a2; ab += o.ab; ac += o.ac; ad += o.ad;
            b2 += o.b2; bc += o.bc; bd += o.bd;
            c2 += o.c2; cd += o.cd;
            d2 += o.d2;
        }

        static SymQ sum(const SymQ &x, const SymQ &y) {
            SymQ r = x;
            r.add(y);
            return r;
        }

        double eval(double x, double y, double z) const {
            return a2 * x * x + 2.0 * ab * x * y + 2.0 * ac * x * z + 2.0 * ad * x
                 + b2 * y * y + 2.0 * bc * y * z + 2.0 * bd * y
                 + c2 * z * z + 2.0 * cd * z
                 + d2;
        }
    };

    struct SortVert {
        double x, y, z;
        uint32_t idx;
    };

    struct HalfEdge {
        uint32_t a, b, tri;
    };

    struct AdjPair {
        uint32_t other;
        uint32_t corner;
    };

    struct UF {
        static uint32_t find(std::vector<uint32_t> &p, uint32_t x) {
            while (p[x] != x) {
                p[x] = p[p[x]];
                x = p[x];
            }
            return x;
        }

        static void unite(std::vector<uint32_t> &p, std::vector<uint8_t> &r, uint32_t a, uint32_t b) {
            a = find(p, a);
            b = find(p, b);
            if (a == b) return;
            if (r[a] < r[b]) std::swap(a, b);
            p[b] = a;
            if (r[a] == r[b]) ++r[a];
        }
    };

    static double cleanZero(double v) {
        return v == 0.0 ? 0.0 : v;
    }

    static bool solveOptimal(const SymQ &q,
                             double x0, double y0, double z0,
                             double x1, double y1, double z1,
                             double &ox, double &oy, double &oz,
                             double &bestErr) {
        ox = x0; oy = y0; oz = z0;
        bestErr = q.eval(x0, y0, z0);

        double e1 = q.eval(x1, y1, z1);
        if (e1 < bestErr) {
            bestErr = e1; ox = x1; oy = y1; oz = z1;
        }

        double mx = 0.5 * (x0 + x1);
        double my = 0.5 * (y0 + y1);
        double mz = 0.5 * (z0 + z1);
        double em = q.eval(mx, my, mz);
        if (em < bestErr) {
            bestErr = em; ox = mx; oy = my; oz = mz;
        }

        double dx = x1 - x0, dy = y1 - y0, dz = z1 - z0;
        double edgeLenSq = dx * dx + dy * dy + dz * dz;

        // Closed-form minimum along the edge handles rank-2 creases cleanly.
        double q2 = q.a2 * dx * dx + 2.0 * q.ab * dx * dy + 2.0 * q.ac * dx * dz
                  + q.b2 * dy * dy + 2.0 * q.bc * dy * dz
                  + q.c2 * dz * dz;
        if (q2 > 1e-24) {
            double q1 = 2.0 * (q.a2 * x0 * dx + q.ab * (x0 * dy + y0 * dx) + q.ac * (x0 * dz + z0 * dx) + q.ad * dx
                             + q.b2 * y0 * dy + q.bc * (y0 * dz + z0 * dy) + q.bd * dy
                             + q.c2 * z0 * dz + q.cd * dz);
            double t = -q1 / (2.0 * q2);
            if (t > 0.0 && t < 1.0) {
                double sx = x0 + t * dx;
                double sy = y0 + t * dy;
                double sz = z0 + t * dz;
                double es = q.eval(sx, sy, sz);
                if (es < bestErr) {
                    bestErr = es; ox = sx; oy = sy; oz = sz;
                }
            }
        }

        double trace = q.a2 + q.b2 + q.c2;
        if (trace <= 1e-30 || edgeLenSq <= 1e-30) {
            if (bestErr < 0.0) bestErr = 0.0;
            return true;
        }

        double c00 = q.b2 * q.c2 - q.bc * q.bc;
        double c01 = q.ac * q.bc - q.ab * q.c2;
        double c02 = q.ab * q.bc - q.ac * q.b2;
        double det = q.a2 * c00 + q.ab * c01 + q.ac * c02;

        // Low det/trace^3 threshold preserves curved patches on high-poly spheres in double precision.
        if (std::abs(det) > 1e-10 * trace * trace * trace) {
            double c11 = q.a2 * q.c2 - q.ac * q.ac;
            double c12 = q.ab * q.ac - q.a2 * q.bc;
            double c22 = q.a2 * q.b2 - q.ab * q.ab;
            double invDet = -1.0 / det;
            double px = (c00 * q.ad + c01 * q.bd + c02 * q.cd) * invDet;
            double py = (c01 * q.ad + c11 * q.bd + c12 * q.cd) * invDet;
            double pz = (c02 * q.ad + c12 * q.bd + c22 * q.cd) * invDet;
            if (std::isfinite(px) && std::isfinite(py) && std::isfinite(pz)) {
                double rx = px - mx, ry = py - my, rz = pz - mz;
                if (rx * rx + ry * ry + rz * rz <= 4.0 * edgeLenSq) {
                    double ep = q.eval(px, py, pz);
                    if (ep < bestErr) {
                        bestErr = ep; ox = px; oy = py; oz = pz;
                    }
                }
            }
        }

        if (bestErr < 0.0) bestErr = 0.0;
        return true;
    }

    static bool simplify(std::vector<float> &pos,
                         std::vector<float> &nor,
                         std::vector<uint32_t> &tri,
                         std::vector<uint8_t> &mat,
                         size_t wantTris,
                         float maxErrM) {
        size_t origV = pos.size() / 3;
        size_t origT = tri.size() / 3;
        if (origV == 0 || origT == 0 || origT <= wantTris) return true;
        if (maxErrM < 0.0f || !(maxErrM == maxErrM)) return true;

        bool hasMat = (mat.size() == origT);

        // Stage 1: weld coincident positions (including split hard-edge normals).
        std::vector<SortVert> sv(origV);
        double minX = 1e300, minY = 1e300, minZ = 1e300;
        double maxX = -1e300, maxY = -1e300, maxZ = -1e300;
        size_t finiteCount = 0;
        for (size_t i = 0; i < origV; ++i) {
            double x = cleanZero((double)pos[3 * i + 0]);
            double y = cleanZero((double)pos[3 * i + 1]);
            double z = cleanZero((double)pos[3 * i + 2]);
            sv[i] = {x, y, z, (uint32_t)i};
            if (std::isfinite(x) && std::isfinite(y) && std::isfinite(z)) {
                if (x < minX) minX = x;
                if (y < minY) minY = y;
                if (z < minZ) minZ = z;
                if (x > maxX) maxX = x;
                if (y > maxY) maxY = y;
                if (z > maxZ) maxZ = z;
                ++finiteCount;
            }
        }
        if (finiteCount < 3) return true;

        double bdx = maxX - minX, bdy = maxY - minY, bdz = maxZ - minZ;
        double diag = std::sqrt(bdx * bdx + bdy * bdy + bdz * bdz);
        if (diag <= 0.0 || !std::isfinite(diag)) return true;

        std::sort(sv.begin(), sv.end(), [](const SortVert &a, const SortVert &b) {
            if (a.x != b.x) return a.x < b.x;
            if (a.y != b.y) return a.y < b.y;
            if (a.z != b.z) return a.z < b.z;
            return a.idx < b.idx;
        });

        std::vector<uint32_t> exactId(origV, 0);
        std::vector<uint32_t> repOrig;
        repOrig.reserve(origV);
        for (size_t i = 0; i < origV; ++i) {
            if (repOrig.empty()
                || sv[i].x != sv[i - 1].x
                || sv[i].y != sv[i - 1].y
                || sv[i].z != sv[i - 1].z) {
                repOrig.push_back(sv[i].idx);
            }
            exactId[sv[i].idx] = (uint32_t)(repOrig.size() - 1);
        }

        // Tolerance sweep catches near-coincident seams without O(V^2) on planar meshes.
        uint32_t rCount = (uint32_t)repOrig.size();
        std::vector<uint32_t> repParent(rCount);
        std::vector<uint8_t> repRank(rCount, 0);
        for (uint32_t i = 0; i < rCount; ++i) repParent[i] = i;
        double eps = 1e-6 * diag;
        double eps2 = eps * eps;
        for (uint32_t i = 0; i < rCount; ++i) {
            uint32_t oi = repOrig[i];
            double xi = (double)pos[3 * oi + 0];
            double yi = (double)pos[3 * oi + 1];
            double zi = (double)pos[3 * oi + 2];
            if (!std::isfinite(xi) || !std::isfinite(yi) || !std::isfinite(zi)) continue;
            uint32_t lim = std::min(rCount, i + 32u);
            for (uint32_t j = i + 1; j < lim; ++j) {
                uint32_t oj = repOrig[j];
                double xj = (double)pos[3 * oj + 0];
                double dx = xj - xi;
                if (dx > eps) break;
                double dy = (double)pos[3 * oj + 1] - yi;
                if (std::abs(dy) > eps) continue;
                double dz = (double)pos[3 * oj + 2] - zi;
                if (std::abs(dz) > eps) continue;
                if (dx * dx + dy * dy + dz * dz <= eps2) {
                    UF::unite(repParent, repRank, i, j);
                }
            }
        }

        std::vector<uint32_t> repDense(rCount, 0xFFFFFFFFu);
        std::vector<double> vx, vy, vz;
        vx.reserve(rCount); vy.reserve(rCount); vz.reserve(rCount);
        for (uint32_t i = 0; i < rCount; ++i) {
            uint32_t rt = UF::find(repParent, i);
            if (repDense[rt] == 0xFFFFFFFFu) {
                uint32_t oi = repOrig[rt];
                repDense[rt] = (uint32_t)vx.size();
                vx.push_back(cleanZero((double)pos[3 * oi + 0]));
                vy.push_back(cleanZero((double)pos[3 * oi + 1]));
                vz.push_back(cleanZero((double)pos[3 * oi + 2]));
            }
            repDense[i] = repDense[rt];
        }

        std::vector<uint32_t> weld(origV);
        for (size_t i = 0; i < origV; ++i) weld[i] = repDense[exactId[i]];
        uint32_t wV = (uint32_t)vx.size();

        // Stage 2: compact valid non-degenerate triangles and build corner lists.
        std::vector<uint32_t> triV;
        std::vector<uint8_t> triMat;
        std::vector<double> fnx, fny, fnz;
        triV.reserve(origT * 3);
        triMat.reserve(origT);
        fnx.reserve(origT); fny.reserve(origT); fnz.reserve(origT);

        std::vector<SymQ> qCost(wV, SymQ::zero());
        std::vector<SymQ> qGeom(wV, SymQ::zero());
        std::vector<double> qArea(wV, 0.0);

        for (size_t t = 0; t < origT; ++t) {
            uint32_t ia = tri[3 * t + 0], ib = tri[3 * t + 1], ic = tri[3 * t + 2];
            if (ia >= origV || ib >= origV || ic >= origV) continue;
            uint32_t a = weld[ia], b = weld[ib], c = weld[ic];
            if (a == b || b == c || c == a) continue;
            if (!std::isfinite(vx[a]) || !std::isfinite(vy[a]) || !std::isfinite(vz[a])
                || !std::isfinite(vx[b]) || !std::isfinite(vy[b]) || !std::isfinite(vz[b])
                || !std::isfinite(vx[c]) || !std::isfinite(vy[c]) || !std::isfinite(vz[c])) {
                continue;
            }
            double e1x = vx[b] - vx[a], e1y = vy[b] - vy[a], e1z = vz[b] - vz[a];
            double e2x = vx[c] - vx[a], e2y = vy[c] - vy[a], e2z = vz[c] - vz[a];
            double e3x = vx[c] - vx[b], e3y = vy[c] - vy[b], e3z = vz[c] - vz[b];
            double l1 = e1x * e1x + e1y * e1y + e1z * e1z;
            double l2 = e2x * e2x + e2y * e2y + e2z * e2z;
            double l3 = e3x * e3x + e3y * e3y + e3z * e3z;
            double maxE2 = std::max(l1, std::max(l2, l3));
            double cx = e1y * e2z - e1z * e2y;
            double cy = e1z * e2x - e1x * e2z;
            double cz = e1x * e2y - e1y * e2x;
            double area2Sq = cx * cx + cy * cy + cz * cz;
            if (maxE2 <= 1e-24 || area2Sq <= 1e-20 * maxE2 * maxE2) continue;

            double area2 = std::sqrt(area2Sq);
            double invA2 = 1.0 / area2;
            double nx = cx * invA2, ny = cy * invA2, nz = cz * invA2;
            double area = 0.5 * area2;
            double d = -(nx * vx[a] + ny * vy[a] + nz * vz[a]);
            SymQ kp = SymQ::fromPlane(nx, ny, nz, d, area);

            qCost[a].add(kp); qCost[b].add(kp); qCost[c].add(kp);
            qGeom[a].add(kp); qGeom[b].add(kp); qGeom[c].add(kp);
            qArea[a] += area; qArea[b] += area; qArea[c] += area;

            triV.push_back(a);
            triV.push_back(b);
            triV.push_back(c);
            triMat.push_back(hasMat ? mat[t] : (uint8_t)0);
            fnx.push_back(nx); fny.push_back(ny); fnz.push_back(nz);
        }

        uint32_t T = (uint32_t)triMat.size();
        if (T == 0) {
            pos.clear(); nor.clear(); tri.clear(); mat.clear();
            return true;
        }
        if (T <= wantTris) {
            // Recompute output only when simplification ran; keep input if already under target.
            return true;
        }

        std::vector<uint8_t> triAlive(T, 1);
        std::vector<uint8_t> vAlive(wV, 1);
        std::vector<int32_t> vTriHead(wV, -1);
        std::vector<int32_t> cNext(3 * T, -1);
        std::vector<int32_t> cPrev(3 * T, -1);

        auto cornerAdd = [&](int32_t s, uint32_t v) {
            int32_t h = vTriHead[v];
            cNext[s] = h;
            cPrev[s] = -1;
            if (h >= 0) cPrev[h] = s;
            vTriHead[v] = s;
        };
        auto cornerRemove = [&](int32_t s, uint32_t v) {
            int32_t p = cPrev[s];
            int32_t n = cNext[s];
            if (p >= 0) cNext[p] = n; else vTriHead[v] = n;
            if (n >= 0) cPrev[n] = p;
            cNext[s] = -1;
            cPrev[s] = -1;
        };

        for (uint32_t t = 0; t < T; ++t) {
            cornerAdd((int32_t)(3 * t + 0), triV[3 * t + 0]);
            cornerAdd((int32_t)(3 * t + 1), triV[3 * t + 1]);
            cornerAdd((int32_t)(3 * t + 2), triV[3 * t + 2]);
        }

        // Stage 3: extract unique undirected edges and apply feature penalty quadrics.
        std::vector<HalfEdge> he(3 * T);
        for (uint32_t t = 0; t < T; ++t) {
            uint32_t a = triV[3 * t + 0], b = triV[3 * t + 1], c = triV[3 * t + 2];
            he[3 * t + 0] = {a < b ? a : b, a < b ? b : a, t};
            he[3 * t + 1] = {b < c ? b : c, b < c ? c : b, t};
            he[3 * t + 2] = {c < a ? c : a, c < a ? a : c, t};
        }
        std::sort(he.begin(), he.end(), [](const HalfEdge &x, const HalfEdge &y) {
            if (x.a != y.a) return x.a < y.a;
            return x.b < y.b;
        });

        auto addPerpPlane = [&](uint32_t t, uint32_t va, uint32_t vb,
                                double ex, double ey, double ez, double weight) {
            double px = fny[t] * ez - fnz[t] * ey;
            double py = fnz[t] * ex - fnx[t] * ez;
            double pz = fnx[t] * ey - fny[t] * ex;
            double pl = std::sqrt(px * px + py * py + pz * pz);
            if (pl <= 1e-12) return;
            px /= pl; py /= pl; pz /= pl;
            double d = -(px * vx[va] + py * vy[va] + pz * vz[va]);
            SymQ qp = SymQ::fromPlane(px, py, pz, d, weight);
            qCost[va].add(qp);
            qCost[vb].add(qp);
        };

        std::vector<uint32_t> eA, eB;
        std::vector<int32_t> eTriCount;
        eA.reserve(3 * T);
        eB.reserve(3 * T);
        eTriCount.reserve(3 * T);

        std::vector<int32_t> vBndEdges(wV, 0);
        for (size_t i = 0; i < he.size();) {
            size_t j = i + 1;
            while (j < he.size() && he[j].a == he[i].a && he[j].b == he[i].b) ++j;
            uint32_t a = he[i].a, b = he[i].b;
            int32_t cnt = (int32_t)(j - i);

            eA.push_back(a);
            eB.push_back(b);
            eTriCount.push_back(cnt);
            if (cnt == 1) {
                ++vBndEdges[a];
                ++vBndEdges[b];
            }

            double dx = vx[b] - vx[a], dy = vy[b] - vy[a], dz = vz[b] - vz[a];
            double len2 = dx * dx + dy * dy + dz * dz;
            if (len2 > 1e-30) {
                double invL = 1.0 / std::sqrt(len2);
                double ex = dx * invL, ey = dy * invL, ez = dz * invL;
                if (cnt == 1) {
                    addPerpPlane(he[i].tri, a, b, ex, ey, ez, kWeightBoundary * len2);
                } else if (cnt == 2) {
                    uint32_t t0 = he[i].tri, t1 = he[i + 1].tri;
                    bool diffMat = (triMat[t0] != triMat[t1]);
                    double dotN = fnx[t0] * fnx[t1] + fny[t0] * fny[t1] + fnz[t0] * fnz[t1];
                    bool crease = (dotN < kCosCrease);
                    if (diffMat || crease) {
                        double w = (diffMat ? kWeightMaterial : 0.0) + (crease ? kWeightCrease : 0.0);
                        addPerpPlane(t0, a, b, ex, ey, ez, 0.5 * w * len2);
                        addPerpPlane(t1, a, b, ex, ey, ez, 0.5 * w * len2);
                    }
                } else {
                    addPerpPlane(he[i].tri, a, b, ex, ey, ez, kWeightBoundary * len2);
                }
            }
            i = j;
        }

        uint32_t E = (uint32_t)eA.size();
        std::vector<uint8_t> eAlive(E, 1);
        std::vector<int32_t> vEdgeHead(wV, -1);
        std::vector<int32_t> eeNext(2 * E, -1);
        std::vector<int32_t> eePrev(2 * E, -1);

        auto edgeEndAdd = [&](int32_t h, uint32_t v) {
            int32_t head = vEdgeHead[v];
            eeNext[h] = head;
            eePrev[h] = -1;
            if (head >= 0) eePrev[head] = h;
            vEdgeHead[v] = h;
        };
        auto edgeEndRemove = [&](int32_t h, uint32_t v) {
            int32_t p = eePrev[h];
            int32_t n = eeNext[h];
            if (p >= 0) eeNext[p] = n; else vEdgeHead[v] = n;
            if (n >= 0) eePrev[n] = p;
            eeNext[h] = -1;
            eePrev[h] = -1;
        };

        for (uint32_t e = 0; e < E; ++e) {
            edgeEndAdd((int32_t)(2 * e + 0), eA[e]);
            edgeEndAdd((int32_t)(2 * e + 1), eB[e]);
        }

        // Release temporary build buffers before allocating heap arrays.
        {
            std::vector<SortVert>().swap(sv);
            std::vector<HalfEdge>().swap(he);
            std::vector<double>().swap(fnx);
            std::vector<double>().swap(fny);
            std::vector<double>().swap(fnz);
        }

        std::vector<double> eOptX(E), eOptY(E), eOptZ(E);
        std::vector<double> eCost(E, 0.0);
        std::vector<double> eGeomErrSq(E, 0.0);
        std::vector<int32_t> eHeapPos(E, -1);
        std::vector<int32_t> heap;
        heap.reserve(E);

        auto heapSwap = [&](int32_t i, int32_t j) {
            int32_t ei = heap[i], ej = heap[j];
            heap[i] = ej;
            heap[j] = ei;
            eHeapPos[ej] = i;
            eHeapPos[ei] = j;
        };
        auto heapSiftUp = [&](int32_t i) {
            while (i > 0) {
                int32_t p = (i - 1) >> 1;
                if (eCost[heap[i]] < eCost[heap[p]]) {
                    heapSwap(i, p);
                    i = p;
                } else {
                    break;
                }
            }
        };
        auto heapSiftDown = [&](int32_t i) {
            int32_t n = (int32_t)heap.size();
            for (;;) {
                int32_t l = (i << 1) + 1;
                int32_t r = l + 1;
                int32_t best = i;
                if (l < n && eCost[heap[l]] < eCost[heap[best]]) best = l;
                if (r < n && eCost[heap[r]] < eCost[heap[best]]) best = r;
                if (best != i) {
                    heapSwap(i, best);
                    i = best;
                } else {
                    break;
                }
            }
        };
        auto heapRemove = [&](uint32_t e) {
            int32_t posIdx = eHeapPos[e];
            if (posIdx < 0) return;
            int32_t last = (int32_t)heap.size() - 1;
            eHeapPos[e] = -1;
            if (posIdx != last) {
                int32_t moved = heap[last];
                heap[posIdx] = moved;
                eHeapPos[moved] = posIdx;
                heap.pop_back();
                heapSiftUp(posIdx);
                heapSiftDown(eHeapPos[moved]);
            } else {
                heap.pop_back();
            }
        };
        auto heapUpdate = [&](uint32_t e) {
            int32_t posIdx = eHeapPos[e];
            if (posIdx < 0) {
                int32_t idx = (int32_t)heap.size();
                heap.push_back((int32_t)e);
                eHeapPos[e] = idx;
                heapSiftUp(idx);
            } else {
                heapSiftUp(posIdx);
                heapSiftDown(eHeapPos[e]);
            }
        };
        auto heapPop = [&]() -> uint32_t {
            uint32_t top = (uint32_t)heap[0];
            heapRemove(top);
            return top;
        };

        auto edgeSetTriCount = [&](uint32_t e, int32_t newCnt) {
            bool oldBnd = (eAlive[e] && eTriCount[e] == 1);
            eTriCount[e] = newCnt;
            bool newBnd = (eAlive[e] && eTriCount[e] == 1);
            if (oldBnd != newBnd) {
                int32_t delta = newBnd ? 1 : -1;
                vBndEdges[eA[e]] += delta;
                vBndEdges[eB[e]] += delta;
            }
        };
        auto removeEdge = [&](uint32_t e) {
            if (!eAlive[e]) return;
            edgeSetTriCount(e, 0);
            eAlive[e] = 0;
            heapRemove(e);
            edgeEndRemove((int32_t)(2 * e + 0), eA[e]);
            edgeEndRemove((int32_t)(2 * e + 1), eB[e]);
        };

        // For maxErrM == 0, allow float-precision coplanar collapses only.
        double allowedErrSq = (maxErrM == 0.0f)
            ? (1e-12 * diag * diag)
            : ((double)maxErrM * (double)maxErrM);

        auto evalEdge = [&](uint32_t e) {
            uint32_t a = eA[e], b = eB[e];
            SymQ qc = SymQ::sum(qCost[a], qCost[b]);
            double ox, oy, oz, cost;
            solveOptimal(qc, vx[a], vy[a], vz[a], vx[b], vy[b], vz[b], ox, oy, oz, cost);
            eOptX[e] = ox; eOptY[e] = oy; eOptZ[e] = oz;
            eCost[e] = cost;

            SymQ qg = SymQ::sum(qGeom[a], qGeom[b]);
            double ga = qArea[a] + qArea[b];
            double gErr = qg.eval(ox, oy, oz);
            if (gErr < 0.0) gErr = 0.0;
            eGeomErrSq[e] = gErr / (ga > 1e-30 ? ga : 1e-30);
        };

        for (uint32_t e = 0; e < E; ++e) {
            evalEdge(e);
            if (eGeomErrSq[e] <= allowedErrSq) {
                eHeapPos[e] = (int32_t)heap.size();
                heap.push_back((int32_t)e);
            }
        }
        for (int32_t i = ((int32_t)heap.size() >> 1) - 1; i >= 0; --i) {
            heapSiftDown(i);
        }

        // Stamp arrays keep neighbor lookups O(degree) with zero allocations in the loop.
        std::vector<uint32_t> vStamp0(wV, 0), vEdge0(wV, 0);
        std::vector<uint32_t> vStamp1(wV, 0), vEdge1(wV, 0);
        uint32_t stamp0 = 0, stamp1 = 0;

        auto nextStamp0 = [&]() -> uint32_t {
            if (++stamp0 == 0) {
                std::fill(vStamp0.begin(), vStamp0.end(), 0u);
                stamp0 = 1;
            }
            return stamp0;
        };
        auto nextStamp1 = [&]() -> uint32_t {
            if (++stamp1 == 0) {
                std::fill(vStamp1.begin(), vStamp1.end(), 0u);
                stamp1 = 1;
            }
            return stamp1;
        };

        auto checkTriFlip = [&](uint32_t t, uint32_t skipA, uint32_t skipB,
                                uint32_t movingV, double ox, double oy, double oz) -> bool {
            uint32_t a = triV[3 * t + 0], b = triV[3 * t + 1], c = triV[3 * t + 2];
            bool hasA = (a == skipA || b == skipA || c == skipA);
            bool hasB = (a == skipB || b == skipB || c == skipB);
            if (hasA && hasB) return true;

            double ax = vx[a], ay = vy[a], az = vz[a];
            double bx = vx[b], by = vy[b], bz = vz[b];
            double cx = vx[c], cy = vy[c], cz = vz[c];

            double oe1x = bx - ax, oe1y = by - ay, oe1z = bz - az;
            double oe2x = cx - ax, oe2y = cy - ay, oe2z = cz - az;
            double ocx = oe1y * oe2z - oe1z * oe2y;
            double ocy = oe1z * oe2x - oe1x * oe2z;
            double ocz = oe1x * oe2y - oe1y * oe2x;
            double oldLen2 = ocx * ocx + ocy * ocy + ocz * ocz;

            if (a == movingV) { ax = ox; ay = oy; az = oz; }
            else if (b == movingV) { bx = ox; by = oy; bz = oz; }
            else if (c == movingV) { cx = ox; cy = cy; cz = oz; }

            double ne1x = bx - ax, ne1y = by - ay, ne1z = bz - az;
            double ne2x = cx - ax, ne2y = cy - ay, ne2z = cz - az;
            double ne3x = cx - bx, ne3y = cy - by, ne3z = cz - bz;
            double l1 = ne1x * ne1x + ne1y * ne1y + ne1z * ne1z;
            double l2 = ne2x * ne2x + ne2y * ne2y + ne2z * ne2z;
            double l3 = ne3x * ne3x + ne3y * ne3y + ne3z * ne3z;
            double maxE2 = std::max(l1, std::max(l2, l3));

            double ncx = ne1y * ne2z - ne1z * ne2y;
            double ncy = ne1z * ne2x - ne1x * ne2z;
            double ncz = ne1x * ne2y - ne1y * ne2x;
            double newLen2 = ncx * ncx + ncy * ncy + ncz * ncz;
            if (maxE2 <= 1e-24 || newLen2 <= 1e-10 * maxE2 * maxE2) return false;

            double dotCr = ocx * ncx + ocy * ncy + ocz * ncz;
            // Reject normal inversions and twists above ~78 degrees.
            if (dotCr <= 0.0 || dotCr * dotCr < 0.04 * oldLen2 * newLen2) return false;
            return true;
        };

        // Stage 4: indexed min-heap edge collapse loop (zero allocations).
        size_t activeTris = T;
        while (activeTris > wantTris && !heap.empty()) {
            uint32_t e = heapPop();
            if (!eAlive[e]) continue;
            if (eGeomErrSq[e] > allowedErrSq) continue;

            uint32_t v0 = eA[e], v1 = eB[e];
            if (!vAlive[v0] || !vAlive[v1] || v0 == v1) continue;

            int32_t k = eTriCount[e];
            if (k != 1 && k != 2) continue;
            if (activeTris <= (size_t)k) continue;

            // Avoid pinching two separate boundaries together across an interior edge.
            if (vBndEdges[v0] > 0 && vBndEdges[v1] > 0 && k != 1) continue;

            uint32_t s0 = nextStamp0();
            for (int32_t h = vEdgeHead[v0]; h >= 0; h = eeNext[h]) {
                uint32_t eh = (uint32_t)(h >> 1);
                uint32_t u = (eA[eh] == v0) ? eB[eh] : eA[eh];
                vStamp0[u] = s0;
                vEdge0[u] = eh;
            }

            uint32_t s1 = nextStamp1();
            int32_t commonVerts = 0;
            for (int32_t h = vEdgeHead[v1]; h >= 0; h = eeNext[h]) {
                uint32_t eh = (uint32_t)(h >> 1);
                uint32_t u = (eA[eh] == v1) ? eB[eh] : eA[eh];
                vStamp1[u] = s1;
                vEdge1[u] = eh;
                if (vStamp0[u] == s0) ++commonVerts;
            }

            // Link condition keeps the mesh manifold after merging v1 into v0.
            if (commonVerts != k) continue;

            uint32_t opp0 = 0xFFFFFFFFu, opp1 = 0xFFFFFFFFu;
            int32_t foundShared = 0;
            for (int32_t s = vTriHead[v1]; s >= 0; s = cNext[s]) {
                uint32_t t = (uint32_t)s / 3u;
                uint32_t a = triV[3 * t + 0], b = triV[3 * t + 1], c = triV[3 * t + 2];
                if (a == v0 || b == v0 || c == v0) {
                    uint32_t w = (a != v0 && a != v1) ? a : ((b != v0 && b != v1) ? b : c);
                    if (foundShared == 0) opp0 = w;
                    else if (foundShared == 1) opp1 = w;
                    ++foundShared;
                }
            }
            if (foundShared != k) continue;

            // Reject tetrahedron collapse into two opposite duplicate faces.
            if (k == 2) {
                if (opp0 == opp1) continue;
                bool hasV0Opp = false, hasV1Opp = false;
                for (int32_t s = vTriHead[v0]; s >= 0; s = cNext[s]) {
                    uint32_t t = (uint32_t)s / 3u;
                    uint32_t a = triV[3 * t + 0], b = triV[3 * t + 1], c = triV[3 * t + 2];
                    bool h0 = (a == opp0 || b == opp0 || c == opp0);
                    bool h1 = (a == opp1 || b == opp1 || c == opp1);
                    if (h0 && h1) { hasV0Opp = true; break; }
                }
                if (hasV0Opp) {
                    for (int32_t s = vTriHead[v1]; s >= 0; s = cNext[s]) {
                        uint32_t t = (uint32_t)s / 3u;
                        uint32_t a = triV[3 * t + 0], b = triV[3 * t + 1], c = triV[3 * t + 2];
                        bool h0 = (a == opp0 || b == opp0 || c == opp0);
                        bool h1 = (a == opp1 || b == opp1 || c == opp1);
                        if (h0 && h1) { hasV1Opp = true; break; }
                    }
                    if (hasV1Opp) continue;
                }
            }

            double ox = eOptX[e], oy = eOptY[e], oz = eOptZ[e];
            bool ok = true;
            for (int32_t s = vTriHead[v0]; s >= 0; s = cNext[s]) {
                if (!checkTriFlip((uint32_t)s / 3u, v0, v1, v0, ox, oy, oz)) {
                    ok = false;
                    break;
                }
            }
            if (!ok) continue;
            for (int32_t s = vTriHead[v1]; s >= 0; s = cNext[s]) {
                if (!checkTriFlip((uint32_t)s / 3u, v0, v1, v1, ox, oy, oz)) {
                    ok = false;
                    break;
                }
            }
            if (!ok) continue;

            // Commit collapse: merge v1 into v0.
            vx[v0] = ox; vy[v0] = oy; vz[v0] = oz;
            qCost[v0].add(qCost[v1]);
            qGeom[v0].add(qGeom[v1]);
            qArea[v0] += qArea[v1];
            vAlive[v1] = 0;

            for (int32_t s = vTriHead[v1]; s >= 0;) {
                int32_t nextS = cNext[s];
                uint32_t t = (uint32_t)s / 3u;
                uint32_t a = triV[3 * t + 0], b = triV[3 * t + 1], c = triV[3 * t + 2];
                if (a == v0 || b == v0 || c == v0) {
                    uint32_t w = (a != v0 && a != v1) ? a : ((b != v0 && b != v1) ? b : c);
                    cornerRemove((int32_t)(3 * t + 0), a);
                    cornerRemove((int32_t)(3 * t + 1), b);
                    cornerRemove((int32_t)(3 * t + 2), c);
                    triAlive[t] = 0;
                    --activeTris;
                    uint32_t e0w = vEdge0[w];
                    uint32_t e1w = vEdge1[w];
                    edgeSetTriCount(e0w, eTriCount[e0w] - 1);
                    edgeSetTriCount(e1w, eTriCount[e1w] - 1);
                } else {
                    cornerRemove(s, v1);
                    triV[s] = v0;
                    cornerAdd(s, v0);
                }
                s = nextS;
            }

            removeEdge(e);

            for (int32_t h = vEdgeHead[v1]; h >= 0;) {
                int32_t nextH = eeNext[h];
                uint32_t e1 = (uint32_t)(h >> 1);
                uint32_t u = (eA[e1] == v1) ? eB[e1] : eA[e1];
                if (vStamp0[u] == s0) {
                    uint32_t e0 = vEdge0[u];
                    int32_t newCnt = eTriCount[e0] + eTriCount[e1];
                    edgeSetTriCount(e0, newCnt);
                    removeEdge(e1);
                    if (newCnt == 0) removeEdge(e0);
                } else if (eTriCount[e1] == 0) {
                    removeEdge(e1);
                } else {
                    if (eTriCount[e1] == 1) {
                        --vBndEdges[v1];
                        ++vBndEdges[v0];
                    }
                    edgeEndRemove(h, v1);
                    if (eA[e1] == v1) eA[e1] = v0;
                    else eB[e1] = v0;
                    edgeEndAdd(h, v0);
                }
                h = nextH;
            }

            for (int32_t h = vEdgeHead[v0]; h >= 0; h = eeNext[h]) {
                uint32_t ev = (uint32_t)(h >> 1);
                evalEdge(ev);
                if (eGeomErrSq[ev] <= allowedErrSq) {
                    heapUpdate(ev);
                } else {
                    heapRemove(ev);
                }
            }
        }

        // Stage 5: compact surviving triangles and rebuild angle-weighted split normals.
        std::vector<uint32_t> outTriV;
        std::vector<uint8_t> outMat;
        std::vector<double> ofx, ofy, ofz;
        outTriV.reserve(activeTris * 3);
        outMat.reserve(activeTris);
        ofx.reserve(activeTris); ofy.reserve(activeTris); ofz.reserve(activeTris);

        std::vector<uint32_t> vCount(wV, 0);
        for (uint32_t t = 0; t < T; ++t) {
            if (!triAlive[t]) continue;
            uint32_t a = triV[3 * t + 0], b = triV[3 * t + 1], c = triV[3 * t + 2];
            double e1x = vx[b] - vx[a], e1y = vy[b] - vy[a], e1z = vz[b] - vz[a];
            double e2x = vx[c] - vx[a], e2y = vy[c] - vy[a], e2z = vz[c] - vz[a];
            double cx = e1y * e2z - e1z * e2y;
            double cy = e1z * e2x - e1x * e2z;
            double cz = e1x * e2y - e1y * e2x;
            double len = std::sqrt(cx * cx + cy * cy + cz * cz);
            if (len <= 1e-18) continue;
            double invL = 1.0 / len;
            outTriV.push_back(a); outTriV.push_back(b); outTriV.push_back(c);
            outMat.push_back(triMat[t]);
            ofx.push_back(cx * invL); ofy.push_back(cy * invL); ofz.push_back(cz * invL);
            ++vCount[a]; ++vCount[b]; ++vCount[c];
        }

        uint32_t outT = (uint32_t)outMat.size();
        std::vector<uint32_t> vOff(wV + 1, 0);
        for (uint32_t v = 0; v < wV; ++v) vOff[v + 1] = vOff[v] + vCount[v];
        std::vector<uint32_t> vCursor(vOff.begin(), vOff.end() - 1);
        std::vector<uint32_t> vCorners(3 * outT);
        for (uint32_t t = 0; t < outT; ++t) {
            vCorners[vCursor[outTriV[3 * t + 0]]++] = 3 * t + 0;
            vCorners[vCursor[outTriV[3 * t + 1]]++] = 3 * t + 1;
            vCorners[vCursor[outTriV[3 * t + 2]]++] = 3 * t + 2;
        }

        std::vector<float> outPos;
        std::vector<float> outNor;
        std::vector<uint32_t> outTri(3 * outT, 0);
        outPos.reserve(wV * 3);
        outNor.reserve(wV * 3);

        std::vector<uint32_t> ufP, rootOut;
        std::vector<uint8_t> ufR;
        std::vector<double> gnx, gny, gnz;
        std::vector<AdjPair> adj;
        ufP.reserve(32); ufR.reserve(32); rootOut.reserve(32);
        gnx.reserve(32); gny.reserve(32); gnz.reserve(32);
        adj.reserve(64);

        auto cornerAngle = [&](uint32_t t, uint32_t k) -> double {
            uint32_t i0 = outTriV[3 * t + k];
            uint32_t i1 = outTriV[3 * t + ((k + 1) % 3)];
            uint32_t i2 = outTriV[3 * t + ((k + 2) % 3)];
            double u1x = vx[i1] - vx[i0], u1y = vy[i1] - vy[i0], u1z = vz[i1] - vz[i0];
            double u2x = vx[i2] - vx[i0], u2y = vy[i2] - vy[i0], u2z = vz[i2] - vz[i0];
            double l1 = std::sqrt(u1x * u1x + u1y * u1y + u1z * u1z);
            double l2 = std::sqrt(u2x * u2x + u2y * u2y + u2z * u2z);
            if (l1 <= 1e-18 || l2 <= 1e-18) return 0.0;
            double d = (u1x * u2x + u1y * u2y + u1z * u2z) / (l1 * l2);
            if (d < -1.0) d = -1.0;
            else if (d > 1.0) d = 1.0;
            return std::acos(d);
        };

        for (uint32_t v = 0; v < wV; ++v) {
            uint32_t start = vOff[v], cnt = vCount[v];
            if (cnt == 0) continue;

            if (cnt == 1) {
                uint32_t c = vCorners[start];
                uint32_t t = c / 3u;
                uint32_t idx = (uint32_t)(outPos.size() / 3);
                outPos.push_back((float)vx[v]);
                outPos.push_back((float)vy[v]);
                outPos.push_back((float)vz[v]);
                outNor.push_back((float)ofx[t]);
                outNor.push_back((float)ofy[t]);
                outNor.push_back((float)ofz[t]);
                outTri[c] = idx;
                continue;
            }

            ufP.resize(cnt);
            ufR.assign(cnt, 0);
            for (uint32_t i = 0; i < cnt; ++i) ufP[i] = i;

            adj.clear();
            for (uint32_t i = 0; i < cnt; ++i) {
                uint32_t c = vCorners[start + i];
                uint32_t t = c / 3u, k = c % 3u;
                uint32_t o1 = outTriV[3 * t + ((k + 1) % 3)];
                uint32_t o2 = outTriV[3 * t + ((k + 2) % 3)];
                adj.push_back({o1, i});
                adj.push_back({o2, i});
            }

            if (cnt <= 16) {
                for (uint32_t i = 0; i < cnt; ++i) {
                    uint32_t ti = vCorners[start + i] / 3u;
                    uint32_t a1 = adj[2 * i].other, a2 = adj[2 * i + 1].other;
                    for (uint32_t j = i + 1; j < cnt; ++j) {
                        uint32_t b1 = adj[2 * j].other, b2 = adj[2 * j + 1].other;
                        if (a1 == b1 || a1 == b2 || a2 == b1 || a2 == b2) {
                            uint32_t tj = vCorners[start + j] / 3u;
                            double d = ofx[ti] * ofx[tj] + ofy[ti] * ofy[tj] + ofz[ti] * ofz[tj];
                            if (d >= kCosCrease) UF::unite(ufP, ufR, i, j);
                        }
                    }
                }
            } else {
                std::sort(adj.begin(), adj.end(), [](const AdjPair &x, const AdjPair &y) {
                    return x.other < y.other;
                });
                for (size_t i = 0; i < adj.size();) {
                    size_t j = i + 1;
                    while (j < adj.size() && adj[j].other == adj[i].other) ++j;
                    for (size_t p = i; p < j; ++p) {
                        uint32_t ci = adj[p].corner;
                        uint32_t tp = vCorners[start + ci] / 3u;
                        for (size_t q = p + 1; q < j; ++q) {
                            uint32_t cj = adj[q].corner;
                            uint32_t tq = vCorners[start + cj] / 3u;
                            double d = ofx[tp] * ofx[tq] + ofy[tp] * ofy[tq] + ofz[tp] * ofz[tq];
                            if (d >= kCosCrease) UF::unite(ufP, ufR, ci, cj);
                        }
                    }
                    i = j;
                }
            }

            gnx.assign(cnt, 0.0);
            gny.assign(cnt, 0.0);
            gnz.assign(cnt, 0.0);
            rootOut.assign(cnt, 0xFFFFFFFFu);

            for (uint32_t i = 0; i < cnt; ++i) {
                uint32_t r = UF::find(ufP, i);
                uint32_t c = vCorners[start + i];
                uint32_t t = c / 3u, k = c % 3u;
                double ang = cornerAngle(t, k);
                gnx[r] += ofx[t] * ang;
                gny[r] += ofy[t] * ang;
                gnz[r] += ofz[t] * ang;
            }

            for (uint32_t i = 0; i < cnt; ++i) {
                uint32_t r = UF::find(ufP, i);
                uint32_t c = vCorners[start + i];
                if (rootOut[r] == 0xFFFFFFFFu) {
                    uint32_t t = c / 3u;
                    double nx = gnx[r], ny = gny[r], nz = gnz[r];
                    double nl = std::sqrt(nx * nx + ny * ny + nz * nz);
                    if (nl > 1e-12) {
                        nx /= nl; ny /= nl; nz /= nl;
                    } else {
                        nx = ofx[t]; ny = ofy[t]; nz = ofz[t];
                    }
                    rootOut[r] = (uint32_t)(outPos.size() / 3);
                    outPos.push_back((float)vx[v]);
                    outPos.push_back((float)vy[v]);
                    outPos.push_back((float)vz[v]);
                    outNor.push_back((float)nx);
                    outNor.push_back((float)ny);
                    outNor.push_back((float)nz);
                }
                outTri[c] = rootOut[r];
            }
        }

        pos.swap(outPos);
        nor.swap(outNor);
        tri.swap(outTri);
        mat.swap(outMat);
        return true;
    }

    static bool checkWatertight(const std::vector<float> &pos, const std::vector<uint32_t> &tri) {
        size_t nT = tri.size() / 3;
        if (nT == 0) return false;
        struct DirEdge {
            uint64_t a, b;
            int8_t dir;
        };
        auto packPos = [&](uint32_t vi) -> uint64_t {
            int64_t qx = std::llround((double)pos[3 * vi + 0] * 1e4) + (1LL << 20);
            int64_t qy = std::llround((double)pos[3 * vi + 1] * 1e4) + (1LL << 20);
            int64_t qz = std::llround((double)pos[3 * vi + 2] * 1e4) + (1LL << 20);
            return ((uint64_t)(qx & 0x1FFFFF) << 42)
                 | ((uint64_t)(qy & 0x1FFFFF) << 21)
                 | ((uint64_t)(qz & 0x1FFFFF));
        };
        std::vector<DirEdge> edges;
        edges.reserve(nT * 3);
        for (size_t t = 0; t < nT; ++t) {
            uint64_t k[3] = {packPos(tri[3 * t]), packPos(tri[3 * t + 1]), packPos(tri[3 * t + 2])};
            for (int e = 0; e < 3; ++e) {
                uint64_t u = k[e], v = k[(e + 1) % 3];
                if (u == v) return false;
                if (u < v) edges.push_back({u, v, 1});
                else edges.push_back({v, u, -1});
            }
        }
        std::sort(edges.begin(), edges.end(), [](const DirEdge &x, const DirEdge &y) {
            if (x.a != y.a) return x.a < y.a;
            return x.b < y.b;
        });
        for (size_t i = 0; i < edges.size(); i += 2) {
            if (i + 1 >= edges.size()) return false;
            if (edges[i].a != edges[i + 1].a || edges[i].b != edges[i + 1].b) return false;
            if (edges[i].dir + edges[i + 1].dir != 0) return false;
        }
        return true;
    }

    static bool checkDegenerateFree(const std::vector<float> &pos, const std::vector<uint32_t> &tri) {
        size_t nV = pos.size() / 3;
        size_t nT = tri.size() / 3;
        for (size_t t = 0; t < nT; ++t) {
            uint32_t a = tri[3 * t], b = tri[3 * t + 1], c = tri[3 * t + 2];
            if (a >= nV || b >= nV || c >= nV || a == b || b == c || c == a) return false;
            double e1x = (double)pos[3 * b + 0] - pos[3 * a + 0];
            double e1y = (double)pos[3 * b + 1] - pos[3 * a + 1];
            double e1z = (double)pos[3 * b + 2] - pos[3 * a + 2];
            double e2x = (double)pos[3 * c + 0] - pos[3 * a + 0];
            double e2y = (double)pos[3 * c + 1] - pos[3 * a + 1];
            double e2z = (double)pos[3 * c + 2] - pos[3 * a + 2];
            double cx = e1y * e2z - e1z * e2y;
            double cy = e1z * e2x - e1x * e2z;
            double cz = e1x * e2y - e1y * e2x;
            double area2 = std::sqrt(cx * cx + cy * cy + cz * cz);
            if (!std::isfinite(area2) || area2 <= 1e-9) return false;
        }
        return true;
    }

    static void buildIcosphere(int subdiv,
                               std::vector<float> &pos,
                               std::vector<float> &nor,
                               std::vector<uint32_t> &tri,
                               std::vector<uint8_t> &mat) {
        const double phi = (1.0 + std::sqrt(5.0)) * 0.5;
        const double verts[12][3] = {
            {-1,  phi, 0}, { 1,  phi, 0}, {-1, -phi, 0}, { 1, -phi, 0},
            { 0, -1,  phi}, { 0,  1,  phi}, { 0, -1, -phi}, { 0,  1, -phi},
            { phi, 0, -1}, { phi, 0,  1}, {-phi, 0, -1}, {-phi, 0,  1}
        };
        const uint32_t faces[20][3] = {
            {0, 11, 5}, {0, 5, 1}, {0, 1, 7}, {0, 7, 10}, {0, 10, 11},
            {1, 5, 9}, {5, 11, 4}, {11, 10, 2}, {10, 7, 6}, {7, 1, 8},
            {3, 9, 4}, {3, 4, 2}, {3, 2, 6}, {3, 6, 8}, {3, 8, 9},
            {4, 9, 5}, {2, 4, 11}, {6, 2, 10}, {8, 6, 7}, {9, 8, 1}
        };
        pos.clear(); nor.clear(); tri.clear(); mat.clear();
        for (int i = 0; i < 12; ++i) {
            double l = std::sqrt(verts[i][0] * verts[i][0] + verts[i][1] * verts[i][1] + verts[i][2] * verts[i][2]);
            float x = (float)(verts[i][0] / l), y = (float)(verts[i][1] / l), z = (float)(verts[i][2] / l);
            pos.push_back(x); pos.push_back(y); pos.push_back(z);
            nor.push_back(x); nor.push_back(y); nor.push_back(z);
        }
        for (int i = 0; i < 20; ++i) {
            tri.push_back(faces[i][0]);
            tri.push_back(faces[i][1]);
            tri.push_back(faces[i][2]);
        }
        for (int s = 0; s < subdiv; ++s) {
            std::map<uint64_t, uint32_t> midCache;
            auto getMid = [&](uint32_t a, uint32_t b) -> uint32_t {
                uint64_t key = (a < b) ? (((uint64_t)a << 32) | b) : (((uint64_t)b << 32) | a);
                auto it = midCache.find(key);
                if (it != midCache.end()) return it->second;
                double mx = 0.5 * ((double)pos[3 * a + 0] + pos[3 * b + 0]);
                double my = 0.5 * ((double)pos[3 * a + 1] + pos[3 * b + 1]);
                double mz = 0.5 * ((double)pos[3 * a + 2] + pos[3 * b + 2]);
                double l = std::sqrt(mx * mx + my * my + mz * mz);
                float x = (float)(mx / l), y = (float)(my / l), z = (float)(mz / l);
                uint32_t idx = (uint32_t)(pos.size() / 3);
                pos.push_back(x); pos.push_back(y); pos.push_back(z);
                nor.push_back(x); nor.push_back(y); nor.push_back(z);
                midCache[key] = idx;
                return idx;
            };
            std::vector<uint32_t> next;
            next.reserve(tri.size() * 4);
            for (size_t i = 0; i < tri.size(); i += 3) {
                uint32_t a = tri[i], b = tri[i + 1], c = tri[i + 2];
                uint32_t ab = getMid(a, b), bc = getMid(b, c), ca = getMid(c, a);
                next.push_back(a); next.push_back(ab); next.push_back(ca);
                next.push_back(b); next.push_back(bc); next.push_back(ab);
                next.push_back(c); next.push_back(ca); next.push_back(bc);
                next.push_back(ab); next.push_back(bc); next.push_back(ca);
            }
            tri.swap(next);
        }
        mat.assign(tri.size() / 3, 0);
    }

    static double roundedBoxCoord(int g, double h, double r) {
        if (g <= 7) return -h + r * (g / 7.0);
        if (g <= 13) return -(h - r) + 2.0 * (h - r) * ((g - 7) / 6.0);
        return (h - r) + r * ((g - 13) / 7.0);
    }

    static void buildRoundedBox(double hx, double hy, double hz, double r,
                                std::vector<float> &pos,
                                std::vector<float> &nor,
                                std::vector<uint32_t> &tri,
                                std::vector<uint8_t> &mat) {
        const int N = 20;
        double ix = hx - r, iy = hy - r, iz = hz - r;
        pos.clear(); nor.clear(); tri.clear(); mat.clear();
        std::map<uint32_t, uint32_t> vmap;

        auto getVert = [&](int gx, int gy, int gz) -> uint32_t {
            uint32_t key = ((uint32_t)gx << 20) | ((uint32_t)gy << 10) | (uint32_t)gz;
            auto it = vmap.find(key);
            if (it != vmap.end()) return it->second;
            double qx = roundedBoxCoord(gx, hx, r);
            double qy = roundedBoxCoord(gy, hy, r);
            double qz = roundedBoxCoord(gz, hz, r);
            double cx = std::max(-ix, std::min(ix, qx));
            double cy = std::max(-iy, std::min(iy, qy));
            double cz = std::max(-iz, std::min(iz, qz));
            double dx = qx - cx, dy = qy - cy, dz = qz - cz;
            double l = std::sqrt(dx * dx + dy * dy + dz * dz);
            double nx = dx / l, ny = dy / l, nz = dz / l;
            uint32_t idx = (uint32_t)(pos.size() / 3);
            pos.push_back((float)(cx + r * nx));
            pos.push_back((float)(cy + r * ny));
            pos.push_back((float)(cz + r * nz));
            nor.push_back((float)nx);
            nor.push_back((float)ny);
            nor.push_back((float)nz);
            vmap[key] = idx;
            return idx;
        };

        auto emitFace = [&](int face) {
            auto mapGrid = [&](int i, int j, int &gx, int &gy, int &gz) {
                switch (face) {
                    case 0: gx = N; gy = i; gz = j; break; // +X
                    case 1: gx = 0; gy = j; gz = i; break; // -X
                    case 2: gx = j; gy = N; gz = i; break; // +Y
                    case 3: gx = i; gy = 0; gz = j; break; // -Y
                    case 4: gx = i; gy = j; gz = N; break; // +Z
                    default: gx = j; gy = i; gz = 0; break; // -Z
                }
            };
            for (int i = 0; i < N; ++i) {
                for (int j = 0; j < N; ++j) {
                    int gx, gy, gz;
                    mapGrid(i, j, gx, gy, gz);         uint32_t v00 = getVert(gx, gy, gz);
                    mapGrid(i + 1, j, gx, gy, gz);     uint32_t v10 = getVert(gx, gy, gz);
                    mapGrid(i + 1, j + 1, gx, gy, gz); uint32_t v11 = getVert(gx, gy, gz);
                    mapGrid(i, j + 1, gx, gy, gz);     uint32_t v01 = getVert(gx, gy, gz);
                    tri.push_back(v00); tri.push_back(v10); tri.push_back(v11);
                    tri.push_back(v00); tri.push_back(v11); tri.push_back(v01);
                }
            }
        };
        for (int f = 0; f < 6; ++f) emitFace(f);
        mat.assign(tri.size() / 3, 0);
    }

    static void buildSharpCube(int sub,
                               std::vector<float> &pos,
                               std::vector<float> &nor,
                               std::vector<uint32_t> &tri,
                               std::vector<uint8_t> &mat) {
        pos.clear(); nor.clear(); tri.clear(); mat.clear();
        const double faces[6][3][3] = {
            {{ 1,0,0}, {0,1,0}, {0,0,1}},
            {{-1,0,0}, {0,0,1}, {0,1,0}},
            {{0, 1,0}, {0,0,1}, {1,0,0}},
            {{0,-1,0}, {1,0,0}, {0,0,1}},
            {{0,0, 1}, {1,0,0}, {0,1,0}},
            {{0,0,-1}, {0,1,0}, {1,0,0}}
        };
        for (int f = 0; f < 6; ++f) {
            uint8_t fm = (f == 2) ? (uint8_t)1 : (uint8_t)0;
            for (int i = 0; i < sub; ++i) {
                for (int j = 0; j < sub; ++j) {
                    double u0 = -1.0 + 2.0 * i / sub, u1 = -1.0 + 2.0 * (i + 1) / sub;
                    double v0 = -1.0 + 2.0 * j / sub, v1 = -1.0 + 2.0 * (j + 1) / sub;
                    double us[4] = {u0, u1, u1, u0}, vs[4] = {v0, v0, v1, v1};
                    uint32_t base = (uint32_t)(pos.size() / 3);
                    for (int c = 0; c < 4; ++c) {
                        for (int k = 0; k < 3; ++k) {
                            pos.push_back((float)(faces[f][0][k] + us[c] * faces[f][1][k] + vs[c] * faces[f][2][k]));
                            nor.push_back((float)faces[f][0][k]);
                        }
                    }
                    tri.push_back(base + 0); tri.push_back(base + 1); tri.push_back(base + 2);
                    tri.push_back(base + 0); tri.push_back(base + 2); tri.push_back(base + 3);
                    mat.push_back(fm);
                    mat.push_back(fm);
                }
            }
        }
    }
};

static void quadric(std::vector<float> &pos,
                    std::vector<float> &nor,
                    std::vector<uint32_t> &tri,
                    std::vector<uint8_t> &mat,
                    size_t wantTris,
                    float maxErrM) {
    QuadricMesh::simplify(pos, nor, tri, mat, wantTris, maxErrM);
}

static bool quadric_test() {
    // Edge case 1: empty mesh and already-at-target single triangle.
    {
        std::vector<float> pos, nor;
        std::vector<uint32_t> tri;
        std::vector<uint8_t> mat;
        quadric(pos, nor, tri, mat, 0, 1.0f);
        if (!pos.empty() || !tri.empty()) return false;

        pos = {0, 0, 0, 1, 0, 0, 0, 1, 0};
        nor = {0, 0, 1, 0, 0, 1, 0, 0, 1};
        tri = {0, 1, 2};
        mat = {0};
        quadric(pos, nor, tri, mat, 10, 1.0f);
        if (tri.size() != 3 || pos.size() != 9) return false;

        quadric(pos, nor, tri, mat, 0, -1.0f);
        if (tri.size() != 3) return false;
    }

    // Edge case 2: maxErrM == 0 prevents curved collapses on a sphere.
    {
        std::vector<float> pos, nor;
        std::vector<uint32_t> tri;
        std::vector<uint8_t> mat;
        QuadricMesh::buildIcosphere(2, pos, nor, tri, mat);
        size_t before = tri.size() / 3;
        quadric(pos, nor, tri, mat, before / 4, 0.0f);
        if (tri.size() / 3 != before) return false;
    }

    // Small numeric example: sharp 2-material cube splits hard edges and preserves materials.
    {
        std::vector<float> pos, nor;
        std::vector<uint32_t> tri;
        std::vector<uint8_t> mat;
        QuadricMesh::buildSharpCube(4, pos, nor, tri, mat);
        quadric(pos, nor, tri, mat, 48, 0.5f);
        size_t nT = tri.size() / 3;
        size_t nV = pos.size() / 3;
        if (nT == 0 || nT > 48 || nor.size() != pos.size() || mat.size() != nT) return false;
        if (!QuadricMesh::checkDegenerateFree(pos, tri)) return false;
        if (!QuadricMesh::checkWatertight(pos, tri)) return false;
        bool has0 = false, has1 = false;
        for (uint8_t m : mat) { if (m == 0) has0 = true; if (m == 1) has1 = true; }
        if (!has0 || !has1) return false;
        if (nV < 24) return false;
        for (size_t i = 0; i < nV; ++i) {
            double x = nor[3 * i], y = nor[3 * i + 1], z = nor[3 * i + 2];
            double mx = std::max(std::abs(x), std::max(std::abs(y), std::abs(z)));
            if (!std::isfinite(mx) || mx < 0.999) return false;
        }
    }

    // Finely subdivided sphere simplified to 1/10th: check distance, watertightness, normals.
    {
        std::vector<float> pos, nor;
        std::vector<uint32_t> tri;
        std::vector<uint8_t> mat;
        QuadricMesh::buildIcosphere(4, pos, nor, tri, mat); // 5120 tris
        size_t want = (tri.size() / 3) / 10;
        quadric(pos, nor, tri, mat, want, 0.5f);

        size_t nT = tri.size() / 3;
        size_t nV = pos.size() / 3;
        if (nT == 0 || nT > want || nT < want / 2) return false;
        if (nor.size() != pos.size() || mat.size() != nT) return false;
        if (!QuadricMesh::checkDegenerateFree(pos, tri)) return false;
        if (!QuadricMesh::checkWatertight(pos, tri)) return false;

        double maxDist = 0.0;
        for (size_t i = 0; i < nV; ++i) {
            double px = pos[3 * i + 0], py = pos[3 * i + 1], pz = pos[3 * i + 2];
            double r = std::sqrt(px * px + py * py + pz * pz);
            double d = std::abs(r - 1.0);
            if (!std::isfinite(d)) return false;
            if (d > maxDist) maxDist = d;

            double nx = nor[3 * i + 0], ny = nor[3 * i + 1], nz = nor[3 * i + 2];
            double nl = std::sqrt(nx * nx + ny * ny + nz * nz);
            if (!std::isfinite(nl) || std::abs(nl - 1.0) > 1e-3) return false;
            double align = (nx * px + ny * py + nz * pz) / (nl * r);
            if (align < 0.96) return false;
        }
        if (maxDist > 0.04) return false;
    }

    // Rounded box simplified to 1/10th: check SDF distance, watertightness, normals.
    {
        const double hx = 1.0, hy = 0.8, hz = 0.6, rad = 0.2;
        const double ix = hx - rad, iy = hy - rad, iz = hz - rad;
        std::vector<float> pos, nor;
        std::vector<uint32_t> tri;
        std::vector<uint8_t> mat;
        QuadricMesh::buildRoundedBox(hx, hy, hz, rad, pos, nor, tri, mat); // 4800 tris
        size_t want = (tri.size() / 3) / 10;
        quadric(pos, nor, tri, mat, want, 0.5f);

        size_t nT = tri.size() / 3;
        size_t nV = pos.size() / 3;
        if (nT == 0 || nT > want || nT < want / 2) return false;
        if (nor.size() != pos.size() || mat.size() != nT) return false;
        if (!QuadricMesh::checkDegenerateFree(pos, tri)) return false;
        if (!QuadricMesh::checkWatertight(pos, tri)) return false;

        double maxSdf = 0.0;
        double sumDot = 0.0;
        for (size_t i = 0; i < nV; ++i) {
            double px = pos[3 * i + 0], py = pos[3 * i + 1], pz = pos[3 * i + 2];
            double ax = std::abs(px) - ix, ay = std::abs(py) - iy, az = std::abs(pz) - iz;
            double ox = std::max(ax, 0.0), oy = std::max(ay, 0.0), oz = std::max(az, 0.0);
            double outside = std::sqrt(ox * ox + oy * oy + oz * oz);
            double inside = std::min(std::max(ax, std::max(ay, az)), 0.0);
            double sdf = std::abs(outside + inside - rad);
            if (!std::isfinite(sdf)) return false;
            if (sdf > maxSdf) maxSdf = sdf;

            double nx = nor[3 * i + 0], ny = nor[3 * i + 1], nz = nor[3 * i + 2];
            double nl = std::sqrt(nx * nx + ny * ny + nz * nz);
            if (!std::isfinite(nl) || std::abs(nl - 1.0) > 1e-3) return false;
            if (nx * px + ny * py + nz * pz <= 0.0) return false;

            double cx = std::max(-ix, std::min(ix, px));
            double cy = std::max(-iy, std::min(iy, py));
            double cz = std::max(-iz, std::min(iz, pz));
            double dx = px - cx, dy = py - cy, dz = pz - cz;
            double dl = std::sqrt(dx * dx + dy * dy + dz * dz);
            double ex = 0.0, ey = 0.0, ez = 0.0;
            if (dl > 1e-6) {
                ex = dx / dl; ey = dy / dl; ez = dz / dl;
            } else {
                if (ax >= ay && ax >= az) ex = (px >= 0.0) ? 1.0 : -1.0;
                else if (ay >= az) ey = (py >= 0.0) ? 1.0 : -1.0;
                else ez = (pz >= 0.0) ? 1.0 : -1.0;
            }
            double dotN = (nx * ex + ny * ey + nz * ez) / nl;
            if (dotN < 0.78) return false;
            sumDot += dotN;
        }
        if (maxSdf > 0.04) return false;
        if (sumDot / (double)nV < 0.94) return false;
    }

    return true;
}
