#include "m2c/m2c_prelude.h"
#include "game/port_os_clock.h"
#include "game/debug/frame_times.h"
#include "game/debug/gpu_counts.h"
#include "game/system/game_flags.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/proto/system_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/debug_overlays.h"
#include "game/proto/debug_font.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// the windows that the debug menu can put over the game (main draws them): the times of the frame, the load of the 2d layer, the
// counters of the gpu, the sound channels and the safe area of a television

// the bars, each from one colour to a lighter one, and the texts
static const GXColor BAR_3D = {0x00, 0x64, 0xA0, 0xFF};
static const GXColor BAR_3D_END = {0x64, 0x96, 0xFF, 0xFF};
static const GXColor BAR_2D = {0x00, 0xA0, 0x00, 0xFF};
static const GXColor BAR_2D_END = {0x50, 0xFF, 0x50, 0xFF};
static const GXColor BAR_AFTER_2D = {0xA0, 0x00, 0x00, 0xFF};
static const GXColor BAR_AFTER_2D_END = {0xFF, 0x96, 0x96, 0xFF};
static const GXColor BAR_MOVIE = {0xA0, 0x00, 0x00, 0xFF};
static const GXColor BAR_MOVIE_END = {0xFF, 0x96, 0x96, 0xFF};
static const GXColor BAR_GAME = {0xA0, 0xA0, 0x00, 0xFF};
static const GXColor BAR_GAME_END = {0xFF, 0xFF, 0x96, 0xFF};
static const GXColor STREAMS_COLOR = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor SEQUENCES_COLOR = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor SAMPLES_COLOR = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor MUSIC_COLOR = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor EFFECTS_COLOR = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor AMBIENCE_COLOR = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor MUSIC_PLAYS_COLOR = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor MUSIC_COLOR_HELD = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor EFFECT_PLAYS_COLOR = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor EFFECT_COLOR_HELD = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor AMBIENCE_PLAYS_COLOR = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor AMBIENCE_COLOR_HELD = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor TIME_COLOR = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor PRIMITIVES_COLOR = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor STATES_COLOR = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor MEMORY_COLOR = {0xFF, 0xFF, 0xFF, 0xFF};
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "TIME %5.2f";
  P[5] = "PRIMS %4d";
  P[6] = "STATES %3d";
  P[7] = "MEM%7d";
  P[8] = "SS";
  P[9] = "SONG";
  P[10] = "EFX";
  P[11] = "BGM";
  P[12] = "SFX";
  P[13] = "ENV";
  P[14] = "T";
  P[15] = "E";
  P[16] = "%-20s%8d";
  P[17] = "CLIP_VTX";
  P[18] = "CLIP_CLKS";
  P[19] = "XF_WAIT_IN";
  P[20] = "XF_WAIT_OUT";
  P[21] = "XF_XFRM_CLKS";
  P[22] = "XF_LIT_CLKS";
  P[23] = "XF_BOT_CLKS";
  P[24] = "XF_REGLD_CLKS";
  P[25] = "XF_REFRD_CLKS";
  P[26] = "TRIANGLES";
  P[27] = "TRIANGLES_CULLED";
  P[28] = "TRIANGLES_SCISSORED";
  P[29] = "TEXELS";
  P[30] = "TX_IDLE";
  P[31] = "TX_REGS";
  P[32] = "TX_MEMSTALL";
  P[33] = "TC_MISS";
  P[34] = "VERTICES";
  P[35] = "FIFO_REQ";
  P[36] = "CALL_REQ";
  P[37] = "VC_MISS_REQ";
  P[38] = "CLOCKS";
  P[39] = "top_pixels_in";
  P[40] = "top_pixels_out";
  P[41] = "bot_pixels_in";
  P[42] = "bot_pixels_out";
  P[43] = "clr_pixels_in";
  P[44] = "copy_clks";
  P[45] = "CPU-3D:%5.2fms(%3d%%)";
  P[46] = "CPU-2D:%5.2fms(%3d%%)";
  P[47] = "Movie :%5.2fms(%3d%%)";
  P[48] = "Game  :%5.2fms(%3d%%)";
  P[49] = "Total :%5.2fms(%3d%%)";
  P[50] = "GPdone:%5.2fms(%3d%%)";
  P[51] = "User %d:%5.2fms(%3d%%)";
  P[52] = "UserCount %d = %d";
  P[53] = "%d:W%08X R%08X (%6d)";
}
// the first number of the pool, a function that is gone had it
static void tu_pool_number(f32 *F) { *F = 100.0f; }

/* tu file DebugDrawQueue2D */
#pragma push
#pragma force_active on

#ifdef PORT_GAME_SDK
int sprintf(char *, const char *, ...);
#endif

