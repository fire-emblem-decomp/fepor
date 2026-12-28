#include "m2c/m2c_prelude.h"
#ifdef PORT_AURORA
#include "game/port_runtime.h"
#define DVDReadPrio fepor_dvd_read_prio
#endif
#include "game/gfx/thp_queues.h"
#include "game/proto/thp_player.h"
#include "game/proto/thp_read.h"
#pragma force_active off
#pragma use_lmw_stmw on

// the thread that reads the frames of a movie from the disc, from the player in the sdk (THPRead.c)

#ifdef PORT_GAME_SDK
s32 DVDReadPrio(void *FILE, void *DATA, s32 SIZE, s32 OFFSET, s32 PRIORITY);
#endif

#define STACK_SIZE 0x1000

OSMessageQueue THPFreeReadQueue;
OSMessageQueue THPReadedQueue;
OSMessageQueue THPReadedQueue2;
static OSMessage FREE_MESSAGES[THP_READ_BUFFERS];
static OSMessage READ_MESSAGES[THP_READ_BUFFERS];
static OSMessage READ_MESSAGES_2[THP_READ_BUFFERS];
OSThread THPReadThread;
static u8 STACK[STACK_SIZE];
// whether there is a thread
extern s32 THPReadThreadCreated;

// keeps them in this order, the function itself is stripped
static void order_pad(void **P) {
  P[0] = &THPFreeReadQueue;
  P[1] = &THPReadedQueue;
  P[2] = &THPReadedQueue2;
  P[3] = FREE_MESSAGES;
  P[4] = READ_MESSAGES;
  P[5] = READ_MESSAGES_2;
  P[6] = &THPReadThread;
  P[7] = STACK;
}

// PopFreeReadBuffer of the sdk
static inline THPReadBuffer *pop_free_buffer(void) {
  OSMessage MESSAGE;

#ifdef PORT_AURORA
  if (!OSReceiveMessage(&THPFreeReadQueue, &MESSAGE, OS_MESSAGE_BLOCK)) return NULL;
#else
  OSReceiveMessage(&THPFreeReadQueue, &MESSAGE, OS_MESSAGE_BLOCK);
#endif
  return MESSAGE;
}

#pragma force_active on

// Reader of the sdk. a frame starts with the size of the next one
void *THPReader(void *PARAMETER) {
  s32 OFFSET;
  s32 SIZE;
  s32 NUMBER;
  THPReadBuffer *BUFFER;
  s32 RESULT;
  u32 PLACE;

  NUMBER = 0;
  OFFSET = THPActivePlayer.initOffset;
  SIZE = THPActivePlayer.initReadSize;
  while (1) {
    BUFFER = pop_free_buffer();
#ifdef PORT_AURORA
    if (BUFFER == NULL) return NULL;
#endif
    RESULT = DVDReadPrio(&THPActivePlayer.fileInfo, BUFFER->ptr, SIZE, OFFSET, 2);
    if (RESULT != SIZE) {
      if (RESULT == -1) {
        THPActivePlayer.dvdError = -1;
      }
      if (NUMBER == 0) {
        PrepareReady(0);
      }
      OSSuspendThread(&THPReadThread);
#ifdef PORT_AURORA
      if (fepor_thread_cancelled()) return NULL;
#endif
    }
    BUFFER->frameNumber = NUMBER;
    OSSendMessage(&THPReadedQueue, BUFFER, OS_MESSAGE_BLOCK);
    OFFSET += SIZE;
    SIZE = (s32)PORT_RD32(u32, ((ThpFrame *)BUFFER->ptr)->NEXT_SIZE);
    PLACE = (NUMBER + THPActivePlayer.initReadFrame) % THPActivePlayer.header.numFrames;
    if (PLACE == THPActivePlayer.header.numFrames - 1) {
      if (THPActivePlayer.playFlag & THP_LOOPS) {
        OFFSET = THPActivePlayer.header.movieDataOffsets;
      } else {
        OSSuspendThread(&THPReadThread);
#ifdef PORT_AURORA
        if (fepor_thread_cancelled()) return NULL;
#endif
      }
    }
    NUMBER++;
  }
}

void ReadThreadCancel(void) {
  if (THPReadThreadCreated != 0) {
    OSCancelThread(&THPReadThread);
#ifdef PORT_AURORA
    fepor_join_cancelled_thread(&THPReadThread);
#endif
    THPReadThreadCreated = 0;
  }
}

void ReadThreadStart(void) {
  if (THPReadThreadCreated != 0) {
    OSResumeThread(&THPReadThread);
  }
}

s32 CreateReadThread(s32 PRIORITY) {
  if (OSCreateThread(&THPReadThread, THPReader, NULL, STACK + STACK_SIZE, STACK_SIZE, PRIORITY, 1) == 0) {
    return 0;
  }
  OSInitMessageQueue(&THPFreeReadQueue, FREE_MESSAGES, THP_READ_BUFFERS);
  OSInitMessageQueue(&THPReadedQueue, READ_MESSAGES, THP_READ_BUFFERS);
  OSInitMessageQueue(&THPReadedQueue2, READ_MESSAGES_2, THP_READ_BUFFERS);
  THPReadThreadCreated = 1;
  return 1;
}
#pragma force_active off
