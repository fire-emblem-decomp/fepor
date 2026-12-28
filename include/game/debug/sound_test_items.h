#ifndef GAME_SOUND_TEST_ITEMS_H
#define GAME_SOUND_TEST_ITEMS_H

// the sound room menus and their items, one class per native table (names are table addresses).
// the objects are lbl_80375DE4 (detail settings, a plain Menu8028E500), lbl_80375DF4 (sound list) and lbl_80375E10 (sound room)

#include "game/menu/menu_model.h"

#ifdef __cplusplus
// the sound list menu, its rows are the sound names
class Menu8029CB80 : public Menu8028E500 {
public:
  s32 v6(MenuProc *CTL, MenuItemProc *ITEM) MENU_OVERRIDE;
  s32 v7(MenuProc *CTL, MenuItemProc *ITEM) MENU_OVERRIDE;
  s16 v18() MENU_OVERRIDE;
  s16 v21() MENU_OVERRIDE;
  s16 v22() MENU_OVERRIDE;
};

// the sound room menu
class Menu8029C97C : public Menu8028E500 {
public:
  s32 v6(MenuProc *CTL, MenuItemProc *ITEM) MENU_OVERRIDE;
  s16 v21() MENU_OVERRIDE;
  s16 v22() MENU_OVERRIDE;
};

// sound room entries
class Item8029CA04 : public Item8028E4B4 {
public:
  char *v1() MENU_OVERRIDE;
};

