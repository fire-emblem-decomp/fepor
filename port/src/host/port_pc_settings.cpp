// the PC Settings page of the game's own menus, see include/game/port_pc_settings.h. the Options screen's code draws
// it, the rows and their values come from port_pc_rows.cpp
#include "m2c/m2c_prelude.h"

#include "port_button_icons.hpp"
#include "port_page_text.hpp"
#include "port_pc_plaque.hpp"
#include "port_pc_rows.hpp"
#include "port_pc_text.hpp"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include "game/save/system_record.h"
#include "game/system/game_flags.h"
#include "game/system/pad_record.h"
#include "game/gfx/texture_palette.h"
#include "game/game_new.h"
#include "game/port_file_menu.h"
#include "game/port_map_menu.h"
#include "game/port_options.h"
#include "game/port_page.h"
#include "game/port_pc_settings.h"
#include "game/gfx/scroll_bar.h"
#include "game/proto/text_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/text_functions_apart.h"
#include "game/proto/map_functions.h"
#include "game/proto/ctrl_info_hide.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/file_cache.h"
#include "game/proto/fade.h"
#include "game/proto/menu_backdrop.h"
#include "game/proto/sound_manager.h"

namespace {

using namespace fepor_pc;

constexpr u32 PAD_UP = 0x08000008;
constexpr u32 PAD_DOWN = 0x04000004;
constexpr u32 PAD_LEFT = 0x01000001;
constexpr u32 PAD_RIGHT = 0x02000002;
constexpr u32 PAD_A = 0x100;
constexpr u32 PAD_B = 0x200;

// the Options list
constexpr int ORIGINAL_ROWS = 22;
constexpr int LIST_ROWS = ORIGINAL_ROWS + 1;
// below Screen, which also opens a page of its own
constexpr int LIST_ROW = 13;
// the case of ConfigDrawRow that draws a slider from F61
constexpr int SLIDER_ROW = 4;

// the File Menu's state that builds the list
constexpr s32 FILE_LIST_STATE = 0x32;

// the Options screen keeps 0 in STATE
constexpr s16 PAGE_STATE = 1;
constexpr int VISIBLE = 8;
constexpr s32 WHITE = 1;
constexpr s32 GREEN = 0x14;
constexpr u8 BRIGHT = 0x80;
constexpr u8 DIM = 0x40;
// the list's own z, and the scroll arrows' in front of it
constexpr f32 LIST_Z = 140.0f;
constexpr f32 ARROW_Z = 130.0f;

using Screen = void (*)(Proc802B0BB8 *);

// the one picture of the page's own plaque, laid out as a loaded texture file
struct PlaqueFile {
  ResFixHdr HEADER;
  ResFixPair PAIR;
  ResFixA IMAGE;
};
// gx reads textures on 32 bytes
constexpr u32 TEXTURE_ALIGN = 32;
constexpr u32 FORMAT_RGBA8 = 6;
constexpr u32 FORMAT_CMPR = 14;
// the colours of the word on the original plaque
constexpr GXColor TITLE_COLOUR = {0xD4, 0xC8, 0x84, 0xFF};
constexpr GXColor TITLE_SHADOW = {0x00, 0x00, 0x00, 0xFF};
// the font's capitals at TITLE_SCALE are as tall as the original word's, and at this place they share its baseline
constexpr int TITLE_CENTRE = 118;
constexpr int TITLE_Y = 25;

ConfigEntry LIST[LIST_ROWS];
PlaqueFile *PLAQUE;
// the page's first line opens the Controls page (port_page.cpp), the options follow it
constexpr int LINK = 0;
constexpr int PAGE_ROWS = ROWS + 1;
int option_of(int LINE) { return LINE - 1; }

ConfigEntry PAGE[PAGE_ROWS];
// the words of the entries above in the game's language, and of the menu entries that open the page
std::string PAGE_NAMES[PAGE_ROWS];
std::string PAGE_HELP[PAGE_ROWS];
std::string TITLE;
std::string TITLE_HELP;
std::string MAP_MENU_NAME;
// the arrows beside a value, for the rows that show one choice
Arrow80057BE4 ARROWS[ROWS][2];
ConfigModeProc *OPEN;
Screen HIDE;
Screen SHOW;
bool DRAWING_SLIDER;
bool SLIDING;
int ROW_RIGHT;
int HELP_RIGHT;

bool is_page(const ConfigModeProc *PROC) { return PROC->W.STATE == PAGE_STATE; }

// the game keeps these strings in writable records
char *text(const char *TEXT) { return const_cast<char *>(TEXT); }

void sound(const char *NAME) { SFXPlay(NAME, 0x64); }

Lang game_language() { return language(SYSTEM_RECORD.lang); }

// the game's own message, copied out of its substitution buffer
std::string message(const char *KEY) { return MessageGet(KEY); }

void title_words() {
  TITLE = title(game_language());
  TITLE_HELP = title_help(game_language());
}

ConfigEntry *list(const ConfigEntry *ORIGINAL) {
  if (!LIST[0].NAME) {
    std::copy(ORIGINAL, ORIGINAL + LIST_ROW, LIST);
    std::copy(ORIGINAL + LIST_ROW, ORIGINAL + ORIGINAL_ROWS, LIST + LIST_ROW + 1);
    LIST[LIST_ROW] = {1, 0, 0, nullptr, nullptr};
  }
  // a loaded card can change the language
  title_words();
  LIST[LIST_ROW].NAME = text(TITLE.c_str());
  LIST[LIST_ROW].HELP = text(TITLE_HELP.c_str());
  return LIST;
}

void set_brightness(u8 LEVEL) {
  Gfx2DStateBegin();
  Gfx2DStateBrightness(LEVEL);
  Gfx2DStateEnd();
}

int width(const std::string &TEXT) { return TextWidth(text(TEXT.c_str()), -1, 1.0f); }

// draws TEXT and returns the x it ends at
int draw_text(int X, int Y, s32 COLOUR, const std::string &TEXT) {
  TextQueueStyled(static_cast<s16>(X), static_cast<s16>(Y), COLOUR, 0, 0, TEXT.c_str(), 1.0f, 0.0f);
  const int END = X + width(TEXT);
  ROW_RIGHT = std::max(ROW_RIGHT, END);
  return END;
}

void draw_arrow(Arrow80057BE4 &ARROW, int X, int Y, bool SHOWN) {
  SideArrowSetPlace(&ARROW, X, Y);
  SideArrowSetShown(&ARROW, SHOWN);
  SideArrowDraw(&ARROW);
}

void draw_cycle_arrows(int ROW, int Y, const RowLayout &LAYOUT) {
  const bool ON = enabled(ROW);
  const f32 DEPTH = Gfx2DGetDepth();
  draw_arrow(ARROWS[ROW][0], LAYOUT.ARROW_LEFT, Y + 14, ON && active(ROW) > 0);
  draw_arrow(ARROWS[ROW][1], LAYOUT.ARROW_RIGHT, Y + 14, ON && active(ROW) < count(ROW) - 1);
  // the arrows move the origin and the depth
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, LIST_Z, 1.0f);
  Gfx2DStateMoveDepth(DEPTH - LIST_Z);
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
}

