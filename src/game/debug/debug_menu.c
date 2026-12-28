#include "m2c/m2c_prelude.h"
#include "game/menu/menu_model_cxx.h"
#include "game/proto/item_functions.h"
#include "game/proto/item_functions_apart.h"
#include "game/proto/script_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/battle_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/event_functions.h"
#include "game/proto/skill_set_find.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/map_functions_apart.h"
#include "game/system/database_counts.h"
#include "game/debug/debug_settings.h"
#include "game/debug/menu_options.h"
#include "game/debug/debug_movie_count.h"
#include "game/unit/skill_ref.h"
#include "game/debug/debug_menu_scripts.h"
#include "game/debug/debug_support_tables.h"
#include "game/debug/debug_menu_strings.h"
#include "game/unit/unit_record.h"
#include "game/menu/menu_work.h"
#include "game/menu/menu_item_work.h"
#include "game/proto/unit_stats.h"
#include "game/proto/proc.h"
#include "game/proto/memory_card.h"
#include "game/proto/debug_functions.h"
#include "game/proto/person_get_name.h"
#include "game/proto/class_get_name.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/Prim2D.h"
#include "game/proto/ident_base.h"
#include "game/proto/map_camera.h"
#include "game/proto/map_route.h"
#include "game/proto/bmap_main.h"
#include "game/proto/map_buildings.h"
#include "game/proto/file_cache.h"
#include "game/proto/unit_info.h"
#include "game/proto/map_sight.h"
#include "game/proto/vm_print_functions.h"
#include "game/proto/arena.h"
#include "game/proto/card_jobs.h"
#include "game/proto/skill_text.h"
#include "game/proto/lesson.h"
#include "game/proto/sce_viewer.h"
#include "game/proto/sound_test.h"
#include "game/proto/message_test.h"
#include "game/proto/map_effects.h"
#include "game/proto/report_box.h"
#include "game/proto/video.h"
#include "game/map/map_record_names.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/map/current_map.h"
#include "game/debug/debug_movie_names.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#include "game/map/mind_record.h"
#include "game/system/pad_record.h"
#include "game/save/system_record.h"
#include "game/debug/debug_menu_objects.h"
#include "game/battle/battle_record.h"
#include "game/map/map_objects_list.h"
#include "game/save/card_manager.h"
#include "game/item/convoy_items.h"
#include "game/menu/popup_places.h"
#pragma force_active off

// the items of the debug menu, whose classes DebugMenuSetUp sets up. each has a function for its label (the text it returns) and one for
// what it does when it is picked or, for a value, when left or right is held. some have a third that greys them out. MENU_ bits are the
// answer to the menu. the unit is always the one under the cursor (UnitAtCursor)

// what stands beside the name of an item is yellow with the cursor on it
static inline void draw_item_text(MenuItemProc *ITEM, s32 OFFSET, char *TEXT) {
  Gfx2DBeginDraw(5);
  Gfx2DSetTextPosition(ITEM->W.X + OFFSET, ITEM->W.Y);
  Gfx2DSetText(TEXT);
  Gfx2DSetScale(0.75f);
  Gfx2DEndDraw();
}

static inline void draw_beside_item(MenuItemProc *ITEM, s32 OFFSET, char *TEXT) {
  Gfx2DBeginDraw(5);
  Gfx2DSetTextPosition(ITEM->W.X + OFFSET, ITEM->W.Y);
  Gfx2DSetText(TEXT);
  Gfx2DSetScale(0.75f);
  if (ITEM->W.SELECTED != 0) {
    Gfx2DSetTopColor(0xFF, 0xFF, 0, 0xFF);
  }
  if (ITEM->W.STATE == MENU_ITEM_GREY) {
    Gfx2DSetTopColor(0, 0, 0, 0xFF);
  }
  Gfx2DEndDraw();
}

/* tu file DebugWeaponRankDraw */
/* tu file DebugSkillRowLabel */
/* tu file DebugSkillRowRemove */
/* tu file DebugSkillRowPick */
/* tu file DebugSkillRowDraw */
/* tu file DebugWriteToHdLabel */
/* tu file DebugWriteToHdPick */
/* tu file DebugSuspendSaveLabel */
/* tu file DebugSuspendSavePick */
/* tu file DebugCopyFileLabel */
/* tu file DebugCopyFilePick */
/* tu file DebugDeleteFileLabel */
/* tu file DebugDeleteFilePick */
/* tu file DebugSaveFileLabel */
/* tu file DebugSaveFilePick */
/* tu file DebugCheckFilesLabel */
/* tu file DebugCheckFilesPick */
/* tu file DebugDeleteAllFilesLabel */
/* tu file DebugDeleteAllFilesPick */
/* tu file DebugCardfileLabel */
/* tu file DebugCardfilePick */
/* tu file DebugMakeAllFilesLabel */
/* tu file DebugMakeAllFilesPick */
/* tu file DebugSuspendLabel */
/* tu file DebugSuspendPick */
/* tu file DebugSoundLabel */
/* tu file DebugSoundPick */
/* tu file DebugDisplayLabel */
/* tu file DebugDisplayPick */
/* tu file DebugVisualizeLabel */
/* tu file DebugVisualizePick */
/* tu file DebugEventLabel */
/* tu file DebugEventPick */
/* tu file DebugGameLabel */
/* tu file DebugGamePick */
/* tu file DebugSystemLabel */
/* tu file DebugSystemPick */
/* tu file DebugDebugConsoleLabel */
/* tu file DebugDebugConsolePick */
/* tu file DebugDebugConsoleState */
/* tu file DebugShowNoSkipLabel */
/* tu file DebugShowNoSkipPick */
/* tu file DebugShowNoSkipState */
/* tu file DebugCameraLabel */
/* tu file DebugCameraAdjust */
/* tu file DebugCameraPick */
/* tu file DebugGuideWindowLabel */
/* tu file DebugGuideWindowPick */
/* tu file DebugGuideWindowState */
/* tu file DebugBattleOffLabel */
/* tu file DebugBattleOffPick */
/* tu file DebugBattleOffState */
/* tu file DebugSoundTestLabel */
/* tu file DebugSoundTestPick */
/* tu file DebugSoundTestState */
/* tu file DebugSafeFrameLabel */
/* tu file DebugSafeFramePick */
/* tu file DebugSafeFrameState */
/* tu file DebugDebugInfoLabel */
/* tu file DebugDebugInfoPick */
/* tu file DebugDebugInfoState */
/* tu file DebugGpPerformanceLabel */
/* tu file DebugGpPerformancePick */
/* tu file DebugGpPerformanceState */
/* tu file DebugPrim2dLabel */
/* tu file DebugPrim2dPick */
/* tu file DebugPrim2dState */
/* tu file DebugPerformanceLabel */
/* tu file DebugPerformancePick */
/* tu file DebugPerformanceState */
/* tu file DebugProcessTreeLabel */
/* tu file DebugProcessTreePick */
/* tu file DebugProcessTreeState */
/* tu file DebugFreeCellsCheckLabel */
/* tu file DebugFreeCellsCheckPick */
/* tu file DebugSweepFilesLabel */
/* tu file DebugSweepFilesPick */
/* tu file DebugConnectToFioLabel */
/* tu file DebugConnectToFioPick */
/* tu file DebugIdentBaseLabel */
/* tu file DebugIdentBasePick */
/* tu file DebugAramUsageLabel */
/* tu file DebugAramUsagePick */
/* tu file DebugFileUsageLabel */
/* tu file DebugFileUsagePick */
/* tu file DebugMemoryUsageLabel */
/* tu file DebugMemoryUsagePick */
/* tu file DebugBondLabel */
/* tu file DebugBondPick */
/* tu file DebugLogWordLabel */
/* tu file DebugLogWordPick */
/* tu file DebugUnitListLabel */
/* tu file DebugUnitListPick */
/* tu file DebugRoofLabel */
/* tu file DebugRoofState */
/* tu file DebugRoofPick */
/* tu file DebugClearMapLabel */
/* tu file DebugClearMapPick */
/* tu file DebugTrickyTerrainLabel */
/* tu file DebugTrickyTerrainPick */
/* tu file DebugGameSettingsLabel */
/* tu file DebugGameSettingsPick */
/* tu file DebugConvoyLabel */
/* tu file DebugConvoyState */
/* tu file DebugConvoyPick */
/* tu file DebugBuildingLabel */
/* tu file DebugBuildingPick */
/* tu file DebugUnitLabel */
/* tu file DebugUnitState */
/* tu file DebugUnitPick */
/* tu file DebugPlaythroughsLabel */
/* tu file DebugPlaythroughsAdjust */
/* tu file DebugLevelUpLabel */
/* tu file DebugLevelUpAdjust */
/* tu file DebugRankLabel */
/* tu file DebugRankAdjust */
/* tu file DebugChapterLabel */
/* tu file DebugTotalLabel */
/* tu file DebugFundsLabel */
/* tu file DebugFundsAdjust */
/* tu file DebugBonusExpLabel */
/* tu file DebugBonusExpAdjust */
/* tu file DebugTurnLabel */
/* tu file DebugTurnAdjust */
/* tu file DebugArmyDraw */
#pragma push
/* tu file DebugWeaponRankDraw */
#pragma push
PORT_C_ENTRY void MenuItemDrawDefault(void *OBJECT, MenuProc *MENU, MenuItemProc *ITEM);

#ifdef PORT_GAME_SDK
PORT_C_BEGIN
int sprintf(char *, const char *, ...);
PORT_C_END
#endif

#pragma force_active on
PORT_C_ENTRY void DebugWeaponRankDraw(struct Item8029447C *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  char TEXT[8];
  u8 RANK;
  RANK = (s32)UnitGetWeaponRank(UnitAtCursor(), ITEM->W.SOURCE_INDEX);
  sprintf(TEXT, STR_NUMBER_AND_WORD, RANK, RankGetLetter(RANK));
  MenuItemDrawDefault(SELF, MENU, ITEM);
  draw_beside_item(ITEM, 64, TEXT);
}
#pragma pop

/* tu file DebugSkillRowLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugSkillRowLabel(void) {
  return STR_SK;
}
#pragma pop

/* tu file DebugSkillRowRemove */
#pragma push
#pragma use_lmw_stmw on

static inline SkillRef *skill_by_place(Unit802BB9C4 *UNIT, s32 PLACE) {
  s32 COUNT;
  s32 i;
  SkillRef *SKILL;
  COUNT = 0;
  for (i = 0; i < SKILL_COUNT; i++) {
    SKILL = (SkillRef *)SkillSetFind(UNIT->SKILLW, i);
    if (SKILL) {
      if (COUNT == PLACE) {
        return SKILL;
      }
      COUNT++;
    }
  }
  return NULL;
}

#pragma force_active on
// x takes the skill away
PORT_C_ENTRY s32 DebugSkillRowRemove(struct Item802944C8 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  Unit802BB9C4 *UNIT;
  SkillRef *SKILL;
  UNIT = UnitAtCursor();
  SKILL = skill_by_place(UnitAtCursor(), ITEM->W.SOURCE_INDEX);
  if (SKILL) {
    UnitClrSkill(UNIT->SKILLW, SKILL->id);
  }
  return 0;
}
#pragma pop

/* tu file DebugSkillRowPick */
#pragma push
#include "game/proto/menu.h"

#pragma use_lmw_stmw on
#pragma opt_loop_invariants off

static inline void *skill_of_unit(u8 PLACE) {
  Unit802BB9C4 *UNIT = UnitAtCursor();
  s32 COUNT = 0;
  s32 i;
  void *SKILL;
  for (i = 0; i < SKILL_COUNT; i++) {
    SKILL = SkillSetFind(UNIT->SKILLW, i);
    if (SKILL != NULL) {
      if (COUNT == PLACE) {
        return SKILL;
      }
      COUNT++;
    }
  }
  return NULL;
}

#pragma force_active on
// on an empty place, the menu for a new skill
PORT_C_ENTRY s32 DebugSkillRowPick(struct Item802944C8 *SELF, Proc802B0BB8 *MENU, MenuItemProc *ITEM) {
  UnitAtCursor();
  if (skill_of_unit(ITEM->W.SOURCE_INDEX) == NULL) {
    OPEN_OPTION_MENU(lbl_803758AC, MENU);
  }
  return 0;
}
#pragma pop

/* tu file DebugSkillRowDraw */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
PORT_C_ENTRY void DebugSkillRowDraw(struct Item802944C8 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  char TEXT[32];
  SkillRef *SKILL;
  u8 ID;
  u8 PLACE;
  PLACE = ITEM->W.SOURCE_INDEX;
  SKILL = skill_by_place(UnitAtCursor(), PLACE);
  if (SKILL != NULL) {
    ID = SKILL->id;
    sprintf(TEXT, STR_NUMBER_COLON_WORD, ID, SkillGetName(SKILL));
  } else {
    sprintf(TEXT, STR_EMPTY_WORD);
  }
  MenuItemDrawDefault(SELF, MENU, ITEM);
  draw_beside_item(ITEM, 56, TEXT);
}
#pragma pop

