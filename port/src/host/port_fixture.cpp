// screens and situations a replay asks for by name (the FIXTURE command of an input script) because no player gets there, or
// only after hours
#include "port_state.hpp"

#include "game/debug/battle_preview_script.h"
#include "game/system/game_controller_script.h"
#include "game/save/file_menu_script.h"
#include "game/map/mind_record.h"
#include "game/debug/battle_preview_pointer.h"
#include "game/debug/battle_window.h"
#include "game/debug/anime_control_window.h"
#include "game/debug/tag_window.h"
#include "game/debug/weapon_window.h"
#include "game/debug/texture_window.h"
#include "game/debug/scenery_window.h"
#include "game/debug/effect_window.h"
#include "game/map/map_literals.h"
#include "game/proto/system_functions.h"
#include "game/proto/item_functions_apart.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/debug_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/menu_and_prompt_slots.h"
#include "game/proto/proc.h"
#include "game/proto/map_buildings.h"
#include "game/proto/GCamera.h"
#include "game/proto/face.h"
#include "game/proto/debug_menu.h"
#include "game/proto/sce_viewer.h"
#include "game/proto/sound_test.h"
#include "game/proto/message_test.h"
#include "game/proto/memory_card.h"
#include "game/debug/battle_preview_record.h"
#include "game/widget/layout_items.h"

#include <charconv>
#include <cstdlib>
#include <cstring>

PORT_C_BEGIN
extern u8 PREVIEW_IS_OPEN;
PORT_C_END

#ifdef FEPOR_RUNTIME
extern "C" void ChildWindowEndPress(Win800E4ED4 *WINDOW, s32 X, s32 Y);

namespace {
// preview screen buttons by name, null while the previewer is closed
Win800E4ED4 *hn1_window(std::string_view NAME) {
  if (!PREVIEW_IS_OPEN) return nullptr;
  if (BATTLE_PREVIEW && BATTLE_PREVIEW->PANES[0]) {
    const auto *TABS = static_cast<MenuObj800D7E98 *>(BATTLE_PREVIEW->PANES[0]);
    if (NAME == "tab_x424") return TABS->START;
    if (NAME == "tab_x428") return TABS->WEAPON;
    if (NAME == "tab_x42c") return TABS->TEXTURE;
    if (NAME == "tab_x430") return TABS->EFFECT;
    if (NAME == "tab_x434") return TABS->BG;
    if (NAME == "tab_x438") return TABS->BATTLE;
    if (NAME == "tab_x43c") return TABS->EXIT;
  }
  if (ANIME_CONTROL) {
    if (NAME == "b70_gauge") return ANIME_CONTROL->SLIDER;
    if (NAME == "b70_play") return ANIME_CONTROL->PLAY;
    if (NAME == "b70_stop") return ANIME_CONTROL->STOP;
    if (NAME == "b70_next") return ANIME_CONTROL->NEXT;
    if (NAME == "b70_previous") return ANIME_CONTROL->PREVIOUS;
    if (NAME == "b70_tag") return ANIME_CONTROL->TAG;
    if (NAME == "b70_cancel") return ANIME_CONTROL->CANCEL;
  }
  if (lbl_80375BC0) {
    if (NAME == "bc0_ok") return lbl_80375BC0->OK;
    if (NAME == "bc0_cancel") return lbl_80375BC0->CANCEL;
  }
  if (BATTLE_WIN) {
    if (NAME == "b68_add") return BATTLE_WIN->ADD;
    if (NAME == "b68_remove") return BATTLE_WIN->REMOVE;
    if (NAME == "b68_clear") return BATTLE_WIN->CLEAR;
    if (NAME == "b68_ok") return BATTLE_WIN->OK;
    if (NAME == "b68_cancel") return BATTLE_WIN->CANCEL;
  }
  if (ANIME_WIN) {
    if (NAME == "b50_x428") return ANIME_WIN->OK;
    if (NAME == "b50_x42c") return ANIME_WIN->LOOP;
    if (NAME == "b50_x430") return ANIME_WIN->CANCEL;
  }
  if (CLASS_WIN) {
    if (NAME == "b40_cancel") return CLASS_WIN->CANCEL;
  }
  if (WEAPON_WIN) {
    if (NAME == "c70_x428") return WEAPON_WIN->OK;
    if (NAME == "c70_x42c") return WEAPON_WIN->CANCEL;
  }
  if (TEXTURE_WIN) {
    if (NAME == "c78_x428") return TEXTURE_WIN->OK;
    if (NAME == "c78_x42c") return TEXTURE_WIN->CANCEL;
  }
  if (SCENERY_WIN) {
    if (NAME == "cf8_f430") return SCENERY_WIN->OK;
    if (NAME == "cf8_f434") return SCENERY_WIN->CANCEL;
  }
  if (lbl_80375E50) {
    if (NAME == "e50_x428") return lbl_80375E50->OK;
    if (NAME == "e50_x42c") return lbl_80375E50->CANCEL;
  }
  return nullptr;
}
}

