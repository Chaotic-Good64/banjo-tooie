#include "ch/boiler/boss.h"

typedef struct BoilerBossStruct1 {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18[3];
    f32 unk24[3];
    f32 unk30[3];
    f32 unk3C[3];
    f32 unk48;
    f32 unk4C[2];
    u8 unk54;
    u8 unk55;
    u8 unk56;
    u8 unk57;
    u8 unk58;
    u8 unk59;
    u8 unk5A;
    u8 unk5B;
    f32 unk5C;
    s32 unk60;
    s16 unk64;
    s16 unk66;
    f32 unk68[2][3];
}BoilerBossStruct1;

typedef struct {
    f32 unk0[4];
    f32 unk10;
    s32 unk14;
} Struct_chboilerboss_actorData;

void chboilerboss_setState(Actor*, s32);
void chboilerboss_spawnParticle(Actor*, f32*);
void chboilerboss_spawnParticlePair(Actor*, f32*);
void chboilerboss_spawnBurst(Actor*, f32*, f32*, s32);
void chboilerboss_spawnSmallParticles(Actor*, f32*);
void chboilerboss_spawnLargeParticles(Actor*, f32*);
void chboilerboss_spawnHitParticles(Actor*, ActorMarker*);
void chboilerboss_updateLinkedIdol(Actor*, s32, f32);
void chboilerboss_showDialog(Actor*, s32, s32);
void chboilerboss_startPhase(Actor*);
void chboilerboss_startCharacterSequence(Actor*);
void chboilerboss_startCharacterCamera(Actor*);
void chboilerboss_updateCameraTarget(Actor*);
void chboilerboss_stopDialogCamera(Actor*);
void chboilerboss_startDialogCamera(Actor*, s32, s32);
void chboilerboss_startCamera(Actor*, s32, s32, ActorMarker*);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chboilerboss_Anim;

void chboilerboss_updateBones(Actor *);
void chboilerboss_actor118_free(Actor* arg0);
void chboilerboss_actor118_init(Actor *);
s32 chboilerboss_actor118_eventHandler(Actor *, ActorEventId, s32);
void chboilerboss_updateHitPart(Actor *arg0);
void chboilerboss_removeAfterDefeat(Actor* arg0);
void chboilerboss_drawModel(Actor *arg0, ModelBin *arg1);
void chboilerboss_handleHit(Actor* arg0, ActorMarker* arg1);
void chboilerboss_handleFatalHit(Actor* arg0, ActorMarker* arg1);
void chboilerboss_updateMorph(Actor *arg0);
void chboilerboss_updateHealth(Actor* arg0);
void chboilerboss_checkDefeat(Actor* arg0);
void chboilerboss_getFrontPosition(Actor* arg0, f32* arg1, f32 arg2);
void chboilerboss_getBackPosition(Actor* arg0, f32* arg1, f32 arg2);
void chboilerboss_spawnChild(Actor* arg0, s32 arg1);
void chboilerboss_spawnDamageParticles(Actor* arg0);
void chboilerboss_spawnSteam(Actor* arg0);
void chboilerboss_updateAttackSounds(Actor* arg0);
void chboilerboss_playImpactSound(Actor* arg0);
void chboilerboss_handleDialogResponse(Actor* arg0, s32 arg1, s32 arg2);
void chboilerboss_updateMeter(Actor* arg0);
void chboilerboss_spawnHitEffect(Actor* arg0);
s32 chboilerboss_updateSequence(Actor* arg0);
void chboilerboss_playMusic(s32 arg0);
s32 chboilerboss_updateDialogCamera(Actor* arg0, s32 arg1, s32 arg2);
void func_800F49A8(s32, s32);
void character_pushOutOfCylinder(u32, f32 *, f32, f32, f32);
void func_80105BAC(Actor *);
void _chintrotext_showPending(s32);

f32 D_80802AA0_chboilerboss[4] = { 380.0f, 600.0f, 200.0f, 180.0f };
s32 D_80802AB0_chboilerboss[7] = { 0x001D0792, 0x00140022, 0x002E0040, 0x0026002B, 0x002D0190, 0x0258000C, 0x004B0000 };

s32 D_80802ACC_chboilerboss[15] = {
    0x001D09DD, 0x00160200, 0x0020B4B4, 0xB4C0002B, 0x01000133, 0x00220033, 0x004C0180, 0x02000015,
    0x000000CC, 0x00190000, 0x0007002C, 0x00000064, 0x00000000, 0x00C80000, 0x00000000,
};

s32 D_80802B08_chboilerboss[3] = { 0x001304F8, 0x00180002, 0x00000000 };
s32 D_80802B14_chboilerboss[3] = { 0x001304B5, 0x00180002, 0x00000000 };
u32 D_80802B20_chboilerboss[5] = { 0x00130417, 0x001636B0, 0x000D00C0, 0x00D90002, 0x00000000 };
s32 D_80802B34_chboilerboss[3] = { 0x001304F5, 0x00180002, 0x00000000 };
s32 D_80802B40_chboilerboss[3] = { 0x001304F6, 0x00180002, 0x00000000 };
f32 D_80802B4C_chboilerboss[3] = { 300.0f, 400.0f, 500.0f };
f32 D_80802B58_chboilerboss = 600.0f;
f32 D_80802B5C_chboilerboss[4][2] = { { 14.0f, 16.0f }, { 12.0f, 14.0f }, { 10.0f, 12.0f }, { 8.0f, 10.0f } };

Struct_chboilerboss_Anim D_80802B7C_chboilerboss[18] = {
    { 0.0f, 0, 0 },
    { 1.0f, 0xC5, 68 },
    { 4.6f, 0xC5, 2 },
    { 1.7f, 0x2C5, 2 },
    { 1.2f, 0x2C6, 1 },
    { 0.75f, 0xC6, 1 },
    { 0.75f, 0xC7, 2 },
    { 3.0f, 0xC3, 2 },
    { 3.0f, 0xC2, 2 },
    { 3.0f, 0xBF, 2 },
    { 3.0f, 0xC4, 2 },
    { 1.2f, 0x2C6, 1 },
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 1.5f, 0xC1, 2 },
    { 1.5f, 0xC0, 2 },
    { 1.6f, 0xBE, 2 },
    { 1.2f, 0x2C6, 1 },
};

