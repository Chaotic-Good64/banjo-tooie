#include "common.h"

s32 _chdoormake_openToOffset(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_entrypoint_6(Actor*, f32);
void _chdoormake_setPreset(Actor*, u32);
void _chdoormake_entrypoint_9(Actor*, s32, s32, s32);
void _chdoormake_entrypoint_12(Actor*, s32, s32);

void chlavatraindoor_init(Actor *this) {
    if (_chdoormake_openToOffset(this, 0.0f, 90.0f, this->scale * 1007.5f, 0x20, 0x1D0) != 0) {
        _chdoormake_entrypoint_12(this, 0, 0x4D);
        _chdoormake_setPreset(this, 5);
        _chdoormake_entrypoint_6(this, (this->unk74_7 == 0x32) ? 0.8f : 3.5f);
        if (this->unk74_7 == 0x32) {
            _chdoormake_entrypoint_9(this, 0, 8, 0x910);
        }
    }
}

extern ActorData D_808000F0_chlavatraindoor;
ActorData* chlavatraindoor_getActorData()
{
    return &D_808000F0_chlavatraindoor;
}
