#define MERGE_OWN_func_800B5534
#include "core2/1E8DFA0.h"

extern UNKD_80127F10** D_80127F10;
extern f32 D_80127F14;
extern s16 D_80127F18;

typedef struct { u8 pad0[9]; u8 unk9; } Struct_1E8DFA0;
extern s16 D_80127F1A;
extern s8 D_80127F1D;
extern u8 D_80127F1C;
void particleEmitter_initParticle(unkStruct800BA198 *, EmitterParticle *);
s32 _idwater_getHeight(s32);
f32 rand_fBounded(f32, f32);
s32 particleEmitter_new(s32);

s32 particleEmitter_checkParticleCollision(unkStruct800BA198 *arg0, EmitterParticle *arg1, f32 arg2[3], f32 arg3[3]) {
    f32 sp2C[3];
    s32 lo;
    s32 hi;
    s32 minimum = -0x8000;

    lo = arg0->unkAC;
    if (minimum == arg0->unkAC && arg0->unkAE == 0x7FFF) {
        return mapModel_checkFloorCollision(arg2, arg3, sp2C, (arg0->unk0 & 0x100) ? 0x420021 : 0x400000);
    }
    hi = arg0->unkAE;
    if (hi != 0x7FFF && hi < arg3[1]) {
        arg3[1] = hi;
        return 1;
    }
    if (minimum != lo && arg3[1] < lo) {
        arg3[1] = lo;
        return 1;
    }
    return 0;
}

