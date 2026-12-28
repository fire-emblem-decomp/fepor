#include "m2c/m2c_prelude.h"
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#define DVDOpen fepor_dvd_open
#endif
#include "game/proto/sound_functions.h"
#ifdef PORT_GAME_SDK
s32 DVDConvertPathToEntrynum(const char *);
s32 DVDOpen(const char *, DVDFileInfo *);
void *memset(void *, s32, u32);
char *strcpy(char *, const char *);
#endif

// opens a file of the disc, NULL when it doesn't exist or too many are open
File *DiscFileOpen(const char *PATH, u8 PRIORITY, u16 F94) {
  File *FILE;
  s32 i;

  if (DVDConvertPathToEntrynum(PATH) == -1) {
    return NULL;
  }
  FILE = DISC_FILES;
  for (i = 0; i < FILE_COUNT; i++, FILE++) {
    if (!(FILE->FLAGS & FILE_IN_USE)) {
      break;
    }
  }
  if (i >= FILE_COUNT) {
    return NULL;
  }
  memset(FILE, 0, sizeof(*FILE));
  strcpy(FILE->NAME, PATH);
  FILE->FLAGS = 0;
  FILE->PRIORITY = PRIORITY;
  FILE->F94 = F94;
  FILE->BUFFER = NULL;
  FILE->BYTES_LEFT = 0;
  FILE->OFFSET = 0;
  FILE->BYTES_READ = 0;
  FILE->FLAGS |= FILE_IN_USE;
  if (!DVDOpen(FILE->NAME, &FILE->fi)) {
    memset(FILE, 0, sizeof(*FILE));
    return NULL;
  }
  return FILE;
}
