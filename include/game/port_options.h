#ifndef FEPOR_PORT_OPTIONS_H
#define FEPOR_PORT_OPTIONS_H

// the port's optional enhancements. all but two default to the original game's behaviour, and game.hold_a_speed and
// game.skip_enemy_phase do nothing until A is held or START is pressed, so a run with no options set plays exactly like the original. the
// registry is in port/src/host/port_options.cpp

#ifdef __cplusplus
extern "C" {
#endif

// the order is the order of the table in port_options.cpp, which checks it at start
typedef enum {
  FEPOR_OPT_WINDOW_FULLSCREEN,
  FEPOR_OPT_WINDOW_SIZE,
  FEPOR_OPT_WINDOW_VSYNC,
  FEPOR_OPT_WINDOW_PAUSE_ON_FOCUS_LOST,
  FEPOR_OPT_GRAPHICS_LOCK_ASPECT,
  FEPOR_OPT_GRAPHICS_RESOLUTION,
  FEPOR_OPT_GRAPHICS_RESAMPLER,
  FEPOR_OPT_GRAPHICS_MSAA,
  FEPOR_OPT_GRAPHICS_FRAME_INTERPOLATION,
  FEPOR_OPT_GRAPHICS_WIDESCREEN,
  FEPOR_OPT_GRAPHICS_WIDESCREEN_HUD,
  FEPOR_OPT_GRAPHICS_WIDESCREEN_BACKGROUNDS,
  FEPOR_OPT_GRAPHICS_TEXTURE_PACK,
  FEPOR_OPT_GRAPHICS_TEXTURE_DUMP,
  FEPOR_OPT_GAME_LANGUAGE,
  FEPOR_OPT_GAME_SKIP_INTRO,
  FEPOR_OPT_GAME_INSTANT_TEXT,
  FEPOR_OPT_GAME_FAST_TRANSITIONS,
  FEPOR_OPT_GAME_BATTLE_SPEED,
  FEPOR_OPT_GAME_HOLD_A_SPEED,
  FEPOR_OPT_GAME_SKIP_ENEMY_PHASE,
  FEPOR_OPT_GAME_MAP_SPEED,
  FEPOR_OPT_AUDIO_MASTER_VOLUME,
  FEPOR_OPT_AUDIO_MUSIC_VOLUME,
  FEPOR_OPT_AUDIO_SFX_VOLUME,
  FEPOR_OPT_UI_FPS_OVERLAY,
  FEPOR_OPT_UI_BUTTON_ICONS,
  FEPOR_OPT_UI_SHOW_SETTINGS,
  FEPOR_OPT_UI_SETTINGS_TAB,
  FEPOR_OPT_COUNT
} FeporOption;

// reads a bool, int or choice option, and a float option
int fepor_option_int(FeporOption OPTION);
float fepor_option_float(FeporOption OPTION);

// the text speed the dialogue code uses, given the speed saved in the game's options (0 to 3, 3 is instant)
unsigned char fepor_option_text_speed(unsigned char SAVED);

// the choices of game.fast_transitions
enum { FEPOR_TRANSITIONS_OFF, FEPOR_TRANSITIONS_FAST, FEPOR_TRANSITIONS_INSTANT };
// the choice as it applies now: Off while a lesson of the Guide runs. a lesson's script counts on the game's own times, with fades of a
// tick it holds the map before the player's phase has begun, and leaving it with START then froze the game
int fepor_option_transitions(void);
// every length here is in game ticks and is what the original uses when the option is Off
// a fade, wipe or scene wait of TICKS: unchanged below 2 ticks, a third of it (at least 1) when Fast, 1 when Instant
float fepor_option_fade_ticks(float TICKS);
// the step a fade that was cut has reached, for a script that still counts the original length: STEP, kept inside the new length
float fepor_option_fade_step(float STEP, float TICKS);
// keeps a cut fade-in opaque on its first frame while the new scene has not updated yet
unsigned char fepor_option_fade_alpha(unsigned char MODE, short ELAPSED, short DURATION, unsigned char ALPHA);
// a title card's timeline, whose lengths must stay in step with each other: a third of TICKS when Fast, 0 when Instant (the card ends
// at its first tick)
float fepor_option_card_ticks(float TICKS);
// TEST answers 1 while a held A cuts the fades of a battle scene to a tick whatever the option says (port_battle_pace.cpp)
void fepor_option_cut_fades(int (*TEST)(void));
// what the three above cut, for the replay state dump: calls that returned a shorter length and the ticks asked and given
typedef struct {
  unsigned int CALLS;
  unsigned long long ASKED;
  unsigned long long GIVEN;
  unsigned int CARD_CALLS;
  unsigned long long CARD_ASKED;
  unsigned long long CARD_GIVEN;
} FeporFadeStats;
void fepor_fade_stats(FeporFadeStats *STATS);

// the console language the game reads through OSGetLanguage (0 English, 1 German, 2 French, 3 Spanish, 4 Italian). the PAL game
// has no Dutch text and plays in English on a Dutch console, so Dutch is no choice. it is the value at start up, because the game reads
// it at several points and a change needs a restart
int fepor_option_language(void);

// the multisample count for aurora's start configuration, or 0 to leave aurora's own default
unsigned int fepor_option_msaa_samples(void);

// the window size the options ask for, or 0 and 0 when the window keeps aurora's default
void fepor_option_window_size(unsigned int *WIDTH, unsigned int *HEIGHT);

// the window's shape against 4:3 (or against 608:448 with lock_aspect) when graphics.widescreen is on, else 1, times the
// argument. read by the en1.wide.factor_milli state row only, the camera takes its shape from game/port_wide.h
float fepor_wide_aspect(float ASPECT);

// registry and persistence. the sets are "name=value" strings from --set and FEPOR_SET. returns 0 and prints the reason
// to stderr when a name is unknown or a value is invalid. the user path is the directory of options.json
int fepor_options_init(const char *USER_PATH, const char *const *SETS, int SET_COUNT);
void fepor_options_print(void);
// the window options aurora cannot take from its start configuration, called once after aurora is up
void fepor_options_apply_initial(void);
// options.txt beside options.json, every option with its values and what it does. written when it is missing or changed. the
// path is empty without a user directory
void fepor_options_write_guide(void);
const char *fepor_options_guide_path(void);
// FEPOR_TOOLS=1 gives F1 the plain list of every option, with the names, the overrides and the scheduler's refusal, for us
int fepor_option_tools(void);
void fepor_options_tools_toggle(void);
// the page or the list, the overlays and the markers, drawn on the window thread inside the open aurora frame
void fepor_options_ui_frame(void);
// hands the changes made on the game's PC Settings page to aurora, once per presented frame on the window thread
void fepor_options_commit(void);
// once when the game ends: writes a change that isn't in options.json yet
void fepor_options_close(void);

// what aurora reports for the window and its framebuffer, for the replay state dump. vsync is the last value
// handed to aurora
typedef struct {
  int FULLSCREEN;
  int VSYNC;
  unsigned int WIDTH;
  unsigned int HEIGHT;
  unsigned int FB_WIDTH;
  unsigned int FB_HEIGHT;
  unsigned int NATIVE_WIDTH;
  unsigned int NATIVE_HEIGHT;
  // the last value handed to aurora for these
  int PAUSE_ON_FOCUS_LOST;
  int RESAMPLER;
  unsigned int MSAA;
} FeporWindowInfo;
void fepor_options_window_info(FeporWindowInfo *INFO);

// read access for the replay state dump
int fepor_option_count(void);
const char *fepor_option_name(int ID);
// writes the value as text and returns the buffer
const char *fepor_option_text(int ID, char *BUFFER, unsigned long SIZE);
unsigned int fepor_option_text_reads(void);
// frames the settings window was drawn, frames the fps overlay was drawn, and whether it ever read a positive rate
unsigned int fepor_options_ui_draws(void);
unsigned int fepor_options_fps_draws(void);
int fepor_options_fps_seen(void);

// window.pause_on_focus_lost: what the window thread's pause handler did (main.c). a pause holds the retrace count and
// the tick clock, so the deltas stay 0. FORCED counts the pauses the test switch FEPOR_TEST_FOCUS_LOSS made, which
// drive the same handler as aurora's pause event
typedef struct {
  unsigned int COUNT;
  unsigned int FORCED;
  unsigned long long TICK_DELTA;
  unsigned long long RETRACE_DELTA;
  unsigned int FRAME_DELTA;
  unsigned int HELD_MS;
} FeporPauseStats;
void fepor_pause_stats(FeporPauseStats *STATS);
// the next pump takes the path of a lost focus and holds for so long, for a test
void fepor_test_pause(unsigned int MS);
unsigned int fepor_option_text_overrides(void);

// FEPOR_TEST_AUDIO_VOLUME=<tick>:<audio option>=<value>[,...] puts a value into an audio option's override layer (never
// saved) once the game tick count reaches the tick, the way a change in the settings window reaches the mixer. called by the
// audio retrace with the tick count, returns how many entries have been applied so far
unsigned int fepor_options_test_audio_tick(unsigned long long TICK);
unsigned int fepor_options_test_audio_applied(void);
// FEPOR_TEST_OPTION_AT=<tick>:<option>=<value>[,...] puts a value into any option's override layer once the game tick count
// reaches the tick, the way a change in the settings window does. called once per presented frame, returns how many entries
// have been applied so far
unsigned int fepor_options_test_switch_tick(unsigned long long TICK);
// the same override as one entry of it, now. TEXT is <option>=<value>, 0 when it does not parse
int fepor_options_test_set(const char *TEXT);

#ifdef FEPOR_RUNTIME
// game.skip_intro: PORT_SKIP_INTRO_PRESS(X) is X, or true with the option on, in the two tests that end the first logo
// screen and the opening movie, which the player ends with a button
#define PORT_SKIP_INTRO_PRESS(PRESSED) ((PRESSED) || fepor_option_int(FEPOR_OPT_GAME_SKIP_INTRO))
#define PORT_TEXT_SPEED(SAVED) fepor_option_text_speed(SAVED)
// game.fast_transitions: PORT_FADE_TICKS(T) is T, or a shorter length with the option on, on the duration of a fade or a wait.
// PORT_FADE_STEP is the step of a cut fade
#define PORT_FADE_TICKS(TICKS) fepor_option_fade_ticks(TICKS)
#define PORT_FADE_STEP(STEP, TICKS) fepor_option_fade_step(STEP, TICKS)
#define PORT_FADE_ALPHA(MODE, ELAPSED, DURATION, ALPHA) fepor_option_fade_alpha((MODE), (ELAPSED), (DURATION), (ALPHA))
// a wait of the game's scene controller, SCENE says the script that waits is one (a whole number of ticks, at least 1)
#define PORT_SCENE_WAIT(SCENE, TICKS) ((SCENE) ? (s16)fepor_option_fade_ticks(TICKS) : (TICKS))
// the chapter title card's timeline, and the end of the wait for its movie once the card is gone
#define PORT_CARD_TICKS(TICKS) fepor_option_card_ticks(TICKS)
#define PORT_CARD_DONE(GONE) (fepor_option_int(FEPOR_OPT_GAME_FAST_TRANSITIONS) && (GONE))
#else
#define PORT_SKIP_INTRO_PRESS(PRESSED) (PRESSED)
#define PORT_TEXT_SPEED(SAVED) (SAVED)
#define PORT_FADE_TICKS(TICKS) (TICKS)
#define PORT_FADE_STEP(STEP, TICKS) (STEP)
#define PORT_FADE_ALPHA(MODE, ELAPSED, DURATION, ALPHA) (ALPHA)
#define PORT_SCENE_WAIT(SCENE, TICKS) (TICKS)
#define PORT_CARD_TICKS(TICKS) (TICKS)
#define PORT_CARD_DONE(GONE) 0
#endif

#ifdef __cplusplus
}
#endif

#endif
