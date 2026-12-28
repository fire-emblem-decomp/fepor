// the functions of src/game/menu that have a file of their own and are called from others (kept by tools/proto_regroup.py)
#ifndef INCLUDE_GAME_PROTO_MENU_FUNCTIONS_H
#define INCLUDE_GAME_PROTO_MENU_FUNCTIONS_H
#include "m2c/port.h"
#include "game/battle/battle_record.h"
#include "game/gxcolor.h"
#include "game/item/item_slot.h"
#include "game/menu/unit_status_display.h"
#include "game/rect_xywh.h"
#include "game/system/proc30.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_record.h"
#ifdef __cplusplus
extern "C" {
#endif
struct Proc802B0BB8;
void UnitCommandsStart(Proc802B0BB8 *PARENT);
void MapMenuOpen(Proc802B0BB8 *PARENT);
void UnitReceiveItem(Unit802BB9C4 *ARG0, ItemSlot *ARG1, Proc802B0BB8 *ARG2);
void SuspendQuestionOpen(Proc802B0BB8 *PARENT, void *ACTION);
void UnequipUpdateTransformed(void);
void UnequipTransformBack(void *PROC);
void ProcInitMenuCommands(void);
s32 UnitStatusIsOpen(void);
void UnitStatusDrawRhythm(const struct Disp8008A00C *WINDOW);
void UnitStatusDrawAffinity(const Disp8008A00C *WINDOW);
void UnitStatusDrawPage3(void *DISPLAY);
void DrawCapacityDial(sptr CAPACITY, f32 X, f32 Y, f32 USED);
void UnitStatusDrawSkills(const Disp8008A00C *WINDOW);
void UnitStatusDrawRanks(const Disp8008A00C *WINDOW);
void UnitStatusDrawKinds(const Disp8008A00C *WINDOW);
void UnitStatusDrawBuild(const Disp8008A00C *WINDOW);
void UnitStatusDrawPage2(void *DISPLAY);
void UnitStatusDrawItems(const Disp8008A00C *WINDOW);
void DrawEffectiveKinds(char *LABEL, u16 *KINDS, f32 X, f32 Y);
void DrawBattleValues(Battle8033AEACSide *SIDE, u8 NEEDS_WEAPON, f32 X, f32 Y);
void UnitStatusDrawBattleValues(Disp8008A00C *WINDOW);
void DrawStats(Unit802BB9C4 *UNIT, f32 X, f32 Y);
void UnitStatusDrawStats(Disp8008A00C *WINDOW);
void UnitStatusDrawPage1(void *DISPLAY);
void UnitStatusDrawPage(Disp8008A00C *DISPLAY);
void UnitStatusDrawHead(Disp8008A00C *WINDOW);
void UnitStatusDrawModel(void *MODEL);
void UnitStatusCutOffFace(void *STATE, void *CONTEXT);
void UnitStatusDraw(ProcData *PROC);
void DrawGreyPanel(GXColor *COLOR, f32 X, f32 Y, f32 WIDTH, f32 HEIGHT);
void DrawItemsPanel(u8 ALPHA, u8 COLORS, f32 X, f32 Y, f32 WIDTH, f32 HEIGHT);
void DrawTwigsPanel(u8 ALPHA, u8 COLORS, f32 X, f32 Y, f32 WIDTH, f32 HEIGHT);
void DrawPanel(u8 ALPHA, u8 COLORS, f32 X, f32 Y, f32 WIDTH, f32 HEIGHT);
void DrawBonusDigits(s32 BONUS, f32 X, f32 Y);
void UnitStatusHelpInput(ProcDisp8008A00C *PROC);
void UnitStatusPageInput(ProcDisp8008A00C *PROC);
void UnitStatusInput(void *PROC);
void UnitStatusInit(ProcDisp8008A00C *arg0);
void ScrollBarMove(void *WINDOW, s16 ROW);
s32 WindowDrawBrightness(void *WINDOW);
void *WindowPointCopy(void *DEST, const void *SOURCE);
const void *WindowPointPass(const void *POINT);
void AllWindowsShow(void);
void AllWindowsHide(void);
void WindowFadeOut(void *OWNER, void *WINDOW, void *BLOCKING);
void WindowFadeIn(void *OWNER, void *WINDOW, void *BLOCKING);
void WindowClose(void *OWNER, void *WINDOW, void *BLOCKING, s32 FADE);
void WindowOpen(void *OWNER, void *WINDOW, s32 BLOCKING, s32 FADE);
void WindowListMakeEmpty(void *LIST);
void Gfx2DCallSetScissor(void *UNUSED, RectXYWH16 *CLIP);
s32 LevelUpOpenAfterFight(void *PARENT);
s32 ExpWindowOpen(void *PARENT);
s32 GrowSeqOpen(uptr PARENT);
#ifdef __cplusplus
}
#endif
#endif
