#include "port_pc_text.hpp"

#include <algorithm>
#include <cstring>

namespace fepor_pc {
namespace {

// the choice labels of the option registry that are words. anything else (4x, 100 Hz, 1280x720) reads the same in
// every language
const Words CHOICE_WORDS[] = {
  {{"Sharp", "Scharf", "Net", "Nítido", "Nitido"}},
  {{"Smooth", "Weich", "Lisse", "Suave", "Morbido"}},
  {{"Edges", "Rand", "Bords", "Bordes", "Bordi"}},
  {{"Centred", "Mitte", "Centre", "Centro", "Centro"}},
  {{"Fast", "Schnell", "Rapide", "Rápido", "Rapido"}},
  {{"Instant", "Sofort", "Immédiat", "Inmediato", "Subito"}},
  {{"English", "Englisch", "Anglais", "Inglés", "Inglese"}},
  {{"German", "Deutsch", "Allemand", "Alemán", "Tedesco"}},
  {{"French", "Französisch", "Français", "Francés", "Francese"}},
  {{"Spanish", "Spanisch", "Espagnol", "Español", "Spagnolo"}},
  {{"Italian", "Italienisch", "Italien", "Italiano", "Italiano"}},
  {{"Keyboard", "Tastatur", "Clavier", "Teclado", "Tastiera"}},
};

// the game's own words for some choices
struct Named {
  const char *LABEL;
  const char *KEY;
};
const Named CHOICE_KEYS[] = {{"On", "MCFG_ON"}, {"Off", "MCFG_OFF"}, {"Default", "MMM_BACK"}};

const Words TITLE = {{"PC Settings", "PC-Optionen", "Options PC", "Opciones PC", "Opzioni PC"}};
// the map menu is narrower, two of the names have to be shorter there
const Words MAP_MENU = {{"PC Settings", "PC-Option", "Options PC", "Ajustes PC", "Opzioni PC"}};
const Words TITLE_HELP = {{"Change settings for this PC.", "Die Einstellungen für diesen PC ändern.",
  "Modifier les réglages de ce PC.", "Cambiar los ajustes de este PC.", "Cambiare le impostazioni di questo PC."}};
const Words RESTART = {{"(after restart)", "(Neustart)", "(à relancer)", "(al reiniciar)", "(al riavvio)"}};

constexpr int GAP = 24;
// a cycle row's choice starts past its left arrow, its right arrow follows the widest choice
constexpr int CYCLE_TEXT = 12;
constexpr int ARROW_LEFT = 2;
constexpr int ARROW_RIGHT = 10;
// how far an arrow reaches past its x
constexpr int ARROW_REACH = 8;

const char *in(const Words &WORDS, Lang LANG) { return WORDS.IN[static_cast<int>(LANG)]; }

} // namespace

Lang language(int GAME_LANGUAGE) {
  return GAME_LANGUAGE >= 2 && GAME_LANGUAGE <= 5 ? static_cast<Lang>(GAME_LANGUAGE - 1) : Lang::English;
}

std::string encode(std::string_view UTF8) {
  std::string OUT;
  for (size_t i = 0; i < UTF8.size(); i++) {
    const unsigned char LEAD = UTF8[i];
    if (LEAD < 0x80) {
      OUT += static_cast<char>(LEAD);
      continue;
    }
    // the fonts keep latin-1's letters 0x20 lower, so none of them is a shift-jis lead byte
    if ((LEAD == 0xC2 || LEAD == 0xC3) && i + 1 < UTF8.size()) {
      const int CODE = ((LEAD & 0x1F) << 6) | (UTF8[++i] & 0x3F);
      if (CODE >= 0xC0) {
        OUT += static_cast<char>(CODE - 0x20);
        continue;
      }
    }
    OUT += '?';
    while (i + 1 < UTF8.size() && (UTF8[i + 1] & 0xC0) == 0x80) i++;
  }
  return OUT;
}

std::string title(Lang LANG) { return encode(in(TITLE, LANG)); }
std::string map_menu_name(Lang LANG) { return encode(in(MAP_MENU, LANG)); }
std::string title_help(Lang LANG) { return encode(in(TITLE_HELP, LANG)); }
std::string restart_note(Lang LANG) { return encode(in(RESTART, LANG)); }

std::string name(int ROW, Lang LANG, const Lookup &LOOKUP) {
  const Row &OF = row(ROW);
  if (LANG != Lang::English && OF.KEY) return LOOKUP(OF.KEY) + " (PC)";
  return encode(in(OF.NAME, LANG));
}

std::string help(int ROW, Lang LANG) { return encode(in(row(ROW).HELP, LANG)); }

std::string label(int ROW, int CHOICE, Lang LANG, const Lookup &LOOKUP) {
  const std::string ENGLISH = choice(ROW, CHOICE);
  for (const Named &NAMED : CHOICE_KEYS) {
    if (ENGLISH == NAMED.LABEL) return LOOKUP(NAMED.KEY);
  }
  for (const Words &WORD : CHOICE_WORDS) {
    if (ENGLISH == WORD.IN[0]) return encode(in(WORD, LANG));
  }
  return ENGLISH;
}

RowLayout layout(int ROW, int X, Lang LANG, const Lookup &LOOKUP, const Measure &MEASURE) {
  RowLayout OUT;
  const auto put = [&](int AT, Tone TONE, const std::string &TEXT) {
    OUT.PIECES.push_back({AT, TONE, TEXT});
    OUT.RIGHT = std::max(OUT.RIGHT, AT + MEASURE(TEXT));
    return AT + MEASURE(TEXT);
  };
  put(X + NAME_X, Tone::Plain, name(ROW, LANG, LOOKUP));
  const int VALUE = X + VALUE_X;
  int END = VALUE;
  if (row(ROW).SHOW == Show::Cycle) {
    int WIDEST = 0;
    for (int i = 0; i < count(ROW); i++) WIDEST = std::max(WIDEST, MEASURE(label(ROW, i, LANG, LOOKUP)));
    const std::string NOW = label(ROW, active(ROW), LANG, LOOKUP);
    put(VALUE + CYCLE_TEXT + (WIDEST - MEASURE(NOW)) / 2, Tone::Chosen, NOW);
    OUT.ARROW_LEFT = VALUE + ARROW_LEFT;
    OUT.ARROW_RIGHT = VALUE + CYCLE_TEXT + WIDEST + ARROW_RIGHT;
    END = VALUE + CYCLE_TEXT + WIDEST + ARROW_RIGHT;
    OUT.RIGHT = std::max(OUT.RIGHT, END + ARROW_REACH);
  } else if (row(ROW).SHOW == Show::Inline) {
    for (int i = 0; i < count(ROW); i++) {
      if (i) END += GAP;
      END = put(END, i == active(ROW) ? Tone::Chosen : Tone::Plain, label(ROW, i, LANG, LOOKUP));
    }
  } else {
    return OUT;
  }
  if (restart(ROW)) put(END + GAP, Tone::Note, restart_note(LANG));
  return OUT;
}

float title_scale(int WIDTH) { return WIDTH * TITLE_SCALE <= TITLE_ROOM ? TITLE_SCALE : static_cast<float>(TITLE_ROOM) / WIDTH; }

} // namespace fepor_pc
