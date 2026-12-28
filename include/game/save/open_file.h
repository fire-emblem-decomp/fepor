// the loaded file slot StreamOpenFile fills (address-based name): the buffer it allocates and a loaded flag after eight unknown bytes
#ifndef GAME_OPEN_FILE_H
#define GAME_OPEN_FILE_H
typedef struct {
  void *BUF;
  u8 pad[8];
  u8 LOADED;
} Rec8017C044;

PORT_LAYOUT(Rec8017C044SizeCheck, sizeof(Rec8017C044) == 0x10)
#endif
