#include "m2c/m2c_prelude.h"
#include "game/save/card_jobs_work.h"
#include "game/save/system_record.h"
#include "game/system/proc_record.h"
#include "game/system/game_flags.h"
#include "game/gfx/texture_palette.h"
#include "game/port_os_clock.h"
#include "game/save/stream_record.h"
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/save_functions.h"
#include "game/proto/proc.h"
#include "game/proto/arena.h"
#include "game/proto/card_jobs.h"
#include "game/proto/memory_card.h"
#ifndef __MWERKS__
#include "game/proto/stream_write.h"
#endif
#ifdef PORT_AURORA
#include "game/port_runtime.h"
#endif
#ifdef FEPOR_RUNTIME
#include "game/map/game_state.h"
PORT_C_BEGIN
#include "game/save/card_save_script.h"
PORT_C_END
#endif
#include "game/widget_and_panel_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/game_new.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// the jobs with the memory card. each is a process that mounts the card, does its steps and waits after each one until the sdk
// has called back. a step that fails jumps to the label CARD_FAILED at the end, and vm_MCResult tells how it went

// the strings of the file, in the original's order. the function itself is stripped
static void tu_pool_strings(const char **P) {
  P[0] = "E_MCMount";
  P[1] = "\223\372\226{\214\352";
  P[2] = "English";
  P[3] = "German";
  P[4] = "French";
  P[5] = "Spanish";
  P[6] = "Italian";
  P[7] = "Dutch";
  P[8] = "";
  P[9] = "D_";
  P[10] = "F_";
  P[11] = "S_";
  P[12] = "I_";
  P[13] = "_D";
  P[14] = "_F";
  P[15] = "_S";
  P[16] = "_I";
  P[17] = "E_MCCreate";
  P[18] = "E_MCRead";
  P[19] = "E_MCWrite";
  P[20] = "E_MCExist";
  P[21] = "E_MCFormat";
  P[22] = "FIREEMBLEM8";
  P[23] = "MCWrite()\202\314\217\210\227\235\216\236\212\324:%dms\012";
  P[24] = "window/cardicon.tpl";
  P[25] = "MCRead()\202\314\217\210\227\235\216\236\212\324:%dms\012";
  P[26] = "MCCreate()\202\314\217\210\227\235\216\236\212\324:%dms\012";
  P[27] = "WORKING";
  P[28] = "UNLOCKED";
  P[29] = "READY...\220\263\217\355";
  P[30] = "BUSY...\217\210\227\235\222\206";
  P[31] = "WRONGDEVICE...\210\331\217\355\202\310\203f\203o\203C\203X";
  P[32] = "NOCARD...\203J\201[\203h\202\252\221\266\215\335\202\265\202\310\202\242";
  P[33] = "NOFILE...\203t\203@\203C\203\213\202\252\221\266\215\335\202\265\202\310\202\242";
  P[34] = "IOERROR...\223\374\217o\227\315\203G\203\211\201[";
  P[35] = "BROKEN...\211\363\202\352\202\275\203\201\203\202\203\212\201[\203J\201[\203h";
  P[36] = "EXIST...\221\266\215\335\202\267\202\351";
  P[37] = "NOENT...\213\363\202\253\203G\203\223\203g\203\212\202\314\225s\221\253";
  P[38] = "INSSPACE...";
  P[39] = "NOPERM...";
  P[40] = "LIMIT...\214\300\212E";
  P[41] = "NAMETOOLONG...\226\274\221O\202\252\222\267\202\267\202\254\202\351";
  P[42] = "ENCODING...\212C\212O\203t\203H\201[\203}\203b\203g\215\317\202\335\203\201\203\202\203\212\201[\203J\201[\203h";
  P[43] = "CANCELED...\203L\203\203\203\223\203Z\203\213\202\263\202\352\202\275";
  P[44] = "FATAL_ERROR...\222v\226\275\223I\202\310\203G\203\211\201[";
  P[45] = "%s\012";
  P[46] = "GFEJ01";
  P[47] = "GFEE01";
  P[48] = "C:\134FE8.mci";
  P[49] = "length=%d\012";
  P[50] = "\203}\203E\203\223\203g\216\236\212\324:%d %d\012";
}

#pragma cplusplus on
#include "game/save/stream_classes.h"
#include "game/save/stream_inlines.h"

extern "C" {
extern ProcWord MCMountScript[];
extern ProcWord MCCreateScript[];
extern ProcWord MCReadScript[];
extern ProcWord MCWriteScript[];
extern ProcWord MCExistScript[];
extern ProcWord MCFormatScript[];

void MCDetached(s32 CHANNEL, s32 RESULT);
void MCStepDone(s32 CHANNEL, s32 RESULT);
#ifdef __MWERKS__
void *ArenaAlloc(s32 SIZE, char *FILE, s32 LINE);
void *__nw__FUl(u32 SIZE);
V8028E1BC *__ct__9V8028E1D0FPCc(V8028E1BC *STREAM, const char *PATH);
s32 StreamOpenFile(V8028E1BC *STREAM, const char *PATH);
void StreamSave(V8028EBB8 *STREAM, char *PATH);
#endif
#ifdef PORT_GAME_SDK
void *memset(void *MEMORY, s32 VALUE, u32 BYTES);
int strcmp(const char *FIRST, const char *SECOND);
char *strcpy(char *TO, const char *FROM);
#endif
}

