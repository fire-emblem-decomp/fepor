// the main menu of the base (BasesMainProc, bases_main.c). each entry holds the menu, hides the windows and opens a screen of
// its
// own, then all of it comes back
#ifndef GAME_BASES_IDS_H
#define GAME_BASES_IDS_H

// the labels of its script lbl_8029DEAC
typedef enum BasesLabel {
  BASES_AT_FADED_IN = 0x01,
  BASES_AT_MENU,
  // waits for a choice
  BASES_AT_WAIT,
  // the menu of the bonus experience and the skills, EDUCATE_ below says which
  BASES_AT_EDUCATE = 0x05,
  BASES_AT_EDUCATE_CLOSED,
  // back from a promotion to the bonus experience
  BASES_AT_EXP_AGAIN,
  // the base opens again after a promotion, and goes to the label above
  BASES_AT_OPEN_AT_EXP,
  BASES_AT_SUPPORT,
  BASES_AT_INFO,
  BASES_AT_SAVE,
  BASES_AT_ASK_EXIT,
  BASES_AT_OUTFIT,
  BASES_AT_OUTFIT_CLOSED,
  // the outfit goes on after an item with a screen of its own
  BASES_AT_OUTFIT_AGAIN,
  // the base opens again after a promotion by an item, and goes to the label above
  BASES_AT_OPEN_AT_OUTFIT,
  BASES_AT_LEAVE
} BasesLabel;

// what the small menu leaves in the MODE of lbl_802F99A8
#define EDUCATE_EXP 0x80
#define EDUCATE_SKILLS 0x81

#endif
