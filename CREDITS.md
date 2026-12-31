# Credits and Permissions

## Original Game

[Bijan Bowen (OminousIndustries)](https://github.com/OminousIndustries/gridlock-02/tree/145bb977d870b7325086eb7461b2d4174f3e7e5c) created **GRIDLOCK '02**. **GRIDLOCK Metal** builds directly on that codebase with an Apple Silicon Metal + MetalFX platform layer, first-person & cockpit camera systems, combat/weapon/injury expansions, vehicle handling updates, Xbox Wireless Controller support, walkable interiors, and automated regression tests.

## Community Work Adapted Here

| Contributor | Upstream Contribution | Integration |
|---|---|---|
| donpimponnousacondom-afk | [PR #4](https://github.com/OminousIndustries/gridlock-02/pull/4) (4bea416) | Civic, S2000, NSX, Preludes, local car reflections, and Car Photo Mode |
| donpimponnousacondom-afk | [PR #5](https://github.com/OminousIndustries/gridlock-02/pull/5) (3ef1a17) | Facial expressions, building breach geometry, and facade damage |
| donpimponnousacondom-afk | [PR #7](https://github.com/OminousIndustries/gridlock-02/pull/7) (bcee06b) | IFONE OS, apps, audio, gallery, and camera |
| NanoBotAgent | [PR #11](https://github.com/OminousIndustries/gridlock-02/pull/11) (6f9a4a8) & [PR #13](https://github.com/OminousIndustries/gridlock-02/pull/13) (b95b0cc) | Seasons, gear shop, interiors, daily challenges, and courier job |

The upstream authors retain full credit for their contributions.

## Third-Party Code and Motion Data

Parts adapted from MIT-licensed projects (Komorebi, Handcraft, Stride, Motion Lab, RallyBench, Vibe, Claude-of-Duty) are listed with their full license texts in [THIRD_PARTY.md](THIRD_PARTY.md).

## CC0 Assets

- Character meshes and textures were processed from [MakeHuman](https://www.makehumancommunity.org/) and the MakeHuman system assets (CC0) using `tools/people.py`.
- Models, HDRIs, and PBR textures from [Poly Haven](https://polyhaven.com/license) (CC0) include `service_pistol`, `baseball_bat`, `asphalt_floor`, `granular_concrete`, `red_brick_03`, `brick_wall_001`, `street_lamp_01`, `sofa_02`, `dining_chair_02`, `WoodenTable_01`, and sky/environment panoramas (see `tools/guns.py`, `tools/surfaces.py`, `tools/panorama.py`).
- Binary files under `assets/` contain compressed geometry and texture data only (no executable code). Vehicle names identify represented silhouettes; no manufacturer affiliation is implied.

## CC BY 4.0 Assets

- The Senator, Bandit 427 and Tamarack XL are cut and converted from "Executive Sedan", "Muscle Coupe" and "Boxy Off-Roader" by [vinish.dev](https://vinish.dev/free-3d-models/), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Details in [THIRD_PARTY.md](THIRD_PARTY.md).

## Voices

- The cries of the wounded in `assets/voices.bin` were generated with a Fish Audio speech model from random voices; no real person's voice was copied. **Built with Fish Audio.** This is a free, non-commercial release; check the Fish Audio licence before any commercial use.

## Licensing Scope

Bijan Bowen's [GRIDLOCK '02](https://github.com/OminousIndustries/gridlock-02) is now under The Unlicense. In [Issue #10](https://github.com/OminousIndustries/gridlock-02/issues/10#issuecomment-7990972741), Bowen wrote “Do whatever you please with this repo haha”. The [base revision used here, `145bb97`](https://github.com/OminousIndustries/gridlock-02/tree/145bb977d870b7325086eb7461b2d4174f3e7e5c), had no license file. This repository attributes all upstream contributors and does not assign a blanket license to the entire game.

The independent Apple Silicon platform files `src/gfx.h`, `src/gfx_metal.mm`, `src/pad.h`, and `src/pad.mm` are offered under the [MIT License](LICENSES/Apple-platform-MIT.txt). That grant covers only those four files.

## Blood port

The game links code built with [Blood](https://github.com/anomalyco/blood) 0.0.23 from Anomaly. See the [Blood license](LICENSES/Blood/LICENSE), [third-party notices](LICENSES/Blood/THIRD-PARTY-NOTICES.md) and [Unicode license](LICENSES/Blood/UNICODE-LICENSE.txt). Existing attributions for code adapted to Blood continue to apply.