#define CARD MCWork
// the last label of the scripts, and the one of the mount script for a card that can't be checked
#define CARD_FAILED 99
#define CARD_UNCHECKED 80
#define CRC_POLYNOMIAL 0xEDB88320

#ifdef PORT_AURORA
#define TICKS_TO_MS(TICKS) OSTicksToMilliseconds(TICKS)
#define INIT_CARD() fepor_card_init("GFEP", "01")
#define CARDFormatAsync fepor_card_format_async
#else
#define TICKS_TO_MS(TICKS) ((TICKS) / ((GAME_OS_BUS_CLOCK / 4) / 1000))
#define INIT_CARD() CARDInit()
extern "C" s32 CARDFormatAsync(s32 CHANNEL, CARDCallback CALLBACK);
#endif

// the first page of the file: the picture beside the file in the console's own menu, 96x32, and three pictures of 32x32 that
// its icon goes through, each kind with a palette of 256 colours
typedef struct CardIconBlock800EA530 {
  u32 BANNER[0xC00 / sizeof(u32)];
  u32 BANNER_PALETTE[0x200 / sizeof(u32)];
  u32 ICON_0[0x400 / sizeof(u32)];
  u32 ICON_1[0x400 / sizeof(u32)];
  u32 ICON_2[0x400 / sizeof(u32)];
  u32 ICON_PALETTE[0x200 / sizeof(u32)];
  PORT_BE32(u32) CRC;
  PORT_BE32(u32) CRC_COPY;
} CardIconBlock800EA530;

PORT_LAYOUT(CardIconBlock800EA530Layout,
  PORT_OFFSET(CardIconBlock800EA530, BANNER_PALETTE) == 0xC00 &&
  PORT_OFFSET(CardIconBlock800EA530, ICON_0) == 0xE00 &&
  PORT_OFFSET(CardIconBlock800EA530, ICON_1) == 0x1200 &&
  PORT_OFFSET(CardIconBlock800EA530, ICON_2) == 0x1600 &&
  PORT_OFFSET(CardIconBlock800EA530, ICON_PALETTE) == 0x1A00 &&
  PORT_OFFSET(CardIconBlock800EA530, CRC) == 0x1C00 &&
  PORT_OFFSET(CardIconBlock800EA530, CRC_COPY) == 0x1C04)

#pragma force_active on
#pragma defer_codegen on
#pragma use_lmw_stmw on

extern "C" {
static inline u32 milliseconds(u32 TICKS) {
  return TICKS_TO_MS(TICKS);
}

#pragma push
#pragma auto_inline off
// mounts the card in slot a without a process and waits for it. true if it can be used
u8 MCMountNow(void) {
  u8 IS_USABLE;
  u32 START;
  s32 BYTES;
  s32 SECTOR_BYTES;
  s32 RESULT;

  START = OSGetTick();
  IS_USABLE = 0;
  INIT_CARD();
  do {
    RESULT = CARDProbeEx(0, &BYTES, &SECTOR_BYTES);
  } while (RESULT == CARD_RESULT_BUSY);
  if (RESULT >= 0 && CARDMountAsync(0, CARD.WORK_AREA, 0, 0) >= 0) {
    do {
      RESULT = CARDGetResultCode(0);
    } while (RESULT == CARD_RESULT_BUSY);
    switch (RESULT) {
    case CARD_RESULT_READY:
    case CARD_RESULT_BROKEN:
      if (CARDCheckAsync(0, 0) < 0) {
        CARDUnmount(0);
        goto END;
      }
      do {
        RESULT = CARDGetResultCode(0);
      } while (RESULT == CARD_RESULT_BUSY);
      break;
    }
    switch (RESULT) {
    case CARD_RESULT_READY:
      IS_USABLE = 1;
      break;
    case CARD_RESULT_BROKEN:
    case CARD_RESULT_ENCODING:
      CARDUnmount(0);
      break;
    }
  }
END:
  // "mount time"
  DebugPrint("\203}\203E\203\223\203g\216\236\212\324:%d %d\012", milliseconds(OSGetTick() - START), IS_USABLE);
  return IS_USABLE;
}
#pragma pop

static inline u8 is_ready(void) {
  u8 RESULT = 0;
  if (CARD.state == CARD_RESULT_READY && CARD.IS_BUSY == 0) {
    RESULT = 1;
  }
  return RESULT;
}
}

#ifdef __MWERKS__
inline V8028EBB8::V8028EBB8(s32 LENGTH) {
  BEGIN = ArenaAlloc(LENGTH, "", 0);
  CUR = BEGIN;
  SIZE = LENGTH;
  OWNED = 1;
}
#endif

