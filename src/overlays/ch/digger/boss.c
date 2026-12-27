#include "ch/digger/boss.h"

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
	s16 unk8;
	s16 unkA;
	f32 unkC;
	f32 unk10;
	f32 unk14;
	f32 unk18;
	f32 unk1C;
	f32 unk20;
	u8 unk24;
	u8 unk25;
	u8 unk26;
	u8 unk27;
	s16 unk28;
	s16 unk2A;
	f32 unk2C;
	f32 unk30;
	f32 unk34;
	f32 unk38;
	f32 unk3C;
	u8 unk40;
	u8 unk41;
	u8 unk42;
	u8 unk43;
	u16 unk44;
	s16 unk46;
	u8 unk48;
	u8 unk49;
	u8 unk4A;
	u8 unk4B;
	f32 unk4C;
	u8 unk50;
	u8 unk51;
	u8 unk52;
	u8 unk53;
	u8 unk54;
	u8 unk55;
	u8 unk56;
	u8 unk57;
	u8 unk58;
	u8 unk59;
	u8 unk5A;
	u8 unk5B;
	u8 unk5C;
	u8 unk5D;
	u8 unk5E;
	u8 unk5F;
	f32 unk60;
	s32 unk64;
	u8 unk68;
	u8 unk69;
	s16 unk6A;
	s16 unk6C;
	s16 unk6E;
	f32 unk70;
	f32 unk74;
	u8 unk78;
	u8 unk79;
	u8 unk7A;
	u8 unk7B;
	s16 unk7C;
	s16 unk7E;
    s16 unk80;
    s16 unk82;
	f32 unk84;
	s16 unk88;
	s16 unk8A;
	s16 unk8C;
	s16 unk8E;
	f32 unk90;
	s16 unk94;
	s16 unk96;
	f32 unk98;
	f32 unk9C;
    s16 unkA0;
	u8 unkA2;
	u8 unkA3;
	u8 unkA4;
	u8 unkA5;
	u8 unkA6;
	u8 unkA7;
	f32 unkA8[3];
	f32 unkB4[3];
	f32 unkC0;
	f32 unkC4;
	ActorMarker* unkC8;
	u8 unkCC;
	u8 unkCD;
	u8 unkCE;
	u8 unkCF;
	f32 unkD0;
	ActorMarker* unkD4;
	u8 unkD8;
	u8 unkD9;
	u8 unkDA;
	u8 unkDB;
	s32 unkDC;
	f32 unkE0;
	ActorMarker* unkE4;
	UNKD_80127F10* unkE8;
	UNKD_80127F10* unkEC;
	UNKD_80127F10* unkF0;
	UNKD_80127F10* unkF4;
    f32 unkF8;
    u8 unkFC[4];
    s32 unk100;
    s32 unk104;
    s32 unk108;
    OptionState unk10C;
}DiggerBossAdditionalMem0;//Size 0x10C + the option state I guess

struct unk30Struct {
	s32 unk0;
	s16 unk4;
	s16 unk6;
	f32 unk8;
	f32 unkC[3];
	u8 unk18;
	u8 unk19;
	u8 unk1A;
	u8 unk1B;
};

typedef struct {
	ActorMarker* unk0;
	u8 unk4;
	u8 unk5;
	u8 unk6;
	u8 unk7;
	u8 unk8;
	u8 unk9;
	u8 unkA;
	u8 unkB;
	u8 unkC;
	u8 unkD;
	u8 unkE;
	u8 unkF;
	f32 unk10;
	f32 unk14;
	s16 unk18;
	u8 unk1A;
	u8 unk1B;
	f32 unk1C;
	f32 unk20; //Theres an array with elements of size 0x1C in here somewhere
	u8 unk24;
	u8 unk25;
	u8 unk26;
	u8 unk27;
	f32 unk28;
	f32 unk2C;
	struct unk30Struct unk30[4];
	u8 unkA0;
	u8 unkA1;
	u8 unkA2;
	u8 unkA3;
	s16 unkA4;
	u8 unkA6;
	u8 unkA7;
	s32 unkA8;
	s32 unkAC;
	ActorMarker* unkB0[4];
	f32 unkC0[2];
	f32 unkC8[2];
	s16 unkD0[2];
	f32 unkD4[3];
	f32 unkE0;
	u8 unkE4[4];
	s32 unkE8;
}Hag1AdditionalMem0;//Size 0xEC

s32 _gcnewoption_getAnswerIndex(OptionState*);
s32 _subaddiefind_countActorsByPropId(s32);
void _sucoaster_clearFlag(Actor*);
void _chdiggerboss_handleDialogEnded(s32, ActorMarker*);
s32 dustEmitter_spawnPuff(f32*, s32, s32*, s32, f32, f32, s32, s32, s32);
void func_800CEA38(s32, s32);
s32 graphics_updatePointProjection(u8, s32, s32, f32*);
void event_setFloatArg(f32);

void chdiggerboss_setState(Actor*, s32);
void chdiggerboss_setAppendageVisible(Actor*, s32, s32);
void chdiggerboss_setBodyState(Actor*, s32);
void chdiggerboss_onSpawn(Actor*);
s32 chdiggerboss_getEncounterFlag(Actor*, s32);
s32 chdiggerboss_markEncounterFlag(Actor*, s32);
s32 chdiggerboss_isEncounterComplete(Actor*, s32);
Actor* chdiggerboss_getPartner(Actor*);
s32 chdiggerboss_findAvailablePlayer(Actor*);
s32 chdiggerboss_isModelDrawEnabled(Actor*);
void chdiggerboss_getAttackPosition(Actor*, f32*);
s32 chdiggerboss_getRemainingCount(void);
Actor* chdiggerboss_getLinkedActor(Actor*);
s32 chdiggerboss_updateDialogStateCamera(Actor*, s32, u32);
s32 chdiggerboss_stopDialogCamera(Actor*);
void chdiggerboss_updateDialogCamera(Actor*, s32, s32);
void chdiggerboss_startActorCamera(Actor*, s32, s32);
void chdiggerboss_switchActorCamera(Actor*, ActorMarker*, s32, s32);
void chdiggerboss_setDialogCamera(Actor*);
s32 chdiggerboss_handleEncounterEvent(Actor*, s32);
void func_80802BE0_chdiggerboss(Actor*, f32);
void chdiggerboss_setPlayerCameraTarget(Actor*);
void func_80802CDC_chdiggerboss(Actor*);
s32 chdiggerboss_updateAnswerMenu(Actor*);
void func_80802EF8_chdiggerboss(Actor*);
void chdiggerboss_startAttack(Actor*, s32);
void chdiggerboss_startAnswerSequence(Actor*, s32, s32);
void chdiggerboss_initAnswerMenu(Actor*, OptionState*, s32, s32);
void chdiggerboss_setAnswerOptions(Actor*);
u8* chdiggerboss_getAnswerBitset(Actor*, s32, s32*);
s32 chdiggerboss_markAnswerUsed(Actor*, s32);
s32 chdiggerboss_isAnswerUsed(u8*, s32);
void chdiggerboss_setAnswerUsed(s32, s32, s32);
void chdiggerboss_setEncounterState(Actor*, s32, s32);
void chdiggerboss_setPartnerState(Actor*, s32, s32);
void chdiggerboss_updateEncounterState(Actor*, s32, s32);
void func_80803BE8_chdiggerboss(Actor*, s32, s32);
void func_80803DC8_chdiggerboss(Actor*, s32, s32);
void func_80803E10_chdiggerboss(Actor*);
void chdiggerboss_setAudioPitch(Actor*);
void chdiggerboss_freeAttackAudio(Actor*);
void chdiggerboss_updateAudioPitch(Actor*);
void chdiggerboss_setEngineSoundMode(Actor*, s32);
void chdiggerboss_playTimedEffects(Actor*, s32, s32);
void chdiggerboss_spawnElectricParticles(Actor*, f32, s32*);
void chdiggerboss_pushPlayerFromCone(Actor*);
s32 chdiggerboss_hasCrossedThresholdDown(f32, f32, f32);
void chdiggerboss_pushPlayerFromRearCone(Actor*);
void func_80804784_chdiggerboss(Actor*);
void chdiggerboss_updateGlowRotation(Actor*);
void chdiggerboss_freeAudioSource(Actor*);
void chdiggerboss_applyGlowRotation(Actor*);
void func_80804A50_chdiggerboss(Actor*, s32);
void chdiggerboss_initLights(Actor*, s32, s32);
void chdiggerboss_updateLights(Actor*, s32);
void chdiggerboss_initAppendageLights(Actor*);
void chdiggerboss_drawLight(Actor*);
void chdiggerboss_drawAppendageModel(Actor*, GraphicsBuffers*);
void chdiggerboss_setAppendageState(Actor*, s32, GraphicsBuffers*);
void chdiggerboss_freeAppendageLights(Actor*);
void chdiggerboss_updateCollision(Actor*, s32, s32);
void func_808056B8_chdiggerboss(Actor*);
void chdiggerboss_updateAppendageLights(Actor*);
void func_808059A4_chdiggerboss(Actor*);
void chdiggerboss_freeAttackSound(Actor*);
void chdiggerboss_setSpinState(Actor*, s32);
s32 chdiggerboss_updateSpinAttack(Actor*);
void chdiggerboss_spawnSpinParticle(Actor*, f32);
void chdiggerboss_updateCounterAttack(Actor*, s32);
s32 func_80805DF4_chdiggerboss(Actor*);
void chdiggerboss_pausePartnerMovement(Actor*);
s32 chdiggerboss_isFacingPlayer(Actor*);
s32 chdiggerboss_turnPartnerTowardPlayer(Actor*, s32, f32);
void chdiggerboss_updateTurnSound(Actor*, s32);
void chdiggerboss_applyPartnerBoneOffsets(Actor*, s32, s32);
void chdiggerboss_stopBoneSound(Actor*);
void chdiggerboss_freeImpactSound(Actor*);
s32 chdiggerboss_startQuestionAttack(Actor*);
void chdiggerboss_updateQuestionAttack(Actor*, s32, u8*);
void chdiggerboss_prepareQuestionPlayer(Actor*);
void chdiggerboss_setupQuestionAttack(Actor*, s32);
void chdiggerboss_spawnQuestionProjectile(Actor*, s32);
void chdiggerboss_handleDamage(Actor*, s32);
void func_80806EE4_chdiggerboss(Actor*, s32);
s32 chdiggerboss_setupProjectileAttack(Actor*);
void chdiggerboss_updateProjectileMenu(Actor*, s32, s16*);
void chdiggerboss_buildAnswerOptions(Actor*, s32);
void func_80807640_chdiggerboss(Actor*);
void chdiggerboss_freeElectricSound(Actor*);
void chdiggerboss_updateCollisionState(Actor*, s32);
void chdiggerboss_meterEmpty(Actor*, s32, f32);
s32 chdiggerboss_updateFinalEncounter(Actor*, s32);
void func_80807B18_chdiggerboss(Actor*);
void func_80807B4C_chdiggerboss(Actor*);
void chdiggerboss_handleDialogChoice(Actor*);
void chdiggerboss_setEncounterPhase(Actor*, s32);
void chdiggerboss_setPartnerPhase(Actor*);
void chdiggerboss_initMoveSound(Actor*, s32);
void func_80807FD8_chdiggerboss(Actor*);
void chdiggerboss_stopMoveSound(Actor*);
void chdiggerboss_updateElectricTrail(Actor*);
void func_808080C0_chdiggerboss(Actor*, s32);
void chdiggerboss_spawnElectricTrail(Actor*);
void chdiggerboss_spawnSoundParticles(Actor*);
void chdiggerboss_freeLoopSound(Actor*);
void chdiggerboss_startPartnerAttack(Actor*, s32);
void func_80808560_chdiggerboss(Actor*);
void chdiggerboss_spawnAttackAppendage(Actor*, s32);
Actor* chdiggerboss_getAppendageActor(Actor*);
void chdiggerboss_handleProjectileHit(Actor*, s32);
void chdiggerboss_setAppendageMode(Actor*);
void chdiggerboss_initElectricArcState(Actor*);
void chdiggerboss_spawnElectricArcs(Actor*);
void chdiggerboss_initElectricAttack(Actor*);
void chdiggerboss_setElectricArcState(Actor*, s32);
void chdiggerboss_spawnElectricArc(Actor*, Actor*, s32);
void chdiggerboss_updateElectricState(Actor*);
void chdiggerboss_startElectricAttack(Actor*);
void chdiggerboss_resetElectricState(Actor*, s32, f32, f32*);
void chdiggerboss_updateElectricMeshLoops(Actor*);
void chdiggerboss_setElectricState(Actor*, s32, s32);
void chdiggerboss_finishEncounter(Actor*);
s32 chdiggerboss_isPartnerAttackComplete(Actor*);
s32 chdiggerboss_updatePartnerAttack(Actor*);
void chdiggerboss_handleExplosionEvent(Actor*);
void chdiggerboss_spawnExplosionEffects(Actor*);

extern s32 D_80809C60_chdiggerboss;
extern s32 D_80809C70_chdiggerboss;
extern s32 D_80809C80_chdiggerboss;
extern s32 D_80809C90_chdiggerboss;
extern s32 D_80809CA0_chdiggerboss;
extern s32 D_80809CB0_chdiggerboss;
extern s32 D_80809CC0_chdiggerboss;
extern s32 D_80809CD0_chdiggerboss;
extern s32 D_80809CE0_chdiggerboss;
extern s32 D_80809CF0_chdiggerboss;
extern s32 D_80809D00_chdiggerboss;
extern u32 D_80809DB8_chdiggerboss;
extern u32 D_80809DCC_chdiggerboss;
extern u32 D_80809DE4_chdiggerboss;
extern u32 D_80809DFC_chdiggerboss;
extern u32 D_80809E10_chdiggerboss;
extern s32 D_80809E24_chdiggerboss;
extern u32 D_80809E38_chdiggerboss;
extern s16 D_80809ED4_chdiggerboss[];
extern s16 D_80809EE0_chdiggerboss[];
extern u16 D_80809EE4_chdiggerboss[];
extern u32 D_80809F04_chdiggerboss;
extern f32 D_80809F10_chdiggerboss[3];
extern f32 D_80809F1C_chdiggerboss[3];
extern u16 D_80809F28_chdiggerboss[][2];
extern s32 D_80809F34_chdiggerboss;
extern s32 D_80809F3C_chdiggerboss;
extern s32 D_80809F40_chdiggerboss;
extern s32 D_80809F44_chdiggerboss;
extern s32 D_80809F5C_chdiggerboss;
extern s32 D_80809F74_chdiggerboss;
extern s32 D_80809F88_chdiggerboss;
extern s32 D_80809F98_chdiggerboss;
extern s32 D_80809FB0_chdiggerboss;
extern s32 D_80809FC0_chdiggerboss;
extern s32 D_80809FD0_chdiggerboss;
extern s32 D_80809FE0_chdiggerboss;
extern s32 D_8080A028_chdiggerboss;
extern f32 D_8080A038_chdiggerboss;
extern s32 D_8080A040_chdiggerboss;
extern s16 D_8080A058_chdiggerboss[4];
extern s16 D_8080A060_chdiggerboss[4];
extern s32 D_8080A06C_chdiggerboss[][3];
extern f32 D_8080A084_chdiggerboss[3];
extern f32 D_8080A090_chdiggerboss[3];
extern f32 D_8080A09C_chdiggerboss[3];
extern f32 D_8080A0A8_chdiggerboss[3];
extern s32 D_8080A0EC_chdiggerboss;
extern s16 D_8080A104_chdiggerboss;
extern s16 D_8080A11C_chdiggerboss[];
extern s32 D_8080A140_chdiggerboss;
extern s32 D_8080A150_chdiggerboss;
extern s32 D_8080A154_chdiggerboss;
extern s32 D_8080A160_chdiggerboss;
extern s32 D_8080A16C_chdiggerboss;
extern f32 D_8080A1AC_chdiggerboss[];
extern f32 D_8080A1BC_chdiggerboss[];
extern f32 D_8080A1CC_chdiggerboss[];
extern f32 D_8080A1DC_chdiggerboss[3];
extern f32 D_8080A1E8_chdiggerboss[3];
extern s16 D_8080A1F4_chdiggerboss[3];
extern s16 D_8080A1FC_chdiggerboss[3];
extern s16 D_8080A1FE_chdiggerboss[][4];
extern s16 D_8080A200_chdiggerboss[][4];
extern s16 D_8080A202_chdiggerboss[][4];
extern s16 D_8080A204_chdiggerboss[][4];
extern s16 D_8080A206_chdiggerboss[][4];
extern f32 D_8080A208_chdiggerboss[][2];
extern s32 D_8080A22C_chdiggerboss;
extern s32 D_8080A240_chdiggerboss;
extern s32 D_8080A250_chdiggerboss;
extern s32 D_8080A25C_chdiggerboss;
extern s32 D_8080A294_chdiggerboss[];
extern s32 D_8080A2B8_chdiggerboss[];
extern f32 B_8080A300_chdiggerboss[3];
void chdiggerboss_spawnChildActor(Actor* arg0, s32 arg1);
void chdiggerboss_spawnElectricArcActors(Actor *arg0, s32 arg1);
void chdiggerboss_handleElectricHit(Actor* arg0, ActorMarker* arg1);
void chdiggerboss_getRandomAnswer(OptionState* arg0);
void chdiggerboss_handleDialogResult(s32 arg0);
void chdiggerboss_setAppendageLightState(Actor* arg0, s32 arg1, s32 arg2);
void chdiggerboss_updateLightVisibility(Actor* arg0);
void chdiggerboss_spawnOffsetSpinParticle(Actor *arg0, s32 arg1, f32 *arg2, f32 arg3);
Actor* func_80806D84_chdiggerboss(Actor* arg0);
void chdiggerboss_restoreQuestionCamera(Actor* arg0);
void chdiggerboss_updateProjectileAttack(Actor *this);
s32 chdiggerboss_getAnswerBits(Actor* arg0);

//Grunty
void chdiggerboss_updateAnimationSounds(Actor* arg0)
{
    switch (actor_getAnimIndex(arg0))
    {
        case 0x435:
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, &D_80809DB8_chdiggerboss, 0.3f);
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, &D_80809DCC_chdiggerboss, 0.8f);
            return;
        case 0x43B:
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, &D_80809DB8_chdiggerboss, 0.5f);
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, &D_80809DCC_chdiggerboss, 0.85f);
            return;
        case 0x436:
            if (actor_isAnimStopped(arg0) != 0)
            {
                chdiggerboss_setState(arg0, 5);
                return;
            }
        default:
            return;
        case 0x437:
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, &D_80809DE4_chdiggerboss, 0.6f);
            return;
        case 0x440:
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, &D_80809DFC_chdiggerboss, 0.6f);
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, &D_80809E10_chdiggerboss, 0.85f);
            if (actor_isAnimAt(arg0, 0.5f) != 0)
            {
                ((DiggerBossAdditionalMem0*)actor_getAdditionalMem(chdiggerboss_getPartner(arg0), 0U))->unk7 = 1;
            }
            break;
    }
}

//Grunty
void chdiggerboss_setState(Actor* arg0, s32 arg1)
{
    func_80102424(arg0, arg1);
    if (actor_getAnimIndex(arg0) != 0)
    {
        arg0->unk64_16 = 1;
    }
    else
    {
        arg0->unk64_16 = 0;
    }
    if (arg0->unk3C != NULL)
    {
        chdiggerboss_setAppendageVisible(chdiggerboss_getPartner(arg0), 5, (arg0->unk64_16) == 0);
    }
}

//Hag-1
void chdiggerboss_updateEncounterAnimation(Actor* arg0)
{
	Hag1AdditionalMem0* sp3C;
    s32 pad[2];
    sp3C = actor_getAdditionalMem(arg0, 0U);
    switch (actor_getAnimIndex(arg0))
    {
        case 0x42D:
            sp3C->unkA0 = _subaddieaudioloop_setActive(sp3C->unkA0, arg0->position, actor_isAnimTimerInRange(arg0, 0.2f, 0.9f), &D_80809E24_chdiggerboss, arg0->unk70_0);
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, &D_80809E38_chdiggerboss, 0.85f);
            if (actor_isAnimStopped(arg0) != 0) {
                chdiggerboss_setAppendageVisible(arg0, 1, 0);
                chdiggerboss_setAppendageVisible(arg0, 2, 0);
                chdiggerboss_setBodyState(arg0, 0x13);
                return;
            }
        default:
            return;
        case 0x42E:
            if (actor_isAnimStopped(arg0) != 0) {
                sp3C->unk6 = 1;
                chdiggerboss_setBodyState(arg0, 1);
                chdiggerboss_setEngineSoundMode(arg0, 1);
                return;
            }
            break;
        case 0x429:
        case 0x42B:
            sp3C->unkA0 = _subaddieaudioloop_setActive(sp3C->unkA0, arg0->position, actor_isAnimTimerInRange(arg0, 0.0f, 0.6f), &D_80809E24_chdiggerboss, arg0->unk70_0);
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, &D_80809E38_chdiggerboss, 0.65f);
            return;
        case 0x42F:
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, &D_80809DB8_chdiggerboss, 0.3f);
            _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, &D_80809DCC_chdiggerboss, 0.8f);
            if (actor_isAnimStopped(arg0) != 0) {
                sp3C->unk5 = 1;
                chdiggerboss_setBodyState(arg0, 1);
                chdiggerboss_setEncounterPhase(chdiggerboss_getLinkedActor(arg0), 1);
            }
            break;
    }
}

void chdiggerboss_setBodyState(Actor* arg0, s32 arg1)
{
    s32 pad;
    DiggerBossAdditionalMem0* sp20;

    sp20 = actor_getAdditionalMem(chdiggerboss_getLinkedActor(arg0), 0U);
    func_80102424(arg0, arg1);
    switch (actor_getAnimIndex(arg0))
    {
        case 0x429:
            chdiggerboss_setAppendageVisible(arg0, 3, 1);
            chdiggerboss_setAppendageVisible(arg0, 1, 1);
            return;
        case 0x42B:
            sp20->unk80 = 1;
            chdiggerboss_setAppendageVisible(arg0, 4, 1);
            chdiggerboss_setAppendageVisible(arg0, 2, 1);
            return;
        case 0x42D:
            sp20->unk80 = 0;
            return;
    }
}

