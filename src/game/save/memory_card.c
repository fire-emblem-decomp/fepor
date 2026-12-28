#include "m2c/m2c_prelude.h"
#include "game/save/card_block.h"
#include "game/save/card_file.h"
#include "game/map/game_state.h"
#include "game/save/card_manager.h"
#include "game/save/card_save_script.h"
#include "game/save/system_record.h"
#include "game/window_and_item_vtbl.h"
#include "game/byte_pointer_vtbl.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/menu/card_prompt_work.h"
#include "game/save/card_create_work.h"
#include "game/save/card_open_work.h"
#include "game/save/card_save_work.h"
#include "game/save/card_new_game_work.h"
#include "game/save/card_erase_work.h"
#include "game/save/card_copy_work.h"
#include "game/save/card_sweep_script.h"
#include "game/system/proc_record.h"
#include "game/map/mind_record.h"
#include "game/item/convoy_items.h"
#include "game/item/forge_records.h"
#include "game/map/map_objects_list.h"
#include "game/system/game_flags.h"
#include "game/script/save_buffer_sizes.h"
#include "game/port_late_free.h"
#include "game/port_os_clock.h"
#include "game/save/save_slot.h"
#include "game/save/stream_record.h"
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/save_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/proc.h"
#include "game/proto/map_buildings.h"
#include "game/proto/arena.h"
#include "game/proto/card_jobs.h"
#include "game/proto/bm_state.h"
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
  P[44] = "E_CreateSeq";
  P[45] = "E_OpenSeq";
  P[46] = "E_SweepSeq";
  P[47] = "MemoryCard::Close()\012";
  P[48] = "MemoryCard::RawOpen()\012";
  P[49] = "BMST";
  P[50] = "MDST";
  P[51] = "UNIP";
  P[52] = "SOKO";
  P[53] = "FWEP";
  P[54] = "T  T";
  P[55] = "MemoryCard::Open()\012";
  P[56] = "MemoryCard::Delete()\012";
  P[57] = "MemoryCard::Create()\012";
  P[58] = "MemoryCard::Exist()\012";
  P[59] = "MIND";
  P[60] = "FM_TITLE";
  P[61] = "[\220V\213K]";
  P[62] = "[--]";
  P[63] = "%4d/%02d/%02d %2d:%02d %s";
  P[64] = "%d/%02d/%02d %2d:%02d %s";
  P[65] = "%d.%d.%d %2d:%02d %s";
  P[66] = "[%2d\216\374\226\332]";
  P[67] = "[%2d]";
  P[68] = "CRC:0x%08X\012";
}

// the file of the game on a memory card, "MemoryCard" in its messages. CardOpen reads all of it into a buffer, the other functions
// look for a save in there or write one block back, and CardClose lets go of the buffer. each of the longer operations is a script,
// which waits in every step until the card is done

#pragma cplusplus on
#undef NULL
#define NULL 0
#include "game/proto/map_functions.h"
#include "game/save/stream_classes.h"
#include "game/save/stream_inlines.h"

#ifdef PORT_GAME_SDK
extern "C" {
typedef struct {
  s32 sec, min, hour, mday, mon, year, wday, yday, msec, usec;
} OSCalendarTime;
void OSTicksToCalendarTime(s64 TICKS, OSCalendarTime *TIME);
void *memcpy(void *TO, const void *FROM, u32 SIZE);
int snprintf(char *TEXT, u32 SIZE, const char *FORMAT, ...);
int sprintf(char *TEXT, const char *FORMAT, ...);
u32 strlen(const char *TEXT);
}
#endif

#ifdef __MWERKS__
extern "C" {
void BMLoad(Glb8033A708 *STATE, Stream8028E1BC *STREAM);
Stream8028E1BC *__ct__9V8028E1D0FPCc(Stream8028E1BC *STREAM, const char *DATA);
}
#endif

