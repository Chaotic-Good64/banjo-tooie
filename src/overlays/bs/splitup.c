#include "bs/splitup.h"

extern s32 D_80800700_bssplitup[];
extern s32 D_80800710_bssplitup[];
extern s32 D_80800720_bssplitup[];
extern s32 D_80800730_bssplitup[];
extern s32 D_80800740_bssplitup[];


void _sudialog_showProgressDialog(s32, s32);



void bssplitup_startBanjoTransform(PlayerState* arg0) {
    player_setTransformation(arg0, TRANSFORM_A_BANJO);
    _bapackctrl_setMode(arg0, 3);
    baanim_playForDuration_onceSmooth(arg0, 0xA2, 2.2f);
    player_setUpdateTypes(arg0, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_velocity(arg0, NULL);
    baphysics_set_velocity(arg0, NULL);
}

void bssplitup_updateBanjoTransform(PlayerState* arg0) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (baanim_isStopped(arg0) != 0) {
        nextState = BS_STATE_1_IDLE;
        if (character_getActiveIndex() != arg0->unk184) {
            player_setControlState(arg0, 2);
        }
    }
    bs_setState(arg0, nextState);
}

void bssplitup_startSplitTransform(PlayerState* arg0) {
    _baduo_setState(arg0, 3);
    if (bs_getNextState(arg0) != 0x5A) {
        _sudialog_showProgressDialog(0x4F5, 0xC);
    }
}

s32 bssplitup_stateB9_getScript(s32 arg0) {
    return D_80800700_bssplitup[arg0];
}

void bssplitup_setSplitPhase(PlayerState* arg0, s32 arg1)
{
    f32 sp3C[3];
    s32 pad;
    Actor* sp34;

    arg0->unk15C.word = arg1;
    switch (arg1)
    {
    case 1:
        baanim_playForDuration_onceSmooth(arg0, 0xA3, 2.2f);
        player_setUpdateTypes(arg0, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
        baphysics_set_target_velocity(arg0, NULL);
        baphysics_set_velocity(arg0, NULL);
        basfx_playWithVolume(arg0, 0x4592, 1.0f, 0x6D60);
        return;
    case 2:
        player_getCoords(arg0, sp3C);
        _subaddiefind_findActorsNearPosition(PROP_156_SWAP_PAD_BANJO, &sp34, 2, sp3C, 800.0f, ml_vec3f_distance_sq);
        ml_vec3f_copy(sp3C, sp34->position);
        _bamovegoto_init(arg0);
        _bamovegoto_setTargetPosition(arg0, sp3C);
        _bamovegoto_setDuration(arg0, (0.51f - baanim_getTimer(arg0)) * 2.2f);
        _bamovegoto_startMovement(arg0);
        bs_setSoloSpawnPos(TRANSFORM_B_KAZOOIE, sp3C);
        return;
    case 3:
        baphysics_set_type(arg0, BA_PHYSICS_2_NORMAL);
        return;
    }
}

void bssplitup_startKazooieTransform(PlayerState* arg0) {
    player_setTransformation(arg0, TRANSFORM_B_KAZOOIE);
    func_800A38F0(arg0, 0, 0);
    player_updateTransformationModel(arg0);
    bastick_func_8009F258(arg0);
    arg0->unk15C.object = NULL;
    bssplitup_setSplitPhase(arg0, 1);
}

void bssplitup_updateKazooieTransform(PlayerState* arg0)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    switch (arg0->unk15C.word)
    {
    case 3:
        break;
    case 1:
        if (baanim_isAt(arg0, 0.05f) != 0) {
            bssplitup_setSplitPhase(arg0, 2);
        }
        break;
    case 2:
        if (baanim_isAt(arg0, 0.51f) != 0) {
            bssplitup_setSplitPhase(arg0, 3);
        }
        break;
    }
    if (baanim_isStopped(arg0) != 0) {
        nextState = BS_STATE_BB;
        if (character_getActiveIndex() != arg0->unk184) {
            player_setControlState(arg0, 2);
        }
    }
    bs_setState(arg0, nextState);
}

void bssplitup_spawnSplitCharacter(PlayerState* arg0) {
    _baduo_setState(arg0, 3);
    bs_multiCharCreate(arg0->unk184);
}

s32 bssplitup_stateBA_getScript(s32 arg0) {
    return D_80800710_bssplitup[arg0];
}

void bssplitup_startIdle(PlayerState* arg0) {
    baanim_playForDuration_loopSmooth(arg0, 0x6F, 5.5f);
    player_setUpdateTypes(arg0, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_velocity(arg0, NULL);
    baphysics_set_velocity(arg0, NULL);
    _batimer_set(arg0, 0, 0.1f);
}
void bssplitup_updateIdle(PlayerState* arg0)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_batimer_decrement(arg0, 0) != 0)
    {
        _baduo_splitCharacters(arg0);
        nextState = 0xB9;
    }
    bs_setState(arg0, nextState);
}

void bssplitup_entrypoint_10(PlayerState* arg0) {}

s32 bssplitup_entrypoint_11(s32 arg0)
{
    return D_80800720_bssplitup[arg0];
}

void bssplitup_startBackwardDash(PlayerState* arg0)
{
    baanim_playForDuration_once(arg0, 0x296, 0.8f);
    player_setUpdateTypes(arg0, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_velocity(arg0, NULL);
    baphysics_set_horizontal_velocity(arg0, ml_normalizeAngle_f(yaw_get(arg0) + 180.0f), 800.0f);
    func_800A0CF4(arg0, 1);
    basfx_playWithVolume(arg0, 0x3EA, 1.0f, 0x6D60);
}

void bssplitup_updateBackwardDash(PlayerState* arg0)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (baanim_isStopped(arg0) != 0)
    {
        nextState = BS_STATE_1_IDLE;
    }
    bs_setState(arg0, nextState);
}

void bssplitup_state6A_end(PlayerState* arg0)
{
    func_800A0CF4(arg0,0);
}

s32 bssplitup_state6A_getScript(s32 arg0)
{
    return D_80800730_bssplitup[arg0];
}

void bssplitup_startForwardDash(PlayerState* arg0)
{
    baanim_playForDuration_once(arg0, 0x292, 0.8f);
    player_setUpdateTypes(arg0, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_velocity(arg0, NULL);
    baphysics_set_horizontal_velocity(arg0, yaw_get(arg0), 800.0f);
    func_800A0CF4(arg0, 1);
    basfx_playWithVolume(arg0, 0x3EA, 1.0f, 0x6D60);
}

void bssplitup_updateForwardDash(PlayerState* arg0)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (baanim_isStopped(arg0) != 0) {
        nextState = BS_STATE_1_IDLE;
    }
    bs_setState(arg0, nextState);
}

void bssplitup_state69_end(PlayerState* arg0)
{
    func_800A0CF4(arg0,0);
}

s32 bssplitup_state69_getScript(s32 arg0)
{
    return D_80800740_bssplitup[arg0];
}