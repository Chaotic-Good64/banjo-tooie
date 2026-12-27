#include "common.h"

f32 time_getDelta(void);
f32 mlAbsF(f32);
void _glglobalsettings_setScreenOffset(s32, s32);
void controller_getStick(s32, f32 *);

void chscreenadjust_update(Actor *arg0) {
    f32 sp28[2];
    f32 sp24;

    sp24 = time_getDelta();
    controller_getStick(0, sp28);
    if (mlAbsF(sp28[0]) > 0.05f) {
        arg0->actorDataf[0] += sp28[0] * sp24 * 64.0f;
    }
    if (arg0->actorDataf[0] < -32.0f) {
        arg0->actorDataf[0] = -32.0f;
    } else if (arg0->actorDataf[0] > 32.0f) {
        arg0->actorDataf[0] = 32.0f;
    }
    if (mlAbsF(sp28[1]) > 0.05f) {
        arg0->actorDataf[1] += sp28[1] * sp24 * -64.0f;
    }
    if (arg0->actorDataf[1] < -40.0f) {
        arg0->actorDataf[1] = -40.0f;
    } else if (arg0->actorDataf[1] > 24.0f) {
        arg0->actorDataf[1] = 24.0f;
    }
    _glglobalsettings_setScreenOffset(arg0->actorDataf[0], arg0->actorDataf[1]);
}


typedef struct {
    u8 pad0[0x18];
    f32 unk18;
    f32 unk1C;
} Struct_ch_screenadjust_arg0;

s32 chscreenadjust_eventHandler(Struct_ch_screenadjust_arg0 *arg0, s32 arg1, s32 arg2) {
    s32 sp1C;
    s32 sp18;

    if (arg1 == 0x95) {
        _glglobalsettings_getScreenOffset(&sp1C, &sp18, arg0);
        arg0->unk18 = (f32) sp1C;
        arg0->unk1C = (f32) sp18;
        return 1;
    }
    return 0;
}

void chscreenadjust_drawBorder(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    gfx_fillRect(arg0, arg1, arg2, arg5, arg6, arg7, arg8, arg9);
    gfx_fillRect(arg0, arg1, arg2, arg6, arg5, arg7, arg8, arg9);
    gfx_fillRect(arg0, arg3 - arg5, arg2, arg5, arg6, arg7, arg8, arg9);
    gfx_fillRect(arg0, arg3 - arg6, arg2, arg6, arg5, arg7, arg8, arg9);
    gfx_fillRect(arg0, arg1, arg4 - arg6, arg5, arg6, arg7, arg8, arg9);
    gfx_fillRect(arg0, arg1, arg4 - arg5, arg6, arg5, arg7, arg8, arg9);
    gfx_fillRect(arg0, arg3 - arg5, arg4 - arg6, arg5, arg6, arg7, arg8, arg9);
    gfx_fillRect(arg0, arg3 - arg6, arg4 - arg5, arg6, arg5, arg7, arg8, arg9);
}


void chscreenadjust_drawFrame(s32 arg0, s32 arg1) {
    chscreenadjust_drawBorder(arg1, 0, 0, 0x130, 0xE4, 0x40, 0xA, 0xFF, 0, 0);
    chscreenadjust_drawBorder(arg1, 0x20, 0x20, 0x110, 0xC4, 0x20, 5, 0xFF, 0, 0);
}

extern ActorData D_80800430_chscreenadjust;
ActorData* chscreenadjust_getActorData()
{
    return &D_80800430_chscreenadjust;
}
