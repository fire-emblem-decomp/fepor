// host classes for the menu model and item tables, one class per native table
#include "game/menu/menu_model.h"
#include "game/proto/menu_providers.h"
#include <cstdio>
#include <cstdlib>

Menu8028E500 *port_menu_model(void *OBJECT) {
  Menu8028E500 *MODEL = static_cast<Menu8028E500 *>(OBJECT);
  if (!menu_models().menu_model_has(MODEL)) {
    std::fprintf(stderr, "fepor: MenuOpen was given %p, which is not a menu model object. "
      "a native menu record needs a class of its table, built from Menu8028E500\n", OBJECT);
    std::fflush(stderr);
    std::abort();
  }
  return MODEL;
}

char * Menu8028E500::v0() {
  return MenuTitleDefault();
}
s32 Menu8028E500::v1() {
  return MenuOpensWithoutCursor();
}
void Menu8028E500::v2(MenuProc *CTL) {
  MenuDrawDefault(this, CTL);
}
void Menu8028E500::v3(MenuProc *CTL) {
  MenuOpenedNop();
}
void Menu8028E500::v4(MenuProc *CTL) {
  MenuClosedNop();
}
void Menu8028E500::v5(MenuProc *CTL) {
  MenuPlaceItemsNop();
}
s32 Menu8028E500::v6(MenuProc *CTL, MenuItemProc *ITEM) {
  return MenuCancel();
}
s32 Menu8028E500::v7(MenuProc *CTL, MenuItemProc *ITEM) {
  return MenuToggleHelp();
}
s32 Menu8028E500::v8(MenuProc *CTL, MenuItemProc *ITEM) {
  return MenuPressZNop();
}
s32 Menu8028E500::v9(MenuProc *CTL, MenuItemProc *ITEM) {
  return MenuPressStartNop();
}
void Menu8028E500::v10(MenuProc *CTL) {
  MenuDrawCursorDefault(this, CTL);
}
void Menu8028E500::v11(MenuProc *CTL) {
  MenuMoveCursor(this, CTL);
}
void Menu8028E500::v12(MenuProc *CTL) {
  MenuPassLeftRight(this, CTL);
}
void Menu8028E500::v13(MenuProc *CTL) {
  MenuShowCursorOnInput(this, CTL);
}
u8 Menu8028E500::v14(MenuProc *CTL) {
  return MenuHandleButtons(this, CTL);
}
Item8028E4B4 * Menu8028E500::v15(s32 INDEX) {
  return MenuGetItem(this, INDEX);
}
s32 Menu8028E500::v16() {
  return MenuItemsXDefault();
}
s16 Menu8028E500::v17() {
  return MenuItemsYDefault();
}
s16 Menu8028E500::v18() {
  return MenuWidthDefault();
}
s16 Menu8028E500::v19() {
  return MenuHeightDefault();
}
s32 Menu8028E500::v20() {
  return MenuRowHeightDefault();
}
s16 Menu8028E500::v21() {
  return MenuCascadeX();
}
s16 Menu8028E500::v22() {
  return MenuCascadeY();
}
s32 Menu8028E500::v23() {
  return MenuOpenTicksDefault();
}
s32 Menu8028E500::v24() {
  return MenuCloseTicksDefault();
}
f32 Menu8028E500::v25() {
  return MenuDepthDefault();
}
char * Menu8028E500::v26() {
  return MenuOpenSoundDefault();
}
char * Menu8028E500::v27() {
  return MenuCloseSoundDefault();
}
char * Menu8028E500::v28() {
  return MenuCancelSoundDefault();
}
char * Menu8028E500::v29() {
  return MenuErrorSoundDefault();
}
char * Menu8028E500::v30() {
  return MenuSelectSoundDefault();
}
char * Menu8028E500::v31() {
  return MenuCursorSoundDefault();
}

