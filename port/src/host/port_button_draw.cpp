#include "m2c/m2c_prelude.h"

#include <dolphin/gx.h>

// the pictures here stay for good, so they are no texture objects of one frame (see game/port_texobj.h)
#undef GXInitTexObj

#include <algorithm>
#include <cmath>
#include <cstring>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "game/save/system_record.h"
#include "game/gfx/texture_palette.h"
#include "game/map/game_state.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/port_button_icons.h"
#include "game/proto/Prim2D.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/text_color_get.h"
#include "port_button_icons.hpp"

// puts the button icons on the game's screens. the pictures are made once at eight pixels per game pixel with their smaller
// sizes, so the icon is sharp in a large window and smooth in a small one

namespace {

using fepor_art::Icon;
using fepor_art::Picture;
using fepor_art::Prompt;
using fepor_corner::Place;
using fepor_corner::Point;
using fepor_corner::Spot;
using fepor_icons::Kind;

constexpr int SCALE = 8;

struct Texture {
  TexObj OBJ;
  std::vector<u8> DATA;
  // in game pixels
  f32 WIDTH = 0.0f, HEIGHT = 0.0f;
  int SCALE = 0;
};

// one level in the console's rgba8 tiles
void append(std::vector<u8> &OUT, const Picture &P) {
  const int ACROSS = (P.WIDTH + 3) / 4, DOWN = (P.HEIGHT + 3) / 4;
  const size_t START = OUT.size();
  OUT.resize(START + static_cast<size_t>(ACROSS) * DOWN * 64);
  for (int y = 0; y < P.HEIGHT; y++) {
    for (int x = 0; x < P.WIDTH; x++) {
      u8 *CELL = &OUT[START + (static_cast<size_t>(y / 4) * ACROSS + x / 4) * 64 + (y % 4 * 4 + x % 4) * 2];
      const fepor_art::Colour &C = P.PIXELS[static_cast<size_t>(y) * P.WIDTH + x];
      CELL[0] = C.A;
      CELL[1] = C.R;
      CELL[32] = C.G;
      CELL[33] = C.B;
    }
  }
}

std::unique_ptr<Texture> make_texture(Picture P, int PER_PIXEL, int LEVELS) {
  auto OUT = std::make_unique<Texture>();
  OUT->WIDTH = static_cast<f32>(P.WIDTH) / PER_PIXEL;
  OUT->HEIGHT = static_cast<f32>(P.HEIGHT) / PER_PIXEL;
  OUT->SCALE = PER_PIXEL;
  const u16 W = static_cast<u16>(P.WIDTH), H = static_cast<u16>(P.HEIGHT);
  append(OUT->DATA, P);
  for (int i = 1; i < LEVELS; i++) {
    P = fepor_art::halve(P);
    append(OUT->DATA, P);
  }
  GXInitTexObj(&OUT->OBJ, OUT->DATA.data(), W, H, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, LEVELS > 1 ? GX_TRUE : GX_FALSE);
  GXInitTexObjLOD(&OUT->OBJ, LEVELS > 1 ? GX_LIN_MIP_LIN : GX_LINEAR, GX_LINEAR, 0.0f, static_cast<f32>(LEVELS - 1), 0.0f, GX_FALSE, GX_FALSE,
                  GX_ANISO_1);
  return OUT;
}

std::string key_of(const Prompt &PROMPT) {
  std::string KEY;
  for (const Icon &I : PROMPT.ICONS) {
    KEY += std::to_string(static_cast<int>(I.KIND)) + "," + std::to_string(static_cast<int>(I.LOOK)) + "," + std::to_string(static_cast<int>(I.SIGN)) + "," +
           std::to_string(I.ARROWS) + (I.RIGHT ? "r" : "l") + I.TEXT + ";";
  }
  return KEY;
}

// every picture a run ever showed. aurora keeps a texture by its object, and there are only as many as buttons
std::map<std::string, std::unique_ptr<Texture>> TEXTURES;

template <typename Make>
Texture *cached(const std::string &KEY, const Make &MAKE) {
  std::unique_ptr<Texture> &SLOT = TEXTURES[KEY];
  if (!SLOT) SLOT = MAKE();
  return SLOT.get();
}

Texture *prompt_texture(const Prompt &PROMPT, int CELLS) {
  return cached(std::to_string(CELLS) + "|" + key_of(PROMPT), [&] { return make_texture(fepor_art::draw(PROMPT, CELLS, SCALE), SCALE, 5); });
}

int cells_of(int CODE) { return CODE >= 0x2D && CODE <= 0x30 ? 2 : CODE == 0x33 || CODE == 0x34 ? 2 : 1; }
int first_of(int CODE) { return CODE == 0x2E || CODE == 0x30 || CODE == 0x34 ? CODE - 1 : CODE; }

// a part of a texture through the 2D layer. the source is in the texture's own pixels
void quad(TexObj *OBJ, u16 FLAGS, f32 X, f32 Y, f32 W, f32 H, f32 Z, f32 U0, f32 V0, f32 U1, f32 V1, GXColor COLOUR) {
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, Z, 1.0f);
  Gfx2DStateTexture(OBJ, FLAGS);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetDrawDepth(0.0f);
  Gfx2DSetCorner1(X, Y, U0, V0);
  Gfx2DSetCorner2(X + W, Y + H, U1, V1);
  Gfx2DSetColor(COLOUR.r, COLOUR.g, COLOUR.b, COLOUR.a);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

void whole(Texture *T, f32 X, f32 Y, f32 W, f32 H, f32 Z, GXColor COLOUR) {
  quad(&T->OBJ, 0x11, X, Y, W, H, Z, 0.0f, 0.0f, T->WIDTH * T->SCALE, T->HEIGHT * T->SCALE, COLOUR);
}

constexpr GXColor WHITE = {255, 255, 255, 255};

// an icon around a point, at SIZE of its cell
void icon_at(int CODE, f32 X, f32 Y, f32 Z, f32 SIZE, GXColor COLOUR) {
  const Prompt &PROMPT = fepor_icons::code_prompt(CODE);
  if (PROMPT.ICONS.empty()) return;
  Texture *T = prompt_texture(PROMPT, cells_of(CODE));
  const f32 W = T->WIDTH * SIZE, H = T->HEIGHT * SIZE;
  whole(T, X - W * 0.5f, Y - H * 0.5f, W, H, Z, COLOUR);
}

// english, german, french, spanish, italian. the game's language 0 is japanese, which the pal disc shows in english
int language() {
  const int LANG = SYSTEM_RECORD.lang;
  return LANG >= 2 && LANG <= 5 ? LANG - 1 : 0;
}

// --- the corner of the map ---

using fepor_corner::Fixed;
using fepor_corner::LINE;
using fepor_corner::Word;

struct Corner {
  unsigned int GENERATION = 0;
  int STYLE = -1;
  int LANGUAGE = -1;
  Point DIAMOND;
  fepor_corner::Layout LAYOUT;
  int WORDS[6] = {};
};
Corner CORNER;

const int CODES[6] = {0x27, 0x28, 0x2B, 0x2A, 0x33, 0x32};

void lay_out(const u16 *IDS, int STYLE) {
  const int LANG = language();
  if (CORNER.GENERATION == fepor_icons::generation() && CORNER.STYLE == STYLE && CORNER.LANGUAGE == LANG) return;
  CORNER.GENERATION = fepor_icons::generation();
  CORNER.STYLE = STYLE;
  CORNER.LANGUAGE = LANG;
  Place PLACES[6];
  for (int i = 0; i < 6; i++) PLACES[i] = fepor_icons::action_place(i);
  const bool RIGHT = PLACES[0] == Place::Right;
  const Fixed &USUAL = fepor_corner::fixed(RIGHT, LANG);
  const Place STANDARD[2][6] = {{Place::Bottom, Place::Right, Place::Left, Place::Top, Place::RightBumper, Place::Start},
                                {Place::Right, Place::Bottom, Place::Top, Place::Left, Place::RightBumper, Place::Start}};
  // with bindings of the player's own the words find their places by themselves
  const bool AS_SHIPPED = std::equal(PLACES, PLACES + 6, STANDARD[RIGHT ? 1 : 0]);
  std::vector<fepor_corner::Button> BUTTONS;
  for (int i = 0; i < 6; i++) {
    fepor_corner::Button B;
    B.PLACE = PLACES[i];
    CORNER.WORDS[i] = IDS[i];
    if (const Word *W = fepor_corner::word(LANG, IDS[i])) {
      fepor_corner::set_word(B, *W);
      if (AS_SHIPPED && i >= 4) {
        B.FIXED = true;
        B.WORD = i == 4 ? USUAL.SHOULDER : USUAL.START;
        B.BROKEN = i == 4 && USUAL.BROKEN;
      }
    }
    BUTTONS.push_back(B);
  }
  CORNER.DIAMOND = USUAL.DIAMOND;
  CORNER.LAYOUT = fepor_corner::arrange(BUTTONS, fepor_corner::Manner::Around, USUAL.DIAMOND);
}

// a picture of the game's own archive, or a part of it
void piece(const SidebarProc *OBJECT, int ID, f32 X, f32 Y, f32 Z, f32 U, f32 V, f32 W, f32 H, u8 ALPHA) {
  const GXColor COLOUR = *TextColorGet(1);
  const ResFixPair *PAIR = TexturesGet(OBJECT->W.RESOURCE, ID);
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, Z, 1.0f);
  if (PORT_PTR(ResFixB, PAIR->b)) {
    Gfx2DStatePalettePicture(OBJECT->W.RESOURCE, ID, 0, 0x11);
  } else {
    Gfx2DStatePicture(OBJECT->W.RESOURCE, ID, 0x11);
  }
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetDrawDepth(0.0f);
  Gfx2DSetCorner1(X, Y, U, V);
  Gfx2DSetCorner2(X + W, Y + H, U + W, V + H);
  Gfx2DSetColor(COLOUR.r, COLOUR.g, COLOUR.b, ALPHA);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

} // namespace

