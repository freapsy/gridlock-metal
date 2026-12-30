// Tank, jet and kit of the soldiers. Drafted by DeepSeek V4.1 Flash, one function a piece: metres, +x ahead, ground at 0.
#pragma once
static void dsTankHull(MB &m, unsigned paint, unsigned dark) { NightMesh::put<grid_placed_dsTankHull>(m, 123u, paint, dark); }
static void dsTankTurret(MB &m, unsigned paint, unsigned dark) { NightMesh::put<grid_placed_dsTankTurret>(m, 123u, paint, dark); }
static void dsTankGun(MB &m, unsigned paint, unsigned dark) { NightMesh::put<grid_placed_dsTankGun>(m, 123u, paint, dark); }
static void dsJet(MB &m, unsigned paint, unsigned belly) { NightMesh::put<grid_placed_dsJet>(m, 123u, paint, belly); }
// In the infantry war the two armies wear engine/mesh/war_kit.blood in the colours of engine/quarry_kit.blood; the classic war and the police squad keep theirs.
static bool warDye(unsigned &cloth, unsigned &dark) {
  if (!pitInfantry()) return false;
  const auto q = bloodCall<grid_quarry_dye>(cloth);
  if (q.on) cloth = q.cloth, dark = q.dark;
  return q.on;
}
static void dsVest(MB &m, unsigned cloth, unsigned dark) {
  if (warDye(cloth, dark)) NightMesh::put<grid_war_vest>(m, 123u, cloth, dark);
  else NightMesh::put<grid_placed_dsVest>(m, 123u, cloth, dark);
}
static void dsHelmet(MB &m, unsigned cloth, unsigned dark) {
  if (warDye(cloth, dark)) NightMesh::put<grid_war_helmet>(m, 123u, cloth, dark);
  else NightMesh::put<grid_placed_dsHelmet>(m, 123u, cloth, dark);
}
static void dsPack(MB &m, unsigned cloth, unsigned dark) { warDye(cloth, dark), NightMesh::put<grid_placed_dsPack>(m, 123u, cloth, dark); }
