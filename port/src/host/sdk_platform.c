#include <stdarg.h>
#include <stddef.h>
#include <aurora/card.h>
#include <dolphin/card.h>
#include <dolphin/dolphin.h>
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_timer.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game/port_options.h"
#include "game/port_platform.h"
#include "game/port_rumble.h"
#include "game/port_runtime.h"

static BOOL CARD_INITIALIZED;

void fepor_card_init(const char *GAME, const char *MAKER) {
  CARDInit(GAME, MAKER);
  CARD_INITIALIZED = TRUE;
}

s32 fepor_card_get_serial_no(s32 CHANNEL, u64 *SERIAL) {
  if (!CARD_INITIALIZED) {
    return CARD_RESULT_FATAL_ERROR;
  }
  return CARDGetSerialNo(CHANNEL, SERIAL);
}

s32 fepor_card_mark_no_copy(CARDFileInfo *FILE) {
  const s32 CHANNEL = FILE->chan;
  if (aurora_card_get_type(CHANNEL) != AURORA_CARD_GCI_DIRECTORY) {
    return CARD_RESULT_WRONGDEVICE;
  }
  CARDStat STATUS;
  const s32 RESULT = CARDGetStatus(CHANNEL, FILE->fileNo, &STATUS);
  if (RESULT < 0) {
    return RESULT;
  }

  char GAME[sizeof(STATUS.gameName) + 1] = {0};
  char MAKER[sizeof(STATUS.company) + 1] = {0};
  char NAME[sizeof(STATUS.fileName) + 1] = {0};
  memcpy(GAME, STATUS.gameName, sizeof(STATUS.gameName));
  memcpy(MAKER, STATUS.company, sizeof(STATUS.company));
  memcpy(NAME, STATUS.fileName, sizeof(STATUS.fileName));

  char DIRECTORY[1024];
  char BASENAME[256];
  size_t DIR_SIZE = aurora_card_get_path(GAME, AURORA_CARD_GCI_DIRECTORY, CHANNEL,
                                        DIRECTORY, sizeof(DIRECTORY));
  size_t NAME_SIZE = aurora_card_gci_filename(GAME, MAKER, NAME, BASENAME, sizeof(BASENAME));
  if (!DIR_SIZE || DIR_SIZE > sizeof(DIRECTORY) || !NAME_SIZE || NAME_SIZE > sizeof(BASENAME)) {
    return CARD_RESULT_IOERROR;
  }
  char PATH[sizeof(DIRECTORY) + sizeof(BASENAME)];
  snprintf(PATH, sizeof(PATH), "%s/%s", DIRECTORY, BASENAME);
  SDL_IOStream *STREAM = SDL_IOFromFile(PATH, "r+b");
  if (!STREAM) {
    return CARD_RESULT_IOERROR;
  }
  CARDDir ENTRY;
  bool MATCH = SDL_ReadIO(STREAM, &ENTRY, sizeof(ENTRY)) == sizeof(ENTRY) &&
    memcmp(ENTRY.gameName, STATUS.gameName, sizeof(ENTRY.gameName)) == 0 &&
    memcmp(ENTRY.company, STATUS.company, sizeof(ENTRY.company)) == 0 &&
    memcmp(ENTRY.fileName, STATUS.fileName, sizeof(ENTRY.fileName)) == 0;
  if (!MATCH) {
    SDL_CloseIO(STREAM);
    return CARD_RESULT_IOERROR;
  }
  if (ENTRY.permission & CARD_ATTR_NO_COPY) {
    SDL_CloseIO(STREAM);
    return CARD_RESULT_READY;
  }
  ENTRY.permission |= CARD_ATTR_NO_COPY;
  bool WRITTEN = SDL_SeekIO(STREAM, offsetof(CARDDir, permission), SDL_IO_SEEK_SET) >= 0 &&
    SDL_WriteIO(STREAM, &ENTRY.permission, sizeof(ENTRY.permission)) == sizeof(ENTRY.permission);
  if (!SDL_CloseIO(STREAM) || !WRITTEN || !aurora_card_remount(CHANNEL)) {
    return CARD_RESULT_IOERROR;
  }

  const s32 OFFSET = FILE->offset;
  const s32 OPENED = CARDOpen(CHANNEL, NAME, FILE);
  if (OPENED == CARD_RESULT_READY) {
    FILE->offset = OFFSET;
  }
  return OPENED;
}

static SDL_EnumerationResult SDLCALL remove_gci_file(void *USER, const char *DIRECTORY, const char *NAME) {
  s32 *FAILED = USER;
  const size_t LENGTH = strlen(NAME);
  if (LENGTH < 4 || strcmp(NAME + LENGTH - 4, ".gci") != 0) {
    return SDL_ENUM_CONTINUE;
  }
  char PATH[1280];
  snprintf(PATH, sizeof(PATH), "%s%s", DIRECTORY, NAME);
  if (!SDL_RemovePath(PATH)) {
    *FAILED = 1;
  }
  return SDL_ENUM_CONTINUE;
}

