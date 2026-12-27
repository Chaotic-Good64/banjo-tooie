#include "common.h"

typedef struct { u8 pad0[0x18]; s16 unk18; u8 pad1A; u8 unk1B; } Struct_suflamefx_0_mem;
void suflamefx_initMemory(Actor *arg0, s32 arg1, s32 arg2, s16 arg3) {
    Struct_suflamefx_0_mem *mem;
    actor_resizeAdditionalMem(arg0, arg1, arg2 * 0x30 + 0x20);
    mem = actor_getAdditionalMem(arg0, arg1);
    mem->unk18 = arg3;
    mem->unk1B = arg2;
}

void suflamefx_freeMemory(s32 arg0, s32 arg1) {
    actor_resizeAdditionalMem(arg0, arg1, 0);
}

f32 time_getDelta(void);
void suflamefx_spawnFlame();

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18[3];
    f32 unk24;
    f32 unk28;
    u8 unk2C;
} Struct_suflamefx_2_b;

typedef struct {
    u8 pad0[0x10];
    f32 unk10;
    f32 unk14;
    u8 pad18[2];
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
    u8 unk1D;
    Struct_suflamefx_2_b unk20[1];
} Struct_suflamefx_2_a;

void suflamefx_update(Struct_suflamefx_2_a *arg0, f32 *arg1) {
    s32 i;
    Struct_suflamefx_2_b *flame;
    f32 dt;

    dt = time_getDelta();
    flame = arg0->unk20;
    for (i = 0; i < arg0->unk1B; i++, flame++) {
        if (flame->unk28 > 0.05f) {
            flame->unkC[1] += flame->unk24 * dt;
            flame->unkC[0] *= arg0->unk10;
            flame->unkC[2] *= arg0->unk10;
            flame->unk28 += arg0->unk14;
        } else if (arg0->unk1C == 1) {
            flame->unk28 = 0.0f;
        } else {
            suflamefx_spawnFlame(arg0, flame, arg1);
        }
        if (arg0->unk1A == 0xFF) {
            if (flame->unk2C >= arg0->unk1D) {
                flame->unk2C = 0;
            } else {
                flame->unk2C++;
            }
        }
        ml_vec3f_sum(flame->unk18, flame->unk0, flame->unkC);
    }
}

void ml_vec3f_assign_value(f32 *, f32, f32, f32);
s32 coords_isSphereVisible(f32 *, f32);
void *asset_load(s32);
void draw_setRenderMode(u32);
void draw_setImageRenderState(Gfx **, void *);
s32 draw_drawImageAtPosition(Gfx **, s32, s32, f32 *, f32 *, s32);
void draw_finishImage(Gfx **);

void suflamefx_draw(Struct_suflamefx_2_a *arg0, Gfx **arg1) {
    f32 sp54[3];
    s32 i;
    Struct_suflamefx_2_b *flame;

    flame = arg0->unk20;
    if (coords_isSphereVisible(arg0->unk20[0].unk18, 250.0f) != 0) {
        void *asset = asset_load(*(s16 *)arg0->pad18);

        draw_setRenderMode(1);
        draw_setImageRenderState(arg1, asset);
        for (i = 0; i < arg0->unk1B; i++, flame++) {
            if (flame->unk28 > 0.05f) {
                ml_vec3f_assign_value(sp54, flame->unk28, flame->unk28, flame->unk28);
                draw_drawImageAtPosition(arg1, flame->unk2C, 0, flame->unk18, sp54, 0xFF);
            }
        }
        draw_finishImage(arg1);
    }
}

void suflamefx_stopFlameSpawning(u8 *arg0) {
    *(u8 *)(arg0 + 0x1C) = 0x1;
}

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
} Struct_su_flamefx_arg0;

void suflamefx_setVerticalAccelerationRange(Struct_su_flamefx_arg0 *arg0, f32 arg1, f32 arg2) {
    arg0->unkC = (s16) (s32) arg1;
    arg0->unkE = (s16) (s32) arg2;
}

void suflamefx_setSizeStep(u8 *arg0, f32 arg1) {
    *(f32 *)(arg0 + 0x14) = arg1;
}

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    s16 unkC;
    s16 unkE;
    f32 unk10;
    f32 unk14;
    s16 unk18;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
    u8 unk1D;
    u8 pad1E[2];
    u8 unk20[1][0x30];
} Struct_suflamefx_7;

f32 rand_fBounded(f32, f32);
void *asset_load(s32);
s16 image_getFrameCount(void *);

void suflamefx_configure(Struct_suflamefx_7 *arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4, u8 arg5, f32 arg6) {
    s32 i;
    u8 *flame;

    arg0->unk8 = arg2;
    arg0->unk4 = arg3;
    arg0->unk0 = arg4;
    arg0->unk1A = arg5;
    arg0->unk10 = arg6;
    arg0->unkC = 100;
    arg0->unkE = 200;
    arg0->unk14 = -0.03f;
    arg0->unk1C = 0;
    if (arg0->unk1A == 0xFF) {
        arg0->unk1D = image_getFrameCount(asset_load(arg0->unk18)) - 1;
    } else {
        arg0->unk1D = 0xFF;
    }
    flame = arg0->unk20[0];
    for (i = 0; i < arg0->unk1B; i++, flame += 0x30) {
        suflamefx_spawnFlame(arg0, flame, arg1);
        *(f32 *)(flame + 0x28) = rand_fBounded(0.0f, arg0->unk4);
    }
}

f32 rand_fBounded(f32, f32);
s32 rand_iBounded(s32, s32);
void camera_getCoords(f32[3]);
f32 ml_getYawBetween(f32[3], f32[3]);
void ml_getHorizontalOffsetByYaw(f32[3], f32, f32);

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    s16 unkC;
    s16 unkE;
    u8 pad10[0xA];
    u8 unk1A;
    u8 pad1B[2];
    u8 unk1D;
} Struct_suflamefx_428_a;

typedef struct {
    f32 unk0[3];
    f32 unkC[1];
    f32 unk10;
    u8 pad14[0x10];
    f32 unk24;
    f32 unk28;
    u8 unk2C;
} Struct_suflamefx_428_b;

void suflamefx_spawnFlame(Struct_suflamefx_428_a *arg0, Struct_suflamefx_428_b *arg1, f32 *arg2) {
    f32 sp2C[3];
    f32 yaw;

    arg1->unk10 = rand_fBounded(0.0f, 20.0f);
    arg1->unk24 = rand_fBounded(arg0->unkC, arg0->unkE);
    arg1->unk28 = rand_fBounded(arg0->unk8, arg0->unk4);
    arg1->unk2C = (arg0->unk1A == 0xFF) ? rand_iBounded(0, arg0->unk1D) : arg0->unk1A;
    ml_vec3f_copy(arg1->unk0, arg2);
    camera_getCoords(sp2C);
    yaw = ml_getYawBetween(arg1->unk0, sp2C);
    ml_getHorizontalOffsetByYaw(arg1->unkC, rand_fBounded(-90.0f, 90.0f) + yaw, arg0->unk0);
}
