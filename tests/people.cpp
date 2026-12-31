// people gl|metal DIR [name]   portraits: citizens in daylight and at night, near and in the middle distance
#define LOOK_LIBRARY
#include "look.cpp"
#include <cassert>
#include "studio.h"
int main(int argc, char **argv) {
  if (argc < 3) return 1;
  // Use native 4K targets for the full gallery, not only the two turntables.
  const std::string capture = argc > 3 ? argv[3] : "";
  if (capture == "player") w = 864, h = 1080;
  if (capture == "balance") w = 1280, h = 720;
  if (capture=="stand" || capture=="portrait" || capture=="frau" || capture=="frau_stand" ||
      capture=="frau_pose" || capture=="frau_pier" || capture=="frau_mood" || capture=="frau_hand")
    w = 3840, h = 2160;
  if (argc > 3 && !strcmp(argv[3], "studio")) w = h = 2160;
  if (getenv("GRIDLOCK_STUDY_HD")) w=3840,h=2160;
  boot(!strcmp(argv[1], "metal"));
  const std::string dir = argv[2], only = argc > 3 ? argv[3] : "";
  if (getenv("GRIDLOCK_STUDY_FAST")) quick = true;
  game.in.hit[K_OK] = true, step(2);
  front.sky = 1, gEnv.rate = 0;
  fps.on = true, fps.bob = false, hero.weapon = WP_FISTS;
  player.toFoot({-33, 0, -1}, 0), step(30);
  if (only == "player") {
    // Measure the playable character, not an NPC wearing the same outfit.
    // Stand on the same patch of pavement for every sample. Supply velocity
    // and integrate the stride, as on a treadmill, to keep the camera fixed.
    fps.on = fps.inside = false;
    R.shutter = 0;
    gEnv.hour = 15;
    gEnv.rain = gEnv.fog = gEnv.wet = 0;
    for (auto &n : life.npc) n.on = false;
    step(6);
    player.toFoot(hero.p, 0);
    const vec3 anchor = player.base();
    const auto sample = [&](float t, float speed, float dt) {
      player.clock = gTime = game.shown.t = t;
      hero.v = player.hv = {speed, 0, 0};
      player.phase += dt * speed * TAU / player.stepLen(speed);
      player.pose(dt);
      player.write(game.shown);
    };
    const bool movie = argc > 4 && !strcmp(argv[4],"frames");
    const auto record = [&](std::string name, float angle, bool face, int passes) {
      View v;
      v.at = anchor + vec3{.07f, face ? 1.59f : .91f, 0};
      v.eye = v.at + yawDir(angle)*(face ? 1.05f : 3.8f) + vec3{0,face ? .015f : .25f,0};
      v.fov = face ? .43f : .535f;
      v.focus = len(v.at-v.eye);
      v.dof = 0;
      for (int i=0; i<passes; ++i) game.draw(v,1.f/60,fb,w,h,1,false),done();
      if (!name.empty()) png(dir + "/" + name + ".png");
      else {
        // Optional stream for a side-by-side motion review. No capture
        // buffers or image encoders remain live between frames.
        static std::vector<uint8_t> pixels(size_t(w)*h*4);
        glBindFramebuffer(GL_FRAMEBUFFER,fb);
        glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());
        if (fwrite(pixels.data(),1,pixels.size(),stdout)!=pixels.size()) exit(4);
      }
    };
    sample(.7f,0,0);
    record("face",.38f,true,12);
    record("rest",.46f,false,10);
    record("back",2.69f,false,10);
    // Test the actual 57-bone mesh where the head and arm weights meet.
    // A black sliver in sunlight was two folded triangles, invisible to
    // a check of joint positions alone.
    int reversed = 0, checked = 0;
    const auto collar = [&]() {
      const auto &body = gBodies.body.back();
      if (body.bones != B_ALL || body.bare.i.empty()) exit(3);
      Bodies::Aff bones[B_ALL];
      gBodies.pose(body,player.sk,player.look,bones);
      Mesh mesh;
      Finish paint[BS_N]{};
      Bodies::skin(mesh,body.bare,bones,paint);
      for (size_t i=0; i+2<mesh.i.size(); i+=3) {
        const auto &p = body.bare.v[mesh.i[i]];
        if (p.slot != BS_SKIN || p.p[1]<8600 || p.p[1]>11800 || abs(p.p[2])>4400) continue;
        const auto &a=mesh.v[mesh.i[i]], &b=mesh.v[mesh.i[i+1]], &c=mesh.v[mesh.i[i+2]];
        if (dot(cross(b.p-a.p,c.p-a.p),a.n+b.n+c.n) <= 0) ++reversed;
        ++checked;
      }
    };
    collar();
    Skel last{};
    float jump = 0, feet = 0, sway = 0;
    int blink = -1;
    for (int i=0; i<=720; ++i) {
      const float t = i/60.f;
      const float speed = 1.5f*smooth(4,5,t)+4.8f*smooth(6,8,t)-6.3f*smooth(10,12,t);
      sample(movie ? t+4 : t,speed,1.f/60);
      collar();
      const auto &s = player.sk;
      if (i == 0) last = s;
      for (auto j : s.j)
        if (!std::isfinite(j.x+j.y+j.z)) return 3;
      if (i<=240) {
        sway = std::max(sway,fabsf(s.j[J_PELVIS].z-anchor.z));
        for (auto j : {J_SOL,J_SOR}) feet = std::max(feet,len(s.j[j]-last.j[j]));
      }
      for (int q=0; q<2; ++q) {
        auto palm = [q](const Skel &k) { return len(k.j[J_PML+q]-k.j[J_HAL+3*q]); };
        jump = std::max(jump,fabsf(palm(s)-palm(last)));
      }
      last = s;
      if (blink < 0 && bloodCall<grid_player_expression>(game.shown.t,speed,0.f).blink > .94f) {
        blink = i;
        if (!movie) record("blink",.38f,true,6);
      }
      if (!movie && (i == 332 || i == 525)) record(i == 332 ? "step" : "run",1.17f,false,8);
      if (movie && i < 720 && !(i%2)) {
        const bool face = i < 240;
        const float angle = face ? .38f : .52f+.80f*smooth(4,8,t);
        record("",angle,face,i == 0 || i == 240 ? 9 : 1);
      }
    }
    fprintf(stderr,"pelvis %.2f mm, standing sole step %.3f mm, max grip step %.2f mm\n",1000*sway,1000*feet,1000*jump);
    fprintf(stderr,"collar triangles checked %d, reversed %d\n",checked,reversed);
    if (!checked || reversed || blink < 0 || sway < .01f || sway > .035f || feet > .0002f || jump > .002f) return 3;
    return 0;
  }
  auto shot = [&](const char *n, float dist, float fan, float hour, int from, float pitch = 0) {
    if (!only.empty() && std::string(n).find(only) == std::string::npos) return;
    gEnv.hour = hour;
    mcam.yaw = 0, mcam.pitch = pitch, step(40);
    int k = 0;
    for (int i = 0; i < NPC_N; i++) {
      auto &q = life.npc[i];
      q.on = k < 7;
      if (!q.on) continue;
      q.look = (from + k) % 7 ? citizenLook(*new Rng(from * 100 + k)) : player.look;
      q.lk = gWardrobe.put(q.look);
      k++;
    }
    for (int f = 0; f < 3; f++) {
      k = 0;
      for (int i = 0; i < NPC_N && k < 7; i++) {
        auto &q = life.npc[i];
        const float a = (k - 3) * fan;
        q.p = hero.p + vec3{cosf(a) * dist, 0, sinf(a) * dist};
        q.yaw = PI + a + (k % 3 - 1) * .35f, q.v = {}, q.sp = 0, q.mode = 0;
        k++;
      }
      step(1);
    }
    if (!quick) png(dir + "/" + n + ".png");
  };
  if(only=="cloth"){  // every pattern of Bodies::clothOf on the first two passers-by who wear it: cloth1a, cloth1b ...
    R.shutter=0; quick=true;
    for(auto &n:life.npc) n.on=false;
    auto &n=life.npc[0]; n.on=true; n.p=hero.p+vec3{2,0,0}; n.yaw=PI; n.mode=Life::M_STAND; n.hp=1; n.rag=-1; gEnv.hour=15; step(20);
    for(int c=1;c<7;c++){
      Rng gen(31);
      for(int found=0,tries=0;found<2;){
        assert(++tries<5000);
        const Look l=citizenLook(gen); const uint32_t who=Bodies::hash(l);
        if(Bodies::clothOf(l,Bodies::suitOf(l,who),who)!=c) continue;
        n.look=l; n.lk=gWardrobe.put(l); n.home=n.p;
        for(int f=0;f<10;f++){
          game.advance(1.f/60);
          auto &o=game.shown.npc[0]; o.id=6; o.pose=PK_NONE; o.p=n.p; o.look=n.lk; o.yaw=PI; o.talk=o.cheer=o.react=0;
          auto k=personSkel(o,n.look,game.shown);
          View v; v.at=k.j[J_CHEST]+vec3{0,.02f,0}; if(c==2||c==3) v.at.y-=.35f; v.eye=v.at+vec3{-1.7f,.1f,.5f}*(c==2||c==3?1.7f:1.f); v.fov=.62f;
          viewmodel.up=0; fps.inside=false; game.draw(v,1.f/60,fb,w,h,1,false); done();
        }
        png(dir+"/cloth"+std::to_string(c)+(found++?"b":"a")+".png");
      }
    }
    return 0;
  }
  if(only.rfind("kopf",0)==0){  // the head of body N at rest as bare triangles for the code picture (vorbild/kopf.mm): kopfN
    const int k=std::max(0,atoi(only.c_str()+4));
    const Bodies::Body &b=gBodies.body[k]; const vec3 eye=b.e[B_HEAD];
    std::vector<float> o;
    auto put=[&](const Bodies::Part &q){
      for(size_t t=0;t+2<q.i.size();t+=3){
        bool on=true; for(int c=0;c<3;c++) on&=Bodies::rest(q.v[q.i[t+c]]).y>eye.y-.36f;
        if(on) for(int c=0;c<3;c++){ const auto &v=q.v[q.i[t+c]]; const vec3 p=Bodies::rest(v);
          for(float f:{p.x-eye.x,p.y-eye.y,p.z,v.n[0]/127.f,v.n[1]/127.f,v.n[2]/127.f,v.uv[0]/65535.f,v.uv[1]/65535.f,(float)v.layer,(float)v.slot}) o.push_back(f); }
      }
    };
    put(b.suit[0].lod[0]), put(b.brow);
    FILE *f=fopen((dir+"/kopf"+std::to_string(k)+".bin").c_str(),"wb"); if(!f) return 1;
    fwrite(o.data(),4,o.size(),f), fclose(f);
    int n[BS_N]={}; vec3 lo[BS_N],hi[BS_N]; for(size_t i=0;i<o.size();i+=10){ const int s=(int)o[i+9]; const vec3 p{o[i],o[i+1],o[i+2]}; if(!n[s]++) lo[s]=hi[s]=p; lo[s]={std::min(lo[s].x,p.x),std::min(lo[s].y,p.y),std::min(lo[s].z,p.z)}; hi[s]={std::max(hi[s].x,p.x),std::max(hi[s].y,p.y),std::max(hi[s].z,p.z)}; }
    for(int s=0;s<BS_N;s++) if(n[s]) printf("slot %d: %d triangles, %.3f %.3f %.3f .. %.3f %.3f %.3f, picture %d\n",s,n[s]/3,lo[s].x,lo[s].y,lo[s].z,hi[s].x,hi[s].y,hi[s].z,0);
    return 0;
  }
  if(only=="portrait"){  // his own head from the cameras of the code picture (vorbild/kopf.mm): three quarters, close, from the front at night; then a woman
    R.shutter=0; quick=true;
    for(auto &n:life.npc) n.on=false;
    auto &n=life.npc[0]; n.on=true; n.p=hero.p+vec3{2,0,0}; n.yaw=PI; n.mode=Life::M_STAND; n.hp=1; n.rag=-1;
    Rng gen(270); Look fem=citizenLook(gen); while(!fem.fem) fem=citizenLook(gen); fem.hatT=fem.hairT=0;
    const float cam[4][5]={{-20,.90f,-.012f,.150f,16},{14,.70f,-.022f,.072f,16},{0,.70f,0,.092f,22.5f},{18,.90f,-.03f,.150f,16}};
    for(int i=0;i<4;i++){
      const float *c=cam[i],a=c[0]*PI/180; gEnv.hour=c[4]; step(20);
      n.look=i==3?fem:player.look; n.lk=gWardrobe.put(n.look); n.home=n.p;
      for(int f=0;f<14;f++){
        game.advance(1.f/60);
        auto &o=game.shown.npc[0]; o.id=6; o.pose=PK_NONE; o.p=n.p; o.look=n.lk; o.yaw=PI; o.talk=o.cheer=o.react=0; o.gaze=0;
        auto k=personSkel(o,n.look,game.shown);
        View v; v.at=k.j[J_HEAD]+vec3{0,.012f+c[2],0}; v.eye=v.at+vec3{-cosf(a)*c[1],.02f,-sinf(a)*c[1]}; v.fov=2*atanf(c[3]/c[1]); v.focus=c[1]-.08f; v.dof=.35f;
        viewmodel.up=0; fps.inside=false; game.draw(v,1.f/60,fb,w,h,1,false); done();
      }
      png(dir+"/portrait"+std::to_string(i)+".png");
    }
  }
  if(only=="hats"){  // woolly hat, baseball cap, full beard and goatee: from the front at an angle, from the side, and from three steps away
    R.shutter=0; quick=true; gEnv.hour=15; for(auto &n:life.npc) n.on=false;
    auto &n=life.npc[0]; n.on=true; n.p=hero.p+vec3{2,0,0}; n.yaw=PI; n.mode=Life::M_STAND; n.hp=1; n.rag=-1; step(20);
    for(int i=0;i<8;i++){
      Rng gen(270+i*7); do n.look=citizenLook(gen); while(n.look.fem);
      n.look.topT=2; n.look.hold=n.look.bag=0; n.look.hairT=i==1?3:8; n.look.hatT=i<2?1+i:i==3?2:0; n.look.capBack=i==1; n.look.phones=n.look.glasses=false; n.look.hat=i?vec3{.05f,.07f,.13f}:vec3{.16f,.17f,.15f}; n.look.beard=i==0?2:i==1?3:i==2?2:1; n.look.hair=i==2?vec3{.20f,.11f,.05f}:vec3{.05f,.035f,.025f};
      if(i>3){ static const int H[]={5,3,6,4}; n.look.hatT=H[i-4]; n.look.beard=0; n.look.capBack=false; if(i==4) n.look.topT=1,n.look.hat=n.look.top=vec3{.10f,.15f,.09f}; }  // hood up, bucket hat, service cap, felt hat
      n.lk=gWardrobe.put(n.look); n.home=n.p;
      const vec3 from[]={{-.80f,.02f,.38f},{-.10f,.03f,.92f},{-2.6f,.10f,.9f}};
      for(int k=0;k<3;k++){
        for(int f=0;f<10;f++){
          game.advance(1.f/60); auto &o=game.shown.npc[0]; o.id=6; o.pose=PK_NONE; o.p=n.p; o.look=n.lk; o.yaw=PI; o.talk=o.cheer=o.react=0; o.gaze=0;
          auto j=personSkel(o,n.look,game.shown); View v; v.at=j.j[J_HEAD]-vec3{0,k<2?.02f:.20f,0}; v.eye=v.at+from[k]; v.fov=k<2?.46f:.42f; viewmodel.up=0; fps.inside=false; game.draw(v,1.f/60,fb,w,h,1,false); done();
        }
        png(dir+"/hat"+std::to_string(i*3+k)+".png");
      }
    }
    return 0;
  }
  if(only=="eyes"){  // a minute of one face at ease: the eyes rest most of the time, leap in between, and blink as often as people do
    NpcS o{}; o.id=11; o.pose=PK_NONE; int still=0,blinks=0,n=0; float was=0; bool shut=false;
    for(float t=100;t<160;t+=1/60.f,n++){ auto f=expressionOf(o,t); still+=fabsf(f.glance-was)<1e-6f; was=f.glance; const bool s=f.w[Bodies::MO_BLINK]>.6f; blinks+=s&&!shut; shut=s; assert(fabsf(f.glance)<.0032f&&fabsf(f.lift)<.0006f); }
    printf("eyes: still %.0f%%, %d blinks a minute\n",100.f*still/n,blinks); assert(still>n*.8f&&blinks>=8&&blinks<=32);
    // Test the actual eye vertices in the head's rest frame, then with an individual face.
    Bodies::Aff bones[B_ALL];
    for (auto &bone : bones) bone = {{{1,0,0},{0,1,0},{0,0,1}},{}};
    Finish palette[BS_N]{};
    int samples = 0, pairs = 0;
    float miss = 0, separation = 0, parallel = 0;
    for (size_t h = 0; h < gBodies.body.size(); h++) {
      const auto &body = gBodies.body[h];
      Bodies::Part eyes;
      for (const auto &v : body.suit[0].lod[0].v) if (v.slot == BS_EYE) eyes.v.push_back(v);
      assert(!eyes.v.empty());
      const Bodies::Form form = Bodies::formOf(body, 33173u + (uint32_t)h, 1);
      Mesh plain, shaped;
      // Local forward probes undergo the exact same rotation and skinning as the two eyes.
      Bodies::Part probes;
      for (int side : {1, -1}) {
        vec3 p = body.eyePivot;
        p.x += body.eyeRadius, p.z *= side;
        probes.v.push_back({{(int16_t)(p.x * 20000), (int16_t)(p.y * 20000), (int16_t)(p.z * 20000)}, {32767, 32767}, {126, 0, 0}, 0, BS_EYE, 0, {B_HEAD}, {255}});
      }
      const auto head = Bodies::Aff{Bodies::turn({0,1,0}, .67f), {-32,1,4}};
      bones[B_HEAD] = head;
      vec3 middle = body.eyePivot;
      middle.z = 0;
      // 60 Hz lateral sweep at two fixation distances, including a blink at the midpoint.
      for (float depth : {.7f, 4.f}) {
        vec3 prev[2]{};
        for (int frame = 0; frame <= 120; frame++) {
          Bodies::Face face{};
          face.focus = 1;
          face.w[Bodies::MO_BLINK] = smooth(6, 1, (float)abs(frame - 60));
          face.target = head * (middle + vec3{1, -.04f, (frame - 60) * .002f} * depth);
          plain.clear();
          Bodies::skin(plain, probes, bones, palette, 0, &face, {}, 0, 0, nullptr, nullptr, 0, &body);
          vec3 point[2];
          for (int i = 0; i < 2; i++) {
            vec3 centre = body.eyePivot;
            if (i) centre.z = -centre.z;
            const vec3 d = plain.v[i].n;
            assert(dot(d, head.r.x) > .95f && (!frame || len(d - prev[i]) < .0022f));
            prev[i] = d;
            point[i] = head * centre + d * (depth / dot(d, head.r.x));
            miss = std::max(miss, len(point[i] - face.target));
          }
          separation = std::max(separation, len(point[0] - point[1]));
          parallel = std::max(parallel, 2 * body.eyePivot.z);
          pairs++;
        }
      }
      bones[B_HEAD] = {{{1,0,0},{0,1,0},{0,0,1}},{}};
      // Cast frontal rays through the centre of each eye. In a full blink the lids must cover it.
      for (int shut = 0; shut < 2; shut++) {
        Bodies::Face face{};
        face.w[Bodies::MO_BLINK] = (float)shut;
        Mesh headMesh;
        Bodies::skin(headMesh, body.suit[0].lod[0], bones, palette, 0, &face, {}, 0, 0, nullptr, nullptr, 0, &body);
        for (int side : {-1,1}) {
          int visible = 0;
          for (int y = -4; y <= 1; y++) for (int z = -2; z <= 2; z++) {
            const vec3 ray{0, middle.y + y * .001f, side * (body.eyePivot.z + z * .001f)};
            float front[2] = {-1,-1};
            for (size_t t = 0; t < headMesh.i.size(); t += 3) {
              const auto &v = headMesh.v[headMesh.i[t]];
              if (v.m[2] != BS_EYE && v.m[2] != BS_SKIN) continue;
              if (fabsf(v.p.y - ray.y) > .025f || fabsf(v.p.z - ray.z) > .025f) continue;
              const vec3 a = v.p - ray, e = headMesh.v[headMesh.i[t+1]].p - v.p, f = headMesh.v[headMesh.i[t+2]].p - v.p;
              const float d = e.y*f.z - e.z*f.y;
              if (fabsf(d) < 1e-12f) continue;
              const float u = (a.z*f.y - a.y*f.z) / d, w = (a.y*e.z - a.z*e.y) / d;
              float &x = front[v.m[2] == BS_EYE];
              if (u >= 0 && w >= 0 && u+w <= 1) x = std::max(x, a.x+e.x*u+f.x*w);
            }
            assert(front[1] > 0);
            visible += front[1] > front[0];
          }
          assert(shut ? visible == 0 : visible > 0);
        }
      }
      for (int k = -10; k <= 10; k++) for (float lift : {-.0005f, 0.f, .0005f}) {
        Bodies::Face face{};
        face.glance = k * .00030f, face.lift = lift;
        const vec3 gaze = norm({body.eyeRadius, lift, face.glance});
        plain.clear(), shaped.clear();
        Bodies::skin(plain, eyes, bones, palette, 0, &face, {}, 0, 0, nullptr, nullptr, 0, &body);
        Bodies::skin(shaped, eyes, bones, palette, 0, &face, {}, 0, 0, nullptr, &form, 0, &body);
        for (size_t j = 0; j < eyes.v.size(); j++, samples++) {
          const auto &v = eyes.v[j];
          vec3 pivot = body.eyePivot;
          if (v.p[2] < 0) pivot.z = -pivot.z;
          const vec3 p = Bodies::rest(v) - pivot, d = plain.v[j].p - pivot;
          const vec3 normal = norm(vec3{(float)v.n[0], (float)v.n[1], (float)v.n[2]});
          assert(fabsf(len(p) - len(d)) < 2e-6f && fabsf(p.x - dot(d, gaze)) < 2e-6f);
          assert(fabsf(normal.x - dot(plain.v[j].n, gaze)) < 2e-5f);
          assert(len(Bodies::shaped(form, plain.v[j].p) - shaped.v[j].p) < 2e-6f);
        }
      }
    }
    printf("eyes: %d vertex checks across %zu heads\n",samples,gBodies.body.size());
    assert(samples > 0);
    printf("eyes: %d pairs, maximum separation %.4f mm (parallel %.2f mm), target miss %.4f mm\n", pairs, 1000*separation, 1000*parallel, 1000*miss);
    assert(miss < .001f && separation < .001f);
    Skel sk{};
    sk.j[J_HAR] = {.34f,1.3f,.03f}; sk.j[J_HAL] = {.34f,1.3f,-.03f};
    o.phone=1;
    for (int hold : {HD_TEXT, HD_MAP, HD_PAPER, HD_CALL}) {
      o.hold=hold;
      auto read=expressionOf(o,99.f,&sk);
      assert(read.focus == (hold==HD_CALL ? 0.f : 1.f));
      assert(expressionOf(o,99.f).focus==0.f);
    }
    return 0;
  }
  if(only=="reading"){
    R.shutter=0; quick=true;
    for(auto &n:life.npc) n.on=false;
    auto &n=life.npc[0]; n.on=true; n.p=hero.p+vec3{2,0,0}; n.yaw=PI; n.mode=Life::M_STAND; n.hp=1; n.rag=-1;
    n.look=player.look; n.lk=gWardrobe.put(n.look); n.home=n.p;
    gEnv.hour=16; step(20);
    for (int i=0;i<6;i++) {
      for (int frame=0;frame<12;frame++) {
        game.advance(1.f/60);
        auto &o=game.shown.npc[0]; o.id=6; o.pose=PK_NONE; o.p=n.p; o.look=n.lk; o.yaw=PI; o.talk=o.cheer=o.react=o.gaze=0;
        o.hold=i<3?HD_TEXT:i==3?HD_PAPER:HD_MAP; o.phone=1; o.kit=i==2?KT_LEFT:0;
        game.shown.t=102.2f;
        if(i==5) for(int j=0;j<600;j++) {
          float t=100+j/60.f;
          if(expressionOf(o,t).w[Bodies::MO_BLINK]>.995f) {game.shown.t=t;break;}
        }
        auto k=personSkel(o,n.look,game.shown);
        View v; v.at=k.j[J_HEAD]+vec3{0,i==0?-.14f:-.045f,0}; v.eye=v.at+vec3{-.72f,-.26f,i==0?.47f:.03f};
        v.fov=i==0?.64f:.25f; v.focus=.68f; v.dof=.25f;
        if(i>=3) {
          // Put the lens in front of the reader but behind the page.
          v.at=k.j[J_HEAD]+vec3{-.073f,-.020f,0}; v.eye=v.at+vec3{-.19f,-.075f,.025f};
          v.fov=.69f; v.focus=.19f; v.dof=.08f;
        }
        viewmodel.up=0; fps.inside=false; game.draw(v,1.f/60,fb,w,h,1,false); done();
      }
      png(dir+"/reading"+std::to_string(i)+".png");
    }
    return 0;
  }
  if(only=="builds"){  // eight people from head to foot, side by side in one light: is every one built differently?
    R.shutter=0; quick=true; gEnv.hour=15; for(auto &n:life.npc) n.on=false; step(10);
    Rng gen(77); float lo=9,hi=-9;
    for(int i=0;i<8;i++){
      auto &n=life.npc[i]; n.on=true; n.p=hero.p+vec3{3.2f,0,(i-3.5f)*.95f}; n.yaw=PI; n.mode=Life::M_STAND; n.hp=1; n.rag=-1; n.look=citizenLook(gen); n.lk=gWardrobe.put(n.look); n.home=n.p;
      lo=std::min(lo,n.look.bulk), hi=std::max(hi,n.look.bulk);
    }
    for(int side=0;side<2;side++){
      for(int f=0;f<12;f++){
        game.advance(1.f/60);
        for(int i=0;i<8;i++){ auto &n=life.npc[i]; auto &o=game.shown.npc[i]; o.id=6+i*9; o.pose=PK_NONE; o.p=n.p; o.look=n.lk; o.yaw=side?PI*.5f:PI; o.talk=o.cheer=o.react=0; }
        View v; v.at=hero.p+vec3{3.2f,.90f,0}; v.eye=v.at+vec3{-6.4f,.25f,0}; v.fov=.62f;
        viewmodel.up=0; fps.inside=false; game.draw(v,1.f/60,fb,w,h,1,false); done();
      }
      png(dir+"/builds"+std::to_string(side)+".png");
    }
    assert(hi-lo>.1f);  // the thin and the stout are both about
    return 0;
  }
  if(only=="faces"){  // six faces by day (0-5) and under the street lamps (6-11), looked at until the picture has settled
    R.shutter=0; quick=true;
    for(auto &n:life.npc) n.on=false;
    auto &n=life.npc[0]; n.on=true; n.p=hero.p+vec3{2,0,0}; n.yaw=PI; n.mode=Life::M_STAND; n.hp=1; n.rag=-1;
    for(int night=0;night<2;night++){
      gEnv.hour=night?22.5f:15; step(20);
      Rng gen(270);
      for(int i=0;i<6;i++){
        n.look=citizenLook(gen); if(getenv("BEARD")&&!n.look.fem) n.look.beard=1+i%2; n.lk=gWardrobe.put(n.look); n.home=n.p;
        for(int f=0;f<10;f++){
          game.advance(1.f/60);
          auto &o=game.shown.npc[0]; o.id=6; o.pose=PK_NONE; o.p=n.p; o.look=n.lk; o.yaw=PI; o.talk=o.cheer=o.react=0; o.gaze=.06f;
          auto k=personSkel(o,n.look,game.shown);
          View v; v.at=k.j[J_HEAD]-vec3{0,.052f,0}; v.eye=v.at+vec3{-.8f,.014f,.16f}; v.fov=.51f; v.focus=.76f; v.dof=.35f;
          viewmodel.up=0; fps.inside=false; game.draw(v,1.f/60,fb,w,h,1,false); done();
        }
        png(dir+"/face"+std::to_string(night*6+i)+".png");
      }
    }
    return 0;
  }
  if (only == "hero") {  // the one he plays: face, front, back, side, and a step on the way, by day and under the street lamps
    R.shutter = 0, quick = true;
    for (auto &n : life.npc) n.on = false;
    auto &n = life.npc[0];
    n.on = true, n.p = hero.p + vec3{2, 0, 0}, n.yaw = PI, n.mode = Life::M_STAND, n.hp = 1, n.rag = -1, n.look = player.look, n.lk = gWardrobe.put(n.look), n.home = n.p;
    const struct { vec3 at, eye; float fov; } see[] = {{{0, 1.60f, 0}, {-.85f, 1.62f, .22f}, .50f}, {{0, .95f, 0}, {-2.5f, 1.35f, .9f}, .78f}, {{0, 1.15f, 0}, {1.9f, 1.6f, .5f}, .80f}, {{0, 1.25f, 0}, {-.5f, 1.45f, 1.6f}, .62f}};
    for (int night = 0; night < 2; night++) {
      gEnv.hour = night ? 22.5f : 15, step(20);
      for (int i = 0; i < 4; i++) {
        for (int f = 0; f < 24; f++) {
          game.advance(1.f / 60);
          auto &o = game.shown.npc[0];
          o.id = 6, o.pose = PK_NONE, o.p = n.p, o.look = n.lk, o.yaw = PI, o.talk = o.cheer = o.react = 0, o.gaze = .06f;
          View v;
          v.at = n.p + see[i].at, v.eye = n.p + see[i].eye, v.fov = see[i].fov, v.focus = len(v.at - v.eye), v.dof = .3f;
          viewmodel.up = 0, fps.inside = false, game.draw(v, 1.f / 60, fb, w, h, 1, false), done();
        }
        png(dir + "/hero" + std::to_string(night * 4 + i) + ".png");
      }
    }
    return 0;
  }
  if (only == "portrait") {  // his face as the test stand's fourth camera sees it (human_v2/stand.mm), from both sides and straight on, by day
    R.shutter = 0, quick = true, gEnv.hour = 15;
    for (auto &n : life.npc) n.on = false;
    auto &n = life.npc[0];
    n.on = true, n.p = hero.p + vec3{2, 0, 0}, n.yaw = PI, n.mode = Life::M_STAND, n.hp = 1, n.rag = -1, n.home = n.p, n.look = player.look, n.lk = gWardrobe.put(n.look), step(20);
    const vec3 eye[] = {{-1.20f, 1.66f, .44f}, {-1.20f, 1.66f, -.44f}, {-1.27f, 1.63f, 0}, {-1.20f, 1.66f, .44f}, {-1.20f, 1.66f, -.44f}, {-.12f, 1.68f, 1.25f}, {1.20f, 1.68f, .35f}, {.85f, 1.72f, -.90f}};  // 3, 4: what lies round the eyes; 5 to 7: his hair from the side, from behind, from behind at an angle
    for (int i = 0; i < 8; i++) {
      for (int f = 0; f < 40; f++) {
        game.advance(1.f / 60);
        auto &o = game.shown.npc[0];
        o.id = 6, o.pose = PK_NONE, o.p = n.p, o.look = n.lk, o.yaw = PI, o.talk = o.cheer = o.react = 0, o.gaze = .06f;
        View v;
        v.at = n.p + (i < 3 ? vec3{-.06f, 1.63f, 0} : i < 5 ? vec3{-.13f, 1.603f, 0} : vec3{-.01f, 1.62f, 0}), v.eye = n.p + eye[i], v.fov = i < 3 || i > 4 ? .28f : .075f, v.focus = len(v.at - v.eye), v.dof = 0;
        viewmodel.up = 0, fps.inside = false, game.draw(v, 1.f / 60, fb, w, h, 1, false), done();
      }
      if (getenv("TIMES")) {
        View v;
        v.at = n.p + vec3{-.06f, 1.6f, 0}, v.eye = n.p + vec3{-1.2f, 1.66f, .44f}, v.fov = 1.0f, v.focus = 1.2f, v.dof = 0;
        glFinish();
        const auto t0 = std::chrono::steady_clock::now();
        for (int f = 0; f < 200; f++) game.draw(v, 1.f / 60, fb, w, h, 1, false), glFinish();
        printf("near %dx%d: %.2f ms a picture\n", w, h, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count() / 200);
        return 0;
      }
      png(dir + "/portrait" + std::to_string(i) + ".png");
    }
    return 0;
  }
  if (only == "frau_pier") {
    quick=true, R.shutter=0, gEnv.hour=15, gEnv.rain=0;
    const vec3 pos{-471.5f,CURB,-288.f};
    W.stream(pos,{0,0,1},true);
    player.toFoot(pos, PI*.5f);
    mcam.yaw=PI*.5f;
    step(32);
    int slot=-1;
    auto countVisitors=[&] {
      int number=0;
      for (int i=0;i<NPC_N;++i) {
        const auto &n=life.npc[i];
        if(n.on && n.look.fem && n.look.suit==Bodies::SU_PIER) slot=i,++number;
      }
      return number;
    };
    if(countVisitors()!=1) {
      fprintf(stderr,"FAIL visitor at %.2f %.2f %.2f, pool %.1f, block %d, time %.1f, rain %.2f\n",hero.p.x,hero.p.y,hero.p.z,life.rIn,(int)gBlock.load(),gEnv.hour,gEnv.rain);
      return 10;
    }
    const auto &n=life.npc[slot];
    const auto id=n.id;
    const vec3 start=n.p;
    for(int i=0;i<3;i++){
      step(i?32:2);
      if(countVisitors()!=1 || n.id!=id || !n.on) return 11;
      for (int f=0;f<7;++f) {
        game.advance(1.f/60);
        const auto &o=game.shown.npc[slot];
        if(o.id!=id) return 12;
        View v;
        v.at=o.p+vec3{0,.846f,0};
        const vec3 front=yawDir(o.yaw), right{-front.z,0,front.x};
        v.eye=v.at+(i==0?front:i==1?right:norm(right-front))*3.1f+vec3{0,.12f,0};
        v.fov=.65f, v.dof=0;
        viewmodel.up=0, fps.inside=false;
        game.draw(v,1.f/60,fb,w,h,1,false);
        done();
      }
      png(dir+"/"+only+std::to_string(i)+".png");
    }
    fprintf(stderr,"Pier walker travel %.3f m at %.2f %.2f %.2f\n",len(n.p-start),start.x,start.y,start.z);
    return len(n.p-start)>.18f ? 0 : 13;
  }
  if (only == "frau" || only == "frau_probe" || only == "frau_stand" || only == "frau_hand" || only=="frau_mood" || only=="frau_pose" || only=="frau_hair") {
    const bool probe = only == "frau_probe", portrait = only == "frau", hand = only == "frau_hand";
    if (gBodies.beachParts.empty() || gBodies.beachFar.empty() || gBodies.beachLocks.empty()) return 6;
    R.shutter = 0, quick = true, gEnv.hour = 15;
    for (auto &q : life.npc) q.on = false;
    auto &n = life.npc[0];
    n.on = true, n.p = hero.p + vec3{4.3f, 0, 1.65f}, n.yaw = PI, n.mode = Life::M_STAND, n.hp = 1, n.rag = -1;
    n.home = n.p, n.look = beachLook(), n.lk = gWardrobe.put(n.look);
    step(20);
    const bool pose=only=="frau_pose", moods=only=="frau_mood", timing=only=="frau_hair";
    if(timing){
      // Alternate the same frame and camera with and without the hair groups.
      std::vector<Bodies::Part> hair,active,fine;
      fine.swap(gBodies.beachLocks);
      for(auto &q:gBodies.beachParts){
        const auto layer=q.v.front().layer;
        (layer>=209 && layer<=213 ? hair:active).push_back(std::move(q));
      }
      if(hair.empty() || active.empty()) return 14;
      gBodies.beachParts.swap(active);
      auto &parts=gBodies.beachParts;
      const auto count=parts.size();
      auto &o=game.shown.npc[0];
      o=NpcS{},o.id=6,o.look=n.lk,o.p=n.p,o.yaw=PI;
      View camera;
      camera.at=personSkel(o,n.look,game.shown).j[J_HEAD],camera.eye=camera.at+vec3{-1.15f,0,-.55f},camera.fov=.43f,camera.dof=0;
      viewmodel.up=0, fps.inside=false;
      std::vector<double> times[2];
      for(int pass=0;pass<14;++pass){
        bool on=(pass%4==0 || pass%4==3);
        if(on && parts.size()==count) {
          fine.swap(gBodies.beachLocks);
          for(auto &q:hair) parts.push_back(std::move(q));
        }
        if(!on && parts.size()>count){
          fine.swap(gBodies.beachLocks);
          for(size_t h=0;h<hair.size();h++) hair[h]=std::move(parts[count+h]);
          parts.resize(count);
        }
        for (int f=0;f<10;f++){
          double start=ms();
          game.draw(camera,1.f/60,fb,w,h,1,false);
          done(); glFinish();
          if(pass>=2 && f>=2) times[on].push_back(ms()-start);
        }
      }
      for(int i=0;i<2;++i){
        auto &t=times[i]; std::sort(t.begin(),t.end());
        fprintf(stderr,"Hair=%d frame count %zu median %.3f p90 %.3f ms\n",i,t.size(),t[t.size()/2],t[t.size()*9/10]);
      }
      png(dir+"/"+only+"0.png");
      return 0;
    }
    const int torso[] = {0, 40, 90, 139, 180, 270};
    const int angles[] = {0, 39, 90, 120, 180, 232, 270, 321};
    for (int i = 0; i < (portrait ? 8 : hand ? 2 : probe ? 5 : 6); ++i) {
      const bool close = portrait || moods || (probe && i > 2);
      const int degrees = moods ? 0 : pose ? (i==0 ? 0 : i==1 ? 45 : i==2 ? 80 : i==3 ? 36 : i==4 ? 25 : 90) : hand ? (i ? 90 : 30) : portrait ? angles[i] : probe ? (i==0 ? 0 : i==1 ? 270 : i==2 ? 139 : i==3 ? 0 : 39) : torso[i];
      const float a = degrees * PI / 180.f;
      for (int f = 0; f < (probe ? 6 : 12); ++f) {
        game.advance(1.f / 60);
        auto &o = game.shown.npc[0];
        o=NpcS{};
        o.id=6, o.pose=PK_NONE, o.p=n.p, o.look=n.lk, o.yaw=PI, o.talk=o.cheer=o.react=0, o.gaze=0;
        if (pose) {
          const int modes[]={PK_NONE,PK_NONE,PK_SIT,PK_COWER,PK_HANDSUP,PK_FALLEN};
          o.pose=modes[i],o.a=i==2?1.f:i==3?.94f:.5f,o.speed=i==1?1.32f:0,o.phase=i==1?.3f:0;
        }
        if (moods) {
          if (i==1) {
            float best=-1,t=0;
            for (int j=0;j<12000 && best < .999f;j++){
              auto blink=expressionOf(o,j*.01f).w[Bodies::MO_BLINK];
              if (blink>best) best=blink,t=j*.01f;
            }
            if(f==0) fprintf(stderr,"Blink %.4f time %.2f\n",best,t);
            if (best<.95f) return 15;
            game.shown.t=t;
          } else if (i==2) {
            o.talk=1;
            float best=-1;
            for (int j=0;j<180;j++){
              auto face=expressionOf(o,j*.01f);
              if(face.w[Bodies::MO_TALK]>best && face.w[Bodies::MO_BLINK]<.01f)
                best=face.w[Bodies::MO_TALK],game.shown.t=j*.01f;
            }
          }
          else if (i==3) o.react=1;
          else if (i==4) gEnv.hour=20.5;
          else if (i==5) gEnv.hour=23;
        }
        const bool studio=getenv("GRIDLOCK_PIER_STUDIO") && (only=="frau_stand" || portrait);
        if(studio) o.p.y+=300.f;
        const auto k=personSkel(o,n.look,game.shown);
        if ((probe && f==5 && i<=2) || (pose && f==11)) {
          // Reproducible CPU visibility check of the actual deformed clothing.
          Bodies::Aff map[B_ALL];
          gBodies.pose(gBodies.beach,k,n.look,map);
          const auto name=dir+"/pose"+std::to_string(i)+".bin";
          auto file=fopen(name.c_str(),"wb");
          if(!file) return 16;
          const bool saved=fwrite(map,sizeof(map),1,file)==1;
          if(fclose(file) || !saved) return 17;
          if (pose) {
            // Targets and final placements belong to the same animation tick.
            const auto path=dir+"/joints"+std::to_string(i)+".bin";
            file=fopen(path.c_str(),"wb");
            if(!file) return 16;
            const bool ok=fwrite(k.j,sizeof(vec3),J_N,file)==J_N;
            if(fclose(file) || !ok) return 17;
          }
        }
        View v;
        const vec3 axis=close ? norm(flat(k.j[J_LOOK]-k.j[J_HEAD])) : vec3{-1,0,0};
        v.at = hand ? k.j[J_HAR]+vec3{0,-.045f,0} : close ? k.j[J_HEAD]+axis*.036f+vec3{0,-.010f,0} : n.p+vec3{0,.847f,0};
        if(pose && i==4) v.at.y+=.23f;
        if(pose && i==5) v.at=n.p+vec3{0,.23f,0};
        const float distance = pose?3.7f:hand ? .70f : close ? 1.24f : 3.04f;
        v.eye = v.at + (axis*cosf(a)+vec3{-axis.z,0,axis.x}*sinf(a))*distance + vec3{0,.012f,0};
        if(pose && i==5) v.eye.y+=2.6f;
        v.fov = 2*atanf((pose ? 1.14f : hand ? .156f : close ? .194f : .958f)/distance), v.dof=0;
        if (pose && f==11) {
          const auto path=dir+"/camera"+std::to_string(i)+".bin";
          auto file=fopen(path.c_str(),"wb");
          if(!file) return 16;
          const float camera[]={v.eye.x,v.eye.y,v.eye.z,v.at.x,v.at.y,v.at.z,v.fov};
          const bool ok=fwrite(camera,sizeof camera,1,file)==1;
          if(fclose(file) || !ok) return 17;
        }
        // Original Bloodshot lens in either the street or the isolated test rig.
        if ((getenv("GRIDLOCK_STUDIO_LENS") || studio) && (only=="frau_stand" || portrait)) {
          const auto &l=pierLenses[portrait?i:8+i];
          const auto world=[&](vec3 p){return o.p+vec3{-p.z-.01258f,p.y,p.x};};
          v.at=world(l.at);
          v.eye=world(l.eye);
          v.fov=2*atanf(l.span*(portrait?1.f:2160.f/2030.f)/l.distance);
          if(studio) R.pierLens=&l;
        }
        viewmodel.up=0, fps.inside=false;
        game.draw(v,1.f/60,fb,w,h,1,false);
        done();
      }
      png(dir+"/"+only+std::to_string(i)+".png");
    }
    return 0;
  }
  if (only == "studio") {  // his head in the reference's own studio: same cameras, same lamp, even grey light, high above the town
    R.shutter = 0, quick = true, gEnv.hour = 13, gEnv.rain = gEnv.fog = gEnv.wet = 0;
    for (auto &n : life.npc) n.on = false;
    auto &n = life.npc[0];
    n.on = true, n.p = hero.p + vec3{2, 0, 0}, n.yaw = 0, n.mode = Life::M_STAND, n.hp = 1, n.rag = -1, n.home = n.p, n.look = player.look;
    n.look.suit = Bodies::SU_BARE, n.look.topT = 0, n.look.wear = 0, n.look.hatT = n.look.bag = n.look.hold = 0, n.look.pants = {.05f, .06f, .08f}, n.lk = gWardrobe.put(n.look), step(20);
    float key = 2.2f, fill = .42f, dx = .02f, dy = -.045f, turn = 0;
    if (const char *s = getenv("STUDIO")) sscanf(s, "%f,%f,%f,%f,%f", &key, &fill, &dx, &dy, &turn);
    for (int i = 0; i < 8; i++) {
      if (argc > 4 && !strchr(argv[4], '0' + i)) continue;
      R.studio.on = true, R.studio.sun = kStudio[i].sun, R.studio.col = vec3{1, .965f, .91f} * key, R.studio.fill = vec3{.86f, 1, 1.03f} * fill;
      const vec3 at = n.p + vec3{dx, 300 + dy, 0};
      for (int f = 0; f < 60; f++) {
        game.advance(1.f / 60);
        auto &o = game.shown.npc[0];
        o.id = 6, o.pose = PK_NONE, o.p = n.p + vec3{0, 300, 0}, o.look = n.lk, o.yaw = turn, o.talk = o.cheer = o.react = 0, o.gaze = 0;
        View v;
        v.at = at + kStudio[i].at, v.eye = at + kStudio[i].eye, v.fov = kStudioFov, v.focus = len(v.at - v.eye), v.dof = 0;
        viewmodel.up = 0, fps.inside = false, game.draw(v, 1.f / 60, fb, w, h, 1, false), done();
      }
      png(dir + "/studio" + std::to_string(i) + ".png");
    }
    return 0;
  }
  if (only == "stand") {  // his body from the five cameras of the test stand (human_v2/stand.mm) with the sun where it stands there: front, side, behind at an angle, chest, hand
    R.shutter = 0, quick = true, gEnv.hour = 15, gEnv.season = 0;  // only in summer does it stand as high as there
    for (auto &n : life.npc) n.on = false;
    auto &n = life.npc[0];
    n.on = true, n.p = hero.p + vec3{2, 0, 0}, n.mode = Life::M_STAND, n.hp = 1, n.rag = -1, n.home = n.p, n.look = player.look;
    n.look.suit = Bodies::SU_BARE, n.look.topT = 0, n.look.wear = 0, n.look.hatT = n.look.bag = n.look.hold = 0, n.look.pants = {.05f, .06f, .08f}, n.lk = gWardrobe.put(n.look), step(20);
    {
      View v;
      v.at = n.p, v.eye = n.p + vec3{3, 1, 0}, game.draw(v, 1.f / 60, fb, w, h, 1, false), done();  // so that R.sun is today's
    }
    const float yaw = atan2f(R.sun.z, R.sun.x) - atan2f(-.55f, .42f);
    auto at = [&](float x, float y, float z) { return n.p + vec3{cosf(yaw) * z + sinf(yaw) * x, y, sinf(yaw) * z - cosf(yaw) * x} * 1.053f; };  // the stand: x to his left, z ahead
    const struct { vec3 eye, at; float high; } see[] = {{{0, .95f, 5}, {0, .845f, 0}, 1.86f}, {{5, .95f, .03f}, {0, .845f, .03f}, 1.86f}, {{3.2f, 1.15f, -3.8f}, {0, .845f, 0}, 1.86f}, {{.5f, 1.35f, 1.9f}, {0, 1.24f, .05f}, .62f}, {{1.30f, .86f, .40f}, {.29f, .73f, .07f}, .30f}, {{-.9f, 1.25f, -1.7f}, {0, 1.25f, 0}, .62f}};
    printf("sun %.2f %.2f %.2f\n", R.sun.x, R.sun.y, R.sun.z);
    for (int i = 0; i < 6; i++) {
      for (int f = 0; f < 40; f++) {
        game.advance(1.f / 60);
        auto &o = game.shown.npc[0];
        o.id = 6, o.pose = PK_NONE, o.p = n.p, o.look = n.lk, o.yaw = yaw, o.talk = o.cheer = o.react = 0, o.gaze = 0;
        View v;
        v.at = at(see[i].at.x, see[i].at.y, see[i].at.z), v.eye = at(see[i].eye.x, see[i].eye.y, see[i].eye.z), v.fov = 2 * atanf(see[i].high * .53f / len(v.at - v.eye)), v.focus = len(v.at - v.eye), v.dof = 0;
        viewmodel.up = 0, fps.inside = false, game.draw(v, 1.f / 60, fb, w, h, 1, false), done();
      }
      png(dir + "/stand" + std::to_string(i) + ".png");
    }
    return 0;
  }
  const auto cast = [&] {  // GRIDLOCK_HERO: the one he plays in the place of the first passers-by; "bare" in shorts, to see the joints, else dressed
    const char *as = getenv("GRIDLOCK_HERO");
    if (!as) return;
    player.look.suit = strcmp(as, "bare") ? -1 : Bodies::SU_BARE, player.look.topT = 0, player.look.wear = 0, player.look.hatT = player.look.bag = player.look.hold = 0;
    for (int i = 0; i < 3; i++) life.npc[i].look = player.look, life.npc[i].lk = gWardrobe.put(player.look);
  };
  cast();
  if (only == "koerper") {  // his body in sports shorts, by day: whole from the front, behind and the side, then chest, back, hand, leg and foot
    R.shutter = 0, quick = true, gEnv.hour = 15;
    for (auto &n : life.npc) n.on = false;
    auto &n = life.npc[0];
    n.on = true, n.p = hero.p + vec3{2, 0, 0}, n.yaw = PI, n.mode = Life::M_STAND, n.hp = 1, n.rag = -1, n.home = n.p, n.look = player.look;
    n.look.suit = Bodies::SU_BARE, n.look.topT = 0, n.look.wear = 0, n.look.hatT = n.look.bag = n.look.hold = 0, n.look.pants = {.05f, .06f, .08f}, n.lk = gWardrobe.put(n.look);
    printf("body %d\n", gBodies.pick(n.look, Bodies::hash(n.look))), step(20);
    const struct { vec3 at, eye; float fov; } see[] = {{{0, .95f, 0}, {-2.6f, 1.25f, .9f}, .72f}, {{0, .95f, 0}, {2.5f, 1.3f, .8f}, .72f}, {{0, .95f, 0}, {-.7f, 1.2f, 2.6f}, .72f}, {{0, 1.33f, 0}, {-1.1f, 1.4f, .35f}, .55f}, {{0, 1.30f, 0}, {1.1f, 1.45f, .4f}, .55f},
                                                       {{0, .84f, .28f}, {-.45f, .95f, .62f}, .50f}, {{0, .45f, 0}, {-1.2f, .7f, .5f}, .60f}, {{-.08f, .06f, 0}, {-.6f, .4f, .35f}, .55f}};
    for (int i = 0; i < 8; i++) {
      for (int f = 0; f < 24; f++) {
        game.advance(1.f / 60);
        auto &o = game.shown.npc[0];
        o.id = 6, o.pose = PK_NONE, o.p = n.p, o.look = n.lk, o.yaw = PI, o.talk = o.cheer = o.react = 0, o.gaze = .06f;
        View v;
        v.at = n.p + see[i].at, v.eye = n.p + see[i].eye, v.fov = see[i].fov, v.focus = len(v.at - v.eye), v.dof = .3f;
        viewmodel.up = 0, fps.inside = false, game.draw(v, 1.f / 60, fb, w, h, 1, false), done();
      }
      png(dir + "/koerper" + std::to_string(i) + ".png");
    }
    return 0;
  }
  if (only == "heroes") {  // who he might be
    R.shutter = 0, quick = true;
    for (auto &n : life.npc) n.on = false;
    auto &n = life.npc[0];
    n.on = true, n.p = hero.p + vec3{2, 0, 0}, n.yaw = PI, n.mode = Life::M_STAND, n.hp = 1, n.rag = -1, n.home = n.p;
    gEnv.hour = 15, step(20);
    const struct { int body, suit, cut, beard; unsigned top, top2, pants; float bulk; } who[] = {
        {0, Bodies::SU_TEE, Bodies::HA_SHORT1, 3, 0x2e2f31, 0x2a2a2c, 0x46536a, 1.16f}, {0, Bodies::SU_WHITE, Bodies::HA_SHORT2, 2, 0x4a5142, 0x8a8478, 0x3a3d42, 1.20f},
        {0, Bodies::SU_LONG, Bodies::HA_SHORT4, 3, 0x5a5650, 0x3a3a3a, 0x46536a, 1.14f},   {0, Bodies::SU_DENIM, Bodies::HA_SHORT1, 2, 0x4c5a55, 0x9a948a, 0x34373c, 1.14f},
        {1, Bodies::SU_TEE, Bodies::HA_SHORT2, 2, 0x2e2f31, 0x2a2a2c, 0x46536a, 1.0f},     {0, Bodies::SU_JACKET, Bodies::HA_SHORT1, 1, 0x3a352e, 0x8a8478, 0x46536a, 1.12f}};
    for (int i = 0; i < 6; i++) {
      Look l = player.look;
      l.body = who[i].body, l.suit = who[i].suit, l.cut = who[i].cut, l.beard = who[i].beard, l.top = rgb(who[i].top), l.top2 = rgb(who[i].top2), l.pants = rgb(who[i].pants), l.bulk = who[i].bulk;
      l.hatT = 0, l.hair = rgb(0x2a1e16), l.skin = rgb(0xc89a78);
      n.look = l, n.lk = gWardrobe.put(l);
      for (int c = 0; c < 2; c++) {
        for (int f = 0; f < 14; f++) {
          game.advance(1.f / 60);
          auto &o = game.shown.npc[0];
          o.id = 6, o.pose = PK_NONE, o.p = n.p, o.look = n.lk, o.yaw = PI, o.talk = o.cheer = o.react = 0, o.gaze = .06f;
          View v;
          v.at = n.p + vec3{0, c ? 1.62f : 1.0f, 0}, v.eye = n.p + (c ? vec3{-.75f, 1.64f, .30f} : vec3{-2.4f, 1.4f, .8f}), v.fov = c ? .46f : .84f, v.focus = len(v.at - v.eye), v.dof = .3f;
          viewmodel.up = 0, fps.inside = false, game.draw(v, 1.f / 60, fb, w, h, 1, false), done();
        }
        png(dir + "/who" + std::to_string(i) + (c ? "f" : "b") + ".png");
      }
    }
    return 0;
  }
  if (only == "scene") {  // close by: three who fear for their lives, then one who was shot, by day and by night in the rain
    shot("scene", 3.5f, .34f, 15, 8, .29f);
    const vec3 c = hero.p + vec3{6, 0, 0};
    auto look = [&](vec3 at, vec3 from, const char *name) {
      for (int f = 0; f < 8; f++) {
        game.advance(1.f / 60);
        View v;
        v.at = at, v.eye = at + from, v.fov = .95f;
        viewmodel.up = 0, fps.inside = false;
        game.draw(v, 1.f / 60, fb, w, h, 1, false), done();
      }
      png(dir + "/" + name + ".png");
    };
    Rng gen(41);
    for (int i = 1; i < NPC_N; i++) life.npc[i].on = false;
    for (int i = 0; i < 4; i++) {
      auto &n = life.npc[i];
      n = Life::Npc(), n.on = true, n.id = 300 + i, n.hp = 1, n.rag = -1, n.link = life.net.find(c, 60);
      n.look = citizenLook(gen);
      if (i == 3) n.look.hatT = 2;
      n.lk = gWardrobe.put(n.look), n.p = i < 3 ? c + vec3{0, 0, (i - 1) * 1.15f} : c + vec3{5, 0, .3f}, n.yaw = i < 3 ? PI + (i - 1) * .5f : PI;
      n.mode = i < 3 ? Life::M_COWER : Life::M_STAND, n.a = 1, n.t = 30;
    }
    look(c + vec3{0, .55f, 0}, {-3.0f, .95f, .4f}, "cower");
    look(c + vec3{0, .55f, 0}, {-.6f, .7f, 3.3f}, "cower-side");
    auto &n = life.npc[3];
    player.bullet(n.p + vec3{-1.2f, 1.25f, .06f}, {1, 0, 0}, 3, 2, DR_PLAYER, -1);
    quick = true, step(420), quick = false;
    const vec3 b = n.rag >= 0 ? life.rag[n.rag].p[J_PELVIS] : n.p;
    look(b, {-1.9f, 1.35f, 1.2f}, "dead");
    vec3 hat{0, -99, 0};
    for (auto &q : debris.b)
      if (q.on && q.mesh >= DEB_HAT && q.mesh < DEB_HAT + HATS) hat = q.c;
    if (hat.y < -50 || n.look.hatT) return fprintf(stderr, "FAIL the cap stays on\n"), 3;
    look(hat, {-.7f, .6f, .5f}, "cap");
    gEnv.hour = 22, gEnv.rain = gEnv.wet = 1;
    look(b, {-1.9f, 1.35f, 1.2f}, "dead-night");
    return 0;
  }
  if (only == "wear") {  // headphones, briefcase and a coffee, close by
    R.shutter = 0, quick = true;
    for (auto &q : life.npc) q.on = false;
    auto &q = life.npc[0];
    q.on = true, q.p = hero.p + vec3{2, 0, 0}, q.yaw = PI, q.mode = Life::M_STAND, q.hp = 1, q.rag = -1;
    gEnv.hour = 15, step(20);
    Rng gen(270);
    q.look = citizenLook(gen), q.look.phones = true, q.look.glasses = false, q.look.hatT = 0, q.look.hold = 2, q.look.bag = 3, q.lk = gWardrobe.put(q.look), q.home = q.p;
    for (int k = 0; k < 4; k++) {
      for (int f = 0; f < 10; f++) {
        game.advance(1.f / 60);
        auto &o = game.shown.npc[0];
        o.id = 6, o.pose = PK_NONE, o.p = q.p, o.look = q.lk, o.yaw = PI, o.talk = o.cheer = o.react = 0;
        const auto sk = personSkel(o, q.look, game.shown);
        const float a = PI + k * .8f - .5f;
        View v; v.at = k == 3 ? (sk.j[J_HAL] + sk.j[J_HAR]) * .5f : sk.j[J_HEAD], v.eye = v.at + vec3{cosf(k == 3 ? PI : a), .1f, sinf(k == 3 ? PI : a)} * (k == 3 ? 1.5f : .8f), v.fov = .6f;
        viewmodel.up = 0, fps.inside = false, game.draw(v, 1.f / 60, fb, w, h, 1, false), done();
      }
      png(dir + "/wear" + std::to_string(k) + ".png");
    }
    return 0;
  }
  if (only == "crawl" || only == "gut") {  // shot in the leg or the belly: moments on the ground
    const bool gut = only == "gut";
    shot(only.c_str(), 3.5f, .34f, 15, 8, .29f);
    cast();
    for (int i = 1; i < NPC_N; i++) life.npc[i].on = false;
    auto &n = life.npc[0];
    n.p = hero.p + vec3{gut ? 3.0f : 3.8f, 0, gut ? -.6f : 0}, n.yaw = gut ? PI * 1.5f : 0, n.hp = 1, n.v = {};
    for (int k = 0; k < 8 && n.rag < 0; k++) n.hp = 1, player.bullet(n.p + (gut ? vec3{.03f, 1.06f, -.8f} : vec3{-.8f, .35f, .09f}), gut ? vec3{0, 0, 1} : vec3{1, 0, 0}, 2, .35f, DR_PLAYER, -1);
    if (gut) n.bleed = std::min(n.bleed, .03f);
    if (n.rag < 0) life.hit(0, n.p + vec3{0, .5f, .1f}, {3, 0, 0}, .1f, true), n.limp = 24;
    if (n.rag < 0) return 2;
    for (int i = 0; i < 16; i++) {
      quick = true, step(i ? 55 : 60), quick = false, step(1);
      png(dir + "/" + only + std::to_string(i) + ".png");
      if (n.rag >= 0) fprintf(stderr, "manner %d ", life.rag[n.rag].manner);
      fprintf(stderr, "crawl %d t %.1f m %.2f hp %.2f\n", i, n.rag >= 0 ? life.rag[n.rag].t : -1.f, n.rag >= 0 ? life.rag[n.rag].crawled : -1.f, n.hp);
    }
    return 0;
  }
  if (only.rfind("zone", 0) == 0) {  // zone0..7: what somebody does after being struck there, six moments each
    const struct { Region g; vec3 at; float run; } Z[8] = {{RG_FACE, {.08f, 1.60f, 0}, 0}, {RG_THROAT, {.05f, 1.46f, 0}, 0}, {RG_LUNG, {.1f, 1.30f, .08f}, 0}, {RG_SPINE_LOW, {-.1f, 1.12f, 0}, 0},
                                                            {RG_ELBOW, {0, 1.12f, .22f}, 0}, {RG_KNEE, {.05f, .50f, .09f}, 0}, {RG_BRAIN, {0, 1.66f, 0}, 4.5f}, {RG_HEART, {.1f, 1.30f, -.02f}, 4.5f}};
    const int z = only[4] - '0';
    shot(only.c_str(), 3.5f, .34f, 15, 8, .29f);
    for (int i = 1; i < NPC_N; i++) life.npc[i].on = false;
    auto &n = life.npc[0];
    n.p = hero.p + vec3{3.2f, 0, Z[z].run ? 2.2f : -.3f}, n.yaw = PI * 1.5f, n.hp = 1, n.sp = Z[z].run, n.v = vec3{0, 0, -Z[z].run};
    const Harm &h = HARM[Z[z].g];
    const vec3 a = Z[z].at, at = n.p + vec3{a.z, a.y, -a.x};
    Ragdoll::cue = h.manner, Ragdoll::cueJ = z == 4 ? J_ELR : z == 5 ? J_KNR : a.y > 1.5f ? J_HEAD : a.y > 1.4f ? J_NECK : a.y > 1.2f ? J_CHEST : J_PELVIS;
    life.hit(0, at, vec3{0, 0, Z[z].run ? .5f : 1.f} * 3.4f, z == 0 ? 2.f : .6f, true, .03f);
    if (z == 5 && n.rag >= 0) life.rag[n.rag].broken = true;
    Ragdoll::cue = -1, n.limp = z == 5 ? 24 : 0;
    for (int i = 0; i < 6; i++) {
      quick = true, step(i == 0 ? 25 : i == 1 ? 60 : i == 2 ? 130 : 240), quick = false, step(1);
      png(dir + "/" + only + "_" + std::to_string(i) + ".png");
    }
    return 0;
  }
  if (only == "limp") {  // one stride with a shot leg, from the side
    shot("limp", 3.5f, .34f, 15, 8, .29f);
    Look L = life.npc[0].look;
    float low = 9, high = -9, reach_[2][2] = {{9, -9}, {9, -9}};
    for (int i = 0; i < 32; i++) {
      const Skel k = hurtSkel({0, 0, 0}, 0, i * TAU / 32, false, L);
      for (int q = 0; q < 2; q++) {
        const vec3 a = k.j[q ? J_ANR : J_ANL];
        low = std::min(low, a.y), high = std::max(high, a.y), reach_[q][0] = std::min(reach_[q][0], a.x), reach_[q][1] = std::max(reach_[q][1], a.x);
      }
    }
    fprintf(stderr, "limp: soles %.2f..%.2f, left %.2f, right %.2f\n", low, high, reach_[0][1] - reach_[0][0], reach_[1][1] - reach_[1][0]);
    if (low < .05f || high > .30f || reach_[1][1] - reach_[1][0] > reach_[0][1] - reach_[0][0] - .1f) return fprintf(stderr, "FAIL the shot leg does not drag\n"), 5;
    for (int i = 1; i < NPC_N; i++) life.npc[i].on = false;
    auto &n = life.npc[0];
    const vec3 from = hero.p + vec3{3.5f, 0, 0};
    for (int i = 0; i < 8; i++) {
      quick = true;
      for (int k = 0; k < (i ? 8 : 60); k++) {  // carried along at a walk, whatever he has in mind
        step(1);
        n.p = from, n.p.x += (i * 8 + k) / 60.f, n.yaw = 0, n.sp = 1, n.v = {1, 0, 0}, n.hp = 1, n.limp = 60, n.legSide = 1, n.hold = HD_LIMP, n.phase = (i * 8 + k) / 60.f * 6.2f, n.phone = 1;
      }
      quick = false;
      View v; const vec3 f = yawDir(n.yaw); v.at = n.p + vec3{0, .9f, 0}, v.eye = v.at + vec3{-f.z, .1f, f.x} * 2.9f + f * .8f, v.fov = .8f;
      for (int k = 0; k < 5; k++) game.draw(v, 1.f / 60, fb, w, h, 1, false), done();
      png(dir + "/limp" + std::to_string(i) + ".png");
      fprintf(stderr, "limp %d mode %d speed %.2f hold %d\n", i, n.mode, n.sp, n.hold);
    }
    return 0;
  }
  if (only == "injury") {
    shot("injury", 3.5f, .34f, 15, 8, .29f);
    for (int i=1;i<NPC_N;i++) life.npc[i].on=false;
    auto &n=life.npc[0];
    n.p=hero.p+vec3{3.5f,0,0}; n.yaw=PI; n.hp=1; n.v={};
    player.bullet(n.p+vec3{-.8f,1.2f,0},{1,0,0},2,.35f,DR_PLAYER,-1);
    if(n.rag<0) return 2;
    if(n.bleed<=0) { fprintf(stderr,"FAIL a shot in the trunk does not bleed\n"); return 4; }
    n.bleed=0;  // from here on a light wound: he has to get up again
    for(int i=0;i<12;i++){
      quick=true; step(i<4?11:100); quick=false; step(1);
      png(dir+"/recover"+std::to_string(i)+".png");
      fprintf(stderr,"recovery %d hp %.2f rag %d limp %.2f bleed %.3f t %.1f of %.1f settled %d up %.1f\n",i,n.hp,n.rag,n.limp,n.bleed,n.rag<0?0:life.rag[n.rag].t,n.rag<0?0:life.rag[n.rag].recoverAt(n.hp),n.rag<0?1:life.rag[n.rag].settled(),n.rag<0?0:life.rag[n.rag].upT);
    }
    return n.hp>0 && n.rag<0 ? 0 : 3;
  }
  if (only == "wall") {  // shot with a wall behind him, and beside him: he slides down along it
    shot("wall", 1.9f, .34f, 15, 8);
    float best = 1e9f, yaw = 0;
    for (float y = 0; y < TAU; y += .1f)
      if (const float t = W.ray(hero.p + vec3{0, 1.2f, 0}, yawDir(y), 60); t < best) best = t, yaw = y;
    const vec3 foot = hero.p + yawDir(yaw) * (best - .55f), side{-yawDir(yaw).z, 0, yawDir(yaw).x};
    int sat_ = 0;
    for (int kind = 0; kind < 2; kind++) {
      for (int i = 0; i < NPC_N; i++) life.npc[i].on = i == kind;
      auto &q = life.npc[kind];
      q.p = foot, q.p.y = W.ground(foot.x, foot.z, hero.p.y + 1).y, q.yaw = yaw + (kind ? PI * .5f : PI), q.sp = 0, q.v = {0, 0, 0}, q.hp = 1, q.mode = 0;
      const vec3 d = yawDir(yaw), at = q.p + vec3{0, 1.2f, 0};
      life.hit(kind, at - d * .15f, d * 3.6f, 1.2f, true);
      const Ragdoll &g = life.rag[q.rag];
      for (int f = 0; f < 6; f++) {
        for (int k = 0; k < (f ? 5 : 1); k++) step(6);
        View v; v.at = q.p + vec3{0, .7f, 0}, v.eye = v.at - d * 2.6f + side * 1.7f + vec3{0, .5f, 0}, v.fov = .95f;
        for (int k = 0; k < 6; k++) game.draw(v, 1.f / 60, fb, w, h, 1, false), done();
        png(dir + "/wall" + std::to_string(kind * 6 + f) + ".png");
        fprintf(stderr, "wall %d  %.2f s  pelvis %.2f  chest %.2f  off %.2f\n", kind, g.t, g.p[J_PELVIS].y - foot.y, g.p[J_CHEST].y - foot.y, dot(g.p[J_CHEST], g.wall) - g.wallD);
      }
      step(60);
      sat_ += g.p[J_CHEST].y - g.p[J_PELVIS].y > .22f;
    }
    fprintf(stderr, "sits against the wall: %d of 2\n", sat_);
    return sat_ ? 0 : 3;
  }
  if (only == "deaths" || only == "deaths2") {  // six ways to go, seen from close by, one row of ten pictures each; three per run, so both halves can run at once
    shot(only.c_str(), 1.9f, .34f, 15, 8);
    const vec3 c0 = hero.p + vec3{4.5f, 0, 0};
    int bad_ = 0;
    struct { vec3 at; float dmg, bleed; const char *n; } K[6] = {{{0, 1.22f, .05f}, 1.2f, 0, "chest"}, {{0, 1.02f, -.05f}, 1.2f, 0, "belly"}, {{0, 1.33f, .17f}, 1.2f, 0, "shoulder"},
                                                                {{0, .62f, .10f}, .4f, 0, "leg"}, {{0, 1.62f, 0}, 2, 0, "head"}, {{0, 1.15f, .03f}, .8f, .03f, "bleeding"}};
    for (int kind = only == "deaths" ? 0 : 3, end = kind + 3; kind < end; kind++) {
      for (int i = 0; i < NPC_N; i++) life.npc[i].on = i == kind;
      for (auto &o : cars.v) o.on = false;  // nothing drives into the picture
      auto &q = life.npc[kind];
      const vec3 c = c0 + vec3{kind * .37f, 0, (kind % 3) * .23f};
      q.p = c, q.p.y = W.ground(c.x, c.z, 1).y, q.yaw = PI, q.sp = 0, q.v = {0, 0, 0}, q.hp = 1, q.mode = 0, q.rag = -1, q.wounds = 0;
      const Skel sk = walkSkel(q.p, q.yaw, q.phase, 0, 0, 0, false, q.look, q.id);
      const vec3 at = kind == 4 ? sk.j[J_HEAD] : q.p + K[kind].at, d{1, 0, 0};
      life.hit(kind, at - d * .1f, d * 3.6f, K[kind].dmg, true, K[kind].bleed);
      if (q.rag < 0) { fprintf(stderr, "FAIL %s stays up\n", K[kind].n); continue; }
      const Ragdoll &g = life.rag[q.rag];
      static const int PLACE[6] = {0, 3, 4, 6, 0, 4};  // the rows of FALLS that belong to these hits
      if (g.take / 3 != PLACE[kind] && !(kind == 5 && g.take / 3 == 0)) fprintf(stderr, "FAIL %s falls as if hit elsewhere: %d\n", K[kind].n, g.take), bad_++;
      const vec3 p0 = q.p;
      for (int f = 0; f < 10; f++) {
        quick = true, step(f ? 38 : 6), quick = false;
        const vec3 m = flat(g.p[J_PELVIS]) + vec3{0, p0.y + .75f, 0};
        View v; v.at = m, v.eye = m + vec3{-1.5f, .55f, 2.7f}, v.fov = getenv("GRIDLOCK_HERO") ? .4712f : .85f;  // bare: the reference's own side camera (posen.py)
        for (int k = 0; k < 5; k++) game.draw(v, 1.f / 60, fb, w, h, 1, false), done();
        png(dir + "/die" + std::to_string(kind) + std::to_string(f) + ".png");
        fprintf(stderr, "%-8s style %d take %2d %.2f s  pelvis %.2f  chest %.2f  moved %.2f  shins %.2f %.2f still %.2f down %.2f\n", K[kind].n, g.style, g.take, g.t, g.p[J_PELVIS].y - p0.y, g.p[J_CHEST].y - p0.y, len(flat(g.p[J_PELVIS] - p0)),
                g.p[J_ANL].y - g.p[J_KNL].y, g.p[J_ANR].y - g.p[J_KNR].y, g.still, g.down());
      }
    }
    return bad_ ? 3 : 0;
  }
  if (only == "rise" || only == "balance") {
    const bool balance=only=="balance", movie=balance && argc>4 && !strcmp(argv[4],"frames");
    bool controlled=false;
    shot("rise", 1.9f, .34f, 15, 8);
    cast();
    const bool study = (balance || getenv("GRIDLOCK_HERO")) && !getenv("GRIDLOCK_STUDY_DAY");
    if (study) {
      R.studio.on = true;
      R.studio.col = vec3{1,.965f,.91f} * 2.15f;
      R.studio.fill = vec3{.97f,1.13f,1.16f} * .235f;
    }
    // Use the ordinary character draw, skinning, materials, AO and post.
    // The test light should not be blocked by a building or a passing car.
    // No change to the simulated pose or to the street pass.
    const auto capture = [&](const View &v, vec3 foot) {
      if (!study) {
        for(int pass=0; pass<6; ++pass) game.draw(v,1.f/60,fb,w,h,1,false),done();
        return;
      }
      const vec3 forward=norm(flat(v.at-v.eye)), up{0,1,0}, right=cross(forward,up);
      const bool side = v.eye.z-foot.z>1.f;
      R.studio.sun = balance ? norm(right*1.1f+up*2.7f-forward*1.75f) :
                               norm(right*2.f + up*(side?1.9f:1.5f) - forward*(side?1.5f:2.f));
      R.resize(w,h);
      gPixel=2*tanf(v.fov*.5f)/h;
      gBodies.eye=v.eye;
      R.statics.clear(); R.glassy.clear(); R.fades.clear();
      R.parts.clear(); R.ghostOn=false; R.heldOn=false;
      ++R.statVer;
      // A grey sweep behind the actor, with a continuous floor at the foot anchor.
      Mesh stageMesh;
      for(int pass=0;pass<(movie ? 1 : 8);++pass) {
        stageMesh.clear();
        MB b(&stageMesh);
        R.insts.clear(); R.lights.clear();
        if (controlled) player.draw(b,game.shown,v);
        else life.draw(b,game.shown,v);
        b.st=S(vec3{.270f,.268f,.275f},M_PLAIN,.90f,0,254.f/255.f);
        vec3 prev=foot-forward*5.f;
        const vec3 edge=right*9.f;
        for(int i=0;i<=25;++i){
          const float angle=std::min(i,24)*PI/48.f;
          const vec3 pt=foot+forward*(2.f+2.f*sinf(angle))+up*(i>24?8.f:2.f-2.f*cosf(angle));
          b.quad(prev-edge,prev+edge,pt+edge,pt-edge);
          prev=pt;
        }
        R.dyn.upload(stageMesh,true);
        R.render(v,v.at,fb,w,h);
        done();
      }
    };
    if (balance) {
      fps.on=fps.inside=false;
      R.shutter=0;
      gEnv.hour=15; gEnv.rain=gEnv.fog=gEnv.wet=0;
      const vec3 anchor=player.base();
      for (auto &o : life.npc) o.on=false;
      for (auto &o : cars.v) o.on=false;
      life.me=anchor+vec3{4,0,0};
      life.mv={}; life.spd=0;
      for (int take=0;take<4;++take) {
        controlled=take==2;
        const int zone=controlled ? Player::RIGHT_ARM : take==3 ? Player::LEFT_LEG : Player::CORE;
        const vec3 impulse=take==0 ? vec3{0,0,-2.09f} : take==1 ? vec3{2.07f,0,-.17f} : vec3{-1.5f,0,-.54f};
        const float angle=take==0 ? 0.f : take==1 ? 1.43f : .71f;
        auto &n=life.npc[0];
        n=Life::Npc(); n.p=n.was=n.home=n.goal=anchor; n.on=!controlled;
        n.id=6; n.gy=anchor.y; n.mode=Life::M_STAND; n.want=n.guts=0;
        n.look=player.look; n.lk=gWardrobe.put(n.look); n.link=life.net.find(anchor,60);
        player.toFoot(anchor,0);
        View v;
        const vec3 face=yawDir(angle), horizontal=cross(-face,vec3{0,1,0});
        v.at=anchor+vec3{0,.92f,0}+horizontal*(take<2 ? .18f : 0.f);
        v.eye=v.at+face*5.25f+vec3{0,.052f,0};
        v.fov=.416f; v.focus=len(v.eye-v.at); v.dof=0;
        Skel last{};
        float drop=0, jump=0, slide=0;
        vec3 support{};
        for (int i=-24; i<120; ++i) {
          player.clock=gTime=game.shown.t=4.f+i/120.f;
          if (!i) {
            if (controlled) {
              const auto d=Life::pedVec(impulse), p=Life::pedVec(anchor);
              bloodCall<grid_balance_start>(&player.balance,gTime,zone,&d,0,&p,player.look.scale,false);
            }
            else {
              life.hit(0,last.j[J_CHEST],impulse,.05f,true,0,0,zone,&last);
              // Keep the subject in frame after the step. Escape is tested in fps.
              n.dread=0;
            }
            support=last.j[J_SOR];
          }
          if (controlled) {
            player.pose(1.f/120);
            player.write(game.shown);
          } else {
            ++life.tick;
            life.person(0,1.f/120,false);
            life.write(game.shown);
            for (auto &o : game.shown.far) o.link=-1;
            for (auto &o : game.shown.bird) o.p={0,-50,0};
          }
          const Skel k=controlled ? player.sk : personSkel(game.shown.npc[0],n.look,game.shown);
          if (i<0) drop=k.j[0].y;
          if (i==40) drop-=k.j[0].y;
          if (take<2 && i>0 && i<39) slide=std::max(slide,len(k.j[J_SOR]-support));
          for (int j=0;j<J_N;++j) {
            if (!std::isfinite(dot(k.j[j],k.j[j]))) return 3;
            if (i>=0) jump=std::max(jump,len(k.j[j]-last.j[j]));
          }
          last=k;
          if (movie && i%2==0) {
            capture(v,anchor);
            static std::vector<uint8_t> pixels(size_t(w)*h*4);
            glBindFramebuffer(GL_FRAMEBUFFER,fb);
            glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());
            if (fwrite(pixels.data(),1,pixels.size(),stdout)!=pixels.size()) return 4;
          } else if (!movie && (i==-1 || i==13 || i==36 || i==55 || i==106)) {
            capture(v,anchor);
            png(dir+"/take"+std::to_string(take)+"-"+std::to_string(i)+".png");
          }
        }
        fprintf(stderr,"take %d: dip %.4f, travel %.4f, support drift %.5f, max step %.5f m\n",
                take,drop,n.balance.travel,slide,jump);
        if (drop<.022f || jump>.065f || slide>.004f || (take<2 && n.balance.travel<.15f)) return 3;
      }
      return 0;
    }
    int bad_ = 0;
    const vec3 c0 = hero.p + vec3{4.5f, 0, 0};
    for (int kind = 0; kind < 4; kind++) {
      for (int i = 0; i < NPC_N; i++) life.npc[i].on = i == kind;
      for (auto &o : cars.v) o.on = false;
      auto &q = life.npc[kind];
      q.p = c0, q.p.y = W.ground(c0.x, c0.z, 1).y, q.yaw = PI * .5f * kind, q.sp = 0, q.v = {0, 0, 0}, q.hp = 1, q.mode = 0, q.rag = -1, q.wounds = 0;
      life.hit(kind, q.p + vec3{0, kind & 1 ? .6f : 1.2f, 0}, {4.5f, 1, kind == 2 ? 2.f : 0.f}, .05f);
      if (q.rag < 0) { fprintf(stderr, "FAIL %d stays up\n", kind); bad_++; continue; }
      const int r = q.rag;
      const Ragdoll &g = life.rag[r];
      for (int i = 0; i < 1500 && g.upT < 0; i++) quick = true, step(1);
      if (g.tape < 0) { fprintf(stderr, "FAIL %d has no recording\n", kind); bad_++; quick = false; continue; }
      const float all = g.upFor();
      Skel was = g.skel(q.look);
      FILE *track = nullptr;
      if (getenv("GRIDLOCK_BONES")) {
        track = fopen((dir+"/track"+std::to_string(kind)+".bin").c_str(),"wb");
        if (!track) return 18;
      }
      auto record = [&](const Skel &k, int sample) {
        if (!track) return;
        const float header[] = {float(sample),float(g.tape),float(g.flip),bloodCall<grid_rise_row>(g.tapeAt,getups::COUNT[g.tape],g.upT,all),
                              g.tapeK,g.tapeYaw,g.upT,all,g.foot.x,g.foot.y,g.foot.z,g.tapeAt};
        if(fwrite(header,sizeof(header),1,track)!=1 || fwrite(k.j,sizeof(k.j),1,track)!=1) abort();
      };
      float jump = 0, low = 9, when = 0;
      int which = 0, deep = 0;
      float deepT = 0;
      for (int f = 0; f < 10; f++) {
        while (q.rag == r && g.upT < all * (f + .05f) / 9.6f) {
          quick = true, step(1);
          if (q.rag != r) break;
          const Skel k = g.skel(q.look);
          record(k,-1);
          for (int i = 0; i <= J_TOER; i++) jump < len(k.j[i] - was.j[i]) ? (jump = len(k.j[i] - was.j[i]), which = i, when = g.upT) : 0.f, i != J_LOOK && k.j[i].y - g.foot.y < low ? (low = k.j[i].y - g.foot.y, deep = i, deepT = g.upT) : 0.f;
          was = k;
        }
        record(g.skel(q.look), f);
        if (getenv("GRIDLOCK_STUDY_FAST") && (kind || f<5 || f>7)) continue;
        R.shutter=0;
        quick = false;
        const vec3 m = flat(g.foot) + vec3{0, g.foot.y + .75f, 0};
        View v; v.at = m, v.eye = m + vec3{-1.5f, .55f, 2.7f}, v.fov = getenv("GRIDLOCK_HERO") ? .4712f : .85f;  // bare: the reference's own side camera (posen.py)
        capture(v,g.foot);
        png(dir + "/rise" + std::to_string(kind) + std::to_string(f) + ".png");
        if (getenv("GRIDLOCK_BONES")) {  // the bones of this picture and its camera, for modelling the same pose offline
          Bodies::Aff M[B_ALL];
          gBodies.pose(gBodies.body.back(), g.skel(q.look), q.look, M);
          if (!kind && f>=5 && f<=7 && study && g.tape==2 && !g.flip) {
            // Aim at the joint as actually skinned, not at a second copy
            // of the hit rig. traceNpc uses the normal bullet query.
            constexpr int shin=int(B_ARM)+int(B_SIDE)+int(BO_SHIN);
            const vec3 knee=M[shin]*gBodies.body.back().a[shin];
            Player::Zone zone=Player::MISS;
            const float distance=player.traceNpc(kind,knee+vec3{0,0,.24f},{0,0,-1},.33f,zone);
            const bool hit=zone==Player::RIGHT_LEG && distance>0 && distance<.24f;
            fprintf(stderr,"%s knee trace %d zone %d distance %.3f\n",hit?"ok":"FAIL",f,int(zone),distance);
            if (!hit) ++bad_;
          }
          const float cam[9] = {v.eye.x, v.eye.y, v.eye.z, v.at.x, v.at.y, v.at.z, v.fov, g.foot.y, gBodies.body.back().sole};
          FILE *o = fopen((dir + "/rise" + std::to_string(kind) + std::to_string(f) + ".bones").c_str(), "wb");
          if(!o || fwrite(M,sizeof M,1,o)!=1 || fwrite(cam,sizeof cam,1,o)!=1 || fclose(o)) return 19;
          if (!kind && f>=5 && f<=7 && getenv("GRIDLOCK_STUDY_FRONT")) {
            // Adjustment for the three head-on Bloodshot cameras, in metres.
            const vec3 shift[]={{.344237f,-.182333f,.022f},{.084936f,-.383622f,.006383f},{-.018958f,-.29956f,.010203f}};
            const auto v0=shift[f-5];
            v.eye=m+vec3{3.09f+v0.x,.15f+v0.y,0};
            v.at=m+vec3{0,v0.z,0};
            capture(v,g.foot);
            png(dir+"/front"+std::to_string(f)+".png");
          }
        }
      }
      if(track && fclose(track)) return 20;
      const bool ok = jump < .13f && low > -.06f;
      bad_ += !ok;
      fprintf(stderr, "%s rise %d take %d from row %.0f, %.1f s, fastest joint %.3f m a step (joint %d at %.2f), lowest %.3f (joint %d at %.2f)\n", ok ? "ok  " : "FAIL", kind, g.tape, g.tapeAt, all, jump, which, when, low, deep, deepT);
    }
    return bad_ ? 3 : 0;
  }
  if (only == "fall") {  // one after another: shot while standing, shot while running, run over. Ten pictures each
    shot("fall", 1.9f, .34f, 15, 8);
    cast();
    for (int kind = 0; kind < 3; kind++) {
      for (int i = 0; i < NPC_N; i++) life.npc[i].on = i == kind;
      auto &q = life.npc[kind];
      q.p = hero.p + vec3{4.2f, 0, kind ? -1.6f : 0.f}, q.yaw = kind == 1 ? PI * .5f : PI, q.sp = kind == 1 ? 4.5f : 0, q.v = yawDir(q.yaw) * q.sp, q.hp = 1, q.mode = 0;
      const vec3 at = q.p + vec3{0, 1.25f, .06f}, d = norm(at - (hero.p + vec3{0, 1.5f, 0}));
      if (kind < 2) life.hit(kind, at - d * .15f, d * 3.6f, 1.2f, true);
      else life.hit(kind, q.p + vec3{0, .6f, 0}, {0, 2.2f, 9}, 1.2f);
      const Ragdoll &g = life.rag[q.rag];
      const vec3 p0 = q.p;
      for (int f = 0; f < 10; f++) {
        step(f ? 20 : 6);
        png(dir + "/fall" + std::to_string(kind) + std::to_string(f) + ".png");
        fprintf(stderr, "fall %d  %.2f s  pelvis %.2f  head %.2f  moved %.2f  speed %.1f  %s\n", kind, g.t, g.p[J_PELVIS].y - p0.y, g.p[J_HEAD].y - p0.y, len(flat(g.p[J_PELVIS] - p0)), len(g.vel()), g.settled() ? "still" : "");
      }
    }
    return 0;
  }
  if (only == "hair") {  // four heads of long hair on the run (0-3), stopping short (4-7)
    shot("hair", 1.9f, .34f, 15, 8);
    static const int T[4] = {1, 4, 9, 5};
    for (int i = 0; i < NPC_N; i++) life.npc[i].on = i < 4;
    vec3 o = hero.p + vec3{3, 0, 0};
    for (int i = 0; i < 4; i++) {
      auto &n = life.npc[i];
      n = std::decay_t<decltype(n)>(), n.on = true, n.hp = 1, n.id = 80 + i, n.puppet = true, n.mode = Life::M_PUPPET;
      n.look.fem = true, n.look.hairT = T[i], n.look.hatT = 0, n.look.topT = 1, n.look.hair = {.30f, .16f, .08f}, n.look.skin = {.80f, .60f, .48f}, n.look.top = {.62f, .60f, .55f}, n.look.pants = {.16f, .19f, .28f}, n.look.shoe = {.7f, .7f, .7f}, n.lk = gWardrobe.put(n.look);
    }
    float go = 0;
    for (int f = 0; f < 96; f++) {
      const float v = f < 56 ? 5.f : 0;
      go += v / 60;
      for (int i = 0; i < 4; i++) {
        auto &n = life.npc[i];
        n.p = o + vec3{i * 1.1f + go, 0, -1}, n.p.y = W.ground(n.p.x, n.p.z, hero.p.y + 1).y, n.yaw = 0, n.sp = v, n.phase += v / 60 * TAU / strideOf(std::max(v, .1f));
      }
      quick = true, step(1), quick = false;
      View c;
      c.at = o + vec3{1.65f + go, 1.35f, -1}, c.eye = c.at + vec3{0, .1f, 3.4f}, c.fov = .62f;
      viewmodel.up = 0, fps.inside = false;
      game.draw(c, 1.f / 60, fb, w, h, 1, false), done();
      if (f >= 36 && f < 56 ? f % 5 == 0 : f >= 56 && (f - 57) % 5 == 0 && f < 77) png(dir + "/hair" + std::to_string(f) + ".png");
    }
    return 0;
  }
  if (only == "walk") {  // from the side: a passer-by (w), the player (p) and the player running (r), eight moments of a stride each
    shot("walk", 1.9f, .34f, 15, 8);
    cast();
    for (int i = 1; i < NPC_N; i++) life.npc[i].on = false;
    auto &q = life.npc[0];
    q.on = true, q.p = hero.p + vec3{4, 0, 0}, q.yaw = 0, q.home = q.p;
    auto side = [&](vec3 at, vec3 from, const std::string &n) {
      View v;
      v.at = at + vec3{0, .95f, 0}, v.eye = v.at + from, v.fov = .62f;
      viewmodel.up = 0, fps.inside = false;
      R.shutter = 0;
      for (int pass=0; pass<3; ++pass)
        game.draw(v, 1.f / 60, fb, w, h, 1, false), done();
      png(dir + "/" + n + ".png");
    };
    for (int f = 0; f < 8; f++) {
      step(1);
      auto &o = game.shown.npc[0];
      o.id = 6, o.pose = PK_NONE, o.p = q.p, o.look = q.lk, o.yaw = 0, o.speed = 1.35f, o.phase = f * TAU / 8, o.react = o.cheer = 0;
      side(q.p, {.5f, .2f, 3.4f}, "w" + std::to_string(f));
    }
    q.on = false;
    fps.on = false;
    for (int run = 0; run < 2; run++) {
      game.in.down[K_UP] = true, game.in.down[K_MANUAL] = run;
      step(60);
      for (int f = 0; f < 8; f++) {
        step(run ? 5 : 7);
        side(hero.p, yawDir(hero.yaw + PI / 2) * 3.4f + yawDir(hero.yaw) * .5f + vec3{0, .2f, 0}, (run ? "r" : "p") + std::to_string(f));
      }
    }
    game.in = Input();
    return 0;
  }
  if (only == "ways") {  // the seven recorded ways to walk, abreast: from the front quarter (0-3) and from the side (4-7), a quarter of a stride apart
    shot("ways", 1.9f, .34f, 15, 8);
    for (int i = 7; i < NPC_N; i++) life.npc[i].on = false;
    const vec3 F = yawDir(0), R_ = cross(F, vec3{0, 1, 0});
    for (int f = 0; f < 8; f++) {
      for (int i = 0; i < 7; i++) {
        auto &q = life.npc[i];
        q.on = true, q.p = hero.p + F * (f < 4 ? 4.f : 1.f + i * 1.05f) + R_ * (f < 4 ? (i - 3.5f) * .85f : 0), q.yaw = 0, q.home = q.p;
      }
      step(1);
      for (int i = 0; i < 7; i++) {
        auto &o = game.shown.npc[i];
        o.pose = PK_NONE, o.p = life.npc[i].p, o.look = life.npc[i].lk, o.yaw = 0, o.speed = 1.35f, o.phase = (f % 4) * TAU / 4, o.react = o.cheer = 0;
        Look &l = life.npc[i].look;
        l.hold = l.bag = l.hatT = 0, l.topT = i == 2 ? 4 : 0, l.fem = i == 1, l.skirt = false, l.bulk = i == 5 ? 1.2f : 1, l.belly = 0;
        o.look = life.npc[i].lk = gWardrobe.put(l);
        static const int id[7] = {3, 0, 1, 0, 13, 0, 6};
        o.id = id[i];
      }
      View v;
      v.at = hero.p + F * (f < 4 ? 4.f : 4.7f) + vec3{0, .95f, 0}, v.eye = v.at + (f < 4 ? F * 5.6f + R_ * 1.f : R_ * -6.2f) + vec3{0, .35f, 0}, v.fov = .8f;
      viewmodel.up = 0, fps.inside = false;
      for (int k = 0; k < 10; k++) game.draw(v, 1.f / 60, fb, w, h, 1, false), done();
      png(dir + "/ways" + std::to_string(f) + ".png");
    }
    return 0;
  }
  if (only == "strafe") {  // pistol up, stepping right (s), back (b), and back to the right (d): eight moments of a cycle, seen from the front
    for (int i = 0; i < NPC_N; i++) life.npc[i].on = false;
    R.shutter = 0, fps.on = false, gEnv.hour = 15, hero.weapon = WP_PISTOL;
    for (int k = 0; k < 3; k++) {
      player.toFoot({-33, 0, -1}, 0), mcam.yaw = 0;
      game.in = Input();
      game.in.down[K_AIM] = true, game.in.down[K_RIGHT] = k != 1, game.in.down[K_DOWN] = k > 0;
      step(50);
      for (int f = 0; f < 8; f++) {
        step(5);
        View v;
        v.at = hero.p + vec3{0, .95f, 0}, v.eye = v.at + (k == 1 ? vec3{.5f, .2f, 3.4f} : vec3{3.2f, .2f, 1.2f}), v.fov = .62f;
        viewmodel.up = 0, fps.inside = false;
        game.draw(v, 1.f / 60, fb, w, h, 1, false), done();
        png(dir + "/" + "sbd"[k] + std::to_string(f) + ".png");
      }
    }
    game.in = Input();
    return 0;
  }
  if (only == "seat") {
    for(auto &n:life.npc) n.on=false;
    fps.on=false; gEnv.hour=15; R.shutter=0;
    player.toFoot({-33,0,-1},0); step(10);
    int i=cars.spawn(VK_SEDAN,hero.p+vec3{4,.1f,0},PI/2,VM_SIM);
    if(i<0) return 11;
    auto &c=cars.v[i];
    c.driver=DR_NONE; c.locked=false; step(20);
    const float sd=player.homeSide(c);
    player.toFoot(player.doorSpot(c,sd)+c.right()*(sd*.5f),atan2f(-c.right().z*sd,-c.right().x*sd));
    player.beginEnter(i);
    for(int f=0;f<6;f++){
      step(f<4 ? 25 : 55);
      const auto pose=player.seated(c,player.look);
      View v;
      v.at=(pose.j[J_HEAD]+pose.j[J_PELVIS])*.5f;
      v.eye=v.at+c.right()*(sd*(f==5?1.32f:2.5f))+c.fwd()*(f==4?2.45f:.32f)+vec3{0,.23f,0};
      v.fov=.72f; viewmodel.up=0; fps.inside=false;
      for(int r=0;r<4;++r) game.draw(v,1.f/60,fb,w,h,1,false),done();
      png(dir+"/seat"+std::to_string(f)+".png");
    }
    fprintf(stderr,"vehicle %d, expected %d\n",int(hero.veh),i);
    return hero.veh==i?0:12;
  }
  if (only == "enter") {  // taking a locked car (l) and one with somebody in it (o): from outside every .2 s, and through his own eyes (L, O)
    shot("enter", 1.9f, .34f, 15, 8);
    for (int i = 0; i < NPC_N; i++) life.npc[i].on = false;
    for (int eye = 0; eye < 2; eye++)
      for (int who = 0; who < 2; who++) {
        player.toFoot({-33, 0, -1}, 0), step(10);
        const int i = cars.spawn(VK_SEDAN, hero.p + vec3{4, .1f, 0}, PI / 2, VM_SIM);
        Vehicle &c = cars.v[i];
        c.driver = who ? DR_CIVIL : DR_NONE, c.locked = !who;
        step(20);
        const float sd = player.homeSide(c);
        player.toFoot(player.doorSpot(c, sd) + c.right() * (sd * .5f), atan2f(-c.right().z * sd, -c.right().x * sd));
        mcam.yaw = hero.yaw;
        fps.on = eye;
        player.beginEnter(i);
        for (int f = 0; f < 16; f++) {
          step(12);
          const std::string n = dir + "/" + (eye ? (who ? "O" : "L") : (who ? "o" : "l")) + (f < 10 ? "0" : "") + std::to_string(f) + ".png";
          if (!eye) {
            View v;
            v.at = c.p + c.right() * (sd * 1.0f) + vec3{0, .35f, 0}, v.eye = v.at + c.right() * (sd * 2.6f) + c.fwd() * 2.9f + vec3{0, .7f, 0}, v.fov = .75f;
            viewmodel.up = 0, fps.inside = false;
            game.draw(v, 1.f / 60, fb, w, h, 1, false), done();
          }
          png(n);
        }
        player.toFoot({-33, 0, -1}, 0), cars.remove(i);
        for (int k = 0; k < NPC_N; k++) life.npc[k].on = false;
      }
    return 0;
  }
  if (only == "holes") {  // shot from the front: at once, and after the blood has spread for five seconds
    shot("holes", 1.9f, .34f, 15, 8);
    int n = 0;
    for (int i = 0; i < NPC_N && n < 7; i++, n++)
      for (float y : {1.28f, 1.08f}) {
        const vec3 at = life.npc[i].p + vec3{0, y, 0};
        gBodies.shot(life.npc[i].id, at, norm(at - (hero.p + vec3{0, 1.5f, 0})));
      }
    step(1), png(dir + "/holes0.png");
    for (auto &q : gBodies.hole) q.t -= 5;
    step(1), png(dir + "/holes1.png");
    return 0;
  }
  shot("near", 1.7f, .34f, 15, 1);
  shot("near2", 1.7f, .34f, 15, 8);
  shot("street", 5, .17f, 15, 15);
  shot("night", 2.2f, .30f, 22, 22);
  return 0;
}