void Menu802905FC::v2(MenuProc *CTL) {
  CommandMenuDraw(this, CTL);
}
void Menu802905FC::v3(MenuProc *CTL) {
  CommandMenuOpened(this, CTL);
}
void Menu802905FC::v4(MenuProc *CTL) {
  CommandMenuClosed(this, CTL);
}
void Menu802905FC::v5(MenuProc *CTL) {
  LabelMenuPlaceWindow(this, CTL);
}
void Menu802905FC::v10(MenuProc *CTL) {
  LabelMenuDrawCursor(this, CTL);
}
s32 Menu802905FC::v16() {
  return CommandMenuItemsX();
}
s16 Menu802905FC::v17() {
  return CommandMenuItemsY();
}
s16 Menu802905FC::v18() {
  return CommandMenuWidth();
}
s32 Menu802905FC::v20() {
  return LabelMenuRowHeight();
}
s16 Menu802905FC::v21() {
  return CommandMenuX();
}
s16 Menu802905FC::v22() {
  return CommandMenuY();
}
s32 Menu802905FC::v23() {
  return LabelMenuOpenTicks();
}
s32 Menu802905FC::v24() {
  return LabelMenuCloseTicks();
}
void Menu802905FC::v32(MenuProc *CTL) {
  LabelMenuTransform(this, CTL);
}

void Menu80290324::v2(MenuProc *CTL) {
  DialogDraw(this, CTL);
}
void Menu80290324::v4(MenuProc *CTL) {
  DialogClosed(this, CTL);
}
void Menu80290324::v5(MenuProc *CTL) {
  DialogPlaceAnswers(this, CTL);
}
s32 Menu80290324::v6(MenuProc *CTL, MenuItemProc *ITEM) {
  return DialogCancel();
}
s32 Menu80290324::v7(MenuProc *CTL, MenuItemProc *ITEM) {
  return DialogHelpNop();
}
void Menu80290324::v10(MenuProc *CTL) {
  DialogDrawCursor(this, CTL);
}
void Menu80290324::v11(MenuProc *CTL) {
  DialogMoveCursor(this, CTL);
}
s32 Menu80290324::v16() {
  return DialogAnswersX();
}
s16 Menu80290324::v17() {
  return DialogAnswersY();
}
s16 Menu80290324::v18() {
  return DialogWidth();
}
s16 Menu80290324::v19() {
  return DialogHeight();
}
s16 Menu80290324::v21() {
  return DialogX();
}
s16 Menu80290324::v22() {
  return DialogY();
}
f32 Menu80290324::v25() {
  return DialogDepth();
}
char * Menu80290324::v26() {
  return DialogOpenSound();
}
char * Menu80290324::v27() {
  return DialogCloseSound();
}
char * Menu80290324::v30() {
  return DialogSelectSound();
}

char * Menu80290688::v0() {
  return DialogText(this);
}

void Menu8031C378::v2(MenuProc *CTL) {
  DialogLinesDraw(this, CTL);
}
void Menu8031C378::v5(MenuProc *CTL) {
  DialogLinesLayOut(this, CTL);
}
s32 Menu8031C378::v16() {
  return DialogLinesX(this);
}
s16 Menu8031C378::v17() {
  return DialogLinesAnswersY();
}

void Menu80290128::v2(MenuProc *CTL) {
  DialogCentredLinesDraw(this, CTL);
}
void Menu80290128::v5(MenuProc *CTL) {
  DialogCentredLinesLayOut(this, CTL);
}
s32 Menu80290128::v16() {
  return DialogCentredLinesAnswersX(this);
}
s16 Menu80290128::v17() {
  return DialogCentredLinesAnswersY();
}
s16 Menu80290128::v18() {
  return DialogCentredLinesWidth();
}
s16 Menu80290128::v21() {
  return DialogCentredLinesX(this);
}
s16 Menu80290128::v22() {
  return DialogCentredLinesY(this);
}

s32 Menu8031C3A0::v23() {
  return DialogTutorialOpenTicks();
}
s32 Menu8031C3A0::v24() {
  return DialogTutorialCloseTicks();
}
void Menu8031C3A0::v32(MenuProc *CTL) {
  DialogTutorialTransform(this, CTL);
}

void Menu80290010::v2(MenuProc *CTL) {
  ChoiceMenuDraw(this, CTL);
}
void Menu80290010::v5(MenuProc *CTL) {
  ChoiceMenuPlaceItems(this, CTL);
}
s32 Menu80290010::v6(MenuProc *CTL, MenuItemProc *ITEM) {
  return ChoiceMenuCancel();
}
void Menu80290010::v10(MenuProc *CTL) {
  ChoiceMenuDrawCursor(this, CTL);
}
void Menu80290010::v11(MenuProc *CTL) {
  ChoiceMenuMoveCursor(this, CTL);
}
s32 Menu80290010::v16() {
  return ChoiceMenuItemsX(this);
}
s16 Menu80290010::v17() {
  return ChoiceMenuItemsY(this);
}

