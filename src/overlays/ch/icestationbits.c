#include "common.h"
#include "gameflags.h"

extern ActorData D_80800280_chicestationbits;
ActorData* chicestationbits_actor41A_getActorData()
{
    return &D_80800280_chicestationbits;
}
extern ActorData D_808002C8_chicestationbits;
ActorData* chicestationbits_actor41B_getActorData()
{
    return &D_808002C8_chicestationbits;
}
void chicestationbits_initSwitch(s32 arg0) {
    _chswitch_initWithAnimation(arg0, FLAG_1CF_STATION_UNLOCKED_HFPI);
    _chswitch_entrypoint_9(arg0);
    _chswitch_setFlags(arg0, 2);
}

s32 chicestationbits_updateSwitchEvent(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 7:
            _glcutDll_startCutscene(0x12A, 0x48);
            break;
        case 0x91:
            if (!character_isLargeSnowball(character_getActiveIndex())) {
                return 0;
            }
        default:
            return _chswitch_actor33F_eventHandler(this, arg1, arg2);
    }
    return 1;
}

s32 _chdoormake_openToOffset(Actor *, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor *, f32);
void _chdoormake_entrypoint_6(Actor *, f32);
void _chdoormake_setPreset(Actor *, u32);
void _chdoormake_entrypoint_9(Actor *, s32, s32, s32);
void _chdoormake_entrypoint_12(Actor *, s32, s32);
void ml_vec3f_clear(f32 vec[3]);
void actor_updateMarkerTransform(Actor *);
s32 _glcutDll_isCutsceneActive(u32);

void chicestationbits_initDoor(Actor *this) {
    f32 yaw = *(f32 *)((u8 *)this + 0x48);

    if (this->unk74_7 == 0x32) {
        yaw += 180.0f;
    }
    ml_vec3f_clear(this->position);
    actor_updateMarkerTransform(this);
    if (_chdoormake_openToOffset(this, yaw, 0.0f, 600.0f, 0x20, 0x1CF)) {
        _chdoormake_setMotionSpeed(this, 3.5f);
        _chdoormake_entrypoint_6(this, 0.5f);
        _chdoormake_entrypoint_12(this, 0, 0x48);
        if (this->unk74_7 == 0x32) {
            _chdoormake_setPreset(this, 9);
            _chdoormake_entrypoint_9(this, 0, 0, 0x900);
        }
    }
    if (flag_getValue(0x1CF) && !_glcutDll_isCutsceneActive(0x48)) {
        actor_mark_delete(this);
    }
}

s32 func_80103140(Actor *, u32, u16);
s32 _chdoor_eventHandler(Actor *, ActorEventId, s32);

s32 chicestationbits_updateDoorEvent(Actor *arg0, ActorEventId arg1, s32 arg2) {
    switch (arg1) {
        case 0x95: {
            u32 markerId;
            markerId = arg0->unk74_7 == 0x32 ? 0x872 : 0x873;
            func_80103140(arg0, markerId & 0xFFFF, arg0->marker->unk16);
            break;
        }
        case 0x9D:
            actor_mark_delete(arg0);
            break;
    }
    return _chdoor_eventHandler(arg0, arg1, arg2);
}
