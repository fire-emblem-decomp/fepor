#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/system/proc_record.h"
#include "game/event/event_work.h"
#include "game/event/event_caller_work.h"
#include "game/proto/proc.h"
#include "game/proto/event_runner.h"
#include "game/proto/event_functions.h"
#include "game/proto/ident_base.h"
#include "game/proto/script_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/army.h"
#include "game/proto/map_camera.h"
#include "game/proto/unit_action.h"
#include "game/proto/bmap_main.h"
#include "game/proto/fade.h"
#include "game/proto/event_script_calls.h"
#include "game/proto/lesson.h"
#include "game/event/event_flag_table.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#include "game/map/mind_record.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/map/player_phase_script.h"
#include "game/map/bgm_ctrl_script.h"
#include "game/map/bmap_main_script.h"
#include "game/battle/battle_record.h"
#include "game/event/event_search_key.h"
#include "game/ai/cp_phase_main_script.h"
#include "game/event/event_ids.h"
#include "game/gfx/fade_modes.h"
#ifndef __MWERKS__
PORT_C_ENTRY s32 EventIsPoke(VmFunc *ARG);
PORT_C_ENTRY s32 EventIsArea(VmFunc *ARG);
#endif
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "Terminate";
  P[8] = "Skip";
  P[9] = "Opened";
  P[10] = "Mine";
  P[11] = "Fragile";
  P[12] = "Unused";
  P[13] = "Torch";
  P[14] = "Shooter";
  P[15] = "Unused2";
  P[16] = "Pit";
  P[17] = "Rock";
  P[18] = "Tmp";
  P[19] = "DoorOpened";
  P[20] = "RoofOpened";
  P[21] = "TBoxOpened";
  P[22] = "VillageVisited";
  P[23] = "VillageDestroyed";
  P[24] = "FalledPit";
  P[25] = "FalledRock";
  P[26] = "Animated";
  P[27] = "Hide";
  P[28] = "E_EventCancelFadeOut";
  P[29] = "E_Event";
  P[30] = "E_EventCaller";
  P[31] = "gf_gameover";
  P[32] = "gf_complete";
  P[33] = "E_BMapPlph";
  P[34] = "gf_canceled";
  P[35] = "gf_triA";
  P[36] = "gf_triB";
  P[37] = "GameController";
}
PORT_C_BEGIN
extern ProcWord lbl_80297468[];
extern ProcWord lbl_80297490[];
extern ProcWord lbl_802974DC[];
PORT_C_END
static void tu_pool_lbl_80278EC0(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "Terminate";
  P[8] = "Skip";
  P[9] = "Opened";
  P[10] = "Mine";
  P[11] = "Fragile";
  P[12] = "Unused";
  P[13] = "Torch";
  P[14] = "Shooter";
  P[15] = "Unused2";
  P[16] = "Pit";
  P[17] = "Rock";
  P[18] = "Tmp";
  P[19] = "DoorOpened";
  P[20] = "RoofOpened";
  P[21] = "TBoxOpened";
  P[22] = "VillageVisited";
  P[23] = "VillageDestroyed";
  P[24] = "FalledPit";
  P[25] = "FalledRock";
  P[26] = "Animated";
  P[27] = "Hide";
}

/* tu file EventCheckChapterEnd */
#pragma push
#pragma opt_common_subs off

#ifdef __MWERKS__
u8 EventFlagGet(void *arg0, char *arg1);
#define EVENT_FLAGS lbl_8033A708.FB4
typedef u8 *EventFlags;
#else
#include "game/proto/event_functions_apart.h"
#define EVENT_FLAGS (&lbl_8033A708.EVENT_FLAGS)
typedef EventFlagTable *EventFlags;
#endif

#pragma force_active on
// ends the chapter when a script flag says it is lost or won. asked after every action and at the start of every phase
PORT_C_ENTRY s32 EventCheckChapterEnd(void) {
  EventFlags FLAGS = EVENT_FLAGS;

  if (EventFlagGet(FLAGS, "gf_gameover")) {
    // 3 and 1 are its labels for a lost and a won chapter
    BMapGoto(3);
  }
  if (EventFlagGet(FLAGS, "gf_complete")) {
    BMapGoto(1);
  }
  if (EventFlagGet(FLAGS, "gf_gameover") || EventFlagGet(FLAGS, "gf_complete")) {
    ProcEndByName("E_BMapPlph");
    ProcEndScript(lbl_802987A8);
    return 1;
  }
  return 0;
}
#pragma pop

/* tu file EventRunYell */
#pragma push
#pragma use_lmw_stmw on

#ifdef __MWERKS__
void *PersonGetSupportTalkKey(void *arg0, void *arg1, s32 arg2);
#else
PORT_C_ENTRY char *PersonGetSupportTalkKey(char **FIRST, char **SECOND, u8 RANK);
#endif

#ifdef __MWERKS__
void TalkOpen(void *arg0, Proc802B0BB8 *arg1);
#else
PORT_C_ENTRY void TalkOpen(char *TEXT, Proc802B0BB8 *PARENT);
#endif
#define FIRST_EVENT ((VmFunc *)VmNextFunction((VmFunc *)NULL))
#define NEXT_EVENT(E) ((VmFunc *)VmNextFunction(E))

// starts the process that runs every event of a kind that PREDICATE lets through, one after the other
static inline void run_events(Proc802B0BB8 *PARENT, s32 KIND, s32 (*PREDICATE)(VmFunc *EVENT)) {
  EventCallerProc *CALLER = PROC_VIEW_OF(EventCallerProc, ProcStartBlocking(lbl_802974DC, PARENT));
  CALLER->W.EVENT_KIND = KIND;
  CALLER->W.PREDICATE.WORD = PREDICATE;
}

static inline u8 is_pair(VmFunc *EVENT, Key80329FC0 *SEARCH) {
  Unit802BB9C4Person *PERSON = PersonGetByPID(EventGetText(EVENT, EVENT->ARG[0]));
  Unit802BB9C4Person *PARTNER = PersonGetByPID(EventGetText(EVENT, EVENT->ARG[1]));
  Unit802BB9C4Person *FIRST = PersonGetByIndex(SEARCH->FIRST);
  Unit802BB9C4Person *SECOND = PersonGetByIndex(SEARCH->SECOND);
  if (FIRST == PERSON && SECOND == PARTNER) return 1;
  if (FIRST == PARTNER && SECOND == PERSON) return 1;
  return 0;
}

static inline u8 is_support_event(VmFunc *EVENT, Key80329FC0 *SEARCH) {
  if (lbl_80329FC0.X != EVENT->ARG[2]) return 0;
  return is_pair(EVENT, SEARCH);
}

static inline u8 has_support_event(Key80329FC0 *SEARCH) {
  VmFunc *EVENT;
  for (EVENT = FIRST_EVENT; EVENT != NULL; EVENT = NEXT_EVENT(EVENT)) {
    if ((s32)EVENT->KIND == EVENT_YELL && is_support_event(EVENT, SEARCH)) {
      return 1;
    }
  }
  return 0;
}