// the 2d layer: the milliseconds its queue took, its primitives, its states and its memory
void DebugDrawQueue2D(s32 X, s32 Y) {
  char TEXT[16];

  Gfx2DStateBegin();
  Gfx2DStateTransform(X, Y, 0.0f, 1.0f);
  Gfx2DStateTexture(NULL, 0x13);
  Gfx2DStateEnd();
  sprintf(TEXT, "TIME %5.2f", (f32)((FRAME_TIMES.QUEUE_TIME * 8) / ((GAME_OS_BUS_CLOCK / 4) / 125000)) / 1000.0f);
  DebugFontDrawLater(0, 0, TIME_COLOR, TEXT);
  sprintf(TEXT, "PRIMS %4d", FRAME_TIMES.PRIMITIVES);
  DebugFontDrawLater(0, 8, PRIMITIVES_COLOR, TEXT);
  sprintf(TEXT, "STATES %3d", FRAME_TIMES.STATES);
  DebugFontDrawLater(0, 16, STATES_COLOR, TEXT);
  sprintf(TEXT, "MEM%7d", FRAME_TIMES.QUEUE_BYTES);
  DebugFontDrawLater(0, 24, MEMORY_COLOR, TEXT);
}
#pragma pop

/* tu file DebugDrawSounds */
#pragma push
#pragma cplusplus on
#pragma force_active off
#pragma use_lmw_stmw on

#include "game/gxcolor.h"
#include "game/sound/sound_slots.h"

extern "C" {
#ifdef PORT_GAME_SDK
u32 strlen(const char *);
#endif
}

static inline s32 current_row(int INDEX) { return INDEX; }

static inline bool plays(Slot80339F08 *SLOT) {
  bool PLAYS = false;
  if ((SLOT->FLAGS & SLOT_USED) && SLOT->is_active()) {
    PLAYS = true;
  }
  return PLAYS;
}

// a square with a shadow, 8 pixels to a ROW
static inline void draw_box(s32 ROW, f32 X, f32 SHADOW_X, u8 R, u8 G, u8 B) {
  ROW *= 8;
  Gfx2DStateBegin();
  Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X, (f32)(ROW + 33), 5.0f, 5.0f);
  Gfx2DSetColor(R, G, B, 0xFF);
  Gfx2DEndDraw();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(SHADOW_X, (f32)(ROW + 32), 7.0f, 7.0f);
  Gfx2DSetColor(0, 0, 0, 0xFF);
  Gfx2DEndDraw();
}

// the name of a sound ends at its square
static inline void draw_name(s32 ROW, const GXColor *COLOR, Slot80339F08 *SLOT) {
  char *NAME = PORT_BPTR(char, SLOT->SOUND->NAME);
  u32 LENGTH = strlen(NAME);
  DebugFontDrawLater(256 - LENGTH * 8, ROW * 8 + 32, *COLOR, NAME);
}

