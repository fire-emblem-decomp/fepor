#include "m2c/m2c_prelude.h"
#include "game/proto/file_cache.h"
#include "game/proto/system_functions_apart.h"
#include "game/system/aram_copies.h"

#ifdef PORT_GAME_SDK
void DCInvalidateRange(void *ADDRESS, u32 SIZE);
void ARQPostRequest(void *REQUEST, u32 OWNER, u32 TYPE, u32 PRIORITY, u32 SOURCE, u32 TARGET, u32 SIZE, void (*CALLBACK)(u32));
#endif

// copies a file back into the main memory
void AramLoadFile(Aram8033C270 *BLOCK, void *DATA, AramCallback CALLBACK, void *CONTEXT) {
  ARAM_COPIES += 1;
  BLOCK->CONTEXT = CONTEXT;
  BLOCK->CALLBACK = CALLBACK;
  BLOCK->USED_AT = GetSeconds();
  DCInvalidateRange(DATA, BLOCK->SIZE);
  ARQPostRequest(&BLOCK->REQUEST, 0, 1, 0, BLOCK->ADDRESS, (uptr)DATA, BLOCK->SIZE, AramCopyDone);
}
