// the functions of src/game/debug that have a file of their own and are called from others (kept by tools/proto_regroup.py)
// the second part needs c++ mode, include this again after #pragma cplusplus on to get it
#ifndef INCLUDE_GAME_PROTO_DEBUG_FUNCTIONS_H
#define INCLUDE_GAME_PROTO_DEBUG_FUNCTIONS_H
#include "m2c/port.h"
#include "game/debug/anime_window.h"
#include "game/debug/class_window.h"
#include "game/debug/tool_window_menu.h"
#include "game/strraw.h"
#include "game/system/proc_view.h"
#include "game/widget/desktop_widget.h"
#ifdef __cplusplus
extern "C" {
#endif
struct Win800E4ED4;
struct Menu800D7AA0;
#ifndef __MWERKS__
#include "game/widget/layout_functions.h"
#endif
void ConsoleSetHidden(s32 HIDDEN);
void ConsoleShow(void);
s32 DebugPrint(const char *FORMAT, ...);
void ConsoleInput(u16 BUTTONS, s8 STICK);
void ConsoleDraw(void);
void ConsoleClear(void);
void ConsoleSetWindow(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, s16 LINE_HEIGHT);
void DebugStopWithTrace(const char *FILE_NAME, void *LINE, void *FUNCTION, const char *FORMAT, ...);
s32 DebugSymbolIsBefore(u32 *SYMBOL, u32 ADDRESS);
s32 DebugStop(void *FILE_NAME, void *LINE, void *MESSAGE);
void PerfForgetFifo(void);
void PerfReadFifo(void);
void PerfMarkFifo(void);
void PerfClearUser(void);
void PerfClearMovie(void);
void PerfEndMovie(void);
void PerfStartMovie(void);
void PerfEndAfter2D(void);
void PerfStartAfter2D(void);
void PerfEndDraw2D(void);
void PerfStartDraw2D(void);
void PerfEndDraw3D(void);
void PerfStartDraw3D(void);
void PerfEndGame(void);
void PerfStartGame(void);
void PerfGpuDone(void);
void PerfEndFrame(void);
void PerfStartFrame(void);
void DebugSkillRowConstruct(void **ITEM);
void DebugWeaponRankConstruct(void **ITEM);
void CmDemoOpen(void *PARENT);
s32 ClassWinCancel(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 ClassWinOk(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
void ClassWinAdd(G80375B40 *arg0, const StrBytes *SOURCE);
void ToolWinInput(struct Menu800D7AA0 *m, u32 held, u32 trig, u32 rep);
void ToolWinBlur(void *arg0);
void ToolWinFocus(void *arg0);
void ToolWinHide(void *arg0);
void ToolWinShow(void *arg0);
s32 PreviewWinExit(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 PreviewWinBattle(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 PreviewWinBg(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 PreviewWinEffect(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 PreviewWinTexture(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 PreviewWinWeapon(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 PreviewWinStart(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 AnimeWinCancel(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 AnimeWinLoop(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 AnimeWinOk(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
#ifndef __MWERKS__
void AnimeWinInput(G80375B50 *MENU, s32 HELD, s32 PRESSED, u32 TRIGGER);
#endif
s32 BattleWinCancel(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 BattleWinOk(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 BattleWinClear(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 BattleWinRemove(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 AnimeControlCancel(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 AnimeControlTag(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 AnimeControlPreviousHeld(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 AnimeControlPrevious(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 AnimeControlNextHeld(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 AnimeControlNext(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 AnimeControlStop(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 AnimeControlPlay(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 AnimeControlSliderClick(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 TagWinCancel(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 WeaponWinCancel(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 WeaponWinOk(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 TextureWinCancel(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 TextureWinOk(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 SceneryWinCancel(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 SceneryWinOk(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
void SceneryWinAddSky(void *SCREEN, void *NAME);
void SceneryWinAddTerrain(void *SCREEN, void *NAME);
void *BasesDebugOpen(sptr PARENT, s32 SCREEN);
u8 SoundTestGetVolume(void);
void SoundTestSetVolume(struct Item8029CECC *SETTING, u8 VALUE);
s32 SoundTestVolumeState(void);
sptr SoundTestNameLabel(void);
s32 SoundTestNamePick(void);
s32 EffectWinCancel(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
s32 EffectWinOk(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
void *BasesTestOpen(void *PARENT);
s32 DevFilePrint(const char *FILE, ...);
s32 DevFileSeek(void *FILE, s32 OFFSET, s32 FROM);
s32 DevFileWrite(void *DATA, s32 SIZE, void *COUNT, void *FILE);
s32 DevFileRead(void *DATA, s32 SIZE, s32 COUNT, void *FILE);
s32 DevFileClose(void *FILE);
void *DevFileOpen(void *NAME, void *MODE);
#ifdef __cplusplus
}
#endif
#endif

#if defined(__cplusplus) && !defined(INCLUDE_GAME_PROTO_DEBUG_FUNCTIONS_H_CPP)
#define INCLUDE_GAME_PROTO_DEBUG_FUNCTIONS_H_CPP
extern "C" {
struct Layout800E8D50;
void *SceneryWinCreate(void *STORAGE, Layout800E8D50 *LAYOUT, s32 X, s32 Y);
}
#endif
