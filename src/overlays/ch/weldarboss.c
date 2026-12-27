#include "common.h"
#include "gameflags.h"
#include "ca/pod.h"
#include "ch/bad/shad.h"
#include "ch/baddiesetup.h"
#include "ch/electricfence.h"
#include "ch/exploder.h"
#include "ch/introtext.h"
#include "core1/1E29B60.h"
#include "core1/1E2F380.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1E97EF0.h"
#include "core2/1E99980.h"
#include "core2/1E9A960.h"
#include "core2/1EA1DA0.h"
#include "core2/1EAD060.h"
#include "core2/1EAF950.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB52C0.h"
#include "core2/1EB5980.h"
#include "core2/1EB5E70.h"
#include "core2/1EBAA10.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ECD070.h"
#include "core2/1ED68A0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDFED0.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE5DF0.h"
#include "core2/1EE92B0.h"
#include "core2/1EEF790.h"
#include "gc/frontend.h"
#include "gl/cutDll.h"
#include "gl/id.h"
#include "pl/camera.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddielink.h"
#include "su/baddieskeleton.h"
#include "su/deflect.h"

typedef struct {
    f32 unk0[3];
    u8 padC[0xC];
    f32 unk18[3];
    u8 pad24[0xC];
    s32 link[2];
    f32 unk38[3];
    f32 unk44[3];
    f32 unk50[3];
    f32 unk5C;
    u8 unk60;
    u8 unk61;
    u8 unk62;
    u8 unk63;
    u8 unk64;
    u8 unk65;
    u8 unk66;
    u8 unk67;
    u8 unk68[6];
    u8 unk6E;
    u8 unk6F;
    u8 unk70;
    s16 unk72;
    s16 unk74;
    s16 unk76;
    s16 unk78;
    u8 unk7A;
    u8 unk7B;
    u8 unk7C;
    u8 unk7D;
    u8 unk7E;
    u8 unk7F;
    f32 unk80;
    s32 unk84;
    f32 unk88[7];
    f32 unkA4;
    f32 unkA8;
    s16 unkAC;
    s16 unkAE;
    u8 unkB0;
    u8 unkB1;
    u8 unkB2;
    f32 unkB4;
} Struct_chweldarboss_mem;

typedef struct {
    s32 link[2];
    f32 unk8;
    s32 light;
} Struct_chweldarboss_childMem;

typedef struct {
    u8 pad0[0x7A];
    u16 unk7A_8 : 8;
    u16 unk7A_6 : 2;
    u16 unk7A_0 : 6;
} Struct_chweldarboss_7A;

s32 _chintrotext_showPending(s32);
void _mlwave_init(void *, f32, f32);
void _mlwave_update(f32 *);
f32 _mlwave_getWaveValue(f32 *, f32, f32);
void _mlwave_setProgress(f32 *, f32);
s32 _mlwave_isCrossing(f32 *, f32);
s32 _subaddiefind_countActorsByPropId(s32);
s32 _subaddielink_findMarker(s32 *);
s32 _subaddiemarker_findPoints(Actor *, s32, s32, f32 *, s32);
s32 character_inClimbingState(s32);
void hud_setItemValue(u32, u32, u32);
int ml_isSphereTouchingSphere(f32 *, f32, f32 *, f32);
void character_setCameraOverrideState(s32, s32);
void character_clearCameraOverrideState(s32);
void character_pushOutOfCylinder(s32, f32 *, f32, f32, f32);
void character_interruptClockworkEgg(void);
s32 character_canInterrupt(s32);
void func_800F796C(s32, s32);
void character_setStateFlag(s32, s32);
s32 actor_isWithinHorizontalRangeOfPlayer(f32 *, s32);
s32 player_findCharacterNotInMask(s32);
f32 ml_vec2f_magnitude_sq(f32 *);
void _chweldarboss_setVertexAlpha();

s32 chweldarboss_actor465_eventHandler();
void chweldarboss_handleDialogEvent();
void chweldarboss_updateAnimationEffects(Actor *);
void chweldarboss_setState(Actor *arg0, s32 arg1);
void chweldarboss_showDialog(Actor *arg0, s32 arg1, s32 arg2);
void chweldarboss_startCamera(Actor *arg0, s32 arg1, s32 arg2);
void chweldarboss_stopCharacterControl(Actor *arg0);
f32 chweldarboss_getMeterValue(Actor *arg0);
void chweldarboss_setWaveState(Actor *arg0);
void chweldarboss_stopCamera(Actor *arg0);
void chweldarboss_startCharacterControl(Actor *arg0);
void chweldarboss_setChildState(Actor *arg0, s32 arg1);
void chweldarboss_pushPlayers(Actor *arg0);
void chweldarboss_pullPlayer(Actor *arg0, s32 player);
s32 chweldarboss_isPlayerInRange(Actor *arg0, s32 id);
void chweldarboss_pushCharacters(Actor *arg0, s32 arg1);
s32 chweldarboss_updateTransition(Actor *arg0);
void chweldarboss_updateCameraTarget(Actor *arg0);
s32 chweldarboss_isPlayerGrounded(s32 arg0);
s32 chweldarboss_electrocutePlayers(Actor *arg0);
void chweldarboss_initChildLight(Actor *arg0);

extern f32 B_80804AE0_chweldarboss[3];

typedef struct {
    f32 v[3];
} Struct_chweldarboss_vec3;

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chweldarboss_Anim;

void chweldarboss_actor465_update(Actor *);
void chweldarboss_actor465_draw(Actor *arg0, GraphicsBuffers *arg1);
void chweldarboss_actor465_free(Actor *arg0);
void chweldarboss_actor465_init(Actor *arg0);
s32 chweldarboss_actor465_eventHandler(Actor *arg0, s32 arg1, s32 arg2);
void chweldarboss_actor468_update(Actor *arg0);
void chweldarboss_actor468_draw(Actor *arg0, GraphicsBuffers *arg1);
void chweldarboss_actor468_init(Actor *arg0);
s32 chweldarboss_actor468_eventHandler(Actor *arg0, s32 arg1, s32 arg2);
void chweldarboss_startWave(Actor *arg0);
s32 chweldarboss_getNextState(Actor *arg0);
void chweldarboss_playImpactSound(Actor *arg0, f32 arg1);
s32 chweldarboss_handleEvent(Actor *arg0, s32 arg1);
void chweldarboss_spawnChildByType(Actor *arg0, s32 arg1);

Struct_chweldarboss_Anim D_808045F0_chweldarboss[52] = {
    { 0.0f, 0, 0 },
    { 3.3f, 0x371, 68 },
    { 3.3f, 0x371, 68 },
    { 3.3f, 0x371, 9 },
    { 1.75f, 0x372, 10 },
    { 4.0f, 0x36F, 9 },
    { 4.0f, 0x36F, 9 },
    { 0.8f, 0x375, 9 },
    { 0.8f, 0x375, 73 },
    { 0.45f, 0x376, 10 },
    { 1.2f, 0x370, 10 },
    { 0.22f, 0x374, 9 },
    { 0.22f, 0x374, 9 },
    { 1.2f, 0x370, 146 },
    { 2.5f, 0x373, 10 },
    { 4.0f, 0x36F, 9 },
    { 3.2f, 0x3E7, 10 },
    { 4.0f, 0x36F, 9 },
    { 0.8f, 0x375, 73 },
    { 0.45f, 0x376, 10 },
    { 4.0f, 0x36F, 9 },
    { 1.2f, 0x370, 10 },
    { 0.22f, 0x374, 9 },
    { 0.22f, 0x374, 9 },
    { 1.2f, 0x370, 146 },
    { 2.5f, 0x373, 10 },
    { 3.2f, 0x3E7, 10 },
    { 4.0f, 0x36F, 9 },
    { 0.75f, 0x3E5, 74 },
    { 0.75f, 0x3E5, 2 },
    { 0.75f, 0x3E5, 2 },
    { 0.75f, 0x3E6, 74 },
    { 0.8f, 0x375, 9 },
    { 0.75f, 0x3E5, 74 },
    { 0.75f, 0x3E5, 2 },
    { 0.75f, 0x3E5, 2 },
    { 0.75f, 0x3E6, 74 },
    { 1.2f, 0x370, 10 },
    { 0.22f, 0x374, 9 },
    { 0.22f, 0x374, 9 },
    { 1.2f, 0x370, 146 },
    { 2.5f, 0x373, 10 },
    { 3.2f, 0x3E7, 10 },
    { 4.0f, 0x36F, 9 },
    { 4.0f, 0x36F, 9 },
    { 4.0f, 0x36F, 9 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 4.0f, 0x36F, 9 },
    { 4.0f, 0x36F, 9 },
};

Struct_chweldarboss_Anim D_80804790_chweldarboss[5] = {
    { 0.0f, 0, 0 },
    { 0.16f, 0x37A, 1 },
    { 0.16f, 0x37A, 1 },
    { 0.16f, 0x37A, 1 },
    { 0.16f, 0x37A, 1 },
};

u32 D_808047B8_chweldarboss[3] = { 0x0013041D, 0x000D00C0, 0x00D90000 };

