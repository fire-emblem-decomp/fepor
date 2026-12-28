#include "m2c/m2c_prelude.h"
#include "game/proto/rect.h"
#include "game/proto/map_functions.h"
#include "game/event/talk_name_buffer.h"
#include "game/event/talk_strings.h"
#include "game/proto/text_draw.h"
#include "game/event/face_work.h"
#include "game/event/talk_window_work.h"
#include "game/event/talk_script.h"
#include "game/proto/event_functions.h"
#include "game/proto/talk_window.h"
#include "game/proto/proc.h"
#include "game/proto/talk_face_name.h"
#include "game/map/game_state.h"
#include "game/system/database_tables.h"
#include "game/system/game_flags.h"
#include "game/gfx/fade_modes.h"
#include "game/proto/talk_text.h"
#include "game/port_button_icons.h"
#pragma use_lmw_stmw on
#include "game/event/talk_state.h"
#include "game/event/talk_log_ring.h"
#include "game/event/talk_dialog.h"
#include "game/event/talk_step.h"

#ifdef __MWERKS__
void FadeStart(s32 MODE, s16 MILLISECONDS);
Tbl803754A4 *BMGetChapterData(void *STATE);
#else
#include "game/proto/fade.h"
#endif
void TalkWindowAddLetter(void *WINDOW, char LETTER);
void TalkWindowEmpty(void *WINDOW, void *TALK);
u8 TalkOpenWindow(void *TALK, s32 PLACE);
#ifdef PORT_GAME_SDK
s32 strcmp(const char *, const char *);
#endif

#define FACE_ID POOL_STRING8027DF90(0x6F, lbl_8027DFB8 + 0x47) // "FID_"
#define PICTURE_ID POOL_STRING8027DF90(0x74, lbl_8027DFB8 + 0x4c) // "RID_"
#define SUPPORT_BACKGROUND POOL_STRING8027DF90(0x79, lbl_8027DFB8 + 0x51) // "support background"
#define SHIP_INSIDE POOL_STRING8027DF90(0x82, lbl_8027DFB8 + 0x5a) // "full screen-inside the ship"
#define GUIDE_NAME POOL_STRING8027DF90(0x8E, lbl_8027DFB8 + 0x66) // "G"

static inline void light_faces(TalkDialogProc *TALK) {
  s32 i;
  for (i = 0; i < TALK_PLACES; i++) {
    if (TALK->W.FACES[i] != NULL) {
      if (TALK->W.FACES[i]->W.PLACE == TALK->W.SPEAKER) {
        FaceSetBrightness(TALK->W.FACES[i], face_brightness(TALK));
      } else {
        FaceSetBrightness(TALK->W.FACES[i], face_brightness(TALK) - SILENT_FACE_SHADE);
      }
    }
  }
}

// the place speaks from now on, 0 when it did already
static inline u8 set_speaker(TalkDialogProc *TALK, u8 PLACE) {
  if (TALK->W.SPEAKER == PLACE) return 0;
  TALK->W.LAST_SPEAKER = TALK->W.SPEAKER;
  TALK->W.SPEAKER = PLACE;
  FaceNameClose();
  return 1;
}

// reads the name in a code, which ends with |
static inline void read_name(char **TEXT) {
  char *TO = lbl_80339E24;
  while (**TEXT != '|') {
    *TO++ = *(*TEXT)++;
  }
  *TO = 0;
}

// a code with the digit of a place: its window opens, which measures the text from the code on, and it speaks
#pragma push
#pragma always_inline on
static inline u8 speak_from(TalkDialogProc *TALK, char **TEXT) {
  u8 PLACE;
  PLACE = *(*TEXT)++ - '0';
  *TEXT -= 3;
  TalkOpenWindow(TALK, PLACE);
  *TEXT += 3;
  return set_speaker(TALK, PLACE);
}
#pragma pop

