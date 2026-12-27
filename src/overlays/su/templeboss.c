#include "common.h"

#include "gameflags.h"

s32 func_800F4BE4(s32);
u32 character_getActiveIndex(void);
s32 map_getCurrent(void);
s32 flag_getValue(s32 index);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
f32 ml_vec3f_distance_sq(f32 a[3], f32 b[3]);
s32 collectable_isCollected(s32, s32);
void flag_setValue(s32 index, s32 set);
s16 *_gccubesearch_findByActorIdAtPosition(s32, s32, f32 *);

void sutempleboss_findExit(s16 *arg0, s32 *arg1, s32 *arg2) {
    s32 sp44;
    s32 sp40;
    s32 pad;
    f32 sp30[3];
    f32 sp24[3];
    f32 sp20;

    if (!func_800F4BE4(character_getActiveIndex())) {
        *arg1 = *arg2 = 0;
        return;
    }
    switch (map_getCurrent()) {
        case 0x177:
            *arg1 = 0x178;
            if (flag_getValue(FLAG3_9D2_UNK)) {
                *arg2 = 2;
            } else {
                *arg2 = 1;
            }
            break;
        case 0x17A:
            *arg1 = 0x178;
            if (flag_getValue(FLAG3_9D2_UNK)) {
                *arg2 = 1;
            } else {
                *arg2 = 2;
            }
            break;
        case 0x178:
            ml_vec3s_to_vec3f(sp30, arg0);
            ml_vec3s_to_vec3f(sp24, _gccubesearch_findByActorIdAtPosition(1, 0, sp30));
            sp20 = ml_vec3f_distance_sq(sp30, sp24);
            ml_vec3s_to_vec3f(sp24, _gccubesearch_findByActorIdAtPosition(2, 0, sp30));
            sp40 = (sp20 < ml_vec3f_distance_sq(sp30, sp24)) ? 0 : 1;
            if (collectable_isCollected(2, 1)) {
                sp44 = flag_getValue(FLAG3_9D2_UNK) ? sp40 ^ 1 : sp40;
            } else {
                sp44 = 0;
                flag_setValue(FLAG3_9D2_UNK, sp40);
            }
            if (sp44) {
                *arg1 = 0x17A;
            } else {
                *arg1 = 0x177;
            }
            *arg2 = 1;
            break;
    }
}
