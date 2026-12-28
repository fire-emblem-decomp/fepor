#include "m2c/m2c_prelude.h"
#include "game/event/face_ids.h"
// a member of TalkDialogWork has this name
#undef FACES
#include "game/event/talk_dialog.h"
#include "game/event/talk_step.h"
#include "game/port_options.h"
#include "game/gfx/fade_modes.h"
#include "game/event/talk_text_scripts.h"
#include "game/map/game_state.h"
#include "game/event/talk_strings.h"
#include "game/event/talk_away_work.h"
#include "game/event/talk_load_face_work.h"
#include "game/map/mind_record.h"
#include "game/system/pad_record.h"
#include "game/event/talk_face_places.h"
#include "game/event/talk_name_buffer.h"
#include "game/system/game_flags.h"
#include "game/event/talk_state.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/map_functions.h"
#include "game/proto/event_functions.h"
#include "game/proto/proc.h"
#ifndef __MWERKS__
#include "game/proto/text_draw.h"
#endif
#include "game/proto/unit_stats.h"
#include "game/proto/file_cache.h"
#include "game/proto/fade.h"
#include "game/proto/talk_text.h"
#include "game/proto/talk_face_name.h"
#include "game/proto/talk_window.h"
#include "game/proto/sound_manager.h"
#pragma force_active off

#ifdef PORT_GAME_SDK
int strcmp(const char *LEFT, const char *RIGHT);
char *strcpy(char *DEST, const char *SOURCE);
char *strcat(char *DEST, const char *SOURCE);
char *strncpy(char *DEST, const char *SOURCE, u32 LENGTH);
u32 VIGetRetraceCount(void);
#endif
#ifdef __MWERKS__
s32 TextCodeLength(s8 *TEXT);
s32 TextNextLetterWidth(s8 **TEXT, s32 SIZE, f32 SCALE);
#endif
s8 *FontNextLetter(s8 *TEXT);
s32 TalkSayNext(void *TALK);
void TalkWindowSetPlace(char *NAME, s32 X, s32 Y, s32 WIDTH);
extern const f32 lbl_803785E0;
// the retrace a letter last made a sound at, and whether that is set
extern u32 TALK_SOUND_TIME;
extern s8 TALK_SOUND_TIME_SET;

#define FACE_FOLDER POOL_STRING8027DF90(0x2F, lbl_8027DFB8 + 0x7) // "face/"
#define FACE_ID POOL_STRING8027DF90(0x6F, lbl_8027DFB8 + 0x47) // "FID_"
#define FACE_ME POOL_STRING8027DF90(0x90, lbl_8027DFB8 + 0x68) // "FID_ME"
#define FACE_ME_LARGE POOL_STRING8027DF90(0x97, lbl_8027DFB8 + 0x6f) // "FID_LME"
#define FACE_IKE POOL_STRING8027DF90(0x9F, lbl_8027DFB8 + 0x77) // "FID_IKE"
#define PERSON_IKE POOL_STRING8027DF90(0xA7, lbl_8027DFB8 + 0x7f) // "PID_IKE"
#define FACE_IKE_LARGE POOL_STRING8027DF90(0xAF, lbl_8027DFB8 + 0x87) // "FID_L_IKE"
#define FACE_VOKE POOL_STRING8027DF90(0xB9, lbl_8027DFB8 + 0x91) // "FID_VOKE"
#define PERSON_VOKE POOL_STRING8027DF90(0xC2, lbl_8027DFB8 + 0x9a) // "PID_VOKE"
#define FACE_VOKE_LARGE POOL_STRING8027DF90(0xCB, lbl_8027DFB8 + 0xa3) // "FID_L_VOKE"
// the frames of the windows at the four places
#define FRAME_UP POOL_STRING8027DF90(0xD6, lbl_8027DFB8 + 0xae) // "RID_TW_U"
#define FRAME_DOWN POOL_STRING8027DF90(0xDF, lbl_8027DFB8 + 0xb7) // "RID_TW_D"
#define FRAME_LEFT POOL_STRING8027DF90(0xE8, lbl_8027DFB8 + 0xc0) // "RID_TW_L"
#define FRAME_RIGHT POOL_STRING8027DF90(0xF1, lbl_8027DFB8 + 0xc9) // "RID_TW_R"
#define LETTER_SOUND_1 POOL_STRING8027DF90(0xFA, lbl_8027DFB8 + 0xd2) // "SFX_SYS_MSG1"
#define LETTER_SOUND_2 POOL_STRING8027DF90(0x107, lbl_8027DFB8 + 0xdf) // "SFX_SYS_MSG2"
#define LETTER_SOUND_3 POOL_STRING8027DF90(0x114, lbl_8027DFB8 + 0xec) // "SFX_SYS_MSG3"
#define LETTER_SOUND_4 POOL_STRING8027DF90(0x121, lbl_8027DFB8 + 0xf9) // "SFX_SYS_MSG4"

