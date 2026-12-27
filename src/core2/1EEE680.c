#include "common.h"

s32 camera_getConstant() 
{
    return 0x8;
}

typedef struct {
    u8 pad0[0x8];
    s32 unk8;
} Struct_1EEE680_arg0;

void camera_startButtonRotation(Struct_1EEE680_arg0 *arg0, s32 arg1) {
    s16 *temp_v1;
    s32 temp_v0;

    if ((arg1 == 0) || (arg1 == 1)) {
        temp_v0 = arg1 * 2;
        (*(s16 *)((s8 *)((arg0->unk8 + temp_v0)) + 4)) = 1;
        temp_v1 = arg0->unk8 + temp_v0;
        *temp_v1 += 1;
    }
}

void bacamera_offsetYaw(void *, f32, s32);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct_80114DD8_8;

typedef struct {
    u8 pad0[8];
    Struct_80114DD8_8 *unk8;
} Struct_80114DD8;

void camera_updateButtonRotation(Struct_80114DD8 *arg0) {
    if (arg0->unk8->unk4 == 0) {
        if (arg0->unk8->unk0 >= 5) {
            bacamera_offsetYaw(arg0, -5.0f, 2);
        }
        arg0->unk8->unk0 = 0;
    }
    if (arg0->unk8->unk6 == 0) {
        if (arg0->unk8->unk2 >= 5) {
            bacamera_offsetYaw(arg0, 5.0f, 2);
        }
        arg0->unk8->unk2 = 0;
    }
    arg0->unk8->unk6 = 0;
    arg0->unk8->unk4 = arg0->unk8->unk6;
}
