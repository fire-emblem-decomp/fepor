#ifndef FEPOR_PORT_MAP_PACE_H
#define FEPOR_PORT_MAP_PACE_H

// game.skip_enemy_phase and game.map_speed. both run the game's own update more than once for a frame that is shown, so
// every step of a walk, a battle or the ai happens as it always does and only takes less real time. they are two of the owners
// in port_update_pace.h. with both options off they pass on every frame
//
// START in a battle, in anybody's phase, skips that battle alone in the same way, up to a panel, a line of dialogue or a notice. the
// full experience bar is shown for half a second on the way back

#ifndef __MWERKS__

#ifdef __cplusplus
extern "C" {
#endif

// 1 while a skip runs: the frame draws nothing and keeps the last picture
int fepor_pace_hidden(void);
// the same without a frame
int fepor_pace_hidden_now(void);
// the copy of that frame to the display: 1 when it is left out
int fepor_pace_hidden_copy(void);
// ticks the full experience bar gets in the skip of one battle, long enough to show it, 0 outside of one
int fepor_pace_bar_ticks(void);
// 1 from the START press that begins the skip of a phase to its end. the skip of one battle doesn't count
int fepor_pace_skipping(void);
// 1 when a sound effect that starts now is left out
int fepor_pace_silent(const char *NAME, int VOLUME);
// after PADRead: takes the START press that begins a skip and holds back what stays pressed when one ends
void fepor_pace_pad(void);
// the note that START skips, in the strip of the button hints. FREE says the hints are away. every update calls it
void fepor_pace_hint(int FREE);
// the same note in a battle scene while both units stand before the first blow. once a picture
void fepor_pace_battle_hint(void);
// the word for the sign over the held picture (utf-8), NULL while nothing is skipped. port_options_ui.cpp draws it
const char *fepor_pace_sign(void);

#ifdef __cplusplus
}
#endif
#endif

#ifdef FEPOR_RUNTIME
// a battle that starts while a phase is skipped is fought on the map, and a phase plays no jingle and shakes no controller
#define PORT_PHASE_SKIPPED() fepor_pace_skipping()
// the same for one battle too
#define PORT_UNSEEN() fepor_pace_hidden_now()
#else
#define PORT_PHASE_SKIPPED() 0
#define PORT_UNSEEN() 0
#endif

#endif
