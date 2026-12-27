#include "nc/ba/spiral.h"

s32 ncbaspiral_getStructSize() 
{
    return 0x10;
}

void ncbaspiral_getCameraFocus(PlayerState* arg0, f32* arg1)
{
    bacamera_getFocusPosition(arg0,arg1);
}

void func_80800028_ncbaspiral(PlayerState* arg0, f32* arg1)
{
    bacamera_getFocusPosition(arg0,arg1);
}

void bacamera_setSpringStrength(PlayerState *, f32, f32);
void bacamera_setFocusMode(PlayerState *, s32);
void bacamera_setYawLimitMode(PlayerState *, s32);
void bacamera_setYawLimitTracking(PlayerState *, f32);
void ncbaspiral_init(PlayerState *arg0) {
    bacamera_setSpringStrength(arg0, 4.0f, 8.0f);
    bacamera_setFocusMode(arg0, 1);
    bacamera_setYawLimitMode(arg0, 1);
    bacamera_setYawLimitTracking(arg0, 5.0f);
    ml_vec3f_clear(*(f32 **)((u8 *)arg0 + 0x48) + 1);
    **(s32 **)((u8 *)arg0 + 0x48) = -1;
}

void ncbaspiral_end(s32 arg0) 
{
}
typedef struct {
    s32 unk0;
    f32 unk4[3];
} Struct_ncbaspiral_48;

f32 bacamera_clampFocusDistance(PlayerState *, f32);
f32 bacamera_clampYaw(PlayerState *, f32);
void bacamera_setRotationLimits(PlayerState *, s32, f32, f32);
f32 bacamera_clampRotation(PlayerState *, f32);
void ml_getOffsetFromRotation(f32[3], f32[2], f32);
f32 ml_vec3f_magnitude(f32 *);
void ml_getPitchYawFromVector(f32 *, f32 *);
s32 ml_getYawBetweenIfDistinct(f32[3], f32[3], f32 *);

void ncbaspiral_update(PlayerState *self) {
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp2C;
    f32 sp24[2];
    f32 sp20;

    func_80800028_ncbaspiral(self, sp54);
    bacamera_getPosition(self, sp3C);
    ml_getdiff_vec3f(sp48, sp3C, sp54);
    sp2C = ml_vec3f_magnitude(sp48);
    ml_getPitchYawFromVector(sp48, sp24);
    sp2C = bacamera_clampFocusDistance(self, sp2C);
    sp24[0] = bacamera_clampYaw(self, sp24[0]);
    ml_getYawBetweenIfDistinct((*(Struct_ncbaspiral_48 **)&self->unk48)->unk4, sp54, &sp20);
    bacamera_setRotationLimits(self, 5, sp20 - 10.0f, sp20 + 10.0f);
    sp24[1] = bacamera_clampRotation(self, sp24[1]);
    ml_getOffsetFromRotation(sp48, sp24, sp2C);
    ml_vec3f_sum(sp3C, sp54, sp48);
    if (bacamera_updateOffsetSpringFollow(self, sp3C) && (bacamera_isCollisionStable(self) || bacamera_isBeyondFocusDistance(self, sp54)) && bacamera_followCharacterFocus(self)) {
        bacamera_setNearestZoomLevel(self);
    }
    ncbaspiral_getCameraFocus(self, sp54);
    bacamera_getLookRotation(self, sp30, sp54);
    bacamera_setRotation(self, sp30);
}

void ncbaspiral_setCenterPosition(u8 *arg0, f32 *arg1) {
    ml_vec3f_copy((f32 *)(*(u8 **)(arg0 + 0x48) + 4), arg1);
    **(s32 **)(arg0 + 0x48) = -1;
}

void ncbaspiral_loadNodeCenter(u8 *self, s32 arg1) {
    s32 index;
    s32 prop;
    f32 position[3];

    if (arg1 != **(s32 **)(self + 0x48)) {
        cadbmgr_setCurrentNode(arg1);
        _cadbfunc_entrypoint_24(&index);
        bacamera_getCharacterCoords(self, position);
        prop = _nodeprop_findByActorIdAndPosition_f32(index + 0x1D1, position);
        _nodeprop_getPosition(prop, (f32 *)(*(s32 **)(self + 0x48) + 1));
        **(s32 **)(self + 0x48) = arg1;
    }
}
