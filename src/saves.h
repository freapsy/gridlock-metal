// ============================================================================
//  22. SAVED PROGRESS
//      What a player would hate to lose, in one small text file a person can
//      read. The text is put together between two pictures, which takes
//      microseconds, and a thread of its own takes it to the disk: first
//      under another name, then moved into place, so that there is always a
//      whole one. Whatever a file says, every number is brought back into its
//      range on the way in, and what makes no sense is left out.
// ============================================================================

struct SaveData {
  uint64_t jobs = 0, guns = 1, tapes = 0, jumps = 0, races = 0, spots = 0, list = 0, known = 0;
  long cash = 40, earned = 0, score = 0, combo = 0;  // sets of small numbers, a bit for each. list: what Lorraine still wants; known: lessons he needs no more
  int weapon = 0, nades = 0, ammo[WP_N] = {}, pick = 0, bought = 0, stolen = 0, crashes = 0, wrecks = 0, busts = 0, wipes = 0, told[Hud::L_N] = {}, coach[3] = {};
  std::vector<std::pair<int, unsigned>> rides;
  std::vector<std::string>
      skated;  // rides: kind and colour of what is his; skated: rails and ledges that have counted as new; coach: how far the first steps on the board are
  float armor = 0, hour = 17.1f, lap = 0, air = 0, top = 0, pin[2] = {};
  double secs = 0, way[4] = {};
  bool gone = false, asked = false, pinned = false;  // gone: the Vesper at the barricade has been taken; asked: Murray has rung about his cars
  bool music = true, shake = true, invert = false, mute = false, cinematic = false;
  int mag[WP_N] = {-1, -1, -1, -1, -1, -1, -1, -1}, eye[3] = {1, 4, 1};  // rounds in each weapon (-1: a full magazine); first person on, its width, the head's movement
  int gain = 2, sky = 0, view[2] = {};  // the options, which outlive a game. mute: car radios stay off; view: the cameras
  int season = 1, leaves = 2, hudhc = 0, graphics = -1, slowmo = 1, clock = 1, cops = 1;  // more options: the season, the leaf fall, the high-contrast HUD, low to ultra (-1: whatever suits this Mac)
  long tricks = 0;
  int streakBest = 0, chalKind = 0, chalProg = 0, chalDone = 0;
  long chalDay = -1, days = 0;
  int gear[3] = {-1, -1, 0};
  int gearOwned = 0;  // which shop gear he owns; gear: deck, wheels, grip equipped
  bool begun() const { return jobs || secs >= 1; }
  // Every line of the file: written, read and compared through this one list, what matters most first.
  template <class V>
  void each(V &v) {
    v.set("jobs", jobs, DEF_N);
    v.num("cash", cash, 0, 999999999);
    v.num("seconds", secs, 0, 1e9);
    v.cars("rides", rides);
    v.num("ride", pick, 0, 31);
    v.num("murray", bought, 0, STOCK_N);
    v.num("vesper_gone", gone, 0, 1);
    v.num("murray_rang", asked, 0, 1);
    v.set("guns", guns, WP_N);
    v.row("ammo", ammo, WP_N, 0, 999);
    v.row("magazine", mag, WP_N, -1, 99);
    v.num("weapon", weapon, 0, WP_N - 1);
    v.num("grenades", nades, 0, Hero::NADES);
    v.num("armor", armor, 0, 1);
    v.set("tapes", tapes, TAPE_N);
    v.set("jumps", jumps, JUMP_N);
    v.set("races", races, RACE_N);
    v.set("spots", spots, SPOT_N);
    v.num("lap", lap, 0, 3600);
    v.kinds("wanted", list);
    v.num("hour", hour, 0, 23.999);
    v.num("score", score, 0, 1e12);
    v.num("combo", combo, 0, 1e12);
    v.num("earned", earned, 0, 1e12);
    v.row("meters", way, 4, 0, 1e10);
    v.num("air", air, 0, 999);
    v.num("top", top, 0, 999);
    v.num("stolen", stolen, 0, 9999999);
    v.num("crashes", crashes, 0, 9999999);
    v.num("wrecks", wrecks, 0, 9999999);
    v.num("busted", busts, 0, 9999999);
    v.num("wiped_out", wipes, 0, 9999999);
    v.names("skated", skated);
    v.set("lessons", known, Hud::L_N);
    v.row("told", told, Hud::L_N, 0, 9);
    v.row("coach", coach, 3, 0, 99);
    v.num("tricks", tricks, 0, 9999999);
    v.num("courier_streaks", streakBest, 0, 9999);
    v.num("days", days, 0, 99999);
    v.num("chal_day", chalDay, -1, 99999);
    v.num("chal_kind", chalKind, 0, 2);
    v.num("chal_prog", chalProg, 0, 3);
    v.num("chal_done", chalDone, 0, 1);
    v.row("gear", gear, 3, -1, 5);
    v.num("gear_owned", gearOwned, 0, 99);
    v.num("pinned", pinned, 0, 1);
    v.row("pin", pin, 2, -9999, 9999);
    v.num("music", music, 0, 1);
    v.num("shake", shake, 0, 1);
    v.num("invert", invert, 0, 1);
    v.num("mouse", gain, 0, 4);
    v.num("weather", sky, 0, 3);
    v.num("season", season, 0, 3);
    v.num("leaves", leaves, 0, 3);
    v.num("cinematic_hud", cinematic, 0, 1);
    v.num("hud_hc", hudhc, 0, 1);
    v.num("graphics", graphics, -1, 3);
    v.num("slow_motion", slowmo, 0, 1);
    v.num("clock_runs", clock, 0, 1);
    v.num("police", cops, 0, 1);
    v.num("radio_off", mute, 0, 1);
    v.row("camera", view, 2, 0, 2);
    v.row("first_person", eye, 3, 0, 8);
  }
  // What fits by itself but not together.
  void mend() {
    guns |= 1;
    for (int i = 0; i < WP_N; i++)
      if (!(guns >> i & 1)) ammo[i] = 0;
    if (!(guns >> weapon & 1)) weapon = WP_FISTS;
    if (pick >= (int)rides.size()) pick = 0;
  }
};
static_assert(TAPE_N <= 64 && JUMP_N <= 64, "a set has 64 places");

