#include "nc/ba/pivot.h"

typedef struct {
    s32 count;
} Struct_ncbapivot_waypoints;

f32 camera_getStickTurnDelta(PlayerState *);
f32 _ncbawaypoint_updatePosition(PlayerState *, f32 *, f32 *);
void func_80111310(PlayerState *);
s32 bacamera_followCharacterFocus(PlayerState *);
s32 bacamera_isBeyondFocusDistance(PlayerState *, f32 *);
void func_8011607C(PlayerState *, s32);
f32 bacamera_updateCollisionAvoidance(PlayerState *, s32, s32);
void bacamera_getPosition(PlayerState *, f32 *);
void ml_vec3f_copy(f32 *, f32 *);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
f32 ml_vec3f_magnitude(f32 *);
void ml_getPitchYawFromVector(f32 *, f32 *);
f32 bacamera_clampFocusDistance(PlayerState *, f32);
f32 bacamera_clampYaw(PlayerState *, f32);
f32 bacamera_clampRotation(PlayerState *, f32);
void ml_getOffsetFromRotation(f32 *, f32 *, f32);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
s32 bacamera_updateOffsetApproach(PlayerState *, f32 *);
s32 bacamera_isCollisionStable(PlayerState *);
s32 bacamera_setNearestZoomLevel(PlayerState *);
void bacamera_getLookRotation(PlayerState *, f32 *, f32 *);
void bacamera_setRotation(PlayerState *, f32 *);
void bacamera_setMoveSpeedLimits(PlayerState *, f32, f32, f32);
void bacamera_setSpringStrength(PlayerState *, f32, f32);
void bacamera_setYawLimitTracking(PlayerState *, f32);

void ncbapivot_getCameraFocus(PlayerState* arg0, f32* arg1);

s32 ncbapivot_getStructSize() 
{
    return 0x4;
}

void ncbapivot_getCameraFocus(PlayerState* arg0, f32* arg1)
{
    bacamera_getFocusPosition(arg0,arg1);
}

void ncbapivot_init(PlayerState *arg0) {
    bacamera_setMoveSpeedLimits(arg0, 2000.0f, 4000.0f, -4000.0f);
    bacamera_setSpringStrength(arg0, 4.0f, 8.0f);
    bacamera_setFocusMode(arg0, 1);
    bacamera_setYawLimitMode(arg0, 1);
    bacamera_setYawLimitTracking(arg0, 5.0f);
}
/* Warning: struct ba_alarm_s is not defined (only forward-declared) */
/* Warning: struct ba_anim_s is not defined (only forward-declared) */
/* Warning: struct ba_attach_s is not defined (only forward-declared) */
/* Warning: struct ba_babykaz_s is not defined (only forward-declared) */
/* Warning: struct ba_backpack_s is not defined (only forward-declared) */
/* Warning: struct ba_bee_s is not defined (only forward-declared) */
/* Warning: struct ba_unknown_20_s is not defined (only forward-declared) */
/* Warning: struct ba_boost_s is not defined (only forward-declared) */
/* Warning: struct ba_bounce_s is not defined (only forward-declared) */
/* Warning: struct ba_buzz_s is not defined (only forward-declared) */
/* Warning: struct ba_state_timer_list_s is not defined (only forward-declared) */
/* Warning: struct ba_key_s is not defined (only forward-declared) */
/* Warning: struct ba_cough_s is not defined (only forward-declared) */
/* Warning: struct ba_flag_s is not defined (only forward-declared) */
/* Warning: struct ba_input_s is not defined (only forward-declared) */
/* Warning: struct ba_unknown_C0_s is not defined (only forward-declared) */
/* Warning: struct ba_roll_s is not defined (only forward-declared) */
/* Warning: struct ba_yaw_s is not defined (only forward-declared) */
/* Warning: struct bs_state_s is not defined (only forward-declared) */
/* Warning: struct ba_stick_s is not defined (only forward-declared) */
/* Warning: struct ba_timer_s is not defined (only forward-declared) */
/* Warning: struct ba_translate_s is not defined (only forward-declared) */
/* Warning: struct ba_van_s is not defined (only forward-declared) */
/* Warning: struct ba_wandglow_s is not defined (only forward-declared) */
/* Warning: struct ba_washer_s is not defined (only forward-declared) */
/* Warning: struct ba_wobble_s is not defined (only forward-declared) */

void ncbapivot_end(s32 arg0) 
{
}

void ncbapivot_update(PlayerState *arg0) {
    f32 position[3];
    f32 nextPosition[3];
    f32 step[3];
    f32 target[3];
    f32 distance;
    f32 extra;
    f32 length;
    f32 angles[2];
    f32 start[3];

    func_8011607C(arg0, 1);
    bacamera_updateCollisionAvoidance(arg0, 1, 0);
    ncbapivot_getCameraFocus(arg0, position);
    bacamera_getPosition(arg0, target);
    ml_vec3f_copy(start, position);
    if (((Struct_ncbapivot_waypoints *)arg0->dust)->count != 0) {
        extra = _ncbawaypoint_updatePosition(arg0, start, target);
    } else {
        extra = 0.0f;
    }
    ml_getdiff_vec3f(step, target, start);
    length = ml_vec3f_magnitude(step) + extra;
    ml_getPitchYawFromVector(step, angles);
    distance = bacamera_clampFocusDistance(arg0, length);
    angles[0] = bacamera_clampYaw(arg0, angles[0]);
    angles[1] = bacamera_clampRotation(arg0, angles[1]);
    angles[1] += camera_getStickTurnDelta(arg0);
    distance -= extra;
    ml_getOffsetFromRotation(step, angles, distance);
    ml_vec3f_sum(target, start, step);
    if (bacamera_updateOffsetApproach(arg0, target)) {
        if (bacamera_isCollisionStable(arg0)) {
            if (bacamera_followCharacterFocus(arg0)) {
                bacamera_setNearestZoomLevel(arg0);
            }
        } else if (bacamera_isBeyondFocusDistance(arg0, start) || bacamera_isBeyondFocusDistance(arg0, position)) {
            if (bacamera_followCharacterFocus(arg0)) {
                bacamera_setNearestZoomLevel(arg0);
            }
        }
    }
    bacamera_getLookRotation(arg0, nextPosition, position);
    bacamera_setRotation(arg0, nextPosition);
    if (extra != 0.0f) {
        func_80111310(arg0);
    }
}