ActorData D_80802C0C_chboilerboss = {
    /*0x0*/ 0x7,
    /*0x2*/ 0x118,
    /*0x4*/ 0x650,
    /*0x6*/ 1,
    /*0x8*/ D_80802B7C_chboilerboss,
    /*0xC*/ func_80102EC0,
    /*0x10*/ chboilerboss_updateBones,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x1,
    /*0x26*/ 0x1568,
    /*0x28*/ chboilerboss_actor118_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x80,
    /*0x32*/ 0,
    /*0x34*/ chboilerboss_actor118_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x422,
    /*0x40*/ chboilerboss_actor118_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80802C54_chboilerboss = {
    /*0x0*/ 0x2B,
    /*0x2*/ 0x223,
    /*0x4*/ 0x64D,
    /*0x6*/ 14,
    /*0x8*/ D_80802B7C_chboilerboss,
    /*0xC*/ chboilerboss_updateHitPart,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x40C,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chboilerboss_removeAfterDefeat,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80802C9C_chboilerboss = {
    /*0x0*/ 0x2C,
    /*0x2*/ 0x224,
    /*0x4*/ 0x64C,
    /*0x6*/ 15,
    /*0x8*/ D_80802B7C_chboilerboss,
    /*0xC*/ chboilerboss_updateHitPart,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x40C,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chboilerboss_removeAfterDefeat,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80802CE4_chboilerboss = {
    /*0x0*/ 0x2D,
    /*0x2*/ 0x225,
    /*0x4*/ 0x64F,
    /*0x6*/ 16,
    /*0x8*/ D_80802B7C_chboilerboss,
    /*0xC*/ chboilerboss_updateHitPart,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x40C,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chboilerboss_removeAfterDefeat,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80802D2C_chboilerboss[3] = { 0x001304F7, 0x00180002, 0x00000000 };

s32 D_80802D38_chboilerboss[10] = {
    0x001D0792, 0x00140022, 0x002E0040, 0x0026002B, 0x002D0190, 0x0258000A, 0xFF6A0014, 0xFF6A0096,
    0x00140096, 0x00000000,
};

s32 D_80802D60_chboilerboss[2] = { 0x001304A9, 0x00020000 };
s32 D_80802D68_chboilerboss[8] = { 0x002C0000, 0x00320000, 0x00000064, 0x0000000A, 0xFF6A0000, 0xFF6A0096, 0x00000096, 0x011A0000 };
s32 D_80802D88_chboilerboss[7] = { 0x1010001D, 0x07920014, 0x0022002E, 0x00400019, 0x0026002D, 0x01900258, 0x00000000 };
s32 D_80802DA4_chboilerboss[3] = { 0x000B002D, 0x0037000A, 0x00000000 };
s32 D_80802DB0_chboilerboss[3] = { 0x000B0064, 0x00820032, 0x001E0000 };

s32 D_80802DBC_chboilerboss[17] = {
    0x001D09DD, 0x00160200, 0x00209696, 0x96B4002B, 0x01000133, 0x00220033, 0x004C0180, 0x02000015,
    0x000000CC, 0x00190000, 0x0007002C, 0x00000032, 0x00000000, 0x00640000, 0x000B00B4, 0x00B4000A,
    0xFFFB0000,
};

s32 D_80802E00_chboilerboss[17] = {
    0x001D09DD, 0x00160200, 0x00209696, 0x96B4002B, 0x01000133, 0x00220033, 0x004C0180, 0x02000015,
    0x000000CC, 0x00190000, 0x0007002C, 0x00000032, 0x00000000, 0x00640000, 0x000B0064, 0x0064000A,
    0xFFFB0000,
};

s32 D_80802E44_chboilerboss[10] = {
    0x001D0792, 0x00140005, 0x001E002B, 0x01330180, 0x0022002E, 0x00400026, 0x002B002D, 0x00C80190,
    0x000E0023, 0x002D0000,
};

s32 D_80802E6C_chboilerboss[14] = {
    0x001D09DD, 0x00160200, 0x0020B4B4, 0xB4C0002B, 0x01000133, 0x00220033, 0x004C0180, 0x02000015,
    0x000000CC, 0x00190000, 0x0007002D, 0x006400C8, 0x000E000A, 0x00140000,
};

u32 D_80802EA4_chboilerboss[3] = { 0x001304F9, 0x00180002, 0x00000000 };
u32 D_80802EB0_chboilerboss[5] = { 0x00130416, 0x00163A98, 0x000D00F3, 0x010C0002, 0x00000000 };
u32 D_80802EC4_chboilerboss[3] = { 0x3EB33333, 0x3F333333, 0xBF800000 };
u32 D_80802ED0_chboilerboss[5] = { 0x3E99999A, 0x3F000000, 0x3F2B851F, 0x3F400000, 0xBF800000 };
s32 D_80802EE4_chboilerboss[5] = { 0x001304DC, 0x00163A98, 0x00150000, 0x03000033, 0x00140000 };

s32 D_80802EF8_chboilerboss[26] = {
    0x0810001D, 0x09DD0016, 0x0200002B, 0x08000A00, 0x00220200, 0x02800600, 0x08000015, 0x00000026,
    0x00190000, 0x0007002D, 0x00A000C8, 0x0020C0C0, 0xC080000A, 0xFF38004B, 0xFF3800C8, 0x009600C8,
    0x081A1010, 0x001D0792, 0x0014002D, 0x0384044C, 0x0022004C, 0x00660033, 0x0040001E, 0x00140014,
    0x000D004B, 0x101A0000,
};

s32 D_80802F60_chboilerboss[3] = { 0x00130413, 0x00180002, 0x00000000 };

ActorData* chboilerboss_actor118_getActorData()
{
    return &D_80802C0C_chboilerboss;
}
ActorData* chboilerboss_actor223_getActorData()
{
    return &D_80802C54_chboilerboss;
}
ActorData* chboilerboss_actor224_getActorData()
{
    return &D_80802C9C_chboilerboss;
}
ActorData* chboilerboss_actor225_getActorData()
{
    return &D_80802CE4_chboilerboss;
}
void chboilerboss_actor118_init(Actor *arg0) {
    BoilerBossStruct1 *mem;
    Prop *props[2];
    s32 i;
    s32 j;
    s32 count;
    s32 playerIndex;

    mem = actor_getAdditionalMem(arg0, 0);
    flag_setValueFalse(FLAG2_670_UNK);
    if (flag_getValue(FLAG_086_PROGRESS_DEFEATED_OLD_KING_COAL) && !_glcutDll_isSpecialCutsceneActive()) {
        _chintrotext_showPending(1);
        actor_mark_delete(arg0);
        return;
    }
    arg0->unk5C[2] = ((Struct_chboilerboss_actorData *) arg0->actorData)->unk14 = 0x32;
    arg0->actorDataf[4] = arg0->rotation[1];
    arg0->marker->unk28_13 = arg0->marker->unk28_12 = arg0->marker->unk28_11 = TRUE;
    actor_setPathSpeed(arg0, D_80802B4C_chboilerboss[0]);
    func_80105BAC(arg0);
    actor_setMarkerCollisionFlag(arg0, 0);
    _suexpression_initActorData(arg0, 1, 0x42);
    count = _gccubesearch_findPropsByActorId(0x3DA, props, 2);
    for (i = 0; i < count; i++) {
        for (j = 0; j < count; j++) {
            if (props[j]->unk6_7 - 0x32 == i) {
                break;
            }
        }
        ml_vec3s_to_vec3f(mem->unk68[i], props[j]->position);
    }
    playerIndex = character_getActiveIndex();
    if (_glcutDll_isSpecialCutsceneActive()) {
        func_80102424(arg0, 0x11);
        return;
    }
    if (flag_getValue(FLAG_179_RETRY_BOSS_OLD_KING_COAL)) {
        mem->unk60 = 1;
        mem->unk66 = 1;
        mem->unk56 = 1;
        character_applySwapControlState(playerIndex, 1);
        character_warpToPosition(playerIndex, mem->unk68[1]);
        character_resetDrone(playerIndex);
        chboilerboss_showDialog(arg0, 0xF9E, 0x10F);
        chboilerboss_setState(arg0, 4);
        chboilerboss_playMusic((s32) arg0);
        chboilerboss_startDialogCamera(arg0, 2, 1);
        return;
    }
    mem->unk60 = 0;
    character_applySwapControlState(playerIndex, 1);
    character_warpToPosition(playerIndex, mem->unk68[0]);
    character_resetDrone(playerIndex);
    func_800F49A8(playerIndex, 1);
    character_setDroneCallback(playerIndex, func_8010D5DC, arg0->marker);
    character_droneToPositionAtSpeed(playerIndex, mem->unk68[1], 300.0f);
    _chintrotext_showPending(1);
    chboilerboss_showDialog(arg0, 0xFA8, 0x40);
    chboilerboss_startCamera(arg0, 0x13, 0x20, NULL);
}

void chboilerboss_actor118_free(Actor* arg0) 
{
    _suexpression_free(arg0, 1);
}
void chboilerboss_updateBones(Actor *arg0) {
    BoilerBossStruct1 *mem;
    s32 offset;
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];

    mem = actor_getAdditionalMem(arg0, 0);
    _suexpression_update(actor_getAdditionalMem(arg0, 1), arg0->marker, 0);
    _subaddieskeleton_getReferenceOrActorPosition(arg0->marker, 4, mem->unk0);
    _subaddieskeleton_getReferenceOrActorPosition(arg0->marker, 5, mem->unkC);
    _subaddieskeleton_getReferenceOrActorPosition(arg0->marker, 6, mem->unk18);
    _subaddieskeleton_getReferenceOrActorPosition(arg0->marker, 7, mem->unk3C);
    _subaddieskeleton_getReferenceOrActorPosition(arg0->marker, 8, mem->unk30);
    _subaddieskeleton_getReferenceOrActorPosition(arg0->marker, 9, mem->unk24);
    chboilerboss_updateHealth(arg0);
    chboilerboss_spawnDamageParticles(arg0);
    chboilerboss_updateMeter(arg0);
    chboilerboss_updateSequence(arg0);
    switch (arg0->unk70_10) {
        case 1:
            break;
        case 2:
            chboilerboss_spawnSteam(arg0);
            if (actor_isAnimStopped(arg0)) {
                chboilerboss_setState(arg0, 3);
            }
            chboilerboss_updateAttackSounds(arg0);
            break;
        case 3:
            if (actor_isAnimStopped(arg0)) {
                character_setControlState(character_getActiveIndex(), 0);
                chboilerboss_showDialog(arg0, 0xF97, 0x10E);
                chboilerboss_setState(arg0, 4);
            }
            break;
        case 4:
            break;
        case 5:
            func_80105834(arg0);
            chboilerboss_checkDefeat(arg0);
            chboilerboss_playImpactSound(arg0);
            break;
        case 6:
            func_80105834(arg0);
            chboilerboss_playImpactSound(arg0);
            if (actor_isAnimAt(arg0, 0.2f)) {
                _subaddieaudioquick_playSound(arg0, mem->unk3C, rand_percentChance(0.5f) ? D_80802B34_chboilerboss : D_80802B40_chboilerboss);
            }
            if (actor_isAnimStopped(arg0)) {
                chboilerboss_setState(arg0, 5);
            }
            break;
        case 10:
            if (actor_isAnimStopped(arg0)) {
                chboilerboss_setState(arg0, 5);
            }
            if (actor_isAnimAt(arg0, 0.8f)) {
                offset = 3 - arg0->marker->unk28_11 - arg0->marker->unk28_12 - arg0->marker->unk28_13;
                if (meter_isEmpty(0)) {
                    flag_setValueTrue(FLAG2_670_UNK);
                    chboilerboss_updateLinkedIdol(arg0, 1, 1e10f);
                } else {
                    chboilerboss_updateLinkedIdol(arg0, 1, 5.0f);
                }
                mem->unk48 = rand_fBounded(D_80802B5C_chboilerboss[offset][0], D_80802B5C_chboilerboss[offset][1]);
            }
            _subaddieaudioquick_playAtAnimTime(arg0, mem->unk3C, D_80802D2C_chboilerboss, 0.2f);
            break;
        case 7:
            _suexpression_reset(actor_getAdditionalMem(arg0, 1));
            if (actor_isAnimAt(arg0, 0.5f)) {
                chboilerboss_getFrontPosition(arg0, sp4C, 40.0f);
                particleEmitter_spawnFromCommands(sp4C, mem->unk18, arg0->scale, 8, D_80802AB0_chboilerboss);
                _subaddieaudioquick_playSound(arg0, sp4C, D_80802B14_chboilerboss);
                func_80108B04(arg0, 0x223);
            }
            if (actor_isAnimStopped(arg0)) {
                chboilerboss_setState(arg0, 5);
            }
            _subaddieaudioquick_playAtAnimTime(arg0, mem->unk3C, D_80802B08_chboilerboss, 0.2f);
            break;
        case 8:
            _suexpression_reset(actor_getAdditionalMem(arg0, 1));
            if (actor_isAnimAt(arg0, 0.5f)) {
                chboilerboss_getBackPosition(arg0, sp40, 40.0f);
                particleEmitter_spawnFromCommands(sp40, mem->unk18, arg0->scale, 8, D_80802AB0_chboilerboss);
                _subaddieaudioquick_playSound(arg0, sp40, D_80802B14_chboilerboss);
                func_80108B04(arg0, 0x224);
            }
            if (actor_isAnimStopped(arg0)) {
                chboilerboss_setState(arg0, 5);
            }
            _subaddieaudioquick_playAtAnimTime(arg0, mem->unk3C, D_80802B08_chboilerboss, 0.2f);
            break;
        case 9:
            _suexpression_reset(actor_getAdditionalMem(arg0, 1));
            if (actor_isAnimAt(arg0, 0.3f)) {
                ml_vec3f_copy(sp34, mem->unk18);
                sp34[1] -= 120.0f;
                particleEmitter_spawnFromCommands(mem->unk18, sp34, arg0->scale, 0x10, D_80802D38_chboilerboss);
                _subaddieaudioquick_playSound(arg0, mem->unk18, D_80802B14_chboilerboss);
                func_80108B04(arg0, 0x225);
            }
            if (actor_isAnimStopped(arg0)) {
                chboilerboss_setState(arg0, 5);
            }
            _subaddieaudioquick_playAtAnimTime(arg0, mem->unk3C, D_80802B08_chboilerboss, 0.0f);
            break;
        case 11:
            character_pushOutOfCylinder(character_getActiveIndex(), arg0->position, 340.0f, 0.0f, 300.0f);
            _subaddieDll_offsetActorVerticalBounds(arg0, 8);
            _subaddieaudioloop_update(arg0, arg0->position, 1, D_80802D60_chboilerboss);
            break;
        case 12:
        case 13:
            break;
    }
    chboilerboss_updateCameraTarget(arg0);
}

s32 chboilerboss_actor118_eventHandler(Actor *arg0, ActorEventId arg1, s32 arg2) {
    BoilerBossStruct1 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0x3F:
            chboilerboss_handleHit(arg0, (ActorMarker *) arg2);
            return 1;
        case 0x40:
            chboilerboss_handleFatalHit(arg0, (ActorMarker *) arg2);
            return 1;
        case 0x2E:
            chboilerboss_handleDialogResponse(arg0, ((s16 *) &arg2)[0], ((s16 *) &arg2)[1]);
            return 1;
        case 0x3D:
            chboilerboss_spawnChild(arg0, arg2);
            return 1;
        case 0x90:
            chboilerboss_spawnHitEffect(arg0);
            return 1;
        case 0x32:
            mem->unk64 = 1;
            character_setControlStateWithPosition(character_getActiveIndex(), 2, arg0->position);
            return 1;
        case 0x1F:
            chboilerboss_drawModel(arg0, *(ModelBin **) &arg2);
            return 1;
        case 0xB:
            switch (arg2) {
                case 8:
                    if (game_isReplayMinigame()) {
                        chboilerboss_stopDialogCamera(arg0);
                        _gcfrontend_resetCurrentAction();
                        return 4;
                    }
                    chboilerboss_startCamera(arg0, 0x14, 0x30, NULL);
                    event_sendToActorsOfType(0x46D, 7, 0);
                    return 4;
                case 0x14:
                    chboilerboss_stopDialogCamera(arg0);
                    actor_mark_delete(arg0);
                    return 4;
                case 0x13:
                    chboilerboss_stopDialogCamera(arg0);
                    chboilerboss_startCharacterSequence(arg0);
                    return 4;
                default:
                    return 3;
            }
            return 3;
        case 0x52:
            _gcdialogcamera_setScaledView(D_80802AA0_chboilerboss, arg0->scale);
            return 1;
        case 0x57:
            return chboilerboss_updateDialogCamera(arg0, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 16);
        case 0x95:
            if (mem->unk56) {
                func_800FDC28(1);
                mem->unk56 = 0;
            }
            break;
        case 0x96:
            if (!game_isReplayMinigame()) {
                return 0;
            }
            chboilerboss_showDialog(arg0, 0xCEB, 0x4A);
            return 1;
        case 0x9F:
            func_800FDC28(0);
            chboilerboss_setState(arg0, 4);
            chboilerboss_updateLinkedIdol(arg0, 0, 5.0f);
            mem->unk55 = 0;
            break;
        default:
            return 0;
    }
    return 1;
}

void chboilerboss_drawModel(Actor *arg0, ModelBin *arg1) {
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;

    sp3C = arg0->marker->unk28_13;
    sp38 = arg0->marker->unk28_12;
    sp34 = arg0->marker->unk28_11;
    actor_preDraw(arg0);
    chboilerboss_updateMorph(arg0);
    modelRender_setAppendageVisibility(3, sp34 ? (sp3C ? 0 : 1) : 0);
    modelRender_setAppendageVisibility(4, sp3C);
    modelRender_setAppendageVisibility(5, sp3C);
    modelRender_setAppendageVisibility(6, sp34 ? (sp38 ? 0 : 1) : 0);
    modelRender_setAppendageVisibility(7, sp38);
    modelRender_setAppendageVisibility(8, sp38);
    modelRender_setAppendageVisibility(9, sp34 ? 0 : 1);
    modelRender_setAppendageVisibility(0xA, sp34);
    modelRender_setAppendageVisibility(0xB, sp34);
    if (arg0->marker->unk28_11) {
        sp30 = modelbin_getMorphList(arg1);
        sp2C = actor_getModelVtxList(arg0, arg1);
        sp28 = modelbin_getVtxList(arg1);
        if (func_800AE0E8((s16) arg0->marker->unk10)) {
            _dbmorph_transformVertices(sp30, sp2C, sp28, 1, animMtxList_getFromId((s16) arg0->marker->unk10));
        }
        modelRender_setEnvColorAndAlpha(arg0->unk98, arg0->unk99, arg0->unk9A, 0xFF);
    }
}

void chboilerboss_handleHit(Actor* arg0, ActorMarker* arg1)
{
    BoilerBossStruct1* sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0U);
    chboilerboss_spawnHitParticles(arg0, arg1);
    if (((s32)arg0->unk70_10 < 5) || ((s32)arg0->unk70_10 >= 0xB)) {
        return;
    }
    if (collision_getSourceKind(0) == 7)
    {
        sp1C->unk5C = 1.5f;
        actor_setFlags(arg0, 0x40);
    }
    switch (arg0->unk70_10)
    {
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            break;
        default:
            if (arg0->marker->unk28_11)
            {
                chboilerboss_setState(arg0, 6);
            }
            else
            {
                func_800C4AF0(sp1C->unk3C, rand_percentChance(0.5f) ? &D_80802B34_chboilerboss : &D_80802B40_chboilerboss);
            }
            break;
    }
}

void chboilerboss_updateHud(Actor* arg0)
{
    hud_setItemValue(0xC7U, arg0->unk5C[2], 0U);
}

void chboilerboss_handleFatalHit(Actor* arg0, ActorMarker* arg1)
{
    chboilerboss_spawnHitParticles(arg0,arg1);
    if (meter_isActive(0) != 0)
    {
        func_800CE88C(0, 0);
    }
    ((BoilerBossStruct1*)actor_getAdditionalMem(arg0, 0U))->unk55 = 0;
    chboilerboss_showDialog(arg0, 0xF98, 2);
    chboilerboss_startCamera(arg0, 0x1F, 0x430, 0);
    chboilerboss_setState(arg0, 0xB);
    actor_disableCollision(arg0);
    arg0->unk5C[2] = 0;
    chboilerboss_updateHud(arg0);
    chboilerboss_updateLinkedIdol(arg0, 0, 5.0f);
}
void chboilerboss_setAnimationDuration(Actor *);
void chboilerboss_stopCharacterCamera(Actor *);

void chboilerboss_setState(Actor *arg0, s32 arg1) {
    BoilerBossStruct1 *sp24;
    s32 sp20;

    sp24 = actor_getAdditionalMem(arg0, 0);
    sp20 = 0;
    func_80102424(arg0, arg1);
    chboilerboss_stopCharacterCamera(arg0);
    switch (arg1) {
        case 7:
            chboilerboss_startCamera(arg0, 2, 0x30, NULL);
            chboilerboss_showDialog(arg0, 0xF99, 0x40);
            actor_setMarkerCollisionFlag(arg0, 0);
            break;
        case 8:
            chboilerboss_startCamera(arg0, 4, 0x30, NULL);
            chboilerboss_showDialog(arg0, 0xF9A, 0x40);
            actor_setMarkerCollisionFlag(arg0, 0);
            break;
        case 9:
            chboilerboss_startCamera(arg0, 6, 0x30, NULL);
            chboilerboss_showDialog(arg0, 0xF9B, 0x40);
            actor_setMarkerCollisionFlag(arg0, 0);
            break;
        case 5:
            chboilerboss_setAnimationDuration(arg0);
            sp20 = 1;
            break;
        case 10:
            sp20 = 1;
            break;
        case 2:
            rumble_play(0, 1.6f, 0.25f, 2.0f);
            chboilerboss_playMusic((s32) arg0);
            chboilerboss_startCamera(arg0, 0, 0x20, NULL);
            _chintrotext_queueText(0x18B9, 0, 1, 0);
            sp24->unk60 = 1;
            break;
        case 6:
            sp20 = 1;
            break;
        case 12:
            arg0->unk64_16 = FALSE;
            break;
    }
    sp24->unk58 = sp20;
    chboilerboss_startCharacterSequence(arg0);
}

void chboilerboss_updateMorph(Actor *arg0) {
    BoilerBossStruct1 *mem;
    s32 model;
    f32 timer;
    VertexStore *sp30;
    s32 sp2C;
    s32 sp28;

    if (arg0->marker->unk28_11 && arg0->unk64_16) {
        mem = actor_getAdditionalMem(arg0, 0);
        model = marker_loadModel(arg0->marker);
        timer = actor_getAnimTimer(arg0);
        switch (arg0->unk70_10) {
            case 2:
                if (timer < 0.15f) {
                    mem->unk4C[0] = 6.6666665f * timer;
                } else {
                    mem->unk4C[0] = 1.0f;
                }
                mem->unk4C[1] = mem->unk4C[0];
                break;
            case 6:
                if (timer < 0.5f) {
                    mem->unk4C[0] = timer * 2.0f;
                } else {
                    mem->unk4C[0] = (1.0f - timer) * 2.0f;
                }
                mem->unk4C[1] = mem->unk4C[0];
                break;
            case 7:
            case 8:
            case 9:
                if (timer < 0.15f) {
                    mem->unk4C[0] = 6.6666665f * timer;
                } else {
                    mem->unk4C[0] = 1.0f;
                }
                mem->unk4C[1] = mem->unk4C[0];
                break;
            default:
                mem->unk4C[1] = mem->unk4C[0] = ml_max_f(mem->unk4C[0] - 0.2f, 0.0f);
                break;
        }
        sp28 = modelbin_getMorphList(model);
        sp2C = actor_getMorphVtxBuffer(arg0, model);
        sp30 = modelbin_getVtxList(model);
        _dbmorph_applyTargets(sp28, sp2C, sp30, 1, mem->unk4C);
    }
}

void chboilerboss_updateHealth(Actor* arg0)
{
    if ((s32)arg0->unk70_10 < 0xB)
    {
        if ((s32)arg0->unk70_10 >= 5)
        {
            chboilerboss_updateHud(arg0);
        }
        if ((arg0->unk70_10 != 7) && (arg0->unk70_10 != 8) && (arg0->unk70_10 != 9))
        {
            if (arg0->unk5C[2] < (s32)arg0->actorData[5])
            {
                arg0->actorData[5] = arg0->unk5C[2];
                if (arg0->marker->unk28_13 && ((s32)arg0->actorData[5] < 0x29))
                {
                    chboilerboss_setState(arg0, 7);
                    return;
                }
                if (arg0->marker->unk28_12 && ((s32)arg0->actorData[5] < 0x1F))
                {
                    chboilerboss_setState(arg0, 8);
                    return;
                }
                if (arg0->marker->unk28_11 && ((s32)arg0->actorData[5] < 0x10))
                {
                    chboilerboss_setState(arg0, 9);
                }
            }
        }
    }
}

void chboilerboss_checkDefeat(Actor* arg0)
{
    BoilerBossStruct1* sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0U);
    if ((sp1C->unk55 != 3) && (sp1C->unk48 == 0.0f))
    {
        if (func_800C0638() == 0) 
        {
            chboilerboss_setState(arg0, 0xA);
            if (sp1C->unk54 == 0) 
            {
                chboilerboss_showDialog(arg0, 0xF9C, 0);
                sp1C->unk54++;
            }
        }
    }
}

