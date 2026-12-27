#include "common.h"
#include "gameflags.h"
#include "ca/pod.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "gl/id.h"
#include "su/baddieDll.h"
#include "su/baddiedialog.h"
#include "core2/1E97EF0.h"
#include "core2/1EA9160.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ED8C80.h"
#include "core2/1EDFED0.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chkingjinjobits_eh_arg2;

u16 func_800EA364(void);
void func_800F49A8(s32, s32);
s32 _subaddiemarker_findPoints(Actor *, s32, s32, f32 *, s32);
s32 func_8010D5DC();
void _chkingjinjobits_updateVertexAlpha(s32, Vtx *, Vtx *, s32, ActorMarker *);
void chkingjinjobits_updateStory(Actor *actor);
void chkingjinjobits_handleDialogue(Actor *actor, s32 arg1, s16 arg2);

void chkingjinjobits_update(Actor *actor);
void chkingjinjobits_init(Actor *actor);
s32 chkingjinjobits_eventHandler(Actor *actor, s32 arg1, Struct_chkingjinjobits_eh_arg2 arg2);

ActorData D_80800A80_chkingjinjobits = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x4EB,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chkingjinjobits_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chkingjinjobits_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2602,
    /*0x40*/ chkingjinjobits_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 D_80800AC8_chkingjinjobits[3] = { 0.0f, 1800.0f, 0.0f };

ActorData* chkingjinjobits_getActorData()
{
    return &D_80800A80_chkingjinjobits;
}
void chkingjinjobits_init(Actor *actor)
{
}
void chkingjinjobits_update(Actor *actor) {
    s32 sp24;
    s32 sp20;

    switch (actor->unk70_10) {
        case 2:
            if (player_hasTarget() && actor_isWithinActiveRegion(actor)) {
                flag_setValueTrue(FLAG_367_FTT_CS_JIGGYWIGGY_TEMPLE_OVER_THERE);
                _subaddiedialog_show(actor->marker, 0x1537, 0x44, NULL, 0x97);
                _capod_entrypoint_13(actor->marker, NULL, 9, 0x10);
                func_80101FDC(actor, 1);
            }
            break;
        case 3:
            if (actor->unk64_19 && actor->unk64_20) {
                character_setControlState(character_getActiveIndex(), 0);
                _capod_entrypoint_14();
                _glcutDll_init();
                _glcutDll_setTargetMap(0x18E);
                _glcutDll_setCutsceneId(0x68);
                _glcutDll_entrypoint_12(1);
                _glcutDll_startUpdate();
            }
            break;
        case 4:
            if (flag_getValue(FLAG2_67A_UNK)) {
                mapModel_setAppendageVisibility(3, 1);
                flag_setValueTrue(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED);
                func_80101FDC(actor, 5);
            }
            break;
        case 5:
            sp24 = timer_reachedZero(&actor->unk58);
            _glid_applyRangeCallbacks(mapModel_getSectionId(0), 1, _chkingjinjobits_updateVertexAlpha, actor->marker);
            if (sp24) {
                mapModel_setAppendageVisibility(3, 0);
                actor_mark_delete(actor);
            }
            break;
        case 6:
            if (flag_getValue(FLAG2_67B_UNK)) {
                func_80101FDC(actor, 7);
                mapModel_setAppendageVisibility(3, 1);
            }
            _glid_applyRangeCallbacks(mapModel_getSectionId(0), 1, _chkingjinjobits_updateVertexAlpha, actor->marker);
            break;
        case 7:
            sp20 = timer_reachedZero(&actor->unk58);
            _glid_applyRangeCallbacks(mapModel_getSectionId(0), 1, _chkingjinjobits_updateVertexAlpha, actor->marker);
            if (sp20) {
                mapModel_setAppendageVisibility(1, 1);
                mapModel_setAppendageVisibility(2, 0);
                mapModel_setAppendageVisibility(3, 0);
                flag_setValueFalse(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED);
                flag_setValueTrue(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY);
                flag_setValueFalse(FLAG_1A5_UNK);
                actor_mark_delete(actor);
            }
            break;
    }
}

s32 chkingjinjobits_eventHandler(Actor *actor, s32 arg1, Struct_chkingjinjobits_eh_arg2 arg2) {
    switch (arg1) {
        case 0x95:
            chkingjinjobits_updateStory(actor);
            break;
        case 0x2E:
            chkingjinjobits_handleDialogue(actor, arg2.unk0, arg2.unk2);
            break;
        case 0x32:
            actor->unk64_20 = TRUE;
            character_setControlState(character_getActiveIndex(), 1);
            break;
        case 0xB:
            if (map_getCurrent() == 0x14F) {
                actor_mark_delete(actor);
            }
            return 3;
        default:
            return 0;
    }
    return 1;
}