void Menu8028FF84::v2(MenuProc *CTL) {
  FourChoicesDraw(this, CTL);
}
s16 Menu8028FF84::v19() {
  return ChoiceMenuTallHeight();
}
s16 Menu8028FF84::v22() {
  return ChoiceMenuTallY();
}

void Menu8029051C::v2(MenuProc *CTL) {
  MapMenuDraw(this, CTL);
}
void Menu8029051C::v3(MenuProc *CTL) {
  MapMenuOpened();
}
void Menu8029051C::v4(MenuProc *CTL) {
  MapMenuClosed();
}
s16 Menu8029051C::v18() {
  return MapMenuWidth();
}
char * Menu8029051C::v26() {
  return MapMenuOpenSound();
}
char * Menu8029051C::v27() {
  return MapMenuCloseSound();
}

s32 Menu80292014::v6(MenuProc *CTL, MenuItemProc *ITEM) {
  return CommandMenuCancel();
}

char * Menu80291B0C::v0() {
  return ItemDropAskText();
}
s32 Menu80291B0C::v6(MenuProc *CTL, MenuItemProc *ITEM) {
  return ItemDropAskCancel();
}

void Menu80290294::v2(MenuProc *CTL) {
  DialogTwoLinesDraw(this, CTL);
}
s16 Menu80290294::v17() {
  return DialogTwoLinesAnswersY();
}
char * Menu80290294::v33() {
  return DialogSecondLineDefault();
}

char * Menu80291980::v0() {
  return SeizeAskText();
}
s32 Menu80291980::v6(MenuProc *CTL, MenuItemProc *ITEM) {
  return SeizeAskCancel();
}
char * Menu80291980::v33() {
  return SeizeAskSecondLine();
}

char * Item8028E4B4::v0() {
  return MenuItemMessageDefault();
}
char * Item8028E4B4::v1() {
  return MenuItemLabelDefault();
}
char * Item8028E4B4::v2() {
  return MenuItemHelpDefault();
}
char * Item8028E4B4::v3() {
  return MenuItemHelpMessage(this);
}
char * Item8028E4B4::v4(MenuItemProc *ENT) {
  return MenuItemTextDefault(this);
}
s32 Item8028E4B4::v5() {
  return MenuItemIconDefault();
}
s32 Item8028E4B4::v6() {
  return MenuItemStateDefault();
}
s32 Item8028E4B4::v7(Item8028E4B4 *SELF, u8 INDEX) {
  return MenuItemStateAt(this);
}
void Item8028E4B4::v8(MenuProc *CTL, MenuItemProc *ENT) {
  MenuItemDrawDefault(this, CTL, ENT);
}
s32 Item8028E4B4::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return MenuItemPickDefault();
}
s32 Item8028E4B4::v10(MenuProc *CTL, MenuItemProc *ENT) {
  return MenuItemPressXNop();
}
s32 Item8028E4B4::v11(MenuProc *CTL, MenuItemProc *ENT) {
  return MenuItemPressZNop();
}
s32 Item8028E4B4::v12(MenuProc *CTL, MenuItemProc *ENT) {
  return MenuItemLeftRightNop();
}
s32 Item8028E4B4::v13(MenuProc *CTL, MenuItemProc *ENT) {
  return MenuItemIdleNop();
}
s32 Item8028E4B4::v14(MenuProc *CTL, MenuItemProc *ENT) {
  return MenuItemEnterNop();
}
s32 Item8028E4B4::v15(MenuProc *CTL, MenuItemProc *ENT) {
  return MenuItemLeaveNop();
}
ItemSlot *Item8028E4B4::v16(MenuItemProc *ITEM) {
  return MenuItemSlotDefault();
}

void Item802905A8::v8(MenuProc *CTL, MenuItemProc *ENT) {
  LabelMenuItemDraw(this, CTL, ENT);
}
void Item802905A8::v17(MenuProc *CTL) {
  LabelMenuItemBegin();
}
void Item802905A8::v18(MenuItemProc *ENT) {
  LabelMenuItemColour(this, ENT);
}

