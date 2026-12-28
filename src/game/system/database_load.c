#include "game/byte_pointer_vtbl.h"
#include "m2c/m2c_prelude.h"
#include "game/window_and_item_vtbl.h"
#include "game/unit/unit_model_data.h"
#include "game/proto/unit_functions.h"
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/map_functions.h"
#include "game/proto/arena.h"
#include "game/save/stream_record.h"
#include "game/system/database_tables.h"
#include "game/proto/save_functions.h"
#pragma opt_common_subs off

u8 *IdentFind2(char *NAME);

void IdentAdd(char *, void *);
void SupportsLoad(u8 *DATA, s32 COUNT);

#ifdef __MWERKS__
void __ct__9V8028E1D0FPCc(Stream8028E1BC *STREAM, u8 *MEMORY);
#endif

void *IdentFind(const char *NAME);

#ifdef __MWERKS__
void *__construct_new_array(void *, void (*)(void *), void *, s32, s32);
#else
#include "m2c/port_runtime.h"
#endif
#include "game/system/database_strings.h"
extern u8 *lbl_80375490;
extern Anim80375494 *lbl_80375494;
extern s32 lbl_80375498;
extern Effect8037549C *lbl_8037549C;
extern s32 lbl_803754A0;
#include "game/system/data_reader.h"

// the numbers of a map model in the file, behind its texts
typedef struct AnimDataTail {
  u8 VALUES[8];
  u8 ANIMATIONS[4];
} AnimDataTail;
PORT_LAYOUT(AnimDataTailLayout, sizeof(AnimDataTail) == 12 && PORT_OFFSET(AnimDataTail, ANIMATIONS) == 8)

