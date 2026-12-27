#include "common.h"

typedef struct {
    f32 unk0;
    f32 unk4;
} Struct_chlighthalo_range;
typedef struct {
    u8 pad0[0xC];
    s32 light;
    u8 pad10[0xC];
    u8 unk1C;
} Struct_chlighthalo;

s32 map_getActiveViewport();
s32 graphics_updatePointProjection(u8, s32, f32 *, f32 *);
void _subaddiedraw25d_entrypoint_0(Actor *);
void draw_drawScaledImageAtPosition(GraphicsBuffers *, void *, s32, s32, f32 *, f32 *);
void graphics_setProjectedPosition(u8, f32 *);
void graphics_removeProjectedPoint(u8);
s32 mapModel_getLightingType();
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void draw_setRenderMode(u32);
void draw_setPrimitiveColor(s32, s32, s32);
void draw_setAlpha(s32);
void *asset_load(s32);
void _subaddiefade_setColor(Actor *, s32 *);
s32 light_createNew(void);
void spawnQueue_bundle_s32_2(s32, u32, u32, u32);
void light_setPosition(s32, f32[3]);
void light_setFlags(s32, s32);
void light_setRange(s32, f32 *);
void light_setEnabled(s32, s32);
s32 graphics_addProjectedPoint(s32);
void graphics_setProjectionTolerance(u8, f32);

void chlighthalo_update(Actor *actor);
void func_80105834(Actor *);
void chlighthalo_draw(Actor *actor, GraphicsBuffers *arg1);
void chlighthalo_free(Actor *actor);
void chlighthalo_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chlighthalo_eventHandler(Actor *actor, s32 arg1, s32 arg2);

Struct_chlighthalo_range D_808006A0_chlighthalo = { 250.0f, 400.0f };

ActorData D_808006A8_chlighthalo = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x50A,
    /*0x4*/ 0x9C7,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chlighthalo_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chlighthalo_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0,
    /*0x28*/ chlighthalo_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlighthalo_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chlighthalo_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chlighthalo_update(Actor *actor) {
    u8 id = ((Struct_chlighthalo *)actor->actorData)->unk1C;

    if (id) {
        graphics_setProjectedPosition(id, actor->position);
    }
}

void chlighthalo_free(Actor *actor) {
    u8 id = ((Struct_chlighthalo *)actor->actorData)->unk1C;

    if (id) {
        graphics_removeProjectedPoint(id);
        ((Struct_chlighthalo *)actor->actorData)->unk1C = 0;
    }
}

void chlighthalo_draw(Actor *actor, GraphicsBuffers *arg1) {
    f32 screen[2];
    s32 brightness = 0;
    s32 visible;
    f32 fadeX;
    f32 fadeY;
    f32 scale[3];

    visible = graphics_updatePointProjection(((Struct_chlighthalo *)actor->actorData)->unk1C, map_getActiveViewport(), NULL, screen);
    switch (visible) {
        case -1:
            if (actor->unk64_20) {
                fadeX = 1.0f;
                fadeY = 1.0f;
                if (screen[0] < actor->scale * -30.0f || 304.0f + actor->scale * 30.0f < screen[0]) {
                    fadeX = -1.0f;
                } else if (screen[0] <= 0.0f && actor->scale * -30.0f <= screen[0]) {
                    fadeX = ml_map_f(screen[0], 0.0f, actor->scale * -30.0f, 1.0f, 0.0f);
                } else if (304.0f <= screen[0] && screen[0] <= 304.0f + actor->scale * 30.0f) {
                    fadeX = ml_map_f(screen[0], 304.0f, 304.0f + actor->scale * 30.0f, 1.0f, 0.0f);
                }
                if (screen[1] < actor->scale * -30.0f || 228.0f + actor->scale * 30.0f < screen[1]) {
                    fadeY = -1.0f;
                } else if (screen[1] <= 0.0f && actor->scale * -30.0f <= screen[1]) {
                    fadeY = ml_map_f(screen[1], 0.0f, actor->scale * -30.0f, 1.0f, 0.0f);
                } else if (228.0f <= screen[1] && screen[1] <= 228.0f + actor->scale * 30.0f) {
                    fadeY = ml_map_f(screen[1], 228.0f, 228.0f + actor->scale * 30.0f, 1.0f, 0.0f);
                }
                if (fadeY != -1.0f && fadeY != -1.0f) {
                    brightness = (fadeX + fadeY) * 0.5f * 255.0f;
                    visible = 1;
                    break;
                }
            }
        case 0:
            brightness = actor->alpha * 0.3f;
            if (brightness != 0) {
                visible = 1;
            }
            break;
        case 1:
            brightness = 0xFF;
            break;
    }
    actor->alpha = (actor->alpha + brightness) >> 1;
    if (visible == 1) {
        _subaddiedraw25d_entrypoint_0(actor);
        ml_vec3f_assign_value(scale, actor->scale, actor->scale, actor->scale);
        draw_setRenderMode(0);
        draw_setPrimitiveColor(actor->unk98, actor->unk99, actor->unk9A);
        draw_setAlpha(actor->alpha);
        draw_drawScaledImageAtPosition(arg1, asset_load(actor->marker->unk14), 0, 0, actor->position, scale);
        actor->unk64_20 = TRUE;
    } else {
        actor->unk64_20 = FALSE;
    }
}

