#include "common.h"
#include "gameflags.h"

s32 _chdoormake_openToOffset(s32, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(s32, f32);
void _chdoormake_entrypoint_6(s32, f32);
void _chdoormake_setPreset(s32, u32);

typedef struct {
    u8 pad0[0x72];
    u16 unk72;
} Struct_weldarboss_doors_arg0;

void _chdoor_update(Actor *);
void func_80105834(Actor *);
void chweldarbossdoors_actor341_draw(Struct_weldarboss_doors_arg0 *arg0, s32 arg1);
void chweldarbossdoors_actor341_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chweldarbossdoors_actor341_eventHandler(Actor *actor, ActorEventId event, s32 arg2);
void func_80101870(Actor *, GraphicsBuffers *);
void chweldarbossdoors_actor431_init(s32 arg0);
s32 _chdoor_eventHandler(Actor *, ActorEventId, s32);

ActorData D_80800270_chweldarbossdoors = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x341,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ _chdoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chweldarbossdoors_actor341_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x400,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chweldarbossdoors_actor341_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2412,
    /*0x40*/ chweldarbossdoors_actor341_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808002B8_chweldarbossdoors = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x431,
    /*0x4*/ 0x880,
    /*0x6*/ 4,
    /*0x8*/ NULL,
    /*0xC*/ _chdoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chweldarbossdoors_actor431_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2412,
    /*0x40*/ _chdoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData* chweldarbossdoors_actor341_getActorData()
{
    return &D_80800270_chweldarbossdoors;
}
ActorData* chweldarbossdoors_actor431_getActorData()
{
    return &D_808002B8_chweldarbossdoors;
}
void chweldarbossdoors_actor341_init(s32 arg0) {
    f32 angle;
    s32 welded;
    angle = ((Actor *)arg0)->rotation[1];
    welded = 0;
    if (((Actor *)arg0)->unk74_7 == 0x32) {
        welded = 1;
        angle += 180.0f;
    }
    _subaddiefade_setColorFromIndex(arg0);
    if (_chdoormake_openToOffset(arg0, angle + 90.0f, 0.0f, 750.0f, 0x102, -1) != 0) {
        _chdoormake_setMotionSpeed(arg0, 8.5f);
        _chdoormake_entrypoint_6(arg0, 1.0f);
        if (welded != 0) {
            _chdoormake_setPreset(arg0, 8);
        }
    }
}

s32 func_80103140(Actor *, u32, u16);
s32 chweldarbossdoors_actor341_eventHandler(Actor *actor, ActorEventId event, s32 arg2) {
    if (event == 0x95) {
        s32 state = actor->unk74_7 + 0x837;
        state &= 0xFFFF;
        func_80103140(actor, state, 0);
    }
    return _chdoor_eventHandler(actor, event, arg2);
}

void chweldarbossdoors_actor341_draw(Struct_weldarboss_doors_arg0 *arg0, s32 arg1) {
    s32 var_a1;

    if (((u32) arg0->unk72 >> 0xA) == 1) {
        var_a1 = 0;
    } else {
        var_a1 = 1;
    }
    modelRender_setAppendageVisibility(1, var_a1, arg0);
    func_80101870(arg0, arg1);
}

s32 _chdoormake_openToOffset(s32, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(s32, f32);
void _chdoormake_entrypoint_6(s32, f32);
void chweldarbossdoors_actor431_init(s32 arg0) {
    s32 var_a0;
    var_a0 = flag_getValue(FLAG_174_RETRY_BOSS_WELDAR) != 0;
    if (var_a0 != 0) {
        var_a0 = flag_getValue(FLAG_18C_UNK) == 0;
        if (var_a0 != 0) {
            var_a0 = character_includedInTransformMask(character_getActiveIndex(var_a0), 1) != 0;
        }
    }
    if ((var_a0 != 0) || (_glcutDll_isSpecialCutsceneActive(var_a0) != 0)) {
        func_80101FDC(arg0, 1);
    }
    if (_chdoormake_openToOffset(arg0, 0.0f, 90.0f, 350.0f, 2, -1) != 0) {
        _chdoormake_setMotionSpeed(arg0, 3.0f);
        _chdoormake_entrypoint_6(arg0, 0.15f);
        _chdoormake_setPreset(arg0, 4);
    }
}