extern "C" int fepor_icon_cell(int CODE, FeporIconCell *OUT) {
  const Prompt &PROMPT = fepor_icons::code_prompt(CODE);
  *OUT = FeporIconCell();
  OUT->WIDE = cells_of(CODE);
  OUT->HALF = CODE - first_of(CODE);
  if (!PROMPT.ICONS.empty()) {
    Texture *T = prompt_texture(PROMPT, OUT->WIDE);
    OUT->TEXTURE = &T->OBJ;
    OUT->U = 24.0f * OUT->HALF;
    OUT->SPAN = T->WIDTH;
    return 1;
  }
  return fepor_icons::adapter_cell(first_of(CODE), &OUT->CELL, &OUT->CELLS) ? 1 : 0;
}

extern "C" int fepor_icon_corner(SidebarProc *OBJECT, int STYLE) {
  const Kind KIND = fepor_icons::kind();
  if (KIND == Kind::GameCube || KIND == Kind::Keyboard || lbl_8033A708.OPT.F.CONTROL_INFO != 0) return 0;
  lay_out(OBJECT->W.IDS, STYLE);
  const f32 X = OBJECT->W.X, Y = OBJECT->W.Y;
  const std::vector<Spot> &SPOTS = CORNER.LAYOUT.SPOTS;
  std::string KEY = "panel";
  for (const Spot &S : SPOTS) KEY += "," + std::to_string(static_cast<int>(S.AT.X * 2)) + "/" + std::to_string(static_cast<int>(S.AT.Y * 2));
  constexpr int PANEL_SCALE = 4;
  Texture *PANEL = cached(KEY, [&] { return make_texture(fepor_corner::draw_panel(SPOTS, PANEL_SCALE), PANEL_SCALE, 3); });
  whole(PANEL, X, Y, PANEL->WIDTH, PANEL->HEIGHT, 300.0f, WHITE);
  // the round plate, whose picture is 72 wide, around the diamond
  piece(OBJECT, 1, X + CORNER.DIAMOND.X - 33.5f, Y + CORNER.DIAMOND.Y - 33.5f, 299.5f, 0.0f, 0.0f, 72.0f, 72.0f, 0x1A);
  for (int i = 0; i < 6; i++) {
    const Spot &S = SPOTS[i];
    if (fepor_icons::code_prompt(CODES[i]).ICONS.empty()) {
      // an action without a button keeps the original's
      const ResFixA *IMAGE = PORT_PTR(ResFixA, TexturesGet(OBJECT->W.RESOURCE, i + 2)->a);
      piece(OBJECT, i + 2, X + S.AT.X - IMAGE->width * 0.5f, Y + S.AT.Y - IMAGE->height * 0.5f, 298.0f, 0.0f, 0.0f, IMAGE->width, IMAGE->height, 0xFF);
    } else {
      icon_at(CODES[i], X + S.AT.X, Y + S.AT.Y, 298.0f, fepor_corner::SCALE, WHITE);
    }
    const int ID = CORNER.WORDS[i];
    const Word *FOUND = fepor_corner::word(CORNER.LANGUAGE, ID);
    if (!FOUND) continue;
    const Word &W = *FOUND;
    const f32 WX = X + S.WORD.X, WY = Y + S.WORD.Y;
    if (S.BROKEN) {
      piece(OBJECT, ID, WX, WY, 297.0f, W.X, W.Y, W.CUT, W.H, 0xFF);
      piece(OBJECT, ID, WX, WY + LINE, 297.0f, W.X + W.NEXT, W.Y, W.W - W.NEXT, W.H, 0xFF);
    } else {
      piece(OBJECT, ID, WX, WY, 297.0f, W.X, W.Y, W.W, W.H, 0xFF);
    }
  }
  return 1;
}

