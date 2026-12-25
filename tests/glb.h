struct GlbMesh {
    std::string node;
    int mat;
    std::vector<float> p, n, uv;
    std::vector<uint32_t> i;
};

struct GlbMat {
    std::string name;
    float col[4], metal, rough, coat;
};

struct GlbReader {
    static constexpr uint32_t kNone = 0xFFFFFFFFu;
    static constexpr uint32_t kMaxDepth = 64u;
    static constexpr uint32_t kMaxNodeDepth = 128u;
    static constexpr uint32_t kMagicGlb = 0x46546C67u;
    static constexpr uint32_t kChunkJson = 0x4E4F534Au;
    static constexpr uint32_t kChunkBin = 0x004E4942u;

    enum Kind : uint8_t { JNull, JBool, JNum, JStr, JArr, JObj };

    struct Val {
        Kind kind;
        uint8_t b;
        uint32_t start, len, first, next;
        double num;
    };

    struct Mem {
        uint32_t keyOff, keyLen, val, next;
    };

    // Flat arena with intrusive sibling links avoids per-node heap allocations.
    struct Doc {
        std::vector<Val> vals;
        std::vector<Mem> mems;
        std::vector<char> strs;
        uint32_t root = kNone;
    };

    struct Parser {
        const char *src;
        size_t pos, end;
        Doc &doc;
        uint32_t depth = 0;

        void skipWs() {
            while (pos < end) {
                char c = src[pos];
                if (c == ' ' || c == '\t' || c == '\r' || c == '\n') ++pos;
                else break;
            }
        }

        uint32_t newVal(Kind k) {
            if (doc.vals.size() >= kNone - 1u) return kNone;
            uint32_t idx = (uint32_t)doc.vals.size();
            doc.vals.push_back(Val{k, 0u, 0u, 0u, kNone, kNone, 0.0});
            return idx;
        }

        static int hexVal(char c) {
            if (c >= '0' && c <= '9') return c - '0';
            if (c >= 'a' && c <= 'f') return c - 'a' + 10;
            if (c >= 'A' && c <= 'F') return c - 'A' + 10;
            return -1;
        }

        bool appendByte(char c) {
            if (doc.strs.size() >= kNone - 1u) return false;
            doc.strs.push_back(c);
            return true;
        }

        bool appendUtf8(uint32_t cp) {
            if (cp <= 0x7Fu) {
                return appendByte((char)cp);
            }
            if (cp <= 0x7FFu) {
                return appendByte((char)(0xC0u | (cp >> 6))) &&
                       appendByte((char)(0x80u | (cp & 0x3Fu)));
            }
            if (cp <= 0xFFFFu) {
                return appendByte((char)(0xE0u | (cp >> 12))) &&
                       appendByte((char)(0x80u | ((cp >> 6) & 0x3Fu))) &&
                       appendByte((char)(0x80u | (cp & 0x3Fu)));
            }
            if (cp <= 0x10FFFFu) {
                return appendByte((char)(0xF0u | (cp >> 18))) &&
                       appendByte((char)(0x80u | ((cp >> 12) & 0x3Fu))) &&
                       appendByte((char)(0x80u | ((cp >> 6) & 0x3Fu))) &&
                       appendByte((char)(0x80u | (cp & 0x3Fu)));
            }
            return false;
        }

        bool readHex4(uint32_t &out) {
            if (end - pos < 4u) return false;
            uint32_t v = 0;
            for (int k = 0; k < 4; ++k) {
                int h = hexVal(src[pos++]);
                if (h < 0) return false;
                v = (v << 4) | (uint32_t)h;
            }
            out = v;
            return true;
        }

        bool parseStrRange(uint32_t &outOff, uint32_t &outLen) {
            if (pos >= end || src[pos] != '"') return false;
            ++pos;
            if (doc.strs.size() >= kNone - 1u) return false;
            outOff = (uint32_t)doc.strs.size();
            while (pos < end) {
                char c = src[pos++];
                if (c == '"') {
                    outLen = (uint32_t)doc.strs.size() - outOff;
                    return true;
                }
                if ((unsigned char)c < 0x20u) return false;
                if (c != '\\') {
                    if (!appendByte(c)) return false;
                    continue;
                }
                if (pos >= end) return false;
                char e = src[pos++];
                switch (e) {
                    case '"': case '\\': case '/':
                        if (!appendByte(e)) return false;
                        break;
                    case 'b': if (!appendByte('\b')) return false; break;
                    case 'f': if (!appendByte('\f')) return false; break;
                    case 'n': if (!appendByte('\n')) return false; break;
                    case 'r': if (!appendByte('\r')) return false; break;
                    case 't': if (!appendByte('\t')) return false; break;
                    case 'u': {
                        uint32_t u1 = 0;
                        if (!readHex4(u1)) return false;
                        if (u1 >= 0xD800u && u1 <= 0xDBFFu) {
                            if (end - pos < 2u || src[pos] != '\\' || src[pos + 1] != 'u') return false;
                            pos += 2u;
                            uint32_t u2 = 0;
                            if (!readHex4(u2) || u2 < 0xDC00u || u2 > 0xDFFFu) return false;
                            uint32_t cp = 0x10000u + (((u1 - 0xD800u) << 10) | (u2 - 0xDC00u));
                            if (!appendUtf8(cp)) return false;
                        } else if (u1 >= 0xDC00u && u1 <= 0xDFFFu) {
                            return false;
                        } else {
                            if (!appendUtf8(u1)) return false;
                        }
                        break;
                    }
                    default: return false;
                }
            }
            return false;
        }

        static double pow10Pos(int e) {
            double res = 1.0, base = 10.0;
            while (e > 0) {
                if (e & 1) res *= base;
                e >>= 1;
                if (e > 0) base *= base;
            }
            return res;
        }

        // Locale-independent parser avoids <cstdlib> and guards against digit/exponent overflow.
        bool parseNum(double &out) {
            size_t start = pos;
            bool neg = false;
            if (pos < end && src[pos] == '-') { neg = true; ++pos; }
            if (pos >= end) return false;
            if (src[pos] == '0') {
                ++pos;
                if (pos < end && src[pos] >= '0' && src[pos] <= '9') return false;
            } else if (src[pos] >= '1' && src[pos] <= '9') {
                while (pos < end && src[pos] >= '0' && src[pos] <= '9') ++pos;
            } else {
                return false;
            }
            if (pos < end && src[pos] == '.') {
                ++pos;
                if (pos >= end || src[pos] < '0' || src[pos] > '9') return false;
                while (pos < end && src[pos] >= '0' && src[pos] <= '9') ++pos;
            }
            int expVal = 0;
            if (pos < end && (src[pos] == 'e' || src[pos] == 'E')) {
                ++pos;
                bool expNeg = false;
                if (pos < end && (src[pos] == '+' || src[pos] == '-')) {
                    expNeg = (src[pos] == '-');
                    ++pos;
                }
                if (pos >= end || src[pos] < '0' || src[pos] > '9') return false;
                while (pos < end && src[pos] >= '0' && src[pos] <= '9') {
                    if (expVal < 10000) expVal = expVal * 10 + (src[pos] - '0');
                    ++pos;
                }
                if (expNeg) expVal = -expVal;
            }
            size_t p = start + (neg ? 1u : 0u);
            uint64_t mant = 0;
            int digits = 0, decShift = 0;
            bool seenDot = false;
            while (p < pos && src[p] != 'e' && src[p] != 'E') {
                char c = src[p++];
                if (c == '.') { seenDot = true; continue; }
                uint64_t d = (uint64_t)(c - '0');
                if (digits < 18) {
                    if (digits > 0 || d != 0) {
                        mant = mant * 10u + d;
                        ++digits;
                        if (seenDot) --decShift;
                    } else if (seenDot) {
                        --decShift;
                    }
                } else if (!seenDot) {
                    ++decShift;
                }
            }
            if (mant == 0) { out = 0.0; return true; }
            int totalExp = expVal + decShift;
            if (totalExp > 308) return false;
            if (totalExp < -340) { out = 0.0; return true; }
            double val = (double)mant;
            if (totalExp > 0) {
                val *= pow10Pos(totalExp);
            } else if (totalExp < 0) {
                int e = -totalExp;
                while (e > 300) { val /= pow10Pos(300); e -= 300; }
                val /= pow10Pos(e);
            }
            if (neg) val = -val;
            if (!std::isfinite(val)) return false;
            out = val;
            return true;
        }

