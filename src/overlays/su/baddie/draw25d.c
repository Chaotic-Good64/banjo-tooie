#include "common.h"

typedef struct {
    u8 pad0[0x7E];
    u8 unk7E_7 : 3;
    u8 unk7E_4 : 1;
    u8 unk7E_3 : 4;
} Struct_draw25d;

void subaddiedraw25d_entrypoint_0(Struct_draw25d *arg0) {
    arg0->unk7E_4 = 1;
}

typedef struct {
    u8 pad0[8];
    u32 pad8_16 : 16;
    u32 unk8_11 : 5;
    u32 pad8_6 : 5;
    u32 unk8_5 : 1;
    u32 pad8_0 : 5;
} Struct_draw25d_1_info;

typedef struct {
    Struct_draw25d_1_info *info;
} Struct_draw25d_1_marker;

typedef struct {
    Struct_draw25d_1_marker *marker;
    f32 position[3];
    u8 pad10[0x28];
    f32 scale;
    u8 pad3C[8];
    f32 rotation[3];
    u8 pad50[0x28];
    u32 unk78_18 : 14;
    u32 unk78_16 : 2;
    u32 unk78_2 : 14;
    u32 unk78_1 : 1;
    u32 unk78_0 : 1;
    u8 pad7C[0x1C];
    u8 unk98;
    u8 unk99;
    u8 unk9A;
    u8 unk9B;
} Struct_draw25d_1;

void subaddiedraw25d_updateDrawDistance();
void draw_drawScaledImageAtPosition(Gfx **, s32, s32, s32, f32 *, f32 *);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
s32 func_80103AE4(Struct_draw25d_1_marker *);
void draw_setAlpha(s32);
void draw_setRenderMode(u32);
void _subaddiedraw25d_entrypoint_0();
s32 image_getFormat(s32);
void draw_setPrimitiveColor(s32, s32, s32);
void draw_setDrawCallback(void (*)(), void *);
void draw_drawRotatedImage(Gfx **, s32, s32, s32, f32 *, f32 *, f32 *);

void subaddiedraw25d_drawActor(Struct_draw25d_1 *this, Gfx **gfx) {
    f32 scale[3];
    f32 rotation[3];
    Struct_draw25d_1_marker *marker;
    s32 model;

    marker = this->marker;
    model = func_80103AE4(marker);
    scale[0] = scale[1] = scale[2] = this->scale;
    ml_vec3f_assign_value(rotation, this->rotation[0], this->rotation[1], 0.0f);
    if (this->unk78_16) {
        draw_setAlpha(this->unk9B);
        draw_setRenderMode(1);
    } else if (image_getFormat(model) & 0xB00) {
        draw_setRenderMode(1);
    } else {
        draw_setRenderMode(3);
    }
    if (this->unk78_1) {
        draw_setPrimitiveColor(this->unk98, this->unk99, this->unk9A);
    }
    subaddiedraw25d_updateDrawDistance(this);
    draw_setDrawCallback(_subaddiedraw25d_entrypoint_0, this);
    draw_drawRotatedImage(gfx, model, marker->info->unk8_11, marker->info->unk8_5, this->position, rotation, scale);
}

void subaddiedraw25d_draw(Struct_draw25d_1 *this, Gfx **gfx)
{

    f32 scale[3];
    Struct_draw25d_1_marker *marker = this->marker;
    s32 model = func_80103AE4(marker);

    scale[0] = scale[1] = scale[2] = this->scale;
    if (this->unk78_16 != 0) {
        draw_setAlpha(this->unk9B);
        draw_setRenderMode(1);
    } else if (image_getFormat(model) & 0xB00) {
        draw_setRenderMode(1);
    } else {
        draw_setRenderMode(3);
    }
    if (this->unk78_1 != 0) {
        draw_setPrimitiveColor(this->unk98, this->unk99, this->unk9A);
    }
    subaddiedraw25d_updateDrawDistance(this);
    draw_setDrawCallback(_subaddiedraw25d_entrypoint_0, this);
    draw_drawScaledImageAtPosition(gfx, model, marker->info->unk8_11, marker->info->unk8_5, this->position, scale);
}


typedef struct {
    u8 pad0[0x70];
    s32 unk70;
} Struct_baddie_draw25d_arg0;

void subaddiedraw25d_updateDrawDistance(Struct_baddie_draw25d_arg0 *arg0) {
    u16 temp_a0;

    draw_setDistanceFade((u32) (arg0->unk70 << 0xB) >> 0x1F);
    temp_a0 = (*(u16 *)((s8 *)(actor_getActorData(arg0)) + 0x1A));
    if (temp_a0 != 0) {
        draw_setMaxDistance(temp_a0);
        return;
    }
    if (!((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0))) + 0x10)) & 1)) {
        draw_setMaxDistance(cube_getDrawDistance(temp_a0));
    }
}
