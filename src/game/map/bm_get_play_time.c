#include "m2c/m2c_prelude.h"
#include "game/map/game_state.h"
#include "game/proto/map_functions_apart.h"
#pragma use_lmw_stmw on

#ifdef __MWERKS__
#define TIMER_HZ (*(u32 *)0x800000F8 / 4)
#elif defined(PORT_AURORA)
#define TIMER_HZ OS_TIMER_CLOCK
#else
#define TIMER_HZ (162000000 / 4)
#endif

// the time played. returns 1 in the first half of each second, for the colon that blinks
s32 BMGetPlayTime(void *STATE, u32 *HOURS, u32 *MINUTES, u32 *SECONDS) {
  s64 TICKS;
  u32 TOTAL;

  TICKS = ((Glb8033A708 *)STATE)->TIME;
  TOTAL = TICKS / TIMER_HZ;
  *SECONDS = TOTAL % 60;
  *MINUTES = (TOTAL / 60) % 60;
  *HOURS = TOTAL / 3600;
  return (u32) (TICKS / (TIMER_HZ / 1000)) % 1000 < 500;
}
