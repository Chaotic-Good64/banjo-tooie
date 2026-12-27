#include "common.h"
#include "gameflags.h"

s32 func_80103140(Actor *, u32, u16);
void actor_enableMarkerCollision(Actor *);
s32 flag_getValue(s32);
void func_80101FDC(Actor *, u32);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void flag_setValueTrue(s32);
void _gcfrontend_markEntryComplete(s32);
s32 collectable_isSpawned(s32, s32);
ActorMarker *collectable_spawnUncollectedItem(s32, s32, f32 *, s32, s32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
f32 time_getDelta(void);

void chdodgemdoors_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chdodgemdoors_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chdodgemdoors_eventHandler(Actor *actor, s32 event, s16 arg2);

s32 D_80800360_chdodgemdoors[5] = { 0x0013051C, 0x000A0100, 0x00166D60, 0x000101F4, 0x13880000 };

ActorData D_80800374_chdodgemdoors = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x307,
    /*0x4*/ 0x767,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chdodgemdoors_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x1004,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chdodgemdoors_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x12,
    /*0x40*/ chdodgemdoors_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chdodgemdoors_init(Actor *actor) {
    actor->unk74_7 = actor->unk74_7 - 50;
    actor->position[2] = -645.0f;
    func_80103140(actor, (u16)(actor->unk74_7 + 0x767), actor->marker->unk16);
    actor_enableMarkerCollision(actor);
    if (flag_getValue(actor->unk74_7 + 0xAB)) {
        func_80101FDC(actor, 3);
        actor->position[1] = 275.0f;
    }
}

s32 chdodgemdoors_eventHandler(Actor *actor, s32 event, s16 arg2) {
    switch (event) {
        case 0x49:
            if (flag_getValue(FLAG_0A5_UNK) && flag_getValue(actor->unk74_7 + 0xA8) && !flag_getValue(actor->unk74_7 + 0xAB)) {
                func_80101FDC(actor, 2);
                _capod_entrypoint_13(actor->marker, NULL, actor->unk74_7 * 2 + 3, 0x2010);
                flag_setValueTrue(actor->unk74_7 + 0xAB);
                switch (actor->unk74_7) {
                    case 0:
                        _gcfrontend_markEntryComplete(0x64);
                        break;
                    case 1:
                        _gcfrontend_markEntryComplete(0x65);
                        break;
                    case 2:
                        _gcfrontend_markEntryComplete(0x66);
                        break;
                }
            }
            if (actor->unk74_7 == 2 && flag_getValue(FLAG_0B0_UNK) && !collectable_isSpawned(0x16, 1)) {
                collectable_spawnUncollectedItem(0x16, 1, NULL, 1, 0);
                _capod_entrypoint_13(actor->marker, NULL, 1, 0x10);
            }
            break;
        case 0xA:
            if (actor->unk74_7 == 0) {
                flag_setValueTrue(actor->unk74_7 + 0xAB);
                func_80101FDC(actor, 2);
                _capod_entrypoint_13(actor->marker, NULL, actor->unk74_7 * 2 + 3, 0x2010);
                _gcfrontend_markEntryComplete(0x64);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chdodgemdoors_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            break;
        case 2:
            if (!actor->unk74_30) {
                _subaddieaudioquick_playSound(actor, actor->position, D_80800360_chdodgemdoors);
                actor->unk74_30 = TRUE;
            }
            if (actor->position[1] < 275.0f) {
                actor->position[1] += 175.0f * time_getDelta();
            } else {
                func_80101FDC(actor, 3);
                flag_setValueTrue(actor->unk74_7 + 0xAB);
            }
            break;
        case 3:
            break;
    }
}

ActorData* chdodgemdoors_getActorData()
{
    return &D_80800374_chdodgemdoors;
}