#pragma force_active on
// plays the support conversation of two persons at a rank: an event of a script when there is one, else the message named
// after the two (PersonGetSupportTalkKey). returns 0 when they have neither
s32 EventRunYell(void *PERSON, void *PARTNER, s32 RANK, Proc802B0BB8 *PARENT) {
  extern s32 EventIsYell(VmFunc *ARG);
  Key80329FC0 *SEARCH;
  void *MESSAGE;
  const Unit802BB9C4Person *FIRST = (const Unit802BB9C4Person *)PERSON;
  const Unit802BB9C4Person *SECOND = (const Unit802BB9C4Person *)PARTNER;

  if (PERSON == NULL || PARTNER == NULL) {
    return 0;
  }
  lbl_80329FC0.FIRST = FIRST->INDEX;
  lbl_80329FC0.SECOND = SECOND->INDEX;
  lbl_80329FC0.X = (u8)RANK;
  SEARCH = &lbl_80329FC0;
  if (has_support_event(SEARCH)) {
    run_events(PARENT, EVENT_YELL, EventIsYell);
    return 1;
  }
#ifdef __MWERKS__
  MESSAGE = PersonGetSupportTalkKey(PERSON, PARTNER, RANK);
#else
  char *FIRST_NAME = (char *)FIRST->ID;
  char *SECOND_NAME = (char *)SECOND->ID;
  MESSAGE = PersonGetSupportTalkKey(&FIRST_NAME, &SECOND_NAME, RANK);
#endif
  if (IdentFind((const char *)MESSAGE) != NULL) {
    TalkOpen(PORT_CAST(char *, MESSAGE), PARENT);
    return 1;
  }
  return 0;
}
#pragma pop

/* tu file EventIsYell */
#pragma push
#pragma force_active on
// whether an event is the support conversation EventRunYell looks for
s32 EventIsYell(VmFunc *EVENT) {
  Unit802BB9C4Person *PERSON;
  Unit802BB9C4Person *PARTNER;
  Unit802BB9C4Person *FIRST;
  Unit802BB9C4Person *SECOND;

  if (lbl_80329FC0.X != EVENT->ARG[2]) {
    return 0;
  }
  PERSON = PersonGetByPID(EventGetText(EVENT, EVENT->ARG[0]));
  PARTNER = PersonGetByPID(EventGetText(EVENT, EVENT->ARG[1]));
  FIRST = PersonGetByIndex(lbl_80329FC0.FIRST);
  SECOND = PersonGetByIndex(lbl_80329FC0.SECOND);
  if (FIRST == PERSON && SECOND == PARTNER) {
    return 1;
  }
  if (FIRST == PARTNER && SECOND == PERSON) {
    return 1;
  }
  return 0;
}
#pragma pop

/* tu file EventRunBaseTalk */
#pragma push
PORT_C_BEGIN
void EventFlagClear(EventFlagTable *P, const char *NAME);
PORT_C_END

#pragma force_active on
// plays a conversation of the base
void EventRunBaseTalk(s32 INDEX, sptr PARENT) {
  s32 i;
  VmFunc *EVENT;
  EVENT = FIRST_EVENT;
  i = 0;
  for (; EVENT != NULL; EVENT = NEXT_EVENT(EVENT)) {
    if ((s32)EVENT->KIND == EVENT_BASE_TALK) {
      if (i++ == INDEX) break;
    }
  }
  lbl_80329FC0.CHECKING = 0;
  PROC_VIEW_OF(EventRunProc, ProcStartBlocking(lbl_80297490, (Proc802B0BB8 *)PARENT))->W.FUNCTION = EVENT;
  EventFlagClear((EventFlagTable *)lbl_8033A708.FB4, "gf_canceled");
  lbl_803753B0 &= ~EVENT_SKIPPED;
}
#pragma pop

/* tu file EventBaseTalkTitle */
#pragma push
#pragma force_active on
// the message key of the title of a base conversation
char *EventBaseTalkTitle(sptr INDEX) {
  VmFunc *EVENT = FIRST_EVENT;
  s32 i = 0;
  while (EVENT != NULL) {
    if ((s32)EVENT->KIND == EVENT_BASE_TALK) {
      if (i++ == INDEX) {
        break;
      }
    }
    EVENT = NEXT_EVENT(EVENT);
  }
  return EventGetText(EVENT, EVENT->ARG[1]);
}
#pragma pop

/* tu file EventBaseTalkStars */
#pragma push
#pragma force_active on
// how many stars the list of the base gives a conversation
s32 EventBaseTalkStars(s32 INDEX) {
  VmFunc *EVENT = FIRST_EVENT;
  s32 i = 0;
  while (EVENT != NULL) {
    if ((s32)EVENT->KIND == EVENT_BASE_TALK && i++ == INDEX) {
      break;
    }
    EVENT = NEXT_EVENT(EVENT);
  }
  return EVENT->ARG[2];
}
#pragma pop

/* tu file EventBaseTalkIsThere */
#pragma push
#pragma force_active on
// whether a base conversation is there now. its own script answers that, called with CHECKING set
u8 EventBaseTalkIsThere(s32 INDEX) {
  VmFunc *EVENT;
  s32 i;

  for (EVENT = FIRST_EVENT, i = 0; EVENT; EVENT = NEXT_EVENT(EVENT)) {
    if ((s32)EVENT->KIND == EVENT_BASE_TALK) {
      if (i++ == INDEX) {
        break;
      }
    }
  }
  lbl_80329FC0.CHECKING = 1;
  VmEnter(NULL, EVENT);
  return VmResume() != 0;
}
#pragma pop

/* tu file EventBaseTalkSeen */
#pragma push
#pragma force_active on
// whether the player has seen a base conversation
s32 EventBaseTalkSeen(s32 INDEX) {
  VmFunc *EVENT;
  s32 i;

  EVENT = FIRST_EVENT;
  for (i = 0; EVENT != NULL; EVENT = NEXT_EVENT(EVENT)) {
    if ((s32)EVENT->KIND == EVENT_BASE_TALK && i++ == INDEX) {
      break;
    }
  }
#ifdef __MWERKS__
  return (*(s32 (*)(void *, void *))&EventFlagGet)(lbl_8033A708.FB4, (void *)EventGetText(EVENT, EVENT->ARG[0]));
#else
  return EventFlagGet(EVENT_FLAGS, EventGetText(EVENT, EVENT->ARG[0]));
#endif
}
#pragma pop

/* tu file EventCountBaseTalks */
#pragma push
#pragma force_active on
// how many base conversations the script of the chapter has, those that are not there yet too
s32 EventCountBaseTalks(void) {
  s32 COUNT = 0;
  VmFunc *EVENT;

  for (EVENT = FIRST_EVENT; EVENT != NULL; EVENT = NEXT_EVENT(EVENT)) {
    if ((s32)EVENT->KIND == EVENT_BASE_TALK) {
      COUNT++;
    }
  }
  return COUNT;
}
#pragma pop

/* tu file EventHasPoke */
#pragma push
static inline u8 is_tile_event(VmFunc *EVENT, EventFlags FLAGS) {
  if (lbl_80329FC0.X >= 0 && lbl_80329FC0.X != EVENT->ARG[0]) return 0;
  if (lbl_80329FC0.Y >= 0 && lbl_80329FC0.Y != EVENT->ARG[1]) return 0;
  if (lbl_80329FC0.MIND != 0 && lbl_80329FC0.MIND != EVENT->ARG[2]) return 0;
  if (EventFlagGet(FLAGS, EventGetText(EVENT, EVENT->ARG[3]))) return 0;
  lbl_80329FC0.X = EVENT->ARG[0];
  lbl_80329FC0.Y = EVENT->ARG[1];
  lbl_80329FC0.MIND = EVENT->ARG[2];
  return 1;
}

