#include "m2c/m2c_prelude.h"
#include "game/save/card_manager.h"
#include "game/save/system_record.h"
#include "game/screen/joy_boot_work.h"
#include "game/screen/gba_link_work.h"
#include "game/system/proc_record.h"
#include "game/system/pad_record.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/system/proc_commands.h"
#include "game/save/card_message_box.h"
#include "game/proto/debug_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/file_cache.h"
#include "game/proto/arena.h"
#include "game/proto/card_jobs.h"
#include "game/proto/rect.h"
#include "game/proto/sound_manager.h"
#include "game/proto/file_menu.h"
#include "game/proto/memory_card.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings of this file in the original's order. the function itself is stripped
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
  P[16] = "\202\310\202\265";
  P[17] = "\203v\203\214\203C\203\204\201[";
  P[18] = "\202b\202o";
  P[19] = "E_JoyBoot";
  P[20] = "E_JBSeq";
  P[21] = "SFX_SYS_SELECT1";
  P[22] = "MGBA_SAVE_OK";
  P[23] = "SFX_SYS_GBA_ERROR1";
  P[24] = "MGBA_SAVE_FAULT";
  P[25] = "MGBA_ERR_CONNECT";
  P[26] = "SFX_SYS_GBA_OK1";
  P[27] = "MGBA_OK_GBA1";
  P[28] = "MGBA_OK_GBA2";
  P[29] = "MGBA_OK_GBA3";
  P[30] = "MGBA_ERR_EMPTY";
  P[31] = "MGBA_ERR_DIFFERENT";
  P[32] = "MGBA_CONNECT";
  P[33] = "SFX_SYS_CANCEL1";
  P[34] = "MGBA_TRY";
  P[35] = "RID_\220\332\221\261";
  P[36] = "RID_\220\332\221\261EN";
  P[37] = "RID_\220\332\221\261_D";
  P[38] = "RID_\220\332\221\261_F";
  P[39] = "RID_\220\332\221\261_S";
  P[40] = "RID_\220\332\221\261_I";
  P[41] = "ReceivedData=%08X\012";
  P[42] = "Sent InitialCode=%c%c%c%c\012";
  P[43] = "Received InitialCode=%c%c%c%c (0x%08X)\012";
  P[44] = "client.bin";
}

// the link with an older fire emblem on a game boy advance. "E_JBSeq" is the screen: it asks, shows how far the transfer is, tells
// what was found and writes the reward to the memory card. "E_JoyBoot" does the link: it sends a small program (client.bin) to the
// game boy advance, which then answers with the code of the game in its slot

#ifdef PORT_GAME_SDK
#define GBA_JSTAT_PSF1 0x20
#define GBA_JSTAT_PSF0 0x10
#define GBA_JSTAT_SEND 0x08
#define GBA_JSTAT_RECV 0x02
#define SI_GBA 0x00040000

u8 *DVDGetCurrentDiskID(void);
void GBAInit(void);
s32 GBAGetProcessStatus(s32 CHANNEL, u8 *PERCENT);
s32 GBAGetStatus(s32 CHANNEL, u8 *STATUS);
s32 GBAJoyBootAsync(s32 CHANNEL, s32 COLOR, s32 SPEED, u8 *PROGRAM, s32 SIZE, u8 *STATUS, void (*CALLBACK)(s32, s32));
s32 GBARead(s32 CHANNEL, u8 *DATA, u8 *STATUS);
s32 GBAReset(s32 CHANNEL, u8 *STATUS);
s32 GBAWrite(s32 CHANNEL, u8 *DATA, u8 *STATUS);
u32 SIProbe(s32 CHANNEL);
void *memset(void *DATA, s32 VALUE, u32 SIZE);
#endif

// the code of a game boy advance game
#define GBA_GAME(A, B, C, D) ((A) << 24 | (B) << 16 | (C) << 8 | (D))
#define GBA_NO_ANSWER 0xFFFFFFFF
// both are set while the program on the other side runs
#define GBA_LINKED (GBA_JSTAT_PSF1 | GBA_JSTAT_PSF0)

