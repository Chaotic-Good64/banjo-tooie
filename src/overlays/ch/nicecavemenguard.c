#include "ch/nicecavemenguard.h"
#include "ca/pod.h"
#include "core2/1E9A960.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDED00.h"
#include "core2/1ED8C80.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/expression.h"

typedef struct {
    f32 unk0[3];
} Struct_chnicecavemenguard_9F0;

void actor_followPathThenDelete(Actor *);
void actor_setPathSpeed(Actor *, f32);
s32 _sudeflect_updateSphereCollisions(f32 *, f32, f32, s32);
s32 _sudeflect_updateBoxPlayerCollisions(f32 *, f32 *, f32 *, f32 *, s32);
void _sudeflect_applyPlayerDeflect(s32, f32 *);
void func_80800600_chnicecavemenguard(Actor *);
void chnicecavemenguard_playTimedSounds(Actor *);
void chnicecavemenguard_playAttackSound(Actor *);
void chnicecavemenguard_playPathSounds(Actor *);

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chnicecavemenguard_arg2;

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chnicecavemenguard_Anim;

void chnicecavemenguard_updateState(Actor *arg0);
void chnicecavemenguard_free(Actor* arg0);
void chnicecavemenguard_init(Actor *arg0);
s32 chnicecavemenguard_eventHandler(Actor *arg0, s32 arg1, Struct_chnicecavemenguard_arg2 arg2);
u32 character_getActiveIndex(void);
void character_setControlsLocked(u32, s32);

subaddiedialog_UnkStruct1 D_808008C0_chnicecavemenguard[5] = {
    { 513, 0x17E5, 1, 0 },
    { 0x401, 0x17E6, 2, 0 },
    { 0x400, 0x181B, 1, 0 },
    { 512, 0x181C, 2, 0 },
    { 0xFFFEDFFF, 0x120E, 3, 0 },
};

Struct_chnicecavemenguard_Anim D_808008E8_chnicecavemenguard[7] = {
    { 0.0f, 0, 0 },
    { 5.0f, 0x2ED, 1 },
    { 5.0f, 0x2ED, 1 },
    { 4.0f, 0x2EE, 2 },
    { 1.4f, 0x2EF, 2 },
    { 0.66f, 0x2F0, 1 },
    { 4.0f, 0x2EE, 1 },
};

