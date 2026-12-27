#include "common.h"

typedef struct {
    s32 unk0;
    void (*unk4)(s32, s32, s32, s32);
} Struct_800CB534;
void ml_vec3f_copy(f32 dst[3], f32 src[3]);

typedef struct {
    u8 index;
    u8 unk1;
    s16 unk2;
    s32 unk4;
    f32 unk8[3];
    f32 unk14;
    s16 unk18;
    s16 unk1A;
    f32 unk1C[3];
    f32 unk28;
    s16 unk2C;
    s16 unk2E;
} Struct_8012AB70;
extern Struct_8012AB70 D_8012AB70[];

s32 taxi_getState(s32 i) {
    return D_8012AB70[i].unk1;
}

f32 taxi_getDestination(volatile s32 arg0, f32 *arg1, s32 *arg2) {
    Struct_8012AB70 *e;

    ml_vec3f_copy(arg1, (e = &D_8012AB70[arg0])->unk1C);
    *arg2 = e->unk2C;
    return e->unk28;
}

f32 taxi_getPosition(volatile s32 arg0, f32 *arg1, s32 *arg2, s32 *arg3) {
    Struct_8012AB70 *e;

    ml_vec3f_copy(arg1, (e = &D_8012AB70[arg0])->unk8);
    *arg2 = e->unk18;
    *arg3 = e->unk1A;
    return e->unk14;
}

s32 taxi_claimRoute(s32 arg0, s32 arg1, s32 arg2) {
    Struct_8012AB70 *temp_v1;

    temp_v1 = &D_8012AB70[arg0];
    if (temp_v1->unk1 == 0) {
        temp_v1->unk1 = 1;
        (*(s32 *)((s8 *)(temp_v1) + 4)) = arg1;
        temp_v1->unk2 = arg2;
        return 1;
    }
    return 0;
}

s16 taxi_getFlags(s32 i) {
    return D_8012AB70[i].unk2;
}

void taxi_updateRoute(s32 arg0, s32 arg1, s32 arg2) {
    ((Struct_800CB534 *(*)())D_8012AB70[arg0].unk4)()->unk4(arg0, arg1, arg2, D_8012AB70[arg0].unk1A);
}

void taxi_setState(s32 i, s32 value);
void taxi_updateRoute(s32, s32, s32);

void taxi_setMovingState(s32 arg0, s32 arg1, s32 arg2) {
    taxi_setState(arg0, 4);
    taxi_updateRoute(arg0, arg1, arg2);
}

void taxi_setState(s32 i, s32 value);
void taxi_setWaitingState(s32 arg0, s32 arg1, s32 arg2) {
    taxi_setState(arg0, 3);
    taxi_updateRoute(arg0, arg1, arg2);
}

void func_800CB610(void) {
}

void taxi_initRoutes(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        D_8012AB70[i].index = i;
        D_8012AB70[i].unk1 = 0;
        D_8012AB70[i].unk4 = 0;
        D_8012AB70[i].unk14 = 0.0f;
        ml_vec3f_clear(D_8012AB70[i].unk8);
    }
}

void taxi_setState(s32 i, s32 value) {
    D_8012AB70[i].unk1 = value;
}

void taxi_setDestination(s32 arg0, f32 *arg1, f32 arg2, s32 arg3) {
    ml_vec3f_copy(D_8012AB70[arg0].unk1C, arg1);
    D_8012AB70[arg0].unk28 = arg2;
    D_8012AB70[arg0].unk2C = arg3;
}

void taxi_restoreDestination(s32 i) {
    ml_vec3f_copy(D_8012AB70[i].unk1C, D_8012AB70[i].unk8);
    D_8012AB70[i].unk28 = D_8012AB70[i].unk14;
    D_8012AB70[i].unk2C = D_8012AB70[i].unk18;
    D_8012AB70[i].unk2E = D_8012AB70[i].unk1A;
}

void taxi_saveDestination(s32 arg0, f32 *arg1, f32 arg2, s32 arg3, s32 arg4) {
    ml_vec3f_copy(D_8012AB70[arg0].unk8, arg1);
    D_8012AB70[arg0].unk14 = arg2;
    D_8012AB70[arg0].unk18 = arg3;
    D_8012AB70[arg0].unk1A = arg4;
}

s32 taxi_updateArrival(s32 index, f32 *arg1, f32 *arg2) {
    typedef struct { s32 (*event)(s32, f32 *, f32 *); } Callback;
    typedef struct { s32 factory; u8 padding[44]; } CallbackEntry;
    extern CallbackEntry D_8012AB74[];
    s32 result;
    result = ((Callback *(*)())D_8012AB74[index].factory)()->event(index, arg1, arg2);
    if (result == 2) { comusic_restartTrack(14, 0x7FFF); }
    return result;
}
