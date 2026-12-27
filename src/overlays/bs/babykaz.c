#include "bs/babykaz.h"

extern u8 D_8012762C;

f32 bastick_getZonePosition();
f32 ml_mapNormal_f(f32, f32, f32);
s32 event_sendToNearbyCubes(f32*, s32, s32);
void character_markForRemoval(s32);
void bapitch_setIdeal(PlayerState *, f32);
void baroll_setIdeal(PlayerState *self, f32 arg1);

void bsbabykaz_resetRotation(PlayerState* self);
void bsbabykaz_updateRotation(PlayerState* self);
s32 bsbabykaz_updateSelection(PlayerState* self);
void bsbabykaz_updateMoveSpeed(PlayerState* self);
s32 bsbabykaz_selectNextState(PlayerState* self, s32 arg1);
void bsbabykaz_returnToKazooie(PlayerState* self);
void bsbabykaz_restorePlayer(PlayerState* self);
void bsbabykaz_configurePlayer(PlayerState* self);
void bsbabykaz_update(PlayerState* self);
void bsbabykaz_setTimerState(PlayerState* self, s32 arg1);


void bsbabykaz_state132_end(PlayerState* self);
void bsbabykaz_state132_init(PlayerState* self);
void bsbabykaz_state132_update(PlayerState* self);
void bsbabykaz_handleInterrupt(PlayerState* self);
void bsbabykaz_state138_end(PlayerState* self);
void bsbabykaz_state138_init(PlayerState* self);
void bsbabykaz_state138_update(PlayerState* self);
void bsbabykaz_state133_end(PlayerState* self);
void bsbabykaz_state133_init(PlayerState* self);
void bsbabykaz_state133_update(PlayerState* self);
void bsbabykaz_state134_end(PlayerState* self);
void bsbabykaz_state134_init(PlayerState* self);
void bsbabykaz_state134_update(PlayerState* self);
void bsbabykaz_state137_end(PlayerState* self);
void bsbabykaz_state137_init(PlayerState* self);
void bsbabykaz_state137_update(PlayerState* self);
void bsbabykaz_state135_end(PlayerState* self);
void bsbabykaz_state135_init(PlayerState* self);
void bsbabykaz_state135_update(PlayerState* self);
void bsbabykaz_state136_end(PlayerState* self);
void bsbabykaz_state136_init(PlayerState* self);
void bsbabykaz_state136_update(PlayerState* self);
void bsbabykaz_state94_end(PlayerState* self);
void bsbabykaz_state94_init(PlayerState* self);
void bsbabykaz_state94_update(PlayerState* self);
void bsbabykaz_updateInterruptResponse(PlayerState* self);

// The tables name the functions, tools/stub_relocs.py points the entries at their syscall stubs (see the Makefile).
BsScript D_80801730_bsbabykaz[4] = { bsbabykaz_state132_end, bsbabykaz_state132_init, bsbabykaz_state132_update, bsbabykaz_handleInterrupt };
BsScript D_80801740_bsbabykaz[4] = { bsbabykaz_state138_end, bsbabykaz_state138_init, bsbabykaz_state138_update, bsbabykaz_handleInterrupt };
BsScript D_80801750_bsbabykaz[4] = { bsbabykaz_state133_end, bsbabykaz_state133_init, bsbabykaz_state133_update, bsbabykaz_handleInterrupt };
BsScript D_80801760_bsbabykaz[4] = { bsbabykaz_state134_end, bsbabykaz_state134_init, bsbabykaz_state134_update, bsbabykaz_handleInterrupt };
BsScript D_80801770_bsbabykaz[4] = { bsbabykaz_state137_end, bsbabykaz_state137_init, bsbabykaz_state137_update, bsbabykaz_handleInterrupt };
BsScript D_80801780_bsbabykaz[4] = { bsbabykaz_state135_end, bsbabykaz_state135_init, bsbabykaz_state135_update, bsbabykaz_handleInterrupt };
BsScript D_80801790_bsbabykaz[4] = { bsbabykaz_state136_end, bsbabykaz_state136_init, bsbabykaz_state136_update, bsbabykaz_handleInterrupt };
BsScript D_808017A0_bsbabykaz[4] = { bsbabykaz_state94_end, bsbabykaz_state94_init, bsbabykaz_state94_update, bsbabykaz_updateInterruptResponse };

