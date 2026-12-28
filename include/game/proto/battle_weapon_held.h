// three functions of battle_weapon.c. battle_scene.c and battle_actor.c declare others of battle_weapon.h another way, so these have a
// header of their own
#ifndef GAME_PROTO_BATTLE_WEAPON_HELD_H
#define GAME_PROTO_BATTLE_WEAPON_HELD_H
#ifdef __cplusplus
extern "C" {
#endif
void BattleWeaponAimEffect(void *OBJECT);
void BattleWeaponSetItem(void *WEAPON, sptr SLOT);
void BattleWeaponKeepInHand(void *OBJECT, s32 DISTANCE);
#ifdef __cplusplus
}
#endif
#endif
