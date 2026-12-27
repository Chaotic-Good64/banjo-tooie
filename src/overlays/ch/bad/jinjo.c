#include "ch/bad/jinjo.h"

typedef struct CHBADJINJO_STRUCT1 {
	s16 unk0;
	s16 unk2;
	s16 unk4;
	u16 unk6;
	s16 unk8;
	s16 unkA;
	s32 unkC;
	f32 unk10[3];
	f32 unk1C;
	f32 unk20;
	u8 unk24;
	u8 unk25;
	u8 unk26;
	u8 unk27;
}CHBADJINJO_STRUCT1;

void chbadjinjo_setState(Actor*, s32);
s32 chbadjinjo_isPlayerInRange(Actor*);
void chbadjinjo_playTimedSound(Actor*, s32, f32);
void chbadjinjo_playSound(Actor*, s32);
void chbadjinjo_freeSound(Actor*);

extern s32 D_8080124C_chbadjinjo;
extern s32 D_808012D0_chbadjinjo;
extern s32 D_808012E8_chbadjinjo;
extern ActorData D_80801288_chbadjinjo;
extern s32 D_808012DC_chbadjinjo;
extern s32 D_808012F8_chbadjinjo;
extern s32 D_80801308_chbadjinjo;
extern s32 D_80801324_chbadjinjo;
extern Vec2f D_80801348_chbadjinjo;
extern Struct_801026CC D_80801370_chbadjinjo;
extern s32 D_8080137C_chbadjinjo;
extern f32 D_80801330_chbadjinjo[3];
extern f32 D_8080133C_chbadjinjo[3];
extern s16 D_80801384_chbadjinjo[];

extern u8 D_8012762C;


//s32 actor_isAnimAt(s32, f32); /* merge: superseded by header */


ActorData* chbadjinjo_getActorData()
{
    return &D_80801288_chbadjinjo;
}
void chbadjinjo_setParticle(unkStruct800BA198* arg0, f32* arg1, s32 arg2)
{
	particleEmitter_setAsset(arg0, ASSET_9EA_DARK_ORANGE_SPARKLE);
	particleEmitter_setAccelerationRange(arg0, 0, -0xFA, 0, 0, -0xFA, 0);
	func_800BA594(arg0, 0.4f, 0.8f);
	particleEmitter_setPosition(arg0, arg1);
	particleEmitter_setAlphaRange(arg0, 0.03f, 0.03f);
	particleEmitter_setAngularVelocityRange(arg0, 0, 0, 0xC8, 0, 0, 0xF0);
	particleEmitter_setSizeRange(arg0, 0.7f, 0.7f);
	particleEmitter_setFlags(arg0, 0x1000);
	particleEmitter_setStartSizeRange(arg0, 0.5f, 0.5f);
}

void chbadjinjo_spawnSparkles(f32* arg0, f32 arg1, s32 arg2)
{
	unkStruct800BA198* sp2C;

	sp2C = func_800B53A4(0xA);
	chbadjinjo_setParticle(sp2C, arg0, arg2);
	particleEmitter_setSphericalVelocityRange(sp2C, -0xF, (-60.0f + arg1), 0x15E, -5, (60.0f + arg1), 0x1C2);
	particleEmitter_emitN(sp2C, 0xA);
}

void chbadjinjo_spawnSmallSparkles(Actor* arg0, f32* arg1, f32 arg2, s32 arg3)
{
	unkStruct800BA198* sp2C;

	sp2C = func_800B53A4(4);
	chbadjinjo_setParticle(sp2C, arg1, arg3);
	particleEmitter_setSphericalVelocityRange(sp2C, -0xF, (-60.0f + arg2), 0x32, -5, (60.0f + arg2), 0x96);
	particleEmitter_emitN(sp2C, 4);
	if (rand_percentChance(0.1f) != 0)
	{
		chbadjinjo_playSound(arg0, &D_808012D0_chbadjinjo);
	}
}

f32 chbadjinjo_getScaleForMap(void)
{
	switch (D_8012762C)
	{
		case 19:
			return 420.0f;
		case 16:
			return 440.0f;
		case 15:
			return 460.0f;
		case 18:
			return 450.0f;
		case 20:
			return 500.0f;
		case 21:
			return 550.0f;
		case 22:
			return 600.0f;
		case 23:
			return 650.0f;
		case 24:
			return 700.0f;
		case 25:
			return 630.0f;
		case 26:
			return 600.0f;
		default:
			return 0.0f;
	}
}