void bsbabykaz_spawnClockworkKazooie(PlayerState* self)
{
    f32 sp24[3];
    s32 pad;
    f32 sp1C;

    player_getCoords(self, sp24);
    sp1C = yaw_get(self);
    _cheggclockwork_spawnImpactEffects(sp24, sp1C, _bababykaz_getPlayerIndex(self), self->unk160.object);
}

void bsbabykaz_resetRotation(PlayerState* self)
{
    self->unk170 = 0.0f;
}

void bsbabykaz_updateRotation(PlayerState* self)
{
    Unkfunc_800E0960_1* sp24;

    sp24 = player_getBoneOverrides(self);
    boneList_setBlend(sp24, 1.0f);
    boneList_addRotation(sp24, 0x5BU, 1.0f, -50.0f, 0.0f, 0.0f);
    boneList_addRotation(sp24, 0x5DU, 1.0f, 0.0f, self->unk170, 0.0f);
    self->unk170 += time_getDelta() * 500.0f;
}

s32 bsbabykaz_updateSelection(PlayerState* self)
{
    if (bakey_pressed(self, BUTTON_B) != 0)
    {
        _bababykaz_setExitRequested(self, 1);
    }
    return _bababykaz_isExitRequested(self);
}

void bsbabykaz_updateMoveSpeed(PlayerState* self) {
    f32 sp1C;

    sp1C = bastick_getZonePosition(self);
    switch (bastick_getZone(self))
    {
    case BS_STICK_ZONE_ID_0:
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        return;
    case BS_STICK_ZONE_ID_1:
        baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp1C, 80.0f, 400.0f));
        return;
    }
}

s32 bsbabykaz_selectNextState(PlayerState* self, s32 arg1)
{

    if (bastick_getZone(self) == BS_STICK_ZONE_ID_1)
    {
        arg1 = 0x135;
    }
    arg1 = arg1;
    if (bakey_pressed(self, BUTTON_A) != 0)
    {
        arg1 = 0x134;
    }
    arg1 = arg1;
    if (bsbabykaz_updateSelection(self) != 0)
    {
        arg1 = 0x94;
    }
    return arg1;
}

void bsbabykaz_returnToKazooie(PlayerState* self) {
    f32 sp1C[3];

    player_getCoords(self, sp1C);
    event_sendToNearbyCubes(sp1C, 0x39, 0);
    bs_setState(self, 0x5A);
    _bababykaz_stopClockworkMusic(self);
    character_markForRemoval(self->unk184);
    character_returnToKazooie();
}

void bsbabykaz_handleInterrupt(PlayerState* self) {
    switch (bs_getInterruptType(self)) {
        case 0x1F:
        case 0x20:
        case 0x21:
        case 0x23:
        case 0x24:
        case 0x2D:
        case 0x2E:
        case 0x45:
        case 0x4E:
        case 0x51:
        case 0x52:
        case 0x59:
        case 0x5A:
        case 0x5B:
        case 0x5C:
        case 0x91:
            bs_setState(self, 0x94);
            bs_setInterruptResponse(self, 2);
            break;
        case 0x66:
            bs_setInterruptResponse(self, 1);
            break;
        case 0x87:
            bs_setState(self, 0x94);
            bs_setInterruptResponse(self, 2);
            _batimer_set(self, 0, 0.0f);
            break;
        case 0x86:
            bsbabykaz_returnToKazooie(self);
            bs_setInterruptResponse(self, 2);
            break;
        case 0x8E:
            self->unk160.word = 0;
            bs_setState(self, 0x94);
            bs_setInterruptResponse(self, 2);
            _batimer_set(self, 0, 0.0f);
            break;
        default:
            bainterrupt_applyDefaultReaction(self);
            break;
    }
}

void bsbabykaz_state132_end(PlayerState* self)
{
    bsbabykaz_restorePlayer(self);
}

void bsbabykaz_state132_init(PlayerState* self)
{
    bsbabykaz_configurePlayer(self);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
}

void bsbabykaz_state132_update(PlayerState* self)
{
    s32 sp24;

    sp24 = 0;
    bsbabykaz_update(self);
    if (baanim_isStopped(self) != 0)
    {
        sp24 = 0x136;
    }
    if (player_shouldFall(self) != 0) {
        sp24 = 0x133;
    }
    bs_setState(self, bsbabykaz_selectNextState(self, sp24));
}