// the rows that name a button show its icon, as long as the icons are not the GameCube's
std::string with_icons(int ROW, const std::string &TEXT) {
  switch (row(ROW).ID) {
  case FEPOR_OPT_GAME_HOLD_A_SPEED: return fepor_icons::with_button(TEXT, "A", 0x27);
  case FEPOR_OPT_GAME_SKIP_ENEMY_PHASE: return fepor_icons::with_button(TEXT, "Start", 0x32);
  default: return TEXT;
  }
}

unsigned int HELP_ICONS;

// the help lines are strings the game's own code draws, so they are written again when the icons change
void write_help() {
  HELP_ICONS = fepor_icons::generation();
  for (int i = 0; i < PAGE_ROWS; i++) {
    const int ROW = option_of(i);
    PAGE_HELP[i] = i == LINK ? fepor_page::word(fepor_page::Word::LinkHelp, game_language()) : with_icons(ROW, help(ROW, game_language()));
    PAGE[i].HELP = text(PAGE_HELP[i].c_str());
    HELP_RIGHT = std::max(HELP_RIGHT, 100 + width(PAGE_HELP[i]));
  }
}

// a row that opens something, with the game's own sign and word for it
void draw_link(int X, int Y, const std::string &NAME) {
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
  draw_text(X + NAME_X, Y, WHITE, NAME);
  draw_text(X + VALUE_X, Y, WHITE, message("MCFG_ADJUST_A"));
}