/* tu file DebugWriteToHdLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugWriteToHdLabel(void) {
  return STR_WRITE_TO_HD;
}
#pragma pop

/* tu file DebugWriteToHdPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugWriteToHdPick(void) {
  MCExportFile(0, 0);
  return 0;
}
#pragma pop

/* tu file DebugSuspendSaveLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugSuspendSaveLabel(void) {
  return STR_SUSPEND_SAVE;
}
#pragma pop

/* tu file DebugSuspendSavePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugSuspendSavePick(struct Item80294560 *SELF, Proc802B0BB8 *MENU, MenuItemProc *ITEM) {
  ProcStartBlocking(lbl_802943D4, MENU);
  return 0;
}
#pragma pop

/* tu file DebugCopyFileLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugCopyFileLabel(void) {
  return STR_COPY_FILE;
}
#pragma pop

/* tu file DebugCopyFilePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugCopyFilePick(struct Item802945AC *SELF, Proc802B0BB8 *MENU, MenuItemProc *ITEM) {
  ProcStartBlocking(lbl_802943A0, MENU);
  return 0;
}
#pragma pop

/* tu file DebugDeleteFileLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugDeleteFileLabel(void) {
  return STR_DELETE_FILE;
}
#pragma pop

/* tu file DebugDeleteFilePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugDeleteFilePick(struct Item802945F8 *SELF, Proc802B0BB8 *MENU, MenuItemProc *ITEM) {
  ProcStartBlocking(lbl_8029436C, MENU);
  return 0;
}
#pragma pop

/* tu file DebugSaveFileLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugSaveFileLabel(void) {
  return STR_SAVE_FILE;
}
#pragma pop

/* tu file DebugSaveFilePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugSaveFilePick(struct Item80294644 *SELF, Proc802B0BB8 *MENU, MenuItemProc *ITEM) {
  ProcStartBlocking(lbl_80294338, MENU);
  return 0;
}
#pragma pop

/* tu file DebugCheckFilesLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugCheckFilesLabel(void) {
  return STR_CHECK_FILES;
}
#pragma pop

/* tu file DebugCheckFilesPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugCheckFilesPick(struct Item80294690 *SELF, Proc802B0BB8 *MENU, MenuItemProc *ITEM) {
  ProcStartBlocking(lbl_80294320, MENU);
  return 0;
}
#pragma pop

/* tu file DebugDeleteAllFilesLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugDeleteAllFilesLabel(void) {
  return STR_DELETE_ALL_FILES;
}
#pragma pop

/* tu file DebugDeleteAllFilesPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugDeleteAllFilesPick(void) {
  CardDelete(&MEMORY_CARD);
  MCPrintResult();
  return 0;
}
#pragma pop

/* tu file DebugCardfileLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugCardfileLabel(void) {
  return STR_CARDFILE;
}
#pragma pop

/* tu file DebugCardfilePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugCardfilePick(struct Item80294728 *SELF, Proc802B0BB8 *MENU, MenuItemProc *ITEM) {
  ProcStartBlocking(lbl_80294300, MENU);
  return 0;
}
#pragma pop

/* tu file DebugMakeAllFilesLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugMakeAllFilesLabel(void) {
  return STR_MAKE_ALL_FILES;
}
#pragma pop

/* tu file DebugMakeAllFilesPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugMakeAllFilesPick(struct Item80294774 *SELF, Proc802B0BB8 *MENU, MenuItemProc *ITEM) {
  ProcStartBlocking(lbl_802942E8, MENU);
  return 0;
}
#pragma pop

/* tu file DebugSuspendLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugSuspendLabel(void) {
  return STR_SUSPEND;
}
#pragma pop

/* tu file DebugSuspendPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugSuspendPick(void) {
  MCMountNow();
  return 0;
}
#pragma pop

/* tu file DebugSoundLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugSoundLabel(void) {
  return STR_SOUND;
}
#pragma pop

/* tu file DebugSoundPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugSoundPick(struct Item8029480C *SELF, Proc802B0BB8 *MENU) {
  SoundTestOpen(MenuGetFirst(MENU)->PARENT);
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugDisplayLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugDisplayLabel(void) {
  return STR_DISPLAY_MENU;
}
#pragma pop

/* tu file DebugDisplayPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugDisplayPick(struct Item80294858 *SELF, Proc802B0BB8 *MENU) {
  OPEN_OPTION_MENU(lbl_80375A04, MENU);
  return 0;
}
#pragma pop

/* tu file DebugVisualizeLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugVisualizeLabel(void) {
  return STR_VISUALIZE_MENU;
}
#pragma pop

/* tu file DebugVisualizePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugVisualizePick(struct Item802948A4 *SELF, Proc802B0BB8 *MENU) {
  OPEN_OPTION_MENU(lbl_80375818, MENU);
  return 0;
}
#pragma pop

/* tu file DebugEventLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugEventLabel(void) {
  return STR_EVENT_MENU;
}
#pragma pop

/* tu file DebugEventPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugEventPick(struct Item802948F0 *SELF, Proc802B0BB8 *MENU) {
  OPEN_OPTION_MENU(lbl_80375844, MENU);
  return 0;
}
#pragma pop

/* tu file DebugGameLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugGameLabel(void) {
  return STR_GAME_MENU;
}
#pragma pop

/* tu file DebugGamePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugGamePick(struct Item8029493C *SELF, Proc802B0BB8 *MENU) {
  OPEN_OPTION_MENU(lbl_8037599C, MENU);
  return 0;
}
#pragma pop

/* tu file DebugSystemLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugSystemLabel(void) {
  return STR_SYSTEM_MENU;
}
#pragma pop

/* tu file DebugSystemPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugSystemPick(struct Item80294988 *SELF, Proc802B0BB8 *MENU) {
  OPEN_OPTION_MENU(lbl_803759C0, MENU);
  return 0;
}
#pragma pop

/* tu file DebugDebugConsoleLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugDebugConsoleLabel(void) {
  return STR_DEBUG_CONSOLE;
}
#pragma pop

/* tu file DebugDebugConsolePick */
#pragma push
// the switches of the menu: the console, what an event keeps from being skipped, the guide window, battles without a fight, and the
// windows of debug_overlays.c (the sounds, the safe area, the debug info, the gpu, the 2d layer, the times and the processes)
PORT_C_BEGIN
extern u8 lbl_803750C5;
PORT_C_END

// a switch that is off looks like an item that can't be picked
typedef enum { STATE_ON = MENU_ITEM_NORMAL, STATE_OFF = MENU_ITEM_GREY } State;

#pragma force_active on
PORT_C_ENTRY s32 DebugDebugConsolePick(struct Item802949D4 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  lbl_803750C5 ^= 1;
  ITEM->W.STATE = lbl_803750C5 ? STATE_ON : STATE_OFF;
  return 0;
}
#pragma pop

/* tu file DebugDebugConsoleState */
#pragma push
#pragma force_active on
PORT_C_ENTRY u8 DebugDebugConsoleState(void) {
  s32 STATE = MENU_ITEM_GREY;
  if (lbl_803750C5) {
    STATE = MENU_ITEM_NORMAL;
  }
  return STATE;
}
#pragma pop

/* tu file DebugShowNoSkipLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugShowNoSkipLabel(void) {
  return STR_SHOW_NO_SKIP;
}
#pragma pop

/* tu file DebugShowNoSkipPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugShowNoSkipPick(struct Item80294A20 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  lbl_803759D0 ^= 1;
  ITEM->W.STATE = lbl_803759D0 ? STATE_ON : STATE_OFF;
  return 0;
}
#pragma pop

/* tu file DebugShowNoSkipState */
#pragma push
#pragma force_active on
PORT_C_ENTRY u8 DebugShowNoSkipState(void) {
  s32 STATE = MENU_ITEM_GREY;
  if (lbl_803759D0) {
    STATE = MENU_ITEM_NORMAL;
  }
  return STATE;
}
#pragma pop

/* tu file DebugCameraLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugCameraLabel(void) {
  return MapCameraName();
}
#pragma pop

/* tu file DebugCameraAdjust */
#pragma push
#pragma cplusplus on
#include "game/proto/unit_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/item_functions_apart.h"
#include "game/proto/script_functions.h"
#include "game/proto/system_functions.h"

#ifdef __MWERKS__
#include "game/menu/menu_model.h"
#endif

extern "C" {
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugCameraAdjust(Item8028E4B4 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  s32 HELD;
  HELD = PLAYER_PAD->held;
  if (HELD & (PLAYER_PAD->prev ^ HELD) & (PAD_ANY_LEFT | PAD_ANY_RIGHT)) {
    return SELF->v9(MENU, ITEM);
  }
  return 0;
}
#pragma pop
}
#pragma pop

/* tu file DebugCameraPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugCameraPick(void) {
  MapCameraSwitch();
  return 0;
}
#pragma pop

/* tu file DebugGuideWindowLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugGuideWindowLabel(void) {
  return STR_GUIDE_WINDOW;
}
#pragma pop

/* tu file DebugGuideWindowPick */
#pragma push
PORT_C_BEGIN
extern u8 lbl_803750C4;
PORT_C_END

#pragma force_active on
PORT_C_ENTRY s32 DebugGuideWindowPick(struct Item80294AB8 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  lbl_803750C4 ^= 1;
  ITEM->W.STATE = lbl_803750C4 ? STATE_ON : STATE_OFF;
  if (lbl_803750C4) {
    CtrlInfoOpen((sptr)ProcFindByName(STR_E_BMAP_VISUALIZE));
  } else {
    CtrlInfoClose();
  }
  return 0;
}
#pragma pop

/* tu file DebugGuideWindowState */
#pragma push
#pragma force_active on
PORT_C_ENTRY u8 DebugGuideWindowState(void) {
  s32 STATE = MENU_ITEM_GREY;
  if (lbl_803750C4) {
    STATE = MENU_ITEM_NORMAL;
  }
  return STATE;
}
#pragma pop

/* tu file DebugBattleOffLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugBattleOffLabel(void) {
  return STR_BATTLE_OFF;
}
#pragma pop

/* tu file DebugBattleOffPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugBattleOffPick(struct Item80294B04 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  DEBUG_NO_BATTLES ^= 1;
  ITEM->W.STATE = DEBUG_NO_BATTLES ? STATE_ON : STATE_OFF;
  return 0;
}
#pragma pop

/* tu file DebugBattleOffState */
#pragma push
#pragma force_active on
PORT_C_ENTRY u8 DebugBattleOffState(void) {
  s32 STATE = MENU_ITEM_GREY;
  if (DEBUG_NO_BATTLES) {
    STATE = MENU_ITEM_NORMAL;
  }
  return STATE;
}
#pragma pop

/* tu file DebugSoundTestLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugSoundTestLabel(void) {
  return STR_SOUND_TEST;
}
#pragma pop

/* tu file DebugSoundTestPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugSoundTestPick(struct Item80294B50 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  DEBUG_SHOW_SOUNDS ^= 1;
  ITEM->W.STATE = DEBUG_SHOW_SOUNDS ? STATE_ON : STATE_OFF;
  return 0;
}
#pragma pop

/* tu file DebugSoundTestState */
#pragma push
#pragma force_active on
PORT_C_ENTRY u8 DebugSoundTestState(void) {
  s32 STATE = MENU_ITEM_GREY;
  if (DEBUG_SHOW_SOUNDS) {
    STATE = MENU_ITEM_NORMAL;
  }
  return STATE;
}
#pragma pop

/* tu file DebugSafeFrameLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugSafeFrameLabel(void) {
  return STR_SAFE_FRAME;
}
#pragma pop

/* tu file DebugSafeFramePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugSafeFramePick(struct Item80294B9C *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  DEBUG_SHOW_SAFE_FRAME ^= 1;
  ITEM->W.STATE = DEBUG_SHOW_SAFE_FRAME ? STATE_ON : STATE_OFF;
  return 0;
}
#pragma pop

/* tu file DebugSafeFrameState */
#pragma push
#pragma force_active on
PORT_C_ENTRY u8 DebugSafeFrameState(void) {
  s32 STATE = MENU_ITEM_GREY;
  if (DEBUG_SHOW_SAFE_FRAME) {
    STATE = MENU_ITEM_NORMAL;
  }
  return STATE;
}
#pragma pop

