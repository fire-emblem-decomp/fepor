#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"

#include "game/gfx/camera_record.h"

// empties the draw lists of a camera, NULL for the one in use
void CameraClearDrawLists(void *WHICH) {
  Cam80375590 *CAMERA;

  CAMERA = (Cam80375590 *)WHICH;
  if (CAMERA == NULL) {
    CAMERA = lbl_80375590;
  }
  if (CAMERA != NULL) {
    CAMERA->count = 0;
    CAMERA->lists[0][0] = NULL;
    CAMERA->lists[1][0] = NULL;
    CAMERA->lists[2][0] = NULL;
    CAMERA->lists[3][0] = NULL;
    CAMERA->lists[4][0] = NULL;
    CAMERA->lists[0][1] = NULL;
    CAMERA->lists[1][1] = NULL;
    CAMERA->lists[2][1] = NULL;
    CAMERA->lists[3][1] = NULL;
    CAMERA->lists[4][1] = NULL;
    CAMERA->lists[0][2] = NULL;
    CAMERA->lists[1][2] = NULL;
    CAMERA->lists[2][2] = NULL;
    CAMERA->lists[3][2] = NULL;
    CAMERA->lists[4][2] = NULL;
    CAMERA->lists[0][3] = NULL;
    CAMERA->lists[1][3] = NULL;
    CAMERA->lists[2][3] = NULL;
    CAMERA->lists[3][3] = NULL;
    CAMERA->lists[4][3] = NULL;
    CAMERA->lists[0][4] = NULL;
    CAMERA->lists[1][4] = NULL;
    CAMERA->lists[2][4] = NULL;
    CAMERA->lists[3][4] = NULL;
    CAMERA->lists[4][4] = NULL;
  }
}