struct SaveOut {
  std::string s;
  void put(const char *k, const std::string &v) {
    s += k;
    s += v;
    s += '\n';
  }
  static std::string say(double v) { return fmt(v == floor(v) && fabs(v) < 1e15 ? "%.0f" : "%.7g", v); }
  static std::string say(float v) { return fmt("%.6g", v); }
  static std::string say(long v) { return std::to_string(v); }
  static std::string say(int v) { return std::to_string(v); }
  static std::string say(bool v) { return v ? "1" : "0"; }
  void set(const char *k, uint64_t &v, int n) {
    std::string o;
    for (int i = 0; i < n; i++)
      if (v >> i & 1) o += " " + std::to_string(i);
    put(k, o);
  }
  void kinds(const char *k, uint64_t &v) {
    std::string o;
    for (int c = 0; c < VK_N; c++)
      if (v >> kindOf(c) & 1) o += " " + std::to_string(c);
    put(k, o);
  }
  template <class T>
  void num(const char *k, T &v, double, double) {
    put(k, " " + say(v));
  }
  template <class T>
  void row(const char *k, T *v, int n, double, double) {
    std::string o;
    for (int i = 0; i < n; i++) o += " " + say(v[i]);
    put(k, o);
  }
  void cars(const char *k, std::vector<std::pair<int, unsigned>> &v) {
    std::string o;
    for (auto &q : v) o += fmt(" %d 0x%06x", codeOf(q.first), q.second);
    put(k, o);
  }
  void names(const char *k, std::vector<std::string> &v) {
    for (auto &q : v) put(k, " " + q);
  }
};
// One line of the file. Only the field with its name looks at it.
struct SaveIn {
  std::string key;
  const char *p;
  bool hit = false;
  bool mine(const char *k) { return key == k && (hit = true); }
  bool next(double &v) {
    char *e;
    v = strtod(p, &e);
    if (e == p || (*e && !isspace((unsigned char)*e)) || !(fabs(v) < 1e300)) return false;
    p = e;
    return true;
  }
  void set(const char *k, uint64_t &v, int n) {
    if (!mine(k)) return;
    v = 0;
    for (double q; next(q);)
      if (q >= 0 && q < n && q == floor(q)) v |= 1ull << (int)q;
  }
  void kinds(const char *k, uint64_t &v) {
    if (!mine(k)) return;
    v = 0;
    for (double q; next(q);)
      if (q >= 0 && q < VK_N && q == floor(q)) v |= 1ull << kindOf((int)q);
  }
  template <class T>
  void num(const char *k, T &v, double lo, double hi) {
    double q;
    if (mine(k) && next(q)) v = (T)std::max(lo, std::min(hi, q));
  }
  template <class T>
  void row(const char *k, T *v, int n, double lo, double hi) {
    if (!mine(k)) return;
    double q;
    for (int i = 0; i < n && next(q); i++) v[i] = (T)std::max(lo, std::min(hi, q));
  }
  void cars(const char *k, std::vector<std::pair<int, unsigned>> &v) {
    if (!mine(k)) return;
    v.clear();
    for (double a, b; v.size() < 32 && next(a) && next(b);)
      if (a >= 0 && a < VK_N && b >= 0 && b <= 0xffffff) {
        const int k = kindOf((int)a);
        v.push_back({k, (unsigned)b});
      }
  }
  void names(const char *k, std::vector<std::string> &v) {
    if (!mine(k)) return;
    std::string o;
    while (*p && (*p <= 32 || *p == 127)) p++;
    for (; *p && o.size() < 48; p++)
      if (*p >= 32 && *p < 127) o += *p;
    if (!o.empty() && v.size() < 200 && std::find(v.begin(), v.end(), o) == v.end()) v.push_back(o);
  }
};

