#ifndef GAME_PORT_BATTLE_PACE_H
#define GAME_PORT_BATTLE_PACE_H

#ifdef __cplusplus
extern "C" {
#endif

// game.battle_speed. the battle scene has no time step, so a faster one gets more updates a picture (game/port_update_pace.h). every
// step of a motion, the camera, an effect, a bar and its sounds still happens, in the same order and with the same random draws

typedef struct {
  unsigned long long FRAMES;
  unsigned long long EXTRA;
  // frames of a scene that kept the original pace for a dialogue or a panel
  unsigned long long HELD;
  // updates of waits that a held A cut
  unsigned long long CUT;
} FeporBattlePaceStats;
void fepor_battle_pace_stats(FeporBattlePaceStats *STATS);

// while A is held the waits of a battle (both units standing, the experience window, the pauses of a battle on the map) get as many updates
// a picture as there is time for, so they are over in a few pictures, end at once when A is let go and still take every step of their own
// 1 while a held A does that to a scene. its screen fades, which count in their draw, take a tick
int fepor_battle_cut(void);
// 1 when the picture about to be drawn follows such updates. it jumps, so nothing is put between it and the one before
int fepor_battle_cut_picture(void);
// what is left of the TICKS an experience bar stands full, enough to read it at the speed a held A has
int fepor_battle_bar_ticks(int TICKS);
// 1 when a sound effect that starts now has begun in the same picture already
int fepor_battle_silent(const char *NAME);

#ifdef __cplusplus
}
#endif

#endif
