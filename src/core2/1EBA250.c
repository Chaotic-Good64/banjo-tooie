#include "types.h"
#include "memory.h"

#include "core2/1EBA250.h"
#include "core2/1EC8070.h"

// TODO move these to a math header.
void ml_quat_multiply(f32[4], f32[4], f32[4]);
void ml_quat_fromEulerZYX(f32[4], f32[4]);
void vec4f_slerp(f32[4], f32[4], f32[4], f32);
void vec4f_slerpShortest(f32[4], f32[4], f32[4], f32);

s16 heap_allocHandle(s32, s32);
Unkfunc_800E0960_1* heap_getHandlePointer(s16);
void heap_freeHandle(s16);

void* boneList_new(s32 arg0) {
    void* sp18;
    Unkfunc_800E0960_1* temp_v0;

    temp_v0 = (Unkfunc_800E0960_1*)heap_alloc(arg0 * sizeof(Unkfunc_800E0960_2) + sizeof(Unkfunc_800E0960_1));
    sp18 = temp_v0;
    temp_v0->unk0 = (Unkfunc_800E0960_2* )&temp_v0[1];
    temp_v0->unk6 = (s16) arg0;
    temp_v0->unkC = 0.0f;
    boneList_reset(temp_v0);
    return temp_v0;
}

s16 boneList_newHandle(s32 arg0) {
    Unkfunc_800E0960_1* temp_v0_2;
    s16 temp_v0;

    temp_v0 = heap_allocHandle(3, arg0 * sizeof(Unkfunc_800E0960_2) + sizeof(Unkfunc_800E0960_1));
    temp_v0_2 = boneList_getFromHandle(temp_v0);
    temp_v0_2->unk0 = (Unkfunc_800E0960_2* )&temp_v0_2[1];
    temp_v0_2->unk6 = (s16) arg0;
    temp_v0_2->unkC = 0.0f;
    boneList_reset(temp_v0_2);
    return temp_v0;
}

Unkfunc_800E0960_1* boneList_getFromHandle(s16 arg0) {
    return heap_getHandlePointer(arg0);
}

void boneList_free(void* arg0) {
    heap_free(arg0);
}

void boneList_freeHandle(s16 arg0) {
    heap_freeHandle(arg0);
}

void boneList_defrag(Unkfunc_800E0960_1* arg0) {
    Unkfunc_800E0960_1* temp_v0;

    temp_v0 = (Unkfunc_800E0960_1*)defrag(arg0);
    temp_v0->unk0 = (Unkfunc_800E0960_2* )&temp_v0[1];
}

void boneList_relinkEntries(Unkfunc_800E0960_1* arg0) {
    arg0->unk0 = (Unkfunc_800E0960_2* )&arg0[1];
}

void boneList_reset(Unkfunc_800E0960_1* arg0) {
    arg0->unk10[1] = 0;
    arg0->unk10[2] = 0;
    arg0->unk10[3] = 0;
    arg0->unk10[0] = 0;
    arg0->unk4 = 0;
    arg0->unk8 = 0;
    arg0->unk9 = 0;
    arg0->unkA = 0;
}

void boneList_setBlend(Unkfunc_800E0960_1* arg0, f32 arg1) {
    arg0->unkC = arg1;
}

void boneList_addRotation(Unkfunc_800E0960_1* arg0, u8 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    Unkfunc_800E0960_2* temp_v1;

    if (arg0->unk4 < arg0->unk6) {
        temp_v1 = &arg0->unk0[arg0->unk4++];
        temp_v1->unk0 = arg2;
        temp_v1->unk4[0] = arg3;
        temp_v1->unk4[1] = arg4;
        temp_v1->unk4[2] = arg5;
        temp_v1->unk11 = 0;
        temp_v1->unk10 = arg1;
        arg0->unk10[arg1 >> 5] |= 1 << (arg1 & ((1 << 5) - 1));
        arg0->unk8 = 1;
    }
}

void boneList_addScale(Unkfunc_800E0960_1* arg0, u8 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    Unkfunc_800E0960_2* temp_v1;

    if (arg0->unk4 < arg0->unk6) {
        temp_v1 = &arg0->unk0[arg0->unk4++];
        temp_v1->unk0 = arg2;
        temp_v1->unk4[0] = arg3;
        temp_v1->unk4[1] = arg4;
        temp_v1->unk4[2] = arg5;
        temp_v1->unk11 = 3;
        temp_v1->unk10 = arg1;
        arg0->unk10[arg1 >> 5] |= 1 << (arg1 & ((1 << 5) - 1));
        arg0->unk9 = 1;
    }
}