/* tu file DebugDebugInfoLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugDebugInfoLabel(void) {
  return STR_DEBUG_INFO;
}
#pragma pop

/* tu file DebugDebugInfoPick */
#pragma push
PORT_C_BEGIN
extern u8 lbl_803759CB;
PORT_C_END

#pragma force_active on
PORT_C_ENTRY s32 DebugDebugInfoPick(struct Item80294BE8 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  lbl_803759CB ^= 1;
  ITEM->W.STATE = lbl_803759CB ? STATE_ON : STATE_OFF;
  return 0;
}
#pragma pop

/* tu file DebugDebugInfoState */
#pragma push
#pragma force_active on
PORT_C_ENTRY u8 DebugDebugInfoState(void) {
  s32 STATE = MENU_ITEM_GREY;
  if (lbl_803759CB) {
    STATE = MENU_ITEM_NORMAL;
  }
  return STATE;
}
#pragma pop

/* tu file DebugGpPerformanceLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugGpPerformanceLabel(void) {
  return STR_GP_PERFORMANCE;
}
#pragma pop

/* tu file DebugGpPerformancePick */
#pragma push
#include "game/debug/debug_show_flags.h"

#pragma force_active on
PORT_C_ENTRY s32 DebugGpPerformancePick(struct Item80294C34 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  DEBUG_SHOW_GPU ^= 1;
  ITEM->W.STATE = DEBUG_SHOW_GPU ? STATE_ON : STATE_OFF;
  return 0;
}
#pragma pop

/* tu file DebugGpPerformanceState */
#pragma push
#pragma force_active on
PORT_C_ENTRY u8 DebugGpPerformanceState(void) {
  s32 STATE = MENU_ITEM_GREY;
  if (DEBUG_SHOW_GPU) {
    STATE = MENU_ITEM_NORMAL;
  }
  return STATE;
}
#pragma pop

/* tu file DebugPrim2dLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugPrim2dLabel(void) {
  return STR_PRIM2D;
}
#pragma pop

/* tu file DebugPrim2dPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugPrim2dPick(struct Item80294C80 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  DEBUG_SHOW_2D ^= 1;
  ITEM->W.STATE = DEBUG_SHOW_2D ? STATE_ON : STATE_OFF;
  return 0;
}
#pragma pop

/* tu file DebugPrim2dState */
#pragma push
#pragma force_active on
PORT_C_ENTRY u8 DebugPrim2dState(void) {
  s32 STATE = MENU_ITEM_GREY;
  if (DEBUG_SHOW_2D) {
    STATE = MENU_ITEM_NORMAL;
  }
  return STATE;
}
#pragma pop

/* tu file DebugPerformanceLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugPerformanceLabel(void) {
  return STR_PERFORMANCE;
}
#pragma pop

/* tu file DebugPerformancePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugPerformancePick(struct Item80294CCC *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  DEBUG_SHOW_TIMES ^= 1;
  ITEM->W.STATE = DEBUG_SHOW_TIMES ? STATE_ON : STATE_OFF;
  return 0;
}
#pragma pop

/* tu file DebugPerformanceState */
#pragma push
#pragma force_active on
PORT_C_ENTRY u8 DebugPerformanceState(void) {
  s32 STATE = MENU_ITEM_GREY;
  if (DEBUG_SHOW_TIMES) {
    STATE = MENU_ITEM_NORMAL;
  }
  return STATE;
}
#pragma pop

/* tu file DebugProcessTreeLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugProcessTreeLabel(void) {
  return STR_PROCESS_TREE;
}
#pragma pop

/* tu file DebugProcessTreePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugProcessTreePick(struct Item80294D18 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  DEBUG_SHOW_PROCESSES ^= 1;
  ITEM->W.STATE = DEBUG_SHOW_PROCESSES ? STATE_ON : STATE_OFF;
  return 0;
}
#pragma pop

/* tu file DebugProcessTreeState */
#pragma push
#pragma force_active on
PORT_C_ENTRY u8 DebugProcessTreeState(void) {
  s32 STATE = MENU_ITEM_GREY;
  if (DEBUG_SHOW_PROCESSES) {
    STATE = MENU_ITEM_NORMAL;
  }
  return STATE;
}
#pragma pop

/* tu file DebugFreeCellsCheckLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugFreeCellsCheckLabel(void) {
  return STR_FREE_CELLS_CHECK;
}
#pragma pop

/* tu file DebugFreeCellsCheckPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugFreeCellsCheckPick(void) {
  ArenaCheckFreeBlocks();
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugSweepFilesLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugSweepFilesLabel(void) {
  return STR_SWEEP_FILES;
}
#pragma pop

/* tu file DebugSweepFilesPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugSweepFilesPick(void) {
  CacheSweep();
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugConnectToFioLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugConnectToFioLabel(void) {
  return STR_CONNECT_TO_FIO;
}
#pragma pop

/* tu file DebugConnectToFioPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugConnectToFioPick(void) {
  ConsoleSetHidden(0);
  DebugPrint((const char *)STR_CONNECTING_TO_FIO);
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugIdentBaseLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugIdentBaseLabel(void) {
  return STR_IDENT_BASE;
}
#pragma pop

/* tu file DebugIdentBasePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugIdentBasePick(void) {
  ConsoleSetHidden(0);
  DebugPrint(STR_IDENT_BASE_TITLE);
  IdentBasePrint();
  DebugPrint(STR_TWO_LINES);
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugAramUsageLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugAramUsageLabel(void) {
  return STR_ARAM_USAGE;
}
#pragma pop

/* tu file DebugAramUsagePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugAramUsagePick(void) {
  ConsoleSetHidden(0);
  AramDump();
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugFileUsageLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugFileUsageLabel(void) {
  return STR_FILE_USAGE;
}
#pragma pop

/* tu file DebugFileUsagePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugFileUsagePick(void) {
  ConsoleSetHidden(0);
  DebugPrint(STR_FILE_USAGE_TITLE);
  CacheDump();
  DebugPrint(STR_TWO_LINES);
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugMemoryUsageLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugMemoryUsageLabel(void) {
  return STR_MEMORY_USAGE;
}
#pragma pop

/* tu file DebugMemoryUsagePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugMemoryUsagePick(void) {
  ConsoleSetHidden(0);
  vm_ArenaDump();
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugBondLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugBondLabel(void) {
  return STR_BOND;
}
#pragma pop

/* tu file DebugBondPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugBondPick(void) {
  ConsoleSetHidden(0);
  BondsPrint();
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugLogWordLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugLogWordLabel(void) {
  return STR_LOG_WORD;
}
#pragma pop

/* tu file DebugLogWordPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugLogWordPick(void) {
  BMLogPrint(lbl_8033A708.LOG);
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugUnitListLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugUnitListLabel(void) {
  return STR_UNIT_LIST;
}
#pragma pop

/* tu file DebugUnitListPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugUnitListPick(void) {
  vm_dump();
  return 0;
}
#pragma pop

/* tu file DebugRoofLabel */
#pragma push
#pragma opt_propagation off
#pragma force_active on
// the roof over the cursor
PORT_C_ENTRY char *DebugRoofLabel(void) {
  f32 Y;
  f32 X;
  void *BUILDING;
  Y = lbl_8033A708.CURSOR_Y;
  X = lbl_8033A708.CURSOR_X;
  BUILDING = MapFindBuilding((Obj8037554C *)MapGetCurrent(), X, Y, BUILDING_ROOF, BUILDING_GROUND);
  if (BUILDING != NULL && BuildIsOpen(BUILDING)) {
    return STR_CLOSE_ROOFS;
  }
  if (BUILDING != NULL && (u8)BuildIsClosed(BUILDING)) {
    return STR_OPEN_ROOFS;
  }
  return STR_NO_ROOF;
}
#pragma pop

/* tu file DebugRoofState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugRoofState(void) {
  f32 Y = lbl_8033A708.CURSOR_Y;
  f32 X = lbl_8033A708.CURSOR_X;
  void *BUILDING;
  BUILDING = MapFindBuilding((Obj8037554C *)MapGetCurrent(), X, Y, BUILDING_ROOF, BUILDING_GROUND);
  if (BUILDING != NULL && BuildIsOpen(BUILDING)) {
    return MENU_ITEM_NORMAL;
  }
  if (BUILDING != NULL && (u8)BuildIsClosed(BUILDING)) {
    return MENU_ITEM_NORMAL;
  }
  return MENU_ITEM_GREY;
}
#pragma pop

/* tu file DebugRoofPick */
#pragma push
#pragma opt_propagation off
#pragma force_active on
PORT_C_ENTRY s32 DebugRoofPick(struct Item8029505C *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  f32 Y;
  f32 X;
  Ent8037554C *BUILDING;
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
    return 0;
  }
  Y = lbl_8033A708.CURSOR_Y;
  X = lbl_8033A708.CURSOR_X;
  BUILDING = MapFindBuilding((Obj8037554C *)MapGetCurrent(), X, Y, BUILDING_ROOF, BUILDING_GROUND);
  if (BUILDING != NULL && BuildIsOpen(BUILDING)) {
    BuildAnimOpen(BUILDING, 0, 1);
  } else if (BUILDING != NULL && (u8)BuildIsClosed(BUILDING)) {
    BuildAnimOpen(BUILDING, 0, 0);
  }
  MapUpdateHeights((Hdr_80044618 *)MapGetCurrent(), 1);
  return 0;
}
#pragma pop

/* tu file DebugClearMapLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugClearMapLabel(void) {
  return STR_CLEAR_MAP;
}
#pragma pop

/* tu file DebugClearMapPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugClearMapPick(void) {
  BMapGoto(1);
  ProcEndByName(STR_E_BMAP_PLPH);
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugTrickyTerrainLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugTrickyTerrainLabel(void) {
  return STR_TRICKY_TERRAIN;
}
#pragma pop

/* tu file DebugTrickyTerrainPick */
#pragma push
PORT_C_ENTRY void MapObjectsPrint(EvList80335B58 *LIST);

#pragma force_active on
PORT_C_ENTRY s32 DebugTrickyTerrainPick(void) {
  ConsoleSetHidden(0);
  MapObjectsPrint(&MAP_OBJECTS);
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugGameSettingsLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugGameSettingsLabel(void) {
  return STR_GAME_SETTINGS;
}
#pragma pop

/* tu file DebugGameSettingsPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugGameSettingsPick(struct Item80295140 *SELF, Proc802B0BB8 *MENU) {
  OPEN_OPTION_MENU(lbl_8037596C, MENU);
  return 0;
}
#pragma pop

/* tu file DebugConvoyLabel */
#pragma push
PORT_C_BEGIN
extern char lbl_8031CA38[];
PORT_C_END

#pragma force_active on
PORT_C_ENTRY char *DebugConvoyLabel(void) {
  sprintf(lbl_8031CA38, STR_CONVOY, ConvoyGetCount(CONVOY_ITEMS));
  return lbl_8031CA38;
}
#pragma pop

/* tu file DebugConvoyState */
#pragma push
#pragma force_active on
PORT_C_ENTRY u8 DebugConvoyState(void) {
  s32 COUNT = ConvoyGetCount(CONVOY_ITEMS);
  s32 STATE = MENU_ITEM_GREY;
  if (COUNT) {
    STATE = MENU_ITEM_NORMAL;
  }
  return STATE;
}
#pragma pop

/* tu file DebugConvoyPick */
#pragma push
#ifdef __MWERKS__
void ConvoyPrint(void *);
#endif

#pragma force_active on
PORT_C_ENTRY s32 DebugConvoyPick(struct Item8029518C *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
    return 0;
  }
  ConvoyPrint(CONVOY_ITEMS);
  ConsoleSetHidden(0);
  return 0;
}
#pragma pop

/* tu file DebugBuildingLabel */
#pragma push
PORT_C_BEGIN
extern char lbl_8031CA18[];
PORT_C_END

#pragma force_active on
PORT_C_ENTRY char *DebugBuildingLabel(struct Item802951D8 *SELF, MenuItemProc *ITEM) {
  s8 Y;
  s8 X;
  Ent8037554C *BUILDING;
  Y = lbl_8033A708.GRID_Y;
  X = lbl_8033A708.GRID_X;
  BUILDING = MapGetBuilding((Obj8037554C *)MapGetCurrent(), X, Y);
  ITEM->W.STATE = MENU_ITEM_GREY;
  if (BUILDING == NULL) {
    return STR_BUILDING_NOTHING;
  }
  sprintf(lbl_8031CA18, STR_BUILDING, BUILDING->INFO->NAME);
  ITEM->W.STATE = MENU_ITEM_NORMAL;
  return lbl_8031CA18;
}
#pragma pop

