#include "common.h"
#include "gameflags.h"
#include "ca/pod.h"
#include "ch/bad/shad.h"
#include "core2/1E691A0.h"
#include "core2/1EB3750.h"
#include "core2/1EB5E70.h"
#include "core2/1EBA250.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECD070.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDDC40.h"
#include "core2/1EDED00.h"
#include "core2/1EE5DF0.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/deflect.h"
#include "su/expression.h"

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18[3];
    f32 unk24[3];
} Struct_chnastycavemen_mem;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chnastycavemen_arg2;

s32 activePlayer_getMoveCategory(void);
void actor_setPathSpeed(Actor *, f32);
void func_80105BAC(Actor *);
int chnastycavemen_hasProp(void);
s32 func_808000AC_chnastycavemen(s32, s32 *, s32 *);
s32 chnastycavemen_updatePlayerTransformation(Actor *);
int chnastycavemen_isPlayerReady(Actor *, s32);
void chnastycavemen_setState(Actor *, s32, s32);
void chnastycavemen_updatePathSegment(Actor *);
void chnastycavemen_applyBoneOffsets(Actor *);
void chnastycavemen_storeMapExit(void);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chnastycavemen_Anim;

void chnastycavemen_updateActorState(Actor *arg0);
void chnastycavemen_actor1DA_draw(Actor *arg0, GraphicsBuffers *arg1);
s32 chnastycavemen_actor1DA_eventHandler(Actor *actor, s32 event, s32 arg2);
void chnastycavemen_updateJinjoInteraction(Actor *arg0);
void chnastycavemen_actor1DB_draw(s32 arg0, f32 arg1);
void chnastycavemen_actor1DB_free(s32 arg0);
s32 chnastycavemen_actor1DB_eventHandler(Actor *arg0, s32 arg1, s32 arg2);
s32 _glcutDll_isCutsceneActive(u32);

Struct_chnastycavemen_Anim D_808010B0_chnastycavemen[7] = {
    { 0.0f, 0, 0 },
    { 3.1f, 0x2F1, 1 },
    { 2.4f, 0x2F2, 2 },
    { 3.3f, 0x2F3, 1 },
    { 3.5f, 0x2F4, 2 },
    { 0.66f, 0x2F0, 1 },
    { 3.5f, 0x2F4, 1 },
};

