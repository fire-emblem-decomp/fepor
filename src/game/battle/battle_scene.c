#include "m2c/m2c_prelude.h"
#include "game/proto/hp_gauge.h"
#include "game/proto/battle_weapon_held.h"
#include "game/proto/file_cache.h"
#include "game/proto/battle_functions.h"
#include "game/widget/list_box_vtbl.h"
#include "game/debug/battle_preview_open.h"
#include "game/map/map_effect_work.h"
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#endif
#include "game/port_fast_waits.h"
#include "game/proto/scene_actor_functions.h"
#include "game/system/proc_record.h"
#include "game/battle/preview_battle_config.h"
#include "game/debug/battle_preview_script.h"
#include "game/debug/camera_editor_window.h"
#include "game/widget/model_widget.h"
#include "game/battle/battle_actor_record.h"
#include "game/battle/battle_terrain_record.h"
#include "game/battle/string_tree.h"

#ifdef __MWERKS__
#define STRING_AT_802797A8(N) (lbl_802797A8 + (N))
#define STRING_ADDR_802797A8(N) ((uptr)lbl_802797A8 + (N))
#else
PORT_C_BEGIN
extern char lbl_8027991E[];
PORT_C_END
#define STRING_AT_802797A8(N) (lbl_8027991E + ((N) - 0x176))
#define STRING_ADDR_802797A8(N) ((uptr)STRING_AT_802797A8(N))
#endif
// a name in the pool
#define POOL(NAME) STRING_AT_802797A8(POOL_##NAME)
#include "game/battle/battle_weapon_record.h"
#include "game/game_new.h"
#include "game/widget/layer_record.h"
#ifndef __MWERKS__
#include "game/widget/layout_functions.h"
#include "game/widget/camera_widget.h"
#include "game/proto/layout.h"
#include "game/widget/desktop_widget.h"
#include "game/widget/layout_items.h"
#include "game/widget/layer_functions.h"
#include "game/proto/battle_terrain.h"
#include "game/str_lifecycle.h"
#ifdef PORT_GAME_SDK
PORT_C_BEGIN
#include <ansi_files.h>
int fprintf(void *STREAM, const char *FORMAT, ...);
int memcmp(const void *LEFT, const void *RIGHT, u32 SIZE);
void abort(void);
PORT_C_END
#endif
#include "game/widget/interp_functions.h"
// this unit takes its Str from game/str.h, not from the stand-in the 0x800E52C4 unit uses
#define GAME_ACTOR_WIDGET_STR_H
struct Str;
#endif
#include "game/proto/proc.h"
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/camera_editor.h"
#include "game/proto/Prim2D.h"
#include "game/proto/ident_base.h"
#include "game/proto/item_draw.h"
#include "game/proto/event_runner.h"
#include "game/proto/battle_scene.h"
#include "game/proto/battle_preview.h"
#include "game/proto/damage_number.h"
#include "game/map/map_record.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/battle/battle_params.h"
#include "game/battle/battle_scene_strings.h"
#include "game/system/pad_record.h"
#include "game/sound/sound_slots.h"
#include "game/map/battle_scene_script.h"
#include "game/battle/battle_record.h"
#include "game/proto/battle_param_init.h"
PORT_C_ENTRY s32 StrEqualsChars(s32 *STRING, sptr TEXT);
#pragma force_active off

typedef struct B {
  u32 size;
  u32 x4;
  s8 *data;
} B;
// basic_string::find, the place of LENGTH characters of NEEDLE from START on, or -1
#ifdef __MWERKS__
s32 StrFindChars(B *STRING, s8 *NEEDLE, u32 START, u32 LENGTH);
#else

#endif
#pragma push
#pragma cplusplus on
typedef StrRaw Str800D6550;
extern "C" {
#ifdef __MWERKS__
void StrSubstring(StrRaw *RESULT, const Str800D6550 &SOURCE, u32 START, u32 LENGTH);
#else

#endif
}
#pragma pop
#pragma push
#pragma cplusplus on
struct V;
struct E__39;
extern "C" {
void SceneActionVectorInsert(V *VECTOR, E__39 *AT, u32 COUNT, const E__39 *VALUE);
}
#pragma pop
void *SceneActionVectorDestroy(void *OBJECT, s16 FLAGS);
typedef StrRaw Str800D6BC0;
typedef struct Pair__41 { Str800D6BC0 first; Str800D6BC0 second; } Pair__41;
#ifdef __MWERKS__
typedef struct Node__41 {
  struct Node__41 *l;
  struct Node__41 *r;
  u32 pad8;
  Pair__41 val;
} Node__41;
typedef StrTree800D6218 Tree__41;
void StrTreeDeleteNodes(Tree__41 *t, Node__41 *n);
typedef struct { u8 x; } Cmp__48;
typedef struct { s32 a; s32 b; Cmp__48 c; void *d; } S;
void StrTreeInit(S *TREE, const Cmp__48 COMPARE);
void *StrTreeInsert(u32 *TREE, RbNode *PARENT, u8 TO_LEFT, u8 IS_FIRST, s32 PAIR);
#endif
void *StrConstructPart(StrRaw *RESULT, const StrRaw *SOURCE, u32 START, u32 LENGTH, sptr ALLOCATOR);
#pragma push
#pragma cplusplus on
#include "game/widget/layout_record.h"
#pragma pop
#include "game/battle/battle_scene_record.h"
typedef SceneAction Elem;
#ifndef __MWERKS__
static void append_scene_action(Vec__50 *ACTIONS, const SceneAction *ACTION) {
  if (ACTIONS->count == ACTIONS->cap) {
    const u32 LIMIT = 0xffffffffu / sizeof(SceneAction);
    if (ACTIONS->cap == LIMIT) abort();
    const u32 CAPACITY = ACTIONS->cap == 0 ? 1 : (ACTIONS->cap < LIMIT / 2 ? 2 * ACTIONS->cap : LIMIT);
    SceneAction *DATA = static_cast<SceneAction *>(__nw__FUl(CAPACITY * sizeof(SceneAction)));
    if (DATA == NULL) abort();
    for (u32 i = 0; i < ACTIONS->count; ++i) DATA[i] = ACTIONS->data[i];
    __dl__FPv(ACTIONS->data);
    ACTIONS->data = DATA;
    ACTIONS->cap = CAPACITY;
  }
  ACTIONS->data[ACTIONS->count++] = *ACTION;
}
#endif
void SceneActionVectorClear(Vec__50 *ACTIONS);

PORT_C_BEGIN
void BGMStop(char *arg0, s16 arg1);
s8 BGMPlayIn(s32 arg0, char *arg1, u8 arg2, s16 arg3);
char *SoundGetBattleMusic();
PORT_C_END

/* tu file BattleSceneShowSkill */
#pragma push
#include "game/gxcolor.h"
void BattleActorFootEffect(void *ARG0, const StrRaw *ARG1, u8 ARG2);
PORT_C_BEGIN
#include "game/proto/str_chars.h"
PORT_C_END
void BattleActorCancelHurt(void *ARG0);
PORT_C_ENTRY void BattleLightChange(GXColor ARG0, s32 ARG1, Proc802B0BB8 *ARG2, s32 ARG3);
PORT_C_BEGIN
void BattleLightAddActor(void *ARG0);
struct GNode;
struct GNode *ActorWidgetGetNode(void *ARG0);
PORT_C_END
#ifdef __MWERKS__
s32 BattleActorGetWeapon(void *ARG0);
#define ACTOR_ATTACHMENT(OBJECT) (OBJECT)
#else
#define ACTOR_ATTACHMENT(OBJECT) ((ActorAttachment80110B38 *)(OBJECT))
#endif
#ifdef PORT_GAME_SDK
s32 printf(const char *, ...);
#endif
PORT_C_BEGIN
extern Proc802B0BB8 *lbl_80375B2C;
PORT_C_END

#ifdef __MWERKS__
// gives an actor and its weapon their colours back while the rest of the scene is dark
static inline void relight_actor(Actor8011848C **ACTOR) {
  void *WEAPON;
  if (*ACTOR != NULL) {
    BattleLightAddActor((void *)(u32)ActorWidgetGetNode(*ACTOR));
    WEAPON = (void *)(u32)BattleActorGetWeapon(*ACTOR);
    if (WEAPON != NULL && (u32)ActorWidgetGetNode(WEAPON) != 0) {
      BattleLightAddActor((void *)(u32)ActorWidgetGetNode(WEAPON));
    }
  }
}

static inline void relight_actor_to(Actor8011848C **ACTOR, void **WEAPON) {
  if (*ACTOR != NULL) {
    BattleLightAddActor((void *)(u32)ActorWidgetGetNode(*ACTOR));
    *WEAPON = (void *)(u32)BattleActorGetWeapon(*ACTOR);
    if (*WEAPON != NULL && (u32)ActorWidgetGetNode(*WEAPON) != 0) {
      BattleLightAddActor((void *)(u32)ActorWidgetGetNode(*WEAPON));
    }
  }
}

// darkens everything but the actors
static inline void darken_scene(BattleScene800CB1F4 *SCENE, void **SECOND_WEAPON, void **THIRD_WEAPON) {
  GXColor COLOR;
  s32 SHADE;
  COLOR.a = 0xFF;
  SHADE = lbl_80376528->MAGIC_FADE;
  COLOR.r = SHADE;
  COLOR.g = SHADE;
  COLOR.b = SHADE;
  BattleLightChange(COLOR, 1, lbl_80375B2C, 1);
  relight_actor(&SCENE->ATTACKER);
  relight_actor_to(&SCENE->DEFENDER, SECOND_WEAPON);
  relight_actor_to(&SCENE->SUPPORT, THIRD_WEAPON);
}

#pragma push
#pragma force_active on
// shows the next skill of the striker and of the target: the name goes to the actor as an effect and the scene goes dark behind
// it. the skills over the hp gauge have no effect of their own here
void BattleSceneShowSkill(BattleScene800CB1F4 *SCENE) {
  u8 STRIKER_TURN;
  u8 TARGET_TURN;
  u8 DARKEN;
  s32 SKILL;
  s32 NAME_OFFSET;
  void *SECOND_WEAPON;
  void *THIRD_WEAPON;
  s32 TARGET_SKILL;
  DARKEN = 0;

  switch (SCENE->SKILL_TURN) {
  case SHOW_BOTH:
    STRIKER_TURN = 1;
    TARGET_TURN = 1;
    break;
  case SHOW_STRIKER:
    STRIKER_TURN = 1;
    TARGET_TURN = 0;
    break;
  case SHOW_TARGET:
    TARGET_TURN = 1;
    STRIKER_TURN = 0;
    break;
  case SHOW_STRIKER_ONLY:
    STRIKER_TURN = 1;
    TARGET_TURN = 0;
    break;
  default:
    STRIKER_TURN = 1;
    TARGET_TURN = 1;
    break;
  }
  SKILL = SCENE->STRIKER_SKILL;
  if (STRIKER_TURN) {
    SKILL = SCENE->STRIKER_SKILLS[SKILL];
    if (SKILL >= 0 && SKILL < SCENE->SKILL_EFFECTS.SIZE) {
      BattleActorFootEffect(SCENE->STRIKER, &SCENE->SKILL_EFFECTS.DATA[SKILL], 0);
      SCENE->STRIKER_SKILL++;
      if (--SCENE->STRIKER_SKILL_COUNT <= 0) {
        SCENE->SKILLS_SHOWN = 1;
      }
      if (SCENE->SKILL_TURN != SHOW_TARGET) {
        DARKEN = 1;
        SCENE->FROZEN = 1;
      }
    }
  }
  TARGET_SKILL = SCENE->TARGET_SKILL;
  if (TARGET_TURN && TARGET_SKILL >= 0) {
    TARGET_SKILL = SCENE->TARGET_SKILLS[TARGET_SKILL];
    if (TARGET_SKILL >= 0 && TARGET_SKILL < SCENE->SKILL_EFFECTS.SIZE) {
      NAME_OFFSET = TARGET_SKILL * sizeof(StrRaw);
      printf((char *)(STRING_ADDR_802797A8(POOL_LOG_SKILL)), StrChars((StrRaw *)((u8 *)SCENE->SKILL_EFFECTS.DATA + NAME_OFFSET)));
      if (TARGET_SKILL < SHOW_WEAPONDESTROY || TARGET_SKILL > SHOW_PRAY) {
        BattleActorFootEffect(SCENE->TARGET, (StrRaw *)((u8 *)SCENE->SKILL_EFFECTS.DATA + NAME_OFFSET), 0);
        BattleActorCancelHurt(SCENE->TARGET);
      }
      SCENE->TARGET_SKILL++;
      if (--SCENE->TARGET_SKILL_COUNT <= 0) {
        SCENE->SKILLS_SHOWN = 1;
      }
      if (SCENE->SKILL_TURN != SHOW_TARGET) {
        DARKEN = 1;
        SCENE->FROZEN = 1;
      }
      if (TARGET_SKILL == SHOW_ASSASSINATE_TARGET) {
        DARKEN = 1;
      }
    }
  }
  if (DARKEN) {
    darken_scene(SCENE, &SECOND_WEAPON, &THIRD_WEAPON);
  }
}
#else
// gives an actor and its weapon their colours back while the rest of the scene is dark
static void relight_actor(Actor8011848C *ACTOR) {
  if (ACTOR == NULL) return;
  BattleLightAddActor(ACTOR->NODE);
  if (ACTOR->WEAPON != NULL && ACTOR->WEAPON->NODE != NULL) BattleLightAddActor(ACTOR->WEAPON->NODE);
}

#pragma push
#pragma force_active on
// shows the next skill of the striker and of the target: the name goes to the actor as an effect and the scene goes dark behind
// it. the skills over the hp gauge have no effect of their own here
void BattleSceneShowSkill(BattleScene800CB1F4 *SCENE) {
  bool DARKEN = false;
  VecStr800CA9F0 *EFFECTS = &SCENE->SKILL_EFFECTS;
  if (SCENE->SKILL_TURN != SHOW_TARGET) {
    const s32 SKILL = SCENE->STRIKER_SKILLS[SCENE->STRIKER_SKILL];
    if (SKILL >= 0 && (u32)SKILL < EFFECTS->SIZE) {
      BattleActorFootEffect(SCENE->STRIKER, &EFFECTS->DATA[SKILL], 0);
      ++SCENE->STRIKER_SKILL;
      if (--SCENE->STRIKER_SKILL_COUNT <= 0) SCENE->SKILLS_SHOWN = 1;
      SCENE->FROZEN = 1;
      DARKEN = true;
    }
  }
  if (SCENE->SKILL_TURN != SHOW_STRIKER && SCENE->SKILL_TURN != SHOW_STRIKER_ONLY && SCENE->TARGET_SKILL >= 0) {
    const s32 SKILL = SCENE->TARGET_SKILLS[SCENE->TARGET_SKILL];
    if (SKILL >= 0 && (u32)SKILL < EFFECTS->SIZE) {
      StrRaw *NAME = &EFFECTS->DATA[SKILL];
      printf(POOL(LOG_SKILL), StrChars(NAME));
      if (SKILL < SHOW_WEAPONDESTROY || SKILL > SHOW_PRAY) {
        BattleActorFootEffect(SCENE->TARGET, NAME, 0);
        BattleActorCancelHurt(SCENE->TARGET);
      }
      ++SCENE->TARGET_SKILL;
      if (--SCENE->TARGET_SKILL_COUNT <= 0) SCENE->SKILLS_SHOWN = 1;
      if (SCENE->SKILL_TURN != SHOW_TARGET) {
        SCENE->FROZEN = 1;
        DARKEN = true;
      }
      if (SKILL == SHOW_ASSASSINATE_TARGET) DARKEN = true;
    }
  }
  if (DARKEN) {
    const u8 SHADE = lbl_80376528->MAGIC_FADE;
    BattleLightChange(GXColor{SHADE, SHADE, SHADE, 0xFF}, 1, lbl_80375B2C, 1);
    relight_actor(SCENE->ATTACKER);
    relight_actor(SCENE->DEFENDER);
    relight_actor(SCENE->SUPPORT);
  }
}
#endif
#pragma pop
#pragma pop

/* tu file BattleSceneListGaugeEffects */
#pragma push
#ifdef __MWERKS__
void StrVectorClear(void *v);
void StrVectorInsert(void *VECTOR, void *POSITION, u32 COUNT, void *VALUE);
#else
PORT_C_BEGIN
void StrVectorClear(VecStr800CA9F0 *VECTOR);
void StrVectorInsert(VecStr800CA9F0 *VECTOR, StrRaw *POSITION, u32 COUNT, StrRaw *VALUE);
PORT_C_END
#endif

#ifdef __MWERKS__
static inline void add_effect(VecStr800CA9F0 *EFFECTS, StrRaw *NAME) { StrVectorInsert(EFFECTS, &EFFECTS->DATA[EFFECTS->SIZE], 1, NAME); }
#endif

#pragma opt_loop_invariants off
#pragma opt_dead_assignments off
#pragma force_active on
// collects the target's skills that appear over its hp gauge: corrosion, the two shields, prayer and poison
#ifdef __MWERKS__
void BattleSceneListGaugeEffects(BattleScene800CB1F4 *SCENE) {
  s32 i;
  s32 SKILL;
  StrVectorClear(&SCENE->GAUGE_EFFECTS);
  for (i = 0; i < SCENE->TARGET_SKILL_COUNT; i++) {
    SKILL = SCENE->TARGET_SKILLS[i];
    if ((SKILL >= SHOW_WEAPONDESTROY && SKILL <= SHOW_PRAY) || SKILL == SHOW_POISON) {
      add_effect(&SCENE->GAUGE_EFFECTS, &SCENE->SKILL_EFFECTS.DATA[SKILL]);
      DebugPrint(POOL(LOG_SKILL_ADDED), StrChars(&SCENE->SKILL_EFFECTS.DATA[SKILL]));
    }
  }
}
#else
void BattleSceneListGaugeEffects(BattleScene800CB1F4 *SCENE) {
  VecStr800CA9F0 *SOURCE = &SCENE->SKILL_EFFECTS;
  VecStr800CA9F0 *DESTINATION = &SCENE->GAUGE_EFFECTS;
  const s32 SKILLS[] = {SCENE->TARGET_SKILLS[0], SCENE->TARGET_SKILLS[1], SCENE->TARGET_SKILLS[2], SCENE->TARGET_SKILLS[3], SCENE->STRIKER_SKILL_COUNT};
  StrVectorClear(DESTINATION);
  for (s32 i = 0; i < SCENE->TARGET_SKILL_COUNT && i < static_cast<s32>(sizeof(SKILLS) / sizeof(SKILLS[0])); ++i) {
    const s32 SKILL = SKILLS[i];
    if (((SKILL >= SHOW_WEAPONDESTROY && SKILL <= SHOW_PRAY) || SKILL == SHOW_POISON) && static_cast<u32>(SKILL) < SOURCE->SIZE) {
      StrRaw *END = DESTINATION->DATA == NULL ? NULL : DESTINATION->DATA + DESTINATION->SIZE;
      StrVectorInsert(DESTINATION, END, 1, &SOURCE->DATA[SKILL]);
      DebugPrint(POOL(LOG_SKILL_ADDED), StrChars(&SOURCE->DATA[SKILL]));
    }
  }
}
#endif
#pragma pop

/* tu file BattleSceneBeginSkills */
#pragma push
#pragma force_active on
// shows the skills before a strike goes on. TURN is a SceneSkillTurn, the state goes on where it was once they are through.
// returns 0 when there is nothing to show
s32 BattleSceneBeginSkills(void *OWNER, s32 TURN, u8 IN_FULL) {
    BattleScene800CB1F4 *SCENE = (BattleScene800CB1F4 *)OWNER;
    u8 ANY;

    SCENE->SKILL_TURN = TURN;
    SCENE->SKILL_IN_FULL = (s32) IN_FULL;
    ANY = 0;
    SCENE->SKILLS_SHOWN = 0;
    if ((TURN == SHOW_BOTH) && (((s32) SCENE->STRIKER_SKILL_COUNT > 0) || ((s32) SCENE->TARGET_SKILL_COUNT > 0))) {
        ANY = 1;
    }
    if ((TURN == SHOW_STRIKER) && ((s32) SCENE->STRIKER_SKILL_COUNT > 0)) {
        ANY = 1;
    }
    if ((TURN == SHOW_TARGET) && ((s32) SCENE->TARGET_SKILL_COUNT > 0)) {
        ANY = 1;
    }
    if ((TURN == SHOW_STRIKER_ONLY) && ((s32) SCENE->STRIKER_SKILL_COUNT > 0)) {
        ANY = 1;
    }
    if (ANY != 0) {
        SCENE->next = (s32) SCENE->state;
        SCENE->state = STATE_SHOW_SKILL;
        return 1;
    }
    return 0;
}
#pragma pop

/* tu file BattleSceneStopMusic */
#pragma push
#pragma force_active on
// fades out the music of a fight the debug editor set up
void BattleSceneStopMusic(void) {
    uptr MUSIC;

    if ((u8) PREVIEW_IS_OPEN != 0) {
        MUSIC = (uptr)lbl_80375B24->MUSIC;
        if (MUSIC != 0U) {
            BGMStop((char *)MUSIC, 0xFA);
        }
    }
}
#pragma pop

/* tu file BattleSceneStartMusic */
#pragma push
#pragma force_active on
// starts the battle music, picked by the two persons (SoundGetBattleMusic) or by the debug editor
void BattleSceneStartMusic(void) {
    uptr MUSIC;

    if ((u8) PREVIEW_IS_OPEN != 0) {
        MUSIC = (uptr)lbl_80375B24->MUSIC;
        if (MUSIC != 0U) {
            BGMPlayIn(1, (char *)MUSIC, 0x64, 1);
        }
    } else {
        BGMPlayIn(1, SoundGetBattleMusic(), 0x64, 1);
    }
}
#pragma pop

/* tu file BattleSceneReadSides */
#pragma push
PORT_C_BEGIN
u8 UnitTstSkill(void *arg0, u8 arg1);
PORT_C_END

#pragma force_active on
// notes the factions, which side the attacker stands on and who can't die
void BattleSceneReadSides(void *OWNER) {
  BattleScene800CB1F4 *SCENE = (BattleScene800CB1F4 *)OWNER;
  if (PREVIEW_IS_OPEN) {
    SCENE->ATTACKER_FACTION = lbl_80375B24->SIDES[0].FACTION;
    SCENE->DEFENDER_FACTION = lbl_80375B24->SIDES[1].FACTION;
    return;
  }
  SCENE->ATTACKER_FACTION = lbl_8033AEAC.sides[0].unit.GROUP->FACTION;
  SCENE->DEFENDER_FACTION = lbl_8033AEAC.sides[1].unit.GROUP->FACTION;
  if (!(lbl_8033AEAC.flagsS & BATTLE_DEFENDER_RIGHT)) {
    SCENE->ATTACKER_ON_RIGHT = 1;
  } else {
    SCENE->ATTACKER_ON_RIGHT = 0;
  }
  if (UnitTstSkill(lbl_8033AEAC.sides[0].unit.SKILLS, SID_IMMORTAL)) {
    SCENE->ATTACKER_IMMORTAL = 1;
  }
  if (UnitTstSkill(lbl_8033AEAC.sides[1].unit.SKILLS, SID_IMMORTAL)) {
    SCENE->DEFENDER_IMMORTAL = 1;
  }
}
#pragma pop

/* tu file BattleSceneGetDefenderItemText */
#pragma push
// the asm pin gives RESULT its register first, no code comes from it
#ifdef __MWERKS__
typedef struct { u8 d[0xC]; } Str800CB7D8;
void __ct__3StrFPCcRC5Alloc(Str800CB7D8 *, const char *, void *);
#endif
PORT_C_BEGIN
void *StrAssignChars(void *arg0, sptr arg1, u32 arg2);
PORT_C_END
PORT_C_ENTRY char *ItemSlotGetName(ItemSlot *SLOT);
#ifdef __MWERKS__
void *StrCopy(void *arg0, void *arg1);
#else
PORT_C_ENTRY StrRaw *StrAppend(StrRaw *DEST, const StrRaw *SOURCE, u32 START, u32 COUNT);
PORT_C_ENTRY StrBytes *StrCopy(StrBytes *DEST, const StrBytes *SOURCE);

static inline void cb_copy_string(StrRaw *DEST, const StrRaw *SOURCE) {
  *DEST = {};
  StrAppend(DEST, SOURCE, 0, -1);
}
#endif
#ifdef __MWERKS__
void __dt__3StrFv(Str800CB7D8 *, s32);
#endif
#ifdef PORT_GAME_SDK
s32 sprintf(char *, const char *, ...);
u32 strlen(const char *);
#endif

#pragma force_active on
// what the defender holds, its icon and its name
#ifdef __MWERKS__
void BattleSceneGetDefenderItemText(register void *RESULT) {
  char LINE[0x40];
  Str800CB7D8 TEXT;
  u8 ALLOCATOR[4];

  __ct__3StrFPCcRC5Alloc(&TEXT, POOL(EMPTY), ALLOCATOR);
  asm { mr r11, RESULT; mr RESULT, r11 }
  if (PREVIEW_IS_OPEN != 0) {
    char *NAME = lbl_80375B24->SIDES[1].WEAPON_NAME;
    StrAssignChars(&TEXT, (sptr)NAME, strlen(NAME));
  } else {
    ItemSlot *SLOT = &lbl_8033AEAC.sides[1].HELD;
    if (SLOT != NULL && SLOT->ITEM != NULL) {
      u8 ICON = (SLOT->ITEM != NULL) ? SLOT->ITEM->ICON : 0;
      sprintf(LINE, POOL(ICON_AND_NAME), ICON + 0x60, ItemSlotGetName(SLOT));
      StrAssignChars(&TEXT, (sptr)LINE, strlen(LINE));
    }
  }
  StrCopy(RESULT, &TEXT);
  __dt__3StrFv(&TEXT, -1);
}
#else
void BattleSceneGetDefenderItemText(void *RESULT) {
  StrRaw *DEST = (StrRaw *)RESULT;
  if (PREVIEW_IS_OPEN != 0) {
    port_str_init(DEST, lbl_80375B24->SIDES[1].WEAPON_NAME);
    return;
  }
  ItemSlot *SLOT = &lbl_8033AEAC.sides[1].HELD;
  if (SLOT->ITEM == NULL) {
    port_str_init(DEST, POOL(EMPTY));
    return;
  }
  char TEXT[0x40];
  sprintf(TEXT, POOL(ICON_AND_NAME), SLOT->ITEM->ICON + 0x60, ItemSlotGetName(SLOT));
  port_str_init(DEST, TEXT);
}
#endif
#pragma pop

/* tu file BattleSceneGetAttackerItemText */
#pragma push
// the asm pin gives RESULT its register first, no code comes from it
typedef struct { u8 d[0xC]; } Str800CB8D4;

#pragma force_active on
// what the attacker holds, its icon and its name
#ifdef __MWERKS__
void BattleSceneGetAttackerItemText(register void *RESULT) {
  char LINE[0x40];
  Str800CB8D4 TEXT;
  u8 ALLOCATOR[4];

  (*(void (*)(Str800CB8D4 *, const char *, void *))&__ct__3StrFPCcRC5Alloc)(&TEXT, POOL(EMPTY), ALLOCATOR);
  asm { mr r11, RESULT; mr RESULT, r11 }
  if (PREVIEW_IS_OPEN != 0) {
    char *NAME = lbl_80375B24->SIDES[0].WEAPON_NAME;
    StrAssignChars(&TEXT, (sptr)NAME, strlen(NAME));
  } else {
    ItemSlot *SLOT = &lbl_8033AEAC.sides[0].HELD;
    if (SLOT != NULL && SLOT->ITEM != NULL) {
      u8 ICON = (SLOT->ITEM != NULL) ? SLOT->ITEM->ICON : 0;
      sprintf(LINE, POOL(ICON_AND_NAME), ICON + 0x60, ItemSlotGetName(SLOT));
      StrAssignChars(&TEXT, (sptr)LINE, strlen(LINE));
    }
  }
  StrCopy(RESULT, &TEXT);
  (*(void (*)(Str800CB8D4 *, s32))&__dt__3StrFv)(&TEXT, -1);
}
#else
void BattleSceneGetAttackerItemText(void *RESULT) {
  StrRaw *DEST = (StrRaw *)RESULT;
  if (PREVIEW_IS_OPEN != 0) {
    port_str_init(DEST, lbl_80375B24->SIDES[0].WEAPON_NAME);
    return;
  }
  ItemSlot *SLOT = &lbl_8033AEAC.sides[0].HELD;
  if (SLOT->ITEM == NULL) {
    port_str_init(DEST, POOL(EMPTY));
    return;
  }
  char TEXT[0x40];
  sprintf(TEXT, POOL(ICON_AND_NAME), SLOT->ITEM->ICON + 0x60, ItemSlotGetName(SLOT));
  port_str_init(DEST, TEXT);
}
#endif
#pragma pop

/* tu file BattleSceneGetSupportWeaponModel */
#pragma push
PORT_C_ENTRY u64 *ItemGetFlags(ItemSlot *SLOT);

#ifndef __MWERKS__
static char *battle_item_key(s32 INDEX) {
  Battle8033AEACSide *SIDE = &lbl_8033AEAC.sides[INDEX];
  ItemSlot *SLOT = &SIDE->HELD;
  if ((*ItemGetFlags(SLOT) & ITEM_FANG) != 0 &&
      UnitTstSkill(SIDE->unit.SKILLS, SID_ANIMALIZE) && !UnitTstSkill(SIDE->unit.SKILLS, SID_LYCANTHROPE)) {
    return NULL;
  }
  return SLOT->ITEM != NULL && SLOT->ITEM->name != NULL ? SLOT->ITEM->name + 4 : NULL;
}
#endif

static inline char *item_id(ItemRec *ITEM) { return ITEM ? ITEM->name : NULL; }
static inline char *without_prefix(char *ID) { return ID ? ID + 4 : NULL; }
static inline char *item_key(ItemSlot *SLOT) {
    if (SLOT != NULL && SLOT->ITEM != NULL) return without_prefix(item_id(SLOT->ITEM));
    return NULL;
}

#pragma force_active on
// the weapon model of the supporting unit: its IID without the prefix. NULL for none and for the fangs of a laguz in human form
#ifdef __MWERKS__
char *BattleSceneGetSupportWeaponModel(void) {
    Battle8033AEACSide *SIDE;
    ItemSlot *SLOT;

    if (PREVIEW_IS_OPEN != 0) {
        char *NAME = lbl_80375B24->SIDES[2].WEAPON;
        if (*NAME == 0) return NULL;
        return NAME;
    }
    SIDE = &lbl_8033AEAC.sides[2];
    if (SIDE == NULL) return NULL;
    SLOT = &SIDE->HELD;
    if (*ItemGetFlags(SLOT) & ITEM_FANG) {
        u8 *SKILLS = SIDE->unit.SKILLS;
        if (UnitTstSkill(SKILLS, SID_ANIMALIZE) && !UnitTstSkill(SKILLS, SID_LYCANTHROPE)) return NULL;
    }
    return item_key(SLOT);
}
#else
char *BattleSceneGetSupportWeaponModel(void) {
  if (PREVIEW_IS_OPEN != 0) {
    char *NAME = lbl_80375B24->SIDES[2].WEAPON;
    return NAME[0] != 0 ? NAME : NULL;
  }
  return battle_item_key(2);
}
#endif
#pragma pop

/* tu file BattleSceneGetDefenderWeaponModel */
#pragma push
static inline char *held_id(ItemSlot *SLOT) {
  return SLOT->ITEM != NULL ? SLOT->ITEM->name : NULL;
}

static inline char *held_key(ItemSlot *SLOT) {
  char *ID = held_id(SLOT);
  if (ID != NULL) {
    return ID + 4;
  }
  return NULL;
}

#pragma force_active on
// the weapon model of the defender: its IID without the prefix. NULL for none and for the fangs of a laguz in human form
#ifdef __MWERKS__
char *BattleSceneGetDefenderWeaponModel(void) {
  ItemSlot *SLOT;
  Battle8033AEAC *BATTLE;

  if (PREVIEW_IS_OPEN != 0) {
    char *NAME = lbl_80375B24->SIDES[1].WEAPON;
    if (*NAME == 0) {
      return NULL;
    }
    return NAME;
  }
  BATTLE = &lbl_8033AEAC;
  SLOT = &BATTLE->sides[1].HELD;
  if (*ItemGetFlags(SLOT) & ITEM_FANG) {
    u8 *SKILLS = BATTLE->sides[1].unit.SKILLS;
    if (UnitTstSkill(SKILLS, SID_ANIMALIZE) && !UnitTstSkill(SKILLS, SID_LYCANTHROPE)) {
      return NULL;
    }
  }
  if (SLOT != NULL && SLOT->ITEM != NULL) {
    return held_key(SLOT);
  }
  return NULL;
}
#else
char *BattleSceneGetDefenderWeaponModel(void) {
  if (PREVIEW_IS_OPEN != 0) {
    char *NAME = lbl_80375B24->SIDES[1].WEAPON;
    return NAME[0] != 0 ? NAME : NULL;
  }
  return battle_item_key(1);
}
#endif
#pragma pop

/* tu file BattleSceneGetAttackerWeaponModel */
#pragma push
static inline char *item_id__16(ItemRec *ITEM) { return ITEM ? ITEM->name : 0; }
static inline char *item_key__16(ItemSlot *SLOT) {
    if (SLOT != 0 && SLOT->ITEM != 0) {
        char *ID = item_id__16(SLOT->ITEM);
        if (ID != 0) return ID + 4;
        return 0;
    }
    return 0;
}

#pragma force_active on
// the weapon model of the attacker: its IID without the prefix. NULL for none and for the fangs of a laguz in human form
#ifdef __MWERKS__
char *BattleSceneGetAttackerWeaponModel(void) {
    ItemSlot *SLOT;
    char *NAME;

    if (PREVIEW_IS_OPEN != 0) {
        NAME = lbl_80375B24->SIDES[0].WEAPON;
        if (*NAME == 0) {
            return NULL;
        }
        return NAME;
    }
    SLOT = &lbl_8033AEAC.sides[0].HELD;
    if (*ItemGetFlags(SLOT) & ITEM_FANG) {
        if (UnitTstSkill(lbl_8033AEAC.sides[0].unit.SKILLS, SID_ANIMALIZE) && !UnitTstSkill(lbl_8033AEAC.sides[0].unit.SKILLS, SID_LYCANTHROPE)) {
            return NULL;
        }
    }
    return item_key__16(SLOT);
}
#else
char *BattleSceneGetAttackerWeaponModel(void) {
  if (PREVIEW_IS_OPEN != 0) {
    char *NAME = lbl_80375B24->SIDES[0].WEAPON;
    return NAME[0] != 0 ? NAME : NULL;
  }
  return battle_item_key(0);
}
#endif
#pragma pop

#ifdef __MWERKS__
/* tu file BattleSceneGetSupportModel */
#pragma push
#pragma force_active on
// the model of the supporting unit, "" without one
void BattleSceneGetSupportModel(void *RESULT, BattleScene800CB1F4 *SCENE) {
  extern void BattleSceneFindModel(void *RESULT, BattleScene800CB1F4 *SCENE, void *CLASS, void *PID, void *PERSON_MODEL);
  u8 CLASS[0xC];
  u32 ALLOCATOR1;
  u32 ALLOCATOR2;
  u32 ALLOCATOR3;

  if (PREVIEW_IS_OPEN != 0) {
    (*(void (*)(void *, void *, void *))&__ct__3StrFPCcRC5Alloc)(RESULT, lbl_80375B24->SIDES[2].MODEL, &ALLOCATOR1);
    return;
  }
  if (lbl_8033AEAC.sides[2].unit.CLASS == NULL) {
    (*(void (*)(void *, void *, void *))&__ct__3StrFPCcRC5Alloc)(RESULT, POOL(EMPTY), &ALLOCATOR2);
    return;
  }
  (*(void (*)(void *, void *, void *))&__ct__3StrFPCcRC5Alloc)(CLASS, *(void **)lbl_8033AEAC.sides[2].unit.CLASS, &ALLOCATOR3);
  BattleSceneFindModel(RESULT, SCENE, CLASS, &SCENE->SUPPORT_PID, &SCENE->SUPPORT_MODEL);
  (*(void (*)(void *, s32))&__dt__3StrFv)(CLASS, -1);
}
#pragma pop

/* tu file BattleSceneGetDefenderModel */
#pragma push
#pragma force_active on
// the model of the defender
void BattleSceneGetDefenderModel(void *RESULT, BattleScene800CB1F4 *SCENE) {
  extern void BattleSceneFindModel(void *RESULT, BattleScene800CB1F4 *SCENE, void *CLASS, void *PID, void *PERSON_MODEL);
  u8 CLASS[0x18];
  u8 ALLOCATOR1[4];
  u8 ALLOCATOR2[4];
  if (PREVIEW_IS_OPEN != 0) {
    (*(void (*)(void *, void *, void *))&__ct__3StrFPCcRC5Alloc)(RESULT, lbl_80375B24->SIDES[1].MODEL, ALLOCATOR1);
    return;
  }
  (*(void (*)(void *, void *, void *))&__ct__3StrFPCcRC5Alloc)(CLASS, *(void **)lbl_8033AEAC.sides[1].unit.CLASS, ALLOCATOR2);
  BattleSceneFindModel(RESULT, SCENE, CLASS, &SCENE->DEFENDER_PID, &SCENE->DEFENDER_MODEL);
  (*(void (*)(void *, s32))&__dt__3StrFv)(CLASS, -1);
}
#pragma pop

/* tu file BattleSceneGetAttackerModel */
#pragma push
typedef struct {
  u8 d[0x18];
} Obj_800CBE30;

#pragma force_active on
// the model of the attacker
void BattleSceneGetAttackerModel(Obj_800CBE30 *RESULT, BattleScene800CB1F4 *SCENE) {
  extern void BattleSceneFindModel(void *RESULT, BattleScene800CB1F4 *SCENE, void *CLASS, void *PID, void *PERSON_MODEL);
  Obj_800CBE30 CLASS;
  s32 ALLOCATOR1;
  s32 ALLOCATOR2;

  if (PREVIEW_IS_OPEN) {
    (*(void (*)(Obj_800CBE30 *, void *, void *))&__ct__3StrFPCcRC5Alloc)(RESULT, lbl_80375B24->SIDES[0].MODEL, &ALLOCATOR1);
    return;
  }
  (*(void (*)(Obj_800CBE30 *, void *, void *))&__ct__3StrFPCcRC5Alloc)(&CLASS, *(void **)lbl_8033AEAC.sides[0].unit.CLASS, &ALLOCATOR2);
  BattleSceneFindModel(RESULT, SCENE, &CLASS, &SCENE->ATTACKER_PID, &SCENE->ATTACKER_MODEL);
  (*(void (*)(Obj_800CBE30 *, s32))&__dt__3StrFv)(&CLASS, -1);
}
#pragma pop

#endif
/* tu file BattleSceneFindModel */
#pragma push
#pragma pool_strings on
#include "game/strraw.h"
#ifdef __MWERKS__
void *StrAssign(void *arg0, void *arg1, u32 arg2, u32 arg3);
#define cb_assign_string StrAssign
#else
#include "game/widget/str_assign.h"
static inline void cb_assign_string(void *DEST, const void *SOURCE, u32 POSITION, u32 COUNT) {
  StrAssign((StrBytes *)DEST, (const StrBytes *)SOURCE, POSITION, COUNT);
}
#endif
PORT_C_BEGIN
s32 StrCompare(const void *sv, u32 pos, u32 n1, const char *p, u32 n2);
PORT_C_END

static inline s32 compare_text(StrRaw *STRING, char *TEXT) {
  u32 LENGTH = strlen(TEXT);
  return StrCompare(STRING, 0, STRING->size, TEXT, LENGTH);
}
#define IS_EMPTY(STRING) (compare_text(STRING, POOL(EMPTY)) == 0)

#pragma opt_common_subs off
#ifdef __MWERKS__
static inline void assign(StrRaw *TARGET, void *SOURCE) {
  cb_assign_string(TARGET, SOURCE, 0, -1);
}

#pragma push
#pragma force_active on
// the model of a unit in the job list. the person's own entry comes first, then the one of the class with this person
// ("CLASS+PID"), then the class
void BattleSceneFindModel(void *RESULT, BattleScene800CB1F4 *SCENE, void *CLASS, void *PID, void *PERSON_MODEL) {

  extern u8 *StrTreeGetEntry();
  StrRaw KEY;
  StrRaw MODEL;
  StrRaw CLASS_PLUS;
  StrRaw CLASS_PLUS_PID;

  KEY.cap = 0;
  KEY.size = 0;
  KEY.data = 0;
  KEY.cap = 0;
  MODEL.cap = 0;
  MODEL.size = 0;
  MODEL.data = 0;
  MODEL.cap = 0;
  assign(&MODEL, (*(u8 *(*)(void *TREE, void *KEY))&StrTreeGetEntry)(&SCENE->MODEL_NAMES, PERSON_MODEL) + 0xC);
  if (!IS_EMPTY(&MODEL)) {
    StrCopy(RESULT, &MODEL);
    (*(void (*)(void *, s32))&__dt__3StrFv)(&MODEL, -1);
    (*(void (*)(void *, s32))&__dt__3StrFv)(&KEY, -1);
    return;
  }
  StrConcatChars(&CLASS_PLUS, CLASS, POOL(PLUS));
  StrConcat(&CLASS_PLUS_PID, &CLASS_PLUS, PID);
  cb_assign_string(&KEY, &CLASS_PLUS_PID, 0, -1);
  (*(void (*)(void *, s32))&__dt__3StrFv)(&CLASS_PLUS_PID, -1);
  (*(void (*)(void *, s32))&__dt__3StrFv)(&CLASS_PLUS, -1);
  assign(&MODEL, (*(u8 *(*)(void *TREE, void *KEY))&StrTreeGetEntry)(&SCENE->MODEL_NAMES, &KEY) + 0xC);
  if (!IS_EMPTY(&MODEL)) {
    StrCopy(RESULT, &MODEL);
    (*(void (*)(void *, s32))&__dt__3StrFv)(&MODEL, -1);
    (*(void (*)(void *, s32))&__dt__3StrFv)(&KEY, -1);
    return;
  }
  assign(&MODEL, (*(u8 *(*)(void *TREE, void *KEY))&StrTreeGetEntry)(&SCENE->MODEL_NAMES, CLASS) + 0xC);
  if (IS_EMPTY(&MODEL)) {
    ConsoleSetHidden(0);
  }
  StrCopy(RESULT, &MODEL);
  (*(void (*)(void *, s32))&__dt__3StrFv)(&MODEL, -1);
  (*(void (*)(void *, s32))&__dt__3StrFv)(&KEY, -1);
}
#pragma pop
#endif
#undef IS_EMPTY
#pragma pop

/* tu file StrConcat */
#pragma push
PORT_C_BEGIN
StrRaw *StrAppend(StrRaw *arg0, const StrRaw *arg1, u32 pos, u32 n);
PORT_C_END

#pragma force_active on
// the original calls this from another file, so keep the merged unit from inlining it
#pragma dont_inline on
// FIRST + SECOND
void StrConcat(StrRaw *RESULT, const StrRaw *FIRST, const StrRaw *SECOND) {
#ifdef __MWERKS__
  s32 TEXT;

  StrCopy(&TEXT, (void *)FIRST);
  StrCopy(RESULT, (void *)StrAppend((StrRaw *)&TEXT, SECOND, 0, -1));
  (*(M2C_UNK (*)(void *, s32))&__dt__3StrFv)(&TEXT, -1);
#else
  cb_copy_string(RESULT, FIRST);
  StrAppend(RESULT, SECOND, 0, -1);
#endif
}
#pragma pop

/* tu file StrConcatChars */
#pragma push
PORT_C_BEGIN
void *StrAppendChars(void *arg0, sptr arg1, u32 arg2);
PORT_C_END

#pragma force_active on
// the original calls this from another file, so keep the merged unit from inlining it
#pragma dont_inline on
// STRING + SUFFIX
void StrConcatChars(StrRaw *RESULT, const StrRaw *STRING, const char *SUFFIX) {
#ifdef __MWERKS__
  StrRaw TEXT;

  StrCopy(&TEXT, (void *)STRING);
  StrCopy(RESULT, (void *)StrAppendChars(&TEXT, (sptr)SUFFIX, strlen(SUFFIX)));
  (*(M2C_UNK (*)(void *, s32))&__dt__3StrFv)(&TEXT, -1);
#else
  cb_copy_string(RESULT, STRING);
  StrAppendChars(RESULT, (sptr)SUFFIX, strlen(SUFFIX));
#endif
}
#pragma pop

/* tu file BattleSceneReadPersons */
#pragma push
/* tu file BattleSceneReadPersons */
#pragma push
#pragma opt_common_subs off

#pragma pool_strings on
PORT_C_ENTRY char *UnitGetModelName(Battle8033AEACSide *SIDE);
#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
#endif
/* earlier strings of the real tu: only reproduces the pool offsets */

static inline void set_text(void *STRING, const char *TEXT) { StrAssignChars(STRING, (sptr)TEXT, strlen(TEXT)); }

#pragma force_active on
// the persons of the fight and their model names. the support side is there when a third unit strikes too
void BattleSceneReadPersons(BattleScene800CB1F4 *SCENE) {
#ifdef __MWERKS__
  Battle8033AEACSide *SUPPORT;
  set_text(&SCENE->ATTACKER_PID, *(char **)lbl_8033AEAC.sides[0].unit.PERSON);
  set_text(&SCENE->DEFENDER_PID, *(char **)lbl_8033AEAC.sides[1].unit.PERSON);
  set_text(&SCENE->ATTACKER_MODEL, UnitGetModelName(&lbl_8033AEAC.sides[0]));
  set_text(&SCENE->DEFENDER_MODEL, UnitGetModelName(&lbl_8033AEAC.sides[1]));
  SUPPORT = &lbl_8033AEAC.sides[2];
  if (SUPPORT->original != 0) {
    set_text(&SCENE->SUPPORT_PID, *(char **)lbl_8033AEAC.sides[2].unit.PERSON);
    set_text(&SCENE->SUPPORT_MODEL, UnitGetModelName(SUPPORT));
  } else {
    set_text(&SCENE->SUPPORT_PID, POOL(EMPTY));
    set_text(&SCENE->SUPPORT_MODEL, POOL(EMPTY));
  }
#else
  Battle8033AEACSide *ATTACKER = &lbl_8033AEAC.sides[0];
  Battle8033AEACSide *DEFENDER = &lbl_8033AEAC.sides[1];
  Battle8033AEACSide *SUPPORT = &lbl_8033AEAC.sides[2];
  set_text(&SCENE->ATTACKER_PID, reinterpret_cast<const char *>(ATTACKER->unit.PERSON->ID));
  set_text(&SCENE->DEFENDER_PID, reinterpret_cast<const char *>(DEFENDER->unit.PERSON->ID));
  set_text(&SCENE->ATTACKER_MODEL, UnitGetModelName(ATTACKER));
  set_text(&SCENE->DEFENDER_MODEL, UnitGetModelName(DEFENDER));
  if (SUPPORT->original != NULL) {
    set_text(&SCENE->SUPPORT_PID, reinterpret_cast<const char *>(SUPPORT->unit.PERSON->ID));
    set_text(&SCENE->SUPPORT_MODEL, UnitGetModelName(SUPPORT));
  } else {
    set_text(&SCENE->SUPPORT_PID, POOL(EMPTY));
    set_text(&SCENE->SUPPORT_MODEL, POOL(EMPTY));
  }
#endif
}
#pragma pop
#pragma pop

/* tu file BattleSceneLoadCameras */
#pragma push
#pragma cplusplus on
#pragma pool_strings on
#include "game/str.h"
#include "game/widget/texdb.h"

#ifdef __MWERKS__
struct Big { s32 V; u8 TAIL[28]; };
struct NameCC35C { char TEXT[32]; };
struct Db {
  u8 PAD[16];
  virtual void v0();
  virtual void v1();
  virtual s32 v2(const char *, char *);
};
struct Obj_800CC35C {
  u8 PAD[4];
  Db *LAYOUT;
  u8 PAD8[0x198 - 8];
  Str CAMERA_LIST;
};
extern "C" {
char *BattleWeaponGetMotionName(void *);

s32 CacheGetFlagsOrDisc(char *);
s32 TexDbSelectAny(void *arg0, s32 arg1);
Big TexDbFind(TTexDb *, const Str &);
s32 TexDbNextRow(void *arg0);
NameCC35C TexDbGetValue(TTexDb *);
void LayoutAddFile(Db *, const Str &);
void *TexDbDestroy(void *p, s16 flags);
}

#else
typedef BattleScene800CB1F4 Obj_800CC35C;
PORT_C_ENTRY s32 TexDbNextRow(void *OBJECT);
PORT_C_ENTRY s32 CacheGetFlagsOrDisc(char *PATH);
PORT_C_ENTRY CfgVal TexDbGetValue(Rec800C9A50 *DB);
static inline void append(Str *TARGET, const char *TEXT);
static inline void append(Str *TARGET, const Str &SOURCE) {
  StrAppendChars(TARGET, (sptr)SOURCE.p, SOURCE.a);
}
#endif

static inline const char *poolAt(u32 OFFSET) {
#ifdef __MWERKS__
  const char *MESSAGE = (const char *)lbl_802797A8;
  MESSAGE += OFFSET;
  return MESSAGE;
#else
  return STRING_AT_802797A8(OFFSET);
#endif
}

#ifdef __MWERKS__
struct DbCursor {
  TTexDb *DB;
  s32 INDEX;
  DbCursor(TTexDb *D) { DB = D; INDEX = 0; }
  bool more(s32 N) const { return INDEX < N; }
  void advance() { TexDbNextRow(DB); }
  void step() { INDEX++; }
};

static inline u8 same_text(const Str &A, const Str &B) {
  return A.a == B.a && StrCompare(&A, 0, A.a, B.p, B.a) == 0;
}

#pragma use_lmw_stmw on
// adds the camera animation xcam/MODEL/NAME.dbx to the layout, xcam/NAME.dbx for one that belongs to no model
extern "C" {
static inline void load_camera(Obj_800CC35C *SCENE, const Str &MODEL, const Str &NAME, const char *FOLDER) {

  Str PATH;
  s32 CAMERA;
  StrAssignChars(&PATH, (sptr)FOLDER, strlen(FOLDER));
  if (StrCompare(&MODEL, 0, MODEL.a, poolAt(POOL_EMPTY), strlen(poolAt(POOL_EMPTY))) != 0) {
    (*(Str *(*)(Str *, const Str &, u32, u32))&StrAppend)(&PATH, (*(Str (*)(const Str &, const char *))&StrConcatChars)(MODEL, poolAt(POOL_SLASH)), 0, -1);
  }
  (*(Str *(*)(Str *, const Str &, u32, u32))&StrAppend)(&PATH, NAME, 0, -1);
  StrAppendChars(&PATH, (sptr)poolAt(POOL_DBX), strlen(poolAt(POOL_DBX)));
  LayoutAddFile(SCENE->LAYOUT, PATH);
  if ((CAMERA = SCENE->LAYOUT->v2(poolAt(POOL_CAMERA_ANIMATION), StrChars(&NAME))) != 0) {
    CameraEditorAddAnimation(CAMERA_EDITOR_WINDOW, CAMERA);
  }
}
}

#endif

#pragma opt_common_subs off
extern "C" {
#pragma push
#pragma force_active on
// loads the camera animations of a model with the kind of weapon it holds. xcam/MODEL/MODEL_KIND.dbx lists them
#ifdef __MWERKS__
void BattleSceneLoadCameras(Obj_800CC35C *SCENE, const Str &MODEL, void *WEAPON) {

  Str PATH;
  Str WEAPON_KIND;
  TTexDb *LIST;

  if (WEAPON != NULL) {
    char *TEXT = BattleWeaponGetMotionName(PORT_CAST(Weapon8019B8E4 *, WEAPON));
    StrAssignChars(&WEAPON_KIND, (sptr)TEXT, strlen(TEXT));
  } else {
    StrAssignChars(&WEAPON_KIND, (sptr)poolAt(POOL_NO), strlen(poolAt(POOL_NO)));
  }
  (*(Str *(*)(Str *, const Str &, u32, u32))&StrAssign)(&PATH, (*(Str (*)(const Str &, const char *))&StrConcatChars)((*(Str (*)(const Str &, const Str &))&StrConcat)((*(Str (*)(const Str &, const char *))&StrConcatChars)((*(Str (*)(const Str &, const Str &))&StrConcat)((*(Str (*)(const Str &, const char *))&StrConcatChars)((*(Str (*)(const char *, const Str &))&StrConcatToChars)(poolAt(POOL_XCAM), MODEL), poolAt(POOL_SLASH)), MODEL), poolAt(POOL_UNDERSCORE)), WEAPON_KIND), poolAt(POOL_DBX)), 0, -1);
  if (same_text(PATH, SCENE->CAMERA_LIST)) return;
  (*(Str *(*)(Str *, const Str &, u32, u32))&StrAssign)(&SCENE->CAMERA_LIST, PATH, 0, -1);
  if ((u16)CacheGetFlagsOrDisc(StrChars(&PATH)) == 0x8000) return;
  LIST = new TTexDb(PATH, Str(poolAt(POOL_TEXT)));
  TexDbSelectAny(LIST, 0);
  s32 COUNT = TexDbFind(LIST, Str(poolAt(POOL_NUM))).V;
  DbCursor CURSOR(LIST);
  for (; CURSOR.more(COUNT); CURSOR.step()) {
    CURSOR.advance();
    {
      const NameCC35C &ENTRY = TexDbGetValue(LIST);
      const char *TEXT = ENTRY.TEXT;
      StrAssignChars(&PATH, (sptr)TEXT, strlen(TEXT));
    }
    load_camera(SCENE, MODEL, PATH, poolAt(POOL_XCAM));
  }
  TexDbDestroy(LIST, 1);
}
#else
void BattleSceneLoadCameras(Obj_800CC35C *SCENE, const Str &MODEL, void *WEAPON) {
  const char *WEAPON_KIND = WEAPON != NULL
    ? BattleWeaponGetMotionName(static_cast<Weapon8019B8E4 *>(WEAPON))
    : poolAt(POOL_NO);
  Str PATH(poolAt(POOL_XCAM));
  append(&PATH, MODEL);
  append(&PATH, poolAt(POOL_SLASH));
  append(&PATH, MODEL);
  append(&PATH, poolAt(POOL_UNDERSCORE));
  append(&PATH, WEAPON_KIND);
  append(&PATH, poolAt(POOL_DBX));
  if (PATH.a == SCENE->CAMERA_LIST.size &&
      StrCompare(&PATH, 0, PATH.a, SCENE->CAMERA_LIST.data, SCENE->CAMERA_LIST.size) == 0) {
    return;
  }
  StrAssignChars(&SCENE->CAMERA_LIST, (sptr)PATH.p, PATH.a);
  if ((u16)CacheGetFlagsOrDisc(PATH.p) == 0x8000) return;

  Rec800C9A50 LIST;
  port_texdb_init(&LIST, PATH.p);
  const s32 COUNT = port_texdb_value(&LIST, poolAt(POOL_NUM)).i;
  for (s32 i = 0; i < COUNT; ++i) {
    TexDbNextRow(&LIST);
    const CfgVal ENTRY = TexDbGetValue(&LIST);
    Str RESOURCE(poolAt(POOL_XCAM));
    if (StrCompare(&MODEL, 0, MODEL.a, poolAt(POOL_EMPTY), strlen(poolAt(POOL_EMPTY))) != 0) {
      append(&RESOURCE, MODEL);
      append(&RESOURCE, poolAt(POOL_SLASH));
    }
    append(&RESOURCE, ENTRY.s);
    append(&RESOURCE, poolAt(POOL_DBX));
    const StrRaw VIEW = {RESOURCE.a, RESOURCE.b, RESOURCE.p};
    LayoutAddFile(SCENE->LAYOUT, &VIEW);
    Widget800DFFEC *CAMERA = SCENE->LAYOUT->v2(poolAt(POOL_CAMERA_ANIMATION), ENTRY.s);
    if (CAMERA != NULL) CameraEditorAddAnimation(CAMERA_EDITOR_WINDOW, (sptr)CAMERA);
  }
  port_texdb_release(&LIST);
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file StrConcatToChars */
#pragma push
#pragma force_active on
// the original calls this from another file, so keep the merged unit from inlining it
#pragma dont_inline on
// PREFIX + STRING
void StrConcatToChars(StrRaw *RESULT, const char *PREFIX, const StrRaw *STRING) {
#ifdef __MWERKS__
  s32 TEXT;
  s32 ALLOCATOR;

  (*(M2C_UNK (*)(void *, const char *, void *))&__ct__3StrFPCcRC5Alloc)(&TEXT, PREFIX, &ALLOCATOR);
  StrCopy(RESULT, (void *)StrAppend((StrRaw *)&TEXT, STRING, 0, -1));
  (*(M2C_UNK (*)(void *, s32))&__dt__3StrFv)(&TEXT, -1);
#else
  port_str_init(RESULT, PREFIX);
  StrAppend(RESULT, STRING, 0, -1);
#endif
}
#pragma pop

/* tu file BattleSceneLoadCamera */
#pragma push
#pragma cplusplus on

extern "C" {
static inline s32 compare_text_n(StrRaw *STRING, const char *TEXT, u32 LENGTH) {
  return StrCompare(STRING, 0, STRING->size, TEXT, LENGTH);
}
}

#pragma opt_common_subs off
extern "C" {
#pragma push
#pragma force_active on
// adds the camera animation xcam/NAME.dbx to the layout, xcam/MODEL/NAME.dbx when it belongs to a model
void BattleSceneLoadCamera(u8 *OWNER, StrRaw *NAME, StrRaw *MODEL) {

  StrRaw PATH_TEXT;
  StrRaw FOLDER;

  void *CAMERA;

  PATH_TEXT.cap = 0;
  PATH_TEXT.size = 0;
  PATH_TEXT.data = 0;
  PATH_TEXT.cap = 0;
  StrAssignChars(&PATH_TEXT, (sptr)(POOL(XCAM)), strlen(POOL(XCAM)));
  if (compare_text_n(MODEL, POOL(EMPTY), strlen(POOL(EMPTY))) != 0) {
    StrConcatChars(&FOLDER, MODEL, POOL(SLASH));
    StrAppend(&PATH_TEXT, &FOLDER, 0, -1);
    (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(&FOLDER, -1);
  }
  StrAppend(&PATH_TEXT, NAME, 0, -1);
  StrAppendChars(&PATH_TEXT, (sptr)(POOL(DBX)), strlen(POOL(DBX)));
#ifdef __MWERKS__
  (*(void (*)(Layout800E8D50 *, StrRaw *))&LayoutAddFile)(((BattleScene800CB1F4 *)OWNER)->LAYOUT, &PATH_TEXT);
  CAMERA = ((BattleScene800CB1F4 *)OWNER)->LAYOUT->v2(POOL(CAMERA_ANIMATION), StrChars(NAME));
#else
  const StrRaw PATH = PATH_TEXT;
  Layout800E8D50 *LAYOUT = static_cast<BattleScene800CB1F4 *>(static_cast<void *>(OWNER))->LAYOUT;
  LayoutAddFile(LAYOUT, &PATH);
  CAMERA = LAYOUT->v2(POOL(CAMERA_ANIMATION), StrChars(NAME));
#endif
  if (CAMERA != NULL) {
    CameraEditorAddAnimation(CAMERA_EDITOR_WINDOW, (sptr)CAMERA);
  }
  (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(&PATH_TEXT, -1);
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file BattleSceneReadJobList */
#pragma push
/* tu file BattleSceneReadJobList */
#pragma push
#pragma opt_loop_invariants off

#pragma cplusplus on

#include "game/widget/name_ext.h"
#ifdef PORT_GAME_SDK
extern "C" char *strncpy(char *, const char *, u32);
#endif
inline Name::Name(const char *t) {
  strncpy(s, t, 0x20);
}
extern "C" {
#ifdef __MWERKS__
void TexDbSetFilter(void *arg0, const Str &arg1, Name arg2);
#else
void TexDbSetFilter(Rec800C9A50 *DB, StrRaw *NAME, CfgVal KEY);
#endif
#ifdef __MWERKS__
Str TexDbGetName(void *arg1);
#endif

typedef struct { StrRaw key; StrRaw val; } Pair;
void *__nw__FUl(u32);
#ifdef PORT_GAME_SDK
char *strncpy(char *, const char *, u32);
#endif
}

#define STR_INIT(s) \
  (s).cap = 0; \
  (s).size = 0; \
  (s).data = 0; \
  (s).cap = 0;

#pragma use_lmw_stmw on
#pragma pool_strings on
/* earlier strings of the real tu: only reproduces the pool offsets */

#pragma opt_common_subs off
extern "C" {
#ifdef __MWERKS__
static inline void copy_text(StrRaw *TARGET, StrRaw *SOURCE) {
  (*(void (*)(StrRaw *dst, const Str &src, u32 pos, u32 n))&StrAssign)(TARGET, *(Str *)SOURCE, 0, -1);
}
#endif
}

#pragma force_active on
extern "C" {
// reads the job list, the model of each class. a row "PID=MODEL" under a class is kept for that person in the class, with the key
// "CLASS+PID"
#ifdef __MWERKS__
void BattleSceneReadJobList(BattleScene800CB1F4 *SCENE, const char *PATH) {
  extern Pair *StrTreeGetEntry();
  StrRaw KEY;
  StrRaw MODEL;
  TTexDb *LIST;
  char *TEXT;
  u32 SPLIT;

  LIST = new TTexDb(Str(PATH), Str(POOL(TEXT)));
  STR_INIT(KEY)
  STR_INIT(MODEL)
  TexDbSetFilter(LIST, Str(POOL(CLASS)), Name(POOL(JOB_LIST)));
  while ((u8)TexDbNextRow(LIST)) {
    (*(void (*)(StrRaw *dst, const Str &src, u32 pos, u32 n))&StrAssign)(&KEY, TexDbGetName(LIST), 0, -1);
    TEXT = (*(Name (*)(void *arg1))&TexDbGetValue)(LIST).s;
    StrAssignChars(&MODEL, (sptr)TEXT, strlen(TEXT));
    SPLIT = (*(u32 (*)(StrRaw *s, const char *p, u32 pos, u32 n))&StrFindChars)(&MODEL, POOL(EQUALS), 0, strlen(POOL(EQUALS)));
    if (SPLIT != -1) {
      (*(void (*)(StrRaw *dst, const Str &src, u32 pos, u32 n))&StrAppend)(&KEY, (*(Str (*)(const char *a, const Str &b))&StrConcatToChars)(POOL(PLUS), (*(Str (*)(StrRaw *s, u32 pos, u32 n))&StrSubstring)(&MODEL, 0, SPLIT)), 0, -1);
      (*(void (*)(StrRaw *dst, const Str &src, u32 pos, u32 n))&StrAssign)(&MODEL, (*(Str (*)(StrRaw *s, u32 pos, u32 n))&StrSubstring)(&MODEL, SPLIT + 1, 4), 0, -1);
    }
    copy_text(&(*(Pair *(*)(void *map, StrRaw *key))&StrTreeGetEntry)(&SCENE->MODEL_NAMES, &KEY)->val, &MODEL);
  }
  TexDbDestroy(LIST, 1);
  (*(void (*)(StrRaw *arg0, s16 arg1))&__dt__3StrFv)(&MODEL, -1);
  (*(void (*)(StrRaw *arg0, s16 arg1))&__dt__3StrFv)(&KEY, -1);
}
#else
// goes to a section of a list, the rows with this class
static void select_battle_section(Rec800C9A50 *DB, const char *SECTION) {
  const char *CLASS = POOL(CLASS);
  StrRaw NAME;
  port_str_init(&NAME, CLASS);
  CfgVal KEY = {};
  strncpy(KEY.s, SECTION, sizeof(KEY.s) - 1);
  TexDbSetFilter(DB, &NAME, KEY);
  port_str_destroy(&NAME, -1);
}

void BattleSceneReadJobList(BattleScene800CB1F4 *SCENE, const char *PATH) {
  Rec800C9A50 DB;
  port_texdb_init(&DB, PATH);
  select_battle_section(&DB, POOL(JOB_LIST));
  while (TexDbNextRow(&DB)) {
    const Rec800C9A50Row *ROW = &DB.CUR->ROWS[DB.SUB];
    StrRaw KEY;
    StrRaw MODEL;
    port_str_init(&KEY, ROW->NAME);
    port_str_init(&MODEL, ROW->INFO.s);
    const char *EQUALS = POOL(EQUALS);
    const s32 SPLIT = StrFindChars(&MODEL, EQUALS, 0, strlen(EQUALS));
    if (SPLIT >= 0) {
      StrRaw PID;
      StrRaw PLUS_PID;
      StrRaw AFTER;
      StrSubstring(&PID, &MODEL, 0, SPLIT);
      port_str_init(&PLUS_PID, POOL(PLUS));
      StrAppend(&PLUS_PID, &PID, 0, (u32)-1);
      StrAppend(&KEY, &PLUS_PID, 0, (u32)-1);
      StrSubstring(&AFTER, &MODEL, SPLIT + 1, 4);
      port_str_destroy(&MODEL, -1);
      MODEL = AFTER;
      port_str_destroy(&PLUS_PID, -1);
      port_str_destroy(&PID, -1);
    }
    port_str_assign(&StrTreeGetEntry(&SCENE->MODEL_NAMES, &KEY)->VALUE, &MODEL);
    port_str_destroy(&MODEL, -1);
    port_str_destroy(&KEY, -1);
  }
  port_texdb_release(&DB);
}
#endif
#pragma force_active off
}
#pragma pop
#pragma pop

/* tu file BattleSceneLoadSky */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

struct Str;
struct Terrain80167050;
extern "C" {
void *ModelCreate(void *p, void *mgr, const Str &a, Str *b);
void ModelAddMotion(void *p, const Str &a, Str *b);
#ifdef __MWERKS__
void *ActorWidgetCreateNamed(void *p, void *mgr, const Str &a, const Str &b, const Str &c, const Str &d);
#else

#endif
#ifdef __MWERKS__
void ActorWidgetStartMotion(void *p, const char *name, u8 loop, u8 keep, u8 blend, s32 arg5, f32 speed);
#endif
void ActorWidgetSetNoMist(void *p);
void ActorWidgetSetBrighter(void *p);
void *MapGetCurrent(void);
}

#ifdef __MWERKS__

struct Mdl {
  u8 pad[0x40];
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
  virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
  virtual void v10();
  virtual void v11(f32 x, f32 y, f32 z);
};

#endif

static inline void set_text__22(Str *STRING, const char *TEXT) {
  StrAssignChars(STRING, (sptr)TEXT, strlen(TEXT));
}

static inline void append(Str *STRING, const char *TEXT) {
  StrAppendChars(STRING, (sptr)TEXT, strlen(TEXT));
}

#pragma opt_common_subs off
#pragma force_active on
// the sky behind the terrain, zbg/NAME/NAME as an animated model. rooms have none, and the map draws it as its background too
extern "C" void BattleSceneLoadSky(BattleScene800CB1F4 *SCENE, s32 SKY) {
  Str SKY_NAME;
  Str PATH;
  Str UNUSED;
  void *SKY_MODEL;
#ifdef __MWERKS__
  Mdl *ACTOR;
  Obj8037554C *MAP;

  if (SCENE->TERRAIN != NULL && TerrainIsRoom(SCENE->TERRAIN) != 0) {
    return;
  }
  if (PREVIEW_IS_OPEN != 0) {
    cb_assign_string(&SKY_NAME, &SCENE->SKY_NAMES.DATA[SKY], 0, -1);
  } else {
    set_text__22(&SKY_NAME, lbl_8033AEAC.name2);
  }
  SCENE->LAYOUT->v6(POOL(ACTOR), POOL(SKY0));
  SCENE->LAYOUT->v6(POOL(MODEL), POOL(SKY));
#else
  Layout800E8D50 *LAYOUT = SCENE->LAYOUT;
  if (SCENE->TERRAIN != NULL && TerrainIsRoom(SCENE->TERRAIN) != 0) {
    return;
  }
  if (PREVIEW_IS_OPEN != 0) {
    cb_assign_string(&SKY_NAME, &SCENE->SKY_NAMES.DATA[SKY], 0, -1);
  } else {
    // a zero sky word selects a missing resource and the cache completes with an empty block
    set_text__22(&SKY_NAME, lbl_8033AEAC.name2 != NULL ? lbl_8033AEAC.name2 : "");
  }
  LAYOUT->v6(POOL(ACTOR), POOL(SKY0));
  LAYOUT->v6(POOL(MODEL), POOL(SKY));
#endif
  set_text__22(&PATH, POOL(ZBG));
  StrAppend((StrRaw *)&PATH, (const StrRaw *)&SKY_NAME, 0, -1);
  append(&PATH, POOL(SLASH));
  StrAppend((StrRaw *)&PATH, (const StrRaw *)&SKY_NAME, 0, -1);
#ifdef __MWERKS__
  (SKY_MODEL = (*(void *(*)(u32 size))&__nw__FUl)(sizeof(Widget800DE674))) ? (void)(SKY_MODEL = ModelCreate(SKY_MODEL, SCENE->LAYOUT, Str(POOL(SKY)), &PATH)) : (void)0;
  ModelAddMotion(SKY_MODEL, Str(POOL(ANIME)), &PATH);
#else
  SKY_MODEL = __nw__FUl(sizeof(Widget800DE674));
  if (SKY_MODEL != NULL) {
    const Str NAME(POOL(SKY));
    const Str ANIMATION(POOL(ANIME));
    SKY_MODEL = ModelCreate(SKY_MODEL, LAYOUT, NAME, &PATH);
    ModelAddMotion(SKY_MODEL, ANIMATION, &PATH);
  }
#endif
#ifdef __MWERKS__
  SCENE->LAYOUT->v5(SKY_MODEL);
#else
  LAYOUT->v5(static_cast<Widget800DE674 *>(SKY_MODEL));
#endif
#ifdef __MWERKS__
  (ACTOR = (Mdl *)(*(void *(*)(u32 size))&__nw__FUl)(sizeof(Actor800E68A4))) ? (void)(ACTOR = (Mdl *)ActorWidgetCreateNamed(ACTOR, SCENE->LAYOUT, Str(POOL(ACTOR)), Str(POOL(SKY0)), Str(POOL(SKY)), Str(POOL(DEFAULT)))) : (void)0;
  ACTOR->v11(lbl_80376528->SKY_SCALE_X, lbl_80376528->SKY_SCALE_Y, lbl_80376528->SKY_SCALE_Z);
  ActorWidgetStartMotion(ACTOR, POOL(ANIME), 1, 0, 0, 10, lbl_80376528->SKY_ANIM_SPEED);
  ActorWidgetSetNoMist(ACTOR);
  ActorWidgetSetBrighter(ACTOR);
  SCENE->LAYOUT->v5(ACTOR);
  MAP = (Obj8037554C *)MapGetCurrent();
  if (MAP != NULL) {
    MAP->BACKGROUND = ActorWidgetGetNode(ACTOR);
  }
#else
  Actor800E68A4 *ACTOR = static_cast<Actor800E68A4 *>(__nw__FUl(sizeof(Actor800E68A4)));
  if (ACTOR == NULL) return;
  StrRaw CLASS, NAME, MODEL, LAYER;
  port_str_init(&CLASS, POOL(ACTOR));
  port_str_init(&NAME, POOL(SKY0));
  port_str_init(&MODEL, POOL(SKY));
  port_str_init(&LAYER, POOL(DEFAULT));
  ActorWidgetCreateNamed(ACTOR, LAYOUT, &CLASS, &NAME, &MODEL, &LAYER);
  port_str_destroy(&LAYER, -1);
  port_str_destroy(&MODEL, -1);
  port_str_destroy(&NAME, -1);
  port_str_destroy(&CLASS, -1);
  ACTOR->v11(lbl_80376528->SKY_SCALE_X, lbl_80376528->SKY_SCALE_Y, lbl_80376528->SKY_SCALE_Z);
  port_actor_initial_motion(ACTOR, POOL(ANIME), lbl_80376528->SKY_ANIM_SPEED, 1);
  if (ACTOR->NODE != NULL) ACTOR->NODE->flags |= 0x01040000;
  LAYOUT->v5(ACTOR);
  Obj8037554C *MAP = static_cast<Obj8037554C *>(MapGetCurrent());
  if (MAP != NULL) MAP->BACKGROUND = ACTOR->NODE;
#endif
}
#pragma pop

/* tu file BattleSceneLoadTerrain */
#pragma push
/* tu file BattleSceneLoadTerrain */
#pragma push
#pragma cplusplus on

struct Alloc_800CD048 {
  u8 x;
};

#include "game/alloc.h"
// base of TStr, a c++ base needs a record parsed in c++ mode
struct Str_800CD048 {
  u32 SIZE;
  u32 CAP;
  u8 *DATA;
};
struct TStr : Str_800CD048 {
  TStr(const char *s, const Alloc &a = Alloc()) { (*(void (*)(Str_800CD048 *, const char *, Alloc_800CD048 *))&__ct__3StrFPCcRC5Alloc)(this, s, (Alloc_800CD048 *)&a); }
  ~TStr() { (*(void (*)(Str_800CD048 *, s32))&__dt__3StrFv)(this, -1); }
};
#include "game/battle/ui_ifaces.h"
#ifdef __MWERKS__
typedef UiCam BattleCamera;
#else
typedef Widget800E9CB0 BattleCamera;
#endif

extern "C" {
#ifdef __MWERKS__
Terrain80167050 *TerrainNew(void *, Layout800E8D50 *, const Str_800CD048 &, StrRaw *);
#endif

}

#pragma opt_common_subs off
#pragma force_active on
extern "C" {
// the terrain, the folder zbg/NAME. without its bf.cmp on the disc there is none
void BattleSceneLoadTerrain(BattleScene800CB1F4 *SCENE, StrRaw *NAME) {

  StrRaw FOLDER;
  StrRaw FILE_PATH;
  StrRaw TEXT;
  void *OBJECT;

  FOLDER.cap = 0;
  FOLDER.size = 0;
  FOLDER.data = 0;
  FOLDER.cap = 0;
  FILE_PATH.cap = 0;
  FILE_PATH.size = 0;
  FILE_PATH.data = 0;
  FILE_PATH.cap = 0;
  SCENE->LAYOUT->v6(POOL(BATTLE_TERRAIN), POOL(BG));
  StrAssignChars(&FOLDER, (sptr)(POOL(ZBG)), strlen(POOL(ZBG)));
  StrAppend(&FOLDER, NAME, 0, -1);
  StrAppendChars(&FOLDER, (sptr)(POOL(SLASH)), strlen(POOL(SLASH)));
  StrConcatChars(&TEXT, &FOLDER, POOL(BF_CMP));
  cb_assign_string(&FILE_PATH, &TEXT, 0, -1);
  (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(&TEXT, -1);
#ifdef __MWERKS__
  if ((u16)CacheGetFlagsOrDisc(StrChars(&FILE_PATH)) == 0x8000) {
#else
  if ((u16)CacheGetFlagsOrDisc(port_str_data(FILE_PATH.data)) == 0x8000) {
#endif
    SCENE->TERRAIN = 0;
    ConsoleSetHidden(0);
    (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(&FILE_PATH, -1);
    (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(&FOLDER, -1);
    return;
  }
#ifdef __MWERKS__
  SCENE->TERRAIN = (Terrain80167050 *)((OBJECT = __nw__FUl(sizeof(Terrain80167050))) ? (void)(OBJECT = TerrainNew(OBJECT, SCENE->LAYOUT, TStr(POOL(BG)), &FOLDER)) : (void)0, OBJECT);
  SCENE->LAYOUT->v5(SCENE->TERRAIN);
#else
  Terrain80167050 *STORAGE = static_cast<Terrain80167050 *>(__nw__FUl(sizeof(Terrain80167050)));
  SCENE->TERRAIN = NULL;
  if (STORAGE != NULL) {
    const char *KIND = POOL(BG);
    const u32 LENGTH = strlen(KIND);
    const StrRaw LABEL = {LENGTH, LENGTH, const_cast<char *>(KIND)};
    Str PATH(FOLDER.data);
    SCENE->TERRAIN = TerrainNew(STORAGE, SCENE->LAYOUT, &LABEL, &PATH);
  }
  SCENE->LAYOUT->v5(SCENE->TERRAIN);
#endif
  (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(&FILE_PATH, -1);
  (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(&FOLDER, -1);
}
#pragma force_active off
}
#pragma pop
#pragma pop

/* tu file BattleSceneReadSkillList */
#pragma push
#pragma cplusplus on

#define STR_INIT(s) \
  (s).cap = 0; \
  (s).size = 0; \
  (s).data = 0; \
  (s).cap = 0;

#pragma use_lmw_stmw on
extern "C" {
#pragma push
#pragma force_active on
// reads the effect of each skill, in the order of SceneSkill
#ifdef __MWERKS__
void BattleSceneReadSkillList(BattleScene800CB1F4 *SCENE, const char *PATH) {
  StrRaw NAME;
  TTexDb *LIST;
  char *TEXT;

  LIST = new TTexDb(Str(PATH), Str(POOL(TEXT)));
  STR_INIT(NAME)
  TexDbSetFilter(LIST, Str(POOL(CLASS)), Name(POOL(SKILL_LIST)));
  while ((u8)TexDbNextRow(LIST)) {
    TEXT = (*(Name (*)(void *arg1))&TexDbGetValue)(LIST).s;
    StrAssignChars(&NAME, (sptr)TEXT, strlen(TEXT));
    StrVectorInsert(&SCENE->SKILL_EFFECTS, SCENE->SKILL_EFFECTS.DATA + SCENE->SKILL_EFFECTS.SIZE, 1, &NAME);
  }
  TexDbDestroy(LIST, 1);
  (*(void (*)(StrRaw *arg0, s16 arg1))&__dt__3StrFv)(&NAME, -1);
}
#else
// adds the names in a section of a list
static void read_battle_names(Rec800C9A50 *DB, VecStr800CA9F0 *NAMES, const char *SECTION) {
  select_battle_section(DB, SECTION);
  while (TexDbNextRow(DB)) {
    StrRaw NAME;
    port_str_init(&NAME, DB->CUR->ROWS[DB->SUB].INFO.s);
    StrRaw *END = NAMES->DATA == NULL ? NULL : NAMES->DATA + NAMES->SIZE;
    StrVectorInsert(NAMES, END, 1, &NAME);
    port_str_destroy(&NAME, -1);
  }
}

void BattleSceneReadSkillList(BattleScene800CB1F4 *SCENE, const char *PATH) {
  Rec800C9A50 DB;
  port_texdb_init(&DB, PATH);
  read_battle_names(&DB, &SCENE->SKILL_EFFECTS, POOL(SKILL_LIST));
  port_texdb_release(&DB);
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file BattleSceneReadTerrainAndSkyList */
#pragma push
#pragma cplusplus on

#define STR_INIT(s) \
  (s).cap = 0; \
  (s).size = 0; \
  (s).data = 0; \
  (s).cap = 0;

#pragma use_lmw_stmw on
#pragma opt_common_subs off
extern "C" {
#pragma push
#pragma force_active on
// reads the names of the terrain models and of the skies
#ifdef __MWERKS__
void BattleSceneReadTerrainAndSkyList(BattleScene800CB1F4 *SCENE, const char *PATH) {
  StrRaw LABEL;
  StrRaw NAME;
  TTexDb *LIST;
  char *TEXT;

  LIST = new TTexDb(Str(PATH), Str(POOL(TEXT)));
  STR_INIT(LABEL)
  STR_INIT(NAME)
  TexDbSetFilter(LIST, Str(POOL(CLASS)), Name(POOL(TERRAIN_LIST)));
  while ((u8)TexDbNextRow(LIST)) {
    (*(void (*)(StrRaw *dst, const Str &src, u32 pos, u32 n))&StrAssign)(&LABEL, TexDbGetName(LIST), 0, -1);
    TEXT = (*(Name (*)(void *arg1))&TexDbGetValue)(LIST).s;
    StrAssignChars(&NAME, (sptr)TEXT, strlen(TEXT));
    StrVectorInsert(&SCENE->TERRAIN_NAMES, SCENE->TERRAIN_NAMES.DATA + SCENE->TERRAIN_NAMES.SIZE, 1, &NAME);
  }
  TexDbSetFilter(LIST, Str(POOL(CLASS)), Name(POOL(SKY_LIST)));
  while ((u8)TexDbNextRow(LIST)) {
    (*(void (*)(StrRaw *dst, const Str &src, u32 pos, u32 n))&StrAssign)(&LABEL, TexDbGetName(LIST), 0, -1);
    TEXT = (*(Name (*)(void *arg1))&TexDbGetValue)(LIST).s;
    StrAssignChars(&NAME, (sptr)TEXT, strlen(TEXT));
    StrVectorInsert(&SCENE->SKY_NAMES, SCENE->SKY_NAMES.DATA + SCENE->SKY_NAMES.SIZE, 1, &NAME);
  }
  TexDbDestroy(LIST, 1);
  (*(void (*)(StrRaw *arg0, s16 arg1))&__dt__3StrFv)(&NAME, -1);
  (*(void (*)(StrRaw *arg0, s16 arg1))&__dt__3StrFv)(&LABEL, -1);
}
#else
void BattleSceneReadTerrainAndSkyList(BattleScene800CB1F4 *SCENE, const char *PATH) {
  Rec800C9A50 DB;
  port_texdb_init(&DB, PATH);
  read_battle_names(&DB, &SCENE->TERRAIN_NAMES, POOL(TERRAIN_LIST));
  read_battle_names(&DB, &SCENE->SKY_NAMES, POOL(SKY_LIST));
  port_texdb_release(&DB);
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file BattleSceneLoadWeapon */
#pragma push
#pragma cplusplus on

extern "C" {
typedef struct { u8 x[4]; } Alloc800CD720;

void WidgetSetName(Widget800DFFEC *arg0, const StrRaw *arg1);
void ActorWidgetSetDepthFirst(void *);
void ActorWidgetSetExtraLights(void *);
void ActorWidgetSetPictureAlpha(void *, s32);
void ActorWidgetAddShadow(void *);
void ActorWidgetSetLit(void *);
s32 BattleWeaponGetType(void *arg0);
#ifdef __MWERKS__
void BattleWeaponGetName(void *arg0, sptr arg1);
#endif

static inline s32 compare_text__26(const StrRaw *STRING, const char *TEXT) {
  u32 LENGTH = strlen(TEXT);
  return StrCompare(STRING, 0, STRING->size, TEXT, LENGTH);
}
static inline void set_text__26(StrRaw *STRING, const char *TEXT) {
  StrAssignChars(STRING, (sptr)TEXT, strlen(TEXT));
}
static inline void append__26(StrRaw *STRING, const char *TEXT) {
  StrAppendChars(STRING, (sptr)TEXT, strlen(TEXT));
}
static inline void clear_text(StrRaw *STRING) {
  STRING->cap = 0;
  STRING->size = 0;
  STRING->data = 0;
  STRING->cap = 0;
}
}

// xcam/MODEL/cam.cmp, the packed camera animations of a model, NULL when the disc has none
extern "C" {
static inline void *load_camera_pack(StrRaw *MODEL) {

  StrRaw PATH;
  StrRaw FOLDER;
  StrRaw TEXT;
  void *PACK;

  clear_text(&PATH);
  StrConcatToChars(&FOLDER, POOL(XCAM), MODEL);
  StrConcatChars(&TEXT, &FOLDER, POOL(CAM_CMP));
  cb_assign_string(&PATH, &TEXT, 0, -1);
  (*(void (*)(StrRaw *s, s32 arg1))&__dt__3StrFv)(&TEXT, -1);
  (*(void (*)(StrRaw *s, s32 arg1))&__dt__3StrFv)(&FOLDER, -1);
  if ((u16)CacheGetFlagsOrDisc(StrChars(&PATH)) != 0x8000) {
    PACK = CacheLoadWithFlags(StrChars(&PATH), 8);
    (*(void (*)(StrRaw *s, s32 arg1))&__dt__3StrFv)(&PATH, -1);
    return PACK;
  }
  DebugPrint(POOL(LOG_NO_FILE), StrChars(&PATH));
  (*(void (*)(StrRaw *s, s32 arg1))&__dt__3StrFv)(&PATH, -1);
  return 0;
}
}

// as BattleSceneLoadCamera
extern "C" {
static inline void load_camera__26(BattleScene800CB1F4 *SCENE, StrRaw *NAME, StrRaw *MODEL) {

  StrRaw PATH;
  StrRaw FOLDER;
  void *CAMERA;

  clear_text(&PATH);
  set_text__26(&PATH, POOL(XCAM));
  if (compare_text__26(MODEL, POOL(EMPTY)) != 0) {
    StrConcatChars(&FOLDER, MODEL, POOL(SLASH));
    StrAppend(&PATH, &FOLDER, 0, -1);
    (*(void (*)(StrRaw *s, s32 arg1))&__dt__3StrFv)(&FOLDER, -1);
  }
  StrAppend(&PATH, NAME, 0, -1);
  append__26(&PATH, POOL(DBX));
#ifdef __MWERKS__
  (*(void (*)(Layout800E8D50 *arg0, StrRaw *arg1))&LayoutAddFile)(SCENE->LAYOUT, &PATH);
  CAMERA = SCENE->LAYOUT->v2(POOL(CAMERA_ANIMATION), StrChars(NAME));
#else
  Layout800E8D50 *LAYOUT = SCENE->LAYOUT;
  LayoutAddFile(LAYOUT, &PATH);
  CAMERA = LAYOUT->v2(POOL(CAMERA_ANIMATION), StrChars(NAME));
#endif
  if (CAMERA) CameraEditorAddAnimation(CAMERA_EDITOR_WINDOW, (sptr)CAMERA);
  (*(void (*)(StrRaw *s, s32 arg1))&__dt__3StrFv)(&PATH, -1);
}
}

#pragma opt_common_subs off
extern "C" {
#pragma push
#pragma force_active on
// makes the model of a weapon from xwp/KEY.dbx and names it NAME in the layout. magic also gets its two camera animations, for
// the start and for the hit. returns NULL for a side without a weapon
void *BattleSceneLoadWeapon(BattleScene800CB1F4 *SCENE, char *KEY, char *NAME, uptr SLOT) {

  StrRaw PATH;
  StrRaw KEY_TEXT;
  StrRaw NAME_TEXT;
  StrRaw MAGIC;
  StrRaw WEAPON_NAME1;
  StrRaw CAMERA_NAME1;
  StrRaw FOLDER1;
  StrRaw WEAPON_NAME2;
  StrRaw CAMERA_NAME2;
  StrRaw FOLDER2;
  Alloc800CD720 ALLOCATOR1;
  Alloc800CD720 ALLOCATOR2;
  Alloc800CD720 ALLOCATOR3;
  Alloc800CD720 ALLOCATOR4;
  Alloc800CD720 ALLOCATOR5;
  void *WEAPON;

  clear_text(&PATH);
  if (KEY == NULL) {
    (*(void (*)(StrRaw *s, s32 arg1))&__dt__3StrFv)(&PATH, -1);
    return 0;
  }
  set_text__26(&PATH, POOL(XWP));
  (*(void (*)(StrRaw *s, const char *p, Alloc800CD720 *a))&__ct__3StrFPCcRC5Alloc)(&KEY_TEXT, KEY, &ALLOCATOR1);
  StrAppend(&PATH, &KEY_TEXT, 0, -1);
  (*(void (*)(StrRaw *s, s32 arg1))&__dt__3StrFv)(&KEY_TEXT, -1);
  append__26(&PATH, POOL(DBX));
  if ((u16)CacheGetFlagsOrDisc(StrChars(&PATH)) == 0x8000) {
    DebugPrint(POOL(LOG_NO_WEAPON), StrChars(&PATH));
    (*(void (*)(StrRaw *s, s32 arg1))&__dt__3StrFv)(&PATH, -1);
    return 0;
  }
#ifdef __MWERKS__
  (*(void (*)(Layout800E8D50 *arg0, StrRaw *arg1))&LayoutAddFile)(SCENE->LAYOUT, &PATH);
  WEAPON = SCENE->LAYOUT->v2(POOL(WEAPON), KEY);
#else
  LayoutAddFile(SCENE->LAYOUT, &PATH);
  WEAPON = SCENE->LAYOUT->v2(POOL(WEAPON), KEY);
#endif
  (*(void (*)(StrRaw *s, const char *p, Alloc800CD720 *a))&__ct__3StrFPCcRC5Alloc)(&NAME_TEXT, NAME, &ALLOCATOR2);
  WidgetSetName((Widget800DFFEC *)WEAPON, &NAME_TEXT);
  (*(void (*)(StrRaw *s, s32 arg1))&__dt__3StrFv)(&NAME_TEXT, -1);
  BattleWeaponKeepInHand(WEAPON, SCENE->DISTANCE);
  BattleWeaponSetItem(WEAPON, SLOT);
  if (SCENE->LIT) ActorWidgetSetLit(WEAPON);
  ActorWidgetAddShadow(WEAPON);
  ActorWidgetSetPictureAlpha(WEAPON, 0xFF);
  ActorWidgetSetExtraLights(WEAPON);
  ActorWidgetSetDepthFirst(WEAPON);
  if (BattleWeaponGetType(WEAPON) == WEAPON_TYPE_MAGIC) {
    void *&PACK = SCENE->MAGIC_CAMERAS;
    if (PACK == NULL) {
      (*(void (*)(StrRaw *s, const char *p, Alloc800CD720 *a))&__ct__3StrFPCcRC5Alloc)(&MAGIC, POOL(MAGIC), &ALLOCATOR3);
      PACK = load_camera_pack(&MAGIC);
      (*(void (*)(StrRaw *s, s32 arg1))&__dt__3StrFv)(&MAGIC, -1);
    }
#ifdef __MWERKS__
    BattleWeaponGetName((void *)&WEAPON_NAME1, (sptr)WEAPON);
#else
    BattleWeaponGetName(&WEAPON_NAME1, (Weapon8019B8E4 *)WEAPON);
#endif
    StrConcatChars(&CAMERA_NAME1, &WEAPON_NAME1, POOL(AT0));
    (*(void (*)(StrRaw *s, const char *p, Alloc800CD720 *a))&__ct__3StrFPCcRC5Alloc)(&FOLDER1, POOL(MAGIC), &ALLOCATOR4);
    load_camera__26(SCENE, &CAMERA_NAME1, &FOLDER1);
    (*(void (*)(StrRaw *s, s32 arg1))&__dt__3StrFv)(&FOLDER1, -1);
    (*(void (*)(StrRaw *s, s32 arg1))&__dt__3StrFv)(&CAMERA_NAME1, -1);
    (*(void (*)(StrRaw *s, s32 arg1))&__dt__3StrFv)(&WEAPON_NAME1, -1);
#ifdef __MWERKS__
    BattleWeaponGetName((void *)&WEAPON_NAME2, (sptr)WEAPON);
#else
    BattleWeaponGetName(&WEAPON_NAME2, (Weapon8019B8E4 *)WEAPON);
#endif
    StrConcatChars(&CAMERA_NAME2, &WEAPON_NAME2, POOL(AT1));
    (*(void (*)(StrRaw *s, const char *p, Alloc800CD720 *a))&__ct__3StrFPCcRC5Alloc)(&FOLDER2, POOL(MAGIC), &ALLOCATOR5);
    load_camera__26(SCENE, &CAMERA_NAME2, &FOLDER2);
    (*(void (*)(StrRaw *s, s32 arg1))&__dt__3StrFv)(&FOLDER2, -1);
    (*(void (*)(StrRaw *s, s32 arg1))&__dt__3StrFv)(&CAMERA_NAME2, -1);
    (*(void (*)(StrRaw *s, s32 arg1))&__dt__3StrFv)(&WEAPON_NAME2, -1);
  }
  if (SLOT && (void *)ActorWidgetGetNode(WEAPON)) WeaponSetForgeColor((void *)ActorWidgetGetNode(WEAPON), SLOT);
  (*(void (*)(StrRaw *s, s32 arg1))&__dt__3StrFv)(&PATH, -1);
  return WEAPON;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file BattleSceneGetMagicLength */
#pragma push
#pragma cplusplus on

extern "C" {
s32 BattleEffectGetLength(void *arg0);

#pragma push
#pragma force_active on
// frames left of the magic effect
s32 BattleSceneGetMagicLength(BattleScene800CB1F4 *SCENE) {
  void *EFFECT = SCENE->LAYOUT->v3(POOL(EFFECT), POOL(EFF));
  if (EFFECT != NULL) {
    return BattleEffectGetLength(EFFECT);
  }
  return 0;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file BattleSceneMagicHasStarted */
#pragma push
#pragma cplusplus on

extern "C" {
#ifdef __MWERKS__
// the native caller returns the whole word, the definition is u8 and clears the upper bits itself
s32 BattleEffectHasStarted(void *arg0);
#else
u8 BattleEffectHasStarted(void *arg0);
#endif

#pragma push
#pragma force_active on
// whether the magic effect has started
s32 BattleSceneMagicHasStarted(BattleScene800CB1F4 *SCENE) {
  void *EFFECT = SCENE->LAYOUT->v3(POOL(EFFECT), POOL(EFF));
  if (EFFECT != NULL) {
    return BattleEffectHasStarted(EFFECT);
  }
  return 0;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file BattleSceneEndMagic */
#pragma push
#pragma cplusplus on

extern "C" {
void BattleEffectFadeOut(void *);
}

#pragma force_active on
// ends the magic effect
extern "C" void BattleSceneEndMagic(BattleScene800CB1F4 *SCENE) {
  void *EFFECT = SCENE->LAYOUT->v2(POOL(EFFECT), POOL(EFF));
  if (EFFECT != NULL) {
    BattleEffectFadeOut(EFFECT);
  }
}
#pragma pop

/* tu file BattleSceneMagicIsOver */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// whether the magic effect is over
bool BattleSceneMagicIsOver(BattleScene800CB1F4 *SCENE) {
  return SCENE->LAYOUT->v2(POOL(EFFECT), POOL(EFF)) == 0;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file BattleSceneStartEffect */
/* tu file BattleSceneMakeActor */
/* tu file BattleSceneLoadCameraPack */
/* tu file BattleSceneLoadMotions */
/* tu file BattleSceneNextAction */
/* tu file BattleSceneDumpActions */
/* tu file BattleSceneReadStrike */
/* tu file BattleSceneReadSkills */
/* tu file BattleSceneReadStriker */
/* tu file BattleSceneReadTurn */
/* tu file BattleSceneReadLog */
/* tu file BattleSceneLighten */
/* tu file BattleSceneDarken */
/* tu file BattleSceneResetPlates */
/* tu file BattleScenePlayCamera */
/* tu file BattleSceneSelectCamera */
/* tu file BattleSceneSetPlates */
/* tu file BattleSceneDebugCamera */
/* tu file BattleSceneFollowCamera */
/* tu file BattleSceneRunState */
/* tu file StrEqualsChars */
/* tu file PadGetPressed */
/* tu file BattleSceneDelete */
/* tu file BattleSceneInit */
/* tu file BattleSceneDraw */
/* tu file BattleSceneMain */
/* tu file ClassChangeEntry */
/* tu file BattleEntry */
#pragma push
/* tu file BattleSceneStartEffect */
#pragma push
/* tu file BattleSceneStartEffect */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

#ifdef __MWERKS__
struct Vec {
    f32 x, y, z;
    Vec() { x = y = z = (0.0f); }
};
#endif

// seeds the native pool order of 0.5 and 200.0 ahead of the first 1.0, and keeps 0.0625
// a variable-like object (the literal form changes the fmadds operands in BattleSceneDebugCamera)
static const u32 POOL_WORD_80378170 = 0x3D800000;
#define POOL_F_0625 (*(const f32 *)&POOL_WORD_80378170)

#ifdef __MWERKS__
extern "C" {
void *__ct__4UnitFP3MgrRC3StrRC3Str3Vec3Vecl(void *self, void *owner, const Str &a, const Str &b, Vec v1, Vec v2, s32 n);
}
#else
#include "game/battle/battle_effect_record.h"
#endif

#pragma force_active on
// starts an effect in the middle of the stage, the one of the class change
#ifdef __MWERKS__
extern "C" void BattleSceneStartEffect(BattleScene800CB1F4 *SCENE, const char *NAME) {
    void *EFFECT;
    SCENE->LAYOUT->v5(((EFFECT = (*(void *(*)(u32 size))&__nw__FUl)(0xC8)) ? (void)(EFFECT = __ct__4UnitFP3MgrRC3StrRC3Str3Vec3Vecl(EFFECT, SCENE->LAYOUT, Str((const char *)POOL(EFF)), Str(NAME), Vec(), Vec(), 0)) : (void)0, EFFECT));
}
#else
extern "C" void BattleSceneStartEffect(BattleScene800CB1F4 *SCENE, const char *NAME) {
  Layout800E8D50 *LAYOUT = SCENE->LAYOUT;
  const Vec ZERO = {};
  LAYOUT->v5(new EffectUnit8015295C(LAYOUT, Str(POOL(EFF)), Str(NAME), ZERO, ZERO));
}
#endif
#pragma pop
#pragma pop

/* tu file BattleSceneMakeActor */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma opt_common_subs off

extern "C" {
typedef StrRaw StrC;

#ifdef __MWERKS__
void LayoutSetMotionPrefix(void *arg0, StrC *arg1);
void *BattleActorConstruct(void *p, void *a1, StrC *a2, StrC *a3, s32 a4, u8 a5);
#else

#endif
#ifdef __MWERKS__
void BattleActorReadParam(void *arg0, StrC *arg1);
void BattleActorTakeWeapon(void *arg0, void *arg1);
#else
void BattleActorTakeWeapon(u8 *ACTOR, void *ATTACHMENT);
#endif
#ifdef __MWERKS__
void BattleActorTakeArrow(void *arg0, void *arg1);
#else
void BattleActorTakeArrow(Actor8011848C *ACTOR, Weapon8019B8E4 *ATTACHMENT);
#endif
void WidgetHide(void *arg0);
void BattleActorSetDistance(void *arg0, s32 arg1);
extern u8 lbl_80375B34;
}

#define STR_INIT(s) \
  (s).cap = 0; \
  (s).size = 0; \
  (s).data = 0; \
  (s).cap = 0;

#pragma opt_propagation off
#pragma opt_lifetimes off
#pragma push
#pragma force_active on
extern "C" {
// makes one of the fighters: the model zu/MODEL.dbx with the motions for its kind of weapon, its settings from
// zu/MODEL_prm.dbx, the weapon in its hand and an arrow for a bow
void *BattleSceneMakeActor(BattleScene800CB1F4 *OWNER, const char *LABEL, StrRaw *MODEL_NAME, void *WEAPON_MODEL, void *ARROW_MODEL, s32 SIDE_INDEX, u8 FACES_LEFT) {

  u8 MIRROR;
  BattleScene800CB1F4 *SCENE;
  s32 SIDE;
  void *ARROW;
  void *WEAPON;
  StrRaw *MODEL;
  const char *NAME;
  SCENE = OWNER;
  WEAPON = WEAPON_MODEL;
  NAME = LABEL;
  MODEL = MODEL_NAME;
  ARROW = ARROW_MODEL;
  SIDE = SIDE_INDEX;
  MIRROR = FACES_LEFT;
  StrC FOLDER;
  StrC UNUSED;
  StrC WEAPON_KIND;
  StrC MOTIONS_PATH;
  StrC MOTIONS_FILE;
  StrC MODEL_TEXT;
  StrC NAME_TEXT;
  StrC CONFIG_PATH;
  StrC CONFIG_FILE;
  u8 ALLOCATOR0[4];
  u8 ALLOCATOR1[4];
  u8 ALLOCATOR2[4];
  void *ACTOR;
  s8 MODEL_TEXT_MADE;
  s8 NAME_TEXT_MADE;

  (*(void (*)(StrC *s, const char *t, void *al))&__ct__3StrFPCcRC5Alloc)(&FOLDER, POOL(ZU), ALLOCATOR0);
  STR_INIT(UNUSED)
  STR_INIT(WEAPON_KIND)
  if (SCENE->ATTACKER_ON_RIGHT != 0) {
    if (MIRROR) {
      MIRROR = 0;
    } else {
      MIRROR = 1;
    }
  }
  if (WEAPON != NULL) {
    ACTOR = (void *)BattleWeaponGetMotionName(PORT_CAST(Weapon8019B8E4 *, WEAPON));
    StrAssignChars(&WEAPON_KIND, (sptr)ACTOR, strlen((const char *)ACTOR));
  } else {
    StrAssignChars(&WEAPON_KIND, (sptr)(POOL(NO)), strlen(POOL(NO)));
  }
  if (lbl_80375B34) {
    StrAssignChars(&WEAPON_KIND, (sptr)(POOL(NO)), strlen(POOL(NO)));
  }
#ifdef __MWERKS__
  LayoutSetMotionPrefix(SCENE->LAYOUT, &WEAPON_KIND);
#else
  const StrRaw KIND_VIEW = {WEAPON_KIND.size, WEAPON_KIND.cap, WEAPON_KIND.data};
  LayoutSetMotionPrefix(SCENE->LAYOUT, &KIND_VIEW);
#endif
  StrConcat(&MOTIONS_PATH, &FOLDER, MODEL);
  StrConcatChars(&MOTIONS_FILE, &MOTIONS_PATH, POOL(DBX));
  #ifdef __MWERKS__
  (*(void (*)(void *arg0, StrC *arg1))&LayoutAddFile)(SCENE->LAYOUT, &MOTIONS_FILE);
#else
  const StrRaw MOTIONS = {MOTIONS_FILE.size, MOTIONS_FILE.cap, MOTIONS_FILE.data};
  LayoutAddFile(SCENE->LAYOUT, &MOTIONS);
#endif
  (*(void (*)(StrC *arg0, s16 arg1))&__dt__3StrFv)(&MOTIONS_FILE, -1);
  (*(void (*)(StrC *arg0, s16 arg1))&__dt__3StrFv)(&MOTIONS_PATH, -1);
  MODEL_TEXT_MADE = 0;
  NAME_TEXT_MADE = 0;
  ACTOR = __nw__FUl(sizeof(Actor8011848C));
  if (ACTOR != NULL) {
    (*(void (*)(StrC *s, const char *t, void *al))&__ct__3StrFPCcRC5Alloc)(&MODEL_TEXT, StrChars(MODEL), ALLOCATOR1);
    MODEL_TEXT_MADE = 1;
    (*(void (*)(StrC *s, const char *t, void *al))&__ct__3StrFPCcRC5Alloc)(&NAME_TEXT, NAME, ALLOCATOR2);
    NAME_TEXT_MADE = 1;
#ifdef __MWERKS__
    ACTOR = BattleActorConstruct(ACTOR, SCENE->LAYOUT, &NAME_TEXT, &MODEL_TEXT, SIDE, MIRROR);
#else
    const StrRaw NAME_VIEW = {NAME_TEXT.size, NAME_TEXT.cap, NAME_TEXT.data};
    const StrRaw MODEL_VIEW = {MODEL_TEXT.size, MODEL_TEXT.cap, MODEL_TEXT.data};
    struct ResIface *RES = SCENE->LAYOUT;
    ACTOR = BattleActorConstruct(static_cast<Actor8011848C *>(ACTOR), RES, &NAME_VIEW, &MODEL_VIEW, SIDE, MIRROR);
#endif
  }
  if (NAME_TEXT_MADE) {
    (*(void (*)(StrC *arg0, s16 arg1))&__dt__3StrFv)(&NAME_TEXT, -1);
  }
  if (MODEL_TEXT_MADE) {
    (*(void (*)(StrC *arg0, s16 arg1))&__dt__3StrFv)(&MODEL_TEXT, -1);
  }
  StrConcat(&CONFIG_PATH, &FOLDER, MODEL);
  StrConcatChars(&CONFIG_FILE, &CONFIG_PATH, POOL(PRM_DBX));
#ifdef __MWERKS__
  BattleActorReadParam(ACTOR, &CONFIG_FILE);
#else
  if (ACTOR != NULL) {
    const StrRaw CONFIG = {CONFIG_FILE.size, CONFIG_FILE.cap, CONFIG_FILE.data};
    BattleActorReadParam(static_cast<Actor8011848C *>(ACTOR), &CONFIG);
  }
#endif
  (*(void (*)(StrC *arg0, s16 arg1))&__dt__3StrFv)(&CONFIG_FILE, -1);
  (*(void (*)(StrC *arg0, s16 arg1))&__dt__3StrFv)(&CONFIG_PATH, -1);
  BattleActorTakeWeapon(PORT_CAST(u8 *, ACTOR), WEAPON);
  if (ARROW != NULL) {
    BattleActorTakeArrow(static_cast<Actor8011848C *>(ACTOR), static_cast<Weapon8019B8E4 *>(ARROW));
    WidgetHide(ARROW);
  }
  BattleActorSetDistance(ACTOR, SCENE->DISTANCE);
  SCENE->LAYOUT->v5(static_cast<Actor8011848C *>(ACTOR));
  if (SCENE->LIT) {
    ActorWidgetSetLit(ACTOR);
  }
  ActorWidgetAddShadow(ACTOR);
  ActorWidgetSetPictureAlpha(ACTOR, 0xFF);
  ActorWidgetSetExtraLights(ACTOR);
  ActorWidgetSetDepthFirst(ACTOR);
  (*(void (*)(StrC *arg0, s16 arg1))&__dt__3StrFv)(&WEAPON_KIND, -1);
  (*(void (*)(StrC *arg0, s16 arg1))&__dt__3StrFv)(&UNUSED, -1);
  (*(void (*)(StrC *arg0, s16 arg1))&__dt__3StrFv)(&FOLDER, -1);
  return ACTOR;
}
#pragma force_active off
}
#pragma pop
#pragma force_active off
#pragma pop

/* tu file BattleSceneLoadCameraPack */
#pragma push
/* tu file BattleSceneLoadCameraPack */
#pragma push
#pragma cplusplus on
extern "C" {
struct String;
}
#ifdef __MWERKS__
struct String {
  s32 f0;
  s32 f4;
  s32 f8;
  String() {
    f4 = 0;
    f0 = 0;
    f8 = 0;
    f4 = 0;
  }
  ~String() { (*(void (*)(String *arg0, s32 arg1))&__dt__3StrFv)(this, -1); }
};
extern "C++" {
inline char *StrChars(const String *STRING) {
  return StrChars(reinterpret_cast<const StrRaw *>(STRING));
}
}

#endif
#pragma force_active on
// xcam/MODEL/cam.cmp, the packed camera animations of a model, NULL when the disc has none
#ifdef __MWERKS__
extern "C" sptr BattleSceneLoadCameraPack(void *SCENE, s32 MODEL) {

  String PATH;
  StrRaw FOLDER;
  StrRaw TEXT;
  StrConcatToChars(&FOLDER, POOL(XCAM), (const StrRaw *)MODEL);
  StrConcatChars(&TEXT, &FOLDER, POOL(CAM_CMP));
  cb_assign_string(&PATH, &TEXT, 0, -1);
  (*(void (*)(String *arg0, s32 arg1))&__dt__3StrFv)((String *)&TEXT, -1);
  (*(void (*)(String *arg0, s32 arg1))&__dt__3StrFv)((String *)&FOLDER, -1);
  if ((u16)CacheGetFlagsOrDisc(StrChars(&PATH)) != 0x8000) {
    return (sptr)CacheLoadWithFlags(StrChars(&PATH), 8);
  }
  DebugPrint(POOL(LOG_NO_FILE), StrChars(&PATH));
  return 0;
}
#else
extern "C" void *BattleSceneLoadCameraPack(BattleScene800CB1F4 *, const Str &MODEL) {
  Str PATH(POOL(XCAM));
  append(&PATH, MODEL);
  append(&PATH, POOL(CAM_CMP));
  if ((u16)CacheGetFlagsOrDisc(PATH.p) != 0x8000) {
    return CacheLoadWithFlags(PATH.p, 8);
  }
  DebugPrint(POOL(LOG_NO_FILE), PATH.p);
  return NULL;
}
#endif
#pragma pop
#pragma pop

/* tu file BattleSceneLoadMotions */
#pragma push
/* tu file BattleSceneLoadMotions */
#pragma push
#pragma cplusplus on

#include "game/sstr.h"

#pragma opt_common_subs off
#pragma force_active on
// zu/MODEL/MODEL_KIND, the packed model and motions for a kind of weapon, .cmp or .pak
#ifdef __MWERKS__
extern "C" void *BattleSceneLoadMotions(void *SCENE, Str *MODEL, void *WEAPON) {

  SStr PATH;
  SStr WEAPON_KIND;

  if (WEAPON != NULL) {
    const char *KIND = BattleWeaponGetMotionName(PORT_CAST(Weapon8019B8E4 *, WEAPON));
    StrAssignChars(&WEAPON_KIND, (sptr)KIND, strlen(KIND));
  } else {
    StrAssignChars(&WEAPON_KIND, (sptr)(POOL(NO)), strlen(POOL(NO)));
  }
  cb_assign_string(&PATH, &(*(Str (*)(const Str &arg1, const char *arg2))&StrConcatChars)((*(Str (*)(const Str &arg1, const Str &arg2))&StrConcat)((*(Str (*)(const Str &arg1, const char *arg2))&StrConcatChars)((*(Str (*)(const Str &arg1, const Str &arg2))&StrConcat)((*(Str (*)(const Str &arg1, const char *arg2))&StrConcatChars)((*(Str (*)(const char *arg1, const Str &arg2))&StrConcatToChars)(POOL(ZU), *MODEL), POOL(SLASH)), *MODEL), POOL(UNDERSCORE)), *(Str *)&WEAPON_KIND), POOL(CMP)), 0, -1);
  if ((u16)CacheGetFlagsOrDisc(StrChars(&PATH)) != 0x8000) {
    return CacheLoad(StrChars(&PATH));
  }
  cb_assign_string(&PATH, &(*(Str (*)(const Str &arg1, const char *arg2))&StrConcatChars)((*(Str (*)(const Str &arg1, const Str &arg2))&StrConcat)((*(Str (*)(const Str &arg1, const char *arg2))&StrConcatChars)((*(Str (*)(const Str &arg1, const Str &arg2))&StrConcat)((*(Str (*)(const Str &arg1, const char *arg2))&StrConcatChars)((*(Str (*)(const char *arg1, const Str &arg2))&StrConcatToChars)(POOL(ZU), *MODEL), POOL(SLASH)), *MODEL), POOL(UNDERSCORE)), *(Str *)&WEAPON_KIND), POOL(PAK)), 0, -1);
  if ((u16)CacheGetFlagsOrDisc(StrChars(&PATH)) != 0x8000) {
    return CacheLoad(StrChars(&PATH));
  }
  return NULL;
}
#else
extern "C" void *BattleSceneLoadMotions(BattleScene800CB1F4 *, const Str &MODEL, Weapon8019B8E4 *WEAPON) {
  Str BASE(POOL(ZU));
  append(&BASE, MODEL);
  append(&BASE, POOL(SLASH));
  append(&BASE, MODEL);
  append(&BASE, POOL(UNDERSCORE));
  append(&BASE, WEAPON != NULL ? BattleWeaponGetMotionName(WEAPON) : POOL(NO));

  const char *SUFFIXES[] = {POOL(CMP), POOL(PAK)};
  for (unsigned i = 0; i < sizeof(SUFFIXES) / sizeof(SUFFIXES[0]); ++i) {
    Str PATH(BASE);
    append(&PATH, SUFFIXES[i]);
    if ((u16)CacheGetFlagsOrDisc(PATH.p) != 0x8000) {
      return CacheLoad(PATH.p);
    }
  }
  return NULL;
}
#endif
#pragma pop
#pragma pop

/* tu file BattleSceneNextAction */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
#ifdef __MWERKS__
// SceneAction with a copy constructor, take_action gets its action by value
struct SceneActionCopy {
  Actor8011848C *STRIKER, *TARGET;
  void *TARGET_GAUGE, *STRIKER_GAUGE;
  s32 SIDE;
  u8 FROM_RIGHT;
  s32 KIND, RESULT;
  s32 STRIKER_HP_CHANGE, TARGET_HP_CHANGE;
  s32 FOLLOWS, FOLLOWED;
  s32 STRIKER_SKILLS[4], TARGET_SKILLS[4];
  s32 STRIKER_SKILL_COUNT, TARGET_SKILL_COUNT;
  SceneActionCopy(const SceneActionCopy &OTHER) {
    STRIKER = OTHER.STRIKER; TARGET = OTHER.TARGET; TARGET_GAUGE = OTHER.TARGET_GAUGE; STRIKER_GAUGE = OTHER.STRIKER_GAUGE; SIDE = OTHER.SIDE; FROM_RIGHT = OTHER.FROM_RIGHT;
    KIND = OTHER.KIND; RESULT = OTHER.RESULT; STRIKER_HP_CHANGE = OTHER.STRIKER_HP_CHANGE; TARGET_HP_CHANGE = OTHER.TARGET_HP_CHANGE; FOLLOWS = OTHER.FOLLOWS; FOLLOWED = OTHER.FOLLOWED;
    STRIKER_SKILLS[0] = OTHER.STRIKER_SKILLS[0]; STRIKER_SKILLS[1] = OTHER.STRIKER_SKILLS[1]; STRIKER_SKILLS[2] = OTHER.STRIKER_SKILLS[2]; STRIKER_SKILLS[3] = OTHER.STRIKER_SKILLS[3];
    TARGET_SKILLS[0] = OTHER.TARGET_SKILLS[0]; TARGET_SKILLS[1] = OTHER.TARGET_SKILLS[1]; TARGET_SKILLS[2] = OTHER.TARGET_SKILLS[2]; TARGET_SKILLS[3] = OTHER.TARGET_SKILLS[3];
    STRIKER_SKILL_COUNT = OTHER.STRIKER_SKILL_COUNT; TARGET_SKILL_COUNT = OTHER.TARGET_SKILL_COUNT;
  }
};

static inline void take_action(BattleScene800CB1F4 *SCENE, SceneActionCopy ACTION) {
  s32 i;
  SCENE->STRIKER = ACTION.STRIKER;
  SCENE->TARGET = ACTION.TARGET;
  SCENE->TARGET_GAUGE = (Gauge8019A5DC *)ACTION.TARGET_GAUGE;
  SCENE->STRIKER_GAUGE = (Gauge8019A5DC *)ACTION.STRIKER_GAUGE;
  SCENE->SIDE = ACTION.SIDE;
  SCENE->FROM_RIGHT = ACTION.FROM_RIGHT;
  SCENE->KIND = ACTION.KIND;
  SCENE->RESULT = ACTION.RESULT;
  SCENE->STRIKER_HP_CHANGE = ACTION.STRIKER_HP_CHANGE;
  SCENE->TARGET_HP_CHANGE = ACTION.TARGET_HP_CHANGE;
  SCENE->FOLLOWS = ACTION.FOLLOWS;
  SCENE->FOLLOWED = ACTION.FOLLOWED;
  SCENE->STRIKER_SKILL_COUNT = ACTION.STRIKER_SKILL_COUNT;
  SCENE->TARGET_SKILL_COUNT = ACTION.TARGET_SKILL_COUNT;
  SCENE->STRIKER_SKILL = 0;
  SCENE->TARGET_SKILL = 0;
  for (i = 0; i < 4; i++) {
    SCENE->STRIKER_SKILLS[i] = ACTION.STRIKER_SKILLS[i];
    SCENE->TARGET_SKILLS[i] = ACTION.TARGET_SKILLS[i];
  }
}

#endif

#pragma force_active on
// makes the next action the current one
extern "C" void BattleSceneNextAction(BattleScene800CB1F4 *SCENE) {
#ifdef __MWERKS__
  if ((u32)SCENE->NEXT_ACTION < SCENE->ACTIONS.count) {
    u32 i = SCENE->NEXT_ACTION++;
    take_action(SCENE, ((SceneActionCopy *)SCENE->ACTIONS.data)[i]);
  }
#else
  if ((u32)SCENE->NEXT_ACTION < SCENE->ACTIONS.count) {
    const SceneAction &ACTION = SCENE->ACTIONS.data[SCENE->NEXT_ACTION++];
    SCENE->STRIKER = ACTION.STRIKER;
    SCENE->TARGET = ACTION.TARGET;
    SCENE->TARGET_GAUGE = static_cast<Gauge8019A5DC *>(ACTION.TARGET_GAUGE);
    SCENE->STRIKER_GAUGE = static_cast<Gauge8019A5DC *>(ACTION.STRIKER_GAUGE);
    SCENE->SIDE = ACTION.SIDE;
    SCENE->FROM_RIGHT = ACTION.FROM_RIGHT;
    SCENE->KIND = ACTION.KIND;
    SCENE->RESULT = ACTION.RESULT;
    SCENE->STRIKER_HP_CHANGE = ACTION.STRIKER_HP_CHANGE;
    SCENE->TARGET_HP_CHANGE = ACTION.TARGET_HP_CHANGE;
    SCENE->FOLLOWS = ACTION.FOLLOWS;
    SCENE->FOLLOWED = ACTION.FOLLOWED;
    SCENE->STRIKER_SKILL_COUNT = ACTION.STRIKER_SKILL_COUNT;
    SCENE->TARGET_SKILL_COUNT = ACTION.TARGET_SKILL_COUNT;
    SCENE->STRIKER_SKILL = 0;
    SCENE->TARGET_SKILL = 0;
    for (s32 i = 0; i < 4; ++i) {
      SCENE->STRIKER_SKILLS[i] = ACTION.STRIKER_SKILLS[i];
      SCENE->TARGET_SKILLS[i] = ACTION.TARGET_SKILLS[i];
    }
  }
#endif
}
#pragma pop

/* tu file BattleSceneDumpActions */
#pragma push
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma opt_loop_invariants off

#ifdef __MWERKS__
typedef struct {
  int SKILLS[8];
  int STRIKER_SKILL_COUNT;
  int TARGET_SKILL_COUNT;
} ShownSkills;

// SceneAction again, the dump copies the skills as one record
struct SceneActionDump {
  Actor8011848C *STRIKER, *TARGET;
  void *TARGET_GAUGE, *STRIKER_GAUGE;
  int SIDE;
  u8 FROM_RIGHT;
  int KIND, RESULT;
  int STRIKER_HP_CHANGE, TARGET_HP_CHANGE;
  int FOLLOWS, FOLLOWED;
  ShownSkills SHOWN;
  SceneActionDump(const SceneActionDump &OTHER) {
    STRIKER = OTHER.STRIKER; TARGET = OTHER.TARGET; TARGET_GAUGE = OTHER.TARGET_GAUGE; STRIKER_GAUGE = OTHER.STRIKER_GAUGE; SIDE = OTHER.SIDE; FROM_RIGHT = OTHER.FROM_RIGHT;
    KIND = OTHER.KIND; RESULT = OTHER.RESULT; STRIKER_HP_CHANGE = OTHER.STRIKER_HP_CHANGE; TARGET_HP_CHANGE = OTHER.TARGET_HP_CHANGE; FOLLOWS = OTHER.FOLLOWS; FOLLOWED = OTHER.FOLLOWED;
    SHOWN = OTHER.SHOWN;
  }
};
#endif

PORT_C_BEGIN
extern char lbl_802797B0[];
extern char lbl_802797C4[];
extern char lbl_802797D1[];
extern char lbl_802797F7[];
extern char lbl_802797FE[];
extern char lbl_80279805[];
extern char lbl_8027980C[];
extern char lbl_80279811[];
extern char lbl_80279816[];
extern char lbl_8027981B[];
extern char lbl_80279824[];
extern char lbl_8027982D[];
extern char lbl_80279832[];
extern char lbl_8027983B[];
extern char lbl_80279844[];
extern char lbl_80279849[];
extern char lbl_80279850[];
extern char lbl_8027985B[];
extern char lbl_80279866[];
extern char lbl_8027986B[];
extern char lbl_80279870[];
extern char lbl_80279875[];
extern char lbl_8027987A[];
extern char lbl_8027987F[];
extern char lbl_80279881[];
extern char lbl_8027988A[];
extern char lbl_80279893[];
extern char lbl_8027989A[];
extern char lbl_802798A1[];
extern char lbl_802798A8[];
extern char lbl_802798AD[];
extern char lbl_802798B4[];
extern char lbl_802798B9[];
extern char lbl_802798BE[];
extern char lbl_802798C5[];
extern char lbl_802798CA[];
extern char lbl_802798CF[];
extern char lbl_802798D4[];
extern char lbl_802798DD[];
extern char lbl_802798E2[];
extern char lbl_802798EB[];
extern char lbl_802798F0[];
extern char lbl_802798F5[];
extern char lbl_802798FA[];
extern char lbl_80279901[];
extern char lbl_80279906[];
extern char lbl_8027990F[];
extern char lbl_80279914[];
extern char lbl_80279917[];
extern char lbl_8027991E[];
PORT_C_END
extern "C" void BattleSceneMain(void *);
extern "C" void BattleSceneDraw(void);
ProcWord lbl_802979F0[10] = {
  0x00002003, (ProcWord)lbl_802797B0, 0x00022102, 0x0000010A,
  0x0000201A, (ProcWord)&BattleSceneMain, 0x00032102, 0x00000320,
  0x00001104, 0x00000000
};
ProcWord lbl_80297A18[5] = {
  0x00002003, (ProcWord)lbl_802797C4, 0x0000201A, (ProcWord)&BattleSceneDraw,
  0x00000000
};
ProcWord lbl_80297A2C[6] = {
  0x00002003, (ProcWord)lbl_802797D1, 0x00032102, 0x0000010A,
  0x00001104, 0x00000000
};
s32 lbl_80297A44[4] = {
  0x00000001, 0x00000000, 0x00000003, 0x00000004
};
s32 lbl_80297A54[4] = {
  0x00000000, 0x00000001, 0x00000003, 0x00000004
};
// what BattleSceneDumpActions prints for a SceneSide, a SceneActionKind, a SceneResult and a SceneSkill (from SHOW_NONE)
static char * GROUP_A[3] = {
  lbl_802797F7, lbl_802797FE, lbl_80279805
};
static char * GROUP_B[14] = {
  lbl_8027980C, lbl_80279811, lbl_80279816, lbl_8027981B,
  lbl_80279824, lbl_8027982D, lbl_80279832, lbl_8027983B,
  lbl_80279844, lbl_80279849, lbl_80279850, lbl_8027985B,
  lbl_80279866, lbl_8027986B
};
static char * GROUP_C[5] = {
  lbl_80279870, lbl_80279811, lbl_80279875, lbl_8027987A,
  lbl_80279844
};
static char * GROUP_D[29] = {
  lbl_8027987F, lbl_80279881, lbl_8027988A, lbl_80279893,
  lbl_8027989A, lbl_802798A1, lbl_802798A8, lbl_802798AD,
  lbl_802798B4, lbl_80279870, lbl_802798B9, lbl_802798BE,
  lbl_802798C5, lbl_802798CA, lbl_802798CF, lbl_802798D4,
  lbl_802798DD, lbl_802798E2, lbl_802798EB, lbl_802798F0,
  lbl_802798F5, lbl_8027985B, lbl_802798FA, lbl_80279901,
  lbl_80279906, lbl_8027990F, lbl_80279914, lbl_80279917,
  lbl_8027991E
};

#ifdef __MWERKS__
static inline SceneActionDump *action_at(BattleScene800CB1F4 *SCENE, u32 INDEX) {
  return &((SceneActionDump *)SCENE->ACTIONS.data)[INDEX];
}
#endif

#pragma force_active on
// prints the actions of the scene
extern "C" void BattleSceneDumpActions(BattleScene800CB1F4 *SCENE) {
#ifdef __MWERKS__
  Str UNUSED2;
  Str UNUSED1;
  int i;
  int COUNT;
  SceneActionDump *ACTION;
  int KIND;
  int SIDE;
  int RESULT;

  COUNT = SCENE->ACTIONS.count;
  printf(POOL(LOG_BLANK));
  i = 0;
  for (; i < COUNT; i++) {
    ACTION = action_at(SCENE, i);
    KIND = ACTION->KIND;
    SIDE = ACTION->SIDE;
    RESULT = ACTION->RESULT;
    SceneActionDump COPY(*ACTION);
    if (KIND != ACTION_END) {
      printf(POOL(LOG_ACTION), i, GROUP_A[SIDE], GROUP_B[KIND], GROUP_C[RESULT], COPY.STRIKER_HP_CHANGE, COPY.TARGET_HP_CHANGE);
      printf(POOL(LOG_ACTION_SKILLS), COPY.SHOWN.STRIKER_SKILL_COUNT, GROUP_D[COPY.SHOWN.SKILLS[0] + 1], GROUP_D[COPY.SHOWN.SKILLS[1] + 1], GROUP_D[COPY.SHOWN.SKILLS[2] + 1], GROUP_D[COPY.SHOWN.SKILLS[3] + 1], COPY.SHOWN.TARGET_SKILL_COUNT, GROUP_D[COPY.SHOWN.SKILLS[4] + 1], GROUP_D[COPY.SHOWN.SKILLS[5] + 1], GROUP_D[COPY.SHOWN.SKILLS[6] + 1], GROUP_D[COPY.SHOWN.SKILLS[7] + 1]);
    } else {
      printf(POOL(LOG_ACTION_END), i);
    }
  }
#else
  printf(POOL(LOG_BLANK));
  for (u32 i = 0; i < SCENE->ACTIONS.count; ++i) {
    const SceneAction &ACTION = SCENE->ACTIONS.data[i];
    if (ACTION.KIND != ACTION_END) {
      printf(POOL(LOG_ACTION), i, GROUP_A[ACTION.SIDE], GROUP_B[ACTION.KIND], GROUP_C[ACTION.RESULT], ACTION.STRIKER_HP_CHANGE, ACTION.TARGET_HP_CHANGE);
      printf(POOL(LOG_ACTION_SKILLS), ACTION.STRIKER_SKILL_COUNT,
        GROUP_D[ACTION.STRIKER_SKILLS[0] + 1], GROUP_D[ACTION.STRIKER_SKILLS[1] + 1], GROUP_D[ACTION.STRIKER_SKILLS[2] + 1], GROUP_D[ACTION.STRIKER_SKILLS[3] + 1],
        ACTION.TARGET_SKILL_COUNT, GROUP_D[ACTION.TARGET_SKILLS[0] + 1], GROUP_D[ACTION.TARGET_SKILLS[1] + 1], GROUP_D[ACTION.TARGET_SKILLS[2] + 1], GROUP_D[ACTION.TARGET_SKILLS[3] + 1]);
    } else {
      printf(POOL(LOG_ACTION_END), i);
    }
  }
#endif
}
#pragma pop

/* tu file BattleSceneReadStrike */
#pragma push
#pragma use_lmw_stmw on
#pragma pool_strings on

PORT_C_BEGIN
s32 BattleActorGetWeaponType(void *arg0);
s32 BattleActorGetWeaponStyle(void *arg0);
void MuEffectPreload(void *arg0);
PORT_C_END
char *NoDamageEffectName(void);
char *MissEffectName(void);
void BattleWeaponPreloadEffects(void *arg0);

// the event and the argument at a place in the log
#define EVENT_AT(LOG, I) (((Battle8033AEACEvent *)(LOG))[(I) + 1].EVENT)
#define ARGUMENT_AT(LOG, I) ((LOG)->events[I].ARGUMENT)

static inline u8 next_event(BattleScene800CB1F4 *SCENE) {
  return ((Battle8033AEACEvent *)SCENE->LOG)[SCENE->LOG->pos + 1].EVENT;
}

#pragma opt_loop_invariants off
#pragma force_active on
// reads the result of a strike from the log, picks how the strike is shown and adds the action to the scene
void BattleSceneReadStrike(BattleScene800CB1F4 *SCENE, SceneAction *ACTION) {
  SceneAction PREVIOUS;
  SceneAction *LAST;
  s32 COUNT;
  s32 STYLE;
  s32 TYPE;
  s32 i;
  u8 ACTED;
  u8 MASTERY;
  s32 EVENT;
  Battle8033AEACLog *LOG;

  TYPE = BattleActorGetWeaponType(ACTION->STRIKER);
  STYLE = BattleActorGetWeaponStyle(ACTION->STRIKER);
  ACTED = 1;
  if (ACTION->KIND != ACTION_COUNTER) {
    ACTION->KIND = ACTION_ATTACK;
  }
  i = 0;
  ACTION->RESULT = RESULT_HIT;
  ACTION->STRIKER_HP_CHANGE = 0;
  ACTION->TARGET_HP_CHANGE = 0;

  // the block: the hp changes and the result of the strike
  LOG = SCENE->LOG;
  COUNT = (s8)((Battle8033AEACEvent *)LOG)[LOG->pos + 1].ARGUMENT;
  LOG->pos++;
  for (; i < COUNT; i++) {
    LOG = SCENE->LOG;
    switch (EVENT_AT(LOG, LOG->pos)) {
    case EV_ATTACKER_HP_CHANGE:
      if (ACTION->SIDE == SCENE_ATTACKER) {
        ACTION->STRIKER_HP_CHANGE = (s8)ARGUMENT_AT(LOG, LOG->pos);
      } else {
        ACTION->TARGET_HP_CHANGE = (s8)ARGUMENT_AT(LOG, LOG->pos);
        if (ACTION->TARGET_HP_CHANGE == 0) {
          MuEffectPreload(NoDamageEffectName());
          MuEffectPreload(POOL(EID_SPARK_NO_DAMAGE));
        }
      }
      break;
    case EV_DEFENDER_HP_CHANGE:
      if (ACTION->SIDE == SCENE_DEFENDER) {
        ACTION->STRIKER_HP_CHANGE = (s8)ARGUMENT_AT(LOG, LOG->pos);
      } else {
        ACTION->TARGET_HP_CHANGE = (s8)ARGUMENT_AT(LOG, LOG->pos);
        if (ACTION->TARGET_HP_CHANGE == 0) {
          MuEffectPreload(NoDamageEffectName());
          MuEffectPreload(POOL(EID_SPARK_NO_DAMAGE));
        }
      }
      break;
    case EV_HIT:
      ACTION->RESULT = RESULT_HIT;
      break;
    case EV_CRITICAL:
      ACTION->KIND = ACTION_CRITICAL;
      ACTION->RESULT = RESULT_CRITICAL;
      MuEffectPreload(POOL(EID_SPECIAL_ATTACK));
      break;
    case EV_MISS:
      ACTION->RESULT = RESULT_MISS;
      MuEffectPreload(MissEffectName());
      break;
    case EV_NO_ACTION:
      ACTED = 0;
      break;
    }
    SCENE->LOG->pos++;
  }

  // two strikes of one side in a row run into each other
  if ((s32)SCENE->ACTIONS.count > 1 && ACTED) {
    LAST = &SCENE->ACTIONS.data[SCENE->ACTIONS.count - 1];
    PREVIOUS = *LAST;
    if (ACTION->SIDE == PREVIOUS.SIDE) {
      LAST->FOLLOWED = 1;
      ACTION->FOLLOWS = 1;
    }
  }
  if ((*(void *(*)(void *arg0))&BattleActorGetWeapon)(ACTION->STRIKER) != NULL) {
    #ifdef __MWERKS__
BattleWeaponPreloadEffects((void *)BattleActorGetWeapon(ACTOR_ATTACHMENT(ACTION->STRIKER)));
#else
BattleWeaponPreloadEffects(BattleActorGetWeapon(ACTOR_ATTACHMENT(ACTION->STRIKER)));
#endif
  }

  // a skill that strikes makes it a mastery attack, then the weapon decides how it looks
  MASTERY = 0;
  COUNT = ACTION->STRIKER_SKILL_COUNT;
  for (i = 0; i < COUNT; i++) {
    if (ACTION->SKILLS[i] >= SHOW_FAIRNESS && ACTION->SKILLS[i] <= SHOW_IMPACT && ACTION->SKILLS[i] != SHOW_BLAVE && ACTION->SKILLS[i] != SHOW_ANGER && ACTION->SKILLS[i] != SHOW_CONTINUATION) {
      MASTERY = 1;
    }
  }
  if (MASTERY) {
    ACTION->KIND = ACTION_MASTERY;
  }
  if ((STYLE == WEAPON_STYLE_THROW && SCENE->DISTANCE > 1) || TYPE == WEAPON_TYPE_BOW) {
    if (ACTION->KIND == ACTION_ATTACK) {
      ACTION->KIND = ACTION_THROW;
    } else if (ACTION->KIND == ACTION_CRITICAL) {
      ACTION->KIND = ACTION_CRITICAL_THROW;
    } else if (ACTION->KIND == ACTION_MASTERY) {
      ACTION->KIND = ACTION_MASTERY_THROW;
    }
  }
  if (TYPE == WEAPON_TYPE_MAGIC || (STYLE == WEAPON_STYLE_MAGIC && SCENE->DISTANCE > 1)) {
    if (ACTION->KIND == ACTION_ATTACK || ACTION->KIND == ACTION_THROW) {
      ACTION->KIND = ACTION_MAGIC;
    } else if (ACTION->KIND == ACTION_CRITICAL || ACTION->KIND == ACTION_CRITICAL_THROW) {
      ACTION->KIND = ACTION_CRITICAL_MAGIC;
    } else if (ACTION->KIND == ACTION_MASTERY || ACTION->KIND == ACTION_MASTERY_THROW) {
      ACTION->KIND = ACTION_MASTERY_MAGIC;
    }
  }
  if (TYPE == WEAPON_TYPE_BREATH) {
    if (ACTION->KIND == ACTION_ATTACK || ACTION->KIND == ACTION_THROW) {
      ACTION->KIND = ACTION_BREATH;
    } else if (ACTION->KIND == ACTION_CRITICAL || ACTION->KIND == ACTION_CRITICAL_THROW) {
      ACTION->KIND = ACTION_CRITICAL_BREATH;
    }
  }

  EVENT = next_event(SCENE);
  if (EVENT == EV_ATTACKER_DIED || EVENT == EV_DEFENDER_DIED) {
    ACTION->RESULT = RESULT_DEATH;
    MuEffectPreload(POOL(EID_DEATH));
    if (EVENT == EV_ATTACKER_DIED) {
      SCENE->LOSER_IMMORTAL = SCENE->ATTACKER_IMMORTAL;
    } else {
      SCENE->LOSER_IMMORTAL = SCENE->DEFENDER_IMMORTAL;
    }
    SCENE->LOG->pos++;
  }
#ifdef __MWERKS__
  (*(void (*)(void *arg0, SceneAction *arg1, s32 arg2, SceneAction *arg3))&SceneActionVectorInsert)(&SCENE->ACTIONS, &SCENE->ACTIONS.data[SCENE->ACTIONS.count], 1, ACTION);
#else
  append_scene_action(&SCENE->ACTIONS, ACTION);
#endif
}
#pragma pop

/* tu file BattleSceneReadSkills */
/* tu file BattleSceneReadStriker */
/* tu file BattleSceneReadTurn */
/* tu file BattleSceneReadLog */
/* tu file BattleSceneLighten */
/* tu file BattleSceneDarken */
/* tu file BattleSceneResetPlates */
/* tu file BattleScenePlayCamera */
/* tu file BattleSceneSelectCamera */
/* tu file BattleSceneSetPlates */
/* tu file BattleSceneDebugCamera */
/* tu file BattleSceneFollowCamera */
/* tu file BattleSceneRunState */
#pragma push
/* tu file BattleSceneReadSkills */
#pragma push
#pragma use_lmw_stmw on
#pragma opt_loop_invariants off

enum { ON_NONE = -1, ON_STRIKER, ON_TARGET, ON_BOTH };

// loads the effect of a skill before it is needed
static inline void preload(BattleScene800CB1F4 *SCENE, s32 SKILL) {
  if (SKILL >= 0 && (u32)SKILL < SCENE->SKILL_EFFECTS.SIZE) {
    StrRaw *NAME = &SCENE->SKILL_EFFECTS.DATA[SKILL];
    u32 LENGTH = strlen((char *)POOL(NO));
    if (StrCompare(NAME, 0, NAME->size, (char *)(STRING_ADDR_802797A8(POOL_NO)), LENGTH) != 0) {
#ifdef __MWERKS__
      char *EFFECT = StrChars(&SCENE->SKILL_EFFECTS.DATA[SKILL]);
#else
      char *EFFECT = StrChars(NAME);
#endif
      if (IdentFind(EFFECT) == 0) {
        ConsoleSetHidden(0);
      } else {
        MuEffectPreload(EFFECT);
        printf(POOL(LOG_PRELOAD), EFFECT);
      }
    }
  }
}

static inline void add_striker_skill(SceneAction *ACTION, s32 SKILL) {
  if (ACTION->STRIKER_SKILL_COUNT < 4) {
    ACTION->SKILLS[ACTION->STRIKER_SKILL_COUNT] = SKILL;
    ACTION->STRIKER_SKILL_COUNT++;
  } else {
    DebugPrint(POOL(LOG_TOO_MANY_SKILLS));
  }
}

static inline void add_target_skill(SceneAction *ACTION, s32 SKILL) {
  if (ACTION->TARGET_SKILL_COUNT < 4) {
    ACTION->TARGET_SKILLS[ACTION->TARGET_SKILL_COUNT] = SKILL;
    ACTION->TARGET_SKILL_COUNT++;
  } else {
    DebugPrint(POOL(LOG_TOO_MANY_SKILLS));
  }
}

#pragma force_active on
// reads the skills of a strike from the log, and whether the striker or the target shows each
void BattleSceneReadSkills(register BattleScene800CB1F4 *INPUT0, register SceneAction *INPUT1) {
  s32 SKILL;
  register SceneAction *ACTION;
  register BattleScene800CB1F4 *SCENE;
  s32 SHOWN_ON;
  s32 i;
  s32 TARGET_SKILL;
  register s32 COUNT;
  Battle8033AEACLog *LOG;
  u8 EVENT;
  s32 j;

#ifdef __MWERKS__
  asm { or SCENE, INPUT0, INPUT0; or ACTION, INPUT1, INPUT1 }
#else
  SCENE = INPUT0;
  ACTION = INPUT1;
#endif
  i = 0;
  LOG = INPUT0->LOG;
  COUNT = (s8)((Battle8033AEACEvent *)LOG)[LOG->pos + 1].ARGUMENT;
  LOG->pos++;
  ACTION->STRIKER_SKILL_COUNT = 0;
  ACTION->TARGET_SKILL_COUNT = 0;
  for (; i < COUNT; i++) {
    LOG = SCENE->LOG;
    EVENT = LOG->events[LOG->pos].EVENT;
#ifndef __MWERKS__
    SKILL = -1;
    SHOWN_ON = ON_NONE;
#endif
    switch (EVENT) {
    case EV_ATTACKER_SKILLS_NEGATED:
      SKILL = SHOW_NIHIL;
      SHOWN_ON = ON_TARGET;
      break;
    case EV_ATTACKER_FAIRNESS:
      SKILL = SHOW_FAIRNESS;
      SHOWN_ON = ON_STRIKER;
      break;
    case EV_DEFENDER_SKILLS_NEGATED:
      SKILL = SHOW_NIHIL;
      SHOWN_ON = ON_STRIKER;
      break;
    case EV_DEFENDER_FAIRNESS:
      SKILL = SHOW_FAIRNESS;
      SHOWN_ON = ON_TARGET;
      break;
    case EV_AMBUSH:
      SKILL = SHOW_AMBUSH;
      SHOWN_ON = ON_TARGET;
      break;
    case EV_FAIRNESS:
    case EV_RESIRE:
      SHOWN_ON = ON_NONE;
      break;
    case EV_STARTRICK:
    case EV_SUNTRICK:
    case EV_SUNMOON:
    case EV_CONTINUATION:
    case EV_GAMBLE:
    case EV_BLAVE:
    case EV_SNIPE:
    case EV_ANGER:
    case EV_MOONTRICK:
    case EV_BRIGHTNESS:
    case EV_RUMBLE:
    case EV_CHAOS:
    case EV_IMPACT:
    case EV_COUNTER:
    case EV_DEVIL:
    case EV_HEL:
    case EV_HERO:
      SKILL = EVENT - EV_FAIRNESS;
      SHOWN_ON = ON_STRIKER;
      break;
    case EV_WEAPONDESTROY:
    case EV_DEFENCE:
    case EV_WINGSHIELD:
    case EV_PRAY:
    case EV_POISON:
      SKILL = EVENT - EV_FAIRNESS;
      SHOWN_ON = ON_TARGET;
      break;
    case EV_ASSASSINATE:
      SKILL = SHOW_ASSASSINATE;
      TARGET_SKILL = SHOW_ASSASSINATE_TARGET;
      SHOWN_ON = ON_BOTH;
      break;
    }
    // aether shows no sol of its own
    if (SKILL == SHOW_SUNTRICK) {
      s32 LIMIT = ACTION->STRIKER_SKILL_COUNT;
      for (j = 0; j < LIMIT; j++) {
        if (ACTION->SKILLS[j] == SHOW_SUNMOON) {
          goto next;
        }
      }
    }
    if (SHOWN_ON == ON_STRIKER) {
      add_striker_skill(ACTION, SKILL);
      preload(SCENE, SKILL);
    } else if (SHOWN_ON == ON_TARGET) {
      add_target_skill(ACTION, SKILL);
      preload(SCENE, SKILL);
    } else if (SHOWN_ON == ON_BOTH) {
      add_striker_skill(ACTION, SKILL);
      add_target_skill(ACTION, TARGET_SKILL);
      preload(SCENE, SKILL);
      preload(SCENE, TARGET_SKILL);
    }
  next:
    SCENE->LOG->pos++;
  }
}
#pragma pop

/* tu file BattleSceneReadStriker */
#pragma push
static inline u8 next_event__7(Battle8033AEACLog *LOG) {
  return ((Battle8033AEACEvent *)LOG)[LOG->pos + 1].EVENT;
}

#pragma force_active on
// reads whose turn it is and sets up the action for that side. returns 1 when the side does nothing
s32 BattleSceneReadStriker(BattleScene800CB1F4 *SCENE, SceneAction *ACTION, s32 UNUSED1, s32 UNUSED2) {
  Actor8011848C *STRIKER;
  Actor8011848C *TARGET;
  void *TARGET_GAUGE;
  void *STRIKER_GAUGE;
  s32 SIDE;
  u8 FROM_RIGHT;

#ifndef __MWERKS__
  // the original leaves these unset when the log starts with a follow up
  STRIKER = NULL;
  TARGET = NULL;
  TARGET_GAUGE = NULL;
  STRIKER_GAUGE = NULL;
  SIDE = 0;
  FROM_RIGHT = 0;
#endif
  if ((s32)SCENE->ACTIONS.count != 0) {
    SceneAction *LAST = &SCENE->ACTIONS.data[SCENE->ACTIONS.count - 1];
    STRIKER = LAST->STRIKER;
    TARGET = LAST->TARGET;
    TARGET_GAUGE = LAST->TARGET_GAUGE;
    STRIKER_GAUGE = LAST->STRIKER_GAUGE;
    SIDE = LAST->SIDE;
    FROM_RIGHT = LAST->FROM_RIGHT;
  }
  switch (next_event__7(SCENE->LOG)) {
  case EV_ATTACKER_TURN:
    ACTION->STRIKER = SCENE->ATTACKER;
    ACTION->TARGET = SCENE->DEFENDER;
    ACTION->TARGET_GAUGE = SCENE->DEFENDER_GAUGE;
    ACTION->STRIKER_GAUGE = SCENE->ATTACKER_GAUGE;
    ACTION->SIDE = SCENE_ATTACKER;
    if (SCENE->ATTACKER_ON_RIGHT == 0) {
      ACTION->FROM_RIGHT = 0;
    } else {
      ACTION->FROM_RIGHT = 1;
    }
    ACTION->KIND = ACTION_ATTACK;
    break;
  case EV_DEFENDER_TURN:
    ACTION->STRIKER = SCENE->DEFENDER;
    ACTION->TARGET = SCENE->ATTACKER;
    ACTION->TARGET_GAUGE = SCENE->ATTACKER_GAUGE;
    ACTION->STRIKER_GAUGE = SCENE->DEFENDER_GAUGE;
    ACTION->SIDE = SCENE_DEFENDER;
    if (SCENE->ATTACKER_ON_RIGHT == 0) {
      ACTION->FROM_RIGHT = 1;
    } else {
      ACTION->FROM_RIGHT = 0;
    }
    ACTION->KIND = ACTION_ATTACK;
    break;
  case EV_SUPPORT_TURN:
    ACTION->STRIKER = SCENE->SUPPORT;
    ACTION->TARGET = SCENE->DEFENDER;
    ACTION->TARGET_GAUGE = SCENE->DEFENDER_GAUGE;
    ACTION->STRIKER_GAUGE = SCENE->ATTACKER_GAUGE;
    ACTION->SIDE = SCENE_SUPPORT;
    if (SCENE->ATTACKER_ON_RIGHT == 0) {
      ACTION->FROM_RIGHT = 0;
    } else {
      ACTION->FROM_RIGHT = 1;
    }
    ACTION->KIND = ACTION_ATTACK;
    break;
  // the damage a skill gives back: the last action the other way round
  case EV_COUNTER_TURN:
    ACTION->STRIKER = TARGET;
    ACTION->TARGET = STRIKER;
    ACTION->TARGET_GAUGE = STRIKER_GAUGE;
    ACTION->STRIKER_GAUGE = TARGET_GAUGE;
    if (SIDE != 0) {
      ACTION->SIDE = SCENE_ATTACKER;
    } else {
      ACTION->SIDE = SCENE_DEFENDER;
    }
    if (FROM_RIGHT != 0) {
      ACTION->FROM_RIGHT = 0;
    } else {
      ACTION->FROM_RIGHT = 1;
    }
    ACTION->KIND = ACTION_COUNTER;
    break;
  }
  SCENE->LOG->pos++;
  if (next_event__7(SCENE->LOG) == EV_FOLLOW_UP) {
    SCENE->LOG->pos++;
  }
  if (next_event__7(SCENE->LOG) == EV_NO_ACTION) {
    SCENE->LOG->pos++;
    return 1;
  }
  return 0;
}
#pragma pop

/* tu file BattleSceneReadTurn */
#pragma push
static inline u8 next_event_2(BattleScene800CB1F4 *SCENE) {
  return ((Battle8033AEACEvent *)SCENE->LOG)[SCENE->LOG->pos + 1].EVENT;
}

// an empty event is the end of the log, it gets an action of its own
static inline u8 add_end(BattleScene800CB1F4 *SCENE, SceneAction *ACTION, s32 EVENT) {
  if (EVENT == 0) {
    ACTION->KIND = ACTION_END;
#ifdef __MWERKS__
    (*(void (*)(void *arg0, SceneAction *arg1, s32 arg2, SceneAction *arg3))&SceneActionVectorInsert)(&SCENE->ACTIONS, &SCENE->ACTIONS.data[SCENE->ACTIONS.count], 1, ACTION);
#else
    append_scene_action(&SCENE->ACTIONS, ACTION);
#endif
    return 1;
  }
  return 0;
}

#pragma force_active on
// reads one turn from the log: its action, then its blocks of values, skills and the strike. returns 1 at the end of the log
s32 BattleSceneReadTurn(BattleScene800CB1F4 *SCENE) {
  SceneAction ACTION;
  u8 DONE;
  Battle8033AEACLog *LOG;
  s32 EVENTS;
  s32 EVENT;

  ACTION.STRIKER = SCENE->ATTACKER;
  ACTION.TARGET = SCENE->DEFENDER;
  ACTION.TARGET_GAUGE = SCENE->DEFENDER_GAUGE;
  ACTION.STRIKER_GAUGE = SCENE->ATTACKER_GAUGE;
  ACTION.SIDE = SCENE_ATTACKER;
  ACTION.FROM_RIGHT = 0;
  ACTION.KIND = ACTION_NONE;
  ACTION.RESULT = RESULT_HIT;
  ACTION.STRIKER_HP_CHANGE = 0;
  ACTION.TARGET_HP_CHANGE = 0;
  ACTION.FOLLOWS = 0;
  ACTION.FOLLOWED = 0;
  ACTION.STRIKER_SKILLS[3] = SHOW_NONE;
  ACTION.STRIKER_SKILLS[2] = SHOW_NONE;
  ACTION.STRIKER_SKILLS[1] = SHOW_NONE;
  ACTION.STRIKER_SKILLS[0] = SHOW_NONE;
  ACTION.TARGET_SKILLS[3] = SHOW_NONE;
  ACTION.TARGET_SKILLS[2] = SHOW_NONE;
  ACTION.TARGET_SKILLS[1] = SHOW_NONE;
  ACTION.TARGET_SKILLS[0] = SHOW_NONE;
  ACTION.STRIKER_SKILL_COUNT = 0;
  ACTION.TARGET_SKILL_COUNT = 0;
  EVENT = next_event_2(SCENE);
  if (EVENT == EV_ATTACKER_WON) {
    SCENE->LOG->pos++;
    EVENT = next_event_2(SCENE);
  }
  if (EVENT == EV_DEFENDER_WON) {
    SCENE->LOG->pos++;
    EVENT = next_event_2(SCENE);
  }
  if (add_end(SCENE, &ACTION, EVENT)) {
    return 1;
  }
  if ((*(u8 (*)(BattleScene800CB1F4 *arg0, SceneAction *arg1))&BattleSceneReadStriker)(SCENE, &ACTION)) {
    return 0;
  }
  DONE = 0;
  while (!DONE) {
    LOG = SCENE->LOG;
    switch (((Battle8033AEACEvent *)LOG)[LOG->pos + 1].EVENT) {
    case EV_BLOCK_VALUES:
      EVENTS = (s8)LOG->events[LOG->pos].ARGUMENT;
      SCENE->LOG->pos++;
      // nothing to show, jumps over the block
      if (EVENTS != 0) {
        SCENE->LOG->pos = EVENTS + SCENE->LOG->pos;
      }
      break;
    case EV_BLOCK_SKILLS:
      (*(void (*)(BattleScene800CB1F4 *arg0, SceneAction *arg1))&BattleSceneReadSkills)(SCENE, &ACTION);
      break;
    case EV_BLOCK_HIT:
      BattleSceneReadStrike(SCENE, &ACTION);
      break;
    default:
      DONE = 1;
      break;
    }
  }
  EVENT = next_event_2(SCENE);
  if (EVENT == EV_EXP_BEFORE) {
    SCENE->LOG->pos++;
    EVENT = next_event_2(SCENE);
  }
  if (EVENT == EV_EXP_GAINED) {
    SCENE->EXP_GAINED = (s8)((Battle8033AEACEvent *)SCENE->LOG)[SCENE->LOG->pos + 1].ARGUMENT;
    SCENE->LOG->pos++;
  }
  return 0;
}
#pragma pop

/* tu file BattleSceneReadLog */
#pragma push
PORT_C_ENTRY void BattleLogReset(s16 *LOG);

#pragma opt_propagation off
#pragma force_active on
// turns the battle log into the actions of the scene
void BattleSceneReadLog(BattleScene800CB1F4 *SCENE) {
  SceneAction ACTION;
  s32 DONE;
  Battle8033AEACLog *LOG;
  u8 AT_END;
  s32 EVENTS;
  s32 EVENT;
  Battle8033AEACEvent *ENTRY;
  s32 SKIP;
  s32 OFFSET;

  AT_END = 0;
  LOG = SCENE->LOG;
  BattleLogReset(&LOG->pos);
  DONE = 0;
  ACTION.STRIKER = SCENE->ATTACKER;
  ACTION.TARGET = SCENE->DEFENDER;
  ACTION.TARGET_GAUGE = SCENE->DEFENDER_GAUGE;
  ACTION.STRIKER_GAUGE = SCENE->ATTACKER_GAUGE;
  ACTION.SIDE = DONE;
  ACTION.FROM_RIGHT = DONE;
  ACTION.KIND = ACTION_NONE;
  ACTION.RESULT = DONE;
  ACTION.STRIKER_HP_CHANGE = DONE;
  ACTION.TARGET_HP_CHANGE = DONE;
  ACTION.FOLLOWS = DONE;
  ACTION.FOLLOWED = DONE;
  ACTION.STRIKER_SKILLS[3] = SHOW_NONE;
  ACTION.STRIKER_SKILLS[2] = SHOW_NONE;
  ACTION.STRIKER_SKILLS[1] = SHOW_NONE;
  ACTION.STRIKER_SKILLS[0] = SHOW_NONE;
  ACTION.TARGET_SKILLS[3] = SHOW_NONE;
  ACTION.TARGET_SKILLS[2] = SHOW_NONE;
  ACTION.TARGET_SKILLS[1] = SHOW_NONE;
  ACTION.TARGET_SKILLS[0] = SHOW_NONE;
  ACTION.STRIKER_SKILL_COUNT = DONE;
  ACTION.TARGET_SKILL_COUNT = DONE;

  // skills that begin with the fight, before anyone strikes
  while (!(u8)DONE) {
    Battle8033AEACLog *BLOCK = SCENE->LOG;
    switch (((Battle8033AEACEvent *)BLOCK)[BLOCK->pos + 1].EVENT) {
    case EV_BLOCK_VALUES:
      EVENTS = (s8)BLOCK->events[BLOCK->pos].ARGUMENT;
      SCENE->LOG->pos++;
      if (EVENTS != 0) {
        SCENE->LOG->pos = EVENTS + SCENE->LOG->pos;
      }
      break;
    case EV_BLOCK_SKILLS:
      (*(void (*)(BattleScene800CB1F4 *arg0, SceneAction *arg1))&BattleSceneReadSkills)(SCENE, &ACTION);
      break;
    case EV_BLOCK_HIT:
      BattleSceneReadStrike(SCENE, &ACTION);
      break;
    default:
      DONE = 1;
      break;
    }
  }
#ifdef __MWERKS__
  (*(void (*)(void *arg0, SceneAction *arg1, s32 arg2, SceneAction *arg3))&SceneActionVectorInsert)(&SCENE->ACTIONS, &SCENE->ACTIONS.data[SCENE->ACTIONS.count], 1, &ACTION);
#else
  append_scene_action(&SCENE->ACTIONS, &ACTION);
#endif

  // goes to the end of the starting values
  OFFSET = LOG->pos * 4;
  OFFSET += 4;
  ENTRY = (Battle8033AEACEvent *)((u8 *)LOG + OFFSET);
  EVENT = ENTRY->EVENT;
  SKIP = (s8)ENTRY->ARGUMENT;
  while (EVENT != EV_VALUES_SET) {
    LOG->pos++;
    if (SKIP != 0) {
      LOG->pos = SKIP + LOG->pos;
    }
    EVENT = LOG->events[LOG->pos].EVENT;
    SKIP = (s8)LOG->events[LOG->pos].ARGUMENT;
  }
  LOG->pos++;
  EVENT = ((Battle8033AEACEvent *)LOG)[LOG->pos + 1].EVENT;
  if (EVENT == EV_ATTACKER_TURN || EVENT == EV_SUPPORT_TURN) {
    SCENE->FIRST_FROM_RIGHT = 0;
    if (SCENE->ATTACKER_ON_RIGHT == 0) {
      SCENE->FIRST_FROM_RIGHT = 0;
    } else {
      SCENE->FIRST_FROM_RIGHT = 1;
    }
  } else {
    if (SCENE->ATTACKER_ON_RIGHT == 0) {
      SCENE->FIRST_FROM_RIGHT = 1;
    } else {
      SCENE->FIRST_FROM_RIGHT = 0;
    }
  }

  while (!AT_END) {
    AT_END = (*(u8 (*)(BattleScene800CB1F4 *arg0))&BattleSceneReadTurn)(SCENE);
  }
  BattleSceneDumpActions(SCENE);
  SCENE->NEXT_ACTION = 0;
}
#pragma pop

/* tu file BattleSceneLighten */
#pragma push
#pragma force_active on
// fades the scene back to its full light
void BattleSceneLighten(void *SCENE, s32 FRAMES, s32 PRIORITY) {
  GXColor COLOR;
  COLOR.r = 0x80;
  COLOR.g = 0x80;
  COLOR.b = 0x80;
  COLOR.a = 0xff;
  BattleLightChange(COLOR, FRAMES, lbl_80375B2C, PRIORITY);
}
#pragma pop

/* tu file BattleSceneDarken */
#pragma push
#pragma force_active on
// darkens everything but the fighters, as BattleSceneShowSkill does
#ifdef __MWERKS__
void BattleSceneDarken(BattleScene800CB1F4 *SCENE, s32 FRAMES, s32 PRIORITY) {
  GXColor COLOR;
  void *WEAPON;
  s32 SHADE;
  COLOR.a = 0xFF;
  SHADE = lbl_80376528->MAGIC_FADE;
  COLOR.r = SHADE;
  COLOR.g = SHADE;
  COLOR.b = SHADE;
  BattleLightChange(COLOR, FRAMES, lbl_80375B2C, PRIORITY);
  if (SCENE->ATTACKER != NULL) {
    BattleLightAddActor((void *)ActorWidgetGetNode(SCENE->ATTACKER));
    WEAPON = (void *)BattleActorGetWeapon(ACTOR_ATTACHMENT(SCENE->ATTACKER));
    if (WEAPON != NULL && (*(void *(*)(void *arg0))&ActorWidgetGetNode)(WEAPON) != NULL) {
      BattleLightAddActor((void *)ActorWidgetGetNode(WEAPON));
    }
  }
  if (SCENE->DEFENDER != NULL) {
    BattleLightAddActor((void *)ActorWidgetGetNode(SCENE->DEFENDER));
    WEAPON = (void *)BattleActorGetWeapon(ACTOR_ATTACHMENT(SCENE->DEFENDER));
    if (WEAPON != NULL && (*(void *(*)(void *arg0))&ActorWidgetGetNode)(WEAPON) != NULL) {
      BattleLightAddActor((void *)ActorWidgetGetNode(WEAPON));
    }
  }
  if (SCENE->SUPPORT != NULL) {
    BattleLightAddActor((void *)ActorWidgetGetNode(SCENE->SUPPORT));
    WEAPON = (void *)BattleActorGetWeapon(ACTOR_ATTACHMENT(SCENE->SUPPORT));
    if (WEAPON != NULL && (*(void *(*)(void *arg0))&ActorWidgetGetNode)(WEAPON) != NULL) {
      BattleLightAddActor((void *)ActorWidgetGetNode(WEAPON));
    }
  }
}
#else
void BattleSceneDarken(BattleScene800CB1F4 *SCENE, s32 FRAMES, s32 PRIORITY) {
  const u8 SHADE = lbl_80376528->MAGIC_FADE;
  BattleLightChange(GXColor{SHADE, SHADE, SHADE, 0xFF}, FRAMES, lbl_80375B2C, PRIORITY);
  relight_actor(SCENE->ATTACKER);
  relight_actor(SCENE->DEFENDER);
  relight_actor(SCENE->SUPPORT);
}
#endif
#pragma pop

/* tu file BattleSceneResetPlates */
#pragma push
#ifdef __MWERKS__
void LayoutFadeLayer(struct Layout800E8D50 *LAYOUT, const void *NAME, s32 FRAMES, f32 DELTA);
#endif
void *LayoutFindLayer(void *arg0, void *arg1);

#ifdef __MWERKS__
static inline void show_layer(void *SCENE, u8 *NAME) {
  u8 NAME_TEXT[0xC];
  u8 ALLOCATOR[4];
  (*(void (*)(void *, void *, void *))&__ct__3StrFPCcRC5Alloc)(NAME_TEXT, NAME, ALLOCATOR);
  LayoutFadeLayer(((BattleScene800CB1F4 *)SCENE)->LAYOUT, NAME_TEXT, 1, (1.0f));
  (*(void (*)(void *, s32))&__dt__3StrFv)(NAME_TEXT, -1);
}
#else
static inline struct ResIface *cb_resources(void *SCENE) {
  return static_cast<BattleScene800CB1F4 *>(SCENE)->LAYOUT;
}

static inline void show_layer(void *SCENE, u8 *NAME) {
  StrRaw NAME_TEXT;
  port_str_init(&NAME_TEXT, (const char *)NAME);
  LayoutFadeLayer(cb_resources(SCENE), &NAME_TEXT, 1, 1.0f);
  port_str_destroy(&NAME_TEXT, -1);
}
#endif

#ifdef __MWERKS__
static inline void move_layer(void *SCENE, u8 *NAME, s32 X) {
  u8 NAME_TEXT[0xC];
  u8 ALLOCATOR[4];
  (*(void (*)(void *, void *, void *))&__ct__3StrFPCcRC5Alloc)(NAME_TEXT, NAME, ALLOCATOR);
  ((Layer800DC908 *)LayoutFindLayer(((BattleScene800CB1F4 *)SCENE)->LAYOUT, NAME_TEXT))->SIZE[0] = X;
  (*(void (*)(void *, s32))&__dt__3StrFv)(NAME_TEXT, -1);
}
#else
static inline void move_layer(void *SCENE, u8 *NAME, s32 X) {
  StrRaw NAME_TEXT;
  port_str_init(&NAME_TEXT, (const char *)NAME);
  Layer800DC908 *LAYER = LayoutFindLayer(cb_resources(SCENE), &NAME_TEXT);
  LAYER->SIZE[0] = X;
  port_str_destroy(&NAME_TEXT, -1);
}
#endif

#pragma opt_common_subs off
#pragma force_active on
// puts the two name plates in place
void BattleSceneResetPlates(void *OWNER) {
  BattleScene800CB1F4 *SCENE = (BattleScene800CB1F4 *)OWNER;
  SCENE->PLATE_OFFSET = SCENE->PLATE_SPEED = SCENE->PLATE_BRAKE = 0.0f;
  show_layer(OWNER, (u8 *)POOL(NAME_PLATE_L));
  show_layer(OWNER, (u8 *)POOL(NAME_PLATE_R));
  move_layer(OWNER, (u8 *)POOL(NAME_PLATE_L), 0);
  move_layer(OWNER, (u8 *)POOL(NAME_PLATE_R), 0);
}
#pragma pop

/* tu file BattleScenePlayCamera */
#pragma push
#ifdef __MWERKS__
s32 LayoutPlayCamera(void *arg0, const StrRaw *arg1, s32 arg2, s32 arg3, s32 arg4);
#endif
u8 BattleActorHasOwnCamera(void *);

#pragma force_active on
// plays a camera animation for the current action, unless the motion of ACTOR has brought its own camera (OWN_CAMERA)
void BattleScenePlayCamera(u8 *OWNER, sptr NAME, void *ACTOR) {
  BattleScene800CB1F4 *SCENE = (BattleScene800CB1F4 *)OWNER;
  if (SCENE->CAMERA_ANIMATED != 0) {
    if (ACTOR == NULL) {
      LayoutPlayCamera(SCENE->LAYOUT, (const StrRaw *)NAME, SCENE->SIDE, SCENE->FROM_RIGHT, SCENE->FROM_RIGHT);
    } else if (!BattleActorHasOwnCamera(ACTOR)) {
      LayoutPlayCamera(SCENE->LAYOUT, (const StrRaw *)NAME, SCENE->SIDE, SCENE->FROM_RIGHT, SCENE->FROM_RIGHT);
    }
  }
}
#pragma pop

/* tu file BattleSceneSelectCamera */
#pragma push
struct Obj__13;
struct Str83CC;
PORT_C_BEGIN
s32 LayoutSelectCamera(void *, struct Str83CC *);
PORT_C_END

#pragma force_active on
// switches to another camera
void BattleSceneSelectCamera(void *OWNER, struct Str83CC *NAME) {
    BattleScene800CB1F4 *SCENE = (BattleScene800CB1F4 *)OWNER;
    if (SCENE->CAMERA_ANIMATED != 0) {
        LayoutSelectCamera(SCENE->LAYOUT, NAME);
    }
}
#pragma pop

/* tu file BattleSceneSetPlates */
#pragma push
// the reads are a macro on purpose. mwcc starts a new pcode block at the first statement after 100 generated instructions, so the per-read instruction count decides where the scheduler hoists the lis/addi of lbl_8033AEAC
#pragma cplusplus on
#pragma use_lmw_stmw on

#include "game/proto/widget_functions.h"
extern "C" {
#ifdef __MWERKS__
struct Picture800E2BBC;
Picture800E2BBC *LayoutFindPicture(Layout800E8D50 *LAYOUT, const Str &NAME);
#else
#include "game/battle/lens_flare_record.h"
#endif
}

#ifdef __MWERKS__
#define findGaugePicture(LAYOUT, NAME) LayoutFindPicture(LAYOUT, NAME)
#else
static inline Picture800E2BBC *findGaugePicture(Layout800E8D50 *LAYOUT, const Str &NAME) {
  const StrRaw VIEW = {NAME.a, NAME.b, NAME.p};
  return static_cast<Picture800E2BBC *>(LayoutFindPicture(LAYOUT, &VIEW));
}
#endif

#define READ_VALUE(TO) TO = (s8)((s16 *)LOG)[LOG->pos * 2 + 3]; LOG->pos = LOG->pos + 1;

extern "C" {
#ifdef __MWERKS__
// the colours of a side's hp and name plates, by its faction
static inline void color_plate(void *HP, void *NAME, void *HP_ADD, s32 FACTION) {
  s32 OFFSET = FACTION * 4;
  s32 *TILES = (*(s32 (*)[])&lbl_80297A44);
  PictureSetCell(HP, *(s32 *)((u8 *)TILES + OFFSET));
  PictureSetCell(NAME, *(s32 *)((u8 *)(*(s32 (*)[])&lbl_80297A54) + OFFSET));
  PictureSetCell(HP_ADD, *(s32 *)((u8 *)TILES + OFFSET));
}
#else
static inline void color_plate(Picture800E2BBC *HP, Picture800E2BBC *NAME, Picture800E2BBC *HP_ADD, s32 FACTION) {
  PictureSetCell(HP, lbl_80297A44[FACTION]);
  PictureSetCell(NAME, lbl_80297A54[FACTION]);
  PictureSetCell(HP_ADD, lbl_80297A44[FACTION]);
}
#endif
}

#pragma opt_common_subs off
#pragma opt_propagation off
#pragma force_active on
#pragma push
extern "C" {
// fills the plates of both sides from the values at the start of the log: hp, attack, hit and critical, in the colours of their
// factions. the hit number is less the other side's defense, the attack is not, which looks like a mix up in the original
void BattleSceneSetPlates(BattleScene800CB1F4 *SCENE) {
  void *ATTACKER_ATTACK_NUMBER;
  void *ATTACKER_HIT_NUMBER;
  void *ATTACKER_CRITICAL_NUMBER;
  void *DEFENDER_ATTACK_NUMBER;
  void *DEFENDER_HIT_NUMBER;
  void *DEFENDER_CRITICAL_NUMBER;
  Picture800E2BBC *ATTACKER_HP_PLATE, *ATTACKER_NAME_PLATE, *ATTACKER_HP_ADD, *DEFENDER_HP_PLATE, *DEFENDER_NAME_PLATE, *DEFENDER_HP_ADD;

  s32 ATTACKER_MAX_HP;
  s32 ATTACKER_HP;
  s32 ATTACKER_ATTACK;
  s32 ATTACKER_DEFENSE;
  s32 ATTACKER_HIT;
  s32 ATTACKER_CRITICAL;
  s32 DEFENDER_MAX_HP;
  s32 DEFENDER_HP;
  s32 DEFENDER_ATTACK;
  s32 DEFENDER_DEFENSE;
  s32 DEFENDER_HIT;
  s32 DEFENDER_CRITICAL;
  s32 ATTACKER_FACTION;
  s32 DEFENDER_FACTION;
  Battle8033AEACLog *LOG = SCENE->LOG;

  if (PREVIEW_IS_OPEN) {
    ATTACKER_DEFENSE = 0;
    ATTACKER_FACTION = 0;
    DEFENDER_DEFENSE = 0;
    ATTACKER_HP = lbl_80375B24->SIDES[0].HP;
    DEFENDER_FACTION = 1;
    DEFENDER_HP = lbl_80375B24->SIDES[1].HP;
    ATTACKER_ATTACK = lbl_80375B24->SIDES[0].DAMAGE;
    ATTACKER_MAX_HP = ATTACKER_HP;
    ATTACKER_HIT = lbl_80375B24->SIDES[0].HIT;
    DEFENDER_MAX_HP = DEFENDER_HP;
    ATTACKER_CRITICAL = lbl_80375B24->SIDES[0].CRITICAL;
    DEFENDER_ATTACK = lbl_80375B24->SIDES[1].DAMAGE;
    DEFENDER_HIT = lbl_80375B24->SIDES[1].HIT;
    DEFENDER_CRITICAL = lbl_80375B24->SIDES[1].CRITICAL;
  } else {
    Battle8033AEACEvent *ENTRY = &LOG->events[LOG->pos];
    s32 EVENT = ENTRY->EVENT;
    s32 SKIP = (s8)ENTRY->ARGUMENT;
    while (EVENT != EV_BLOCK_VALUES) {
      LOG->pos++;
      if (SKIP != 0) {
        LOG->pos = SKIP + LOG->pos;
      }
      { Battle8033AEACEvent *NEXT_ENTRY = ((Battle8033AEACEvent *)LOG) + LOG->pos; EVENT = NEXT_ENTRY[1].EVENT; SKIP = (s8)NEXT_ENTRY[1].ARGUMENT; }
    }
    LOG->pos++;
    READ_VALUE(ATTACKER_MAX_HP)
    READ_VALUE(ATTACKER_HP)
    READ_VALUE(ATTACKER_ATTACK)
    READ_VALUE(ATTACKER_DEFENSE)
    READ_VALUE(ATTACKER_HIT)
    READ_VALUE(ATTACKER_CRITICAL)
    READ_VALUE(DEFENDER_MAX_HP)
    READ_VALUE(DEFENDER_HP)
    READ_VALUE(DEFENDER_ATTACK)
    READ_VALUE(DEFENDER_DEFENSE)
    READ_VALUE(DEFENDER_HIT)
    READ_VALUE(DEFENDER_CRITICAL)
    ATTACKER_FACTION = lbl_8033AEAC.sides[0].unit.GROUP->FACTION;
    DEFENDER_FACTION = lbl_8033AEAC.sides[1].unit.GROUP->FACTION;
  }

  // the left and right widgets change places with the attacker
  if (SCENE->ATTACKER_ON_RIGHT == 0) {
    ATTACKER_ATTACK_NUMBER = SCENE->LAYOUT->v2(POOL(NUMBER), POOL(ATTACK_NUMBER_L));
    ATTACKER_HIT_NUMBER = SCENE->LAYOUT->v2(POOL(NUMBER), POOL(HIT_NUMBER_L));
    ATTACKER_CRITICAL_NUMBER = SCENE->LAYOUT->v2(POOL(NUMBER), POOL(CRITICAL_NUMBER_L));
    DEFENDER_ATTACK_NUMBER = SCENE->LAYOUT->v2(POOL(NUMBER), POOL(ATTACK_NUMBER_R));
    DEFENDER_HIT_NUMBER = SCENE->LAYOUT->v2(POOL(NUMBER), POOL(HIT_NUMBER_R));
    DEFENDER_CRITICAL_NUMBER = SCENE->LAYOUT->v2(POOL(NUMBER), POOL(CRITICAL_NUMBER_R));
    ATTACKER_HP_PLATE = findGaugePicture(SCENE->LAYOUT, Str(POOL(HP_WINDOW_L)));
    ATTACKER_NAME_PLATE = findGaugePicture(SCENE->LAYOUT, Str(POOL(NAME_WINDOW_L)));
    ATTACKER_HP_ADD = findGaugePicture(SCENE->LAYOUT, Str(POOL(HP_WINDOW_L_ADD)));
    DEFENDER_HP_PLATE = findGaugePicture(SCENE->LAYOUT, Str(POOL(HP_WINDOW_R)));
    DEFENDER_NAME_PLATE = findGaugePicture(SCENE->LAYOUT, Str(POOL(NAME_WINDOW_R)));
    DEFENDER_HP_ADD = findGaugePicture(SCENE->LAYOUT, Str(POOL(HP_WINDOW_R_ADD)));
  } else {
    ATTACKER_ATTACK_NUMBER = SCENE->LAYOUT->v2(POOL(NUMBER), POOL(ATTACK_NUMBER_R));
    ATTACKER_HIT_NUMBER = SCENE->LAYOUT->v2(POOL(NUMBER), POOL(HIT_NUMBER_R));
    ATTACKER_CRITICAL_NUMBER = SCENE->LAYOUT->v2(POOL(NUMBER), POOL(CRITICAL_NUMBER_R));
    DEFENDER_ATTACK_NUMBER = SCENE->LAYOUT->v2(POOL(NUMBER), POOL(ATTACK_NUMBER_L));
    DEFENDER_HIT_NUMBER = SCENE->LAYOUT->v2(POOL(NUMBER), POOL(HIT_NUMBER_L));
    DEFENDER_CRITICAL_NUMBER = SCENE->LAYOUT->v2(POOL(NUMBER), POOL(CRITICAL_NUMBER_L));
    ATTACKER_HP_PLATE = findGaugePicture(SCENE->LAYOUT, Str(POOL(HP_WINDOW_R)));
    ATTACKER_NAME_PLATE = findGaugePicture(SCENE->LAYOUT, Str(POOL(NAME_WINDOW_R)));
    ATTACKER_HP_ADD = findGaugePicture(SCENE->LAYOUT, Str(POOL(HP_WINDOW_R_ADD)));
    DEFENDER_HP_PLATE = findGaugePicture(SCENE->LAYOUT, Str(POOL(HP_WINDOW_L)));
    DEFENDER_NAME_PLATE = findGaugePicture(SCENE->LAYOUT, Str(POOL(NAME_WINDOW_L)));
    DEFENDER_HP_ADD = findGaugePicture(SCENE->LAYOUT, Str(POOL(HP_WINDOW_L_ADD)));
  }

  GaugeSetHP(SCENE->ATTACKER_GAUGE, ATTACKER_HP, ATTACKER_MAX_HP);
  NumberSetValue(ATTACKER_ATTACK_NUMBER, ATTACKER_ATTACK);
  NumberSetValue(ATTACKER_HIT_NUMBER, ATTACKER_HIT - DEFENDER_DEFENSE);
  NumberSetValue(ATTACKER_CRITICAL_NUMBER, ATTACKER_CRITICAL);
  color_plate(ATTACKER_HP_PLATE, ATTACKER_NAME_PLATE, ATTACKER_HP_ADD, ATTACKER_FACTION);
  GaugeSetHP(SCENE->DEFENDER_GAUGE, DEFENDER_HP, DEFENDER_MAX_HP);
  NumberSetValue(DEFENDER_ATTACK_NUMBER, DEFENDER_ATTACK);
  NumberSetValue(DEFENDER_HIT_NUMBER, DEFENDER_HIT - ATTACKER_DEFENSE);
  NumberSetValue(DEFENDER_CRITICAL_NUMBER, DEFENDER_CRITICAL);
  color_plate(DEFENDER_HP_PLATE, DEFENDER_NAME_PLATE, DEFENDER_HP_ADD, DEFENDER_FACTION);
  SCENE->EXP_GAINED = 0;
}
#pragma force_active off
}
#pragma pop
#pragma force_active off
#pragma pop

/* tu file BattleSceneDebugCamera */
#pragma push
// the products are named before K multiplies them, which fixes the float registers
#pragma cplusplus on

// changes the opacity of a layer by DELTA in each of the next FRAMES frames
#ifdef __MWERKS__
#define animateLayer(LAYOUT, NAME, FRAMES, DELTA) LayoutFadeLayer(LAYOUT, &static_cast<const Str &>(NAME), FRAMES, DELTA)
#else
static inline void animateLayer(Layout800E8D50 *LAYOUT, const Str &NAME, s32 FRAMES, f32 DELTA) {
  const StrRaw VIEW = {NAME.a, NAME.b, NAME.p};
  LayoutFadeLayer(LAYOUT, &VIEW, FRAMES, DELTA);
}
#endif

#include "game/battle/scene_vec.h"

extern "C" {
void ToolWinShow(void *arg0);
void ToolWinHide(void *arg0);
void ToolWinUpdate(u8 *arg0);
}
#ifdef __MWERKS__
extern "C" {
Str CameraEditorGetCamera(Mgr801CC758 *arg0);
}
#endif
extern "C" {
BattleCamera *LayoutFindCamera(void *mgr, const Str &name);
}
// the Str class and StrRaw are the same 12 byte record (PORT_LAYOUT in str.h)
static inline BattleCamera *LayoutFindCamera(void *mgr, const StrRaw *name) {
  return LayoutFindCamera(mgr, *reinterpret_cast<const Str *>(name));
}
extern "C" {
void LayoutSetCameraAnimated(void *mgr, u8 v);
u8 SceneCameraPointsForward(BattleCamera *c);
void SceneCameraSetOffset(BattleCamera *c, f32 x, f32 y, f32 z);
}
// mwcc returns a SceneVec3 through a hidden pointer, the host calls the out-pointer definition
#ifdef __MWERKS__
extern "C" {
SceneVec3 SceneCameraGetOffset(BattleCamera *c);
SceneVec3 SceneWidgetGetPosition(BattleCamera *c);
SceneVec3 SceneWidgetGetDirection(BattleCamera *c);
SceneVec3 SceneWidgetGetRotation(BattleCamera *c);
}
#define CAMERA_VEC(V, FN, CAM) const SceneVec3 &V = FN(CAM)
#else
extern "C" {
void SceneCameraGetOffset(SceneVec3 *OUT, BattleCamera *c);
void SceneWidgetGetPosition(SceneVec3 *OUT, BattleCamera *c);
void SceneWidgetGetDirection(SceneVec3 *OUT, BattleCamera *c);
void SceneWidgetGetRotation(SceneVec3 *OUT, BattleCamera *c);
}
#define CAMERA_VEC(V, FN, CAM) \
  SceneVec3 V;                    \
  FN(&V, CAM)
#endif
extern "C" {
f32 SceneCameraGetDistance(BattleCamera *c);
void SceneCameraSetDistance(BattleCamera *c, f32 f);
#ifdef PORT_GAME_SDK
void PSMTXRotRad(f32 (*m)[4], s32 axis, f32 a);
void PSMTXMultVec(const f32 (*m)[4], const SceneVec3 *src, SceneVec3 *dst);
#endif
void BattleActorDrawDebugText(Actor8011848C *ACTOR, s32 arg1, s32 arg2);
// the cameras that look at one side, camCharaL0 and camCharaR0
extern char *lbl_803750E8[2];
// the next entry of lbl_803750E8
extern s32 lbl_80375B38;
extern s8 lbl_80375B3C;

static inline void set_text__31(StrRaw *STRING, const char *TEXT) {
  StrAssignChars(STRING, (sptr)TEXT, strlen(TEXT));
}

static inline s32 compare_text__31(StrRaw *STRING, const char *TEXT) {
  u32 LENGTH = strlen(TEXT);
  return StrCompare(STRING, 0, STRING->size, TEXT, LENGTH);
}
}

#ifdef __MWERKS__
#define showCameraMenu(MENU) ToolWinShow(&(MENU)->PREFIX)
#define hideCameraMenu(MENU) ToolWinHide(&(MENU)->PREFIX)
#define cameraMenuHidden(MENU) ((MENU)->PREFIX.ACTIVE == 0)
#else
#define showCameraMenu(MENU) port_camera_menu_visible(MENU, 1)
#define hideCameraMenu(MENU) port_camera_menu_visible(MENU, 0)
#define cameraMenuHidden(MENU) ((MENU) == NULL || (MENU)->ACTIVE == 0)
#endif

#pragma opt_common_subs off
#pragma force_active on
#pragma push
extern "C" {
// the camera editor of the debug battle: picks a camera, moves it with the pad and prints where it is
void BattleSceneDebugCamera(BattleScene800CB1F4 *SCENE) {
  f32 MATRIX[3][4];
  char LINE[0x40];
  SceneVec3 RIGHT;
  u32 PRESSED;
  u32 HELD;
  Pad802F9918 *SECOND_PLAYER;
  BattleCamera *CAMERA;
  f32 Z;
  f32 Y;
  f32 FORWARD_X;
  f32 X;
  f32 RIGHT_Z;
  f32 RIGHT_X;
  f32 ROLL;
  f32 SPEED;
  f32 YAW;
  f32 PITCH;
  f32 DISTANCE;
  f32 FORWARD_Z;

  if (!lbl_80375B3C) {
    lbl_80375B38 = 0;
    lbl_80375B3C = 1;
  }
  SPEED = (1.0f);
  HELD = PLAYER_PAD->held;
  PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
  SECOND_PLAYER = PadGet(1);

  // b on the second pad hides the plates
  if (SECOND_PLAYER->held & (SECOND_PLAYER->prev ^ SECOND_PLAYER->held) & 0x200) {
    if (SCENE->PLATES_HIDDEN == 0) {
      animateLayer(SCENE->LAYOUT, Str(POOL(WINDOW)), 1, lbl_80376528->FADE_OUT_DIE_TALK);
      animateLayer(SCENE->LAYOUT, Str(POOL(CAPTION)), 1, lbl_80376528->FADE_OUT_DIE_TALK);
      SCENE->PLATES_HIDDEN = 1;
    } else {
      animateLayer(SCENE->LAYOUT, Str(POOL(WINDOW)), 1, lbl_80376528->FADE_IN_DIE_TALK);
      animateLayer(SCENE->LAYOUT, Str(POOL(CAPTION)), 1, lbl_80376528->FADE_IN_DIE_TALK);
      SCENE->PLATES_HIDDEN = 0;
    }
  }

  // z opens and closes the editor, b its menu, x and y go to the fixed cameras
  if (PRESSED & 0x10) {
    if (SCENE->CAMERA_EDITOR == 0) {
      SCENE->CAMERA_EDITOR = 1;
      SCENE->CAMERA_TEXT = 1;
      showCameraMenu(CAMERA_EDITOR_WINDOW);
      SCENE->CAMERA_ANIMATED = 0;
      LayoutSetCameraAnimated(SCENE->LAYOUT, SCENE->CAMERA_ANIMATED);
    } else {
      SCENE->CAMERA_EDITOR = 0;
      SCENE->CAMERA_TEXT = 0;
      hideCameraMenu(CAMERA_EDITOR_WINDOW);
      set_text__31(&SCENE->CAMERAS[CAMERA_EDIT], POOL(EMPTY));
      SCENE->CAMERA_ANIMATED = 1;
      LayoutSetCameraAnimated(SCENE->LAYOUT, SCENE->CAMERA_ANIMATED);
    }
    SCENE->CAMERA_TEXT = 1;
  }
  if (PRESSED & 0x200) {
    if (cameraMenuHidden(CAMERA_EDITOR_WINDOW)) {
      showCameraMenu(CAMERA_EDITOR_WINDOW);
    } else {
      hideCameraMenu(CAMERA_EDITOR_WINDOW);
    }
  }
  if (SCENE->CAMERA_EDITOR != 0) {
#ifdef __MWERKS__
    ToolWinUpdate(((u8 *)CAMERA_EDITOR_WINDOW));
    (*(void (*)(StrRaw *d, const Str &s, u32 pos, u32 n))&StrAssign)(&SCENE->CAMERAS[CAMERA_EDIT], CameraEditorGetCamera(CAMERA_EDITOR_WINDOW), 0, -1);
#else
    const Pad802F9918 *CONTROLLER = PLAYER_PAD;
    port_camera_menu_input(CAMERA_EDITOR_WINDOW, CONTROLLER->held, CONTROLLER->held & (CONTROLLER->prev ^ CONTROLLER->held), CONTROLLER->trig);
    StrRaw NAME;
    CameraEditorGetCamera(&NAME, CAMERA_EDITOR_WINDOW);
    set_text__31(&SCENE->CAMERAS[CAMERA_EDIT], NAME.data);
    __dt__3StrFv(&NAME, -1);
#endif
    (*(s32 (*)(void *mgr, StrRaw *name))&LayoutSelectCamera)(SCENE->LAYOUT, &SCENE->CAMERAS[CAMERA_EDIT]);
  }
  if (PRESSED & 0x400) {
    set_text__31(&SCENE->CAMERAS[CAMERA_EDIT], POOL(CAM0));
    (*(s32 (*)(void *mgr, StrRaw *name))&LayoutSelectCamera)(SCENE->LAYOUT, &SCENE->CAMERAS[CAMERA_EDIT]);
    SCENE->CAMERA_ANIMATED = 0;
    LayoutSetCameraAnimated(SCENE->LAYOUT, SCENE->CAMERA_ANIMATED);
    SCENE->CAMERA_EDITOR = 0;
    hideCameraMenu(CAMERA_EDITOR_WINDOW);
  }
  if (PRESSED & 0x800) {
    set_text__31(&SCENE->CAMERAS[CAMERA_EDIT], lbl_803750E8[lbl_80375B38++]);
    (*(s32 (*)(void *mgr, StrRaw *name))&LayoutSelectCamera)(SCENE->LAYOUT, &SCENE->CAMERAS[CAMERA_EDIT]);
    SCENE->CAMERA_ANIMATED = 0;
    LayoutSetCameraAnimated(SCENE->LAYOUT, SCENE->CAMERA_ANIMATED);
    if (lbl_80375B38 >= 2) {
      lbl_80375B38 = 0;
    }
  }

  // the pad moves the camera
  if (compare_text__31(&SCENE->CAMERAS[CAMERA_EDIT], POOL(EMPTY)) != 0) {
    CAMERA = LayoutFindCamera(SCENE->LAYOUT, &SCENE->CAMERAS[CAMERA_EDIT]);
    if (CAMERA != NULL) {
      if (SceneCameraPointsForward(CAMERA)) {
        CAMERA_VEC(POSITION, SceneWidgetGetPosition, CAMERA);
        X = POSITION.x;
        Y = POSITION.y;
        Z = POSITION.z;
      } else {
        CAMERA_VEC(POSITION, SceneCameraGetOffset, CAMERA);
        X = POSITION.x;
        Y = POSITION.y;
        Z = POSITION.z;
      }
      {
        CAMERA_VEC(DIRECTION, SceneWidgetGetDirection, CAMERA);
        FORWARD_X = DIRECTION.x;
        FORWARD_Z = DIRECTION.z;
      }
      {
        CAMERA_VEC(ROTATION, SceneWidgetGetRotation, CAMERA);
        RIGHT.x = FORWARD_X;
        RIGHT.z = FORWARD_Z;
        PITCH = ROTATION.x;
        YAW = ROTATION.y;
        ROLL = ROTATION.z;
      }
      PSMTXRotRad(MATRIX, 0x59, (-1.57079637f));
#ifdef PORT_AURORA
      Vec RIGHT_VEC = {RIGHT.x, 0.0f, RIGHT.z};
      PSMTXMultVec(MATRIX, &RIGHT_VEC, &RIGHT_VEC);
      RIGHT.x = RIGHT_VEC.x;
      RIGHT.z = RIGHT_VEC.z;
#else
      PSMTXMultVec(MATRIX, &RIGHT, &RIGHT);
#endif
      RIGHT_X = RIGHT.x;
      RIGHT_Z = RIGHT.z;
      if (HELD & 0x200) {
        SPEED = (4.0f);
      }
      if (SceneCameraPointsForward(CAMERA)) {
        PADStatus *STICK = PLAYER_PAD->status;
        s8 STICK_Y = STICK->stickY;
        s8 STICK_X = STICK->stickX;
        f32 AHEAD_X = FORWARD_X * STICK_Y;
        f32 AHEAD_Z = FORWARD_Z * STICK_Y;
        f32 ASIDE_X = RIGHT_X * STICK_X;
        f32 ASIDE_Z = RIGHT_Z * STICK_X;
        X += AHEAD_X * POOL_F_0625;
        Z += AHEAD_Z * POOL_F_0625;
        X += ASIDE_X * POOL_F_0625;
        Z += ASIDE_Z * POOL_F_0625;
      } else {
        DISTANCE = SceneCameraGetDistance(CAMERA);
        if (HELD & 0x40) {
          DISTANCE += (0.5f) * SPEED;
          SceneCameraSetDistance(CAMERA, DISTANCE);
        } else if (HELD & 0x20) {
          DISTANCE -= (0.5f) * SPEED;
          if (DISTANCE < (1.0f)) {
            DISTANCE = (1.0f);
          }
          SceneCameraSetDistance(CAMERA, DISTANCE);
        }
        PADStatus *STICK = PLAYER_PAD->status;
        X += lbl_80376528->EDIT_CAMERA_XY * (f32)(STICK->stickX / 60);
        Y += lbl_80376528->EDIT_CAMERA_XY * (f32)(STICK->stickY / 60);
      }
      if (PLAYER_PAD->status->substickX < -0x20) {
        YAW += lbl_80376528->EDIT_CAMERA_ROTATION;
      } else if (PLAYER_PAD->status->substickX > 0x20) {
        YAW -= lbl_80376528->EDIT_CAMERA_ROTATION;
      }
      if (HELD & 0x80000000) {
        PITCH -= lbl_80376528->EDIT_CAMERA_ROTATION;
        if (PITCH < (-80.0f)) {
          PITCH = (-80.0f);
        }
      } else if (HELD & 0x40000000) {
        PITCH += lbl_80376528->EDIT_CAMERA_ROTATION;
      }
      SCENE->CAMERA_PITCH = PITCH;
      if (SceneCameraPointsForward(CAMERA)) {
#ifdef __MWERKS__
        CAMERA->setPos(X, Y, Z);
#else
        CAMERA->v7(X, Y, Z);
#endif
      } else {
        SceneCameraSetOffset(CAMERA, X, Y, Z);
      }
#ifdef __MWERKS__
      CAMERA->setRot(PITCH, YAW, ROLL);
#else
      CAMERA->v9(PITCH, YAW, ROLL);
#endif
      if (SCENE->CAMERA_TEXT != 0) {
        Gfx2DStateBegin();
        Gfx2DStateTransform(0.0f, (0.0f), (0.0f), (0.583333313f));
        Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0x23);
        Gfx2DStateEnd();
        Gfx2DBeginDraw(5);
        Gfx2DSetTextPosition(32.0f, (560.0f));
        sprintf(LINE, POOL(CAMERA_POSITION), X, Y, Z);
        Gfx2DSetText(LINE);
        Gfx2DSetTopColor(0, 0x7F, 0xFF, 0xFF);
        Gfx2DEndDraw();
        Gfx2DBeginDraw(5);
        Gfx2DSetTextPosition(32.0f, (580.0f));
        sprintf(LINE, POOL(CAMERA_ROTATION), PITCH, YAW, ROLL);
        Gfx2DSetText(LINE);
        Gfx2DSetTopColor(0, 0x7F, 0xFF, 0xFF);
        Gfx2DEndDraw();
        Gfx2DBeginDraw(5);
        Gfx2DSetTextPosition(32.0f, (600.0f));
        sprintf(LINE, POOL(CAMERA_DISTANCE), DISTANCE, SCENE->CAMERA_HEIGHT);
        Gfx2DSetText(LINE);
        Gfx2DSetTopColor(0, 0x7F, 0xFF, 0xFF);
        Gfx2DEndDraw();
        BattleActorDrawDebugText(SCENE->LEFT_ACTOR, 0, 0x8A);
        BattleActorDrawDebugText(SCENE->RIGHT_ACTOR, 0x130, 0x8A);
      }
    }
  }
}
#pragma force_active off
}
#pragma pop
#pragma force_active off
#pragma pop

/* tu file BattleSceneFollowCamera */
#pragma push
#pragma cplusplus on

struct Vec_11 {
  f32 x, y, z;
  Vec_11 &operator=(const Vec_11 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
};

#ifdef __MWERKS__
struct Interp {
  Vec_11 p0;
  Vec_11 p1;
  f32 f18, f1C, f20, f24, f28;
  s32 n;
  Vec_11 v30, v3C, v48, v54;
};
#else
typedef Interp800DF95C Interp;
#endif

#ifdef __MWERKS__
struct FollowActor {
  u8 pad[0x40];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual Vec_11 pos();
};

// BattleScene800CB1F4 with the actors as the class whose virtual gives their position
struct SceneFollowView {
  u8 pad0[4];
  void *LAYOUT;
  u8 pad8[0x84 - 0x8];
  void *ATTACKER;
  void *DEFENDER;
  u8 pad8C[0x90 - 0x8C];
  FollowActor *LEFT_ACTOR;
  FollowActor *RIGHT_ACTOR;
  u8 pad98[0x178 - 0x98];
  u8 FROM_RIGHT;
  u8 pad179[0x17C - 0x179];
  s32 FOLLOW_STEP;
  u8 pad180[0x18C - 0x180];
  f32 CAMERA_HEIGHT;
  u8 pad190[0x196 - 0x190];
  u8 CAMERA_ANIMATED;
  u8 pad197[0x208 - 0x197];
  SceneAction *ACTIONS;
  u8 pad20C[0x228 - 0x20C];
  s32 DISTANCE;
  u8 pad22C[0x278 - 0x22C];
  u8 SIDE_CAMERA;
  u8 pad279[0x280 - 0x279];
  Interp CAMERA_TARGET;
  Interp CAMERA_DISTANCE;
};
#else
typedef BattleScene800CB1F4 SceneFollowView;
#endif

#ifdef __MWERKS__
extern "C" {
Interp InterpInitAt(f32 x, f32 y, f32 z);
void InterpMoveTo(Interp *p, f32 x, f32 y, f32 z, s32 n);
void InterpUpdate(Interp *p);
void CopyVec3(Interp *p, Vec_11 *out);
void CopyFloat(Interp *p, f32 *out);
u8 WidgetIsShown(FollowActor *ACTOR);
void SceneCameraSetTarget(void *p, Vec_11 v, s32 a);
u8 SceneCameraMoves(void *p);
f32 BattleActorsGetDistance(void *a, void *b);

static inline void between_actors(SceneFollowView *SCENE, Vec_11 *POINT) {
  f32 X, Y, Z;
  f32 HEIGHT = SCENE->CAMERA_HEIGHT;
  const Vec_11 &LEFT = SCENE->LEFT_ACTOR->pos();
  X = LEFT.x;
  Y = LEFT.y;
  Z = LEFT.z;
  const Vec_11 &RIGHT = SCENE->RIGHT_ACTOR->pos();
  POINT->z = (0.5f) * (Z + RIGHT.z);
  POINT->x = (0.5f) * (X + RIGHT.x);
  POINT->y = (0.5f) * (Y + RIGHT.y) + HEIGHT;
}
}
#else
PORT_C_BEGIN
u8 SceneCameraMoves(void *CAMERA);
f32 BattleActorsGetDistance(SceneWidget800DC430 *FIRST, SceneWidget800DC430 *SECOND);
PORT_C_END
#endif

#pragma force_active on
#pragma push
extern "C" {
// the camera that keeps to the fighters: it looks at the point between them, starts with the standby camera animation, and with
// the side camera on its distance grows and shrinks with theirs
#ifdef __MWERKS__
void BattleSceneFollowCamera(SceneFollowView *SCENE) {
  Vec_11 POINT;
  void *CAMERA;
  f32 LENGTH;

  between_actors(SCENE, &POINT);
  CAMERA = LayoutFindCamera(SCENE->LAYOUT, Str(POOL(CAM1)));
  switch (SCENE->FOLLOW_STEP) {
  case 0:
    SCENE->FOLLOW_STEP++;
    break;
  case 1:
    SCENE->CAMERA_TARGET = InterpInitAt(POINT.x, POINT.y, POINT.z);
    SceneCameraSetTarget(CAMERA, POINT, 0);
    if (SCENE->SIDE_CAMERA == 0) {
      if (SCENE->DISTANCE == 1 || SCENE->SIDE_CAMERA != 0) {
        (*(s32 (*)(void *mgr, const Str &name, s32 a, s32 b, s32 c))&LayoutPlayCamera)(SCENE->LAYOUT, Str(POOL(STANDBY)), 0, 0, 0);
      } else {
        SCENE->FROM_RIGHT = SCENE->ACTIONS[1].FROM_RIGHT;
        (*(s32 (*)(void *mgr, const Str &name, s32 a, s32 b, s32 c))&LayoutPlayCamera)(SCENE->LAYOUT, Str(POOL(STANDBY2)), 0, SCENE->FROM_RIGHT, SCENE->FROM_RIGHT);
      }
    }
    SCENE->FOLLOW_STEP++;
    break;
  case 2:
    if (!SceneCameraMoves(CAMERA)) {
      f32 DISTANCE = SceneCameraGetDistance((BattleCamera *)CAMERA);
      SCENE->CAMERA_DISTANCE = InterpInitAt(DISTANCE, (0.0f), (0.0f));
      SCENE->FOLLOW_STEP++;
      if (SCENE->SIDE_CAMERA != 0) {
        SCENE->CAMERA_ANIMATED = 0;
        LayoutSetCameraAnimated(SCENE->LAYOUT, SCENE->CAMERA_ANIMATED);
      }
    }
    break;
  case 3:
    // follows the one that is left when the other has gone
    if (!WidgetIsShown(SCENE->LEFT_ACTOR)) {
      POINT = SCENE->RIGHT_ACTOR->pos();
      POINT.y += SCENE->CAMERA_HEIGHT;
    } else if (!WidgetIsShown(SCENE->RIGHT_ACTOR)) {
      POINT = SCENE->LEFT_ACTOR->pos();
      POINT.y += SCENE->CAMERA_HEIGHT;
    }
    InterpMoveTo(&SCENE->CAMERA_TARGET, POINT.x, POINT.y, POINT.z, 8);
    InterpUpdate(&SCENE->CAMERA_TARGET);
    CopyVec3(&SCENE->CAMERA_TARGET, &POINT);
    SceneCameraSetTarget(CAMERA, POINT, 0);
    if (SCENE->SIDE_CAMERA != 0) {
      LENGTH = BattleActorsGetDistance(SCENE->ATTACKER, SCENE->DEFENDER);
      LENGTH = (1.39999998f) * LENGTH + lbl_80376528->SIDE_CAMERA_LENGTH;
      if (LENGTH < lbl_80376528->SIDE_CAMERA_MIN) LENGTH = lbl_80376528->SIDE_CAMERA_MIN;
      if (LENGTH > lbl_80376528->SIDE_CAMERA_MAX) LENGTH = lbl_80376528->SIDE_CAMERA_MAX;
      InterpMoveTo(&SCENE->CAMERA_DISTANCE, LENGTH, (0.0f), (0.0f), 8);
      InterpUpdate(&SCENE->CAMERA_DISTANCE);
      CopyFloat(&SCENE->CAMERA_DISTANCE, &LENGTH);
      SceneCameraSetDistance((BattleCamera *)CAMERA, LENGTH);
    }
    break;
  }
}
#else
void BattleSceneFollowCamera(SceneFollowView *SCENE) {
  const SceneVec3 LEFT = SCENE->LEFT_ACTOR->v13();
  const SceneVec3 RIGHT = SCENE->RIGHT_ACTOR->v13();
  SceneVec3 POINT = {(LEFT.x + RIGHT.x) * 0.5f, (LEFT.y + RIGHT.y) * 0.5f + SCENE->CAMERA_HEIGHT,
                   (LEFT.z + RIGHT.z) * 0.5f};
  Widget800DFFEC *CAMERA = SCENE->LAYOUT->v2("Camera", POOL(CAM1));
  Widget800E9CB0 *CAMERA_VIEW = reinterpret_cast<Widget800E9CB0 *>(CAMERA);
  BattleCamera *BATTLE_CAMERA = reinterpret_cast<BattleCamera *>(CAMERA);
  switch (SCENE->FOLLOW_STEP) {
  case 0:
    SCENE->FOLLOW_STEP++;
    break;
  case 1:
    InterpInitAt(&SCENE->CAMERA_TARGET, POINT.x, POINT.y, POINT.z);
    SceneCameraSetTarget(CAMERA_VIEW, &POINT, 0);
    if (SCENE->SIDE_CAMERA == 0) {
      if (SCENE->DISTANCE == 1) {
        Str NAME(POOL(STANDBY));
        StrRaw VIEW = {NAME.a, NAME.b, NAME.p};
        LayoutPlayCamera(SCENE->LAYOUT, &VIEW, 0, 0, 0);
      } else {
        SCENE->FROM_RIGHT = SCENE->ACTIONS.data[1].FROM_RIGHT;
        Str NAME(POOL(STANDBY2));
        StrRaw VIEW = {NAME.a, NAME.b, NAME.p};
        LayoutPlayCamera(SCENE->LAYOUT, &VIEW, 0, SCENE->FROM_RIGHT, SCENE->FROM_RIGHT);
      }
    }
    SCENE->FOLLOW_STEP++;
    break;
  case 2:
    if (!SceneCameraMoves(CAMERA)) {
      InterpInitAt(&SCENE->CAMERA_DISTANCE, SceneCameraGetDistance(BATTLE_CAMERA), 0.0f, 0.0f);
      SCENE->FOLLOW_STEP++;
      if (SCENE->SIDE_CAMERA != 0) {
        SCENE->CAMERA_ANIMATED = 0;
        LayoutSetCameraAnimated(SCENE->LAYOUT, SCENE->CAMERA_ANIMATED);
      }
    }
    break;
  case 3:
    // follows the one that is left when the other has gone
    if (!SCENE->LEFT_ACTOR->SHOW) {
      POINT = RIGHT;
      POINT.y += SCENE->CAMERA_HEIGHT;
    } else if (!SCENE->RIGHT_ACTOR->SHOW) {
      POINT = LEFT;
      POINT.y += SCENE->CAMERA_HEIGHT;
    }
    InterpMoveTo(&SCENE->CAMERA_TARGET, POINT.x, POINT.y, POINT.z, 8);
    InterpUpdate(&SCENE->CAMERA_TARGET);
    POINT.x = SCENE->CAMERA_TARGET.NOW.x;
    POINT.y = SCENE->CAMERA_TARGET.NOW.y;
    POINT.z = SCENE->CAMERA_TARGET.NOW.z;
    SceneCameraSetTarget(CAMERA_VIEW, &POINT, 0);
    if (SCENE->SIDE_CAMERA != 0) {
      f32 LENGTH = 1.4f * BattleActorsGetDistance(SCENE->ATTACKER, SCENE->DEFENDER) + lbl_80376528->SIDE_CAMERA_LENGTH;
      if (LENGTH < lbl_80376528->SIDE_CAMERA_MIN) LENGTH = lbl_80376528->SIDE_CAMERA_MIN;
      if (LENGTH > lbl_80376528->SIDE_CAMERA_MAX) LENGTH = lbl_80376528->SIDE_CAMERA_MAX;
      InterpMoveTo(&SCENE->CAMERA_DISTANCE, LENGTH, 0.0f, 0.0f, 8);
      InterpUpdate(&SCENE->CAMERA_DISTANCE);
      SceneCameraSetDistance(BATTLE_CAMERA, SCENE->CAMERA_DISTANCE.NOW.x);
    }
    break;
  }
}
#endif
#pragma force_active off
}
#pragma pop
#pragma force_active off
#pragma pop

/* tu file BattleSceneRunState */
#pragma push
/* tu file BattleSceneRunState */
#pragma push
#pragma cplusplus on

// BattleScene800CB1F4 with the actors as the class whose virtuals move them, and the camera names as Str
#ifdef __MWERKS__
struct StateActor {
  u8 pad[0x40];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7(f32 x, f32 y, f32 z);
  virtual void v8(const SceneVec3 *v);
  virtual void v9(f32 x, f32 y, f32 z);
  virtual void v10();
  virtual void v11(s32 a, s32 b, s32 c, u8 d);
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual u8 v16();
};

#else
typedef Actor8011848C StateActor;
#endif

#ifdef __MWERKS__
struct SceneStateView {
  u8 pad0[4];
  Layout800E8D50 *LAYOUT;
  u8 pad8[0xC - 0x8];
  s32 state;
  s32 timer;
  s32 next;
  s32 sub;
  u8 pad1C[0x68 - 0x1C];
  s32 ATTACKER_FACTION;
  u8 pad6C[0x72 - 0x6C];
  u8 LOSER_IMMORTAL;
  u8 pad73[0x84 - 0x73];
  StateActor *ATTACKER;
  StateActor *DEFENDER;
  u8 pad8C[0x90 - 0x8C];
  StateActor *LEFT_ACTOR;
  StateActor *RIGHT_ACTOR;
  StateActor *THIRD_ACTOR;
  StateActor *STRIKER;
  void *TARGET;
  u8 padA4[0xAC - 0xA4];
  struct Gauge8019A5DC *TARGET_GAUGE;
  struct Gauge8019A5DC *STRIKER_GAUGE;
  u8 padB4[0xB8 - 0xB4];
  Str CAMERAS[15];
  u8 pad16C[0x174 - 0x16C];
  s32 SIDE;
  u8 FROM_RIGHT;
  u8 pad179[0x17C - 0x179];
  s32 FOLLOW_STEP;
  s32 x180;
  u8 x184;
  u8 RESTART;
  u8 LIT;
  u8 FINISHED;
  u8 pad188[0x195 - 0x188];
  u8 CAMERA_EDITOR;
  u8 CAMERA_ANIMATED;
  u8 pad197[0x1A5 - 0x197];
  u8 FROZEN;
  u8 pad1A6[0x1A8 - 0x1A6];
  s32 STATE_TIME;
  s32 PLATE_WAIT;
  u8 pad1B0[0x1F0 - 0x1B0];
  VecStr800CA9F0 GAUGE_EFFECTS;
  Battle8033AEACLog *LOG;
  u8 pad200[0x20C - 0x200];
  s32 NEXT_ACTION;
  s32 KIND;
  s32 FOLLOWS;
  s32 FOLLOWED;
  s32 RESULT;
  s32 STRIKER_HP_CHANGE;
  s32 TARGET_HP_CHANGE;
  s32 DISTANCE;
  u8 pad22C[0x230 - 0x22C];
  s32 EXP_GAINED;
  u8 pad234[0x244 - 0x234];
  s32 TARGET_SKILLS[4];
  u8 pad254[0x25C - 0x254];
  s32 SKILLS_SHOWN;
  u8 pad260[0x26C - 0x260];
  s32 SKILL_IN_FULL;
  s32 FIRST_FROM_RIGHT;
  s32 ATTACKER_ON_RIGHT;
};
#else
typedef BattleScene800CB1F4 SceneStateView;
#endif

struct Raw {
  u32 a, b, c;
};

extern "C" {
#ifdef __MWERKS__
void BattleActorGuard(StateActor *p, u8 arg1);
#else
void BattleActorGuard(u8 *ACTOR, u8 MODE);
#endif
void BattleActorPlaceNow(StateActor *arg0);
u8 BattleActorHasArrived(void *ACTOR);
void BattleActorSetStart(StateActor *arg0, s32 arg1, f32 farg0);
void LayoutEndShake(Layout800E8D50 *arg0, f32 farg0);
u8 BattleActorIsRecovering(StateActor *arg0);
u8 BattleActorRun(StateActor *arg0, s32 arg1);
u8 BattleActorFlies(void *ACTOR);
u8 ActorWidgetIsPlaying(void *arg0);
void BattleActorAttack(StateActor *p, s32 mode, s32 flag);
#ifdef __MWERKS__
u8 ActorWidgetHasMark(void *arg0, s32 arg1);
#endif
void LayoutShake(Layout800E8D50 *arg0, s32 arg1, s32 arg2, f32 farg0);
void BattleActorShowNoDamage(void *arg0);
void BattleActorShowMiss(void *arg0);
}
#ifdef __MWERKS__
extern "C" {
void BattleActorDodge(void *arg0, s32 arg1);
}
#endif
extern "C" {
u8 BattleActorIsReady(u8 *arg0);
}
#ifdef __MWERKS__
extern "C" void BattleActorCheckReach(void *arg0);
#endif
extern "C" {
void BattleActorReleaseEffect(void *arg0, u8 arg1);
#ifdef __MWERKS__
u8 BattleActorMagicHits(StateActor *arg0);
u8 BattleActorMagicIsDodged(StateActor *arg0);
void BattleActorThrow(StateActor *p, s32 mode);
#else
void BattleActorThrow(u8 *ACTOR, s32 MODE);
#endif
void BattleActorShoot(StateActor *arg0);
u8 BattleWeaponHasLanded(void *arg0);
void ActorWidgetFade(void *arg0, f32 farg0);
void BattleActorSetHoldLoop(void *ACTOR, u8 ENABLED);
Str BattleActorGetWeaponName(StateActor *arg0);
#ifdef __MWERKS__
u8 BattleActorDrainArrives(StateActor *arg0);
#endif
void ActorWidgetFlash(StateActor *arg0, s32 arg1, s32 arg2, f32 farg0);
#ifdef __MWERKS__
u8 BattleWeaponCasterIsFree(void *arg0);
#else
PORT_C_ENTRY s32 BattleWeaponCasterIsFree(void *arg0);
#endif
s32 ActorWidgetGetFlashTicks(StateActor *arg0);
u8 BattleActorHoldsPose(void *ACTOR);
void ActorWidgetStop(void *arg0);
void BattleActorBreathe(StateActor *arg0);
void BattleActorDamage(Actor8011848C *ACTOR, s32 MODE, u8 KEEP, u8 FINISH);
}
#ifdef __MWERKS__
extern "C" {
typedef void (*UI_FLAGS_WORD_VIEW)(void *, s32, s32, s32);
}
#define BattleActorDamage ((UI_FLAGS_WORD_VIEW)BattleActorDamage)
#endif
extern "C" {
#ifdef __MWERKS__
void BattleActorDie(void *arg0);
#endif
s32 ActorWidgetFindMark(void *arg0, s32 arg1, s32 arg2);
s32 ActorWidgetGetMotionTicks(void *arg0);
#ifdef __MWERKS__
void BattleActorFadeOut(void *arg0);
#else
void BattleActorFadeOut(Actor8011848C *ACTOR);
#endif
u8 BattleActorIsFading(void *arg0);
void WidgetShow(void *arg0);
s32 ExpWindowOpen(void *arg0);
u8 LevelUpOpenAfterFight(void *arg0);
s32 LayoutShowWidget(Layout800E8D50 *arg0, const Str &a, const Str &b);
s32 LayoutHideWidget(Layout800E8D50 *arg0, const Str &a, const Str &b);
#ifdef __MWERKS__
void LayoutHideLayer(Layout800E8D50 *arg0, const Str &s);
#endif
void SoundStop(void *arg0, s32 arg1);
}

#ifdef __MWERKS__
#define play_camera(OBJECT, INDEX, ACTOR) \
  (*(void (*)(SceneStateView *arg0, const Str &s, StateActor *arg2))&BattleScenePlayCamera)(OBJECT, (OBJECT)->CAMERAS[INDEX], ACTOR)
#else
static void play_camera(SceneStateView *SCENE, unsigned INDEX, StateActor *ACTOR) {
  BattleScenePlayCamera(reinterpret_cast<u8 *>(SCENE), (sptr)&SCENE->CAMERAS[INDEX], ACTOR);
}
#endif

#pragma opt_common_subs off
#pragma use_lmw_stmw on
#pragma bool off
#pragma opt_propagation off
#pragma force_active on
#pragma push
extern "C" {
// the battle scene, one state at a time (SceneState). it takes the actions BattleSceneReadLog made and plays each: the run to the target,
// the strike, the hit with its damage and the reaction, and the skills in between. at the end come death, experience and level
// up. returns 1 when the next state may follow in the same tick
s32 BattleSceneRunState(SceneStateView *SCENE) {

  extern s32 StrEqualsChars(s32 *STRING, sptr TEXT);
  StrRaw WEAPON_NAME;
  s32 STATE;
  // the motion to play, or AT_END of the debug battle. 0 in every other state
  s32 MODE;
  u8 NEXT_TICK;
  s32 HIT_MOTION;
  s32 CRITICAL;
  s32 VALUE;
  StateActor *ACTOR;

  PadGetPressed(PLAYER_PAD);
  STATE = SCENE->state;
  MODE = 0;
  NEXT_TICK = 0;
  switch (STATE) {
  // the first striker starts far enough away to run in. when its model has no run the other one comes to it
  case STATE_BEGIN:
    if (lbl_80375B34 != 0) {
      SCENE->state = STATE_CLASS_CHANGE;
      SCENE->FOLLOW_STEP = -1;
      return 0;
    }
    (*(void (*)(SceneStateView *arg0, const Str &s))&BattleSceneSelectCamera)(SCENE, Str(POOL(CAM1)));
    SCENE->x180 = 0;
    SCENE->FOLLOW_STEP = 0;
    (*(void (*)(SceneStateView *arg0))&BattleSceneStartMusic)(SCENE);
    BattleActorGuard(PORT_CAST(u8 *, SCENE->LEFT_ACTOR), 0);
    BattleActorGuard(PORT_CAST(u8 *, SCENE->RIGHT_ACTOR), 0);
    SCENE->LEFT_ACTOR->v8(PORT_CAST(const SceneVec3 *, (SceneVec3 *)lbl_80376528->INIT_POS_L));
    BattleActorPlaceNow(SCENE->LEFT_ACTOR);
    SCENE->RIGHT_ACTOR->v8(PORT_CAST(const SceneVec3 *, (SceneVec3 *)lbl_80376528->INIT_POS_R));
    BattleActorPlaceNow(SCENE->RIGHT_ACTOR);
    SCENE->LEFT_ACTOR->v9((0.0f), (90.0f), (0.0f));
    SCENE->RIGHT_ACTOR->v9((0.0f), (-90.0f), (0.0f));
    if (SCENE->DISTANCE == 1) {
      if (SCENE->FIRST_FROM_RIGHT != 0) {
        if (!BattleActorHasArrived(SCENE->RIGHT_ACTOR)) {
          BattleActorSetStart(SCENE->RIGHT_ACTOR, 0, (1.0f));
        } else {
          BattleActorSetStart(SCENE->LEFT_ACTOR, 0, (-1.0f));
        }
      } else if (!BattleActorHasArrived(SCENE->LEFT_ACTOR)) {
        BattleActorSetStart(SCENE->LEFT_ACTOR, 0, (-1.0f));
      } else {
        BattleActorSetStart(SCENE->RIGHT_ACTOR, 0, (1.0f));
      }
    }
    if (SCENE->THIRD_ACTOR != NULL) {
      if (SCENE->ATTACKER_ON_RIGHT == 0) {
        SCENE->THIRD_ACTOR->v9((0.0f), (90.0f), (0.0f));
        BattleActorSetStart(SCENE->THIRD_ACTOR, 1, (-1.0f));
      } else {
        SCENE->THIRD_ACTOR->v9((0.0f), (-90.0f), (0.0f));
        BattleActorSetStart(SCENE->THIRD_ACTOR, 1, (1.0f));
      }
      BattleActorGuard(PORT_CAST(u8 *, SCENE->THIRD_ACTOR), 0);
    }
    SCENE->x184 = 0;
    BattleSceneResetPlates(SCENE);
    SCENE->PLATE_WAIT = PORT_BATTLE_TICKS(lbl_80376528->NAME_MOVE_COUNT);
    SCENE->timer = PORT_BATTLE_START_TICKS(lbl_80376528->WAIT_INIT);
    SCENE->state++;
    break;
  case STATE_WAIT_BEGIN:
    if (--SCENE->timer <= 0) {
      SCENE->state++;
    }
    break;
  // words before the fight, with the plates out of the way
  case STATE_BOSS_TALK:
    if ((u8)EventHasBossTalk()) {
      animateLayer(SCENE->LAYOUT, Str(POOL(WINDOW)), 4, lbl_80376528->FADE_OUT_BOSS_TALK);
      animateLayer(SCENE->LAYOUT, Str(POOL(CAPTION)), 4, lbl_80376528->FADE_OUT_BOSS_TALK);
      NEXT_TICK = 1;
    }
    EventRunBossTalk(lbl_80375B2C);
    SCENE->state++;
    break;
  case STATE_AFTER_TALK:
    if (PREVIEW_IS_OPEN == 0) {
      animateLayer(SCENE->LAYOUT, Str(POOL(WINDOW)), 1, lbl_80376528->FADE_IN_BOSS_TALK);
      animateLayer(SCENE->LAYOUT, Str(POOL(CAPTION)), 1, lbl_80376528->FADE_IN_BOSS_TALK);
    }
    SCENE->state++;
    break;
  // a pause before a strike, except when it follows one of the same side
  case STATE_NEXT_ACTION:
    BattleSceneNextAction((BattleScene800CB1F4 *)SCENE);
    if (SCENE->FOLLOWS == 0 && SCENE->NEXT_ACTION > 1) {
      SCENE->timer = PORT_BATTLE_TICKS(lbl_80376528->WAIT_ATTACK2);
    } else {
      SCENE->timer = 0;
    }
    SCENE->state++;
    break;
  // the first state of this kind of action. next to the target it is the strike itself, further away its wave
  case STATE_CHOOSE:
    if (--SCENE->timer <= 0) {
      LayoutEndShake(SCENE->LAYOUT, lbl_80376528->QUAKE);
      switch (SCENE->KIND) {
      case ACTION_ATTACK:
        if (SCENE->DISTANCE == 1) {
          SCENE->state = STATE_ATTACK_RUN;
        } else {
          SCENE->state = STATE_WAVE_STRIKE;
        }
        break;
      case ACTION_CRITICAL:
        if (SCENE->DISTANCE == 1) {
          SCENE->state = STATE_CRITICAL_RUN;
        } else {
          SCENE->state = STATE_WAVE_STRIKE;
        }
        break;
      case ACTION_MASTERY:
        if (SCENE->DISTANCE == 1) {
          SCENE->state = STATE_MASTERY_RUN;
        } else {
          SCENE->state = STATE_WAVE_STRIKE;
        }
        break;
      case ACTION_THROW:
      case ACTION_CRITICAL_THROW:
      case ACTION_MASTERY_THROW:
        SCENE->state = STATE_THROW;
        break;
      case ACTION_MAGIC:
      case ACTION_CRITICAL_MAGIC:
      case ACTION_MASTERY_MAGIC:
        SCENE->state = STATE_MAGIC;
        break;
      case ACTION_BREATH:
      case ACTION_CRITICAL_BREATH:
        SCENE->state = STATE_BREATH;
        break;
      case ACTION_COUNTER:
        SCENE->state = STATE_COUNTER;
        break;
      case ACTION_END:
        BattleActorGuard(PORT_CAST(u8 *, SCENE->LEFT_ACTOR), 1);
        BattleActorGuard(PORT_CAST(u8 *, SCENE->RIGHT_ACTOR), 1);
        SCENE->timer = PORT_BATTLE_TICKS(lbl_80376528->WAIT_EXP);
        SCENE->state = STATE_WAIT_EXP;
        break;
      case ACTION_NONE:
        SCENE->state = STATE_NEXT_ACTION;
        BattleSceneBeginSkills(SCENE, SHOW_BOTH, 1);
        break;
      }
    }
    break;
  case STATE_SHOW_SKILL:
    BattleSceneShowSkill((BattleScene800CB1F4 *)SCENE);
    NEXT_TICK = 1;
    SCENE->state++;
    break;
  // the effect has loaded, its length is the time to wait
  case STATE_SKILL_STARTS:
    if ((*(u8 (*)(SceneStateView *arg0))&BattleSceneMagicHasStarted)(SCENE)) {
      SCENE->timer = (*(s32 (*)(SceneStateView *arg0))&BattleSceneGetMagicLength)(SCENE);
      if (SCENE->SKILLS_SHOWN != 0 && SCENE->SKILL_IN_FULL == 0) {
        SCENE->timer -= lbl_80376528->SKILL_EFFECT_TIME;
      }
      NEXT_TICK = 1;
      SCENE->state++;
    }
    break;
  case STATE_SKILL_PLAYS:
    if (--SCENE->timer <= 0) {
      if (SCENE->SKILLS_SHOWN != 0) {
        SCENE->timer = MODE;
        SCENE->state = SCENE->next;
        SCENE->FROZEN = MODE;
        (*(void (*)(SceneStateView *a0, s32 a1, s32 a2))&BattleSceneLighten)(SCENE, 0xA, 1);
      } else {
        SCENE->timer = MODE;
        SCENE->state = STATE_SHOW_SKILL;
      }
    }
    break;
  case STATE_ATTACK_RUN:
    if (!BattleActorIsRecovering(SCENE->STRIKER) && BattleActorRun(SCENE->STRIKER, MOTION_ATTACK)) {
      if (BattleActorFlies(SCENE->STRIKER)) {
        NEXT_TICK = 1;
        SCENE->timer = 2;
        SCENE->state++;
      } else {
        SCENE->state = STATE_ATTACK_ARRIVE;
      }
    } else {
      play_camera(SCENE, CAMERA_RUN, SCENE->STRIKER);
    }
    break;
  // a rider goes on to the strike without stopping
  case STATE_ATTACK_RIDE:
    if (--SCENE->timer < 0) {
      if (!ActorWidgetIsPlaying(SCENE->STRIKER) && BattleActorRun(SCENE->STRIKER, MOTION_ATTACK)) {
        SCENE->state++;
      } else {
        play_camera(SCENE, CAMERA_RUN, SCENE->STRIKER);
      }
    }
    break;
  case STATE_ATTACK_ARRIVE:
    if (!ActorWidgetIsPlaying(SCENE->STRIKER)) {
      SCENE->timer = lbl_80376528->WAIT_ATTACK0;
      SCENE->state++;
    }
    break;
  case STATE_ATTACK_STRIKE:
    if (--SCENE->timer < 0) {
      BattleActorAttack(SCENE->STRIKER, MOTION_ATTACK, SCENE->FOLLOWED);
      play_camera(SCENE, CAMERA_ATTACK, SCENE->STRIKER);
      SCENE->timer = lbl_80376528->WAIT_ATTACK1;
      SCENE->state++;
      BattleSceneBeginSkills(SCENE, SHOW_STRIKER, 0);
    }
    break;
  case STATE_ATTACK_HIT:
    if (SCENE->RESULT == RESULT_HIT || SCENE->RESULT == RESULT_DEATH) {
      if (ActorWidgetHasMark(PORT_CAST(Actor800E68A4 *, SCENE->STRIKER), MOTION_KEY_HIT)) {
        BattleSceneListGaugeEffects((BattleScene800CB1F4 *)SCENE);
        if (SCENE->TARGET_HP_CHANGE < 0) {
          BattleActorDamage(SCENE->TARGET, MOTION_ATTACK, 0, SCENE->RESULT == RESULT_DEATH);
          GaugeDamage(SCENE->TARGET_GAUGE, SCENE->TARGET_HP_CHANGE, 0, &SCENE->GAUGE_EFFECTS);
          LayoutShake(SCENE->LAYOUT, 0, 0x3C, lbl_80376528->QUAKE_ATTACK);
        } else if (SCENE->TARGET_HP_CHANGE > 0) {
          GaugeHeal(SCENE->TARGET_GAUGE, SCENE->TARGET_HP_CHANGE);
        } else {
          GaugeDamage(SCENE->TARGET_GAUGE, 0, 0, &SCENE->GAUGE_EFFECTS);
          BattleActorShowNoDamage(SCENE->TARGET);
        }
        if (SCENE->STRIKER_HP_CHANGE < 0) {
          GaugeDamage(SCENE->STRIKER_GAUGE, SCENE->TARGET_HP_CHANGE, 0, &SCENE->GAUGE_EFFECTS);
        } else if (SCENE->STRIKER_HP_CHANGE > 0) {
          GaugeHeal(SCENE->STRIKER_GAUGE, SCENE->STRIKER_HP_CHANGE);
        }
        BattleSceneBeginSkills(SCENE, SHOW_TARGET, 0);
      }
    } else {
      if (ActorWidgetHasMark(PORT_CAST(Actor800E68A4 *, SCENE->STRIKER), MOTION_KEY_DODGE)) {
        BattleActorShowMiss(SCENE->TARGET);
        BattleActorDodge(SCENE->TARGET, SCENE->FOLLOWED);
      }
    }
    if (!ActorWidgetIsPlaying(SCENE->STRIKER) || (u8)BattleActorIsReady((u8 *)SCENE->STRIKER)) {
      if (--SCENE->timer <= 0) {
        if (SCENE->RESULT == RESULT_DEATH) {
          SCENE->state = STATE_DEATH_TALK;
        } else {
          SCENE->state = STATE_NEXT_ACTION;
        }
      }
    }
    break;
  case STATE_CRITICAL_RUN:
    if (SCENE->RESULT != RESULT_DEATH) {
      SCENE->timer = 1;
    } else {
      SCENE->timer = 2;
    }
    if (!BattleActorIsRecovering(SCENE->STRIKER) && BattleActorRun(SCENE->STRIKER, SCENE->timer)) {
      SCENE->state++;
    } else {
      play_camera(SCENE, CAMERA_RUN, SCENE->STRIKER);
    }
    break;
  case STATE_CRITICAL_ARRIVE:
    if (!ActorWidgetIsPlaying(SCENE->STRIKER)) {
      SCENE->timer = lbl_80376528->WAIT_CRITICAL0;
      SCENE->state++;
    }
    break;
  case STATE_CRITICAL_STRIKE:
    if (SCENE->RESULT != RESULT_DEATH) {
      BattleActorAttack(SCENE->STRIKER, MOTION_CRITICAL, SCENE->FOLLOWED);
      play_camera(SCENE, CAMERA_CRITICAL, SCENE->STRIKER);
    } else {
      BattleActorAttack(SCENE->STRIKER, MOTION_FATAL_CRITICAL, SCENE->FOLLOWED);
      play_camera(SCENE, CAMERA_FATAL_CRITICAL, SCENE->STRIKER);
    }
    SCENE->timer = lbl_80376528->WAIT_ATTACK1;
    SCENE->state++;
    BattleSceneBeginSkills(SCENE, SHOW_STRIKER, 0);
    break;
  case STATE_CRITICAL_HIT:
    if (ActorWidgetHasMark(PORT_CAST(Actor800E68A4 *, SCENE->STRIKER), MOTION_KEY_HIT)) {
      BattleSceneListGaugeEffects((BattleScene800CB1F4 *)SCENE);
      if (SCENE->TARGET_HP_CHANGE < 0) {
        BattleActorDamage(SCENE->TARGET, MOTION_CRITICAL, 0, SCENE->RESULT == RESULT_DEATH);
        GaugeDamage(SCENE->TARGET_GAUGE, SCENE->TARGET_HP_CHANGE, 1, &SCENE->GAUGE_EFFECTS);
        LayoutShake(SCENE->LAYOUT, 0, 0x3C, lbl_80376528->QUAKE_CRITICAL);
      } else if (SCENE->TARGET_HP_CHANGE > 0) {
        GaugeHeal(SCENE->TARGET_GAUGE, SCENE->TARGET_HP_CHANGE);
      } else {
        GaugeDamage(SCENE->TARGET_GAUGE, 0, 0, &SCENE->GAUGE_EFFECTS);
        BattleActorShowNoDamage(SCENE->TARGET);
      }
      if (SCENE->STRIKER_HP_CHANGE < 0) {
        GaugeDamage(SCENE->STRIKER_GAUGE, SCENE->STRIKER_HP_CHANGE, 0, &SCENE->GAUGE_EFFECTS);
      } else if (SCENE->STRIKER_HP_CHANGE > 0) {
        GaugeHeal(SCENE->STRIKER_GAUGE, SCENE->STRIKER_HP_CHANGE);
      }
      BattleSceneBeginSkills(SCENE, SHOW_TARGET, 0);
    }
    if (!ActorWidgetIsPlaying(SCENE->STRIKER) || (u8)BattleActorIsReady((u8 *)SCENE->STRIKER)) {
      if (--SCENE->timer <= 0) {
        if (SCENE->RESULT == RESULT_DEATH) {
          SCENE->state = STATE_DEATH_TALK;
        } else {
          SCENE->state = STATE_NEXT_ACTION;
        }
      }
    }
    break;
  case STATE_MASTERY_RUN:
    if (BattleActorRun(SCENE->STRIKER, MOTION_MASTERY)) {
      SCENE->state++;
    } else {
      play_camera(SCENE, CAMERA_RUN, SCENE->STRIKER);
    }
    break;
  case STATE_MASTERY_ARRIVE:
    if (!SCENE->STRIKER->v16()) {
      SCENE->timer = lbl_80376528->WAIT_SKILL0;
      SCENE->state++;
    }
    break;
  case STATE_MASTERY_STRIKE:
    BattleActorAttack(SCENE->STRIKER, MOTION_MASTERY, 0);
    play_camera(SCENE, CAMERA_ATTACK, SCENE->STRIKER);
    SCENE->sub = 0;
    SCENE->state++;
    BattleSceneBeginSkills(SCENE, SHOW_STRIKER, 0);
    break;
  // a motion with several hits takes the next action with each. in the debug battle there is no next action, so from the second hit
  // on the target only flinches
  case STATE_MASTERY_HIT:
    if (ActorWidgetHasMark(PORT_CAST(Actor800E68A4 *, SCENE->STRIKER), MOTION_KEY_HIT)) {
      VALUE = SCENE->sub;
      if (VALUE != 0 && SCENE->RESULT != RESULT_DEATH && PREVIEW_IS_OPEN == 0) {
        BattleSceneNextAction((BattleScene800CB1F4 *)SCENE);
      } else if (VALUE != 0) {
        SCENE->TARGET_HP_CHANGE = -0x1A0A;
      }
      if (SCENE->RESULT != RESULT_MISS) {
        BattleSceneListGaugeEffects((BattleScene800CB1F4 *)SCENE);
        if (SCENE->TARGET_HP_CHANGE == -0x1A0A) {
          BattleActorDamage(SCENE->TARGET, MOTION_MASTERY, 0, SCENE->RESULT == RESULT_DEATH);
          LayoutShake(SCENE->LAYOUT, 0, 0x3C, lbl_80376528->QUAKE_SKILL);
        } else if (SCENE->TARGET_HP_CHANGE < 0) {
          BattleActorDamage(SCENE->TARGET, MOTION_MASTERY, 0, SCENE->RESULT == RESULT_DEATH);
          GaugeDamage(SCENE->TARGET_GAUGE, SCENE->TARGET_HP_CHANGE, 1, &SCENE->GAUGE_EFFECTS);
          LayoutShake(SCENE->LAYOUT, 0, 0x3C, lbl_80376528->QUAKE_SKILL);
        } else if (SCENE->TARGET_HP_CHANGE > 0) {
          GaugeHeal(SCENE->TARGET_GAUGE, SCENE->TARGET_HP_CHANGE);
        } else {
          GaugeDamage(SCENE->TARGET_GAUGE, 0, 0, &SCENE->GAUGE_EFFECTS);
          BattleActorShowNoDamage(SCENE->TARGET);
        }
        if (SCENE->STRIKER_HP_CHANGE < 0) {
          GaugeDamage(SCENE->STRIKER_GAUGE, SCENE->STRIKER_HP_CHANGE, 0, &SCENE->GAUGE_EFFECTS);
        } else if (SCENE->STRIKER_HP_CHANGE > 0) {
          GaugeHeal(SCENE->STRIKER_GAUGE, SCENE->STRIKER_HP_CHANGE);
        }
        SCENE->sub = 1;
        if (SCENE->TARGET_SKILLS[0] == SHOW_ASSASSINATE_TARGET) {
          BattleSceneBeginSkills(SCENE, SHOW_TARGET, 0);
        }
      } else {
        BattleActorShowMiss(SCENE->TARGET);
        BattleActorDodge(SCENE->TARGET, SCENE->FOLLOWED);
        SCENE->sub = 1;
      }
    }
    if (!ActorWidgetIsPlaying(SCENE->STRIKER) || (u8)BattleActorIsReady((u8 *)SCENE->STRIKER)) {
      if (BattleActorFlies(SCENE->STRIKER)) {
        BattleActorCheckReach(SCENE->TARGET);
      }
      if (SCENE->RESULT == RESULT_DEATH) {
        SCENE->state = STATE_DEATH_TALK;
      } else {
        SCENE->state = STATE_NEXT_ACTION;
      }
    }
    break;
  case STATE_WAVE_STRIKE:
    VALUE = SCENE->KIND;
    if (VALUE == ACTION_CRITICAL) {
      MODE = MOTION_CRITICAL;
    }
    if (MODE == MOTION_CRITICAL && SCENE->RESULT == RESULT_DEATH) {
      MODE = MOTION_FATAL_CRITICAL;
    }
    if (VALUE == ACTION_MASTERY) {
      MODE = MOTION_MASTERY;
    }
    BattleActorAttack(SCENE->STRIKER, MODE, SCENE->FOLLOWED);
    play_camera(SCENE, CAMERA_MAGIC, SCENE->STRIKER);
    SCENE->state++;
    BattleSceneBeginSkills(SCENE, SHOW_STRIKER, 0);
    break;
  case STATE_WAVE_STARTS:
    if (ActorWidgetHasMark(PORT_CAST(Actor800E68A4 *, SCENE->STRIKER), MOTION_KEY_HIT)) {
      BattleActorReleaseEffect(SCENE->STRIKER, 1);
      play_camera(SCENE, CAMERA_THROW_HIT, 0);
      SCENE->timer = lbl_80376528->WAIT_ATTACK1;
      SCENE->state++;
    }
    break;
  case STATE_WAVE_HIT:
    if (SCENE->RESULT == RESULT_HIT || SCENE->RESULT == RESULT_CRITICAL || SCENE->RESULT == RESULT_DEATH) {
      if (BattleActorMagicHits(ACTOR_ATTACHMENT(SCENE->STRIKER))) {
        BattleSceneListGaugeEffects((BattleScene800CB1F4 *)SCENE);
        if (SCENE->TARGET_HP_CHANGE < 0) {
          BattleActorDamage(SCENE->TARGET, MOTION_ATTACK, 0, SCENE->RESULT == RESULT_DEATH);
          GaugeDamage(SCENE->TARGET_GAUGE, SCENE->TARGET_HP_CHANGE, 0, &SCENE->GAUGE_EFFECTS);
          LayoutShake(SCENE->LAYOUT, 0, 0x3C, lbl_80376528->QUAKE_ATTACK);
        } else if (SCENE->TARGET_HP_CHANGE > 0) {
          GaugeHeal(SCENE->TARGET_GAUGE, SCENE->TARGET_HP_CHANGE);
        } else {
          GaugeDamage(SCENE->TARGET_GAUGE, 0, 0, &SCENE->GAUGE_EFFECTS);
          BattleActorShowNoDamage(SCENE->TARGET);
        }
        if (SCENE->STRIKER_HP_CHANGE < 0) {
          GaugeDamage(SCENE->STRIKER_GAUGE, SCENE->TARGET_HP_CHANGE, 0, &SCENE->GAUGE_EFFECTS);
        } else if (SCENE->STRIKER_HP_CHANGE > 0) {
          GaugeHeal(SCENE->STRIKER_GAUGE, SCENE->STRIKER_HP_CHANGE);
        }
        BattleSceneBeginSkills(SCENE, SHOW_TARGET, 0);
      }
    } else {
      if (BattleActorMagicIsDodged(ACTOR_ATTACHMENT(SCENE->STRIKER))) {
        BattleActorShowMiss(SCENE->TARGET);
        BattleActorDodge(SCENE->TARGET, SCENE->FOLLOWED);
      }
    }
    if ((*(u8 (*)(SceneStateView *arg0))&BattleSceneMagicIsOver)(SCENE) && (!ActorWidgetIsPlaying(SCENE->STRIKER) || (u8)BattleActorIsReady((u8 *)SCENE->STRIKER))) {
      if (--SCENE->timer <= 0) {
        if (SCENE->RESULT == RESULT_DEATH) {
          SCENE->state = STATE_DEATH_TALK;
        } else {
          SCENE->state = STATE_NEXT_ACTION;
        }
      }
    }
    break;
  // a throw has motions of its own, a bow uses the ones of a strike
  case STATE_THROW:
    BattleActorTakeWeapon(PORT_CAST(u8 *, SCENE->STRIKER), NULL);
    VALUE = SCENE->KIND;
    if (VALUE == ACTION_CRITICAL_THROW) {
      MODE = MOTION_CRITICAL;
    }
    if (MODE == MOTION_CRITICAL && SCENE->RESULT == RESULT_DEATH) {
      MODE = MOTION_FATAL_CRITICAL;
    }
    if (VALUE == ACTION_MASTERY_THROW) {
      MODE = MOTION_MASTERY;
    }
    if (BattleActorGetWeaponType(SCENE->STRIKER) != WEAPON_TYPE_BOW) {
      BattleActorThrow(PORT_CAST(u8 *, SCENE->STRIKER), MODE);
      if (BattleActorGetWeaponType(SCENE->STRIKER) == WEAPON_TYPE_JAVELIN) {
        play_camera(SCENE, CAMERA_THROW_SPEAR, SCENE->STRIKER);
      } else {
        play_camera(SCENE, CAMERA_THROW_AXE, SCENE->STRIKER);
      }
    } else {
      BattleActorAttack(SCENE->STRIKER, MODE, SCENE->FOLLOWED);
      play_camera(SCENE, CAMERA_MAGIC, SCENE->STRIKER);
    }
    SCENE->state++;
    BattleSceneBeginSkills(SCENE, SHOW_STRIKER, 0);
    break;
  case STATE_THROW_LEAVES_HAND:
    if (ActorWidgetHasMark(PORT_CAST(Actor800E68A4 *, SCENE->STRIKER), MOTION_KEY_TAKE_WEAPON)) {
      BattleActorTakeArrow(static_cast<Actor8011848C *>(static_cast<void *>(SCENE->STRIKER)), NULL);
    }
    if (ActorWidgetHasMark(PORT_CAST(Actor800E68A4 *, SCENE->STRIKER), MOTION_KEY_RELEASE) || !ActorWidgetIsPlaying(SCENE->STRIKER)) {
      BattleActorShoot(SCENE->STRIKER);
      if (BattleActorGetWeaponType(SCENE->STRIKER) == WEAPON_TYPE_BOW || BattleActorGetWeaponType(SCENE->STRIKER) == WEAPON_TYPE_JAVELIN) {
        play_camera(SCENE, CAMERA_THROW_HIT, 0);
      }
      SCENE->state++;
    }
    break;
  case STATE_THROW_HIT:
    if (BattleWeaponHasLanded((void *)BattleActorGetWeapon(ACTOR_ATTACHMENT(SCENE->STRIKER)))) {
      VALUE = SCENE->KIND;
      if (VALUE == ACTION_MASTERY_THROW) {
        HIT_MOTION = MOTION_MASTERY;
      } else if (VALUE == ACTION_CRITICAL_THROW) {
        HIT_MOTION = MOTION_CRITICAL;
      } else {
        HIT_MOTION = MOTION_ATTACK;
      }
      if ((u32)(VALUE - ACTION_CRITICAL_THROW) <= 1 || SCENE->RESULT == RESULT_HIT || SCENE->RESULT == RESULT_DEATH) {
        BattleSceneListGaugeEffects((BattleScene800CB1F4 *)SCENE);
        if (SCENE->TARGET_HP_CHANGE < 0) {
          BattleActorDamage(SCENE->TARGET, HIT_MOTION, 0, SCENE->RESULT == RESULT_DEATH);
          BattleActorCheckReach(SCENE->TARGET);
          GaugeDamage(SCENE->TARGET_GAUGE, SCENE->TARGET_HP_CHANGE, 0, &SCENE->GAUGE_EFFECTS);
          LayoutShake(SCENE->LAYOUT, 0, 0x3C, lbl_80376528->QUAKE_SHOOT);
        } else {
          GaugeDamage(SCENE->TARGET_GAUGE, 0, 0, &SCENE->GAUGE_EFFECTS);
          BattleActorShowNoDamage(SCENE->TARGET);
          BattleActorCheckReach(SCENE->TARGET);
        }
        if (SCENE->STRIKER_HP_CHANGE < 0) {
          GaugeDamage(SCENE->STRIKER_GAUGE, SCENE->STRIKER_HP_CHANGE, 0, &SCENE->GAUGE_EFFECTS);
        } else if (SCENE->STRIKER_HP_CHANGE > 0) {
          GaugeHeal(SCENE->STRIKER_GAUGE, SCENE->STRIKER_HP_CHANGE);
        }
      } else {
        BattleActorShowMiss(SCENE->TARGET);
        BattleActorDodge(SCENE->TARGET, SCENE->FOLLOWED);
        BattleActorCheckReach(SCENE->TARGET);
      }
      SCENE->timer = PORT_BATTLE_TICKS(lbl_80376528->WAIT_SHOOT1);
      SCENE->state++;
      BattleSceneBeginSkills(SCENE, SHOW_TARGET, 0);
    }
    break;
  case STATE_THROW_END:
    if (!ActorWidgetIsPlaying(SCENE->STRIKER) || (u8)BattleActorIsReady((u8 *)SCENE->STRIKER)) {
      if (--SCENE->timer <= 0) {
        BattleActorTakeWeapon(PORT_CAST(u8 *, SCENE->STRIKER), NULL);
        ActorWidgetFade((void *)BattleActorGetWeapon(ACTOR_ATTACHMENT(SCENE->STRIKER)), (0.0599999987f));
        if (SCENE->RESULT == RESULT_DEATH) {
          SCENE->state = STATE_DEATH_TALK;
        } else {
          SCENE->state = STATE_NEXT_ACTION;
        }
      }
    }
    break;
  // waits until the caster stands still, then everything but the fighters goes dark
  case STATE_MAGIC:
    VALUE = SCENE->KIND;
    if (VALUE == ACTION_CRITICAL_MAGIC) {
      MODE = MOTION_CRITICAL;
    }
    if (VALUE == ACTION_MASTERY_MAGIC) {
      MODE = MOTION_MASTERY;
    }
#ifdef __MWERKS__
    if (SCENE->STRIKER->pad[0xD1] != 0 || !ActorWidgetIsPlaying(SCENE->STRIKER)) {
#else
    if (SCENE->STRIKER->LOOPS != 0 || !ActorWidgetIsPlaying(SCENE->STRIKER)) {
#endif
      BattleSceneDarken((BattleScene800CB1F4 *)SCENE, lbl_80376528->MAGIC_FADE_TIME, 0);
      if (BattleActorGetWeaponStyle(SCENE->STRIKER) == WEAPON_STYLE_MAGIC) {
        MODE += MOTION_THROW;
      }
      BattleActorAttack(SCENE->STRIKER, MODE, SCENE->FOLLOWED);
      BattleActorSetHoldLoop(SCENE->STRIKER, 1);
      switch (SCENE->KIND) {
      case ACTION_CRITICAL_MAGIC:
        play_camera(SCENE, CAMERA_CRITICAL_MAGIC, SCENE->STRIKER);
        break;
      case ACTION_MASTERY_MAGIC:
        play_camera(SCENE, CAMERA_MASTERY_MAGIC, SCENE->STRIKER);
        break;
      default:
        play_camera(SCENE, CAMERA_MAGIC, SCENE->STRIKER);
        break;
      }
      SCENE->state++;
      BattleSceneBeginSkills(SCENE, SHOW_STRIKER, 0);
    }
    break;
  case STATE_MAGIC_STARTS:
    if (ActorWidgetHasMark(PORT_CAST(Actor800E68A4 *, SCENE->STRIKER), MOTION_KEY_RELEASE) || (u8)BattleActorIsReady((u8 *)SCENE->STRIKER)) {
      BattleActorReleaseEffect(SCENE->STRIKER, 0);
      (*(void (*)(SceneStateView *arg0, const Str &s, StateActor *arg2))&BattleScenePlayCamera)(SCENE, (*(Str (*)(const Str &a, const char *b))&StrConcatChars)(BattleActorGetWeaponName(SCENE->STRIKER), POOL(AT0)), 0);
      SCENE->sub = 0;
      SCENE->state++;
    }
    break;
  // sub goes from 0 to 1 at the hit, 3 while the caster shines with the hp it drained, 2 after that or a dodge, and back to 0 with
  // the light
  case STATE_MAGIC_HIT:
    if (BattleActorMagicIsDodged(ACTOR_ATTACHMENT(SCENE->STRIKER)) && SCENE->RESULT == RESULT_MISS) {
      SCENE->sub = 2;
      BattleActorShowMiss(SCENE->TARGET);
      BattleActorDodge(SCENE->TARGET, SCENE->FOLLOWED);
      BattleActorCheckReach(SCENE->TARGET);
      (*(void (*)(SceneStateView *arg0))&BattleSceneEndMagic)(SCENE);
      if (BattleActorGetWeaponStyle(SCENE->STRIKER) == WEAPON_STYLE_MAGIC) {
        play_camera(SCENE, CAMERA_MAGIC_HIT, 0);
      }
    }
    if (BattleActorMagicHits(ACTOR_ATTACHMENT(SCENE->STRIKER)) && SCENE->sub == 0) {
      if (BattleActorGetWeaponStyle(SCENE->STRIKER) == WEAPON_STYLE_MAGIC) {
        play_camera(SCENE, CAMERA_MAGIC_HIT, 0);
      } else {
        (*(void (*)(SceneStateView *arg0, const Str &s, StateActor *arg2))&BattleScenePlayCamera)(SCENE, (*(Str (*)(const Str &a, const char *b))&StrConcatChars)(BattleActorGetWeaponName(SCENE->STRIKER), POOL(AT1)), 0);
      }
      SCENE->sub = 1;
      CRITICAL = SCENE->RESULT == RESULT_CRITICAL;
#ifdef __MWERKS__
      StrCopy(&WEAPON_NAME, &(*(Str (*)(void *arg0))&BattleWeaponGetName)((void *)BattleActorGetWeapon(ACTOR_ATTACHMENT(SCENE->STRIKER))));
#else
      BattleWeaponGetName(&WEAPON_NAME, BattleActorGetWeapon(ACTOR_ATTACHMENT(SCENE->STRIKER)));
#endif
      if ((*(u8 (*)(const Str &s, const char *t))&StrEqualsChars)(*(Str *)&WEAPON_NAME, POOL(FORBLAZE)) || (*(u8 (*)(const Str &s, const char *t))&StrEqualsChars)(*(Str *)&WEAPON_NAME, POOL(FIMBULVETR)) ||
          (*(u8 (*)(const Str &s, const char *t))&StrEqualsChars)(*(Str *)&WEAPON_NAME, POOL(MJOLNIR))) {
        CRITICAL = 1;
      }
      if (SCENE->RESULT == RESULT_HIT || SCENE->RESULT == RESULT_CRITICAL || SCENE->RESULT == RESULT_DEATH) {
        BattleSceneListGaugeEffects((BattleScene800CB1F4 *)SCENE);
        if (SCENE->TARGET_HP_CHANGE < 0) {
          BattleActorDamage(SCENE->TARGET, CRITICAL, 1, SCENE->RESULT == RESULT_DEATH);
          BattleActorCheckReach(SCENE->TARGET);
          GaugeDamage(SCENE->TARGET_GAUGE, SCENE->TARGET_HP_CHANGE, 0, &SCENE->GAUGE_EFFECTS);
          LayoutShake(SCENE->LAYOUT, 0, 0x3C, lbl_80376528->QUAKE_MAGIC);
        } else if (SCENE->TARGET_HP_CHANGE > 0) {
          GaugeHeal(SCENE->TARGET_GAUGE, SCENE->TARGET_HP_CHANGE);
        } else {
          GaugeDamage(SCENE->TARGET_GAUGE, 0, 0, &SCENE->GAUGE_EFFECTS);
          BattleActorShowNoDamage(SCENE->TARGET);
          BattleActorCheckReach(SCENE->TARGET);
        }
      } else {
        BattleActorShowMiss(SCENE->TARGET);
        BattleActorDodge(SCENE->TARGET, SCENE->FOLLOWED);
        BattleActorCheckReach(SCENE->TARGET);
        (*(void (*)(SceneStateView *arg0))&BattleSceneEndMagic)(SCENE);
      }
      if (SCENE->TARGET_SKILLS[0] == SHOW_ASSASSINATE_TARGET) {
        BattleSceneBeginSkills(SCENE, SHOW_TARGET, 0);
      }
      (*(void (*)(void *p, s32 n))&(*(void (*)(void *p, s32 n))&(*(void (*)(void *, s32))&__dt__3StrFv)))(&WEAPON_NAME, -1);
    }
    if (BattleActorDrainArrives(ACTOR_ATTACHMENT(SCENE->STRIKER)) && SCENE->sub != 2) {
      if (PREVIEW_IS_OPEN != 0) {
        GaugeHeal(SCENE->STRIKER_GAUGE, -SCENE->TARGET_HP_CHANGE);
      } else {
        GaugeHeal(SCENE->STRIKER_GAUGE, SCENE->STRIKER_HP_CHANGE);
      }
      ActorWidgetFlash(SCENE->STRIKER, 0x80, 0x50, (2.0f));
      SCENE->sub = 3;
    }
    if (BattleWeaponCasterIsFree((void *)BattleActorGetWeapon(ACTOR_ATTACHMENT(SCENE->STRIKER))) || (*(u8 (*)(SceneStateView *arg0))&BattleSceneMagicIsOver)(SCENE)) {
      BattleActorSetHoldLoop(SCENE->STRIKER, 0);
    }
    if (ActorWidgetGetFlashTicks(SCENE->STRIKER) == 1 && SCENE->sub == 3) {
      ActorWidgetFlash(SCENE->STRIKER, 0xFF, 0x200, (-2.0f));
      SCENE->sub = 2;
    }
    if ((*(u8 (*)(SceneStateView *arg0))&BattleSceneMagicIsOver)(SCENE) && SCENE->sub != 0) {
      LayoutEndShake(SCENE->LAYOUT, lbl_80376528->QUAKE);
      if (SCENE->FOLLOWED == 0) {
        (*(void (*)(SceneStateView *a0, s32 a1, s32 a2))&BattleSceneLighten)(SCENE, lbl_80376528->MAGIC_FADE_TIME, 0);
      }
      if (BattleActorHoldsPose(SCENE->STRIKER)) {
        if (SCENE->FOLLOWED != 0) {
          ActorWidgetStop(SCENE->STRIKER);
        } else {
          BattleActorGuard(PORT_CAST(u8 *, SCENE->STRIKER), 1);
        }
      }
      SCENE->sub = 0;
    }
    if ((*(u8 (*)(SceneStateView *arg0))&BattleSceneMagicIsOver)(SCENE) && (u8)BattleActorIsReady((u8 *)SCENE->TARGET)) {
      SCENE->timer = lbl_80376528->WAIT_MAGIC1;
      SCENE->state++;
    }
    break;
  case STATE_MAGIC_END:
    if (--SCENE->timer <= 0) {
      if (SCENE->RESULT == RESULT_DEATH) {
        SCENE->state = STATE_DEATH_TALK;
      } else {
        SCENE->state = STATE_NEXT_ACTION;
      }
    }
    break;
  case STATE_BREATH:
    if (SCENE->KIND == ACTION_CRITICAL_BREATH) {
      MODE = MOTION_CRITICAL;
    }
#ifdef __MWERKS__
    if (SCENE->STRIKER->pad[0xD1] != 0 || !ActorWidgetIsPlaying(SCENE->STRIKER)) {
#else
    if (SCENE->STRIKER->LOOPS != 0 || !ActorWidgetIsPlaying(SCENE->STRIKER)) {
#endif
      BattleActorAttack(SCENE->STRIKER, MODE, SCENE->FOLLOWED);
      switch (SCENE->KIND) {
      case ACTION_CRITICAL_BREATH:
        play_camera(SCENE, CAMERA_CRITICAL_MAGIC, SCENE->STRIKER);
        break;
      default:
        play_camera(SCENE, CAMERA_MAGIC, SCENE->STRIKER);
        break;
      }
      SCENE->state++;
      BattleSceneBeginSkills(SCENE, SHOW_STRIKER, 0);
    }
    break;
  case STATE_BREATH_STARTS:
    if (ActorWidgetHasMark(PORT_CAST(Actor800E68A4 *, SCENE->STRIKER), MOTION_KEY_RELEASE) || (u8)BattleActorIsReady((u8 *)SCENE->STRIKER)) {
      BattleActorBreathe(SCENE->STRIKER);
      switch (SCENE->KIND) {
      case ACTION_CRITICAL_BREATH:
        play_camera(SCENE, CAMERA_CRITICAL_MAGIC_HIT, 0);
        break;
      default:
        play_camera(SCENE, CAMERA_MAGIC_HIT, 0);
        break;
      }
      SCENE->sub = 0;
      SCENE->state++;
    }
    break;
  case STATE_BREATH_HIT:
    if (BattleActorMagicHits(ACTOR_ATTACHMENT(SCENE->STRIKER))) {
      SCENE->sub = 1;
      CRITICAL = SCENE->RESULT == RESULT_CRITICAL;
      if ((u32)SCENE->RESULT <= RESULT_CRITICAL || SCENE->RESULT == RESULT_DEATH) {
        BattleSceneListGaugeEffects((BattleScene800CB1F4 *)SCENE);
        if (SCENE->TARGET_HP_CHANGE < 0) {
          if ((*(u8 (*)(const Str &s, const char *t))&StrEqualsChars)(BattleActorGetWeaponName(SCENE->STRIKER), POOL(RED_BREATH))) {
#ifdef __MWERKS__
            (*(void (*)(void *arg0, const Str &s, s32 arg2))&BattleActorFootEffect)(SCENE->TARGET, Str(POOL(EID_RED_BREATH_HIT)), 0);
#else
            StrRaw EFFECT_NAME;
            port_str_init(&EFFECT_NAME, POOL(EID_RED_BREATH_HIT));
            BattleActorFootEffect(static_cast<Actor8011848C *>(static_cast<void *>(SCENE->TARGET)), &EFFECT_NAME, 0);
            port_str_destroy(&EFFECT_NAME, -1);
#endif
          } else {
#ifdef __MWERKS__
            (*(void (*)(void *arg0, const Str &s, s32 arg2))&BattleActorFootEffect)(SCENE->TARGET, Str(POOL(EID_WHITE_BREATH_HIT)), 0);
#else
            StrRaw EFFECT_NAME;
            port_str_init(&EFFECT_NAME, POOL(EID_WHITE_BREATH_HIT));
            BattleActorFootEffect(static_cast<Actor8011848C *>(static_cast<void *>(SCENE->TARGET)), &EFFECT_NAME, 0);
            port_str_destroy(&EFFECT_NAME, -1);
#endif
          }
          BattleActorDamage(SCENE->TARGET, CRITICAL, 1, SCENE->RESULT == RESULT_DEATH);
          GaugeDamage(SCENE->TARGET_GAUGE, SCENE->TARGET_HP_CHANGE, 0, &SCENE->GAUGE_EFFECTS);
          LayoutShake(SCENE->LAYOUT, 0, 0x3C, lbl_80376528->QUAKE_MAGIC);
        } else if (SCENE->TARGET_HP_CHANGE > 0) {
          GaugeHeal(SCENE->TARGET_GAUGE, SCENE->TARGET_HP_CHANGE);
        } else {
          GaugeDamage(SCENE->TARGET_GAUGE, 0, 0, &SCENE->GAUGE_EFFECTS);
          BattleActorShowNoDamage(SCENE->TARGET);
        }
      } else {
        BattleActorShowMiss(SCENE->TARGET);
        BattleActorDodge(SCENE->TARGET, SCENE->FOLLOWED);
      }
      BattleActorCheckReach(SCENE->TARGET);
      if (SCENE->TARGET_SKILLS[0] == SHOW_ASSASSINATE_TARGET) {
        BattleSceneBeginSkills(SCENE, SHOW_TARGET, 0);
      }
    }
    if (SCENE->sub != 0 && (!ActorWidgetIsPlaying(SCENE->STRIKER) || (u8)BattleActorIsReady((u8 *)SCENE->STRIKER)) && (u8)BattleActorIsReady((u8 *)SCENE->TARGET)) {
      SCENE->timer = lbl_80376528->WAIT_MAGIC1;
      SCENE->state++;
    }
    break;
  case STATE_BREATH_END:
    if (--SCENE->timer <= 0) {
      if (SCENE->RESULT == RESULT_DEATH) {
        SCENE->state = STATE_DEATH_TALK;
      } else {
        SCENE->state = STATE_NEXT_ACTION;
      }
    }
    break;
  case STATE_COUNTER:
    SCENE->state = STATE + 1;
    BattleSceneBeginSkills(SCENE, SHOW_STRIKER, 0);
    break;
  // the change may be on either side of the action
  case STATE_COUNTER_HIT:
    StrVectorClear(&SCENE->GAUGE_EFFECTS);
    if (SCENE->STRIKER_HP_CHANGE < 0) {
      BattleActorDamage(SCENE->TARGET, MOTION_NONE, 0, SCENE->RESULT == RESULT_DEATH);
      GaugeDamage(SCENE->TARGET_GAUGE, SCENE->STRIKER_HP_CHANGE, 0, &SCENE->GAUGE_EFFECTS);
      LayoutShake(SCENE->LAYOUT, 0, 0x3C, lbl_80376528->QUAKE_SKILL);
    } else if (SCENE->TARGET_HP_CHANGE < 0) {
      BattleActorDamage(SCENE->TARGET, MOTION_NONE, 0, SCENE->RESULT == RESULT_DEATH);
      GaugeDamage(SCENE->TARGET_GAUGE, SCENE->TARGET_HP_CHANGE, 0, &SCENE->GAUGE_EFFECTS);
      LayoutShake(SCENE->LAYOUT, 0, 0x3C, lbl_80376528->QUAKE_SKILL);
    } else {
      BattleActorShowNoDamage(SCENE->TARGET);
    }
    SCENE->state++;
    break;
  case STATE_COUNTER_END:
    if ((!ActorWidgetIsPlaying(SCENE->STRIKER) || (u8)BattleActorIsReady((u8 *)SCENE->STRIKER)) && (u8)BattleActorIsReady((u8 *)SCENE->TARGET)) {
      if (SCENE->RESULT == RESULT_DEATH) {
        SCENE->state = STATE_DEATH_TALK;
      } else {
        SCENE->state = STATE_NEXT_ACTION;
      }
    }
    break;
  // the last words of the one that died
  case STATE_DEATH_TALK:
    if (!ActorWidgetIsPlaying(SCENE->STRIKER) || (u8)BattleActorIsReady((u8 *)SCENE->STRIKER)) {
      play_camera(SCENE, CAMERA_DEATH, 0);
      if (PREVIEW_IS_OPEN == 0 && (u8)EventHasDieTalk()) {
        animateLayer(SCENE->LAYOUT, Str(POOL(WINDOW)), 4, lbl_80376528->FADE_OUT_DIE_TALK);
        animateLayer(SCENE->LAYOUT, Str(POOL(CAPTION)), 4, lbl_80376528->FADE_OUT_DIE_TALK);
      }
      if (PREVIEW_IS_OPEN == 0) {
        EventRunDieTalk(lbl_80375B2C);
      }
      NEXT_TICK = 1;
      SCENE->state++;
    }
    break;
  // the dying motion. the death effect starts a little before it ends
  case STATE_DEATH:
    animateLayer(SCENE->LAYOUT, Str(POOL(WINDOW)), 1, lbl_80376528->FADE_IN_DIE_TALK);
    animateLayer(SCENE->LAYOUT, Str(POOL(CAPTION)), 1, lbl_80376528->FADE_IN_DIE_TALK);
    BattleActorDie(SCENE->TARGET);
    SCENE->timer = ActorWidgetFindMark(SCENE->TARGET, MOTION_KEY_DEATH_END, 0);
    if (SCENE->timer == -1) {
      SCENE->timer = ActorWidgetGetMotionTicks(SCENE->TARGET);
    }
    SCENE->timer -= lbl_80376528->DEATH_EFFECT_TIME;
    if (SCENE->timer < 1) {
      SCENE->timer = 1;
    }
    SCENE->state++;
    break;
  // an immortal unit stays where it lies
  case STATE_DEATH_FALLS:
    if (SCENE->timer >= 0) {
      if (--SCENE->timer == 0) {
        if (SCENE->LOSER_IMMORTAL == 0) {
#ifdef __MWERKS__
          (*(void (*)(void *arg0, const Str &s, s32 arg2))&BattleActorFootEffect)(SCENE->TARGET, Str(POOL(EID_DEATH)), 0);
#else
          StrRaw EFFECT_NAME;
          port_str_init(&EFFECT_NAME, POOL(EID_DEATH));
          BattleActorFootEffect(static_cast<Actor8011848C *>(static_cast<void *>(SCENE->TARGET)), &EFFECT_NAME, 0);
          port_str_destroy(&EFFECT_NAME, -1);
#endif
        }
        SCENE->timer = -1;
      }
    }
    if (ActorWidgetHasMark(PORT_CAST(Actor800E68A4 *, SCENE->TARGET), MOTION_KEY_DEATH_END) || !ActorWidgetIsPlaying(SCENE->TARGET)) {
      if (SCENE->LOSER_IMMORTAL == 0) {
        BattleActorFadeOut(SCENE->TARGET);
        SCENE->state++;
      } else {
        SCENE->timer = PORT_BATTLE_TICKS(lbl_80376528->WAIT_DIE1);
        SCENE->state = STATE_NEXT_ACTION;
      }
    }
    break;
  case STATE_DEATH_FADES:
    if (!BattleActorIsFading(SCENE->TARGET)) {
      ActorWidgetStop(SCENE->TARGET);
      SCENE->timer = PORT_BATTLE_TICKS(lbl_80376528->WAIT_DIE1);
      SCENE->state = STATE_NEXT_ACTION;
    }
    break;
  case STATE_WAIT_EXP:
    if (--SCENE->timer <= 0) {
      SCENE->timer = MODE;
      if (SCENE->EXP_GAINED != 0) {
        SCENE->state++;
      } else {
        SCENE->state = STATE_FADE_OUT;
      }
    }
    break;
  // darkens the stage step by step, then shows the experience bar
  case STATE_EXP:
#ifdef __MWERKS__
    ACTOR = (StateActor *)(void *)SCENE->LAYOUT->v2(POOL(RECT), POOL(FADE));
    WidgetShow(ACTOR);
    ACTOR->v11(0, 0, 0, SCENE->timer);
#else
    if (Widget800E3540 *OVERLAY = dynamic_cast<Widget800E3540 *>(SCENE->LAYOUT->v2(POOL(RECT), POOL(FADE)))) {
      OVERLAY->SHOW = 1;
      OVERLAY->v11(0, 0, 0, PORT_BATTLE_SHADE(SCENE->timer, lbl_80376528->FADE_SPEED_EXP, lbl_80376528->FADE_EXP));
    }
#endif
    SCENE->timer += PORT_BATTLE_STEP(lbl_80376528->FADE_SPEED_EXP, lbl_80376528->FADE_EXP);
    if (SCENE->timer >= lbl_80376528->FADE_EXP) {
      ExpWindowOpen(lbl_80375B2C);
      NEXT_TICK = 1;
      SCENE->state = STATE_LEVEL_UP;
    }
    break;
  // once the bar is done the level up panel opens for the player's unit, which is put in the middle when it isn't on the screen
  case STATE_LEVEL_UP:
    if (LevelUpOpenAfterFight(lbl_80375B2C)) {
      animateLayer(SCENE->LAYOUT, Str(POOL(WINDOW)), 1, lbl_80376528->FADE_OUT_LEVEL_UP);
      animateLayer(SCENE->LAYOUT, Str(POOL(CAPTION)), 1, lbl_80376528->FADE_OUT_LEVEL_UP);
      SCENE->CAMERA_ANIMATED = 1;
      LayoutSetCameraAnimated(SCENE->LAYOUT, SCENE->CAMERA_ANIMATED);
      if (SCENE->ATTACKER_FACTION == 0) {
        if (SCENE->ATTACKER_ON_RIGHT == 0) {
          SCENE->SIDE = 0;
          SCENE->FROM_RIGHT = 0;
        } else {
          SCENE->SIDE = 0;
          SCENE->FROM_RIGHT = 1;
        }
        ACTOR = SCENE->ATTACKER;
      } else {
        if (SCENE->ATTACKER_ON_RIGHT == 0) {
          SCENE->SIDE = 1;
          SCENE->FROM_RIGHT = 1;
        } else {
          SCENE->SIDE = 1;
          SCENE->FROM_RIGHT = 0;
        }
        ACTOR = SCENE->DEFENDER;
      }
      if (ACTOR != NULL) {
#ifdef __MWERKS__
        if (ACTOR->pad[0x2C] == 0) {
#else
        if (ACTOR->SHOW == 0) {
#endif
          ACTOR->v7((0.0f), (0.0f), (0.0f));
        }
        WidgetShow(ACTOR);
        if ((*(void *(*)(StateActor *arg0))&BattleActorGetWeapon)(ACTOR) != NULL) {
          WidgetShow((void *)BattleActorGetWeapon(ACTOR_ATTACHMENT(ACTOR)));
        }
      }
      (*(void (*)(SceneStateView *arg0, const Str &s, StateActor *arg2))&BattleScenePlayCamera)(SCENE, Str(POOL(LEVEL_UP)), 0);
      NEXT_TICK = 1;
      SCENE->state++;
    } else {
      // the timer still holds the darkening's alpha here, so the original waits another 64 ticks
      PORT_BATTLE_CUT(SCENE->timer);
      SCENE->state = STATE_FADE_OUT;
    }
    break;
  case STATE_AFTER_LEVEL_UP:
    animateLayer(SCENE->LAYOUT, Str(POOL(WINDOW)), 1, lbl_80376528->FADE_IN_LEVEL_UP);
    animateLayer(SCENE->LAYOUT, Str(POOL(CAPTION)), 1, lbl_80376528->FADE_IN_LEVEL_UP);
    SCENE->timer = PORT_BATTLE_TICKS(lbl_80376528->WAIT_LEVEL_UP1);
    SCENE->state = STATE_FADE_OUT;
    break;
  // the class change: only the old model and its weapon show, without the plates
  case STATE_CLASS_CHANGE:
    WidgetShow(SCENE->ATTACKER);
    WidgetHide(SCENE->DEFENDER);
    LayoutShowWidget(SCENE->LAYOUT, Str(POOL(WEAPON)), Str(POOL(WEAPON0)));
    LayoutHideWidget(SCENE->LAYOUT, Str(POOL(WEAPON)), Str(POOL(WEAPON1)));
    ActorWidgetStartMotion((struct Actor800E68A4 *)SCENE->ATTACKER, POOL(STANCE), 1, 0, 0, 0xA, (1.0f));
    ActorWidgetStartMotion((struct Actor800E68A4 *)SCENE->DEFENDER, POOL(STANCE), 1, 0, 0, 0xA, (1.0f));
    SCENE->ATTACKER->v9((0.0f), (0.0f), (0.0f));
    SCENE->DEFENDER->v9((0.0f), (0.0f), (0.0f));
#ifdef __MWERKS__
    LayoutHideLayer(SCENE->LAYOUT, Str(POOL(WINDOW)));
    LayoutHideLayer(SCENE->LAYOUT, Str(POOL(CAPTION)));
    LayoutHideLayer(SCENE->LAYOUT, Str(POOL(NAME_PLATE_L)));
    LayoutHideLayer(SCENE->LAYOUT, Str(POOL(NAME_PLATE_R)));
#else
    {
      const char *NAMES[] = {POOL(WINDOW), POOL(CAPTION), POOL(NAME_PLATE_L), POOL(NAME_PLATE_R)};
      for (const char *NAME : NAMES) {
        Widget800DFFEC *LAYER = SCENE->LAYOUT->v2("Layer", NAME);
        if (LAYER != NULL) LAYER->SHOW = 0;
      }
    }
#endif
    SCENE->state++;
    break;
  case STATE_CLASS_CHANGE_CAMERA:
    (*(void (*)(SceneStateView *arg0, const Str &s, StateActor *arg2))&BattleScenePlayCamera)(SCENE, Str(POOL(CLASS_CHANGE)), 0);
    SCENE->timer = lbl_80376528->WAIT_CLASS_CHANGE0;
    SCENE->state++;
    break;
  case STATE_CLASS_CHANGE_EFFECT:
    if (--SCENE->timer <= 0) {
#ifdef __MWERKS__
      BattleSceneStartEffect((BattleScene800CB1F4 *)SCENE, POOL(EID_CLASS_CHANGE));
#else
      BattleSceneStartEffect(static_cast<BattleScene800CB1F4 *>(static_cast<void *>(SCENE)), POOL(EID_CLASS_CHANGE));
#endif
      SCENE->timer = 0x258;
      SCENE->state++;
    }
    break;
  // the light hides the moment the new model takes the place of the old one
  case STATE_CLASS_CHANGE_SWAP:
    if (--SCENE->timer <= 0) {
      WidgetHide(SCENE->ATTACKER);
      WidgetShow(SCENE->DEFENDER);
      LayoutHideWidget(SCENE->LAYOUT, Str(POOL(WEAPON)), Str(POOL(WEAPON0)));
      LayoutShowWidget(SCENE->LAYOUT, Str(POOL(WEAPON)), Str(POOL(WEAPON1)));
      SCENE->state++;
    }
    break;
  case STATE_CLASS_CHANGE_END:
    if ((*(u8 (*)(SceneStateView *arg0))&BattleSceneMagicIsOver)(SCENE)) {
      SCENE->state++;
    }
    break;
  case STATE_UNUSED_36:
    SCENE->state = STATE + 1;
    break;
  case STATE_UNUSED_37:
    SCENE->state = STATE_FADE_OUT;
    break;
  // fades the picture and the music
  case STATE_FADE_OUT:
    if (--SCENE->timer <= 0) {
      if (PREVIEW_IS_OPEN == 0) {
        ProcStartBlocking(lbl_80297A2C, lbl_80375B2C);
        SoundStop(BGM_SLOTS + 1, 0x6A4);
      }
      NEXT_TICK = 1;
      SCENE->state++;
    }
    break;
  case STATE_LEAVE:
    if (--SCENE->timer <= 0) {
      if (PREVIEW_IS_OPEN != 0) {
        MODE = lbl_80375B24->AT_END;
      }
      switch (MODE) {
      case 1:
        break;
      case 0:
      case 2:
        if (SCENE->CAMERA_EDITOR == 0) {
          SCENE->FINISHED = 1;
          (*(void (*)(SceneStateView *arg0))&BattleSceneStopMusic)(SCENE);
        }
        break;
      }
      SCENE->state++;
    }
    break;
  }
  if (PREVIEW_IS_OPEN != 0 && SCENE->CAMERA_EDITOR == 0 && (PadGetPressed(PLAYER_PAD) & 0x1000)) {
    SCENE->FINISHED = 1;
    lbl_80375B24->AT_END = 0;
    PreviewStopFights();
    (*(void (*)(SceneStateView *arg0))&BattleSceneStopMusic)(SCENE);
  }
  if (SCENE->RESTART != 0) {
    SCENE->RESTART = 0;
    SCENE->state = STATE_BEGIN;
    SCENE->LOG->pos = 0;
  }
  SCENE->STATE_TIME--;
  if (SCENE->state == STATE || NEXT_TICK) {
    return 0;
  }
  SCENE->STATE_TIME = 0x4B0;
  return 1;
}
#pragma force_active off
}
#pragma pop
#pragma force_active off
#pragma pop
#pragma pop

#undef BattleActorDamage
#pragma pop

/* tu file StrEqualsChars */
#pragma push
#pragma force_active on
// whether a string equals TEXT
PORT_C_ENTRY s32 StrEqualsChars(s32 *STRING, sptr TEXT) {
    return StrCompare(STRING, 0, *STRING, (const char *)TEXT, strlen((const char *)TEXT)) == 0;
}
#pragma pop

/* tu file PadGetPressed */
#pragma push
// the buttons that went down in this poll
s32 PadGetPressed(void *PAD) {
    s32 HELD;

    const Pad802F9918 *CONTROLLER = (const Pad802F9918 *)PAD;
    HELD = CONTROLLER->held;
    return HELD & (CONTROLLER->prev ^ HELD);
}
#pragma pop

/* tu file BattleSceneDelete */
#pragma push
#pragma cplusplus on

extern "C" {
void BattleSubClose(void *arg0);
void __dl__FPv(void *arg0);
void MapFree(void *arg0);
void MapSetCurrent(sptr arg0);

void *StrVectorDestroy(void *arg0, s16 arg1);

static inline void delete_config(Cfg80376528 *CONFIG) {
  if (CONFIG != NULL) {
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&CONFIG->FLASH_EFFECT2, -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&CONFIG->FLASH_EFFECT, -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(CONFIG, -1);
    __dl__FPv(CONFIG);
  }
}
}

#pragma push
#pragma force_active on
extern "C" {
// the destructor of the scene. the debug battle keeps the tuning values and the map
#ifdef __MWERKS__
u8 *BattleSceneDelete(u8 *OBJECT, s32 FLAGS) {
  BattleScene800CB1F4 *SCENE = reinterpret_cast<BattleScene800CB1F4 *>(OBJECT);
  UiSub *LAYOUT;

  if (OBJECT != NULL) {
    BattleSubClose(OBJECT);
    LAYOUT = reinterpret_cast<UiSub *>(SCENE->LAYOUT);
    if (LAYOUT != NULL) {
      LAYOUT->v1(1);
    }
    SCENE->LAYOUT = 0;
    if (PREVIEW_IS_OPEN == 0) {
      delete_config(lbl_80376528);
    }
    if (SCENE->ATTACKER_ARCHIVE != NULL) {
      CacheRelease(SCENE->ATTACKER_ARCHIVE);
    }
    if (SCENE->DEFENDER_ARCHIVE != NULL) {
      CacheRelease(SCENE->DEFENDER_ARCHIVE);
    }
    if (SCENE->SUPPORT_ARCHIVE != NULL) {
      CacheRelease(SCENE->SUPPORT_ARCHIVE);
    }
    if (SCENE->ATTACKER_CAMERAS != NULL) {
      CacheRelease(SCENE->ATTACKER_CAMERAS);
    }
    if (SCENE->DEFENDER_CAMERAS != NULL) {
      CacheRelease(SCENE->DEFENDER_CAMERAS);
    }
    if (SCENE->SUPPORT_CAMERAS != NULL) {
      CacheRelease(SCENE->SUPPORT_CAMERAS);
    }
    if (SCENE->MAGIC_CAMERAS != NULL) {
      CacheRelease(SCENE->MAGIC_CAMERAS);
    }
    if (SCENE->ARCHIVE != NULL) {
      CacheRelease(SCENE->ARCHIVE);
    }
    if (PREVIEW_IS_OPEN == 0) {
      MapFree(NULL);
      MapSetCurrent(SCENE->MAP_ENTITIES);
    }
    if (&SCENE->ACTIONS != NULL && &SCENE->ACTIONS != NULL) {
      SceneActionVectorDestroy(&SCENE->ACTIONS, 0);
    }
    if (&SCENE->GAUGE_EFFECTS != NULL && &SCENE->GAUGE_EFFECTS != NULL) {
      StrVectorDestroy(&SCENE->GAUGE_EFFECTS, 0);
    }
    if (&SCENE->MODEL_NAMES != NULL && &SCENE->MODEL_NAMES != NULL && SCENE->MODEL_NAMES.HEAD.l != NULL) {
      StrTreeDeleteNodes(&SCENE->MODEL_NAMES, (Node__41 *)SCENE->MODEL_NAMES.HEAD.l);
    }
    if (&SCENE->SKY_NAMES != NULL && &SCENE->SKY_NAMES != NULL) {
      StrVectorDestroy(&SCENE->SKY_NAMES, 0);
    }
    if (&SCENE->TERRAIN_NAMES != NULL && &SCENE->TERRAIN_NAMES != NULL) {
      StrVectorDestroy(&SCENE->TERRAIN_NAMES, 0);
    }
    if (&SCENE->SKILL_EFFECTS != NULL && &SCENE->SKILL_EFFECTS != NULL) {
      StrVectorDestroy(&SCENE->SKILL_EFFECTS, 0);
    }
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->CAMERA_LIST, -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->CAMERAS[CAMERA_THROW_HIT], -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->CAMERAS[CAMERA_THROW_AXE], -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->CAMERAS[CAMERA_THROW_SPEAR], -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->CAMERAS[CAMERA_MASTERY_MAGIC_HIT], -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->CAMERAS[CAMERA_MASTERY_MAGIC], -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->CAMERAS[CAMERA_CRITICAL_MAGIC_HIT], -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->CAMERAS[CAMERA_CRITICAL_MAGIC], -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->CAMERAS[CAMERA_MAGIC_HIT], -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->CAMERAS[CAMERA_MAGIC], -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->CAMERAS[CAMERA_FATAL_CRITICAL], -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->CAMERAS[CAMERA_CRITICAL], -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->CAMERAS[CAMERA_DEATH], -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->CAMERAS[CAMERA_ATTACK], -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->CAMERAS[CAMERA_RUN], -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->CAMERAS[CAMERA_EDIT], -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->SUPPORT_MODEL, -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->DEFENDER_MODEL, -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->ATTACKER_MODEL, -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->SUPPORT_PID, -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->DEFENDER_PID, -1);
    (*(void (*)(void *arg0, s32 arg1))&__dt__3StrFv)(&SCENE->ATTACKER_PID, -1);
    if ((s16)FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}
#else
u8 *BattleSceneDelete(u8 *OBJECT, s32 FLAGS) {
  BattleScene800CB1F4 *SCENE = reinterpret_cast<BattleScene800CB1F4 *>(OBJECT);
  if (SCENE == NULL) {
    return NULL;
  }
  BattleSubClose(OBJECT);
  delete CAMERA_EDITOR_WINDOW;
  CAMERA_EDITOR_WINDOW = NULL;
  delete SCENE->SYSTEM_LAYOUT;
  SCENE->SYSTEM_LAYOUT = NULL;
  if (SCENE->LAYOUT != NULL) {
    delete SCENE->LAYOUT;
    SCENE->LAYOUT = NULL;
  }
  if (PREVIEW_IS_OPEN == 0) {
    port_cfg_destroy(lbl_80376528);
    lbl_80376528 = NULL;
  }
  void *RESOURCES[] = {SCENE->ATTACKER_ARCHIVE, SCENE->DEFENDER_ARCHIVE, SCENE->SUPPORT_ARCHIVE, SCENE->ATTACKER_CAMERAS, SCENE->DEFENDER_CAMERAS,
                       SCENE->SUPPORT_CAMERAS, SCENE->MAGIC_CAMERAS, SCENE->ARCHIVE};
  for (unsigned i = 0; i < sizeof(RESOURCES) / sizeof(RESOURCES[0]); ++i) {
    if (RESOURCES[i] != NULL) {
      CacheRelease(RESOURCES[i]);
    }
  }
  if (PREVIEW_IS_OPEN == 0) {
    MapFree(NULL);
    MapSetCurrent(SCENE->MAP_ENTITIES);
  }
  __dl__FPv(SCENE->ACTIONS.data);
  StrVectorDestroy(&SCENE->GAUGE_EFFECTS, 0);
  port_str_tree_destroy(&SCENE->MODEL_NAMES);
  StrVectorDestroy(&SCENE->SKY_NAMES, 0);
  StrVectorDestroy(&SCENE->TERRAIN_NAMES, 0);
  StrVectorDestroy(&SCENE->SKILL_EFFECTS, 0);
  StrRaw *STRINGS[] = {
    &SCENE->CAMERA_LIST, &SCENE->CAMERAS[CAMERA_THROW_HIT], &SCENE->CAMERAS[CAMERA_THROW_AXE], &SCENE->CAMERAS[CAMERA_THROW_SPEAR], &SCENE->CAMERAS[CAMERA_MASTERY_MAGIC_HIT],
    &SCENE->CAMERAS[CAMERA_MASTERY_MAGIC], &SCENE->CAMERAS[CAMERA_CRITICAL_MAGIC_HIT], &SCENE->CAMERAS[CAMERA_CRITICAL_MAGIC], &SCENE->CAMERAS[CAMERA_MAGIC_HIT], &SCENE->CAMERAS[CAMERA_MAGIC],
    &SCENE->CAMERAS[CAMERA_FATAL_CRITICAL], &SCENE->CAMERAS[CAMERA_CRITICAL], &SCENE->CAMERAS[CAMERA_DEATH], &SCENE->CAMERAS[CAMERA_ATTACK], &SCENE->CAMERAS[CAMERA_RUN],
    &SCENE->CAMERAS[CAMERA_EDIT], &SCENE->SUPPORT_MODEL, &SCENE->DEFENDER_MODEL, &SCENE->ATTACKER_MODEL, &SCENE->SUPPORT_PID,
    &SCENE->DEFENDER_PID, &SCENE->ATTACKER_PID,
  };
  for (unsigned i = 0; i < sizeof(STRINGS) / sizeof(STRINGS[0]); ++i) {
    port_str_destroy(STRINGS[i], -1);
  }
  if (static_cast<s16>(FLAGS) > 0) {
    __dl__FPv(SCENE);
  }
  return OBJECT;
}
#endif
#pragma force_active off
}
#pragma pop
#pragma force_active off
#pragma pop

/* tu file BattleSceneInit */
#pragma push
// battle scene setup: a constructor of a class with Str members, written as a plain function
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma always_inline on

#ifdef __MWERKS__
struct SStr__11 {
  u32 a, b, c;
  SStr__11() { b = 0; a = 0; c = 0; b = 0; }

};
extern "C++" {
inline char *StrChars(const SStr__11 *STRING) {
  return StrChars(reinterpret_cast<const StrRaw *>(STRING));
}
}
#else
typedef StrRaw SStr__11;
#endif

struct Cmp_800CB1F4 { Cmp_800CB1F4() {} };

struct Tree {
  s32 a, b;
  u8 c;
  void *d;
};

extern "C" {
void InterpInit(Interp800DF95C *STATE);
#ifdef PORT_GAME_SDK
s64 OSGetTime(void);
#endif
Obj_80040A70 *MapInitRecord(s32 arg0);
void *LayoutConstruct(void *p, s32 a1, const Str &a2);
void ToolWinFocus(void *);
void LayoutSetShakes(Layout800E8D50 *d, u8 v);
void BattleSubOpen(void);
#ifdef __MWERKS__
void BattleActorSetColors(Actor8011848C *ACTOR, u32 ARMY, const StrRaw *PERSON, const StrRaw *MODEL);
#endif
void BattleActorSetTerrain(void *p, const Terrain80167050 *TERRAIN);
void BattleActorSetPartner(void *p, const char *s);
f32 BattleActorGetReach(void *p);
void BattleActorSetReach(void *p, f32 f);
const char *PersonGetName(uptr a);
#ifdef __MWERKS__
void CaptionSetText(void *p, const Str &s);
#else
void CaptionSetText(void *CAPTION, void *TEXT);
#endif
void BattleLogPrint(s16 *p);
void MuEffectPreloadWithFlags(const char *s, s32 n);
}

#ifdef PORT_AURORA
#define MS(t) OSTicksToMilliseconds(OSGetTime() - (t))
#else
#define MS(t) ((OSGetTime() - (t)) / ((*(u32 *)0x800000F8 / 4) / 1000))
#endif

static inline void clear_text__31(StrRaw *STRING) {
  STRING->size = 0;
  STRING->cap = 0;
  STRING->data = 0;
  STRING->cap = 0;
}

static inline void set_text__11(void *STRING, const char *TEXT) {
  StrAssignChars(STRING, (sptr)TEXT, strlen(TEXT));
}

static inline void init_members(BattleScene800CB1F4 *SCENE) {
  clear_text__31(&SCENE->ATTACKER_PID);
  clear_text__31(&SCENE->DEFENDER_PID);
  clear_text__31(&SCENE->SUPPORT_PID);
  clear_text__31(&SCENE->ATTACKER_MODEL);
  clear_text__31(&SCENE->DEFENDER_MODEL);
  clear_text__31(&SCENE->SUPPORT_MODEL);
  clear_text__31(&SCENE->CAMERAS[CAMERA_EDIT]);
  clear_text__31(&SCENE->CAMERAS[CAMERA_RUN]);
  clear_text__31(&SCENE->CAMERAS[CAMERA_ATTACK]);
  clear_text__31(&SCENE->CAMERAS[CAMERA_DEATH]);
  clear_text__31(&SCENE->CAMERAS[CAMERA_CRITICAL]);
  clear_text__31(&SCENE->CAMERAS[CAMERA_FATAL_CRITICAL]);
  clear_text__31(&SCENE->CAMERAS[CAMERA_MAGIC]);
  clear_text__31(&SCENE->CAMERAS[CAMERA_MAGIC_HIT]);
  clear_text__31(&SCENE->CAMERAS[CAMERA_CRITICAL_MAGIC]);
  clear_text__31(&SCENE->CAMERAS[CAMERA_CRITICAL_MAGIC_HIT]);
  clear_text__31(&SCENE->CAMERAS[CAMERA_MASTERY_MAGIC]);
  clear_text__31(&SCENE->CAMERAS[CAMERA_MASTERY_MAGIC_HIT]);
  clear_text__31(&SCENE->CAMERAS[CAMERA_THROW_SPEAR]);
  clear_text__31(&SCENE->CAMERAS[CAMERA_THROW_AXE]);
  clear_text__31(&SCENE->CAMERAS[CAMERA_THROW_HIT]);
  clear_text__31(&SCENE->CAMERA_LIST);
  SCENE->SKILL_EFFECTS.CAP = 0;
  SCENE->SKILL_EFFECTS.SIZE = 0;
  SCENE->SKILL_EFFECTS.DATA = 0;
  SCENE->TERRAIN_NAMES.CAP = 0;
  SCENE->TERRAIN_NAMES.SIZE = 0;
  SCENE->TERRAIN_NAMES.DATA = 0;
  SCENE->SKY_NAMES.CAP = 0;
  SCENE->SKY_NAMES.SIZE = 0;
  SCENE->SKY_NAMES.DATA = 0;
#ifdef __MWERKS__
  (*(void (*)(StrTree800D6218 *p, const Cmp_800CB1F4 &c, const Alloc &a))&StrTreeInit)(&SCENE->MODEL_NAMES, Cmp_800CB1F4(), Alloc());
#else
  StrTreeInit(&SCENE->MODEL_NAMES);
#endif
  SCENE->GAUGE_EFFECTS.CAP = 0;
  SCENE->GAUGE_EFFECTS.SIZE = 0;
  SCENE->GAUGE_EFFECTS.DATA = 0;
  SCENE->ACTIONS.cap = 0;
  SCENE->ACTIONS.count = 0;
  SCENE->ACTIONS.data = 0;
  InterpInit(&SCENE->CAMERA_TARGET);
  InterpInit(&SCENE->CAMERA_DISTANCE);
}

#ifndef __MWERKS__
// the model of a unit in the job list, as BattleSceneFindModel finds it
static Str battle_model_name(BattleScene800CB1F4 *SCENE, unsigned SIDE) {
  if (PREVIEW_IS_OPEN != 0) {
    return Str(lbl_80375B24->SIDES[SIDE].MODEL);
  }
  const Unit802BB9C4Class *CLASS = lbl_8033AEAC.sides[SIDE].unit.CLASS;
  if (CLASS == NULL) {
    return Str("");
  }
  const StrRaw *const PIDS[] = {&SCENE->ATTACKER_PID, &SCENE->DEFENDER_PID, &SCENE->SUPPORT_PID};
  const StrRaw *const PERSON_MODELS[] = {&SCENE->ATTACKER_MODEL, &SCENE->DEFENDER_MODEL, &SCENE->SUPPORT_MODEL};
  StrTree800D6218 *TREE = &SCENE->MODEL_NAMES;
  const StrRaw *NAME = &StrTreeGetEntry(TREE, PERSON_MODELS[SIDE])->VALUE;
  if (NAME->size != 0) {
    return Str(NAME->data);
  }

  StrRaw KEY;
  StrRaw CLASS_NAME;
  port_str_init(&CLASS_NAME, reinterpret_cast<const char *>(CLASS->ID));
  StrConcatChars(&KEY, &CLASS_NAME, POOL(PLUS));
  StrAppend(&KEY, PIDS[SIDE], 0, (u32)-1);
  NAME = &StrTreeGetEntry(TREE, &KEY)->VALUE;
  port_str_destroy(&KEY, -1);
  if (NAME->size == 0) {
    NAME = &StrTreeGetEntry(TREE, &CLASS_NAME)->VALUE;
    if (NAME->size == 0) {
      ConsoleSetHidden(0);
    }
  }
  port_str_destroy(&CLASS_NAME, -1);
  return Str(NAME->data != NULL ? NAME->data : "");
}
#endif

static inline s32 compare_text__11(const SStr__11 *STRING, const char *TEXT) {
  u32 LENGTH = strlen(TEXT);
#ifdef __MWERKS__
  return StrCompare(STRING, 0, STRING->a, TEXT, LENGTH);
#else
  return StrCompare(STRING, 0, STRING->size, TEXT, LENGTH);
#endif
}

static inline void copy_text__11(SStr__11 *TARGET, const Str &SOURCE) {
  cb_assign_string(TARGET, (void *)&SOURCE, 0, -1);
}

// loads the packed layout files
static inline void load_archive(BattleScene800CB1F4 *SCENE, const char *NAME) {
  Str PATH(POOL(EMPTY));
  StrAppendChars(&PATH, (sptr)NAME, strlen(NAME));
  SCENE->ARCHIVE = CacheLoadWithFlags(StrChars(&PATH), 8);
}

#pragma opt_common_subs off
#pragma force_active on
// builds the battle scene: layouts, tuning values, lists, terrain and sky, then weapons, models, gauges and plates of both sides
extern "C" BattleScene800CB1F4 *BattleSceneInit(BattleScene800CB1F4 *SCENE) {

  void *OBJECT;
  void *ATTACKER_WEAPON, *DEFENDER_WEAPON, *SUPPORT_WEAPON;
  void *ATTACKER_ARROW, *DEFENDER_ARROW, *SUPPORT_ARROW;
  void *ATTACKER_NAME, *ATTACKER_WEAPON_NAME, *DEFENDER_NAME, *DEFENDER_WEAPON_NAME;
  f32 ATTACKER_REACH;
  s64 BEGIN;

  init_members(SCENE);
  {
#ifdef __MWERKS__
    SStr__11 SUPPORT_MODEL;
#else
    SStr__11 SUPPORT_MODEL = {};
#endif
    {
    Str FOLDER(POOL(ZDBX));
    BattleEffectsInit();
    BEGIN = OSGetTime();
    load_archive(SCENE, POOL(ZDBX_CMP));
    if (!PREVIEW_IS_OPEN) {
#ifdef __MWERKS__
      SCENE->MAP_ENTITIES = (*(s32 (*)(void))&MapGetCurrent)();
      MapInitRecord(1);
      (*(void (*)(void))&MapSetCurrent)();
#else
      SCENE->MAP_ENTITIES = (sptr)MapGetCurrent();
      MapSetCurrent((sptr)MapInitRecord(1));
#endif
    }
#ifdef __MWERKS__
    SCENE->LAYOUT = (Layout800E8D50 *)((OBJECT = (*(void *(*)(u32))&__nw__FUl)(0x48)) ? (void)(OBJECT = LayoutConstruct(OBJECT, 0, (*(Str (*)(const Str &a, const char *b))&StrConcatChars)(FOLDER, POOL(BATTLE_DBX)))) : (void)0, OBJECT);
    LayoutAddFile((Db *)SCENE->LAYOUT, (*(Str (*)(const Str &a, const char *b))&StrConcatChars)(FOLDER, POOL(CAMERA_DBX)));
    LayoutAddFile((Db *)SCENE->LAYOUT, (*(Str (*)(const Str &a, const char *b))&StrConcatChars)(FOLDER, POOL(LENS_FLARE_DBX)));
    LayoutHideLayer((Layout800E8D50 *)SCENE->LAYOUT, Str(POOL(EXP)));
    SCENE->SYSTEM_LAYOUT = (Layout800E8D50 *)((OBJECT = (*(void *(*)(u32))&__nw__FUl)(0x48)) ? (void)(OBJECT = LayoutConstruct(OBJECT, 0, (*(Str (*)(const Str &a, const char *b))&StrConcatChars)(FOLDER, POOL(SYSTEM_DBX)))) : (void)0, OBJECT);
#else
    const StrRaw DIR_PATH = {FOLDER.a, FOLDER.b, FOLDER.p};
    StrRaw LAYOUT_PATH;
    StrConcatChars(&LAYOUT_PATH, &DIR_PATH, POOL(BATTLE_DBX));
    SCENE->LAYOUT = new Layout800E8D50(0, LAYOUT_PATH);
    port_str_destroy(&LAYOUT_PATH, -1);
    StrConcatChars(&LAYOUT_PATH, &DIR_PATH, POOL(CAMERA_DBX));
    SCENE->LAYOUT->v12(&LAYOUT_PATH);
    SCENE->LAYOUT->v0();
    port_str_destroy(&LAYOUT_PATH, -1);
    StrConcatChars(&LAYOUT_PATH, &DIR_PATH, POOL(LENS_FLARE_DBX));
    SCENE->LAYOUT->v12(&LAYOUT_PATH);
    SCENE->LAYOUT->v0();
    port_str_destroy(&LAYOUT_PATH, -1);
    Widget800DFFEC *BATTLE_LAYER = SCENE->LAYOUT->v2("Layer", POOL(EXP));
    if (BATTLE_LAYER != NULL) BATTLE_LAYER->SHOW = 0;
    StrConcatChars(&LAYOUT_PATH, &DIR_PATH, POOL(SYSTEM_DBX));
    SCENE->SYSTEM_LAYOUT = new Layout800E8D50(0, LAYOUT_PATH);
    port_str_destroy(&LAYOUT_PATH, -1);
#endif
#ifdef __MWERKS__
    CAMERA_EDITOR_WINDOW = (Mgr801CC758 *)((OBJECT = (*(void *(*)(u32))&__nw__FUl)(sizeof(Mgr801CC758))) ? (void)(OBJECT = CameraEditorCreate(OBJECT, SCENE->SYSTEM_LAYOUT, 400, 150)) : (void)0, OBJECT);
    ToolWinHide(&CAMERA_EDITOR_WINDOW->PREFIX);
    ToolWinFocus(&CAMERA_EDITOR_WINDOW->PREFIX);
#else
    CAMERA_EDITOR_WINDOW = static_cast<Mgr801CC758 *>(__nw__FUl(sizeof(Mgr801CC758)));
    if (CAMERA_EDITOR_WINDOW != NULL) {
      CameraEditorCreate(CAMERA_EDITOR_WINDOW, SCENE->SYSTEM_LAYOUT, 400, 150);
      port_camera_menu_visible(CAMERA_EDITOR_WINDOW, 0);
      if (CAMERA_EDITOR_WINDOW->WINDOW != NULL) {
        CAMERA_EDITOR_WINDOW->WINDOW->FOCUSED = 1;
      }
    }
#endif
    if (!PREVIEW_IS_OPEN) {
#ifdef __MWERKS__
      lbl_80376528 = (Cfg80376528 *)((OBJECT = (*(void *(*)(u32))&__nw__FUl)(0x1C8)) ? (void)(OBJECT = BattleParamInit((Cfg80376528 *)OBJECT)) : (void)0, OBJECT);
#else
      Cfg80376528 *CONFIG = static_cast<Cfg80376528 *>(__nw__FUl(sizeof(Cfg80376528)));
      lbl_80376528 = CONFIG != NULL ? BattleParamInit(CONFIG) : NULL;
#endif
    }
    SCENE->timer = 0;
    SCENE->state = 0;
    SCENE->x1C = 0;
    set_text__11(&SCENE->CAMERAS[CAMERA_EDIT], POOL(EMPTY));
    SCENE->x180 = 0;
    SCENE->FOLLOW_STEP = 0;
    SCENE->RESTART = 0;
    SCENE->FINISHED = 0;
    SCENE->ATTACKER_IMMORTAL = SCENE->DEFENDER_IMMORTAL = SCENE->LOSER_IMMORTAL = 0;
    SCENE->STRIKER = 0;
    SCENE->TARGET = 0;
    SCENE->x22C = 0;
    SCENE->FOLLOWS = 0;
    SCENE->FOLLOWED = 0;
    SCENE->EXP_GAINED = 0;
    SCENE->STRIKER_SKILLS[0] = SCENE->STRIKER_SKILLS[1] = SCENE->STRIKER_SKILLS[2] = SCENE->STRIKER_SKILLS[3] = 0;
    SCENE->TARGET_SKILLS[0] = SCENE->TARGET_SKILLS[1] = SCENE->TARGET_SKILLS[2] = SCENE->TARGET_SKILLS[3] = 0;
    SCENE->STRIKER_SKILL_COUNT = SCENE->TARGET_SKILL_COUNT = 0;
    SCENE->x188 = (50.0f);
    SCENE->CAMERA_HEIGHT = (9.0f);
    SCENE->CAMERA_PITCH = (-2.0f);
    SCENE->CAMERA_TEXT = 0;
    SCENE->CAMERA_EDITOR = 0;
    SCENE->CAMERA_ANIMATED = 1;
    set_text__11(&SCENE->CAMERA_LIST, POOL(EMPTY));
    SCENE->ATTACKER_ARCHIVE = SCENE->DEFENDER_ARCHIVE = SCENE->SUPPORT_ARCHIVE = 0;
    SCENE->ATTACKER_CAMERAS = SCENE->DEFENDER_CAMERAS = SCENE->SUPPORT_CAMERAS = 0;
    SCENE->MAGIC_CAMERAS = 0;
    SCENE->ATTACKER_ON_RIGHT = 0;
    SCENE->SIDE = 0;
    SCENE->FROM_RIGHT = 0;
    SCENE->PLATES_HIDDEN = 0;
    SCENE->FROZEN = 0;
    SCENE->STATE_TIME = 0x4B0;
    SCENE->PLATE_WAIT = 0;
    SCENE->PLATE_OFFSET = SCENE->PLATE_SPEED = SCENE->PLATE_BRAKE = (0.0f);
    {
#ifdef __MWERKS__
      SStr__11 PATH;
      copy_text__11(&PATH, (*(Str (*)(const Str &a, const char *b))&StrConcatChars)(FOLDER, POOL(BG_LIST_DBX)));
      BattleSceneReadTerrainAndSkyList(SCENE, StrChars(&PATH));
      copy_text__11(&PATH, (*(Str (*)(const Str &a, const char *b))&StrConcatChars)(FOLDER, POOL(SKILL_DBX)));
      (*(void (*)(BattleScene800CB1F4 *SCENE, const char *s))&BattleSceneReadSkillList)(SCENE, StrChars(&PATH));
      copy_text__11(&PATH, (*(Str (*)(const Str &a, const char *b))&StrConcatChars)(FOLDER, POOL(JOB_LIST_DBX)));
      BattleSceneReadJobList(SCENE, StrChars(&PATH));
#else
      const StrRaw DIRECTORY = {FOLDER.a, FOLDER.b, FOLDER.p};
      StrRaw PATH;
      StrConcatChars(&PATH, &DIRECTORY, POOL(BG_LIST_DBX));
      BattleSceneReadTerrainAndSkyList(SCENE, PATH.data);
      port_str_destroy(&PATH, -1);
      StrConcatChars(&PATH, &DIRECTORY, POOL(SKILL_DBX));
      BattleSceneReadSkillList(SCENE, PATH.data);
      port_str_destroy(&PATH, -1);
      StrConcatChars(&PATH, &DIRECTORY, POOL(JOB_LIST_DBX));
      BattleSceneReadJobList(SCENE, PATH.data);
#endif
      (*(void (*)(BattleScene800CB1F4 *SCENE, const Str &a, const Str &b))&BattleSceneLoadCamera)(SCENE, Str(POOL(STANDBY)), Str(POOL(EMPTY)));
      (*(void (*)(BattleScene800CB1F4 *SCENE, const Str &a, const Str &b))&BattleSceneLoadCamera)(SCENE, Str(POOL(STANDBY2)), Str(POOL(EMPTY)));
      (*(void (*)(BattleScene800CB1F4 *SCENE, const Str &a, const Str &b))&BattleSceneLoadCamera)(SCENE, Str(POOL(RUN_L)), Str(POOL(EMPTY)));
      (*(void (*)(BattleScene800CB1F4 *SCENE, const Str &a, const Str &b))&BattleSceneLoadCamera)(SCENE, Str(POOL(ATTACK_L)), Str(POOL(EMPTY)));
      (*(void (*)(BattleScene800CB1F4 *SCENE, const Str &a, const Str &b))&BattleSceneLoadCamera)(SCENE, Str(POOL(CRITICAL_L)), Str(POOL(EMPTY)));
      (*(void (*)(BattleScene800CB1F4 *SCENE, const Str &a, const Str &b))&BattleSceneLoadCamera)(SCENE, Str(POOL(CRITICAL2_L)), Str(POOL(EMPTY)));
      (*(void (*)(BattleScene800CB1F4 *SCENE, const Str &a, const Str &b))&BattleSceneLoadCamera)(SCENE, Str(POOL(DEATH_L)), Str(POOL(EMPTY)));
      (*(void (*)(BattleScene800CB1F4 *SCENE, const Str &a, const Str &b))&BattleSceneLoadCamera)(SCENE, Str(POOL(MAGIC_ATTACK_L)), Str(POOL(EMPTY)));
      (*(void (*)(BattleScene800CB1F4 *SCENE, const Str &a, const Str &b))&BattleSceneLoadCamera)(SCENE, Str(POOL(MAGIC_IMPACT_L)), Str(POOL(EMPTY)));
      (*(void (*)(BattleScene800CB1F4 *SCENE, const Str &a, const Str &b))&BattleSceneLoadCamera)(SCENE, Str(POOL(HAND_SPEAR_L)), Str(POOL(EMPTY)));
      (*(void (*)(BattleScene800CB1F4 *SCENE, const Str &a, const Str &b))&BattleSceneLoadCamera)(SCENE, Str(POOL(HAND_AXE_L)), Str(POOL(EMPTY)));
      (*(void (*)(BattleScene800CB1F4 *SCENE, const Str &a, const Str &b))&BattleSceneLoadCamera)(SCENE, Str(POOL(BOW_IMPACT_L)), Str(POOL(EMPTY)));
      (*(void (*)(BattleScene800CB1F4 *SCENE, const Str &a, const Str &b))&BattleSceneLoadCamera)(SCENE, Str(POOL(LEVEL_UP)), Str(POOL(EMPTY)));
      (*(void (*)(BattleScene800CB1F4 *SCENE, const Str &a, const Str &b))&BattleSceneLoadCamera)(SCENE, Str(POOL(CLASS_CHANGE)), Str(POOL(EMPTY)));
      CameraEditorShowFirst(((void *)((u8 *)CAMERA_EDITOR_WINDOW)));
      set_text__11(&SCENE->CAMERAS[CAMERA_RUN], POOL(EMPTY));
      set_text__11(&SCENE->CAMERAS[CAMERA_ATTACK], POOL(ATTACK_L));
      set_text__11(&SCENE->CAMERAS[CAMERA_CRITICAL], POOL(CRITICAL_L));
      set_text__11(&SCENE->CAMERAS[CAMERA_FATAL_CRITICAL], POOL(CRITICAL2_L));
      set_text__11(&SCENE->CAMERAS[CAMERA_DEATH], POOL(DEATH_L));
      set_text__11(&SCENE->CAMERAS[CAMERA_MAGIC], POOL(MAGIC_ATTACK_L));
      set_text__11(&SCENE->CAMERAS[CAMERA_MAGIC_HIT], POOL(MAGIC_IMPACT_L));
      set_text__11(&SCENE->CAMERAS[CAMERA_THROW_SPEAR], POOL(HAND_SPEAR_L));
      set_text__11(&SCENE->CAMERAS[CAMERA_THROW_AXE], POOL(HAND_AXE_L));
      set_text__11(&SCENE->CAMERAS[CAMERA_THROW_HIT], POOL(BOW_IMPACT_L));
      (*(void (*)(BattleScene800CB1F4 *SCENE))&BattleSceneReadPersons)(SCENE);
      (*(void (*)(BattleScene800CB1F4 *SCENE))&BattleSceneReadSides)(SCENE);
      if (PREVIEW_IS_OPEN) {
        LayoutSetShakes(SCENE->LAYOUT, lbl_80375B24->CAMERA_QUAKES);
      }
      if (PREVIEW_IS_OPEN) {
        SCENE->SIDE_CAMERA = lbl_80375B24->SIDE_CAMERA;
      } else {
        SCENE->SIDE_CAMERA = (lbl_8033AEAC.flags >> 30) & 1;
      }
      if (PREVIEW_IS_OPEN) {
        SCENE->DISTANCE = lbl_80375B24->DISTANCE;
      } else {
        SCENE->DISTANCE = lbl_8033AEAC.dist;
      }
      DebugPrint(POOL(LOG_TIME_BASICS), MS(BEGIN));
      BEGIN = OSGetTime();
      (*(void (*)(BattleScene800CB1F4 *SCENE, const Str &s))&BattleSceneLoadTerrain)(SCENE, Str(PREVIEW_IS_OPEN ? StrChars(&SCENE->TERRAIN_NAMES.DATA[lbl_80375B24->TERRAIN]) : lbl_8033AEAC.name));
      if (PREVIEW_IS_OPEN) {
        SCENE->LIT = lbl_80375B24->LIT;
        BattleSceneLoadSky(SCENE, lbl_80375B24->SKY);
      } else {
        SCENE->LIT = 1;
        BattleSceneLoadSky(SCENE, 1);
      }
      DebugPrint(POOL(LOG_TIME_TERRAIN), MS(BEGIN));
      BEGIN = OSGetTime();
      BattleSubOpen();
      DebugPrint(POOL(LOG_TIME_HELPERS), MS(BEGIN));
      BEGIN = OSGetTime();

      // weapons, and an arrow for each bow
      ATTACKER_WEAPON = BattleSceneLoadWeapon(SCENE, (char *)(*(const char *(*)(BattleScene800CB1F4 *SCENE))&BattleSceneGetAttackerWeaponModel)(SCENE), POOL(WEAPON0), (uptr)(PREVIEW_IS_OPEN ? 0 : &lbl_8033AEAC.sides[0].HELD));
      DEFENDER_WEAPON = BattleSceneLoadWeapon(SCENE, (char *)(*(const char *(*)(BattleScene800CB1F4 *SCENE))&BattleSceneGetDefenderWeaponModel)(SCENE), POOL(WEAPON1), (uptr)(PREVIEW_IS_OPEN ? 0 : &lbl_8033AEAC.sides[1].HELD));
      SUPPORT_WEAPON = BattleSceneLoadWeapon(SCENE, (char *)(*(const char *(*)(BattleScene800CB1F4 *SCENE))&BattleSceneGetSupportWeaponModel)(SCENE), POOL(WEAPON2), (uptr)(PREVIEW_IS_OPEN ? 0 : &lbl_8033AEAC.sides[2].HELD));
      if (ATTACKER_WEAPON && BattleWeaponGetType(ATTACKER_WEAPON) == WEAPON_TYPE_BOW) {
        ATTACKER_ARROW = BattleSceneLoadWeapon(SCENE, POOL(ARROW), POOL(ARROW0), 0);
      } else {
        ATTACKER_ARROW = 0;
      }
      if (DEFENDER_WEAPON && BattleWeaponGetType(DEFENDER_WEAPON) == WEAPON_TYPE_BOW) {
        DEFENDER_ARROW = BattleSceneLoadWeapon(SCENE, POOL(ARROW), POOL(ARROW1), 0);
      } else {
        DEFENDER_ARROW = 0;
      }
      if (SUPPORT_WEAPON && BattleWeaponGetType(SUPPORT_WEAPON) == WEAPON_TYPE_BOW) {
        SUPPORT_ARROW = BattleSceneLoadWeapon(SCENE, POOL(ARROW), POOL(ARROW2), 0);
      } else {
        SUPPORT_ARROW = 0;
      }
      DebugPrint(POOL(LOG_TIME_WEAPONS), MS(BEGIN));
      BEGIN = OSGetTime();
#ifdef __MWERKS__
      SCENE->ATTACKER_ARCHIVE = (void *)(*(s32 (*)(BattleScene800CB1F4 *SCENE, const Str &s, void *w))&BattleSceneLoadMotions)(SCENE, (*(Str (*)(BattleScene800CB1F4 *SCENE))&BattleSceneGetAttackerModel)(SCENE), ATTACKER_WEAPON);
#else
      SCENE->ATTACKER_ARCHIVE = BattleSceneLoadMotions(SCENE, battle_model_name(SCENE, 0), static_cast<Weapon8019B8E4 *>(ATTACKER_WEAPON));
#endif
#ifdef __MWERKS__
      SCENE->DEFENDER_ARCHIVE = (void *)(*(s32 (*)(BattleScene800CB1F4 *SCENE, const Str &s, void *w))&BattleSceneLoadMotions)(SCENE, (*(Str (*)(BattleScene800CB1F4 *SCENE))&BattleSceneGetDefenderModel)(SCENE), DEFENDER_WEAPON);
#else
      SCENE->DEFENDER_ARCHIVE = BattleSceneLoadMotions(SCENE, battle_model_name(SCENE, 1), static_cast<Weapon8019B8E4 *>(DEFENDER_WEAPON));
#endif
#ifdef __MWERKS__
      SCENE->ATTACKER_CAMERAS = (void *)(*(s32 (*)(BattleScene800CB1F4 *SCENE, const Str &s))&BattleSceneLoadCameraPack)(SCENE, (*(Str (*)(BattleScene800CB1F4 *SCENE))&BattleSceneGetAttackerModel)(SCENE));
#else
      SCENE->ATTACKER_CAMERAS = BattleSceneLoadCameraPack(SCENE, battle_model_name(SCENE, 0));
#endif
#ifdef __MWERKS__
      SCENE->DEFENDER_CAMERAS = (void *)(*(s32 (*)(BattleScene800CB1F4 *SCENE, const Str &s))&BattleSceneLoadCameraPack)(SCENE, (*(Str (*)(BattleScene800CB1F4 *SCENE))&BattleSceneGetDefenderModel)(SCENE));
#else
      SCENE->DEFENDER_CAMERAS = BattleSceneLoadCameraPack(SCENE, battle_model_name(SCENE, 1));
#endif
      DebugPrint(POOL(LOG_TIME_PACKS), MS(BEGIN));
      BEGIN = OSGetTime();
#ifdef __MWERKS__
      SCENE->ATTACKER = (Actor8011848C *)(*(void *(*)(BattleScene800CB1F4 *SCENE, const char *n, const Str &s, void *w, void *a, s32 x, s32 y))&BattleSceneMakeActor)(SCENE, POOL(CHARA_ATTACKER), (*(Str (*)(BattleScene800CB1F4 *SCENE))&BattleSceneGetAttackerModel)(SCENE), ATTACKER_WEAPON, ATTACKER_ARROW, 0, 0);
#else
      SCENE->ATTACKER = static_cast<Actor8011848C *>((*(void *(*)(BattleScene800CB1F4 *SCENE, const char *n, const Str &s, void *w, void *a, s32 x, s32 y))&BattleSceneMakeActor)(SCENE, POOL(CHARA_ATTACKER), battle_model_name(SCENE, 0), ATTACKER_WEAPON, ATTACKER_ARROW, 0, 0));
#endif
      BattleActorSetColors(SCENE->ATTACKER, SCENE->ATTACKER_FACTION, &SCENE->ATTACKER_PID, &SCENE->ATTACKER_MODEL);
      BattleActorSetTerrain(SCENE->ATTACKER, SCENE->TERRAIN);
#ifdef __MWERKS__
      SCENE->DEFENDER = (Actor8011848C *)(*(void *(*)(BattleScene800CB1F4 *SCENE, const char *n, const Str &s, void *w, void *a, s32 x, s32 y))&BattleSceneMakeActor)(SCENE, POOL(CHARA_DEFENDER), (*(Str (*)(BattleScene800CB1F4 *SCENE))&BattleSceneGetDefenderModel)(SCENE), DEFENDER_WEAPON, DEFENDER_ARROW, 1, 1);
#else
      SCENE->DEFENDER = static_cast<Actor8011848C *>((*(void *(*)(BattleScene800CB1F4 *SCENE, const char *n, const Str &s, void *w, void *a, s32 x, s32 y))&BattleSceneMakeActor)(SCENE, POOL(CHARA_DEFENDER), battle_model_name(SCENE, 1), DEFENDER_WEAPON, DEFENDER_ARROW, 1, 1));
#endif
      BattleActorSetColors(SCENE->DEFENDER, SCENE->DEFENDER_FACTION, &SCENE->DEFENDER_PID, &SCENE->DEFENDER_MODEL);
      BattleActorSetTerrain(SCENE->DEFENDER, SCENE->TERRAIN);
#ifdef __MWERKS__
      copy_text__11(&SUPPORT_MODEL, (*(Str (*)(BattleScene800CB1F4 *SCENE))&BattleSceneGetSupportModel)(SCENE));
#else
      copy_text__11(&SUPPORT_MODEL, battle_model_name(SCENE, 2));
#endif
      if (compare_text__11(&SUPPORT_MODEL, POOL(EMPTY)) != 0) {
#ifdef __MWERKS__
        SCENE->SUPPORT_ARCHIVE = (void *)(*(s32 (*)(BattleScene800CB1F4 *SCENE, const Str &s, void *w))&BattleSceneLoadMotions)(SCENE, *(Str *)&SUPPORT_MODEL, SUPPORT_WEAPON);
#else
        SCENE->SUPPORT_ARCHIVE = BattleSceneLoadMotions(SCENE, *(Str *)&SUPPORT_MODEL, static_cast<Weapon8019B8E4 *>(SUPPORT_WEAPON));
#endif
#ifdef __MWERKS__
        SCENE->SUPPORT_CAMERAS = (void *)(*(s32 (*)(BattleScene800CB1F4 *SCENE, const Str &s))&BattleSceneLoadCameraPack)(SCENE, *(Str *)&SUPPORT_MODEL);
#else
        SCENE->SUPPORT_CAMERAS = BattleSceneLoadCameraPack(SCENE, *(Str *)&SUPPORT_MODEL);
#endif
        SCENE->SUPPORT = static_cast<Actor8011848C *>((*(void *(*)(BattleScene800CB1F4 *SCENE, const char *n, const Str &s, void *w, void *a, s32 x, s32 y))&BattleSceneMakeActor)(SCENE, POOL(CHARA_SUPPORT), *(Str *)&SUPPORT_MODEL, SUPPORT_WEAPON, SUPPORT_ARROW, 2, 0));
        BattleActorSetColors(SCENE->SUPPORT, SCENE->ATTACKER_FACTION, &SCENE->SUPPORT_PID, &SCENE->SUPPORT_MODEL);
        BattleActorSetTerrain(SCENE->SUPPORT, SCENE->TERRAIN);
        BattleActorSetPartner(SCENE->SUPPORT, POOL(CHARA_DEFENDER));
      } else {
        SCENE->SUPPORT = 0;
      }
#ifdef __MWERKS__
      BattleSceneLoadCameras((Obj_800CC35C *)SCENE, (*(Str (*)(BattleScene800CB1F4 *SCENE))&BattleSceneGetAttackerModel)(SCENE), ATTACKER_WEAPON);
#else
      BattleSceneLoadCameras((Obj_800CC35C *)SCENE, battle_model_name(SCENE, 0), ATTACKER_WEAPON);
#endif
#ifdef __MWERKS__
      BattleSceneLoadCameras((Obj_800CC35C *)SCENE, (*(Str (*)(BattleScene800CB1F4 *SCENE))&BattleSceneGetDefenderModel)(SCENE), DEFENDER_WEAPON);
#else
      BattleSceneLoadCameras((Obj_800CC35C *)SCENE, battle_model_name(SCENE, 1), DEFENDER_WEAPON);
#endif
      if (SCENE->SUPPORT) {
#ifdef __MWERKS__
        BattleSceneLoadCameras((Obj_800CC35C *)SCENE, (*(Str (*)(BattleScene800CB1F4 *SCENE))&BattleSceneGetSupportModel)(SCENE), SUPPORT_WEAPON);
#else
        BattleSceneLoadCameras((Obj_800CC35C *)SCENE, battle_model_name(SCENE, 2), SUPPORT_WEAPON);
#endif
      }
      DebugPrint(POOL(LOG_TIME_MODELS), MS(BEGIN));
      BattleActorSetPartner(SCENE->ATTACKER, POOL(CHARA_DEFENDER));
      BattleActorSetPartner(SCENE->DEFENDER, POOL(CHARA_ATTACKER));

      // the places on the screen
      if (SCENE->ATTACKER_ON_RIGHT == 0) {
        SCENE->LEFT_ACTOR = SCENE->ATTACKER;
        SCENE->RIGHT_ACTOR = SCENE->DEFENDER;
        SCENE->THIRD_ACTOR = SCENE->SUPPORT;
      } else {
        SCENE->LEFT_ACTOR = SCENE->DEFENDER;
        SCENE->RIGHT_ACTOR = SCENE->ATTACKER;
        SCENE->THIRD_ACTOR = SCENE->SUPPORT;
      }

      // both keep the distance of the one that needs more room
      ATTACKER_REACH = BattleActorGetReach(SCENE->ATTACKER);
      {
        f32 DEFENDER_REACH = BattleActorGetReach(SCENE->DEFENDER);
        if (ATTACKER_REACH > DEFENDER_REACH) {
          BattleActorSetReach(SCENE->DEFENDER, ATTACKER_REACH);
        } else if (ATTACKER_REACH < DEFENDER_REACH) {
          BattleActorSetReach(SCENE->ATTACKER, DEFENDER_REACH);
        }
      }
      if (SCENE->ATTACKER_ON_RIGHT == 0) {
        SCENE->ATTACKER_GAUGE = SCENE->LAYOUT->v2(POOL(GAUGE), POOL(GAUGE_L));
        SCENE->DEFENDER_GAUGE = SCENE->LAYOUT->v2(POOL(GAUGE), POOL(GAUGE_R));
      } else {
        SCENE->ATTACKER_GAUGE = SCENE->LAYOUT->v2(POOL(GAUGE), POOL(GAUGE_R));
        SCENE->DEFENDER_GAUGE = SCENE->LAYOUT->v2(POOL(GAUGE), POOL(GAUGE_L));
      }
      SCENE->TARGET_GAUGE = SCENE->STRIKER_GAUGE = 0;
      SCENE->EXP_GAUGE = SCENE->LAYOUT->v2(POOL(GAUGE), POOL(GAUGE_EXP));
      if (SCENE->ATTACKER_ON_RIGHT == 0) {
        ATTACKER_NAME = SCENE->LAYOUT->v2(POOL(CAPTION), POOL(UNIT_CAPTION_L));
        ATTACKER_WEAPON_NAME = SCENE->LAYOUT->v2(POOL(CAPTION), POOL(WEAPON_CAPTION_L));
        DEFENDER_NAME = SCENE->LAYOUT->v2(POOL(CAPTION), POOL(UNIT_CAPTION_R));
        DEFENDER_WEAPON_NAME = SCENE->LAYOUT->v2(POOL(CAPTION), POOL(WEAPON_CAPTION_R));
      } else {
        ATTACKER_NAME = SCENE->LAYOUT->v2(POOL(CAPTION), POOL(UNIT_CAPTION_R));
        ATTACKER_WEAPON_NAME = SCENE->LAYOUT->v2(POOL(CAPTION), POOL(WEAPON_CAPTION_R));
        DEFENDER_NAME = SCENE->LAYOUT->v2(POOL(CAPTION), POOL(UNIT_CAPTION_L));
        DEFENDER_WEAPON_NAME = SCENE->LAYOUT->v2(POOL(CAPTION), POOL(WEAPON_CAPTION_L));
      }
#ifdef __MWERKS__
      CaptionSetText(ATTACKER_NAME, Str(PREVIEW_IS_OPEN ? POOL(UNIT_NAME) : PersonGetName(lbl_8033AEAC.sides[0].unit.KEY)));
      CaptionSetText(ATTACKER_WEAPON_NAME, (*(Str (*)(BattleScene800CB1F4 *SCENE))&BattleSceneGetAttackerItemText)(SCENE));
      CaptionSetText(DEFENDER_NAME, Str(PREVIEW_IS_OPEN ? POOL(UNIT_NAME) : PersonGetName(lbl_8033AEAC.sides[1].unit.KEY)));
      CaptionSetText(DEFENDER_WEAPON_NAME, (*(Str (*)(BattleScene800CB1F4 *SCENE))&BattleSceneGetDefenderItemText)(SCENE));
#else
      StrRaw CAPTION;
      port_str_init(&CAPTION, PREVIEW_IS_OPEN ? POOL(UNIT_NAME) : PersonGetName(lbl_8033AEAC.sides[0].unit.KEY));
      CaptionSetText(ATTACKER_NAME, &CAPTION);
      port_str_destroy(&CAPTION, -1);
      BattleSceneGetAttackerItemText(&CAPTION);
      CaptionSetText(ATTACKER_WEAPON_NAME, &CAPTION);
      port_str_destroy(&CAPTION, -1);
      port_str_init(&CAPTION, PREVIEW_IS_OPEN ? POOL(UNIT_NAME) : PersonGetName(lbl_8033AEAC.sides[1].unit.KEY));
      CaptionSetText(DEFENDER_NAME, &CAPTION);
      port_str_destroy(&CAPTION, -1);
      BattleSceneGetDefenderItemText(&CAPTION);
      CaptionSetText(DEFENDER_WEAPON_NAME, &CAPTION);
      port_str_destroy(&CAPTION, -1);
#endif

      // the strikes, from the battle or from the debug editor
      if (PREVIEW_IS_OPEN) {
        SCENE->LOG = &lbl_80375B24->LOG;
      } else {
        SCENE->LOG = &lbl_8033AEAC.log;
      }
      BattleLogPrint(&SCENE->LOG->pos);
      SCENE->LOG->pos = 0;

      // the effects every fight uses, then the ones for the ground
      MuEffectPreloadWithFlags(POOL(EID_ATTACK), 8);
      MuEffectPreloadWithFlags(POOL(EID_GAUGE), 8);
      if (SCENE->TERRAIN) {
        switch (TerrainFootEffect(SCENE->TERRAIN)) {
        case 1:
          MuEffectPreload(POOL(EID_CLOUD_OF_DUST));
          MuEffectPreload(POOL(EID_CLOUD_OF_DUST2));
          MuEffectPreload(POOL(EID_CLOUD_OF_DUST3));
          MuEffectPreload(POOL(EID_CLOUD_OF_DUST4));
          MuEffectPreload(POOL(EID_CLOUD_OF_DUST5));
          break;
        case 2:
          MuEffectPreload(POOL(EID_WATER_SPLASH2));
          MuEffectPreload(POOL(EID_WATER_SPLASH3));
          MuEffectPreload(POOL(EID_WATER_SPLASH4));
          MuEffectPreload(POOL(EID_WATER_SPLASH5));
          MuEffectPreload(POOL(EID_WATER_SPLASH6));
          break;
        case 3:
          MuEffectPreload(POOL(EID_CLOUD_OF_SNOW));
          MuEffectPreload(POOL(EID_CLOUD_OF_SNOW2));
          MuEffectPreload(POOL(EID_CLOUD_OF_SNOW3));
          MuEffectPreload(POOL(EID_CLOUD_OF_SNOW4));
          MuEffectPreload(POOL(EID_CLOUD_OF_SNOW5));
          break;
        }
      }
      BattleSceneSetPlates(SCENE);
      BattleSceneReadLog(SCENE);
      (*(void (*)(Str *s, s32 f))&__dt__3StrFv)((Str *)&PATH, -1);
    }
    }
    (*(void (*)(Str *s, s32 f))&__dt__3StrFv)((Str *)&SUPPORT_MODEL, -1);
  }
  return SCENE;
}
#pragma pop

/* tu file BattleSceneDraw */
#pragma push
#pragma cplusplus on

extern "C" {
void BattleQueueScreenPasses(void);
#include "game/battle/battle_scene_pointer.h"
}

#pragma push
#pragma force_active on
extern "C" {
// draws both layouts of the scene. while a skill is shown the fighters stand still, so the main one is not updated
void BattleSceneDraw(void) {
#ifdef __MWERKS__
  BattleScene800CB1F4 *SCENE = (BattleScene800CB1F4 *)lbl_80375B28;
  if (SCENE != NULL) {
    if (SCENE->FINISHED == 0 && SCENE->LAYOUT != NULL) {
      if (SCENE->FROZEN == 0) {
        SCENE->LAYOUT->v13(1);
      }
      SCENE->LAYOUT->v14();
      SCENE->LAYOUT->v16(0, 0);
      SCENE->LAYOUT->v15();
      BattleQueueScreenPasses();
    }
    if (SCENE->SYSTEM_LAYOUT != NULL) {
      SCENE->SYSTEM_LAYOUT->v13(1);
      SCENE->SYSTEM_LAYOUT->v14();
      SCENE->SYSTEM_LAYOUT->v16(0, 0);
      SCENE->SYSTEM_LAYOUT->v15();
    }
  }
#else
  if (lbl_80375B28 == NULL) return;
  BattleScene800CB1F4 *SCENE = static_cast<BattleScene800CB1F4 *>(static_cast<void *>(lbl_80375B28));
  if (SCENE->FINISHED == 0 && SCENE->LAYOUT != NULL) {
    if (SCENE->FROZEN == 0) LayoutUpdate(SCENE->LAYOUT, 1);
    LayoutPlace(SCENE->LAYOUT);
    LayoutDraw(SCENE->LAYOUT);
    LayoutAfterDraw(SCENE->LAYOUT);
    BattleQueueScreenPasses();
  }
  if (SCENE->SYSTEM_LAYOUT != NULL) {
    LayoutUpdate(SCENE->SYSTEM_LAYOUT, 1);
    LayoutPlace(SCENE->SYSTEM_LAYOUT);
    LayoutDraw(SCENE->SYSTEM_LAYOUT);
    LayoutAfterDraw(SCENE->SYSTEM_LAYOUT);
  }
#endif
}
#pragma force_active off
}
#pragma pop
#pragma force_active off
#pragma pop

/* tu file BattleSceneMain */
#pragma push
#pragma cplusplus on

typedef struct {
  f32 x;
  f32 y;
  f32 z;
} Vec__13;

typedef struct {
  u8 a;
} AllocW;

typedef StrRaw StrW;

#ifdef __MWERKS__
struct VObj__13 {
  u8 pad[0x40];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7(f32, f32, f32);
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11(f32, f32, f32);
};

#else
typedef Actor800E68A4 VObj__13;
#endif
extern "C" {
#ifdef __MWERKS__
void *LayoutGetCamera(void *arg0);
#endif
void *LayoutFindActor(void *arg0, const StrRaw *arg1);
// the process that draws the scene
extern void *lbl_80375B30;
}

#pragma always_inline on
extern "C" {
static inline void run_scene(void *PROCESS) {
  StrW PLATE_L;
  StrW PLATE_R;
  StrW FADE_L;
  StrW FADE_R;
#ifdef __MWERKS__
  StrW SKY_NAME;
#endif
  Vec__13 POSITION;
  AllocW ALLOCATOR1;
  AllocW ALLOCATOR2;
  AllocW ALLOCATOR3;
  AllocW ALLOCATOR4;
  AllocW ALLOCATOR5;
  s64 BEGIN;
  f32 X;
  f32 Z;
  u8 *OBJECT;
  void *CAMERA;
  VObj__13 *SKY;

  if (((u8 *)lbl_80375B28) == NULL) {
    BEGIN = OSGetTime();
#ifdef __MWERKS__
    OBJECT = (u8 *)(*(void *(*)(u32 arg0))&__nw__FUl)(0x350);
#else
    OBJECT = static_cast<u8 *>(__nw__FUl(sizeof(BattleScene800CB1F4)));
    if (OBJECT != NULL) {
      *reinterpret_cast<BattleScene800CB1F4 *>(OBJECT) = {};
    }
#endif
    if (OBJECT != NULL) {
      OBJECT = (u8 *)BattleSceneInit((BattleScene800CB1F4 *)OBJECT);
    }
    (*(u8 *(*))&lbl_80375B28) = OBJECT;
#ifdef PORT_AURORA
    DebugPrint(POOL(LOG_TIME_ALL), MS(BEGIN));
#else
    DebugPrint(POOL(LOG_TIME_ALL), (OSGetTime() - BEGIN) / ((*(u32 *)0x800000F8 >> 2) / 1000));
#endif
  }
  OBJECT = ((u8 *)lbl_80375B28);
  if (OBJECT != NULL) {
    BattleScene800CB1F4 *SCENE = (BattleScene800CB1F4 *)OBJECT;
    // as many states as can follow in one tick
    while ((u8)BattleSceneRunState((SceneStateView *)OBJECT)) {
    }

    // the name plates slide out to both sides
    if (SCENE->PLATE_SPEED > (0.0f)) {
      SCENE->PLATE_SPEED += SCENE->PLATE_BRAKE;
      SCENE->PLATE_OFFSET += SCENE->PLATE_SPEED;
      (*(StrW *(*)(StrW *arg0, const char *arg1, AllocW *arg2))&__ct__3StrFPCcRC5Alloc)(&PLATE_L, POOL(NAME_PLATE_L), &ALLOCATOR1);
#ifdef __MWERKS__
      ((Layer800DC908 *)LayoutFindLayer(SCENE->LAYOUT, &PLATE_L))->SIZE[0] = -SCENE->PLATE_OFFSET;
#else
      {
        const StrRaw VIEW = {PLATE_L.size, PLATE_L.cap, PLATE_L.data};
        Layer800DC908 *LAYER = LayoutFindLayer(cb_resources(OBJECT), &VIEW);
        LAYER->SIZE[0] = -SCENE->PLATE_OFFSET;
      }
#endif
      (*(void (*)(StrW *arg0, s32 arg1))&__dt__3StrFv)(&PLATE_L, -1);
      (*(StrW *(*)(StrW *arg0, const char *arg1, AllocW *arg2))&__ct__3StrFPCcRC5Alloc)(&PLATE_R, POOL(NAME_PLATE_R), &ALLOCATOR2);
#ifdef __MWERKS__
      ((Layer800DC908 *)LayoutFindLayer(SCENE->LAYOUT, &PLATE_R))->SIZE[0] = SCENE->PLATE_OFFSET;
#else
      {
        const StrRaw VIEW = {PLATE_R.size, PLATE_R.cap, PLATE_R.data};
        Layer800DC908 *LAYER = LayoutFindLayer(cb_resources(OBJECT), &VIEW);
        LAYER->SIZE[0] = SCENE->PLATE_OFFSET;
      }
#endif
      (*(void (*)(StrW *arg0, s32 arg1))&__dt__3StrFv)(&PLATE_R, -1);
      if (SCENE->PLATE_OFFSET > (200.0f) || SCENE->PLATE_SPEED < (0.0f)) {
        SCENE->PLATE_BRAKE = (0.0f);
        SCENE->PLATE_SPEED = (0.0f);
      }
    }
    if (SCENE->PLATE_WAIT > 0) {
      if (--SCENE->PLATE_WAIT == 0) {
        SCENE->PLATE_SPEED = lbl_80376528->NAME_MOVE_SPEED;
        SCENE->PLATE_BRAKE = lbl_80376528->NAME_MOVE_BRAKE;
        (*(StrW *(*)(StrW *arg0, const char *arg1, AllocW *arg2))&__ct__3StrFPCcRC5Alloc)(&FADE_L, POOL(NAME_PLATE_L), &ALLOCATOR3);
#ifdef __MWERKS__
        LayoutFadeLayer(((BattleScene800CB1F4 *)OBJECT)->LAYOUT, &FADE_L, 1, lbl_80376528->NAME_FADE);
#else
        {
          const StrRaw VIEW = {FADE_L.size, FADE_L.cap, FADE_L.data};
          LayoutFadeLayer(cb_resources(OBJECT), &VIEW, 1, lbl_80376528->NAME_FADE);
        }
#endif
        (*(void (*)(StrW *arg0, s32 arg1))&__dt__3StrFv)(&FADE_L, -1);
        (*(StrW *(*)(StrW *arg0, const char *arg1, AllocW *arg2))&__ct__3StrFPCcRC5Alloc)(&FADE_R, POOL(NAME_PLATE_R), &ALLOCATOR4);
#ifdef __MWERKS__
        LayoutFadeLayer(((BattleScene800CB1F4 *)OBJECT)->LAYOUT, &FADE_R, 1, lbl_80376528->NAME_FADE);
#else
        {
          const StrRaw VIEW = {FADE_R.size, FADE_R.cap, FADE_R.data};
          LayoutFadeLayer(cb_resources(OBJECT), &VIEW, 1, lbl_80376528->NAME_FADE);
        }
#endif
        (*(void (*)(StrW *arg0, s32 arg1))&__dt__3StrFv)(&FADE_R, -1);
      }
    }
    BattleSceneFollowCamera((SceneFollowView *)OBJECT);
    if (PREVIEW_IS_OPEN != 0) {
      BattleSceneDebugCamera((BattleScene800CB1F4 *)OBJECT);
    }

    // the sky moves along with the camera
#ifdef __MWERKS__
    CAMERA = LayoutGetCamera(SCENE->LAYOUT);
    (*(StrW *(*)(StrW *arg0, const char *arg1, AllocW *arg2))&__ct__3StrFPCcRC5Alloc)(&SKY_NAME, POOL(SKY0), &ALLOCATOR5);
    SKY = (VObj__13 *)LayoutFindActor(SCENE->LAYOUT, &SKY_NAME);
#else
    Layout800E8D50 *LAYOUT = static_cast<BattleScene800CB1F4 *>(static_cast<void *>(OBJECT))->LAYOUT;
    CAMERA = LayoutGetCamera(LAYOUT);
    SKY = static_cast<Actor800E68A4 *>(LAYOUT->v2("Actor", POOL(SKY0)));
#endif
#ifdef __MWERKS__
    (*(void (*)(StrW *arg0, s32 arg1))&__dt__3StrFv)(&SKY_NAME, -1);
#endif
    (*(void (*)(Vec__13 *out, void *arg0))&SceneWidgetGetPosition)(&POSITION, CAMERA);
    X = POSITION.x;
    Z = POSITION.z;
    if (SKY != NULL) {
      SKY->v7(X, (0.0f), Z);
      SKY->v11(lbl_80376528->SKY_SCALE_X, lbl_80376528->SKY_SCALE_Y, lbl_80376528->SKY_SCALE_Z);
    }

    // the end, a debug battle may keep its settings for another run
    if (SCENE->FINISHED != 0) {
      if (lbl_80375B24 != NULL && lbl_80375B24->AT_END != 2) {
        __dl__FPv(lbl_80375B24);
        lbl_80375B24 = 0;
      }
      if (((u8 *)lbl_80375B28) != NULL) {
        BattleSceneDelete(((u8 *)lbl_80375B28), 1);
        (*(u8 *(*))&lbl_80375B28) = 0;
      }
      ProcWake((Proc802B0BB8 *)PROCESS);
      ProcWake((Proc802B0BB8 *)lbl_80375B30);
    }
  }
}
}
#pragma push
#pragma force_active on
extern "C" {
// the scene's process, once a tick. builds the scene the first time and removes it at the end
void BattleSceneMain(void *PROCESS) {
  run_scene(PROCESS);
}
#pragma force_active off
}
#pragma pop
#pragma force_active off
#pragma pop

/* tu file ClassChangeEntry */
#pragma push
#pragma force_active on
// starts the class change scene
PORT_C_ENTRY void ClassChangeEntry(Proc802B0BB8 *PARENT) {
  DebugPrint(POOL(LOG_CLASS_CHANGE));
  lbl_80375B28 = NULL;
  lbl_80375B34 = 1;
  if (PREVIEW_IS_OPEN != 0) {
    lbl_80375B2C = ProcStartBlocking(lbl_802979F0, PARENT);
  } else {
    lbl_80375B2C = ProcStartBlocking(lbl_8028E588, PARENT);
  }
  lbl_80375B30 = ProcStart(lbl_80297A18, PARENT);
}
#pragma pop

/* tu file BattleEntry */
#pragma push
#pragma force_active on
// starts the scene of a fight
void BattleEntry(Proc802B0BB8 *PARENT) {
  DebugPrint(POOL(LOG_BATTLE_ENTRY));
  lbl_80375B28 = NULL;
  lbl_80375B34 = 0;
  PREVIEW_IS_OPEN = 0;
  lbl_80375B2C = ProcStartBlocking(lbl_8028E588, PARENT);
  lbl_80375B30 = ProcStart(lbl_80297A18, lbl_80375B2C);
#ifdef FEPOR_RUNTIME
  if (PARENT->START != PREVIEW_SCRIPT) {
    fepor_battle_started(lbl_80375B2C, 0);
  }
#endif
}
#pragma pop
#pragma pop

/* tu file BattleSetDebugSetup */
#pragma push
#pragma force_active on
// takes the fight the debug editor has set up
void BattleSetDebugSetup(BattleCfg80375B24 *SETUP) {
    lbl_80375B24 = SETUP;
}
#pragma pop

/* tu file BattleArchiveRelease */
#pragma push
#pragma force_active on
// frees what BattleArchiveLoad loaded
void BattleArchiveRelease(void **ARCHIVE) {
  if (*ARCHIVE != NULL) {
    CacheRelease(*ARCHIVE);
  }
}
#pragma pop

/* tu file BattleArchiveLoad */
#pragma push
#pragma opt_common_subs off
#pragma force_active on
// loads zdbx.cmp, the packed layout files
#ifdef __MWERKS__
void BattleArchiveLoad(s32 *ARCHIVE) {
  StrRaw PATH;
  u8 ALLOCATOR[4];

  (*(void (*)(void *, void *, void *))&__ct__3StrFPCcRC5Alloc)(&PATH, POOL(EMPTY), ALLOCATOR);
  StrAppendChars(&PATH, (sptr)POOL(ZDBX_CMP), strlen(POOL(ZDBX_CMP)));
  *ARCHIVE = (sptr)CacheLoadWithFlags(StrChars(&PATH), 8);
  (*(void (*)(void *, s32))&__dt__3StrFv)(&PATH, -1);
}
#else
PORT_C_ENTRY void port_class_change_resource(void **ARCHIVE) {
  StrRaw PATH;
  port_str_init(&PATH, POOL(EMPTY));
  const char *NAME = POOL(ZDBX_CMP);
  StrAppendChars(&PATH, (sptr)NAME, strlen(NAME));
  *ARCHIVE = CacheLoadWithFlags(PATH.data, 8);
  port_str_destroy(&PATH, -1);
}

void BattleArchiveLoad(s32 *ARCHIVE) {
  port_class_change_resource(reinterpret_cast<void **>(ARCHIVE));
}
#endif
#pragma pop

/* tu file StrFindChars */
#pragma push
#pragma force_active on
// string::find, the place of a text from START on, -1 without it
#ifdef __MWERKS__
s32 StrFindChars(B *STRING, s8 *NEEDLE, u32 START, u32 LENGTH) {
  u32 SIZE;
  s8 *TEXT;
  u32 REMAIN;
  s8 *END;
  s8 *AT;
  s8 *HERE;
  s8 *THERE;

  SIZE = STRING->size;
  if (START > SIZE) {
    return -1;
  }
  TEXT = STRING->data;
  REMAIN = SIZE - START;
  END = NEEDLE + LENGTH;
  for (AT = TEXT + START; REMAIN >= LENGTH; AT++, REMAIN--) {
    for (HERE = AT, THERE = NEEDLE; THERE < END; THERE++, HERE++) {
      if (*THERE != *HERE) {
        goto next;
      }
    }
    return AT - TEXT;
  next:;
  }
  return -1;
}
#else
PORT_C_ENTRY s32 StrFindChars(const StrRaw *STRING, const char *NEEDLE, u32 START, u32 LENGTH) {
  if (START > STRING->size || LENGTH > STRING->size - START) {
    return -1;
  }
  if (LENGTH == 0) {
    return START;
  }
  const u32 LAST = STRING->size - LENGTH;
  for (u32 i = START; i <= LAST; i++) {
    u32 j = 0;
    while (j < LENGTH && STRING->data[i + j] == NEEDLE[j]) {
      j++;
    }
    if (j == LENGTH) {
      return i;
    }
  }
  return -1;
}
#endif
#pragma pop

#ifdef __MWERKS__
/* tu file StrTreeGetEntry */
#pragma push
// the goto keeps the found return behind the insert path, as in the original

#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma pool_strings on

#include "game/widget/iterator_category.h"

struct Str800D6218;

extern "C" {
void StrInitRange(Str800D6218 *S, const char *B, const char *E, const Alloc *A, const Category &T);
}

struct Str800D6218 {
  u32 size;
  u32 cap;
  char *data;
  Str800D6218() : cap(0) {
    size = 0;
    data = 0;
    cap = 0;
  }
  void init_tag(const char *B, const char *E, const Alloc &A, Category T) {
    StrInitRange(this, B, E, &A, T);
  }
  void init_range(const char *B, u32 LENGTH, const Alloc &A) {
    init_tag(B, B + LENGTH, A, category(B));
  }
  Alloc allocator() const { return Alloc(); }
  Str800D6218(const Str800D6218 &S) : cap(S.cap) {
    init_range(S.data, S.size, S.allocator());
  }
  const char *chars() const { return data; }
  ~Str800D6218() {
    if (data) {
      (*(void (*)(void *))&__dl__FPv)(data);
    }
  }
};

struct Pair__36 {
  Str800D6218 KEY;
  Str800D6218 val;
  Pair__36(const Str800D6218 &K, const Str800D6218 &V) : KEY(K), val(V) {}
};

struct Node__36 {
  Node__36 *LEFT;
  Node__36 *right;
  u32 parent;
  Pair__36 V;
};

struct Tree__36 {
  u32 size;
  Node__36 *root;
};

extern "C" {
#ifdef PORT_GAME_SDK
void abort(void);
int fprintf(void *, const char *, ...);
int memcmp(const void *, const void *, u32);

#include <ansi_files.h>
#endif
}

template <class T> static inline const T &min_(const T &A, const T &B) {
  return (B < A) ? B : A;
}

static inline const char *messageAddress(u32 OFFSET) {
  const char *BASE = lbl_802797A8;
  return (const char *)((uptr)BASE + OFFSET);
}

#pragma opt_propagation off
static inline s32 compare(const Str800D6218 *S, u32 POS, u32 N1, const char *P, u32 N2) {
  if (POS > S->size) {
    fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), messageAddress(POOL_ERROR_COMPARE));
    abort();
  }
  u32 RLEN = min_(S->size - POS, N1);
  s32 R = memcmp(S->data + POS, P, min_(RLEN, N2));
  if (R == 0) {
    if (RLEN < N2) {
      R = -1;
    } else if (RLEN == N2) {
      R = 0;
    } else {
      R = 1;
    }
  }
  return R;
}

static inline s32 compare3(const Str800D6218 *S, u32 POS, u32 N1, const Str800D6218 *O) {
  return compare(S, POS, N1, O->data, O->size);
}

static inline s32 cmp__36(const Str800D6218 *A, const Str800D6218 *B) {
  return compare3(A, 0, A->size, B);
}

static inline u8 lt(const Str800D6218 *A, const Str800D6218 *B) {
  return cmp__36(A, B) < 0;
}

#pragma push
#pragma force_active on
// map<string, string>::operator[], the entry of a key. a new key gets an empty value
extern "C" Pair__36 *StrTreeGetEntry(Tree__36 *T, const Str800D6218 *KEY) {

  u8 LEFT;
  Node__36 *LB;
  Node__36 *Y;
  u8 LM;
  Node__36 *X;

  Y = (Node__36 *)&T->root;
  LB = 0;
  LEFT = 1;
  LM = 1;
  X = T->root;

  while (X) {
    Y = X;
    if (compare(KEY, 0, KEY->size, X->V.KEY.chars(), X->V.KEY.size) < 0) {
      X = X->LEFT;
      LEFT = 1;
    } else {
      LB = X;
      X = X->right;
      LEFT = 0;
      LM = 0;
    }
  }
  if (LB != 0) {
    u32 LOWER_LENGTH = LB->V.KEY.size;
    const char *TAIL_DATA = KEY->chars();
    if (compare(&LB->V.KEY, 0, LOWER_LENGTH, TAIL_DATA, KEY->size) >= 0) {
      goto FOUND;
    }
  }
  return &(*(Node__36 *(*)(Tree__36 *T, Node__36 *parent, u8 LEFT, u8 leftmost, const Pair__36 &V))&StrTreeInsert)(T, Y, LEFT, LM, Pair__36(*KEY, Str800D6218()))->V;
FOUND:
  return &LB->V;
}
#pragma pop

#endif
struct Flush800D6218;
#pragma pop

/* tu file StrPairDestroy */
#pragma push
#pragma force_active on
// the destructor of a pair of strings
void *StrPairDestroy(void *OBJECT, s16 FLAGS) {
  Pair__41 *PAIR = (Pair__41 *)OBJECT;
  if (OBJECT != NULL) {
    if (&PAIR->second != NULL && PAIR->second.data != NULL) {
      (*(void (*)(void *))&__dl__FPv)(PAIR->second.data);
    }
    if (OBJECT != NULL && PAIR->first.data != NULL) {
      (*(void (*)(void *))&__dl__FPv)(PAIR->first.data);
    }
    if (FLAGS > 0) {
      (*(void (*)(void *))&__dl__FPv)(OBJECT);
    }
  }
  return OBJECT;
}
#pragma pop

/* tu file StrSubstring */
#pragma push
#pragma cplusplus on

template <class T> inline const T &min_ref(const T &a, const T &b) {
  return (b < a) ? b : a;
}

#pragma force_active on
// basic_string::substr
#ifdef __MWERKS__
extern "C" void StrSubstring(StrRaw *RESULT, const Str800D6550 &SOURCE, u32 START, u32 LENGTH) {
  if (START > SOURCE.size) {
    fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), POOL(ERROR_SUBSTR));
    abort();
  }
  u32 REST = SOURCE.size - START;
  u8 ALLOCATOR[4];
  StrConstructPart(RESULT, &SOURCE, START, min_ref(LENGTH, REST), (sptr)ALLOCATOR);
}
#else
PORT_C_ENTRY void StrSubstring(StrRaw *RESULT, const StrRaw *SOURCE, u32 START, u32 LENGTH) {
  if (START > SOURCE->size) {
    fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), POOL(ERROR_SUBSTR));
    abort();
  }
  RESULT->size = 0;
  RESULT->cap = 0;
  RESULT->data = NULL;
  StrAppend(RESULT, SOURCE, START, LENGTH);
}
#endif
#pragma pop

/* tu file SceneActionVectorInsert */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

struct P8 {
  u32 A;
  u32 B;
};

struct E__39 {
  u32 F00;
  u32 F04;
  u32 F08;
  u32 F0C;
  u32 F10;
  u8 F14;
  u32 F18;
  u32 F1C;
  u32 F20;
  u32 F24;
  u32 F28;
  u32 F2C;
  P8 F30[4];
  u32 F50;
  u32 F54;
};

struct V {
  u32 CAP;
  u32 SIZE;
  E__39 *DATA;
  V() : CAP(0), SIZE(0), DATA(0) {}
};

inline void *operator new(PORT_SIZE_T, void *p) { return p; }

static inline void construct(E__39 *D, const E__39 &S) {
  new (D) E__39(S);
}

#pragma push
#pragma force_active on
// vector::insert for the actions, COUNT copies of one before a place. E__39 is a SceneAction without its types
extern "C" void SceneActionVectorInsert(V *VECTOR, E__39 *AT, u32 COUNT, const E__39 *VALUE) {
  E__39 *l2;
  E__39 *d;
  E__39 *d3;
  E__39 *l;
  E__39 *END;
  E__39 *STORAGE;
  u32 NEW_SIZE;
  E__39 *s;
  u32 CAPACITY;
  E__39 *d1;
  E__39 *s1;
  u32 BEHIND;
  E__39 *s2;
  E__39 *d2;
  const E__39 *SOURCE;

  if (COUNT == 0) {
    return;
  }
  if (COUNT > 0x2E8BA2E || VECTOR->SIZE > 0x2E8BA2E - COUNT) {
    fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), POOL(ERROR_VECTOR_INSERT));
    abort();
  }
  NEW_SIZE = VECTOR->SIZE + COUNT;
  if (NEW_SIZE <= VECTOR->CAP) {
    END = VECTOR->DATA + VECTOR->SIZE;
    SOURCE = VALUE;
    BEHIND = END - AT;
    if (COUNT > BEHIND) {
      d1 = END;
      for (; COUNT > BEHIND; d1++, COUNT--) {
        construct(d1, *VALUE);
        VECTOR->SIZE++;
      }
      for (s1 = AT; s1 < END; s1++, d1++) {
        construct(d1, *s1);
        VECTOR->SIZE++;
      }
    } else {
      d2 = END;
      for (s2 = END - COUNT; s2 < END; s2++, d2++) {
        construct(d2, *s2);
        VECTOR->SIZE++;
      }
      if (END - (BEHIND - COUNT) <= VALUE && VALUE < END) {
        SOURCE += COUNT;
      }
      l2 = AT + (BEHIND - COUNT);
      while (l2 > AT) {
        *--END = *--l2;
      }
    }
    for (d3 = AT; COUNT != 0; COUNT--) {
      *d3++ = *SOURCE;
    }
    return;
  }
  {
    V LARGER;
    u32 OLD_CAPACITY;
    OLD_CAPACITY = *(volatile u32 *)&VECTOR->CAP;
    CAPACITY = OLD_CAPACITY != 0 ? OLD_CAPACITY : 1;
    while (NEW_SIZE > CAPACITY) {
      if (CAPACITY < 0x1745D17) {
        CAPACITY *= 2;
      } else {
        CAPACITY = 0x2E8BA2E;
      }
    }
    STORAGE = (*(E__39 *(*)(u32))&__nw__FUl)(CAPACITY * 0x58);
    if (STORAGE == NULL) {
      fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), POOL(ERROR_MEMORY));
      abort();
    }
    LARGER.DATA = STORAGE;
    LARGER.CAP = CAPACITY;
    d = STORAGE;
    s = VECTOR->DATA;
    l = s + VECTOR->SIZE;
    for (; s < AT; s++, d++) {
      construct(d, *s);
      LARGER.SIZE++;
    }
    for (; COUNT != 0; d++, COUNT--) {
      construct(d, *VALUE);
      LARGER.SIZE++;
    }
    for (; s < l; s++, d++) {
      construct(d, *s);
      LARGER.SIZE++;
    }
    if (&LARGER != VECTOR) {
      CAPACITY = LARGER.CAP; LARGER.CAP = VECTOR->CAP; VECTOR->CAP = CAPACITY;
      d = LARGER.DATA; LARGER.DATA = VECTOR->DATA; VECTOR->DATA = d;
      CAPACITY = LARGER.SIZE; LARGER.SIZE = VECTOR->SIZE; VECTOR->SIZE = CAPACITY;
    }
    SceneActionVectorClear((Vec__50 *)&LARGER);
    if (LARGER.DATA != NULL) {
      (*(void (*)(void *))&__dl__FPv)(LARGER.DATA);
    }
  }
}
#pragma pop

struct Flush800D65FC;
#pragma pop

/* tu file SceneActionVectorDestroy */
#pragma push
#pragma force_active on
// the destructor of the vector of actions
void *SceneActionVectorDestroy(void *OBJECT, s16 FLAGS) {
  if (OBJECT != NULL) {
    Vec__50 *ACTIONS = (Vec__50 *)OBJECT;
    SceneActionVectorClear(ACTIONS);
    if (ACTIONS->data != NULL) {
      (*(void (*)(void *))&__dl__FPv)(ACTIONS->data);
    }
    if (FLAGS > 0) {
      (*(void (*)(void *))&__dl__FPv)(OBJECT);
    }
  }
  return OBJECT;
}
#pragma pop

#ifdef __MWERKS__
/* tu file StrTreeDeleteNodes */
#pragma push
#pragma use_lmw_stmw on
#pragma opt_propagation off

static inline void d3(Tree__41 *t, Node__41 *n) {
  extern void StrTreeFreeNode(void *a0, void *a1);
  extern void *StrTreeGetNodeAllocator(sptr arg0);
  extern void StrTreeDestroyPair(void *arg0, StrRaw *arg1);
  void StrTreeGetPairAllocator(void);
  if (n->l) {
    StrTreeDeleteNodes(t, n->l);
  }
  if (n->r) {
    StrTreeDeleteNodes(t, n->r);
  }
  StrTreeDestroyPair((*(void *(*)(Tree__41 *t))&StrTreeGetPairAllocator)(t), (StrRaw *)&n->val);
  (*(void (*)(void *a, Node__41 *n, s32 k))&StrTreeFreeNode)(StrTreeGetNodeAllocator((sptr)t), n, 1);
}

static inline void d2(Tree__41 *t, Node__41 *n) {
  extern void *StrTreeGetNodeAllocator(sptr arg0);
  void StrTreeGetPairAllocator(void);
  if (n->l) {
    d3(t, n->l);
  }
  if (n->r) {
    d3(t, n->r);
  }
  (*(void *(*)(Tree__41 *t))&StrTreeGetPairAllocator)(t);
  (*(void (*)(Pair__41 *v, s32 k))&StrPairDestroy)(&n->val, -1);
  StrTreeGetNodeAllocator((sptr)t);
  (*(void (*)(void *))&__dl__FPv)(n);
}

static inline void d1(Tree__41 *t, Node__41 *n) {
  extern void StrTreeNodeAllocatorNop();
  extern void StrTreePairAllocatorNop();
  if (n->l) {
    d2(t, n->l);
  }
  if (n->r) {
    d2(t, n->r);
  }
  (*(void (*)(Tree__41 *t))&StrTreePairAllocatorNop)(t);
  if (&n->val) {
    (*(void (*)(Str800D6BC0 *s, s32 k))&__dt__3StrFv)(&n->val.second, -1);
    (*(void (*)(Str800D6BC0 *s, s32 k))&__dt__3StrFv)(&n->val.first, -1);
  }
  (*(void (*)(void *a))&StrTreeNodeAllocatorNop)(&t->HEAD);
  (*(void (*)(void *))&__dl__FPv)(n);
}

static inline void strDt(Str800D6BC0 *s) {
  if (s) {
    if (s->data) {
      (*(void (*)(void *))&__dl__FPv)(s->data);
    }
  }
}

#pragma force_active on
// deletes a node of the map and everything below it. the compiler unrolled the recursion three times
void StrTreeDeleteNodes(Tree__41 *t, Node__41 *n) {
  if (n->l) {
    d1(t, n->l);
  }
  if (n->r) {
    d1(t, n->r);
  }
  if (&n->val) {
    strDt(&n->val.second);
    strDt(&n->val.first);
  }
  (*(void (*)(void *))&__dl__FPv)(n);
}
#pragma pop

/* tu file StrTreeNodeAllocatorNop */
#pragma push
#pragma force_active on
// empty, probably a constructor of the node allocator
void StrTreeNodeAllocatorNop(void) {

}
#pragma pop

/* tu file StrTreePairAllocatorNop */
#pragma push
#pragma force_active on
// empty, probably a constructor of the pair allocator
void StrTreePairAllocatorNop(void) {

}
#pragma pop

/* tu file StrTreeFreeNode */
#pragma push
#pragma force_active on
// frees a node
void StrTreeFreeNode(void *ALLOCATOR, void *NODE) {
  (*(void (*)(void *))&__dl__FPv)(NODE);
}
#pragma pop

/* tu file StrTreeGetNodeAllocator */
#pragma push
#pragma force_active on
void *StrTreeGetNodeAllocator(sptr TREE) {
    return (void *)(TREE + 4);
}
#pragma pop

/* tu file StrTreeDestroyPair */
#pragma push
static inline void free_text(StrRaw *STRING) {
  if (STRING != NULL) {
    if (STRING->data != NULL) {
      (*(void (*)(void *))&__dl__FPv)(STRING->data);
    }
  }
}

#pragma force_active on
// frees both strings of a pair
void StrTreeDestroyPair(void *ALLOCATOR, StrRaw *PAIR) {
  if (PAIR != NULL) {
    free_text(PAIR + 1);
    free_text(PAIR);
  }
}
#pragma pop

/* tu file StrTreeGetPairAllocator */
#pragma push
#pragma force_active on
// gives back the tree itself as the allocator of the pairs
void StrTreeGetPairAllocator(void) {

}
#pragma pop

/* tu file StrTreeInit */
#pragma push
// small struct passed by value (caller passes its address in r4)
#pragma force_active on
// an empty map. the head is its own first node
void StrTreeInit(S *TREE, const Cmp__48 COMPARE) {
  TREE->a = 0;
  TREE->b = 0;
  TREE->c = COMPARE;
  TREE->d = &TREE->b;
}
#pragma pop

#endif
/* tu file StrConstructPart */
#ifdef __MWERKS__
#pragma push
#pragma use_lmw_stmw on
typedef struct {
  u8 x;
} Tag;

#pragma force_active on
// the string constructor that copies part of another
void *StrConstructPart(StrRaw *RESULT, const StrRaw *SOURCE, u32 START, u32 LENGTH, sptr ALLOCATOR) {
  Tag TAG;
  u32 SIZE = SOURCE->size;
  u32 COUNT;
  char *FIRST;

  RESULT->cap = 0;
  if (START > SIZE) {
    fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), POOL(ERROR_STRING_COPY));
    abort();
  }
  COUNT = SIZE - START;
  if (COUNT > LENGTH) {
    COUNT = LENGTH;
  }
  FIRST = SOURCE->data + START;
  (*(void (*)(void *, char *, char *, sptr, Tag))&StrInitRange)(RESULT, FIRST, FIRST + COUNT, ALLOCATOR, TAG);
  return RESULT;
}
#pragma pop
#endif

/* tu file SceneActionVectorClear */
#pragma push
#pragma force_active on
// vector::clear
void SceneActionVectorClear(Vec__50 *ACTIONS) {
  Elem *FIRST = ACTIONS->data; Elem *AT = FIRST + ACTIONS->count; while (AT > FIRST) { AT--; }
  ACTIONS->count = 0;
}
#pragma pop

#ifdef __MWERKS__
/* tu file StrTreeInsert */
#pragma push
void RbTreeBalance(void *arg0, void *arg1);

#pragma use_lmw_stmw on
#pragma force_active on
// puts a new pair below PARENT and balances the tree
void *StrTreeInsert(u32 *TREE, RbNode *PARENT, u8 TO_LEFT, u8 IS_FIRST, s32 PAIR) {
  extern void StrTreeConstructPair(void *TREE, void *PARENT, sptr TO_LEFT);
    StrNode800D6218 *NODE;

    if (TREE[0] > (u32)-2) {
        fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), POOL(ERROR_TREE_INSERT));
        abort();
    }
    NODE = (StrNode800D6218 *)(*(void *(*)(s32 arg0))&__nw__FUl)(sizeof(StrNode800D6218));
    if (NODE == 0) {
        fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), POOL(ERROR_MEMORY));
        abort();
    }
    StrTreeConstructPair(TREE, &NODE->PAIR, PAIR);
    NODE->LINK.r = NULL;
    NODE->LINK.l = NULL;
    rbSetParent(&NODE->LINK, PARENT);
    if (TO_LEFT) {
        PARENT->l = &NODE->LINK;
    } else {
        PARENT->r = &NODE->LINK;
    }
    TREE[0]++;
    RbTreeBalance(NODE, (void *) TREE[1]);
    if (IS_FIRST) {
        TREE[3] = (u32) NODE;
    }
    return NODE;
}
#pragma pop

typedef struct {
  StrRaw a;
  StrRaw b;
} Pair__53;

/* tu file StrTreeConstructPair */
#pragma push
#pragma force_active on
// makes a pair in the memory of its node
void StrTreeConstructPair(void *ALLOCATOR, void *PLACE, sptr PAIR) {
  extern void *StrPairCopy(void *d, void *s);
  if (PLACE != NULL) {
    StrPairCopy(PLACE, (void *)PAIR);
  }
}
#pragma pop

/* tu file StrPairCopy */
#pragma push
#pragma use_lmw_stmw on

#ifdef PORT_GAME_SDK
void *memcpy(void *, const void *, u32);
#endif
PORT_C_BEGIN
extern char lbl_803750F0;
PORT_C_END

static inline void init__53(StrRaw *d, const char *b, const char *e) {
  d->data = 0;
  d->size = 0;
  d->cap = 0;
  if (b != e) {
    u32 n = e - b;
    char *p;
    d->cap = n + 3 - (n & 3);
    p = (char *)(*(void *(*)(s32 arg0))&__nw__FUl)(d->cap + 1);
    if (p == 0) {
      fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), POOL(ERROR_MEMORY));
      abort();
    }
    d->data = p;
    memcpy(d->data, b, n);
    d->size = n;
    d->data[n] = lbl_803750F0;
  }
}

static inline void copy(StrRaw *d, const StrRaw *s) {
  d->cap = s->cap;
  init__53(d, s->data, s->data + s->size);
}

#pragma force_active on
// the copy constructor of a pair of strings
PORT_C_ENTRY Pair__53 *StrPairCopy(Pair__53 *d, const Pair__53 *s) {
  copy(&d->a, &s->a);
  copy(&d->b, &s->b);
  return d;
}
#pragma pop

#endif

#ifndef __MWERKS__
void StrTreeInit(StrTree800D6218 *TREE) {
  TREE->SIZE = 0;
  TREE->HEAD = {};
  TREE->FIRST = &TREE->HEAD;
}

void StrTreeDeleteNodes(RbNode *LINK) {
  if (LINK == NULL) {
    return;
  }
  StrTreeDeleteNodes(LINK->l);
  StrTreeDeleteNodes(LINK->r);
  StrNode800D6218 *NODE = reinterpret_cast<StrNode800D6218 *>(LINK);
  port_str_destroy(&NODE->PAIR.VALUE, -1);
  port_str_destroy(&NODE->PAIR.KEY, -1);
  __dl__FPv(NODE);
}

void port_str_tree_destroy(StrTree800D6218 *TREE) {
  StrTreeDeleteNodes(TREE->HEAD.l);
  StrTreeInit(TREE);
}

static s32 compare_string_keys(const StrRaw *KEY, const StrRaw *OTHER) {
  const u32 COMMON = KEY->size < OTHER->size ? KEY->size : OTHER->size;
  const s32 DIFFERENCE = COMMON == 0 ? 0 : memcmp(KEY->data, OTHER->data, COMMON);
  if (DIFFERENCE != 0) {
    return DIFFERENCE;
  }
  return (KEY->size > OTHER->size) - (KEY->size < OTHER->size);
}

static StrPair800D6218 *StrTreeInsert(StrTree800D6218 *TREE, RbNode *PARENT, RbNode **EDGE, bool FIRST, const StrRaw *KEY) {
  if (TREE->SIZE == 0xFFFFFFFFu) {
    abort();
  }
  StrNode800D6218 *NODE = static_cast<StrNode800D6218 *>(__nw__FUl(sizeof(*NODE)));
  if (NODE == NULL) {
    abort();
  }
  *NODE = {};
  cb_copy_string(&NODE->PAIR.KEY, KEY);
  rbSetParent(&NODE->LINK, PARENT);
  *EDGE = &NODE->LINK;
  if (FIRST) {
    TREE->FIRST = &NODE->LINK;
  }
  ++TREE->SIZE;
  RbTreeBalance(&NODE->LINK, TREE->HEAD.l);
  return &NODE->PAIR;
}

StrPair800D6218 *StrTreeGetEntry(StrTree800D6218 *TREE, const StrRaw *KEY) {
  RbNode *PARENT = &TREE->HEAD;
  RbNode **EDGE = &PARENT->l;
  bool FIRST = true;
  while (*EDGE != NULL) {
    PARENT = *EDGE;
    StrNode800D6218 *NODE = reinterpret_cast<StrNode800D6218 *>(PARENT);
    const s32 ORDER = compare_string_keys(KEY, &NODE->PAIR.KEY);
    if (ORDER == 0) {
      return &NODE->PAIR;
    }
    EDGE = ORDER < 0 ? &PARENT->l : &PARENT->r;
    FIRST = FIRST && ORDER < 0;
  }

  return StrTreeInsert(TREE, PARENT, EDGE, FIRST, KEY);
}
#endif
