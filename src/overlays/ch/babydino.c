#include "common.h"
#include "gameflags.h"

extern ActorData D_80800770_chbabydino;
ActorData* chbabydino_getActorData()
{
    return &D_80800770_chbabydino;
}

void chbabydino_init(void *arg0) {
    s32 sp1C;

    sp1C = map_getCurrent();
    if (actor_getPathState(arg0) != 0) {
        actor_setPathSpeed(arg0, 0x43FA0000);
    }
    switch (sp1C) {                                 /* irregular */
    case 0xEA:
        if (flag_getValue(FLAG_098_UNK) != 0) {
            ((Actor *)(arg0))->unk64_20 = 1;
        }
        if ((flag_getValue(FLAG_08A_UNK) != 0) || (flag_getValue(FLAG_588_UNK) != 0)) {
            actor_mark_delete(arg0);
            return;
        }
        func_80102424(arg0, 2);
        return;
    case 0xEC:
        if (_glcutDll_isCutsceneActive(0x1F) == 0) {
            actor_mark_delete(arg0);
            return;
        }
        return;
    case 0x121:
        if (flag_getValue(FLAG_588_UNK) != 0) {
            func_80102424(arg0, 5);
            return;
        }
        actor_mark_delete(arg0);
        break;
    }
}

void _suexpression_update(void *, ActorMarker*, u32);
void *_suexpression_get(Actor*);
void _capod_entrypoint_14(void);
void _glcutDll_setCutscene(u32, u32, u32);
void _glcutDll_startCutscene(MapId, u32);
void flag_setValueTrue(GameFlag);
void _glcutDll_entrypoint_15(u32);
void _glcutDll_finishMapTransition();
s32 _subaddiedialog_tryStartConfiguredDialog(Actor*, s32, s32*);

extern s32 D_808007B8_chbabydino[];
s32 _sudeflect_updateSphereCollisions(f32 *, f32, f32, s32);
s32 chbabydino_followPath(s32, s32);
void chbabydino_startDialogue(Actor *);

void chbabydino_update(Actor *arg0) {
    _sudeflect_updateSphereCollisions(arg0->position, arg0->scale * 100.0f, arg0->scale * 150.0f, 10);
    _suexpression_update(_suexpression_get(arg0), arg0->marker, 0);
    switch (arg0->unk70_10) {
        case 1:
            break;
        case 2:
            chbabydino_startDialogue(arg0);
            break;
        case 3:
            if (!chbabydino_followPath(arg0, 1)) {
                _capod_entrypoint_14();
                if (_glcutDll_isCutsceneActive(0x1F)) {
                    _glcutDll_setCutscene(0xEC, -1, 0x1F);
                } else {
                    _glcutDll_startCutscene(0xEC, 0x1F);
                }
            }
            break;
        case 4:
            if (!chbabydino_followPath(arg0, 0)) {
                flag_setValueTrue(FLAG_588_UNK);
                func_80102424(arg0, 5);
                actor_mark_delete(arg0);
                _glcutDll_entrypoint_15(1);
                _glcutDll_finishMapTransition();
                _capod_entrypoint_14();
            }
            break;
        case 5:
            _subaddiedialog_tryStartConfiguredDialog(arg0, arg0->position, D_808007B8_chbabydino);
            break;
    }
    _chdinofamilyfx_updateEffects(arg0);
}

void chbabydino_resetExpression(Actor* arg0) 
{
    _suexpression_free(arg0, 1);
}
void chbabydino_handleDialogueEnded(Actor *, s32, s32);
s32 chbabydino_startCutscene(Actor *, s32);
void *_suexpression_initActorData(Actor *, u32, s16);
void _suexpression_setGazeAngleLimits(void *, f32, f32);
void _suexpression_setGazeRange(void *, s32);

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chbabydino_arg2;

