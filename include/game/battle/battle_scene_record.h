#ifndef GAME_BATTLE_SCENE_RECORD_H
#define GAME_BATTLE_SCENE_RECORD_H

#include "game/battle/battle_record.h"
#include "game/widget/msl_vectors.h"
#include "game/battle/string_tree.h"
#include "game/widget/interp_record.h"

struct Actor8011848C;
struct Gauge8019A5DC;
struct Layout800E8D50;
struct Terrain80167050;

// the names behind these numbers are the game's own, from the tables BattleSceneDumpActions prints the actions with

// who strikes in an action
typedef enum SceneSide { SCENE_ATTACKER, SCENE_DEFENDER, SCENE_SUPPORT } SceneSide;

// how an action is shown
typedef enum SceneActionKind {
  ACTION_ATTACK,
  ACTION_CRITICAL,
  // a throw, or a shot with a bow
  ACTION_THROW,
  ACTION_CRITICAL_THROW,
  ACTION_MASTERY_THROW,
  ACTION_MAGIC,
  ACTION_CRITICAL_MAGIC,
  ACTION_MASTERY_MAGIC,
  // a strike that a skill of the striker takes part in
  ACTION_MASTERY,
  ACTION_BREATH,
  ACTION_CRITICAL_BREATH,
  // damage that a skill gives back to the striker
  ACTION_COUNTER,
  ACTION_END,
  // no strike, only skills to show
  ACTION_NONE
} SceneActionKind;

typedef enum SceneResult { RESULT_HIT, RESULT_CRITICAL, RESULT_MISS, RESULT_DEATH, RESULT_MASTERY } SceneResult;

// a skill to show, its place in the disc's SkillList. up to SHOW_POISON it is the skill's event less EV_FAIRNESS
typedef enum SceneSkill {
  SHOW_NONE = -1,
  SHOW_FAIRNESS,
  SHOW_AMBUSH,
  SHOW_STARTRICK,
  SHOW_SUNTRICK,
  SHOW_SUNMOON,
  SHOW_CONTINUATION,
  SHOW_GAMBLE,
  SHOW_BLAVE,
  SHOW_SNIPE,
  SHOW_ANGER,
  SHOW_MOONTRICK,
  SHOW_BRIGHTNESS,
  SHOW_ASSASSINATE,
  SHOW_RUMBLE,
  // these four and poison appear over the hp gauge
  SHOW_WEAPONDESTROY,
  SHOW_DEFENCE,
  SHOW_WINGSHIELD,
  SHOW_PRAY,
  SHOW_CHAOS,
  SHOW_IMPACT,
  SHOW_COUNTER,
  SHOW_DEVIL,
  SHOW_HEL,
  SHOW_RESIRE,
  SHOW_HERO,
  SHOW_POISON,
  // the other side's skills have no effect
  SHOW_NIHIL,
  // the second half of assassinate, on the target
  SHOW_ASSASSINATE_TARGET
} SceneSkill;

// whose skills state 6 shows, one of the striker's and one of the target's at a time with SHOW_BOTH
typedef enum SceneSkillTurn { SHOW_BOTH, SHOW_STRIKER, SHOW_TARGET, SHOW_STRIKER_ONLY } SceneSkillTurn;

// the camera animations a strike can use, by their place in CAMERAS. 8 to 11 are never given a name, so those moments keep the
// camera they have
typedef enum SceneCamera {
  // the camera picked in the debug camera editor
  CAMERA_EDIT,
  CAMERA_RUN,
  CAMERA_ATTACK,
  CAMERA_DEATH,
  CAMERA_CRITICAL,
  CAMERA_FATAL_CRITICAL,
  CAMERA_MAGIC,
  CAMERA_MAGIC_HIT,
  CAMERA_CRITICAL_MAGIC,
  CAMERA_CRITICAL_MAGIC_HIT,
  CAMERA_MASTERY_MAGIC,
  CAMERA_MASTERY_MAGIC_HIT,
  CAMERA_THROW_SPEAR,
  CAMERA_THROW_AXE,
  CAMERA_THROW_HIT,
  CAMERA_COUNT
} SceneCamera;