void draw_page_row(ConfigModeProc *PROC, int LINE, f32 X, f32 Y) {
  const int TOP = static_cast<int>(Y);
  if (HELP_ICONS != fepor_icons::generation()) write_help();
  if (LINE == LINK) {
    draw_link(static_cast<int>(X), TOP, PAGE_NAMES[LINK]);
    return;
  }
  const int ROW = option_of(LINE);
  set_brightness(enabled(ROW) ? BRIGHT : DIM);
  if (row(ROW).SHOW == Show::Slider) {
    // the original code draws the name and the bar
    PROC->W.GRID = static_cast<u8>(active(ROW));
    DRAWING_SLIDER = true;
    ConfigDrawRow(PROC, LINE, X, Y);
    DRAWING_SLIDER = false;
  } else {
    Gfx2DStateBegin();
    Gfx2DStateTexture(0, 0x13);
    Gfx2DStateEnd();
    const RowLayout LAYOUT = layout(ROW, static_cast<int>(X), game_language(), message, width);
    for (const Piece &PIECE : LAYOUT.PIECES) {
      if (PIECE.TONE == Tone::Note) set_brightness(DIM);
      draw_text(PIECE.X, TOP, PIECE.TONE == Tone::Chosen ? GREEN : WHITE, with_icons(ROW, PIECE.TEXT));
    }
    if (row(ROW).SHOW == Show::Cycle) {
      set_brightness(enabled(ROW) ? BRIGHT : DIM);
      draw_cycle_arrows(ROW, TOP, LAYOUT);
    }
  }
  set_brightness(BRIGHT);
}

void place_cursor(ConfigModeProc *PROC) {
  PROC->W.HAND_TICKS_LEFT = 4;
  PROC->W.X0 = PROC->W.X;
  PROC->W.Y0 = PROC->W.Y;
  PROC->W.X1 = 0x14;
  PROC->W.Y1 = static_cast<s16>(((PROC->W.SELECTION - PROC->W.TOP) << 5) + 0x7F);
}

// the same scrolling as ConfigInput: the list moves when the cursor would reach its first or last visible row
void move(ConfigModeProc *PROC, int STEP) {
  ConfigModeWork &W = PROC->W;
  const int NEXT = std::clamp(W.SELECTION + STEP, 0, PAGE_ROWS - 1);
  if (NEXT != W.SELECTION) {
    fepor_options::save_staged();
    sound("SFX_SYS_CURSOR_WINDOW_MOVE1");
  }
  W.SELECTION = static_cast<u8>(NEXT);
  if (STEP < 0 && W.SELECTION <= W.TOP && W.TOP != 0) {
    W.TOP--;
    W.SCROLL = -1.0f;
    SideArrowPress(W.UP);
  }
  if (STEP > 0 && W.SELECTION - W.TOP >= VISIBLE - 1 && W.TOP < PAGE_ROWS - VISIBLE) {
    W.TOP++;
    W.SCROLL = 1.0f;
    SideArrowPress(W.DOWN);
  }
  place_cursor(PROC);
}

void change(int ROW, int DIRECTION) {
  if (!step(ROW, DIRECTION)) return;
  if (row(ROW).SHOW == Show::Slider) {
    SLIDING = true;
    return;
  }
  fepor_options::save_staged();
  sound("SFX_SYS_CURSOR_WINDOW_MOVE2");
  if (row(ROW).SHOW == Show::Cycle) SideArrowPress(&ARROWS[ROW][DIRECTION > 0]);
}

void hide_opener(Proc802B0BB8 *PROC) { HIDE(PROC->PARENT); }

void show_opener(Proc802B0BB8 *PROC) { SHOW(PROC->PARENT); }

