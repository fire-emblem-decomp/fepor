#include "m2c/m2c_prelude.h"
#include "game/proto/interpolation.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/tex_db.h"
#include "game/widget/widget_record.h"
#include "game/widget/interp_functions.h"
#include "game/vec3.h"

#ifdef PORT_GAME_SDK
f32 PSVECDistance(Vec *, Vec *);
s32 strcmp(const char *, const char *);
#endif
extern const f32 lbl_80378230; // 0
// the numbers of F20, 0.02, -0.08 and 0.2, and 0.006, -0.01 and 0.6
extern const f32 lbl_80378240;
extern const f32 lbl_80378244;
extern const f32 lbl_80378248;
extern const f32 lbl_8037824C;
extern const f32 lbl_80378250;
extern const f32 lbl_80378254;

// sends the vector to X, Y and Z in this many ticks, on a curve that would go on to the second point. 0 ticks puts it there at once
void InterpMoveAlong(Interp800DF95C *STATE, s32 TICKS, f32 X, f32 Y, f32 Z, f32 NEXT_X, f32 NEXT_Y, f32 NEXT_Z) {
  Vec HERE;
  Vec THERE;
  if (TICKS == 0) {
    STATE->BEFORE.x = X;
    STATE->BEFORE.y = Y;
    STATE->BEFORE.z = Z;
    STATE->FROM.x = X;
    STATE->FROM.y = Y;
    STATE->FROM.z = Z;
  } else {
    STATE->BEFORE.x = STATE->FROM.x;
    STATE->BEFORE.y = STATE->FROM.y;
    STATE->BEFORE.z = STATE->FROM.z;
    STATE->FROM.x = STATE->NOW.x;
    STATE->FROM.y = STATE->NOW.y;
    STATE->FROM.z = STATE->NOW.z;
  }
  STATE->TO.x = X;
  STATE->TO.y = Y;
  STATE->TO.z = Z;
  STATE->AFTER.x = NEXT_X;
  STATE->AFTER.y = NEXT_Y;
  STATE->AFTER.z = NEXT_Z;
  STATE->TARGET.x = X;
  STATE->TARGET.y = Y;
  STATE->TARGET.z = Z;
  STATE->TICKS_LEFT = TICKS;
  STATE->TICKS = TICKS;
  if (TICKS == 0) {
    STATE->NOW.x = STATE->TARGET.x;
    STATE->NOW.y = STATE->TARGET.y;
    STATE->NOW.z = STATE->TARGET.z;
  } else {
    f32 DISTANCE;
    HERE.x = STATE->NOW.x;
    HERE.y = STATE->NOW.y;
    HERE.z = STATE->NOW.z;
    THERE.x = STATE->TARGET.x;
    THERE.y = STATE->TARGET.y;
    THERE.z = STATE->TARGET.z;
    DISTANCE = PSVECDistance(&THERE, &HERE);
    if (lbl_80378230 == DISTANCE) {
      STATE->TICKS_LEFT = 0;
    } else {
      STATE->SPEED = DISTANCE / STATE->TICKS;
    }
  }
}

