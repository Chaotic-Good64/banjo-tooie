#include "core2/1E95650.h"
void gfx_getScissor(s32 *);
void gfx_fillRect(Gfx **, s32, s32, s32, s32, s32, s32, s32);
extern Gfx D_8011A730[];

typedef struct {
    u8 pad0[6];
    s16 position[3];
    f32 unkC;
    f32 unk10[3];
    f32 unk1C; // time
    u8 pad20[0xC];
    s16 unk2C; // frame of the animation, 8.8
    u8 pad2E[2];
    s16 unk30; // size, 8.8
    u8 pad32[7];
    u8 unk39_7 : 1;
    u8 pad39_0 : 7;
    u8 pad3A[2];
} Struct_800BBD60_particle;

typedef struct {
    u16 unk0;
    u16 unk2;
    u8 pad4[8];
    s16 position[3];
    u8 pad12[0x41];
    u8 unk53;
    u8 pad54[8];
    f32 unk5C; // how long one pulse of the size takes
    f32 unk60[3];
    f32 unk6C[3];
    u8 pad78[8];
    u8 unk80[3];
    u8 unk83;
    u8 pad84[8];
    Struct_800BBD60_particle *unk8C;
    Struct_800BBD60_particle *unk90;
} Struct_800BBD60;

f32 mlAbsF(f32);
f32 ml_remainder_f(f32, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void draw_setEnvironmentColor(s32, s32, s32);
void draw_setColorDither(s32);
void draw_setDistanceCheck(s32);
void draw_setPrimitiveColor(s32, s32, s32);
void draw_setRotation(f32);
void draw_setRenderMode(u32);
void draw_setImageRenderState(GraphicsBuffers *, ImageStruct *);
s32 draw_drawImageAtPosition(GraphicsBuffers *, s32, s32, f32 *, f32 *, s32);
s32 draw_drawRotatedImageAtPosition(GraphicsBuffers *, s32, s32, f32 *, f32 *, f32 *, s32);
void draw_finishImage(GraphicsBuffers *);
void particleEmitter_drawSpriteParticles(Struct_800BBD60 *, GraphicsBuffers *);

void particleEmitter_drawModelParticles(Struct_800BBD60 *arg0, s32 arg1) {
    s32 model;
    f32 position[3];
    Struct_800BBD60_particle *particle;

    model = (s32)asset_load(arg0->unk2);

    for (particle = arg0->unk8C; particle < arg0->unk90; particle++) {
        position[0] = particle->position[0] + arg0->position[0];
        position[1] = particle->position[1] + arg0->position[1];
        position[2] = particle->position[2] + arg0->position[2];
        modelRender_setEnvColorAndAlpha(arg0->unk80[0], arg0->unk80[1], arg0->unk80[2], (u32) arg0->unk83 * particle->unkC);
        func_800DF830(arg0->unk53);
        particle->unk39_7 |= modelRender_drawModel(position, particle->unk10, particle->unk30 * 0.00390625f, NULL, model) ? 1 : 0;
    }
}

// Makes the size pulse with time.
void particleEmitter_applyScalePulse(Struct_800BBD60 *arg0, f32 time, f32 scale[3]) {
    f32 half;
    f32 phase;
    s32 i;

    half = arg0->unk5C * 0.5f;
    for (i = 0; i < 3; i++) {
        if (arg0->unk6C[i] != 0.0f) {
            phase = mlAbsF(ml_remainder_f(arg0->unk60[i] + time, arg0->unk5C) - half);
            scale[i] *= ml_map_f(phase, 0.0f, half, 1.0f - arg0->unk6C[i], arg0->unk6C[i] + 1.0f);
        }
    }
}

void particleEmitter_drawSpriteParticles(Struct_800BBD60 *arg0, GraphicsBuffers *arg1) {
    s32 flag;
    f32 position[3];
    f32 rotation[3];
    f32 scale[3];
    ImageStruct *image;
    Struct_800BBD60_particle *particle;

    image = asset_load(arg0->unk2);
    flag = (arg0->unk0 & 0x800) ? 1 : 0;
    if (!(arg0->unk0 & 0x20) && !(arg0->unk80[0] == 0xFF && arg0->unk80[1] == 0xFF && arg0->unk80[2] == 0xFF && arg0->unk83 == 0xFF)) {
        draw_setRenderMode(arg0->unk53);
        draw_setPrimitiveColor(arg0->unk80[0], arg0->unk80[1], arg0->unk80[2]);
        draw_setEnvironmentColor((arg0->unk80[0] < 8) ? 0 : arg0->unk80[0] - 8, (arg0->unk80[1] < 8) ? 0 : arg0->unk80[1] - 8, (arg0->unk80[2] < 8) ? 0 : arg0->unk80[2] - 8);
        draw_setColorDither(0);
    } else {
        draw_setRenderMode(arg0->unk53 ? 2 : 0);
    }
    draw_setDistanceCheck((arg0->unk0 & 0x200) ? 1 : 0);
    draw_setImageRenderState(arg1, image);
    if (arg0->unk0 & 1) {
        ml_vec3f_assign_value(rotation, 90.0f, 0.0f, 0.0f);
    }
    for (particle = arg0->unk8C; particle < arg0->unk90; particle++) {
        position[0] = particle->position[0] + arg0->position[0];
        position[1] = particle->position[1] + arg0->position[1];
        position[2] = particle->position[2] + arg0->position[2];
        scale[0] = scale[1] = scale[2] = particle->unk30 * 0.00390625f;
        if (arg0->unk5C != 0.0f) {
            particleEmitter_applyScalePulse(arg0, particle->unk1C, scale);
        }
        if (arg0->unk0 & 1) {
            particle->unk39_7 |= draw_drawRotatedImageAtPosition(arg1, particle->unk2C >> 8, flag, position, rotation, scale, (s32) ((u32) arg0->unk83 * particle->unkC));
        } else {
            draw_setRotation(particle->unk10[2]);
            particle->unk39_7 |= draw_drawImageAtPosition(arg1, particle->unk2C >> 8, flag, position, scale, (s32) ((u32) arg0->unk83 * particle->unkC));
        }
    }
    draw_finishImage(arg1);
}

void particleEmitter_draw(void *arg0, GraphicsBuffers *arg1, s32 arg2) {
    if (((*(u16 *)arg0 & 4) ^ arg2) == 0) {
        switch (((u8 *)arg0)[0xA]) {
            case 0:
                particleEmitter_drawModelParticles(arg0, arg1);
                break;
            case 7:
                particleEmitter_drawSpriteParticles(arg0, arg1);
                break;
        }
    }
}

void particleEmitter_drawBothPasses(s32 arg0, s32 arg1) {
    particleEmitter_draw(arg0, arg1, 4);
    particleEmitter_draw(arg0, arg1, 0);
}

void* particleEmitter_defrag(void* arg0) 
{
    return defrag(arg0);
}
void gfx_fillScissorRect(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp28[4];
    gfx_getScissor(sp28);
    gfx_fillRect(arg0, sp28[0], sp28[1], sp28[2], sp28[3], arg1, arg2, arg3);
}

// Fills a rectangle of the screen with one color.
void gfx_fillRect(Gfx **gfx, s32 x, s32 y, s32 width, s32 height, s32 red, s32 green, s32 blue) {
    gSPDisplayList((*gfx)++, OS_K0_TO_PHYSICAL(D_8011A730));
    gDPSetFillColor((*gfx)++, (GPACK_RGBA5551(red, green, blue, 1) << 16) | GPACK_RGBA5551(red, green, blue, 1));
    gDPScisFillRectangle((*gfx)++, x, y, x + width - 1, y + height - 1);
}

void gfx_clearRect(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    gfx_fillRect(arg0, arg1, arg2, arg3, arg4, 0, 0, 0);
}

// Resets a rectangle of the depth buffer.
void gfx_clearDepthRect(Gfx **gfx, s32 x, s32 y, s32 width, s32 height) {
    gSPDisplayList((*gfx)++, OS_K0_TO_PHYSICAL(D_8011A730));
    gDPSetFillColor((*gfx)++, (GPACK_ZDZ(G_MAXFBZ, 0) << 16) | GPACK_ZDZ(G_MAXFBZ, 0));
    gDPScisFillRectangle((*gfx)++, x, y, x + width - 1, y + height - 1);
}
