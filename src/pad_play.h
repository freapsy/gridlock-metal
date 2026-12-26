#pragma once
// A controller in the player's hands: which button is which key depends on what he is doing. Included by game.h, after Held.
// Reads no device itself, so a test can hand it any state; the window passes on what padRead() says.
struct PadPlay {
  bool was[PB_N] = {}, spent[PB_N] = {};  // spent: opened or closed a menu and does nothing more until it is let go
  int mode = -1;
  bool low = false, run = false, near_ = false;
  float again = 0, push = 0, shook = 0, snapT = 0, driveBuzzT = 0;
  int lastGear = 0;
  void step(PadState p, float dt, Input &in, Held &held) {
    play(p, dt, in, held);
    ink.alt = gPad ? label : nullptr;
    ink.guide = game.mode == Game::PLAY ? Hud::guide(hero.mode, hero.veh) : game.mode == Game::REPLAY ? (int)GU_TAPE : -1;
  }

  void play(PadState p, float dt, Input &in, Held &held) {
    gridlock_PadMemory state{mode, low, run, again, shook, driveBuzzT, lastGear};
    gridlock_Context scene{};
    gridlock_FpsSample sample{};
    scene.connected = p.on;
    if (p.on) {
      scene.mode = game.mode;
      scene.travel = hero.mode;
      scene.weapon = hero.weapon;
      scene.chart = front.page == Front::CHART;
      scene.photo = game.photo.on;
      scene.phone = IFone::phone.active();
      scene.shop = gShopMenu;
      scene.wheel = gWheel.open;
      scene.haptics = front.shake;
      scene.shake = game.shown.shake;
      sample.dead = hero.dead;
      sample.first = fps.active();
      sample.sprinting = player.sprinting;
      sample.aiming = player.aiming;
      sample.snap = snapT;
      scene.airborne = hero.mode == PM_BOARD ? sk8.st != SK_GROUND :
                       hero.mode == PM_BIKE && hero.veh >= 0 && gBikes[hero.veh].mode != BM_ROLL;
      scene.aircraft = hero.mode == PM_CRAFT && crafts.mine >= 0 && !crafts.c[crafts.mine].floats();
      if ((hero.mode == PM_CAR || hero.mode == PM_BIKE) && hero.veh >= 0 && cars.v[hero.veh].on) {
        const auto &v = cars.v[hero.veh];
        scene.vehicle = true;
        scene.gear = v.gear;
        sample.velocity = {v.v.x, v.v.y, v.v.z};
        sample.up_y = v.up().y;
        std::copy_n(v.slip, 4, sample.slip);
      }
    }
    const gridlock_Axes axes{p.lx, p.ly, p.rx, p.ry, p.lt, p.rt};
    bool keys[K_COUNT] = {};
    const auto frame = bloodCall<grid_fps_pad>(&state, &scene, &sample, &axes, dt, hero.has, WP_N,
                                               p.b, PB_N, was, PB_N, spent, PB_N, keys, K_COUNT);
    const auto &out = frame.input;
    if (!p.on && !gPad) return;
    gPad = p.on;
    mode = state.mode;
    low = state.low;
    run = state.run;
    again = state.repeat_time;
    shook = state.shake;
    driveBuzzT = state.buzz;
    lastGear = state.last_gear;
    in.any |= out.used;
    in.ax = out.ax;
    in.ay = out.ay;
    in.gas = out.gas;
    in.brake = out.brake;
    in.mx += out.mx;
    in.my += out.my;
    if (out.wheel) gWheel.at = {out.rx, -out.ry};
    if (out.look) look(out.rx, out.ry, dt, in, frame.cones, sample.first);
    held.pad(keys, in);
    auto pulse = [](const gridlock_WheelPulse &h) {
      if (h.seconds > 0) padRumble(h.low, h.high, h.seconds);
    };
    pulse(frame.shake);
    pulse(frame.skid);
    pulse(frame.shift);
  }
  void look(float rx, float ry, float dt, Input &in, const gridlock_FpsProbe &cones, bool first) {
    const vec3 eye = player.camEye;
    int npc = -1, car = -1;
    near_ = cones.slow_range > 0 && player.pick(eye, hero.look, cones.slow_range, cones.slow_cone, npc, car) && npc >= 0;
    const bool target = cones.snap_range > 0 && player.pick(eye, hero.look, cones.snap_range, cones.snap_cone, npc, car) && npc >= 0;
    const vec3 d = target ? player.chestOf(npc) - eye : vec3{};
    gridlock_Sight sight{push, snapT, mcam.yaw, mcam.pitch, in.mx, in.my};
    bloodCall<grid_stick_look>(&sight, rx, ry, dt, first, player.aiming, near_, target, d.x, d.y, d.z);
    push = sight.push;
    snapT = sight.snap;
    mcam.yaw = sight.yaw;
    mcam.pitch = sight.pitch;
    in.mx = sight.mx;
    in.my = sight.my;
  }

  // What stands on a keycap while the controller is in use. g: what he is doing (enum Guide), -1 in the menus. Empty: the key stays as it is.
  static std::string label(const std::string &k, int g) {
    static_assert(GU_FOOT == 0 && GU_BMX == 1 && GU_MOTO == 2 && GU_CAR == 3 && GU_SWIM == 4 &&
                  GU_BOAT == 5 && GU_HELI == 6 && GU_PLANE == 7 && GU_TAPE == 8);
    uint8_t input[16], output[16];
    if (k.empty() || k.size() > sizeof input) return {};
    std::copy(k.begin(), k.end(), input);
    const auto n = bloodCall<grid_fps_label>(input, k.size(), g, output, sizeof output);
    if (n > sizeof output) std::abort();
    return std::string(output, output + n);
  }
};
static PadPlay padPlay;
