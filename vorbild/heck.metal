// The tail of the yellow 1956 Stanier at night, after GTA VI picture autos/21: fin, stepped chrome housing, ruby lens, five ribbed trim, lid with its handle bar.
// Metres in the frame of the game's car: x forwards from the tail, y up, z sideways (both sides alike). Rendered by vorbild.mm.
#include <metal_stdlib>
using namespace metal;
constant float PI = 3.14159265;
struct Cam { float4 eye, at; uint w, h, frame, pad; };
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
static float box(float3 p, float3 b, float r) { float3 q = abs(p) - b + r; return length(max(q, 0.f)) + min(max(q.x, max(q.y, q.z)), 0.f) - r; }
static float rect(float2 p, float2 b) { float2 q = abs(p) - b; return length(max(q, 0.f)) + min(max(q.x, q.y), 0.f); }
static float cyl(float3 p, float r, float h, float e) { float2 d = float2(length(p.xz) - r, abs(p.y) - h) + e; return min(max(d.x, d.y), 0.f) + length(max(d, 0.f)) - e; }
static float smin(float a, float b, float k) { float h = max(k - abs(a - b), 0.f) / k; return min(a, b) - h * h * k * .25; }

static float smax(float a, float b, float k) { return -smin(-a, -b, k); }
static float seg(float2 p, float2 a, float2 b) { p -= a; b -= a; return length(p - b * saturate(dot(p, b) / dot(b, b))); }
enum { YELLOW = 1, PEARL, CHROME, BLACK, LENS, PLATE, GLASS, ROAD };
struct Hit { float d; int m; float t; };
static void add(thread Hit &h, float d, int m, float t = 0) { if (d < h.d) { h.d = d; h.m = m; h.t = t; } }

// ---- the plan: the same numbers build the car in the game (CarBuild, VK_CLASSIC)
constant float LY = .905, LZ = .785;                                                             // middle of the lamp
static float side(float y) { return .885 - .30 * (y - .62) * (y - .62); }                       // half width of the body
static float ridge(float x) { return 1.165 - .125 * x; }                                         // top of the fin
static float finW(float x, float y) { return .100 * pow(saturate((ridge(x) - y) / .25), .50f); } // half thickness of the fin
static float finX(float y) { return .004 - .42 * (y - LY); }                                    // its slanting end
static float flank(float x, float y) { return max(side(y), LZ + finW(x, y)); }                       // the skin the trim sits on
static float trimY(float x) { return .872 - .050 * x; }
static float deckY(float a) { float k = saturate(a / .70); return .925 + .080 * (1 - k * k); }
constant float ROLL = .20, REAR = .035;
static float faceX(float y, float a) { float c = deckY(a) - ROLL; return y > c ? REAR + ROLL - sqrt(max(ROLL * ROLL - (y - c) * (y - c), 0.f)) : REAR; }
static float tube(float x, float r, float x0, float x1, float R, float w, float e) { return rect(float2(x - (x0 + x1) * .5, r - R), float2((x1 - x0) * .5 - e, w - e)) - e; }

