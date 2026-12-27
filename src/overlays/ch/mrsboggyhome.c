#include "common.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x72];
    u16 unk72;
} Struct_chmrsboggyhome_actor;

void _suexpression_setGazeAngleLimits(void *, f32, f32);
void _suexpression_setGazeRange(void *, s32);
void *_suexpression_initActorData(Actor *, u32, s16);
void func_80102424(Actor *, s32);
s32 _sudeflect_updateCylinderCollisions(f32 *, f32, f32, f32, s32);
s32 _suexpression_get(Actor *);
void _suexpression_update(s32, ActorMarker *, s32);

void chmrsboggyhome_showDialog(Actor *arg0);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chmrsboggyhome_Anim;

void chmrsboggyhome_update(Actor *arg0);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chmrsboggyhome_free(Actor* arg0);
void chmrsboggyhome_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chmrsboggyhome_eventHandler(Actor *this, s32 arg1, s16 arg2);

s32 D_808001B0_chmrsboggyhome[8] = { 0x00000201, 0x12BB0100, 0x00000601, 0x12BC0200, 0x00000400, 0x12BB0100, 0xFFFEDFFF, 0x120B0300 };

Struct_chmrsboggyhome_Anim D_808001D0_chmrsboggyhome[4] = {
    { 0.0f, 0, 0 },
    { 2.1f, 0x3EE, 0 },
    { 2.1f, 0x3EE, 0 },
    { 2.1f, 0x3EE, 1 },
};

ActorData D_808001F0_chmrsboggyhome = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x430,
    /*0x4*/ 0x6B7,
    /*0x6*/ 1,
    /*0x8*/ D_808001D0_chmrsboggyhome,
    /*0xC*/ chmrsboggyhome_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.75f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x120,
    /*0x28*/ chmrsboggyhome_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chmrsboggyhome_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chmrsboggyhome_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800238_chmrsboggyhome[5] = { 0x008B0000, 0x0190003E, 0x0000000C, 0x063C0200, 0x00000000 };

ActorData* chmrsboggyhome_getActorData()
{
    return &D_808001F0_chmrsboggyhome;
}

void chmrsboggyhome_init(s32 arg0) {
    if (_glcutDll_isSpecialCutsceneActive() != 0) {
        func_80102424(arg0, 3);
        return;
    }
    if (flag_getValue(FLAG_1CD_UNK) == 0) {
        actor_mark_delete(arg0);
    }
}

void chmrsboggyhome_update(Actor *arg0) {
    _sudeflect_updateCylinderCollisions(arg0->position, 200.0f, 0.0f, 100.0f, 0xA);
    _suexpression_update(_suexpression_get(arg0), arg0->marker, 0);
    if ((u32)((Struct_chmrsboggyhome_actor *)arg0)->unk72 >> 10 == 1) {
        chmrsboggyhome_showDialog(arg0);
    }
}

void chmrsboggyhome_free(Actor* arg0) 
{
    _suexpression_free(arg0, 1);
}

s32 chmrsboggyhome_eventHandler(Actor *this, s32 arg1, s16 arg2) {
    switch (arg1) {
        case 0x2E:
            func_80102424(this, 1);
            break;
        case 0x95: {
            void *expression = _suexpression_initActorData(this, 1, 0x3E);

            _suexpression_setGazeAngleLimits(expression, 60.0f, 20.0f);
            _suexpression_setGazeRange(expression, 1000);
            break;
        }
        default:
            return 0;
    }
    return 1;
}

void chmrsboggyhome_showDialog(Actor *arg0) {
    _subaddiedialog_tryStartDialogSet(arg0, arg0->position, (s32)D_80800238_chmrsboggyhome, (s32)D_808001B0_chmrsboggyhome, 4);
}
