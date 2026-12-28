#ifndef GAME_PROTO_BATTLE_EFFECT_SLOTS_H
#define GAME_PROTO_BATTLE_EFFECT_SLOTS_H


PORT_C_BEGIN
void BattleEffectTick(void *UNIT);
void *BattleEffectDestroy(u8 *UNIT, s16 DELETES);
PORT_C_END

#endif
