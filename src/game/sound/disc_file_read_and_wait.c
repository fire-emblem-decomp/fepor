#include "m2c/m2c_prelude.h"
#include "game/proto/sound_functions.h"
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#endif

#ifdef PORT_GAME_SDK
M2C_UNK OSYieldThread();
#endif

// reads a part of a file and waits for it. returns the length of the whole file
s32 DiscFileReadAndWait(void *FILE, void *BUFFER, u32 SIZE, s32 OFFSET) {
  File *READ = (File *)FILE;
  READ->BUFFER = (u8 *)BUFFER;
  READ->BYTES_LEFT = SIZE;
  READ->OFFSET = OFFSET;
#ifdef __MWERKS__
  READ->FLAGS |= FILE_READING;
  READ->FLAGS &= ~FILE_READ_DONE;
  READ->ON_DONE = NULL;
  READ->BYTES_READ = 0;
#else
  port_disc_file_ask(READ, NULL);
#endif
  while (1) {
    if (READ->FLAGS & FILE_READ_DONE) {
      break;
    }
    OSYieldThread();
  }
  return READ->fi.length;
}