#pragma force_active on
// whether something happens when a unit does MIND on a tile. -1 stands for any tile and 0 for any mind, lbl_80329FC0 has
// the ones of the event afterwards
u8 EventHasPoke(u8 MIND, s8 X, s8 Y) {
  VmFunc *EVENT;
  EventFlags FLAGS;

  lbl_80329FC0.X = X;
  lbl_80329FC0.Y = Y;
  lbl_80329FC0.MIND = MIND;
  EVENT = FIRST_EVENT;
  FLAGS = EVENT_FLAGS;
  for (; EVENT != NULL; EVENT = NEXT_EVENT(EVENT)) {
    if ((s32)EVENT->KIND == EVENT_POKE && is_tile_event(EVENT, FLAGS)) {
      return 1;
    }
  }
  return 0;
}
#pragma pop

/* tu file EventRunPoke */
#pragma push
#pragma cplusplus on
extern "C" s32 EventIsAny(VmFunc *ARG);
extern "C" u8 EventFlagIsSet(VmFunc *ARG);
extern "C" s32 EventIsThisTurn(VmFunc *ARG);

static inline u8 is_tile_event_2(VmFunc *EVENT) {
    if (lbl_80329FC0.X >= 0 && lbl_80329FC0.X != EVENT->ARG[0]) {
        return 0;
    }
    if (lbl_80329FC0.Y >= 0 && lbl_80329FC0.Y != EVENT->ARG[1]) {
        return 0;
    }
    if (lbl_80329FC0.MIND != 0 && lbl_80329FC0.MIND != EVENT->ARG[2]) {
        return 0;
    }
    if (EventFlagGet(EVENT_FLAGS, EventGetText(EVENT, EVENT->ARG[3]))) {
        return 0;
    }
    lbl_80329FC0.X = EVENT->ARG[0];
    lbl_80329FC0.Y = EVENT->ARG[1];
    lbl_80329FC0.MIND = EVENT->ARG[2];
    return 1;
}

static inline bool has_tile_event(void) {
    VmFunc *EVENT;
    for (EVENT = FIRST_EVENT; EVENT != NULL; EVENT = NEXT_EVENT(EVENT)) {
        if ((s32)EVENT->KIND == EVENT_POKE) {
            if (is_tile_event_2(EVENT)) {
                return true;
            }
        }
    }
    return false;
}

#pragma force_active on
// a unit does MIND on a tile: runs the events for it
extern "C" s32 EventRunPoke(void *PARENT, u8 MIND, s8 X, s8 Y) {
  extern s32 EventIsPoke(VmFunc *ARG);
    lbl_80329FC0.X = X;
    lbl_80329FC0.Y = Y;
    lbl_80329FC0.MIND = MIND;
    if (!has_tile_event()) {
        return 0;
    }
    run_events((Proc802B0BB8 *)PARENT, EVENT_POKE, EventIsPoke);
    return 1;
}
#pragma pop

/* tu file EventIsPoke */
#pragma push
#pragma force_active on
// the test of EventRunPoke
PORT_C_ENTRY s32 EventIsPoke(VmFunc *EVENT) {
    s16 *MIND;
    s16 *Y;
    if (lbl_80329FC0.X >= 0 && lbl_80329FC0.X != EVENT->ARG[0]) {
        return 0;
    }
    Y = &lbl_80329FC0.Y;
    if (*Y >= 0 && *Y != EVENT->ARG[1]) {
        return 0;
    }
    MIND = &lbl_80329FC0.MIND;
    if (*MIND != 0 && *MIND != EVENT->ARG[2]) {
        return 0;
    }
    if (EventFlagGet(EVENT_FLAGS, EventGetText(EVENT, EVENT->ARG[3]))) {
        return 0;
    }
    lbl_80329FC0.X = EVENT->ARG[0];
    *Y = EVENT->ARG[1];
    *MIND = EVENT->ARG[2];
    return 1;
}
#pragma pop

/* tu file EventHasBossTalk */
#pragma push
static inline u8 is_battle_talk(VmFunc *EVENT, EventFlags FLAGS, G802F99A8 *PICKED) {
  Unit802BB9C4Person *FIRST;
  Unit802BB9C4Person *SECOND;
  Unit802BB9C4Person *TARGET_PERSON;
  Unit802BB9C4Person *UNIT_PERSON;

  if (EventFlagGet(FLAGS, EventGetText(EVENT, EVENT->ARG[3]))) return 0;
  if (PICKED->TARGET == NULL) return 0;
  FIRST = PersonGetByPID(EventGetText(EVENT, EVENT->ARG[0]));
  SECOND = PersonGetByPID(EventGetText(EVENT, EVENT->ARG[1]));
  UNIT_PERSON = lbl_802F99A8.UNIT->PERSON;
  TARGET_PERSON = PICKED->TARGET->PERSON;
  if (EVENT->ARG[2] == 0) {
    if (FIRST != UNIT_PERSON) return 0;
    if (SECOND != NULL && SECOND != TARGET_PERSON) return 0;
  } else {
    if (FIRST != NULL && FIRST != UNIT_PERSON && FIRST != TARGET_PERSON) return 0;
    if (SECOND != NULL && SECOND != UNIT_PERSON && SECOND != TARGET_PERSON) return 0;
  }
  return 1;
}

static inline s32 has_battle_talk(EventFlags FLAGS, G802F99A8 *PICKED) {
  VmFunc *EVENT;
  for (EVENT = FIRST_EVENT; EVENT != NULL; EVENT = NEXT_EVENT(EVENT)) {
    if (EVENT->SKIND == EVENT_BOSS_TALK && is_battle_talk(EVENT, FLAGS, PICKED)) {
      return 1;
    }
  }
  return 0;
}

#pragma force_active on
// whether the two that are about to fight have something to say
s32 EventHasBossTalk(void) {
  return has_battle_talk(EVENT_FLAGS, &lbl_802F99A8);
}
#pragma pop

/* tu file EventRunBossTalk */
#pragma push
#pragma use_lmw_stmw on

static inline u8 has_battle_talk_2(EventFlags FLAGS, G802F99A8 *PICKED) {
  VmFunc *EVENT;
  for (EVENT = FIRST_EVENT; EVENT != NULL; EVENT = NEXT_EVENT(EVENT)) {
    if (EVENT->SKIND == EVENT_BOSS_TALK && is_battle_talk(EVENT, FLAGS, PICKED)) {
      return 1;
    }
  }
  return 0;
}

#pragma force_active on
// plays the words before a fight
s32 EventRunBossTalk(Proc802B0BB8 *PARENT) {
  extern s32 EventIsBossTalk(VmFunc *ARG);

  if (!has_battle_talk_2(EVENT_FLAGS, &lbl_802F99A8)) {
    return 0;
  }
  run_events(PARENT, EVENT_BOSS_TALK, EventIsBossTalk);
  return 1;
}
#pragma pop

