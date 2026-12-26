# Contributing to GRIDLOCK Metal

Contributions of all sizes are welcome: bug fixes, Metal shader work, new vehicles, walkable interiors, weapon mechanics, physics tuning, controller haptics, M1/M2/M3/M4 benchmarks, and tests.

## Where You Can Help Right Now

- **Blood port**. New features and fixes target this edition. See [engine/](engine/) for the Blood simulation and [src/](src/) for the native host. Keep exported types and the generated C header compatible. Add a regression test when moving a rule between languages.

- **Graphics & Apple Metal (`src/renderer.h`, `src/gfx_metal.mm`):** PBR material detail, wet-street puddle reflections, time-of-day explosion lighting, M1 Air 60 FPS optimization, and optional M3/M4 Ultra effects.
- **Combat, Weapons & Physics (`src/player.h`, `src/fps.h`, `src/viewmodel.h`, `src/streetlife.h`):** 8-sector slow-motion weapon wheel, throwable grenades (on foot & from cars), ragdoll/injury polish, and police AI tactics.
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
