// resource file headers (models, animations, textures) as the loaders read them. private views named by function definitions:
// the pad arrays are bytes no code reads, the type names carry the address of the code that first needed them
#ifndef GAME_MODEL_RECORD_NAMES_H
#define GAME_MODEL_RECORD_NAMES_H
#include "game/gfx/texture_palette.h"
#include "game/model/skeleton_file.h"
#include "game/model/anim_file.h"
#include "game/model/model_record.h"
#include "game/rgba8.h"

// views of the .ga records in anim_file.h: the animation header, its texture header and a sub-table
typedef Anim8006387C AnimSet;
typedef Hdr_80061930 Anim_80068804;

#include "game/model/node_record.h"

// other names of the actor and of the records in model_record.h that units outside of GMaterial.c still use
typedef GNode Obj_80068804;
typedef GNode Obj__4_80068804;
typedef Mesh803755A4 Mesh_80068804;
typedef Mesh803755A4 Mesh__4;

#endif
