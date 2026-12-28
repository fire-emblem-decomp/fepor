// how the map camera stood, SavedMapCamera (0x10 bytes): vm_CopyMapCamera stores it, vm_PastMapCamera and vm_InstantPastMapCamera bring
// it back while valid is set. EventMapCameraForget clears valid at start up
#ifndef GAME_SAVED_MAP_CAMERA_H
#define GAME_SAVED_MAP_CAMERA_H
typedef struct CamSave8033AE90 {
  u8 valid;
  u8 pad1[3];
  f32 YAW;
  f32 PITCH;
  f32 DISTANCE;
} CamSave8033AE90;

// layout check, a negative array size is a compile error
PORT_LAYOUT(CamSave8033AE90_layout_check,
  (sizeof(CamSave8033AE90) == 0x10 && PORT_OFFSET(CamSave8033AE90, YAW) == 4 && PORT_OFFSET(CamSave8033AE90, DISTANCE) == 0xC))

extern CamSave8033AE90 SavedMapCamera;
#endif
