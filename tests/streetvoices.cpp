// Optional argument: GSV1 file. No graphics, devices, or saves.
#include <algorithm>
#include <atomic>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <fcntl.h>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>
static std::string assetPath(const char *p) {return p;}
#include "street_voices.h"
int main(int argc,char **argv) {
  if (argc==2 && !strcmp(argv[1],"--local-pack")) {
    StreetVoices local;
    local.prepare();
    assert(local.tried && !local.takes.empty());
    const auto *index=local.takes.data();
    local.prepare();
    assert(index==local.takes.data());
    fprintf(stderr,"%zu local takes loaded once\n",local.takes.size());
    return 0;
  }
  StreetVoices missing;
  assert(!missing.openBank("/dev/null"));
  const char *line="fallback";
  float duration=0;
  assert(!missing.speak(9,4,1,1,0,line,duration) && !strcmp(line,"fallback"));
  if (argc<2) return 0;
  StreetVoices v;
  assert(v.openBank(argv[1]));
  int actors=0, phrases=0, total=0;
  auto t=std::chrono::steady_clock::now();
  for (int gender:{0,4}) for (int id=1; id<=32; id++) {
    bool heard=false;
    for (int cue:{1,9,10,12,13,16}) {
      float at=total++*10.f;
      duration=0;
      if (!v.speak(id,gender,cue,1.f,at,line,duration)) continue;
      assert(duration>0 && v.active(id,at) && !v.active(id,at+duration));
      if (phrases<3) fprintf(stderr,"id %d cue %d %s\n",id,cue,line);
      int n=128;
      StreetVoices::Control c{v.written.load(),1.f,0.f,true};
      assert(!v.pull(c,n));
      c.paused=false;
      float peak=0; int frames=0;
      while (const float *samples=v.pull(c,n)) {
        for(int i=0;i<n;++i) peak=std::max(peak,std::abs(samples[i]));
        frames+=n;n=128;
      }
      assert(peak>.005f && peak<=1.f && frames>11000 && frames<=6*44100);
      assert(v.read==v.written);
      heard=true;
      ++phrases;
    }
    actors+=heard;
  }
  double dt=std::chrono::duration<double>(std::chrono::steady_clock::now()-t).count();
  fprintf(stderr,"%zu takes, %d/64 NPCs, %d lines decoded and pulled in %.1f ms\n",v.takes.size(),actors,phrases,dt*1000);
  assert(actors==64 && phrases>=100);

  if (argc>2 && !strcmp(argv[2],"--audit")) {
    size_t plays=0;
    for(size_t i=0;i<v.takes.size();++i) {
      auto &take=v.takes[i];
      if(take.cue & 0x80000000u) continue;
      assert(v.playIndex(1,i,1.f,v.until+1.f,line,duration));
      assert(*line);
      StreetVoices::Control c{v.written.load(),1.f,0.f,false};
      int n=1024,frames=0;
      float peak=0;
      while(const float *pcm=v.pull(c,n)) {
        for(int j=0;j<n;++j) {
          float a=std::abs(pcm[j]);
          assert(a<=1.f);
          peak=std::max(peak,a);
        }
        frames+=n;n=1024;
      }
      assert(peak>.001f && frames==4*take.bytes);
      ++plays;
    }
    fprintf(stderr,"%zu/%zu full tracks passed through the game decoder and audio queue\n",plays,v.takes.size());
    assert(plays==v.takes.size());
  }
}
