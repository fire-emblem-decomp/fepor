// the functions of src/game/event that have a file of their own and are called from others (kept by tools/proto_regroup.py)
#ifndef INCLUDE_GAME_PROTO_EVENT_FUNCTIONS_H
#define INCLUDE_GAME_PROTO_EVENT_FUNCTIONS_H
#include "m2c/port.h"
#include "game/event/event_flag_table.h"
#include "game/event/face_work.h"
#include "game/event/gmap_record.h"
#include "game/event/talk_log_ring.h"
#include "game/event/talk_window_work.h"
#include "game/event/talk_work.h"
#include "game/system/proc_record.h"
#include "game/system/proc_view.h"
#ifdef __cplusplus
extern "C" {
#endif
struct Proc802B0BB8;
void FaceFadeOutAndEnd(void *FACE, void *PARENT);
void FaceFadeOutDone(u8 *FADE);
void FaceFadeOut(void *FACE, void *PARENT);
void FaceFadeIn(void *FACE, void *PARENT);
char *PersonGetEscapeTalkKey(char **PERSON_ID);
char *PersonGetDeathTalkKey(char **PERSON_ID);
void EventFlagsLoad(EventFlagTable *FLAGS, void *SAVE);
void EventFlagsSave(EventFlagTable *FLAGS, void *SAVE);
void EventFlagClearByIndex(EventFlagTable *FLAGS, s32 INDEX);
void EventFlagSetByIndex(EventFlagTable *FLAGS, s32 INDEX);
u8 EventFlagGetByIndex(EventFlagTable *FLAGS, s32 INDEX);
void EventFlagClear(EventFlagTable *FLAGS, const char *NAME);
void EventFlagSet(EventFlagTable *FLAGS, const char *NAME);
void EventFlagRegist(EventFlagTable *FLAGS, char *NAME);
void EventFlagRegistGlobal(EventFlagTable *FLAGS, char *NAME);
void EventFlagsLeaveChapter(EventFlagTable *FLAGS);
void EventFlagsNewGame(EventFlagTable *FLAGS);
void EventFlagsInit(EventFlagTable *FLAGS);
char *EventGetText(const void *EVENT, u16 OFFSET);
void RectTestOpen(void *arg0, struct Proc802B0BB8 *arg1);
void *TalkGetBackground(char *UNUSED_ARGUMENT);
void TalkClose(void);
void TalkResumeAtOnce(void);
void TalkResume(void);
void TalkContinueText(sptr TEXT);
void TalkContinueForScript(const char *KEY);
void TalkContinue(char *KEY);
void TalkOpenText(sptr TEXT, Proc802B0BB8 *PARENT);
void TalkSkip(TalkDialogProc *TALK);
s32 TalkReadStep(TalkDialogProc *TALK, char **TEXT, u16 COUNT);
u8 TalkPageAsked();
u8 FaceNameIsLow(void);
void TalkStateGoOn(u16 *STATE);
void TalkStateReset(u16 *STATE);
void TalkCheckSkip(u16 *STATE);
void FaceSetBrightness(FaceProc *FACE, u8 BRIGHTNESS);
void TalkLogClear(void);
void TalkLogEndTalk(TalkLog *LOG);
void TalkLogBeginTalk(TalkLog *LOG);
void TalkLogEndLine(TalkLog *LOG);
void TalkLogAddLetter(TalkLog *LOG, u8 LETTER);
void TalkPause(TalkWindowProc *WINDOW, void *TALK, s16 TICKS);
void TalkWindowClose(TalkWindowProc *WINDOW, void *PARENT);
void TalkWindowShow(TalkWindowProc *WINDOW, void *PARENT);
void TalkWindowFreeLines(TalkWindowProc *WINDOW);
TalkWindowProc *TalkWindowInit(TalkWindowProc *WINDOW);
void TalkWindowMovePrompt(TalkWindowProc *WINDOW, s16 X, s16 Y);
void TalkWindowSetPrompt(TalkWindowProc *WINDOW, s32 KEY, s16 X, s16 Y);
void TalkWindowSetStep(TalkWindowProc *WINDOW, s8 STEP);
void TalkWindowSetFont(TalkWindowProc *WINDOW, s8 SIZE, s8 FONT);
void TalkWindowSetWidth(TalkWindowProc *WINDOW, s16 WIDTH);
void TalkWindowSetLineCount(TalkWindowProc *WINDOW, s8 COUNT);
void TalkWindowSetLineHeight(TalkWindowProc *WINDOW, s8 HEIGHT);
void TalkWindowMove(TalkWindowProc *WINDOW, s16 X, s16 Y);
void TalkWindowSetFrame(TalkWindowProc *WINDOW, u32 KEY);
void LessonMenuEnd(Proc802B0BB8 *PROCESS);
void LessonMenuChoose(Proc802B0BB8 *PROCESS);
void LessonMenuOpen(Proc802B0BB8 *PROCESS);
void LessonTakePad(void);
void EventArrowRegisterCalls(void);
void MapEventsEndAll(void *PROC);
GMap *GMapFind(char *NAME);
#ifdef __cplusplus
}
#endif
#endif
