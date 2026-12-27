#include "nc/ba/suck.h"

void ncbasuck_getCameraFocus(PlayerState* arg0, f32* arg1)
{
    bacamera_getFocusPosition(arg0,arg1);
}

void ncbasuck_getPlayerFocusPosition(PlayerState* arg0, f32* arg1)
{
    bacamera_getFocusPosition(arg0,arg1);
}

void bacamera_setYawLimitTracking(void *, f32);
void bacamera_setSpringStrength(PlayerState *, f32, f32);

void ncbasuck_init(PlayerState *self) {
    bacamera_setSpringStrength(self, 4.0f, 8.0f);
    bacamera_setFocusMode(self, 1);
    bacamera_setYawLimitMode(self, 0);
    bacamera_setYawLimitTracking(self, 0.0f);
}

void ncbasuck_end(s32 arg0) 
{
}

s32 func_80110840(PlayerState *);
PlayerState *character_getPlayerState(s32);
s32 player_isModelYawOverrideEnabled(PlayerState *);
f32 player_getModelYawOverride(PlayerState *);
s32 func_80800094_ncbasuck(PlayerState *self) {
    return player_isModelYawOverrideEnabled(character_getPlayerState(func_80110840(self)));
}


f32 func_808000C4_ncbasuck(PlayerState *self) {
    return player_getModelYawOverride(character_getPlayerState(func_80110840(self)));
}

void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
f32 ml_vec3f_magnitude(f32*);
void ml_getPitchYawFromVector(f32*, f32*);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
s32 bacamera_setNearestZoomLevel(PlayerState*);
void bacamera_updateCollisionAvoidance(PlayerState *, s32, s32);
f32 bacamera_clampFocusDistance(PlayerState *, f32);
f32 bacamera_clampYaw(PlayerState *, f32);
f32 bacamera_clampRotation(PlayerState *, f32);
void bacamera_setYawLimits(PlayerState *, f32, f32);
void bacamera_setRotationLimits(PlayerState *, s32, f32, f32);
void ml_getOffsetFromRotation(f32 *, f32 *, f32);

void ncbasuck_update(PlayerState *self) {
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    f32 sp38[3];
    f32 distance;
    f32 angles[2];
    f32 temp_f0;
    s32 sp24;

    sp24 = func_80800094_ncbasuck(self);
    ncbasuck_getPlayerFocusPosition(self, sp5C);
    bacamera_getPosition(self, sp44);
    ml_getdiff_vec3f(sp50, sp44, sp5C);
    distance = ml_vec3f_magnitude(sp50);
    ml_getPitchYawFromVector(sp50, angles);
    if (sp24 == 0) {
        bacamera_updateCollisionAvoidance(self, 1, 0);
    }
    distance = bacamera_clampFocusDistance(self, distance);
    angles[0] = bacamera_clampYaw(self, angles[0]);
    angles[1] = bacamera_clampRotation(self, angles[1]);
    bacamera_setYawLimits(self, -60.0f, 60.0f);
    angles[0] = bacamera_clampYaw(self, angles[0]);
    if (sp24 != 0) {
        temp_f0 = func_808000C4_ncbasuck(self);
        bacamera_setRotationLimits(self, 5, temp_f0 - 45.0f, temp_f0 + 45.0f);
        angles[1] = bacamera_clampRotation(self, angles[1]);
    }
    ml_getOffsetFromRotation(sp50, angles, distance);
    ml_vec3f_sum(sp44, sp5C, sp50);
    if (bacamera_updateOffsetSpringFollow(self, sp44) && (bacamera_isCollisionStable(self) || bacamera_isBeyondFocusDistance(self, sp5C)) && bacamera_followCharacterFocus(self)) {
        bacamera_setNearestZoomLevel(self);
    }
    ncbasuck_getCameraFocus(self, sp5C);
    bacamera_getLookRotation(self, sp38, sp5C);
    bacamera_setRotation(self, sp38);
}
