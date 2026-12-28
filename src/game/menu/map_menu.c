#include "m2c/m2c_prelude.h"
#include "game/proto/help_window.h"
#include "game/menu/menu_window_vtbl.h"
#include "game/native_vtbl.h"
#include "game/menu/suspend_scripts.h"
#ifndef __MWERKS__
#include "game/menu/map_menu_items.h"
#endif
#include "game/proto/menu_and_prompt_slots.h"
#include "game/window_and_item_vtbl.h"
#include "game/menu/menu_vtables.h"
#include "game/menu/card_prompt_work.h"
#include "game/menu/menu_work.h"
#include "game/menu/menu_item_work.h"
#ifndef __MWERKS__
#include "game/menu/item_menu_class_functions.h"
#endif
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/menu_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/bmap_main.h"
#include "game/proto/unit_status.h"
#include "game/proto/card_jobs.h"
#include "game/proto/sound_manager.h"
#include "game/proto/config_screen.h"
#include "game/proto/file_menu.h"
#include "game/proto/tutorial_menu.h"
#include "game/system/proc_record.h"
#include "game/menu/map_menu_object.h"
#ifdef __MWERKS__
#include "game/menu/map_submenu_objects.h"
#else
PORT_C_BEGIN
Menu802905FC lbl_80375658;
PORT_C_END
#endif
#include "game/map/mind_record.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/save/system_record.h"
#include "game/save/card_manager.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_80274C38(const char **P) {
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
  P[28] = "\223\372\226{\214\352";
  P[29] = "English";
  P[30] = "German";
  P[31] = "French";
  P[32] = "Spanish";
  P[33] = "Italian";
  P[34] = "Dutch";
  P[35] = "";
  P[36] = "D_";
  P[37] = "F_";
  P[38] = "S_";
  P[39] = "I_";
  P[40] = "_D";
  P[41] = "_F";
  P[42] = "_S";
  P[43] = "_I";
  P[44] = "E_BMapPlph";
  P[45] = "E_BMapBGMCtrl";
  P[46] = "FM_INTR_DONE";
  P[47] = "FM_IE";
  P[48] = "FM_ERR_NOCARD";
  P[49] = "FM_IB";
  P[50] = "FM_ERR_INTR";
  P[51] = "FM_INTR";
  P[52] = "FM_ERR_FATAL";
  P[53] = "FM_ERR_N8192";
  P[54] = "FM_ERR_IO";
  P[55] = "FM_ERR_BROKEN3";
  P[56] = "FM_ERR_OTHERCARD";
  P[57] = "FM_ERR_WRONG";
  P[58] = "Reset";
  P[59] = "N/A";
  P[60] = "DefaultMenuItem";
  P[61] = "\203w\203\213\203v\203f\203t\203H\203\213\203g\217\356\225\361";
  P[62] = "#C13Debug";
  P[63] = "\212J\224\255\202\311\216Q\211\301\202\265\202\304\202\242\202\351\220l\201X\202\314\217\320\211\356\202\305\202\267\201B";
  P[64] = "#C13Save";
  P[65] = "MBM_TEND";
  P[66] = "MH_BMEND";
  P[67] = "MBM_ENV";
  P[68] = "MH_BMENV";
  P[69] = "MBM_INTR";
  P[70] = "MH_BMINTR";
  P[71] = "MW_NOCARD";
  P[72] = "MBM_TUT";
  P[73] = "MH_BMTUT";
  P[74] = "MBM_UNITS";
  P[75] = "MH_BMUNITS";
}

/* tu file SuspendAnswer */
#pragma push
#include "game/menu/menu_result.h"

PORT_C_ENTRY void MenuCloseAll(void);

#pragma force_active on
// the question whether to suspend is answered: yes closes every menu and starts writing
void SuspendAnswer(void) {
  void *MAP_PROCESS;

  // no set the mind to none
  if (lbl_802F99A8.MODE == MIND_WAIT) {
    switch (lbl_803754DA & MENU_SOUND_CANCEL) {
    case 0:
      MAP_PROCESS = ProcFindByName("E_BMapPlph");
      if (MAP_PROCESS != NULL) {
        MenuCloseAll();
        ProcStartBlocking(lbl_80290D58, (Proc802B0BB8 *)MAP_PROCESS);
      }
      break;
    }
  }
}
#pragma pop