ActorData D_80800920_chnicecavemenguard = {
    /*0x0*/ 0x30E,
    /*0x2*/ 0x3A5,
    /*0x4*/ 0x7EE,
    /*0x6*/ 1,
    /*0x8*/ D_808008E8_chnicecavemenguard,
    /*0xC*/ func_80102EC0,
    /*0x10*/ chnicecavemenguard_updateState,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0x5DC,
    /*0x1A*/ 0,
    /*0x1C*/ 1.5f,
    /*0x20*/ 0x186,
    /*0x22*/ 0x7E7,
    /*0x24*/ 0x4084,
    /*0x26*/ 0x124,
    /*0x28*/ chnicecavemenguard_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chnicecavemenguard_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8410,
    /*0x3E*/ 0x1412,
    /*0x40*/ chnicecavemenguard_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

subaddiedialog_UnkStruct2 D_80800968_chnicecavemenguard = { 803, 0, 350, 150, 0, 12, 2, 60, 2 };
f32 D_80800978_chnicecavemenguard[3] = { -300.0f, -100.0f, -350.0f };
f32 D_80800984_chnicecavemenguard[3] = { 300.0f, 450.0f, 150.0f };
u32 D_80800990_chnicecavemenguard[3] = { 0x00130417, 0x000D00C0, 0x00D90000 };
f32 D_8080099C_chnicecavemenguard[4] = { 0.64f, 0.73f, 0.82f, -1.0f };
f32 D_808009AC_chnicecavemenguard[4] = { 0.0f, 0.23f, 0.32f, 0.42f };
f32 D_808009BC_chnicecavemenguard[4] = { 0.9f, 1.1f, 1.05f, 1.0f };
s16 D_808009CC_chnicecavemenguard[4] = { 0x05BE, 0x05BC, 0x05BD, 0x05BD };
s16 D_808009D4_chnicecavemenguard[4] = { 0x7D00, 0x55F0, 0x55F0, 0x55F0 };
s16 D_808009DC_chnicecavemenguard[6] = { 0x0306, 0x0001, 0x00C8, 0x0BB8, 0x0007, 0x0000 };
u32 D_808009E8_chnicecavemenguard[2] = { 0x001305B6, 0x00180000 };
Struct_chnicecavemenguard_9F0 D_808009F0_chnicecavemenguard = { { 0.06f, 0.56f, -1.0f } };
u32 D_808009FC_chnicecavemenguard[5] = { 0x00130404, 0x000D00F3, 0x010C0016, 0x36B00000, 0x00000000 };

ActorData* chnicecavemenguard_getActorData()
{
    return &D_80800920_chnicecavemenguard;
}
void chnicecavemenguard_init(Actor *arg0) {
    if (_glcutDll_isSpecialCutsceneActive() != 0) {
        func_80102424(arg0, 6);
    } else if (flag_getValue(0x186) != 0) {
        actor_mark_delete(arg0);
        return;
    }
    actor_setScale(arg0, arg0->scale * 1.25f);
    ml_vec3f_copy(arg0->actorDataf, arg0->position);
    ml_translateAngleDist(arg0->actorDataf, arg0->rotation[1] + 180.0f, 150.0f);
    actor_setPathSpeed(arg0, 400.0f);
    func_80105BAC(arg0);
}

void chnicecavemenguard_updateState(Actor *arg0) {
    s32 deflect;
    s32 pad[2];

    deflect = FALSE;
    character_checkInterrupt(character_getActiveIndex(), 0x7E);
    if (actor_getAdditionalMem(arg0, 1)) {
        _suexpression_update(actor_getAdditionalMem(arg0, 1), arg0->marker, 0);
    }
    switch (arg0->unk70_10) {
        case 1:
            deflect = TRUE;
            func_80800600_chnicecavemenguard(arg0);
            if (!character_includedInTransformMask(character_getActiveIndex(), 0x60000)) {
                _subaddiedialog_tryStartDialogSet(arg0, arg0->position, &D_80800968_chnicecavemenguard, D_808008C0_chnicecavemenguard, 5);
            }
            break;
        case 2:
            deflect = TRUE;
            func_80800600_chnicecavemenguard(arg0);
            break;
        case 3:
            deflect = TRUE;
            chnicecavemenguard_playTimedSounds(arg0);
            if (actor_isAnimStopped(arg0)) {
                _subaddieaudioloop_freeActorSource(arg0);
                _subaddiedialog_show(arg0->marker, 0x17E7, 7, arg0->position, 0x96);
                func_80102424(arg0, 2);
            }
            break;
        case 4:
            chnicecavemenguard_playAttackSound(arg0);
            if (actor_isAnimStopped(arg0)) {
                _subaddiedialog_show(arg0->marker, 0x17E8, 4, arg0->position, 0x96);
                func_80102424(arg0, 5);
            }
            break;
        case 5:
            chnicecavemenguard_playPathSounds(arg0);
            actor_followPathThenDelete(arg0);
            character_pushOutOfSphere(character_getActiveIndex(), arg0->position, 80.0f, 100.0f);
            if (actor_isAtPathEnd(arg0)) {
                flag_setValueTrue(0x186);
                _capod_entrypoint_14();
                character_setControlsLocked(character_getActiveIndex(), 0);
            }
            break;
        case 6:
            chnicecavemenguard_playTimedSounds(arg0);
            break;
    }
    if (arg0->unk70_10 != 5 && (_sudeflect_updateSphereCollisions(arg0->position, 100.0f, 180.0f, 0xA) & 2)) {
        _sudeflect_applyPlayerDeflect(9, arg0->position);
    }
    if (deflect && (_sudeflect_updateBoxPlayerCollisions(arg0->actorDataf, arg0->rotation, D_80800978_chnicecavemenguard, D_80800984_chnicecavemenguard, 2) & 2)) {
        _sudeflect_applyPlayerDeflect(9, arg0->position);
    }
}

void chnicecavemenguard_free(Actor* arg0)
{
    chnicecavemenguard_freeExpression(arg0);
}

s32 character_getActionForTarget(s32, ActorMarker*);
void _capod_entrypoint_13(ActorMarker*, ActorMarker*, u32, u32); 

void chnicecavemenguard_updateAppendages(Actor *);
void chnicecavemenguard_handleDialogResult(Actor *, s32, s32);
void chnicecavemenguard_initExpression(Actor *);

s32 chnicecavemenguard_eventHandler(Actor *arg0, s32 arg1, Struct_chnicecavemenguard_arg2 arg2) {
    switch (arg1) {
        case 0x2E:
            chnicecavemenguard_handleDialogResult(arg0, arg2.unk0, arg2.unk2);
            break;
        case 0x1D:
        case 0x1E:
            if (character_getActionForTarget(character_getActiveIndex(), arg0->marker) == 0x18 && arg0->unk70_10 == 1) {
                func_80102424(arg0, 3);
            }
            break;
        case 0x1B:
            if (character_getActionForTarget(character_getActiveIndex(), arg0->marker) == 0x17 && arg0->unk70_10 == 1) {
                _capod_entrypoint_13(arg0->marker, 0, 6, 0x20);
                character_setControlsLocked(character_getActiveIndex(), 1);
                func_80102424(arg0, 4);
            }
            break;
        case 0x29:
            chnicecavemenguard_initExpression(arg0);
            break;
        case 0x2A:
            chnicecavemenguard_freeExpression(arg0);
            break;
        case 0x1F:
            chnicecavemenguard_updateAppendages(arg0);
            break;
        default:
            return 0;
    }
    return 1;
}

f32 actor_getAnimTimer(Actor *);

void chnicecavemenguard_updateAppendages(Actor *arg0) {
    actor_preDraw(arg0);
    modelRender_setAppendageVisibility(5, 1);
    modelRender_setAppendageVisibility(6, 1);
    modelRender_setAppendageVisibility(8, 3);
    switch (arg0->unk70_10) {
        case 5:
            modelRender_setAppendageVisibility(4, 0);
            modelRender_setAppendageVisibility(7, 0);
            return;
        case 4:
            if (actor_getAnimTimer(arg0) > 0.26f) {
                modelRender_setAppendageVisibility(4, 0);
                modelRender_setAppendageVisibility(7, 1);
                return;
            }
            break;
    }
    modelRender_setAppendageVisibility(4, 1);
    modelRender_setAppendageVisibility(7, 0);
}

void chnicecavemenguard_handleDialogResult(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 != 0x17E8) {
        func_80102424(arg0, 1);
    }
}

