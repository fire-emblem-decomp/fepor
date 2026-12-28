#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"

#include "game/system/pad_record.h"

// how far a stick has to lean to count as a direction
#define STICK_THRESHOLD 0x23

// makes the word of held buttons, with the directions of both sticks as buttons of their own. what is locked goes out of it,
// and a stick or trigger that is locked reads as at rest
void PadReadButtons(Pad802F9918 *PAD) {
  u32 LOCKED;

  PAD->held = PAD->status->button;
  if ((s8)PAD->status->stickX < -STICK_THRESHOLD) PAD->held |= PAD_STICK_LEFT;
  if ((s8)PAD->status->stickX > STICK_THRESHOLD) PAD->held |= PAD_STICK_RIGHT;
  if ((s8)PAD->status->stickY < -STICK_THRESHOLD) PAD->held |= PAD_STICK_DOWN;
  if ((s8)PAD->status->stickY > STICK_THRESHOLD) PAD->held |= PAD_STICK_UP;
  if ((s8)PAD->status->substickX < -STICK_THRESHOLD) PAD->held |= PAD_C_LEFT;
  if ((s8)PAD->status->substickX > STICK_THRESHOLD) PAD->held |= PAD_C_RIGHT;
  if ((s8)PAD->status->substickY < -STICK_THRESHOLD) PAD->held |= PAD_C_DOWN;
  if ((s8)PAD->status->substickY > STICK_THRESHOLD) PAD->held |= PAD_C_UP;
  LOCKED = PAD->LOCKED;
  if (LOCKED != 0) {
    PAD->held &= ~LOCKED;
    if (PAD->LOCKED & PAD_STICK_LEFT && (s8)PAD->status->stickX < 0) PAD->status->stickX = 0;
    if (PAD->LOCKED & PAD_STICK_RIGHT && (s8)PAD->status->stickX > 0) PAD->status->stickX = 0;
    if (PAD->LOCKED & PAD_STICK_DOWN && (s8)PAD->status->stickY < 0) PAD->status->stickY = 0;
    if (PAD->LOCKED & PAD_STICK_UP && (s8)PAD->status->stickY > 0) PAD->status->stickY = 0;
    if (PAD->LOCKED & PAD_C_LEFT && (s8)PAD->status->substickX < 0) PAD->status->substickX = 0;
    if (PAD->LOCKED & PAD_C_RIGHT && (s8)PAD->status->substickX > 0) PAD->status->substickX = 0;
    if (PAD->LOCKED & PAD_C_DOWN && (s8)PAD->status->substickY < 0) PAD->status->substickY = 0;
    if (PAD->LOCKED & PAD_C_UP && (s8)PAD->status->substickY > 0) PAD->status->substickY = 0;
    if (PAD->LOCKED & PAD_KEY_L && PAD->status->triggerLeft != 0) PAD->status->triggerLeft = 0;
    if (PAD->LOCKED & PAD_KEY_R && PAD->status->triggerRight != 0) PAD->status->triggerRight = 0;
  }
}
