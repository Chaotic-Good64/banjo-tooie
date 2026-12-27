#include "common.h"

#include "ba/buzz.h"

#include "core2/1E9A960.h"
#include "core2/1EB2840.h"
#include "core2/1ECA640.h"

s32 babuzz_getStructSize(void) {
    return sizeof(BaBuzz);
}

f32 babuzz_getPitchWobble(f32 arg0) {
    f32 tmp_f2 = ml_quotient_fractional_f(arg0, 0.7f);
    tmp_f2 *= 2.0f;

    if (1.0f <= tmp_f2) {
        tmp_f2 = 2.0f - tmp_f2;
    }

    tmp_f2 -= 0.5f;
    tmp_f2 *= 0.04f;
    return tmp_f2;
}

f32 babuzz_approachValue(f32 value, f32 target, f32 rate) {
    f32 dt;

    dt = time_getDelta();
    if (value < target) {
        value += dt * rate;
        if (target < value) {
            value = target;
        }
    } else {
        value -= dt * rate;
        if (value < target) {
            value = target;
        }

    }
    return value;
}


void babuzz_freeSound(PlayerState *self) {
    sfxsource_freeSfxsourceByIndex(self->buzz->unk0);
    self->buzz->unk0 = 0;
}

void babuzz_initSound(PlayerState *self) {
    self->buzz->unk0 = sfxsource_new();
    self->buzz->unk4 = self->buzz->unkC = 1.0f;
    self->buzz->unk8 = self->buzz->unk10 = 8000;
    sfxsource_setSfxId(self->buzz->unk0, 0x49B);
    sfxSource_setunk43_7ByIndex(self->buzz->unk0, 2);
    sfxsource_setPitch(self->buzz->unk0, self->buzz->unk4);
    sfxsource_setVolume(self->buzz->unk0, self->buzz->unk8);
    self->buzz->unk14 = 0;
}

void babuzz_updateSound(PlayerState *self) {
    self->buzz->unk14 += time_getDelta();
    self->buzz->unk4 = babuzz_approachValue(self->buzz->unk4, self->buzz->unkC, 0.3f);
    self->buzz->unk8 = (s32)babuzz_approachValue((f32)self->buzz->unk8, (f32)self->buzz->unk10, 100.0f);
    sfxsource_setPitch(self->buzz->unk0, self->buzz->unk4 + babuzz_getPitchWobble(self->buzz->unk14));
    sfxsource_setVolume(self->buzz->unk0, self->buzz->unk8);
    sfxsource_play(self->buzz->unk0);
}

void babuzz_setTargetVolume(PlayerState *self, f32 arg1) {
    self->buzz->unkC = arg1;
}

void babuzz_entrypoint_5(PlayerState *self, s32 arg1) {
    self->buzz->unk10 = arg1;
}
