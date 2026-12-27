#include "common.h"
#include "gameflags.h"
#include "ca/pod.h"
#include "ch/introtext.h"
#include "ch/light/fader.h"
#include "core1/1E29B60.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1EA1DA0.h"
#include "core2/1EA9160.h"
#include "core2/1EABAC0.h"
#include "core2/1EAD060.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EB5E70.h"
#include "core2/1EBAA10.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED68A0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDFED0.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4020.h"
#include "core2/1EE4270.h"
#include "core2/1EE5DF0.h"
#include "gc/frontend.h"
#include "gl/cutDll.h"
#include "pl/camera.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddiefind.h"
#include "su/baddieskeleton.h"

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
} Struct_changlerboss_point;

typedef struct {
    u8 unk0[0x1B];
    u8 unk1B[6];
    f32 unk24[6];
    f32 unk3C[6][3];
    f32 unk84[3];
    s16 unk90;
    s16 unk92;
    s16 unk94;
    s16 unk96;
    f32 unk98;
    ActorMarker *unk9C;
    ActorMarker *unkA0;
    Struct_changlerboss_point unkA4[2];
    Struct_changlerboss_point unkD4;
    Struct_changlerboss_point unkEC;
    Struct_changlerboss_point unk104;
    f32 unk11C[3];
    s16 unk128;
    u8 unk12A;
    u8 unk12B;
    u8 unk12C;
    u8 unk12D;
    u8 unk12E;
    u8 unk12F;
} Struct_changlerboss_mem;

typedef struct {
    u8 pad0[0x7A];
    u16 unk7A_8 : 8;
    u16 unk7A_6 : 2;
    u16 unk7A_0 : 6;
} Struct_changlerboss_7A;

s32 _chintrotext_showPending(s32);
void _subaddieDll_updateMarkerTransform(Actor *);
s32 _subaddiemarker_findPoints(Actor *, s32, s32, f32 *, s32);
void modelRender_setLighting(s32, s32, s32, s32);
void modelRender_setVertexColors(s32);
void ml_scaleColor(u32 *, u32 *, f32);
s32 vtxList_getColorList(s16);
void camera_getTargetPosition(f32 *);

void changlerboss_setPartVisibility(Actor *arg0, s32 arg1, s32 arg2);
void changlerboss_setState(Actor *arg0, s32 arg1);
void changlerboss_startCamera(Actor *arg0, s32 arg1, s32 arg2);
s32 changlerboss_getTargetPlayer(Actor *arg0);
void changlerboss_updateJointPositions(Actor *arg0);
void changlerboss_spawnPartParticles(Actor *arg0);
void changlerboss_updateHud(Actor *arg0);
void changlerboss_updateAttackEffects(Actor *arg0);
s32 changlerboss_updateAim(Actor *arg0);
s32 changlerboss_updateMoveSpeed(Actor *arg0);
s32 changlerboss_updatePlayerAim(Actor *arg0);
s32 changlerboss_getRemainingParts(Actor *arg0);
void changlerboss_removeRandomPart(Actor *arg0);
void changlerboss_queueEvent(Actor *arg0);
void changlerboss_updateHeight(Actor *arg0);
void changlerboss_faceOrigin(Actor *arg0);
void changlerboss_setMoveSpeed(Actor *arg0);
void changlerboss_switchCamera(Actor *arg0, ActorMarker *arg1, s32 arg2, s32 arg3);
void changlerboss_spawnMouthParticles(Actor *arg0);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_changlerboss_Anim;

void changlerboss_actor45D_update(Actor *arg0);
void changlerboss_actor45D_draw(Actor *arg0, GraphicsBuffers *arg1);
void changlerboss_actor45D_init(Actor *arg0);
s32 changlerboss_actor45D_eventHandler(Actor *arg0, s32 arg1, s32 arg2);
void changlerboss_actor45E_update(Actor *arg0);
void changlerboss_actor45E_init(Actor *arg0);
s32 changlerboss_actor45E_eventHandler(Actor *arg0, s32 arg1, s32 arg2);
void changlerboss_stopCamera(Actor *arg0);
void changlerboss_spawnChild(Actor *arg0);
void changlerboss_spawnProjectile(Actor *arg0);
void changlerboss_spawnProjectiles(Actor *arg0);
void changlerboss_spawnReward(Actor *arg0);
void changlerboss_updateDialogue(Actor *arg0, s32 arg1, s32 arg2);
void changlerboss_updatePartHit(Actor *arg0, s32 arg1);
void *changlerboss_spawnBossChild(Actor *arg0);
void changlerboss_drawModel(Actor *arg0, s32 arg1);

s32 D_80802DA0_changlerboss[3] = { 0x001305E2, 0x00180002, 0x00000000 };
s32 D_80802DAC_changlerboss[4] = { 0x001305E2, 0x0018000D, 0x00CC00E6, 0x00020000 };

Struct_changlerboss_Anim D_80802DBC_changlerboss[31] = {
    { 0.0f, 0, 0 },
    { 2.7f, 0x3EB, 1 },
    { 2.0f, 0x3EC, 2 },
    { 2.0f, 0x330, 1 },
    { 2.0f, 0x330, 1 },
    { 2.0f, 0x330, 1 },
    { 2.0f, 0x330, 1 },
    { 2.0f, 0x330, 1 },
    { 2.0f, 0x33E, 1 },
    { 1.5f, 0x33F, 2 },
    { 2.0f, 0x330, 1 },
    { 2.0f, 0x330, 1 },
    { 2.0f, 0x330, 1 },
    { 2.0f, 0x330, 1 },
    { 2.0f, 0x330, 1 },
    { 2.0f, 0x330, 1 },
    { 2.0f, 0x33E, 2 },
    { 2.0f, 0x330, 1 },
    { 2.0f, 0x33E, 66 },
    { 2.0f, 0x33E, 1 },
    { 2.0f, 0x330, 1 },
    { 2.0f, 0x33E, 1 },
    { 1.5f, 0x33F, 2 },
    { 2.0f, 0x330, 1 },
    { 9.2f, 0x340, 2 },
    { 2.0f, 0x341, 1 },
    { 2.0f, 0x341, 1 },
    { 2.0f, 0x341, 1 },
    { 2.0f, 0x330, 1 },
    { 2.0f, 0x3EC, 2 },
    { 2.0f, 0x330, 1 },
};

