#ifndef FEPOR_PORT_CLOCK_H
#define FEPOR_PORT_CLOCK_H

#include <dolphin/dvd.h>

#ifdef __cplusplus
extern "C" {
#endif

// FEPOR_SPEED unset keeps the real time clock. 1, a number N or max counts game ticks (one tick is one retrace) and
// paces them at N times real time, or not at all for max
int fepor_clock_init(void);
// FEPOR_SPEED was set, so the game clock counts retraces for the whole run
int fepor_speed_enabled(void);
// enabled and not exactly 1: the game plays no sound out loud and the retrace wait is shortened or skipped
int fepor_speed_fast(void);
int fepor_speed_is_max(void);
double fepor_speed_factor(void);

// game time in nanoseconds: the sum of tick periods while the clock is ticked, else the real clock without the time a pause froze
unsigned long long fepor_game_ns(void);
typedef struct {
  // reads of the SDK clock that went backwards, which nothing may cause
  unsigned int BACKWARDS;
} FeporClockStats;
void fepor_clock_stats(FeporClockStats *STATS);
// every retrace the window thread waited for counts as a tick, on either clock
unsigned long long fepor_tick_count(void);
// the sum of every tick's period
unsigned long long fepor_tick_ns(void);
void fepor_clock_tick(unsigned long long PERIOD_NS);
// a game thread other than the window thread waits for the next tick
void fepor_clock_wait_tick(void);
// window.pause_on_focus_lost: while held, no tick is made and a thread waiting for one keeps waiting
void fepor_clock_hold(int HELD);
int fepor_clock_held(void);
// the real clock the game sees stands still from the first call to the second, so a pause takes no time at all in the game
void fepor_clock_freeze(int ON);

// reads the game asked for through the cache and the sound manager complete here at the tick, in issue order, so a
// run's disc timing depends on the game and not on how fast the host's disc thread is. returns how many it delivered
BOOL fepor_disc_read_async(DVDFileInfo *INFO, void *ADDR, s32 LENGTH, s32 OFFSET, DVDCallback FINISHED, s32 PRIO);
int fepor_disc_pending(void);
int fepor_disc_settle(void);

#ifdef __cplusplus
}
#endif

#endif
