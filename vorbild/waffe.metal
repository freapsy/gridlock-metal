// Code picture of gun steel (see waffe.mm). surface() is the one description of the material: trace() lights it, bake() writes it into the game's pictures.
#include <metal_stdlib>
#include <metal_raytracing>
using namespace metal; using namespace raytracing;
struct V { packed_float3 p, n; packed_float2 uv; };
struct Cam { float4 eye, at; uint w, h, frame, bake, metalOnly; float zmin; };
struct Hit { bool on; float t; uint tri; float2 b; };
struct Surf { float3 alb, n, t; float metal, rough, aniso, ao, edge; };
static uint pcg(thread uint &s) { s = s * 747796405u + 2891336453u; uint w = ((s >> ((s >> 28u) + 4u)) ^ s) * 277803737u; return (w >> 22u) ^ w; }
static float rnd(thread uint &s) { return float(pcg(s) >> 8) / 16777216.f; }
static float h31(int3 p) { uint s = uint(p.x) * 73856093u ^ uint(p.y) * 19349663u ^ uint(p.z) * 83492791u; pcg(s); return rnd(s); }
static float ns(float3 p) { int3 i = int3(floor(p)); float3 f = fract(p); f = f * f * (3 - 2 * f); float r = 0; for (int k = 0; k < 8; k++) { int3 o(k & 1, k >> 1 & 1, k >> 2); float3 w = mix(1 - f, f, float3(o)); r += w.x * w.y * w.z * h31(i + o); } return r; }
static void basis(float3 n, thread float3 &t, thread float3 &b) { t = normalize(abs(n.x) < .9 ? cross(n, float3(1, 0, 0)) : cross(n, float3(0, 1, 0))); b = cross(n, t); }
static float3 cosine(float3 n, thread uint &s) { float a = rnd(s) * 6.2831853, r = sqrt(rnd(s)); float3 t, b; basis(n, t, b); return normalize(t * r * cos(a) + b * r * sin(a) + n * sqrt(max(0.f, 1 - r * r))); }
static Hit cast(primitive_acceleration_structure w, float3 o, float3 d, float a, float z) { ray r(o, d, a, z); intersector<triangle_data> q; q.assume_geometry_type(geometry_type::triangle); auto h = q.intersect(r, w); return {h.type != intersection_type::none, h.distance, h.primitive_id, h.type != intersection_type::none ? h.triangle_barycentric_coord : float2(0)}; }
static float3 normalAt(device const V *v, uint t, float2 b) { return normalize(float3(v[t * 3].n) * (1 - b.x - b.y) + float3(v[t * 3 + 1].n) * b.x + float3(v[t * 3 + 2].n) * b.y); }
// All lengths in millimetres. p, n: the bare mesh there; nm: normal with the scanned picture; col, metal, rough, ao: the scanned pictures; part 9: brass
static Surf surface(float3 p, float3 n, float3 nm, float3 col, float metal, float rough, float ao, primitive_acceleration_structure w, device const V *v, thread uint &s, int rays) {
  // the edge as a round over a third of a millimetre: the mean of the faces around. Convex where the neighbours fall away from the tangent plane
  float3 sum = 0, t, b; basis(n, t, b); float occ = 0, convex = 0; const float R = .55;
  for (int i = 0; i < rays; i++) {
    float a = rnd(s) * 6.2831853, r = R * sqrt(rnd(s)); int ax = int(rnd(s) * 4); float3 d = ax < 2 ? n : ax == 2 ? t : b, x = ax < 2 ? t : ax == 2 ? b : n, y = cross(d, x); if (rnd(s) < .5 && ax > 1) d = -d;
    float3 o = p + (x * cos(a) + y * sin(a)) * r + d * R; Hit h = cast(w, o, -d, 0, 2 * R); if (h.on) { float3 m = normalAt(v, h.tri, h.b); if (dot(m, d) > 0) { sum += m * abs(dot(m, d)); convex += max(0.f, dot(n, p - (o - d * h.t))) / R * (1 - dot(m, n)); } }
    Hit c = cast(w, p + n * .03, cosine(n, s), 0, 5.); occ += c.on ? 1 - c.t / 5 : 0; }
  float3 round_ = length(sum) > 1e-3 ? normalize(sum) : n; if (dot(round_, n) < .2) round_ = n;
  Surf o; o.n = normalize(nm + (round_ - n)); float open_ = 1 - occ / rays, bend = 1 - dot(round_, n); float edge = smoothstep(.006, .07, bend) * smoothstep(.45, .85, open_);
  o.metal = metal; o.ao = min(ao, mix(1.f, open_, .85f)); float grime = 1 - smoothstep(.25, .75, open_);
  float cloud = ns(p * .11) * .55 + ns(p * .31 + 7) * .30 + ns(p * .9 + 3) * .15, fine = ns(p * float3(.35, 9, 9)) * .6 + ns(p * float3(1.1, 23, 23) + 5) * .4, spot = ns(p * 3.1 + 11), nick = smoothstep(.71, .80, ns(p * float3(.5, 5, 5) + 31)) * smoothstep(.52, .66, cloud);
  o.t = normalize(float3(1, 0, 0) - n * n.x + 1e-4); o.aniso = 0; o.edge = 0;
  if (metal > .5) {       // blued steel: a dark finish of a cool grey, drawn along the barrel, rubbed to bare metal on every edge the holster and the hand touch
    float l = dot(col, float3(.3, .6, .1)); float3 blue = mix(float3(.235, .235, .238), float3(.285, .283, .280), cloud) * mix(.55f, 1.25f, smoothstep(.0f, .09f, l));
    float bare = saturate(edge * smoothstep(.10, .50, spot * .35 + cloud * .65 + edge * .30) + nick * .30); o.edge = bare; o.alb = mix(blue, float3(.66, .64, .61), bare * .92);
    float hi = max3(col.x, col.y, col.z), own = smoothstep(.30, .55, (hi - min3(col.x, col.y, col.z)) / max(hi, .02f)) * smoothstep(.02, .06, hi); o.alb = mix(o.alb, col * mix(.9f, 1.3f, bare), own);      // brass, copper and paint stay what they are
    o.rough = mix(clamp(.25 + (cloud - .5) * .09 + (fine - .5) * .10 + (rough - .4) * .35, .17, .5), .24f, bare); o.aniso = .55 * (1 - grime);
    float3 across = normalize(cross(n, o.t)); o.n = normalize(o.n + across * (fine - .5) * .045 + o.t * (spot - .5) * .012);
    o.alb = mix(o.alb, float3(.035, .030, .025), grime * .75); o.rough = mix(o.rough, .62f, grime); o.metal = 1 - grime * .6;
  } else {                // oiled walnut and plastic: deeper, with a film of oil that has worn dull where the hand holds it
    o.alb = pow(col, 1.08) * mix(.80f, 1.12f, cloud); o.alb = mix(o.alb, o.alb * 1.55 + .012, edge * .55); o.rough = clamp(rough * .72 + (cloud - .5) * .16 - edge * .08, .22f, .9f); o.alb *= mix(1.f, .38f, grime);
  }
  return o;
}
static float box(float2 q, float2 h, float e) { float2 d = smoothstep(h + e, h - e, abs(q)); return d.x * d.y; }
static float3 room(float3 d) {   // z up here: a warm window with its bars to one side, a strip of evening sky to the other, boards overhead
  float3 c = mix(float3(.045, .028, .018), float3(.16, .095, .05), smoothstep(-.1, 1., d.z)); c *= .7 + .6 * smoothstep(.02, .06, abs(fract(d.x / max(d.z, .15) * 2.2) - .5));
  { float3 f = normalize(float3(-.55, .62, .42)), x = normalize(cross(float3(0, 0, 1), f)), y = cross(f, x); float k = dot(d, f); if (k > 0) { float2 q = float2(dot(d, x), dot(d, y)) / k; c += float3(15, 10.8, 7.2) * box(q, float2(.52, .34), .02) * (1 - box(float2(abs(q.x) - .17, q.y), float2(.012, .4), .006)) * (1 - box(float2(q.x, q.y), float2(.6, .012), .006)); } }
  { float3 f = normalize(float3(.75, -.55, .40)), x = normalize(cross(float3(0, 0, 1), f)), y = cross(f, x); float k = dot(d, f); if (k > 0) { float2 q = float2(dot(d, x), dot(d, y)) / k; c += float3(1.1, 1.7, 2.5) * 3.2 * box(q, float2(.16, .62), .05); } }
  return c;
}
static float3 ggx(float3 wo, float ax, float ay, float2 u) { float3 v = normalize(float3(ax * wo.x, ay * wo.y, wo.z)); float l = dot(v.xy, v.xy); float3 T = l > 1e-7 ? float3(-v.y, v.x, 0) / sqrt(l) : float3(1, 0, 0), B = cross(v, T); float r = sqrt(u.x), f = 6.2831853 * u.y, a = r * cos(f), b = r * sin(f), s = .5 * (1 + v.z); b = (1 - s) * sqrt(max(0.f, 1 - a * a)) + s * b; float3 h = a * T + b * B + sqrt(max(0.f, 1 - a * a - b * b)) * v; return normalize(float3(ax * h.x, ay * h.y, max(1e-6f, h.z))); }
static float3 film(float3 c) {
  const float3x3 I(float3(.842479, .0423283, .0423757), float3(.0784336, .878469, .0784336), float3(.0792237, .0791661, .879143)), O(float3(1.19688, -.0528969, -.0529717), float3(-.0980209, 1.1519, -.0980435), float3(-.0990297, -.0989612, 1.15107));
  c = clamp((log2(max(I * c, 1e-10)) + 12.47393) / 16.5, 0, 1); float3 x = c * c, y = x * x; c = 15.5 * y * x - 40.14 * y * c + 31.96 * y - 6.868 * x * c + .4298 * x + .1191 * c - .00232; float l = dot(c, float3(.21, .72, .07)); c = l + (pow(max(c, 0), 1.18) * 1.06 - l) * 1.25; return pow(max(O * c, 0), 2.2); }
