#ifndef INCLUDE_GAME_PROTO_COMMAND_MENU_H
#define INCLUDE_GAME_PROTO_COMMAND_MENU_H
#include "game/system/proc_record.h"
#include "game/menu/menu_work.h"
#include "game/menu/menu_item_work.h"

typedef struct MenuWindow80074FCC MenuWindow80074FCC;

PORT_C_BEGIN
void FullBagDraw(MenuWindow80074FCC *arg0, MenuProc *arg1);
s32 ItemMenuItemPick(struct Item80291C40 *MODEL, Proc802B0BB8 *MENU, MenuItemProc *ITEM);
s32 ItemEquipPick(struct Item80291DE4 *MODEL, MenuProc *MENU, MenuItemProc *ITEM);
#ifndef __MWERKS__
char *CmdTradeLabel(void);
char *CmdTradeHelp(void);
char *CmdPushRockLabel(void);
char *CmdPushRockHelp(void);
char *CmdVortexLabel(void);
char *CmdVortexHelp(void);
char *CmdRoarLabel(void);
char *CmdRoarHelp(void);
char *CmdChantLabel(void);
char *CmdChantHelp(void);
char *CmdDemandLabel(void);
char *CmdDemandHelp(void);
char *CmdOrderLabel(void);
char *CmdOrderHelp(void);
char *CmdReinforceLabel(void);
char *CmdReinforceHelp(void);
char *CmdStealLabel(void);
char *CmdStealHelp(void);
char *CmdEscapeLabel(void);
char *CmdEscapeHelp(void);
char *CmdDoorLabel(void);
char *CmdDoorHelp(void);
char *CmdDoorGreyText(void);
char *CmdChestGreyText(void);
char *CmdChestLabel(void);
char *CmdChestHelp(void);
char *CmdVisitLabel(void);
char *CmdVisitHelp(void);
char *CmdTakeLabel(void);
char *CmdTakeHelp(void);
char *CmdGiveLabel(void);
char *CmdGiveHelp(void);
char *CmdStaffLabel(void);
char *CmdStaffHelp(void);
char *CmdDropLabel(void);
char *CmdDropHelp(void);
char *CmdRescueLabel(void);
char *CmdRescueHelp(void);
char *CmdSmiteLabel(void);
char *CmdSmiteHelp(void);
char *CmdShoveLabel(void);
char *CmdShoveHelp(void);
char *CmdShooterLabel(void);
char *CmdShooterHelp(void);
char *CmdGambleLabel(void);
char *CmdGambleHelp(void);
char *CmdBreakLabel(void);
char *CmdBreakHelp(void);
char *CmdAttackLabel(void);
char *CmdAttackHelp(void);
char *CmdItemsLabel(void);
char *CmdItemsHelp(void);
char *CmdTalkLabel(void);
char *CmdTalkHelp(void);
char *CmdArriveLabel(void);
char *CmdArriveHelp(void);
char *CmdSeizeLabel(void);
char *CmdSeizeHelp(void);
char *CmdWaitLabel(void);
char *CmdWaitHelp(void);
#endif
PORT_C_END
#endif