ActorData D_80802EB4_changlerboss = {
    /*0x0*/ 0x2,
    /*0x2*/ 0x45D,
    /*0x4*/ 0x7F9,
    /*0x6*/ 1,
    /*0x8*/ D_80802DBC_changlerboss,
    /*0xC*/ changlerboss_actor45D_update,
    /*0x10*/ func_80105834,
    /*0x14*/ changlerboss_actor45D_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0x752F,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x468,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x130,
    /*0x32*/ 0,
    /*0x34*/ changlerboss_actor45D_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x80E1,
    /*0x3E*/ 0x402,
    /*0x40*/ changlerboss_actor45D_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80802EFC_changlerboss = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x45E,
    /*0x4*/ 0x7FB,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ changlerboss_actor45E_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x1404,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ changlerboss_actor45E_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ changlerboss_actor45E_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80802F44_changlerboss[3] = { 0x00130692, 0x00180002, 0x00000000 };
u32 D_80802F50_changlerboss[4] = { 0x001305E3, 0x00180002, 0x000D0140, 0x01590000 };
u32 D_80802F60_changlerboss[4] = { 0x001305E4, 0x00180002, 0x000D0140, 0x01590000 };
s32 D_80802F70_changlerboss[4] = { 0x0013060F, 0x000D00C0, 0x00D90018, 0x00020000 };
s32 D_80802F80_changlerboss[3] = { 0x001305E1, 0x00180002, 0x00000000 };

s16 D_80802F8C_changlerboss[6][3][3] = {
    { { 3, 6, -1 }, { 4, 7, -1 }, { 5, 8, -1 } },
    { { 9, -1, 0 }, { 10, -1, 0 }, { 11, -1, 0 } },
    { { 12, 15, -1 }, { 13, 16, -1 }, { 14, 17, -1 } },
    { { 18, -1, 0 }, { 19, -1, 0 }, { 20, -1, 0 } },
    { { 21, -1, 0 }, { 22, -1, 0 }, { 23, -1, 0 } },
    { { 24, -1, 0 }, { 25, -1, 0 }, { 26, -1, 0 } },
};

u32 D_80802FF8_changlerboss[4] = { 0x001303FD, 0x000D00A6, 0x00C00002, 0x00000000 };

s32 D_80803008_changlerboss[19] = {
    0x001D09D9, 0x00161200, 0x00010000, 0x00230000, 0x00000032, 0x0000001B, 0x009600C8, 0x00070001,
    0x00150000, 0x00CC000E, 0x0032003C, 0x002B0180, 0x04800020, 0xFFFFFEFF, 0x002F0040, 0x00400000,
    0x00000019, 0x00000033, 0x00000000,
};

s16 D_80803054_changlerboss[6] = { 4, 5, 6, 7, 8, 9 };

s32 D_80803060_changlerboss[14] = {
    0x001D09D3, 0x002200CC, 0x01000019, 0x00260016, 0x2200002D, 0x032003E8, 0x00150000, 0x00C0000E,
    0x00140050, 0x002B0140, 0x01C00030, 0x00F0001B, 0x009600C8, 0x00000000,
};

u32 D_80803098_changlerboss[3] = { 255, 255, 96 };

ActorData *changlerboss_actor45D_getActorData(void) {
    return &D_80802EB4_changlerboss;
}

ActorData *changlerboss_actor45E_getActorData(void) {
    return &D_80802EFC_changlerboss;
}

void changlerboss_actor45D_init(Actor *arg0) {
    Struct_changlerboss_mem *mem;
    s32 i;
    s32 index;

    mem = actor_getAdditionalMem(arg0, 0);
    arg0->unk70_0 = TRUE;
    ((Struct_changlerboss_7A *)arg0)->unk7A_6 = 3;
    ml_vec3f_copy(mem->unk11C, arg0->position);
    _subaddiemarker_findPoints(arg0, 0x154, 0x32, mem->unkA4[0].unk0, 1);
    _subaddiemarker_findPoints(arg0, 0x154, 0x33, mem->unkA4[1].unk0, 1);
    _subaddiemarker_findPoints(arg0, 0x154, 0x34, mem->unkD4.unk0, 1);
    _subaddiemarker_findPoints(arg0, 0x154, 0x35, mem->unkEC.unk0, 1);
    _subaddiemarker_findPoints(arg0, 0x154, 0x36, mem->unk104.unk0, 1);
    mem->unk90 = 1;
    mem->unk9C = NULL;
    mem->unkA0 = NULL;
    mem->unk92 = 0;
    mem->unk96 = 6;
    for (i = 0; i < 6; i++) {
        changlerboss_setPartVisibility(arg0, i, 1);
    }
    actor_addFlags(arg0, 0x40);
    index = character_getActiveIndex();
    if (_glcutDll_isSpecialCutsceneActive()) {
        ml_vec3f_copy(arg0->position, mem->unk104.unk0);
        func_80102424(arg0, 0x1D);
        func_8010A85C(arg0, 1);
        _subaddieaudioquick_playSound(arg0, arg0->position, D_80802DA0_changlerboss);
    } else if (flag_getValue(FLAG_377_UNK)) {
        func_8010A85C(arg0, 1);
        actor_enableCollision(arg0);
        changlerboss_setState(arg0, 0x1A);
        ml_vec3f_copy(arg0->position, mem->unkEC.unk0);
        arg0->rotation[1] = mem->unkEC.unkC[1];
        _chintrotext_showPending(1);
    } else {
        func_8010A85C(arg0, 2);
        arg0->unk58 = 2.0f;
        if (flag_getValue(FLAG_1AF_RETRY_BOSS_LORD_WOO_FAK_FAK)) {
            ml_vec3f_copy(arg0->position, mem->unk104.unk0);
            changlerboss_setState(arg0, 4);
            character_applySwapControlState(index, 1);
            character_warpToPosition(index, mem->unkD4.unk0);
            _subaddiedialog_show(arg0->marker, 0x1028, 0x106, arg0->position, 0xB4);
            changlerboss_startCamera(arg0, 0x12, 0x30);
            mem->unk12A = TRUE;
        } else {
            character_applySwapControlState(index, 1);
            character_resetDrone(index);
            character_setDroneCallback(index, func_8010D5DC, arg0->marker);
            character_droneToPositionAtAverageSpeed(index, mem->unkD4.unk0, 300.0f);
            changlerboss_startCamera(arg0, 0x22, 0x20);
            _chintrotext_showPending(1);
        }
    }
}

void changlerboss_actor45D_update(Actor *arg0) {
    Struct_changlerboss_mem *mem;
    f32 sp48[3];
    s32 pad;
    s32 done;
    s32 pad2;
    f32 time;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk128 = changlerboss_getTargetPlayer(arg0);
    if (func_800F6438(mem->unk128)) {
        character_getCoords(mem->unk128, sp48);
    } else {
        camera_getTargetPosition(sp48);
    }
    changlerboss_updateJointPositions(arg0);
    changlerboss_spawnPartParticles(arg0);
    changlerboss_updateHud(arg0);
    changlerboss_updateAttackEffects(arg0);
    if (arg0->unk7C_12 && (mem->unkA0 != NULL)) {
        _subaddieskeleton_tryGetReferencePosition(arg0->marker, 0xB, actorList_getFromMarker(mem->unkA0)->position);
    }
    switch (arg0->unk70_10) {
        case 1:
            actor_setCollision(arg0, arg0->unk7C_12);
            if (timer_reachedZero(&arg0->unk58)) {
                event_sendToActorsOfType(0x46C, 8, 0);
            }
            if (!flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTROTEXT) && !mem->unk12E) {
                mem->unk12E = TRUE;
                _subaddiedialog_show(arg0->marker, 0x103E, 0x144, arg0->position, 0xB4);
            }
            if (mem->unk12C && mem->unk12D) {
                character_setControlState(character_getActiveIndex(), 0);
                changlerboss_setState(arg0, 2);
            }
            break;
        case 2:
            if (actor_isAnimStopped(arg0)) {
                changlerboss_setState(arg0, 3);
            }
            break;
        case 3:
            done = timer_reachedZero(&arg0->unk58);
            ml_vec3f_interpolate(arg0->position, mem->unk11C, mem->unk104.unk0, ml_mapEaseInOut_f(arg0->unk58, 0.0f, 4.0f, 1.0f, 0.0f));
            if (done) {
                changlerboss_setState(arg0, 4);
                _subaddiedialog_show(arg0->marker, 0x1027, 0x106, arg0->position, 0xB4);
                changlerboss_startCamera(arg0, 0xA, 0x30);
            }
            break;
        case 4:
            actor_setCollision(arg0, arg0->unk7C_12);
            break;
        case 5:
            changlerboss_updateAim(arg0);
            if (timer_reachedZero(&arg0->unk58)) {
                changlerboss_setState(arg0, 6);
            }
            break;
        case 6:
            changlerboss_updateAim(arg0);
            if (changlerboss_updateMoveSpeed(arg0)) {
                changlerboss_setState(arg0, 7);
            }
            break;
        case 7:
            changlerboss_updateMoveSpeed(arg0);
            if (changlerboss_updatePlayerAim(arg0)) {
                changlerboss_setState(arg0, 8);
            }
            break;
        case 8:
            changlerboss_updatePlayerAim(arg0);
            if (actor_isAnimAt(arg0, 0.7f)) {
                func_80108B04(arg0, 1);
            }
            if (actor_isAnimAt(arg0, 0.999f)) {
                if (--mem->unk94 == 0) {
                    changlerboss_setState(arg0, 5);
                }
            }
            break;
        case 9:
            if (actor_isAnimStopped(arg0)) {
                switch (changlerboss_getRemainingParts(arg0)) {
                    case 0:
                        changlerboss_setState(arg0, 0xB);
                        break;
                    case 5:
                        _subaddiedialog_show(arg0->marker, 0x102A, 0x106, arg0->position, 0xB4);
                        changlerboss_setState(arg0, 0xA);
                        break;
                    default:
                        changlerboss_removeRandomPart(arg0);
                        changlerboss_setState(arg0, 6);
                        break;
                }
            }
            break;
        case 0xB:
            if (timer_reachedZero(&arg0->unk58)) {
                _subaddieaudioquick_playSound(arg0, arg0->position, D_80802F44_changlerboss);
                func_8010A85C(arg0, 1);
                arg0->unk7A_12 = 1;
                arg0->unk7A_9 = 3;
                changlerboss_setState(arg0, 0xC);
            }
            break;
        case 0xD:
            if (timer_reachedZero(&arg0->unk58)) {
                changlerboss_setState(arg0, 0xE);
            }
            break;
        case 0xE:
            changlerboss_updateAim(arg0);
            if (changlerboss_updateMoveSpeed(arg0)) {
                changlerboss_setState(arg0, 0xF);
            }
            break;
        case 0xF:
            changlerboss_updateMoveSpeed(arg0);
            if (changlerboss_updatePlayerAim(arg0)) {
                changlerboss_setState(arg0, 0x10);
            }
            break;
        case 0x10:
            time = actor_getAnimTimer(arg0);
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_80802F60_changlerboss, 0.4f);
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_80802F50_changlerboss, 0.75f);
            if ((time > 0.0f) && (time >= 0.4f) && (time <= 0.75f)) {
                changlerboss_queueEvent(arg0);
            }
            changlerboss_updatePlayerAim(arg0);
            if (actor_isAnimStopped(arg0)) {
                changlerboss_setState(arg0, 0x12);
                mem->unk94 = 2;
            }
            break;
        case 0x11:
            changlerboss_updatePlayerAim(arg0);
            if ((mem->unk94 == 0) && !_subaddiefind_findActorByPropId(0x460, 0)) {
                changlerboss_setState(arg0, 0xD);
            }
            if (timer_reachedZero(&arg0->unk58) && (mem->unk94 > 0)) {
                changlerboss_setState(arg0, 0x12);
            }
            break;
        case 0x12:
            changlerboss_updatePlayerAim(arg0);
            if (actor_isAnimAt(arg0, 0.7f)) {
                func_80108B04(arg0, 1);
            }
            if (actor_isAnimStopped(arg0)) {
                if ((--mem->unk94 == 0) && !_subaddiefind_findActorByPropId(0x460, 0)) {
                    changlerboss_setState(arg0, 0xD);
                } else {
                    changlerboss_setState(arg0, 0x11);
                }
            }
            break;
        case 0x13:
            changlerboss_updatePlayerAim(arg0);
            if (actor_isAnimAt(arg0, 0.7f)) {
                func_80108B04(arg0, 1);
            }
            if (actor_isAnimAt(arg0, 0.999f)) {
                mem->unk94--;
                if (mem->unk94 == 0) {
                    changlerboss_setState(arg0, 0xD);
                }
            }
            break;
        case 0x14:
            changlerboss_updatePlayerAim(arg0);
            if (timer_reachedZero(&arg0->unk58)) {
                changlerboss_setState(arg0, 0x15);
            }
            break;
        case 0x15:
            changlerboss_updatePlayerAim(arg0);
            if (actor_isAnimAt(arg0, 0.7f)) {
                func_80108B04(arg0, 1);
            }
            if (actor_isAnimAt(arg0, 0.999f)) {
                mem->unk94--;
                if (mem->unk94 == 0) {
                    changlerboss_setState(arg0, 0xD);
                }
            }
            break;
        case 0x16:
            if (actor_isAnimStopped(arg0)) {
                mem->unk12F = TRUE;
                if (mem->unk96 == 5) {
                    _subaddiedialog_show(arg0->marker, 0x1036, 0x106, arg0->position, 0xB4);
                    changlerboss_setState(arg0, 0x17);
                } else {
                    actor_setMarkerCollisionFlag(arg0, 0);
                    changlerboss_setState(arg0, 0x13);
                }
            }
            break;
        case 0x18:
            if (actor_isAnimStopped(arg0)) {
                changlerboss_setState(arg0, 0x19);
            }
            break;
        case 0x19:
            changlerboss_updateHeight(arg0);
            break;
        case 0x1A:
            changlerboss_updateHeight(arg0);
            if (!mem->unk12B && timer_reachedZero_dupe(&arg0->unk58) && (ml_vec3f_distance_sq(arg0->position, sp48) < 1960000.0f)) {
                _subaddiedialog_show(arg0->marker, rand_iBounded(0, 4) + 0x1037, 0x144, arg0->position, 0xB4);
                changlerboss_setState(arg0, 0x1B);
            }
            break;
        case 0x1D:
            if (actor_isAnimStopped(arg0)) {
                func_80102424(arg0, 0x1E);
            }
            break;
    }
}

