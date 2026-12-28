#ifndef GAME_PORT_FAST_WAITS_H
#define GAME_PORT_FAST_WAITS_H

#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/port_options.h"

// hooks of the options that shorten the game's own waits (game.skip_intro, game.fast_transitions). each macro is the
// original expression under mwcc and a call into the host on the host, so an option that is off changes nothing

#ifdef FEPOR_RUNTIME
PORT_C_BEGIN
// game.skip_intro: the opening logo script jumps over its three timed logos to the word at WORD of SCRIPT
void fepor_skip_logos(Proc802B0BB8 *PROC, ProcWord *SCRIPT, int WORD);
// game.fast_transitions: the length in frames of an event script Wait (WaitM or WaitF). MS is the script's own value in
// milliseconds for WaitM and 0 for WaitF. a wait is shortened only when nothing the player watches runs beside it
s32 fepor_event_wait(s32 FRAMES, s32 MS);
// called by the script interpreter's trace hook for every builtin the script calls, it notes the sound and picture cues a wait paces
void fepor_wait_note_builtin(const char *NAME);
// called once per presented game frame, a test trace that does nothing without FEPOR_EVENT_TRACE=1
void fepor_event_trace_frame(void);
// the length in ticks of a timer wait command (opcode 0x0A) of the process PROC, TICKS is the script's own value
s16 fepor_proc_wait(const Proc802B0BB8 *PROC, s32 TICKS);
// the length in ticks of a hold or slide the game times with a constant (the phase banner, the title text, the pause that ends a
// fight), shortened the way a fade is. the length itself, unchanged with game.fast_transitions off
float fepor_hold_ticks(float TICKS);
// walks, turns and camera moves an event script started run faster with game.fast_transitions, by the time they take a
// tick, so every tile is still entered. the player's and the ai's moves keep their speed. all of these leave their value or
// their process alone with the option off
// the step a walk advances this tick, END being the length of its segment. FLAGS are the walk's own
float fepor_walk_step(const Proc802B0BB8 *PROC, u32 FLAGS, float STEP, float END);
// the walk cycle speed that goes with fepor_walk_step
float fepor_walk_anim(const Proc802B0BB8 *PROC, float SPEED);
// the length in ticks of a turn or an animation blend of the walk PROC
s32 fepor_walk_ticks(const Proc802B0BB8 *PROC, s32 TICKS);
// the length in ticks of a turn a script builtin starts
s32 fepor_script_ticks(s32 TICKS);
// ticks a counter of the shove process PROC (a unit stepping out of the way) takes on top of its own
s32 fepor_motion_extra(const Proc802B0BB8 *PROC);
// the same for the event camera, which only scripts create
s32 fepor_event_camera_extra(void);
// called after the map camera's own update, it runs the further updates of a camera move a script started
void fepor_camera_catch_up(void);
// the battle scene's own waits, whose lengths come from its tuning file (zdbx/param.dbx), with game.fast_transitions. Fast gives a third,
// Instant one tick. the wait the scene opens with keeps a few ticks in Instant, its first camera is set in them
s32 fepor_battle_ticks(s32 TICKS);
s32 fepor_battle_start_ticks(s32 TICKS);
// what a counter that adds STEP a tick up to END adds instead (the darkening behind the experience bar, the bar itself)
s32 fepor_battle_step(s32 STEP, s32 END);
// the darkening's alpha for the tick, which the faster step already counts in
s32 fepor_battle_shade(s32 ALPHA, s32 STEP, s32 END);
// the experience bar's counter after its own step of one, never past END
s32 fepor_exp_count(s32 COUNTER, s32 END);
// counters for the replay state dump, all zero with the options off
typedef struct {
  unsigned long long HOLDS;
  unsigned long long HOLDS_ASKED;
  unsigned long long HOLDS_GIVEN;
  unsigned long long LOGOS_SKIPPED;
  unsigned long long WAITS;
  unsigned long long WAITS_SHORTENED;
  unsigned long long WAITS_ASKED;
  unsigned long long WAITS_GIVEN;
  unsigned long long WAITS_BUSY_PROC;
  unsigned long long WAITS_BUSY_CAMERA;
  unsigned long long WAITS_BUSY_CUE;
  unsigned long long PROC_WAITS_SHORTENED;
  unsigned long long WAITS_BESIDE_MOVE;
  unsigned long long WALK_STEPS;
  unsigned long long WALK_OWN_STEPS;
  unsigned long long TURNS;
  unsigned long long SHOVE_TICKS;
  unsigned long long EVENT_CAMERA_TICKS;
  unsigned long long CAMERA_PASSES;
  unsigned long long BATTLE_WAITS;
  unsigned long long BATTLE_ASKED;
  unsigned long long BATTLE_GIVEN;
} FeporWaitStats;
void fepor_wait_stats(FeporWaitStats *STATS);
PORT_C_END
#define PORT_HOLD_TICKS(TICKS) fepor_hold_ticks(TICKS)
#define PORT_SKIP_LOGOS(PROC, SCRIPT, WORD) fepor_skip_logos((PROC), (SCRIPT), (WORD))
#define PORT_PROC_WAIT(PROC, TICKS) fepor_proc_wait((PROC), (TICKS))
#define PORT_EVENT_WAIT(FRAMES, MS) fepor_event_wait((FRAMES), (MS))
#define PORT_WALK_STEP(WALK, STEP, END) fepor_walk_step(PROC_OF(WALK), (WALK)->W.FLAGS, (STEP), (END))
#define PORT_WALK_ANIM(WALK, SPEED) ((SPEED) = fepor_walk_anim(PROC_OF(WALK), (SPEED)))
#define PORT_WALK_TICKS(PROC, TICKS) fepor_walk_ticks((PROC), (TICKS))
#define PORT_SCRIPT_TICKS(TICKS) fepor_script_ticks(TICKS)
#define PORT_MOTION_AHEAD(PROC, COUNTER) ((COUNTER) += fepor_motion_extra(PROC))
#define PORT_EVENT_CAMERA_AHEAD(COUNTER) ((COUNTER) += fepor_event_camera_extra())
#define PORT_CAMERA_CATCH_UP() fepor_camera_catch_up()
#define PORT_BATTLE_TICKS(TICKS) fepor_battle_ticks(TICKS)
#define PORT_BATTLE_START_TICKS(TICKS) fepor_battle_start_ticks(TICKS)
#define PORT_BATTLE_STEP(STEP, END) fepor_battle_step((STEP), (END))
#define PORT_BATTLE_SHADE(ALPHA, STEP, END) fepor_battle_shade((ALPHA), (STEP), (END))
#define PORT_BATTLE_CUT(TIMER) ((TIMER) = fepor_battle_ticks(TIMER))
#define PORT_EXP_AHEAD(COUNTER, END) ((COUNTER) = fepor_exp_count((COUNTER), (END)))
#else
#define PORT_HOLD_TICKS(TICKS) (TICKS)
#define PORT_SKIP_LOGOS(PROC, SCRIPT, WORD) ((void)0)
#define PORT_PROC_WAIT(PROC, TICKS) (TICKS)
#define PORT_EVENT_WAIT(FRAMES, MS) (FRAMES)
#define PORT_WALK_STEP(WALK, STEP, END) (STEP)
#define PORT_WALK_ANIM(WALK, SPEED) ((void)0)
#define PORT_WALK_TICKS(PROC, TICKS) (TICKS)
#define PORT_SCRIPT_TICKS(TICKS) (TICKS)
#define PORT_MOTION_AHEAD(PROC, COUNTER) ((void)0)
#define PORT_EVENT_CAMERA_AHEAD(COUNTER) ((void)0)
#define PORT_CAMERA_CATCH_UP() ((void)0)
#define PORT_BATTLE_TICKS(TICKS) (TICKS)
#define PORT_BATTLE_START_TICKS(TICKS) (TICKS)
#define PORT_BATTLE_STEP(STEP, END) (STEP)
#define PORT_BATTLE_SHADE(ALPHA, STEP, END) (ALPHA)
#define PORT_BATTLE_CUT(TIMER) ((void)0)
#define PORT_EXP_AHEAD(COUNTER, END) ((void)0)
#endif

#endif
