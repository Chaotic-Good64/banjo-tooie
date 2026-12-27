#include "common.h"

s32 ncbafixpos_getStructSize() 
{
    return 0x1C;
}


void ncbafixpos_init(void *arg0) {
    (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x20))) + 0x1A)) = 1;
    bacamera_setFocusMode(arg0, 1);
}

void ncbafixpos_end(s32 arg0) 
{
}
f32 character_getGroundHeight(s32);                 /* extern */
f32 character_getWaterSurfaceHeight(s32);                             /* extern */
s32 character_isInSpecialState(s32);                             /* extern */
s32 func_80110840();                                /* extern */
f32 bacamera_getFocusHeight(s32);                             /* extern */

f32 ncbafixpos_getTargetHeight(s32 arg0) {
    s32 temp_v0;
    f32 var_f0;
    f32 sp18;

    temp_v0 = func_80110840(arg0);
    character_getGroundHeight(temp_v0);
    if (character_isInSpecialState(temp_v0) != 0) {
        var_f0 = character_getWaterSurfaceHeight(temp_v0);
    } else {
        var_f0 = character_getGroundHeight(temp_v0);
    }
    sp18 = var_f0;
    return bacamera_getFocusHeight(arg0) + var_f0;
}

void bacamera_getPosition(Actor *, f32 *);
void bacamera_updateSpringFollow(Actor *, f32 *);
void bacamera_updateOffsetCollision(Actor *);
void bacamera_getFocusPosition(Actor *, f32 *);
void bacamera_getLookRotation(Actor *, f32 *, f32 *);
void bacamera_setRotation(Actor *, f32 *);

void ncbafixpos_update(Actor *actor) {
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp28[3];

    if ((*(u8 **)((u8 *)actor + 0x20))[0x1A] != 0) {
        return;
    }
    bacamera_getPosition(actor, sp40);
    ml_vec3f_copy(sp28, *(f32 **)((u8 *)actor + 0x20) + 3);
    sp40[0] = **(f32 **)((u8 *)actor + 0x20);
    sp40[2] = *((f32 *)*(u8 **)((u8 *)actor + 0x20) + 2);
    if ((*(u8 **)((u8 *)actor + 0x20))[0x18] != 0) {
        sp40[1] = *((f32 *)*(u8 **)((u8 *)actor + 0x20) + 1);
    } else {
        sp40[1] = ncbafixpos_getTargetHeight((s32)actor);
    }
    bacamera_updateSpringFollow(actor, sp40);
    if ((*(u8 **)((u8 *)actor + 0x20))[0x19] != 0) {
        bacamera_updateOffsetCollision(actor);
    }
    bacamera_getFocusPosition(actor, sp4C);
    bacamera_getLookRotation(actor, sp34, sp4C);
    bacamera_setRotation(actor, sp34);
}

void _cadbfunc_getFocusTarget(f32 *);
void _cadbfunc_getSpringStrength(f32 *, f32 *);
void _cadbfunc_entrypoint_8(f32 *, f32 *);
s32 cadbmgr_setCurrentNode(s32);
void bacamera_setSpringStrength(Actor *, s32, s32);
void bacamera_setFocusTarget(Actor *, f32 *, f32);

void ncbafixpos_loadSettings(Actor *actor, s32 arg1) {
    s32 sp2C;
    s32 sp28;
    s32 value;

    cadbmgr_setCurrentNode(arg1);
    _cadbfunc_getFlag(2, &value);
    (*(u8 **)((u8 *)actor + 0x20))[0x18] = value;
    _cadbfunc_getFlag(1, &value);
    (*(u8 **)((u8 *)actor + 0x20))[0x19] = value;
    _cadbfunc_getFocusTarget((f32 *)(*(u8 **)((u8 *)actor + 0x20) + 0xC));
    _cadbfunc_getPosition((s32 *)*(u8 **)((u8 *)actor + 0x20));
    _cadbfunc_getSpringStrength((f32 *)&sp2C, (f32 *)&sp28);
    bacamera_setSpringStrength(actor, sp2C, sp28);
    _cadbfunc_entrypoint_8((f32 *)&sp2C, (f32 *)&sp28);
    (*(u8 **)((u8 *)actor + 0x20))[0x1A] = 0;
    bacamera_setFocusTarget(actor, (f32 *)(*(u8 **)((u8 *)actor + 0x20) + 0xC), 100.0f);
}
