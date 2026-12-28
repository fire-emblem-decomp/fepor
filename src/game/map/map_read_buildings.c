#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/map/map_pool.h"
#include "game/proto/ident_base.h"
#include "game/proto/GMaterial.h"
#include "game/proto/arena.h"
#include "game/map/current_map.h"
#include "game/model/anim_file.h"
#ifndef __MWERKS__
#include "game/model/node.h"
#endif
#pragma force_active off
#pragma use_lmw_stmw on
#pragma pool_strings on
#pragma readonly_strings on

void ActorInit(void *p);
void ActorPrepare(void *arg0);

void *ActorGetModel(void *arg0);
void ActorSetFrame(void *arg0, f32 farg0);
u8 *ActorGetAnimation(void *arg0);
void MapSortBuildings(void *arg0);

#ifndef __MWERKS__
#include "game/port_dc1.h"
#endif
#include "game/map/building_helpers.h"

static inline f32 frame_of(s32 INDEX, s32 FRAMES, s32 LAST) {
  s32 COUNT = LAST + 1;
  return INDEX * FRAMES / COUNT;
}

#pragma inline_depth(10)
#pragma always_inline on
#pragma opt_common_subs off
static inline void load_buildings(Obj8037554C *MAP, char *NAME, s32 *SAME, s32 *INDEX_OF_SAME) {
  s32 j;
  register Ent8037554C *CURRENT;
  register Ent8037554C *BUILDINGS;
  s32 COUNT;
  register Ent8037554C *OTHER;
  register s32 INNER_OFFSET;
  u32 KIND;
  u8 *DATA;
  u8 TURN;
  Ent8037554C *BUILDING;
  u8 KIND_INDEX;
  s32 i;
  register s32 OUTER_OFFSET;
  register s32 k;
  s32 OFFSET;
  GNode *NODE;

  DATA = IdentFind2(NAME);
  MAP->BUILDINGS = ArenaAllocPlain(MAP->COUNT * sizeof(Ent8037554C));
  BUILDING = MAP->BUILDINGS;
  for (i = 0; i < MAP->COUNT; i++, BUILDING++) {
    NODE = &BUILDING->MODEL;
    ActorInit(NODE);
    BUILDING->X = *DATA++;
    BUILDING->Z = *DATA++;
    TURN = *DATA++;
    KIND_INDEX = *DATA++;
    BUILDING->X0 = *DATA++;
    BUILDING->Y0 = *DATA++;
    BUILDING->X1 = *DATA++;
    BUILDING->Y1 = *DATA++;
    BUILDING->HEIGHT = DataReadFloat(&DATA);
    OFFSET = KIND_INDEX * sizeof(Info8037554C);
    BUILDING->INFO = (Info8037554C *)((u8 *)MAP->KINDS + OFFSET);
    // a byte for the whole turn
    BUILDING->ANGLE = 0x168 - ((TURN * 0x168) >> 8);
    BUILDING->FLAGS = 0;
    set_building_matrix(MAP, BUILDING, 0.0f, 0.0f);
#ifdef __MWERKS__
    NODE->parent = &((Info8037554C *)((u8 *)MAP->KINDS + OFFSET))->MDL;
    ActorPrepare(NODE);
#else
    NODE->parent = &BUILDING->INFO->MDL;
    port_gnode_prepare(NODE);
#endif
    KIND = BUILDING->INFO->FLAGS;
    if (MAP->MODE == MAP_BATTLE) {
      void *MODEL = ActorGetModel(NODE);
#ifdef __MWERKS__
      char *SAND = (char *)lbl_80273420;
      SAND += 0x2F0;
#else
      // the sand material's name, 0x2f0 bytes into the original's string pool. a battle map with sand draws before the shadows
      const char *SAND = "kbsand";
#endif
      if (ModelHasMaterial(MODEL, SAND)) {
        NODE->LAYER = 0;
#ifndef __MWERKS__
        port_dc1_sand();
#endif
      } else {
        NODE->LAYER = 3;
      }
    } else {
      if (KIND & 0x2000) NODE->flags |= NODE_ALL_TRANSLUCENT;
      if (KIND & (BUILDING_TRANSLUCENT | 0x2000)) {
        NODE->LAYER = 2;
      } else {
        NODE->LAYER = 1;
      }
    }
    if (KIND & BUILDING_ROOF) NODE->LAYER = 2;
    if (KIND & BUILDING_SKY) NODE->flags |= NODE_UNLIT | NODE_NO_MIST;
    if (KIND & BUILDING_UNLIT) NODE->flags |= NODE_UNLIT;
    if (KIND & BUILDING_RUIN) BUILDING->FLAGS |= BUILDING_IS_HIDDEN;
    if (BUILDING->X1 - BUILDING->X0 >= 2 || BUILDING->Y1 - BUILDING->Y0 >= 2) {
      BUILDING->INFO->FLAGS |= BUILDING_LARGE;
    }
  }
  k = 0;
  // buildings of one kind on the same tile share the loop of their animation, each starts at a different place in it
  (*SAME) = 0;
  OUTER_OFFSET = k;
  (*INDEX_OF_SAME) = 0;
  for (; k < (COUNT = MAP->COUNT); OUTER_OFFSET += sizeof(Ent8037554C), k++) {
    BUILDINGS = MAP->BUILDINGS;
    CURRENT = (Ent8037554C *)((u8 *)BUILDINGS + OUTER_OFFSET);
    if (CURRENT->INFO->FLAGS & BUILDING_LOOPS) {
      if ((*SAME) == 0) {
        for (j = k + 1, INNER_OFFSET = j * sizeof(Ent8037554C); j < COUNT; INNER_OFFSET += sizeof(Ent8037554C), j++) {
#ifdef __MWERKS__
          asm { add OTHER, BUILDINGS, INNER_OFFSET }
#else
          OTHER = (Ent8037554C *)((u8 *)BUILDINGS + INNER_OFFSET);
#endif
          if (CURRENT->INFO != OTHER->INFO || CURRENT->X != OTHER->X || CURRENT->Z != OTHER->Z) break;
          (*SAME)++;
        }
        (*INDEX_OF_SAME) = 0;
      }
      if ((*SAME) > 0) {
        NODE = &CURRENT->MODEL;
        ActorSetFrame(NODE, frame_of((*INDEX_OF_SAME), ((const Anim8006387C *)ActorGetAnimation(NODE))->LAST_FRAME, (*SAME)));
        (*INDEX_OF_SAME)++;
        if ((*INDEX_OF_SAME) > (*SAME)) (*SAME) = 0;
      }
    }
  }
  if (!(MAP->FLAGS & MAP_SORTED)) {
    MapSortBuildings(MAP);
    MAP->FLAGS |= MAP_SORTED;
  }
}

// reads the buildings of a map, "mapbuildinst": the tile each stands on, the tiles it covers, its height, its kind and how
// far it is turned
void MapReadBuildings(Obj8037554C *MAP, char *NAME) {
  s32 SAME;
  s32 INDEX;
  load_buildings(MAP, NAME, &SAME, &INDEX);
}
