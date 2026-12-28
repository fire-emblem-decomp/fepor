#include "m2c/m2c_prelude.h"
#include "game/event/face_files_script.h"
#include "game/system/proc_commands.h"
#include "game/event/sprite.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/proc.h"
#include "game/proto/ident_base.h"
#include "game/proto/file_cache.h"
#include "game/proto/face_files.h"
#pragma force_active off
#pragma use_lmw_stmw on

// the pictures of the faces. one that nobody shows any more stays for two ticks, in case the next screen wants it ("FaceResMan")

#ifdef PORT_GAME_SDK
char *strcat(char *TARGET, const char *TEXT);
char *strcpy(char *TARGET, const char *TEXT);
#endif
// "FaceResMan" and "face/"
extern char FACE_STRINGS[];

#define FACE_SLOTS 8

// for each slot the pictures, the id of the face, the ticks it stays when it isn't used, and how many use it
static ResFixHdr *FACE_PICTURES[FACE_SLOTS];
static uptr FACE_IDS[FACE_SLOTS];
static s16 lbl_80343328[FACE_SLOTS];
static s16 lbl_80343338[FACE_SLOTS];

// keeps the four in this order, the function itself is stripped
static void keep(void) {
  FACE_PICTURES[0] = 0;
  FACE_IDS[0] = 0;
  lbl_80343328[0] = 0;
  lbl_80343338[0] = 0;
}

#pragma force_active on

// a heap goes, and with it the pictures in there
void FacesFreeInRange(uptr START, s32 SIZE) {
  s32 i;

  for (i = 0; i < FACE_SLOTS; i++) {
    if ((uptr)FACE_PICTURES[i] >= START && START + SIZE > (uptr)FACE_PICTURES[i]) {
      TexturesReleaseSlot(&FACE_PICTURES[i]);
      FACE_IDS[i] = 0;
    }
  }
}

// lets go of the pictures of a face
void FaceRelease(void *KEY) {
  SpriteInfo *FACE = IdentFind2(KEY);
  s32 i;

  for (i = 0; i < FACE_SLOTS; i++) {
    if ((uptr)PORT_BPTR(char, FACE->ID) == FACE_IDS[i]) {
      lbl_80343338[i] = lbl_80343338[i] - 1;
      lbl_80343328[i] = 2;
      return;
    }
  }
}

// the pictures of a face, loaded when they aren't there. NULL when all slots are taken
ResFixHdr *FaceLoad(void *KEY) {
  char PATH[0x40];
  SpriteInfo *FACE;
  s32 i;

  FACE = IdentFind2(KEY);
  for (i = 0; i < FACE_SLOTS; i++) {
    if ((uptr)PORT_BPTR(char, FACE->ID) == FACE_IDS[i]) {
      lbl_80343338[i]++;
      return FACE_PICTURES[i];
    }
  }
  for (i = 0; i < FACE_SLOTS; i++) {
    if (FACE_PICTURES[i] == NULL) {
      strcpy(PATH, FACE_STRINGS + 0xB);
      strcat(PATH, PORT_BPTR(char, FACE->FILE));
      TexturesLoadSlot(&FACE_PICTURES[i], PATH);
      lbl_80343338[i] = 1;
      FACE_IDS[i] = (uptr)PORT_BPTR(char, FACE->ID);
      return FACE_PICTURES[i];
    }
  }
  return NULL;
}

// the step of "FaceResMan", on every tick
void FacesUpdate(void) {
  s32 i;

  for (i = 0; i < FACE_SLOTS; i++) {
    if (FACE_PICTURES[i] != 0 && lbl_80343338[i] == 0) {
      if (--lbl_80343328[i] == 0) {
        TexturesReleaseSlot(&FACE_PICTURES[i]);
        FACE_IDS[i] = 0;
      }
    }
  }
}

void FacesInit(void) {
  s32 i;

  for (i = 0; i < FACE_SLOTS; i++) {
    FACE_PICTURES[i] = 0;
    FACE_IDS[i] = 0;
    lbl_80343328[i] = 0;
    lbl_80343338[i] = 0;
  }
  ProcStart(FACES_SCRIPT, (void *)PROC_PRIORITY_HIGH);
}
#pragma force_active off
