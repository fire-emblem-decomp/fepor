#include "m2c/m2c_prelude.h"
#include "game/proto/unit_breakup.h"
// a color is copied byte by byte (vm_GMapPointOn), as a class of c++
#pragma push
#pragma cplusplus on
#include "game/gxcolor.h"
#pragma pop
#include "game/battle/battle_ids.h"
#include "game/script/event_script_call_list.h"
#include "game/system/ease_types.h"
#include "game/unit/unit_record_names.h"
#include "game/save/card_manager.h"
#include "game/event/rect_record.h"
#include "game/map/game_state.h"
#include "game/window_and_item_vtbl.h"
#include "game/byte_pointer_vtbl.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/script/rect_move_work.h"
#include "game/script/pen_draw_wait_work.h"
#include "game/script/wait_frames_work.h"
#include "game/ai/cp_phase_main_script.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_lists.h"
#include "game/system/pad_record.h"
#include "game/battle/battle_sequence.h"
#include "game/map/mind_record.h"
#include "game/event/event_search_key.h"
#include "game/script/event_vm_threads.h"
#include "game/item/convoy_items.h"
#include "game/item/forge_records.h"
#include "game/map/map_objects_list.h"
#include "game/battle/battle_record.h"
#include "game/event/gmap_record.h"
#include "game/system/game_flags.h"
#include "game/script/save_buffer_sizes.h"
#include "game/event/talk_state.h"
#include "game/gfx/display_flags.h"
#include "game/map/map_grids.h"
#include "game/map/mind_ids.h"
#include "game/port_fast_waits.h"
#include "game/port_mem1.h"
#include "game/port_options.h"
#include "game/sound/sound_slots.h"
#include "game/save/stream_record.h"
#include "game/unit/unit_lookup.h"
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/script_functions.h"
#include "game/proto/script_functions_apart.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/menu_functions.h"
#include "game/proto/event_functions.h"
#include "game/proto/ai_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/event_functions_apart_2.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_object_add.h"
#include "game/proto/bases_functions.h"
#include "game/proto/battle_functions.h"
#include "game/proto/proc.h"
#include "game/proto/ident_base.h"
#include "game/proto/army.h"
#include "game/proto/map_camera.h"
#include "game/proto/item.h"
#include "game/proto/map_route.h"
#include "game/proto/bmap_main.h"
#include "game/proto/battle_log_events.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/file_cache.h"
#include "game/proto/map_item_menus.h"
#include "game/proto/fade.h"
#include "game/proto/popup.h"
#include "game/proto/movie.h"
#include "game/proto/event_script_calls.h"
#include "game/proto/event_runner.h"
#include "game/proto/map_sight.h"
#include "game/proto/arena.h"
#include "game/proto/card_jobs.h"
#include "game/proto/dispos.h"
#include "game/proto/rect.h"
#include "game/map/sally_places.h"
#include "game/proto/jyokyo.h"
#include "game/proto/event_map_calls.h"
#include "game/proto/vm_chapter_checks.h"
#include "game/proto/place_name.h"
#include "game/proto/world_map.h"
#include "game/proto/memory_card.h"
#include "game/proto/tutorial_menu.h"
#include "game/proto/auxiliary.h"
#include "game/proto/finale.h"

// the script calls (vm_ and the name a script uses) that show something, move the camera, play sounds and wait, and those that
// change the map or the chapter. a call that takes time starts a process under the event and yields, the event goes on when the
// process wakes it. most of them are over at once while the player skips the event

PORT_C_BEGIN
#ifdef PORT_GAME_SDK
void OSReport(const char *, ...);
char *strchr(const char *S, s32 C);
int strncmp(const char *, const char *, unsigned long);
#endif
extern void *PUSHED_STATE;
void MovieFadeSound(void);
Stream8028E1BC *__ct__9V8028E1D0FPCc(Stream8028E1BC *STREAM, const char *DATA);
void RectSetCurve(struct T_80109490 *RECT, s32 FIELD, s32 TYPE, f32 FROM, f32 TO, f32 TICKS);
f32 RectGet(struct T_80109490 *RECT, u8 FIELD);
void RectSet(void *RECT, u8 FIELD, f32 VALUE);
s8 BMAddSallyGroup(SallyList *LIST, void *GROUP);
void BMAddSallyPlace(SallyList *LIST, s8 X, s8 Y);
void BMSetCursor(Glb8033A708 *STATE, f32 X, f32 Y);
void BMSetMoney(void *STATE, s32 GOLD);
s8 BMSetSallyGroup(SallyList *LIST, void *GROUP);
void BMSetSallyPlace(SallyList *LIST, s8 X, s8 Y);
void BGMPauseAll(s32 MILLISECONDS);
s8 BGMPlay(char *LABEL, s32 MILLISECONDS);
s8 BGMPlayIn(u8 INDEX, char *LABEL, u8 LEVEL, s32 MILLISECONDS);
void BGMQuietOff(void);
void BGMQuietOn(void);
void ENVNoisyOff(void);
void ENVNoisyOn(void);
void ENVQuietOff(void);
void ENVQuietOn(void);
void ENVSilentOff(void);
void ENVSilentOn(s32 TICKS);
s8 SFXPlay(const char *LABEL, s32 LEVEL);
void SoundFadeTo(u8 *SLOT, u8 LEVEL, s16 MILLISECONDS);
void SoundMapMusicOff(void);
void SoundMapMusicOn(void);
void SoundPause(struct Slot80339F08 *SLOT, s16 MILLISECONDS);
void SoundResume(struct Slot80339F08 *SLOT, s16 MILLISECONDS);
void SoundStop(struct Slot80339F08 *SLOT, s16 MILLISECONDS);
void AttackShowFight(Proc802B0BB8 *PROC);
#ifdef FEPOR_RUNTIME
u8 port_chapter_card_gone(void);
#endif

#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the color of a point starts from it
static const GXColor POINT_COLOR = {0, 0, 0, 0xFF};
// nothing calls this, the linker leaves it out. it puts the texts of the headers and of a script that is gone in front of the
// ones below
static void tu_pool_strings(const char **P) {
  P[0] = "\223\372\226{\214\352";
  P[1] = "English";
  P[2] = "German";
  P[3] = "French";
  P[4] = "Spanish";
  P[5] = "Italian";
  P[6] = "Dutch";
  P[7] = "";
  P[8] = "D_";
  P[9] = "F_";
  P[10] = "S_";
  P[11] = "I_";
  P[12] = "_D";
  P[13] = "_F";
  P[14] = "_S";
  P[15] = "_I";
  P[16] = "-";
  P[17] = "C";
  P[18] = "B";
  P[19] = "A";
  P[20] = "\202\310\202\265";
  P[21] = "\203v\203\214\203C\203\204\201[";
  P[22] = "\202b\202o";
  P[23] = "Terminate";
  P[24] = "Skip";
  P[25] = "Opened";
  P[26] = "Mine";
  P[27] = "Fragile";
  P[28] = "Unused";
  P[29] = "Torch";
  P[30] = "Shooter";
  P[31] = "Unused2";
  P[32] = "Pit";
  P[33] = "Rock";
  P[34] = "Tmp";
  P[35] = "DoorOpened";
  P[36] = "RoofOpened";
  P[37] = "TBoxOpened";
  P[38] = "VillageVisited";
  P[39] = "VillageDestroyed";
  P[40] = "FalledPit";
  P[41] = "FalledRock";
  P[42] = "Animated";
  P[43] = "Hide";
  P[44] = "E_FocusWait";
  P[45] = "E_FocusHardWait";
  P[46] = "E_RectMove";
  P[47] = "E_PenDrawWait";
  P[48] = "E_FadeWait";
  P[49] = "E_FlashWait";
  P[50] = "E_WipeWait";
  P[51] = "E_Netuzo";
  P[52] = "E_JyokyoMapCaptureWait";
  P[53] = "E_WaitF";
  P[54] = "E_MovieWait";
  P[55] = "E_Intr";
}

#pragma force_active on

void FocusWaitTick(sptr PROC);
void FocusHardWaitTick(sptr PROC);
void RectMoveTick(RectMoveProc *PROC);
void PenDrawWaitTick(PenDrawWaitProc *PROC);
void FlashWaitTick(sptr PROC);
void WipeWaitTick(sptr PROC);
void JyokyoMapCaptureWaitTick(Proc802B0BB8 *PROC);
void WaitFramesTick(WaitFramesProc *PROC);
void MovieWaitTick(Proc802B0BB8 *PROC);
void SuspendCardOpen(sptr PROC);
void SuspendCardSave(sptr PROC);
void SuspendCardClose(void);
void WaitPressAnyKeyTick(Proc802B0BB8 *PROC);
u32 PadMaskFromText(s8 *KEYS);
s32 RectStartMove(uptr NAME, s32 X, s32 Y, s32 TICKS, s32 ARG4, f32 SCALE);

// the processes that run under an event while it waits
PORT_SECTION(".data") ProcWord lbl_80297120[5] = {
  0x00002003, (ProcWord)"E_FocusWait",
  0x0000201A, (ProcWord)&FocusWaitTick,
  0x00000000
};
PORT_SECTION(".data") ProcWord lbl_80297134[5] = {
  0x00002003, (ProcWord)"E_FocusHardWait",
  0x0000201A, (ProcWord)&FocusHardWaitTick,
  0x00000000
};
PORT_SECTION(".data") ProcWord lbl_80297148[5] = {
  0x00002003, (ProcWord)"E_RectMove",
  0x0000201A, (ProcWord)&RectMoveTick,
  0x00000000
};
PORT_SECTION(".data") ProcWord lbl_8029715C[5] = {
  0x00002003, (ProcWord)"E_PenDrawWait",
  0x0000201A, (ProcWord)&PenDrawWaitTick,
  0x00000000
};
PORT_SECTION(".data") ProcWord lbl_80297170[5] = {
  0x00002003, (ProcWord)"E_FlashWait",
  0x0000201A, (ProcWord)&FlashWaitTick,
  0x00000000
};
PORT_SECTION(".data") ProcWord lbl_80297184[5] = {
  0x00002003, (ProcWord)"E_WipeWait",
  0x0000201A, (ProcWord)&WipeWaitTick,
  0x00000000
};
PORT_SECTION(".data") ProcWord lbl_80297198[6] = {
  0x00002003, (ProcWord)"E_Netuzo",
  0x0000200F, (ProcWord)&AttackShowFight,
  0x0000100A,
  0x00000000
};
PORT_SECTION(".data") ProcWord lbl_802971B0[5] = {
  0x00002003, (ProcWord)"E_JyokyoMapCaptureWait",
  0x0000201A, (ProcWord)&JyokyoMapCaptureWaitTick,
  0x00000000
};
PORT_SECTION(".data") ProcWord lbl_802971C4[6] = {
  0x00002003, (ProcWord)"E_WaitF",
  0x0000100A,
  0x0000201A, (ProcWord)&WaitFramesTick,
  0x00000000
};
PORT_SECTION(".data") ProcWord lbl_802971DC[10] = {
  0x00002003, (ProcWord)"E_MovieWait",
  0x0000201A, (ProcWord)&MovieWaitTick,
  0x0000200F, (ProcWord)&MovieFadeSound,
  0x0006100A,
  0x0000200F, (ProcWord)&MovieStop,
  0x00000000
};
PORT_SECTION(".data") ProcWord lbl_80297204[11] = {
  0x00002003, (ProcWord)"E_Intr",
  0x0000200F, (ProcWord)&SuspendCardOpen,
  0x0000100A,
  0x0000200F, (ProcWord)&SuspendCardSave,
  0x0000100A,
  0x0000200F, (ProcWord)&SuspendCardClose,
  0x00000000
};
PORT_SECTION(".data") ProcWord lbl_80297230[5] = {
  0x00002003, (ProcWord)"WaitPressAnyKey",
  0x0000201A, (ProcWord)&WaitPressAnyKeyTick,
  0x00000000
};

