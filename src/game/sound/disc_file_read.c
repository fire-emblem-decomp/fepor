#include "m2c/m2c_prelude.h"
#include "game/proto/sound_functions.h"

// asks for a part of a file. the thread of the queue reads it and calls ON_DONE
void DiscFileRead(void *FILE, void *BUFFER, s32 SIZE, s32 OFFSET, void *ON_DONE) {
  File *READ = (File *)FILE;
  READ->BUFFER = (u8 *)BUFFER;
  READ->BYTES_LEFT = SIZE;
  READ->OFFSET = OFFSET;
#ifdef __MWERKS__
  READ->FLAGS |= FILE_READING;
  READ->FLAGS &= ~FILE_READ_DONE;
  READ->ON_DONE = (void (*)(s32, DVDFileInfo *))ON_DONE;
  READ->BYTES_READ = 0;
#else
  port_disc_file_ask(READ, (void (*)(s32, DVDFileInfo *))ON_DONE);
#endif
}