// ticks without an answer until the link is given up
#define LINK_TICKS 240

// the labels of "E_JBSeq"
enum {
  LINK_ASK = 0,
  LINK_WRITTEN = 75,
  LINK_ERROR = 89,
  LINK_END = 99
};

// the labels of "E_JoyBoot"
enum {
  JOY_BOOT_TALK = 0,
  JOY_BOOT_SEARCH = 1,
  JOY_BOOT_FAIL = 2,
  JOY_BOOT_END = 3
};

extern u32 CONTROLLER_PORTS[];
#ifdef __MWERKS__
extern s8 *DISC_GAME_CODE;
extern void *JOY_BOOT_PROCESS;
#else
// the code of this game, which the disc starts with
static s8 *DISC_GAME_CODE;
static void *JOY_BOOT_PROCESS;
#endif
extern u8 GBA_IS_STARTED;
extern s8 GBA_IS_STARTED_READY;

void GbaLinkWaitAfterError(JoyBootSequenceProc *PROC);
void GbaLinkWaitAfterWriting(JoyBootSequenceProc *PROC);
void GbaLinkTellSaved(JoyBootSequenceProc *PROC);
void GbaLinkWriteCard(JoyBootSequenceProc *PROC);
void GbaLinkOpenCard(void *PROC);
void GbaLinkTellGame(JoyBootSequenceProc *PROC);
void GbaLinkShowProgress(JoyBootSequenceProc *PROC);
void GbaLinkWaitForGba(JoyBootSequenceProc *PROC);
void GbaLinkAsk(JoyBootSequenceProc *PROC);
void GbaLinkNothing(void);
void GbaLinkClose(JoyBootSequenceProc *PROC);
void GbaLinkOpen(JoyBootSequenceProc *PROC);
void GbaLinkDraw(JoyBootSequenceProc *PROC);
void GbaLinkStartJoyBoot(void);
void JoyBootSetFailed(JoyBootProc *PROC);
void JoyBootReadGame(JoyBootProc *PROC);
void JoyBootSendLanguage(JoyBootProc *PROC);
void JoyBootSendCode(JoyBootProc *PROC);
void JoyBootCheckCode(JoyBootProc *PROC);
void JoyBootReadCode(JoyBootProc *PROC);
void JoyBootSendProgram(JoyBootProc *PROC);
void JoyBootSearch(JoyBootProc *PROC);
void JoyBootClose(JoyBootProc *PROC);
void JoyBootLoad(JoyBootProc *PROC);
void JoyBootSent(s32 CHANNEL, s32 RESULT);

#pragma force_active on

// the link. the last part goes round and sends the language until the program answers with a game
PORT_SECTION(".data") ProcWord JOY_BOOT_SCRIPT[30] = {
  0x00002003, (ProcWord)"E_JoyBoot",
  0x54911001,
  0x00002004, (ProcWord)&JoyBootClose,
  0x0000200F, (ProcWord)&JoyBootLoad,
  // JOY_BOOT_SEARCH
  0x00011001,
  0x0000201A, (ProcWord)&JoyBootSearch,
  0x0000201A, (ProcWord)&JoyBootSendProgram,
  0x0000201A, (ProcWord)&JoyBootReadCode,
  0x0000200F, (ProcWord)&JoyBootCheckCode,
  0x0000201A, (ProcWord)&JoyBootSendCode,
  // JOY_BOOT_TALK
  0x00001001,
  0x0000201A, (ProcWord)&JoyBootSendLanguage,
  0x0000201A, (ProcWord)&JoyBootReadGame,
  0x0000100C,
  // JOY_BOOT_FAIL
  0x00021001,
  0x0000200F, (ProcWord)&JoyBootSetFailed,
  // JOY_BOOT_END
  0x00031001,
  0x0000100B,
  0x00000000
};

