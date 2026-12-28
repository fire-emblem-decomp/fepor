#ifndef GAME_CTRL_INFO_TABLES_H
#define GAME_CTRL_INFO_TABLES_H

typedef struct SidebarEnt80283410 {
  u16 VALUES[6];
} SidebarEnt80283410;

typedef struct SidebarEntries80283410 {
  SidebarEnt80283410 ENTRIES[19];
} SidebarEntries80283410;

typedef struct SidebarScale80283410 {
  f32 VALUES[6];
} SidebarScale80283410;

typedef struct SidebarPositions80283410 {
  f32 VALUES[6][2];
} SidebarPositions80283410;

typedef struct SidebarNames80283410 {
  char *VALUES[6];
} SidebarNames80283410;

typedef struct SidebarText80283410 {
  char *VALUES[15];
} SidebarText80283410;

typedef struct SidebarTables80283410 {
  char *KEYS[3];
  SidebarEntries80283410 STYLES;
  SidebarScale80283410 SCALE;
  SidebarPositions80283410 ICONS;
  SidebarPositions80283410 LABELS[6];
  SidebarNames80283410 NAMES;
  SidebarText80283410 TEXT;
} SidebarTables80283410;

PORT_LAYOUT(SidebarTables80283410Size, sizeof(SidebarTables80283410) == 0x2AC)

PORT_C_BEGIN
extern SidebarTables80283410 CTRL_INFO_TABLES;
PORT_C_END

#endif