ActorData D_808010E8_chnastycavemen = {
    /*0x0*/ 0x1DE,
    /*0x2*/ 0x1DA,
    /*0x4*/ 0x7EE,
    /*0x6*/ 1,
    /*0x8*/ D_808010B0_chnastycavemen,
    /*0xC*/ func_80102EC0,
    /*0x10*/ chnastycavemen_updateActorState,
    /*0x14*/ chnastycavemen_actor1DA_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4,
    /*0x26*/ 0x420,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0x58,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8400,
    /*0x3E*/ 0x5412,
    /*0x40*/ chnastycavemen_actor1DA_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80801130_chnastycavemen[2] = { 0x001305B6, 0x00000000 };
u32 D_80801138_chnastycavemen[3] = { 0x001305C6, 0x000D00CC, 0x00D90000 };
u32 D_80801144_chnastycavemen[3] = { 0x001305C7, 0x000D00CC, 0x00D90000 };
s32 D_80801150_chnastycavemen[2] = { 0x001304AA, 0x00000000 };
u32 D_80801158_chnastycavemen[3] = { 0x001305CE, 0x000A00E6, 0x00000000 };
f32 D_80801164_chnastycavemen[4] = { 0.6f, 0.74f, 0.88f, -1.0f };
u32 D_80801174_chnastycavemen[2] = { 0x00130417, 0x00000000 };
f32 D_8080117C_chnastycavemen[4] = { 0.2385f, 0.358f, 0.3946f, -1.0f };
u32 D_8080118C_chnastycavemen[2] = { 0x00130417, 0x00000000 };

Struct_chnastycavemen_Anim D_80801194_chnastycavemen[5] = {
    { 0.0f, 0, 0 },
    { 3.7f, 0x2F5, 0 },
    { 3.7f, 0x2F5, 0 },
    { 0.6333333f, 0x2F6, 0 },
    { 3.7f, 0x2F5, 0 },
};

ActorData D_808011BC_chnastycavemen = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x1DB,
    /*0x4*/ 0x7EE,
    /*0x6*/ 1,
    /*0x8*/ D_80801194_chnastycavemen,
    /*0xC*/ func_80102EC0,
    /*0x10*/ chnastycavemen_updateJinjoInteraction,
    /*0x14*/ chnastycavemen_actor1DB_draw,
    /*0x18*/ 0xBB8,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4,
    /*0x26*/ 0x20,
    /*0x28*/ chnastycavemen_actor1DB_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x4412,
    /*0x40*/ chnastycavemen_actor1DB_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Vec2f D_80801204_chnastycavemen[5] = {
    { 0.0f, 0.0f },
    { 0.25f, 1.0f },
    { 0.5f, 0.0f },
    { 0.75f, 1.0f },
    { 1.0f, 0.0f },
};

ActorData* chnastycavemen_actor1DA_getActorData()
{
    return &D_808010E8_chnastycavemen;
}

int chnastycavemen_isTransformAllowed(void) {
    s32 temp_t6;
    s32 var_v0;

    return (activePlayer_includedInTransformMask(0x10000) != 0) && (((_character_findCharOfTransform(1) + 1) == 0) && ((_character_findCharOfTransform(0xB) + 1) == 0));
}

int chnastycavemen_hasProp(void) {
    return activePlayer_getHeldProp() == 0x1D9 || character_getInventByProp(character_getActiveIndex(), 0x1D9);
}

s32 func_808000AC_chnastycavemen(s32 arg0, s32 *arg1, s32 *arg2) {
    switch (arg0) {
        default:
        case 1:
            *arg1 = 0xC5;
            *arg2 = 3;
            break;
        case 2:
            *arg1 = 0x112;
            *arg2 = 5;
            break;
        case 5:
            *arg1 = 0x112;
            *arg2 = 0xD;
            break;
    }
    return 1;
}

extern s32 D_80127194;

s32 chnastycavemen_updatePlayerTransformation(Actor *arg0) {
    s32 sp24;
    s32 sp20;
    s32 temp_v0;

    if (chnastycavemen_hasProp() != 0) {
        activePlayer_consumeHeldProp(0x1D9);
    }
    temp_v0 = activePlayer_getTransformation();
    switch (temp_v0) {                              /* irregular */
    case 17:
        break;
    case 10:
    case 11:
        activePlayer_checkInterrupt(0x97);
        break;
    default:
        func_808000AC_chnastycavemen((*(s16 *)((s8 *)(&D_80127194) + 0x436)), &sp24, &sp20);
        _gcgoto_warpToMap(sp24, sp20);
        break;
    }
    return 1;
}

int chnastycavemen_isPlayerReady(Actor *arg0, s32 arg1) {
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 temp_t0;
    s32 temp_t1;
    s32 temp_t2;
    s32 temp_t8;
    s32 temp_t9;
    s32 var_v0;

    sp34 = character_includedInTransformMask(arg1, 0x10000) == 0;
    sp30 = character_isHorizontallyStopped(arg1);
    sp2C = character_isStable(arg1);
    sp28 = character_hasLanded(arg1);
    sp24 = character_getFloorSurfaceType(arg1) == 0x10;
    return (character_canReadInput(arg1) != 0) && ((sp34 != 0) && ((sp24 != 0) && ((sp28 != 0) || ((sp2C != 0) && (sp30 == 0)))));
}

void chnastycavemen_setState(Actor *arg0, s32 arg1, s32 arg2) {
    s32 dialog;
    Struct_chnastycavemen_mem *mem;

    if (arg1 != arg0->unk70_10) {
        switch (arg1) {
            case 2:
                if (arg2) {
                    _capod_entrypoint_13(arg0->marker, NULL, 5, 0x2830);
                } else {
                    _capod_entrypoint_13(arg0->marker, NULL, 1, 0x30);
                }
                break;
            case 4:
                _subaddieaudioquick_playSound(arg0, arg0->position, D_80801130_chnastycavemen);
                _subaddiedialog_show(arg0->marker, 0x17EE, 8, arg0->position, 0x96);
                break;
            case 3:
                if (activePlayer_getTransformation() == 0xB) {
                    dialog = 0x1805;
                } else {
                    dialog = chnastycavemen_hasProp() ? 0x17DB : 0x17DA;
                }
                _subaddiedialog_show(arg0->marker, dialog, 0x6C, arg0->position, 0x96);
                break;
            case 5:
                mem = actor_getAdditionalMem(arg0, 0);
                ml_vec3f_copy(mem->unk0, arg0->position);
                ml_vec3f_copy(mem->unkC, arg0->rotation);
                ml_vec3f_copy(mem->unk18, mem->unk0);
                ml_vec3f_copy(mem->unk24, mem->unkC);
                break;
            case 6:
                arg0->unk64_20 = TRUE;
                break;
        }
        func_80102424(arg0, arg1);
    }
}

void chnastycavemen_updatePathSegment(Actor *actor) {
    Struct_chnastycavemen_mem *mem = actor_getAdditionalMem(actor, 0);
    ml_vec3f_copy(actor->position, mem->unk18);
    ml_vec3f_copy(actor->rotation, mem->unk24);
    func_80105BAC(actor);
    actor_playFootstep(actor, 0);
    func_80105834(actor);
    ml_vec3f_copy(mem->unk18, actor->position);
    ml_vec3f_copy(mem->unk24, actor->rotation);
    ml_vec3f_copy(actor->position, mem->unk0);
    ml_vec3f_copy(actor->rotation, mem->unkC);
    if (actor_isAtPathEnd(actor) != 0) {
        chnastycavemen_setState(actor, 6, 1);
        _glcutDll_finishMapTransition();
    }
}

void chnastycavemen_applyBoneOffsets(Actor *arg0) {
    Struct_chnastycavemen_mem *mem;
    f32 sp38[3];
    Unkfunc_800E0960_1 *anim;

    if ((s32)arg0->unk70_10 >= 5 && (s16)arg0->marker->unk10) {
        mem = actor_getAdditionalMem(arg0, 0);
        anim = (Unkfunc_800E0960_1 *)actor_getBoneOverrides(arg0->marker, 6);
        ml_getdiff_vec3f(sp38, mem->unk18, arg0->position);
        ml_vec3f_apply_scale(sp38, 0.1f);
        boneList_addTranslation(anim, 3, 1.0f, sp38[0], sp38[1], sp38[2]);
        sp38[0] = ml_balancedNormalizeAngle_diff_f(mem->unk24[0], arg0->rotation[0]);
        sp38[1] = ml_balancedNormalizeAngle_diff_f(mem->unk24[1], arg0->rotation[1]);
        sp38[2] = ml_balancedNormalizeAngle_diff_f(mem->unk24[2], arg0->rotation[2]);
        boneList_addRotation(anim, 3, 1.0f, sp38[0], sp38[1], sp38[2]);
        boneList_addTranslation(anim, 0x56, -1.0f, -1.65625f, 20.34375f, -7.125f);
        boneList_addRotation(anim, 0x56, -1.0f, 10.59375f, 91.59375f, 0.0f);
        boneList_addTranslation(anim, 0x5A, -1.0f, -3.90625f, -13.9375f, 27.56325f);
        boneList_addRotation(anim, 0x5A, -1.0f, -91.203125f, -15.09375f, 13.09375f);
    }
}

void chnastycavemen_updateActorState(Actor *arg0) {
    Struct_chnastycavemen_mem *mem;
    s32 cutscene;

    mem = actor_getAdditionalMem(arg0, 0);
    cutscene = _glcutDll_isCutsceneActive(0x34);
    if (arg0->unk70_10 != 6) {
        activePlayer_pushOutOfCylinder(arg0->position, 150.0f, 0.0f, 100.0f);
        if (character_getFloorProperties(character_getActiveIndex()) & 0x08000000) {
            func_800902E4(arg0->position, -1.0f, 0x1D9, &arg0);
        }
    }
    switch (arg0->unk70_10) {
        case 1:
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_80801138_chnastycavemen, 0.6f);
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_80801144_chnastycavemen, 0.05f);
            if (chnastycavemen_isPlayerReady(arg0, character_getActiveIndex())) {
                _subaddieaudioquick_playSound(arg0, arg0->position, D_80801150_chnastycavemen);
                chnastycavemen_setState(arg0, 2, 0);
            }
            break;
        case 2:
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_80801158_chnastycavemen, 0.01f);
            if (actor_isAnimStopped(arg0)) {
                chnastycavemen_setState(arg0, cutscene ? 4 : 3, cutscene);
            }
            break;
        case 3:
            _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, D_80801174_chnastycavemen, D_80801164_chnastycavemen);
            if (arg0->unk74_30 && arg0->unk74_29) {
                if (!chnastycavemen_updatePlayerTransformation(arg0)) {
                    _capod_entrypoint_14();
                }
                arg0->unk74_30 = arg0->unk74_29 = FALSE;
            }
            break;
        case 4:
            _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, D_8080118C_chnastycavemen, D_8080117C_chnastycavemen);
            if (actor_isAnimAt(arg0, 0.0367f)) {
                arg0->unk64_20 = TRUE;
            }
            if (actor_isAnimStopped(arg0)) {
                chnastycavemen_setState(arg0, 5, cutscene);
            }
            break;
        case 5:
            chnastycavemen_updatePathSegment(arg0);
            break;
        case 6:
            arg0->position[1] = -5000.0f;
            break;
    }
    chnastycavemen_applyBoneOffsets(arg0);
    if (arg0->unk70_10 == 5) {
        _chbadshad_updateShadow(arg0, mem->unk18, 1.0f);
    } else if (arg0->unk70_10 != 6) {
        _chbadshad_updateShadow(arg0, arg0->position, 1.0f);
    }
}