void func_80800600_chnicecavemenguard(Actor *arg0)
{
}
void chnicecavemenguard_playTimedSounds(Actor *arg0) {
    s32 i;

    if (arg0->unk5F == 0) {
        arg0->unk5F = sfxsource_playSoundList(0, arg0->position, D_808009DC_chnicecavemenguard);
    }
    for (i = 0; i < 4; i++) {
        if (actor_isAnimAt(arg0, D_808009AC_chnicecavemenguard[i])) {
            sfxsource_setSfxId(arg0->unk5F, D_808009CC_chnicecavemenguard[i]);
            sfxsource_setPitch(arg0->unk5F, D_808009BC_chnicecavemenguard[i] + rand_fBounded(-0.02f, 0.02f));
            sfxsource_setVolume(arg0->unk5F, D_808009D4_chnicecavemenguard[i]);
            sfxsource_play(arg0->unk5F);
            break;
        }
    }
    _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, D_80800990_chnicecavemenguard, D_8080099C_chnicecavemenguard);
}

void chnicecavemenguard_playAttackSound(Actor *arg0) {
    _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_808009E8_chnicecavemenguard, 0);
}

void chnicecavemenguard_playPathSounds(Actor *arg0) {
    Struct_chnicecavemenguard_9F0 animTimes = D_808009F0_chnicecavemenguard;

    _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, D_808009FC_chnicecavemenguard, animTimes.unk0);
}

void chnicecavemenguard_initExpression(Actor *arg0) {
    void *sp1C;
    void *temp_v0;

    if (actor_getAdditionalMem(arg0, 1) == 0) {
        _suexpression_initActorData(arg0, 1, 0x96);
        temp_v0 = actor_getAdditionalMem(arg0, 1);
        sp1C = temp_v0;
        _suexpression_setGazeAngleLimits(temp_v0, 60.0f, 15.0f);
        _suexpression_setGazeRange(sp1C, 0x320);
    }
}

void chnicecavemenguard_freeExpression(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_free(arg0, 1);
    }
}
