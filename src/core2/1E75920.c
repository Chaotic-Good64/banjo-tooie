#include "core2/1E75920.h"

s32 player_getPositionInfoSize() 
{
    return sizeof(PositionInfo);
}

//Clear Position History
void player_resetPositionInfo(PlayerState* self)
{
    ml_vec3f_clear(self->posInfo->unk24);
    ml_vec3f_clear(self->posInfo->current);
    ml_vec3f_clear(self->posInfo->oldPos);
    ml_vec3f_clear(self->posInfo->olderPos);
}

void player_resetFrameDisplacement(PlayerState* self)
{
    player_oldCoordsToStorage(self);
    ml_vec3f_clear(self->posInfo->unk24);
}

void player_setPositionInfo(PlayerState* self, f32* src)
{
    ml_vec3f_copy(self->posInfo->current, src);
    ml_vec3f_copy(self->posInfo->oldPos, src);
}

void player_setCoords(PlayerState* self, f32* src)
{
    ml_vec3f_copy(self->posInfo->current, src);
}

void player_setCoordVertical(PlayerState* self, f32 src)
{
    self->posInfo->current[1] = src;
}

void player_getCoords(PlayerState* self, f32* dst) {
    ml_vec3f_copy(dst, self->posInfo->current);
}

f32 player_getCoordVertical(PlayerState* self)
{
    return self->posInfo->current[1];
}

void player_getPrevCoords(PlayerState* self, f32* dst) { ml_vec3f_copy(dst, self->posInfo->oldPos); }

void player_getOlderCoords(PlayerState* self, f32* dst)
{
    ml_vec3f_copy(dst, self->posInfo->olderPos);
}

void player_addVertical(PlayerState* self, f32 src)
{
    self->posInfo->current[1] += src;
}

void player_getPendingDisplacement(PlayerState* self, f32* dst)
{
    ml_vec3f_copy(dst, self->posInfo->unk24);
}

void player_setPendingDisplacement(PlayerState* self, f32* src)
{
    ml_vec3f_copy(self->posInfo->unk24, src);
}

void player_oldCoordsToStorage(PlayerState* self)
{
    ml_vec3f_copy(self->posInfo->olderPos, self->posInfo->oldPos);
    ml_vec3f_copy(self->posInfo->oldPos, self->posInfo->current);
}

void player_applyPendingDisplacement(PlayerState* self)
{
    ml_vec3f_add(self->posInfo->current, self->posInfo->unk24);
    ml_vec3f_clear(self->posInfo->unk24);
}