/* tu file SuspendAsk */
#pragma push
#pragma force_active on
// asks whether to suspend
void SuspendAsk(Proc802B0BB8 *PARENT) {
  lbl_802F99A8.MODE = MIND_WAIT;
  SuspendQuestionOpen(PARENT, &lbl_802F99A8);
}
#pragma pop

/* tu file SuspendGiveUp */
#pragma push
#include "game/save/card_message_box.h"
#define CARD_MESSAGE (&CARD_MESSAGE_BOX)

#pragma force_active on
// the player gave up: message and screen go
void SuspendGiveUp(void *PROC) {
  CARD_MESSAGE->STATE = MESSAGE_BOX_CLOSE;
  ((CardPrompt80290D58Proc *)PROC)->W.ALPHA_STEP = -0x20;
}
#pragma pop

/* tu file SuspendLeaveMap */
#pragma push
#pragma force_active on
// the save is written: leaves the map for the title screen
void SuspendLeaveMap(void) {
  GameSetNextScene(3);
  BMapGoto(6);
  ProcEndByName("E_BMapPlph");
  CARD_MESSAGE->STATE = MESSAGE_BOX_CLOSE;
}
#pragma pop

/* tu file SuspendFadeOut */
#pragma push
#ifdef __MWERKS__
void FadeStart(s32, s32);
#else
#include "game/proto/fade.h"
#endif

#pragma force_active on
// fades out the music and the screen
void SuspendFadeOut(void) {
  BGMStopAll(3000);
  FadeStart(3, 2000);
  ProcEndByName("E_BMapBGMCtrl");
}
#pragma pop

/* tu file SuspendWaitButton */
#pragma push
#pragma force_active on
// a or b ends the wait
void SuspendWaitButton(Proc802B0BB8 *PROC) {
    if (PLAYER_PAD->held & (PAD_KEY_A | PAD_KEY_B)) {
        ProcWake(PROC);
    }
}
#pragma pop

/* tu file SuspendDone */
#pragma push
#pragma force_active on
// says that the game is suspended, for 10 seconds at most
void SuspendDone(CardPrompt80290D58Proc *PROC) {
  MessageBoxOpen(CARD_MESSAGE, "FM_INTR_DONE", 0, 0, 0);
  PROC_OF(PROC)->TIMER = 600;
  PROC->W.MESSAGE = MessageGet("FM_IE");
}
#pragma pop

/* tu file SuspendWriteResult */
#pragma push
PORT_C_BEGIN
void CardWriteSuspend(CardMgr *CARD, sptr PARENT);
void CardClose(CardMgr *CARD);
void CardOpen(CardMgr *CARD, void *PARENT, u8 SAME_CARD);
PORT_C_END

#pragma force_active on
// the card is written: goes on, or says what went wrong and gives up after a button
void SuspendWriteResult(CardPrompt80290D58Proc *PROC) {
  CardClose(&MEMORY_CARD);
  switch (vm_MCResult()) {
  case CARD_STATUS_NO_CARD:
    MessageBoxOpen(CARD_MESSAGE, "FM_ERR_NOCARD", 0, 1, 0);
    PROC->W.MESSAGE = MessageGet("FM_IB");
    ProcGoto(PROC_OF(PROC), 0xA);
    break;
  default:
    MessageBoxOpen(CARD_MESSAGE, "FM_ERR_INTR", 0, 1, 0);
    PROC->W.MESSAGE = MessageGet("FM_IB");
    ProcGoto(PROC_OF(PROC), 0xA);
    break;
  case CARD_STATUS_OK:
  case CARD_STATUS_SAVE_LOST:
    CARD_MESSAGE->STATE = MESSAGE_BOX_CLOSE;
    break;
  }
}
#pragma pop

/* tu file SuspendWrite */
#pragma push
#pragma force_active on
// writes the suspend save
void SuspendWrite(sptr SLOT) {
  CardWriteSuspend(&MEMORY_CARD, SLOT);
  MessageBoxOpen(CARD_MESSAGE, "FM_INTR", 0, 0, 0);
}
#pragma pop

