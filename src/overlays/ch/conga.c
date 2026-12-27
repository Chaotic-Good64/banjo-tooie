#include "ch/conga.h"
#include "gameflags.h"

void chconga_updateDialogue();
s32 chconga_getItemCount();
s32 chconga_getDialogueItem(void *, s32);

extern ActorData D_808006A0_chconga;
ActorData* chconga_getActorData()
{
    return &D_808006A0_chconga;
}

void chconga_init(s32 arg0) {
    s32 sp24;
    s32 sp20;
    s32 sp1C;

    sp24 = flag_getValue(FLAG_17F_RETRY_BOSS_MR_PATCH);
    sp20 = character_includedInTransformMask(character_getActiveIndex(), 1);
    sp1C = game_isReplayMinigame();
    if (_glcutDll_isSpecialCutsceneActive() != 0) {
        func_80102424(arg0, 5);
        goto block_10;
    }
    if (flag_getValue(FLAG_09C_UNK) != 0) {
        actor_mark_delete(arg0);
        return;
    }
    if ((sp1C != 0) && (sp24 == 0)) {
        func_80102424(arg0, 4);
        actor_setPathSpeed(arg0, 0x43C80000);
        goto block_10;
    }
    if ((sp24 != 0) && (sp20 != 0)) {
        actor_mark_delete(arg0);
        return;
    }
block_10:
    _subaddieitem_init(actor_getAdditionalMem(arg0, 0), 0x4E2, -1, 3);
    _subaddieitem_setType(actor_getAdditionalMem(arg0, 0), 4);
}

void _suexpression_update(void *, ActorMarker*, u32);
void inventory_showValue(s32);
void actor_getCenterPosition(Actor*, f32*);
void flag_setValueTrue(GameFlag);
s32 _subaddiedialog_show(ActorMarker*, u32, u32, f32*, u32);
s32 ability_getValue(AbilityId); 
s32 event_sendToActorsOfType(s32 propId, s32 eventId, s32);
void _sudeflect_updateSphereCollisions(f32*, f32, f32, s32);
void actor_followPathThenDelete(Actor *);
s32 _subaddieitem_updateInteraction(Actor *, f32 *, void *);
void chconga_updateDialogueChoices(s32 arg0);
void chconga_updateAudio(Actor *arg0);

void chconga_update(Actor *arg0) {
    f32 sp2C[3];

    _suexpression_update(actor_getAdditionalMem(arg0, 1), arg0->marker, 0);
    switch (arg0->unk70_10) {
        case 1:
            inventory_showValue(0x4D);
            chconga_updateDialogueChoices((s32) arg0);
            chconga_updateAudio(arg0);
            break;
        case 2:
            inventory_showValue(0x4D);
            chconga_updateAudio(arg0);
            break;
        case 3:
            inventory_showValue(0x4D);
            actor_getCenterPosition(arg0, sp2C);
            if (_subaddieitem_updateInteraction(arg0, sp2C, actor_getAdditionalMem(arg0, 0))) {
                flag_setValueTrue(FLAG_04A_UNK);
                func_80102424(arg0, 2);
                _subaddiedialog_show(arg0->marker, arg0->actorData[4], 0xE, arg0->position, 0x52);
                if (ability_getValue(0x1B) && ability_getValue(0x2D)) {
                    event_sendToActorsOfType(0x46E, 7, 0);
                }
            }
            break;
        case 4:
            actor_followPathThenDelete(arg0);
            break;
        case 5:
            chconga_updateAudio(arg0);
            break;
    }
    _sudeflect_updateSphereCollisions(arg0->position, 150.0f, 175.0f, 0xA);
}

void chconga_updateExpression(Actor* arg0) 
{
    _suexpression_free(arg0, 1);
}
void *_suexpression_initActorData(Actor *, u32, s16);
void _suexpression_setGazeAngleLimits(void *, f32, f32);
void _gcdialogcamera_setScaledView(f32 *, f32);

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chconga_eh_arg2;

extern f32 D_808006E8_chconga[];

s32 chconga_eventHandler(Actor *this, s32 arg1, Struct_chconga_eh_arg2 arg2) {
    switch (arg1) {
        case 0x2E:
            chconga_updateDialogue(this, arg2.unk0, arg2.unk2);
            break;
        case 0x30:
            return chconga_getItemCount(this, arg2.unk0, arg2.unk2);
        case 0x52:
            _gcdialogcamera_setScaledView(D_808006E8_chconga, *(f32 *)((u8 *)this + 0x38));
            break;
        case 0x95:
            _suexpression_initActorData(this, 1, 0x52);
            _suexpression_setGazeAngleLimits(actor_getAdditionalMem(this, 1), 45.0f, 15.0f);
            break;
        default:
            return 0;
    }
    return 1;
}


typedef struct {
    u8 pad0[0x28];
    s32 unk28;
} Struct_ch_conga_arg0;

void chconga_updateDialogue(Struct_ch_conga_arg0 *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {                                 /* irregular */
    case 0x10B1:
        arg0->unk28 = chconga_getDialogueItem(arg0, 0x10F2);
        _subaddieitem_lockControls(actor_getAdditionalMem(arg0, 0));
        func_80102424(arg0, 3);
        return;
    case 0x10B3:
        arg0->unk28 = chconga_getDialogueItem(arg0, 0x10F3);
        _subaddieitem_lockControls(actor_getAdditionalMem(arg0, 0));
        func_80102424(arg0, 3);
        return;
    case 0x10F2:
    case 0x10F3:
    case 0x1101:
        func_80102424(arg0, 4);
        actor_setPathSpeed(arg0, 0x43C80000);
        event_sendToActorsOfType(0x13C, 0xA, 0);
        return;
    default:
        func_80102424(arg0, 1);
        return;
    }
}

s32 chconga_getItemCount(s32 arg0, s32 arg1, s32 arg2) {
    if ((arg1 == 0x10B0) || (arg1 == 0x10B1)) {
        return inventory_getValue(0x4D);
    }
    return 0;
}

s32 chconga_getDialogueItem(void *actor, s32 value) {
    s32 result;
    if (ability_getValue(0x1B) != 0 && ability_getValue(0x2D) != 0) {
        result = value;
    } else if (ability_getValue(0x1B) != 0) {
        result = 0x1112;
    } else if (ability_getValue(0x2D) != 0) {
        result = 0x10FF;
    } else {
        result = 0x1113;
    }
    return result;
}

extern s32 D_808006F8_chconga;
extern s16 D_808006FC_chconga;
extern s16 D_808006FE_chconga;

void chconga_updateDialogueChoices(s32 arg0) {
    if ((flag_getValue(FLAG_04A_UNK) != 0) && (character_includedInTransformMask(character_getActiveIndex(), 1) != 0)) {
        D_808006FE_chconga = chconga_getDialogueItem(arg0, 0x1101);
    } else {
        if (inventory_getValue(0x4D) >= 4) {
            D_808006FC_chconga = 0x10B1;
        } else {
            D_808006FC_chconga = 0x10B0;
        }
        if (inventory_getValue(0x4D) >= 4) {
            D_808006FE_chconga = 0x10B3;
        } else {
            D_808006FE_chconga = 0x10B2;
        }
    }
    if (_subaddiedialog_tryStartConfiguredDialog(arg0, arg0 + 4, &D_808006F8_chconga) == 0x1101) {
        event_sendToActorsOfType(0x46E, 7, 0);
    }
}

extern u32 D_80800714_chconga;
extern u32 D_80800724_chconga;

void chconga_updateAudio(Actor *arg0) {
    _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, &D_80800714_chconga, &D_80800724_chconga);
}