s32 Item80290240::v7(Item8028E4B4 *SELF, u8 INDEX) {
  return DialogDefaultState(this, SELF, INDEX);
}
void Item80290240::v8(MenuProc *CTL, MenuItemProc *ENT) {
  DialogAnswerDraw(this, CTL, ENT);
}

char * Item802907BC::v1() {
  return DialogAnswerText(this);
}

s32 Item80290768::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return DialogYesPick();
}

s32 Item80290714::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return DialogNoPick();
}

char * Item8028FF14::v1() {
  return ChoiceText(this);
}
void Item8028FF14::v8(MenuProc *CTL, MenuItemProc *ENT) {
  ChoiceDraw(this, CTL, ENT);
}
s32 Item8028FF14::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return ChoicePick(this, CTL, ENT);
}
s32 Item8028FF14::v11(MenuProc *CTL, MenuItemProc *ENT) {
  return ChoiceOpenTalkLog(this, CTL);
}

char * Item8029116C::v1() {
  return MapUnitsLabel();
}
char * Item8029116C::v2() {
  return MapUnitsHelp();
}
s32 Item8029116C::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return MapUnitsPick(this, process_of(CTL));
}

char * Item80291118::v1() {
  return MapGuideLabel();
}
char * Item80291118::v2() {
  return MapGuideHelp();
}
s32 Item80291118::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return MapGuidePick(this, process_of(CTL), ENT);
}

char * Item802910C4::v1() {
  return MapSuspendLabel();
}
char * Item802910C4::v2() {
  return MapSuspendHelp();
}
s32 Item802910C4::v6() {
  return MapSuspendState();
}
s32 Item802910C4::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return MapSuspendPick(this, process_of(CTL), ENT);
}

char * Item80291070::v1() {
  return MapOptionsLabel();
}
char * Item80291070::v2() {
  return MapOptionsHelp();
}
s32 Item80291070::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return MapOptionsPick(this, process_of(CTL));
}

char * Item8029101C::v1() {
  return MapEndLabel();
}
char * Item8029101C::v2() {
  return MapEndHelp();
}
s32 Item8029101C::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return MapEndPick();
}

char * Item80290F74::v1() {
  return DebugMenuLabel();
}
char * Item80290F74::v2() {
  return DebugMenuHelp();
}
s32 Item80290F74::v5() {
  return DebugMenuIcon();
}
s32 Item80290F74::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return DebugMenuPick(this, process_of(CTL));
}

char * Item80290F20::v1() {
  return DebugResetLabel();
}
s32 Item80290F20::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return DebugResetPick();
}

char * Item80292A90::v1() {
  return CmdWaitLabel();
}
char * Item80292A90::v2() {
  return CmdWaitHelp();
}
s32 Item80292A90::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdWaitPick();
}

char * Item80292A3C::v1() {
  return CmdSeizeLabel();
}
char * Item80292A3C::v2() {
  return CmdSeizeHelp();
}
s32 Item80292A3C::v6() {
  return CmdSeizeState();
}
s32 Item80292A3C::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdSeizePick(this, process_of(CTL));
}

char * Item802929E8::v1() {
  return CmdArriveLabel();
}
char * Item802929E8::v2() {
  return CmdArriveHelp();
}
s32 Item802929E8::v6() {
  return CmdArriveState();
}
s32 Item802929E8::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdArrivePick(this, process_of(CTL));
}

char * Item80292994::v1() {
  return CmdTalkLabel();
}
char * Item80292994::v2() {
  return CmdTalkHelp();
}
s32 Item80292994::v6() {
  return CmdTalkState();
}
s32 Item80292994::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdTalkPick(this, process_of(CTL), ENT);
}

char * Item80292940::v1() {
  return CmdItemsLabel();
}
char * Item80292940::v2() {
  return CmdItemsHelp();
}
s32 Item80292940::v6() {
  return CmdItemsState();
}
s32 Item80292940::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdItemsPick();
}