void chboilerboss_getFrontPosition(Actor* arg0, f32* arg1, f32 arg2) {
    ml_vec3f_copy(arg1, actor_getAdditionalMem(arg0, 0U));
    ml_translateAngleDist(arg1, ml_normalizeAngle_f(arg0->rotation[1] + 90.0f), 15.0f);
    ml_translateAngleDist(arg1, arg0->rotation[1], arg2);
    arg1[1] -= 10.0f;
}

void chboilerboss_getBackPosition(Actor* arg0, f32* arg1, f32 arg2)
{
    ml_vec3f_copy(arg1, ((BoilerBossStruct1*)actor_getAdditionalMem(arg0, 0U))->unkC);
    ml_translateAngleDist(arg1, ml_normalizeAngle_f(arg0->rotation[1] - 90.0f), 15.0f);
    ml_translateAngleDist(arg1, arg0->rotation[1], arg2);
    arg1[1] -= 10.0f;
}

void chboilerboss_spawnChild(Actor* arg0, s32 arg1)
{
    Actor* sp1C;
    s32 offset;

    sp1C = actor_spawnChild(arg1, &arg0);
    sp1C->unk3C = arg0->marker;
    func_80102424(sp1C, sp1C->unk70_10);
    actor_setScale(sp1C, arg0->scale);
    offset = 3 - arg0->marker->unk28_11 - arg0->marker->unk28_12 - arg0->marker->unk28_13;
    actor_setPathSpeed(arg0, D_80802B4C_chboilerboss[offset]);
}