void particleEmitter_update(unkStruct800BA198 *emitter) {
    EmitterParticle *particle;
    f32 delta = time_getDelta();
    f32 progress;
    f32 lifetime;
    f32 position[3];
    f32 above[3];
    s32 hit;
    f32 volume;
    s32 i;

    if (!D_80127F1C) {
        return;
    }
    for (particle = emitter->unk8C; particle < emitter->unk90;) {
        particle->age += delta;
        lifetime = particle->lifetime / 256.0f;
        if (lifetime <= particle->age) {
            rare_memcpy(particle, --emitter->unk90, sizeof(EmitterParticle));
            if (emitter->unk7 == 1) {
                emitter->unk94--;
            }
        } else {
            progress = particle->age / lifetime;
            if (progress < emitter->unk18) {
                particle->fade = progress / emitter->unk18;
            } else if (progress <= emitter->unk1C) {
                particle->fade = 1.0f;
            } else {
                particle->fade = 1.0f - (progress - emitter->unk1C) / (1.0f - emitter->unk1C);
            }
            particle->size = particle->initialSize + (s32) (progress * particle->finalSizeDiff / 256.0f * 256.0f);
            if (emitter->unkA == 7) {
                switch (emitter->unk52) {
                    case 0:
                        break;
                    case 1:
                        particle->frame += (s32) (particle->framerate * delta);
                        if ((particle->frame >> 8) >= emitter->unkB) {
                            particle->frame = 0;
                        }
                        break;
                    case 2:
                        particle->frame += (s32) (particle->framerate * delta);
                        if ((particle->frame >> 8) >= emitter->unkB) {
                            particle->frame = (emitter->unkB << 8) - 0x100;
                        }
                        break;
                }
            }
            for (i = 0; i < 3; i++) {
                particle->position[i] += particle->velocity[i] * delta;
                particle->rotation[i] += particle->angularVelocity[i] * delta;
                particle->velocity[i] += particle->acceleration[i] * delta;
            }
            if (emitter->unk0 & 0x2000) {
                for (i = 0; i < 3; i++) {
                    particle->velocity[i] *= emitter->unkD0;
                }
            }
            if (emitter->unk0 & 0x4000) {
                for (i = 0; i < 3; i++) {
                    particle->rotation[i] *= emitter->unkD0;
                }
            }
            if (emitter->unk88 != 0) {
                particle->position[1] = _idwater_getHeight(emitter->unk88) + emitter->unk98;
            }
            ml_vec3s_to_vec3f(position, particle->position);
            if ((emitter->unk0 & 0x1000) && !particle->unk39_7) {
                rare_memcpy(particle, --emitter->unk90, sizeof(EmitterParticle));
                if (emitter->unk7 == 1) {
                    emitter->unk94--;
                }
            } else {
                particle->unk39_7 = FALSE;
                if (particle->unk38 > 0) {
                    ml_vec3f_assign_value(above, particle->position[0], particle->position[1] + 50.0f, particle->position[2]);
                    hit = particleEmitter_checkParticleCollision(emitter, particle, above, position);
                    ml_vec3f_to_vec3s(particle->position, position);
                    if (hit) {
                        if (emitter->unkAA != 0) {
                            volume = mlAbsF(particle->velocity[1]) * 0.1f;
                            if (1 < volume) {
                                volume = 1;
                            }
                            if (D_80127F14 == 0) {
                                gcsfx_playWithPitch(emitter->unkAA, rand_fBounded(emitter->unkB4, emitter->unkB8), (s32) (emitter->unkBC * volume));
                                D_80127F14 = 0.25f;
                            }
                        }
                        particle->position[1] += 2;
                        position[1] += 2.0f;
                        particle->velocity[1] = mlAbsF(particle->velocity[1]) * emitter->unkB0;
                        if (emitter->unk0 & 0x80) {
                            particle->velocity[0] *= emitter->unkB0;
                            particle->velocity[2] *= emitter->unkB0;
                        }
                        if (!(emitter->unk0 & 2)) {
                            particle->initialSize *= emitter->unkB0;
                            particle->finalSizeDiff *= emitter->unkB0;
                        }
                        particle->angularVelocity[0] *= emitter->unkB0;
                        particle->angularVelocity[1] *= emitter->unkB0;
                        particle->angularVelocity[2] *= emitter->unkB0;
                        if ((particle->unk38 = particle->unk38 - 1) == 0) {
                            if (emitter->unkC0 != NULL) {
                                emitter->unkC0(emitter, position);
                            }
                            rare_memcpy(particle, --emitter->unk90, sizeof(EmitterParticle));
                            if (emitter->unk7 == 1) {
                                emitter->unk94--;
                            }
                            continue;
                        }
                    }
                }
                particle++;
            }
        }
    }
    if (0.0f < emitter->unk24) {
        emitter->unk24 -= delta;
        if (emitter->unk24 <= 0.0f) {
            emitter->unk7 = 2;
        }
    }
    switch (emitter->unk7) {
        case 0:
            emitter->unk20 -= delta;
            if (emitter->unk20 <= 0.0f) {
                emitter->unk20 = rand_fBounded(emitter->unk54, emitter->unk58);
                if (emitter->unk90 < emitter->unk94) {
                    particleEmitter_initParticle(emitter, emitter->unk90++);
                }
            }
            break;
        case 1:
            emitter->unk20 -= delta;
            if (emitter->unk20 <= 0.0f) {
                emitter->unk20 = rand_fBounded(emitter->unk54, emitter->unk58);
                if (emitter->unk94 - emitter->unk90 > 0) {
                    particleEmitter_initParticle(emitter, emitter->unk90++);
                } else {
                    emitter->unk7 = 2;
                }
            }
            break;
    }
}

extern s16 D_80127F18;

void spawnableActorList_new(void) {
    D_80127F10 = heap_alloc(0);
    D_80127F18 = 0;
}

void heap_free(void *);

void partEmitMgr_freeAllEmitters(void) {
    int i;
    for (i = 0; i < D_80127F18; i++) {
        particleEmitter_free(((s32 *) D_80127F10)[i]);
    }
    heap_free((void *) D_80127F10);
    D_80127F10 = 0;
    D_80127F18 = 0;
    D_80127F1D = 0;
}

//particles_update
void partEmitMgr_updateAll(void) {
    s32 temp_v0;
    s32 var_s0;
    UNKD_80127F10* temp_a0;
    UNKD_80127F10* temp_s0;

    if (D_80127F14 < time_getDelta())
    {
        D_80127F14 = 0.0f;
    }
    else
    {
        D_80127F14 -= time_getDelta();
    }

    if (D_80127F10 == NULL) {
        return;
    }

    for (var_s0 = 0; var_s0 < D_80127F18; var_s0++)
    {
        temp_s0 = D_80127F10[var_s0];
        particleEmitter_update(temp_s0);
        if ((temp_s0->unk9 != 0) && (temp_s0->unk7 == 2) && (temp_s0->unk90 == temp_s0->unk8C))
        {
            temp_s0->unk8 = 1;
        }
        else
        {
            temp_s0->unk8 = 0;
        }
    }

    var_s0 = 0;
    while (var_s0 < D_80127F18)
    {
        temp_a0 = D_80127F10[var_s0];
        if (temp_a0->unk8 != 0)
        {
            partEmitMgr_freeEmitter(temp_a0);
        }
        else
        {
            var_s0++;
        }
    }
}

