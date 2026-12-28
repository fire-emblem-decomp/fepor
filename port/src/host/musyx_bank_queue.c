// the queue of sound banks the sound thread loads, as musyx keeps it: up to 16 entries, the next one first and 0 where it is empty.
// the thread that asks for a bank and the one that loads it run at once on the host
#include <dolphin/os.h>
#include <string.h>

#include "game/port_audio.h"
#include "game/port_runtime.h"

int fepor_audio_bank_front(const int QUEUE[16]) {
  const BOOL LEVEL = OSDisableInterrupts();
  const int ENTRY = QUEUE[0];
  OSRestoreInterrupts(LEVEL);
  return ENTRY;
}

int fepor_audio_bank_pending(const int QUEUE[16], int ENTRY) {
  const BOOL LEVEL = OSDisableInterrupts();
  int PENDING = 0;
  for (unsigned i = 0; i < 16; ++i) {
    if (ENTRY < 0 ? QUEUE[i] != 0 : QUEUE[i] == ENTRY) {
      PENDING = 1;
      break;
    }
  }
  OSRestoreInterrupts(LEVEL);
  return PENDING;
}

void fepor_audio_bank_complete(int QUEUE[16], int ENTRY) {
  // an empty poll must not remove a request published after the poll
  if (ENTRY == 0) {
    return;
  }
  const BOOL LEVEL = OSDisableInterrupts();
  // the producer can replace the head while the worker reads the dvd
  if (QUEUE[0] == ENTRY) {
    memmove(QUEUE, QUEUE + 1, 15 * sizeof(*QUEUE));
    QUEUE[15] = 0;
  }
  OSRestoreInterrupts(LEVEL);
  // the queue may hold another bank, so the sound thread's next yield must not sleep
  fepor_poll_kick();
}
