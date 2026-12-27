#include "ba/react.h"

extern BaReact_2 D_808000B0_bareact[];

s32 bareact_getStructSize() 
{
    return sizeof(BaReact);
}

void bareact_selectReaction(PlayerState* self, s32 arg1)
{
    s32 var_v0;

    var_v0 = 0;
    while (D_808000B0_bareact[var_v0].unk0 != 0)
    {
        if (arg1 == D_808000B0_bareact[var_v0].unk0)
        {
            self->react->unk0 = &D_808000B0_bareact[var_v0];
            return;
        }
        var_v0++;
    }
}

s32 bareact_getBounceReaction(PlayerState* self) {
    return self->react->unk0->unk1;
}

f32 bareact_getVerticalVelocity(PlayerState* self) {
    return self->react->unk0->unk4;
}

f32 bareact_getHorizontalVelocity(PlayerState* self) {
    return self->react->unk0->unkC;
}

f32 bareact_getGravity(PlayerState* self) {
    return self->react->unk0->unk8;
}

