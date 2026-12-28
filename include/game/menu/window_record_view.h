// a real window class (V8029C298 and its subclasses) as the record WindowToScreen walks, for the native build. the class
// has the record's fields at the same offsets, checked below. needs c++ mode, so include it after #pragma cplusplus on
#ifndef GAME_WINDOW_RECORD_VIEW_H
#define GAME_WINDOW_RECORD_VIEW_H
#include "game/menu/window_corners.h"
#include "game/menu/ui_constructors.h"

#ifdef __MWERKS__
PORT_LAYOUT(V8029C298RecordCheck, sizeof(V8029C298) == sizeof(Rec8014071C) && PORT_OFFSET(V8029C298, LEFT) == 0xA && PORT_OFFSET(V8029C298, CLIENT_LEFT) == 0x12 && PORT_OFFSET(V8029C298, PARENT) == 0x38)

static inline const Rec8014071C *window_record(const V8029C298 *WINDOW) {
  return reinterpret_cast<const Rec8014071C *>(WINDOW);
}

// the same view without the inline call, for callers whose registers change when mwcc inlines window_record
#define WINDOW_RECORD(WINDOW) reinterpret_cast<const Rec8014071C *>(static_cast<const V8029C298 *>(WINDOW))
#endif
#endif
