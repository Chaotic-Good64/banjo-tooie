#include "common.h"

typedef struct {
    s32 frame;
    ActorMarker *nearest;
} Struct_suchase_A8;

extern Struct_suchase_A8 D_808001D0_suchase;
void suchase_findNearestActor(Struct_suchase_A8 *, f32 *);

s32 suchase_getNearestActor(void) {
    s32 frame = func_8001211C();
    f32 pos[3];

    if (frame != D_808001D0_suchase.frame) {
        player_getCachedCoords(pos);
        D_808001D0_suchase.nearest = NULL;
        D_808001D0_suchase.frame = frame;
        suchase_findNearestActor(&D_808001D0_suchase, pos);
    }
    return (s32)D_808001D0_suchase.nearest;
}

int suchase_isNearestActor(s32 *arg0) {
    s32 temp = suchase_getNearestActor();

    return temp == 0 || temp == *arg0;
}

f32 ml_vec3f_distance_sq(f32 a[3], f32 b[3]);

typedef struct {
    ActorMarker *marker;
    u8 pad4[4];
    u32 unk8;
} Struct_suchase_A8_prop;

s32 *cube_getNearbyCubesWithBoundary(f32[3]);
Struct_suchase_A8_prop *cube_getProps(s32);
Struct_suchase_A8_prop *cube_getPropsEnd(s32);

void suchase_findNearestActor(Struct_suchase_A8 *arg0, f32 pos[3]) {
    f32 bestDist = 1e10f;
    s32 *cubes;
    Struct_suchase_A8_prop *prop;
    Struct_suchase_A8_prop *end;
    ActorMarker *marker;
    Actor *actor;
    f32 dist;

    for (cubes = cube_getNearbyCubesWithBoundary(pos); *cubes != 0; cubes++) {
        prop = cube_getProps(*cubes);
        end = cube_getPropsEnd(*cubes);
        for (; prop < end; prop++) {
            if (prop->unk8 & 1) {
                marker = prop->marker;
                if (marker->unk18_16) {
                    actor = actorList_getFromMarker(marker);
                    if (!actor->unk64_29 && actor->unk64_30) {
                        dist = ml_vec3f_distance_sq(actor->position, pos);
                        if (dist < bestDist) {
                            arg0->nearest = marker;
                            bestDist = dist;
                        }
                    }
                }
            }
        }
    }
}