void chboilerboss_spawnDamageParticles(Actor* arg0)
{
    BoilerBossStruct1* sp44;
    s32 sp40;
    u32 sp3C;
    u32 sp38;
    f32 sp2C[3];

    sp44 = actor_getAdditionalMem(arg0, 0U);
    sp40 = arg0->marker->unk28_13;
    sp3C = arg0->marker->unk28_12;
    sp38 = arg0->marker->unk28_11;
    if ((s32)arg0->unk70_10 >= 0xB)
    {
        return;
    }

    if (sp38 && !sp40)
    {
        if (arg0->unk70_10 == 5)
        {
            if (rand_percentChance(0.5f) != 0)
            {
                chboilerboss_getFrontPosition(arg0, sp2C, 75.0f);
                chboilerboss_spawnParticle((s32)arg0, sp2C);
            }
        }
        else if (rand_percentChance(0.15f) != 0)
        {
            chboilerboss_getFrontPosition(arg0, sp2C, 75.0f);
            chboilerboss_spawnParticle(arg0, sp2C);
        }
    }
    if (sp38 && !sp3C)
    {
        if ((arg0->unk70_10) == 5)
        {
            if (rand_percentChance(0.5f) != 0)
            {
                chboilerboss_getBackPosition(arg0, sp2C, 75.0f);
                chboilerboss_spawnParticle(arg0, sp2C);
            }
        }
        else if (rand_percentChance(0.15f) != 0)
        {
            chboilerboss_getBackPosition(arg0, sp2C, 75.0f);
            chboilerboss_spawnParticle(arg0, sp2C);
        }
    }
    if (!sp38 && (arg0->unk70_10 != 9) && rand_percentChance(0.4f))
    {
        ml_vec3f_copy(sp2C, sp44->unk18);
        ml_translateAngleDist(sp2C, arg0->rotation[1], 75.0f);
        chboilerboss_spawnParticlePair(arg0, sp2C);
    }

}

