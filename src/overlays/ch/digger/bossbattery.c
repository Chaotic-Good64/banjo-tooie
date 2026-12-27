#include "ch/digger/bossbattery.h"

extern ActorData D_808002F0_chdiggerbossbattery;
extern u32 D_80800338_chdiggerbossbattery;

ActorData* chdiggerbossbattery_getActorData()
{
    return &D_808002F0_chdiggerbossbattery;
}
void chdiggerbossbattery_init(Actor* arg0)
{
    ml_vec3f_copy(&arg0->actorData[0], arg0->position);
    ml_vec3f_clear(arg0->position);
    actor_setScale(arg0, 0.25f);
    arg0->unk58 = rand_fBounded(1.5f, 3.0f);
    if (flag_getValue(arg0->unk74_7 + 0xA1D) != 0)
    {
        actor_mark_delete(arg0);
    }
}

void chdiggerbossbattery_update(Actor* arg0)
{
    f32 sp2C[3];
    f32 var_f0;

    _subaddieaudioloop_update(arg0, &arg0->actorData[0], 1U, &D_80800338_chdiggerbossbattery);
    if (timer_reachedZero(&arg0->unk58) != 0) {
        ml_vec3f_copy(sp2C, &arg0->actorData[0]);
        if (rand_percentChance(0.5f) != 0)
        {
            var_f0 = 1.0f;
        }
        else
        {
            var_f0 = -1.0f;
        }
        ml_translateAngleDist(sp2C, var_f0 * 90.0f, 80.0f);
        sp2C[1] += 300.0f;
        _chelectricfence_spawnSpark(arg0, sp2C);
        arg0->unk58 = rand_fBounded(1.5f, 3.0f);
    }
}

s32 chdiggerbossbattery_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp2C[3];
    Actor* temp_v0;
    Actor* temp_v0_2;

    switch (arg1)
    {
    case 0x40:
        ml_vec3f_copy(sp2C, arg0->actorDataf);
        ml_translateAngleDist(sp2C, arg0->rotation[1], -400.0f);
        sp2C[1] -= 80.0f;
        flag_setValueTrue(arg0->unk74_7 + 0xA1D);
        actor_disableMarkerCollision(arg0);
        _chexploder_queueAtPosition(arg0, sp2C, 0xCU);
        soundEffect_play(0xE);
        temp_v0 = _subaddiefind_findNearestOtherActor(arg0, arg0->unk6C_9, -1, 0);
        if (temp_v0 != NULL)
        {
            actor_disableCollision(temp_v0);
        }
        break;
    case 0x90:
        temp_v0_2 = actorList_getFromMarker(event_getPointerArg());
        _chexploder_setAppendageVisibility(temp_v0_2, 1, 2);
        _chexploder_setParticleEffect((s32)temp_v0_2, 2U, 1.0f);
        _chexploder_setImpactSoundPreset((s32)temp_v0_2, 1U);
        break;
    case EVENT_95_ACTOR_SPAWNED:
        func_80103140(arg0, ((u16*)&D_808002F0_chdiggerbossbattery)[arg0->unk74_7 - 4], 0U);
        break;
    case EVENT_1F_ACTOR_ONSCREEN:
        actor_preDraw(arg0);
        modelRender_setAppendageVisibility(1, 1);
        break;
    default:
        return 0;
    }
    return 1;
}