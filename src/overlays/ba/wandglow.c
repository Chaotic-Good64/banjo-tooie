#include "ba/wandglow.h"

s32 bawandglow_getStructSize(void) {
    return sizeof(BaWandGlow);
}

void bawandglow_clearActorReference(s32 arg0, s32 arg1) {
    PlayerState *self = character_getPlayerStateBounded(arg1);
    if (self != NULL) {
        self->wandglow->unkC = NULL;
    }
}


void bawandglow_spawnActorIfEnabled(s32 arg0) {
    PlayerState *self = character_getPlayerState(arg0);
    if (self->wandglow->unk10) {
        self->wandglow->unkC = _chwandglow_spawn(arg0, _bawandglow_clearActorReference);
    }
}

#ifndef NONMATCHING
void bawandglow_hitActors(PlayerState *arg0, f32 arg1) {
    ActorMarker *temp_a2;
    f32 *var_a1;

    var_a1 = arg0->wandglow;
    temp_a2 = (*(ActorMarker **)((s8 *)(var_a1) + 0xC));
    if (temp_a2 != NULL) {
        player_getActorPosition(temp_a2, var_a1);
        var_a1 = arg0->wandglow;
    }
    player_hitActorsWithSphere(arg0, var_a1, arg1, 0x27D);
}
#else
void bawandglow_hitActors(PlayerState *self, s32 arg1) {
    if (self->wandglow->unkC != NULL) {
        player_getActorPosition(self->wandglow->unkC);
    }
    player_hitActorsWithSphere(self, self->wandglow->unk0, arg1, 0x27D);
}
#endif

void bawandglow_start(PlayerState *self) {
    self->wandglow->unk10 = 1;
    _chbaddiesetup_addCallbackWithArg(_bawandglow_spawnActorIfEnabled, self->unk184);
}

void bawandglow_stop(PlayerState *self) {
    if(self->wandglow->unkC != NULL) {
        _chwandglow_removeActor(self->wandglow->unkC, self);
    }
    self->wandglow->unk10 = 0;
    self->wandglow->unkC = NULL;
}

void bawandglow_reset(PlayerState *self) {
    self->wandglow->unk10 = 0;
    self->wandglow->unkC = NULL;
    ml_vec3f_clear(self->wandglow->unk0);
}

void bawandglow_updateActor(PlayerState *self) {
    if (self->wandglow->unkC != NULL) {
        _chwandglow_setGlowState(self->wandglow->unkC);
    }
}
