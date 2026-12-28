#ifndef FEPOR_PORT_CONTROLS_H
#define FEPOR_PORT_CONTROLS_H

// the bindings of the Controls page, Xbox controller defaults and the test drivers for them. bindings are
// Aurora's own profiles (input.json in the user directory), this code only reads and edits them

#ifdef __cplusplus
extern "C" {
#endif

// after aurora is up: registers the menu control and its default button, and the layer that applies the Xbox defaults to a
// controller when it connects
void fepor_controls_init(void);
// the window thread, once per tick: the test switches that act at a game tick
void fepor_controls_tick(void);

// FEPOR_TEST_PAD=xbox plays the input script through a virtual Xbox controller, FEPOR_TEST_PAD=keys through key events
// for the keyboard profile's bindings. both need a one frame head start on the script's buttons, because Aurora reads
// the events at its next pump. returns 1 when the buttons went to the test device and 0 when the caller should set the
// virtual pad status as before
int fepor_controls_test_buttons(unsigned int MASK);
unsigned int fepor_controls_test_lookahead(void);
// a button or a stick of the test controller, by the names of FEPOR_TEST_REBIND, and the value of an axis
void fepor_controls_test_press(const char *BUTTON, int DOWN);
void fepor_controls_test_axis(const char *AXIS, int VALUE);
// a route step: ct1-plug, ct1-unplug, ct1-axes and ct1-axes-off. returns 0 for a name that is not ct1's
int fepor_controls_fixture(const char *NAME, int *OK);
// every frame, with the first pad's button word as the game read it. a change of the word goes into the pad hash
void fepor_controls_frame(unsigned int FRAME, unsigned int BUTTONS);

typedef struct {
  int TEST_MODE;
  int CONTROLLERS;
  unsigned int ADDED;
  unsigned int REMOVED;
  unsigned int SEEDED;
  unsigned int REBINDS;
  unsigned int SAVES;
  unsigned int UI_DRAWS;
  unsigned int UI_REJECTED;
  int UI_CAPTURING;
  unsigned int PAD_CHANGES;
  unsigned int PAD_HASH;
  unsigned int TEST_PRESSES;
  int PORT_STATE;
  int PORT_TYPE;
  char PORT_NAME[96];
} FeporControlsStats;
void fepor_controls_stats(FeporControlsStats *STATS);
// the labels of one control's bindings on port 1 as state rows: the keyboard's first and then the controller's. each is "none"
// or tokens joined by "+"
void fepor_controls_binding_rows(void (*EMIT)(const char *KEY, const char *VALUE));

#ifdef __cplusplus
}
#endif

#endif
