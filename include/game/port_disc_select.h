#ifndef FEPOR_PORT_DISC_SELECT_H
#define FEPOR_PORT_DISC_SELECT_H

#include <stddef.h>

// finds or asks for a gfep01 disc image when --iso is omitted (double-click launch)

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
  FEPOR_DISC_NONE = 0,
  FEPOR_DISC_SAVED = 1,
  FEPOR_DISC_FOUND = 2,
  FEPOR_DISC_PICKED = 3
} FeporDiscSource;

// resolves a disc image path into OUT (utf-8). returns 1 with a path, 0 if cancelled, -1 if unavailable.
// the file dialog only opens when MAY_ASK is set, a timed or scripted run must not wait in it
int fepor_disc_select(const char *BASE_DIR, const char *USER_DIR, int MAY_ASK, char *OUT, size_t OUT_SIZE,
                      FeporDiscSource *SOURCE);
// writes PATH to <USER_DIR>/iso.txt so the next double-click skips the picker
void fepor_disc_save(const char *USER_DIR, const char *PATH);
// removes <USER_DIR>/iso.txt when a remembered path fails to open or is not gfep01
void fepor_disc_clear_saved(const char *USER_DIR);
// shows a native error dialog when launched interactively
void fepor_disc_error_box(const char *MESSAGE);

#ifdef __cplusplus
}
#endif

#endif
