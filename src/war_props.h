// What stands about on the battlefield besides cover (Kit::warProp). Drafted by DeepSeek V4.1 Flash, one function a piece: metres, +x ahead, ground at 0.
#pragma once
static void dsFlak(MB &m) { NightMesh::put<grid_placed_dsFlak>(m, 123u); }
static void dsTowerBeam(MB &m, vec3 a, vec3 b, float w, float h) { NightMesh::put<grid_placed_dsTowerBeam>(m, 123u, a.x, a.y, a.z, b.x, b.y, b.z, w, h); }

static void dsTower(MB &m) { NightMesh::put<grid_placed_dsTower>(m, 123u); }
static void dsTent(MB &m) { NightMesh::put<grid_placed_dsTent>(m, 123u); }
static void dsHeli(MB &m) { NightMesh::put<grid_placed_dsHeli>(m, 123u); }
static void dsPlayground(MB &m) { NightMesh::put<grid_placed_dsPlayground>(m, 123u); }
static void dsRuin(MB &m) { NightMesh::put<grid_placed_dsRuin>(m, 123u); }
static void dsHowitzer(MB &m) { NightMesh::put<grid_placed_dsHowitzer>(m, 123u); }
static void dsBunker(MB &m) { NightMesh::put<grid_placed_dsBunker>(m, 123u); }
static void dsTankWreck(MB &m) { NightMesh::put<grid_placed_dsTankWreck>(m, 123u); }
#pragma once
static void dsHouse(MB &m) { NightMesh::put<grid_placed_dsHouse>(m, 123u); }
static void dsWire(MB &m) { NightMesh::put<grid_placed_dsWire>(m, 123u); }
static void dsAmmo(MB &m) { NightMesh::put<grid_placed_dsAmmo>(m, 123u); }
static void dsApc(MB &m) { NightMesh::put<grid_placed_dsApc>(m, 123u); }
static void dsRadio(MB &m) { NightMesh::put<grid_placed_dsRadio>(m, 123u); }
static void dsHospital(MB &m) { NightMesh::put<grid_placed_dsHospital>(m, 123u); }
static void dsBridge(MB &m) { NightMesh::put<grid_placed_dsBridge>(m, 123u); }
static void dsBurntPine(MB &m, int seed) { NightMesh::put<grid_placed_dsBurntPine>(m, uint32_t(seed)); }

static void dsJunkRoom(MB &m, int seed) { NightMesh::put<grid_placed_dsJunkRoom>(m, uint32_t(seed)); }

static void dsBurntTank(MB &m, int seed) { NightMesh::put<grid_placed_dsBurntTank>(m, uint32_t(seed)); }

static void dsBrokenSlab(MB &m, int seed) { NightMesh::put<grid_placed_dsBrokenSlab>(m, uint32_t(seed)); }

static void dsBrokenWall(MB &m, int seed) { NightMesh::put<grid_placed_dsBrokenWall>(m, uint32_t(seed)); }

static void dsBurntVan(MB &m, int seed) { NightMesh::put<grid_placed_dsBurntVan>(m, uint32_t(seed)); }

static void dsFieldRadio(MB &m, int seed) { NightMesh::put<grid_placed_dsFieldRadio>(m, uint32_t(seed)); }

static void dsJerrycan(MB &m, int seed) { NightMesh::put<grid_placed_dsJerrycan>(m, uint32_t(seed)); }

static void dsDuffel(MB &m, int seed) { NightMesh::put<grid_placed_dsDuffel>(m, uint32_t(seed)); }

static void dsBrokenColumn(MB &m, int seed) { NightMesh::put<grid_placed_dsBrokenColumn>(m, uint32_t(seed)); }