/* tu file EventIsBossTalk */
#pragma push
#pragma force_active on
// the test of EventRunBossTalk
s32 EventIsBossTalk(VmFunc *EVENT) {
  G802F99A8 *PICKED;
  Unit802BB9C4Person *FIRST;
  Unit802BB9C4Person *SECOND;
  Unit802BB9C4Person *UNIT_PERSON;
  Unit802BB9C4Person *TARGET_PERSON;

  if (EventFlagGet(EVENT_FLAGS, EventGetText(EVENT, EVENT->ARG[3]))) {
    return 0;
  }
  PICKED = &lbl_802F99A8;
  if (PICKED->TARGET == NULL) {
    return 0;
  }
  FIRST = PersonGetByPID(EventGetText(EVENT, EVENT->ARG[0]));
  SECOND = PersonGetByPID(EventGetText(EVENT, EVENT->ARG[1]));
  UNIT_PERSON = lbl_802F99A8.UNIT->PERSON;
  TARGET_PERSON = PICKED->TARGET->PERSON;
  if (EVENT->ARG[2] == 0) {
    if (FIRST != UNIT_PERSON) {
      return 0;
    }
    if (SECOND != NULL && SECOND != TARGET_PERSON) {
      return 0;
    }
  } else {
    if (FIRST != NULL && FIRST != UNIT_PERSON && FIRST != TARGET_PERSON) {
      return 0;
    }
    if (SECOND != NULL && SECOND != UNIT_PERSON && SECOND != TARGET_PERSON) {
      return 0;
    }
  }
  return 1;
}
#pragma pop

/* tu file EventHasTalk */
#pragma push
static inline u8 is_talk(VmFunc *EVENT) {
  Unit802BB9C4Person *SECOND;
  Unit802BB9C4Person *TARGET_PERSON;
  Unit802BB9C4Person *FIRST;
  Unit802BB9C4Person *UNIT_PERSON;
  if (EventFlagGet(EVENT_FLAGS, EventGetText(EVENT, EVENT->ARG[3]))) {
    return 0;
  }
  FIRST = PersonGetByPID(EventGetText(EVENT, EVENT->ARG[0]));
  SECOND = PersonGetByPID(EventGetText(EVENT, EVENT->ARG[1]));
  UNIT_PERSON = lbl_802F99A8.UNIT->PERSON;
  TARGET_PERSON = lbl_802F99A8.TARGET->PERSON;
  if (UNIT_PERSON == FIRST && TARGET_PERSON == SECOND) {
    return 1;
  }
  if (EVENT->ARG[2] != 0 && UNIT_PERSON == SECOND && TARGET_PERSON == FIRST) {
    return 1;
  }
  return 0;
}
static inline s32 has_talk(void) {
  register VmFunc *EVENT;
#ifdef __MWERKS__
  asm { mr r11, EVENT
    mr EVENT, r11 }
#endif
  for (EVENT = FIRST_EVENT; EVENT != NULL; EVENT = NEXT_EVENT(EVENT)) {
    if (EVENT->SKIND == EVENT_TALK && is_talk(EVENT)) return 1;
  }
  return 0;
}
#pragma force_active on
// whether the unit and its target can talk
s32 EventHasTalk(void) { return has_talk(); }
#pragma pop

/* tu file EventRunTalk */
#pragma push
#pragma use_lmw_stmw on

static inline u8 is_talk_2(VmFunc *EVENT, EventFlags FLAGS, void **PICKED) {
  Unit802BB9C4Person *TARGET_PERSON;
  Unit802BB9C4Person *SECOND;
  Unit802BB9C4Person *FIRST;
  Unit802BB9C4Person *UNIT_PERSON;
  if (EventFlagGet(FLAGS, EventGetText(EVENT, EVENT->ARG[3]))) {
    return 0;
  }
  FIRST = PersonGetByPID(EventGetText(EVENT, EVENT->ARG[0]));
  SECOND = PersonGetByPID(EventGetText(EVENT, EVENT->ARG[1]));
  UNIT_PERSON = lbl_802F99A8.UNIT->PERSON;
  TARGET_PERSON = ((Unit802BB9C4 *)PICKED[1])->PERSON;
  if (UNIT_PERSON == FIRST && TARGET_PERSON == SECOND) {
    return 1;
  }
  if (EVENT->ARG[2] != 0 && UNIT_PERSON == SECOND && TARGET_PERSON == FIRST) {
    return 1;
  }
  return 0;
}
#pragma force_active on
// the unit talks to its target
s32 EventRunTalk(void *PARENT) {
  extern s32 EventIsTalk(VmFunc *ARG);
  VmFunc *EVENT;
  u8 FOUND;
  EventFlags FLAGS;
  register void **PICKED;
  EVENT = FIRST_EVENT;
  // the asm pin only fixes the registers, no code comes from it
#ifdef __MWERKS__
  asm {
    mr r11, PICKED
    mr PICKED, r11
  }
#endif
  FLAGS = EVENT_FLAGS;
  PICKED = (void **)&lbl_802F99A8;
  for (; EVENT != NULL; EVENT = NEXT_EVENT(EVENT)) {
    if ((s32)EVENT->KIND == EVENT_TALK && is_talk_2(EVENT, FLAGS, PICKED)) {
      FOUND = 1;
      goto done;
    }
  }
  FOUND = 0;
done:
  if (!FOUND) {
    return 0;
  }
  run_events((Proc802B0BB8 *)PARENT, EVENT_TALK, EventIsTalk);
  return 1;
}
#pragma pop

/* tu file EventIsTalk */
#pragma push
#pragma force_active on
// the test of EventRunTalk
s32 EventIsTalk(VmFunc *EVENT) {
  Unit802BB9C4Person *FIRST;
  Unit802BB9C4Person *SECOND;
  Unit802BB9C4Person *UNIT_PERSON;
  Unit802BB9C4Person *TARGET_PERSON;
  if (EventFlagGet(EVENT_FLAGS, EventGetText(EVENT, EVENT->ARG[3]))) {
    return 0;
  }
  FIRST = PersonGetByPID(EventGetText(EVENT, EVENT->ARG[0]));
  SECOND = PersonGetByPID(EventGetText(EVENT, EVENT->ARG[1]));
  UNIT_PERSON = lbl_802F99A8.UNIT->PERSON;
  TARGET_PERSON = lbl_802F99A8.TARGET->PERSON;
  if (UNIT_PERSON == FIRST && TARGET_PERSON == SECOND) {
    return 1;
  }
  if (EVENT->ARG[2] != 0 && UNIT_PERSON == SECOND && TARGET_PERSON == FIRST) {
    return 1;
  }
  return 0;
}
#pragma pop

/* tu file EventRunPickup */
#pragma push
static inline u8 has_event(s32 KIND) {
  VmFunc *EVENT;

  for (EVENT = FIRST_EVENT; EVENT; EVENT = NEXT_EVENT(EVENT)) {
    if (EVENT->KIND == KIND) {
      return 1;
    }
  }
  return 0;
}

#pragma force_active on
// the player picked a unit
PORT_C_ENTRY s32 EventRunPickup(void *PARENT) {
  if (!has_event(EVENT_PICKUP)) {
    return 0;
  }
  run_events((Proc802B0BB8 *)PARENT, EVENT_PICKUP, EventIsAny);
  return 1;
}
#pragma pop