extern "C" {
extern ProcWord CARD_CREATE_SCRIPT[];
extern ProcWord CARD_OPEN_SCRIPT[];
extern ProcWord CARD_NEW_GAME_SCRIPT[];
extern ProcWord CARD_ERASE_SCRIPT[];
extern ProcWord CARD_COPY_SCRIPT[];
extern ProcWord CARD_ERASE_SUSPEND_SCRIPT[];

void CardWriteErasedSuspend(CardMgr *CARD, sptr PARENT);
void CardWriteCopy(CardMgr *CARD, CardCopyProc *PROC, s32 FROM, s32 TO);
void CardWriteErasedFile(void *CARD, void *PARENT, s32 FILE_ID);
void CardWriteNewGame(CardMgr *CARD, void *PARENT, s32 FILE_ID, s32 DIFFICULTY, s32 FIXED_GROWTH);
void CardMakeSave(CardMgr *CARD, CardSaveProc *PROC);
void CardCheckFile(CardMgr *CARD, u8 SAME_CARD);
void CardMakeSampleFiles(CardMgr *CARD);
void SaveWriteHeader(SaveSlot801E4640 *SAVE);

#pragma use_lmw_stmw on

static inline u32 sum_of(SaveSlot801E4640 *SAVE) {
  u32 *TABLE;
  u32 SUM;

  TABLE = (u32 *)ArenaAlloc(0x400, "", 0);
  Crc32Table(TABLE);
  SUM = Crc32(TABLE, (u8 *)&SAVE->SYS, PORT_RD32(s32, SAVE->SIZE) - PORT_OFFSET(SaveSlot801E4640, SYS));
  ArenaFree((u8 *)TABLE);
  return SUM;
}

// an erased save has only its header written, so its sum is not right any more
static inline u8 is_intact(SaveSlot801E4640 *SAVE) {
  if (PORT_RD32(u32, SAVE->SUM) == SAVE_SUM_SKIP) return 1;
  if (SAVE->STATE == SAVE_ERASED) return 1;
  if (PORT_RD32(u32, SAVE->SUM) != sum_of(SAVE)) return 0;
  return 1;
}

static inline SaveSlot801E4640 *find_file(CardMgr *CARD, s32 FILE_ID) {
  SaveSlot801E4640 *SAVE;
  s32 i;

  for (i = 0; i < SAVE_BLOCKS; i++) {
    SAVE = save_block(CARD, i);
    if (is_save(SAVE) && FILE_ID == SAVE->FILE_ID) return SAVE;
  }
  return NULL;
}

// the block for the next save: of those without one, the one that was written longest ago
static inline SaveSlot801E4640 *find_free_block(CardMgr *CARD) {
  SaveSlot801E4640 *FREE = NULL;
  SaveSlot801E4640 *SAVE;
  u32 OLDEST = -1;
  s32 i;

  for (i = 0; i < SAVE_BLOCKS; i++) {
    SAVE = save_block(CARD, i);
    if (!is_save(SAVE) && OLDEST > serial_of(SAVE)) {
      FREE = SAVE;
      OLDEST = serial_of(SAVE);
    }
  }
  return FREE;
}

// the suspend, if the file it was made from is still there
static inline SaveSlot801E4640 *find_suspend(CardMgr *CARD) {
  SaveSlot801E4640 *SAVE;
  s32 i;

  for (i = 0; i < SUSPEND_BLOCKS; i++) {
    SAVE = suspend_block(CARD, i);
    if (is_save(SAVE) && find_file(CARD, SAVE->SUSPENDED_FILE) != NULL) return SAVE;
  }
  return NULL;
}

typedef struct BlockCursor {
  SaveSlot801E4640 *SAVE;
  s32 OFFSET;
} BlockCursor;

// the block for the next suspend: one without a good save, or the older one
static inline SaveSlot801E4640 *find_suspend_block(CardMgr *CARD) {
  SaveSlot801E4640 *OTHER;
  BlockCursor AT;
  s32 i;
  u32 SERIAL;
  u32 OTHER_SERIAL;

  for (i = 0, AT.OFFSET = PORT_OFFSET(CardFile801E6198, BLOCKS); i < SUSPEND_BLOCKS; i++, AT.OFFSET += sizeof(SaveBlock801E4640)) {
    AT.SAVE = (SaveSlot801E4640 *)(CARD->BASE + AT.OFFSET);
    if (!is_save(AT.SAVE) || !is_intact(AT.SAVE)) return AT.SAVE;
  }
  AT.SAVE = suspend_block(CARD, 0);
  OTHER = suspend_block(CARD, 1);
  SERIAL = capped(PORT_RD32(u32, AT.SAVE->SERIAL));
  OTHER_SERIAL = capped(PORT_RD32(u32, OTHER->SERIAL));
  if (SERIAL < OTHER_SERIAL) return AT.SAVE;
  return OTHER;
}

#define BLOCK_OFFSET(SAVE) ((u8 *)(SAVE) - MEMORY_CARD.BASE)

#pragma force_active on

// E_SweepSeq repairs a card: it reads the file, makes a system record when no block has one, and erases the damaged saves one after
// the other, with the file read again each time

void CardSweepRead(Proc802B0BB8 *PROC) {
  if (MEMORY_CARD.BASE != NULL) {
    DebugPrint("MemoryCard::Close()\012");
    ArenaFree(MEMORY_CARD.BASE);
    MEMORY_CARD.BASE = NULL;
  }
  DebugPrint("MemoryCard::RawOpen()\012");
  MEMORY_CARD.BASE = (u8 *)ArenaAllocFrom(0, -CARD_FILE_SIZE, (void *)"", 0);
  MCRead(MEMORY_CARD.BASE, (sptr)PROC);
}

// erases the first damaged save and stays on this step, goes on when there is none
s32 CardSweepErase(sptr PROC) {
  s32 i;
  SaveSlot801E4640 *SAVE;
  SaveSlot801E4640 *SUSPEND;
  s32 OFFSET;
  s32 SUSPEND_OFFSET;
  s32 j;

  if (MCHasFailed((void *)PROC)) return 0;
  for (i = 0, OFFSET = PORT_OFFSET(CardFile801E6198, CHAPTERS); i < SAVE_BLOCKS; i++, OFFSET += sizeof(SaveSlot801E4640)) {
    SAVE = (SaveSlot801E4640 *)(MEMORY_CARD.BASE + OFFSET);
    if (is_save(SAVE) && !is_intact(SAVE)) {
      memset(SAVE, 0, CARD_SECTOR);
      MCWrite(SAVE, CARD_SECTOR, BLOCK_OFFSET(SAVE), -1, PROC);
      return 1;
    }
  }
  for (j = 0, SUSPEND_OFFSET = PORT_OFFSET(CardFile801E6198, BLOCKS); j < SUSPEND_BLOCKS; j++, SUSPEND_OFFSET += sizeof(SaveBlock801E4640)) {
    SUSPEND = (SaveSlot801E4640 *)(MEMORY_CARD.BASE + SUSPEND_OFFSET);
    if (is_save(SUSPEND) && !is_intact(SUSPEND)) {
      memset(SUSPEND, 0, CARD_SECTOR);
      MCWrite(SUSPEND, CARD_SECTOR, BLOCK_OFFSET(SUSPEND), -1, PROC);
      return 1;
    }
  }
  return 0;
}

static inline SaveSlot801E4640 *find_first_save(CardMgr *CARD) {
  SaveSlot801E4640 *SAVE;
  s32 i;

  for (i = 0; i < SAVE_BLOCKS; i++) {
    SAVE = save_block(CARD, i);
    if (is_save(SAVE)) return SAVE;
  }
  return NULL;
}

// writes the system record alone, after a link with a game boy advance. it needs a save around it, so the first one on the card is
// written once more
void CardWriteSystem(CardMgr *CARD, void *PARENT) {
  SaveSlot801E4640 *BLOCK;
  SaveSlot801E4640 *SAVE;
  sptr OFFSET;

  BLOCK = find_free_block(CARD);
  SAVE = find_first_save(CARD);
  if (SAVE == NULL) {
    SAVE = save_block(CARD, 0);
    if (SAVE == BLOCK) SAVE = save_block(CARD, 1);
  }
  MemCopyWords((u32 *)BLOCK, (u32 *)SAVE, PORT_RD32(s32, SAVE->SIZE));
  SaveWriteHeader(BLOCK);
  OFFSET = BLOCK_OFFSET(BLOCK);
  MCWrite(BLOCK, PORT_RD32(s32, BLOCK->SIZE), OFFSET, OFFSET, (sptr)PARENT);
}

// erases the suspend
void CardEraseSuspend(void *CARD, void *PARENT) {
  ProcStartBlocking(CARD_ERASE_SUSPEND_SCRIPT, (Proc802B0BB8 *)PARENT);
}

void CardEraseSuspendStep(sptr PROC) {
  if (MCHasFailed((void *)PROC) == 0) {
    CardWriteErasedSuspend(&MEMORY_CARD, PROC);
  }
}

// a newer copy of the suspend that says it is erased, in the other block
void CardWriteErasedSuspend(CardMgr *CARD, sptr PARENT) {
  SaveSlot801E4640 *SAVE;
  SaveSlot801E4640 *BLOCK;

  SAVE = find_suspend(CARD);
  BLOCK = find_suspend_block(CARD);
  MemCopyWords((u32 *)BLOCK, (u32 *)SAVE, PORT_RD32(s32, SAVE->SIZE));
  SaveWriteHeader(BLOCK);
  BLOCK->STATE = SAVE_ERASED;
  MCWrite(BLOCK, CARD_SECTOR, BLOCK_OFFSET(BLOCK), -1, PARENT);
}

static inline void init_save(SaveSlot801E4640 *SAVE, u8 STATE, s32 SIZE, u8 FILE_ID) {
  MemFillWords(SAVE, 0, SIZE);
  PORT_WR32(s32, SAVE->SIZE, SIZE);
  PORT_WR32(u32, SAVE->MAGIC, SAVE_MAGIC);
  PORT_WR32(u32, SAVE->SAVE_VERSION, SAVE_FORMAT);
  PORT_WR32(u32, SAVE->SERIAL, 0);
  SAVE_TIME_WR(SAVE->TIME, 0);
  SAVE->STATE = STATE;
  SAVE->GAME_ID = 0;
  SAVE->FILE_ID = FILE_ID;
  SAVE->SUSPENDED_FILE = 0;
  SAVE->CHAPTER = 0;
  SAVE->KIND = 0;
  SAVE->DIFFICULTY = 0;
}

// the parts of the game, each behind a tag of four letters. the first tag, "BMST", is written with the opening of the stream
static inline void write_map(V8028EBB8 *STREAM) {
  BMSave(&lbl_8033A708, STREAM);
  StreamPutTag(STREAM, "MDST");
  MapSaveLook(STREAM);
}

static inline void write_items(V8028EBB8 *STREAM) {
  StreamPutTag(STREAM, "SOKO");
  ConvoySave(CONVOY_ITEMS, STREAM);
  StreamPutTag(STREAM, "FWEP");
  ForgeRecordsSave(FORGE_RECORDS_TABLE, STREAM);
  StreamPutTag(STREAM, "T  T");
  MapObjectsSave(&MAP_OBJECTS, STREAM);
}

static inline void write_game(V8028EBB8 *STREAM) {
  write_map(STREAM);
  StreamPutTag(STREAM, "UNIP");
  if (lbl_8033A708.DEPLOYED) {
    UnitsSaveArmy((sptr)STREAM);
  } else {
    UnitsSave((sptr)STREAM);
  }
  write_items(STREAM);
}

// writes the suspend
void CardWriteSuspend(CardMgr *CARD, sptr PARENT) {
  SaveSlot801E4640 *SAVE;

  SAVE = find_suspend_block(CARD);
  init_save(SAVE, SAVE_SUSPEND, sizeof(SaveBlock801E4640), 0);
  SAVE->SUSPENDED_FILE = SYSTEM_RECORD.LAST_FILE;
  SAVE_TIME_WR(SAVE->TIME, lbl_8033A708.TIME);
  SAVE->GAME_ID = lbl_8033A708.GAME_ID;
  SAVE->CHAPTER = lbl_8033A708.CHAPTER;
  SAVE->KIND = SAVE_SUSPENDED;
  SAVE->DIFFICULTY = lbl_8033A708.DIFFICULTY;
  {
    u8 *DATA = SAVE->DATA;
    V8028EBB8 STREAM(DATA, 0x100000, "BMST");
    write_game(&STREAM);
  }
  SaveWriteHeader(SAVE);
  CARD->SAVE = SAVE;
  MCWrite(SAVE, PORT_RD32(s32, SAVE->SIZE), BLOCK_OFFSET(SAVE), BLOCK_OFFSET(SAVE), PARENT);
}

// the game goes on from the suspend
void CardSelectSuspend(CardMgr *CARD) {
  CARD->SAVE = find_suspend(CARD);
  SYSTEM_RECORD.LAST_FILE = CARD->SAVE->SUSPENDED_FILE;
}

SaveSlot801E4640 *CardFindSuspend(CardMgr *CARD) {
  SaveSlot801E4640 *SAVE;
  s32 i;

  for (i = 0; i < SUSPEND_BLOCKS; i++) {
    SAVE = suspend_block(CARD, i);
    if (is_save(SAVE) && find_file(CARD, SAVE->SUSPENDED_FILE) != NULL) return SAVE;
  }
  return NULL;
}

// copies a file of the menu
void CardCopyFile(void *CARD, s32 FROM, s32 TO, sptr PARENT) {
  CardCopyProc *PROC;

  PROC = PROC_VIEW_OF(CardCopyProc, ProcStartBlocking(CARD_COPY_SCRIPT, (Proc802B0BB8 *)PARENT));
  PROC->W.FROM = FROM;
  PROC->W.TO = TO;
}

// the copy is on the card. its header in the buffer becomes that of an empty card, the file is read again after it
void CardCopyDone(CardCopyProc *PROC) {
  SaveSlot801E4640 *BLOCK = PROC->W.COPY;

  make_empty_block(BLOCK);
}

void CardCopyStep(CardCopyProc *PROC) {
  if (MCHasFailed(PROC) == 0) {
    CardWriteCopy(&MEMORY_CARD, PROC, PROC->W.FROM, PROC->W.TO);
  }
}

void CardWriteCopy(CardMgr *CARD, CardCopyProc *PROC, s32 FROM, s32 TO) {
  SaveSlot801E4640 *SAVE = find_file(CARD, FROM);
  SaveSlot801E4640 *COPY = find_free_block(CARD);

  MemCopyWords((u32 *)COPY, (u32 *)SAVE, PORT_RD32(s32, SAVE->SIZE));
  COPY->FILE_ID = TO;
  SaveWriteHeader(COPY);
  MCWrite(COPY, PORT_RD32(s32, COPY->SIZE), BLOCK_OFFSET(COPY), BLOCK_OFFSET(COPY), (sptr)PROC);
  PROC->W.COPY = COPY;
}

// erases a file of the menu. the search is a leftover
void CardEraseFile(CardMgr *CARD, s32 FILE_ID, sptr PARENT) {
  find_file(CARD, FILE_ID);
  PROC_VIEW_OF(CardEraseProc, ProcStartBlocking(CARD_ERASE_SCRIPT, (Proc802B0BB8 *)PARENT))->W.FILE_ID = FILE_ID;
}

void CardEraseStep(CardEraseProc *PROC) {
  if (MCHasFailed(PROC) == 0) {
    CardWriteErasedFile(&MEMORY_CARD, PROC, PROC->W.FILE_ID);
  }
}

// a newer copy of the file that says it is erased
void CardWriteErasedFile(void *CARD, void *PARENT, s32 FILE_ID) {
  SaveSlot801E4640 *SAVE;
  SaveSlot801E4640 *BLOCK;

  SAVE = find_file(&MEMORY_CARD, FILE_ID);
  BLOCK = find_free_block(&MEMORY_CARD);
  MemCopyWords((u32 *)BLOCK, (u32 *)SAVE, PORT_RD32(s32, SAVE->SIZE));
  BLOCK->FILE_ID = FILE_ID;
  SaveWriteHeader(BLOCK);
  BLOCK->STATE = SAVE_ERASED;
  MCWrite(BLOCK, CARD_SECTOR, BLOCK_OFFSET(BLOCK), -1, (sptr)PARENT);
}

static inline void make_invalid(Sys8033BFB8 *RECORD) {
  RECORD->magic = -1;
  RECORD->version = -1;
}

// begins a game without a card
void NewGameWithoutCard(void *CARD, s32 DIFFICULTY, s32 FIXED_GROWTH) {
  BMNewGame(&lbl_8033A708, 0, DIFFICULTY, FIXED_GROWTH & 0xFF, 1);
  make_invalid(&SYSTEM_RECORD);
}

// begins a game and makes its first save
void CardNewGame(void *CARD, s32 FILE_ID, s32 DIFFICULTY, s32 FIXED_GROWTH, sptr PARENT) {
  CardNewGameProc *PROC;

  PROC = PROC_VIEW_OF(CardNewGameProc, ProcStartBlocking(CARD_NEW_GAME_SCRIPT, (Proc802B0BB8 *)PARENT));
  PROC->W.FILE_ID = FILE_ID;
  PROC->W.DIFFICULTY = DIFFICULTY;
  PROC->W.FIXED_GROWTH = FIXED_GROWTH;
}

void CardNewGameStep(CardNewGameProc *PROC) {
  if (MCHasFailed(PROC) == 0) {
    CardWriteNewGame(&MEMORY_CARD, PROC, PROC->W.FILE_ID, PROC->W.DIFFICULTY, PROC->W.FIXED_GROWTH);
  }
}

#define GAME_IDS 40

// an id neither a finished game nor a save has
static inline void count_finished_games(s8 *COUNTS) {
  s32 i;

  for (i = 0; i < FINISHED_GAMES; i++) {
    if (SYSTEM_RECORD.FINISHED[i] == 0) break;
    COUNTS[SYSTEM_RECORD.FINISHED[i]]++;
  }
}

static inline void count_saved_games(s8 *COUNTS) {
  s32 i;
  SaveSlot801E4640 *SAVE;

  for (i = 0; i < SAVE_FILES; i++) {
    SAVE = find_file(&MEMORY_CARD, i);
    if (SAVE != NULL && SAVE->GAME_ID < GAME_IDS) {
      COUNTS[SAVE->GAME_ID]++;
    }
  }
}

static inline u8 first_free_id(s8 *COUNTS) {
  s32 i;

  for (i = 1; i < GAME_IDS; i++) {
    if (COUNTS[i] == 0) return i;
  }
  return 0;
}

static inline u8 playthrough(Sys8033BFB8 *RECORD) {
  s32 COUNT;
  s32 i;

  COUNT = 0;
  for (i = 0; i < FINISHED_GAMES; i++) {
    if (RECORD->FINISHED[i] == 0) break;
    COUNT++;
  }
  return COUNT + 1;
}

#pragma push
#pragma always_inline on
static inline SaveSlot801E4640 *new_game(CardMgr *CARD, u8 FILE_ID, u8 DIFFICULTY, s32 FIXED_GROWTH) {
  s8 COUNTS[GAME_IDS];
  SaveSlot801E4640 *SAVE;
  int i;

  SYSTEM_RECORD.LAST_FILE = FILE_ID;
  SAVE = find_free_block(CARD);
  init_save(SAVE, SAVE_FILE, sizeof(SaveSlot801E4640), FILE_ID);
  SAVE_TIME_WR(SAVE->TIME, 0);
  for (i = 0; i < GAME_IDS; i++) {
    COUNTS[i] = 0;
  }
  count_finished_games(COUNTS);
  count_saved_games(COUNTS);
  SAVE->GAME_ID = first_free_id(COUNTS);
  SAVE->CHAPTER = 1;
  SAVE->KIND = SAVE_NEW_GAME;
  SAVE->DIFFICULTY = DIFFICULTY;
  BMNewGame(&lbl_8033A708, SAVE->GAME_ID, SAVE->DIFFICULTY, FIXED_GROWTH & 0xFF, playthrough(&SYSTEM_RECORD));
  return SAVE;
}

void CardWriteNewGame(CardMgr *CARD, void *PARENT, s32 FILE_ID, s32 DIFFICULTY, s32 FIXED_GROWTH) {
  SaveSlot801E4640 *SAVE = new_game(CARD, FILE_ID, DIFFICULTY, FIXED_GROWTH);

  {
    u8 *DATA = SAVE->DATA;
    V8028EBB8 STREAM(DATA, 0x100000, "BMST");
    write_game(&STREAM);
  }
  SaveWriteHeader(SAVE);
  CARD->SAVE = SAVE;
  MCWrite(SAVE, PORT_RD32(s32, SAVE->SIZE), BLOCK_OFFSET(SAVE), BLOCK_OFFSET(SAVE), (sptr)PARENT);
}
#pragma pop

// makes the save of the game that runs, in the buffer
void CardMakeSave(CardMgr *CARD, CardSaveProc *PROC) {
  SaveSlot801E4640 *SAVE;
  u8 FILE_ID;

  FILE_ID = SYSTEM_RECORD.LAST_FILE;
  SAVE = find_free_block(CARD);
  init_save(SAVE, SAVE_FILE, sizeof(SaveSlot801E4640), FILE_ID);
  SAVE_TIME_WR(SAVE->TIME, lbl_8033A708.TIME);
  SAVE->GAME_ID = lbl_8033A708.GAME_ID;
  SAVE->CHAPTER = lbl_8033A708.CHAPTER;
  SAVE->KIND = lbl_8033A708.SAVE_PLACE;
  SAVE->DIFFICULTY = lbl_8033A708.DIFFICULTY;
  {
    u8 *DATA = SAVE->DATA;
    V8028EBB8 STREAM(DATA, 0x100000, "BMST");
    write_game(&STREAM);
  }
  SaveWriteHeader(SAVE);
  CARD->SAVE = SAVE;
  PROC->W.SAVE = SAVE;
}

// saves the game to a file of the menu
void CardSaveGame(void *CARD, s32 FILE_ID, sptr PARENT) {
  SYSTEM_RECORD.LAST_FILE = FILE_ID;
  ProcStartBlocking(CARD_SAVE_SCRIPT, (Proc802B0BB8 *)PARENT);
}

// the last step: the file menu shows the chapter that has just been finished
void CardSaveDone(CardSaveProc *PROC) {
  SaveSlot801E4640 *SAVE;

  if ((u8)lbl_8033A708.SAVE_PLACE == SAVE_NEXT_CHAPTER && (u8)lbl_8033A708.CHAPTER != 32) {
    SAVE = PROC->W.SAVE;
    SAVE->CHAPTER = (u8)lbl_8033A708.LAST_CHAPTER;
    SAVE->KIND = SAVE_CHAPTER_CLEARED;
  }
}

void CardSaveMakeStep(CardSaveProc *PROC) {
  if (MCHasFailed(PROC) == 0) {
    CardMakeSave(&MEMORY_CARD, PROC);
  }
}

// the scripts read the file again before and after they write. it has to be the same card
void CardReopen(sptr PROC) {
  CardOpenProc *OPEN;

  if (MEMORY_CARD.BASE != NULL) {
    DebugPrint("MemoryCard::Close()\012");
    ArenaFree(MEMORY_CARD.BASE);
    MEMORY_CARD.BASE = NULL;
  }
  DebugPrint("MemoryCard::Open()\012");
  MEMORY_CARD.BASE = (u8 *)ArenaAllocFrom(0, -CARD_FILE_SIZE, (void *)"", 0);
  if (lbl_803753B0 & EVENT_SUSPENDED) {
    CardMakeSampleFiles(&MEMORY_CARD);
  } else {
    OPEN = PROC_VIEW_OF(CardOpenProc, ProcStartBlocking(CARD_OPEN_SCRIPT, (Proc802B0BB8 *)PROC));
    OPEN->W.BUFFER = MEMORY_CARD.BASE;
    OPEN->W.SAME_CARD = 1;
  }
}

// ends the script when the card operation has failed
void CardScriptCheck(void *PROC) {
  u8 FAILED = MCHasFailed(PROC);
  if (FAILED) {
    return;
  }
}

void CardSaveWriteStep(CardSaveProc *PROC) {
  SaveSlot801E4640 *SAVE = PROC->W.SAVE;
  sptr OFFSET = BLOCK_OFFSET(SAVE);
  MCWrite(SAVE, PORT_RD32(s32, SAVE->SIZE), OFFSET, OFFSET, (sptr)PROC);
}

// the game goes on from a file of the menu
void CardSelectFile(CardMgr *CARD, s32 FILE_ID) {
  CARD->SAVE = find_file(CARD, FILE_ID);
  SYSTEM_RECORD.LAST_FILE = FILE_ID;
}

SaveSlot801E4640 *CardFindFile(CardMgr *CARD, s32 FILE_ID) {
  SaveSlot801E4640 *SAVE;
  s32 i;

  for (i = 0; i < SAVE_BLOCKS; i++) {
    SAVE = save_block(CARD, i);
    if (is_save(SAVE) && FILE_ID == SAVE->FILE_ID) return SAVE;
  }
  return NULL;
}

SaveSlot801E4640 *CardFindFreeBlock(CardMgr *CARD) {
  u32 OLDEST = -1;
  SaveSlot801E4640 *FREE = NULL;
  SaveSlot801E4640 *SAVE;
  s32 i;

  for (i = 0; i < SAVE_BLOCKS; i++) {
    SAVE = save_block(CARD, i);
    if (!is_save(SAVE) && OLDEST > serial_of(SAVE)) {
      FREE = SAVE;
      OLDEST = serial_of(SAVE);
    }
  }
  return FREE;
}

SaveSlot801E4640 *CardGetSuspendBlock(CardMgr *CARD, s32 INDEX) {
  return suspend_block(CARD, INDEX);
}

SaveSlot801E4640 *CardGetSaveBlock(CardMgr *CARD, s32 INDEX) {
  return save_block(CARD, INDEX);
}

void CardClose(CardMgr *CARD) {
  if (CARD->BASE != NULL) {
    PORT_KEEP_SAVE_SLOT(CARD);
    DebugPrint("MemoryCard::Close()\012");
    ArenaFree(CARD->BASE);
    CARD->BASE = NULL;
  }
}

// takes the file of the game off the card
void CardDelete(void *CARD) {
  DebugPrint("MemoryCard::Delete()\012");
  MCDeleteNow();
}

static inline void strike_out(SaveSlot801E4640 *SAVE) { PORT_WR32(u32, SAVE->MAGIC, 0); }

static inline void capped_to(u32 SERIAL, u32 *OUT) {
  *OUT = SERIAL > SAVE_SERIAL_LIMIT ? 0 : SERIAL;
}

static inline void load_finished_games(Sys8033BFB8Wire *RECORD) {
  int i;
  for (i = 0; i < FINISHED_GAMES; i++) {
    SYSTEM_RECORD.FINISHED[i] = RECORD->FINISHED[i];
  }
}

// looks through the file after it was read. a damaged save is struck out, and so is every save of a file but the newest one. then
// the system record: with SAME_CARD the newest one has to have the id of the one in use, otherwise it becomes the one in use
void CardCheckFile(CardMgr *CARD, u8 SAME_CARD) {
  SaveSlot801E4640 *SAVE;
  Sys8033BFB8Wire *RECORD;
  s32 SUSPEND_OFFSET;
  SaveSlot801E4640 *NEWEST;
  s32 OFFSET;
  SaveSlot801E4640 *NEWER;
  SaveSlot801E4640 *SUSPEND;
  u32 WRITTEN_SERIAL;
  u32 *FILE_SERIAL;
  u32 FILE_ID;
  u8 *IN_USE;
  s32 k;
  u32 WRITTEN;
  s32 n;
  u32 HIGHEST;
  s32 BLOCK;
  SaveSlot801E4640 *OLDER;
  s32 j;
  u32 SERIAL;
  s32 i;
  // for each file its highest serial and the block with that, and how often it is there, which nobody reads
  u32 SERIALS[SAVE_FILES];
  u8 COUNTS[SAVE_FILES];
  s8 NEWEST_BLOCKS[SAVE_FILES];
  u8 USES[SAVE_BLOCKS];
  SaveSlot801E4640 *SUSPENDS[SUSPEND_BLOCKS];

  // the file was never finished
  if (!MCFileIsComplete((const char *)CARD->BASE)) {
    MCSetResult(CARD_STATUS_NO_FILE);
    return;
  }
  for (i = 0; i < SAVE_FILES; i++) {
    COUNTS[i] = 0;
    NEWEST_BLOCKS[i] = -1;
    SERIALS[i] = 0;
  }
  for (BLOCK = 0, OFFSET = PORT_OFFSET(CardFile801E6198, CHAPTERS); BLOCK < SAVE_BLOCKS; BLOCK++, OFFSET += sizeof(SaveSlot801E4640)) {
    SAVE = (SaveSlot801E4640 *)(CARD->BASE + OFFSET);
    if (is_save(SAVE) && !is_intact(SAVE)) {
      strike_out(SAVE);
      MCSetResult(CARD_STATUS_SAVE_LOST);
      continue;
    }
    FILE_ID = SAVE->FILE_ID;
    COUNTS[FILE_ID]++;
    WRITTEN_SERIAL = PORT_RD32(u32, SAVE->SERIAL);
    capped_to(WRITTEN_SERIAL, &SERIAL);
    FILE_SERIAL = &SERIALS[FILE_ID];
    if (*FILE_SERIAL < SERIAL) {
      NEWEST_BLOCKS[FILE_ID] = BLOCK;
      *FILE_SERIAL = serial_of(SAVE);
    }
  }
  // the blocks nobody goes on from
  IN_USE = USES;
  for (i = 0; i < SAVE_BLOCKS; i++) {
    IN_USE[i] = 0;
  }
  for (i = 0; i < SAVE_FILES; i++) {
    if (NEWEST_BLOCKS[i] >= 0) {
      IN_USE[NEWEST_BLOCKS[i]]++;
    }
  }
  for (k = 0, OFFSET = PORT_OFFSET(CardFile801E6198, CHAPTERS); k < SAVE_BLOCKS; OFFSET += sizeof(SaveSlot801E4640), IN_USE++, k++) {
    SAVE = (SaveSlot801E4640 *)(CARD->BASE + OFFSET);
    if (*IN_USE == 0) {
      strike_out(SAVE);
    } else if (SAVE->STATE == SAVE_ERASED) {
      strike_out(SAVE);
    }
  }
  // only one of the two suspends stays
  for (j = 0, SUSPEND_OFFSET = PORT_OFFSET(CardFile801E6198, BLOCKS); j < SUSPEND_BLOCKS; SUSPEND_OFFSET += sizeof(SaveBlock801E4640), j++) {
    SUSPENDS[j] = (SaveSlot801E4640 *)(CARD->BASE + SUSPEND_OFFSET);
    SUSPEND = SUSPENDS[j];
    if (is_save(SUSPEND) && !is_intact(SUSPEND)) {
      strike_out(SUSPENDS[j]);
      MCSetResult(CARD_STATUS_SAVE_LOST);
      goto system_record;
    }
  }
  {
    SaveSlot801E4640 *FIRST = SUSPENDS[0];
    SaveSlot801E4640 *SECOND = SUSPENDS[1];
    u32 FIRST_SERIAL = serial_of(FIRST);
    u32 SECOND_SERIAL = serial_of(SECOND);
    if (FIRST_SERIAL < SECOND_SERIAL) {
      OLDER = FIRST;
      NEWER = SECOND;
    } else {
      OLDER = SECOND;
      NEWER = FIRST;
    }
  }
  strike_out(OLDER);
  if (NEWER->STATE == SAVE_ERASED) {
    strike_out(NEWER);
  }
system_record:
  HIGHEST = 0;
  NEWEST = NULL;
  for (n = 0; n < SAVE_BLOCKS; n++) {
    SAVE = save_block(CARD, n);
    if (has_system(SAVE) && HIGHEST < capped(WRITTEN = PORT_RD32(u32, SAVE->SERIAL))) {
      NEWEST = SAVE;
      HIGHEST = capped(WRITTEN);
    }
  }
  for (i = 0; i < SUSPEND_BLOCKS; i++) {
    SAVE = suspend_block(CARD, i);
    if (has_system(SAVE) && HIGHEST < capped(WRITTEN = PORT_RD32(u32, SAVE->SERIAL))) {
      NEWEST = SAVE;
      HIGHEST = capped(WRITTEN);
    }
  }
  if (SAME_CARD) {
    if (NEWEST != NULL) {
      if (SYSTEM_RECORD.id == PORT_WIRE_RD64(u64, NEWEST->SYS.id)) {
        return;
      }
      if (SYSTEM_RECORD.id == SYSTEM_ID_ANY) {
        return;
      }
    }
    MCSetResult(CARD_STATUS_OTHER_CARD);
    return;
  }
  if (NEWEST != NULL) {
    RECORD = &NEWEST->SYS;
    SYSTEM_RECORD.magic = PORT_RD32(u32, RECORD->magic);
    SYSTEM_RECORD.version = PORT_RD32(u32, RECORD->version);
    SYSTEM_RECORD.id = PORT_WIRE_RD64(u64, RECORD->id);
    SYSTEM_RECORD.FLAGS = PORT_RD16(u16, RECORD->FLAGS);
    SYSTEM_RECORD.SCREEN_X = RECORD->SCREEN_X;
    SYSTEM_RECORD.SCREEN_Y = RECORD->SCREEN_Y;
    SYSTEM_RECORD.SCREEN_BRIGHTNESS = RECORD->SCREEN_BRIGHTNESS;
    SYSTEM_RECORD.F43 = RECORD->F43;
    SYSTEM_RECORD.lang = console_language();
    SYSTEM_RECORD.LAST_FILE = RECORD->LAST_FILE;
    load_finished_games(RECORD);
    SYSTEM_RECORD.PERSONS[3] = 0;
    SYSTEM_RECORD.PERSONS[2] = 0;
    SYSTEM_RECORD.PERSONS[1] = 0;
    SYSTEM_RECORD.PERSONS[0] = 0;
    SYSTEM_RECORD.PERSONS[0] = PORT_RD32(u32, RECORD->PERSONS[0]);
    SYSTEM_RECORD.PERSONS[1] = PORT_RD32(u32, RECORD->PERSONS[1]);
    SYSTEM_RECORD.PERSONS[2] = PORT_RD32(u32, RECORD->PERSONS[2]);
    SYSTEM_RECORD.PERSONS[3] = PORT_RD32(u32, RECORD->PERSONS[3]);
    return;
  }
  // no block has one, so it begins empty
  SYSTEM_RECORD.magic = SYSTEM_MAGIC;
  SYSTEM_RECORD.version = SYSTEM_FORMAT;
  SYSTEM_RECORD.id = new_card_id();
  SYSTEM_RECORD.FLAGS = 0;
  SYSTEM_RECORD.SCREEN_X = 0;
  SYSTEM_RECORD.SCREEN_Y = 0;
  SYSTEM_RECORD.SCREEN_BRIGHTNESS = SYSTEM_BRIGHTNESS;
  SYSTEM_RECORD.F43 = 0;
  SYSTEM_RECORD.lang = console_language();
  SYSTEM_RECORD.LAST_FILE = 0;
  memset(SYSTEM_RECORD.FINISHED, 0, sizeof(SYSTEM_RECORD.FINISHED));
  memset(SYSTEM_RECORD.f45, 0, sizeof(SYSTEM_RECORD.f45));
  SYSTEM_RECORD.PERSONS[3] = 0;
  SYSTEM_RECORD.PERSONS[2] = 0;
  SYSTEM_RECORD.PERSONS[1] = 0;
  SYSTEM_RECORD.PERSONS[0] = 0;
  MCSetResult(CARD_STATUS_SAVE_LOST);
}

// reads the file as it is, without a look at the saves
void CardRawOpen(CardMgr *CARD, sptr PARENT) {
  DebugPrint("MemoryCard::RawOpen()\012");
  CARD->BASE = (u8 *)ArenaAllocFrom(0, -CARD_FILE_SIZE, (void *)"", 0);
  MCRead(CARD->BASE, PARENT);
}

// three saves without a game in them. as long as an event has handed the game over, as a lesson does, they stand in for the card
void CardMakeSampleFiles(CardMgr *CARD) {
  SaveSlot801E4640 *SAVE;

  memset(CARD->BASE, 0, CARD_FILE_SIZE);
  SAVE = save_block(CARD, 0);
  PORT_WR32(u32, SAVE->MAGIC, SAVE_MAGIC);
  PORT_WR32(u32, SAVE->SAVE_VERSION, SAVE_FORMAT);
  PORT_WR32(u32, SAVE->SERIAL, 1);
  SAVE->STATE = SAVE_FILE;
  SAVE->FILE_ID = 0;
  SAVE->CHAPTER = 3;
  SAVE->KIND = SAVE_NEXT_CHAPTER;
  SAVE->DIFFICULTY = DIFFICULTY_NORMAL;
  SAVE_TIME_WR(SAVE->TIME, (u64)(GAME_OS_BUS_CLOCK / 4) * 3600);
  SAVE = save_block(CARD, 1);
  PORT_WR32(u32, SAVE->MAGIC, SAVE_MAGIC);
  PORT_WR32(u32, SAVE->SAVE_VERSION, SAVE_FORMAT);
  PORT_WR32(u32, SAVE->SERIAL, 2);
  SAVE->STATE = SAVE_FILE;
  SAVE->FILE_ID = 1;
  SAVE->CHAPTER = 4;
  SAVE->KIND = SAVE_NEXT_CHAPTER;
  SAVE->DIFFICULTY = DIFFICULTY_NORMAL;
  SAVE = save_block(CARD, 2);
  PORT_WR32(u32, SAVE->MAGIC, SAVE_MAGIC);
  PORT_WR32(u32, SAVE->SAVE_VERSION, SAVE_FORMAT);
  PORT_WR32(u32, SAVE->SERIAL, 3);
  SAVE->STATE = SAVE_FILE;
  SAVE->FILE_ID = 2;
  SAVE->CHAPTER = 5;
  SAVE->KIND = SAVE_NEXT_CHAPTER;
  SAVE->DIFFICULTY = DIFFICULTY_NORMAL;
  MCSetResult(0);
}

// reads the file and looks through it
void CardOpen(CardMgr *CARD, void *PARENT, s32 SAME_CARD) {
  CardOpenProc *PROC;

  DebugPrint("MemoryCard::Open()\012");
  CARD->BASE = (u8 *)ArenaAllocFrom(0, -CARD_FILE_SIZE, (void *)"", 0);
  if (lbl_803753B0 & EVENT_SUSPENDED) {
    CardMakeSampleFiles(CARD);
    return;
  }
  PROC = PROC_VIEW_OF(CardOpenProc, ProcStartBlocking(CARD_OPEN_SCRIPT, (Proc802B0BB8 *)PARENT));
  PROC->W.BUFFER = CARD->BASE;
  PROC->W.SAME_CARD = (u8)SAME_CARD;
}

void CardOpenCheck(CardOpenProc *PROC) {
  if (MCHasFailed(PROC) == 0) {
    CardCheckFile(&MEMORY_CARD, PROC->W.SAME_CARD != 0);
  }
}

void CardOpenRead(CardOpenProc *PROC) {
  MCRead(PROC->W.BUFFER, (sptr)PROC);
}

// makes the file of the game on a card
void CardCreate(CardMgr *CARD, sptr PARENT) {
  CardCreateProc *PROC;

  DebugPrint("MemoryCard::Create()\012");
  PROC = PROC_VIEW_OF(CardCreateProc, ProcStartBlocking(CARD_CREATE_SCRIPT, (Proc802B0BB8 *)PARENT));
#ifdef __MWERKS__
  PROC->W.BUFFER = (s32)CARD->BASE;
#else
  PROC->W.MANAGER = CARD;
#endif
}

void CardCreateWrite(CardCreateProc *PROC) {
#ifdef __MWERKS__
  MCCreate(PROC->W.BUFFER, PROC);
#else
  CardMgr *CARD = PROC->W.MANAGER;
  u8 *BUFFER = CARD->BASE;
  CARD->BASE = NULL;
  MCCreate(BUFFER, PROC);
#endif
}

// asks whether the card has a file of the game
void CardExist(void *CARD, void *PARENT) {
  DebugPrint("MemoryCard::Exist()\012");
  MCExist(PARENT);
}

// how often the player has begun the game, 1 the first time
u8 SystemGetPlaythrough(Sys8033BFB8 *RECORD) {
  s32 COUNT;
  s32 i;

  COUNT = 0;
  for (i = 0; i < FINISHED_GAMES; i++) {
    if (RECORD->FINISHED[i] == 0) break;
    COUNT++;
  }
  return COUNT + 1;
}

u8 SystemIsFinished(Sys8033BFB8 *RECORD) {
  return RECORD->FLAGS & SYSTEM_FINISHED;
}

// the last chapter is over. each game counts once
void SystemAddFinishedGame(Sys8033BFB8 *RECORD, u8 GAME_ID) {
  s32 i;

  switch (lbl_8033A708.DIFFICULTY) {
  case DIFFICULTY_MANIAC:
    break;
  case DIFFICULTY_HARD:
    RECORD->FLAGS |= SYSTEM_FINISHED_HARD;
  case DIFFICULTY_NORMAL:
    RECORD->FLAGS |= SYSTEM_FINISHED_NORMAL;
  case DIFFICULTY_EASY:
    RECORD->FLAGS |= SYSTEM_FINISHED;
    break;
  }
  for (i = 0; i < FINISHED_GAMES; i++) {
    if (RECORD->FINISHED[i] == GAME_ID) {
      return;
    }
    if (RECORD->FINISHED[i] == 0) {
      RECORD->FINISHED[i] = GAME_ID;
      return;
    }
  }
}

void SystemSetScreen(Sys8033BFB8 *RECORD, s8 SCREEN_X, s8 SCREEN_Y, s8 SCREEN_BRIGHTNESS) {
  RECORD->SCREEN_X = SCREEN_X;
  RECORD->SCREEN_Y = SCREEN_Y;
  RECORD->SCREEN_BRIGHTNESS = SCREEN_BRIGHTNESS;
}

// has the player met PERSON
u8 SystemHasPerson(Sys8033BFB8 *RECORD, Unit802BB9C4Person *PERSON) {
  u16 INDEX;

  INDEX = PERSON->INDEX;
  if (INDEX >= SYSTEM_PERSONS) {
    return 0;
  }
  return UnitTstSkill(RECORD->PERSONS, INDEX) != 0;
}

void SystemAddPersonByIndex(Sys8033BFB8 *RECORD, s32 INDEX) {
  if (INDEX < SYSTEM_PERSONS) {
    SkillSetAdd(RECORD->PERSONS, (u8)INDEX);
  }
}

void SystemAddPerson(Sys8033BFB8 *RECORD, Unit802BB9C4Person *PERSON) {
  u16 INDEX;

  INDEX = PERSON->INDEX;
  if (INDEX < SYSTEM_PERSONS) {
    SkillSetAdd(RECORD->PERSONS, (u8)INDEX);
  }
}

// is there one, that is, does the game run with a card
s32 SystemIsValid(Sys8033BFB8 *RECORD) {
  if (RECORD->magic != SYSTEM_MAGIC) {
    return 0;
  }
  if (RECORD->version != SYSTEM_FORMAT) {
    return 0;
  }
  return 1;
}

void SystemMakeInvalid(Sys8033BFB8 *RECORD) {
  make_invalid(RECORD);
}

s32 ConsoleGetLanguage(void) {
  return console_language();
}

static inline void close_read_stream(Stream8028E1BC *STREAM) {
#ifdef __MWERKS__
  STREAM->VT = STATIC_VTABLE(__vt__9V8028E1D0);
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

static inline void read_game(Stream8028E1BC *STREAM) {
  StreamCheckTag(STREAM, "BMST");
  BMLoad(&lbl_8033A708, STREAM);
  StreamCheckTag(STREAM, "MDST");
  MapLoadLook(STREAM);
  StreamCheckTag(STREAM, "UNIP");
  UnitsLoad(STREAM);
  StreamCheckTag(STREAM, "SOKO");
  ConvoyLoad(CONVOY_ITEMS, STREAM);
  StreamCheckTag(STREAM, "FWEP");
  ForgeRecordsLoad(FORGE_RECORDS_TABLE, STREAM);
  StreamCheckTag(STREAM, "T  T");
  MapObjectsLoad(&MAP_OBJECTS, STREAM);
}

// the game a script has put aside comes back (AllPop). it also has what the player was about to do
void GameStatePop(void *WORK, void *BUFFER) {
  Stream8028E1BC STREAM;

  __ct__9V8028E1D0FPCc(&STREAM, (const char *)BUFFER);
  read_game(&STREAM);
  StreamCheckTag(&STREAM, "MIND");
  BMActionLoad(&lbl_802F99A8, &STREAM);
  close_read_stream(&STREAM);
}

// takes over the game in SAVE
void SaveLoadGame(SaveSlot801E4640 *SAVE) {
  Stream8028E1BC STREAM;

  __ct__9V8028E1D0FPCc(&STREAM, (const char *)SAVE->DATA);
  lbl_8033A708.GAME_ID = SAVE->GAME_ID;
  read_game(&STREAM);
  close_read_stream(&STREAM);
}

// a script puts the game aside (AllPush)
#pragma push
#pragma opt_common_subs off
void GameStatePush(void *WORK, u8 *BUFFER) {
  V8028EBB8 STREAM(BUFFER, SAVE_STREAM_CAPACITY, "BMST");

  write_map(&STREAM);
  StreamPutTag(&STREAM, "UNIP");
  UnitsSave((sptr)&STREAM);
  write_items(&STREAM);
  StreamPutTag(&STREAM, "MIND");
  BMActionSave(&lbl_802F99A8, (sptr)&STREAM);
}
#pragma pop

// how long the game of a save has been played
void SaveGetPlayTime(SaveSlot801E4640 *SAVE, s32 *HOURS, s32 *MINUTES, s32 *SECONDS) {
  u32 TIME;

  TIME = SAVE_TIME_RD(SAVE->TIME) / (GAME_OS_BUS_CLOCK / 4);
  *SECONDS = TIME % 60;
  *MINUTES = (TIME / 60) % 60;
  *HOURS = TIME / 3600;
}

#define PLAYTHROUGH_NONE 0
#define DATE_SIZE 0x20

static inline void write_date(char *DATE, int PLAYTHROUGH) {
  OSCalendarTime TIME;
  char SUFFIX[0x20];

  OSTicksToCalendarTime(OSGetTime(), &TIME);
  TIME.mon += 1;
  SUFFIX[0] = 0;
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_JAPANESE:
    if (PLAYTHROUGH) {
      sprintf(SUFFIX, "[%2d\216\374\226\332]", PLAYTHROUGH);
    } else {
      sprintf(SUFFIX, "[\220V\213K]");
    }
    break;
  case LANGUAGE_ENGLISH:
    break;
  default:
    if (PLAYTHROUGH) {
      sprintf(SUFFIX, "[%2d]", PLAYTHROUGH);
    } else {
      sprintf(SUFFIX, "[--]");
    }
    break;
  }
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_JAPANESE:
    snprintf(DATE, DATE_SIZE, "%4d/%02d/%02d %2d:%02d %s", TIME.year, TIME.mon, TIME.mday, TIME.hour, TIME.min, SUFFIX);
    break;
  case LANGUAGE_ENGLISH:
    snprintf(DATE, DATE_SIZE, "%d/%02d/%02d %2d:%02d %s", TIME.mon, TIME.mday, TIME.year % 100, TIME.hour, TIME.min, SUFFIX);
    break;
  default:
    snprintf(DATE, DATE_SIZE, "%d.%d.%d %2d:%02d %s", TIME.mday, TIME.mon, TIME.year, TIME.hour, TIME.min, SUFFIX);
    break;
  }
}

