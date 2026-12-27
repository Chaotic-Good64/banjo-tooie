#ifndef __BA_BOUNCE_H__
#define __BA_BOUNCE_H__

#include "ba/assets.h"
#include "ba/playerstate.h"

typedef struct ba_bounce_s {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    u8 unkC;
    u8 unkD;
    u8 padE[0x2];
    ActorMarker* unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
} BaBounce;

s32 babounce_getStructSize(void);
s32 babounce_getState(PlayerState *self);
int babounce_isReaction(PlayerState *self);
void babounce_restorePhysics(PlayerState *self);
void babounce_start(PlayerState *self, s32 arg1);
void babounce_startAnimation(PlayerState *self, AssetId asset_id, f32 arg2);
void babounce_startTimedAnimation(PlayerState *self, AssetId asset_id, f32 arg2, f32 arg3, f32 arg4);
void babounce_setBounceMarker(PlayerState *self, ActorMarker* arg1);
s32 babounce_updateLanding(PlayerState *self);
s32 babounce_updateAnimation(PlayerState *self);
s32 babounce_hasLanded(PlayerState *self);


s32 _babounce_getStructSize(void);
s32 _babounce_getState(PlayerState *self);
int _babounce_isReaction(PlayerState *self);
void _babounce_restorePhysics(PlayerState *self);
void _babounce_start(PlayerState *self, s32 arg1);
void _babounce_startAnimation(PlayerState *self, AssetId asset_id, f32 arg2);
void _babounce_startTimedAnimation(PlayerState *self, AssetId asset_id, f32 arg2, f32 arg3, f32 arg4);
void _babounce_setBounceMarker(PlayerState *self, ActorMarker* arg1);
s32 _babounce_updateLanding(PlayerState *self);
s32 _babounce_updateAnimation(PlayerState *self);
s32 _babounce_hasLanded(PlayerState *self);

#endif // __BA_BOUNCE_H__
