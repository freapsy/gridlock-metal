// A street corner as a photograph: every brick, slab and leaf is a real shape, the light is traced path by path. Not part of the game, but what the game is to look like.
// Metres. x along the street, y up, z out of the wall (its face is z = 0). Pavement to z = 2.6, then the kerb, then the road 14 cm lower.
#include <metal_stdlib>
using namespace metal;
struct Cam { float4 eye, at; uint w, h, frame, pad; };
constant float PI = 3.14159265;
constant float3 SUN = float3(.66, .50, .56);
enum { BRICK = 1, STONE, SLAB, KERB, ROAD, WATER, FRAME, GLASS, BLIND, PIPE, HYDRANT, LEAF, ROOM, CAPS };

static uint pcg(thread uint &s) { s = s * 747796405u + 2891336453u; uint w = ((s >> ((s >> 28u) + 4u)) ^ s) * 277803737u; return (w >> 22u) ^ w; }
static float rnd(thread uint &s) { return pcg(s) * 2.3283064e-10; }
static uint hu(int3 p) { uint h = uint(p.x) * 0x8da6b343u ^ uint(p.y) * 0xd8163841u ^ uint(p.z) * 0xcb1ab31fu; h ^= h >> 13; h *= 0x5bd1e995u; h ^= h >> 15; return h * 0x27d4eb2du; }
static float h1(int3 p) { return (hu(p) >> 8) * 5.9604645e-8; }
static float h2(float a, float b) { return h1(int3(int(floor(a)), int(floor(b)), 7)); }
static float n3(float3 p) {
  int3 i = int3(floor(p)); float3 f = fract(p); f = f * f * (3 - 2 * f);
  return mix(mix(mix(h1(i), h1(i + int3(1,0,0)), f.x), mix(h1(i + int3(0,1,0)), h1(i + int3(1,1,0)), f.x), f.y),
             mix(mix(h1(i + int3(0,0,1)), h1(i + int3(1,0,1)), f.x), mix(h1(i + int3(0,1,1)), h1(i + int3(1,1,1)), f.x), f.y), f.z);
}
static float fbm(float3 p, int o) { float a = .5, s = 0; for (int i = 0; i < o; i++) { s += a * n3(p); p = p * 2.03 + 11.7; a *= .5; } return s; }
static float2 cells(float2 p, thread float2 &id) {  // nearest and second nearest stone
  float2 i = floor(p), f = fract(p); float a = 9, b = 9;
  for (int y = -1; y <= 1; y++) for (int x = -1; x <= 1; x++) {
    float2 g = float2(x, y), q = i + g; float2 o = float2(h2(q.x, q.y), h2(q.x + 57, q.y - 31)); float d = length(g + o - f);
    if (d < a) { b = a; a = d; id = q; } else b = min(b, d);
  }
  return float2(a, b);
}
static float box(float3 p, float3 b, float r) { float3 q = abs(p) - b + r; return length(max(q, 0.f)) + min(max(q.x, max(q.y, q.z)), 0.f) - r; }
static float rect(float2 p, float2 b) { float2 q = abs(p) - b; return length(max(q, 0.f)) + min(max(q.x, q.y), 0.f); }
static float cyl(float3 p, float r, float h, float e) { float2 d = float2(length(p.xz) - r, abs(p.y) - h) + e; return min(max(d.x, d.y), 0.f) + length(max(d, 0.f)) - e; }
static float smin(float a, float b, float k) { float h = max(k - abs(a - b), 0.f) / k; return min(a, b) - h * h * k * .25; }