extern "C" int fepor_icon_corner_button(SidebarProc *OBJECT, int BUTTON, f32 X, f32 Y, f32 Z) {
  // the middle of the original's button in its picture, and how large the key is drawn against its cell
  static const struct {
    f32 X, Y, SIZE;
  } AT[6] = {{32.0f, 32.0f, 1.2f}, {10.5f, 10.5f, 0.95f}, {12.0f, 16.0f, 0.95f}, {16.0f, 12.0f, 0.95f}, {24.0f, 12.0f, 0.95f}, {7.0f, 7.0f, 0.95f}};
  int CELL, CELLS;
  if (fepor_icons::adapter_cell(CODES[BUTTON], &CELL, &CELLS)) {
    // the original's picture of that button. it has none of L, R and the d-pad
    const int OTHER = static_cast<int>(std::find(CODES, CODES + 6, CELL) - CODES);
    if (OTHER == 6) return 0;
    const ResFixA *IMAGE = PORT_PTR(ResFixA, TexturesGet(OBJECT->W.RESOURCE, OTHER + 2)->a);
    piece(OBJECT, OTHER + 2, X + AT[BUTTON].X - AT[OTHER].X, Y + AT[BUTTON].Y - AT[OTHER].Y, Z, 0.0f, 0.0f, IMAGE->width, IMAGE->height, 0xFF);
    return 1;
  }
  if (fepor_icons::kind() != Kind::Keyboard || fepor_icons::code_prompt(CODES[BUTTON]).ICONS.empty()) return 0;
  icon_at(CODES[BUTTON], X + AT[BUTTON].X, Y + AT[BUTTON].Y, Z, AT[BUTTON].SIZE, WHITE);
  return 1;
}