// adds the script calls of this file and of a few others. the number is how many arguments a call takes
void EventScriptCallsAdd(void) {
  VmAddBuiltin("Focus", (sptr)vm_Focus, 2);
  VmAddBuiltin("InstantFocus", (sptr)vm_InstantFocus, 2);
  VmAddBuiltin("UnitFocus", (sptr)vm_UnitFocus, 1);
  VmAddBuiltin("FocusWait", (sptr)vm_FocusWait, 0);
  VmAddBuiltin("FocusHardWait", (sptr)vm_FocusHardWait, 0);
  VmAddBuiltin("DefaultEscapeTalk", (sptr)vm_DefaultEscapeTalk, 0);
  VmAddBuiltin("DefaultDieTalk", (sptr)vm_DefaultDieTalk, 0);
  VmAddBuiltin("UnitEscape", (sptr)vm_UnitEscape, 2);
  VmAddBuiltin("AllUnitEscape", (sptr)vm_AllUnitEscape, 0);
  VmAddBuiltin("SetTerrain", (sptr)vm_SetTerrain, 3);
  VmAddBuiltin("MindGetMoney", (sptr)vm_MindGetMoney, 1);
  VmAddBuiltin("_gi", (sptr)vm__gi, 2);
  VmAddBuiltin("global", (sptr)vm_global, 1);
  VmAddBuiltin("regist", (sptr)vm_regist, 1);
  VmAddBuiltin("get", (sptr)vm_get, 1);
  VmAddBuiltin("set", (sptr)vm_set, 1);
  VmAddBuiltin("clr", (sptr)vm_clr, 1);
  VmAddBuiltin("TalkExist", (sptr)vm_TalkExist, 0);
  VmAddBuiltin("TalkEvent", (sptr)vm_TalkEvent, 1);
  VmAddBuiltin("TalkResume", (sptr)vm_TalkResume, 0);
  VmAddBuiltin("TalkEventDirect", (sptr)vm_TalkEventDirect, 1);
  VmAddBuiltin("RectBuild", (sptr)vm_RectBuild, 1);
  VmAddBuiltin("RectLeave", (sptr)vm_RectLeave, 1);
  VmAddBuiltin("RectKill", (sptr)vm_RectKill, 1);
  VmAddBuiltin("RectSetPos", (sptr)vm_RectSetPos, 3);
  VmAddBuiltin("RectFadeIn", (sptr)vm_RectFadeIn, 2);
  VmAddBuiltin("RectFadeOut", (sptr)vm_RectFadeOut, 2);
  VmAddBuiltin("RectFadeOutDelete", (sptr)vm_RectFadeOutDelete, 2);
  VmAddBuiltin("RectMoveOffset", (sptr)vm_RectMoveOffset, 5);
  VmAddBuiltin("RectMove", (sptr)vm_RectMove, 6);
  VmAddBuiltin("GMapPenDraw1Seq", (sptr)vm_GMapPenDraw1Seq, 2);
  VmAddBuiltin("GMapPenDrawWait", (sptr)vm_GMapPenDrawWait, 1);
  VmAddBuiltin("GMapPenReset", (sptr)vm_GMapPenReset, 2);
  VmAddBuiltin("GMapPenDispOnOff", (sptr)vm_GMapPenDispOnOff, 2);
  VmAddBuiltin("GMapPenDarkOnOff", (sptr)vm_GMapPenDarkOnOff, 3);
  VmAddBuiltin("GMapPointOn", (sptr)vm_GMapPointOn, 6);
  VmAddBuiltin("GMapPointOff", (sptr)vm_GMapPointOff, 2);
  VmAddBuiltin("GMapPointOffAll", (sptr)vm_GMapPointOffAll, 1);
  VmAddBuiltin("GMapRegionOn", (sptr)vm_GMapRegionOn, 2);
  VmAddBuiltin("GMapRegionOnSkipFlash", (sptr)vm_GMapRegionOnSkipFlash, 2);
  VmAddBuiltin("GMapRegionOff", (sptr)vm_GMapRegionOff, 2);
  VmAddBuiltin("GMapRegionOffAll", (sptr)vm_GMapRegionOffAll, 1);
  VmAddBuiltin("GMapRegionFlashOnce", (sptr)vm_GMapRegionFlashOnce, 2);
  VmAddBuiltin("GMapRegionFlashOnOff", (sptr)vm_GMapRegionFlashOnOff, 3);
  VmAddBuiltin("GMapFlagMarkOn", (sptr)vm_GMapFlagMarkOn, 5);
  VmAddBuiltin("GMapFlagMarkOff", (sptr)vm_GMapFlagMarkOff, 2);
  VmAddBuiltin("GMapFlagMarkOffAll", (sptr)vm_GMapFlagMarkOffAll, 1);
  VmAddBuiltin("RectGet", (sptr)vm_RectGet, 2);
  VmAddBuiltin("RectSet", (sptr)vm_RectSet, 3);
  VmAddBuiltin("RectSetCurve", (sptr)vm_RectSetCurve, 6);
  VmAddBuiltin("RectPreLoad", (sptr)vm_RectPreLoad, 1);
  VmAddBuiltin("RectAdjustBoundary", (sptr)vm_RectAdjustBoundary, 2);
  VmAddBuiltin("_pldone", (sptr)vm__pldone, 0);
  VmAddBuiltin("intplGetValue", (sptr)vm_intplGetValue, 5);
  VmAddBuiltin("DialogDirect", (sptr)vm_DialogDirect, 1);
  VmAddBuiltin("Dialog", (sptr)vm_Dialog, 1);
  VmAddBuiltin("DialogResult", (sptr)vm_DialogResult, 0);
  VmAddBuiltin("DialogSetDefault", (sptr)vm_DialogSetDefault, 1);
  VmAddBuiltin("Dialog2Items", (sptr)vm_Dialog2Items, 2);
  VmAddBuiltin("Dialog3Items", (sptr)vm_Dialog3Items, 3);
  VmAddBuiltin("Dialog4Items", (sptr)vm_Dialog4Items, 4);
  VmAddBuiltin("DialogGetRes", (sptr)vm_DialogGetRes, 0);
  VmAddBuiltin("DialogTutorial", (sptr)vm_DialogTutorial, 1);
  VmAddBuiltin("td", (sptr)vm_td, 1);
  VmAddBuiltin("tde", (sptr)vm_tde, 0);
  VmAddBuiltin("TimeiShow", (sptr)vm_TimeiShow, 6);
  VmAddBuiltin("TimeiShowHold", (sptr)vm_TimeiShowHold, 5);
  VmAddBuiltin("TimeiShowGMap", (sptr)vm_TimeiShowGMap, 7);
  VmAddBuiltin("TimeiShowHoldGMap", (sptr)vm_TimeiShowHoldGMap, 6);
  VmAddBuiltin("TimeiShowHoldOff", (sptr)vm_TimeiShowHoldOff, 2);
  VmAddBuiltin("TimeiShowHoldOffAll", (sptr)vm_TimeiShowHoldOffAll, 1);
  VmAddBuiltin("TutShowKari", (sptr)vm_TutShowKari, 5);
  VmAddBuiltin("TimeiShowDir", (sptr)vm_TimeiShowDir, 7);
  VmAddBuiltin("Fade", (sptr)vm_Fade, 2);
  VmAddBuiltin("isFading", (sptr)vm_isFading, 0);
  VmAddBuiltin("Flash", (sptr)vm_Flash, 5);
  VmAddBuiltin("FlashWait", (sptr)vm_FlashWait, 0);
  VmAddBuiltin("isFlash", (sptr)vm_isFlash, 0);
  VmAddBuiltin("WipeOut", (sptr)vm_WipeOut, 1);
  VmAddBuiltin("WipeIn", (sptr)vm_WipeIn, 1);
  VmAddBuiltin("WipeEnd", (sptr)vm_WipeEnd, 0);
  VmAddBuiltin("WipeWait", (sptr)vm_WipeWait, 0);
  VmAddBuiltin("isWipe", (sptr)vm_isWipe, 0);
  VmAddBuiltin("ProcKill", (sptr)vm_ProcKill, 1);
  VmAddBuiltin("ProcExists", (sptr)vm_ProcExists, 1);
  VmAddBuiltin("PadSetMask", (sptr)vm_PadSetMask, 1);
  VmAddBuiltin("PadResetMask", (sptr)vm_PadResetMask, 1);
  VmAddBuiltin("NetuzoInit", (sptr)vm_NetuzoInit, 0);
  VmAddBuiltin("NetuzoSet", (sptr)vm_NetuzoSet, 3);
  VmAddBuiltin("NetuzoBattle", (sptr)vm_NetuzoBattle, 3);
  VmAddBuiltin("BGMPlay", (sptr)vm_BGMPlay, 2);
  VmAddBuiltin("BGMPlayVol", (sptr)vm_BGMPlayVol, 3);
  VmAddBuiltin("BGMSetVol", (sptr)vm_BGMSetVol, 3);
  VmAddBuiltin("BGMStop", (sptr)vm_BGMStop, 1);
  VmAddBuiltin("BGMFadeIn", (sptr)vm_BGMFadeIn, 3);
  VmAddBuiltin("BGMFadeOut", (sptr)vm_BGMFadeOut, 2);
  VmAddBuiltin("BGMMute", (sptr)vm_BGMMute, 2);
  VmAddBuiltin("BGMCont", (sptr)vm_BGMCont, 2);
  VmAddBuiltin("BGMQuietOn", (sptr)vm_BGMQuietOn, 1);
  VmAddBuiltin("BGMQuietOff", (sptr)vm_BGMQuietOff, 1);
  VmAddBuiltin("BGMResume", (sptr)vm_BGMResume, 0);
  VmAddBuiltin("SFXPlay", (sptr)vm_SFXPlay, 1);
  VmAddBuiltin("ENVQuietOn", (sptr)vm_ENVQuietOn, 0);
  VmAddBuiltin("ENVQuietOff", (sptr)vm_ENVQuietOff, 0);
  VmAddBuiltin("ENVSilentOn", (sptr)vm_ENVSilentOn, 1);
  VmAddBuiltin("ENVSilentOff", (sptr)vm_ENVSilentOff, 0);
  VmAddBuiltin("ENVNoisyOn", (sptr)vm_ENVNoisyOn, 0);
  VmAddBuiltin("ENVNoisyOff", (sptr)vm_ENVNoisyOff, 0);
  VmAddBuiltin("WaitF", (sptr)vm_WaitF, 1);
  VmAddBuiltin("WaitM", (sptr)vm_WaitM, 1);
  VmAddBuiltin("AddTT", (sptr)vm_AddTT, 6);
  VmAddBuiltin("SetFragile", (sptr)vm_SetFragile, 3);
  VmAddBuiltin("SetShooter", (sptr)vm_SetShooter, 4);
  VmAddBuiltin("SetPit", (sptr)vm_SetPit, 2);
  VmAddBuiltin("SetRock", (sptr)vm_SetRock, 4);
  VmAddBuiltin("GetRank", (sptr)vm_GetRank, 0);
  VmAddBuiltin("Normal", (sptr)vm_Normal, 0);
  VmAddBuiltin("Hard", (sptr)vm_Hard, 0);
  VmAddBuiltin("Maniac", (sptr)vm_Maniac, 0);
  VmAddBuiltin("JyokyoMapCapture", (sptr)vm_JyokyoMapCapture, 0);
  VmAddBuiltin("JyokyoMapShow", (sptr)vm_JyokyoMapShow, 0);
  VmAddBuiltin("JyokyoMapHide", (sptr)vm_JyokyoMapHide, 0);
  VmAddBuiltin("JyokyoMapPlayerOn", (sptr)vm_JyokyoMapPlayerOn, 0);
  VmAddBuiltin("JyokyoMapEnemyOn", (sptr)vm_JyokyoMapEnemyOn, 0);
  VmAddBuiltin("JyokyoMapDelete", (sptr)vm_JyokyoMapDelete, 0);
  VmAddBuiltin("MoviePlay", (sptr)vm_MoviePlay, 1);
  VmAddBuiltin("ChapterMoviePlay", (sptr)vm_ChapterMoviePlay, 1);
  VmAddBuiltin("SetWhiteBackdrop", (sptr)vm_SetWhiteBackdrop, 0);
  VmAddBuiltin("RemoveBackdrop", (sptr)vm_RemoveBackdrop, 0);
  ChapterCheckCallsAdd();
  VmAddBuiltin("UnitsPush", (sptr)vm_UnitsPush, 0);
  VmAddBuiltin("UnitsPush_Uninitialize", (sptr)vm_UnitsPush_Uninitialize, 0);
  VmAddBuiltin("UnitsPop", (sptr)vm_UnitsPop, 0);
  VmAddBuiltin("UnitsPopWithoutMap", (sptr)vm_UnitsPopWithoutMap, 0);
  VmAddBuiltin("UnitsInitialize", (sptr)vm_UnitsInitialize, 0);
  VmAddBuiltin("TTPMInit", (sptr)vm_TTPMInit, 0);
  VmAddBuiltin("TTPMEntry", (sptr)vm_TTPMEntry, 1);
  VmAddBuiltin("AllPush", (sptr)vm_AllPush, 0);
  VmAddBuiltin("AllPop", (sptr)vm_AllPop, 0);
  VmAddBuiltin("ArenaDump", (sptr)vm_ArenaDump, 0);
  VmAddBuiltin("Comeback", (sptr)vm_Comeback, 0);
  VmAddBuiltin("DisableSkip", (sptr)vm_DisableSkip, 0);
  VmAddBuiltin("EnableSkip", (sptr)vm_EnableSkip, 0);
  VmAddBuiltin("Check", (sptr)vm_Check, 0);
  VmAddBuiltin("CheckAttackable", (sptr)vm_CheckAttackable, 1);
  VmAddBuiltin("Join", (sptr)vm_Join, 1);
  VmAddBuiltin("DispPreLoadWholeForce", (sptr)vm_DispPreLoadWholeForce, 1);
  VmAddBuiltin("DispLoadWholeForce", (sptr)vm_DispLoadWholeForce, 1);
  VmAddBuiltin("DispFreeWholeForce", (sptr)vm_DispFreeWholeForce, 1);
  VmAddBuiltin("SallyGetSurplus", (sptr)vm_SallyGetSurplus, 0);
  VmAddBuiltin("SallySetByPos", (sptr)vm_SallySetByPos, 2);
  VmAddBuiltin("SallySetByGroup", (sptr)vm_SallySetByGroup, 1);
  VmAddBuiltin("SallyAddByPos", (sptr)vm_SallyAddByPos, 2);
  VmAddBuiltin("SallyAddByGroup", (sptr)vm_SallyAddByGroup, 1);
  VmAddBuiltin("SelectAuxiliary", (sptr)vm_SelectAuxiliary, 1);
  VmAddBuiltin("report", (sptr)vm_report, 1);
  VmAddBuiltin("StaffRoll", (sptr)vm_StaffRoll, 1);
  VmAddBuiltin("WarRecord", (sptr)vm_WarRecord, 1);
  VmAddBuiltin("IndividualWarRecord", (sptr)vm_IndividualWarRecord, 1);
  VmAddBuiltin("WaitPressAnyKey", (sptr)vm_WaitPressAnyKey, 0);
  VmAddBuiltin("MSEC2FRAME", (sptr)vm_MSEC2FRAME, 1);
  VmAddBuiltin("FRAME2MSEC", (sptr)vm_FRAME2MSEC, 1);
  VmAddBuiltin("dump", (sptr)vm_dump, 0);
  VmAddBuiltin("UnitDispReload", (sptr)vm_UnitDispReload, 0);
  VmAddBuiltin("MapUpdate", (sptr)vm_MapUpdate, 0);
  VmAddBuiltin("_mf1", (sptr)vm__mf1, 0);
  VmAddBuiltin("_mf2", (sptr)vm__mf2, 0);
  VmAddBuiltin("_intr", (sptr)vm__intr, 0);
  VmAddBuiltin("MCResult", (sptr)vm_MCResult, 0);
  VmAddBuiltin("SuspendEvent", (sptr)vm_SuspendEvent, 0);
  VmAddBuiltin("ResumeEvent", (sptr)vm_ResumeEvent, 0);
  VmAddBuiltin("TutorialResume", (sptr)vm_TutorialResume, 0);
  VmAddBuiltin("Complete18", (sptr)vm_Complete18, 1);
  VmAddBuiltin("BeginFinale", (sptr)vm_BeginFinale, 0);
  VmAddBuiltin("EndFinale", (sptr)vm_EndFinale, 0);
  VmAddBuiltin("IsE3Version", (sptr)vm_IsE3Version, 0);
}

