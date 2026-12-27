#include "ch/bottles/dead.h"

extern ActorData D_808000C0_chbottlesdead;

void chbottlesdead_init(Actor* arg0) 
{
    actor_setScale(arg0, arg0->scale * 0.15f);
}
void chbottlesdead_update()
{
    player_pushOutOfActorSphere();
}

void chbottlesdead_draw(Actor* arg0, GraphicsBuffers* arg1)
{
    modelRender_setAppendageVisibility(3, 0);
    func_80101870(arg0, arg1);
}

ActorData* chbottlesdead_getActorData()
{
    return &D_808000C0_chbottlesdead;
}
