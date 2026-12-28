// a resource record seen up to its name: four bytes of header, then the name string inline. the callers reach it through a
// pointer to a pointer (WeaponSetForgeColor takes a `ResName **`)
#ifndef GAME_RES_NAME_H
#define GAME_RES_NAME_H
typedef struct ResName {
  u8 pad[4];
  char name[1];
} ResName;
#endif