extern "C" int fepor_icon_title(TexObj *TEXTURE, u16 WIDTH, u16 HEIGHT, u8 LIGHT) {
  const Prompt &PROMPT = fepor_icons::code_prompt(0x32);
  if (PROMPT.ICONS.empty()) return 0;
  const int LANG = language();
  const fepor_art::TitleInk &INK = fepor_art::title_ink(LANG);
  Texture *T = cached("title" + std::to_string(LANG) + key_of(PROMPT),
                      [&] { return make_texture(fepor_art::draw_title(PROMPT.ICONS[0], fepor_art::TitleStyle::Pen, INK, SCALE), SCALE, 4); });
  const f32 BEFORE = static_cast<f32>(INK.START - fepor_art::TITLE_SIDE);
  const f32 X = std::floor((608.0f - (BEFORE + T->WIDTH)) * 0.5f), Y = 360.0f;
  const GXColor COLOUR = {LIGHT, LIGHT, LIGHT, 0xFF};
  const f32 CUT = std::min<f32>(static_cast<f32>(INK.WORDS), WIDTH);
  quad(TEXTURE, 0x11, X, Y, CUT, HEIGHT, 900.0f, 0.0f, 0.0f, CUT, HEIGHT, COLOUR);
  whole(T, X + BEFORE, Y, T->WIDTH, T->HEIGHT, 900.0f, COLOUR);
  return 1;
}