        bool matchLit(const char *lit, size_t len) {
            if (end - pos < len || std::memcmp(src + pos, lit, len) != 0) return false;
            pos += len;
            return true;
        }

        uint32_t parseArr() {
            uint32_t arr = newVal(JArr);
            if (arr == kNone) return kNone;
            ++pos;
            skipWs();
            if (pos < end && src[pos] == ']') { ++pos; return arr; }
            uint32_t tail = kNone, count = 0;
            for (;;) {
                skipWs();
                uint32_t elem = parseVal();
                if (elem == kNone) return kNone;
                if (tail == kNone) doc.vals[arr].first = elem;
                else doc.vals[tail].next = elem;
                tail = elem;
                ++count;
                skipWs();
                if (pos >= end) return kNone;
                if (src[pos] == ']') { ++pos; doc.vals[arr].len = count; return arr; }
                if (src[pos] != ',') return kNone;
                ++pos;
            }
        }

        uint32_t parseObj() {
            uint32_t obj = newVal(JObj);
            if (obj == kNone) return kNone;
            ++pos;
            skipWs();
            if (pos < end && src[pos] == '}') { ++pos; return obj; }
            uint32_t tail = kNone, count = 0;
            for (;;) {
                skipWs();
                uint32_t ko = 0, kl = 0;
                if (!parseStrRange(ko, kl)) return kNone;
                skipWs();
                if (pos >= end || src[pos] != ':') return kNone;
                ++pos;
                uint32_t val = parseVal();
                if (val == kNone) return kNone;
                if (doc.mems.size() >= kNone - 1u) return kNone;
                uint32_t mi = (uint32_t)doc.mems.size();
                doc.mems.push_back(Mem{ko, kl, val, kNone});
                if (tail == kNone) doc.vals[obj].first = mi;
                else doc.mems[tail].next = mi;
                tail = mi;
                ++count;
                skipWs();
                if (pos >= end) return kNone;
                if (src[pos] == '}') { ++pos; doc.vals[obj].len = count; return obj; }
                if (src[pos] != ',') return kNone;
                ++pos;
            }
        }

        uint32_t parseVal() {
            if (depth >= kMaxDepth) return kNone;
            ++depth;
            uint32_t r = kNone;
            skipWs();
            if (pos < end) {
                char c = src[pos];
                if (c == '{') {
                    r = parseObj();
                } else if (c == '[') {
                    r = parseArr();
                } else if (c == '"') {
                    uint32_t off = 0, len = 0;
                    if (parseStrRange(off, len)) {
                        r = newVal(JStr);
                        if (r != kNone) { doc.vals[r].start = off; doc.vals[r].len = len; }
                    }
                } else if (c == 't') {
                    if (matchLit("true", 4u)) {
                        r = newVal(JBool);
                        if (r != kNone) doc.vals[r].b = 1u;
                    }
                } else if (c == 'f') {
                    if (matchLit("false", 5u)) {
                        r = newVal(JBool);
                        if (r != kNone) doc.vals[r].b = 0u;
                    }
                } else if (c == 'n') {
                    if (matchLit("null", 4u)) r = newVal(JNull);
                } else if (c == '-' || (c >= '0' && c <= '9')) {
                    double v = 0.0;
                    if (parseNum(v)) {
                        r = newVal(JNum);
                        if (r != kNone) doc.vals[r].num = v;
                    }
                }
            }
            --depth;
            return r;
        }
    };

    static bool parseJson(const uint8_t *json, size_t len, Doc &doc) {
        if (!json || len == 0) return false;
        doc.vals.reserve(std::min<size_t>(len / 8u + 16u, 1u << 20));
        doc.mems.reserve(std::min<size_t>(len / 16u + 8u, 1u << 19));
        doc.strs.reserve(std::min<size_t>(len / 2u + 16u, 1u << 22));
        Parser p{reinterpret_cast<const char *>(json), 0u, len, doc, 0u};
        doc.root = p.parseVal();
        if (doc.root == kNone || doc.vals[doc.root].kind != JObj) return false;
        p.skipWs();
        return p.pos == p.end;
    }

    static uint32_t objGet(const Doc &doc, uint32_t obj, const char *key) {
        if (obj == kNone || doc.vals[obj].kind != JObj) return kNone;
        size_t klen = std::strlen(key);
        uint32_t found = kNone;
        for (uint32_t m = doc.vals[obj].first; m != kNone; m = doc.mems[m].next) {
            const Mem &mem = doc.mems[m];
            if (mem.keyLen == klen && (klen == 0 || std::memcmp(doc.strs.data() + mem.keyOff, key, klen) == 0)) {
                found = mem.val;
            }
        }
        return found;
    }

    static bool buildArr(const Doc &doc, uint32_t arr, std::vector<uint32_t> &out) {
        out.clear();
        if (arr == kNone) return true;
        if (doc.vals[arr].kind != JArr) return false;
        out.reserve(doc.vals[arr].len);
        for (uint32_t e = doc.vals[arr].first; e != kNone; e = doc.vals[e].next) out.push_back(e);
        return true;
    }

    static bool asU32(const Doc &doc, uint32_t idx, uint32_t &out) {
        if (idx == kNone) return false;
        const Val &v = doc.vals[idx];
        if (v.kind != JNum || !std::isfinite(v.num) || v.num < 0.0 || v.num > 4294967295.0) return false;
        uint32_t x = (uint32_t)v.num;
        if ((double)x != v.num) return false;
        out = x;
        return true;
    }

    static bool asF32(const Doc &doc, uint32_t idx, float &out) {
        if (idx == kNone) return false;
        const Val &v = doc.vals[idx];
        if (v.kind != JNum || !std::isfinite(v.num)) return false;
        float x = (float)v.num;
        if (!std::isfinite(x)) return false;
        out = x;
        return true;
    }

    static bool asBool(const Doc &doc, uint32_t idx, bool &out) {
        if (idx == kNone || doc.vals[idx].kind != JBool) return false;
        out = doc.vals[idx].b != 0u;
        return true;
    }

