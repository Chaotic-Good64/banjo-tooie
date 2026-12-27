#include "core2/1E72180.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
}UNKD_80117EC0;
extern UNKD_80117EC0 D_80117EC0[];

s32 player_getStructSize() 
{
    return sizeof(ba_unknown_BC_s);
}

void player_initBounds(PlayerState* self) 
{
    s32 sp3C[3];
    s32 sp30[3];
    enum map_e sp2C;
    s32 index;
    UNKD_80117EC0* temp;

    sp2C = map_getCurrent();
    mapModel_getCollisionBounds(sp30, sp3C);
    ml_vec3i_to_vec3f(self->unkBC->unkC, sp30);
    ml_vec3i_to_vec3f(self->unkBC->unk0, sp3C);
    temp = D_80117EC0;
    while (temp->unk0 != 0 && sp2C != temp->unk0)
    {
        temp++;
    }
    self->unkBC->unkC[0] -= (f32)temp->unk2;
    self->unkBC->unkC[1] -= (f32)temp->unk4;
    self->unkBC->unkC[2] -= (f32)temp->unk6;
    self->unkBC->unk0[0] += (f32)temp->unk8;
    self->unkBC->unk0[1] += (f32)temp->unkA;
    self->unkBC->unk0[2] += (f32)temp->unkC;
    self->unkBC->unk18 = 0;
    self->unkBC->unk19 = 0;
}

void player_updateBounds(PlayerState* self) {
    f32 sp2C[3];
    s32 temp_v0;
    s32 sp24;
    s32 sp20;

    if (player_isSelected(self) == 0) {
        return;
    }
    if (self->unkBC->unk19 != 0)
    {
        return;
    }
    temp_v0 = mapModel_getSectionStatus();
    if (temp_v0 == 1)
    {
        return;
    }
    player_getCoords(self, sp2C);
    if (temp_v0 != 2 && (ml_vec3f_within_bounds((self->unkBC->unkC), self->unkBC->unk0, sp2C) != 0))
    {
        return;
    }
    if (self->unkBC->unk18 == 0)
    {
        self->unkBC->unk18 = 1;
        if ((game_isMultiplayer() != 0) || (game_isReplayMinigame() != 0))
        {
            _gcfrontend_resetCollectedJiggies();
            return;
        }
        sp24 = 0;
        sp20 = 0;
        switch (player_getTransformation(self))
        {
        case TRANSFORM_11_CLOCKWORK:
            sp24 = 1;
            break;
        case TRANSFORM_B_KAZOOIE:
            if (bs_getSplitStatus() == SPLIT_STATE_TALON_TORPEDO)
            {
                sp20 = 1;
            }
            break;
        }
        if (sp24 != 0)
        {
            character_checkInterrupt(self->unk184, 0x1FU);
        }
        else if (sp20 != 0)
        {
            character_checkInterrupt(self->unk184, 0x88U);
        }
        else
        {
            player_restoreLastLocation(self);
        }
    }
    else
    {
        baphysics_set_type(self, BA_PHYSICS_7_FREEZE);
    }
}

void player_setBoundsEnabled(PlayerState* self, s32 arg1)
{
    self->unkBC->unk19 = (s8)(arg1 == 0);
}

void player_getBounds(PlayerState* self, f32* arg1, f32* arg2)
{
    ml_vec3f_copy(arg1, self->unkBC->unkC);
    ml_vec3f_copy(arg2, self->unkBC->unk0);
}

s32 player_getStructSize2() 
{
    return sizeof(ba_unknown_B8_s);
}

void player_draw(PlayerState* self, GraphicsBuffers* arg1)
{
    if (bs_hasControlFlags(self, 1) != 0)
    {
        player_drawModel(self, arg1);
    }
}

void player_drawFirstPersonView(PlayerState* self)
{
    if (gcbound_isCameraSelected(self->unk184) != 0)
    {
        if (func_8009AD78(self, 8) != 0)
        {
            _baeggcursor_draw(self);
        }
        if (func_8009AD78(self, 0xB) != 0)
        {
            _bsfirstp_drawIfCurrentPlayer(self);
        }
    }
}

