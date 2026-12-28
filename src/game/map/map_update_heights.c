#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/ident_base.h"
#include "game/proto/units_place_models.h"
#include "game/map/map_record_names.h"
#include "game/map/map_grids.h"
#pragma force_active off
#pragma pool_strings on
// a map.bin panel: four corner heights and the terrain name, big-endian on the host as the whole module is
typedef struct {
  PORT_BE16(s16) HEIGHTS[4];
  PORT_BP32(u8) TERRAIN;
} Tile;
PORT_DISC_CHECK(sizeof(Tile) == 0xC)

#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
#endif
void MapUpdateHeights_pad(void) {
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
  strcpy(0, "\203}\203b\203v\223\307\202\335\215\236\202\335\216\236\212\324:%dms\012");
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
  strcpy(0, "maplink");
  strcpy(0, "maplinkAt");
  strcpy(0, "maplinkAbs");
  strcpy(0, "kbsand");
  strcpy(0, "GUtil.h");
  strcpy(0, "GPoseGetMtx():\210\331\217\355\202\310\203^\203C\203v\202\305\202\267");
}

static inline void set_unit_height(Map802D49F8 *MAP, s32 INDEX, s32 VALUE) { MAP->TAIL.UNIT_HEIGHT[INDEX] = VALUE; }
static inline void set_cursor_height(Map802D49F8 *MAP, s32 INDEX, s32 VALUE) { MAP->TAIL.CURSOR_HEIGHT[INDEX] = VALUE; }

// the ground of a tile: units stand on PANEL, the cursor lies on BASE
static inline void set_ground(Map802D49F8 *HEIGHTS, Map802D49F8 *ROW, s8 X, s32 ROW_OFFSET, Tile *PANEL, Tile *BASE) {
  s32 FIRST;
  s32 NEXT;
  s32 k;
  PORT_BE16(s16) *SOURCE_A;
  PORT_BE16(s16) *SOURCE_B;
  u8 TERRAIN;

  TERRAIN = TerrainFindByName(PORT_BPTR(u8, PANEL->TERRAIN));
  ROW->terrain[X] = TERRAIN;
  FIRST = (X + ROW_OFFSET) * 4;
  SOURCE_A = PANEL->HEIGHTS;
  SOURCE_B = BASE->HEIGHTS;
  for (k = 0; k < 4; k++) {
    NEXT = FIRST + k;
    set_unit_height(HEIGHTS, NEXT, PORT_RD16(s16, *SOURCE_A++));
    set_cursor_height(HEIGHTS, NEXT, PORT_RD16(s16, *SOURCE_B++));
  }
}

// a roof for both
static inline void set_roof(Map802D49F8 *HEIGHTS, Map802D49F8 *ROW, s8 X, s8 Y, Tile *PANEL) {
  u8 TERRAIN;
  s32 FIRST;
  s32 k;
  PORT_BE16(s16) *SOURCE_A;
  s16 VALUE;
  s32 NEXT;

  TERRAIN = TerrainFindByName(PORT_BPTR(u8, PANEL->TERRAIN));
  ROW->terrain[X] = TERRAIN;
  FIRST = (X + Y * 64) * 4;
  SOURCE_A = PANEL->HEIGHTS;
  for (k = 0; k < 4; k++) {
    NEXT = FIRST + k;
    VALUE = PORT_RD16(s16, *SOURCE_A++);
    set_unit_height(HEIGHTS, NEXT, VALUE);
    set_cursor_height(HEIGHTS, NEXT, VALUE);
  }
}

// a roof that only units stand on
static inline void set_roof_for_units(Map802D49F8 *HEIGHTS, Map802D49F8 *ROW, s8 X, s8 Y, Tile *PANEL) {
  s16 *TO;
  s16 VALUE;
  s32 FIRST;
  s32 i;
  u8 TERRAIN;

  TERRAIN = TerrainFindByName(PORT_BPTR(u8, PANEL->TERRAIN));
  ROW->terrain[X] = TERRAIN;
  FIRST = (X + Y * 64) * 4;
  for (i = 0; i < 4; i++) {
    TO = &HEIGHTS->TAIL.UNIT_HEIGHT[FIRST + i];
    VALUE = PORT_RD16(s16, PANEL->HEIGHTS[i]);
    *TO = VALUE;
  }
}

static inline u8 can_open(u32 KIND) {
  if (KIND & BUILDING_GROUND) {
    return 0;
  }
  if (KIND & BUILDING_ROOF) {
    return 1;
  }
  if (KIND & BUILDING_DOOR) {
    return 1;
  }
  return 0;
}

static inline u8 is_closed(Ent8037554C *BUILDING) {
  return (BUILDING->FLAGS & (BUILDING_IS_HIDDEN | BUILDING_IS_OPEN)) == 0;
}

