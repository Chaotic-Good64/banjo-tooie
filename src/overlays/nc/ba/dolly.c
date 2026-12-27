#include "common.h"

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18;
    f32 unk1C;
    u8 unk20;
    u8 unk21;
    f32 unk24;
    f32 unk28;
} Struct_ncbadolly_1C;

typedef struct {
    u8 pad0[0x1C];
    Struct_ncbadolly_1C *unk1C;
} Struct_ncbadolly_arg0;

s32 cadbmgr_setCurrentNode(s32);
void _cadbfunc_getPosition(f32 *);
void _cadbfunc_getFocusTarget(f32 *);
void _cadbfunc_getSpringStrength(f32 *, f32 *);
void _cadbfunc_entrypoint_8(f32 *, f32 *);
void _cadbfunc_getMinDistance(f32 *);
void _cadbfunc_getMaxDistance(f32 *);
void _cadbfunc_getFlag(s32, s32 *);
void bacamera_setSpringStrength(void *, f32, f32);
void bacamera_setFocusTarget(void *, f32 *, f32);
f32 ml_vec2f_magnitude(f32 *);
void ml_vec3f_getVectorOfMagnitude(f32[3], f32[3], f32);
void bacamera_getPosition(Struct_ncbadolly_arg0 *, f32 *);
void bacamera_updateSpringFollow(Struct_ncbadolly_arg0 *, f32 *);
void bacamera_updateOffsetCollision(Struct_ncbadolly_arg0 *);
void bacamera_getLookRotation(Struct_ncbadolly_arg0 *, f32 *, f32 *);
void bacamera_setRotation(Struct_ncbadolly_arg0 *, f32 *);

s32 ncbadolly_getStructSize() 
{
    return 0x2C;
}

void ncbadolly_init(void *arg0) {
    (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x1C))) + 0x21)) = 1;
    bacamera_setFocusMode(arg0, 1);
}

void ncbadolly_end(s32 arg0) 
{
}

void ncbadolly_update(Struct_ncbadolly_arg0 *self) {
    f32 sp64[3];
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp40[3];
    Struct_ncbadolly_1C *dolly;
    f32 sp30[3];
    f32 dist;
    f32 mag;

    if (self->unk1C->unk21) {
        return;
    }
    bacamera_getFocusPosition(self, sp64);
    bacamera_getPosition(self, sp58);
    ml_getdiff_vec3f(sp30, sp58, sp64);
    sp30[1] = 0.0f;
    dist = ml_vec2f_magnitude(sp30);
    dolly = self->unk1C;
    if (dist < dolly->unk1C) {
        dist = dolly->unk1C;
    }
    if (dolly->unk18 < dist) {
        dist = dolly->unk18;
    }
    ml_getdiff_vec3f(sp40, dolly->unk0, sp64);
    sp40[1] = 0.0f;
    mag = ml_vec2f_magnitude(sp40);
    if (mag < dist) {
        dist = mag;
    }
    ml_vec3f_getVectorOfMagnitude(sp30, sp40, dist);
    ml_vec3f_add(sp30, sp64);
    sp30[1] = self->unk1C->unk0[1];
    bacamera_updateSpringFollow(self, sp30);
    if (self->unk1C->unk20) {
        bacamera_updateOffsetCollision(self);
    }
    bacamera_getFocusPosition(self, sp64);
    bacamera_getLookRotation(self, sp4C, sp64);
    bacamera_setRotation(self, sp4C);
}

void ncbadolly_loadSettings(Struct_ncbadolly_arg0 *self, s32 arg1) {
    f32 sp2C;
    f32 sp28;
    s32 sp24;

    cadbmgr_setCurrentNode(arg1);
    _cadbfunc_getFlag(1, &sp24);
    self->unk1C->unk20 = sp24;
    _cadbfunc_getFocusTarget(self->unk1C->unkC);
    _cadbfunc_getPosition(self->unk1C->unk0);
    _cadbfunc_getSpringStrength(&sp2C, &sp28);
    bacamera_setSpringStrength(self, sp2C, sp28);
    _cadbfunc_entrypoint_8(&sp2C, &sp28);
    self->unk1C->unk24 = sp2C;
    self->unk1C->unk28 = sp28;
    _cadbfunc_getMinDistance(&self->unk1C->unk1C);
    _cadbfunc_getMaxDistance(&self->unk1C->unk18);
    self->unk1C->unk21 = 0;
    bacamera_setFocusTarget(self, self->unk1C->unkC, 150.0f);
}