// loads the game's data: FE8Data.bin, and with it FE8Anim.bin and FE8Effect.bin. persons, classes, items, map models and effects
// become records of their own, the other parts are used where they are
void DatabaseLoad(char *FILE_NAME) {
  Stream8028E1BC STREAM;
  u8 *HEAD;
  s32 MODEL_INDEX;
  Anim80375494 *MODEL;
  s32 MODEL_COUNT;
  u8 *MODELS;
  const AnimDataTail *TAIL;
  u8 *SUPPORTS;
  s32 SUPPORT_COUNT;
  s32 EFFECT_COUNT;
  s32 EFFECT_INDEX;
  Effect8037549C *EFFECT;
  u8 *EFFECTS;

  ModuleLoad(FILE_NAME);
  ModuleLoad(STR_FE8ANIM_BIN);
  ModuleLoad(STR_FE8EFFECT_BIN);
  // a word stands in front of the parts, mostly a count
  HEAD = IdentFind2(STR_DATABASE_HEAD) + sizeof(u32);
  DebugPrint(STR_DATA_DATE, READ_TEXT(&HEAD));
  DebugPrint(STR_DATA_AUTHOR, READ_TEXT(&HEAD));
  DebugPrint(STR_NEW_LINE);

  DebugPrint(STR_READING_SKILLS);
  lbl_80375488 = (Tbl80375488 *)(IdentFind2(STR_SKILL_DATA) + sizeof(u32));
  DebugPrint(STR_SUCCESS);

  DebugPrint(STR_READING_PERSONS);
  PersonsLoad();
  DebugPrint(STR_SUCCESS);

  DebugPrint(STR_READING_CLASSES);
  JobsLoad();
  DebugPrint(STR_SUCCESS);

  DebugPrint(STR_READING_ITEMS);
  ItemsLoad();
  DebugPrint(STR_SUCCESS);

  DebugPrint(STR_READING_ANIMATIONS);
  MODELS = IdentFind2(STR_ANIM_DATA);
  MODEL_COUNT = read_count(&MODELS);
  lbl_80375498 = MODEL_COUNT;
#ifdef __MWERKS__
  lbl_80375494 = __construct_new_array(ArenaAllocPlain(MODEL_COUNT * sizeof(Anim80375494) + 0x10), UnitModelConstruct, 0, sizeof(Anim80375494), MODEL_COUNT);
#else
  lbl_80375494 = port_rt_construct_new_array(ArenaAllocPlain(MODEL_COUNT * sizeof(Anim80375494) + PORT_RT_ARRAY_HEADER_SIZE),
    UnitModelConstruct, NULL, sizeof(Anim80375494), MODEL_COUNT);
#endif
  for (MODEL_INDEX = 0, MODEL = lbl_80375494; MODEL_INDEX < lbl_80375498; MODEL_INDEX++, MODEL++) {
    MODEL->name = READ_TEXT(&MODELS);
    MODEL->FOLDER = READ_TEXT(&MODELS);
    TAIL = (const AnimDataTail *)MODELS;
    MODEL->b[0] = TAIL->VALUES[0];
    MODEL->b[1] = TAIL->VALUES[1];
    MODEL->b[2] = TAIL->VALUES[2];
    MODEL->b[3] = TAIL->VALUES[3];
    MODEL->b[4] = TAIL->VALUES[4];
    MODEL->b[5] = TAIL->VALUES[5];
    MODEL->b[6] = TAIL->VALUES[6];
    MODEL->b[7] = TAIL->VALUES[7];
    MODEL->ANIMATIONS = (TAIL->ANIMATIONS[0] << 24) + (TAIL->ANIMATIONS[1] << 16) + (TAIL->ANIMATIONS[2] << 8) + TAIL->ANIMATIONS[3];
    IdentAdd(MODEL->name, MODEL);
    MODELS = NEXT_RECORD(TAIL);
  }
  DebugPrint(STR_SUCCESS);

  DebugPrint(STR_READING_SUPPORTS);
  SUPPORTS = IdentFind2(STR_RELIANCE_DATA);
  SUPPORT_COUNT = read_count(&SUPPORTS);
  lbl_80375490 = SUPPORTS;
  SupportsLoad(SUPPORTS, SUPPORT_COUNT);
  DebugPrint(STR_SUCCESS);

  DebugPrint(STR_READING_AFFINITIES);
  lbl_803754AC = (Tbl803754AC *)(IdentFind2(STR_DIVINE_DATA) + sizeof(u32));
  DebugPrint(STR_SUCCESS);

  DebugPrint(STR_READING_TERRAIN);
  lbl_8037548C = (Tbl8037548C *)(IdentFind2(STR_TERRAIN_DATA) + sizeof(u32));
  TerrainHashNames();
  DebugPrint(STR_SUCCESS);

  DebugPrint(STR_READING_EFFECTS);
  EFFECTS = IdentFind2(STR_EFFECT_DATA);
  EFFECT_COUNT = read_count(&EFFECTS);
  lbl_803754A0 = EFFECT_COUNT;
#ifdef __MWERKS__
  lbl_8037549C = __construct_new_array(ArenaAllocPlain(EFFECT_COUNT * sizeof(Effect8037549C) + 0x10), 0, 0, sizeof(Effect8037549C), EFFECT_COUNT);
#else
  lbl_8037549C = port_rt_construct_new_array(ArenaAllocPlain(EFFECT_COUNT * sizeof(Effect8037549C) + PORT_RT_ARRAY_HEADER_SIZE),
    NULL, NULL, sizeof(Effect8037549C), EFFECT_COUNT);
#endif
  for (EFFECT_INDEX = 0, EFFECT = lbl_8037549C; EFFECT_INDEX < lbl_803754A0; EFFECT_INDEX++, EFFECT++) {
    EFFECT->name = READ_TEXT(&EFFECTS);
    // rule: bytes begin copy the serialized effect flags
    EFFECT->b[0] = EFFECTS[0];
    EFFECT->b[1] = EFFECTS[1];
    EFFECT->b[2] = EFFECTS[2];
    EFFECT->b[3] = EFFECTS[3];
    // rule: bytes end
    EFFECTS += sizeof(EFFECT->b);
    EFFECT->f8 = READ_TEXT(&EFFECTS);
    IdentAdd(EFFECT->name, EFFECT);
    EFFECTS = (u8 *)(((uptr)EFFECTS + 3) & ~3);
  }
  DebugPrint(STR_SUCCESS);

  DebugPrint(STR_READING_CHAPTERS);
#ifdef __MWERKS__
  __ct__9V8028E1D0FPCc(&STREAM, IdentFind2(STR_CHAPTER_DATA));
#else
  port_open_memory_stream(&STREAM, IdentFind2(STR_CHAPTER_DATA));
#endif
  lbl_803754A8 = (s32)StreamGetU32(&STREAM);
  lbl_803754A4 = (Tbl803754A4 *)STREAM.CUR;
#ifdef __MWERKS__
  STREAM.VT = STATIC_VTABLE(__vt__9V8028E1D0);
  STREAM.VT = VTABLE_ADDRESS_8028E1BC(__vt__9V8028E1BC);
  if (STREAM.OWNED) {
    ArenaFree(STREAM.BEGIN);
    STREAM.BEGIN = NULL;
    STREAM.OWNED = 0;
  }
#else
  port_destroy_memory_stream(&STREAM, -1);
#endif
  DebugPrint(STR_SUCCESS);

  DebugPrint(STR_READING_GROUPS);
  lbl_803754B0 = (PORT_BP32(u8) *)IdentFind(STR_GROUP_DATA);
  DebugPrint(STR_SUCCESS);

  DebugPrint(STR_READING_BONDS);
  lbl_803754B4 = (Ent803754B4 *)(IdentFind2(STR_KIZNA_DATA) + sizeof(u32));
  BondsResolve();
  DebugPrint(STR_SUCCESS);
  DebugPrint(STR_DATA_DONE);
  DebugPrint(STR_DATA_LINE);
}
