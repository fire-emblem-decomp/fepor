#ifndef GAME_TALK_LOAD_FACE_WORK_H
#define GAME_TALK_LOAD_FACE_WORK_H

#include "game/system/proc_view.h"

typedef struct DeferredFaceWork {
  char NAME[0x3A];
} DeferredFaceWork;

PROC_VIEW(DeferredFaceProc, DeferredFaceWork)

#ifndef __MWERKS__
struct TalkDialogProc;
PORT_C_ENTRY void port_talk_spawn_face(struct TalkDialogProc *DIALOG, char *NAME);
#endif

#endif
