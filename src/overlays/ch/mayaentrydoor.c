#include "ch/mayaentrydoor.h"

extern ActorData D_808000E0_chmayaentrydoor;

void chmayaentrydoor_init(Unk80800000MayaEntryDoor* arg0)
{
    s32 sp2C;
    if ((_glcutDll_isCutsceneActive(0x67) == 0) && (_sujiggy_isWorldDoorAvailable(0) != 0))
    {
        flag_setValueTrue(FLAG_392_PROGRESS_OPENED_WORLD_MT);
    }
    
    if ((cheat_isActive(0xB) != 0) && (_glcutDll_isCutsceneActive(0x7A) == 0))
    {
        sp2C = -1;
        func_80101FDC(arg0, 4U);
    }
    else
    {
        sp2C = 0x392;
    }
    _chdoormake_openToOffset(arg0, 0, 90.0f, arg0->unk38 * 220.0f, 1, sp2C);
    _chdoormake_setPreset(arg0, 0xD);
    _chdoormake_setMotionSpeed(arg0, 0);
}

ActorData* chmayaentrydoor_getActorData(void) {
    return &D_808000E0_chmayaentrydoor;
}
