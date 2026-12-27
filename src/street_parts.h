// Street furniture seen from close by. Drafted by DeepSeek V4.1 Flash, one function a piece: metres, +x ahead, ground at 0.
#pragma once
static void dsMailbox(MB &m) { NightMesh::put<grid_placed_dsMailbox>(m, 123u); }
static void dsPayphone(MB &m) { NightMesh::put<grid_placed_dsPayphone>(m, 123u); }
static void dsDumpster(MB &m, unsigned paint) { NightMesh::put<grid_placed_dsDumpster>(m, 123u, paint); }
static void dsMeter(MB &m) { NightMesh::put<grid_placed_dsMeter>(m, 123u); }
static void dsNewsstand(MB &m) { NightMesh::put<grid_placed_dsNewsstand>(m, 123u); }
static void dsWaterTower(MB &m) { NightMesh::put<grid_placed_dsWaterTower>(m, 123u); }
// Drafted by Gemini 4 Helium High and DeepSeek.
static void dsTreeStumpG(MB &m, unsigned seed) { NightMesh::put<grid_placed_dsTreeStumpG>(m, uint32_t(seed)); }
static void dsParkBenchOld(MB &m, unsigned seed) { NightMesh::put<grid_placed_dsParkBenchOld>(m, uint32_t(seed)); }
static void dsFenceBroken(MB &m, unsigned seed) { NightMesh::put<grid_placed_dsFenceBroken>(m, uint32_t(seed)); }
static void dsRoadBlock(MB &m, unsigned seed) { NightMesh::put<grid_placed_dsRoadBlock>(m, uint32_t(seed)); }
static void dsFirewood(MB &m, unsigned seed) { NightMesh::put<grid_placed_dsFirewood>(m, uint32_t(seed)); }