// the two lines of the console's card menu: the name of the game, then the date and which playthrough it is
static inline void write_comments(char *TEXT, char *TITLE, int PLAYTHROUGH) {
  char DATE[0x28];

  write_date(DATE, PLAYTHROUGH);
  memcpy(TEXT, TITLE, strlen(TITLE));
  memcpy(TEXT + PORT_OFFSET(CardComments, DATE), DATE, strlen(DATE));
}

// the comments of a new file
void CardWriteComments(char *TEXT) {
  char *TITLE;
  u32 i;

  for (i = 0; i < sizeof(CardComments); i++) {
    TEXT[i] = ' ';
  }
  TITLE = MessageGet("FM_TITLE");
  write_comments(TEXT, TITLE, PLAYTHROUGH_NONE);
}

static inline u32 serial_of_block(CardMgr *CARD, s32 i) {
  return capped(PORT_RD32(u32, save_block(CARD, i)->SERIAL));
}

static inline u32 serial_of_sector(CardMgr *CARD, s32 i) {
  return capped(PORT_RD32(u32, ((SaveSlot801E4640 *)(CARD->BASE + (u32)(i * CARD_SECTOR)))->SERIAL));
}

static inline u32 highest_serial(CardMgr *CARD) {
  u32 HIGHEST = 0;
  s32 i;
  s32 SECTOR;

  for (i = 0; i < SAVE_BLOCKS; i++) {
    if (HIGHEST < serial_of_block(CARD, i)) HIGHEST = serial_of_block(CARD, i);
  }
  SECTOR = 13;
  for (i = 0; i < SUSPEND_BLOCKS; i++, SECTOR += 3) {
    if (HIGHEST < serial_of_sector(CARD, SECTOR)) HIGHEST = serial_of_sector(CARD, SECTOR);
  }
  return HIGHEST;
}

