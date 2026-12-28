// what an id of the game data stands for, by its first letters (IdGetKind)
#ifndef GAME_ID_KINDS_H
#define GAME_ID_KINDS_H

typedef enum IdKind {
  ID_UNKNOWN,
  // PID_, a person
  ID_PERSON,
  // JID_, a class
  ID_CLASS,
  // IID_
  ID_ITEM,
  // FID_, a portrait
  ID_FACE,
  // the key of a text: M and another letter, or three, in front of a line, or MY and anything
  ID_MESSAGE,
  // EID_
  ID_EFFECT,
  // AID_, the model of a unit on the map
  ID_ANIMATION,
  // RID_, a picture
  ID_PICTURE,
  // SID_
  ID_SKILL
} IdKind;

#endif
