// A portrait written in code: the game's scanned head (build/people metal DIR kopfN) with light that walks through the skin, and every hair a curve of its own.
// Millimetres, x to the front, y up, z to the right, the origin between the eyes.
#include <metal_stdlib>
#include <metal_raytracing>
using namespace metal; using namespace raytracing;
struct Cam { float4 eye, at; uint w, h, frame, light; };
struct V { packed_float3 p, n; packed_float2 uv; };
constant float PI = 3.14159265;
static uint pcg(thread uint &s) { s = s * 747796405u + 2891336453u; uint w = ((s >> ((s >> 28u) + 4u)) ^ s) * 277803737u; return (w >> 22u) ^ w; }
static float rnd(thread uint &s) { return pcg(s) * 2.3283064e-10; }
static float h1(int3 p) { uint h = uint(p.x) * 0x8da6b343u ^ uint(p.y) * 0xd8163841u ^ uint(p.z) * 0xcb1ab31fu; h ^= h >> 13; h *= 0x5bd1e995u; h ^= h >> 15; return (h >> 8) * 5.9604645e-8; }
static float n3(float3 p) {
  float3 f = fract(p); int3 i = int3(floor(p)); f = f * f * (3 - 2 * f); float v[2];
  for (int z = 0; z < 2; z++) v[z] = mix(mix(h1(i + int3(0, 0, z)), h1(i + int3(1, 0, z)), f.x), mix(h1(i + int3(0, 1, z)), h1(i + int3(1, 1, z)), f.x), f.y);
  return mix(v[0], v[1], f.z);
}
static float sq(float x) { return x * x; }
static float3 cosine(float3 n, thread uint &s) { float a = rnd(s) * 2 * PI, z = rnd(s) * 2 - 1, r = sqrt(max(0.f, 1 - z * z)); return normalize(n + .9999 * float3(r * cos(a), r * sin(a), z)); }
static float3 ball(thread uint &s) { float a = rnd(s) * 2 * PI, z = rnd(s) * 2 - 1, r = sqrt(max(0.f, 1 - z * z)); return float3(r * cos(a), r * sin(a), z); }
static void frame(float3 n, thread float3 &a, thread float3 &b) { a = normalize(abs(n.y) < .9 ? cross(n, float3(0, 1, 0)) : cross(n, float3(1, 0, 0))); b = cross(n, a); }

