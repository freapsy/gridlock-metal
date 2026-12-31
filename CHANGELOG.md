# GRIDLOCK Metal changelog

The Blood port is the maintained edition. The [previous C++ release](https://github.com/freapsy/gridlock-metal/releases/tag/v2026.12.25-4) is still available.

## Build 125 · Through the windshield

- A hard crash can throw the driver through the windshield. The driver braces, rolls and gets back up. Wrecks shed parts, burn and trail dark smoke after a blast.
- The camera glides into first person. The SMG has a slimmer sight, a slight zoom and a new reload.
- Hits have clearer markers. Opponents stagger before falling. Impacts, weapons and street echoes have new sounds.

## Build 124 · Shared first-person controls

- Classic, Test Block, Sunny and War Zone now share unlimited sprint, pistol and SMG reloads, weapon finishes and rifle ballistics. See [Controls](docs/CONTROLS.md) for scope settings.
- Armed opponents on the street can duck under sustained fire.
- One Sunny menu entry brings together the meadow, salt mountain, timber house, resident and Bandit 427. Continue still opens Classic saves.

## Build 123 · Across the quarry

- War Zone added a scoped rifle with 6×, 12× and 24× zoom, adjustable range and bullet travel time.
- Sprinting on foot no longer has a time limit in War Zone. Aiming interrupts it.

## Build 122 · War Zone at Mill 02

- Hold the striped lane in Mill 02 to drain enemy reserves. Flank along the eastern conveyor or breach the concrete barrier with a grenade. [Gameplay clips](https://github.com/freapsy/gridlock-metal/tree/gameplay-videos#readme)
- Infantry combat replaces active vehicles and jets by default. Launch with `GRIDLOCK_WAR_CLASSIC=1` for the previous rules.
- Empty and partly full magazines have different first-person pistol and SMG reloads. Near misses can make opponents duck.

## Build 121 · Ultra on Apple Silicon

Metal keeps temporary color and depth samples in tile memory, blends reflections and fog in one pass and skips ambient occlusion samples once their contribution reaches zero. Ultra keeps its resolution, 4× MSAA, temporal antialiasing and detail distances.

## Build 120 · Characters at West Pier

- Hold Option while opening GRIDLOCK Blood to visit West Pier without loading or writing a save.
- The visitor has a revised jawline, more natural facial movement and finer hair. Both characters have new outfits with shirt folds that follow their arms. Hair and shadow detail scale with distance.

## Build 119 · Street life in Test Block

- Start near the Bandit 427. Pedestrians head for the crossing and four drivers travel in both directions.
- New daylight, asphalt shading, trees, eight storefronts and rounded towers change the street. The 16 new buildings have solid exteriors. The six original buildings still break apart. One shop now has an upstairs floor.

## Build 115 · Sunny and the log cabin

- Fixed a crash after a close-range head hit, including when opening the pause menu.
- The furnished cabin has hanging baskets, window reflections and varied wood grain.
- The public app includes the original voices and subtitle fallback. Extended NPC recordings are optional. Place a local GSV1 pack at `~/Library/Application Support/GRIDLOCK Blood/street-voices.bin`. The [installer](update.sh) preserves a matching bundled pack. Back it up before replacing the app in Finder.

## Build 104 · New faces on the streets

Pedestrians, shop staff, police and vehicle occupants share the detailed male and West Pier body models. Clothes follow the joints across three detail levels. The game reuses outfits and face shapes across frames.

## Earlier notes

### Ultra on Retina displays

Ultra renders up to 1920 pixels across and uses MetalFX on larger displays. A 2560 × 1440 display gets a 1920 × 1080 scene. At 2560 × 1600 the scene is 1920 × 1200. The renderer skips empty material passes for repeated objects.

### Test Block, Bandit 427 and Arsenal III

- The Bandit 427 has working instruments, a detailed V8, new wheels and layered paint. Eight assemblies can detach in a blast.
- Arsenal III updates grips, weapon models, recoil, reloads and hit feedback.
- House 06 has a kitchen and piano room. Windows, walls, furniture and the upper floor break apart. Find the tractor and pond southeast of the street and fallen trees to the northwest.

### Graphics on Mac

Ultra keeps 4× MSAA and temporal antialiasing. Lower presets use adaptive resolution. High starts at up to 1920 pixels across. Menus and the HUD keep full display resolution. See the [Bandit studio and M4 test guide](tools/bandit/README.md).
