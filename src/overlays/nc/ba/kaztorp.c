#include "common.h"
#include "player.h"

void ncbakaztorp_end(s32 arg0) 
{
}
void bacamera_setMoveSpeedLimits(void *, f32, f32, f32);
void bacamera_setYawLimitTracking(void *, f32);
void bacamera_setSpringStrength(void *, f32, f32);

void ncbakaztorp_init(void *self) {
    bacamera_setMoveSpeedLimits(self, 2000.0f, 4000.0f, -4000.0f);
    bacamera_setSpringStrength(self, 4.0f, 8.0f);
    bacamera_setFocusMode(self, 1);
    bacamera_setYawLimitMode(self, 2);
    bacamera_setYawLimitTracking(self, 0.0f);
}

void bacamera_getFocusPosition(PlayerState *, f32 *);
void bacamera_getPosition(PlayerState *, f32 *);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
f32 ml_vec3f_magnitude(f32 *);
void ml_getPitchYawFromVector(f32 *, f32 *);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
f32 bacamera_updateCollisionAvoidance(PlayerState *, s32, s32);
f32 bacamera_clampFocusDistance(PlayerState *, f32);
f32 bacamera_clampYaw(PlayerState *, f32);
f32 bacamera_clampRotation(PlayerState *, f32);
void ml_getOffsetFromRotation(f32 *, f32 *, f32);
s32 func_80110840(PlayerState *);
PlayerState *character_getPlayerState(s32);
f32 bapitch_get(PlayerState *);
f32 yaw_get(PlayerState *);
f32 ml_balancedNormalizeAngle_f(f32);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);
f32 _bamovethrust_getThrustSpeed(PlayerState *);

void ncbakaztorp_update(PlayerState *self) {
    f32 focus[3];
    f32 offset[3];
    f32 position[3];
    f32 rotation[3];
    f32 distance;
    f32 angles[2];
    PlayerState *player;
    f32 cameraAngles[3];
    f32 pitch;
    f32 yaw;
    f32 speed;
    f32 scale;
    f32 pad;

    bacamera_getFocusPosition(self, focus);
    bacamera_getPosition(self, position);
    ml_getdiff_vec3f(offset, position, focus);
    distance = ml_vec3f_magnitude(offset);
    ml_getPitchYawFromVector(offset, angles);
    bacamera_updateCollisionAvoidance(self, 1, 1);
    distance = bacamera_clampFocusDistance(self, distance);
    player = character_getPlayerState(func_80110840(self));
    bacamera_getRotation(self, cameraAngles);
    speed = _bamovethrust_getThrustSpeed(player);
    pitch = ml_balancedNormalizeAngle_diff_f(180.0f, bapitch_get(player));
    yaw = ml_balancedNormalizeAngle_f(cameraAngles[1] - yaw_get(player) - 180.0f);
    if (yaw > 90.0f) {
        yaw = 180.0f - yaw;
    } else if (yaw < -90.0f) {
        yaw = -180.0f - yaw;
    }
    pitch = ml_balancedNormalizeAngle_f(cameraAngles[0] - pitch);
    if (pitch > 90.0f) {
        pitch = 180.0f - pitch;
    } else if (pitch < -90.0f) {
        pitch = -180.0f - pitch;
    }
    scale = speed / 225.0f * 0.4f;
    angles[0] -= scale * pitch;
    angles[1] -= scale * yaw;
    angles[0] = bacamera_clampYaw(self, angles[0]);
    angles[1] = bacamera_clampRotation(self, angles[1]);
    ml_getOffsetFromRotation(offset, angles, distance);
    ml_vec3f_sum(position, focus, offset);
    if (bacamera_updateOffsetApproach(self, position)) {
        bacamera_followCharacterFocus(self);
    }
    bacamera_getLookRotation(self, rotation, focus);
    bacamera_setRotation(self, rotation);
}
