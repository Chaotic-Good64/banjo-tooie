#include "ba/duo.h"

void baduo_setState(PlayerState*, s32);
void baduo_setCanSplit(PlayerState*, s32);
void baduo_setCanSwap(PlayerState*, s32);
void baduo_setRespawn(PlayerState*, s32);
void baduo_transferHealth(PlayerState*, PlayerState*);

s32 baduo_getStructSize() 
{
    return sizeof(BaDuo);
}

void baduo_copyCameraState(PlayerState* self, PlayerState* arg1)
{
    camera_copyState(bacamctrl_getBoundCamera(arg1), bacamctrl_getBoundCamera(self));
}
s32 baduo_getState(PlayerState* self) {
    return self->duo->unk0;
}

s32 duo_getOtherCharacter(PlayerState* self)
{
    switch (player_getTransformation(self))
    {
        case TRANSFORM_A_BANJO:
            return _character_findCharOfTransform(TRANSFORM_B_KAZOOIE);
        case TRANSFORM_B_KAZOOIE:
            return _character_findCharOfTransform(TRANSFORM_A_BANJO);
        default:
            return 0;
    }
}

s32 baduo_isSplitAllowed(PlayerState* self)
{
    return self->duo->unk1;
}

s32 baduo_isSwapAllowed(PlayerState* arg0) {
    return arg0->duo->unk2;
}

void baduo_entrypoint_5(PlayerState* self)
{
}

void baduo_init(PlayerState* self)
{
    TransformationId temp_v0;

    self->duo->unk1 = 0;
    baduo_setCanSwap(self, 0);
    self->duo->unk4 = 0;
    ml_vec3f_clear(self->duo->unk8);
    self->duo->unk0 = 0;
    temp_v0 = player_getTransformation(self);
    if ((temp_v0 == TRANSFORM_A_BANJO) || (temp_v0 == TRANSFORM_B_KAZOOIE))
    {
        if (bs_getSplitStatus() == SPLIT_STATE_SPLIT)
        {
            baduo_setState(self, 3);
            return;
        }
        baduo_setState(self, 1);
        return;
    }
    baduo_setState(self, 1);
}

void baduo_setState(PlayerState* self, s32 arg1)
{
    self->duo->unk0 = (u8)arg1;
    switch (self->duo->unk0)
    {
    case 1:
        baduo_setCanSwap(self, 0);
        func_8009ADF0(self, 2, 0);
        return;
    case 2:
        baduo_setCanSplit(self, 0);
        baduo_setCanSwap(self, 1);
        return;
    case 3:
        if (player_isSelected(self) != 0)
        {
            func_800A38F0(self, 1, 1);
        }
        else
        {
            func_800A38F0(self, 0, 1);
        }
        func_8009ADF0(self, 2, 1);
        return;
    case 4:
        _bashoes_setState(self, 1);
        character_setControlState(character_getActiveIndex(), 2);
        return;
    }
}

void baduo_setSoloSpawnPosition(PlayerState* self, f32* arg1)
{
    ml_vec3f_copy(self->duo->unk8, arg1);
}

void baduo_setSoloSpawnYaw(PlayerState* self, f32 arg1)
{
    self->duo->unk4 = arg1;
}

void baduo_setCanSplit(PlayerState* self, s32 arg1) {
    self->duo->unk1 = arg1;
}

void baduo_setCanSwap(PlayerState* self, s32 arg1)
{
    self->duo->unk2 = arg1;
}

void baduo_swapCharacters(PlayerState* self)
{
    if (player_isWearingSpecialShoes(self))
    {
        _bashoes_setState(self, 2);
    }
    character_startSwap();
}

void baduo_updateRejoin(PlayerState* self)
{
    u32 activeIndex;
    s32 pad;
    f32 sp4C;
    f32 sp40[3];
    f32 sp34[3];
    s32 sp30;
    activeIndex = character_getActiveIndex();
    switch (self->duo->unk0)
    {
    case 3:
        if ((player_getTransformation(self) == TRANSFORM_A_BANJO) && (player_shouldRejoin(self) != 0))
        {
            baduo_setState(self, 4);
            return;
        }
        return;
    case 4:
        if (character_getControlState(activeIndex) == 2)
        {
            sp30 = duo_getOtherCharacter(self);
            if (activeIndex == self->unk184)
            {
                character_eraseStoredData(_character_findCharOfTransform(TRANSFORM_B_KAZOOIE));
            }
            else
            {
                character_eraseStoredData(self->unk184);
            }
            if (activeIndex == self->unk184)
            {
                character_setControlState((s32)activeIndex, 0);
            }
            else
            {
                character_setControlState((s32)activeIndex, 0);
                character_setControlState(self->unk184, 0);
            }
            _bapackctrl_setMode(self, 1);
            bs_setSplitStatus(SPLIT_STATE_NOTSPLIT);
            character_setSelected((u32)self->unk184);
            transformation_transferHealth(player_getTransformation(self), TRANSFORM_1_BK);
            player_setTransformation(self, TRANSFORM_1_BK);
            func_800F8268(self->unk184, 0, 1);
            if (activeIndex != self->unk184)
            {
                baduo_copyCameraState(character_getPlayerState(sp30), character_getPlayerState(self->unk184));
            }
            sp4C = yaw_get(self);
            character_getCoords(sp30, sp34);
            player_getCoords(self, sp40);
            character_remove(sp30);
            func_800A38F0(self, 1, 1);
            gcbound_selectViewport(self->unk184);
            baduo_setState(self, 1);
            if (mlAbsF(ml_getYawErrorToPosition(sp40, sp34, sp4C)) > 90.0f)
            {
                bs_setState(self, 0x69);
            }
            else
            {
                bs_setState(self, 0x6A);
            }
            event_sendToActorsOfType(PROP_158_SWAP_CLOUD, 0x17, 0);
        }
        break;
    }
}

