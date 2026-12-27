#include "common.h"

typedef struct {
    f32 unk0[3];
    s32 unkC;
    f32 unk10;
} Struct_chklungophial_18;

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    f32 unk10;
} Struct_chklungophial_204;

typedef struct {
    f32 position[3];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    u8 pad18[4];
    f32 unk1C;
    f32 unk20;
} Struct_chklungophial_828_drop;

typedef struct {
    s32 count;
    Struct_chklungophial_828_drop drops[1];
} Struct_chklungophial_828;

typedef struct {
    f32 position[3];
    u8 padC[4];
    f32 unk10;
    f32 unk14;
    f32 unk18;
    u8 pad1C[4];
    f32 unk20;
} Struct_chklungophial_9BC_drop;

typedef struct {
    s32 count;
    Struct_chklungophial_9BC_drop drops[1];
} Struct_chklungophial_9BC;

typedef struct {
    f32 position[3];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
} Struct_chklungophial_bubble;

typedef struct {
    s32 count;
    Struct_chklungophial_bubble bubbles[50];
} Struct_chklungophial_local;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chklungophial_msg;

void actor_getCenterPosition(Actor *, f32 *);
f32 ml_getYawBetween(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void particleEmitter_setRotation(s32 arg0, s16 x, s16 y, s16 z);
void particleEmitter_emitN(s32, s32);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
s32 _chlightfader_updateLight(s32, f32, s32);
s32 actor_disableCollision(Actor *);
void func_80101FDC(Actor *, u32);
void* actor_getAdditionalMem(Actor*, u32);
u32 character_getActiveIndex(void);
f32 rand_fBounded(f32, f32);
int rand_percentChance(f32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
s32 light_createNew(void);
void light_setNearFar(s32, f32, f32);
void light_setPosition(s32, f32[3]);
Actor* _subaddiefind_findActorByPropId(s32 propId, s32);
void ml_vec3f_clear(f32 vec[3]);
void player_predictBodyPointPosition(s32, f32 *, f32, s32);
void light_setColors(s32, s32 *);
void actor_scheduleSpawn(s32, f32 *, f32, s32);
s32 timer_reachedZero(f32*);
void _subaddieaudioquick_playSound(Actor*, f32[3], s32*);
f32 time_getDelta(void);
f32 ml_normalizeAngle_f(f32);
s32 actor_updateMovement(Actor*, s32);
void _subaddieskeleton_getReferenceOrActorPosition(ActorMarker*, s32, f32[3]);
void actor_mark_delete(Actor*);
void light_free(s32);
s32 mapModel_isInsideBounds(f32 *);
f32 mlAbsF(f32);
void ml_vec3f_translate_scale(f32[3], f32[3], f32);
s32 timer_reachedZero_dupe(f32 *);
void draw_setRenderMode(u32);
void draw_setImageRenderState(Gfx **, void *);
void draw_setRotation(f32);
void draw_drawImageAtPosition(Gfx **, s32, s32, f32 *, f32 *, s32);
void draw_finishImage(Gfx **);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);

void chklungophial_spawnEffects(Actor *actor, s32 arg1);
s32 chklungophial_findSurface(Actor *actor, f32 *arg1, f32 *arg2);
s32 chklungophial_addBubble(Actor *this, f32 *pos, f32 arg2);

void chklungophial_actor422_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chklungophial_actor422_init(Actor *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chklungophial_actor422_eventHandler(Actor *actor, s32 arg1, Struct_chklungophial_msg arg2);
void chklungophial_actor423_update(Actor *arg0);
void chklungophial_actor423_draw(Actor *actor, Gfx **gfx);
void chklungophial_actor423_init(s32 arg0);
s32 chklungophial_actor423_eventHandler(Actor *actor, s32 arg1, Struct_chklungophial_msg arg2);

ActorData D_80800C30_chklungophial = {
    /*0x0*/ 0x332,
    /*0x2*/ 0x422,
    /*0x4*/ 0x708,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chklungophial_actor422_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x44,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x14,
    /*0x32*/ 0,
    /*0x34*/ chklungophial_actor422_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0,
    /*0x3E*/ 0,
    /*0x40*/ chklungophial_actor422_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800C78_chklungophial = {
    /*0x0*/ 0x333,
    /*0x2*/ 0x423,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chklungophial_actor423_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chklungophial_actor423_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x404,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0x70C,
    /*0x32*/ 0,
    /*0x34*/ chklungophial_actor423_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2002,
    /*0x40*/ chklungophial_actor423_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800CC0_chklungophial[3] = { 255, 255, 128 };
s32 D_80800CCC_chklungophial[4] = { 0x00130601, 0x000D00F3, 0x010C0002, 0x00000000 };

s32 D_80800CDC_chklungophial[15] = {
    0x001D07B0, 0x00160586, 0x002B0133, 0x01990027, 0x00C800C8, 0x01900190, 0x002D01F4, 0x0258001B,
    0xFC18FCE0, 0x00220100, 0x01330080, 0x00990015, 0x000000CC, 0x000E001E, 0x00320000,
};

s32 D_80800D18_chklungophial[4] = { 0x0013048D, 0x0018000D, 0x01590173, 0x00000000 };

s32 D_80800D28_chklungophial[10] = {
    0x001D09DD, 0x00220180, 0x02000200, 0x02800015, 0x00000099, 0x00190000, 0x0007002B, 0x01330166,
    0x0020FFFF, 0x40E00000,
};

s32 D_80800D50_chklungophial[7] = { 0x001304DC, 0x000D0100, 0x01190015, 0x00260080, 0x00660001, 0x03200DAC, 0x00000000 };

s32 D_80800D6C_chklungophial[9] = {
    0x0110001D, 0x0821002B, 0x02000280, 0x00220180, 0x02000480, 0x05000015, 0x00000080, 0x00330003,
    0x00000000,
};

s32 D_80800D90_chklungophial[15] = {
    0x0410001D, 0x09DD001B, 0x009600AF, 0x000B0014, 0x00280000, 0x00000020, 0xFFFFC060, 0x00220066,
    0x00800099, 0x00B30015, 0x00000099, 0x002A0000, 0x000A0100, 0x0180000F, 0x00000000,
};

s32 D_80800DCC_chklungophial[4] = { 0x0013041F, 0x0018000D, 0x00A600C0, 0x00000000 };

ActorData* chklungophial_actor422_getActorData()
{
    return &D_80800C30_chklungophial;
}

ActorData* chklungophial_actor423_getActorData()
{
    return &D_80800C78_chklungophial;
}

void chklungophial_actor422_init(Actor *arg0) {
    s32 i;
    f32 sp40[3];
    Struct_chklungophial_18 *sp3C;
    f32 sp30[3];

    sp3C = actor_getAdditionalMem(arg0, 0);
    player_predictBodyPointPosition(character_getActiveIndex(), sp40, arg0->unk58, 5);
    for (i = 0; i < 3; i++) {
        arg0->actorDataf[4 + i] = (sp40[i] - arg0->position[i]) / arg0->actorDataf[3];
    }
    arg0->actorDataf[5] += 400.0f * arg0->actorDataf[3];
    arg0->unk50 = (rand_percentChance(0.5f) ? -1.0f : 1.0f) * rand_fBounded(250.0f, 350.0f);
    arg0->unk54 = (rand_percentChance(0.5f) ? -1.0f : 1.0f) * rand_fBounded(150.0f, 250.0f);
    ml_vec3f_copy(sp3C->unk0, arg0->position);
    sp3C->unk10 = 0.15f;
    sp3C->unkC = light_createNew();
    light_setColors(sp3C->unkC, D_80800CC0_chklungophial);
    light_setNearFar(sp3C->unkC, 250.0f, 600.0f);
    light_setPosition(sp3C->unkC, arg0->position);
    if (_subaddiefind_findActorByPropId(0x423, 0) == NULL) {
        ml_vec3f_clear(sp30);
        actor_scheduleSpawn(0x423, sp30, 0, 0x32);
    }
}

void chklungophial_actor422_update(Actor *actor) {
    Struct_chklungophial_204 *local;
    f32 dt;
    Actor *other;
    f32 pos[3];

    local = actor_getAdditionalMem(actor, 0);
    if (timer_reachedZero(&local->unk10)) {
        _subaddieaudioquick_playSound(actor, actor->position, D_80800CCC_chklungophial);
    }
    if (actor->unk70_10 == 1) {
        dt = time_getDelta();
        other = _subaddiefind_findActorByPropId(0x423, 0);
        actor->rotation[1] = ml_normalizeAngle_f(actor->rotation[1] + dt * actor->unk50);
        actor->rotation[0] = ml_normalizeAngle_f(actor->rotation[0] + dt * actor->unk54);
        actor->actorDataf[5] -= 800.0f * dt;
        if (actor_updateMovement(actor, 0x400007) & 0x20) {
            chklungophial_spawnEffects(actor, 1);
        }
        if (rand_percentChance(0.6f) && other != NULL) {
            _subaddieskeleton_getReferenceOrActorPosition(actor->marker, 4, pos);
            chklungophial_addBubble(other, pos, 0.0f);
        }
    }
    if (!mapModel_isInsideBounds(actor->position)) {
        actor_mark_delete(actor);
        if (local->unkC) {
            light_free(local->unkC);
            local->unkC = 0;
        }
    }
    if (local->unkC) {
        light_setPosition(local->unkC, actor->position);
    }
}

s32 chklungophial_actor422_eventHandler(Actor *actor, s32 arg1, Struct_chklungophial_msg arg2) {
    switch (arg1) {
        case 0x40:
            chklungophial_spawnEffects(actor, 0);
            break;
        default:
            return 0;
    }
    return 1;
}

void chklungophial_spawnEffects(Actor *actor, s32 arg1) {
    f32 position[3];
    f32 ground[3];
    s32 i;
    Struct_chklungophial_18 *local;
    f32 tilt[3];
    s32 emitter;
    Actor *other;
    f32 delay;
    f32 yaw;
    f32 offset[3];
    f32 distance;

    local = actor_getAdditionalMem(actor, 0);
    actor_getCenterPosition(actor, position);
    ml_vec3f_copy(ground, position);
    ml_translateAngleDist(ground, ml_getYawBetween(actor->position, local->unk0), actor->scale * 60.0f);
    ground[1] -= actor->scale * 40.0f;
    particleEmitter_spawnFromCommands(position, ground, actor->scale, 10, D_80800CDC_chklungophial);
    _subaddieaudioquick_playSound(actor, position, D_80800D18_chklungophial);
    _subaddieaudioquick_playSound(actor, position, D_80800D50_chklungophial);
    if (arg1 == 1) {
        other = _subaddiefind_findActorByPropId(0x423, 0);
        if (chklungophial_findSurface(actor, position, tilt)) {
            emitter = func_800BABB8(0, position, 0, actor->scale * 0.25f, D_80800D6C_chklungophial);
            particleEmitter_setRotation(emitter, tilt[0], tilt[1], tilt[2]);
            particleEmitter_emitN(emitter, 1);
        }
        func_800BABB8(0, position, 0, actor->scale, D_80800D90_chklungophial);
        _subaddieaudioquick_playSound(actor, position, D_80800DCC_chklungophial);
        if (other != NULL) {
            delay = 0.35f;
            for (i = 0; i < 6; i++) {
                yaw = rand_fBounded(0.0f, 359.0f);
                distance = rand_fBounded(5.0f, 80.0f);
                ml_vec3f_getVecFromYaw(offset, yaw, distance);
                ml_vec3f_add(offset, position);
                chklungophial_addBubble(other, offset, delay);
                delay += rand_fBounded(0.1f, 0.2f);
            }
        }
    } else {
        particleEmitter_spawnFromCommands(position, position, 1.0f, 2, D_80800D28_chklungophial);
    }
    if (local->unkC) {
        local->unkC = _chlightfader_updateLight(local->unkC, 1.5f, 2);
    }
    actor_mark_delete(actor);
    actor_disableCollision(actor);
}

s32 chklungophial_findSurface(Actor *actor, f32 *arg1, f32 *arg2) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    s32 pad;

    ml_vec3f_copy(sp44, actor->position);
    ml_vec3f_translate_scale(sp44, &actor->actorDataf[4], time_getDelta() * -6.0f);
    ml_vec3f_copy(sp38, actor->position);
    ml_vec3f_translate_scale(sp38, &actor->actorDataf[4], time_getDelta() * 3.0f);
    if (collision_findLineHit(sp44, sp38, sp2C, actor->unk14)) {
        if (ml_getSlopeTiltAndYaw(sp2C, arg2, arg2 + 1)) {
            arg2[2] = 0.0f;
            ml_vec3f_copy(arg1, sp38);
            return TRUE;
        }
        if (mlAbsF(sp2C[0]) < 0.0001f && mlAbsF(sp2C[2]) < 0.0001f && mlAbsF(sp2C[1]) > 0.9999f) {
            ml_vec3f_clear(arg2);
            ml_vec3f_copy(arg1, sp38);
            return TRUE;
        }
    }
    return FALSE;
}

void chklungophial_actor423_init(s32 arg0) 
{
}

void chklungophial_actor423_update(Actor *arg0) {
    Struct_chklungophial_828 *local;
    Struct_chklungophial_828_drop *drop;
    f32 dt;
    s32 i;

    dt = time_getDelta();
    local = (Struct_chklungophial_828 *)actor_getAdditionalMem(arg0, 0);
    drop = local->drops;
    for (i = 0; i < local->count;) {
        if (timer_reachedZero_dupe(&drop->unk14)) {
            if (timer_reachedZero_dupe(&drop->unkC)) {
                drop->unk10 += dt * 15.0f;
            }
            if (drop->unk10 > 11.0f) {
                rare_memcpy(drop, &local->drops[local->count - 1], 0x24);
                local->count--;
                continue;
            }
            drop->position[1] += dt * drop->unk1C;
        }
        drop++;
        i++;
    }
    switch (arg0->unk70_10) {
    case 2:
        if (local->count == 0) {
            actor_mark_delete(arg0);
        }
        break;
    }
}

s32 chklungophial_actor423_eventHandler(Actor *actor, s32 arg1, Struct_chklungophial_msg arg2) {
    switch (arg1) {
        case 0x4F:
            func_80101FDC(actor, 2);
            break;
        default:
            return 0;
    }
    return 1;
}

void chklungophial_actor423_draw(Actor *actor, Gfx **gfx) {
    Struct_chklungophial_9BC *local;
    Struct_chklungophial_9BC_drop *drop;
    void *model;
    s32 i;
    f32 scale[3];
    s32 pad[2];
    local = (Struct_chklungophial_9BC *)actor_getAdditionalMem(actor, 0);
    drop = local->drops;
    actor->unk7C_12 = 1;
    if (local->count != 0) {
        model = asset_load(0x9CF);
        draw_setRenderMode(1);
        draw_setImageRenderState(gfx, model);
        draw_setDistanceCheck(1);
        for (i = 0; i < local->count; i++, drop++) {
            if (drop->unk14 == 0.0f) {
                ml_vec3f_assign_value(scale, drop->unk18, drop->unk18, drop->unk18);
                draw_setRotation(drop->unk20);
                draw_drawImageAtPosition(gfx, drop->unk10, 0, drop->position, scale, 0xFF);
            }
        }

        draw_finishImage(gfx);
    }
}

s32 chklungophial_addBubble(Actor *this, f32 *pos, f32 arg2) {
    Struct_chklungophial_local *local = (Struct_chklungophial_local *)actor_getAdditionalMem(this, 0);
    Struct_chklungophial_bubble *bubble;

    if (local->count == 50) {
        return 0;
    }
    bubble = &local->bubbles[local->count];
    bzero(bubble, sizeof(Struct_chklungophial_bubble));
    ml_vec3f_copy(bubble->position, pos);
    bubble->unkC = rand_fBounded(0.55f, 1.25f);
    bubble->unk10 = 0.0f;
    bubble->unk14 = arg2;
    bubble->unk18 = rand_fBounded(0.85f, 1.15f);
    bubble->unk1C = rand_fBounded(40.0f, 80.0f);
    bubble->unk20 = rand_fBounded(0.0f, 359.0f);
    local->count++;
    return 1;
}
