#include "common.h"

typedef struct {
    u8 pad0[0x50];
    s8 unk50;
} Struct_ch_lensflare_arg0;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    f32 unk4;
    f32 unk8;
    u8 unkC;
} Struct_chlensflare_flare;
typedef struct {
    s32 unk0;
    Struct_chlensflare_flare *unk4;
} Struct_chlensflare_8F0;

s32 _gcskyDll_hasMapSky(void);
s32 graphics_updatePointProjectionWithOutput(u8, f32 *);
f32 coords_unprojectScreenPoint(f32, f32, f32 *, f32 *);
void graphics_drawViewportColorOverlay(GraphicsBuffers *, s32, s32 *);
void draw_setImageRenderState(GraphicsBuffers *, void *);
s32 draw_drawImageAtPosition(GraphicsBuffers *, s32, s32, f32 *, f32 *, s32);
void draw_finishImage(GraphicsBuffers *);
s32 map_getCurrent(void);
s32 sky_getReferencePoint(s32, s32, f32 *);
void graphics_setProjectedPosition(u8, f32 *);
f32 mlAbsF(f32);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
void ml_vec3i_assign_value(s32[3], s32, s32, s32);
void draw_setRenderMode(u32);
void draw_setPrimitiveColor(s32, s32, s32);
void *asset_load(s32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_copy(f32 *, f32 *);
void ml_vec3f_translate_scale(f32 *, f32 *, f32);
void camera_getCoords(f32[3]);
f32 ml_vec3f_magnitude_sq(f32[3]);
void ml_vec3f_getVectorOfMagnitude(f32[3], f32[3], f32);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
void draw_setRotation(f32 arg0);

void func_80105834(Actor *);
void chlensflare_draw(Actor *actor, GraphicsBuffers *arg1);
void chlensflare_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chlensflare_eventHandler(Struct_ch_lensflare_arg0 *arg0, s32 arg1, s32 arg2);

Struct_chlensflare_flare D_808006B0_chlensflare[8] = {
    { 255, 255, 100, 200, 2.0f, 0.5f, 1 },
    { 200, 180, 60, 180, 1.5f, 0.6f, 2 },
    { 255, 255, 100, 200, 2.0f, 0.7f, 3 },
    { 200, 180, 60, 180, 1.5f, 0.8f, 2 },
    { 200, 230, 70, 200, 1.0f, 0.9f, 3 },
    { 180, 230, 230, 180, 0.8f, 0.95f, 1 },
    { 180, 230, 230, 180, 0.8f, 0.98f, 2 },
    { 255, 235, 235, 110, 0.0f, 0.0f, 0 },
};

Struct_chlensflare_flare D_80800730_chlensflare[7] = {
    { 255, 255, 100, 200, 2.0f, 0.5f, 1 },
    { 200, 180, 60, 180, 1.5f, 0.6f, 2 },
    { 255, 255, 100, 200, 2.0f, 0.7f, 3 },
    { 200, 180, 60, 180, 1.5f, 0.8f, 2 },
    { 200, 230, 70, 200, 1.0f, 0.9f, 3 },
    { 180, 230, 230, 180, 0.8f, 0.95f, 1 },
    { 255, 235, 235, 110, 0.0f, 0.0f, 0 },
};

Struct_chlensflare_flare D_808007A0_chlensflare[6] = {
    { 255, 230, 160, 230, 2.0f, 0.7f, 1 },
    { 230, 230, 160, 200, 2.0f, 0.8f, 2 },
    { 200, 200, 230, 210, 2.0f, 0.9f, 3 },
    { 240, 180, 180, 220, 2.0f, 0.95f, 1 },
    { 240, 220, 160, 210, 2.0f, 0.97f, 2 },
    { 255, 255, 230, 120, 0.0f, 0.0f, 0 },
};

Struct_chlensflare_flare D_80800800_chlensflare[8] = {
    { 255, 255, 100, 0, 2.0f, 0.5f, 1 },
    { 250, 250, 100, 180, 1.21f, 0.3f, 2 },
    { 255, 255, 50, 180, 1.06f, 0.5f, 1 },
    { 255, 255, 50, 170, 1.25f, 0.7f, 2 },
    { 255, 255, 80, 110, 1.0f, 0.96f, 3 },
    { 190, 230, 230, 0, 0.8f, 0.95f, 1 },
    { 180, 230, 230, 0, 0.8f, 0.98f, 1 },
    { 255, 255, 180, 80, 0.0f, 0.0f, 0 },
};

Struct_chlensflare_flare D_80800880_chlensflare[7] = {
    { 255, 255, 160, 205, 0.9f, 0.6f, 3 },
    { 255, 255, 100, 125, 1.01f, 0.75f, 2 },
    { 255, 255, 150, 150, 1.11f, 0.91f, 3 },
    { 255, 255, 200, 230, 1.01f, 0.96f, 1 },
    { 200, 230, 70, 0, 1.0f, 0.9f, 3 },
    { 170, 230, 230, 0, 0.8f, 0.95f, 1 },
    { 255, 255, 155, 100, 0.71f, 0.0f, 0 },
};

Struct_chlensflare_8F0 D_808008F0_chlensflare[7] = {
    { 184, D_80800730_chlensflare },
    { 256, D_80800800_chlensflare },
    { 310, D_80800880_chlensflare },
    { 353, D_80800880_chlensflare },
    { 167, D_80800880_chlensflare },
    { 423, D_808007A0_chlensflare },
    { -1, D_808006B0_chlensflare },
};

ActorData D_80800928_chlensflare = {
    /*0x0*/ 0x117,
    /*0x2*/ 0x3FE,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ NULL,
    /*0x10*/ func_80105834,
    /*0x14*/ chlensflare_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x400,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlensflare_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chlensflare_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 chlensflare_isMapSupported(void) {
    s32 i = 0;
    s32 map = map_getCurrent();

    if (!_gcskyDll_hasMapSky()) {
        return 0;
    }
    for (; D_808008F0_chlensflare[i].unk0 != -1; i++) {
        if (map == D_808008F0_chlensflare[i].unk0) {
            return 1;
        }
    }
    return 0;
}

void chlensflare_init(Actor *actor) {
    s32 map = map_getCurrent();
    Struct_chlensflare_8F0 *p = D_808008F0_chlensflare;
    s32 i = 0;
    s32 end = -1;

    while (1) {
        s32 id = p->unk0;
        p++;
        if (end == id) {
            actor_mark_delete(actor);
            return;
        }
        if (map == id) {
            actor->actorData[3] = i;
            break;
        }
        i++;
    }
    actor->actorDataf[7] = 1.01f;
}

void chlensflare_draw(Actor *actor, GraphicsBuffers *arg1) {
    f32 sun[3];
    f32 scale[3];
    f32 direction[3];
    f32 screen[2];
    f32 intensity;
    Struct_chlensflare_flare *flares;
    s32 i;
    s32 previous;
    s32 color[3];
    f32 position[3];
    s32 alpha;
    f32 difference[3];
    f32 camera[3];
    s32 unused;

    if (!sky_getReferencePoint(0, 4, sun)) {
        return;
    }
    graphics_setProjectedPosition(((Struct_ch_lensflare_arg0 *)actor)->unk50, sun);
    if (graphics_updatePointProjectionWithOutput(((Struct_ch_lensflare_arg0 *)actor)->unk50, screen) == 1 || actor->unk64_20) {
        intensity = (mlAbsF(screen[0] - 152.0f) * mlAbsF(screen[0] - 152.0f) +
                     mlAbsF(screen[1] - 114.0f) * mlAbsF(screen[1] - 114.0f)) / 19602.0f;
        if (actor->actorDataf[7] < intensity) {
            actor->actorDataf[7] *= 1.35f;
            if (intensity < actor->actorDataf[7]) {
                actor->actorDataf[7] = intensity;
            } else {
                intensity = actor->actorDataf[7];
            }
        } else {
            actor->actorDataf[7] /= 1.35f;
            if (actor->actorDataf[7] < intensity) {
                actor->actorDataf[7] = intensity;
            } else {
                intensity = actor->actorDataf[7];
            }
        }
    } else {
        if (actor->actorDataf[7] < 1.01f) {
            actor->actorDataf[7] *= 1.35f;
        }
        if (actor->actorDataf[7] > 1.0f) {
            actor->actorDataf[7] = 1.01f;
            return;
        }
        intensity = actor->actorDataf[7];
    }
    if (intensity > 1.0f) {
        return;
    }
    screen[0] = 304.0f - screen[0];
    screen[1] = 228.0f - screen[1];
    coords_unprojectScreenPoint(screen[0], screen[1], scale, direction);
    ml_getdiff_vec3f(direction, scale, sun);
    flares = D_808008F0_chlensflare[actor->actorData[3]].unk4;
    for (i = 0; flares[i].unkC != 0; i++) {
    }
    if (flares[i].unk0 != 0) {
        ml_vec3i_assign_value(color, flares[i].unk0, flares[i].unk1, flares[i].unk2);
        graphics_drawViewportColorOverlay(arg1, flares[i].unk3 * (1.0f - intensity), color);
    }
    previous = 0;
    draw_setRenderMode(0);
    i = 0;
    draw_setPrimitiveColor(flares[i].unk0, flares[i].unk1, flares[i].unk2);
    draw_setImageRenderState(arg1, asset_load(0x9D2));
    for (i = 0; flares[i].unkC != 0; i++) {
        alpha = flares[i].unk3 * (1.0f - intensity);
        if (alpha == previous) {
            alpha++;
        }
        previous = alpha;
        draw_setPrimitiveColor(flares[i].unk0, flares[i].unk1, flares[i].unk2);
        ml_vec3f_assign_value(scale, flares[i].unk4 + intensity, flares[i].unk4 + intensity, flares[i].unk4 + intensity);
        ml_vec3f_copy(position, sun);
        ml_vec3f_translate_scale(position, direction, flares[i].unk8);
        camera_getCoords(camera);
        ml_getdiff_vec3f(difference, position, camera);
        if (ml_vec3f_magnitude_sq(difference) > 400000000.0f) {
            ml_vec3f_getVectorOfMagnitude(difference, difference, 20000.0f);
            ml_vec3f_sum(position, camera, difference);
        }
        switch (flares[i].unkC) {
            case 1:
                draw_setRotation(0.0f);
                draw_drawImageAtPosition(arg1, 0, 0, position, scale, alpha);
                break;
            case 2:
                draw_setRotation(45.0f);
                draw_drawImageAtPosition(arg1, 0, 0, position, scale, alpha);
                break;
            case 3:
                draw_drawImageAtPosition(arg1, 1, 0, position, scale, alpha);
                break;
        }
    }
    draw_finishImage(arg1);
    actor->unk64_20 = FALSE;
}

s32 chlensflare_eventHandler(Struct_ch_lensflare_arg0 *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x95) {
        arg0->unk50 = graphics_addProjectedPoint(0);
        return 1;
    }
    return 0;
}

ActorData* chlensflare_getActorData()
{
    return &D_80800928_chlensflare;
}