#pragma push
#pragma always_inline on
static inline Sys8033BFB8Wire *write_header(SaveSlot801E4640 *SAVE) {
  Sys8033BFB8Wire *RECORD = &SAVE->SYS;

  RECORD->lang = 0xF;
  PORT_WR32(u32, RECORD->magic, SYSTEM_RECORD.magic);
  PORT_WR32(u32, RECORD->version, SYSTEM_RECORD.version);
  PORT_WIRE_WR64(u64, RECORD->id, SYSTEM_RECORD.id);
  PORT_WR16(u16, RECORD->FLAGS, SYSTEM_RECORD.FLAGS);
  RECORD->SCREEN_X = SYSTEM_RECORD.SCREEN_X;
  RECORD->SCREEN_Y = SYSTEM_RECORD.SCREEN_Y;
  RECORD->SCREEN_BRIGHTNESS = SYSTEM_RECORD.SCREEN_BRIGHTNESS;
  RECORD->F43 = SYSTEM_RECORD.F43;
  RECORD->lang = console_language();
  RECORD->LAST_FILE = SYSTEM_RECORD.LAST_FILE;
  {
    u32 i;
    for (i = 0; i < FINISHED_GAMES; i += 6) {
      u8 *TO = RECORD->FINISHED + i;
      s32 k;
      for (k = 0; k < 6; k++) {
        TO[k] = SYSTEM_RECORD.FINISHED[i + k];
      }
    }
  }
  PORT_WR32(u32, RECORD->PERSONS[3], 0);
  PORT_WR32(u32, RECORD->PERSONS[2], 0);
  PORT_WR32(u32, RECORD->PERSONS[1], 0);
  PORT_WR32(u32, RECORD->PERSONS[0], 0);
  PORT_WR32(u32, RECORD->PERSONS[0], PORT_RD32(u32, RECORD->PERSONS[0]) | SYSTEM_RECORD.PERSONS[0]);
  PORT_WR32(u32, RECORD->PERSONS[1], PORT_RD32(u32, RECORD->PERSONS[1]) | SYSTEM_RECORD.PERSONS[1]);
  PORT_WR32(u32, RECORD->PERSONS[2], PORT_RD32(u32, RECORD->PERSONS[2]) | SYSTEM_RECORD.PERSONS[2]);
  PORT_WR32(u32, RECORD->PERSONS[3], PORT_RD32(u32, RECORD->PERSONS[3]) | SYSTEM_RECORD.PERSONS[3]);
  PORT_WR32(u32, SAVE->SERIAL, highest_serial(&MEMORY_CARD) + 1);
  {
    char *TITLE;
    u32 i;
    s32 PLAYTHROUGH;
    u32 FINISHED;

    for (i = 0; i < sizeof(CardComments); i++) {
      SAVE->TEXT[i] = ' ';
    }
    TITLE = MessageGet("FM_TITLE");
    FINISHED = 0;
    for (i = 0; i < FINISHED_GAMES; i++) {
      if (SYSTEM_RECORD.FINISHED[i] == 0) break;
      FINISHED++;
    }
    PLAYTHROUGH = (u8)(FINISHED + 1);
    write_comments(SAVE->TEXT, TITLE, PLAYTHROUGH);
  }
  return RECORD;
}