/* tu file DebugBuildingPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugBuildingPick(struct Item802951D8 *SELF, Proc802B0BB8 *MENU, MenuItemProc *ITEM) {
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
    return 0;
  }
  OPEN_OPTION_MENU(lbl_80375938, MENU);
  return 0;
}
#pragma pop

/* tu file DebugUnitLabel */
#pragma push
PORT_C_BEGIN
extern char lbl_8031C9F8[];
PORT_C_END

#pragma force_active on
PORT_C_ENTRY char *DebugUnitLabel(void) {
  Unit802BB9C4 *UNIT = UnitAtCursor();
  if (UNIT == NULL) {
    return STR_UNIT_NOTHING;
  }
  sprintf(lbl_8031C9F8, STR_UNIT, PersonGetName(UNIT->PERSON));
  return lbl_8031C9F8;
}
#pragma pop

/* tu file DebugUnitState */
#pragma push
#pragma force_active on
PORT_C_ENTRY u8 DebugUnitState(void) {
  Unit802BB9C4 *UNIT = UnitAtCursor();
  s32 STATE = MENU_ITEM_GREY;
  if (UNIT != 0) {
    STATE = MENU_ITEM_NORMAL;
  }
  return STATE;
}
#pragma pop

/* tu file DebugUnitPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugUnitPick(struct Item80295224 *SELF, Proc802B0BB8 *MENU, MenuItemProc *ITEM) {
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
    return 0;
  }
  OPEN_OPTION_MENU(lbl_80375928, MENU);
  return 0;
}
#pragma pop

/* tu file DebugPlaythroughsLabel */
#pragma push
PORT_C_BEGIN
extern char lbl_8031C930[];
PORT_C_END

#pragma force_active on
// how often the game was finished, 1 to 31. it is kept as a list of the playthroughs
#define COUNT_PLAYTHROUGHS() (*(u8 (*)(void *))&SystemGetPlaythrough)(&SYSTEM_RECORD)

PORT_C_ENTRY char *DebugPlaythroughsLabel(void) {
  sprintf(lbl_8031C930, STR_PLAYTHROUGHS, COUNT_PLAYTHROUGHS());
  return lbl_8031C930;
}
#pragma pop

/* tu file DebugPlaythroughsAdjust */
#pragma push
#pragma opt_propagation off
#pragma force_active on
PORT_C_ENTRY s32 DebugPlaythroughsAdjust(void) {
  s32 STEP;
  s32 LAST;
  s32 i;

  STEP = 0;
  if (PLAYER_PAD->trig & PAD_ANY_LEFT) {
    STEP = -1;
    if (COUNT_PLAYTHROUGHS() == 1) return 0;
  }
  if (PLAYER_PAD->trig & PAD_ANY_RIGHT) {
    STEP = 1;
    if (COUNT_PLAYTHROUGHS() == 31) return 0;
  }
  if (STEP == 0) return 0;
  {
    s32 COUNT = COUNT_PLAYTHROUGHS();
    LAST = COUNT;
    LAST += STEP;
    LAST -= 1;
  }
  for (i = 0; i < 30; i++) {
    if (i < LAST) {
      SYSTEM_RECORD.FINISHED[i] = i + 1;
    } else {
      SYSTEM_RECORD.FINISHED[i] = 0;
    }
  }
  return 0;
}
#pragma pop

/* tu file DebugLevelUpLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugLevelUpLabel(void) {
  sprintf(lbl_8031C930, STR_LEVEL_UP, lbl_8033A708.OPT.F.FIXED_GROWTH ? STR_FRACTION : STR_RANDOM);
  return lbl_8031C930;
}
#pragma pop

/* tu file DebugLevelUpAdjust */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugLevelUpAdjust(void) {
  u32 HELD = PLAYER_PAD->held;
  if (HELD & (PLAYER_PAD->prev ^ HELD) & (PAD_ANY_LEFT | PAD_ANY_RIGHT)) {
    lbl_8033A708.OPT.F.FIXED_GROWTH ^= 1;
  }
  return 0;
}
#pragma pop

/* tu file DebugRankLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugRankLabel(void) {
  char *RANK;
  switch (lbl_8033A708.DIFFICULTY) {
  case 0:
    RANK = STR_NORMAL;
    break;
  case 1:
    RANK = STR_HARD;
    break;
  case 2:
    RANK = STR_MANIAC;
    break;
  case 3:
    RANK = STR_EASY;
    break;
  default:
    RANK = NULL;
    break;
  }
  sprintf(lbl_8031C930, STR_RANK, RANK);
  return lbl_8031C930;
}
#pragma pop

/* tu file DebugRankAdjust */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugRankAdjust(void) {
  u32 HELD = PLAYER_PAD->held;
  u32 PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
  u8 DIFFICULTY = lbl_8033A708.DIFFICULTY;
  if (PRESSED & PAD_ANY_LEFT) {
    DIFFICULTY--;
  }
  if (PRESSED & PAD_ANY_RIGHT) {
    DIFFICULTY++;
  }
  lbl_8033A708.DIFFICULTY = DIFFICULTY % 4;
  return 0;
}
#pragma pop

/* tu file DebugChapterLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugChapterLabel(void) {
  sprintf(lbl_8031C930, STR_CHAPTER, lbl_8033A708.CHAPTER, lbl_8033A708.NAME);
  return lbl_8031C930;
}
#pragma pop

/* tu file DebugTotalLabel */
#pragma push
#ifdef __MWERKS__
s32 BMGetWorth(Glb8033A708 *);
#endif

#pragma force_active on
PORT_C_ENTRY char *DebugTotalLabel(void) {
  sprintf(lbl_8031C930, STR_TOTAL, BMGetWorth(&lbl_8033A708));
  return lbl_8031C930;
}
#pragma pop

/* tu file DebugFundsLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugFundsLabel(void) {
  sprintf(lbl_8031C930, STR_FUNDS, lbl_8033A708.GOLD);
  return lbl_8031C930;
}
#pragma pop

/* tu file DebugFundsAdjust */
#pragma push
PORT_C_BEGIN
void BMSetMoney(void *p, s32 v);
PORT_C_END

#pragma force_active on
PORT_C_ENTRY s32 DebugFundsAdjust(void) {
  if (PLAYER_PAD->rep & PAD_ANY_LEFT) {
    BMSetMoney(&lbl_8033A708, lbl_8033A708.GOLD - 100);
  }
  if (PLAYER_PAD->rep & PAD_ANY_RIGHT) {
    BMSetMoney(&lbl_8033A708, lbl_8033A708.GOLD + 100);
  }
  return 0;
}
#pragma pop

/* tu file DebugBonusExpLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugBonusExpLabel(void) {
  sprintf(lbl_8031C930, STR_EVENT_POINTS, lbl_8033A708.BEXP);
  return lbl_8031C930;
}
#pragma pop

/* tu file DebugBonusExpAdjust */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugBonusExpAdjust(void) {
  if (PLAYER_PAD->rep & PAD_ANY_LEFT) {
    lbl_8033A708.BEXP -= 100;
  }
  if (PLAYER_PAD->rep & PAD_ANY_RIGHT) {
    lbl_8033A708.BEXP += 100;
  }
  return 0;
}
#pragma pop

/* tu file DebugTurnLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugTurnLabel(void) {
  sprintf(lbl_8031C930, STR_TURN, lbl_8033A708.TURN);
  return lbl_8031C930;
}
#pragma pop

/* tu file DebugTurnAdjust */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugTurnAdjust(void) {
  if (PLAYER_PAD->rep & PAD_ANY_LEFT) {
    lbl_8033A708.TURN--;
  }
  if (PLAYER_PAD->rep & PAD_ANY_RIGHT) {
    lbl_8033A708.TURN++;
  }
  return 0;
}
#pragma pop

/* tu file DebugArmyDraw */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" {
typedef struct { char *s[3]; } ThreeNames;
typedef struct { u8 c[3][3]; } ThreeColors;
}
#ifdef __MWERKS__
extern "C" {
typedef struct {
  u8 pad0[0x10];
  ThreeNames CONTROLLERS;
  u8 pad1[0xF8 - 0x1C];
  ThreeNames ARMIES;
  ThreeColors COLORS;
} ArmyTexts;
extern ArmyTexts lbl_80276828;
}
#endif

extern "C" {
#include "game/menu/item_menu_functions.h"

#pragma push
#pragma force_active on
struct Item802954D0;
// who plays an army, nobody, the player or the computer, in the colour of the army
void DebugArmyDraw(struct Item802954D0 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
#ifdef __MWERKS__
  ThreeNames ARMIES = lbl_80276828.ARMIES;
  ThreeColors COLORS = lbl_80276828.COLORS;
  ThreeNames CONTROLLERS = lbl_80276828.CONTROLLERS;
#else
  char **ARMIES = &lbl_802768D8.labels[18];
  u8 (*COLORS)[3] = lbl_802768D8.colors;
  char **CONTROLLERS = &lbl_80276828[4];
#endif
  s32 INDEX;
  Menu8028E500 *MODEL;

  INDEX = ITEM->W.SOURCE_INDEX;
#ifdef __MWERKS__
  sprintf(lbl_8031C930, STR_WORD_COLON_WORD, ARMIES.s[INDEX], CONTROLLERS.s[lbl_8033A708.CONTROLLERS[INDEX + 1]]);
#else
  sprintf(lbl_8031C930, STR_WORD_COLON_WORD, ARMIES[INDEX], CONTROLLERS[lbl_8033A708.CONTROLLERS[INDEX + 1]]);
#endif
  Gfx2DStateBegin();
  MODEL = MENU->W.MODEL;
  Gfx2DStateTransform(MENU->W.X, MENU->W.Y, MODEL->v25() - 2.0f, 1.0f);
  Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0x13);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(5);
  Gfx2DSetTextPosition(ITEM->W.X, ITEM->W.Y);
#ifdef __MWERKS__
  Gfx2DSetColor(COLORS.c[INDEX][0], COLORS.c[INDEX][1], COLORS.c[INDEX][2], 0xFF);
#else
  Gfx2DSetColor(COLORS[INDEX][0], COLORS[INDEX][1], COLORS[INDEX][2], 0xFF);
#endif
  Gfx2DSetText(lbl_8031C930);
  Gfx2DSetScale(0.75f);
  Gfx2DEndDraw();
}
#pragma pop
}
#pragma pop
#pragma pop

/* tu file DebugArmyAdjust */
#pragma push
#ifdef __MWERKS__
void BMSetArmyTanto(void *, u8, u8);
#endif

#pragma opt_lifetimes off
#pragma force_active on
PORT_C_ENTRY s32 DebugArmyAdjust(struct Item802954D0 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  s32 HELD = PLAYER_PAD->held;
  s32 ARMY = ITEM->W.SOURCE_INDEX + 1;
  u8 BEFORE = lbl_8033A708.CONTROLLERS[ARMY];
  s32 PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
  u8 CONTROLLER = BEFORE;
  if (PRESSED & PAD_ANY_LEFT) {
    CONTROLLER = BEFORE + 2;
  }
  if (PRESSED & PAD_ANY_RIGHT) {
    CONTROLLER = (u8)CONTROLLER + 1;
  }
  CONTROLLER = (u8)CONTROLLER % 3;
  BMSetArmyTanto(&lbl_8033A708, ARMY, CONTROLLER);
  return 0;
}
#pragma pop

/* tu file DebugArmyPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugArmyPick(void) {
  return 0;
}
#pragma pop

/* tu file DebugLastPoseLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugLastPoseLabel(void) {
  return STR_LAST_POSE;
}
#pragma pop

/* tu file DebugLastPoseState */
#pragma push
#pragma force_active on
// grey unless the building under the cursor can move
PORT_C_ENTRY s32 DebugLastPoseState(void) {
  s32 Y = lbl_8033A708.GRID_Y;
  s32 X = lbl_8033A708.GRID_X;
  Obj8037554C *MAP = (Obj8037554C *)MapGetCurrent();
  if (BuildHasAnim((u8 *)(MapGetBuilding(MAP, (s8)X, (s8)Y)))) {
    return MENU_ITEM_NORMAL;
  }
  return MENU_ITEM_GREY;
}
#pragma pop