extern f32 B_808030B0_changlerboss[3];

s32 changlerboss_actor45D_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_changlerboss_mem *mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0x3D:
            switch (arg2) {
                case 0:
                    changlerboss_spawnChild(arg0);
                    break;
                case 1:
                    changlerboss_spawnProjectile(arg0);
                    break;
                case 2:
                    changlerboss_spawnProjectiles(arg0);
                    break;
                case 3:
                    changlerboss_spawnReward(arg0);
                    break;
            }
            break;
        case 0x2E:
            changlerboss_updateDialogue(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            break;
        case 0xB:
            switch (arg2) {
                case 0x19:
                    event_sendToActorsOfType(0x46C, 7, 0);
                    changlerboss_startCamera(arg0, 0xE, 0x10);
                    return 4;
                case 0xE:
                    mem->unk12B = FALSE;
                    break;
            }
            return 3;
        case 0x40:
            changlerboss_updatePartHit(arg0, ((s32 *)&arg2)[0]);
            break;
        case 0xA:
            if (arg0->unk70_10 == 0x11) {
                changlerboss_setState(arg0, 0x13);
            }
            break;
        case 0x49:
            if (!flag_getValue(FLAG_377_UNK) || _glcutDll_isSpecialCutsceneActive()) {
                changlerboss_spawnBossChild(arg0);
            }
            break;
        case 0x32:
            mem->unk12C = TRUE;
            character_setControlState(character_getActiveIndex(), 2);
            break;
        case 0x95:
            if (!flag_getValue(FLAG_377_UNK)) {
                func_80108B04(arg0, 0);
            }
            if (mem->unk12A) {
                func_800FDC28(1);
                mem->unk12A = FALSE;
            }
            break;
        case 0x96:
            if (!game_isReplayMinigame()) {
                return 0;
            }
            _subaddiedialog_show(arg0->marker, 0xCEB, 0x146, arg0->position, 0xB4);
            break;
        case 0x9F:
            func_800FDC28(0);
            changlerboss_setState(arg0, 0x1C);
            break;
        case 0xA2:
            if (!arg0->unk7C_12 || flag_getValue(FLAG_377_UNK)) {
                return 0;
            }
            if (mem->unk92 == 0) {
                for (i = 0; i < 6; i++) {
                    if (mem->unk1B[i] == 0) {
                        ml_vec3f_copy(B_808030B0_changlerboss, mem->unk3C[i]);
                        event_setPointerArg(B_808030B0_changlerboss);
                        return 1;
                    }
                }
                return 0;
            }
            ml_vec3f_copy(B_808030B0_changlerboss, mem->unk84);
            event_setPointerArg(B_808030B0_changlerboss);
            break;
        case 0x1F:
            changlerboss_drawModel(arg0, ((s32 *)&arg2)[0]);
            break;
        default:
            return 0;
    }
    return 1;
}

