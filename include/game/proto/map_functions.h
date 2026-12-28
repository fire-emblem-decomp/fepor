// the functions of src/game/map that have a file of their own and are called from others (kept by tools/proto_regroup.py)
// the second part needs c++ mode, include this again after #pragma cplusplus on to get it
#ifndef INCLUDE_GAME_PROTO_MAP_FUNCTIONS_H
#define INCLUDE_GAME_PROTO_MAP_FUNCTIONS_H
#include "m2c/port.h"
#include "game/item/item_record.h"
#include "game/map/achievements_record.h"
#include "game/map/dispos_move.h"
#include "game/map/game_state.h"
#include "game/map/map_cloud_work.h"
#include "game/map/map_effect_work.h"
#include "game/map/map_grids.h"
#include "game/map/map_objects_list.h"
#include "game/map/map_record.h"
#include "game/map/mind_record.h"
#include "game/mtx.h"
#include "game/script/vm_record.h"
#include "game/system/database_tables.h"
#include "game/system/proc_record.h"
#include "game/system/proc_view.h"
#include "game/unit/unit_record.h"
#ifdef __cplusplus
extern "C" {
#endif
struct Tbl803754A4;
struct Proc802B0BB8;
void PathParse(s8 *PATH);
void MapUpdateThreat(Map802D49F8 *MAP);
void MapCloseBorder(Map802D49F8 *MAP);
void MapInitSides(Map802D49F8 *MAP);
void MapInitSize(Map802D49F8 *MAP);
void BMActionLoad(G802F99A8 *STATE, void *STREAM);
void BMActionSave(const G802F99A8 *STATE, sptr STREAM);
void *BMGetActor(void);
void CollectAdjacentArmy(void *UNIT);
void CollectChantTargets(Unit802BB9C4 *UNIT);
void CollectRoarTargets(void *UNIT);
void CollectAdjacentFriends(void *UNIT);
void CollectChests(Unit802BB9C4 *UNIT);
void CollectDoors(Unit802BB9C4 *UNIT);
void CollectRescueStaffTargets(void *UNIT, void *STAFF);
void CollectStatusStaffTargets(void *UNIT, void *STAFF);
void CollectRestTargets(void *UNIT, void *STAFF);
void CollectHealTargets(void *UNIT, void *STAFF);
void CollectStealTargets(Unit802BB9C4 *UNIT);
void CollectTalkTargets(void *UNIT);
void CollectTakeTargets(Unit802BB9C4 *UNIT);
void CollectGiveTargets(void *UNIT);
void CollectDropTiles(Unit802BB9C4 *UNIT);
void CollectRescueTargets(void *UNIT);
void CollectShoveTargets(Unit802BB9C4 *UNIT, s32 DISTANCE);
void CollectBreakTargets(Unit802BB9C4 *UNIT, void *WEAPON);
void CollectAttackTargets(Unit802BB9C4 *UNIT, void *WEAPON);
void CollectTradeTargets(Unit802BB9C4 *UNIT, s32 MODE);
void MapMarkFreeTilesAround(void *UNIT, s32 RANGE);
void MapRoofClose(void);
void MapRoofOpen(u8 DOORS_TOO, uptr PARENT);
void MapRoofKill(void);
void MapRoofResetHeights(void);
void MapRoofSetOpenHeights(void *PROC, u8 DOORS_TOO);
void MapSetCurrent(sptr MAP);
void MapFree(Obj8037554C *MAP);
Obj8037554C *MapInitRecord(s32 MODE);
u8 MapIsInBorder(void *OBJECT, s32 X, s32 Y);
void MapPlaySounds(void *OBJECT, char *NAME);
void MapSetLook(Obj8037554C *arg0);
void MapReadFlags(void *MAP);
void MapLoadFiles(Obj8037554C *arg0, char *arg1);
void MapRestoreEvents(Obj8037554C *MAP);
void *MapGetDispos(void *MAP);
void MapPictureInitTexture(void *MAP, void *TEXTURE);
void MapPictureDraw(Obj8037554C *MAP);
void MapPictureOpen(void *MAP, Proc802B0BB8 *PARENT, f32 X, f32 Y, f32 TILES_WIDE, f32 TILES_HIGH, f32 WIDTH, f32 HEIGHT);
void MapPictureProcKill(void *PROC);
void MapPictureProcDraw(void);
void MapPictureProcInit(u8 *PROC);
s32 MapPictureFindTile(void *MAP, s32 X, s32 Y, f32 *PLACE);
f32 MapPictureGetTileSize(void);
void MapPictureCopyFrame(void);
void MapPictureSetCamera(void);
void MapGetSlope(void *MAP, f32 X, f32 Y, Mtx MATRIX);
u8 MapIsUnderRoof(Obj8037554C *MAP, s32 X, s32 Y);
void MapUpdateHeights(Obj8037554C *HDR, u8 ARG1);
void MapUpdateSides(void *MAP, u8 CLOSE_EDGE);
void MapGridDraw(Obj8037554C *MAP);
void MapGridMake(Obj8037554C *MAP);
void MapReadLinks(void *MAP);
void MapSetFog(Obj8037554C *MAP);
void MapSetLight(Obj8037554C *MAP);
void MapReadBuildings(Obj8037554C *MAP, char *NAME);
void MapRemoveMaterialCallback(Obj8037554C *MAP, sptr NAME, sptr FUNCTION);
void *MapAddMaterialCallback(void *OBJECT, sptr NAME, sptr FUNCTION, s32 WANTED, s32 UNWANTED, s32 LAST);
s32 MapAddRoofParts(Obj8037554C *MAP, Ent8037554C *PART, Ent8037554C **LIST, s32 COUNT);
Ent8037554C *MapFindBuildingNear(Obj8037554C *MAP, s32 X, s32 Y, u32 WANTED, u32 UNWANTED);
Ent8037554C *MapGetBuilding(Obj8037554C *MAP, s32 X, s32 Y);
s32 BuildIsClosed(void *BUILDING);
u8 BuildIsOpen(void *BUILDING);
u8 BuildHasAnim(u8 *BUILDING);
char *TalkFileNameJoin(const char *FOLDER, const char *NAME, const char *SUFFIX);
void *BuildGetInfo(void *BUILDING);
#ifdef __MWERKS__
char *TerrainGetMessage(void *OBJECT);
#else
struct Tbl8037548C;
char *TerrainGetMessage(const struct Tbl8037548C *TERRAIN);
#endif
u8 TerrainFindByName(u8 *NAME);
void TerrainHashNames(void);
void MapWindowsHide(void);
void MapWindowsSlideOut(void);
void MapWindowsSlideIn(void);
void MapWindowsClose(void);
void MapViewClose(void);
void MapViewOpen(void);
s32 MapViewIsShown(void);
void MapViewHold(sptr ARG0);
void MapViewRelease(void *ARG0);
void *MapGetReinforcements(s32 WAVE);
u8 MindCanStopOn(s8 X, s8 Y);
void MindStartMove(void *PICKED);
Unit802BB9C4 *UnitGetNextReady(Unit802BB9C4 *AFTER);
s32 ClampChange(s32 VALUE, s32 MAX, s32 CHANGE);
Unit802BB9C4 *UnitAtCursor(void);
void UnitMarkVortexReach(Unit802BB9C4 *UNIT);
void UnitMarkStrikes(Unit802BB9C4 *UNIT);
void UnitMarkStrikesHere(Unit802BB9C4 *UNIT);
void UnitMeasureMap(void *RECORD);
void UnitMarkReach(Unit802BB9C4 *UNIT);
void StoneOpen(void *PARENT);
void PhaseBannerOpen(void *PARENT);
void MapMarkersEnd(void);
sptr UnitFindFreeTile(Unit802BB9C4 *UNIT, s8 *TILE_X, s8 *TILE_Y, u8 WALKS, s32 COUNT, Move801066E4 *TAKEN);
void *MapShooterWeapon(void *SHOOTER);
void MapObjectsMark(void);
void MapObjectsLoad(EvList80335B58 *LIST, void *SAVE);
void MapObjectsSave(EvList80335B58 *LIST, void *SAVE);
void MapObjectsPhaseNop(void *LIST);
void MapObjectAddRock(EvList80335B58 *LIST, s8 X, s8 Y, u8 DIRECTION, s32 ROUTE);
void MapObjectAddShooter(EvList80335B58 *LIST, s8 X, s8 Y, u8 FACING, ItemRec *ITEM);
s32 MapObjectsCount(void *LIST);
void MapObjectsClear(EvList80335B58 *LIST);
sptr MapObjectGetRockRoute(void *EVENT);
void MapWeatherRefresh(struct Proc802B0BB8 *PROCESS);
void MapCloudKill(WeatherTextureProc *PROC);
void SnowflakeInit(void *FLAKE);
#ifndef __MWERKS__
struct Stream8028E1BC;
void BMLoad(Glb8033A708 *STATE, struct Stream8028E1BC *STREAM);
#endif
void BMSave(Glb8033A708 *STATE, void *SAVE);
void BMAddReportExp(void *STATE, s32 EXP);
Unit802BB9C4 *BMGetMostWins(Glb8033A708 *STATE);
u8 ChapterBonusLevel(const struct Tbl803754A4 *CHAPTER);
void ChapterFreeFiles(void);
void MapLightKeepUnit(void *UNIT);
void MapLightSet(s32 PERCENT, s32 TICKS, sptr PARENT);
void CtrlInfoLetGo(void);
void CtrlInfoKeep(void);
void CtrlInfoShow(void);
void CtrlInfoSlideOut(void *ARG0);
void CtrlInfoSlideIn(void);
void CtrlInfoClose(void);
void CtrlInfoOpen(sptr PARENT);
void CtrlInfoKill(char *PROC);
void MapEffectsEndAll(void);
void OnagerStoneOpen(void *PARENT);
void MapEffectInit(MapEffectProc *PROC, sptr CALLBACK, const char *EFFECT);
s32 AchievementsGetTotal(Tbl80376504 *ACHIEVEMENTS);
s32 AchievementsGetSum(Tbl80376504 *ACHIEVEMENTS);
void AchievementsConstruct(void *ACHIEVEMENTS, s32 BONUS);
char *AchievementsGetText(const void *ACHIEVEMENTS, s32 INDEX);
u8 AchievementTest(VmFunc *EVENT);
void AchievementsCollect(void *ACHIEVEMENTS);
u8 BMGetChapter(const Glb8033A708 *STATE);
#ifdef __cplusplus
}
#endif
#endif

#if defined(__cplusplus) && !defined(INCLUDE_GAME_PROTO_MAP_FUNCTIONS_H_CPP)
#define INCLUDE_GAME_PROTO_MAP_FUNCTIONS_H_CPP
#include "game/map/visitor.h"
extern "C" {
void MapVisitReachedTiles(Visitor *VISITOR, s8 MIN_STEPS);
void MapVisitReachedUnits(Visitor *VISITOR, s8 MIN_STEPS);
void MapVisitTilesAround(Visitor *VISITOR, s8 X, s8 Y);
void MapVisitUnitsAround(Visitor *VISITOR, s32 TILE_X, s32 TILE_Y);
Ent8037554C *MapFindBuildingOfKind(Obj8037554C *MAP, uptr KIND);
}
#endif
