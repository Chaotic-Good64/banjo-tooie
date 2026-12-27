#include "common.h"
#include "gameflags.h"


s32 modelRender_setAxisScale(f32, f32, s32);
                       /* extern */
s32 func_80101870(s32, s32);



void chfactorystationdoors_init(s32 arg0) {
    if (_glcutDll_isCutsceneActive(0x44) == 0) {
        if (flag_getValue(FLAG_163_STATION_UNLOCKED_GI) != 0) {
            actor_mark_delete(arg0);
            return;
        }
        func_80101FDC(arg0, 1);
    }
}

f32 actor_getModelHeight(Actor *);
extern s32 D_8080025C_chfactorystationdoors;
extern s32 D_80800250_chfactorystationdoors;
f32 ml_map_f(f32, f32, f32, f32, f32);

void chfactorystationdoors_update(Actor *this) {
    switch (this->unk70_10) {
        case 1:
            func_80103110(this, 0);
            break;
        case 2:
            if (timer_reachedZero_dupe(&this->unk58)) {
                _subaddieaudioloop_freeActorSource(this);
                _subaddieaudioquick_playSound(this, this->position, &D_8080025C_chfactorystationdoors);
                func_80101FDC(this, 3);
            } else {
                _subaddieaudioloop_update(this, this->position, 1, &D_80800250_chfactorystationdoors);
            }
            this->position[1] = *(f32 *)((u8 *)this + 0x34) + ml_map_f(this->unk58, 9.0f, 0.0f, 0.0f, actor_getModelHeight(this) * 1.65f);
            break;
        case 3:
            func_80103110(this, 0);
            break;
    }
}
                          /* extern */

void chfactorystationdoors_draw(s32 arg0, s32 arg1) {
    modelRender_setAxisScale(1.07f, 1.65f, 0x3F800000);
    func_80101870(arg0, arg1);
}


typedef struct {
    s32 unk0;
    u8 pad4[0x4];
    f32 unk8;
    u8 padC[0x28];
    f32 unk34;
    u8 pad38[0x10];
    f32 unk48;
    u8 pad4C[0xC];
    f32 unk58;
} Struct_factory_stationdoors_arg0;

s32 chfactorystationdoors_eventHandler(Struct_factory_stationdoors_arg0 *arg0, s32 arg1, s32 arg2) {
    if ((arg1 == 0x49) && (_glcutDll_isCutsceneActive(0x44) != 0)) {
        arg0->unk34 = (f32) arg0->unk8;
        func_80101FDC(arg0, 2);
        arg0->unk58 = 9.0f;
        if (arg0->unk48 == 90.0f) {
            _capod_entrypoint_13(arg0->unk0, 0, 5, 0x900);
        }
        return 1;
    }
    return 0;
}

extern ActorData D_80800268_chfactorystationdoors;
ActorData* chfactorystationdoors_getActorData()
{
    return &D_80800268_chfactorystationdoors;
}
