#include "common.h"
#include "gameflags.h"
#include "ch/aliendad.h"
#include "ca/pod.h"
#include "ch/bad/shad.h"
#include "core1/1E2F380.h"
#include "su/baddieaudioquick.h"
#include "su/deflect.h"
#include "su/expression.h"
typedef struct {
    s16 homePosition[3];
    s16 homeYaw;
    u8 unk8[3];
    u8 unkB;
    f32 unkC[3];
    s16 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    ActorMarker *kids[3];
    ActorMarker *lifeForceSpell;
    u8 unk38;
    u8 unk39;
} Struct_chaliendad;

// Extra memory of the actor behind D_80802704.
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 yaw;
} Struct_chaliendad_1EB4;

ActorMarker *_chlifeforcespell_spawn(Actor **, f32 *, s32, f32, s32);
void _chlifeforcespell_updateColor(Actor *, ActorMarker *, f32 *);

void chaliendad_setAnimationMode(Actor *actor, s32 arg1);
void chaliendad_updateAnimationPhaseReverse(Actor *actor);
void chaliendad_updateDialogueOptions(Actor *actor);
void chaliendad_startConversation(Actor *actor);
void chaliendad_stopCamera(Actor *actor);
void chaliendad_setCameraMode(Actor *actor, s32 arg1, s32 arg2);
void chaliendad_startCamera(Actor *actor, s32 arg1, s32 arg2, ActorMarker *arg3);
s32 chaliendad_countKidsRescued(void);
void chaliendad_initExpression(Actor *actor);
void chaliendad_freeExpression(Actor *actor);
void chaliendad_checkLanding(Actor *actor);
void chaliendad_updateDialogue(Actor *actor, s32 textId, s32 arg2);
void chaliendad_playDialogueSound(Actor *actor, s32 textId, s32 arg2);
s32 chaliendad_updateCameraState(Actor *actor, s32 arg1, s32 arg2);
void chaliendad_updateAnimation(Actor *actor);
void chaliendad_updateIdleAnimation(Actor *actor);
void chaliendad_updateAnimationPhaseForward(Actor *actor);
void chaliendad_updateTurnSpeed(Actor *actor);
void chaliendad_updateSound(Actor *actor);
void chaliendad_startMovement(Actor *actor);

#include "ch/aliendad.h"

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chaliendad_Anim;

void chaliendad_actor45A_update(Actor *actor);
void chaliendad_actor45A_draw(Actor *actor, GraphicsBuffers *gfx);
void chaliendad_actor45A_free(Actor *actor);
void chaliendad_actor45A_init(Actor *actor);
s32 chaliendad_actor45A_eventHandler(Actor *actor, ActorEventId event, s32 arg2);
void chaliendad_actor467_update(Actor *arg0);
void chaliendad_actor467_init(Actor *actor);
void chaliendad_actor45B_update(Actor *actor);
void chaliendad_updatePath(Actor *actor);
void chaliendad_actor45B_draw(Actor *arg0, s32 arg1);
void chaliendad_actor45B_init(Actor *actor);

subaddiedialog_UnkStruct1 D_808025C0_chaliendad[3] = {
    { 0x601, -1, 2, 0 },
    { 0x1000, 0x12D5, 2, 0 },
    { 0xFFFEDFFF, 0x120F, 3, 0 },
};

f32 D_808025D8_chaliendad[3] = { 1.5f, 3.0f, 4.5f };
f32 D_808025E4_chaliendad[4] = { 270.0f, 200.0f, 180.0f, 80.0f };

Struct_chaliendad_Anim D_808025F4_chaliendad[16] = {
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 13.0f, 0x363, 2 },
    { 0.58f, 0x364, 1 },
    { 0.58f, 0x364, 1 },
    { 5.95f, 0x365, 514 },
    { 5.95f, 0x365, 132 },
    { 5.95f, 0x365, 132 },
    { 6.5f, 0x366, 66 },
    { 2.29f, 0x367, 1 },
    { 2.29f, 0x367, 1 },
    { 2.0f, 0x368, 2 },
    { 2.29f, 0x367, 1 },
    { 3.35f, 0x328, 2 },
    { 3.35f, 0x328, 132 },
    { 0.0f, 0, 0 },
};

ActorData D_80802674_chaliendad = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x45A,
    /*0x4*/ 0x807,
    /*0x6*/ 9,
    /*0x8*/ D_808025F4_chaliendad,
    /*0xC*/ chaliendad_actor45A_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chaliendad_actor45A_draw,
    /*0x18*/ 0xBB8,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4,
    /*0x26*/ 0x60,
    /*0x28*/ chaliendad_actor45A_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x3C,
    /*0x32*/ 0,
    /*0x34*/ chaliendad_actor45A_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8440,
    /*0x3E*/ 0x412,
    /*0x40*/ chaliendad_actor45A_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808026BC_chaliendad = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x467,
    /*0x4*/ 0x7FB,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chaliendad_actor467_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x1004,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chaliendad_actor467_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80802704_chaliendad = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x45B,
    /*0x4*/ 0x6FC,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chaliendad_actor45B_update,
    /*0x10*/ chaliendad_updatePath,
    /*0x14*/ chaliendad_actor45B_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x1400,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0xC,
    /*0x32*/ 0,
    /*0x34*/ chaliendad_actor45B_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_8080274C_chaliendad[6] = { 0x001303FF, 0x000D00D9, 0x00F30001, 0x03201388, 0x00161F40, 0x00000000 };
