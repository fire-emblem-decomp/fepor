#include "m2c/m2c_prelude.h"
#include "game/event/talk_strings.h"
#include "game/event/talk_load_face_work.h"
#include "game/proto/file_cache.h"
#include "game/proto/face.h"

#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
#endif

#define FACE_FOLDER POOL_STRING8027DF90(0x2f, lbl_8027DFB8 + 0x7) // "face/"

// asks for the file of a face
void TalkFaceRequest(u8 *OBJECT) {
  char PATH[0x40];

  strcpy(PATH, FACE_FOLDER);
  strcat(PATH, PORT_BPTR(char, ((SpriteInfo *)FaceGetData(((DeferredFaceProc *)OBJECT)->W.NAME))->FILE));
  CachePreload(PATH);
}