static inline void write_sum(SaveSlot801E4640 *SAVE, Sys8033BFB8Wire *RECORD) {
  u32 *TABLE;

  TABLE = (u32 *)ArenaAlloc(0x400, "", 0);
  Crc32Table(TABLE);
  PORT_WR32(u32, SAVE->SUM, Crc32(TABLE, (u8 *)RECORD, PORT_RD32(s32, SAVE->SIZE) - PORT_OFFSET(SaveSlot801E4640, SYS)));
  ArenaFree((u8 *)TABLE);
  DebugPrint("CRC:0x%08X\012", PORT_RD32(u32, SAVE->SUM));
}

// the last thing before a save is written: the system record, the serial, the comments and the sum
void SaveWriteHeader(SaveSlot801E4640 *SAVE) {
  Sys8033BFB8Wire *RECORD = write_header(SAVE);
  write_sum(SAVE, RECORD);
}
#pragma pop

u32 SaveGetSerial(SaveSlot801E4640 *SAVE) {
  return serial_of(SAVE);
}

// makes a save of an older version one of this version, after the caller has moved its data
s32 SaveConvertVersion(SaveSlot801E4640 *SAVE) {
  Sys8033BFB8Wire *RECORD;

  if (PORT_RD32(u32, SAVE->MAGIC) != SAVE_MAGIC) {
    return 0;
  }
  RECORD = &SAVE->SYS;
  PORT_WR32(u32, SAVE->SAVE_VERSION, SAVE_FORMAT);
  // the wrong magic, so the version of the record stays the old one
  if (RECORD != NULL && PORT_RD32(u32, RECORD->magic) == SAVE_MAGIC) {
    PORT_WR32(u32, RECORD->version, SYSTEM_FORMAT);
  }
  write_sum(SAVE, RECORD);
  return 1;
}