/* tu file SuspendReopenCard */
#pragma push
#pragma force_active on
// opens the card again to write
void SuspendReopenCard(Proc802B0BB8 *PROC) {
    CardOpen(&MEMORY_CARD, PROC, 1);
}
#pragma pop

/* tu file SuspendFatal */
#pragma push
#pragma force_active on
// what is wrong with the card, one step for each. CARD_STATUS is the probe result
// that keeps the message up in SuspendWaitForCard
void SuspendFatal(CardPrompt80290D58Proc *PROC) {
  MessageBoxOpen(CARD_MESSAGE, "FM_ERR_FATAL", 0, 1, 0);
  PROC->W.CARD_STATUS = CARD_STATUS_FATAL;
}
#pragma pop

/* tu file SuspendSectorSize */
#pragma push
#pragma force_active on
void SuspendSectorSize(CardPrompt80290D58Proc *PROC) {
  MessageBoxOpen(CARD_MESSAGE, "FM_ERR_N8192", 0, 1, 0);
  PROC->W.CARD_STATUS = CARD_STATUS_OK;
}
#pragma pop

/* tu file SuspendIoError */
#pragma push
#pragma force_active on
void SuspendIoError(CardPrompt80290D58Proc *PROC) {
  MessageBoxOpen(CARD_MESSAGE, "FM_ERR_IO", 0, 1, 0);
  PROC->W.CARD_STATUS = CARD_STATUS_OK;
}
#pragma pop

/* tu file SuspendCardBroken */
#pragma push
#pragma force_active on
void SuspendCardBroken(CardPrompt80290D58Proc *PROC) {
  MessageBoxOpen(CARD_MESSAGE, "FM_ERR_BROKEN3", 0, 1, 0);
  PROC->W.CARD_STATUS = CARD_STATUS_OK;
}
#pragma pop

/* tu file SuspendOtherCard */
#pragma push
#pragma force_active on
void SuspendOtherCard(CardPrompt80290D58Proc *PROC) {
  MessageBoxOpen(CARD_MESSAGE, "FM_ERR_OTHERCARD", 0, 1, 0);
  PROC->W.CARD_STATUS = CARD_STATUS_OK;
}
#pragma pop

/* tu file SuspendWrongDevice */
#pragma push
#pragma force_active on
void SuspendWrongDevice(CardPrompt80290D58Proc *PROC) {
  MessageBoxOpen(CARD_MESSAGE, "FM_ERR_WRONG", 0, 1, 0);
  PROC->W.CARD_STATUS = CARD_STATUS_WRONG_DEVICE;
}
#pragma pop

/* tu file SuspendNoCard */
#pragma push
#pragma force_active on
void SuspendNoCard(CardPrompt80290D58Proc *PROC) {
  MessageBoxOpen(CARD_MESSAGE, "FM_ERR_NOCARD", 0, 1, 0);
  PROC->W.CARD_STATUS = CARD_STATUS_NO_CARD;
}
#pragma pop

/* tu file SuspendWaitForCard */
#pragma push
#ifdef PORT_GAME_SDK
s32 CARDProbeEx(s32 chan, s32 *mem, s32 *sector);
#endif

#pragma force_active on
// waits until the state of the card changes, which another card does too. b gives up
PORT_C_ENTRY void SuspendWaitForCard(CardPrompt80290D58Proc *PROC) {
  s32 STATUS;

  PROC->W.MESSAGE = MessageGet("FM_IB");
  if (PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held) & PAD_KEY_B) {
    CARD_MESSAGE->STATE = MESSAGE_BOX_CLOSE;
    ProcGoto(PROC_OF(PROC), 9);
    return;
  }
  STATUS = CARDProbeEx(MCGetChannel(), NULL, NULL);
  if (STATUS == CARD_STATUS_BUSY) {
    return;
  }
  if (STATUS == CARD_STATUS_OTHER_ENCODING) {
    STATUS = CARD_STATUS_BROKEN;
  }
  if (STATUS == PROC->W.CARD_STATUS) {
    return;
  }
  CARD_MESSAGE->STATE = MESSAGE_BOX_CLOSE;
  switch (STATUS) {
  case CARD_STATUS_OK:
  case CARD_STATUS_SAVE_LOST:
    ProcGoto(PROC_OF(PROC), 0);
    break;
  case CARD_STATUS_NO_CARD:
    ProcGoto(PROC_OF(PROC), 2);
    break;
  case CARD_STATUS_WRONG_DEVICE:
    ProcGoto(PROC_OF(PROC), 3);
    break;
  }
}
#pragma pop

