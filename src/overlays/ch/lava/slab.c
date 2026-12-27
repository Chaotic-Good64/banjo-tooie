#include "common.h"

s32 _chdoormake_openToOffset(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_entrypoint_6(Actor*, s32);
void _chdoormake_setPreset(Actor*, u32);

typedef struct {
    u8 pad0[0x38];
    f32 unk38;
    u8 pad3C[0xC];
    f32 unk48;
    u8 pad4C[0x2A];
    u16 unk76;
} Struct_lava_slab_arg0;

void chlavaslab_initDoor(Struct_lava_slab_arg0 *arg0) {
    if (_chdoormake_openToOffset(arg0, arg0->unk48 + 90.0f, 0, arg0->unk38 * 430.0f, 0, 0x38F) != 0) {
        if (((u32) arg0->unk76 >> 7) == 0x33) {
            _chdoormake_entrypoint_6(arg0, 0x40C00000);
        }
        _chdoormake_setPreset(arg0, 0xA);
    }
}

extern ActorData D_808000A0_chlavaslab;
ActorData* chlavaslab_getActorData()
{
    return &D_808000A0_chlavaslab;
}