// the squares of the slots on the left (music, effects, sounds of the map), those of the channels on the right, and lines that run from
// each slot that plays to its channel. the three loops over the slots do the same
#pragma always_inline on
static inline void draw_sounds(u8 (&STREAMS)[3], u8 (&SEQUENCES)[8], u8 (&SAMPLES)[40],
  s32 &MUSIC_TO_Y, s32 &EFFECT_TO_Y, s32 &AMBIENCE_TO_Y) {
  u8 *SEQUENCE;
  int MUSIC_STEP;
  Slot80339F08 *MUSIC_SLOT;
  s32 MUSIC_PART_Y;
  s32 MUSIC_PART_X;
  s32 MUSIC_FROM_Y;
  s32 MUSIC_PHASE;
  s32 MUSIC_SHADE;
  int MUSIC_PART;
  int EFFECT_STEP;
  Slot80339F08 *EFFECT_SLOT;
  s32 EFFECT_PART_Y;
  s32 EFFECT_PART_X;
  s32 EFFECT_FROM_Y;
  s32 EFFECT_PHASE;
  s32 EFFECT_SHADE;
  int EFFECT_PART;
  int AMBIENCE_STEP;
  Slot80339F08 *AMBIENCE_SLOT;
  s32 AMBIENCE_PART_Y;
  s32 AMBIENCE_PART_X;
  s32 AMBIENCE_FROM_Y;
  s32 AMBIENCE_PHASE;
  s32 AMBIENCE_SHADE;
  int AMBIENCE_PART;
  s32 MUSIC_LEFT;
  s32 EFFECT_LEFT;
  s32 AMBIENCE_LEFT;
  s32 MUSIC_STEP_LONG;
  u8 *STREAM;
  u8 *SAMPLE;
  int i;
  STREAM = STREAMS;
  SEQUENCE = SEQUENCES;
  SAMPLE = SAMPLES;
  STREAMS[0] = 0;
  STREAMS[1] = 0;
  STREAMS[2] = 0;
  SEQUENCES[0] = 0;
  SEQUENCES[1] = 0;
  SEQUENCES[2] = 0;
  SEQUENCES[3] = 0;
  SEQUENCES[4] = 0;
  SEQUENCES[5] = 0;
  SEQUENCES[6] = 0;
  SEQUENCES[7] = 0;
  for (i = 0; i < 40; i++) SAMPLES[i] = 0;
  Gfx2DStateBegin();
  Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0);
  Gfx2DStateEnd();
  i = 0;
  // i is set anew inside the loop, so the compiler keeps no second counter for ROW
  do {
    s32 ROW = i;
    MUSIC_SLOT = &BGM_SLOTS[(u8)i];
    if (plays(MUSIC_SLOT)) {
      u8 CHANNEL = MUSIC_SLOT->CHANNEL;
      u8 KIND = MUSIC_SLOT->SOUND->FLAGS & SOUND_KIND;
      switch (KIND) {
      case SOUND_STREAM: MUSIC_TO_Y = 0; break;
      case SOUND_SEQUENCE: MUSIC_TO_Y = 3; break;
      case SOUND_SAMPLE: MUSIC_TO_Y = 11; break;
      }
      s32 Y = ROW * 8;
      MUSIC_TO_Y += CHANNEL;
      MUSIC_TO_Y *= 8;
      MUSIC_TO_Y += 32;
      MUSIC_FROM_Y = Y + 35;
      {
        Gfx2DStateBegin();
        Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0);
        Gfx2DStateEnd();
        MUSIC_PHASE = 7 - (GameGetTicks() & 7);
        MUSIC_STEP_LONG = (MUSIC_TO_Y + 3 - MUSIC_FROM_Y) / 8;
        MUSIC_STEP = MUSIC_STEP_LONG;
        MUSIC_LEFT = 259;
        for (MUSIC_PART = 0, MUSIC_PART_X = 0, MUSIC_PART_Y = 0; MUSIC_PART < 8;
          MUSIC_PART++, MUSIC_PART_X += 6, MUSIC_PART_Y += MUSIC_STEP) {
          MUSIC_SHADE = ((MUSIC_PHASE + MUSIC_PART) & 7) << 5;
          f32 MUSIC_Y2, MUSIC_X2, MUSIC_Y1, MUSIC_X1;
          MUSIC_X1 = (f32)(MUSIC_PART_X + MUSIC_LEFT);
          MUSIC_X2 = (f32)((MUSIC_PART + 1) * 6 + MUSIC_LEFT);
          MUSIC_Y1 = (f32)(MUSIC_FROM_Y + MUSIC_PART_Y);
          MUSIC_Y2 = (f32)(MUSIC_FROM_Y + (MUSIC_PART + 1) * MUSIC_STEP);
          Gfx2DBeginDraw(4);
          Gfx2DSetCorners(MUSIC_X1, MUSIC_Y1, MUSIC_X2, MUSIC_Y2);
          Gfx2DSetColor(0xFF, MUSIC_SHADE, MUSIC_SHADE, 0xFF);
          Gfx2DEndDraw();
          Gfx2DBeginDraw(4);
          Gfx2DSetCorners(MUSIC_X1, 1.0f + MUSIC_Y1, MUSIC_X2, 1.0f + MUSIC_Y2);
          Gfx2DSetColor(0xFF, MUSIC_SHADE, MUSIC_SHADE, 0xFF);
          Gfx2DEndDraw();
        }
      }
      draw_box(ROW, 257.0f, 256.0f, 0xFF, 0xFF, 0xFF);
      draw_name(ROW, &MUSIC_PLAYS_COLOR, MUSIC_SLOT);
      s32 SAVED = i;
      switch (KIND) {
      case SOUND_SAMPLE: i = CHANNEL; SAMPLES[i] = 1; break;
      case SOUND_STREAM: i = CHANNEL; STREAMS[i] = 1; break;
      case SOUND_SEQUENCE: i = CHANNEL; SEQUENCES[i] = 1; break;
      }
      i = SAVED;
    } else {
      if (MUSIC_SLOT->FLAGS & SLOT_USED) {
        draw_name(ROW, &MUSIC_COLOR_HELD, MUSIC_SLOT);
        draw_box(ROW, 257.0f, 256.0f, 0xFF, 0xFF, 0xFF);
      } else {
        draw_box(ROW, 257.0f, 256.0f, 0xC0, 0xA0, 0x40);
      }
    }
  } while (++i < MUSIC_SLOTS);
  for (i = 0; i < EFFECT_SLOTS; i++) {
    s32 ROW = i + 14;
    EFFECT_SLOT = &SFX_SLOTS[(u8)i];
    if (plays(EFFECT_SLOT)) {
      u8 CHANNEL = EFFECT_SLOT->CHANNEL;
      u8 KIND = EFFECT_SLOT->SOUND->FLAGS & SOUND_KIND;
      switch (KIND) {
      case SOUND_STREAM: EFFECT_TO_Y = 0; break;
      case SOUND_SEQUENCE: EFFECT_TO_Y = 3; break;
      case SOUND_SAMPLE: EFFECT_TO_Y = 11; break;
      }
      s32 Y = ROW * 8;
      EFFECT_TO_Y += CHANNEL;
      EFFECT_TO_Y *= 8;
      EFFECT_TO_Y += 32;
      EFFECT_FROM_Y = Y + 35;
      {
        Gfx2DStateBegin();
        Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0);
        Gfx2DStateEnd();
        EFFECT_PHASE = 7 - (GameGetTicks() & 7);
        EFFECT_STEP = (EFFECT_TO_Y + 3 - EFFECT_FROM_Y) / 8;
        EFFECT_LEFT = 259;
        for (EFFECT_PART = 0, EFFECT_PART_X = 0, EFFECT_PART_Y = 0; EFFECT_PART < 8;
          EFFECT_PART++, EFFECT_PART_X += 6, EFFECT_PART_Y += EFFECT_STEP) {
          EFFECT_SHADE = ((EFFECT_PHASE + EFFECT_PART) & 7) << 5;
          f32 EFFECT_X1, EFFECT_Y1, EFFECT_X2, EFFECT_Y2;
          EFFECT_X1 = (f32)(EFFECT_PART_X + EFFECT_LEFT);
          EFFECT_X2 = (f32)((EFFECT_PART + 1) * 6 + EFFECT_LEFT);
          EFFECT_Y1 = (f32)(EFFECT_FROM_Y + EFFECT_PART_Y);
          EFFECT_Y2 = (f32)(EFFECT_FROM_Y + (EFFECT_PART + 1) * EFFECT_STEP);
          Gfx2DBeginDraw(4);
          Gfx2DSetCorners(EFFECT_X1, EFFECT_Y1, EFFECT_X2, EFFECT_Y2);
          Gfx2DSetColor(0xFF, EFFECT_SHADE, EFFECT_SHADE, 0xFF);
          Gfx2DEndDraw();
          Gfx2DBeginDraw(4);
          Gfx2DSetCorners(EFFECT_X1, 1.0f + EFFECT_Y1, EFFECT_X2, 1.0f + EFFECT_Y2);
          Gfx2DSetColor(0xFF, EFFECT_SHADE, EFFECT_SHADE, 0xFF);
          Gfx2DEndDraw();
        }
      }
      draw_box(ROW, 257.0f, 256.0f, 0xFF, 0xFF, 0xFF);
      draw_name(ROW, &EFFECT_PLAYS_COLOR, EFFECT_SLOT);
      switch (KIND) {
      case SOUND_SAMPLE: SAMPLES[CHANNEL] = 1; break;
      case SOUND_STREAM: STREAMS[CHANNEL] = 1; break;
      case SOUND_SEQUENCE: SEQUENCES[CHANNEL] = 1; break;
      }
    } else {
      if (EFFECT_SLOT->FLAGS & SLOT_USED) {
        draw_box(ROW, 257.0f, 256.0f, 0xFF, 0xFF, 0xFF);
        draw_name(ROW, &EFFECT_COLOR_HELD, EFFECT_SLOT);
      } else {
        draw_box(ROW, 257.0f, 256.0f, 0x40, 0x80, 0xC0);
      }
    }
  }
  for (i = 0; i < AMBIENCE_SLOTS; i++) {
    s32 ROW = i + 4;
    AMBIENCE_SLOT = &ENV_SLOTS[(u8)i];
    if (plays(AMBIENCE_SLOT)) {
      u8 CHANNEL = AMBIENCE_SLOT->CHANNEL;
      u8 KIND = AMBIENCE_SLOT->SOUND->FLAGS & SOUND_KIND;
      switch (KIND) {
      case SOUND_STREAM: AMBIENCE_TO_Y = 0; break;
      case SOUND_SEQUENCE: AMBIENCE_TO_Y = 3; break;
      case SOUND_SAMPLE: AMBIENCE_TO_Y = 11; break;
      }
      s32 Y = ROW * 8;
      AMBIENCE_TO_Y += CHANNEL;
      AMBIENCE_TO_Y *= 8;
      AMBIENCE_TO_Y += 32;
      AMBIENCE_FROM_Y = Y + 35;
      {
        Gfx2DStateBegin();
        Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0);
        Gfx2DStateEnd();
        AMBIENCE_PHASE = 7 - (GameGetTicks() & 7);
        AMBIENCE_STEP = (AMBIENCE_TO_Y + 3 - AMBIENCE_FROM_Y) / 8;
        AMBIENCE_LEFT = 259;
        for (AMBIENCE_PART = 0, AMBIENCE_PART_X = 0, AMBIENCE_PART_Y = 0; AMBIENCE_PART < 8;
          AMBIENCE_PART++, AMBIENCE_PART_X += 6, AMBIENCE_PART_Y += AMBIENCE_STEP) {
          AMBIENCE_SHADE = ((AMBIENCE_PHASE + AMBIENCE_PART) & 7) << 5;
          f32 AMBIENCE_Y2, AMBIENCE_X2, AMBIENCE_Y1, AMBIENCE_X1;
          AMBIENCE_X1 = (f32)(AMBIENCE_PART_X + AMBIENCE_LEFT);
          AMBIENCE_X2 = (f32)((AMBIENCE_PART + 1) * 6 + AMBIENCE_LEFT);
          AMBIENCE_Y1 = (f32)(AMBIENCE_FROM_Y + AMBIENCE_PART_Y);
          AMBIENCE_Y2 = (f32)(AMBIENCE_FROM_Y + (AMBIENCE_PART + 1) * AMBIENCE_STEP);
          Gfx2DBeginDraw(4);
          Gfx2DSetCorners(AMBIENCE_X1, AMBIENCE_Y1, AMBIENCE_X2, AMBIENCE_Y2);
          Gfx2DSetColor(0xFF, AMBIENCE_SHADE, AMBIENCE_SHADE, 0xFF);
          Gfx2DEndDraw();
          Gfx2DBeginDraw(4);
          Gfx2DSetCorners(AMBIENCE_X1, 1.0f + AMBIENCE_Y1, AMBIENCE_X2, 1.0f + AMBIENCE_Y2);
          Gfx2DSetColor(0xFF, AMBIENCE_SHADE, AMBIENCE_SHADE, 0xFF);
          Gfx2DEndDraw();
        }
      }
      draw_box(ROW, 257.0f, 256.0f, 0xFF, 0xFF, 0xFF);
      draw_name(ROW, &AMBIENCE_PLAYS_COLOR, AMBIENCE_SLOT);
      switch (KIND) {
      case SOUND_SAMPLE: SAMPLES[CHANNEL] = 1; break;
      case SOUND_STREAM: STREAMS[CHANNEL] = 1; break;
      case SOUND_SEQUENCE: SEQUENCES[CHANNEL] = 1; break;
      }
    } else {
      if (AMBIENCE_SLOT->FLAGS & SLOT_USED) {
        draw_box(ROW, 257.0f, 256.0f, 0xFF, 0xFF, 0xFF);
        draw_name(ROW, &AMBIENCE_COLOR_HELD, AMBIENCE_SLOT);
      } else {
        draw_box(ROW, 257.0f, 256.0f, 0xC8, 0x0A, 0x0A);
      }
    }
  }
  i = 0;
  do {
    s32 ROW = current_row(i);
    if (*STREAM) {
      i = 0xFF;
      draw_box(ROW, 305.0f, 304.0f, i, i, i);
    } else {
      i = 0x80;
      draw_box(ROW, 305.0f, 304.0f, 0xC8, i, i);
    }
    i = ROW;
    STREAM++;
  } while (++i < 3);
  for (i = 0; i < 8; i++, SEQUENCE++) {
    s32 ROW = i + 3;
    if (*SEQUENCE) draw_box(ROW, 305.0f, 304.0f, 0xFF, 0xFF, 0xFF);
    else draw_box(i + 3, 305.0f, 304.0f, 0x80, 0xC0, 0x80);
  }
  for (i = 0; i < 40; i++, SAMPLE++) {
    s32 ROW = i + 11;
    if (*SAMPLE) draw_box(ROW, 305.0f, 304.0f, 0xFF, 0xFF, 0xFF);
    else draw_box(ROW, 305.0f, 304.0f, 0x80, 0x80, 0xFF);
  }
}