void chboilerboss_spawnSteam(Actor* arg0)
{
    BoilerBossStruct1* sp3C;
    f32 sp30[3];
    f32 sp24[3];

    sp3C = actor_getAdditionalMem(arg0, 0U);
    if ((actor_getAnimTimer(arg0) < 0.7f) && (rand_percentChance(0.4f) != 0))
    {
        ml_vec3f_copy(sp30, arg0->position);
        sp30[1] += 30.0f;
        chboilerboss_spawnSmallParticles(arg0, sp30);
    }
    if (actor_isAnimAt(arg0, 0.0f) != 0)
    {
        ml_vec3f_copy(sp30, arg0->position);
        sp30[1] -= 250.0f;
        chboilerboss_spawnBurst(arg0, arg0->position, sp30, 0);
    }
    if (actor_isAnimAt(arg0, 0.45f) != 0) 
    {
        ml_vec3f_copy(sp24, sp3C->unk24);
        sp24[1] = arg0->position[1];
        ml_vec3f_copy(sp30, sp24);
        sp30[1] -= 100.0f;
        chboilerboss_spawnBurst(arg0, sp24, sp30, 1);
    }
    if (actor_isAnimAt(arg0, 0.65f) != 0)
    {
        ml_vec3f_copy(sp24, sp3C->unk30);
        sp24[1] = arg0->position[1];
        ml_vec3f_copy(sp30, sp24);
        sp30[1] -= 100.0f;
        chboilerboss_spawnBurst(arg0, sp24, sp30, 1);
    }
    if (actor_isAnimAt(arg0, 0.85f) != 0)
    {
        ml_vec3f_copy(sp24, sp3C->unk30);
        sp24[1] = arg0->position[1] + 25.0f;
        chboilerboss_spawnLargeParticles(arg0, sp24);
    }
}

