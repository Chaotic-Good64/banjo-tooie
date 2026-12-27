#include "common.h"
#include "gc/cubesearch.h"
#include "gs/propmarker.h"
#include "core2/1EC8070.h"

typedef struct {
    f32 position[3];
    s32 markerId;
    f32 value;
    f32 radius;
} Struct_subaddiemarker_Point;

extern Prop *B_808001E0_subaddiemarker[40];

s32 subaddiemarker_getPoints(Actor *actor, PropId propId, Struct_subaddiemarker_Point *points, s32 max) {
    s32 count = _gccubesearch_findPropsByActorId(propId, B_808001E0_subaddiemarker, 40);
    s32 i;
    for (i = 0; i < count; i++) {
        points->radius = _gspropmarker_getScale((s32 *)B_808001E0_subaddiemarker[i]);
        points->value = (f32)B_808001E0_subaddiemarker[i]->FlagOrRotation;
        points->markerId = B_808001E0_subaddiemarker[i]->unk6_7;
        ml_vec3s_to_vec3f(points->position, B_808001E0_subaddiemarker[i]->position);
        points++;
    }
    return count;
}

s32 subaddiemarker_findPoints(Actor *actor, PropId propId, s32 markerId, Struct_subaddiemarker_Point *points) {
    s32 count = _gccubesearch_findPropsByActorId(propId, B_808001E0_subaddiemarker, 40);
    s32 i;
    s32 found = 0;

    for (i = 0; i < count; i++) {
        if (B_808001E0_subaddiemarker[i]->unk6_7 == markerId) {
            points->radius = _gspropmarker_getScale((s32 *)B_808001E0_subaddiemarker[i]);
            points->value = (f32)B_808001E0_subaddiemarker[i]->FlagOrRotation;
            points->markerId = B_808001E0_subaddiemarker[i]->unk6_7;
            ml_vec3s_to_vec3f(points->position, B_808001E0_subaddiemarker[i]->position);
            points++;
            found++;
        }
    }
    return found;
}
