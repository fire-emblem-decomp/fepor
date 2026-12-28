#ifndef FEPOR_PORT_STATE_HPP
#define FEPOR_PORT_STATE_HPP

#include "m2c/m2c_prelude.h"
#include "game/menu/ui_constructors.h"
#include "game/bases/bases_work.h"
#include "game/menu/menu_work.h"
#include "game/menu/unit_status_work.h"
#include "game/menu/unit_list_work.h"
#include "game/screen/config_work.h"
#include "game/battle/footprints_work.h"
#include "game/save/file_menu_work.h"
#include "game/unit/unit_record.h"

#include <string>
#include <string_view>
#include <typeinfo>

// what the files of the state dump share, see port_state.cpp
namespace fepor_state {

// one row
void emit(const std::string &FIELD, s64 VALUE);
void emit(const std::string &FIELD, const std::string &VALUE);
// in thousandths, or nan when the value is not finite
void emit_float(const std::string &FIELD, f32 VALUE);

// a text as a row can hold it, everything but plain ascii as %XX
std::string text_field(std::string_view VALUE);
// the same for the text in a buffer of MAX bytes
std::string c_text(const char *TEXT, size_t MAX);
// "unit.001." for the first unit
std::string unit_key(unsigned int INDEX);
void dump_rng();

// port_state_menus.cpp
std::string_view replay_kind(const std::type_info &TYPE);
void dump_replay_menu(const MenuWork &MENU, bool EDUCATION, bool MR1, bool NO_CARD);
void dump_file_menu(const FileMenuState &MENU);
void dump_pc_settings();
void dump_replay_options(const ConfigModeWork &OPTIONS);
void dump_replay_sale(const BasesSecondhandWork &SHOP);
void dump_bd1(const BasesSecondhandWork &SHOP);
void dump_hc1_education(const BasesEducateWork &WORK);
void dump_hc1_trade(const BasesOutfitWork &WORK);
void dump_hc2_report(const BasesListProc *PROC);
void dump_wn1(const BasesListProc *PROC, const std::string &KIND);
void dump_education(const BasesEducateWork &WORK);
void dump_mr1_status(const UnitStatusWork &STATUS);
void dump_forge();
void dump_mr1_unit_list(const UnitListWork &LIST);
void dump_forge_editor(bool ROW_TEST);
void dump_mn2();
void dump_vp1();
void dump_uc1();

// port_state_units.cpp
void dump_unit_stats(const Unit802BB9C4 &UNIT, const std::string &KEY);
void dump_ts3_battle();
void dump_fl1_stream();
void dump_fl1();
void dump_bo1();
void dump_sc1();
void dump_et1();
void dump_ft3();
void dump_lg1();

// port_state_map.cpp
void dump_tk1();
void dump_mr1_foot_effect(const FootEffectWork &FOOT);
void dump_sx5_map();
void dump_bf1_tiles();
void dump_cc3();
void dump_cc4(const std::string &NAME);
void dump_mv1();
void dump_dc2();
void dump_fz1();

// port_state_draw.cpp
void dump_dw1();
void dump_dc1();
void dump_df5();
void dump_mo1();
void dump_df4();
void dump_mv1_windows();
void dump_dw2();
void dump_fi1(const std::string &NAME);
void dump_ws1();
void dump_ws2();
void dump_ws3();
void dump_ws4();
void dump_ws5();
void dump_ws6();
void dump_ws7();
void dump_pl2();
void dump_ws9();
void dump_wa1();
void dump_ws8();

// port_state_options.cpp
void dump_en1();
void dump_en2();
void dump_tp1();
void dump_au4();
void dump_ft1();
void dump_ft2();
void dump_tr1();
void dump_tr2();
void dump_ic1();
void dump_ct1();
void dump_fm1();
void dump_ct2();
void dump_pl1(const std::string &NAME);

// port_state_trace.cpp
void trace_init(bool FROM_SAVE);
void trace_milestone(const std::string &NAME, std::string_view LOG);

}  // namespace fepor_state

#endif