void chboilerboss_spawnParticle(Actor* arg0, f32* arg1) {
    particleEmitter_spawnFromCommands(arg1, NULL, 1.0f, 1, D_80802ACC_chboilerboss);
}

void chboilerboss_spawnParticlePair(Actor* arg0, f32* arg1) {
    s32 sp24;
    s32 temp_v0;

    temp_v0 = func_800B53A4(1);
    sp24 = temp_v0;
    func_800BABB8(temp_v0, arg1, NULL, 1.0f, D_80802ACC_chboilerboss);
    func_800BABB8(sp24, arg1, NULL, 1.0f, D_80802D68_chboilerboss);
}

void chboilerboss_spawnBurst(Actor* arg0, f32* arg1, f32* arg2, s32 arg3)
{
    s32 sp24;

    sp24 = func_800BABB8(0, arg1, arg2, arg0->scale, D_80802D88_chboilerboss);

    func_800BABB8(sp24, arg1, arg2, arg0->scale, arg3 != 0 ? D_80802DA4_chboilerboss : D_80802DB0_chboilerboss);
    particleEmitter_emitN(sp24, 0x10);
}
void chboilerboss_spawnSmallParticles(Actor* arg0, f32* arg1) {
    particleEmitter_spawnFromCommands(arg1, NULL, arg0->scale, 4, D_80802DBC_chboilerboss);
}
void chboilerboss_spawnLargeParticles(Actor* arg0, f32* arg1) {
    particleEmitter_spawnFromCommands(arg1, NULL, arg0->scale, 8, D_80802E00_chboilerboss);
}
void chboilerboss_spawnHitParticles(Actor* arg0, ActorMarker* arg1) {
    f32 sp34[3];
    f32 sp28[3];
    f32 sp20[2];

    actorMarker_getPosition(arg1, sp34);
    ml_getAnglesBetween(sp34, arg0->position, sp20);
    ml_getOffsetFromRotation(sp28, sp20, 40.0f);
    ml_vec3f_add(sp28, sp34);
    particleEmitter_spawnFromCommands(sp34, sp28, 0.7f, 6, D_80802E44_chboilerboss);
    particleEmitter_spawnFromCommands(sp34, sp28, 1.0f, 3, D_80802E6C_chboilerboss);
}
void chboilerboss_updateAttackSounds(Actor* arg0)
{
    BoilerBossStruct1* sp24;

    sp24 = actor_getAdditionalMem(arg0, 0U);
    if ((_subaddieaudioquick_playAtAnimTime(arg0, sp24->unk3C, D_80802EA4_chboilerboss, 0.1f) == 0) && ((_subaddieaudioquick_playAtAnimTime(arg0, sp24->unk24, D_80802B20_chboilerboss, 0.65f) != 0) || (_subaddieaudioquick_playAtAnimTime(arg0, sp24->unk30, D_80802B20_chboilerboss, 0.88f) != 0)))
    {
        func_800E1610(0, 10.0f, 0.9f, arg0->position);
        rumble_playEven(0, 1.0f, 0.3f);
    }
}
void chboilerboss_playImpactSound(Actor* arg0)
{
    BoilerBossStruct1* sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0U);
    if ((_subaddieaudioquick_playAtAnimTime(arg0, sp1C->unk24, D_80802B20_chboilerboss, 0.0f) != 0) || (_subaddieaudioquick_playAtAnimTime(arg0, sp1C->unk30, D_80802B20_chboilerboss, 0.5f) != 0)) {
        func_800E1610(0, 15.0f, 0.6f, arg0->position);
        rumble_playEven(0, 0.5f, 0.2f);
    }
}
void chboilerboss_handleDialogResponse(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp2C;
    s32 pad;

    switch (arg1)
    {
    case 0xF97:
    case 0xF9E:
        chboilerboss_startPhase(arg0);
        return;
    case 0xF99:
    case 0xF9A:
    case 0xF9B:
        actor_setMarkerCollisionFlag(arg0, 1);
        chboilerboss_stopDialogCamera(arg0);
        chboilerboss_startCharacterSequence(arg0);
        return;
    case 0xF98:
        sp2C = arg0->position[1] + 200.0f;
        //This can surely be done more cleanly
        _chbaddiesetup_addCallbackWithFiveArgs(&_spawnQueue_bundleWithYaw_f32, 5, ((s32*)arg0->position)[0], ((s32*)&sp2C)[0], ((s32*)arg0->position)[2], ((s32*)arg0->rotation)[1]);
        _chexploder_queueModelAtPosition(arg0, 0x795, arg0->position, arg0->rotation[1], arg0->scale, 3);
        func_800FDC28(0U);
        chboilerboss_setState(arg0, 0xC);
        return;
    case 0xCEB:
        if (arg2 > 0)
        {
            _gcfrontend_resetAction();
            return;
        }
        _gcfrontend_resetCurrentAction();
        return;
    }
}

