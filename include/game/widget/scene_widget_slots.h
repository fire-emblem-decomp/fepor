#ifndef GAME_SCENE_WIDGET_SLOTS_H
#define GAME_SCENE_WIDGET_SLOTS_H

// the scene widget callbacks that battle_actor.c and battle_weapon.c store in their tables. the tables only take their addresses, as (void *)&NAME, so they are declared as byte arrays once here
PORT_C_BEGIN
extern char SceneWidgetMoveOn[];
extern char WidgetDrawIfShown[];
extern char ActorWidgetAdvance[];
extern char ActorWidgetPlace[];
PORT_C_END

#endif