/* tu file DebugLastPosePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugLastPosePick(void) {
  s32 Y = lbl_8033A708.GRID_Y;
  s32 X = lbl_8033A708.GRID_X;
  void *BUILDING = MapGetCurrent();
  BUILDING = MapGetBuilding((Obj8037554C *)BUILDING, (s8)X, (s8)Y);
  BuildAnimToEnd(BUILDING);
  return 0;
}
#pragma pop

/* tu file DebugFirstPoseLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugFirstPoseLabel(void) {
  return STR_FIRST_POSE;
}
#pragma pop

/* tu file DebugFirstPoseState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugFirstPoseState(void) {
  s32 Y = lbl_8033A708.GRID_Y;
  s32 X = lbl_8033A708.GRID_X;
  Obj8037554C *MAP = (Obj8037554C *)MapGetCurrent();
  if (BuildHasAnim((u8 *)(MapGetBuilding(MAP, (s8)X, (s8)Y)))) {
    return MENU_ITEM_NORMAL;
  }
  return MENU_ITEM_GREY;
}
#pragma pop

/* tu file DebugFirstPosePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugFirstPosePick(void) {
  s32 Y = lbl_8033A708.GRID_Y;
  s32 X = lbl_8033A708.GRID_X;
  void *BUILDING = MapGetCurrent();
  BUILDING = MapGetBuilding((Obj8037554C *)BUILDING, (s8)X, (s8)Y);
  BuildAnimToStart(BUILDING);
  return 0;
}
#pragma pop

/* tu file DebugGiveWeaponsLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugGiveWeaponsLabel(void) {
  return STR_GIVE_WEAPONS;
}
#pragma pop

/* tu file DebugGiveWeaponsPick */
#pragma push
#ifdef __MWERKS__
void UnitGiveInnateWeapon(Unit802BB9C4 *);
#else
#include "game/proto/person_get_yell_level.h"
#include "game/proto/unit_get_build.h"
#include "game/proto/unit_get_gauge.h"
#include "game/proto/unit_get_weight.h"
#endif

#pragma force_active on
// gives a laguz the weapon of its beast form
PORT_C_ENTRY s32 DebugGiveWeaponsPick(struct Item802955B4 *SELF, Proc802B0BB8 *MENU) {
  Unit802BB9C4 *UNIT;
  UNIT = UnitAtCursor();
  if (UNIT == NULL) {
    return MENU_SOUND_MISS;
  }
  if (!UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE)) {
    return MENU_SOUND_MISS;
  }
  UnitGiveInnateWeapon(UNIT);
  ReportOpen(STR_HERE_YOU_ARE, NULL, MenuGetFirst(MENU)->PARENT, 0);
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugFuneralLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugFuneralLabel(void) {
  return STR_FUNERAL;
}
#pragma pop

/* tu file DebugFuneralPick */
#pragma push
#include "game/proto/unit_action.h"
PORT_C_BEGIN
void UnitBury(Unit802BB9C4 *U);
PORT_C_END

#pragma force_active on
// the unit under the cursor dies. one of the player's gets the scene of a unit that falls in battle
PORT_C_ENTRY s32 DebugFuneralPick(void) {
  Proc802B0BB8 *PHASE;
  Unit802BB9C4 *UNIT;

  PHASE = ProcFindByName(STR_E_BMAP_PLPH);
  if (PHASE == NULL) {
    return MENU_SOUND_MISS;
  }
  ProcGoto(PHASE, 9);
  UnitInfoHide();
  UNIT = UnitAtCursor();
  MindPickUnit(&lbl_802F99A8, UNIT);
  MindEndAction(&lbl_802F99A8, 1);
  UnitSetHP(UNIT, 0);
  if (UNIT->GROUP->FACTION != FACTION_PLAYER) {
    UnitBury(UNIT);
    MapUpdateUnits(&lbl_802D49F8);
    return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
  }
  UnitBury(UNIT);
  BattleSetUpUnit(&lbl_8033AEAC, UNIT, -1);
  BattleBeginAction(&lbl_8033AEAC);
  DamageEffectOpen((void *)PHASE, 0);
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugXyLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugXyLabel(void) {
  return STR_XY;
}
#pragma pop

/* tu file DebugItemsLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugItemsLabel(void) {
  return STR_ITEMS;
}
#pragma pop

/* tu file DebugItemsPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugItemsPick(struct Item80295698 *SELF, Proc802B0BB8 *MENU) {
  OPEN_OPTION_MENU(lbl_803758F0, MENU);
  return 0;
}
#pragma pop

/* tu file DebugParametersLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugParametersLabel(void) {
  return STR_PARAMETERS;
}
#pragma pop

/* tu file DebugParametersPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugParametersPick(struct Item802956E4 *SELF, Proc802B0BB8 *MENU) {
  OPEN_OPTION_MENU(lbl_803758E0, MENU);
  return 0;
}
#pragma pop

/* tu file DebugJidLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugJidLabel(void) {
  return STR_JID;
}
#pragma pop

/* tu file DebugJidPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugJidPick(struct Item80295730 *SELF, Proc802B0BB8 *MENU) {
  OPEN_OPTION_MENU(lbl_803758D4, MENU);
  return 0;
}
#pragma pop

/* tu file DebugPidLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugPidLabel(void) {
  return STR_PID;
}
#pragma pop

/* tu file DebugPidPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugPidPick(struct Item8029577C *SELF, Proc802B0BB8 *MENU) {
  OPEN_OPTION_MENU(lbl_803758C4, MENU);
  return 0;
}
#pragma pop

/* tu file DebugSkillsLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugSkillsLabel(void) {
  return STR_SKILLS;
}
#pragma pop

/* tu file DebugSkillsPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugSkillsPick(struct Item802957C8 *SELF, Proc802B0BB8 *MENU) {
  OPEN_OPTION_MENU(lbl_803758B4, MENU);
  return 0;
}
#pragma pop

/* tu file DebugWeaponLevelLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugWeaponLevelLabel(void) {
  return STR_WEAPON_LEVEL;
}
#pragma pop

/* tu file DebugWeaponLevelPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugWeaponLevelPick(struct Item80295814 *SELF, Proc802B0BB8 *MENU) {
  OPEN_OPTION_MENU(lbl_803758A0, MENU);
  return 0;
}
#pragma pop

/* tu file DebugConditionsLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugConditionsLabel(void) {
  return STR_CONDITIONS;
}
#pragma pop

/* tu file DebugConditionsPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugConditionsPick(struct Item80295860 *SELF, Proc802B0BB8 *MENU) {
  OPEN_OPTION_MENU(lbl_80375898, MENU);
  return 0;
}
#pragma pop

/* tu file DebugEditSupportLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugEditSupportLabel(void) {
  return STR_EDIT_SUPPORT;
}
#pragma pop

/* tu file DebugEditSupportPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugEditSupportPick(struct Item802958AC *SELF, Proc802B0BB8 *MENU, MenuItemProc *ITEM) {
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
    return MENU_SOUND_MISS;
  }
  OPEN_OPTION_MENU(lbl_80375850, MENU);
  return 0;
}
#pragma pop

/* tu file DebugEditSupportState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugEditSupportState(void) {
  return PORT_PTR(Unit802BB9C4SupportTable, (UnitAtCursor())->PERSON->SUPPORTS) == 0 ? MENU_ITEM_GREY : MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file DebugGeneralDopingLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugGeneralDopingLabel(void) {
  return STR_GENERAL_DOPING;
}
#pragma pop

/* tu file DebugGeneralDopingPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugGeneralDopingPick(void) {
  UnitMaxGains(UnitAtCursor());
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugItemDraw */
#pragma push
// the place of this number in the pool
static void tu_pool_number(f32 *F) { *F = 100.0f; }
#pragma force_active on

static inline u8 max_uses(ItemSlot *SLOT) {
  if (SLOT->ITEM != NULL) return SLOT->ITEM->COMBAT[ITEM_MAX_USES];
  return 0;
}

// an item with its uses
PORT_C_ENTRY void DebugItemDraw(struct Item8028E4B4 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  ItemSlot *SLOT;
  SLOT = UnitGetItemChecked(UnitAtCursor(), ITEM->W.SOURCE_INDEX);
  if (SLOT == NULL || SLOT->ITEM == NULL) return;
  sprintf(lbl_8031C930, STR_WORD, ItemSlotGetName(SLOT));
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-2.0f);
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
  draw_item_text(ITEM, 0, lbl_8031C930);
  sprintf(lbl_8031C930, STR_TWO_NUMBERS, SLOT->USES, max_uses(SLOT));
  draw_item_text(ITEM, 120, lbl_8031C930);
}
#pragma pop

/* tu file DebugItemAdjust */
#pragma push
#include "game/item/item_slot.h"

static inline s32 max_uses_word(ItemSlot *SLOT) {
  if (SLOT->ITEM != NULL) return SLOT->ITEM->COMBAT[ITEM_MAX_USES];
  return 0;
}

#pragma force_active on
// left and right: another item, or with x held its uses. the claws and beaks of laguz are left out
PORT_C_ENTRY s32 DebugItemAdjust(struct Item8028E4B4 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  s32 KEYS;
  ItemSlot *SLOT;
  s16 INDEX;
  s32 USES;
  s32 MAXIMUM;
  KEYS = PLAYER_PAD->rep;
  if (!(KEYS & (PAD_ANY_LEFT | PAD_ANY_RIGHT))) return 0;
  SLOT = UnitGetItemChecked(UnitAtCursor(), ITEM->W.SOURCE_INDEX);
  if (SLOT == NULL || SLOT->ITEM == NULL) return 0;
  if (PLAYER_PAD->held & PAD_KEY_X) {
    { u8 LIMIT = max_uses_word(SLOT); MAXIMUM = LIMIT; }
    USES = SLOT->USES;
    if (KEYS & PAD_ANY_LEFT) USES--;
    if (KEYS & PAD_ANY_RIGHT) USES++;
    if (USES > MAXIMUM) USES = MAXIMUM;
    if (USES < 1) USES = 1;
    ItemSlotSetUses(SLOT, USES);
    return 0;
  }
  INDEX = SLOT->ITEM->uidx;
  if (KEYS & PAD_ANY_LEFT) {
    do {
      if (INDEX == 1) break;
      INDEX--;
    } while (((ItemRec *)ItemGetByIndex(INDEX))->TYPE == ITEM_KIND_FANG);
  }
  if (KEYS & PAD_ANY_RIGHT) {
    do {
      if (INDEX < lbl_80375480 - 1) INDEX++; else INDEX = 1;
    } while (((ItemRec *)ItemGetByIndex(INDEX))->TYPE == ITEM_KIND_FANG);
  }
  ItemSlotClear(SLOT);
  if (INDEX > lbl_80375480) INDEX = lbl_80375480;
  if (INDEX < 1) INDEX = 1;
  ItemSlotSetItem(SLOT, ItemGetByIndex(INDEX));
  return 0;
}
#pragma pop

/* tu file DebugParameterLabel */
#pragma push
#ifdef __MWERKS__
typedef struct {
  s32 v[18];
} ParameterLabels;

PORT_C_BEGIN
extern ParameterLabels lbl_802768D8;
PORT_C_END

#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugParameterLabel(struct Item802959DC *SELF, MenuItemProc *ITEM) {
  ParameterLabels LABELS = lbl_802768D8;
  return LABELS.v[ITEM->W.SOURCE_INDEX];
}
#else
PORT_C_ENTRY char *DebugParameterLabel(struct Item802959DC *SELF, MenuItemProc *ITEM) {
  (void)SELF;
  return lbl_802768D8.labels[ITEM->W.SOURCE_INDEX];
}
#endif
#pragma pop
#pragma pop

/* tu file DebugParameterAdjust */
#pragma push
/* tu file DebugParameterAdjust */
#pragma push
#ifdef __MWERKS__
s8 UnitGetGauge(Unit802BB9C4 *arg0);
// the native stat table reads the result as a byte
#define STAT_80038880(UNIT) (*(s8 (*)(void *))&UnitGetTaunt)(UNIT)
#else
PORT_C_BEGIN
u8 UnitGetGauge(Unit802BB9C4 *arg0);
PORT_C_END
#define STAT_80038880(UNIT) UnitGetTaunt(UNIT)
#endif
PORT_C_BEGIN
void UnitLimitStats(Unit802BB9C4 *U);
u8 UnitGetExpRoom(Unit802BB9C4 *u);
s8 UnitGetBaseMaxHP(Unit802BB9C4 *u);
s8 UnitGetBaseStr(Unit802BB9C4 *u);
s8 UnitGetBaseMpow(Unit802BB9C4 *u);
s8 UnitGetBaseTech(Unit802BB9C4 *u);
s8 UnitGetBaseQuick(Unit802BB9C4 *u);
s8 UnitGetBaseLuck(Unit802BB9C4 *arg0);
s8 UnitGetBaseDef(Unit802BB9C4 *u);
s8 UnitGetBaseMdef(Unit802BB9C4 *u);
s8 UnitGetBuild(Unit802BB9C4 *u);
s8 UnitGetMove(Unit802BB9C4 *u);
s8 UnitGetWeight(Unit802BB9C4 *u);
PORT_C_END