// whether a widget has this name
#ifdef __MWERKS__
s32 WidgetHasName(void *OBJECT, const char *NAME) {
  Widget800DFFEC *WIDGET = (Widget800DFFEC *)OBJECT;
#else
s32 WidgetHasName(const Widget800DFFEC *WIDGET, const char *NAME) {
#endif
  return strcmp(StrChars(&WIDGET->NAME), NAME) == 0;
}

// whether a widget is of this class
#ifdef __MWERKS__
s32 WidgetIsOfClass(void *OBJECT, const char *CLASS) {
  Widget800DFFEC *WIDGET = (Widget800DFFEC *)OBJECT;
#else
s32 WidgetIsOfClass(const Widget800DFFEC *WIDGET, const char *CLASS) {
#endif
  return strcmp(StrChars(&WIDGET->CLASS), CLASS) == 0;
}

// a tick of the way
void InterpUpdate(Interp800DF95C *STATE) {
  f32 PART;
  f32 TICKS;
  s32 LEFT;

  if ((s32)STATE->TICKS_LEFT > 0) {
    if (STATE->NOW.x == STATE->TARGET.x && STATE->NOW.y == STATE->TARGET.y && STATE->NOW.z == STATE->TARGET.z) {
      STATE->TICKS_LEFT = 0;
      return;
    }
    STATE->TICKS_LEFT--;
    LEFT = STATE->TICKS_LEFT;
    if (LEFT <= 0) {
      STATE->TICKS_LEFT = 0;
      STATE->NOW.x = STATE->TARGET.x;
      STATE->NOW.y = STATE->TARGET.y;
      STATE->NOW.z = STATE->TARGET.z;
      return;
    }
    TICKS = STATE->TICKS;
    PART = (TICKS - (f32)LEFT) / TICKS;
    STATE->NOW.x = SplineBetween(STATE->BEFORE.x, STATE->FROM.x, STATE->TO.x, STATE->AFTER.x, PART);
    STATE->NOW.y = SplineBetween(STATE->BEFORE.y, STATE->FROM.y, STATE->TO.y, STATE->AFTER.y, PART);
    STATE->NOW.z = SplineBetween(STATE->BEFORE.z, STATE->FROM.z, STATE->TO.z, STATE->AFTER.z, PART);
  }
}

// copies one, two or three numbers of a vector
void CopyFloat(f32 *SOURCE, f32 *DEST) {
  *DEST = *SOURCE;
}

void CopyVec2(void *SOURCE, f32 *X, f32 *Y, f32 UNUSED_Z) {
  const InterpVec800DF95C *VECTOR = SOURCE;
  *X = VECTOR->x;
  *Y = VECTOR->y;
}

void CopyVec3(void *SOURCE, void *DEST) {
  const InterpVec800DF95C *FROM = SOURCE;
  InterpVec800DF95C *TO = DEST;
  TO->x = FROM->x;
  TO->y = FROM->y;
  TO->z = FROM->z;
}

// sends the vector to a point where it stops
void InterpMoveTo(Interp800DF95C *STATE, f32 X, f32 Y, f32 Z, s32 TICKS) {
  InterpMoveAlong(STATE, TICKS, X, Y, Z, X, Y, Z);
}

// puts the vector somewhere at once
void InterpSet(void *OBJECT, f32 X, f32 Y, f32 Z) {
  Interp800DF95C *STATE = OBJECT;
  STATE->TARGET.x = X;
  STATE->TARGET.y = Y;
  STATE->TARGET.z = Z;
  STATE->NOW.x = X;
  STATE->NOW.y = Y;
  STATE->NOW.z = Z;
}

// a new vector at this place
void InterpInitAt(Interp800DF95C *STATE, f32 X, f32 Y, f32 Z) {
  STATE->TARGET.x = X;
  STATE->NOW.x = X;
  STATE->TARGET.y = Y;
  STATE->NOW.y = Y;
  STATE->TARGET.z = Z;
  STATE->NOW.z = Z;
  STATE->TICKS = lbl_80378230;
  STATE->SPEED = lbl_80378230;
  STATE->F20.x = lbl_80378240;
  STATE->F20.y = lbl_80378244;
  STATE->F20.z = lbl_80378248;
  STATE->TICKS_LEFT = 0;
  STATE->AFTER.x = X;
  STATE->TO.x = X;
  STATE->FROM.x = X;
  STATE->BEFORE.x = X;
  STATE->AFTER.y = Y;
  STATE->TO.y = Y;
  STATE->FROM.y = Y;
  STATE->BEFORE.y = Y;
  STATE->AFTER.z = Z;
  STATE->TO.z = Z;
  STATE->FROM.z = Z;
  STATE->BEFORE.z = Z;
}

// a new vector at 0
void InterpInit(Interp800DF95C *STATE) {
  STATE->TARGET.x = STATE->TARGET.y = STATE->TARGET.z = lbl_80378230;
  STATE->NOW.x = STATE->NOW.y = STATE->NOW.z = lbl_80378230;
  STATE->TICKS = lbl_80378230;
  STATE->SPEED = lbl_80378230;
  STATE->F20.x = lbl_8037824C;
  STATE->F20.y = lbl_80378250;
  STATE->F20.z = lbl_80378254;
  STATE->TICKS_LEFT = 0;
  STATE->BEFORE.x = STATE->FROM.x = STATE->TO.x = STATE->AFTER.x = lbl_80378230;
  STATE->BEFORE.y = STATE->FROM.y = STATE->TO.y = STATE->AFTER.y = lbl_80378230;
  STATE->BEFORE.z = STATE->FROM.z = STATE->TO.z = STATE->AFTER.z = lbl_80378230;
}
