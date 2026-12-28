// the sound room menus, their items and the lists the native init builds, objects of the classes of their native tables
#include "m2c/m2c_prelude.h"
#include "game/debug/sound_test_items.h"
#include "game/proto/debug_functions.h"

namespace {
char *text(u8 *KEY) {
  return reinterpret_cast<char *>(KEY);
}
}

s32 Menu8029CB80::v6(MenuProc *CTL, MenuItemProc *ITEM) {
  return SoundTestListCancel(this, CTL, ITEM);
}
s32 Menu8029CB80::v7(MenuProc *CTL, MenuItemProc *ITEM) {
  return SoundTestListNoHelp();
}
s16 Menu8029CB80::v18() {
  return SoundTestListWidth();
}
s16 Menu8029CB80::v21() {
  return SoundTestListX();
}
s16 Menu8029CB80::v22() {
  return SoundTestListY();
}

s32 Menu8029C97C::v6(MenuProc *CTL, MenuItemProc *ITEM) {
  return SoundTestMenuCancel();
}
s16 Menu8029C97C::v21() {
  return SoundTestMenuX();
}
s16 Menu8029C97C::v22() {
  return SoundTestMenuY();
}

char *Item8029CA04::v1() {
  return text(SoundTestEndLabel());
}

char *Item8029CA50::v1() {
  return text(SoundTestStopAllLabel());
}
s32 Item8029CA50::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return SoundTestStopAll();
}

char *Item8029CA9C::v1() {
  return text(SoundTestAmbientLabel());
}
s32 Item8029CA9C::v6() {
  return SoundTestAmbientState();
}
s32 Item8029CA9C::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return SoundTestAmbientPick();
}

char *Item8029CAE8::v1() {
  return text(SoundTestEffectsLabel());
}
s32 Item8029CAE8::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return SoundTestListEffects(this, process_of(CTL));
}

char *Item8029CB34::v1() {
  return text(SoundTestMusicLabel());
}
s32 Item8029CB34::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return SoundTestListMusic(this, process_of(CTL));
}

char *Item8029CC08::v4(MenuItemProc *ENT) {
  return reinterpret_cast<char *>(SoundTestSoundLabel(this, ENT));
}
s32 Item8029CC08::v7(Item8028E4B4 *SELF, u8 INDEX) {
  return SoundTestSoundState(this, SELF, INDEX);
}
void Item8029CC08::v8(MenuProc *CTL, MenuItemProc *ENT) {
  SoundTestSoundDraw(this, CTL, ENT);
}
s32 Item8029CC08::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return SoundTestSoundPick(this, CTL, ENT);
}
s32 Item8029CC08::v10(MenuProc *CTL, MenuItemProc *ENT) {
  return SoundTestSoundOpenSettings(this, CTL, ENT);
}
s32 Item8029CC08::v12(MenuProc *CTL, MenuItemProc *ENT) {
  return SoundTestPageAdjust();
}

char *Item8029CC54::v1() {
  return SoundTestPageLabel();
}
s32 Item8029CC54::v7(Item8028E4B4 *SELF, u8 INDEX) {
  return SoundTestSoundState(this, SELF, INDEX);
}
s32 Item8029CC54::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return SoundTestPagePick();
}
s32 Item8029CC54::v12(MenuProc *CTL, MenuItemProc *ENT) {
  return SoundTestPageAdjust();
}

char *Item8029CF8C::v1() {
  return reinterpret_cast<char *>(SoundTestNameLabel());
}
s32 Item8029CF8C::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return SoundTestNamePick();
}

char *Item8029CCEC::v1() {
  return text(SoundTestDistanceLabel());
}
s32 Item8029CCEC::v6() {
  return SoundTestSettingState();
}
void Item8029CCEC::v8(MenuProc *CTL, MenuItemProc *ENT) {
  SoundTestSettingDraw(this, CTL, ENT);
}
s32 Item8029CCEC::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return SoundTestSettingPick();
}
s32 Item8029CCEC::v12(MenuProc *CTL, MenuItemProc *ENT) {
  return SoundTestSettingAdjust(this);
}
s32 Item8029CCEC::step() {
  return SoundTestDistanceStep();
}
s32 Item8029CCEC::min() {
  return SoundTestDistanceMin();
}
s32 Item8029CCEC::max() {
  return SoundTestDistanceMax();
}
s32 Item8029CCEC::get() {
  return SoundTestGetDistance();
}
void Item8029CCEC::set(s32 VALUE) {
  SoundTestSetDistance(this, static_cast<s16>(VALUE));
}