void chnastycavemen_storeMapExit(void) {
    s32 sp1C;
    s32 temp_v0;
    s32 var_v1;
    temp_v0 = map_getReturnMap();
    var_v1 = temp_v0;
    if (*(s16 *)((u8 *)&D_80127194 + 0x436) != 0) {
        if (temp_v0 != 0) {
            sp1C = temp_v0;
            if (activePlayer_includedInTransformMask(0x10000) != 0) return;
            temp_v0 = sp1C;
        } else {
            return;
        }
    }
    *(s16 *)((u8 *)&D_80127194 + 0x436) = temp_v0;
}

void _nodeprop_getPosition(Prop *, f32 *);
void actorMarker_mark_delete(ActorMarker *);

typedef struct {
    u8 pad0[0x95];
    u8 pad95_1 : 7;
    u8 unk95_0 : 1;
} Struct_chnastycavemen_9BC;

s32 chnastycavemen_actor1DA_eventHandler(Actor *actor, s32 event, s32 arg2) {
    s32 cutscene;
    Prop *prop;

    switch (event) {
        case 0x95:
            cutscene = _glcutDll_isCutsceneActive(0x34);
            chnastycavemen_storeMapExit();
            actor_setPathSpeed(actor, 440.0f);
            ((Struct_chnastycavemen_9BC *)actor)->unk95_0 = TRUE;
            if (!cutscene) {
                if (flag_getValue(FLAG_05A_PHYSICAL_MT_GoldRelicReturned)) {
                    actorMarker_mark_delete(actor->marker);
                } else if (!character_getInventByProp(character_getActiveIndex(), 0x1D9)) {
                    prop = _nodeprop_findByActorIdAndPosition_f32(0x1C0, actor->position);
                    _nodeprop_getPosition(prop, &actor->actorDataf[0]);
                    actor_scheduleSpawn(0x1D9, &actor->actorDataf[0], prop->FlagOrRotation, 0);
                }
            } else {
                chnastycavemen_setState(actor, 2, cutscene);
            }
            break;
        case 0xB:
            actor->unk74_29 = TRUE;
            return 3;
        case 0x2E:
            actor->unk74_30 = TRUE;
            break;
        default:
            return 0;
    }
    return 1;
}