void chboilerboss_setAnimationDuration(Actor* arg0)
{
    f32 fv1;
    f32 sp18;
    sp18 = actor_getStateDuration(arg0, arg0->unk70_10);
    fv1 = D_80802B58_chboilerboss / actor_getPathSpeed(arg0);
    actor_setAnimDuration(arg0, sp18 * fv1);
}
void chboilerboss_removeAfterDefeat(Actor* arg0) 
{
    if (flag_getValue(FLAG_086_PROGRESS_DEFEATED_OLD_KING_COAL)) 
    {
        actor_mark_delete(arg0);
    }
}
void chboilerboss_playPartSound(Actor *);

void chboilerboss_updateHitPart(Actor *arg0) {
    Actor *temp_v0;

    if (!arg0->unk64_20) {
        temp_v0 = actorList_getFromMarker(arg0->unk3C);
        switch (arg0->unk6C_9) {
        case 0x223:
            temp_v0->marker->unk28_13 = FALSE;
            temp_v0->marker->unk18_1 = (s32)temp_v0->marker->unk18_1 | 1;
            break;
        case 0x224:
            temp_v0->marker->unk28_12 = FALSE;
            temp_v0->marker->unk18_1 = (s32)temp_v0->marker->unk18_1 | 2;
            break;
        case 0x225:
            temp_v0->marker->unk28_11 = FALSE;
            temp_v0->marker->unk18_1 = (s32)temp_v0->marker->unk18_1 | 4;
            break;
        }
        arg0->unk64_20 = TRUE;
    }
    if (actor_isAnimStopped(arg0)) {
        _subaddiefade_startFadeOut(arg0);
    }
    chboilerboss_playPartSound(arg0);
}

void chboilerboss_playPartSound(Actor* arg0) {

    switch (arg0->unk6C_9)
    {
        case 0x223:
        case 0x224:
            _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, D_80802EB0_chboilerboss, D_80802EC4_chboilerboss);
            return;
        case 0x225:
            _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, D_80802EB0_chboilerboss, D_80802ED0_chboilerboss);
            return;
    }
}
void chboilerboss_updateMeter(Actor* arg0)
{
    BoilerBossStruct1* sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0U);
    if (timer_reachedZero(&sp1C->unk5C))
    {
        actor_clearFlags(arg0, 0x40);
    }
    timer_reachedZero(&sp1C->unk48);
    switch (sp1C->unk55)
    {
        case 0:
            if (meter_isActive(0) != 0)
            {
                func_800CE88C(0, 0);
                return;
            }
            return;
        case 1:
            func_800CE8D8(0, 150.0f, 0x96);
            func_800CE88C(0, 1);
            sp1C->unk55 = 2U;
            return;
        case 2:
            if (meter_isEmpty(0) != 0)
            {
                sp1C->unk55 = 3U;
                func_800C4AF0(NULL, D_80802EE4_chboilerboss);
                chboilerboss_setState(arg0, 0xA);
                chboilerboss_showDialog(arg0, 0xF9D, 0);
            }
            break;
    }
}

