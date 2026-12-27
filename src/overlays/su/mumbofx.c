#include "common.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 position[3];
    /* 0x1C */ f32 size;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
} Struct_sumumbofx_particle;

typedef struct {
    /* 0x00 */ s32 assetId;
    /* 0x04 */ f32 opacity;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C[3];
    /* 0x28 */ f32 unk28[3];
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ s32 unk3C[3];
    /* 0x48 */ s32 unk48[3];
    /* 0x54 */ s32 unk54;
    /* 0x58 */ s16 count;
    /* 0x5A */ s16 unk5A;
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ s16 lightId;
    /* 0x60 */ u32 unk60_25 : 7;
    /* 0x60 */ u32 unk60_24 : 1;
    /* 0x61 */ u8 unk61;
    /* 0x62 */ u8 unk62;
    /* 0x63 */ u8 unk63;
    /* 0x64 */ Struct_sumumbofx_particle particles[1];
} Struct_sumumbofx;

typedef struct {
    s32 v[3];
} Struct_sumumbofx_color;

f32 func_80013970(f32);
u32 *actor_resizeAdditionalMem(Actor *, u32, u32);
void *actor_getAdditionalMem(Actor *, u32);
void *asset_load(s32);
void character_getCoords(s32, f32[3]);
u32 character_getActiveIndex(void);
void graphics_drawViewportColorOverlay(GraphicsBuffers *, s32, s32[3]);
void light_free(s32);
void light_setRange(s32, f32 *);
s32 draw_setDistanceCheck(s32);
void draw_setRenderMode(u32);
void draw_setImageRenderState(GraphicsBuffers *, void *);
void draw_drawImageAtPosition(GraphicsBuffers *, u32, u32, f32[3], f32[3], s32);
void draw_finishImage(GraphicsBuffers *);
void ml_rotateOffsetPitchYaw(f32[3], f32, f32, f32, f32, f32);
void ml_rotateOffsetByRotation(f32[3], f32[3], f32, f32, f32);
void ml_lerpColor(u32 *, s32 *, s32 *, f32);
void comusic_stopTrackWhenSilent(s32);
void comusic_fadeTrack(s32, s32, s32);
void player_getCachedCoords(f32 *);
s32 light_createNew(void);
void light_setColors(s32, u32[3]);
void light_setPosition(s32, f32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_apply_scale(f32[3], f32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_copy(f32[3], f32[3]);
f32 ml_vec3f_distance_sq(f32[3], f32[3]);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3i_copy(s32[3], s32[3]);
f32 rand_fBounded(f32, f32);
f32 time_getDelta(void);
s32 timer_reachedZero(f32 *);

void sumumbofx_setLightPosition(Struct_sumumbofx *, f32[3]);
void sumumbofx_updateLightColors(Struct_sumumbofx *);
void sumumbofx_freeLight(Struct_sumumbofx *);
void sumumbofx_setFadeDuration(Struct_sumumbofx *, f32);
f32 sumumbofx_getSize(Struct_sumumbofx *);
f32 sumumbofx_getFadeProgress(Struct_sumumbofx *);

Struct_sumumbofx_color D_808014D0_sumumbofx = { { 0, 0, 0 } };
Struct_sumumbofx_color D_808014DC_sumumbofx = { { 0, 0, 0 } };

void sumumbofx_init(Actor *actor, s32 arg1, s32 count, s16 assetId) {
    Struct_sumumbofx *fx;

    actor_resizeAdditionalMem(actor, arg1, count * sizeof(Struct_sumumbofx_particle) + 0x64);
    fx = actor_getAdditionalMem(actor, arg1);
    fx->assetId = assetId;
    fx->count = count;
    ml_vec3f_copy(fx->unk1C, actor->position);
    fx->unk63 = 0;
}

void sumumbofx_free(Actor *actor, s32 arg1) {
    Struct_sumumbofx *fx = actor_getAdditionalMem(actor, arg1);

    if (fx->lightId != 0) {
        sumumbofx_freeLight(fx);
    }
    switch (fx->unk62) {
        case 1:
            break;
        case 2:
            comusic_fadeTrack(0x1C, 0, 20000);
            comusic_stopTrackWhenSilent(0x1C);
            break;
    }
    actor_resizeAdditionalMem(actor, arg1, 0);
}

void sumumbofx_initParticles(Struct_sumumbofx *arg0) {
    Struct_sumumbofx_particle *particle;
    s32 i;

    arg0->unk5A = 0;
    arg0->unk5C = 0;
    arg0->unk60_25 = 0;
    arg0->lightId = 0;
    arg0->unk61 = 0;
    arg0->unk62 = 2;
    arg0->unk54 = -1;
    arg0->unk10 = 0.0f;
    arg0->unk14 = 0.0f;
    arg0->unk18 = 0.0f;
    arg0->opacity = 0.0f;
    arg0->unkC = 1.0f;
    particle = arg0->particles;
    for (i = 0; i < arg0->count; i++) {
        particle->size = 0.0f;
        particle->unk24 = rand_fBounded(0.4f, 0.8f);
        particle->unk20 = rand_fBounded(0, particle->unk24);
        particle->unk0 = rand_fBounded(0.0f, 359.0f);
        particle->unk4 = 0.0f;
        particle->unkC = rand_fBounded(8.0f, 16.0f);
        particle->unk8 = rand_fBounded(8.0f, 16.0f);
        particle++;
    }
}

void sumumbofx_resetParticles(Struct_sumumbofx *arg0, f32 arg1) {
    Struct_sumumbofx_particle *particle = arg0->particles;
    s32 i;

    for (i = 0; i < arg0->count; i++) {
        particle->unk24 = rand_fBounded(0.4f, 0.8f);
        particle->unk20 = rand_fBounded(0, particle->unk24);
        particle->unk0 = rand_fBounded(0.0f, 359.0f);
        particle->unk4 = rand_fBounded(0.0f, arg1);
        particle->unkC = rand_fBounded(8.0f, 16.0f);
        particle->unk8 = rand_fBounded(8.0f, 16.0f);
        particle++;
    }
}

void sumumbofx_completeParticleProgress(Struct_sumumbofx *arg0) {
    Struct_sumumbofx_particle *particle;
    s32 i;

    arg0->unk8 = 0.0f;
    particle = arg0->particles;
    for (i = 0; i < arg0->count; i++) {
        particle->unk28 = 1.0f;
        arg0->unk8 += particle->unk28;
        particle++;
    }
    if (arg0->opacity != 1.0f) {
        arg0->opacity = 1.0f;
        arg0->unk60_24 = TRUE;
    }
}

void sumumbofx_blendParticleToPlayer(Struct_sumumbofx_particle *particle, f32 arg1, f32 arg2) {
    f32 offset[3];
    f32 center[3];

    player_getCachedCoords(center);
    ml_vec3f_getVecFromYaw(offset, particle->unk0, arg2);
    offset[1] = particle->unk4 * 0.75f;
    while (arg1 < offset[1]) {
        offset[1] -= arg1;
    }
    ml_vec3f_add(offset, center);
    ml_vec3f_apply_scale(offset, 1.0f - particle->unk28);
    ml_vec3f_apply_scale(particle->position, particle->unk28);
    ml_vec3f_add(particle->position, offset);
}

s32 sumumbofx_updateParticleProgress(Struct_sumumbofx *arg0, f32 arg1) {
    s32 i;
    s32 done;
    f32 step;
    Struct_sumumbofx_particle *particle;

    done = 0;
    particle = arg0->particles;
    arg0->unk8 = 0.0f;
    for (i = 0; i < arg0->count; i++) {
        if (arg0->unk5A >= i) {
            if (particle->unk28 < 0.98f) {
                step = (1.0f - particle->unk28) * 0.075f;
                particle->unk28 += step < 0.02f ? 0.02f : step;
            } else {
                particle->unk28 = 1.0f;
                done++;
            }
        }
        arg0->unk8 += particle->unk28;
        particle++;
    }
    arg0->unk5A = ml_map_f(arg0->unk18, 0.0f, arg1, 0.0f, arg0->count);
    arg0->unk18 += time_getDelta();
    if (done < arg0->count) {
        return FALSE;
    }
    return TRUE;
}

void sumumbofx_updateParticleSize(Struct_sumumbofx *arg0, Struct_sumumbofx_particle *particle, f32 arg2) {
    f32 scale = (1.0f - particle->unk28) * 0.25f + particle->unk28 * arg0->unkC;

    particle->unk20 += time_getDelta();
    if (particle->unk24 <= particle->unk20) {
        particle->unk20 -= particle->unk24;
    }
    switch (arg0->unk60_25) {
        case 2:
            arg2 = 1.0f - arg2;
        case 1:
            particle->size = (func_80013970(ml_map_f(particle->unk20, 0.0f, particle->unk24, 0.0f, 180.0f)) * 0.7f + 0.3f) * (arg2 * scale);
            break;
        case 0:
            particle->unk28 += 0.02f;
            if (particle->unk28 > 1.0f) {
                particle->unk28 = 1.0f;
            }
        case 3:
            particle->size = (func_80013970(ml_map_f(particle->unk20, 0.0f, particle->unk24, 0.0f, 180.0f)) * 0.7f + 0.3f) * scale;
            break;
    }
}

void sumumbofx_updateYawParticles(Struct_sumumbofx *arg0, f32 arg1, f32 arg2, s32 first, s32 last, f32 arg5[3], f32 arg6[3], f32 arg7[3]) {
    f32 progress = sumumbofx_getFadeProgress(arg0);
    Struct_sumumbofx_particle *particle = &arg0->particles[first];
    s32 i;

    for (i = first; i < last; i++) {
        sumumbofx_updateParticleSize(arg0, particle, progress);
        particle->unk4 += particle->unk8;
        if (arg1 < particle->unk4) {
            particle->unk4 = 0.0f;
            if (arg0->unk60_25 != 1 && arg0->unk60_25 != 2) {
                particle->size = 0.25f;
            }
        }
        particle->unk0 += particle->unkC;
        if (particle->unk0 > 359.0f) {
            particle->unk0 = 0.0f;
        }
        ml_vec3f_getVecFromYaw(particle->position, particle->unk0, arg2);
        particle->position[1] = particle->unk4;
        ml_vec3f_add(particle->position, arg5);
        if (arg7 != NULL) {
            ml_rotateOffsetByRotation(particle->position, arg7, particle->position[0], particle->position[1], particle->position[2]);
        }
        if (arg6 != NULL) {
            ml_vec3f_add(particle->position, arg6);
        }
        if (particle->unk28 < 1.0f) {
            sumumbofx_blendParticleToPlayer(particle, 125.0f, 40.0f);
        }
        particle++;
    }
    if (arg6 != NULL) {
        ml_vec3f_copy(arg0->unk1C, arg6);
    }
}

void sumumbofx_updatePitchYawParticles(Struct_sumumbofx *arg0, f32 arg1, s32 first, s32 last, f32 arg4[3], f32 arg5[3], f32 arg6[3]) {
    f32 progress = sumumbofx_getFadeProgress(arg0);
    Struct_sumumbofx_particle *particle = &arg0->particles[first];
    s32 i;

    for (i = first; i < last; i++) {
        sumumbofx_updateParticleSize(arg0, particle, progress);
        particle->unk4 += particle->unk8 * 0.15f;
        if (particle->unk4 > 359.0f) {
            while (particle->unk4 > 359.0f) {
                particle->unk4 -= 360.0f;
            }
            if (arg0->unk60_25 != 1 && arg0->unk60_25 != 2) {
                particle->size = 0.25f;
            }
        }
        particle->unk0 += particle->unkC * 0.3f;
        if (particle->unk0 > 359.0f) {
            particle->unk0 = 0.0f;
        }
        ml_rotateOffsetPitchYaw(particle->position, particle->unk4, particle->unk0, 0.0f, 0.0f, arg1);
        ml_vec3f_add(particle->position, arg4);
        if (arg6 != NULL) {
            ml_rotateOffsetByRotation(particle->position, arg6, particle->position[0], particle->position[1], particle->position[2]);
        }
        if (arg5 != NULL) {
            ml_vec3f_add(particle->position, arg5);
        }
        if (particle->unk28 < 1.0f) {
            sumumbofx_blendParticleToPlayer(particle, 125.0f, 40.0f);
        }
        particle++;
    }
    if (arg5 != NULL) {
        ml_vec3f_copy(arg0->unk1C, arg5);
    }
}

void sumumbofx_drawParticles(Struct_sumumbofx *arg0, GraphicsBuffers *arg1) {
    Struct_sumumbofx_color color = D_808014D0_sumumbofx;
    f32 scale[3];
    void *sprite;
    Struct_sumumbofx_particle *particle;
    s32 i;

    arg0->unk61 = 1;
    sprite = asset_load(arg0->assetId);
    draw_setRenderMode(2);
    draw_setImageRenderState(arg1, sprite);
    draw_setDistanceCheck(1);
    particle = arg0->particles;
    for (i = 0; i < arg0->count; i++) {
        if (particle->size > 0.005f) {
            ml_vec3f_assign_value(scale, particle->size, particle->size, particle->size);
            draw_drawImageAtPosition(arg1, 0, 0, particle->position, scale, arg0->opacity * 127.0f + 128.0f);
        }
        particle++;
    }
    draw_finishImage(arg1);
}

void sumumbofx_drawScreenTint(Struct_sumumbofx *arg0, GraphicsBuffers *arg1) {
    f32 alpha;
    f32 position[3];
    f32 distance;

    if (arg0->unk54 != -1) {
        switch (arg0->unk60_25) {
            case 1:
                alpha = ml_map_f(arg0->unk10, arg0->unk14, 0.0f, 0.0f, 1.0f);
                break;
            case 0:
            case 3:
                alpha = 1.0f;
                break;
            case 2:
                alpha = ml_map_f(arg0->unk10, arg0->unk14, 0.0f, 1.0f, 0.0f);
                break;
        }
        if (arg0->unk63) {
            character_getCoords(character_getActiveIndex(), position);
            distance = ml_vec3f_distance_sq(arg0->unk28, position);
            if (distance < arg0->unk34) {
                alpha *= 1.0f;
            } else if (distance > arg0->unk38) {
                alpha *= 0.0f;
            } else {
                alpha *= ml_map_f(distance, arg0->unk34, arg0->unk38, 1.0f, 0.0f);
            }
        } else {
            alpha *= 1.0f;
        }
        graphics_drawViewportColorOverlay(arg1, arg0->unk54 * alpha, arg0->unk48);
    }
}

s32 sumumbofx_getParticleAlpha(Struct_sumumbofx *arg0) {
    return 255.0f - arg0->opacity * (arg0->unk8 / arg0->count) * 255.0f;
}

void sumumbofx_setLightPosition(Struct_sumumbofx *arg0, f32 position[3]) {
    light_setPosition(arg0->lightId, position);
}

void sumumbofx_updateLightColors(Struct_sumumbofx *arg0) {
    u32 color[3];
    Struct_sumumbofx_color black = D_808014DC_sumumbofx;

    ml_lerpColor(color, black.v, arg0->unk3C, arg0->opacity);
    light_setColors(arg0->lightId, color);
}

void sumumbofx_createLight(Struct_sumumbofx *arg0, f32 position[3], f32 *arg2, s32 color[3]) {
    ml_vec3i_copy(arg0->unk3C, color);
    arg0->lightId = light_createNew();
    sumumbofx_updateLightColors(arg0);
    sumumbofx_setLightPosition(arg0, position);
    light_setRange(arg0->lightId, arg2);
}

void sumumbofx_freeLight(Struct_sumumbofx *arg0) {
    light_free(arg0->lightId);
}

void sumumbofx_updateFade(Struct_sumumbofx *arg0) {
    f32 volume;
    f32 fadeOut;
    f32 fadeIn;
    f32 position[3];
    f32 distance;
    s32 character;

    switch (arg0->unk60_25) {
        case 2:
            fadeOut = 1.0f - sumumbofx_getFadeProgress(arg0);
            arg0->unk60_24 = fadeOut != arg0->opacity;
            arg0->opacity = fadeOut;
            break;
        case 1:
            fadeIn = sumumbofx_getFadeProgress(arg0);
            arg0->unk60_24 = fadeIn != arg0->opacity;
            arg0->opacity = fadeIn;
            break;
    }
    if (arg0->unk61 && arg0->opacity > 0.1f && arg0->unk62 == 2) {
        if (arg0->unk63) {
            character = character_getActiveIndex();
            character_getCoords(character, position);
            distance = ml_vec3f_distance_sq(arg0->unk28, position);
            if (distance < arg0->unk34) {
                volume = 1.0f;
            } else if (distance > arg0->unk38) {
                volume = 0.0f;
            } else {
                volume = ml_map_f(distance, arg0->unk34, arg0->unk38, 1.0f, 0.0f);
            }
        } else {
            volume = 1.0f;
        }
        comusic_fadeTrack(0x1C, arg0->opacity * 20000.0f * volume, 500);
    }
    arg0->unk61 = 0;
    timer_reachedZero(&arg0->unk10);
    if (arg0->unk60_24) {
        arg0->unk60_24 = FALSE;
        if (arg0->lightId != 0) {
            sumumbofx_updateLightColors(arg0);
        }
    }
}

void sumumbofx_startFadeIn(Struct_sumumbofx *arg0, f32 arg1) {
    arg0->unk60_25 = 1;
    sumumbofx_setFadeDuration(arg0, arg1);
}

void sumumbofx_startFadeOut(Struct_sumumbofx *arg0, f32 arg1) {
    arg0->unk60_25 = 2;
    sumumbofx_setFadeDuration(arg0, arg1);
}

void sumumbofx_startParticleAnimation(Struct_sumumbofx *arg0, f32 arg1) {
    arg0->unk60_25 = 0;
    sumumbofx_setFadeDuration(arg0, arg1);
}

void sumumbofx_startParticlePulse(Struct_sumumbofx *arg0, f32 arg1) {
    arg0->unk60_25 = 3;
    sumumbofx_setFadeDuration(arg0, arg1);
}

void sumumbofx_setSoundMode(Struct_sumumbofx *arg0, s32 arg1) {
    arg0->unk62 = arg1;
}

void sumumbofx_setFadeDuration(Struct_sumumbofx *arg0, f32 arg1) {
    arg0->unk10 = arg1;
    arg0->unk14 = arg1;
}

f32 sumumbofx_getSize(Struct_sumumbofx *arg0) {
    return arg0->unk10;
}

f32 sumumbofx_getOpacity(Struct_sumumbofx *arg0) {
    return arg0->opacity;
}

void sumumbofx_setOpacity(Struct_sumumbofx *arg0, f32 arg1) {
    arg0->opacity = arg1;
}

void sumumbofx_setParticleScale(Struct_sumumbofx *arg0, f32 arg1) {
    arg0->unkC = arg1;
}

void sumumbofx_setLightParameters(Struct_sumumbofx *arg0, s32 arg1, s32 *arg2) {
    void *unused = &arg1;

    arg0->unk54 = arg1;
    ml_vec3i_copy(arg0->unk48, arg2);
}

f32 sumumbofx_getFadeProgress(Struct_sumumbofx *arg0) {
    return 1.0f - (arg0->unk10 / arg0->unk14);
}

s32 sumumbofx_isSizeZero(Struct_sumumbofx *arg0) {
    return sumumbofx_getSize(arg0) <= 0.0f;
}

void sumumbofx_setSoundFalloff(Struct_sumumbofx *arg0, f32 position[3], f32 arg2, f32 arg3) {
    arg0->unk63 = 1;
    ml_vec3f_copy(arg0->unk28, position);
    arg0->unk34 = arg2 * arg2;
    arg0->unk38 = arg3 * arg3;
}
