#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#ifdef PORT_GAME_SDK
char *strcat(char *, const char *);
#endif
#include "game/item/item_strings.h"
#include "game/unit/unit_ids.h"
extern char lbl_802D499C[];

// a text that lists the kinds of class in a mask, for the debug prints
char *ClassKindsGetText(u16 *KINDS) {
  *lbl_802D499C = 0;
  if (*KINDS & CLASS_IS_MAGE) {
    strcat(lbl_802D499C, STR_JP_MAGE);
  }
  if (*KINDS & CLASS_IS_FLIER) {
    strcat(lbl_802D499C, STR_JP_FLIER);
  }
  if (*KINDS & CLASS_IS_KNIGHT) {
    strcat(lbl_802D499C, STR_JP_KNIGHT);
  }
  if (*KINDS & CLASS_IS_ARMOR) {
    strcat(lbl_802D499C, STR_JP_ARMOR);
  }
  if (*KINDS & CLASS_IS_LAGUZ) {
    strcat(lbl_802D499C, STR_JP_LAGUZ);
  }
  if (*KINDS & CLASS_IS_HUMAN) {
    strcat(lbl_802D499C, STR_JP_HUMAN);
  }
  if (*KINDS & CLASS_IS_BEAST) {
    strcat(lbl_802D499C, STR_JP_BEAST);
  }
  if (*KINDS & CLASS_IS_DRAGON) {
    strcat(lbl_802D499C, STR_JP_DRAGON);
  }
  if (*KINDS & CLASS_IS_BIRD) {
    strcat(lbl_802D499C, STR_JP_BIRD);
  }
  if (*KINDS & CLASS_IS_FINAL) {
    strcat(lbl_802D499C, STR_JP_FINAL);
  }
  if (*KINDS & CLASS_IS_HERO) {
    strcat(lbl_802D499C, STR_JP_HERO);
  }
  if (*KINDS & CLASS_IS_BOSS) {
    strcat(lbl_802D499C, STR_JP_BOSS);
  }
  return lbl_802D499C;
}