s32 bsbabykaz_state132_getScript(s32 self)
{
    return D_80801730_bsbabykaz[self];
}

void bsbabykaz_restorePlayer(PlayerState* self)
{
    if (bs_hasNextStateFlags(self, 0x20) == 0)
    {
        bastick_popZone(self);
        bacamctrl_setZoomScale(self, 1.0f, 1.0f);
        player_resetBodySize(self);
        player_setGroundProbeHeight(self, 0.0f);
        player_restoreSwimDepth(self);
        player_restoreHitSpheres(self);
        player_setFlag(self, 1, 0);
        func_80092864(self, 1.0f);
        player_setMayahemTempleCollision(self, 0);
    }
}

void bsbabykaz_configurePlayer(PlayerState* self) 
{
    if (bs_hasPreviousStateFlags(self, 0x20) == 0) 
    {
        _bababykaz_setExitRequested(self, 0);
        player_overrideSwimDepth(self, 20.0f, 40.0f);
        bastick_pushZone(self);
        bastick_setZoneMax(self, 0, 0.12f);
        bastick_setZoneMax(self, 1, 1.0f);
        bacamctrl_setZoomScale(self, 0.32998657f, 0.32998657f);
        player_setBodySize(self, 35.0f, 12.0f);
        player_setGroundProbeHeight(self, 35.0f);
        player_saveHitSpheres(self);
        player_setHitSphereRadius(self, 0, 20.0f);
        player_setHitSphereHeightOffset(self, 0, 0.0f);
        player_setHitSphereRadius(self, 1, 0.0f);
        _bababykaz_setPlayerIndex(self, -1);
        _bababykaz_setTimer(self);
        player_setFlag(self, 1, 1);
        bsbabykaz_resetRotation(self);
        self->unk160.word = 1;
        func_80092864(self, 0.2999878f);
        player_setMayahemTempleCollision(self, 1);
    }
}

void bsbabykaz_update(PlayerState* self)
{
    s32 charIndex;

    if (player_inFirstPState(self) == 0)
    {
        charIndex = _bababykaz_findPartner(self);
        if ((charIndex != -1) && (character_isDroneSubstate(charIndex) == 0))
        {
            _bababykaz_setExitRequested(self, 1);
        }
        if ((player_isStable(self) != 0) && (player_getFloorSurfaceType(self) == 0x14))
        {
            _bababykaz_setExitRequested(self, 1);
        }
    }
    bsbabykaz_updateRotation(self);
    _bababykaz_updateTimer(self);
}

void bsbabykaz_state138_end(PlayerState* self)
{
    bsbabykaz_restorePlayer(self);
    _bsdrone_endMode(self);
}

void bsbabykaz_state138_init(PlayerState* self)
{
    bsbabykaz_configurePlayer(self);
    _bsdrone_initMode(self);
}

void bsbabykaz_state138_update(PlayerState* self)
{
    _bsdrone_updateMode(self);
    bsbabykaz_update(self);
    if ((_bababykaz_isExitRequested(self) != 0) && (_badrone_getState(self) != 1))
    {
        bs_setState(self, 0x94);
    }
}

s32 bsbabykaz_state138_getScript(s32 arg0) {
    return D_80801740_bsbabykaz[arg0];
}

void bsbabykaz_state133_end(PlayerState* self)
{
    bsbabykaz_restorePlayer(self);
}