/* tu file EventRunTaiki */
#pragma push
#pragma force_active on
// an action is over
PORT_C_ENTRY s32 EventRunTaiki(void *PARENT) {
  if (!has_event(EVENT_TAIKI)) {
    return 0;
  }
  run_events((Proc802B0BB8 *)PARENT, EVENT_TAIKI, EventIsAny);
  return 1;
}
#pragma pop

/* tu file EventIsAny */
#pragma push
#pragma force_active on
// the test for the kinds without a condition
PORT_C_ENTRY s32 EventIsAny(VmFunc *EVENT) {
    (void)EVENT;
    return 1;
}
#pragma pop

/* tu file EventRunArea */
#pragma push
#pragma use_lmw_stmw on

static inline u8 is_in_area(VmFunc *EVENT) {
  s8 MIN_X;
  s8 MIN_Y;
  s8 MAX_X;
  s8 MAX_Y;

  const Unit802BB9C4 *UNIT = (const Unit802BB9C4 *)lbl_802F99A8.UNIT;

  if (!UNIT->HP) {
    return 0;
  }
  if (EVENT->ARG[4] >= 0 && EVENT->ARG[4] != UNIT->GROUP->FACTION) {
    return 0;
  }
  if (EventFlagGet(EVENT_FLAGS, EventGetText(EVENT, EVENT->ARG[5]))) {
    return 0;
  }
  MIN_X = EVENT->ARG[0];
  MIN_Y = EVENT->ARG[1];
  MAX_X = EVENT->ARG[2];
  MAX_Y = EVENT->ARG[3];
  if (MAX_X <= 0) {
    MAX_X = lbl_802D49F8.W - 1 - MAX_X;
  }
  if (MAX_Y <= 0) {
    MAX_Y = lbl_802D49F8.H - 1 - MAX_Y;
  }
  if (MIN_X > lbl_802F99A8.X) {
    return 0;
  }
  if (lbl_802F99A8.X > MAX_X) {
    return 0;
  }
  if (MIN_Y > lbl_802F99A8.Y) {
    return 0;
  }
  if (lbl_802F99A8.Y > MAX_Y) {
    return 0;
  }
  return 1;
}

static inline u8 has_area_event(void) {
  VmFunc *EVENT;

  for (EVENT = FIRST_EVENT; EVENT != NULL; EVENT = NEXT_EVENT(EVENT)) {
    if ((s32)EVENT->KIND == EVENT_AREA && is_in_area(EVENT)) {
      return 1;
    }
  }
  return 0;
}

#pragma force_active on
// a unit has ended its action in an area
PORT_C_ENTRY s32 EventRunArea(Proc802B0BB8 *PARENT) {
  extern s32 EventIsArea(VmFunc *ARG);
  if (!has_area_event()) {
    return 0;
  }
  run_events(PARENT, EVENT_AREA, EventIsArea);
  return 1;
}
#pragma pop

/* tu file EventIsArea */
#pragma push
#pragma force_active on
// the test of EventRunArea
PORT_C_ENTRY s32 EventIsArea(VmFunc *EVENT) {
  const Unit802BB9C4 *UNIT;
  s8 MIN_X, MIN_Y, MAX_X, MAX_Y;

  UNIT = (const Unit802BB9C4 *)lbl_802F99A8.UNIT;
  if (UNIT->HP == 0) return 0;
  if (EVENT->ARG[4] >= 0 && EVENT->ARG[4] != UNIT->GROUP->FACTION) return 0;
  if (EventFlagGet(EVENT_FLAGS, EventGetText(EVENT, EVENT->ARG[5]))) return 0;
  MAX_X = EVENT->ARG[2];
  MIN_X = EVENT->ARG[0];
  MIN_Y = EVENT->ARG[1];
  MAX_Y = EVENT->ARG[3];
  if (MAX_X <= 0) MAX_X = lbl_802D49F8.W - 1 - MAX_X;
  if (MAX_Y <= 0) MAX_Y = lbl_802D49F8.H - 1 - MAX_Y;
  if (MIN_X > lbl_802F99A8.X) return 0;
  if (lbl_802F99A8.X > MAX_X) return 0;
  if (MIN_Y > lbl_802F99A8.Y) return 0;
  return lbl_802F99A8.Y <= MAX_Y;
}
#pragma pop

/* tu file EventRunTriangleTalk */
#pragma push
#pragma opt_common_subs off
PORT_C_BEGIN
void EventFlagSet(EventFlagTable *P, const char *NAME);
PORT_C_END
#ifdef __MWERKS__
void *PersonGetTriangleTalkKey(void *arg0);
#else
PORT_C_ENTRY char *PersonGetTriangleTalkKey(char **NAME);
#endif

#pragma force_active on
// the words before a triangle attack, once a chapter for each of the two groups
PORT_C_ENTRY s32 EventRunTriangleTalk(Proc802B0BB8 *PARENT) {
  Unit802BB9C4 *UNIT;

  if (!(lbl_8033AEAC.flags & BATTLE_TRIANGLE)) {
    return 0;
  }
  UNIT = (Unit802BB9C4 *)lbl_8033AEAC.sides[0].original;
  if (UnitTstSkill(UNIT->SKILLS, SID_TRI_A)) {
    EventFlags FLAGS = EVENT_FLAGS;
    if (EventFlagGet(FLAGS, "gf_triA")) {
      return 0;
    }
    EventFlagSet((EventFlagTable *)FLAGS, "gf_triA");
  }
  if (UnitTstSkill(UNIT->SKILLS, SID_TRI_B)) {
    EventFlags FLAGS = EVENT_FLAGS;
    if (EventFlagGet(FLAGS, "gf_triB")) {
      return 0;
    }
    EventFlagSet((EventFlagTable *)FLAGS, "gf_triB");
  }
  {
#ifdef __MWERKS__
    void *MESSAGE = PersonGetTriangleTalkKey(UNIT->PERSON);
#else
    char *ID = (char *)UNIT->PERSON->ID;
    char *MESSAGE = PersonGetTriangleTalkKey(&ID);
#endif
    if (IdentFind((const char *)MESSAGE) == NULL) {
      return 0;
    }
    TalkOpen(PORT_CAST(char *, MESSAGE), PARENT);
  }
  return 1;
}
#pragma pop

/* tu file EventHasDieTalk */
#pragma push
#pragma cplusplus on

static inline bool has_fallen(Unit802BB9C4Person *PERSON) {
    Unit802BB9C4 *FALLEN = (Unit802BB9C4 *)BattleGetFallen((char *)&lbl_8033AEAC);
    if (FALLEN == NULL) {
        return 0;
    }
    return FALLEN->PERSON == PERSON;
}

static inline u8 has_last_words(s32 KIND) {
    VmFunc *EVENT;
    for (EVENT = FIRST_EVENT; EVENT != NULL; EVENT = NEXT_EVENT(EVENT)) {
        if (EVENT->KIND == KIND) {
            if (has_fallen(PersonGetByPID(EventGetText(EVENT, EVENT->ARG[0])))) {
                return 1;
            }
        }
    }
    return 0;
}

