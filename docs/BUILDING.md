# Build and test GRIDLOCK Metal

Use an Apple Silicon Mac with macOS 15 or later. Install the Xcode Command Line Tools and [Blood 0.0.23 for macOS arm64](https://github.com/anomalyco/blood/releases/tag/v0.0.23).
Keep the extracted `blood` executable next to its `std-store` directory. Add its directory to `PATH` or set `BLOOD` to the executable's absolute path.

## Build the app

Run these commands from the repository root.

```sh
make blood-test
make check
make -j4 app
open "build/GRIDLOCK Blood.app"
```

`make blood-test` runs the Blood tests. `make check` generates the Blood library and C header if needed, then checks the C++ host with Clang.
The app target compiles Jolt and the host, bundles the assets and signs the app locally. Use `make -j4 dev` for a development binary.

## Retina benchmark

Run `make build/pier && build/pier bench 2560 1600`. It skips saves, checks resolution selection and times the title scene on Low and High.
At West Pier it compares two views with the character visible (+) and hidden (-) at the same internal resolution.
Results are milliseconds per offscreen frame with a stationary camera. Gameplay also includes simulation and display timing.
See the [Bandit studio and M4 test guide](../tools/bandit/README.md) for car measurements.

## Gameplay tests

The Metal tests below use temporary directories. The first set covers shooting, hit feedback, body reactions, firing cadence and shooting through both side windows.

```sh
make -j4 build/fps && (
export GRIDLOCK_SAVES="$(mktemp -d)"
test -d "$GRIDLOCK_SAVES" || exit 1
for group in rules feedback trigger response balance cadence window driver motion air bodies craft use
do
  build/fps metal "$group" || exit 1
done
)
```

## Character motion

The player study checks foot placement, weight shifts, hands and mesh folds during a twelve-second walk and stop. It captures six views, including a blink.
The rise study replays four get-ups and checks hits to the right knee at three points during a side get-up.

```sh
make build/people && (
  capture=$(mktemp -d) || exit 1
  GRIDLOCK_SAVES="$capture" GRIDLOCK_STUDY_FAST=1 build/people metal "$capture" player
  GRIDLOCK_SAVES="$capture" GRIDLOCK_BONES=1 GRIDLOCK_HERO=bare GRIDLOCK_STUDY_FAST=1 build/people metal "$capture" rise
  GRIDLOCK_SAVES="$capture" GRIDLOCK_HERO=bare GRIDLOCK_STUDY_FAST=1 build/people metal "$capture" balance
)
```

The balance study captures five frames each of a lateral step, a forward stumble, a shoulder reaction and a knee dip.
It checks foot drift, jump distance and pelvis drop. Append `frames` after `balance` to stream raw 1280×720 RGBA at 60 fps to stdout, bottom row first.
The separate `fps metal balance` test covers weapon grips, replay and the transition to physics.

See the [contribution checklist](../CONTRIBUTING.md) before opening a pull request.
