#include "common.h"

s32 actor_isWithinActiveRegion(Actor*);
u32 character_getActiveIndex(void);

typedef struct {
    u8 pad0[0x8];
    f32 unk8;
    u8 padC[0x28];
    f32 unk34;
    u8 pad38[0x20];
    f32 unk58;
} Struct_factory_btwmdoor_arg0;

void chfactorybtwmdoor_init(Struct_factory_btwmdoor_arg0 *arg0) {
    arg0->unk34 = (f32) arg0->unk8;
    if ((actor_isWithinActiveRegion(arg0) != 0) && (character_includedInTransformMask(character_getActiveIndex(), 0x40) != 0)) {
        arg0->unk58 = 3.0f;
        return;
    }
    arg0->unk58 = 0.0f;
}

s32 timer_reachedZero_dupe(f32*);
s32 _subaddiedialog_show(ActorMarker*, u32, u32, f32*, u32);
void _chmrtannoy_playAlarmSound();
void _subaddieaudioquick_playSound(Actor*, f32[3], s32*);
void func_80101FDC(Actor*, u32);
s32 timer_reachedValueInc(f32*, f32);
void _subaddieaudioloop_freeActorSource(Actor*);
s32 _subaddieaudioloop_update(Actor*, f32*, u32, u32*);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
f32 actor_getModelHeight(Actor*);

extern s32 D_80800320_chfactorybtwmdoor;
extern s32 D_8080032C_chfactorybtwmdoor;
extern s32 D_80800338_chfactorybtwmdoor;

void chfactorybtwmdoor_update(Actor *this) {
    switch (this->unk70_10) {
    case 1:
        if (timer_reachedZero_dupe(&this->actorDataf[3])) {
            this->actorDataf[3] = 0.5f;
            if (actor_isWithinActiveRegion(this) && this->unk58 != 3.0f) {
                if (character_includedInTransformMask(character_getActiveIndex(), 0x40)) {
                    if (!this->unk74_30) {
                        _subaddiedialog_show(this->marker, 0x1336, 7, this->position, 0xA3);
                        this->unk74_30 = TRUE;
                        _chmrtannoy_playAlarmSound();
                    }
                    _subaddieaudioquick_playSound(this, this->position, &D_80800338_chfactorybtwmdoor);
                    func_80101FDC(this, 2);
                } else if (!this->unk74_29) {
                    _subaddiedialog_show(this->marker, 0x1335, 7, this->position, 0xA3);
                    this->unk74_29 = TRUE;
                    _chmrtannoy_playAlarmSound();
                }
            } else if ((!actor_isWithinActiveRegion(this) || !character_includedInTransformMask(character_getActiveIndex(), 0x40)) && this->unk58 != 0.0f) {
                _subaddieaudioquick_playSound(this, this->position, &D_80800338_chfactorybtwmdoor);
                func_80101FDC(this, 3);
            }
        }
        break;
    case 2:
        if (timer_reachedValueInc(&this->unk58, 3.0f)) {
            this->actorDataf[3] = 0.5f;
            _subaddieaudioloop_freeActorSource(this);
            _subaddieaudioquick_playSound(this, this->position, &D_8080032C_chfactorybtwmdoor);
            func_80101FDC(this, 1);
        } else {
            _subaddieaudioloop_update(this, this->position, 1, &D_80800320_chfactorybtwmdoor);
        }
        break;
    case 3:
        if (timer_reachedZero_dupe(&this->unk58)) {
            this->actorDataf[3] = 0.5f;
            _subaddieaudioloop_freeActorSource(this);
            _subaddieaudioquick_playSound(this, this->position, &D_8080032C_chfactorybtwmdoor);
            func_80101FDC(this, 1);
        } else {
            _subaddieaudioloop_update(this, this->position, 1, &D_80800320_chfactorybtwmdoor);
        }
        break;
    }
    this->position[1] = this->actorDataf[7] + ml_map_f(this->unk58, 0.0f, 3.0f, 0, actor_getModelHeight(this));
}

extern ActorData D_80800344_chfactorybtwmdoor;
ActorData* chfactorybtwmdoor_getActorData()
{
    return &D_80800344_chfactorybtwmdoor;
}
