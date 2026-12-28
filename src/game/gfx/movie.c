#include "m2c/m2c_prelude.h"
#include "game/system/cache_flags.h"
#include "game/system/ease_types.h"
#include "game/system/proc_record.h"
#include "game/gfx/movie_work.h"
#include "game/gfx/chapter_name_work.h"
#include "game/system/game_flags.h"
#include "game/gfx/display_flags.h"
#include "game/gfx/texture_palette.h"
#include "game/map/game_state.h"
#include "game/port_card.h"
#include "game/port_options.h"
#include "game/system/proc_commands.h"
#include "game/gfx/thp_player_record.h"
#include "game/gfx/vfilter7.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/text_functions_apart.h"
#include "game/proto/debug_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/file_cache.h"
#include "game/proto/demo_init.h"
#include "game/proto/movie.h"
#include "game/proto/arena.h"
#include "game/proto/sound_manager.h"
#include "game/proto/movie_caption.h"
#include "game/proto/thp_player_set_volume.h"
#include "game/proto/thp_player.h"

// plays the movies of the disc (E_THPP) with the sdk's thp player, and shows the name of a chapter over the movie that opens it
// (E_ChapterNamePlay)

#ifdef PORT_GAME_SDK
typedef struct {
  u8 pad0[0x4];
  u16 fbWidth;
  u16 efbHeight;
  u8 pad8[0x11];
  u8 aa;
  u8 sample_pattern[12][2];
  u8 vfilter[7];
} GXRenderModeObj;

int sprintf(char *BUF, const char *FMT, ...);
char *strncpy(char *, const char *, u32);
void GXSetCopyFilter(u8 aa, u8 sample_pattern[12][2], u8 vf, u8 vfilter[7]);
#endif

// the thp player
PORT_C_BEGIN
s32 THPPlayerGetAudioInfo(void *AUDIO_INFO);
s32 THPPlayerGetVideoInfo(void *VIDEO_INFO);
s32 THPPlayerDrawCurrentFrame(void *RENDER_MODE, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT);
void THPPlayerDrawDone(void);
void THPPlayerStop(void);
s32 THPPlayerPlay(void);
PORT_C_END
#ifdef __MWERKS__
s32 THPPlayerGetState(void);
#else
PORT_C_ENTRY u8 THPPlayerGetState(void);
#endif

extern ProcWord MOVIE_SCRIPT[];
extern ProcWord CHAPTER_NAME_SCRIPT[];

#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings of the file in the original's order. the function itself is stripped
static void tu_pool_strings(const char **P) {
  P[0] = "\202\310\202\265";
  P[1] = "\203v\203\214\203C\203\204\201[";
  P[2] = "\202b\202o";
  P[3] = "E_THPP";
  P[4] = "E_ChapterNamePlay";
  P[5] = "chap%d.cms";
  P[6] = "window/chapter/";
  P[7] = "movie/dummy";
}

#pragma push
#pragma force_active on
// shows the name of a chapter over the movie that runs
void ChapterNameShow(s32 CHAPTER) {
  Proc802B0BB8 *MOVIE = ProcFindByName("E_THPP");
  if (MOVIE != NULL) {
    ChapterBannerProc *PROC = PROC_VIEW_OF(ChapterBannerProc, ProcStart(CHAPTER_NAME_SCRIPT, MOVIE));
    PROC->W.CHAPTER = CHAPTER;
    PROC->W.TEXTURE = NULL;
  }
}

void ChapterNameKill(ChapterBannerProc *PROC) {
  if (PROC->W.TEXTURE != NULL) {
    TexturesReleaseSlot(&PROC->W.TEXTURE);
  }
}
#pragma pop

#pragma push
#pragma cplusplus on
#include "game/proto/system_functions.h"
#pragma force_active off
#pragma optimization_level 2
extern "C" {
#include "game/gfx/display_flags.h"
}

