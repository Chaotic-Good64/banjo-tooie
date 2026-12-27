#include "nc/ba/dive.h"

s32 ncbadive_getStructSize() 
{
    return 0x10;
}


void ncbadive_init(void *arg0) {
    ml_vec3f_clear((*(void **)((s8 *)(arg0) + 0x18)));
    (*(f32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x18))) + 0xC)) = 0.0f;
    bacamera_setMoveSpeedLimits(arg0, 0x45834000, 0x46034000, 0xC6034000);
}


void ncbadive_end(s32 arg0) {
    bacamera_setMoveSpeedLimits(arg0, 0x44FA0000, 0x457A0000, 0xC57A0000);
}

void ncbadive_getFocusPosition(PlayerState* arg0, f32* arg1)
{
    bacamera_getFocusPosition(arg0,arg1);
}

f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
f32 time_getDelta(void);
f32 ml_vec3f_magnitude(f32 *);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
void ml_getScaledVec3f(f32[3], f32[3], f32);

void ncbadive_update(PlayerState *arg0) {
    f32 sp74[3];
    f32 sp68[3];
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    f32 sp38[3];
    f32 pad;
    f32 sp30;

    bacamera_getPosition(arg0, sp44);
    ncbadive_getFocusPosition(arg0, sp74);
    ml_getdiff_vec3f(sp5C, sp44, sp74);
    sp30 = ml_map_f((*(f32 **)((s8 *)arg0 + 0x18))[3], 0.2f, 0.5f, ml_vec3f_magnitude(sp5C), 300.0f);
    (*(f32 **)((s8 *)arg0 + 0x18))[3] += time_getDelta();
    ml_getScaledVec3f(sp50, *(f32 **)((s8 *)arg0 + 0x18), sp30);
    ml_getdiff_vec3f(sp68, sp74, sp50);
    if (bacamera_updateOffsetApproach(arg0, sp68) != 0) {
        bacamera_avoidCollision(arg0, 0);
    }
    ncbadive_getFocusPosition(arg0, sp74);
    bacamera_getLookRotation(arg0, sp38, sp74);
    bacamera_setRotation(arg0, sp38);
}

void ncbadive_entrypoint_4(u8 *arg0) {
    ml_vec3f_getNormalized(*(void **)(arg0 + 0x18));
}