    static bool asStr(const Doc &doc, uint32_t idx, std::string &out) {
        if (idx == kNone || doc.vals[idx].kind != JStr) return false;
        const Val &v = doc.vals[idx];
        if (v.len == 0u) out.clear();
        else out.assign(doc.strs.data() + v.start, v.len);
        return true;
    }

    static bool strEq(const Doc &doc, uint32_t idx, const char *s) {
        if (idx == kNone || doc.vals[idx].kind != JStr) return false;
        const Val &v = doc.vals[idx];
        size_t sl = std::strlen(s);
        return v.len == sl && (sl == 0 || std::memcmp(doc.strs.data() + v.start, s, sl) == 0);
    }

    static bool readFloatArr(const Doc &doc, uint32_t idx, float *out, uint32_t count) {
        if (idx == kNone || doc.vals[idx].kind != JArr || doc.vals[idx].len != count) return false;
        uint32_t k = 0;
        for (uint32_t e = doc.vals[idx].first; e != kNone; e = doc.vals[e].next) {
            if (!asF32(doc, e, out[k++])) return false;
        }
        return k == count;
    }

    static float clamp01(float v) {
        return std::max(0.0f, std::min(1.0f, v));
    }

    static uint16_t readU16(const uint8_t *p) {
        return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
    }

    static uint32_t readU32(const uint8_t *p) {
        return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
    }

    static float readF32(const uint8_t *p) {
        uint32_t u = readU32(p);
        float f = 0.0f;
        std::memcpy(&f, &u, sizeof(f));
        return f;
    }

    struct BufInfo {
        uint32_t byteLength;
        bool isBin;
    };

    struct BvInfo {
        uint32_t offset, length, stride;
        bool hasStride;
    };

    struct AccInfo {
        uint32_t bv, byteOffset, compType, compCount, compSize, count;
        bool hasBv, normalized;
    };

    struct PrimData {
        int mat;
        std::vector<float> p, n, uv;
        std::vector<uint32_t> i;
    };

    struct NodeData {
        std::string name;
        uint32_t mesh;
        bool hasMesh;
        float local[16];
        std::vector<uint32_t> children;
    };

    static void matIdentity(float m[16]) {
        std::memset(m, 0, sizeof(float) * 16u);
        m[0] = m[5] = m[10] = m[15] = 1.0f;
    }

    static bool matMul(const float a[16], const float b[16], float out[16]) {
        for (int c = 0; c < 4; ++c) {
            for (int r = 0; r < 4; ++r) {
                float s = a[0 * 4 + r] * b[c * 4 + 0] +
                          a[1 * 4 + r] * b[c * 4 + 1] +
                          a[2 * 4 + r] * b[c * 4 + 2] +
                          a[3 * 4 + r] * b[c * 4 + 3];
                if (!std::isfinite(s)) return false;
                out[c * 4 + r] = s;
            }
        }
        return true;
    }

    static bool trsToMat(const float t[3], const float r[4], const float s[3], float m[16]) {
        double qx = r[0], qy = r[1], qz = r[2], qw = r[3];
        double qlen2 = qx * qx + qy * qy + qz * qz + qw * qw;
        if (!std::isfinite(qlen2) || qlen2 <= 1e-24) return false;
        double inv = 1.0 / std::sqrt(qlen2);
        qx *= inv; qy *= inv; qz *= inv; qw *= inv;

        double xx = qx * qx, yy = qy * qy, zz = qz * qz;
        double xy = qx * qy, xz = qx * qz, yz = qy * qz;
        double wx = qw * qx, wy = qw * qy, wz = qw * qz;

        double sx = s[0], sy = s[1], sz = s[2];
        m[0]  = (float)((1.0 - 2.0 * (yy + zz)) * sx);
        m[1]  = (float)((2.0 * (xy + wz)) * sx);
        m[2]  = (float)((2.0 * (xz - wy)) * sx);
        m[3]  = 0.0f;

        m[4]  = (float)((2.0 * (xy - wz)) * sy);
        m[5]  = (float)((1.0 - 2.0 * (xx + zz)) * sy);
        m[6]  = (float)((2.0 * (yz + wx)) * sy);
        m[7]  = 0.0f;

        m[8]  = (float)((2.0 * (xz + wy)) * sz);
        m[9]  = (float)((2.0 * (yz - wx)) * sz);
        m[10] = (float)((1.0 - 2.0 * (xx + yy)) * sz);
        m[11] = 0.0f;

        m[12] = t[0];
        m[13] = t[1];
        m[14] = t[2];
        m[15] = 1.0f;

        for (int k = 0; k < 16; ++k) {
            if (!std::isfinite(m[k])) return false;
        }
        return true;
    }

    // Inverse-transpose of upper-left 3x3 preserves normal orthogonality under non-uniform/negative scale.
    static void computeNormalMat(const float m[16], float nm[9]) {
        double a00 = m[0], a01 = m[4], a02 = m[8];
        double a10 = m[1], a11 = m[5], a12 = m[9];
        double a20 = m[2], a21 = m[6], a22 = m[10];

        double c00 =  (a11 * a22 - a12 * a21);
        double c01 = -(a10 * a22 - a12 * a20);
        double c02 =  (a10 * a21 - a11 * a20);
        double c10 = -(a01 * a22 - a02 * a21);
        double c11 =  (a00 * a22 - a02 * a20);
        double c12 = -(a00 * a21 - a01 * a20);
        double c20 =  (a01 * a12 - a02 * a11);
        double c21 = -(a00 * a12 - a02 * a10);
        double c22 =  (a00 * a11 - a01 * a10);

        double det = a00 * c00 + a01 * c01 + a02 * c02;
        if (std::isfinite(det) && std::fabs(det) > 1e-24) {
            double inv = 1.0 / det;
            double cand[9] = {
                c00 * inv, c01 * inv, c02 * inv,
                c10 * inv, c11 * inv, c12 * inv,
                c20 * inv, c21 * inv, c22 * inv
            };
            bool ok = true;
            for (int k = 0; k < 9; ++k) {
                if (!std::isfinite((float)cand[k])) { ok = false; break; }
            }
            if (ok) {
                for (int k = 0; k < 9; ++k) nm[k] = (float)cand[k];
                return;
            }
        }
        nm[0] = m[0]; nm[1] = m[4]; nm[2] = m[8];
        nm[3] = m[1]; nm[4] = m[5]; nm[5] = m[9];
        nm[6] = m[2]; nm[7] = m[6]; nm[8] = m[10];
    }

    static bool resolveAccessor(const AccInfo &acc, const std::vector<BvInfo> &bvs,
                                size_t binLen, bool forbidStride,
                                size_t &outBase, size_t &outStride) {
        if (!acc.hasBv || acc.bv >= bvs.size() || acc.count == 0u) return false;
        const BvInfo &bv = bvs[acc.bv];
        if (forbidStride && bv.hasStride) return false;
        uint32_t elemSize = acc.compSize * acc.compCount;
        uint32_t stride = bv.hasStride ? bv.stride : elemSize;
        if (stride < elemSize || acc.byteOffset > bv.length) return false;
        uint64_t span = (uint64_t)(acc.count - 1u) * (uint64_t)stride + (uint64_t)elemSize;
        uint64_t lastRel = (uint64_t)acc.byteOffset + span;
        if (lastRel > (uint64_t)bv.length) return false;
        uint64_t absBase = (uint64_t)bv.offset + (uint64_t)acc.byteOffset;
        if (absBase + span > (uint64_t)binLen) return false;
        outBase = (size_t)absBase;
        outStride = (size_t)stride;
        return true;
    }

