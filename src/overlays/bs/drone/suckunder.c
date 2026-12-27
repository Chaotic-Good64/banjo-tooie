#include "bs/drone/suckunder.h"

void ml_vec3f_assign_value(f32[3], f32, f32, f32);

void bsdronesuckunder_setVelocity(s32 arg0) {
    u8 pad_stack[8];
    s32 sp1C;

    ml_vec3f_assign_value(&sp1C, 0, -333.3333f, 0);
    baphysics_set_velocity(arg0, &sp1C);
}

void bsdronesuckunder_stopTracking(s32 arg0)
{
    func_800961A0(arg0,0);
}

void _batimer_set(s32, s32, f32);

void bsdronesuckunder_enter(s32 arg0) {
    s32 sp2C;
    s32 sp28;

    _badata_getBittenAnim(arg0, &sp28, &sp2C);
    baanim_playForDuration_loopSmooth(arg0, sp28, sp2C);
    player_setUpdateTypes(arg0, 1, 1, 3, 8);
    _batimer_set(arg0, 0xA, 0.3f);
    func_800961A0(arg0, 1);
    bsdronesuckunder_setVelocity(arg0);
}


void bsdronesuckunder_handleInterrupt(s32 arg0) {
    s32 temp_v0;

    temp_v0 = bs_getInterruptType();
    if ((temp_v0 == 0x26) || (temp_v0 == 0x51) || (temp_v0 == 0x52) || (temp_v0 == 0x6A)) {
        bainterrupt_applyDefaultReaction(arg0);
        return;
    }
    bainterrupt_handleInterrupt(arg0);
}

s32 _batimer_decrement(s32, s32);
f32 _batimer_get(s32, s32);

void bsdronesuckunder_update(s32 arg0) {
    _batimer_decrement(arg0, 0xA);
    if (_batimer_get(arg0, 0xA) != 0.0f) {
        bsdronesuckunder_setVelocity(arg0);
    } else {
        baphysics_set_velocity(arg0, 0);
    }
}
