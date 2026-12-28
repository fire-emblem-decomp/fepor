// graphics.widescreen: the map camera and where the wide picture lands on the map (see game/port_wide.h)
#include "m2c/m2c_prelude.h"
#include "game/gfx/camera_record.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/GCamera.h"
#include "game/port_wide.h"

#include <cmath>

namespace {

// the camera's axes as C_MTXLookAt builds them: Z points back from the target, X to the right of the picture
struct Axes {
  float X[3], Y[3], Z[3];
};

float dot3(const float *A, const float *B) { return A[0] * B[0] + A[1] * B[1] + A[2] * B[2]; }

void cross3(const float *A, const float *B, float *OUT) {
  OUT[0] = A[1] * B[2] - A[2] * B[1];
  OUT[1] = A[2] * B[0] - A[0] * B[2];
  OUT[2] = A[0] * B[1] - A[1] * B[0];
}

void normalise3(float *V) {
  const float LENGTH = std::sqrt(dot3(V, V));
  if (LENGTH > 0.0f) {
    V[0] /= LENGTH;
    V[1] /= LENGTH;
    V[2] /= LENGTH;
  }
}

Axes camera_axes(const Cam80375590 *CAMERA) {
  Axes A;
  A.Z[0] = CAMERA->pos.x - CAMERA->at.x;
  A.Z[1] = CAMERA->pos.y - CAMERA->at.y;
  A.Z[2] = CAMERA->pos.z - CAMERA->at.z;
  normalise3(A.Z);
  const float UP[3] = {CAMERA->up.x, CAMERA->up.y, CAMERA->up.z};
  cross3(UP, A.Z, A.X);
  normalise3(A.X);
  cross3(A.Z, A.X, A.Y);
  return A;
}

float LAST_SHIFT_X = 0.0f;
float LAST_SHIFT_Y = 0.0f;

struct Extent {
  float MIN_X = 1e30f, MAX_X = -1e30f, MIN_Y = 1e30f, MAX_Y = -1e30f;
  void add(float X, float Y) {
    MIN_X = std::fmin(MIN_X, X);
    MAX_X = std::fmax(MAX_X, X);
    MIN_Y = std::fmin(MIN_Y, Y);
    MAX_Y = std::fmax(MAX_Y, Y);
  }
};

// how far to move the view along one map axis, 0 to LENGTH. LOW and HIGH are the wide view's extent and MID_LOW and
// MID_HIGH the original's. the view moves to take the map edges off the wide view, but never by more than the wide
// view reaches past the original's (void the original shows too stays), and it centres a map the view is wider than
float axis_shift(float LOW, float HIGH, float MID_LOW, float MID_HIGH, float LENGTH) {
  const float EXTRA_LOW = std::fmax(0.0f, MID_LOW - LOW);
  const float EXTRA_HIGH = std::fmax(0.0f, HIGH - MID_HIGH);
  const float NEED_UP = -LOW;
  const float NEED_DOWN = HIGH - LENGTH;
  float SHIFT;
  if (NEED_UP <= -NEED_DOWN) SHIFT = std::fmin(std::fmax(0.0f, NEED_UP), -NEED_DOWN);
  else SHIFT = (NEED_UP - NEED_DOWN) * 0.5f;
  return std::fmin(std::fmax(SHIFT, -EXTRA_HIGH), EXTRA_LOW);
}

} // namespace

extern "C" {

int fepor_wide_ground_point(const Cam80375590 *CAMERA, float PX, float PY, float *X, float *Y) {
  const Axes A = camera_axes(CAMERA);
  // the projection is centred in a viewport of (640 + 2 PAD) by 480, and the picture is its top left part
  const float HALF_W = 320.0f + static_cast<float>(fepor_wide_pad());
  const float COT = 1.0f / std::tan(CAMERA->FIELD_OF_VIEW * 0.5f * 3.14159265f / 180.0f);
  const float SX = (PX - HALF_W) / 240.0f / COT;
  const float SY = (240.0f - PY) / 240.0f / COT;
  float D[3];
  for (int i = 0; i < 3; ++i) D[i] = A.X[i] * SX + A.Y[i] * SY - A.Z[i];
  if (std::fabs(D[2]) < 1e-6f) return 0;
  const float T = (CAMERA->at.z - CAMERA->pos.z) / D[2];
  if (T <= 0.0f) return 0;
  *X = CAMERA->pos.x + D[0] * T;
  *Y = CAMERA->pos.y + D[1] * T;
  return 1;
}

void fepor_wide_map_clamp(Cam80375590 *CAMERA, float MAP_W, float MAP_H) {
  const int P = fepor_wide_pad();
  LAST_SHIFT_X = 0.0f;
  LAST_SHIFT_Y = 0.0f;
  if (!P || MAP_W < 1.0f || MAP_H < 1.0f) return;
  const float WIDTH = 608.0f + 2.0f * static_cast<float>(P);
  const float PAD = static_cast<float>(P);
  // the ground under the corners of the whole picture (wide) and of its middle 608 pixels, the original's view
  const float PIXELS[2][4][2] = {{{0, 0}, {WIDTH, 0}, {0, 448}, {WIDTH, 448}},
                                 {{PAD, 0}, {PAD + 608.0f, 0}, {PAD, 448}, {PAD + 608.0f, 448}}};
  Extent WIDE;
  Extent MID;
  for (int k = 0; k < 2; ++k) {
    Extent &E = k ? MID : WIDE;
    for (int i = 0; i < 4; ++i) {
      float X;
      float Y;
      if (!fepor_wide_ground_point(CAMERA, PIXELS[k][i][0], PIXELS[k][i][1], &X, &Y)) return;
      E.add(X, Y);
    }
  }
  const float DX = axis_shift(WIDE.MIN_X, WIDE.MAX_X, MID.MIN_X, MID.MAX_X, MAP_W);
  const float DY = axis_shift(WIDE.MIN_Y, WIDE.MAX_Y, MID.MIN_Y, MID.MAX_Y, MAP_H);
  CAMERA->pos.x += DX;
  CAMERA->at.x += DX;
  CAMERA->pos.y += DY;
  CAMERA->at.y += DY;
  LAST_SHIFT_X = DX;
  LAST_SHIFT_Y = DY;
}

void fepor_wide_last_shift(float *X, float *Y) {
  *X = LAST_SHIFT_X;
  *Y = LAST_SHIFT_Y;
}

// the screen camera keeps its viewport and scissor width from when the game built it (and the projection from the last scene
// that set it up), so a change of the pad at run time left it at the old width. called at the start of every game frame:
// when a full screen camera is not at the current width, the game's own reset of the screen camera sets it again
void fepor_wide_screen_camera_refresh(void) {
  const Cam80375590 *CAMERA = CameraGet();
  if (CAMERA == nullptr || CAMERA->VIEWPORT[3] != 480.0f || CAMERA->SCISSOR[3] != 0x1C0 || CAMERA->VIEWPORT[2] < 640.0f) return;
  if (CAMERA->VIEWPORT[2] == 640.0f + 2.0f * static_cast<float>(fepor_wide_pad())) return;
  CameraRestore(nullptr);
}

}