static float word(float2 p) {  // Stanier, written with a wire
  p.x += p.y * -.28; float d = 1; float x = 0;
  #define G(a, b, c, e) d = min(d, seg(p - float2(x, 0), float2(a, b), float2(c, e)));
  G(.8, .9, .3, 1) G(.3, 1, .05, .75) G(.05, .75, .7, .35) G(.7, .35, .45, 0) G(.45, 0, 0, .12) x += 1; G(.2, .85, .2, .1) G(.2, .1, .5, 0) G(0, .6, .5, .6) x += .65;
  G(.5, .55, .1, .5) G(.1, .5, .05, .08) G(.05, .08, .45, .12) G(.5, .55, .5, 0) x += .7; G(.05, .55, .05, 0) G(.05, .35, .35, .55) G(.35, .55, .5, 0) x += .7; G(.1, .55, .1, 0) x += .3;
  G(.05, .3, .5, .35) G(.5, .35, .3, .58) G(.3, .58, .05, .3) G(.05, .3, .2, 0) G(.2, 0, .55, .08) x += .7; G(.05, .55, .05, 0) G(.05, .35, .4, .55) return d;
  #undef G
}
static float body(float3 p, float a) {
  float r = ROLL; float2 q = float2(REAR + r - p.x, p.y - deckY(a) + r); float prof = length(max(q, 0.f)) + min(max(q.x, q.y), 0.f) - r;
  float d = smax(smax(prof, a - side(p.y), .055), .26 - p.y, .06);
  float s = a - LZ, w = finW(p.x, p.y), f = max(max(abs(s) - w, finX(p.y) + .026 - p.x), max(.78 - p.y, p.y - ridge(p.x))); d = smin(d, f * .80, .050);
  float seam = min(abs(a - .640), 1.f); if (p.x < 1.1) d += .0045 * smoothstep(.0045f, .0012f, seam) * smoothstep(.36f, .40f, p.y);
  return d;
}
static Hit map(float3 p) {
  Hit h = {1e9, 0, 0}; add(h, p.y, ROAD);
  float a = abs(p.z), d = body(p, a), sw = flank(p.x, p.y), ty = trimY(p.x); add(h, d, (a > .66 && p.x > .02 ? p.y > ty - .035 : p.y > .775) ? YELLOW : PEARL);
  // chrome cap on the end of the fin: a rim, and upright ribs set back inside it
  float s = a - LZ, w = finW(p.x, p.y), x0 = finX(p.y);
  if (p.y > .88 && p.x < .3) { float top = p.y - ridge(p.x) - .004, c = max(max(abs(s) - w - .0045, top), abs(p.x - x0 - .006) - .021); float in = max(max(abs(s) - w + .011, p.y - ridge(p.x) + .018), p.x - x0 - .010);
    c = smax(c, -in, .004); add(h, c * .8, CHROME); float rib = abs(s) < .010 ? -.008 : .010 - .011 * sqrt(abs(cos((abs(s) - .010) * PI / .0092))); add(h, max(max(abs(s) - w + .008, p.y - ridge(p.x) + .012), max(x0 + rib - p.x, p.x - x0 - .03)) * .55, CHROME, 1); }
  // the lamp's housing, turned round x: an outer cup with two grooves and a peak, a sleeve inside it, the lens at the bottom of a cone
  float3 l = float3(p.x, p.y - LY, s); float r = length(l.yz);
  if (r < .22 && p.x < .25 && p.x > -.25) { float up = saturate(l.y / .13), peak = -.052 - .036 * smoothstep(.0f, 1.f, up);
    float cup = tube(l.x, r, peak, .075, .124, .006, .0045); cup += .0022 * (smoothstep(.0045f, .001f, abs(l.x - .012)) + smoothstep(.0045f, .001f, abs(l.x + .022))); add(h, cup, CHROME);
    add(h, max(r - .122, abs(l.x - .012) - .012), BLACK);
    float R = .092 + .006 * smoothstep(-.02f, -.12f, l.x); add(h, tube(l.x, r, -.112, .01, R, .0055, .005), CHROME); add(h, length(float2(l.x + .112, r - .096)) - .0075, CHROME);
    float cone = .078 + .013 * saturate((-.062 - l.x) / .05); add(h, max(abs(r - cone) - .004, abs(l.x + .078) - .034) * .8, CHROME, 2);
    float dome = -.066 - .026 * sqrt(saturate(1 - r * r / .0064)); add(h, max(r - .079, max(dome - l.x, l.x + .030)) * .6, LENS); }
  // five ribs along the flank, their end piece, and the spear under them
  if (a > .7) { float v = p.y - ty, rib = .006 + .0085 * sqrt(abs(cos(v * PI / .0172))); add(h, max(max(abs(v) - .043, .082 - p.x), max(a - sw - rib, sw - .02 - a)) * .6, CHROME); add(h, box(float3(p.x - .074, v, a - sw), float3(.0075, .050, .019), .004), CHROME);
    float sx = p.x - .10, tip = .021 * sqrt(saturate(sx / .16)); add(h, (length(float2((p.y - .610 + .03 * p.x) , (a - sw) * 1.15)) - max(tip, .0005f)) * .6 + max(-sx, 0.f) * .7, CHROME); }
  // handle bar across the lid with its row of slots, plate, badge, lettering, bumper
  if (p.x < .4 && a < .75) { float fx = faceX(.792, a); float3 b = float3(p.x - fx + .004, p.y - .792, a); float slot = a < .30 ? smoothstep(-.3f, .3f, cos(a * 2 * PI / .034)) : 0; float bar = length(b.xy) - .021 + .009 * slot; add(h, max(bar, a - .612) * .8, slot > .6 ? BLACK : CHROME); add(h, box(b - float3(.010, 0, 0), float3(.012, .026, .618), .003), BLACK);
    add(h, box(float3(p.x - REAR + .014, p.y - .655, p.z), float3(.004, .078, .155), .003), PLATE);
    float e = length(float2(p.y - .862, p.z) * float2(1, 1.7)); add(h, max(e - .026, abs(d) - .007 + .004 * smoothstep(.0f, .026f, e)) * .7, e < .017 ? BLACK : CHROME);
    float2 q = float2(p.z + .19, p.y - .915) / .066; if (abs(p.z) < .26 && abs(p.y - .945) < .06) add(h, max(word(q) * .066 - .0036, abs(d) - .0045) * .6, CHROME); }
  add(h, smax(box(float3(p.x + .035, p.y - .40, p.z), float3(.055, .058, .93), .045), 0 - 1.f, .01), CHROME);
  { float3 b = float3(p.x + .06, p.y - .50, a - .36); add(h, length(float3(max(abs(b.x) - .05, 0.f), b.y * .75, b.z)) - .045, CHROME); }
  // the roof far in front, out of focus
  { float3 c = p - float3(2.0, 1.02, 0); float g = (length(c / float3(1.25, .46, .70)) - 1) * .46; add(h, g, p.y > 1.37 ? YELLOW : abs(p.y - 1.36) < .012 ? CHROME : GLASS); }
  return h;
}
static bool march(float3 o, float3 d, float far_, thread float &t, thread Hit &h, float cone) {
  t = 0; for (int i = 0; i < 260; i++) { h = map(o + d * t); if (h.d < cone * max(t, .15f)) return true; t += h.d * .78; if (t > far_) return false; } return h.d < .002;
}
static float3 normal(float3 p, float e) { float3 n = 0; for (int i = 0; i < 4; i++) { float3 k = .5773 * (2 * float3(((i + 3) >> 1) & 1, (i >> 1) & 1, i & 1) - 1); n += k * map(p + e * k).d; } return normalize(n); }