void chbadjinjo_init(Actor* arg0)
{
	CHBADJINJO_STRUCT1* sp24;

	sp24 = actor_getAdditionalMem(arg0, 0U);
	if (game_isReplayMinigame() != 0)
	{
		actor_mark_delete(arg0);
		return;
	}
	_subaddierouteDll_initSearchResult(arg0, sp24, arg0->position);
	arg0->actorDataf[3] = 0;
	arg0->actorDataf[5] = 0;
	ml_vec3f_copy(sp24->unk10, arg0->position);
	sp24->unk24 = rand_iBounded(0, 9);
	arg0->actorDataf[6] = chbadjinjo_getScaleForMap();
}

void chbadjinjo_updateAttack(Actor* arg0)
{
	CHBADJINJO_STRUCT1* sp4C;
	CHBADJINJO_STRUCT1* sp48;

	sp4C = actor_getAdditionalMem(arg0, 0U);
	if (sp4C->unk1C > 0.0f)
	{
		sp4C->unk1C -= time_getDelta();
		return;
	}
	else {
		sp4C->unk1C = 0.5f;
	}

	if (ml_absBalancedNormalizeAngle_diff_f(arg0->rotation[1], func_8010CD28(arg0)) > 120.0f)
	{
		return;
	}

	if (func_8010C9B0(arg0->position, 0xFAU) != 0)
	{
		sp48 = actor_getAdditionalMem(arg0, 0U);
		{
			f32 sp3C[3] = D_80801330_chbadjinjo;
			ml_vec3f_add(sp3C, arg0->position);
			chbadjinjo_spawnSparkles(sp3C, func_8010CD28(arg0), sp48->unk24);
		}
		chbadjinjo_playSound(arg0, (s32)&D_808012D0_chbadjinjo);
		arg0->unk58 = 0.5f;
		sp48->unk20 = 0.5f;
		chbadjinjo_setState(arg0, 6);
		return;
	}
	{
		CHBADJINJO_STRUCT1* sp38;
		sp38 = actor_getAdditionalMem(arg0, 0U);
		{
			f32 sp2C[3] = D_8080133C_chbadjinjo;
			ml_vec3f_add(sp2C, arg0->position);
			chbadjinjo_spawnSmallSparkles(arg0, sp2C, arg0->rotation[1], sp38->unk24);
		}
	}
	if (main_getFrameCountBits(7) != 0)
	{
		chbadjinjo_playSound(arg0, &D_808012DC_chbadjinjo);
	}
}