    static bool emitNode(uint32_t idx, const float parent[16], uint32_t depth,
                         const std::vector<NodeData> &nodes,
                         const std::vector<std::vector<PrimData>> &meshes,
                         std::vector<uint8_t> &state,
                         std::vector<GlbMesh> &outMeshes) {
        if (depth > kMaxNodeDepth || idx >= nodes.size()) return false;
        if (state[idx] != 0u) return false;
        state[idx] = 1u;

        const NodeData &nd = nodes[idx];
        float world[16];
        if (!matMul(parent, nd.local, world)) return false;

        if (nd.hasMesh) {
            float nm[9];
            computeNormalMat(world, nm);
            const std::vector<PrimData> &prims = meshes[nd.mesh];
            for (size_t pi = 0; pi < prims.size(); ++pi) {
                const PrimData &pr = prims[pi];
                GlbMesh gm;
                gm.node = nd.name;
                gm.mat = pr.mat;
                gm.i = pr.i;
                gm.uv = pr.uv;

                size_t pn = pr.p.size();
                gm.p.resize(pn);
                for (size_t v = 0; v < pn; v += 3u) {
                    float x = pr.p[v], y = pr.p[v + 1u], z = pr.p[v + 2u];
                    float tx = world[0] * x + world[4] * y + world[8]  * z + world[12];
                    float ty = world[1] * x + world[5] * y + world[9]  * z + world[13];
                    float tz = world[2] * x + world[6] * y + world[10] * z + world[14];
                    if (!std::isfinite(tx) || !std::isfinite(ty) || !std::isfinite(tz)) return false;
                    gm.p[v] = tx;
                    gm.p[v + 1u] = ty;
                    gm.p[v + 2u] = tz;
                }

                size_t nn = pr.n.size();
                if (nn > 0u) {
                    gm.n.resize(nn);
                    for (size_t v = 0; v < nn; v += 3u) {
                        float x = pr.n[v], y = pr.n[v + 1u], z = pr.n[v + 2u];
                        float tx = nm[0] * x + nm[1] * y + nm[2] * z;
                        float ty = nm[3] * x + nm[4] * y + nm[5] * z;
                        float tz = nm[6] * x + nm[7] * y + nm[8] * z;
                        float len2 = tx * tx + ty * ty + tz * tz;
                        if (!std::isfinite(len2)) return false;
                        if (len2 > 1e-24f) {
                            float inv = 1.0f / std::sqrt(len2);
                            gm.n[v] = tx * inv;
                            gm.n[v + 1u] = ty * inv;
                            gm.n[v + 2u] = tz * inv;
                        } else {
                            gm.n[v] = 0.0f;
                            gm.n[v + 1u] = 0.0f;
                            gm.n[v + 2u] = 0.0f;
                        }
                    }
                }
                outMeshes.push_back(gm);
            }
        }

        for (size_t c = 0; c < nd.children.size(); ++c) {
            if (!emitNode(nd.children[c], world, depth + 1u, nodes, meshes, state, outMeshes)) {
                return false;
            }
        }
        state[idx] = 2u;
        return true;
    }