void chnastycavemen_actor1DA_draw(Actor *arg0, GraphicsBuffers *arg1) {
    modelRender_clearAppendageVisibility();
    modelRender_setAppendageVisibility(5, 2);
    modelRender_setAppendageVisibility(6, 2);
    modelRender_setAppendageVisibility(8, 1);
    modelRender_setAppendageVisibility(4, arg0->unk64_20 ? 0 : 2);
    modelRender_setAppendageVisibility(7, arg0->unk64_20 ? 2 : 0);
    if (arg0->unk70_10 == 5) {
        modelRender_setVisibilityCheck(0);
    }
    func_80101870(arg0, arg1);
}

ActorData* chnastycavemen_actor1DB_getActorData()
{
    return &D_808011BC_chnastycavemen;
}
void chnastycavemen_updateJinjoInteraction(Actor *arg0) {
    SUEXPRESSION_STRUCT_2 *expression;

    expression = actor_getAdditionalMem(arg0, 1);
    _sudeflect_updateCylinderCollisions(arg0->position, arg0->scale * 300.0f, 0.0f, arg0->scale * 150.0f, 0xE);
    _suexpression_update(expression, arg0->marker, 0);
    switch (arg0->unk70_10) {
        case 1:
            if (player_isPointInTargetCylinder(arg0->position, 0x190, 0x190, -0xC8) && !activePlayer_includedInTransformMask(0x10000)) {
                s32 dialog;

                if (chnastycavemen_hasProp()) {
                    dialog = 0x17EF;
                } else {
                    dialog = activePlayer_getMoveCategory() == 0xF ? 0x17F0 : 0x17F1;
                }
                _subaddiedialog_show(arg0->marker, dialog, 0xA, arg0->position, 0x96);
                func_80102424(arg0, 2);
            }
            break;
        case 2:
            break;
        case 3:
            actor_setPathSpeed(arg0, func_800F3780(actor_getAnimTimer(arg0), D_80801204_chnastycavemen, 5) * (150.0f * arg0->scale));
            func_80105BAC(arg0);
            func_80105834(arg0);
            actor_playFootstep(arg0, 0);
            arg0->rotation[1] = ml_balancedNormalizeAngle_diff_f(arg0->rotation[1], 180.0f);
            if (actor_isAtPathEnd(arg0)) {
                func_80090708(0);
                func_80102424(arg0, 4);
            }
            break;
        case 4:
            if (player_isPointInTargetCylinder(arg0->position, 0x258, 0x190, -0xC8) && !activePlayer_includedInTransformMask(0x10000)) {
                s32 dialog = 0;

                if (chnastycavemen_hasProp()) {
                    dialog = 0x17EF;
                } else if (activePlayer_getMoveCategory() == 0xF) {
                    dialog = 0x17F0;
                } else if (_subaddiedialog_isPlayerPressingButtonInRange(arg0->position, 0x190, 0x2D, 0)) {
                    dialog = 0x1804;
                }
                if (dialog) {
                    _subaddiedialog_show(arg0->marker, dialog, 0xA, arg0->position, 0x96);
                    func_80102424(arg0, 2);
                }
            }
            break;
    }
}

