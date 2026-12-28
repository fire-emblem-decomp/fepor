#ifndef GAME_ITEM_EFFECT_H
#define GAME_ITEM_EFFECT_H

typedef struct {
  s32 (*QUERY)(u8 *, uptr);
  u8 FLAGS[4];
  void (*PREPARE)(sptr);
  s32 (*APPLY)(void *);
} BattleAction80299298;

#ifndef __MWERKS__
static inline BattleAction80299298 port_battle_action(uptr QUERY, u32 FLAGS, uptr PREPARE, uptr APPLY) {
  BattleAction80299298 ACTION = {
    (s32 (*)(u8 *, uptr))QUERY,
    {(u8)(FLAGS >> 24), (u8)(FLAGS >> 16), (u8)(FLAGS >> 8), (u8)FLAGS},
    (void (*)(sptr))PREPARE,
    (s32 (*)(void *))APPLY,
  };
  return ACTION;
}

static inline u8 port_battle_action_available(const BattleAction80299298 *ACTION, u32 FLAG) {
  return ACTION && ACTION->QUERY ? ACTION->FLAGS[FLAG] : 0;
}
#endif

PORT_C_BEGIN
extern BattleAction80299298 KEY_ITEM_EFFECT;
PORT_C_END

#endif