#define AT_50_HZ() ((u8)((lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60)) && !(lbl_80376554 & DISPLAY_PAL_60)))
#define FRAME_MS (AT_50_HZ() ? 20.0f : 16.666666f)
#define MS_TO_FRAMES(MS) PORT_CARD_TICKS(MS / FRAME_MS)

#pragma force_active on
extern "C" {
// the name comes up from below 2.3 seconds into the movie and fades out after 6.7
void ChapterNameDraw(ChapterBannerProc *PROC) {
  PROC->W.ELAPSED++;
  PROC->W.X = 64;
  if (!PORT_CARD_SHORT(PROC)) {
    if ((f32)PROC->W.ELAPSED < MS_TO_FRAMES(2333.0f)) {
      PROC->W.ALPHA = 0;
    }
    if ((f32)PROC->W.ELAPSED >= MS_TO_FRAMES(2333.0f) && (f32)PROC->W.ELAPSED <= MS_TO_FRAMES(3333.0f)) {
      PROC->W.F65 = 8;
      PROC->W.Y = Ease(EASE_OUT_2, 156.0f, 116.0f, (f32)PROC->W.ELAPSED - MS_TO_FRAMES(2333.0f), MS_TO_FRAMES(1000.0f));
      PROC->W.ALPHA = Ease(EASE_LINEAR, 0.0f, 255.0f, (f32)PROC->W.ELAPSED - MS_TO_FRAMES(2333.0f), MS_TO_FRAMES(1000.0f));
    }
    if ((f32)PROC->W.ELAPSED >= MS_TO_FRAMES(6666.0f) && (f32)PROC->W.ELAPSED <= MS_TO_FRAMES(7334.0f)) {
      PROC->W.ALPHA = Ease(EASE_LINEAR, 255.0f, 0.0f, (f32)PROC->W.ELAPSED - MS_TO_FRAMES(6666.0f), MS_TO_FRAMES(666.0f));
    }
    if ((f32)PROC->W.ELAPSED > MS_TO_FRAMES(7334.0f)) {
      ProcWake(PROC_OF(PROC));
    }
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 0.0f, 1.0f);
  Gfx2DStateAlpha(255);
  Gfx2DStatePicture(PROC->W.TEXTURE, 0, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(PROC->W.X, PROC->W.Y, 0.0f, 0.0f);
  Gfx2DSetCorner2(PROC->W.X + 480, PROC->W.Y + 160, 480.0f, 160.0f);
  Gfx2DSetColor(255, 255, 255, PROC->W.ALPHA);
  Gfx2DEndDraw();
  PORT_CARD_SHORT_COVER();
}
#pragma force_active off
}
#pragma pop

#pragma push
#pragma force_active on
void ChapterNameWait(ChapterBannerProc *PROC) {
  PORT_CARD_SHORT_WAITING();
  if (CacheGetFlags(PROC->W.PATH) & CACHE_READY) {
    TexturesLoadSlot(&PROC->W.TEXTURE, PROC->W.PATH);
    ProcWake(PROC_OF(PROC));
  }
}

// has the picture with the name in the player's language loaded
void ChapterNameInit(ChapterBannerProc *PROC) {
  PROC->W.ELAPSED = 0;
  sprintf(PROC->W.PATH, "chap%d.cms", PROC->W.CHAPTER);
  LanguagePath(PROC->W.PATH, "window/chapter/", PROC->W.PATH);
  CachePreload(PROC->W.PATH);
}

u8 MovieIsPlaying(void) {
  return ProcFind(MOVIE_SCRIPT) != 0;
}
#pragma pop

#ifndef __MWERKS__
#ifdef PORT_GAME_SDK
s32 strcmp(const char *, const char *);
#endif
// game.fast_transitions: the wait for the chapter movie ends once the title card on it is gone. other movies have no
// card and play on the short card of game.fast_transitions=instant. ticks its title has been on screen, ticks it waited
// for the movie, how white the cover over it is and whether its time is up
static s32 CARD_TICK;
static s32 CARD_WAIT;
static u8 CARD_COVER;
static u8 CARD_OVER;

PORT_C_ENTRY u8 port_chapter_card_gone(void) {
  ThpPlayerProc *MOVIE = PROC_VIEW_OF(ThpPlayerProc, ProcFind(MOVIE_SCRIPT));
  return MOVIE != NULL && MOVIE->W.PATH != NULL && strcmp(MOVIE->W.PATH, "movie/chapter.thp") == 0 &&
         (CARD_OVER || ProcFind(CHAPTER_NAME_SCRIPT) == NULL);
}

// graphics.widescreen: true while the chapter card movie plays. it is stone art that gets mirrored strips at the sides, the
// live action opening movie keeps its bars
PORT_C_ENTRY u8 port_chapter_movie(void) {
  ThpPlayerProc *MOVIE = PROC_VIEW_OF(ThpPlayerProc, ProcFind(MOVIE_SCRIPT));
  return MOVIE != NULL && MOVIE->W.PATH != NULL && strcmp(MOVIE->W.PATH, "movie/chapter.thp") == 0;
}

static u8 card_is_short(void) { return fepor_option_int(FEPOR_OPT_GAME_FAST_TRANSITIONS) == 2; }

// the frame of movie/chapter.thp with the orb lit and no flare over the title
#define CARD_SHORT_FRAME 120

PORT_C_ENTRY s32 port_card_start_frame(const char *PATH) {
  CARD_TICK = 0;
  CARD_WAIT = 0;
  CARD_COVER = 0xFF;
  CARD_OVER = 0;
  return card_is_short() && strcmp(PATH, "movie/chapter.thp") == 0 ? CARD_SHORT_FRAME : 0;
}

PORT_C_ENTRY void port_card_short_cover(void) {
  if (!card_is_short() || CARD_COVER == 0) return;
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 0x10);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(0.0f, 0.0f, 608.0f, 448.0f);
  Gfx2DSetColor(0xFF, 0xFF, 0xFF, CARD_COVER);
  Gfx2DEndDraw();
}

