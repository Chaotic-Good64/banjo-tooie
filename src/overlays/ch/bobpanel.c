#include "ch/bobpanel.h"

void chbobpanel_update(Actor* arg0)
{
    _sudeflect_updateCylinderCollisions(arg0->position, actor_getModelHeight(arg0), 0.0f, actor_getModelRadius(arg0), 0x1E);
}

s32 chbobpanel_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x1F)
    {
        actor_preDraw(arg0);
        modelRender_setAppendageVisibility(2, 3);
        modelRender_setAppendageVisibility(3, 1);
        modelRender_setAppendageVisibility(4, 1);
        return 1;
    }
    return 0;
}
extern ActorData D_808000C0_chbobpanel;
ActorData* chbobpanel_getActorData()
{
    return &D_808000C0_chbobpanel;
}
