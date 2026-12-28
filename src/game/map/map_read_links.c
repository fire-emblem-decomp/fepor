#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/ident_base.h"
#include "game/map/map_grids.h"
#pragma force_active off
#pragma pool_strings on

// a tile and what is at its four sides (the STEP bits)
typedef struct MapLink { u8 X; u8 Y; u8 SIDES; } MapLink;
typedef struct MapLinkAt { s8 X; s8 Y; s8 SIDES; } MapLinkAt;
#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
#endif
void MapReadLinks_pad(void) {
  strcpy(0, "\202\310\202\265");
  strcpy(0, "\203v\203\214\203C\203\204\201[");
  strcpy(0, "\202b\202o");
  strcpy(0, "Terminate");
  strcpy(0, "Skip");
  strcpy(0, "Opened");
  strcpy(0, "Mine");
  strcpy(0, "Fragile");
  strcpy(0, "Unused");
  strcpy(0, "Torch");
  strcpy(0, "Shooter");
  strcpy(0, "Unused2");
  strcpy(0, "Pit");
  strcpy(0, "Rock");
  strcpy(0, "Tmp");
  strcpy(0, "DoorOpened");
  strcpy(0, "RoofOpened");
  strcpy(0, "TBoxOpened");
  strcpy(0, "VillageVisited");
  strcpy(0, "VillageDestroyed");
  strcpy(0, "FalledPit");
  strcpy(0, "FalledRock");
  strcpy(0, "Animated");
  strcpy(0, "Hide");
  strcpy(0, "-");
  strcpy(0, "C");
  strcpy(0, "B");
  strcpy(0, "A");
  strcpy(0, "E_BuildAnim");
  strcpy(0, "E_BuildRotation");
  strcpy(0, "E_BuildColor");
  strcpy(0, "E_BuildFlash");
  strcpy(0, "E_MapRoofProc");
  strcpy(0, "zmap/common.cmp");
  strcpy(0, "dispos.cmp");
  strcpy(0, "dispos_c.bin");
  strcpy(0, "dispos_n.bin");
  strcpy(0, "dispos_h.bin");
  strcpy(0, "dispos_m.bin");
  strcpy(0, "map.cmp");
  strcpy(0, "map.bin");
  strcpy(0, "mapcapacity");
  strcpy(0, "mapextra");
  strcpy(0, "mapbuilddesc");
  strcpy(0, ".g");
  strcpy(0, ".gs");
  strcpy(0, "texpack");
  strcpy(0, ".tpl");
  strcpy(0, ".ga");
  strcpy(0, "mapbuildinst");
  strcpy(0, "maplight");
  strcpy(0, "mapfog");
  strcpy(0, "mapgrid");
  strcpy(0, "bf.cmp");
  strcpy(0, "mapcapacityB");
  strcpy(0, "mapextraB");
  strcpy(0, "mapbuilddescB");
  strcpy(0, "mapbuildinstB");
  strcpy(0, "maplightB");
  strcpy(0, "mapfogB");
  strcpy(0, "zmap/common.tpl");
  strcpy(0, "\203\175\203b\203v\223\307\202\335\215\236\202\335\216\236\212\324:%dms\012");
  strcpy(0, "");
  strcpy(0, "%s");
  strcpy(0, "pan  = %3d");
  strcpy(0, "span = %3d");
  strcpy(0, "dist = %3d");
  strcpy(0, "uniquepanelRoof");
  strcpy(0, "panelindexRoof");
  strcpy(0, "uniquepanel");
  strcpy(0, "panelindex");
  strcpy(0, "uniquepanelBase");
  strcpy(0, "panelindexBase");
  strcpy(0, "\203O\203\212\203b\203h\203T\203C\203Y\202\315%d\012");
}
static inline void open_for_weapons(s16 COUNT, MapLinkAt *LINK) {
  int i;
  for (i = 0; i < COUNT; i++) {
    s8 X = LINK->X;
    s8 Y = LINK->Y;
    s8 FLAGS = LINK->SIDES;
    u32 VALUE;
    u16 *TILE;
    int INDEX = X + Y * 64;
    TILE = &lbl_802D49F8.SIDES[INDEX];
    VALUE = *TILE;
    VALUE &= ~0xF00;
    VALUE |= (u8)FLAGS << 8;
    *TILE = VALUE;
    LINK++;
  }
}
#pragma push
#pragma opt_unroll_instr_count 85
#pragma opt_dead_assignments off
// the sides of tiles the map file has by hand: "maplink" for walking, "maplinkAt" for weapons, and "maplinkAbs", whose
// other sides are closed to fliers as well
void MapReadLinks(void *MAP) {
  if (IdentFind("maplink") != 0U) {
    PORT_BE16(s16) *DATA = (PORT_BE16(s16) *)IdentFind2("maplink");
    s16 COUNT = PORT_RD16(s16, *DATA++);
    MapLink *LINK = (MapLink *)DATA;
    int i;
    for (i = 0; i < COUNT; i++) {
      lbl_802D49F8.SIDES[(s8)LINK->X + (s8)LINK->Y * 64] = LINK->SIDES;
      LINK++;
    }
  }
  if (IdentFind("maplinkAt") != 0U) {
    PORT_BE16(s16) *DATA = (PORT_BE16(s16) *)IdentFind2("maplinkAt");
    s16 COUNT = PORT_RD16(s16, *DATA++);
    open_for_weapons(COUNT, (MapLinkAt *)DATA);
  }
  if (IdentFind("maplinkAbs") != 0U) {
    PORT_BE16(s16) *DATA = (PORT_BE16(s16) *)IdentFind2("maplinkAbs");
    s16 COUNT = PORT_RD16(s16, *DATA++);
    MapLink *LINK = (MapLink *)DATA;
    int i;
    for (i = 0; i < COUNT; i++) {
      s16 X = (s8)LINK->X;
      u8 VALUE = LINK->SIDES;
      lbl_802D49F8.SIDES[X + (s8)LINK->Y * 64] = VALUE + ((~VALUE & 15) << 4);
      LINK++;
    }
  }
}
#pragma pop
