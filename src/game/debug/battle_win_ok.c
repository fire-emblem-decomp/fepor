#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/proto/list_box.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/battle_scene.h"
#include "game/proto/battle_preview.h"
#include "game/proto/tex_db.h"
#pragma cplusplus on
#include "game/proto/widget_functions.h"
#pragma use_lmw_stmw on
#include "game/str.h"
#include "game/debug/battle_window.h"
#include "game/battle/preview_battle_config.h"
#include "game/battle/battle_scene_record.h"

typedef StrRaw S;

extern "C" {
#ifdef __MWERKS__
void *__nw__FUl(u32);
#endif
void BattleLogClear(void *);
void BattleLogAdd(void *, u8, s8);
#ifdef __MWERKS__
char *DropBoxGetName(void *);
#endif
#include "game/proto/drop_box.h"
#ifndef __MWERKS__
#include "game/widget/list_box_record.h"
#endif
Str PreviewGetModelFile(sptr);
Str PreviewGetWeaponFile(sptr);

void *ListBoxGetValue(u8 *p, s32 i);

void __dt__3StrFv(S *, s32);
#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
u32 strlen(const char *);
#endif
}

static inline void copy_text(S *TARGET, const Str &SOURCE) {
  StrAssign((StrBytes *)TARGET, (const StrBytes *)&SOURCE, 0, -1);
}
static inline void set_text(S *STRING, const char *TEXT) {
  StrAssignChars(STRING, (sptr)TEXT, strlen(TEXT));
}

// the strikes the editor offers
typedef enum EditorStrike { STRIKE_HIT, STRIKE_CRITICAL, STRIKE_MISS, STRIKE_KILLS, STRIKE_CRITICAL_KILLS, STRIKE_HIT_ALSO } EditorStrike;