// the steps of BattleSceneRunState
typedef enum SceneState {
  STATE_BEGIN,
  STATE_WAIT_BEGIN,
  STATE_BOSS_TALK,
  STATE_AFTER_TALK,
  // takes the next action and picks the first state of its kind
  STATE_NEXT_ACTION,
  STATE_CHOOSE,
  // skills before or after a strike, then back to next
  STATE_SHOW_SKILL,
  STATE_SKILL_STARTS,
  STATE_SKILL_PLAYS,
  // a plain strike with a weapon in the hand
  STATE_ATTACK_RUN,
  STATE_ATTACK_RIDE,
  STATE_ATTACK_ARRIVE,
  STATE_ATTACK_STRIKE,
  STATE_ATTACK_HIT,
  STATE_CRITICAL_RUN,
  STATE_CRITICAL_ARRIVE,
  STATE_CRITICAL_STRIKE,
  STATE_CRITICAL_HIT,
  STATE_MASTERY_RUN,
  STATE_MASTERY_ARRIVE,
  STATE_MASTERY_STRIKE,
  STATE_MASTERY_HIT,
  // the same three from two tiles away, the blow travels as a wave
  STATE_WAVE_STRIKE,
  STATE_WAVE_STARTS,
  STATE_WAVE_HIT,
  STATE_THROW,
  STATE_THROW_LEAVES_HAND,
  STATE_THROW_HIT,
  STATE_THROW_END,
  STATE_MAGIC,
  STATE_MAGIC_STARTS,
  STATE_MAGIC_HIT,
  STATE_MAGIC_END,
  STATE_BREATH,
  STATE_BREATH_STARTS,
  STATE_BREATH_HIT,
  STATE_BREATH_END,
  STATE_COUNTER,
  STATE_COUNTER_HIT,
  STATE_COUNTER_END,
  STATE_DEATH_TALK,
  STATE_DEATH,
  STATE_DEATH_FALLS,
  STATE_DEATH_FADES,
  STATE_WAIT_EXP,
  STATE_EXP,
  STATE_UNUSED_2E,
  STATE_LEVEL_UP,
  STATE_AFTER_LEVEL_UP,
  // the class change scene starts here, the attacker is the old class and the defender the new one
  STATE_CLASS_CHANGE,
  STATE_CLASS_CHANGE_CAMERA,
  STATE_CLASS_CHANGE_EFFECT,
  STATE_CLASS_CHANGE_SWAP,
  STATE_CLASS_CHANGE_END,
  STATE_UNUSED_36,
  STATE_UNUSED_37,
  STATE_FADE_OUT,
  STATE_LEAVE,
  STATE_LEFT
} SceneState;

// one strike of the fight and what it shows, read from the battle log by BattleSceneReadLog
typedef struct SceneAction {
  Actor8011848C *STRIKER, *TARGET;
  void *TARGET_GAUGE, *STRIKER_GAUGE;
  // a SceneSide
  s32 SIDE;
  // the striker stands on the right
  u8 FROM_RIGHT;
  // a SceneActionKind
  s32 KIND;
  // a SceneResult
  s32 RESULT;
  s32 STRIKER_HP_CHANGE, TARGET_HP_CHANGE;
  // the same side made the strike before this one, or makes the next one
  s32 FOLLOWS, FOLLOWED;
  union {
    s32 SKILLS[8];
    struct { s32 STRIKER_SKILLS[4], TARGET_SKILLS[4]; };
  };
  s32 STRIKER_SKILL_COUNT;
  s32 TARGET_SKILL_COUNT;
} SceneAction;

typedef struct Vec__50 {
  u32 cap;
  u32 count;
  SceneAction *data;
} Vec__50;