// the screen
PORT_SECTION(".data") ProcWord GBA_LINK_SCRIPT[46] = {
  0x00002003, (ProcWord)"E_JBSeq",
  0x0000200F, (ProcWord)&GbaLinkOpen,
  0x00002004, (ProcWord)&GbaLinkClose,
  0x00002005, (ProcWord)&GbaLinkDraw,
  0x00022102, 0x0000010A,
  0x00001104,
  // LINK_ASK
  0x00001001,
  0x0000200F, (ProcWord)&GbaLinkNothing,
  0x0000201A, (ProcWord)&GbaLinkAsk,
  0x001E100A,
  0x0000200F, (ProcWord)&GbaLinkStartJoyBoot,
  0x0000201A, (ProcWord)&GbaLinkWaitForGba,
  0x0000201A, (ProcWord)&GbaLinkShowProgress,
  0x0000200F, (ProcWord)&GbaLinkTellGame,
  0x0000200F, (ProcWord)&GbaLinkOpenCard,
  0x0000100A,
  0x0000200F, (ProcWord)&GbaLinkWriteCard,
  0x0000100A,
  0x0000200F, (ProcWord)&GbaLinkTellSaved,
  // LINK_WRITTEN
  0x004B1001,
  0x0000201A, (ProcWord)&GbaLinkWaitAfterWriting,
  0x0000100C,
  // LINK_ERROR
  0x00591001,
  0x0000201A, (ProcWord)&GbaLinkWaitAfterError,
  0x0000100C,
  // LINK_END
  0x00631001,
  0x00032102, 0x0000010A,
  0x00001104,
  0x00000000
};

static inline s32 link_progress(void) {
  return PROC_VIEW_OF(JoyBootProc, ProcFind(JOY_BOOT_SCRIPT))->W.PROGRESS;
}

static inline s32 link_state(void) {
  JoyBootProc *LINK = (JoyBootProc *)ProcFind(JOY_BOOT_SCRIPT);

  if (LINK == NULL) {
    return JOY_BOOT_IDLE;
  }
  return LINK->W.STATE;
}

static inline s32 link_answer(void) {
  JoyBootProc *LINK = (JoyBootProc *)ProcFind(JOY_BOOT_SCRIPT);

  return LINK == NULL ? -1 : (s32)PORT_RD32(u32, LINK->W.RESPONSE);
}

static inline void show_message(JoyBootSequenceProc *PROC, char *KEY, u8 PRESS_A) {
  MessageBoxOpen(PROC->W.WINDOW, MessageGet(KEY), 0, PRESS_A, 0);
}

// the link screen, PARENT waits until it is closed
void GbaLinkStart(void *PARENT) {
  ProcStartBlocking(GBA_LINK_SCRIPT, PARENT);
}

// a closes the message of an error
void GbaLinkWaitAfterError(JoyBootSequenceProc *PROC) {
  s32 HELD = PLAYER_PAD->held;

  if (HELD & (PLAYER_PAD->prev ^ HELD) & PAD_KEY_A) {
    SFXPlay("SFX_SYS_SELECT1", 100);
    PROC->W.WINDOW->STATE = MESSAGE_BOX_CLOSE;
    ProcWake(PROC_OF(PROC));
  }
}

// the same for the message after the card is written
void GbaLinkWaitAfterWriting(JoyBootSequenceProc *PROC) {
  s32 HELD = PLAYER_PAD->held;

  if (HELD & (PLAYER_PAD->prev ^ HELD) & PAD_KEY_A) {
    SFXPlay("SFX_SYS_SELECT1", 100);
    PROC->W.WINDOW->STATE = MESSAGE_BOX_CLOSE;
    ProcWake(PROC_OF(PROC));
  }
}

