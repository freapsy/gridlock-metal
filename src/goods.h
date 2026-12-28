// Included in Kit. What stands on the shelves of the shops he can walk into: painted packages in rows of the same thing, as a shop fills them.
// All brands, films and records are made up.
enum Ware : uint8_t { WA_BOX, WA_CAN, WA_BOTTLE, WA_BAG, WA_TAPE, WA_LP };
struct Good {
  Ware kind;
  float w, h, d;  // metres
  unsigned side;  // colour where nothing is printed
  vec4 uv;
};
inline static std::vector<Good> goods[9];  // food, films, records, drinks; only fronts, for windows he looks into: toys, tools, shoes, cloth, electronics
template <class Sheet_> static void paintGoods(Sheet_ &A) {
  for (auto &g : goods) g.clear();
  Rng r(4711);
  auto fade = [](Paint &p, unsigned lo, unsigned hi) {
    for (int i = 0; i < 24; i++) p.col(lerp(rgb(lo), rgb(hi), i / 23.f)), CGContextFillRect(p.g, CGRectMake(0, p.h * i / 24, p.w, p.h / 24 + 1));
  };
  auto small = [&](Paint &p, unsigned c, float x, float y, float w, int rows) {  // the small print nobody reads
    for (int i = 0; i < rows; i++) p.fill(c, x, y - i * 4.f, w * (i % 3 == 2 ? .6f : .95f), 1.4f, .7f);
  };
  struct Brand {
    const char *a, *b, *font;
    unsigned lo, hi, ink, spot;
    int art;
  };
  static const Brand box[] = {{"CORN-O's", "TOASTED RINGS", F_FUTURA, 0xc89018, 0xf4cc4a, 0xb01c1c, 0xe8b860, 0},   {"BRONX BRAN", "HIGH FIBER", F_COPPER, 0x6a4326, 0xb98a55, 0xfff2d8, 0xd8a870, 0},
                              {"FROSTEE", "MARSHMALLOW CEREAL", F_MARK, 0x1c4a9a, 0x58a0e0, 0xffffff, 0xf8d0dc, 0}, {"ELBOWS", "MACARONI  16 OZ", F_COND, 0x12357a, 0x2458b0, 0xffffff, 0xf0c860, 1},
                              {"UNCLE SAL", "SPAGHETTI No.9", F_BRUSH, 0x0f5a30, 0x1d8a4c, 0xfff6e0, 0xf0d890, 1},  {"BLOCK RICE", "LONG GRAIN", F_ROCK, 0xb8401c, 0xe87830, 0xfff8e8, 0xf8f4e8, 1},
                              {"SALTEEZ", "CRACKERS", F_COND, 0xe8e4d8, 0xfaf8f0, 0x1a4a9a, 0xe0b060, 2},           {"SUDS", "HEAVY DUTY", F_IMPACT, 0xd05a10, 0xf8a020, 0xffffff, 0x2050b0, 3},
                              {"TEA TIME", "100 BAGS", F_COPPER, 0x6a1414, 0xa02a24, 0xf8e0a0, 0xc88040, 2},        {"PANCAKE JOE", "JUST ADD WATER", F_ROCK, 0xc8a040, 0xf8e4a0, 0x7a2410, 0xc87830, 2}};
  for (const Brand &b : box)
    goods[0].push_back({WA_BOX, r.r(.125f, .175f), r.r(.21f, .27f), .075f, b.lo, A.add(120, 176, [&](Paint &p) {
                          fade(p, b.lo, b.hi);
                          p.disc(b.spot, 60, 52, 46, 34), p.disc(0xffffff, 60, 50, 40, 26, .25f);
                          if (b.art == 0)
                            for (int i = 0; i < 26; i++) p.ring(i % 3 ? 0xd89030 : 0xb86a20, 60 + r.r(-34, 34), 52 + r.r(-20, 20), 5, 3.2f);
                          else if (b.art == 1)
                            for (int i = 0; i < 30; i++) p.line(i % 2 ? 0xe8c870 : 0xc89838, 60 + r.r(-38, 38), 52 + r.r(-22, 22), 60 + r.r(-38, 38), 52 + r.r(-22, 22), 2.4f);
                          else
                            for (int i = 0; i < 9; i++) p.disc(i % 2 ? 0xd89848 : 0xa86428, 60 + r.r(-28, 28), 52 + r.r(-16, 16), 12, 8);
                          p.poly(b.ink, {{0, 104}, {120, 112}, {120, 156}, {0, 148}}, .16f);
                          p.text(b.a, b.font, 34, 60, 132, b.ink, 110, 0, 0x101010, 2);
                          p.text(b.b, F_HELV, 10, 60, 107, b.ink, 108);
                          p.disc(0xd01818, 100, 163, 15, 10), p.text("NEW!", F_COND, 11, 100, 163, 0xffffff, 26);
                          small(p, b.ink, 8, 14, 60, 3), p.text("NET WT 14 OZ", F_HELV, 6, 90, 8, b.ink, 50);
                        })});
  static const Brand can[] = {{"KOLA", "CLASSIC", F_BRUSH, 0x8a0c12, 0xd01820, 0xffffff, 0xffffff, 0}, {"FIZZ-UP", "LEMON LIME", F_FUTURA, 0x0c7038, 0x40b048, 0xffffff, 0xf8e020, 0},
                              {"TOMATO", "SOUP", F_COPPER, 0xb01818, 0xf4ece0, 0x6a0c0c, 0xd8a030, 0}, {"BEANS", "IN SAUCE", F_ROCK, 0x1c5aa0, 0x3c90c8, 0xfff0c0, 0xc06020, 0},
                              {"SWEET CORN", "WHOLE KERNEL", F_COND, 0x1c6a30, 0x58a848, 0xfff040, 0xf8d030, 0}, {"JAVA HUT", "GROUND COFFEE", F_COPPER, 0x30201a, 0x6a4430, 0xf0d8a0, 0xc09050, 0},
                              {"TUNA", "IN WATER", F_COND, 0x1a3a78, 0x4a88c0, 0xffffff, 0xe8e8e8, 0}, {"PEACHES", "HEAVY SYRUP", F_BRUSH, 0xd07020, 0xf8c070, 0x6a2008, 0xf8a040, 0}};
  int at = 0;
  for (const Brand &b : can) {
    static const float R[] = {.034f, .034f, .037f, .037f, .037f, .05f, .043f, .05f}, H[] = {.122f, .122f, .11f, .11f, .11f, .15f, .06f, .12f};
    goods[0].push_back({WA_CAN, R[at] * 2, H[at], R[at] * 2, 0xc4c6c8, A.add(224, 100, [&](Paint &p) {
                          fade(p, b.lo, b.hi);
                          for (int k = 0; k < 2; k++) {
                            const float x = 56 + k * 112.f;
                            p.disc(b.spot, x, 46, 34, 26, .35f), p.poly(b.ink, {{x - 56, 20}, {x + 56, 34}, {x + 56, 39}, {x - 56, 25}}, .8f);
                            p.text(b.a, b.font, 27, x, 56, b.ink, 92, 0, 0x181010, 1.5f, k ? 0 : 0), p.text(b.b, F_HELV, 9, x, 14, b.ink, 90);
                          }
                          p.fill(b.ink, 0, 95, 224, 3), p.fill(b.ink, 0, 3, 224, 2);
                        })});
    at++;
  }
  static const Brand bottle[] = {{"COLA", "2 LITER", F_BRUSH, 0xb01018, 0xd82028, 0xffffff, 0x2a120c, 0}, {"SPRING", "WATER", F_FUTURA, 0x3080c0, 0x90d0f0, 0xffffff, 0xa8c8d0, 0},
                                 {"OJ", "FROM CONCENTRATE", F_FUTURA, 0x208038, 0x50b050, 0xffffff, 0xe88a18, 0}, {"KETCHUP", "THICK", F_COPPER, 0xe8e0d0, 0xffffff, 0xb01010, 0x9a1008, 0},
                                 {"GRAPE", "SODA", F_MARK, 0x5a2080, 0x9040b0, 0xffffff, 0x3a1048, 0}, {"PINE", "CLEANER", F_IMPACT, 0xf0e020, 0xffffff, 0x106030, 0x40902c, 0}};
  at = 0;
  for (const Brand &b : bottle) {
    static const float R[] = {.054f, .04f, .05f, .034f, .054f, .046f}, H[] = {.30f, .24f, .25f, .20f, .30f, .27f};
    goods[0].push_back({WA_BOTTLE, R[at] * 2, H[at], R[at] * 2, b.spot, A.add(224, 72, [&](Paint &p) {
                          fade(p, b.lo, b.hi);
                          for (int k = 0; k < 2; k++) p.text(b.a, b.font, 34, 56 + k * 112.f, 40, b.ink, 98, 0, 0x181010, 1.5f), p.text(b.b, F_HELV, 9, 56 + k * 112.f, 13, b.ink, 90);
                        })});
    at++;
  }
  goods[3] = {goods[0][10], goods[0][11]};  // the two cans one drinks from
  for (const Good &g : goods[0])
    if (g.kind == WA_BOTTLE && g.h != .20f && g.h != .27f) goods[3].push_back(g);  // no ketchup, no cleaner
  static const Brand bag[] = {{"CRUNCHERZ", "SALTED", F_IMPACT, 0x8c1414, 0xe43421, 0xfff4df, 0xf4c26d, 0}, {"HOT STIX", "XTRA FLAMIN", F_MARK, 0x7a0c0c, 0xe04010, 0xffe040, 0xe85a20, 0},
                              {"TIDE POOL", "SALT & VINEGAR", F_FUTURA, 0x0c5a78, 0x38a8c0, 0xffffff, 0xf0dc98, 0}, {"PUFFS", "CHEESE", F_ROCK, 0xd86808, 0xf8a830, 0xffffff, 0xf89820, 0},
                              {"PRETZL", "TWISTS", F_BRUSH, 0x14306a, 0x3868b0, 0xf8f0d8, 0xa86028, 0}};
  for (const Brand &b : bag)
    goods[0].push_back({WA_BAG, r.r(.15f, .19f), r.r(.22f, .27f), .07f, b.lo, A.add(128, 168, [&](Paint &p) {
                          fade(p, b.lo, b.hi);
                          if (b.lo==0x8c1414) {
                            for (int x=-6;x<=6;x++) p.poly(0xffc13b, {{64,62},{64+x*29.f,159},{79+x*29.f,159}}, .45f);
                            p.disc(0x9b1920,64,108,76,27);
                            for(int y:{0,157}) {
                              p.fill(0xffefd7,0,y,128,11);
                              for(int x=0;x<128;x+=4) p.fill(0x99492b,x,y,1,11,.48f);
                            }
                          }
                          p.poly(0xffffff, {{0, 90}, {128, 128}, {128, 140}, {0, 104}}, .28f);
                          for (int i = 0; i < 9; i++) {
                            const float x = 64 + r.r(-34, 34), y = 44 + r.r(-18, 18);
                            p.disc(0x5a3010, x + 1, y - 2, 17, 11, .35f), p.disc(b.spot, x, y, 17, 11), p.disc(0xffffff, x - 4, y + 3, 8, 4, .25f);
                          }
                          p.text(b.a, b.font, 34, 64, 112, b.ink, 116, 0, 0x200808, 3, .12f), p.text(b.b, F_COND, 13, 64, 84, b.ink, 110, 0, 0x200808, 1.5f, .12f);
                          p.fill(0xe8e8e8, 0, 160, 128, 8, .6f), p.fill(0xe8e8e8, 0, 0, 128, 7, .6f);
                        })});
  static const Brand film[] = {{"MIDNIGHT FARE", "HE DRIVES. THEY DIE.", F_IMPACT, 0x05060c, 0x28486a, 0xf0c020, 0xf09020, 0}, {"SUMMER OF US", "A LOVE STORY", F_BRUSH, 0xe08850, 0xf8d8a8, 0xffffff, 0xfff0c0, 1},
                               {"COP DOG 3", "THIS TIME HE BITES", F_IMPACT, 0x103060, 0x60a0d8, 0xffffff, 0xd02020, 0}, {"THE CELLAR", "DON'T GO DOWN", F_COPPER, 0x000000, 0x401010, 0xd01010, 0x801818, 2},
                               {"STAR FREIGHT", "LAST CARGO", F_FUTURA, 0x04040c, 0x302060, 0x80e0ff, 0xa0c0ff, 2}, {"BIG PRANK", "UNRATED!", F_MARK, 0xe0b010, 0xf8f060, 0xd01060, 0xffffff, 1},
                               {"IRON FIST AVENUE", "NO MERCY", F_ROCK, 0x501008, 0xd05018, 0xfff0a0, 0xf0a020, 0}, {"PAPER SKY", "WINNER - BEST FILM", F_COPPER, 0x28343a, 0x90a4a8, 0xffffff, 0xe0e8e8, 1},
                               {"DEADLINE", "24 HOURS TO LIVE", F_COND, 0x181818, 0x585858, 0xe01818, 0xc0c0c0, 0}, {"PENGUIN BAY", "FUN FOR ALL!", F_ROCK, 0x1868b0, 0x90e0f8, 0xffffff, 0xf8e040, 1},
                               {"KUNG FU DELI", "EXTRA MUSTARD", F_MARK, 0x781010, 0xf0b020, 0xffffff, 0x201008, 0}, {"LAKE OF GLASS", "A THRILLER", F_COPPER, 0x081820, 0x2a6068, 0xd8f0f0, 0x70a0a0, 2}};
  for (const Brand &b : film)
    goods[1].push_back({WA_TAPE, .135f, .19f, .026f, 0x141416, A.add(128, 180, [&](Paint &p) {
                          fade(p, b.lo, b.hi);
                          p.disc(b.spot, 64 + r.r(-20, 20), r.r(96, 130), 27, 27, .8f);
                          const float x = 64;
                          if (b.art == 0) {  // a figure against the light, with a skyline
                            for (int i = 0; i < 12; i++) p.fill(0x08080c, i * 11.f, 0, 9, r.r(50, 96), .75f);
                            p.disc(0x0a0a0c, x, 118, 11, 14), p.poly(0x0a0a0c, {{x - 28, 38}, {x - 24, 98}, {x - 8, 108}, {x + 8, 108}, {x + 24, 98}, {x + 28, 38}});
                          } else if (b.art == 1) {  // two faces
                            for (float s : {-1.f, 1.f})
                              p.disc(s > 0 ? 0x4a2c1c : 0x7a4a2a, x + s * 22, 104, 22, 28), p.disc(s > 0 ? 0xc88e68 : 0x9a6444, x + s * 21, 98, 17, 23),
                                  p.poly(s > 0 ? 0x902838 : 0x284878, {{x + s * 2, 40}, {x + s * 8, 72}, {x + s * 40, 74}, {x + s * 58, 40}});
                          } else {
                            for (int i = 0; i < 34; i++) p.disc(0xffffff, r.r(0, 128), r.r(50, 176), r.r(.5f, 1.5f), -1, .8f);
                            p.poly(0x000000, {{0, 40}, {40, 92}, {64, 70}, {92, 104}, {128, 40}}, .8f);
                          }
                          p.fill(0x000000, 0, 0, 128, 44, .62f);
                          p.text(b.a, b.font, 26, 64, 33, b.ink, 118, 0, 0, 2), p.text(b.b, F_HELV, 8, 64, 170, b.ink, 116), small(p, 0xd0d0d0, 22, 15, 84, 3);
                        })});
  static const Brand lp[] = {{"NIGHT BUS", "BLUE HOUR", F_COPPER, 0x0a1430, 0x2a50a0, 0xf0f0ff, 0x80a0e0, 0}, {"MC FERRY", "STATEN STYLE", F_IMPACT, 0x101010, 0x484038, 0xf8c010, 0xc83020, 1},
                             {"LOS TRENES", "FUEGO!", F_ROCK, 0xb02010, 0xf0a020, 0xfff0c0, 0xf8e060, 2}, {"DISCO DEPOT", "ALL NIGHT", F_FUTURA, 0x501060, 0xe040a0, 0xffffff, 0x40e0f0, 0},
                             {"THE STOOPS", "FIRE ESCAPE", F_COND, 0xd8d0c0, 0xf0ece0, 0x181818, 0xa02018, 1}, {"ELLA MARSH", "SINGS THE RAIN", F_BRUSH, 0x3a5a50, 0xa0c0a8, 0xf8f0e0, 0xd8b890, 3},
                             {"SUBWAY DUB", "VERSION 7", F_FUTURA, 0x0a3018, 0x209040, 0xf8e020, 0xd02018, 0}, {"COLD WAR KIDZ", "DEMO", F_MARK, 0xf0f0f0, 0xffffff, 0xd01020, 0x101010, 2},
                             {"J. OKORO TRIO", "LIVE AT PIER 9", F_COPPER, 0x402818, 0xb07840, 0xfff0d0, 0x201008, 3}, {"SYNTH PALACE", "1984", F_FUTURA, 0x08081c, 0x6018a0, 0x40f0e0, 0xf040a0, 1}};
  for (const Brand &b : lp)
    goods[2].push_back({WA_LP, .31f, .31f, .012f, 0xd8d2c4, A.add(200, 200, [&](Paint &p) {
                          fade(p, b.lo, b.hi);
                          if (b.art == 0)
                            for (int i = 7; i > 0; i--) p.disc(i & 1 ? b.spot : b.lo, 110, 92, i * 13.f, -1, .85f);
                          else if (b.art == 1)
                            for (int i = 0; i < 14; i++) p.fill(i % 3 ? b.spot : b.lo, i * 15.f, 20, 11, r.r(30, 120), .85f);
                          else if (b.art == 2)
                            for (int i = 0; i < 12; i++) {
                              const float a = TAU * i / 12;
                              p.poly(b.spot, {{100, 90}, {100 + 130 * cosf(a), 90 + 130 * sinf(a)}, {100 + 130 * cosf(a + .26f), 90 + 130 * sinf(a + .26f)}}, .8f);
                            }
                          else
                            p.disc(0x201410, 100, 100, 44, 54), p.disc(b.spot, 100, 92, 33, 43), p.poly(0x201410, {{30, 0}, {58, 48}, {142, 48}, {170, 0}});
                          p.text(b.a, b.font, 34, 100, 176, b.ink, 186, 0, b.lo, 2), p.text(b.b, F_HELV, 13, 100, 14, b.ink, 180);
                        })});
  static const Brand toy[] = {{"TURBO 4x4", "RADIO CONTROL", F_IMPACT, 0x8a0c12, 0xe83020, 0xffe040, 0x2060c0, 0},   {"BUDDY BEAR", "SO SOFT!", F_BRUSH, 0xe070a0, 0xf8c0d8, 0xffffff, 0xa86428, 1},
                              {"ROBO-X", "LIGHTS & SOUND", F_FUTURA, 0x101840, 0x3050b0, 0x60f0ff, 0xb0b8c0, 2},     {"BLOCK CITY", "250 PIECES", F_ROCK, 0xe0a810, 0xf8e060, 0xc01818, 0x2060c0, 3},
                              {"SUPER BALL", "BOUNCES!", F_MARK, 0x0c7038, 0x50c060, 0xffffff, 0xf07020, 4},         {"TEA PARTY", "16 PIECE SET", F_COPPER, 0x7040a0, 0xc0a0e0, 0xffffff, 0xf8d0dc, 4},
                              {"PARTY CUPS", "50 COUNT", F_COND, 0xe8e4d8, 0xfaf8f0, 0xb01c1c, 0xd01820, 3},         {"SPACE CAB", "AGES 5+", F_IMPACT, 0x202028, 0x605878, 0xf8a020, 0xe8c020, 0}};
  for (const Brand &b : toy)
    goods[4].push_back({WA_BOX, .20f, .24f, .09f, b.lo, A.add(128, 152, [&](Paint &p) {
                          fade(p, b.lo, b.hi);
                          p.disc(0xffffff, 64, 62, 54, 42, .30f);
                          if (b.art == 0)  // a car
                            p.poly(b.spot, {{40, 68}, {52, 88}, {84, 88}, {96, 68}}), p.poly(0xd8ecf8, {{47, 70}, {56, 84}, {80, 84}, {89, 70}}), p.fill(b.spot, 18, 44, 92, 26), p.disc(0x181818, 38, 44, 13), p.disc(0xc0c0c0, 38, 44, 6), p.disc(0x181818, 90, 44, 13), p.disc(0xc0c0c0, 90, 44, 6);
                          else if (b.art == 1)  // a bear
                            p.disc(b.spot, 44, 90, 11), p.disc(b.spot, 84, 90, 11), p.disc(b.spot, 64, 38, 28, 24), p.disc(b.spot, 64, 74, 26, 23), p.disc(0xe8c090, 64, 66, 13, 10), p.disc(0x181010, 64, 70, 4, 3), p.disc(0x181010, 54, 80, 3), p.disc(0x181010, 74, 80, 3);
                          else if (b.art == 2)  // a robot
                            p.fill(b.spot, 42, 30, 44, 36), p.fill(b.spot, 48, 70, 32, 24), p.disc(0xff3030, 57, 83, 4), p.disc(0xff3030, 71, 83, 4), p.fill(0x505860, 28, 36, 10, 28), p.fill(0x505860, 90, 36, 10, 28), p.fill(0x505860, 46, 16, 12, 14), p.fill(0x505860, 70, 16, 12, 14);
                          else if (b.art == 3)  // blocks, cups
                            for (int i = 0; i < 6; i++) p.fill(i % 3 == 0 ? b.spot : i % 3 == 1 ? 0xd02020u : 0x20a040u, 24 + (i % 3) * 27 + (i / 3) * 12, 28 + (i / 3) * 26, 25, 24);
                          else  // balls
                            p.disc(b.spot, 64, 60, 32), p.disc(0xffffff, 64, 60, 32, 8), p.disc(0xffffff, 52, 76, 8, 5, .6f);
                          p.fill(b.lo, 0, 110, 128, 34), p.text(b.a, b.font, 26, 64, 127, b.ink, 118), p.text(b.b, F_HELV, 10, 64, 9, b.ink, 116);
                        })});
  static const Brand tool[] = {{"RIDGEWAY", "CORDLESS DRILL 14V", F_IMPACT, 0xc8a010, 0xf0c830, 0x181818, 0x202428, 0},   {"DURACOAT", "INTERIOR WHITE", F_COND, 0x1a4a8a, 0x3a78b8, 0xffffff, 0xf4f4ee, 1},
                               {"BOWERY BOLT", "3 IN. DECK SCREWS", F_COND, 0x6a1a14, 0xa83020, 0xffffff, 0xb8bcc0, 2}, {"DURACOAT", "BARN RED", F_COND, 0x5a1010, 0xa02018, 0xffffff, 0xb82818, 1},
                               {"PIPE PAL", "FAUCET KIT", F_FUTURA, 0x1a5a3a, 0x3a8a5a, 0xffffff, 0xc8ccd0, 3},         {"GRIPTITE", "HAMMER 16 OZ", F_ROCK, 0x26282c, 0x585c62, 0xf0b020, 0xb0885a, 4}};
  for (const Brand &b : tool)
    goods[5].push_back({WA_BOX, .20f, .24f, .09f, b.lo, A.add(128, 152, [&](Paint &p) {
                          fade(p, b.lo, b.hi);
                          p.fill(0xf4f0e6, 8, 22, 112, 80, .85f);
                          if (b.art == 0)  // a drill
                            p.fill(b.spot, 26, 66, 58, 24), p.poly(b.spot, {{44, 68}, {66, 68}, {60, 34}, {38, 34}}), p.fill(0x181818, 32, 26, 36, 12), p.fill(0x787c80, 84, 72, 12, 12), p.fill(0x9a9ea2, 96, 76, 16, 4), p.fill(0xd8a010, 30, 70, 20, 5);
                          else if (b.art == 1)  // a paint can
                            p.fill(0xa8acb0, 36, 28, 56, 62), p.disc(0xd0d4d8, 64, 90, 28, 7), p.disc(b.spot, 64, 90, 23, 5), p.fill(b.lo, 36, 40, 56, 34), p.fill(b.spot, 42, 46, 44, 20), p.fill(0xffffff, 40, 28, 5, 62, .35f);
                          else if (b.art == 2)  // screws
                            for (int i = 0; i < 9; i++) {
                              const float x = 18 + i * 11.f, y = 32 + (i * 7 % 13);
                              p.line(0x808488, x, y, x + 6, y + 48, 4), p.disc(b.spot, x + 6, y + 50, 6, 3);
                            }
                          else if (b.art == 3)  // a tap
                            p.fill(b.spot, 40, 30, 14, 40), p.fill(b.spot, 40, 62, 50, 11), p.fill(b.spot, 80, 48, 10, 18), p.disc(0x909498, 47, 82, 18, 5), p.fill(0x909498, 28, 26, 38, 6);
                          else  // a hammer
                            p.line(b.spot, 38, 30, 76, 80, 8), p.poly(0x70757a, {{58, 82}, {72, 96}, {96, 76}, {84, 64}}), p.disc(0x4a4e52, 90, 70, 9, 9);
                          p.fill(b.lo, 0, 106, 128, 46), p.text(b.a, b.font, 25, 64, 127, b.ink, 118), p.text(b.b, F_HELV, 10, 64, 10, b.ink, 118);
                        })});
  static const unsigned shoe[][3] = {{0xf0f0ec, 0xc02018, 0x181818}, {0x202226, 0xe8e8e4, 0xe0a020}, {0x2a5aa8, 0xf4f4f0, 0xd83020}, {0xa8763c, 0x5a3a1c, 0xe8d8b8}, {0xb8bcc2, 0x3a78b8, 0xffffff}, {0x8a1a20, 0xf0ece4, 0x202020}};
  for (auto &c : shoe)
    goods[6].push_back({WA_BOX, .32f, .19f, .12f, c[2], A.add(168, 100, [&](Paint &p) {  // a sneaker on the lid of its box
                          fade(p, 0x9a8a72, 0xc8b89c);
                          p.fill(0, 0, 0, 168, 14, .30f);
                          p.disc(0, 84, 16, 72, 7, .35f);
                          p.poly(c[0], {{18, 28}, {16, 62}, {26, 78}, {50, 82}, {62, 68}, {96, 54}, {140, 44}, {152, 34}, {152, 26}, {18, 26}});
                          p.poly(c[1], {{60, 28}, {84, 58}, {98, 53}, {82, 28}}), p.poly(c[1], {{18, 40}, {17, 60}, {30, 58}, {32, 40}});
                          p.fill(0xf6f4ee, 16, 18, 138, 10), p.fill(0, 16, 18, 138, 3, .35f);
                          for (int i = 0; i < 4; i++) p.line(0xf6f4ee, 64 + i * 11.f, 70 - i * 5.f, 72 + i * 11.f, 60 - i * 5.f, 3);
                          p.poly(0xffffff, {{20, 62}, {28, 76}, {48, 79}, {46, 74}}, .25f);
                        })});
  for (int k = 0; k < 6; k++)
    goods[7].push_back({WA_BOX, .26f, .80f, .12f, 0x8a7a66, A.add(72, 208, [&, k](Paint &p) {  // a bolt of cloth standing on end
                          static const unsigned c[][2] = {{0x7a1828, 0xd0a040}, {0x1c3a6a, 0xe8e0d0}, {0x2a5a3a, 0xc8b070}, {0xd8c8a8, 0x8a4a30}, {0x4a2a5a, 0xc090c8}, {0xb85a28, 0x3a2418}};
                          p.all(c[k][0]);
                          if (k % 3 == 0)
                            for (int y = 0; y < 14; y++)
                              for (int x = 0; x < 5; x++) p.disc(c[k][1], x * 18.f + (y & 1) * 9, y * 16.f + 6, 4, 4, .8f);
                          else if (k % 3 == 1)
                            for (int x = 0; x < 8; x++) p.fill(c[k][1], x * 10.f + 2, 0, 3, 208, .7f);
                          else
                            for (int i = 0; i < 24; i++) p.fill(c[k][1], 0, i * 18.f, 72, 5, .4f), p.fill(c[k][1], i * 18.f, 0, 5, 208, .4f);
                          for (int i = 0; i < 12; i++) p.fill(0, 0, 0, 14.f - i, 208, .06f), p.fill(0, 72 - 18.f + i, 0, 18.f - i, 208, .07f);  // rolled: dark towards both sides
                          p.fill(0xffffff, 24, 0, 9, 208, .12f), p.fill(0xe8dcc0, 0, 200, 72, 8), p.fill(0xf4f0e6, 22, 150, 28, 20), p.fill(0x303030, 26, 158, 20, 3);
                        })});
  static const Brand volt[] = {{"SOUNDWAVE", "PORTABLE CD", F_FUTURA, 0x202a48, 0x4868a0, 0xffffff, 0xc0c4c8, 0},   {"CHATTER 210", "PREPAID PHONE", F_COND, 0xb84010, 0xf08030, 0xffffff, 0x283048, 1},
                               {"BEATBOX", "AM/FM CASSETTE", F_IMPACT, 0x202020, 0x505050, 0xf0c020, 0x8a8e92, 2}, {"SNAPSHOT", "35 MM CAMERA", F_ROCK, 0x1a5a4a, 0x40a088, 0xffffff, 0x1c1c20, 3}};
  for (const Brand &b : volt)
    goods[8].push_back({WA_BOX, .20f, .24f, .09f, b.lo, A.add(128, 152, [&](Paint &p) {
                          fade(p, b.lo, b.hi);
                          p.fill(0xf4f4f0, 10, 24, 108, 78, .80f);
                          if (b.art == 0)
                            p.disc(b.spot, 64, 62, 34), p.ring(0x70757a, 64, 62, 26, 2), p.disc(0x303438, 64, 62, 9), p.disc(0xffffff, 52, 76, 9, 6, .5f);
                          else if (b.art == 1)
                            p.fill(b.spot, 48, 28, 32, 66), p.fill(b.spot, 72, 92, 6, 10), p.fill(0x90b060, 53, 70, 22, 17);
                          else if (b.art == 2)
                            p.fill(b.spot, 18, 34, 92, 44), p.disc(0x181818, 38, 56, 17), p.disc(0x181818, 90, 56, 17), p.disc(0x60656a, 38, 56, 8), p.disc(0x60656a, 90, 56, 8), p.fill(0x202020, 56, 48, 16, 14), p.line(b.spot, 28, 80, 28, 92, 4), p.line(b.spot, 28, 92, 100, 92, 4), p.line(b.spot, 100, 92, 100, 80, 4);
                          else
                            p.fill(b.spot, 24, 38, 80, 44), p.fill(b.spot, 46, 80, 30, 10), p.disc(0x707478, 64, 60, 20), p.disc(0x101018, 64, 60, 14), p.disc(0x8090c0, 58, 66, 5, 4, .7f), p.fill(0xd8dce0, 84, 70, 14, 7);
                          p.fill(b.lo, 0, 108, 128, 44), p.text(b.a, b.font, 25, 64, 128, b.ink, 118), p.text(b.b, F_HELV, 10, 64, 10, b.ink, 118);
                        })});
}
// A thing on a shelf behind a window nobody walks through: its printed front and top, or the outline of a bottle. a: its left foot, w x h the room there is.
static void frontOnly(MB &m, int set, int i, vec3 a, vec3 u, vec3 n, float w, float h, Rng &own) {
  if (set == 3) {  // spirits
    static const unsigned glass[] = {0x3a5a2c, 0x7a3a12, 0xa8b8b0, 0x5a1018, 0xb87820}, paper[] = {0xe8dcc0, 0xf4f0e8, 0x1c1c1c, 0x8a1a1a};
    const vec3 c = a + u * (w * .5f), up{0, 1, 0};
    const float r = std::min(w * .5f, .046f), H = std::min(h, .33f);
    auto slab = [&](float y0, float y1, float r0, float r1, float out) { m.quad(c - u * r0 + up * y0 + n * out, c + u * r0 + up * y0 + n * out, c + u * r1 + up * y1 + n * out, c - u * r1 + up * y1 + n * out); };
    m.st = S(rgb(glass[i % 5]) * .7f, M_PLAIN, .15f, .06f);
    slab(0, H * .60f, r, r, 0), slab(H * .60f, H * .76f, r, r * .34f, 0), slab(H * .76f, H * .93f, r * .34f, r * .32f, 0);
    m.st = S(paper[i % 4], M_PLAIN, .6f, .08f), slab(H * .16f, H * .46f, r * .92f, r * .92f, .002f);
    m.st = S(paper[(i + 3) % 4], M_PLAIN, .4f, .06f), slab(H * .91f, H, r * .40f, r * .40f, .002f);
    return;
  }
  const Good &g = goods[set][i % goods[set].size()];
  const float gw = std::min(w, h * g.w / g.h), gh = std::min(h, gw * g.h / g.w * 1.15f);
  const vec3 q = a + u * ((w - gw) * .5f), t{0, gh, 0}, b = n * -.07f;
  m.st = S(vec3{1, 1, 1} * own.r(.62f, .80f), M_SIGN, .5f, .05f), m.quadUV(q, q + u * gw, q + u * gw + t, q + t, g.uv);
  m.st = S(rgb(g.side) * .5f, M_PLAIN, .5f, .04f), m.quad(q + t, q + u * gw + t, q + u * gw + t + b, q + t + b);
}
static void wrap(MB &m, vec3 c, float r, float h, vec4 uv, float turn, int seg = 10) {  // a round thing with its label all the way round
  const uint32_t k = (uint32_t)m.out->v.size();
  for (int i = 0; i <= seg; i++) {
    const float a = turn - TAU * i / seg, u = lerp(uv.x, uv.z, (float)i / seg);
    const vec3 n{cosf(a), 0, sinf(a)};
    m.vert(c + n * r, n, {u, uv.y}), m.vert(c + n * r + vec3{0, h, 0}, n, {u, uv.w});
  }
  for (int i = 0; i < seg; i++) {
    const uint32_t q = k + i * 2;
    m.tri(q, q + 1, q + 3), m.tri(q, q + 3, q + 2);
  }
}
// One item, its foot at c. u: along the shelf, n: toward the customer.
static void good(MB &m, const Good &g, vec3 c, vec3 u, vec3 n, float turn) {
  const float h = g.h, r = g.w * .5f;
  const Finish print = S(vec3{1, 1, 1}, M_SIGN, g.kind == WA_CAN || g.kind == WA_TAPE ? .28f : g.kind == WA_BAG ? .34f : .5f);
  auto front = [&](vec3 o, float w, float t) { m.st = print, m.quadUV(o - u * w, o + u * w, o + u * w + vec3{0, t, 0} - n * (g.kind == WA_LP ? .03f : 0), o - u * w + vec3{0, t, 0} - n * (g.kind == WA_LP ? .03f : 0), g.uv); };
  const vec3 half = u * r + n * (g.d * .5f), flat_{fabsf(half.x), h * .5f, fabsf(half.z)};
  switch (g.kind) {
    case WA_CAN:
      m.st = S(0xc8cacc, M_METAL, .25f, 0, .9f);
      m.cyl(c, c + vec3{0, .006f, 0}, r * .92f, r, 10, false), m.cyl(c + vec3{0, h - .006f, 0}, c + vec3{0, h, 0}, r, r * .9f, 10);
      m.st = print, wrap(m, c + vec3{0, .006f, 0}, r, h - .012f, g.uv, turn);
      break;
    case WA_BOTTLE:
      m.st = S(g.side, M_PLAIN, .12f);
      m.cyl(c, c + vec3{0, h * .62f, 0}, r * .97f, r * .97f, 10, false), m.cyl(c + vec3{0, h * .62f, 0}, c + vec3{0, h * .86f, 0}, r * .97f, r * .3f, 10, false);
      m.cyl(c + vec3{0, h * .86f, 0}, c + vec3{0, h * .94f, 0}, r * .3f, r * .3f, 8, false);
      m.st = S(0xe8e4dc, M_PLAIN, .4f), m.cyl(c + vec3{0, h * .93f, 0}, c + vec3{0, h, 0}, r * .34f, r * .34f, 8);
      m.st = print, wrap(m, c + vec3{0, h * .2f, 0}, r, h * .36f, g.uv, turn);
      break;
    case WA_BAG: {  // full in the middle, pressed flat at the top and the bottom
      static const float Y[] = {0, .06f, .3f, .62f, .92f, 1}, D[] = {.1f, .55f, 1, .85f, .3f, .04f}, W[] = {.94f, .97f, 1, 1, .97f, .96f};
      for (int side = 0; side < 2; side++)
        for (int k = 0; k < 5; k++)
          for (int q = 0; q < 4; q++) {
            auto at = [&](int row, int col) {
              const float x = col * .5f - 1;
              return c + u * (x * r * W[row] * (side ? -1 : 1)) + vec3{0, Y[row] * h, 0} + n * ((side ? -.5f : .5f) * g.d * D[row] * (1 - x * x * x * x));
            };
            m.st = side ? S(g.side, M_PLAIN, .4f) : print;
            const vec4 t{lerp(g.uv.x, g.uv.z, q / 4.f), lerp(g.uv.y, g.uv.w, Y[k]), lerp(g.uv.x, g.uv.z, (q + 1) / 4.f), lerp(g.uv.y, g.uv.w, Y[k + 1])};
            m.quadUV(at(k, q), at(k, q + 1), at(k + 1, q + 1), at(k + 1, q), t);
          }
      break;
    }
    case WA_LP:
      front(c + n * .012f, r, h);
      m.st = S(g.side, M_PLAIN, .7f), m.quad(c + u * r + n * .012f, c + u * r - n * .01f, c + u * r - n * .04f + vec3{0, h, 0}, c + u * r - n * .018f + vec3{0, h, 0});
      break;
    default:
      m.st = S(g.side, M_PLAIN, .5f), m.box(c + vec3{0, h * .5f, 0}, flat_, n.z > .5f ? 32 | 4 : n.x > .5f ? 2 | 4 : n.x < -.5f ? 1 | 4 : 4);
      front(c + n * (g.d * .5f + .0005f), r, h);
  }
}
// One board of a rack, filled. what: 0 food, 1 films, 2 records, 3 drinks. low: how high things may be.
static void shelfRow(MB &m, vec3 a, vec3 u, vec3 n, float L, float low, int what, Rng &r) {
  const std::vector<Good> &stock = goods[what];
  if (what == 3) what = 0;
  const Finish board = what == 0 ? S(0xd4d2ca, M_METAL, .45f, 0, .1f) : what == 1 ? S(0x2c2c34, M_PLAIN, .5f) : S(0x7a5636, M_WOOD, .55f);
  const vec3 half = u * (L * .5f) + n * .15f, mid = a + u * (L * .5f) + n * .15f;
  m.st = board, m.box(mid - vec3{0, .012f, 0}, {fabsf(half.x), .012f, fabsf(half.z)});
  const vec3 rail = a + n * .302f;
  m.st = what == 0 ? S(0xf0ece0, M_PLAIN, .45f) : board;
  m.quad(rail - vec3{0, .034f, 0}, rail + u * L - vec3{0, .034f, 0}, rail + u * L + vec3{0, .004f, 0}, rail + vec3{0, .004f, 0});
  RoomRec *rec = m.rec;  // single packages are smaller than the grid: a row counts as one block
  m.rec = nullptr;
  float x = .02f, high = 0;
  while (x < L - .05f) {
    const Good &g = stock[r.i((int)stock.size())];
    if (g.h > low - .02f) continue;
    const float gap = what == 0 ? .006f : what == 1 ? .02f : .03f, step = g.w + gap;
    int run = what == 0 ? r.i(3) + (g.kind == WA_CAN ? 5 : 2) : what == 1 ? r.i(3) + 1 : 1;
    const float tag = x + step * .5f;
    bool put = false;
    for (; run > 0 && x + step < L; run--, x += step) {
      if (r.chance(what == 0 ? .05f : .03f)) continue;  // sold
      put = true;
      const vec3 q = a + u * (x + step * .5f) + n * (.29f - g.d * .5f - r.r(0, .016f));
      const float turn = atan2f(n.z, n.x) + r.r(-.5f, .5f) + PI * .5f;
      const int up = g.kind == WA_CAN ? std::max(1, std::min(what == 0 && g.h < .13f ? 2 : 1, (int)((low - .03f) / g.h))) : 1;
      for (int k = 0; k < up; k++) good(m, g, q + vec3{0, k * g.h, 0}, u, n, turn);
      if (g.kind == WA_CAN || g.kind == WA_BOTTLE)
        if (r.chance(.9f)) good(m, g, q - n * (g.w + .004f), u, n, turn + 1);
      high = std::max(high, g.h * up);
    }
    if (!put && x + step >= L) break;
    if (what == 0) {
      m.st = S(r.chance(.2f) ? 0xf0c020 : 0xffffff, M_PLAIN, .5f);
      const vec3 t = rail + u * tag + n * .002f - vec3{0, .03f, 0};
      m.quad(t, t + u * .05f, t + u * .05f + vec3{0, .028f, 0}, t + vec3{0, .028f, 0});
      m.st = S(0x202020, M_PLAIN, .6f);
      const vec3 k = t + n * .001f + u * .008f + vec3{0, .009f, 0};
      m.quad(k, k + u * .026f, k + u * .026f + vec3{0, .010f, 0}, k + vec3{0, .010f, 0});
    }
  }
  m.rec = rec;
  if (rec && high > 0) {
    const vec3 p = xform(m.X, mid + vec3{0, high * .5f, 0} - n * .02f);
    const vec3 h{fabsf(half.x), high * .5f, fabsf(half.z)};
    rec->boxes.push_back({p - h, p + h});
  }
}
// A cash register of the time. c: middle of its foot, n: toward the clerk.
static void till(MB &m, vec3 c, vec3 n) {
  const vec3 u{n.z, 0, -n.x};
  auto box = [&](vec3 at, vec3 h, Finish f) {
    m.st = f;
    const vec3 q = u * h.x + n * h.z;
    m.roundBox(c + u * at.x + vec3{0, at.y, 0} + n * at.z, {fabsf(q.x), h.y, fabsf(q.z)}, .008f);
  };
  const Finish shell = S(0xb8b2a2, M_PLAIN, .45f), dark = S(0x26282a, M_PLAIN, .4f);
  box({0, .05f, 0}, {.2f, .05f, .2f}, dark), box({0, .13f, -.03f}, {.19f, .035f, .17f}, shell), box({0, .2f, -.12f}, {.17f, .05f, .07f}, shell);
  box({-.09f, .29f, -.15f}, {.09f, .035f, .022f}, dark), box({-.09f, .25f, -.15f}, {.015f, .02f, .015f}, dark);
  m.st = S(0x58f0a0, M_GLOW, .4f, .12f);
  for (float s : {-1.f, 1.f}) {
    const vec3 o = c - u * .09f + vec3{0, .29f, 0} + n * (-.15f + s * .024f), w = u * (.065f * s);
    m.quad(o - w - vec3{0, .014f, 0}, o + w - vec3{0, .014f, 0}, o + w + vec3{0, .014f, 0}, o - w + vec3{0, .014f, 0});
  }
  for (int i = 0; i < 6; i++)
    for (int j = 0; j < 4; j++) box({-.14f + i * .042f, .172f, .1f - j * .036f}, {.015f, .008f, .012f}, S(i == 5 ? 0xb03020 : i == 4 ? 0x3060a0 : 0xe8e4d8, M_PLAIN, .5f));
  m.st = S(0xf4f2ea, M_PLAIN, .8f);
  const vec3 t = c + u * .1f + vec3{0, .25f, 0} - n * .1f;
  m.quad(t - u * .03f, t + u * .03f, t + u * .03f + vec3{0, .07f, 0} - n * .02f, t - u * .03f + vec3{0, .07f, 0} - n * .02f);
}
