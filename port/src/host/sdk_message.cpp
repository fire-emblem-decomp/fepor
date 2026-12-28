// the SDK's message queues over the threads of sdk_thread.cpp
#include <dolphin/os.h>
#include <dolphin/os/OSMessage.h>
#include "game/port_runtime.h"

void OSInitMessageQueue(OSMessageQueue *QUEUE, OSMessage *MESSAGES, s32 COUNT) {
  const BOOL INTERRUPTS = OSDisableInterrupts();
  *QUEUE = {};
  QUEUE->msgArray = MESSAGES;
  QUEUE->msgCount = COUNT;
  OSRestoreInterrupts(INTERRUPTS);
}

BOOL OSSendMessage(OSMessageQueue *QUEUE, OSMessage MESSAGE, s32 FLAGS) {
  const BOOL INTERRUPTS = OSDisableInterrupts();
  while (QUEUE->msgCount > 0 && QUEUE->usedCount >= QUEUE->msgCount &&
         (FLAGS & OS_MESSAGE_BLOCK) && !fepor_thread_cancelled()) {
    OSSleepThread(&QUEUE->queueSend);
  }
  if (QUEUE->usedCount >= QUEUE->msgCount || fepor_thread_cancelled()) {
    OSRestoreInterrupts(INTERRUPTS);
    return FALSE;
  }

  const s32 INDEX = (QUEUE->firstIndex + QUEUE->usedCount) % QUEUE->msgCount;
  QUEUE->msgArray[INDEX] = MESSAGE;
  QUEUE->usedCount++;
  OSWakeupThread(&QUEUE->queueReceive);
  OSRestoreInterrupts(INTERRUPTS);
  return TRUE;
}

BOOL OSReceiveMessage(OSMessageQueue *QUEUE, OSMessage *MESSAGE, s32 FLAGS) {
  const BOOL INTERRUPTS = OSDisableInterrupts();
  while (QUEUE->msgCount > 0 && QUEUE->usedCount == 0 &&
         (FLAGS & OS_MESSAGE_BLOCK) && !fepor_thread_cancelled()) {
    OSSleepThread(&QUEUE->queueReceive);
  }
  if (QUEUE->usedCount == 0 || fepor_thread_cancelled()) {
    OSRestoreInterrupts(INTERRUPTS);
    return FALSE;
  }

  if (MESSAGE) {
    *MESSAGE = QUEUE->msgArray[QUEUE->firstIndex];
  }
  QUEUE->firstIndex = (QUEUE->firstIndex + 1) % QUEUE->msgCount;
  QUEUE->usedCount--;
  OSWakeupThread(&QUEUE->queueSend);
  OSRestoreInterrupts(INTERRUPTS);
  return TRUE;
}
