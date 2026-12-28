#include <dolphin/dolphin.h>
#include <dolphin/mtx/mtx44ext.h>
#include <dolphin/gx/GXAurora.h>
#include <atomic>
#include <cmath>
#include <utility>
#include <string.h>

#include "game/port_audio.h"
#include "game/port_video_mode.h"
#include "game/port_boot.h"
#include "game/port_dc1.h"
#include "game/port_wide.h"

// adapted from dusklight src/dusk/stubs.cpp
static std::atomic<u32> RETRACE_COUNT{};
static std::atomic<VIRetraceCallback> PRE_RETRACE{};
static std::atomic<VIRetraceCallback> POST_RETRACE{};

extern "C" {
u32 VIGetRetraceCount(void) {
  return RETRACE_COUNT.load();
}

u32 VIGetNextField(void) {
  return 0;
}

void VISetBlack(BOOL BLACK) {
  (void)BLACK;
}

void VISetNextFrameBuffer(void *FRAMEBUFFER) {
  (void)FRAMEBUFFER;
}

void VIWaitForRetrace(void) {
  if (!fepor_wait_retrace()) {
    return;
  }
  u32 COUNT = RETRACE_COUNT.fetch_add(1) + 1;
  VIRetraceCallback PRE = PRE_RETRACE.load();
  if (PRE) {
    PRE(COUNT);
  }
  fepor_latch_video_format();
  fepor_audio_retrace();
  VIRetraceCallback CALLBACK = POST_RETRACE.load();
  if (CALLBACK) {
    CALLBACK(COUNT);
  }
  fepor_run_retrace_threads();
}

u32 VIGetDTVStatus(void) {
  return 0;
}

VIRetraceCallback VISetPreRetraceCallback(VIRetraceCallback CALLBACK) {
  return PRE_RETRACE.exchange(CALLBACK);
}

VIRetraceCallback VISetPostRetraceCallback(VIRetraceCallback CALLBACK) {
  return POST_RETRACE.exchange(CALLBACK);
}

void GXAbortFrame(void) {}

void *GXGetFifoBase(const GXFifoObj *FIFO) {
  (void)FIFO;
  return nullptr;
}

u32 GXGetFifoSize(const GXFifoObj *FIFO) {
  (void)FIFO;
  return 0;
}

void GXSetGPMetric(GXPerf0 PERF0, GXPerf1 PERF1) {
  (void)PERF0;
  (void)PERF1;
}

void GXReadGPMetric(u32 *COUNT0, u32 *COUNT1) {
  *COUNT0 = 0;
  *COUNT1 = 0;
}

void GXClearGPMetric(void) {}

u32 GXGetOverflowCount(void) {
  return 0;
}

void GXReadXfRasMetric(u32 *WAIT_IN, u32 *WAIT_OUT, u32 *BUSY, u32 *CLOCKS) {
  *WAIT_IN = *WAIT_OUT = *BUSY = *CLOCKS = 0;
}

// the game reads one point a frame, the sun behind the battle's lens flare. the gpu's answer arrives some frames later,
// so a call returns the newest one that is in and asks for the next. without readback (msaa, no renderer) nothing hides the sun
void GXPeekZ(u16 X, u16 Y, u32 *DEPTH) {
  static AuroraReadbackStream STREAM;
  static u32 LAST = GX_MAX_Z24;
  if (!STREAM) STREAM = AuroraReadbackCreateStream();
  u32 VALUE = 0;
  AuroraReadbackDest RESULT = {0, &VALUE, sizeof(VALUE), GX_FALSE};
  const bool ANSWERED = AuroraReadbackGet(STREAM, &RESULT, 1) && RESULT.found;
  if (ANSWERED) LAST = VALUE;
  // the game counts in its own 608 columns, a wide picture has more of them
  const u16 COLUMN = static_cast<u16>(X * fepor_wide_width() / 608);
  const AuroraReadbackPeekRequest POINT = {0, AURORA_READBACK_PEEK_Z, COLUMN, Y};
  if (!AuroraReadbackCapturePeeks(STREAM, &POINT, 1)) LAST = GX_MAX_Z24;
  *DEPTH = LAST;
  port_dc1_peek(ANSWERED);
}

void GXInitFogAdjTable(GXFogAdjTable *TABLE, u16 WIDTH, const f32 PROJECTION[4][4]) {
  (void)WIDTH;
  (void)PROJECTION;
  for (int i = 0; i < 10; i++) {
    TABLE->r[i] = 0x100;
  }
}

void PSMTX44Copy(const Mtx44 SOURCE, Mtx44 DEST) {
  memmove(DEST, SOURCE, sizeof(Mtx44));
}

void C_MTX44Concat(const Mtx44 LEFT, const Mtx44 RIGHT, Mtx44 DEST) {
  Mtx44 RESULT;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      RESULT[i][j] = LEFT[i][0] * RIGHT[0][j] + LEFT[i][1] * RIGHT[1][j] +
                      LEFT[i][2] * RIGHT[2][j] + LEFT[i][3] * RIGHT[3][j];
    }
  }
  PSMTX44Copy(RESULT, DEST);
}

void PSMTX44Concat(const Mtx44 LEFT, const Mtx44 RIGHT, Mtx44 DEST) {
  C_MTX44Concat(LEFT, RIGHT, DEST);
}

void C_MTX44MultVec(const Mtx44 MATRIX, const Vec *SOURCE, Vec *DEST) {
  const f32 X = SOURCE->x;
  const f32 Y = SOURCE->y;
  const f32 Z = SOURCE->z;
  f32 RESULT[4];
  for (int i = 0; i < 4; i++) {
    RESULT[i] = MATRIX[i][0] * X + MATRIX[i][1] * Y + MATRIX[i][2] * Z + MATRIX[i][3];
  }
  DEST->x = RESULT[0] / RESULT[3];
  DEST->y = RESULT[1] / RESULT[3];
  DEST->z = RESULT[2] / RESULT[3];
}

void PSMTX44MultVec(const Mtx44 MATRIX, const Vec *SOURCE, Vec *DEST) {
  C_MTX44MultVec(MATRIX, SOURCE, DEST);
}

u32 C_MTX44Inverse(const Mtx44 SOURCE, Mtx44 DEST) {
  f32 ROWS[4][8]{};
  for (int i = 0; i < 4; i++) {
    memcpy(ROWS[i], SOURCE[i], sizeof(Mtx44) / 4);
    ROWS[i][i + 4] = 1.0f;
  }

  for (int i = 0; i < 4; i++) {
    int PIVOT = i;
    for (int j = i + 1; j < 4; j++) {
      if (std::fabs(ROWS[j][i]) > std::fabs(ROWS[PIVOT][i])) {
        PIVOT = j;
      }
    }
    if (ROWS[PIVOT][i] == 0.0f) {
      return 0;
    }
    std::swap(ROWS[i], ROWS[PIVOT]);

    const f32 DIVISOR = ROWS[i][i];
    for (f32 &COEFFICIENT : ROWS[i]) {
      COEFFICIENT /= DIVISOR;
    }
    for (int j = 0; j < 4; j++) {
      if (j != i) {
        const f32 FACTOR = ROWS[j][i];
        for (int k = 0; k < 8; k++) {
          ROWS[j][k] -= FACTOR * ROWS[i][k];
        }
      }
    }
  }

  for (int i = 0; i < 4; i++) {
    memcpy(DEST[i], ROWS[i] + 4, sizeof(Mtx44) / 4);
  }
  return 1;
}
}