void chbadjinjo_update(Actor* arg0)
{
    CHBADJINJO_STRUCT1* sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp3C[3];
    f32 gameSpeed;
    f32 sp34;
    sp54 = actor_getAdditionalMem(arg0, 0U);
    sp50 = 1.0f;
    gameSpeed = time_getDelta();
    if (arg0->unk7A_2)
    {
        chbadjinjo_freeSound(arg0);
        return;
    }
    if (sp54->unk20 > 0.0f)
    {
        sp54->unk20 -= gameSpeed;
        arg0->marker->unk24_22 = 0x5632;
    }
    else
    {
        arg0->marker->unk24_22 = 0x5631;
    }


    timer_reachedZero(&arg0->unk58);
    player_getCachedCoords(sp3C);
    ml_getYawBetweenIfDistinct(arg0->position, sp3C, &sp4C);
    sp48 = ml_balancedNormalizeAngle_diff_f(arg0->rotation[1], sp4C);
    if (arg0->unk8C != 0) 
    {
        sp50 = func_800F3780(actor_getAnimTimer(arg0), &D_80801348_chbadjinjo, 5);
    }
    switch (arg0->unk70_10)
    {
        case 1:
            if (rand_f() < 0.015f)
            {
                if (activePlayer_isFacingPosition(arg0->position, 55.0f) != 0)
                {
                    func_80102424(arg0, 3);
                }
                else 
                {
                    func_80102424(arg0, 2);
                }
            }
            if (chbadjinjo_isPlayerInRange(arg0) != 0)
            {
                chbadjinjo_setState(arg0, 5);
            }
            break;
        case 2:
            chbadjinjo_playTimedSound(arg0, (s32)&D_80801308_chbadjinjo, 0.2f);
            if (actor_isAnimAt(arg0, 0.999f) != 0)
            {
                chbadjinjo_setState(arg0, 1);
            }
            break;
        case 3:
            chbadjinjo_playTimedSound(arg0, (s32)&D_80801324_chbadjinjo, 0.2f);
            if (actor_isAnimAt(arg0, 0.999f) != 0)
            {
                chbadjinjo_setState(arg0, 1);
            }
            break;
        case 4:
            actor_playFootstep(arg0, (s32)&D_8080137C_chbadjinjo);
            if (actor_isAnimAt(arg0, 0.999f) != 0)
            {
                chbadjinjo_setState(arg0, 1);
            }
            else if (sp48 >= 0.0f)
            {
                arg0->rotation[1] -= 80.0f * time_getDelta();
            }
            else
            {
                arg0->rotation[1] += 80.0f * time_getDelta();
            }
            break;
        case 5:
            player_getCachedCoords(arg0->actorDataf);
            if (arg0->unk64_29)
            {
                sp34 = _subaddiejoy_updateStickMovement(arg0, &arg0->unk54, 3);
                arg0->actorDataf[3] = arg0->actorDataf[5];
                func_80102BF8(arg0, 0.2f, 8.0f, 500.0f);
                actor_moveWithScale(arg0, 0x205015U, sp34 * sp50);
                if (_subaddiejoy_updateStickMovement(arg0, NULL, 0) < 0.05f)
                {
                    chbadjinjo_setState(arg0, 1);
                }
                chbadjinjo_updateAttack(arg0);
            }
            else
            {
                if (_subaddierouteDll_isUpdateFrame(arg0) != 0)
                {
                    arg0->unk54 = func_80102D78(arg0, arg0->actorDataf);
                    _subaddierouteDll_findOpenRouteDirection(arg0, sp54, arg0->rotation[1], arg0->unk54, 200.0f, 0x5800);
                    sp54->unkC = (s32)sp54->unk6;
                }
                _subaddierouteDll_updateIdealYaw(arg0, sp54, sp54->unkC, 0.15f, 8.0f, 200.0f);
                arg0->actorDataf[3] = ml_moveTowards_f(arg0->actorDataf[3], arg0->actorDataf[5], time_getDelta() * 400.0f);
                actor_setAnimDurationByDistance(arg0, D_80801370_chbadjinjo, arg0->actorDataf[3]);
                actor_moveWithScale(arg0, 0x305115U, sp50);
                chbadjinjo_updateAttack(arg0);
                if ((_subaddierouteDll_isUpdateFrame(arg0) != 0) && (rand_percentChance(0.2f) != 0) && ((func_8010C9B0(arg0->position, 0x3E8U) == 0) || (actor_isWithinActiveRegion(arg0) == 0)))
                {
                    chbadjinjo_setState(arg0, 6);
                }
            }
            break;
        case 6:
            if (chbadjinjo_isPlayerInRange(arg0) != 0)
            {
                chbadjinjo_setState(arg0, 5);
            }
            if (_subaddierouteDll_isUpdateFrame(arg0) != 0)
            {
                arg0->unk54 = func_80102D78(arg0, (f32*)arg0->actorDataf);
                _subaddierouteDll_findOpenRouteDirection(arg0, sp54, arg0->rotation[1], arg0->unk54, 200.0f, 0x5800);
                sp54->unkC = (s32)sp54->unk6;
            }
            _subaddierouteDll_updateIdealYaw(arg0, sp54, sp54->unkC, 0.15f, 8.0f, 200.0f);
            arg0->actorDataf[3] = ml_moveTowards_f(arg0->actorDataf[3], arg0->actorDataf[5], time_getDelta() * 400.0f);
            actor_setAnimDurationByDistance(arg0, D_80801370_chbadjinjo, arg0->actorDataf[3]);
            actor_moveWithScale(arg0, 0x305115U, sp50);
            if ((_subaddierouteDll_isUpdateFrame(arg0) != 0) && (rand_percentChance(0.2f) != 0) && (position_isWithinRangeOf(arg0->position, 100.0f, sp54->unk10) != 0))
            {
                chbadjinjo_setState(arg0, 1);
            }
            break;
        case 7:
            if (actor_isAnimStopped(arg0) != 0)
            {
                _subaddieDll_entrypoint_4(arg0, 0U);
                if (actor_setStorageState(arg0, 2) == 0)
                {
                    _subaddiefade_startFadeOut(arg0);
                }
            }
            break;
    }
    if (actor_getAnimIndex(arg0) == 0x1AD)
    {
        actor_playFootstep(arg0, 0);
    }
    if (!(arg0->unk64_29) && (s32)arg0->unk70_10 < 4 && ((sp48 > 45.0f) || (sp48 < -45.0f)))
    {
        func_80102424(arg0, 4);
    }
    if ((s32)arg0->unk70_10 < 8)
    {
        player_pushAllOutOfActorSphere(arg0);
    }
    chbadjinjo_freeSound(arg0);

}

