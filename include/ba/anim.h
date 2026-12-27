#ifndef __ANIM_H__
#define __ANIM_H__

#include "ba/playerstate.h"
#include "ba/assets.h"
#include "core2/anctrl.h"

typedef enum baanim_update_type_e {
    BAANIM_UPDATE_0_NONE,
    BAANIM_UPDATE_1_NORMAL,
    BAANIM_UPDATE_2_SCALE_HORZ,
    BAANIM_UPDATE_3_SCALE_VERT,
    BAANIM_UPDATE_4_UNKOWN
} BaAnimUpdateType;

typedef struct ba_anim_s {
    AnimCtrl *anctrl;
    void (*unk4)(s32, s32);
    s32 state;
    u8 unkC;
    // u8 padD;
    s16 unkE;
    f32 unk10[3];
    f32 duration_min;
    f32 duration_max;
    f32 speed_min;
    f32 speed_max;
    f32 duration_relative_min;
    f32 duration_relative_max;
    f32 duration_scale;
    u8 scalable_duration;
    AnimCtrl *unk3C;
} BaAnim;

s32 baanim_get_size(void);
void __baanim_applyBottlesBonus(s32 arg0, s32 arg1);
void baanim_init(PlayerState *self);
void baanim_free(PlayerState *self);
void baanim_update(PlayerState *self);
void baanim_defrag(PlayerState *self);
void baanim_getTranslationBoneScale(PlayerState *self, f32 arg1[3]);
void baanim_setTranslationBone(PlayerState *self, s32 arg1);
void baanim_setAnimTimer(PlayerState *self, f32 arg1);
void baanim_setDurationRange(PlayerState *self, f32 min, f32 max);
void baanim_setCallback(PlayerState *self, void (*arg1)(s32, s32));
void baanim_setTranslationBoneHidden(PlayerState *self, s32 arg1);
void baanim_setSpeedDurationRange(PlayerState *self, f32, f32, f32, f32);
void baanim_setDurationScale(PlayerState *self, f32 scale);
void baanim_setUpdateType(PlayerState *self, BaAnimUpdateType arg1);
s32 func_8008CA74(PlayerState *self);
void baanim_updateAnimation(PlayerState *self);
AnimCtrl* baanim_getAnimCtrlPtr(PlayerState* self);
f32 baanim_getTimer(PlayerState *self);
int baanim_isStopped(PlayerState *self);
int  baanim_isAt(PlayerState *self, f32 timer);
void baanim_playForDuration_loopSmooth(PlayerState *self, AssetId anim_id, f32 duration);
void baanim_playForDuration_loop(PlayerState *self, AssetId anim_id, f32 duration);
void baanim_playForDuration_loopStartingAt(PlayerState *self, AssetId anim_id, f32 duration, f32 start);
void baanim_playForDuration_onceSmooth(PlayerState *self, AssetId anim_id, f32 duration);
void baanim_playForDuration_onceSmoothStartingAt(PlayerState *self, AssetId anim_id, f32 duration, f32 start);
void baanim_playForDuration_once(PlayerState* self, AssetId anim_id, f32 duration);
void baanim_playForDuration_onceStartingAt(PlayerState *self, AssetId anim_id, f32 duration, f32 start);
void baanim_setEnd(PlayerState *self, f32 end_position);
void baanim_setEndAndDuration(PlayerState *self, f32 end_position, f32 duration);
void baanim_initViewModelAnimCtrl(PlayerState *self);
void baanim_freeViewModelAnimCtrl(PlayerState *self);
AnimCtrl *baanim_getViewModelAnimCtrl(PlayerState *self);
void func_8008D058(PlayerState *self);

#endif