PORT_C_ENTRY bool fepor_ts3_seed(void) {
  const char *TEXT = std::getenv("FEPOR_STATE_SEED");
  if (!TEXT) return false;
  const char *END = TEXT + std::strlen(TEXT);
  u32 SEED;
  const auto RESULT = std::from_chars(TEXT, END, SEED);
  if (RESULT.ec != std::errc{} || RESULT.ptr != END) return false;
  SeedRnd(SEED);
  SetVisualRnd(static_cast<s32>(SEED));
  return true;
}

namespace {

// the boot controller, which runs the title, the File Menu and the debug tools one at a time as its child
Proc802B0BB8 *boot_controller() { return ProcFind(lbl_8028D214); }

// opens the previewer in place of the title or the File Menu
bool open_preview() {
  Proc802B0BB8 *CONTROLLER = boot_controller();
  if (!CONTROLLER || ProcFind(PREVIEW_SCRIPT)) return false;
  Proc802B0BB8 *CHILD = CONTROLLER->CHILD;
  if (CHILD && CHILD->START != FILE_MENU_SCRIPT &&
      (!CHILD->NAME || std::strcmp(CHILD->NAME, "E_Title") != 0)) return false;
  if (CHILD) ProcEnd(CHILD);
  ProcGoto(CONTROLLER, 4);
  return true;
}

// the debug tools, which only the debug option tree opens
struct DebugTool {
  const char *NAME;
  void (*OPEN)(Proc802B0BB8 *CONTROLLER);
};
const DebugTool DEBUG_TOOLS[] = {
  {"mn2_sound_room", [](Proc802B0BB8 *CONTROLLER) { SoundTestOpen(CONTROLLER); }},
  {"mn2_scene_viewer", [](Proc802B0BB8 *CONTROLLER) { SceViewerOpen(CONTROLLER); }},
  {"mn2_message_test", [](Proc802B0BB8 *CONTROLLER) { MessageTestOpen(CONTROLLER); }},
  // draws the database head's text every frame, then opens its menu on a button press
  {"mn2_debug_title", [](Proc802B0BB8 *CONTROLLER) { DebugTitleOpen(CONTROLLER); }},
  // the memory card row Exist, which starts E_MCExist
  {"cc4_debug_exist", [](Proc802B0BB8 *CONTROLLER) { DebugCheckFilesPick(nullptr, CONTROLLER, nullptr); }},
  {"mn2_face_test", [](Proc802B0BB8 *CONTROLLER) { FaceTestMenuOpen(CONTROLLER); }},
};

bool open_debug_tool(std::string_view NAME) {
  Proc802B0BB8 *CONTROLLER = boot_controller();
  if (!CONTROLLER) return false;
  for (const DebugTool &TOOL : DEBUG_TOOLS) {
    if (NAME != TOOL.NAME) continue;
    if (CONTROLLER->CHILD) ProcEnd(CONTROLLER->CHILD);
    TOOL.OPEN(CONTROLLER);
    return true;
  }
  return false;
}

// lights the map again and gives it a fog. true when the light kept its direction and the fog has the range and colour it was given
bool check_lighting() {
  auto *MAP = static_cast<Obj_80040F6C *>(MapGetCurrent());
  if (!MAP) return false;

  MapSetLight(MAP);
  const auto *LIGHT = static_cast<const Light80067370 *>(LightGet(0));
  if (!LIGHT) return false;
  const Vec DIRECTION = LIGHT->DIRECTION;
  LightsUpdateDirections(MAP->MTX);
  if (DIRECTION.x != LIGHT->DIRECTION.x || DIRECTION.y != LIGHT->DIRECTION.y || DIRECTION.z != LIGHT->DIRECTION.z) return false;

  constexpr u8 START = 2;
  constexpr u8 END = 5;
  MapSetFogValues(1, START, END, GXColor{10, 20, 30, 255});
  MapSetFog(MAP);
  const auto *FOG = static_cast<const Fog80067510 *>(FogGet());
  return FOG && FOG->START == lbl_80377204 * (START * MAP->SCALE) &&
    FOG->END == lbl_80377204 * (END * MAP->SCALE) && FOG->KIND == 1 &&
    FOG->COLOUR.r == 10 && FOG->COLOUR.g == 20 && FOG->COLOUR.b == 30;
}

// changes the unit under the cursor
bool change_unit(std::string_view NAME) {
  Unit802BB9C4 *UNIT = static_cast<Unit802BB9C4 *>(lbl_802F99A8.UNIT);
  if (!UNIT || !UNIT->PERSON) return false;
  if (NAME == "snarl_spent") {
    SkillSetAdd(UNIT->SKILLW, 0x46);
    UNIT->FLAGS |= 0x1000;
    return true;
  }
  if (NAME == "talk_disabled") {
    UNIT->ST.SILENCE = 1;
    return true;
  }
  if (NAME == "handaxe") {
    auto *ITEM = static_cast<ItemRec *>(ItemGetByIID("IID_HANDAXE"));
    if (!ITEM) return false;
    ItemSlotSetItem(&UNIT->ITEMS[0], ITEM);
    UNIT->ITEMS[0].EQUIPPED = 1;
    return true;
  }
  return false;
}

}  // namespace