// the ok button of the debug battle editor: puts the choices of its boxes into a fight and starts it. the numbers on the plates
// are made up
extern "C" s32 BattleWinOk(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  S TEXT;
  BattleCfg80375B24 *FIGHT;
  s32 DAMAGE;
  s32 POWER;
  s32 COUNT;
  s32 SIDE;
  s32 STRIKE;
  s32 LAST_SIDE;
  s32 SKILL1;
  s32 SKILL2;
  s32 i;
  bool CLASS_CHANGE;

#ifdef __MWERKS__
  TEXT.cap = 0;
  TEXT.size = 0;
  TEXT.data = 0;
  TEXT.cap = 0;
#else
  TEXT = S{};
#endif
#ifdef __MWERKS__
  FIGHT = (BattleCfg80375B24 *)__nw__FUl(0x85C);
#else
  FIGHT = (BattleCfg80375B24 *)__nw__FUl(sizeof(BattleCfg80375B24));
#endif
  if (FIGHT != 0) {
    BattleLogClear(&FIGHT->LOG);
  }
  copy_text(&TEXT, PreviewGetModelFile(DropBoxGetSelected(BATTLE_WIN->CLASS_BOX[0])));
  strcpy(FIGHT->SIDES[0].MODEL, StrChars(&TEXT));
  copy_text(&TEXT, PreviewGetWeaponFile(DropBoxGetSelected(BATTLE_WIN->WEAPON_BOX[0])));
  strcpy(FIGHT->SIDES[0].WEAPON, StrChars(&TEXT));
  set_text(&TEXT, DropBoxGetName(PORT_CAST(Widget8011DB70 *, BATTLE_WIN->CLASS_BOX[0])));
  strcpy(FIGHT->SIDES[0].CLASS_NAME, StrChars(&TEXT));
  set_text(&TEXT, DropBoxGetName(PORT_CAST(Widget8011DB70 *, BATTLE_WIN->WEAPON_BOX[0])));
  strcpy(FIGHT->SIDES[0].WEAPON_NAME, StrChars(&TEXT));
  FIGHT->SIDES[0].FACTION = DropBoxGetSelected(BATTLE_WIN->TEX_BOX[0]);
  FIGHT->SIDES[0].HP = 0x4C;
  FIGHT->SIDES[0].DAMAGE = GetRnd(10) + 7;
  FIGHT->SIDES[0].HIT = 100 - GetRnd(30);
  FIGHT->SIDES[0].CRITICAL = 4;
  FIGHT->SIDES[0].f150 = 50;
  FIGHT->SIDES[0].f154 = 10;
  copy_text(&TEXT, PreviewGetModelFile(DropBoxGetSelected(BATTLE_WIN->CLASS_BOX[1])));
  strcpy(FIGHT->SIDES[1].MODEL, StrChars(&TEXT));
  copy_text(&TEXT, PreviewGetWeaponFile(DropBoxGetSelected(BATTLE_WIN->WEAPON_BOX[1])));
  strcpy(FIGHT->SIDES[1].WEAPON, StrChars(&TEXT));
  set_text(&TEXT, DropBoxGetName(PORT_CAST(Widget8011DB70 *, BATTLE_WIN->CLASS_BOX[1])));
  strcpy(FIGHT->SIDES[1].CLASS_NAME, StrChars(&TEXT));
  set_text(&TEXT, DropBoxGetName(PORT_CAST(Widget8011DB70 *, BATTLE_WIN->WEAPON_BOX[1])));
  strcpy(FIGHT->SIDES[1].WEAPON_NAME, StrChars(&TEXT));
  FIGHT->SIDES[1].FACTION = DropBoxGetSelected(BATTLE_WIN->TEX_BOX[1]);
  FIGHT->SIDES[1].HP = 0x28;
  FIGHT->SIDES[1].DAMAGE = GetRnd(10) + 3;
  FIGHT->SIDES[1].HIT = 100 - GetRnd(30);
  FIGHT->SIDES[1].CRITICAL = 8;
  FIGHT->SIDES[1].f150 = 50;
  FIGHT->SIDES[1].f154 = 4;
  if (DropBoxGetSelected(BATTLE_WIN->CLASS_BOX[2]) > 0) {
    copy_text(&TEXT, PreviewGetModelFile(DropBoxGetSelected(BATTLE_WIN->CLASS_BOX[2])));
    strcpy(FIGHT->SIDES[2].MODEL, StrChars(&TEXT));
    copy_text(&TEXT, PreviewGetWeaponFile(DropBoxGetSelected(BATTLE_WIN->WEAPON_BOX[2])));
    strcpy(FIGHT->SIDES[2].WEAPON, StrChars(&TEXT));
    set_text(&TEXT, DropBoxGetName(PORT_CAST(Widget8011DB70 *, BATTLE_WIN->CLASS_BOX[2])));
    strcpy(FIGHT->SIDES[2].CLASS_NAME, StrChars(&TEXT));
    set_text(&TEXT, DropBoxGetName(PORT_CAST(Widget8011DB70 *, BATTLE_WIN->WEAPON_BOX[2])));
    strcpy(FIGHT->SIDES[2].WEAPON_NAME, StrChars(&TEXT));
    FIGHT->SIDES[2].FACTION = DropBoxGetSelected(BATTLE_WIN->TEX_BOX[2]);
    FIGHT->SIDES[2].HP = 0x28;
    FIGHT->SIDES[2].DAMAGE = GetRnd(10) + 3;
    FIGHT->SIDES[2].HIT = 100 - GetRnd(30);
    FIGHT->SIDES[2].CRITICAL = 8;
    FIGHT->SIDES[2].f150 = 50;
    FIGHT->SIDES[2].f154 = 4;
  } else {
    FIGHT->SIDES[2].MODEL[0] = 0;
    FIGHT->SIDES[2].WEAPON[0] = 0;
    FIGHT->SIDES[2].CLASS_NAME[0] = 0;
    FIGHT->SIDES[2].WEAPON_NAME[0] = 0;
    FIGHT->SIDES[2].HP = 0;
    FIGHT->SIDES[2].DAMAGE = 0;
    FIGHT->SIDES[2].HIT = 0;
    FIGHT->SIDES[2].CRITICAL = 0;
    FIGHT->SIDES[2].f150 = 0;
    FIGHT->SIDES[2].f154 = 0;
    FIGHT->SIDES[2].FACTION = 0;
  }
  FIGHT->TERRAIN = DropBoxGetSelected(BATTLE_WIN->TERRAIN_BOX);
  FIGHT->SKY = DropBoxGetSelected(BATTLE_WIN->SKY_BOX);
  if (DropBoxGetSelected(BATTLE_WIN->BGM_BOX) != 0) {
#ifdef __MWERKS__
    FIGHT->MUSIC = (sptr)DropBoxGetName(PORT_CAST(Widget8011DB70 *, BATTLE_WIN->BGM_BOX));
#else
    FIGHT->MUSIC = DropBoxGetName(PORT_CAST(Widget8011DB70 *, BATTLE_WIN->BGM_BOX));
#endif
  } else {
    FIGHT->MUSIC = 0;
  }

  // the list of strikes, one word each: side, strike and two skills. it becomes a battle log
  COUNT = ListBoxGetCount(BATTLE_WIN->SEQ_LIST);
  BattleLogAdd(&FIGHT->LOG, EV_VALUES_SET, 0);
  SIDE = -1;
  for (i = 0; i < COUNT; i++) {
    u32 ENTRY;
    LAST_SIDE = SIDE;
#ifdef __MWERKS__
    ENTRY = (u32)ListBoxGetValue((u8 *)BATTLE_WIN->SEQ_LIST, i);
#else
    const ListBoxValues800DDC34 &VALUES = BATTLE_WIN->SEQ_LIST->VALUES;
    ENTRY = (u32)i < VALUES.COUNT ? static_cast<u32>(VALUES.DATA[i]) : 0;
#endif
    SIDE = ENTRY & 0xFF;
    STRIKE = (ENTRY >> 8) & 0xFF;
    SKILL1 = (ENTRY >> 16) & 0xFF;
    SKILL2 = ENTRY >> 24;
    switch (SIDE) {
    case SCENE_ATTACKER:
      POWER = FIGHT->SIDES[0].DAMAGE;
      break;
    case SCENE_DEFENDER:
      POWER = FIGHT->SIDES[1].DAMAGE;
      break;
    case SCENE_SUPPORT:
      POWER = FIGHT->SIDES[2].DAMAGE;
      break;
    }
    switch (STRIKE) {
    case STRIKE_HIT:
      DAMAGE = POWER;
      break;
    case STRIKE_CRITICAL:
      DAMAGE = POWER * 4;
      break;
    case STRIKE_MISS:
      DAMAGE = 0;
      break;
    case STRIKE_KILLS:
    case STRIKE_CRITICAL_KILLS:
      DAMAGE = 0x50;
      break;
    case STRIKE_HIT_ALSO:
      DAMAGE = POWER;
      break;
    }
    switch (SIDE) {
    case SCENE_ATTACKER:
      BattleLogAdd(&FIGHT->LOG, EV_ATTACKER_TURN, 0);
      break;
    case SCENE_DEFENDER:
      BattleLogAdd(&FIGHT->LOG, EV_DEFENDER_TURN, 0);
      break;
    case SCENE_SUPPORT:
      BattleLogAdd(&FIGHT->LOG, EV_SUPPORT_TURN, 0);
      break;
    }
    if (SIDE == LAST_SIDE) {
      BattleLogAdd(&FIGHT->LOG, EV_FOLLOW_UP, 0);
    }
    if (SKILL1 > 0 && SKILL2 == 0) {
      BattleLogAdd(&FIGHT->LOG, EV_BLOCK_SKILLS, 1);
      BattleLogAdd(&FIGHT->LOG, SKILL1 + EV_FAIRNESS - 1, 1);
    } else if (SKILL1 > 0 && SKILL2 > 0) {
      BattleLogAdd(&FIGHT->LOG, EV_BLOCK_SKILLS, 2);
      BattleLogAdd(&FIGHT->LOG, SKILL1 + EV_FAIRNESS - 1, 1);
      BattleLogAdd(&FIGHT->LOG, SKILL2 + EV_FAIRNESS - 1, 1);
    }
    switch (SIDE) {
    case SCENE_ATTACKER:
      BattleLogAdd(&FIGHT->LOG, EV_BLOCK_HIT, 2);
      BattleLogAdd(&FIGHT->LOG, EV_DEFENDER_HP_CHANGE, -DAMAGE);
      break;
    case SCENE_DEFENDER:
      BattleLogAdd(&FIGHT->LOG, EV_BLOCK_HIT, 2);
      BattleLogAdd(&FIGHT->LOG, EV_ATTACKER_HP_CHANGE, -DAMAGE);
      break;
    case SCENE_SUPPORT:
      BattleLogAdd(&FIGHT->LOG, EV_BLOCK_HIT, 2);
      BattleLogAdd(&FIGHT->LOG, EV_DEFENDER_HP_CHANGE, -DAMAGE);
      break;
    }
    switch (STRIKE) {
    case STRIKE_HIT:
      BattleLogAdd(&FIGHT->LOG, EV_HIT, 0);
      break;
    case STRIKE_CRITICAL:
      BattleLogAdd(&FIGHT->LOG, EV_CRITICAL, 0);
      break;
    case STRIKE_MISS:
      BattleLogAdd(&FIGHT->LOG, EV_MISS, 0);
      break;
    case STRIKE_KILLS:
      BattleLogAdd(&FIGHT->LOG, EV_HIT, 0);
      switch (SIDE) {
      case SCENE_ATTACKER:
        BattleLogAdd(&FIGHT->LOG, EV_DEFENDER_DIED, 0);
        break;
      case SCENE_DEFENDER:
        BattleLogAdd(&FIGHT->LOG, EV_ATTACKER_DIED, 0);
        break;
      case SCENE_SUPPORT:
        BattleLogAdd(&FIGHT->LOG, EV_DEFENDER_DIED, 0);
        break;
      }
      break;
    case STRIKE_CRITICAL_KILLS:
      BattleLogAdd(&FIGHT->LOG, EV_CRITICAL, 0);
      switch (SIDE) {
      case SCENE_ATTACKER:
        BattleLogAdd(&FIGHT->LOG, EV_DEFENDER_DIED, 0);
        break;
      case SCENE_DEFENDER:
        BattleLogAdd(&FIGHT->LOG, EV_ATTACKER_DIED, 0);
        break;
      case SCENE_SUPPORT:
        BattleLogAdd(&FIGHT->LOG, EV_DEFENDER_DIED, 0);
        break;
      }
      break;
    case STRIKE_HIT_ALSO:
      BattleLogAdd(&FIGHT->LOG, EV_HIT, 0);
      break;
    }
  }
  BattleLogAdd(&FIGHT->LOG, 0, 0);
  FIGHT->AT_END = DropBoxGetSelected(BATTLE_WIN->RETURN_FLAG);
  POWER = FIGHT->AT_END == 2 ? 1 : 0;
  if (DropBoxGetSelected(BATTLE_WIN->LIGHT_FLAG) == 0) {
    FIGHT->LIT = 1;
  } else {
    FIGHT->LIT = 0;
  }
  if (DropBoxGetSelected(BATTLE_WIN->DISTANCE_BOX) == 0) {
    FIGHT->DISTANCE = 1;
  } else {
    FIGHT->DISTANCE = 2;
  }
  if (DropBoxGetSelected(BATTLE_WIN->QUAKE_BOX) == 0) {
    FIGHT->CAMERA_QUAKES = 1;
  } else {
    FIGHT->CAMERA_QUAKES = 0;
  }
  if (DropBoxGetSelected(BATTLE_WIN->CLASS_CHG_BOX) == 1) {
    FIGHT->SIDE_CAMERA = 1;
  } else {
    FIGHT->SIDE_CAMERA = 0;
  }
  CLASS_CHANGE = DropBoxGetSelected(BATTLE_WIN->CLASS_CHG_BOX) == 2;
  BattleSetDebugSetup(FIGHT);
  if (CLASS_CHANGE) {
    PreviewAskClassChange();
  } else {
    PreviewAskFight(POWER);
  }
  __dt__3StrFv(&TEXT, -1);
  return 0;
}
