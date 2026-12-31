# GRIDLOCK Metal · Blood port

**GRIDLOCK Blood replaces the previous C++ edition as the actively maintained version of this game.** New gameplay, fixes and performance work will continue here on `main`. The [previous C++ release](https://github.com/freapsy/gridlock-metal/releases/tag/v2026.12.25-4) remains available.

This is a playable, ongoing port. Blood handles parts of the simulation, weapons, traffic, vehicle physics and procedural geometry in [engine/](engine/). The native C++17 host still runs the rest of the game, including the Apple Metal renderer and the Jolt integration. The app runs on Apple Silicon without a separate Blood installation.

GRIDLOCK Metal grew out of Bijan Bowen’s [GRIDLOCK '02](https://github.com/OminousIndustries/gridlock-02). Explore Manhattan and Cedar Ridge on foot or behind the wheel, take on missions and switch to first person. See [Credits](CREDITS.md) for the original game and community contributions.

**[Download the latest build for Mac](https://github.com/freapsy/gridlock-metal/releases/latest)** · [Install or update](#install-or-update) · [Contribute](CONTRIBUTING.md)

**Build 125 · Through the windshield**

A hard crash can throw you through the windshield. The body braces, rolls and gets back up. Wrecks lose parts, keep burning and leave dark smoke after an explosion.

The camera now glides between the street view and first person. The SMG has a slimmer sight, a light zoom while aiming and a new reload. Hits show clearer markers, and opponents stagger before they fall. Impacts, weapons and street echo have new sounds.

**Build 124 · Shared first-person controls**

Classic, Test Block, Sunny and War Zone now share unlimited sprint, first-person pistol and SMG reloads, weapon finishes and rifle ballistics. Hold **Shift** while running forward. Aiming interrupts the sprint. With the rifle (**6**) equipped in first person, hold the right mouse button and use **C** or the wheel for 6×, 12× and 24×. Press **H** to measure a target up to 300 m away. Press it again to return to 50 m. Allow for bullet travel when tracking moving targets.

On the streets, armed opponents can duck under sustained fire. Each location keeps its own rules, light and destructible objects. The single **SUNNY** entry takes you to the meadow with the salt mountain, timber house, resident and Bandit 427. Existing Classic saves are available through **CONTINUE**.

**Build 123 · Across the quarry**

In **WAR ZONE**, press **6** for the rifle and hold the right mouse button to look through the scope. **C** or the mouse wheel cycles through 6×, 12× and 24×. Press **H** to set the sight for the distance under the crosshair. Press it again to return to 50 m. Rounds take time to reach the target, so moving opponents can cross the reticle before the round arrives.

Hold **Shift** to sprint for as long as you like on foot. Aiming interrupts the sprint. This was originally exclusive to War Zone.

**Build 122 · War Zone at Mill 02**

Choose **WAR ZONE** on the title screen for an infantry fight in the quarry. Hold the striped lane inside Mill 02 to drain enemy reserves. Climb the pump house gallery for a view across the yard, flank along the eastern conveyor or breach the concrete barrier with a grenade. Watch the [gameplay clips](https://github.com/freapsy/gridlock-metal/tree/gameplay-videos#readme).

The first-person SMG and pistol have different reloads for empty and partially used magazines. Near misses can make opponents duck. Vehicles and jets are parked for this mode. Launch with `GRIDLOCK_WAR_CLASSIC=1` for the previous War Zone rules.

**Build 121 · Ultra on Apple Silicon**

Ultra keeps its resolution, 4× MSAA, temporal antialiasing and detail distances. The Metal renderer now keeps temporary colour and depth samples in tile memory. It also combines reflection and fog blending in one pass and skips ambient occlusion samples once their contribution reaches zero.

**Build 120 · Characters at West Pier**

Hold **Option (⌥)** while opening GRIDLOCK Blood to visit West Pier without loading or writing a save. Look for the woman in a teal shirt and jeans. Open the game normally to return to the main menu.

The visitor has a revised jawline, more natural eyelid and mouth movement, and finer hair detail up close. The player and visitor both have new outfits, with shirt folds that respond to arm movement. Watch their shoulders and hands as they walk. Hair and shadow detail scale with distance.

**Build 119 · Street life in Test Block**

Choose **TEST BLOCK** on the title screen. Start on the sidewalk near the Bandit 427, follow the pedestrians to the crossing or watch four drivers navigate the street in both directions. The street has new daylight and asphalt shading, more trees, eight new storefronts and rounded towers at both ends.

The 16 new buildings have solid exteriors. The six original buildings remain destructible, and a shop now has an upstairs floor you can explore.

**Build 115 · Sunny and the log cabin**

Build 115 fixes a crash when a detailed character was hit in the head at close range. Opening the pause menu after the hit could also trigger it.

The furnished timber house in the meadow includes hanging baskets, reflections in the windows and changing grain along each log. Build 124 brings these features together under **SUNNY**.

The public app includes the original sounds, voices and subtitle fallback. The extended NPC recordings are optional and stored separately. If you have a local GSV1 pack, place it at `~/Library/Application Support/GRIDLOCK Blood/street-voices.bin` before launch. The Terminal installer preserves a matching pack bundled inside an older app. When replacing an app manually in Finder, copy its optional pack first.

**Build 104 · New faces on the streets**

Pedestrians, shop staff, police and vehicle occupants now share the detailed male and West Pier body models. Street clothing follows the same joints as the body. Updated sleeves, collars, hair and shoes fit across three distance levels. The game reuses fitted outfits and face shapes across frames.

Open the city in normal play to see the new crowd. On an M1 MacBook Air, try Medium first, then High if movement stays smooth.

**Ultra on Retina displays**

Ultra renders the scene at up to 1920 pixels across and uses MetalFX on larger displays. At 2560 × 1440 the scene is 1920 × 1080. At 2560 × 1600 it is 1920 × 1200. Geometry and hair retain the previous Ultra detail distances. The renderer skips empty material passes for repeated objects.

**Test Block, Bandit 427 and Arsenal III**

Choose **TEST BLOCK** on the title screen to try the combined build. Look for the dark red Bandit 427 near the starting point. Press **F** to get in and **C** to change the camera.

- **Bandit 427** has a working instrument panel, a detailed V8, new wheels and layered paint. Eight assemblies can detach in a blast.
- **Arsenal III** updates the first-person grips, weapon models, recoil, reloading and hit feedback. Try **3** for the pistol, **4** for the SMG or **9** for the launcher.
- **House 06** is the two-story timber house at the intersection. Explore the kitchen and piano room, then test how the windows, walls, furniture and upper floor break apart.
- **Outdoors** you can follow the grass southeast to the tractor and pond, or head northwest behind the houses to the fallen trees.

**Graphics on Mac** — Ultra keeps 4× MSAA and temporal antialiasing. Lower presets retain adaptive resolution. High starts at up to 1920 pixels across. See the [Bandit studio and M4 test guide](tools/bandit/README.md) for reproduction steps. Menus and the HUD keep their full display resolution. Hold **Option (⌥)** while opening the game for a West Pier visit with saves disabled. Open normally to play with your existing Blood profile.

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

Requires **Apple Silicon and macOS 15 or newer**. For a MacBook Air M1, start with the Low graphics preset. Download `GRIDLOCK-Blood.zip` from [Releases](https://github.com/freapsy/gridlock-metal/releases/latest), extract it and copy **GRIDLOCK Blood.app** into Applications. The app is signed ad hoc and has no Apple notarization. macOS may block a downloaded copy.

To install or update from Terminal, quit the game first and run the [installer](update.sh). It checks the ZIP, app signature and executable before replacing the Blood app.

```sh
curl -fsSL https://raw.githubusercontent.com/freapsy/gridlock-metal/main/update.sh | zsh
```

The previous C++ app can stay installed. This edition stores its own progress under `~/Library/Application Support/GRIDLOCK 02 FPS Blood/`. It does not import or overwrite earlier saves.

## From Code Picture to Game

`vorbild/` holds small offline path tracers written in Metal. A subject (street corner, head, gun steel, tail of a car) is first drawn there as a pure code picture, then its shapes and materials are carried over into the real-time game.

## Build & Run

Install the Xcode Command Line Tools and [Blood 0.0.23 for macOS arm64](https://github.com/anomalyco/blood/releases/tag/v0.0.23). Keep the extracted `blood` executable beside its `std-store` directory. Put it on your PATH or set `BLOOD` to its absolute path. Run these commands from the repository root.

```sh
make blood-test
make check
make -j4 app
open "build/GRIDLOCK Blood.app"
```

The Makefile builds the Blood static library and its C header, compiles Jolt and the native host, bundles game resources and signs the app locally. Use `make -j4 dev` for a development binary.

### Gameplay tests

To check performance on a Retina display, run `make build/pier && build/pier bench 2560 1600`. The test skips saved games, checks resolution selection and times the title scene on Low and High. It then measures the same two views at West Pier with the character visible (+) and removed (−), at the same internal resolution. These are offscreen render times with a stationary camera, in milliseconds per frame. Actual play also includes simulation and display timing.

Use a temporary folder for test saves. The separate first-person tests cover shot confirmation, quick taps, body reactions, rate of fire and shooting from both sides of the cockpit.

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

To check the male player, run the following from the repository root. The first test drives the player through twelve seconds of standing, walking, accelerating and stopping at a fixed location. It checks foot placement, weight shift, hand control and folded triangles around the collar and chin. It writes six views including a blink. The second test replays four get-ups and checks hits against the right knee during three stages of the side get-up.

```sh
make build/people && (
  capture=$(mktemp -d) || exit 1
  GRIDLOCK_SAVES="$capture" GRIDLOCK_STUDY_FAST=1 build/people metal "$capture" player
  GRIDLOCK_SAVES="$capture" GRIDLOCK_BONES=1 GRIDLOCK_HERO=bare GRIDLOCK_STUDY_FAST=1 build/people metal "$capture" rise
  GRIDLOCK_SAVES="$capture" GRIDLOCK_HERO=bare GRIDLOCK_STUDY_FAST=1 build/people metal "$capture" balance
)
```

The balance study records five frames each of a lateral step, a forward stumble, a shoulder reaction and a knee dip on the Metal stage. It checks foot drift, jump distance and pelvis drop. Use `balance frames` to stream raw 1280×720 RGBA at 60 fps to stdout, bottom row first. The separate `fps metal balance` test checks the player, weapon grips, replay and the handoff to physics.

## Controls

On foot, press **C** to switch between first and third person. Select the pistol with **3** or the SMG with **4**. Hold the right mouse button to aim, left-click to fire and press **R** to reload. A quick SMG tap fires one round. Hold the button for automatic fire.

In a car, cycle **C** to reach the cockpit. Hold the right mouse button and look toward a side window before firing. The driver switches hands as you aim across the cabin.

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

We want to build **GRIDLOCK Metal** together with anyone who enjoys Blood, C++ and Apple Metal, open-world sandboxes, and classic GTA-style chaos. Small fixes, gameplay tests and measurements on different Macs are welcome.

**High-impact areas looking for contributors:**
- **Graphics & Metal Shaders:** Wet-asphalt puddle reflections, volumetric atmosphere, explosion lighting, and M1 Air 60 FPS optimization.
- **Combat & Gameplay:** Ragdoll/injury polish and smarter police pursuits.
- **Vehicles & Cockpits:** New cars, animated dashboard needles, engine audio synthesis, and soft-body crash physics.
- **Open World Expansion:** More room plans, a turbine sound for the jets, and more to do on the water and in the air.
- **Testing & Feedback:** Playtesting on M1/M2/M3/M4 Macs, Xbox/DualSense controllers, bug reports, and new rules in `tests/`.

**Jump right in:**
- Open an [Issue](https://github.com/freapsy/gridlock-metal/issues) to share an idea, bug report, or benchmark from your Mac.
- Fork the repo and open a [Pull Request](https://github.com/freapsy/gridlock-metal/pulls) (see [CONTRIBUTING.md](CONTRIBUTING.md) for the build and test checklist).
- If you like the direction, leave a **Star** to help other Blood and Apple Silicon developers discover the project!

## Credits & Licensing

See [CREDITS.md](CREDITS.md) for full attribution of the original game ([OminousIndustries/gridlock-02](https://github.com/OminousIndustries/gridlock-02)), community PRs, CC0 asset sources (MakeHuman and Poly Haven), and licensing scope.
