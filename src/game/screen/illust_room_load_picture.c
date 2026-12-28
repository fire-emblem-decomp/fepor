#include "m2c/m2c_prelude.h"
#include "game/system/cache_flags.h"
#include "game/screen/illust_room_strings.h"
#include "game/screen/illust_room_work.h"
#include "game/proto/text_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/text_functions_apart.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/file_cache.h"
#pragma opt_common_subs off

#ifdef PORT_GAME_SDK
char *strcat(char *TARGET, const char *TEXT);
char *strcpy(char *TARGET, const char *TEXT);
#endif

// the folder of a set
static inline void put_folder(char *PATH, IllustGrid *GRID) {
  strcpy(PATH, ILLUST_ROOM_TEXT(0xE84, "illust/"));
  switch (GRID->MODE) {
  case ILLUST_SET_CUBE:
    strcat(PATH, ILLUST_ROOM_TEXT(0xE8C, "cube/"));
    break;
  case ILLUST_SET_GBA1:
    strcat(PATH, ILLUST_ROOM_TEXT(0xE92, "gba1/"));
    break;
  case ILLUST_SET_GBA2:
    strcat(PATH, ILLUST_ROOM_TEXT(0xE98, "gba2/"));
    break;
  case ILLUST_SET_GBA3:
    strcat(PATH, ILLUST_ROOM_TEXT(0xE9E, "gba3/"));
    break;
  }
}

// reads the illustration the cursor is on, the one in the player's language when there is one
void IllustRoomLoadPicture(u8 *PROC) {
  IllustGrid *GRID;
  char PATH[0x40];

  GRID = ((IllustRoomProc *)PROC)->W.GRID;
  GRID->FLAGS = ILLUST_SHOWS_PICTURE;
  GRID->HINTS[0] = 0;
  GRID->MENU.ACTIVE = 0;
  GRID->SHOW_GROUP = 0;
  GRID->SHOW_GRID = 0;
  SideArrowSetShown(GRID->UP, 1);
  SideArrowSetShown(GRID->DOWN, 1);
  strcpy(GRID->HINTS, ILLUST_ROOM_TEXT(0xE59, "#P035"));
  strcat(GRID->HINTS, MessageGet(ILLUST_ROOM_TEXT(0xE5F, "MIR_SELECT")));
  strcat(GRID->HINTS, ILLUST_ROOM_TEXT(0xE6A, "\201@#P027\201^#P028"));
  strcat(GRID->HINTS, MessageGet(ILLUST_ROOM_TEXT(0xE79, "MIR_RETURN")));
  if (GRID->PREVIEW != 0) {
    if (GRID->PREVIEW != 0) {
      TexturesReleaseSlot(&GRID->PREVIEW);
      GRID->PREVIEW = NULL;
    }
  }
  put_folder(PATH, GRID);
  LanguagePath(PATH, PATH, GRID->ENTRIES[GRID->SELECTED].PATH);
  if ((u16)CacheGetFlagsOrDisc(PATH) == CACHE_NOT_FOUND) {
    put_folder(PATH, GRID);
    strcat(PATH, GRID->ENTRIES[GRID->SELECTED].PATH);
  }
  TexturesLoadSlot(&GRID->PREVIEW, PATH);
  strcpy(GRID->PREVIEW_PATH, PATH);
}
