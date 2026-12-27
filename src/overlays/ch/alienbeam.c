#include "ch/alienbeam.h"

extern ActorData D_808001A0_chalienbeam;
ActorData* chalienbeam_getActorData()
{
    return &D_808001A0_chalienbeam;
}
void chalienbeam_init(Actor* actor)
{
    ml_vec3f_copy(&actor->actorDataf, actor->position);
    actor->position[1] += 600.0f;
    ml_vec3f_copy(&actor->actorDataf[4], actor->position);
    actor->unk58 = 3.0f;
    actor->unk7A_14 = 2;
    _subaddiefade_setAlpha(actor, 0xC0);
}

void chalienbeam_update(Actor* actor)
{
    s32 sp2C;

    if (actor->unk70_10 == 1)
    {
        sp2C = timer_reachedZero(&actor->unk58);
        ml_vec3f_interpolate(actor->position, &actor->actorDataf[4], &actor->actorDataf[0], ml_mapEaseInOut_f(actor->unk58, 0.0f, 3.0f, 1.0f, 0.0f));
        if (sp2C != 0)
        {
            func_80102424(actor, 2);
        }
    }
}

s32 chalienbeam_eventHandler(Actor* actor, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
        case 0x4F:
            _subaddiefade_startFadeOut(actor);
            func_80102424(actor, 3);
            break;
        default:
            return 0;
    }
    return 1;
}

void chalienbeam_draw(Actor* actor, GraphicsBuffers* arg1) {
    Vec3f sp1C;

    coords_setTargetRotation(&sp1C);
    actor->rotation[1] = sp1C.pos.y;
    func_80101870(actor, arg1);
}