void changlerboss_drawModel(Actor *arg0, s32 arg1) {
    s32 i;
    Struct_changlerboss_mem *mem;
    s32 light;
    Actor *child;

    mem = actor_getAdditionalMem(arg0, 0);
    light = 0;
    for (i = 1; i < 0x1B; i++) {
        modelRender_setAppendageVisibility(i, mem->unk0[i]);
    }
    actor_preDraw(arg0);
    if (mem->unk9C != NULL) {
        child = actorList_getFromMarker(mem->unk9C);
        if (child->unk64_16) {
            light = child->unk54s;
        }
    }
    modelRender_setLighting(4, (light & 0xFFFF) | 0x30000, 0, arg0->alpha);
    modelRender_setVertexColors(vtxList_getColorList(arg0->unk60));
}

void changlerboss_actor45D_draw(Actor *arg0, GraphicsBuffers *arg1) {
    Struct_changlerboss_mem *mem;
    ActorMarker *marker;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unkA0 != NULL) {
        func_80101870(actorList_getFromMarker(mem->unkA0), arg1);
    }
    actor_drawWithOnscreenEvent(arg0, (s32)arg1);
    marker = mem->unk9C;
    if (marker != NULL) {
        _subaddieskeleton_tryGetReferencePosition(arg0->marker, 0xB, actorList_getFromMarker(marker)->position);
    }
}

