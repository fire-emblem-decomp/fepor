#include "m2c/m2c_prelude.h"
#include "game/proto/menu_command_functions.h"
#include "game/system/proc_record.h"
#include "game/proto/map_camera.h"

// PROC_CMD_WAIT_FOR_MAP_CAMERA
PORT_C_ENTRY u8 ProcCmdWaitForMapCamera(Proc802B0BB8 *PROC) {
  if ((u8)MapCameraIsMoving(0) != 0) {
    return 0;
  }
  PROC->PC += 1;
  return 1;
}
