// the record the RosterConvoyConstruct family reads and writes (address-based name, moved from the private view in roster_convoy_construct.c as it was)
#ifndef GAME_ROSTER_CONVOY_VIEW_H
#define GAME_ROSTER_CONVOY_VIEW_H
typedef struct {
  void *VT;
  u8 PAD[0xD0];
  s16 XD4;
} Rec8016A580;
#endif
