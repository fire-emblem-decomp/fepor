// the state rows of the menus: the generic menu, the File Menu, PC Settings, Options, the bases screens, the unit status and lists
#include "port_state.hpp"
#include "port_text_log.hpp"

#include "game/bases/forge_item_window.h"
#include "game/menu/menu_scripts.h"
#include "game/bases/bases_popup_help_work.h"
#include "game/map/mind_record.h"
#include "game/item/convoy_items.h"
#include "game/menu/help_window_record.h"
#include "game/sound/sound_entry.h"
#include "game/screen/title_debug_menu.h"
#include "game/bases/roster_window.h"
#include "game/bases/item_grid_classes.h"
#include "game/bases/skill_list_window.h"
#include "game/port_options.h"
#include "game/port_pc_settings.h"
#include "game/port_platform.h"
#include "game/proto/text_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/window_find.h"
#include "game/proto/proc.h"
#include "game/proto/unit_stats.h"
#include "game/proto/skill_text.h"
#include "game/proto/bonus_exp.h"
#include "game/bases/string_editor_windows.h"
#include "game/proto/item_accessors.h"
#include "game/system/database_tables.h"

#include <algorithm>
#include <cstring>
#include <iterator>
#include <map>

// the order menu kind and the sound room list state, typed as the files that own them have them
extern "C" u8 lbl_803764A0;
extern "C" s32 lbl_80375DB4;
extern "C" s8 lbl_80375DB8;
extern "C" s8 lbl_80375DBD;
extern "C" s8 lbl_80375DBE;
extern "C" s32 lbl_80375E28;
extern "C" s32 lbl_80375E2C;
extern "C" s32 lbl_80375E30;
extern "C" const f32 lbl_80377774;
extern "C" const f32 lbl_80377780;

