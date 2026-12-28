#include "m2c/m2c_prelude.h"

struct Self__2;
void ChildWindowUpdate(struct Self__2 *SELF);

// the update slot of the slider, follows its parent
void SliderUpdate(struct Self__2 *SELF) {
    ChildWindowUpdate(SELF);
}
