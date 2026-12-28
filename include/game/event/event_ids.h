// the kinds of the events in a chapter script, the KIND of a VmFunc. they have the names that the debug list of
// VmPrintFunctions prints for them. each comment has the ARG words of the event, where FLAG is the script flag that says it is
// over and UNTIL the last turn it can happen in
#ifndef GAME_EVENT_IDS_H
#define GAME_EVENT_IDS_H

typedef enum EventKind {
  // the chapter is won or lost once a script flag is set: FLAG
  EVENT_COMPLETE = 1,
  EVENT_GAMEOVER,
  // a phase begins, before its banner: FROM (0 for every turn), UNTIL, PHASE (-1 for all)
  EVENT_TURN,
  // a unit ends its action in an area: X0, Y0, X1, Y1, FACTION (-1 for all), FLAG. an X1 or Y1 of 0 or less counts from the
  // far edge of the map
  EVENT_AREA,
  // a unit does something on a tile: X, Y, MIND, FLAG
  EVENT_POKE,
  // the same as EVENT_TURN, after the banner, the healing tiles and the states
  EVENT_TURN_AFTER,
  // after every action
  EVENT_TAIKI,
  // a unit talks to another one: PERSON, PERSON, whether either can start it, FLAG
  EVENT_TALK,
  // words before a fight: PERSON, PERSON (none for anyone), whether the sides may be swapped, FLAG
  EVENT_BOSS_TALK,
  // last words, of the units any chapter has and of those of this chapter: PERSON
  EVENT_DIE,
  EVENT_LOCAL_DIE,
  // a goal that is worth bonus experience: FLAG
  EVENT_ACHIEVE,
  // a support conversation: PERSON, PERSON, RANK
  EVENT_YELL,
  // a conversation in the base: FLAG, the key of its title, its stars
  EVENT_BASE_TALK,
  // the player picked a unit, before its reach shows
  EVENT_PICKUP
} EventKind;

#endif
