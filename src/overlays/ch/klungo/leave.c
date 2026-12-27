#include "common.h"

s32 _glcutDll_isCutsceneActive(u32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void actor_mark_delete(Actor *);
void actor_setPathSpeed(Actor*, f32);

void chklungoleave_playFootstep(Actor *this);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chklungoleave_Anim;

void func_80102EC0(Actor *);
void chklungoleave_updatePath(s32 arg0);
void func_80101870(Actor *, GraphicsBuffers *);
void chklungoleave_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chklungoleave_eventHandler(Actor *this, s32 arg1, s16 arg2);

Struct_chklungoleave_Anim D_80800120_chklungoleave[2] = {
    { 0.0f, 0, 0 },
    { 0.7f, 0x264, 1 },
};

ActorData D_80800130_chklungoleave = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x323,
    /*0x4*/ 0x90D,
    /*0x6*/ 1,
    /*0x8*/ D_80800120_chklungoleave,
    /*0xC*/ func_80102EC0,
    /*0x10*/ chklungoleave_updatePath,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 2.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4,
    /*0x26*/ 0x100,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chklungoleave_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chklungoleave_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800178_chklungoleave[4] = { 0x00000000, 0x3F000000, 0xBF800000, 0x00000000 };

ActorData* chklungoleave_getActorData()
{
    return &D_80800130_chklungoleave;
}

void chklungoleave_init(s32 arg0) {
    actor_setPathSpeed(arg0, 300.0f);
    func_80105BAC(arg0);
}

void chklungoleave_updatePath(s32 arg0)
{
    func_80105834();
    chklungoleave_playFootstep(arg0);
}

s32 chklungoleave_eventHandler(Actor *this, s32 arg1, s16 arg2) {
    switch (arg1) {
        case 0x95:
            if (_glcutDll_isCutsceneActive(0x5B)) {
                _subaddiedialog_show(this->marker, 0x162E, 0x44, this->position, 0xAB);
                _capod_entrypoint_13(this->marker, NULL, 6, 0x2911);
            } else {
                actor_mark_delete(this);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chklungoleave_playFootstep(Actor *this) {
    actor_playFootstep(this, D_80800178_chklungoleave);
}