s32 vm_IsE3Version(void) {
  return 0;
}

s32 vm_EndFinale(void) {
  PadUnlock(PLAYER_PAD, PAD_ALL_KEYS);
  lbl_803753B0 &= ~EVENT_FINALE;
  return 1;
}

// the last scenes play without the pad
s32 vm_BeginFinale(void) {
  PadLock(PLAYER_PAD, PAD_ALL_KEYS);
  lbl_803753B0 |= EVENT_FINALE;
  return 1;
}

static inline u8 is_50_hz(void) {
  u8 RESULT = 0;
  if ((lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60)) && !(lbl_80376554 & DISPLAY_PAL_60)) {
    RESULT = 1;
  }
  return RESULT;
}

// how long a frame is, in milliseconds
static inline f32 frame_time(void) {
  if (is_50_hz()) {
    return 20.0f;
  }
  return 1000.0f / 60.0f;
}

static inline s32 multiply(s32 VALUE, f32 FACTOR) {
  return VALUE * FACTOR;
}

static inline s32 divide(s32 VALUE, f32 DIVISOR) {
  return VALUE / DIVISOR;
}

#pragma push
#pragma optimization_level 2
s32 vm_FRAME2MSEC(s32 FRAMES) {
  return multiply(FRAMES, frame_time());
}

s32 vm_MSEC2FRAME(s32 MILLISECONDS) {
  return divide(MILLISECONDS, frame_time());
}
#pragma pop

s32 vm_WaitPressAnyKey(void) {
  ProcStartBlocking(lbl_80297230, EventGetParent());
  VmYield();
  return 1;
}

void WaitPressAnyKeyTick(Proc802B0BB8 *PROC) {
  s32 HELD = PLAYER_PAD->held;
  if (HELD & (PLAYER_PAD->prev ^ HELD) & PAD_ALL_KEYS) {
    ProcWake(PROC);
  }
}

s32 vm_IndividualWarRecord(s32 MILLISECONDS) {
  UnitRecordsStart(divide(MILLISECONDS, frame_time()), EventGetParent());
  VmYield();
  return 1;
}

s32 vm_WarRecord(s32 MILLISECONDS) {
  ChapterRecordsStart(divide(MILLISECONDS, frame_time()), EventGetParent());
  VmYield();
  return 1;
}

s32 vm_StaffRoll(s32 MILLISECONDS) {
  StaffRollStart(divide(MILLISECONDS, frame_time()), EventGetParent());
  VmYield();
  return 1;
}

s32 vm_report(const char *TEXT) {
  if (PORT_MEM1_OUT(TEXT)) {
    return 0;
  }
  OSReport(TEXT);
  return 1;
}

// where the player can put units before the battle: a list of tiles the script names, or a single tile. the first two add
// to the list, the next two begin a new one
s32 vm_SallyAddByGroup(sptr GROUP) {
  BMAddSallyGroup((SallyList *)&lbl_8033A708, (void *)GROUP);
  return 1;
}

s32 vm_SallyAddByPos(s32 X, s32 Y) {
  BMAddSallyPlace((SallyList *)&lbl_8033A708, X, Y);
  return 1;
}

s32 vm_SallySetByGroup(sptr GROUP) {
  BMSetSallyGroup((SallyList *)&lbl_8033A708, (void *)GROUP);
  return 1;
}

s32 vm_SallySetByPos(s32 X, s32 Y) {
  BMSetSallyPlace((SallyList *)&lbl_8033A708, X, Y);
  return 1;
}

u8 vm_SallyGetSurplus(void) {
  return lbl_8033A708.F56;
}

// a part of chapter 18 is won: the map goes on with the next one (BMapRunPartOpening)
s32 vm_Complete18(s32 PART) {
  u8 STATE;

  STATE = 0;
  switch (PART) {
  case 1:
    STATE = 5;
    break;
  case 2:
    STATE = 6;
    break;
  case 3:
    STATE = 7;
    break;
  }
  lbl_8033A708.SAVE_PLACE = STATE;
  // BMAP_AT_PART_WON
  BMapGoto(2);
  ProcEndByName("E_BMapPlph");
  ProcEndScript(lbl_802987A8);
  return 1;
}

s32 vm_intplGetValue(s32 TYPE, s32 FROM, s32 TO, s32 TIME, s32 LENGTH) {
  return Ease(TYPE, FROM, TO, TIME, LENGTH);
}

// suspends the game: opens the memory card, writes the save and closes the card
s32 vm__intr(void) {
  ProcStartBlocking(lbl_80297204, EventGetParent());
  VmYield();
  return 1;
}

void SuspendCardClose(void) {
  CardClose(&MEMORY_CARD);
}

void SuspendCardSave(sptr PROC) {
  if (vm_MCResult() < 0) {
    ProcWake((Proc802B0BB8 *)PROC);
    return;
  }
  CardWriteSuspend(&MEMORY_CARD, PROC);
}

void SuspendCardOpen(sptr PROC) {
  CardOpen(&MEMORY_CARD, (void *)PROC, 1);
}

s32 vm_SelectAuxiliary(uptr GROUP) {
  if (PORT_MEM1_OUT(GROUP)) {
    return 0;
  }
  AuxiliaryOpen((char *)GROUP, EventGetParent());
  VmYield();
  return 1;
}

s32 vm_DispFreeWholeForce(s32 FACTION) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION].first;
  while (UNIT != NULL) {
    Unit802BB9C4 *NEXT = UNIT->NEXT;
    UnitFreeModel(UNIT, 0);
    UNIT = NEXT;
  }
  return 1;
}