void player_init(PlayerState* self)
{
    self->unkB8->unk8 = 1;
    func_8009AD90(self);
    _badronemem_entrypoint_3(self);
    _bastatemem_reset(self);
    player_initState(self);
    self->unkB8->unk0 = NULL;
    bakey_init(self);
    func_8009FE78(self);
    player_resetPositionInfo(self);
    _badrone_initCurrentAndPendingState(self);
    _badust_init(self);
    player_resetFallState(self);
    baflag_clearAll(self);
    player_initWaterState(self);
    bastick_reset(self);
    bainput_init(self);
    _bainvisible_reset(self);
    player_initModelPose(self);
    func_8009CBFC(self);
    bs_resetStates(self);
    player_startHealthRegenTimer(self);
    bs_resetControlFlags(self);
    player_resetEggFlags(self);
    _baeggcursor_init(self);
    _bafpctrl_init(self);
    _bapackctrl_init(self);
    _bababykaz_initState(self);
    bacamctrl_initPlayerCamera(self);
    _bacough_init(self);
    bs_initControlMode(self);
    _badeathmatch_init(self);
    _baduo_init(self);
    _baattach_reset(self);
    player_initBounds(self);
    bainterrupt_reset(self);
    baphysics_init(self);
    player_resetDamageState(self);
    bapitch_init(self);
    bs_resetClimbState(self);
    bs_resetControlPosition(self);
    baroll_reset(self);
    yaw_initStickControl(self);
    player_resetSpeeds(self);
    player_resetPartState(self);
    baeyes_resetLids(self);
    bablink_reset(self);
    player_initWaterBubbles(self);
    bastatetimerlist_init(self);
    _bahold_init(self);
    player_initCollisionState(self);
    _bamum_reset(self);
    baanim_init(self);
    player_initMapLights(self);
    player_initModel(self);
    player_initCollisionMarker(self);
    _basetup_entrypoint_4(self);
    basfx_init(self);
    player_initTint(self);
    _bashoes_init(self);
    player_initHitSpheres(self);
    _basquash_entrypoint_2(self);
    player_initStepFx(self);
    _batranslate_entrypoint_2(self);
}

void player_free(PlayerState* self)
{
    s32 var_v0;
    s32 sp30;
    f32 sp2C;
    s32 sp28;
    s32 var_a1;

    if ((player_getTransformation(self) == TRANSFORM_E_GOLDENGOLIATH) && (baflag_isTrue(self, 0x40) != 0))
    {
        player_setTransformation(self, TRANSFORM_D_MUMBO);
        character_eraseStoredData(self->unk184);
    }
    sp30 = bs_getStateType(self, bs_getCurrentState(self));
    if (player_isSelected(self) != 0)
    {
        bs_resetState();
        if ((map_isTargetLevelDifferent() != 0) || (map_hasSectionFlag(0x800) != 0))
        {
            _bashoes_setState(self, 1);
        }
        sp28 = 0;
        sp2C = 0.0f;
        if (player_isWearingSpecialShoes(self) != 0)
        {
            sp2C = bastatetimer_get(self, BA_STATE_TIMER_ID_3_TURBO_TALON);
            sp28 = 1;
        }
        else
        {
            if (bs_hasCurrentStateFlags(self, 0x40) != 0)
            {
                sp28 = 1;
            }
        }
        if (sp28 != 0)
        {
            func_8009EAD0(2);
        }
        bs_setTurboTalonTimer(sp2C);
        bs_setShoeType(_bashoes_getType(self));
        bs_setStoredTransformation(player_getTransformation(self));
        bs_setLongLegTimer(0.0f);
        switch (sp30)
        {
            case BS_STATETYPE_8_STILT:
                bs_setLongLegTimer(bastatetimer_get(self, BA_STATE_TIMER_ID_2_LONGLEG));
                break;
            case BS_STATETYPE_9_FLYING:
                if (player_getTransformation(self) == TRANSFORM_6_BEE)
                {
                    func_8009EAD0(4);
                }
                break;
            case BS_STATETYPE_12_BANSACK:
                func_8009EAD0(3);
                break;
            case BS_STATETYPE_13_BANSHACK:
                func_8009EAD0(6);
                break;
            case BS_STATETYPE_14_BANSNOOZE:
                func_8009EAD0(7);
                break;
        }
    }
    var_a1 = bs_matchesCurrentStateType(self, BS_STATETYPE_5_FIRST_PERSON)?1:0;
    var_a1 &= map_hasSectionFlag(8)?1:0;
    func_8009EB18(var_a1);
    bs_setState(self, 0x5A);
    _baattach_free(self);
    player_freeCollisionMarker(self);
    func_80091054(self);
    _bababykaz_saveTimer(self);
    bastatetimerlist_free(self);
    _baeggcursor_reset(self);
    player_resetEggSelection(self);
    player_freeModel(self);
    player_disableLights(self);
    baanim_free(self);
    player_freeGroundState(self);
    _bahold_entrypoint_2(self);
    _bamum_entrypoint_1(self);
    _basetup_entrypoint_3(self);
    basfx_free(self);
    func_800A2058(self);
    _bashoes_reset(self);
    _basquash_entrypoint_1(self);
    player_freeStepEffects(self);
    _batranslate_entrypoint_1(self);
    _bastatemem_entrypoint_2(self);
    _badronemem_entrypoint_2(self);
    _bapackctrl_reset(self);
    _baduo_entrypoint_5(self);
    func_8009E388((s32)self);
    _bafpctrl_entrypoint_7(self);
    func_80091E18(self);
    bakey_free(self);
    _bacough_reset(self);
    _badeathmatch_free(self);
    player_setControlMode(self);
    _bainvisible_free(self);
    func_8009AD88((s32)self);
    func_800A4160(self);
    self->unkB8->unk8 = 0;
}

