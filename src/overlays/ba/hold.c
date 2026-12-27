#include "ba/hold.h"

void bahold_setOffsets(PlayerState* self, f32 arg1, f32 arg2);

s32 bahold_getStructSize() 
{
    return 0x10;
}

void bahold_setMarker(PlayerState* self, ActorMarker* arg1) {
    s32 var_a2;

    self->hold->unk8 = arg1;
    if (arg1 != 0)
    {
        var_a2 = 1;
    }
    else
    {
        var_a2 = 0;
    }
    func_8009ADF0(self, 0xE, var_a2);
}
void bahold_init(PlayerState* self)
{
    bahold_setMarker(self, NULL);
    self->hold->unkC = 0;
    bahold_setOffsets(self, 0.0f, 0.0f);
}

void bahold_entrypoint_2(PlayerState* self)
{
}
void bahold_setActorTransform(ActorMarker* arg0, f32* arg1, f32* arg2)
{
    Actor* temp_v0;

    temp_v0 = actorList_getFromMarker(arg0);
    if (temp_v0->unk64_23 > 0)
    {
        temp_v0->position[0] = arg1[0];
        temp_v0->position[1] = arg1[1];
        temp_v0->position[2] = arg1[2];
        temp_v0->rotation[1] = arg2[1];
    }
}

void bahold_updateHeldActor(PlayerState* self) {
    f32 sp24[3];
    f32 sp18[3];

    activePlayer_getRotation(sp18);
    player_getMidpointBetweenRefPoints(self, sp24);
    sp18[1] = ml_normalizeAngle_f(sp18[1] + self->hold->unk4);
    sp24[1] += self->hold->unk0;
    bahold_setActorTransform(self->hold->unk8, sp24, &sp18);
}

void bahold_update(PlayerState* self)
{
    if (self->hold->unk8 != 0)
    {
        if (self->hold->unkC == 0)
        {
            bahold_setMarker(self, NULL);
            return;
        }
        bahold_updateHeldActor(self);
        self->hold->unkC = 0;
    }
}

void bahold_release(PlayerState* self)
{
    bahold_setMarker(self,0);
}

ActorMarker* bahold_getMarker(PlayerState* self) {
    return self->hold->unk8;
}

void bahold_attach(PlayerState* self, ActorMarker* arg1) {
    bahold_setMarker(self, arg1);
    bahold_updateHeldActor(self);
    self->hold->unkC = 1;
}

void bahold_setOffsets(PlayerState* self, f32 arg1, f32 arg2) {
    self->hold->unk0 = arg1;
    self->hold->unk4 = arg2;
}
