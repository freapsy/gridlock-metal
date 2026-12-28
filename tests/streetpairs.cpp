// Run from the repository with build/streetpairs path/to/street-voices.bin.
// Run each scene alone, with reversed seating order, through the real Blood selector.
#include <algorithm>
#include <atomic>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <fcntl.h>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>
static std::string assetPath(const char *p) {return p;}
#include "street_voices.h"
int main(int argc, char **argv) {
  if(argc<2) return 0;
  StreetVoices voices;
  assert(voices.openBank(argv[1]));
  int pairs=0;
  for(size_t i=0;i<voices.takes.size();++i) {
    auto entry=&voices.takes[i];
    if(entry->cue!=19) continue;
    assert(i+1<voices.takes.size() && entry[1].cue==20);
    gridlock_StreetPartner cast[2]={{123,1,0,entry[1].actor,2,1,0,true,false,true,0},
                                    {456,0,0,entry[0].actor,2,1,0,true,false,true,0}};
    gridlock_StreetPairFrame f{1,100,0};
    gridlock_StreetPair s{};
    uint32_t history[12]{};
    auto next=[&](){return bloodCall<grid_street_pair_turn>(&s,&f,cast,2,entry,2,history,12);};
    auto open=next();
    assert(open.slot==1 && open.take==0 && !open.answering);
    history[0]=entry[0].phrase;
    f.now+=bloodCall<grid_street_pair_played>(&s,false,++f.serial,f.now,1+entry[0].bytes/11025.f);
    auto reply=next();
    assert(reply.slot==0 && reply.take==1 && reply.answering);
    history[1]=entry[1].phrase;
    f.now+=20;
    assert(next().slot<0);
    ++pairs;
  }
  fprintf(stderr,"%d scenes with correct answer and repetition guard\n",pairs);
  assert(pairs==1500);
}