s32 vm_DispLoadWholeForce(s32 FACTION) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION].first;
  while (UNIT != NULL) {
    Unit802BB9C4 *NEXT = UNIT->NEXT;
    UnitLoadModel(UNIT, 0);
    UNIT = NEXT;
  }
  return 1;
}

s32 vm_DispPreLoadWholeForce(s32 FACTION) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION].first;
  while (UNIT != NULL) {
    Unit802BB9C4 *NEXT = UNIT->NEXT;
    UnitRequestModel(UNIT, 0);
    UNIT = NEXT;
  }
  return 1;
}

s32 vm_Join(uptr GROUP) {
  if (PORT_MEM1_OUT(GROUP)) {
    return 0;
  }
  DisposMakeUnits(GROUP, FACTION_ABSENT);
  DisposLoadModels((void *)GROUP);
  return 1;
}

u8 vm_CheckAttackable(u8 UNIT_ID) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);

  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  return UnitCanReachEnemy(UNIT);
}

u8 vm_Check(void) {
  return lbl_80329FC0.CHECKING;
}

s32 vm_UnitsInitialize(void) {
  UnitsFreeModels();
  BattleClear(&lbl_8033AEAC);
  UnitsInitialize();
  MapUpdateUnits(&lbl_802D49F8);
  return 1;
}

s32 vm_UnitDispReload(void) {
  UnitsFreeModels();
  UnitsLoadModelsOnMap();
  UnitsUpdatePlaces();
  return 1;
}

// AllPush puts the whole state of the game aside, as a save would hold it, and leaves an empty one. AllPop brings it back
s32 vm_AllPop(void) {
  u8 WORK[0x78];

  EventFlagsLeaveChapter(&lbl_8033A708.EVENT_FLAGS);
  UnitsFreeModels();
  GameStatePop(WORK, PUSHED_STATE);
  ArenaFree((u8 *)PUSHED_STATE);
  PUSHED_STATE = NULL;
  return 1;
}

s32 vm_AllPush(void) {
  u8 WORK[0x78];

  PUSHED_STATE = ArenaAlloc(SAVE_BUFFER_CAPACITY, "", 0);
#ifndef __MWERKS__
  if (PUSHED_STATE == NULL) {
    return 0;
  }
#endif
  GameStatePush(WORK, (u8 *)PUSHED_STATE);
  UnitsFreeModels();
  BattleClear(&lbl_8033AEAC);
  UnitsInitialize();
  MapUpdateUnits(&lbl_802D49F8);
  EventFlagsLeaveChapter(&lbl_8033A708.EVENT_FLAGS);
  MapObjectsClear(&MAP_OBJECTS);
  ConvoyClear(CONVOY_ITEMS);
  ForgeRecordsClear(FORGE_RECORDS_TABLE);
  MapUpdateUnits(&lbl_802D49F8);
  return 1;
}

static inline void close_stream(Stream8028E1BC *STREAM) {
#ifdef __MWERKS__
  STREAM->VT = VTABLE_ADDRESS_8028E1BC(__vt__9V8028E1BC);
  if (STREAM->OWNED) {
    ArenaFree((u8 *)STREAM->BEGIN);
    STREAM->BEGIN = NULL;
    STREAM->OWNED = 0;
  }
#else
  port_destroy_memory_stream(STREAM, -1);
#endif
}

static inline void close_read_stream(Stream8028E1BC *STREAM) {
#ifdef __MWERKS__
  STREAM->VT = STATIC_VTABLE(__vt__9V8028E1D0);
#endif
  close_stream(STREAM);
}

static inline void close_write_stream(Stream8028E1BC *STREAM) {
#ifdef __MWERKS__
  STREAM->VT = VTABLE_ADDRESS8028EBB8(__vt__9V8028EBB8);
#endif
  close_stream(STREAM);
}

// the same for the units and the forge records alone. UnitsPop also works out the map again
s32 vm_UnitsPopWithoutMap(void) {
  Stream8028E1BC STREAM;

  UnitsFreeModels();
  __ct__9V8028E1D0FPCc(&STREAM, (const char *)PUSHED_STATE);
  UnitsLoad(&STREAM);
  ForgeRecordsLoad(FORGE_RECORDS_TABLE, &STREAM);
  UnitsLoadModelsOnMap();
  UnitsUpdatePlaces();
  ArenaFree((u8 *)PUSHED_STATE);
  PUSHED_STATE = NULL;
  close_read_stream(&STREAM);
  return 1;
}

s32 vm_UnitsPop(void) {
  Stream8028E1BC STREAM;

  UnitsFreeModels();
  __ct__9V8028E1D0FPCc(&STREAM, (const char *)PUSHED_STATE);
  UnitsLoad(&STREAM);
  ForgeRecordsLoad(FORGE_RECORDS_TABLE, &STREAM);
  vm_MapUpdate();
  UnitsLoadModelsOnMap();
  UnitsUpdatePlaces();
  ArenaFree((u8 *)PUSHED_STATE);
  PUSHED_STATE = NULL;
  close_read_stream(&STREAM);
  return 1;
}

static inline Stream8028E1BC *open_stream(Stream8028E1BC *STREAM, void *BUFFER, s32 SIZE) {
#ifdef __MWERKS__
  STREAM->VT = VTABLE_ADDRESS_8028E1BC(__vt__9V8028E1BC);
  STREAM->CUR = 0;
  STREAM->BEGIN = NULL;
  STREAM->SIZE = 0;
  STREAM->OWNED = 0;
  STREAM->VT = VTABLE_ADDRESS8028EBB8(__vt__9V8028EBB8);
  STREAM->OWNED = 0;
  STREAM->BEGIN = BUFFER;
  STREAM->CUR = (u8 *)BUFFER;
#else
  port_open_memory_stream(STREAM, BUFFER);
#endif
  STREAM->SIZE = SIZE;
  return STREAM;
}

#pragma push
#pragma opt_propagation off
s32 vm_UnitsPush_Uninitialize(void) {
  Stream8028E1BC STREAM;
  void *BUFFER;

  BUFFER = ArenaAlloc(SAVE_BUFFER_CAPACITY, "", 0);
  PUSHED_STATE = BUFFER;
  UnitsSave((sptr)open_stream(&STREAM, BUFFER, SAVE_STREAM_CAPACITY));
  ForgeRecordsSave(FORGE_RECORDS_TABLE, &STREAM);
  close_write_stream(&STREAM);
  return 1;
}

s32 vm_UnitsPush(void) {
  Stream8028E1BC STREAM;

  PUSHED_STATE = ArenaAlloc(SAVE_BUFFER_CAPACITY, "", 0);
  UnitsSave((sptr)open_stream(&STREAM, PUSHED_STATE, SAVE_STREAM_CAPACITY));
  ForgeRecordsSave(FORGE_RECORDS_TABLE, &STREAM);
  UnitsInitialize();
  close_write_stream(&STREAM);
  return 1;
}
#pragma pop

// the card with the number and the name of a chapter
s32 vm_ChapterMoviePlay(s32 CHAPTER) {
  if (lbl_803753B0 & EVENT_SKIPPED) {
    return 0;
  }
#ifdef __MWERKS__
  MoviePlay("movie/chapter.thp", 0, 1);
#else
  static char PATH[] = "movie/chapter.thp";
  MoviePlay(PATH, 0, 1);
#endif
  ChapterNameShow(CHAPTER);
  ProcStartBlocking(lbl_802971DC, EventGetParent());
  VmYield();
  return 1;
}

s32 vm_MoviePlay(uptr PATH) {
  if (PORT_MEM1_OUT(PATH)) {
    return 0;
  }
  if (lbl_803753B0 & EVENT_SKIPPED) {
    return 0;
  }
  MoviePlay((char *)PATH, 0, 1);
  ProcStartBlocking(lbl_802971DC, EventGetParent());
  VmYield();
  return 1;
}

void MovieWaitTick(Proc802B0BB8 *PROC) {
  if (MovieIsPlaying() == 0 || (lbl_803753B0 & EVENT_SKIPPED) || PORT_CARD_DONE(port_chapter_card_gone())) {
    ProcWake(PROC);
  }
}

static inline u8 runs_at_50_hz(void) {
  s32 RESULT = (lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60)) != 0;
  if (RESULT) {
    RESULT = !(lbl_80376554 & DISPLAY_PAL_60);
  }
  return RESULT;
}

s32 vm_WaitM(s32 MILLISECONDS) {
  f32 LENGTH;
  s32 FRAMES;

  LENGTH = runs_at_50_hz() ? 20.0f : 1000.0f / 60.0f;
  VmYield();
  if (lbl_803753B0 & EVENT_SKIPPED) {
    return 0;
  }
  FRAMES = (f32)MILLISECONDS / LENGTH;
  if (FRAMES > 1) {
    WaitFramesProc *PROC = PROC_VIEW_OF(WaitFramesProc, ProcStartBlocking(lbl_802971C4, EventGetParent()));
    PROC->W.FRAMES = PORT_EVENT_WAIT(FRAMES, MILLISECONDS) - 1;
  }
  return 1;
}

s32 vm_WaitF(s32 FRAMES) {
  VmYield();
  if (lbl_803753B0 & EVENT_SKIPPED) {
    return 0;
  }
  if (FRAMES > 1) {
    WaitFramesProc *PROC = PROC_VIEW_OF(WaitFramesProc, ProcStartBlocking(lbl_802971C4, EventGetParent()));
    PROC->W.FRAMES = PORT_EVENT_WAIT(FRAMES, 0) - 1;
  }
  return 1;
}

void WaitFramesTick(WaitFramesProc *PROC) {
  PROC->W.FRAMES--;
  if (PROC->W.FRAMES < 0 || (lbl_803753B0 & EVENT_SKIPPED)) {
    ProcWake(PROC_OF(PROC));
  }
}

// the difficulty. easy counts as normal
u8 vm_Maniac(void) {
  return lbl_8033A708.DIFFICULTY == 2;
}

u8 vm_Hard(void) {
  return lbl_8033A708.DIFFICULTY == 1;
}

u8 vm_Normal(void) {
  s32 RESULT = 0;
  s32 DIFFICULTY = lbl_8033A708.DIFFICULTY;
  if (DIFFICULTY == 0 || DIFFICULTY == 3) RESULT = 1;
  return RESULT;
}

u8 vm_GetRank(void) {
  return lbl_8033A708.DIFFICULTY;
}

// the sounds of the map. further down is the music, in one of four slots, and slot 0 has the one of the map
s32 vm_ENVNoisyOff(void) {
  ENVNoisyOff();
  return 1;
}

s32 vm_ENVNoisyOn(void) {
  ENVNoisyOn();
  return 1;
}

s32 vm_ENVSilentOff(void) {
  ENVSilentOff();
  return 1;
}

s32 vm_ENVSilentOn(s32 TICKS) {
  s32 FADE = TICKS;
  if (FADE < 0) {
    FADE = 0;
  }
  ENVSilentOn(FADE);
  return 1;
}

s32 vm_ENVQuietOff(void) {
  ENVQuietOff();
  return 1;
}

s32 vm_ENVQuietOn(void) {
  ENVQuietOn();
  return 1;
}

s32 vm_SFXPlay(uptr LABEL) {
  if (PORT_MEM1_OUT(LABEL)) {
    return 0;
  }
  if (!(lbl_803753B0 & EVENT_SILENT)) {
    SFXPlay((char *)LABEL, 100);
  }
  return 1;
}