// tells whether the card was written
void GbaLinkTellSaved(JoyBootSequenceProc *PROC) {
  CardClose(&MEMORY_CARD);
  if (vm_MCResult() == 0) {
    show_message(PROC, "MGBA_SAVE_OK", 0);
  } else {
    SFXPlay("SFX_SYS_GBA_ERROR1", 100);
    show_message(PROC, "MGBA_SAVE_FAULT", 1);
  }
}

// writes what was opened to the card that is open now
void GbaLinkWriteCard(JoyBootSequenceProc *PROC) {
  if (vm_MCResult() == 0) {
    CardWriteSystem(&MEMORY_CARD, PROC);
  } else {
    CardClose(&MEMORY_CARD);
    SFXPlay("SFX_SYS_GBA_ERROR1", 100);
    show_message(PROC, "MGBA_SAVE_FAULT", 1);
    ProcGoto(PROC_OF(PROC), LINK_WRITTEN);
  }
}

void GbaLinkOpenCard(void *PROC) {
  CardOpen(&MEMORY_CARD, PROC, 1);
}

// tells which game was found, and each of the three opens something in the extras
void GbaLinkTellGame(JoyBootSequenceProc *PROC) {
  if (link_state() == JOY_BOOT_FAILED) {
    SFXPlay("SFX_SYS_GBA_ERROR1", 100);
    show_message(PROC, "MGBA_ERR_CONNECT", 1);
    ProcGoto(PROC_OF(PROC), LINK_ERROR);
  } else {
    switch (link_answer()) {
    // the binding blade
    case GBA_GAME('A', 'F', 'E', 'J'):
      SFXPlay("SFX_SYS_GBA_OK1", 100);
      show_message(PROC, "MGBA_OK_GBA1", 0);
      SYSTEM_RECORD.FLAGS |= SYSTEM_ART_BINDING_BLADE;
      break;
    // the blazing sword in its four versions
    case GBA_GAME('A', 'E', '7', 'J'):
    case GBA_GAME('A', 'E', '7', 'E'):
    case GBA_GAME('A', 'E', '7', 'X'):
    case GBA_GAME('A', 'E', '7', 'Y'):
      SFXPlay("SFX_SYS_GBA_OK1", 100);
      show_message(PROC, "MGBA_OK_GBA2", 0);
      SYSTEM_RECORD.FLAGS |= SYSTEM_ART_BLAZING_SWORD;
      break;
    // the sacred stones
    case GBA_GAME('B', 'E', '8', 'J'):
    case GBA_GAME('B', 'E', '8', 'E'):
    case GBA_GAME('B', 'E', '8', 'P'):
      SFXPlay("SFX_SYS_GBA_OK1", 100);
      show_message(PROC, "MGBA_OK_GBA3", 0);
      SYSTEM_RECORD.FLAGS |= SYSTEM_ART_SACRED_STONES;
      break;
    case 0:
      SFXPlay("SFX_SYS_GBA_ERROR1", 100);
      show_message(PROC, "MGBA_ERR_EMPTY", 1);
      ProcGoto(PROC_OF(PROC), LINK_ERROR);
      break;
    default:
      SFXPlay("SFX_SYS_GBA_ERROR1", 100);
      show_message(PROC, "MGBA_ERR_DIFFERENT", 1);
      ProcGoto(PROC_OF(PROC), LINK_ERROR);
      break;
    }
  }
  ProcEndScript(JOY_BOOT_SCRIPT);
}

