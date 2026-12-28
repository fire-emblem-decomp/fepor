#ifndef GAME_UNIT_SHADOW_VECTORS_H
#define GAME_UNIT_SHADOW_VECTORS_H
#include "game/vec3.h"
#include "game/gxcolor.h"

// the constants of the shadows and rings under the units: straight down on a point of the map
typedef struct CameraVectors80273858 {
  char *KEYS[7];
  Vec AT;
  // one above it
  Vec FROM;
  Vec UP;
} CameraVectors80273858;

typedef struct CameraColors80273898 {
  GXColor COLORS[4];
} CameraColors80273898;

typedef struct CameraShadow80273898 {
  Vec BASE;
  // along the x axis, and room for the way from one foot to the other
  Vec AXIS;
  Vec WAY;
  Vec STEP;
  // the ring of each army
  CameraColors80273898 RINGS;
} CameraShadow80273898;

PORT_LAYOUT(CameraVectors80273858Size, sizeof(CameraVectors80273858) == 0x40)
PORT_LAYOUT(CameraShadow80273898Size, sizeof(CameraShadow80273898) == 0x40)

// the native code reaches the second record from the first, on the host they are two objects
#ifdef __MWERKS__
typedef struct UnitMarks80273858 {
  CameraVectors80273858 VIEW;
  CameraShadow80273898 SHADOW;
} UnitMarks80273858;
extern UnitMarks80273858 lbl_80273858;
extern const Vec lbl_80273898;
#define VIEW_80273858(MARKS) ((MARKS)->VIEW)
#define SHADOW_80273858(MARKS) ((MARKS)->SHADOW)
#define BASE_80273898 lbl_80273898
#else
PORT_C_BEGIN
extern CameraVectors80273858 lbl_80273858;
extern const CameraShadow80273898 lbl_80273898;
PORT_C_END
typedef CameraVectors80273858 UnitMarks80273858;
#define VIEW_80273858(MARKS) (*(MARKS))
#define SHADOW_80273858(MARKS) (lbl_80273898)
#define BASE_80273898 (lbl_80273898.BASE)
#endif
#endif
