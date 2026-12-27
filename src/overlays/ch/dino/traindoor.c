#include "common.h"

s32 _chdoormake_openToOffset(Actor *, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor *, f32);
void _chdoormake_entrypoint_6(Actor *, f32);
void _chdoormake_setPreset(Actor *, u32);
void _chdoormake_entrypoint_9(Actor *, s32, s32, s32);
void _chdoormake_entrypoint_12(Actor *, s32, s32);
void ml_vec3f_clear(f32 *);

void chdinotraindoor_initDoor(Actor *this) {
    f32 yaw = this->rotation[1];

    if (this->unk74_7 == 0x32) {
        yaw += 180.0f;
    }
    ml_vec3f_clear(this->position);
    actor_updateMarkerTransform(this);
    if (_chdoormake_openToOffset(this, yaw, 0.0f, this->scale * 600.0f, 0x20, 0x164)) {
        _chdoormake_setMotionSpeed(this, 3.5f);
        _chdoormake_entrypoint_6(this, 4.0f);
        _chdoormake_entrypoint_12(this, 0, 0x3C);
        if (this->unk74_7 == 0x32) {
            _chdoormake_setPreset(this, 5);
            _chdoormake_entrypoint_9(this, 0, 0xA, 0x910);
        }
    }
    if (flag_getValue(0x164) && !_glcutDll_isCutsceneActive(0x3C)) {
        actor_mark_delete(this);
    }
}

s32 func_80103140(Actor *, u16, u16);

typedef struct {
    u8 pad0[0x76];
    u16 unk76_7 : 9;
    u16 unk76_0 : 7;
} Struct_chdinotraindoor;

void chdinotraindoor_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x95:
            func_80103140(this, (((Struct_chdinotraindoor *)this)->unk76_7 == 0x32) ? 0x949 : 0x94A, 0);
            break;
        case 0x9D:
            actor_mark_delete(this);
            break;
    }
    _chdoor_eventHandler(this, arg1, arg2);
}

extern ActorData D_808001D0_chdinotraindoor;
ActorData* chdinotraindoor_getActorData()
{
    return &D_808001D0_chdinotraindoor;
}