void changlerboss_updatePartHit(Actor *arg0, s32 arg1) {
    Struct_changlerboss_mem *mem;
    s32 part;
    s32 index;

    mem = actor_getAdditionalMem(arg0, 0);
    part = arg0->marker->unk18_17;
    if (flag_getValue(FLAG_377_UNK)) {
        if (arg0->unk70_10 == 0x1A) {
            _subaddiedialog_show(arg0->marker, rand_iBounded(0, 3) + 0x103B, 0x144, arg0->position, 0xB4);
            changlerboss_setState(arg0, 0x1B);
        }
    } else if (mem->unk92 == 0) {
        index = part - 1;
        if ((index >= 0) && (index < 6) && !mem->unk1B[index]) {
            changlerboss_setPartVisibility(arg0, index, 2);
            changlerboss_setState(arg0, 9);
            mem->unk24[index] = 2.0f;
            _subaddieaudioquick_playSound(arg0, arg0->position, D_80802DAC_changlerboss);
            _subaddieaudioquick_playSound(arg0, mem->unk3C[index], D_80802F70_changlerboss);
            if (changlerboss_getRemainingParts(arg0) == 5) {
                actor_setMarkerCollisionFlag(arg0, 0);
                changlerboss_faceOrigin(arg0);
                changlerboss_startCamera(arg0, 0x1E, 0x30);
            }
        }
    } else if (part == 8) {
        mem->unk96--;
        if (mem->unk96 == 0) {
            actor_setMarkerCollisionFlag(arg0, 0);
            changlerboss_setState(arg0, 0x18);
        } else if (mem->unk96 == 5) {
            actor_setMarkerCollisionFlag(arg0, 0);
            changlerboss_faceOrigin(arg0);
            changlerboss_startCamera(arg0, 0x1E, 0x30);
            changlerboss_setState(arg0, 0x16);
            _subaddieaudioquick_playSound(arg0, arg0->position, D_80802DAC_changlerboss);
        } else if (mem->unk96 == 3) {
            changlerboss_setState(arg0, 0x14);
            mem->unk94 = 3;
        } else {
            changlerboss_setState(arg0, 0x16);
            _subaddieaudioquick_playSound(arg0, arg0->position, D_80802DAC_changlerboss);
        }
    }
}

void changlerboss_setState(Actor *arg0, s32 arg1) {
    Struct_changlerboss_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    func_80102424(arg0, arg1);
    switch (arg1) {
        case 2:
            _subaddieaudioquick_playSound(arg0, arg0->position, D_80802DA0_changlerboss);
            func_800FDC28(1);
            changlerboss_startCamera(arg0, 0, 0x30);
            func_80102424(actorList_getFromMarker(mem->unk9C), 2);
            break;
        case 3:
            _chintrotext_queueText(0x18B9, 5, 1, 0);
            arg0->unk58 = 4.0f;
            break;
        case 5:
            arg0->unk58 = rand_fBounded(4.0f, 6.0f);
            break;
        case 6:
        case 0xE:
            if (ml_vec3f_distance_sq(arg0->position, mem->unkA4[mem->unk90].unk0) < 640000.0f) {
                mem->unk90 ^= 1;
            }
            actor_setMarkerCollisionFlag(arg0, 1);
            changlerboss_setMoveSpeed(arg0);
            break;
        case 7:
        case 0xF:
            mem->unk90 ^= 1;
            mem->unk98 = 0.0f;
            break;
        case 0xD:
            arg0->unk58 = rand_fBounded(2.0f, 3.0f);
            break;
        case 8:
            if (changlerboss_getRemainingParts(arg0) < 4) {
                mem->unk94 = 2;
            } else {
                mem->unk94 = 1;
            }
            break;
        case 0xB:
            arg0->unk58 = 2.0f;
            changlerboss_faceOrigin(arg0);
            changlerboss_startCamera(arg0, 0x1C, 0x30);
            func_800D2770(0xFE, 0);
            break;
        case 0xC:
            _subaddiedialog_show(arg0->marker, 0x102B, 0x106, arg0->position, 0xB4);
            break;
        case 0x11:
            arg0->unk58 = 2.0f;
            break;
        case 0x13:
            mem->unk94 = 1;
            break;
        case 0x16:
            actor_setMarkerCollisionFlag(arg0, 0);
            break;
        case 0x14:
            arg0->unk58 = rand_fBounded(1.5f, 2.5f);
            break;
        case 0x18:
            func_800FDC28(0);
            _subaddieaudioquick_playSound(arg0, arg0->position, D_80802F80_changlerboss);
            changlerboss_faceOrigin(arg0);
            changlerboss_startCamera(arg0, 0x16, 0x38);
            break;
        case 0x19:
            _subaddiedialog_show(arg0->marker, 0x1029, 0x106, arg0->position, 0xB4);
            break;
        case 0x1A:
            actor_setMarkerCollisionFlag(arg0, 1);
            arg0->unk58 = rand_fBounded(5.0f, 8.0f);
            break;
        case 0x1B:
        case 0x1C:
            actor_setMarkerCollisionFlag(arg0, 0);
            break;
    }
}