PORT_C_END
#pragma push
#pragma cplusplus on
extern "C" {
static inline Slot80339F08 *music_slot(u8 INDEX) {
  return &BGM_SLOTS[INDEX];
}

static inline u8 is_playing(Slot80339F08 *SLOT) {
  u8 RESULT = 0;
  if ((SLOT->FLAGS & SLOT_USED) && SLOT->is_active()) {
    RESULT = 1;
  }
  return RESULT;
}

static inline void resume_music(s32 INDEX, s32 MILLISECONDS) {
  Slot80339F08 *SLOT = music_slot(INDEX);
  if (is_playing(SLOT)) {
    SoundResume(SLOT, MILLISECONDS);
  }
  if (INDEX == 0) {
    SoundMapMusicOn();
    SoundFadeTo((u8 *)SLOT, 100, (s16)MILLISECONDS);
  }
}

static inline void stop_music(s32 INDEX, s32 MILLISECONDS) {
  Slot80339F08 *SLOT = music_slot(INDEX);
  if (is_playing(SLOT)) {
    SoundStop(SLOT, MILLISECONDS);
  }
}

// back to the music of the map
s32 vm_BGMResume(void) {
  BGMQuietOff();
  resume_music(0, 200);
  stop_music(1, 200);
  stop_music(2, 200);
  stop_music(3, 200);
  return 1;
}

s32 vm_BGMQuietOff(void) {
  BGMQuietOff();
  return 1;
}

s32 vm_BGMQuietOn(void) {
  BGMQuietOn();
  return 1;
}

s32 vm_BGMCont(s32 INDEX, s32 MILLISECONDS) {
  resume_music(INDEX, MILLISECONDS);
  return 1;
}

s32 vm_BGMMute(s32 INDEX, s32 MILLISECONDS) {
  Slot80339F08 *SLOT = music_slot(INDEX);
  if (is_playing(SLOT)) {
    SoundPause(SLOT, MILLISECONDS);
  }
  if (INDEX == 0) {
    SoundMapMusicOff();
  }
  return 1;
}

s32 vm_BGMFadeOut(s32 INDEX, s32 MILLISECONDS) {
  Slot80339F08 *SLOT = music_slot(INDEX);
  if (is_playing(SLOT)) {
    SoundStop(SLOT, MILLISECONDS);
  }
  if (INDEX == 0) {
    SoundMapMusicOff();
  }
  return 1;
}

s32 vm_BGMFadeIn(s32 INDEX, uptr LABEL, s32 MILLISECONDS) {
  if (PORT_MEM1_OUT(LABEL)) return 0;
  if (!(lbl_803753B0 & EVENT_SILENT)) {
    BGMPlayIn(INDEX, (char *)LABEL, 100, MILLISECONDS);
    DebugPrint("%s\202\360\203C\203x\203\223\203g\203R\203}\203\223\203h\202\305BGMFadeIn()\202\265\202\334\202\265\202\275\012", LABEL);
  }
  if (INDEX == 0) SoundMapMusicOn();
  return 1;
}

s32 vm_BGMStop(s32 INDEX) {
  stop_music(INDEX, 1);
  if (INDEX == 0) {
    SoundMapMusicOff();
  }
  return 1;
}

}
#pragma pop
PORT_C_BEGIN

s32 vm_BGMSetVol(s32 INDEX, s32 LEVEL, s32 MILLISECONDS) {
  SoundFadeTo((u8 *)&BGM_SLOTS[(u8)INDEX], LEVEL, MILLISECONDS);
  return 1;
}

s32 vm_BGMPlayVol(s32 INDEX, uptr LABEL, s32 LEVEL) {
  if (PORT_MEM1_OUT(LABEL)) return 0;
  if (!(lbl_803753B0 & EVENT_SILENT)) {
    BGMPlayIn(INDEX, (char *)LABEL, LEVEL, 1);
    DebugPrint("%s\202\360\203C\203x\203\223\203g\203R\203}\203\223\203h\202\305BGMPlayVol()\202\265\202\334\202\265\202\275\012", LABEL);
  }
  if (INDEX == 0) SoundMapMusicOn();
  return 1;
}

s32 vm_BGMPlay(s32 INDEX, uptr LABEL) {
  if (PORT_MEM1_OUT(LABEL)) return 0;
  if (!(lbl_803753B0 & EVENT_SILENT)) {
    BGMPlayIn(INDEX, (char *)LABEL, 100, 1);
    DebugPrint("%s\202\360\203C\203x\203\223\203g\203R\203}\203\223\203h\202\305BGMPlay()\202\265\202\334\202\265\202\275\012", LABEL);
  }
  if (INDEX == 0) SoundMapMusicOn();
  return 1;
}

// the small map of the status screen, which a script can show over a scene
s32 vm_JyokyoMapDelete(void) {
  MapPictureFreeCurrent();
  return 1;
}

s32 vm_JyokyoMapHide(void) {
  JyokyoMapHide();
  return 1;
}

s32 vm_JyokyoMapEnemyOn(void) {
  JyokyoMapEnemyOn();
  return 1;
}

s32 vm_JyokyoMapPlayerOn(void) {
  JyokyoMapPlayerOn();
  return 1;
}

s32 vm_JyokyoMapShow(void) {
  JyokyoMapShow(EventGetParent());
  return 1;
}

s32 vm_JyokyoMapCapture(void) {
  JyokyoMapCapture();
  ProcStartBlocking(lbl_802971B0, EventGetParent());
  VmYield();
  VmYieldThread(&lbl_8032A060);
  return 1;
}

void JyokyoMapCaptureWaitTick(Proc802B0BB8 *PROC) {
  if (ProcFindByName("E_JyokyoMapCapture") == 0) {
    ProcWake(PROC);
  }
}

// objects on the tiles of the map (MapEventKind)
s32 vm_SetRock(s32 X, s32 Y, s32 DIRECTION, s32 ROUTE) {
  MapObjectAddRock(&MAP_OBJECTS, X, Y, DIRECTION, ROUTE);
  return 1;
}

s32 vm_SetPit(s8 X, s8 Y) {
  MapObjectAdd((char *)&MAP_OBJECTS, (s8)X, (s8)Y, MAP_EVENT_PITFALL, 0);
  return 1;
}

s32 vm_SetShooter(s32 X, s32 Y, s32 FACING, sptr IID) {
  MapObjectAddShooter(&MAP_OBJECTS, X, Y, FACING, (ItemRec *)ItemGetByIID((const char *)IID));
  return 1;
}

static inline s32 add_object(s8 X, s8 Y, s32 KIND, s32 ARGUMENT, s8 HP, s8 MAX_HP) {
  EvEntry80335B58 *OBJECT = (EvEntry80335B58 *)MapObjectAdd((char *)&MAP_OBJECTS, (s8)X, (s8)Y, KIND, ARGUMENT);
  OBJECT->HP = HP;
  OBJECT->MAX_HP = MAX_HP;
  OBJECT->f6 = 0;
  OBJECT->ROUTE = 0;
  return 1;
}

s32 vm_SetFragile(s8 X, s8 Y, u8 HP) {
  return add_object(X, Y, MAP_EVENT_FRAGILE, 0, HP, HP);
}

s32 vm_AddTT(s8 X, s8 Y, s32 KIND, s32 ARGUMENT, s8 BYTE4, s8 BYTE5) {
  EvEntry80335B58 *OBJECT = (EvEntry80335B58 *)MapObjectAdd((char *)&MAP_OBJECTS, (s8)X, (s8)Y, KIND, ARGUMENT);
  OBJECT->HP = BYTE4;
  OBJECT->MAX_HP = BYTE5;
  OBJECT->f6 = 0;
  OBJECT->ROUTE = 0;
  return 1;
}

// a battle of the story: the strikes go as NetuzoSet said before
s32 vm_NetuzoBattle(s32 ATTACKER_ID, s32 DEFENDER_ID, s32 ON_MAP) {
  Unit802BB9C4 *DEFENDER;
  Unit802BB9C4 *ATTACKER;

  ATTACKER = unit_by_id(ATTACKER_ID);
  DEFENDER = unit_by_id(DEFENDER_ID);
  BattleSetUpUnits(&lbl_8033AEAC, ATTACKER, DEFENDER);
  BattleFight(&lbl_8033AEAC, MIND_ATTACK);
  BattleLogPrint(&lbl_8033AEAC.log);
  if ((u8)ON_MAP != 0) {
    lbl_8033AEAC.flagsS = (s32)(lbl_8033AEAC.flagsS | BATTLE_ON_MAP);
  } else {
    lbl_8033AEAC.flagsS = (s32)(lbl_8033AEAC.flagsS & ~BATTLE_ON_MAP);
  }
  ProcStartBlocking(lbl_80297198, EventGetParent());
  VmYield();
  return 1;
}

s32 vm_NetuzoSet(s32 STEP, u8 WHAT, s16 VALUE) {
  lbl_802FA298.flag = 1;
  lbl_802FA298.bytes[STEP] = WHAT;
  lbl_802FA298.halves[STEP] = VALUE;
  return 1;
}

s32 vm_NetuzoInit(void) {
  u32 i;
  lbl_802FA298.flag = 0;
  lbl_802FA298.pos = 0;
  for (i = 0; i < 0x20; i++) {
    lbl_802FA298.bytes[i] = 0;
    lbl_802FA298.halves[i] = 0;
  }
  return 1;
}

// the buttons that count, for the lessons
s32 vm_PadResetMask(s8 *KEYS) {
  PadUnlock(PLAYER_PAD, PadMaskFromText(KEYS));
  return 0;
}

s32 vm_PadSetMask(s8 *KEYS) {
  PadLock(PLAYER_PAD, PadMaskFromText(KEYS));
  return 0;
}

// the buttons that a text names, a letter for each, and the directions as they lie on a number pad
u32 PadMaskFromText(s8 *KEYS) {
  u32 MASK = 0;

  while (*KEYS != 0) {
    switch (*KEYS) {
    case '2':
      MASK |= PAD_ANY_DOWN;
      break;
    case '4':
      MASK |= PAD_ANY_LEFT;
      break;
    case '6':
      MASK |= PAD_ANY_RIGHT;
      break;
    case '8':
      MASK |= PAD_ANY_UP;
      break;
    case 'A':
      MASK |= PAD_KEY_A;
      break;
    case 'B':
      MASK |= PAD_KEY_B;
      break;
    case 'X':
      MASK |= PAD_KEY_X;
      break;
    case 'Y':
      MASK |= PAD_KEY_Y;
      break;
    case 'Z':
      MASK |= PAD_KEY_Z;
      break;
    case 'L':
      MASK |= PAD_KEY_L;
      break;
    case 'R':
      MASK |= PAD_KEY_R;
      break;
    case 'S':
      MASK |= PAD_KEY_START;
      break;
    case '*':
      MASK |= 0xFFFFFFFF;
      break;
    }
    KEYS++;
  }
  return MASK;
}

s32 vm_ProcExists(uptr NAME) {
  if (PORT_MEM1_OUT(NAME)) {
    return 0;
  }
#ifdef __MWERKS__
  return (s32)ProcFindByName((const char *)NAME);
#else
  // the original pushes the proc pointer, which isn't a game address on the host. scripts only test it for zero
  return ProcFindByName((const char *)NAME) != NULL;
#endif
}