void chnastycavemen_actor1DB_draw(s32 arg0, f32 arg1) {
    actor_drawModelWithCallback(arg0, actor_sendOnscreenEvent);
}

s32 chnastycavemen_actor1DB_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    SUEXPRESSION_STRUCT_2 *expression;

    switch (arg1) {
        case 0x95:
            actor_getAdditionalMem(arg0, 1);
            chnastycavemen_storeMapExit();
            if (chnastycavemen_isTransformAllowed()) {
                func_80102424(arg0, 1);
            } else if (flag_getValue(FLAG_184_UNK)) {
                actor_setPathProgressAndFacing(arg0, 1.0f);
                arg0->rotation[1] = ml_balancedNormalizeAngle_diff_f(arg0->rotation[1], 180.0f);
                func_80102424(arg0, 4);
            } else if (map_getReturnMap() == 5) {
                func_80102424(arg0, 1);
            }
            _suexpression_initActorData(arg0, 1, 0x96);
            expression = actor_getAdditionalMem(arg0, 1);
            _suexpression_setGazeAngleLimits(expression, 60.0f, 15.0f);
            _suexpression_setGazeRange(expression, 0x320);
            break;
        case 0x2E:
            switch (*(s16 *)&arg2) {
                case 0x17EF:
                case 0x17F0:
                    chnastycavemen_updatePlayerTransformation(arg0);
                    break;
                default:
                    func_80090708(2);
                    func_80102424(arg0, 3);
                    break;
            }
            break;
        case 0x1F:
            actor_preDraw(arg0);
            modelRender_clearAppendageVisibility();
            modelRender_setAppendageVisibility(5, 2);
            modelRender_setAppendageVisibility(6, 2);
            modelRender_setAppendageVisibility(8, 2);
            modelRender_setAppendageVisibility(4, 3);
            break;
        default:
            return 0;
    }
    return 1;
}

void chnastycavemen_actor1DB_free(s32 arg0) {
    _suexpression_free(arg0, 1);
}
