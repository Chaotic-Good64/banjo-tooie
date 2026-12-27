#include "core2/1EBAA10.h"

extern u8 D_8012D004;

typedef struct {
    f32 unk0[3];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    Vec2f unk34[7];
    u8 pad6C[4];
    s8 unk70;
    s8 unk71;
    s8 unk72;
    s8 unk73;
    u8 unk74;
    u8 unk75;
    s8 unk76;
    u8 unk77;
    u8 unk78;
    s8 unk79;
    s8 unk7A;
    s8 unk7B;
} UNKD_8012CF90;

extern UNKD_8012CF90 D_8012CF90[10];

//ml_translate_y_local
void camShake_addVerticalOffset(f32 dst[3], f32 src[3], f32 dy) {
    f32 vec[3];

    ml_vec3f_assign_value(vec, 0.0f, dy, 0.0f);
    ml_vec3f_rotate_pitch(vec, vec, src[0]);
    ml_vec3f_rotate_yaw(vec, vec, src[1]);
    ml_vec3f_add(dst, vec);
}

//ml_translate_z_local
void camShake_addDepthOffset(f32 dst[3], f32 src[3], f32 dz) {
    f32 vec[3];

    ml_vec3f_assign_value(vec, 0.0f, 0.0f, dz);
    ml_vec3f_rotate_pitch(vec, vec, src[0]);
    ml_vec3f_rotate_yaw(vec, vec, src[1]);
    ml_vec3f_add(dst, vec);
}

//ml_translate_x_local
void camShake_addLateralOffset(f32 dst[3], f32 src[3], f32 dx) {
    f32 vec[3];

    ml_vec3f_assign_value(vec, dx, 0.0f, 0.0f);
    ml_vec3f_rotate_pitch(vec, vec, src[0]);
    ml_vec3f_rotate_yaw(vec, vec, src[1]);
    ml_vec3f_add(dst, vec);
}

void camShake_applyOffset(s32 arg0, f32 position[3], f32 rotation[3], f32 delta)
{
    switch (arg0) {
    case 1:
        camShake_addLateralOffset(position, rotation, delta);
        return;
    case 0:
        camShake_addVerticalOffset(position, rotation, delta);
        return;
    case 2:
        camShake_addDepthOffset(position, rotation, delta);
        return;
    case 3:
        position[1] += delta;
        return;
    }
}

f32 camShake_getCurrentStrength(s32 arg0)
{
    return D_8012CF90[arg0].unk28;
}

s32 func_800E1354(s32 arg0)
{
    return D_8012CF90[arg0].unk74 != 1;
}

void camShake_setDefaults(s32 arg0)
{
    camShake_setStrength(arg0, 30.0f);
    camShake_setDecay(arg0, 0.65f);
    camShake_setFalloffRange(arg0, 1000.0f, 2000.0f);
    if (map_hasSectionFlag(0x20) != 0)
    {
        camShake_setMinFalloff(arg0, 0.0f);
        return;
    }
    camShake_setMinFalloff(arg0, 0.5f);
}

void camShake_setStrength(s32 arg0, f32 arg1)
{
    D_8012CF90[arg0].unk28 = arg1;
}

void camShake_rampStrength(s32 arg0, f32 arg1, f32 arg2)
{
    D_8012CF90[arg0].unk24 = D_8012CF90[arg0].unk28;
    D_8012CF90[arg0].unk20 = (arg1 + D_8012CF90[arg0].unk28);
    D_8012CF90[arg0].unk30 = arg2;
    D_8012CF90[arg0].unk18 = arg2;
}

void camShake_setDecay(s32 arg0, f32 arg1)
{
    D_8012CF90[arg0].unk1C = arg1;
}

void camShake_setMinFalloff(s32 arg0, f32 arg1)
{
    D_8012CF90[arg0].unk14 = arg1;
}

void camShake_setFalloffRange(s32 arg0, f32 arg1, f32 arg2)
{
    D_8012CF90[arg0].unkC = arg1;
    D_8012CF90[arg0].unk10 = arg2;
}

void camShake_setPosition(s32 arg0, f32* arg1)
{
    ml_vec3f_copy(D_8012CF90[arg0].unk0, arg1);
    D_8012CF90[arg0].unk76 = 1;
}

void camShake_setCurve(s32 arg0, void* arg1, s32 arg2)
{
    UNKD_8012CF90* obj;
    s16 num;

    obj = &D_8012CF90[arg0];
    num = ((s16*)&arg2)[1];

    obj->unk78 = num;
    rare_memcpy(obj->unk34, arg1, 8 * num);
}

// Takes a free entry, or a random one if all are in use.
s32 camShake_new(s32 arg0) {
    s32 i;
    UNKD_8012CF90 *obj;

    for (i = 0; i < 10; i++) {
        if (D_8012CF90[i].unk74 == 1) {
            break;
        }
    }
    if (i == 10) {
        i = rand_iBounded(0, 10);
    }
    obj = &D_8012CF90[i];
    obj->unk75 = arg0;
    obj->unk74 = 2;
    obj->unk77 = 0;
    return i;
}

s32 camShake_play(s32 arg0, f32 arg1, f32 arg2)
{
    s32 temp_v0;

    temp_v0 = camShake_new(arg0);
    camShake_setStrength(temp_v0, arg1);
    camShake_setDecay(temp_v0, arg2);
    return temp_v0;
}