u32 D_80802764_chaliendad[4] = { 0x001304B5, 0x000A00D9, 0x00020016, 0x61A80000 };
u32 D_80802774_chaliendad[4] = { 0x001304CE, 0x000A0170, 0x00020018, 0x00000000 };
u32 D_80802784_chaliendad[4] = { 0x00130446, 0x000A0199, 0x00020018, 0x00000000 };
u32 D_80802794_chaliendad[4] = { 0x001305CC, 0x000A0133, 0x00020018, 0x00000000 };
u32 D_808027A4_chaliendad[4] = { 0x001305CD, 0x000A0133, 0x00020018, 0x00000000 };
s32 D_808027B4_chaliendad[3] = { 0x001305F0, 0x00020016, 0x75300000 };
u32 D_808027C0_chaliendad[3] = { 0x0013041F, 0x00020018, 0x00000000 };
s32 D_808027CC_chaliendad[2] = { 0x00130415, 0x00020000 };

s32 D_808027D4_chaliendad[10] = {
    0x001D0821, 0x00160200, 0x002B0A00, 0x0A000022, 0x00CC00CC, 0x03800380, 0x00150000, 0x00C0001E,
    0x00040004, 0x00000000,
};

s32 D_808027FC_chaliendad[3] = { 0x001305F1, 0x000D00F3, 0x010C0000 };
s32 D_80802808_chaliendad[3] = { 0x001305F1, 0x000D00F3, 0x010C0000 };
s32 D_80802814_chaliendad[2] = { 0x001305EF, 0x00020000 };
s32 D_8080281C_chaliendad[2] = { 0x0013051C, 0x00020000 };
subaddiedialog_UnkStruct2 D_80802824_chaliendad = { 0, 0, 450, 98, 0, 12, 6, 60, 10 };
u32 D_80802834_chaliendad[5] = { 0x001304DF, 0x00162EE0, 0x00020001, 0x07D01F40, 0x00000000 };

ActorData* chaliendad_actor45A_getActorData(void) {
    return &D_80802674_chaliendad;
}

ActorData*chaliendad_actor467_getActorData(void) {
    return &D_808026BC_chaliendad;
}

ActorData* chaliendad_actor45B_getActorData(void) {
    return &D_80802704_chaliendad;
}
void chaliendad_actor45A_init(Actor *actor) {
    Struct_chaliendad *mem = actor_getAdditionalMem(actor, 0);

    ml_vec3f_to_vec3s(mem->homePosition, actor->position);
    ml_vec3f_copy(&actor->actorDataf[4], actor->position);
    mem->homeYaw = actor->rotation[1];
    chaliendad_setAnimationMode(actor, 0);
    if (chaliendad_countKidsRescued() == 3) {
        actor_mark_delete(actor);
    }
}

