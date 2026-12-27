#include "ba/setup.h"

Prop* basetup_findCharacterProp(s32);

extern u8 D_8012762C;


s32 basetup_getStructSize() 
{
    return 0x4;
}

void basetup_initWaterState(PlayerState* self)
{
    MapId sp1C;
    s32 sp18;

    sp1C = map_getCurrent();
    sp18 = map_getReturnMap();
    if ((func_800DB9B0() == 0) && (((sp1C == MAP_13A_CCL_CENTRAL_CAVERN) && (sp18 == 0xE)) || ((sp1C == MAP_136_CCL_CLOUD_CUCKOOLAND) && (sp18 == 0x1B))) && (flag_getValue(FLAG_327_UNK) != 0))
    {
        player_initWaterState(self);
    }
}

void basetup_updateShoes(PlayerState* self)
{
    s32 sp1C;
    TransformationId temp_v0;
    sp1C = _bashoes_getType(self);
    if (player_getMovementMode(self) != 0)
    {
        switch (player_getTransformation(self))
        {
            case TRANSFORM_1_BK:
                if ((sp1C == 2) || (sp1C == 3) || (sp1C == 4) || (sp1C == 5))
                {
                    _bashoes_setState(self, 1);
                    return;
                }
                break;
            case TRANSFORM_B_KAZOOIE:
                if ((sp1C == 3) || (sp1C == 4) || (sp1C == 5))
                {
                    _bashoes_setState(self, 2);
                }
                break;
        }
    }
}
void basetup_snapPositionDown(f32* arg0)
{
    f32 sp24[3];
    f32 sp18[3];

    ml_vec3f_copy(sp18, arg0);
    arg0[1] -= 1000.0f;
    collision_findLineHit(sp18, arg0, sp24, 0x420025);
}

void basetup_checkTrexExit(PlayerState* arg0, f32* arg1, f32* arg2)
{
    TransformationId currentTransform;
    MapId currentMap;
    s32 sp1C;

    currentTransform = player_getTransformation(arg0);
    currentMap = map_getCurrent();
    sp1C = map_getReturnMap();
    if ((func_800DB9B0() == 0) && (((currentMap == MAP_112_TDL_TERRYDACTYLAND) && (sp1C == 0xF)) || ((currentMap == MAP_116_TDL_INSIDE_MOUNTAIN) && (sp1C == 2))) && (currentTransform == TRANSFORM_12_TREXSMALL))
    {
        basetup_snapPositionDown(arg1);
        basetup_snapPositionDown(arg2);
    }
}

void basetup_setFirstPersonState(s32 arg0, s32 arg1)
{
    PlayerState* temp_v0;
    s32 pad[1];
    s32 sp24;
    BanjoStateId nextState;
    s32 temp_v0_2;

    temp_v0 = character_getPlayerState(arg1);
    nextState = _badata_entrypoint_35(temp_v0);
    sp24 = map_hasSectionFlag(8);
    temp_v0_2 = bs_getStoredTransformation();
    switch (temp_v0_2)
    {
        case 1:
            if ((sp24 != 0) && (ability_getValue(ABILITY_15_BREEGULL_BLASTER)))
            {
                nextState = BS_STATE_C8_FP_ENTER_SLOW;
            }
            break;
        case 9:
            if (sp24 != 0)
            {
                nextState = BS_STATE_CB_FP_ENTER_FAST;
                break;
            }
            nextState = BS_STATE_C9_PUTTING_AWAY_FP_KAZOOIE;
            break;
    }
    player_setFirstPersonActive(temp_v0, 0);
    bs_setState(temp_v0, nextState);
}

void basetup_initCharacterState(PlayerState* self)
{
    bastatetimer_set(self, BA_STATE_TIMER_ID_2_LONGLEG, bs_getLongLegTimer());
    bastatetimer_set(self, BA_STATE_TIMER_ID_3_TURBO_TALON, bs_getTurboTalonTimer());
    if (bs_getStoredRidePropId() != 0)
    {
        bs_setState(self, _badata_getRideState(self));
    }
    else if (bs_getMumboCastState() != 0)
    {
        bs_setState(self, BS_STATE_11E);
    }
    else
    {
        basetup_initWaterState(self);
        bs_setState(self, _badata_entrypoint_35(self));
    }
    basetup_updateShoes(self);
}