s32 SaveIsIntact(SaveSlot801E4640 *SAVE) {
  if (PORT_RD32(u32, SAVE->MAGIC) != SAVE_MAGIC) {
    return 0;
  }
  return is_intact(SAVE) != 0;
}
}

// makes the file. every script here has its end at label 99, where the steps also go when a card operation has failed
PORT_SECTION(".data") ProcWord CARD_CREATE_SCRIPT[8] = {
  0x00002003, (ProcWord)"E_CreateSeq",
  0x0000100A,
  0x0000200F, (ProcWord)&CardCreateWrite,
  0x0000100A,
  0x00631001,
  0x00000000
};

// reads the file and looks through it
PORT_SECTION(".data") ProcWord CARD_OPEN_SCRIPT[10] = {
  0x00002003, (ProcWord)"E_OpenSeq",
  0x0000100A,
  0x0000200F, (ProcWord)&CardOpenRead,
  0x0000100A,
  0x0000200F, (ProcWord)&CardOpenCheck,
  0x00631001,
  0x00000000
};

// saves the game
PORT_SECTION(".data") ProcWord CARD_SAVE_SCRIPT[20] = {
  0x0000100A,
  0x0000200F, (ProcWord)&CardReopen,
  0x0000100A,
  0x0000200F, (ProcWord)&CardSaveMakeStep,
  0x0000100A,
  0x0000200F, (ProcWord)&CardSaveWriteStep,
  0x0000100A,
  0x0000200F, (ProcWord)&CardScriptCheck,
  0x0000100A,
  0x0000200F, (ProcWord)&CardReopen,
  0x0000100A,
  0x0000200F, (ProcWord)&CardSaveDone,
  0x00631001,
  0x00000000
};

