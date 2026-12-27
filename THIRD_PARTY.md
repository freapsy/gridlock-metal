# Third-party code

Parts of this game are C++/Metal ports of the following MIT-licensed projects.

## Komorebi

https://github.com/Leonxlnx/komorebi (a73d746). Used for: tyres, spray, leaves, exhaust flames, water and paint details.

```
MIT License

Copyright (c) 2026 Leonxlnx

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## Handcraft

Kevin Ngo's Handcraft (af2c578, MIT). Used for: the order and timing in which fingers let go and close, the flat travelling hand (`Viewmodel::fingers` in `src/viewmodel.h`). No assets.

```
MIT License

Copyright (c) 2026 Kevin Ngo

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.
```

## Mesh2Motion

https://github.com/Mesh2Motion/mesh2motion-app, animations CC0 1.0. Used for: the walk with a shot leg (`src/clip_data.h`, written by `tools/clips.py`).

## Boris Bikes

https://github.com/terminum-labs/boris-bikes (bf5a131), MIT License, Copyright (c) 2026 Boris Bikes contributors; same terms as printed under Stride. Used for: choosing the recording that fits how somebody lies (`Ragdoll::pickTape` in `src/vehicles.h`, after `src/ragdoll/getup.js`). The nine recordings of people getting up (`src/getups.h`, written by `tools/getups.py`) come from mocap.cs.cmu.edu: free to use, also in products that are sold; the data itself may not be resold.

## code2video-rally (nanolize)

https://github.com/NVlabs/nanolize, branch code2video-rally (ca020d3), Apache License 2.0, Copyright (c) 2026 NVIDIA CORPORATION & AFFILIATES. Used for: how a sheet of water lands on a windscreen, breaks into lobes and ropes and thins (`P_PANE` in `src/renderer.h`, rewritten from `_Skin.throw` in `water/wet.py`). No assets taken. Licence text: https://www.apache.org/licenses/LICENSE-2.0

## Stride

https://git.patch.gg/jakey/stride.git (26beb5d). Used for: the recorded walk, run and sprint cycles, the recorded vault, climb, crouch and landing (`src/take_data.h`), the crouched walk, the gait tables (`src/gait_data.h`, solved in Motion Lab, MIT, Copyright (c) 2026 blendi), walking styles, leaning into curves, foot look-ahead, feet that stay put and step round when turning on the spot.

```
MIT License

Copyright (c) 2026 jakey
Copyright (c) 2026 blendi (Motion Lab)

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## RallyBench

https://github.com/matthewthedude/rallybench (331b87d), code only. Used for: rain on windscreens, cabin light, halation, aquaplaning, windscreens that star where they are struck and give way after several blows, notches that posts and corners leave in the bodywork.

```
MIT License

Copyright (c) 2026 @matthewabides (https://x.com/matthewabides)

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## Vibe

https://github.com/holoduke/Vibe (39a4023b0c95). Used for: what the trunk and arms do between a hit and the fall (`FALLS` in `src/vehicles.h`), how a bumper staggers the legs (`Ragdoll::swept`), shading of hair: locks, the inside of the hair, coverage at a distance (`src/renderer.h`).

```
MIT License

Copyright (c) 2026 holoduke

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## Claude-of-Duty

https://github.com/mshumer/Claude-of-Duty (d9b237b75c93). Used for: one opponent at a time goes round the player while another keeps firing (`Police::flanker`), breath and side lean of the first-person camera (`src/camera.h`).

```
MIT License

Copyright (c) 2026 mshumer

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## Jolt Physics 5.7.0

https://github.com/jrouwe/JoltPhysics, MIT, Copyright 2021 Jorrit Rouwe. Unchanged source in `third_party/jolt` (licence text there); used by `src/rubble.cpp` for loose pieces of houses.

## Poly Haven (CC0)

Photographed surfaces behind `assets/fine_*` (see `tools/surfaces.py`), among them `gravelly_sand`, `dry_ground_rocks` and `sandstone_cracks` for sand, dry earth and rock. https://polyhaven.com, CC0 1.0, no attribution required.

## vinish.dev (CC BY 4.0)

"Executive Sedan", "Muscle Coupe" and "Boxy Off-Roader" by vinish.dev, https://vinish.dev/free-3d-models/, CC BY 4.0 (https://creativecommons.org/licenses/by/4.0/). Changed: cut into doors, lids and bumpers, simplified, given the game's own materials, engine and lamps (`tools/carpack.cpp` writes `assets/senator.bin`, `bandit.bin` and `tamarack.bin`). In the game they are the Senator, the Bandit 427 and the Tamarack XL. The Bandit also has custom wheels, optics, badges, aerodynamic trim and finishes applied at load time (`src/bandit.h`).

## Google Filament (Apache-2.0)

https://github.com/google/filament, Copyright The Android Open Source Project. The energy balance for rough metal and the cloth sheen in `src/renderer.h` follow its published formulas.

## Fish Audio

The cries of the wounded in `assets/voices.bin` were generated with a Fish Audio speech model (random voices, nobody's real voice was copied). Built with Fish Audio. Fish Audio Community License; check its terms before any commercial use.

## Character geometry and motion

The character work uses [Blender Studio Human Base Meshes](https://studio.blender.org/characters/human-base-meshes/) and MPFB base data (CC0). The finger motion in `engine/hand_motion.blood` uses samples from Handcraft. The MIT notice for Handcraft is included above.