s32 vm_ProcKill(uptr NAME) {
  if (PORT_MEM1_OUT(NAME)) {
    return 0;
  }
  ProcEndByName((const char *)NAME);
  return 0;
}

// how long a wipe, a flash and a fade take when the script leaves it to the game (a negative time), in milliseconds
#define WIPE_TIME 2000
#define FLASH_TIME 500
#define FADE_TIME 500

u8 vm_isWipe(void) {
  return WipeIsRunning();
}

s32 vm_WipeWait(void) {
  if ((u8)WipeIsRunning()) {
    ProcStartBlocking(lbl_80297184, EventGetParent());
    VmYield();
    VmYieldThread(&lbl_8032A060);
  }
  return 1;
}

void WipeWaitTick(sptr PROC) {
  if ((u8)WipeIsRunning() == 0) {
    ProcWake((Proc802B0BB8 *)PROC);
  }
}

s32 vm_WipeEnd(void) {
  WipeEnd();
  return 1;
}

s32 vm_WipeIn(s32 MILLISECONDS) {
  s32 TIME = MILLISECONDS;
  if (TIME < 0) {
    TIME = WIPE_TIME;
  }
  WipeIn(TIME);
  return 1;
}

s32 vm_WipeOut(s32 MILLISECONDS) {
  s32 TIME = MILLISECONDS;
  if (TIME < 0) {
    TIME = WIPE_TIME;
  }
  WipeOut(TIME);
  return 1;
}

u8 vm_isFlash(void) {
  return FlashIsRunning();
}

s32 vm_FlashWait(void) {
  if ((u8)FlashIsRunning()) {
    ProcStartBlocking(lbl_80297170, EventGetParent());
    VmYield();
    VmYieldThread(&lbl_8032A060);
  }
  return 1;
}

void FlashWaitTick(sptr PROC) {
  if ((u8)FlashIsRunning() == 0) {
    ProcWake((Proc802B0BB8 *)PROC);
  }
}

static inline s32 color_byte(s32 VALUE) {
  if (VALUE < 0) {
    VALUE = 0;
  }
  if (VALUE > 0xFF) {
    VALUE = 0xFF;
  }
  return VALUE;
}

s32 vm_Flash(s32 RED, s32 GREEN, s32 BLUE, s32 IN_MILLISECONDS, s32 OUT_MILLISECONDS) {
  s32 R = RED;
  s32 G = GREEN;
  s32 B = BLUE;
  s32 FADE_IN = IN_MILLISECONDS;
  s32 FADE_OUT = OUT_MILLISECONDS;
  R = color_byte(R);
  G = color_byte(G);
  B = color_byte(B);
  if (FADE_IN < 0) {
    FADE_IN = FLASH_TIME;
  }
  if (FADE_OUT < 0) {
    FADE_OUT = FLASH_TIME;
  }
  FlashStart((u8)R, (u8)G, (u8)B, FADE_IN, FADE_OUT);
  return 1;
}

u8 vm_isFading(void) {
  return (s32)FadeIsRunning();
}

s32 vm_Fade(s32 MODE, s32 MILLISECONDS) {
  s32 TIME = MILLISECONDS;
  if (TIME < 0) {
    TIME = FADE_TIME;
  }
  // the original has a byte for the time in FadeStart, and calls it here as if it took a whole number
  (*(void (*)(u8, s32))&FadeStart)(MODE, TIME);
  return 1;
}

// the names of places and other texts over a scene. a Hold stays until it is taken off by its number, the others for HOLD. those
// for the world map have a given width
#pragma push
#pragma use_lmw_stmw on
s32 vm_TimeiShowDir(s32 X, s32 Y, s32 STYLE, uptr KEY, s32 FADE_IN, s32 HOLD, s32 FADE_OUT) {
  if (PORT_MEM1_OUT(KEY)) {
    return 0;
  }
  PlaceNameShow(X, Y, STYLE, (sptr)KEY, FADE_IN, HOLD, FADE_OUT, EventGetParent());
  return 1;
}

s32 vm_TutShowKari(s32 X, s32 Y, uptr KEY, s32 FADE, s32 HOLD) {
  if (PORT_MEM1_OUT(KEY)) {
    return 0;
  }
  PlaceNameShowTutorial(X, Y, (sptr)KEY, FADE, HOLD, EventGetParent());
  return 1;
}

s32 vm_TimeiShowHoldOffAll(s32 FADE_OUT) {
  PlaceNameHideAll(FADE_OUT);
  return 1;
}

s32 vm_TimeiShowHoldOff(s8 NUMBER, s32 FADE_OUT) {
  PlaceNameHide((s8)NUMBER, FADE_OUT);
  return 1;
}

s32 vm_TimeiShowHoldGMap(s8 NUMBER, s16 X, s16 Y, s16 WIDTH, uptr KEY, s32 FADE_IN) {
  if (PORT_MEM1_OUT(KEY)) {
    return 0;
  }
  PlaceNameShowHoldOnMap(NUMBER, X, Y, WIDTH, (sptr)KEY, FADE_IN, EventGetParent());
  return 1;
}

s32 vm_TimeiShowGMap(s32 X, s32 Y, s32 WIDTH, uptr KEY, s32 FADE_IN, s32 HOLD, s32 FADE_OUT) {
  if (PORT_MEM1_OUT(KEY)) {
    return 0;
  }
  PlaceNameShowOnMap(X, Y, WIDTH, (sptr)KEY, FADE_IN, HOLD, FADE_OUT, EventGetParent());
  return 1;
}

s32 vm_TimeiShowHold(s32 NUMBER, s32 X, s32 Y, uptr KEY, s32 FADE_IN) {
  if (PORT_MEM1_OUT(KEY)) {
    return 0;
  }
  PlaceNameShowHold(NUMBER, X, Y, (sptr)KEY, FADE_IN, EventGetParent());
  return 1;
}

s32 vm_TimeiShow(s16 X, s16 Y, uptr KEY, s32 FADE_IN, s32 HOLD, s32 FADE_OUT) {
  if (PORT_MEM1_OUT(KEY)) {
    return 0;
  }
  PlaceNameShow((s16)X, (s16)Y, 1, (sptr)KEY, FADE_IN, HOLD, FADE_OUT, EventGetParent());
  return 1;
}
#pragma pop

s32 vm_DialogGetRes(void) {
  return vm_DialogResult();
}

s32 vm_Dialog4Items(uptr ITEM1, uptr ITEM2, uptr ITEM3, uptr ITEM4) {
  if (PORT_MEM1_OUT(ITEM1)) {
    return 0;
  }
  if (PORT_MEM1_OUT(ITEM2)) {
    return 0;
  }
  if (PORT_MEM1_OUT(ITEM3)) {
    return 0;
  }
  if (PORT_MEM1_OUT(ITEM4)) {
    return 0;
  }
  DialogOpen4Items((char *)ITEM1, (char *)ITEM2, (char *)ITEM3, (char *)ITEM4);
  VmYield();
  return 1;
}

s32 vm_Dialog3Items(uptr ITEM1, uptr ITEM2, uptr ITEM3) {
  if (PORT_MEM1_OUT(ITEM1)) {
    return 0;
  }
  if (PORT_MEM1_OUT(ITEM2)) {
    return 0;
  }
  if (PORT_MEM1_OUT(ITEM3)) {
    return 0;
  }
  DialogOpen3Items((void *)ITEM1, (void *)ITEM2, (void *)ITEM3);
  VmYield();
  return 1;
}

s32 vm_Dialog2Items(uptr ITEM1, uptr ITEM2) {
  if (PORT_MEM1_OUT(ITEM1)) {
    return 0;
  }
  if (PORT_MEM1_OUT(ITEM2)) {
    return 0;
  }
  DialogOpen2Items((void *)ITEM1, (void *)ITEM2);
  VmYield();
  return 1;
}

// td shows a text of a lesson, tde hands the map over to the player until the next one
s32 vm_tde(void) {
  lbl_803753B0 |= EVENT_SUSPENDED;
  return 1;
}

s32 vm_td(void *KEY) {
  if (PORT_MEM1_OUT(KEY)) {
    return 0;
  }
  if (strchr(MessageGet((char *)KEY), '\n') == NULL) {
    DialogOpen(ProcFindByName("E_TutEvent"), KEY, 0, 0);
  } else {
    DialogOpenLines(ProcFindByName("E_TutEvent"), KEY, 0, 0);
  }
  VmYield();
  VmYieldThread(&lbl_8032A060);
  lbl_803753B0 &= ~EVENT_RECORDED_PAD;
  lbl_803753B0 &= ~EVENT_SUSPENDED;
  return 0;
}

s32 vm_DialogTutorial(uptr KEY) {
  if (PORT_MEM1_OUT(KEY)) {
    return 0;
  }
  DialogTutorialOpen(EventGetParent(), KEY, 0, 0);
  VmYield();
  return 0;
}

s32 vm_Dialog(uptr KEY) {
  if (PORT_MEM1_OUT(KEY)) {
    return 0;
  }
  DialogOpen(EventGetParent(), (void *)KEY, 0, 0);
  VmYield();
  return 0;
}

s32 vm_DialogDirect(uptr TEXT) {
  if (PORT_MEM1_OUT(TEXT)) {
    return 0;
  }
  DialogOpen(EventGetParent(), (void *)TEXT, 0, 0);
  VmYield();
  return 0;
}

// the world map of the narration. there is room for two, each with a name. a pen draws a route, a region is a country that lights
// up, points and flags are marks
#define FIND_WORLD_MAP(MAP, NAME) \
  if (PORT_MEM1_OUT(NAME)) { \
    return 0; \
  } \
  if (lbl_803753B0 & EVENT_SKIPPED) { \
    return 0; \
  } \
  MAP = GMapFind(NAME); \
  if (MAP == NULL) { \
    return 0; \
  }

s32 vm_GMapFlagMarkOffAll(uptr NAME) {
  GMap *MAP;

  FIND_WORLD_MAP(MAP, (char *)NAME)
  GMapFlagOffAll(MAP);
  return 1;
}

s32 vm_GMapFlagMarkOff(uptr NAME, s32 INDEX) {
  GMap *MAP;

  FIND_WORLD_MAP(MAP, (char *)NAME)
  GMapFlagOff(MAP, INDEX);
  return 1;
}

s32 vm_GMapFlagMarkOn(uptr NAME, s32 INDEX, s32 X, s32 Y, s32 PICTURE) {
  GMap *MAP;

  FIND_WORLD_MAP(MAP, (char *)NAME)
  GMapFlagOn(MAP, INDEX, X, Y, PICTURE);
  return 1;
}

s32 vm_GMapRegionFlashOnOff(uptr NAME, s32 INDEX, s32 ON) {
  GMap *MAP;

  FIND_WORLD_MAP(MAP, (char *)NAME)
  GMapRegionFlash(MAP, INDEX, ON != 0);
  return 1;
}

s32 vm_GMapRegionFlashOnce(uptr NAME, s32 INDEX) {
  GMap *MAP;

  FIND_WORLD_MAP(MAP, (char *)NAME)
  GMapRegionFlashOnce(MAP, INDEX);
  return 1;
}

s32 vm_GMapRegionOffAll(uptr NAME) {
  GMap *MAP;

  FIND_WORLD_MAP(MAP, (char *)NAME)
  GMapRegionOffAll(MAP);
  return 1;
}