constant float2 WC = float2(-.95, 1.78), WS = float2(.62, .86);  // the window: centre, half size
static float crackle(float2 p, float scale, float width) {  // depth 0..1 of a crack net, broken so it runs out
  float2 id; float2 w = p + .16 * float2(n3(float3(p * 5, 1)), n3(float3(p * 5, 9))) + .03 * float2(n3(float3(p * 31, 1)), n3(float3(p * 31, 9)));
  float2 c = cells(w * scale, id); return smoothstep(width, 0.f, (c.y - c.x) / scale) * smoothstep(.50f, .62f, n3(float3(p * .9, 4)));
}
static float brickH(float2 p, thread float3 &id) {  // height of the wall's face, and which brick
  float row = floor(p.y / .0755), x = p.x / .2255 + .5 * fmod(abs(row), 2.f), col = floor(x);
#ifdef BAKE  // the picture for the game repeats after 10 bricks and 24 rows
  col -= 10 * floor(col / 10); row -= 24 * floor(row / 24);
#endif
  float2 l = float2((fract(x) - .5) * .2255, (fract(p.y / .0755) - .5) * .0755);
  float a = h2(col, row), b = h2(col + 91, row + 13), c = h2(col - 37, row + 71);
  l += .0016 * (float2(n3(float3(p * 60, 2)), n3(float3(p * 60, 5))) - .5) * 2;
  float d = rect(l, float2(.1065, .0318) - .006 - .002 * b) - .006;
  id = float3(a, b, d);
  float face = .0035 * (a - .5) + l.x * .020 * (b - .5) + l.y * .035 * (c - .5) - .0022 * fbm(float3(p * 85, a * 9), 3) - .0045 * smoothstep(.66f, .8f, n3(float3(p * 34, b * 7)));
  float mortar = -.0085 - .0035 * fbm(float3(p * 120, 3), 2) - .004 * n3(float3(p * 9, 8));
  return mix(face, mortar, smoothstep(-.0035f, .0015f, d));
}
static float slabH(float2 p) {
  float2 q = float2(p.x / 1.52 + .31, p.y / 1.30), i = floor(q), l = (fract(q) - .5) * float2(1.52, 1.30);
  float e = -rect(l, float2(.76, .65)), joint = smoothstep(.011f, .004f, e);
  return .004 * (h2(i.x, i.y) - .5) + (l.x * (h2(i.x + 5, i.y) - .5) + l.y * (h2(i.x, i.y + 5) - .5)) * .008 - .010 * joint - .0014 * fbm(float3(p * 55, 1), 3) - .006 * crackle(p + 3, 1.3, .004) - .0012 * smoothstep(.55f, .8f, n3(float3(p * 160, 3)));
}
static float roadH(float2 p) {
  float2 id; float2 c = cells(p * 105, id); float stone = h2(id.x, id.y), worn = smoothstep(.3f, .7f, n3(float3(p * 1.7, 2)));
  float big = .034 * (n3(float3(p * .85 + 2.3, 5)) - .55) + .010 * (n3(float3(p * 3.1, 6)) - .5) - .028 * smoothstep(3.6f, 2.75f, p.y);
  return -.140 + big + .0036 * (1 - smoothstep(.15f, .75f, c.x)) * (.4 + .6 * stone) * (.55 + .45 * worn) - .016 * crackle(p, 2.1, .010) - .0012 * n3(float3(p * 420, 1));
}
constant float POOL = -.1585;
static float leaf(float3 p, float cell, float seed, float3 ground, thread float &tone) {  // one curled leaf in every few cells
  float2 i = floor(p.xz / cell); float best = 1;
  for (int y = 0; y <= 1; y++) for (int x = 0; x <= 1; x++) {
    float2 q = i + float2(x, y) - step(fract(p.xz / cell), .5f); float r = h2(q.x + seed, q.y - seed);
    float2 at = (q + .5 + .36 * (float2(h2(q.x + 3 + seed, q.y), h2(q.x, q.y + 3 + seed)) - .5)) * cell;
    float drift = smoothstep(.46f, .70f, n3(float3(at * 1.5 + seed, 3))), crowd = .02 + .30 * drift + (.25 + .6 * drift) * exp(-7 * abs(at.y - 2.95)) + (.2 + .6 * drift) * exp(-6 * at.y); if (r > crowd) continue;
    float a = 40 * h2(q.x - 8, q.y + seed), s = .55 + .5 * h2(q.x + 17, q.y - 9), ca = cos(a), sa = sin(a);
    float3 l = p - float3(at.x, ground.y + .006, at.y); l.xz = float2(ca * l.x - sa * l.z, sa * l.x + ca * l.z) / s; l.y /= s;
    float curl = (2.2 + 5 * h2(q.x + 4, q.y + 40)) * dot(l.xz, l.xz) + .10 * l.x * (r * 6 - 1) - .0025 * smoothstep(.003f, .0f, abs(l.z)) ;
    float ang = atan2(l.z, l.x), rad = (r * 40 - floor(r * 40) > .45 ? .034 * (1 + .25 * cos(ang) + .17 * cos(5 * ang) + .04 * cos(17 * ang)) : .030 * (1 + .42 * cos(2 * ang) + .03 * cos(31 * ang))), out = length(l.xz) - rad;
    float stem = max(max(abs(l.z) - .0012, abs(l.x + .055) - .03), abs(l.y - curl) - .0012), d = min(max(out * .55, abs(l.y - curl) * .7 - .0004), stem * .7) * s;
    if (d < best) { best = d; tone = h2(q.x + 77, q.y + 5); }
  }
  return best;
}
struct Hit { float d; int m; float t; };
static void add(thread Hit &h, float d, int m, float t = 0) { if (d < h.d) { h.d = d; h.m = m; h.t = t; } }
static float hydrant(float3 p, thread int &m) {
  m = HYDRANT; float r = length(p.xz), d = cyl(p - float3(0, .04, 0), .135, .022, .006);
  d = smin(d, cyl(p - float3(0, .30, 0), .088 + .004 * smoothstep(.1f, .2f, p.y), .28, .01), .03);
  d = min(d, cyl(p - float3(0, .175, 0), .118, .014, .004)); d = min(d, cyl(p - float3(0, .555, 0), .122, .016, .005));
  d = smin(d, max(length((p - float3(0, .565, 0)) * float3(1, .92, 1)) - .108, .565 - p.y), .012);
  d = min(d, cyl(p - float3(0, .69, 0), .030, .022, .004));
  float a = atan2(p.z, p.x), k = PI / 4, aa = (fract(a / k) - .5) * k; float3 b = float3(cos(aa) * r, p.y, sin(aa) * r);  // eight bolts on each flange
  d = min(d, cyl(b - float3(.106, .196, 0), .0095, .010, .002)); d = min(d, cyl(b - float3(.110, .576, 0), .0095, .010, .002)); d = min(d, cyl(b - float3(.121, .068, 0), .0095, .010, .002));
  float3 s = float3(p.y - .43, abs(p.x) - .12, p.z); d = smin(d, cyl(s, .052, .045, .005), .02); float cap = cyl(s - float3(0, .055, 0), .062, .018, .006); cap = min(cap, cyl(s - float3(0, .085, 0), .018, .015, .003));
  float3 f = float3(p.y - .40, p.z - .13, p.x); d = smin(d, cyl(f, .068, .045, .005), .02); cap = min(cap, cyl(f - float3(0, .055, 0), .080, .020, .007)); cap = min(cap, cyl(f - float3(0, .090, 0), .021, .016, .003));
  if (cap < d) { d = cap; m = CAPS; }
  return d - .0016 * n3(p * 150) - .0020 * n3(p * 38) - .0014 * smoothstep(.5f, .56f, fbm(p * 24, 3)) - .0008 * smoothstep(.60f, .63f, fbm(p * 31 + 5, 4));
}
static Hit map(float3 p) {
  Hit h = {1e3, 0, 0}; float3 id; float tone = 0;
  float w = rect(p.xy - WC, WS);
  if (p.z < .06) { float bh = p.z > -.03 ? brickH(p.xy, id) : 0; add(h, max((p.z - bh) * .75, -w), BRICK); } else add(h, p.z - .03, BRICK);
  float grit = .0012 * n3(p * 130) + .0025 * n3(p * 17);
  add(h, box(p - float3(WC.x, WC.y - WS.y - .055, .01), float3(WS.x + .09, .055, .075), .006) + grit, STONE);
  add(h, box(p - float3(WC.x, WC.y + WS.y + .095, -.04), float3(WS.x + .13, .095, .062), .006) + grit, STONE);
  add(h, box(p - float3(0, .12, 0), float3(30, .20, .028), .008) + grit, STONE);  // the plinth
  if (w < .1 && p.z < .15) {
    float3 q = p - float3(WC, -.10); float o = abs(rect(q.xy, WS - .035)) - .035, f = max(o, abs(q.z) - .035);
    f = min(f, box(q - float3(0, .0, .004), float3(WS.x, .030, .030), .004)); f = min(f, box(q - float3(0, .44, -.012), float3(.013, .43, .014), .003));
    add(h, f + .0009 * n3(p * float3(90, 9, 90)) + .0012 * smoothstep(.52f, .56f, fbm(p * float3(38, 13, 38), 3)), FRAME);
    add(h, max(abs(q.z + .02) - .0015, rect(q.xy, WS - .04)), GLASS);
    float y = q.y / .034, row = floor(y), drop = step(-12.5, row); float ly = (fract(y) - .5) * .034 + .0015 * sin(q.x * 9 + row), z = q.z + .085 + .004 * sin(row * 2.1 + q.x * 3), tilt = .62 + .10 * sin(row * 7.7) + .35 * smoothstep(.12f, .0f, abs(q.x - .22)) * step(abs(q.y + .06), .07);
    if (drop > 0) add(h, max(max(abs(ly * cos(tilt) + z * sin(tilt)) - .0009, abs(z * cos(tilt) - ly * sin(tilt)) - .017), abs(q.x) - WS.x + .06) * .7, BLIND, row);
  }
  add(h, max(max(p.z + 1.6, -1e3f), -1e3f), ROOM);
  float3 pp = p - float3(.36, 0, .085); if (abs(pp.x) < .3 && p.z < .4) {
    float br = fract(p.y / 1.15 + .3) - .5, c = length(pp.xz) - .044; c = min(c, max(length(pp.xz) - .056, abs(br * 1.15) - .035)); c = min(c, box(float3(pp.x, br * 1.15, pp.z + .06), float3(.10, .014, .03), .004));
    add(h, (c - .0014 * smoothstep(.5f, .56f, fbm(p * 19 + 2, 4))) * .9, PIPE);
  } else add(h, max(length(pp.xz) - .16, .02f), PIPE);  // always there, or a long step would end inside it
  float gy = 0;
  if (p.z < 2.60) { gy = p.y < .05 ? slabH(p.xz) : 0; add(h, max((p.y - gy) * .8, p.z - 2.60), SLAB); }
  { float seg = fract(p.x / 1.8 + .17) * 1.8 - .9; add(h, box(float3(seg, p.y + .15, p.z - 2.68), float3(.897, .152, .078), .014) + .0022 * n3(p * 75) + .004 * n3(p * 11), KERB); }
  if (p.z > 2.55) { float r = p.y < -.05 ? roadH(p.xz) : -.12; if (p.z > 2.75) gy = max(r, POOL); add(h, max((p.y - r) * .7, 2.7 - p.z), ROAD); add(h, max(p.y - POOL, 2.75 - p.z), WATER); }
  if (p.y < .14) { add(h, leaf(p, .21, 0, float3(0, gy, 0), tone), LEAF, tone); add(h, leaf(p + float3(.08, 0, .05), .27, 40, float3(0, gy, 0), tone), LEAF, tone); }
  float3 hp = p - float3(1.12, 0, 1.95); if (length(hp - float3(0, .35, 0)) < .52) { int m; float c = .5, s = .866; float d = hydrant(float3(c * hp.x - s * hp.z, hp.y, s * hp.x + c * hp.z), m); add(h, d * .8, m); } else add(h, length(hp - float3(0, .35, 0)) - .46, HYDRANT);
  return h;
}
static bool march(float3 o, float3 d, float far_, thread float &t, thread Hit &h, float cone) {
  t = .0015; for (int i = 0; i < 260 && t < far_; i++) { h = map(o + d * t); if (h.d < .00022 + cone * t) return true; t += h.d; } return false;
}
static float3 normal(float3 p, float e) {
  float3 n = 0; for (int i = 0; i < 4; i++) { float3 k = .5773 * (2 * float3(((i + 3) >> 1) & 1, (i >> 1) & 1, i & 1) - 1); n += k * map(p + k * e).d; } return normalize(n);
}
static float3 sky(float3 d) {
  float y = max(d.y, 0.f), s = max(dot(d, normalize(SUN)), 0.f);
  float3 c = mix(float3(.62, .74, .92), float3(.13, .27, .62), pow(y, .55)) * 1.15 + float3(1., .80, .55) * (.35 * pow(s, 8) + .9 * pow(s, 90));
  float cl = smoothstep(.50f, .72f, fbm(float3(d.xz / (y + .22) * 1.6, 3), 5)); c = mix(c, float3(1.25, 1.18, 1.10), cl * .75 * smoothstep(.02f, .25f, d.y));
  if (d.z > 0) {  // the other side of the street, 16 m away: only mirrored and as a dim warm light
    float u = d.x / d.z * 16, v = d.y / d.z * 16 + 1.5, bl = floor(u / 7.5), top = 11 + 6 * h2(bl, 3);
    if (v < top) { float3 w = mix(float3(.30, .17, .12), float3(.42, .38, .32), h2(bl, 9)); float2 g = float2(fract(u / 2.5), fract(v / 3.3)); float pane = step(.3, g.x) * step(g.x, .7) * step(.25, g.y) * step(g.y, .78); w = mix(w * (.8 + .4 * n3(float3(u * 3, v * 3, 1))), float3(.10, .13, .17), pane); c = w * .55; }
  }
  return d.y < 0 && d.z <= 0 ? float3(.12) : c;
}
static float gobo(float3 p) {  // the crown of a tree out of the picture breaks the sun into flecks
  float3 s = normalize(SUN); float2 q = (p + s * ((6 - p.y) / s.y)).xz;
  float a = fbm(float3(q * 1.1, 2), 3) * .75 + n3(float3(q * 5.5, 7)) * .25, crown = smoothstep(-1.2f, 1.4f, q.x - 3.1 + .5 * sin(q.y));
  return mix(1.f, smoothstep(.44f, .56f, a), crown);
}
struct Mat { float3 c; float rough, metal, f0; };
static Mat surface(float3 p, float3 n, Hit h) {
  Mat m = {float3(.5), .8, 0, .04}; float big = fbm(p * 1.3, 4), mid = fbm(p * 7, 4), fine = n3(p * 240);
  float low = smoothstep(.75f, .02f, p.y + .35 * (big - .5)), runs = smoothstep(.40f, .85f, n3(float3(p.x * 7 + .5 * n3(p * 6), p.y * 1.6, 2)) * .55 + n3(float3(p.x * 31, p.y * 3.1, 5)) * .25 + mid * .25);
  if (h.m == BRICK) {
    float3 id; brickH(p.xy, id); float mortar = smoothstep(-.0035f, .0015f, id.z);
    float3 b = mix(float3(.255, .085, .052), float3(.36, .150, .092), id.x); b = mix(b, float3(.125, .058, .046), smoothstep(.80f, .86f, id.y)); b = mix(b, float3(.40, .225, .15), smoothstep(.90f, .95f, id.x));
    b = mix(b, float3(dot(b, float3(.35, .5, .15))) * float3(1.12, .98, .90), .30); b *= mix(.62f, 1.18f, smoothstep(.28f, .66f, fbm(p * .75 + 3, 4))) * (.80 + .4 * id.y); b *= .72 + .56 * n3(float3(p.xy * 48, id.x * 9)); b *= .86 + .28 * fine; b = mix(b, float3(.42, .39, .35), .42 * smoothstep(.56f, .76f, mid) * smoothstep(.45f, .65f, big));  // salts bloom out of old brick
    m.c = mix(b, float3(.33, .305, .27) * (.65 + .6 * n3(p * 95)), mortar);
    float sill = smoothstep(WS.x + .10, WS.x + .02, abs(p.x - WC.x)) * smoothstep(WC.y - WS.y - 1.0, WC.y - WS.y - .1, p.y) * step(p.y, WC.y - WS.y);
    m.c *= 1 - .50 * runs * max(sill, .35f * big) - .42 * low * (.5 + .8 * mid); m.c *= mix(1.f, .55f, smoothstep(.50f, .72f, n3(float3(p.x * 2.1, p.y * .35, 9))) * smoothstep(.4f, .7f, mid)); m.c = mix(m.c, float3(.075, .085, .040), .55 * smoothstep(.30f, .02f, p.y) * smoothstep(.45f, .62f, mid)); m.rough = .90;
  } else if (h.m == STONE) { m.c = float3(.40, .37, .32) * (.70 + .55 * mid) * (.85 + .3 * fine); m.c *= 1 - .50 * runs * smoothstep(.9f, .2f, n.y) - .40 * low; m.c = mix(m.c, float3(.10, .10, .085), .55 * smoothstep(.5f, .7f, big) * max(n.y, 0.f)); m.rough = .85; }
  else if (h.m == SLAB) {
    float2 q = float2(p.x / 1.52 + .31, p.z / 1.30); float2 id; float2 l = (fract(q) - .5) * float2(1.52, 1.30); float e = -rect(l, float2(.76, .65));
    m.c = float3(.335, .318, .285) * (.80 + .22 * h2(q.x, q.y)) * (.62 + .72 * fbm(p * 2.6, 5)) * (.78 + .44 * n3(p * 310)); m.c *= 1 - .55 * smoothstep(.030f, .0f, e);
    float2 g = cells(p.xz * 3.1, id); if (h2(id.x + 9, id.y) > .62) m.c = mix(m.c, float3(.055, .052, .050), .75 * smoothstep(.075f, .055f, g.x + .02 * (n3(p * 60) - .5)));  // trodden chewing gum
    m.c *= 1 - .5 * smoothstep(.35f, .0f, p.z) - .35 * smoothstep(.58f, .72f, fbm(p * float3(1.1, 1, 1.9) + 7, 4)); m.c = mix(m.c, float3(.07, .085, .035), smoothstep(.014f, .003f, e) * smoothstep(.48f, .6f, n3(p * 4)) * .8); m.rough = .82;
  } else if (h.m == KERB) { float sp = n3(p * 330); m.c = mix(float3(.30, .29, .275), mix(float3(.09), float3(.46, .44, .41), step(.5, n3(p * 190 + 5))), smoothstep(.45f, .7f, sp)) * (.65 + .6 * mid); m.c *= 1 - .55 * smoothstep(-.02f, -.12f, p.y); m.c = mix(m.c, float3(.035), .6 * smoothstep(.55f, .7f, fbm(p * float3(2, 9, 9), 3))); m.rough = .72; }
  else if (h.m == ROAD) {
    float2 id; float2 c = cells(p.xz * 105, id); float s = h2(id.x, id.y), worn = smoothstep(.3f, .7f, n3(float3(p.xz * 1.7, 2)));
    m.c = mix(float3(.040, .039, .038), mix(float3(.10, .097, .092), float3(.20, .19, .175), s), smoothstep(.62f, .25f, c.x) * (.35 + .65 * worn)); m.c *= .72 + .55 * fbm(p * 1.9, 4);
    m.c = mix(m.c, float3(.115, .10, .08), .55 * smoothstep(3.7f, 2.8f, p.z) * smoothstep(.35f, .6f, mid)); float wet = smoothstep(.022f, .002f, p.y - POOL + .008 * (mid - .5)); m.c *= mix(1.f, .42f, wet); m.rough = mix(.86f, .22f, wet); m.f0 = mix(.04f, .025f, wet);
  } else if (h.m == WATER) { m.c = float3(.02, .017, .013); m.rough = .0; m.f0 = .02; }
  else if (h.m == FRAME) { float chip = smoothstep(.52f, .56f, fbm(p * float3(38, 13, 38), 3)); m.c = mix(float3(.055, .105, .080) * (.8 + .4 * mid), float3(.27, .20, .135) * (.6 + .7 * n3(p * float3(260, 14, 260))), chip); m.rough = mix(.42f, .85f, chip); }
  else if (h.m == BLIND) { m.c = float3(.56, .53, .46) * (.8 + .3 * h2(h.t, 2)) * (.8 + .3 * mid); m.rough = .5; }
  else if (h.m == PIPE) { float r = smoothstep(.5f, .56f, fbm(p * 19 + 2, 4)); m.c = mix(float3(.105, .115, .100), mix(float3(.13, .060, .030), float3(.22, .105, .050), fine), r) * (.7 + .5 * mid); m.rough = mix(.40f, .92f, r); }
  else if (h.m == HYDRANT || h.m == CAPS) {
    float3 q = p - float3(1.12, 0, 1.95); float r = smoothstep(.50f, .56f, fbm(q * 24, 3)), up = smoothstep(.2f, .0f, p.y);
    m.c = h.m == CAPS ? float3(.34, .34, .33) : mix(float3(.27, .030, .022), float3(.36, .105, .075), smoothstep(.2f, .9f, n.y) * .8); m.c *= .62 + .62 * mid; m.c = mix(m.c, float3(.34, .30, .22), .8 * smoothstep(.60f, .63f, fbm(q * 31 + 5, 4))); float ru = saturate(.75 * r + .7 * up * mid); m.c = mix(m.c, mix(float3(.10, .040, .020), float3(.30, .125, .045), fine), ru); m.rough = mix(h.m == CAPS ? .42f : .40f + .25f * mid, .92f, ru); m.metal = h.m == CAPS ? .6 * (1 - ru) : 0; m.c *= 1 - .3 * smoothstep(.55f, .7f, n3(p * float3(30, 3, 30)));
  } else if (h.m == LEAF) { m.c = mix(mix(float3(.26, .115, .030), float3(.36, .22, .055), h.t), float3(.115, .058, .028), smoothstep(.25f, .6f, h2(h.t * 91, 3))) * (.65 + .7 * n3(p * 130)); m.rough = .55; }
  else if (h.m == ROOM) { m.c = float3(.05, .045, .04); }
  return m;
}
static float3 cosine(float3 n, thread uint &s) { float a = rnd(s) * 2 * PI, z = rnd(s) * 2 - 1, r = sqrt(max(0.f, 1 - z * z)); return normalize(n + .9999 * float3(r * cos(a), r * sin(a), z)); }
static float3 lobe(float3 r, float rough, thread uint &s) {
  float a = rough * rough, u = rnd(s), ph = rnd(s) * 2 * PI, c = sqrt((1 - u) / (1 + (a * a - 1) * u)), sn = sqrt(max(0.f, 1 - c * c));
  float3 t = normalize(cross(abs(r.y) > .9 ? float3(1, 0, 0) : float3(0, 1, 0), r)), b = cross(r, t); return t * (sn * cos(ph)) + b * (sn * sin(ph)) + r * c;
}
kernel void trace(texture2d<float, access::read_write> acc [[texture(0)]], constant Cam &c [[buffer(0)]], uint2 id [[thread_position_in_grid]]) {
  uint s = id.x * 1973u + id.y * 9277u + c.frame * 26699u + 1u; pcg(s); pcg(s);
  float3 f = normalize(c.at.xyz - c.eye.xyz), r = normalize(cross(f, float3(0, 1, 0))), u = cross(r, f);
  float2 px = (float2(id) + float2(rnd(s), rnd(s)) - .5 * float2(c.w, c.h)) / c.h * c.eye.w;
  float3 d = normalize(f + r * px.x - u * px.y), o = c.eye.xyz; float focus = c.at.w / dot(d, f);
  { float a = rnd(s) * 2 * PI, q = sqrt(rnd(s)) * .0045; float3 l = (r * cos(a) + u * sin(a)) * q; d = normalize(d * focus - l); o += l; }
  float3 L = 0, T = 1, sun = normalize(SUN); bool mirror = true;
  for (int b = 0; b < 6; b++) {
    float t; Hit h; if (!march(o, d, 40, t, h, b ? .0004 : .00012)) { float3 e = sky(d); if (mirror && b && dot(d, sun) > .9999) e += 40; L += T * e; break; }
    float3 p = o + d * t; if (h.m == ROOM) { L += T * .012; break; }
    float3 n = normal(p, max(.0004f, t * .00022f)); if (h.m == WATER) n = float3(0, 1, 0); if (h.m == GLASS) n = float3(.002 * sin(p.y * 3), .003 * sin(p.x * 4 + p.y), 1), n = normalize(n);
    if (dot(n, d) > 0) n = -n; Mat m = surface(p, n, h); float cs = saturate(-dot(n, d));
    float F = m.f0 + (1 - m.f0) * pow(1 - cs, 5.f) * (1 - .8 * m.rough); float3 off = p + n * .0012;
    if (h.m == GLASS) { float dirt = .10 + .25 * smoothstep(.45f, .7f, fbm(p * float3(5, 3, 5), 4)); F = min(1.f, 2 * F);
      if (rnd(s) < F) { d = reflect(d, n); o = p + n * .004; mirror = true; continue; } if (rnd(s) > dirt * .35) { o = p + d * .006; T *= .90; mirror = true; continue; } m.c = float3(.30, .28, .25); m.rough = .9; }
    if (m.metal > 0) F = mix(F, dot(m.c, float3(.33)), m.metal);
    float P = clamp(F, .04f, .96f); bool spec = rnd(s) < P; if (h.m == WATER) spec = rnd(s) < (P = max(F, .02f));
    if (h.m != WATER || !spec) {  // the sun itself, a disc
      float a = rnd(s) * 2 * PI, q = sqrt(rnd(s)) * .0055; float3 st = normalize(cross(sun, float3(0, 1, 0))), l = normalize(sun + (st * cos(a) + cross(sun, st) * sin(a)) * q); float nl = dot(n, l);
      if (nl > 0 || h.m == LEAF) { float g = gobo(p); float tt; Hit hh; bool dark = g < .01; float through = 1; if (!dark) { float3 so = off; for (int k = 0; k < 3; k++) { dark = march(so, l, 9, tt, hh, .0006); if (dark && hh.m == GLASS) { so += l * (tt + .006); through *= .85; dark = false; } else break; } }
        if (!dark) { float3 hv = normalize(l - d); float nh = saturate(dot(n, hv)), al = max(m.rough * m.rough, .02f), k = nh * nh * (al * al - 1) + 1, D = al * al / (PI * k * k), nll = max(nl, 0.f); float3 fr = mix(float3(m.f0), m.c, m.metal) ; fr += (1 - fr) * pow(1 - saturate(dot(hv, l)), 5.f);
          float3 e = m.c * (1 - m.metal) / PI * nll + min(fr * D * .25 / max(max(nll, .05f) * max(cs, .05f), .02f) * nll * smoothstep(0.f, .3f, nll), 4.f); if (h.m == LEAF) e += m.c * .22 * abs(nl); L += min(T * e * float3(14.5, 11.0, 7.4) * g * through, 9.f); } } }
    if (spec) { T *= (m.metal > 0 ? mix(float3(1), m.c / max(dot(m.c, float3(.33)), .01f), m.metal) : float3(1)) * F / P; d = h.m == WATER ? reflect(d, n) : reflect(d, lobe(n, max(m.rough, .03f), s)); if (dot(d, n) <= 0) break; mirror = h.m == WATER; }
    else { T *= m.c * (1 - m.metal) * (1 - F) / (1 - P); d = cosine(n, s); mirror = false; }
    o = off; if (b > 2) { float k = min(max(T.x, max(T.y, T.z)), .95f); if (rnd(s) > k) break; T /= k; }
  }
  if (any(isnan(L)) || any(isinf(L))) L = 0;
  float4 old = c.frame ? acc.read(id) : float4(0); acc.write(old + float4(min(L, 14.f), 1), id);
}
static float3 film(float3 c) {  // the AgX curve (Troy Sobotka, polynomial by Benjamin Wrensch)
  const float3x3 A = float3x3(float3(.842479, .0423283, .0423757), float3(.0784336, .878469, .0784336), float3(.0792237, .0791661, .879143));
  const float3x3 B = float3x3(float3(1.19687901, -.05289685, -.05297163), float3(-.09802088, 1.15190313, -.09804345), float3(-.09902974, -.09896118, 1.15107368));
  c = saturate((log2(max(A * c, 1e-10f)) + 12.47393) / 16.5); float3 x2 = c * c, x4 = x2 * x2;
  c = 15.5 * x4 * x2 - 40.14 * x4 * c + 31.96 * x4 - 6.868 * x2 * c + .4298 * x2 + .1191 * c - .00232;
  float l = dot(c, float3(.2126, .7152, .0722)); c = pow(max(c, 0.f), 1.16f); c = l + 1.16 * (c - l); return saturate(B * c);
}
kernel void develop(texture2d<float, access::read> acc [[texture(0)]], texture2d<float, access::write> out [[texture(1)]], constant Cam &c [[buffer(0)]], uint2 id [[thread_position_in_grid]]) {
  float4 a = acc.read(id); float3 v = a.rgb / a.w, glow = 0; float k = 0; uint s = id.x + id.y * 7919u; pcg(s); pcg(s);
  for (int i = 0; i < 48; i++) { float r = sqrt((i + .5) / 48) * c.h * .03, g = i * 2.39996; int2 q = int2(id) + int2(r * cos(g), r * sin(g)); if (all(q >= 0) && q.x < int(c.w) && q.y < int(c.h)) { float4 e = acc.read(uint2(q)); glow += max(e.rgb / e.w - 1.2, 0.f); k++; } }
  v += glow / max(k, 1.f) * .10; float2 u = (float2(id) / float2(c.w, c.h) - .5) * 2; v *= 1 - .20 * dot(u, u) * .5;
  v = film(v * .80); v += (rnd(s) + rnd(s) - 1) * .010; out.write(float4(saturate(v), 1), id);
}