#pragma force_active on
// the rows of the menu "Parameters", lbl_802768D8 has their labels. hate is what provoke and shade make of the unit for the enemy, and bio
// how its day is
enum ParameterRow {
  ROW_LEVEL,
  ROW_EXPERIENCE,
  ROW_MAX_HP,
  ROW_HP,
  ROW_STRENGTH,
  ROW_MAGIC,
  ROW_SKILL,
  ROW_SPEED,
  ROW_LUCK,
  ROW_DEFENSE,
  ROW_RESISTANCE,
  ROW_BUILD,
  ROW_MOVE,
  ROW_GAUGE,
  ROW_HATE,
  ROW_BATTLES,
  ROW_BIO,
  ROW_WEIGHT
};

// left and right change a value of the unit. the stats are changed by what the unit gained, and their row shows them with everything on
// top
PORT_C_ENTRY s32 DebugParameterAdjust(struct Item802959DC *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  s32 KEYS;
  Unit802BB9C4 *UNIT;
  s32 VALUE;
  u8 ROW;
  u8 ROW_AGAIN;

  UNIT = UnitAtCursor();
  VALUE = 0;
  if ((ITEM->W.SOURCE_INDEX == ROW_EXPERIENCE) && (UnitGetExpRoom(UNIT) == 0)) {
    return 0;
  }
  ROW = ITEM->W.SOURCE_INDEX;
  switch (ROW) {
  case ROW_LEVEL:
    VALUE = UNIT->SLEVEL;
    break;
  case ROW_EXPERIENCE:
    VALUE = UnitGetExp(UNIT);
    break;
  case ROW_MAX_HP:
    VALUE = UNIT->SGAINS[STAT_HP];
    break;
  case ROW_HP:
    VALUE = UNIT->HP;
    break;
  case ROW_STRENGTH:
    VALUE = UNIT->SGAINS[STAT_STRENGTH];
    break;
  case ROW_MAGIC:
    VALUE = UNIT->SGAINS[STAT_MAGIC];
    break;
  case ROW_SKILL:
    VALUE = UNIT->SGAINS[STAT_SKILL];
    break;
  case ROW_SPEED:
    VALUE = UNIT->SGAINS[STAT_SPEED];
    break;
  case ROW_LUCK:
    VALUE = UNIT->SGAINS[STAT_LUCK];
    break;
  case ROW_DEFENSE:
    VALUE = UNIT->SGAINS[STAT_DEFENSE];
    break;
  case ROW_RESISTANCE:
    VALUE = UNIT->SGAINS[STAT_RESISTANCE];
    break;
  case ROW_BUILD:
    VALUE = UNIT->BUILD_GAIN;
    break;
  case ROW_MOVE:
    VALUE = UNIT->MOVE_GAIN;
    break;
  case ROW_GAUGE:
    VALUE = UnitGetGauge(UNIT);
    break;
  case ROW_HATE:
    VALUE = STAT_80038880(UNIT);
    break;
  case ROW_BATTLES:
    VALUE = UNIT->F228.URHYTHM;
    break;
  case ROW_WEIGHT:
    VALUE = UnitGetWeight(UNIT);
    break;
  }
  KEYS = PLAYER_PAD->rep;
  if (KEYS & PAD_ANY_LEFT) {
    VALUE -= 1;
  }
  if (KEYS & PAD_ANY_RIGHT) {
    VALUE += 1;
  }
  ROW_AGAIN = ITEM->W.SOURCE_INDEX;
  switch (ROW_AGAIN) {
  case ROW_LEVEL:
    if (VALUE > LEVEL_CAP) {
      VALUE = LEVEL_CAP;
    }
    if (VALUE < 1) {
      VALUE = 1;
    }
    UNIT->LEVEL = (u8) VALUE;
    break;
  case ROW_EXPERIENCE:
    if (VALUE > 99) {
      VALUE = 99;
    }
    if (VALUE < 0) {
      VALUE = 0;
    }
    UNIT->EXP = (u8)VALUE;
    break;
  case ROW_MAX_HP:
    if (VALUE < 1) {
      VALUE = 1;
    }
    UNIT->GAINS[STAT_HP] = (u8) VALUE;
    break;
  case ROW_HP:
    if (VALUE < 1) {
      VALUE = 1;
    }
    UNIT->HP = (u8) VALUE;
    break;
  case ROW_STRENGTH:
    if (VALUE < 0) {
      VALUE = 0;
    }
    UNIT->GAINS[STAT_STRENGTH] = (u8) VALUE;
    break;
  case ROW_MAGIC:
    if (VALUE < 0) {
      VALUE = 0;
    }
    UNIT->GAINS[STAT_MAGIC] = (u8) VALUE;
    break;
  case ROW_SKILL:
    if (VALUE < 0) {
      VALUE = 0;
    }
    UNIT->GAINS[STAT_SKILL] = (u8) VALUE;
    break;
  case ROW_SPEED:
    if (VALUE < 0) {
      VALUE = 0;
    }
    UNIT->GAINS[STAT_SPEED] = (u8) VALUE;
    break;
  case ROW_LUCK:
    if (VALUE < 0) {
      VALUE = 0;
    }
    UNIT->GAINS[STAT_LUCK] = (u8) VALUE;
    break;
  case ROW_DEFENSE:
    if (VALUE < 0) {
      VALUE = 0;
    }
    UNIT->GAINS[STAT_DEFENSE] = (u8) VALUE;
    break;
  case ROW_RESISTANCE:
    if (VALUE < 0) {
      VALUE = 0;
    }
    UNIT->GAINS[STAT_RESISTANCE] = (u8) VALUE;
    break;
  case ROW_BUILD:
    if (VALUE < 0) {
      VALUE = 0;
    }
    UNIT->UBUILD_GAIN = (u8) VALUE;
    break;
  case ROW_MOVE:
    if (VALUE < 0) {
      VALUE = 0;
    }
    UNIT->UMOVE_GAIN = (u8) VALUE;
    break;
  case ROW_GAUGE:
    if (VALUE < 0) {
      VALUE = 0;
    }
    if (VALUE > TRANSFORM_FULL) {
      VALUE = TRANSFORM_FULL;
    }
    UNIT->GAUGE = (u8)VALUE;
    break;
  case ROW_HATE:
    if (VALUE < 0) {
      VALUE = 0;
    }
    if (VALUE > 100) {
      VALUE = 100;
    }
    UNIT->B19D = (u8)VALUE;
    break;
  case ROW_BATTLES:
    UNIT->F228.URHYTHM = (u16) VALUE;
    break;
  case ROW_WEIGHT:
    if (VALUE > 99) {
      VALUE = 99;
    }
    if (VALUE < 0) {
      VALUE = 0;
    }
    UNIT->PERSON->WEIGHT = (s8) (VALUE - UNIT->CLASS->WEIGHT);
    break;
  }
  UnitLimitStats(UNIT);
  return 0;
}
#pragma pop

/* tu file DebugParameterDraw */
#pragma push
#pragma force_active on
PORT_C_ENTRY void DebugParameterDraw(struct Item802959DC *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  char TEXT[8];
  Unit802BB9C4 *UNIT;
  s32 VALUE;

  UNIT = UnitAtCursor();
  VALUE = 0;
  switch (ITEM->W.SOURCE_INDEX) {
  case ROW_LEVEL:
    VALUE = UNIT->SLEVEL;
    break;
  case ROW_EXPERIENCE:
    VALUE = UnitGetExp(UNIT);
    break;
  case ROW_MAX_HP:
    VALUE = UnitGetBaseMaxHP(UNIT);
    break;
  case ROW_HP:
    VALUE = UNIT->HP;
    break;
  case ROW_STRENGTH:
    VALUE = UnitGetBaseStr(UNIT);
    break;
  case ROW_MAGIC:
    VALUE = UnitGetBaseMpow(UNIT);
    break;
  case ROW_SKILL:
    VALUE = UnitGetBaseTech(UNIT);
    break;
  case ROW_SPEED:
    VALUE = UnitGetBaseQuick(UNIT);
    break;
  case ROW_LUCK:
    VALUE = UnitGetBaseLuck(UNIT);
    break;
  case ROW_DEFENSE:
    VALUE = UnitGetBaseDef(UNIT);
    break;
  case ROW_RESISTANCE:
    VALUE = UnitGetBaseMdef(UNIT);
    break;
  case ROW_BUILD:
    VALUE = UnitGetBuild(UNIT);
    break;
  case ROW_MOVE:
    VALUE = UnitGetMove(UNIT);
    break;
  case ROW_GAUGE:
    VALUE = UnitGetGauge(UNIT);
    break;
  case ROW_HATE:
    VALUE = STAT_80038880(UNIT);
    break;
  case ROW_BATTLES:
    VALUE = UNIT->F228.URHYTHM;
    break;
  case ROW_BIO:
    VALUE = 100.0f * UnitGetRhythm(UNIT, -1);
    break;
  case ROW_WEIGHT:
    VALUE = UnitGetWeight(UNIT);
    break;
  }
  sprintf(TEXT, STR_NUMBER_3, VALUE);
  MenuItemDrawDefault(SELF, MENU, ITEM);
  draw_beside_item(ITEM, 80, TEXT);
}
#pragma pop

/* tu file DebugClassInit */
/* tu file DebugClassLabel */
/* tu file DebugClassAdjust */
/* tu file DebugClassPick */
/* tu file DebugPersonInit */
/* tu file DebugPersonLabel */
/* tu file DebugPersonAdjust */
/* tu file DebugPersonPick */
/* tu file DebugNewSkillLabel */
/* tu file DebugNewSkillAdjust */
/* tu file DebugNewSkillPick */
/* tu file DebugEmptyLabel */
/* tu file DebugEmptyPick */
/* tu file DebugConditionLabel */
/* tu file DebugConditionAdjust */
/* tu file DebugConditionDraw */
/* tu file DebugSupportMenuDepth */
/* tu file DebugSupportMenuWidth */
/* tu file DebugSupportState */
/* tu file DebugSupportDraw */
/* tu file DebugSupportAdjust */
/* tu file DebugSupportPick */
/* tu file DebugCategoryMenuDepth */
/* tu file DebugMessagesLabel */
/* tu file DebugMessagesPick */
/* tu file DebugScriptDemoLabel */
/* tu file DebugScriptDemoPick */
/* tu file DebugRegisteredFunctionsLabel */
/* tu file DebugRegisteredFunctionsPick */
/* tu file DebugEditFlagsLabel */
/* tu file DebugEditFlagsPick */
/* tu file DebugFlagPageKeys */
/* tu file DebugFlagPick */
/* tu file DebugFlagDraw */
/* tu file DebugFlagPageLabel */
/* tu file DebugFlagPageAdjust */
/* tu file DebugSettingsMenuDepth */
/* tu file DebugMovieLabel */
/* tu file DebugMoviePick */
/* tu file DebugChildFacesLabel */
/* tu file DebugChildFacesPick */
/* tu file DebugViAdjustmentLabel */
/* tu file DebugViAdjustmentPick */
/* tu file DebugTallScreenLabel */
/* tu file DebugTallScreenPick */
/* tu file DebugDialogBackgroundLabel */
/* tu file DebugDialogBackgroundPick */
/* tu file DebugControllerLabel */
/* tu file DebugControllerPick */
/* tu file DebugSkillIconsLabel */
/* tu file DebugSkillIconsPick */
/* tu file DebugIconsLabel */
/* tu file DebugIconsPick */
/* tu file DebugMoviesOpen */
/* tu file DebugMoviesClose */
/* tu file DebugMenuDepth */
#pragma push
/* tu file DebugClassInit */
#pragma push
// without peephole off the restore of r31 moves above the load of the return address
#pragma peephole off

#pragma force_active on
#ifdef __MWERKS__
typedef struct Index800A4228 {
  u8 PAD0[4];
  union { s16 f4; u16 F4; };
} Index800A4228;

PORT_LAYOUT(Index800A4228Layout, PORT_OFFSET(Index800A4228, f4) == 4)
#else
typedef OptionIndexedItem Index800A4228;
#endif

PORT_C_ENTRY s32 DebugClassInit(struct Item80295B00 *SELF) {
  ((Index800A4228 *)SELF)->F4 = (UnitAtCursor())->CLASS->INDEX;
  return 0;
}
#pragma pop