// the wood without its word, built once from the five language versions of the plaque. empty when a version is missing
const std::vector<unsigned char> &plaque_pixels() {
  static const std::vector<unsigned char> TILES = [] {
    std::vector<Pixels> VERSIONS;
    for (const char *PATH : {"window/configmode.tpl", "window/D_configmode.tpl", "window/F_configmode.tpl",
                             "window/S_configmode.tpl", "window/I_configmode.tpl"}) {
      if (DVDConvertPathToEntrynum(PATH) < 0) return std::vector<unsigned char>();
      ResFixHdr *FILE = TexturesLoad(text(PATH));
      const ResFixA *IMAGE = PORT_PTR(ResFixA, TexturesGet(FILE, 0)->a);
      const bool KNOWN = IMAGE->width == PLAQUE_WIDTH && IMAGE->height == PLAQUE_HEIGHT && IMAGE->format == FORMAT_CMPR;
      if (KNOWN) VERSIONS.push_back(decode_plaque(static_cast<const unsigned char *>(PORT_PTR(void, IMAGE->data))));
      TexturesRelease(FILE);
      if (!KNOWN) return std::vector<unsigned char>();
    }
    return tile_plaque(blank_plaque(VERSIONS));
  }();
  return TILES;
}

void make_plaque() {
  const std::vector<unsigned char> &TILES = plaque_pixels();
  if (TILES.empty()) return;
  const u32 OFFSET = (sizeof(PlaqueFile) + TEXTURE_ALIGN - 1) / TEXTURE_ALIGN * TEXTURE_ALIGN;
  PLAQUE = static_cast<PlaqueFile *>(__nw__FUl(OFFSET + static_cast<u32>(TILES.size()) + TEXTURE_ALIGN));
  if (!PLAQUE) return;
  auto *DATA = reinterpret_cast<unsigned char *>(PLAQUE) + OFFSET;
  DATA += (TEXTURE_ALIGN - port_addr32(DATA) % TEXTURE_ALIGN) % TEXTURE_ALIGN;
  std::copy(TILES.begin(), TILES.end(), DATA);
  *PLAQUE = PlaqueFile();
  // the words resFixup leaves in a loaded file
  PLAQUE->HEADER.magic = 0x0020AF31;
  PLAQUE->HEADER.count = 1;
  PORT_P32_WORD(PLAQUE->HEADER.pairs) = port_addr32(&PLAQUE->PAIR);
  PORT_P32_WORD(PLAQUE->PAIR.a) = port_addr32(&PLAQUE->IMAGE);
  PLAQUE->IMAGE.width = PLAQUE_WIDTH;
  PLAQUE->IMAGE.height = PLAQUE_HEIGHT;
  PLAQUE->IMAGE.format = FORMAT_RGBA8;
  PORT_P32_WORD(PLAQUE->IMAGE.data) = port_addr32(DATA);
  PLAQUE->IMAGE.minFilter = 1;
  PLAQUE->IMAGE.magFilter = 1;
  PLAQUE->IMAGE.done = 1;
}

void draw_title_word(int X, int Y, f32 SCALE, GXColor COLOUR) {
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(static_cast<f32>(X), static_cast<f32>(Y));
  Gfx2DSetGXColor(COLOUR);
  Gfx2DSetScale(SCALE);
  Gfx2DSetSlant(0.0f);
  Gfx2DSetShadow(0, 2.0f);
  Gfx2DSetOutline(0, 1.0f);
  Gfx2DSetText(TITLE.c_str());
  Gfx2DEndDraw();
}

Arrow80057BE4 *scroll_arrow(s32 DIRECTION, s32 Y) {
  auto *ARROW = SideArrowConstruct(static_cast<Arrow80057BE4 *>(__nw__FUl(sizeof(Arrow80057BE4))), DIRECTION);
  SideArrowSetPlace(ARROW, 0x22A, Y);
  SideArrowSetJumps(ARROW, 0);
  SideArrowSetSmall(ARROW, 1);
  SideArrowSetDepth(ARROW, ARROW_Z);
  return ARROW;
}