ActorData D_808047C4_chweldarboss = {
    /*0x0*/ 0x2F8,
    /*0x2*/ 0x465,
    /*0x4*/ 0x817,
    /*0x6*/ 1,
    /*0x8*/ D_808045F0_chweldarboss,
    /*0xC*/ chweldarboss_actor465_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chweldarboss_actor465_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x568,
    /*0x28*/ chweldarboss_actor465_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0xB8,
    /*0x32*/ 0,
    /*0x34*/ chweldarboss_actor465_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8201,
    /*0x3E*/ 0x480,
    /*0x40*/ chweldarboss_actor465_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_8080480C_chweldarboss = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x468,
    /*0x4*/ 0x86B,
    /*0x6*/ 1,
    /*0x8*/ D_80804790_chweldarboss,
    /*0xC*/ chweldarboss_actor468_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chweldarboss_actor468_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x400,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0x10,
    /*0x32*/ 0,
    /*0x34*/ chweldarboss_actor468_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chweldarboss_actor468_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80804854_chweldarboss[4] = { 0x0013061C, 0x0018000D, 0x00F3010C, 0x00020000 };
s32 D_80804864_chweldarboss[4] = { 0x00130612, 0x0018000A, 0x00C00002, 0x00000000 };
s32 D_80804874_chweldarboss[3] = { 0x00130413, 0x00180002, 0x00000000 };

s32 D_80804880_chweldarboss[13] = {
    0x001D078F, 0x00150019, 0x00660016, 0x12000032, 0x0002001E, 0x001E001E, 0x00180000, 0x00000F00,
    0x0F000022, 0x01000100, 0x04000400, 0x002B0100, 0x01000000,
};

s32 D_808048B4_chweldarboss[14] = {
    0x001D09DD, 0x002B0800, 0x0A000022, 0x04000500, 0x08800A00, 0x00150000, 0x00660019, 0x00000007,
    0x002D0064, 0x00C80020, 0xC0C0C080, 0x000B003C, 0x007800B4, 0xFF4C0000,
};

Struct_chweldarboss_vec3 D_808048EC_chweldarboss = { { -1800.0f, 1200.0f, -2200.0f } };
s32 D_808048F8_chweldarboss[4] = { 0x001304FE, 0x00180002, 0x000A008C, 0x00000000 };
s32 D_80804908_chweldarboss[4] = { 0x00130606, 0x000A0133, 0x00163E80, 0x00020000 };
u32 D_80804918_chweldarboss[4] = { 0x001304A4, 0x000D00AE, 0x00B80002, 0x00000000 };

s32 D_80804928_chweldarboss[18] = {
    0x001D09E2, 0x00160200, 0x00050000, 0x00040099, 0x00070004, 0x00150000, 0x00CC002B, 0x01800200,
    0x0022004C, 0x00590026, 0x0033002D, 0x00FA0190, 0x000AFF9C, 0x000AFF9C, 0x0064000A, 0x0064001B,
    0xF9C0FB50, 0x00000000,
};

u32 D_80804970_chweldarboss[4] = { 0x00130609, 0x000D00F3, 0x010C0002, 0x00000000 };
u32 D_80804980_chweldarboss[4] = { 0x0013060A, 0x000D00F3, 0x010C0002, 0x00000000 };
u32 D_80804990_chweldarboss[5] = { 0x00130608, 0x000D00F3, 0x010C0002, 0x00166D60, 0x00000000 };
u32 D_808049A4_chweldarboss[4] = { 0x00130607, 0x000D00F3, 0x010C0002, 0x00180000 };

s32 D_808049B4_chweldarboss[10] = {
    0x001D09DD, 0x00168000, 0x002D0258, 0x03200113, 0x002200F3, 0x010C0040, 0x00590015, 0x00260099,
    0x002B004C, 0x00660000,
};

s32 D_808049DC_chweldarboss[4] = { 0x0013060B, 0x000D00F3, 0x010C0002, 0x00180000 };
u32 D_808049EC_chweldarboss[4] = { 0x001304A0, 0x000D0099, 0x00A60002, 0x00000000 };
s32 D_808049FC_chweldarboss[5] = { 0x001304A0, 0x000D0099, 0x00A60016, 0x6D600002, 0x00000000 };

s32 D_80804A10_chweldarboss[15] = {
    0x001D09DD, 0x002B0180, 0x02000022, 0x01800200, 0x03800400, 0x00150000, 0x00990027, 0xFF9CFF9C,
    0x00640064, 0x00190000, 0x0007002D, 0x00FA015E, 0x0020C0C0, 0xC0C0011A, 0x00000000,
};

Vec2f D_80804A4C_chweldarboss[3] = {
    { 0.2f, 0.0f },
    { 0.4f, 1.0f },
    { 0.65f, 0.0f },
};

Vec2f D_80804A64_chweldarboss[3] = {
    { 0.0f, 0.0f },
    { 0.4f, 1.0f },
    { 0.75f, 0.0f },
};

Vec2f D_80804A7C_chweldarboss[3] = {
    { 0.0f, 1.0f },
    { 0.4f, 0.0f },
    { 0.75f, 1.0f },
};

s32 D_80804A94_chweldarboss[4] = { 0x0013049C, 0x0018000D, 0x00660080, 0x00020000 };
s32 D_80804AA4_chweldarboss[4] = { 0x0013061C, 0x0018000D, 0x00F3010C, 0x00020000 };
s32 D_80804AB4_chweldarboss[2] = { 0x001304A9, 0x00020000 };
u32 D_80804ABC_chweldarboss[3] = { 128, 192, 255 };
u32 D_80804AC8_chweldarboss[3] = { 255, 255, 255 };

ActorData *chweldarboss_actor465_getActorData(void) {
    return &D_808047C4_chweldarboss;
}

ActorData *chweldarboss_actor468_getActorData(void) {
    return &D_8080480C_chweldarboss;
}

void chweldarboss_actor465_init(Actor *arg0) {
    Struct_chweldarboss_mem *mem;
    s32 index;
    s32 i;
    s32 temp;

    mem = actor_getAdditionalMem(arg0, 0);
    if (_glcutDll_isCutsceneActive(0x8A)) {
        actor_mark_delete(arg0);
        return;
    }
    if (!_glcutDll_isSpecialCutsceneActive()) {
        if (flag_getValue(FLAG_18C_UNK)) {
            _chintrotext_showPending(1);
            actor_mark_delete(arg0);
            return;
        }
        if (flag_getValue(FLAG_174_RETRY_BOSS_WELDAR)) {
            temp = character_getActiveIndex();
            if (func_800F6438(temp) && !character_includedInTransformMask(temp, 1)) {
                actor_mark_delete(arg0);
                return;
            }
        }
    }
    _subaddiemarker_findPoints(arg0, 0x154, 0x32, mem->unk0, 1);
    _subaddiemarker_findPoints(arg0, 0x154, 0x33, mem->unk18, 1);
    arg0->rotation[1] = func_80102D78(arg0, mem->unk0);
    ml_vec3f_copy(mem->unk38, arg0->position);
    _subaddielink_init(mem->link);
    func_80108B04(arg0, 0);
    actor_setFlags(arg0, 0x40);
    mem->unkAC = 1;
    mapModel_setAppendageVisibility(3, 0);
    for (i = 0; i < 6; i++) {
        mem->unk68[i] = TRUE;
    }
    mem->unk6F = 6;
    mem->unk76 = -1;
    mem->unk78 = -1;
    mem->unkB4 = 0.25f;
    index = character_getActiveIndex();
    if (_glcutDll_isSpecialCutsceneActive()) {
        ml_vec3f_copy(arg0->position, mem->unk0);
        func_80102424(arg0, 0x33);
        ((Struct_chweldarboss_7A *)arg0)->unk7A_6 = 1;
    } else if (flag_getValue(FLAG_174_RETRY_BOSS_WELDAR)) {
        ml_vec3f_copy(arg0->position, mem->unk0);
        character_applySwapControlState(index, 1);
        character_warpToPosition(index, mem->unk18);
        character_resetDrone(index);
        _plcamera_resetBehindCharacter(index);
        chweldarboss_setState(arg0, 6);
        chweldarboss_showDialog(arg0, 0x1356, 0xF);
        chweldarboss_startCamera(arg0, 0x11, 0x30);
        mem->unk61 = TRUE;
        ((Struct_chweldarboss_7A *)arg0)->unk7A_6 = 1;
    } else if (game_isReplayMinigame()) {
        chweldarboss_setState(arg0, 2);
    } else {
        _chintrotext_showPending(1);
        arg0->unk64_16 = FALSE;
    }
}

void chweldarboss_actor465_free(Actor *arg0) {
    Struct_chweldarboss_mem *temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    temp_v0->unkB0 = _subaddieaudioloop_freeSource(temp_v0->unkB0);
    temp_v0->unkB1 = _subaddieaudioloop_freeSource(temp_v0->unkB1);
    temp_v0->unkB2 = _subaddieaudioloop_freeSource(temp_v0->unkB2);
}

s32 chweldarboss_findCharacter(Actor *arg0);
void chweldarboss_updateHud(Actor *arg0);
f32 chweldarboss_getAnimationValue(Actor *arg0, s32 arg1);
s32 chweldarboss_getNextState(Actor *arg0);
void chweldarboss_updateAttack(Actor *arg0, s32 arg1, s32 arg2);
void chweldarboss_updateTurn(Actor *arg0, s32 arg1);
void chweldarboss_warpPlayer(Actor *arg0);
void chweldarboss_lockCharacter(Actor *arg0, f32 *arg1);
void chweldarboss_spawnBurst(Actor *arg0);
void chweldarboss_unlockCharacter(Actor *arg0);
void chweldarboss_updateLoopSound(Actor *arg0);
void chweldarboss_updateShadow(Actor *arg0);
void chweldarboss_updateChildStateAndSound(Actor *arg0);
void chweldarboss_updateWave(Actor *actor);
void chweldarboss_updateChildAnimation(Actor *arg0);

void chweldarboss_actor465_update(Actor *arg0) {
    Struct_chweldarboss_mem *mem;
    s32 sp90;
    f32 sp84[3];

    mem = actor_getAdditionalMem(arg0, 0);
    sp90 = FALSE;
    mem->unk78 = chweldarboss_findCharacter(arg0);
    chweldarboss_updateHud(arg0);
    character_getCoords(mem->unk78, sp84);
    switch (arg0->unk70_10) {
        case 1:
            if (actor_isWithinHorizontalRangeOfPlayer(arg0->position, 0x1B58) && chweldarboss_isPlayerGrounded(character_getActiveIndex()) &&
                character_includedInTransformMask(character_getActiveIndex(), 1)) {
                chweldarboss_setState(arg0, 2);
            }
            break;
        case 2:
            if (!mem->unk70) {
                mem->unk70 = TRUE;
                event_sendToActorsOfType(0x431, 8, 0);
            }
            break;
        case 3: {
            f32 speed = chweldarboss_getAnimationValue(arg0, 0) * 500.0f;

            ml_translateAngleDist(arg0->position, arg0->rotation[1], time_getDelta() * speed);
            if (timer_reachedZero(&mem->unkB4)) {
                chweldarboss_showDialog(arg0, 0x1366, 0x44);
            }
            if (ml_vec3f_within_horizontal_distance(arg0->position, 200.0f, mem->unk0)) {
                chweldarboss_setState(arg0, 4);
            }
            break;
        }
        case 4:
            if (actor_isAnimStopped(arg0)) {
                chweldarboss_setState(arg0, 5);
            }
            break;
        case 5:
            if (!flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTROTEXT)) {
                chweldarboss_showDialog(arg0, 0x1355, 6);
                chweldarboss_setState(arg0, 6);
            }
            break;
        case 7: {
            s32 near = ml_vec3f_within_horizontal_distance(arg0->position, 200.0f, B_80804AE0_chweldarboss);
            f32 dt;
            f32 speed;
            f32 turn;

            chweldarboss_pushCharacters(arg0, 0);
            if (!near) {
                dt = time_getDelta();
                speed = chweldarboss_getAnimationValue(arg0, 1) * 700.0f;
                turn = chweldarboss_getAnimationValue(arg0, 2) * 100.0f;
                arg0->unk54 = func_80102D78(arg0, B_80804AE0_chweldarboss);
                actor_turnToIdealYaw(arg0, turn * dt);
                ml_translateAngleDist(arg0->position, arg0->rotation[1], speed * dt);
            } else if (actor_isAnimAt(arg0, 0.999f)) {
                chweldarboss_setState(arg0, 8);
                mem->unk63 = chweldarboss_getNextState(arg0);
            }
            break;
        }
        case 8: {
            f32 dt = time_getDelta();
            f32 turn = chweldarboss_getAnimationValue(arg0, 2) * 100.0f;

            arg0->unk54 = player_getCharacterYawFromActor(arg0, mem->unk78);
            actor_turnToIdealYaw(arg0, turn * dt);
            chweldarboss_pushCharacters(arg0, 0);
            if (actor_isNearIdealYaw(arg0, 10.0f) && actor_isAnimAt(arg0, 0.999f)) {
                chweldarboss_setState(arg0, 9);
            }
            break;
        }
        case 9:
            chweldarboss_pushCharacters(arg0, 0);
            if (actor_isAnimAt(arg0, 0.3f)) {
                func_80108B04(arg0, 1);
            }
            if (actor_isAnimStopped(arg0)) {
                if (--mem->unk63 == 0) {
                    chweldarboss_setState(arg0, 0xA);
                } else {
                    chweldarboss_setState(arg0, 8);
                }
            }
            break;
        case 10:
            chweldarboss_pushPlayers(arg0);
            if (actor_isAnimStopped(arg0)) {
                chweldarboss_setState(arg0, 0xB);
            }
            break;
        case 11:
            chweldarboss_updateAttack(arg0, 0x10, 0xC);
            break;
        case 12:
            chweldarboss_updateTurn(arg0, 0xD);
            break;
        case 13:
            chweldarboss_pushCharacters(arg0, 0);
            if (actor_isAnimStopped(arg0)) {
                chweldarboss_setState(arg0, 8);
                mem->unk63 = chweldarboss_getNextState(arg0);
            }
            break;
        case 14:
            if (actor_isAnimStopped(arg0)) {
                if (!mem->unk7C) {
                    mem->unk7C = TRUE;
                    chweldarboss_startCamera(arg0, 0x22, 0x30);
                    chweldarboss_showDialog(arg0, 0x1359, 6);
                    chweldarboss_setState(arg0, 0xF);
                } else {
                    chweldarboss_stopCamera(arg0);
                    chweldarboss_setState(arg0, 0x12);
                    mem->unk63 = 3;
                }
            }
            break;
        case 16:
            chweldarboss_warpPlayer(arg0);
            if (actor_isAnimStopped(arg0)) {
                chweldarboss_setState(arg0, 0x11);
            }
            break;
        case 17:
            if (timer_reachedZero(&arg0->unk58)) {
                character_setControlState(mem->unk76, 0);
                chweldarboss_stopCamera(arg0);
                chweldarboss_setState(arg0, 8);
                mem->unk63 = chweldarboss_getNextState(arg0);
                mem->unk76 = -1;
            }
            break;
        case 18: {
            f32 dt = time_getDelta();
            f32 turn = chweldarboss_getAnimationValue(arg0, 2) * 100.0f;

            arg0->unk54 = player_getCharacterYawFromActor(arg0, mem->unk78);
            actor_turnToIdealYaw(arg0, turn * dt);
            chweldarboss_pushCharacters(arg0, 0);
            if (actor_isNearIdealYaw(arg0, 10.0f) && actor_isAnimAt(arg0, 0.999f)) {
                chweldarboss_setState(arg0, 0x13);
            }
            break;
        }
        case 19:
            if (actor_isAnimAt(arg0, 0.3f)) {
                _subaddieaudioquick_playSound(arg0, mem->unk44, D_80804854_chweldarboss);
                func_80108B04(arg0, 2);
                mem->unk63--;
            }
            chweldarboss_pushCharacters(arg0, 0);
            if (actor_isAnimStopped(arg0)) {
                if (mem->unk63 == 0) {
                    chweldarboss_setState(arg0, 0x14);
                } else {
                    chweldarboss_setState(arg0, 0x12);
                }
            }
            break;
        case 20: {
            s32 count = 0;

            count += _subaddiefind_countActorsByPropId(0x440) + _subaddiefind_countActorsByPropId(0x43E) + _subaddiefind_countActorsByPropId(0x43F);

            chweldarboss_pushCharacters(arg0, 0);
            if (count == 0) {
                chweldarboss_setState(arg0, 0x15);
            }
            break;
        }
        case 21:
            chweldarboss_pushPlayers(arg0);
            if (actor_isAnimStopped(arg0)) {
                chweldarboss_setState(arg0, 0x16);
            }
            break;
        case 22:
            chweldarboss_updateAttack(arg0, 0x1A, 0x17);
            break;
        case 23:
            chweldarboss_updateTurn(arg0, 0x18);
            break;
        case 24:
            chweldarboss_pushCharacters(arg0, 0);
            if (actor_isAnimStopped(arg0)) {
                chweldarboss_setState(arg0, 0x12);
                mem->unk63 = 3;
            }
            break;
        case 25:
            if (actor_isAnimStopped(arg0)) {
                chweldarboss_setState(arg0, 0x1C);
            }
            break;
        case 26:
            chweldarboss_warpPlayer(arg0);
            if (actor_isAnimStopped(arg0)) {
                chweldarboss_setState(arg0, 0x1B);
            }
            break;
        case 27:
            if (timer_reachedZero(&arg0->unk58)) {
                character_setControlState(mem->unk76, 0);
                chweldarboss_stopCamera(arg0);
                chweldarboss_setState(arg0, 0x12);
                mem->unk63 = 3;
                mem->unk76 = -1;
            }
            break;
        case 28:
            chweldarboss_pushCharacters(arg0, 0);
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_808047B8_chweldarboss, 0.15f);
            if (actor_isAnimAt(arg0, 0.85f)) {
                chweldarboss_setState(arg0, 0x1D);
                mem->unk5C = 3000.0f;
            }
            break;
        case 29: {
            f32 yaw;

            mem->unk5C -= time_getDelta() * 1000.0f;
            arg0->position[1] += time_getDelta() * mem->unk5C;
            if (!mem->unk74 && arg0->position[1] > 2750.0f) {
                if (ml_vec2f_magnitude_sq(sp84) > 360000.0f) {
                    yaw = ml_getYawBetween(sp84, B_80804AE0_chweldarboss);
                    arg0->position[0] = sp84[0];
                    arg0->position[2] = sp84[2];
                    ml_translateAngleDist(arg0->position, yaw, 600.0f);
                }
                mem->unk74 = 1;
                chweldarboss_stopCamera(arg0);
            }
            if (mem->unk74 && ml_get_dist_sq_horiz_vec3f(sp84, arg0->position) > 2500.0f) {
                ml_translateAngleDist(arg0->position, func_80102D78(arg0, sp84), time_getDelta() * 600.0f);
            }
            if (mem->unk5C < 0.0f) {
                chweldarboss_setState(arg0, 0x1E);
                actor_disableCollision(arg0);
            }
            break;
        }
        case 30:
            mem->unk5C -= time_getDelta() * 1000.0f;
            arg0->position[1] += time_getDelta() * mem->unk5C;
            if (arg0->position[1] > 1500.0f && ml_get_dist_sq_horiz_vec3f(sp84, arg0->position) > 2500.0f) {
                ml_translateAngleDist(arg0->position, func_80102D78(arg0, sp84), time_getDelta() * 600.0f);
            }
            chweldarboss_lockCharacter(arg0, sp84);
            if (arg0->position[1] < 0.0f) {
                arg0->position[1] = 0.0f;
                chweldarboss_spawnBurst(arg0);
                chweldarboss_unlockCharacter(arg0);
                chweldarboss_setState(arg0, 0x1F);
                actor_enableCollision(arg0);
            }
            break;
        case 31:
            if (actor_isAnimStopped(arg0)) {
                chweldarboss_setState(arg0, 0x20);
                arg0->unk58 = 10.0f;
            }
            break;
        case 32: {
            f32 dt = time_getDelta();
            f32 speed = chweldarboss_getAnimationValue(arg0, 1) * 1400.0f;
            f32 turn = chweldarboss_getAnimationValue(arg0, 2) * 160.0f;

            arg0->unk54 = player_getCharacterYawFromActor(arg0, mem->unk78);
            actor_turnToIdealYaw(arg0, turn * dt);
            ml_translateAngleDist(arg0->position, arg0->rotation[1], speed * dt);
            arg0->position[0] = ml_clamp_f(arg0->position[0], -2000.0f, 2000.0f);
            arg0->position[2] = ml_clamp_f(arg0->position[2], -2000.0f, 2000.0f);
            sp90 = TRUE;
            chweldarboss_pushCharacters(arg0, 0);
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                chweldarboss_setState(arg0, 0x21);
            }
            break;
        }
        case 33:
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_808047B8_chweldarboss, 0.15f);
            chweldarboss_pushCharacters(arg0, 0);
            if (actor_isAnimAt(arg0, 0.85f)) {
                chweldarboss_setState(arg0, 0x22);
                mem->unk5C = 3000.0f;
            }
            break;
        case 34:
            mem->unk5C -= time_getDelta() * 1000.0f;
            arg0->position[1] += time_getDelta() * mem->unk5C;
            if (ml_get_dist_sq_horiz_vec3f(B_80804AE0_chweldarboss, arg0->position) > 2500.0f) {
                ml_translateAngleDist(arg0->position, func_80102D78(arg0, B_80804AE0_chweldarboss), time_getDelta() * 600.0f);
            }
            if (mem->unk5C < 0.0f) {
                chweldarboss_setState(arg0, 0x23);
                actor_disableCollision(arg0);
            }
            break;
        case 35:
            mem->unk5C -= time_getDelta() * 1000.0f;
            arg0->position[1] += time_getDelta() * mem->unk5C;
            if (!mem->unk74 && arg0->position[1] < 3000.0f) {
                _subaddieaudioquick_playSound(arg0, mem->unk44, D_80804864_chweldarboss);
                mem->unk74 = 1;
                chweldarboss_startCamera(arg0, 0x3C, 0x30);
            }
            if (arg0->position[1] > 1500.0f && ml_get_dist_sq_horiz_vec3f(B_80804AE0_chweldarboss, arg0->position) > 2500.0f) {
                ml_translateAngleDist(arg0->position, func_80102D78(arg0, B_80804AE0_chweldarboss), time_getDelta() * 600.0f);
            }
            chweldarboss_lockCharacter(arg0, sp84);
            if (arg0->position[1] < 0.0f) {
                arg0->position[1] = 0.0f;
                chweldarboss_spawnBurst(arg0);
                chweldarboss_unlockCharacter(arg0);
                chweldarboss_setState(arg0, 0x24);
                actor_enableCollision(arg0);
            }
            break;
        case 36:
            if (actor_isAnimStopped(arg0)) {
                chweldarboss_stopCamera(arg0);
                chweldarboss_setState(arg0, 0x25);
            }
            break;
        case 37:
            chweldarboss_pushPlayers(arg0);
            if (actor_isAnimStopped(arg0)) {
                chweldarboss_setState(arg0, 0x26);
            }
            break;
        case 38:
            chweldarboss_updateAttack(arg0, 0x2A, 0x27);
            break;
        case 39:
            chweldarboss_updateTurn(arg0, 0x28);
            break;
        case 40:
            chweldarboss_pushCharacters(arg0, 0);
            if (actor_isAnimStopped(arg0)) {
                chweldarboss_setState(arg0, 0x1C);
            }
            break;
        case 41:
            if (actor_isAnimStopped(arg0)) {
                if (!mem->unk62) {
                    chweldarboss_setState(arg0, 0x2C);
                } else {
                    mem->unk67 = TRUE;
                    chweldarboss_setState(arg0, 0x2D);
                }
            }
            break;
        case 42:
            chweldarboss_warpPlayer(arg0);
            if (actor_isAnimStopped(arg0)) {
                chweldarboss_setState(arg0, 0x2B);
            }
            break;
        case 43:
            if (timer_reachedZero(&arg0->unk58)) {
                character_setControlState(mem->unk76, 0);
                chweldarboss_setState(arg0, 0x1C);
                mem->unk76 = -1;
            }
            break;
        case 45:
            chweldarboss_updateLoopSound(arg0);
            break;
        case 46:
            if (timer_reachedZero(&arg0->unk58)) {
                f32 sp40[3];

                ml_vec3f_copy(sp40, arg0->position);
                sp40[1] += 300.0f;
                mem->unk6E = FALSE;
                _chbaddiesetup_addCallbackWithFiveArgs((s32)_spawnQueue_bundleWithYaw_f32, 5, *(s32 *)&sp40[0], *(s32 *)&sp40[1], *(s32 *)&sp40[2],
                                            *(s32 *)&arg0->rotation[1]);
                particleEmitter_spawnFromCommands(sp40, sp40, 3.0f, 1, D_80804880_chweldarboss);
                particleEmitter_spawnFromCommands(sp40, sp40, 1.0f, 6, D_808048B4_chweldarboss);
                _chexploder_queueModelAtPosition(arg0, 0x86F, arg0->position, arg0->rotation[1], arg0->scale, 3);
                _subaddieaudioquick_playSound(arg0, arg0->position, D_80804874_chweldarboss);
            }
            chweldarboss_updateLoopSound(arg0);
            break;
        case 47:
            if (timer_reachedZero(&arg0->unk58)) {
                flag_setValueTrue(FLAG_18C_UNK);
                event_sendToActorsOfType(0x345, 5, 0);
            }
            break;
        case 48:
            if (timer_reachedZero(&arg0->unk58)) {
                chweldarboss_setState(arg0, 0x31);
            }
            break;
    }
    chweldarboss_updateShadow(arg0);
    chweldarboss_updateChildStateAndSound(arg0);
    chweldarboss_updateAnimationEffects(arg0);
    chweldarboss_updateWave(arg0);
    chweldarboss_updateChildAnimation(arg0);
    chweldarboss_updateCameraTarget(arg0);
    if (sp90) {
        _sudeflect_updateCylinderCollisions(arg0->position, 600.0f, 0.0f, 600.0f, 4);
    }
}

