#include "common.h"

typedef struct {
    u32 unk0_16 : 16;
    u32 unk2 : 8;
    u32 unk3 : 8;
    s16 position[3];
    u32 unkA : 8;
    u32 padB_6 : 2;
    u32 unkB_5 : 1;
    u32 unkB_4 : 1;
    u32 padB_0 : 4;
} Struct_chfloater_prop;

typedef struct {
    f32 unk0[7];
} Struct_chfloater_Wave;

s32 _gccubesearch_findPropsInRange(s32 *, s32 *, Struct_chfloater_prop **, s32, s32);
s32 _gsproplookup_getModelId(Struct_chfloater_prop *);
void _mlwave_update(void *);
void _mlwave_randomizePhase(void *, f32, f32);
void *actor_getAdditionalMem(Actor *, u32);
f32 _mlwave_getWaveValue(void *, f32, f32);
f32 ml_normalizeAngle_f(f32);
void ml_vec3f_to_vec3i(s32 dst[3], f32 src[3]);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
void actor_setScale(Actor *, f32);
s32 func_80103140(Actor *, u32, u16);
void _mlwave_init(void *, f32, f32);
void actor_setDrawListBit(Actor *, s32);
s32 actor_updateGroundShadow(Actor*);

void chfloater_update(Actor *actor);
void func_80102EC0(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chfloater_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);

ActorData D_808002A0_chfloater = {
    /*0x0*/ 0x2AB,
    /*0x2*/ 0x349,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfloater_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x28A,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4804,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0x54,
    /*0x32*/ 0,
    /*0x34*/ chfloater_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x4412,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData* chfloater_getActorData()
{
    return &D_808002A0_chfloater;
}

void chfloater_update(Actor *actor) {
    Struct_chfloater_Wave *waves = actor_getAdditionalMem(actor, 0);

    _mlwave_update(&waves[0]);
    _mlwave_update(&waves[1]);
    _mlwave_update(&waves[2]);
    actor->rotation[2] = ml_normalizeAngle_f(actor->actorDataf[4] + _mlwave_getWaveValue(&waves[1], -7.5f, 7.5f));
    actor->rotation[0] = ml_normalizeAngle_f(actor->actorDataf[5] + _mlwave_getWaveValue(&waves[0], -3.0f, 3.0f));
    actor->position[1] = actor->actorDataf[6] + _mlwave_getWaveValue(&waves[2], -20.0f, 20.0f);
}

void chfloater_init(Actor *actor) {
    Struct_chfloater_Wave *waves = actor_getAdditionalMem(actor, 0);
    s32 sp48;
    Struct_chfloater_prop *found;
    s32 position[3];
    Struct_chfloater_prop *prop;

    ml_vec3f_to_vec3i(position, actor->position);
    if (_gccubesearch_findPropsInRange(position, &sp48, &found, 2, 500)) {
        prop = found;
        prop->unkB_5 = TRUE;
        prop->unkB_4 = FALSE;
        ml_vec3s_to_vec3f(actor->position, prop->position);
        actor->rotation[1] = ml_normalizeAngle_f(2.0f * prop->unk2);
        actor->rotation[0] = ml_normalizeAngle_f(2.0f * prop->unk3);
        actor->actorDataf[5] = actor->rotation[0];
        actor->actorDataf[4] = 0.0f;
        actor->actorDataf[6] = actor->position[1];
        actor_setScale(actor, prop->unkA * 0.01f);
        func_80103140(actor, (u16)_gsproplookup_getModelId(prop), 0);
        _mlwave_init(&waves[0], 100.0f, 30.0f);
        _mlwave_init(&waves[1], 100.0f, 20.0f);
        _mlwave_init(&waves[2], 100.0f, 20.0f);
        _mlwave_randomizePhase(&waves[0], 0.0f, 5.0f);
        _mlwave_randomizePhase(&waves[1], 5.0f, 10.0f);
        _mlwave_randomizePhase(&waves[2], 3.0f, 7.0f);
        actor_setDrawListBit(actor, 2);
        actor_updateGroundShadow(actor);
    }
}