char * Item802928EC::v1() {
  return CmdAttackLabel();
}
char * Item802928EC::v2() {
  return CmdAttackHelp();
}
s32 Item802928EC::v6() {
  return CmdAttackState();
}
s32 Item802928EC::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdAttackPick();
}
s32 Item802928EC::v14(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdAttackEnter();
}
s32 Item802928EC::v15(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdAttackLeave();
}

char * Item80292898::v1() {
  return CmdBreakLabel();
}
char * Item80292898::v2() {
  return CmdBreakHelp();
}
s32 Item80292898::v6() {
  return CmdBreakState();
}
s32 Item80292898::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdBreakPick();
}
s32 Item80292898::v14(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdAttackEnter();
}
s32 Item80292898::v15(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdAttackLeave();
}

char * Item80292844::v1() {
  return CmdGambleLabel();
}
char * Item80292844::v2() {
  return CmdGambleHelp();
}
s32 Item80292844::v6() {
  return CmdGambleState();
}
s32 Item80292844::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdGamblePick();
}
s32 Item80292844::v14(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdAttackEnter();
}
s32 Item80292844::v15(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdAttackLeave();
}

char * Item802927F0::v1() {
  return CmdShooterLabel();
}
char * Item802927F0::v2() {
  return CmdShooterHelp();
}
s32 Item802927F0::v6() {
  return CmdShooterState();
}
s32 Item802927F0::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdShooterPick(this, CTL, ENT);
}
s32 Item802927F0::v14(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdShooterEnter();
}
s32 Item802927F0::v15(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdShooterLeave();
}

char * Item8029279C::v0() {
  return CmdShoveMessageId();
}
char * Item8029279C::v1() {
  return CmdShoveLabel();
}
char * Item8029279C::v2() {
  return CmdShoveHelp();
}
s32 Item8029279C::v6() {
  return CmdShoveState();
}
s32 Item8029279C::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdShovePick();
}

char * Item80292748::v0() {
  return CmdSmiteMessageId();
}
char * Item80292748::v1() {
  return CmdSmiteLabel();
}
char * Item80292748::v2() {
  return CmdSmiteHelp();
}
s32 Item80292748::v5() {
  return CmdSmiteIcon();
}
s32 Item80292748::v6() {
  return CmdSmiteState();
}
s32 Item80292748::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdSmitePick();
}

char * Item802926F4::v0() {
  return CmdRescueMessageId();
}
char * Item802926F4::v1() {
  return CmdRescueLabel();
}
char * Item802926F4::v2() {
  return CmdRescueHelp();
}
s32 Item802926F4::v5() {
  return CmdRescueIcon();
}
s32 Item802926F4::v6() {
  return CmdRescueState();
}
s32 Item802926F4::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdRescuePick();
}

char * Item802926A0::v0() {
  return CmdDropMessageId();
}
char * Item802926A0::v1() {
  return CmdDropLabel();
}
char * Item802926A0::v2() {
  return CmdDropHelp();
}
s32 Item802926A0::v5() {
  return CmdDropIcon();
}
s32 Item802926A0::v6() {
  return CmdDropState();
}
s32 Item802926A0::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdDropPick();
}

char * Item8029264C::v0() {
  return CmdStaffMessageId();
}
char * Item8029264C::v1() {
  return CmdStaffLabel();
}
char * Item8029264C::v2() {
  return CmdStaffHelp();
}
s32 Item8029264C::v5() {
  return CmdStaffIcon();
}
s32 Item8029264C::v6() {
  return CmdStaffState();
}
s32 Item8029264C::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdStaffPick();
}

char * Item802925F8::v1() {
  return CmdGiveLabel();
}
char * Item802925F8::v2() {
  return CmdGiveHelp();
}
s32 Item802925F8::v5() {
  return CmdGiveIcon();
}
s32 Item802925F8::v6() {
  return CmdGiveState();
}
s32 Item802925F8::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdGivePick();
}

char * Item802925A4::v1() {
  return CmdTakeLabel();
}
char * Item802925A4::v2() {
  return CmdTakeHelp();
}
s32 Item802925A4::v5() {
  return CmdTakeIcon();
}
s32 Item802925A4::v6() {
  return CmdTakeState();
}
s32 Item802925A4::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdTakePick();
}