void chaliendad_actor45A_update(Actor *actor) {
    Struct_chaliendad *mem = actor_getAdditionalMem(actor, 0);
    SUEXPRESSION_STRUCT_2 *expression = actor_getAdditionalMem(actor, 1);
    Actor *spaceship;
    f32 position[3];
    s32 i;
    s32 landed;
    f32 step;
    s32 done;
    Actor *target;
    f32 joint[3];

    if (expression != NULL) {
        if (actor_getAnimIndex(actor) != 0x367) {
            _suexpression_setPlayerGazeSuppression(expression, 1);
        }
        _suexpression_update(expression, actor->marker, 0);
    }
    switch (actor->unk70_10) {
        case 2:
            ml_vec3f_copy(&actor->actorDataf[4], actor->position);
            if (_subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80802764_chaliendad, 0.55f)) {
                rumble_playEven(0, 0.7f, 0.3f);
            }
            if (_subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80802774_chaliendad, 0.71f)) {
                rumble_playEven(0, 1.0f, 0.3f);
            }
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80802784_chaliendad, 0.92f);
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80802794_chaliendad, 0.56f);
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_808027A4_chaliendad, 0.75f);
            mem->unk39 = _subaddieaudioloop_setActive(mem->unk39, actor->position, actor_isAnimTimerInRange(actor, 0.25f, 0.9f), D_808027B4_chaliendad, actor->unk70_0);
            if (actor_isAnimStopped(actor)) {
                ml_vec3s_to_vec3f(actor->position, mem->homePosition);
                actor->position[1] += 6500.0f;
                actor->rotation[1] = mem->homeYaw;
                func_80102424(actor, 3);
                _subaddiedialog_show(actor->marker, 0x1288, 0x44, actor->position, 0x62);
                chaliendad_startCamera(actor, 7, 0x31, NULL);
                actor->actorDataf[3] = 800.0f;
                spaceship = _subaddiefind_findActorByPropId(0x45B, 0);
                func_80102424(spaceship, 4);
                spaceship->unk64_16 = TRUE;
            }
            break;
        case 3:
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_8080274C_chaliendad, 0.4f);
            actor->actorDataf[3] += time_getDelta() * 600.0f;
            actor->position[1] -= time_getDelta() * actor->actorDataf[3];
            break;
        case 4:
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_8080274C_chaliendad, 0.4f);
            actor->actorDataf[3] += time_getDelta() * 400.0f;
            actor->position[1] -= time_getDelta() * actor->actorDataf[3];
            break;
        case 5:
            if (_subaddieaudioquick_playAtAnimTime(actor, actor->position, D_808027C0_chaliendad, 0.155f)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_808027CC_chaliendad);
                rumble_playEven(0, 2.0f, 0.3f);
                ml_vec3f_copy(position, actor->position);
                ml_translateAngleDist(position, actor->rotation[1], -100.0f);
                particleEmitter_spawnFromCommands(position, NULL, 1.2f, 1, D_808027D4_chaliendad);
                _subaddiedialog_show(actor->marker, 0x1289, 0x44, actor->position, 0x62);
            }
            if (actor_isAnimAt(actor, 0.9f)) {
                chaliendad_setAnimationMode(actor, 1);
            }
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 6);
                _subaddieDll_entrypoint_4(actor, 0);
            }
            break;
        case 7:
            if (timer_reachedZero(&actor->unk58)) {
                func_80102424(actor, 8);
            }
            break;
        case 8:
            if (actor_isAnimAt(actor, 0.1f)) {
                chaliendad_setAnimationMode(actor, 3);
            }
            if (actor_isAnimStopped(actor)) {
                flag_setValueTrue(FLAG_376_PROGRESS_MUMBO_MAGIC_LIFEFORCE_ALIEN_ALIVE);
                chaliendad_setCameraMode(actor, 3, 1);
                _subaddiedialog_show(actor->marker, 0x1287, 0xE, actor->position, 0x62);
                func_80102424(actor, 0xA);
            }
            break;
        case 11:
            if (actor_isAnimAt(actor, 0.2f)) {
                func_80108B04(actor, 3);
            }
            if (actor_isAnimStopped(actor) && timer_reachedZero(&actor->unk58)) {
                chaliendad_stopCamera(actor);
                event_sendToActorByMarker(mem->kids[0], 0x4A, 0);
                func_80102424(actor, 9);
            }
            break;
        case 9:
            chaliendad_updateDialogueOptions(actor);
            break;
        case 12:
            landed = 0;
            for (i = 0; i < 3; i++) {
                if (timer_reachedZero(&mem->unkC[i])) {
                    event_sendToActorByMarker(mem->kids[i], 0x4E, 0);
                    mem->unk8[i] = TRUE;
                    mem->unkB = TRUE;
                }
                if (mem->unk8[i]) {
                    landed++;
                }
            }
            if (landed == 3) {
                chaliendad_startCamera(actor, 0x41, 0x30, NULL);
                func_80102424(actor, 0xD);
                func_80108B04(actor, 2);
                actor->unk58 = 2.0f;
            }
            break;
        case 13:
            if (actor_isAnimStopped(actor) && timer_reachedZero(&actor->unk58)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_808027FC_chaliendad);
                func_80102424(actor, 0xE);
                actor->unk58 = 4.0f;
                actor->actorDataf[3] = 50.0f;
                actor->actorDataf[0] = 0.5f;
            }
            break;
        case 14:
            done = timer_reachedZero(&actor->unk58);
            actor->actorDataf[3] += time_getDelta() * 100.0f;
            step = actor->actorDataf[3] * time_getDelta();
            actor->position[1] += step;
            if (timer_reachedZero(&actor->actorDataf[0])) {
                _subaddieaudioquick_playSound(actor, actor->position, D_80802808_chaliendad);
            }
            if (done) {
                target = _subaddiefind_findActorByPropId(0x45B, 0);
                event_sendToActorByMarker(actor->unk3C, 0x4F, 0);
                actor->unk3C = NULL;
                collectable_spawnItem(0x45, 1, actor->position, 0, NULL);
                chaliendad_startCamera(actor, 0x47, 0x31, target->marker);
                chaliendad_startMovement(target);
                actor->unk64_16 = FALSE;
                func_80102424(actor, 0xF);
            }
            break;
    }
    mem->unk38 = _subaddieaudioloop_setActive(mem->unk38, actor->position, mem->unkB, D_80802814_chaliendad, actor->unk70_0);
    if (_subaddieskeleton_getBonePosition(actor, 0x2C, joint)) {
        _sudeflect_updateSphereCollisions(joint, 0, 125.0f, 2);
    }
    if (_subaddieskeleton_getBonePosition(actor, 1, joint)) {
        _sudeflect_updateSphereCollisions(joint, 0, 125.0f, 2);
    }
    chaliendad_updateAnimation(actor);
    if (actor->unk7C_12) {
        _chbadshad_updateSkeletonShadow(actor, 3, actor->scale * 2.0f, 0);
    }
}

