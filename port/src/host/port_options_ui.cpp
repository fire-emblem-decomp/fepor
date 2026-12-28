#include "port_options.hpp"

#include "game/port_map_pace.h"
#include "game/port_page.h"
#include "game/port_textures.h"

#include <aurora/gfx.h>
#include <imgui.h>
#include <imgui_internal.h>

#include <algorithm>
#include <cstdlib>
#include <string>

// what the port draws over the game's picture: the overlays, the page F1 opens (port_page.cpp) and, with FEPOR_TOOLS=1, the plain
// list of every option in its place. the list pauses nothing, and aurora hands keyboard and mouse to imgui only while the pointer
// is over it or a field has focus

namespace {

using namespace fepor_options;

bool OPEN;
bool STARTED;
unsigned int DRAWS;
unsigned int FPS_DRAWS;
bool FPS_SEEN;
// the first frame of the window selects the tab named by ui.settings_tab
bool FIRST_TAB;

// the rate of presented frames, small and in the corner. the box in imgui's font stands in when the game's font can't be had. it
// takes no input and is never saved in imgui's own ini
void draw_fps() {
  const float RATE = aurora_get_fps();
  if (RATE > 0.0f) FPS_SEEN = true;
  FPS_DRAWS++;
  if (fepor_page_draw_fps(RATE)) return;
  const ImVec2 DISPLAY = ImGui::GetIO().DisplaySize;
  const float SCALE = std::clamp(DISPLAY.y / 720.0f, 1.0f, 3.0f);
  const float MARGIN = 8.0f * SCALE;
  ImGui::SetNextWindowPos(ImVec2(DISPLAY.x - MARGIN, MARGIN), ImGuiCond_Always, ImVec2(1.0f, 0.0f));
  ImGui::SetNextWindowBgAlpha(0.45f);
  constexpr ImGuiWindowFlags FLAGS = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs |
                                     ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_AlwaysAutoResize |
                                     ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav;
  if (ImGui::Begin("fepor fps", nullptr, FLAGS)) {
    ImGui::SetWindowFontScale(SCALE);
    ImGui::Text("%.1f fps", static_cast<double>(RATE));
  }
  ImGui::End();
}

// texture_pack and texture_dump: the folders they use, what is loaded, and a button to read the pack folder again
void draw_texture_notes(int ID) {
  static unsigned int DUMP_COUNT;
  static unsigned int DUMP_AGE = 600;
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  if (ID == FEPOR_OPT_GRAPHICS_TEXTURE_PACK) {
    FeporTextureStats STATS;
    fepor_textures_stats(&STATS);
    const char *DIR = fepor_textures_pack_dir();
    ImGui::TextWrapped("Folder: %s", *DIR ? DIR : "none, there is no user directory");
    if (STATS.PACK_ON) ImGui::TextWrapped("%u files found.", STATS.PACK_FILES);
    ImGui::PopStyleColor();
    if (STATS.PACK_ON && ImGui::SmallButton("read folder again")) fepor_textures_reload();
    return;
  }
  const char *DIR = fepor_textures_dump_dir();
  ImGui::TextWrapped("Folder: %s", *DIR ? DIR : "none, there is no user directory");
  if (start_value(ID).I) {
    // the dump is written into aurora's cache folder while the game runs, the shutdown moves it
    if (++DUMP_AGE >= 600) {
      DUMP_AGE = 0;
      DUMP_COUNT = fepor_textures_live_dump_files();
    }
    ImGui::TextWrapped("%u textures written so far, in %s until the game closes.", DUMP_COUNT,
                       fepor_textures_live_dump_dir());
  }
  ImGui::PopStyleColor();
}

void draw_option(int ID) {
  const Def &DEF = def(ID);
  const Layer LAYER = layer(ID);
  const Value NOW = value(ID);
  Value NEXT = NOW;
  bool CHANGED = false;

  ImGui::PushID(ID);
  ImGui::BeginDisabled(LAYER == Layer::Override);
  const char *LABEL = DEF.NAME;
  switch (DEF.TYPE) {
  case Type::Bool: {
    bool ON = NOW.I != 0;
    if (ImGui::Checkbox(LABEL, &ON)) {
      NEXT.I = ON ? 1 : 0;
      CHANGED = true;
    }
    break;
  }
  case Type::Int:
    if (ImGui::SliderInt(LABEL, &NEXT.I, (int)DEF.MIN, (int)DEF.MAX)) CHANGED = true;
    break;
  case Type::Float:
    if (ImGui::SliderFloat(LABEL, &NEXT.F, DEF.MIN, DEF.MAX)) CHANGED = true;
    break;
  case Type::Choice: {
    const std::string CURRENT = choice_label(DEF, NOW.I);
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 8.0f);
    if (ImGui::BeginCombo(LABEL, CURRENT.c_str())) {
      for (int i = 0; i < choice_count(DEF); i++) {
        const int CHOICE = listed_choice(DEF, i);
        const std::string ITEM = choice_label(DEF, CHOICE);
        if (ImGui::Selectable(ITEM.c_str(), CHOICE == NOW.I)) {
          NEXT.I = CHOICE;
          CHANGED = true;
        }
      }
      ImGui::EndCombo();
    }
    break;
  }
  }
  ImGui::EndDisabled();
  if (CHANGED) set_saved(ID, NEXT);
  if (DEF.RESTART) {
    ImGui::SameLine();
    if (value(ID) == start_value(ID)) {
      ImGui::TextDisabled("restart needed");
    } else {
      ImGui::TextColored(ImVec4(1.0f, 0.75f, 0.2f, 1.0f), "restart needed");
    }
  }
  if (LAYER == Layer::Saved) {
    ImGui::SameLine();
    if (ImGui::SmallButton("reset")) reset_saved(ID);
  } else if (LAYER == Layer::Override) {
    ImGui::SameLine();
    ImGui::TextDisabled("overridden");
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("Set by --set, FEPOR_SET or FEPOR_LANGUAGE, so the window cannot change it.");
  }
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", DEF.DESC);
  ImGui::PopStyleColor();
  if (ID == FEPOR_OPT_GRAPHICS_TEXTURE_PACK || ID == FEPOR_OPT_GRAPHICS_TEXTURE_DUMP) draw_texture_notes(ID);
  ImGui::Spacing();
  ImGui::PopID();
}

