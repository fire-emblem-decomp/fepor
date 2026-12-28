#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"

// a time in ticks as hours, minutes and seconds
void TicksToClock(s64 TIME, u32 *HOURS, u32 *MINUTES, u32 *SECONDS) {
#ifdef PORT_AURORA
  u32 TOTAL = OSTicksToSeconds(TIME);
#else
  u32 TOTAL = TIME / (*(u32 *)0x800000F8 / 4);
#endif
  *SECONDS = TOTAL % 60;
  *MINUTES = (TOTAL / 60) % 60;
  *HOURS = TOTAL / 3600;
}
