# GRIDLOCK Metal

Crash your car, fly through the windshield, get back up and keep playing. GRIDLOCK Metal is a free open-world game for Apple Silicon Macs.

[Download for Mac](https://github.com/freapsy/gridlock-metal/releases/latest/download/GRIDLOCK-Blood.zip) · [Install help](#install-or-update) · [Build with us](#build-with-us) · [Controls](docs/CONTROLS.md) · [Changelog](CHANGELOG.md)

![A street in Hell's Kitchen at dusk](docs/hero.jpg)

Take on a mission in Classic or cross the Hudson Bridge to explore Cedar Ridge. For a shorter ride, start in Test Block, hop into the red Bandit 427 with `F` and press `C` until you're looking over the wheel.

We want to build the sickest open-world game on the Mac, together, and keep it running smoothly. Help us make it look better, feel better and run faster. [Build with us](#build-with-us).

## Install or update

You need an Apple Silicon Mac with macOS 15 or later. Nothing else to install.

1. Quit the game if it's running.
2. [Download GRIDLOCK-Blood.zip](https://github.com/freapsy/gridlock-metal/releases/latest/download/GRIDLOCK-Blood.zip) and unzip it.
3. Drag `GRIDLOCK Blood.app` into Applications and open it.

**If macOS blocks the app:** it's signed locally and hasn't been notarized by Apple. If you trust the download, try to open it once, then go to System Settings > Privacy & Security > Open Anyway.

Tested on a Mac mini M4. We haven't measured this build on M1, so start with Low on an M1 MacBook Air.

Prefer Terminal? The [installer](update.sh) downloads the latest version and also handles updates.

```sh
curl -fsSL https://raw.githubusercontent.com/freapsy/gridlock-metal/main/update.sh | zsh
```

## Gallery

| ![A driver flying through the air after a head-on crash](docs/crash.jpg) | ![An RPG round explodes against a wrecked car](docs/explosion.jpg) |
| :---: | :---: |
| Through the windshield | One last hit |
| ![A helicopter flying above Manhattan](docs/flight.jpg) | ![First-person view down the sights of an SMG](docs/first-person.jpg) |
| Above Manhattan | First-person combat |
| ![A log cabin in a flower meadow with the Bandit 427 parked outside](docs/sunny.jpg) | ![A yellow classic car on a wet, neon-lit street at night](docs/night-rain.jpg) |
| Sunny | Rain in Hell's Kitchen |
| ![Aiming at a soldier behind sandbags in a quarry](docs/war-zone.jpg) | ![The lit entrance of Mill 02 at night](docs/war-zone-night.jpg) |
| War Zone | War Zone at night |

## What's in it

- Drive from the cockpit or switch to a chase camera. A hard crash can send you through the windshield.
- Swim in the Hudson, take a jet ski or fly a plane from Hudson Airfield.
- Switch to first person and try eight weapons, from fists to an RPG.
- In Test Block, knock a hole in a wall and watch the bricks pile up.
- In War Zone, hold the striped lane inside Mill 02 to drain enemy reserves.
- In Sunny, walk through the meadow to the log cabin and look for the salt mountain.

## Build with us

- **Give the Bandit a new look.** Design a new set of wheels in [bandit_exterior.blood](engine/mesh/bandit_exterior.blood) and share a before-and-after shot from Photo Mode.
- **Crash physics.** Compare two crashes at the same speed, one head-on and one at an angle. Check how [car_dent.blood](engine/car_dent.blood) spreads the damage.
- **Make getting back up feel better.** Try different timings after a windshield crash in [player_recovery.blood](engine/player_recovery.blood) and share a short clip.
- **Playtest on your Mac.** No coding needed. If a turn feels choppy, [open an issue](https://github.com/freapsy/gridlock-metal/issues/new) with the location, your chip, macOS version, resolution and graphics preset.

See [Contributing](CONTRIBUTING.md) for the pull request checklist.

## Build from source

Install the Xcode Command Line Tools and [Blood 0.0.23 for macOS arm64](https://github.com/anomalyco/blood/releases/tag/v0.0.23). Keep `blood` beside `std-store`, add its folder to `PATH` and run these commands from the repository root.

```sh
make blood-test
make check
make -j4 app
open "build/GRIDLOCK Blood.app"
```

See [Building and testing](docs/BUILDING.md) for setup details, gameplay tests and benchmarks.

By line count, Blood accounts for over half of the game's code (about 140,000 lines of Blood and 116,000 of C++). Roughly half the Blood lines are 3D models ported from C++. The renderer uses C++ and Metal.

## Credits

GRIDLOCK Metal is a fork of Bijan Bowen’s [GRIDLOCK '02](https://github.com/OminousIndustries/gridlock-02). We used Claude Opus 5.6 and Astra 6.3 for AI assistance.

See [Credits and permissions](CREDITS.md) and [Third-party notices](THIRD_PARTY.md).
