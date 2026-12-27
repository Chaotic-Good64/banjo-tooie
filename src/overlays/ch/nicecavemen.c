#include "common.h"
#include "gameflags.h"
#include "ca/pod.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddieskeleton.h"
#include "su/expression.h"
#include "core2/1E93440.h"
#include "core2/1E99980.h"
#include "core2/1EA9160.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED4E30.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE27C0.h"
#include "core2/1EE5DF0.h"
#include "core2/1EE7080.h"

// Colours of the caveman, blended by su/baddiepalette.
typedef struct {
    u16 unk0;
    u8 pad2[2];
    s16 unk4;
    u8 pad6[2];
    f32 unk8;
    f32 unkC;
} Struct_chnicecavemen_palette;

// The first part belongs to su/baddieitem.
typedef struct {
    u8 pad0[0x10];
    f32 unk10;
    Struct_chnicecavemen_palette palette;
    u8 pad24[0x800];
    s32 itemTaken;
} Struct_chnicecavemen;

typedef struct {
    f32 unk0[7];
} Struct_chnicecavemen_times;

f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);
int actor_hasStateAnim(Actor *, s32);
void modelRender_setAlpha(s32, s32);
void modelRender_setAppendageVisibility(s32, s32);
void _chfirefx_initFlameData(Actor *, f32, f32, s32, s32);
s32 _chfirefx_actor3AC_eventHandler(Actor *, ActorEventId, s32);
s32 _subaddiedialog_entrypoint_10(s32);
void _subaddieitem_init(Struct_chnicecavemen *, u32, s32, s32);
void _subaddieitem_lockControls(Struct_chnicecavemen *);
s32 _subaddieitem_updateInteraction(Actor *, f32 *, Struct_chnicecavemen *);
void _subaddiepalette_setModelPalette(Actor *, Struct_chnicecavemen_palette *, s32);
void _subaddiepalette_updateBlend(Actor *, Struct_chnicecavemen_palette *);
s32 _subaddiepalette_startBlend(Actor *, Struct_chnicecavemen_palette *, s32, f32);
void _subaddiepalette_apply(Actor *, Struct_chnicecavemen_palette *, Gfx **);
void _subaddiepalette_setTimer(Actor *, Struct_chnicecavemen_palette *);
void chnicecavemen_drawActor(Actor *actor, Gfx **arg1);
void chnicecavemen_handleDialogueEvent(Actor *actor, s32 dialog, s32 arg2);
void chnicecavemen_setState(Actor *actor, s32 state);
int chnicecavemen_areItemsComplete(Actor *actor);
s32 chnicecavemen_startCompletionDialogue(Actor *actor);
void chnicecavemen_playAnimationEffects(Actor *actor);
s32 chnicecavemen_collectHeldItem(Actor *actor);
void chnicecavemen_updatePalette(Actor *actor);
s32 chnicecavemen_getMissingItemDialogue(Actor *actor);
s32 chnicecavemen_checkDialogue(Actor *actor, subaddiedialog_UnkStruct2 *arg1, subaddiedialog_UnkStruct1 *arg2, s32 arg3, s32 arg4);
s32 chnicecavemen_handleCameraEvent(Actor *actor, s32 arg1, s32 arg2);
void chnicecavemen_stopCamera(Actor *actor);
void chnicecavemen_startCamera(Actor *actor, s32 arg1, s32 arg2);
void chnicecavemen_switchCamera(Actor *actor, s32 arg1, s32 arg2);
int chnicecavemen_isPlayerEligible(Actor *actor);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chnicecavemen_Anim;

void chnicecavemen_updateState(Actor *actor);
void chnicecavemen_freeExpression(Actor* arg0);
void chnicecavemen_initProgressState(Actor *actor);
s32 chnicecavemen_handleEvent(Actor *actor, ActorEventId event, s32 arg2);
void _chfirefx_updateFlameSpread(Actor *);
void _chfirefx_draw(Actor *, GraphicsBuffers *);
void chnicecavemen_actor3A8_init(Actor *actor);
s32 chnicecavemen_actor3A8_eventHandler(Actor *actor, ActorEventId event, s32 arg2);

subaddiedialog_UnkStruct1 D_80801810_chnicecavemen[7] = {
    { 1, 0x17CF, 1, 0 },
    { 1, 0x17D0, 2, 0 },
    { 512, 0x1810, 1, 0 },
    { 512, 0x17D0, 2, 0 },
    { 0x400, 0x180F, 1, 0 },
    { 0x400, 0x17D0, 2, 0 },
    { 0xFFFEDFFF, 0x120B, 3, 0 },
};

subaddiedialog_UnkStruct1 D_80801848_chnicecavemen[7] = {
    { 1, 0x17D1, 1, 0 },
    { 1, 0x17D2, 2, 0 },
    { 512, 0x17D1, 1, 0 },
    { 512, 0x17D2, 2, 0 },
    { 0x400, 0x17D1, 1, 0 },
    { 0x400, 0x17D2, 2, 0 },
    { 0xFFFEDFFF, 0x120B, 3, 0 },
};