/* tu file SuspendCardResult */
#pragma push
#pragma force_active on
// the card was opened: goes to the writing or to the message about what is wrong
void SuspendCardResult(Proc802B0BB8 *PROC) {
    s32 STATUS;

    STATUS = vm_MCResult();
    switch (STATUS) {
    case CARD_STATUS_OK:
    case CARD_STATUS_SAVE_LOST:
        ProcGoto(PROC, 1);
        return;
    case CARD_STATUS_NO_CARD:
        ProcGoto(PROC, 2);
        return;
    case CARD_STATUS_WRONG_DEVICE:
        ProcGoto(PROC, 3);
        return;
    case CARD_STATUS_BROKEN:
    case CARD_STATUS_OTHER_ENCODING:
        ProcGoto(PROC, 4);
        return;
    case CARD_STATUS_IO_ERROR:
        ProcGoto(PROC, 5);
        return;
    case CARD_STATUS_SECTOR_SIZE:
        ProcGoto(PROC, 6);
        return;
    case CARD_STATUS_FATAL:
        ProcGoto(PROC, 7);
        return;
    case CARD_STATUS_NO_FILE:
    case CARD_STATUS_OTHER_CARD:
        ProcGoto(PROC, 8);
        return;
    default:
        ProcGoto(PROC, 7);
        return;
    }
}
#pragma pop

/* tu file SuspendMenuCloseCard */
#pragma push
#pragma force_active on
// closes the card
void SuspendMenuCloseCard(void) {
    CardClose(&MEMORY_CARD);
}
#pragma pop

/* tu file SuspendOpen */
#pragma push
#ifdef PORT_GAME_SDK
void memset(void *, s32, u32);
#endif

#pragma force_active on
// the suspend screen opens and looks at the card
void SuspendOpen(void *PROC) {
  memset(CARD_MESSAGE, 0, 0x1EA);
  CARD_MESSAGE->STATE = 0;
  CARD_MESSAGE->FLAGS = 0;
  CARD_MESSAGE->TIMER = 0;
  ((CardPrompt80290D58Proc *)PROC)->W.MESSAGE = (char *)"";
  ((CardPrompt80290D58Proc *)PROC)->W.ALPHA = 0;
  ((CardPrompt80290D58Proc *)PROC)->W.ALPHA_STEP = 0x20;
  CardOpen(&MEMORY_CARD, PROC, 1);
}
#pragma pop

/* tu file SuspendDraw */
#pragma push
PORT_C_BEGIN
extern const f32 lbl_80377688;
extern const f32 lbl_8037768C;
extern const f32 lbl_80377690;
PORT_C_END

#pragma force_active on
// draws the suspend screen: the message and the help line below
PORT_C_ENTRY void SuspendDraw(CardPrompt80290D58Proc *PROC) {
  Gfx2DStateBegin();
  Gfx2DStateTransform(lbl_80377688, lbl_80377688, lbl_8037768C, lbl_80377690);
  Gfx2DStateEnd();
  MessageBoxUpdate(CARD_MESSAGE);
  MessageBoxDraw(CARD_MESSAGE);
  PROC->W.ALPHA += PROC->W.ALPHA_STEP;
  if (PROC->W.ALPHA > 0xFF) {
    PROC->W.ALPHA = 0xFF;
  }
  if (PROC->W.ALPHA < 0) {
    PROC->W.ALPHA = 0;
  }
  Gfx2DStateBegin();
  Gfx2DStateAlpha(PROC->W.ALPHA);
  Gfx2DStateEnd();
  DrawHintLine((void *)PROC->W.MESSAGE, 0);
}
#pragma pop

