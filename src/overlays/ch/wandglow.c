#include "common.h"

f32 ml_map_f(f32, f32, f32, f32, f32);
void *modelRender_drawModel(f32 *, f32 *, f32, f32 *, s32);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void ml_vec3f_copy(f32 *, f32 *);

typedef struct {
    s32 unk0;
    u8 pad4[0x68];
    s32 unk6C;
} Struct_ch_wandglow_arg0;

void chwandglow_update(Actor *this);
void func_80105834(Actor *);
void chwandglow_draw(Actor *, GraphicsBuffers *);
void chwandglow_free(Struct_ch_wandglow_arg0 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);

ActorData D_80800410_chwandglow = {
    /*0x0*/ 0x276,
    /*0x2*/ 0x164,
    /*0x4*/ 0x6B6,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chwandglow_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chwandglow_draw,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x4,
    /*0x28*/ chwandglow_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chwandglow_draw(Actor *actor, GraphicsBuffers *gfx) {
    f32 playerPos[3];
    f32 zeroVec[3];
    f32 targetPos[3];

    character_getCoords(actor->unk6C_0, playerPos);
    character_getBodyPointPosition(actor->unk6C_0, 6, targetPos);
    if (!ml_vec3f_is_equal(playerPos, targetPos)) {
        ml_vec3f_copy(actor->position, targetPos);
    }
    ml_vec3f_assign_value(zeroVec, 0, 0, 0);
    modelRender_setEnvAlpha((s32)ml_map_f(actor->actorDataf[5], 0, 1, 0, 255));
    func_800DF830(2);
    modelRender_drawModel(actor->position, zeroVec, actor->scale, NULL, marker_loadModel(actor->marker));
}

void chwandglow_free(Struct_ch_wandglow_arg0 *arg0) {
    (*(s32 (**)(s32, s32, void *))((s8 *)(arg0) + 0x30))(arg0->unk0, arg0->unk6C & 0x1FF, arg0);
}

void chwandglow_setState(Actor *actor, s32 state) {
    switch (state) {
    case 2:
        actor->actorDataf[4] = 0.4f;
        actor->actorDataf[5] = 0.0f;
        break;

    case 3:
        actor->actorDataf[5] = 1.0f;
        actor->scale = 1.0f;
        break;

    case 4:
        actor->scale = 1.0f;
        actor->actorDataf[4] = ml_map_f(actor->actorDataf[5], 0.0f, 1.0f, 0.0f, 0.3f);
        if ((actor->actorDataf[4]) == 0.0f) {
            actor->actorDataf[4] += 0.01f;
        }
        break;

    case 5:
        actor->actorDataf[5] = 0.0f;
        break;
    }

    actor->unk70_10 = state;
}

void chwandglow_setState(Actor *this, s32 state);

typedef struct {
    u8 pad0[0x28];
    f32 unk28;
    f32 unk2C;
    u8 pad30[8];
    f32 unk38;
} Struct_chwandglow_218;

void chwandglow_update(Actor *this) {
    Struct_chwandglow_218 *local = (Struct_chwandglow_218 *)this;

    switch (this->unk70_10) {
        case 2:
            local->unk2C = ml_map_f(local->unk28, 0.0f, 0.4f, 1, 0.0f);
            if (timer_reachedZero(&local->unk28)) {
                chwandglow_setState(this, 3);
            }
            break;
        case 3:
            if (local->unk38 == 1.0f) {
                local->unk38 = 0.75f;
            } else {
                local->unk38 = 1.0f;
            }
            break;
        case 4:
            local->unk2C = ml_map_f(local->unk28, 0.0f, 0.3f, 0.0f, 1);
            if (timer_reachedZero(&local->unk28)) {
                chwandglow_setState(this, 5);
            }
            break;
        case 5:
            actorMarker_mark_delete(this->marker);
            break;
    }
}

ActorMarker *chwandglow_spawn(s32 index, s32 value) {
    Actor *actor;
    f32 position[3];

    character_getBodyPointPosition(index, 6, position);
    actor = actor_spawnWithYaw_f32(0x164, position, 0);
    actor->unk6C_0 = index;
    actor->actorData[6] = value;
    chwandglow_setState(actor, 2);
    return actor->marker;
}

void chwandglow_removeActor()
{
    actorMarker_mark_delete();
}

void chwandglow_setGlowState(void) {
    chwandglow_setState(actorList_getFromMarker(), 4);
}

ActorData* chwandglow_getActorData()
{
    return &D_80800410_chwandglow;
}