#include "save_adapter.h"
namespace IFone { static void savePhone(); }
struct Saves : gridlock_SaveFlow {
  static const int VERSION = 1;
  Saves() : gridlock_SaveFlow{} {
    off = true;
    hour = due = -1;
    markT = 9;
  }
  std::string dir, last, lastIdle;
  SaveData held;
  std::thread pen;
  std::atomic<bool> busy{false};
  std::atomic<int> result{0};
  int writes = 0;
  ~Saves() {
    if (pen.joinable()) pen.join();
  }  // result: 1 written, 2 not

  static std::string folder() {
    if (const char *d = getenv("GRIDLOCK_SAVES")) return *d == '/' ? d : "";  // tests: a folder of their own
    const char *h = getenv("HOME");
    if (!h || *h != '/') {
      const passwd *w = getpwuid(getuid());
      h = w ? w->pw_dir : nullptr;
    }
    return h && *h == '/' ? std::string(h) + "/Library/Application Support/GRIDLOCK 02 FPS Blood" : "";
  }
  enum class Load { missing, complete, failed };
  static Load load(const std::string &path, std::string &s) {
    struct stat st;
    if (lstat(path.c_str(), &st)) return errno == ENOENT ? Load::missing : Load::failed;
    if (!S_ISREG(st.st_mode) || st.st_size < 0 || st.st_size >= (1 << 18)) return Load::failed;
    FILE *q = fopen(path.c_str(), "rb");
    if (!q) return Load::failed;
    s.resize((size_t)st.st_size);
    const bool full = fread(s.data(), 1, s.size(), q) == s.size() && fgetc(q) == EOF && !ferror(q);
    return !fclose(q) && full ? Load::complete : Load::failed;
  }
  // The first start takes over the progress of the version without first person; its own file stays as it is.
  static void adopt(const std::string &to) {
    const std::string from = to.substr(0, to.size() - 4) + "/save.txt", here = to + "/save.txt";
    struct stat st;
    if (to.size() < 4 || to.compare(to.size() - 4, 4, " FPS") || !lstat(here.c_str(), &st) || errno != ENOENT) return;
    std::string s;
    SaveData d;
    if (load(from, s) == Load::complete && parse(s, d)) write(to, "save.txt", s, true);
  }
  static std::string text(SaveData d) {
    std::string encoded;
    if (GridSave::text(d, encoded)) return encoded;
    SaveOut o;
    o.s = fmt("GRIDLOCK 02 SAVE %d\n# Written by the game while it runs. Lines it does not know are skipped; without this file it starts from the beginning.\n",
              VERSION);
    d.each(o);
    return o.s + "end\n";
  }
  // False when this is no save at all.
  static bool parse(const std::string &s, SaveData &d) {
    switch (GridSave::parse(s, d)) {
      case GridSave::Read::accepted: return true;
      case GridSave::Read::rejected: return false;
      case GridSave::Read::fallback: break;
    }
    int known = 0;
    bool end = false;
    for (size_t i = s.compare(0, 3, "\xef\xbb\xbf") ? 0 : 3; i < s.size() && !end;) {
      const size_t e = s.find_first_of("\r\n", i);
      const bool cut = e == std::string::npos;
      const std::string l = s.substr(i, cut ? e : e - i);
      i = cut ? s.size() : e + 1;
      const size_t a = l.find_first_not_of(" \t");
      if (a == std::string::npos || l[a] == '#') continue;
      const size_t b = std::min(l.size(), l.find_first_of(" \t", a));
      SaveIn in{l.substr(a, b - a), l.c_str() + b};
      if (in.key == "end")
        end = true;
      else if (!cut) {
        d.each(in);
        known += in.hit;
      }
    }  // a last line without an end may be half a number
    d.mend();
    return known >= 3;
  }
  static bool write(const std::string &dir, const char *name, const std::string &s, bool exclusive = false) {
    if (dir.empty()) return false;
    for (size_t i = 1; i <= dir.size(); i++)
      if (i == dir.size() || dir[i] == '/') mkdir(dir.substr(0, i).c_str(), 0755);
    const std::string to = dir + "/" + name, tmp = to + "." + std::to_string(getpid());
    const int f = ::open(tmp.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (f < 0) return false;
    size_t n = 0;
    while (n < s.size()) {
      const ssize_t k = ::write(f, s.data() + n, s.size() - n);
      if (k > 0)
        n += (size_t)k;
      else if (k == 0 || errno != EINTR)
        break;
    }
    bool ok = n == s.size() && !fsync(f);
    ok = !close(f) && ok;
    // Publish a recovery copy only if its name is still free. Never replace a previous backup.
    if (ok) ok = exclusive ? !link(tmp.c_str(), to.c_str()) : !rename(tmp.c_str(), to.c_str());
    if (!ok || exclusive) unlink(tmp.c_str());
    return ok;
  }
  // Only a missing slot is a fresh start. Preserve any noncanonical input before replacing it.
  void open(const std::string &d) {
    dir = d;
    const std::string f = dir + "/save.txt", aside = dir + "/save.bad.txt";
    std::string s;
    const Load state = dir.empty() ? Load::failed : load(f, s);
    const bool blank = s.find_first_not_of(" \t\r\n") == std::string::npos;
    SaveData q;
    const bool parsed = state == Load::complete && !blank && parse(s, q);
    const auto plan = bloodCall<grid_save_flow_open>(this, state == Load::missing, state == Load::complete,
                                                     blank, parsed, parsed && text(q) == s, q.begun());
    held = plan.accept ? q : SaveData();
    if (plan.backup) {
      std::string copy;
      const Load backup = load(aside, copy);
      const bool published = backup == Load::missing && write(dir, "save.bad.txt", s, true);
      bloodCall<grid_save_flow_backup>(this, backup == Load::complete && copy == s, published);
    }
    last = text(held);
    lastIdle.clear();
    options();
  }
  SaveData take() const;
  void keep(SaveData &d) const;
  void options() const;
  void apply(const SaveData &d);
  std::array<long, 10> marks() const;  // 83_progress.inc, once the menus are known
  void resume() {
    apply(held);
    start(true);
  }
  void anew();
  gridlock_SaveMarks sample() const {
    gridlock_SaveMarks data;
    const auto values = marks();
    static_assert(std::size(gridlock_SaveMarks{}.slots) == std::tuple_size_v<decltype(values)>);
    std::copy(values.begin(), values.end(), data.slots);
    return data;
  }
  void start(bool o) {
    const auto data = sample();
    bloodCall<grid_save_flow_start>(this, o, &data);
  }

  // Hands a new text to the pen unless nothing has changed; false while the pen is still busy. Time that passes is no change.
  bool put(bool loud_) {
    if (readOnly || busy) return false;
    const SaveData d = take();
    SaveData i = d;
    i.secs = 0;
    i.hour = 0;
    const std::string s = text(d), idle = text(i);
    if (!bloodCall<grid_save_flow_write>(this, loud_, s == last, idle == lastIdle)) return true;
    if (pen.joinable()) pen.join();
    last = s;
    lastIdle = idle;
    held = d;
    busy = true;
    writes++;
    pen = std::thread([this, s, to = dir] {
      result = write(to, "save.txt", s) ? 1 : 2;
      busy = false;
    });
    return true;
  }
  // Once a picture while he plays: anything worth telling is written half a second later, the rest once a minute.
  void step(float dt) {
    if (off || apart()) return;  // the war is no part of the story
    const auto data = readOnly ? gridlock_SaveMarks{} : sample();
    const auto plan = bloodCall<grid_save_flow_step>(this, &data, dt, gEnv.hour, readOnly ? 0 : result.exchange(0));
    if (plan.clear) {
      last.clear();
      lastIdle.clear();
    }
    if (plan.warn_read) gDash.say("NOT SAVED", "Check your save file and restart.", 0xff5a4a, 6);
    if (plan.warn_write) gDash.say("NOT SAVED", "Your progress is not being kept.", 0xff5a4a, 6);
    if (plan.request && !put(plan.urgent)) bloodCall<grid_save_flow_retry>(this, plan.urgent);
  }
  void quit() {
    IFone::savePhone();
    if (off) return;
    if (pen.joinable()) pen.join();
    SaveData d = on && !readOnly ? take() : held;
    const auto plan = bloodCall<grid_save_flow_exit>(this, d.secs, readOnly ? 0 : result.exchange(0));
    if (!plan.allowed) return;
    if (plan.retry) last.clear();
    if (!plan.current) d = held;
    keep(d);
    const std::string s = text(d);
    if (s != last && write(dir, "save.txt", s)) last = s;
  }

  // ---- what the player sees of it ----
  static std::string line(const SaveData &d) {
    int m = 0;
    while (m < DEF_N && d.jobs >> m & 1) m++;
    const int s = (int)d.secs, n = __builtin_popcountll(d.jobs);
    return (m == DEF_N ? std::string("All jobs done") : fmt("Job %d of %d: ", n + 1, DEF_N) + DEF[m].name) + ",  $" + commas(d.cash) +
           (s < 3600 ? fmt(",  %d min", std::max(1, s / 60)) : fmt(",  %d h %d min", s / 3600, s / 60 % 60));
  }
  void mark() const {  // a small tape under the bars at the upper right
    if (markT > 1.9f || missions.talking()) return;
    Ink::Dim d(ink, .85f * sat(markT * 6) * sat((1.9f - markT) * 2.5f));
    const float x = ink.W - 28, y = hud.cornerY + 14, w = ink.width(FN_CAPS, 12.5f, "SAVED", .06f);
    Ink::Fx f = Hud::ol(1.8f);
    f.track = .06f;
    ink.text(FN_CAPS, 12.5f, x, y, Ink::C(Ink::PAPER), "SAVED", 1, f);
    ink.icon(IC_TAPE, x - w - 14, y, 16, Ink::C(Ink::PAPER), Hud::ol(1.6f));
    hud.take(x - w - 24, y - 9, w + 24, 18);
  }
};
static Saves saves;