#pragma force_active on
extern "C" void DebugDrawSounds(s32 X, s32 Y) {
  u8 STREAMS[3];
  u8 SEQUENCES[8];
  u8 SAMPLES[40];
  s32 MUSIC_TO_Y;
  s32 EFFECT_TO_Y;
  s32 AMBIENCE_TO_Y;
  Gfx2DStateBegin();
  Gfx2DStateTransform((f32)X, (f32)Y, 0.0f, 1.0f);
  Gfx2DStateEnd();
  DebugFontDrawLater(314, 32, STREAMS_COLOR, "SS");
  DebugFontDrawLater(314, 56, SEQUENCES_COLOR, "SONG");
  DebugFontDrawLater(314, 120, SAMPLES_COLOR, "EFX");
  DebugFontDrawLater(266, 32, MUSIC_COLOR, "BGM");
  DebugFontDrawLater(266, 144, EFFECTS_COLOR, "SFX");
  DebugFontDrawLater(266, 64, AMBIENCE_COLOR, "ENV");
  draw_sounds(STREAMS, SEQUENCES, SAMPLES, MUSIC_TO_Y, EFFECT_TO_Y, AMBIENCE_TO_Y);
}
#pragma pop

/* tu file DebugDrawSafeFrame */
#pragma push
static inline void draw_line(f32 X1, f32 Y1, f32 X2, f32 Y2) {
  Gfx2DBeginDraw(4);
  Gfx2DSetCorners(X1, Y1, X2, Y2);
  Gfx2DEndDraw();
}