s32 chbadjinjo_eventHandler(Actor* arg0, s32 eventType, s32 arg2)
{
    CHBADJINJO_STRUCT1* sp1C;
    switch (eventType)
    {
        case EVENT_95_ACTOR_SPAWNED:
            sp1C = actor_getAdditionalMem(arg0, 0U);
            _subaddierouteDll_cacheRouteNodes(arg0);
            func_80103140(arg0, 0x643U, (sp1C->unk24 + 0xC31));
            break;

        case 0x40:
            chbadjinjo_playSound(arg0, (s32)&D_808012E8_chbadjinjo);
            chbadjinjo_setState(arg0, 7);
            break;

        case 0x1:
            chbadjinjo_setState(arg0, 5);
            break;
        case 0x2:
            if (_subaddieDll_updateSurfaceRegion(arg0) == 0)
            {
                if (actor_setStorageState(arg0, 1) == 0)
                {
                    _subaddiefade_startFadeOut(arg0);
                }
            }
            else
            {
                chbadjinjo_setState(arg0, 6);
            }
            break;

        case EVENT_1F_ACTOR_ONSCREEN:
            actor_preDraw(arg0);
            modelRender_setAppendageVisibility(3, 2);
            break;
        case 0x38:
            event_setPointerArg(&D_8080124C_chbadjinjo);
            return 5;
        case 0x4D:
            if (actor_setStorageState(arg0, 3) == 0)
            {
                return 0;
            }
            break;
        default:
            return 0;
    }
    return 1;
}
void chbadjinjo_free(s32 arg0) 
{
}
s32 chbadjinjo_getDialoguePortrait(Actor* arg0)
{
	return D_80801384_chbadjinjo[((CHBADJINJO_STRUCT1*)actor_getAdditionalMem(arg0, 0U))->unk24];
}
void chbadjinjo_setState(Actor* arg0, s32 arg1)
{
    CHBADJINJO_STRUCT1* sp2C;

    sp2C = actor_getAdditionalMem(arg0, 0U);
    func_80102424(arg0, arg1);
    switch (arg1)
    {
        case 5:
            if (flag_getAndSetValue(FLAG_057_FTT_MINJO, 1) == 0)
            {
                _subaddiedialog_show(arg0->marker, 0xCE8U, 3U, arg0->position, chbadjinjo_getDialoguePortrait(arg0));
            }
            chbadjinjo_playSound(arg0, (s32)&D_808012F8_chbadjinjo);
            arg0->actorDataf[5] = arg0->actorDataf[6];
            return;
        case 6:
            ml_vec3f_copy(arg0->actorDataf, sp2C->unk10);
            arg0->actorDataf[5] *= 0.5f;
            return;
        case 7:
            arg0->unk70_4 = 0;
            arg0->unk70_25 = arg0->unk70_4;
            arg0->unk64_30 = 0;
            arg0->unk64_31 = arg0->unk64_30;
            actor_disableCollision(arg0);
            _subaddieDll_entrypoint_4(arg0, 1U);
        case 1:
            return;
    }
}
s32 chbadjinjo_isPlayerInRange(Actor* arg0)
{
    if (arg0->unk58 > 0.0f)
    {
        return 0;
    }
    if (arg0->unk64_29)
    {
        if (_subaddiejoy_updateStickMovement(arg0, NULL, 0) > 0.1f)
        {
            return 1;
        }
        return 0;
    }
    if ((_subaddierouteDll_isUpdateFrame(arg0) != 0) && (func_8010C9B0(arg0->position, 0x3E8U) != 0) && (_suchase_isNearestActor(arg0) != 0) && (actor_isWithinActiveRegion(arg0) != 0))
    {
        return 1;
    }
    return 0;
}
void chbadjinjo_playTimedSound(Actor* arg0, s32 arg1, f32 arg2)
{
	if (actor_isAnimAt(arg0, arg2) != 0)
	{
		chbadjinjo_playSound(arg0, arg1);
	}
}
void chbadjinjo_playSound(Actor* arg0, s32 arg1)
{
	if (arg0->unk5F == 0)
	{
		arg0->unk5F = _subaddieaudioquick_newSoundSource(arg0, arg0->position);
		sfxSource_setunk43_7ByIndex(arg0->unk5F, 3);
	}
	sfxsource_setVolume(arg0->unk5F, 0x55F0);
	sfxsource_setPitch(arg0->unk5F, 1.0f);
	sfxsource_playSoundList(arg0->unk5F, arg0->position, (s16*)arg1);
	sfxsource_play(arg0->unk5F);
}

void chbadjinjo_freeSound(Actor* arg0)
{
	if ((arg0->unk5F != 0) && (sfxsource_isPlaying(arg0->unk5F) == 0))
	{
		sfxsource_freeSfxsourceByIndex(arg0->unk5F);
		arg0->unk5F = 0U;
	}
}