s32 _sueggmisc_isEggActor(ActorMarker *);
void _chexploder_setBounceRange(s32, f32, f32);

s32 chweldarboss_actor465_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_chweldarboss_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0x2E:
            chweldarboss_handleDialogEvent(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            break;
        case 0xB:
            return chweldarboss_handleEvent(arg0, arg2);
        case 0x3D:
            chweldarboss_spawnChildByType(arg0, arg2);
            break;
        case 0x3F: {
            ActorMarker *marker = *(ActorMarker **)&arg2;

            if (marker->unk24_22 == 0) {
                switch (arg0->unk70_10) {
                    case 32:
                        chweldarboss_setState(arg0, 0x21);
                        /* fallthrough */
                    default:
                        character_tryActorDamageInterrupt(marker->unk18_5, 7, arg0->marker);
                        break;
                    case 11:
                    case 12:
                    case 16:
                    case 22:
                    case 23:
                    case 26:
                    case 38:
                    case 39:
                    case 42:
                        break;
                }
            }
            break;
        }
        case 0x40: {
            ActorMarker *marker = *(ActorMarker **)&arg2;

            if (chweldarboss_updateTransition(arg0) && _sueggmisc_isEggActor(marker)) {
                event_sendToActorByMarker(marker, 0x2C, 0);
            }
            break;
        }
        case 0x90: {
            s32 pad;
            Actor *exploder = actorList_getFromMarker(event_getPointerArg());

            switch (arg2) {
                case 0x86E:
                    _chexploder_setParticleEffect((s32)exploder, 2, 1.0f);
                    _chexploder_setImpactSoundPreset((s32)exploder, 1);
                    break;
                case 0x86F:
                    arg0->unk64_16 = FALSE;
                    _chexploder_setVelocityRange(exploder, 1000.0f, 1200.0f);
                    break;
                case 0x870:
                    _chexploder_setVelocityRange(exploder, 3000.0f, 3000.0f);
                    _chexploder_setBounceRange((s32)exploder, 450.0f, 450.0f);
                    _chexploder_setAppendageVisibility(exploder, 1, 1);
                    _chexploder_setAppendageVisibility(exploder, 2, 1);
                    _chexploder_setImpactSoundPreset((s32)exploder, 0xB);
                    _chexploder_setBounceRange((s32)exploder, 320.0f, 320.0f);
                    break;
            }
            break;
        }
        case 0x8D: {
            Actor *exploder = actorList_getFromMarker(event_getPointerArg());
            f32 sp44[3];
            f32 yaw;
            Struct_chweldarboss_vec3 sp34;
            f32 sp2C[2];
            f32 sp20[3];

            switch (arg2) {
                case 0x86E:
                    yaw = ml_getYawBetween(arg0->position, exploder->position);
                    ml_vec3f_copy(sp44, exploder->position);
                    ml_translateAngleDist(sp44, yaw, -200.0f);
                    event_setVector(sp44);
                    mem->unk68[mem->unk66] = FALSE;
                    mem->unk66++;
                    break;
                case 0x870:
                    sp34 = D_808048EC_chweldarboss;
                    ml_getAnglesBetween(exploder->position, sp34.v, sp2C);
                    ml_vec3f_copy(sp20, exploder->position);
                    ml_translateAngleDist_3D(sp20, -sp2C[0], sp2C[1], -500.0f);
                    sp20[1] -= 200.0f;
                    event_setVector(sp20);
                    break;
                default:
                    return 0;
            }
            break;
        }
        case 7:
            chweldarboss_setState(arg0, 0x30);
            break;
        case 0x95:
            _subaddielink_findMarker(mem->link);
            if (mem->unk61) {
                func_800FDC28(1);
                mem->unk61 = FALSE;
            }
            break;
        case 0x96:
            if (!game_isReplayMinigame()) {
                return 0;
            }
            chweldarboss_showDialog(arg0, 0xCEB, 0x4E);
            break;
        case 0x9F:
            func_800FDC28(0);
            chweldarboss_setWaveState(arg0);
            chweldarboss_setState(arg0, 0x32);
            chweldarboss_stopCamera(arg0);
            break;
        default:
            return 0;
    }
    return 1;
}

