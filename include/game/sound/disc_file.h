// the queue of files the game reads from the disc. a thread of its own goes through the open files and reads what each asks for
// (disc_file_queue.c)
#ifndef GAME_DISC_FILE_H
#define GAME_DISC_FILE_H

#ifdef PORT_GAME_SDK
typedef struct DVDFileInfo {
  u8 PAD[0x34];
  u32 length;
  u8 PAD38[4];
} DVDFileInfo;
#endif

#define FILE_COUNT 0x100

// the bits of FLAGS
#define FILE_READING 0x1
#define FILE_READ_DONE 0x2
// the thread closes it
#define FILE_CLOSING 0x8
#define FILE_READ_ERROR 0x20
// after an error, nothing is read from it any more
#define FILE_BROKEN 0x80
#define FILE_IN_USE 0x8000

typedef struct File {
  char NAME[0x40];
  DVDFileInfo fi;
  // where the next piece goes
  u8 *BUFFER;
  s32 BYTES_LEFT;
  // where the read began in the file, and how much of it is there
  s32 OFFSET;
  s32 BYTES_READ;
  // called when the read is over, NULL for none
  void (*ON_DONE)(s32, DVDFileInfo *);
  u16 FLAGS;
  // files with a low one are read first, and only those with 0 in one piece
  u16 PRIORITY;
  // nothing reads it
  u16 F94;
  u8 PAD96[2];
} File;
extern File *DISC_FILES;
PORT_LAYOUT(FileNativeLayout, sizeof(File) == 0x98 && PORT_OFFSET(File, fi) == 0x40)
#ifdef PORT_AURORA
PORT_DISC_CHECK(PORT_OFFSET(File, BUFFER) == PORT_OFFSET(File, fi) + sizeof(DVDFileInfo))
#endif

#ifndef __MWERKS__
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#endif
// asks for the read. the thread that reads looks at the file as soon as FILE_READING is set, so with threads side by side that comes
// last. the original clears FILE_READ_DONE after it, which could wipe the answer of a quick read, and the wait for it never ended
static inline void port_disc_file_ask(File *READ, void (*ON_DONE)(s32, DVDFileInfo *)) {
  READ->ON_DONE = ON_DONE;
  READ->BYTES_READ = 0;
  READ->FLAGS &= ~FILE_READ_DONE;
#ifdef FEPOR_RUNTIME
  // keeps the compiler from moving the lines above behind the next one
  fepor_poll_kick();
#endif
  READ->FLAGS |= FILE_READING;
#ifdef FEPOR_RUNTIME
  fepor_poll_kick();
#endif
}
#endif

#endif
