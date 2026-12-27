#include "ch/factory/flypad.h"

void func_80108B04(Actor *, u32);

extern ActorData D_80800250_chfactoryflypad;
ActorData* chfactoryflypad_actor42E_getActorData()
{
    return &D_80800250_chfactoryflypad;
}
extern ActorData D_80800298_chfactoryflypad;
ActorData* chfactoryflypad_actor42F_getActorData()
{
    return &D_80800298_chfactoryflypad;
}
void chfactoryflypad_initSwitch(s32 arg0)
{
    _chswitch_initWithAnimation(arg0,FLAG_16B_UNK);
    _chswitch_entrypoint_9(arg0);
}

s32 _chswitch_actor33F_eventHandler();
s32 chfactoryflypad_updateSwitchEvent(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x7) {
        _glcutDll_startCutscene(0x100, 0x42);
        return 1;
    }
    return _chswitch_actor33F_eventHandler(arg0, arg1, arg2);
}

void chfactoryflypad_actor42F_init(s32 arg0) 
{
}
s32 _glcutDll_isCutsceneActive(u32);
void actor_mark_delete(Actor*);

void chfactoryflypad_updateState(Actor *actor) {
    s32 active = FALSE;

    if ((actor->unk74_7 == 0x32) && _glcutDll_isCutsceneActive(0x42)) {
        func_80108B04(actor, 0);
        active = TRUE;
    }
    if (!_glcutDll_isCutsceneActive(0x42) && flag_getValue(FLAG_16B_UNK)) {
        func_80108B04(actor, 0);
        active = TRUE;
    }
    if (!active && !_glcutDll_isCutsceneActive(0x42)) {
        actor_mark_delete(actor);
    }
}

void _chappearfx_queueSpawn(Actor *, u32, u32, f32);
Actor *_subaddiefind_findNearestOtherActor(Actor *, u32, s32, s32);
Actor *actor_spawnChild(s32, Actor **);

void chfactoryflypad_updateState(Actor *this);

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chfactoryflypad_130_arg2;

s32 chfactoryflypad_updateEvent(Actor *this, s32 event, Struct_chfactoryflypad_130_arg2 arg2) {
    Actor *spawned;

    switch (event) {
        case 0x3D:
            spawned = actor_spawnChild(0x234, &this);
            if (_glcutDll_isCutsceneActive(0x42)) {
                _chappearfx_queueSpawn(spawned, 0x22, 2, 1.0f);
            }
            actor_mark_delete(this);
            break;
        case 0x49:
            if (this->unk74_7 == 0x32 && _glcutDll_isCutsceneActive(0x42)) {
                _capod_entrypoint_13(this->marker, _subaddiefind_findNearestOtherActor(this, 0x42F, -1, 0)->marker, 5, 0x900);
                return 1;
            }
            return 0;
        case 0xC:
            func_80108B04(this, 0);
            return 3;
        case 0x95:
            chfactoryflypad_updateState(this);
            break;
        default:
            return 0;
    }
    return 1;
}