void chweldarboss_actor465_draw(Actor *arg0, GraphicsBuffers *arg1) {
    Struct_chweldarboss_mem *mem;
    s32 i;
    f32 sp4C[3];
    Actor *link;
    f32 sp3C[3];
    u8 temp;

    mem = actor_getAdditionalMem(arg0, 0);
    temp = asset_getModelVariant(arg0->marker->unk14);
    if (temp) {
        modelRender_setTextureOffset(temp, 0, mem->unk84);
    }
    for (i = 0; i < 6; i++) {
        modelRender_setAppendageVisibility(i + 3, mem->unk68[i]);
    }
    if (mem->unk6E) {
        ml_vec3f_copy(sp4C, arg0->position);
        _subaddieDll_offsetActorVerticalBounds(arg0, 0xF);
    }
    func_80101870(arg0, arg1);
    if (mem->unk6E) {
        ml_vec3f_copy(arg0->position, sp4C);
    }
    if (arg0->unk7C_12) {
        link = (Actor *)_subaddielink_getActor(mem->link);
        _subaddieskeleton_tryGetReferencePosition(arg0->marker, 5, mem->unk44);
        _subaddieskeleton_tryGetReferencePosition(arg0->marker, 6, mem->unk50);
        if (link) {
            ml_vec3f_copy(link->position, mem->unk44);
            ml_getAnglesBetween(mem->unk44, mem->unk50, sp3C);
            link->rotation[0] = 90.0f - sp3C[0];
            link->rotation[1] = sp3C[1];
        }
    }
}