#pragma push
#pragma opt_lifetimes off
// reads one step of a talk (TalkStep): the end, a code, or nothing when a letter comes next
s32 TalkReadStep(TalkDialogProc *TALK, char **TEXT, u16 COUNT) {
  s32 i;
  s32 LENGTH;
  s32 j;
  u8 PLACE;
  FaceProc *FACE;
  s8 INDEX;
  PORT_TALK_START(*TEXT)

  if (**TEXT == 0) {
    TALK_STATE[0] |= TALK_TEXT_ENDED;
    return TALK_STEP_ENDED;
  }
  // a new line
  if (**TEXT == '\n') {
    TalkLogEndLine(&TALK_LOG);
    TalkWindowNewLine(TALK->W.WINDOW);
    (*TEXT)++;
    return TALK_STEP_CODE;
  }
  // a colour or an icon goes into the window as it is, with the name shown as in front of a letter
  if (PORT_TALK_MARKUP(*TEXT)) {
    FACE = speaker_face(TALK);
    if (FACE != NULL) {
      TalkLogSetSpeaker(&TALK_LOG, PORT_BPTR(char, FACE->W.INFO->ID));
      if (!TALK->W.LABEL_SHOWN) {
        TALK->W.LABEL_SHOWN = 1;
        FaceNameOpen(PORT_BPTR(char, FACE->W.INFO->ID), FACE->W.X, FACE->W.Y, TALK);
        if (TALK->W.LAST_SPEAKER != TALK->W.SPEAKER) {
          TALK->W.LAST_SPEAKER = TALK->W.SPEAKER;
          light_faces(TALK);
        }
      }
    }
    LENGTH = PORT_TALK_LENGTH(*TEXT);
    for (i = 0; i < LENGTH; i++) {
      TalkLogAddLetter(&TALK_LOG, PORT_TALK_CHAR(*TEXT, i));
      TalkWindowAddLetter(TALK->W.WINDOW, PORT_TALK_NEXT(TEXT, i));
    }
    return TALK_STEP_CODE;
  }
  if (**TEXT != '$') {
    return TALK_STEP_LETTER;
  }
  (*TEXT)++;
  switch (*(*TEXT)++) {
  // $K: waits for a button. $P behind it empties the window then
  case 'K':
    TALK->W.TALKS = 0;
    TalkKeyWaitOpen(TALK->W.WINDOW, TALK, *(*TEXT + 1) == 'P');
    return TALK_STEP_WAIT;
  // $P: empties the window
  case 'P':
  P:
    TalkLogEndLine(&TALK_LOG);
    if (TALK->W.WINDOW != NULL) {
      TalkWindowEmpty(TALK->W.WINDOW, TALK);
    }
    return TALK_STEP_WAIT;
  // $c1name|: a face comes to a place and speaks
  case 'c':
    PLACE = *(*TEXT)++ - '0';
    *TEXT -= 3;
    TalkOpenWindow(TALK, PLACE);
    *TEXT += 3;
    set_speaker(TALK, PLACE);
    read_name(TEXT);
    (*TEXT)++;
    TalkAddFace(TALK,
                TalkFileNameJoin(FACE_ID, lbl_80339E24, 0));
    return TALK_STEP_WAIT;
  // $d and a place: its face goes, with the window
  case 'd':
    if (!speak_from(TALK, TEXT)) {
      FaceNameClose();
    }
    if (!(lbl_803753B0 & EVENT_SILENT)) {
      TalkWindowClose(TALK->W.WINDOW, TALK);
    }
    INDEX = speaker_index(TALK);
    if (lbl_803753B0 & EVENT_SILENT) {
      FaceClose(TALK->W.FACES[INDEX]);
    } else {
      FaceFadeOutAndEnd(TALK->W.FACES[INDEX], TALK);
    }
    TALK->W.FACES[INDEX] = NULL;
    TALK->W.SPEAKER = -1;
    return TALK_STEP_WAIT;
  // $s and a place: it speaks, in an empty window
  case 's': {
    s32 j;
    j = (u8)(*(*TEXT)++ - '0');
    set_speaker(TALK, j);
    if (TALK->W.WINS[j] != NULL && TALK->W.WINS[j]->W.ALPHA != 0) {
      *TEXT -= 3;
      TalkOpenWindow(TALK, (u8)j);
      *TEXT += 3;
      goto P;
    }
    return TALK_STEP_CODE;
  }
  case 'W':
    switch (**TEXT) {
    // $WD closes the window, $W- hides everything, $W+ shows it again, and $W with a place opens a window
    // $DC and $SD: b goes on instead of skipping, until $SE
  case 'D':
      (*TEXT)++;
      if (!(lbl_803753B0 & EVENT_SILENT)) {
        TalkWindowClose(TALK->W.WINDOW, TALK);
        FaceNameClose();
      }
      return TALK_STEP_WAIT;
    case '-':
      (*TEXT)++;
      if (!(lbl_803753B0 & EVENT_SILENT)) {
        if (TALK_SCENE_BACKGROUND != NULL) {
          RectFadeOut((void *)RectFind(TALK_SCENE_BACKGROUND), 8);
        }
        for (j = 0; j < 4; j++) {
          if (TALK->W.WINS[j] != NULL) {
            TalkWindowClose(TALK->W.WINS[j], TALK);
          }
        }
        for (j = 0; j < 4; j++) {
          if (TALK->W.FACES[j] != NULL) {
            FaceFadeOut(TALK->W.FACES[j], TALK);
          }
        }
      }
      return TALK_STEP_WAIT;
    case '+':
      (*TEXT)++;
      if (!(lbl_803753B0 & EVENT_SILENT)) {
        if (TALK_SCENE_BACKGROUND != NULL) {
          RectFadeIn((void *)RectFind(TALK_SCENE_BACKGROUND), 8);
        }
        for (j = 0; j < 4; j++) {
          if (TALK->W.WINS[j] != NULL) {
            TalkWindowShow(TALK->W.WINS[j], TALK);
          }
        }
        for (j = 0; j < 4; j++) {
          if (TALK->W.FACES[j] != NULL) {
            FaceFadeIn(TALK->W.FACES[j], TALK);
          }
        }
      }
      return TALK_STEP_WAIT;
    default:
      return (TalkOpenWindow(TALK, (u8)(*(*TEXT)++ - '0')) != 0) + TALK_STEP_CODE;
    }
  // $w and a digit: waits, 1 tick for 0 and twice as long for each one more
  case 'w':
    TALK->W.TALKS = 0;
    ((void (*)(void *WINDOW, void *TALK, s32 TICKS))TalkPause)(TALK->W.WINDOW, TALK, 1 << (*(*TEXT)++ - '0'));
    return (u16)(TALK_STATE[0] & TALK_PAGE_ASKED) ? (s32)TALK_STEP_CODE : (s32)TALK_STEP_WAIT;
  case 'Y':
    return TALK_STEP_WAIT;
  // $F: the codes for faces, TalkReadFaceCode reads them
  case 'F':
    return TalkReadFaceCode(TALK, TEXT);
  // $Rname|: a scene, which is a picture with the windows of the talk (TalkSceneOpen)
  case 'R':
    read_name(TEXT);
    (*TEXT)++;
    RectOpen((sptr)TalkFileNameJoin(PICTURE_ID, lbl_80339E24, 0), TALK);
    if (TALK->W.FADES != 0 && !(lbl_803753B0 & EVENT_SILENT)) {
      ProcGoto((Proc802B0BB8 *)TALK, TALK_AT_FADE_IN);
      return TALK_STEP_WAIT;
    }
    return TALK_STEP_CODE;
  // $< and $>: the picture comes back from a fade and goes into one
  case '<':
    FadeStart(TALK->W.FADE_KIND, TALK->W.FADE_TIME);
    return TALK_STEP_CODE;
  case '>':
    FadeStart(FADE_TO_BLACK, TALK->W.FADE_TIME);
    return TALK_STEP_CODE;
  // $Bname|: a background. a support conversation can take the one of its chapter
  case 'B': {
    char *NAME;
    Tbl803754A4 *CHAPTER;
    read_name(TEXT);
    NAME = lbl_80339E24;
    (*TEXT)++;
    if (strcmp(lbl_80339E24, SUPPORT_BACKGROUND) == 0) {
      NAME = SHIP_INSIDE;
      CHAPTER = BMGetChapterData(&lbl_8033A708);
      if (CHAPTER != NULL) {
        // rule: bytes skip the "RID_" of the key
        NAME = PORT_BPTR(char, CHAPTER->TALK_PICTURE) + 4;
      }
    }
    if (!(lbl_803753B0 & EVENT_SILENT)) {
      TALK->W.BACKGROUND = RectOpen((sptr)TalkFileNameJoin(PICTURE_ID, NAME, 0), TALK);
    }
    return TALK_STEP_CODE;
  }
  // $UB: the parent goes on while they talk
  case 'U':
    if (((Proc802B0BB8 *)TALK)->PARENT == 0) {
      (*TEXT)++;
      return TALK_STEP_CODE;
    }
    switch (**TEXT) {
    case 'b':
      TALK_STATE[0] |= TALK_FREED_PARENT;
    case 'B':
      (*TEXT)++;
      ProcReleaseParent((Proc802B0BB8 *)TALK);
      return TALK_STEP_CODE;
    }
    break;
  // $H: stands still for the script. the text stays at the code
  case 'H':
    TALK->W.TALKS = 0;
    *TEXT -= 2;
    TALK_STATE[0] |= TALK_HELD | TALK_TEXT_ENDED;
    return TALK_STEP_WAIT;
  case 'D':
    if (**TEXT != 'C') break;
    (*TEXT)++;
    TALK_STATE[0] |= TALK_NO_SKIP;
    return TALK_STEP_CODE;
  case 'S':
    if (**TEXT == 'D') {
      (*TEXT)++;
      TALK_STATE[0] |= TALK_NO_SKIP;
      return TALK_STEP_CODE;
    }
    if (**TEXT == 'E') {
      (*TEXT)++;
      TALK_STATE[0] &= ~TALK_NO_SKIP;
      return TALK_STEP_CODE;
    }
  // $ND: the name of the speaker stays. $N alone is a new line
  case 'N':
    if (**TEXT == 'D') {
      (*TEXT)++;
      TALK_STATE[0] ^= TALK_KEEPS_LABEL;
      return TALK_STEP_CODE;
    }
    TalkLogEndLine(&TALK_LOG);
    TalkWindowNewLine(TALK->W.WINDOW);
    return TALK_STEP_CODE;
  // $MC and $MD: mouths stand still or move
  case 'M':
    switch (**TEXT) {
    case 'C':
      TALK->W.MOUTHS_MOVE = 0;
      (*TEXT)++;
      break;
    case 'D':
      TALK->W.MOUTHS_MOVE = 1;
      (*TEXT)++;
      break;
    }
    return TALK_STEP_CODE;
  // $O and a digit: the sound of the letters
  case 'O':
    TALK->W.LETTER_SOUND = *(*TEXT)++ - '0';
    return TALK_STEP_CODE;
  // $=0500: how long the next fades take, 9999 for the usual time
  case '=':
    TALK->W.FADE_TIME = (*(*TEXT)++ - '0') * 1000;
    TALK->W.FADE_TIME += (*(*TEXT)++ - '0') * 100;
    TALK->W.FADE_TIME += (*(*TEXT)++ - '0') * 10;
    TALK->W.FADE_TIME += *(*TEXT)++ - '0';
    if (TALK->W.FADE_TIME == 9999) {
      TALK->W.FADE_TIME = 267;
    }
    return TALK_STEP_CODE;
  // $G: what follows is logged as said by the guide
  case 'G':
    TalkLogSetSpeaker(&TALK_LOG, GUIDE_NAME);
    return TALK_STEP_CODE;
  }
  return TALK_STEP_LETTER;
}
#pragma pop
