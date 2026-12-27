#include "common.h"

typedef struct {
    u8 pad0[0x74];
    u8 *data;
} Struct_80094F38;

#define OFS(self, off, type) (*(type *)((u8 *)(self) + (off)))
s32 func_800964D0();

s32 func_80094E70(void)
{
	return 0x1C;
}

s32 player_getSpeedIndex() {
    return func_800964D0();
}

f32 mapSpline_getVelocityScale(s32);

f32 player_getSpeed(void *arg0) {
    s32 i = player_getSpeedIndex(arg0);
    u8 *p = *(u8 **)((u8 *)arg0 + 0x74);

    if (p[i] != 0) {
        return ((f32 *)(p + 8))[i];
    }
    return mapSpline_getVelocityScale(i);
}

s32 player_isSpeedIndex(void *self, s32 arg1) {
    return func_800964D0(self) == arg1;
}

void player_setSpeed(void *self, s32 i, s32 arg2, f32 arg3) {
    OFS(self, 0x74, u8 *)[i] = arg2;
    ((f32 *)(OFS(self, 0x74, u8 *) + 8))[i] = arg3;
}

void player_resetSpeeds(Struct_80094F38 *self) {
    s32 i;
    for (i = 0; i < 5; i++) {
        self->data[i] = 0;
    }
}