s32 chlighthalo_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    u32 color;
    s32 rgb[3];
    Struct_chlighthalo_range range;

    switch (arg1) {
        case 0x95:
            switch (actor->unk74_7) {
                case 0x32:
                case 0x3C:
                    color = 0xFFFF2000;
                    break;
                case 0x33:
                case 0x3D:
                    color = 0x20FF0000;
                    break;
                case 0x34:
                case 0x3E:
                    color = 0xFF202000;
                    break;
                case 0x35:
                case 0x36:
                case 0x3F:
                case 0x40:
                    color = 0x20FFFF00;
                    break;
                case 0x37:
                case 0x41:
                    color = 0xFF802000;
                    break;
                case 0x38:
                case 0x42:
                    color = 0xFF60FF00;
                    break;
                case 0x39:
                case 0x43:
                    color = 0xFFFFFF00;
                    break;
                default:
                    color = 0xFFFFFF00;
                    break;
            }
            rgb[0] = (color & 0xFF000000) >> 24; rgb[1] = (color & 0xFF0000) >> 16; rgb[2] = (color & 0xFF00) >> 8;
            _subaddiefade_setColor(actor, rgb);
            if ((s32)actor->unk74_7 < 0x3C && mapModel_getLightingType() > 0) {
                range = D_808006A0_chlighthalo;
                range.unk0 *= actor->scale;
                range.unk4 *= actor->scale;
                ((Struct_chlighthalo *)actor->actorData)->light = light_createNew();
                spawnQueue_bundle_s32_2(((Struct_chlighthalo *)actor->actorData)->light, rgb[0], rgb[1], rgb[2]);
                light_setPosition(((Struct_chlighthalo *)actor->actorData)->light, actor->position);
                light_setFlags(((Struct_chlighthalo *)actor->actorData)->light, 5);
                light_setRange(((Struct_chlighthalo *)actor->actorData)->light, &range.unk0);
                light_setEnabled(((Struct_chlighthalo *)actor->actorData)->light, 1);
            }
            ((Struct_chlighthalo *)actor->actorData)->unk1C = graphics_addProjectedPoint(1);
            graphics_setProjectedPosition(((Struct_chlighthalo *)actor->actorData)->unk1C, actor->position);
            actor->rotation[1] += 50.0f;
            graphics_setProjectionTolerance(((Struct_chlighthalo *)actor->actorData)->unk1C, 50.0f);
            actor->alpha = 0;
            actor->unk64_20 = FALSE;
            return 1;
    }
    return 0;
}

void chlighthalo_init(s32 arg0) 
{
}

ActorData* chlighthalo_getActorData()
{
    return &D_808006A8_chlighthalo;
}
