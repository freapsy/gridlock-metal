// What is inside a car. Drafted by DeepSeek V4.1 Flash: metres, +x ahead, origin in the middle.
#pragma once
static void dsEngine(MB &m) { NightMesh::put<grid_placed_dsEngine>(m, 123u); }
static void dsGearbox(MB &m) { NightMesh::put<grid_placed_dsGearbox>(m, 123u); }
static void dsAxle(MB &m) { NightMesh::put<grid_placed_dsAxle>(m, 123u); }
static void dsExhaust(MB &m) { NightMesh::put<grid_placed_dsExhaust>(m, 123u); }
static void dsCarSeat(MB &m, unsigned cloth) { NightMesh::put<grid_placed_dsCarSeat>(m, 123u, cloth); }
static void dsRadiator2(MB &m) { NightMesh::put<grid_placed_dsRadiator2>(m, 123u); }
static void dsBattery(MB &m) { NightMesh::put<grid_placed_dsBattery>(m, 123u); }
static void dsFuelTank(MB &m) { NightMesh::put<grid_placed_dsFuelTank>(m, 123u); }
static void dsSteeringWheel(MB &m) { NightMesh::put<grid_placed_dsSteeringWheel>(m, 123u); }
static void dsDashPanel(MB &m) { NightMesh::put<grid_placed_dsDashPanel>(m, 123u); }
static void dsBikeEngine(MB &m) { NightMesh::put<grid_placed_dsBikeEngine>(m, 123u); }
static void dsBikeWheel(MB &m) { NightMesh::put<grid_placed_dsBikeWheel>(m, 123u); }
static void dsBikeTank(MB &m, unsigned farbe) { NightMesh::put<grid_placed_dsBikeTank>(m, 123u, farbe); }
static void dsTruckAxle(MB &m) { NightMesh::put<grid_placed_dsTruckAxle>(m, 123u); }
static void dsCargo(MB &m, int seed) { NightMesh::put<grid_placed_dsCargo>(m, uint32_t(seed)); }
static void dsBikeFork(MB &m) { NightMesh::put<grid_placed_dsBikeFork>(m, 123u); }

static void dsStrut(MB &m) { NightMesh::put<grid_placed_dsStrut>(m, 123u); }

static void dsBrickClump(MB &m, int seed) { NightMesh::put<grid_placed_dsBrickClump>(m, uint32_t(seed)); }

static void dsBurstTyre(MB &m, int seed) { NightMesh::put<grid_placed_dsBurstTyre>(m, uint32_t(seed)); }

static void dsDriveShaft(MB &m) { NightMesh::put<grid_placed_dsDriveShaft>(m, 123u); }

static void dsInlineFour(MB &m) { NightMesh::put<grid_placed_dsInlineFour>(m, 123u); }

static void dsRadiatorSmashed(MB &m) { NightMesh::put<grid_placed_dsRadiatorSmashed>(m, 123u); }

static void dsCrashBeam(MB &m) { NightMesh::put<grid_placed_dsCrashBeam>(m, 123u); }

static void dsHeadlampBroken(MB &m) { NightMesh::put<grid_placed_dsHeadlampBroken>(m, 123u); }

static void dsAirIntake(MB &m) { NightMesh::put<grid_placed_dsAirIntake>(m, 123u); }