    static bool read(const uint8_t *d, size_t n,
                     std::vector<GlbMesh> &outMeshes,
                     std::vector<GlbMat> &outMats) {
        if (!d || n < 12u) return false;
        uint32_t magic = readU32(d);
        uint32_t version = readU32(d + 4u);
        uint32_t totalLen = readU32(d + 8u);
        if (magic != kMagicGlb || version != 2u || totalLen < 12u || totalLen != n) return false;

        const uint8_t *jsonPtr = nullptr, *binPtr = nullptr;
        size_t jsonLen = 0u, binLen = 0u;
        bool hasJson = false, hasBin = false;

        size_t pos = 12u;
        while (pos < (size_t)totalLen) {
            if ((size_t)totalLen - pos < 8u) return false;
            uint32_t chunkLen = readU32(d + pos);
            uint32_t chunkType = readU32(d + pos + 4u);
            pos += 8u;
            if ((size_t)chunkLen > (size_t)totalLen - pos) return false;
            if (!hasJson) {
                if (chunkType != kChunkJson) return false;
                jsonPtr = d + pos;
                jsonLen = chunkLen;
                hasJson = true;
            } else if (chunkType == kChunkJson) {
                return false;
            } else if (chunkType == kChunkBin) {
                if (hasBin) return false;
                binPtr = d + pos;
                binLen = chunkLen;
                hasBin = true;
            }
            pos += chunkLen;
        }
        if (!hasJson) return false;

        Doc doc;
        if (!parseJson(jsonPtr, jsonLen, doc)) return false;

        std::vector<uint32_t> arr;

        // Buffers
        std::vector<BufInfo> bufs;
        if (!buildArr(doc, objGet(doc, doc.root, "buffers"), arr)) return false;
        bufs.reserve(arr.size());
        for (size_t k = 0; k < arr.size(); ++k) {
            uint32_t o = arr[k];
            if (doc.vals[o].kind != JObj) return false;
            uint32_t byteLen = 0;
            if (!asU32(doc, objGet(doc, o, "byteLength"), byteLen)) return false;
            uint32_t uri = objGet(doc, o, "uri");
            bool isBin = false;
            if (uri == kNone) {
                if (k != 0u || !hasBin || (size_t)byteLen > binLen) return false;
                isBin = true;
            } else if (doc.vals[uri].kind != JStr) {
                return false;
            }
            bufs.push_back(BufInfo{byteLen, isBin});
        }

        // BufferViews
        std::vector<BvInfo> bvs;
        if (!buildArr(doc, objGet(doc, doc.root, "bufferViews"), arr)) return false;
        bvs.reserve(arr.size());
        for (size_t k = 0; k < arr.size(); ++k) {
            uint32_t o = arr[k];
            if (doc.vals[o].kind != JObj) return false;
            uint32_t bi = 0, byteLen = 0, byteOff = 0, stride = 0;
            if (!asU32(doc, objGet(doc, o, "buffer"), bi) || bi >= bufs.size() || !bufs[bi].isBin) return false;
            if (!asU32(doc, objGet(doc, o, "byteLength"), byteLen)) return false;
            uint32_t offIdx = objGet(doc, o, "byteOffset");
            if (offIdx != kNone && !asU32(doc, offIdx, byteOff)) return false;
            if ((uint64_t)byteOff + (uint64_t)byteLen > (uint64_t)bufs[bi].byteLength) return false;
            if ((uint64_t)byteOff + (uint64_t)byteLen > (uint64_t)binLen) return false;
            bool hasStride = false;
            uint32_t stIdx = objGet(doc, o, "byteStride");
            if (stIdx != kNone) {
                if (!asU32(doc, stIdx, stride) || stride < 4u || stride > 252u || (stride & 3u) != 0u) {
                    return false;
                }
                hasStride = true;
            }
            bvs.push_back(BvInfo{byteOff, byteLen, stride, hasStride});
        }

        // Accessors
        std::vector<AccInfo> accs;
        if (!buildArr(doc, objGet(doc, doc.root, "accessors"), arr)) return false;
        accs.reserve(arr.size());
        for (size_t k = 0; k < arr.size(); ++k) {
            uint32_t o = arr[k];
            if (doc.vals[o].kind != JObj) return false;
            if (objGet(doc, o, "sparse") != kNone) return false;
            AccInfo ai{0u, 0u, 0u, 0u, 0u, 0u, false, false};
            uint32_t bvIdx = objGet(doc, o, "bufferView");
            if (bvIdx != kNone) {
                if (!asU32(doc, bvIdx, ai.bv) || ai.bv >= bvs.size()) return false;
                ai.hasBv = true;
            }
            uint32_t offIdx = objGet(doc, o, "byteOffset");
            if (offIdx != kNone && !asU32(doc, offIdx, ai.byteOffset)) return false;
            if (!asU32(doc, objGet(doc, o, "componentType"), ai.compType)) return false;
            switch (ai.compType) {
                case 5120u: case 5121u: ai.compSize = 1u; break;
                case 5122u: case 5123u: ai.compSize = 2u; break;
                case 5125u: case 5126u: ai.compSize = 4u; break;
                default: return false;
            }
            uint32_t typeIdx = objGet(doc, o, "type");
            if (strEq(doc, typeIdx, "SCALAR")) ai.compCount = 1u;
            else if (strEq(doc, typeIdx, "VEC2")) ai.compCount = 2u;
            else if (strEq(doc, typeIdx, "VEC3")) ai.compCount = 3u;
            else if (strEq(doc, typeIdx, "VEC4")) ai.compCount = 4u;
            else if (strEq(doc, typeIdx, "MAT2")) ai.compCount = 4u;
            else if (strEq(doc, typeIdx, "MAT3")) ai.compCount = 9u;
            else if (strEq(doc, typeIdx, "MAT4")) ai.compCount = 16u;
            else return false;
            if (!asU32(doc, objGet(doc, o, "count"), ai.count) || ai.count == 0u) return false;
            uint32_t normIdx = objGet(doc, o, "normalized");
            if (normIdx != kNone && !asBool(doc, normIdx, ai.normalized)) return false;
            accs.push_back(ai);
        }

        // Materials (including KHR_materials_clearcoat)
        if (!buildArr(doc, objGet(doc, doc.root, "materials"), arr)) return false;
        outMats.reserve(arr.size());
        for (size_t k = 0; k < arr.size(); ++k) {
            uint32_t o = arr[k];
            if (doc.vals[o].kind != JObj) return false;
            GlbMat mat;
            mat.col[0] = mat.col[1] = mat.col[2] = mat.col[3] = 1.0f;
            mat.metal = 1.0f;
            mat.rough = 1.0f;
            mat.coat = 0.0f;

            uint32_t nmIdx = objGet(doc, o, "name");
            if (nmIdx != kNone && !asStr(doc, nmIdx, mat.name)) return false;

            uint32_t pbr = objGet(doc, o, "pbrMetallicRoughness");
            if (pbr != kNone) {
                if (doc.vals[pbr].kind != JObj) return false;
                uint32_t bc = objGet(doc, pbr, "baseColorFactor");
                if (bc != kNone) {
                    if (!readFloatArr(doc, bc, mat.col, 4u)) return false;
                    for (int c = 0; c < 4; ++c) mat.col[c] = clamp01(mat.col[c]);
                }
                uint32_t mf = objGet(doc, pbr, "metallicFactor");
                if (mf != kNone) {
                    if (!asF32(doc, mf, mat.metal)) return false;
                    mat.metal = clamp01(mat.metal);
                }
                uint32_t rf = objGet(doc, pbr, "roughnessFactor");
                if (rf != kNone) {
                    if (!asF32(doc, rf, mat.rough)) return false;
                    mat.rough = clamp01(mat.rough);
                }
            }

            uint32_t ext = objGet(doc, o, "extensions");
            if (ext != kNone) {
                if (doc.vals[ext].kind != JObj) return false;
                uint32_t cc = objGet(doc, ext, "KHR_materials_clearcoat");
                if (cc != kNone) {
                    if (doc.vals[cc].kind != JObj) return false;
                    uint32_t cf = objGet(doc, cc, "clearcoatFactor");
                    if (cf != kNone) {
                        if (!asF32(doc, cf, mat.coat)) return false;
                        mat.coat = clamp01(mat.coat);
                    }
                }
            }
            outMats.push_back(mat);
        }

        // Meshes
        std::vector<uint32_t> primArr;
        std::vector<std::vector<PrimData>> meshes;
        if (!buildArr(doc, objGet(doc, doc.root, "meshes"), arr)) return false;
        meshes.resize(arr.size());
        for (size_t mk = 0; mk < arr.size(); ++mk) {
            uint32_t mo = arr[mk];
            if (doc.vals[mo].kind != JObj) return false;
            uint32_t primsIdx = objGet(doc, mo, "primitives");
            if (primsIdx == kNone || !buildArr(doc, primsIdx, primArr)) return false;
            meshes[mk].reserve(primArr.size());

            for (size_t pk = 0; pk < primArr.size(); ++pk) {
                uint32_t po = primArr[pk];
                if (doc.vals[po].kind != JObj) return false;
                uint32_t mode = 4u;
                uint32_t modeIdx = objGet(doc, po, "mode");
                if (modeIdx != kNone && (!asU32(doc, modeIdx, mode) || mode > 6u)) return false;
                if (mode != 4u) continue;

                uint32_t attrs = objGet(doc, po, "attributes");
                if (attrs == kNone || doc.vals[attrs].kind != JObj) return false;

                uint32_t posAccIdx = 0u;
                if (!asU32(doc, objGet(doc, attrs, "POSITION"), posAccIdx) || posAccIdx >= accs.size()) {
                    return false;
                }
                const AccInfo &posAcc = accs[posAccIdx];
                if (posAcc.compCount != 3u || posAcc.compType != 5126u) return false;
                size_t posBase = 0u, posStride = 0u;
                if (!resolveAccessor(posAcc, bvs, binLen, false, posBase, posStride)) return false;

                PrimData pd;
                pd.mat = -1;
                uint32_t matIdxNode = objGet(doc, po, "material");
                if (matIdxNode != kNone) {
                    uint32_t mi = 0u;
                    if (!asU32(doc, matIdxNode, mi) || mi >= outMats.size()) return false;
                    pd.mat = (int)mi;
                }

                uint32_t vCount = posAcc.count;
                pd.p.resize((size_t)vCount * 3u);
                for (uint32_t v = 0u; v < vCount; ++v) {
                    size_t off = posBase + (size_t)v * posStride;
                    float x = readF32(binPtr + off);
                    float y = readF32(binPtr + off + 4u);
                    float z = readF32(binPtr + off + 8u);
                    if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z)) return false;
                    pd.p[(size_t)v * 3u] = x;
                    pd.p[(size_t)v * 3u + 1u] = y;
                    pd.p[(size_t)v * 3u + 2u] = z;
                }

                uint32_t nrmNode = objGet(doc, attrs, "NORMAL");
                if (nrmNode != kNone) {
                    uint32_t nrmAccIdx = 0u;
                    if (!asU32(doc, nrmNode, nrmAccIdx) || nrmAccIdx >= accs.size()) return false;
                    const AccInfo &nrmAcc = accs[nrmAccIdx];
                    if (nrmAcc.compCount != 3u || nrmAcc.compType != 5126u || nrmAcc.count != vCount) return false;
                    size_t nrmBase = 0u, nrmStride = 0u;
                    if (!resolveAccessor(nrmAcc, bvs, binLen, false, nrmBase, nrmStride)) return false;
                    pd.n.resize((size_t)vCount * 3u);
                    for (uint32_t v = 0u; v < vCount; ++v) {
                        size_t off = nrmBase + (size_t)v * nrmStride;
                        float x = readF32(binPtr + off);
                        float y = readF32(binPtr + off + 4u);
                        float z = readF32(binPtr + off + 8u);
                        if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z)) return false;
                        pd.n[(size_t)v * 3u] = x;
                        pd.n[(size_t)v * 3u + 1u] = y;
                        pd.n[(size_t)v * 3u + 2u] = z;
                    }
                }

                uint32_t uvNode = objGet(doc, attrs, "TEXCOORD_0");
                if (uvNode != kNone) {
                    uint32_t uvAccIdx = 0u;
                    if (!asU32(doc, uvNode, uvAccIdx) || uvAccIdx >= accs.size()) return false;
                    const AccInfo &uvAcc = accs[uvAccIdx];
                    if (uvAcc.compCount != 2u || uvAcc.count != vCount) return false;
                    bool okType = (uvAcc.compType == 5126u) ||
                                  (uvAcc.normalized && (uvAcc.compType == 5121u || uvAcc.compType == 5123u));
                    if (!okType) return false;
                    size_t uvBase = 0u, uvStride = 0u;
                    if (!resolveAccessor(uvAcc, bvs, binLen, false, uvBase, uvStride)) return false;
                    pd.uv.resize((size_t)vCount * 2u);
                    for (uint32_t v = 0u; v < vCount; ++v) {
                        size_t off = uvBase + (size_t)v * uvStride;
                        float u = 0.0f, w = 0.0f;
                        if (uvAcc.compType == 5126u) {
                            u = readF32(binPtr + off);
                            w = readF32(binPtr + off + 4u);
                        } else if (uvAcc.compType == 5121u) {
                            u = (float)binPtr[off] / 255.0f;
                            w = (float)binPtr[off + 1u] / 255.0f;
                        } else {
                            u = (float)readU16(binPtr + off) / 65535.0f;
                            w = (float)readU16(binPtr + off + 2u) / 65535.0f;
                        }
                        if (!std::isfinite(u) || !std::isfinite(w)) return false;
                        pd.uv[(size_t)v * 2u] = u;
                        pd.uv[(size_t)v * 2u + 1u] = w;
                    }
                }

                uint32_t idxNode = objGet(doc, po, "indices");
                if (idxNode != kNone) {
                    uint32_t idxAccIdx = 0u;
                    if (!asU32(doc, idxNode, idxAccIdx) || idxAccIdx >= accs.size()) return false;
                    const AccInfo &idxAcc = accs[idxAccIdx];
                    if (idxAcc.compCount != 1u || (idxAcc.count % 3u) != 0u) return false;
                    if (idxAcc.compType != 5121u && idxAcc.compType != 5123u && idxAcc.compType != 5125u) {
                        return false;
                    }
                    size_t idxBase = 0u, idxStride = 0u;
                    if (!resolveAccessor(idxAcc, bvs, binLen, true, idxBase, idxStride)) return false;
                    pd.i.resize(idxAcc.count);
                    for (uint32_t k = 0u; k < idxAcc.count; ++k) {
                        size_t off = idxBase + (size_t)k * idxStride;
                        uint32_t iv = 0u;
                        if (idxAcc.compType == 5121u) iv = binPtr[off];
                        else if (idxAcc.compType == 5123u) iv = readU16(binPtr + off);
                        else iv = readU32(binPtr + off);
                        if (iv >= vCount) return false;
                        pd.i[k] = iv;
                    }
                } else {
                    if ((vCount % 3u) != 0u) return false;
                    pd.i.resize(vCount);
                    for (uint32_t k = 0u; k < vCount; ++k) pd.i[k] = k;
                }

                meshes[mk].push_back(pd);
            }
        }

        // Nodes
        std::vector<NodeData> nodes;
        if (!buildArr(doc, objGet(doc, doc.root, "nodes"), arr)) return false;
        nodes.resize(arr.size());
        std::vector<uint32_t> parentCount(arr.size(), 0u);
        std::vector<uint32_t> childArr;
        for (size_t nk = 0; nk < arr.size(); ++nk) {
            uint32_t no = arr[nk];
            if (doc.vals[no].kind != JObj) return false;
            NodeData &nd = nodes[nk];
            nd.mesh = 0u;
            nd.hasMesh = false;
            matIdentity(nd.local);

            uint32_t nmIdx = objGet(doc, no, "name");
            if (nmIdx != kNone && !asStr(doc, nmIdx, nd.name)) return false;

            uint32_t meshIdx = objGet(doc, no, "mesh");
            if (meshIdx != kNone) {
                if (!asU32(doc, meshIdx, nd.mesh) || nd.mesh >= meshes.size()) return false;
                nd.hasMesh = true;
            }

            uint32_t matIdx = objGet(doc, no, "matrix");
            uint32_t tIdx = objGet(doc, no, "translation");
            uint32_t rIdx = objGet(doc, no, "rotation");
            uint32_t sIdx = objGet(doc, no, "scale");
            if (matIdx != kNone && (tIdx != kNone || rIdx != kNone || sIdx != kNone)) return false;
            if (matIdx != kNone) {
                if (!readFloatArr(doc, matIdx, nd.local, 16u)) return false;
            } else {
                float t[3] = {0.0f, 0.0f, 0.0f};
                float r[4] = {0.0f, 0.0f, 0.0f, 1.0f};
                float s[3] = {1.0f, 1.0f, 1.0f};
                if (tIdx != kNone && !readFloatArr(doc, tIdx, t, 3u)) return false;
                if (rIdx != kNone && !readFloatArr(doc, rIdx, r, 4u)) return false;
                if (sIdx != kNone && !readFloatArr(doc, sIdx, s, 3u)) return false;
                if (!trsToMat(t, r, s, nd.local)) return false;
            }

            if (!buildArr(doc, objGet(doc, no, "children"), childArr)) return false;
            nd.children.reserve(childArr.size());
            for (size_t ck = 0; ck < childArr.size(); ++ck) {
                uint32_t ci = 0u;
                if (!asU32(doc, childArr[ck], ci) || ci >= nodes.size()) return false;
                if (++parentCount[ci] > 1u) return false;
                nd.children.push_back(ci);
            }
        }

        // Scenes traversal
        std::vector<uint32_t> roots;
        uint32_t scenesIdx = objGet(doc, doc.root, "scenes");
        if (scenesIdx != kNone) {
            if (!buildArr(doc, scenesIdx, arr)) return false;
            uint32_t sceneDef = objGet(doc, doc.root, "scene");
            uint32_t active = 0u;
            if (sceneDef != kNone) {
                if (!asU32(doc, sceneDef, active) || active >= arr.size()) return false;
            }
            if (!arr.empty()) {
                uint32_t so = arr[active];
                if (doc.vals[so].kind != JObj) return false;
                if (!buildArr(doc, objGet(doc, so, "nodes"), childArr)) return false;
                roots.reserve(childArr.size());
                for (size_t rk = 0; rk < childArr.size(); ++rk) {
                    uint32_t ri = 0u;
                    if (!asU32(doc, childArr[rk], ri) || ri >= nodes.size()) return false;
                    roots.push_back(ri);
                }
            }
        } else {
            for (size_t nk = 0; nk < nodes.size(); ++nk) {
                if (parentCount[nk] == 0u) roots.push_back((uint32_t)nk);
            }
        }

        float identity[16];
        matIdentity(identity);
        std::vector<uint8_t> state(nodes.size(), 0u);
        for (size_t rk = 0; rk < roots.size(); ++rk) {
            if (!emitNode(roots[rk], identity, 0u, nodes, meshes, state, outMeshes)) return false;
        }
        return true;
    }

    static void pushU32(std::vector<uint8_t> &buf, uint32_t v) {
        buf.push_back((uint8_t)(v & 0xFFu));
        buf.push_back((uint8_t)((v >> 8) & 0xFFu));
        buf.push_back((uint8_t)((v >> 16) & 0xFFu));
        buf.push_back((uint8_t)((v >> 24) & 0xFFu));
    }

    static void pushU16(std::vector<uint8_t> &buf, uint16_t v) {
        buf.push_back((uint8_t)(v & 0xFFu));
        buf.push_back((uint8_t)((v >> 8) & 0xFFu));
    }

    static void pushF32(std::vector<uint8_t> &buf, float f) {
        uint32_t u = 0u;
        std::memcpy(&u, &f, sizeof(u));
        pushU32(buf, u);
    }

    static void padTo4(std::vector<uint8_t> &buf, uint8_t fill) {
        while ((buf.size() & 3u) != 0u) buf.push_back(fill);
    }

    static std::vector<uint8_t> buildGlb(const std::string &jsonIn, const std::vector<uint8_t> *binIn) {
        std::vector<uint8_t> json(jsonIn.begin(), jsonIn.end());
        padTo4(json, 0x20u);
        std::vector<uint8_t> bin;
        if (binIn) {
            bin = *binIn;
            padTo4(bin, 0x00u);
        }
        uint32_t total = 12u + 8u + (uint32_t)json.size() + (binIn ? (8u + (uint32_t)bin.size()) : 0u);
        std::vector<uint8_t> out;
        out.reserve(total);
        pushU32(out, kMagicGlb);
        pushU32(out, 2u);
        pushU32(out, total);
        pushU32(out, (uint32_t)json.size());
        pushU32(out, kChunkJson);
        out.insert(out.end(), json.begin(), json.end());
        if (binIn) {
            pushU32(out, (uint32_t)bin.size());
            pushU32(out, kChunkBin);
            out.insert(out.end(), bin.begin(), bin.end());
        }
        return out;
    }

    static bool nearF(float a, float b, float eps = 1e-4f) {
        return std::fabs(a - b) < eps;
    }
};