// a real card is empty after a format. Aurora's gci folder card only creates the folder and keeps its files
s32 fepor_card_format_async(s32 CHANNEL, CARDCallback CALLBACK) {
  s32 RESULT = CARD_RESULT_READY;
  if (aurora_card_get_type(CHANNEL) == AURORA_CARD_GCI_DIRECTORY) {
    char DIRECTORY[1024];
    const size_t SIZE = aurora_card_get_path("GFEP", AURORA_CARD_GCI_DIRECTORY, CHANNEL, DIRECTORY, sizeof(DIRECTORY));
    s32 FAILED = 0;
    if (!SIZE || SIZE > sizeof(DIRECTORY) || !SDL_EnumerateDirectory(DIRECTORY, remove_gci_file, &FAILED) || FAILED) {
      RESULT = CARD_RESULT_IOERROR;
    } else if (!aurora_card_remount(CHANNEL)) {
      RESULT = CARD_RESULT_IOERROR;
    }
  }
  if (RESULT == CARD_RESULT_READY) {
    RESULT = CARDFormat(CHANNEL);
  }
  if (CALLBACK) {
    CALLBACK(CHANNEL, RESULT);
  }
  return RESULT;
}

void OSReport(const char *FORMAT, ...) {
  va_list ARGS;
  va_start(ARGS, FORMAT);
  vfprintf(stderr, FORMAT, ARGS);
  va_end(ARGS);
}

void OSPanic(const char *FILE_NAME, int LINE, const char *FORMAT, ...) {
  va_list ARGS;
  fprintf(stderr, "%s:%d: ", FILE_NAME, LINE);
  va_start(ARGS, FORMAT);
  vfprintf(stderr, FORMAT, ARGS);
  va_end(ARGS);
  fputc('\n', stderr);
  fflush(stderr);
  abort();
}

// the gamecube crash reporter walks a powerpc stack frame chain
u32 OSGetStackPointer(void) {
  return 0;
}

// adapted from dusklight src/dusk/stubs.cpp
static u32 SOUND_MODE = OS_SOUND_MODE_STEREO;

u32 OSGetSoundMode(void) {
  return SOUND_MODE;
}

void OSSetSoundMode(u32 MODE) {
  SOUND_MODE = MODE;
}

u16 OSGetFontEncode(void) {
  return 0;
}

u32 OSGetProgressiveMode(void) {
  return OS_PROGRESSIVE_MODE_OFF;
}

void OSSetProgressiveMode(u32 ON) {
  (void)ON;
}

// what the run before a restart passed to OSResetSystem, with the top bit that marks a restart, or 0 for a normal start
u32 OSGetResetCode(void) {
  const char *VALUE = getenv("FEPOR_RESET_CODE");
  return VALUE && *VALUE ? 0x80000000u | (u32)strtoul(VALUE, NULL, 16) : 0;
}

BOOL OSGetResetButtonState(void) {
  return FALSE;
}

void OSSetSaveRegion(void *START, void *END) {
  (void)START;
  (void)END;
}

// b, x and start held for half a second restart the game on the console, and so does this. exit() ran the destructors
// while the game's threads still waited for this one, which never returned
void OSResetSystem(int RESET, u32 CODE, BOOL FORCE_MENU) {
  (void)FORCE_MENU;
  char TEXT[12];
  // the program ends without closing its controllers, and some take their orders from a thread of SDL's
  if (fepor_rumble_stop()) SDL_Delay(50);
  // 0x100 says that the sound data is still at the end of main memory, which a new process does not have
  snprintf(TEXT, sizeof(TEXT), "%x", (unsigned int)(CODE & ~0x100u));
  printf("fepor: restarting the game (reset=%d, code=%s)\n", RESET, TEXT);
  fepor_restart_process(TEXT);
}

// the console language: game.language, or english. FEPOR_LANGUAGE is read by the option registry as an alias for it
u8 OSGetLanguage(void) {
  return (u8)fepor_option_language();
}

u32 OSGetEuRgb60Mode(void) {
  return OS_EURGB60_OFF;
}

void OSSetEuRgb60Mode(u32 ON) {
  (void)ON;
}

s32 EXIGetType(s32 CHANNEL, u32 DEVICE, u32 *TYPE) {
  (void)CHANNEL;
  (void)DEVICE;
  if (TYPE) {
    *TYPE = 0;
  }
  return 0;
}

void SISetSamplingRate(u32 RATE) {
  (void)RATE;
}

// the console font lives in the gamecube boot rom
u32 OSLoadFont(OSFontHeader *FONT, void *SCRATCH) {
  (void)FONT;
  (void)SCRATCH;
  return 0;
}

char *OSGetFontTexel(const char *TEXT, void *IMAGE, s32 POSITION, s32 STRIDE, s32 *WIDTH) {
  (void)IMAGE;
  (void)POSITION;
  (void)STRIDE;
  if (WIDTH) {
    *WIDTH = 0;
  }
  return (char *)(TEXT + (*TEXT != '\0'));
}