void chaliendad_actor45A_free(Actor *actor) {
    Struct_chaliendad *mem = actor_getAdditionalMem(actor, 0);

    mem->unk38 = _subaddieaudioloop_freeSource(mem->unk38);
    mem->unk39 = _subaddieaudioloop_freeSource(mem->unk39);
    chaliendad_freeExpression(actor);
}

void chaliendad_actor45A_draw(Actor *actor, GraphicsBuffers *gfx) {
    Struct_chaliendad *mem = actor_getAdditionalMem(actor, 0);
    f32 rotation[3];
    f32 spellColor[3];
    f32 color[3];

    if (actor->unk70_10 == 2) {
        coords_setView(actor->position, rotation);
        ml_translateAngleDist_3D(actor->position, rotation[0], rotation[1], -1000.0f);
        actor->rotation[1] = rotation[1];
        actor->rotation[0] = rotation[0] + 15.0f;
        modelRender_setAppendageVisibility(3, 1);
    } else {
        modelRender_setAppendageVisibility(3, 0);
    }
    modelRender_setAppendageVisibility(1, actor->unk7A_9 + 1);
    modelRender_setAppendageVisibility(2, actor->unk7A_9 + 1);
    if (mem->lifeForceSpell != NULL) {
        _subaddiefade_getColor(actor, color);
        _chlifeforcespell_updateColor(actor, mem->lifeForceSpell, spellColor);
        _subaddiefade_setColor(actor, spellColor);
        func_80101870(actor, gfx);
        _subaddiefade_setColor(actor, color);
    } else {
        func_80101870(actor, gfx);
    }
}

