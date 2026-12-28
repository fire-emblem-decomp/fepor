#ifndef GAME_PORT_HOLD_A_H
#define GAME_PORT_HOLD_A_H

#ifdef __cplusplus
extern "C" {
#endif

// game.hold_a_speed, twice the speed while A, or the key bound to it, is held. each thing it speeds up (a battle scene here, moves on the
// map in port_map_pace.cpp) keeps one of these, zeroed at the start, and asks once a picture
typedef struct {
  // pictures A has been down while the thing was on
  int DOWN;
  // A has been up since the thing began, so a press now is a new one
  int FRESH;
} FeporHoldA;

// ON says the thing goes on right now, 0 forgets the press. returns 1 once A has been down long enough and until it is let go:
//   NEW_DELAY   pictures for a press made while the thing was on. longer than a tap, or tapping through it would change its speed
//   OLD_DELAY   pictures for a press that was already down when it began, such as the one that started it
// always 0 with the option off. what else a press of A does stays with the game
int fepor_hold_a(FeporHoldA *HOLD, int ON, int NEW_DELAY, int OLD_DELAY);

// the answer for the main loop (game/port_update_pace.h): twice the updates that HALVES asks for, 4x at most. FEPOR_PACE_PASS counts as 1x
int fepor_hold_a_rate(int HALVES);

// the option is on and A is down on the pad the game reads
int fepor_hold_a_down(void);
// the updates in halves that a held A gives a battle scene and the map in this picture, 0 while it speeds nothing up
int fepor_battle_held_rate(void);
int fepor_map_held_rate(void);
// the sign for it in the bottom corner. called once a picture, after its last update
void fepor_hold_sign_picture(void);
typedef struct {
  // 0 to 255, 0 when it is away
  int ALPHA;
  // 2 for 2x
  int FACTOR;
  // where its text begins, in 2D coordinates
  int X;
  // pictures it was drawn in
  unsigned int PICTURES;
} FeporHoldSign;
void fepor_hold_sign(FeporHoldSign *SIGN);

#ifdef __cplusplus
}
#endif

#endif