void start(Proc802B0BB8 *BASE) {
  auto *PROC = view_of<ConfigModeProc>(BASE);
  PROC->W = ConfigModeWork();
  PROC->W.STATE = PAGE_STATE;
  PROC->W.ITEM_COUNT = PAGE_ROWS;
  PROC->W.X = 0x14;
  PROC->W.Y = 0x7F;
  title_words();
  for (int i = 0; i < PAGE_ROWS; i++) {
    PAGE_NAMES[i] = i == LINK ? fepor_page::word(fepor_page::Word::Controls, game_language()) : name(option_of(i), game_language(), message);
    PAGE[i] = {1, 0, 0, text(PAGE_NAMES[i].c_str()), nullptr};
  }
  for (int i = 0; i < ROWS; i++) {
    if (row(i).SHOW != Show::Cycle) continue;
    for (int j = 0; j < 2; j++) {
      SideArrowConstruct(&ARROWS[i][j], j ? 2 : 1);
      SideArrowSetSmall(&ARROWS[i][j], 1);
      SideArrowSetDepth(&ARROWS[i][j], ARROW_Z);
    }
  }
  write_help();
  PROC->W.UP = scroll_arrow(8, 0x7E);
  PROC->W.DOWN = scroll_arrow(4, 0x176);
  make_plaque();
  SLIDING = false;
  OPEN = PROC;
  char PATH[0x40];
  LanguagePath(PATH, text("window/"), text("configmode.cms"));
  CachePreload(PATH);
}

void finish(Proc802B0BB8 *BASE) {
  auto *PROC = view_of<ConfigModeProc>(BASE);
  if (OPEN != PROC) return;
  OPEN = nullptr;
  fepor_options::save_staged();
  SideArrowDestroy(PROC->W.UP, 1);
  SideArrowDestroy(PROC->W.DOWN, 1);
  for (int i = 0; i < ROWS; i++) {
    if (row(i).SHOW != Show::Cycle) continue;
    for (Arrow80057BE4 &ARROW : ARROWS[i]) SideArrowDestroy(&ARROW, 0);
  }
  if (PROC->W.DRAW_PROC) ProcEnd(PROC->W.DRAW_PROC);
  if (PROC->W.TEXTURES) TexturesReleaseSlot(&PROC->W.TEXTURES);
  if (PLAQUE) __dl__FPv(PLAQUE);
  PLAQUE = nullptr;
  ProcEndByName("E_BackDraw");
}

void draw(Proc802B0BB8 *PROC) { ConfigDraw(view_of<ConfigModeProc>(PROC)); }

void load(Proc802B0BB8 *BASE) {
  auto *PROC = view_of<ConfigModeProc>(BASE);
  char PATH[0x40];
  LanguagePath(PATH, text("window/"), text("configmode.cms"));
  if (!(CacheGetFlags(PATH) & 0x2000)) return;
  TexturesLoadSlot(&PROC->W.TEXTURES, PATH);
  PROC->W.DRAW_PROC = static_cast<Proc802B0BB8 *>(AutoCall(reinterpret_cast<void *>(draw), reinterpret_cast<sptr>(BASE)));
  ProcWake(BASE);
}

void input(Proc802B0BB8 *BASE) {
  auto *PROC = view_of<ConfigModeProc>(BASE);
  const u32 HELD = PLAYER_PAD->held;
  const u32 REPEAT = PLAYER_PAD->trig;
  if (HELD & (PLAYER_PAD->prev ^ HELD) & PAD_B) {
    sound("SFX_SYS_CANCEL1");
    fepor_options::save_staged();
    ProcWake(BASE);
    return;
  }
  if (REPEAT & PAD_UP) move(PROC, -1);
  if (REPEAT & PAD_DOWN) move(PROC, 1);
  if (PROC->W.SELECTION == LINK) {
    // the game stands still from its next frame on and goes on here when the page closes
    if (HELD & (PLAYER_PAD->prev ^ HELD) & PAD_A) {
      sound("SFX_SYS_SELECT1");
      fepor_page_open(FEPOR_PAGE_CONTROLS, 1);
    }
    return;
  }
  const int ROW = option_of(PROC->W.SELECTION);
  // a stick pushed up or down is rarely quite straight, and a list that scrolls by would change every row it passes
  const bool SCROLLING = (HELD & (PAD_UP | PAD_DOWN)) != 0;
  const u32 TURN = SCROLLING ? 0 : row(ROW).SHOW == Show::Slider ? HELD : REPEAT;
  if (TURN & PAD_LEFT) change(ROW, -1);
  if (TURN & PAD_RIGHT) change(ROW, 1);
  if (SLIDING && !(HELD & (PAD_LEFT | PAD_RIGHT))) {
    SLIDING = false;
    fepor_options::save_staged();
  }
}

ProcWord word(const char *TEXT) { return reinterpret_cast<ProcWord>(TEXT); }
ProcWord word(void (*CALL)(Proc802B0BB8 *)) { return reinterpret_cast<ProcWord>(CALL); }
ProcWord word(void (*CALL)(void *)) { return reinterpret_cast<ProcWord>(CALL); }