// the message with the bar of the transfer. it is an error when the transfer doesn't begin in time
void GbaLinkShowProgress(JoyBootSequenceProc *PROC) {
  u8 PROGRESS;
  s32 STATE;

  PROGRESS = link_progress();
  if (!(PROC->W.WINDOW->FLAGS & 1)) {
    show_message(PROC, "MGBA_CONNECT", 0);
  }
  if (PROGRESS != 0) {
    Gfx2DStateBegin();
    Gfx2DStateTransform(154.0f, 292.0f, 0.0f, 1.0f);
    Gfx2DStateTexture(NULL, 0x10);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(0.0f, 0.0f, 300.0f, 10.0f);
    Gfx2DSetColor(100, 100, 100, 0xFF);
    Gfx2DEndDraw();
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(-1.0f);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(0.0f, 0.0f, PROGRESS * 3, 10.0f);
    Gfx2DSetColor(0, 0xFF, 0, 0xFF);
    Gfx2DEndDraw();
  } else {
    PROC->W.FRAMES++;
    if (PROC->W.FRAMES > LINK_TICKS) {
      SFXPlay("SFX_SYS_GBA_ERROR1", 100);
      show_message(PROC, "MGBA_ERR_CONNECT", 1);
      ProcGoto(PROC_OF(PROC), LINK_ERROR);
      ProcEndScript(JOY_BOOT_SCRIPT);
    }
    return;
  }
  STATE = link_state();
  if (STATE == JOY_BOOT_DONE || STATE == JOY_BOOT_FAILED) {
    PROC->W.WINDOW->STATE = MESSAGE_BOX_CLOSE;
    ProcWake(PROC_OF(PROC));
  }
}

// waits for a game boy advance, b goes back
void GbaLinkWaitForGba(JoyBootSequenceProc *PROC) {
  if (link_state() == JOY_BOOT_SENDING) {
    PROC->W.FRAMES = 0;
    PROC->W.WINDOW->STATE = MESSAGE_BOX_CLOSE;
    ProcWake(PROC_OF(PROC));
  } else if (PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held) & PAD_KEY_B) {
    SFXPlay("SFX_SYS_CANCEL1", 100);
    PROC->W.WINDOW->STATE = MESSAGE_BOX_CLOSE;
    ProcGoto(PROC_OF(PROC), LINK_ASK);
    ProcEndScript(JOY_BOOT_SCRIPT);
  }
}

// the picture that says how to connect the two: a begins, b leaves
void GbaLinkAsk(JoyBootSequenceProc *PROC) {
  s32 HELD;
  s32 TRIG;

  HELD = PLAYER_PAD->held;
  TRIG = HELD & (PLAYER_PAD->prev ^ HELD);
  if (TRIG & PAD_KEY_A) {
    SFXPlay("SFX_SYS_SELECT1", 100);
    show_message(PROC, "MGBA_TRY", 0);
    ProcWake(PROC_OF(PROC));
    return;
  }
  if (TRIG & PAD_KEY_B) {
    SFXPlay("SFX_SYS_CANCEL1", 100);
    PROC->W.WINDOW->STATE = MESSAGE_BOX_CLOSE;
    ProcGoto(PROC_OF(PROC), LINK_END);
  }
}

void GbaLinkNothing(void) {
}

void GbaLinkClose(JoyBootSequenceProc *PROC) {
  if (PROC->W.WINDOW) {
    ArenaFree((u8 *)PROC->W.WINDOW);
    PROC->W.WINDOW = NULL;
  }
  RectKill(0);
  ProcEndScript(JOY_BOOT_SCRIPT);
}

// loads the picture, one for each language
void GbaLinkOpen(JoyBootSequenceProc *PROC) {
  MessageBox *WINDOW;

  PROC->W.WINDOW = ArenaAlloc(sizeof(MessageBox), "", 0);
  WINDOW = PROC->W.WINDOW;
  memset(WINDOW, 0, sizeof(MessageBox));
  WINDOW->STATE = 0;
  WINDOW->FLAGS = 0;
  WINDOW->TIMER = 0;
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_JAPANESE:
    RectOpen((sptr)"RID_\220\332\221\261", PROC);
    break;
  case LANGUAGE_ENGLISH:
    RectOpen((sptr)"RID_\220\332\221\261EN", PROC);
    break;
  case LANGUAGE_GERMAN:
    RectOpen((sptr)"RID_\220\332\221\261_D", PROC);
    break;
  case LANGUAGE_FRENCH:
    RectOpen((sptr)"RID_\220\332\221\261_F", PROC);
    break;
  case LANGUAGE_SPANISH:
    RectOpen((sptr)"RID_\220\332\221\261_S", PROC);
    break;
  case LANGUAGE_ITALIAN:
    RectOpen((sptr)"RID_\220\332\221\261_I", PROC);
    break;
  case LANGUAGE_DUTCH:
    goto OTHER;
  case 7:
    RectOpen((sptr)"RID_\220\332\221\261", PROC);
    break;
  default:
  OTHER:
    RectOpen((sptr)"RID_\220\332\221\261", PROC);
    break;
  }
}

