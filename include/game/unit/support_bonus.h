// what supports add in a fight, in the order of the affinity bonuses in DivineData
#ifndef GAME_SUPPORT_BONUS_H
#define GAME_SUPPORT_BONUS_H
typedef struct Bonus8003BA74 {
  u8 pad0[4];
  s8 ATTACK;
  s8 DEFENSE;
  s8 HIT;
  s8 AVOID;
  s8 CRITICAL;
  s8 CRITICAL_AVOID;
} Bonus8003BA74;
PORT_LAYOUT(Bonus8003BA74_layout, sizeof(Bonus8003BA74) == 10 && PORT_OFFSET(Bonus8003BA74, ATTACK) == 4 &&
  PORT_OFFSET(Bonus8003BA74, CRITICAL_AVOID) == 9)
#endif