s32 vm_GMapRegionOff(uptr NAME, s32 INDEX) {
  GMap *MAP;

  FIND_WORLD_MAP(MAP, (char *)NAME)
  GMapRegionOff(MAP, INDEX);
  return 1;
}

s32 vm_GMapRegionOnSkipFlash(uptr NAME, s32 INDEX) {
  GMap *MAP;

  FIND_WORLD_MAP(MAP, (char *)NAME)
  GMapRegionOnSkipFlash(MAP, INDEX);
  return 1;
}

s32 vm_GMapRegionOn(uptr NAME, s32 INDEX) {
  GMap *MAP;

  FIND_WORLD_MAP(MAP, (char *)NAME)
  GMapRegionOn(MAP, INDEX);
  return 1;
}

s32 vm_GMapPointOffAll(uptr NAME) {
  GMap *MAP;

  FIND_WORLD_MAP(MAP, (char *)NAME)
  GMapPointOffAll(MAP);
  return 1;
}

s32 vm_GMapPointOff(uptr NAME, s32 INDEX) {
  GMap *MAP;

  FIND_WORLD_MAP(MAP, (char *)NAME)
  GMapPointOff(MAP, INDEX);
  return 1;
}

PORT_C_END
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" {
s32 vm_GMapPointOn(uptr NAME, s32 INDEX, s32 X, s32 Y, s32 PERCENT, u32 RGB) {
  GMap *MAP;

  FIND_WORLD_MAP(MAP, (char *)NAME)
  {
    GXColor PASSED;
    GXColor COLOR = POINT_COLOR;
    COLOR.r = RGB >> 16;
    COLOR.g = RGB >> 8;
    COLOR.b = RGB;
    PASSED = COLOR;
    GMapPointOn(MAP, INDEX, X, Y, PASSED, 0.01f * PERCENT);
  }
  return 1;
}
}
#pragma pop
PORT_C_BEGIN

s32 vm_GMapPenDarkOnOff(uptr NAME, s32 INDEX, s32 ON) {
  GMap *MAP;

  FIND_WORLD_MAP(MAP, (char *)NAME)
  GMapPenDark(MAP, INDEX, ON != 0);
  return 1;
}

s32 vm_GMapPenDispOnOff(uptr NAME, s32 ON) {
  GMap *MAP;

  FIND_WORLD_MAP(MAP, (char *)NAME)
  GMapPenShow(MAP, ON != 0);
  return 1;
}

s32 vm_GMapPenReset(uptr NAME, s32 INDEX) {
  GMap *MAP;

  FIND_WORLD_MAP(MAP, (char *)NAME)
  GMapPenReset(MAP, INDEX);
  return 1;
}

s32 vm_GMapPenDrawWait(uptr NAME) {
  GMap *MAP;
  PenDrawWaitProc *PROC;

  FIND_WORLD_MAP(MAP, (char *)NAME)
  PROC = PROC_VIEW_OF(PenDrawWaitProc, ProcStartBlocking(lbl_8029715C, EventGetParent()));
  VmYield();
  VmYieldThread(&lbl_8032A060);
  PROC->W.SLOT = MAP;
  return 1;
}

// waits until none of the three pens draws (0x100 for the first one)
void PenDrawWaitTick(PenDrawWaitProc *PROC) {
  s32 i;
  for (i = 0; i < 3; i++) {
    if (PROC->W.SLOT->FLAGS & (GMAP_PEN_DRAWS << i)) {
      return;
    }
  }
  ProcWake(PROC_OF(PROC));
}

s32 vm_GMapPenDraw1Seq(uptr NAME, s32 INDEX) {
  GMap *MAP;

  FIND_WORLD_MAP(MAP, (char *)NAME)
  GMapPenDraw(MAP, INDEX);
  return 1;
}

// pictures laid out in a file (rect_host.inc), each known by its name. the calls also take the name of a world map
#define IS_WORLD_MAP(NAME) (strncmp((const char *)(NAME), "RID_GMAP", 8) == 0)

static inline T_80109490 *find_rect(uptr NAME) {
  return (T_80109490 *)RectFind((char *)NAME);
}

s32 vm_RectFadeOutDelete(uptr NAME, s32 TICKS) {
  T_80109490 *RECT;

  if (PORT_MEM1_OUT(NAME)) {
    return 0;
  }
  RECT = find_rect(NAME);
  if (RECT == NULL) {
    return 0;
  }
  RectFadeOutDelete((u8 *)RECT, (u8)TICKS);
  return 1;
}

s32 vm_RectFadeOut(char *NAME, s32 TICKS) {
  T_80109490 *RECT;
  GMap *MAP;

  if (PORT_MEM1_OUT(NAME)) {
    return 0;
  }
  if (!IS_WORLD_MAP(NAME)) {
    RECT = find_rect((uptr)NAME);
    if (RECT == NULL) {
      return 0;
    }
    RectFadeOut((u8 *)RECT, TICKS);
    return 1;
  }
  MAP = GMapFind(NAME);
  if (MAP == NULL) {
    return 0;
  }
  GMapFadeOut(MAP, TICKS);
  return 1;
}

s32 vm_RectFadeIn(char *NAME, s32 TICKS) {
  T_80109490 *RECT;
  GMap *MAP;

  if (PORT_MEM1_OUT(NAME)) {
    return 0;
  }
  if (!IS_WORLD_MAP(NAME)) {
    RECT = find_rect((uptr)NAME);
    if (RECT == NULL) {
      return 0;
    }
    RectFadeIn((u8 *)RECT, TICKS);
    return 1;
  }
  MAP = GMapFind(NAME);
  if (MAP == NULL) {
    return 0;
  }
  GMapFadeIn(MAP, TICKS);
  return 1;
}

s32 vm_RectMoveOffset(void *NAME, s32 X, s32 Y, s32 TICKS, s32 ARG4) {
  return RectStartMove((uptr)NAME, X, Y, TICKS, ARG4, 1.0f);
}

// moves a picture so that a place on it comes to the middle of the screen, and scales it
void vm_RectMove(void *NAME, s32 X, s32 Y, s32 PERCENT, s32 TICKS, s32 ARG5) {
  f32 SCALE;

  SCALE = (f32)PERCENT / 100.0f;
  RectStartMove((uptr)NAME, 304.0f - X * SCALE, 240.0f - Y * SCALE, TICKS, ARG5, SCALE);
}

#pragma push
#pragma use_lmw_stmw on
s32 RectStartMove(uptr NAME, s32 X, s32 Y, s32 TICKS, s32 ARG4, f32 SCALE) {
  f32 FROM_X;
  f32 FROM_Y;
  f32 FROM_SCALE_X;
  f32 FROM_SCALE_Y;
  RectMoveProc *PROC;

  if (PORT_MEM1_OUT(NAME)) {
    return 0;
  }
  if (!IS_WORLD_MAP(NAME)) {
    T_80109490 *RECT = find_rect(NAME);
    if (RECT == NULL) {
      return 0;
    }
    FROM_X = RECT->W.X;
    FROM_Y = RECT->W.Y;
    FROM_SCALE_X = RECT->W.SX;
    FROM_SCALE_Y = RECT->W.SY;
  } else {
    GMap *MAP = GMapFind((char *)NAME);
    if (MAP == NULL) {
      return 0;
    }
    FROM_X = MAP->X;
    FROM_Y = MAP->Y;
    FROM_SCALE_X = FROM_SCALE_Y = MAP->SCALE;
  }
  if (TICKS <= 0) {
    TICKS = 1;
  }
  PROC = PROC_VIEW_OF(RectMoveProc, ProcStart(lbl_80297148, EventGetParent()));
  PROC->W.FROM_X = FROM_X;
  PROC->W.TO_X = X;
  PROC->W.FROM_Y = FROM_Y;
  PROC->W.TO_Y = Y;
  PROC->W.FROM_SCALE_X = FROM_SCALE_X;
  PROC->W.TO_SCALE_X = SCALE;
  PROC->W.FROM_SCALE_Y = FROM_SCALE_Y;
  PROC->W.TO_SCALE_Y = SCALE;
  PROC->W.FRAME = 0;
  PROC->W.DURATION = TICKS;
  PROC->W.RECT_KEY = (char *)NAME;
  PROC->W.F68 = ARG4;
  return 1;
}
#pragma pop

