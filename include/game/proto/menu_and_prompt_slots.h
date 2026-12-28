#ifndef GAME_MENU_AND_PROMPT_SLOTS_H
#define GAME_MENU_AND_PROMPT_SLOTS_H

#ifndef __MWERKS__
#include "game/system/proc_record.h"
#include "game/menu/prompt_answers.h"
#include "game/menu/framed_menu_record.h"
#include "game/menu/menu_work.h"
#include "game/menu/menu_item_work.h"

struct V802A16C4;
struct Widget8011DB70;

struct TextSizePair801B07B0;

struct MenuRect8017F358;

struct CardPrompt80290D58Proc;

PORT_C_BEGIN
void BMapRunPartOpening(Proc802B0BB8 *PARENT);
void BMapResume(void *PARENT);
void BMapStart(void *PARENT);
void SuspendAnswer(void);
void SuspendAsk(Proc802B0BB8 *PARENT);
void SuspendGiveUp(void *PROC);
void SuspendLeaveMap(void);
void SuspendFadeOut(void);
void SuspendWaitButton(Proc802B0BB8 *PROC);
void SuspendDone(struct CardPrompt80290D58Proc *arg0);
void SuspendWriteResult(struct CardPrompt80290D58Proc *arg0);
void SuspendWrite(sptr SLOT);
void SuspendReopenCard(Proc802B0BB8 *PROC);
void SuspendFatal(struct CardPrompt80290D58Proc *arg0);
void SuspendSectorSize(struct CardPrompt80290D58Proc *arg0);
void SuspendIoError(struct CardPrompt80290D58Proc *arg0);
void SuspendCardBroken(struct CardPrompt80290D58Proc *arg0);
void SuspendOtherCard(struct CardPrompt80290D58Proc *arg0);
void SuspendWrongDevice(struct CardPrompt80290D58Proc *arg0);
void SuspendNoCard(struct CardPrompt80290D58Proc *arg0);
void SuspendCardResult(Proc802B0BB8 *PROC);
void SuspendMenuCloseCard(void);
void SuspendOpen(void *PROC);
char *DebugResetLabel(void);
s32 DebugResetPick(void);
char *DebugMenuLabel(void);
s32 DebugMenuIcon(void);
char *DebugMenuHelp(void);
s32 DebugMenuPick(void *MODEL, Proc802B0BB8 *MENU);
char *MapEndLabel(void);
char *MapEndHelp(void);
s32 MapEndPick(void);
char *MapOptionsLabel(void);
char *MapOptionsHelp(void);
s32 MapOptionsPick(void *MODEL, Proc802B0BB8 *MENU);
char *MapSuspendLabel(void);
char *MapSuspendHelp(void);
u8 MapSuspendState(void);
char *MapGuideLabel(void);
char *MapGuideHelp(void);
s32 MapGuidePick(struct Item80291118 *MODEL, Proc802B0BB8 *MENU, void *ITEM);
char *MapUnitsLabel(void);
char *MapUnitsHelp(void);
s32 FaceTestFaceInput(struct Item80292D00 *UNUSED, Proc802B0BB8 *MENU);
void FaceTestFaceDraw(struct Item80292D00 *UNUSED, struct MenuProc *MENU, struct MenuItemProc *ITEM);
s32 FaceTestMenuCancel(void);
char *FaceTestWinkRightLabel(void);
s32 FaceTestWinkRightPick(void);
char *FaceTestWinkLeftLabel(void);
s32 FaceTestWinkLeftPick(void);
char *FaceTestEyesClosedLabel(void);
s32 FaceTestEyesClosedPick(void);
char *FaceTestEyesHalfOpenLabel(void);
s32 FaceTestEyesHalfOpenPick(void);
char *FaceTestEyesOpenLabel(void);
s32 FaceTestEyesOpenPick(void);
char *FaceTestBlinkLabel(void);
s32 FaceTestBlinkPick(void);
s32 FaceTestMouthPositionPick(void);
void DebugTitleOpen(Proc802B0BB8 *PARENT);
void PreviewOpen(Proc802B0BB8 *PARENT);
void *ModelDestroy(u8 *arg0, s16 arg1);
void LayoutNop(void);
void *LayoutDestroy(void *LAYOUT, s16 FLAGS);
void DropBoxPointerLeft(struct Widget8011DB70 *LIST);
void DropBoxRelease(struct Widget8011DB70 *LIST);
void DropBoxPress(struct Widget8011DB70 *LIST);
void TalkLogAddChapter(void);
void AnswerClearFlags(Prompt80339EF0 *ANSWER, s32 FLAGS);
void AnswerSetColor(Prompt80339EF0 *ANSWER, s8 COLOR);
s32 ScrollArrowGetTileWidth(void);
s32 ScrollArrowGetTileHeight(void);
s32 ScrollArrowJumpDistance(void);
s32 StatBoosterIsUseful(void *SELF, u8 *BONUSES);
void SoundRoomOpen(void *arg0);
void FaceTestMouthPositionDraw(struct Item80292F9C *UNUSED, MenuProc *MENU, MenuItemProc *ITEM);
void FaceTestMouthDraw(struct Item80292FE8 *UNUSED, MenuProc *MENU, MenuItemProc *ITEM);
void DropBoxDrag(struct Widget8011DB70 *LIST, s32 X, s32 Y);
void DropBoxTick(struct Widget8011DB70 *LIST);
void ForgeColorsInput(struct V802A16C4 *WINDOW);
void ForgeColorsGetHelpPosition(struct TextSizePair801B07B0 *OUT, const struct V802A16C4 *WINDOW);
MenuFontNative *PromptItemDestroy(MenuFontNative *PROMPT, s16 FLAGS);
struct Ctor801C1AC4;
struct BasesListProc;
void BonusExpInput(struct Ctor801C1AC4 *MENU);
void BonusExpDrawArrows(struct Ctor801C1AC4 *MENU, struct BasesListProc *OWNER);
void BonusExpLayOut(struct MenuRect8017F358 *MENU);
PORT_C_END
#endif

#endif