#pragma push
#pragma opt_unroll_instr_count 56
#pragma use_lmw_stmw on
#pragma opt_dead_assignments off
#pragma opt_lifetimes off
// works out the height and the terrain of every tile: the ground, and over it the roofs that are closed. with PLACE_UNITS
// the units go to their new heights and the grid is made again
void MapUpdateHeights(Obj8037554C *MAP, u8 PLACE_UNITS) {
  u8 CLOSED;
  s32 ROW_OFFSET;
  Tile *CURRENT_BASE;
  Tile *CURRENT_TILE;
  s32 BASE_X;
  s32 BASE_Y;
  PORT_BE16(u16) *NEXT_BASE;
  s32 X;
  PORT_BE16(u16) *NEXT_ROOF_A;
  Tile *PANELS;
  Tile *BASE_PANELS;
  PORT_BE16(u16) *NEXT_PANEL;
  Tile *CURRENT_ROOF_S;
  PORT_BE16(u16) *NEXT_ROOF_S;
  s32 X_A;
  Ent8037554C *BUILDING;
  Map802D49F8 *HEIGHTS;
  s32 Y;
  Map802D49F8 *TERRAIN_ROW_P_S;
  s32 Y_A;
  s32 i;
  Tile *ROOF_PANELS;
  s32 X0;
  Map802D49F8 *TERRAIN_ROW_PUT2;
  u32 KIND;
  PORT_BE16(u16) *ROOF_INDEX;
  Tile *CURRENT_ROOF_A;
  s32 X1;
  s32 Y1;
  Map802D49F8 *TERRAIN_ROW_P_A;
  s32 Y0;

  PANELS = (Tile *)IdentFind2("uniquepanel");
  NEXT_PANEL = (PORT_BE16(u16) *)IdentFind2("panelindex");
  BASE_PANELS = PANELS;
  NEXT_BASE = NEXT_PANEL;
  // without panels of its own the cursor lies on the same ground
  if (IdentFind("uniquepanelBase") != 0U) {
    BASE_PANELS = (Tile *)IdentFind2("uniquepanelBase");
    NEXT_BASE = (PORT_BE16(u16) *)IdentFind2("panelindexBase");
  }
  HEIGHTS = &lbl_802D49F8;
  for (BASE_Y = 0; BASE_Y < MAP->H; BASE_Y++) {
    ROW_OFFSET = (s8)BASE_Y * 64;
    TERRAIN_ROW_PUT2 = (Map802D49F8 *)((u8 *)HEIGHTS + ROW_OFFSET);
    for (BASE_X = 0; BASE_X < MAP->W; BASE_X++) {
      CURRENT_TILE = &PANELS[PORT_RD16(u16, *NEXT_PANEL++)];
      CURRENT_BASE = &BASE_PANELS[PORT_RD16(u16, *NEXT_BASE++)];
      set_ground(HEIGHTS, TERRAIN_ROW_PUT2, BASE_X, ROW_OFFSET, CURRENT_TILE, CURRENT_BASE);
    }
  }

  if (MAP->FLAGS & MAP_HAS_ROOFS) {
    BUILDING = MAP->BUILDINGS;
    for (i = 0; i < MAP->COUNT; i++, BUILDING++) {
      KIND = BUILDING->INFO->FLAGS;
      if (can_open(KIND)) {
        CLOSED = is_closed(BUILDING);
        if (CLOSED) {
          X0 = BUILDING->X0;
          Y0 = BUILDING->Y0;
          X1 = BUILDING->X1;
          Y1 = BUILDING->Y1;
          if (X0 < 0) {
            X0 = 0;
          }
          if (Y0 < 0) {
            Y0 = 0;
          }
          if (X1 >= MAP->W - 1) {
            X1 = MAP->W - 1;
          }
          if (Y1 >= MAP->H - 1) {
            Y1 = MAP->H - 1;
          }
          if (KIND & BUILDING_ROOF_HOLDS_CURSOR) {
            if (IdentFind("uniquepanelRoof") != 0U) {
              ROOF_PANELS = (Tile *)IdentFind2("uniquepanelRoof");
              ROOF_INDEX = (PORT_BE16(u16) *)IdentFind2("panelindexRoof");
              for (Y = Y0; Y <= Y1; Y++) {
                NEXT_ROOF_S = &ROOF_INDEX[X0 + Y * MAP->W];
                TERRAIN_ROW_P_S = (Map802D49F8 *)((u8 *)&lbl_802D49F8 + (s8)Y * MAP802D49F8_STRIDE);
                for (X = X0; X <= X1; X++) {
                  CURRENT_ROOF_S = &ROOF_PANELS[PORT_RD16(u16, *NEXT_ROOF_S++)];
                  set_roof(&lbl_802D49F8, TERRAIN_ROW_P_S, X, Y, CURRENT_ROOF_S);
                }
              }
            }
          } else if (IdentFind("uniquepanelRoof") != 0U) {
            ROOF_PANELS = (Tile *)IdentFind2("uniquepanelRoof");
            ROOF_INDEX = (PORT_BE16(u16) *)IdentFind2("panelindexRoof");
            for (Y_A = Y0; Y_A <= Y1; Y_A++) {
              NEXT_ROOF_A = &ROOF_INDEX[X0 + Y_A * MAP->W];
              TERRAIN_ROW_P_A = (Map802D49F8 *)((u8 *)&lbl_802D49F8 + (s8)Y_A * MAP802D49F8_STRIDE);
              for (X_A = X0; X_A <= X1; X_A++) {
                CURRENT_ROOF_A = &ROOF_PANELS[PORT_RD16(u16, *NEXT_ROOF_A++)];
                set_roof_for_units(&lbl_802D49F8, TERRAIN_ROW_P_A, X_A, Y_A, CURRENT_ROOF_A);
              }
            }
          }
        }
      }
    }
  }
  MapInitSides(&lbl_802D49F8);
  MapReadLinks(MAP);
  MapCloseBorder(&lbl_802D49F8);
  if (PLACE_UNITS) {
    UnitsPlaceModels();
    MAP->FLAGS |= MAP_GRID_CHANGED;
  }
}
#pragma pop
