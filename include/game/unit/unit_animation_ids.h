// the animations of a unit on the map, in the order of the file names in lbl_8028F7A0 (wait, move, atk1 and so on), and the
// tints of its model, the rows of lbl_8028F808
#ifndef GAME_UNIT_ANIMATION_IDS_H
#define GAME_UNIT_ANIMATION_IDS_H

typedef enum UnitAnimationId {
  UNIT_ANIM_WAIT,
  UNIT_ANIM_MOVE,
  UNIT_ANIM_ATTACK1,
  UNIT_ANIM_ATTACK2,
  UNIT_ANIM_CRITICAL,
  UNIT_ANIM_STAFF,
  UNIT_ANIM_TACKLE,
  UNIT_ANIM_ESCAPE,
  UNIT_ANIM_READY,
  UNIT_ANIM_DAMAGE,
  UNIT_ANIM_TRANSFORM,
  UNIT_ANIM_DEAD,
  UNIT_ANIM_MAGIC1,
  UNIT_ANIM_MAGIC2,
  UNIT_ANIM_CRITICAL2,
  UNIT_ANIM_MOVE2,
  UNIT_ANIM_EVENT
} UnitAnimationId;

typedef enum UnitTintId {
  UNIT_TINT_NORMAL,
  // a blow that lands
  UNIT_TINT_HIT,
  UNIT_TINT_DARK,
  UNIT_TINT_INVISIBLE,
  // a unit that dies turns pale before it goes
  UNIT_TINT_PALE = 11,
  UNIT_TINT_PALE_INVISIBLE
} UnitTintId;

#endif