namespace fepor_state {

std::string_view replay_kind(const std::type_info &TYPE) {
  std::string_view KIND = fepor_type_name(TYPE);
  if (KIND.substr(0, 6) == "class ") KIND.remove_prefix(6);
  return KIND;
}

void dump_replay_menu(const MenuWork &MENU, bool EDUCATION, bool MR1, bool NO_CARD) {
  if (!MENU.MODEL && !NO_CARD) return;
  std::string KEY;
  if (MENU.MODEL) {
    KEY = "menu." + std::string(replay_kind(typeid(*MENU.MODEL)));
    emit(KEY + ".cursor", MENU.CURSOR);
    emit(KEY + ".rows", MENU.ITEM_COUNT);
    if (EDUCATION) {
      for (s16 i = 0; i < MENU.ITEM_COUNT; ++i) {
        const auto *PROC = ProcByNumber(MENU.ITEM_INDICES[i]);
        if (PROC->START != lbl_8028E4A0) continue;
        const MenuItemWork &ITEM = view_of<MenuItemProc>(PROC)->W;
        if (ITEM.MODEL) {
          const std::string ROW = KEY + ".row." + std::string(replay_kind(typeid(*ITEM.MODEL)));
          emit(ROW, ITEM.STATE);
        }
      }
    }
  }
  if (MENU.CURSOR < 0 || MENU.CURSOR >= MENU.ITEM_COUNT) return;
  const auto *PROC = ProcByNumber(MENU.ITEM_INDICES[MENU.CURSOR]);
  if (PROC->START != lbl_8028E4A0) return;
  const MenuItemWork &ITEM = view_of<MenuItemProc>(PROC)->W;
  if (MENU.MODEL && ITEM.MODEL) {
    emit(KEY + ".selected", std::string(replay_kind(typeid(*ITEM.MODEL))));
    emit(KEY + ".selected_state", ITEM.STATE);
  }
  if (MR1 && ITEM.STATE == 2 && (ITEM.MODEL || NO_CARD)) {
    const s16 X = MENU.MODEL ? MENU.MODEL->v21() : MENU.X;
    const s16 Y = MENU.MODEL ? MENU.MODEL->v22() : MENU.Y;
    emit("mr1.help.row_state", ITEM.STATE);
    emit("mr1.help.row_x", X + ITEM.X);
    emit("mr1.help.row_y", Y + ITEM.Y);
  }
}

void dump_file_menu(const FileMenuState &MENU) {
  emit("ex1.fm.state", MENU.STATE);
  emit("ex1.fm.mode", MENU.MODE);
  emit("ex1.fm.cursor", MENU.LIST_CURSOR);
  emit("ex1.fm.extra_cursor", MENU.CURSOR);
  emit("ex1.fm.target", MENU.TARGET);
  emit("ex1.fm.rank_cursor", static_cast<u8>(MENU.ANSWER));
  emit("ex1.fm.rank", static_cast<u8>(MENU.DIFFICULTY_ANSWER));
  emit("ex1.fm.exp", static_cast<u8>(MENU.FIXED_GROWTH));
  emit("ex1.fm.rows", MENU.LIST_COUNT);
  for (int i = 0; i < MENU.LIST_COUNT && i < FILE_MENU_ITEMS; ++i) emit("ex1.fm.row." + std::to_string(i), MENU.ITEMS[i].TYPE);
  // the message box the card errors fill (MessageBoxOpen), one row per text line
  const s32 LINES = MENU.BOX.LINE_COUNT;
  if (LINES > 0 && LINES <= 7) {
    emit("cc4.fm.lines", LINES);
    for (s32 i = 0; i < LINES; ++i) emit("cc4.fm.line." + std::to_string(i), c_text(MENU.BOX.LINES[i].TEXT, sizeof(MENU.BOX.LINES[i].TEXT)));
  }
}

// the PC Settings page, and the options' values whether it is open or not
void dump_pc_settings() {
  FeporPcStats PAGE;
  const bool OPEN = fepor_pc_stats(&PAGE) != 0;
  emit("ps1.open", OPEN ? 1 : 0);
  if (OPEN) {
    emit("ps1.row", PAGE.ROW);
    emit("ps1.top", PAGE.TOP);
    emit("ps1.name", text_field(PAGE.NAME));
    emit("ps1.enabled", PAGE.ENABLED);
    emit("ps1.row_right", PAGE.ROW_RIGHT);
    emit("ps1.help_right", PAGE.HELP_RIGHT);
    emit("ps1.opener", text_field(PAGE.OPENER));
  }
  char TEXT[64];
  for (int i = 0; i < fepor_option_count(); ++i) {
    emit(std::string("ps1.opt.") + fepor_option_name(i), fepor_option_text(i, TEXT, sizeof(TEXT)));
  }
}

void dump_replay_options(const ConfigModeWork &OPTIONS) {
  emit("config.row", OPTIONS.SELECTION);
  emit("config.rows", OPTIONS.ITEM_COUNT);
  emit("config.flags", OPTIONS.FLAGS);
  const u8 VALUES[] = {OPTIONS.ANIMATION, OPTIONS.GAME_SPEED, OPTIONS.TEXT_SPEED, OPTIONS.GRID, OPTIONS.COMBAT_WINDOW,
                       OPTIONS.CONTROL_INFO, OPTIONS.SOUND_OUTPUT, OPTIONS.MUSIC_VOLUME, OPTIONS.EFFECT_VOLUME};
  for (unsigned int i = 0; i < std::size(VALUES); ++i) {
    emit("config.value." + std::to_string(i), VALUES[i]);
  }
}

void dump_replay_sale(const BasesSecondhandWork &SHOP) {
  auto *GRID = static_cast<SecondhandItemGridWindow *>(SHOP.WINDOW);
  if (!GRID) return;
  emit("sell.tab", GRID->selected_tab());
  const s32 TAB = GRID->selected_tab();
  const s32 ROWS = GRID->LISTS[TAB].COUNT;
  emit("cl41.sell.rows", ROWS);
  emit("cl41.sell.index", GRID->SELECTIONS[TAB]);
  emit("cl41.sell.last", GRID->SELECTIONS[TAB] == ROWS - 1);
  // rows the list leaves empty below its last entry once it is longer than the window
  emit("cl41.sell.blank_rows", ROWS > GRID->VISIBLE_ROWS ? std::max(0, GRID->SCROLL_ROWS[TAB] + GRID->VISIBLE_ROWS - ROWS) : 0);
  const ItemGridEntry *ROW = GRID->selection();
  if (!ROW || !ROW->ITEM->ITEM) return;
  emit("sell.item.id", ROW->ITEM->ITEM->uidx);
  emit("sell.item.uses", ROW->ITEM->USES);
  emit("sell.item.price", ItemGetWorth(ROW->ITEM) >> 1);
}

// the scroll bar of the sell list. an arrow runs three times as fast while it flashes, so after a scroll down the lower
// one is ahead of the other by two frames for each frame it flashed
void dump_bd1(const BasesSecondhandWork &SHOP) {
  auto *GRID = static_cast<SecondhandItemGridWindow *>(SHOP.WINDOW);
  if (!GRID || !GRID->SCROLLBAR) return;
  emit("bd1.bar.scroll", GRID->SCROLLBAR->SCROLL);
  emit("bd1.bar.down.flash", GRID->SCROLLBAR->LAST.JUMP_TICK);
  emit("bd1.bar.down.ahead", (GRID->SCROLLBAR->LAST.TICK - GRID->SCROLLBAR->FIRST.TICK + 48) % 48);
}

// the rows the skill list of Education shows and where it is scrolled to
void dump_hc1_education(const BasesEducateWork &WORK) {
  if (!WORK.WINDOWS[8]) return;
  const auto *LIST = static_cast<const EducationItemList *>(WORK.WINDOWS[8]);
  emit("hc1.skills.count", LIST->ENTRIES.COUNT);
  emit("hc1.skills.rows", LIST->visible_rows());
  emit("hc1.skills.cursor", LIST->SELECTED);
  emit("hc1.skills.top", LIST->TOP_ROW);
}

// the trade list's row, and the most dashes in a row among the texts of the 2d queue (the owner's name is dashes while
// the tab holds no item). the texts of the last frame are still in the queue's block
void dump_hc1_trade(const BasesOutfitWork &WORK) {
  if (!WORK.WINDOWS[5] || !WORK.WINDOWS[6] || !Gfx2DQueue) return;
  auto *GRID = static_cast<ItemGridTabWindow *>(WORK.WINDOWS[5]);
  emit("hc1.trade.tab", GRID->selected_tab());
  emit("hc1.trade.item", GRID->selection() != nullptr);
  const std::string_view TEXTS(reinterpret_cast<const char *>(Gfx2DQueue->base), Gfx2DQueue->size);
  const std::string_view DASH = "\201|";
  s32 LONGEST = 0;
  for (size_t i = TEXTS.find(DASH); i != std::string_view::npos; i = TEXTS.find(DASH, i)) {
    s32 RUN = 0;
    for (; TEXTS.substr(i, DASH.size()) == DASH; i += DASH.size()) ++RUN;
    LONGEST = std::max(LONGEST, RUN);
  }
  emit("hc1.trade.dashes", LONGEST);
}

// how clear and how bright the Battle report window of the Bases is, in thousandths
void dump_hc2_report(const BasesListProc *PROC) {
  const V8029C298 *WINDOW = WindowFind(const_cast<BasesListProc *>(PROC), 0x10, 0);
  emit("hc2.report.window", WINDOW != nullptr);
  if (!WINDOW) return;
  emit_float("hc2.report.alpha", WINDOW->OPACITY);
  emit_float("hc2.report.bright", WINDOW->BRIGHTNESS);
}

// the windows a screen of the bases has on the screen, from the lowest to the top one, and where each stands
void dump_wn1(const BasesListProc *PROC, const std::string &KIND) {
  s32 COUNT = 0;
  const Link *END = &PROC->W.LIST.END;
  for (const Link *LINK = END->NEXT; LINK != END; LINK = LINK->NEXT, ++COUNT) {
    const auto *WINDOW = static_cast<const V8029C298 *>(reinterpret_cast<const LinkPtr *>(LINK)->VAL);
    emit("wn1." + KIND + "." + std::to_string(WINDOW->ID) + ".left", WINDOW->LEFT);
  }
  emit("wn1." + KIND + ".count", COUNT);
}

void dump_education(const BasesEducateWork &WORK) {
  if (WORK.WINDOWS[0]) {
    const auto *ROSTER = static_cast<const Ctor8017B9D0 *>(WORK.WINDOWS[0]);
    Unit802BB9C4 *UNIT = ROSTER->selected_unit();
    if (UNIT) {
      emit("education.roster.unit", UNIT - lbl_802BB9C4 + 1);
      if (ROSTER->ALLOWS) {
        emit("education.roster.enabled", ROSTER->ALLOWS(UNIT, ROSTER->ALLOWS_ARGUMENT));
      }
    }
  }
  if (WORK.WINDOWS[5]) {
    const auto *WINDOW = static_cast<const Ctor801C1AC4 *>(WORK.WINDOWS[5]);
    Unit802BB9C4 *UNIT = WINDOW->UNIT;
    const s16 AWARD = WINDOW->EXP;
    const int RAW = AWARD ? static_cast<s16>(0.5f + UnitGetBonusExpCost(UNIT, AWARD)) : 0;
    emit("education.bexp.award", AWARD);
    emit("education.bexp.remaining", WINDOW->EXP_LEFT);
    emit("education.bexp.cost", BonusExpGetCost(WINDOW, AWARD));
    emit("education.bexp.base_cost", RAW);
    emit("education.bexp.skill_discount", UnitTstSkill(UNIT->SKILLS, 0xB));
    emit("education.bexp.skill_surcharge", UnitTstSkill(UNIT->SKILLS, 0x4B));
    const u8 EXPERIENCE = UnitGetExp(UNIT);
    const bool LEVEL_UP = EXPERIENCE != 0xFF && EXPERIENCE + AWARD >= 100;
    emit("education.bexp.preview_level", LEVEL_UP ? (UNIT->LEVEL < 20 ? UNIT->LEVEL + 1 : 1) : UNIT->LEVEL);
  }
  if (WORK.WINDOWS[8]) {
    const auto *WINDOW = static_cast<const EducationItemList *>(WORK.WINDOWS[8]);
    const Link *END = &WINDOW->ENTRIES.END;
    for (const Link *LINK = END->NEXT; LINK != END; LINK = LINK->NEXT) {
      const auto *SKILL = static_cast<const Tbl80375488 *>(reinterpret_cast<const LinkPtr *>(LINK)->VAL);
      const bool AVAILABLE = WINDOW->ALLOWS
        ? WINDOW->ALLOWS(const_cast<Tbl80375488 *>(SKILL), WINDOW->ALLOWS_ARGUMENT) != 0
        : !UnitTstSkill(WINDOW->UNIT->SKILLS, SKILL->ID);
      emit("education.skill_row." + std::to_string(SKILL->ID), AVAILABLE);
    }
  }
}

// the slide record UnitStatusUnitIn and UnitStatusUnitOut keep in the display object, at the offsets they read
struct StatusSlide {
  u8 PAD0[6];
  s16 T;
  s8 B8;
  u8 PAD9;
  s8 BA;
  u8 PADB;
  f32 FC;
  f32 F10;
  f32 F14;
  f32 F18;
  u8 PAD1C[4];
  s32 MODE;
};

void dump_mr1_status(const UnitStatusWork &STATUS) {
  const Disp8008A00C &DISPLAY = *STATUS.DISPLAY;
  emit("mr1.status.person", STATUS.UNIT->PERSON->INDEX);
  emit("mr1.status.display.person", DISPLAY.UNIT->PERSON->INDEX);
  emit("mr1.status.page", DISPLAY.PAGE);
  const auto &SLIDE = reinterpret_cast<const StatusSlide &>(DISPLAY);
  emit("mr1.status.slide.t", SLIDE.T);
  emit("mr1.status.slide.mode", SLIDE.MODE);
  emit("mr1.status.slide.alpha", static_cast<u8>(SLIDE.B8));
  emit_float("mr1.status.slide.f10", SLIDE.F10);
  emit_float("mr1.status.slide.f18", SLIDE.F18);
  emit_float("mr1.status.slide.rest.f10", lbl_80377774);
  emit_float("mr1.status.slide.rest.f18", lbl_80377780);
  if (DISPLAY.PAGE == 0) {
    for (unsigned int i = 0; i < std::size(DISPLAY.UNIT->ITEMS); ++i) {
      const ItemSlot &ITEM = DISPLAY.UNIT->ITEMS[i];
      const std::string KEY = "mr1.status.item." + std::to_string(i) + ".";
      emit(KEY + "id", ITEM.ITEM ? static_cast<int>(ITEM.ITEM->uidx) : -1);
      emit(KEY + "uses", ITEM.USES);
    }
  } else if (DISPLAY.PAGE == 1) {
    for (unsigned int i = 0; i < 7; ++i) {
      Tbl80375488 *SKILL = DISPLAY.SKILLS[i];
      if (!SKILL) continue;
      const std::string KEY = "mr1.status.skill." + std::to_string(i) + ".";
      const char *MESSAGE_KEY = PORT_BPTR(char, SKILL->NAME_KEY);
      const char *LABEL = SkillGetName(SKILL);
      emit(KEY + "id", SKILL->ID);
      emit(KEY + "owned", UnitTstSkill(DISPLAY.UNIT->SKILLS, SKILL->ID) != 0);
      emit(KEY + "label", text_field(LABEL));
      emit(KEY + "localized", MESSAGE_KEY && *LABEL && LABEL != MESSAGE_KEY && LABEL == MessageGet(MESSAGE_KEY));
    }
  }
}

void dump_forged_item(const std::string &KEY, const ItemSlot &ITEM) {
  if (!ITEM.ITEM || !ITEM.FORGED) return;
  ItemSlot SLOT = ITEM;
  emit(KEY + ".id", SLOT.ITEM->uidx);
  const char *NAME = ItemSlotGetName(&SLOT);
  if (NAME) emit(KEY + ".name", text_field(NAME));
}

void dump_forge() {
  for (unsigned int i = 0; i < std::size(lbl_802BB9C4); ++i) {
    const Unit802BB9C4 &UNIT = lbl_802BB9C4[i];
    if (!UNIT.PERSON) continue;
    for (unsigned int j = 0; j < std::size(UNIT.ITEMS); ++j) {
      dump_forged_item("forge." + unit_key(i) + std::to_string(j), UNIT.ITEMS[j]);
    }
  }
  for (unsigned int i = 0; i < std::size(CONVOY_ITEMS); ++i) {
    dump_forged_item("forge.convoy." + std::to_string(i), CONVOY_ITEMS[i]);
  }
  for (unsigned int i = 0; i < 256; ++i) {
    const Proc802B0BB8 *PROC = ProcByNumber(static_cast<u8>(i));
    if (PROC->START && PROC->NAME && std::strcmp(PROC->NAME, "BasesForgeShopProc") == 0) {
      const auto *FORGE = view_of<BasesForgeProc>(PROC);
      const auto *PREVIEW = static_cast<const ForgeItemWindow *>(FORGE->W.WINDOWS[2]);
      if (PREVIEW && PREVIEW->ITEM.ITEM) emit("forge.preview.id", PREVIEW->ITEM.ITEM->uidx);
    }
  }
}

void dump_mr1_unit_list(const UnitListWork &LIST) {
  unsigned int MORPHS = 0;
  for (unsigned int i = 0; i < LIST.COUNT; ++i) {
    for (const GNode *NODE = LIST.ROWS[i].MODEL; NODE; NODE = NODE->parent) {
      if (NODE->SHAPE) {
        ++MORPHS;
        break;
      }
    }
  }
  emit("mr1.unit_list.rows", LIST.COUNT);
  emit("mr1.unit_list.morph_rows", MORPHS);
  // the highlighted row and the person it holds
  emit("mr1.unit_list.cursor", LIST.CURSOR);
  if (LIST.CURSOR < LIST.COUNT && LIST.ROWS[LIST.CURSOR].UNIT) {
    emit("mr1.unit_list.cursor_person", static_cast<const Unit802BB9C4 *>(LIST.ROWS[LIST.CURSOR].UNIT)->PERSON->INDEX);
  }
}

void dump_forge_editor(bool ROW_TEST) {
  for (unsigned int i = 0; i < 256; ++i) {
    const Proc802B0BB8 *PROC = ProcByNumber(static_cast<u8>(i));
    if (!PROC->START || !PROC->NAME || std::strcmp(PROC->NAME, "BasesStringEditorProc") != 0) continue;
    const auto *EDITOR = view_of<BasesStringEditorProc>(PROC);
    const auto *TEXT = static_cast<const Menu801D05F0 *>(EDITOR->W.WINDOWS[1]);
    if (!TEXT) return;
    if (ROW_TEST) {
      const auto *ROW = static_cast<const Win801D2650 *>(EDITOR->W.WINDOWS[0]);
      if (ROW) emit("wh1.forge_editor.row", ROW->BUTTON);
    }
    std::string NAME;
    for (const auto &CELL : TEXT->CHARS) {
      if (CELL.C[0] == 0) break;
      for (u8 BYTE : CELL.C) {
        if (BYTE == 0) break;
        NAME += static_cast<char>(BYTE);
      }
    }
    emit("forge.editor.name", text_field(NAME));
    return;
  }
}

// the order and demand menu choice and the sound room list, page and detail record the menus change
void dump_mn2() {
  emit("mn2.order.kind", static_cast<s32>(lbl_803764A0));
  emit("mn2.order.command", static_cast<s32>(lbl_802F99A8.VALUE));
  emit("mn2.sound.list", static_cast<s32>(lbl_80375DB8));
  emit("mn2.sound.count", lbl_80375DB4);
  emit("mn2.sound.page", static_cast<s32>(lbl_80375DBD));
  emit("mn2.sound.pages", static_cast<s32>(lbl_80375DBE));
  emit("mn2.message.count", lbl_80375E28);
  emit("mn2.message.page", lbl_80375E2C);
  emit("mn2.message.pages", lbl_80375E30);
  // a stream record is 12 bytes and has the volume and the pan, an effect record is 0x14 bytes and has the rest
  if (lbl_80375DC4 && lbl_80375DC4->f4 >= 8) {
    emit("mn2.sound.volume", static_cast<s32>(lbl_80375DC4->VOLUME));
    emit("mn2.sound.pan", static_cast<s32>(lbl_80375DC4->PAN));
  }
  if (lbl_80375DC4 && lbl_80375DC4->f4 >= sizeof(SndOpt80375DC4)) {
    emit("mn2.sound.reverb", static_cast<s32>(lbl_80375DC4->REVERB));
    emit("mn2.sound.delay", static_cast<s32>(lbl_80375DC4->DELAY));
    emit("mn2.sound.pitch", static_cast<s32>(PORT_RD16(s16, lbl_80375DC4->PITCH)));
    emit("mn2.sound.distance", static_cast<s32>(PORT_RD16(u16, lbl_80375DC4->DISTANCE)));
  }
}

// the help popups the Base item lists open, placed at the cursor position of the panel's native slot
void dump_vp1() {
  unsigned int POPUPS = 0;
  for (unsigned int i = 0; i < 256; ++i) {
    const auto *PROC = ProcByNumber(static_cast<u8>(i));
    if (!PROC->START || !PROC->NAME || std::strcmp(PROC->NAME, "E_BasesPopupHelp") != 0) continue;
    const BasesPopupHelpWork &POPUP = view_of<BasesPopupHelpProc>(PROC)->W;
    const std::string KEY = "vp1.popup." + std::to_string(POPUPS++) + ".";
    emit(KEY + "x", static_cast<s32>(POPUP.X));
    emit(KEY + "y", static_cast<s32>(POPUP.Y));
    if (POPUP.MESSAGE) emit(KEY + "message", text_field(POPUP.MESSAGE));
  }
  emit("vp1.popup.count", POPUPS);
  emit("vp1.help.active", (lbl_8033AD68.FLAGS & lbl_803770D4) != 0);
  emit("vp1.help.x", static_cast<s32>(lbl_8033AD68.FRAME_X));
  emit("vp1.help.y", static_cast<s32>(lbl_8033AD68.FRAME_Y));
  // where the Outfit panels put the cursor: the item panel (WINDOWS[3]) and the unit window (WINDOWS[0])
  for (unsigned int i = 0; i < 256; ++i) {
    const auto *PROC = ProcByNumber(static_cast<u8>(i));
    if (!PROC->START || !PROC->NAME || std::strcmp(PROC->NAME, "BasesOutfitProc") != 0) continue;
    const BasesOutfitWork &OUTFIT = view_of<BasesOutfitProc>(PROC)->W;
    if (const auto *ITEMS = static_cast<const Ctor8017B830 *>(OUTFIT.WINDOWS[3])) {
      if (ITEMS->SELECTED >= 0) {
        const CtorSize AT = ITEMS->client_position(CtorSize{ITEMS->MARGIN_X,
          static_cast<s16>(ITEMS->MARGIN_Y + ITEMS->SELECTED * ITEMS->ROW_HEIGHT + (ITEMS->SELECTED >= 4 && ITEMS->SELECTED <= 7 ? 0x18 : 0))});
        const s32 X = AT.x, Y = AT.y;
        emit("vp1.items.x", X);
        emit("vp1.items.y", Y);
        emit("vp1.help.at_items", static_cast<s32>(lbl_8033AD68.FRAME_X) == X && static_cast<s32>(lbl_8033AD68.FRAME_Y) == Y);
      }
    }
    if (const auto *UNITS = static_cast<const Ctor8016A5D8 *>(OUTFIT.WINDOWS[0])) {
      const CtorSize AT = UNITS->selection_position();
      emit("vp1.units.x", AT.x);
      emit("vp1.units.y", AT.y);
      bool MATCH = false;
      for (unsigned int k = 0; k < 256; ++k) {
        const auto *Q = ProcByNumber(static_cast<u8>(k));
        if (!Q->START || !Q->NAME || std::strcmp(Q->NAME, "E_BasesPopupHelp") != 0) continue;
        const BasesPopupHelpWork &POPUP = view_of<BasesPopupHelpProc>(Q)->W;
        MATCH = MATCH || (static_cast<s32>(POPUP.X) == AT.x && static_cast<s32>(POPUP.Y) == AT.y);
      }
      emit("vp1.popup.at_units", MATCH);
    }
  }
}

// the text the last frame drew, the unit list screen and the unit under the map cursor
void dump_uc1() {
  std::map<std::string, int> TEXT;
  for (const std::string &LINE : port_text_last()) {
    std::string KEY = text_field(LINE);
    // check.py splits its lines at blanks, reads # as a comment and $ as a template name
    for (const auto &[FROM, TO] : {std::pair{' ', "%20"}, std::pair{'#', "%23"}, std::pair{'$', "%24"}}) {
      for (size_t AT = 0; (AT = KEY.find(FROM, AT)) != std::string::npos;) KEY.replace(AT, 1, TO);
    }
    ++TEXT[KEY];
  }
  emit("uc1.text.count", static_cast<s64>(TEXT.size()));
  for (const auto &ENTRY : TEXT) emit("uc1.text." + ENTRY.first, ENTRY.second);
  const s32 CURSOR_X = static_cast<s32>(lbl_8033A708.GRID_X);
  const s32 CURSOR_Y = static_cast<s32>(lbl_8033A708.GRID_Y);
  // the order the lord's menu gave last and the command it opened
  emit("uc1.order.kind", static_cast<s32>(lbl_803764A0));
  emit("uc1.order.command", static_cast<s32>(lbl_802F99A8.VALUE));
  // the cursor row of each open menu, under one name whatever the menu's class is
  for (unsigned int i = 0, K = 0; i < 256; ++i) {
    const Proc802B0BB8 *PROC = ProcByNumber(static_cast<u8>(i));
    if (PROC->START != lbl_8028E460) continue;
    const MenuWork &MENU = view_of<MenuProc>(PROC)->W;
    const std::string KEY = "uc1.menu." + std::to_string(K++);
    emit(KEY + ".cursor", MENU.CURSOR);
    emit(KEY + ".rows", MENU.ITEM_COUNT);
  }
  emit("uc1.cursor.x", CURSOR_X);
  emit("uc1.cursor.y", CURSOR_Y);
  for (unsigned int i = 0; i < std::size(lbl_802BB9C4); ++i) {
    const Unit802BB9C4 &UNIT = lbl_802BB9C4[i];
    if (UNIT.PERSON && !(UNIT.FLAGS & 0x18) && UNIT.X == CURSOR_X && UNIT.Y == CURSOR_Y) emit("uc1.cursor.unit", UNIT.PERSON->INDEX);
    // what a stat booster changes
    if (UNIT.PERSON) dump_unit_stats(UNIT, unit_key(i));
  }
  for (unsigned int i = 0; i < 256; ++i) {
    const Proc802B0BB8 *PROC = ProcByNumber(static_cast<u8>(i));
    if (!PROC->START || !PROC->NAME) continue;
    const std::string_view KIND = PROC->NAME;
    if (KIND == "E_UnitList" || KIND == "E_SallyList" || KIND == "E_UnitListWithoutFade") {
      const UnitListWork &LIST = view_of<UnitListProc>(PROC)->W;
      emit("uc1.list.kind", LIST.KIND);
      emit("uc1.list.page", LIST.PAGE);
      emit("uc1.list.column", LIST.COLUMN);
      emit("uc1.list.cursor", LIST.CURSOR);
      emit("uc1.list.scroll", LIST.SCROLL);
      emit("uc1.list.sort", LIST.SORT);
      emit("uc1.list.direction", LIST.SORT_ORDER);
      emit("uc1.list.count", LIST.COUNT);
      std::string ORDER;
      for (s32 K = 0; K < LIST.COUNT && LIST.ROWS; ++K) {
        const auto *UNIT = static_cast<const Unit802BB9C4 *>(LIST.ROWS[K].UNIT);
        if (!ORDER.empty()) ORDER += ',';
        ORDER += UNIT && UNIT->PERSON ? std::to_string(UNIT->PERSON->INDEX) : "-1";
      }
      emit("uc1.list.order", ORDER);
    }
    if (KIND == "BasesOutfitProc") {
      const BasesOutfitWork &OUTFIT = view_of<BasesOutfitProc>(PROC)->W;
      if (const auto *ITEMS = static_cast<const Ctor8017B830 *>(OUTFIT.WINDOWS[3])) emit("uc1.outfit.item", ITEMS->SELECTED);
    }
  }
}

}  // namespace fepor_state