char * Item80292550::v1() {
  return CmdVisitLabel();
}
char * Item80292550::v2() {
  return CmdVisitHelp();
}
s32 Item80292550::v6() {
  return CmdVisitState();
}
s32 Item80292550::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdVisitPick();
}

char * Item80292490::v1() {
  return CmdDoorLabel();
}
char * Item80292490::v2() {
  return CmdDoorHelp();
}
s32 Item80292490::v6() {
  return CmdOpenState(this);
}
s32 Item80292490::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdOpenPick(this, CTL, ENT);
}
char * Item80292490::v19() {
  return CmdDoorGreyText();
}
s32 Item80292490::v20() {
  return CmdDoorMind();
}
ItemKind Item80292490::v21() {
  ItemKind R;
  CmdDoorOpens(&R.f);
  return R;
}

char * Item8029243C::v1() {
  return CmdEscapeLabel();
}
char * Item8029243C::v2() {
  return CmdEscapeHelp();
}
s32 Item8029243C::v6() {
  return CmdEscapeState();
}
s32 Item8029243C::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdEscapePick(this, process_of(CTL));
}

char * Item802923E8::v1() {
  return CmdStealLabel();
}
char * Item802923E8::v2() {
  return CmdStealHelp();
}
s32 Item802923E8::v6() {
  return CmdStealState();
}
s32 Item802923E8::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdStealPick();
}

char * Item80292394::v1() {
  return CmdReinforceLabel();
}
char * Item80292394::v2() {
  return CmdReinforceHelp();
}
s32 Item80292394::v6() {
  return CmdReinforceState();
}
s32 Item80292394::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdReinforcePick(this, process_of(CTL));
}

char * Item80292340::v1() {
  return CmdOrderLabel();
}
char * Item80292340::v2() {
  return CmdOrderHelp();
}
s32 Item80292340::v6() {
  return CmdOrderState();
}
s32 Item80292340::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdOrderPick(this, process_of(CTL));
}
void Item80292340::v18(MenuItemProc *ENT) {
  CmdOrderColour();
}

char * Item802922EC::v1() {
  return CmdDemandLabel();
}
char * Item802922EC::v2() {
  return CmdDemandHelp();
}
s32 Item802922EC::v6() {
  return CmdDemandState();
}
s32 Item802922EC::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdDemandPick(this, process_of(CTL));
}
void Item802922EC::v18(MenuItemProc *ENT) {
  CmdDemandColour();
}

char * Item80292298::v1() {
  return CmdTradeLabel();
}
char * Item80292298::v2() {
  return CmdTradeHelp();
}
s32 Item80292298::v6() {
  return CmdTradeState();
}
s32 Item80292298::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdTradePick();
}

char * Item80292244::v1() {
  return CmdChantLabel();
}
char * Item80292244::v2() {
  return CmdChantHelp();
}
s32 Item80292244::v6() {
  return CmdChantState();
}
s32 Item80292244::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdChantPick();
}

char * Item802921F0::v1() {
  return CmdBoonLabel();
}
char * Item802921F0::v2() {
  return CmdBoonHelp();
}
s32 Item802921F0::v6() {
  return CmdBoonState();
}
s32 Item802921F0::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdBoonPick();
}

char * Item8029219C::v1() {
  return CmdBlessingLabel();
}
char * Item8029219C::v2() {
  return CmdBlessingHelp();
}
s32 Item8029219C::v6() {
  return CmdBlessingState();
}
s32 Item8029219C::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdBlessingPick();
}

char * Item80292148::v1() {
  return CmdRoarLabel();
}
char * Item80292148::v2() {
  return CmdRoarHelp();
}
s32 Item80292148::v6() {
  return CmdRoarState();
}
s32 Item80292148::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdRoarPick(this, process_of(CTL), ENT);
}

char * Item802920F4::v1() {
  return CmdVortexLabel();
}
char * Item802920F4::v2() {
  return CmdVortexHelp();
}
s32 Item802920F4::v6() {
  return CmdVortexState();
}
s32 Item802920F4::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdVortexPick(this, process_of(CTL), ENT);
}
s32 Item802920F4::v14(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdVortexEnter();
}
s32 Item802920F4::v15(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdVortexLeave();
}

