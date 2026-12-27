#include "common.h"
void light_setRange(s32, f32 *);

typedef struct PlayerState PlayerState;
typedef struct { u8 pad0; u8 lightId; u8 pad2[0x1A]; f32 center[3]; f32 range[3]; f32 unk34; f32 unk38; } Struct_sulightsFloat;
typedef struct { u8 pad0; u8 lightId; u8 pad2[0x1A]; f32 center[2]; u8 pad24[4]; f32 range[2]; u8 pad30[4]; f32 unk34; f32 unk38; } Struct_sulights2D;
extern s32 D_80127EF0;

typedef struct {
    u8 pad0;
    u8 lightId;
    u8 pad2[2];
    s32 center[3];
    s32 range[3];
    u8 pad1C[0x18];
    f32 unk34;
    f32 unk38;
} Struct_sulights_21C;

typedef struct {
    u8 type;
    u8 pad1[0x33];
    f32 t;
    f32 duration;
} Struct_sulights_9;

typedef struct {
    void (*update)(Struct_sulights_9 *);
    void (*done)(Struct_sulights_9 *);
} Struct_sulights_9_fn;

void sulights_updateColors(PlayerState *);
void sulights_resetTransition(s8 *arg0);
void sulights_updateRange(PlayerState *);
void sulights_jitterColors(Struct_sulights_21C *arg0);
void sulights_reverseColors(Struct_sulights_21C *light);
void sulights_reverseRange(Struct_sulightsFloat *light);
void *vector_end(s32);
void *vector_begin(s32);

Struct_sulights_9_fn D_80800A00_sulights[6] = {
    { sulights_updateColors, sulights_resetTransition },
    { sulights_updateRange, sulights_resetTransition },
    { sulights_jitterColors, NULL },
    { sulights_updateColors, sulights_reverseColors },
    { sulights_updateRange, sulights_reverseRange },
    { NULL, NULL },
};

void *sulights_createTransition(s32 type, s32 lightId) {
    u8 *item;
    u8 *end;
    if (D_80127EF0 == 0) D_80127EF0 = vector_new(0x3C, 1);
    end = vector_end(D_80127EF0);
    item = vector_begin(D_80127EF0);
    if (item < end && item[0] != 0) {
        do { item += 0x3C; } while (item < end && item[0] != 0);
    }
    if (item == end) item = vector_push_back(&D_80127EF0);
    item[0] = type;
    item[1] = lightId;
    *(f32 *)(item + 0x34) = 0.0f;
    return item;
}

void sulights_resetTransition(s8 *arg0) {
    *arg0 = 0;
}

void sulights_updateColors(PlayerState *arg0) {
    Struct_sulights_21C *light = (Struct_sulights_21C *)arg0;
    s32 colors[3];
    s32 i;
    f32 ratio = light->unk34 / light->unk38;
    for (i = 0; i < 3; i++) {
        colors[i] = (s32)(light->center[i] + light->range[i] * ratio);
    }
    light_setColors(light->lightId, colors);
}

void sulights_updateRange(PlayerState *arg0) {
    f32 ratio = ((Struct_sulightsFloat *)arg0)->unk34 / ((Struct_sulightsFloat *)arg0)->unk38;
    f32 colors[2];
    s32 i;
    for (i = 0; i < 2; i++) {
        colors[i] = ((Struct_sulightsFloat *)arg0)->center[i] + ((Struct_sulightsFloat *)arg0)->range[i] * ratio;
    }
    light_setRange(((Struct_sulightsFloat *)arg0)->lightId, colors);
}

f32 rand_f(void);
void light_getColor(s32, s32 *);

void sulights_jitterColors(Struct_sulights_21C *arg0) {
    s32 i;
    s32 color[3];
    f32 sign;

    sign = (rand_f() > 0.5f) ? 1.0f : -1.0f;
    light_getColor(arg0->lightId, color);
    for (i = 0; i < 3; i++) {
        color[i] = sign * (arg0->unk38 * arg0->range[i] * arg0->unk34) + color[i];
        if (arg0->range[i] + arg0->center[i] < color[i]) {
            color[i] = arg0->range[i] + arg0->center[i];
        }
        if (color[i] < arg0->center[i] - arg0->range[i]) {
            color[i] = arg0->center[i] - arg0->range[i];
        }
    }
    light_setColors(arg0->lightId, color);
    arg0->unk34 = 0.0f;
}

void sulights_reverseColors(Struct_sulights_21C *light) {
    s32 i;
    light->unk34 = 0.0f;
    for (i = 0; i < 3; i++) {
        light->center[i] = light->range[i] + light->center[i];
        light->range[i] = light->range[i] * -1;
    }
}

void sulights_reverseRange(Struct_sulightsFloat *light) {
    s32 i;
    light->unk34 = 0.0f;
    for (i = 0; i < 2; i++) {
        light->center[i] += light->range[i];
        light->range[i] *= -1.0f;
    }
}