subaddiedialog_UnkStruct1 D_80801880_chnicecavemen[7] = {
    { 1, 0x17D3, 1, 0 },
    { 1, 0x17D4, 2, 0 },
    { 512, 0x17D3, 1, 0 },
    { 512, 0x17D4, 2, 0 },
    { 0x400, 0x17D3, 1, 0 },
    { 0x400, 0x17D4, 2, 0 },
    { 0xFFFEDFFF, 0x120B, 3, 0 },
};

subaddiedialog_UnkStruct1 D_808018B8_chnicecavemen[4] = {
    { 1, 0x17D9, 2, 0 },
    { 512, 0x17D9, 2, 0 },
    { 0x400, 0x17D9, 2, 0 },
    { 0xFFFEDFFF, 0x120B, 3, 0 },
};

f32 D_808018D8_chnicecavemen[4] = { 130.0f, 120.0f, 120.0f, 60.0f };

s16 D_808018E8_chnicecavemen[18] = {
    0x001D, 0x07E8, 0x002B, 0x0566, 0x0566, 0x0022, 0x0200, 0x0200,
    0x0780, 0x0780, 0x0015, 0x0000, 0x00C0, 0x001E, 0x0004, 0x0004,
    0x0000, 0x0000,
};

Struct_chnicecavemen_Anim D_8080190C_chnicecavemen[14] = {
    { 0.0f, 0, 0 },
    { 6.5f, 0x2CD, 1 },
    { 6.5f, 0x2CD, 1 },
    { 6.02f, 0x2E2, 1 },
    { 3.73f, 0x2D6, 1 },
    { 6.5f, 0x2CD, 1 },
    { 6.02f, 0x2E2, 1 },
    { 3.7f, 0x2D0, 2 },
    { 6.5f, 0x2CD, 1 },
    { 6.5f, 0x2CD, 1 },
    { 6.02f, 0x2E2, 1 },
    { 0.43f, 0x2D5, 2 },
    { 3.73f, 0x2D6, 1 },
    { 3.73f, 0x2D6, 1 },
};

Struct_chnicecavemen_Anim D_8080197C_chnicecavemen[14] = {
    { 0.0f, 0, 0 },
    { 8.45f, 0x2CF, 1 },
    { 8.45f, 0x2CF, 1 },
    { 6.15f, 0x2E1, 1 },
    { 3.95f, 0x2D4, 1 },
    { 8.45f, 0x2CF, 1 },
    { 6.15f, 0x2E1, 1 },
    { 3.7f, 0x2D2, 2 },
    { 8.45f, 0x2CF, 1 },
    { 8.45f, 0x2CF, 1 },
    { 6.15f, 0x2E1, 1 },
    { 0.0f, 0, 1 },
    { 3.95f, 0x2D4, 1 },
    { 3.95f, 0x2D4, 1 },
};

Struct_chnicecavemen_Anim D_808019EC_chnicecavemen[14] = {
    { 0.0f, 0, 0 },
    { 7.33f, 0x2CE, 1 },
    { 7.33f, 0x2CE, 1 },
    { 6.02f, 0x2E2, 1 },
    { 2.6f, 0x2D3, 1 },
    { 7.33f, 0x2CE, 1 },
    { 6.02f, 0x2E2, 1 },
    { 3.7f, 0x2D1, 2 },
    { 7.33f, 0x2CE, 1 },
    { 7.33f, 0x2CE, 1 },
    { 6.02f, 0x2E2, 1 },
    { 0.0f, 0, 1 },
    { 2.6f, 0x2D3, 1 },
    { 2.6f, 0x2D3, 1 },
};

