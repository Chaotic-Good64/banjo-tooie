#include "common.h"

s32 _marker_getCharacterOnTop(ActorMarker*);
void gcsfx_playPacked(u32);
s32 timer_reachedZero_dupe(f32*);

void chjellycastle_update(Actor *actor) {
    s32 character = _marker_getCharacterOnTop(actor->marker);

    if (!character && timer_reachedZero_dupe(&actor->unk58) && !actor->unk64_20) {
        gcsfx_playPacked(0x599C5699);
        actor->unk58 = 0.5f;
    }
    actor->unk64_20 = (character == 0);
}

extern ActorData D_808000A0_chjellycastle;
ActorData* chjellycastle_getActorData()
{
    return &D_808000A0_chjellycastle;
}
