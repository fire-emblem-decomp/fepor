// the pictures of window/xinfo.tpl (lbl_803757BC): the parts the windows and panels of the map and of the unit window are made of
#ifndef GAME_XINFO_PICTURES_H
#define GAME_XINFO_PICTURES_H

typedef enum XinfoPicture {
  // the plain bronze frame. its edges are 8 pixels wide and get stretched
  XINFO_PLAIN_TOP_LEFT,
  XINFO_PLAIN_TOP_RIGHT,
  XINFO_PLAIN_BOTTOM_LEFT,
  XINFO_PLAIN_BOTTOM_RIGHT,
  XINFO_PLAIN_ROW,
  XINFO_PLAIN_COLUMN,
  // the frame with twigs in its corners
  XINFO_TWIGS_TOP_LEFT,
  XINFO_TWIGS_TOP_RIGHT,
  XINFO_TWIGS_BOTTOM_LEFT,
  XINFO_TWIGS_BOTTOM_RIGHT,
  XINFO_TWIGS_TOP,
  XINFO_TWIGS_BOTTOM,
  // the frame of the list of items, with two ornaments for its middle
  XINFO_ITEMS_TOP_LEFT,
  XINFO_ITEMS_TOP_RIGHT,
  XINFO_ITEMS_BOTTOM_LEFT,
  XINFO_ITEMS_BOTTOM_RIGHT,
  XINFO_ITEMS_BOTTOM,
  XINFO_ITEMS_LEFT,
  XINFO_ITEMS_RIGHT,
  XINFO_ITEMS_MIDDLE_LEFT,
  XINFO_ITEMS_MIDDLE_RIGHT,
  // golden panels
  XINFO_PANEL_UNIT,
  XINFO_PANEL_HALF,
  XINFO_PANEL_LINE,
  XINFO_PANEL_SHORT_LINE,
  // panels with their labels painted on, in the language of the game
  XINFO_PANEL_BATTLE,
  XINFO_PANEL_BONUS,
  XINFO_PANEL_CAPACITY,
  XINFO_PAGE_PLATE,
  // the round end of the black strip behind a title
  XINFO_TITLE_END,
  XINFO_NAME_PLATE,
  XINFO_SHORT_NAME_PLATE,
  XINFO_LINE,
  XINFO_BACKGROUND,
  // grey, the colour comes from the code. they point down
  XINFO_BIG_ARROW,
  XINFO_SMALL_ARROW,
  // the transformation gauge of each tribe, and what fills it
  XINFO_GAUGE_BIRD,
  XINFO_GAUGE_BEAST,
  XINFO_GAUGE_DRAGON,
  XINFO_GAUGE_FILL,
  XINFO_DIAMOND,
  // green digits with a plus, and orange ones with a minus below them
  XINFO_BONUS_DIGITS,
  // behind the line that names a place or an item on the map
  XINFO_CAPTION,
  // three frames with an ornament above and below, and what fills them
  XINFO_SILVER_TOP,
  XINFO_SILVER_BOTTOM,
  XINFO_SILVER_SIDE,
  XINFO_SILVER_FILL,
  XINFO_BRONZE_TOP,
  XINFO_BRONZE_BOTTOM,
  XINFO_BRONZE_SIDE,
  XINFO_BRONZE_FILL,
  XINFO_NARROW_TOP,
  XINFO_NARROW_BOTTOM,
  XINFO_NARROW_SIDE,
  XINFO_NARROW_FILL,
  XINFO_PARCHMENT,
  XINFO_WIDE_PARCHMENT,
  // white, the glow behind the entry the cursor is on: its round end and its middle
  XINFO_GLOW_END = 0x43,
  XINFO_GLOW_MIDDLE,
  XINFO_GREY_TOP_LEFT,
  XINFO_GREY_TOP,
  XINFO_GREY_TOP_RIGHT,
  XINFO_GREY_LEFT,
  XINFO_GREY_RIGHT,
  XINFO_GREY_BOTTOM_LEFT,
  XINFO_GREY_BOTTOM,
  XINFO_GREY_BOTTOM_RIGHT,
  // a yellow sign with an exclamation mark
  XINFO_WARNING
} XinfoPicture;

#endif
