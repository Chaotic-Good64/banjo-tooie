#include "ch/waterfall/grill.h"
#include "gameflags.h"

void _chdoor_update(Actor *);
void meter_setEmptyCallback(s32, void *, s32);
void func_800CE88C(s32, s32);
void func_80103110(Actor *, u32);

void chwaterfallgrill_update(Actor *actor) {
    _chdoor_update(actor);
    if (actor->unk70_10 == 4 && player_isCachedInCylinder((s32)actor->actorData, 180, 200, -350)) {
        flag_setValueTrue(FLAG_503_UNK);
        meter_setEmptyCallback(0, 0, 0);
        func_800CE88C(0, 0);
        soundEffect_play(0x10);
        func_80103110(actor, 0);
    }
}

s32 flag_setValueFalse(s32);
s32 meter_isActive(s32);
void *meter_getEmptyCallback(s32);
void func_80103110(Actor *, u32);
void ml_vec3f_copy(f32 *, f32 *);
void _chwaterfallgrill_resetProgress();
s32 _chdoormake_openToOffset(Actor *, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor *, f32);
void _chdoormake_setPreset(Actor *, u32);
void _chdoormake_entrypoint_9(Actor *, s32, s32, s32);
void _chdoormake_setEntryValue(Actor *, s32, s32);
void _chdoormake_entrypoint_11(Actor *, s32, f32);

void chwaterfallgrill_init(Actor *actor) {
    if (flag_getValue(FLAG_503_UNK)) {
        flag_setValueTrue(FLAG3_9F2_UNK);
    } else if (!meter_isActive(0) || meter_getEmptyCallback(0) != _chwaterfallgrill_resetProgress) {
        flag_setValueFalse(FLAG3_9F2_UNK);
    }
    ml_vec3f_copy(&actor->actorDataf[0], actor->position);
    if (_chdoormake_openToOffset(actor, 0.0f, 90.0f, 440.0f, 0x408A, FLAG3_9F2_UNK)) {
        _chdoormake_setPreset(actor, 2);
        _chdoormake_setMotionSpeed(actor, 2.5f);
        _chdoormake_entrypoint_9(actor, 0, 0, 0x10);
        _chdoormake_setEntryValue(actor, 0, 0x501);
        _chdoormake_entrypoint_11(actor, 0, 0.9499969482421875f);
        _chdoormake_entrypoint_9(actor, 1, 2, 0x10);
        _chdoormake_setEntryValue(actor, 1, 0x502);
        _chdoormake_entrypoint_11(actor, 1, 0.25f);
    }
    if (flag_getValue(FLAG_503_UNK) || !flag_getValue(FLAG3_9F2_UNK)) {
        func_80103110(actor, 0);
    }
}

s32 meter_isActive(s32);
void func_800CE8D8(s32, f32, s32);
void meter_setEmptyCallback(s32, void *, s32);
void func_800CE88C(s32, s32);
void func_80103110(Actor *, u32);
void _chwaterfallgrill_resetProgress();
s32 _chdoor_eventHandler(Actor *, s32, s32);

s32 chwaterfallgrill_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 7:
            if (flag_getValue(FLAG_503_UNK)) {
                return 0;
            }
            if (meter_isActive(0)) {
                func_800CE8D8(0, 35.0f, 0x23);
                meter_setEmptyCallback(0, _chwaterfallgrill_resetProgress, 0);
            }
            func_80103110(this, 1);
            break;
        case 0x9D:
            func_800CE8D8(0, 35.0f, 0x23);
            meter_setEmptyCallback(0, _chwaterfallgrill_resetProgress, 0);
            func_800CE88C(0, 1);
            break;
        case 0x9E:
            func_80103110(this, 0);
            break;
    }
    return _chdoor_eventHandler(this, arg1, arg2);
}

s32 event_sendToActorsOfType(s32, s32, s32);                /* extern */
s32 flag_setValueFalse(s32);                            /* extern */
s32 map_getCurrent();                               /* extern */

void chwaterfallgrill_resetProgress(s32 arg0, s32 arg1) {
    if (map_getCurrent() == 0xC7) {
        event_sendToActorsOfType(0x11B, 8, 0);
        return;
    }
    flag_setValueFalse(FLAG3_9F2_UNK);
}

extern ActorData D_80800330_chwaterfallgrill;
ActorData* chwaterfallgrill_getActorData()
{
    return &D_80800330_chwaterfallgrill;
}
