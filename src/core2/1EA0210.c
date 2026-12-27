#include "common.h"

s32 collision_findLineHit(f32 *arg0, f32 *arg1, f32 *arg2, s32 flags);

extern s32 D_8012AAC4;


typedef struct { u8 pad0[0x80]; void *unk80; s32 unk84; } Struct_8012AA40;
extern Struct_8012AA40 D_8012AA40;
void collision_addProvider(s32, s32, s32, s32);

s32 collision_findFloorHeight(s32, f32, f32, s32, f32 *);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Struct_800C6A28;

typedef struct {
    s32 (*unk0)(f32 *, f32 *, f32 *, s32);
    s32 unk4;
    s32 (*unk8)(f32 *, f32, f32 *, s32);
    s32 (*unkC)(void);
} Struct_800C6A7C_entry;

typedef struct {
    s32 unk0;
    s32 (*unk4)(f32 *, f32 *, f32, f32 *, s32, u32);
    s32 unk8;
    s32 (*unkC)(void);
} Struct_800C6B78_entry;


f32 collision_getFloorHeight(s32 arg0, f32 arg1, f32 arg2, s32 arg3) {
    f32 sp24;

    if (collision_findFloorHeight(arg0, arg1, arg2, arg3, &sp24) == 0) {
        sp24 = 100.0f;
    }
    return sp24;
}

s32 collision_findFloorHeight(s32 arg0, f32 arg1, f32 arg2, s32 arg3, f32 *arg4) {
    f32 a[3];
    f32 b[3];
    f32 out[3];

    ml_vec3f_copy(a, (f32 *)arg0);
    a[1] += arg1;
    ml_vec3f_copy(b, (f32 *)arg0);
    b[1] += arg2;
    if (collision_findLineHit(a, b, out, arg3)) {
        *arg4 = b[1];
        return 1;
    }
    return 0;
}

s32 collision_getLastProviderId()
{
    return D_8012AAC4;
}

void collision_setProviders(s32 arg0, s32 arg1, s32 arg2) {
    collision_addProvider(arg0, arg1, arg2, 0);
}

void collision_addProvider(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    ((Struct_800C6A28 *) D_8012AA40.unk80)->unk0 = arg0;
    ((Struct_800C6A28 *) D_8012AA40.unk80)->unk4 = arg1;
    ((Struct_800C6A28 *) D_8012AA40.unk80)->unk8 = arg2;
    ((Struct_800C6A28 *) D_8012AA40.unk80)->unkC = arg3;
    D_8012AA40.unk80 = (Struct_800C6A28 *) D_8012AA40.unk80 + 1;
}

void func_800C6A60(void) {
}

void collision_initProviders(void) {
    D_8012AA40.unk80 = &D_8012AA40;
    D_8012AA40.unk84 = 0;
}

s32 collision_findLineHit(f32 *arg0, f32 *arg1, f32 *arg2, s32 flags) {
    Struct_800C6A7C_entry *var_s0;
    s32 temp_v0_2;
    s32 var_s7;

    var_s7 = 0;
    D_8012AA40.unk84 = 0;
    for (var_s0 = (Struct_800C6A7C_entry *) &D_8012AA40; var_s0 < (Struct_800C6A7C_entry *) D_8012AA40.unk80; var_s0++) {
        if (var_s0->unk0 != NULL) {
            temp_v0_2 = var_s0->unk0(arg0, arg1, arg2, flags);
            if (temp_v0_2 != 0) {
                if (var_s0->unkC != NULL) {
                    D_8012AA40.unk84 = var_s0->unkC();
                } else {
                    D_8012AA40.unk84 = 0;
                }
            }
            var_s7 = (temp_v0_2 != 0) ? temp_v0_2 : var_s7;
        }
    }
    return var_s7;
}

s32 collision_findProviderSweepHit(f32 *arg0, f32 *arg1, f32 arg2, f32 *arg3, s32 arg4, u32 arg5) {
    Struct_800C6B78_entry *var_s0;
    s32 temp_v0_2;
    s32 var_s7;

    var_s7 = 0;
    D_8012AA40.unk84 = 0;
    for (var_s0 = (Struct_800C6B78_entry *) &D_8012AA40; var_s0 < (Struct_800C6B78_entry *) D_8012AA40.unk80; var_s0++) {
        if (var_s0->unk4 != NULL) {
            temp_v0_2 = var_s0->unk4(arg0, arg1, arg2, arg3, arg4, arg5);
            if (temp_v0_2 != 0) {
                if (var_s0->unkC != NULL) {
                    D_8012AA40.unk84 = var_s0->unkC();
                } else {
                    D_8012AA40.unk84 = 0;
                }
            }
            var_s7 = (temp_v0_2 != 0) ? temp_v0_2 : var_s7;
        }
    }
    return var_s7;
}

s32 collision_findSphereHit(f32 *arg0, f32 arg1, f32 *arg2, s32 flags) {
    Struct_800C6A7C_entry *var_s0;
    s32 temp_v0_2;
    s32 var_s7;

    var_s7 = 0;
    D_8012AA40.unk84 = 0;
    for (var_s0 = (Struct_800C6A7C_entry *) &D_8012AA40; var_s0 < (Struct_800C6A7C_entry *) D_8012AA40.unk80; var_s0++) {
        if (var_s0->unk8 != NULL) {
            temp_v0_2 = var_s0->unk8(arg0, arg1, arg2, flags);
            if (temp_v0_2 != 0) {
                if (var_s0->unkC != NULL) {
                    D_8012AA40.unk84 = var_s0->unkC();
                } else {
                    D_8012AA40.unk84 = 0;
                }
            }
            var_s7 = (temp_v0_2 != 0) ? temp_v0_2 : var_s7;
        }
    }
    return var_s7;
}