// ---- the night: dark blue sky, a promenade of neon behind the camera, lamps
constant float3 LAMP = float3(-3.0, 3.1, -1.5), KEY = float3(78, 64, 46); constant float LR = .34;    // the street lamp that lights the scene, over the left shoulder
constant float3 FAR = float3(9.0, 7.0, 0.35);                                                     // the lamp in the picture
static float palm(float2 q, float lean, float seed, thread float &tone) {  // q from the crown, in crowns; 1 inside
  float in = 0; float tx = q.x - lean * q.y * q.y * .10; if (q.y < 0 && abs(tx) < .055 - .006 * q.y) { tone = .75 + .25 * smoothstep(.1f, .4f, fract(q.y * 11)); return 2; }
  for (int i = 0; i < 15; i++) { float an = -.45 + (i + .6 * h2(i, seed)) / 15 * 4.05, len_ = .85 + .4 * h2(i, seed + 3); float2 dir = float2(cos(an), sin(an)); float u = clamp(dot(q, dir) , 0.f, len_); float2 c = dir * u; c.y -= .55 * u * u; float2 e = q - c; float sp = u / len_;
    float wd = .125 * sin(min(sp * 1.15 + .10, 1.f) * PI) * (.45 + .55 * step(.35f, fract(u * 19 + abs(dot(e, float2(-dir.y, dir.x))) * 6))); if (length(e) < wd && u > .02) { in = 1; tone = .5 + .8 * h2(i, seed + 9); } }
  return in;
}
static float3 night(float3 d, bool direct) {
  float3 c = mix(float3(.0085, .0110, .0200), float3(.0020, .0036, .0110), saturate(d.y * 1.7));
  if (d.y < 0) c = float3(.010, .009, .010);
  if (direct && d.x > .2) { float3 F0 = normalize(float3(.62, .24, .54)), R0 = normalize(cross(F0, float3(0, 1, 0))), U0 = cross(R0, F0); float2 q = float2(dot(d, R0), dot(d, U0)) / dot(d, F0); float tn = 1;    // palms ahead, placed in the picture's own plane
    const float3 P[4] = {float3(.265, .250, .125), float3(.440, .400, .170), float3(.470, .070, .105), float3(.300, .010, .085)};
    for (int i = 0; i < 4; i++) if (float in = palm((q - P[i].xy) / P[i].z, i == 1 ? -.35 : -.25, i * 5 + 2, tn); in > 0) { float3 lit = in > 1.5 ? (i < 2 ? float3(.050, .043, .037) : float3(.012, .012, .014)) : i < 2 ? mix(float3(.020, .024, .016), float3(.075, .045, .010), step(1.05f, tn)) : float3(.005, .008, .011); return lit * tn; }
    return c; }
  // what the chrome sees: a street of signs beside the flank, dim warm fronts behind the car, two round lamps
  float wing = smoothstep(-.35f, -.75f, d.z), az = d.x / max(-d.z, .05f), v = d.y / max(-d.z, .05f);
  if (d.y > 0 && wing > 0) for (int k = 0; k < 26; k++) { float2 q = float2(az - (h2(k, 1) * 5.0 - 1.2), v - (.03 + 1.1 * h2(k, 2) * h2(k, 6))); q.y += .10 * q.x * (h2(k, 9) - .5); float2 b = float2(.10 + .28 * h2(k, 3), .012 + .045 * h2(k, 4)); float u = h2(k, 5);
      float3 hue = u < .42 ? float3(1.0, .33, .07) : u < .66 ? float3(.08, .80, .85) : u < .80 ? float3(.35, .85, .16) : float3(.45, .30, 1.0); c += wing * hue * 9.0 * smoothstep(.02f, -.004f, rect(q, b)) * (.55 + .45 * cos(q.x * 60 + k)); }
  c += float3(1.0, .72, .45) * .32 * smoothstep(.45f, .05f, d.y) * step(0.f, d.y) * smoothstep(.2f, -.5f, d.x) * (.45 + .9 * smoothstep(.4f, .6f, n3(float3(d.z * 7, d.y * 9, 3))));
  c += float3(1.0, .86, .62) * 5.0 * smoothstep(.955f, .998f, dot(d, normalize(float3(.62, .66, -.24))));      // the wide lamp that lies on the fin
  c += float3(1.0, .78, .52) * 14 * smoothstep(.9975f, .9988f, dot(d, normalize(float3(-.55, .42, .72)))) + float3(.8, .9, 1) * 9 * smoothstep(.9980f, .9990f, dot(d, normalize(float3(-.80, .55, -.05))));
  return c;
}
struct Mat { float3 c; float f0, rough, metal; float3 e; float coat; };
static Mat surface(float3 p, float3 n, thread float3 &nn, Hit h) {
  Mat m = {float3(.5), .04, .5, 0, 0, 0}; float a = abs(p.z); nn = n;
  if (h.m == YELLOW || h.m == PEARL) {
    m.c = h.m == YELLOW ? float3(.92, .43, .016) : float3(.56, .50, .44); m.coat = 1; m.rough = .55; float dust = smoothstep(.45f, .75f, fbm(p * float3(9, 14, 9), 4)); m.c = mix(m.c, float3(.30, .25, .18), .07 * dust);
    float3 o = float3(n3(p * 260), n3(p * 260 + 9), n3(p * 260 + 17)) - .5; nn = normalize(n + o * .0035);                                        // orange peel
    float sc = 0; for (int i = 0; i < 3; i++) { float an = i * 1.1 + .4; float2 q = float2(p.x, p.y + a) * 70; q = float2(q.x * cos(an) + q.y * sin(an), q.y * cos(an) - q.x * sin(an)); float2 id = floor(q * float2(.22, 3)); sc += step(.965f, h2(id.x + i * 31, id.y)) * smoothstep(.12f, .0f, abs(fract(q.y * 3) - .5)); } nn = normalize(nn + sc * .012 * (o + .2));
  } else if (h.m == CHROME) { float sm = fbm(p * 26, 4); m.c = float3(.62, .595, .57); m.metal = 1; m.rough = .075 + .11 * smoothstep(.45f, .75f, sm); if (h.t == 1) m.c *= .75; if (h.t == 2) m.rough = .10; float pit = smoothstep(.80f, .90f, n3(p * 420)) * smoothstep(.5f, .7f, sm); m.c = mix(m.c, float3(.22, .13, .08), pit * .6); m.rough = mix(m.rough, .6f, pit); }
  else if (h.m == BLACK) { m.c = float3(.012); m.rough = .5; }
  else if (h.m == GLASS) { m.c = float3(.004, .006, .010); m.rough = .03; m.f0 = .06; }
  else if (h.m == ROAD) { m.c = float3(.03, .03, .032); m.rough = .45; }
  else if (h.m == PLATE) { m.c = float3(.72, .72, .70); m.rough = .35; float2 q = float2(p.z, p.y - .655); const int G[7] = {0x07, 0x76, 0x4f, 0, 0x3f, 0x3e, 0x76}; float x = (q.x + .118) / .035; int i = int(floor(x)); 
    if (i >= 0 && i < 7) { float2 g = float2((fract(x) - .5) * .035, q.y + .006); int b = G[i]; float dd = 1; if (b & 1) dd = min(dd, seg(g, float2(-.010, .032), float2(.010, .032))); if (b & 2) dd = min(dd, seg(g, float2(.010, .032), float2(.010, 0))); if (b & 4) dd = min(dd, seg(g, float2(.010, 0), float2(.010, -.032))); if (b & 8) dd = min(dd, seg(g, float2(-.010, -.032), float2(.010, -.032))); if (b & 16) dd = min(dd, seg(g, float2(-.010, 0), float2(-.010, -.032))); if (b & 32) dd = min(dd, seg(g, float2(-.010, .032), float2(-.010, 0))); if (b & 64) dd = min(dd, seg(g, float2(-.010, 0), float2(.010, 0))); if (dd < .0042) m.c = float3(.62, .06, .03); }
    if (q.y > .046) m.c = mix(m.c, float3(.80, .30, .05), step(.5f, n3(float3(q * 260, 1))) * step(abs(q.x), .07f)); }
  else if (h.m == LENS) {  // rings pressed into the glass round a honeycomb reflector, the bulb behind it a little below the middle
    float2 q = float2(a - LZ, p.y - LY); float r = length(q); float ring = .5 + .5 * cos(r * 2 * PI / .0042), core = smoothstep(.0245f, .0235f, r); float2 g = q / .0034; g.x += .5 * fmod(floor(g.y) + 100, 2.f); float2 fc = fract(g) - .5; float comb = 1 - smoothstep(.25f, .5f, max(abs(fc.x), abs(fc.y)));
    float rim = smoothstep(.0600f, .0620f, r), flute = .5 + .5 * cos(atan2(q.y, q.x) * 90); float bulb = exp(-dot(q - float2(.012, -.012), q - float2(.012, -.012)) / .0017);
    float k = mix(mix(.35 + .85 * ring, .30 + .55 * comb, core), .45 + .5 * flute, rim); float seam_ = smoothstep(.0012f, .0004f, abs(r - .0240)) + smoothstep(.0014f, .0005f, abs(r - .0610)); k *= 1 - .55 * saturate(seam_);
    m.e = k * (float3(1.0, .008, .004) * (.16 + 3.6 * bulb) + float3(8.5, 2.9, 1.7) * bulb * bulb * (1 - .55 * core)); m.c = float3(.30, .008, .008); m.coat = 1; m.rough = .3; float3 u = normalize(p - float3(0, LY, p.z > 0 ? LZ : -LZ)); nn = normalize(n + .10 * (ring - .5) * float3(0, u.y, u.z) * (1 - core)); }
  return m;
}
static float3 cosine(float3 n, thread uint &s) { float a = rnd(s) * 2 * PI, z = rnd(s) * 2 - 1, r = sqrt(max(0.f, 1 - z * z)); return normalize(n + .9999 * float3(r * cos(a), r * sin(a), z)); }
static float3 lobe(float3 r, float rough, thread uint &s) {
  float a = rough * rough, u = rnd(s), ph = rnd(s) * 2 * PI, c = sqrt((1 - u) / (1 + (a * a - 1) * u)), sn = sqrt(max(0.f, 1 - c * c));
  float3 t = normalize(cross(abs(r.y) > .9 ? float3(1, 0, 0) : float3(0, 1, 0), r)), b = cross(r, t); return t * (sn * cos(ph)) + b * (sn * sin(ph)) + r * c;
}

