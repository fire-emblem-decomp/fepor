#include "m2c/m2c_prelude.h"
#include "game/save/system_record.h"
#include "game/system/proc_record.h"
#include "game/system/pad_record.h"
#include "game/proto/map_functions.h"
#include "game/proto/proc.h"
#include "game/proto/rect.h"
#include "game/proto/sound_manager.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings of this file in the original's order. the function itself is stripped
static void tu_pool_strings(const char **P) {
  P[0] = "\202\310\202\265";
  P[1] = "\203v\203\214\203C\203\204\201[";
  P[2] = "\202b\202o";
  P[3] = "\223\372\226{\214\352";
  P[4] = "English";
  P[5] = "German";
  P[6] = "French";
  P[7] = "Spanish";
  P[8] = "Italian";
  P[9] = "Dutch";
  P[10] = "";
  P[11] = "D_";
  P[12] = "F_";
  P[13] = "S_";
  P[14] = "I_";
  P[15] = "_D";
  P[16] = "_F";
  P[17] = "_S";
  P[18] = "_I";
  P[19] = "E_GameOver";
  P[20] = "RID_\203Q\201[\203\200\203I\201[\203o\201[-SP";
  P[21] = "RID_\203Q\201[\203\200\203I\201[\203o\201[";
  P[22] = "BGM_GAMEOVER1";
}

// the picture "game over", which has words of its own in spanish
#define GAME_OVER_PICTURE \
  (SYSTEM_RECORD.lang == LANGUAGE_SPANISH ? "RID_\203Q\201[\203\200\203I\201[\203o\201[-SP" : "RID_\203Q\201[\203\200\203I\201[\203o\201[")

void GameOverClose(void);
void GameOverInput(Proc802B0BB8 *PROC);
void GameOverShow(void);
void GameOverPreload(void);

#pragma force_active on

// the picture and its music until the player presses a or b
PORT_SECTION(".data") ProcWord GAME_OVER_SCRIPT[24] = {
  0x00002003, (ProcWord)"E_GameOver",
  0x0000200F, (ProcWord)&GameOverPreload,
  0x00032102, 0x000007D0,
  0x00001104,
  0x0000200F, (ProcWord)&MapViewHold,
  0x0000110C,
  0x0000200F, (ProcWord)&GameOverShow,
  0x00022102, 0x00000FA0,
  0x00001104,
  0x0000201A, (ProcWord)&GameOverInput,
  0x00032102, 0x00000FA0,
  0x00001104,
  0x0000200F, (ProcWord)&GameOverClose,
  0x00000000, 0x00000000
};

void GameOverStart(void *PARENT) {
  ProcStartBlocking(GAME_OVER_SCRIPT, PARENT);
}

void GameOverClose(void) {
  RectKill(GAME_OVER_PICTURE);
}

void GameOverInput(Proc802B0BB8 *PROC) {
  s32 HELD;

  HELD = PLAYER_PAD->held;
  if (HELD & (PLAYER_PAD->prev ^ HELD) & (PAD_KEY_A | PAD_KEY_B)) {
    ProcWake(PROC);
    BGMStopAll(5000);
  }
}

void GameOverShow(void) {
  SoundStopAll(250);
  BGMPlayIn(0, "BGM_GAMEOVER1", 100, 1);
  RectOpen((sptr)GAME_OVER_PICTURE, 0);
  MapWindowsClose();
  CtrlInfoClose();
}

void GameOverPreload(void) {
  vm_RectPreLoad(GAME_OVER_PICTURE);
  BGMStopAll(5000);
}