PORT_C_ENTRY bool fepor_mr1_fixture(const char *NAME) {
  const std::string_view FIXTURE = NAME;
  if (FIXTURE.rfind("ws5_", 0) == 0) return fepor_ws5_fixture(NAME) != 0;
  if (FIXTURE.rfind("ws8_", 0) == 0) return fepor_ws8_fixture(NAME) != 0;
  if (FIXTURE.rfind("wa1_", 0) == 0) return fepor_wa1_fixture(NAME) != 0;
  // the game's own Rumble setting
  if (FIXTURE == "ct2_rumble_off") {
    lbl_8033A708.OPT.F.RUMBLE_OFF = 1;
    return true;
  }
  if (FIXTURE == "no_card") {
    SystemMakeInvalid(&SYSTEM_RECORD);
    return true;
  }
  if (FIXTURE == "preview_open") return open_preview();
  if (FIXTURE == "preview_quit") {
    if (!ProcFind(PREVIEW_SCRIPT)) return false;
    PreviewWinExit(nullptr, 0, 0);
    return true;
  }
  if (FIXTURE.rfind("hn1_click_", 0) == 0) {
    // clicks a preview window through the game's own click entry, which calls the window's CB slot
    Win800E4ED4 *WINDOW = hn1_window(FIXTURE.substr(10));
    if (!WINDOW) return false;
    ChildWindowEndPress(WINDOW, 0, 0);
    return true;
  }
  if (FIXTURE.rfind("mn2_", 0) == 0 || FIXTURE.rfind("cc4_debug_", 0) == 0) return open_debug_tool(FIXTURE);
  if (FIXTURE == "ic1_lessons") {
    // every lesson of the Guide can be opened, as in a game that met them all (the script builtin TutorialUnlock)
    for (int i = 1; i < 64; i++) SkillSetAdd((u32 *)lbl_8033A708.LESSONS_LISTED, i);
    return true;
  }
  if (FIXTURE == "ut2_lighting") return check_lighting();
  return change_unit(FIXTURE);
}
#endif