void partEmitMgr_drawLayerFour(GraphicsBuffers* arg0) 
{
    s32 var_s0;

    var_s0 = 0;
    for (var_s0 = 0; var_s0 < D_80127F18; var_s0++)
    {
        particleEmitter_draw(D_80127F10[var_s0], arg0, 4);
    }
}

void partEmitMgr_drawLayerZero(GraphicsBuffers* arg0)
{
    s32 var_s0;
    for (var_s0 = 0; var_s0 < D_80127F18; var_s0++)
    {
        particleEmitter_draw(D_80127F10[var_s0], arg0, 0);
    }
}

void partEmitMgr_drawAll(GraphicsBuffers* buf)
{
    partEmitMgr_drawLayerFour(buf);
    partEmitMgr_drawLayerZero(buf);
}
s32 func_800B53A4(s32 capacity) {
    D_80127F10 = heap_realloc(D_80127F10, ++D_80127F18 * 4);
    D_80127F10[D_80127F18 - 1] = (UNKD_80127F10 *) particleEmitter_new(capacity);
    D_80127F10[D_80127F18 - 1]->unk9 = 1;
    return (s32) D_80127F10[D_80127F18 - 1];
}

//particle_deleteParticleGroup
void partEmitMgr_freeEmitter(UNKD_80127F10* arg0)
{
    s32 var_v1;
    var_v1 = 0;
    while (arg0 != D_80127F10[var_v1] && var_v1 < D_80127F18)
    {
        var_v1++;
    }
    if (var_v1 != D_80127F18)
    {
        particleEmitter_free(arg0);
        D_80127F10[var_v1] = D_80127F10[D_80127F18 - 1];
        D_80127F18--;
        D_80127F10 = heap_realloc(D_80127F10, D_80127F18 * 4);
    }
}

void particleEmitter_disableAutoFree(Struct_1E8DFA0 *obj) {
    obj->unk9 = FALSE;
}

void func_800B553C(Struct_1E8DFA0 *obj) {
    obj->unk9 = TRUE;
}

s32 partEmitMgr_defragEmitter(s32 arg0) {
    s32 i;
    s32 old;

    if (arg0 != 0) {
        old = arg0;
        i = 0;
        while (D_80127F10[i] != (unkStruct800BA198 *) arg0 && i < D_80127F18) {
            i++;
        }
        arg0 = (s32) defrag((void *) arg0);
        ((unkStruct800BA198 *) arg0)->unk8C = (EmitterParticle *) (arg0 + (u32) ((s32) ((unkStruct800BA198 *) arg0)->unk8C - old));
        ((unkStruct800BA198 *) arg0)->unk90 = (EmitterParticle *) (arg0 + (u32) ((s32) ((unkStruct800BA198 *) arg0)->unk90 - old));
        ((unkStruct800BA198 *) arg0)->unk94 = (EmitterParticle *) (arg0 + (u32) ((s32) ((unkStruct800BA198 *) arg0)->unk94 - old));
        if (i < D_80127F18) {
            D_80127F10[i] = (unkStruct800BA198 *) arg0;
        }
    }
    return arg0;
}


void partEmitMgr_defragList(void) {
    D_80127F10 = defrag(D_80127F10);
}

void partEmitMgr_setUpdateEnabled(s32 arg0, s32 arg1) {
    if (arg1 == 2) {
        D_80127F1C = 1;
        return;
    }
    D_80127F1C = 0;
}

void partEmitMgr_setMapMinHeight(s32 arg0) {
    D_80127F1D = 1;
    D_80127F1A = arg0;
}

s32 partEmitMgr_getMapMinHeight(s16 *arg0) {
    if ((u8) D_80127F1D != 0) {
        *arg0 = D_80127F1A;
        return 1;
    }
    return 0;
}
