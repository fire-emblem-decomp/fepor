#ifndef GAME_SOUND_ROOM_WORK_H
#define GAME_SOUND_ROOM_WORK_H

#include "game/system/proc_view.h"
#include "game/gfx/texture_palette.h"

typedef struct SoundRoomEntry {
  PORT_BP32(char) NAME;
  PORT_BE16(s16) X;
  PORT_BE16(s16) Y;
} SoundRoomEntry;

PORT_DISC_CHECK(sizeof(SoundRoomEntry) == 8)

typedef struct SoundRoomState {
  ResFixHdr *PALETTE;
  void *MODULE;
  s32 COUNT;
  const SoundRoomEntry *ENTRIES;
  s32 INDEX;
  u8 PAD14[12];
  s32 PLAY_DELAY;
  s32 CURSOR;
  s32 PLAYING;
  char *SCENE;
  char *PREVIOUS_SCENE;
  s16 ALPHA;
  s16 TARGET_ALPHA;
  struct TutorialScrollBar *SCROLLBAR;
  char PLAY_HELP[128];
  char STOP_HELP[128];
  s32 TOP;
  f32 SCROLL;
  s16 CURSOR_X;
  s16 CURSOR_Y;
  s16 CURSOR_TICKS;
  s16 FROM_X;
  s16 FROM_Y;
  s16 TO_X;
  s16 TO_Y;
  s16 X;
  s16 Y;
  s16 WIDTH;
  s16 HEIGHT;
  s16 TRACK_X;
  s16 TRACK_Y;
  s16 TRACK_ALPHA;
} SoundRoomState;

typedef struct SoundRoomWork {
  SoundRoomState *STATE;
} SoundRoomWork;

PORT_LAYOUT(SoundRoomStateSize, sizeof(SoundRoomState) == 0x160)
PROC_VIEW(SoundRoomProc, SoundRoomWork)

#endif