// ---- light: 0 a low sun over a city, 1 pink signs at night ----
struct Sun { float3 d, e; float wide; };
static Sun sun(uint k) { return k == 0 ? Sun{normalize(float3(.62, .50, .72)), float3(9.6, 7.4, 5.2), .012} : Sun{normalize(float3(.80, .42, -.42)), float3(1.75, 1.35, 1.75), .16}; }
static float blob(float3 d, float3 at, float k) { return exp(k * (dot(d, normalize(at)) - 1)); }
static float3 sky(float3 d, uint k) {
  if (k == 1) return float3(.030, .018, .060) + float3(2.4, .10, 1.5) * blob(d, float3(-.55, .15, 1), 5) + float3(.10, .10, .55) * blob(d, float3(-.5, .1, -1), 3) + float3(.55, .42, .60) * blob(d, float3(1, .55, -.3), 7) + float3(.8, .05, .55) * blob(d, float3(.4, -.2, 1), 6);
  float a = atan2(d.z, d.x) * 5, cloud = n3(d * 3.1) * .6 + n3(d * 7.3) * .3;
  float3 c = mix(float3(1.10, .92, .80), float3(.46, .60, .86), smoothstep(0.f, .75f, d.y)) * (.95 + .75 * cloud);
  float roof = .02 + .34 * n3(float3(a, 3, 0)) + .10 * n3(float3(a * 3, 9, 0)); float3 town = float3(.30, .25, .21) * (.35 + 1.3 * n3(float3(a * 2.3, d.y * 9, 5))) + float3(1.5, .85, .40) * smoothstep(.72f, .85f, n3(float3(a * 5, d.y * 22, 8)));
  c = mix(town, c, smoothstep(roof - .06, roof + .06, d.y));
  return mix(float3(.24, .22, .20), c, smoothstep(-.10f, .0f, d.y));
}
// ---- surfaces ----
static float fresnel(float c, float n) { c = saturate(c); float g = n * n - 1 + c * c; g = sqrt(g); return .5 * sq((g - c) / (g + c)) * (1 + sq((c * (g + c) - 1) / (c * (g - c) + 1))); }
static float ggx(float3 n, float3 v, float3 l, float r) {  // times the cosine, without Fresnel
  float3 h = normalize(v + l); float a = r * r, nh = saturate(dot(n, h)), nl = saturate(dot(n, l)), nv = max(dot(n, v), .02f), k = a * .5, d = a * a / (PI * sq(nh * nh * (a * a - 1) + 1));
  return d * nl / (4 * (nl * (1 - k) + k) * (nv * (1 - k) + k));
}
static float3 facet(float3 n, float r, thread uint &s) { float a = r * r, u = rnd(s), p = rnd(s) * 2 * PI, c = sqrt((1 - u) / (1 + (a * a - 1) * u)), q = sqrt(1 - c * c); float3 x, y; frame(n, x, y); return normalize(x * q * cos(p) + y * q * sin(p) + n * c); }
static float pores(float3 p) {  // height in mm: round pores, the net of fine lines between them
  float h = 0; float3 q = p / .62; int3 i = int3(floor(q)); float d = 9;
  for (int k = 0; k < 27; k++) { int3 c = i + int3(k % 3 - 1, k / 3 % 3 - 1, k / 9 - 1); d = min(d, length(q - float3(c) - float3(h1(c), h1(c + 71), h1(c + 137)))); }
  h -= .060 * smoothstep(.42f, .08f, d) * smoothstep(.30f, .70f, n3(p * .11));
  h += .024 * n3(p * 3.1) + .015 * n3(p * 6.7) + .03 * n3(p * .9);
  float br = smoothstep(24.f, 32.f, p.y) * smoothstep(58.f, 48.f, p.y) * smoothstep(48.f, 20.f, abs(p.z)) * smoothstep(-40.f, -20.f, p.x), w = p.y + 1.6 * n3(p * .09) + .02 * p.z * p.z * .12; h -= .20 * br * smoothstep(.86f, 1.f, cos(w * .62)) * (.4 + .6 * n3(p * .16 + 4));  // the brow remembers
  float ey = max(0.f, 1 - length(float2(p.y + 11, abs(p.z) - 33) / float2(8, 17))); h -= .07 * ey * abs(sin((p.y - .012 * p.z * p.z * .3) * 1.9 + 2 * n3(p * .3)));
  return h;
}
// ---- hair: Chiang et al. 2016 as in pbrt ----
static float I0(float x) { float v = 0, t = 1, f = 1; for (int i = 0; i < 10; i++) { if (i > 1) f *= i; v += t / (pow(4.f, float(i)) * f * f); t *= x * x; } return v; }
static float logI0(float x) { return x > 12 ? x + .5 * (-log(2 * PI) + log(1 / x) + 1 / (8 * x)) : log(I0(x)); }
static float Mp(float ci, float co, float si, float so, float v) { float a = ci * co / v, b = si * so / v; return v <= .1 ? exp(logI0(a) - b - 1 / v + .6931 + log(1 / (2 * v))) : exp(-b) * I0(a) / (sinh(1 / v) * 2 * v); }
static float logi(float x, float s) { x = abs(x); float e = exp(-x / s); return e / (s * sq(1 + e)); }
static float cdf(float x, float s) { return 1 / (1 + exp(-x / s)); }
static float wrap(float x) { while (x > PI) x -= 2 * PI; while (x < -PI) x += 2 * PI; return x; }
struct Hair { float3 t, y, z; float so, co, po, go, gt, s; float3 A[4]; float v[4], st, ct; };
static Hair hair(float3 t, float3 n, float3 wo, float3 sig, float bm, float bn) {
  Hair h; h.t = t; frame(t, h.y, h.z); h.so = clamp(dot(wo, t), -.999f, .999f); h.co = sqrt(1 - h.so * h.so); h.po = atan2(dot(wo, h.z), dot(wo, h.y));
  h.go = clamp(-wrap(atan2(dot(n, h.z), dot(n, h.y)) - h.po), -1.55f, 1.55f); float x = sin(h.go), eta = 1.55, st = h.so / eta, ct = sqrt(1 - st * st), ep = sqrt(eta * eta - h.so * h.so) / h.co, sg = x / ep, cg = sqrt(1 - sg * sg);
  h.gt = asin(sg); float3 T = exp(-sig * (2 * cg / ct)); float f = fresnel(h.co * cos(h.go), eta);
  h.A[0] = f; h.A[1] = sq(1 - f) * T; h.A[2] = h.A[1] * T * f; h.A[3] = h.A[2] * f * T / (1 - T * f);
  float v = sq(.726 * bm + .812 * bm * bm); h.v[0] = v; h.v[1] = .25 * v; h.v[2] = h.v[3] = 4 * v; h.s = .626657 * (.265 * bn + 1.194 * bn * bn); return h;
}
static float2 tilt(thread const Hair &h, int p) { float a = (p == 0 ? 2 : p == 1 ? -1 : p == 2 ? -4 : 0) * .035, s = sin(a), c = cos(a); return float2(h.so * c - h.co * s, abs(h.co * c + h.so * s)); }
static float3 feval(thread const Hair &h, float3 wi) {
  float si = dot(wi, h.t), ci = sqrt(max(0.f, 1 - si * si)), phi = atan2(dot(wi, h.z), dot(wi, h.y)) - h.po; float3 f = 0;
  for (int p = 0; p < 4; p++) { float2 o = tilt(h, p); float N = p == 3 ? 1 / (2 * PI) : logi(wrap(phi - (2 * p * h.gt - 2 * h.go + p * PI)), h.s) / (cdf(PI, h.s) - cdf(-PI, h.s)); f += Mp(ci, o.y, si, o.x, h.v[p]) * h.A[p] * N; }
  return f;
}
static float3 fsample(thread const Hair &h, thread uint &s, thread float3 &w) {
  float3 l = float3(.3, .5, .2); float a[4], sum = 0, u = rnd(s); for (int p = 0; p < 4; p++) sum += a[p] = dot(h.A[p], l); u *= sum; int p = 0; while (p < 3 && u > a[p]) u -= a[p++];
  float2 o = tilt(h, p); float u0 = max(rnd(s), 1e-5f), v = h.v[p], c = 1 + v * log(u0 + (1 - u0) * exp(-2 / v)), q = sqrt(max(0.f, 1 - c * c)), si = clamp(-c * o.x + q * cos(2 * PI * rnd(s)) * o.y, -1.f, 1.f), ci = sqrt(1 - si * si);
  float lo = cdf(-PI, h.s), x = clamp(-h.s * log(1 / (rnd(s) * (cdf(PI, h.s) - lo) + lo) - 1), -PI, PI), phi = h.po + (p == 3 ? 2 * PI * rnd(s) : 2 * p * h.gt - 2 * h.go + p * PI + x);
  w = h.t * si + h.y * ci * cos(phi) + h.z * ci * sin(phi); return h.A[p] * sum / max(a[p], 1e-6f);
}
struct Near { int kind; float t; uint prim; float2 bc; };  // kind: -1 nothing, 0 skin, 1 eyes, 2 cloth, 3 hair, 4 brows, lashes and beard, 5 down
struct Scene { primitive_acceleration_structure solid, fur; };
static intersector<triangle_data> tris(bool any) { intersector<triangle_data> r; r.assume_geometry_type(geometry_type::triangle); r.accept_any_intersection(any); return r; }
static intersector<curve_data> curves(bool any) { intersector<curve_data> r; r.assume_geometry_type(geometry_type::curve); r.assume_curve_type(curve_type::round); r.assume_curve_basis(curve_basis::linear); r.accept_any_intersection(any); return r; }
static Near nearest(Scene w, float3 o, float3 d, float tmin) {
  auto a = tris(false).intersect(ray(o, d, tmin, 1e5), w.solid); bool hit = a.type != intersection_type::none; auto b = curves(false).intersect(ray(o, d, tmin, hit ? a.distance : 1e5), w.fur);
  if (b.type != intersection_type::none) return {int(b.geometry_id) + 3, b.distance, b.primitive_id, float2(b.curve_parameter, 0)};
  return hit ? Near{int(a.geometry_id), a.distance, a.primitive_id, a.triangle_barycentric_coord} : Near{-1, 0, 0, 0};
}
static bool open(Scene w, float3 o, float3 d, float tmin) { return tris(true).intersect(ray(o, d, tmin, 1e5), w.solid).type == intersection_type::none && curves(true).intersect(ray(o, d, tmin, 1e5), w.fur).type == intersection_type::none; }
static float3 at3(device const V *v, uint k, float2 b, thread float3 &n, thread float2 &uv) {
  V A = v[k * 3], B = v[k * 3 + 1], C = v[k * 3 + 2]; float a = 1 - b.x - b.y; n = normalize(float3(A.n) * a + float3(B.n) * b.x + float3(C.n) * b.y); uv = float2(A.uv) * a + float2(B.uv) * b.x + float2(C.uv) * b.y;
  return normalize(cross(float3(B.p) - float3(A.p), float3(C.p) - float3(A.p)));
}
kernel void trace(texture2d<float, access::read_write> acc [[texture(0)]], texture2d<float> skinT [[texture(2)]], texture2d<float> fineT [[texture(3)]], texture2d<float> fineA [[texture(4)]],
                  constant Cam &c [[buffer(0)]], primitive_acceleration_structure solid [[buffer(1)]], primitive_acceleration_structure fur [[buffer(8)]], primitive_acceleration_structure flesh [[buffer(2)]],
                  device const V *skin [[buffer(3)]], device const V *eyes [[buffer(4)]], device const V *cloth [[buffer(5)]], device const float4 *cp [[buffer(6)]], device const uint *ix [[buffer(7)]], uint2 id [[thread_position_in_grid]]) {
  constexpr sampler sm(filter::linear, address::clamp_to_edge);
  uint s = id.x * 1973u + id.y * 9277u + c.frame * 26699u; pcg(s); pcg(s);
  float3 f = normalize(c.at.xyz - c.eye.xyz), r = normalize(cross(f, float3(0, 1, 0))), u = cross(r, f); float2 q = ((float2(id) + float2(rnd(s), rnd(s))) / float2(c.w, c.h) - .5) * 2 * float2(float(c.w) / c.h, -1) * c.eye.w;
  float la = rnd(s) * 2 * PI, lr = 5 * sqrt(rnd(s)); float3 o = c.eye.xyz + (r * cos(la) + u * sin(la)) * lr, d = normalize(c.eye.xyz + (f + r * q.x + u * q.y) * c.at.w - o), T = 1, L = 0; float tmin = .01; const Sun S = sun(c.light);
  const Scene world = {solid, fur}; auto rays = tris(false);
  for (int b = 0; b < 24; b++) {
    const Near h = nearest(world, o, d, tmin);
    if (h.kind < 0) { L += T * sky(d, c.light); break; }
    float3 p = o + d * h.t, l = normalize(S.d + S.wide * ball(s));
    if (h.kind > 2) {
      uint i = ix[h.prim]; float4 A = cp[i], B = cp[i + 1]; float3 t = normalize(B.xyz - A.xyz), m = mix(A.xyz, B.xyz, h.bc.x), n = normalize(p - m); float rad = mix(A.w, B.w, h.bc.x);
      uint strand = h.kind == 3 ? h.prim / 24 : h.prim / 6; float v = h1(int3(strand, 5, 1)); bool fuzz = h.kind == 5;
      float3 sig = fuzz ? float3(.05, .09, .16) : h.kind == 4 ? float3(.419, .697, 1.37) * 2.2 : float3(.419, .697, 1.37) * mix(.75, 1.9, v);
      if (abs(dot(d, t)) > .9995) { tmin = rad * 3; o = p; continue; }
      Hair H = hair(t, normalize(n - t * dot(n, t)), -d, sig, .26, .32); tmin = rad * 2.5;
      if (open(world, p, l, tmin)) L += T * feval(H, l) * S.e;
      float3 w; T *= fsample(H, s, w); o = p; d = normalize(w); if (b > 5) { float k = min(max(T.x, max(T.y, T.z)), .95f); if (rnd(s) > k) break; T /= k; } continue;
    }
    tmin = .01; float3 n, g; float2 uv; bool lit; const uint k = h.prim; const float2 bc = h.bc;
    if (h.kind == 2) {  // a shirt: threads over and under
      g = at3(cloth, k, bc, n, uv); if (dot(g, d) > 0) g = -g; if (dot(n, g) < 0) n = -n; float2 w = p.zy * 2.6; float th = sin(w.x * PI) * sin(w.y * PI); float3 a = float3(.055, .085, .13) * (1 + .35 * th) * (.8 + .4 * n3(p * float3(1, 7, 1))); T *= a; o = p + g * .03;
      l = l; if (dot(l, g) > 0 && open(world, o, l, .01)) L += T * S.e * saturate(dot(n, l)) / PI; d = cosine(n, s); if (dot(d, g) < 0) d = reflect(d, g); continue;
    }
    if (h.kind == 1) {  // the eye: a wet ball, the iris a disc behind the bulge of the cornea
      g = at3(eyes, k, bc, n, uv); if (dot(g, d) > 0) g = -g; const float side = p.z < 0 ? -1 : 1; const float3 m = float3(c.eye.w * 0 + 3.3, 0, side * 31.6), look = normalize(c.eye.xyz - m); n = normalize(p - m); float R = length(p - m);
      float off = length((p - m) - look * dot(p - m, look)), in = smoothstep(6.6f, 5.7f, off); float3 nc = normalize(p - (m + look * (R - 7.8))); float3 wn = normalize(mix(n, nc, in) + .012 * (n3(p * 3) - .5));
      float F = fresnel(-dot(d, wn), 1.376); if (dot(l, wn) > 0 && open(world, p + g * .02, l, .01)) L += T * S.e * F * min(ggx(wn, -d, l, .16), 40.f), lit = true; else lit = false;
      if (rnd(s) < F) { d = reflect(d, wn); if (dot(d, g) < 0) d = reflect(d, g); o = p + g * .02; continue; }
      float3 rd = refract(d, wn, 1 / 1.376), in_ = p + rd * max(0.f, (dot(p - m, look) - (R - 2.6)) / max(.15f, -dot(rd, look))); float3 e = in_ - m; e -= look * dot(e, look); float ri = mix(off, length(e), in) / 5.9; float3 ex, ey; frame(look, ex, ey); float an = atan2(dot(e, ey), dot(e, ex));
      float vein = smoothstep(.62f, .75f, n3(float3(an * 9, off * .5, 3))) * smoothstep(7.f, 11.f, off); float3 white = mix(float3(.50, .45, .41), float3(.46, .18, .14), .35 * vein + .30 * smoothstep(8.5f, 12.f, off));
      float fib = n3(float3(an * 17, ri * 2.5, 1)) * .6 + n3(float3(an * 41, ri * 4, 2)) * .4; float3 ir = mix(float3(.040, .020, .010), float3(.13, .070, .032), saturate(fib * 1.5 - .25)) * mix(1.25, .75, smoothstep(.45f, .85f, ri)); ir *= 1 - .75 * smoothstep(.82f, 1.f, ri); ir *= smoothstep(.36f, .42f, ri);
      float3 a = mix(white, ir, smoothstep(1.06f, .96f, ri)); T *= a; o = p + g * .02; if (lit) L += T * S.e * saturate(dot(n, l) * .85 + .15) / PI; d = cosine(n, s); if (dot(d, g) < 0) d = reflect(d, g); continue;
    }
    // skin
    g = at3(skin, k, bc, n, uv); if (dot(g, d) > 0) g = -g; if (dot(n, g) < 0) n = -n;
    const bool head = uv.x < .525; const float dv = abs(uv.y - .4925); float2 fu = float2(uv.x / .52, uv.y); float4 fi = head ? float4(fineT.sample(sm, fu, level(0)).rgb, fineA.sample(sm, fu, level(0)).r) : float4(.5, .5, .5, .5);
    float lip = head ? smoothstep(1.12f, .86f, length(float2((uv.x - .390) / .0215, dv / .031))) : 0; float3 tex = pow(skinT.sample(sm, uv, level(0)).rgb, 2.2); float3 a = float3(.50, .285, .185) * pow(tex / float3(.56, .43, .39), .75);
    float crop = head ? smoothstep(.232f, .190f, uv.x - .105 * smoothstep(.075f, .185f, dv)) : 0; a = mix(a, float3(.36, .23, .17), crop * .7); a = mix(a, float3(.44, .185, .150) * (.85 + .3 * n3(p * float3(1, .4, 2.2))), lip * .8);
    a *= 1 + .22 * (n3(p * .13) - .5) + .16 * (n3(p * .7) - .5); a *= mix(float3(1), float3(1.06, .86, .82), exp(-sq(length(float2((uv.x - .335) / .045, dv / .085)))));
    float spots = smoothstep(.70f, .84f, n3(p * .9 + 7)) * smoothstep(.45f, .7f, n3(p * .06 + 3)); a *= mix(float3(1), float3(.74, .62, .52), spots * .6); const float3 moles[4] = {float3(0, -44, 35), float3(0, -20, -47), float3(0, -72, -24), float3(0, 34, 22)}; for (int i = 0; i < 4; i++) a *= mix(float3(1), float3(.22, .13, .10), smoothstep(1.05f, .55f, length(p.yz - moles[i].yz)) * step(-20.f, p.x));
    float3 x, y; frame(n, x, y); const float e = .035; float h0 = pores(p); float2 sl = float2(pores(p + x * e) - h0, pores(p + y * e) - h0) / e * (1 - .7 * lip);
    if (lip > 0) { float z = p.z + .6 * n3(p * .5); float w = .16 * lip; auto ridge = [&](float3 q) { return w * pow(abs(sin((q.z + .5 * n3(q * .6)) * 2.1 + n3(q * float3(.2, .2, 1.3)) * 3)), .6f); }; float r0 = ridge(p); sl += float2(ridge(p + x * e) - r0, ridge(p + y * e) - r0) / e * .5; (void)z; }
    float3 wn = normalize(n - x * sl.x - y * sl.y);
    if (head) { V A = skin[k * 3], B = skin[k * 3 + 1], C = skin[k * 3 + 2]; float2 e1 = float2(B.uv) - float2(A.uv), e2 = float2(C.uv) - float2(A.uv); float det = e1.x * e2.y - e2.x * e1.y; if (abs(det) > 1e-12) { float3 tu = normalize((float3(B.p) - float3(A.p)) * (e2.y / det) - (float3(C.p) - float3(A.p)) * (e1.y / det)), tv = normalize((float3(C.p) - float3(A.p)) * (e1.x / det) - (float3(B.p) - float3(A.p)) * (e2.x / det)); wn = normalize(wn + (tu * (fi.r * 2 - 1) + tv * (fi.g * 2 - 1)) * 1.1); } }
    if (dot(wn, d) > -.02) wn = normalize(wn - d * (dot(wn, d) + .03));
    float ro = clamp(mix(.50, fi.b + .02, head ? .6 : 0.) - .10 * exp(-sq(length(float2((uv.x - .275) / .050, dv / .085)))) - .10 * exp(-sq(length(float2((uv.x - .335) / .030, dv / .022)))) + .14 * (n3(p * .8) - .5), .24f, .8f); ro = mix(ro, .30, lip); if (rnd(s) < .22) ro *= .55;
    float F = fresnel(-dot(d, wn), 1.42); o = p + g * .02; lit = dot(l, g) > 0 && open(world, o, l, .01);
    if (lit) L += T * S.e * fresnel(dot(normalize(l - d), l), 1.42) * min(ggx(wn, -d, l, ro), 30.f);
    float ps = max(F, .08f);
    if (rnd(s) < ps) { float3 m = facet(wn, ro, s); float3 w = reflect(d, m); if (dot(w, g) <= 0) break; T *= fresnel(dot(m, w), 1.42) / ps; d = w; if (b > 4 && rnd(s) > .8) break; continue; }
    T *= (1 - F) / (1 - ps);
    // the light goes in and wanders until it finds the way out: red far, blue hardly at all
    a = clamp(a, .01f, .9f); const float3 rad = float3(1.45, .52, .30) * (1 - .25 * crop), al = 1 - exp(-5.09406 * a + 2.61188 * a * a - 4.31805 * a * a * a), ds = rad / (1.9 - a + 3.5 * (a - .8) * (a - .8)), st = 1 / ds; float3 pos = p - g * .02, w = -cosine(n, s); if (dot(w, g) > 0) w = reflect(w, g); bool out = false;
    for (int i = 0; i < 96; i++) {
      float3 pr = T * (i ? al : float3(1)); pr /= max(pr.x + pr.y + pr.z, 1e-9f); float pick = rnd(s); int ch = pick < pr.x ? 0 : pick < pr.x + pr.y ? 1 : 2; float t = -log(max(1 - rnd(s), 1e-9f)) / st[ch];
      auto k2 = rays.intersect(ray(pos, w, .002, t), flesh); if (k2.type != intersection_type::none) { float3 tr = exp(-st * k2.distance); T *= tr / max(dot(pr, tr), 1e-9f); p = pos + w * k2.distance; g = at3(skin, k2.primitive_id, k2.triangle_barycentric_coord, n, uv); if (dot(g, w) < 0) g = -g; if (dot(n, g) < 0) n = -n; out = true; break; }
      float3 tr = exp(-st * t) * st; T *= al * tr / max(dot(pr, tr), 1e-9f); pos += w * t; w = ball(s); if (i > 12) { float m = min(max(T.x, max(T.y, T.z)), .98f); if (rnd(s) > m) break; T /= m; }
    }
    if (!out) break;
    o = p + g * .02; if (dot(l, g) > 0 && open(world, o, l, .01)) L += T * S.e * saturate(dot(n, l)) / PI;
    d = cosine(n, s); if (dot(d, g) < 0) d = reflect(d, g); if (b > 4) { float m = min(max(T.x, max(T.y, T.z)), .95f); if (rnd(s) > m) break; T /= m; }
  }
  if (any(isnan(L)) || any(isinf(L))) L = 0;
  float4 old = c.frame ? acc.read(id) : float4(0); acc.write(old + float4(min(L, 8.f), 1), id);
}
static float3 film(float3 c) {  // the AgX curve (Troy Sobotka, polynomial by Benjamin Wrensch)
  const float3x3 A = float3x3(float3(.842479, .0423283, .0423757), float3(.0784336, .878469, .0784336), float3(.0792237, .0791661, .879143));
  const float3x3 B = float3x3(float3(1.19687901, -.05289685, -.05297163), float3(-.09802088, 1.15190313, -.09804345), float3(-.09902974, -.09896118, 1.15107368));
  c = saturate((log2(max(A * c, 1e-10f)) + 12.47393) / 16.5); float3 x2 = c * c, x4 = x2 * x2;
  c = 15.5 * x4 * x2 - 40.14 * x4 * c + 31.96 * x4 - 6.868 * x2 * c + .4298 * x2 + .1191 * c - .00232;
  float l = dot(c, float3(.2126, .7152, .0722)); c = pow(max(c, 0.f), 1.16f); c = l + 1.16 * (c - l); return saturate(B * c);
}
kernel void develop(texture2d<float, access::read> acc [[texture(0)]], texture2d<float, access::write> out [[texture(1)]], constant Cam &c [[buffer(0)]], uint2 id [[thread_position_in_grid]]) {
  float4 a = acc.read(id); float3 v = a.rgb / a.w; float2 u = (float2(id) / float2(c.w, c.h) - .5) * 2; v *= 1 - .10 * dot(u, u); out.write(float4(film(v * (c.light ? 1.25 : .62)), 1), id);
}