ActorData D_80801A5C_chnicecavemen = {
    /*0x0*/ 0x30F,
    /*0x2*/ 0x3A6,
    /*0x4*/ 0x7E5,
    /*0x6*/ 1,
    /*0x8*/ D_8080190C_chnicecavemen,
    /*0xC*/ chnicecavemen_updateState,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4080,
    /*0x26*/ 0x164,
    /*0x28*/ chnicecavemen_freeExpression,
    /*0x2C*/ NULL,
    /*0x30*/ 0x828,
    /*0x32*/ 0,
    /*0x34*/ chnicecavemen_initProgressState,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x7412,
    /*0x40*/ chnicecavemen_handleEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801AA4_chnicecavemen = {
    /*0x0*/ 0x30F,
    /*0x2*/ 0x42B,
    /*0x4*/ 0x7E5,
    /*0x6*/ 1,
    /*0x8*/ D_808019EC_chnicecavemen,
    /*0xC*/ chnicecavemen_updateState,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4080,
    /*0x26*/ 0x164,
    /*0x28*/ chnicecavemen_freeExpression,
    /*0x2C*/ NULL,
    /*0x30*/ 0x828,
    /*0x32*/ 0,
    /*0x34*/ chnicecavemen_initProgressState,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x7412,
    /*0x40*/ chnicecavemen_handleEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801AEC_chnicecavemen = {
    /*0x0*/ 0x30F,
    /*0x2*/ 0x42C,
    /*0x4*/ 0x7E5,
    /*0x6*/ 1,
    /*0x8*/ D_8080197C_chnicecavemen,
    /*0xC*/ chnicecavemen_updateState,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4080,
    /*0x26*/ 0x164,
    /*0x28*/ chnicecavemen_freeExpression,
    /*0x2C*/ NULL,
    /*0x30*/ 0x828,
    /*0x32*/ 0,
    /*0x34*/ chnicecavemen_initProgressState,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x7412,
    /*0x40*/ chnicecavemen_handleEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801B34_chnicecavemen = {
    /*0x0*/ 0x310,
    /*0x2*/ 0x3A8,
    /*0x4*/ 0x6FB,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ _chfirefx_updateFlameSpread,
    /*0x10*/ func_80105834,
    /*0x14*/ _chfirefx_draw,
    /*0x18*/ 0xFA0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chnicecavemen_actor3A8_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x6400,
    /*0x40*/ chnicecavemen_actor3A8_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

subaddiedialog_UnkStruct2 D_80801B7C_chnicecavemen = { 367, 0, 300, 162, 0, 12, 6, 60, 0 };
Struct_chnicecavemen_times D_80801B8C_chnicecavemen = { { 0.64f, 0.72f, 0.78f, 0.85f, 0.92f, 0.99f, -1.0f } };

s16 D_80801BA8_chnicecavemen[12] = {
    0x0013, 0x049A, 0x000E, 0x0133, 0x014C, 0x0026, 0x0016, 0x4E20,
    0x0001, 0x012C, 0x0708, 0x0000,
};

s16 D_80801BC0_chnicecavemen[22] = {
    0x0410, 0x001D, 0x09DD, 0x0022, 0x0033, 0x0040, 0x004C, 0x0059,
    0x0015, 0x0033, 0x00B3, 0x002D, 0x001E, 0x0028, 0x002A, 0x000C,
    0x0033, 0x0100, 0x0180, 0x000F, 0x0000, 0x0000,
};

s16 D_80801BEC_chnicecavemen[24] = {
    0x001D, 0x09DD, 0x001F, 0xDEA7, 0x7100, 0x0022, 0x0033, 0x0040,
    0x004C, 0x0059, 0x0015, 0x0033, 0x00B3, 0x002D, 0x0014, 0x001E,
    0x002B, 0x00CC, 0x0100, 0x000E, 0x0008, 0x000A, 0x0000, 0x0000,
};

s16 D_80801C1C_chnicecavemen[34] = {
    0x001D, 0x06A4, 0x0016, 0x1182, 0x001B, 0xFF38, 0xFED4, 0x0027,
    0xFDA8, 0xFDA8, 0x0258, 0x0258, 0x002D, 0x0078, 0x008C, 0x0022,
    0x0007, 0x000A, 0x0003, 0x0005, 0x002B, 0x0166, 0x01CC, 0x0015,
    0x0000, 0x00B3, 0x0004, 0x0066, 0x0007, 0x0002, 0x000E, 0x0005,
    0x000A, 0x0000,
};

s16 D_80801C60_chnicecavemen[12] = {
    0x0013, 0x0402, 0x0016, 0x5DC0, 0x000D, 0x00F3, 0x010C, 0x0001,
    0x012C, 0x0708, 0x0000, 0x0000,
};

s16 D_80801C78_chnicecavemen[10] = {
    0x0013, 0x04D9, 0x000D, 0x0099, 0x00B3, 0x0001, 0x012C, 0x0708,
    0x0000, 0x0000,
};

s16 D_80801C8C_chnicecavemen[10] = {
    0x0013, 0x049C, 0x000D, 0x0180, 0x0199, 0x0001, 0x012C, 0x0708,
    0x0000, 0x0000,
};

s16 D_80801CA0_chnicecavemen[12] = {
    0x0013, 0x056B, 0x000D, 0x00D9, 0x00F3, 0x0016, 0x4650, 0x0001,
    0x012C, 0x0708, 0x0000, 0x0000,
};

s16 D_80801CB8_chnicecavemen[12] = {
    0x0013, 0x0449, 0x000D, 0x00C0, 0x00D9, 0x0001, 0x012C, 0x0708,
    0x0016, 0x3A98, 0x0000, 0x0000,
};

f32 D_80801CD0_chnicecavemen[7] = { 0.01f, 0.07f, 0.12f, 0.19f, 0.25f, 0.31f, -1.0f };
s16 D_80801CEC_chnicecavemen[4] = { 0x0013, 0x05BB, 0x0002, 0x0000 };

s16 D_80801CF4_chnicecavemen[10] = {
    0x0013, 0x0434, 0x000A, 0x0099, 0x0016, 0x6D60, 0x0001, 0x012C,
    0x0708, 0x0000,
};

s16 D_80801D08_chnicecavemen[10] = {
    0x0013, 0x049C, 0x000D, 0x00C0, 0x00D9, 0x0001, 0x012C, 0x0708,
    0x0000, 0x0000,
};

f32 D_80801D1C_chnicecavemen[3] = { 0.2f, 0.5f, -1.0f };
s16 D_80801D28_chnicecavemen[8] = { 0x0013, 0x05B3, 0x0016, 0x4650, 0x0001, 0x012C, 0x0708, 0x0000 };
s16 D_80801D38_chnicecavemen[8] = { 0x0013, 0x05B4, 0x0016, 0x4650, 0x0001, 0x012C, 0x0708, 0x0000 };

s16 D_80801D48_chnicecavemen[10] = {
    0x0013, 0x0564, 0x000D, 0x00A6, 0x00C0, 0x0001, 0x012C, 0x0708,
    0x0000, 0x0000,
};

f32 D_80801D5C_chnicecavemen[5] = { 0.09f, 0.2f, 0.31f, 0.43f, -1.0f };

f32 D_80801D70_chnicecavemen[9] = {
    0.09f, 0.23f, 0.35f, 0.48f, 0.6f, 0.73f, 0.85f, 0.97f,
    -1.0f,
};

s16 D_80801D94_chnicecavemen[10] = {
    0x0013, 0x0449, 0x000D, 0x0099, 0x00B3, 0x0001, 0x012C, 0x0708,
    0x0000, 0x0000,
};

f32 D_80801DA8_chnicecavemen[4] = { 0.06f, 0.15f, 0.24f, -1.0f };
f32 D_80801DB8_chnicecavemen[4] = { 0.06f, 0.15f, 0.24f, -1.0f };

ActorData* chnicecavemen_actor3A6_getActorData()
{
    return &D_80801A5C_chnicecavemen;
}
ActorData* chnicecavemen_actor42B_getActorData()
{
    return &D_80801AA4_chnicecavemen;
}
ActorData* chnicecavemen_actor42C_getActorData()
{
    return &D_80801AEC_chnicecavemen;
}
ActorData* chnicecavemen_actor3A8_getActorData()
{
    return &D_80801B34_chnicecavemen;
}

void chnicecavemen_initProgressState(Actor *actor) {
    s32 state;

    actor->actorData[6] = 0;
    switch (actor->unk74_7) {
        case 0x32:
            actor->actorData[4] = FLAG_324_UNK;
            actor->actorData[5] = FLAG_16C_UNK;
            break;
        case 0x33:
            actor->actorData[4] = FLAG_325_UNK;
            actor->actorData[5] = FLAG_16D_UNK;
            break;
        case 0x34:
            actor->actorData[4] = FLAG_326_UNK;
            actor->actorData[5] = FLAG_16E_UNK;
            break;
    }
    if (_glcutDll_isSpecialCutsceneActive()) {
        state = 0xD;
    } else if (flag_getValue(actor->actorData[4])) {
        if (flag_getValue(actor->actorData[5])) {
            state = 0xC;
        } else {
            state = 0xA;
        }
    } else if (flag_getValue(actor->actorData[5])) {
        state = 9;
    } else {
        state = 1;
    }
    func_80102424(actor, state);
    chnicecavemen_updatePalette(actor);
}

void chnicecavemen_updateState(Actor *actor) {
    Struct_chnicecavemen *mem = actor_getAdditionalMem(actor, 0);

    character_pushOutOfSphere(character_getActiveIndex(), actor->position, 60.0f, 50.0f);
    _suexpression_update(actor_getAdditionalMem(actor, 1), actor->marker, 0);
    switch (actor->unk70_10) {
        case 1:
            if (flag_getValue(actor->actorData[4])) {
                character_checkInterrupt(character_getActiveIndex(), 0x93);
                chnicecavemen_setState(actor, 8);
            } else {
                chnicecavemen_checkDialogue(actor, &D_80801B7C_chnicecavemen, D_80801810_chnicecavemen, 7, 2);
            }
            break;
        case 5:
        case 6:
            chnicecavemen_collectHeldItem(actor);
            if (mem->unk10 > 0.75f) {
                chnicecavemen_setState(actor, 7);
            }
            break;
        case 7:
            chnicecavemen_collectHeldItem(actor);
            if (actor_isAnimStopped(actor) && mem->itemTaken) {
                if (mem->itemTaken) {
                    character_setControlState(character_getActiveIndex(), 0);
                    mem->itemTaken = 0;
                }
                _subaddiedialog_show(actor->marker, 0x17D7, 0xE, actor->position, 0xA2);
                chnicecavemen_setState(actor, flag_getValue(actor->actorData[4]) ? 4 : 2);
            }
            break;
        case 9:
            if (flag_getValue(actor->actorData[4])) {
                chnicecavemen_setState(actor, 8);
            } else {
                chnicecavemen_checkDialogue(actor, &D_80801B7C_chnicecavemen, D_80801848_chnicecavemen, 7, 2);
            }
            break;
        case 10:
            chnicecavemen_checkDialogue(actor, &D_80801B7C_chnicecavemen, D_80801880_chnicecavemen, 7, 3);
            break;
        case 11:
            if (actor_isAnimStopped(actor)) {
                chnicecavemen_setState(actor, 12);
            }
            break;
        case 12:
            chnicecavemen_checkDialogue(actor, &D_80801B7C_chnicecavemen, D_808018B8_chnicecavemen, 4, 4);
            break;
    }
    chnicecavemen_playAnimationEffects(actor);
    _subaddiepalette_updateBlend(actor, &mem->palette);
}

void chnicecavemen_freeExpression(Actor* arg0) 
{
    _suexpression_free(arg0, 1);
}
s32 chnicecavemen_handleEvent(Actor *actor, ActorEventId event, s32 arg2) {
    SUEXPRESSION_STRUCT_2 *expression;

    switch (event) {
        case 0x2E:
            chnicecavemen_handleDialogueEvent(actor, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            break;
        case 0x29:
            _subaddiepalette_setTimer(actor, &((Struct_chnicecavemen *)actor_getAdditionalMem(actor, 0))->palette);
            break;
        case 0xB:
            switch (arg2) {
                case 9:
                case 12:
                case 16:
                    character_setControlsLocked(character_getActiveIndex(), 0);
                    if (!chnicecavemen_startCompletionDialogue(actor)) {
                        s32 dialog;

                        if (flag_getValue(actor->actorData[5])) {
                            dialog = 0x17D9;
                        } else {
                            dialog = 0x17D4;
                        }
                        chnicecavemen_startCamera(actor, 3, 1);
                        _subaddiedialog_show(actor->marker, dialog, 0xE, actor->position, 0xA2);
                    }
                    return 4;
                case 1: {
                    s32 dialog;

                    if (character_includedInTransformMask(character_getActiveIndex(), 0x400)) {
                        dialog = 0x1811;
                    } else {
                        dialog = 0x17FD;
                    }
                    chnicecavemen_startCamera(actor, 3, 1);
                    _subaddiedialog_show(actor->marker, dialog, 0xE, actor->position, 0xA2);
                    return 4;
                }
            }
            return 3;
        case 0x1F:
            chnicecavemen_drawActor(actor, *(Gfx ***)&arg2);
            break;
        case 0x52:
            _gcdialogcamera_setScaledView(D_808018D8_chnicecavemen, actor->scale);
            break;
        case 0x57:
            return chnicecavemen_handleCameraEvent(actor, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 0x10);
        case 0x95:
            expression = _suexpression_initActorData(actor, 1, 0xA2);
            _suexpression_setGazeAngleLimits(expression, 60.0f, 15.0f);
            _suexpression_setGazeRange(expression, 0x320);
            break;
        default:
            return 0;
    }
    return 1;
}

void chnicecavemen_drawActor(Actor *actor, Gfx **arg1) {
    s32 sp34;
    s32 sp30;
    Struct_chnicecavemen *mem;
    s32 sp28;
    s32 var_a0;

    mem = actor_getAdditionalMem(actor, 0);
    sp28 = actor_getAnimIndex(actor);
    actor_preDraw(actor);
    sp34 = (actor->unk6C_9 == 0x42C) ? 1 : 0;
    switch (sp28) {
        case 0x2D5:
        case 0x2D6:
            sp30 = 1;
            break;
        default:
            sp30 = 0;
            break;
    }
    modelRender_setAppendageVisibility(3, sp34);
    modelRender_setAppendageVisibility(4, sp34);
    modelRender_setAppendageVisibility(5, sp30);
    modelRender_setAppendageVisibility(7, actor->unk74_7 - 0x31);
    modelRender_setAppendageVisibility(8, actor->unk74_7 - 0x31);
    if (mem->palette.unk4 == 1) {
        var_a0 = ml_mapEaseInOut_f(mem->palette.unk8, 0.0f, mem->palette.unkC, 0.0f, 255.0f);
    } else {
        var_a0 = (mem->palette.unk0 == 0x7E7) ? 0 : 0xFF;
    }
    modelRender_setAlpha(var_a0, 0xFF);
    _subaddiepalette_apply(actor, &mem->palette, arg1);
}

void chnicecavemen_handleDialogueEvent(Actor *actor, s32 dialog, s32 arg2) {
    Struct_chnicecavemen *mem;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 state;

    switch (dialog) {
        case 0x17D5:
        case 0x1803:
            if (arg2 > 0) {
                mem = actor_getAdditionalMem(actor, 0);
                soundEffect_play(0xE);
                chnicecavemen_setState(actor, flag_getValue(actor->actorData[4]) ? 6 : 5);
                _subaddieitem_init(mem, actor->actorData[6], -1, 1);
                _subaddieitem_lockControls(mem);
            } else {
                _subaddiedialog_show(actor->marker, 0x17D6, 0xF, actor->position, 0xA2);
            }
            break;
        case 0x17D7:
            if (!chnicecavemen_areItemsComplete(actor)) {
                chnicecavemen_stopCamera(actor);
            }
            chnicecavemen_setState(actor, flag_getValue(actor->actorData[4]) ? 12 : 9);
            break;
        case 0x17D8:
            chnicecavemen_switchCamera(actor, 1, 0x30);
            collectable_spawnItem(0x2D, 1, NULL, 1, NULL);
            break;
        case 0x17FD:
        case 0x1811:
            chnicecavemen_stopCamera(actor);
            chnicecavemen_setState(actor, 12);
            break;
        default:
            sp38 = _subaddiedialog_findDialogOption(actor, dialog, (s32)D_80801810_chnicecavemen, 7);
            sp34 = _subaddiedialog_findDialogOption(actor, dialog, (s32)D_80801848_chnicecavemen, 7);
            sp30 = _subaddiedialog_findDialogOption(actor, dialog, (s32)D_80801880_chnicecavemen, 7);
            sp2C = _subaddiedialog_findDialogOption(actor, dialog, (s32)D_808018B8_chnicecavemen, 4);
            if (_subaddiedialog_entrypoint_10(sp38) || _subaddiedialog_entrypoint_10(sp30)) {
                if (chnicecavemen_isPlayerEligible(actor)) {
                    _subaddiedialog_show(actor->marker, chnicecavemen_getMissingItemDialogue(actor), 0x4E, actor->position, 0xA2);
                } else {
                    func_800C01A8(0x64, 0);
                    func_800C0850();
                    chnicecavemen_stopCamera(actor);
                    chnicecavemen_setState(actor, flag_getValue(actor->actorData[4]) ? 10 : 1);
                }
            } else if (_subaddiedialog_entrypoint_10(sp34)) {
                chnicecavemen_stopCamera(actor);
                chnicecavemen_setState(actor, 9);
            } else if (_subaddiedialog_entrypoint_10(sp2C)) {
                if (!chnicecavemen_areItemsComplete(actor)) {
                    chnicecavemen_stopCamera(actor);
                }
                chnicecavemen_setState(actor, 12);
            } else {
                if (flag_getValue(actor->actorData[4])) {
                    state = flag_getValue(actor->actorData[5]) ? 12 : 10;
                } else {
                    state = flag_getValue(actor->actorData[5]) ? 9 : 1;
                }
                chnicecavemen_stopCamera(actor);
                chnicecavemen_setState(actor, state);
            }
            break;
    }
}

void chnicecavemen_setState(Actor *actor, s32 state) {
    Struct_chnicecavemen *mem = actor_getAdditionalMem(actor, 0);
    s32 podAction;

    switch (state) {
        case 11:
            if (actor_hasStateAnim(actor, 11)) {
                break;
            }
            state = 12;
        case 12:
            chnicecavemen_startCompletionDialogue(actor);
            break;
        case 8:
            podAction = 0;
            switch (actor->unk74_7) {
                case 0x32:
                    podAction = 0x10;
                    break;
                case 0x33:
                    podAction = 0xC;
                    break;
                case 0x34:
                    podAction = 9;
                    break;
            }
            chnicecavemen_switchCamera(actor, podAction, 0x28);
            character_setControlsLocked(character_getActiveIndex(), 1);
            if (_subaddiepalette_startBlend(actor, &mem->palette, 0x7E7, 3.0f)) {
                particleEmitter_spawnFromCommands(actor->position, NULL, 1.0f, 1, (s32 *)D_808018E8_chnicecavemen);
            }
            break;
        case 7:
            break;
    }
    func_80102424(actor, state);
}

int chnicecavemen_areItemsComplete(Actor *actor) {
    if (!collectable_isSpawned(0x2D, 1)) {
        s32 sp1C = flag_countSet(FLAG_16C_UNK, 3) == 3;
        s32 sp18 = flag_countSet(FLAG_324_UNK, 3) == 3;

        return sp1C && sp18;
    }
    return 0;
}

s32 chnicecavemen_startCompletionDialogue(Actor *actor) {
    if (chnicecavemen_areItemsComplete(actor)) {
        func_80102424(actor, 4);
        _subaddiedialog_show(actor->marker, 0x17D8, 0xE, actor->position, 0xA2);
        return 1;
    }
    return 0;
}

void chnicecavemen_playAnimationEffects(Actor *actor) {
    s32 animId = actor_getAnimIndex(actor);
    f32 timer = actor_getAnimTimer(actor);
    s32 snoring = FALSE;
    f32 sp88[3];
    f32 sp7C[3];
    f32 sp70[3];

    switch (animId) {
        case 0x2CD:
            if (actor_isAnimAt(actor, 0.7f)) {
                if (_subaddieskeleton_tryGetReferencePosition(actor->marker, 4, sp88)) {
                    ml_vec3f_copy(sp7C, sp88);
                    ml_translateAngleDist(sp7C, actor->rotation[1], -50.0f);
                    sp7C[1] += 30.0f;
                    func_800BABB8(0, sp88, sp7C, 1.0f, (s32 *)D_80801BC0_chnicecavemen);
                }
                _subaddieaudioquick_playSound(actor, actor->position, (s32 *)D_80801CA0_chnicecavemen);
            }
            snoring = TRUE;
            break;
        case 0x2CF:
            if (_subaddieaudioquick_playAtAnimTimes(actor, actor->position, (u32 *)D_80801CB8_chnicecavemen, (u32 *)D_80801CD0_chnicecavemen)
                && rand_percentChance(0.4f) && _subaddieskeleton_tryGetReferencePosition(actor->marker, 5, sp70)) {
                particleEmitter_spawnFromCommands(sp70, actor->position, 1.0f, 3, (s32 *)D_80801BEC_chnicecavemen);
            }
            snoring = timer > 0.4f;
            break;
        case 0x2CE: {
            Struct_chnicecavemen_times times = D_80801B8C_chnicecavemen;

            _subaddieaudioquick_playAtAnimTimes(actor, actor->position, (u32 *)D_80801C60_chnicecavemen, (u32 *)&times);
            snoring = timer < 0.6f;
            break;
        }
        case 0x2D0:
        case 0x2D1:
        case 0x2D2:
            if (actor_findReachedAnimTime(actor, D_80801D1C_chnicecavemen)) {
                sfxsource_playPooled(4, actor->unk70_0, actor->position, (s32 *)D_80801CEC_chnicecavemen);
            }
            if (actor_isAnimAt(actor, 0.83f)) {
                sfxsource_playPooled(4, actor->unk70_0, actor->position, (s32 *)D_80801CF4_chnicecavemen);
            }
            if (actor_isAnimAt(actor, 0.08f)) {
                sfxsource_playPooled(4, actor->unk70_0, actor->position, (s32 *)D_80801D08_chnicecavemen);
            }
            break;
        case 0x2D6:
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, (u32 *)D_80801D28_chnicecavemen, 0.05f);
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, (u32 *)D_80801D38_chnicecavemen, 0.16f);
            break;
        case 0x2D4:
            _subaddieaudioquick_playAtAnimTimes(actor, actor->position, (u32 *)D_80801D48_chnicecavemen, (u32 *)D_80801D5C_chnicecavemen);
            break;
        case 0x2D3:
            _subaddieaudioquick_playAtAnimTimes(actor, actor->position, (u32 *)D_80801C60_chnicecavemen, (u32 *)D_80801D70_chnicecavemen);
            break;
        case 0x2E2: {
            s32 stepped = FALSE;
            s32 bone;
            f32 sp40[3];
            f32 sp34[3];

            _subaddieaudioquick_playAtAnimTimes(actor, actor->position, (u32 *)D_80801C8C_chnicecavemen, (u32 *)D_80801DA8_chnicecavemen);
            if (_subaddieaudioquick_playAtAnimTime(actor, actor->position, (u32 *)D_80801C78_chnicecavemen, 0.3f)) {
                stepped = TRUE;
                bone = 4;
            }
            if (_subaddieaudioquick_playAtAnimTime(actor, actor->position, (u32 *)D_80801D94_chnicecavemen, 0.84f)) {
                stepped = TRUE;
                bone = 6;
            }
            if (stepped && _subaddieskeleton_tryGetReferencePosition(actor->marker, bone, sp40)) {
                ml_vec3f_copy(sp34, sp40);
                ml_translateAngleDist(sp34, actor->rotation[1] - 30.0f, -20.0f);
                sp34[1] -= 30.0f;
                particleEmitter_spawnFromCommands(sp40, sp34, 1.0f, rand_iBounded(4, 8), (s32 *)D_80801C1C_chnicecavemen);
            }
            break;
        }
        case 0x2E1:
            _subaddieaudioquick_playAtAnimTimes(actor, actor->position, (u32 *)D_80801C8C_chnicecavemen, (u32 *)D_80801DB8_chnicecavemen);
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, (u32 *)D_80801C78_chnicecavemen, 0.3f);
            break;
    }
    _subaddieaudioloop_update(actor, actor->position, snoring, (u32 *)D_80801BA8_chnicecavemen);
}

s32 chnicecavemen_collectHeldItem(Actor *actor) {
    Struct_chnicecavemen *mem = actor_getAdditionalMem(actor, 0);
    f32 position[3];

    _subaddieskeleton_getReferenceOrActorPosition(actor->marker, 4, position);
    if (_subaddieitem_updateInteraction(actor, position, mem)) {
        mem->itemTaken = 1;
        character_setControlStateWithPosition(character_getActiveIndex(), 2, actor->position);
        flag_setValueTrue(actor->actorData[5]);
        return 1;
    }
    return 0;
}

void chnicecavemen_updatePalette(Actor *actor) {
    Struct_chnicecavemen *mem = actor_getAdditionalMem(actor, 0);
    s32 palette;

    if (flag_getValue(actor->actorData[4]) || _glcutDll_isSpecialCutsceneActive()) {
        palette = 0x7E7;
    } else {
        palette = 0x7E6;
    }
    _subaddiepalette_setModelPalette(actor, &mem->palette, palette & 0xFFFF);
}

s32 chnicecavemen_getMissingItemDialogue(Actor *actor) {
    s32 sp24;

    sp24 = character_getActiveIndex();
    if ((s32)actor->actorData[6] == 0) {
        if (rand_percentChance(0.5f)) {
            if (character_getInventByProp(sp24, 0x3CA) > 0) {
                actor->actorData[6] = 0x3CA;
            } else {
                actor->actorData[6] = 0x3CB;
            }
        } else if (character_getInventByProp(sp24, 0x3CB) > 0) {
            actor->actorData[6] = 0x3CB;
        } else {
            actor->actorData[6] = 0x3CA;
        }
    } else if (character_getInventByProp(sp24, actor->actorData[6]) == 0) {
        actor->actorData[6] = (actor->actorData[6] == 0x3CA) ? 0x3CB : 0x3CA;
    }
    return (actor->actorData[6] == 0x3CA) ? 0x17D5 : 0x1803;
}

s32 chnicecavemen_checkDialogue(Actor *actor, subaddiedialog_UnkStruct2 *arg1, subaddiedialog_UnkStruct1 *arg2, s32 arg3, s32 arg4) {
    s32 temp_v0;

    arg1->unkE = (s8) arg4;
    temp_v0 = _subaddiedialog_tryStartDialogSet(actor, actor->position, (s32)arg1, (s32)arg2, arg3);
    if (temp_v0 == 0) {
        return 0;
    }
    if (_subaddiedialog_findDialogOption(actor, temp_v0, (s32)arg2, arg3) != 3) {
        chnicecavemen_startCamera(actor, 2, 0);
    }
    return 1;
}

s32 chnicecavemen_handleCameraEvent(Actor *actor, s32 arg1, s32 arg2) {
    if (_gcdialogcamera_isDialogStateDifferent(arg1, arg2) != 0) {
        if (actor->actorData[0] != 2) {
            chnicecavemen_startCamera(actor, 2, 1);
        }
        return 2;
    }
    return 1;
}

void chnicecavemen_stopCamera(Actor *actor) {
    if (actor->actorData[0] != 0) {
        _capod_entrypoint_3(0);
        actor->actorData[0] = 0;
    }
}

void chnicecavemen_startCamera(Actor *actor, s32 arg1, s32 arg2) {
    switch (actor->actorData[0]) {
        case 0:
            _capod_entrypoint_2(actor->marker, 0x13, 0);
        case 1:
            _capod_entrypoint_8(1);
            actor->actorData[0] = 2;
            _gcdialogcamera_setScaledView(D_808018D8_chnicecavemen, actor->scale);
            _gcdialogcamera_setFocusPosition(actor->position);
            _gcdialogcamera_setFocusRotation(actor->rotation);
            _gcdialogcamera_updatePlayerCamera();
        case 2:
            _capod_entrypoint_7(arg1, arg2);
            break;
    }
}

void chnicecavemen_switchCamera(Actor *actor, s32 arg1, s32 arg2) {
    switch (actor->actorData[0]) {
        case 0:
            _capod_entrypoint_2(actor->marker, 0x13, arg2);
        case 2:
            actor->actorData[0] = 1;
        case 1:
            _capod_entrypoint_6(actor->marker, arg1, arg2);
            break;
    }
}

int chnicecavemen_isPlayerEligible(Actor *actor) {
    s32 character = character_getActiveIndex();

    if (!character_includedInTransformMask(character, 0x201)) {
        return 0;
    }
    if (!player_isCachedWithinHorizontalRange(actor->position, 300)) {
        return 0;
    }
    return character_getInventByProp(character, 0x3CA) > 0 || character_getInventByProp(character, 0x3CB) > 0;
}

void chnicecavemen_actor3A8_init(Actor *actor) {
    switch (actor->unk74_7) {
        case 0x32:
        case 0x33:
            _chfirefx_initFlameData(actor, 1.2f, 50.0f, 0xF, 0xD);
            actor->actorData[4] = actor->unk74_7 + 0x2F2;
            break;
        case 0x34:
            _chfirefx_initFlameData(actor, 1.5f, 100.0f, 0x14, 5);
            actor->actorData[4] = FLAG_326_UNK;
            actor_setScale(actor, 1.0f);
            break;
    }
    if (flag_getValue(actor->actorData[4]) || _glcutDll_isSpecialCutsceneActive()) {
        actor_disableCollision(actor);
        func_80101FDC(actor, 2);
    }
}

s32 chnicecavemen_actor3A8_eventHandler(Actor *actor, ActorEventId event, s32 arg2) {
    if (event == 0x40) {
        ActorMarker *other = *(ActorMarker **)&arg2;

        if (other->unk18_16) {
            event_sendToActorByMarker(other, 0x92, 0);
        }
        actor_disableCollision(actor);
        func_80101FDC(actor, 2);
        flag_setValueTrue(actor->actorData[4]);
        func_800FC6B0(0xE);
        return 1;
    }
    return _chfirefx_actor3AC_eventHandler(actor, event, arg2);
}
