#pragma once
// The file, text pointers, PCM buffers and the Core Audio handoff live on the
// host. Casting, priority, phrase history matching and decoding live in Blood.
// Only the tiny directory and subtitles are resident, even for a large bank.
struct StreetVoices {
  struct Control { uint32_t serial = 0; float gain = 0, pan = 0; bool paused = false; };
  struct Slot { uint32_t serial = 0; std::vector<float> pcm; };
  Slot slot[3];
  std::atomic<uint32_t> read{0}, written{0};
  size_t cursor = 0;                 // callback only
  std::vector<gridlock_StreetTake> takes;
  std::vector<uint32_t> roster[65];
  std::vector<char> subtitles;
  std::vector<uint8_t> compressed;
  uint32_t history[12]{};
  float start = -1, until = -1;
  int speaker = -1, priority = 0, fd = -1;
  bool tried = false;
  ~StreetVoices() { if (fd >= 0) close(fd); }

  bool openBank(const std::string &path) {
    if (tried) return !takes.empty();
    tried = true;
    fd = open(path.c_str(), O_RDONLY | O_CLOEXEC);
    if (fd < 0) return false;
    static_assert(sizeof(gridlock_StreetTake)==24);
    struct stat st{};
    uint32_t h[3]{};
    if (fstat(fd, &st) || pread(fd,h,12,0)!=12 || memcmp(h,"GSV1",4) ||
        !h[1] || h[1]>20000 || !h[2] || h[2]>4000000) return false;
    std::vector<gridlock_StreetTake> dir(h[1]);
    size_t bytes = dir.size()*sizeof(dir[0]);
    subtitles.resize(h[2]);
    if (pread(fd,dir.data(),bytes,12)!=ssize_t(bytes) ||
        pread(fd,subtitles.data(),h[2],12+bytes)!=ssize_t(h[2])) return false;
    uint64_t end = 12+bytes+h[2];
    for (auto &t: dir) {
      const unsigned cue=t.cue&0x7fffffffu;
      const bool flagged=t.cue&0x80000000u;
      if (!t.actor || t.actor>64 || !cue || cue>139 || t.text>=h[2] || !memchr(&subtitles[t.text],0,std::min(166u,h[2]-t.text)) ||
          t.offset<end || !t.bytes || t.bytes>(flagged?529200u:165375u) || uint64_t(t.offset)+t.bytes>uint64_t(st.st_size)) return false;
      end=uint64_t(t.offset)+t.bytes;
    }
    for (unsigned i=0;i<dir.size();++i)
      if (!(dir[i].cue&0x80000000u)) roster[dir[i].actor].push_back(i);
    takes.swap(dir);
    return true;
  }
  void prepare() {
    if (tried) return;
    const char *path = getenv("GRIDLOCK_STREET_VOICES");
    if (path) { openBank(path); return; }
    // Private builds may include a matching cast. Public builds share one
    // optional local pack across updates. No download or writes on startup.
    const std::string bundled = assetPath("street-voices.bin");
    if (access(bundled.c_str(), R_OK) == 0) { openBank(bundled); return; }
    const char *home = getenv("HOME");
    if (home && *home == '/') {
      openBank(std::string(home) + "/Library/Application Support/GRIDLOCK Blood/street-voices.bin");
    } else {
      tried = true;
    }
  }
  // Simulation thread. The actor index keeps selection proportional to a
  // single speaker's repertoire and preserves the order of dialogue pairs.
  bool playIndex(int id, int which, float distance, float now, const char *&line, float &remaining) {
    if (which<0 || size_t(which)>=takes.size()) return false;
    const auto &t = takes[which];
    if (!bloodCall<grid_street_eligible>(t.cue,distance,now<start ? 0.f : until-now,priority)) return false;
    const uint32_t w = written.load(std::memory_order_relaxed);
    if (w-read.load(std::memory_order_acquire)>=3) return false;
    auto &s = slot[w%3];
    compressed.resize(t.bytes);
    if (pread(fd,compressed.data(),t.bytes,t.offset)!=ssize_t(t.bytes)) return false;
    s.pcm.resize(4*t.bytes);
    if (!bloodCall<grid_street_decode>(compressed.data(),compressed.size(),s.pcm.data(),s.pcm.size())) return false;
    line = &subtitles[t.text];
    remaining = s.pcm.size()/44100.f+.12f;
    speaker = id;
    start = now;
    until = now + s.pcm.size()/44100.f;
    priority = bloodCall<grid_street_priority>(t.cue);
    history[w%12] = t.phrase;
    s.serial = w+1;
    written.store(w+1,std::memory_order_release);
    return true;
  }
  bool cast(int id, unsigned actor, std::initializer_list<unsigned> cues, float distance, float now,
            float hour, bool familiar, const char *&line, float &remaining) {
    if (actor>=std::size(roster) || roster[actor].empty() || distance>12.f) return false;
    const auto &ids=roster[actor];
    const int which=bloodCall<grid_street_pick>(actor,cues.begin(),cues.size(),written.load(std::memory_order_relaxed),
                    hour,familiar,takes.data(),takes.size(),ids.data(),ids.size(),history,std::size(history));
    return playIndex(id,which,distance,now,line,remaining);
  }
  bool speak(int id, int voice, unsigned cue, float distance, float now, const char *&line, float &remaining) {
    return cast(id,bloodCall<grid_street_actor>(id,voice),{cue},distance,now,12.f,false,line,remaining);
  }
  float mouth(float t) const {
    // Latest slot remains immutable until another line is published.
    const auto &pcm=slot[(written.load(std::memory_order_relaxed)-1u)%3].pcm;
    return bloodCall<grid_street_mouth>(pcm.data(),pcm.size(),t-start);
  }
  bool active(int id, float t) const { return speaker==id && t>=start && t<until; }
  // Single consumer. Frames for a newer request can arrive before the
  // corresponding camera snapshot. Wait for it rather than losing the line.
  const float *pull(const Control &c, int &length) {
    if (c.paused) return nullptr;
    auto r=read.load(std::memory_order_relaxed);
    const auto w=written.load(std::memory_order_acquire);
    while (r!=w) {
      auto &s=slot[r%3];
      if (int32_t(c.serial-s.serial)<0) break;
      if (s.serial==c.serial && cursor<s.pcm.size() && c.gain>0) {
        length=std::min(length,int(s.pcm.size()-cursor));
        cursor+=length;
        return s.pcm.data()+cursor-length;
      }
      cursor=0;
      read.store(++r,std::memory_order_release);
    }
    return nullptr;
  }
};