void ml_vec3i_copy(s32 *, s32 *);

void sulights_setColorTransition(s32 arg0, s32 *arg1, s32 *arg2, f32 arg3) {
    s32 i;
    Struct_sulights_21C *light = (Struct_sulights_21C *)sulights_createTransition(1, arg0);

    light->unk38 = (arg3 < 0.001f) ? 0.001f : arg3;
    ml_vec3i_copy(light->center, arg1);
    for (i = 0; i < 3; i++) {
        light->range[i] = arg2[i] - arg1[i];
    }
    light_setColors(arg0, arg1);
}

void light_getColor(s32, s32*);

void sulights_fadeToColors(s32 arg0, s32 *arg1, f32 arg2) {
    u8 pad_stack[8];
    s32 sp1C;

    light_getColor(arg0, &sp1C);
    sulights_setColorTransition(arg0, &sp1C, arg1, arg2);
}

void light_setRange(s32, f32 *);

void sulights_setRangeTransition(s32 arg0, f32 *arg1, f32 *arg2, f32 arg3) {
    u8 *p = (u8 *)sulights_createTransition(2, arg0);
    s32 i;

    *(f32 *)(p + 0x38) = (arg3 < 0.001f) ? 0.001f : arg3;
    for (i = 0; i < 2; i++) {
        ((f32 *)(p + 0x1C))[i] = arg1[i];
        ((f32 *)(p + 0x28))[i] = arg2[i] - arg1[i];
    }
    light_setRange(arg0, arg1);
}

void light_getRange(s32, f32 *);

void sulights_fadeToRange(s32 arg0, f32 *arg1, f32 arg2) {
    f32 sp18[2];

    light_getRange(arg0, sp18);
    sulights_setRangeTransition(arg0, sp18, arg1, arg2);
}

void sulights_setColorJitter(s32 arg0, s32 *arg1, s32 *arg2, f32 arg3) {
    s32 *p = (s32 *)sulights_createTransition(3, arg0);

    *(f32 *)&p[0xE] = 4.0f / ((arg3 < 0.001f) ? 0.001f : arg3);
    p[1] = arg1[0];
    p[2] = arg1[1];
    p[3] = arg1[2];
    p[4] = arg2[0];
    p[5] = arg2[1];
    p[6] = arg2[2];
    light_setColors(arg0, arg1);
}

void sulights_setColorPulse(s32 arg0, s32 *arg1, s32 *arg2, f32 arg3) {
    s32 *p = (s32 *)sulights_createTransition(4, arg0);
    s32 i;

    *(f32 *)&p[0xE] = (arg3 < 0.001f) ? 0.001f : arg3 * 0.5f;
    p[1] = arg1[0];
    p[2] = arg1[1];
    p[3] = arg1[2];
    for (i = 0; i < 3; i++) {
        p[i + 4] = arg2[i] - arg1[i];
    }
    light_setColors(arg0, arg1);
}

void sulights_setRangePulse(s32 arg0, f32 *center, f32 *max, f32 duration) {
    s32 i;
    Struct_sulights2D *light = sulights_createTransition(5, arg0);
    light->unk38 = (duration < 0.001f) ? 0.001f : duration * 0.5f;
    for (i = 0; i < 2; i++) {
        light->center[i] = center[i];
        light->range[i] = max[i] - center[i];
    }
    light_setRange(arg0, center);
}

typedef struct { u8 type; u8 lightId; u8 pad2[0x3A]; } Struct_sulights_entrypoint_7;
extern s32 D_80127EF0;
void sulights_resetTransition(s8 *);
void sulights_removeLight(s32 arg0) {
    Struct_sulights_entrypoint_7 *item;
    Struct_sulights_entrypoint_7 *end;
    if (D_80127EF0 != 0) {
        end = vector_end(D_80127EF0);
        item = vector_begin(D_80127EF0);
        for (; item < end; item++) {
            if (item->type != 0 && item->lightId == arg0) {
                sulights_resetTransition((s8 *)item);
            }
        }
    }
}

extern s32 D_80127EF0;

void sulights_free(void) {
    if (D_80127EF0 != 0) {
        vector_free(D_80127EF0);
        D_80127EF0 = 0;
    }
}

f32 time_getDelta(void);

void sulights_update(void) {
    f32 dt = time_getDelta();
    Struct_sulights_9 *end = vector_end(D_80127EF0);
    Struct_sulights_9 *e;

    for (e = vector_begin(D_80127EF0); e < end; e++) {
        if (e->type) {
            e->t += dt;
            if (e->duration < e->t) {
                e->t = e->duration;
            }
            D_80800A00_sulights[e->type - 1].update(e);
            if (e->duration <= e->t && D_80800A00_sulights[e->type - 1].done != NULL) {
                D_80800A00_sulights[e->type - 1].done(e);
            }
        }
    }
}