void chkingjinjobits_updateStory(Actor *actor) {
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    f32 sp2C[6];
    s32 sp28;

    sp54 = FALSE;
    sp50 = flag_getValue(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED);
    sp4C = flag_getValue(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY);
    sp48 = collectable_isCollected(0x5A, 1);
    switch (map_getCurrent()) {
        case 0x142:
            if (_glcutDll_isCutsceneActive(0x66)) {
                sp44 = 0x900;
                if (func_800EA364() == 0x143) {
                    sp44 = 0x2900;
                }
                _capod_entrypoint_13(actor->marker, NULL, 0x4B, sp44);
                _subaddiedialog_show(actor->marker, 0x154D, 0x44, NULL, 0xAE);
                sp54 = TRUE;
            } else if (!func_800DB9B0() && !sp50 && !sp4C && map_getReturnMap() == 1 && sp48) {
                sp28 = character_getActiveIndex();
                _subaddiemarker_findPoints(actor, 0x154, 0x32, sp2C, 1);
                character_resetDrone(sp28);
                func_800F49A8(sp28, 1);
                character_setDroneCallback(sp28, func_8010D5DC, actor->marker);
                character_droneToPositionAtSpeed(sp28, sp2C, 200.0f);
                _subaddiedialog_show(actor->marker, 0x154C, 0x44, NULL, 0xAE);
                func_80101FDC(actor, 3);
                _capod_entrypoint_13(actor->marker, NULL, 0x4C, 0x2030);
                sp54 = TRUE;
            }
            mapModel_setAppendageVisibility(1, !sp50);
            mapModel_setAppendageVisibility(2, sp50);
            mapModel_setAppendageVisibility(3, 0);
            break;
        case 0x145:
        case 0x146:
        case 0x147:
        case 0x148:
        case 0x149:
        case 0x14A:
        case 0x14B:
        case 0x14C:
        case 0x14D:
        case 0x14E:
            if (!sp48 && !func_800DB9B0() && !flag_getAndSetValue(FLAG2_67D_UNK, 1)) {
                sp54 = TRUE;
                _subaddiedialog_show(actor->marker, 0x1536, 0xE, NULL, 0xAE);
            }
            break;
        case 0x14F:
            sp54 = !flag_getValue(FLAG_367_FTT_CS_JIGGYWIGGY_TEMPLE_OVER_THERE);
            func_80101FDC(actor, 2);
            _subaddieDll_updateActorSurface(actor);
            break;
        case 0x190:
            sp54 = TRUE;
            func_80101FDC(actor, 4);
            actor->unk58 = 12.0f;
            actor->unk6C_0 = 0;
            mapModel_setAppendageVisibility(1, 0);
            mapModel_setAppendageVisibility(2, 1);
            mapModel_setAppendageVisibility(3, 1);
            break;
        case 0x198:
            sp54 = TRUE;
            func_80101FDC(actor, 6);
            actor->unk58 = 12.0f;
            actor->unk6C_0 = 1;
            mapModel_setAppendageVisibility(1, 0);
            mapModel_setAppendageVisibility(2, 1);
            mapModel_setAppendageVisibility(3, 1);
            break;
        case 0x160:
            if (map_getReturnMap() == 4) {
                sp54 = TRUE;
                _capod_entrypoint_2(actor->marker, 0x15, 0x2000);
                _capod_entrypoint_8(1);
                _gcdialogcamera_updatePlayerCamera();
                _capod_entrypoint_7(5, 1);
                _subaddiedialog_show(actor->marker, 0x14D7, 0xC, NULL, 0x22);
                func_80101FDC(actor, 8);
            }
            break;
    }
    if (!sp54) {
        actor_mark_delete(actor);
    }
}

void chkingjinjobits_handleDialogue(Actor *actor, s32 arg1, s16 arg2) {
    switch (arg1) {
        case 0x1536:
            _glcutDll_startCutscene(0x142, 0x66);
            break;
        case 0x154C:
            actor->unk64_19 = TRUE;
            break;
        case 0x14D7:
            _capod_entrypoint_3(0);
            actor_mark_delete(actor);
            break;
    }
}

// Vertex callback: fades the model out from its centre, or back in, as the timer runs down.
void chkingjinjobits_updateVertexAlpha(s32 arg0, Vtx *src, Vtx *dst, s32 count, ActorMarker *marker) {
    Actor *actor;
    f32 radius;
    f32 dist;
    f32 pos[3];
    Vtx *end;
    f32 alpha;

    actor = actorList_getFromMarker(marker);
    if (actor->unk6C_0 != 0) {
        radius = ml_mapEaseInOut_f(actor->unk58, 0.0f, 12.0f, 10.0f, 3000.0f);
    } else {
        radius = ml_mapEaseInOut_f(actor->unk58, 0.0f, 12.0f, 3000.0f, 10.0f);
    }
    for (end = src + count; src < end; src++, dst++) {
        ml_vec3s_to_vec3f(pos, src->v.ob);
        dist = ml_vec3f_distance(pos, D_80800AC8_chkingjinjobits);
        if (dist < radius) {
            dst->v.cn[3] = 0;
        } else if (radius + 200.0f < dist) {
            dst->v.cn[3] = 255;
        } else {
            alpha = ml_map_f(dist - radius, 0.0f, 200.0f, 0, 255.0f);
            dst->v.cn[3] = alpha;
        }
    }
}