void chweldarboss_setState(Actor *arg0, s32 arg1) {
    Struct_chweldarboss_mem *mem;
    s32 sp38;
    f32 sp2C[3];

    mem = actor_getAdditionalMem(arg0, 0);
    sp38 = FALSE;
    func_80102424(arg0, arg1);
    chweldarboss_stopCharacterControl(arg0);
    switch (arg1) {
        case 2:
            chweldarboss_startCamera(arg0, 0x1D, 0x30);
            mem->unk70 = FALSE;
            break;
        case 3:
            arg0->unk64_16 = TRUE;
            mem->unkB4 = 4.0f;
            mapModel_setAppendageVisibility(1, 1);
            func_800FDC28(1);
            chweldarboss_startCamera(arg0, 0, 0x30);
            event_sendToActorsOfType(0x341, 7, 0);
            break;
        case 4:
            ((Struct_chweldarboss_7A *)arg0)->unk7A_6 = 1;
            event_sendToActorsOfType(0x341, 8, 0);
            chweldarboss_startCamera(arg0, 0xB, 0x30);
            break;
        case 5:
            _chintrotext_queueText(0x18B9, 6, 1, 0);
            break;
        case 8:
            sp38 = TRUE;
            if (!mem->unk7A) {
                mem->unk7A = TRUE;
                chweldarboss_showDialog(arg0, 0x1357, 0x44);
            }
            break;
        case 7:
        case 9:
        case 13:
        case 19:
        case 21:
        case 24:
        case 37:
        case 40:
            sp38 = TRUE;
            break;
        case 12:
        case 23:
        case 39:
            sp38 = TRUE;
            arg0->unk58 = chweldarboss_getMeterValue(arg0);
            mem->unkB2 = _subaddieaudioloop_freeSource(mem->unkB2);
            break;
        case 10:
            sp38 = TRUE;
            if (!mem->unk7B) {
                mem->unk7B = TRUE;
                chweldarboss_showDialog(arg0, 0x1358, 0x44);
            }
            break;
        case 14:
        case 25:
        case 41:
            chweldarboss_startCamera(arg0, 0x1B, 0x438);
            break;
        case 11:
        case 22:
        case 38:
            sp38 = TRUE;
            arg0->unk58 = 8.0f;
            break;
        case 16:
        case 26:
        case 42:
            mem->unkB2 = _subaddieaudioloop_freeSource(mem->unkB2);
            character_setControlState(mem->unk76, 2);
            character_setStateFlag(mem->unk76, 0);
            character_interruptClockworkEgg();
            mem->unk60 = TRUE;
            chweldarboss_startCamera(arg0, 0x19, 0x428);
            break;
        case 17:
        case 27:
        case 43:
            arg0->unk58 = 1.4f;
            break;
        case 28:
            if (!mem->unk7E) {
                mem->unk7E = TRUE;
                chweldarboss_showDialog(arg0, 0x135B, 0x44);
            }
            chweldarboss_startCamera(arg0, 0x39, 0x10);
            mem->unk74 = 0;
            break;
        case 35:
            mem->unk74 = 0;
            break;
        case 32:
            if (!mem->unk7F) {
                mem->unk7F = TRUE;
                chweldarboss_showDialog(arg0, 0x135C, 0x44);
            }
            break;
        case 18:
            sp38 = TRUE;
            if (!mem->unk7D) {
                mem->unk7D = TRUE;
                chweldarboss_showDialog(arg0, 0x135A, 0x44);
            }
            break;
        case 44:
            chweldarboss_showDialog(arg0, 0x135E, 6);
            chweldarboss_startCamera(arg0, 0x22, 0x30);
            break;
        case 45:
            mem->unk6E = TRUE;
            func_800FDC28(0);
            chweldarboss_setWaveState(arg0);
            chweldarboss_showDialog(arg0, 0x135D, 0xE);
            chweldarboss_startCamera(arg0, 0x22, 0x30);
            break;
        case 46:
            arg0->unk58 = 1.0f;
            chweldarboss_startCamera(arg0, 0x12, 0x430);
            break;
        case 47:
            ml_vec3f_copy(sp2C, arg0->position);
            sp2C[1] += 800.0f;
            _subaddieaudioquick_playSound(arg0, sp2C, D_808048F8_chweldarboss);
            arg0->unk58 = 0.9f;
            _chexploder_queueModelAtPosition(arg0, 0x870, sp2C, arg0->rotation[1], arg0->scale, 0x100);
            chweldarboss_startCamera(arg0, 0x29, 0x30);
            break;
        case 48:
            arg0->unk58 = 4.0f;
            break;
        case 49:
            if (game_isReplayMinigame()) {
                chweldarboss_stopCamera(arg0);
                _gcfrontend_resetCurrentAction();
            } else {
                chweldarboss_startCamera(arg0, 0x1D, 0x30);
                event_sendToActorsOfType(0x431, 7, 0);
            }
            break;
    }
    if (sp38) {
        chweldarboss_startCharacterControl(arg0);
    }
}

void chweldarboss_handleDialogEvent(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_chweldarboss_mem *mem;
    s32 iterator;
    Actor *child;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0x1355:
        case 0x1356:
            flag_setValueTrue(FLAG_174_RETRY_BOSS_WELDAR);
            _gcfrontend_markEntryComplete(0x28);
            chweldarboss_stopCamera(arg0);
            chweldarboss_setState(arg0, 7);
            func_800FDC28(7);
            mapModel_setAppendageVisibility(1, 0);
            child = _subaddiefind_findActorByPropId(0x3A7, (s32)&iterator);
            while (child != NULL) {
                if (child->position[2] < -2600.0f) {
                    actor_mark_delete(child);
                }
                child = _subaddiefind_findNextActorByPropId(0x3A7, &iterator);
            }
            break;
        case 0x135D:
            chweldarboss_setState(arg0, 0x2E);
            break;
        case 0x135E:
            chweldarboss_startWave(arg0);
            chweldarboss_showDialog(arg0, 0x135F, 6);
            chweldarboss_startCamera(arg0, 0x1F, 0x30);
            break;
        case 0x135F:
            chweldarboss_stopCamera(arg0);
            chweldarboss_setState(arg0, 8);
            mem->unk63 = chweldarboss_getNextState(arg0);
            break;
        case 0x1359:
            if (arg0->unk70_10 == 0xF) {
                chweldarboss_stopCamera(arg0);
                chweldarboss_setState(arg0, 0x12);
                mem->unk63 = 3;
            }
            break;
        case 0xCEB:
            if (arg2 > 0) {
                _gcfrontend_resetAction();
            } else {
                _gcfrontend_resetCurrentAction();
            }
            break;
    }
}

