#include "common.h"
#include "gameflags.h"

s32 chlavacolumns_setHeight(Actor *, f32);
void ml_vec3f_clear(f32 *);
void actor_updateMarkerTransform(Actor *);

void chlavacolumns_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chlavacolumns_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chlavacolumns_eventHandler(Actor *this, s32 arg1, s32 arg2);

u32 D_80800250_chlavacolumns[2] = { 0x001304AD, 0x00020000 };
s32 D_80800258_chlavacolumns[2] = { 0x001304C7, 0x00020000 };

ActorData D_80800260_chlavacolumns = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x27F,
    /*0x4*/ 0x95F,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chlavacolumns_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlavacolumns_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2E02,
    /*0x40*/ chlavacolumns_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chlavacolumns_init(Actor *actor) {
    chlavacolumns_setHeight(actor, -400.0f);
    ml_vec3f_clear(actor->position);
    actor->position[1] = -400.0f;
    actor_updateMarkerTransform(actor);
}

s32 chlavacolumns_setHeight(Actor *arg0, f32 arg1);

s32 chlavacolumns_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    if (arg1 == 0x95) {
        if (_glcutDll_isCutsceneActive(0x4E)) {
            this->unk64_16 = TRUE;
            this->position[1] = -400.0f;
            func_80103110(this, 1);
            func_80102FE8(this, 0);
            _subaddieDll_updateMarkerTransform(this);
            func_80101FDC(this, 2);
            chlavacolumns_setHeight(this, -400.0f);
            _capod_entrypoint_13(this->marker, NULL, 0x1A, 0x910);
        } else if (flag_getValue(FLAG_390_UNK)) {
            this->position[1] = 0.0f;
            func_80101FDC(this, 3);
            chlavacolumns_setHeight(this, 0.0f);
        } else {
            this->position[1] = -400.0f;
            chlavacolumns_setHeight(this, -400.0f);
        }
        actor_updateMarkerTransform(this);
        return 1;
    }
    return 0;
}

s32 _subaddieaudioloop_update(Actor*, f32*, u32, u32*);
void _subaddieaudioquick_playSound(Actor*, f32[3], s32*);
f32 time_getDelta(void);

void chlavacolumns_update(Actor *actor) {
    if (actor->unk70_10 == 2) {
        _subaddieaudioloop_update(actor, actor->position, 1, D_80800250_chlavacolumns);
        actor->position[1] += 100.0f * time_getDelta();
        if (actor->position[1] > 0.0f) {
            actor->position[1] = 0.0f;
            func_80101FDC(actor, 3);
            _subaddieaudioquick_playSound(actor, actor->position, D_80800258_chlavacolumns);
            func_80103110(actor, 0);
        }
    }
}

void func_800EDCB8(s32, f32);

s32 chlavacolumns_setHeight(Actor *arg0, f32 arg1) {
    s32 temp_v0;

    temp_v0 = _idworld_getWorldObject(0x190);
    if (temp_v0 != 0) {
        func_800EDCB8(temp_v0, arg1);
        return 1;
    }
    return 0;
}

ActorData* chlavacolumns_getActorData()
{
    return &D_80800260_chlavacolumns;
}
