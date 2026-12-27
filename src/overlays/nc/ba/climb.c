#include "nc/ba/climb.h"

s32 ncbaclimb_getStructSize() 
{
    return 0x4;
}

void ncbaclimb_getCameraFocus(PlayerState* arg0, f32* arg1)
{
    bacamera_getFocusPosition(arg0,arg1);
}

void ncbaclimb_getPlayerFocusPosition(PlayerState* arg0, f32* arg1)
{
    bacamera_getFocusPosition(arg0,arg1);
}

void bacamera_setSpringStrength(PlayerState *, f32, f32);
void bacamera_setYawLimitTracking(PlayerState *, f32);

void ncbaclimb_init(PlayerState *self) {
    bacamera_setSpringStrength(self, 4.0f, 8.0f);
    bacamera_setFocusMode(self, 0x2);
    bacamera_setYawLimitMode(self, 0);
    bacamera_setYawLimitTracking(self, 0.0f);
}

void ncbaclimb_end(s32 arg0) 
{
}
s32 func_80110840(PlayerState *);
PlayerState *character_getPlayerState(s32);
s32 player_getClimbType(PlayerState *);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
f32 ml_vec3f_magnitude(f32 *);
void ml_getPitchYawFromVector(f32 *, f32 *);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
s32 bacamera_setNearestZoomLevel(PlayerState *);
f32 bacamera_updateCollisionAvoidance(PlayerState *, s32, s32);
f32 bacamera_clampFocusDistance(PlayerState *, f32);
f32 bacamera_clampYaw(PlayerState *, f32);
f32 bacamera_clampRotation(PlayerState *, f32);
void bacamera_setYawLimits(PlayerState *, f32, f32);
void bacamera_setRotationLimits(PlayerState *, s32, f32, f32);
void ml_getOffsetFromRotation(f32 *, f32 *, f32);
f32 bacamera_getCharacterYaw(PlayerState *);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);

void ncbaclimb_update(PlayerState *self) {
    f32 focus[3];
    f32 offset[3];
    f32 position[3];
    f32 rotation[3];
    f32 distance;
    f32 angles[2];
    f32 yaw;
    s32 onPole;

    onPole = player_getClimbType(character_getPlayerState(func_80110840(self))) == 2;
    if (!onPole) {
        bacamera_updateCollisionAvoidance(self, 1, 0);
    }
    ncbaclimb_getPlayerFocusPosition(self, focus);
    bacamera_getPosition(self, position);
    ml_getdiff_vec3f(offset, position, focus);
    distance = ml_vec3f_magnitude(offset);
    ml_getPitchYawFromVector(offset, angles);
    distance = bacamera_clampFocusDistance(self, distance);
    angles[0] = bacamera_clampYaw(self, angles[0]);
    angles[1] = bacamera_clampRotation(self, angles[1]);
    bacamera_setYawLimits(self, -60.0f, 60.0f);
    angles[0] = bacamera_clampYaw(self, angles[0]);
    if (onPole) {
        yaw = ml_balancedNormalizeAngle_diff_f(bacamera_getCharacterYaw(self), 180.0f);
        bacamera_setRotationLimits(self, 5, yaw - 45.0f, yaw + 45.0f);
        angles[1] = bacamera_clampRotation(self, angles[1]);
    }
    ml_getOffsetFromRotation(offset, angles, distance);
    ml_vec3f_sum(position, focus, offset);
    if (bacamera_updateOffsetSpringFollow(self, position) && (bacamera_isCollisionStable(self) || bacamera_isBeyondFocusDistance(self, focus)) && bacamera_followCharacterFocus(self)) {
        bacamera_setNearestZoomLevel(self);
    }
    ncbaclimb_getCameraFocus(self, focus);
    bacamera_getLookRotation(self, rotation, focus);
    bacamera_setRotation(self, rotation);
}
