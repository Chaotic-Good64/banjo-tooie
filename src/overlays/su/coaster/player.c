#include "common.h"

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
    u8 pad10[0x8];
    u32 unk18_28 : 4;
    u32 pad18_22 : 6;
    u32 unk18_21 : 1;
    u32 pad18_0 : 21;
} Struct_sucoasterplayer_mem;
typedef struct {
    u8 pad0[0x64];
    u32 pad64_29 : 3;
    u32 controller : 2;
    u32 pad64_0 : 27;
} Struct_sucoasterplayer_actor;
typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
} Struct_sucoasterplayer_data;


Struct_sucoasterplayer_data *_sucoasterdata_getActorData(u32);
s32 _sucoasterdata_getMinimumSpeed(u32);
s32 _sucoasterdata_getAnimationDuration(u32);
s32 _sucoasterdata_getMaximumSpeed(u32);
void _sucoaster_setTargetSpeed(Actor *, f32);
s32 _sucoaster_sendStateEvent(Actor *, s32, s32);
void _sucoaster_setState(Actor *, s32);
void _sucoaster_setAnimationDuration(Actor *, f32);
s32 _sucoaster_playTimedSound(Actor *, s32);
void _sucoaster_playFootstep(Actor *);
void _sucoaster_updateExpression(Actor *);
void _sucoasterhit_updateRecovery(Actor *);
void _sucoasterhit_playImpact(Actor *);
int actor_hasStateAnim(Actor *, s32);
void *actor_getAdditionalMem(Actor *, u32);
s32 controller_getSideButtonFrames(s32, s32);
f32 _subaddiejoy_updateStickMovement(Actor *, f32 *, s32);
void func_80102BF8(Actor *, f32, f32, f32);
s32 actor_isAnimStopped(Actor *);
f32 actor_getStorageSpeed(void);
f32 ml_moveTowards_f(f32, f32, f32);
f32 ml_absBalancedNormalizeAngle_diff_f(f32, f32);
s32 actor_updateMovement(Actor *, s32);
s32 _subaddieDll_updateSurfaceRegion(Actor*);
int rand_percentChance(f32);
s32 actor_setStorageState(Actor*, s32);
void _subaddiefade_startFadeOut(Actor*);

s32 sucoasterplayer_updateFacing(Actor *actor, f32 arg1);
s32 sucoasterplayer_steer(Actor *actor);
s32 sucoasterplayer_tryBrake(Actor *actor, Struct_sucoasterplayer_mem *mem);

void sucoasterplayer_update(Actor *actor) {
    Struct_sucoasterplayer_mem *mem;

    mem = actor_getAdditionalMem(actor, 0);
    switch (actor->unk70_10) {
        case 2:
            if (!sucoasterplayer_tryBrake(actor, mem)) {
                if (sucoasterplayer_steer(actor)) {
                    if (_sucoasterdata_getMinimumSpeed(mem->unk18_28) * (mem->unkC * (1.0f / 256)) <= mem->unkE) {
                        _sucoaster_sendStateEvent(actor, 3, 6);
                    }
                } else if (actor_hasStateAnim(actor, 7) && controller_getSideButtonFrames(((Struct_sucoasterplayer_actor *)actor)->controller, 1) == 1) {
                    _sucoaster_sendStateEvent(actor, 7, 6);
                }
            }
            sucoasterplayer_updateFacing(actor, 30.0f);
            break;
        case 3:
            _sucoaster_setAnimationDuration(actor, _sucoasterdata_getMinimumSpeed(mem->unk18_28));
            if (!sucoasterplayer_tryBrake(actor, mem)) {
                if (sucoasterplayer_steer(actor)) {
                    if (_sucoasterdata_getAnimationDuration(mem->unk18_28) * (mem->unkC * (1.0f / 256)) < mem->unkE) {
                        _sucoaster_sendStateEvent(actor, 8, 6);
                    }
                    if (mem->unkE < _sucoasterdata_getMinimumSpeed(mem->unk18_28) * (mem->unkC * (1.0f / 256))) {
                        _sucoaster_sendStateEvent(actor, 2, 6);
                    }
                } else {
                    _sucoaster_sendStateEvent(actor, 2, 6);
                }
            }
            sucoasterplayer_updateFacing(actor, 30.0f);
            break;
        case 8:
            _sucoaster_setAnimationDuration(actor, _sucoasterdata_getAnimationDuration(mem->unk18_28));
            if (!sucoasterplayer_tryBrake(actor, mem)) {
                if (sucoasterplayer_steer(actor)) {
                    if (mem->unkE <= _sucoasterdata_getAnimationDuration(mem->unk18_28) * (mem->unkC * (1.0f / 256))) {
                        _sucoaster_sendStateEvent(actor, 3, 6);
                    }
                } else {
                    _sucoaster_sendStateEvent(actor, 3, 6);
                }
            }
            sucoasterplayer_updateFacing(actor, 30.0f);
            break;
        case 9:
            _sucoaster_updateExpression(actor);
            _subaddiejoy_updateStickMovement(actor, &actor->unk54, 1);
            func_80102BF8(actor, 0.3f, 1.0f, 1000.0f);
            sucoasterplayer_updateFacing(actor, 30.0f);
            _sucoaster_playTimedSound(actor, 1);
            _sucoaster_playTimedSound(actor, 6);
            if (!mem->unk18_21 && _sucoaster_playTimedSound(actor, 5)) {
                _sucoasterhit_playImpact(actor);
            }
            if (actor_isAnimStopped(actor)) {
                _sucoaster_sendStateEvent(actor, 3, 6);
            }
            break;
        case 0xB:
            _sucoaster_playTimedSound(actor, 2);
            if (actor_isAnimStopped(actor)) {
                _sucoaster_sendStateEvent(actor, 3, 6);
            }
            break;
        case 0xC:
        case 0xD:
        case 0x12:
            actor->unk64_24 = FALSE;
            break;
        case 0xF:
            _sucoasterhit_updateRecovery(actor);
            break;
        case 7:
            _sucoaster_updateExpression(actor);
            sucoasterplayer_steer(actor);
            _sucoaster_playTimedSound(actor, 0);
            func_80102BF8(actor, 0.3f, 1.0f, 1000.0f);
            if (actor_isAnimStopped(actor)) {
                _sucoaster_sendStateEvent(actor, 2, 6);
            }
            break;
    }
}