s32 chweldarboss_handleEvent(Actor *arg0, s32 arg1) {
    Struct_chweldarboss_mem *mem = actor_getAdditionalMem(arg0, 0);
    s32 ret = 3;

    switch (arg1) {
        case 0x1D:
            if (arg0->unk70_10 == 2) {
                chweldarboss_setState(arg0, 3);
            } else {
                actor_mark_delete((Actor *)_subaddielink_getActor(mem->link));
                actor_mark_delete(arg0);
                chweldarboss_stopCamera(arg0);
                flag_setValueTrue(FLAG3_9C9_UNK);
                _glcutDll_startCutscene(0x10F, 0x45);
            }
            ret = 4;
            break;
        case 0x12:
            chweldarboss_setState(arg0, 0x2F);
            ret = 4;
            break;
        case 0x39:
            mem->unk72 = 0;
            break;
        case 0x29:
            chweldarboss_startCamera(arg0, 0x32, 0x30);
            event_sendToActorsOfType(0x46A, 10, 0);
            ret = 4;
            break;
    }
    return ret;
}

void chweldarboss_showDialog(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x1359 && func_800C064C() == 0x1358) {
        func_800C067C(0x1358);
    }
    _subaddiedialog_show(arg0->marker, arg1, arg2, arg0->position, 0xB5);
}

void chweldarboss_spawnChildByType(Actor *arg0, s32 arg1) {
    Struct_chweldarboss_mem *mem;
    Actor *sp38;
    Actor *sp34;
    f32 sp28[3];
    Actor *sp24;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0:
            sp38 = func_80108528(0x468, arg0->position, 0, &arg0);
            _subaddielink_setMarker(mem->link, (s32)sp38->marker);
            sp38->unk3C = arg0->marker;
            break;
        case 1:
            sp34 = func_80108528(0x124, mem->unk44, 0, &arg0);
            player_predictPosition(mem->unk78, sp34->actorDataf, 0.8f);
            sp34->unk3C = arg0->marker;
            break;
        case 2:
            sp24 = func_80108528(rand_iBounded(0, 3) + 0x43E, mem->unk44, arg0->rotation[1], &arg0);
            actor_callInitOnce(sp24);
            character_getCoords(mem->unk78, sp28);
            sp28[1] = 0.0f;
            event_setVector(sp28);
            event_sendToActor(sp24, 0x8E, (s32)arg0->marker);
            break;
    }
}

void chweldarboss_updateChildState(Actor *arg0, s32 arg1) {
    Actor *child;

    child = (Actor *)_subaddielink_getActor(((Struct_chweldarboss_mem *)actor_getAdditionalMem(arg0, 0))->link);
    if (child != NULL) {
        chweldarboss_setChildState(child, arg1);
    }
}

void chweldarboss_updateShadow(Actor *arg0) {
    f32 sp2C[3];
    f32 scale;

    if (arg0->unk64_16) {
        ml_vec3f_copy(sp2C, arg0->position);
        sp2C[1] = 0.0f;
        scale = ml_map_f(arg0->position[1], 0.0f, 3000.0f, 5.0f, 1.4f) * arg0->scale;
        _chbadshad_updateShadow(arg0, sp2C, scale);
    }
}

void chweldarboss_updateChildStateAndSound(Actor *arg0) {
    Struct_chweldarboss_mem *mem;
    Actor *child;
    Struct_chweldarboss_childMem *childMem;
    s32 sp28;

    mem = actor_getAdditionalMem(arg0, 0);
    child = (Actor *)_subaddielink_getActor(mem->link);
    childMem = actor_getAdditionalMem(child, 0);
    sp28 = FALSE;
    if (child != NULL) {
        switch (actor_getAnimIndex(arg0)) {
            case 0x36F:
                if (!mem->unk67 && (actor_isAnimTimerInRange(arg0, 0.02f, 0.13f) || actor_isAnimTimerInRange(arg0, 0.26f, 0.55f))) {
                    sp28 = TRUE;
                }
                chweldarboss_updateChildState(arg0, sp28 ? 2 : 4);
                break;
            case 0x373:
                if (actor_isAnimAt(arg0, 0.53f)) {
                    chweldarboss_updateChildState(arg0, 2);
                }
                if (actor_isAnimAt(arg0, 0.75f)) {
                    chweldarboss_updateChildState(arg0, 4);
                }
                sp28 = actor_isAnimTimerInRange(arg0, 0.53f, 0.75f);
                break;
            case 0x372:
                if (actor_isAnimAt(arg0, 0.7f)) {
                    chweldarboss_updateChildState(arg0, 2);
                }
                sp28 = actor_getAnimTimer(arg0) > 0.7f;
                break;
            default:
                chweldarboss_updateChildState(arg0, 4);
                break;
        }
        if (childMem->unk8 > 0.0f) {
            sp28 = TRUE;
        }
        mem->unkB0 = _subaddieaudioloop_setActive(mem->unkB0, child->position, sp28, D_80804908_chweldarboss, arg0->unk70_0);
        if (mem->unkB0) {
            sfxsource_setPitch(mem->unkB0, ml_mapEaseInOut_f(childMem->unk8, 0.0f, 1.0f, 1.2f, 0.8f));
        }
    }
}

void chweldarboss_updateAnimationEffects(Actor *arg0) {
    Struct_chweldarboss_mem *mem;
    f32 sp60[3];
    f32 sp54[3];
    s32 rumble;
    f32 sp44[3];
    s32 index;
    f32 sp34[3];
    f32 yaw;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (actor_getAnimIndex(arg0)) {
        case 0x371:
            _subaddieaudioquick_playAtAnimTime(arg0, mem->unk44, D_80804980_chweldarboss, 0.22f);
            _subaddieaudioquick_playAtAnimTime(arg0, mem->unk44, D_80804970_chweldarboss, 0.24f);
            if (actor_isAnimTimerInRange(arg0, 0.2f, 0.4f) && !main_getFrameCountBits(1)) {
                ml_vec3f_copy(sp54, mem->unk44);
                sp54[1] = 0.0f;
                ml_vec3f_copy(sp60, sp54);
                ml_translateAngleDist(sp60, arg0->rotation[1], -100.0f);
                particleEmitter_spawnFromCommands(sp54, sp60, arg0->scale * 0.6f, 2, D_80804928_chweldarboss);
            }
            if (actor_isAnimTimerInRange(arg0, 0.24f, 0.64f) && main_getFrameCountBits(1)) {
                particleEmitter_spawnFromCommands(arg0->position, mem->unk44, arg0->scale, 3, D_80804928_chweldarboss);
            }
            if (_subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_80804990_chweldarboss, 0.34f)) {
                rumble = camShake_new(2);
                camShake_setDefaults(rumble);
                camShake_setStrength(rumble, 10.0f);
                camShake_rampStrength(rumble, -8.0f, 1.8f);
                rumble_play(0, 1.0f, 0.4f, 0.8f);
            }
            break;
        case 0x372:
            chweldarboss_playImpactSound(arg0, 0.5f);
            break;
        case 0x375:
            chweldarboss_playImpactSound(arg0, 0.75f);
            break;
        case 0x3E7:
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_80804918_chweldarboss, 0.15f);
            break;
        case 0x373:
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_80804918_chweldarboss, 0.08f);
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_808049A4_chweldarboss, 0.5f);
            if (actor_isAnimAt(arg0, 0.6f)) {
                index = mem->unk66;
                mem->unk6F--;
                if (_subaddieskeleton_tryGetReferencePosition(arg0->marker, index + 7, sp44)) {
                    yaw = ml_getYawBetween(arg0->position, sp44);
                    ml_vec3f_copy(sp34, sp44);
                    ml_translateAngleDist(sp34, yaw, -200.0f);
                    _chexploder_queueModelAtPosition(arg0, 0x86E, sp44, yaw, arg0->scale, 2);
                }
            }
            break;
        case 0x374:
            break;
    }
}

void chweldarboss_spawnDebris(Actor *arg0) {
    Struct_chweldarboss_mem *mem;
    f32 sp30[3];
    f32 dist;
    f32 scale;

    mem = actor_getAdditionalMem(arg0, 0);
    dist = rand_fBounded(300.0f, 1000.0f);
    scale = ml_map_f(dist, 300.0f, 1000.0f, 1.0f, 1.5f);
    ml_vec3f_getVecFromYaw(sp30, arg0->rotation[1], dist);
    ml_vec3f_add(sp30, mem->unk44);
    particleEmitter_spawnFromCommands(sp30, mem->unk44, scale, 1, D_808049B4_chweldarboss);
    mem->unkB2 = _subaddieaudioloop_setActive(mem->unkB2, mem->unk44, TRUE, D_808049DC_chweldarboss, arg0->unk70_0);
}

void chweldarboss_playImpactSound(Actor *arg0, f32 arg1) {
    if (_subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_808049EC_chweldarboss, arg1)) {
        camShake_play(0, 10.0f, 0.8f);
        rumble_playEven(0, 0.8f, 0.3f);
    }
}

void chweldarboss_spawnBurst(Actor *arg0) {
    s32 emitter;
    f32 sp78[3];
    s32 i;

    emitter = func_800B53A4(8);
    for (i = 0; i < 8; i++) {
        ml_vec3f_getVecFromYaw(sp78, i * 45.0f, rand_fBounded(120.0f, 160.0f));
        ml_vec3f_add(sp78, arg0->position);
        sp78[1] += rand_fBounded(10.0f, 50.0f);
        func_800BABB8(emitter, sp78, arg0->position, 1.0f, D_80804A10_chweldarboss);
    }
    _subaddieaudioquick_playSound(arg0, arg0->position, D_808049FC_chweldarboss);
    camShake_play(0, 30.0f, 0.9f);
    rumble_playEven(0, 1.8f, 0.75f);
}