// makes the save of a new game
PORT_SECTION(".data") ProcWord CARD_NEW_GAME_SCRIPT[15] = {
  0x0000100A,
  0x0000200F, (ProcWord)&CardReopen,
  0x0000100A,
  0x0000200F, (ProcWord)&CardNewGameStep,
  0x0000100A,
  0x0000200F, (ProcWord)&CardScriptCheck,
  0x0000100A,
  0x0000200F, (ProcWord)&CardReopen,
  0x0000100A,
  0x00631001,
  0x00000000
};

// erases a file of the menu
PORT_SECTION(".data") ProcWord CARD_ERASE_SCRIPT[15] = {
  0x0000100A,
  0x0000200F, (ProcWord)&CardReopen,
  0x0000100A,
  0x0000200F, (ProcWord)&CardEraseStep,
  0x0000100A,
  0x0000200F, (ProcWord)&CardScriptCheck,
  0x0000100A,
  0x0000200F, (ProcWord)&CardReopen,
  0x0000100A,
  0x00631001,
  0x00000000
};

// copies a file of the menu
PORT_SECTION(".data") ProcWord CARD_COPY_SCRIPT[17] = {
  0x0000100A,
  0x0000200F, (ProcWord)&CardReopen,
  0x0000100A,
  0x0000200F, (ProcWord)&CardCopyStep,
  0x0000100A,
  0x0000200F, (ProcWord)&CardCopyDone,
  0x0000200F, (ProcWord)&CardScriptCheck,
  0x0000100A,
  0x0000200F, (ProcWord)&CardReopen,
  0x0000100A,
  0x00631001,
  0x00000000
};

