// the map event list at MAP_OBJECTS (0x204 bytes): up to 64 eight byte tile events followed by the entry count. MapObjectFind finds
// an entry by tile and type (type 0 matches any), MapObjectAdd adds one, MapObjectsRemove removes matching entries, MapObjectsCount reads the count.
// the tile position is read signed in most code and unsigned in some, so each coordinate has both views
#ifndef GAME_MAP_OBJECTS_LIST_H
#define GAME_MAP_OBJECTS_LIST_H

// the kinds a tile event can have, in the order of their names in the string pool
typedef enum MapEventKind {
  MAP_EVENT_END,
  MAP_EVENT_SKIP,
  MAP_EVENT_OPENED,
  MAP_EVENT_MINE,
  // a wall, a door or another object that breaks
  MAP_EVENT_FRAGILE,
  // a torch lights the tiles around it
  MAP_EVENT_TORCH = 6,
  MAP_EVENT_SHOOTER,
  MAP_EVENT_PITFALL = 9,
  MAP_EVENT_ROCK,
  // what happened to a building, noted for a map that is loaded again
  MAP_EVENT_DOOR_OPENED = 0x21,
  MAP_EVENT_ROOF_OPENED,
  MAP_EVENT_TBOX_OPENED,
  MAP_EVENT_VILLAGE_VISITED,
  MAP_EVENT_VILLAGE_DESTROYED,
  MAP_EVENT_FALLED_PIT,
  MAP_EVENT_FALLED_ROCK,
  MAP_EVENT_ANIMATED,
  MAP_EVENT_HIDE
} MapEventKind;

typedef struct EvEntry80335B58 {
  union {
    s8 x;
    u8 ux;
  };
  union {
    s8 y;
    u8 uy;
  };
  u8 type;
  // the side a shooter faces or a rock is pushed to (STEP values)
  u8 arg;
  // a fragile object has its hp here, a shooter its item number and the shots it has left
  union {
    u8 HP;
    u8 ITEM;
  };
  union {
    u8 MAX_HP;
    u8 SHOTS;
  };
  u8 f6;
  // the way a rock rolls, a row of ROCK_ROUTES
  u8 ROUTE;
} EvEntry80335B58;

typedef struct EvList80335B58 {
  EvEntry80335B58 entries[64];
  s32 count;
} EvList80335B58;

// layout check, a negative array size is a compile error
PORT_LAYOUT(EvList80335B58_layout_check,
  (sizeof(EvList80335B58) == 0x204 && sizeof(EvEntry80335B58) == 8 && PORT_OFFSET(EvList80335B58, count) == 0x200))

PORT_C_BEGIN
extern EvList80335B58 MAP_OBJECTS;
PORT_C_END
#endif
