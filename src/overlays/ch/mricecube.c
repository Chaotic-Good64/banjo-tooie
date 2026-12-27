#include "ch/mricecube.h"

void chmricecube_updateDialogue(Actor*);
void chmricecube_spawnSteam(Actor*);
void chmricecube_updateSound(Actor*);
extern s32 D_808008B0_chmricecube;
extern s32 D_80800970_chmricecube;
extern u32 D_80800980_chmricecube;
extern s32 D_80800990_chmricecube;
extern f32 D_808009A8_chmricecube;
extern s32 D_808009B8_chmricecube;
extern s32 D_808009C8_chmricecube;
extern u32 D_80800A00_chmricecube;

extern ActorData D_80800928_chmricecube;



ActorData* chmricecube_getActorData()
{
    return &D_80800928_chmricecube;
}
void chmricecube_init(Actor* actor)
{
    ml_vec3f_copy(actor->actorData, actor->position);
    (actor->actorDataf)[5] = 0;
    actor->unk54 = actor->rotation[1];
    actor_setCollision(actor, flag_getValue(FLAG_1C9_FTT_CCL_GEORGE_ICE_CUBE));
    if (_glcutDll_isSpecialCutsceneActive() != 0)
    {
        actor->rotation[1] -= 180.0f;
        func_80102424(actor, 6);
        return;
    }
    if (flag_getValue(FLAG_31B_PROGRESS_HFP_WATER_COOLED) != 0)
    {
        actor_mark_delete(actor);
    }
}

void chmricecube_update(Actor* actor)
{
    f32 sp3C;
    f32 sp38;
    s32 sp34;
    f32 sp30;

    switch (actor->unk70_10)
    {
        case 1:
            chmricecube_updateDialogue(actor);
            return;
        case 2:
            actor->unk64_19 = 1;
            chmricecube_updateSound(actor);
            if (actor_isAnimStopped(actor) != 0)
            {
                func_80102424(actor, 3);
                return;
            }
        default:
            return;
        case 4:
            if (actor_isAnimStopped(actor) != 0)
            {
                actor->unk64_19 = 0;
                func_80102424(actor, 1);
                return;
            }
            break;
        case 5:
            sp3C = time_getDelta();
            (actor->actorDataf)[3] = ml_moveTowards_f((actor->actorDataf)[3], 200.0f, sp3C * 150.0f);
            ml_translateAngleDist(actor->position, actor->unk54, -((actor->actorDataf)[3] * sp3C));
            actor->unk64_19 = 1;
            (actor->actorDataf)[6] = ml_moveTowards_f((f32)(actor->actorDataf)[6], 100.0f, sp3C * 120.0f);
            actor->rotation[1] += (actor->actorDataf)[6] * sp3C;
            if (ml_get_dist_sq_horiz_vec3f(actor->position, actor->actorDataf) > 160000.0f) {
                if (!(actor->unk64_20))
                {
                    _subaddieaudioquick_playSound(actor, actor->position, &D_80800970_chmricecube);
                    actor->unk64_20 = 1;
                }
                (actor->actorDataf)[5] = (actor->actorDataf)[5] + (sp3C * 800.0f);
                actor->position[1] -= sp3C * (actor->actorDataf)[5];
                if (actor->position[1] < (actor->actorDataf)[1] - 8000.0f) {
                    _capod_entrypoint_14();
                    _glcutDll_startCutscene(MAP_127_HP_LAVA_SIDE, 0x49U);
                    return;
                }
            }
            else {
                _subaddieaudioloop_update(actor, actor->position, 1U, &D_80800980_chmricecube);
                return;
            }
            break;
        case 8:
            sp38 = time_getDelta();
            (actor->actorDataf)[6] = ml_moveTowards_f((f32)(actor->actorDataf)[6], 100.0f, sp38 * 120.0f);
            (actor->actorDataf)[5] = (actor->actorDataf)[5] + (sp38 * 800.0f);
            actor->position[1] -= sp38 * (f32)(actor->actorDataf)[5];
            actor->rotation[1] += (actor->actorDataf)[6] * sp38;
            if (actor->position[1] < 600.0f)
            {
                actor->position[1] = 600.0f;
                func_800C4AF0(actor->position, &D_80800990_chmricecube);
                func_80102424(actor, 9);
                actor->unk58 = 4.0f;
                event_sendToActorsOfType(0x439, 0xA, 0x3E7);
                return;
            }
            break;
        case 9:
            sp34 = timer_reachedZero(&actor->unk58);
            sp30 = time_getDelta();
            actor->position[1] = ml_mapEaseInOut_f(actor->unk58, 0, 4.0f, 400.0f, 600.0f);
            actor_setScale(actor, ml_mapEaseInOut_f(actor->unk58, 0, 4.0f, 0.5f, 1.0f));
            _subaddiefade_setAlpha(actor, ml_mapEaseInOut_f(actor->unk58, 0, 4.0f, 0.0f, 255.0f));
            if (actor->unk58 > 1.0f)
            {
                (actor->actorDataf)[6] = ml_moveTowards_f((actor->actorDataf)[6], 0.0f, sp30 * 40.0f);
                chmricecube_spawnSteam(actor);
            }
            actor->rotation[1] += (f32)(actor->actorDataf)[6] * sp30;
            if (sp34 != 0)
            {
                flag_setValueTrue(FLAG_31B_PROGRESS_HFP_WATER_COOLED);
                _glcutDll_finishMapTransition();
                return;
            }
            break;
        case 6:
            chmricecube_updateSound(actor);
            actor->unk64_19 = 1;
            if (actor_isAnimStopped(actor) != 0)
            {
                func_80102424(actor, 7);
            }
            break;
    }
}