// all letters of a page in one tick
#define WHOLE_PAGE 0xFFFF

void TalkSayLetters(TalkDialogProc *TALK);
s32 TalkMeasureText(s8 *TEXT, s32 PLACE);

#pragma force_active on

static inline s8 face_index(TalkDialogProc *TALK, s32 PLACE) {
  s32 i;
  if (PLACE < 0) return -1;
  for (i = 0; i < TALK_PLACES; i++) {
    if (TALK->W.FACES[i] && TALK->W.FACES[i]->W.PLACE == PLACE) return i;
  }
  return -1;
}

static inline FaceProc *face_at(TalkDialogProc *TALK, s32 PLACE) {
  s8 INDEX = face_index(TALK, PLACE);
  if (INDEX < 0) return NULL;
  return TALK->W.FACES[INDEX];
}

// reads the name in a code, which ends with |
static inline void read_name(char *TO, char **TEXT) {
  while (**TEXT != '|') {
    *TO++ = *(*TEXT)++;
  }
  *TO = 0;
  (*TEXT)++;
}

// reads what follows $F, one letter: a digit for the place that speaks, or something for the face there. what can be said about the
// mouth and the eyes before the face is there is kept for it (FACE_FLAGS)
s32 TalkReadFaceCode(TalkDialogProc *TALK, char **TEXT) {
  s32 PLACE;
  s8 SPEAKER;
  FaceProc *FACE;
  s32 CODE;
  s8 INDEX;

  SPEAKER = TALK->W.SPEAKER;
  PLACE = SPEAKER;
  FACE = face_at(TALK, PLACE);
  CODE = (s8)**TEXT;

  if (CODE >= '0' && CODE <= '9') {
    CODE = CODE - '0';
    if (PLACE != CODE) {
      TALK->W.LAST_SPEAKER = SPEAKER;
      TALK->W.SPEAKER = CODE;
      FaceNameClose();
    }
    (*TEXT)++;
    return TALK_STEP_CODE;
  }
  switch (*(*TEXT)++) {
  // $FCname|: a face comes. the one that is there goes first, then the code is read again
  case 'C':
    if (speaker_face(TALK) != NULL) {
      *TEXT -= 2;
    } else {
      read_name(lbl_80339E24, TEXT);
      TalkAddFace(TALK, TalkFileNameJoin(FACE_ID, lbl_80339E24, NULL));
      return TALK_STEP_WAIT;
    }
  // $FD: it goes
  case 'D':
    INDEX = speaker_index(TALK);
    if (!(lbl_803753B0 & EVENT_SILENT)) {
      FaceFadeOutAndEnd(TALK->W.FACES[INDEX], TALK);
      FaceNameClose();
    } else {
      FaceClose(TALK->W.FACES[INDEX]);
    }
    TALK->W.FACES[INDEX] = NULL;
    TALK->W.SPEAKER = -1;
    return TALK_STEP_WAIT;
  // $FS and $FA: the plain mouth and the strong one
  case 'S':
    if (FACE) {
      FACE->W.FLAGS &= ~(FACE_MOUTH_OF_DATA | FACE_STRONG_MOUTH);
    } else {
      TALK->W.FACE_FLAGS &= ~(FACE_MOUTH_OF_DATA | FACE_STRONG_MOUTH);
    }
    return TALK_STEP_CODE;
  case 'A':
    if (FACE) {
      FACE->W.FLAGS &= ~(FACE_MOUTH_OF_DATA | FACE_STRONG_MOUTH);
      FACE->W.FLAGS |= FACE_STRONG_MOUTH;
    } else {
      TALK->W.FACE_FLAGS &= ~(FACE_MOUTH_OF_DATA | FACE_STRONG_MOUTH);
      TALK->W.FACE_FLAGS |= FACE_STRONG_MOUTH;
    }
    return TALK_STEP_CODE;
  // $Ff, $Fs and $Fd: how often it blinks
  case 'f':
    FaceSetEyes(speaker_face(TALK), BLINK_OFTEN, -1);
    return TALK_STEP_CODE;
  case 's':
    FaceSetEyes(speaker_face(TALK), BLINK_NORMAL, -1);
    return TALK_STEP_CODE;
  case 'd':
    FaceSetEyes(speaker_face(TALK), BLINK_NORMAL, EYES_WAIT);
    return TALK_STEP_CODE;
  // $Fc, $Fh and $Fo: the eyes stay closed, half open or open
  case 'c':
    if (FACE) {
      FaceSetEyes(speaker_face(TALK), -1, EYES_HOLD_CLOSED);
    } else {
      TALK->W.FACE_FLAGS |= FACE_EYES_CLOSED;
    }
    return TALK_STEP_CODE;
  case 'h':
    if (FACE) {
      FaceSetEyes(speaker_face(TALK), -1, EYES_HOLD_HALF_OPEN);
    } else {
      TALK->W.FACE_FLAGS |= FACE_EYES_HALF_OPEN;
    }
    return TALK_STEP_CODE;
  case 'o':
    if (FACE) {
      FaceSetEyes(speaker_face(TALK), BLINK_NEVER, EYES_HOLD_OPEN);
    } else {
      TALK->W.FACE_FLAGS |= FACE_EYES_HELD;
    }
    return TALK_STEP_CODE;
  }
  return TALK_STEP_WAIT;
}

