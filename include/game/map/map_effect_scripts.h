#ifndef GAME_MAP_EFFECT_SCRIPTS_H
#define GAME_MAP_EFFECT_SCRIPTS_H

#include "game/system/proc_record.h"

// effects on the map (MapEffectProc), by the names in their first commands
PORT_C_BEGIN
extern ProcWord ItemFlashScript[14]; // E_ItemFlashFX
extern ProcWord ItemHealScript[29]; // E_ItemRecoverFX
extern ProcWord TorchScript[15]; // E_JackLightFX
extern ProcWord TorchStaffScript[24]; // E_TorchFX
extern ProcWord StaffHealScript[40]; // E_RodRecoverFX
extern ProcWord StaffFlashScript[30]; // E_RodFlashFX
extern ProcWord FortifyScript[26]; // E_ReserveFX
extern ProcWord SongScript[29]; // E_SongFX
extern ProcWord ChantTargetsScript[14]; // E_RoundChantFX
extern ProcWord RoarScript[19]; // E_SnarlFX
extern ProcWord WarpScript[25]; // E_WarpFX
extern ProcWord RoundEffectScript[37]; // E_RoundFX
extern ProcWord BallistaShotScript[57]; // E_Shooter
PORT_C_END

#endif