#pragma force_active on
// the edge of what a television is sure to show, with two small crosses in the middle, and letters for two of the game's switches
void DebugDrawSafeFrame(void) {
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 0.0f, 1.0f);
  Gfx2DStateTexture(NULL, 0);
  Gfx2DStateEnd();
  draw_line(16.0f, 46.0f, 592.0f, 46.0f);
  draw_line(592.0f, 46.0f, 592.0f, 434.0f);
  draw_line(592.0f, 434.0f, 16.0f, 434.0f);
  draw_line(16.0f, 46.0f, 16.0f, 434.0f);
  draw_line(300.0f, 240.0f, 307.0f, 240.0f);
  draw_line(304.0f, 236.0f, 304.0f, 243.0f);
  draw_line(317.0f, 240.0f, 322.0f, 240.0f);
  draw_line(320.0f, 237.0f, 320.0f, 242.0f);
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 3);
  Gfx2DStateEnd();
  if (lbl_803753B0 & 2) {
    Gfx2DBeginDraw(7);
    Gfx2DSetTextPosition(16.0f, 46.0f);
    Gfx2DSetText("T");
    Gfx2DEndDraw();
  }
  if (lbl_803753B0 & 1) {
    Gfx2DBeginDraw(7);
    Gfx2DSetTextPosition(32.0f, 46.0f);
    Gfx2DSetText("E");
    Gfx2DEndDraw();
  }
}
#pragma pop

