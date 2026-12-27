#include "nc/ba/string.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    u8 unk8;
} Struct_ncbastring_50;

typedef struct {
    s32 unk0;
} Struct_ncbastring_5C;

typedef struct {
    u8 pad0[0x50];
    Struct_ncbastring_50 *unk50;
    u8 pad54[8];
    Struct_ncbastring_5C *unk5C;
} Struct_ncbastring_arg0;

void bacamera_getPosition(PlayerState *, f32 *);
void bacamera_setSpringStrength(PlayerState *, f32, f32);
void bacamera_setYawLimitTracking(PlayerState *, f32);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
f32 ml_vec3f_magnitude(f32 *);
f32 ml_vec3f_distance(f32 *, f32 *);
void ml_getPitchYawFromVector(f32 *, f32 *);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
s32 bacamera_setNearestZoomLevel(PlayerState *);
f32 bacamera_updateCollisionAvoidance(PlayerState *, s32, s32);
f32 bacamera_clampFocusDistance(PlayerState *, f32);
f32 bacamera_clampYaw(PlayerState *, f32);
f32 bacamera_clampRotation(PlayerState *, f32);
void bacamera_getFocusDistanceBounds(PlayerState *, f32 *, f32 *);
void ml_getOffsetFromRotation(f32 *, f32 *, f32);
f32 _ncbawaypoint_updatePosition(PlayerState *, f32 *, f32 *);

void ncbastring_getFocusPosition(PlayerState* arg0, f32* arg1);
void ncbastring_getCharacterFocus(PlayerState* arg0, f32* arg1);

s32 ncbastring_getStructSize() 
{
    return 0xC;
}

void ncbastring_getFocusPosition(PlayerState* arg0, f32* arg1)
{
    bacamera_getFocusPosition(arg0,arg1);
}

void ncbastring_initCamera(PlayerState *arg0) {
    bacamera_setSpringStrength(arg0, 4.0f, 8.0f);
    bacamera_setFocusMode(arg0, 1);
    bacamera_setYawLimitMode(arg0, 1);
    bacamera_setYawLimitTracking(arg0, 5.0f);
}

void ncbastring_entrypoint_2(s32 arg0) 
{
}

void ncbastring_getCharacterFocus(PlayerState* arg0, f32* arg1)
{
    bacamera_getCharacterFocus(arg0, arg1);
}

void ncbastring_updateCamera(PlayerState *self) {
    f32 focus[3];
    f32 offset[3];
    f32 position[3];
    f32 rotation[3];
    f32 newDistance;
    f32 extra;
    f32 distance;
    f32 angles[2];
    f32 minDistance;
    f32 maxDistance;

    ncbastring_getCharacterFocus(self, focus);
    bacamera_getPosition(self, position);
    if (((Struct_ncbastring_arg0 *)self)->unk5C->unk0) {
        extra = _ncbawaypoint_updatePosition(self, focus, position);
    } else {
        extra = 0.0f;
    }
    ml_getdiff_vec3f(offset, position, focus);
    distance = ml_vec3f_magnitude(offset) + extra;
    ml_getPitchYawFromVector(offset, angles);
    if (extra == 0.0f) {
        bacamera_updateCollisionAvoidance(self, 1, 0);
    }
    newDistance = bacamera_clampFocusDistance(self, distance);
    angles[0] = bacamera_clampYaw(self, angles[0]);
    angles[1] = bacamera_clampRotation(self, angles[1]);
    newDistance -= extra;
    ml_getOffsetFromRotation(offset, angles, newDistance);
    ml_vec3f_sum(position, focus, offset);
    if (bacamera_updateOffsetSpringFollow(self, position)) {
        if (!bacamera_isCollisionStable(self)) {
            bacamera_getFocusDistanceBounds(self, &minDistance, &maxDistance);
            bacamera_getPosition(self, position);
            newDistance = ml_vec3f_distance(position, focus);
            if (maxDistance * 1.5f < distance && maxDistance * 1.5f < newDistance && bacamera_followCharacterFocus(self)) {
                bacamera_setNearestZoomLevel(self);
            }
        } else if (bacamera_followCharacterFocus(self)) {
            bacamera_setNearestZoomLevel(self);
        }
    }
    ncbastring_getFocusPosition(self, focus);
    bacamera_getLookRotation(self, rotation, focus);
    bacamera_setRotation(self, rotation);
}

void ncbastring_updateFocusDistance(PlayerState *self) {
    f32 focus[3];
    f32 position[3];
    f32 offset[3];
    f32 minDistance;
    f32 maxDistance;

    ncbastring_getCharacterFocus(self, focus);
    bacamera_getPosition(self, position);
    ml_getdiff_vec3f(offset, position, focus);
    ((Struct_ncbastring_arg0 *)self)->unk50->unk0 = ((Struct_ncbastring_arg0 *)self)->unk50->unk4 = ml_vec3f_magnitude(offset);
    bacamera_getFocusDistanceBounds(self, &minDistance, &maxDistance);
    if (((Struct_ncbastring_arg0 *)self)->unk50->unk0 < minDistance) {
        ((Struct_ncbastring_arg0 *)self)->unk50->unk8 = TRUE;
        ((Struct_ncbastring_arg0 *)self)->unk50->unk4 = maxDistance;
    } else if (maxDistance < ((Struct_ncbastring_arg0 *)self)->unk50->unk4) {
        ((Struct_ncbastring_arg0 *)self)->unk50->unk8 = TRUE;
        ((Struct_ncbastring_arg0 *)self)->unk50->unk0 = minDistance;
    } else {
        ((Struct_ncbastring_arg0 *)self)->unk50->unk8 = FALSE;
    }
}
