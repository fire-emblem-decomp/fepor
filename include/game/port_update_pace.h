#ifndef GAME_PORT_UPDATE_PACE_H
#define GAME_PORT_UPDATE_PACE_H

#ifdef __cplusplus
extern "C" {
#endif

// the updates the main loop (game_main.c) runs for one picture. a further update runs layers 2 to 4 again and draws nothing of its own, in the
// order of a frame the original drops, so every step still happens in the same order and only takes less real time. the retrace, the clock
// and the music keep their rate
//
// several features want more updates. each is an owner with one function, PACE(DONE), called after an update with the number of further updates
// this picture has had:
//   DONE 0   the owners are asked in the order of the enum below. the first answer that is not FEPOR_PACE_PASS wins the picture and
//            nobody else is asked. rates never add up or multiply
//   DONE > 0 only the winner is asked again, before each further update. FEPOR_PACE_PASS ends the picture early
// answers:
//   FEPOR_PACE_PASS     not mine
//   FEPOR_PACE_ONE      mine, and it stays at the original's one update (keeps a lower owner out)
//   3, 4, 6, 8          mine, updates in halves: 1.5x, 2x, 3x, 4x. a half left over goes to the next picture of the same owner
//   FEPOR_PACE_ANOTHER  mine, and one more for now. the owner is asked again after it, for a rate that only it knows
#define FEPOR_PACE_PASS 0
#define FEPOR_PACE_ONE 2
#define FEPOR_PACE_ANOTHER (-1)

// highest first
typedef enum {
  FEPOR_PACE_SKIP,    // game.skip_enemy_phase
  FEPOR_PACE_HOLD,    // game.hold_a_speed in a battle scene, on top of game.battle_speed
  FEPOR_PACE_BATTLE,  // game.battle_speed, any time a battle scene is up
  FEPOR_PACE_MAP,     // game.map_speed
  FEPOR_PACE_OWNERS
} FeporPaceOwner;

int fepor_pace_skip_updates(int DONE);
int fepor_pace_hold_updates(int DONE);
int fepor_pace_battle_updates(int DONE);
int fepor_pace_map_updates(int DONE);

// for the main loop: 1 when another update runs before the picture is shown
int fepor_update_again(void);
// 1 when that update also runs layers 5 to 7. only a skip needs it: it shows no picture, and the fades count in their draw
int fepor_update_fades(void);
// the pads for it: what is held stays held and nothing is newly pressed
void fepor_update_pad(void);

// the updates in halves for a choice of game.battle_speed or game.map_speed: 1x, 1.5x, 2x, 3x
int fepor_pace_of_choice(int CHOICE);

// further updates an owner has had since the start
unsigned long long fepor_update_count(FeporPaceOwner OWNER);

#ifdef __cplusplus
}
#endif

#endif
