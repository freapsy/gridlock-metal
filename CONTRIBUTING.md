# Contributing to GRIDLOCK Metal

Contributions of all sizes are welcome: bug fixes, Metal shader work, new vehicles, walkable interiors, weapon mechanics, physics tuning, controller haptics, M1/M2/M3/M4 benchmarks, and tests.

## Where You Can Help Right Now

- **Blood port**. Write new gameplay rules in [engine/](engine/) using Blood. Keep platform calls, world queries and binding code in [src/](src/). Remove the corresponding native rule when porting it. Generate the C header with the build and add regression tests for the behavior.
- **Character motion**. Start in [impact_response.blood](engine/impact_response.blood) for the standing or falling decision, [balance_response.blood](engine/balance_response.blood) for the player, replay and step clearance, and [balance.blood](engine/balance.blood) for joint targets. [fall_impact.blood](engine/fall_impact.blood) initializes physics from the observed skeleton. [fall_balance.blood](engine/fall_balance.blood) handles foot placement, knee support and palm contact. Use the `balance`, `response` and `bodies` test groups after changes.
- **Graphics & Apple Metal (`src/renderer.h`, `src/gfx_metal.mm`):** PBR material detail, wet-street puddle reflections, time-of-day explosion lighting, M1 Air 60 FPS optimization, and optional M3/M4 Ultra effects.
- **Combat, Weapons & Physics**. 8-sector slow-motion weapon wheel, throwable grenades (on foot & from cars), ragdoll/injury polish, and police AI tactics.
- **Vehicles & Driving (`src/vehicles.h`, `src/crash.h`, `src/camera.h`):** New vehicles, animated cockpit gauges/needles, engine audio, drift tuning, and soft-body damage improvements.
- **Open World (`src/city_kit.h`, `src/world.h`, `src/map.h`, `src/cedar_ridge.h`):** Modular walkable buildings (shops, bars, hotel lobby with destructible props), boats & water gameplay, and airport/helicopter/aircraft systems.
- **Controls & QA (`src/pad.mm`, `src/pad_play.h`, `tests/`):** Controller haptics & GTA-style bindings, real hardware playtesting on M1 Air through M4, and automated regression tests.

## Quick Workflow

1. Fork `freapsy/gridlock-metal` and create a focused feature or bugfix branch.
2. Use Blood 0.0.23, C++17 and Apple Metal. Preserve `src/` header include order in `gridlock.cpp` intact.
3. Verify your changes before opening a Pull Request (always point `GRIDLOCK_SAVES` to a temporary folder):

```sh
make blood-test
make check
T="$(mktemp -d /tmp/gridlock-metal-pr.XXXXXX)"
mkdir -p "$T/saves"
make -j4 build/fps
GRIDLOCK_SAVES="$T/saves" build/fps metal rules
GRIDLOCK_SAVES="$T/saves" build/fps metal trigger
```

4. Include before/after screenshots or benchmark numbers in your PR description for visual or performance changes.

## Asset & License Rules

- Submit only original code/assets or properly attributed **CC0** assets (e.g., Poly Haven, MakeHuman).
- Do not include copyrighted game assets, unlicensed third-party code, save files, or personal/machine paths.
- Document any new CC0 assets in [CREDITS.md](CREDITS.md).

Have an idea before coding? Open an [Issue](https://github.com/freapsy/gridlock-metal/issues) and let's discuss it!
