#include "m2c/m2c_prelude.h"
#include "game/gxcolor.h"
#include "game/tex_obj.h"
#include "game/text/text_colors.h"
#include "game/menu/xinfo_pictures.h"
#include "game/event/face_name_script.h"
#include "game/event/face_name_work.h"
#include "game/event/bri_fader_work.h"
#include "game/system/game_flags.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/menu/xinfo_texture.h"
#include "game/event/talk_state.h"
#include "game/proto/event_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/system/ease_types.h"
#include "game/proto/texture_image.h"
#include "game/proto/face.h"
#include "game/proto/talk_face_name.h"
#include "game/proto/text_color_get.h"
#pragma force_active off

#ifdef PORT_GAME_SDK
char *strcpy(char *DEST, const char *SOURCE);
u16 GXGetTexObjHeight(TexObj *TEXTURE);
u16 GXGetTexObjWidth(TexObj *TEXTURE);
#endif

#pragma force_active on

// one tick of a change of brightness
PORT_C_ENTRY void BriFaderUpdate(PortraitBrightnessProc *PROC) {
  PROC->W.FRAME++;
  PROC->W.PORTRAIT->W.BRIGHTNESS = Ease(0, PROC->W.FROM, PROC->W.TO, PROC->W.FRAME, PROC->W.DURATION);
  if (PROC->W.FRAME == PROC->W.DURATION) {
    ProcWake(PROC_OF(PROC));
  }
}

static inline void close_name(void) {
  Proc802B0BB8 *LABEL;
  if (!(TALK_STATE[0] & TALK_KEEPS_LABEL)) {
    LABEL = ProcFind(FACE_NAME_SCRIPT);
    if (LABEL != NULL) {
      if (lbl_803753B0 & EVENT_SILENT) {
        ProcEnd(LABEL);
      } else {
        ProcWake(LABEL);
      }
    }
  }
}

// takes the name away as a skipped talk does, at once
void FaceNameEnd(void) {
  u16 STATE[2];
  STATE[0] = TALK_STATE[0];
  STATE[1] = TALK_STATE[1];
  lbl_803753B0 |= TALK_SKIPPED;
  close_name();
  TALK_STATE[0] = STATE[0];
  TALK_STATE[1] = STATE[1];
}

// takes the name of the speaker away
void FaceNameClose(void) {
  close_name();
}

// shows the name of a speaker over the face at a place
void FaceNameOpen(void *KEY, s16 X, s16 Y, void *PARENT) {
  DialogLabelProc *LABEL;
  LABEL = PROC_VIEW_OF(DialogLabelProc, ProcFind(FACE_NAME_SCRIPT));
  if (LABEL != NULL) {
    if (LABEL->W.KEY == KEY && LABEL->W.X == X && LABEL->W.Y == Y) {
      return;
    }
    ProcEnd(PROC_OF(LABEL));
  }
  if (TALK_STATE[0] & TALK_KEEPS_LABEL) {
    return;
  }
  LABEL = PROC_VIEW_OF(DialogLabelProc, ProcStart(FACE_NAME_SCRIPT, (Proc802B0BB8 *)PARENT));
  LABEL->W.KEY = KEY;
  strcpy(LABEL->W.NAME, FaceGetName(KEY));
  LABEL->W.X = X;
  LABEL->W.Y = Y;
  LABEL->W.TEXT_WIDTH = TextWidth(LABEL->W.NAME, -1, 1.0f);
}

// a face that stands beyond the picture is at 1000 more
#define FACE_OUTSIDE 1000

// draws the name on its plate
PORT_C_ENTRY void FaceNameDraw(DialogLabelProc *LABEL) {
  s16 X;
  Tex PLATE;

  if (lbl_803753B0 & EVENT_SILENT) {
    return;
  }
  X = LABEL->W.X;
  if (X >= FACE_OUTSIDE) {
    X -= FACE_OUTSIDE;
  }
  if (X > 504) {
    X = 504;
  }
  if (X < 104) {
    X = 104;
  }
  LABEL->W.ALPHA = Ease(0, LABEL->W.FADE_FROM, LABEL->W.FADE_TO, LABEL->W.FADE_FRAME, LABEL->W.FADE_DURATION);
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 70.0f, 1.0f);
  Gfx2DStateAlpha(LABEL->W.ALPHA);
  Gfx2DStateEnd();
  TexturesInitTexObj(lbl_803757BC, &PLATE.obj, XINFO_NAME_PLATE);
  PLATE.w = GXGetTexObjWidth(&PLATE.obj);
  PLATE.h = GXGetTexObjHeight(&PLATE.obj);
  Gfx2DStateBegin();
  Gfx2DStateTexture(&PLATE.obj, 0x10);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  if (!FaceNameIsLow()) {
    Gfx2DSetRect(X - (u16)(PLATE.w >> 1), LABEL->W.Y - 14, PLATE.w, PLATE.h + 2);
    Gfx2DSetPicturePart(0.0f, 0.0f, 1.0f, 0.90625f);
  } else {
    Gfx2DSetRect(X - (u16)(PLATE.w >> 1), LABEL->W.Y - 12, PLATE.w, PLATE.h);
  }
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 0x13);
  Gfx2DStateMoveDepth(-1.0f);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X - LABEL->W.TEXT_WIDTH / 2, LABEL->W.Y - 12);
  Gfx2DSetGXColor(*TextColorGet(TEXT_WHITE));
  Gfx2DSetText(LABEL->W.NAME);
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
}

void FaceNameUpdate(DialogLabelProc *LABEL) {
  LABEL->W.FADE_FRAME = LABEL->W.FADE_FRAME + 1;
}

// the name fades out
void FaceNameFadeOut(DialogLabelProc *LABEL) {
  int TICKS;
  LABEL->W.FADE_FROM = Ease(0, LABEL->W.FADE_FROM, LABEL->W.FADE_TO, LABEL->W.FADE_FRAME, LABEL->W.FADE_DURATION);
  LABEL->W.FADE_TO = 0;
  LABEL->W.FADE_FRAME = 0;
  LABEL->W.FADE_DURATION = 8;
  TICKS = LABEL->W.FADE_DURATION;
  PROC_OF(LABEL)->TIMER = TICKS;
}