void baduo_spawnClockwork(PlayerState* self, f32* arg1)
{
    s32 sp24;
    PlayerState* temp_v0_2;

    sp24 = character_createNew(self->unk184);
    temp_v0_2 = character_getPlayerState(sp24);
    player_resetToPosition(temp_v0_2, arg1);
    player_setTransformation(temp_v0_2, TRANSFORM_11_CLOCKWORK);
    player_updateTransformationModel(temp_v0_2);
    baduo_copyCameraState(self, temp_v0_2);
    _bababykaz_startClockworkMusic(temp_v0_2);
    bs_setState(temp_v0_2, 0x139);
    yaw_set(temp_v0_2, yaw_get(self));
    yaw_setIdeal(temp_v0_2, yaw_getIdeal(self));
    _bababykaz_setPlayerIndex(temp_v0_2, self->unk184);
    _bsfirstp_linkPartners(self, temp_v0_2);
    gcbound_selectViewport(sp24);
    func_800A38F0(self, 0, 1);
}

void baduo_startClockwork(PlayerState* self, f32* arg1)
{
    s32 sp4C;
    PlayerState* temp_s2;
    PlayerState* temp_v0_2;
    s32 var_s0;
    f32 sp34[3];


    sp4C = character_createNew(self->unk184);
    temp_v0_2 = character_getPlayerState(sp4C);
    player_resetToPosition(temp_v0_2, arg1);
    player_setTransformation(temp_v0_2, TRANSFORM_11_CLOCKWORK);
    player_updateTransformationModel(temp_v0_2);
    _bababykaz_startClockworkMusic(temp_v0_2);
    baduo_copyCameraState(self, temp_v0_2);
    temp_s2 = bacamctrl_getPlayerCamera(temp_v0_2);
    player_getCoords_Dupe(self, sp34);
    if (ml_vec3f_distance_sq(arg1, sp34) > 1000000.0f)
    {
        for (var_s0 = 0; var_s0 < 0x3C; var_s0++)
        {
            bacamera_update(temp_s2);
        }
    }
    bs_setState(temp_v0_2, 0x136);
    character_switchSelectedTo(sp4C);
    func_800A38F0(self, 0, 1);
    bs_multiCharCreate(self->unk184);
    bs_setState(self, _badrone_entrypoint_29(self));
    _sudialog_showProgressDialog(0xE8, 0xC);
    baduo_setRespawn(temp_v0_2, 0x11);
    baduo_transferHealth(self, temp_v0_2);
    character_setLastSelected(temp_v0_2->unk184, TRANSFORM_11_CLOCKWORK);
}

void baduo_splitCharacters(PlayerState* self)
{
    s32 sp24;
    PlayerState* temp_s0;

    sp24 = character_createNew(self->unk184);
    temp_s0 = character_getPlayerState(sp24);
    yaw_setIdeal(self, yaw_get(self));
    yaw_setIdeal(temp_s0, yaw_get(self));
    yaw_applyIdeal(temp_s0);
    bs_setState(temp_s0, 0xBA);
    baduo_copyCameraState(self, temp_s0);
    baduo_setState(temp_s0, 2);
    baduo_setState(self, 2);
    bs_setSplitStatus(SPLIT_STATE_SPLIT);
    bs_setSoloSpawnPos(TRANSFORM_A_BANJO, self->duo->unk8);
    character_setSoloSpawnYaw(self->duo->unk4);
    transformation_transferHealth(TRANSFORM_1_BK, TRANSFORM_A_BANJO);
    transformation_transferHealth(TRANSFORM_1_BK, TRANSFORM_B_KAZOOIE);
    bs_multiCharCreate(sp24);
    character_switchSelectedTo(self->unk184);
    event_sendToActorsOfType(PROP_158_SWAP_CLOUD, 0x16, 0);
}

