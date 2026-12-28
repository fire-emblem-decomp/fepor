// the state rows of the port's own options and what they did: speed, sound, transitions, controls and the port's page
#include "port_button_icons.hpp"
#include "port_options.hpp"
#include "port_state.hpp"
#include "port_text_log.hpp"

#include "game/system/pad_record.h"
#include "game/port_audio.h"
#include "game/port_battle_pace.h"
#include "game/port_clock.h"
#include "game/port_controls.h"
#include "game/port_fast_waits.h"
#include "game/port_hold_a.h"
#include "game/port_pad.h"
#include "game/port_pad_bench.h"
#include "game/port_page.h"
#include "game/port_textures.h"
#include "game/port_update_pace.h"
#include "game/proto/map_buildings.h"
#include "game/proto/memory_card.h"

#include <cmath>
#include <filesystem>

namespace fepor_state {

// the option registry and what the window and the dialogue code made of it
void dump_en1() {
  for (int i = 0; i < fepor_option_count(); ++i) {
    char TEXT[64];
    emit(std::string("en1.opt.") + fepor_option_name(i), fepor_option_text(i, TEXT, sizeof(TEXT)));
  }
  FeporWindowInfo WINDOW;
  fepor_options_window_info(&WINDOW);
  emit("en1.window.fullscreen", WINDOW.FULLSCREEN);
  emit("en1.window.vsync_set", WINDOW.VSYNC);
  emit("en1.ui.drawn", fepor_options_ui_draws() > 0 ? 1 : 0);
  emit("en1.window.width", WINDOW.WIDTH);
  emit("en1.window.height", WINDOW.HEIGHT);
  emit("en1.render.width", WINDOW.FB_WIDTH);
  emit("en1.render.height", WINDOW.FB_HEIGHT);
  emit("en1.render.native_width", WINDOW.NATIVE_WIDTH);
  emit("en1.render.native_height", WINDOW.NATIVE_HEIGHT);
  emit("en1.wide.factor_milli", std::lround(static_cast<double>(fepor_wide_aspect(1.0f)) * 1000.0));
  emit("en1.text.saved_speed", lbl_8033A708.OPT.F.TEXT_SPEED);
  emit("en1.text.effective_speed", fepor_option_int(FEPOR_OPT_GAME_INSTANT_TEXT) ? 3 : lbl_8033A708.OPT.F.TEXT_SPEED);
  emit("en1.text.hook_used", fepor_option_text_reads() > 0 ? 1 : 0);
  emit("en1.text.overridden", fepor_option_text_overrides() > 0 ? 1 : 0);
}

// the small options. what was handed to aurora, what the pause handler did, the overlay and the language
void dump_en2() {
  for (int i = 0; i < fepor_option_count(); ++i) {
    char TEXT[64];
    emit(std::string("en2.opt.") + fepor_option_name(i), fepor_option_text(i, TEXT, sizeof(TEXT)));
  }
  FeporWindowInfo WINDOW;
  fepor_options_window_info(&WINDOW);
  emit("en2.pause.set", WINDOW.PAUSE_ON_FOCUS_LOST);
  emit("en2.resampler.set", WINDOW.RESAMPLER);
  emit("en2.msaa.set", WINDOW.MSAA);
  FeporPauseStats PAUSE;
  fepor_pause_stats(&PAUSE);
  emit("en2.pause.count", PAUSE.COUNT);
  emit("en2.pause.forced", PAUSE.FORCED);
  emit("en2.pause.tick_delta", std::to_string(PAUSE.TICK_DELTA));
  emit("en2.pause.retrace_delta", std::to_string(PAUSE.RETRACE_DELTA));
  emit("en2.pause.frame_delta", PAUSE.FRAME_DELTA);
  emit("en2.pause.held_ms", PAUSE.HELD_MS);
  emit("en2.ui.drawn", fepor_options_ui_draws() > 0 ? 1 : 0);
  emit("en2.fps.drawn", fepor_options_fps_draws() > 0 ? 1 : 0);
  emit("en2.fps.seen", fepor_options_fps_seen());
  emit("en2.lang.os", OSGetLanguage());
  emit("en2.lang.sys", SYSTEM_RECORD.lang);
}

// the texture pack and the texture dump
void dump_tp1() {
  emit("tp1.opt.graphics.texture_pack", fepor_option_int(FEPOR_OPT_GRAPHICS_TEXTURE_PACK));
  emit("tp1.opt.graphics.texture_dump", fepor_option_int(FEPOR_OPT_GRAPHICS_TEXTURE_DUMP));
  FeporTextureStats TEXTURES;
  fepor_textures_stats(&TEXTURES);
  emit("tp1.pack.on", TEXTURES.PACK_ON);
  emit("tp1.pack.files", TEXTURES.PACK_FILES);
  emit("tp1.pack.loads", TEXTURES.PACK_LOADS);
  emit("tp1.dump.live_files", fepor_textures_live_dump_files());
  emit("tp1.ui.drawn", fepor_options_ui_draws() > 0 ? 1 : 0);
}

// the host volumes. the option values, what the output stage and the mixer have done with them and the test switch. the
// gains are in thousandths
void dump_au4() {
  for (int i = 0; i < fepor_option_count(); ++i) {
    const std::string NAME = fepor_option_name(i);
    if (NAME.rfind("audio.", 0) != 0) continue;
    char TEXT[64];
    emit("au4.opt." + NAME, fepor_option_text(i, TEXT, sizeof(TEXT)));
  }
  FeporAudioVolumeStats STATS;
  fepor_audio_volume_stats(&STATS);
  emit("au4.master.milli", STATS.MASTER_MILLI);
  emit("au4.master.blocks", STATS.MASTER_BLOCKS);
  emit("au4.master.scaled", STATS.MASTER_SCALED);
  emit("au4.music.milli", STATS.MUSIC_MILLI);
  emit("au4.sfx.milli", STATS.SFX_MILLI);
  emit("au4.mixer.cycles", static_cast<s64>(STATS.CYCLES));
  emit("au4.mixer.cycles_scaled", static_cast<s64>(STATS.CYCLES_SCALED));
  emit("au4.mixer.music_voices", static_cast<s64>(STATS.MUSIC_VOICES));
  emit("au4.mixer.sfx_voices", static_cast<s64>(STATS.SFX_VOICES));
  emit("au4.mixer.stream_voices", static_cast<s64>(STATS.STREAM_VOICES));
  emit("au4.mixer.scaled_voices", static_cast<s64>(STATS.SCALED_VOICES));
  emit("au4.test.applied", STATS.TEST_APPLIED);
  FeporPauseStats PAUSE;
  fepor_pause_stats(&PAUSE);
  emit("au4.pause.count", PAUSE.COUNT);
  emit("au4.pause.forced", PAUSE.FORCED);
  emit("au4.pause.tick_delta", std::to_string(PAUSE.TICK_DELTA));
  emit("au4.pause.retrace_delta", std::to_string(PAUSE.RETRACE_DELTA));
  emit("au4.pause.frame_delta", PAUSE.FRAME_DELTA);
  emit("au4.pause.held_ms", PAUSE.HELD_MS);
  emit("au4.ui.drawn", fepor_options_ui_draws() > 0 ? 1 : 0);
  emit("au4.ticks", static_cast<s64>(fepor_tick_count()));
}

// fast transitions. the tick count is the game time (retraces) when the run counts ticks, else the frame count
void dump_ft1() {
  char TEXT[64];
  for (int i = 0; i < fepor_option_count(); ++i) {
    if (std::string(fepor_option_name(i)) == "game.fast_transitions") emit("ft1.opt.game.fast_transitions", fepor_option_text(i, TEXT, sizeof(TEXT)));
  }
  FeporFadeStats STATS;
  fepor_fade_stats(&STATS);
  emit("ft1.fades.cut", STATS.CALLS);
  emit("ft1.fades.asked", static_cast<s64>(STATS.ASKED));
  emit("ft1.fades.given", static_cast<s64>(STATS.GIVEN));
  emit("ft1.card.cut", STATS.CARD_CALLS);
  emit("ft1.card.asked", static_cast<s64>(STATS.CARD_ASKED));
  emit("ft1.card.given", static_cast<s64>(STATS.CARD_GIVEN));
  emit("ft1.clock.ticked", fepor_speed_enabled());
  emit("ft1.ui.drawn", fepor_options_ui_draws() > 0 ? 1 : 0);
  emit("ft1.ticks", static_cast<s64>(fepor_tick_count()));
}

// the waits the options shorten. the counters are zero with every option off
void dump_ft2() {
  FeporWaitStats STATS;
  fepor_wait_stats(&STATS);
  emit("ft2.logos.skipped", static_cast<s64>(STATS.LOGOS_SKIPPED));
  emit("ft2.waits", static_cast<s64>(STATS.WAITS));
  emit("ft2.waits.shortened", static_cast<s64>(STATS.WAITS_SHORTENED));
  emit("ft2.waits.asked", static_cast<s64>(STATS.WAITS_ASKED));
  emit("ft2.waits.given", static_cast<s64>(STATS.WAITS_GIVEN));
  emit("ft2.waits.busy_proc", static_cast<s64>(STATS.WAITS_BUSY_PROC));
  emit("ft2.waits.busy_camera", static_cast<s64>(STATS.WAITS_BUSY_CAMERA));
  emit("ft2.waits.busy_cue", static_cast<s64>(STATS.WAITS_BUSY_CUE));
  emit("ft2.proc_waits.shortened", static_cast<s64>(STATS.PROC_WAITS_SHORTENED));
  emit("ft2.holds", static_cast<s64>(STATS.HOLDS));
  emit("ft2.holds.asked", static_cast<s64>(STATS.HOLDS_ASKED));
  emit("ft2.holds.given", static_cast<s64>(STATS.HOLDS_GIVEN));
  FeporFadeStats FADES;
  fepor_fade_stats(&FADES);
  emit("ft2.fades.cut", FADES.CALLS);
  emit("ft2.fades.asked", static_cast<s64>(FADES.ASKED));
  emit("ft2.fades.given", static_cast<s64>(FADES.GIVEN));
  char TEXT[64];
  for (int i = 0; i < fepor_option_count(); ++i) {
    const std::string NAME = fepor_option_name(i);
    if (NAME == "game.fast_transitions" || NAME == "game.skip_intro") emit("ft2.opt." + NAME, fepor_option_text(i, TEXT, sizeof(TEXT)));
  }
  emit("ft2.ticks", static_cast<s64>(fepor_tick_count()));
}

// what the battle's shorter waits and the battle speed did
void dump_tr1() {
  FeporWaitStats WAITS;
  fepor_wait_stats(&WAITS);
  emit("tr1.waits", static_cast<s64>(WAITS.BATTLE_WAITS));
  emit("tr1.waits.asked", static_cast<s64>(WAITS.BATTLE_ASKED));
  emit("tr1.waits.given", static_cast<s64>(WAITS.BATTLE_GIVEN));
  FeporBattlePaceStats PACE;
  fepor_battle_pace_stats(&PACE);
  emit("tr1.pace.frames", static_cast<s64>(PACE.FRAMES));
  emit("tr1.pace.extra", static_cast<s64>(PACE.EXTRA));
  emit("tr1.pace.held", static_cast<s64>(PACE.HELD));
  emit("tr1.pace.hold_a", static_cast<s64>(fepor_update_count(FEPOR_PACE_HOLD)));
  char TEXT[64];
  for (int i = 0; i < fepor_option_count(); ++i) {
    const std::string NAME = fepor_option_name(i);
    if (NAME == "game.fast_transitions" || NAME == "game.battle_speed" || NAME == "game.hold_a_speed") emit("tr1.opt." + NAME, fepor_option_text(i, TEXT, sizeof(TEXT)));
  }
}

// what a held A cut, and the rows of dump_tr1
void dump_tr2() {
  dump_tr1();
  FeporBattlePaceStats PACE;
  fepor_battle_pace_stats(&PACE);
  emit("tr2.cut", static_cast<s64>(PACE.CUT));
  FeporHoldSign SIGN;
  fepor_hold_sign(&SIGN);
  emit("tr2.sign.alpha", SIGN.ALPHA);
  emit("tr2.sign.factor", SIGN.FACTOR);
  emit("tr2.sign.x", SIGN.X);
  emit("tr2.sign.pictures", static_cast<s64>(SIGN.PICTURES));
}

// the controller bindings on port 1, and the pad the game read last. the sign rows are -1, 0
// or 1
void dump_ct1();

void dump_ic1() {
  dump_ct1();
  for (const fepor_icons::Row &ROW : fepor_icons::rows()) emit(ROW.KEY, ROW.VALUE);
  // the strings of the last frame that name the Start or the A button by word or by icon
  int WORDS = 0, STARTS = 0, CONFIRMS = 0;
  for (const std::string &LINE : port_text_last()) {
    WORDS += LINE.find("START") != std::string::npos;
    STARTS += LINE.find("#P032") != std::string::npos;
    CONFIRMS += LINE.find("#P027") != std::string::npos;
  }
  emit("ic1.text.start_word", WORDS);
  emit("ic1.text.start_icon", STARTS);
  emit("ic1.text.a_icon", CONFIRMS);
}

void dump_ct1() {
  FeporControlsStats STATS;
  fepor_controls_stats(&STATS);
  emit("ct1.test.mode", STATS.TEST_MODE);
  emit("ct1.controllers", STATS.CONTROLLERS);
  emit("ct1.controller.added", STATS.ADDED);
  emit("ct1.controller.removed", STATS.REMOVED);
  emit("ct1.port.state", STATS.PORT_STATE);
  emit("ct1.port.type", STATS.PORT_TYPE);
  emit("ct1.port.name", std::string(STATS.PORT_NAME));
  emit("ct1.seed.applied", STATS.SEEDED);
  emit("ct1.rebinds", STATS.REBINDS);
  emit("ct1.saves", STATS.SAVES);
  emit("ct1.ui.drawn", STATS.UI_DRAWS > 0 ? 1 : 0);
  emit("ct1.ui.capturing", STATS.UI_CAPTURING);
  emit("ct1.ui.rejected", STATS.UI_REJECTED);
  emit("ct1.pad.changes", STATS.PAD_CHANGES);
  emit("ct1.pad.hash", static_cast<s64>(STATS.PAD_HASH));
  const PADStatus &PAD = PAD_STATUSES[0];
  const auto sign = [](int VALUE) { return VALUE < 0 ? -1 : VALUE > 0 ? 1 : 0; };
  emit("ct1.pad.err", PAD.err);
  emit("ct1.pad.button", PAD.button);
  emit("ct1.pad.stick_x", PAD.stickX);
  emit("ct1.pad.stick_y", PAD.stickY);
  emit("ct1.pad.cstick_x", PAD.substickX);
  emit("ct1.pad.cstick_y", PAD.substickY);
  emit("ct1.pad.trigger_l", PAD.triggerLeft);
  emit("ct1.pad.trigger_r", PAD.triggerRight);
  emit("ct1.pad.stick_x_sign", sign(PAD.stickX));
  emit("ct1.pad.stick_y_sign", sign(PAD.stickY));
  emit("ct1.pad.cstick_x_sign", sign(PAD.substickX));
  emit("ct1.pad.cstick_y_sign", sign(PAD.substickY));
  emit("ct1.clock.ticked", fepor_speed_enabled());
  fepor_controls_binding_rows([](const char *KEY, const char *VALUE) { emit(KEY, std::string(VALUE)); });
}

// the port's own page and what the game noticed of it, which has to be nothing
void dump_fm1() {
  FeporPageStats PAGE;
  fepor_page_stats(&PAGE);
  emit("fm1.open", PAGE.OPEN);
  emit("fm1.page", PAGE.PAGE);
  emit("fm1.row", PAGE.ROW);
  emit("fm1.top", PAGE.TOP);
  emit("fm1.opened", PAGE.OPENED);
  emit("fm1.art", PAGE.ART);
  emit("fm1.holds", PAGE.HOLDS);
  emit("fm1.hold.drawn", PAGE.HOLD_FRAMES > 0 ? 1 : 0);
  emit("fm1.hold.ticks", static_cast<s64>(PAGE.TICK_DELTA));
  emit("fm1.hold.retraces", static_cast<s64>(PAGE.RETRACE_DELTA));
  emit("fm1.hold.os_ms", static_cast<s64>(PAGE.OS_US / 1000));
  emit("fm1.hold.game_ms", static_cast<s64>(PAGE.GAME_US / 1000));
  emit("fm1.opt.texture_pack", fepor_option_int(FEPOR_OPT_GRAPHICS_TEXTURE_PACK));
  emit("fm1.opt.skip_intro", fepor_option_int(FEPOR_OPT_GAME_SKIP_INTRO));
  FeporClockStats CLOCK;
  fepor_clock_stats(&CLOCK);
  emit("fm1.clock.backwards", CLOCK.BACKWARDS);
  fepor_page_rows([](const char *KEY, const char *VALUE) { emit(KEY, std::string(VALUE)); });
  for (const fepor_icons::Row &ROW : fepor_icons::rows()) emit(ROW.KEY, ROW.VALUE);
  dump_ct1();
}

// the PC Settings page, and the card folder taken away and put back. a capture named pl1_pull* renames the folder the
// card shim reads, pl1_push* renames it back
void dump_pl1(const std::string &NAME) {
  const bool PULL = NAME.rfind("pl1_pull", 0) == 0;
  if (PULL || NAME.rfind("pl1_push", 0) == 0) {
    const std::filesystem::path USER = std::filesystem::u8path(fepor_options::options_file_path()).parent_path();
    const std::filesystem::path CARD = USER / "EUR" / "Card A";
    const std::filesystem::path OUT = USER / "EUR" / "Card A.out";
    std::error_code ERROR;
    std::filesystem::rename(PULL ? CARD : OUT, PULL ? OUT : CARD, ERROR);
    emit("pl1.card.moved", !ERROR);
  }
  dump_pc_settings();
}

// the motors of the bench controllers, the game's own count of a rumble, and what the port's page shows
void dump_ct2() {
  dump_fm1();
  FeporBenchRumble MOTORS;
  fepor_bench_rumble(&MOTORS);
  emit("ct2.rumble.starts", MOTORS.STARTS);
  emit("ct2.rumble.stops", MOTORS.STOPS);
  emit("ct2.rumble.running", MOTORS.RUNNING);
  emit("ct2.rumble.low", MOTORS.LOW);
  emit("ct2.rumble.high", MOTORS.HIGH);
  emit("ct2.rumble.longest_ticks", MOTORS.LONGEST_TICKS);
  emit("ct2.rumble.longest_ms", MOTORS.LONGEST_MS);
  emit("ct2.rumble.left", PAD_RECORDS[0].rumble);
  emit("ct2.held", static_cast<s64>(PAD_RECORDS[0].held));
  emit("ct2.hold_a", fepor_hold_a_down());
  emit("ct2.port.switches", fepor_pad_switches());
  emit("ct2.cursor.x", static_cast<s64>(std::lround(lbl_8033A708.CURSOR_X * 100.0f)));
  emit("ct2.cursor.y", static_cast<s64>(std::lround(lbl_8033A708.CURSOR_Y * 100.0f)));
}

}  // namespace fepor_state