PORT_C_ENTRY void port_card_short_waiting(void) {
  CARD_COVER = 0xFF;
  port_card_short_cover();
}

PORT_C_ENTRY u8 port_card_short(void *SELF) {
  ChapterBannerProc *P = (ChapterBannerProc *)SELF;
  if (!card_is_short()) return 0;
  // the movie is gone once the wait for it ends, or the event was skipped
  if (!port_chapter_movie() || (lbl_803753B0 & 1)) {
    CARD_COVER = 0;
    P->W.ALPHA = 0;
    ProcWake((Proc802B0BB8 *)P);
    return 1;
  }
  P->W.F65 = 8;
  P->W.Y = 116.0f;
  // the card's time starts with the movie's first picture, or after a long wait when none comes
  if (CARD_TICK == 0 && !port_movie_showing() && ++CARD_WAIT < 500) {
    CARD_COVER = 0xFF;
    P->W.ALPHA = 0;
    return 1;
  }
  const s32 FADE_IN = (s32)(200.0f / FRAME_MS);
  const s32 HOLD = (s32)(1200.0f / FRAME_MS);
  const s32 FADE_OUT = (s32)(200.0f / FRAME_MS);
  const s32 T = CARD_TICK++;
  if (T < FADE_IN) {
    CARD_COVER = (u8)(0xFF * (FADE_IN - T) / FADE_IN);
  } else if (T < FADE_IN + HOLD) {
    CARD_COVER = 0;
  } else if (T < FADE_IN + HOLD + FADE_OUT) {
    CARD_COVER = (u8)(0xFF * (T - FADE_IN - HOLD + 1) / FADE_OUT);
  } else {
    // white until the movie under it is stopped
    CARD_COVER = 0xFF;
    CARD_OVER = 1;
  }
  // the title is drawn over the cover, so it fades with the card
  P->W.ALPHA = 0xFF - CARD_COVER;
  return 1;
}
#endif

#pragma push
#pragma force_active on
// the label at which the script of a movie ends
#define MOVIE_LABEL_END 99