void sucoasterplayer_handleEvent(Actor *arg0) {
    if (!arg0->unk64_29) {
        if (arg0->unk70_10 == 0xC || !arg0->unk70_25 || !arg0->unk70_4) {
            return;
        }
        if (_subaddieDll_updateSurfaceRegion(arg0)) {
            if (arg0->unk70_10 == 2) {
                _sucoaster_sendStateEvent(arg0, rand_percentChance(0.5f) ? 2 : 3, 7);
            }
        } else if (!actor_setStorageState(arg0, 1)) {
            _subaddiefade_startFadeOut(arg0);
            _sucoaster_setState(arg0, 0xE);
        }
        arg0->unk14 |= 0x80000;
    } else {
        arg0->unk14 &= ~0x80000;
        switch (arg0->unk70_10) {
            case 5:
            case 6:
            case 7:
            case 10:
                _sucoaster_sendStateEvent(arg0, 2, 6);
                break;
            case 4:
                _sucoaster_sendStateEvent(arg0, 3, 6);
                break;
            case 8:
            case 9:
                break;
        }
    }
    arg0->unk54 = arg0->rotation[1];
}

s32 sucoasterplayer_updateFacing(Actor *actor, f32 arg1) {
    Struct_sucoasterplayer_mem *mem;
    f32 angle;

    mem = actor_getAdditionalMem(actor, 0);
    actor->actorDataf[3] = ml_moveTowards_f(actor->actorDataf[3], mem->unkE, actor_getStorageSpeed() * arg1);
    _sucoaster_playFootstep(actor);
    angle = ml_absBalancedNormalizeAngle_diff_f(actor->unk54, actor->rotation[1]);
    func_80102BF8(actor, 0.3f, 1.0f, 1000.0f);
    if (angle >= 100.0f) {
        return 1;
    }
    actor_updateMovement(actor, 0x205025);
    return 1;
}

s32 sucoasterplayer_steer(Actor *actor) {
    Struct_sucoasterplayer_mem *mem;
    f32 stick;

    mem = actor_getAdditionalMem(actor, 0);
    stick = _subaddiejoy_updateStickMovement(actor, &actor->unk54, 1);
    _sucoaster_setTargetSpeed(actor, _sucoasterdata_getMaximumSpeed(mem->unk18_28) * stick);
    return stick != 0.0f;
}

s32 sucoasterplayer_tryBrake(Actor *actor, Struct_sucoasterplayer_mem *mem) {
    if (_sucoasterdata_getActorData(mem->unk18_28)->unk4A != 0 && controller_getButtonFrames(((Struct_sucoasterplayer_actor *)actor)->controller, 1) == 1) {
        return _sucoaster_sendStateEvent(actor, 9, 6);
    }
    return 0;
}