void bsbabykaz_state133_init(PlayerState* self)
{
    bsbabykaz_configurePlayer(self);
    baanim_playForDuration_loopSmooth(self, ASSET_A9_ANIM_BSKAZJUMP_UNKNOWN, 0.38f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    self->unk15C.word = 0;
}

void bsbabykaz_state133_update(PlayerState* self)
{
    BanjoStateId nextState;
    AnimCtrl* sp30;
    f32 sp24[3];

    nextState = BS_STATE_0_INVALID;
    sp30 = baanim_getAnimCtrlPtr(self);
    bsbabykaz_update(self);
    if (baflag_isTrue(self, BA_FLAG_F) != 0)
    {
        baphysics_reset_horizontal_velocity(self);
    }
    else
    {
        bsbabykaz_updateMoveSpeed(self);
    }
    baphysics_get_velocity_vec3f(self, sp24);
    switch (self->unk15C.word)
    {
        case 1:
            break;
        case 0:
            if (player_isAboutToLand(self, 0x5A) != 0)
            {
                anctrl_reset(sp30);
                anctrl_setIndex(sp30, ASSET_A9_ANIM_BSKAZJUMP_UNKNOWN);
                anctrl_setStart(sp30, 0.6667f);
                anctrl_setDuration(sp30, 2.0f);
                anctrl_setPlaybackType(sp30, 1);
                anctrl_start(sp30);
                self->unk15C.word = 1;
            }
            break;
    }
    if (player_isStable(self) != 0)
    {
        player_updateStepEffects(self);
        if (anctrl_getPlaybackType(sp30) == 1)
        {
            nextState = 0x132;
        }
        else {
            nextState = 0x136;
        }
    }
    if (bsbabykaz_updateSelection(self) != 0)
    {
        nextState = 0x94;
    }
    bs_setState(self, nextState);
}

s32 bsbabykaz_state133_getScript(s32 arg0) {
    return D_80801750_bsbabykaz[arg0];
}

void bsbabykaz_state134_end(PlayerState* self)
{
    baphysics_reset_gravity(self);
    bsbabykaz_restorePlayer(self);
}

void bsbabykaz_state134_init(PlayerState* self)
{
    f32 sp2C[3];
    AnimCtrl* temp_s0;
    temp_s0 = baanim_getAnimCtrlPtr(self);
    bsbabykaz_configurePlayer(self);
    anctrl_reset(temp_s0);
    anctrl_setIndex(temp_s0, ASSET_A9_ANIM_BSKAZJUMP_UNKNOWN);
    anctrl_setDuration(temp_s0, 1.9f);
    anctrl_setTransitionDuration(temp_s0, 0.134f);
    anctrl_setStart(temp_s0, 0.3f);
    anctrl_setSubrange(temp_s0, 0.0f, 0.5042f);
    anctrl_setPlaybackType(temp_s0, 1);
    anctrl_start(temp_s0);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    if (bastick_distance(self) != 0.0f) 
    {
        yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
    }
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    bsbabykaz_updateMoveSpeed(self);
    sp2C[0] = yaw_getIdeal(self);
    baphysics_set_horizontal_velocity(self, sp2C[0], baphysics_get_target_horizontal_velocity(self));
    baphysics_set_vertical_velocity(self, 475.0f);
    baphysics_set_gravity(self, -1200.0f);
    self->unk15C.word = 0;
    basfx_play(self, 0x432, 1.4f);
}

void bsbabykaz_state134_update(PlayerState* self)
{
    BanjoStateId nextState;
    AnimCtrl* sp30;
    f32 sp24[3];

    nextState = BS_STATE_0_INVALID;
    sp30 = baanim_getAnimCtrlPtr(self);
    bsbabykaz_update(self);
    if (baflag_isTrue(self, BA_FLAG_F) != 0)
    {
        baphysics_reset_horizontal_velocity(self);
    }
    else
    {
        bsbabykaz_updateMoveSpeed(self);
    }
    baphysics_get_velocity_vec3f(self, sp24);
    if (((bakey_released(self, BUTTON_A) != 0) && (sp24[1] > 0.0f)) || (player_canFullJump(self) == 0))
    {
        baphysics_reset_gravity(self);
    }
    switch (self->unk15C.word)
    {
    case 2:
        break;
    case 0:
        if (anctrl_isStopped(sp30) != 0)
        {
            baanim_setEndAndDuration(self, 0.6667f, 4.0f);
            self->unk15C.word = 1;
        }
        if (player_isAboutToLand(self, 0x82) != 0)
        {
            baanim_setEndAndDuration(self, 1.0f, 1.4f);
            self->unk15C.word = 2;
        }
        break;
    case 1:
        if (baanim_isStopped(self) != 0) {
            nextState = 0x133;
        }
        if (player_isAboutToLand(self, 0x5A) != 0)
        {
            baanim_setEndAndDuration(self, 1.0f, 2.0f);
            self->unk15C.word = 2;
        }
        break;
    }
    if (player_isStable(self) != 0)
    {
        player_updateStepEffects(self);
        nextState = 0x132;
    }
    if (bsbabykaz_updateSelection(self) != 0)
    {
        nextState = 0x94;
    }
    bs_setState(self, nextState);
}

s32 bsbabykaz_state134_getScript(s32 self)
{
    return D_80801760_bsbabykaz[self];
}

void bsbabykaz_state137_end(PlayerState* self)
{
    _bsrest_resetOrientation(self);
    bsbabykaz_restorePlayer(self);
}

void bsbabykaz_state137_init(PlayerState* self)
{
    bsbabykaz_configurePlayer(self);
    _bsrest_startDefault(self);
}

void bsbabykaz_state137_update(PlayerState* self)
{
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_bsrest_isReleasedDefault(self) != 0)
    {
        nextState = 0x136;
    }
    bsbabykaz_update(self);
    if (_bababykaz_isExitRequested(self) != 0)
    {
        nextState = 0x94;
    }
    bs_setState(self, nextState);
}