static float3 ggx(float3 n, float rough, thread uint &s) { float al = rough * rough, u = rnd(s), f = 2 * PI * rnd(s), c = sqrt((1 - u) / (1 + (al * al - 1) * u)), q = sqrt(1 - c * c); float3 t = normalize(cross(n, abs(n.y) < .9 ? float3(0, 1, 0) : float3(1, 0, 0))), b = cross(n, t); return normalize(t * q * cos(f) + b * q * sin(f) + n * c); }
static float shine(float3 n, float3 v, float3 l, float rough) { float3 hv = normalize(v + l); float al = max(rough * rough, .0016f), nh = saturate(dot(n, hv)), k = nh * nh * (al * al - 1) + 1; return al * al / (PI * k * k) * .25 / max(max(saturate(dot(n, v)), .05f) , .05f); }
kernel void trace(texture2d<float, access::read_write> acc [[texture(0)]], constant Cam &c [[buffer(0)]], uint2 id [[thread_position_in_grid]]) {
  uint s = id.x * 1973u + id.y * 9277u + c.frame * 26699u + 1u; pcg(s); pcg(s);
  float3 f = normalize(c.at.xyz - c.eye.xyz), r = normalize(cross(f, float3(0, 1, 0))), u = cross(r, f);
  float2 px = (float2(id) + float2(rnd(s), rnd(s)) - .5 * float2(c.w, c.h)) / c.h * c.eye.w;
  float3 d = normalize(f + r * px.x - u * px.y), o = c.eye.xyz; float focus = c.at.w / dot(d, f);
  { float a = rnd(s) * 2 * PI, q = sqrt(rnd(s)) * .0040; float3 l = (r * cos(a) + u * sin(a)) * q; d = normalize(d * focus - l); o += l; }
  float3 L = 0, T = 1; bool see = true;   // see: the last bounce was sharp enough that lights must be met by chance
  for (int b = 0; b < 7; b++) {
    float t; Hit h; bool hit = march(o, d, 14, t, h, b ? .0005 : .00012);
    { float3 q = LAMP - o; float tb = dot(q, d); if (tb > 0 && (!hit || tb < t) && length_squared(q - d * tb) < LR * LR && see) { L += T * KEY * 2.2; break; } }
    if (!hit) { if (b == 0) { float3 q = normalize(FAR - o); float an = dot(d, q); if (an > .99972) { L += 34; break; } float3 e1 = normalize(cross(q, float3(0, 1, 0))), e2 = cross(e1, q); float w = acos(an), g = atan2(dot(d, e2), dot(d, e1)); L += float3(1, .93, .84) * (.0042 / (w * w + .004) * .10 + .030 * exp(-w * 7) * pow(abs(cos(g * 4 + .5)), 14.f)); } float3 e = night(d, b == 0); L += b > 1 ? min(T * e, 4.f) : T * e; break; }
    float3 p = o + d * t, n = normal(p, max(.00025f, t * .0002f)), nn; if (dot(n, d) > 0) n = -n; Mat m = surface(p, n, nn, h); if (dot(nn, d) > -.01) nn = n; float cs = saturate(-dot(nn, d));
    if (h.m == LENS) L += T * m.e * (b ? 1.f : 1.f);
    float3 off = p + n * .0009; float rs = m.metal > 0 ? m.rough : m.coat > 0 ? .045 : m.rough, F = m.metal > 0 ? 1 : m.f0 + (1 - m.f0) * pow(1 - cs, 5.f);
    // the street lamp and the soft light of the promenade
    float3 z = normalize(float3(rnd(s), rnd(s), rnd(s)) * 2 - 1.0001), l = LAMP + z * LR - p; float dist = length(l); l /= dist; float nl = dot(nn, l); float3 fr = m.metal > 0 ? m.c : float3(F);
    if (nl > 0 && dot(n, l) > 0) { float tt; Hit hh; if (!march(off, l, min(dist, 6.f), tt, hh, .0010)) { float3 e = KEY * PI * LR * LR / (dist * dist) * 1.9; float3 sp = rs > .12 ? fr * min(shine(nn, -d, l, rs), 30.f) : 0; L += min(T * e * (m.c * (1 - m.metal) * (1 - F) / PI * nl + sp * nl), 12.f); } }
    float P = m.metal > 0 ? 1 : clamp(F, .10f, .95f);
    if (rnd(s) < P) { T *= fr / P; float3 hv = ggx(nn, max(rs, .02f), s); d = reflect(d, hv); if (dot(d, n) <= 0) break; see = rs <= .12; }
    else { T *= m.c * (1 - F) / (1 - P); d = cosine(nn, s); see = false; }
    o = off; if (b > 2) { float k = min(max(T.x, max(T.y, T.z)), .95f); if (rnd(s) > k) break; T /= k; }
  }
  if (any(isnan(L)) || any(isinf(L))) L = 0;
  float4 old = c.frame ? acc.read(id) : float4(0); acc.write(old + float4(min(L, 30.f), 1), id);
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
  v = film(v * .92); v += (rnd(s) + rnd(s) - 1) * .010; out.write(float4(saturate(v), 1), id);
}

