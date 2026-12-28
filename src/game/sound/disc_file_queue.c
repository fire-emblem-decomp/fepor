#include "m2c/m2c_prelude.h"
#include "game/sound/sort_callback.h"
#include "game/sound/sort_state.h"
#include "game/proto/sound_functions.h"
#include "game/proto/disc_file_queue.h"
#include "game/proto/arena.h"
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#define DVDReadPrio fepor_dvd_read_prio
#endif
#pragma pool_strings on
#pragma readonly_strings on

#ifdef PORT_GAME_SDK
s32 DVDReadPrio(DVDFileInfo *, void *, s32, s32, s32);
s32 DVDClose(DVDFileInfo *);
void OSReport(const char *, ...);
s32 OSCreateThread(void *, void *(*)(void *), void *, void *, u32, s32, u16);
s32 OSResumeThread(void *);
void *memset(void *, s32, u32);
void *memcpy(void *, const void *, u32);
#endif

// pointers to the elements that are sorted, and room for one element
extern u8 *lbl_80327EC0[];
extern u8 lbl_80329EC0[];
#ifdef PORT_AURORA
File *DISC_FILES;
#endif

// all but the most urgent files are read in pieces of this size, so another one can come in between
#define READ_PIECE 0x40000
// what DVDReadPrio returns for a read that was cancelled
#define READ_CANCELED -3

// sorts pointers to the elements, then moves the elements to their places. a run of elements that wait for each other's places
// goes through SPARE
static inline void sort(u8 *ELEMENTS, u32 COUNT, u32 SIZE, SortCompare80375AD0 COMPARE) {
  u8 **SORTED = lbl_80327EC0;
  u8 *SPARE = lbl_80329EC0;
  u32 i;

  SORT_COMPARE = COMPARE;
  if (COUNT > 1) {
    u8 **POINTER = SORTED;
    u8 *ELEMENT = ELEMENTS;
    for (i = 0; i < COUNT; i++) {
      *POINTER++ = ELEMENT;
      ELEMENT += SIZE;
    }
    SortPointers(SORTED, COUNT);
    {
      u8 **NEXT = SORTED;
      u8 *PLACE = ELEMENTS;
      i = 0;
      while (i++ < COUNT) {
        if (*NEXT != NULL) {
          u8 **FROM = NEXT;
          if (*FROM != PLACE) {
            u8 *TO;
            memcpy(SPARE, TO = PLACE, SIZE);
            do {
              memcpy(TO, *FROM, SIZE);
              TO = *FROM;
              *FROM = NULL;
              FROM = &SORTED[(TO - ELEMENTS) / SIZE];
            } while (*FROM != PLACE);
            memcpy(TO, SPARE, SIZE);
            *FROM = NULL;
          }
        }
        PLACE += SIZE;
        NEXT++;
      }
    }
  }
}

s32 DiscFileComparePriority(u8 *FIRST, u8 *SECOND);

#pragma push
#pragma use_lmw_stmw on
#pragma opt_unroll_loops off
#pragma opt_loop_invariants off
// one round of the file queue: closes the files that are done with, up to the first one that reads. that one gets one piece
void DiscFileQueueRun(void) {
  u8 OPEN[FILE_COUNT];
  u8 *NUMBER;
  u8 *END;
  s32 j;
  s32 HAS_READ;
  s32 COUNT;
  File *FILE;
  s32 i;
  s32 SIZE;
  s32 RESULT;

  COUNT = 0;
  memset(OPEN, 0, sizeof(OPEN));
  END = OPEN;
  FILE = DISC_FILES;
  for (i = 0; i < FILE_COUNT; i++, FILE++) {
    if (FILE->FLAGS & FILE_IN_USE) {
      *END = i;
      COUNT++;
      END++;
    }
  }
  sort(OPEN, COUNT, 1, DiscFileComparePriority);
  NUMBER = OPEN;
  for (j = 0; j < COUNT;) {
    FILE = &DISC_FILES[*NUMBER];
    HAS_READ = 0;
    if (!(FILE->FLAGS & FILE_BROKEN) && (FILE->FLAGS & FILE_READING)) {
      SIZE = FILE->BYTES_LEFT;
      if (FILE->PRIORITY != 0 && SIZE > READ_PIECE) {
        SIZE = READ_PIECE;
      }
      RESULT = DVDReadPrio(&FILE->fi, FILE->BUFFER, SIZE, FILE->OFFSET + FILE->BYTES_READ, 2);
      if (RESULT == READ_CANCELED) {
        FILE->FLAGS &= ~FILE_READING;
        FILE->FLAGS |= FILE_READ_DONE;
        if (FILE->ON_DONE != NULL) {
          FILE->ON_DONE(RESULT, &FILE->fi);
        }
      } else if (RESULT < 0) {
        OSReport("name = [%s] dvd read error !\012", FILE);
        FILE->FLAGS |= FILE_READ_ERROR;
        FILE->FLAGS |= FILE_BROKEN;
      } else {
        FILE->BYTES_LEFT -= SIZE;
        FILE->BYTES_READ += SIZE;
        FILE->BUFFER += SIZE;
        if (FILE->BYTES_LEFT == 0) {
          FILE->FLAGS &= ~FILE_READING;
          FILE->FLAGS |= FILE_READ_DONE;
          if (FILE->ON_DONE != NULL) {
            FILE->ON_DONE(RESULT, &FILE->fi);
          }
        }
        HAS_READ = 1;
      }
#ifdef FEPOR_RUNTIME
      fepor_poll_kick();
#endif
    }
    if (FILE->FLAGS & FILE_CLOSING) {
      if (DVDClose(&FILE->fi) == 0) {
        OSReport("*** ERROR: can't close %sr\012", FILE);
      }
      memset(FILE, 0, sizeof(*FILE));
#ifdef FEPOR_RUNTIME
      fepor_poll_kick();
#endif
    }
    if (HAS_READ != 0) {
      break;
    }
    NUMBER++;
    j++;
  }
  if (lbl_80375ACC != NULL) {
    lbl_80375ACC();
  }
}
#pragma pop

s32 DiscFileComparePriority(u8 *FIRST, u8 *SECOND) {
  u8 FIRST_PRIORITY = DISC_FILES[*FIRST].PRIORITY;
  u8 SECOND_PRIORITY = DISC_FILES[*SECOND].PRIORITY;
  if (FIRST_PRIORITY > SECOND_PRIORITY) {
    return 1;
  }
  if (FIRST_PRIORITY < SECOND_PRIORITY) {
    return -1;
  }
  return 0;
}

#ifdef PORT_GAME_SDK
extern u8 lbl_80323BA8[];
#else
extern OSThread lbl_80323BA8[1];
#endif
extern u8 lbl_80323EC0[0x4000];

// starts the thread of the file queue. the stack grows down, so it gets the end of its room
void DiscFileQueueInit(void) {
  DISC_FILES = ArenaAlloc(FILE_COUNT * sizeof(File), "", 0);
  memset(DISC_FILES, 0, FILE_COUNT * sizeof(File));
  if (OSCreateThread(lbl_80323BA8, (void * (*)(void *))DiscFileQueueMain, NULL, lbl_80323EC0 + sizeof(lbl_80323EC0), sizeof(lbl_80323EC0), 0x10, 1) == 0) {
    OSReport("*** ERROR: proc_main thread run error\012");
    while (1) {
    }
  }
  OSResumeThread(lbl_80323BA8);
}
