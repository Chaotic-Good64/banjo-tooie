#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    f32 unkC;
    f32 unk10;
} Struct_chappearfx_particle;
typedef struct {
    s16 count;
    s16 maxCount;
    u16 flags;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 alpha;
    u8 unkD;
    s16 type;
    s16 unk10;
    s16 unk12;
    s32 link[2];
    Struct_chappearfx_particle particles[1];
} Struct_chappearfx_mem;
typedef struct {
    s32 assetId;
    f32 unk4;
} Struct_chappearfx_type;

extern s32 _chappearfx_spawnEffect;

void *actor_getAdditionalMem(Actor *, s32);
void *actor_resizeAdditionalMem(Actor *, u32, u32);
void comusic_fadeTrack(s32, s32, s32);
void draw_setImageRenderState(GraphicsBuffers *, void *);
void draw_drawImageAtPosition(GraphicsBuffers *, u32, u32, f32 *, f32 *, s32);
void draw_finishImage(GraphicsBuffers *);
void _subaddielink_setMarker(s32 *, ActorMarker *);
Actor *_subaddielink_getActor(s32 *);
s32 _subaddielink_findMarker(s32 *);
Actor *actorList_getFromMarker(ActorMarker *);
void ml_vec3f_copy(f32 *, f32 *);
void rare_memcpy(void *, void *, s32);
s32 main_getFrameCountBits(s32);
s32 timer_reachedZero(f32 *);
void func_80101FDC(Actor *, u32);
void actor_mark_delete(Actor *);
s32 _subaddielink_isValid(s32 *);
f32 time_getDelta(void);
void *asset_load(s32);
void draw_setRenderMode(u32);
void draw_setDistanceCheck(s32 arg0);
void ml_translateAngleDist(f32 *, f32, f32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void draw_setRotation(f32 arg0);
Actor *func_80108528(s32, f32 *, s32, Actor **);
f32 actor_getModelRadius(Actor *);
f32 ml_max_f(f32, f32);
f32 ml_min_f(f32, f32);
void _subaddielink_init(s32 *);
void actor_setScale(Actor *, f32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void soundEffect_play(s32);
void _subaddiefade_startFadeIn(Actor *);
void comusic_stopTrackWhenSilent(s32);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 rand_fBounded(f32, f32);
s32 rand_iBounded(s32, s32);
s32 rand_percentChance(f32);

void chappearfx_addParticle(Actor *actor);
void chappearfx_spawnEffect();

void chappearfx_update(Actor *actor);
void func_80105834(Actor *);
void chappearfx_draw(Actor *actor, GraphicsBuffers *gfx);
void chappearfx_free(Actor *actor);
void chappearfx_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chappearfx_eventHandler(Actor *actor, s32 arg1, s32 arg2);

Struct_chappearfx_type D_80800970_chappearfx[4] = {
    { 0x9E3, 0.3f },
    { 0x9E1, 0.3f },
    { 0x9E4, 0.3f },
    { 0x9E9, 0.3f },
};

ActorData D_80800990_chappearfx = {
    /*0x0*/ 0xA0,
    /*0x2*/ 0x3D9,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chappearfx_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chappearfx_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0,
    /*0x28*/ chappearfx_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chappearfx_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chappearfx_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_808009D8_chappearfx[5] = { 0x00130480, 0x0018000D, 0x00E60119, 0x0002001B, 0x00000000 };

ActorData* chappearfx_getActorData()
{
    return &D_80800990_chappearfx;
}

void chappearfx_init(s32 arg0) 
{
}

void chappearfx_update(Actor *actor) {
    Struct_chappearfx_mem *mem = actor_getAdditionalMem(actor, 0);
    Struct_chappearfx_particle *particle;
    Struct_chappearfx_particle *particles;
    s32 i;
    f32 delta;
    s32 isDone;

    if (!main_getFrameCountBits(1)) {
        chappearfx_addParticle(actor);
    }
    switch ((s32)actor->unk70_10) {
        case 1:
            mem->unkD = 1;
            comusic_fadeTrack(0x1C, -1, 500);
            if (timer_reachedZero(&actor->unk58)) {
                func_80101FDC(actor, 2);
                actor->unk58 = 1.2f;
            }
            break;
        case 2:
            isDone = timer_reachedZero(&actor->unk58);
            mem->alpha = ml_map_f(actor->unk58, 0.0f, 1.2f, 16.0f, 255.0f);
            if (isDone) {
                mem->unkD = 0;
                comusic_fadeTrack(0x1C, 0, 500);
                comusic_stopTrackWhenSilent(0x1C);
                actor_mark_delete(actor);
            } else {
                mem->unkD = 1;
                comusic_fadeTrack(0x1C, -1, 500);
            }
            break;
    }
    if ((mem->flags & 8) && _subaddielink_isValid(mem->link)) {
        ml_vec3f_copy(actor->position, _subaddielink_getActor(mem->link)->position);
    }
    delta = time_getDelta();
    particles = mem->particles;
    particle = particles;
    for (i = 0; i < mem->count;) {
        particle->unk8 += delta * particle->unk2;
        particle->unk6 += delta * particle->unk0;
        particle->unkC += delta * particle->unkA;
        if (particle->unk8 >= mem->unk8) {
            mem->count--;
            if (mem->count > 0) {
                rare_memcpy(particle, &particles[mem->count], sizeof(Struct_chappearfx_particle));
            }
            continue;
        }
        particle++;
        i++;
    }
}

void chappearfx_free(Actor *actor) {
    Struct_chappearfx_mem *mem = actor_getAdditionalMem(actor, 0);
    if (mem->unkD != 0) {
        mem->unkD = 0;
        comusic_fadeTrack(0x1C, 0, 500);
        comusic_stopTrackWhenSilent(0x1C);
    }
}

s32 chappearfx_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    if (arg1 == 0x95) {
        _subaddielink_findMarker(((Struct_chappearfx_mem *)actor_getAdditionalMem(actor, 0))->link);
        return 1;
    }
    return 0;
}

void chappearfx_draw(Actor *actor, GraphicsBuffers *gfx) {
    Struct_chappearfx_mem *mem = actor_getAdditionalMem(actor, 0);
    Struct_chappearfx_particle *particle = mem->particles;
    f32 size;
    void *asset;
    f32 position[3];
    f32 scale[3];
    s32 i;

    actor->unk7C_12 = TRUE;
    if (mem->count != 0) {
        asset = asset_load(D_80800970_chappearfx[mem->type].assetId);
        draw_setRenderMode((mem->flags & 0x10) ? 0 : 1);
        draw_setImageRenderState(gfx, asset);
        draw_setDistanceCheck(1);
        for (i = 0; i < mem->count; i++) {
            size = actor->scale * particle->unk10;
            ml_vec3f_copy(position, actor->position);
            ml_translateAngleDist(position, particle->unk6, mem->unk6);
            position[1] += particle->unk8;
            ml_vec3f_assign_value(scale, size, size, size);
            draw_setRotation(particle->unkC);
            draw_drawImageAtPosition(gfx, 0, particle->unk4, position, scale, mem->alpha);
            particle++;
        }
        draw_finishImage(gfx);
    }
}

void chappearfx_addParticle(Actor *actor) {
    Struct_chappearfx_mem *mem = actor_getAdditionalMem(actor, 0);
    Struct_chappearfx_particle *particle;
    f32 temp;

    if (mem->count < mem->maxCount) {
        particle = &mem->particles[mem->count];
        particle->unk6 = rand_fBounded(0.0f, 359.0f);
        particle->unk0 = rand_iBounded(0xFA, 0x15E);
        temp = ml_map_f(mem->unk8 - mem->unkA, 0.0f, 500.0f, 30.0f, 350.0f);
        particle->unk2 = rand_fBounded(0.8f, 1.2f) * temp;
        particle->unk8 = mem->unkA;
        particle->unk4 = rand_percentChance(0.5f);
        particle->unk10 = rand_fBounded(0.8f, 1.4f);
        particle->unkC = rand_fBounded(0.0f, 360.0f);
        particle->unkA = rand_iBounded(-0xC8, 0xC8);
        mem->count++;
    }
}

void chappearfx_queueSpawn(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    _chbaddiesetup_addCallbackWithFourArgs(&_chappearfx_spawnEffect, *arg0, arg1, arg2, arg3);
}

void chappearfx_spawnForActor(ActorMarker **arg0, s32 arg1, s32 arg2, s32 arg3) {
    chappearfx_spawnEffect(*arg0, arg1, arg2);
}

void chappearfx_spawnEffect(ActorMarker *marker, s32 flags, s32 type, s32 arg3) {
    Actor *actor;
    Actor *fx;
    s32 radius;
    s32 top;
    s32 bottom;
    s32 maxCount;
    f32 scale = *(f32 *)&arg3;
    Struct_chappearfx_mem *mem;

    actor = actorList_getFromMarker(marker);
    fx = func_80108528(0x3D9, actor->position, 0, &actor);
    radius = (actor_getModelRadius(actor) + 20.0f) * scale;
    top = ml_max_f(50.0f, actor->unk8A * actor->scale);
    bottom = ml_min_f(0.0f, actor->unk88 * actor->scale);
    maxCount = ml_map_f(top - bottom, 0.0f, 500.0f, 15.0f, 40.0f);
    mem = actor_resizeAdditionalMem(fx, 0, maxCount * sizeof(Struct_chappearfx_particle) + 0x1C);
    fx->unk58 = 3.0f;
    mem->maxCount = maxCount;
    mem->count = 0;
    mem->unk6 = radius;
    mem->unk10 = radius;
    mem->unk12 = radius + 400;
    mem->unk8 = top;
    mem->unkA = bottom;
    mem->alpha = 0xFF;
    mem->flags = flags;
    _subaddielink_init(mem->link);
    mem->type = type;
    actor_setScale(fx, D_80800970_chappearfx[type].unk4);
    if (flags & 2) {
        _subaddieaudioquick_playSound(fx, fx->position, D_808009D8_chappearfx);
    }
    if (flags & 4) {
        soundEffect_play(0x10);
    }
    if (flags & 8) {
        _subaddielink_setMarker(mem->link, actor->marker);
    }
    if (flags & 0x20) {
        _subaddiefade_startFadeIn(actor);
    }
}