s32 chmricecube_eventHandler(Actor* actor, s32 arg1, s32 arg2) {
    s32 pad2;
    f32 sp38[3];
    //I'm just guessing that this is actormarker
    ActorMarker* sp34;
    s32 dialog;
    switch (arg1)
    {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            dialog = ((s16*)&arg2)[0];
            if (_subaddiedialog_findDialogOption(actor, dialog, &D_808008B0_chmricecube, 5) == 1)
            {
                actor_enableCollision(actor);
            }
            if ((actor->unk70_10 == 3) || (actor->unk70_10 == 2))
            {
                func_80102424(actor, 4);
            }
            break;
        case 0x40:
            sp34 = arg2;
            actor_disableMarkerCollision(actor);
            ml_vec3f_copy(sp38, actor->position);
            ml_translateAngleDist(sp38, actor->rotation[1], 300.0f);
            character_launchToPosition(sp34->unk18_5, sp38);
            _capod_entrypoint_13(actor->marker, NULL, 0U, 0x831U);
            func_80102424(actor, 5);
            _subaddieDll_entrypoint_4(actor, 1U);
            actor_disableCollision(actor);
            soundEffect_play(0xE);
            break;
        case 0x49:
            if ((map_getCurrent() == MAP_127_HP_LAVA_SIDE) && (_glcutDll_isCutsceneActive(0x49U) != 0))
            {
                _subaddiedialog_show(actor->marker, 0x13CCU, 4U, NULL, 0xA9U);
                func_80102424(actor, 8);
                _subaddieDll_entrypoint_4(actor, 1U);
                (actor->actorDataf)[6] = 100.0f;
                (actor->actorDataf)[5] = 1200.0f;
                _capod_entrypoint_13(actor->marker, NULL, 0x13U, 0x2831U);
                break;
            }
            return 0;
        case 0x52:
            _gcdialogcamera_setScaledView(&D_808009A8_chmricecube, actor->scale);
            break;
        case EVENT_95_ACTOR_SPAWNED:
            if ((map_getCurrent() == MAP_127_HP_LAVA_SIDE) && (_glcutDll_isCutsceneActive(0x49U) == 0))
            {
                actor_mark_delete(actor);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chmricecube_draw(Actor* actor, GraphicsBuffers* arg1)
{
    modelRender_setAppendageVisibility(3, actor->unk64_19);
    func_80101870(actor, arg1);
}

void chmricecube_updateDialogue(Actor* actor) {
    _subaddiedialog_tryStartDialogSet(actor, actor->position, &D_808009B8_chmricecube, &D_808008B0_chmricecube, 5);
}

void chmricecube_spawnSteam(Actor* actor)
{
    f32 sp34[3];
    f32 sp28[3];

    if (timer_reachedZero_dupe(&(actor->actorDataf)[4]) != 0)
    {
        ml_vec3f_copy(&sp34, actor->position);
        sp34[1] = 200.0f;
        ml_vec3f_copy(&sp28, actor->position);
        sp28[1] = 600.0f;
        particleEmitter_spawnFromCommands(&sp28, &sp34, actor->scale, 5, &D_808009C8_chmricecube);
        (actor->actorDataf)[4] = rand_fBounded(0.1f, 0.15f);
    }
}

void chmricecube_updateSound(Actor* actor) {
    _subaddieaudioquick_playAtAnimTime(actor, actor->position, &D_80800A00_chmricecube, 0.1f);
}