void changlerboss_setPartVisibility(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_changlerboss_mem *mem;
    s32 i;
    s32 j;
    s32 visible;
    s32 value;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk1B[arg1] = arg2;
    for (i = 0; i < 3; i++) {
        j = 0;
        visible = (i == arg2) ? TRUE : FALSE;
        while (D_80802F8C_changlerboss[arg1][i][j] != -1) {
            value = D_80802F8C_changlerboss[arg1][i][j];
            mem->unk0[value] = visible;
            j++;
        }
    }
}

void changlerboss_removeRandomPart(Actor *arg0) {
    Struct_changlerboss_mem *mem;
    s32 index;

    mem = actor_getAdditionalMem(arg0, 0);
    do {
        index = rand_iBounded(0, 6);
    } while (mem->unk1B[index] != 1);
    changlerboss_setPartVisibility(arg0, index, 0);
}

void changlerboss_updateDialogue(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_changlerboss_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0x1027:
        case 0x1028:
            func_800FDC28(5);
            changlerboss_stopCamera(arg0);
            _plcamera_resetBehindCharacter(character_getActiveIndex());
            flag_setValueTrue(FLAG_1AF_RETRY_BOSS_LORD_WOO_FAK_FAK);
            _gcfrontend_markEntryComplete(0x26);
            changlerboss_removeRandomPart(arg0);
            changlerboss_setState(arg0, 6);
            break;
        case 0x1029:
            changlerboss_setState(arg0, 0x1A);
            if (game_isReplayMinigame()) {
                changlerboss_stopCamera(arg0);
                _gcfrontend_resetCurrentAction();
            } else {
                func_80108B04(arg0, 3);
                flag_setValueTrue(FLAG_377_UNK);
            }
            break;
        case 0x102B:
            changlerboss_stopCamera(arg0);
            mem->unk92 = 1;
            changlerboss_setState(arg0, 0xE);
            break;
        case 0x102A:
            changlerboss_stopCamera(arg0);
            changlerboss_removeRandomPart(arg0);
            changlerboss_setState(arg0, 6);
            actor_setMarkerCollisionFlag(arg0, 1);
            break;
        case 0x1036:
            changlerboss_stopCamera(arg0);
            changlerboss_setState(arg0, 0x13);
            actor_setMarkerCollisionFlag(arg0, 1);
            break;
        case 0x1037:
        case 0x1038:
        case 0x1039:
        case 0x103A:
        case 0x103B:
        case 0x103C:
        case 0x103D:
            changlerboss_setState(arg0, 0x1A);
            break;
        case 0x103E:
            mem->unk12D = TRUE;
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

void changlerboss_setMoveSpeed(Actor *arg0) {
    Struct_changlerboss_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    arg0->actorDataf[3] = 10.0f;
    if (mem->unk12F) {
        mem->unk98 = 900.0f;
        return;
    }
    mem->unk98 = 400.0f;
}

s32 changlerboss_updateMoveSpeed(Actor *arg0) {
    Struct_changlerboss_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    arg0->actorDataf[3] = ml_moveTowards_f(arg0->actorDataf[3], mem->unk98, time_getDelta() * 600.0f);
    actor_updateMovement(arg0, 6);
    if (ml_vec3f_distance_sq(arg0->position, mem->unkA4[mem->unk90].unk0) < 160000.0f) {
        if (mem->unk12F) {
            mem->unk12F = FALSE;
            mem->unk98 = 400.0f;
        }
        return TRUE;
    }
    return FALSE;
}

s32 changlerboss_updateAim(Actor *arg0) {
    Struct_changlerboss_mem *mem;
    f32 rotation[2];
    f32 dt;

    mem = actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    ml_getAnglesBetween(arg0->position, mem->unkA4[mem->unk90].unk0, rotation);
    arg0->unk50 = rotation[0];
    arg0->unk54 = rotation[1];
    arg0->rotation[1] = ml_easeAngle(arg0->rotation[1], arg0->unk54, 0.1f, dt * 2.0f, dt * 60.0f);
    arg0->rotation[0] = ml_easeAngle(arg0->rotation[0], arg0->unk50, 0.1f, dt * 2.0f, dt * 60.0f);
    return actor_isNearIdealYaw(arg0, 8.0f);
}

s32 changlerboss_updatePlayerAim(Actor *arg0) {
    Struct_changlerboss_mem *mem;
    f32 rotation[2];
    f32 dt;
    f32 playerPos[3];

    mem = actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    character_getCoords(mem->unk128, playerPos);
    ml_getAnglesBetween(arg0->position, playerPos, rotation);
    arg0->unk50 = rotation[0];
    arg0->unk54 = rotation[1];
    arg0->rotation[1] = ml_easeAngle(arg0->rotation[1], arg0->unk54, 0.1f, dt * 2.0f, dt * 60.0f);
    arg0->rotation[0] = ml_easeAngle(arg0->rotation[0], arg0->unk50, 0.1f, dt * 2.0f, dt * 60.0f);
    return actor_isNearIdealYaw(arg0, 8.0f);
}

void changlerboss_updateHeight(Actor *arg0) {
    Struct_changlerboss_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->position[1] < mem->unkEC.unk0[1]) {
        arg0->position[1] += time_getDelta() * 120.0f;
        if (mem->unkEC.unk0[1] < arg0->position[1]) {
            arg0->position[1] = mem->unkEC.unk0[1];
        }
    }
}