void boneList_addTranslation(Unkfunc_800E0960_1* arg0, u8 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    Unkfunc_800E0960_2* temp_v1;

    if (arg0->unk4 < arg0->unk6) {
        temp_v1 = &arg0->unk0[arg0->unk4++];
        temp_v1->unk0 = arg2;
        temp_v1->unk4[0] = arg3;
        temp_v1->unk4[1] = arg4;
        temp_v1->unk4[2] = arg5;
        temp_v1->unk11 = 6;
        temp_v1->unk10 = arg1;
        arg0->unk10[arg1 >> 5] |= 1 << (arg1 & ((1 << 5) - 1));
        arg0->unkA = 1;
    }
}

void boneList_applyRotations(Unkfunc_800E0960_1* arg0, u8 arg1, f32 arg2[4]) {
    f32 temp_f20;
    s32 i;
    f32 sp78[4];
    f32 sp68[4];
    f32 sp5C[3];
    Unkfunc_800E0960_2* temp_v0;

    for (i = 0; i < arg0->unk4; i++) {
        temp_v0 = &arg0->unk0[i];
        if (temp_v0->unk10 == arg1 && temp_v0->unk11 == 0) {
            temp_f20 = temp_v0->unk0 * arg0->unkC;
            sp5C[0] = temp_v0->unk4[0];
            sp5C[1] = temp_v0->unk4[1];
            sp5C[2] = temp_v0->unk4[2];
            if (temp_f20 == -1.0f) {
                ml_quat_fromEulerZYX(arg2, sp5C);
                return;
            }
            if (temp_f20 < 0.0f) {
                ml_quat_fromEulerZYX(sp68, sp5C);
                if (temp_f20 == -1.0f) {
                    vec4f_slerpShortest(sp78, arg2, sp68, -temp_f20);
                } else {
                    vec4f_slerp(sp78, arg2, sp68, -temp_f20);
                }
                arg2[0] = sp78[0];
                arg2[1] = sp78[1];
                arg2[2] = sp78[2];
                arg2[3] = sp78[3];
            } else if (temp_f20 > 0.0f) {
                ml_vec3f_apply_scale(sp5C, temp_f20);
                ml_quat_fromEulerZYX(sp68, sp5C);
                ml_quat_multiply(arg2, arg2, sp68);
            }
        }
    }
}

void boneList_applyScales(Unkfunc_800E0960_1* arg0, u8 arg1, f32 arg2[3]) {
    f32 temp_f0;
    s32 i;
    Unkfunc_800E0960_2* temp_a1;

    for (i = 0; i < arg0->unk4; i++) {
        temp_a1 = arg0->unk0 + i;
        if (temp_a1->unk10 == arg1 && temp_a1->unk11 == 3) {
            temp_f0 = temp_a1->unk0 * arg0->unkC;
            if (temp_f0 < 0.0f) {
                arg2[0] = arg2[0] + ((temp_a1->unk4[0] - arg2[0]) * -temp_f0);
                arg2[1] = arg2[1] + ((temp_a1->unk4[1] - arg2[1]) * -temp_f0);
                arg2[2] = arg2[2] + ((temp_a1->unk4[2] - arg2[2]) * -temp_f0);
            } else if (temp_f0 > 0.0f) {
                arg2[0] *= 1.0f + ((temp_a1->unk4[0] - 1.0f) * temp_f0);
                arg2[1] *= 1.0f + ((temp_a1->unk4[1] - 1.0f) * temp_f0);
                arg2[2] *= 1.0f + ((temp_a1->unk4[2] - 1.0f) * temp_f0);
            }
        }
    }
}

void boneList_applyTranslations(Unkfunc_800E0960_1* arg0, u8 arg1, f32 arg2[3]) {
    f32 temp_f0;
    s32 i;
    Unkfunc_800E0960_2* temp_a1;

    for (i = 0; i < arg0->unk4; i++) {
        temp_a1 = &arg0->unk0[i];
        if (temp_a1->unk10 == arg1 && temp_a1->unk11 == 6) {
            temp_f0 = temp_a1->unk0 * arg0->unkC;
            if (temp_f0 < 0.0f) {
                arg2[0] = arg2[0] + ((temp_a1->unk4[0] - arg2[0]) * -temp_f0);
                arg2[1] = arg2[1] + ((temp_a1->unk4[1] - arg2[1]) * -temp_f0);
                arg2[2] = arg2[2] + ((temp_a1->unk4[2] - arg2[2]) * -temp_f0);
            } else if (temp_f0 > 0.0f) {
                arg2[0] += temp_a1->unk4[0] * temp_f0;
                arg2[1] += temp_a1->unk4[1] * temp_f0;
                arg2[2] += temp_a1->unk4[2] * temp_f0;
            }
        }
    }
}
