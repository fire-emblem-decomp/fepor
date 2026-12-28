#ifndef GAME_NODE_H
#define GAME_NODE_H

#include "game/model/node_record.h"

#ifndef __MWERKS__
PORT_C_ENTRY s32 port_gnode_find_joint(const GNode *NODE, const char *NAME);
struct Vec;
PORT_C_ENTRY u8 port_gnode_joint_position(const GNode *NODE, s32 INDEX, struct Vec *POSITION);
PORT_C_ENTRY void port_gnode_pose_matrix(const GNode *NODE, Mtx MATRIX);
PORT_C_ENTRY void port_gnode_prepare(GNode *NODE);
PORT_C_ENTRY void port_gnode_set_frame(GNode *NODE, f32 FRAME);
#endif

#endif