constexpr sampler smp(filter::linear, address::repeat);
kernel void trace(uint2 g [[thread_position_in_grid]], constant Cam &c [[buffer(0)]], primitive_acceleration_structure w [[buffer(1)]], device const V *v [[buffer(2)]], device const uint *kind [[buffer(3)]], texture2d<float, access::read_write> acc [[texture(0)]], texture2d<float> T0 [[texture(2)]], texture2d<float> T1 [[texture(3)]], texture2d<float> A0 [[texture(4)]], texture2d<float> A1 [[texture(5)]]) {
  uint s = g.x * 1973u ^ g.y * 9277u ^ c.frame * 26699u; pcg(s); pcg(s);
  float3 f = normalize(c.at.xyz - c.eye.xyz), x = normalize(cross(f, float3(0, 1, 0) * 0 + float3(0, 0, 1))), y = cross(x, f); float2 q = (float2(g) + float2(rnd(s), rnd(s)) - float2(c.w, c.h) * .5) / float(c.h) * 2 * float2(1, -1);
  float3 d = normalize(f + (x * q.x + y * q.y) * c.eye.w), o = c.eye.xyz; { float a = rnd(s) * 6.2831853, r = sqrt(rnd(s)) * 2.2; float3 F = o + d * (c.at.w / dot(d, f)); o += (x * cos(a) + y * sin(a)) * r; d = normalize(F - o); }
  float3 thr = 1, sum = 0;
  for (int k = 0; k < 6; k++) {
    Hit h = cast(w, o, d, .01, 4000); float ground = d.z < 0 ? (c.zmin - o.z) / d.z : 1e9; if (!h.on && ground > 3000) { sum += min(thr * room(d), k ? 12.f : 40.f); break; }
    Surf m; float3 p, ng;
    if (h.on && h.t < ground) {
      p = o + d * h.t; ng = normalAt(v, h.tri, h.b); device const V *a = v + h.tri * 3; float2 uv = float2(a[0].uv) * (1 - h.b.x - h.b.y) + float2(a[1].uv) * h.b.x + float2(a[2].uv) * h.b.y; if (dot(ng, d) > 0) ng = -ng;
      if (kind[h.tri]) { m.alb = kind[h.tri] == 1 ? float3(.83, .58, .24) : float3(.72, .36, .22); m.metal = 1; m.rough = .16 + .1 * ns(p * .6); m.aniso = 0; m.n = ng; m.t = float3(1, 0, 0); m.ao = 1; }
      else {
        float3 e1 = float3(a[1].p) - float3(a[0].p), e2 = float3(a[2].p) - float3(a[0].p); float2 u1 = float2(a[1].uv) - float2(a[0].uv), u2 = float2(a[2].uv) - float2(a[0].uv); float det = u1.x * u2.y - u1.y * u2.x; float3 T = (e1 * u2.y - e2 * u1.y) * sign(det), B = (e2 * u1.x - e1 * u2.x) * sign(det); T = normalize(T - ng * dot(T, ng) + 1e-9); B = normalize(B - ng * dot(B, ng) + 1e-9);
        float4 r = T1.sample(smp, uv, level(0)); float2 sl = r.xy * 2 - 1; float3 col = pow(T0.sample(smp, uv, level(0)).rgb, 2.2); m = surface(p, ng, normalize(ng + T * sl.x + B * sl.y), col, A0.sample(smp, uv, level(0)).r, r.z, A1.sample(smp, uv, level(0)).r, w, v, s, k ? 2 : 6); }
    } else {              // the table: dark walnut under old varnish
      p = o + d * ground; ng = float3(0, 0, 1); float2 e = p.xy; e = float2(e.x * .94 + e.y * .34, e.y * .94 - e.x * .34); float ring = ns(float3(e.x * .010 + ns(float3(e * .008, 1)) * 1.5, e.y * .16, 2)), gr = ns(float3(e.x * .05, e.y * 2.6, 5)), pore = smoothstep(.68, .8, ns(float3(e.x * .12, e.y * 5.5, 9)));
      m.alb = mix(float3(.018, .009, .005), float3(.060, .030, .015), ring * .7 + gr * .3) * (1 - .6 * pore); m.metal = 0; m.rough = .30 + .22 * ns(float3(e * .035, 4)) + pore * .2; m.aniso = 0; m.ao = 1; m.t = float3(1, 0, 0); m.n = normalize(float3((gr - .5) * .02, (ring - .5) * .03 + (gr - .5) * .03, 1)); }
    float3 n = m.n; if (dot(n, -d) < .02) n = normalize(n - d * (.02 + dot(n, d))); float3 t = normalize(m.t - n * dot(m.t, n) + 1e-5), b = cross(n, t), wo = float3(dot(-d, t), dot(-d, b), max(dot(-d, n), 1e-3)); float a = m.rough * m.rough, ax = max(a * (1 - m.aniso * .6), .002), ay = min(a * (1 + m.aniso * 1.1), 1.f);
    float3 F0 = mix(float3(.04), m.alb, m.metal); float fr = pow(1 - wo.z, 5.), ps = mix(clamp(.04 + .96 * fr, .1f, .9f), 1.f, m.metal);
    if (rnd(s) < ps) { float3 hh = ggx(wo, ax, ay, float2(rnd(s), rnd(s))), wi = reflect(-wo, hh); if (wi.z <= 0) break; float3 F = F0 + (1 - F0) * pow(1 - saturate(dot(wo, hh)), 5.); float L = (-1 + sqrt(1 + (ax * ax * wi.x * wi.x + ay * ay * wi.y * wi.y) / (wi.z * wi.z))) * .5, Lo = (-1 + sqrt(1 + (ax * ax * wo.x * wo.x + ay * ay * wo.y * wo.y) / (wo.z * wo.z))) * .5; thr *= F * (1 + Lo) / (1 + Lo + L) / ps; d = normalize(t * wi.x + b * wi.y + n * wi.z); }
    else { thr *= m.alb * (1 - m.metal) * (1 - .04 - .96 * fr) / (1 - ps); d = cosine(n, s); }
    if (dot(d, ng) <= 0) break; o = p + ng * .02; }
  if (any(isnan(sum))) sum = 0; acc.write(float4(sum, 1) + (c.frame ? acc.read(g) : 0), g);
}
kernel void develop(uint2 g [[thread_position_in_grid]], constant Cam &c [[buffer(0)]], texture2d<float, access::read_write> acc [[texture(0)]], texture2d<float, access::write> out [[texture(1)]]) {
  float4 v = acc.read(g); float3 b = 0; float w = 0; for (int j = -12; j <= 12; j += 2) for (int i = -12; i <= 12; i += 2) { float4 q = acc.read(uint2(clamp(int2(g) + int2(i, j), int2(0), int2(c.w - 1, c.h - 1)))); float k = exp(-float(i * i + j * j) / 60.f); b += max(q.rgb / max(q.a, 1.f) - 1.2, 0) * k; w += k; }
  float2 q = (float2(g) + .5) / float2(c.w, c.h) - .5; float3 r = film((v.rgb / max(v.a, 1.f) + b / w * .22) * 1.35 * (1 - .55 * dot(q, q))); uint s = g.x * 71u ^ g.y * 1931u; pcg(s); r += (rnd(s) - .5) * .012; out.write(float4(pow(saturate(r), 1 / 2.2), 1), g);
}
// One texel of the unwrapped weapon: P place (w: used), N normal, T, B the axes of the picture on it
kernel void bake(uint2 g [[thread_position_in_grid]], constant Cam &c [[buffer(0)]], primitive_acceleration_structure w [[buffer(1)]], device const V *v [[buffer(2)]], device const float4 *G [[buffer(4)]], device float4 *O [[buffer(5)]], texture2d<float> T0 [[texture(2)]], texture2d<float> T1 [[texture(3)]], texture2d<float> A0 [[texture(4)]], texture2d<float> A1 [[texture(5)]]) {
  uint i = g.y * c.w + g.x; float4 P = G[i * 4]; float2 uv = (float2(g) + .5) / float2(c.w, c.h); float4 r = T1.sample(smp, uv, level(0)); float3 raw = T0.sample(smp, uv, level(0)).rgb; if (P.w < .5) { O[i * 2] = float4(raw, A0.sample(smp, uv, level(0)).r); O[i * 2 + 1] = float4(r.xyz, A1.sample(smp, uv, level(0)).r); return; }
  uint s = i * 9781u + 77u; pcg(s); float3 n = G[i * 4 + 1].xyz, T = G[i * 4 + 2].xyz, B = G[i * 4 + 3].xyz; float2 sl = r.xy * 2 - 1;
  Surf m = surface(P.xyz, n, normalize(n + T * sl.x + B * sl.y), pow(raw, 2.2), A0.sample(smp, uv, level(0)).r, r.z, A1.sample(smp, uv, level(0)).r, w, v, s, 96); float z = max(dot(m.n, n), .35f);
  O[i * 2] = float4(pow(m.alb, 1 / 2.2), m.metal); O[i * 2 + 1] = float4(clamp(float2(dot(m.n, T), dot(m.n, B)) / z, -1.f, 1.f) * .5 + .5, m.rough, m.ao);
}
