# GRIDLOCK Metal

A lightweight, native **C++17 + Apple Metal + MetalFX** open-world NYC action, driving, and first-person shooter engine for Apple Silicon Macs (macOS 13.0+), forked from Bijan Bowen's [GRIDLOCK '02](https://github.com/OminousIndustries/gridlock-02).

No game engine, no 10 GB runtime: the entire playable Manhattan & Cedar Ridge open world, soft-body vehicle deformation, procedural audio, character animation, weapons, interiors, traffic, and police AI compile straight into a single native macOS app (~160 MB including 2K CC0 PBR textures and character/weapon geometry).

> **Want to help build this?** GRIDLOCK Metal is an open community playground for pushing a pure, zero-engine C++17 + Apple Metal open-world game as far as it can go. Whether you love Metal shaders, vehicle physics, weapons, AI, 3D CC0 interiors, or Apple Silicon performance tuning, **Issues and Pull Requests are very welcome!** See [Contributing](#contributing--join-the-project) below.

![GRIDLOCK Metal - Hell's Kitchen Night Rain Reflections](docs/hero-night-rain.jpg)

## Screenshots

| **Car Photo Mode (Honda Civic Type R, Shallow DOF)** | **Bodycam + Flashlight Inside Walkable Lucky 7 Deli** |
| :---: | :---: |
| ![Honda Civic Type R Photo Mode](docs/photo-mode-civic.jpg) | ![Bodycam Flashlight in Walkable Lucky 7 Deli](docs/bodycam-deli.jpg) |
| **True Cockpit FPV (LHD Sedan, 2K Hands on Wheel)** | **True Cockpit FPV (RHD Civic Type R, 2K Hands)** |
| ![LHD Sedan Cockpit FPV](docs/cockpit-sedan.jpg) | ![RHD Civic Type R Cockpit FPV](docs/cockpit-civic.jpg) |
| **Neon Storefronts & Wet Reflections in the Rain** | **Wide-Angle Bodycam FPS on 47th Street** |
| ![Night Storefronts and Sportbike in Rain](docs/night-shops.jpg) | ![Daytime Bodycam FPS on 47th Street](docs/fps-street.jpg) |

| **Stanier Classic, Tail Fins & Ruby Lenses** | **Stanier Classic in Night Rain** |
| :---: | :---: |
| ![Stanier Classic from behind](docs/stanier-tail.jpg) | ![Stanier Classic in night rain](docs/stanier-rain.jpg) |

| **Flyable Jets on the Hudson Airfield** | **Jet Skis and Speedboats on the Hudson** |
| :---: | :---: |
| ![Fighter jets on the airfield](docs/airfield-jets.jpg) | ![Jet ski on the Hudson River](docs/jet-ski.jpg) |

| **Test Block: a Wall Comes Down** | **Test Block: Shops After Dark** |
| :---: | :---: |
| ![Brick dust hanging over a broken house](docs/test-block-dust.jpg) | ![A lit pawn shop at night](docs/test-block-evening.jpg) |

![War zone in the quarry](docs/war-zone.jpg)

![Cedar Ridge Walkable Wooden Cottage Outside NYC](docs/cedar-ridge.jpg)
*Cedar Ridge: rural hills, gravel & paved roads, and walkable wooden cottages across the Hudson Bridge.*

## Highlights

- **Native Apple Metal + MetalFX Renderer:** Temporal anti-aliasing (TAA), per-object velocity motion blur, dual-scale corner ambient occlusion, AgX filmic tone mapping, HDR environment reflections, local car paint city reflections, dynamic rain & wet asphalt, indoor soft light grids, and four graphics presets (`Low` to `Ultra`).
- **First-Person & Bodycam Combat (8 Weapons):** Fists (`1`), Baseball Bat (`2`), Pistol (`3`), SMG (`4`), Scoped Bolt-Action Rifle (`6`), Pump-Action Shotgun (`7`), Heavy Machine Gun (`8`), and RPG-7 Launcher (`9`), with CS:GO-style recoil patterns, physical spent brass casings, door/wood penetration, close-range shotgun pushback, and breachable brick facades.
- **Realistic Injuries & Physics:** Skeletal hit zones (head, torso, arms, legs), limping, guarded arms, crawling, slow bleedout with wound grabbing and growing blood pools, extreme close-range dismemberment (respects the `Blood effects` option), and momentum-based pedestrian shoulder bumping.
- **Test Block:** A small map where houses are built brick by brick. Walls, floors, furniture and lamps come loose piece by piece, heap up and wedge with [Jolt Physics](https://github.com/jrouwe/JoltPhysics), and leave dust hanging in the sunlight.
- **War Zone:** A mode of its own in the quarry: two sides with soldiers who find their way from cover to cover, tanks one can drive, and air strikes one can shoot down with the RPG.
- **Wounds That Matter:** Calibre, place, earlier injuries and the person decide what happens: people limp, crawl, hold the wound, get back up or slowly pass out.
- **Boats, Helicopters, Planes & Jets:** Jet skis and speedboats on the Hudson, swimming and diving, helicopters, propeller planes, and fighter jets that take off from the airfield or the carrier deck. Every aircraft that stands around can be boarded, and police aircraft join in at high wanted levels.
- **Weapon Wheel & Grenades:** An eight-sector slow-motion weapon wheel and grenades thrown on foot or from the car window.
- **Characters:** Recorded walk, run, vault and climb cycles, hands fitted to each weapon, short hair made of single tufts, and falls that differ by where a person was hit.
- **True Cockpit FPV & Soft-Body Driving:** 4 vehicle camera modes (`Chase`, `Far`, `Hood`, and `Cockpit FPV` for both LHD US cars and RHD JDM Hondas like the Civic Type R) with 2K hands gripping the rotating steering wheel, G-force head inertia, drive-by shooting through open windows, lattice soft-body car crumpling, detachable panels, dragging-bumper sparks, handbrake drift physics, and Car Photo Mode.
- **Xbox Wireless Controller (GTA-Style Layout):** Native macOS `GameController` + dual-motor `CoreHaptics` support over Bluetooth or USB-C (left-handle bass rumble for explosions/crashes/shotguns, right-handle sharp rumble for MG/SMG/tire slip), full on-foot, vehicle, drive-by, IFONE, shop, and Photo Mode bindings.
- **More Walkable Interiors:** Apartments, bars, diners, offices, hotel rooms and a hotel lobby, built from room plans in `assets/rooms`.
- **Walkable Shops, Rooftop, Cedar Ridge & IFONE:** Four immediately walkable shops on 47th Street (Deli, Pizza, Record Store, Video Store) plus rooftop ladder access, the rural Cedar Ridge expansion across the Hudson Bridge, and an interactive in-game IFONE (`F2` / Xbox `D-Pad Up`).

## Install or Update

One command in Terminal installs the newest release into `/Applications`, or updates it. Run the same command again whenever you want the latest version:

```sh
curl -fsSL https://raw.githubusercontent.com/freapsy/gridlock-metal/main/update.sh | zsh
```

It checks the download, never touches your saves, and does nothing while the game is running. Needs Apple Silicon and macOS 13.0+. The app is signed ad hoc and not notarized. You can also get the ZIP from [Releases](https://github.com/freapsy/gridlock-metal/releases/latest).

## From Code Picture to Game

`vorbild/` holds small offline path tracers written in Metal. A subject (street corner, head, gun steel, tail of a car) is first drawn there as a pure code picture, then its shapes and materials are carried over into the real-time game.

## Build & Run (macOS 13.0+, Apple Silicon)

Requires Xcode Command Line Tools (`clang++`, Apple Metal, MetalFX, GameController, CoreHaptics).

```sh
# Syntax check
make check

# Build the standalone macOS app bundle (build/GRIDLOCK '02 FPS.app)
make -j4 app

# Launch
open "build/GRIDLOCK '02 FPS.app"
```

### Automated Regression Tests

Always point `GRIDLOCK_SAVES` to a temporary directory when running tests so your personal save files are untouched:

```sh
T="$(mktemp -d /tmp/gridlock-metal-test.XXXXXX)"
mkdir -p "$T/saves"
make -j4 build/fps build/hits build/look
GRIDLOCK_SAVES="$T/saves" build/fps metal rules   # Gameplay & controller rules
GRIDLOCK_SAVES="$T/saves" build/hits              # Hit zones & effects test
GRIDLOCK_SAVES="$T/saves" build/look metal bench 1280 720
RIDE=plane QUALITY=0 GRIDLOCK_SAVES="$T/saves" build/look metal bench 1280 800   # also: sea, air, fly, ski, heli
```

## Controls

| Action | Keyboard / Mouse | Xbox Wireless Controller |
|---|---|---|
| Move / Look | `W A S D` / Mouse | `LS` / `RS` |
| Sprint / Jump & Ladder / Crouch | `Shift` / `Space` / `X` | `L3` / `A` / `B` |
| Aim / Fire / Reload | Right-Click / Left-Click / `R` | `LT` / `RT` / `X` |
| Weapons (8 slots) | `1`..`4`, `6` Rifle, `7` Shotgun, `8` MG, `9` RPG | `LB` / `RB` |
| Refill Ammo / Melee Kick | `5` / `K` | `D-Pad Left` (on foot) / `R3` |
| Enter Vehicle / Interact | `F` / `E` | `Y` / `D-Pad Right` |
| In-Game IFONE / Camera | `F2` / `C` (`Chase / Far / Hood / Cockpit`) | `D-Pad Up` / `D-Pad Down` |
| Car: Gas / Brake / Handbrake | `W` / `S` / `Space` | `RT` / `LT` (analog) / `RB` or `A` |
| Car: Drive-By Aim & Fire | Hold Right-Click + Left-Click (`3`/`4` switch, `R` reload) | Hold `LB` + `RB` (`X` switch / reload) |
| Car: Horn / Look Back / Radio | `H` / `V` / `B` | `L3` / `R3` / `D-Pad Left` |
| Car: Photo Mode | `Shift+C` (`Esc` exit) | `L3 + R3` (`B` exit) |
| Weapon Wheel | Hold `Tab` | Hold `LB` |
| Throw Grenade | `G` | `LT` + `D-Pad Left` |
| Helicopter / Plane | `Space` / `Shift` power, `W A S D`, `Q` / `E` rudder | `RT` / `LT`, `LS`, `LB` / `RB` |
| City Map / Pause & Options | `M` / `P` | `View` / `Menu` |

## Contributing & Join the Project

We want to build **GRIDLOCK Metal** together with anyone who loves fast native C++, Apple Metal, open-world sandboxes, and classic GTA-style chaos. You do not need a giant team or a 10 GB engine to ship something wild!

**High-impact areas looking for contributors:**
- **Graphics & Metal Shaders:** Wet-asphalt puddle reflections, volumetric atmosphere, explosion lighting, and M1 Air 60 FPS optimization.
- **Combat & Gameplay:** Ragdoll/injury polish and smarter police pursuits.
- **Vehicles & Cockpits:** New cars, animated dashboard needles, engine audio synthesis, and soft-body crash physics.
- **Open World Expansion:** More room plans, a turbine sound for the jets, and more to do on the water and in the air.
- **Testing & Feedback:** Playtesting on M1/M2/M3/M4 Macs, Xbox/DualSense controllers, bug reports, and new rules in `tests/`.

**Jump right in:**
- Open an [Issue](https://github.com/freapsy/gridlock-metal/issues) to share an idea, bug report, or benchmark from your Mac.
- Fork the repo and open a [Pull Request](https://github.com/freapsy/gridlock-metal/pulls) (see [CONTRIBUTING.md](CONTRIBUTING.md) for the 2-minute build & test checklist).
- If you like the direction, leave a **Star** to help other C++ and Apple Silicon devs discover the project!

## Credits & Licensing

See [CREDITS.md](CREDITS.md) for full attribution of the original game ([OminousIndustries/gridlock-02](https://github.com/OminousIndustries/gridlock-02)), community PRs, CC0 asset sources (MakeHuman and Poly Haven), and licensing scope.