// draws the message on every tick
void GbaLinkDraw(JoyBootSequenceProc *PROC) {
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 100.0f, 1.0f);
  Gfx2DStateEnd();
  MessageBoxUpdate(PROC->W.WINDOW);
  MessageBoxDraw((MessageBox *)PROC->W.WINDOW);
}

void GbaLinkStartJoyBoot(void) {
  ProcStart(JOY_BOOT_SCRIPT, (void *)PROC_PRIORITY_DEFAULT);
}

void JoyBootSetFailed(JoyBootProc *PROC) {
  PROC->W.STATE = JOY_BOOT_FAILED;
}

// reads the answer. as long as it is still looking in the slot, the script asks again
void JoyBootReadGame(JoyBootProc *PROC) {
  if (GBAGetStatus(PROC->W.CHANNEL, &PROC->W.STATUS) != 0 || (PROC->W.STATUS & GBA_LINKED) != GBA_LINKED) {
    ProcGoto(PROC_OF(PROC), JOY_BOOT_FAIL);
    return;
  }
  if (PROC->W.STATUS == (GBA_LINKED | GBA_JSTAT_SEND)) {
    GBARead(PROC->W.CHANNEL, (u8 *)&PROC->W.RESPONSE, &PROC->W.STATUS);
    DebugPrint("ReceivedData=%08X\012", PORT_RD32(u32, PROC->W.RESPONSE));
    if (PORT_RD32(u32, PROC->W.RESPONSE) != GBA_NO_ANSWER) {
      ProcGoto(PROC_OF(PROC), JOY_BOOT_END);
      PROC->W.STATE = JOY_BOOT_DONE;
      return;
    }
    ProcWake(PROC_OF(PROC));
  }
}

// sends the language once the last word was taken
void JoyBootSendLanguage(JoyBootProc *PROC) {
  if (GBAGetStatus(PROC->W.CHANNEL, &PROC->W.STATUS) != 0 || (PROC->W.STATUS & GBA_LINKED) != GBA_LINKED) {
    ProcGoto(PROC_OF(PROC), JOY_BOOT_FAIL);
    return;
  }
  if (!(PROC->W.STATUS & GBA_JSTAT_RECV)) {
    if (GBAWrite(PROC->W.CHANNEL, (u8 *)&PROC->W.COMMAND, &PROC->W.STATUS) != 0 || (PROC->W.STATUS & GBA_LINKED) != GBA_LINKED) {
      ProcGoto(PROC_OF(PROC), JOY_BOOT_FAIL);
      return;
    }
    ProcWake(PROC_OF(PROC));
  }
}

