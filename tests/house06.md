# Test Block · House 06

The two-storey clapboard house by the crossing is Hamlet::HOUSE[5]. Enter TEST BLOCK from the menu, or launch directly opposite the house with saves disabled. The second command opens the regular game window in first person.

```sh
make app build/house06
GRIDLOCK_HOUSE_PREVIEW=1 "build/GRIDLOCK Blood.app/Contents/MacOS/gridlock"
```

Adding `GRIDLOCK_RIDE=1` closes the preview after eight seconds. Giving GRIDLOCK_RIDE an absolute directory instead saves a window capture and frame timings there. The optional preview uses ordinary game simulation and the current quality preset. Launch the app normally to return to the title.

## Reproduce the visual and collision checks

```sh
mkdir -p build/house-hd build/house-low
build/house06 build/house-hd
build/house06 build/house-low low
```

Both runs require Metal. The high quality test saves 1920 × 1080 frames. Low uses 960 × 540. The test removes passing cars and pedestrians, holds the weather still and calls the game's blast function at two known positions. The first hit opens the music room, the second is above it. Shots 01–03 show the intact house, 04–05 the damage, 06 the first blast in progress and 07 the upper storey after the second blast.

The check requires a blocked ray below the window before the hit, a clear ray afterwards, surviving kitchen and dining table, one broken piano case and bench, no brick fragments, additional damage upstairs, and an intact reset without remaining fragments. It also checks debris positions on the raised pavement. The offscreen submission times are diagnostics only. A window run on the target hardware is needed to evaluate playability.

## Where to make changes

House 06 is a live Test Block house. There is no separate Bloodshot scene. Edit these Blood sources and rebuild with `make blood-test` and `make -j3 app build/house06 build/fps`. A full gameplay regression run is `build/fps metal rules`.

- `engine/mesh/cottage_scene.blood` owns the lot and window selection, the two-storey layout with 31 placements including the yard, light attachment, distance-dependent detail, spill from the front window and the preview camera. The exterior accessories that every Test Block house shares are added by the town.
- `engine/mesh/cottage.blood` calls the existing Blood kitchen, dining and piano builders, then adds details to the same meshes. It also builds the stair, runner, piano wreck and bench. The furniture IDs refer to the town catalog. Detail slots 0–4 are kitchen, piano, dining, stair and runner. Slots 5 and 6 supply full-size rigid bodies 14 and 15.
- `engine/mesh/cottage_floor.blood` emits boards and contact shading into a cached ground mesh. The bridge invalidates it on removal of a supporting fixture and on reset. An independent rug stays on the floor when the piano breaks.
- `engine/mesh/cottage_wall.blood` consumes the live cells and pieces, builds siding, openings, recesses, trim, curtains and wall decorations, then shades the layer including smoke stains. A missing cell has kind -1 and a released cell has kind -2. An open window keeps its frame and loses its pane.
- `engine/mesh/cottage_roof.blood` builds the overhead slabs, broken joists, gables, shingles and eaves. Always check the layer above the hit as well as the hole itself.
- `engine/mesh/cottage_break.blood` defines the impact thresholds, shot chips, glass, window frames, wall layers, floors, roof and furniture fragments. It returns rigid body dimensions, poses, impulses, spin, dust and sound parameters. `engine/block_timber.blood` defines timber layers and the three pavement strips. `engine/block_logic.blood` is the town's shared planner, support solver and collision fit.
- `src/block.h` and `src/block_cottage.h` bind the existing town, render buffers, lighting, Jolt bodies and sound to these functions. The host queues the new debris after the initial shock wave to avoid accelerating it twice. Existing shared systems such as hinged doors and the generic furniture catalog still serve all houses. Wood finish IDs 115–117 feed the GPU shader in `src/renderer.h`.
- `src/ride.h` and `src/game.h` handle the optional launch and keep it separate from saved play. The ordinary title screen and TEST BLOCK spawn are unchanged.

For a new household model, verify its catalog ID and near mesh, its position and support, its contact patch and its damage recipe together. Render both presets again and check for floating trim, a stale contact shadow, an invisible collision at the opening or a new light on an unsupported fixture.
