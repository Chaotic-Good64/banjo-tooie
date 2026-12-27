#include "common.h"
#include "gameflags.h"

void actor_setDrawListBit(Actor*, s32);

typedef struct {
    u8 pad0[0x28];
    f32 unk28;
} Struct_dino_roargrill_arg0;

void chdinoroargrill_init(Struct_dino_roargrill_arg0 *arg0) {
    arg0->unk28 = 0.0f;
    actor_setDrawListBit(arg0, 0);
}

extern u8 D_80800250_chdinoroargrill[];

s32 actor_isRepeatedUpdate(Actor *);
void func_80101FDC(Actor *, u32);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
s32 _chdoormake_openToOffset(Actor *, f32, f32, f32, s32, s32);
void _chdoormake_setPreset(Actor *, u32);
s32 player_getDistanceSqFromActor(Actor *);

void chdinoroargrill_update(Actor *actor) {
    if (D_80800250_chdinoroargrill[(s32)actor->actorDataf[4]] == 0) {
        if (!actor_isRepeatedUpdate(actor)) {
            func_80101FDC(actor, 3);
            actor->unk58 = 1.9f;
            _capod_entrypoint_13(actor->marker, actor->marker, 0x4C, 0x810);
            if (_chdoormake_openToOffset(actor, 0.0f, 90.0f, actor->scale * 170.0f, 0, -1)) {
                _chdoormake_setPreset(actor, 0xE);
            }
        }
        _chdoor_update(actor);
    } else if (player_getDistanceSqFromActor(actor) > 0xC5C10) {
        actor->actorDataf[4] = 0.0f;
    }
}

extern u8 D_80800250_chdinoroargrill[];
void comusic_restartTrack(s32, s32);

typedef struct {
    u8 pad0[0x79];
    u8 pad79_3 : 5;
    u8 unk79_2 : 1;
    u8 pad79_0 : 2;
} Struct_chdinoroargrill_eh;

s32 chdinoroargrill_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    s32 v;

    switch (arg1) {
        case 0xB:
            if (arg2 == 0x4C) {
                flag_setValueTrue(FLAG3_A22_UNK);
                actor_mark_delete(this);
            }
            return 3;
        case 0x1D:
        case 0x1E:
            v = D_80800250_chdinoroargrill[(s32)*(f32 *)((u8 *)this + 0x28)];
            if (v != 0) {
                if (arg1 == v) {
                    *(f32 *)((u8 *)this + 0x28) += 1.0f;
                    if (D_80800250_chdinoroargrill[(s32)*(f32 *)((u8 *)this + 0x28)] == 0) {
                        comusic_restartTrack(0x10, -1);
                        return 1;
                    }
                } else {
                    *(f32 *)((u8 *)this + 0x28) = 0.0f;
                }
            }
            return 1;
        case 0x95:
            ((Struct_chdinoroargrill_eh *)this)->unk79_2 = 0;
            return 1;
    }
    return 0;
}

extern ActorData D_80800258_chdinoroargrill;
ActorData* chdinoroargrill_getActorData()
{
    return &D_80800258_chdinoroargrill;
}