void chboilerboss_updateLinkedIdol(Actor* arg0, s32 arg1, f32 arg2)
{
    Actor* temp_v0;
    if (arg0->unk3C == NULL)
    {
        temp_v0 = _subaddiefind_findNearestActor(arg0->position, 0x321, -1, 0);
        if (temp_v0 != NULL)
        {
            arg0->unk3C = temp_v0->marker;
        }
        else
        {
            return;
        }
    }

    temp_v0 = actorList_getFromMarker(arg0->unk3C);
    if (arg1 != 0)
    {
        _chboilerid_startWaveState(temp_v0, arg2);
    }
    else
    {
        _chboilerid_setWaveState(temp_v0);
    }
    ml_vec3f_copy(temp_v0->actorDataf, arg0->position);

}
void chboilerboss_spawnHitEffect(Actor* arg0)
{
    Actor* temp_s0;

    temp_s0 = actorList_getFromMarker(event_getPointerArg());
    _chexploder_setScaledCollisionRadius(actorList_getFromMarker(event_getPointerArg()), 0x4B);
    chboilerboss_startCamera(arg0, 8, 0x30, temp_s0->marker);
    _subaddieaudioquick_playSound(arg0, arg0->position, D_80802F60_chboilerboss);
    func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80802EF8_chboilerboss);
    if (game_isReplayMinigame() == 0)
    {
        collectable_spawnItem(0xBU, TYPE_1_JIGGY, arg0->position, 1U, NULL);
    }
    flag_setValueTrue(FLAG_086_PROGRESS_DEFEATED_OLD_KING_COAL);
    flag_setValueFalse(FLAG2_670_UNK);
}

void chboilerboss_showDialog(Actor* arg0, s32 arg1, s32 arg2)
{
    arg2 |= 0x104;
    _subaddiedialog_show(arg0->marker, arg1, arg2, arg0->position, 0x42);
}
s32 chboilerboss_updateSequence(Actor* arg0)
{
    BoilerBossStruct1* temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0U);
    if ((temp_v0->unk60 == 0) && (temp_v0->unk64 != 0))
    {
        chboilerboss_setState(arg0, 2);
    }
    return 0;
}

void chboilerboss_startPhase(Actor* arg0)
{
    BoilerBossStruct1* sp24;

    sp24 = actor_getAdditionalMem(arg0, 0U);
    chboilerboss_stopDialogCamera(arg0);
    playerCamera_start();
    chboilerboss_setState(arg0, 5);
    actor_setMarkerCollisionFlag(arg0, 1);
    sp24->unk55 = 1;
    sp24->unk48 = D_80802B5C_chboilerboss[0][0] * 0.5f;
    sp24->unk60 = 2;
    flag_setValueTrue(FLAG_179_RETRY_BOSS_OLD_KING_COAL);
    _gcfrontend_markEntryComplete(0x24);
    actor_enableCollision(arg0);
    func_800FDC28(3U);
}
void chboilerboss_playMusic(s32 arg0)
{
    func_800FDC28(0x1);
}

void chboilerboss_startCharacterSequence(Actor* arg0)
{
    BoilerBossStruct1* sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0U);
    if ((sp1C->unk57 == 0) && (sp1C->unk58 != 0) && (sp1C->unk59 == 0))
    {
        chboilerboss_startCharacterCamera(arg0);
        sp1C->unk58 = 0;
    }
}
void chboilerboss_startCharacterCamera(Actor* arg0)
{
    BoilerBossStruct1* sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0U);
    if (sp1C->unk57 == 0) {
        character_setCameraOverrideState(character_getActiveIndex(), 0x14);
        sp1C->unk57 = 1;
    }
    chboilerboss_updateCameraTarget(arg0);
}

void chboilerboss_stopCharacterCamera(Actor* arg0) 
{
    BoilerBossStruct1* sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0U);
    if (sp1C->unk57 != 0)
    {
        character_clearCameraOverrideState(character_getActiveIndex());
        sp1C->unk57 = 0;
    }
}

void chboilerboss_updateCameraTarget(Actor* arg0)
{
    BoilerBossStruct1* sp34;
    f32 sp28[3];

    sp34 = actor_getAdditionalMem(arg0, 0U);
    if (sp34->unk57 != 0)
    {
        if (_plcamera_getCameraState(character_getActiveIndex()) != 0x14)
        {
            sp34->unk57 = 0;
            return;
        }
        ml_vec3f_copy(sp28, arg0->position);
        sp28[1] += 400.0f;
        _plcamera_setTargetParams(character_getActiveIndex(), sp28, 0.0f);
        camera_turnTowards(camera_getPlayerCamera(character_getCameraIndex(character_getActiveIndex())), sp28);
    }
}

s32 chboilerboss_updateDialogCamera(Actor* arg0, s32 arg1, s32 arg2)
{
    if (_gcdialogcamera_isDialogStateDifferent(arg1, arg2) != 0)
    {
        if (((BoilerBossStruct1*)actor_getAdditionalMem(arg0, 0U))->unk59 != 2)
        {
            chboilerboss_startDialogCamera(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void chboilerboss_stopDialogCamera(Actor* arg0) {
    BoilerBossStruct1* sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0U);
    if (sp1C->unk59 != 0) {
        _capod_entrypoint_3(0U);
        sp1C->unk59 = 0;
    }
}
void chboilerboss_startDialogCamera(Actor* arg0, s32 arg1, s32 arg2)
{
    BoilerBossStruct1* sp24;

    sp24 = actor_getAdditionalMem(arg0, 0U);
    switch (sp24->unk59)
    {
        case 0:
            _capod_entrypoint_2(arg0->marker, 0x14U, 0);
        case 1:
            _capod_entrypoint_8(1);
            sp24->unk59 = 2;
            _gcdialogcamera_setScaledView(D_80802AA0_chboilerboss, arg0->scale);
            _gcdialogcamera_setFocusPosition(arg0->position);
            _gcdialogcamera_setFocusRotation(arg0->rotation);
            _gcdialogcamera_updatePlayerCamera();
        case 2:
            _capod_entrypoint_7(arg1, arg2);
            return;
    }
}
void chboilerboss_startCamera(Actor* arg0, s32 arg1, s32 arg2, ActorMarker* arg3)
{
    BoilerBossStruct1* sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0U);
    if (arg3 == 0)
    {
        arg3 = arg0->marker;
    }
    switch (sp1C->unk59)
    {
        case 0:
            _capod_entrypoint_2(arg0->marker, 0x14U, arg2);
        case 2:
            sp1C->unk59 = 1;
        case 1:
            _capod_entrypoint_6(arg3, arg1, arg2);
            return;
    }
}