// the battle scene, built by BattleSceneInit and moved on by BattleSceneRunState. attacker, defender and support are the sides
// of the battle, left and right the places on the screen, striker and target the parts in the current action
typedef struct BattleScene800CB1F4 {
  // zdbx.cmp, the packed layout files
  void *ARCHIVE;
  // battle.dbx, everything on the screen but the camera menu
  struct Layout800E8D50 *LAYOUT;
  // system.dbx, the debug camera menu
  struct Layout800E8D50 *SYSTEM_LAYOUT;
  // a SceneState
  s32 state;
  s32 timer;
  // the state that goes on after skills were shown, and how far the current one is
  s32 next, sub;
  u8 x1C;
  u8 pad1D[3];
  StrRaw ATTACKER_PID, DEFENDER_PID, SUPPORT_PID;
  // the model names of the persons
  StrRaw ATTACKER_MODEL, DEFENDER_MODEL, SUPPORT_MODEL;
  s32 ATTACKER_FACTION, DEFENDER_FACTION;
  // SID_IMMORTAL, the unit stays on the screen after its defeat
  u8 ATTACKER_IMMORTAL, DEFENDER_IMMORTAL, LOSER_IMMORTAL;
  u8 pad73;
  void *ATTACKER_ARCHIVE, *DEFENDER_ARCHIVE, *SUPPORT_ARCHIVE;
  struct Terrain80167050 *TERRAIN;
  Actor8011848C *ATTACKER, *DEFENDER, *SUPPORT;
  Actor8011848C *LEFT_ACTOR, *RIGHT_ACTOR, *THIRD_ACTOR;
  Actor8011848C *STRIKER, *TARGET;
  void *ATTACKER_GAUGE, *DEFENDER_GAUGE;
  struct Gauge8019A5DC *TARGET_GAUGE, *STRIKER_GAUGE;
  void *EXP_GAUGE;
  // the names of the camera animations, by SceneCamera
  StrRaw CAMERAS[15];
  u8 pad16C[0x174 - 0x16C];
  // the SIDE and FROM_RIGHT of the action, the camera animations take them
  s32 SIDE;
  u8 FROM_RIGHT;
  u8 pad179[3];
  // the step of BattleSceneFollowCamera
  s32 FOLLOW_STEP;
  s32 x180;
  u8 x184;
  // starts the fight again, nothing sets it
  u8 RESTART;
  // clears the flag 0x400 of the models, the debug battle editor calls it light
  u8 LIT;
  // the scene ends after this tick
  u8 FINISHED;
  f32 x188;
  // how far over the actors the camera looks
  f32 CAMERA_HEIGHT;
  f32 CAMERA_PITCH;
  // the debug camera editor: its text, itself, and whether the camera animations may run
  u8 CAMERA_TEXT, CAMERA_EDITOR, CAMERA_ANIMATED;
  u8 pad197;
  // the camera list BattleSceneLoadCameras read last
  StrRaw CAMERA_LIST;
  u8 PLATES_HIDDEN;
  // the actors stand still while a skill is shown
  u8 FROZEN;
  u8 pad1A6[2];
  // counts down from 1200 in every state, nothing reads it
  s32 STATE_TIME;
  // ticks until the name plates slide out, how far they are, their speed and what it loses each tick
  s32 PLATE_WAIT;
  f32 PLATE_OFFSET, PLATE_SPEED, PLATE_BRAKE;
  // lists from the disc: the effect of each skill, the terrain models and the skies
  VecStr800CA9F0 SKILL_EFFECTS, TERRAIN_NAMES, SKY_NAMES;
  // the models of persons and classes (jobList.dbx)
  StrTree800D6218 MODEL_NAMES;
  // the effects that appear over the gauge with this strike
  VecStr800CA9F0 GAUGE_EFFECTS;
  // the battle log, its position is the event that comes next
  Battle8033AEACLog *LOG;
  Vec__50 ACTIONS;
  s32 NEXT_ACTION;
  // the current action, the same members as in SceneAction
  s32 KIND;
  s32 FOLLOWS, FOLLOWED;
  s32 RESULT;
  s32 STRIKER_HP_CHANGE;
  s32 TARGET_HP_CHANGE;
  // tiles between the two sides
  s32 DISTANCE;
  s32 x22C;
  s32 EXP_GAINED;
  s32 STRIKER_SKILLS[4];
  s32 TARGET_SKILLS[4];
  // how many skills are left to show, and the next one of each side
  s32 STRIKER_SKILL_COUNT, TARGET_SKILL_COUNT;
  s32 SKILLS_SHOWN;
  s32 STRIKER_SKILL, TARGET_SKILL;
  // a SceneSkillTurn
  s32 SKILL_TURN;
  // the last effect plays to its end before the fight goes on
  s32 SKILL_IN_FULL;
  // the first strike comes from the right
  s32 FIRST_FROM_RIGHT;
  s32 ATTACKER_ON_RIGHT;
  // the camera stays at the side and keeps both units in view, a player option
  u8 SIDE_CAMERA;
  u8 pad279[3];
  // the map entities, put back at the end
  sptr MAP_ENTITIES;
  Interp800DF95C CAMERA_TARGET;
  Interp800DF95C CAMERA_DISTANCE;
  // the packed camera animations of the three models and of magic
  void *ATTACKER_CAMERAS, *DEFENDER_CAMERAS, *SUPPORT_CAMERAS, *MAGIC_CAMERAS;
} BattleScene800CB1F4;

#ifdef __MWERKS__
PORT_LAYOUT(BattleScene800CB1F4Offsets, sizeof(BattleScene800CB1F4) == 0x350 &&
  PORT_OFFSET(BattleScene800CB1F4, TARGET_GAUGE) == 0xAC &&
  PORT_OFFSET(BattleScene800CB1F4, GAUGE_EFFECTS) == 0x1F0 &&
  PORT_OFFSET(BattleScene800CB1F4, ACTIONS) == 0x200 &&
  PORT_OFFSET(BattleScene800CB1F4, MAP_ENTITIES) == 0x27C &&
  PORT_OFFSET(BattleScene800CB1F4, MAGIC_CAMERAS) == 0x34C)
#endif

#endif
