// the gba link without a gba: every port answers that nothing is connected, which the link screens can show
#include <gba.h>

static s32 disconnected(u8 *STATUS) {
  if (STATUS) {
    *STATUS = 0;
  }
  return GBA_NOT_READY;
}

void GBAInit(void) {}

s32 GBAGetStatus(s32 CHANNEL, u8 *STATUS) {
  (void)CHANNEL;
  return disconnected(STATUS);
}

s32 GBAReset(s32 CHANNEL, u8 *STATUS) {
  (void)CHANNEL;
  return disconnected(STATUS);
}

s32 GBAGetProcessStatus(s32 CHANNEL, u8 *PERCENT) {
  (void)CHANNEL;
  return disconnected(PERCENT);
}

s32 GBARead(s32 CHANNEL, u8 *DEST, u8 *STATUS) {
  (void)CHANNEL;
  (void)DEST;
  return disconnected(STATUS);
}

s32 GBAWrite(s32 CHANNEL, u8 *SOURCE, u8 *STATUS) {
  (void)CHANNEL;
  (void)SOURCE;
  return disconnected(STATUS);
}

s32 GBAJoyBootAsync(s32 CHANNEL, s32 COLOR, s32 SPEED, u8 *PROGRAM, s32 LENGTH, u8 *STATUS,
                   GBACallback CALLBACK) {
  (void)CHANNEL;
  (void)COLOR;
  (void)SPEED;
  (void)PROGRAM;
  (void)LENGTH;
  (void)CALLBACK;
  return disconnected(STATUS);
}
