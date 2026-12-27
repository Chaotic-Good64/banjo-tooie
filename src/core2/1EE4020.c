#include "core2/1EE4020.h"

void func_8010A730(s32 arg0, s32 arg1) {
}
void actorMarker_loadModel(ActorMarker **arg0, s32 arg1) {
    marker_loadModel(*arg0);
}

void actor_drawModel(s32 arg0, void *arg1) {
    actor_getActorData((Actor *) arg0)->unk14_func(arg0, arg1);
}

void actor_drawModelIfVisible(Actor *actor, GraphicsBuffers *arg1) {
    if (actor->unk7C_15 && !actor->unk64_17 && actor->unk64_16) {
        actor_getActorData(actor)->unk14_func(actor, arg1);
    }
}

typedef struct {
    u8 pad0[0x28];
    u32 pad28 : 23;
    u32 unk28_1 : 8;
    u32 unk28_0 : 1;
} Struct_1EE4020_marker;

void actor_setDrawListBit(Actor *actor, s32 bit) {
    ((Struct_1EE4020_marker *)actor->marker)->unk28_1 = 1 << bit;
}

void actor_setDrawListMask(Actor *actor, u32 value) {
    ((Struct_1EE4020_marker *)actor->marker)->unk28_1 = value;
}

u32 actor_getDrawListMask(void **arg0) {
    return (u32) ((*(s32 *)((s8 *)(*arg0) + 0x28)) << 0x17) >> 0x18;
}

void func_8010A85C(Actor *actor, s32 value) {
    actor->unk74_0 = value;
}

void actor_clearDrawLists(void);
void coords_getRoundedPosition(s16 *);
s32 _subaddiezone_isActorInZone(Actor *);
void actor_addToDrawList(ActorMarker_2 *, s32, s16 *);

void actor_buildVisibleModelDrawLists(s32 arg0) {
    Actor *actor;
    s32 iterator;
    ActorMarker *marker;
    u32 lists;
    s16 position[3];
    s32 i;
    u32 bit;

    actor_clearDrawLists();
    coords_getRoundedPosition(position);
    for (actor = actorList_getLast(&iterator); actor != NULL; actor = actorList_getNext(&iterator)) {
        marker = actor->marker;
        if (marker->unk14 && actor->unk64_16 && (!actor->unk78 || _subaddiezone_isActorInZone(actor))) {
            lists = marker->unk28_1;
            for (bit = 1, i = 0; i < 7; i++, bit <<= 1) {
                if (lists & bit) {
                    actor_addToDrawList(marker->unk0, i, position);
                }
            }
        }
    }
}
