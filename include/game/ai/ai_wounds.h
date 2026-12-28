#ifndef GAME_AI_WOUNDS_H
#define GAME_AI_WOUNDS_H

// how a unit looks after its wounds, the row its healing behaviour (F240) names. the first two are percent of its hp
typedef struct Ai8010CD0C {
  u8 pad[5];
  u8 HURT_BELOW;
  u8 WELL_FROM;
  u8 SEEKS_HEALING;
} Ai8010CD0C;

PORT_LAYOUT(Ai8010CD0C_layout, sizeof(Ai8010CD0C) == 8 &&
  PORT_OFFSET(Ai8010CD0C, HURT_BELOW) == 5 && PORT_OFFSET(Ai8010CD0C, SEEKS_HEALING) == 7)

#endif