s32 changlerboss_getRemainingParts(Actor *arg0) {
    Struct_changlerboss_mem *mem;
    s32 i;
    s32 count;

    mem = actor_getAdditionalMem(arg0, 0);
    count = 0;
    for (i = 0; i < 6; i++) {
        if (mem->unk1B[i] != 2) {
            count++;
        }
    }
    return count;
}

void changlerboss_queueEvent(Actor *arg0) {
    if (main_getFrameCountBits(3) == 0) {
        func_80108B04(arg0, 2);
    }
}

void changlerboss_spawnChild(Actor *arg0) {
    Struct_changlerboss_mem *mem;
    Actor *child;

    mem = actor_getAdditionalMem(arg0, 0);
    child = actor_spawnChild(0x298, &arg0);
    child->unk3C = arg0->marker;
    mem->unkA0 = child->marker;
    _subaddieDll_updateMarkerTransform(child);
    actor_setDrawListBit(child, 2);
    actor_disableCollision(child);
    child->unk64_16 = FALSE;
    _subaddieskeleton_tryGetReferencePosition(arg0->marker, 0xB, child->position);
}

void *changlerboss_spawnBossChild(Actor *arg0) {
    Struct_changlerboss_mem *mem;
    Actor *child;

    mem = actor_getAdditionalMem(arg0, 0);
    child = actor_spawnChild(0x45E, &arg0);
    actor_setScale(child, arg0->scale);
    child->unk3C = arg0->marker;
    mem->unk9C = child->marker;
    if (_glcutDll_isSpecialCutsceneActive()) {
        func_80102424(child, 2);
    } else if (flag_getValue(FLAG_1AF_RETRY_BOSS_LORD_WOO_FAK_FAK)) {
        func_80102424(child, 3);
    }
    return arg0;
}

void changlerboss_spawnProjectile(Actor *arg0) {
    f32 playerPos[3];
    f32 handPos[3];
    s32 pad;
    Struct_changlerboss_mem *mem;
    Actor *shot;
    f32 speed;

    character_getCoords(((Struct_changlerboss_mem *)actor_getAdditionalMem(arg0, 0))->unk128, playerPos);
    if (_subaddieskeleton_tryGetReferencePosition(arg0->marker, 0xB, handPos)) {
        mem = actor_getAdditionalMem(arg0, 0);
        shot = func_80108528(0x45F, handPos, 0, &arg0);
        ml_getdiff_vec3f(&shot->actorDataf[4], playerPos, shot->position);
        shot->unk6C_0 = mem->unk128;
        if (mem->unk92 == 0) {
            speed = 1000.0f;
        } else {
            speed = ml_map_f(mem->unk96, 1.0f, 3.0f, 2000.0f, 1500.0f);
            shot->unk64_20 = TRUE;
        }
        ml_vec3f_set_length(&shot->actorDataf[4], speed);
        shot->unk3C = arg0->marker;
    }
}

void changlerboss_spawnProjectiles(Actor *arg0) {
    f32 sp8C[3];
    f32 sp80[3];
    Actor *temp_v0;
    s32 i;

    _subaddieskeleton_tryGetReferencePosition(arg0->marker, 0xA, sp80);
    for (i = 0; i < 3; i++) {
        ml_vec3f_copy(sp8C, sp80);
        ml_translateAngleDist_3D(sp8C, arg0->rotation[0] + rand_fBounded(-10.0f, 10.0f), arg0->rotation[1] + rand_fBounded(-10.0f, 10.0f), rand_fBounded(200.0f, 300.0f));
        temp_v0 = func_80108528(0x460, sp8C, 0, &arg0);
        if (temp_v0 != NULL) {
            ml_getdiff_vec3f(&temp_v0->actorDataf[4], temp_v0->position, sp80);
            ml_vec3f_set_length(&temp_v0->actorDataf[4], rand_fBounded(1000.0f, 1400.0f));
            temp_v0->unk3C = arg0->marker;
            actor_setScale(temp_v0, rand_fBounded(0.8f, 1.2f));
        }
    }
}

void changlerboss_spawnReward(Actor *arg0) {
    Struct_changlerboss_mem *mem;
    ActorMarker *item;
    ActorMarker *marker;
    f32 sp30[3];
    f32 *position;

    mem = actor_getAdditionalMem(arg0, 0);
    marker = arg0->marker;
    position = NULL;
    actorMarker_mark_delete(mem->unkA0);
    mem->unkA0 = NULL;
    event_sendToActorByMarker(mem->unk9C, 0x2C, 0);
    mem->unk9C = NULL;
    if (_subaddieskeleton_tryGetReferencePosition(arg0->marker, 0xB, sp30)) {
        position = sp30;
    }
    item = collectable_spawnUncollectedItem(0x25, 1, position, 0, 0);
    arg0 = actorList_getFromMarker(marker);
    if (item != NULL) {
        actorList_getFromMarker(item)->unk70_0 = TRUE;
        changlerboss_switchCamera(arg0, item, 0x19, 0x438);
    }
}

void changlerboss_startCamera(Actor *arg0, s32 arg1, s32 arg2) {
    changlerboss_switchCamera(arg0, arg0->marker, arg1, arg2);
}

void changlerboss_switchCamera(Actor *arg0, ActorMarker *arg1, s32 arg2, s32 arg3) {
    Struct_changlerboss_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk12B) {
        _capod_entrypoint_14();
        arg3 |= 0x2000;
    }
    _capod_entrypoint_13(arg1, arg0->marker, arg2, arg3);
    mem->unk12B = TRUE;
}

void changlerboss_stopCamera(Actor *arg0) {
    Struct_changlerboss_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk12B) {
        _capod_entrypoint_14();
        mem->unk12B = FALSE;
    }
}

void changlerboss_updateHud(Actor *arg0) {
    s32 state = arg0->unk70_10;
    Struct_changlerboss_mem *mem;

    if ((state != 0xB) && (state != 0xC) && (state >= 5) && (state < 0x19)) {
        mem = actor_getAdditionalMem(arg0, 0);
        hud_setItemValue(0xFE, (mem->unk92 == 0) ? changlerboss_getRemainingParts(arg0) : mem->unk96, 0);
    }
}

