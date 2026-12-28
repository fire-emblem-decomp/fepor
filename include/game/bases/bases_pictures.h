// the pictures of window/kyoten.cms (BASES_PICTURES): the parts that the windows of the base, the shops and the menus are made of.
// each has a rect with its size, set by BasesRectsInit
#ifndef GAME_BASES_PICTURES_H
#define GAME_BASES_PICTURES_H

typedef enum BasesPicture {
  // the bottom edge of this frame is its top edge upside down
  BASES_GOLD_BOTTOM_LEFT = 0x03,
  BASES_GOLD_TOP_LEFT,
  BASES_GOLD_LEFT,
  BASES_GOLD_RIGHT,
  BASES_GOLD_TOP,
  BASES_GOLD_BOTTOM_RIGHT,
  BASES_GOLD_TOP_RIGHT,
  // the round ends of the black strips behind titles
  BASES_TITLE_END,
  BASES_BIG_TITLE_END,
  BASES_THIN_LINE,
  // seven more for the same frame in grey, which nothing draws
  BASES_GREY_BOTTOM_LEFT,
  // the plate behind a unit's model, for a model on its left or on its right
  BASES_MODEL_LEFT_PLATE = 0x14,
  BASES_MODEL_RIGHT_PLATE,
  // the stats of a weapon, with their labels painted on
  BASES_WEAPON_PLATE,
  BASES_DIGITS = 0x21,
  BASES_ARROW,
  // three parts each for the knob and the groove of a scroll bar: its upper end, its middle and its lower end
  BASES_GREEN_KNOB,
  BASES_GREEN_GROOVE = 0x26,
  // the frames have the parts of FramePart
  BASES_TWISTED_FRAME = 0x29,
  BASES_PRICE_PLATE = 0x31,
  BASES_TITLE_BAND = 0x33,
  BASES_BRONZE_FRAME = 0x35,
  BASES_THIN_FRAME = 0x3D,
  // the left and right end of the background of the shops' lists
  BASES_BROWN_LEFT = 0x45,
  BASES_BROWN_RIGHT,
  BASES_COUNT_PLATE = 0x49,
  // half of the pillar at the left of the prompts
  BASES_PILLAR,
  // an entry of the main menu, with the hand on it and without
  BASES_ENTRY_LIT,
  BASES_ENTRY,
  BASES_KNOTTED_FRAME,
  BASES_BROWN_BACKGROUND = 0x55,
  BASES_KNOTTED_GREY_FRAME,
  BASES_LEAF_FRAME = 0x5E,
  BASES_DARK_BACKGROUND = 0x66,
  BASES_END_BUTTON,
  // what the keyboard of the names offers. the first three are japanese scripts
  BASES_WORD_HIRAGANA,
  BASES_WORD_KATAKANA,
  BASES_WORD_KANJI,
  BASES_WORD_SELECT,
  BASES_WORD_DELETE,
  BASES_WORD_DEFAULT,
  // the same six in orange, for the one with the hand on it
  BASES_WORD_HIRAGANA_LIT,
  BASES_WORD_KATAKANA_LIT,
  BASES_WORD_KANJI_LIT,
  BASES_WORD_SELECT_LIT,
  BASES_WORD_DELETE_LIT,
  BASES_WORD_DEFAULT_LIT,
  BASES_BLUE_BACKGROUND,
  // torn parchment, behind the prompts
  BASES_LARGE_PARCHMENT,
  BASES_SMALL_PARCHMENT,
  // these three frames have a ninth part that fills the middle
  BASES_ORNATE_TILES,
  // a thin line with a flourish at its right end
  BASES_DIVIDER = 0x80,
  BASES_BONUS_EXP_BOX,
  BASES_GREEN_KNOB_2,
  BASES_GREEN_GROOVE_2 = 0x85,
  BASES_ORANGE_KNOB = 0x88,
  BASES_ORANGE_GROOVE = 0x8B,
  BASES_GREY_TILES = 0x8E,
  BASES_GREEN_TILES = 0x97,
  BASES_STAR = 0xA0,
  BASES_GREY_STRIP,
  BASES_LINE_PARCHMENT,
  BASES_DEFAULT_BUTTON,
  BASES_OK_BUTTON,
  BASES_COLOR_BAR,
  BASES_OWNER_PLATE,
  BASES_DARK_BLUE_BACKGROUND,
  // a flat brace: its left end, its middle and its right end
  BASES_BRACE_LEFT,
  BASES_BRACE_MIDDLE,
  BASES_BRACE_RIGHT,
  // parchment with the arms of the mercenaries
  BASES_REPORT_BOARD,
  BASES_WORD_END,
  BASES_WORD_END_LIT
} BasesPicture;

// the parts of a frame, which follow each other in the file
typedef enum FramePart {
  FRAME_BOTTOM_LEFT,
  FRAME_TOP_LEFT,
  FRAME_LEFT,
  FRAME_RIGHT,
  FRAME_TOP,
  FRAME_BOTTOM,
  FRAME_BOTTOM_RIGHT,
  FRAME_TOP_RIGHT,
  FRAME_MIDDLE
} FramePart;

// window/kyoten_title.cms (TITLE_PICTURES): two plates for the title of a screen, and after them the names of the screens
typedef enum BasesTitlePicture {
  TITLE_TALL_PLATE,
  TITLE_PLATE
} BasesTitlePicture;

#endif