char *Item8029CD4C::v1() {
  return text(SoundTestPitchLabel());
}
s32 Item8029CD4C::step() {
  return SoundTestPitchStep();
}
s32 Item8029CD4C::min() {
  return SoundTestPitchMin();
}
s32 Item8029CD4C::max() {
  return SoundTestPitchMax();
}
s32 Item8029CD4C::get() {
  return SoundTestGetPitch();
}
void Item8029CD4C::set(s32 VALUE) {
  SoundTestSetPitch(this, static_cast<s16>(VALUE));
}

char *Item8029CDAC::v1() {
  return SoundTestDelayLabel();
}
s32 Item8029CDAC::step() {
  return SoundTestSettingStep();
}
s32 Item8029CDAC::min() {
  return SoundTestSettingMin();
}
s32 Item8029CDAC::max() {
  return SoundTestDelayMax();
}
s32 Item8029CDAC::get() {
  return SoundTestGetDelay();
}
void Item8029CDAC::set(s32 VALUE) {
  SoundTestSetDelay(this, static_cast<u8>(VALUE));
}

char *Item8029CE0C::v1() {
  return SoundTestReverbLabel();
}
s32 Item8029CE0C::step() {
  return SoundTestSettingStep();
}
s32 Item8029CE0C::min() {
  return SoundTestSettingMin();
}
s32 Item8029CE0C::max() {
  return SoundTestSettingMax();
}
s32 Item8029CE0C::get() {
  return SoundTestGetReverb();
}
void Item8029CE0C::set(s32 VALUE) {
  SoundTestSetReverb(this, static_cast<u8>(VALUE));
}

char *Item8029CE6C::v1() {
  return SoundTestPanLabel();
}
s32 Item8029CE6C::v6() {
  return SoundTestPanState();
}
s32 Item8029CE6C::step() {
  return SoundTestSettingStep();
}
s32 Item8029CE6C::min() {
  return SoundTestSettingMin();
}
s32 Item8029CE6C::max() {
  return SoundTestSettingMax();
}
s32 Item8029CE6C::get() {
  return SoundTestGetPan();
}
void Item8029CE6C::set(s32 VALUE) {
  SoundTestSetPan(this, static_cast<u8>(VALUE));
}

char *Item8029CECC::v1() {
  return SoundTestVolumeLabel();
}
s32 Item8029CECC::v6() {
  return SoundTestVolumeState();
}
s32 Item8029CECC::step() {
  return SoundTestSettingStep();
}
s32 Item8029CECC::min() {
  return SoundTestSettingMin();
}
s32 Item8029CECC::max() {
  return SoundTestSettingMax();
}
s32 Item8029CECC::get() {
  return SoundTestGetVolume();
}
void Item8029CECC::set(s32 VALUE) {
  SoundTestSetVolume(this, static_cast<u8>(VALUE));
}

PORT_C_BEGIN
Menu8028E500 lbl_80375DE4;
Menu8029CB80 lbl_80375DF4;
Menu8029C97C lbl_80375E10;
Item8029CF8C lbl_80375DC8;
Item8029CECC lbl_80375DCC;
Item8029CE6C lbl_80375DD0;
Item8029CE0C lbl_80375DD4;
Item8029CDAC lbl_80375DD8;
Item8029CD4C lbl_80375DDC;
Item8029CCEC lbl_80375DE0;
Item8029CC54 lbl_80375DEC;
Item8029CC08 lbl_80375DF0;
Item8029CB34 lbl_80375DFC;
Item8029CAE8 lbl_80375E00;
Item8029CA9C lbl_80375E04;
Item8029CA50 lbl_80375E08;
Item8029CA04 lbl_80375E0C;
PORT_C_END

namespace {
Item8028E4B4 *const DETAIL_ITEMS[] = {&lbl_80375DC8, &lbl_80375DCC, &lbl_80375DD0, &lbl_80375DD4, &lbl_80375DD8, &lbl_80375DDC, &lbl_80375DE0, nullptr};
Item8028E4B4 *SOUND_ITEMS[26];
Item8028E4B4 *const ROOM_ITEMS[] = {&lbl_80375DFC, &lbl_80375E00, &lbl_80375E04, &lbl_80375E08, &lbl_80375E0C, nullptr};
}

void port_init_sound_menus() {
  // the sound list shows 24 rows and the page item
  for (int I = 0; I < 24; I++) SOUND_ITEMS[I] = &lbl_80375DF0;
  SOUND_ITEMS[24] = &lbl_80375DEC;
  SOUND_ITEMS[25] = nullptr;
  lbl_80375DE4.LIST = DETAIL_ITEMS;
  lbl_80375DF4.LIST = SOUND_ITEMS;
  lbl_80375E10.LIST = ROOM_ITEMS;
}