/* tu file DebugDrawGpuCounters */
#pragma push
#pragma force_active on
static inline void draw_count(f32 Y, const char *NAME, s32 COUNT) {
  char TEXT[32];
  sprintf(TEXT, "%-20s%8d", NAME, COUNT);
  Gfx2DBeginDraw(10);
  Gfx2DSetTextPosition(0.0f, Y);
  Gfx2DSetText(TEXT);
  Gfx2DEndDraw();
}

#pragma opt_common_subs off
// the counters of the gpu
void DebugDrawGpuCounters(s32 X, s32 Y) {
  Gfx2DStateBegin();
  Gfx2DStateTransform(X, Y, 0.0f, 1.0f);
  Gfx2DStateTexture(NULL, 0x23);
  Gfx2DStateEnd();
  draw_count(0.0f, "CLIP_VTX", GPU_COUNTS.COUNTS0[0]);
  draw_count(8.0f, "CLIP_CLKS", GPU_COUNTS.COUNTS0[1]);
  draw_count(16.0f, "XF_WAIT_IN", GPU_COUNTS.COUNTS0[2]);
  draw_count(24.0f, "XF_WAIT_OUT", GPU_COUNTS.COUNTS0[3]);
  draw_count(32.0f, "XF_XFRM_CLKS", GPU_COUNTS.COUNTS0[4]);
  draw_count(40.0f, "XF_LIT_CLKS", GPU_COUNTS.COUNTS0[5]);
  draw_count(48.0f, "XF_BOT_CLKS", GPU_COUNTS.COUNTS0[6]);
  draw_count(56.0f, "XF_REGLD_CLKS", GPU_COUNTS.COUNTS0[7]);
  draw_count(64.0f, "XF_REFRD_CLKS", GPU_COUNTS.COUNTS0[8]);
  draw_count(72.0f, "TRIANGLES", GPU_COUNTS.COUNTS0[9]);
  draw_count(80.0f, "TRIANGLES_CULLED", GPU_COUNTS.COUNTS0[10]);
  draw_count(88.0f, "TRIANGLES_SCISSORED", GPU_COUNTS.COUNTS0[11]);
  draw_count(96.0f, "TEXELS", GPU_COUNTS.COUNTS1[0]);
  draw_count(104.0f, "TX_IDLE", GPU_COUNTS.COUNTS1[1]);
  draw_count(112.0f, "TX_REGS", GPU_COUNTS.COUNTS1[2]);
  draw_count(120.0f, "TX_MEMSTALL", GPU_COUNTS.COUNTS1[3]);
  draw_count(128.0f, "TC_MISS", GPU_COUNTS.COUNTS1[4]);
  draw_count(136.0f, "VERTICES", GPU_COUNTS.COUNTS1[5]);
  draw_count(144.0f, "FIFO_REQ", GPU_COUNTS.COUNTS1[6]);
  draw_count(152.0f, "CALL_REQ", GPU_COUNTS.COUNTS1[7]);
  draw_count(160.0f, "VC_MISS_REQ", GPU_COUNTS.COUNTS1[8]);
  draw_count(168.0f, "CLOCKS", GPU_COUNTS.COUNTS1[9]);
  draw_count(176.0f, "top_pixels_in", GPU_COUNTS.PIXELS[0]);
  draw_count(184.0f, "top_pixels_out", GPU_COUNTS.PIXELS[1]);
  draw_count(192.0f, "bot_pixels_in", GPU_COUNTS.PIXELS[2]);
  draw_count(200.0f, "bot_pixels_out", GPU_COUNTS.PIXELS[3]);
  draw_count(208.0f, "clr_pixels_in", GPU_COUNTS.PIXELS[4]);
  draw_count(216.0f, "copy_clks", GPU_COUNTS.PIXELS[5]);
  GPU_COUNTS.FIFO_START_BEFORE = GPU_COUNTS.FIFO_START;
}
#pragma pop