// erases the suspend
PORT_SECTION(".data") ProcWord CARD_ERASE_SUSPEND_SCRIPT[12] = {
  0x0000100A,
  0x0000200F, (ProcWord)&CardReopen,
  0x0000100A,
  0x0000200F, (ProcWord)&CardEraseSuspendStep,
  0x0000100A,
  0x0000200F, (ProcWord)&CardScriptCheck,
  0x0000100A,
  0x00631001,
  0x00000000
};

// repairs a card
PORT_SECTION(".data") ProcWord CARD_SWEEP_SCRIPT[23] = {
  0x00002003, (ProcWord)"E_SweepSeq",
  0x0000100A,
  0x0000200F, (ProcWord)&CardSweepRead,
  0x0000100A,
  0x0000200F, (ProcWord)&CardSweepCheckSystem,
  // the file again after a write
  0x00001001,
  0x0000100A,
  0x0000200F, (ProcWord)&CardSweepRead,
  0x0000100A,
  0x00002010, (ProcWord)&CardSweepErase,
  0x0063100C,
  // no system record
  0x00021001,
  0x0000200F, (ProcWord)&CardSweepMakeSystem,
  0x0000100A,
  0x0063100C,
  // ends here, also when the card operation has failed
  0x00631001,
  0x00000000
};