/* tu file DebugClassLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugClassLabel(struct Item80295B00 *SELF) {
  s32 *CLASS = (s32 *)JobGetByIndex(((Index800A4228 *)SELF)->f4);
  sprintf(lbl_8031C930, STR_NUMBER_AND_TWO_WORDS, ((Index800A4228 *)SELF)->f4, ClassGetName(CLASS), ((Unit802BB9C4Class *)CLASS)->JID);
  return lbl_8031C930;
}
#pragma pop

/* tu file DebugClassAdjust */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugClassAdjust(struct Item80295B00 *SELF) {
  s32 MAX = lbl_80375478;

  if (PLAYER_PAD->rep & PAD_ANY_LEFT) {
    if (((Index800A4228 *)SELF)->f4 == 1) {
      ((Index800A4228 *)SELF)->f4 = MAX;
    } else {
      ((Index800A4228 *)SELF)->f4--;
    }
  }
  if (PLAYER_PAD->rep & PAD_ANY_RIGHT) {
    if (((Index800A4228 *)SELF)->f4 == MAX) {
      ((Index800A4228 *)SELF)->f4 = 1;
    } else {
      ((Index800A4228 *)SELF)->f4++;
    }
  }
  return 0;
}
#pragma pop

/* tu file DebugClassPick */
#pragma push
#ifdef __MWERKS__
void UnitSetPersonOrClass(void *arg0, void *arg1, void *arg2);
#else
PORT_C_ENTRY void UnitSetPersonOrClass(Unit802BB9C4 *UNIT, Unit802BB9C4Person *PERSON, Unit802BB9C4Class *CLASS);
#endif

#pragma force_active on
PORT_C_ENTRY s32 DebugClassPick(struct Item80295B00 *SELF) {
  Unit802BB9C4 *UNIT = UnitAtCursor();
  sptr CLASS = JobGetByIndex(((Index800A4228 *)SELF)->f4);
  UnitSetPersonOrClass(UNIT, NULL, (Unit802BB9C4Class *)CLASS);
  return 0;
}
#pragma pop

/* tu file DebugPersonInit */
#pragma push
// without peephole off the restore of r31 moves above the load of the return address
#pragma peephole off

#pragma force_active on
PORT_C_ENTRY s32 DebugPersonInit(struct Item80295B4C *SELF) {
  ((Index800A4228 *)SELF)->F4 = (UnitAtCursor())->PERSON->INDEX;
  return 0;
}
#pragma pop

/* tu file DebugPersonLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugPersonLabel(struct Item80295B4C *SELF) {
  Unit802BB9C4Person *PERSON = PersonGetByIndex(((Index800A4228 *)SELF)->f4);
  sprintf(lbl_8031C930, STR_NUMBER_AND_TWO_WORDS, ((Index800A4228 *)SELF)->f4, PersonGetName(PERSON), PERSON->PID);
  return lbl_8031C930;
}
#pragma pop

/* tu file DebugPersonAdjust */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugPersonAdjust(struct Item80295B4C *SELF) {
  s32 MAX = lbl_80375470;

  if (PLAYER_PAD->rep & PAD_ANY_LEFT) {
    if (((Index800A4228 *)SELF)->f4 == 1) {
      ((Index800A4228 *)SELF)->f4 = MAX;
    } else {
      ((Index800A4228 *)SELF)->f4--;
    }
  }
  if (PLAYER_PAD->rep & PAD_ANY_RIGHT) {
    if (((Index800A4228 *)SELF)->f4 == MAX) {
      ((Index800A4228 *)SELF)->f4 = 1;
    } else {
      ((Index800A4228 *)SELF)->f4++;
    }
  }
  return 0;
}
#pragma pop

/* tu file DebugPersonPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugPersonPick(struct Item80295B4C *SELF) {
  Unit802BB9C4 *UNIT = UnitAtCursor();
  Unit802BB9C4Person *PERSON = PersonGetByIndex(((Index800A4228 *)SELF)->f4);
  UnitSetPersonOrClass(UNIT, PERSON, NULL);
  return 0;
}
#pragma pop

/* tu file DebugNewSkillLabel */
#pragma push
PORT_C_BEGIN
extern u8 lbl_803750A8;
PORT_C_END

#pragma force_active on
PORT_C_ENTRY char *DebugNewSkillLabel(void) {
  Tbl80375488 *SKILL = (Tbl80375488 *)SkillGet(lbl_803750A8);
  u8 ID = SKILL->ID;
  sprintf(lbl_8031C930, STR_NUMBER_COLON_WORD, ID, SkillGetName(SKILL));
  return lbl_8031C930;
}
#pragma pop

/* tu file DebugNewSkillAdjust */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugNewSkillAdjust(void) {
  if (PLAYER_PAD->trig & PAD_ANY_LEFT) {
    if (lbl_803750A8 == 0) {
      lbl_803750A8 = SKILL_COUNT - 1;
    } else {
      lbl_803750A8 -= 1;
    }
  }
  if (PLAYER_PAD->trig & PAD_ANY_RIGHT) {
    if (lbl_803750A8 == SKILL_COUNT - 1) {
      lbl_803750A8 = 0;
    } else {
      lbl_803750A8 += 1;
    }
  }
  return 0;
}
#pragma pop

/* tu file DebugNewSkillPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugNewSkillPick(void) {
  Unit802BB9C4 *UNIT;
  UNIT = UnitAtCursor();
  SkillGet(lbl_803750A8);
  if (UnitTstSkill(UNIT->SKILLS, lbl_803750A8) == 0) {
    SkillSetAdd((u32 *)UNIT->SKILLS, lbl_803750A8);
  }
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugEmptyLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugEmptyLabel(void) {
  return STR_EMPTY;
}
#pragma pop

/* tu file DebugEmptyPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugEmptyPick(void) {
  return MENU_SOUND_MISS;
}
#pragma pop

/* tu file DebugConditionLabel */
#pragma push
PORT_C_BEGIN
#include "game/proto/event_functions.h"
#include "game/proto/skill_set_find.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
PORT_C_END

#pragma force_active on
PORT_C_ENTRY const char *DebugConditionLabel(void *SELF, MenuItemProc *ITEM) {
  return UnitStateGetName(ITEM->W.SOURCE_INDEX);
}
#pragma pop

/* tu file DebugConditionAdjust */
#pragma push
#pragma use_lmw_stmw on
PORT_C_BEGIN
void UnitStatesSetTurns(Unit802BB9C4Status *STATUS, s32 INDEX, s32 VALUE);
s32 UnitStatesGetTurns(Unit802BB9C4Status *STATUS, s32 INDEX);
PORT_C_END

#pragma force_active on
// how many turns a state still lasts, up to the limit in lbl_80276898
PORT_C_ENTRY s32 DebugConditionAdjust(struct Item80295C30 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  Unit802BB9C4 *UNIT;
  s32 STATE;
  s32 TURNS;
  s32 KEYS;
  UNIT = UnitAtCursor();
  STATE = ITEM->W.SOURCE_INDEX;
  TURNS = UnitStatesGetTurns(&UNIT->ST, STATE);
  KEYS = PLAYER_PAD->trig;
  if ((KEYS & PAD_ANY_LEFT) && TURNS != 0) {
    TURNS--;
  }
  if (KEYS & PAD_ANY_RIGHT) {
    SupportOrder80276898 LIMITS;
    TURNS++;
    LIMITS = lbl_80276898;
    if (TURNS > LIMITS.v[STATE]) {
      TURNS = LIMITS.v[STATE];
    }
  }
  UnitStatesSetTurns(&UNIT->ST, STATE, TURNS);
  return 0;
}
#pragma pop

/* tu file DebugConditionDraw */
#pragma push
#pragma force_active on
PORT_C_ENTRY void DebugConditionDraw(struct Item80295C30 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  char TEXT[8];
  Unit802BB9C4 *UNIT = UnitAtCursor();
  sprintf(TEXT, STR_NUMBER, UnitStatesGetTurns(&UNIT->ST, ITEM->W.SOURCE_INDEX));
  MenuItemDrawDefault(SELF, MENU, ITEM);
  draw_beside_item(ITEM, 100, TEXT);
}
#pragma pop

/* tu file DebugSupportMenuDepth */
#pragma push
#pragma force_active on
PORT_C_ENTRY f32 DebugSupportMenuDepth(void) {
  return 40.0f;
}
#pragma pop

/* tu file DebugSupportMenuWidth */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugSupportMenuWidth(void) {
  return 0x140;
}
#pragma pop

/* tu file DebugSupportState */
#pragma push
PORT_C_BEGIN
u8 UnitGetSupportPartnerCount(void *);
s32 UnitGetSupportPartner(Unit802BB9C4 *UNIT, s32 arg1);
void *UnitGetSupportPartnerUnit(void *arg0, s32 arg1);
PORT_C_END

#pragma force_active on
// the supports: hidden after the last one, grey while the partner isn't there
PORT_C_ENTRY s32 DebugSupportState(s32 SELF, s32 MENU, u8 PLACE) {
  Unit802BB9C4 *UNIT;
  s32 INDEX;
  UNIT = UnitAtCursor();
  if (PORT_PTR(Unit802BB9C4SupportTable, UNIT->PERSON->SUPPORTS) == NULL) {
    return MENU_ITEM_HIDDEN;
  }
  INDEX = PLACE;
  if (UnitGetSupportPartnerCount(UNIT) <= INDEX) {
    return MENU_ITEM_HIDDEN;
  }
  if (PORT_GADDR(void *, UnitGetSupportPartner(UNIT, INDEX)) == NULL) {
    return MENU_ITEM_HIDDEN;
  }
  return UnitGetSupportPartnerUnit(UNIT, INDEX) == 0 ? MENU_ITEM_GREY : MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file DebugSupportDraw */
#pragma push
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#ifdef __MWERKS__
u8 PersonGetYellLevel(void *arg0, u8 arg1);
#else
PORT_C_ENTRY s32 PersonGetYellLevel(Unit802BB9C4 *UNIT, s32 INDEX);
#endif
PORT_C_BEGIN
u8 UnitGetSupportPoints(Unit802BB9C4 *UNIT, s32 ARG1);
s32 UnitSupportTalkIsDue(Unit802BB9C4 *U, s32 I);
PORT_C_END
#ifdef PORT_GAME_SDK
char *strcat(char *, const char *);
#endif
typedef struct { char *s[4]; } RankLetters;

#pragma force_active on
// the partner, and the row "{A| 5} 10 20 30": the level, the points, and the points that each level takes. an arrow when the next level
// is ready
PORT_C_ENTRY void DebugSupportDraw(struct Item80295D04 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
#ifdef __MWERKS__
  RankLetters LETTERS;
#endif
  char TEXT[32];
#ifdef __MWERKS__
  Unit802BB9C4SupportEntry *ENTRY1;
  Unit802BB9C4SupportEntry *ENTRY2;
#endif
  Unit802BB9C4 *UNIT;
  s32 INDEX;
  u8 LEVEL;
#ifdef __MWERKS__
  s32 OFFSET;
#endif

  UNIT = UnitAtCursor();
  if (PORT_PTR(Unit802BB9C4SupportTable, UNIT->PERSON->SUPPORTS) == NULL) return;
  INDEX = ITEM->W.SOURCE_INDEX;
  if (UnitGetSupportPartnerCount(UNIT) <= INDEX) return;
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-2.0f);
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
  sprintf(TEXT, STR_WORD, PersonGetName(PORT_GADDR(void *, UnitGetSupportPartner(UNIT, INDEX))));
  Gfx2DBeginDraw(5);
  Gfx2DSetTextPosition(ITEM->W.X, ITEM->W.Y);
  Gfx2DSetText(TEXT);
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
    Gfx2DSetTopColor(0, 0, 0, 0xFF);
  }
  Gfx2DSetScale(0.75f);
  Gfx2DEndDraw();
#ifdef __MWERKS__
  OFFSET = INDEX << 3;
  ENTRY1 = (Unit802BB9C4SupportEntry *)((u8 *)PORT_PTR(Unit802BB9C4SupportTable, UNIT->PERSON->SUPPORTS) + OFFSET + 8);
  ENTRY2 = (Unit802BB9C4SupportEntry *)((u8 *)PORT_PTR(Unit802BB9C4SupportTable, UNIT->PERSON->SUPPORTS) + OFFSET + 8);
  LEVEL = PersonGetYellLevel(UNIT, INDEX);
  LETTERS = *(RankLetters *)&lbl_80276828;
  sprintf(TEXT, STR_SUPPORT_ROW, LETTERS.s[LEVEL], UnitGetSupportPoints(UNIT, INDEX), ENTRY2->LV[0], ENTRY2->LV[1], ENTRY1->LV[2]);
