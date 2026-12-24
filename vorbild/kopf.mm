// kopf HEAD.bin ASSETS OUT.png WIDTH HEIGHT SAMPLES [light 0 day 1 neon, turn in degrees, distance mm, aim height mm, half height of the picture at the face mm]
// Grows the hair of a scanned head, strand by strand, and traces its portrait (kopf.metal). HEAD.bin: build/people metal DIR kopf0
#import <Foundation/Foundation.h>
#import <ImageIO/ImageIO.h>
#import <Metal/Metal.h>
#include <algorithm>
#include <random>
#include <simd/simd.h>
#include <vector>
typedef simd_float3 v3;
struct Cam { float eye[4], at[4]; uint32_t w, h, frame, light; };
struct V { float p[3], n[3], uv[2]; };
struct Pic { int w = 0, h = 0; std::vector<uint8_t> px; float at(float u, float v, int c = 0) const { int x = std::clamp(int(u * w), 0, w - 1), y = std::clamp(int(v * h), 0, h - 1); return px[(y * w + x) * 4 + c] / 255.f; } };
static Pic load(NSString *p) {
  CGImageSourceRef s = CGImageSourceCreateWithURL((__bridge CFURLRef)[NSURL fileURLWithPath:p], nil);
  CGImageRef i = s ? CGImageSourceCreateImageAtIndex(s, 0, nil) : nil;
  if (!i) return fprintf(stderr, "cannot read %s\n", p.UTF8String), exit(1), Pic();
  Pic o; o.w = (int)CGImageGetWidth(i), o.h = (int)CGImageGetHeight(i), o.px.resize(o.w * o.h * 4);
  CGContextDrawImage(CGBitmapContextCreate(o.px.data(), o.w, o.h, 8, o.w * 4, CGImageGetColorSpace(i) && CGColorSpaceGetNumberOfComponents(CGImageGetColorSpace(i)) == 3 ? CGImageGetColorSpace(i) : CGColorSpaceCreateDeviceRGB(), kCGImageAlphaNoneSkipLast), CGRectMake(0, 0, o.w, o.h), i);
  return o;
}
static std::mt19937 gen(7);
static float R(float a = 0, float b = 1) { return a + (b - a) * (gen() >> 8) / 16777216.f; }
static v3 dirR() { float z = R(-1, 1), a = R(0, 6.2831853f), r = sqrtf(1 - z * z); return v3{r * cosf(a), r * sinf(a), z}; }
static float sst(float a, float b, float x) { x = std::clamp((x - a) / (b - a), 0.f, 1.f); return x * x * (3 - 2 * x); }
static v3 P(const V &v) { return v3{v.p[0], v.p[1], v.p[2]}; }
static v3 N(const V &v) { return v3{v.n[0], v.n[1], v.n[2]}; }
static v3 flat(v3 a, v3 n) { return a - n * simd_dot(a, n); }
static void round_(std::vector<V> &t, int k) {  // Phong tessellation: every triangle into k x k, bulged to where its normals point
  std::vector<V> o;
  for (size_t i = 0; i + 2 < t.size(); i += 3) {
    auto at = [&](int a, int b) {
      const float u = (float)a / k, v = (float)b / k, w = 1 - u - v; const V *q = &t[i]; V r; v3 p = P(q[0]) * w + P(q[1]) * u + P(q[2]) * v, s{0, 0, 0}; const float c[3] = {w, u, v};
      for (int m = 0; m < 3; m++) s += (p - N(q[m]) * simd_dot(p - P(q[m]), N(q[m]))) * c[m];
      p = p * .3f + s * .7f; v3 n = simd_normalize(N(q[0]) * w + N(q[1]) * u + N(q[2]) * v);
      for (int m = 0; m < 3; m++) r.p[m] = p[m], r.n[m] = n[m];
      for (int m = 0; m < 2; m++) r.uv[m] = q[0].uv[m] * w + q[1].uv[m] * u + q[2].uv[m] * v;
      return r;
    };
    for (int a = 0; a < k; a++) for (int b = 0; a + b < k; b++) { o.push_back(at(a, b)), o.push_back(at(a + 1, b)), o.push_back(at(a, b + 1)); if (a + b + 1 < k) o.push_back(at(a + 1, b)), o.push_back(at(a + 1, b + 1)), o.push_back(at(a, b + 1)); }
  }
  t.swap(o);
}
struct Field {  // signed distance to the skin, on a grid
  static constexpr int G = 76; static constexpr float C = 4; v3 lo{-215, -140, -150}; std::vector<simd_float4> f;
  void make(const std::vector<V> &t) {
    f.resize(G * G * G); const simd_float4 *q; std::vector<simd_float4> p, n; for (size_t i = 0; i < t.size(); i += 17) p.push_back(simd_make_float4(P(t[i]), 0)), n.push_back(simd_make_float4(N(t[i]), 0)); q = p.data(); const size_t m = p.size(); auto *ff = f.data(); auto *nn = n.data(); const v3 l = lo;
    dispatch_apply(G * G, DISPATCH_APPLY_AUTO, ^(size_t j) { for (int x = 0; x < G; x++) { const v3 a = l + v3{(float)x, float(j % G), float(j / G)} * C; float b = 1e9f; size_t at = 0; for (size_t i = 0; i < m; i++) { const float d = simd_length_squared(a - q[i].xyz); if (d < b) b = d, at = i; } ff[j * G + x] = simd_make_float4(nn[at].xyz, simd_dot(a - q[at].xyz, nn[at].xyz)); } });
  }
  simd_float4 at(v3 p) const { v3 a = simd_clamp((p - lo) / C, v3{0, 0, 0}, v3{G - 1.01f, G - 1.01f, G - 1.01f}); const int x = a.x, y = a.y, z = a.z; const float u = a.x - x, v = a.y - y, w = a.z - z; simd_float4 s{0, 0, 0, 0}; for (int k = 0; k < 8; k++) s += f[((z + (k >> 2)) * G + y + (k >> 1 & 1)) * G + x + (k & 1)] * ((k & 1 ? u : 1 - u) * (k & 2 ? v : 1 - v) * (k & 4 ? w : 1 - w)); return s; }
};
struct Hairs { std::vector<simd_float4> cp; std::vector<uint32_t> ix; void add(const v3 *p, int n, float r) { for (int i = 0; i <= n; i++) { if (i < n) ix.push_back((uint32_t)cp.size()); cp.push_back(simd_make_float4(p[i], r * (i > n * 2 / 3 ? 1 - .8f * (i - n * 2 / 3.f) / (n / 3.f) : 1))); } } };
static float scalp(float u, float v) { const float dv = fabsf(v - .4925f); return u > .525f ? 0 : sst(.226f, .196f, u - .105f * sst(.075f, .185f, dv)) * (1 - sst(.215f, .235f, dv) * (u > .27f)) * sst(.042f, .056f, simd_length(simd_float2{u - .300f, dv - .200f})); }  // the hairline of the game's own faces
static float beard(float u, float v) { const float dv = fabsf(v - .4925f); if (u > .525f) return 0; const float jaw = sst(-.016f, .014f, u - .378f + .052f * sst(.10f, .19f, dv)) * (1 - sst(.185f, .205f, dv)) * (1 - sst(.452f, .485f, u + dv * .25f)), st = sst(.351f, .361f, u) * (1 - sst(.375f, .39f, u)) * (1 - sst(.036f, .05f, dv)); return std::max(jaw, st) * sst(.98f, 1.16f, simd_length(simd_float2{(u - .39f) / .0215f, dv / .031f})); }
template <class F> static void sow(const std::vector<V> &t, float perMm2, F f) {  // f(point, normal, u, v) evenly over a surface
  for (size_t i = 0; i + 2 < t.size(); i += 3) { const v3 a = P(t[i]), b = P(t[i + 1]) - a, c = P(t[i + 2]) - a; float k = simd_length(simd_cross(b, c)) * .5f * perMm2; for (; k > 0 && (k >= 1 || R() < k); k--) { float u = R(), v = R(); if (u + v > 1) u = 1 - u, v = 1 - v; const float w = 1 - u - v; f(a + b * u + c * v, simd_normalize(N(t[i]) * w + N(t[i + 1]) * u + N(t[i + 2]) * v), t[i].uv[0] * w + t[i + 1].uv[0] * u + t[i + 2].uv[0] * v, t[i].uv[1] * w + t[i + 1].uv[1] * u + t[i + 2].uv[1] * v); } }
}
static float hitX(const std::vector<V> &t, float y, float z, v3 *n = nullptr) {  // looking at the face from the front: how far forward the first surface lies
  float best = -1e9f; for (size_t i = 0; i + 2 < t.size(); i += 3) { const v3 a = P(t[i]), b = P(t[i + 1]) - a, c = P(t[i + 2]) - a; const float D = b.y * c.z - c.y * b.z; if (fabsf(D) < 1e-9f) continue; const float u = ((y - a.y) * c.z - c.y * (z - a.z)) / D, v = (b.y * (z - a.z) - (y - a.y) * b.z) / D; if (u < 0 || v < 0 || u + v > 1) continue; const float x = a.x + b.x * u + c.x * v; if (x > best) { best = x; if (n) *n = simd_normalize(N(t[i]) * (1 - u - v) + N(t[i + 1]) * u + N(t[i + 2]) * v); } } return best;
}
static void grow(const std::vector<V> &skin, Hairs &H) {  // a grown-out cut brushed back, in locks
  Field F; F.make(skin); const int n = 24;
  struct Lock { v3 root; v3 g[25]; }; std::vector<Lock> lock;
  auto comb = [](v3 p, v3 nn) { const float top = sst(25, 75, p.y), back = sst(-95, -150, p.x); v3 d = v3{-1, .10f + .25f * top * sst(-60, -20, p.x), .30f * (p.z > -18 ? 1.f : -1.f) * top} * (1 - back) + v3{-.25f, -1, 0} * back; d += v3{-.1f, -.75f, 0} * (1 - top) * (1 - back); return simd_normalize(flat(d, nn)); };
  auto run = [&](v3 p, v3 nn, float len, float lift, v3 will, float fall, v3 *o) { v3 d = simd_normalize(nn * .9f + comb(p, nn)); for (int i = 0; i <= n; i++) { o[i] = p; const simd_float4 f = F.at(p); const v3 m = simd_normalize(f.xyz); const float s = (float)i / n, want = lift * sst(0, .35f, s) * (1 - .55f * s) + .6f; d = simd_normalize(d * .62f + (simd_mix(comb(p, m), simd_normalize(flat(v3{.25f, -1, p.z > 0 ? .55f : -.55f}, m)), v3{1, 1, 1} * (fall * sst(.12f, .4f, s))) + will * (.25f + .5f * s) + m * std::clamp((want - f.w) * .16f, -.6f, .9f)) * .38f); p += d * (len / n); const simd_float4 e = F.at(p); if (e.w < .5f) p += simd_normalize(e.xyz) * (.5f - e.w); } };
  auto length = [](v3 p) { const float top = sst(20, 70, p.y); return 26 + 78 * top + 34 * sst(-110, -150, p.x) * (1 - top); };
  sow(skin, .022f, [&](v3 p, v3 nn, float u, float v) { if (scalp(u, v) < .25f) return; Lock k; k.root = p; const float top = sst(25, 75, p.y); const bool front = p.x > -45 && p.y > 40; run(p, nn, length(p) * R(.8f, 1.2f), R(2, 7) + top * R(9, 26), dirR() * .62f, front && R() < .30f ? 1.f : 0.f, k.g); lock.push_back(k); });
  sow(skin, 1.8f, [&](v3 p, v3 nn, float u, float v) {
    if (R() > scalp(u, v)) return; int a = 0, b = 0; float da = 1e9f, db = 1e9f; for (int i = 0; i < (int)lock.size(); i++) { const float d = simd_length_squared(lock[i].root - p) * (1 + .35f * ((i * 2654435761u >> 8 & 255) / 255.f)); if (d < da) b = a, db = da, a = i, da = d; else if (d < db) b = i, db = d; }
    if (a >= (int)lock.size()) return; const bool stray = R() < .07f; const float L = R(.72f, 1.06f), hold = stray ? .1f : R(.62f, .95f), w = .35f * sqrtf(da / std::max(db, 1e-3f)); const v3 wob = dirR() * (stray ? R(5, 24) : R(.3f, 1.3f)), ph = v3{R(0, 6), R(0, 6), R(0, 6)}; v3 o[25];
    for (int i = 0; i <= n; i++) { const float s = (float)i / n, x = s * L * n; const int k = std::min(int(x), n - 1); const v3 g = simd_mix(lock[a].g[k], lock[a].g[k + 1], v3{x - k, x - k, x - k}), g2 = simd_mix(lock[b].g[k], lock[b].g[k + 1], v3{x - k, x - k, x - k}); const v3 own = p + (g - lock[a].root) * (1 - w) + (g2 - lock[b].root) * w; o[i] = own + (g - own) * hold * sst(.05f, .95f, s) + wob * s * s + v3{sinf(s * 7 + ph.x), sinf(s * 6 + ph.y), sinf(s * 8 + ph.z)} * (.5f * s); const simd_float4 e = F.at(o[i]); if (i && e.w < .3f) o[i] += simd_normalize(e.xyz) * (.3f - e.w); }
    o[0] = p - nn * .5f; H.add(o, n, R(.030f, .046f));
  });
}
static void bend(Hairs &H, v3 p, v3 a, v3 to, float len, float r) { v3 o[7]; for (int i = 0; i < 7; i++) { o[i] = p; p += simd_normalize(simd_mix(a, to, v3{i / 6.f, i / 6.f, i / 6.f})) * (len / 6); } H.add(o, 6, r); }
static bool png(const char *path, const std::vector<uint8_t> &px, int W, int H) { CGContextRef g = CGBitmapContextCreate((void *)px.data(), W, H, 8, W * 4, CGColorSpaceCreateWithName(kCGColorSpaceSRGB), kCGImageAlphaNoneSkipLast); CGImageDestinationRef f = CGImageDestinationCreateWithURL((__bridge CFURLRef)[NSURL fileURLWithPath:@(path)], CFSTR("public.png"), 1, nil); CGImageDestinationAddImage(f, CGBitmapContextCreateImage(g), nil); return CGImageDestinationFinalize(f); }
int main(int n, char **a) {
  @autoreleasepool {
    if (n < 7) return fprintf(stderr, "kopf HEAD.bin ASSETS OUT.png WIDTH HEIGHT SAMPLES [light turn distance aim half]\n"), 2;
    auto arg = [&](int k, float d) { return n > k ? (float)atof(a[k]) : d; };
    NSData *raw = [NSData dataWithContentsOfFile:@(a[1])]; if (!raw.length) return fprintf(stderr, "cannot read %s\n", a[1]), 1;
    const NSString *as = @(a[2]); std::vector<V> skin, eyes, cloth; const float *q = (const float *)raw.bytes;
    for (size_t i = 0; i + 30 <= raw.length / 4; i += 30) { const int slot = (int)q[i + 9]; auto *to = slot == 0 ? &skin : slot == 6 ? &eyes : slot == 1 ? &cloth : nullptr; if (to) for (int k = 0; k < 3; k++) { const float *v = q + i + k * 10; to->push_back({{v[0] * 1000, v[1] * 1000, v[2] * 1000}, {v[3], v[4], v[5]}, {v[6], v[7]}}); } }
    round_(skin, 5), round_(eyes, 5), round_(cloth, 4);
    Hairs H[3];
    grow(skin, H[0]);
    for (int i = 0; i < 900; i++) {  // brows: upright and sparse near the nose, lying outwards and closing to a point at the temple
      const float f = R(), side = i & 1 ? 1 : -1, w = (4.6f - 3.4f * f * f) * sst(-.06f, .16f, f), y = 9.5f + 7.5f * sinf(f * 2.1f) - 1.5f * f + R(-1, 1) * w, z = side * (11 + 43 * f), in = sst(.45f, 0, f); if (R() > .35f + .65f * sst(0, .3f, f)) continue;
      v3 m; const float x = hitX(skin, y, z, &m); if (x < -50) continue; bend(H[1], v3{x, y, z} - m * .2f, simd_normalize(m * .30f + v3{0, .35f + 1.1f * in, side * .8f} + dirR() * .20f), simd_normalize(m * -.05f + v3{0, (y > 9.5f + 7.5f * sinf(f * 2.1f) ? -.35f : .10f) + .5f * in, side} + dirR() * .16f), R(5, 10), R(.026f, .042f)); }
    for (int s = -1; s <= 1; s += 2) for (int up = 0; up < 2; up++) for (int i = 0; i < (up ? 210 : 110); i++) {  // the rim of each lid is where, seen from the front, eye turns into skin
      const float z = s * R(20, 43.5f), f = (fabsf(z) - 20) / 23.5f; float y = 0, t = up ? 14 : -14; auto eye = [&](float yy) { return hitX(eyes, yy, z) > hitX(skin, yy, z); }; bool any = false; for (float yy : {0.f, 2.f, -2.f, 4.f, -4.f}) if (eye(yy)) { y = yy, any = true; break; } if (!any) continue;
      for (int k = 0; k < 14; k++) { const float m = (y + t) / 2; (eye(m) ? y : t) = m; } const v3 p{hitX(skin, t + (up ? .25f : -.25f), z) + .1f, t, z}; const float side = (f - .42f) * 1.3f * s; bend(H[1], p, simd_normalize(v3{1, up ? -.10f : -.05f, side * .6f} + dirR() * .08f), simd_normalize(v3{.45f, up ? 1.15f : -.8f, side} + dirR() * .16f), (up ? R(6, 9.5f) * (.65f + .5f * f) : R(3, 5.5f)), up ? .060f : .040f); }
    sow(skin, 1.0f, [&](v3 p, v3 m, float u, float v) { if (R() > beard(u, v) * .9f) return; const v3 d = simd_normalize(m * .55f + flat(v3{.1f, -1, p.z * .006f}, m) + dirR() * .3f); bend(H[1], p - m * .1f, d, simd_normalize(d - m * .2f), R(.5f, 1.7f), R(.040f, .062f)); });
    sow(skin, 1.1f, [&](v3 p, v3 m, float u, float v) { if (u > .5f || scalp(u, v) > .3f || beard(u, v) > .5f || p.y < -120) return; const v3 d = simd_normalize(m * .7f + flat(v3{-.3f, -.8f, p.z * .01f}, m) + dirR() * .35f); bend(H[2], p, d, simd_normalize(d - m * .4f), R(.5f, 1.5f), .007f); });
    printf("%zu triangles, %zu strands, %zu short hairs, %zu of down\n", skin.size() / 3, H[0].ix.size() / 24, H[1].ix.size() / 6, H[2].ix.size() / 6);
    Hairs all; for (auto &h : H) all.cp.insert(all.cp.end(), h.cp.begin(), h.cp.end());
    uint32_t base = 0; id<MTLDevice> d = MTLCreateSystemDefaultDevice(); NSError *e = nil; id<MTLCommandQueue> cq = [d newCommandQueue];
    auto buf = [&](const void *p, size_t s) { return [d newBufferWithBytes:p length:s options:MTLResourceStorageModeShared]; };
    id<MTLBuffer> vb[3] = {buf(skin.data(), skin.size() * sizeof(V)), buf(eyes.data(), eyes.size() * sizeof(V)), buf(cloth.data(), cloth.size() * sizeof(V))}, cp = buf(all.cp.data(), all.cp.size() * 16), ib[3]; const size_t nt[3] = {skin.size() / 3, eyes.size() / 3, cloth.size() / 3};
    NSMutableArray *geo = [NSMutableArray array], *fur = [NSMutableArray array];
    for (int i = 0; i < 3; i++) { MTLAccelerationStructureTriangleGeometryDescriptor *g = [MTLAccelerationStructureTriangleGeometryDescriptor descriptor]; g.vertexBuffer = vb[i], g.vertexStride = sizeof(V), g.vertexFormat = MTLAttributeFormatFloat3, g.triangleCount = nt[i], g.opaque = YES; [geo addObject:g]; }
    NSArray *only = @[ geo[0] ]; std::vector<uint32_t> ix;
    for (int i = 0; i < 3; i++) { for (uint32_t &k : H[i].ix) k += base; base += H[i].cp.size(); ix.insert(ix.end(), H[i].ix.begin(), H[i].ix.end()); ib[i] = buf(H[i].ix.data(), H[i].ix.size() * 4); MTLAccelerationStructureCurveGeometryDescriptor *g = [MTLAccelerationStructureCurveGeometryDescriptor descriptor]; g.controlPointBuffer = cp, g.controlPointCount = all.cp.size(), g.controlPointStride = 16, g.controlPointFormat = MTLAttributeFormatFloat3, g.radiusBuffer = cp, g.radiusBufferOffset = 12, g.radiusStride = 16, g.radiusFormat = MTLAttributeFormatFloat, g.indexBuffer = ib[i], g.indexType = MTLIndexTypeUInt32, g.segmentCount = H[i].ix.size(), g.segmentControlPointCount = 2, g.curveType = MTLCurveTypeRound, g.curveBasis = MTLCurveBasisLinear, g.curveEndCaps = MTLCurveEndCapsNone, g.opaque = YES; [fur addObject:g]; }
    auto build = [&](NSArray *l) { MTLPrimitiveAccelerationStructureDescriptor *p = [MTLPrimitiveAccelerationStructureDescriptor descriptor]; p.geometryDescriptors = l; const MTLAccelerationStructureSizes z = [d accelerationStructureSizesWithDescriptor:p]; id<MTLAccelerationStructure> s = [d newAccelerationStructureWithSize:z.accelerationStructureSize]; id<MTLCommandBuffer> b = [cq commandBuffer]; id<MTLAccelerationStructureCommandEncoder> k = [b accelerationStructureCommandEncoder]; [k buildAccelerationStructure:s descriptor:p scratchBuffer:[d newBufferWithLength:z.buildScratchBufferSize options:MTLResourceStorageModePrivate] scratchBufferOffset:0]; [k endEncoding]; [b commit]; [b waitUntilCompleted]; return s; };
    id<MTLAccelerationStructure> world = build(geo), flesh = build(only), hairs = build(fur);
    NSString *src = [NSString stringWithContentsOfFile:[@(__FILE__).stringByDeletingLastPathComponent stringByAppendingPathComponent:@"kopf.metal"] encoding:NSUTF8StringEncoding error:&e];
    // three index buffers become one, with an offset for each kind of hair
    src = [src stringByReplacingOccurrencesOfString:@"ix[h.prim]" withString:[NSString stringWithFormat:@"ix[h.prim + (h.kind == 3 ? 0u : h.kind == 4 ? %zuu : %zuu)]", H[0].ix.size(), H[0].ix.size() + H[1].ix.size()]];
    id<MTLLibrary> lib = [d newLibraryWithSource:src options:nil error:&e]; if (!lib) return fprintf(stderr, "%s\n", e.localizedDescription.UTF8String), 1;
    id<MTLComputePipelineState> tr = [d newComputePipelineStateWithFunction:[lib newFunctionWithName:@"trace"] error:&e], dv = [d newComputePipelineStateWithFunction:[lib newFunctionWithName:@"develop"] error:&e]; if (!tr || !dv) return fprintf(stderr, "%s\n", e.localizedDescription.UTF8String), 1;
    const uint32_t W = atoi(a[4]), Hh = atoi(a[5]), K = atoi(a[6]); const float turn = arg(8, 24) * M_PI / 180, dist = arg(9, 900), aim = arg(10, -12), half = arg(11, 150);
    Cam c = {{dist * cosf(turn), aim + 20, dist * sinf(turn), half / dist}, {-20, aim, 0, 0}, W, Hh, 0, (uint32_t)arg(7, 0)}; c.at[3] = dist - 8;
    MTLTextureDescriptor *t = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA32Float width:W height:Hh mipmapped:NO]; t.usage = MTLTextureUsageShaderRead | MTLTextureUsageShaderWrite; id<MTLTexture> acc = [d newTextureWithDescriptor:t]; t.pixelFormat = MTLPixelFormatRGBA8Unorm; id<MTLTexture> out = [d newTextureWithDescriptor:t];
    auto tex = [&](NSString *f) { const Pic p = load([as stringByAppendingString:f]); id<MTLTexture> x = [d newTextureWithDescriptor:[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm width:p.w height:p.h mipmapped:NO]]; [x replaceRegion:MTLRegionMake2D(0, 0, p.w, p.h) mipmapLevel:0 withBytes:p.px.data() bytesPerRow:p.w * 4]; return x; };
    id<MTLTexture> tx[3] = {tex(@"/people_00.jpg"), tex(@"/fine_00.jpg"), tex(@"/fine_00a.jpg")}; id<MTLBuffer> ixb = buf(ix.data(), ix.size() * 4); const double t0 = CFAbsoluteTimeGetCurrent();
    for (uint32_t i = 0; i <= K; i++) @autoreleasepool {
        id<MTLCommandBuffer> b = [cq commandBuffer]; id<MTLComputeCommandEncoder> k = [b computeCommandEncoder]; c.frame = i; [k setComputePipelineState:i < K ? tr : dv]; [k setTexture:acc atIndex:0]; [k setTexture:out atIndex:1]; for (int m = 0; m < 3; m++) [k setTexture:tx[m] atIndex:2 + m], [k setBuffer:vb[m] offset:0 atIndex:3 + m];
        [k setBytes:&c length:sizeof c atIndex:0]; [k setAccelerationStructure:world atBufferIndex:1]; [k setAccelerationStructure:flesh atBufferIndex:2]; [k setAccelerationStructure:hairs atBufferIndex:8]; [k setBuffer:cp offset:0 atIndex:6]; [k setBuffer:ixb offset:0 atIndex:7];
        [k dispatchThreads:MTLSizeMake(W, Hh, 1) threadsPerThreadgroup:MTLSizeMake(8, 8, 1)]; [k endEncoding]; [b commit]; [b waitUntilCompleted]; if (b.error) return fprintf(stderr, "%s\n", b.error.localizedDescription.UTF8String), 1; }
    std::vector<uint8_t> px(W * Hh * 4); [out getBytes:px.data() bytesPerRow:W * 4 fromRegion:MTLRegionMake2D(0, 0, W, Hh) mipmapLevel:0]; if (!png(a[3], px, W, Hh)) return fprintf(stderr, "cannot write %s\n", a[3]), 1;
    printf("%u x %u, %u samples, %.1f s\n", W, Hh, K, CFAbsoluteTimeGetCurrent() - t0);
  }
}
