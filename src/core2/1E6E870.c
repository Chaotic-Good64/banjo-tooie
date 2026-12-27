#include "core2/1E6E870.h"

typedef struct { f32 value; u8 type; u8 pad5[3]; } Struct_1E6E870_78;
#define E870_78(self) (*(Struct_1E6E870_78 **)((u8 *)(self) + 0x78))

s32 func_80094F80(void)
{
	return 0x20;
}

f32 player_getLeftEyelidHeight();
f32 player_getRightEyelidHeight();

f32 baeyes_getLidHeight(s32 arg0, s32 arg1) {
    switch (arg1) {
    case 0:
        return player_getLeftEyelidHeight(arg0);
    case 1:
        return player_getRightEyelidHeight(arg0);
    case 2:
        return 0.0f;
    case 3:
        return 0.0f;
    default:
        return 0.0f;
    }
}

void player_setLeftEyelidHeight(PlayerState *, f32);
void player_setRightEyelidHeight(PlayerState *, f32);
f32 time_getDelta(void);

void baeyes_setLidHeight(PlayerState *self, s32 i, f32 value) {
    switch (i) {
    case 0:
        player_setLeftEyelidHeight(self, value);
        break;
    case 1:
        player_setRightEyelidHeight(self, value);
        break;
    case 2:
        break;
    case 3:
        break;
    }
}

void baeyes_resetLids(PlayerState *self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        E870_78(self)[i].value = 1.0f;
        E870_78(self)[i].type = 0;
        baeyes_setLidHeight(self, i, 0.0f);
    }
}

void baeyes_setBlink(PlayerState *self, s32 i, f32 value) {
    E870_78(self)[i].type = 1;
    E870_78(self)[i].value = value;
}

void baeyes_setLidClose(PlayerState *self, s32 i, f32 value) {
    E870_78(self)[i].type = 5;
    E870_78(self)[i].value = value;
}

void baeyes_close(PlayerState *arg0) {
    baeyes_setLidClose(arg0, 0, 0.09f);
    baeyes_setLidClose(arg0, 1, 0.09f);
}

void baeyes_openLid(PlayerState *self, s32 i, f32 value) {
    E870_78(self)[i].type = 4;
    E870_78(self)[i].value = value;
}

void baeyes_open(PlayerState *arg0) {
    baeyes_openLid(arg0, 0, 0.034f);
    baeyes_openLid(arg0, 1, 0.034f);
}

void baeyes_update(PlayerState *self) {
    f32 delta;
    f32 height;
    s32 i;

    delta = time_getDelta();
    for (i = 0; i < 4; i++) {
        height = baeyes_getLidHeight(self, i);
        switch (E870_78(self)[i].type) {
        case 1:
            height += delta / E870_78(self)[i].value;
            if (height > 1.0f) {
                height = 1.0f;
                E870_78(self)[i].type = 2;
            }
            baeyes_setLidHeight(self, i, height);
            break;
        case 2:
            E870_78(self)[i].type = 3;
            break;
        case 3:
        case 4:
            height -= delta / E870_78(self)[i].value;
            if (height < 0.0f) {
                height = 0.0f;
                E870_78(self)[i].type = 0;
            }
            baeyes_setLidHeight(self, i, height);
            break;
        case 5:
            height += delta / E870_78(self)[i].value;
            if (height > 1.0f) {
                height = 1.0f;
                E870_78(self)[i].type = 0;
            }
            baeyes_setLidHeight(self, i, height);
            break;
        case 0:
            break;
        }
    }
}