static void dsPillar(MB &m) { NightMesh::put<grid_placed_dsPillar>(m, 123u); }
static void dsVan(MB &m) { NightMesh::put<grid_placed_dsVan>(m, 123u); }
static void dsPost(MB &m) { NightMesh::put<grid_placed_dsPost>(m, 123u); }
// Drafted by Gemini 4 Helium High.
static void dsSlabBroken(MB &m, unsigned seed) { NightMesh::put<grid_placed_dsSlabBroken>(m, uint32_t(seed)); }
static void dsChimneyFallen(MB &m, unsigned seed) { NightMesh::put<grid_placed_dsChimneyFallen>(m, uint32_t(seed)); }
static void dsCouchBurst(MB &m, unsigned seed) { NightMesh::put<grid_placed_dsCouchBurst>(m, uint32_t(seed)); }
static void dsFridgeWreck(MB &m, unsigned seed) { NightMesh::put<grid_placed_dsFridgeWreck>(m, uint32_t(seed)); }
static void dsBathWreck(MB &m, unsigned seed) { NightMesh::put<grid_placed_dsBathWreck>(m, uint32_t(seed)); }
static void dsStairsBroken(MB &m, unsigned seed) { NightMesh::put<grid_placed_dsStairsBroken>(m, uint32_t(seed)); }
static void dsPipesTorn(MB &m, unsigned seed) { NightMesh::put<grid_placed_dsPipesTorn>(m, uint32_t(seed)); }
static void dsSandbagNest(MB &m, int seed) { NightMesh::put<grid_placed_dsSandbagNest>(m, uint32_t(seed)); }
static void dsSlab(MB &m) { NightMesh::put<grid_placed_dsSlab>(m, 123u); }
static void dsWallRest(MB &m) { NightMesh::put<grid_placed_dsWallRest>(m, 123u); }
static void dsHulk(MB &m) { NightMesh::put<grid_placed_dsHulk>(m, 123u); }
static void dsPine(MB &m) { NightMesh::put<grid_placed_dsPine>(m, 123u); }
static void dsJunk(MB &m) { NightMesh::put<grid_placed_dsJunk>(m, 123u); }
static void dsDeck(MB &m) { NightMesh::put<grid_placed_dsDeck>(m, 123u); }
static void dsStackDown(MB &m) { NightMesh::put<grid_placed_dsStackDown>(m, 123u); }
static void dsCouch(MB &m) { NightMesh::put<grid_placed_dsCouch>(m, 123u); }
static void dsIcebox(MB &m) { NightMesh::put<grid_placed_dsIcebox>(m, 123u); }
static void dsTubLeft(MB &m) { NightMesh::put<grid_placed_dsTubLeft>(m, 123u); }
static void dsRockShelf(MB &m, int seed) { NightMesh::put<grid_placed_dsRockShelf>(m, uint32_t(seed)); }

static void dsDryGrass(MB &m, int seed) { NightMesh::put<grid_placed_dsDryGrass>(m, uint32_t(seed)); }

static void dsTrackLinks(MB &m) { NightMesh::put<grid_placed_dsTrackLinks>(m, 123u); }

static void dsHeavyGun(MB &m) { NightMesh::put<grid_placed_dsHeavyGun>(m, 123u); }

static void dsWireCoil(MB &m) { NightMesh::put<grid_placed_dsWireCoil>(m, 123u); }

static void dsShellCases(MB &m, int seed) { NightMesh::put<grid_placed_dsShellCases>(m, uint32_t(seed)); }

static void dsBoulders(MB &m, int seed) { NightMesh::put<grid_placed_dsBoulders>(m, uint32_t(seed)); }

static void dsFuelDrums(MB &m, int seed) { NightMesh::put<grid_placed_dsFuelDrums>(m, uint32_t(seed)); }

static void dsRadioPost(MB &m) { NightMesh::put<grid_placed_dsRadioPost>(m, 123u); }

static void dsAmmoPallet(MB &m) { NightMesh::put<grid_placed_dsAmmoPallet>(m, 123u); }

static void dsFieldTent(MB &m) { NightMesh::put<grid_placed_dsFieldTent>(m, 123u); }

static void dsStairLeft(MB &m) { NightMesh::put<grid_placed_dsStairLeft>(m, 123u); }
static void dsPipes(MB &m) { NightMesh::put<grid_placed_dsPipes>(m, 123u); }
static void dsNest(MB &m) { NightMesh::put<grid_placed_dsNest>(m, 123u); }
static void dsRocksA(MB &m) { NightMesh::put<grid_placed_dsRocksA>(m, 123u); }
static void dsRocksB(MB &m) { NightMesh::put<grid_placed_dsRocksB>(m, 123u); }
static void dsGrassA(MB &m) { NightMesh::put<grid_placed_dsGrassA>(m, 123u); }
static void dsGrassB(MB &m) { NightMesh::put<grid_placed_dsGrassB>(m, 123u); }
static void dsShells(MB &m) { NightMesh::put<grid_placed_dsShells>(m, 123u); }
static void dsBouldersA(MB &m) { NightMesh::put<grid_placed_dsBouldersA>(m, 123u); }
static void dsBouldersB(MB &m) { NightMesh::put<grid_placed_dsBouldersB>(m, 123u); }
static void dsDrums(MB &m) { NightMesh::put<grid_placed_dsDrums>(m, 123u); }
static void (*const warMake[])(MB &) = {dsFlak, dsTower, dsTent, dsHeli, dsPlayground, dsRuin, dsHowitzer, dsBunker, dsTankWreck, dsHouse, dsWire, dsAmmo, dsApc, dsRadio, dsHospital, dsBridge, dsPine, dsJunk, dsHulk, dsSlab, dsWallRest, dsVan, dsPost, dsPillar, dsDeck, dsStackDown, dsCouch, dsIcebox, dsTubLeft, dsStairLeft, dsPipes, dsNest, dsRocksA, dsRocksB, dsGrassA, dsGrassB, dsTrackLinks,
                                           dsHeavyGun, dsWireCoil, dsShells, dsBouldersA, dsBouldersB,
                                           dsDrums, dsRadioPost, dsAmmoPallet, dsFieldTent};