static bool glbRead(const uint8_t *d, size_t n, std::vector<GlbMesh> &outMeshes, std::vector<GlbMat> &outMats) {
    outMeshes.clear();
    outMats.clear();
    if (!GlbReader::read(d, n, outMeshes, outMats)) {
        outMeshes.clear();
        outMats.clear();
        return false;
    }
    return true;
}

static bool glb_test() {
    std::vector<GlbMesh> meshes;
    std::vector<GlbMat> mats;

    // 1. Valid hierarchy: TRS + anisotropic normal transform + byteStride + 8/16/32-bit indices + clearcoat.
    std::vector<uint8_t> bin;
    // bv0: positions with byteStride 16 (3 verts * 16 = 48 bytes)
    uint32_t offPosStride = (uint32_t)bin.size();
    const float p0[3][3] = {{0.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}};
    for (int v = 0; v < 3; ++v) {
        GlbReader::pushF32(bin, p0[v][0]);
        GlbReader::pushF32(bin, p0[v][1]);
        GlbReader::pushF32(bin, p0[v][2]);
        GlbReader::pushU32(bin, 0xDEADBEEFu);
    }
    // bv1: normals tightly packed (3 * 12 = 36 bytes), tilted (1,1,0)/sqrt(2) to verify inverse-transpose.
    uint32_t offNrm = (uint32_t)bin.size();
    float invSqrt2 = 0.70710678f;
    for (int v = 0; v < 3; ++v) {
        GlbReader::pushF32(bin, invSqrt2);
        GlbReader::pushF32(bin, invSqrt2);
        GlbReader::pushF32(bin, 0.0f);
    }
    // bv2: UVs tightly packed (3 * 8 = 24 bytes)
    uint32_t offUv = (uint32_t)bin.size();
    GlbReader::pushF32(bin, 0.0f); GlbReader::pushF32(bin, 0.0f);
    GlbReader::pushF32(bin, 1.0f); GlbReader::pushF32(bin, 0.25f);
    GlbReader::pushF32(bin, 0.5f); GlbReader::pushF32(bin, 1.0f);
    // bv3: 8-bit indices (3 bytes) + 1 byte pad
    uint32_t offIdx8 = (uint32_t)bin.size();
    bin.push_back(0u); bin.push_back(1u); bin.push_back(2u);
    GlbReader::padTo4(bin, 0u);
    // bv4: 16-bit indices (6 bytes) + 2 byte pad
    uint32_t offIdx16 = (uint32_t)bin.size();
    GlbReader::pushU16(bin, 2u); GlbReader::pushU16(bin, 1u); GlbReader::pushU16(bin, 0u);
    GlbReader::padTo4(bin, 0u);
    // bv5: 32-bit indices (12 bytes)
    uint32_t offIdx32 = (uint32_t)bin.size();
    GlbReader::pushU32(bin, 0u); GlbReader::pushU32(bin, 2u); GlbReader::pushU32(bin, 1u);

    std::string json =
        "{\"asset\":{\"version\":\"2.0\"},"
        "\"buffers\":[{\"byteLength\":" + std::to_string(bin.size()) + "}],"
        "\"bufferViews\":["
        "{\"buffer\":0,\"byteOffset\":" + std::to_string(offPosStride) + ",\"byteLength\":48,\"byteStride\":16},"
        "{\"buffer\":0,\"byteOffset\":" + std::to_string(offNrm) + ",\"byteLength\":36},"
        "{\"buffer\":0,\"byteOffset\":" + std::to_string(offUv) + ",\"byteLength\":24},"
        "{\"buffer\":0,\"byteOffset\":" + std::to_string(offIdx8) + ",\"byteLength\":3},"
        "{\"buffer\":0,\"byteOffset\":" + std::to_string(offIdx16) + ",\"byteLength\":6},"
        "{\"buffer\":0,\"byteOffset\":" + std::to_string(offIdx32) + ",\"byteLength\":12}],"
        "\"accessors\":["
        "{\"bufferView\":0,\"componentType\":5126,\"count\":3,\"type\":\"VEC3\"},"
        "{\"bufferView\":1,\"componentType\":5126,\"count\":3,\"type\":\"VEC3\"},"
        "{\"bufferView\":2,\"componentType\":5126,\"count\":3,\"type\":\"VEC2\"},"
        "{\"bufferView\":3,\"componentType\":5121,\"count\":3,\"type\":\"SCALAR\"},"
        "{\"bufferView\":4,\"componentType\":5123,\"count\":3,\"type\":\"SCALAR\"},"
        "{\"bufferView\":5,\"componentType\":5125,\"count\":3,\"type\":\"SCALAR\"}],"
        "\"materials\":["
        "{\"name\":\"Paint\",\"pbrMetallicRoughness\":{\"baseColorFactor\":[0.2,0.4,0.8,1.0],\"metallicFactor\":0.5,\"roughnessFactor\":0.25},\"extensions\":{\"KHR_materials_clearcoat\":{\"clearcoatFactor\":0.9}}},"
        "{\"name\":\"Plain\"}],"
        "\"meshes\":["
        "{\"primitives\":[{\"attributes\":{\"POSITION\":0,\"NORMAL\":1,\"TEXCOORD_0\":2},\"indices\":3,\"material\":0}]},"
        "{\"primitives\":[{\"attributes\":{\"POSITION\":0},\"indices\":4,\"material\":1}]},"
        "{\"primitives\":[{\"attributes\":{\"POSITION\":0},\"indices\":5}]}],"
        "\"nodes\":["
        "{\"name\":\"Root\",\"translation\":[10,0,0],\"rotation\":[0,0,0.70710678,0.70710678],\"children\":[1,2,3]},"
        "{\"name\":\"Tri8\",\"scale\":[2,1,1],\"mesh\":0},"
        "{\"name\":\"Tri16\",\"matrix\":[1,0,0,0,0,1,0,0,0,0,1,0,0,0,5,1],\"mesh\":1},"
        "{\"name\":\"Tri32\",\"mesh\":2}],"
        "\"scenes\":[{\"nodes\":[0]}],\"scene\":0}";

    std::vector<uint8_t> glb = GlbReader::buildGlb(json, &bin);
    if (!glbRead(glb.data(), glb.size(), meshes, mats)) return false;
    if (mats.size() != 2u || meshes.size() != 3u) return false;

    if (mats[0].name != "Paint" || !GlbReader::nearF(mats[0].col[0], 0.2f) ||
        !GlbReader::nearF(mats[0].col[1], 0.4f) || !GlbReader::nearF(mats[0].col[2], 0.8f) ||
        !GlbReader::nearF(mats[0].col[3], 1.0f) || !GlbReader::nearF(mats[0].metal, 0.5f) ||
        !GlbReader::nearF(mats[0].rough, 0.25f) || !GlbReader::nearF(mats[0].coat, 0.9f)) {
        return false;
    }
    if (mats[1].name != "Plain" || !GlbReader::nearF(mats[1].col[0], 1.0f) ||
        !GlbReader::nearF(mats[1].metal, 1.0f) || !GlbReader::nearF(mats[1].rough, 1.0f) ||
        !GlbReader::nearF(mats[1].coat, 0.0f)) {
        return false;
    }

    // Tri8: v0=(10,0,0), v1=(10,2,0), v2=(9,0,0), normal=(-2/sqrt(5), 1/sqrt(5), 0).
    const GlbMesh &m0 = meshes[0];
    if (m0.node != "Tri8" || m0.mat != 0 || m0.p.size() != 9u || m0.n.size() != 9u ||
        m0.uv.size() != 6u || m0.i.size() != 3u) return false;
    if (!GlbReader::nearF(m0.p[0], 10.0f) || !GlbReader::nearF(m0.p[1], 0.0f) || !GlbReader::nearF(m0.p[2], 0.0f) ||
        !GlbReader::nearF(m0.p[3], 10.0f) || !GlbReader::nearF(m0.p[4], 2.0f) || !GlbReader::nearF(m0.p[5], 0.0f) ||
        !GlbReader::nearF(m0.p[6], 9.0f)  || !GlbReader::nearF(m0.p[7], 0.0f) || !GlbReader::nearF(m0.p[8], 0.0f)) {
        return false;
    }
    float invSqrt5 = 1.0f / std::sqrt(5.0f);
    if (!GlbReader::nearF(m0.n[0], -2.0f * invSqrt5) ||
        !GlbReader::nearF(m0.n[1],  1.0f * invSqrt5) ||
        !GlbReader::nearF(m0.n[2],  0.0f)) return false;
    if (!GlbReader::nearF(m0.uv[2], 1.0f) || !GlbReader::nearF(m0.uv[3], 0.25f)) return false;
    if (m0.i[0] != 0u || m0.i[1] != 1u || m0.i[2] != 2u) return false;

    // Tri16: matrix translates z=+5, parent rotates +90 deg Z and translates x=+10 -> v1=(10,1,5).
    const GlbMesh &m1 = meshes[1];
    if (m1.node != "Tri16" || m1.mat != 1 || m1.i.size() != 3u ||
        m1.i[0] != 2u || m1.i[1] != 1u || m1.i[2] != 0u) return false;
    if (!GlbReader::nearF(m1.p[3], 10.0f) || !GlbReader::nearF(m1.p[4], 1.0f) || !GlbReader::nearF(m1.p[5], 5.0f)) {
        return false;
    }

    // Tri32: 32-bit indices and missing material (-1).
    const GlbMesh &m2 = meshes[2];
    if (m2.node != "Tri32" || m2.mat != -1 || m2.i.size() != 3u ||
        m2.i[0] != 0u || m2.i[1] != 2u || m2.i[2] != 1u) return false;

    // 2. Edge case 1: null/truncated buffer and minimal empty GLB.
    if (glbRead(nullptr, 0u, meshes, mats)) return false;
    if (glbRead(glb.data(), glb.size() - 1u, meshes, mats)) return false;
    if (!meshes.empty() || !mats.empty()) return false;
    std::vector<uint8_t> emptyGlb = GlbReader::buildGlb("{}", nullptr);
    if (!glbRead(emptyGlb.data(), emptyGlb.size(), meshes, mats)) return false;
    if (!meshes.empty() || !mats.empty()) return false;

    // 3. Edge case 2: out-of-bounds vertex index and bufferView overflow / cycle rejection.
    std::vector<uint8_t> badBin = bin;
    badBin[offIdx8 + 2u] = 3u;
    std::vector<uint8_t> badIdxGlb = GlbReader::buildGlb(json, &badBin);
    if (glbRead(badIdxGlb.data(), badIdxGlb.size(), meshes, mats)) return false;
    if (!meshes.empty() || !mats.empty()) return false;

    std::string overJson =
        "{\"buffers\":[{\"byteLength\":12}],"
        "\"bufferViews\":[{\"buffer\":0,\"byteOffset\":0,\"byteLength\":12,\"byteStride\":16}],"
        "\"accessors\":[{\"bufferView\":0,\"componentType\":5126,\"count\":2,\"type\":\"VEC3\"}],"
        "\"meshes\":[{\"primitives\":[{\"attributes\":{\"POSITION\":0}}]}]}";
    std::vector<uint8_t> tinyBin(12u, 0u);
    std::vector<uint8_t> overGlb = GlbReader::buildGlb(overJson, &tinyBin);
    if (glbRead(overGlb.data(), overGlb.size(), meshes, mats)) return false;

    std::string cycleJson = "{\"nodes\":[{\"children\":[1]},{\"children\":[0]}]}";
    std::vector<uint8_t> cycleGlb = GlbReader::buildGlb(cycleJson, nullptr);
    if (glbRead(cycleGlb.data(), cycleGlb.size(), meshes, mats)) return false;

    return true;
}