void basetup_updateCharacter(PlayerState* self)
{
    s32 sp34;
    s32 sp30;
    TransformationId currentTransform;
    s32 pad;
    TransformationId currentTransform2;
    BanjoStateId currentState;
    s32 stateInvalid;
    s32 var_v0;

    sp34 = bs_getSplitStatus() == SPLIT_STATE_TALON_TORPEDO;
    sp30 = player_isSelected(self);
    currentTransform = player_getTransformation(self);
    currentState = bs_getCurrentState(self);
    stateInvalid = currentState == BS_STATE_0_INVALID;
    if (sp30 != 0)
    {
        if (stateInvalid)
        {
            basetup_initCharacterState(self);
        }
    }
    else if (stateInvalid)
    {
        basetup_initCharacterState(self);
    }
    if (sp30 == 0)
    {
        currentTransform2 = player_getTransformation(self);
        if (character_includedInTransformMask(character_getActiveIndex(), ALLOW_CLOCKWORK) != 0)
        {
            if ((player_isSplitUp(self) != 0) && (currentTransform2 == TRANSFORM_A_BANJO))
            {
                player_setControlState(self, 2);
            }
            else
            {
                bs_setState(self, _badrone_entrypoint_29(self));
            }
        }
        else if (sp34 != 0)
        {
            bs_setState(self, 0xED);
        }
        else
        {
            player_setControlState(self, 2);
        }
        if (character_hasStoredTransform(currentTransform2) != 0)
        {
            character_restoreStoredCamera(self->unk184, currentTransform2);
        }
    }
    else
    {
        var_v0 = 0;
        switch (currentTransform)
        {
        case TRANSFORM_B_KAZOOIE:
            if (sp34 == 0)
            {
                break;
            }
            var_v0 = 1;
            break;
        case TRANSFORM_E_GOLDENGOLIATH:
        case TRANSFORM_11_CLOCKWORK:
            var_v0 = 1;
            break;
        }
        if (var_v0)
        {
            character_switchSelectedTo(self->unk184);
        }
    }
}

s32 basetup_checkSpawn(PlayerState* self)
{
    f32 sp2C[3];

    if ((func_800DB9B0() != 0) || (_glcutDll_isTransitionActive() != 0))
    {
        basetup_updateCharacter(self);
        return 1;
    }
    if (player_isSelected(self) == 0)
    {
        basetup_updateCharacter(self);
        if ((func_800F99FC() == 0) && (character_isSwapInProgress() == 0) && (func_800F8B7C() != 0) && (player_isSplitUp(self) != 0))
        {
            _plcamera_setPendingYaw(self->unk184, character_getSoloSpawnYaw());
        }
        return 1;
    }
    if (func_800F99FC() != 0)
    {
        if (player_getTransformation(self) == TRANSFORM_A_BANJO)
        {
            basetup_initCharacterState(self);
        }
        return 1;
    }
    if (character_isSwapInProgress() != 0) {
        basetup_updateCharacter(self);
        return 1;
    }
    if ((func_800F8B7C() != 0) && (player_isSplitUp(self) != 0))
    {
        bs_getSoloSpawnPos(player_getTransformation(self), &sp2C);
        player_resetToPosition(self, &sp2C);
        yaw_setIdeal(self, character_getSoloSpawnYaw());
        yaw_applyIdeal(self);
        _plcamera_setPendingYaw(self->unk184, character_getSoloSpawnYaw());
        basetup_updateCharacter(self);
        return 1;
    }
    if (bs_getStoredRidePropId() != 0)
    {
        basetup_updateCharacter(self);
        return 1;
    }
    return 0;
}

s32 basetup_findSpawnMarker(s32 arg0)
{
    return _gccubesearch_findByActorIdNearPosition(_gemarkersDll_mapMarkerId(arg0), 0);
}

s32 game_isDemoActive();
Prop *basetup_findCharacterProp(s32 arg0) {
    enum props_e var_a2;
    enum props_e sp1C;

    sp1C = 0x52;
    var_a2 = 0x52;
    if (game_isDemoActive() != 0) {
        return NULL;
    }
    if ((arg0 > 0) && (arg0 < 0x29)) {
        var_a2 = arg0 + 0x52;
    }
    return _gccubesearch_findByActorIdNearPosition(var_a2, 0);
}