// the order of ConfigScript, between a fade that hides the opener and one that shows it again
ProcWord SCRIPT[] = {
  0x00002003, word("E_PcSettings"),
  0x00002004, word(finish),
  0x00032102, 0x00000032, 0x00001104,
  0x0000200F, word(hide_opener),
  0x0000200F, word(start),
  0x0000201A, word(load),
  0x0000200F, word(MenuBackdropOpen),
  0x00022102, 0x00000032, 0x00001104,
  0x0000201A, word(input),
  0x00032102, 0x00000032, 0x00001104,
  0x0000200F, word(finish),
  0x0000200F, word(show_opener),
  0x00022102, 0x00000032, 0x00001104,
  0x00000000,
};

void open(Proc802B0BB8 *OPENER, Screen HIDE_SCREEN, Screen SHOW_SCREEN) {
  HIDE = HIDE_SCREEN;
  SHOW = SHOW_SCREEN;
  ROW_RIGHT = 0;
  HELP_RIGHT = 0;
  // the opener waits until the page ends
  ProcStartBlocking(SCRIPT, OPENER);
}

// the map menu's own drawing while the page hides it
void (*MAP_MENU_DRAW)(Proc802B0BB8 *);

// the map and the menu stop behind the page. the panels at the edges and the button panel left when the menu opened, the last of
// them may still be on its way
void hide_map_menu(Proc802B0BB8 *MENU) {
  MAP_MENU_DRAW = MENU->ONTICK;
  MENU->ONTICK = nullptr;
  MapViewHold(0);
  CtrlInfoHide();
}

void show_map_menu(Proc802B0BB8 *MENU) {
  MapViewRelease(nullptr);
  MENU->ONTICK = MAP_MENU_DRAW;
}

// Options, the third entry of the original list
constexpr int MAP_MENU_OPTIONS = 2;
constexpr int MAP_MENU_ROOM = 8;

} // namespace

// the state dump prints this name
class MapMenuPcSettings : public Item802905A8 {
public:
  char *v1() override {
    MAP_MENU_NAME = map_menu_name(game_language());
    return text(MAP_MENU_NAME.c_str());
  }
  char *v2() override {
    title_words();
    return text(TITLE_HELP.c_str());
  }
  // left out (3) while a tutorial plays, its recorded presses count the original rows. Suspend looks at the same flag
  s32 v6() override { return lbl_803753B0 & 0x10 ? 3 : 0; }
  s32 v9(MenuProc *MENU, MenuItemProc *) override {
    open(process_of(MENU), hide_map_menu, show_map_menu);
    // the select sound, and the menu stays
    return 4;
  }
};

Item8028E4B4 *const *fepor_map_menu_items(Item8028E4B4 *const *ORIGINAL) {
  static MapMenuPcSettings ITEM;
  static Item8028E4B4 *ITEMS[MAP_MENU_ROOM];
  if (!fepor_pc_entries()) return ORIGINAL;
  int AT = 0;
  for (int i = 0; ORIGINAL[i] && AT < MAP_MENU_ROOM - 2; i++) {
    ITEMS[AT++] = ORIGINAL[i];
    if (i == MAP_MENU_OPTIONS) ITEMS[AT++] = &ITEM;
  }
  return ITEMS;
}