extern ActorData D_80809E44_chdiggerboss;
ActorData* chdiggerboss_entrypoint_0() //Grunty
{
    return &D_80809E44_chdiggerboss;
}
//0xC 80800A4C
//0x14 80800508
//0x28 808019A8
//0x34 808008F8
//0x40 80801A04

extern ActorData D_80809E8C_chdiggerboss; //Hag-1
ActorData* chdiggerboss_getActorData() 
{
    return &D_80809E8C_chdiggerboss;
}
//0xC 808023D8
//0x14 80800650
//0x28 80802550
//0x34 8080233C
//0x40 808025D4

//Grunty Draw
void chdiggerboss_actor343_draw(Actor* arg0, GraphicsBuffers* arg1)
{
    s32 temp_v0;

    temp_v0 = actor_getDrawListIndex();
    if (temp_v0 != 0)
    {
        if (temp_v0 == 3)
        {
            _gcnewoption_draw(&((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk10C, arg1);
        }
    }
    else
    {
        actor_drawModelWithCallback(arg0, actor_sendOnscreenEvent);
    }
}

void chdiggerboss_drawAppendages(Actor* arg0, s32 arg1)
{
    DiggerBossAdditionalMem0* temp_s2;
    s32 index;
    temp_s2 = actor_getAdditionalMem(arg0, 0U);
    actor_preDraw(arg0);
    for (index = 0; index < 1; index++)
    {
        modelRender_setAppendageVisibility(D_80809EE0_chdiggerboss[index], temp_s2->unkFC[index]);
    }
}

//Grunty
void func_808005DC_chdiggerboss(Actor* arg0, s32 arg1)
{
    chdiggerboss_applyPartnerBoneOffsets(arg0, animMtxList_getBoneOverrides(actor_getAnimMtxList(arg0)), arg1);
}

//Grunty
void func_80800618_chdiggerboss(Actor* arg0, s32 arg1, s32 arg2)
{
    ((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unkFC[arg1] = arg2;
}

//Hag-1 Draw
void chdiggerboss_drawBossModel(Actor* arg0, GraphicsBuffers* arg1)
{
    switch (actor_getDrawListIndex())
    {
        case 1:
            func_800DF830(0);
            modelRender_setEnvAlpha(0xC0);
            modelRender_drawModelToBuffer(arg1, arg0->position, arg0->rotation, arg0->scale, NULL, asset_load(0x959));
            return;
        case 0:
            actor_drawModelWithCallback(arg0, actor_sendOnscreenEvent);
            return;
        case 2:
            chdiggerboss_drawAppendageModel(arg0, arg1);
            return;
    }
}

void chdiggerboss_drawHagOne(Actor* arg0, void* arg1) {
	Hag1AdditionalMem0* temp_s2;
    s32 index;
    temp_s2 = actor_getAdditionalMem(arg0, 0U);
    actor_preDraw(arg0);
    if (actor_getAnimIndex(arg0) == 0)
    {
        arg1 = modelbin_getSkeleton(arg1);
        animMtxList_buildById(arg0->marker->unk10, arg1, subaddietaxi_newBoneTransform());
        modelRender_setAnimMtxList(actor_getAnimMtxList(arg0));
    }
    for (index = 0; index < 6; index++)
    {
        modelRender_setAppendageVisibility(D_80809ED4_chdiggerboss[index], temp_s2->unkE4[index]);
    }
    modelRender_setAppendageVisibility(1, 0);
    modelRender_setAppendageVisibility(2, 0);
    modelRender_setAppendageVisibility(3, 0);
    modelRender_setAppendageVisibility(4, 0);
}

void chdiggerboss_applyBoneMotion(Actor* arg0, s32 arg1)
{
	Hag1AdditionalMem0* sp2C;
    s32 temp_v0;

    sp2C = actor_getAdditionalMem(arg0, 0U);
    temp_v0 = actor_getBoneOverrides(arg0->marker, 0xCU);
    chdiggerboss_playTimedEffects(arg0, temp_v0, arg1);
    chdiggerboss_initLights(arg0, temp_v0, arg1);
    chdiggerboss_setElectricState(arg0, temp_v0, arg1);
    if (sp2C->unk5 != 0) {
        boneList_addRotation(temp_v0, 0x52U, 1.0f, -129.0f, 0.0f, 0.0f);
    }
    if (sp2C->unk6 != 0) {
        boneList_addTranslation(temp_v0, 0x50, 1.0f, 0, 0.5f, 0.0f);
    }
}

//Hag-1
void chdiggerboss_setAppendageVisible(Actor* arg0, s32 arg1, s32 arg2)
{
    ((Hag1AdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unkE4[arg1] = arg2;
}

//Grunty
void chdiggerboss_initEncounter(Actor* arg0)
{
    GameFlag temp_v0;
    MapId temp_s0;
    s32 var_s0;
    DiggerBossAdditionalMem0* temp_s0_2;

    temp_s0 = map_getCurrent();
    if (flag_getValue(FLAG_043_PROGRESS_DEFEATED_HAG_1) != 0)
    {
        actor_mark_delete(arg0);
        return;
    }
    if ((temp_s0 == MAP_15D_CK_CAULDRON_KEEP) && (map_getReturnMap() != 6))
    {
        actor_mark_delete(arg0);
        return;
    }
    for (var_s0 = 0; var_s0 < 0xF; var_s0++)
    {
        temp_v0 = chdiggerboss_getEncounterFlag(arg0, var_s0);
        if ((temp_v0 != FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG) && (flag_getValue(temp_v0) != 0))
        {
            chdiggerboss_markEncounterFlag(arg0, var_s0);
        }
    }
    arg0->unk74_17 = 0;
    temp_s0_2 = actor_resizeAdditionalMem(arg0, 0U, _gcnewoption_getSize() + 0x10C);
    actor_setMarkerCollisionFlag(arg0, 0);
    actor_setFlags(arg0, 0x40);
    actor_setScale(arg0, 0.25f);
    temp_s0_2->unk2 = 0x64;
    actor_setDrawListMask(arg0, 1U);
    func_80803BE8_chdiggerboss(arg0, 1, 1);
    func_80802CDC_chdiggerboss(arg0);
    func_80802BE0_chdiggerboss(arg0, 1.0f);
    flag_setValueFalse(FLAG3_A4F_UNK);
    flag_setValueFalse(FLAG3_A50_UNK);
}

//Grunty Update
void chdiggerboss_update(Actor* arg0)
{
	DiggerBossAdditionalMem0* sp44;
	s32 pad[3];
	Actor* sp34;
	Actor* sp30;
	s32 sp2C;
	s32 pad2;
	Actor* sp24;
	s32 sp20;

	sp44 = actor_getAdditionalMem(arg0, 0U);
	chdiggerboss_updateAnimationSounds(arg0);
	chdiggerboss_isFacingPlayer(arg0);
	chdiggerboss_handleDialogChoice(arg0);
	switch (sp44->unk0)
	{
		case 0x2:
			if (actor_isAnimStopped(arg0) != 0)
			{
				chdiggerboss_setEncounterState(arg0, 0x171E, 0x10E);
				func_80803BE8_chdiggerboss(arg0, 3, 8);
			}
			break;
		case 0x4:
			if (actor_isAnimStopped(arg0) != 0)
			{
				if (chdiggerboss_markEncounterFlag(arg0, 0) == 0)
				{
					func_80803BE8_chdiggerboss(arg0, 5, 1);
					chdiggerboss_startActorCamera(arg0, 0x2D, 0x20);
					chdiggerboss_setEncounterState(arg0, 0x1720, 0x14C);
				}
				else
				{
					func_800FDC28(0x14U);
					chdiggerboss_setSpinState(arg0, 6);
				}
			}
			break;
		case 0x6:
			if (chdiggerboss_updateSpinAttack(arg0) != 0)
			{
				chdiggerboss_startAttack(arg0, 7);
			}
			break;
		case 0x7:
			if (actor_isAnimStopped(arg0) != 0)
			{
				if (chdiggerboss_markEncounterFlag(arg0, 1) == 0)
				{
					func_80803BE8_chdiggerboss(arg0, 8, 5);
					chdiggerboss_setEncounterState(arg0, 0x172E, 0x10E);
				}
				else {
					chdiggerboss_startAnswerSequence(arg0, 9, 0);
				}
			}
			break;
		case 0x9:
			if (chdiggerboss_updateAnswerMenu(arg0) != 0)
			{
				chdiggerboss_updateQuestionAttack(arg0, 0xA, &D_80809C60_chdiggerboss);
			}
			break;
		case 0xA:
			switch (chdiggerboss_startQuestionAttack(arg0))
			{
			case 1:
				chdiggerboss_updateDialogCamera(arg0, 3, 1);
				func_80803BE8_chdiggerboss(arg0, 0xB, 3);
				break;
			case 2:
				func_80803BE8_chdiggerboss(arg0, 8, 8);
				chdiggerboss_updateDialogCamera(arg0, 3, 1);
				chdiggerboss_setEncounterState(arg0, 0x1731, 0x10E);
				break;
			}
			break;
		case 0xB:
			if (actor_isAnimStopped(arg0) != 0)
			{
				chdiggerboss_setSpinState(arg0, 6);
			}
			break;
		case 0xC:
			if (actor_isAnimStopped(arg0) != 0)
			{
				if (chdiggerboss_markEncounterFlag(arg0, 5) == 0)
				{
					func_80803BE8_chdiggerboss(arg0, 0xD, 1);
					chdiggerboss_startActorCamera(arg0, 0x30, 0x20);
					chdiggerboss_setEncounterState(arg0, 0x1721, 0x14C);
				}
				else
				{
					chdiggerboss_setSpinState(arg0, 0xE);
				}
			}
			break;
		case 0xE:
			if (chdiggerboss_updateSpinAttack(arg0) != 0) {
				chdiggerboss_startAttack(arg0, 0xF);
			}
			break;
		case 0xF:
			if (actor_isAnimStopped(arg0) != 0) {
				chdiggerboss_startAnswerSequence(arg0, 0x11, 0);
			}
			break;
		case 0x11:
			if (chdiggerboss_updateAnswerMenu(arg0) != 0) {
				chdiggerboss_updateQuestionAttack(arg0, 0x12, &D_80809C70_chdiggerboss);
			}
			break;
		case 0x12:
			switch (chdiggerboss_startQuestionAttack(arg0))
			{
			case 1:
				chdiggerboss_updateDialogCamera(arg0, 3, 1);
				func_80803BE8_chdiggerboss(arg0, 0x13, 3);
				break;
			case 2:
				func_80803BE8_chdiggerboss(arg0, 0x10, 8);
				chdiggerboss_updateDialogCamera(arg0, 3, 1);
				chdiggerboss_setEncounterState(arg0, 0x1732, 0x10E);
				break;
			}
			break;
		case 0x13:
			if (actor_isAnimStopped(arg0) != 0) {
				chdiggerboss_setSpinState(arg0, 0xE);
			}
			break;
		case 0x14:
			if (actor_isAnimStopped(arg0) != 0) {
				if (chdiggerboss_markEncounterFlag(arg0, 6) == 0) {
					func_80803BE8_chdiggerboss(arg0, 0x15, 1);
					chdiggerboss_startActorCamera(arg0, 0x33, 0x20);
					chdiggerboss_setEncounterState(arg0, 0x1723, 0x14C);
				}
				else {
					chdiggerboss_setBodyState(chdiggerboss_getPartner(arg0), 0xE);
					chdiggerboss_updateProjectileMenu(arg0, 0x16, &D_80809CF0_chdiggerboss);
				}
			}
			break;
		case 0x16:
			if (chdiggerboss_setupProjectileAttack(arg0) != 0) {
				chdiggerboss_startAttack(arg0, 0x17);
			}
			break;
		case 0x17:
			if (actor_isAnimStopped(arg0) != 0) {
				chdiggerboss_startAnswerSequence(arg0, 0x19, 1);
			}
			break;
		case 0x19:
			if (chdiggerboss_updateAnswerMenu(arg0) != 0) {
				chdiggerboss_updateQuestionAttack(arg0, 0x1A, &D_80809C80_chdiggerboss);
			}
			break;
		case 0x1A:
			switch (chdiggerboss_startQuestionAttack(arg0))
			{
			case 1:
				chdiggerboss_updateDialogCamera(arg0, 3, 1);
				func_80803BE8_chdiggerboss(arg0, 0x1B, 3);
				break;
			case 2:
				chdiggerboss_updateDialogCamera(arg0, 3, 1);
				func_80803BE8_chdiggerboss(arg0, 0x1C, 3);
				break;
			}
			break;
		case 0x1B:
			if (actor_isAnimStopped(arg0) != 0) {
				chdiggerboss_updateProjectileMenu(arg0, 0x16, &D_80809CF0_chdiggerboss);
			}
			break;
		case 0x1C:
			if (actor_isAnimStopped(arg0) != 0) {
				if (chdiggerboss_markEncounterFlag(arg0, 7) == 0) {
					func_80803BE8_chdiggerboss(arg0, 0x1D, 1);
					chdiggerboss_startActorCamera(arg0, 0x37, 0x20);
					chdiggerboss_setEncounterState(arg0, 0x1724, 0x14C);
					chdiggerboss_setAppendageVisible(chdiggerboss_getPartner(arg0), 3, 1);
				}
				else {
					chdiggerboss_setBodyState(chdiggerboss_getPartner(arg0), 0x10);
					chdiggerboss_updateProjectileMenu(arg0, 0x1E, &D_80809D00_chdiggerboss);
				}
			}
			break;
		case 0x1E:
			if (chdiggerboss_setupProjectileAttack(arg0) != 0) {
				chdiggerboss_startAttack(arg0, 0x1F);
			}
			break;
		case 0x1F:
			if (actor_isAnimStopped(arg0) != 0) {
				chdiggerboss_startAnswerSequence(arg0, 0x21, 1);
			}
			break;
		case 0x21:
			if (chdiggerboss_updateAnswerMenu(arg0) != 0) {
				chdiggerboss_updateQuestionAttack(arg0, 0x22, &D_80809C90_chdiggerboss);
			}
			break;
		case 0x22:
			switch (chdiggerboss_startQuestionAttack(arg0)) {
			case 1:
				chdiggerboss_updateDialogCamera(arg0, 3, 1);
				func_80803BE8_chdiggerboss(arg0, 0x23, 3);
				break;
			case 2:
				chdiggerboss_updateDialogCamera(arg0, 3, 1);
				func_80803BE8_chdiggerboss(arg0, 0x24, 3);
				break;
			}
			break;
		case 0x23:
			if (actor_isAnimStopped(arg0) != 0) {
				chdiggerboss_updateProjectileMenu(arg0, 0x1E, &D_80809D00_chdiggerboss);
			}
			break;
		case 0x24:
			if (actor_isAnimStopped(arg0) != 0) {
				if (chdiggerboss_markEncounterFlag(arg0, 8) == 0) {
					func_80803BE8_chdiggerboss(arg0, 0x25, 1);
					chdiggerboss_startActorCamera(arg0, 0x36, 0x20);
					chdiggerboss_setEncounterState(arg0, 0x1725, 0x14C);
				}
				else {
					chdiggerboss_setBodyState(chdiggerboss_getPartner(arg0), 0x12);
					func_80803BE8_chdiggerboss(arg0, 0x26, 1);
					chdiggerboss_stopDialogCamera(arg0);
				}
			}
			break;
		case 0x26:
			sp34 = chdiggerboss_getPartner(arg0);
			if (actor_getAnimIndex(sp34) == 0) {
				chdiggerboss_updateCollision(sp34, 0, 1);
				chdiggerboss_updateCollision(sp34, 3, 1);
				chdiggerboss_updateCounterAttack(arg0, 0x27);
			}
			break;
		case 0x27:
			if (func_80805DF4_chdiggerboss(arg0) != 0) {
				if (sp44->unk2 != 0x32) {
					chdiggerboss_startAttack(arg0, 0x28);
				}
				else {
					chdiggerboss_meterEmpty(arg0, 0x2D, 10.0f);
				}
			}
			break;
		case 0x28:
			if (actor_isAnimStopped(arg0) != 0) {
				chdiggerboss_startAnswerSequence(arg0, 0x2A, 2);
			}
			break;
		case 0x2A:
			if (chdiggerboss_updateAnswerMenu(arg0) != 0) {
				chdiggerboss_updateQuestionAttack(arg0, 0x2B, &D_80809CA0_chdiggerboss);
			}
			break;
		case 0x2B:
			if (chdiggerboss_startQuestionAttack(arg0) != 0) {
				chdiggerboss_updateDialogCamera(arg0, 3, 1);
				func_80803BE8_chdiggerboss(arg0, 0x2C, 3);
			}
			break;
		case 0x2C:
			if (actor_isAnimStopped(arg0) != 0) {
				chdiggerboss_meterEmpty(arg0, 0x2D, 10.0f);
				if (chdiggerboss_markEncounterFlag(arg0, 9) == 0) {
					chdiggerboss_setEncounterState(arg0, 0x1727, 0x106);
				}
			}
			break;
		case 0x2D:
			chdiggerboss_updateFinalEncounter(arg0, 0x27);
			break;
		case 0x2E:
			if (actor_isAnimStopped(arg0) != 0) {
				character_setControlState(character_getActiveIndex(), 0);
				chdiggerboss_setEncounterState(arg0, 0x1733, 0x10E);
				func_80803BE8_chdiggerboss(arg0, 0x30, 8);
			}
			break;
		case 0x2F:
			if (actor_isAnimStopped(arg0) != 0) {
				chdiggerboss_updateCounterAttack(arg0, 0x31);
			}
			break;
		case 0x31:
			if (func_80805DF4_chdiggerboss(arg0) != 0) {
				if (sp44->unk2 != 0x28) {
					chdiggerboss_startAttack(arg0, 0x32);
				}
				else {
					chdiggerboss_meterEmpty(arg0, 0x37, 8.0f);
				}
			}
			break;
		case 0x32:
			if (actor_isAnimStopped(arg0) != 0) {
				chdiggerboss_startAnswerSequence(arg0, 0x34, 2);
			}
			break;
		case 0x33:
			if (chdiggerboss_updateAnswerMenu(arg0) != 0) {
				chdiggerboss_updateQuestionAttack(arg0, 0x35, &D_80809CB0_chdiggerboss);
			}
			break;
		case 0x34:
			if (chdiggerboss_updateAnswerMenu(arg0) != 0) {
				chdiggerboss_updateQuestionAttack(arg0, 0x35, &D_80809CB0_chdiggerboss);
			}
			break;
		case 0x35:
			if (chdiggerboss_startQuestionAttack(arg0) != 0) {
				chdiggerboss_updateDialogCamera(arg0, 3, 1);
				func_80803BE8_chdiggerboss(arg0, 0x36, 3);
			}
			break;
		case 0x36:
			if (actor_isAnimStopped(arg0) != 0) {
				chdiggerboss_meterEmpty(arg0, 0x37, 8.0f);
			}
			break;
		case 0x37:
			chdiggerboss_updateFinalEncounter(arg0, 0x31);
			break;
		case 0x38:
			if (actor_isAnimStopped(arg0) != 0) {
				character_setControlState(character_getActiveIndex(), 0);
				if (chdiggerboss_markEncounterFlag(arg0, 0xC) == 0) {
					chdiggerboss_startActorCamera(arg0, 0x3C, 0x20);
					chdiggerboss_setEncounterState(arg0, 0x1734, 0x14C);
				}
				else {
					sp30 = chdiggerboss_getPartner(arg0);
					func_80804A50_chdiggerboss(sp30, 0);
					for (sp2C = 0; sp2C < 4; sp2C++) {
						chdiggerboss_updateCollision(sp30, sp2C, 2);
					}
					chdiggerboss_setEngineSoundMode(sp30, 4);
					chdiggerboss_updateDialogCamera(arg0, 3, 1);
					chdiggerboss_setEncounterState(arg0, 0x1729, 0x10E);
				}
				func_80803BE8_chdiggerboss(arg0, 0x39, 8);
			}
			break;
		case 0x3A:
			switch (chdiggerboss_startQuestionAttack(arg0))
			{
			case 1:
				chdiggerboss_updateQuestionAttack(arg0, 0x3A, &D_80809CC0_chdiggerboss);
				break;
			case 2:
				func_80803BE8_chdiggerboss(arg0, 0x3B, 8);
				if (chdiggerboss_markEncounterFlag(arg0, 0xD) == 0) {
					chdiggerboss_startActorCamera(arg0, 0x40, 0x20);
					chdiggerboss_setEncounterState(arg0, 0x172A, 0x14C);
				}
				else {
					chdiggerboss_setBodyState(chdiggerboss_getPartner(arg0), 0x14);
					chdiggerboss_updateQuestionAttack(arg0, 0x3C, &D_80809CD0_chdiggerboss);
					func_80806EE4_chdiggerboss(arg0, 1);
				}
				break;
			}
			break;
		case 0x3C:
			switch (chdiggerboss_startQuestionAttack(arg0))
			{
			case 1:
				chdiggerboss_updateQuestionAttack(arg0, 0x3C, &D_80809CD0_chdiggerboss);
				break;
			case 2:
				if (chdiggerboss_markEncounterFlag(arg0, 0xE) == 0) {
					func_80803BE8_chdiggerboss(arg0, 0x3D, 8);
					chdiggerboss_startActorCamera(arg0, 0x44, 0x20);
					chdiggerboss_setEncounterState(arg0, 0x172B, 0x14C);
				}
				else {
					sp24 = chdiggerboss_getPartner(arg0);
					chdiggerboss_updateQuestionAttack(arg0, 0x3E, &D_80809CE0_chdiggerboss);
					func_80806EE4_chdiggerboss(arg0, 1);
					chdiggerboss_setEncounterPhase(arg0, 2);
					func_808080C0_chdiggerboss(sp24, 2);
				}
				break;
			}
			break;
		case 0x3E:
			switch (chdiggerboss_startQuestionAttack(arg0))
			{
			case 1:
				chdiggerboss_updateQuestionAttack(arg0, 0x3E, &D_80809CE0_chdiggerboss);
				break;
			case 2:
				func_808080C0_chdiggerboss(chdiggerboss_getPartner(arg0), 0);
				chdiggerboss_setPartnerPhase(arg0);
				if (chdiggerboss_isEncounterComplete(arg0, 0xB) == 0) {
					func_80803BE8_chdiggerboss(arg0, 0x3F, 8);
					func_80802BE0_chdiggerboss(arg0, 3.0f);
					chdiggerboss_updateDialogCamera(arg0, 3, 1);
					chdiggerboss_setEncounterState(arg0, 0x172C, 0x10E);
				}
				else
				{
					func_80802BE0_chdiggerboss(arg0, 1.0f);
					sp44->unkCD = 1;
					chdiggerboss_startPartnerAttack(arg0, 0x40);
				}
				break;
			}
			break;
		case 0x40:
			chdiggerboss_spawnSoundParticles(arg0);
			break;
		case 0x41:
			if (actor_isAnimStopped(arg0) != 0) {
				func_80803BE8_chdiggerboss(arg0, 0x42, 1);
			}
			break;
		case 0x43:
			if (chdiggerboss_isPartnerAttackComplete(arg0) == 0) {
				chdiggerboss_updateDialogCamera(arg0, 5, 1);
				func_80803BE8_chdiggerboss(arg0, 0x44, -1);
				sp44->unkF8 = 0.4f;
			}
			break;
		case 0x44:
			if (timer_reachedZero(&sp44->unkF8) != 0) {
				sp20 = chdiggerboss_findAvailablePlayer(arg0);
				character_checkInterrupt(sp20, 0x63U);
				character_checkInterruptWithValue(sp20, 0x61, 2);
				func_80803BE8_chdiggerboss(arg0, 0x45, -1);
				sp44->unkF8 = 1.0f;
			}
			break;
		case 0x45:
			if (timer_reachedZero(&sp44->unkF8) != 0)
			{
				if (game_isReplayMinigame() != 0)
				{
					func_800FDC28(0U);
					_gcfrontend_resetCurrentAction();
				}
				else
				{
					chdiggerboss_setEncounterState(arg0, 0x14D8, 0x10E);
					func_80803BE8_chdiggerboss(arg0, 0x46, -1);
				}
			}
			break;
		case 0x47:
			if (actor_isAnimStopped(arg0) != 0)
			{
				func_80803BE8_chdiggerboss(arg0, 0x48, 8);
				if (game_isReplayMinigame() != 0)
				{
					chdiggerboss_setEncounterState(arg0, 0xCEB, 0x144);
				}
			}
			break;
		case 0x48:
			break;
	}
	if (arg0->unk70_3)
	{
		_suexpression_update(actor_getAdditionalMem(arg0, 1U), arg0->marker, 0U);
	}
}

//Grunty
void chdiggerboss_freeEncounter(Actor* arg0)
{
	chdiggerboss_stopDialogCamera(arg0);
	func_80802EF8_chdiggerboss(arg0);
	func_80807B4C_chdiggerboss(arg0);
	chdiggerboss_freeImpactSound(arg0);
	chdiggerboss_freeAttackSound(arg0);
	chdiggerboss_freeLoopSound(arg0);
	_suexpression_free(arg0, 1U);
}

//Grunty Event Handler
s32 chdiggerboss_eventHandler(Actor* arg0, s32 eventId, s32 arg2)
{
	s32 pad;
	Actor* temp_v0;
	Actor* sp2C;
	s32 sp28;
	f32 sp1C[3];

	switch (eventId)
	{
		case 0x49:
			temp_v0 = actor_spawnChild(0x203, &arg0);
			arg0->unk3C = temp_v0->marker;
			temp_v0->unk3C = arg0->marker;
			break;
		case 0x57:
			return chdiggerboss_updateDialogStateCamera(arg0, arg2 & 0xFFFF, (u32)(arg2 & 0xFFFF0000) >> 0x10);
		case 0x20:
			chdiggerboss_initAnswerMenu(arg0, event_getPointerArg(), ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
			break;
		case EVENT_95_ACTOR_SPAWNED:
			chdiggerboss_onSpawn(arg0);
			break;
		case 0xB:
			return chdiggerboss_handleEncounterEvent(arg0, arg2);
		case EVENT_2E_ACTOR_DIALOG_ENDED:
			chdiggerboss_setPartnerState(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
			break;
		case 0x2F:
			chdiggerboss_updateEncounterState(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
			break;
		case 0x52:
			chdiggerboss_setDialogCamera(arg0);
			break;
		case EVENT_1F_ACTOR_ONSCREEN:
			chdiggerboss_drawAppendages(arg0, ((s32*)&arg2)[0]);
			break;
		case 0x9C:
			func_808005DC_chdiggerboss(arg0, ((s32*)&arg2)[0]);
			break;
		case 0x40:
			if (((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk3 != 0)
			{
				chdiggerboss_handleProjectileHit(arg0, ((s32*)&arg2)[0]);
			}
			else
			{
				chdiggerboss_handleDamage(arg0, ((s32*)&arg2)[0]);
			}
			break;
		case 0x3D:
			switch (arg2)
			{
			case 0:
				chdiggerboss_spawnQuestionProjectile(arg0, arg2);
				break;
			case 1:
			case 2:
				chdiggerboss_buildAnswerOptions(arg0, arg2);
				break;
			case 4:
				chdiggerboss_initMoveSound(arg0, arg2);
				break;
			case 5:
				chdiggerboss_spawnAttackAppendage(arg0, arg2);
				break;
			}
			break;
		case 0x96:
			if (game_isReplayMinigame() == 0)
			{
				return 0;
			}
			chdiggerboss_setEncounterState(arg0, 0xCEB, 0x46);
			break;
		case 0x9F:
			sp2C = chdiggerboss_getPartner(arg0);
			for (sp28 = 0; sp28 < 4; sp28++)
			{
				chdiggerboss_updateCollision(sp2C, sp28, 0);
			}
			func_800FDC28(0U);
			func_80800618_chdiggerboss(arg0, 0, 0);
			if (chdiggerboss_isModelDrawEnabled(arg0) != 0)
			{
				game_isReplayMinigame();
				func_80803BE8_chdiggerboss(arg0, 0x48, 8);
			}
			else
			{
				func_80803BE8_chdiggerboss(arg0, 0x47, 2);
			}
			break;
		case 0x29:
			_suexpression_initActorData(arg0, 1U, 0x22);
			break;
		case 0x2A:
			_suexpression_free(arg0, 1U);
			break;
		case 0xA2:
			if (!(arg0->unk7C_12) || (chdiggerboss_isModelDrawEnabled(arg0) == 0))
			{
				return 0;
			}
			chdiggerboss_getAttackPosition(arg0, B_8080A300_chdiggerboss);
			event_setPointerArg(B_8080A300_chdiggerboss);
			break;
		case 0x90:
			chdiggerboss_handleExplosionEvent(arg0);
			break;
		case 0x8D:
			ml_vec3f_copy(sp1C, arg0->position);
			sp1C[1] += 250.0f;
			event_setVector(sp1C);
			break;
		case 0xB5:
			chdiggerboss_setupQuestionAttack(arg0, arg2);
			break;
		default:
			return 0;
	}
	return 1;
}

//Grunty Spawned
void chdiggerboss_onSpawn(Actor* arg0)
{
	DiggerBossAdditionalMem0* sp34;
	Actor* sp30;
	DiggerBossAdditionalMem0* sp2C; //Might be hag1
	s32 sp28;
	s32 sp24;
	Actor* temp_v0_2;
	s16 temp_v1;

	sp34 = actor_getAdditionalMem(arg0, 0U);
	actor_setMarkerCollisionFlag(arg0, 0);
	func_80807B18_chdiggerboss(arg0);
	chdiggerboss_stopBoneSound(arg0);
	func_808059A4_chdiggerboss(arg0);
	if (sp34->unkA0 == 0)
	{
		switch (map_getCurrent())
		{
		case MAP_15D_CK_CAULDRON_KEEP:
			if (flag_getValue(FLAG_044_RETRY_BOSS_HAG_1) == 0)
			{
				chdiggerboss_startActorCamera(arg0, 0x1C, 0x20);
				chdiggerboss_setEncounterState(arg0, 0x171C, 0x144);
				character_setControlState(character_getActiveIndex(), 1);
				character_setIdealRotation(character_getActiveIndex(), arg0->rotation);
				event_sendToActorsOfType(0x4F1, 7, 0);
				return;
			}
			actor_mark_delete(arg0);
			actor_mark_delete(chdiggerboss_getPartner(arg0));
			return;
		case MAP_19A_CK_CAULDRON_KEEP_HAG_1:
			if (flag_getValue(FLAG_044_RETRY_BOSS_HAG_1) == 0)
			{
				character_setControlState(character_getActiveIndex(), 1);
				character_setIdealRotation(character_getActiveIndex(), arg0->rotation);
				chdiggerboss_startActorCamera(arg0, 0xD, 0x2020);
				_chintrotext_queueText(0x18B9, 0xF, 1, 0);
				func_800FDC28(1U);
				gctransitionDll_startMapTransitionStyle(0x14);
				return;
			}
			chdiggerboss_updateDialogCamera(arg0, 3, 1);
			chdiggerboss_setState(arg0, 8);
			chdiggerboss_setEncounterState(arg0, 0x171F, 0x10E);
			func_800FDC28(1U);
			return;
		}
	}
	else
	{
		temp_v0_2 = chdiggerboss_getPartner(arg0);
		sp30 = temp_v0_2;
		sp2C = actor_getAdditionalMem(temp_v0_2, 0U);
		temp_v1 = sp34->unk0;
		switch (temp_v1)
		{
		case 0x2D:
			sp28 = chdiggerboss_getRemainingCount() < 2;
			func_80804A50_chdiggerboss(sp30, 1);
			chdiggerboss_updateCollisionState(arg0, sp28);
			if (sp28 != 0)
			{
				sp34->unk2 = 0x32;
				func_80803BE8_chdiggerboss(arg0, 0x2E, 2);
				chdiggerboss_updateDialogCamera(arg0, 3, 1);
				chdiggerboss_setEngineSoundMode(sp30, 2);
				character_setControlState(character_getActiveIndex(), 2);
				character_checkInterruptWithValue(character_getActiveIndex(), 0x8A, 1);
			}
			else
			{
				chdiggerboss_setEngineSoundMode(sp30, 3);
			}
			break;
		case 0x37:
			sp24 = chdiggerboss_getRemainingCount() == 0;
			chdiggerboss_setEngineSoundMode(sp30, 2);
			func_80804A50_chdiggerboss(sp30, 1);
			chdiggerboss_updateCollisionState(arg0, sp24);
			if (sp24 != 0)
			{
				sp34->unk2 = 0x28;
				func_80803BE8_chdiggerboss(arg0, 0x38, 2);
				chdiggerboss_updateDialogCamera(arg0, 3, 1);
				character_setControlState(character_getActiveIndex(), 2);
				character_checkInterruptWithValue(character_getActiveIndex(), 0x8A, 1);
			}
			else
			{
				chdiggerboss_setEngineSoundMode(sp30, 3);
			}
			break;
		}
		sp34->unkA0 = 0;
		arg0->unk74_17 = 0;
		sp2C->unk6 = 1;
	}
}

//Grunty
s32 chdiggerboss_getEncounterFlag(Actor* arg0, s32 arg1) {
    return D_80809EE4_chdiggerboss[arg1];
}

//Grunty
s32 chdiggerboss_markEncounterFlag(Actor* arg0, s32 arg1)
{
	DiggerBossAdditionalMem0* sp1C;
	GameFlag temp_v0_2;
	s32 var_v0;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	if (sp1C->unkFC[arg1 + 1] == 0)
	{
		temp_v0_2 = chdiggerboss_getEncounterFlag(arg0, arg1);
		if (temp_v0_2 != FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG)
		{
			flag_setValueTrue(temp_v0_2);
		}
		sp1C->unkFC[arg1 + 1] = 1;
		return 0;
	}
	return 1;
}

//Grunty
s32 chdiggerboss_isEncounterComplete(Actor* arg0, s32 arg1)
{
	if (((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unkFC[arg1 + 1] == 0)
	{
		return 0;
	}
	return 1;
}

//Get the other actor Hag-1 for Grunty and Grunty for Hag-1
Actor* chdiggerboss_getPartner(Actor* arg0) {
    return actorList_getFromMarker(arg0->unk3C);
}

//Grunty
s32 chdiggerboss_findAvailablePlayer(Actor* arg0)
{
	s32 temp_v0;
	s32 var_v1;

	temp_v0 = player_findCharacterNotInMask(0x10000);
	var_v1 = temp_v0;
	if (temp_v0 == -1)
	{
		var_v1 = character_getActiveIndex();
	}
	return var_v1;
}

//Grunty
s32 chdiggerboss_isModelDrawEnabled(Actor* arg0)
{
	return arg0->unk64_16;
}

//Grunty
void chdiggerboss_getAttackPosition(Actor* arg0, f32* arg1)
{
	ml_vec3f_copy(arg1, arg0->position);
	ml_translateAngleDist(arg1, arg0->rotation[1], arg0->scale * 600.0f);
	arg1[1] += (arg0->scale * 2500.0f);
}

s32 chdiggerboss_getRemainingCount(void) {
    return 2 - flag_countSet(FLAG3_A4F_UNK, 2);
}

//Hag-1
void chdiggerboss_initHagOne(Actor* arg0)
{
	actor_setScale(arg0, 0.25f);
	actor_setDrawListMask(arg0, 3U);
	func_80803DC8_chdiggerboss(arg0, 1, 1);
	chdiggerboss_setAppendageVisible(arg0, 5, 1);
	func_80803E10_chdiggerboss(arg0);
	func_80804784_chdiggerboss(arg0);
	chdiggerboss_initAppendageLights(arg0);
	func_80807640_chdiggerboss(arg0);
	func_80807FD8_chdiggerboss(arg0);
	chdiggerboss_initElectricArcState(arg0);
	chdiggerboss_updateElectricState(arg0);
	func_80108B04(arg0, 7U);
}

//Hag-1 Update
void chdiggerboss_updateEncounter(Actor* arg0)
{
	Hag1AdditionalMem0* sp3C;
	Actor* temp_v0;
	Actor* temp_v0_2;
	ActorMarker* temp_a0;
	u32 var_s0;

	sp3C = actor_getAdditionalMem(arg0, 0U);
	chdiggerboss_updateEncounterAnimation(arg0);
	chdiggerboss_setAudioPitch(arg0);
	chdiggerboss_updateGlowRotation(arg0);
	chdiggerboss_drawLight(arg0);
	chdiggerboss_updateElectricTrail(arg0);
	chdiggerboss_spawnElectricArcs(arg0);
	chdiggerboss_startElectricAttack(arg0);
	_subaddieaudioloop_update(arg0, arg0->position, (u32)sp3C->unk7, &D_80809F04_chdiggerboss);
	if (sp3C->unk7 != 0)
	{
		_subaddieDll_offsetActorVerticalBounds(arg0, 8);
	}
	for (var_s0 = 0; var_s0 < 8; var_s0++)
	{
		if (func_800F6438(var_s0) != 0)
		{
			character_pushOutOfBoxAtSpeed(var_s0, arg0->position, arg0->rotation, D_80809F10_chdiggerboss, D_80809F1C_chdiggerboss);
		}
	}
	if (arg0->unk3C != NULL)
	{
		temp_v0 = chdiggerboss_getLinkedActor(arg0);
		ml_vec3f_copy(temp_v0->position, arg0->position);
		temp_v0->rotation[1] = arg0->rotation[1];
	}
	temp_a0 = sp3C->unk0;
	if (temp_a0 != NULL)
	{
		temp_v0_2 = actorList_getFromMarker(temp_a0);
		ml_vec3f_copy(temp_v0_2->position, arg0->position);
		temp_v0_2->position[1] += 300.0f;
	}
}

//Hag-1
void chdiggerboss_freeBossResources(Actor* arg0)
{
	Hag1AdditionalMem0* sp24;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	chdiggerboss_freeAttackAudio(arg0);
	chdiggerboss_freeAudioSource(arg0);
	chdiggerboss_freeAppendageLights(arg0);
	chdiggerboss_freeElectricSound(arg0);
	chdiggerboss_stopMoveSound(arg0);
	chdiggerboss_initElectricAttack(arg0);
	if (actorList_isMarkerValid(sp24->unk0) != 0)
	{
		actorMarker_mark_delete(sp24->unk0);
		sp24->unk0 = NULL;
	}
}

//Hag-1 Event handler

s32 chdiggerboss_handleEvent(Actor* arg0, s32 arg1, s32 arg2)
{
	Hag1AdditionalMem0* sp1C;

	switch (arg1)
	{
	case EVENT_1F_ACTOR_ONSCREEN:
		chdiggerboss_drawHagOne(arg0, ((void**)&arg2)[0]);
		break;
	case 0x9C:
		chdiggerboss_applyBoneMotion(arg0, arg2);
		break;
	case 0x3D:
		switch (arg2)
		{
		case 3:
			chdiggerboss_spawnChildActor(arg0, arg2);
			break;
		case 6:
			chdiggerboss_spawnElectricArcActors(arg0, arg2);
			break;
		case 7:
			sp1C = actor_getAdditionalMem(arg0, 0U);
			sp1C->unk0 = actor_spawnChild(0x4FF, &arg0)->marker;
			break;
		}
		break;
	case 0x3F:
		chdiggerboss_handleElectricHit(arg0, arg2);
		break;
	default:
		return 0;
	case EVENT_95_ACTOR_SPAWNED:
		break;
	}
	return 1;
}

Actor* chdiggerboss_getLinkedActor(Actor* arg0) {
    return actorList_getFromMarker(arg0->unk3C);
}

//Grunty
s32 chdiggerboss_updateDialogStateCamera(Actor* arg0, s32 arg1, u32 arg2)
{
	if (_gcdialogcamera_isDialogStateDifferent(arg1, (s32)arg2) != 0)
	{
		if (((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk8 != 2)
		{
			chdiggerboss_updateDialogCamera(arg0, 2, 1);
		}
		return 2;
	}
	return 1;
}

void chdiggerboss_startDialogCamera(Actor* arg0, s32 arg1)
{
	DiggerBossAdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	_capod_entrypoint_2(arg0->marker, 0x22U, arg1 | 0x80000);
	if (sp1C->unkA == 0)
	{
		character_setControlsLocked(chdiggerboss_findAvailablePlayer(arg0), 1);
		sp1C->unkA = 1;
	}
}

//Grunty
s32 chdiggerboss_stopDialogCamera(Actor* arg0)
{
	DiggerBossAdditionalMem0* temp_s0;
	s32 temp_v0;

	temp_s0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0 = chdiggerboss_findAvailablePlayer(arg0);
	if (temp_s0->unkA != 0)
	{
		character_setControlsLocked(temp_v0, 0);
		temp_s0->unkA = 0;
	}
	if (temp_s0->unk8 != 0)
	{
		_capod_entrypoint_3(0U);
		_plcamera_resetBehindCharacter(temp_v0);
		temp_s0->unk8 = 0;
		return 1;
	}
	return 0;
}
//Grunty
void chdiggerboss_updateDialogCamera(Actor* arg0, s32 arg1, s32 arg2)
{
	DiggerBossAdditionalMem0* sp1C;
	s16 temp_v1;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	temp_v1 = sp1C->unk8;
	switch (temp_v1)
	{
	case 0:
		chdiggerboss_startDialogCamera(arg0, 0);
	case 1:
		_capod_entrypoint_8(1);
		sp1C->unk8 = 2;
	case 2:
		chdiggerboss_setDialogCamera(arg0);
		_gcdialogcamera_updatePlayerCamera();
		_capod_entrypoint_7(arg1, arg2);
		return;
	}
}

//Grunty
void chdiggerboss_startActorCamera(Actor* arg0, s32 arg1, s32 arg2) {
    chdiggerboss_switchActorCamera(arg0, arg0->marker, arg1, arg2);
}

void chdiggerboss_switchActorCamera(Actor* arg0, ActorMarker* arg1, s32 arg2, s32 arg3) {
	DiggerBossAdditionalMem0* sp1C;
	sp1C = actor_getAdditionalMem(arg0, 0U);
	switch (sp1C->unk8)
	{
	case 0:
		chdiggerboss_startDialogCamera(arg0, arg3);
	case 2:
		sp1C->unk8 = 1;
	case 1:
		_capod_entrypoint_6(arg1, arg2, arg3 | 0x80000);
		return;
	}
}

//Grunty
void chdiggerboss_setDialogCamera(Actor* arg0) {
	f32 sp4C[3];
	f32 sp40[3];
	f32 sp30[4];
	f32 temp_f2;
	DiggerBossAdditionalMem0* sp28;

	sp28 = actor_getAdditionalMem(arg0, 0U);
	ml_vec3f_copy(sp4C, arg0->rotation);
	sp4C[1] += sp28->unk10;
	ml_vec3f_copy(sp40, arg0->position);
	ml_translateAngleDist(sp40, arg0->rotation[1], arg0->scale * 400.0f);
	temp_f2 = arg0->scale * sp28->unkC;
	sp30[0] = arg0->scale * 2700.0f;
	sp30[1] = 800.0f * temp_f2;
	sp30[2] = 500.0f * temp_f2;
	sp30[3] = arg0->scale * 2100.0f;
	_gcdialogcamera_setScaledView(sp30, 1.0f);
	_gcdialogcamera_setFocusPosition(sp40);
	_gcdialogcamera_setFocusRotation(sp4C);
}

//Grunty
s32 chdiggerboss_handleEncounterEvent(Actor* arg0, s32 arg1)
{
	switch (arg1)
	{
		case 0x1C:
			chdiggerboss_startActorCamera(arg0, 0x1F, 0x20);
			return 4;
		case 0x1F:
			character_setControlState(character_getActiveIndex(), 0);
			_gcgoto_warpToMapWithStyle(MAP_19A_CK_CAULDRON_KEEP_HAG_1, 1, 0);
			game_setMapTransitionWithStyle(1, 0x15);
		default:
			break;
		case 0xD:
			character_setControlState(character_getActiveIndex(), 0);
			chdiggerboss_setEncounterState(arg0, 0x171D, 0x14C);
			chdiggerboss_startActorCamera(arg0, 0x18, 0x20);
			return 4;
		case 0x18:
			flag_setValueTrue(FLAG_044_RETRY_BOSS_HAG_1);
			_gcfrontend_markEntryComplete(0x2C);
			chdiggerboss_updateDialogCamera(arg0, 3, 1);
			func_80803BE8_chdiggerboss(arg0, 2, 2);
			return 4;
		case 0x3B:
			chdiggerboss_updateCounterAttack(arg0, 0x27);
			return 4;
	}
	return 3;
}

//Grunty
void func_80802BE0_chdiggerboss(Actor* arg0, f32 arg1) {
	((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unkC = arg1;
}

void chdiggerboss_resetPlayerCamera(Actor* arg0)
{
	character_setCameraOverrideState(chdiggerboss_findAvailablePlayer(arg0), 0x14);
	chdiggerboss_setPlayerCameraTarget(arg0);
}
void chdiggerboss_setPlayerCameraTarget(Actor* arg0)
{
	f32 sp2C[3];
	s32 pad;
	s32 sp24;
	sp24 = chdiggerboss_findAvailablePlayer(arg0);
	ml_vec3f_copy(sp2C, arg0->position);
	sp2C[1] += 500.0f;
	_plcamera_setTargetParams(sp24, sp2C, 0.0f);
	camera_turnTowards(camera_getPlayerCamera(character_getCameraIndex(sp24)), sp2C);
}

void chdiggerboss_restorePlayerCamera(Actor* arg0)
{
    character_clearCameraOverrideState(chdiggerboss_findAvailablePlayer(arg0));
}

//Grunty
void func_80802CDC_chdiggerboss(Actor* arg0) {
	((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk42 = 0;
}

//Grunty
s32 chdiggerboss_updateAnswerMenu(Actor* arg0)
{
	DiggerBossAdditionalMem0* temp_s1;
	OptionState* temp_a2;

	temp_s1 = actor_getAdditionalMem(arg0, 0U);
	temp_a2 = &((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk10C;
	switch (temp_s1->unk40)
	{
		case 1:
			chdiggerboss_setAnswerOptions(arg0);
			break;
		case 2:
			_gcnewoption_update(temp_a2);
			break;
		case 3:
			_gcnewoption_update(temp_a2);
			if (timer_reachedZero(&temp_s1->unk4C) != 0)
			{
				_gcnewoption_enterSelectionState(temp_a2, 1U);
			}
			break;
		case 4:
			_gcnewoption_free(temp_a2);
			temp_s1->unk42 = 0;
			actor_setDrawListMask(arg0, 1U);
			if ((temp_s1->unk41 != 0) && (chdiggerboss_markEncounterFlag(arg0, 3) == 0))
			{
				chdiggerboss_updateDialogCamera(arg0, 5, 1);
				chdiggerboss_setEncounterState(arg0, 0x172F, 0x106);
				temp_s1->unk40 = 6U;
				temp_s1->unk46 = 1;
			}
			else if ((temp_s1->unk41 == 0) && (chdiggerboss_markEncounterFlag(arg0, 4) == 0))
			{
				chdiggerboss_updateDialogCamera(arg0, 5, 1);
				chdiggerboss_setEncounterState(arg0, 0x1730, 0x106);
				temp_s1->unk40 = 6U;
				temp_s1->unk46 = 1;
			}
			else
			{
				chdiggerboss_setState(arg0, 6);
				temp_s1->unk40 = 5U;
			}
			break;
		case 5:
			if (actor_isAnimStopped(arg0) != 0)
			{
				character_setControlState(character_getActiveIndex(), 0);
				func_80800618_chdiggerboss(arg0, 0, 0);
				chdiggerboss_setState(arg0, 8);
				temp_s1->unk40 = 0U;
				return 1;
			}
			break;
		case 6:
			if (temp_s1->unk46 == 0)
			{
				chdiggerboss_setState(arg0, 6);
				temp_s1->unk40 = 5U;
			}
			break;
		case 0:
			break;
	}
	return 0;
}
//Grunty
void func_80802EF8_chdiggerboss(Actor* arg0)
{
}

//Grunty
void chdiggerboss_startAttack(Actor* arg0, s32 arg1)
{
	u32 sp44;
	f32 sp38[3];
	f32 sp2C[3];

	func_80803BE8_chdiggerboss(arg0, arg1, 2);
	chdiggerboss_updateDialogCamera(arg0, 3, 1);
	func_80800618_chdiggerboss(arg0, 0, 1);
	func_808056B8_chdiggerboss(chdiggerboss_getPartner(arg0));
	sp44 = character_getActiveIndex();
	character_getCoords(sp44, sp38);
	if (ml_get_dist_horiz_vec3f(sp38, arg0->position) < 550.0f) {
		ml_vec3f_getVecFromYaw(sp2C, ml_getYawBetween(arg0->position, sp38), 550.0f);
		ml_vec3f_add(sp2C, arg0->position);
		sp2C[1] = sp38[1];
		character_setPendingCoords((s32)sp44, &sp2C);
	}
	character_setControlsLocked(sp44, 1);
}
//Grunty
void chdiggerboss_startAnswerSequence(Actor* arg0, s32 arg1, s32 arg2) {
	DiggerBossAdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unk40 = 1;
	temp_v0->unk43 = (s8)arg2;
	temp_v0->unk44 = chdiggerboss_markAnswerUsed(arg0, arg2);
	character_setControlsLocked(character_getActiveIndex(), 0);
	character_setControlStateWithPosition(character_getActiveIndex(), 2, arg0->position);
	func_80803BE8_chdiggerboss(arg0, arg1, 4);
}

//Grunty

void chdiggerboss_initAnswerMenu(Actor* arg0, OptionState* arg1, s32 arg2, s32 arg3)
{
	DiggerBossAdditionalMem0* sp24;
	s32 pad;
	s32 sp1C;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	switch (arg3)
	{
	case 0:
		chdiggerboss_getRandomAnswer(arg1);
		break;
	case 2:
		chdiggerboss_handleDialogResult(arg0);
		sp24->unk40 = 4;
		break;
	case 4:
		sp1C = _gcnewoption_getAnswerIndex(arg1) == arg2;
		sp24->unk48 = 0;
		sp24->unk41 = sp1C;
		chdiggerboss_handleDialogResult(arg0);
		if (sp1C)
		{
			_gcnewoption_enterCloseState(arg1, 1);
			soundEffect_play(0xE);
		}
		else
		{
			_gcnewoption_enterSelectionState(arg1, 1);
			soundEffect_play(0xF);
		}
		break;
	case 5:
		sp24->unk41 = 0;
		sp24->unk48 = 0;
		chdiggerboss_handleDialogResult(arg0);
		_gcnewoption_enterSelectionState(arg1, 1);
		soundEffect_play(0xF);
		break;
	case 3:
		chdiggerboss_handleDialogResult(arg0);
		sp24->unk40 = 4;
		break;
	case 9:
		func_800CE8D8(8, 5.0f, 5);
		meter_setEmptyCallback(8, (s32)_chdiggerboss_handleDialogEnded, (s32)arg0->marker);
		func_800CEA38(8, 1);
		func_800CE88C(8, 1);
		break;
	case 10:
		if (sp24->unk48 == 0)
		{
			sp24->unk40 = 3;
			sp24->unk4C = 0.4f;
		}
		break;
	}
}

//Grunty
void chdiggerboss_setAnswerOptions(Actor* arg0)
{
	OptionState* optionState;
	DiggerBossAdditionalMem0* temp_s1;

	temp_s1 = actor_getAdditionalMem(arg0, 0U);
	optionState = &((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk10C;
	bzero(optionState, _gcnewoption_getSize());
	_gcnewoption_init(optionState, _gcnewoption_setNoTitle, 0U, temp_s1->unk44, arg0->marker);
	_gcnewoption_setOptionCount(optionState, 3U);
	_gcnewoption_setTotalOptionCount(optionState, 3U);
	_gcnewoption_setMode(optionState, 2U);
	_gcnewoption_setTitleScroll(optionState, 0U, 0U, 0U, 4.0f);
	_gcnewoption_setTitleTextId(optionState, 0x22U);
	_gcnewoption_randomizeOptionTexts(optionState, &D_80809F34_chdiggerboss);
	_gcnewoption_setAnimationSpeed(optionState);
	_gcnewoption_setSelectedHighlightOnly(optionState, 1);
	_gcnewoption_start(optionState);
	temp_s1->unk40 = 2;
	temp_s1->unk42 = 1;
	temp_s1->unk48 = 1;
	actor_setDrawListMask(arg0, 9U);
}

void chdiggerboss_getRandomAnswer(OptionState* arg0) {
	u32 var_s0;
	for (var_s0 = 0; var_s0 < 3; var_s0++)
	{
		_gcnewoption_setOptionText(arg0, var_s0, (var_s0 + 0xA));
		_gcnewoption_setOptionOff(arg0, var_s0);
	}
}

//Grunty
u8* chdiggerboss_getAnswerBitset(Actor* arg0, s32 arg1, s32* arg2) {
	DiggerBossAdditionalMem0* temp_v1;

	temp_v1 = actor_getAdditionalMem(arg0, 0U);
	switch (arg1)
	{
		case 0:
			*arg2 = 0x14;
			return &temp_v1->unk50;
		case 1:
			*arg2 = 0x14;
			return &temp_v1->unk53;
		case 2:
			*arg2 = 0x14;
			return &temp_v1->unk56;
		default:
			return NULL;
	}
}

//Grunty
s32 chdiggerboss_markAnswerUsed(Actor* arg0, s32 arg1)
{
	s32 sp34;
	s32 temp_s2;
	s32 var_s0;
	s32 var_s1;

	temp_s2 = chdiggerboss_getAnswerBitset(arg0, arg1, &sp34);
	var_s0 = rand_iBounded(0, sp34);
	for (var_s1 = 0; var_s1 < sp34; var_s1++)
	{
		if (chdiggerboss_isAnswerUsed(temp_s2, var_s0) == 0)
		{
			chdiggerboss_setAnswerUsed(temp_s2, var_s0, 1);
			return D_80809F28_chdiggerboss[arg1][0] + var_s0;
		}
		var_s0 += 1;
		if (var_s0 == sp34)
		{
			var_s0 = 0;
		}
	}
	bzero((void*)temp_s2, (sp34 + 7) >> 3);
	var_s0 = rand_iBounded(0, sp34);
	chdiggerboss_setAnswerUsed(temp_s2, var_s0, 1);
	return D_80809F28_chdiggerboss[arg1][0] + var_s0;
}

//Hag-1
s32 chdiggerboss_isAnswerUsed(u8* arg0, s32 arg1)
{
	s32 tempV0;
	if (*((arg1 >> 3) + arg0) & (1 << (arg1 & 7)))
	{
		tempV0 = 1;
	}
	else
		tempV0 = 0;
	return tempV0;
}

//Hag-1
void chdiggerboss_setAnswerUsed(s32 arg0, s32 arg1, s32 arg2) {
	u8* temp_v0;
	u8* temp_v0_2;

	if (arg2 != 0) {
		temp_v0 = (arg1 >> 3) + arg0;
		*temp_v0 |= 1 << (arg1 & 7);
		return;
	}
	temp_v0_2 = (arg1 >> 3) + arg0;
	*temp_v0_2 &= ~(1 << (arg1 & 7));
}

void chdiggerboss_handleDialogEnded(s32 arg0, ActorMarker* arg1)
{
	Actor* sp1C;
	DiggerBossAdditionalMem0* sp18;
	OptionState* optionState;

	sp1C = actorList_getFromMarker(arg1);
	sp18 = actor_getAdditionalMem(sp1C, 0U);
	optionState = &((DiggerBossAdditionalMem0*)actor_getAdditionalMem(sp1C, 0U))->unk10C;
	if (sp18->unk40 == 2) {
		_gcnewoption_enterSelectionState(optionState, 1U);
	}
}

void chdiggerboss_handleDialogResult(s32 arg0)
{
	if (meter_isActive(8) != 0)
	{
		meter_setEmptyCallback(8, 0, 0);
		func_800CE88C(8, 0);
		meter_updateHudVisibility(8, 0);
	}
}

//Grunty
void chdiggerboss_setEncounterState(Actor* arg0, s32 arg1, s32 arg2)
{
	_subaddiedialog_show(arg0->marker, (u32)arg1, (u32)arg2, arg0->position, 0x22U);
}

//Grunty
void chdiggerboss_setPartnerState(Actor* arg0, s32 arg1, s32 arg2)
{
	DiggerBossAdditionalMem0* sp24;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	switch (arg1)
	{
		case 0x171D:
			return;
		case 0x171E:
		case 0x171F:
			func_80803BE8_chdiggerboss(arg0, 4, 3);
			return;
		case 0x1720:
			func_800FDC28(0x14U);
			chdiggerboss_setSpinState(arg0, 6);
			return;
		case 0x172E:
			chdiggerboss_startAnswerSequence(arg0, 9, 0);
			return;
		case 0x172F:
		case 0x1730:
			chdiggerboss_updateDialogCamera(arg0, 3, 1);
			if (chdiggerboss_markEncounterFlag(arg0, 2) == 0)
			{
				chdiggerboss_setEncounterState(arg0, 0x1722, 0x106);
				return;
			}
			func_800C0850();
			sp24->unk46 = 0;
			return;
		case 0x1722:
			sp24->unk46 = 0;
			return;
		case 0x1721:
			chdiggerboss_setSpinState(arg0, 0xE);
			return;
		case 0x1723:
			chdiggerboss_updateProjectileMenu(arg0, 0x16, &D_80809CF0_chdiggerboss);
			return;
		case 0x1724:
			chdiggerboss_updateProjectileMenu(arg0, 0x1E, &D_80809D00_chdiggerboss);
			return;
		case 0x1725:
			chdiggerboss_startActorCamera(arg0, 0x3B, 0);
			chdiggerboss_setEncounterState(arg0, 0x1726, 0x14C);
			return;
		case 0x1731:
			func_80803BE8_chdiggerboss(arg0, 0xC, 3);
			return;
		case 0x1732:
			func_80803BE8_chdiggerboss(arg0, 0x14, 3);
			return;
		case 0x1733:
			func_80803BE8_chdiggerboss(arg0, 0x2F, 3);
			return;
		case 0x1734:
			chdiggerboss_updateDialogCamera(arg0, 3, 1);
			chdiggerboss_setEncounterState(arg0, 0x1729, 0x10E);
			return;
		case 0x1729:
			chdiggerboss_updateQuestionAttack(arg0, 0x3A, &D_80809CC0_chdiggerboss);
			func_80806EE4_chdiggerboss(arg0, 1);
			sp24->unk4 = 1;
			return;
		case 0x172A:
			chdiggerboss_updateQuestionAttack(arg0, 0x3C, &D_80809CD0_chdiggerboss);
			func_80806EE4_chdiggerboss(arg0, 1);
			return;
		case 0x172B:
			chdiggerboss_updateQuestionAttack(arg0, 0x3E, &D_80809CE0_chdiggerboss);
			func_80806EE4_chdiggerboss(arg0, 1);
			chdiggerboss_setEncounterPhase(arg0, 2);
			func_808080C0_chdiggerboss(chdiggerboss_getPartner(arg0), 2);
			return;
		case 0x172C:
			chdiggerboss_startPartnerAttack(arg0, 0x40);
			return;
		case 0x172D:
			func_80802BE0_chdiggerboss(arg0, 1.0f);
			func_80808560_chdiggerboss(arg0);
			return;
		case 0x1735:
			chdiggerboss_finishEncounter(arg0);
			return;
		case 0x14D8:
			func_800FDC28(0U);
			_gcgoto_warpToMap(0x191U, 1U);
			return;
		case 0xCEB:
			if (arg2 > 0) {
				_gcfrontend_resetAction();
				return;
			}
			_gcfrontend_resetCurrentAction();
			return;
	}
}
//Grunty
void chdiggerboss_updateEncounterState(Actor* arg0, s32 arg1, s32 arg2)
{
	Actor* temp_s2;
	s32 var_s0;
	s32 var_s0_2;

	temp_s2 = chdiggerboss_getPartner(arg0);
	switch (arg1)
	{
		case 0x1720:
			chdiggerboss_updateCollision(temp_s2, 0, 1);
			chdiggerboss_updateCollision(temp_s2, 2, 1);
			return;
		case 0x1721:
			for (var_s0 = 0; var_s0 < 4; var_s0++)
			{
				chdiggerboss_updateCollision(temp_s2, var_s0, 1);
			}
			return;
		case 0x1723:
			chdiggerboss_setBodyState(temp_s2, 0xE);
			return;
		case 0x1724:
			chdiggerboss_setBodyState(temp_s2, 0x10);
			return;
		case 0x1725:
			switch (arg2) 
			{
				case 1:
					chdiggerboss_setBodyState(temp_s2, 0x12);
					return;
				case 2:
					chdiggerboss_updateCollision(temp_s2, 0, 1);
					chdiggerboss_updateCollision(temp_s2, 3, 1);
					return;
			}
			break;
		case 0x1726:
			if (arg2 == 1) 
			{
				func_80804A50_chdiggerboss(temp_s2, 2);
				return;
			}
		default:
			return;
		case 0x1734:
			switch (arg2) 
			{
				case 1:
					func_80804A50_chdiggerboss(temp_s2, 0);
					return;
				case 2:
					var_s0_2 = 0;
					do {
						chdiggerboss_updateCollision(temp_s2, var_s0_2, 2);
						var_s0_2 += 1;
					} while (var_s0_2 != 4);
					return;
				case 3:
					chdiggerboss_setEngineSoundMode(temp_s2, 4);
					return;
			}
			break;
		case 0x172A:
			switch (arg2) 
			{
				case 1:
					chdiggerboss_setBodyState(temp_s2, 0x14);
					return;
				case 2:
					chdiggerboss_setEncounterPhase(arg0, 1);
					return;
			}
			break;
		case 0x172B:
			if (arg2 == 1)
			{
				func_808080C0_chdiggerboss(chdiggerboss_getPartner(arg0), 1);
			}
			break;
	}
}

//Grunty
void func_80803BE8_chdiggerboss(Actor* arg0, s32 arg1, s32 arg2)
{
	s32 var_s0;
	DiggerBossAdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unk0 = (s16)arg1;
	if (arg2 != -1)
	{
		chdiggerboss_setState(arg0, arg2);
	}
	switch (arg1)
	{
		case 6:
			chdiggerboss_updateCollision(chdiggerboss_getPartner(arg0), 0, 1);
			chdiggerboss_updateCollision(chdiggerboss_getPartner(arg0), 2, 1);
			temp_v0->unk20 = 40.0f;
			temp_v0->unk1C = 10.0f;
			return;
		case 14:
			for (var_s0 = 0; var_s0 < 4; var_s0++)
			{
				chdiggerboss_updateCollision(chdiggerboss_getPartner(arg0), var_s0, 1);
			}
			temp_v0->unk1C = 10.0f;
			temp_v0->unk20 = -60.0f;
			return;
		case 39:
			chdiggerboss_updateCollision(chdiggerboss_getPartner(arg0), 0, 1);
			chdiggerboss_updateCollision(chdiggerboss_getPartner(arg0), 3, 1);
			temp_v0->unk30 = 5.0f;
			temp_v0->unk34 = 5.0f;
			temp_v0->unk3C = 40.0f;
			temp_v0->unk20 = 40.0f;
			temp_v0->unk38 = 250.0f;
			return;
		case 49:
			for (var_s0 = 0; var_s0 < 4; var_s0++)
			{
				chdiggerboss_updateCollision(chdiggerboss_getPartner(arg0), var_s0, 1);
			}
			temp_v0->unk30 = 5.0f;
			temp_v0->unk34 = 5.0f;
			temp_v0->unk3C = 60.0f;
			temp_v0->unk38 = 350.0f;
			temp_v0->unk20 = -60.0f;
			return;
	}
}

//Hag-1
void func_80803DC8_chdiggerboss(Actor* arg0, s32 arg1, s32 arg2)
{
	((Hag1AdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk4 = arg1;
	if (arg2 != -1)
	{
		chdiggerboss_setBodyState(arg0, arg2);
	}
}

//Hag-1
void func_80803E10_chdiggerboss(Actor* arg0)
{
	Hag1AdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	sp1C->unkB = 0;
	sp1C->unkC = 0;
	sp1C->unkD = 0;
	sp1C->unk14 = rand_fBounded(0.85f, 2.5f);
	sp1C->unkA = func_800E8B74(0U);
	func_800E8D5C(sp1C->unkA, &D_80809F98_chdiggerboss, 3U);
}

//Hag-1
void chdiggerboss_setAudioPitch(Actor* arg0)
{
	Hag1AdditionalMem0* temp_v0;
	f32 sp30;
	s32 sp2C;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	switch (temp_v0->unk8)
	{
		case 0:
			break;
		case 1:
			temp_v0->unkD = _subaddieaudioloop_setActive(temp_v0->unkD, arg0->position, 1, &D_80809FB0_chdiggerboss, arg0->unk70_0);
			if (timer_reachedZero(&temp_v0->unk10) != 0) {
				chdiggerboss_setEngineSoundMode(arg0, 2);
			}
			break;
		case 2:
			sp30 = ml_map_f((arg0->actorDataf)[3], 0.0f, 350.0f, 0.85f, 1.1f);
			sp2C = ml_map_f((arg0->actorDataf)[3], 0.0f, 350.0f, 25000.0f, 32000.0f);
			if (temp_v0->unkB == 0)
			{
				sfxsource_setSoundListPitch(sp30);
				sfxsource_setSoundListVolume(sp2C);
			}
			temp_v0->unkB = _subaddieaudioloop_setActive(temp_v0->unkB, arg0->position, 1, &D_80809FC0_chdiggerboss, arg0->unk70_0);
			if (temp_v0->unkB != 0) {
				sfxsource_setPitch(temp_v0->unkB, sp30);
				sfxsource_setVolume(temp_v0->unkB, sp2C);
			}
			if ((chdiggerboss_getRemainingCount() < 2) && (timer_reachedZero_dupe(&temp_v0->unk14) != 0)) {
				_subaddieaudioquick_playSound(arg0, arg0->position, &D_80809F44_chdiggerboss);
				temp_v0->unk14 = rand_fBounded(0.85f, 2.5f);
				temp_v0->unk9 = 4U;
			}
			chdiggerboss_pushPlayerFromRearCone(arg0);
			if (main_getFrameCountBits(1) != 0) {
				if (temp_v0->unk9 != 0) {
					chdiggerboss_spawnElectricParticles(arg0, 1.25f, &D_80809F3C_chdiggerboss);
					temp_v0->unk9 = (u8)(temp_v0->unk9 - 1);
				}
				else {
					chdiggerboss_spawnElectricParticles(arg0, 1.0f, &D_80809F40_chdiggerboss);
				}
			}
			break;
		case 3:
			temp_v0->unkC = _subaddieaudioloop_setActive(temp_v0->unkC, arg0->position, 1, &D_80809FD0_chdiggerboss, arg0->unk70_0);
			break;
		case 4:
			chdiggerboss_pushPlayerFromCone(arg0);
			break;
	}
	chdiggerboss_updateAudioPitch(arg0);
}

//Hag-1
void chdiggerboss_freeAttackAudio(Actor* arg0) {
	Hag1AdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	if (temp_v0->unkA != 0) {
		func_800E8C08(temp_v0->unkA);
		temp_v0->unkA = 0U;
	}
	temp_v0->unkB = _subaddieaudioloop_freeSource(temp_v0->unkB);
	temp_v0->unkC = _subaddieaudioloop_freeSource(temp_v0->unkC);
	temp_v0->unkD = _subaddieaudioloop_freeSource(temp_v0->unkD);
}

//Hag-1
void chdiggerboss_updateAudioPitch(Actor* arg0)
{
	Hag1AdditionalMem0* sp2C;
	s32 sp28;
	f32 sp24;

	sp2C = actor_getAdditionalMem(arg0, 0U);
	sp28 = ml_map_f((arg0->actorDataf)[3], 0.0f, 350.0f, 15.0f, 25.0f);
	sp24 = ml_map_f((arg0->actorDataf)[3], 0.0f, 350.0f, 0.35f, 0.2f);
	func_800E8DB0(sp2C->unkA, sp28);
	func_800E8D28(sp2C->unkA, sp24);
}

//Hag-1
void chdiggerboss_setEngineSoundMode(Actor* arg0, s32 arg1) {
	Hag1AdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unk8 = arg1;
	switch (arg1) {
		case 0:
			temp_v0->unkB = _subaddieaudioloop_freeSource(temp_v0->unkB);
			temp_v0->unkC = _subaddieaudioloop_freeSource(temp_v0->unkC);
			temp_v0->unkD = _subaddieaudioloop_freeSource(temp_v0->unkD);
			return;
		case 1:
			temp_v0->unk10 = 1.4f;
			return;
		case 2:
			temp_v0->unkC = _subaddieaudioloop_freeSource(temp_v0->unkC);
			temp_v0->unkD = _subaddieaudioloop_freeSource(temp_v0->unkD);
			return;
		case 3:
			temp_v0->unkB = _subaddieaudioloop_freeSource(temp_v0->unkB);
			temp_v0->unkD = _subaddieaudioloop_freeSource(temp_v0->unkD);
			return;
		case 4:
			temp_v0->unkB = _subaddieaudioloop_freeSource(temp_v0->unkB);
			temp_v0->unkC = _subaddieaudioloop_freeSource(temp_v0->unkC);
			temp_v0->unkD = _subaddieaudioloop_freeSource(temp_v0->unkD);
			temp_v0->unk10 = 0.0f;
		default:
			return;
	}
}
s32 chdiggerboss_getElectricState(Actor* arg0) {
	return ((Hag1AdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk8;
}

void chdiggerboss_playTimedEffects(Actor* arg0, s32 arg1, s32 arg2)
{
	Hag1AdditionalMem0* temp_v0;
	f32 sp30;
	f32 sp2C;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	if (temp_v0->unk8 != 0)
	{
		sp30 = func_800E8C58(temp_v0->unkA);
		sp2C = 1.0f / _dbskeleton_getScale(modelbin_getSkeleton((void*)arg2));
		boneList_addTranslation((Unkfunc_800E0960_1*)arg1, 3U, sp2C, 0.0f, sp30, 0.0f);
		boneList_addTranslation((Unkfunc_800E0960_1*)arg1, 0xAU, sp2C, 0.0f, -sp30, 0.0f);
		boneList_addTranslation((Unkfunc_800E0960_1*)arg1, 0x18U, sp2C, 0.0f, -sp30, 0.0f);
	}
}

void chdiggerboss_spawnElectricParticles(Actor* arg0, f32 arg1, s32* arg2) {
	f32 sp24[3];
	s32 sp20;

	if (_subaddieskeleton_tryGetReferencePosition(arg0->marker, 7, &sp24) != 0) {
		sp20 = func_800B53A4(1);
		particleEmitter_setColorRgba(sp20, arg2);
		func_800BABB8(sp20, &sp24, arg0->position, arg1, &D_80809FE0_chdiggerboss);
	}
}

void chdiggerboss_pushPlayerFromCone(Actor* arg0)
{
	Hag1AdditionalMem0* sp2C;
	f32 sp28;
	s32 sp24;

	sp2C = actor_getAdditionalMem(arg0, 0U);
	sp28 = sp2C->unk10;
	sp24 = timer_reachedValueInc(&sp2C->unk10, 4.0f);
	if (chdiggerboss_hasCrossedThresholdDown(sp2C->unk10, sp28, 0.1f) != 0) {
		_subaddieaudioquick_playSound(arg0, arg0->position, &D_80809F44_chdiggerboss);
		chdiggerboss_spawnElectricParticles(arg0, 1.0f, &D_80809F3C_chdiggerboss);
	}
	if (chdiggerboss_hasCrossedThresholdDown(sp2C->unk10, sp28, 0.4f) != 0) {
		_subaddieaudioquick_playSound(arg0, arg0->position, &D_80809F44_chdiggerboss);
		chdiggerboss_spawnElectricParticles(arg0, 1.0f, &D_80809F3C_chdiggerboss);
	}
	if (chdiggerboss_hasCrossedThresholdDown(sp2C->unk10, sp28, 1.2f) != 0) {
		_subaddieaudioquick_playSound(arg0, arg0->position, &D_80809F74_chdiggerboss);
		chdiggerboss_spawnElectricParticles(arg0, 1.25f, &D_80809F3C_chdiggerboss);
	}
	if (chdiggerboss_hasCrossedThresholdDown(sp2C->unk10, sp28, 2.0f) != 0) {
		_subaddieaudioquick_playSound(arg0, arg0->position, &D_80809F44_chdiggerboss);
		chdiggerboss_spawnElectricParticles(arg0, 1.0f, &D_80809F3C_chdiggerboss);
	}
	if (chdiggerboss_hasCrossedThresholdDown(sp2C->unk10, sp28, 2.4f) != 0) {
		_subaddieaudioquick_playSound(arg0, arg0->position, &D_80809F5C_chdiggerboss);
		chdiggerboss_spawnElectricParticles(arg0, 1.0f, &D_80809F40_chdiggerboss);
	}
	if (chdiggerboss_hasCrossedThresholdDown(sp2C->unk10, sp28, 3.4f) != 0) {
		_subaddieaudioquick_playSound(arg0, arg0->position, &D_80809F88_chdiggerboss);
		chdiggerboss_spawnElectricParticles(arg0, 1.5f, &D_80809F3C_chdiggerboss);
	}
	if (sp24 != 0) {
		chdiggerboss_setEngineSoundMode(arg0, 0);
	}
}

s32 chdiggerboss_hasCrossedThresholdDown(f32 arg0, f32 arg1, f32 arg2)
{
	if ((arg2 < arg0) && (arg1 <= arg2))
	{
		return 1;
	}
	return 0;
}

void chdiggerboss_pushPlayerFromRearCone(Actor* arg0)
{
	s32 sp5C;
	f32 sp50[3];
	f32 sp44[3];
	f32 sp38[3];
	f32 sp34;
	s32 pad;
	f32 sp24[3];

	if (_subaddieskeleton_tryGetReferencePosition(arg0->marker, 7, sp44) != 0)
	{
		ml_translateAngleDist(sp44, arg0->rotation[1], 150.0f);
		ml_vec3f_getVecFromYaw(sp38, arg0->rotation[1] - 180.0f, 1000.0f);
		sp5C = player_findCharacterInCone(sp44, sp38, 650.0f, 325.0f, -1);
		if (sp5C != -1)
		{
			character_getCoords(sp5C, sp50);
			sp34 = ml_map_f(ml_get_dist_horiz_vec3f(sp44, sp50), 0.0f, 650.0f, 1400.0f, 100.0f);
			ml_vec3f_getVecFromYaw(sp24, ml_getYawBetween(sp44, sp50), sp34);
			character_addVelocityToPosition(sp5C, sp24);
		}
	}
}

void func_80804784_chdiggerboss(Actor* arg0) {
	((Hag1AdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk1A = 0;
}

//Hag-1
void chdiggerboss_updateGlowRotation(Actor* arg0)
{
	Hag1AdditionalMem0* temp_v0;
	s32 sp30;
	f32 sp2C;
	s32 sp28;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	switch (temp_v0->unk18)
	{
	case 0:
		temp_v0->unk20 = ml_moveTowards_f(temp_v0->unk20, 0.0f, time_getDelta() * 0.4f);
		chdiggerboss_updateLights(arg0, 0);
		break;
	case 1:
		temp_v0->unk20 = ml_moveTowards_f(temp_v0->unk20, 0.2f, time_getDelta() * 0.4f);
		chdiggerboss_updateLights(arg0, 1);
		break;
	case 2:
		temp_v0->unk20 = ml_moveTowards_f(temp_v0->unk20, 1.0f, time_getDelta() * 0.4f);
		chdiggerboss_updateLights(arg0, 1);
		break;
	}
	sp30 = temp_v0->unk20 > 0.0f;
	chdiggerboss_applyGlowRotation(arg0);
	sp2C = ml_map_f(temp_v0->unk20, 0.0f, 1.0f, 0.7f, 1.1f);
	sp28 = ml_map_f(temp_v0->unk20, 0.0f, 1.0f, 22000.0f, 32000.0f);
	if (temp_v0->unk1A == 0)
	{
		sfxsource_setSoundListPitch(sp2C);
		sfxsource_setSoundListVolume(sp28);
	}
	temp_v0->unk1A = _subaddieaudioloop_setActive(temp_v0->unk1A, arg0->position, sp30, &D_8080A028_chdiggerboss, arg0->unk70_0);
	if (temp_v0->unk1A != 0) {
		sfxsource_setPitch(temp_v0->unk1A, sp2C);
		sfxsource_setVolume(temp_v0->unk1A, sp28);
	}
}

void chdiggerboss_freeAudioSource(Actor* arg0) {
	Hag1AdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	sp1C->unk1A = _subaddieaudioloop_freeSource(sp1C->unk1A);
}

void chdiggerboss_applyGlowRotation(Actor* arg0) {
	Hag1AdditionalMem0* temp_v0;
	f32 sp28;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	sp28 = ml_map_f(temp_v0->unk20, 0.0f, 1.0f, 0.0f, 300.0f);
	temp_v0->unk1C += sp28 * time_getDelta();
	temp_v0->unk1C = ml_normalizeAngle_f(temp_v0->unk1C);
}

void func_80804A50_chdiggerboss(Actor* arg0, s32 arg1) {
	((Hag1AdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk18 = arg1;
}

void chdiggerboss_initLights(Actor* arg0, s32 arg1, s32 arg2)
{
	boneList_addRotation((Unkfunc_800E0960_1*)arg1, 0x2AU, 1.0f, 0.0f, 0.0f, ((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk1C);
}

//Hag-1
void chdiggerboss_updateLights(Actor* arg0, s32 arg1)
{
	f32 sp84[3];
	f32 sp78[3];
	f32 sp6C[3];
	u32 charIndex;
	f32 sp5C[3];

	if (arg1 != 0)
	{
		for (charIndex = 0; charIndex < 8; charIndex++)
		{
			if (!func_800F6438(charIndex))
				continue;
			if (character_canReadInput(charIndex) && character_getWallFlags(charIndex) & 0x10000000)
			{
				ml_vec3f_copy(sp5C, arg0->position);
				ml_translateAngleDist(sp5C, arg0->rotation[1], 1300.0f);
				sp5C[1] += 275.0f;
				character_getCoords(charIndex, sp6C);
				ml_vec3f_copy(sp84, arg0->position);
				sp84[1] += 275.0f;
				ml_getClosestPointOnLine(sp78, sp84, sp5C, sp6C);
				func_800F7A2C(charIndex, 6, sp78);
				chdiggerboss_pausePartnerMovement(chdiggerboss_getLinkedActor(arg0));
			}
		}
	}
}

//Hag-1
void chdiggerboss_initAppendageLights(Actor* arg0)
{
	s32 var_s1;
	u8 temp_v0_2;
	s32 temp_v0_3;
	Hag1AdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0);
	temp_v0->unk24 = 0;
	for (var_s1 = 0; var_s1 < 4; var_s1++)
	{
		chdiggerboss_updateCollision(arg0, var_s1, 0);
		temp_v0_3 = light_createNew();
		temp_v0->unk30[var_s1].unk0 = temp_v0_3;
		light_setFlags(temp_v0_3, 9);
		light_setRange(temp_v0_3, &D_8080A038_chdiggerboss);
		ml_vec3f_copy(temp_v0->unk30[var_s1].unkC, arg0->position);
		temp_v0_2 = graphics_addProjectedPoint(1);
		temp_v0->unk30[var_s1].unk18 = temp_v0_2;
		graphics_setProjectedPosition(temp_v0_2, arg0->position);
		graphics_setProjectionTolerance(temp_v0_2, 20.0f);
	}
	chdiggerboss_updateAppendageLights(arg0);
	func_808056B8_chdiggerboss(arg0);
}

//Hag-1

void chdiggerboss_drawLight(Actor* arg0)
{
	Hag1AdditionalMem0* sp54;
	s32 i;
	s32 active;
	s32 tmp;

	sp54 = actor_getAdditionalMem(arg0, 0U);
	active = 0;
	timer_reachedZero(&sp54->unk28);
	for (i = 0; i < 4; i++)
	{
		switch (sp54->unk30[i].unk4)
		{
		case 0:
			break;
		case 1:
			active = 1;
			chdiggerboss_setAppendageLightState(arg0, i, rand_iBounded(1, 5));
			break;
		case 2:
			if (rand_percentChance(0.5f)) { tmp = 0; } else { tmp = rand_iBounded(1, 5); }
			active = 1;
			chdiggerboss_setAppendageLightState(arg0, i, tmp);

			if (timer_reachedZero(&sp54->unk30[i].unk8) != 0)
			{
				chdiggerboss_updateCollision(arg0, i, 0);
			}
			break;
		}
		if (sp54->unk30[i].unk18 != 0)
		{
			_subaddieskeleton_tryGetReferencePosition(arg0->marker, D_8080A058_chdiggerboss[i], sp54->unk30[i].unkC);
			graphics_setProjectedPosition(sp54->unk30[i].unk18, sp54->unk30[i].unkC);
		}
	}
	chdiggerboss_updateLightVisibility(arg0);
	chdiggerboss_updateAppendageLights(arg0);
	sp54->unk24 = _subaddieaudioloop_setActive(sp54->unk24, arg0->position, active, &D_8080A040_chdiggerboss, arg0->unk70_0);
}

//Hag-1
void chdiggerboss_drawAppendageModel(Actor* arg0, GraphicsBuffers* arg1)
{
	Hag1AdditionalMem0* temp_v0;
	s32 var_s2;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	for (var_s2 = 0; var_s2 < 4; var_s2++)
	{
		modelRender_setAppendageVisibility(D_8080A060_chdiggerboss[var_s2], temp_v0->unk30[var_s2].unk6);
	}
	func_800DF830(1);
	modelRender_drawModelToBuffer(arg1, arg0->position, arg0->rotation, arg0->scale, NULL, asset_load(0x955));
	for (var_s2 = 0; var_s2 < 4; var_s2++)
	{
		if (temp_v0->unk30[var_s2].unk4 != 0)
		{
			chdiggerboss_setAppendageState(arg0, var_s2, arg1);
		}
	}
}

void chdiggerboss_setAppendageState(Actor* arg0, s32 arg1, GraphicsBuffers* arg2)
{
	Hag1AdditionalMem0* sp64;
	f32 sp5C[2];
	s32 sp58;
	u8 temp;
	s32 sp50;
	f32 sp4C;
	f32 sp48;
	f32 sp3C[3];

	sp64 = actor_getAdditionalMem(arg0, 0U);
	sp58 = 0;
	temp = sp64->unk30[arg1].unk18;
	sp50 = graphics_updatePointProjection(temp, map_getActiveViewport(), 0, sp5C);
	switch (sp50)
	{
	case -1:
		if (sp64->unk30[arg1].unk1A != 0)
		{
			sp4C = 1.0f;
			sp48 = 1.0f;
			if (sp5C[0] < -30.0f || sp5C[0] > 334.0f)
			{
				sp4C = -1.0f;
			}
			else if (sp5C[0] <= 0.0f && sp5C[0] >= -30.0f)
			{
				sp4C = ml_map_f(sp5C[0], 0.0f, -30.0f, 1.0f, 0.0f);
			}
			else if (sp5C[0] >= 304.0f && sp5C[0] <= 334.0f)
			{
				sp4C = ml_map_f(sp5C[0], 304.0f, 334.0f, 1.0f, 0.0f);
			}
			if (sp5C[1] < -30.0f || sp5C[1] > 258.0f)
			{
				sp48 = -1.0f;
			}
			else if (sp5C[1] <= 0.0f && sp5C[1] >= -30.0f)
			{
				sp48 = ml_map_f(sp5C[1], 0.0f, -30.0f, 1.0f, 0.0f);
			}
			else if (sp5C[1] >= 228.0f && sp5C[1] <= 258.0f)
			{
				sp48 = ml_map_f(sp5C[1], 228.0f, 258.0f, 1.0f, 0.0f);
			}
			if (sp48 != -1.0f && sp48 != -1.0f)
			{
				sp58 = (sp4C + sp48) * 0.5f * 255.0f;
				sp50 = 1;
				break;
			}
		}
	case 0:
		sp58 = (u32)sp64->unk30[arg1].unk19 * 0.25f;
		if (sp58 != 0)
		{
			sp50 = 1;
		}
		break;
	case 1:
		sp58 = 0xFF;
		break;
	}
	sp64->unk30[arg1].unk19 = (sp64->unk30[arg1].unk19 + sp58) >> 1;
	if (sp50 == 1)
	{
		coords_setTargetRotation((Vec3f*)sp3C);
		func_800DF830(0);
		modelRender_setAppendageVisibility(1, sp64->unk30[arg1].unk6);
		modelRender_setEnvAlpha(sp64->unk30[arg1].unk19);
		modelRender_drawModelToBuffer(arg2, sp64->unk30[arg1].unkC, sp3C, arg0->scale, NULL, asset_load(0x954));
		sp64->unk30[arg1].unk1A = 1;
	}
	else
	{
		sp64->unk30[arg1].unk1A = 0;
	}
}

//Hag-1
void chdiggerboss_freeAppendageLights(Actor* arg0)
{
	s32 index;
	Hag1AdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unk24 = _subaddieaudioloop_freeSource(temp_v0->unk24);
	for (index = 0; index < 4; index++)
	{
		if (temp_v0->unk30[index].unk0 != 0)
		{
			light_free(temp_v0->unk30[index].unk0);
			temp_v0->unk30[index].unk0 = 0;
		}
		if (temp_v0->unk30[index].unk18 != 0)
		{
			graphics_removeProjectedPoint(temp_v0->unk30[index].unk18);
			temp_v0->unk30[index].unk18 = 0U;
		}
	}
}

//Hag-1
extern u8 D_8080A068_chdiggerboss[4];

typedef struct {
	u8 pad0[0x28];
	u32 unk28_9 : 23;
	u32 unk28_1 : 8;
	u32 unk28_0 : 1;
} Struct_chdiggerboss_marker;

// Sets the state of one of the four parts (arg1) and updates its bit in the marker. The (0, ...) keeps the read order.
void chdiggerboss_updateCollision(Actor* arg0, s32 arg1, s32 arg2)
{
	Hag1AdditionalMem0* sp34;
	s32 i;
	s32 count;

	sp34 = actor_getAdditionalMem(arg0, 0U);
	count = 0;
	sp34->unk30[arg1].unk4 = arg2;
	switch (arg2)
	{
	case 0:
		chdiggerboss_setAppendageLightState(arg0, arg1, 0);
		arg0->marker->unk18_1 = D_8080A068_chdiggerboss[arg1] | (0, arg0->marker->unk18_1);
		sp34->unk30[arg1].unk1A = 0;
		sp34->unk30[arg1].unk19 = 0;
		break;
	case 1:
		chdiggerboss_setAppendageLightState(arg0, arg1, rand_iBounded(1, 5));
		arg0->marker->unk18_1 = ~D_8080A068_chdiggerboss[arg1] & (0, arg0->marker->unk18_1);
		break;
	case 2:
		chdiggerboss_setAppendageLightState(arg0, arg1, rand_iBounded(1, 5));
		arg0->marker->unk18_1 = D_8080A068_chdiggerboss[arg1] | (0, arg0->marker->unk18_1);
		sp34->unk30[arg1].unk8 = rand_fBounded(0.8f, 1.2f);
		break;
	}
	for (i = 0; i < 4; i++)
	{
		if (sp34->unk30[i].unk4 == 1)
		{
			count++;
		}
	}
	arg1 = count > 0;
	sp34->unk25 = arg1;
	chdiggerboss_updateLightVisibility(arg0);
	if (arg1)
	{
		((Struct_chdiggerboss_marker*)arg0->marker)->unk28_1 = (s32)((Struct_chdiggerboss_marker*)arg0->marker)->unk28_1 | 4;
	}
	else
	{
		((Struct_chdiggerboss_marker*)arg0->marker)->unk28_1 = (s32)((Struct_chdiggerboss_marker*)arg0->marker)->unk28_1 & ~4;
	}
}

void func_808056B8_chdiggerboss(Actor* arg0) {
	Hag1AdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	actor_disableCollision(arg0);
	sp1C->unk2C = 1.0f;
}

void chdiggerboss_updateLightVisibility(Actor* arg0)
{
	Hag1AdditionalMem0* sp24;
	s32 sp20;
	s32 charIndex;
	s32 temp_v0_2;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	sp20 = 0;
	if (sp24->unk25 != 0)
	{
		charIndex = chdiggerboss_findAvailablePlayer(chdiggerboss_getLinkedActor(arg0));
		if ((character_canReadInput(charIndex) != 0) && (character_isControlsLocked(charIndex) == 0))
		{
			if (timer_reachedZero_dupe(&sp24->unk2C) != 0)
			{
				sp20 = 1;
			}
		}
		else
		{
			sp24->unk2C = 1.0f;
		}
	}
	actor_setCollision(arg0, sp20);
}

s32 chdiggerboss_getAppendageLightState(Actor* arg0, s32 arg1) {
	return ((Hag1AdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk30[arg1].unk4;
}

void chdiggerboss_updateAppendageLights(Actor* arg0) {
	Hag1AdditionalMem0* var_s2;
	s32 var_s3;
	s32 var_s0;
	s32 temp_s1;

	var_s2 = actor_getAdditionalMem(arg0, 0U);
	for (var_s3 = 0; var_s3 < 4; var_s3++)
	{
		if (var_s2->unk30[var_s3].unk4 == 1)
		{
			var_s0 = 1;
		}
		else
		{
			var_s0 = 0;
		}
		temp_s1 = var_s2->unk30[var_s3].unk0;
		if (temp_s1 == 0)
		{
			continue;
		}
		light_setEnabled(temp_s1, var_s0);
		if (var_s0 != 0)
		{
			light_setPosition(temp_s1, var_s2->unk30[var_s3].unkC);
			light_setColors(temp_s1, D_8080A06C_chdiggerboss[main_getFrameCountBits(1)]);
		}
	}
}

void chdiggerboss_handleElectricHit(Actor* arg0, ActorMarker* arg1)
{
	Hag1AdditionalMem0* sp24;
	f32 sp18[3];

	sp24 = actor_getAdditionalMem(arg0, 0U);
	character_tryActorDamageInterrupt(arg1->unk18_5, 6, arg0->marker);
	if (sp24->unk28 == 0.0f)
	{
		if (_subaddiecustomhits_getHitPosition(arg0, sp18, 0) == 0) {
			character_getBoundingSphere(arg1->unk18_5, sp18);
		}
		_chelectricfence_spawnSpark(arg0, sp18);
		sp24->unk28 = 0.6f;
	}
}

void chdiggerboss_setAppendageLightState(Actor* arg0, s32 arg1, s32 arg2)
{
	((Hag1AdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk30[arg1].unk6 = (s16)arg2;
}

void func_808059A4_chdiggerboss(Actor* arg0) {
	DiggerBossAdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unk24 = 0;
	temp_v0->unk25 = 0;
}

void chdiggerboss_freeAttackSound(Actor* arg0) {
	DiggerBossAdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	sp1C->unk24 = _subaddieaudioloop_freeSource(sp1C->unk24);
}

//Grunty
void chdiggerboss_setSpinState(Actor* arg0, s32 arg1)
{
	DiggerBossAdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	chdiggerboss_stopDialogCamera(arg0);
	func_80803BE8_chdiggerboss(arg0, arg1, 1);
	chdiggerboss_resetPlayerCamera(arg0);
	sp1C->unk25 = 1;
	sp1C->unk18 = 1.5f;
}

//Grunty
s32 chdiggerboss_updateSpinAttack(Actor* arg0) {
	Actor* temp_s2;
	s32 var_s0;
	s32 sp2C;
	DiggerBossAdditionalMem0* temp_s0;

	temp_s0 = actor_getAdditionalMem(arg0, 0U);
	temp_s2 = chdiggerboss_getPartner(arg0);
	sp2C = 0;
	chdiggerboss_setPlayerCameraTarget(arg0);
	if (character_isUncontrolled(character_getActiveIndex()) != 0)
	{
		return 0;
	}
	switch (temp_s0->unk25)
	{
	case 1:
		if (timer_reachedZero(&temp_s0->unk18) != 0)
		{
			temp_s0->unk25 = 2U;
		}
		break;
	case 2:
		sp2C = timer_reachedZero(&temp_s0->unk1C);
		temp_s2->rotation[1] += temp_s0->unk20 * time_getDelta();
		chdiggerboss_updateTurnSound(arg0, !sp2C);
		chdiggerboss_spawnSpinParticle(arg0, temp_s0->unk20);
		if (sp2C != 0)
		{
			for (var_s0 = 0; var_s0 < 4; var_s0++)
			{
				chdiggerboss_updateCollision(temp_s2, var_s0, 0);
			}
			chdiggerboss_restorePlayerCamera(arg0);
		}
		break;
	}
	return sp2C;
}

void chdiggerboss_spawnSpinParticle(Actor* arg0, f32 arg1)
{
	if (arg1 > 0.0f)
	{
		chdiggerboss_spawnOffsetSpinParticle(arg0, 0, D_8080A084_chdiggerboss, -90.0f);
		chdiggerboss_spawnOffsetSpinParticle(arg0, 2, D_8080A0A8_chdiggerboss, 90.0f);
	}
	else
	{
		chdiggerboss_spawnOffsetSpinParticle(arg0, 0, D_8080A090_chdiggerboss, -90.0f);
		chdiggerboss_spawnOffsetSpinParticle(arg0, 2, D_8080A09C_chdiggerboss, 90.0f);
	}
}

extern s32 D_8080A0B4_chdiggerboss[];

void chdiggerboss_spawnOffsetSpinParticle(Actor *arg0, s32 arg1, f32 *arg2, f32 arg3) {
    f32 sp44[3];
    f32 sp38[3];
    s32 sp34;
    Actor *sp30;

    if (rand_percentChance(0.2f)) {
        sp30 = chdiggerboss_getPartner(arg0);
        ml_vec3f_assign_value(sp44, rand_fBounded(10.0f, 15.0f), sp30->rotation[1] + arg3, 0.0f);
        sp44[1] += rand_fBounded(-25.0f, 25.0f);
        ml_vec3f_rotate_yaw(sp38, arg2, sp30->rotation[1]);
        ml_vec3f_add(sp38, sp30->position);
        sp34 = func_800B53A4(1);
        func_800BABB8(sp34, sp38, NULL, 1.0f, D_8080A0B4_chdiggerboss);
        particleEmitter_setSphericalVelocityRange((unkStruct800BA198 *)sp34, sp44[0], sp44[1], 0xFA, sp44[0], sp44[1], 0x190);
        particleEmitter_emitN(sp34, 1);
    }
}

//Grunty
void chdiggerboss_updateCounterAttack(Actor* arg0, s32 arg1) {
	DiggerBossAdditionalMem0* sp24;
	Actor* sp20;
	Actor* temp_v0;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	temp_v0 = chdiggerboss_getPartner(arg0);
	sp20 = temp_v0;
	sp24->unk14 = 0.0f;
	sp24->unk18 = 1.5f;
	((f32*)temp_v0->actorData)[3] = 0.0f;
	sp24->unk28 = 1;
	chdiggerboss_stopDialogCamera(arg0);
	chdiggerboss_resetPlayerCamera(arg0);
	func_80803BE8_chdiggerboss(arg0, arg1, 1);
	func_80804A50_chdiggerboss(sp20, 2);
}

//Grunty
s32 func_80805DF4_chdiggerboss(Actor* arg0)
{
	DiggerBossAdditionalMem0* temp_s0;
	f32 temp_f0;
	s32 sp2C;
	s32 sp78;
	s32 sp74;
	s32 sp70;
	f32 sp6C;
	s32 sp68;
	f32 sp64;
	f32 sp58[3];
	f32 sp4C[3];
	f32 sp40[3];
	f32 sp3C;
	Actor* temp_s1;
	f32 sp34;
	s32 pad;

	temp_s0 = actor_getAdditionalMem(arg0, 0U);
	temp_s1 = chdiggerboss_getPartner(arg0);
	sp78 = 0;
	sp74 = 0;
	chdiggerboss_setPlayerCameraTarget(arg0);
	if (character_isUncontrolled(character_getActiveIndex()) != 0)
	{
		return 0;
	}
	sp2C = timer_reachedZero_dupe(&temp_s0->unk14) != 0 && chdiggerboss_getElectricState(temp_s1) == 2;
	switch (temp_s0->unk28) {
	case 1:
		if (timer_reachedZero(&temp_s0->unk18) != 0) {
			temp_s0->unk28 = 2;
		}
		break;
	case 2:
		sp70 = timer_reachedZero(&temp_s0->unk34);
		if (sp2C != 0)
		{
			((f32*)temp_s1->actorData)[3] = ml_moveTowards_f(((f32*)temp_s1->actorData)[3], temp_s0->unk38, time_getDelta() * 300.0f);
			chdiggerboss_turnPartnerTowardPlayer(arg0, 0, temp_s0->unk3C);
			actor_updateMovement(temp_s1, 5);
		}
		if (sp70 != 0)
		{
			temp_s0->unk28 = 3;
		}
		break;
	case 3:
		((f32*)temp_s1->actorData)[3] = ml_moveTowards_f(((f32*)temp_s1->actorData)[3], 0.0f, time_getDelta() * 300.0f);
		chdiggerboss_turnPartnerTowardPlayer(arg0, 0, temp_s0->unk3C);
		actor_updateMovement(temp_s1, 5);
		if (((f32*)temp_s1->actorData)[3] == 0.0f) {
			temp_s0->unk28 = 4;
			temp_s0->unk2C = 360.0f;
		}
		break;
	case 4:
		sp6C = time_getDelta() * temp_s0->unk20;
		temp_s0->unk2C -= mlAbsF(sp6C);
		temp_s1->rotation[1] += sp6C;
		chdiggerboss_spawnSpinParticle(arg0, temp_s0->unk20);
		if (temp_s0->unk2C < 0.0f)
		{
			temp_s0->unk28 = 5;
			temp_s0->unk34 = temp_s0->unk30;
		}
		else
		{
			sp74 = 1;
		}
		break;
	case 5:
		sp68 = timer_reachedZero(&temp_s0->unk34);
		if (sp2C != 0)
		{
			((f32*)temp_s1->actorData)[3] = ml_moveTowards_f(((f32*)temp_s1->actorData)[3], temp_s0->unk38, time_getDelta() * 300.0f);
			chdiggerboss_turnPartnerTowardPlayer(arg0, 0, temp_s0->unk3C);
			actor_updateMovement(temp_s1, 5);
		}
		if (sp68 != 0)
		{
			temp_s0->unk28 = 6;
		}
		break;
	case 6:
		((f32*)temp_s1->actorData)[3] = ml_moveTowards_f(((f32*)temp_s1->actorData)[3], 0.0f, time_getDelta() * 300.0f);
		chdiggerboss_turnPartnerTowardPlayer(arg0, 0, temp_s0->unk3C);
		actor_updateMovement(temp_s1, 5);
		if (((f32*)temp_s1->actorData)[3] == 0.0f)
		{
			temp_s0->unk28 = 7;
			temp_s0->unk2C = 360.0f;
		}
		break;
	case 7:
		sp64 = time_getDelta() * temp_s0->unk20;
		temp_s0->unk2C -= mlAbsF(sp64);
		temp_s1->rotation[1] += sp64;
		chdiggerboss_spawnSpinParticle(arg0, temp_s0->unk20);
		if (temp_s0->unk2C < 0.0f)
		{
			temp_s0->unk28 = 0;
			chdiggerboss_restorePlayerCamera(arg0);
			((f32*)temp_s1->actorData)[3] = 0;
			func_80804A50_chdiggerboss(temp_s1, 1);
			sp78 = 1;
		}
		else
		{
			sp74 = 1;
		}
		break;
	}
	chdiggerboss_updateTurnSound(arg0, sp74);
	ml_vec3f_clear(sp58);
	sp58[1] = temp_s1->position[1];
	ml_vec3f_getVecFromYaw(sp4C, temp_s1->rotation[1], 1.0f);
	ml_vec3f_getVecFromYaw(sp40, ml_getYawBetween(sp58, temp_s1->position), 1.0f);
	temp_f0 = ml_vec3f_dot_product(sp4C, sp40);
	if (temp_f0 > 0.0f)
	{
		sp3C = 1800.0f - (temp_f0 * 650.0f);
	}
	else
	{
		sp3C = 1800.0f - (temp_f0 * 250.0f);
	}
	if ((sp3C * sp3C) < ml_get_dist_sq_horiz_vec3f(sp58, temp_s1->position))
	{
		sp34 = temp_s1->position[1];
		ml_vec3f_getVecFromYaw(temp_s1->position, ml_getYawBetween(sp58, temp_s1->position), sp3C);
		temp_s1->position[1] = sp34;
	}
	return sp78;
}

void chdiggerboss_pausePartnerMovement(Actor* arg0) {
	DiggerBossAdditionalMem0* sp1C;
	Actor* hag1;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	hag1 = chdiggerboss_getPartner(arg0);
	sp1C->unk14 = 2.0f;
	((f32*)hag1->actorData)[3] = 0;
}

//Grunty
s32 chdiggerboss_isFacingPlayer(Actor* arg0)
{
	DiggerBossAdditionalMem0* sp2C;
	f32 sp28;
	f32 sp24;

	sp2C = actor_getAdditionalMem(arg0, 0U);
	sp24 = time_getDelta();
	if (sp2C->unk8 == 2)
	{
		return -1;
	}
	sp28 = ml_normalizeAngle_f(player_getCharacterYawFromActor(arg0, chdiggerboss_findAvailablePlayer(arg0)) - arg0->rotation[1]);
	sp2C->unk10 = ml_easeAngle(sp2C->unk10, sp28, 0.1f, sp24 * 4.0f, sp24 * 100.0f);
	return ml_isAngleWithin(sp2C->unk10, sp28, 10.0f);
}

s32 chdiggerboss_turnPartnerTowardPlayer(Actor* arg0, s32 arg1, f32 arg2) {
	f32 sp34;
	f32 sp30;
	f32 sp2C;
	f32 sp28;
	Actor* sp24;
	s32 sp20;
	sp28 = time_getDelta();
	sp24 = chdiggerboss_getPartner(arg0);
	sp34 = player_getCharacterYawFromActor(arg0, chdiggerboss_findAvailablePlayer(arg0));
	sp30 = sp24->rotation[1];
	sp24->rotation[1] = ml_stepAngleTowards(sp30, sp34, sp28 * arg2);
	sp2C = ml_balancedNormalizeAngle_diff_f(sp24->rotation[1], sp30);
	if (mlAbsF(ml_balancedNormalizeAngle_diff_f(sp30, sp34)) > 20.0f)
	{
		chdiggerboss_spawnSpinParticle(arg0, sp2C);
	}
	sp20 = ml_isAngleWithin(sp24->rotation[1], sp34, 10.0f);
	if (arg1 != 0)
	{
		chdiggerboss_updateTurnSound(arg0, sp20 == 0);
	}
	return sp20;
}

void chdiggerboss_updateTurnSound(Actor* arg0, s32 arg1)
{
	DiggerBossAdditionalMem0* sp24;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	sp24->unk24 = _subaddieaudioloop_setActive(sp24->unk24, arg0->position, arg1, &D_8080A0EC_chdiggerboss, arg0->unk70_0);
}

//Grunty
typedef struct {
    u8 pad0[8];
    u8 unk8;
    u8 pad9;
    u8 unkA;
} Struct_chdiggerboss_6528;

void chdiggerboss_applyPartnerBoneOffsets(Actor *this, s32 model, s32 arg2) {
    s32 pad;
    f32 animSpeed;
    s32 pad2[2];
    f32 duration;
    f32 speed;
    Struct_chdiggerboss_6528 *other;

    animSpeed = ((DiggerBossAdditionalMem0 *)actor_getAdditionalMem(this, 0))->unk10;
    boneList_addRotation(model, 3, 1.0f, 0.0f, animSpeed, 0.0f);
    boneList_addRotation(model, 0x5B, 1.0f, 0.0f, animSpeed, 0.0f);
    if (this->unk3C != NULL) {
        other = (Struct_chdiggerboss_6528 *)actor_getAdditionalMem(chdiggerboss_getPartner(this), 0);
        if (other->unk8 != 0) {
            duration = func_800E8C58(other->unkA);
            speed = 1.0f / _dbskeleton_getScale(modelbin_getSkeleton(arg2));
            boneList_addTranslation(model, 3, speed, 0.0f, duration, 0.0f);
            boneList_addTranslation(model, 0x5B, speed, 0.0f, duration, 0.0f);
        }
    }
}

void chdiggerboss_stopBoneSound(Actor* arg0) {
	((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk78 = 0;
}

void chdiggerboss_freeImpactSound(Actor* arg0) {
	DiggerBossAdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	sp1C->unk78 = _subaddieaudioloop_freeSource(sp1C->unk78);
}

//Grunty

s32 chdiggerboss_startQuestionAttack(Actor* arg0)
{
	DiggerBossAdditionalMem0* mem;
	Actor* sp30;
	s16 sp2E;
	s32 temp_v0;

	mem = actor_getAdditionalMem(arg0, 0U);
	sp30 = func_80806D84_chdiggerboss(arg0);
	hud_setItemValue(0x10A, mem->unk2, 0);
	switch (mem->unk5C)
	{
	case 2:
		chdiggerboss_prepareQuestionPlayer(arg0);
		func_808056B8_chdiggerboss(chdiggerboss_getPartner(arg0));
		break;
	case 3:
		func_808056B8_chdiggerboss(chdiggerboss_getPartner(arg0));
		if (timer_reachedZero(&mem->unk60) != 0)
		{
			actor_setMarkerCollisionFlag(arg0, 1);
			mem->unk5C = 4;
		}
		break;
	case 4:
		func_80108B04(arg0, 0);
		break;
	case 5:
		if (sp30 != NULL && _subaddieskeleton_getBonePosition(arg0, 0x1E, sp30->position) != 0)
		{
			ml_translateAngleDist(sp30->position, arg0->rotation[1] + mem->unk10, 80.0f);
		}
		if (actor_isAnimAt(arg0, 0.33f) != 0)
		{
			sp2E = mem->unk41 ? mem->unk6A : mem->unk6C;
			event_sendToActor(sp30, 0xA, ((s16)chdiggerboss_findAvailablePlayer(arg0) << 0x10) | (u16)sp2E);
			mem->unk64 = 0;
		}
		if (actor_isAnimStopped(arg0) != 0)
		{
			if (mem->unk5E == 0)
			{
				mem->unk5D--;
				if (mem->unk5D == 0)
				{
					mem->unk5C = 8;
					mem->unk60 = 1.0f;
				}
				else
				{
					chdiggerboss_setState(arg0, 8);
					mem->unk5C = 6;
					mem->unk5E = 3;
					mem->unk60 = mem->unk74;
				}
			}
			else
			{
				chdiggerboss_setState(arg0, 8);
				mem->unk5C = 6;
				mem->unk60 = mem->unk70;
			}
		}
		break;
	case 6:
		if (mem->unk2 == mem->unk69)
		{
			mem->unk5C = 8;
			mem->unk60 = 1.0f;
		}
		else if (timer_reachedZero(&mem->unk60) != 0)
		{
			mem->unk5C = 4;
		}
		break;
	case 7:
		if (actor_isAnimStopped(arg0) != 0)
		{
			if (mem->unk2 == mem->unk69)
			{
				mem->unk5C = 8;
				mem->unk60 = 1.0f;
			}
			else if (mem->unk5E == 0)
			{
				if (mem->unk5D == 0)
				{
					mem->unk5C = 8;
					mem->unk60 = 1.0f;
				}
				else
				{
					mem->unk5C = 4;
				}
			}
			else
			{
				mem->unk5C = 4;
			}
		}
		break;
	case 8:
		if (_subaddiefind_findActorByPropId(0x4F2, 0) == NULL && timer_reachedZero(&mem->unk60) != 0)
		{
			actor_setMarkerCollisionFlag(arg0, 0);
			if (mem->unk5F != 0 && mem->unk2 != mem->unk69)
			{
				mem->unk5C = 0;
				return 1;
			}
			temp_v0 = _character_findCharOfTransform(TRANSFORM_11_CLOCKWORK);
			if (temp_v0 != -1)
			{
				mem->unk5C = 9;
				character_checkInterrupt(temp_v0, 0x8E);
			}
			else
			{
				chdiggerboss_restoreQuestionCamera(arg0);
			}
		}
		break;
	case 10:
		func_808056B8_chdiggerboss(chdiggerboss_getPartner(arg0));
		chdiggerboss_restoreQuestionCamera(arg0);
		break;
	case 11:
		func_808056B8_chdiggerboss(chdiggerboss_getPartner(arg0));
		if (timer_reachedZero(&mem->unk60) != 0)
		{
			mem->unk5C = 0;
			if (mem->unk2 == mem->unk69)
			{
				chdiggerboss_updateProjectileAttack(arg0);
				func_80806EE4_chdiggerboss(arg0, 0);
				return 2;
			}
			return 1;
		}
		break;
	}
	return 0;
}

//Grunty
void chdiggerboss_updateQuestionAttack(Actor* arg0, s32 arg1, u8* arg2) {
	DiggerBossAdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	rare_memcpy(&temp_v0->unk68, arg2, 0x10);
	temp_v0->unk5E = 3;
	temp_v0->unk60 = 1.75f;
	temp_v0->unk5D = *arg2;
	func_80803BE8_chdiggerboss(arg0, arg1, 8);
	chdiggerboss_stopDialogCamera(arg0);
	if (character_getTransform(character_getActiveIndex()) == TRANSFORM_11_CLOCKWORK)
	{
		temp_v0->unk5C = 1;
		character_checkInterrupt(character_getActiveIndex(), 0x8EU);
		return;
	}
	chdiggerboss_prepareQuestionPlayer(arg0);
}

void chdiggerboss_prepareQuestionPlayer(Actor* arg0) {
	DiggerBossAdditionalMem0* sp3C;
	f32 sp30[3];
	f32 sp24[3];
	s32 sp20;

	sp3C = actor_getAdditionalMem(arg0, 0U);
	if ((sp3C->unk5F != 0) || (sp3C->unk4 != 0))
	{
		sp3C->unk5C = 3;
		sp3C->unk60 = 0.15f;
		return;
	}
	sp20 = chdiggerboss_findAvailablePlayer(arg0);
	sp3C->unk5C = 3;
	sp3C->unk60 = 1.75f;
	character_getCoords(sp20, sp30);
	ml_vec3f_assign_value(sp24, 0.0f, ml_getYawBetween(sp30, arg0->position), 0.0f);
	character_setIdealRotation(sp20, sp24);
	character_checkInterruptWithValue(sp20, 0x61, 1);
}

void chdiggerboss_restoreQuestionCamera(Actor* arg0) {
	s32 pad;
	s32 temp_a0;
	DiggerBossAdditionalMem0* temp_s0;

	temp_s0 = actor_getAdditionalMem(arg0, 0U);
	temp_a0 = chdiggerboss_findAvailablePlayer(arg0);
	if (temp_s0->unk4 != 0) {
		temp_s0->unk5C = 0xB;
		temp_s0->unk60 = 0.15f;
		return;
	}
	character_checkInterrupt(temp_a0, 0x63U);
	character_checkInterruptWithValue(temp_a0, 0x61, 2);
	chdiggerboss_updateDialogCamera(arg0, 5, 1);
	temp_s0->unk5C = 0xB;
	temp_s0->unk60 = 1.0f;
}

void chdiggerboss_setupQuestionAttack(Actor* arg0, s32 arg1)
{
	DiggerBossAdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	switch (temp_v0->unk5C)
	{
	case 1:
		temp_v0->unk5C = 2U;
		return;
	case 9:
		temp_v0->unk5C = 0xAU;
		return;
	}
}

//Grunty
void chdiggerboss_spawnQuestionProjectile(Actor* arg0, s32 arg1) {
	DiggerBossAdditionalMem0* sp1C;
	Actor* sp18;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	if (arg1 == 0)
	{
		sp18 = actor_spawnChild(0x4F2, &arg0);
		_subaddieskeleton_getBonePosition(arg0, 0x1E, sp18->position);
		sp1C->unk64 = sp18->marker;
		sp1C->unk5C = 5;
		if (sp1C->unk5E > 0)
		{
			sp1C->unk5E--;
		}
		chdiggerboss_setState(arg0, 7);
	}
}

Actor* func_80806D84_chdiggerboss(Actor* arg0) {
	DiggerBossAdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	if (temp_v0->unk64 != NULL) {
		return actorList_getFromMarker(temp_v0->unk64);
	}
	return NULL;
}

//Grunty
void func_8010963C(Actor *, f32 *, ActorMarker *);
u8 chdiggerboss_playImpactSound(Actor *arg0, u8 arg1);

void chdiggerboss_handleDamage(Actor *this, s32 arg1) {
    DiggerBossAdditionalMem0 *local = (DiggerBossAdditionalMem0 *)actor_getAdditionalMem(this, 0);
    s32 damage;
    f32 pos[3];

    switch (((ActorMarker *)arg1)->unk24_22) {
        case 0x26C:
            damage = 1;
            break;
        case 0x26D:
        case 0x26E:
            damage = 2;
            break;
        case 0x26F:
            damage = 3;
            break;
        default:
            return;
    }
    local->unk2 = ml_max_i(local->unk2 - damage, local->unk69);
    local->unk78 = chdiggerboss_playImpactSound(this, local->unk78);
    if (local->unk2 == local->unk69) {
        actor_setMarkerCollisionFlag(this, 0);
    }
    chdiggerboss_getAttackPosition(this, pos);
    func_8010963C(this, pos, (ActorMarker *)arg1);
    switch (local->unk5C) {
        case 4:
            break;
        case 5:
            if (local->unk64 != 0) {
                break;
            }
        default:
            chdiggerboss_setState(this, 9);
            local->unk5C = 7;
            break;
        case 7:
            break;
    }
}

void func_80806EE4_chdiggerboss(Actor* arg0, s32 arg1) {
	((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk5F = (s8)arg1;
}

u8 chdiggerboss_playImpactSound(Actor* arg0, u8 arg1)
{

	if (arg1 == 0)
	{
		arg1 = _subaddieaudioquick_newSoundSource(arg0, arg0->position);
	}
	sfxsource_setSoundId(D_8080A11C_chdiggerboss[rand_iBounded(0, 2)]);
	sfxsource_playSoundList(arg1, arg0->position, &D_8080A104_chdiggerboss);
	return arg1;
}

extern s32 D_8080A120_chdiggerboss;
extern f32 D_8080A134_chdiggerboss[3];
s32 ml_getYawBetweenIfDistinct(f32[3], f32[3], f32 *);
f32 ml_absBalancedNormalizeAngle_diff_f(f32, f32);
void _chbounce_setSpawnYaw(f32);
void _chbaddiesetup_addCallbackWithFiveArgs(s32, s32, s32, s32, s32, s32);
void _spawnQueue_bundleWithYaw_f32();
f32 rand_fBounded(f32, f32);

void chdiggerboss_updateProjectileAttack(Actor *this) {
    f32 pos[3];
    f32 zero = 0.0f;
    f32 yaw;
    f32 targetYaw;
    Actor *body;

    body = chdiggerboss_getPartner(this);
    chdiggerboss_getAttackPosition(this, pos);
    if (!ml_getYawBetweenIfDistinct(pos, D_8080A134_chdiggerboss, &targetYaw)) {
        targetYaw = 0.0f;
    }
    if (ml_absBalancedNormalizeAngle_diff_f(body->rotation[1] + 90.0f, targetYaw) < ml_absBalancedNormalizeAngle_diff_f(body->rotation[1] - 90.0f, targetYaw)) {
        yaw = body->rotation[1] + 90.0f;
    } else {
        yaw = body->rotation[1] - 90.0f;
    }
    _chbounce_setSpawnYaw(rand_fBounded(-30.0f, 30.0f) + yaw);
    _chbaddiesetup_addCallbackWithFiveArgs((s32)_spawnQueue_bundleWithYaw_f32, 0x21, *(s32 *)&pos[0], *(s32 *)&pos[1], *(s32 *)&pos[2], *(s32 *)&zero);
    _subaddieaudioquick_playSound(this, this->position, &D_8080A120_chdiggerboss);
}

//Grunty

s32 chdiggerboss_setupProjectileAttack(Actor* arg0)
{
	DiggerBossAdditionalMem0* sp24;
	Actor* sp20;
	Actor* sp1C;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	chdiggerboss_setPlayerCameraTarget(arg0);
	switch (sp24->unk7C)
	{
	case 1:
		if (timer_reachedZero(&sp24->unk84) != 0)
		{
			sp24->unk7C = 2;
		}
		break;
	case 2:
		if (chdiggerboss_turnPartnerTowardPlayer(arg0, 1, 80.0f) != 0)
		{
			sp20 = chdiggerboss_getPartner(arg0);
			if (chdiggerboss_getAnswerBits(arg0) != 0)
			{
				chdiggerboss_setAppendageVisible(sp20, 3, 1);
				chdiggerboss_setAppendageVisible(sp20, 4, 1);
				chdiggerboss_setBodyState(sp20, 0x11);
			}
			else
			{
				chdiggerboss_setAppendageVisible(sp20, 3, 1);
				chdiggerboss_setBodyState(sp20, 0xF);
			}
			sp24->unk7C = 3;
		}
		break;
	case 3:
		sp1C = chdiggerboss_getPartner(arg0);
		chdiggerboss_turnPartnerTowardPlayer(arg0, 1, 80.0f);
		if (actor_isAnimAt(sp1C, 0.14f) != 0)
		{
			func_80108B04(arg0, 1);
		}
		if (chdiggerboss_getAnswerBits(arg0) != 0 && actor_isAnimAt(sp1C, 0.28f) != 0)
		{
			func_80108B04(arg0, 2);
		}
		break;
	case 4:
		if (timer_reachedZero(&sp24->unk84) != 0)
		{
			sp24->unk7C = 2;
		}
		break;
	case 5:
		if (_subaddiefind_findActorByPropId(0x4F3, 0) == NULL && _subaddiefind_findActorByPropId(0x4F4, 0) == NULL)
		{
			sp24->unk7C = 0;
			chdiggerboss_restorePlayerCamera(arg0);
			return 1;
		}
		break;
	}
	return 0;
}

//Grunty
void chdiggerboss_updateProjectileMenu(Actor* arg0, s32 arg1, s16* arg2) {
	DiggerBossAdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	rare_memcpy(&sp1C->unk88, arg2, 0x10);
	chdiggerboss_stopDialogCamera(arg0);
	chdiggerboss_resetPlayerCamera(arg0);
	func_80803BE8_chdiggerboss(arg0, arg1, 1);
	sp1C->unk7C = 1;
	sp1C->unk84 = 1.5f;
	sp1C->unk7E = arg2[0];
}

//Grunty

void chdiggerboss_buildAnswerOptions(Actor* arg0, s32 arg1)
{
	DiggerBossAdditionalMem0* mem;
	Actor* sp60;
	Actor* sp5C;
	s32 sp58;
	f32 sp4C[3];
	f32 sp40[3];
	f32 sp3C;
	f32 sp38;
	f32 sp34;
	f32 sp30;

	mem = actor_getAdditionalMem(arg0, 0U);
	sp60 = chdiggerboss_getPartner(arg0);
	sp58 = chdiggerboss_findAvailablePlayer(arg0);
	if (chdiggerboss_getAnswerBits(arg0) != 0)
	{
		sp3C = player_getCharacterYawFromActor(arg0, sp58);
		sp38 = mem->unk8A;
		sp34 = mem->unk8C;
		if (arg1 == 2)
		{
			sp30 = -90.0f;
		}
		else
		{
			sp30 = 90.0f;
		}
		player_predictPosition(sp58, sp40, 0.0f);
		ml_translateAngleDist(sp40, rand_fBounded(-80.0f, 80.0f) + (sp3C + sp30), rand_fBounded(sp38, sp34));
	}
	else
	{
		player_predictPosition(sp58, sp40, 0.0f);
	}
	sp40[1] = 0.0f;
	if (ml_vec3f_magnitude_sq(sp40) > 3240000.0f)
	{
		ml_vec3f_set_length(sp40, 1800.0f);
	}
	sp40[1] = arg0->position[1];
	switch (arg1)
	{
	case 1:
		chdiggerboss_setAppendageVisible(sp60, 3, 0);
		_subaddieskeleton_tryGetReferencePosition(sp60->marker, 0xB, sp4C);
		sp5C = func_80108528(0x4F3, sp4C, 0, &arg0);
		ml_vec3f_copy(sp5C->actorDataf, sp40);
		actor_setScale(sp5C, 0.25f);
		sp5C->unk54 = 0.0f;
		sp5C->actorDataf[3] = rand_fBounded(mem->unk94, mem->unk96);
		_subaddieaudioquick_playSound(arg0, arg0->position, &D_8080A140_chdiggerboss);
		if (mem->unk7E > 0)
		{
			mem->unk7E--;
		}
		break;
	case 2:
		chdiggerboss_setAppendageVisible(sp60, 4, 0);
		_subaddieskeleton_tryGetReferencePosition(sp60->marker, 0xA, sp4C);
		sp5C = func_80108528(0x4F3, sp4C, 0, &arg0);
		ml_vec3f_copy(sp5C->actorDataf, sp40);
		actor_setScale(sp5C, 0.25f);
		sp5C->unk54 = 45.0f;
		sp5C->actorDataf[3] = rand_fBounded(mem->unk94, mem->unk96);
		_subaddieaudioquick_playSound(arg0, arg0->position, &D_8080A140_chdiggerboss);
		break;
	}
	if (chdiggerboss_getAnswerBits(arg0) == 0 || arg1 == 2)
	{
		if (mem->unk7E == 0)
		{
			mem->unk7C = 5;
		}
		else
		{
			mem->unk7C = 4;
			mem->unk84 = mem->unk90;
		}
	}
}

s32 chdiggerboss_getAnswerBits(Actor* arg0) {
	return ((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unk80;
}

void func_80807640_chdiggerboss(Actor* arg0) {
	((Hag1AdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unkA0 = 0;
}

void chdiggerboss_freeElectricSound(Actor* arg0) {
	Hag1AdditionalMem0* sp1C;
	sp1C = actor_getAdditionalMem(arg0, 0U);
	sp1C->unkA0 = _subaddieaudioloop_freeSource(sp1C->unkA0);
}

//Grunty
void chdiggerboss_updateCollisionState(Actor* arg0, s32 arg1)
{
	Actor* temp_s4;
	s32 var_s0;
	s32 var_v0;
	s32 temp;
	DiggerBossAdditionalMem0* temp_s3;

	temp_s3 = actor_getAdditionalMem(arg0, 0U);
	temp_s4 = chdiggerboss_getPartner(arg0);
	if (arg1 != 0)
	{
		temp = 1;
	}
	else
	{
		if (temp_s3->unkA3 != 0)
		{
			var_v0 = 1;
		}
		else
		{
			var_v0 = 0;
		}
		temp = var_v0;
	}
	for (var_s0 = 0; var_s0 < 4; var_s0++)
	{
		if (temp_s3->unkA2 & (1 << var_s0))
		{
			chdiggerboss_updateCollision(temp_s4, var_s0, temp);
		}
	}
}

//Grunty
void chdiggerboss_meterEmpty(Actor* arg0, s32 arg1, f32 arg2) {
	Actor* temp_s2;
	s32 var_s0;
	DiggerBossAdditionalMem0* temp_s1;

	temp_s1 = actor_getAdditionalMem(arg0, 0U);
	temp_s2 = chdiggerboss_getPartner(arg0);
	var_s0 = 0;
	temp_s1->unk98 = arg2;
	temp_s1->unk9C = 2.0f;
	temp_s1->unkA3 = 1;
	temp_s1->unkA2 = 0U;
	for (var_s0 = 0; var_s0 < 4; var_s0++)
	{
		if (chdiggerboss_getAppendageLightState(temp_s2, var_s0) != 0)
		{
			temp_s1->unkA2 |= (1 << var_s0);
		}
	}
	chdiggerboss_stopDialogCamera(arg0);
	func_80803BE8_chdiggerboss(arg0, arg1, 1);
	chdiggerboss_setEngineSoundMode(chdiggerboss_getPartner(arg0), 3);
}

//Grunty

s32 chdiggerboss_updateFinalEncounter(Actor* arg0, s32 arg1)
{
	DiggerBossAdditionalMem0* mem;
	Actor* hag1;
	f32 sp3C[3];
	s32 i;
	s32 pad[3];

	mem = actor_getAdditionalMem(arg0, 0U);
	hag1 = chdiggerboss_getPartner(arg0);
	hud_setItemValue(0x10B, chdiggerboss_getRemainingCount(), 0);
	if (character_includedInTransformMask(character_getActiveIndex(), 0x10000) != 0)
	{
		if (_subaddieskeleton_tryGetReferencePosition(chdiggerboss_getPartner(arg0)->marker, 7, sp3C) != 0 && player_isHitSphereNearPoint(sp3C, 0, 0x32) != 0)
		{
			mem->unkA0 = 1;
			arg0->unk74_17 = mem->unkA0;
			func_800FE850();
			_gcgoto_warpToMap(0x18A, 1);
		}
	}
	switch (mem->unkA3)
	{
	case 0:
		if (timer_reachedZero(&mem->unk9C) != 0)
		{
			for (i = 0; i < 4; i++)
			{
				if (mem->unkA2 & (1 << i))
				{
					chdiggerboss_updateCollision(hag1, i, 1);
				}
			}
			mem->unkA3 = 1;
			mem->unk9C = 2.0f;
		}
		break;
	case 1:
		if (timer_reachedZero(&mem->unk9C) != 0)
		{
			for (i = 0; i < 4; i++)
			{
				if (mem->unkA2 & (1 << i))
				{
					chdiggerboss_updateCollision(hag1, i, 0);
				}
			}
			mem->unk9C = 0.8f;
			mem->unkA3 = 2;
		}
		break;
	case 2:
		for (i = 0; i < 4; i++)
		{
			if (mem->unkA2 & (1 << i))
			{
				chdiggerboss_updateCollision(hag1, i, rand_percentChance(0.5f) ? 0 : 1);
			}
		}
		if (timer_reachedZero(&mem->unk9C) != 0)
		{
			for (i = 0; i < 4; i++)
			{
				if (mem->unkA2 & (1 << i))
				{
					chdiggerboss_updateCollision(hag1, i, 0);
				}
			}
			mem->unkA3 = 0;
			mem->unk9C = 2.0f;
		}
		break;
	}
	if (timer_reachedZero_dupe(&mem->unk98) != 0 && mem->unkA0 == 0)
	{
		if (chdiggerboss_markEncounterFlag(arg0, 0xA) == 0)
		{
			chdiggerboss_setEncounterState(arg0, 0x1728, 0x106);
		}
		chdiggerboss_setEngineSoundMode(chdiggerboss_getPartner(arg0), 2);
		chdiggerboss_updateCounterAttack(arg0, arg1);
		return 1;
	}
	return 0;
}

void func_80807B18_chdiggerboss(Actor* arg0) {
	DiggerBossAdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unkA4 = 0;
	temp_v0->unkC8 = 0;
	temp_v0->unkA6 = 0;
	temp_v0->unkA7 = 4;
}

void func_80807B4C_chdiggerboss(Actor* arg0) 
{
}

//Grunty

void chdiggerboss_handleDialogChoice(Actor* arg0)
{
	DiggerBossAdditionalMem0* mem;
	s32 sp60;
	Actor* sp5C;
	f32 sp58;
	Actor* temp_v0;
	s32 sp50;
	s32 pad;

	mem = actor_getAdditionalMem(arg0, 0U);
	switch (mem->unkA4)
	{
	case 0:
		if (mem->unkA5 != 0 && _subaddiefind_countActorsByPropId(0x131) < mem->unkA6)
		{
			mem->unkA4 = 1;
			func_80108B04(arg0, 4);
		}
		break;
	case 1:
		break;
	case 2:
		sp60 = timer_reachedZero(&mem->unkC4);
		sp5C = actorList_getFromMarker(mem->unkC8);
		sp58 = ml_map_f(mem->unkC4, 0.0f, 1.0f, 1.0f, 0.0f);
		ml_vec3f_interpolate(sp5C->position, mem->unkB4, mem->unkA8, sp58);
		sp5C->position[1] += func_8001395C(sp58 * 3.1415927f) * 500.0f;
		character_pushOutOfSphere(character_getActiveIndex(), sp5C->position, sp5C->scale * 90.0f, sp5C->scale * 100.0f);
		if (sp60 != 0)
		{
			dustEmitter_spawnPuff(sp5C->position, 0, &D_8080A150_chdiggerboss, 1, 0.8f, 0.0f, 0x64, 0x96, 0);
			sfxsource_playAtPosition(0x419, 1.0f, 0x6D60, sp5C->position, 1200.0f, 8000.0f);
			sp5C->unk64_20 = 1;
			mem->unkA4 = 3;
		}
		break;
	case 3:
		_sucoaster_clearFlag(actorList_getFromMarker(mem->unkC8));
		if (mem->unkA5 != 0)
		{
			mem->unkA4 = 0;
		}
		else
		{
			mem->unkA4 = 4;
		}
		mem->unkC8 = NULL;
		break;
	case 4:
		if (mem->unkA7 != 0)
		{
			mem->unkA7--;
		}
		else
		{
			temp_v0 = _subaddiefind_findActorByPropId(0x131, (s32)&sp50);
			while (temp_v0 != NULL)
			{
				event_sendToActor(temp_v0, 0x9A, 0);
				temp_v0 = _subaddiefind_findNextActorByPropId(0x131, &sp50);
			}
			mem->unkA4 = 0;
		}
		break;
	}
}

//grunty
void chdiggerboss_setEncounterPhase(Actor* arg0, s32 arg1) {
	DiggerBossAdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unkA5 = 1;
	temp_v0->unkA6 = (s8)arg1;
}

void chdiggerboss_setPartnerPhase(Actor* arg0)
{
	DiggerBossAdditionalMem0* temp_v0;
	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unkA5 = 0;
	if ((temp_v0->unkA4 != 1) && (temp_v0->unkA4 != 2) && (temp_v0->unkA4 != 3)) {
		temp_v0->unkA4 = 4U;
	}
}

//Grunty

void chdiggerboss_initMoveSound(Actor* arg0, s32 arg1)
{
	DiggerBossAdditionalMem0* mem;
	f32 sp38[3];
	Actor* sp34;
	s32 sp30;

	mem = actor_getAdditionalMem(arg0, 0U);
	if (arg1 == 4)
	{
		sp30 = chdiggerboss_findAvailablePlayer(arg0);
		ml_vec3f_clear(sp38);
		if (ml_getYawBetweenIfDistinct(arg0->position, sp38, &mem->unkC0) == 0)
		{
			mem->unkC0 = player_getCharacterYawFromActor(arg0, sp30) + (rand_percentChance(0.5f) ? 1.0f : -1.0f) * 45.0f;
		}
		ml_vec3f_copy(mem->unkB4, arg0->position);
		mem->unkB4[1] += 500.0f;
		ml_vec3f_copy(mem->unkA8, arg0->position);
		ml_translateAngleDist(mem->unkA8, mem->unkC0, 600.0f);
		sp34 = func_80108528(0x131, mem->unkB4, mem->unkC0, &arg0);
		sp34->unk74_17 = 0;
		sp34->rotation[1] = mem->unkC0;
		actor_setScale(sp34, rand_fBounded(1.2f, 1.6f));
		mem->unkC8 = sp34->marker;
		mem->unkA4 = 2;
		mem->unkC4 = 1.0f;
		_subaddieaudioquick_playSound(arg0, arg0->position, &D_8080A154_chdiggerboss);
	}
}

void func_80807FD8_chdiggerboss(Actor* arg0) {
	Hag1AdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unkA8 = 0;
	temp_v0->unkA6 = 0;
}

void chdiggerboss_stopMoveSound(Actor* arg0) {
	Hag1AdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	sp1C->unkA6 = _subaddieaudioloop_freeSource(sp1C->unkA6);
}

//Hag-1
void chdiggerboss_updateElectricTrail(Actor* arg0) {
	Hag1AdditionalMem0* sp24;
	s32 sp20;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	sp20 = 0;
	if (sp24->unkA4 == 1) {
		sp20 = 1;
		if (main_getFrameCountBits(1) != 0) {
			chdiggerboss_spawnElectricTrail(arg0);
		}
	}
	sp24->unkA6 = _subaddieaudioloop_setActive(sp24->unkA6, arg0->position, sp20, &D_8080A160_chdiggerboss, arg0->unk70_0);
}
//Hag-1
void func_808080C0_chdiggerboss(Actor* arg0, s32 arg1)
{
	Hag1AdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	sp1C->unkA4 = arg1;
	switch (arg1)
	{
		case 0:
			if (sp1C->unkA8 != NULL)
			{
				sp1C = sp1C;
				event_sendToActorByMarker(sp1C->unkA8, 0x4F, 0);
				sp1C->unkA8 = NULL;
				return;
			}
		case 1:
			return;
		case 2:
			if (sp1C->unkA8 == NULL)
			{
				func_80108B04(arg0, 3U);
			}
			break;
	}
}
void chdiggerboss_spawnChildActor(Actor* arg0, s32 arg1) {
	Hag1AdditionalMem0* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	if (arg1 == 3) {
		sp1C->unkA8 = (s32)actor_spawnChild(0x178, &arg0)->marker;
	}
}

void chdiggerboss_spawnElectricTrail(Actor* arg0) {
	f32 sp34[3];
	f32 sp28[3];

	ml_vec3f_copy(sp28, arg0->position);
	ml_translateAngleDist(sp28, arg0->rotation[1], -80.0f);
	sp28[1] += 80.0f;
	ml_vec3f_copy(sp34, sp28);
	ml_translateAngleDist(sp34, arg0->rotation[1] + 90.0f, 200.0f);
	particleEmitter_spawnFromCommands(sp34, arg0->position, 1.0f, 1, &D_8080A16C_chdiggerboss);
}
//Grunty

void chdiggerboss_spawnSoundParticles(Actor* arg0)
{
	DiggerBossAdditionalMem0* sp3C;
	Actor* sp38;
	s32 pad;
	Actor* sp30;
	s16 pad2;
	s16 sp2C;

	sp3C = actor_getAdditionalMem(arg0, 0U);
	hud_setItemValue(0x10A, sp3C->unk2, 0);
	chdiggerboss_setAppendageMode(arg0);
	switch (sp3C->unkCC)
	{
	case 0:
		break;
	case 1:
		func_80108B04(arg0, 5);
		break;
	case 2:
		sp38 = chdiggerboss_getAppendageActor(arg0);
		if (sp38 != NULL)
		{
			actor_setScale(sp38, ml_map_f(actor_getAnimTimer(arg0), 0.0f, 1.0f, 0.1f, 0.8f));
		}
		if (actor_isAnimStopped(arg0) != 0)
		{
			if (sp3C->unkCD != 0)
			{
				func_80808560_chdiggerboss(arg0);
			}
			else
			{
				chdiggerboss_setState(arg0, 0xB);
				sp3C->unkCC = 3;
			}
		}
		break;
	case 3:
		if (sp3C->unkCD != 0)
		{
			func_80808560_chdiggerboss(arg0);
		}
		break;
	case 4:
		if (timer_reachedZero(&sp3C->unkD0) != 0)
		{
			chdiggerboss_setState(arg0, 0xC);
			sp3C->unkCC = 5;
		}
		break;
	case 5:
		sp30 = chdiggerboss_getAppendageActor(arg0);
		if (actor_isAnimAt(arg0, 0.33f) != 0)
		{
			sp2C = chdiggerboss_findAvailablePlayer(arg0);
			event_setFloatArg(800.0f);
			event_sendToActor(sp30, 0xA, (sp2C << 0x10) | 0xDAC);
			sp3C->unkD4 = NULL;
		}
		if (actor_isAnimStopped(arg0) != 0)
		{
			chdiggerboss_setState(arg0, 8);
			sp3C->unkCC = 1;
			sp3C->unkD0 = 0.5f;
		}
		break;
	}
}

void chdiggerboss_freeLoopSound(Actor* arg0)
{
	DiggerBossAdditionalMem0* sp1C;
	sp1C = actor_getAdditionalMem(arg0, 0U);
	sp1C->unk78 = _subaddieaudioloop_freeSource(sp1C->unk78);
}

//Grunty
void chdiggerboss_startPartnerAttack(Actor* arg0, s32 arg1) {
	DiggerBossAdditionalMem0* temp_s1;
	s32 sp40;
	f32 sp34[3];
	f32 sp28[3];

	temp_s1 = actor_getAdditionalMem(arg0, 0U);
	sp40 = chdiggerboss_findAvailablePlayer(arg0);
	temp_s1->unk3 = 1;
	temp_s1->unkD8 = 0;
	func_80803BE8_chdiggerboss(arg0, arg1, 8);
	character_getCoords(sp40, sp34);
	ml_vec3f_assign_value(sp28, 0.0f, ml_getYawBetween(sp34, arg0->position), 0.0f);
	character_setIdealRotation(sp40, sp28);
	if (chdiggerboss_isEncounterComplete(arg0, 0xB) == 0)
	{
		chdiggerboss_updateDialogCamera(arg0, 3, 1);
		chdiggerboss_setEncounterState(arg0, 0x172D, 0x10E);
		temp_s1->unkCC = 1;
		return;
	}
	actor_setMarkerCollisionFlag(arg0, 1);
	temp_s1->unkCC = 1;
}

//Grunty
void func_80808560_chdiggerboss(Actor* arg0)
{
	DiggerBossAdditionalMem0* sp24;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	actor_setScale(chdiggerboss_getAppendageActor(arg0), 0.8f);
	chdiggerboss_setState(arg0, 0xB);
	chdiggerboss_stopDialogCamera(arg0);
	actor_setMarkerCollisionFlag(arg0, 1);
	sp24->unkCC = 4;
	sp24->unkD0 = 0.5f;
}

//Grunty
void chdiggerboss_spawnAttackAppendage(Actor* arg0, s32 arg1)
{
	DiggerBossAdditionalMem0* temp_s0;
	Actor* sp20;

	temp_s0 = actor_getAdditionalMem(arg0, 0U);
	if (arg1 == 5) 
	{
		sp20 = actor_spawnChild(0x4F6, &arg0);
		temp_s0->unkD4 = sp20->marker;
		chdiggerboss_setAppendageMode(arg0);
		if (chdiggerboss_markEncounterFlag(arg0, 0xB) == 0) 
		{
			actor_setScale(sp20, 0.1f);
			chdiggerboss_setState(arg0, 0xA);
			temp_s0->unkCC = 2;
			return;
		}
		actor_setScale(sp20, 0.8f);
		chdiggerboss_setState(arg0, 0xB);
		temp_s0->unkCC = 4;
		temp_s0->unkD0 = 0.5f;
	}
}

Actor* chdiggerboss_getAppendageActor(Actor* arg0) {
	DiggerBossAdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	if (temp_v0->unkD4 != NULL) {
		return actorList_getFromMarker(temp_v0->unkD4);
	}
	return NULL;
}

//Grunty
typedef struct {
    u8 pad0[0x2];
    s8 unk2;
    u8 pad3[0xC9];
    s8 unkCC;
    u8 padCD[0xB];
    u8 unkD8;
} Struct_digger_boss_temp_v0;

void chdiggerboss_handleProjectileHit(Actor *arg0, s32 arg1) {
    u32 temp_t8;
    Struct_digger_boss_temp_v0 *temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0U);
    temp_v0->unkD8 = chdiggerboss_playImpactSound(arg0, temp_v0->unkD8);
    if (((*(ActorMarker **)((s8 *)(temp_v0) + 0xD4)) != NULL) && ((temp_t8 = (u32) (*(u32 *)((s8 *)(arg1) + 0x24)) >> 0x16, (temp_t8 == 0x26C)) || (temp_t8 == 0x26D) || (temp_t8 == 0x26E) || (temp_t8 == 0x26F))) {
        actor_setMarkerCollisionFlag(arg0, 0);
        func_80803BE8_chdiggerboss(arg0, 0x41, 0xD);
        chdiggerboss_updateDialogCamera(arg0, 3, 1);
        chdiggerboss_setEncounterState(arg0, 0x1735, 0x14C);
        character_checkInterrupt(chdiggerboss_findAvailablePlayer(arg0), 0x63U);
        event_sendToActorByMarker((*(ActorMarker **)((s8 *)(temp_v0) + 0xD4)), 0x9B, (s32) (arg0->position[1] + 200.0f));
        (*(ActorMarker **)((s8 *)(temp_v0) + 0xD4)) = NULL;
        temp_v0->unkCC = 0;
        temp_v0->unk2 = 0;
    }
}

void chdiggerboss_setAppendageMode(Actor* arg0) 
{
	DiggerBossAdditionalMem0* sp44;
	Actor* sp40;
	f32 sp34[3];
	f32 sp28[3];
	f32 sp24;

	sp44 = actor_getAdditionalMem(arg0, 0U);
	sp40 = chdiggerboss_getAppendageActor(arg0);
	if (sp40 != NULL) 
	{
		if (_subaddieskeleton_getBonePosition(arg0, 0x10, &sp34) != 0)
		{
			sp24 = arg0->rotation[1] + sp44->unk10;
			_subaddieskeleton_getBonePosition(arg0, 0x1E, &sp28);
			ml_vec3f_interpolate(sp40->position, sp34, sp28, 0.5f);
			ml_translateAngleDist(sp40->position, sp24, 80.0f);
			sp40->position[1] += 80.0f;
		}
	}
}

void chdiggerboss_initElectricArcState(Actor* arg0)
{
    chdiggerboss_setElectricArcState(arg0,1);
}

//Hag-1
void chdiggerboss_spawnElectricArcs(Actor* arg0)
{
	s32 var_s0;
	Hag1AdditionalMem0* hag1Mem;

	var_s0 = 0;
	hag1Mem = actor_getAdditionalMem(arg0, 0U);
	for (var_s0 = 0; var_s0 < 4; var_s0++)
	{
		if (hag1Mem->unkB0[var_s0] != NULL)
		{
			chdiggerboss_spawnElectricArc(arg0, actorList_getFromMarker(hag1Mem->unkB0[var_s0]), var_s0);
		}
	}
}

//Hag-1
void chdiggerboss_initElectricAttack(Actor* arg0) {
	ActorMarker* temp_a0;
	s32 var_s0;
	Hag1AdditionalMem0* hag1Mem;

	hag1Mem = actor_getAdditionalMem(arg0, 0U);
	for (var_s0 = 0; var_s0 < 4; var_s0++)
	{
		if (hag1Mem->unkB0[var_s0] != NULL)
		{
			if (actorList_isMarkerValid(hag1Mem->unkB0[var_s0]) != 0)
			{
				actorMarker_mark_delete(hag1Mem->unkB0[var_s0]);
			}
			hag1Mem->unkB0[var_s0] = NULL;
		}
	}
}

typedef struct {
    u8 pad0[0xB0];
    ActorMarker *unkB0[4];
} Struct_chdiggerboss_89BC;

Actor *func_80108528(s32, f32 *, s32, Actor **);
void chdiggerboss_spawnElectricArc(Actor *, Actor *, s32);

void chdiggerboss_spawnElectricArcActors(Actor *arg0, s32 arg1) {
    Struct_chdiggerboss_89BC *mem;
    Actor *child;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg1 == 6) {
        for (i = 0; i < 2; i++) {
            child = func_80108528(0x50A, arg0->position, 10, &arg0);
            func_80103110(child, 1);
            actor_setScale(child, 1.5f);
            child->unk74_17 = FALSE;
            child->unk74_7 = 0x43;
            chdiggerboss_spawnElectricArc(arg0, child, i);
            mem->unkB0[i] = child->marker;
        }
        for (; i < 4; i++) {
            child = func_80108528(0x50A, arg0->position, 10, &arg0);
            func_80103110(child, 1);
            actor_setScale(child, 0.8f);
            _subaddiefade_setGrayscaleColor(child, 0xFF, 0, 0);
            child->unk74_17 = FALSE;
            child->unk74_7 = 0x3E;
            chdiggerboss_spawnElectricArc(arg0, child, i);
            mem->unkB0[i] = child->marker;
        }
    }
}

void chdiggerboss_setElectricArcState(Actor* arg0, s32 arg1)
{
	ActorMarker* temp_a0;
	s32 var_s1;
	Hag1AdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	if (arg1 != temp_v0->unkAC)
	{
		temp_v0->unkAC = arg1;
		if (temp_v0->unkAC != 0)
		{
			if (temp_v0->unkB0[0] == 0)
			{
				func_80108B04(arg0, 6U);
			}
		}
		else
		{
			for (var_s1 = 0; var_s1 < 4; var_s1++)
			{
				temp_a0 = temp_v0->unkB0[var_s1];
				if (temp_a0 != NULL)
				{
					actorMarker_mark_delete(temp_a0);
					temp_v0->unkB0[var_s1] = NULL;
				}
			}
		}
	}
}

void chdiggerboss_spawnElectricArc(Actor* arg0, Actor* arg1, s32 arg2)
{
	ml_getOffsetFromPitchYaw(arg1->position, D_8080A1BC_chdiggerboss[arg2], arg0->rotation[1] + D_8080A1AC_chdiggerboss[arg2], D_8080A1CC_chdiggerboss[arg2]);
	ml_vec3f_add(arg1->position, arg0->position);
	actor_updateMarkerTransform(arg1);
}

//Hag-1
void chdiggerboss_updateElectricState(Actor* arg0)
{
	Hag1AdditionalMem0* sp1C;
	s32 var_v1;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	for (var_v1 = 0; var_v1 < 2; var_v1++)
	{
		sp1C->unkC0[var_v1] = 0.0f;
	}
	ml_vec3f_copy(sp1C->unkD4, arg0->position);
	sp1C->unkE0 = (f32)arg0->rotation[1];
}

//Hag-1
void chdiggerboss_startElectricAttack(Actor* arg0) {
	Hag1AdditionalMem0* sp24;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	chdiggerboss_resetElectricState(arg0, 0, -1.0f, D_8080A1E8_chdiggerboss);
	chdiggerboss_resetElectricState(arg0, 1, 1.0f, D_8080A1DC_chdiggerboss);
	chdiggerboss_updateElectricMeshLoops(arg0);
	ml_vec3f_copy(sp24->unkD4, arg0->position);
	sp24->unkE0 = (f32)arg0->rotation[1];
}

void chdiggerboss_resetElectricState(Actor* arg0, s32 arg1, f32 arg2, f32* arg3)
{
	Hag1AdditionalMem0* mem;
	f32 sp60;
	f32 sp54[3];
	f32 sp48[3];
	f32 sp44;
	f32 var_f2;
	s32 temp;
	s32 pad[2];

	mem = actor_getAdditionalMem(arg0, 0U);
	sp60 = time_getDelta();
	ml_vec3f_rotate_yaw(sp54, arg3, arg0->rotation[1]);
	ml_vec3f_add(sp54, arg0->position);
	ml_vec3f_rotate_yaw(sp48, arg3, mem->unkE0);
	ml_vec3f_add(sp48, mem->unkD4);
	sp44 = ml_vec3f_distance(sp54, sp48);
	if (ml_vec3f_is_equal(arg0->position, mem->unkD4) != 0)
	{
		var_f2 = (ml_balancedNormalizeAngle_diff_f(mem->unkE0, arg0->rotation[1]) <= 0.0f ? 1.0f : -1.0f) * arg2;
	}
	else
	{
		var_f2 = 1.0f;
	}
	mem->unkC8[arg1] += sp44 * 12.0f * var_f2 * 64.0f * sp60;
	temp = mem->unkC8[arg1];
	if (temp >= 0x2000)
	{
		mem->unkC8[arg1] -= 8192.0f;
	}
	else if (temp < 0)
	{
		mem->unkC8[arg1] += 8192.0f;
	}
	mem->unkD0[arg1] = mem->unkC8[arg1];
	mem->unkC0[arg1] += sp44 * 0.013333334f * var_f2 * 57.29578f;
}

void chdiggerboss_updateElectricMeshLoops(Actor* arg0) {
	s32 temp_v0;

	temp_v0 = actor_getGlidOwner();
	if (temp_v0 != 0)
	{
		_glid_applyRangeCallbacks(temp_v0, 1, _chdiggerboss_updateElectricLoop, arg0->marker);
		_glid_applyRangeCallbacks(temp_v0, 2, _chdiggerboss_updateElectricLoop, arg0->marker);
	}
}

void chdiggerboss_updateElectricLoop(s32 arg0, Vtx* arg1, Vtx* arg2, s32 arg3, ActorMarker* arg4)
{
	Hag1AdditionalMem0* mem;
	Vtx* end;
	s16 scroll;

	mem = actor_getAdditionalMem(actorList_getFromMarker(arg4), 0U);
	switch (arg0)
	{
	case 1:
		scroll = mem->unkD0[0];
		for (end = arg1 + arg3; arg1 < end; arg1++, arg2++)
		{
			arg2->v.tc[1] = arg1->v.tc[1] + scroll;
		}
		break;
	case 2:
		scroll = mem->unkD0[1];
		for (end = arg1 + arg3; arg1 < end; arg1++, arg2++)
		{
			arg2->v.tc[1] = arg1->v.tc[1] + scroll;
		}
		break;
	}
}

void chdiggerboss_setElectricState(Actor* arg0, s32 arg1, s32 arg2)
{
	DiggerBossAdditionalMem0* temp_s1;
	s32 index = 0;
	temp_s1 = actor_getAdditionalMem(arg0, 0U);
	for (index = 0; index < 3; index++)
	{
		boneList_addRotation((Unkfunc_800E0960_1*)arg1, D_8080A1F4_chdiggerboss[index], 1.0f, temp_s1->unkC0, 0.0f, 0.0f);
	}
	for (index = 0; index < 3; index++)
	{
		boneList_addRotation((Unkfunc_800E0960_1*)arg1, D_8080A1FC_chdiggerboss[index], 1.0f, temp_s1->unkC4, 0.0f, 0.0f);
	}
}

void chdiggerboss_finishEncounter(Actor* arg0)
{
	Actor* sp24;
	DiggerBossAdditionalMem0* temp_s0;

	sp24 = chdiggerboss_getPartner(arg0);
	temp_s0 = actor_getAdditionalMem(arg0, 0U);
	chdiggerboss_setElectricArcState(sp24, 0);
	func_80803BE8_chdiggerboss(arg0, 0x43, 1);
	flag_setValueTrue(FLAG_043_PROGRESS_DEFEATED_HAG_1);
	_gcfrontend_markEntryComplete(0x83);
	func_800FDC28(0x16U);
	temp_s0->unkDC = -1;
	temp_s0->unkE4 = 0;
	temp_s0->unkE8 = 0;
	temp_s0->unkEC = 0;
	temp_s0->unkF0 = 0;
	temp_s0->unkF4 = 0;
	chdiggerboss_updatePartnerAttack(arg0);
}

s32 chdiggerboss_isPartnerAttackComplete(Actor* arg0)
{
	if ((timer_reachedZero(&((DiggerBossAdditionalMem0*)actor_getAdditionalMem(arg0, 0U))->unkE0) != 0) && (chdiggerboss_updatePartnerAttack(arg0) == 0))
	{
		return 0;
	}
	return 1;
}

s32 chdiggerboss_updatePartnerAttack(Actor* arg0)
{
	DiggerBossAdditionalMem0* temp_v0;

	temp_v0 = actor_getAdditionalMem(arg0, 0U);
	temp_v0->unkDC++;
	if (temp_v0->unkDC >= 5U)
	{
		comusic_stopTrack(D_8080A1FE_chdiggerboss[temp_v0->unkDC][0]);
		temp_v0->unkE4 = 0;
		return 0;
	}
	temp_v0->unkE0 = D_8080A208_chdiggerboss[temp_v0->unkDC][0];
	_chexploder_queueModelAtPosition(arg0, 0x91C, arg0->position, arg0->rotation[1], 1.0f, 7);
	if (temp_v0->unkDC != 0)
	{
		comusic_stopTrack(D_8080A1FE_chdiggerboss[temp_v0->unkDC][0]);
	}
	func_800FC6B0(D_8080A206_chdiggerboss[temp_v0->unkDC][0]);
	return 1;
}

void chdiggerboss_handleExplosionEvent(Actor* arg0)
{
	Actor* temp_s0;
	DiggerBossAdditionalMem0* sp20;
	Actor* temp_v0_2;
	ActorMarker* temp_a0;

	temp_s0 = actorList_getFromMarker(event_getPointerArg());
	sp20 = actor_getAdditionalMem(arg0, 0U);
	chdiggerboss_switchActorCamera(arg0, temp_s0->marker, D_8080A204_chdiggerboss[sp20->unkDC][0], 0x28);
	_chexploder_setVelocityRange(temp_s0, 1000.0f, 1200.0f);
	_chexploder_setScaledCollisionRadius(temp_s0, 0xFA);
	_chexploder_hidePieces(temp_s0, &D_8080A240_chdiggerboss);
	chdiggerboss_spawnExplosionEffects(arg0);
	temp_a0 = sp20->unkE4;
	if (temp_a0 != NULL) {
		actorMarker_mark_delete(temp_a0);
	}
	sp20->unkE4 = temp_s0->marker;
	if (arg0->unk3C != NULL) {
		temp_v0_2 = chdiggerboss_getPartner(arg0);
		temp_v0_2->unk3C = NULL;
		arg0->unk3C = NULL;
		actor_mark_delete(temp_v0_2);
	}
}

void chdiggerboss_spawnExplosionEffects(Actor* arg0)
{
	f32 spA4[3];
	f32 sp98[3];
	f32 sp8C[3];
	DiggerBossAdditionalMem0* mem;
	s32 emitter;
	s32 i;

	mem = actor_getAdditionalMem(arg0, 0U);
	ml_vec3f_copy(spA4, arg0->position);
	spA4[1] += 300.0f;
	if (mem->unkE8 != 0)
	{
		partEmitMgr_freeEmitter(mem->unkE8);
	}
	mem->unkE8 = particleEmitter_spawnFromCommands(spA4, spA4, 3.0f, 1, &D_8080A25C_chdiggerboss);
	if (mem->unkEC != 0)
	{
		partEmitMgr_freeEmitter(mem->unkEC);
	}
	emitter = func_800B53A4(8);
	mem->unkEC = emitter;
	for (i = 0; i < 8; i++)
	{
		ml_vec3f_getVecFromYaw(sp8C, i * 45.0f, rand_fBounded(120.0f, 160.0f));
		ml_vec3f_add(sp8C, spA4);
		sp8C[1] += rand_fBounded(10.0f, 50.0f);
		func_800BABB8(emitter, sp8C, spA4, 1.0f, D_8080A2B8_chdiggerboss);
	}
	if (mem->unkF0 != 0)
	{
		partEmitMgr_freeEmitter(mem->unkF0);
	}
	mem->unkF0 = particleEmitter_spawnFromCommands(spA4, spA4, 1.0f, 1, D_8080A294_chdiggerboss);
	if (mem->unkF4 != 0)
	{
		partEmitMgr_freeEmitter(mem->unkF4);
	}
	coords_setTargetRotation((Vec3f*)sp98);
	emitter = func_800B53A4(1);
	mem->unkF4 = emitter;
	func_800BABB8(emitter, spA4, spA4, 1.0f, D_8080A294_chdiggerboss);
	particleEmitter_setRotation(emitter, sp98[0] + 90.0f, sp98[1], sp98[2]);
	particleEmitter_emitN(emitter, 1);
	_subaddieaudioquick_playSound(arg0, arg0->position, &D_8080A250_chdiggerboss);
	sfxsource_playPooled(7, -1, arg0->position, &D_8080A22C_chdiggerboss);
}

