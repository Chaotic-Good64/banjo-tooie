#include "common.h"

extern Prop *B_80800300_sudeathmatch[40];
extern u8 B_808003A0_sudeathmatch[40];
extern s32 B_808003C8_sudeathmatch;

s32 character_getMaxCharacters();
s32 func_800F6438(u32);
void character_getCoords(s32, f32[3]);
s32 _gccubesearch_findPropsByActorId(s32, Prop **, s32);
f32 rand_f(void);
void _nodeprop_getPosition(Prop *, f32 *);
f32 ml_get_dist_sq_horiz_vec3f(f32 *, f32 *);
s32 _gspropctrl_getPosition(Prop *);
s32 _gspropctrl_entrypoint_12(Prop *);
f32 rand_fBounded(f32, f32);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);


s32 sudeathmatch_findSpawn(s32 player, f32 position[3], f32 rotation[3]) {
    s32 i;
    s32 otherCount;
    f32 others[8][3];
    s32 spawnCount;
    s32 pick;
    s32 index;
    f32 spawn[3];
    Prop *prop;
    s32 radius;
    s32 yaw;
    s32 unused;
    f32 offset[3];

    for (i = 0, otherCount = 0; i < character_getMaxCharacters(); i++) {
        if (i != player && func_800F6438(i)) {
            character_getCoords(i, others[otherCount++]);
        }
    }
    spawnCount = _gccubesearch_findPropsByActorId(0x2B7, B_80800300_sudeathmatch, 40);
    if (spawnCount == 0) {
        return 0;
    }
    for (i = 0; i < spawnCount; i++) {
        B_808003A0_sudeathmatch[i] = i;
    }
    B_808003A0_sudeathmatch[B_808003C8_sudeathmatch] = B_808003A0_sudeathmatch[--spawnCount];
    while (spawnCount > 0) {
        pick = rand_f() * (spawnCount - 0.5f);
        index = B_808003A0_sudeathmatch[pick];
        prop = B_80800300_sudeathmatch[index];
        _nodeprop_getPosition(prop, spawn);
        for (i = 0; i < otherCount; i++) {
            if (ml_get_dist_sq_horiz_vec3f(spawn, others[i]) < 160000.0f) {
                if (spawnCount >= 2) {
                    B_808003A0_sudeathmatch[pick] = B_808003A0_sudeathmatch[--spawnCount];
                } else {
                    i = otherCount;
                }
                break;
            }
        }
        if (i == otherCount) {
            radius = _gspropctrl_getPosition(prop);
            yaw = _gspropctrl_entrypoint_12(prop);
            offset[0] = rand_fBounded(-1.0f, 1.0f) * radius;
            offset[1] = 0.0f;
            offset[2] = rand_fBounded(-1.0f, 1.0f) * radius;
            ml_vec3f_sum(position, spawn, offset);
            rotation[0] = rotation[2] = 0.0f;
            rotation[1] = yaw;
            B_808003C8_sudeathmatch = index;
            return 1;
        }
    }
    return 0;
}