#ifdef BAKE
// ---- pictures for the game: the same surfaces, seen straight on. first: colour round 1 and height 0..1; second: slope right and along +v, roughness, shade in the hollows
constant float2 WALL = float2(2.255, 1.812), LANE = float2(2.3, 2.3);
constant float LOW = -.0165, RANGE = .020;  // Renderer: the same depth in P_WALL
static float roadGrain(float2 p) { float2 id; float2 c = cells(p * 105, id); return .0036 * (1 - smoothstep(.15f, .75f, c.x)) * (.4 + .6 * h2(id.x, id.y)) * (.55 + .45 * smoothstep(.3f, .7f, n3(float3(p * 1.7, 2)))) - .0012 * n3(float3(p * 420, 1)); }
static float high(float2 p, bool road) { float3 id; return road ? roadGrain(p) : brickH(p, id); }
static float tiled(float2 p, float2 P, bool road) {  // towards the right and upper edge it runs over into what lies beyond the left and lower one
  p = fract(p / P) * P; float2 w = smoothstep(P - .22, P, p); float a = high(p, road); if (w.x > 0) a = mix(a, high(p - float2(P.x, 0), road), w.x);
  if (w.y > 0) { float b = high(p - float2(0, P.y), road); if (w.x > 0) b = mix(b, high(p - P, road), w.x); a = mix(a, b, w.y); } return a;
}
static float3 tone(float2 p, bool road) {
  float fine = n3(float3(p * 240, 3)), mid = fbm(float3(p * 7, 1), 4);
  if (road) { float2 id; float2 c = cells(p * 105, id); float s = h2(id.x, id.y), worn = smoothstep(.3f, .7f, n3(float3(p * 1.7, 2)));
    return mix(float3(.052, .051, .050), mix(float3(.10, .097, .092), float3(.20, .19, .175), s), smoothstep(.62f, .25f, c.x) * (.35 + .65 * worn)) * (.80 + .4 * mid) / .088; }
  float3 id; brickH(p, id); float m = smoothstep(-.0035f, .0015f, id.z); float b = (.72 + .56 * n3(float3(p * 48, id.x * 9))) * (.86 + .28 * fine); b = mix(b, 1.9, .30 * smoothstep(.58f, .78f, mid));
  return mix(b, .65 + .6 * n3(float3(p * 95, 2)), m);
}
kernel void bake(texture2d<float, access::write> o1 [[texture(0)]], texture2d<float, access::write> o2 [[texture(1)]], constant Cam &c [[buffer(0)]], uint2 id [[thread_position_in_grid]]) {
  bool road = c.pad == 1; float2 P = road ? LANE : WALL, p = (float2(id) + .5) / float2(c.w, c.h) * P, w = smoothstep(P - .22, P, p); float e = P.x / c.w * .75, h = tiled(p, P, road);
  float3 k = mix(mix(tone(p, road), tone(p - float2(P.x, 0), road), w.x), mix(tone(p - float2(0, P.y), road), tone(p - P, road), w.x), w.y);
  float2 g = float2(tiled(p + float2(e, 0), P, road) - tiled(p - float2(e, 0), P, road), tiled(p + float2(0, e), P, road) - tiled(p - float2(0, e), P, road)) / (2 * e);
  float shade = 0; for (int i = 0; i < 16; i++) { float a = i * 2.39996, q = (road ? .0015 : .003) + (road ? .006 : .015) * i / 16; shade += saturate((tiled(p + q * float2(cos(a), sin(a)), P, road) - h) / q); }
  o1.write(float4(k, road ? 1 : saturate((h - LOW) / RANGE)), id); o2.write(float4(-g, road ? .86 : .90 - .1 * k.x * .3, saturate(1 - 1.5 * shade / 16)), id);
}
#endif