#pragma push
#pragma opt_common_subs off
void RectMoveTick(RectMoveProc *PROC) {
  f32 X;
  f32 Y;
  f32 SCALE_X;
  f32 SCALE_Y;
  T_80109490 *RECT;
  GMap *MAP;

  if (!IS_WORLD_MAP(PROC->W.RECT_KEY)) {
    RECT = (T_80109490 *)RectFind(PROC->W.RECT_KEY);
    if (RECT == NULL) {
      ProcWake(PROC_OF(PROC));
      return;
    }
  } else {
    MAP = GMapFind(PROC->W.RECT_KEY);
    if (MAP == NULL) {
      ProcWake(PROC_OF(PROC));
      return;
    }
  }
  PROC->W.FRAME++;
  if (lbl_803753B0 & EVENT_SKIPPED) {
    PROC->W.FRAME = PROC->W.DURATION;
  }
  X = Ease(EASE_LINEAR, PROC->W.FROM_X, PROC->W.TO_X, PROC->W.FRAME, PROC->W.DURATION);
  Y = Ease(EASE_LINEAR, PROC->W.FROM_Y, PROC->W.TO_Y, PROC->W.FRAME, PROC->W.DURATION);
  SCALE_X = Ease(EASE_LINEAR, PROC->W.FROM_SCALE_X, PROC->W.TO_SCALE_X, PROC->W.FRAME, PROC->W.DURATION);
  SCALE_Y = Ease(EASE_LINEAR, PROC->W.FROM_SCALE_Y, PROC->W.TO_SCALE_Y, PROC->W.FRAME, PROC->W.DURATION);
  if (!IS_WORLD_MAP(PROC->W.RECT_KEY)) {
    RECT->W.X = X;
    RECT->W.Y = Y;
    RECT->W.SX = SCALE_X;
    RECT->W.SY = SCALE_Y;
  } else {
    MAP->X = (s32)X;
    MAP->Y = (s32)Y;
    MAP->SCALE = SCALE_X;
  }
  if (PROC->W.FRAME >= PROC->W.DURATION) {
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

s32 vm_RectSetPos(void *NAME, s32 X, s32 Y) {
  T_80109490 *RECT;
  GMap *MAP;

  if (PORT_MEM1_OUT(NAME)) {
    return 0;
  }
  if (!IS_WORLD_MAP(NAME)) {
    RECT = find_rect((uptr)NAME);
    if (RECT == NULL) {
      return 0;
    }
    RECT->W.X = (f32)X;
    RECT->W.Y = (f32)Y;
    return 1;
  }
  MAP = GMapFind((char *)NAME);
  if (MAP == NULL) {
    return 0;
  }
  MAP->X = X;
  MAP->Y = Y;
  return 1;
}

s32 vm_RectAdjustBoundary(uptr NAME, s32 ARG1) {
  T_80109490 *RECT;

  if (PORT_MEM1_OUT(NAME)) {
    return 0;
  }
  RECT = find_rect(NAME);
  if (RECT == NULL) {
    return 0;
  }
  RectAdjustBoundary((u8 *)RECT, ARG1);
  return 1;
}

// scripts have whole numbers only, so a scale comes in percent
#pragma push
#pragma use_lmw_stmw on
s32 vm_RectSetCurve(uptr NAME, s32 FIELD, s32 TYPE, s32 FROM, s32 TO, s32 TICKS) {
  T_80109490 *RECT;
  f32 START;
  f32 END;

  if (PORT_MEM1_OUT(NAME)) {
    return 0;
  }
  RECT = find_rect(NAME);
  if (RECT == NULL) {
    return 0;
  }
  START = FROM;
  END = TO;
  switch (FIELD) {
  case RECT_FIELD_SCALE_X:
  case RECT_FIELD_SCALE_Y:
  case RECT_FIELD_SCALE:
    END *= 0.01f;
    if (FROM != RECT_VALUE_KEEP) {
      START *= 0.01f;
    }
    break;
  }
  RectSetCurve(RECT, FIELD, TYPE, START, END, TICKS);
  return 1;
}
#pragma pop

s32 vm_RectSet(uptr NAME, s32 FIELD, s32 NUMBER) {
  T_80109490 *RECT;
  f32 VALUE;

  if (PORT_MEM1_OUT(NAME)) {
    return 0;
  }
  RECT = find_rect(NAME);
  if (RECT == NULL) {
    return 0;
  }
  VALUE = (f32)NUMBER;
  switch (FIELD) {
  case RECT_FIELD_SCALE_X:
  case RECT_FIELD_SCALE_Y:
  case RECT_FIELD_SCALE:
    VALUE *= 0.01f;
    break;
  }
  RectSet(RECT, FIELD, VALUE);
  return 1;
}

s32 vm_RectGet(uptr NAME, s32 FIELD) {
  T_80109490 *RECT;

  if (PORT_MEM1_OUT(NAME)) {
    return 0;
  }
  RECT = find_rect(NAME);
  if (RECT == NULL) {
    return 0;
  }
  return RectGet(RECT, FIELD);
}

s32 vm_RectKill(char *NAME) {
  if (PORT_MEM1_OUT(NAME)) {
    return 0;
  }
  if (!IS_WORLD_MAP(NAME)) {
    RectKill(NAME);
  } else {
#ifdef __MWERKS__
    GMapClose(GMapFind(NAME));
#else
    // a script can close a world map that isn't open. the original writes to low memory then, a host has none
    GMap *MAP = GMapFind(NAME);
    if (MAP != NULL) GMapClose(MAP);
#endif
  }
  return 0;
}

// Leave shows a picture that outlives the event, Build one that goes with it
s32 vm_RectLeave(char *NAME) {
  if (PORT_MEM1_OUT(NAME)) {
    return 0;
  }
  if (!IS_WORLD_MAP(NAME)) {
    RectOpen((sptr)NAME, 0);
  } else {
    GMapOpen(NAME, 0);
  }
  return 0;
}

s32 vm_RectBuild(char *NAME) {
  if (PORT_MEM1_OUT(NAME)) {
    return 0;
  }
  if (!IS_WORLD_MAP(NAME)) {
    RectOpen((sptr)NAME, EventGetParent());
  } else {
    GMapOpen(NAME, EventGetParent());
  }
  return 0;
}

s32 vm_MindGetMoney(s32 GOLD) {
  sptr UNIT;

  BMSetMoney(&lbl_8033A708, GOLD + lbl_8033A708.GOLD);
  UNIT = (sptr)lbl_802F99A8.UNIT;
  SayGoldGot(GOLD, EventGetParent(), UNIT);
  return 0;
}

// hands an item to a unit
s32 vm__gi(u8 UNIT_ID, sptr IID) {
  ItemSlot ITEM;
  ItemSlot COPY;
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);

  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  ItemSlotConstruct(&ITEM);
  ItemSlotSetByIID(&ITEM, (void *)IID);
  ItemCopy(&COPY, &ITEM);
  UnitReceiveItem(UNIT, &COPY, EventGetParent());
  ItemSlotDestroy(&COPY, -1);
  ItemSlotDestroy(&ITEM, -1);
  return 1;
}

s32 vm_SetTerrain(s8 X, s8 Y, s8 TERRAIN) {
  (lbl_802D49F8.terrain + X)[Y << 6] = TERRAIN;
  return 0;
}

// everyone leaves the map: units that are carried are put down first, then the player's units go, and then all others
s32 vm_AllUnitEscape(void) {
  u8 CARRIERS[8];
  u8 LEAVING[8];
  Unit802BB9C4 *PREV;
  Unit802BB9C4 *PASSENGER;
  s32 i;
  s32 j;
  Unit802BB9C4 *UNIT;

  FactionMaskForQuery(FACTIONS_ON_MAP, CARRIERS);
  for (i = 1; i <= UNIT_IDS; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON != NULL && CARRIERS[UNIT->GROUP->FACTION] != 0) {
      PASSENGER = UNIT->LINK;
      if (PASSENGER != NULL && (UNIT->FLAGS & UNIT_CARRIES)) {
        UnitBreakup(UNIT, UNIT->UX, UNIT->UY);
        if (PASSENGER != NULL) {
          PASSENGER->FLAGS &= ~UNIT_ACTED;
        }
      }
    }
  }
  UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].last;
  while (UNIT != NULL) {
    PREV = UNIT->PREV;
    UnitLeaveMap(UNIT);
    UNIT = PREV;
  }
  FactionMaskForQuery(FACTIONS_ON_MAP, LEAVING);
  for (j = 1; j <= UNIT_IDS; j++) {
    UNIT = unit_by_id(j);
    if (UNIT->PERSON != NULL && LEAVING[UNIT->GROUP->FACTION] != 0) {
      UnitLeaveMap(UNIT);
    }
  }
  MapUpdateUnits(&lbl_802D49F8);
  MapSightChange(EventGetParent());
  return 1;
}

s32 vm_UnitEscape(u8 UNIT_ID) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);

  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  UnitLeaveMap(UNIT);
  MapUpdateUnits(&lbl_802D49F8);
  EventUnitsProc();
  return 1;
}

// whether the unit that fell in the last battle has words for it
s32 FallenUnitHasDieTalk(void) {
  Unit802BB9C4 *FALLEN = (Unit802BB9C4 *)BattleGetFallen((char *)&lbl_8033AEAC);

  if (FALLEN == NULL) {
    return 0;
  }
  return IdentFind(PersonGetDeathTalkKey((char **)FALLEN->PERSON)) != 0;
}

// the last words of the unit that fell. for one of the player's own the music changes, and is another one for the hero
s32 vm_DefaultDieTalk(void) {
  Unit802BB9C4 *FALLEN;
  char *TALK;
  u8 FACTION;

  FALLEN = (Unit802BB9C4 *)BattleGetFallen((char *)&lbl_8033AEAC);
  if (FALLEN == NULL) {
    return 0;
  }
  TALK = PersonGetDeathTalkKey((char **)FALLEN->PERSON);
  if (IdentFind(TALK) == NULL) {
    return 0;
  }
  if (ProcFindByName("E_Talk") != NULL) {
    TalkContinueForScript(TALK);
  } else {
    TalkOpen(TALK, EventGetParent());
  }
  FACTION = FALLEN->GROUP->FACTION;
  if (FACTION == FACTION_PLAYER || FACTION == FACTION_DEAD) {
    BGMPauseAll(1);
    SoundStop(BGM_SLOTS + 1, 250);
    if (UnitTstSkill(FALLEN->SKILLS, SID_HERO)) {
      BGMPlay("BGM_DEAD2", 1);
    } else {
      BGMPlay("BGM_DEAD1", 1);
    }
    SoundMapMusicOff();
  }
  return 1;
}

// what the unit that acts says when it leaves the map
s32 vm_DefaultEscapeTalk(void) {
  char *TALK;

  if (lbl_802F99A8.UNIT == NULL) {
    return 0;
  }
  TALK = PersonGetEscapeTalkKey((char **)lbl_802F99A8.UNIT->PERSON);
  if (IdentFind(TALK)) {
    if (ProcFindByName("E_Talk")) {
      TalkContinueForScript(TALK);
    } else {
      TalkOpen(TALK, EventGetParent());
    }
  }
  return 0;
}

// the camera follows the cursor of the map
s32 vm_UnitFocus(u8 UNIT_ID) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);
  if (UNIT != NULL) {
    BMSetCursor(&lbl_8033A708, UNIT->X, UNIT->Y);
  }
  return 1;
}

// waits until the camera is there, HardWait more exactly
s32 vm_FocusHardWait(void) {
  if (lbl_803753B0 & EVENT_SKIPPED) {
    MapCameraJumpAndTurn();
    return 0;
  }
  if ((u8)MapCameraIsMovingOrTurning(1) == 0) {
    return 0;
  }
  ProcStartBlocking(lbl_80297134, EventGetParent());
  VmYield();
  VmYieldThread(&lbl_8032A060);
  return 1;
}

void FocusHardWaitTick(sptr PROC) {
  if ((u8)MapCameraIsMovingOrTurning(1) == 0) {
    ProcWake((Proc802B0BB8 *)PROC);
    return;
  }
  if (lbl_803753B0 & EVENT_SKIPPED) {
    MapCameraJumpAndTurn();
    ProcWake((Proc802B0BB8 *)PROC);
  }
}

s32 vm_FocusWait(void) {
  if (lbl_803753B0 & EVENT_SKIPPED) {
    MapCameraJumpAndTurn();
    return 0;
  }
  if ((u8)MapCameraIsMovingOrTurning(0) == 0) {
    return 0;
  }
  ProcStartBlocking(lbl_80297120, EventGetParent());
  VmYield();
  VmYieldThread(&lbl_8032A060);
  return 1;
}

void FocusWaitTick(sptr PROC) {
  if ((u8)MapCameraIsMovingOrTurning(0) == 0) {
    ProcWake((Proc802B0BB8 *)PROC);
    return;
  }
  if (lbl_803753B0 & EVENT_SKIPPED) {
    MapCameraJumpAndTurn();
    ProcWake((Proc802B0BB8 *)PROC);
  }
}

s32 vm_Focus(s32 X, s32 Y) {
  if (lbl_803753B0 & EVENT_SKIPPED) {
    BMSetCursor(&lbl_8033A708, X, Y);
    MapCameraJump();
    return 0;
  }
  BMSetCursor(&lbl_8033A708, X, Y);
  return 0;
}

s32 vm_InstantFocus(s32 X, s32 Y) {
  BMSetCursor(&lbl_8033A708, X, Y);
  MapCameraJump();
  return 0;
}

s32 vm_TalkExist(void) {
  if (ProcFindByName("E_Talk") == NULL) {
    return 0;
  }
  return !(TALK_STATE[0] & 0x10);
}

s32 vm_TalkResume(void) {
  TalkResume();
  return 1;
}

// a conversation. when one is open already it goes on with this text
s32 vm_TalkEvent(sptr KEY) {
  if (ProcFindByName("E_Talk") != 0U) {
    TalkContinueForScript((const char *)KEY);
    return 1;
  }
  TalkOpen((char *)KEY, EventGetParent());
  return 1;
}

s32 vm_TalkEventDirect(const char *TEXT) {
  if (ProcFindByName("E_Talk") != 0U) {
    TalkContinueText((sptr)TEXT);
    return 1;
  }
  TalkOpenText((sptr)TEXT, EventGetParent());
  return 1;
}
PORT_C_END