void player_setUpdateCallback(PlayerState* self, s32* arg1, s32 arg2) {
    self->unkB8->unk0 = (void (*)(s32)) arg1;
    self->unkB8->unk4 = arg2;
}

void player_updateComponents(PlayerState* self)
{
    s32 sp24;
    s32 sp20;
    void (*temp_v1)(s32);

    sp24 = map_hasSectionFlag(8) == 0;
    sp20 = flag_getValue(FLAG2_6B5_UNK);
    if (bs_hasControlFlags(self, 0x20) != 0)
    {
        player_resetBoneOverrides(self);
        bainterrupt_updatePending(self);
        bs_updateControlInterrupt(self);
        bastatetimerlist_update(self);
        player_updatePartVisibilityTimer(self);
        bakey_update(self);
        bastick_update(self);
        bainput_update(self);
        if (func_8009AD78(self, 2) != 0)
        {
            _baduo_updateRejoin(self);
        }
        bs_stateUpdate(self);
        if ((bs_hasControlFlags(self, 2) != 0) && (func_8008E454(self) != 0))
        {
            baphysics_update(self);
        }
        if (func_8009AD78(self, 6) != 0)
        {
            _batranslate_updatePosition(self);
        }
        player_applyPendingDisplacement(self);
        if (sp24 != 0) {
            player_updateFallState(self);
        }
        player_updateCollision(self);
        if (bs_hasControlFlags(self, 2) != 0)
        {
            bapitch_update(self);
            baroll_update(self);
            yaw_updateByStickMode(self);
        }
        if (sp20 != 0)
        {
            player_updateWaterBubbles(self);
        }
        if (bs_hasControlFlags(self, 0x10) != 0)
        {
            baanim_update(self);
        }
        player_updateTint(self);
        if (sp24 != 0) {
            bs_updateClimbState(self);
        }
		//Is Idle?
        if (func_8009AD78(self, 4) != 0)
        {
            bablink_update(self);
        }
        if (sp24 != 0) {
            baeyes_update(self);
        }
        if (func_8009AD78(self, 3) != 0)
        {
            _badust_update(self);
        }
        player_resetFrameDisplacement(self);
        player_checkCollisions(self);
        if (func_8009AD78(self, 0xE) != 0)
        {
            _bahold_update(self);
        }
        player_updateWaterState(self);
        player_updateDamageTimer(self);
        player_updateMovementEnvironment(self);
        bacamctrl_update(self);
        if (self->deathmatch == NULL)
        {
            player_updateEggSelectionInput(self);
        }
        else {
            _badeathmatch_update(self);
        }
        if (func_8009AD78(self, 9) != 0)
        {
            _bacough_update(self);
        }
        if (func_8009AD78(self, 8) != 0)
        {
            _baeggcursor_update(self);
        }
        if (func_8009AD78(self, 0xC) != 0)
        {
            _bainvisible_update(self);
        }
        if (func_8009AD78(self, 5) != 0)
        {
            _bamum_update(self);
        }
        if (func_8009AD78(self, 7) != 0)
        {
            _bafpctrl_update(self);
        }
        if (func_8009AD78(self, 0xA) != 0)
        {
            _basquash_update(self);
        }
        if (func_8009AD78(self, 0xD) != 0)
        {
            _bashoes_updateState(self);
        }
        player_updateModel(self);
        player_resetLightUpdate(self);
        if ((cheat_isActive(CHEAT_4_HONEYBACK) != 0) && (player_isSelected(self) != 0) && (bs_isUncontrolled(self) == 0))
        {
            player_updateHealthRegen(self);
        }
        bs_updateControlMode(self);
        if (self->unkB8->unk0 != NULL)
        {
            self->unkB8->unk0(self->unkB8->unk4);
            self->unkB8->unk0 = NULL;
        }
        player_updateBounds(self);
    }
}

void player_defragComponents(PlayerState* self)
{
    if (self->unkB8->unk8 != 0)
    {
        baanim_defrag(self);
        player_defragRefPoints(self);
        player_defragGroundState(self);
        player_defragStepFx(self);
        bakey_defrag(self);
        player_defragLights(self);
    }
}