extern "C" {
// for the debug menu: copies a file from the card to the developers' pc. NULL for the game's own file and path
void MCExportFile(char *NAME, char *PATH) {
  CARDStat STAT;
  CARDFileInfo *FILE;
  V8028EBB8 *COPY;
  s32 LENGTH;

  if (NAME == NULL) {
    NAME = CARD_FILE_NAME;
  }
  if (PATH == NULL) {
    PATH = "C:\134FE8.mci";
  }
  MCMountNow();
  FILE = CARD.file;
  CARD.state = CARDOpen(0, NAME, FILE);
  if (is_ready()) {
    CARDGetStatus(0, CARD.file[0].fileNo, &STAT);
    LENGTH = STAT.length;
    DebugPrint("length=%d\012", LENGTH);
    COPY = new V8028EBB8(LENGTH);
    CARDRead(FILE, COPY->v0(), LENGTH, 0);
    COPY->CUR = COPY->v0() + LENGTH;
    CARDClose(FILE);
    StreamSave(COPY, PATH);
    delete COPY;
  }
}

static inline V8028E1BC *open_stream(const char *PATH) {
  V8028E1BC *STREAM = (V8028E1BC *)__nw__FUl(sizeof(V8028E1BC));
  if (STREAM != NULL) {
    STREAM = (V8028E1BC *)__ct__9V8028E1D0FPCc(STREAM, PATH);
  }
  return STREAM;
}

// how the console shows the file: its banner, an icon of three pictures that goes to and fro, and where its text is
static inline void set_icon_status(CARDStat *STAT) {
  STAT->commentAddr = CARD_SECTOR_BYTES;
  STAT->iconAddr = 0;
  CARDSetBannerFormat(STAT, CARD_STAT_BANNER_C8);
  CARDSetIconFormat(STAT, 0, CARD_STAT_ICON_C8);
  CARDSetIconFormat(STAT, 1, CARD_STAT_ICON_C8);
  CARDSetIconSpeed(STAT, 0, CARD_STAT_SPEED_SLOW);
  CARDSetIconFormat(STAT, 2, CARD_STAT_ICON_C8);
  CARDSetIconSpeed(STAT, 1, CARD_STAT_SPEED_MIDDLE);
  CARDSetIconFormat(STAT, 3, CARD_STAT_ICON_NONE);
  CARDSetIconSpeed(STAT, 2, CARD_STAT_SPEED_SLOW);
  CARDSetIconSpeed(STAT, 3, CARD_STAT_SPEED_END);
  CARDSetIconAnim(STAT, CARD_STAT_ANIM_BOUNCE);
}

// for the debug menu: the other way
void MCImportFile(const char *PATH, const char *NAME) {
  V8028E1BC *COPY;
  s32 LENGTH;

  if (PATH == NULL) {
    PATH = "C:\134FE8.mci";
  }
  if (NAME == NULL) {
    NAME = CARD_FILE_NAME;
  }
  COPY = open_stream(PATH);
#ifndef __MWERKS__
  if (COPY == NULL) {
    return;
  }
#endif
  LENGTH = StreamOpenFile(COPY, PATH);
  DebugPrint("length=%d\012", LENGTH);
  if (LENGTH > 0) {
    MCMountNow();
    CARDDelete(CARD.chan, NAME);
    CARD.state = CARDCreate(CARD.chan, NAME, LENGTH, CARD.file);
    if (is_ready()) {
      CARD.state = CARDWrite(CARD.file, COPY->v0(), LENGTH, 0);
      if (is_ready()) {
        CARD.state = CARDClose(CARD.file);
        if (is_ready()) {
          CARDStat STAT;
          s32 FILE_NUMBER = CARD.file[0].fileNo;
          CARDGetStatus(CARD.chan, FILE_NUMBER, &STAT);
          set_icon_status(&STAT);
          CARDSetStatus(CARD.chan, FILE_NUMBER, &STAT);
        }
      }
    }
  }
#ifdef __MWERKS__
  delete COPY;
#else
  port_destroy_memory_stream(COPY, 1);
#endif
}

// makes the card library think that another disc is in
static inline void set_disc_id(const char *ID) {
#ifdef PORT_AURORA
  const char GAME[] = {ID[0], ID[1], ID[2], ID[3], '\0'};
  const char MAKER[] = {ID[4], ID[5], '\0'};
  fepor_card_init("GFEP", "01");
  CARDSetGameAndMaker(0, GAME, MAKER);
#else
  // the boot info at 0x80000000 starts with the disc id
  DVDDiskID *DISC = (DVDDiskID *)0x80000000;
  DISC->gameName[0] = ID[0];
  DISC->gameName[1] = ID[1];
  DISC->gameName[2] = ID[2];
  DISC->gameName[3] = ID[3];
  DISC->company[0] = ID[4];
  DISC->company[1] = ID[5];
#endif
}

#pragma push
#pragma opt_propagation off
// for the debug menu: moves the file of the japanese game to the american one
void MCConvertRegion(void) {
  set_disc_id("GFEJ01");
  MCMountNow();
  CARD.state = CARDOpen(0, CARD_FILE_NAME, CARD.file);
  if (is_ready()) {
    CARD.buffer = (u8 *)ArenaAlloc(CARD_FILE_BYTES, "", 0);
    CARDRead(CARD.file, CARD.buffer, CARD_FILE_BYTES, 0);
    CARDClose(CARD.file);
    CARDDelete(CARD.chan, CARD_FILE_NAME);
    set_disc_id("GFEE01");
    MCMountNow();
    CARD.state = CARDCreate(CARD.chan, CARD_FILE_NAME, CARD_FILE_BYTES, CARD.file);
    if (is_ready()) {
      CARD.state = CARDWrite(CARD.file, CARD.buffer, CARD_FILE_BYTES, 0);
      if (is_ready()) {
        CARDClose(CARD.file);
      }
    }
    ArenaFree(CARD.buffer);
    CARD.buffer = 0;
  }
}
#pragma pop

// whether the step before is still under way, the scripts wait for it
s32 MCIsBusy(void) {
  s32 RESULT = 0;
  if (CARD.state == CARD_RESULT_BUSY || CARD.IS_BUSY != 0) {
    RESULT = 1;
  }
  return RESULT;
}

// what the sdk calls when a step is done
void MCStepDone(s32 CHANNEL, s32 RESULT) {
  CARD.state = CARDGetResultCode(CARD.chan);
  CARD.IS_BUSY = 0;
}

// and when the player pulls the card out
void MCDetached(s32 CHANNEL, s32 RESULT) {
  CARD.mounted = 0;
  CARD.opened = 0;
  CARD.IS_BUSY = 0;
  CARD.state = CARD_RESULT_NOCARD;
}

// ends a job when the last step has failed. true if it did
u8 MCHasFailed(void *PROC) {
  if (CARD.state < 0) {
    ProcGoto((Proc802B0BB8 *)PROC, CARD_FAILED);
    CARD.IS_BUSY = 0;
    return 1;
  }
  return 0;
}

// script call MCResult
s32 vm_MCResult(void) {
  return CARD.state;
}

void MCSetResult(s32 RESULT) {
  CARD.state = RESULT;
}

s32 MCGetChannel(void) {
  return CARD.chan;
}

// prints the last result
void MCPrintResult(void) {
  char *TEXT = 0;

  switch (CARD.state) {
  case CARD_RESULT_UNLOCKED:
    TEXT = "UNLOCKED";
    break;
  case CARD_RESULT_READY:
    TEXT = "READY...\220\263\217\355";
    break;
  case CARD_RESULT_BUSY:
    TEXT = "BUSY...\217\210\227\235\222\206";
    break;
  case CARD_RESULT_WRONGDEVICE:
    TEXT = "WRONGDEVICE...\210\331\217\355\202\310\203f\203o\203C\203X";
    break;
  case CARD_RESULT_NOCARD:
    TEXT = "NOCARD...\203J\201[\203h\202\252\221\266\215\335\202\265\202\310\202\242";
    break;
  case CARD_RESULT_NOFILE:
    TEXT = "NOFILE...\203t\203@\203C\203\213\202\252\221\266\215\335\202\265\202\310\202\242";
    break;
  case CARD_RESULT_IOERROR:
    TEXT = "IOERROR...\223\374\217o\227\315\203G\203\211\201[";
    break;
  case CARD_RESULT_BROKEN:
    TEXT = "BROKEN...\211\363\202\352\202\275\203\201\203\202\203\212\201[\203J\201[\203h";
    break;
  case CARD_RESULT_EXIST:
    TEXT = "EXIST...\221\266\215\335\202\267\202\351";
    break;
  case CARD_RESULT_NOENT:
    TEXT = "NOENT...\213\363\202\253\203G\203\223\203g\203\212\202\314\225s\221\253";
    break;
  case CARD_RESULT_INSSPACE:
    TEXT = "INSSPACE...";
    break;
  case CARD_RESULT_NOPERM:
    TEXT = "NOPERM...";
    break;
  case CARD_RESULT_LIMIT:
    TEXT = "LIMIT...\214\300\212E";
    break;
  case CARD_RESULT_NAMETOOLONG:
    TEXT = "NAMETOOLONG...\226\274\221O\202\252\222\267\202\267\202\254\202\351";
    break;
  case CARD_RESULT_ENCODING:
    TEXT = "ENCODING...\212C\212O\203t\203H\201[\203}\203b\203g\215\317\202\335\203\201\203\202\203\212\201[\203J\201[\203h";
    break;
  case CARD_RESULT_CANCELED:
    TEXT = "CANCELED...\203L\203\203\203\223\203Z\203\213\202\263\202\352\202\275";
    break;
  case CARD_RESULT_FATAL_ERROR:
    TEXT = "FATAL_ERROR...\222v\226\275\223I\202\310\203G\203\211\201[";
    break;
  }
  DebugPrint("%s\012", TEXT);
}

void MCSetBusy(void) {
  lbl_803753B0 |= CARD_BUSY;
}

void MCSetIdle(void) {
  lbl_803753B0 &= ~CARD_BUSY;
}

// whether a file has been made to the end, it starts with WORKING until its icon is written
u8 MCFileIsComplete(const char *FILE) {
  return strcmp(FILE, "WORKING") != 0;
}

static inline bool is_waiting(void) {
  return CARD.state == CARD_RESULT_BUSY || CARD.IS_BUSY;
}

static inline bool is_idle(void) {
  return CARD.state == CARD_RESULT_READY && !CARD.IS_BUSY;
}

// looks for a card in slot a, again and again while the slot is busy
bool MCMountProbe(Proc802B0BB8 *PROC) {
  CARD.chan = 0;
  CARD.mounted = 0;
  CARD.opened = 0;
  CARD.IS_BUSY = 0;
  CARD.state = CARDProbeEx(CARD.chan, 0, &CARD.SECTOR_BYTES);
  if (is_waiting()) {
    return 1;
  }
  if (!is_idle()) {
    ProcGoto(PROC, CARD_FAILED);
    return 1;
  }
  return is_waiting();
}

void MCMountCard(void *PROC) {
  if (!is_ready()) {
    ProcGoto((Proc802B0BB8 *)PROC, CARD_FAILED);
    return;
  }
  if (CARD.SECTOR_BYTES != CARD_SECTOR_BYTES) {
    CARD.state = CARD_RESULT_OTHER_SECTORS;
    ProcGoto((Proc802B0BB8 *)PROC, CARD_FAILED);
    return;
  }
  CARD.IS_BUSY = 1;
  CARD.state = CARDMountAsync(CARD.chan, &CARD, MCDetached, MCStepDone);
}

void MCMountCheck(void *PROC) {
  switch (CARD.state) {
  case CARD_RESULT_READY:
  case CARD_RESULT_BROKEN:
    CARD.IS_BUSY = 1;
    CARD.state = CARDCheckAsync(CARD.chan, MCStepDone);
    if (CARD.state < 0) ProcGoto((Proc802B0BB8 *)PROC, CARD_UNCHECKED);
    break;
  }
}

// a card that has to be formatted is mounted as well
void MCMountEnd(void) {
  switch (CARD.state) {
  case CARD_RESULT_READY:
    CARD.mounted = 1;
    break;
  case CARD_RESULT_BROKEN:
  case CARD_RESULT_ENCODING:
    CARD.mounted = 1;
    break;
  }
}

void MCMountStart(void) {
  CARD.tick = OSGetTick();
}

void MCMount(void *PARENT) {
  if (PARENT == NULL) {
    ProcStart(MCMountScript, (Proc802B0BB8 *)2);
  } else {
    ProcStartBlocking(MCMountScript, (Proc802B0BB8 *)PARENT);
  }
}

// deletes the old file
void MCCreateDeleteOld(void *PROC) {
  if (MCHasFailed(PROC)) {
    return;
  }
  if (CARDOpen(CARD.chan, CARD_FILE_NAME, CARD.file) != CARD_RESULT_NOFILE) {
    CARDClose(CARD.file);
    CARD.IS_BUSY = 1;
    CARD.state = CARDDeleteAsync(CARD.chan, CARD_FILE_NAME, MCStepDone);
  } else {
    CARD.state = CARD_RESULT_READY;
    CARD.IS_BUSY = 0;
  }
}

void MCCreateFile(void *PROC) {
  if (!MCHasFailed(PROC)) {
    CARD.IS_BUSY = 1;
    CARD.state = CARDCreateAsync(CARD.chan, CARD_FILE_NAME, CARD_FILE_BYTES, CARD.file, MCStepDone);
    MCHasFailed(PROC);
  }
}

// fills the new file with zeros and the page with the settings. it says WORKING in place of the icon until the last step
void MCCreateData(void *PROC) {
  if (MCHasFailed(PROC)) {
    return;
  }
  CARD.opened = 1;
  MemFillWords(CARD.buffer, 0, CARD_FILE_BYTES);
  strcpy((char *)CARD.buffer, "WORKING");
  CardMakeFirstBlock(&((CardFile801E6198 *)CARD.buffer)->CHAPTERS[0]);
  CardWriteComments(((CardFile801E6198 *)CARD.buffer)->CHAPTERS[0].TEXT);
  CARD.IS_BUSY = 1;
  CARD.state = CARDWriteAsync(CARD.file, CARD.buffer, CARD_FILE_BYTES, 0, MCStepDone);
  MCHasFailed(PROC);
}

void MCCreateStatus(void *PROC) {
  CARDStat STAT;
  s32 FILE_NUMBER;

  if (MCHasFailed(PROC)) return;
  FILE_NUMBER = CARD.file[0].fileNo;
  CARDGetStatus(CARD.chan, FILE_NUMBER, &STAT);
  set_icon_status(&STAT);
  CARD.IS_BUSY = 1;
  CARD.state = CARDSetStatusAsync(CARD.chan, FILE_NUMBER, &STAT, MCStepDone);
  MCHasFailed(PROC);
}

// the console's menu doesn't copy the file to another card
void MCCreateNoCopy(void *PROC) {
#ifndef PORT_AURORA
  u8 ATTRIBUTES;
  s32 FILE_NUMBER;
#endif

  if (MCHasFailed(PROC)) {
    return;
  }
#ifdef PORT_AURORA
  CARD.state = fepor_card_mark_no_copy(CARD.file);
  CARD.IS_BUSY = 0;
#else
  FILE_NUMBER = CARD.file[0].fileNo;
  CARDGetAttributes(CARD.chan, FILE_NUMBER, &ATTRIBUTES);
  ATTRIBUTES |= CARD_ATTR_NO_COPY;
  CARD.IS_BUSY = 1;
  CARD.state = CARDSetAttributesAsync(CARD.chan, FILE_NUMBER, ATTRIBUTES, MCStepDone);
#endif
  MCHasFailed(PROC);
}

// the table of the common crc32
static inline void make_crc_table(u32 *TABLE) {
  u32 i;
  u32 VALUE;
  s32 BIT;

  for (i = 0; i < 256; i++) {
    VALUE = i;
    for (BIT = 0; BIT < 8; BIT++) {
      if (VALUE & 1) {
        VALUE = (VALUE >> 1) ^ CRC_POLYNOMIAL;
      } else {
        VALUE >>= 1;
      }
    }
    TABLE[i] = VALUE;
  }
}

static inline u32 crc_of(u32 *TABLE, u8 *DATA, s32 BYTES) {
  u32 CRC = 0xFFFFFFFF;
  s32 i;

  for (i = 0; i < BYTES; i++) {
    CRC = (CRC >> 8) ^ TABLE[(u8)(CRC ^ DATA[i])];
  }
  return CRC ^ 0xFFFFFFFF;
}

#define IMAGE(TEXTURES, INDEX) ((u32 *)PORT_PTR(void, PORT_PTR(ResFixA, TexturesGet(TEXTURES, INDEX)->a)->data))
#define COLORS(TEXTURES, INDEX) ((u32 *)PORT_PTR(void, PORT_PTR(ResFixB, TexturesGet(TEXTURES, INDEX)->b)->data))

static inline void fill_icon_block(CardIconBlock800EA530 *BLOCK) {
  ResFixHdr *TEXTURES;
  u32 *TABLE;
  u8 *PAGE = (u8 *)BLOCK;

  TexturesLoadSlot(&TEXTURES, "window/cardicon.tpl");
  MemCopyWords(BLOCK->BANNER, IMAGE(TEXTURES, 0), sizeof(BLOCK->BANNER));
  MemCopyWords(BLOCK->BANNER_PALETTE, COLORS(TEXTURES, 0), sizeof(BLOCK->BANNER_PALETTE));
  MemCopyWords(BLOCK->ICON_0, IMAGE(TEXTURES, 1), sizeof(BLOCK->ICON_0));
  MemCopyWords(BLOCK->ICON_1, IMAGE(TEXTURES, 2), sizeof(BLOCK->ICON_1));
  MemCopyWords(BLOCK->ICON_2, IMAGE(TEXTURES, 3), sizeof(BLOCK->ICON_2));
  MemCopyWords(BLOCK->ICON_PALETTE, COLORS(TEXTURES, 1), sizeof(BLOCK->ICON_PALETTE));
  TexturesReleaseSlot(&TEXTURES);
  TABLE = (u32 *)ArenaAlloc(256 * sizeof(u32), "", 0);
  make_crc_table(TABLE);
#ifdef __MWERKS__
  MemFillWords(&BLOCK->CRC, crc_of(TABLE, PAGE, PORT_OFFSET(CardIconBlock800EA530, CRC)), 2 * sizeof(u32));
#else
  u32 CRC = crc_of(TABLE, PAGE, PORT_OFFSET(CardIconBlock800EA530, CRC));
  PORT_WR32(u32, BLOCK->CRC, CRC);
  PORT_WR32(u32, BLOCK->CRC_COPY, CRC);
#endif
  ArenaFree((u8 *)TABLE);
}

// the last step: the page with the icon
void MCCreateIcon(void *PROC) {
  if (MCHasFailed(PROC)) return;
  fill_icon_block((CardIconBlock800EA530 *)CARD.buffer);
  CARD.IS_BUSY = 1;
  CARD.state = CARDWriteAsync(CARD.file, CARD.buffer, CARD_SECTOR_BYTES, 0, MCStepDone);
  MCHasFailed(PROC);
}

static inline void close_file(void) {
  if (CARD.opened) {
    CARDClose(CARD.file);
    CARD.opened = 0;
  }
}

static inline void unmount(void) {
  if (CARD.mounted) {
    if (CARD.mounted) {
      CARDUnmount(CARD.chan);
      CARD.mounted = 0;
    }
  }
}

void MCCreateEnd(void) {
  CardWork800EA2E0 *WORK;
  ArenaFree(CARD.buffer);
  CARD.buffer = 0;
  close_file();
  unmount();
  WORK = &CARD;
  WORK->tick = OSGetTick() - WORK->tick;
  // "MCCreate() took"
  DebugPrint("MCCreate()\202\314\217\210\227\235\216\236\212\324:%dms\012", TICKS_TO_MS(WORK->tick));
}

// makes the game's file. BUFFER has CARD_FILE_BYTES and is freed at the end
#ifdef __MWERKS__
void MCCreate(s32 BUFFER, void *PARENT) {
#else
void MCCreate(u8 *BUFFER, void *PARENT) {
#endif
  CARD.buffer = (u8 *)BUFFER;
  ProcStartBlocking(MCCreateScript, (Proc802B0BB8 *)PARENT);
}

void MCReadData(void *PROC) {
  if (MCHasFailed(PROC)) {
    return;
  }
  CARD.state = CARDOpen(CARD.chan, CARD_FILE_NAME, CARD.file);
  switch (CARD.state) {
  case CARD_RESULT_NOFILE:
    ProcEnd((Proc802B0BB8 *)PROC);
    return;
  }
  memset(CARD.buffer, 0x55555555, CARD_FILE_BYTES);
  CARD.opened = 1;
  CARD.IS_BUSY = 1;
  CARD.state = CARDReadAsync(CARD.file, CARD.buffer, CARD_FILE_BYTES, 0, MCStepDone);
  MCHasFailed(PROC);
}

void MCReadEnd(void *PROC) {
  CardWork800EA2E0 *WORK;
  if (!MCHasFailed(PROC)) {
    close_file();
    unmount();
    WORK = &CARD;
    WORK->tick = OSGetTick() - WORK->tick;
    DebugPrint("MCRead()\202\314\217\210\227\235\216\236\212\324:%dms\012", TICKS_TO_MS(WORK->tick));
  }
}

// reads the whole file into BUFFER
void MCRead(void *BUFFER, sptr PARENT) {
  CARD.buffer = (u8 *)BUFFER;
  ProcStartBlocking(MCReadScript, (Proc802B0BB8 *)PARENT);
}

void MCWriteData(void *PROC) {
  CARDFileInfo *FILE;

  if (MCHasFailed(PROC)) {
    return;
  }
  CARD.state = CARDOpen(CARD.chan, CARD_FILE_NAME, FILE = CARD.file);
  switch (CARD.state) {
  case CARD_RESULT_NOFILE:
    ProcEnd((Proc802B0BB8 *)PROC);
    return;
  }
  CARD.opened = 1;
  CARD.IS_BUSY = 1;
  CARD.state = CARDWriteAsync(FILE, CARD.buffer, CARD.LENGTH, CARD.OFFSET, MCStepDone);
  MCHasFailed(PROC);
}

void MCWriteStatus(void *PROC) {
  CARDStat STAT;
  s32 FILE_NUMBER;

  if (MCHasFailed(PROC)) {
    return;
  }
#ifdef FEPOR_RUNTIME
  Proc802B0BB8 *P = static_cast<Proc802B0BB8 *>(PROC);
  if (CARD.state == CARD_RESULT_READY && P->PARENT->START == CARD_SAVE_SCRIPT && lbl_8033A708.SAVE_PLACE == 4) {
    fepor_chapter_save_written();
  }
#endif
  if (CARD.COMMENT < 0) {
    return;
  }
  FILE_NUMBER = CARD.file[0].fileNo;
  CARDGetStatus(CARD.chan, FILE_NUMBER, &STAT);
  set_icon_status(&STAT);
  STAT.commentAddr = CARD.COMMENT;
  CARD.IS_BUSY = 1;
  CARD.state = CARDSetStatusAsync(CARD.chan, FILE_NUMBER, &STAT, MCStepDone);
  MCHasFailed(PROC);
}

static inline bool has_right_crc(CardIconBlock800EA530 *BLOCK) {
  u32 *TABLE;
  u8 *PAGE = (u8 *)BLOCK;
  u32 CRC;
  if (PORT_RD32(u32, BLOCK->CRC) != PORT_RD32(u32, BLOCK->CRC_COPY)) {
    return 0;
  }
  TABLE = (u32 *)ArenaAlloc(256 * sizeof(u32), "", 0);
  make_crc_table(TABLE);
  CRC = crc_of(TABLE, PAGE, PORT_OFFSET(CardIconBlock800EA530, CRC));
  ArenaFree((u8 *)TABLE);
  return PORT_RD32(u32, BLOCK->CRC) == CRC;
}

// writes the page with the icon again when it is damaged in memory, where the whole file is
void MCWriteIcon(Proc802B0BB8 *PROC) {
  CardIconBlock800EA530 *BLOCK;

  if (MCHasFailed(PROC)) {
    return;
  }
  BLOCK = (CardIconBlock800EA530 *)(CARD.buffer - CARD.OFFSET);
  if (has_right_crc(BLOCK)) {
    return;
  }
  fill_icon_block(BLOCK);
  CARD.IS_BUSY = 1;
  CARD.state = CARDWriteAsync(CARD.file, BLOCK, CARD_SECTOR_BYTES, 0, MCStepDone);
  MCHasFailed(PROC);
}

void MCWriteEnd(void *PROC) {
  CardWork800EA2E0 *WORK;
  if (!MCHasFailed(PROC)) {
    close_file();
    unmount();
    WORK = &CARD;
    WORK->tick = OSGetTick() - WORK->tick;
    DebugPrint("MCWrite()\202\314\217\210\227\235\216\236\212\324:%dms\012", TICKS_TO_MS(WORK->tick));
  }
}

// writes LENGTH bytes to OFFSET of the file. the whole file is in memory and DATA is the part at OFFSET
void MCWrite(void *DATA, s32 LENGTH, sptr OFFSET, sptr COMMENT, sptr PARENT) {
  CARD.buffer = (u8 *)DATA;
  CARD.LENGTH = LENGTH;
  CARD.OFFSET = OFFSET;
  CARD.COMMENT = COMMENT;
  ProcStartBlocking(MCWriteScript, (Proc802B0BB8 *)PARENT);
}

void MCExistCheck(void) {
  CARD.state = CARDOpen(CARD.chan, CARD_FILE_NAME, CARD.file);
  if (CARD.state != CARD_RESULT_NOFILE) {
    CARDClose(CARD.file);
  }
}

// looks whether the card has the file, vm_MCResult has the answer
void MCExist(void *PARENT) {
  ProcStartBlocking(MCExistScript, (Proc802B0BB8 *)PARENT);
}

void MCDeleteNow(void) {
  MCMountNow();
  CARD.state = CARDDelete(CARD.chan, CARD_FILE_NAME);
}

void MCFormatStart(void *PROC) {
  CARD.IS_BUSY = 1;
  CARD.state = CARDFormatAsync(CARD.chan, MCStepDone);
  if (CARD.state < 0) {
    ProcGoto((Proc802B0BB8 *)PROC, CARD_FAILED);
    CARD.IS_BUSY = 0;
  }
}

void MCFormat(sptr PARENT) {
  ProcStartBlocking(MCFormatScript, (Proc802B0BB8 *)PARENT);
}

PORT_SECTION(".data") ProcWord MCMountScript[20] = {
  0x00002003, (ProcWord)"E_MCMount",
  0x54911001,
  0x0000200F, (ProcWord)&MCMountStart,
  0x00002014, (ProcWord)&MCMountProbe,
  0x0000200F, (ProcWord)&MCMountCard,
  0x00002014, (ProcWord)&MCIsBusy,
  0x0000200F, (ProcWord)&MCMountCheck,
  0x00002014, (ProcWord)&MCIsBusy,
  0x00501001,
  0x0000200F, (ProcWord)&MCMountEnd,
  0x00631001,
  0x00000000
};

PORT_SECTION(".data") ProcWord MCCreateScript[37] = {
  0x00002003, (ProcWord)"E_MCCreate",
  0x00002004, (ProcWord)&MCCreateEnd,
  0x0000200F, (ProcWord)&MCSetBusy,
  0x0000200F, (ProcWord)&MCMount,
  0x0000100A,
  0x0000200F, (ProcWord)&MCCreateDeleteOld,
  0x00002014, (ProcWord)&MCIsBusy,
  0x0000200F, (ProcWord)&MCCreateFile,
  0x00002014, (ProcWord)&MCIsBusy,
  0x0000200F, (ProcWord)&MCCreateData,
  0x00002014, (ProcWord)&MCIsBusy,
  0x0000200F, (ProcWord)&MCCreateStatus,
  0x00002014, (ProcWord)&MCIsBusy,
  0x0000200F, (ProcWord)&MCCreateNoCopy,
  0x00002014, (ProcWord)&MCIsBusy,
  0x0000200F, (ProcWord)&MCCreateIcon,
  0x00002014, (ProcWord)&MCIsBusy,
  0x00631001,
  0x0000200F, (ProcWord)&MCSetIdle,
  0x00000000
};

PORT_SECTION(".data") ProcWord MCReadScript[13] = {
  0x00002003, (ProcWord)"E_MCRead",
  0x0000200F, (ProcWord)&MCMount,
  0x0000100A,
  0x0000200F, (ProcWord)&MCReadData,
  0x00002014, (ProcWord)&MCIsBusy,
  0x0000200F, (ProcWord)&MCReadEnd,
  0x00631001,
  0x00000000
};

PORT_SECTION(".data") ProcWord MCWriteScript[25] = {
  0x00002003, (ProcWord)"E_MCWrite",
  0x0000200F, (ProcWord)&MCSetBusy,
  0x0000200F, (ProcWord)&MCMount,
  0x0000100A,
  0x0000200F, (ProcWord)&MCWriteData,
  0x00002014, (ProcWord)&MCIsBusy,
  0x0000200F, (ProcWord)&MCWriteStatus,
  0x00002014, (ProcWord)&MCIsBusy,
  0x0000200F, (ProcWord)&MCWriteIcon,
  0x00002014, (ProcWord)&MCIsBusy,
  0x0000200F, (ProcWord)&MCWriteEnd,
  0x00631001,
  0x0000200F, (ProcWord)&MCSetIdle,
  0x00000000
};

PORT_SECTION(".data") ProcWord MCExistScript[8] = {
  0x00002003, (ProcWord)"E_MCExist",
  0x0000200F, (ProcWord)&MCMount,
  0x0000100A,
  0x0000200F, (ProcWord)&MCExistCheck,
  0x00000000
};

PORT_SECTION(".data") ProcWord MCFormatScript[13] = {
  0x00002003, (ProcWord)"E_MCFormat",
  0x0000200F, (ProcWord)&MCSetBusy,
  0x0000100A,
  0x0000200F, (ProcWord)&MCFormatStart,
  0x00002014, (ProcWord)&MCIsBusy,
  0x00631001,
  0x0000200F, (ProcWord)&MCSetIdle,
  0x00000000
};
}
#pragma force_active off