// sends the code of this game back, after which the program is linked. sets the word for the language on the way
void JoyBootSendCode(JoyBootProc *PROC) {
  PROC->W.TIMER++;
  if (PROC->W.TIMER > LINK_TICKS) {
    ProcGoto(PROC_OF(PROC), JOY_BOOT_FAIL);
    return;
  }
  if (GBAGetStatus(PROC->W.CHANNEL, &PROC->W.STATUS) != 0) {
    return;
  }
  if (PROC->W.STATUS != GBA_JSTAT_PSF1) {
    return;
  }
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_GERMAN:
    PROC->W.COMMAND = GBA_GAME('d', 'd', 'd', 'd');
    break;
  case LANGUAGE_FRENCH:
    PROC->W.COMMAND = GBA_GAME('f', 'f', 'f', 'f');
    break;
  case LANGUAGE_SPANISH:
    PROC->W.COMMAND = GBA_GAME('s', 's', 's', 's');
    break;
  case LANGUAGE_ITALIAN:
    PROC->W.COMMAND = GBA_GAME('i', 'i', 'i', 'i');
    break;
  default:
    PROC->W.COMMAND = GBA_GAME('e', 'e', 'e', 'e');
    break;
  }
  if (GBAWrite(PROC->W.CHANNEL, (u8 *)DISC_GAME_CODE, &PROC->W.STATUS) != 0) {
    return;
  }
  GBAGetStatus(PROC->W.CHANNEL, &PROC->W.STATUS);
  if (PROC->W.STATUS == GBA_LINKED) {
    DebugPrint("Sent InitialCode=%c%c%c%c\012", DISC_GAME_CODE[0], DISC_GAME_CODE[1], DISC_GAME_CODE[2], DISC_GAME_CODE[3]);
    ProcWake(PROC_OF(PROC));
    PROC->W.TIMER = 0;
  }
}

// the program has to answer with the code that was written into it
void JoyBootCheckCode(JoyBootProc *PROC) {
  u32 CODE;

  CODE = PORT_RD32(u32, PROC->W.RESPONSE);
  if ((u32)(CODE >> 24) == (u32)DISC_GAME_CODE[0] && (u8)(CODE >> 16) == (u32)DISC_GAME_CODE[1] && (u8)(CODE >> 8) == (u32)DISC_GAME_CODE[2] &&
      (u8)CODE == (u32)DISC_GAME_CODE[3]) {
    PORT_WR32(u32, PROC->W.RESPONSE, GBA_NO_ANSWER);
    return;
  }
  ProcGoto(PROC_OF(PROC), JOY_BOOT_FAIL);
}

// waits until the program runs and reads its first word
void JoyBootReadCode(JoyBootProc *PROC) {
  PROC->W.TIMER++;
  if (PROC->W.TIMER > LINK_TICKS) {
    ProcGoto(PROC_OF(PROC), JOY_BOOT_FAIL);
    return;
  }
  if (GBAReset(PROC->W.CHANNEL, &PROC->W.STATUS) != 0) return;
  if (GBAGetStatus(PROC->W.CHANNEL, &PROC->W.STATUS) != 0) return;
  if (PROC->W.STATUS != (GBA_JSTAT_PSF1 | GBA_JSTAT_SEND)) return;
  if (GBARead(PROC->W.CHANNEL, (u8 *)&PROC->W.RESPONSE, &PROC->W.STATUS) != 0) return;
  {
    u32 CODE = PORT_RD32(u32, PROC->W.RESPONSE);
    DebugPrint("Received InitialCode=%c%c%c%c (0x%08X)\012", (CODE >> 24) & 0xFF, (CODE >> 16) & 0xFF, (CODE >> 8) & 0xFF, CODE & 0xFF, CODE);
  }
  PROC->W.TIMER = 0;
  ProcWake(PROC_OF(PROC));
}

// sends the program, and searches again when nothing moves for too long
void JoyBootSendProgram(JoyBootProc *PROC) {
  s32 BUSY;

  if (PROC->W.RESULT == 0) {
    ProcWake(PROC_OF(PROC));
    PROC->W.TIMER = 0;
    PROC->W.PROGRESS = 100;
    return;
  }
  PROC->W.STATE = JOY_BOOT_SENDING;
  JOY_BOOT_PROCESS = PROC;
  GBAJoyBootAsync(PROC->W.CHANNEL, PROC->W.CHANNEL, 1, PROC->W.BUFFER, PROC->W.SIZE, &PROC->W.STATUS, JoyBootSent);
  BUSY = GBAGetProcessStatus(PROC->W.CHANNEL, &PROC->W.PROGRESS);
  PROC->W.TIMER++;
  if (PROC->W.TIMER > LINK_TICKS && BUSY == 0) {
    ProcGoto(PROC_OF(PROC), JOY_BOOT_SEARCH);
  }
}

