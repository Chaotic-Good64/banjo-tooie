#include "common.h"

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chfactoryworkerwear_Anim;

typedef struct {
    f32 unk0;
    f32 unk4[3];
    f32 unk10[3];
    f32 unk1C;
    f32 unk20;
} Struct_chfactoryworkerwear_C;

void *actor_getAdditionalMem(Actor *, u32);
void ml_vec3f_interpolate(f32 *, f32 *, f32 *, f32);
f32 ml_mapNormal_f(f32, f32, f32);
f32 time_getDelta(void);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
f32 func_80013970(f32);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
void actor_setDrawListBit(Actor *, s32);
void actor_setModelKeepAnimCtrl(Actor *, s32, u16);
f32 ml_normalizeAngle_f(f32);
f32 event_getFloatArg(void);

void chfactoryworkerwear_setState(Actor *this, s32 arg1);
void chfactoryworkerwear_init(Actor *arg0);
void chfactoryworkerwear_free(s32 arg0);
void chfactoryworkerwear_update(Actor *this);
void chfactoryworkerwear_updateState(Actor *this, s32 arg1);
void chfactoryworkerwear_setEventPosition(Actor *arg0);
void chfactoryworkerwear_setEventSpinSpeed(Actor *arg0);
s32 chfactoryworkerwear_eventHandler(Actor *actor, ActorEventId event, s32 arg2);

Struct_chfactoryworkerwear_Anim D_80800410_chfactoryworkerwear[5] = {
    { 0.0f, 0, 0 },
    { 0.4f, 0x35D, 1 },
    { 0.4f, 0x2A0, 1 },
    { 0.6f, 0x2A1, 1 },
    { 0.4f, 0x2A0, 1 },
};

ActorData D_80800438_chfactoryworkerwear = {
    /*0x0*/ 0x27E,
    /*0x2*/ 0x239,
    /*0x4*/ 0x83D,
    /*0x6*/ 1,
    /*0x8*/ D_80800410_chfactoryworkerwear,
    /*0xC*/ chfactoryworkerwear_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x120,
    /*0x28*/ chfactoryworkerwear_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x28,
    /*0x32*/ 0,
    /*0x34*/ chfactoryworkerwear_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2412,
    /*0x40*/ chfactoryworkerwear_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800480_chfactoryworkerwear[12] = {
    0x001D09EA, 0x00150033, 0x0080000E, 0x0032003C, 0x00270000, 0x00C80000, 0x00FA0024, 0x00230023,
    0x0025000A, 0x000A002B, 0x004C004C, 0x00000000,
};

ActorData* chfactoryworkerwear_getActorData()
{
    return &D_80800438_chfactoryworkerwear;
}

void chfactoryworkerwear_setState(Actor *this, s32 arg1) {
    Struct_chfactoryworkerwear_C *mem = actor_getAdditionalMem(this, 0);

    switch (arg1) {
        case 2:
            mem->unk0 = *(f32 *)((u8 *)this + 0x38);
            ml_vec3f_copy(mem->unk4, this->position);
            actor_setDrawListBit(this, 1);
            break;
        case 3:
            ml_vec3f_copy(this->position, mem->unk10);
            *(f32 *)((u8 *)this + 0x48) = ml_normalizeAngle_f(*(f32 *)((u8 *)this + 0x48) + 180.0f);
            *(f32 *)((u8 *)this + 0x38) = 1.0f;
            break;
        case 4:
            *(f32 *)((u8 *)this + 0x4C) = 0.0f;
            *(f32 *)((u8 *)this + 0x38) = 0.4f;
            actor_setModelKeepAnimCtrl(this, 0x83C, *(u16 *)((u8 *)this->marker + 0x16));
            break;
    }
    func_80102424(this, arg1);
}

void chfactoryworkerwear_init(Actor *arg0) {
    *((u8 *)actor_getAdditionalMem(arg0, 0) + 0x24) = 0;
}

void chfactoryworkerwear_free(s32 arg0) 
{
}

void chfactoryworkerwear_update(Actor *this) {
    Struct_chfactoryworkerwear_C *mem = actor_getAdditionalMem(this, 0);

    switch (this->unk70_10) {
        case 1:
            break;
        case 2:
            ml_vec3f_interpolate(this->position, mem->unk4, mem->unk10, mem->unk1C);
            this->scale = ml_mapNormal_f(mem->unk1C, mem->unk0, 0.4f);
            break;
        case 3:
            this->rotation[2] += mem->unk20 * time_getDelta();
            break;
        case 4:
            particleEmitter_spawnFromCommands(this->position, NULL, 1.0f, 5, D_80800480_chfactoryworkerwear);
            ml_vec3f_interpolate(this->position, mem->unk4, mem->unk10, mem->unk1C);
            this->position[1] += func_80013970(mem->unk1C * 180.0f) * 30.0f;
            this->scale = ml_mapNormal_f(mem->unk1C, mem->unk0, 0.4f);
            break;
    }
}

void chfactoryworkerwear_updateState(Actor *this, s32 arg1) {
    u8 *mem = actor_getAdditionalMem(this, 0);

    mem[0x24] = arg1;
    switch (arg1) {
        case 1:
            chfactoryworkerwear_setState(this, 2);
            break;
        case 2:
            chfactoryworkerwear_setState(this, 3);
            break;
        case 3:
            chfactoryworkerwear_setState(this, 4);
            break;
    }
}

void chfactoryworkerwear_setEventPosition(Actor *arg0) {
    u8 *mem = (u8 *)actor_getAdditionalMem(arg0, 0);
    event_getVector(mem + 0x10);
    *(f32 *)(mem + 0x1C) = event_getFloatArg();
}

void chfactoryworkerwear_setEventSpinSpeed(Actor *arg0) {
    Struct_chfactoryworkerwear_C *mem = actor_getAdditionalMem(arg0, 0);
    mem->unk20 = event_getFloatArg();
}

s32 chfactoryworkerwear_eventHandler(Actor *actor, ActorEventId event, s32 arg2) {
    s16 * eventArgs;
    s32 action;

    switch (event) {
        case 0x21:
            action = ((s16 *)&arg2)[0];
            switch (action) {
                case 1:
                    chfactoryworkerwear_updateState(actor, ((s16 *)&arg2)[1]);
                    break;
                case 2:
                    chfactoryworkerwear_setEventSpinSpeed(actor);
                    break;
                case 3:
                    chfactoryworkerwear_setEventPosition(actor);
                    break;
            }
            break;
        case 0x2C:
            actorMarker_mark_delete(actor->marker);
            break;
    }
    return 0;
}