void MovieStop(void) {
  Proc802B0BB8 *MOVIE = ProcFind(MOVIE_SCRIPT);
  if (MOVIE) {
    ProcGoto(MOVIE, MOVIE_LABEL_END);
  }
}

// fades the sound of the movie out
PORT_C_ENTRY void MovieFadeSound(void) {
  THPPlayerSetVolume(0, 100);
}

typedef char MoviePath[256];

// plays a movie, over and over with LOOPS. one that isn't on the disc is replaced by the dummy. ARG2 isn't used
void MoviePlay(char *PATH, s32 LOOPS, s32 ARG2) {
  ThpPlayerProc *PROC;
  if ((u16)CacheGetFlagsOrDisc(PATH) == CACHE_NOT_FOUND) {
    PATH = "movie/dummy";
  }
  PROC = PROC_VIEW_OF(ThpPlayerProc, ProcStart(MOVIE_SCRIPT, (Proc802B0BB8 *)PROC_PRIORITY_5));
  PROC->W.PATH = (char *)ArenaAllocPlain(sizeof(MoviePath));
  strncpy(PROC->W.PATH, PATH, sizeof(MoviePath) - 2);
  // rule: bytes terminate the bounded movie path
  (*(MoviePath *)PROC->W.PATH)[sizeof(MoviePath) - 1] = 0;
  PROC->W.LOOPS = LOOPS;
  SoundStopAll(1);
  CaptionStart(PATH, PROC);
}

PORT_C_BEGIN
extern const u32 lbl_8037A978;
extern const u16 lbl_8037A97C;
extern const u8 lbl_8037A97E;
PORT_C_END

#pragma opt_loop_invariants off
// sets the filter that mixes the lines of the picture when it is copied to the display. its seven weights add up to the brightness
// (64 is normal), MIDDLE is the part of it that the line itself gets, and its two neighbours share the rest
static inline void set_line_filter(GXRenderModeObj *MODE, s8 BRIGHTNESS, f32 MIDDLE) {
  s32 ROUND_UP;
  u16 MIDDLE_SUM;
  u16 OUTER_SUM;
  s32 i;
  u8 LINE[3];
  u8 NEIGHBOURS[4];
  s32 j;
  f32 QUARTER = 0.25f;
  MIDDLE_SUM = BRIGHTNESS * MIDDLE;
  OUTER_SUM = BRIGHTNESS - MIDDLE_SUM;
  ROUND_UP = OUTER_SUM % 4;
  for (i = 0; i < 4; i++) {
    if (i < ROUND_UP) {
      NEIGHBOURS[i] = OUTER_SUM * QUARTER + 1.0f;
    } else {
      NEIGHBOURS[i] = OUTER_SUM * QUARTER;
    }
  }
  ROUND_UP = MIDDLE_SUM % 3;
  for (j = 0; j < 3; j++) {
    if (j < ROUND_UP) {
      LINE[j] = 1.0f + MIDDLE_SUM / 3.0f;
    } else {
      LINE[j] = MIDDLE_SUM / 3.0f;
    }
  }
  {
    VFilter7 FILTER;
    FILTER.PARTS.WORD = lbl_8037A978;
    FILTER.PARTS.HALF = lbl_8037A97C;
    FILTER.PARTS.BYTE = lbl_8037A97E;
    FILTER.BYTES[0] = NEIGHBOURS[2];
    FILTER.BYTES[1] = NEIGHBOURS[0];
    FILTER.BYTES[2] = LINE[1];
    FILTER.BYTES[3] = LINE[0];
    FILTER.BYTES[4] = LINE[2];
    FILTER.BYTES[5] = NEIGHBOURS[1];
    FILTER.BYTES[6] = NEIGHBOURS[3];
    GXSetCopyFilter(MODE->aa, MODE->sample_pattern, 1, FILTER.BYTES);
  }
}