/* tu file DebugDrawTimes */
#pragma push
#pragma force_active on
#pragma use_lmw_stmw on

#ifndef PORT_AURORA
#define OS_BUS_CLOCK (GAME_OS_BUS_CLOCK)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSTicksToMicroseconds(ticks) (((ticks) * 8) / (OS_TIMER_CLOCK / 125000))
#endif

// a sixtieth of a second in microseconds, 250 pixels wide in the bars
#define FRAME_TIME 16666.666f
#define FRAME_WIDTH 250.0f

// draws a part of the bar and returns how wide it is
static inline f32 draw_bar(f32 X, u32 TICKS, GXColor COLOR, GXColor END_COLOR) {
  f32 WIDTH = FRAME_WIDTH * ((f32)OSTicksToMicroseconds(TICKS) / FRAME_TIME);
  Gfx2DBeginDraw(3);
  Gfx2DSetRect(X, 0.0f, WIDTH, 8.0f);
  Gfx2DSetOtherCorners();
  Gfx2DSetCornerColors(COLOR, COLOR, END_COLOR, END_COLOR);
  Gfx2DEndDraw();
  return WIDTH;
}

#pragma opt_loop_invariants off
// the times of the frame, as one bar and as numbers
void DebugDrawTimes(s32 X, s32 Y) {
  char TEXT[0x40];
  f32 WIDTH;
  f32 END;
  f32 START;
  f32 END_3;
  s32 i;
  s32 j;
  u32 TIME;

  Gfx2DStateBegin();
  Gfx2DStateTransform(X, Y + 40, 0.0f, 1.0f);
  Gfx2DStateTexture(NULL, 0x10);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(4);
  Gfx2DSetCorners(0.0f, 8.0f, 250.0f, 8.0f);
  Gfx2DEndDraw();
  Gfx2DBeginDraw(4);
  Gfx2DSetCorners(0.0f, 0.0f, 0.0f, 10.0f);
  Gfx2DEndDraw();
  START = 0.0f;
  WIDTH = draw_bar(START, FRAME_TIMES.DRAW_3D, BAR_3D, BAR_3D_END);
  END = START + WIDTH;
  WIDTH = draw_bar(END, FRAME_TIMES.DRAW_2D, BAR_2D, BAR_2D_END);
  END = END + WIDTH;
  WIDTH = draw_bar(END, FRAME_TIMES.AFTER_2D, BAR_AFTER_2D, BAR_AFTER_2D_END);
  END_3 = END + WIDTH;
  WIDTH = draw_bar(END_3, FRAME_TIMES.MOVIE, BAR_MOVIE, BAR_MOVIE_END);
  draw_bar(END_3 + WIDTH, FRAME_TIMES.GAME, BAR_GAME, BAR_GAME_END);
  // the gpu below them
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(0.0f, 8.0f, FRAME_WIDTH * ((f32)OSTicksToMicroseconds(FRAME_TIMES.GPU_DONE) / FRAME_TIME), 2.0f);
  Gfx2DSetColor(0xFF, 0xA0, 0xFF, 0xFF);
  Gfx2DEndDraw();

  Gfx2DStateBegin();
  Gfx2DStateTransform(X, Y, 0.0f, 1.0f);
  Gfx2DStateTexture(NULL, 0x23);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(10);
  Gfx2DSetTextPosition(0.0f, 0.0f);
  TIME = OSTicksToMicroseconds(FRAME_TIMES.DRAW_3D);
  sprintf(TEXT, "CPU-3D:%5.2fms(%3d%%)", TIME / 1000.0f, (s32)(100.0f * (TIME / FRAME_TIME)));
  Gfx2DSetColor(0x80, 0xC8, 0xFF, 0xFF);
  Gfx2DSetText(TEXT);
  Gfx2DEndDraw();
  Gfx2DBeginDraw(10);
  Gfx2DSetTextPosition(0.0f, 8.0f);
  TIME = OSTicksToMicroseconds(FRAME_TIMES.DRAW_2D);
  sprintf(TEXT, "CPU-2D:%5.2fms(%3d%%)", TIME / 1000.0f, (s32)(100.0f * (TIME / FRAME_TIME)));
  Gfx2DSetColor(0xA0, 0xFF, 0xA0, 0xFF);
  Gfx2DSetText(TEXT);
  Gfx2DEndDraw();
  if ((f32)FRAME_TIMES.MOVIE > 0.009f) {
    Gfx2DBeginDraw(10);
    Gfx2DSetTextPosition(0.0f, -8.0f);
    TIME = OSTicksToMicroseconds(FRAME_TIMES.MOVIE);
    sprintf(TEXT, "Movie :%5.2fms(%3d%%)", TIME / 1000.0f, (s32)(100.0f * (TIME / FRAME_TIME)));
    Gfx2DSetColor(0xFF, 0xA0, 0xA0, 0xFF);
    Gfx2DSetText(TEXT);
    Gfx2DEndDraw();
  }
  Gfx2DBeginDraw(10);
  Gfx2DSetTextPosition(0.0f, 16.0f);
  TIME = OSTicksToMicroseconds(FRAME_TIMES.GAME);
  sprintf(TEXT, "Game  :%5.2fms(%3d%%)", TIME / 1000.0f, (s32)(100.0f * (TIME / FRAME_TIME)));
  Gfx2DSetColor(0xFF, 0xFF, 0x80, 0xFF);
  Gfx2DSetText(TEXT);
  Gfx2DEndDraw();
  Gfx2DBeginDraw(10);
  Gfx2DSetTextPosition(0.0f, 24.0f);
  TIME = OSTicksToMicroseconds(FRAME_TIMES.TOTAL);
  sprintf(TEXT, "Total :%5.2fms(%3d%%)", TIME / 1000.0f, (s32)(100.0f * (TIME / FRAME_TIME)));
  Gfx2DSetText(TEXT);
  Gfx2DEndDraw();
  Gfx2DBeginDraw(10);
  Gfx2DSetTextPosition(0.0f, 32.0f);
  TIME = OSTicksToMicroseconds(FRAME_TIMES.GPU_DONE);
  sprintf(TEXT, "GPdone:%5.2fms(%3d%%)", TIME / 1000.0f, (s32)(100.0f * (TIME / FRAME_TIME)));
  Gfx2DSetColor(0xFF, 0xB4, 0xFF, 0xFF);
  Gfx2DSetText(TEXT);
  Gfx2DEndDraw();
  for (i = 0; i < 8; i++) {
    if (FRAME_TIMES.USER[i] != 0) {
      Gfx2DStateBegin();
      Gfx2DStateTransform(X, Y, 0.0f, 1.0f);
      Gfx2DStateEnd();
      Gfx2DBeginDraw(10);
      Gfx2DSetTextPosition(0.0f, -12 - i * 8);
      TIME = OSTicksToMicroseconds(FRAME_TIMES.USER[i]);
      sprintf(TEXT, "User %d:%5.2fms(%3d%%)", i, TIME / 1000.0f, (s32)(100.0f * (TIME / FRAME_TIME)));
      Gfx2DSetText(TEXT);
      Gfx2DEndDraw();
    }
  }
  for (j = 0; j < 4; j++) {
    if (FRAME_TIMES.USER_COUNT[j] != 0) {
      Gfx2DStateBegin();
      Gfx2DStateTransform(X, Y, 0.0f, 1.0f);
      Gfx2DStateEnd();
      Gfx2DBeginDraw(10);
      Gfx2DSetTextPosition(0.0f, -12 - j * 8);
      sprintf(TEXT, "UserCount %d = %d", j, FRAME_TIMES.USER_COUNT[j]);
      Gfx2DSetText(TEXT);
      Gfx2DEndDraw();
    }
  }
}
#pragma pop
