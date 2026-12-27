#ifndef __CORE2_1E72EA0_H__
#define __CORE2_1E72EA0_H__

#include "common.h"

#include <ultra64.h>

#include "ba/playerstate.h"

// data of an event the player has to react to
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 position[3];
    ActorMarker* unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 event;
} BaUnknownC0_Event;

typedef struct ba_unknown_C0_s {
    f32 unk0;
    f32 unk4;
    f32 position[3];
    ActorMarker* unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    BaUnknownC0_Event queue[5];
} BaUnknownC0;

void bainterrupt_setPositionFromSource(PlayerState *, s32);
void bainterrupt_updatePending(PlayerState*);
f32 bainterrupt_getFloatValue(PlayerState *);
f32 bainterrupt_getSecondFloat(PlayerState *);
ActorMarker* bainterrupt_getMarker(PlayerState*);
s32 bainterrupt_getValue(PlayerState *);
void bainterrupt_getPosition(PlayerState *, f32[3]);
void bainterrupt_handleInterrupt(PlayerState*);
void bainterrupt_applyDefaultReaction(PlayerState *);
void bainterrupt_updateHeldActorResponse(PlayerState *);
void bainterrupt_reset(PlayerState*);
void bainterrupt_setFloatValue(PlayerState*, f32);
void bainterrupt_setSecondFloat(PlayerState*, f32);
void bainterrupt_setMarker(PlayerState*, ActorMarker*);
void bainterrupt_setValue(PlayerState*, s32);
void bainterrupt_setSecondValue(PlayerState*, s32);
void func_8009AD38(PlayerState*, s32);
void bainterrupt_setPosition(PlayerState*, f32[3]);

#endif // __CORE2_1E72EA0_H__