f32 chweldarboss_getAnimationValue(Actor *arg0, s32 arg1) {
    f32 temp_f12;

    temp_f12 = actor_getAnimTimer(arg0);
    switch (arg1) {                                 /* irregular */
    case 0:
        return func_800F3780(temp_f12, D_80804A4C_chweldarboss, 3);
    case 1:
        return func_800F3780(temp_f12, D_80804A64_chweldarboss, 3);
    case 2:
        return func_800F3780(temp_f12, D_80804A7C_chweldarboss, 3);
    default:
        return 0.0f;
    }
}

void chweldarboss_updateAttack(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_chweldarboss_mem *mem;
    s32 reached_zero;
    f32 dt;
    f32 sp40[3];
    f32 sp34[3];
    s32 id;

    mem = actor_getAdditionalMem(arg0, 0);
    reached_zero = timer_reachedZero(&arg0->unk58);
    dt = time_getDelta();
    arg0->unk54 = player_getCharacterYawFromActor(arg0, mem->unk78);
    actor_turnToIdealYaw(arg0, 120.0f * dt);
    chweldarboss_spawnDebris(arg0);
    chweldarboss_pushPlayers(arg0);
    if (arg0->unk7C_12) {
        ml_vec3f_getVecFromYaw(sp40, arg0->rotation[1], 100.0f);
        ml_vec3f_copy(sp34, mem->unk44);
        ml_translateAngleDist(sp34, arg0->rotation[1], -300.0f);
        id = player_findCharacterInCone(sp34, sp40, 2300.0f, 600.0f, -1);
        if (id != -1) {
            chweldarboss_pullPlayer(arg0, id);
        }
        switch (chweldarboss_isPlayerInRange(arg0, id)) {
            case 1:
                chweldarboss_setState(arg0, arg1);
                break;
            case 2:
                return;
        }
    }
    if (reached_zero) {
        chweldarboss_setState(arg0, arg2);
    }
}

void chweldarboss_pushPlayers(Actor *arg0) {
    f32 sp24[3];

    chweldarboss_pushCharacters(arg0, 1);
    ml_vec3f_copy(sp24, arg0->position);
    ml_translateAngleDist(sp24, arg0->rotation[1], 250.0f);
    _sudeflect_updateCylinderCollisions(sp24, 500.0f, -100.0f, 300.0f, 2);
    ml_translateAngleDist(sp24, arg0->rotation[1], 300.0f);
    _sudeflect_updateCylinderCollisions(sp24, 500.0f, -100.0f, 200.0f, 2);
}

void chweldarboss_pushCharacters(Actor *arg0, s32 arg1) {
    s32 i;
    s32 count;

    for (i = 0, count = 8; i != count; i++) {
        if (!func_800F6438(i)) {
            continue;
        }
        if (!arg1 && character_canInterrupt(i) && !character_isUsingWonderwing(i)) {
            continue;
        }
        character_pushOutOfCylinder(i, arg0->position, 600.0f, -100.0f, 300.0f);
    }
}

void chweldarboss_updateTurn(Actor *arg0, s32 arg1) {
    Struct_chweldarboss_mem *mem;
    s32 reached_zero;
    f32 dt;

    mem = actor_getAdditionalMem(arg0, 0);
    reached_zero = timer_reachedZero_dupe(&arg0->unk58);
    dt = time_getDelta();
    arg0->unk54 = player_getCharacterYawFromActor(arg0, mem->unk78);
    actor_turnToIdealYaw(arg0, 120.0f * dt);
    chweldarboss_pushPlayers(arg0);
    if (reached_zero) {
        chweldarboss_setState(arg0, arg1);
    }
}

void chweldarboss_pullPlayer(Actor *arg0, s32 player) {
    Struct_chweldarboss_mem *mem = actor_getAdditionalMem(arg0, 0);
    f32 sp50[3];
    f32 sp44[3];
    f32 sp38[3];
    f32 *p;
    f32 t;
    f32 angle;

    if (1) {if (character_canReadInput(player) && !character_inClimbingState(player)) {
        character_getCoords(player, sp38);
        p = mem->unk44;
        ml_vec3f_copy(sp50, p);
        ml_translateAngleDist(sp50, arg0->rotation[1], -600.0f);
        t = ml_map_f(ml_vec3f_distance(sp38, p), 100.0f, 3000.0f, 550.0f, 350.0f);
        character_getPendingCoords(player, sp44);
        angle = ml_getYawBetween(p, sp38);
        ml_translateAngleDist(sp44, angle, -(time_getDelta() * t));
        character_setPendingCoords(player, sp44);
    }}
}

s32 chweldarboss_isPlayerInRange(Actor *arg0, s32 id) {
    Struct_chweldarboss_mem *local = actor_getAdditionalMem(arg0, 0);
    f32 target[3];
    f32 pos[3];
    f32 radius;

    if (id == -1) {
        return 0;
    }
    if (!character_canReadInput(id)) {
        return 0;
    }
    radius = character_getBoundingSphere(id, pos);
    ml_vec3f_copy(target, local->unk44);
    ml_translateAngleDist(target, arg0->rotation[1], 100.0f);
    if (ml_isSphereTouchingSphere(pos, radius, target, 175.0f)) {
        if (character_includedInTransformMask(id, 0x10000)) {
            character_checkInterrupt(id, 0x86);
            local->unk78 = character_getActiveIndex();
            chweldarboss_updateTransition(arg0);
            return 2;
        }
        _subaddieaudioquick_playSound(arg0, local->unk44, D_80804A94_chweldarboss);
        rumble_playEven(0, 1.2f, 0.4f);
        local->unk76 = id;
        return 1;
    }
    return 0;
}

void chweldarboss_warpPlayer(Actor *arg0) {
    Struct_chweldarboss_mem *mem;
    f32 sp30[3];
    f32 sp24[3];

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk60) {
        ml_vec3f_copy(sp30, mem->unk44);
        sp30[1] -= 200.0f;
        character_warpToPosition(mem->unk76, sp30);
        if (actor_isAnimAt(arg0, 0.7f)) {
            _subaddieaudioquick_playSound(arg0, sp30, D_80804AA4_chweldarboss);
            ml_vec3f_copy(sp24, arg0->position);
            ml_translateAngleDist(sp24, arg0->rotation[1], 700.0f);
            character_checkInterruptWithPosition(mem->unk76, 0x92, sp24);
            character_setStateFlag(mem->unk76, 1);
            mem->unk60 = FALSE;
        }
    }
}

f32 chweldarboss_getMeterValue(Actor *arg0) {
    Struct_chweldarboss_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    return ml_map_f(mem->unk6F, 1.0f, 6.0f, 0.0f, 3.0f);
}

s32 chweldarboss_getNextState(Actor *arg0) {
    Struct_chweldarboss_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    return !mem->unk62 ? 5 : 8;
}

void chweldarboss_startCharacterControl(Actor *arg0) {
    Struct_chweldarboss_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (!mem->unk64) {
        character_setCameraOverrideState(mem->unk78, 0x14);
        mem->unk64 = TRUE;
    }
    chweldarboss_updateCameraTarget(arg0);
}

void chweldarboss_stopCharacterControl(Actor *arg0) {
    Struct_chweldarboss_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk64) {
        character_clearCameraOverrideState(mem->unk78);
        mem->unk64 = FALSE;
    }
}

void chweldarboss_updateCameraTarget(Actor *arg0) {
    Struct_chweldarboss_mem *mem;
    f32 sp28[3];
    f32 *p;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk64) {
        p = arg0->position;
        ml_vec3f_copy(sp28, p);
        sp28[1] += 700.0f;
        _plcamera_setTargetParams(mem->unk78, sp28, 0.0f);
        camera_turnTowards(camera_getPlayerCamera(character_getCameraIndex(mem->unk78)), sp28);
    }
}

void chweldarboss_lockCharacter(Actor *arg0, f32 *arg1) {
    Struct_chweldarboss_mem *mem = actor_getAdditionalMem(arg0, 0);

    if (!mem->unk65 && (arg0->position[1] < 300.0f) && (ml_get_dist_sq_horiz_vec3f(arg1, arg0->position) < 40000.0f) && chweldarboss_isPlayerGrounded(mem->unk78)) {
        mem->unk65 = TRUE;
        character_setControlState(mem->unk78, 2);
    }
}

void chweldarboss_unlockCharacter(Actor *arg0) {
    Struct_chweldarboss_mem *mem;
    s32 index;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk65) {
        index = mem->unk78;
        character_setControlState(index, 0);
        character_checkInterrupt(index, 0x5A);
        mem->unk65 = FALSE;
    }
}

void chweldarboss_updateLoopSound(Actor *arg0) {
    Struct_chweldarboss_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unkB1 = _subaddieaudioloop_setActive(mem->unkB1, arg0->position, mem->unk6E, D_80804AB4_chweldarboss, arg0->unk70_0);
}

void chweldarboss_updateHud(Actor *arg0) {
    s32 state;

    state = arg0->unk70_10;
    if (state >= 7 && state < 0x2D) {
        hud_setItemValue(0xFD, ((Struct_chweldarboss_mem *)actor_getAdditionalMem(arg0, 0))->unk6F, 0);
    }
}

void chweldarboss_startWave(Actor *arg0) {
    Struct_chweldarboss_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk62 = TRUE;
    mem->unkAC = 2;
    mem->unkA8 = 10.0f;
    _mlwave_init(mem->unk88, 300.0f, 300.0f);
    _mlwave_setProgress(mem->unk88, 0.25f);
    mapModel_setAppendageVisibility(3, 1);
}

