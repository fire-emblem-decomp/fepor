// the model object and draw list node that GShape.c is currently drawing. lbl_803755A0 is set to the object and
// lbl_803755A4 to the node by ShapeListDraw, ShapeGetMatrix reads both to build the node's matrix.
#ifndef GAME_SHAPE_CURRENT_H
#define GAME_SHAPE_CURRENT_H
// the node is a mesh node of the .gs model, Mesh803755A4
#include "game/model/model_record.h"

#include "game/model/node_record.h"
typedef GNode Obj803755A0;

extern Obj803755A0 *lbl_803755A0;
extern Mesh803755A4 *lbl_803755A4;

#endif