void changlerboss_updateAttackEffects(Actor *arg0) {
    switch (actor_getAnimIndex(arg0)) {
        case 0x3EC:
            if (actor_isAnimTimerInRange(arg0, 0.25f, 0.8f) && rand_percentChance(0.15f)) {
                changlerboss_spawnMouthParticles(arg0);
            }
            break;
        case 0x330:
            if (actor_isAnimTimerInRange(arg0, 0.25f, 0.75f) && rand_percentChance(0.1f)) {
                changlerboss_spawnMouthParticles(arg0);
            }
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, D_80802FF8_changlerboss, 0.4f);
            break;
        case 0x33F:
            if (actor_isAnimAt(arg0, 0.85f)) {
                changlerboss_spawnMouthParticles(arg0);
            }
            break;
    }
}

void changlerboss_spawnMouthParticles(Actor *arg0) {
    f32 pos[3];
    s32 count;
    s32 emitter;
    f32 scale;

    if (arg0->unk7C_12) {
        _subaddieskeleton_tryGetReferencePosition(arg0->marker, 0xA, pos);
        count = rand_iBounded(1, 3);
        emitter = func_800B53A4(count);
        scale = arg0->scale * 1.3f;
        func_800BABB8(emitter, pos, NULL, 1.0f, D_80803008_changlerboss);
        particleEmitter_setMaxHeight(emitter, pos[1] + 1000.0f);
        particleEmitter_setStartSizeRange(emitter, 0.16f * scale, 0.3f * scale);
        particleEmitter_setAlphaRange(emitter, 0.45f * scale, 0.6f * scale);
        particleEmitter_setSphericalVelocityRange(emitter, -0x4B, arg0->rotation[1] - 75.0f, 0x320, -0x23, arg0->rotation[1] + 75.0f, 0x3E8);
        particleEmitter_emitN(emitter, count);
    }
}

s32 changlerboss_getTargetPlayer(Actor *arg0) {
    s32 temp_v0;
    s32 var_v1;

    temp_v0 = player_findCharacterNotInMask(0x400);
    var_v1 = temp_v0;
    if (temp_v0 == -1) {
        var_v1 = character_getActiveIndex();
    }
    return var_v1;
}

void changlerboss_updateJointPositions(Actor *arg0) {
    s32 i;
    Struct_changlerboss_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 6; i++) {
        _subaddieskeleton_tryGetReferencePosition(arg0->marker, D_80803054_changlerboss[i], mem->unk3C[i]);
    }
    _subaddieskeleton_tryGetReferencePosition(arg0->marker, 0xC, mem->unk84);
}

void changlerboss_spawnPartParticles(Actor *arg0) {
    f32 sp94[3];
    Struct_changlerboss_mem *mem;
    s32 i;
    f32 dt;
    f32 scale;
    s32 emitter;

    dt = time_getDelta();
    mem = actor_getAdditionalMem(arg0, 0);
    actor_getCenterPosition(arg0, sp94);
    sp94[1] -= 600.0f;
    for (i = 0; i < 6; i++) {
        if (mem->unk24[i] > 0.0f) {
            scale = ml_map_f(mem->unk24[i], 0.0f, 2.0f, 0.75f, 1.0f);
            mem->unk24[i] -= dt;
            emitter = func_800B53A4(1);
            func_800BABB8(emitter, mem->unk3C[i], sp94, scale, D_80803060_changlerboss);
            particleEmitter_emitN(emitter, 1);
        }
    }
}

void changlerboss_faceOrigin(Actor *arg0) {
    f32 sp1C[3];

    ml_vec3f_clear(sp1C);
    arg0->rotation[1] = arg0->unk54 = func_80102D78(arg0, sp1C);
    arg0->rotation[0] = arg0->unk50 = 0.0f;
}

void changlerboss_actor45E_init(Actor *arg0) {
    arg0->unk58 = 0.4f;
    arg0->unk7A_14 = 2;
    arg0->unk54s = light_createNew();
}

void changlerboss_actor45E_update(Actor *arg0) {
    switch (arg0->unk70_10) {
        case 1: {
            u32 color[3];
            f32 scale;

            arg0->unk64_16 = FALSE;
            scale = arg0->scale * 0.3f;
            ml_scaleColor(color, D_80803098_changlerboss, 0.3f);
            light_setNearFar(arg0->unk54s, scale * 400.0f, scale * 1000.0f);
            light_setColors(arg0->unk54s, color);
            break;
        }
        case 2: {
            u32 color[3];
            s32 done;
            f32 fade;
            f32 scale;

            done = timer_reachedZero(&arg0->unk58);
            fade = ml_mapEaseInOut_f(arg0->unk58, 0.0f, 0.4f, 1.0f, 0.3f);
            arg0->unk64_16 = TRUE;
            scale = arg0->scale * fade;
            ml_scaleColor(color, D_80803098_changlerboss, fade);
            light_setNearFar(arg0->unk54s, scale * 400.0f, scale * 1000.0f);
            light_setColors(arg0->unk54s, color);
            _subaddiefade_setAlpha(arg0, fade * 255.0f);
            if (done) {
                func_80101FDC(arg0, 3);
            }
            break;
        }
        case 3: {
            f32 scale;

            scale = arg0->scale;
            arg0->unk64_16 = TRUE;
            light_setNearFar(arg0->unk54s, scale * 400.0f, scale * 1000.0f);
            light_setColors(arg0->unk54s, D_80803098_changlerboss);
            break;
        }
    }
    if (arg0->unk54s) {
        light_setPosition(arg0->unk54s, arg0->position);
    }
}

s32 changlerboss_actor45E_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x2C:
            if (arg0->unk54s) {
                arg0->unk54s = _chlightfader_updateLight(arg0->unk54s, 1.0f, 3);
            }
            _subaddiefade_startFadeOut(arg0);
            func_80101FDC(arg0, 4);
            break;
        default:
            return FALSE;
    }
    return TRUE;
}