#pragma force_active on
// whether the one that fell has last words
extern "C" s32 EventHasDieTalk(void) {
    if (BattleGetFallen((char *)&lbl_8033AEAC) == NULL) {
        return 0;
    }
    if (has_last_words(EVENT_LOCAL_DIE)) {
        return 1;
    }
    if (lbl_8033A708.OPT.F.TRIAL_MAP) {
        return 0;
    }
    if (has_last_words(EVENT_DIE)) {
        return 1;
    }
    return FallenUnitHasDieTalk();
}
#pragma pop

/* tu file EventRunDieTalk */
#pragma push
#pragma cplusplus on

extern "C" {
s32 EventIsDieTalk(VmFunc *arg0);

static inline bool has_fallen_2(Unit802BB9C4Person *PERSON) {
    Unit802BB9C4 *FALLEN = (Unit802BB9C4 *)BattleGetFallen((char *)&lbl_8033AEAC);
    if (FALLEN == NULL) {
        return 0;
    }
    return FALLEN->PERSON == PERSON;
}

static inline bool has_last_words_2(s32 KIND) {
    VmFunc *EVENT;
    for (EVENT = FIRST_EVENT; EVENT != NULL; EVENT = NEXT_EVENT(EVENT)) {
        if (EVENT->KIND == KIND && has_fallen_2(PersonGetByPID(EventGetText(EVENT, EVENT->ARG[0])))) {
            return 1;
        }
    }
    return 0;
}

#pragma push
#pragma force_active on
// plays the last words of the one that fell: those of the chapter, then the common ones, then a message of its own
// (DefaultDieTalk)
u32 EventRunDieTalk(Proc802B0BB8 *PARENT) {
    u32 PLAYED;

    if (BattleGetFallen((char *)&lbl_8033AEAC) == NULL) {
        return 0;
    }
    if (has_last_words_2(EVENT_LOCAL_DIE)) {
        run_events(PARENT, EVENT_LOCAL_DIE, EventIsDieTalk);
        lbl_803753B0 |= EVENT_NO_SKIP;
        return 1;
    }
    if (lbl_8033A708.OPT.F.TRIAL_MAP) {
        return 0;
    }
    if (has_last_words_2(EVENT_DIE)) {
        run_events(PARENT, EVENT_DIE, EventIsDieTalk);
        lbl_803753B0 |= EVENT_NO_SKIP;
        return 1;
    }
    PLAYED = vm_DefaultDieTalk() != 0;
    if (PLAYED) {
        lbl_803753B0 |= EVENT_NO_SKIP;
    }
    return PLAYED;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file EventIsDieTalk */
#pragma push
#pragma force_active on
// the test of EventRunDieTalk
s32 EventIsDieTalk(VmFunc *EVENT) {
  Unit802BB9C4Person *PERSON;
  Unit802BB9C4 *FALLEN;

  PERSON = PersonGetByPID(EventGetText(EVENT, EVENT->ARG[0]));
  FALLEN = (Unit802BB9C4 *)BattleGetFallen((char *)&lbl_8033AEAC);
  if (FALLEN == NULL) {
    return 0;
  }
  return FALLEN->PERSON == PERSON;
}
#pragma pop

/* tu file EventRunGameover */
#pragma push
static inline u8 is_game_over(void) {
  VmFunc *EVENT;
  for (EVENT = FIRST_EVENT; EVENT != NULL; EVENT = NEXT_EVENT(EVENT)) {
    if ((s32)EVENT->KIND == EVENT_GAMEOVER && EventFlagGet(EVENT_FLAGS, EventGetText(EVENT, EVENT->ARG[0]))) {
      return 1;
    }
  }
  return 0;
}

#pragma force_active on
// runs the event for a lost chapter once its flag is set
PORT_C_ENTRY s32 EventRunGameover(Proc802B0BB8 *PARENT) {
  EventCallerProc *CALLER;

  if (!is_game_over()) {
    return 0;
  }
  CALLER = PROC_VIEW_OF(EventCallerProc, ProcStartBlocking(lbl_802974DC, PARENT));
  CALLER->W.EVENT_KIND = EVENT_GAMEOVER;
  CALLER->W.PREDICATE.BYTE = EventFlagIsSet;
  return 1;
}
#pragma pop

/* tu file EventRunComplete */
#pragma push
static inline Unit802BB9C4 *unit_by_id(u8 ID) { return ID ? &lbl_802BB9C4[ID - 1] : NULL; }

static inline u8 is_chapter_won(void) {
  VmFunc *EVENT;
  for (EVENT = FIRST_EVENT; EVENT != NULL; EVENT = NEXT_EVENT(EVENT)) {
    if ((s32)EVENT->KIND == EVENT_COMPLETE && EventFlagGet(EVENT_FLAGS, EventGetText(EVENT, EVENT->ARG[0]))) return 1;
  }
  return 0;
}

#pragma force_active on
// runs the event for a won chapter once its flag is set. before it every unit can act again, the marks of reach go and the
// orders of the armies are taken back
PORT_C_ENTRY s32 EventRunComplete(void *PARENT) {
  u8 ON_MAP[8];
  s32 i;
  Unit802BB9C4 *UNIT;
  EventCallerProc *CALLER;

  if (!is_chapter_won()) return 0;
  FactionMaskForQuery(FACTIONS_ON_MAP, ON_MAP);
  for (i = 1; i < 0xA0; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON && ON_MAP[UNIT->GROUP->FACTION]) {
      UNIT->FLAGS &= ~UNIT_ACTED;
      UNIT->FLAGS &= ~UNIT_REACH_MARKED;
    }
  }
  ArmyOrderInit(lbl_8033A708.PLAYER_ORDER, FACTION_PLAYER);
  ArmyOrderInit(lbl_8033A708.BROTHER_ORDER, FACTION_BROTHER);
  CALLER = (EventCallerProc *)ProcStartBlocking(lbl_802974DC, (Proc802B0BB8 *)PARENT);
  CALLER->W.EVENT_KIND = EVENT_COMPLETE;
  CALLER->W.PREDICATE.BYTE = EventFlagIsSet;
  return 1;
}
#pragma pop

/* tu file EventFlagIsSet */
#pragma push
#pragma force_active on
// the test of the two above
PORT_C_ENTRY u8 EventFlagIsSet(VmFunc *EVENT) {
  return EventFlagGet(EVENT_FLAGS, EventGetText(EVENT, EVENT->ARG[0]));
}
#pragma pop

/* tu file EventRunTurnAfter */
#pragma push
static inline u8 is_this_turn(VmFunc *EVENT) {
    if (EVENT->ARG[2] >= 0 && EVENT->ARG[2] != lbl_8033A708.PHASE) return 0;
    if (EVENT->ARG[0] == 0) return 1;
    if (EVENT->ARG[0] > lbl_8033A708.TURN) return 0;
    if (EVENT->ARG[1] < lbl_8033A708.TURN) return 0;
    return 1;
}

static inline u8 has_ready_event(void) {
    VmFunc *EVENT;
    for (EVENT = FIRST_EVENT; EVENT != NULL; EVENT = NEXT_EVENT(EVENT)) {
        if ((s32)EVENT->KIND == EVENT_TURN_AFTER && is_this_turn(EVENT)) return 1;
    }
    return 0;
}

#pragma force_active on
// a phase is ready to be played
PORT_C_ENTRY s32 EventRunTurnAfter(Proc802B0BB8 *PARENT) {
    if (!has_ready_event()) {
        return 0;
    }
    run_events(PARENT, EVENT_TURN_AFTER, EventIsThisTurn);
    return 1;
}
#pragma pop

/* tu file EventRunTurn */
#pragma push
static inline u8 has_phase_event(void) {
    VmFunc *EVENT;
    for (EVENT = FIRST_EVENT; EVENT != NULL; EVENT = NEXT_EVENT(EVENT)) {
        if ((s32)EVENT->KIND == EVENT_TURN && is_this_turn(EVENT)) return 1;
    }
    return 0;
}

#pragma force_active on
// a phase begins
PORT_C_ENTRY s32 EventRunTurn(Proc802B0BB8 *PARENT) {
    if (!has_phase_event()) {
        return 0;
    }
    run_events(PARENT, EVENT_TURN, EventIsThisTurn);
    return 1;
}
#pragma pop

/* tu file EventIsThisTurn */
#pragma push
#pragma force_active on
// the test of the two above
PORT_C_ENTRY s32 EventIsThisTurn(VmFunc *EVENT) {
  if (EVENT->ARG[2] >= 0 && EVENT->ARG[2] != lbl_8033A708.PHASE) {
    return 0;
  }
  if (EVENT->ARG[0] == 0) {
    return 1;
  }
  if (EVENT->ARG[0] > lbl_8033A708.TURN) {
    return 0;
  }
  return EVENT->ARG[1] >= lbl_8033A708.TURN;
}
#pragma pop

/* tu file EventCount */
#pragma push
#pragma force_active on
// how many events of a kind the scripts have
void *EventCount(s32 KIND) {
  sptr COUNT;
  VmFunc *EVENT;

  COUNT = 0;
  for (EVENT = FIRST_EVENT; EVENT != NULL; EVENT = NEXT_EVENT(EVENT)) {
    if ((s8)EVENT->KIND == KIND) {
      COUNT++;
    }
  }
  return (void *)COUNT;
}
#pragma pop

/* tu file EventCountPassing */
#pragma push
#pragma force_active on
// how many of them pass a test
void *EventCountPassing(s32 KIND, u8 (*TEST)(void *)) {
  sptr COUNT;
  VmFunc *EVENT;

  COUNT = 0;
  for (EVENT = FIRST_EVENT; EVENT != NULL; EVENT = NEXT_EVENT(EVENT)) {
    if ((s8)EVENT->KIND == KIND && TEST(EVENT) != 0) {
      COUNT += 1;
    }
  }
  return (void *)COUNT;
}
#pragma pop

/* tu file EventCallerUpdate */
#pragma push
static inline u8 passes_test(EventCallerProc *PROC) {
#ifndef __MWERKS__
  if (PROC->W.EVENT_KIND == EVENT_COMPLETE || PROC->W.EVENT_KIND == EVENT_GAMEOVER) {
    return PROC->W.PREDICATE.BYTE(PROC->W.NEXT);
  }
#endif
  return (u8)PROC->W.PREDICATE.WORD(PROC->W.NEXT);
}

#pragma force_active on
// the tick handler of E_EventCaller: starts the next event that passes the test. the process waits while its child runs it,
// and ends after the last one
void EventCallerUpdate(EventCallerProc *PROC) {
  VmFunc *EVENT;

  while (PROC->W.NEXT != NULL) {
    if (PROC->W.NEXT->SKIND == PROC->W.EVENT_KIND && passes_test(PROC)) {
      EVENT = PROC->W.NEXT;
      PROC_VIEW_OF(EventRunProc, ProcStartBlocking(lbl_80297490, (Proc802B0BB8 *)PROC))->W.FUNCTION = EVENT;
      EventFlagClear((EventFlagTable *)lbl_8033A708.FB4, "gf_canceled");
      lbl_803753B0 &= ~EVENT_SKIPPED;
      PROC->W.NEXT = NEXT_EVENT(PROC->W.NEXT);
      if (PROC->W.NEXT != NULL) {
        return;
      }
      break;
    }
    PROC->W.NEXT = NEXT_EVENT(PROC->W.NEXT);
  }
  ProcWake((Proc802B0BB8 *)PROC);
}
#pragma pop

/* tu file EventCallerInit */
#pragma push
#pragma force_active on
void EventCallerInit(void *PROC) {
    ((EventCallerProc *)PROC)->W.NEXT = FIRST_EVENT;
}
#pragma pop

/* tu file EventGetParent */
#pragma push
#pragma force_active on
// the parent for what a script call starts: the event that runs, else what plays the map or the base
Proc802B0BB8 *EventGetParent(void) {
  Proc802B0BB8 *PROC = ProcFind(lbl_80297490);
  if (PROC == NULL) {
    PROC = ProcFindTop();
  }
  return PROC;
}
#pragma pop

/* tu file vm_ResumeEvent */
#pragma push
#include "game/script/event_vm_threads.h"
#ifdef __MWERKS__
extern ProcWord *lbl_80375AF0;
extern ProcWord *lbl_80375AF4;
#else
static ProcWord *lbl_80375AF0;
static ProcWord *lbl_80375AF4;
#endif

#pragma force_active on
// script call ResumeEvent: the event that was suspended goes on
void vm_ResumeEvent(void) {
  Proc802B0BB8 *MAP_PROC;

  MindClear(&lbl_802F99A8);
  LessonEndProcesses();
  lbl_803753B0 &= ~(EVENT_SUSPENDED | EVENT_RECORDED_PAD | 0x800);
  // the map and the phase go on where they were
  MAP_PROC = ProcFind(BMAP_MAIN_SCRIPT);
  if (lbl_80375AF0 != 0) {
    MAP_PROC->PC = lbl_80375AF0;
  } else {
    ProcEndScript(BMAP_MAIN_SCRIPT);
  }
  if (lbl_80375AF4 != 0) {
    Proc802B0BB8 *PHASE_PROC = ProcStartBlocking(lbl_8028E9E8, MAP_PROC);
    PHASE_PROC->PC = lbl_80375AF4;
  }
  VmSetMainThread(&lbl_8032A040);
  ProcGoto(ProcStartBlocking(lbl_80297490, ProcFindTop()), 0);
  MapCameraUnlock();
}
#pragma pop

/* tu file vm_SuspendEvent */
#pragma push
static inline ProcWord *place_of(Proc802B0BB8 *PROC) {
  return PROC != NULL ? PROC->PC : NULL;
}

#pragma force_active on
// script call SuspendEvent: hands the map over to the player in the middle of an event. the place of the map and phase
// processes is kept for ResumeEvent, and another thread runs the scripts in the meantime
void vm_SuspendEvent(void) {
  Proc802B0BB8 *MAP_PROC;

  lbl_803753B0 |= EVENT_SUSPENDED;
  MAP_PROC = ProcFind(BMAP_MAIN_SCRIPT);
  lbl_80375AF0 = place_of(MAP_PROC);
  if (MAP_PROC == NULL) {
    ProcStart(BGM_CTRL_SCRIPT, ProcStartBlocking(BMAP_MAIN_SCRIPT, ProcFindByName("GameController")));
  }
  lbl_80375AF4 = place_of(ProcFind(lbl_8028E9E8));
  ProcEndByName("E_Event");
  VmSetMainThread(&lbl_8032A080);
  MapCameraLock();
}
#pragma pop

/* tu file EventStop */
#pragma push
#pragma force_active on
// ends the event that runs
void EventStop(u8 CLEAR_SCREEN) {
  Proc802B0BB8 *PROC = ProcFind(lbl_80297490);
  if (PROC != NULL) {
    if (CLEAR_SCREEN) {
      EventFlagClear((EventFlagTable *)lbl_8033A708.FB4, "gf_canceled");
      lbl_803753B0 &= ~EVENT_SKIPPED;
      ForceFadeStart(FADE_CLEAR, 0);
      FadeStart(FADE_CLEAR, 0);
    }
    ProcEnd(PROC);
  }
}
#pragma pop

/* tu file EventRunFunction */
#pragma push
#pragma force_active on
// runs a function of the scripts as an event, by its name
void EventRunFunction(void *NAME, Proc802B0BB8 *PARENT) {
  void *FUNCTION = IdentFind((const char *)NAME);

  if (FUNCTION != NULL) {
    PROC_VIEW_OF(EventRunProc, ProcStartBlocking(lbl_80297490, PARENT))->W.FUNCTION = (VmFunc *)FUNCTION;
    EventFlagClear((EventFlagTable *)lbl_8033A708.FB4, "gf_canceled");
    lbl_803753B0 &= ~EVENT_SKIPPED;
  }
}
#pragma pop

/* tu file EventEnd */
#pragma push
#pragma force_active on
// the event is over: what a skip left behind goes
void EventEnd(void) {
  EventFlagClear((EventFlagTable *)lbl_8033A708.FB4, "gf_canceled");
  lbl_803753B0 &= ~EVENT_SKIPPED;
  ForceFadeStart(FADE_CLEAR, 0);
  FadeStart(FADE_CLEAR, 0);
}
#pragma pop

/* tu file EventKill */
#pragma push
#pragma force_active on
// the event process goes
void EventKill(void) {
    MapCameraUnlock();
}
#pragma pop

/* tu file EventFadeBack */
#pragma push
#pragma force_active on
// a screen the script left black comes back
void EventFadeBack(void) {
    if (ForceFadeGetFlags() == (FADE_DONE | FADE_IS_BLACK)) {
        ForceFadeStart(FADE_FROM_BLACK, 0x85);
        FadeStart(FADE_CLEAR, 0);
    }
}
#pragma pop

/* tu file EventRunScript */
#pragma push
#pragma force_active on
// runs the script on until it is over
void EventRunScript(Proc802B0BB8 *PROC) {
    VmResume();
    if (VmGetResult() != 6) {
        ProcWake(PROC);
    }
}
#pragma pop

/* tu file EventStartScript */
#pragma push
#pragma force_active on
// the script of the event starts, and start can skip it
void EventStartScript(void *PROC) {
    VmEnter(0, ((EventRunProc *)PROC)->W.FUNCTION);
    MapCameraLock();
    lbl_803753B0 &= ~EVENT_NO_SKIP;
}
#pragma pop

/* tu file EventReadSkip */
#pragma push
#pragma force_active on
// the event is skipped with start, but not in a lesson or while the screen fades
void EventReadSkip(Proc802B0BB8 *PROC) {
  if (!(lbl_803753B0 & (EVENT_NO_SKIP | EVENT_RECORDED_PAD))) {
    u32 HELD = PLAYER_PAD->held;
    if ((HELD & (PLAYER_PAD->prev ^ HELD) & PAD_KEY_START) && !ForceFadeIsRunning()) {
      ProcStartBlocking(lbl_80297468, PROC);
    }
  }
}
#pragma pop

/* tu file vm_EnableSkip */
#pragma push
#pragma force_active on
// script call EnableSkip
s32 vm_EnableSkip(void) {
    lbl_803753B0 &= ~EVENT_NO_SKIP;
    return 1;
}
#pragma pop

/* tu file vm_DisableSkip */
#pragma push
#pragma force_active on
// script call DisableSkip
s32 vm_DisableSkip(void) {
    lbl_803753B0 |= EVENT_NO_SKIP;
    return 1;
}
#pragma pop

/* tu file vm_Comeback */
#pragma push
#pragma force_active on
// script call Comeback: whether the player skipped the event. the skip is over then, and what follows is shown
s32 vm_Comeback(void) {
  if (!(lbl_803753B0 & EVENT_SKIPPED) && !EventFlagGet(EVENT_FLAGS, "gf_canceled") && ProcFind(lbl_80297468) == NULL) {
    return 0;
  }
  ProcEndScript(lbl_80297468);
  EventFlagClear((EventFlagTable *)lbl_8033A708.FB4, "gf_canceled");
  lbl_803753B0 &= ~EVENT_SKIPPED;
  ForceFadeStart(FADE_CLEAR, 0);
  FadeStart(FADE_CLEAR, 0);
  return 1;
}
#pragma pop

/* tu file EventCancelOpen */
#pragma push
#pragma force_active on
// fades out and skips the event
void EventCancelOpen(sptr PARENT) {
  ProcStartBlocking(lbl_80297468, (Proc802B0BB8 *)PARENT);
}
#pragma pop

/* tu file EventCancel */
#pragma push
#pragma force_active on
// the screen is black: from now on everything in the script is over at once
void EventCancel(void) {
  EventFlagSet((EventFlagTable *)lbl_8033A708.FB4, "gf_canceled");
  lbl_803753B0 |= EVENT_SKIPPED;
}
#pragma pop

/* tu file EventCancelInit */
#pragma push
#pragma force_active on
void EventCancelInit(void) {
    if (ForceFadeGetFlags() != (FADE_DONE | FADE_IS_BLACK)) {
        ForceFadeStart(FADE_TO_BLACK, 0x85);
    }
}
#pragma pop
#pragma push
#pragma force_active on
// start during an event: the screen goes black, then everything left in the script is over at once
PORT_SECTION(".data") ProcWord lbl_80297468[10] = {0x00002003, (ProcWord)"E_EventCancelFadeOut", 0x00001007, 0x0000200F, (ProcWord)&EventCancelInit, 0x00001108, 0x0000200F, (ProcWord)&EventCancel, 0x0000100A, 0x00000000};
#pragma pop

#pragma push
#pragma force_active on
// an event, one function of a script. label 0 runs it to its end, over as many ticks as it takes
PORT_SECTION(".data") ProcWord lbl_80297490[19] = {0x54911001, 0x00002003, (ProcWord)"E_Event", 0x00002005, (ProcWord)&EventReadSkip, 0x0000100A, 0x00002004, (ProcWord)&EventKill, 0x0000200F, (ProcWord)&EventStartScript, 0x00001001, 0x0000201A, (ProcWord)&EventRunScript, 0x0000200F, (ProcWord)&EventFadeBack, 0x00001108, 0x0000200F, (ProcWord)&EventEnd, 0x00000000};
#pragma pop

#pragma push
#pragma force_active on
// runs the events of one kind, one after the other
PORT_SECTION(".data") ProcWord lbl_802974DC[7] = {0x00002003, (ProcWord)"E_EventCaller", 0x0000200F, (ProcWord)&EventCallerInit, 0x0000201A, (ProcWord)&EventCallerUpdate, 0x00000000};
#pragma pop