/* tu file MapMenuStaticInit */
#pragma push
#pragma use_lmw_stmw on
PORT_C_BEGIN
#ifdef __MWERKS__
extern u8 lbl_80290EF0[];
extern u8 lbl_80290F08[];
extern u8 lbl_80290F20[];
extern u8 lbl_80290F74[];
extern u8 lbl_8029101C[];
extern u8 lbl_80291070[];
extern u8 lbl_802910C4[];
extern u8 lbl_80291118[];
extern u8 lbl_8029116C[];
extern u8 lbl_80375090[8];
#endif
PORT_C_END
#ifndef __MWERKS__
PORT_C_BEGIN
Menu8029051C MapMenuModel;
PORT_C_END
#endif
#ifdef __MWERKS__
PORT_C_BEGIN
extern void *lbl_80375628;
PORT_C_END
#else
PORT_C_BEGIN
Item8029116C lbl_80375628;
PORT_C_END
#endif
#ifdef __MWERKS__
PORT_C_BEGIN
extern void *lbl_8037562C;
PORT_C_END
#else
PORT_C_BEGIN
Item80291118 lbl_8037562C;
PORT_C_END
#endif
#ifdef __MWERKS__
PORT_C_BEGIN
extern void *lbl_80375630;
PORT_C_END
#else
PORT_C_BEGIN
Item802910C4 lbl_80375630;
PORT_C_END
#endif
#ifdef __MWERKS__
PORT_C_BEGIN
extern void *lbl_80375634;
PORT_C_END
#else
PORT_C_BEGIN
Item80291070 lbl_80375634;
PORT_C_END
#endif
#ifdef __MWERKS__
PORT_C_BEGIN
extern void *lbl_80375638;
PORT_C_END
#else
PORT_C_BEGIN
Item8029101C lbl_80375638;
PORT_C_END
#endif
#ifdef __MWERKS__
PORT_C_BEGIN
extern void *lbl_8037563C;
extern void *lbl_80375640;
PORT_C_END
#else
PORT_C_BEGIN
Item80290F74 lbl_80375640;
PORT_C_END
#endif
#ifdef __MWERKS__
PORT_C_BEGIN
extern void *lbl_8037564C;
PORT_C_END
#else
PORT_C_BEGIN
Item80290F20 lbl_8037564C;
PORT_C_END
#endif

#ifndef __MWERKS__
#include "game/port_map_menu.h"
// the entries of the map menu: units, guide, options, suspend and end turn. the second list is a debug menu nothing opens
PORT_C_BEGIN
Item8028E4B4 *lbl_80290EF0[6] = {&lbl_80375628, &lbl_8037562C, &lbl_80375634, &lbl_80375630, &lbl_80375638, NULL};
Item8028E4B4 *lbl_80375090[2] = {&lbl_8037564C, NULL};
PORT_C_END
#endif

#pragma push
#pragma force_active on
// builds the map menu and the two debug menus
PORT_C_ENTRY void MapMenuStaticInit(void) {
#ifdef __MWERKS__
  lbl_80375628 = VTABLE_ADDRESS_8028E1BC(lbl_8029116C);
  lbl_8037562C = VTABLE_ADDRESS_8028E1BC(lbl_80291118);
  lbl_80375630 = VTABLE_ADDRESS_8028E1BC(lbl_802910C4);
  lbl_80375634 = VTABLE_ADDRESS_8028E1BC(lbl_80291070);
  lbl_80375638 = VTABLE_ADDRESS_8028E1BC(lbl_8029101C);
  lbl_8037563C = MENU_VTABLE8028E500(lbl_80290FC8);
  lbl_80375640 = VTABLE_ADDRESS_8028E1BC(lbl_80290F74);
  MapMenuModel.vt = MENU_VTABLE8028E500(__vt__9V8028E500);
  MapMenuModel.name = lbl_80290EF0;
  MapMenuModel.vt = lbl_802905FC;
  MapMenuModel.vt = lbl_8029051C;
  lbl_8037564C = VTABLE_ADDRESS_8028E1BC(lbl_80290F20);
  lbl_80375650.vt = MENU_VTABLE8028E500(__vt__9V8028E500);
  lbl_80375650.vt = lbl_802905FC;
  lbl_80375650.name = lbl_80375090;
  lbl_80375650.vt = lbl_8029051C;
  lbl_80375658.vt = MENU_VTABLE8028E500(__vt__9V8028E500);
  lbl_80375658.name = lbl_80290F08;
  lbl_80375658.vt = lbl_802905FC;
#else
  MapMenuModel.LIST = PORT_MAP_MENU_ITEMS(lbl_80290EF0);
  lbl_80375658.LIST = lbl_80290F08;
#endif
}
#pragma pop

