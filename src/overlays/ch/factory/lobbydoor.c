#include "common.h"

extern ActorData D_80800160_chfactorylobbydoor;
ActorData* chfactorylobbydoor_getActorData()
{
    return &D_80800160_chfactorylobbydoor;
}
s32 _chdoormake_openToOffset(s32, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(s32, f32);

void chfactorylobbydoor_init(s32 arg0) {
    if ((map_getReturnMap() == 1) && ((collectable_isSpawned(0x35, 1) == 0) || (bs_getStoredTransformation() != 1))) {
        func_80101FDC(arg0, 1);
    }
    if (_chdoormake_openToOffset(arg0, 0.0f, 90.0f, 200.0f, 8, -1) != 0) {
        _chdoormake_setMotionSpeed(arg0, 1.5f);
        _chdoormake_setPreset(arg0, 5);
    }
}

void chfactorylobbydoor_update(s32 arg0)
{
    func_808000D0_chfactorylobbydoor();
    _chdoor_update(arg0);
}
extern s32 D_808001A8_chfactorylobbydoor;
int func_808000D0_chfactorylobbydoor(arg0)
    Actor *arg0;
{
    if (_subaddiedialog_tryStartConfiguredDialog(arg0, arg0->position, &D_808001A8_chfactorylobbydoor)) {
        _chmrtannoy_playAlarmSound();
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chfactorylobbydoor_arg2;

s32 chfactorylobbydoor_eventHandler(Actor *this, s32 arg1, Struct_chfactorylobbydoor_arg2 arg2) {
    if (arg1 == 0x2E) {
        if (arg2.unk0 == 0x1370) {
            event_sendToActor(this, 7, 0);
        }
        return 1;
    }
    _chdoor_eventHandler(this, arg1, *(s32 *)&arg2);
}
