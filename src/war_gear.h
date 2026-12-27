// Tank, jet and kit of the soldiers. Drafted by DeepSeek V4.1 Flash, one function a piece: metres, +x ahead, ground at 0.
#pragma once
static void dsTankHull(MB &m, unsigned paint, unsigned dark) { NightMesh::put<grid_placed_dsTankHull>(m, 123u, paint, dark); }
static void dsTankTurret(MB &m, unsigned paint, unsigned dark) { NightMesh::put<grid_placed_dsTankTurret>(m, 123u, paint, dark); }
static void dsTankGun(MB &m, unsigned paint, unsigned dark) { NightMesh::put<grid_placed_dsTankGun>(m, 123u, paint, dark); }
static void dsJet(MB &m, unsigned paint, unsigned belly) { NightMesh::put<grid_placed_dsJet>(m, 123u, paint, belly); }
static void dsVest(MB &m, unsigned cloth, unsigned dark) { NightMesh::put<grid_placed_dsVest>(m, 123u, cloth, dark); }
static void dsHelmet(MB &m, unsigned cloth, unsigned dark) { NightMesh::put<grid_placed_dsHelmet>(m, 123u, cloth, dark); }
static void dsPack(MB &m, unsigned cloth, unsigned dark) { NightMesh::put<grid_placed_dsPack>(m, 123u, cloth, dark); }