TransformationId basetup_getTransformation(s32 arg0)
{
    MapId temp_v0_2;
    TransformationId temp_v0;

    temp_v0 = bs_getStoredTransformation();
    if (temp_v0 != TRANSFORM_1_BK)
    {
        if ((temp_v0 == TRANSFORM_9_FIRSTPERSON) && (map_getCurrent() == MAP_116_TDL_INSIDE_MOUNTAIN))
        {
            temp_v0 = TRANSFORM_1_BK;
            func_8009EB18(0);
        }
    }
    else if (map_hasSectionFlag(8) != 0 && ability_getValue(ABILITY_15_BREEGULL_BLASTER))
    {
        temp_v0 = TRANSFORM_9_FIRSTPERSON;
    }
    if (map_hasSectionFlag(0x40) != 0)
    {
        switch (map_getCurrent())
        {
            case MAP_182_MP_SUBMARINE:
                temp_v0 = TRANSFORM_C_SUB;
                break;
            case MAP_188_MP_BEE_HIVE:
                temp_v0 = TRANSFORM_6_BEE;
                break;
            default:
                temp_v0 = TRANSFORM_9_FIRSTPERSON;
                break;
        }
        bs_setStoredTransformation(temp_v0);
    }
    return temp_v0;
}

void basetup_initPlayer(PlayerState* self)
{
    s32 sp64;
    Prop* sp60;
    s32 sp5C;
    f32 sp50[3];
    f32 sp4C;
    f32 sp40[3];
    TransformationId sp3C;
    s32 pad;
    f32 sp2C[3];
    f32 sp28;

    if ((player_getTransformation(self) == 4) || (_gclevel_hasLevelFlag(1) != 0))
    {
        player_setUpdateFlag(self, 0);
        return;
    }
    if (basetup_checkSpawn(self) == 0)
    {
        sp5C = map_getReturnMap();
        sp64 = basetup_findSpawnMarker(sp5C);
        if (sp64 != 0)
        {
            sp60 = basetup_findCharacterProp(sp5C);
        }
        else
        {
            if (_sudeathmatch_findSpawn(self->unk184, &sp50, &sp40) != 0)
            {
                sp4C = sp40[1];
            }
            else if (sp64 == 0)
            {
                player_setUpdateFlag(self, 0);
                return;
            }
            sp60 = NULL;
        }
        sp3C = basetup_getTransformation((s32)self);
        if (sp3C == TRANSFORM_9_FIRSTPERSON)
        {
            _bashoes_setState(self, 1);
            bs_setTurboTalonTimer(0.0f);
            if ((sp60 != NULL) && (func_8009E994() == 0))
            {
                sp3C = bs_getStoredTransformation();
            }
            else
            {
                player_setFirstPersonActive(self, D_8012762C == 0x1B ? 1 : 0);
            }
        }
        player_setTransformation(self, sp3C);
        player_updateTransformationModel(self);
        player_setUpdateFlag(self, 0);
        if (sp64 != 0)
        {
            _nodeprop_getPosition((Prop*)sp64, &sp50);
            sp4C = (f32)_gspropctrl_entrypoint_12(sp64);
        }
        player_setUpdateFlag(self, 1);
        *self->unk100 = -1;
        if (func_8009EA4C() == 2)
        {
            if (map_hasSectionFlag(8) != 0 && ability_getValue(ABILITY_15_BREEGULL_BLASTER))
            {
                func_8009EAD0(1);
            }
            else
            {
                sp4C += 180.0f;
            }
        }
        yaw_setIdeal(self, sp4C);
        yaw_applyIdeal(self);
        if (sp60 != NULL)
        {
            sp28 = 1.0f;
            if (map_hasSectionFlag(4) != 0)
            {
                sp28 = (f32)_gspropctrl_entrypoint_13(sp60) * 0.1f;
            }
            _nodeprop_getPosition(sp60, &sp2C);
            basetup_checkTrexExit(self, &sp2C, &sp50);
            player_resetToPosition(self, &sp2C);
            basetup_initCharacterState(self);
            character_resetDrone(self->unk184);
            character_setDroneCallback(self->unk184, &_basetup_setFirstPersonState, self->unk184);
            character_droneToPositionInTime(self->unk184, &sp50, sp28);
            return;
        }
        player_resetToPosition(self, &sp50);
        basetup_initCharacterState(self);
    }
}

void basetup_entrypoint_3(s32 arg0) {}

void basetup_entrypoint_4(s32 arg0) {}