std::string wanted_tab() { return choice_label(def(FEPOR_OPT_UI_SETTINGS_TAB), fepor_option_int(FEPOR_OPT_UI_SETTINGS_TAB)); }

// one tab per group, in table order. the options of a group are listed together
void draw_groups() {
  if (ImGui::BeginTabBar("fepor groups")) {
    for (int FIRST = 0; FIRST < fepor_option_count();) {
      const std::string GROUP = def(FIRST).GROUP;
      int END = FIRST;
      while (END < fepor_option_count() && GROUP == def(END).GROUP) END++;
      bool ANY = false;
      for (int i = FIRST; i < END; i++) ANY = ANY || !def(i).SESSION;
      const bool WANTED = FIRST_TAB && GROUP == wanted_tab();
      if (ANY && ImGui::BeginTabItem(GROUP.c_str(), nullptr, WANTED ? ImGuiTabItemFlags_SetSelected : 0)) {
        for (int i = FIRST; i < END; i++) {
          if (!def(i).SESSION) draw_option(i);
        }
        ImGui::EndTabItem();
      }
      FIRST = END;
    }
    ImGui::EndTabBar();
  }
}

void draw_option_list() {
  DRAWS++;

  const ImVec2 DISPLAY = ImGui::GetIO().DisplaySize;
  const float SCALE = std::clamp(DISPLAY.y / 720.0f, 1.0f, 3.0f);
  ImGui::SetNextWindowPos(ImVec2(DISPLAY.x * 0.02f, DISPLAY.y * 0.04f), ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowSize(ImVec2(std::min(DISPLAY.x * 0.9f, 520.0f * SCALE), DISPLAY.y * 0.7f), ImGuiCond_FirstUseEver);
  if (ImGui::Begin("fepor options (F1 closes)", &OPEN)) {
    ImGui::SetWindowFontScale(SCALE);
    ImGui::TextWrapped("Everything here is off or unchanged by default, so the game plays as the original until you "
                       "change something. Changes are saved to options.json.");
    ImGui::Separator();
    draw_groups();
    FIRST_TAB = false;
    ImGui::Separator();
    const std::string PATH = options_file_path();
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    ImGui::TextWrapped("Saved in %s", PATH.empty() ? "nothing, there is no user directory" : PATH.c_str());
    ImGui::PopStyleColor();
  }
  ImGui::End();
}

// a skipped phase keeps its last picture, dimmed under a sign
void draw_skip_sign() {
  const char *WORD = fepor_pace_sign();
  if (WORD) fepor_page_draw_skip_sign(WORD);
}

} // namespace

extern "C" void fepor_options_ui_frame(void) {
  ImGuiContext *CONTEXT = ImGui::GetCurrentContext();
  // no frame is open when aurora started none for imgui
  if (!CONTEXT || !CONTEXT->WithinFrameScope) {
    fepor_page_skip();
    return;
  }
  if (!STARTED) {
    STARTED = true;
    FIRST_TAB = true;
    const bool SHOW = fepor_option_int(FEPOR_OPT_UI_SHOW_SETTINGS) != 0;
    OPEN = SHOW && fepor_option_tools();
    if (SHOW && !OPEN) {
      const bool TEXTURES = wanted_tab() == "Textures";
      fepor_page_open(TEXTURES ? FEPOR_PAGE_TEXTURES : FEPOR_PAGE_CONTROLS, 0);
    }
  }
  fepor_page_draw();
  if (fepor_option_int(FEPOR_OPT_UI_FPS_OVERLAY)) draw_fps();
  draw_skip_sign();
  if (!OPEN) return;
  draw_option_list();
}

extern "C" int fepor_option_tools(void) {
  static const bool ON = [] {
    const char *VALUE = std::getenv("FEPOR_TOOLS");
    return VALUE && VALUE[0] == '1';
  }();
  return ON;
}

extern "C" void fepor_options_tools_toggle(void) { OPEN = !OPEN; }

extern "C" unsigned int fepor_options_ui_draws(void) {
  FeporPageStats PAGE;
  fepor_page_stats(&PAGE);
  return DRAWS + PAGE.DRAWS;
}
extern "C" unsigned int fepor_options_fps_draws(void) { return FPS_DRAWS; }
extern "C" int fepor_options_fps_seen(void) { return FPS_SEEN ? 1 : 0; }