#else
  Unit802BB9C4SupportEntry *ENTRY = &PORT_PTR(Unit802BB9C4SupportTable, UNIT->PERSON->SUPPORTS)->E[INDEX];
  LEVEL = PersonGetYellLevel(UNIT, INDEX);
  sprintf(TEXT, STR_SUPPORT_ROW, lbl_80276828[LEVEL], UNIT->SUPPORT[INDEX], ENTRY->LV[0], ENTRY->LV[1], ENTRY->LV[2]);
#endif
  if ((u8)UnitSupportTalkIsDue(UNIT, INDEX)) {
    strcat(TEXT, STR_ARROW_UP);
  }
  Gfx2DBeginDraw(5);
  Gfx2DSetTextPosition(ITEM->W.X + 0x5A, ITEM->W.Y);
  Gfx2DSetText(TEXT);
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
    Gfx2DSetTopColor(0, 0, 0, 0xFF);
  }
  Gfx2DSetScale(0.75f);
  Gfx2DEndDraw();
}
#pragma pop

/* tu file DebugSupportAdjust */
#pragma push
#pragma use_lmw_stmw on
PORT_C_ENTRY s8 UnitFindSupportOfPerson(Unit802BB9C4 *UNIT, uptr KEY);

typedef struct { u8 PAD0[6]; u8 LAST; u8 PAD7; } SupportLimit;
typedef struct { u8 PAD0[8]; SupportLimit LIMITS[1]; } SupportLimits;

#pragma opt_propagation off
#pragma force_active on
// left and right change the support points of the two, up to one more than the last level takes
PORT_C_ENTRY s32 DebugSupportAdjust(struct Item80295D04 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  u8 PLACE;
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *PARTNER;
  u8 PARTNER_PLACE;
  s32 INDEX;
  s32 POINTS;
  SupportLimits *TABLE;
  SupportLimit *LIMIT;
  Unit802BB9C4Person *PERSON;
  s32 OFFSET;

  if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
    return 0;
  }
  UNIT = UnitAtCursor();
  INDEX = ITEM->W.SOURCE_INDEX;
  PARTNER = (Unit802BB9C4 *)UnitGetSupportPartnerUnit(UNIT, INDEX);
  PLACE = UnitFindSupportOfPerson(UNIT, PARTNER->KEY);
  PARTNER_PLACE = UnitFindSupportOfPerson(PARTNER, UNIT->KEY);
  POINTS = UnitGetSupportPoints(UNIT, PLACE);
  if (PLAYER_PAD->rep & PAD_ANY_LEFT) {
    POINTS -= 1;
  }
  if (PLAYER_PAD->rep & PAD_ANY_RIGHT) {
    POINTS += 1;
  }
  if (POINTS < 0) {
    POINTS = 0;
  }
  PERSON = UNIT->PERSON;
  OFFSET = INDEX << 3;
  TABLE = (SupportLimits *)PORT_PTR(Unit802BB9C4SupportTable, PERSON->SUPPORTS);
  LIMIT = (SupportLimit *)((u8 *)TABLE + OFFSET + 8);
  if (POINTS > (u8)(LIMIT->LAST + 1)) {
    POINTS = (u8)(((u8 *)TABLE)[INDEX * 8 + 0xE] + 1);
  }
  UNIT->SUPPORT[PLACE] = POINTS;
  PARTNER->SUPPORT[PARTNER_PLACE] = POINTS;
  return 0;
}
#pragma pop

/* tu file DebugSupportPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugSupportPick(void) {
  return 0;
}
#pragma pop

/* tu file DebugCategoryMenuDepth */
#pragma push
#pragma force_active on
PORT_C_ENTRY f32 DebugCategoryMenuDepth(void) {
  return 80.0f;
}
#pragma pop

/* tu file DebugMessagesLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugMessagesLabel(void) {
  return STR_MESSAGES;
}
#pragma pop

/* tu file DebugMessagesPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugMessagesPick(struct Item80295DD8 *SELF, Proc802B0BB8 *MENU) {
  MessageTestOpen(MenuGetFirst(MENU)->PARENT);
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugScriptDemoLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugScriptDemoLabel(void) {
  return STR_SCRIPT_DEMO;
}
#pragma pop

/* tu file DebugScriptDemoPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugScriptDemoPick(struct Item80295E24 *SELF, Proc802B0BB8 *MENU) {
  void *PARENT = MenuGetFirst(MENU)->PARENT;
  ProcEnd(MenuGetFirst(MENU));
  CmDemoOpen(PARENT);
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugRegisteredFunctionsLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugRegisteredFunctionsLabel(void) {
  return STR_REGISTERED_FUNCTIONS;
}
#pragma pop

/* tu file DebugRegisteredFunctionsPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugRegisteredFunctionsPick(void) {
  VmPrintFunctions();
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugEditFlagsLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugEditFlagsLabel(void) {
  return STR_EDIT_FLAGS;
}
#pragma pop

/* tu file DebugEditFlagsPick */
#pragma push
PORT_C_BEGIN
extern s8 lbl_80375820;
extern s8 lbl_80375821;
PORT_C_END

#pragma force_active on
PORT_C_ENTRY s32 DebugEditFlagsPick(s32 SELF, Proc802B0BB8 *MENU) {
  lbl_80375820 = 0;
  lbl_80375821 = 5;
  OPEN_OPTION_MENU(lbl_8037582C, MENU);
  return 0;
}
#pragma pop

/* tu file DebugFlagPageKeys */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugFlagPageKeys(void) {
  if ((s8)(u8)lbl_80375820 > 0 && (PLAYER_PAD->trig & PAD_ANY_LEFT)) {
    lbl_80375820 -= 1;
  }
  if ((s8)(u8)lbl_80375820 < (s8)(u8)lbl_80375821 && (PLAYER_PAD->trig & PAD_ANY_RIGHT)) {
    lbl_80375820 += 1;
  }
  return 0;
}
#pragma pop

/* tu file DebugFlagPick */
#pragma push
#include "game/event/event_flag_table.h"

#pragma force_active on
PORT_C_ENTRY s32 DebugFlagPick(struct Item80295F08 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  s32 FLAG;
  EventFlagTable *FLAGS;
  { s32 FIRST = lbl_80375820 << 4; s32 ROW = ITEM->W.SOURCE_INDEX; FLAG = FIRST + ROW - 1; }
  FLAGS = &lbl_8033A708.EVENT_FLAGS;
  if (FLAGS->NAMES[FLAG] == NULL) {
    return 0;
  }
  if (EventFlagGetByIndex(FLAGS, FLAG) != 0) {
    EventFlagClearByIndex(FLAGS, FLAG);
  } else {
    EventFlagSetByIndex(FLAGS, FLAG);
  }
  return 0;
}
#pragma pop

/* tu file DebugFlagDraw */
#pragma push
#pragma force_active on
// the name of a flag, with a dot in front when it is set
PORT_C_ENTRY void DebugFlagDraw(struct Item80295F08 *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  char TEXT[32];
  s32 FLAG;
  EventFlagTable *FLAGS;
  { s32 FIRST = lbl_80375820 << 4; s32 ROW = ITEM->W.SOURCE_INDEX; FLAG = FIRST + ROW - 1; }
  FLAGS = &lbl_8033A708.EVENT_FLAGS;
  if (FLAGS->NAMES[FLAG] != NULL) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(-2.0f);
    Gfx2DStateTexture(0, 0x13);
    Gfx2DStateEnd();
    sprintf(TEXT, STR_WORD, FLAGS->NAMES[FLAG]);
    draw_item_text(ITEM, 0, TEXT);
    if (EventFlagGetByIndex(FLAGS, FLAG) != 0) {
      draw_item_text(ITEM, -16, STR_DOT);
    }
  }
}
#pragma pop

/* tu file DebugFlagPageLabel */
#pragma push
PORT_C_BEGIN
extern char lbl_8031C9E8[];
PORT_C_END

#pragma force_active on
PORT_C_ENTRY char *DebugFlagPageLabel(void) {
  sprintf(lbl_8031C9E8, STR_PAGE, lbl_80375820 + 1, lbl_80375821 + 1);
  return lbl_8031C9E8;
}
#pragma pop

/* tu file DebugFlagPageAdjust */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugFlagPageAdjust(void) {
  if ((s8)(u8)lbl_80375820 > 0 && (PLAYER_PAD->trig & PAD_ANY_LEFT)) {
    lbl_80375820 -= 1;
  }
  if ((s8)(u8)lbl_80375820 < (s8)(u8)lbl_80375821 && (PLAYER_PAD->trig & PAD_ANY_RIGHT)) {
    lbl_80375820 += 1;
  }
  return 0;
}
#pragma pop

/* tu file DebugSettingsMenuDepth */
#pragma push
#pragma force_active on
PORT_C_ENTRY f32 DebugSettingsMenuDepth(void) {
  return 60.0f;
}
#pragma pop

/* tu file DebugMovieLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugMovieLabel(void) {
  return STR_MOVIE;
}
#pragma pop

/* tu file DebugMoviePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugMoviePick(struct Item80296028 *SELF, Proc802B0BB8 *MENU) {
  OPEN_OPTION_MENU(lbl_803757F0, MENU);
  return 0;
}
#pragma pop

/* tu file DebugChildFacesLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugChildFacesLabel(void) {
  return STR_CHILD_FACES;
}
#pragma pop

/* tu file DebugChildFacesPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugChildFacesPick(struct Item80296074 *SELF, Proc802B0BB8 *MENU) {
  RectTestOpen(STR_RID_MINIFACE, MenuGetFirst(MENU)->PARENT);
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugViAdjustmentLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugViAdjustmentLabel(void) {
  return STR_VI_ADJUSTMENT;
}
#pragma pop

/* tu file DebugViAdjustmentPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugViAdjustmentPick(struct Item802960C0 *SELF, Proc802B0BB8 *MENU) {
  ScreenAdjustOpen(MenuGetFirst(MENU)->PARENT);
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugTallScreenLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugTallScreenLabel(void) {
  return STR_TALL_SCREEN;
}
#pragma pop

/* tu file DebugTallScreenPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugTallScreenPick(void) {
  VerticalVisionToggle();
  return 0;
}
#pragma pop

/* tu file DebugDialogBackgroundLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugDialogBackgroundLabel(void) {
  return STR_DIALOG_BACKGROUND;
}
#pragma pop

/* tu file DebugDialogBackgroundPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugDialogBackgroundPick(struct Item80296158 *SELF, Proc802B0BB8 *MENU) {
  SceViewerOpen(MenuGetFirst(MENU)->PARENT);
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugControllerLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugControllerLabel(void) {
  return STR_CONTROLLER;
}
#pragma pop

/* tu file DebugControllerPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugControllerPick(struct Item802961A4 *SELF, Proc802B0BB8 *MENU) {
  PadTestOpen(MenuGetFirst(MENU)->PARENT);
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugSkillIconsLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugSkillIconsLabel(void) {
  return STR_SKILL_ICONS;
}
#pragma pop

/* tu file DebugSkillIconsPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugSkillIconsPick(struct Item802961F0 *SELF, Proc802B0BB8 *MENU) {
  RectTestOpen(STR_RID_SICONVIEW, MenuGetFirst(MENU)->PARENT);
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugIconsLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *DebugIconsLabel(void) {
  return STR_ICONS;
}
#pragma pop

/* tu file DebugIconsPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugIconsPick(struct Item8029623C *SELF, Proc802B0BB8 *MENU) {
  RectTestOpen(STR_RID_ICONVIEW, MenuGetFirst(MENU)->PARENT);
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugMoviesOpen */
#pragma push
#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
#pragma force_active on
// the menu of the movies opens: the names of all files with ".thp"
PORT_C_ENTRY void DebugMoviesOpen(void) {
  s32 i;
  s32 COUNT;
  char *NAME;
  DiscListFolder(STR_MOVIE_FOLDER);
  COUNT = DiscCountListedFiles();
  lbl_803757E8 = 0;
  for (i = 0; i < COUNT; i++) {
    NAME = (char *)DiscListedFile(i);
    if ((u8)PathHasExtension(NAME, STR_THP)) {
      lbl_8031C950[lbl_803757E8++] = NAME;
    }
  }
}
#pragma pop

/* tu file DebugMoviesClose */
#pragma push
#pragma force_active on
PORT_C_ENTRY void DebugMoviesClose(void) {
  DiscFreeListing();
}
#pragma pop

/* tu file DebugMenuDepth */
#pragma push
#pragma force_active on
PORT_C_ENTRY f32 DebugMenuDepth(void) {
  return 40.0f;
}
#pragma pop
#pragma pop

#ifndef __MWERKS__
#include "game/proto/debug_menu.h"
#endif
