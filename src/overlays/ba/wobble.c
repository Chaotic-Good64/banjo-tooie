#include "common.h"

#include "ba/wobble.h"

#include "core2/1E6A730.h"
#include "core2/1E6B900.h"
#include "core2/1EBA250.h"
#include "core2/1ECA640.h"

extern Unkfunc_800E0960_1 * player_getBoneOverrides(PlayerState *);

s32 bawobble_getStructSize(void) {
    return sizeof(BaWobble);
}

void func_80800008_bawobble(PlayerState *self, s32 arg1) {
    switch(arg1) {
        case 2:
            self->wobble->unk18 = self->wobble->unk10;
            break;
        case 3:
            self->wobble->unk18 = self->wobble->unk14;
            break;
    }
    self->wobble->unk1C = arg1;
}

void bawobble_setState(PlayerState *self, s32 arg1) {
    if ((arg1 != 1) && (arg1 == 2)) {
        if (self->wobble->unkC == 2) {
            return;
        }
        self->wobble->unk8 = 0.0f;
        func_80800008_bawobble(self, 2);
    }
    self->wobble->unkC = arg1;
}

void bawobble_reset(PlayerState *self) {
    self->wobble->unk1D = 0;
    func_80800008_bawobble(self, 1);
    bawobble_setState(self, 1);
    bawobble_setFadeDurations(self, 0.0f, 0.0f);
}

void bawobble_entrypoint_2(PlayerState *self) {
    bawobble_setState(self, 0);
}

void bawobble_init(PlayerState *self) {
    self->wobble->unkC = 0;
    bawobble_setState(self, 1);
    bawobble_reset(self);
}

void bawobble_setFadeDurations(PlayerState *self, f32 arg1, f32 arg2) {
    self->wobble->unk10 = arg1;
    self->wobble->unk14 = arg2;
}

void bawobble_setScaleRange(PlayerState *self, f32 arg1, f32 arg2) {
    self->wobble->unk4 = arg1;
    self->wobble->unk0 = arg2;
}

void bawobble_entrypoint_6(PlayerState *self) {
    bawobble_setState(self, 2);
}

void bawobble_requestFadeOut(PlayerState *self) {
    self->wobble->unk1D = 1;
} 

void bawobble_updateScale(PlayerState *self, f32 arg1) {
    f32 sp4C[3];
    Unkfunc_800E0960_1 *sp48 = player_getBoneOverrides(self);
    s32 i;

    boneList_setBlend(sp48, 1.0f);
    timer_countUp(&self->wobble->unk8);
    for (i = 0; i < 3; i++) {
        sp4C[i] = ml_cosWaveNormalized_f(self->wobble->unk8 + (0.2f*(f32)i)*0.25f, 0.2f);
        sp4C[i] = ml_mapNormal_f(sp4C[i], self->wobble->unk0, self->wobble->unk4);
    }
    boneList_addScale(sp48, 3, arg1, sp4C[0], sp4C[1], sp4C[2]);
}

void bawobble_update(PlayerState *self) {
    f32 sp2C;

    if(self->wobble->unkC != 2) {
        return;
    }

    switch (self->wobble->unk1C) {
        case 2:
            timer_reachedZero(&self->wobble->unk18);
            sp2C = ml_map_f(self->wobble->unk18, 0.0f, self->wobble->unk10, 1.0f, 0);
            if ((sp2C == 1.0f) &&  (self->wobble->unk1D)) {
                func_80800008_bawobble(self, 3);
            }
            break;
        case 3:
            timer_reachedZero(&self->wobble->unk18);
            sp2C = ml_map_f(self->wobble->unk18, 0.0f, self->wobble->unk14, 0, 1.0f);
            if ((sp2C == 0.0f)) {
                bawobble_setState(self, 1);
            }
            break;
    }
    bawobble_updateScale(self, sp2C);
}