void baduo_spawnAtPosition(PlayerState* self, f32* arg1)
{
    s32 pad;
    PlayerState* sp28;
    f32 sp1C[3];

    player_getCoords(self, sp1C);
    sp28 = character_getPlayerState(character_createNew(self->unk184));
    player_resetToPosition(sp28, arg1);
    bs_setState(sp28, BS_STATE_1_IDLE);
    player_setControlStateWithPosition(sp28, 2, sp1C);
}

void baduo_spawnMumbo(PlayerState* self, f32* arg1)
{
    s32 sp24;
    PlayerState* temp_v0_2;

    sp24 = character_createNew(self->unk184);
    temp_v0_2 = character_getPlayerState(sp24);
    player_resetToPosition(temp_v0_2, arg1);
    player_setTransformation(temp_v0_2, TRANSFORM_D_MUMBO);
    player_updateTransformationModel(temp_v0_2);
    bs_setState(temp_v0_2, BS_STATE_E5);
    baduo_copyCameraState(self, temp_v0_2);
    func_800A38F0(self, 0, 1);
    character_switchSelectedTo(sp24);
    bs_multiCharCreate(self->unk184);
    player_setControlStateWithPosition(self, 2, arg1);
    yaw_setIdeal(temp_v0_2, 0.0f);
    yaw_applyIdeal(temp_v0_2);
    baduo_setRespawn(temp_v0_2, 0xD);
    baduo_transferHealth(self, temp_v0_2);
    basfx_playWorldSound(self, 0x5A2, 0.9f, 0x6D60);
}

void baduo_removeMumbo(PlayerState* self)
{
    s32 sp24;

    sp24 = _character_findCharOfTransform(TRANSFORM_D_MUMBO);
    player_setControlState(self, 0);
    func_800A38F0(self, 1, 1);
    character_eraseStoredData(self->unk184);
    baduo_copyCameraState(character_getPlayerState(sp24), self);
    character_switchSelectedTo(self->unk184);
    baduo_transferHealth(character_getPlayerState(sp24), self);
    character_remove(sp24);
    baduo_setRespawn(self, 1);
    basfx_playWorldSound(self, 0x5A4, 0.9f, 0x6D60);
}

void baduo_spawnGoldenGoliath(PlayerState* self, f32* arg1, f32 arg2)
{
    s32 temp_v0;
    PlayerState* temp_v0_2;

    temp_v0 = character_createNew(self->unk184);
    temp_v0_2 = character_getPlayerState(temp_v0);
    player_resetToPosition(temp_v0_2, arg1);
    baduo_copyCameraState(self, temp_v0_2);
    player_setTransformation(temp_v0_2, TRANSFORM_E_GOLDENGOLIATH);
    player_updateTransformationModel(temp_v0_2);
    yaw_setIdeal(temp_v0_2, arg2);
    yaw_applyIdeal(temp_v0_2);
    _bsstatue_initGoliathMeter(self);
    bs_setState(temp_v0_2, 0xF9);
    character_switchSelectedTo(temp_v0);
    bs_multiCharCreate(self->unk184);
    player_setControlStateWithPosition(self, 2, arg1);
    func_800A38F0(self, 0, 1);
    _sudialog_showProgressDialog(0x50, 0xE);
    baduo_setRespawn(temp_v0_2, 0xE);
    baduo_transferHealth(self, temp_v0_2);
}

void baduo_startTalonTorpedo(PlayerState* self)
{
    s32 sp34;
    PlayerState* currentState;
    f32 sp24[3];

    bs_setSplitStatus(SPLIT_STATE_TALON_TORPEDO);
    sp34 = character_createNew(self->unk184);
    currentState = character_getPlayerState(sp34);
    player_getCoords(self, sp24);
    player_resetToPosition(currentState, sp24);
    player_setTransformation(self, TRANSFORM_A_BANJO);
    player_setTransformation(currentState, TRANSFORM_B_KAZOOIE);
    player_updateTransformationModel(currentState);
    yaw_setIdeal(self, yaw_get(self));
    yaw_setIdeal(currentState, yaw_get(self));
    yaw_applyIdeal(currentState);
    character_setSelected((u32)sp34);
    bs_setState(currentState, 0x153);
    gcbound_selectViewport(sp34);
    baduo_copyCameraState(self, currentState);
    bs_multiCharCreate(self->unk184);
    func_800A38F0(self, 0, 1);
    transformation_setTransitionActive(1);
    player_setHealthHudHidden(1);
    func_800A1694();
    _bakaztorpedo_setTimer(currentState);
}

void baduo_setRespawn(PlayerState* self, s32 arg1)
{
    _surestart_setRespawn(arg1);
    player_requestHealthHudSwitch(arg1);
}

void baduo_transferHealth(PlayerState* self, PlayerState* arg1)
{
    transformation_transferHealth(player_getTransformation(self), player_getTransformation(arg1));
}
