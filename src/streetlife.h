// ============================================================================
//  11. STREET LIFE
//     The crowd: who is about at this hour, where they are going, what they
//     stop for, and what they make of the player. Pigeons and dogs. Traffic and
//     the police follow at the end.
// ============================================================================

// ---- what people say ---------------------------------------------------------
// One table for each situation. Life::speak picks a line nobody nearby is using and that has not been heard lately.
struct Lines {
  const char *const *v;
  int n;
};
#define SAY(name, ...)                                 \
  static const char *const name##_v[] = {__VA_ARGS__}; \
  static const Lines name{name##_v, (int)(sizeof name##_v / sizeof *name##_v)};

// the player on wheels
SAY(L_NEAR, "Watch it!", "Yo!", "Hey, I'm walkin' here!", "Whoa!", "Slow down!", "Sidewalk's for walkin'!", "You crazy?!", "Easy, hotshot!",
    "Where's the fire, kid?", "My knees can't take this.", "You got brakes on that thing?", "Learn to steer!", "I almost dropped my knish!", "Nice. Real nice.",
    "Your mother know you do this?")
SAY(L_BUMP, "Ow! What the--", "Are you KIDDING me?", "My coffee!", "Unbelievable!", "I'm calling the cops!", "Every. Single. Day.", "That was my good hip!",
    "You're paying for this suit!", "I just had this cleaned!", "Only in New York.", "I'll sue! My cousin's a lawyer!", "What am I, a speed bump?")
SAY(L_GASP, "Ohhh!", "Ooh, that hurt.", "You good?", "He's okay!", "Oof!", "Walk it off!", "Shake it off, kid!", "I felt that from here.",
    "That's gonna leave a mark.", "Put some ice on it!", "Somebody get him a bagel.", "And THAT is why I take the bus.")
SAY(L_CHEER, "YOOO!", "Did you see that?!", "That was crazy!", "Aw, sick!", "Get it!", "Do it again!", "Off the hook!", "Somebody film this kid!",
    "How is that even possible?", "Ten outta ten!", "My man!", "That's what I'm talkin' about!", "Bananas! Absolutely bananas!", "Kid's got rubber bones!",
    "Ma, you gotta see this!", "I'd pay to see that!", "Physics just quit!")
SAY(L_STUNT, "Did that thing just FLY?!", "He jumped it! He JUMPED it!", "Is this a movie?", "Where's the camera crew?", "Whoa-ho-ho!",
    "I gotta get my eyes checked.", "They do that every day here?", "Who gave him a license?!", "That's comin' outta the deposit!", "Look, up in the sky!")
SAY(L_WATCH, "This kid's pretty good.", "Show us something!", "Is this gonna be on TV?",
    "My nephew does that. Not that good.", "Go big or go home!", "Keep it movin', kid!", "Five bucks says he falls.", "Ten says he doesn't.")
// cars and crashes
SAY(L_DODGE, "WHOA!", "Are you out of your MIND?!", "It's a SIDEWALK!", "Watch where you're goin'!", "Hey! HEY!", "You drive like my mother-in-law!",
    "The road's over THERE!", "Sweet mercy!", "Who taught you to drive?!", "I got a family!", "That's it, I'm movin' to Jersey!", "You nearly took my hat off!")
SAY(L_HORN, "Yeah, yeah, I hear ya!", "Honk at THIS!", "Lean on it, why don't ya!", "Hold your horses!", "I'm walkin' here!", "What, you got a baby in there?",
    "Go around!", "Relax, pal!")
SAY(L_CRASH, "Ooh, that's gonna cost him.", "Somebody call 911!", "Everybody okay?", "Did you see that?!", "And that's why I take the subway.",
    "There goes his insurance.", "That'll buff right out.", "He came outta nowhere!", "I saw the whole thing!", "Is that a hubcap?",
    "Alternate side parking, huh?", "Wait'll the wife hears about this.", "That was a nice car, too.")
SAY(L_LOOK, "What happened here?", "Give 'em some room, people!", "Anybody a doctor?", "I'm getting a picture of this.",
    "Nothin' to see here. Move over, I can't see.", "Oh, this is gonna be on the news.", "Is he breathing? He's breathing.", "Somebody get the guy some water!")
SAY(L_ROAD, "Come on, come on...", "Longest light in the city.", "Walk. Don't walk. Make up your mind.", "I could've been there by now.",
    "After you. No, after you.", "This light hates me.", "Is this thing even working?")
// guns, fists and trouble
SAY(L_GUN, "GUN!", "RUN!", "He's got a gun!", "Get down! GET DOWN!", "Oh no, oh no, oh no--", "Somebody call the cops!", "Not today! NOT TODAY!",
    "Get inside! Go!", "Move! Move! Move!", "I am NOT dying on a Tuesday!")
SAY(L_BOOM, "WHAT WAS THAT?!", "It's gonna blow!", "Everybody back!", "RUN! RUN!", "Holy smokes!", "My ears!", "Get away from the car!")
SAY(L_FIGHT, "Fight! Fight!", "Hey, break it up!", "Hit him with the left!", "Fuhgeddaboudit!", "I got five on the little guy!", "Take it to the Garden!",
    "Somebody do something! Not me.", "Ooooh, he felt that!", "Leave him alone!", "What is this, a hockey game?")
SAY(L_ANGRY, "You wanna go? Let's GO!", "Big mistake, pal!", "Oh, now you done it!", "You picked the wrong guy!", "I boxed Golden Gloves, ya bum!",
    "C'mere! C'MERE!", "Nobody touches the hat!", "That all you got?!", "I grew up on Flatbush Avenue!", "Put 'em up!")
SAY(L_AGONY, "Help me... please...", "Oh God, it hurts...", "I can't feel my legs...", "Somebody call an ambulance...", "I don't want to die...", "Make it stop...", "So much blood...", "Mama...")
SAY(L_HURT, "Ow! What's your problem?!", "Oh, COME on!", "Why?!", "What'd I ever do to you?", "Somebody help!", "Take the wallet! Take it!",
    "You're nuts! NUTS!", "Leave me alone!", "I have a dentist appointment!", "Not the face!")
SAY(L_RISE, "Ooh, my back...", "Did anybody get the plate?", "I'm alright. I'm alright.", "What hit me?", "I'm gonna feel that tomorrow.", "Where's my shoe?",
    "I need to sit down.", "That's it. I'm movin' to Florida.", "Is this heaven? No... it's Midtown.", "Ow. Ow. Ow. Ow.")
SAY(L_JACKED, "HEY! THAT'S MY CAR!", "Get outta my car!", "Stop! THIEF!", "I still got payments on that!", "My sandwich is in there!",
    "You won't get far, it's outta gas!", "That's my BROTHER'S car!", "Bring that back! BRING IT BACK!", "I just had it washed!")
SAY(L_JACKBIKE, "HEY! THAT'S MY BIKE!", "Get offa my bike!", "Stop! THIEF!", "My lunch is on that!", "I only just got that!",
    "It pulls to the left! Serves you right!", "That's my BROTHER'S bike!", "Bring that back! BRING IT BACK!", "I locked it! I ALWAYS lock it!")
SAY(L_JACKBUS, "HEY! That's a city BUS!", "There's people on there!", "You need exact change, pal!", "You can't steal the CROSSTOWN!", "Fine! YOU drive it!",
    "I got a schedule to keep!", "Bring that back! BRING IT BACK!")
SAY(L_JACKTRUCK, "HEY! THAT'S MY TRUCK!", "I got deliveries in there!", "The boss is gonna KILL me!", "Stop! THIEF!", "There's a piano in there!",
    "Bring that back! BRING IT BACK!")
SAY(L_JACKCOP, "That's a POLICE car, genius!", "You are in SO much trouble!", "Officer needs assistance! And a ride!",
    "Bring back that car! My lunch is in it!", "Stop! That's city property!")
SAY(L_YANK, "Outta the car! OUT!", "Gimme my car back!", "Got ya, ya punk!", "This is MY seat!")
SAY(L_COPS, "Hello, 911? You're not gonna believe this.", "Yeah, police? Send everybody.", "Officer! OFFICER!", "Yes, I'll hold. I'll HOLD?!",
    "I need the cops, corner of right here!", "He's wearing... clothes. Regular clothes!", "Yes ma'am, I can describe him.",
    "They're putting me on hold again!")
SAY(L_AIMED, "Okay! Okay! Easy!", "Take it, take whatever you want!", "I got forty bucks and a MetroCard!",
    "Don't shoot! I'm a baseball fan, I've suffered enough!", "Be cool, man. Be cool.", "Hands are up! See? Up!")
SAY(L_FLEE, "AAAH!", "Help!", "Outta my way!", "Go, go, go!", "Taxi! TAXI!", "He's nuts!", "I'm too young! I'm fifty-three!", "Somebody stop him!", "Mommyyy!")
// daily life
SAY(L_PHONE, "I'm on the corner. No, the OTHER corner.", "Can you hear me now? ...Now?", "Buy low! Low! LOW!", "You're breaking up. No, the phone!",
    "I'm five minutes away. (I'm not.)", "Tell him I'm in a meeting.", "Ma. Ma. MA. I ate.", "So I says to him, I says...",
    "What do you mean the deal fell through?", "I got nights and weekends free!", "Who is this? No, who is THIS?", "Yeah, I'm in the city. It's loud.",
    "He sent it by fax. By FAX!", "No, you hang up.", "I paid three hundred for this phone.")
SAY(L_CHAT, "So he says to me, he says...", "Get outta here!", "No! He did NOT.", "Two bedrooms, eighteen hundred. Can you believe it?",
    "I'm tellin' ya, best slice in the city.", "You gotta see this show.", "She moved to HOBOKEN.", "That's what I said!",
    "It's not the heat, it's the humidity.", "Next year's their year. I can feel it.", "Rent-controlled! Since 1974!",
    "And then the pigeon took the WHOLE sandwich.", "I don't cook. I have menus.", "The seven train? Don't get me started.", "You call that a bagel?",
    "He's an actor. So, a waiter.")
SAY(L_TOURIST, "Excuse me, is this the Empire State?", "Everything is so TALL!", "Honey, get the billboard in!", "Which way is Times Square?",
    "Are we in Brooklyn?", "Say cheese!", "It smells... historic.", "Is that a real cowboy?", "The guidebook said nothing about this.",
    "Eleven dollars for a SANDWICH?", "Do we tip him?", "I think that man is famous.", "Look! Steam! From the street!", "One more picture. Just one more.")
SAY(L_BIZ, "Outta the way, I'm late.", "Move it, people!", "Sell. SELL!", "I need it yesterday.", "Lunch is for interns.", "Synergy. Remember that word.",
    "I bill by the minute, pal.", "The market's down again...")
SAY(L_WALK, "Smells like pretzels.", "Pigeons. Rats with wings.", "Where'd I park?", "Love this town.", "Eight million people and I step in gum.",
    "Is that a cloud? I don't trust it.", "Coffee first. Then the world.", "They're digging up the street AGAIN?", "I walked thirty blocks today. Thirty!",
    "Every shoe store has a going-out-of-business sale. For ten years.", "Best city in the world. Worst parking.", "Home team lost again.")
SAY(L_DECK, "Try the cruiser wheels.", "Need fresh grip tape?", "Park or street?");
SAY(L_DISPATCH, "Check the route board.", "Got a bike?", "Mind the traffic.");
SAY(L_VEND, "Hot dogs! Get 'em while they're hot!", "Mustard, onions, the works!", "Pretzels here! Pretzels!", "Three dollars, my friend!",
    "Cold soda! Ice cold!", "Hey boss, you hungry?", "Best dog in the city! Ask anybody!", "Who's next? You? You!", "No sauerkraut? Who raised you?")
SAY(L_BUY, "One with everything.", "Extra mustard, chief.", "That's a hot dog.", "Three dollars? It was one-fifty!", "Mmm. Worth it.",
    "Hold the onions, I got a date.", "Keep the change.")
SAY(L_HAIL, "TAXI!", "Yo, taxi!", "Hey! Over here!", "He was empty! He was EMPTY!", "Midtown! I'm going to Midtown!", "Come on, light's on!",
    "Fifteen minutes. Fifteen!")
SAY(L_PAPER, "Huh. Page Six is all lies.", "They blew it in the ninth.", "Says here it might rain.", "Seven letters... 'nuisance'...", "Rents are up. Shocker.",
    "Horoscope says stay home.")
SAY(L_PIC, "Say cheese!", "Smile! You're in New York!", "A little to the left!", "This is going in the album.", "Did you blink? You blinked.",
    "Twenty-four exposures, make it count.")
SAY(L_JOG, "On your left!", "Pace... is... good...", "Six more miles!", "Coming through!", "Why do I do this?")
SAY(L_DOG, "Good boy!", "He doesn't bite. Much.", "Come on, do your business.", "Leave the pigeon alone, Rocky.", "Heel! HEEL! ...Close enough.",
    "He's a rescue. So am I.")
SAY(L_RAIN, "Five bucks for this umbrella. Five!", "There goes my hair.", "Told ya it was gonna rain.", "Every cab's taken. Of course.",
    "I just HAD these shoes shined!", "Nice weather for ducks.")
SAY(L_NIGHT, "City that never sleeps. I'm tryin' to.", "You know a place that's open?", "One more, then home.", "I love this town at night.",
    "Which way's the after-party?", "Hold the last train!")
SAY(L_PARK, "You forget you're in the city.", "Smell that? Trees!", "Watch out for the horses.", "Leaves are turning.", "I'd live here if they let me.",
    "Did that squirrel just wink at me?")
SAY(L_BRIDGE, "Don't look down.", "What a view, huh?", "Halfway! I think.", "You can see Jersey from here. Sorry.", "It's windy up here!",
    "Get the skyline behind us!")
SAY(L_JERSEY, "We got parking here, y'know.", "That's the best view of the city. From HERE.", "City people...", "Right on red, buddy!",
    "Tomatoes are comin' in nice.", "Nobody pumps their own gas.", "Turnpike's a mess.")
SAY(L_DANCE, "Drop it!", "That's my JOINT!", "Turn it up!", "Ayyyy!", "Uh! Uh!", "Rock with it!", "Who brought the tape? RESPECT.")
SAY(L_STARE, "Can I help you?", "You want somethin'?", "Do I know you?", "What are you lookin' at?", "Personal space, pal.", "Nice shoes.",
    "I don't have any change.")
SAY(L_ROBBED, "STOP HIM! MY BAG!", "THIEF! Somebody stop him!", "He's got my purse!", "My whole LIFE is in that bag!");
SAY(L_GRATEFUL, "You're an angel!", "Oh, thank you! THANK you!", "My hero! Here, take this.");
SAY(L_ROW, "Say that again!", "You scratched my CAR!", "That was MY cab!", "You want some? Huh?", "I had the right of way!");
SAY(L_THANKS, "Thanks, bub.", "Watch your step.", "'Scuse me.", "Pardon.", "Comin' through.")
SAY(L_SPLASH, "He went IN!", "In the HUDSON?! Oh, buddy, no.", "Man overboard!", "You're gonna need shots for that.", "Hope he can swim!")
// Direct street encounters, grouped by the recorded voice events.
SAY(L_SOC_HELLO, "Well, hey there.", "Hey, how's life?", "Going my way?", "Hey, you good?", "How's your day going?", "Well, look at you!", "What's new with you?")
SAY(L_SOC_AGAIN, "Didn't I just see you?", "Back so soon?", "Twice in one day!", "Hey, you're becoming a regular.", "You practically live here now.")
SAY(L_SOC_WARM, "Looking sharp today!", "Hey, nice haircut.", "You clean up pretty good.", "Okay, I see you!", "That color looks good on you.", "Those shoes are amazing.")
SAY(L_SOC_BYE, "Have a good one.", "Catch you later.", "All right, I gotta run.", "See you around!", "Stay out of trouble!", "Take care of yourself.")
SAY(L_SOC_BUMP, "I remember that shoulder.", "Give me a little room this time.", "Still in a hurry?", "You again? Watch it this time.", "Great, my favorite pedestrian.")
SAY(L_SOC_CAR, "Hey, you nearly ran me over!", "Oh good, you found the brakes.", "Still driving like a maniac?", "Stay away from me with that car.", "I hope you're walking today.")
SAY(L_SOC_THREAT, "I remember you. Get away!", "Oh God, it's you.", "No, please. Not again.", "Stay back! I know what you did!", "I'm not going through this again.")
SAY(L_SOC_SHOVE, "Again? Seriously?", "Quit pushing me!", "All right, that's enough!", "Are we gonna do this all day?", "Stop touching me!", "Give it a rest already!")
#undef SAY
// ---- where people walk -------------------------------------------------------
// Straight stretches of pavement, crosswalks, park paths, the bridge's walkways and the plaza, joined at nodes. Every link exists twice, once for each
// direction. Built once from the map; what stands in the way is seen by the walkers themselves.
struct WalkNet {
  enum Kind { SIDE, CROSS, PATH, DRIVE, PLAZA, DECK, PIER, TOWN };  // DRIVE: the park loop, shared with joggers. DECK: the bridge
  struct Link {
    int a = 0, b = 0, rev = 0;
    vec3 p, d;
    float len = 0, lo = -1, hi = 1;
    int kind = SIDE, nd = -1, ph = 0;
  };  // lo..hi: room to either side, right positive. nd, ph: the signal and the traffic a crosswalk waits for, nd -1 without one
  struct Node {
    vec3 p;
    std::vector<int> out;
  };
  std::vector<Node> node;
  std::vector<Link> link;
  static constexpr float CELL = 40;
  static const int CX = 100, CZ = 66;
  std::vector<std::vector<int>> cell;
  struct Corner {
    int n;
    const Poly *pad;
    int id;
  };
  std::vector<Corner> corner;
  std::deque<Poly> own;

  static vec3 side(vec3 d) { return {-d.z, 0, d.x}; }  // right hand of a heading
  int add(vec3 p) {
    node.push_back({p, {}});
    return (int)node.size() - 1;
  }
  int join(int a, int b, int kind, float lo, float hi) {
    vec3 e = node[b].p - node[a].p;
    float L = len(e);
    if (a == b || L < .1f) return -1;
    int i = (int)link.size();
    Link l;
    l.a = a;
    l.b = b;
    l.rev = i + 1;
    l.p = node[a].p;
    l.d = e / L;
    l.len = L;
    l.lo = lo;
    l.hi = hi;
    l.kind = kind;
    link.push_back(l);
    l.a = b;
    l.b = a;
    l.rev = i;
    l.p = node[b].p;
    l.d = l.d * -1.f;
    l.lo = -hi;
    l.hi = -lo;
    link.push_back(l);
    node[a].out.push_back(i);
    node[b].out.push_back(i + 1);
    return i;
  }
  // Puts a node on a link at the point nearest q, or returns the end that is close by.
  int split(int i, vec3 q) {
    Link A = link[i];
    float s = clampf(dot(q - A.p, A.d), 0, A.len);
    if (s < 2.5f) return A.a;
    if (A.len - s < 2.5f) return A.b;
    int m = add(A.p + A.d * s), r = A.rev, n = (int)link.size();
    Link f = A, g = link[r];
    link[i].b = m;
    link[i].len = s;
    link[r].b = m;
    link[r].len = A.len - s;
    f.a = m;
    f.p = node[m].p;
    f.len = A.len - s;
    f.rev = r;
    g.a = m;
    g.p = node[m].p;
    g.len = s;
    g.rev = i;
    link.push_back(f);
    link.push_back(g);
    link[i].rev = n + 1;
    link[r].rev = n;
    node[m].out = {n, n + 1};
    return m;
  }
  int nearest(vec3 p, float maxD, int skip = 0) const {  // brute force, for building; skip: bit per kind
    int b = -1;
    float bd = maxD;
    for (size_t i = 0; i < link.size(); i++) {
      const Link &l = link[i];
      if (skip >> l.kind & 1) continue;
      float s = clampf(dot(p - l.p, l.d), 0, l.len), d = len(p - l.p - l.d * s);
      if (d < bd) {
        bd = d;
        b = (int)i;
      }
    }
    return b;
  }
  void tie(int n, float maxD, int kind, int skip) {
    int l = nearest(node[n].p, maxD, skip | 1 << CROSS);
    if (l < 0) return;
    int m = split(l, node[n].p);
    if (m != n) join(n, m, kind, -1, 1);
  }
  std::vector<int> strip(std::vector<vec3> p, int kind, float lo, float hi, bool closed = false) {
    std::vector<int> o;
    for (vec3 q : p) o.push_back(add(q));
    for (size_t i = 0; i + 1 < o.size(); i++) join(o[i], o[i + 1], kind, lo, hi);
    if (closed) join(o.back(), o[0], kind, lo, hi);
    return o;
  }
  // A loop of pavement inside a kerb outline.
  void loop(const Poly &pad, float in, float walk, float y, int id, int kind, const std::function<bool(vec3, vec3)> &skip = nullptr) {
    Poly q = insetPoly(pad, [&](vec2) { return in; });
    if (q.size() < 3) return;
    float sg = polyArea(q) > 0 ? 1.f : -1.f;
    own.push_back(pad);
    std::vector<int> n;
    for (vec2 c : q) {
      n.push_back(add({c.x, y, c.y}));
      corner.push_back({n.back(), &own.back(), id});
    }
    for (size_t i = 0; i < n.size(); i++) {
      int a = n[i], b = n[(i + 1) % n.size()];
      vec3 e = node[b].p - node[a].p;
      if (len(e) < .5f || (skip && skip(node[a].p, node[b].p))) continue;
      vec3 r = side(norm(e));
      vec2 inw = vec2{-e.z, e.x} * sg;
      bool in_ = r.x * inw.x + r.z * inw.y > 0;
      float k = in - .75f, w = walk - in - .45f;
      join(a, b, kind, in_ ? -k : -w, in_ ? w : k);
    }
  }
  static bool inside(const Poly &p, float x, float z) {
    float s = polyArea(p) > 0 ? 1.f : -1.f;
    for (size_t i = 0; i < p.size(); i++) {
      vec2 a = p[i], b = p[(i + 1) % p.size()];
      if (((b.x - a.x) * (z - a.y) - (b.y - a.y) * (x - a.x)) * s < 0) return false;
    }
    return true;
  }
  // Crosswalks: from every corner straight ahead to the nearest corner on the far side of the road.
  void crossings() {
    const vec3 D[4] = {{1, 0, 0}, {-1, 0, 0}, {0, 0, 1}, {0, 0, -1}};
    std::vector<std::vector<int>> grid(CX * CZ);
    for (size_t i = 0; i < corner.size(); i++) grid[cellOf(node[corner[i].n].p)].push_back((int)i);
    for (size_t i = 0; i < corner.size(); i++)
      for (int k = 0; k < 4; k++) {
        vec3 c = node[corner[i].n].p;
        if (inside(*corner[i].pad, c.x + D[k].x * 4, c.z + D[k].z * 4)) continue;
        int best = -1;
        float bd = 36;
        int g = cellOf(c);
        for (int dz = -1; dz <= 1; dz++)
          for (int dx = -1; dx <= 1; dx++) {
            int h = g + dz * CX + dx;
            if (h < 0 || h >= CX * CZ) continue;
            for (int j : grid[h])
              if (corner[j].id != corner[i].id) {
                vec3 e = node[corner[j].n].p - c;
                float a = dot(e, D[k]);
                if (a > 9 && a < bd && len(e - D[k] * a) < 4.2f) {
                  bd = a;
                  best = j;
                }
              }
          }
        if (best <= (int)i) continue;
        vec3 m = (c + node[corner[best].n].p) * .5f;
        int nd = -1;
        float nb = 30;
        for (size_t q = 0; q < gMap.node.size(); q++)
          if (gMap.node[q].signal) {
            float d = len(gMap.node[q].p - m);
            if (d < nb) {
              nb = d;
              nd = (int)q;
            }
          }
        int l = join(corner[i].n, corner[best].n, CROSS, -1.5f, 1.5f);
        if (l >= 0)
          for (int q : {l, l + 1}) {
            link[q].nd = nd;
            link[q].ph = k < 2 ? 0 : 1;
            if (nd >= 0 && len(gMap.node[nd].p - vec3{264, 0, -912}) < 1) {
              const bool r = dot(m - gMap.node[nd].p, side(link[q].d)) > 0;
              link[q].lo = r ? -.2f : -2;
              link[q].hi = r ? 2 : .2f;
            }
          }  // at the rotary they keep off the ring
      }
  }
  static int cellOf(vec3 p) {
    int a = std::max(0, std::min(CX - 1, (int)((p.x - MAP_X0) / CELL))), b = std::max(0, std::min(CZ - 1, (int)((p.z - MAP_Z0) / CELL)));
    return b * CX + a;
  }
  void build() {
    // the city's own blocks; the pavements of 57th Street under the bridge approach belong to the viaduct
    for (auto &b : gMap.block) {
      if (b.special == BK_PARK || (b.special == BK_BRYANT && b.n == 40)) continue;
      int k = 0;
      for (auto &p : b.pad)
        if (fabsf(polyArea(p)) > 260)
          loop(p, 2.4f, 5.1f, CURB, b.id * 4 + k++, SIDE,
               [](vec3 a, vec3 c) { return fabsf(a.z - BR_Z) < 14 && fabsf(c.z - BR_Z) < 14 && std::min(a.x, c.x) < avX(A10) - 9; });
    }
    {
      Poly pk = {{272, -1405}, {784, -1405}, {784, -921}, {272, -921}};
      loop(pk, 2.4f, 4.7f, CURB, 9000, SIDE);
      for (int s = 0; s < 2; s++) {
        float z = stZ(60) + 8.4f;
        int l = nearest({s ? 781.6f : 274.4f, CURB, z}, 3);
        if (l >= 0) corner.push_back({split(l, {s ? 781.6f : 274.4f, CURB, z}), corner.back().pad, 9000});
      }
    }
    auto stops = [&](float x, float z0, float z1, float y, int kind, float lo, float hi, std::vector<float> at, float out, int id) {
      std::vector<vec3> p{{x, y, z0}};
      std::sort(at.begin(), at.end());
      for (float z : at)
        if (z > z0 + 3 && z < z1 - 3) p.push_back({x, y, z});
      p.push_back({x, y, z1});
      own.push_back({{x - out, z0}, {x + out, z0}, {x + out, z1}, {x - out, z1}});
      const Poly *pad = &own.back();
      auto n = strip(p, kind, lo, hi);
      for (int q : n) corner.push_back({q, pad, id});
      return n;
    };
    std::vector<float> zs;
    for (int n = ST_LO; n <= ST_HI; n++)
      for (float s : {-1.f, 1.f}) zs.push_back(stZ(n) + s * (stHW(n) + 2.4f));
    const float RZ = RAMP_FOOT.z, G = RAMP_HW + 3;
    for (vec2 z : {vec2{-985, RZ - G}, vec2{RZ + G, 1000}}) {
      stops(-454.9f, z.x, z.y, CURB, SIDE, -.6f, 1.0f, zs, 3, 9001);
      std::vector<vec3> p;
      for (float a = z.x + 4; a < z.y; a += 38) p.push_back({-471.5f, CURB, a});
      auto n = strip(p, PIER, -3.2f, 3.2f);
      for (size_t i = 1; i < n.size(); i += 3) tie(n[i], 20, PIER, 1 << PIER);
    }
    {
      const float x = avX(A1) + 8 + 2.4f;
      float z = stZ(ST_HI);
      for (int s : {59, 42, 34, 32}) {
        float e = s == 32 ? stZ(33) : stZ(s) - stHW(s);
        stops(x, z + 2.4f, e - 2.4f, CURB, SIDE, -1.7f, 1.7f, zs, 3, 9100 + s);
        z = s == 32 ? 0 : stZ(s) + stHW(s);
      }
    }
    // Jersey: two columns of blocks, and one pavement along either edge of town
    std::vector<float> nz;
    for (float q : NJ_ST)
      for (float s : {-1.f, 1.f}) nz.push_back(q + s * (NJ_HW + 1.7f));
    const float NY = NJ_Y + CURB;
    for (int k = 0; k < 9; k++)
      for (int c = 0; c < 2; c++) {
        float a = NJ_ST[k] + NJ_HW, b = NJ_ST[k + 1] - NJ_HW;
        if (!c && k == 2) a = BR_Z + TOLL_HW;
        if (!c && k == 1) b = BR_Z - TOLL_HW;
        Poly q = c ? Poly{{NJ_AV[2] + NJ_HW, a}, {NJ_AV[1] - NJ_HW, a}, {NJ_AV[1] - NJ_HW, b}, {NJ_AV[2] + NJ_HW, b}}
                   : Poly{{NJ_AV[1] + NJ_HW, a}, {NJ_AV[0] - NJ_HW, a}, {NJ_AV[0] - NJ_HW, b}, {NJ_AV[1] + NJ_HW, b}};
        loop(q, 1.8f, 3.5f, NY, 9200 + k * 2 + c, TOWN);
      }
    for (int s = 0; s < 2; s++) {
      float x = s ? NJ_AV[0] + NJ_HW + 2 : NJ_AV[2] - NJ_HW - 1.8f, h = s ? BR_HW + 3 : 11;
      stops(x, NJ_ST[0], BR_Z - h, NY, TOWN, -1.2f, 1.2f, nz, 3, 9300 + s * 4);
      stops(x, BR_Z + h, NJ_ST[9], NY, TOWN, -1.2f, 1.2f, nz, 3, 9301 + s * 4);
    }
    crossings();
    for (int k = 0; k < (int)link.size(); k += 2)
      if (link[k].kind == CROSS && link[k].p.x < NJ_SHORE && link[k].nd >= 0 && len(gMap.node[link[k].nd].p - link[k].p) > 24) link[k].nd = link[k + 1].nd = -1;
    // the bridge, with a gap to look both ways where the ramps join
    for (float s : {-1.f, 1.f}) {
      int last = -1;
      float w0 = s > 0 ? -559 : -566, w1 = s > 0 ? -535 : -550;
      std::vector<float> xs;
      for (float x = -104; x > w1 + 6; x -= 24) xs.push_back(x);
      xs.push_back(w1 + 3);
      xs.push_back(w0 - 3);
      for (float x = w0 - 24; x > BR_X2 + 6; x -= 24) xs.push_back(x);
      xs.push_back(BR_X2 - 1);
      for (float x : xs) {
        int n = add({x, x < BR_X2 ? NY : bridgeY(x) + .17f, BR_Z + s * 11.5f});
        if (last >= 0)
          join(last, n, x == w0 - 3 ? CROSS : DECK, -.75f, .75f);
        else
          tie(n, 16, SIDE, 0);
        last = n;
      }
      tie(last, 45, TOWN, 1 << DECK);
    }
    // Central Park
    const auto &ways = Kit::East::ways();
    size_t first = node.size();
    for (auto &w : ways) {
      std::vector<vec3> p;
      int n = (int)w.p.size(), k = w.road ? 4 : 3;
      for (int i = 0; i < n; i += k) p.push_back({w.p[i].x, terrainY(w.p[i].x, w.p[i].y) + .02f, w.p[i].y});
      if ((n - 1) % k) p.push_back({w.p[n - 1].x, terrainY(w.p[n - 1].x, w.p[n - 1].y) + .02f, w.p[n - 1].y});
      bool loop_ = &w == &ways[0];
      if (loop_) p.pop_back();
      float h = w.w * .5f - .45f;
      auto o = strip(p, w.road ? DRIVE : PATH, -h, h, loop_);
      if (!loop_)
        for (int e : {o.front(), o.back()}) {
          int b = -1;
          float bd = 12;
          for (size_t i = 0; i < node.size(); i++)
            if (std::find(o.begin(), o.end(), (int)i) == o.end()) {
              float d = len(node[i].p - node[e].p);
              if (d < bd && i >= first) {
                bd = d;
                b = (int)i;
              }
            }
          if (b >= 0)
            join(e, b, PATH, -h, h);
          else
            tie(e, 9, PATH, 1 << PATH | 1 << DRIVE);
        }
    }
    // the skate block: a loop through the plaza, and ways over the closed street
    auto pl = strip({{-.5f, CURB, 10.4f},
                     {.8f, CURB, 14.4f},
                     {-1.f, CURB, 27},
                     {-1, CURB, 36},
                     {6.4f, CURB, 37.2f},
                     {7, CURB, 41},
                     {-7.4f, 1.4f, 41},
                     {-20, 1.4f, 37.4f},
                     {-34.4f, 1.4f, 36},
                     {-34.2f, CURB, 26.6f},
                     {-35.6f, CURB, 21.6f},
                     {-31, CURB, 15},
                     {-22, CURB, 14.1f},
                     {-12, CURB, 14.7f}},
                    PLAZA, -.8f, .8f, true);
    tie(pl[0], 6, PLAZA, 1 << PLAZA);
    tie(pl[12], 9, PLAZA, 1 << PLAZA);
    for (float x : {-37.f, 6.f, 30.f, 47.f}) {
      int a = nearest({x, CURB, -8.4f}, 3, 1 << PLAZA), b = nearest({x, CURB, 8.4f}, 3, 1 << PLAZA);
      if (a < 0 || b < 0) continue;
      a = split(a, {x, CURB, -8.4f});
      b = split(b, {x, CURB, 8.4f});
      join(a, b, PLAZA, -1.4f, 1.4f);
    }
    cell.assign(CX * CZ, {});
    index(0);
    corner.clear();
    own.clear();
  }
  void index(int from) {
    for (int i = from; i < (int)link.size(); i++)
      if (link[i].rev > i) {
        int last = -1;
        const Link &l = link[i];
        for (float s = 0;; s += 10) {
          int c = cellOf(l.p + l.d * std::min(s, l.len));
          if (c != last) cell[c].push_back(i);
          last = c;
          if (s >= l.len) break;
        }
      }
  }
  template <class F>
  void near(vec3 p, float r, F &&fn) const {
    int a0 = (int)((p.x - r - MAP_X0) / CELL), a1 = (int)((p.x + r - MAP_X0) / CELL), b0 = (int)((p.z - r - MAP_Z0) / CELL),
        b1 = (int)((p.z + r - MAP_Z0) / CELL);
    for (int b = std::max(0, b0); b <= std::min(CZ - 1, b1); b++)
      for (int a = std::max(0, a0); a <= std::min(CX - 1, a1); a++)
        for (int i : cell[b * CX + a]) fn(i);
  }
  // The stretch of pavement nearest to p, -1 when there is none within r. s: how far along it.
  int find(vec3 p, float r, float *s = nullptr) const {
    int b = -1;
    float bd = r, bs = 0;
    near(p, r, [&](int i) {
      const Link &l = link[i];
      float q = clampf(dot(p - l.p, l.d), 0, l.len), d = len(p - l.p - l.d * q) + (l.kind == CROSS ? 2 : 0);
      if (d < bd) {
        bd = d;
        b = i;
        bs = q;
      }
    });
    if (s) *s = bs;
    return b;
  }
};
// ---- gestures, and the things people carry -----------------------------------
// All of it works from the snapshot: NpcS::hold says what the free hand is busy with, NpcS::phone how far into it, NpcS::kit what comes along.
enum Hold {
  HD_NONE,
  HD_CALL,
  HD_TEXT,
  HD_BOOTH,
  HD_PAPER,
  HD_SMOKE,
  HD_CAMERA,
  HD_EAT,
  HD_MAP,
  HD_HAIL,
  HD_NOD,
  HD_DANCE,
  HD_DIVE,
  HD_TONGS,
  HD_POINT,
  HD_FOLD,
  HD_LIMP, HD_LEG_L, HD_LEG_R, HD_ARM_L, HD_ARM_R,
  HD_BRACE,  // both hands on the car at NpcS::pet
  HD_TRUNK,  // both hands on a wound in the belly or the ribs
  HD_FILM
};                                                                       // DIVE: rolling out of the way, NpcS::a seconds into it. DANCE: b which dance
enum KitBits { KT_UMBRELLA = 1, KT_DOG = 2, KT_PRAM = 4, KT_LEFT = 8 };  // LEFT: the right hand is loaded, so gestures use the left

// Everybody drawn lately, so that a snapshot can name its clothes even after its owner is gone.
struct Wardrobe {
  static const int N = 4096;
  std::vector<Look> l = std::vector<Look>(N);
  std::vector<float> worn = std::vector<float>(N, -100.f);
  int at = 0;
  int put(const Look &k) {
    for (int i = 0; i < N; i++) {
      at = (at + 1) % N;
      if (gTime - worn[at] > 30 || gTime < worn[at]) break;
    }
    l[at] = k;
    worn[at] = gTime;
    return at;
  }
  const Look &operator[](int i) const { return l[i & (N - 1)]; }
};  // worn: when somebody last had it on, so that a replay finds it
static Wardrobe gWardrobe;
struct DroppedBag { int slot = -1, id = 0; };
static int dropThing(Mesh o, vec3 p, quat q, float m, vec3 v) {
  const int k = gHats.at++ % HATS;
  for (auto &b : debris.b)
    if (b.mesh == DEB_HAT + k) b.on = false;
  vec3 lo{1e9f, 1e9f, 1e9f}, hi = lo * -1.f;
  for (auto &a : o.v) lo = {std::min(lo.x, a.p.x), std::min(lo.y, a.p.y), std::min(lo.z, a.p.z)}, hi = {std::max(hi.x, a.p.x), std::max(hi.y, a.p.y), std::max(hi.z, a.p.z)};
  gHats.m[k] = std::move(o), gHats.fresh[k] = true;
  const vec3 h = (hi - lo) * .5f;
  Rng &r = debris.r;
  return debris.add(DEB_HAT + k, p, q, (lo + hi) * .5f, {std::max(h.x, .012f), std::max(h.y, .012f), std::max(h.z, .012f)}, m, v * .7f + r.dir() * .3f, r.dir() * 2.5f, {1, 1, 1}, -1);
}
template <class I>
static void letGo(Look &L, I &lk, int &hold, const Skel &s, float yaw, vec3 v, DroppedBag &bag) {  // struck by a bullet or knocked down, nobody keeps hold of what he carries
  const quat q = qaxis({0, 1, 0}, -yaw);
  const bool call = hold == HD_CALL || hold == HD_TEXT;
  if (L.bag == 2 || L.bag == 3) {
    bag.slot = dropThing(heldAlone(L, 0), s.j[J_HAR] - vec3{0, .08f, 0}, q, 3, v);
    bag.id = debris.b[bag.slot].dropId = gHats.at;
    L.bag = 0;
  }
  if (L.hold || call) dropThing(heldAlone(L, call ? 1 : L.hold), s.j[J_HAL], q, .15f, v);
  if (call) hold = HD_NONE;
  L.hold = 0;
  lk = gWardrobe.put(L);
}
template <class I>
static void dropHat(Look &L, I &lk, vec3 p, float yaw, vec3 v) {  // caps, brims and helmets fly off whoever is knocked down; hoods and beanies hold
  if (L.hatT != 2 && L.hatT != 3 && L.hatT != 4 && L.hatT != 6 && L.hatT != 7) return;
  const int k = gHats.at++ % HATS;
  for (auto &b : debris.b)
    if (b.mesh == DEB_HAT + k) b.on = false;
  gHats.m[k] = hatAlone(L);
  gHats.fresh[k] = true;
  L.hatT = 0;
  lk = gWardrobe.put(L);
  Rng &r = debris.r;
  debris.add(DEB_HAT + k, p + vec3{0, 1.62f * L.scale, 0}, qaxis({0, 1, 0}, -yaw), {0, .10f, 0}, {.12f, .055f, .10f}, .15f, v * .8f + r.dir() * .7f + vec3{0, 1.3f, 0}, r.dir() * 5.f, {1, 1, 1}, -1);
}

// Somebody a long way off: a coat, four sticks and a hat, a third of the work of drawPerson's coarsest level.
static void drawFar(MB &b, const Skel &s, const Look &L) {
  const vec3 *j = s.j;
  const vec3 up = norm(j[J_CHEST] - j[J_PELVIS]), hr = norm(j[J_HIPR] - j[J_HIPL]), sr = norm(j[J_SHR] - j[J_SHL]), f = norm(cross(up, hr)),
             T = L.top * std::min(1.f, .62f / std::max(L.top.x, std::max(L.top.y, L.top.z)));
  const float w = L.bulk * (L.topT == 0 ? 1 : 1.1f);
  const bool longs = L.topT == 3 || L.skirt, bare = L.wear & WR_SHORTS;
  vec3 lo = j[J_PELVIS] - up * (longs ? .50f : .14f), c = L.wear & WR_VEST ? vec3{.80f, .30f, .04f} : T, leg = L.skirt ? L.trim : L.pants,
       arm = L.topT == 0 && !L.longS ? L.skin : T;
  Ring r[] = {{lo, f * (.13f * w), hr * (.185f * w), L.skirt ? L.pants : c * .85f, M_CLOTH},
              {j[J_PELVIS] + up * .13f, f * (.115f * w), hr * (.165f * w), c, M_CLOTH},
              {j[J_CHEST] + up * .02f, f * (.125f * w), sr * (.20f * w), c, M_CLOTH},
              {j[J_NECK] - up * .01f, f * .055f, sr * .075f, c * .9f, M_CLOTH}};
  b.loft(r, 4, 5);
  for (int q = 0; q < 2; q++) {
    int h = q ? J_HIPR : J_HIPL, a = q ? J_SHR : J_SHL;
    b.st = S(leg, M_CLOTH, .9f);
    b.cyl(j[h], j[h + 1], .085f, .068f, 4, false);
    b.st = S(bare ? L.skin : leg, M_CLOTH, .9f);
    b.cyl(j[h + 1], j[h + 2], .066f, .054f, 4, false);
    b.st = S(L.shoe, M_CLOTH, .7f);
    b.cyl(j[h + 2] - vec3{0, .035f, 0}, j[q ? J_TOER : J_TOEL], .050f, .030f, 3, false);
    b.st = S(T, M_CLOTH, .9f);
    b.cyl(j[a], j[a + 1], .056f * w, .050f * w, 3, false);
    b.st = S(arm, M_CLOTH, .9f);
    b.cyl(j[a + 1], j[a + 2], .048f, .036f, 3, false);
  }
  vec3 fw = norm(j[J_LOOK] - j[J_HEAD]);
  b.st = S(L.skin, M_SKIN, .55f);
  b.ball(j[J_HEAD] + fw * .012f, {.088f, .122f, .088f}, 5, 4);
  b.st = S(L.hatT ? L.hat : L.hair, M_CLOTH, .9f);
  b.ball(j[J_HEAD] - fw * .025f + vec3{0, .045f, 0}, {.098f, .100f, .098f}, 5, 3);
  if (L.bag == 1) {
    b.st = S(L.bagC, M_CLOTH, .9f);
    b.box(j[J_CHEST] - f * .19f - up * .06f, {.09f, .19f, .09f});
  }
}
static vec3 petCoat(int id) {
  static const unsigned c[] = {0x8a5c34, 0x2a2420, 0xb09468, 0xc8bca8, 0x5a4030, 0xa8743c};
  return rgb(c[(unsigned)id % 6]);
}
static float petSize(int id) {
  static const float s[] = {1.f, .92f, .55f, .62f, 1.12f, .5f};
  return s[(unsigned)id * 7 % 6];
}

// As in PR 5 the recorded pose drives the expression. No timers in draw(), including photo and replay.
static void balanceFace(Bodies::Face &face, const gridlock_BalanceCue &c, float now) {
  const auto weights=bloodCall<grid_balance_face>(&c,now,face.w[Bodies::MO_BLINK],face.w[Bodies::MO_PAIN]);
  face.w[Bodies::MO_BLINK]=weights.blink;
  face.w[Bodies::MO_PAIN]=weights.pain;
}
static Bodies::Face expressionOf(const NpcS &o, float t, const Skel *pose = nullptr) {
  static_assert(PK_NONE == 0 && PK_RAGDOLL == 1 && PK_COWER == 2 && PK_AIM == 4 && PK_PUNCH == 5 && PK_SIT == 6 && PK_HANDSUP == 8 && PK_FALLEN == 9);
  static_assert(Bodies::MO_FEAR == 0 && Bodies::MO_PAIN == 1 && Bodies::MO_ANGER == 2 && Bodies::MO_DEAD == 3 &&
                Bodies::MO_BLINK == 4 && Bodies::MO_TALK == 5 && Bodies::MO_N == 6);
  auto hand = [&](int joint) -> gridlock_DynamicsVec {
    if (!pose) return {};
    const vec3 p = pose->j[joint];
    return {p.x, p.y, p.z};
  };
  const gridlock_PedExpression input{static_cast<uint32_t>(o.id), o.pose, o.hold, t, o.b, o.react, o.talk, o.gaze, o.phone, o.yaw,
                                     hand(J_HAL), hand(J_HAR), pose != nullptr, (o.kit & KT_LEFT) != 0};
  const auto f = bloodCall<grid_ped_expression>(&input);
  Bodies::Face face{{f.fear, f.pain, f.anger, f.dead, f.blink, f.talk}, f.glance, f.lift, {f.target.x, f.target.y, f.target.z}, f.focus};
  if (o.balance.zone) balanceFace(face,o.balance,t);
  const float strain=std::max({face.w[Bodies::MO_FEAR],face.w[Bodies::MO_PAIN],face.w[Bodies::MO_DEAD],face.w[Bodies::MO_ANGER]});
  face.cue=bloodCall<grid_portrait_cue>(t,int(o.id),f.talk,std::max(o.cheer,o.clap),strain,o.gaze);
  return face;
}
static Skel pedestrianClip(const NpcS &n, const Look &L, const Snap &s, vec3 *axis=nullptr) {
  if (n.hold == HD_DIVE) return clipSkel(n.p, n.yaw, CL_ROLL, n.a, L);
  if (n.pose == PK_SIT && n.a < .98f) {
    vec3 f = yawDir(n.yaw), g = n.p + f * ((n.b < 0 ? -.55f : .55f) * (1 - n.a));
    g.y = std::max(W.ground(g.x, g.z, n.p.y + .05f).y, n.p.y - .52f);
    return blendSkel(walkSkel(g, n.yaw, n.phase, 0, 0, 0, false, L, 0), walkSkel(n.p, n.yaw, n.phase, 0, 0, 0, true, L, 0), smooth(0, 1, n.a));
  }
  Skel k = npcSkel(n, L, s, axis);
  if (n.pose == PK_SIT)
    for (int h : {(int)J_HIPL, (int)J_HIPR})
      if (float g = W.ground(k.j[h + 2].x, k.j[h + 2].z, n.p.y).y + .085f - k.j[h + 2].y; g > .005f && g < .5f) {
        for (int q : {h + 2, (int)(h == J_HIPL ? J_TOEL : J_TOER), (int)(h == J_HIPL ? J_SOL : J_SOR)}) k.j[q].y += g;
        k.j[h + 1] = ik2(k.j[h], k.j[h + 2], THIGH * L.scale, SHIN * L.scale, yawDir(n.yaw) + vec3{0, .3f, 0});
      }  // feet up on a step
  const bool pierIdle = L.fem && L.suit == Bodies::SU_PIER && n.pose == PK_NONE;
  const bool nearGround = dot(n.p - hero.p, n.p - hero.p) < 28 * 28;
  if (!pierIdle && nearGround && n.pose != PK_RAGDOLL && n.pose != PK_FALLEN && n.pose != PK_COWER && n.pose != PK_PUNCH && n.pose != PK_SIT && n.pose != PK_DRIVE && n.pose != PK_ENTER)
    footing(k, n.p.y, yawDir(n.yaw));
  if (fabsf(n.push) + fabsf(n.bank) > .01f && (n.pose == PK_NONE || n.pose == PK_RUN)) {  // setting off he leans ahead of his feet, stopping he hangs back, in a bend he leans in
    const vec3 F = yawDir(n.yaw), R_{-F.z, 0, F.x}, at = k.j[J_PELVIS];
    const quat q = qmul(qaxis(F, n.bank * .8f), qaxis(R_, -.17f * n.push));
    for (int i : {J_CHEST, J_NECK, J_HEAD, J_LOOK, J_SHL, J_SHR, J_ELL, J_ELR, J_HAL, J_HAR, J_PML, J_PMR}) k.j[i] = at + qrot(q, k.j[i] - at);
    k.j[J_LOOK] = k.j[J_HEAD] + norm(lerp(norm(k.j[J_LOOK] - k.j[J_HEAD]), F, .5f)) * len(k.j[J_LOOK] - k.j[J_HEAD]);  // the eyes stay on the way
  }
  if (n.pose == PK_RAGDOLL || n.pose == PK_FALLEN || n.pose == PK_COWER || n.pose == PK_PUNCH || n.pose == PK_HANDSUP || n.pose == PK_AIM) return k;
  static_assert(HD_CALL == 1 && HD_TEXT == 2 && HD_BOOTH == 3 && HD_PAPER == 4 && HD_SMOKE == 5 && HD_CAMERA == 6 && HD_EAT == 7 && HD_MAP == 8);
  static_assert(HD_HAIL == 9 && HD_NOD == 10 && HD_DANCE == 11 && HD_TONGS == 13 && HD_POINT == 14 && HD_FOLD == 15 && HD_LIMP == 16);
  static_assert(HD_LEG_L == 17 && HD_LEG_R == 18 && HD_ARM_L == 19 && HD_ARM_R == 20 && HD_BRACE == 21 && HD_TRUNK == 22);
  static_assert(KT_UMBRELLA == 1 && KT_DOG == 2 && KT_PRAM == 4 && KT_LEFT == 8);
  const float w = bloodCall<grid_balance_gesture>(&n.balance,s.t,n.hold,n.phone);
  auto point = [](vec3 p) -> gridlock_DynamicsVec { return {p.x, p.y, p.z}; };
  const gridlock_PedGesture frame{
      point(n.p), point(n.pet), point(k.j[J_CHEST]), point(k.j[J_HEAD]), point(k.j[J_LOOK] - k.j[J_HEAD]),
      L.scale, s.t, n.yaw, n.gaze, w, n.talk, n.clap, n.cheer, n.react, n.phase, n.speed, n.b,
      n.id, n.hold, n.kit, L.hold != 0, n.pose == PK_SIT};
  // Keep the original gaze and upper-body anchors when adding the recorded limp.
  if (w > .01f && (n.hold == HD_LEG_L || n.hold == HD_LEG_R || n.hold == HD_LIMP)) {
    const bool left = n.hold == HD_LIMP ? (n.kit & KT_LEFT) != 0 : n.hold == HD_LEG_L;
    const float go = w * smooth(.15f, .5f, n.speed);
    if (go > 0) k = blendSkel(k, hurtSkel(n.p, n.yaw, n.phase, left, L), go);
  }
  auto pose = __builtin_bit_cast(gridlock_PedSkeleton, k);
  bloodCall<grid_ped_gestures>(&pose, &frame);
  if (pierIdle) bloodCall<grid_ped_pier_stance>(&pose, &frame);
  k = __builtin_bit_cast(Skel, pose);
  if (pierIdle && nearGround) footing(k, n.p.y, yawDir(n.yaw));
  return k;
}

// The same compact cue travels with the actor, the hit test and the replay.
// Incoming impulses are world vectors. Keep the impact in body space even
// if the actor turns while recovering.
static_assert(sizeof(gridlock_BalanceCue)==20);
static_assert(PK_RUN==3 && HD_DIVE==12);
static void recordBalance(NpcS &o, const gridlock_BalanceCue &c, float now) {
  if (!c.zone) return;
  const auto frame=bloodCall<grid_balance_snapshot>(&c,now,o.react);
  o.balance=frame.cue;
  o.react=frame.react;
}

// The native world owns ground, building and car queries. Blood defines
// the query geometry and accepts or rejects the step as a single unit.
static float balanceSpace(gridlock_BalanceCue &c, const gridlock_BalanceProbe &q, float stun) {
  if (!q.range) return stun;
  const auto d=__builtin_bit_cast(vec3,q.direction);
  const auto low=__builtin_bit_cast(vec3,q.lower), high=__builtin_bit_cast(vec3,q.upper);
  const float floorY=W.ground(q.ground.x,q.ground.z,q.ground.y).y;
  return bloodCall<grid_balance_clear>(&c,&q,floorY,W.ray(low,d,q.range,true),carsRay(low,d,q.range),
                                       W.ray(high,d,q.range,true),carsRay(high,d,q.range),stun);
}

static Skel personSkel(const NpcS &n, const Look &L, const Snap &s, vec3 *axis=nullptr) {
  Skel k=pedestrianClip(n,L,s,axis);
  if (n.balance.zone) {
    auto pose=__builtin_bit_cast(gridlock_PedSkeleton,k);
    const auto bore=__builtin_bit_cast(gridlock_DynamicsVec,axis ? *axis : vec3{});
    const auto result=bloodCall<grid_balance_ped_pose>(&pose,&n.balance,s.t,n.yaw,L.scale,n.speed,L.fem,n.pose,n.hold,n.item,&bore);
    if (axis) *axis=__builtin_bit_cast(vec3,result);
    k=__builtin_bit_cast(Skel,pose);
  }
  if (s.delivery.carry && n.id==s.delivery.actor) {
    auto pose=__builtin_bit_cast(gridlock_PedSkeleton,k);
    auto dp=__builtin_bit_cast(gridlock_DynamicsVec,n.p), df=__builtin_bit_cast(gridlock_DynamicsVec,yawDir(n.yaw));
    bloodCall<grid_deli_pose>(&pose,&dp,&df,L.scale);
    k=__builtin_bit_cast(Skel,pose);
  }
  // Preserve physics-driven joints, prop contacts and authored interactions.
  const bool freePose=n.pose==PK_NONE || n.pose==PK_RUN || n.pose==PK_SIT ||
                      n.pose==PK_COWER || n.pose==PK_HANDSUP || n.pose==PK_FALLEN;
  if (freePose && !n.hold && !n.kit && !L.hold && L.fem && L.suit==Bodies::SU_PIER && !gBodies.beachParts.empty()) {
    auto pose=__builtin_bit_cast(gridlock_PedSkeleton,k);
    bloodCall<grid_pier_retarget>(&pose,Bodies::bones(gBodies.beach),B_N,int(n.pose),float(n.a));
    if (n.pose==PK_NONE && !n.balance.zone && !(s.delivery.carry && n.id==s.delivery.actor)) {
      bloodCall<grid_portrait_rest>(&pose,s.t,int(n.id),n.yaw,n.speed,std::max({n.react,n.clap,n.cheer}));
      bloodCall<grid_portrait_stride>(&pose,s.t,n.speed,n.yaw,n.gaze,n.talk,std::max({n.react,n.clap,n.cheer}));
    }
    k=__builtin_bit_cast(Skel,pose);
  }
  return k;
}

static void dog(MB &b, const NpcS &n, bool fine) {
  const int id = n.id;
  const float s = petSize(id), ph = n.petPh;
  const vec3 c = petCoat(id), dk = c * .7f;
  const bool small = s < .7f;
  b.X = mAt(n.pet, n.petYaw) * mQuat({0, 0, 0, 1});
  for (int k = 0; k < 12; k++) b.X.m[k] *= s;
  auto G = [&](float x, float y, float h, float w, vec3 col) { return Ring{{x, y, 0}, {0, h, 0}, {0, 0, w}, col, M_CLOTH, .9f}; };
  const int seg = fine ? 9 : 5;
  float bob = .008f * sinf(ph * 2), nod = .02f * sinf(ph);
  Ring body[] = {G(-.33f, .46f + bob, .03f, .04f, dk),  G(-.29f, .455f + bob, .085f, .075f, c), G(-.10f, .45f + bob, .09f, .085f, c),
                 G(.12f, .445f - bob, .115f, .095f, c), G(.26f, .475f - bob, .095f, .080f, c),  G(.36f, .56f - bob + nod * .4f, .070f, .055f, c)};
  b.loft(body, 6, seg);
  float hy = .64f - bob + nod;
  Ring head[] = {G(.34f, hy, .05f, .05f, c), G(.40f, hy + .01f, .072f, .064f, c), G(.47f, hy, .062f, .055f, c),
                 G(.51f, hy - .025f, .036f, .036f, small ? c : dk), G(.60f, hy - .035f, .028f, .028f, dk)};
  b.loft(head, 5, seg);
  if (fine) {
    b.st = S(0x141210, M_PLAIN, .3f);
    b.ball({.61f, hy - .02f, 0}, {.014f, .012f, .014f}, 6, 4);
    for (float z : {-.036f, .036f}) b.ball({.485f, hy + .03f, z}, {.009f, .009f, .007f}, 5, 4);
  }
  for (float z : {-1.f, 1.f}) {
    b.st = S(dk, M_CLOTH, .9f);
    vec3 r{.39f, hy + .06f, z * .045f};
    if (id & 1)
      b.quad(r, r + vec3{.05f, 0, z * .012f}, r + vec3{.035f, -.10f, z * .035f}, r + vec3{-.01f, -.08f, z * .03f});
    else
      b.cyl(r - vec3{0, .02f, 0}, r + vec3{-.012f, .075f, z * .012f}, .024f, .003f, 4, false);
  }
  for (int q = 0; q < 4; q++) {
    bool front = q < 2;
    float z = q & 1 ? .055f : -.055f, a = ph + (q == 0 || q == 3 ? 0 : PI), x = front ? .23f : -.24f, sw = sinf(a) * .11f, up = std::max(0.f, cosf(a)) * .05f;
    b.st = S(c * .92f, M_CLOTH, .9f);
    vec3 h{x, .42f, z}, f{x + sw, .02f + up, z}, k{x + sw * .5f + (front ? .015f : -.045f), .22f + up * .5f, z};
    b.cyl(h, k, .042f, .026f, fine ? 6 : 4, false);
    b.cyl(k, f, .026f, .018f, fine ? 6 : 4, false);
    if (fine) b.box(f + vec3{.012f, -.005f, 0}, {.028f, .014f, .019f});
  }
  b.st = S(c, M_CLOTH, .9f);
  float wag = sinf(ph * .9f + n.phase * 3) * .06f;
  b.cyl({-.32f, .49f, 0}, {-.46f, .60f, wag}, .022f, .010f, 5, false);
  b.st = S(0xa02a20, M_CLOTH, .6f);
  b.cyl({.315f, .53f, 0}, {.345f, .57f, 0}, .078f, .072f, 8, false);
  b.X = mat4();
}
static void leash(MB &b, vec3 a, vec3 c) {
  b.st = S(0x7a2420, M_CLOTH, .7f);
  vec3 p = a;
  const float L = len(c - a), sag = std::max(0.f, 1.35f - L) * .3f + .03f;
  for (int i = 1; i <= 5; i++) {
    float t = i / 5.f;
    vec3 q = lerp(a, c, t) - vec3{0, sag * 4 * t * (1 - t), 0};
    b.cyl(p, q, .006f, .006f, 3, false);
    p = q;
  }
}

// What n has in his hands. k is his skeleton after personSkel.
static void carry(MB &b, const NpcS &n, const Look &L, const Skel &k, const Snap &s, bool fine, vec3 eye) {
  const vec3 F = yawDir(n.yaw), U{0, 1, 0}, Rt{-F.z, 0, F.x}, *j = k.j;
  const bool left = n.kit & KT_LEFT;
  const int ha = left ? J_HAL : J_HAR;
  const float S0 = left ? -1.f : 1.f;
  const bool up = n.pose == PK_NONE || n.pose == PK_SIT;
  if (n.phone > .5f && up) switch (n.hold) {
      case HD_CALL:
      case HD_BOOTH: {
        vec3 h = j[ha], fc = Rt * -S0, d = norm(U * .95f - F * .30f);
        mat4 X = b.X;
        b.X = mTrans(h + d * .05f + fc * .035f) * mQuat(qbasis(d, fc));
        if (n.hold == HD_BOOTH) {
          b.st = S(0x101112, M_RUBBER, .5f);
          b.cyl({-.10f, 0, 0}, {.10f, 0, 0}, .014f, .014f, 6);
          for (float x : {-.10f, .10f}) b.cyl({x, 0, 0}, {x, .028f, 0}, .030f, .030f, 8);
          b.X = X;
          vec3 a = h - d * .05f, c = n.p + F * .52f + U * 1.30f;
          b.st = S(0x9aa0a4, M_METAL, .35f, 0, .8f);
          vec3 p = a;
          for (int i = 1; i <= 5; i++) {
            float t = i / 5.f;
            vec3 q = lerp(a, c, t) - U * (.30f * 4 * t * (1 - t) * .5f);
            b.cyl(p, q, .007f, .007f, 4, false);
            p = q;
          }
        } else {
          b.st = S(0x9aa2ac, M_METAL, .35f, 0, .5f);
          b.box({0, 0, 0}, {.048f, .009f, .022f});
          b.X = X;
        }
        break;
      }
      case HD_TEXT: {
        vec3 c = j[ha] + F * .05f + U * .035f, d = norm(U * .75f + F * .65f), f = norm(U * .65f - F * .75f);
        mat4 X = b.X;
        b.X = mTrans(c) * mQuat(qbasis(d, f));
        b.st = S(0x5a6474, M_METAL, .35f, 0, .5f);
        b.box({0, 0, 0}, {.048f, .009f, .022f});
        b.st = S(0x8fd0f0, M_GLOW, .4f, .05f);
        b.box({.020f, .0098f, 0}, {.018f, .001f, .015f});
        b.X = X;
        break;
      }
      case HD_SMOKE: {
        vec3 c = j[ha] + F * .07f + U * .02f;
        b.st = S(0xf0ece2, M_PLAIN, .7f);
        b.cyl(c, c + F * .05f, .0042f, .0042f, 4);
        b.st = S(0xff6a20, M_GLOW, .5f, 1.2f);
        b.cyl(c + F * .05f, c + F * .056f, .0045f, .004f, 4);
        break;
      }
      case HD_EAT: {
        vec3 c = j[ha] + F * .05f + U * .045f;
        b.st = S(0xc8904c, M_PLAIN, .8f);
        for (float z : {-.018f, .018f}) b.cyl(c - Rt * .065f + F * z, c + Rt * .065f + F * z, .020f, .020f, 6);
        b.st = S(0x9a3a20, M_PLAIN, .4f);
        b.cyl(c - Rt * .080f + U * .014f, c + Rt * .080f + U * .014f, .015f, .015f, 6);
        b.st = S(0xe0b020, M_PLAIN, .4f);
        b.cyl(c - Rt * .060f + U * .029f, c + Rt * .060f + U * .029f, .004f, .004f, 4);
        break;
      }
      case HD_FILM: {
        const auto a = __builtin_bit_cast(mesh_V3, j[J_HAL]), d = __builtin_bit_cast(mesh_V3, j[J_HAR]);
        NightMesh::put<grid_placed_filmPhone>(b, 0, &a, &d, n.yaw);
        break;
      }
      case HD_CAMERA: {
        vec3 c = (j[J_HAL] + j[J_HAR]) * .5f;
        c = lerp(c, j[J_HEAD] + F * .17f, .6f);
        mat4 X = b.X;
        b.X = mTrans(c) * mQuat(qbasis(F, U));
        b.st = S(0x202226, M_PLAIN, .4f);
        b.box({0, 0, 0}, {.030f, .040f, .065f});
        b.st = S(0xb8bcc0, M_METAL, .3f, 0, .7f);
        b.cyl({.03f, 0, 0}, {.065f, 0, 0}, .028f, .026f, 8);
        float u = fmodf(s.t * .29f + n.id * .43f, 1.f);
        if (u < .02f) {
          b.st = S(0xffffff, M_GLOW, .5f, 9);
          b.box({.034f, .032f, .04f}, {.006f, .02f, .03f});
        }
        b.X = X;
        break;
      }
      case HD_PAPER:
      case HD_MAP: {
        bool map = n.hold == HD_MAP;
        vec3 a = j[J_HAL], c = j[J_HAR];
        if (len(c - a) < .3f) {
          a = lerp(a, c, .5f) - Rt * .24f;
          c = a + Rt * .48f;
        }
        vec3 m = (a + c) * .5f + F * .07f, u = norm(U * .9f + F * .40f) * (map ? .20f : .29f), lo = u * -.62f;
        a += u * .1f;
        c += u * .1f;
        m += u * .1f;
        for (int q = 0; q < 2; q++) {
          vec3 e = q ? c + Rt * .07f : a - Rt * .07f;
          b.st = S(map ? 0xd8dcb0 : 0xd6d0c0, M_PLAIN, .9f);
          if (q)
            b.quad(m + lo, e + lo, e + u, m + u);
          else
            b.quad(e + lo, m + lo, m + u, e + u);
          if (fine) {
            vec3 nn = norm(cross(q ? e - m : m - e, u));
            b.st = S(map ? 0x5a9a6a : 0x5a5850, M_PLAIN, .9f);
            for (float sd : {-1.f, 1.f})
              for (int i = 0; i < 6; i++) {
                float v0 = -.52f + i * .235f, x0 = .10f + .12f * ((i * 7 + n.id) % 3);
                vec3 o = nn * (.004f * sd), g0 = lerp(m, e, x0) + u * v0 + o, g1 = lerp(m, e, .92f) + u * v0 + o, h = u * (i == 5 ? .16f : .06f);
                if ((dot(nn, F) * sd > 0) == (q == 1))
                  b.quad(g0, g1, g1 + h, g0 + h);
                else
                  b.quad(g1, g0, g0 + h, g1 + h);
              }
          }
        }
        break;
      }
      case HD_TONGS: {
        vec3 c = j[J_HAR] + F * .04f;
        b.st = S(0xc0c4c8, M_METAL, .3f, 0, .9f);
        for (float z : {-.012f, .012f}) b.cyl(c, c + F * .20f - U * .06f + Rt * z, .005f, .005f, 4, false);
        break;
      }
      default:
        break;
    }
  if (n.kit & KT_UMBRELLA && up) {  // eight ribs, tipped a little forward
    static const unsigned col[] = {0x17181c, 0x17181c, 0x1c2438, 0x6a1a20, 0x1f3a2c, 0xc8a020, 0x24407a, 0x2a2a2e};
    vec3 ax = norm(U + F * .12f), h = j[ha] - ax * .10f, t = h + ax * .92f;
    if (t.y < j[J_HEAD].y + .30f) t = t + ax * (j[J_HEAD].y + .30f - t.y);
    b.st = S(0x9a9ea2, M_METAL, .3f, 0, .8f);
    b.cyl(h, t + ax * .05f, .007f, .006f, 5, false);
    b.st = S(0x2a1a12, M_WOOD, .5f);
    b.cyl(h, h + ax * .10f, .013f, .013f, 6);
    vec3 e = norm(cross(ax, F)), f = cross(e, ax);
    b.st = S(col[(unsigned)n.id * 5 % 8], M_CLOTH, .55f);
    const int N = fine ? 8 : 6;
    for (int i = 0; i < N; i++) {
      float p = TAU * i / N, q = TAU * (i + 1) / N;
      auto R0 = [&](float a, float r, float d) { return t + (e * cosf(a) + f * sinf(a)) * r - ax * d; };
      vec3 a0 = R0(p, .32f, .05f), a1 = R0(q, .32f, .05f), c0 = R0(p, .56f, .19f), c1 = R0(q, .56f, .19f);
      uint32_t v = b.vert(t, ax, {0, 0});
      b.vert(a0, a0 - h, {0, 0});
      b.vert(a1, a1 - h, {0, 0});
      b.tri(v, v + 2, v + 1);
      b.quad(a0, a1, c1, c0);
    }
  }
  if (n.kit & KT_PRAM && up) {
    static const unsigned col[] = {0x24407a, 0x6a1a20, 0x2f4a3a, 0x26262c};
    mat4 X = b.X;
    b.X = mAt(n.p, n.yaw);
    vec3 c = rgb(col[(unsigned)n.id % 4]);
    b.st = S(c, M_CLOTH, .8f);
    b.roundBox({.88f, .56f, 0}, {.34f, .13f, .20f}, .05f);
    Ring hood[] = {{{.60f, .72f, 0}, {.04f, .26f, 0}, {0, 0, .21f}, c, M_CLOTH, .8f},
                   {{.74f, .74f, 0}, {.10f, .24f, 0}, {0, 0, .21f}, c * .9f, M_CLOTH, .8f},
                   {{.86f, .70f, 0}, {.12f, .14f, 0}, {0, 0, .21f}, c * .8f, M_CLOTH, .8f}};
    b.loft(hood, 3, 8);
    b.st = S(0xb8bcc0, M_METAL, .3f, 0, .8f);
    for (float z : {-.17f, .17f}) {
      b.cyl({.46f, 1.0f, z}, {.70f, .50f, z}, .010f, .010f, 5, false);
      b.cyl({.70f, .46f, z}, {1.12f, .13f, z}, .009f, .009f, 5, false);
      b.cyl({1.04f, .46f, z}, {.62f, .13f, z}, .009f, .009f, 5, false);
    }
    b.cyl({.46f, 1.0f, -.20f}, {.46f, 1.0f, .20f}, .013f, .013f, 6);
    b.st = S(0x18181a, M_RUBBER, .8f);
    for (float x : {.62f, 1.12f})
      for (float z : {-.19f, .19f}) b.cyl({x, .12f, z - .015f}, {x, .12f, z + .015f}, .12f, .12f, fine ? 14 : 9);
    b.X = X;
  }
  if (n.kit & KT_DOG && n.pose != PK_RAGDOLL && n.pose != PK_FALLEN) {
    const float z = petSize(n.id);
    if (!bloodCall<grid_cam_loose>(len(n.pet + vec3{0,.45f*z,0} - eye),.62f*z)) return;
    dog(b, n, fine);
    if (fine) {
      leash(b, j[J_HAL], n.pet + yawDir(n.petYaw) * (.33f * z) + vec3{0, .60f * z, 0});
    }
  }
  (void)L;
}

static void pigeon(MB &b, const BirdS &q, int i, bool fine) {
  bool pale = i % 5 == 0;
  vec3 c = pale         ? rgb(0xd8d2c8)
           : i % 3 == 0 ? rgb(0x8a8f98)
                        : rgb(0x6d747e),
       dk = pale ? rgb(0x9a7a66) : rgb(0x363c46), nk = pale ? rgb(0xb8a494) : rgb(0x3d6a5e);
  float fl = q.fly, pk = q.peck * (1 - fl), walk = sinf(q.flap) * .012f * (1 - fl);
  b.X = mAt(q.p + vec3{0, .095f, 0}, q.yaw) * mQuat(qaxis({0, 0, 1}, lerp(.30f - pk * .98f, .05f, fl)));
  auto G = [&](float x, float y, float h, float w, vec3 col) { return Ring{{x, y, 0}, {0, h, 0}, {0, 0, w}, col, M_CLOTH, .8f}; };
  Ring body[] = {G(-.200f, .004f, .004f, .030f + .035f * fl, dk),
                 G(-.125f, .006f, .013f, .032f, dk),
                 G(-.080f, .006f, .038f, .042f, c),
                 G(-.01f, .004f, .058f, .058f, c),
                 G(.045f, .014f, .054f, .050f, c),
                 G(.075f, .026f, .036f, .036f, c)};
  b.loft(body, 6, fine ? 9 : 5);
  vec3 hd = vec3{.092f + walk + pk * .030f, .096f - pk * .040f, 0};
  Ring neck[] = {{{.040f, .024f, 0}, {.024f, .036f, 0}, {0, 0, .044f}, c, M_CLOTH, .6f},
                 {{.070f + pk * .008f, .054f - pk * .008f, 0}, {.027f, .010f, 0}, {0, 0, .034f}, nk, M_CLOTH, .45f},
                 {hd - vec3{.007f, .016f, 0}, {.020f, .004f, 0}, {0, 0, .021f}, nk * 1.1f, M_CLOTH, .45f}};
  b.loft(neck, 3, fine ? 9 : 5);
  b.st = S(dk * 1.15f, M_CLOTH, .7f);
  b.ball(hd, {.026f, .022f, .020f}, fine ? 9 : 5, fine ? 6 : 4);
  if (fine) {
    b.st = S(0x2a2624, M_PLAIN, .5f);
    b.cyl(hd + vec3{.018f, -.003f, 0}, hd + vec3{.043f, -.011f, 0}, .007f, .002f, 5);
    b.st = S(0xe8842a, M_PLAIN, .3f);
    for (float s : {-.017f, .017f}) b.ball(hd + vec3{.008f, .004f, s}, {.004f, .004f, .003f}, 5, 4);
  }
  if (fl > .06f) {
    float a = sinf(q.flap) * .95f * fl + .15f, a2 = a + sinf(q.flap - .9f) * .5f * fl;
    for (float s : {-1.f, 1.f}) {
      auto P = [&](float x, float l1, float l2) { return vec3{x, .036f + sinf(a) * l1 + sinf(a2) * l2, s * (.03f + cosf(a) * l1 + cosf(a2) * l2)}; };
      // Rounded leading edge, swept primaries and a tapered wrist.
      auto section=[&](float span,float x,float chord,float thick,vec3 tone) {
        float bend=s*(span<.13f?a:a2);
        return Ring{P(x,std::min(span,.13f)*fl,std::max(0.f,span-.13f)*fl),
                    {s*chord,0,0},{0,thick*cosf(bend),-thick*sinf(bend)},tone,M_CLOTH,.8f};
      };
      Ring wing[]={section(0,-.013f,.058f,.014f,c),section(.074f,-.008f,.077f,.012f,c),
                   section(.135f,-.003f,.075f,.010f,c*.91f),section(.215f,-.009f,.064f,.007f,dk*1.25f),
                   section(.270f,-.019f,.044f,.004f,dk),section(.296f,-.027f,.021f,.003f,dk),
                   section(.303f,-.030f,.004f,.001f,dk)};
      b.loft(wing,7,fine && !R.lite?8:4);
    }
  } else
    for (float s : {-1.f, 1.f}) {
      Ring wing[] = {{{.035f, .016f, s * .043f}, {0, .026f, 0}, {0, 0, .010f}, c * .95f},
                     {{-.03f, .018f, s * .047f}, {0, .032f, 0}, {0, 0, .012f}, c * .9f},
                     {{-.075f, .014f, s * .040f}, {0, .024f, 0}, {0, 0, .010f}, dk},
                     {{-.165f, .010f, s * .014f}, {0, .007f, 0}, {0, 0, .005f}, dk}};
      b.loft(wing, 4, fine ? 6 : 4);
    }
  b.X = mAt(q.p, q.yaw);
  b.st = S(0xc4604a, M_PLAIN, .6f);
  if (fl < .5f && fine)
    for (float s : {-1.f, 1.f}) {
      float st = s * sinf(q.flap * .5f) * .028f;
      b.cyl({.005f, .075f, s * .020f}, {.012f + st, .006f, s * .022f}, .0045f, .0035f, 5, false);
      b.box({.026f + st, .004f, s * .022f}, {.018f, .003f, .009f});
    }
  b.X = mat4();
}

static void lawHit(int i, vec3 at, vec3 dv, float dmg, bool bullet, int zone, const Skel *observed);
struct Life {
  enum Mode {
    M_WALK,
    M_GO,
    M_ACT,
    M_SIT,
    M_STAND,
    M_FLEE,
    M_COWER,
    M_GAWK,
    M_FIGHT,
    M_DIVE,
    M_DOWN,
    M_CHASE,
    M_HANDS,
    M_PUPPET
  };  // GO: heading for a spot to do something; ACT: doing it. STAND: has a place of his own. CHASE: after the car that was taken from him. PUPPET: another
      // module moves this one
  enum Act {
    AC_NONE,
    AC_SHOP,
    AC_TEXT,
    AC_CALL,
    AC_BOOTH,
    AC_SMOKE,
    AC_PAPER,
    AC_PHOTO,
    AC_CHAT,
    AC_HAIL,
    AC_BUY,
    AC_VEND,
    AC_BUS,
    AC_NOD,
    AC_DANCE,
    AC_WATCH,
    AC_COPS,
    AC_MAP,
    AC_REST,
    AC_FILM
  };
  struct Npc {
    uint32_t voiceRole = 0;  // civilian, officer, armed crew
    gridlock_EmergencyVoice emergency{};
    float braceT = 0;
    int braceCar = -1;  // holding on to this car after a bump
    bool thief = false;  // runs with somebody else's purse
    DroppedBag droppedBag;
    int town = -1;       // which of the small map's ten
    int foe = -1;        // fights this passer-by instead of the player
    bool guest = false;  // keeps the seat he was given until something happens (interiors.h)
    bool nightOwl = false;  // chosen on arrival, stable for this person's lifetime
    bool retail = false;    // a shop counter, not a hotel or dispatch desk
    gridlock_CounterVoice counter{};
    bool clerk = false;  // sells across a counter, with empty hands
    bool on = false;
    int id = 0;
    vec3 p, v;
    float yaw = 0, want = 1.3f, sp = 0, phase = 0, react = 0, sayT = 0;
    const char *say = nullptr;
    Look look;
    int rag = -1;
    int pal = -1, mode = M_WALK, act = AC_NONE, lk = -1, link = -1, next = -1, mate = -1, site = -1, post = -1, car = -1, hold = HD_NONE, kit = 0, by = 0,
        pose = PK_NONE;
    int legSide = 0, armSide = 0;
    gridlock_MedicCrash roadInjury{};
    gridlock_BalanceCue balance{};
    gridlock_SocialMemory social{};
    gridlock_StreetFear fearVoice{};
    gridlock_StreetEncounter encounter{};
    uint32_t chatActor = 0;
    float pairQuietUntil = 0;
    uint32_t dodged = 0;  // the car he has already made up his mind about
    float guarding = 0;
    bool lead = true, jog = false, fan = false, tourist = false, vendor = false, jay = false, puppet = false, mood = false;
    const Lines *lines = nullptr;  // lk: his clothes in gWardrobe. lead: of a pair, the one who picks the way. pal: who sits next to him. by: who floored him.
                                   // mood: gets up angry. lines: what he will say when it sinks in. pose: for a puppet
    float lat = 0, t = 0, think = 0, stopT = 20, stun = 0, cool = 0, hp = 1, blood = 1, bleed = 0, cheer = 0, clap = 0, phone = 0, talk = 0, gaze = 0, push = 0, bank = 0, spWas = 0, hype = 0, hypeT = 0,
          guts = .5f, stuck = 0, limp = 0, a = 0, b = 0, face = 0, bite = 0, eyeT = 0, dread = 0, downT = 0, fuss = 0, slow = 1, petYaw = 0, petPh = 0,
          petV = 0, gy = 0;
    int wounds = 0;
    vec3 dir{1, 0, 0}, goal, home, slide, from, eye, pet,
        was;  // t: seconds left, or since it began. dread: until fear takes over, fuss: how long it then lasts, from: of what. eye: what he looks at for eyeT
              // seconds. guts: 0 timid .. 1 brave. was: where he stood when last checked for progress. gy: the floor under him
  };
  struct Site {
    int kind;
    vec3 p;
    float yaw;
    int who = -1;
    float cool = 0;
  };  // a place to do something: see survey()
  enum SiteKind {
    ST_SEAT,
    ST_PICNIC,
    ST_BOOTH,
    ST_VEND,
    ST_COUNTER,
    ST_NEWS,
    ST_BUS,
    ST_BUSSEAT,
    ST_LEDGE
  };  // LEDGE: a wall or a rim that skaters use as well
  struct Bird {
    vec3 p, v, home, tgt;
    float yaw = 0, flap = 0, t = 0, fly = 0, peck = 0, pt = 0, scare = -1, top = 0, low = 0;
    int st = 0;
  };  // st: -1 none, 0 on the ground, 1 in the air
  Ragdoll rag[RAG_N];
  int ragOf[RAG_N];
  Npc npc[NPC_ALL];
  Bird bird[BIRD_N];
  Rng r{4242};
  GpuMesh boardMesh;
  WalkNet net;
  std::vector<Site> sites;
  std::vector<gridlock_PedPoolRow> pool;
  int ids = 0;
  long tick = 0;  // pool: running length of the walks near the player
  vec3 me{1e6f, 0, 1e6f}, mv, seenAt{1e6f, 0, 1e6f}, poolAt{1e6f, 0, 1e6f}, nestAt{1e6f, 0, 1e6f};
  float spd = 0, hitT[NPC_N] = {}, hushT = 0, fightT = 0, gawkT = 0, calling = 0, wingT = -9;
  int seenVer = -1, count = 0;
  bool wasBailed = false;
  const char *heard[32] = {};
  int heardAt = 0;
  struct Call {
    vec3 p;
    float t;
  };
  std::vector<Call> calls;  // people who got through to the police: where the trouble was, and when (gTime). The police module empties it

  template <class T>
  struct Span {
    T *b, *e;
    T *begin() const { return b; }
    T *end() const { return e; }
  };
  Span<Npc> folk() { return {npc, npc + NPC_N}; }
  Span<const Npc> folk() const { return {npc, npc + NPC_N}; }  // passers-by only: the slots behind them mirror the police module's people
  void init() {
    for (int &i : ragOf) i = -1;
    net.build();
    nestAt = me;
    for (Bird &b : bird) b.st = -1;
  }

  // ---- who is about, and how they get around ----
  static vec3 side(vec3 d) { return {-d.z, 0, d.x}; }
  template <class F>
  static bool solidNear(vec3 p, float r, F &&fn) {
    bool o = false;
    W.near(p.x, p.z, r, [&](int, const Solid &s) { return o = fn(s); });
    return o;
  }
  static float toYaw(vec3 d) { return atan2f(d.z, d.x); }
  const WalkNet::Link &at(int i) const { return net.link[i]; }
  static float bustle(vec3 p) {
    static_assert(DS_HELLS == 0 && DS_THEATER == 1 && DS_GARMENT == 2 && DS_MIDTOWN == 3 && DS_EAST == 4 &&
                  DS_TURTLE == 5 && DS_UPPER == 6 && DS_PIERS == 7 && DS_PARK == 8 && DS_JERSEY == 9 && DS_BRIDGE == 10);
    return bloodCall<grid_ped_bustle>(gEnv.hour, gEnv.rain, p.x, p.z, districtAt(p));
  }

  void leave(Npc &n) {
    if (n.site >= 0 && n.site < (int)sites.size()) {
      sites[n.site].who = -1;
      sites[n.site].cool = r.r(4, 20);
    }
    n.site = -1;
  }
  void part(int i) {
    Npc &n = npc[i];
    if (n.mate >= 0) {
      npc[n.mate].mate = -1;
      npc[n.mate].lead = true;
    }
    n.mate = -1;
    n.lead = true;
  }
  void drop(int i) {
    Npc &n = npc[i];
    leave(n);
    part(i);
    if (n.rag >= 0) ragOf[n.rag] = -1;
    n = Npc();
  }
  void reset() {
    for (int i = 0; i < NPC_N; i++)
      if (npc[i].on && !((npc[i].want == 0 || npc[i].mode == M_PUPPET || npc[i].guest) && len(npc[i].p - me) < 60)) drop(i);
    sites.clear();
    seenVer = -1;
    for (Bird &b : bird) b.st = -1;
  }
  bool seen(vec3 p) const {
    vec3 d = p - me;
    float L = len(d);
    if (L > 130) return false;
    if (L > 13 && dot(flat(d) / L, norm(flat(hero.look))) < .05f) return false;
    return W.clear(me + vec3{0, 2.2f, 0}, p + vec3{0, 1.3f, 0});
  }
  bool crowded(vec3 p, float rad, int skip = -1) const {
    for (int i = 0; i < NPC_N; i++)
      if (i != skip && npc[i].on && len(npc[i].p - p) < rad) return true;
    return false;
  }
  int slot() const {
    for (int i = NPC_N; i-- > 0;)
      if (!npc[i].on) return i;
    return -1;
  }

  // The walks near the player, weighted by how many people use them, and from that how far out he meets people and how far out figures.
  void poll() {
    static_assert(WalkNet::SIDE == 0 && WalkNet::DRIVE == 3 && WalkNet::PLAZA == 4 &&
                  WalkNet::PIER == 6 && WalkNet::TOWN == 7);
    std::vector<gridlock_PedRun> runs;
    runs.reserve(pool.size());
    poolAt = me;
    net.near(me, 160, [&](int i) {
      const auto &l = at(i);
      if (l.kind == WalkNet::CROSS) return;
      const float q = dot(me - l.p, l.d);
      const vec3 c = l.p + l.d * clampf(q, 0, l.len);
      const float off = len(flat(me - l.p - l.d * q));
      if (off > 158 || fabsf(c.y - me.y) > 14) return;
      runs.push_back({i, l.kind, districtAt(c), c.x, c.z, l.len, q, off, fabsf(l.d.x) < .5f,
                      l.kind == WalkNet::SIDE && inPark(l.p.x, l.p.z), districtAt(c + vec3{0, 5, 0}) == DS_THEATER});
    });
    pool.resize(runs.size());
    const auto plan = bloodCall<grid_ped_poll>(runs.data(), runs.size(), pool.data(), pool.size(),
                                               gEnv.hour, gEnv.rain, FAR_N, gBlock.load());
    rIn = plan.inner;
    rOut = plan.outer;
    wantIn = plan.people;
    wantFar = plan.figures;
    pool.resize(plan.count);
  }
  // A place on the pavement between r0 and r1 metres from the player, busy streets first.
  int somewhere(float r0, float r1, float &s, float &lat, vec3 &p) {
    gridlock_Rng random{r.s};
    const auto pick = bloodCall<grid_ped_pick>(&random, pool.data(), pool.size());
    r.s = random.s;
    if (pick.link < 0) return -1;
    const int id = pick.reverse ? at(pick.link).rev : pick.link;
    const auto &l = at(id);
    const gridlock_PedPath lane{pedVec(l.p), pedVec(l.d), l.len, l.lo, l.hi, l.kind == WalkNet::CROSS};
    const auto player = pedVec(me);
    const auto sample = bloodCall<grid_ped_place>(&random, &lane, &player, r0, r1);
    r.s = random.s;
    if (!sample.sampled) return -1;
    s = sample.along;
    lat = sample.lateral;
    p = lifeVec(sample.point);
    return sample.accepted ? id : -1;
  }
  // Puts a new person on the pavement close by. now: at once and anywhere, for a fresh start; otherwise only where the player cannot see it happen.
  int arrive(bool now) {
    int i = slot();
    if (i < 0) return -1;
    float s, lat;
    vec3 p;
    int id = somewhere(now ? 3.5f : 16, rIn, s, lat, p);
    if (id < 0 || crowded(p, 1.8f) || (!now && seen(p)) || !stand(p) || carAt(p, .5f) >= 0) return -1;
    const auto &l = at(id);
    Npc &n = npc[i];
    n = Npc();
    n.on = true;
    n.id = ++ids & 0x7fff;
    n.link = id;
    n.lat = lat;
    n.p = p;
    n.dir = l.d;
    n.yaw = toYaw(l.d);
    cast(n);
    gridlock_Rng random{r.s};
    const gridlock_PedArrival arrival{pedVec(p), pedVec(l.d), n.want, lat, n.jog, n.kit != 0, n.tourist, gBlock && l.kind==WalkNet::SIDE};
    const auto company = bloodCall<grid_ped_arrive>(&random, &arrival);
    r.s = random.s;
    n.sp = n.want;
    n.v = lifeVec(company.velocity);
    n.gy = p.y;
    if (!company.together) return i;
    const int m = slot();
    vec3 e = lifeVec(company.partner);
    if (m < 0 || !stand(e) || (arrival.promenade && (crowded(e,.68f,i) || carAt(e,.4f)>=0))) return i;
    Npc &o = npc[m];
    o = Npc();
    o.on = true;
    o.id = ++ids & 0x7fff;
    o.link = id;
    o.p = e;
    o.gy = e.y;
    o.dir = l.d;
    o.yaw = n.yaw;
    o.look = randomLook(r);
    pair(i, m, company.lateral, true);
    return i;
  }
  void pair(int i, int m, float lat, bool fresh = false) {
    auto &n = npc[i], &o = npc[m];
    o.lead = false;
    o.mate = i;
    n.mate = m;
    o.lat = lat;
    if (!fresh) return;  // A promoted pair already has its own look and pace.
    gridlock_Rng random{r.s};
    const auto style = bloodCall<grid_ped_pair>(&random, n.want, o.look.bag, gEnv.rain);
    r.s = random.s;
    o.look.bag = style.bag;
    o.look.hold = 0;
    o.want = n.want = style.wanted;
    o.v = n.v;
    o.sp = n.sp;
    o.guts = style.guts;
    o.lk = gWardrobe.put(o.look);
    nightCast(o);
    if (style.shelter) shelter(o);
  }
  // Room to stand at p? Moves p onto the floor and clear of what is close.
  static bool stand(vec3 &p) {
    Ground g = W.ground(p.x, p.z, p.y + .9f);
    if (g.y < p.y - .9f || (g.y > p.y + .4f && solidNear(p, .1f, [](const Solid &s) { return s.thin; }))) return false;
    vec3 q{p.x, g.y, p.z}, nn;
    W.collide(q, .30f, .34f, 1.7f, nn);
    if (len(flat(q - p)) > .5f) return false;
    p = {q.x, W.ground(q.x, q.z, g.y + .4f).y, q.z};
    return !blocked(p, .2f);
  }
  void shelter(Npc &n) {
    if (n.kit) return;
    n.kit |= KT_UMBRELLA;
    if (n.look.bag == 2 || n.look.bag == 3) {
      n.kit |= KT_LEFT;
      if (n.look.hold) {
        n.look.hold = 0;
        n.lk = gWardrobe.put(n.look);
      }
    }
    n.hold = HD_NONE;
  }
  void nightCast(Npc &n) {
    n.nightOwl = bloodCall<grid_place_night>(n.id, gEnv.night(),
        !n.jog && !n.tourist && n.town < 0 && !n.kit && n.look.bag != 3 && !n.look.hold,
        n.act == AC_DANCE || n.act == AC_NOD);
  }
  // Makes somebody of him: clothes, pace, temper and what he carries, by place and hour.
  void cast(Npc &n) {
    static_assert(TOWNSFOLK == 10 && KT_DOG == 2 && KT_PRAM == 4 && KT_LEFT == 8);
    static_assert(WalkNet::PATH == 2 && WalkNet::DRIVE == 3 && WalkNet::PIER == 6 && WalkNet::TOWN == 7);
    enum { Ordinary, Tourist, Clerk, Runner, Dog, Pram };
    const auto &l = at(n.link);
    const gridlock_PedDistrict scene{districtAt(n.p), l.kind, n.p.x, gEnv.hour, n.lat, l.lo, l.hi, gBlock.load()};
    bool occupied[TOWNSFOLK]{};
    if (scene.block)
      for (const auto &o : npc)
        if (o.on && &o != &n && o.town >= 0) occupied[o.town] = true;
    gridlock_Rng random{r.s};
    const auto plan = bloodCall<grid_ped_cast>(&random, &scene, occupied, TOWNSFOLK);
    r.s = random.s;
    n.lat = plan.lateral;
    if (plan.town >= 0) {
      n.town = plan.town;
      n.look = townLook(n.town);
    } else {
      // The base look is drawn even if this role replaces it.
      n.look = randomLook(r);
      switch (plan.role) {
        case Tourist: n.look = roleLook(RL_TOURIST, r); n.tourist = true; break;
        case Clerk: n.look = roleLook(RL_CLERK, r); break;
        case Runner:
        case Pram: n.look = citizenLook(r); break;
        case Dog: n.pet = n.p + n.dir * .8f; n.petYaw = n.yaw; break;
        case Ordinary: break;
      }
    }

    auto &look = n.look;
    const gridlock_PedClothes clothes{look.bag, look.hold, n.kit, look.bulk, gEnv.rain, n.jog};
    random.s = r.s;
    const auto traits = bloodCall<grid_ped_traits>(&random, &plan, &clothes);
    r.s = random.s;
    look.bag = traits.bag;
    look.hold = traits.held;
    look.bulk = traits.bulk;
    if (plan.role == Runner) {
      look.topT = traits.tracksuit ? 6 : 0;
      look.stripes = look.longS = traits.tracksuit;
      look.open = look.skirt = false;
      look.wear = traits.shorts ? WR_SHORTS : 0;
      look.hatT = traits.cap ? 2 : 0;
      look.shoeT = 0;
      look.shoe = rgb(0xd8d4ca);
      look.baggy = 1.1f;
      look.phones = traits.phones;
      look.belly = 0;
    }
    n.jog = traits.jog;
    n.want = traits.speed;
    n.guts = traits.guts;
    n.jay = traits.jay;
    n.stopT = traits.stop;
    n.phase = traits.phase;
    n.kit = traits.kit;
    if (traits.shelter) shelter(n);
    if (traits.call > 0) {
      n.hold = HD_CALL;
      n.phone = 1;
      n.act = AC_CALL;
      n.t = traits.call;
    } else if (traits.smoke) {
      n.hold = HD_SMOKE;
      n.phone = 1;
    }
    n.lk = gWardrobe.put(n.look);
    nightCast(n);
  }

  // ---- places to do something: benches, telephones, food carts, bus stops ----
  // Low walls, fountain rims and steps that people like to sit on. Tells where along a rail there is a face to dangle the legs from and room in front of it.
  void perches(const Rail &q, const Rail *twin) {
    if (twin) {
      vec3 a = (q.p[0] + twin->p[0]) * .5f, b = (q.p[1] + twin->p[1]) * .5f;
      if (a.y > b.y) std::swap(a, b);
      vec3 u = norm(flat(b - a)), s = side(u);
      const float base = W.ground(a.x - u.x * .6f, a.z - u.z * .6f, a.y + .1f).y;
      for (float o : {-.32f, .32f})
        for (float t = -.3f; t < 1.4f; t += .07f) {
          vec3 p = a + u * t + s * o;
          p.y = W.ground(p.x, p.z, base + .7f).y;
          if (p.y < base + .40f || p.y > base + .66f) continue;
          sites.push_back({ST_SEAT, p + u * .10f, toYaw(-u)});
          break;
        }
      return;
    }
    for (size_t i = 0; i + 1 < q.p.size(); i++) {
      vec3 a = q.p[i], e = q.p[i + 1] - a;
      float L = len(e);
      if (L < .5f || fabsf(e.y) > .1f * L) continue;
      e = e / L;
      for (float t = std::min(.8f, L * .5f); t < L - .2f; t += 1.9f) {
        vec3 m = a + e * t;
        if (((int)floorf(m.x * 3) * 7 + (int)floorf(m.z * 3) * 13) % 3 == 0 || len(m - me) > 70 || sites.size() > 90) continue;
        bool tight = false;
        for (auto &s : sites) tight |= len(s.p - m) < 1.1f;
        if (tight) continue;
        for (float o : {1.f, -1.f}) {
          if (o * q.side > 0) continue;
          vec3 d = flat(side(e)) * o, f = m + d * .75f;
          float g = W.ground(f.x, f.z, m.y - .1f).y, h = m.y - g;
          if (h < .34f || h > .68f || g < waterY(f.x, f.z)) continue;
          f.y = g;
          if (blocked(f, .2f)) continue;
          float r_ = W.ray({m.x + d.x * .8f, m.y - .12f, m.z + d.z * .8f}, -d, .95f, true);
          if (r_ > .9f) continue;
          vec3 p = m + d * (.8f - r_ - .15f);
          if (fabsf(W.ground(p.x, p.z, m.y + .2f).y - m.y) > .12f || W.ray(p + vec3{0, .5f, 0}, -d, .35f) < .3f) continue;
          p.y = m.y;
          if (net.find(p, 13) >= 0) sites.push_back({ST_LEDGE, p, toYaw(d)});
          break;
        }
      }
    }
  }
  void survey() {
    std::vector<Site> old;
    old.swap(sites);
    seenAt = me;
    seenVer = W.version;
    auto put = [&](int k, vec3 p, float yaw) { sites.push_back({k, p, yaw}); };
    const float R = 92;
    for (auto &t : W.tile)
      if (t->state == Tile::LIVE && t->dist(me) < R) {
        for (int i = t->rail0; i < t->rail0 + t->nrail; i++) {
          const Rail &q = W.rails[i];
          if (!q.name || q.p.size() < 2 || q.p[0].y < -100) continue;
          if (strstr(q.name, "Fountain") || (strstr(q.name, "Ledge") && strcmp(q.name, "Stoop Ledge") && strcmp(q.name, "Hubba Ledge")) ||
              !strcmp(q.name, "Circle Bench") || !strcmp(q.name, "Park Wall") || !strcmp(q.name, "Monument Ring") || !strcmp(q.name, "Square Stage")) {
            perches(q, nullptr);
            continue;
          }
          if (q.p.size() != 2) continue;
          vec3 f = norm(q.p[1] - q.p[0]), m = (q.p[0] + q.p[1]) * .5f;
          if (len(m - me) > R) continue;
          if (!strcmp(q.name, "Park Bench") || !strcmp(q.name, "Dugout Bench")) {
            vec3 b = m + side(f) * .20f;
            for (float o : {-.55f, .45f}) put(ST_SEAT, b + f * o, toYaw(side(f) * -1.f));
          } else if (!strcmp(q.name, "Picnic Table") && i + 1 < t->rail0 + t->nrail && W.rails[i + 1].name == q.name) {
            vec3 m2 = (W.rails[i + 1].p[0] + W.rails[i + 1].p[1]) * .5f;
            if (len(m2 - m) > .9f || len(m2 - m) < .5f) continue;
            vec3 u = norm(m2 - m), c = (m + m2) * .5f;
            c.y -= .305f;
            put(ST_PICNIC, c - u * .74f + f * .3f, toYaw(u));
            put(ST_PICNIC, c + u * .74f - f * .1f, toYaw(u * -1.f));
          } else if (!strcmp(q.name, "Stoop Ledge")) {
            if (i + 3 < t->rail0 + t->nrail && !strcmp(W.rails[i + 3].name ? W.rails[i + 3].name : "", "Stoop Ledge") &&
                len(W.rails[i + 3].p[0] - q.p[0]) < 4) {
              perches(W.rails[i + 1], &W.rails[i + 2]);
              i += 3;
            }
          }
        }
        for (int i = t->prop0; i < t->prop0 + t->nprop; i++) {
          const Prop &q = W.props[i];
          if (q.broken || len(q.p - me) > R) continue;
          vec3 f = yawDir(q.yaw), s = side(f);
          if (q.kind == PR_PHONE)
            put(ST_BOOTH, q.p + f * .74f, wrapPi(q.yaw + PI));
          else if (q.kind == PR_HOTDOG) {
            put(ST_VEND, q.p + f * .1f - s * .86f, wrapPi(q.yaw + PI / 2));
            for (float x : {-.35f, .45f}) put(ST_COUNTER, q.p + f * x + s * 1.02f, wrapPi(q.yaw - PI / 2));
          } else if (q.kind == PR_CART) {
            put(ST_VEND, q.p + f * .1f + s * .10f, wrapPi(q.yaw - PI / 2));
            for (float x : {-.4f, .45f}) put(ST_COUNTER, q.p + f * x - s * 1.42f, wrapPi(q.yaw + PI / 2));
          } else if (q.kind == PR_NEWSSTAND)
            for (float z : {-1.f, .2f, 1.2f}) put(ST_NEWS, q.p + f * 1.15f + s * z, wrapPi(q.yaw + PI));
          else if (q.kind == PR_SHELTER) {
            for (float x : {-.6f, .5f}) put(ST_BUSSEAT, q.p + f * x + s * .33f + vec3{0, .53f, 0}, wrapPi(q.yaw - PI / 2));
            for (float x : {-1.5f, 1.3f}) put(ST_BUS, q.p + f * x - s * .15f, wrapPi(q.yaw - PI / 2));
          }
        }
      }
    std::vector<int> to(old.size(), -1);
    for (size_t i = 0; i < old.size(); i++)
      if (old[i].who >= 0 || old[i].cool > 0)
        for (size_t k = 0; k < sites.size(); k++)
          if (sites[k].kind == old[i].kind && len(sites[k].p - old[i].p) < .05f) {
            sites[k].who = old[i].who;
            sites[k].cool = old[i].cool;
            to[i] = (int)k;
            break;
          }
    for (auto &n : folk())
      if (n.on && n.site >= 0) {
        n.site = n.site < (int)to.size() ? to[n.site] : -1;
        if (n.site < 0 && n.mode != M_WALK) resume(n);
      }
  }
  // The regulars of the skate block, who are always there.
  struct Post {
    vec3 p;
    float yaw;
    int act, mode;
    bool fan;
    bool inside = false;  // behind the counter (AC_VEND) or among the shelves of a shop he can walk into
  };
  static const std::vector<Post> &posts() {
    static const std::vector<Post> o = {{{-9.3f, CURB, 21.0f}, 2.3f, AC_NOD, M_STAND, true},      {{-8.0f, CURB, 22.4f}, 2.8f, AC_DANCE, M_STAND, true},
                                        {{-8.6f, CURB, 24.3f}, -2.4f, AC_NOD, M_STAND, true},     {{-11.9f, CURB, 20.6f}, .9f, AC_DANCE, M_STAND, true},
                                        {{11.0f, CURB, 19.5f}, .7f, AC_WATCH, M_STAND, true},     {{13.0f, CURB, 34.6f}, -.6f, AC_WATCH, M_STAND, true},
                                        {{-22.5f, CURB, 15.2f}, 1.2f, AC_WATCH, M_STAND, true},   {{-24.6f, CURB, 24.6f}, -.5f, AC_PHOTO, M_STAND, true},
                                        {{31.4f, CURB, 20.2f}, 2.6f, AC_WATCH, M_STAND, true},    {{32.3f, CURB, 21.1f}, 2.9f, AC_WATCH, M_STAND, true},
                                        {{-30.4f, CURB, 9.8f}, -PI / 2, AC_WATCH, M_STAND, true}, {{4.4f, CURB, -8.0f}, PI / 2, AC_WATCH, M_STAND, true},
                                        {{-4.08f, CURB, -12.4f}, 0, AC_VEND, M_STAND, false, true},       {{5.4f, CURB, -14.32f}, PI / 2, AC_VEND, M_STAND, false, true},
                                        {{-15.1f, CURB, -14.15f}, PI / 2, AC_VEND, M_STAND, false, true}, {{-52.35f, CURB, -14.15f}, PI / 2, AC_VEND, M_STAND, false, true},
                                        {{-1.6f, CURB, -14.05f}, -PI / 2, AC_REST, M_STAND, false, true}, {{4.3f, CURB, -12.75f}, -PI / 2, AC_CHAT, M_STAND, false, true},
                                        {{-16.75f, CURB, -13.1f}, PI, AC_REST, M_STAND, false, true},     {{-50.3f, CURB, -14.0f}, 0, AC_REST, M_STAND, false, true}};
    return o;
  }
  static gridlock_PedResident resident(const Npc &n) {
    return {walkPoint(n.p), n.post, n.on, n.mode == M_WALK, n.guest, n.site >= 0 && n.mode == M_SIT};
  }
  // Clothing selection and snapping to the walk network stay with the host.
  void settleIn(int i, vec3 p, float yaw, int mode, int act) {
    if (npc[i].on) drop(i);
    Npc &n = npc[i];
    n = Npc();
    n.on = true;
    n.id = ++ids & 0x7fff;
    n.look = randomLook(r);
    if (n.look.bag == 2 || n.look.bag == 3) n.look.bag = 0;
    n.p = n.home = n.goal = p;
    n.yaw = n.face = yaw;
    n.dir = yawDir(yaw);
    n.mode = mode;
    n.act = act;
    n.guts = r.f();
    n.phase = r.r(0, 6);
    n.link = net.find(p, 14);
    n.a = mode == M_SIT ? 1 : 0;
  }
  // Shops and interiors also call settle directly.
  int settle(vec3 p, float yaw, int mode, int act) {
    gridlock_PedResident people[NPC_N];
    for (int i = 0; i < NPC_N; ++i) people[i] = resident(npc[i]);
    const auto player = walkPoint(hero.p);
    const int i = bloodCall<grid_ped_settle>(people, NPC_N, &player);
    if (i >= 0) settleIn(i, p, yaw, mode, act);
    return i;
  }
  void dressStaff(const gridlock_PedAssignment &job) {
    Npc &n = npc[job.slot];
    if (job.regular) {
      n.post = job.index;
      n.look.hold = 0;
    } else {
      n.site = job.index;
      sites[n.site].who = job.slot;
    }
    n.fan = job.fan;
    n.vendor = job.vendor;
    n.clerk = job.clerk;
    n.retail = job.clerk;
    if (n.act == AC_DANCE || n.act == AC_NOD) nightCast(n);
    if (job.vendor) n.look = roleLook(job.clerk ? RL_CLERK : RL_COOK, r);
    gridlock_Rng random{r.s};
    const auto style = bloodCall<grid_ped_shift>(&random, &job, n.look.bag, n.guts);
    r.s = random.s;
    n.look.bag = style.bag;
    n.guts = style.guts;
    if (job.regular) n.b = style.variant;
    else if (job.vendor) {
      n.look.top = rgb(style.light ? 0xf0ede4 : 0x3a5a8a);
      n.look.topT = 0;
      n.look.longS = style.sleeves;
      n.look.hatT = 2;
      n.look.hat = rgb(style.red ? 0xc21d1d : 0xe0b020);
      n.look.wear = WR_APRON;
      n.hold = HD_TONGS;
      n.phone = 1;
    } else n.t = style.duration;
    n.lk = gWardrobe.put(n.look);
    if (style.newspaper) {
      n.look.hold = 0;
      n.hold = HD_PAPER;
      n.lk = gWardrobe.put(n.look);
    }
  }
  void staff(bool now) {
    static_assert(ST_SEAT == 0 && ST_PICNIC == 1 && ST_VEND == 3 && ST_BUSSEAT == 7 && ST_LEDGE == 8);
    static_assert(M_SIT == 3 && M_STAND == 4 && AC_PAPER == 6 && AC_BUY == 10 && AC_VEND == 11 && AC_REST == 18);
    const auto &ps = posts();
    gridlock_PedResident people[NPC_N];
    for (int i = 0; i < NPC_N; ++i) people[i] = resident(npc[i]);
    gridlock_PedStaff state{walkPoint(me), walkPoint(hero.p), bustle(me), gEnv.hour, gEnv.rain, -1, 0, now};
    // Keep an unbounded site list in fixed-size batches. All cooldowns up
    // to the chosen row are committed before a replacement releases a site.
    constexpr size_t batch = 64;
    gridlock_PedPlace places[batch];
    const size_t total = ps.size() + sites.size();
    for (size_t base = 0; base < total; base += batch) {
      const size_t count = std::min(batch, total - base);
      for (size_t j = 0; j < count; ++j) {
        auto &row = places[j];
        const size_t k = base + j;
        if (k < ps.size()) {
          const auto &p = ps[k];
          row = {walkPoint(p.p), (int)k, -1, p.mode, p.act, 0, false, false, p.fan, p.inside};
        } else {
          const size_t index = k - ps.size();
          const auto &s = sites[index];
          row = {walkPoint(s.p), (int)index, s.kind, 0, 0, s.cool, s.who >= 0, false, false, false};
        }
        const vec3 p = lifeVec(row.position);
        if (!now && !row.occupied && row.cooldown <= 1 && len(p - me) <= 60) row.visible = seen(p);
      }
      state.next = 0;
      while (state.next < count) {
        const auto first = state.next;
        gridlock_Rng random{r.s};
        const auto job = bloodCall<grid_ped_staff>(&random, &state, people, NPC_N, places, count);
        r.s = random.s;
        for (size_t j = first; j < state.next; ++j)
          if (places[j].kind >= 0) sites[places[j].index].cool = places[j].cooldown;
        if (job.index < 0) break;
        if (job.slot < 0) return;
        const int old = npc[job.slot].on ? npc[job.slot].site : -1;
        const vec3 p = lifeVec(places[state.next - 1].position);
        const float yaw = job.regular ? ps[job.index].yaw : sites[job.index].yaw;
        settleIn(job.slot, p, yaw, job.mode, job.activity);
        dressStaff(job);
        people[job.slot] = resident(npc[job.slot]);
        // A displaced walker may have owned a later site in this same batch.
        if (old >= 0 && (size_t)old < sites.size()) {
          const size_t k = ps.size() + old;
          if (k >= base + state.next && k < base + count) {
            places[k - base].occupied = sites[old].who >= 0;
            places[k - base].cooldown = sites[old].cool;
          }
        }
      }
    }
  }

  // ---- walking ----
  int carAt(vec3 p, float pad) const {
    for (auto &c : cars.v)
      if (c.on && fabsf(c.p.x - p.x) < 8 && fabsf(c.p.z - p.z) < 8) {
        vec3 q = c.local(p);
        const vec3 h = c.s().half;
        if (fabsf(q.x) < h.x + pad && fabsf(q.z) < h.z + pad && q.y > -1.6f && q.y < 2.6f) return c.id;
      }
    return -1;
  }
  static gridlock_DynamicsVec walkPoint(vec3 p) { return {p.x, p.y, p.z}; }
  // Sample the nearby vehicles only when a walker actually needs a traffic
  // decision. Blood applies the exact spatial limits and the signal cycle.
  bool crossing(const WalkNet::Link &l, float need, const Npc *pedestrian) const {
    static_assert(RoadMap::CYCLE == 44 && RoadMap::G_AV == 22 && RoadMap::G_ST == 14 &&
                  RoadMap::YEL == 3 && RoadMap::ALLRED == 1);
    gridlock_PedStreet road{};
    road.origin = walkPoint(l.p);
    road.direction = walkPoint(l.d);
    road.length = l.len;
    road.now = gTime;
    road.phase = l.ph;
    if (l.nd >= 0) {
      const auto &j = gMap.node[l.nd];
      road.controlled = true;
      road.signal = j.signal;
      road.offset = j.off;
      road.junction = walkPoint(j.p);
      road.observer = len(l.p - me);
    }
    gridlock_PedCar nearby[VEH_MAX];
    size_t count = 0;
    for (const auto &c : cars.v) {
      if (!c.on || fabsf(c.p.x - l.p.x) > 60 || fabsf(c.p.z - l.p.z) > 60 || fabsf(c.p.y - l.p.y) > 4) continue;
      auto &car = nearby[count++];
      car = {walkPoint(c.p), walkPoint(c.v), {}, c.s().half.x, 0, false};
      if (road.controlled && c.mode == VM_RAIL && c.lane >= 0 && (size_t)c.lane < gMap.lane.size()) {
        const auto &lane = gMap.lane[c.lane];
        if (lane.link && lane.n0 == l.nd && !lane.p.empty()) {
          car.linked = true;
          car.lane_end = walkPoint(lane.p.back());
          car.phase = lane.phase;
        }
      }
    }
    return bloodCall<grid_ped_crossing>(&road, nearby, count, need, pedestrian != nullptr, pedestrian && pedestrian->jay);
  }
  bool roadClear(const WalkNet::Link &l, float need) const { return crossing(l, need, nullptr); }
  bool mayCross(const Npc &n, const WalkNet::Link &l) const { return crossing(l, 0, &n); }
  // Which way at the next corner: seldom back, gladly over the road when the light allows it. away: the danger he runs from.
  int choose(bool jog, int from, const vec3 *away = nullptr) {
    const auto &l = at(from);
    const auto &out = net.node[l.b].out;
    int best = l.rev;
    float bw = -1;
    for (int o : out) {
      if (o == l.rev && out.size() > 1) continue;
      const auto &q = at(o);
      float w = r.f() + .25f * std::max(0.f, dot(q.d, l.d));
      if (away)
        w = dot(q.d, norm(flat(q.p - *away))) + .2f * r.f() - (q.kind == WalkNet::CROSS && !roadClear(q, 3) ? 2.f : 0.f);
      else {
        if (q.kind == WalkNet::CROSS) {
          w *= q.nd < 0 ? .6f : .45f;
          if (q.nd >= 0 && gMap.walk(q.nd, q.ph, gTime, 6)) w += .55f;
          if (len(q.p + q.d * q.len - me) > 100) w *= .5f;
        }
        if (jog && (q.kind == WalkNet::DRIVE || q.kind == WalkNet::PIER || q.kind == WalkNet::DECK)) w += .8f;
        if (jog && q.kind == WalkNet::CROSS) w -= .5f;
        if (l.kind == WalkNet::DRIVE && q.kind != WalkNet::DRIVE && !jog) w += .2f;
        if (l.kind == WalkNet::PLAZA && q.kind == WalkNet::PLAZA) w += .5f;
      }
      if (w > bw) {
        bw = w;
        best = o;
      }
    }
    return best;
  }
  // Moves n's goal along his link and over to the next one. Returns false while he has to wait at the kerb.
  bool follow(Npc &n, float ahead, bool panic) {
    if (n.next < 0 || at(n.next).a != at(n.link).b)
      n.next = choose(n.jog, n.link, panic ? &n.from : nullptr);
    auto path = [](const WalkNet::Link &l) -> gridlock_PedPath {
      return {walkPoint(l.p), walkPoint(l.d), l.len, l.lo, l.hi, l.kind == WalkNet::CROSS};
    };
    gridlock_PedFollow step{0, ahead, n.lat, n.bite, panic, !n.lead && n.mate >= 0, false, false, false, false};
    auto evaluate = [&] {
      const auto &l = at(n.link), &x = at(n.next);
      step.along = dot(n.p - l.p, l.d);
      step.joined = x.a == l.b;
      const auto current = path(l), next = path(x);
      gridlock_Rng random{r.s};
      const auto plan = bloodCall<grid_ped_follow>(&random, &step, &current, &next);
      r.s = random.s;
      return plan;
    };
    auto plan = evaluate();
    if (plan.check) {
      step.checked = true;
      step.permitted = mayCross(n, at(n.next));
      plan = evaluate();
    }
    if (plan.change) {
      n.link = n.next;
      n.next = -1;
      n.next = choose(n.jog, n.link, panic ? &n.from : nullptr);
      step.entered = true;
      step.commitment = plan.commitment;
      plan = evaluate();
    }
    n.lat = plan.lateral;
    n.bite = plan.commitment;
    n.goal = {plan.target.x, plan.target.y, plan.target.z};
    return plan.walking;
  }
  // Picks a heading towards the goal that is free of walls, things, cars and people, and slows him behind others. Called a few times a second for each person.
  void steer(Npc &n, int i, float speed, bool keep) {
    vec3 g = flat(n.goal - n.p);
    float D = len(g);
    if (D < .04f) {
      n.slow = 0;
      return;
    }
    g = g / D;
    const float base = toYaw(g), was = toYaw(n.dir);
    static const float off[] = {0, .3f, -.3f, .6f, -.6f, .95f, -.95f, 1.35f, -1.35f, 1.9f, -1.9f}, T[] = {.35f, .7f, 1.1f, 1.6f, 2.2f};
    const Solid *sol[64];
    int ns = 0;
    const float y = n.p.y, pad = n.kit & KT_PRAM ? .42f : .30f;
    W.near(n.p.x, n.p.z, 2.6f, [&](int, const Solid &s) {
      float u, v;
      if (ns < 64 && std::max(s.ya, s.yb) > y + .30f && s.y0 < y + 1.75f && s.local(n.p.x, n.p.z, u, v, 2.6f)) sol[ns++] = &s;
      return false;
    });
    const Vehicle *car[8];
    int nc = 0;
    for (auto &c : cars.v)
      if (nc < 8 && c.on && fabsf(c.p.x - n.p.x) < 9 && fabsf(c.p.z - n.p.z) < 9 && fabsf(c.p.y - y) < 3) car[nc++] = &c;
    gridlock_PedNeighbour people[13];  // player first, then up to twelve walkers in slot order
    int np = 0;
    if (len(me - n.p) < 4 && spd < 3 && hero.veh < 0)
      people[np++] = {walkPoint(flat(me - n.p)), walkPoint(flat(mv)), true, false};
    const int limit = np + 12;
    for (int k = 0; k < NPC_N && np < limit; k++) {
      const auto &p = npc[k];
      if (k == i || !p.on || k == n.mate || fabsf(p.p.x - n.p.x) >= 3.6f || fabsf(p.p.z - n.p.z) >= 3.6f || fabsf(p.p.y - y) >= 1.4f) continue;
      people[np++] = {walkPoint(flat(p.p - n.p)), walkPoint(p.v), false, (p.kit & (KT_PRAM | KT_DOG)) != 0};
    }
    const auto *l = n.link >= 0 && keep ? &at(n.link) : nullptr;
    const bool edge = !l || l->kind == WalkNet::PLAZA || l->kind == WalkNet::PIER || l->kind == WalkNet::DECK || l->kind == WalkNet::PATH;
    // One world query batch. Store the first obstruction in each direction.
    constexpr int count = sizeof(off) / sizeof(*off);
    static_assert(count == 11);
    gridlock_PedRay rays[count];
    vec3 directions[count];
    for (int j = 0; j < count; ++j) {
      vec3 d = directions[j] = yawDir(base + off[j]);
      rays[j] = {walkPoint(d), off[j], 0};
      for (float t : T) {
        if (t > D + .3f) break;
        vec3 q = n.p + d * t;
        bool hit = false;
        for (int k = 0; k < ns && !hit; k++) {
          float u, v;
          hit = sol[k]->local(q.x, q.z, u, v, pad) && sol[k]->top(clampf(u, -sol[k]->hx, sol[k]->hx)) > y + .36f;
        }
        for (int k = 0; k < nc && !hit; k++) {
          vec3 w = car[k]->local(q);
          const vec3 h = car[k]->s().half;
          hit = fabsf(w.x) < h.x + pad && fabsf(w.z) < h.z + pad;
        }
        if (!hit && edge && t > .6f && t < 1.7f) hit = W.ground(q.x, q.z, y + .6f).y < y - .55f;
        if (hit) {
          rays[j].hit = t;
          break;
        }
      }
    }
    gridlock_PedSteer scene{};
    scene.position = walkPoint(n.p);
    scene.goal = walkPoint(g);
    scene.speed = speed;
    scene.distance = D;
    scene.bearing = base;
    scene.previous = was;
    scene.pram = (n.kit & KT_PRAM) != 0;
    auto &street = scene.street;
    if (l) {
      scene.constrained = true;
      street.origin = walkPoint(l->p);
      street.direction = walkPoint(l->d);
      street.length = l->len;
      scene.low = l->lo;
      scene.high = l->hi;
    }
    // Preserve the vehicle's full rotation in its local-space samples.
    gridlock_PedQueue queue[8];
    int waiting = 0;
    if (l && l->kind == WalkNet::CROSS && l->nd >= 0) {
      const auto &junction = gMap.node[l->nd];
      street.controlled = true;
      street.signal = junction.signal;
      street.offset = junction.off;
      street.phase = l->ph;
      street.now = gTime;
      for (int k = 0; k < nc; ++k) {
        const auto &c = *car[k];
        if (c.mode != VM_RAIL || c.lane < 0 || (size_t)c.lane >= gMap.lane.size()) continue;
        const auto &lane = gMap.lane[c.lane];
        if (!lane.link || lane.n0 != l->nd) continue;
        auto &q = queue[waiting++];
        q.current = walkPoint(c.local(n.p));
        q.half = walkPoint(c.s().half);
        q.phase = lane.phase;
        q.speed = len(c.v);
        for (int j = 0; j < count; ++j) q.ahead[j] = walkPoint(c.local(n.p + directions[j] * 1.3f));
      }
    }
    const auto plan = bloodCall<grid_ped_steer>(&scene, rays, count, people, np, queue, waiting);
    n.dir = {plan.direction.x, plan.direction.y, plan.direction.z};
    n.slow = plan.slow;
  }
  // Keeps people out of each other. Soft, so a crowd squeezes past.
  void apart(float dt) {
    gridlock_PedSpace crowd[NPC_N];
    int count = 0;
    for (int i = 0; i < NPC_N; ++i) {
      const auto &n = npc[i];
      if (!n.on || n.rag >= 0 || n.mode == M_DOWN) continue;
      const bool fixed = n.mode == M_SIT || n.mode == M_STAND || n.mode == M_PUPPET;
      crowd[count++] = {pedVec(n.p), i, n.mate, fixed};
    }
    if (count < 2) return;
    bloodCall<grid_ped_apart>(crowd, count, dt);
    for (int k = 0; k < count; ++k) npc[crowd[k].slot].p = lifeVec(crowd[k].position);
  }
  // ---- voices ----
  static bool up(const Npc &n) { return n.on && n.rag < 0 && n.mode != M_DOWN && n.mode != M_DIVE; }  // on his feet and able to react
  static bool upset(const Npc &n) {
    return n.mode == M_FLEE || n.mode == M_COWER || n.mode == M_FIGHT || n.mode == M_CHASE || n.mode == M_HANDS || n.mode == M_DIVE;
  }
  uint32_t voiceActor(const Npc &n) const {
    return bloodCall<grid_street_cast>(n.id,voiceOf(n.look,n.id),n.voiceRole,n.vendor||n.clerk,n.nightOwl,n.chatActor);
  }
  bool voiceCues(Npc &n, std::initializer_list<unsigned> cues) {
    auto &v=snd.streetAudio;
    if (!n.on || n.hp<=0 || v.takes.empty() || !cues.size()) return false;
    const auto actor=voiceActor(n);
    if (!v.cast(n.id,actor,cues,len(n.p-me),gTime,gEnv.hour,n.social.visits>1,n.say,n.sayT)) return false;
    n.chatActor=actor;
    return true;
  }
  bool voiceCue(Npc &n, unsigned cue) { return voiceCues(n,{cue}); }
  void spokenLine(Npc &n, const Lines &l) {
    if (n.puppet) return;
    if (&l==&L_GRATEFUL) bloodCall<grid_street_memory>(&n.encounter,136u,gTime);
    if (snd.streetAudio.takes.empty()) return;
    static const struct { const Lines *lines; unsigned id; } map[] = {
        {&L_SOC_HELLO,1},{&L_SOC_AGAIN,2},{&L_SOC_WARM,3},{&L_SOC_BYE,4},{&L_SOC_BUMP,5},
        {&L_SOC_THREAT,6},{&L_SOC_SHOVE,7},{&L_SOC_CAR,8},{&L_HORN,9},{&L_DODGE,10},
        {&L_CRASH,11},{&L_WALK,12},{&L_PHONE,13},{&L_BUMP,14},{&L_AIMED,15},
        {&L_GUN,16},{&L_STARE,17},{&L_JACKED,18},{&L_ROW,21},{&L_BOOM,67},
        {&L_FIGHT,70},{&L_FLEE,72},{&L_ANGRY,85},{&L_YANK,112},{&L_THANKS,136},{&L_GRATEFUL,136}};
    for (auto c:map) if (c.lines==&l) {
      const auto remembered=bloodCall<grid_street_memory>(&n.encounter,c.id==136 ? 0u : c.id,gTime);
      if (remembered && voiceCue(n,remembered)) {
        bloodCall<grid_street_memory>(&n.encounter,remembered,gTime);
        return;
      }
      auto a=bloodCall<grid_street_line>(c.id,voiceActor(n),snd.streetAudio.written.load(std::memory_order_relaxed),
              n.social.visits,(n.vendor || n.clerk) && gInside!=1,n.mode==M_COWER,n.guts>.6f,hero.aim>.3f && hero.weapon>=WP_PISTOL);
      voiceCues(n,{a.first,a.second,a.third,a.fourth});
      return;
    }
  }
  // One voice at a time in a huddle, and nothing that was heard a moment ago. loud: he speaks over whatever is being said.
  void speak(Npc &n, const Lines &l, bool loud = false) {
    gridlock_PedVoice voices[NPC_N];
    int count = 0;
    for (const auto &m : folk())
      if (&m != &n && m.on && m.say)
        voices[count++] = {len(m.p - me), len(m.p - n.p), m.sayT};

    // Text and pointer identity stay in the host, including duplicates
    // shared by different line sets. The existing sets fit on the stack.
    gridlock_PedPhrase local[32];
    std::vector<gridlock_PedPhrase> extra;
    if (l.n > 32) extra.resize(l.n);
    auto *phrases = extra.empty() ? local : extra.data();
    for (int j = 0; j < l.n; ++j) {
      const auto *text = l.v[j];
      bool recent = false;
      for (const auto *h : heard) recent |= h == text;
      phrases[j] = {(uint32_t)strlen(text), recent};
    }
    gridlock_Rng random{r.s};
    const auto speech = bloodCall<grid_ped_speak>(&random, len(n.p - me), n.sayT, loud, voices, count, phrases, l.n);
    r.s = random.s;
    if (speech.index < 0) return;
    if (snd.streetAudio.active(n.id,gTime)) {
      spokenLine(n,l);
      return;
    }
    heard[heardAt++ & 31] = n.say = l.v[speech.index];
    n.sayT = speech.duration;
    spokenLine(n,l);
  }
  void cry(const Npc &n, int kind, float vol) { noiseAt(kind, n.rag >= 0 ? rag[n.rag].p[J_HEAD] : n.p + vec3{0, 1.6f, 0}, vol, voiceOf(n.look, n.id)); }
  void shout(const Npc &n, float vol) {
    float pitch = n.look.fem ? r.r(1.45f, 1.7f) : r.r(.85f, 1.05f);
    if (!snd.streetAudio.active(n.id,gTime)) noiseAt(SX_SHOUT,n.p,vol,pitch);
  }
  void look(Npc &n, vec3 at, float t) {
    n.eye = at;
    n.eyeT = std::max(n.eyeT, t);
  }
  // The host supplies the same occupancy, walk-link and sight information as
  // chatter. Blood chooses a partner, the response and how long to linger.
  gridlock_SocialCandidate passer(const Npc &n, vec3 ahead) const {
    const vec3 d = n.p - me;
    const bool crossing = n.link >= 0 && size_t(n.link) < net.link.size() && at(n.link).kind == WalkNet::CROSS;
    static_assert(M_WALK == 0 && M_STAND == 4);
    return {len(flat(d)), d.y, dot(d, ahead), n.social.ready, n.sayT, n.mode, up(n),
            n.puppet || n.thief || n.act != AC_NONE || n.hold != HD_NONE,
            n.stun > 0 || n.cool > 0 || n.dread > 0 || n.guarding > 0 || n.bleed > 0,
            crossing, n.mate >= 0, n.vendor || n.clerk || n.guest || n.post >= 0};
  }
  void social(bool pressed, bool occupied) {
    static const char *const prompt = "E: say hello";
    const gridlock_SocialFrame frame{tick, spd, hero.aim, hero.look.y, pressed, hero.mode == PM_FOOT && hero.veh < 0,
        occupied || hero.dead || hero.busted || hero.inTank || gInside >= 0, gDash.tipT > 0 && gDash.tip != prompt};
    if (!bloodCall<grid_social_poll>(&frame)) return;
    const vec3 ahead = norm(flat(hero.look));
    gridlock_SocialCandidate rows[NPC_N]{};
    for (int i = 0; i < NPC_N; ++i) if (npc[i].on) {
      auto &n = npc[i];
      rows[i] = passer(n, ahead);
      if (n.encounter.event && bloodCall<grid_recognise>(&n.encounter, &n.social, &rows[i], gTime) &&
          W.clear(me + vec3{0,1.5f,0}, n.p + vec3{0,1.4f,0}))
        bloodCall<grid_recognise_seen>(&n.encounter, &n.social, gTime, n.kit != 0 || n.look.bag != 0,
                                       dot(yawDir(n.yaw), flat(me-n.p)));
    }
    const int slot = bloodCall<grid_social_pick>(rows, NPC_N, gTime);
    if (slot < 0) return;
    auto &n = npc[slot];
    if (!W.clear(me + vec3{0, 1.5f, 0}, n.p + vec3{0, 1.4f, 0})) return;
    if (!pressed) {
      gDash.hint(prompt, .14f);
      return;
    }
    static const Lines *const topics[]{&L_SOC_HELLO, &L_SOC_AGAIN, &L_SOC_WARM, &L_SOC_BYE, &L_SOC_BUMP, &L_SOC_CAR, &L_SOC_THREAT};
    const gridlock_SocialTraits traits{n.guts, n.jog, n.tourist, n.fan, n.kit != 0 || n.look.bag != 0};
    const int topic = bloodCall<grid_social_reply>(&n.social, &traits, gTime);
    speak(n, *topics[topic], true);
    gDash.tipT = 0;
  }
  // One ordered crowd update, including any calls to the Blood speech
  // selector. Text addresses and actual sound playback remain on this side.
  enum class AudienceKind { Admire, Applaud, Gasp, Cheer };
  void audience(AudienceKind kind, vec3 at, float amt, float radius, const Lines &l) {
    static_assert(NPC_N == 72 && sizeof(heard) / sizeof(*heard) == 32);
    gridlock_PedSpectator people[NPC_N];
    for (int i = 0; i < NPC_N; ++i) {
      const auto &n = npc[i];
      people[i] = {walkPoint(n.p), walkPoint(n.eye), n.eyeT, n.react, n.hype, n.hypeT, n.sayT,
                   -1, n.on, up(n) && !upset(n), n.say != nullptr, false};
    }
    const int count = kind == AudienceKind::Gasp ? l.n : 0;
    gridlock_PedPhrase local[32];
    gridlock_PedRecall recent[32];
    std::vector<gridlock_PedPhrase> extra;
    std::vector<gridlock_PedRecall> history;
    if (count > 32) {
      extra.resize(count);
      history.resize(count);
    }
    auto *phrases = extra.empty() ? local : extra.data();
    auto *memory = history.empty() ? recent : history.data();
    for (int i = 0; i < count; ++i) {
      int id = i;
      for (int j = 0; j < i; ++j)
        if (l.v[j] == l.v[i]) { id = j; break; }
      uint32_t mask = 0;
      for (int j = 0; j < 32; ++j)
        if (heard[j] == l.v[i]) mask |= 1u << j;
      phrases[i] = {(uint32_t)strlen(l.v[i]), mask != 0};
      memory[i] = {id, mask};
    }
    const gridlock_PedShow show{walkPoint(at), walkPoint(me), amt, radius, (int)kind, (uint32_t)(heardAt & 31)};
    gridlock_Rng random{r.s};
    const auto sound = bloodCall<grid_ped_reactions>(&random, &show, people, NPC_N, phrases, count, memory, count);
    r.s = random.s;
    for (int i = 0; i < NPC_N; ++i) {
      const auto &p = people[i];
      if (!p.eligible) continue;
      auto &n = npc[i];
      n.eye = lifeVec(p.eye);
      n.eyeT = p.attention;
      n.react = p.reaction;
      if (p.encouraged) {
        n.hype = p.hype;
        n.hypeT = p.delay;
        n.lines = &l;
      }
      if (p.choice >= 0 && !snd.streetAudio.active(n.id,gTime)) {
        heard[heardAt++ & 31] = n.say = l.v[p.choice];
        n.sayT = p.speaking;
        spokenLine(n,l);
      }
    }
    if (sound.play) noiseAt(kind == AudienceKind::Gasp ? SX_OOH : SX_CHEER, at, sound.volume, sound.pitch);
  }
  void cheer(vec3 at, float amt) { audience(AudienceKind::Cheer, at, amt, 0, L_CHEER); }
  void admire(vec3 at) { audience(AudienceKind::Admire, at, 0, 0, L_CHEER); }
  void applaud(vec3 at, float amt, float R, const Lines &l) { audience(AudienceKind::Applaud, at, amt, R, l); }
  void gasp(vec3 at, const Lines &l) { audience(AudienceKind::Gasp, at, 0, 0, l); }

  // ---- changes of heart ----
  // Back to the ordinary business of the day.
  void resume(Npc &n) {
    if (!n.vendor) leave(n);
    static_assert(M_WALK == 0 && M_STAND == 4 && M_PUPPET == 13 && AC_NONE == 0 && AC_VEND == 11);
    const int job = n.post >= 0 && !n.puppet && !n.vendor ? posts()[n.post].act : AC_NONE;
    const gridlock_PedRoutine person{pedVec(n.p), n.yaw, n.post, job, n.puppet, n.vendor};
    gridlock_Rng random{r.s};
    gridlock_PedResume plan{};
    auto path = [](const WalkNet::Link &l) -> gridlock_PedPath {
      return {pedVec(l.p), pedVec(l.d), l.len, l.lo, l.hi, l.kind == WalkNet::CROSS};
    };
    int link = n.link;
    for (;;) {
      const bool found = link >= 0 && size_t(link) < net.link.size();
      const auto lane = found ? path(at(link)) : gridlock_PedPath{};
      const auto back = found ? path(at(at(link).rev)) : gridlock_PedPath{};
      bloodCall<grid_ped_resume>(&random, &plan, &person, found, &lane, &back);
      if (plan.search == 0) break;
      link = net.find(n.p, plan.search);
    }
    r.s = random.s;
    n.mode = plan.mode;
    n.act = plan.activity;
    n.hold = HD_NONE;
    n.t = n.a = n.dread = 0;
    n.b = plan.phase;
    n.next = -1;
    n.stopT = plan.stop;
    if (plan.anchor) {
      n.home = n.goal = n.p;
      n.face = n.yaw;
    } else if (n.mode == M_WALK) {
      n.link = plan.reverse ? at(link).rev : link;
      n.lat = plan.lateral;
    }
  }
  void startle(Npc &n, vec3 at, float k) {
    n.react = std::max(n.react, k);
    look(n, at, 1.8f);
  }
  static gridlock_PedFear fearInput(const Npc &n) {
    return {walkPoint(n.p), n.t, n.fuss, n.dread, up(n), n.puppet, n.mode == M_FLEE || n.mode == M_COWER, n.mode == M_FIGHT};
  }
  gridlock_PedPath fearPath(int link) const {
    if (link < 0 || (size_t)link >= net.link.size()) return {};
    const auto &q = at(link);
    return {walkPoint(q.p), walkPoint(q.d), q.len, q.lo, q.hi, q.kind == WalkNet::CROSS};
  }
  void flee(int i, vec3 from, float t) {
    Npc &n = npc[i];
    if (!up(n) || n.puppet) return;
    n.dread = 0;
    n.from = from;
    int link = -1;
    if (n.mode != M_FLEE && n.mode != M_COWER) {
      part(i);
      if (!n.vendor) leave(n);
      if (n.mode == M_SIT) unseat(n);
      link = net.find(n.p, 30);
      if (link < 0) link = n.link;
    }
    const auto person = fearInput(n);
    const auto source = walkPoint(from);
    const auto path = fearPath(link), back = fearPath(link >= 0 ? at(link).rev : -1);
    gridlock_Rng random{r.s};
    const auto plan = bloodCall<grid_ped_flee>(&random, &person, &source, t, n.guts, (n.kit & KT_PRAM) != 0, &path, &back);
    r.s = random.s;
    n.fuss = plan.duration;
    if (person.afraid) return;
    n.act = AC_NONE;
    n.hold = HD_NONE;
    n.kit &= ~KT_UMBRELLA;
    n.t = n.a = n.think = 0;
    n.next = -1;
    n.mode = plan.cower ? M_COWER : M_FLEE;
    if (!plan.cower && link >= 0) {
      n.link = plan.reverse ? at(link).rev : link;
      n.lat = plan.lateral;
    }
  }
  void alarm(vec3 at, float R, const Lines &l, float t) {
    gridlock_PedFear crowd[NPC_N];
    gridlock_PedScare effects[NPC_N]{};
    for (int i = 0; i < NPC_N; ++i) crowd[i] = fearInput(npc[i]);
    const auto source = walkPoint(at);
    gridlock_Rng random{r.s};
    const auto voice = bloodCall<grid_ped_alarm>(&random, &source, R, t, fightT, crowd, NPC_N, effects, NPC_N);
    r.s = random.s;
    for (int i = 0; i < NPC_N; ++i) {
      auto &n = npc[i];
      const auto &a = effects[i];
      if (a.startle > 0) startle(n, at, a.startle);
      if (a.extend || a.delay > 0) {
        n.from = at;
        n.fuss = a.duration;
        if (!a.extend) {
          n.dread = a.delay;
          n.lines = &l;
        }
      }
    }
    fightT = voice.cooldown;
    if (voice.slot >= 0) noiseAt(SX_SCREAM, npc[voice.slot].p, .5f, voice.pitch);
  }
  int lastFilmer = -1, filmedEvent = -1;
  int filmCrash(vec3 at) {
    static_assert(AC_FILM == 19 && HD_FILM == 23);
    gridlock_FilmWalker rows[NPC_N]{};
    for (int i = 0; i < NPC_N; ++i) {
      const auto &n = npc[i];
      if (n.on) rows[i] = {passer(n, {}), walkPoint(n.p), n.look.hold || n.kit, n.jog, n.look.bag,
                            n.site >= 0 || n.car >= 0, n.hypeT > 0 || n.cheer > 0 || n.clap > 0};
    }
    const auto source = walkPoint(at);
    const auto plan = bloodCall<grid_ped_film_pick>(&source, rows, NPC_N, gTime);
    bool clear[std::size(plan.slots)]{};
    for (size_t j = 0; j < std::size(plan.slots) && plan.slots[j] >= 0; ++j) {
      clear[j] = W.clear(npc[plan.slots[j]].p + vec3{0,1.55f,0}, at + vec3{0,.8f,0});
      if (clear[j]) break;
    }
    const int slot = bloodCall<grid_ped_film_visible>(&plan, clear, std::size(clear));
    if (slot < 0) return -1;
    auto &n = npc[slot];
    n.mode = M_GAWK;
    n.act = AC_FILM;
    n.goal = n.eye = at;
    n.t = 0;
    n.fuss = plan.duration;
    n.lines = nullptr;
    return n.id;
  }
  void gather(vec3 at_, float R, float share, const Lines &l, bool crash = false) {
    gridlock_PedObserver crowd[NPC_N];
    for (int i = 0; i < NPC_N; ++i) {
      const auto &n = npc[i];
      crowd[i] = {walkPoint(n.p), walkPoint(n.eye), fearPath(n.link), n.on, up(n), upset(n), n.mode == M_GAWK,
                  n.vendor, n.post >= 0, n.jog, n.puppet, n.link >= 0 && n.want != 0, n.mode == M_SIT,
                  n.site >= 0 && (size_t)n.site < sites.size()};
    }
    gridlock_PedGather state{};
    state.source = walkPoint(at_);
    state.crash = crash;
    state.radius = R;
    state.share = share;
    gridlock_Rng random{r.s};
    gridlock_PedGawker plans[11]{};
    while (state.next < NPC_N) {
      const auto count = bloodCall<grid_ped_gather>(&random, &state, crowd, NPC_N, plans, 11);
      r.s = random.s;
      if (!count) break;
      for (size_t k = 0; k < count; ++k) {
        const auto &a = plans[k];
        auto &n = npc[a.slot];
        if (n.mode == M_SIT) {
          unseat(n);
          crowd[a.slot].position = walkPoint(n.p);
        }
        part(a.slot);
        // Blood has already drawn the site cooldown in its original place,
        // between the occupancy check and the two activity choices.
        if (crowd[a.slot].has_site) {
          sites[n.site].who = -1;
          sites[n.site].cool = a.cooldown;
        }
        n.site = -1;
        n.mode = M_GAWK;
        n.goal = lifeVec(a.goal);
        n.goal.y = n.p.y;
        n.t = 0;
        n.fuss = a.duration;
        n.act = a.photo ? AC_PHOTO : a.police ? AC_COPS : AC_NONE;
        n.hold = HD_NONE;
        n.lines = &l;
        look(n, at_, n.fuss);
      }
    }
  }
  // How many people within r metres of p can see what goes on there.
  int witness(vec3 p, float r_) const {
    int c = 0;
    for (auto &n : folk())
      if (up(n) && !n.puppet && n.mode != M_COWER && len(n.p - p) < r_ && W.clear(n.p + vec3{0, 1.6f, 0}, p + vec3{0, 1.2f, 0})) c++;
    return c;
  }
  void emergencyWitness(Npc &n, vec3 at, bool caller) {
    if (!up(n) || n.hp <= 0 || n.puppet || snd.streetAudio.takes.empty()) return;
    if (!W.clear(n.p + vec3{0, 1.6f, 0}, at + vec3{0, 1.2f, 0})) return;
    gridlock_EmergencyCasualty bodies[NPC_N];
    int count = 0;
    for (const auto &m : folk())
      if (m.on && &m != &n)
        bodies[count++] = {{m.p.x, m.p.y, m.p.z}, m.hp, m.bleed, m.rag >= 0 || m.mode == M_DOWN};
    const gridlock_HealthPoint source{at.x, at.y, at.z};
    const auto cue = bloodCall<grid_emergency_witness>(&n.emergency, gTime, &source, len(n.p - at), caller, bodies, count);
    if (cue) voiceCue(n, cue);
  }
  // Somebody saw it, and somebody has a telephone.
  void report(vec3 at, float R, float share) {
    if (calling > 0) return;
    gridlock_PedCaller people[NPC_N];
    for (int i = 0; i < NPC_N; ++i) {
      const auto &n = npc[i];
      people[i] = {walkPoint(n.p), up(n), n.puppet, n.vendor, n.mode == M_COWER, n.mode == M_FIGHT,
                   n.mode == M_SIT, n.look.hold || n.kit || n.act == AC_FILM};
    }
    gridlock_PedCallSearch search{};
    search.source = walkPoint(at);
    search.radius = R;
    search.share = share;
    search.cooldown = calling;
    gridlock_Rng random{r.s};
    while (bloodCall<grid_ped_report>(&random, &search, people, NPC_N, false)) {
      Npc &n = npc[search.slot];
      if (!W.clear(n.p + vec3{0, 1.6f, 0}, at + vec3{0, 1.2f, 0})) continue;
      r.s = random.s;
      part(search.slot);
      leave(n);
      random.s = r.s;
      bloodCall<grid_ped_report>(&random, &search, people, NPC_N, true);
      n.mode = M_ACT;
      n.act = AC_COPS;
      n.t = search.duration;
      n.face = search.face;
      n.eye = n.from = at;
      n.eyeT = n.t;
      n.goal = n.p;
      calling = search.cooldown;
      break;
    }
    r.s = random.s;
  }

  // ---- what just happened ----
  // Apply one event to a fresh crowd snapshot. A blast can cause the
  // ragdoll pool to return a later person to a different position.
  void heardNearby(const Event &e, const gridlock_PedCue &cue) {
    gridlock_PedListener crowd[NPC_N];
    gridlock_PedPulse pulses[NPC_N];
    const auto source = walkPoint(e.p);
    auto sample = [&](int first) {
      for (int i = first; i < NPC_N; ++i) {
        const auto &n = npc[i];
        const bool cross = e.type == EV_HORN && up(n) && n.link >= 0 && (size_t)n.link < net.link.size() && at(n.link).kind == WalkNet::CROSS;
        crowd[i] = {walkPoint(n.p), n.on, up(n), upset(n), cross};
      }
      gridlock_Rng random{r.s};
      bloodCall<grid_ped_listen>(&random, &cue, &source, crowd + first, NPC_N - first, pulses + first, NPC_N - first);
      r.s = random.s;
    };
    sample(0);
    for (int i = 0; i < NPC_N; ++i) {
      auto &n = npc[i];
      if (e.type == EV_EXPLODE) {
        const auto &p = crowd[i].position;
        if (n.on != crowd[i].active || n.p.x != p.x || n.p.y != p.y || n.p.z != p.z) sample(i);
        if (pulses[i].level > 0) hit(i, n.p + vec3{0, .8f, 0}, lifeVec(pulses[i].force), pulses[i].level);
        continue;
      }
      const auto &a = pulses[i];
      if (a.level <= 0) continue;
      startle(n, e.p, a.level);
      // A horn can have several speakers. Their chance draws must stay
      // interleaved with speak(), which advances the same random stream.
      if (a.voice >= 1 || (a.voice > 0 && r.chance(a.voice))) speak(n, e.type == EV_HORN ? L_HORN : L_CRASH);
    }
  }
  void hear(float dt, bool bailed) {
    lastFilmer = filmedEvent = -1;
    static_assert(EV_CRASH == 0 && EV_PED_HIT == 1 && EV_SHOT == 3 && EV_PUNCH == 4 && EV_JACK == 5 && EV_HORN == 8 && EV_PROP == 9 &&
                  EV_WRECKED == 10 && EV_EXPLODE == 11 && EV_TRICK == 12 && EV_BAIL == 13 && EV_WASTED == 14 &&
                  EV_SPLASH == 16 && EV_AIR == 18 && PED_HERO == 1000);
    gridlock_BusEvent events[256];
    gridlock_PedCue cues[256];
    size_t count = 0;
    for (const Event &e : gEvents.last) {
      // Blood validates boolean fields even in mutable output slices on entry.
      cues[count] = {};
      events[count++] = {e.type, e.p.x, e.p.y, e.p.z, e.mag, e.who, e.by, e.wallNormal.x, e.wallNormal.y, e.wallNormal.z};
    }
    gridlock_PedHearing state{calling, gawkT, wasBailed};
    if (bloodCall<grid_ped_hearing>(&state, dt, bailed, events, count, cues, count)) gasp(me, L_GASP);
    wasBailed = state.bailed;
    calling = state.calling;
    size_t i = 0;
    for (const Event &e : gEvents.last) {
      const auto &q = cues[i++];
      switch (q.kind) {
        case EV_SHOT: alarm(e.p, q.reach, L_GUN, q.amount); break;
        case EV_EXPLODE:
          heardNearby(e, q);
          alarm(e.p, q.reach, L_BOOM, q.amount);
          break;
        case EV_PUNCH: brawl(e.p, e.who); break;
        case EV_JACK:
        case EV_PROP:
        case EV_CRASH:
        case EV_HORN: heardNearby(e, q); break;
        case EV_PED_HIT: struck(e); break;
        case EV_TRICK:
        case EV_AIR: applaud(e.p, q.amount, q.reach, L_STUNT); break;
        case EV_BAIL: gasp(e.p, L_GASP); break;
        case EV_SPLASH: gasp(e.p, L_SPLASH); break;
      }
      if (q.film) {
        lastFilmer = filmCrash(e.p);
        if (lastFilmer >= 0) filmedEvent = int(i-1);
        else gather(e.p, q.gather, q.share, L_LOOK, true);
      } else if (q.gather > 0) gather(e.p, q.gather, q.share, q.kind == EV_SPLASH ? L_SPLASH : L_LOOK);
      if (q.report > 0) report(e.p, q.report, q.probability);
    }
    gawkT = state.watching;
  }
  // A fight breaks out: some leave, some watch, somebody always knows better.
  void brawl(vec3 at, int victim) {
    static_assert(NPC_N == 72 && sizeof(heard) / sizeof(*heard) == 32);
    gridlock_PedSpectator people[NPC_N]{};
    gridlock_PedFightEffect effects[NPC_N]{};
    for (int i = 0; i < NPC_N; ++i) {
      const auto &n = npc[i];
      auto &p = people[i];
      p.position = walkPoint(n.p);
      p.active = n.on;
      p.eligible = up(n) && !upset(n) && !n.puppet;
      p.talking = n.say != nullptr;
      p.speaking = n.sayT;
      p.choice = -1;
      effects[i].guts = n.guts;
    }
    constexpr int size = sizeof(L_FIGHT_v) / sizeof(*L_FIGHT_v);
    gridlock_PedPhrase phrases[size];
    gridlock_PedRecall memory[size];
    const int count = fightT > 0 ? 0 : size;
    for (int i = 0; i < count; ++i) {
      const auto *text = L_FIGHT_v[i];
      int id = i;
      for (int j = 0; j < i; ++j)
        if (L_FIGHT_v[j] == text) { id = j; break; }
      uint32_t mask = 0;
      for (int j = 0; j < 32; ++j)
        if (heard[j] == text) mask |= 1u << j;
      phrases[i] = {(uint32_t)strlen(text), mask != 0};
      memory[i] = {id, mask};
    }
    gridlock_Rng random{r.s};
    const auto centre = walkPoint(at), listener = walkPoint(me);
    const auto plan = bloodCall<grid_ped_brawl>(&random, &centre, &listener, fightT, victim, (uint32_t)(heardAt & 31),
                                                people, NPC_N, effects, NPC_N, phrases, count, memory, count);
    r.s = random.s;
    for (int i = 0; i < NPC_N; ++i) {
      const auto &e = effects[i];
      if (!e.alert) continue;
      auto &n = npc[i];
      startle(n, at, e.alert);
      if (e.dread > 0) {
        n.dread = e.dread;
        n.from = at;
        n.fuss = 7;
        n.lines = &L_FLEE;
      } else if (people[i].choice >= 0) {
        heard[heardAt++ & 31] = n.say = L_FIGHT_v[people[i].choice];
        n.sayT = people[i].speaking;
        spokenLine(n,L_FIGHT);
      }
    }
    fightT = plan.cooldown;
    if (plan.gather > 0) {
      gather(at, plan.gather, .45f, L_FIGHT);
      report(at, plan.report, .4f);
      noiseAt(SX_OOH, at, .22f, r.r(.95f, 1.05f));
    }
  }
  // A vehicle ran into somebody.
  void struck(const Event &e) {
    static_assert(DR_PLAYER == 0);
    if (e.who < 0 || e.who >= NPC_N) {
      if (e.by != 0) gather(e.p, 22, .4f, L_LOOK);
      return;
    }
    Npc &n = npc[e.who];
    if (!n.on || gTime - hitT[e.who] < .03f || n.rag >= 0) return;
    gridlock_PedImpactCar active[VEH_MAX];
    int count = 0;
    for (int i = 0; i < VEH_MAX; ++i) {
      const auto &q = cars.v[i];
      if (!q.on) continue;
      const vec3 local = q.local(n.p);
      const auto &half = q.s().half;
      active[count++] = {walkPoint(q.p), walkPoint(q.v), local.x, local.z, half.x, half.z, i, q.driver};
    }
    const auto point = walkPoint(n.p);
    gridlock_Rng random{r.s};
    const auto a = bloodCall<grid_ped_impact>(&random, &point, e.mag, upset(n), active, count);
    r.s = random.s;
    if (a.car < 0) return;
    if (a.brace > 0) {
      n.slide = lifeVec(a.impulse);
      n.stun = a.stun;
      n.react = 1;
      n.braceT = a.brace;
      n.braceCar = a.car;
      speak(n, L_DODGE);
      shout(n, .3f);
      if (a.dread > 0) {
        n.dread = a.dread;
        n.from = cars.v[a.car].p;
        n.fuss = a.fuss;
      }
      return;
    }
    const int companion = n.mate >= 0 ? npc[n.mate].id : 0;
    hit(e.who, n.p + vec3{0, a.height, 0}, lifeVec(a.impulse), a.damage);
    n.roadInjury = bloodCall<grid_medic_crash>(&medic,n.id,companion,a.damage,n.hp);
    if (n.rag >= 0) rag[n.rag].swept(lifeVec(a.velocity), n.p.y);
    n.by = a.driver;
    for (auto &m : folk())
      if (up(m) && !upset(m) && len(m.p - n.p) < a.alert) startle(m, n.p, .8f);
    noiseAt(SX_OOH, n.p, .3f, r.r(.9f, 1.05f));
    gather(n.p, a.gather, .5f, L_LOOK);
    if (a.report > 0) report(n.p, a.report, .7f);
  }

  // ---- being hit ----
  // A free ragdoll. When all are taken, whoever has been lying still the longest, best out of sight, goes on lying there without one.
  int limp(int i) {
    npc[i].roadInjury = {};
    dropHat(npc[i].look, npc[i].lk, npc[i].p, npc[i].yaw, npc[i].v);
    for (int k = 0; k < RAG_N; k++)
      if (ragOf[k] < 0) {
        ragOf[k] = i;
        return k;
      }
    int b = -1;
    float bs = -1;
    for (int k = 0; k < RAG_N; k++) {
      const Npc &n = npc[ragOf[k]];
      float s = rag[k].t + rag[k].still * 3 + (n.hp <= 0 ? 4 : 0) + (seen(n.p) ? 0 : 30) + len(n.p - me) * .1f;
      if (rag[k].upT >= 0) s += 6;
      if (s > bs) {
        bs = s;
        b = k;
      }
    }
    Npc &o = npc[ragOf[b]];
    vec3 u = flat(rag[b].p[J_NECK] - rag[b].p[J_PELVIS]);
    if (rag[b].upT >= 0) {
      o.p = rag[b].foot;
      o.yaw = rag[b].yaw;
      o.rag = -1;
      o.v = {0, 0, 0};
      resume(o);
    } else {
      o.yaw = toYaw(u) + PI;
      o.rag = -1;
      o.mode = M_DOWN;
      o.downT = 6;
    }
    ragOf[b] = i;
    return b;
  }
  bool woundCue(Npc &n, bool rising) {
    if (n.hp <= 0 || n.blood <= 0) return true;
    const auto cue = bloodCall<grid_emergency_wound>(&n.emergency, gTime, n.hp, n.blood, n.bleed, rising);
    return (cue && voiceCue(n, cue)) || snd.streetAudio.active(n.id, gTime);
  }
  // A blow at a point, dv is the change of speed it gives, dmg how much of him it takes (1 is all). Light ones stagger, harder ones floor him.
  void hit(int i, vec3 at_, vec3 dv, float dmg, bool bullet = false, float bleedAdd = 0.f, float push = 0.f,
           int zone = 0, const Skel *observed = nullptr, bool voiceImpact = true, bool punched = false) {
    if (i >= NPC_N) {
      lawHit(i, at_, dv, dmg, bullet, zone, observed);
      return;
    }
    Npc &n = npc[i];
    if (!n.on) return;
    hitT[i] = gTime;
    static_assert(M_SIT==3 && M_COWER==6 && M_FIGHT==8 && M_DIVE==9 && M_DOWN==10 && M_HANDS==12);
    const gridlock_ImpactFrame frame{pedVec(n.p),pedVec(dv),gTime,n.yaw,n.look.scale,dmg,zone,
                                     bullet,n.look.fem,observed!=nullptr,n.rag>=0,pedVec(at_-(observed?observed->j[J_PELVIS]:n.p))};
    const gridlock_CivilContact contact{pedVec(n.v),n.hp,n.blood,n.bleed,bleedAdd,n.sp,n.stun,n.react,
                                        n.guts,at_.y,n.wounds,n.mode,n.kit,n.puppet};
    const auto impact=bloodCall<grid_civil_impact>(&n.balance,&frame,&contact);
    n.hp=impact.hp;
    n.wounds=impact.wounds;
    n.blood=impact.blood;
    n.bleed=impact.bleed;
    if (!impact.alive) n.sayT = 0;
    const auto cue = voiceImpact && !impact.ignore ? bloodCall<grid_emergency_hit>(&n.emergency, gTime, n.hp, dmg, zone, bullet) : 0u;
    if (punched && !impact.ignore) bloodCall<grid_street_memory>(&n.encounter,113u,gTime);
    const bool voiced = !voiceImpact || (cue && punched && cue==82 && voiceCue(n,113)) || (cue && voiceCue(n, cue)) || snd.streetAudio.active(n.id, gTime);
    n.by=0;
    n.foe=-1;
    const auto from=lifeVec(impact.source);
    if (n.rag >= 0) {
      if (rag[n.rag].upT >= 0) {
        Skel s = rag[n.rag].skel(n.look);
        rag[n.rag].start(s, {0, 0, 0});
      }
      rag[n.rag].blood = n.blood;
      rag[n.rag].bleed = n.bleed;
      bullet ? rag[n.rag].pierce(at_, dv, 1 / 120.f, push) : rag[n.rag].hit(at_, dv);
      return;
    }
    if (impact.ignore) return;
    const Skel s = impact.observed ? *observed
                 : impact.seated   ? walkSkel(n.p,n.yaw,n.phase,0,0,0,true,n.look,n.id)
                 : impact.roll     ? clipSkel(n.p,n.yaw,CL_ROLL,n.a,n.look)
                 : impact.cower    ? cowerSkel(n.p,n.yaw,n.a,n.id,gTime,n.look)
                 : impact.hands_up ? clipSkel(n.p,n.yaw,CL_HANDSUP,.5f,n.look)
                                   : walkSkel(n.p,n.yaw,n.phase,n.sp,impact.walk_react,0,false,n.look,n.id);
    if (impact.drop) letGo(n.look,n.lk,n.hold,s,n.yaw,n.v,n.droppedBag);
    if (impact.stays) {
      if (impact.seated) unseat(n);
      n.slide=lifeVec(impact.slide);
      n.stun=balanceSpace(n.balance,impact.probe,impact.stun);
      n.react=impact.react;
      if (!voiced) {
        speak(n,impact.angry ? L_ANGRY : bullet ? L_AGONY : L_HURT,true);
        cry(n,SX_HURT,impact.volume);
      }
      if (!impact.angry) provoke(i,from);
      return;
    }
    part(i);
    if (!n.vendor) leave(n);
    int q = limp(i);
    n.rag = q;
    n.mood = impact.mood;
    n.mode = M_WALK;
    n.act = AC_NONE;
    n.hold = HD_NONE;
    n.kit &= KT_LEFT | KT_DOG;
    n.stun = n.dread = n.downT = 0;
    n.cheer = n.clap = 0;
    n.from = from;
    rag[q].start(s, n.v);
    rag[q].blood = n.blood;
    rag[q].bleed = n.bleed;
    bullet ? rag[q].pierce(at_, dv, 1 / 120.f, push, impact.staggered) : rag[q].hit(at_, dv);
    if (impact.alive) {
      const bool agony = impact.audible && bullet && r.chance(.45f);
      if (!voiced) {
        if (impact.audible) cry(n,agony ? SX_AGONY : SX_HURT,.95f);
        speak(n,bullet ? L_AGONY : L_HURT,true);
      }
    }
  }
  // Hit, and still standing: some have had enough of this town.
  void provoke(int i, vec3 from) {
    Npc &n = npc[i];
    if (n.puppet) return;
    bool armed = hero.weapon >= WP_PISTOL;
    if (n.guts > (armed ? .97f : .62f) && !(n.kit & (KT_PRAM | KT_DOG)) && hero.veh < 0) {
      part(i);
      if (!n.vendor) leave(n);
      n.mode = M_FIGHT;
      n.t = 0;
      n.a = 9;
      n.b = 0;
      n.kit &= ~KT_UMBRELLA;
      n.hold = HD_NONE;
      n.fuss = r.r(12, 26);
      n.next = -1;
      if (!snd.streetAudio.active(n.id, gTime)) speak(n, L_ANGRY, true);
    } else {
      n.dread = .35f;
      n.from = from;
      n.fuss = 9;
      n.lines = &L_FLEE;
    }
  }
  // What the owner has to say depends on what he has just lost.
  static const Lines &robbed(int car) {
    const int k = car >= 0 ? cars.v[car].kind : 0;
    return k >= VK_SPORTBIKE ? L_JACKBIKE : k == VK_BUS ? L_JACKBUS : k == VK_TRUCK || k == VK_VAN ? L_JACKTRUCK : k == VK_POLICE ? L_JACKCOP : L_JACKED;
  }
  // Puts somebody on the ground here who was somewhere else until now: a driver pulled out of his car. from: his pose this instant; car: what he fell out of.
  int eject(vec3 p, float yaw, const Look &k, const Skel *from = nullptr, vec3 v = {0, 0, 0}, int car = -1, bool robbery = true) {
    int i = slot();
    if (i < 0) {
      float b = 0;
      for (int q = 0; q < NPC_N; q++)
        if (npc[q].rag < 0 && !npc[q].puppet) {
          float s = len(npc[q].p - p) + (seen(npc[q].p) ? 0 : 80) + (npc[q].want == 0 ? -200 : 0);
          if (s > b) {
            b = s;
            i = q;
          }
        }
      if (i < 0) return -1;
      drop(i);
    }
    Npc &n = npc[i];
    n = Npc();
    n.on = true;
    n.id = ++ids & 0x7fff;
    n.look = k;
    n.look.hold = 0;
    if (n.look.bag == 2 || n.look.bag == 3) n.look.bag = 0;
    n.lk = gWardrobe.put(n.look);
    n.p = p;
    n.yaw = yaw;
    n.dir = yawDir(yaw);
    n.guts = r.f();
    n.want = r.r(1.2f, 1.6f);
    n.stopT = 60;
    n.link = net.find(p, 34);
    // This impulse only creates the fall. The robbery or wound owns the voice.
    hit(i, p + vec3{0, 1.1f, 0}, yawDir(yaw) * 2.6f + vec3{0, .4f, 0}, .05f, false, 0, 0, 0, nullptr, false);
    n.car = car;
    n.mood = false;
    n.sayT = 0;
    if (robbery) speak(n, robbed(car), true);
    if (from && n.rag >= 0) rag[n.rag].start(*from, v, {0, 0, 0}, car);
    return i;
  }
  // Shot behind the wheel: he works himself out of the open door from the pose he sits in, hands first, and goes on crawling from there.
  int crawlOut(Vehicle &c, const Look &k, const Skel &seat, vec3 out) {
    const int joint = c.wound;
    const int i = eject(c.at(c.s().door), atan2f(out.z, out.x), k, &seat, c.v, c.id, false);
    if (i < 0) return i;
    takeAlong(i, c);
    Npc &n = npc[i];
    n.car = -1, n.limp = n.guarding = 0;
    if (!woundCue(n, false)) speak(n, L_AGONY, true), cry(n, SX_AGONY, .9f);
    if (n.rag >= 0) rag[n.rag].leave(out, c.p.y, joint);
    return i;
  }
  // A driver gets out of his car by himself and stands at p. mood 0: he is angry and has a word with the player, 1: he runs for it. Returns his slot or -1.
  void takeAlong(int i, Vehicle &c) {  // whoever leaves this car takes his wounds along
    if (i >= 0 && c.wound >= 0) {
      Npc &n = npc[i];
      n.hp = std::min(n.hp, c.crew), n.blood = c.blood, n.bleed = c.bleed, n.wounds++, n.mood = false;
      if (c.wound >= J_HIPL && c.wound <= J_HIPR + 2) n.legSide = c.wound >= J_HIPR ? 1 : -1, n.limp = 24;
      if (c.wound >= J_SHL && c.wound <= J_SHR + 2) n.armSide = c.wound >= J_SHR ? 1 : -1, n.guarding = 60;
      gMine[n.id & 1023] = c.shotAt;
      if (n.rag >= 0) rag[n.rag].blood = n.blood, rag[n.rag].bleed = n.bleed, rag[n.rag].woundJ = c.wound;
    }
    c.crew = c.blood = 1, c.bleed = 0, c.wound = -1, c.shotAt = -999;
  }
  int stepOut(vec3 p, float yaw, const Look &k, int mood) {
    int i = slot();
    if (i < 0) {
      float b = 0;
      for (int q = 0; q < NPC_N; q++)
        if (npc[q].rag < 0 && !npc[q].puppet) {
          float s = len(npc[q].p - p) + (seen(npc[q].p) ? 0 : 80);
          if (s > b) {
            b = s;
            i = q;
          }
        }
      if (i < 0) return -1;
      drop(i);
    }
    Npc &n = npc[i];
    n = Npc();
    n.on = true;
    n.id = ++ids & 0x7fff;
    n.look = k;
    n.look.hold = 0;
    if (n.look.bag == 2 || n.look.bag == 3) n.look.bag = 0;
    n.lk = gWardrobe.put(n.look);
    n.p = n.was = p;
    n.gy = p.y;
    n.yaw = yaw;
    n.dir = yawDir(yaw);
    n.guts = mood ? .2f : r.r(.5f, 1);
    n.want = r.r(1.2f, 1.6f);
    n.stopT = 60;
    n.link = net.find(p, 34);
    if (mood) {
      n.dread = .15f;
      n.from = me;
      n.fuss = r.r(7, 12);
      n.lines = &L_FLEE;
    } else if (n.guts > .72f && hero.veh < 0 && hero.weapon < WP_PISTOL) {
      n.mode = M_FIGHT;
      n.a = 9;
      n.fuss = r.r(8, 15);
      if (!voiceCue(n,69)) speak(n, L_ANGRY, true);
    } else {
      n.mode = M_ACT;
      n.act = AC_REST;
      n.goal = p;
      n.face = yaw;
      n.fuss = r.r(5, 9);
      look(n, me + vec3{0, 1, 0}, 6);
      if (!voiceCue(n,69)) speak(n, L_ANGRY, true);
      shout(n, .4f);
    }
    return i;
  }
  // For the police and the missions: somebody who does only what the caller says. The caller writes p, v, yaw, pose, a and b each tick; walking, falling over
  // and drawing are done here.
  int hire(const Look &k, vec3 p, float yaw) {
    int i = slot();
    if (i < 0)
      for (int q = 0; q < NPC_N; q++)
        if (npc[q].on && npc[q].rag < 0 && !npc[q].puppet && len(npc[q].p - me) > 25 && !seen(npc[q].p)) {
          drop(q);
          i = q;
          break;
        }
    if (i < 0) return -1;
    Npc &n = npc[i];
    n = Npc();
    n.on = n.puppet = true;
    n.id = ++ids & 0x7fff;
    n.look = k;
    n.lk = gWardrobe.put(k);
    n.p = p;
    n.yaw = yaw;
    n.mode = M_PUPPET;
    return i;
  }
  void release(int i) {
    Npc &n = npc[i];
    n.puppet = false;
    n.link = net.find(n.p, 34);
    n.guts = r.f();
    if (n.mode == M_PUPPET) resume(n);
  }
  // A passer-by keeps her own body, gait and collision response throughout.
  static constexpr int M_MEDIC = 14;
  gridlock_StreetMedic medic{};
  gridlock_MedicPerson medicPerson(const Npc &n) const {
    return {walkPoint(n.p), n.id, n.mode, n.chatActor, n.mate, n.hp, n.blood, n.bleed, n.limp,
            n.sp, n.sayT, bool(n.look.fem), !n.puppet && (n.rag >= 0 ? !rag[n.rag].wet && rag[n.rag].upT < 0 : n.mode == M_DOWN),
            n.puppet || n.vendor || n.clerk || n.guest || n.thief || n.post >= 0 || n.site >= 0 ||
            n.act != AC_NONE || n.kit != 0 || n.look.hold != 0 || n.hold != HD_NONE || n.social.weight > 0,
            upset(n) || n.dread > 0 || n.stun > 0 || n.guarding > 0, n.say != nullptr,
            n.roadInjury, n.rag < 0 || rag[n.rag].settled()};
  }
  void medicStep(float dt, int officerPatient) {
    static_assert(M_PUPPET == 13 && M_WALK == 0 && M_GAWK == 7 && EV_SHOT == 3 && EV_PUNCH == 4 && EV_EXPLODE == 11);
    const auto player = walkPoint(hero.p);
    for (const Event &e : gEvents.last) {
      if (e.type != EV_SHOT && e.type != EV_EXPLODE && e.type != EV_PUNCH) continue;
      const auto source = walkPoint(e.p);
      bloodCall<grid_medic_alert>(&medic, e.type, &source, &player);
    }
    if (!bloodCall<grid_medic_poll>(&medic, dt, hero.aim > .3f && hero.weapon >= WP_PISTOL, officerPatient)) return;
    gridlock_MedicPerson people[NPC_N]{};
    for (int i = 0; i < NPC_N; ++i) if (npc[i].on) people[i] = medicPerson(npc[i]);
    if (!bloodCall<grid_medic_find>(&medic, people, NPC_N, &player, officerPatient)) return;
    auto &a = npc[medic.who], &n = npc[medic.slot];
    gridlock_MedicCar lane[VEH_MAX];
    int count = 0;
    for (const auto &c : cars.v) if (c.on)
      lane[count++] = {walkPoint(c.local(n.p)),walkPoint(c.local(a.p)),walkPoint(c.local(c.p+c.v)),walkPoint(c.s().half)};
    const bool clear = bloodCall<grid_medic_lane>(lane,count) && W.clear(a.p + vec3{0,1.35f,0}, n.p + vec3{0,.45f,0});
    const auto plan = bloodCall<grid_medic_act>(&medic, people, NPC_N, &player, officerPatient, clear);
    if (plan.leave) {
      const float dread = a.dread;
      resume(a);
      a.dread = dread;
    }
    if (plan.treat) {
      n.roadInjury.aided = true;
      n.bleed = plan.bleed;
      n.limp = plan.limp;
      if (n.rag >= 0) rag[n.rag].bleed = plan.bleed;
    }
    if (!medic.engaged) return;
    if (plan.enter) {
      if (!medic.volunteer && !a.chatActor) a.chatActor = 37;
      a.mode = M_MEDIC;
      a.think = a.t = a.stuck = 0;
      a.was = a.p;
    }
    a.goal = n.p;
    look(a,n.p,.2f);
    if (plan.cue) bloodCall<grid_medic_voice>(&medic,plan.cue,voiceCue(a,plan.cue));
  }
  // ---- one person, one tick ----
  static float kerbSide(const WalkNet::Link &l) { return l.hi > -l.lo ? -1.f : 1.f; }  // which hand the road is on: 1 right, -1 left
  void unseat(Npc &n) {
    vec3 f = yawDir(n.yaw) * (n.b < 0 ? -.55f : .55f);
    n.p += f;
    n.p.y = W.ground(n.p.x, n.p.z, n.p.y + .2f).y;
    n.a = n.b = 0;
  }
  void sit(Npc &n, const Site &s) {
    n.mode = M_SIT;
    n.p = s.p;
    n.yaw = n.face = s.yaw;
    n.a = 0;
    n.b = s.kind == ST_PICNIC ? -1.f : 0.f;
    n.v = n.slide = {0, 0, 0};
    n.sp = 0;
  }
  bool aimedAt(const Npc &n) const {
    if (hero.aim < .6f || hero.weapon < WP_PISTOL || hero.veh >= 0) return false;
    vec3 d = n.p + vec3{0, 1.1f, 0} - (me + vec3{0, 1.5f, 0});
    float L = len(d);
    return L < 13 && dot(d / std::max(L, .1f), norm(hero.look)) > cosf(std::min(.5f, .45f / std::max(L, .8f) + .05f));
  }

  // Cars that are about to go through somebody: he throws himself aside at the last moment, or steps back in time.
  // Apply effects in slot order. Voices and ragdolls draw from the same
  // stream as site release, so their random calls stay next to those effects.
  void reactToCar(const Vehicle &c, float speed, const gridlock_PedReaction &a) {
    enum { Startled = 1, Passing, Freeze, Sidestep, Fall, Dive };
    const int i = a.slot;
    auto &n = npc[i];
    pairDanger(i, c);
    if (a.kind == Startled) {
      startle(n, c.p, a.react);
      return;
    }
    bloodCall<grid_social_incident>(&n.social, gTime, true, c.driver == DR_PLAYER, false);
    const vec3 out = lifeVec(a.probe), eye = n.p + vec3{0, .8f, 0};
    if (a.kind == Passing) {
      n.cool = a.cool;
      n.react = a.react;
      look(n, c.p, 2);
      if (n.mode == M_SIT) return;
      if (W.ray(eye, out, 1.6f, true) > 1.3f && W.ground(n.p.x + out.x, n.p.z + out.z, n.p.y + .4f).y > n.p.y - .4f)
        n.slide = lifeVec(a.primary.slide);
      if (r.chance(.5f)) speak(n, L_DODGE);
      if (r.chance(.4f)) shout(n, .3f);
      if (a.worry && r.chance(.6f)) {
        n.dread = .5f;
        n.from = c.p;
        n.fuss = 5;
        n.lines = &L_DODGE;
      }
      return;
    }
    const bool reverse = W.ray(eye, out, 2.4f, true) < 2.2f && W.ray(eye, -out, 2.6f, true) > 2.5f && a.reverse;
    const auto &escape = reverse ? a.opposite : a.primary;
    n.dodged = c.gen;
    look(n, c.p, 2);
    if (a.report) gEvents.push(EV_PED_SCARED, n.p, speed, i, 0);
    if (a.kind == Freeze || a.kind == Sidestep) {
      n.react = a.react;
      n.cool = a.cool;
      n.slide = lifeVec(escape.slide);
      if (a.kind == Freeze) n.stun = a.stun;
      speak(n, L_DODGE, true);
      return;
    }
    if (n.mode == M_SIT) unseat(n);
    part(i);
    if (!n.vendor) leave(n);
    if (a.kind == Fall) {
      const int q = limp(i);
      Skel k = walkSkel(n.p, n.yaw, n.phase, n.sp, 1, 0, false, n.look, n.id);
      n.rag = q;
      n.mode = M_WALK;
      n.cheer = n.clap = 0;
      const vec3 lateral = reverse ? -out : out;
      const vec3 spin = lifeVec(a.primary.slide) * (reverse ? -1.f : 1.f);
      rag[q].start(k, lateral * r.r(3.f, 3.9f) + lifeVec(a.primary.direction) + vec3{0, r.r(1.5f, 2.1f), 0}, spin * r.r(-1.4f, -.7f));
    } else {
      n.mode = M_DIVE;
      n.a = n.t = 0;
      n.dir = lifeVec(escape.direction);
      n.yaw = escape.yaw;
      n.slide = lifeVec(escape.slide);
    }
    n.from = c.p;
    n.hold = HD_NONE;
    n.kit &= KT_LEFT | KT_DOG;
    n.act = AC_NONE;
    speak(n, L_DODGE, true);
    shout(n, .4f);
  }
  void threats(float dt) {
    static_assert(DR_NONE == -1 && DR_PLAYER == 0 && DR_CIVIL == 1 && DR_COP == 2 && DR_RACER == 3 && DR_GANG == 4);
    gridlock_PedWitness crowd[NPC_N];
    gridlock_PedReaction plans[NPC_N]{};  // Mutable slices enter Blood with valid boolean values.
    for (const auto &c : cars.v) {
      const float speed = len(flat(c.v));
      if (!c.on || speed < 2.4f || len(c.p - me) > 95) continue;
      const auto h = c.s().half;
      const float reach = speed * 1.5f + h.x + h.z + 6.f;
      const gridlock_PedThreat vehicle{walkPoint(c.p), walkPoint(c.v), walkPoint(h), speed, c.gen, c.driver};
      int first = 0;
      while (first < NPC_N) {
        int count = 0;
        for (int i = first; i < NPC_N; ++i) {
          const auto &n = npc[i];
          if (!up(n) || fabsf(n.p.y - c.p.y) > 2.5f || fabsf(n.p.x - c.p.x) > reach || fabsf(n.p.z - c.p.z) > reach) continue;
          crowd[count++] = {walkPoint(n.p), i, (uint32_t)n.id, n.dodged, n.guts, n.stun, n.cool, n.react, n.mode == M_SIT, (n.kit & KT_PRAM) != 0};
        }
        if (!count) break;
        const auto actions = bloodCall<grid_ped_threats>(&vehicle, crowd, count, plans, count);
        first = NPC_N;
        for (size_t j = 0; j < actions; ++j) {
          const auto &a = plans[j];
          reactToCar(c, speed, a);
          // Reserving a ragdoll may have returned another person to their feet.
          if (npc[a.slot].rag >= 0) first = a.slot + 1;
        }
      }
    }
    (void)dt;
  }
  enum CounterEvent { Visit, Browse, SelectItem, Purchase, Damage };
  void counterTalk(Npc &n, CounterEvent event) {
    if (!n.vendor || !up(n) || n.mode != M_STAND || n.dread > 0 || n.stun > 0 ||
        hero.dead || hero.busted || hero.veh >= 0 || snd.streetAudio.takes.empty()) return;
    const float d = len(n.p - hero.p);
    const bool near = d < (event == Damage ? 10.f : gInside == 0 ? 6.f : n.clerk ? 4.f : 2.8f) &&
                      (event != Visit || (spd < 2.4f && hero.aim < .3f &&
                       W.clear(n.p + vec3{0,1.55f,0}, hero.p + vec3{0,1.45f,0})));
    bool serving = false;
    if (near && !n.clerk)
      for (const auto &other : folk())
        if (other.on && other.act == AC_BUY && other.mode == M_ACT && len(other.p - n.p) < 3.2f) {
          serving = true;
          break;
        }
    const gridlock_CounterVisit visit{gTime, event, near, n.sayT > 0, serving, d, n.social.incident, n.social.wary,
                                      snd.streetAudio.start, snd.streetAudio.until};
    if (unsigned cue = bloodCall<grid_place_counter>(&n.counter, &visit)) {
      if (voiceCue(n, cue)) hushT = std::max(hushT, n.sayT);
    }
  }
  // GSV1 pairs reuse the chatter clock and the normal voice mixer. The
  // second line only becomes eligible after the first was really accepted.
  gridlock_StreetPair exchange{};
  void pairDanger(int i, const Vehicle &c) {
    auto &n = npc[i];
    const int other = n.mode == M_SIT ? n.pal : n.mate;
    if (other < 0 || other >= NPC_N || !up(n) || !up(npc[other])) return;
    auto &m = npc[other];
    if (!bloodCall<grid_street_pair_near_car>(len(n.p-c.p), n.p.y-c.p.y, len(n.p-m.p), n.act)) return;
    const vec3 cabin = c.at({0, c.s().cy, 0});
    const gridlock_PairWitness w{i, n.id, other, m.id, W.clear(n.p + vec3{0,1.45f,0}, cabin)};
    auto &audio = snd.streetAudio;
    const auto plan = bloodCall<grid_street_pair_alert>(&exchange, &w, gTime, audio.written.load(std::memory_order_relaxed));
    if (plan.glance > 0) {
      look(n, cabin, plan.glance);
      n.pairQuietUntil = m.pairQuietUntil = plan.quiet_until;
    }
    if (plan.cut >= 0) {
      audio.until = gTime;
      npc[plan.cut].sayT = 0;
      hushT = plan.defer;
    }
  }
  bool pairedChatter() {
    auto &audio = snd.streetAudio;
    if (audio.takes.empty()) return false;
    static_assert(AC_NONE == 0 && AC_CHAT == 8 && AC_BUS == 12 && AC_REST == 18);
    gridlock_StreetPartner people[NPC_N]{};
    for (int i = 0; i < NPC_N; ++i) {
      const auto &n = npc[i];
      const int other = n.mode == M_SIT ? n.pal : n.mate;
      if (!n.on || other < 0 || other >= NPC_N) continue;
      const bool civilian = !n.puppet && !n.thief && !n.vendor && !n.clerk && !n.guest && n.post < 0;
      const bool calm = up(n) && !upset(n) && n.dread <= 0 && n.cool <= 0 && n.stun <= 0 && n.bleed <= 0;
      people[i] = {n.id, other, voiceOf(n.look,n.id), voiceActor(n), len(n.p-me), len(n.p-npc[other].p),
                   n.sayT, civilian && calm && n.hold == HD_NONE, n.mode == M_SIT, n.chatActor != 0 || n.say != nullptr, n.act, gTime < n.pairQuietUntil};
    }
    const gridlock_StreetPairFrame f{gTime, r.s, audio.written.load(std::memory_order_relaxed), spd,
        gInside >= 0 || hero.dead || hero.busted || !gDash.line.empty() || (gTime >= audio.start && gTime < audio.until), hero.aim};
    const auto turn = bloodCall<grid_street_pair_turn>(&exchange, &f, people, NPC_N, audio.takes.data(), audio.takes.size(),
                                                       audio.history, std::size(audio.history));
    hushT = turn.defer;
    if (turn.slot < 0) return hushT > 0;
    Npc &a = npc[exchange.first], &b = npc[exchange.second], &speaker = npc[turn.slot];
    if (!W.clear(a.p + vec3{0,1.3f,0}, b.p + vec3{0,1.3f,0}) ||
        !audio.playIndex(speaker.id, turn.take, people[turn.slot].distance, gTime, speaker.say, speaker.sayT)) return hushT > 0;
    a.chatActor = audio.takes[exchange.opening].actor;
    b.chatActor = audio.takes[exchange.opening + 1].actor;
    hushT = bloodCall<grid_street_pair_played>(&exchange, turn.answering, audio.written.load(std::memory_order_relaxed), gTime, audio.until);
    return true;
  }
  // Now and then somebody near the player says something that fits what he is doing.
  void chatter() {
    if (hushT > 0 || pairedChatter()) return;
    // Keep every slot, even empty ones, so the random starting index
    // sees precisely the same circular order as the rest of the crowd.
    gridlock_PedTalker people[NPC_N]{};
    for (int i = 0; i < NPC_N; ++i) {
      const auto &n = npc[i];
      auto &p = people[i];
      p.up = up(n) && n.mode != M_MEDIC;
      if (!p.up) continue;
      p.upset = upset(n);
      p.puppet = n.puppet;
      p.distance = len(n.p - me);
      p.speed = n.sp;
      p.speaking = n.sayT;
      p.pace = n.slow;
      p.police = n.act == AC_COPS;
      p.phone = n.hold == HD_CALL || n.hold == HD_BOOTH;
      p.vendor = n.vendor;
      p.hail = n.hold == HD_HAIL;
      p.buying = n.act == AC_BUY || n.hold == HD_EAT;
      p.paper = n.hold == HD_PAPER;
      p.photo = n.act == AC_PHOTO;
      p.gawking = n.mode == M_GAWK;
      p.dancing = n.act == AC_DANCE || n.act == AC_NOD;
      p.fan = n.fan;
      p.companion = n.mate >= 0 || (n.mode == M_SIT && n.pal >= 0);
      p.dog = (n.kit & KT_DOG) != 0;
      p.jogging = n.jog;
      p.tourist = n.tourist;
      const int kind = n.link >= 0 && (size_t)n.link < net.link.size() ? at(n.link).kind : WalkNet::SIDE;
      p.bridge = kind == WalkNet::DECK;
      p.crosswalk = n.next >= 0 && (size_t)n.next < net.link.size() && at(n.next).kind == WalkNet::CROSS;
      p.town = kind == WalkNet::TOWN;
      p.park = kind == WalkNet::PATH || kind == WalkNet::DRIVE;
      p.business = n.look.bag == 3 && districtAt(n.p) == DS_MIDTOWN;
    }
    static const Lines *const topics[] = {
        &L_WALK, &L_STARE, &L_THANKS, &L_COPS, &L_PHONE, &L_DECK, &L_DISPATCH, &L_VEND, &L_HAIL, &L_BUY,
        &L_PAPER, &L_LOOK, &L_PIC, &L_DANCE, &L_WATCH, &L_CHAT, &L_DOG, &L_JOG, &L_BRIDGE, &L_TOURIST,
        &L_RAIN, &L_ROAD, &L_JERSEY, &L_PARK, &L_NIGHT, &L_BIZ
    };
    const gridlock_PedAudience scene{spd, gEnv.rain, gEnv.night(), gInside, hero.veh >= 0, hero.mode == PM_FOOT, hero.mode == PM_BOARD};
    gridlock_Rng random{r.s};
    const auto talk = bloodCall<grid_ped_chatter>(&random, &scene, people, NPC_N);
    r.s = random.s;
    hushT = talk.wait;
    if (talk.slot >= 0) {
      auto &n = npc[talk.slot];
      // A pharmacist or a bartender should not advertise the hot-dog cart.
      if (n.clerk && topics[talk.topic] == &L_VEND) return;
      if (n.nightOwl && !n.thief && n.dread <= 0) {
        const auto cue = bloodCall<grid_place_chatter>(talk.topic, n.id, n.guest, gEnv.night(), tick);
        if (cue && voiceCue(n, cue)) return;
      }
      speak(n, *topics[talk.topic]);
    }
  }
  // Something to stop for: whatever is near on this pavement, or just a moment to himself.
  void pause(int i) {
    Npc &n = npc[i];
    static_assert(ST_SEAT == 0 && ST_PICNIC == 1 && ST_BOOTH == 2 && ST_COUNTER == 4 && ST_NEWS == 5 &&
                  ST_BUS == 6 && ST_BUSSEAT == 7 && ST_LEDGE == 8);
    static_assert(AC_NONE == 0 && AC_SHOP == 1 && AC_TEXT == 2 && AC_CALL == 3 && AC_BOOTH == 4 && AC_SMOKE == 5 &&
                  AC_PAPER == 6 && AC_PHOTO == 7 && AC_CHAT == 8 && AC_HAIL == 9 && AC_BUY == 10 && AC_BUS == 12 &&
                  AC_WATCH == 15 && AC_MAP == 17 && AC_REST == 18);
    const auto &l = at(n.link);
    const gridlock_PauseStreet street{
        pedVec(n.p), pedVec(me), pedVec(l.p), pedVec(l.d), l.len, kerbSide(l), gEnv.rain,
        l.kind == WalkNet::SIDE || l.kind == WalkNet::TOWN, l.kind == WalkNet::CROSS || l.kind == WalkNet::DRIVE,
        l.kind == WalkNet::PATH || l.kind == WalkNet::PLAZA, n.jog, n.limp > 0, n.mate < 0, n.lead,
        (n.kit & (KT_PRAM | KT_DOG)) != 0, n.kit != 0, n.look.hold != 0, n.tourist, (n.id & 1) != 0, hero.mode == PM_BOARD};
    gridlock_Rng random{r.s};
    gridlock_PausePlan plan{};
    std::vector<gridlock_PauseSite> nearby;
    enum { Done, Scan, Taxi, Ray, Window, Space };
    for (;;) {
      bloodCall<grid_ped_pause>(&random, &plan, &street, nearby.data(), nearby.size());
      if (plan.request == Done) break;
      nearby.clear();
      const vec3 goal = lifeVec(plan.goal);
      switch (plan.request) {
        case Scan:
          // Preserve survey order. An unstaffed counter still takes part in the draw.
          for (size_t k = 0; k < sites.size(); ++k) {
            const Site &q = sites[k];
            const vec3 d = q.p - n.p;
            if (q.who >= 0 || q.cool > 0 || q.kind == ST_VEND || fabsf(d.x) > 8 || fabsf(d.z) > 8 ||
                fabsf(d.y) > 1.2f || dot(d, l.d) < -1 || crowded(q.p, .5f, i)) continue;
            bool staffed = false;
            if (q.kind == ST_COUNTER)
              for (const auto &m : folk())
                staffed |= m.on && m.vendor && m.mode == M_STAND && len(m.p - q.p) < 3.2f;
            nearby.push_back({pedVec(q.p), q.yaw, q.kind, int(k), staffed});
          }
          break;
        case Taxi: plan.clear = districtAt(n.p) != DS_JERSEY && !blocked(goal, .3f) && !crowded(goal, 1, i); break;
        case Ray: plan.width = W.ray(goal, lifeVec(plan.ray), 5.2f); break;
        case Window: plan.clear = !crowded(goal, .8f, i) && !blocked(goal, .22f); break;
        case Space: plan.clear = !blocked(goal, .3f) && !crowded(goal, .9f, i); break;
        default: std::abort();
      }
    }
    r.s = random.s;
    n.stopT = plan.stop;
    if (plan.activity == AC_NONE) return;
    if (plan.site >= 0) {
      n.site = plan.site;
      sites[n.site].who = i;
    }
    n.mode = M_GO;
    n.goal = lifeVec(plan.goal);
    n.goal.y = n.p.y;
    n.face = plan.yaw;
    n.act = plan.activity;
    n.fuss = plan.duration;
    n.t = n.think = 0;
  }
  static bool blocked(vec3 p, float rad) {
    return solidNear(p, rad, [&](const Solid &s) {
      float u, v;
      return std::max(s.ya, s.yb) > p.y + .3f && s.y0 < p.y + 1.7f && s.local(p.x, p.z, u, v, rad) && s.top(clampf(u, -s.hx, s.hx)) > p.y + .3f;
    });
  }

  // Lying about, then getting up.
  // What a body does to the car it strikes: a dent, cracks in the windscreen, blood where it landed.
  void onBody(const Ragdoll &q) {
    Vehicle &c = cars.v[q.bump.c - &cars.v[0]];
    if (c.s().cls != VC_CAR) return;
    vec3 l = c.local(q.bump.at);
    const VehSpec &s = c.s();
    const float x = clampf(l.x, -s.half.x, s.half.x), top = bodyTop(c.kind, x), rise = bodyTop(c.kind, x + .12f) - bodyTop(c.kind, x - .12f);
    const bool above = l.y > top - .16f && fabsf(l.x) < s.half.x - .08f;
    float base = s.half.x;  // the foot of the windscreen: from the front, the first place where the outline climbs steeply
    while (base > s.seat.x && bodyTop(c.kind, base - .12f) - bodyTop(c.kind, base + .12f) < .07f) base -= .06f;
    const bool screen = above && x > s.seat.x && x < base + .25f, whole = !((c.broken | c.loose) >> VP_GLASS_F & 1);
    const vec3 n = above ? norm(vec3{-rise, .24f, 0}) : qrot(qconj(c.q), q.bump.n);
    float full = 0;
    if (q.bump.v > 3.5f && (gTime - c.bodyT > .12f || (screen && whole))) {
      dent(c, -1, l, n * -1.f, clampf((q.bump.v - 3) * .011f, .01f, .10f), full);
      noiseAt(SX_THUD, q.bump.at, clampf(q.bump.v * .06f, .25f, .9f), r.r(.85f, 1));
      if (screen && !(c.broken >> VP_GLASS_F & 1)) {
        if (q.bump.v > 13)
          tearOff(c, VP_GLASS_F, q.bump.n * -2.f);
        else if (!(c.loose >> VP_GLASS_F & 1)) {
          starGlass(c, l);  // a web of cracks where he struck it, and the pane stays in
          noiseAt(SX_GLASS, q.bump.at, .45f, .8f);
          fx.shards(q.bump.at, c.v * .5f + q.bump.n, 8);
        }
      }
      if (q.bump.v > 5) {
        l.x = x;
        if (above) l.y = top + .012f;
        fx.splash(l, n, clampf(q.bump.v * .016f, .08f, .22f), (int)(&c - &cars.v[0]), c.kind);
      }
      c.bodyT = gTime;
    }
  }
  void spurt(const Ragdoll &q, int id, float dt) {  // a stump spurts with the heart, and the heart gives up
    const uint8_t gone = q.t < 5 && fx.bloodOn && !q.wet ? gBodies.severedMask(id) : 0;
    for (int k = 0; k < 6; k++)
      if (gone >> k & 1 && fmodf(q.t, .62f) < dt) {
        const vec3 o = q.p[Bodies::jointOf(1 << k)];
        fx.burst(o, norm(o - q.p[J_CHEST] + vec3{0, .15f, 0}) * (2.2f * (1 - q.t / 5)), 16, .5f, {.150f, .0035f, .0045f}, .97f, .0065f, Fx::BLOOD, 9.8f, 1.1f);
        fx.stain(o + r.dir() * .08f, .08f + .05f * q.t, .85f);
      }
  }
  static void bleedOn(Npc &n, float dt) {
    if (n.hp <= 0 || n.bleed <= 0) return;
    n.blood = std::max(0.f, n.blood - n.bleed * dt);
    if (n.bleed < MORTAL) n.bleed = std::max(0.f, n.bleed - (.00008f + .012f * n.bleed) * dt);  // small wounds clot
  }
  void ragged(Npc &n, int i, float dt) {
    Ragdoll &q = rag[n.rag];
    n.sayT = n.hp > 0 ? n.sayT - dt : 0;  // the dead have nothing to say
    bleedOn(n, dt);
    const bool bleedingOut = n.hp > 0 && (n.bleed >= MORTAL || n.blood < .5f || (n.bleed > 0 && n.wounds && n.hp < .16f));  // too weak to get up again
    if (bleedingOut && q.upT < 0) {
      q.blood = n.blood;
      q.bleed = n.bleed;
      q.tone = std::min(q.tone, smooth(.04f, .38f, n.blood));
      if (fx.bloodOn && !q.wet && q.t > q.bleedPoolT + 1.15f && n.blood > .04f) {
        q.bleedPoolT = q.t;
        const vec3 wp = q.p[q.woundJ >= 0 && q.woundJ < J_SOL ? q.woundJ : J_CHEST];
        const float lost = 1.f - n.blood;
        fx.stain(wp + r.dir() * (.02f + .03f * lost), .10f + .30f * lost, .65f + .30f * lost);
      }
      if (q.exitT < 0 && q.t > q.down() + .8f && q.t > q.groanT && n.blood > .08f) {  // he moans, cries out, pleads; weaker and further apart as it ebbs away
        q.groanT = q.t + r.r(2.6f, 4.2f) + 2.6f * (1 - n.blood);
        const bool loud = n.blood > .6f && r.chance(.3f);
        const bool words = !loud && n.blood > .3f && r.chance(.4f);
        if (!woundCue(n, false)) {
          cry(n, loud ? SX_AGONY : n.blood < .3f ? SX_DYING : words ? SX_PLEAD : SX_MOAN, (loud ? .95f : .75f) * (.45f + .55f * n.blood));
          if (words) speak(n, L_AGONY, true);
        }
      }
      if (q.exitT < 0 && n.blood > .12f && q.t > q.down() + (q.legShot() ? .7f : 1.5f) && !(gBodies.severedMask(n.id) & (Bodies::SEV_ARM_L | Bodies::SEV_ARM_R))) {  // most try to drag themselves away and leave a trail
        const float was = q.crawled;
        if (q.crawl(dt * (.45f + .4f * n.blood)) && (int)(was * 14) != (int)(q.crawled * 14)) fx.stain(q.p[J_PELVIS] + r.dir() * .04f, r.r(.08f, .15f), .7f);
      }
      if (n.blood <= 0.f) {
        n.hp = 0;
        gBledOut += gMine[n.id & 1023] > gTime - 180 && gMine[n.id & 1023] > 0;
        q.tone = 0;
        q.dieAt = q.t + .8f;
      }
    }
    spurt(q, n.id, dt);
    const bool out = n.hp <= 0;
    if (out && q.settled()) {
      n.downT += dt;
      q.t += dt;
    } else {
      q.step(dt);
      if (q.bump.v > 2.5f) onBody(q);
      if (q.bump.v > 5 && n.hp > 0 && gTime - hitT[i] > .8f) {  // already falling when the car caught him: that hurts no less than on his feet
        n.hp -= sat((q.bump.v - 4) / 13) * r.r(.8f, 1.2f);
        hitT[i] = gTime;
        if (n.hp <= 0) n.blood = 0;
      }
    }
    const gridlock_PedFall fall{q.t, q.down(), q.shot ? q.recoverAt(n.hp) + q.abed() : 0.f,
                                q.upT, q.upT < 0 ? 0.f : q.upFor(), !out && !bleedingOut && bloodCall<grid_medic_ready>(&medic,&n.roadInjury,n.id,q.t), q.settled(),
                                q.shot, q.manner != 0 && n.mode != M_PUPPET, q.exitT >= 0};
    const Vehicle *car = q.upT >= 0 && !n.puppet && n.car >= 0 ? &cars.v[n.car] : nullptr;
    const gridlock_PedReturn person{n.hp, q.slam, n.limp, n.guts, q.upT >= 0 ? len(q.foot - me) : 0.f,
                                    car && car->on ? len(car->p - q.foot) : 0.f,
                                    n.puppet, car != nullptr, car && car->on, n.mood, n.by == 0};
    gridlock_Rng random{r.s};
    const auto plan = bloodCall<grid_ped_recover>(&random, &fall, &person);
    r.s = random.s;
    if (plan.crawl) {
      const float was = q.crawled;
      if (q.crawl(dt) && (int)(was * 17) != (int)(q.crawled * 17)) fx.stain(q.p[J_PELVIS] + r.dir() * .03f, r.r(.055f, .095f), .55f);
    }
    fallEffects(q,out);
    vec3 b = q.p[J_PELVIS];
    if (q.upT >= 0) {
      n.p = q.foot;
      n.yaw = q.yaw;
    } else
      n.p = {b.x, std::min(b.y, W.ground(b.x, b.z, b.y + .3f).y), b.z};
    n.v = n.slide = {0, 0, 0};
    n.sp = 0;
    n.react = 0;
    if (plan.rise) q.rise(true);
    if (!plan.release) return;
    n.yaw = n.face = q.yaw;
    n.dir = yawDir(n.yaw);
    ragOf[n.rag] = -1;
    n.rag = -1;
    n.kit &= ~KT_UMBRELLA;
    n.a = n.b = 0;
    n.limp = bloodCall<grid_medic_limp>(&n.roadInjury,plan.limp);
    n.roadInjury = {};
    n.stun = plan.stun;
    n.gy = n.p.y;
    if (plan.puppet) {
      n.mode = M_PUPPET;
      return;
    }
    if (plan.chase) {
      n.mode = M_CHASE;
      n.t = 0;
      n.fuss = plan.fuss;
      speak(n, robbed(n.car), true);
      shout(n, .5f);
      return;
    }
    if (plan.report) {
      n.car = -1;
      report(n.p, 40, 1);
      resume(n);
      n.dread = plan.dread;
      n.from = car->p;
      n.fuss = plan.fuss;
      n.lines = &L_FLEE;
      return;
    }
    if (plan.provoke) {
      provoke(i, n.from);
      if (n.mode == M_FIGHT) return;
    }
    if (!woundCue(n, true)) speak(n, L_RISE, true);
    resume(n);
    if (n.mode == M_WALK && plan.dread > 0) {
      n.dread = plan.dread;
      n.from = me;
      n.fuss = plan.fuss;
    }
    n.stopT = plan.stop;
  }
  static gridlock_DynamicsVec pedVec(vec3 v) { return {v.x, v.y, v.z}; }
  static vec3 lifeVec(gridlock_DynamicsVec v) { return {v.x, v.y, v.z}; }

  // Read actual travel after world collisions. Puppets use externally supplied velocity.
  static gridlock_PedStride stride(Npc &n, float dt, vec3 origin, float intended, bool puppet) {
    gridlock_PedStride state{n.p.y, n.sp, n.phase, n.stuck, false, false};
    const gridlock_PedStep input{pedVec(n.v), pedVec(n.p - origin), pedVec(n.slide), pedVec(n.p - n.was),
                                 n.gy, intended, n.look.scale, float(n.legSide), n.limp > 0, n.mode == M_FLEE,
                                 n.mode == M_SIT, n.mode == M_DIVE, n.mode == M_FIGHT, puppet};
    bloodCall<grid_ped_stride>(&state, &input, dt);
    n.p.y = state.height;
    n.sp = state.speed;
    n.phase = state.phase;
    return state;
  }
  void heel(Npc &n, float dt) {
    gridlock_PedDog dog{pedVec(n.pet), n.petV, n.petYaw, n.petPh};
    const gridlock_PedLeash leash{pedVec(n.p), n.yaw, n.sp, petSize(n.id)};
    bloodCall<grid_ped_heel>(&dog, &leash, dt);
    n.pet = lifeVec(dog.position);
    n.petV = dog.speed;
    n.petYaw = dog.yaw;
    n.petPh = dog.phase;
    if ((tick + n.id) % 4 == 0) {
      vec3 nn;
      W.collide(n.pet, .17f, .3f, .6f, nn);
      n.pet.y = damp(n.pet.y, W.ground(n.pet.x, n.pet.z, n.p.y + .5f).y, 14, dt * 4);
    }
  }

  // Returns true when the player ran into him.
  bool person(int i, float dt, bool bailed) {
    Npc &n = npc[i];
    if (n.lk < 0) {
      n.lk = gWardrobe.put(n.look);
      n.home = n.goal = n.p;
      n.face = n.yaw;
      n.gy = n.p.y;
      if (n.want == 0) n.mode = M_STAND;
    }
    n.sayT -= dt;
    n.stun -= dt, n.braceT -= dt;
    n.cool -= dt;
    n.eyeT -= dt;
    n.bite -= dt;
    n.limp -= dt;
    n.guarding -= dt;
    n.cheer = std::max(0.f, n.cheer - dt * .42f);
    n.clap = std::max(0.f, n.clap - dt * .3f);
    if (n.rag >= 0) {
      ragged(n, i, dt);
      return false;
    }
    if (n.bleed > 0 && n.wounds) {  // on his feet with a bullet in him: he leaves a trail, and goes down when too much has run out
      const float was = n.blood;
      bleedOn(n, dt);
      if (fx.bloodOn && (int)(was * 160) != (int)(n.blood * 160)) fx.stain(n.p + r.dir() * .1f, r.r(.03f, .07f), .8f);
      if (n.blood < .66f && n.mode != M_DOWN) {
        const vec3 f = len(n.v) > .4f ? norm(flat(n.v)) : yawDir(n.yaw);
        n.wounds--, hit(i, n.p + vec3{0, 1.15f * n.look.scale, 0}, f * 2.4f, 0, true);
        return false;
      }
    }
    if (n.mode == M_DOWN) {
      const auto down = bloodCall<grid_ped_down>(n.downT, n.limp, n.hp, dt);
      n.downT = down.elapsed;
      n.limp = down.limp;
      if (down.resume) resume(n);
      return false;
    }
    if (n.puppet) {
      stride(n, dt, n.p, 0, true);
      return false;
    }
    const vec3 to = flat(n.p - me), at0 = n.p;
    const float d = len(to), dy = me.y - n.p.y;
    const bool near = d < 38, slot_ = (tick + i) % 4 == 0;
    bool hit_ = false;
    if (n.hypeT > 0 && (n.hypeT -= dt) <= 0) {
      if (n.fan || r.chance(.55f))
        n.cheer = std::max(n.cheer, n.hype);
      else
        n.clap = 1;
      if (r.chance(.4f)) speak(n, n.lines ? *n.lines : L_CHEER);
    }
    if (n.dread > 0 && (n.dread -= dt) <= 0 && up(n) && !upset(n)) {
      const Lines *l = n.lines;
      flee(i, n.from, n.fuss);
      if (r.chance(.5f)) speak(n, l ? *l : L_FLEE);
      if (r.chance(.3f)) shout(n, .35f);
    }
    if (slot_ && (tick + i) % 12 == 0 && d < 14 && hero.aim > .3f && up(n) && !upset(n) && hero.weapon >= WP_PISTOL && !hero.dead &&
        W.clear(n.p + vec3{0, 1.5f, 0}, me + vec3{0, 1.3f, 0})) {
      const bool aimed = aimedAt(n) && d < 11;
      if (aimed) bloodCall<grid_social_incident>(&n.social, gTime, false, false, true);
      if (aimed && n.guts > .24f) {
        if (n.mode == M_SIT) unseat(n);
        part(i);
        if (!n.vendor) leave(n);
        n.fearVoice={};
        n.mode = M_HANDS;
        n.t = 0;
        n.a = 0;
        n.hold = HD_NONE;
        n.kit &= ~KT_UMBRELLA;
        n.fuss = r.r(1.6f, 4);
        speak(n, L_AIMED, true);
      } else if (d < 11) {
        startle(n, me, .8f);
        n.dread = r.r(.1f, .7f);
        n.from = me;
        n.fuss = 9;
        n.lines = &L_GUN;
      }
    }

    if (n.vendor && (n.retail || !n.clerk) && (tick + i) % 30 == 0)
      counterTalk(n, Visit);
    // ---- what he is about: where to, how fast, and what his hands do
    float speed = 0, face = n.face, arm = 0, talk = 0;
    bool keep = false, turnTo = false, collide = true;
    bool greeting = false;
    if (n.social.until > 0) {
      const auto person = passer(n, {});
      greeting = bloodCall<grid_social_pose>(&n.social, gTime, &person);
      if (greeting) look(n, me, dt);
    }
    const bool excited = greeting || (n.cheer > .22f && d < 24);
    const Npc *m = n.mate >= 0 ? &npc[n.mate] : nullptr;
    n.t += dt;
    switch (n.mode) {
      case M_WALK: {
        if (n.link < 0) {
          n.link = net.find(n.p, 34);
          if (n.link < 0) {
            n.mode = M_STAND;
            n.home = n.goal = n.p;
            n.face = n.yaw;
            break;
          }
        }
        keep = true;
        static_assert(HD_NONE == 0 && HD_CALL == 1 && HD_EAT == 7 && HD_LIMP == 16);
        static_assert(AC_NONE == 0 && AC_CALL == 3);
        const auto hands = bloodCall<grid_ped_hands>(n.hold, n.act, n.t, n.limp);
        arm = hands.arm;
        n.hold = hands.hold;
        n.act = hands.activity;
        if (m && !n.lead) {
          n.link = m->link;
          n.next = m->next;
          keep = false;
          const gridlock_PedPartner leader{pedVec(m->p), pedVec(m->v), pedVec(m->goal), m->yaw, m->face,
                                           m->sp, m->mode == M_WALK, m->act == AC_CHAT};
          const auto position = pedVec(n.p);
          const auto plan = bloodCall<grid_ped_companion>(&leader, &position, n.lat, n.want);
          n.goal = lifeVec(plan.goal);
          speed = plan.speed;
          turnTo = plan.turn;
          face = plan.face;
          if (plan.separate) part(i);
          break;
        }
        bool go = n.slow > 0 || slot_ ? follow(n, 2.6f, false) : true;
        const auto &l = at(n.link);
        const bool crossing = l.kind == WalkNet::CROSS;
        const bool late = crossing && (l.nd < 0 || !gMap.walk(l.nd, l.ph, gTime, 2.5f));
        const gridlock_PedWalkFrame walk{n.want, go ? 0.f : len(flat(n.goal - n.p)), n.stopT, dt,
                                         n.limp > 0, crossing, late, go, excited};
        const auto step = bloodCall<grid_ped_walk_step>(&walk);
        speed = step.pace;
        if (!go) {
          turnTo = step.halted;
          face = toYaw(at(n.next).d);
          if (step.halted) n.slow = 0;
        }
        if (step.watch) {
          speed = 0;
          turnTo = true;
          face = toYaw(-to);
        } else {
          n.stopT = step.stop;
          if (step.pause) pause(i);
        }
        break;
      }
      case M_GO:
      case M_ACT:
      case M_STAND:
      case M_SIT: {
        static_assert(M_GO == 1 && M_ACT == 2 && M_SIT == 3 && M_STAND == 4 && HD_NONE == 0);
        static_assert(AC_VEND == 11 && AC_NOD == 13 && AC_DANCE == 14 && AC_COPS == 16);
        const vec3 target = n.mode == M_STAND ? n.home : n.goal;
        const float gap = n.mode == M_SIT ? 0.f : len(flat(target - n.p));
        const gridlock_PedActivity activity{
            tick, i, n.mode, n.act, n.hold, n.t, n.fuss, n.a, gap, n.want, n.stun, n.cool, d, spd, n.guts, gTime,
            excited, n.fan, n.vendor, n.clerk, n.guest, n.site >= 0, n.link >= 0, hero.veh < 0, hero.mode == PM_BOARD};
        const auto plan = bloodCall<grid_ped_activity>(&activity, dt);
        speed = plan.speed;
        arm = plan.arm;
        talk = plan.talk;
        turnTo = plan.turn;
        if (n.mode == M_GO) {
          if (!plan.arrive) {
            if (plan.resume) resume(n);
            break;
          }
          n.t = 0;
          if (plan.snap) n.p.x = n.goal.x, n.p.z = n.goal.z;
          if (n.site >= 0 && n.site < (int)sites.size() &&
              (sites[n.site].kind == ST_SEAT || sites[n.site].kind == ST_BUSSEAT || sites[n.site].kind == ST_LEDGE))
            sit(n, sites[n.site]);
          else
            n.mode = M_ACT;
          break;
        }
        n.hold = plan.hold;
        if (n.mode == M_SIT) {
          n.a = plan.blend;
          n.fuss = plan.duration;
          collide = false;
          if (plan.check_seats) {
            n.pal = -1;
            for (int k = 0; k < NPC_N; k++)
              if (k != i && npc[k].on && npc[k].mode == M_SIT && len(npc[k].p - n.p) < 1.5f) n.pal = k;
          }
          if (n.pal >= 0 && npc[n.pal].mode != M_SIT) n.pal = -1;
          if (plan.resume) {
            unseat(n);
            resume(n);
          }
          break;
        }
        if (plan.approach) n.goal = target;
        if (plan.face_player) face = toYaw(-to);
        if (plan.smoke)
          fx.add(n.p + vec3{0, 1.55f, 0} + yawDir(n.yaw) * .2f, yawDir(n.yaw) * .35f + vec3{0, .25f, 0}, 1.6f, .03f, .16f, {.8f, .8f, .8f}, .22f,
                 Fx::VAPOUR, -.1f);
        if (plan.watch) look(n, me, .3f);
        if (plan.watch_high) look(n, me + vec3{0, 1, 0}, .3f);
        if (plan.watch_bus) look(n, n.p + yawDir(n.face - .9f) * 9, .2f);
        if (plan.call_police) {
          emergencyWitness(n, n.from, true);
          const auto source = walkPoint(n.from);
          bloodCall<grid_medic_call>(&medic,n.id,&source);
          calls.push_back({n.from, gTime});
          if (calls.size() > 8) calls.erase(calls.begin());
        }
        if (plan.finish) {
          if (m) {
            npc[n.mate].stopT = 30;
            npc[n.mate].mode = M_WALK;
          }
          resume(n);
          n.hold = plan.carry;
          if (n.site >= 0) leave(n);
        }
        break;
      }
      case M_FLEE:
      case M_COWER:
      case M_HANDS: {
        static_assert(M_FLEE == 5 && M_COWER == 6 && M_HANDS == 12);
        const int mode = n.mode;
        const bool linked = n.link >= 0;
        bool aimed = false;
        if (mode == M_FLEE) {
          if (linked) follow(n, 3.2f, true);
          else n.goal = n.p + norm(flat(n.p - n.from)) * 5;
        } else if (mode == M_HANDS) {
          turnTo = true;
          face = toYaw(-to);
          look(n, me + vec3{0, 1.4f, 0}, .3f);
          aimed = aimedAt(n) && !hero.dead;
        }
        const vec3 threat = mode == M_HANDS ? me : n.from;
        const gridlock_EscapeFrame frame{mode, int(n.id), n.t, n.fuss, n.a, len(n.p - threat), dt,
                                          linked, n.limp > 0, n.thief, (n.kit & KT_PRAM) != 0, aimed};
        const auto escape = bloodCall<grid_ped_escape>(&frame);
        if (!snd.streetAudio.takes.empty()) {
          const auto cue=bloodCall<grid_street_fear>(&n.fearVoice,mode==M_HANDS,aimed,n.t,
                                                    escape.resume||escape.flee,n.sayT<=0,d);
          if (cue) voiceCue(n,cue);
        }
        speed = escape.speed;
        keep = escape.keep;
        n.a = escape.a;
        n.fuss = escape.fuss;
        if (escape.brake) n.v = n.v * .6f;
        if (escape.resume) resume(n);
        if (escape.brake) n.react = .5f;
        if (escape.flee) {
          if (mode == M_COWER) n.guts = std::max(n.guts, .26f);
          flee(i, threat, escape.flee);
        }
        break;
      }
      case M_MEDIC:
        speed = medic.speed;
        turnTo = true;
        face = medic.face;
        break;
      case M_GAWK: {
        static_assert(AC_PHOTO == 7 && AC_COPS == 16);
        static_assert(HD_NONE == 0 && HD_CALL == 1 && HD_CAMERA == 6 && HD_POINT == 14 && HD_FOLD == 15);
        const gridlock_PedGawkFrame frame{n.id, n.act, len(flat(n.goal - n.p)), n.want, n.t, n.fuss, dt,
            n.dread, n.cool > 0 || n.stun > 0 || n.guarding > 0 || n.bleed > 0};
        const auto plan = bloodCall<grid_ped_gawk>(&frame);
        if (plan.focus) n.eye = n.goal;
        speed = plan.speed;
        turnTo = plan.turn;
        face = toYaw(n.eye - n.p);
        if (n.lines == &L_LOOK && bloodCall<grid_emergency_watch>(n.id, n.t, dt)) emergencyWitness(n, n.eye, n.act == AC_COPS);
        if (turnTo) {
          arm = plan.arm;
          n.hold = plan.hold;
          if (n.lines && r.chance(plan.voice) && !snd.streetAudio.active(n.id, gTime)) speak(n, *n.lines);
          talk = plan.talk;
        }
        n.eyeT = plan.eye_time;
        if (plan.resume) resume(n);
        break;
      }
      case M_DIVE:
      {
        const auto dive = bloodCall<grid_ped_dive>(n.a, dt, n.guts);
        n.a = dive.elapsed;
        n.sp = 0;
        speed = 0;
        n.v = n.dir * dive.velocity;
        if (dive.finished) {
          n.v = {0, 0, 0};
          n.a = 0;
          n.stun = dive.stun;
          vec3 f = n.from;
          if (dive.resume) {
            resume(n);
            n.stopT = dive.stop;
            look(n, f, dive.watch);
            n.react = dive.react;
          } else {
            n.mode = M_WALK;
            flee(i, f, dive.flee);
          }
        }
        break;
      }
      case M_CHASE: {
        // A missing car must never alias slot zero, even when the player is on foot.
        if (n.car < 0 || size_t(n.car) >= std::size(cars.v)) {
          n.car = -1;
          resume(n);
          break;
        }
        const Vehicle &c = cars.v[n.car];
        bool mine = c.on && hero.veh == n.car;
        vec3 g = c.p - c.right() * (c.s().half.z + .45f) * sgn(-dot(n.p - c.p, c.right()));
        n.goal = g;
        const gridlock_PedPursuit chase{len(flat(g - n.p)), len(c.v), n.t, n.fuss, dt, mine, hero.mode == PM_CAR};
        const auto plan = bloodCall<grid_ped_chase>(&chase);
        speed = plan.speed;
        look(n, c.p + vec3{0, 1, 0}, .3f);
        if (plan.call_out) {
          speak(n, robbed(n.car));
          shout(n, .35f);
        }
        if (plan.confront) {
          gEvents.push(EV_JACK, n.p, 0, n.car, DR_CIVIL);
          speak(n, L_YANK, true);
          shout(n, .5f);
          n.car = -1;
          n.mode = M_FIGHT;
          n.t = 0;
          n.a = 9;
          n.fuss = 14;
          n.cool = 1.2f;
          break;
        }
        if (plan.give_up) {
          n.car = -1;
          resume(n);
          if (n.mode == M_WALK) {
            n.mode = M_ACT;
            n.act = AC_COPS;
            n.goal = n.p;
            n.face = toYaw(c.p - n.p);
            n.from = c.p;
            n.t = 0;
            n.fuss = 7;
          }
        }
        break;
      }
      case M_FIGHT: {  // his turn: circle in, and swing when there is somebody to hit
        const bool duel = n.foe >= 0;
        if (duel && (n.foe >= NPC_ALL || n.foe == i || !npc[n.foe].on || npc[n.foe].mode != M_FIGHT)) {  // the other one lies on the ground or has run
          n.foe = -1;
          speak(n, L_ANGRY);
          resume(n);
          break;
        }
        const vec3 me = duel ? npc[n.foe].p : this->me, to = flat(n.p - me);
        const float d = len(to), dy = me.y - n.p.y;
        n.goal = me;
        look(n, me + vec3{0, 1.5f, 0}, .3f);
        turnTo = true;
        face = toYaw(-to);
        const int move = n.b >= 0.f && n.b < 4.f ? int(n.b) : -1;
        const gridlock_PedFightFrame frame{n.a, n.cool, n.stun, n.t, n.fuss, d, dy, dt, move,
            duel, hero.mode == PM_FOOT || hero.mode == PM_BOARD, bool(hero.dead), hero.veh >= 0};
        const auto plan = bloodCall<grid_ped_fight>(&frame);
        n.a = plan.phase;
        speed = plan.speed;
        if (plan.impact > 0) {
          const float f = plan.impact;
          if (duel) {
            const int q = n.foe, back = npc[q].foe;
            hit(q, me + vec3{0, 1.35f, 0}, norm(to) * (-.7f * f), .06f * f);
            npc[q].foe = back, npc[q].by = DR_CIVIL;
            if (fightT <= 0) fightT = 3, gather(me, 14, .45f, L_FIGHT), report(me, 40, .2f);
          } else
            gEvents.push(EV_PUNCH, me + vec3{0, 1.35f, 0} + norm(to) * .15f, f, PED_HERO, DR_CIVIL);
          noiseAt(SX_PUNCH, me, .6f, r.r(.9f, 1.1f));
        }
        if (plan.recover) {
          n.a = 9;
          n.cool = r.r(.25f, .9f);
        } else if (plan.start) {
          n.b = (float)(r.chance(.12f) ? 3 : r.i(3));
        }
        if (plan.leave) {
          n.foe = -1;
          speak(n, L_ANGRY);
          resume(n);
        }
        break;
      }
      default:
        break;
    }

    // ---- the player close by: a near miss gets a sidestep, contact a stumble
    const vec3 sd = spd > .1f ? flat(mv) / spd : vec3{1, 0, 0};
    const bool level = fabsf(dy) < 1.35f && hero.veh < 0 && hero.mode != PM_RAGDOLL && hero.mode != PM_CRAFT && !hero.dead, fast = hero.mode == PM_BOARD || spd > 4;
    if (n.mode == M_SIT && hero.mode == PM_BOARD && spd > 2.4f && d < 13 && n.site >= 0 &&
        size_t(n.site) < sites.size() && (sites[n.site].kind == ST_LEDGE || sites[n.site].kind == ST_SEAT)) {
      float ah = dot(to, sd);
      if (bloodCall<grid_ped_ledge>(spd, ah, len(to - sd * ah))) {
        n.slide = yawDir(n.yaw) * 3.6f;
        unseat(n);
        resume(n);
        n.cool = 1.7f;
        look(n, me, 3);
        speak(n, L_NEAR);
        shout(n, .2f);
      }
    }  // hops off the ledge before the board arrives
    if (!bailed && level && fast && n.stun <= 0 && n.mode != M_SIT && n.mode != M_DIVE && n.mode != M_FIGHT && spd > 2.4f && d < 9 && dot(yawDir(n.yaw), -sd) > .15f) {
      float ah = dot(to, sd);
      vec3 off = to - sd * ah;
      float w = len(off);
      const auto step = bloodCall<grid_ped_stepaside>(spd, ah, w, len(n.slide), n.cool);
      n.cool = step.cool;
      if (step.step) {
        vec3 away = w > .06f ? off / w : side(sd) * (i & 1 ? 1.f : -1.f);
        auto free = [&](vec3 u) { return !blocked(n.p + u * .55f, .22f) && !blocked(n.p + u, .22f); };
        if (!free(away)) {
          if (free(-away))
            away = -away;
          else
            away = sd;
        }
        n.slide = away * (dot(away, off) > 0 ? step.outward : step.inward);
        look(n, me, 2.5f);
        if (n.mode == M_GO || n.mode == M_ACT) resume(n);
        if (r.chance(.65f)) {
          speak(n, L_NEAR);
          shout(n, .22f);
        }
      }
    }
    // Realistic shoulder-bump physics: walking graze turns the shoulder; full sprint transfers mass and can knock them down.
    if (!bailed && level && n.stun <= 0 && d < .64f && spd > (hero.mode == PM_BOARD ? 1.1f : 1.25f) && n.mode != M_FIGHT && dy > -1.2f &&
        (n.mode != M_SIT || hero.mode == PM_BOARD)) {
      const vec3 toward = norm(to + sd * .01f);
      const vec3 pushDir = norm(sd + toward * .65f);
      const gridlock_PedContactFrame frame{spd, d, dot(sd, toward), dot(to, side(sd)), n.cool,
                                            hero.mode == PM_BOARD, n.mode == M_SIT, (n.kit & KT_PRAM) != 0};
      const auto contact = bloodCall<grid_ped_contact>(&frame);
      const bool repeat = (contact.fall || contact.stagger || contact.graze) &&
                          bloodCall<grid_social_incident>(&n.social, gTime, false, false, false);
      if (contact.fall) {
        hit_ = true;
        n.hold = HD_NONE;
        n.kit &= ~KT_UMBRELLA;
        noiseAt(SX_THUD, n.p + vec3{0, 1.1f, 0}, contact.volume, r.r(.88f, 1.05f));
        const Skel s = walkSkel(n.p, n.yaw, n.phase, n.sp, 1, 0, false, n.look, n.id);
        part(i);
        if (!n.vendor) leave(n);
        const int q = limp(i);
        n.rag = q;
        n.mood = n.guts > .68f;
        n.mode = M_WALK;
        n.act = AC_NONE;
        n.stun = n.dread = n.downT = 0;
        n.from = me;
        rag[q].start(s, n.v);
        rag[q].hit(n.p + vec3{0, 1.18f, 0}, pushDir * contact.push + vec3{0, .35f, 0});
        hero.v = hero.v * contact.retain - pushDir * .45f;
        hero.bumpKick = std::max(hero.bumpKick, contact.kick);
        speak(n, repeat ? L_SOC_SHOVE : L_BUMP, true);
        shout(n, .38f);
        return true;
      }
      if (contact.stagger || contact.graze) {
        n.stun = contact.stun;
        n.cool = contact.cool;
        n.react = contact.reaction;
        if (contact.stagger) {
          hit_ = true;
          n.hold = HD_NONE;
          n.kit &= ~KT_UMBRELLA;
        }
        n.yaw = wrapPi(n.yaw + contact.rotation);
        if (contact.graze) n.slide = pushDir * contact.push;
        look(n, me, contact.look);
        if (contact.stagger && n.mode != M_SIT) n.slide = pushDir * contact.push;
        if (n.mode == M_GO || n.mode == M_ACT) resume(n);
        const float pitch = contact.stagger ? r.r(.92f, 1.08f) : r.r(.95f, 1.10f);
        noiseAt(SX_THUD, n.p + vec3{0, 1.1f, 0}, contact.volume, pitch);
        hero.v *= contact.retain;
        hero.bumpKick = std::max(hero.bumpKick, contact.kick);
        if (contact.stagger) {
          if (repeat || !n.nightOwl || n.bleed > 0 || !voiceCue(n, 31))
            speak(n, repeat ? L_SOC_SHOVE : L_BUMP, true);
          shout(n, .34f);
        } else if (repeat) speak(n, L_SOC_SHOVE, true);
        else if (r.chance(.65f)) speak(n, L_NEAR);
      }
    }

    // ---- move
    if (n.stun > 0 || (n.cool > .6f && n.mode != M_FIGHT && n.mode != M_FLEE && n.mode != M_CHASE)) speed = 0;
    if (n.mode != M_DIVE) {
      if (speed > .05f && (n.think -= dt) <= 0) {
        n.think = (near ? .10f : .22f) + .04f * (i & 3) * .5f;
        steer(n, i, speed, keep);
      }
    }
    gridlock_PedMotion motion{pedVec(n.p), pedVec(n.v), pedVec(n.slide)};
    const gridlock_PedIntent intent{pedVec(n.dir), speed, n.slow, n.stun > 0, n.mode == M_FLEE, n.mode == M_DIVE, n.mode == M_SIT};
    const auto origin=pedVec(at0);
    const auto step=bloodCall<grid_balance_motion>(&motion,&intent,&n.balance,gTime,dt,n.yaw,&origin);
    const bool moves=step.moves;
    n.p = lifeVec(motion.position);
    n.v = lifeVec(motion.velocity);
    n.slide = lifeVec(motion.slide);
    if (n.mode != M_SIT) {
      if (moves && collide && (near || slot_)) {
        vec3 nn;
        W.collide(n.p, .23f, .34f, 1.7f, nn);
      }
      if (slot_ && moves) {
        for (auto &c : cars.v)
          if (carNear(c, n.p, .5f))
            for (float h : {.5f, 1.1f}) {
              vec3 nn;
              float dp = carBall(c, n.p + vec3{0, h, 0}, .26f, nn);
              if (dp > 0) n.p += norm(flat(nn)) * std::min(dp, .12f);
            }
      }
      if (near || slot_) n.gy = W.ground(n.p.x, n.p.z, n.p.y + .45f).y;
    }
    const auto gait = stride(n, dt, lifeVec(step.stride_start), speed, false);
    if (n.kit & KT_DOG) heel(n, dt);
    n.stuck = gait.stuck;
    if (gait.reset) {
      if (gait.unstick) unstick(n, i);
      n.stuck = 0;
      n.was = n.p;
    }
    // unstick may have changed the mode or heading.
    gridlock_PedTurn turn{face, n.yaw, n.push, n.bank};
    const gridlock_PedFacing facing{pedVec(n.v), pedVec(to), n.sp, n.spWas, n.cool, turnTo,
                                    n.mode == M_FLEE, n.mode == M_FIGHT, n.mode == M_SIT || n.mode == M_DIVE};
    bloodCall<grid_ped_turn>(&turn, &facing, dt);
    face = turn.face;
    if (!step.lock_yaw) n.yaw = turn.yaw;
    n.push = turn.push;
    n.bank = turn.bank;
    n.spWas = n.sp;

    // ---- the finer points of his pose
    if (n.mode == M_SIT && n.pal >= 0 && n.act != AC_PAPER) m = &npc[n.pal];
    const int other = m ? (int)(m - npc) : -1;
    const bool pals = m && len(m->p - n.p) < 2 && n.cool <= 0 && n.cheer < .05f && n.mode != M_FLEE;
    if (pals) {
      bool first = std::min(i, other) == i;
      talk = (sinf(gTime * .55f + std::min(i, other) * 1.7f) > 0) == first ? 1.f : 0.f;
      if (exchange.phase || n.pairQuietUntil > gTime) talk = bloodCall<grid_street_pair_talk>(&exchange, i, n.id, gTime,
          snd.streetAudio.written.load(std::memory_order_relaxed), talk, n.pairQuietUntil);
    }
    float tr = n.stun > 0 ? .9f * smooth(.1f, 1.f, n.stun) : n.cool > .75f && n.cool < 1.6f ? .8f : 0;
    n.react = damp(n.react, tr, tr > n.react ? 12 : 2.2f, dt);
    const bool recorded=snd.streetAudio.active(n.id,gTime);
    const float speech=recorded ? snd.streetAudio.mouth(gTime) : (greeting ? sat(n.sayT * 4) : talk);
    n.talk=damp(n.talk,speech,recorded ? 28.f : 4.f,dt);
    if (n.cool > 0 || n.cheer > .1f) arm = 0;
    n.phone = damp(n.phone, n.hold ? arm : 0, 5, dt);
    float gz = 0;
    vec3 look_ = n.eye;
    bool eye = n.eyeT > 0;
    if (!eye && d < (n.fan ? 26.f : 7.f) && fabsf(dy) < 6 && ((hero.mode == PM_BOARD && spd > 2) || n.fan || bailed || n.cool > 0)) {
      eye = true;
      look_ = me;
    }
    if (!eye && pals) {
      eye = true;
      look_ = m->p;
    }
    if (eye)
      gz = wrapPi(toYaw(look_ - n.p) - n.yaw);
    else if (n.mode == M_WALK && !n.jog)
      gz = .35f * sinf(gTime * .31f + n.id) * smooth(.4f, .9f, sinf(gTime * .17f + n.id * 2.3f));
    if (const float d_ = wrapPi(face - n.yaw); !eye && fabsf(d_) > .12f) gz = clampf(d_ * .9f, -1.1f, 1.1f);  // eyes and head turn first, the body follows
    if (n.pairQuietUntil > gTime) gz = bloodCall<grid_street_pair_glance>(gz, gTime, n.pairQuietUntil, n.eyeT);
    if (fabsf(gz) > 2.0f || (n.phone > .5f && n.hold != HD_CALL && n.hold != HD_SMOKE && n.hold != HD_FOLD && n.hold != HD_POINT && n.hold != HD_TONGS)) gz = 0;
    n.gaze = damp(n.gaze, clampf(gz, -1.15f, 1.15f), 5, dt);
    return hit_;
  }
  // No progress for a while: turn round, or give up on what he was heading for.
  void unstick(Npc &n, int i) {
    static_assert(M_FLEE == 5 && M_COWER == 6 && M_GAWK == 7 && M_FIGHT == 8);
    gridlock_PedStall state{n.mode, n.b, n.lat, n.think, n.t, n.a, n.fuss};
    const auto action = bloodCall<grid_ped_unstick>(&state, n.link >= 0, !n.lead && n.mate >= 0, n.guts);
    n.mode = state.mode;
    n.b = state.attempts;
    n.lat = state.lateral;
    n.think = state.think;
    n.t = state.time;
    n.a = state.pose;
    n.fuss = state.fuss;
    if (action.reverse) {
      n.link = at(n.link).rev;
      n.next = -1;
      if (action.turn) n.dir = at(n.link).d;
    }
    if (action.split) part(i);
    if (action.home) n.home = n.p;
    if (action.goal) n.goal = n.p;
    if (action.resume) resume(n);
  }
  // ---- pigeons ----
  static bool openGround(vec3 p) {
    return !solidNear(p, .4f, [&](const Solid &s) {
      float u, v;
      return !(s.thin && s.yb > p.y + 40) && s.local(p.x, p.z, u, v, .16f) && s.y0 < p.y + .3f && s.top(clampf(u, -s.hx, s.hx)) > p.y + .05f;
    });
  }
  vec3 roost(vec3 c) {
    for (int k = 0; k < 14; k++) {
      vec3 p = c + vec3{r.r(-2.8f, 2.8f), 0, r.r(-1.8f, 1.8f)};
      Ground g = W.ground(p.x, p.z, c.y + .6f);
      p.y = g.y;
      if (fabsf(p.y - c.y) < .8f && g.n.y > .97f && openGround(p)) return p;
    }
    return c;
  }
  // Finds two or three spots with room for a flock: the plaza first, then lawns, piers and quiet stretches of pavement.
  void nest() {
    vec3 h[3];
    int n = 0;
    if (len(me - vec3{-14, 0, 24}) < 60) {
      h[n++] = {-24, CURB, 24.2f};
      h[n++] = {-3, CURB, 31};
      h[n++] = {-14, CURB, 24.6f};
    }
    for (int k = 0; k < 60 && n < 3; k++) {
      vec3 p = me + yawDir(r.r(0, TAU)) * r.r(9, 48);
      int l = net.find(p, 14);
      if (l < 0) continue;
      const auto &q = at(l);
      bool green = q.kind == WalkNet::PATH || q.kind == WalkNet::PIER || q.kind == WalkNet::PLAZA;
      if (q.kind == WalkNet::CROSS || q.kind == WalkNet::DRIVE || q.kind == WalkNet::DECK || (!green && k < 30)) continue;
      p.y = q.p.y;
      if (!green) p = q.p + q.d * clampf(dot(p - q.p, q.d), 0, q.len) + side(q.d) * r.r(q.lo, q.hi);
      Ground g = W.ground(p.x, p.z, p.y + 1);
      if (fabsf(g.y - p.y) > 1.2f || g.y < waterY(p.x, p.z) + .1f) continue;
      p.y = g.y;
      if (!openGround(p) || carAt(p, 1.5f) >= 0) continue;
      bool far = true;
      for (int i = 0; i < n; i++) far &= len(h[i] - p) > 9;
      if (far) h[n++] = p;
    }
    for (int i = 0; i < BIRD_N; i++) {
      Bird &b = bird[i];
      if (b.st > 0 && len(b.p - me) < 60) continue;
      if (!n || gEnv.night() > .7f || gEnv.rain > .6f) {
        b.st = -1;
        continue;
      }
      vec3 c = h[i < 10 ? 0 : i < 15 ? std::min(1, n - 1) : n - 1];
      if (b.st == 0 && len(b.p - me) < 30 && len(b.home - c) < 60) continue;
      b = Bird();
      b.home = b.p = b.tgt = roost(c);
      b.yaw = r.r(0, 6);
      b.t = r.r(0, 5);
    }
    nestAt = me;
  }
  void flock(float dt, vec3 eye) {
    if (tick % 120 == 0 && (len(me - nestAt) > 34 || bird[0].st < 0)) nest();
    gridlock_FlockFrame frame{pedVec(me), {}, pedVec(eye), spd, 0, dt, gTime, uint64_t(tick)};
    for (const Event &e : gEvents.last)
      if (e.type == EV_SHOT || e.type == EV_EXPLODE || (e.type == EV_CRASH && e.mag > 4)) {
        frame.loud = pedVec(e.p);
        frame.radius = 40;
      }

    gridlock_FlockWalker people[NPC_ALL];
    gridlock_FlockCar nearby[VEH_MAX];
    size_t np = 0, nc = 0;
    for (const auto &n : npc)
      if (n.on) people[np++] = {pedVec(n.p), n.sp, (n.kit & KT_DOG) != 0};
    for (const auto &c : cars.v)
      if (c.on) nearby[nc++] = {pedVec(c.p), pedVec(c.v)};

    gridlock_FlockBird flock[BIRD_N];
    for (int i = 0; i < BIRD_N; ++i) {
      const auto &b = bird[i];
      flock[i] = {pedVec(b.p), pedVec(b.v), pedVec(b.home), pedVec(b.tgt), b.yaw, b.flap, b.t, b.fly,
                  b.peck, b.pt, b.scare, b.top, b.low, b.st};
    }
    // Resume only after answering the requested geometry query. In particular,
    // the roost search must use the same random stream as the rest of the flock.
    enum { Done, Step, Dodge, Floor, Heights, Roost };
    gridlock_FlockRun run{};
    gridlock_Rng random{r.s};
    for (;;) {
      bloodCall<grid_bird_flock>(flock, BIRD_N, &run, &random, &frame, people, np, nearby, nc);
      if (run.query == Done) break;
      auto &b = flock[run.index];
      const vec3 p = lifeVec(b.p);
      switch (run.query) {
        case Step: {
          const vec3 u = lifeVec(run.direction);
          const float L = run.length;
          run.clear = openGround(p + u * (L * .5f)) && openGround(p + u * (L + .15f)) &&
                      fabsf(W.ground(p.x + u.x * L, p.z + u.z * L, p.y + .3f).y - p.y) < .2f;
          break;
        }
        case Dodge: run.clear = openGround(p + lifeVec(run.direction) * .3f); break;
        case Floor: b.home.y = W.ground(p.x, p.z, p.y + .3f).y; break;
        case Heights:
          run.obstacle = W.ground(p.x + b.v.x * .2f, p.z + b.v.z * .2f, p.y + 6).y;
          b.floor = W.ground(p.x, p.z, p.y + .2f).y;
          break;
        case Roost:
          r.s = random.s;
          b.target = pedVec(roost(lifeVec(b.home)));
          random.s = r.s;
          break;
        default: std::abort();
      }
    }
    r.s = random.s;
    for (int i = 0; i < BIRD_N; ++i) {
      const auto &b = flock[i];
      bird[i] = {lifeVec(b.p), lifeVec(b.v), lifeVec(b.home), lifeVec(b.target), b.yaw, b.flap, b.timer, b.fly,
                 b.peck, b.peck_time, b.scare, b.lift, b.floor, b.state};
    }
    if (run.nearby && fabsf(gTime - wingT) > .35f) {
      wingT = gTime;
      noiseAt(SX_FLUTTER, lifeVec(run.rise), .55f, run.pitch);
    }
  }
  // ---- the crowd beyond ----
  // Past a few dozen metres people are only figures: they follow the pavement and the lights and nothing else. One who comes close becomes somebody, and
  // somebody who wanders off becomes a figure again.
  enum FarBits { FG_JOG = 16, FG_STILL = 32, FG_TOUR = 64, FG_RUN = 128 };
  struct Fig {
    gridlock_StreetEncounter encounter{};
    uint32_t chatActor = 0;  // A distant walker keeps the same voice on return.
    int link = -1, next = -1, look = 0, id = 0, kit = 0, mate = -1;
    float s = 0, lat = 0, want = 1.3f, v = 0, wait = 0, to = 0;
  };  // mate: the figure he walks behind. to: where he would rather walk, to pass a lamp post
  Fig fig[FAR_N];
  int figs = 0;
  float rIn = 60, rOut = 130, wantIn = 30, wantFar = 100;  // rIn: people live within, rOut: figures within
  vec3 spot(const WalkNet::Link &l, float s, float lat) const { return l.p + l.d * s + side(l.d) * lat; }
  static float figPhase(int kit, float s, float scale) { return kit & (FG_JOG | FG_RUN) ? s * TAU / strideOf(kit & FG_RUN ? 4.5f : 3.1f) : s * 4.75f / scale; }
  int blank() const {
    for (int i = 0; i < FAR_N; i++)
      if (fig[i].link < 0) return i;
    return -1;
  }
  void lose(int i) {
    for (Fig &o : fig)
      if (o.mate == i) o.mate = -1;
    fig[i].link = -1;
  }

  // Slot -1 requests the initial fill. Resume only if the existing
  // near/far transition had to inspect the two people and their sites.
  enum PopulationAction { KeepPerson, TryDemote, DropPerson, OpenUmbrella, CloseUmbrella };
  gridlock_PedSupply supply(int i) {
    gridlock_PedPopulation city{rIn, rOut, wantIn, wantFar, spd, gEnv.rain, count, figs, NPC_N};
    gridlock_PedSurvey person{};
    if (i >= 0 && npc[i].on && !npc[i].puppet) {
      const auto &n = npc[i];
      const vec3 d = n.p - me;
      const float distance = len(flat(d));
      person = {distance, d.y, n.downT, true, distance > 24 && !seen(n.p), n.mode == M_WALK,
                n.kit != 0, n.jog, n.look.hold != 0};
    }
    gridlock_Rng random{r.s};
    auto plan = bloodCall<grid_ped_population>(&random, &city, &person, i < 0, false, false);
    r.s = random.s;
    if (plan.action == TryDemote) {
      const bool moved = demote(i);
      city.figures = figs;
      random.s = r.s;
      plan = bloodCall<grid_ped_population>(&random, &city, &person, false, true, moved);
      r.s = random.s;
    }
    return plan;
  }
  void newcomer(const gridlock_PedSupply &plan) {
    static_assert(KT_UMBRELLA == 1);
    const int i = blank();
    if (i < 0) return;
    float s, lat;
    vec3 p;
    const int id = somewhere(plan.inner, rOut, s, lat, p);
    if (id < 0) return;
    if (plan.visibility > 0) {
      const float d = len(p - me);
      if (d < plan.visibility && (seen(p) || d < plan.exclude)) return;
    }
    Npc n;
    n.link = id;
    n.p = p;
    n.dir = at(id).d;
    n.yaw = toYaw(n.dir);
    n.lat = lat;
    cast(n);
    gridlock_Rng random{r.s};
    const auto style = bloodCall<grid_ped_newcomer>(&random, n.want, n.lat, n.kit, n.jog, n.tourist, gEnv.rain);
    r.s = random.s;
    Fig &f = fig[i];
    f = Fig();
    f.link = id;
    f.s = s;
    f.lat = f.to = n.lat;
    f.want = style.wanted;
    f.look = n.lk;
    f.kit = style.kit;
    f.id = ++ids & 0x7fff;
    figs++;
    if (!style.together) return;
    const int m = blank();
    if (m < 0) return;
    Look k = randomLook(r);
    if (k.bag > 1) k.bag = 0;
    k.hold = 0;
    f.want = style.paired;
    Fig &o = fig[m];
    o = f;
    o.look = gWardrobe.put(k);
    o.id = ++ids & 0x7fff;
    o.mate = i;
    o.lat = o.to = style.lateral;
    o.kit = style.companion_kit;
    figs++;
  }
  // A figure is close enough to be looked at: gives him a body. The two of a pair come together.
  bool promote(int i) {
    static_assert(FG_JOG == 16 && FG_TOUR == 64 && FG_RUN == 128 && KT_DOG == 2);
    int parents[FAR_N];
    bool occupied[NPC_N];
    for (int k = 0; k < FAR_N; ++k) parents[k] = fig[k].link < 0 ? -2 : fig[k].mate;
    for (int k = 0; k < NPC_N; ++k) occupied[k] = npc[k].on;
    const auto plan = bloodCall<grid_ped_near_plan>(i, parents, FAR_N, occupied, NPC_N);
    if (plan.body < 0) return false;

    const int source[] = {plan.first, plan.second}, target[] = {plan.body, plan.partner};
    gridlock_PedLanding sitesToTry[2];
    int count = 0;
    for (int k = 0; k < 2 && target[k] >= 0; ++k) {
      const auto &f = fig[source[k]];
      const auto &l = at(f.link);
      vec3 p = spot(l, f.s, f.lat);
      if (!stand(p)) {
        p = spot(l, f.s, 0);
        if (!stand(p)) break;
      }
      if (carAt(p, .3f) >= 0 || crowded(p, .45f)) break;
      sitesToTry[count++] = {walkPoint(p), walkPoint(l.d), f.s, f.lat, f.v, gWardrobe[f.look].scale, f.kit};
    }
    if (!count) return false;
    gridlock_Rng random{r.s};
    gridlock_PedEmbodiment bodies[2]{};
    const int accepted = bloodCall<grid_ped_embody>(&random, sitesToTry, count, bodies, 2);
    r.s = random.s;
    for (int k = 0; k < accepted; ++k) {
      const auto &f = fig[source[k]];
      const auto &spot = sitesToTry[k];
      const auto &b = bodies[k];
      auto &n = npc[target[k]];
      n = Npc();
      n.on = true;
      n.id = f.id;
      n.chatActor = f.chatActor;
      n.encounter = f.encounter;
      n.lk = f.look;
      n.look = gWardrobe[f.look];
      n.link = f.link;
      n.lat = b.lateral;
      n.p = lifeVec(spot.point);
      n.gy = n.p.y;
      n.dir = lifeVec(spot.direction);
      n.yaw = n.face = b.angle;
      n.want = f.want;
      n.v = lifeVec(b.velocity);
      n.sp = f.v;
      n.phase = b.phase;
      n.kit = b.kit;
      n.jog = b.jogging;
      n.tourist = b.tourist;
      n.guts = b.guts;
      n.jay = b.jay;
      n.stopT = b.stop;
      n.pet = lifeVec(b.pet);
      if (n.kit & KT_DOG) n.petYaw = b.angle;
      n.dread = b.dread;
      n.from = lifeVec(b.origin);
      n.fuss = b.fuss;
      nightCast(n);
    }
    if (accepted == 2) {
      pair(plan.body, plan.partner, bodies[1].lateral);
      fig[plan.second].link = -1;
    }
    lose(plan.first);
    figs -= accepted;
    return true;
  }
  // Release the companion before the leader. drop() also frees occupied sites.
  bool demote(int i) {
    auto describe = [&](int k) -> gridlock_PedDeparture {
      const auto &n = npc[k];
      return {fearPath(n.link), walkPoint(n.p), n.dread, n.stun, n.limp, n.want, n.hp, n.cheer, k,
              n.link, n.rag, n.post, n.car, n.kit, n.mode == M_WALK, n.lead, n.puppet, n.vendor, n.jog, n.tourist};
    };
    gridlock_PedDeparture group[2];
    group[0] = describe(i);
    const int mate = npc[i].mate;
    if (mate >= 0) group[1] = describe(mate);
    bool occupied[FAR_N];
    for (int k = 0; k < FAR_N; ++k) occupied[k] = fig[k].link >= 0;
    const auto plan = bloodCall<grid_ped_far_plan>(group, mate >= 0 ? 2 : 1, occupied, FAR_N);
    if (plan.first.figure < 0) return false;
    auto put = [&](const gridlock_PedFarSlot &slot, int parent) {
      const auto &n = npc[slot.person];
      auto &f = fig[slot.figure];
      f = Fig();
      f.link = npc[plan.first.person].link;
      f.s = slot.along;
      f.lat = f.to = slot.lateral;
      f.want = n.want;
      f.v = n.sp;
      f.look = n.lk;
      f.id = n.id;
      f.chatActor = n.chatActor;
      f.encounter = n.encounter;
      f.kit = slot.kit;
      f.mate = parent;
      ++figs;
    };
    put(plan.first, -1);
    if (plan.second.figure >= 0) put(plan.second, plan.first.figure);
    if (plan.second.person >= 0) drop(plan.second.person);
    drop(plan.first.person);
    return true;
  }
  void figures(float dt) {
    const float rain = gEnv.rain;
    for (int i = (int)(tick & 1); i < FAR_N; i += 2) {
      Fig &f = fig[i];
      if (f.link < 0) continue;
      const auto *l = &at(f.link);
      const float h = dt * 2;
      if (f.mate >= 0) {
        const Fig &o = fig[f.mate];
        if (o.link < 0)
          f.mate = -1;
        else {
          f.link = o.link;
          f.s = o.s;
          f.v = o.v;
          f.kit = (f.kit & ~(FG_STILL | FG_RUN)) | (o.kit & (FG_STILL | FG_RUN));
        }
      } else {
        float want = f.kit & FG_RUN ? 4.5f : f.want;
        if (l->kind == WalkNet::CROSS) want = std::max(want, 1.5f);
        if (f.s > l->len - .1f) {
          if (f.next < 0) {
            f.next = choose(f.kit & FG_JOG, f.link);
            if (at(f.next).kind == WalkNet::CROSS && at(f.next).nd < 0 && l->kind == WalkNet::CROSS) f.next = l->rev;
            f.wait = 0;
          }
          const auto &x = at(f.next);
          bool go = x.kind != WalkNet::CROSS || x.nd < 0 || f.kit & FG_RUN || gMap.walk(x.nd, x.ph, gTime, clampf(x.len / 1.6f - 2, 4, 8));
          if (go) {
            f.link = f.next;
            f.next = -1;
            f.s = 0;
            l = &x;
            f.to = clampf(f.to, x.lo, x.hi);
          } else {
            want = 0;
            if ((f.wait += h) > 50) f.next = -1;
          }
        }
        if (want == 0) f.v = 0;
        f.v = damp(f.v, want, 5, h);
        f.s += f.v * h;
        f.lat += clampf(f.to - f.lat, -.6f * h, .6f * h);
        f.kit = f.v < .1f ? f.kit | FG_STILL : f.kit & ~FG_STILL;
        if (f.kit & FG_RUN && (f.wait += h) > 9) f.kit &= ~FG_RUN, f.wait = 0;
      }
      if ((tick / 2 + i) % 16 == 0) {
        const auto &q = at(f.link);
        if (f.v > .5f && f.mate < 0 && q.kind != WalkNet::CROSS && blocked(spot(q, std::min(q.len, f.s + 2), f.to), .3f))
          for (float o : {.7f, -.7f, 1.4f, -1.4f, 2.1f, -2.1f})
            if (f.to + o > q.lo && f.to + o < q.hi && !blocked(spot(q, std::min(q.len, f.s + 2), f.to + o), .3f)) {
              f.to += o;
              break;
            }
        float d = len(flat(spot(at(f.link), f.s, f.lat) - me));
        if (rain > .3f && !(f.kit & (15 | FG_JOG)) && f.id % 3) f.kit |= KT_UMBRELLA;
        if (rain < .1f) f.kit &= ~KT_UMBRELLA;
        if (d > rOut + 7 || fabsf(at(f.link).p.y - me.y) > 30) {
          lose(i);
          figs--;
        } else if (d < rIn && f.mate < 0 && !promote(i) && d < rIn - 9 && f.s > 1 && at(f.link).kind != WalkNet::CROSS && !makeRoom()) {
          f.link = at(f.link).rev;
          f.s = at(f.link).len - f.s;
          f.lat = -f.lat;
          f.to = -f.to;
          f.next = -1;
        }
      }
    }
  }
  // All bodies are taken and one more is needed: somebody strolling at the edge gives his up.
  bool makeRoom() {
    gridlock_PedRoomCandidate crowd[NPC_N];
    for (int i = 0; i < NPC_N; ++i) {
      const auto &n = npc[i];
      const bool walking = n.mode == M_WALK;
      crowd[i] = {walkPoint(n.p), n.on, walking, n.on && walking && seen(n.p)};
    }
    const auto player = walkPoint(me);
    const int slot = bloodCall<grid_ped_room>(&player, rIn, crowd, NPC_N);
    return slot >= 0 && demote(slot);
  }
  int tally() {
    count = 0;
    for (auto &n : folk()) count += n.on;
    return count;
  }
  void fill() {
    for (Fig &f : fig) f.link = -1;
    figs = 0;
    staff(true);
    const auto plan = supply(-1);
    for (int k = 0; k < plan.arrivals && tally() < wantIn; k++) arrive(true);
    float timers[NPC_N];
    Npc *walkers[NPC_N];
    int total = 0;
    for (Npc &n : folk())
      if (n.on && n.mode == M_WALK) {
        timers[total] = n.stopT;
        walkers[total++] = &n;
      }
    gridlock_Rng random{r.s};
    bloodCall<grid_ped_stagger>(&random, timers, total);
    r.s = random.s;
    for (int k = 0; k < total; ++k) walkers[k]->stopT = timers[k];
    for (int k = 0; k < plan.attempts && figs < wantFar; ++k) newcomer(plan);
  }
  // One visitor, never replace or redress an existing resident. She enters on
  // a real walk link, and uses the ordinary steering, reactions and snapshots.
  float lastPierVisit = -120.f;
  void pierVisit(bool fresh) {
    if (!bloodCall<grid_ped_pier_visit>(me.x, gEnv.hour, gEnv.rain, gBlock.load())) return;
    if (!fresh && gTime >= lastPierVisit && gTime-lastPierVisit < 80) return;
    const int i = slot();
    if (i < 0) return;
    auto visitor = [](const Look &l){ return l.fem && l.suit == Bodies::SU_PIER; };
    for (const Npc &n : folk()) if (n.on && visitor(n.look)) return;
    for (const Fig &f : fig) if (f.link >= 0 && visitor(gWardrobe[f.look])) return;
    const vec3 along = norm(flat(hero.look));
    int best = -1;
    float cost = 1.e9f;
    vec3 place{};
    net.near(me, 42, [&](int k) {
      const auto &l = at(k);
      if (l.kind != WalkNet::PIER || fabsf(l.d.z)<.95f || l.len<6 || fabsf(l.p.y-me.y)>3) return;
      const float s = clampf(dot(me-l.p,l.d)-9.f,2.f,l.len-2.f);
      vec3 p = spot(l,s,.65f);
      const float d = len(flat(p-me)), score = fabsf(d-9.f) - 4*dot(norm(flat(p-me)),along) + dot(p-me,l.d)*.25f;
      if (d<5 || d>std::min(rIn-2,36.f) || score>=cost || (!fresh && seen(p)) ||
          crowded(p,1.8f) || !stand(p) || carAt(p,.55f)>=0) return;
      best=k, cost=score, place=p;
    });
    if (best<0) return;
    Npc &n = npc[i];
    n=Npc();
    n.on=true, n.id=++ids & 0x7fff, n.link=best, n.lat=.65f;
    n.p=n.home=place, n.dir=at(best).d, n.gy=place.y, n.yaw=n.face=toYaw(n.dir);
    n.sp=n.want=1.12f, n.v=n.dir*n.sp, n.guts=.4f, n.stopT=9;
    n.look=beachLook(), n.lk=gWardrobe.put(n.look);
    lastPierVisit=gTime;
  }
  void populate(float dt) {
    if (tick % 60 == 0) {
      tally();
      staff(false);
      for (auto &q : folk())
        if (q.on && q.lk >= 0) gWardrobe.worn[q.lk] = gTime;
      for (auto &q : fig)
        if (q.link >= 0) gWardrobe.worn[q.look] = gTime;
    }
    const int i = (int)(tick % NPC_N);
    const auto plan = supply(i);
    switch (plan.action) {
      case KeepPerson: break;
      case DropPerson: drop(i); break;
      case OpenUmbrella: shelter(npc[i]); break;
      case CloseUmbrella: npc[i].kit &= ~KT_UMBRELLA; break;
      default: std::abort();
    }
    count = plan.count;
    if (plan.arrivals && arrive(false) >= 0) count++;
    for (int k = 0; k < plan.attempts; ++k) newcomer(plan);
    figures(dt);
  }

  // Roadside remarks. Blood requests world samples before choosing a pedestrian.
  gridlock_TrafficVoiceMemory trafficVoice{};
  void trafficRemarks() {
    if (hero.mode != PM_CAR || hero.veh < 0 || hero.veh >= VEH_MAX) return;
    const auto &c = cars.v[hero.veh];
    if (!c.on || c.driver != DR_PLAYER) return;
    const gridlock_TrafficVoiceDrive drive{
        c.gen, gTime, len(flat(c.v)), c.speed(), c.rpm, c.in.thr, c.brakePressure, c.hitT,
        hero.dead || hero.busted || hero.stars() > 0 || c.wrecked || !c.engine || c.in.horn || c.siren,
        quickCar(c.kind) || c.kind == VK_CLASSIC, !c.broken && !c.loose && c.dent < 0};
    const auto ask = bloodCall<grid_traffic_voice_poll>(&trafficVoice, &drive);
    if ((!ask.enabled || snd.streetAudio.takes.empty()) && ask.obstacle <= 0) return;
    gridlock_TrafficVoiceRoad road{};
    if (ask.lane > 0) {
      float along = 0;
      const int lane = gMap.nearest(c.p, &along, {}, false, ask.lane);
      if (lane >= 0) {
        const auto &l = gMap.lane[lane];
        vec3 dir;
        gMap.at(lane, along, &dir);
        road.pace = l.spd;
        road.along = dot(c.v, dir);
        road.one_way = gMap.road[l.road].back.empty();
      }
    }
    if (ask.pavement > 0 && !net.cell.empty()) {
      const int link = net.find(c.p, ask.pavement);
      road.sidewalk = link >= 0 && at(link).kind == WalkNet::SIDE;
    }
    if (ask.obstacle > 0) {
      int other = -1;
      road.gap = carsRay(c.at({c.s().half.x, .65f, 0}), c.fwd(), ask.obstacle, &other, c.id);
      if (other >= 0) road.closing = dot(c.v - cars.v[other].v, c.fwd());
    }
    const unsigned cue = bloodCall<grid_traffic_voice_topic>(&trafficVoice, &drive, &road);
    if (!cue && !trafficVoice.hazard) return;
    const vec3 ahead = c.fwd();
    gridlock_TrafficVoiceWitness rows[NPC_N]{};
    for (int i = 0; i < NPC_N; ++i) {
      const auto &n = npc[i];
      if (n.on && trafficVoice.hazard) pairDanger(i, c);
      if (n.on && cue) rows[i] = {passer(n, ahead), n.guts, n.fan || n.tourist};
    }
    if (!cue || snd.streetAudio.takes.empty()) return;
    const auto pick = bloodCall<grid_traffic_voice_pick>(cue, rows, NPC_N, gTime);
    const vec3 cabin = c.at({0, c.s().cy, 0});
    for (int slot : {pick.first, pick.backup}) {
      if (slot < 0) break;
      auto &n = npc[slot];
      if (!W.clear(n.p + vec3{0, 1.45f, 0}, cabin) || !voiceCue(n, cue)) continue;
      bloodCall<grid_traffic_voice_spoken>(&trafficVoice);
      look(n, cabin, n.sayT);
      break;
    }
  }

  // One tick of everybody. Returns the slot of someone the player ran into, or -1.
  int step(float dt, vec3 sp, vec3 sv, bool bailed, vec3 eye) {
    tick++;
    float jump = len(sp - me);
    me = sp;
    mv = sv;
    spd = len(flat(sv));
    if(gSmallBlock) {
      hear(dt,bailed);
      int hit=-1;
      for(int i=0;i<NPC_N;i++) if(npc[i].on && person(i,dt,bailed)) hit=i;
      return hit;
    }
    bool fresh = jump > 30;
    if (fresh) reset();
    if (fresh || ((W.version != seenVer || len(flat(me - seenAt)) > 28) && tick % 12 == 0)) survey();
    if (fresh || len(flat(me - poolAt)) > 14) poll();
    hear(dt, bailed);
    if (tick % 3 == 0) threats(dt * 3);
    if (fresh)
      fill();
    else
      populate(dt);
    if (fresh || tick % 60 == 0) pierVisit(fresh);
    hushT -= dt;
    fightT -= dt;
    if (tick % 24 == 0) trafficRemarks();
    chatter();
    int hit = -1;
    for (int i = 0; i < NPC_N; i++)
      if (npc[i].on && person(i, dt, bailed)) hit = i;
    apart(dt);
    flock(dt,eye);
    return hit;
  }
  void write(Snap &s) const {
    for (int i = 0; i < NPC_N; i++) {
      const Npc &n = npc[i];
      NpcS o;
      if (!n.on) {
        s.npc[i] = o;
        continue;
      }
      o.id = (int16_t)n.id;
      o.look = (int16_t)n.lk;
      o.p = n.p;
      o.yaw = n.yaw;
      o.phase = n.phase;
      o.speed = n.sp;
      o.react = n.react;
      o.cheer = n.cheer;
      o.phone = n.phone;
      o.talk = n.talk;
      o.clap = n.clap;
      o.gaze = n.gaze, o.push = n.push, o.bank = n.bank;
      o.hold = (int8_t)n.hold;
      if (n.social.weight > 0) {
        o.hold = (int8_t)n.social.gesture;
        o.phone = n.social.weight;
      }
      if (n.mode == M_WALK || n.mode == M_FLEE || n.mode == M_CHASE) {
        if (n.limp > 0 && n.legSide) {
          o.hold = n.legSide < 0 ? HD_LEG_L : HD_LEG_R;
          o.phone = sat(n.limp * 2);
        } else if (n.guarding > 0) {
          o.hold = !n.armSide ? HD_TRUNK : n.armSide < 0 ? HD_ARM_L : HD_ARM_R;
          o.phone = sat(n.guarding * 2);
        }
      }
      o.kit = (int8_t)n.kit;
      o.pet = n.pet;
      o.petYaw = n.petYaw;
      o.petPh = n.petPh;
      o.a = n.a;
      o.b = n.b;
      recordBalance(o,n.balance,s.t);
      if (n.braceT > 0 && n.braceCar >= 0 && !(n.kit & (KT_DOG | KT_PRAM))) {
        const Vehicle &c = cars.v[n.braceCar];
        vec3 l = c.local(n.p);
        const vec3 h = c.s().half;
        l = {clampf(l.x, -h.x + .16f, h.x - .16f), 0, clampf(l.z, -h.z + .16f, h.z - .16f)};
        l.y = bodyTop(c.kind, l.x) + .04f;
        if (const vec3 at = c.at(l); c.on && len(flat(at - n.p)) < .95f) o.hold = HD_BRACE, o.pet = at, o.phone = smooth(0, .25f, n.braceT) * smooth(1.1f, .95f, n.braceT);
      }
      if (n.rag >= 0) {
        o.pose = PK_RAGDOLL;
        o.b = n.hp <= 0;
        o.a = (float)n.rag;
        s.rag[n.rag].npc = (int16_t)i;
        s.rag[n.rag].k = rag[n.rag].skel(n.look, n.hp);
        s.npc[i] = o;
        continue;
      }
      switch (n.mode) {
        case M_FLEE:
        case M_CHASE:
          o.pose = PK_RUN;
          o.b = n.mode == M_FLEE && n.limp <= 0 && n.guarding <= 0 && !n.thief ? .85f * sat(n.t) * (n.id % 3 ? 1.f : 0.f) : 0;
          if (n.limp > 0 || n.sp < 2) o.pose = PK_NONE;
          break;
        case M_COWER:
          o.pose = PK_COWER;
          break;
        case M_HANDS:
          o.pose = PK_HANDSUP;
          break;
        case M_SIT:
          o.pose = PK_SIT;
          break;
        case M_DOWN:
          o.pose = PK_FALLEN;
          o.a = .5f;
          break;
        case M_FIGHT:
          o.pose = bloodCall<grid_balance_fight>(&o.balance,n.sp,n.stun);
          if (n.sp > 1.2f) o.b = 0;
          break;
        case M_DIVE:
          o.hold = HD_DIVE;
          break;
        case M_MEDIC:
          o.pose = (int16_t)medic.pose;
          o.item = 0;
          o.a = medic.pitch;
          o.cheer = medic.knee;
          break;
        case M_PUPPET:
          o.pose = (int16_t)n.pose;
          break;
        default:
          if (n.sp > 2.1f) {
            o.pose = PK_RUN;
            o.b = 0;
          }
      }
      s.npc[i] = o;
    }
    for (int i = 0; i < FAR_N; i++) {
      const Fig &f = fig[i];
      FarS &o = s.far[i];
      if (f.link < 0) continue;
      o.link = (int16_t)f.link;
      o.look = (int16_t)f.look;
      o.id = (int16_t)f.id;
      o.lat = (int8_t)clampf(f.lat * 16, -127, 127);
      o.kit = (uint8_t)f.kit;
      o.s = f.s;
    }
    for (int i = 0; i < BIRD_N; i++) {
      const Bird &b = bird[i];
      s.bird[i] = {b.st < 0 ? vec3{0, -50, 0} : b.p, b.yaw, b.flap, b.fly, b.peck};
    }
  }
  // Everybody in view, from a snapshot. The nearest get every detail; how near counts by their size on the screen.
  void draw(MB &b, const Snap &s, const View &v) {
    const vec3 f = norm(v.at - v.eye), rt = norm(cross(f, vec3{0, 1, 0})), up = cross(rt, f);
    const float ty = tanf(v.fov * .5f), tx = ty * R.W / std::max(1, R.H), zoom = ty / tanf(.5f);
    struct D {
      float d;
      int i;
    };
    D q[NPC_N];
    int n = 0;
    for (int i = 0; i < NPC_N; i++) {
      const NpcS &o = s.npc[i];
      if (o.id < 0) continue;
      vec3 d = o.p + vec3{0, .9f, 0} - v.eye;
      float L = len(d), z = dot(d, f), m = L < 25 ? 3.2f : 1.4f;
      if (L > 135 || z < -m || fabsf(dot(d, rt)) > std::max(z, 0.f) * tx * 1.03f + m || fabsf(dot(d, up)) > std::max(z, 0.f) * ty * 1.03f + m + 1) continue;
      q[n++] = {L * zoom, i};
    }
    std::sort(q, q + n, [](const D &a, const D &c) { return a.d < c.d; });
    for (int k = 0; k < n; k++) {
      const NpcS &o = s.npc[q[k].i];
      const Look &l = gWardrobe[o.look];
      int lod = q[k].d < (R.lite ? 4.f : R.grade > 2 ? 14.f : 8.5f) && k < (R.lite ? 3 : R.grade > 2 ? 14 : 7) ? 0 : q[k].d < 25 && k < 30 ? 1 : 2;
      Skel sk = personSkel(o, l, s);
      gBodies.who = fx.bloodOn ? o.id : -1;
      drawPerson(b, sk, l, lod, lod ? Bodies::Face{} : expressionOf(o,s.t,&sk));
      gBodies.who = -1;
      fx.feet(sk, len(o.p - v.eye));
      if (q[k].d < 60 && (o.hold || o.kit) && o.pose != PK_COWER) carry(b, o, l, sk, s, lod == 0,v.eye);
    }
    for (const FarS &o : s.far) {
      if (o.link < 0) continue;
      const auto &l = net.link[o.link];
      NpcS k;
      k.p = spot(l, o.s, o.lat / 16.f);
      vec3 d = k.p + vec3{0, .9f, 0} - v.eye;
      float L = len(d), z = dot(d, f);
      if (z < 0 || fabsf(dot(d, rt)) > z * tx + 1.5f || fabsf(dot(d, up)) > z * ty + 2) continue;
      k.yaw = toYaw(l.d);
      k.id = o.id;
      k.kit = o.kit & 15;
      const Look &w = gWardrobe[o.look];
      k.phase = figPhase(o.kit, o.s, w.scale);
      k.speed = o.kit & FG_STILL ? 0 : o.kit & FG_RUN ? 4.5f : o.kit & FG_JOG ? 3.1f : 1.4f;
      k.pet = k.p + l.d * .9f - side(l.d) * .5f;
      k.petYaw = k.yaw;
      k.petPh = o.s * 7.6f;
      Skel sk = personSkel(k, w, s);
      if (L * zoom < 58)
        drawPerson(b, sk, w, 2), fx.feet(sk, L);
      else
        drawFar(b, sk, w);
      if (k.kit && L * zoom < 80) carry(b, k, w, sk, s, false,v.eye);
    }
    for (int i = 0; i < BIRD_N; i++) {
      const BirdS &o = s.bird[i];
      vec3 d = o.p - v.eye;
      float L = len(d);
      if (L < 55 && dot(d, f) > -1 && bloodCall<grid_cam_loose>(L,.34f)) pigeon(b, o, i, L * zoom < 12);
    }
  }
};
static Life life;
// ---- traffic -----------------------------------------------------------------
// Everybody who drives in the neighbourhood is an Agent that follows the lanes of gMap. The ones close to the player also hold a slot in `cars`, on rails, so
// that they can be hit, stolen and heard; the rest exist only here and are handed to the vehicle renderer as extra VehS, so a car looks the same on both sides
// of that border and the streets stay full as far as one can see. Parked cars work the same way: every legal space has its car for good, and only the nearest
// ones are real. The code is in 73_traffic.inc.
struct Traffic {
  // A single blocked exit can form a queue long before the city-wide average changes.
  static bool queued(int stopped,int count,float held) {
    return count>1 && (held>5*count || (stopped>=2 && stopped*2>=count));
  }
  static constexpr float streetShare = .40f;  // civilian traffic, after the district cap
  static const int AG = 560, KEEP = 14,
                   FAR_N = 30 * 29;  // agents; slots of `cars` left to others; far records kept, 30 a second for as long as a replay can reach back
  static constexpr float SIGHT = 300, GONE = 330, INF = 1e9f;
  static const uint32_t PARKED = 0x40000000;               // agents appear in the open no nearer than SIGHT; PARKED + index is the gen of a parked car
  enum Stage : uint8_t { T_DRIVE, T_HIT, T_BACK };         // on the lane; knocked off it, physics has the car; steering back to it
  enum Halt : uint8_t { H_NONE, H_BUS, H_FARE, H_GOODS };  // bus stop; a cab letting somebody in or out; a van double-parked with its hazards on
  struct Agent {
    bool on = false;
    uint8_t kind = 0;
    Stage st = T_DRIVE;
    Halt halt = H_NONE;
    int8_t drv = DR_CIVIL;
    uint32_t gen = 0;
    vec3 col;
    int car = -1;  // car: slot in cars, or -1
    int plan[4] = {-1, -1, -1, -1}, back[2] = {-1, -1};
    float s = 0, v = 0, acc = 0, want = 0;  // plan: this lane and the next three pieces of the way. s: front axle along plan[0]. want: acceleration asked for
    vec3 F, T, p, dir{1, 0, 0};
    float lat = 0, latV = 0, latT = 0, steer = 0, odo = 0;  // front and rear axle on the road, middle of the body, heading. lat: how far the front axle is
                                                            // right of the lane's middle, latT: where it should be
    float pace = 1, head = 1.2f, s0 = 2, A = 2, off = 1,
          rude = 0;  // share of the speed limit, headway, standing gap, acceleration, distance kept from the stop line, 0 polite .. 1 cab driver on a bad day
    float wait = 0, slow = 0, clear = 0, give = 0, honk = 0, panic = 0, way = 0, haltT = 0, haltS = 0, haltLat = 0, mindT = 0, sigT = 0, dive = 0, diveV = 0,
          roll = 0, tm = 0, age = 0, quiet = 0, back_ = 0, lastBack = 0, push = 0, asked = 0;
    int askLane = -1, haltLane = -1, sig = 0,
        foe = -1;  // wait: seconds held up by something other than a light; slow: seconds in this queue, red lights included; clear: a siren is behind him and
                   // he makes room by going on over the crossing, give: he stops short of it because one is coming from the side; way: seconds left of making
                   // way; back_: metres still to reverse; push: somebody in front needs him to back up; askLane: stuck and asking to be let into that lane;
                   // shut: somebody is in the way of moving over; foe: what is in front, see Ob
    uint32_t ticket = 0;
    long at = 0;
    int lights = 0;
    bool shut = false, run = false, limp = false, late = false, vacant = false;
    vec3 fear;  // at: tick of the last move    // ticket: order of entering the junction; run: going through on this yellow; late: the brakes are on
    float cd[3] = {};
    char why = 0;  // why: what the junction in front makes him wait for: l the light, x no room beyond it, c somebody crossing, y right of way (for tests).
                   // held: distance to the car ahead, the junction, anything else (for tests)
  };
  struct Ob {
    vec3 p, f, v;
    float hx, hz;
    int who, next;
  };  // something solid on or near the road, as a box. who: agent index, 1000 + slot in cars, 2000 + pedestrian, 3000 the player on foot
  struct Geo {
    bool line = true, level = true;
    vec3 d;
    std::vector<vec3> t;
    std::vector<float> lim;
    float vmin = 99, pr = 0, early = 0, ease = 1;
    int from = -1;
    bool shut = false;
    std::vector<int> over;
  };  // per lane: straight, flat, its direction, tangents and speed limits at its points, lowest limit, right of way, and for links the lane they leave. shut:
      // nobody drives there: it lies over another road's lane, or is a turn that would only hold others up; ease: how well the traffic gets away at the end of
      // it, 1 as usual; early: how much sooner than at its end one has to stop because a path across the junction cuts the corner; over: lanes of another road
      // that this one crosses at a flat angle without a junction
  struct Clash {
    int o;
    float a0, a1, b0, b1;
    bool merge;
  };  // where another path across the junction comes too close: stretch of this one, stretch of the other. merge: side by side for a while, not across
  struct Spot {
    vec3 p;
    float yaw = 0;
    int8_t kind = -1;
    bool locked = false;
    vec3 col;
    int car = -1;
    float gone = -INF;
  };  // a parking space and the car in it; gone: when that car was taken away
  struct FarS {
    vec3 p;
    float v, yaw, pitch, odo;
    uint32_t gen;
    int lights;
    uint8_t kind, r, g, b;
  };
  struct Ask {
    int lane, who;
    float s;
  };
  struct Act {
    int lane;
    float want;
  };
  std::vector<Agent> ag;
  std::vector<Geo> geo;
  std::vector<std::vector<Clash>> clash;
  std::vector<std::vector<float>> stops;
  std::vector<Spot> spot;
  int deliveryBay=-1;
  std::vector<std::vector<int>> spotBin;
  std::vector<Act> act;
  std::vector<Ask> asks;
  std::vector<int> ord, near_;
  std::vector<int> lo, hi, touched;  // ord: agents by lane and distance; lo..hi: the part of it on each lane
  std::vector<Ob> ob;
  std::vector<int> cell;
  std::vector<std::vector<FarS>> rec;
  std::vector<float> recT;
  long recN = 0;
  std::vector<VehS> extra;
  struct Stray {
    int car;
    uint32_t gen;
    float t;
  };
  std::vector<Stray> stray;
  uint32_t slot[VEH_MAX] = {};  // gen of the car this module put in each slot of `cars`, 0 for other people's
  Rng r{313};
  long tick = 0;
  uint32_t tickets = 0;
  vec3 last{1e6f, 0, 0}, mid{1e6f, 0, 0}, spotMid{1e6f, 0, 0};
  float actT = 0, jam = 0, hum = 0, hornAt = 0, clock_ = 0, ease = 1;
  bool ready = false;
  int kerb = 0;  // ease: share of the usual traffic, set by a running job every tick. clock_: the time the drivers live in; behind gTime while the streets are
                 // being filled. kerb: parked cars close enough to want a slot
  void init();
  void step(float dt, vec3 c);
  void drawSignals(MB &b, vec3 eye);
  void gather(const Snap &s, const View &v);  // gather fills `extra` for the renderer
  // For the police and the missions: take a car out of traffic for good (it keeps its driver and becomes VM_SIM), or give a VM_SIM car with a driver back to
  // it. The second returns false when it does not stand on a lane.
  void release(int car);
  bool adopt(int car, bool steer = false);
  bool fetch(int car);
  void sweep(vec3 p, float R);  // adopt: takes over a car with its driver, steer: also one that stands askew; fetch: somebody on foot takes what stands about;
                                // sweep: nobody within R of p any more, for places nobody can see
  int count(int *moving = nullptr) const {
    int n = 0, m = 0;
    for (auto &a : ag)
      if (a.on) {
        n++;
        m += a.v > 1;
      }
    if (moving) *moving = m;
    return n;
  }

  static void applyPose(Vehicle &c,const gridlock_TrafficPose &pose,float dt,float steer,int lane,int lights);

 private:
  friend struct TrafficTest;
  void reset(vec3 c);
  void survey();
  void coverage(vec3 c);
  void eval(int id, float s, vec3 &p, vec3 &d) const;
  void along(const Agent &a, float ds, vec3 &p, vec3 &d) const;
  void sort();
  void obstacles();
  void refill(vec3 c);
  float density(int lane) const;
  int kindFor(int lane);
  bool put(int lane, float s, bool open);
  void drop(Agent &a);
  int pick(const Agent &a, int lane);
  void extend(Agent &a, int from);
  void think(int i);
  void ponder(int i, float dt);
  void move(int i, float dt);
  void stand(Agent &a);
  float space(const Agent &a, int me, float way, int *who = nullptr) const;
  float junction(Agent &a, float &hold);
  void gather_(const Agent &a, float reach);
  bool change(int i, int to, float gain);
  void promote(vec3 c);
  void sync(int i, float dt);
  void crashed(int i, float dt);
  bool rejoin(Agent &a);
 public:
  void getOut(Agent &a, int mood);
 private:
  void parked(vec3 c);
  void adopt();
  void hear(vec3 c);
  void blow(Agent &a, float loud);
  void record();
  float rearOf(const Agent &a) const { return VEH[a.kind].axF + VEH[a.kind].half.x; }
  float noseOf(const Agent &a) const { return VEH[a.kind].half.x - VEH[a.kind].axF; }
  static bool seen(vec3 p, float reach = INF);
  static uint8_t b8(float x) { return (uint8_t)clampf(x * 255 + .5f, 0, 255); }
};
static Traffic traffic;