class Item8029CA50 : public Item8028E4B4 {
public:
  char *v1() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item8029CA9C : public Item8028E4B4 {
public:
  char *v1() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item8029CAE8 : public Item8028E4B4 {
public:
  char *v1() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item8029CB34 : public Item8028E4B4 {
public:
  char *v1() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

// sound list rows, the sound names
class Item8029CC08 : public Item8028E4B4 {
public:
  char *v4(MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v7(Item8028E4B4 *SELF, u8 INDEX) MENU_OVERRIDE;
  void v8(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v10(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

// sound list page indicator
class Item8029CC54 : public Item8028E4B4 {
public:
  char *v1() MENU_OVERRIDE;
  s32 v7(Item8028E4B4 *SELF, u8 INDEX) MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

// detail settings entries. the sliders take their step, range and value through five more slots
class Item8029CF8C : public Item8028E4B4 {
public:
  char *v1() MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
};

class Item8029CCEC : public Item8028E4B4 {
public:
  char *v1() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  void v8(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) MENU_OVERRIDE;
  virtual s32 step();
  virtual s32 min();
  virtual s32 max();
  virtual s32 get();
  virtual void set(s32 VALUE);
};

class Item8029CD4C : public Item8029CCEC {
public:
  char *v1() MENU_OVERRIDE;
  s32 step() MENU_OVERRIDE;
  s32 min() MENU_OVERRIDE;
  s32 max() MENU_OVERRIDE;
  s32 get() MENU_OVERRIDE;
  void set(s32 VALUE) MENU_OVERRIDE;
};

class Item8029CDAC : public Item8029CCEC {
public:
  char *v1() MENU_OVERRIDE;
  s32 step() MENU_OVERRIDE;
  s32 min() MENU_OVERRIDE;
  s32 max() MENU_OVERRIDE;
  s32 get() MENU_OVERRIDE;
  void set(s32 VALUE) MENU_OVERRIDE;
};

class Item8029CE0C : public Item8029CCEC {
public:
  char *v1() MENU_OVERRIDE;
  s32 step() MENU_OVERRIDE;
  s32 min() MENU_OVERRIDE;
  s32 max() MENU_OVERRIDE;
  s32 get() MENU_OVERRIDE;
  void set(s32 VALUE) MENU_OVERRIDE;
};

class Item8029CE6C : public Item8029CCEC {
public:
  char *v1() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 step() MENU_OVERRIDE;
  s32 min() MENU_OVERRIDE;
  s32 max() MENU_OVERRIDE;
  s32 get() MENU_OVERRIDE;
  void set(s32 VALUE) MENU_OVERRIDE;
};

class Item8029CECC : public Item8029CCEC {
public:
  char *v1() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 step() MENU_OVERRIDE;
  s32 min() MENU_OVERRIDE;
  s32 max() MENU_OVERRIDE;
  s32 get() MENU_OVERRIDE;
  void set(s32 VALUE) MENU_OVERRIDE;
};
#endif

#ifndef __MWERKS__
PORT_C_BEGIN
extern Menu8029C97C lbl_80375E10;
extern Item8029CF8C lbl_80375DC8;
extern Item8029CECC lbl_80375DCC;
extern Item8029CE6C lbl_80375DD0;
extern Item8029CE0C lbl_80375DD4;
extern Item8029CDAC lbl_80375DD8;
extern Item8029CD4C lbl_80375DDC;
extern Item8029CCEC lbl_80375DE0;
extern Item8029CC54 lbl_80375DEC;
extern Item8029CC08 lbl_80375DF0;
extern Item8029CB34 lbl_80375DFC;
extern Item8029CAE8 lbl_80375E00;
extern Item8029CA9C lbl_80375E04;
extern Item8029CA50 lbl_80375E08;
extern Item8029CA04 lbl_80375E0C;
void port_init_sound_menus(void);

s32 SoundTestMenuCancel(void);
s32 SoundTestMenuX(void);
s32 SoundTestMenuY(void);
u8 *SoundTestEndLabel(void);
u8 *SoundTestStopAllLabel(void);
s32 SoundTestStopAll(void);
u8 *SoundTestAmbientLabel(void);
s32 SoundTestAmbientState(void);
s32 SoundTestAmbientPick(void);
u8 *SoundTestEffectsLabel(void);
s32 SoundTestListEffects(Item8029CAE8 *THIS, Proc802B0BB8 *MENU);
u8 *SoundTestMusicLabel(void);
s32 SoundTestListMusic(Item8029CB34 *THIS, Proc802B0BB8 *MENU);
s32 SoundTestListX(void);
s32 SoundTestListY(void);
s32 SoundTestListWidth(void);
s32 SoundTestListCancel(Menu8029CB80 *THIS, void *MENU, MenuItemProc *ITEM);
s32 SoundTestListNoHelp(void);
void SoundTestSoundDraw(Item8029CC08 *THIS, MenuProc *MENU, MenuItemProc *ITEM);
s32 SoundTestSoundOpenSettings(Item8028E4B4 *THIS, MenuProc *MENU, MenuItemProc *ITEM);
void SoundTestSettingDraw(Item8029CCEC *THIS, MenuProc *MENU, MenuItemProc *ITEM);
s32 SoundTestSettingAdjust(Item8029CCEC *THIS);
uptr SoundTestSoundLabel(Item8029CC08 *THIS, MenuItemProc *ITEM);
s32 SoundTestSoundPick(Item8029CC08 *THIS, void *MENU, MenuItemProc *ITEM);
s32 SoundTestPageAdjust(void);
s32 SoundTestSoundState(Item8028E4B4 *THIS, void *SELF, u8 INDEX);
char *SoundTestPageLabel(void);
s32 SoundTestPagePick(void);
s32 SoundTestDistanceStep(void);
s32 SoundTestDistanceMin(void);
s32 SoundTestDistanceMax(void);
u8 *SoundTestDistanceLabel(void);
u16 SoundTestGetDistance(void);
void SoundTestSetDistance(Item8029CCEC *THIS, s16 VALUE);
s32 SoundTestSettingState(void);
s32 SoundTestSettingPick(void);
s32 SoundTestSettingMax(void);
s32 SoundTestSettingMin(void);
s32 SoundTestSettingStep(void);
s32 SoundTestPitchStep(void);
s32 SoundTestPitchMin(void);
s32 SoundTestPitchMax(void);
u8 *SoundTestPitchLabel(void);
s16 SoundTestGetPitch(void);
void SoundTestSetPitch(Item8029CD4C *THIS, s16 VALUE);
s32 SoundTestDelayMax(void);
char *SoundTestDelayLabel(void);
u8 SoundTestGetDelay(void);
void SoundTestSetDelay(Item8029CDAC *THIS, u8 VALUE);
char *SoundTestReverbLabel(void);
u8 SoundTestGetReverb(void);
void SoundTestSetReverb(Item8029CE0C *THIS, u8 VALUE);
char *SoundTestPanLabel(void);
u8 SoundTestGetPan(void);
void SoundTestSetPan(Item8029CE6C *THIS, u8 VALUE);
s32 SoundTestPanState(void);
char *SoundTestVolumeLabel(void);
PORT_C_END
#endif

#endif