void MovieKill(ThpPlayerProc *PROC) {
  THPPlayerStop();
  THPPlayerClose();
  THPPlayerQuit();
  PerfClearMovie();
  if (PROC->W.PATH != NULL) {
    ArenaFreeTagged(PROC->W.PATH);
    PROC->W.PATH = NULL;
  }
  if (PROC->W.BUFFER != NULL) {
    ArenaFree(PROC->W.BUFFER);
    PROC->W.BUFFER = NULL;
    PROC->W.BUFFER = NULL;
  }
  if (lbl_80376554 & DISPLAY_PROGRESSIVE) {
    GXRenderModeObj *MODE = (GXRenderModeObj *)DemoGetRenderMode();
    set_line_filter(MODE, lbl_8033A708.SCREEN_BRIGHTNESS, 1.0f);
  }
}

static inline u8 movie_is_over(ThpPlayerProc *PROC) {
  s32 OVER = 0;
  if (PROC->W.LOOPS == 0) {
    OVER = THPPlayerGetState() == THP_STATE_PLAYED;
  }
  return OVER;
}

void MovieDraw(ThpPlayerProc *PROC) {
  void *MODE = DemoGetRenderMode();
  PerfStartMovie();
  THPPlayerDrawCurrentFrame(MODE, PROC->W.X, PROC->W.Y, PROC->W.WIDTH, PROC->W.HEIGHT);
  THPPlayerDrawDone();
  PerfEndMovie();
  if (movie_is_over(PROC)) {
    ProcWake(PROC_OF(PROC));
  }
  if (THPPlayerGetState() == THP_STATE_ERROR) {
    ProcWake(PROC_OF(PROC));
  }
}

// opens the movie and starts it in the middle of the screen. with progressive scan the lines are blurred while it plays, since its
// picture is interlaced
void MovieInit(ThpPlayerProc *PROC) {
  GXRenderModeObj *MODE;
  if (lbl_80376554 & DISPLAY_PROGRESSIVE) {
    MODE = (GXRenderModeObj *)DemoGetRenderMode();
    set_line_filter(MODE, lbl_8033A708.SCREEN_BRIGHTNESS, 0.5f);
  }
  MODE = (GXRenderModeObj *)DemoGetRenderMode();
  THPPlayerInit(2);
  THPPlayerOpen(PROC->W.PATH, 0);
  THPPlayerGetVideoInfo(&PROC->W.WIDTH);
  THPPlayerGetAudioInfo(PROC->W.AUDIO_INFO);
  PROC->W.X = (u32)(MODE->fbWidth - PROC->W.WIDTH) >> 1;
  PROC->W.Y = (u32)(MODE->efbHeight - PROC->W.HEIGHT) >> 1;
  // a negative size comes from the other end of the heap
  PROC->W.BUFFER = (u8 *)ArenaAllocForFile(-THPPlayerCalcNeedMemory(), "", 0);
  THPPlayerSetBuffer(PROC->W.BUFFER);
  PROC->W.AUDIO_TRACK = 0;
  THPPlayerPrepare(PORT_CARD_START_FRAME(PROC->W.PATH), PROC->W.LOOPS != 0, PROC->W.AUDIO_TRACK);
  THPPlayerPlay();
}
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord MOVIE_SCRIPT[11] = {
  0x00002003, (ProcWord)"E_THPP",
  0x0002100A,
  0x00002004, (ProcWord)&MovieKill,
  0x0000200F, (ProcWord)&MovieInit,
  0x0000201A, (ProcWord)&MovieDraw,
  // MOVIE_LABEL_END
  0x00631001,
  0x00000000
};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord CHAPTER_NAME_SCRIPT[13] = {
  0x00002003, (ProcWord)"E_ChapterNamePlay",
  0x0002100A,
  0x00002004, (ProcWord)&ChapterNameKill,
  0x0000200F, (ProcWord)&ChapterNameInit,
  0x0000201A, (ProcWord)&ChapterNameWait,
  0x0000201A, (ProcWord)&ChapterNameDraw,
  0x00000000,
  0x00000000
};
#pragma pop