s32 chbabydino_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    void *sp1C;
    s32 pad;
    s32 temp;

    switch (arg1) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            chbabydino_handleDialogueEnded(actor, ((Struct_chbabydino_arg2 *)&arg2)->unk0, ((Struct_chbabydino_arg2 *)&arg2)->unk2);
            break;
        case 0x49:
            return chbabydino_startCutscene(actor, arg2);
        case EVENT_95_ACTOR_SPAWNED:
            _suexpression_initActorData(actor, 1, 0x39);
            sp1C = _suexpression_get(actor);
            _suexpression_setGazeAngleLimits(sp1C, 50.0f, 20.0f);
            _suexpression_setGazeRange(sp1C, 1000);
            break;
        case EVENT_1F_ACTOR_ONSCREEN:
            actor_preDraw(actor);
            modelRender_setAppendageVisibility(3, 1);
            break;
        case 0xB8:
            temp = arg2 & 0xFFFF;
            if (temp == 1) {
                return flag_getValue(FLAG_098_UNK) ? 0x107F : 0x107D;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

s32 _capod_entrypoint_22(void);
void chbabydino_handleDialogueEnded(Actor *arg0, s32 arg1, s32 arg2) {
    s32 state;
    if (arg0->unk64_19) {
        _capod_entrypoint_22();
        *(u8 *)((u8 *)arg0 + 0x65) = (s32)*(u8 *)((u8 *)arg0 + 0x65) & 0xFFF7;
    }
    if (arg1 != 0x107E && arg1 != 0x1080) {
        state = flag_getValue(0x588) ? 5 : 2;
        func_80102424(arg0, state);
    }
}

extern s32 D_80800700_chbabydino;
extern s32 D_808007D4_chbabydino;

void chbabydino_startDialogue(Actor *arg0) {
    s32 result;

    result = 0;
    if (flag_getValue(FLAG_098_UNK) && !arg0->unk64_20) {
        if (!func_800DB9B0()) {
            flag_setValueTrue(FLAG_089_UNK);
            arg0->unk64_20 = TRUE;
            character_setControlState(character_getActiveIndex(), 0);
            if (flag_getValue(FLAG_4EE_STATION_TRAIN_PARKED_IN_WW)) {
                func_80102424(arg0, 3);
                _subaddieDll_entrypoint_4(arg0, 1);
                _subaddiedialog_show(arg0->marker, 0x107E, 0xC, NULL, 0x39);
                _capod_entrypoint_13(arg0->marker, NULL, 3, 0x31);
            } else {
                _subaddiedialog_show(arg0->marker, 0x107F, 0xE, NULL, 0x39);
                func_80102424(arg0, 1);
                result = 1;
            }
        }
    } else {
        result = _subaddiedialog_tryStartDialogSet(arg0, arg0->position, &D_808007D4_chbabydino, &D_80800700_chbabydino, 5);
    }
    if (result) {
        _capod_entrypoint_21(arg0->marker, NULL, 0xB, 0);
        arg0->unk64_19 = TRUE;
    }
}


s32 chbabydino_followPath(s32 arg0, s32 arg1) {
    func_80105834();
    if (actor_isAtPathEnd(arg0) != 0) {
        if (arg1 != 0) {
            actor_mark_delete(arg0);
        }
        return 0;
    }
    return 1;
}

s32 chbabydino_startCutscene(Actor *this, s32 arg1) {
    switch (map_getCurrent()) {
        case 0xEA:
            if (_glcutDll_isCutsceneActive(0x1F)) {
                func_80102424(this, 3);
                _subaddieDll_entrypoint_4(this, 1);
                _subaddiedialog_show(this->marker, 0x1080, 0xC, NULL, 0x39);
                _capod_entrypoint_13(this->marker, NULL, 3, 0x2821);
                return 1;
            }
            break;
        case 0xEC:
            if (_glcutDll_isCutsceneActive(0x1F)) {
                func_80102424(this, 4);
                _subaddieDll_entrypoint_4(this, 1);
                _capod_entrypoint_13(this->marker, NULL, 7, 0x2821);
                return 1;
            }
    }
    return 0;
}