extern "C" {

int fepor_pc_entries(void) {
  static const bool SHOWN = [] {
    const char *FORCED = std::getenv("FEPOR_PC_SETTINGS");
    if (FORCED && *FORCED) return std::strcmp(FORCED, "0") != 0;
    const char *WINDOW_MODE = std::getenv("FEPOR_WINDOW");
    return !(WINDOW_MODE && std::strcmp(WINDOW_MODE, "background") == 0);
  }();
  return SHOWN;
}

// before the game has a language, which it takes from the console's or a save, the option stands in
int fepor_page_language(void) { return SYSTEM_RECORD.lang ? static_cast<int>(game_language()) : fepor_option_language(); }

int fepor_pc_config_rows(void) { return fepor_pc_entries() ? LIST_ROWS : ORIGINAL_ROWS; }

ConfigEntry *fepor_pc_config_entries(const ConfigModeProc *PROC, ConfigEntry *ORIGINAL) {
  if (is_page(PROC)) return PAGE;
  return fepor_pc_entries() ? list(ORIGINAL) : ORIGINAL;
}

int fepor_pc_config_row(const ConfigModeProc *PROC, int ROW) {
  if (is_page(PROC)) return SLIDER_ROW;
  if (!fepor_pc_entries() || ROW < LIST_ROW) return ROW;
  return ROW == LIST_ROW ? ORIGINAL_ROWS : ROW - 1;
}

int fepor_pc_config_input(ConfigModeProc *PROC, u32 PRESS) {
  if (!fepor_pc_entries() || PROC->W.SELECTION != LIST_ROW) return 0;
  if (PRESS & PAD_A) {
    sound("SFX_SYS_SELECT1");
    open(process_of(PROC), [](Proc802B0BB8 *OPENER) { ConfigHide(view_of<ConfigModeProc>(OPENER)); },
         [](Proc802B0BB8 *OPENER) { ConfigShow(view_of<ConfigModeProc>(OPENER)); });
  }
  return 1;
}

int fepor_pc_draw_row(ConfigModeProc *PROC, int ROW, f32 X, f32 Y) {
  if (is_page(PROC)) {
    if (DRAWING_SLIDER) return 0;
    draw_page_row(PROC, ROW, X, Y);
    return 1;
  }
  if (!fepor_pc_entries() || ROW != LIST_ROW) return 0;
  draw_link(static_cast<int>(X), static_cast<int>(Y), LIST[LIST_ROW].NAME);
  return 1;
}

ResFixHdr *fepor_pc_plaque(const ConfigModeProc *PROC) {
  return is_page(PROC) && PLAQUE ? &PLAQUE->HEADER : PROC->W.TEXTURES;
}

void fepor_pc_draw_title(const ConfigModeProc *PROC) {
  if (!is_page(PROC) || !PLAQUE) return;
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-1.0f);
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
  const f32 SCALE = title_scale(width(TITLE));
  const int X = TITLE_CENTRE - TextWidth(text(TITLE.c_str()), -1, SCALE) / 2;
  draw_title_word(X + 1, TITLE_Y + 1, SCALE, TITLE_SHADOW);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-0.5f);
  Gfx2DStateEnd();
  draw_title_word(X, TITLE_Y, SCALE, TITLE_COLOUR);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(1.5f);
  Gfx2DStateEnd();
}

s32 fepor_file_menu_y(s32 COUNT, s32 ROW) {
  // the original's places, centred for up to six entries. seven keep that centre
  if (COUNT <= 6) return (6 - COUNT) * 30 + ROW * 60 + 45;
  return 39 + ROW * 52;
}

char *fepor_file_menu_name(void) {
  title_words();
  return text(TITLE.c_str());
}

void fepor_file_menu_add(FileMenuState *MENU) {
  if (!fepor_pc_entries()) return;
  FileMenuEntryInit(&MENU->ITEMS[MENU->LIST_COUNT], MENU->LIST_COUNT, FILE_MENU_PC_TYPE);
  MENU->LIST_COUNT++;
}

int fepor_file_menu_open(Proc802B0BB8 *PROC, FileMenuState *MENU, s32 TYPE) {
  if (TYPE != FILE_MENU_PC_TYPE) return 0;
  // the entries are parked beside the 4:3 picture, where a wide one would show them
  for (FileMenuItem &ITEM : MENU->ITEMS) {
    ITEM.STATE = 0;
    ITEM.FLAGS = 0;
  }
  MENU->STATE = FILE_LIST_STATE;
  open(PROC, [](Proc802B0BB8 *) { ProcEndByName("E_BackDraw"); }, [](Proc802B0BB8 *OPENER) { MenuBackdropOpen2(OPENER); });
  return 1;
}

int fepor_pc_stats(FeporPcStats *STATS) {
  if (!OPEN) return 0;
  const int LINE = OPEN->W.SELECTION;
  const bool ON_LINK = LINE == LINK;
  *STATS = {LINE, OPEN->W.TOP, ROW_RIGHT, HELP_RIGHT, ON_LINK || enabled(option_of(LINE)),
            ON_LINK ? "Controls" : row(option_of(LINE)).NAME.IN[0], process_of(OPEN)->PARENT->NAME};
  return 1;
}

} // extern "C"
