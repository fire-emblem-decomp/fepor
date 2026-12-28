#ifndef GAME_MOTION_KEYS_H
#define GAME_MOTION_KEYS_H

// marks on the frames of a motion, asked for with ActorWidgetHasMark. param.dbx calls them flags and names some more
// (JUMP_FLAG, FLASH_FLAG)
typedef enum MotionKey {
  MOTION_KEY_HIT = 0,
  // the target dodges here
  MOTION_KEY_DODGE = 1,
  // the thrown weapon, the magic or the breath starts
  MOTION_KEY_RELEASE = 2,
  // a caster holds the pose between these two while its spell works (BattleActorSetHoldLoop)
  MOTION_KEY_HOLD = 3,
  MOTION_KEY_HOLD_END = 4,
  // a leap that lands behind the target
  MOTION_KEY_LEAP_BEHIND = 5,
  // the picture shakes for a second
  MOTION_KEY_QUAKE = 9,
  MOTION_KEY_QUAKE_WEAK = 10,
  MOTION_KEY_QUAKE_HARD = 11,
  // a leap to the target
  MOTION_KEY_LEAP = 12,
  MOTION_KEY_LAND = 13,
  // the weapon, or the arrow of a bow, is back in the hand
  MOTION_KEY_TAKE_WEAPON = 14,
  // the trail behind the weapon starts, one key for each kind
  MOTION_KEY_TRAIL_SWORD = 20,
  MOTION_KEY_TRAIL_LANCE = 21,
  MOTION_KEY_TRAIL_AXE = 22,
  MOTION_KEY_TRAIL_BOW = 23,
  // behind the arrow, or the hand of a mage
  MOTION_KEY_TRAIL_ARROW = 24,
  MOTION_KEY_TRAIL_END = 25,
  // the picture shakes until MOTION_KEY_SHAKE_END
  MOTION_KEY_SHAKE = 30,
  MOTION_KEY_SHAKE_WEAK = 31,
  MOTION_KEY_SHAKE_HARD = 32,
  MOTION_KEY_SHAKE_END = 33,
  // dust, water or snow under the feet, five kinds
  MOTION_KEY_DUST1 = 43,
  MOTION_KEY_DUST2 = 44,
  MOTION_KEY_DUST3 = 45,
  MOTION_KEY_DUST4 = 46,
  MOTION_KEY_FOOTSTEP = 50,
  // the body lies on the ground
  MOTION_KEY_DEATH_END = 56,
  MOTION_KEY_DUST5 = 60
} MotionKey;

#endif