extern "C" void fepor_icon_screen_setting(void) {
  if (fepor_icons::kind() == Kind::GameCube) return;
  // the cells of the icons in window/monitor_*.cms, the same in the five languages
  static const struct {
    int CODE;
    f32 X, Y;
  } CELLS[] = {{0x35, 60.0f, 75.0f}, {0x36, 59.0f, 157.0f}, {0x29, 61.0f, 267.0f}, {0x27, 213.0f, 403.0f}, {0x28, 304.0f, 403.0f}};
  // a black round over the one in the picture, whose grid is black too
  Texture *COVER = cached("cover", [] {
    Picture P;
    P.WIDTH = P.HEIGHT = 27 * SCALE;
    P.PIXELS.resize(static_cast<size_t>(P.WIDTH) * P.HEIGHT);
    for (int y = 0; y < P.HEIGHT; y++) {
      for (int x = 0; x < P.WIDTH; x++) {
        const float R = std::hypot(x + 0.5f - P.WIDTH * 0.5f, y + 0.5f - P.HEIGHT * 0.5f) / SCALE;
        P.PIXELS[static_cast<size_t>(y) * P.WIDTH + x].A = static_cast<unsigned char>(std::clamp((13.0f - R) * 2.0f, 0.0f, 1.0f) * 255.0f);
      }
    }
    return make_texture(P, SCALE, 4);
  });
  const f32 DEPTH = Gfx2DGetDepth();
  for (const auto &C : CELLS) {
    if (fepor_icons::code_prompt(C.CODE).ICONS.empty()) continue;
    whole(COVER, C.X - 1.5f, C.Y - 1.5f, COVER->WIDTH, COVER->HEIGHT, DEPTH - 1.0f, WHITE);
    icon_at(C.CODE, C.X + 12.0f, C.Y + 12.0f, DEPTH - 2.0f, 1.0f, WHITE);
  }
  // the numbers that follow keep the picture's depth
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, DEPTH, 1.0f);
  Gfx2DStateEnd();
}

extern "C" int fepor_icon_start_word(const char *TEXT) {
  if (TEXT[0] != 'S' || std::strncmp(TEXT, "START", 5) != 0) return 0;
  if (fepor_icons::code_prompt(0x32).ICONS.empty()) return 0;
  // the german and french texts name both words on the button
  if (std::strncmp(TEXT, "START/PAUSE", 11) == 0) return 11;
  return TEXT[5] >= 'A' && TEXT[5] <= 'Z' ? 0 : 5;
}