char * Item802920A0::v1() {
  return CmdPushRockLabel();
}
char * Item802920A0::v2() {
  return CmdPushRockHelp();
}
s32 Item802920A0::v6() {
  return CmdPushRockState();
}
s32 Item802920A0::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CmdPushRockPick();
}

char * Item802924F0::v1() {
  return CmdChestLabel();
}
char * Item802924F0::v2() {
  return CmdChestHelp();
}
char * Item802924F0::v19() {
  return CmdChestGreyText();
}
s32 Item802924F0::v20() {
  return CmdChestMind();
}
ItemKind Item802924F0::v21() {
  ItemKind R;
  CmdChestOpens(&R.f);
  return R;
}

char * Item80291BEC::v1() {
  return ItemDropYesLabel();
}
s32 Item80291BEC::v7(Item8028E4B4 *SELF, u8 INDEX) {
  return ItemDropYesState();
}
void Item80291BEC::v8(MenuProc *CTL, MenuItemProc *ENT) {
  DialogAnswerDraw(this, CTL, ENT);
}
s32 Item80291BEC::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return ItemDropYesPick(this, process_of(CTL));
}

char * Item80291B98::v1() {
  return ItemDropNoLabel();
}
s32 Item80291B98::v7(Item8028E4B4 *SELF, u8 INDEX) {
  return ItemDropNoState();
}
void Item80291B98::v8(MenuProc *CTL, MenuItemProc *ENT) {
  DialogAnswerDraw(this, CTL, ENT);
}
s32 Item80291B98::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return ItemDropNoPick();
}

char * Item80291AB8::v1() {
  return AskYesLabel();
}
s32 Item80291AB8::v7(Item8028E4B4 *SELF, u8 INDEX) {
  return AskYesState();
}
void Item80291AB8::v8(MenuProc *CTL, MenuItemProc *ENT) {
  DialogAnswerDraw(this, CTL, ENT);
}
s32 Item80291AB8::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return AskYesPick();
}

char * Item80291A64::v1() {
  return CommandAskNoLabel();
}
s32 Item80291A64::v7(Item8028E4B4 *SELF, u8 INDEX) {
  return CommandAskNoState();
}
void Item80291A64::v8(MenuProc *CTL, MenuItemProc *ENT) {
  DialogAnswerDraw(this, CTL, ENT);
}
s32 Item80291A64::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return CommandAskNoPick();
}

char * Item80291A10::v1() {
  return FullBagAskNoLabel();
}
s32 Item80291A10::v7(Item8028E4B4 *SELF, u8 INDEX) {
  return FullBagAskNoState();
}
void Item80291A10::v8(MenuProc *CTL, MenuItemProc *ENT) {
  DialogAnswerDraw(this, CTL, ENT);
}
s32 Item80291A10::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return FullBagAskNoPick();
}

char * Item80291E38::v1() {
  return ItemUseLabel();
}
char * Item80291E38::v2() {
  return ItemUseHelp();
}
s32 Item80291E38::v6() {
  return ItemUseState();
}
s32 Item80291E38::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return ItemUsePick(this, process_of(CTL), ENT);
}

char * Item80291DE4::v1() {
  return ItemEquipLabel();
}
char * Item80291DE4::v2() {
  return ItemEquipHelp();
}
s32 Item80291DE4::v6() {
  return ItemEquipState();
}
s32 Item80291DE4::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return ItemEquipPick(this, CTL, ENT);
}

char * Item80291D90::v1() {
  return ItemUnequipLabel();
}
char * Item80291D90::v2() {
  return ItemUnequipHelp();
}
s32 Item80291D90::v6() {
  return ItemUnequipState();
}
s32 Item80291D90::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return ItemUnequipPick(this, CTL, ENT);
}

char * Item80291D3C::v1() {
  return CmdTradeLabel();
}
char * Item80291D3C::v2() {
  return CmdTradeHelp();
}
s32 Item80291D3C::v6() {
  return ItemTradeState();
}
s32 Item80291D3C::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return ItemTradePick(this, process_of(CTL), ENT);
}

char * Item80291CE8::v1() {
  return ItemDropLabel();
}
char * Item80291CE8::v2() {
  return ItemDropHelp();
}
s32 Item80291CE8::v6() {
  return ItemDropState();
}
s32 Item80291CE8::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return ItemDropPick(this, process_of(CTL), ENT);
}
