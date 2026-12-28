#ifndef GAME_INTERP_FUNCTIONS_H
#define GAME_INTERP_FUNCTIONS_H

#include "game/widget/interp_record.h"

PORT_C_BEGIN
void InterpUpdate(Interp800DF95C *STATE);
void InterpMoveTo(Interp800DF95C *STATE, f32 X, f32 Y, f32 Z, s32 FRAMES);
void CopyFloat(f32 *SOURCE, f32 *DEST);
void InterpInitAt(Interp800DF95C *STATE, f32 X, f32 Y, f32 Z);
void InterpInit(Interp800DF95C *STATE);
PORT_C_END
#endif