s32 bsbabykaz_state137_getScript(s32 self) {
    return D_80801770_bsbabykaz[self];
}

void bsbabykaz_state135_end(PlayerState* self) {
    bapitch_setIdeal(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    bsbabykaz_restorePlayer(self);
}

void bsbabykaz_state135_init(PlayerState* self) {
    bsbabykaz_configurePlayer(self);
    baanim_playForDuration_loopSmooth(self, ASSET_A6_ANIM_BSKAZMOVE_UNKNOWN, 0.66f);
    player_setUpdateTypes(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baanim_setDurationRange(self, 0.3f, 1.5f);
    baanim_setSpeedDurationRange(self, 80.0f, 400.0f, 0.54f, 0.35f);
    baanim_setDurationScale(self, 1.0f);
    bapitch_setAngularVelocity(self, 1000.0f, 12.0f);
    baroll_setAngularVelocity(self, 1000.0f, 12.0f);
}

void bsbabykaz_state135_update(PlayerState* self) {
    BanjoStateId sp2C;

    sp2C = BS_STATE_0_INVALID;
    bsbabykaz_update(self);
    player_tiltToFloorSlope(self, 0, 0.5f);
    if (baanim_isAt(self, 0.47f) != 0) {
        basfx_playWorldSoundRandom(self, 0x555, 1.25f, 1.35f, 0x2710);
    }
    if (baanim_isAt(self, 0.97f) != 0) {
        basfx_playWorldSoundRandom(self, 0x556, 1.25f, 1.35f, 0x2710);
    }
    bsbabykaz_updateMoveSpeed(self);
    if ((bastick_getZone(self) == BS_STICK_ZONE_ID_0) && (baphysics_is_horizontal_speed_within(self, 3.0f) != 0)) {
        sp2C = 0x136;
    }
    if (bs_slideTimerActive(self) != 0) {
        sp2C = _badrone_entrypoint_25(self);
    }
    if (player_shouldFall(self) != 0) {
        sp2C = 0x133;
    }
    if (bakey_pressed(self, BUTTON_A) != 0) {
        sp2C = 0x134;
    }
    if (bsbabykaz_updateSelection(self) != 0) {
        sp2C = 0x94;
    }
    bs_setState(self, sp2C);
}

s32 bsbabykaz_state135_getScript(s32 arg0) {
    return D_80801780_bsbabykaz[arg0];
}

void bsbabykaz_state136_end(PlayerState* self)
{
    bablink_stop(self);
    baeyes_open(self);
    bsbabykaz_restorePlayer(self);
}

void bsbabykaz_state136_init(PlayerState* self) {
    bsbabykaz_configurePlayer(self);
    baanim_playForDuration_loopSmooth(self, ASSET_A4_ANIM_BSKAZSHOESSUCKSPLINE, 6.5f);
    player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    bablink_startDefaultSequence(self);
}

void bsbabykaz_state136_update(PlayerState* self) {
    BanjoStateId sp24;

    sp24 = BS_STATE_0_INVALID;
    bsbabykaz_update(self);
    if (bs_slideTimerActive(self) != 0) {
        sp24 = _badrone_entrypoint_25(self);
    }
    if (player_shouldFall(self) != 0) {
        sp24 = 0x133;
    }
    bs_setState(self, bsbabykaz_selectNextState(self, sp24));
}

s32 bsbabykaz_state136_getScript(s32 self) {
    return D_80801790_bsbabykaz[self];
}

void bsbabykaz_setTimerState(PlayerState* self, s32 arg1) {
    f32 var_f0;
    f32 var_f0_2;

    switch (arg1)
    {
    case 1:
        if (map_hasSectionFlag(0x400) != 0)
        {
            var_f0 = 0.3f;
        }
        else
        {
            var_f0 = 2.0f;
        }
        _batimer_set(self, 0, var_f0);
        break;
    case 2:
        if (map_hasSectionFlag(0x400) != 0)
        {
            var_f0_2 = 0.3f;
        }
        else
        {
            var_f0_2 = 2.0f;
        }
        _batimer_set(self, 0, var_f0_2);
        break;
    }
    self->unk15C.word = arg1;
}

void bsbabykaz_updateInterruptResponse(PlayerState* self)
{

    switch (bs_getInterruptType(self))
    {
    case 0x87:
        _batimer_set(self, 0, 0.0f);
        bs_setInterruptResponse(self, 2);
        return;
    case 0x17:
        if (bainterrupt_getValue(self) == 1) {
            character_removeClockworkEgg();
            bsbabykaz_setTimerState(self, 3);
            bs_setInterruptResponse(self, 2);
            return;
        }
    case 0x86:
        return;
    case 0x94:
        if (self->unk15C.word == 2)
        {
            character_returnToClockworkEgg();
            bsbabykaz_setTimerState(self, 3);
        }
        break;
    }
}

void bsbabykaz_state94_end(PlayerState* self)
{
    bs_popControlFlags(self);
    bsbabykaz_restorePlayer(self);
}

void bsbabykaz_state94_init(PlayerState* self) {
    s32 sp24;

    bsbabykaz_configurePlayer(self);
    sp24 = _bababykaz_findPartner(self);
    _bababykaz_setPlayerIndex(self, sp24);
    bsbabykaz_spawnClockworkKazooie(self);
    _bababykaz_stopClockworkMusic(self);
    bs_pushControlFlags(self, 0x20);
    if (sp24 < 0)
    {
        bsbabykaz_setTimerState(self, 1);
        return;
    }
    character_setSelected((u32)sp24);
    character_eraseStoredData(sp24);
    bsbabykaz_setTimerState(self, 2);
}

void bsbabykaz_state94_update(PlayerState* self)
{
    s32 sp3C;
    f32 sp30[3];
    s32 var_v1;
    f32 sp20[3];

    if ((self->unk15C.word != 3) && (_batimer_decrement(self, 0), sp3C = _batimer_isZero(self, 0), (bs_getControlState(self) == 0)) && (func_800DB9B0() == 0) && (character_isUncontrolled(character_getActiveIndex()) == 0))
    {
        switch (self->unk15C.word)
        {
        case 1:
            if (sp3C != 0) {
                player_getCoords_Dupe(self, sp30);

                if (D_8012762C == 0x18)
                {
                    var_v1 = event_sendToActorsOfType(0x418, 0x39, 0);
                }
                else
                {
                    var_v1 = 0;
                }
                if (var_v1 != 1)
                {
                    character_finishSwapState();
                }
                bsbabykaz_setTimerState(self, 3);
                return;
            }
            break;
        case 3:
            break;
        case 2:
            if (sp3C != 0)
            {
                player_getCoords_Dupe(self, sp20);
                event_sendToNearbyCubes(sp20, 0x39, 0);
                character_finishSwapState();
                bsbabykaz_setTimerState(self, 3);
            }
            break;
        }
    }
}

s32 bsbabykaz_state94_getScript(s32 arg0) {
    return D_808017A0_bsbabykaz[arg0];
}

void bsbabykaz_requestExit(PlayerState* self)
{
    _bababykaz_setExitRequested(self,1);
}

s32 bsbabykaz_isSpaceClear(f32* arg0) {
    s32 pad;
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];
    ml_vec3f_copy(sp48, arg0);
    ml_vec3f_assign_value(sp30, arg0[0], arg0[1] + 35.0f, arg0[2]);
    if (collision_findLineHit(sp30, sp48, sp3C, 0x400005) != 0) {
        return 0;
    }
    ml_vec3f_copy(sp48, arg0);
    ml_vec3f_copy(sp24, sp30);
    if (collision_findLineHit(sp48, sp30, sp3C, 0x400005) != 0) {
        return 0;
    }
    ml_vec3f_copy(sp30, sp24);
    if (collision_findSphereHit(sp30, 12.0f, sp3C, 0x400005) != 0) {
        return 0;
    }
    return 1;
}