// its .ctors entry belongs to this unit
#pragma force_active on
PORT_CTOR_ENTRY static void *const MapMenuStaticInit__ctor = (void *)MapMenuStaticInit;
#pragma pop

/* tu file DebugResetLabel */
#pragma push
#pragma force_active on
// debug: back to the title screen
char *DebugResetLabel(void) {
  return "Reset";
}
#pragma pop

/* tu file DebugResetPick */
#pragma push
#pragma force_active on
s32 DebugResetPick(void) {
  GameSetNextScene(3);
  BMapGoto(6);
  ProcEndByName("E_BMapPlph");
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugMenuLabel */
#pragma push
#pragma force_active on
// debug: opens the debug menu
char *DebugMenuLabel(void) {
  return "#C13Debug";
}
#pragma pop

/* tu file DebugMenuIcon */
#pragma push
#pragma force_active on
s32 DebugMenuIcon(void) {
    return 1;
}
#pragma pop

/* tu file DebugMenuHelp */
#pragma push
#pragma force_active on
// its help text, "an introduction of the people who worked on this"
char *DebugMenuHelp(void) {
  return "\212J\224\255\202\311\216Q\211\301\202\265\202\304\202\242\202\351\220l\201X\202\314\217\320\211\356\202\305\202\267\201B";
}
#pragma pop

/* tu file DebugMenuPick */
#pragma push
// menu.h declares a C typedef of Menu8028E500 that clashes with the class in this unit
PORT_C_ENTRY Proc802B0BB8 *MenuGetFirst(Proc802B0BB8 *NODE);

PORT_C_BEGIN
void *MenuOpen(void *arg0, Proc802B0BB8 *arg1, u8 arg2);
PORT_C_END

#pragma force_active on
PORT_C_ENTRY s32 DebugMenuPick(void *MODEL, Proc802B0BB8 *MENU) {
  Proc802B0BB8 *PARENT = MenuGetFirst(MENU)->PARENT;
  lbl_802F99A8.MODE = MIND_NONE;
  CtrlInfoSlideOutLater(&lbl_802F99A8);
  MenuOpen(&lbl_80375658, PARENT, 0);
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugSaveLabel */
#pragma push
#pragma force_active on
// debug: saves in the middle of a map
PORT_C_ENTRY char *DebugSaveLabel(void) {
  return "#C13Save";
}
#pragma pop

/* tu file DebugSavePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 DebugSavePick(struct Item80290FC8 *MODEL, Proc802B0BB8 *MENU) {
  ProcStartBlocking(lbl_80290EA0, MenuGetFirst(MENU)->PARENT);
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DebugSaveState */
#pragma push
#ifdef __MWERKS__
u8 SystemIsValid(void *);
#else
PORT_C_ENTRY s32 SystemIsValid(void *);
#endif

#pragma force_active on
// grey when no card with a file of the game was found
PORT_C_ENTRY u8 DebugSaveState(void) {
  s32 HAS_CARD = SystemIsValid(&SYSTEM_RECORD);
  s32 STATE = MENU_ITEM_GREY;
  if (HAS_CARD) {
    STATE = MENU_ITEM_NORMAL;
  }
  return STATE;
}
#pragma pop

/* tu file MapEndLabel */
#pragma push
#pragma force_active on
// end the turn
char *MapEndLabel(void) {
  return MessageGet("MBM_TEND");
}
#pragma pop

/* tu file MapEndHelp */
#pragma push
#pragma force_active on
char *MapEndHelp(void) {
  return MessageGet("MH_BMEND");
}
#pragma pop

/* tu file MapEndPick */
#pragma push
#pragma force_active on
s32 MapEndPick(void) { lbl_802F99A8.MODE = MIND_END_TURN; return MENU_CLOSE | MENU_SOUND_SELECT; }
#pragma pop

/* tu file MapOptionsLabel */
#pragma push
#pragma force_active on
// options
char *MapOptionsLabel(void) {
  return MessageGet("MBM_ENV");
}
#pragma pop

/* tu file MapOptionsHelp */
#pragma push
#pragma force_active on
char *MapOptionsHelp(void) {
  return MessageGet("MH_BMENV");
}
#pragma pop

/* tu file MapOptionsPick */
#pragma push
#pragma force_active on
s32 MapOptionsPick(void *MODEL, Proc802B0BB8 *MENU) {
  ConfigOpen(MenuGetFirst(MENU)->PARENT);
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file MapSuspendLabel */
#pragma push
#pragma force_active on
// suspend
char *MapSuspendLabel(void) {
  return MessageGet("MBM_INTR");
}
#pragma pop

/* tu file MapSuspendHelp */
#pragma push
#pragma force_active on
char *MapSuspendHelp(void) {
  return MessageGet("MH_BMINTR");
}
#pragma pop

/* tu file MapSuspendPick */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

#include "game/menu/menu_model.h"

extern "C" {
#pragma push
#pragma force_active on
// a card has to be there, or a help window says so
s32 MapSuspendPick(struct Item802910C4 *SELF, Proc802B0BB8 *PROC, void *ITEM_PROC) {
  MenuProc *MENU = PROC_VIEW_OF(MenuProc, PROC);
  const MenuItemProc *ITEM = (const MenuItemProc *)ITEM_PROC;
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
    s32 ITEM_Y;
    s32 MENU_Y;
    void *TEXT;
    s32 ITEM_X;
    Menu8028E500 *MODEL;
    s32 MENU_X;
    TEXT = MessageGet("MW_NOCARD");
    MODEL = static_cast<Menu8028E500 *>(MENU->W.MENU);
    ITEM_X = ITEM->W.X;
    MENU_Y = MODEL->v22();
    ITEM_Y = ITEM->W.Y;
    MENU_X = MODEL->v21();
    HelpOpenNote(MENU_X + ITEM_X, MENU_Y + ITEM_Y, TEXT, PROC);
    return 0;
  }
  ProcStartBlocking(lbl_80290E88, PROC);
  return MENU_SOUND_SELECT;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file MapSuspendState */
#pragma push
#pragma force_active on
// grey without a card. a lesson of the guide goes without one
u8 MapSuspendState(void) {
  s32 STATE;
  u8 HAS_CARD;
  if (lbl_803753B0 & 0x10) {
    return MENU_ITEM_NORMAL;
  }
  HAS_CARD = SystemIsValid(&SYSTEM_RECORD);
  STATE = MENU_ITEM_GREY;
  if (HAS_CARD) {
    STATE = MENU_ITEM_NORMAL;
  }
  return STATE;
}
#pragma pop

/* tu file MapGuideLabel */
#pragma push
#pragma force_active on
// the guide
char *MapGuideLabel(void) {
  return MessageGet("MBM_TUT");
}
#pragma pop

/* tu file MapGuideHelp */
#pragma push
#pragma force_active on
char *MapGuideHelp(void) {
  return MessageGet("MH_BMTUT");
}
#pragma pop

/* tu file MapGuidePick */
#pragma push
#pragma force_active on
s32 MapGuidePick(struct Item80291118 *MODEL, Proc802B0BB8 *MENU, void *ITEM) {
  if (((MenuItemProc *)ITEM)->W.STATE != MENU_ITEM_NORMAL) {
    return MENU_SOUND_MISS;
  }
  TutorialOpen((sptr)MenuGetFirst(MENU)->PARENT);
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file MapUnitsLabel */
#pragma push
#pragma force_active on
// the list of units
char *MapUnitsLabel(void) {
  return MessageGet("MBM_UNITS");
}
#pragma pop

/* tu file MapUnitsHelp */
#pragma push
#pragma force_active on
char *MapUnitsHelp(void) {
  return MessageGet("MH_BMUNITS");
}
#pragma pop

#include "game/proto/map_menu.h"
