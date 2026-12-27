#include "common.h"

extern ActorData D_80800180_chspiralgrill;
ActorData* chspiralgrill_getActorData()
{
    return &D_80800180_chspiralgrill;
}
void chspiralgrill_init(Actor *arg0) {
    actor_setDrawListBit(arg0, 0);
    actor_setFlags(arg0, 0x40);
}

#include "gameflags.h"

Actor *actorList_getFromMarker(ActorMarker *);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void _chexploder_setMaxBounces(Actor *, s32);
void _chexploder_queueAtPosition(void *, void *, u32);
void _chexploder_setVelocityRange(Actor *, f32, f32);
extern s32 D_808001C8_chspiralgrill;
void flag_setValueTrue(GameFlag);
void *event_getPointerArg(void);
void ml_translateAngleDist(f32 *, f32, f32);
void ml_vec3f_copy(f32 *, f32 *);
void _subaddieaudioquick_playSound(Actor *, f32[3], s32 *);
Actor *_subaddiefind_findActorByPropId(s32, s32);

s32 chspiralgrill_handleEvent(Actor *actor, s32 arg1, s32 arg2) {
    f32 sp34[3];
    s32 sp30;
    Actor *temp_v0;
    Actor *sp28;

    switch (arg1) {
        case 0x40:
            sp30 = 0x10;
            ml_vec3f_copy(sp34, actor->position);
            ml_translateAngleDist(sp34, actor->rotation[1], 300.0f);
            sp34[1] += 120.0f;
            _chexploder_queueAtPosition(actor, sp34, 0xC);
            temp_v0 = _subaddiefind_findActorByPropId(0x51A, 0);
            if (temp_v0 != NULL) {
                sp30 = 0x11;
            }
            _capod_entrypoint_13((temp_v0 != NULL) ? temp_v0->marker : actor->marker, actor->marker, 0x1A, sp30);
            flag_setValueTrue(FLAG_033_PHYSICAL_SM_PinkSnsEggGrateBroken);
            break;
        case 0x90:
            sp28 = actorList_getFromMarker(event_getPointerArg());
            _subaddieaudioquick_playSound(actor, actor->position, &D_808001C8_chspiralgrill);
            _chexploder_setVelocityRange(sp28, 600.0f, 800.0f);
            _chexploder_setMaxBounces(sp28, 3);
            break;
        default:
            return 0;
    }
    return 1;
}