s32 func_800E1610(s32 arg0, f32 arg1, f32 arg2, f32* arg3)
{
    s32 temp_v0;

    temp_v0 = camShake_new(arg0);
    camShake_setStrength(temp_v0, arg1);
    camShake_setDecay(temp_v0, arg2);
    camShake_setPosition(temp_v0, arg3);
    return temp_v0;
}

s32 camShake_playCurve(s32 arg0, f32 arg1, f32 arg2, f32* arg3, void* arg4, s16 arg5)
{
    s32 temp_v0;

    temp_v0 = camShake_new(arg0);
    camShake_setCurve(temp_v0, arg4, (s32)arg5);
    D_8012CF90[temp_v0].unk74 = 4;
    D_8012CF90[temp_v0].unk20 = arg1;
    D_8012CF90[temp_v0].unk30 = 0.0f;
    D_8012CF90[temp_v0].unk18 = arg2;
    if (arg1 >= 0.0f)
    {
        D_8012CF90[temp_v0].unk2C = 1.0f;
    }
    else
    {
        D_8012CF90[temp_v0].unk2C = -1.0f;
    }
    if (arg3 != NULL)
    {
        camShake_setPosition(temp_v0, arg3);
    }
    return temp_v0;
}

void camShake_stop(s32 arg0)
{
    D_8012CF90[arg0].unk74 = 1;
    D_8012CF90[arg0].unk76 = 0;
}

void camShake_stopAll(void)
{
    s32 var_s0;
    for (var_s0 = 0; var_s0 < 0xA; var_s0++)
    {
        camShake_stop(var_s0);
    }
}

void camShake_resetAll(void)
{
    s32 var_s0;
    for (var_s0 = 0; var_s0 < 0xA; var_s0++)
    {
        D_8012CF90[var_s0].unk74 = 1;
        D_8012CF90[var_s0].unk30 = 0.0f;
        D_8012CF90[var_s0].unk76 = 0;
        ml_vec3f_clear(D_8012CF90[var_s0].unk0);
        camShake_setDefaults(var_s0);
    }
}

void camShake_update(void) {
    f32 delta;
    s32 i;

    delta = time_getDelta();
    for (i = 0; i < 10; i++) {
        switch (D_8012CF90[i].unk74) {
            case 2:
                if (D_8012CF90[i].unk28 >= 0.0f) {
                    D_8012CF90[i].unk2C = 1.0f;
                } else {
                    D_8012CF90[i].unk2C = -1.0f;
                }
                D_8012CF90[i].unk74 = 3;
                D_8012CF90[i].unk77 = 0;
                break;
            case 3:
                if (D_8012CF90[i].unk30 != 0.0f) {
                    D_8012CF90[i].unk30 = ml_max_f(0.0f, D_8012CF90[i].unk30 - delta);
                    if (D_8012CF90[i].unk77) {
                        D_8012CF90[i].unk28 = ml_map_f(D_8012CF90[i].unk30, D_8012CF90[i].unk18, 0.0f, D_8012CF90[i].unk24, D_8012CF90[i].unk20);
                    }
                } else if (D_8012CF90[i].unk77) {
                    D_8012CF90[i].unk28 *= D_8012CF90[i].unk1C * D_8012CF90[i].unk1C;
                }
                D_8012CF90[i].unk2C = -D_8012CF90[i].unk2C;
                D_8012CF90[i].unk77 ^= 1;
                if (D_8012CF90[i].unk1C != 1 && mlAbsF(D_8012CF90[i].unk28) < 0.001f) {
                    camShake_stop(i);
                }
                break;
            case 4:
                if (D_8012CF90[i].unk30 < D_8012CF90[i].unk18) {
                    D_8012CF90[i].unk30 = ml_min_f(D_8012CF90[i].unk18, D_8012CF90[i].unk30 + delta);
                    D_8012CF90[i].unk28 = D_8012CF90[i].unk20 * func_800F3780(D_8012CF90[i].unk30 / D_8012CF90[i].unk18, D_8012CF90[i].unk34, D_8012CF90[i].unk78);
                    D_8012CF90[i].unk2C = -D_8012CF90[i].unk2C;
                } else {
                    camShake_stop(i);
                }
                break;
        }
    }
}

void camShake_applyToCamera(f32 position[3], f32 rotation[3]) {
    f32 scale;
    f32 origin[3];
    s32 i;

    ml_vec3f_copy(origin, position);
    for (i = 0; i < 10; i++) {
        scale = 1;
        if (D_8012CF90[i].unk74 == 1) {
            continue;
        }
        if ((u8) D_8012CF90[i].unk76) {
            scale = ml_max_f(ml_map_f(ml_vec3f_distance(origin, D_8012CF90[i].unk0), D_8012CF90[i].unkC, D_8012CF90[i].unk10, 1.0f, 0.0f), D_8012CF90[i].unk14);
            if (scale == 0) {
                continue;
            }
        }
        switch (D_8012CF90[i].unk74) {
            case 2:
                camShake_applyOffset(D_8012CF90[i].unk75, position, rotation, D_8012CF90[i].unk28 * scale);
                break;
            case 3:
            case 4:
                camShake_applyOffset(D_8012CF90[i].unk75, position, rotation, D_8012CF90[i].unk2C * D_8012CF90[i].unk28 * scale);
                break;
        }
    }
}
