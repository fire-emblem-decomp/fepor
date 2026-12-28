// the pictures of window/route.tpl (lbl_803757B8) that have a name in the code
#ifndef GAME_ROUTE_PICTURES_H
#define GAME_ROUTE_PICTURES_H

typedef enum RoutePicture {
  // the parts of the line a unit is going to walk
  ROUTE_LINE = 0,
  // the hand that points at an entry
  ROUTE_HAND = 0x13,
  // points up, turned around it points down or to the side
  ROUTE_ARROW,
  // the frame of a new item with the word in each language
  ROUTE_NEW_ENGLISH,
  ROUTE_NEW_GERMAN,
  ROUTE_NEW_FRENCH,
  ROUTE_NEW_ITALIAN,
  ROUTE_NEW_SPANISH
} RoutePicture;

#endif