void chweldarboss_setWaveState(Actor *arg0) {
    Struct_chweldarboss_mem *mem = actor_getAdditionalMem(arg0, 0);

    mem->unkAC = 4;
    mem->unkA8 = 2.0f;
}

void chweldarboss_updateWave(Actor *actor) {
    Struct_chweldarboss_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 draw = FALSE;
    s32 done;
    s32 done2;
    s32 temp;

    switch (mem->unkAC) {
        case 1:
            break;
        case 2:
            done = timer_reachedZero_dupe(&mem->unkA8);
            _mlwave_update(mem->unk88);
            mem->unkAE = _mlwave_getWaveValue(mem->unk88, 0, 255.0f);
            if (done && _mlwave_isCrossing(mem->unk88, 0.75f)) {
                mem->unkAE = 0xFF;
                mem->unkAC = 3;
            }
            draw = TRUE;
            break;
        case 3:
            if (timer_reachedZero_dupe(&mem->unkA4)) {
                chweldarboss_electrocutePlayers(actor);
            }
            break;
        case 4:
            done2 = timer_reachedZero_dupe(&mem->unkA8);
            mem->unkAE = ml_map_f(mem->unkA8, 0.0f, 2.0f, 0, 255.0f);
            if (done2) {
                mem->unkAC = 1;
                mapModel_setAppendageVisibility(3, 0);
            }
            draw = TRUE;
            break;
    }
    if (draw) {
        temp = mapModel_getSectionId(0);
        if (temp != 0) {
            _glid_applyRangeCallbacks(temp, 1, _chweldarboss_setVertexAlpha, actor->marker);
        }
    }
}

s32 chweldarboss_electrocutePlayers(Actor *arg0) {
    Struct_chweldarboss_mem *mem;
    f32 sp90[3];
    s32 count;
    s32 i;
    s32 cell[2];
    f32 rx;
    f32 rz;
    f32 sp6C[3];

    mem = actor_getAdditionalMem(arg0, 0);
    count = 0;
    for (i = 0; i != 8; i++) {
        if (!func_800F6438(i)) {
            continue;
        }
        if (!chweldarboss_isPlayerGrounded(i)) {
            continue;
        }
        if (character_isUsingWonderwing(i)) {
            continue;
        }
        character_getCoords(i, sp90);
        cell[0] = (sp90[0] > 0.0f) ? (s32)(sp90[0] / 800.0f) : (s32)(sp90[0] / 800.0f + -1.0f);
        cell[1] = (sp90[2] > 0.0f) ? (s32)(sp90[2] / 800.0f) : (s32)(sp90[2] / 800.0f + -1.0f);
        rx = sp90[0] - cell[0] * 800;
        rz = sp90[2] - cell[1] * 800;
        if (rx < 50.0f || rx > 750.0f || rz < 50.0f || rz > 750.0f) {
            func_800F796C(i, 0xD);
            ml_vec3f_copy(sp6C, sp90);
            sp6C[1] += 20.0f;
            _chelectricfence_spawnSpark(arg0, sp6C);
            count++;
            mem->unkA4 = 2.0f;
        }
    }
    return count;
}

s32 chweldarboss_isPlayerGrounded(s32 arg0) {
    if (!character_canReadInput(arg0) || !character_isStable(arg0)) {
        return FALSE;
    }
    return character_getGroundHeight(arg0) < 50.0f;
}

void chweldarboss_setVertexAlpha(s32 arg0, s32 arg1, Vtx *arg2, s32 arg3, ActorMarker *arg4) {
    Struct_chweldarboss_mem *mem;
    Vtx *end;
    u8 alpha;

    mem = actor_getAdditionalMem(actorList_getFromMarker(arg4), 0);
    alpha = mem->unkAE;
    end = arg2 + arg3;
    for (; arg2 < end; arg2++) {
        arg2->v.cn[3] = alpha;
    }
}

void chweldarboss_updateChildAnimation(Actor *arg0) {
    Struct_chweldarboss_mem *mem;
    Actor *child;
    Struct_chweldarboss_childMem *childMem;
    s32 temp;

    mem = actor_getAdditionalMem(arg0, 0);
    child = (Actor *)_subaddielink_getActor(mem->link);
    mem->unk80 += time_getDelta() * 22.0f;
    if (child != NULL) {
        childMem = actor_getAdditionalMem(child, 0);
        if (child->unk70_10 == 1) {
            mem->unk84 = 5;
        } else {
            temp = ml_map_f(childMem->unk8, 0.0f, 1.0f, 4.0f, 0.0f);
            mem->unk84 = (s32)ml_remainder_f(mem->unk80, 2.0f) + temp;
        }
    }
}

void chweldarboss_startCamera(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_chweldarboss_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk72) {
        _capod_entrypoint_14();
        arg2 |= 0x2000;
    }
    _capod_entrypoint_13(arg0->marker, NULL, arg1, arg2);
    mem->unk72 = 1;
}

void chweldarboss_stopCamera(Actor *arg0) {
    Struct_chweldarboss_mem *mem = actor_getAdditionalMem(arg0, 0);

    if (mem->unk72) {
        mem->unk72 = 0;
        _capod_entrypoint_14();
    }
}

s32 chweldarboss_findCharacter(Actor *arg0) {
    s32 index;

    index = player_findCharacterNotInMask(0x10000);
    if (index == -1) {
        index = character_getActiveIndex();
    }
    return index;
}

s32 chweldarboss_updateTransition(Actor *arg0) {
    s32 var_v1;

    var_v1 = 0;
    switch (arg0->unk70_10) {
    case 11:
    case 12:
        chweldarboss_setState(arg0, 0xE);
        var_v1 = 1;
        break;
    case 22:
    case 23:
        chweldarboss_setState(arg0, 0x19);
        var_v1 = 1;
        break;
    case 38:
    case 39:
        chweldarboss_setState(arg0, 0x29);
        var_v1 = 1;
        break;
    }
    return var_v1;
}

void chweldarboss_actor468_init(Actor *arg0) {
    Struct_chweldarboss_childMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk8 = 0.0f;
    chweldarboss_setChildState(arg0, 1);
    _subaddielink_setMarker(mem->link, (s32)arg0->unk3C);
    arg0->unk3C = NULL;
}

void chweldarboss_actor468_update(Actor *arg0) {
    Struct_chweldarboss_childMem *mem;
    s32 light;
    f32 sp3C[3];
    f32 sp38;
    f32 sp34;
    f32 dt;
    f32 dist;

    mem = actor_getAdditionalMem(arg0, 0);
    light = mem->light;
    dt = time_getDelta();
    switch (arg0->unk70_10) {
        case 1:
            arg0->unk64_16 = FALSE;
            break;
        case 2:
            arg0->unk64_16 = TRUE;
            mem->unk8 = ml_moveTowards_f(mem->unk8, 1.0f, dt * 1.4f);
            if (mem->unk8 == 1.0f) {
                chweldarboss_setChildState(arg0, 3);
            }
            break;
        case 3:
            arg0->unk64_16 = TRUE;
            break;
        case 4:
            arg0->unk64_16 = TRUE;
            mem->unk8 = ml_moveTowards_f(mem->unk8, 0.0f, dt * 1.6f);
            if (mem->unk8 == 0.0f) {
                chweldarboss_setChildState(arg0, 1);
            }
            break;
    }
    dist = ml_mapEaseInOut_f(mem->unk8, 0.0f, 1.0f, 400.0f, 700.0f);
    ml_vec3f_copy(sp3C, arg0->position);
    ml_translateAngleDist_3D(sp3C, 90.0f - arg0->rotation[0], arg0->rotation[1], dist);
    sp38 = ml_mapEaseInOut_f(mem->unk8, 0.0f, 1.0f, 200.0f, 600.0f);
    sp34 = ml_mapEaseInOut_f(mem->unk8, 0.0f, 1.0f, 400.0f, 1000.0f);
    light_setEnabled(light, arg0->unk64_16);
    light_setNearFar(light, sp38, sp34);
    light_setPosition(light, sp3C);
    light_setColors(light, main_getFrameCountBits(1) ? D_80804AC8_chweldarboss : D_80804ABC_chweldarboss);
}

s32 chweldarboss_actor468_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x95) {
        chweldarboss_initChildLight(arg0);
        return 1;
    }
    return 0;
}

void chweldarboss_actor468_draw(Actor *arg0, GraphicsBuffers *arg1) {
    Struct_chweldarboss_childMem *mem;
    f32 sp20;
    f32 temp;

    mem = actor_getAdditionalMem(arg0, 0);
    sp20 = ml_mapEaseInOut_f(mem->unk8, 0.0f, 1.0f, 0.4f, 1.4f);
    temp = ml_mapEaseInOut_f(mem->unk8, 0.0f, 1.0f, 0.8f, 1.2f);
    modelRender_setAxisScale(temp, sp20, temp);
    func_80101870(arg0, arg1);
}

void chweldarboss_setChildState(Actor *arg0, s32 arg1) {
    switch (arg1) {
        case 2:
            if (arg0->unk70_10 == 3) {
                return;
            }
            break;
        case 4:
            if (arg0->unk70_10 == 1) {
                return;
            }
            break;
    }
    func_80102424(arg0, arg1);
}

void chweldarboss_initChildLight(Actor *arg0) {
    Struct_chweldarboss_childMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _subaddielink_findMarker(mem->link);
    mem->light = light_createNew();
    light_setEnabled(mem->light, 0);
}