// the transfer is over
void JoyBootSent(s32 CHANNEL, s32 RESULT) {
  ((JoyBootProc *)JOY_BOOT_PROCESS)->W.RESULT = RESULT;
}

typedef struct {
  s32 v[4];
} Ports;

// looks for a game boy advance in the four controller ports
void JoyBootSearch(JoyBootProc *PROC) {
  s32 i;
  s32 *PORT;
  Ports PORTS;
  Ports FOUND;

  PROC->W.STATE = JOY_BOOT_SEARCHING;
  PORT = PORTS.v;
  for (i = 0; i < 4; i++) {
    PORTS = *(Ports *)CONTROLLER_PORTS;
    if (SIProbe(*PORT) == SI_GBA) {
      FOUND = *(Ports *)CONTROLLER_PORTS;
      PROC->W.CHANNEL = FOUND.v[i];
      PROC->W.RESULT = JOY_BOOT_PENDING;
      PROC->W.TIMER = 0;
      ProcWake(PROC_OF(PROC));
      return;
    }
    PORT++;
  }
}

void JoyBootClose(JoyBootProc *PROC) {
  PROC->W.STATE = JOY_BOOT_IDLE;
  CacheReleasePath("client.bin");
}

// the start of a game boy advance program
typedef struct JoyBootClientHeader {
  u8 PAD0[0xAC];
  u8 GAME_CODE[4];
} JoyBootClientHeader;

PORT_LAYOUT(JoyBootClientHeaderLayout, PORT_OFFSET(JoyBootClientHeader, GAME_CODE) == 0xAC)

// the bytes its checksum is made of, which stands right behind them
#define GBA_HEADER_FIRST 0xA0
#define GBA_HEADER_CHECKSUM 0xBD

#pragma ppc_unroll_instructions_limit 140
#pragma opt_common_subs off
// loads the program and gives it the code of this game
void JoyBootLoad(JoyBootProc *PROC) {
  u8 *CODE;
  u8 CHECKSUM;
  s32 INDEX;
  u8 *BUFFER;
  JoyBootClientHeader *HEADER;
  s32 SIZE;

  if (GBA_IS_STARTED_READY == 0) {
    GBA_IS_STARTED = 0;
    GBA_IS_STARTED_READY = 1;
  }
  if (GBA_IS_STARTED == 0) {
    GBAInit();
    GBA_IS_STARTED = 1;
  }
  PROC->W.BUFFER = (u8 *)CacheLoad("client.bin");
  SIZE = CacheGetSize("client.bin");
  if (SIZE < 0xE400) {
    SIZE = 0xE400;
  }
  PROC->W.SIZE = SIZE;
  PROC->W.TIMER = 0;
  PROC->W.PROGRESS = 0;
  PROC->W.STATE = JOY_BOOT_IDLE;
  CacheAddFlags("client.bin", 4);
  CODE = (u8 *)DVDGetCurrentDiskID();
  DISC_GAME_CODE = (s8 *)CODE;
  BUFFER = PROC->W.BUFFER;
  HEADER = (JoyBootClientHeader *)BUFFER;
  HEADER->GAME_CODE[0] = CODE[0];
  HEADER->GAME_CODE[1] = CODE[1];
  HEADER->GAME_CODE[2] = CODE[2];
  HEADER->GAME_CODE[3] = CODE[3];
  CHECKSUM = 0xE7;
  for (INDEX = GBA_HEADER_FIRST; INDEX < GBA_HEADER_CHECKSUM; INDEX++) {
    CHECKSUM -= BUFFER[INDEX];
  }
  BUFFER[INDEX] = CHECKSUM;
}

// the four controller ports
PORT_SECTION(".rodata") u32 CONTROLLER_PORTS[4] = {0, 1, 2, 3};
