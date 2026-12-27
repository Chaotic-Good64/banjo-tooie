#include "nc/ba/jig.h"

s32 ncbajig_getStructSize() 
{
    return 0xC;
}

void ncbajig_getFocusPosition(PlayerState* arg0, f32* arg1)
{
    bacamera_getFocusPosition(arg0,arg1);
}

void ncbajig_getPlayerFocusPosition(PlayerState* arg0, f32* arg1)
{
    bacamera_getFocusPosition(arg0,arg1);
}

void bacamera_setSpringStrength(PlayerState *, f32, f32);
void bacamera_setYawLimitMode(PlayerState *, s32);
void bacamera_setYawLimitTracking(PlayerState *, f32);
void bacamera_setFocusMode(PlayerState *, s32);
void ncbajig_initCamera(PlayerState *arg0) {
    bacamera_setSpringStrength(arg0, 1.8f, 14.0f);
    *(f32 *)*(u32 *)((u8 *)arg0 + 0x2C) = 290.0f;
    *(f32 *)(*(u32 *)((u8 *)arg0 + 0x2C) + 4) = 12.0f;
    bacamera_setYawLimitMode(arg0, 0);
    bacamera_setYawLimitTracking(arg0, 5.0f);
    bacamera_setFocusMode(arg0, 5);
}

void ncbajig_entrypoint_2(s32 arg0) 
{
}
f32 ml_vec3f_magnitude(f32 *);
void ml_vec3f_sum(f32 *, f32 *, f32 *);
void ml_getOffsetFromRotation(f32 *, f32 *, f32);
void ml_getPitchYawFromVector(f32 *, f32 *);
void bacamera_getPosition(PlayerState *, f32 *);
void bacamera_setRotation(PlayerState *, f32 *);
void bacamera_getLookRotation(PlayerState *, f32 *, f32 *);
s32 bacamera_updateOffsetSpringFollow(PlayerState *, f32 *);
f32 bacamera_clampRotation(PlayerState *, f32);
s32 bacamera_isCollisionStable(PlayerState *);
s32 bacamera_followCharacterFocus(PlayerState *);
f32 bacamera_clampFocusDistance(PlayerState *, f32);
f32 bacamera_clampYaw(PlayerState *, f32);
void bacamera_setYawLimits(PlayerState *, f32, f32);

void ncbajig_updateCamera(PlayerState *self) {
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    f32 sp38[3];
    f32 sp34;
    f32 sp2C[2];
    f32 *temp_v0;

    ncbajig_getPlayerFocusPosition(self, sp5C);
    bacamera_getPosition(self, sp44);
    ml_getdiff_vec3f(sp50, sp44, sp5C);
    sp34 = ml_vec3f_magnitude(sp50);
    ml_getPitchYawFromVector(sp50, sp2C);
    sp34 = bacamera_clampFocusDistance(self, sp34);
    temp_v0 = (f32 *)self->unk2C;
    sp34 = (temp_v0[0] < sp34) ? temp_v0[0] : sp34;
    bacamera_setYawLimits(self, temp_v0[1], temp_v0[1]);
    sp2C[0] = bacamera_clampYaw(self, sp2C[0]);
    sp2C[1] = bacamera_clampRotation(self, sp2C[1]);
    ml_getOffsetFromRotation(sp50, sp2C, sp34);
    ml_vec3f_sum(sp44, sp5C, sp50);
    if (bacamera_updateOffsetSpringFollow(self, sp44) && bacamera_isCollisionStable(self) && bacamera_followCharacterFocus(self)) {
        bacamera_setNearestZoomLevel(self);
    }
    ncbajig_getFocusPosition(self, sp5C);
    bacamera_getLookRotation(self, sp38, sp5C);
    bacamera_setRotation(self, sp38);
}
