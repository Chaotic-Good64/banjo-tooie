#include "common.h"
#include "gameflags.h"

s32 _chdoormake_openToOffset(Actor *, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor *, f32);
void _chdoormake_setPreset(Actor *, u32);
void _chdoormake_entrypoint_9(Actor *, s32, s32, s32);

typedef struct {
    u8 pad0[0x72];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_chfantasytrashcanbits_init;

void chfantasytrashcanbits_init(Actor *this) {
    if (map_getReturnMap() == 0x11) {
        func_80101FDC(this, 4);
    } else {
        func_80101FDC(this, 1);
    }
    _chdoormake_openToOffset(this, *(f32 *)((u8 *)this + 0x48), 90.0f, *(f32 *)((u8 *)this + 0x38) * 325.0f, 0x80A, 0);
    _chdoormake_setPreset(this, 2);
    _chdoormake_setMotionSpeed(this, 2.0f);
    _chdoormake_entrypoint_9(this, 0, 7, 0x10);
    if (!character_includedInTransformMask(character_getActiveIndex(), 0x400) && (((Struct_chfantasytrashcanbits_init *)this)->unk72_10 == 4)) {
        event_sendToActor(this, 8, 0);
    }
}

void _chdoor_update(Actor*);
void _subaddieDll_entrypoint_4(Actor*, u32);
void character_getCoords(s32, f32[3]);
f32 ml_get_dist_sq_horiz_vec3f(f32*, f32*);

void chfantasytrashcanbits_update(Actor *actor) {
    f32 position[3];
    s32 pad;

    switch (actor->unk70_10) {
        case 4:
            character_getCoords(character_getActiveIndex(), position);
            _subaddieDll_entrypoint_4(actor, 1);
            if (ml_get_dist_sq_horiz_vec3f(actor->position, position) > 4000000.0f) {
                event_sendToActor(actor, 8, 0);
            }
            break;
        case 1:
            _subaddieDll_entrypoint_4(actor, 0);
            break;
    }
    _chdoor_update(actor);
}

extern ActorData D_80800240_chfantasytrashcanbits;
ActorData* chfantasytrashcanbits_actor40C_getActorData()
{
    return &D_80800240_chfantasytrashcanbits;
}
void chfantasytrashcanbits_initSwitch(s32 arg0) {
    _chswitch_initWithAnimation(arg0, FLAG3_9FF_UNK);
    _chswitch_setFlags(arg0, 0x400);
}


void chfantasytrashcanbits_updateSwitchEvent(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 7) {
        event_sendToActorsOfType(0x40C);
    }
    _chswitch_actor33F_eventHandler(arg0, arg1, arg2);
}

extern ActorData D_80800288_chfantasytrashcanbits;
ActorData* chfantasytrashcanbits_actor40B_getActorData()
{
    return &D_80800288_chfantasytrashcanbits;
}