s32 chaliendad_actor45A_eventHandler(Actor *actor, ActorEventId event, s32 arg2) {
    Struct_chaliendad *mem = actor_getAdditionalMem(actor, 0);

    switch (event) {
        case 0x95:
            chaliendad_checkLanding(actor);
            return 1;
        case 0x2E:
            chaliendad_updateDialogue(actor, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            return 1;
        case 0x2F:
            chaliendad_playDialogueSound(actor, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            return 1;
        case 0x3D:
            switch (arg2) {
                case 0: {
                    f32 position[3];

                    ml_vec3f_copy(position, actor->position);
                    position[1] += 60.0f;
                    mem->lifeForceSpell = _chlifeforcespell_spawn(&actor, position, 0x96, 3.2f, 0x12);
                    break;
                }
                case 1: {
                    f32 position[3];

                    ml_vec3f_copy(position, actor->position);
                    position[1] += 2000.0f;
                    func_80108528(0x45B, position, 0, &actor);
                    break;
                }
                case 2: {
                    Actor *child = func_80108528(0x466, actor->position, 0, &actor);

                    actor->unk3C = child->marker;
                    break;
                }
                case 3: {
                    f32 position[3];
                    Actor *child;

                    if (_subaddieskeleton_tryGetReferencePosition(actor->marker, 4, position)) {
                        child = func_80108528(0x467, position, 0, &actor);
                        child->unk3C = actor->marker;
                    }
                    break;
                }
            }
            break;
        case 0x4B:
            func_80108B04(actor, 0);
            chaliendad_startCamera(actor, 0x15, 0x30, NULL);
            func_80102424(actor, 7);
            actor->unk58 = 6.0f;
            break;
        case 0x4C:
            mem->lifeForceSpell = NULL;
            break;
        case 0xB:
            switch (arg2) {
                case 7:
                    ml_vec3s_to_vec3f(actor->position, mem->homePosition);
                    actor->position[1] += 6500.0f;
                    func_80102424(actor, 4);
                    chaliendad_startCamera(actor, 0x2D, 0x31, NULL);
                    actor->actorDataf[3] = 800.0f;
                    return 4;
                case 0x2D:
                    ml_vec3s_to_vec3f(actor->position, mem->homePosition);
                    chaliendad_startCamera(actor, 0x27, 0x30, NULL);
                    func_80102424(actor, 5);
                    return 4;
                case 0x27:
                    chaliendad_stopCamera(actor);
                    if (_glcutDll_isCutsceneActive(0x4A)) {
                        _glcutDll_finishMapTransition();
                    }
                    flag_setValueTrue(FLAG_375_PROGRESS_HFP_UFO_LANDED);
                    return 4;
            }
            return 3;
        case 0xE:
            if (actor->unk70_10 == 2) {
                f32 rotation[3];

                coords_setView(actor->position, rotation);
                ml_translateAngleDist_3D(actor->position, rotation[0], rotation[1], -1000.0f);
                actor->rotation[1] = rotation[1];
                actor->rotation[0] = rotation[0] + 15.0f;
            }
            return 3;
        case 0x52:
            _gcdialogcamera_setScaledView(D_808025E4_chaliendad, actor->scale);
            return 1;
        case 0x57:
            return chaliendad_updateCameraState(actor, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 16);
        case 0x31:
            if (arg2 == 0x45B) {
                chaliendad_startCamera(actor, 0x1A, 0x30, NULL);
                _subaddiedialog_show(actor->marker, 0x12AA, 7, actor->position, 0x62);
                func_80102424(actor, 0xA);
                return 1;
            }
            if (chaliendad_countKidsRescued() == 3) {
                func_80108B04(actor, 1);
                chaliendad_startCamera(actor, 0x45, 0x2030, NULL);
                return 1;
            }
            break;
        case 0x29:
            chaliendad_initExpression(actor);
            return 1;
        case 0x2A:
            chaliendad_freeExpression(actor);
            return 1;
        case 0x2C:
            chaliendad_stopCamera(actor);
            actor_mark_delete(actor);
            return 1;
        case 0xB8:
            return 0x12A9 - chaliendad_countKidsRescued();
        default:
            return 0;
    }
    return 1;
}

void chaliendad_checkLanding(Actor *actor) {
    Struct_chaliendad *mem = actor_getAdditionalMem(actor, 0);
    Actor *spaceship = _subaddiefind_findActorByPropId(0x45B, 0);
    s32 i;
    Actor *kid;
    s32 cutscene;
    s32 transformed;
    s32 flags;

    actor->unk64_20 = FALSE;
    if (!flag_getValue(FLAG_375_PROGRESS_HFP_UFO_LANDED)) {
        cutscene = _glcutDll_isCutsceneActive(0x4A);
        transformed = FALSE;
        flags = 0x30;
        if (!cutscene && !func_800DB9B0()) {
            if (flag_getValue(FLAG_0B6_PROGRESS_JRL_UFO_LEFT_JRL)) {
                s32 form = map_getReturnMap();
                int isOther = form != 0xA && form != 6;

                if (isOther) {
                    transformed = TRUE;
                }
            }
        } else {
            flags = 0x2830;
        }
        if (cutscene || transformed) {
            actor->unk64_20 = TRUE;
            func_80102424(actor, 1);
            func_80101FDC(spaceship, 2);
            actor->unk64_16 = FALSE;
            _subaddiedialog_show(actor->marker, 0x12A0, 0x44, actor->position, 0x62);
            chaliendad_startCamera(actor, 0x2A, flags, spaceship->marker);
        }
    }
    for (i = 0; i < 3; i++) {
        kid = _subaddiefind_findActorByPropId(i + 0x456, 0);
        if (kid != NULL) {
            mem->kids[i] = kid->marker;
        } else {
            mem->kids[i] = NULL;
        }
    }
    if (!actor->unk64_20) {
        actor_mark_delete(spaceship);
        if (!flag_getValue(FLAG_375_PROGRESS_HFP_UFO_LANDED)) {
            actor_mark_delete(actor);
        } else if (!flag_getValue(FLAG_376_PROGRESS_MUMBO_MAGIC_LIFEFORCE_ALIEN_ALIVE)) {
            chaliendad_setAnimationMode(actor, 2);
            func_80102424(actor, 6);
        }
    }
}

void chaliendad_updateDialogue(Actor *actor, s32 textId, s32 arg2) {
    Struct_chaliendad *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    switch (textId) {
        case 0x1287:
            func_80102424(actor, 0xB);
            _subaddiedialog_show(actor->marker, 0x12B4, 0x144, actor->position, 0x62);
            chaliendad_startCamera(actor, 0x37, 0x30, NULL);
            actor->unk58 = 1.5f;
            break;
        case 0x12AA:
            chaliendad_startCamera(actor, 0x49, 0x30, NULL);
            func_80102424(actor, 0xC);
            for (i = 0; i < 3; i++) {
                mem->unkC[i] = D_808025D8_chaliendad[i];
            }
            break;
        default:
            if (_subaddiedialog_findDialogOption(actor, textId, D_808025C0_chaliendad, 3)) {
                func_80102424(actor, 9);
            }
            break;
    }
}

void chaliendad_playDialogueSound(Actor *actor, s32 textId, s32 arg2) {
    if (textId == 0x12A0) {
        _subaddieaudioquick_playSound(actor, actor->position, D_8080281C_chaliendad);
    }
}

s32 chaliendad_updateCameraState(Actor *actor, s32 arg1, s32 arg2) {
    if (_gcdialogcamera_isDialogStateDifferent(arg1, arg2)) {
        if (actor->actorData[1] != 2) {
            chaliendad_setCameraMode(actor, 2, 1);
        }
        return 2;
    }
    return 1;
}

void chaliendad_updateAnimation(Actor *actor) {
    Struct_chaliendad *mem = actor_getAdditionalMem(actor, 0);

    switch (mem->unk18) {
        case 0:
            chaliendad_updateIdleAnimation(actor);
            break;
        case 1:
            chaliendad_updateAnimationPhaseForward(actor);
            break;
        case 3:
            chaliendad_updateAnimationPhaseReverse(actor);
            break;
    }
}

void chaliendad_setAnimationMode(Actor *actor, s32 arg1) {
    Struct_chaliendad *mem = actor_getAdditionalMem(actor, 0);

    mem->unk18 = arg1;
    switch (arg1) {
        case 0:
            actor->unk7A_12 = 0;
            actor->unk7A_9 = 0;
            break;
        case 1:
            actor->unk7A_12 = 0;
            actor->unk7A_9 = 0;
            mem->unk20 = mem->unk24 = 0.8f;
            mem->unk1C = 6.0f;
            break;
        case 2:
            actor->unk7A_9 = 3;
            mem->unk20 = mem->unk24 = 0.4f;
            break;
        case 3:
            actor->unk7A_12 = 2;
            actor->unk7A_9 = 3;
            mem->unk20 = mem->unk24 = 0.3f;
            mem->unk1C = 5.0f;
            break;
    }
}

void chaliendad_updateIdleAnimation(Actor *actor) {
    switch (actor->unk7A_12) {
        case 0:
            if (rand_f() < 0.03f) {
                actor->unk7A_12 = 1;
            }
            break;
        case 1:
            if (actor->unk7A_9 == 3) {
                actor->unk7A_12 = 3;
            } else {
                actor->unk7A_9++;
            }
            break;
        case 3:
            actor->unk7A_9--;
            if (actor->unk7A_9 == 0) {
                actor->unk7A_12 = 0;
            }
            break;
    }
}

void chaliendad_updateAnimationPhaseForward(Actor *actor) {
    Struct_chaliendad *mem = actor_getAdditionalMem(actor, 0);
    f32 progress;
    f32 phase;
    s32 done;
    s32 pad[3];
    s32 frame;

    timer_reachedZero_dupe(&mem->unk1C);
    done = timer_reachedZero_dupe(&mem->unk20);
    progress = ml_map_f(mem->unk1C, 0.0f, 6.0f, 1.0f, 0.0f);
    phase = ml_map_f(mem->unk20, 0.0f, mem->unk24, 1.0f, 0.0f);
    switch (actor->unk7A_12) {
        case 0:
            if (timer_reachedZero_dupe(&mem->unk20)) {
                actor->unk7A_12 = 1;
                mem->unk20 = mem->unk24 = ml_map_f(progress, 0.0f, 1.0f, 0.1f, 0.8f);
            }
            break;
        case 1:
            if (actor->unk7A_9 == 3) {
                if (timer_reachedZero_dupe(&mem->unk20)) {
                    actor->unk7A_12 = 2;
                    mem->unk20 = mem->unk24 = ml_map_f(progress, 0.0f, 1.0f, 0.0f, 0.8f);
                }
            } else {
                actor->unk7A_9++;
            }
            break;
        case 2:
            if (timer_reachedZero_dupe(&mem->unk20)) {
                actor->unk7A_12 = 3;
                mem->unk20 = mem->unk24 = ml_map_f(progress, 0.0f, 1.0f, 0.1f, 0.8f);
            }
            break;
        case 3:
            frame = ml_map_f(progress, 0.0f, 1.0f, 0, 2.0f);
            actor->unk7A_9 = ml_map_f(phase, 0.0f, 1.0f, frame, 3.0f);
            if (done) {
                actor->unk7A_9 = frame;
                actor->unk7A_12 = 0;
                mem->unk20 = mem->unk24 = ml_map_f(progress, 0.0f, 1.0f, 0.8f, 0.01f);
                if (progress == 1.0f) {
                    chaliendad_setAnimationMode(actor, 2);
                }
            }
            break;
    }
}

void chaliendad_updateAnimationPhaseReverse(Actor *actor) {
    Struct_chaliendad *mem = actor_getAdditionalMem(actor, 0);
    f32 progress;
    f32 phase;
    s32 done;
    s32 pad[3];
    s32 frame;

    timer_reachedZero_dupe(&mem->unk1C);
    done = timer_reachedZero_dupe(&mem->unk20);
    progress = ml_map_f(mem->unk1C, 0.0f, 6.0f, 1.0f, 0.0f);
    phase = ml_map_f(mem->unk20, 0.0f, mem->unk24, 1.0f, 0.0f);
    switch (actor->unk7A_12) {
        case 0:
            if (timer_reachedZero_dupe(&mem->unk20)) {
                actor->unk7A_12 = 1;
                mem->unk20 = mem->unk24 = ml_map_f(progress, 0.0f, 1.0f, 0.8f, 0.1f);
            }
            break;
        case 1:
            if (actor->unk7A_9 == 3) {
                if (timer_reachedZero_dupe(&mem->unk20)) {
                    actor->unk7A_12 = 2;
                    mem->unk20 = mem->unk24 = ml_map_f(progress, 0.0f, 1.0f, 0.8f, 0.0f);
                }
            } else {
                actor->unk7A_9++;
            }
            break;
        case 2:
            if (timer_reachedZero_dupe(&mem->unk20)) {
                actor->unk7A_12 = 3;
                mem->unk20 = mem->unk24 = ml_map_f(progress, 0.0f, 1.0f, 0.8f, 0.1f);
            }
            break;
        case 3:
            frame = ml_map_f(progress, 0.0f, 1.0f, 2.0f, 0);
            actor->unk7A_9 = ml_map_f(phase, 0.0f, 1.0f, frame, 3.0f);
            if (done) {
                actor->unk7A_9 = frame;
                actor->unk7A_12 = 0;
                mem->unk20 = mem->unk24 = ml_map_f(progress, 0.0f, 1.0f, 0.01f, 0.08f);
                if (progress == 1.0f) {
                    chaliendad_setAnimationMode(actor, 0);
                }
            }
            break;
    }
}

void chaliendad_updateDialogueOptions(Actor *actor) {
    _subaddiedialog_tryStartDialogSet(actor, actor->position, &D_80802824_chaliendad, D_808025C0_chaliendad, 3);
}

void chaliendad_startConversation(Actor *actor) {
    Actor *spaceship;

    actor->unk64_16 = TRUE;
    _subaddieDll_entrypoint_4(actor, 1);
    func_80102424(actor, 2);
    _subaddiedialog_show(actor->marker, 0x12B3, 0x44, actor->position, 0x62);
    chaliendad_startCamera(actor, 0x22, 0x30, NULL);
    spaceship = _subaddiefind_findActorByPropId(0x45B, 0);
    spaceship->unk64_16 = FALSE;
}

void chaliendad_stopCamera(Actor *actor) {
    if (actor->actorData[1] != 0) {
        _capod_entrypoint_3(0);
        actor->actorData[1] = 0;
    }
}

void chaliendad_setCameraMode(Actor *actor, s32 arg1, s32 arg2) {
    switch (actor->actorData[1]) {
        case 0:
            _capod_entrypoint_2(actor->marker, 0xD, 0);
        case 1:
            _capod_entrypoint_8(1);
            actor->actorData[1] = 2;
            _gcdialogcamera_setScaledView(D_808025E4_chaliendad, actor->scale);
            _gcdialogcamera_setFocusPosition(actor->position);
            _gcdialogcamera_setFocusRotation(actor->rotation);
            _gcdialogcamera_updatePlayerCamera();
        case 2:
            _capod_entrypoint_7(arg1, arg2);
            break;
    }
}

void chaliendad_startCamera(Actor *actor, s32 arg1, s32 arg2, ActorMarker *arg3) {
    if (arg3 == NULL) {
        arg3 = actor->marker;
    }
    switch (actor->actorData[1]) {
        case 0:
            _capod_entrypoint_2(actor->marker, 0xD, arg2);
        case 2:
            actor->actorData[1] = 1;
        case 1:
            _capod_entrypoint_6(arg3, arg1, arg2);
            break;
    }
}

s32 chaliendad_countKidsRescued(void) {
    s32 i;
    s32 n;

    n = 0;
    for (i = 0; i < 3; i++) {
        if (flag_getValue(i + 0x372) != 0) {
            n++;
        }
    }
    return n;
}

void chaliendad_initExpression(Actor *actor) {
    SUEXPRESSION_STRUCT_2 *expression;

    if (actor_getAdditionalMem(actor, 1) == NULL) {
        expression = _suexpression_initActorData(actor, 1, 0x62);
        _suexpression_setGazeAngleLimits(expression, 60.0f, 15.0f);
        _suexpression_setGazeRange(expression, 0x3E8);
    }
}

void chaliendad_freeExpression(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_free(arg0, 1);
    }
}
void chaliendad_actor45B_init(Actor *actor) {
    Struct_chaliendad_1EB4 *mem = actor_getAdditionalMem(actor, 0);

    mem->yaw = actor->rotation[1];
    if (actor_getPathState(actor)) {
        mem->unk0 = 100.0f;
        mem->unk4 = 100.0f;
        actor_setPathSpeed(actor, 1200.0f);
        if (chaliendad_countKidsRescued() == 3) {
            actor_mark_delete(actor);
        }
    } else {
        mem->unk4 = 100.0f;
        mem->unk0 = 10.0f;
        ml_vec3f_copy(&actor->actorDataf[4], actor->position);
        ml_vec3f_copy(&actor->actorDataf[0], actor->position);
        actor->actorDataf[1] = 1000.0f;
        func_80101FDC(actor, 5);
        actor->unk58 = 6.0f;
    }
}

void chaliendad_updatePath(Actor *actor) {
    chaliendad_updateTurnSpeed(actor);
    switch (actor->unk70_10) {
        case 2:
            func_80105834(actor);
            if (actor_hasPassedPathProgress(actor, 0.8f)) {
                func_80102424(actor, 3);
                chaliendad_startConversation(_subaddiefind_findActorByPropId(0x45A, 0));
            }
            break;
        case 4:
            func_80105834(actor);
            if (actor_isAtPathEnd(actor)) {
                actor_mark_delete(actor);
            }
            break;
        case 3:
            break;
    }
    chaliendad_updateSound(actor);
}

void chaliendad_actor45B_update(Actor *actor) {
    s32 arrived;
    s32 pad;
    s32 landed;

    chaliendad_updateTurnSpeed(actor);
    switch (actor->unk70_10) {
        case 5:
            arrived = timer_reachedZero(&actor->unk58);
            ml_vec3f_interpolate(actor->position, &actor->actorDataf[4], actor->actorDataf, ml_mapEaseInOut_f(actor->unk58, 0.0f, 6.0f, 1.0f, 0.0f));
            if (arrived) {
                event_sendToActorsOfType(0x45A, 0x31, actor->unk6C_9);
                func_80102424(actor, 6);
            }
            break;
        case 7:
            landed = timer_reachedZero(&actor->unk58);
            actor->actorDataf[3] += time_getDelta() * 300.0f;
            actor->position[1] += actor->actorDataf[3] * time_getDelta();
            if (landed) {
                event_sendToActorsOfType(0x45A, 0x2C, 0);
                actor_mark_delete(actor);
            }
            break;
        case 6:
            break;
    }
    chaliendad_updateSound(actor);
}

void chaliendad_actor45B_draw(Actor *arg0, s32 arg1)
{
  short new_var3;
  s32 new_var2;
  f32 sp34;
  void *sp30;
  f32 *new_var;
  f32 *sp28;
 do { sp30 = actor_getAdditionalMem(arg0, 0U); actor_setRenderSettings(arg0); if (arg0) { } ml_vec3f_assign_value(new_var = &sp34, arg0->rotation[new_var3 = 0], *((f32 *) (((s8 *) sp30) - -8)), arg0->rotation[2]); modelRender_setPreDrawCallback(actor_preDraw, arg0); } while (0); if (1) {
  }
  sp28 = actor_getScaledDrawOffset(arg0);
  new_var2 = actor_setSecondaryModel(arg0->marker);
  modelRender_drawModel(arg0->position, &sp34, arg0->scale, sp28, new_var2);
}

void chaliendad_updateTurnSpeed(Actor *actor) {
    Struct_chaliendad_1EB4 *mem = actor_getAdditionalMem(actor, 0);
    f32 dt = time_getDelta();

    mem->unk4 = ml_moveTowards_f(mem->unk4, mem->unk0, dt * 15.0f);
    mem->yaw += mem->unk4 * dt;
}

void chaliendad_updateSound(Actor *actor) {
    f32 pad[2];
    f32 distance;

    actor_getCenterPosition(actor, &distance);
    _subaddieaudioloop_update(actor, &distance, actor->unk70_10 != 1, D_80802834_chaliendad);
}

void chaliendad_startMovement(Actor *actor) {
    Struct_chaliendad_1EB4 *mem = actor_getAdditionalMem(actor, 0);

    func_80102424(actor, 7);
    actor->actorDataf[3] = 100.0f;
    actor->unk58 = 5.0f;
    mem->unk0 = 100.0f;
    mem->unk4 = 10.0f;
}

void chaliendad_actor467_init(Actor *actor) {
    actor->unk58 = 0.85f;
}

void chaliendad_actor467_update(Actor *arg0) {
    s32 done;

    _subaddieskeleton_tryGetReferencePosition(arg0->unk3C, 4, arg0->position);
    switch (arg0->unk70_10) {
        case 1:
            done = timer_reachedZero(&arg0->unk58);
            actor_setScale(arg0, ml_mapEaseInOut_f(arg0->unk58, 0.0f, 0.85f, 0.2f, 0.08f));
            if (done) {
                func_80102424(arg0, 2);
                arg0->unk58 = 2.5f;
            }
            break;
        case 2:
            arg0->actorDataf[3] += time_getDelta() * 800.0f;
            actor_setScale(arg0, func_800138D0(arg0->actorDataf[3]) * 0.080000006f + 0.2f);
            if (timer_reachedZero(&arg0->unk58)) {
                func_80102424(arg0, 3);
                _subaddiefade_startFadeOut(arg0);
            }
            break;
        case 3:
            break;
    }
}
