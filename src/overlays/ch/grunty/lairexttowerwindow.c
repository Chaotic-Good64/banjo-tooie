#include "ch/grunty/lairexttowerwindow.h"

void chgruntylairexttowerwindow_spawnBreakEffects(Actor* arg0);
extern s32 D_808000D0_chgruntylairexttowerwindow;
extern s32 D_8080013C_chgruntylairexttowerwindow;
extern ActorData D_80800150_chgruntylairexttowerwindow;

void chgruntylairexttowerwindow_init(s32 arg0) 
{
}

s32 chgruntylairexttowerwindow_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x40:
        _chexploder_queueAtPosition(arg0, arg0->position, 0xCU);
        break;
    case 0x90:
        chgruntylairexttowerwindow_spawnBreakEffects(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}

void chgruntylairexttowerwindow_spawnBreakEffects(Actor* arg0)
{
    func_800BABB8(0, arg0->position, arg0->position, arg0->scale, &D_808000D0_chgruntylairexttowerwindow);
    func_800C4AF0(arg0->position, &D_8080013C_chgruntylairexttowerwindow);
}


ActorData* chgruntylairexttowerwindow_getActorData()
{
    return &D_80800150_chgruntylairexttowerwindow;
}
