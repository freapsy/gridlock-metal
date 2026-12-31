# Contributing to GRIDLOCK Metal

Contributions of all sizes are welcome: bug fixes, Metal shader work, new vehicles, walkable interiors, weapon mechanics, physics tuning, controller haptics, M1/M2/M3/M4 benchmarks, and tests.

## Where You Can Help Right Now

- **Blood port**. Write new gameplay rules in [engine/](engine/) using Blood. Keep platform calls, world queries and binding code in [src/](src/). Remove the corresponding native rule when porting it. Generate the C header with the build and add regression tests for the behavior.
- **Good first task**. In [controls.blood](engine/controls.blood), add a test that tapping `Tab` in a car can't bring back a rifle you used on foot.
- **Character motion**. Start in [impact_response.blood](engine/impact_response.blood) for the standing or falling decision, [balance_response.blood](engine/balance_response.blood) for the player, replay and step clearance, and [balance.blood](engine/balance.blood) for joint targets. [fall_impact.blood](engine/fall_impact.blood) initializes physics from the observed skeleton. [fall_balance.blood](engine/fall_balance.blood) handles foot placement, knee support and palm contact. Use the `balance`, `response` and `bodies` test groups after changes.
- **Graphics & Apple Metal**. PBR material detail, M1 Air performance and optional M3/M4 Ultra effects in [renderer.h](src/renderer.h) and [gfx_metal.mm](src/gfx_metal.mm).
- **Combat, Weapons & Physics**. Ragdoll and injury polish, and police AI tactics.
- **Vehicles & Driving**. New vehicles, drift tuning and soft-body damage improvements in [vehicles.h](src/vehicles.h), [crash.h](src/crash.h), [camera.h](src/camera.h) and [car_dent.blood](engine/car_dent.blood).
- **Open World**. More [room plans](assets/rooms/) and things to do on the water and in the air. See [city_kit.h](src/city_kit.h), [world.h](src/world.h), [map.h](src/map.h) and [cedar_ridge.h](src/cedar_ridge.h).
- **Controls & QA**. Test [controller bindings](docs/CONTROLS.md) on real hardware from M1 Air through M4 and add [regression tests](tests/). See [pad.mm](src/pad.mm), [pad_play.h](src/pad_play.h) and [controller.blood](engine/controller.blood).

## Quick Workflow

1. Fork `freapsy/gridlock-metal` and create a focused feature or bugfix branch.
2. Use Blood 0.0.23, C++17 and Apple Metal. See [Building and testing](docs/BUILDING.md). Keep the existing header include order in `gridlock.cpp`.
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