// FID_L_ and a name: the large picture of a face
static inline u8 is_large(const char *KEY) {
  u8 LARGE = 0;
  if ((s8)KEY[3] == (s8)KEY[5] && (s32)KEY[4] == 'L') {
    LARGE = 1;
  }
  return LARGE;
}

static inline void set_speaker(TalkDialogProc *TALK, s8 PLACE) {
  if ((s8)TALK->W.SPEAKER_U != PLACE) {
    TALK->W.LAST_SPEAKER_U = TALK->W.SPEAKER_U;
    TALK->W.SPEAKER = PLACE;
    FaceNameClose();
  }
}

// here the original knew the place as a byte without a sign
#ifdef __MWERKS__
#define SET_PLACE(FACE, PLACE) (*(void (*)(void *, u8))&FaceSetPlace)(FACE, PLACE)
#else
#define SET_PLACE(FACE, PLACE) FaceSetPlace(FACE, (s8)(PLACE))
#endif

static inline void open_face(TalkDialogProc *TALK, char *KEY) {
  s32 i;

  for (i = 0; i < TALK_PLACES; i++) {
    if (TALK->W.FACES[i] == NULL) {
      if (lbl_803753B0 & EVENT_SILENT) {
        TALK->W.FACE_FLAGS = FACE_STILL | FACE_MOUTH_CLOSED;
      }
      if (!is_large(PORT_BPTR(char, ((SpriteInfo *)FaceGetData(KEY))->ID))) {
        TALK->W.FACE_FLAGS |= FACE_CUT_OFF;
      }
      TALK->W.FACES[i] = (FaceProc *)FaceOpen(KEY, 0, 0, TALK->W.FACE_FLAGS, TALK);
      TALK->W.FACE_FLAGS = FACE_MOUTH_CLOSED | FACE_STRONG_MOUTH;
      TALK->W.FACES[i]->W.BRIGHTNESS = face_brightness(TALK) - SILENT_FACE_SHADE;
      SET_PLACE(TALK->W.FACES[i], TALK->W.SPEAKER_U);
      if (!(lbl_803753B0 & EVENT_SILENT)) {
        FaceFadeIn(TALK->W.FACES[i], TALK);
      }
      set_speaker(TALK, TALK->W.SPEAKER_U);
      return;
    }
  }
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_talk_spawn_face(TalkDialogProc *TALK, char *KEY) {
  open_face(TALK, KEY);
}
#endif

// ike and volke look different after their class change, so their faces are those of the units they are now
static inline char *current_face(char *KEY) {
  Unit802BB9C4 *UNIT;
  if (strcmp(KEY, FACE_IKE) == 0 && (UNIT = UnitGetByPID(PERSON_IKE)) != NULL) {
    return UnitGetSmallPortrait(UNIT);
  }
  if (strcmp(KEY, FACE_IKE_LARGE) == 0 && (UNIT = UnitGetByPID(PERSON_IKE)) != NULL) {
    return UnitGetLargePortrait(UNIT);
  }
  if (strcmp(KEY, FACE_VOKE) == 0 && (UNIT = UnitGetByPID(PERSON_VOKE)) != NULL) {
    return UnitGetSmallPortrait(UNIT);
  }
  if (strcmp(KEY, FACE_VOKE_LARGE) == 0 && (UNIT = UnitGetByPID(PERSON_VOKE)) != NULL) {
    return UnitGetLargePortrait(UNIT);
  }
  return KEY;
}

// a face comes to the place that speaks. FID_ME is the unit whose turn it is. the talk waits when the file isn't loaded yet
void TalkAddFace(TalkDialogProc *TALK, char *KEY) {
  if (strcmp(KEY, FACE_ME) == 0) {
    KEY = UnitGetSmallPortrait(lbl_802F99A8.UNIT);
  } else if (strcmp(KEY, FACE_ME_LARGE) == 0) {
    KEY = UnitGetLargePortrait(lbl_802F99A8.UNIT);
  } else {
    KEY = current_face(KEY);
  }
  if (lbl_803753B0 & EVENT_SILENT) {
    open_face(TALK, KEY);
  } else {
    char PATH[0x48];
    strcpy(PATH, FACE_FOLDER);
    strcat(PATH, PORT_BPTR(char, ((SpriteInfo *)FaceGetData(KEY))->FILE));
    if (CacheGetFlagsOrDisc(PATH) & 0x2000) {
      open_face(TALK, KEY);
    } else {
      strncpy(PROC_VIEW_OF(DeferredFaceProc, ProcStartBlocking(TALK_LOAD_FACE_SCRIPT, PROC_OF(TALK)))->W.NAME, KEY, 0x3A);
    }
  }
}

#define NARROWEST 368
#define WIDEST 560
// how far the windows in the middle stand in from the side
#define INSET 96

// the window at a place is written to from now on. a closed one opens (1), as wide as the text needs up to the next page. 0 and 1 are at
// the top and the bottom, 2 and 3 in the middle, and their faces stand beside them
u8 TalkOpenWindow(TalkDialogProc *TALK, s32 NUMBER) {
  s32 WIDTH_UP;
  s32 WIDTH_DOWN;
  s32 INSET_LEFT;
  s32 WIDTH_LEFT;
  s32 INSET_RIGHT;
  s32 WIDTH_RIGHT;
  s32 WIDTH;
  u8 PLACE = NUMBER;

  TALK->W.WINDOW = TALK->W.WINS[PLACE];
  if (TALK->W.WINDOW != NULL && TALK->W.WINDOW->W.ALPHA == 0) {
    WIDTH = TalkMeasureText((s8 *)TALK->W.TEXT, PLACE) + 224;
    switch (PLACE) {
    case 0: {
      WIDTH_UP = WIDTH;
      if (TALK->W.WINS[0] != NULL && TALK->W.WINS[0]->W.FITS_TEXT) {
        if (WIDTH < NARROWEST) {
          WIDTH_UP = NARROWEST;
        }
        if (WIDTH_UP > WIDEST) {
          WIDTH_UP = WIDEST;
        }
        TalkWindowSetPlace(FRAME_UP, 24, 20, WIDTH_UP);
        if (TALK->W.WINS[0] != NULL) {
          TalkWindowMovePrompt(TALK->W.WINS[0], WIDTH_UP - 64, 124);
        }
      }
      break;
    }
    case 1: {
      WIDTH_DOWN = WIDTH;
      if (TALK->W.WINS[1] != NULL && TALK->W.WINS[1]->W.FITS_TEXT) {
        if (WIDTH < NARROWEST) {
          WIDTH_DOWN = NARROWEST;
        }
        if (WIDTH_DOWN > WIDEST) {
          WIDTH_DOWN = WIDEST;
        }
        TalkWindowSetPlace(FRAME_DOWN, 584 - WIDTH_DOWN, 316, WIDTH_DOWN);
        TalkWindowMove(TALK->W.WINS[1], 632 - WIDTH_DOWN, 332);
        if (TALK->W.WINS[1] != NULL) {
          TalkWindowMovePrompt(TALK->W.WINS[1], 648 - WIDTH_DOWN, 420);
        }
      }
      break;
    }
    case 2: {
      WIDTH_LEFT = WIDTH;
      if (TALK->W.WINS[2] != NULL && TALK->W.WINS[2]->W.FITS_TEXT) {
        INSET_LEFT = INSET;
        if (WIDTH < NARROWEST) {
          WIDTH_LEFT = NARROWEST;
        }
        if (WIDTH_LEFT > WIDEST) {
          WIDTH_LEFT = WIDEST;
        }
        if (WIDTH_LEFT + INSET > WIDEST) {
          INSET_LEFT = WIDEST - WIDTH_LEFT;
        }
        TalkWindowSetPlace(FRAME_LEFT, INSET_LEFT + 24, 160, WIDTH_LEFT);
        TalkWindowMove(TALK->W.WINS[2], INSET_LEFT + 192, 176);
        TALK_FACE_PLACES[2].X = INSET_LEFT + 112;
        TALK_FACE_PLACES[2].Y = 271;
        TALK_FACE_PLACES[2].FLAGS = FACE_MIRRORED;
        if (TALK->W.WINS[2] != NULL) {
          TalkWindowMovePrompt(TALK->W.WINS[2], INSET_LEFT + WIDTH_LEFT - 64, 264);
        }
      }
      break;
    }
    case 3: {
      WIDTH_RIGHT = WIDTH;
      if (TALK->W.WINS[3] != NULL && TALK->W.WINS[3]->W.FITS_TEXT) {
        INSET_RIGHT = INSET;
        if (WIDTH < NARROWEST) {
          WIDTH_RIGHT = NARROWEST;
        }
        if (WIDTH_RIGHT > WIDEST) {
          WIDTH_RIGHT = WIDEST;
        }
        if (WIDTH_RIGHT + INSET > WIDEST) {
          INSET_RIGHT = WIDEST - WIDTH_RIGHT;
        }
        TalkWindowSetPlace(FRAME_RIGHT, (584 - WIDTH_RIGHT) - INSET_RIGHT, 180, WIDTH_RIGHT);
        TalkWindowMove(TALK->W.WINS[3], (632 - WIDTH_RIGHT) - INSET_RIGHT, 196);
        TALK_FACE_PLACES[3].X = 496 - INSET_RIGHT;
        TALK_FACE_PLACES[3].Y = 291;
        TALK_FACE_PLACES[3].FLAGS = 0;
        if (TALK->W.WINS[3] != NULL) {
          TalkWindowMovePrompt(TALK->W.WINS[3], (648 - WIDTH_RIGHT) - INSET_RIGHT, 284);
        }
      }
      break;
    }
    }
    TalkWindowShow(TALK->W.WINDOW, TALK);
    return 1;
  }
  return 0;
}

// one tick of a talk that is being said. it waits for the fade it begins with
void TalkTick(TalkDialogProc *TALK) {
  TalkCheckSkip(TALK_STATE);
  if (TALK->W.FADES == 0 || FadeIsRunning() == 0) {
    TalkSayLetters(TALK);
  }
}

// how many letters come at once
static inline s32 letters_in_tick(void) {
  if (lbl_803753B0 & EVENT_FINALE) {
    return 1;
  }
  if (PORT_TEXT_SPEED(lbl_8033A708.OPT.F.TEXT_SPEED) == 3) {
    return WHOLE_PAGE;
  }
  return 1;
}

// the ticks from one letter to the next
static inline s8 ticks_for_letter(void) {
  if (lbl_803753B0 & EVENT_FINALE) {
    return 5;
  }
  switch (PORT_TEXT_SPEED(lbl_8033A708.OPT.F.TEXT_SPEED)) {
  case 0:
    return 10;
  case 1:
    return 4;
  case 2:
    return 1;
  case 3:
    return 1;
  }
  return -1;
}

void TalkSayLetters(TalkDialogProc *TALK) {
  s32 LETTERS;
  s32 i;
  FaceProc *FACE;
  u32 HELD;
  u32 TRIG;
  u8 WHOLE;

  TALK->W.TICKS_LEFT--;
  LETTERS = letters_in_tick();
  if ((TALK_STATE[0] & TALK_SKIP_ASKED) && !(lbl_803753B0 & EVENT_SILENT)) {
    TalkAwayProc *AWAY = PROC_VIEW_OF(TalkAwayProc, ProcStartBlocking(TALK_AWAY_SCRIPT, PROC_OF(TALK)));
    AWAY->W.DIALOG = TALK;
    AWAY->W.STATE = 0;
    return;
  }
  // the same as TalkPageAsked
  TALK_STATE[0] &= ~TALK_FAST;
  HELD = PLAYER_PAD->held;
  TRIG = HELD & (PLAYER_PAD->prev ^ HELD);
  if (TRIG & PAD_KEY_A) {
    goto yes;
  }
  if (!(HELD & PAD_ANY_DOWN) || !(HELD & PAD_KEY_A)) {
    if (TALK_STATE[0] & TALK_NO_SKIP) {
      if (TRIG & PAD_KEY_B) {
        goto yes;
      }
      WHOLE = 0;
    } else if (lbl_803753B0 & EVENT_SILENT) {
      WHOLE = 1;
    } else {
      WHOLE = 0;
    }
    goto done;
  }
  TALK_STATE[0] |= TALK_FAST;
yes:
  TALK_STATE[0] |= TALK_PAGE_ASKED;
  WHOLE = 1;
done:
  if (WHOLE) {
    TALK->W.TICKS_LEFT = 0;
    LETTERS = WHOLE_PAGE;
  }
  if (lbl_803753B0 & EVENT_SILENT) {
    ProcWake(PROC_OF(TALK));
    return;
  }
  if ((s8)TALK->W.TICKS_LEFT != 0) {
    return;
  }
  TALK->W.TICKS_LEFT = ticks_for_letter();
  TALK->W.LABEL_SHOWN = 0;
  for (i = 0; i < LETTERS; i++) {
    if ((u8)TalkSayNext(TALK) != TALK_STEP_LETTER) {
      break;
    }
  }
  // the sound of a letter, at every other retrace at most
  if (TALK->W.TALKS) {
    if (!TALK_SOUND_TIME_SET) {
      TALK_SOUND_TIME = -1;
      TALK_SOUND_TIME_SET = 1;
    }
    if (TALK_SOUND_TIME != VIGetRetraceCount() - 1) {
      TALK_SOUND_TIME = VIGetRetraceCount();
      if (!lbl_8033A708.OPT.F.TALK_SOUND_OFF) {
        switch (TALK->W.LETTER_SOUND) {
        case 0:
          break;
        case 1:
          SFXPlay(LETTER_SOUND_1, 100);
          break;
        case 2:
          SFXPlay(LETTER_SOUND_2, 100);
          break;
        case 3:
          SFXPlay(LETTER_SOUND_3, 100);
          break;
        case 4:
          SFXPlay(LETTER_SOUND_4, 100);
          break;
        }
      }
    }
  }
  FACE = speaker_face(TALK);
  if (FACE && TALK->W.TALKS != TALK->W.TALKED) {
    if (TALK->W.TALKS) {
      FaceStartSpeaking(FACE);
    } else {
      FaceHoldMouth(FACE, FACE_MOUTH_CLOSED);
    }
  }
  TALK->W.TALKED = TALK->W.TALKS;
}

static inline void draw_windows(TalkDialogProc *TALK) {
  s32 i;
  if (!(lbl_803753B0 & EVENT_SILENT)) {
    i = 0;
    do {
      if (TALK->W.WINS[i] != NULL) {
        TalkWindowDraw(TALK->W.WINS[i]);
      }
      i += 1;
    } while (i < TALK_PLACES);
  }
}

void TalkDrawWindows(TalkDialogProc *TALK) {
  draw_windows(TALK);
}

// the end of a skip: what is left of the talk is read at once
void TalkAwayEnd(void) {
  TALK_STATE[0] &= ~TALK_SKIP_ASKED;
  lbl_803753B0 |= TALK_SKIPPED;
}

// b was pressed: the talk fades away, as a whole or one part after the other
void TalkAwayFade(TalkAwayProc *AWAY) {
  TalkDialogProc *TALK = AWAY->W.DIALOG;
  s32 i;
  s32 j;
  if (TALK->W.FADES != 0) {
    ForceFadeStart(FADE_TO_BLACK, 133);
    ProcWake(PROC_OF(AWAY));
    return;
  }
  for (i = 0; i < TALK_PLACES; i++) {
    if (TALK->W.FACES[i] != NULL) {
      FaceFadeOut(TALK->W.FACES[i], AWAY);
    }
  }
  for (j = 0; j < TALK_PLACES; j++) {
    if (TALK->W.WINS[j] != NULL) {
      TalkWindowClose(TALK->W.WINS[j], AWAY);
    }
  }
  FaceNameClose();
  if (TALK_SCENE_BACKGROUND != NULL) {
    RectFadeOutDelete((u8 *)RectFind(TALK_SCENE_BACKGROUND), 8);
  }
  ProcWake(PROC_OF(AWAY));
}

static inline void skip_name(s8 **TEXT) {
  s8 *TO = (s8 *)lbl_80339E24;
  while ((s32)(u8)**TEXT != '|') *TO++ = *(*TEXT)++;
  *TO = 0;
  (*TEXT)++;
}

#pragma push
#pragma use_lmw_stmw on
// how wide the longest line is that a place says before somebody else speaks or its window closes. it reads the codes of
// TalkReadStep, as far as they matter for that
s32 TalkMeasureText(s8 *TEXT, s32 PLACE) {
  s32 WIDEST_LINE;
  s32 WIDTH;
  s32 SPEAKER;
  s32 SIZE;

  SPEAKER = PLACE;
  WIDEST_LINE = -1;
  SIZE = 2;
  for (;;) {
    WIDTH = 0;
    for (;;) {
      if (*TEXT == 0) goto end;
      if (*TEXT == '\n') {
        TEXT++;
        goto next_line;
      }
      if (*TEXT == '#') {
        // #F and a font
        if ((s32)(u8)TEXT[1] == 'F') {
          SIZE = (s8)TEXT[3] - '0';
        }
#ifdef __MWERKS__
        TEXT += TextCodeLength(TEXT);
#else
        TEXT += TextCodeLength((const char *)TEXT);
#endif
      }
      if ((s32)(u8)*TEXT == '$') {
        TEXT++;
        switch (*TEXT++) {
        case 'N':
          if ((s32)(u8)*TEXT != 'D') goto next_line;
          TEXT++;
          break;
        case 'W':
        case 's':
          switch (*TEXT++) {
          case '0': SPEAKER = 0; break;
          case '1': SPEAKER = 1; break;
          case '2': SPEAKER = 2; break;
          case '3': SPEAKER = 3; break;
          case '4': SPEAKER = 4; break;
          case 'D':
            if (SPEAKER == PLACE) goto end;
            break;
          }
          break;
        case 'c':
          switch (*TEXT++) {
          case '0': SPEAKER = 0; break;
          case '1': SPEAKER = 1; break;
          case '2': SPEAKER = 2; break;
          case '3': SPEAKER = 3; break;
          }
          skip_name(&TEXT);
          break;
        case 'd':
          switch (*TEXT++) {
          case '0': SPEAKER = 0; break;
          case '1': SPEAKER = 1; break;
          case '2': SPEAKER = 2; break;
          case '3': SPEAKER = 3; break;
          }
          if (SPEAKER == PLACE) goto end;
          break;
        case 'D':
        case 'M':
        case 'O':
        case 'S':
        case 'U':
        case 'w':
          TEXT++;
          break;
        case '=':
          TEXT += 4;
          break;
        case 'F':
          switch ((u8)*TEXT++) {
          case 'C':
            skip_name(&TEXT);
            break;
          }
          break;
        case 'B':
        case 'R':
          skip_name(&TEXT);
          break;
        case 'P':
          goto next_line;
        }
      } else if (SPEAKER == PLACE) {
#ifdef __MWERKS__
        WIDTH += TextNextLetterWidth(&TEXT, SIZE, lbl_803785E0);
#else
        const char *CURSOR = (const char *)TEXT;
        WIDTH += TextNextLetterWidth(&CURSOR, SIZE, lbl_803785E0);
        TEXT += CURSOR - (const char *)TEXT;
#endif
      } else {
        TEXT = FontNextLetter(TEXT);
      }
    }
  next_line:
    if (WIDEST_LINE < WIDTH) WIDEST_LINE = WIDTH;
  }
end:
  if (WIDEST_LINE < WIDTH) WIDEST_LINE = WIDTH;
  return WIDEST_LINE;
}
#pragma pop
